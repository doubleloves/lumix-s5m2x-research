#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""read_pring.py -- S0b：服务模式只读 S+0xC0 → P_ring（16 槽环槽）并复算 S+74 / T[row] / base（死后再判 A–E）

用途（只读，0 变量，不依赖探针、不写 DRAM/NAND、不碰 MMIO）：
  服务模式 04DA:2370 下用 work/el3warm.Cam（read48）读：
    * S 对象（0x1_15C893D8→PA 0x4_15C893D8）：S+74/S+4/S+70/S+B0/S+D0/S+D8..DB/S+B8/S+78/S+80/
      S+A4/S+A8/S+AC/S+10/S+98/S+0；state u32[0x1_15C88FE8]；D+0x56/0x58；W02/W03（gate①）；
    * S+0xC0（u64）→ P 环槽指针（守卫：高32∈{1,4}/低32∈[0x08000000,0x20000000)/4 对齐/非 MMIO）；
    * 环槽：+0/+4 头、ROI +0x6168..6B、T[19] +0x616C..+0x61B8、K +0x61B8、R+0x61BC/C4/C8/CC、
      P_obj（+0x61D0 起）：mode +0x6228、P+0x60(double)+0x6230、P+0x68/6A +0x6238、
      锚点 +0x624C/50/54/58/5A/5C（7C/80/84/88/8A/8C）、P+0xA8/AC +0x6278/7C、行码 +0x61DC+4i、
      s16（face0/1，按 S+70 idx）、候选记录 face0/1 +0/+4/+8/+C（按 S+70 idx）、mode2 行缓存 +0x9668+4row；
    * 复算（u188 公式）：
        T[row]  = rowcode≤0xFFFF ? a84+((rc*(a80-a84)+0x8000)>>16)
                                 : a80+(((rc-0x10000)*(a7c-a80)+0x8000)>>16)
        base    = T[row]+((K*s16+0x8000)>>16)（face0/face1）
        mode1   = T[row]+trunc(P_A8*s16/100000.0/P_60)（P_60==0 → base）
      判读 A–E（A=base 外域早退 / B=mode∉{1,2} 或 P_60==0 / C=T 外推 / D=PD 项大 / E=mode2）。
安全约束（硬性）：
  1) 只调用 cam.read48；绝不 write*/stage/apply；不打开/写探针槽。
  2) 所有读经 PA 窗校验（0x4_00000000..0x4_7FFFFFFF）；不会解引用未通过守卫的指针。
  3) 只读 DRAM 窗（S/D/W/state/环槽 0x0FD6xxxx）；不读 0x1600xxxx/0x1648xxxx MMIO。
  4) 0x48 会话有上限：本脚本约 75 次 read48（<190）；超 --cap48 记 skipped，不猛读。
用法：
  .venv-mac/bin/python work/round11/read_pring.py --out work/round11/read_pring.json --mode 60p_afzone2
  .venv-mac/bin/python work/round11/read_pring.py --self-test
  .venv-mac/bin/python work/round11/read_pring.py --fake 30p_in --no-log
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
import time
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
EL3WARM = ROOT / "work" / "el3warm"
if str(EL3WARM) not in sys.path:
    sys.path.insert(0, str(EL3WARM))


def PA(hi: int, low: int) -> int:
    return (hi << 32) | (low & 0xFFFFFFFF)


PA_WIN_LO, PA_WIN_HI = PA(4, 0x00000000), PA(4, 0x7FFFFFFF)
MMIO_LO, MMIO_HI = 0x16000000, 0x17000000
PTR_LO, PTR_HI = 0x08000000, 0x20000000

S_PA = PA(4, 0x15C893D8)
D_PA = PA(4, 0x15C89050)
STATE_PA = PA(4, 0x15C88FE8)
W02_PA = PA(4, 0x0F875C02)
W03_PA = PA(4, 0x0F875C03)
RING_BASE_VA = 0x1_0FD61E18   # u188：16 槽环槽基址（步长 0x96B8）；实际以 S+0xC0 为准
SLOT_STRIDE = 0x96B8
P_OBJ_OFF = 0x61D0
P60_OFF = 0x6230
MODE_OFF = 0x6228
PA8_OFF = 0x6278
T_OFF = 0x616C
K_OFF = 0x61B8
ROI_OFF = 0x6168
ROWCODE_OFF = 0x61DC
S16_OFF = 0x6290
REC0_OFF = 0x8
REC1_OFF = 0x30B8
MODE2_CACHE_OFF = 0x9668


def fmt_ptr(v: int) -> str:
    if v == 0:
        return "0x0"
    hi = v >> 32
    if hi == 1:
        return "0x1_%08x" % (v & 0xFFFFFFFF)
    if hi == 4:
        return "0x4_%08x" % (v & 0xFFFFFFFF)
    return hex(v)


def uint(b: bytes, off: int, n: int) -> int:
    return int.from_bytes(b[off:off + n], "little", signed=False)


def sint(b: bytes, off: int, n: int) -> int:
    return int.from_bytes(b[off:off + n], "little", signed=True)


def u32(b: bytes, o: int) -> int:
    return uint(b, o, 4)


def s16v(v: int) -> int:
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


def recompute_t(rowcode: int, a7c: int, a80: int, a84: int) -> int:
    if rowcode <= 0xFFFF:
        return a84 + (((rowcode * (a80 - a84)) + 0x8000) >> 16)
    return a80 + ((((rowcode - 0x10000) * (a7c - a80)) + 0x8000) >> 16)


def recompute_base(trow: int, k: int, s16: int) -> int:
    return trow + ((k * s16 + 0x8000) >> 16)


def recompute_mode1(trow: int, pa8: int, s16: int, p60: float):
    if p60 == 0.0:
        return None
    return trow + int((pa8 * s16) / 100000.0 / p60)


class SafeReader:
    """只读封装：PA 窗校验、cap48、异常转 SKIP；只调用 read48。"""

    def __init__(self, cam, cap48: int = 190):
        self.cam = cam
        self.cap48 = cap48
        self.n48 = 0
        self.cap_hit = False
        self.errors: list[dict] = []
        self.skipped: list[dict] = []

    def _skip(self, name, pa, reason):
        self.skipped.append({"name": name, "pa": fmt_ptr(pa), "reason": reason})

    def u(self, name, pa, n=4):
        if not (PA_WIN_LO <= pa and pa + n - 1 <= PA_WIN_HI):
            self._skip(name, pa, "pa-out-of-window")
            return None
        if self.cap_hit or self.n48 + (n + 3) // 4 > self.cap48:
            self.cap_hit = True
            self._skip(name, pa, "cap48-reached")
            return None
        try:
            buf = bytearray()
            a = pa & ~3
            end = (pa + n + 3) & ~3
            while a < end:
                buf += self.cam.read48(a)
                self.n48 += 1
                a += 4
            return bytes(buf[pa - (pa & ~3):pa - (pa & ~3) + n])
        except Exception as e:  # noqa: BLE001
            msg = str(e).lower()
            if "cap" in msg:
                self.cap_hit = True
            self.errors.append({"name": name, "pa": fmt_ptr(pa), "error": "%s: %s" % (type(e).__name__, e)})
            return None


def guard_ptr(v: int):
    """P 环槽指针守卫：高32∈{1,4}、低32∈[0x08000000,0x20000000)、4 对齐、非 MMIO。返回 (ok, pa, reason)."""
    if v == 0:
        return False, 0, "null-pointer"
    hi = v >> 32
    lo = v & 0xFFFFFFFF
    if hi not in (1, 4):
        return False, 0, "high32=%#x (not 1/4)" % hi
    if not (PTR_LO <= lo < PTR_HI):
        return False, 0, "low32=%#x out of DRAM window" % lo
    if MMIO_LO <= lo < MMIO_HI:
        return False, 0, "MMIO-window"
    if v & 3:
        return False, 0, "unaligned"
    pa = (v + 0x3_00000000) if hi == 1 else v
    if not (PA_WIN_LO <= pa <= PA_WIN_HI):
        return False, 0, "pa-out-of-window"
    return True, pa, "ok"


def classify(s74, s4, sb0, sd0, s78, sa8, sac, mode, p60, pa8, p8a, s16f0, s16f1,
             rowcode, trow, t_exp, t_match, a7c, a80, a84, rec0, rec1, base0e, base1e,
             m1f0, m1f1, w02, row_ok):
    s74_hi = s74 > sac
    s74_lo = s74 < sa8
    s74_in = sa8 <= s74 <= sac
    t_hi = trow > sac
    anchor_anom = any(not (sa8 <= a <= sac) for a in (a7c, a80, a84))
    base_out = (rec0 > sac or rec0 < sa8) or (rec1 > sac or rec1 < sa8)
    eqb = (s74 == rec0) or (s74 == rec1)
    eqb0 = s74 == rec0
    eqb1 = s74 == rec1
    eqm1 = (m1f0 is not None and s74 == m1f0) or (m1f1 is not None and s74 == m1f1)
    gate = bool(w02 is not None and (w02 & 0x08))
    t_bad = bool(t_hi or not t_match or anchor_anom or rowcode > 0x1FFFF)
    cause = "UNKNOWN"
    if gate:
        cause = "B_GATE_W02"
    elif mode not in (1, 2):
        cause = "B_MODE"
    elif mode == 2:
        cause = "E_MODE2"
    elif mode == 1 and p60 == 0.0:
        cause = "B_MODE_P60_ZERO"
    elif eqb:
        if t_bad:
            cause = "A_BASE_T_EXTRAP"
        elif base0e > sac or base1e > sac or base0e < sa8 or base1e < sa8:
            cause = "A_BASE_K_TERM"
        elif s74_hi or s74_lo:
            cause = "A_BASE_OUT_UNSPLIT"
        else:
            cause = "A_BASE_IN_UNSPLIT"
    else:
        if t_bad:
            cause = "C_T_EXTRAP"
        elif eqm1:
            cause = "D_PD_TERM" if s74_hi else ("D_PD_TERM_LOW" if s74_lo else "IN_RANGE")
        else:
            cause = ("D_PD_TERM_OR_UNMATCH" if s74_hi else
                     ("D_OR_UNMATCH_LOW" if s74_lo else "IN_RANGE_UNMATCH"))
    hi_present = s74_hi
    in_range = (not hi_present) and s74_in and (not t_hi) and cause == "IN_RANGE"
    if in_range:
        concl = "PRING_IN_RANGE"
    elif cause.startswith("A_"):
        concl = "PRING_A_BASE_EARLY"
    elif cause.startswith("B"):
        concl = "PRING_B_MODE"
    elif cause.startswith("E"):
        concl = "PRING_E_MODE2"
    elif cause.startswith("C"):
        concl = "PRING_C_T_EXTRAP"
    elif cause.startswith("D"):
        concl = "PRING_D_PD_TERM"
    else:
        concl = "PRING_MIXED"
    return dict(s74_hi=s74_hi, s74_lo=s74_lo, s74_in=s74_in, t_hi=t_hi,
                anchor_anom=anchor_anom, base_out=base_out, eqb=eqb,
                eqb0=eqb0, eqb1=eqb1, eqm1=eqm1, gate_w02=gate,
                t_bad=t_bad, cause=cause, conclusion=concl)


def read_all(cam, cap48: int = 190):
    r = SafeReader(cam, cap48=cap48)
    out = dict(version="S0b-read_pring", mode=None,
               timestamp=datetime.now(timezone.utc).astimezone().isoformat(timespec="seconds"))
    # ---- S / state / D / W ----
    s = {}
    for name, off, n in [
        ("s0", 0x0, 4), ("s4", 0x4, 4), ("s10", 0x10, 4), ("s70", 0x70, 4), ("s74", 0x74, 4),
        ("s78", 0x78, 4), ("s80", 0x80, 4), ("s98", 0x98, 4), ("sa4", 0xA4, 4),
        ("sa8", 0xA8, 4), ("sac", 0xAC, 4), ("sb0", 0xB0, 4), ("sb8", 0xB8, 4),
        ("sbc", 0xBC, 2), ("sc0", 0xC0, 8), ("sd0", 0xD0, 4), ("sd8_db", 0xD8, 4),
    ]:
        b = r.u("S+" + name, S_PA + off, n)
        if b is None:
            s[name] = None
        else:
            s[name] = int.from_bytes(b, "little")
    out["s"] = s
    st = r.u("state", STATE_PA, 4)
    out["state"] = int.from_bytes(st, "little") if st else None
    d56 = r.u("D+0x56", D_PA + 0x56, 1)
    d58 = r.u("D+0x58", D_PA + 0x58, 4)
    out["d"] = dict(d56=d56[0] if d56 else None,
                    d58=int.from_bytes(d58, "little") if d58 else None)
    w02 = r.u("W02", W02_PA, 1)
    w03 = r.u("W03", W03_PA, 1)
    out["w"] = dict(w02=w02[0] if w02 else None, w03=w03[0] if w03 else None)

    # ---- P_ring 指针守卫 ----
    ptr = s.get("sc0")
    ok, ppa, greason = guard_ptr(ptr or 0)
    out["p_ring"] = dict(ptr=fmt_ptr(ptr or 0), ptr_hex=hex(ptr or 0),
                         guard_ok=bool(ok), guard_reason=greason,
                         pa=fmt_ptr(ppa) if ok else None,
                         expected_base=fmt_ptr(RING_BASE_VA),
                         in_ring_base_range=bool(ok and (RING_BASE_VA + 0x3_00000000) <= ppa
                                                 < (RING_BASE_VA + 0x3_00000000) + 16 * SLOT_STRIDE))
    if not ok:
        out["recompute"] = None
        out["warnings"] = ["P_ring 指针守卫失败（%s）：不做环槽读/复算；读 S 字段可判 last S+74 是否越界" % greason]
        out["verdict"] = dict(conclusion="PRING_PTR_GUARD", codes=["PRING_PTR_GUARD"],
                              reasons=["S+0xC0=%s 守卫失败：%s" % (fmt_ptr(ptr or 0), greason)],
                              next="确认服务模式读取正常/相机未复位；S+0xC0 应在 0x1_0FD6xxxx 环槽窗内。")
        return _finish(out, r)

    # ---- 环槽头 / ROI / T / K / R+61CC 等 ----
    ring = {}
    h0 = r.u("ring+0", ppa + 0, 4)
    h4 = r.u("ring+4", ppa + 4, 4)
    ring["valid"] = int.from_bytes(h0, "little") if h0 else None
    ring["key"] = int.from_bytes(h4, "little") if h4 else None
    roi = r.u("ROI", ppa + ROI_OFF, 4)
    if roi:
        ring["roi"] = dict(col0=roi[0], row0=roi[1], col_cnt=roi[2], row_cnt=roi[3],
                           raw=roi.hex())
    T = []
    for i in range(19):
        b = r.u("T[%d]" % i, ppa + T_OFF + 4 * i, 4)
        T.append(int.from_bytes(b, "little") if b else None)
    ring["T"] = T
    for name, off in [("K", K_OFF), ("r61bc", 0x61BC), ("r61c4", 0x61C4), ("r61c8", 0x61C8),
                      ("r61cc", 0x61CC)]:
        b = r.u(name, ppa + off, 4)
        ring[name] = int.from_bytes(b, "little") if b else None
    out["ring"] = ring

    # ---- P_obj ----
    po = {}
    mb = r.u("mode", ppa + MODE_OFF, 1)
    po["mode"] = mb[0] if mb else None
    p60b = r.u("P60", ppa + P60_OFF, 8)
    po["p60_bits"] = hex(int.from_bytes(p60b, "little")) if p60b else None
    po["p60"] = struct.unpack("<d", p60b)[0] if p60b else None
    p68 = r.u("P68_6A", ppa + 0x6238, 4)
    po["p68"] = (int.from_bytes(p68, "little") & 0xFFFF) if p68 else None
    po["p6a"] = ((int.from_bytes(p68, "little") >> 16) & 0xFFFF) if p68 else None
    for name, off in [("a7c", 0x624C), ("a80", 0x6250), ("a84", 0x6254), ("a88", 0x6258),
                      ("a8a", 0x625A), ("a8c", 0x625C)]:
        n = 2 if name == "a8a" else 4
        b = r.u(name, ppa + off, n)
        po[name] = int.from_bytes(b, "little") if b else None
    pa8b = r.u("P_A8", ppa + PA8_OFF, 2)
    pacb = r.u("P_AC", ppa + 0x627C, 4)
    po["p_a8"] = int.from_bytes(pa8b, "little") if pa8b else None
    po["p_ac"] = int.from_bytes(pacb, "little") if pacb else None
    out["p_obj"] = po

    # ---- S+70 idx/row 解析 + 行码/T/rec/s16 ----
    s70 = s.get("s70")
    row = idx = col = None
    row_ok = False
    if s70 is not None:
        col = s70 & 0xFF
        row = (s70 >> 8) & 0xFF
        idx = (s70 >> 16) & 0xFFFF
        row_ok = (idx < 779 and row < 19)
    out["sel"] = dict(s70=s70, col=col, row=row, idx=idx, row_ok=row_ok,
                      sentinel=(s70 == 0x030B1329) if s70 is not None else None)
    rowcodes = []
    for i in range(19):
        b = r.u("rowcode[%d]" % i, ppa + ROWCODE_OFF + 4 * i, 4)
        rowcodes.append(int.from_bytes(b, "little") if b else None)
    out["rowcodes"] = rowcodes

    rec = dict(row_ok=bool(row_ok), face0={}, face1={})
    s16 = dict(face0=None, face1=None)
    if row_ok:
        r0 = r.u("rec0_0", ppa + REC0_OFF + 16 * idx, 4)
        r0b = r.u("rec0_base", ppa + REC0_OFF + 16 * idx + 4, 4)
        r0b8 = r.u("rec0_base8", ppa + REC0_OFF + 16 * idx + 8, 4)
        r0s = r.u("rec0_scr", ppa + REC0_OFF + 16 * idx + 0xC, 2)
        r1 = r.u("rec1_0", ppa + REC1_OFF + 16 * idx, 4)
        r1b = r.u("rec1_base", ppa + REC1_OFF + 16 * idx + 4, 4)
        r1b8 = r.u("rec1_base8", ppa + REC1_OFF + 16 * idx + 8, 4)
        r1s = r.u("rec1_scr", ppa + REC1_OFF + 16 * idx + 0xC, 2)
        rec["face0"] = dict(rec0=int.from_bytes(r0, "little") if r0 else None,
                            base=int.from_bytes(r0b, "little") if r0b else None,
                            base8=int.from_bytes(r0b8, "little") if r0b8 else None,
                            score=int.from_bytes(r0s, "little") if r0s else None)
        rec["face1"] = dict(rec0=int.from_bytes(r1, "little") if r1 else None,
                            base=int.from_bytes(r1b, "little") if r1b else None,
                            base8=int.from_bytes(r1b8, "little") if r1b8 else None,
                            score=int.from_bytes(r1s, "little") if r1s else None)
        for f, off in ((0, S16_OFF), (1, S16_OFF + 2 * 0xC36)):
            b = r.u("s16_f%d" % f, ppa + off + 2 * idx, 2)
            s16["face%d" % f] = s16v(int.from_bytes(b, "little")) if b else None
    out["rec"] = rec
    out["s16"] = s16
    cache = None
    if row_ok:
        b = r.u("mode2_cache", ppa + MODE2_CACHE_OFF + 4 * row, 4)
        cache = int.from_bytes(b, "little") if b else None
    out["mode2_cache"] = cache

    # ---- 复算 ----
    warnings = []
    rc = rowcodes[row] if (row_ok and row is not None and row < 19) else None
    Trow = T[row] if (row_ok and row is not None and row < 19) else None
    a7c, a80, a84 = po.get("a7c"), po.get("a80"), po.get("a84")
    k = ring.get("K")
    mode = po.get("mode")
    p60 = po.get("p60")
    pa8 = po.get("p_a8")
    p8a = po.get("a8a")
    s74 = s.get("s74")
    t_exp = None
    t_match = None
    base0e = base1e = m1f0 = m1f1 = None
    if rc is not None and None not in (a7c, a80, a84):
        t_exp = recompute_t(rc, a7c, a80, a84)
        if Trow is not None:
            t_match = (t_exp == Trow)
    if Trow is not None and k is not None:
        if s16.get("face0") is not None:
            base0e = recompute_base(Trow, k, s16["face0"])
        if s16.get("face1") is not None:
            base1e = recompute_base(Trow, k, s16["face1"])
    if Trow is not None and pa8 is not None and p60 is not None:
        if s16.get("face0") is not None:
            m1f0 = recompute_mode1(Trow, pa8, s16["face0"], p60)
        if s16.get("face1") is not None:
            m1f1 = recompute_mode1(Trow, pa8, s16["face1"], p60)
    rec0 = rec["face0"].get("base")
    rec1 = rec["face1"].get("base")
    if s74 is None or s.get("sa8") is None or s.get("sac") is None:
        warnings.append("S+74/S+A8/S+AC 读缺失：无法判域")
    if s70 == 0x030B1329:
        warnings.append("S+70 为哨兵 0x030B1329：自本轮未写主结果（main 未命中）")
    if row_ok and t_match is False and Trow:
        warnings.append("T[row] 复算=%d != 存储 T[row]=%d（rowcode=%#x）：行码/锚点/时序需核"
                        % (t_exp, Trow, rc or 0))
    if None not in (a7c, a80, a84) and s.get("sa8") is not None and s.get("sac") is not None:
        if any(not (s["sa8"] <= a <= s["sac"]) for a in (a7c, a80, a84)):
            warnings.append("锚点超出 [A8,AC]：7C/80/84=%d/%d/%d（T 外推风险）" % (a7c, a80, a84))
    if row_ok and rec0 is not None and rec1 is not None and base0e is not None and base1e is not None:
        if base0e != rec0 and base1e != rec1:
            warnings.append("base 复算 f0/f1=%d/%d 与存储 rec base=%d/%d 均不符（K*s16 或记录陈旧）"
                            % (base0e, base1e, rec0, rec1))
    if out["w"]["w02"] is not None and (out["w"]["w02"] & 0x08):
        warnings.append("W02(%#x) bit3=1：0x37DF60 gate① 早退返回 base（B 类，非模式）" % out["w"]["w02"])
    out["warnings"] = warnings

    rc_res = dict(row=row, idx=idx, rowcode=rc, Trow=Trow, T_exp=t_exp, T_match=t_match,
                  K=k, a7c=a7c, a80=a80, a84=a84, a8a=p8a,
                  base_exp0=base0e, base_exp1=base1e,
                  rec_base0=rec0, rec_base1=rec1,
                  s16_f0=s16.get("face0"), s16_f1=s16.get("face1"),
                  mode1_f0=m1f0, mode1_f1=m1f1,
                  hdr_valid=ring.get("valid"))
    out["recompute"] = rc_res
    if None in (s74, s.get("sa8"), s.get("sac"), mode, p60, row_ok):
        out["verdict"] = dict(conclusion="PRING_INCOMPLETE", codes=["PRING_INCOMPLETE"],
                              reasons=["关键字段读缺失（s74/sa8/sac/mode/p60/row_ok）"],
                              next="核对读取错误/跳过项；可重跑或检查相机是否复位。")
        return _finish(out, r)

    cls = classify(s74, s.get("s4"), s.get("sb0"), s.get("sd0"), s.get("s78"),
                   s["sa8"], s["sac"], mode, p60, pa8, p8a,
                   s16.get("face0"), s16.get("face1"), rc or 0, Trow or 0,
                   t_exp, bool(t_match), a7c or 0, a80 or 0, a84 or 0,
                   rec0 if rec0 is not None else 0, rec1 if rec1 is not None else 0,
                   base0e or 0, base1e or 0, m1f0, m1f1,
                   out["w"]["w02"], bool(row_ok))
    codes = [cls["conclusion"]]
    for flag, code in [("s74_hi", "S74_HI"), ("s74_in", "S74_IN"), ("eqb", "S74_EQ_BASE"),
                       ("t_hi", "T_EXTRAP"), ("anchor_anom", "ANCHOR_ANOM"),
                       ("gate_w02", "W02_GATE"), ("t_bad", "T_BAD")]:
        if cls.get(flag):
            codes.append(code)
    if cls["t_match"] is False if "t_match" in cls else False:
        codes.append("T_RECOMP_MISMATCH")
    reasons = [
        "S：S+74=%d S+4=%d S+B0=%d S+D0=%d S+78=%d S+70=%#x(col=%s,row=%s,idx=%s；row_ok=%s) "
        "S+A8/AC=%d/%d state=%s D56/D58=%s/%s W02/03=%s/%s"
        % (s74, s.get("s4"), s.get("sb0"), s.get("sd0"), s.get("s78"), s70 or 0,
           col, row, idx, row_ok, s["sa8"], s["sac"], out["state"],
           out["d"]["d56"], out["d"]["d58"], out["w"]["w02"], out["w"]["w03"]),
        "P_ring：ptr=%s PA=%s guard=%s（在环槽基址 16 槽范围内=%s；slot 偏移=%s）"
        % (out["p_ring"]["ptr"], out["p_ring"]["pa"], out["p_ring"]["guard_reason"],
           out["p_ring"]["in_ring_base_range"],
           hex(ppa - (RING_BASE_VA + 0x3_00000000)) if out["p_ring"]["in_ring_base_range"] else "n/a"),
        "P_obj：mode=%s P60=%.9g P_A8=%s P+0x8A=%s 锚点 7C/80/84=%s/%s/%s K=%s R+61CC=%s | "
        "T[row]=%s 复算=%s(%s) rowcode=%s | s16 f0/f1=%s/%s | base 复算=%s/%s rec=%s/%s"
        % (mode, p60 if p60 is not None else 0, pa8, p8a, a7c, a80, a84, k, ring.get("r61cc"),
           Trow, t_exp, t_match, rc, s16.get("face0"), s16.get("face1"),
           base0e, base1e, rec0, rec1),
        "复算：mode1 f0=%s f1=%s → 根因=%s；结论=%s"
        % (m1f0, m1f1, cls["cause"], cls["conclusion"]),
    ]
    nxt = {
        "PRING_IN_RANGE": "S+74 在 [A8,AC] 内：目标换算正常；若仍不合焦/慢，转向候选/评分/state/re-arm（S1/S2）。",
        "PRING_A_BASE_EARLY": "S+74==candidate+4 且 base∉[A8,AC]（A：base 外域早退）；按根因 %s 查 T/行码/锚点（C 型）或 K·s16 项（D 型，K 与 P_60 两套系数）；先只读对比 60p/30p 的 P+0xC 行码与锚点。" % cls["cause"],
        "PRING_B_MODE": "P+0x58 mode∉{1,2} 或 W02 bit3=1 或 P_60==0 → 0x37DF60 返回 base；查 0x78E7F0 写者/P_60 更新/W02 来源。",
        "PRING_C_T_EXTRAP": "T[row] 外推过大（行码>0x1FFFF / 锚点异常 / T 复算不符 / T>AC）；对比 60p（fps 16683µs）与 30p（33367µs）的 P+0xC[0..18] 与锚点 7C/80/84。",
        "PRING_D_PD_TERM": "T[row] 在域内但 PD 项把结果推过 AC（mode1 的 P_A8·s16/(1e5·P_60)）；查 P_60/P_A8/s16 与 K/P_60 系数一致性，并对照 30p 同场景。",
        "PRING_E_MODE2": "mode2：0x37DF60 走 0x78E830(P+0x8A,T)+0x78ED00 表插值；需进一步读 mode2_cache(+0x9668+4row)、P+0x8A 与 0x78ED00 输入输出/表。",
        "PRING_MIXED": "混合/未匹配：看 warnings、T 复算、base/mode1 复算与 S/D/W 值，按 A–E 拆项；必要时配合 S0/CAND 探针同轮。",
    }.get(cls["conclusion"], "按 codes/reasons 判读。")
    out["verdict"] = dict(conclusion=cls["conclusion"], codes=codes, reasons=reasons,
                          next=nxt, cause=cls["cause"])
    return _finish(out, r)


def _finish(out, r):
    out["n48"] = r.n48
    out["cap_hit"] = r.cap_hit
    out["errors"] = r.errors
    out["skipped"] = r.skipped
    return out


# ---------------------------------------------------------------------------
class FakeCam:
    """离线假相机（按 PA 字节 dict）；支持 cap48；只读断言。"""

    def __init__(self, mem: dict[int, int] | None = None, cap48: int = 1000):
        self.mem: dict[int, int] = dict(mem or {})
        self.n48 = 0
        self.cap48 = cap48
        self.writes = 0

    def put(self, pa: int, data: bytes):
        for i, b in enumerate(data):
            self.mem[pa + i] = b

    def put32(self, pa: int, v: int, n: int = 4):
        self.put(pa, (v & ((1 << (8 * n)) - 1)).to_bytes(n, "little"))

    def put64(self, pa: int, v: int):
        self.put(pa, (v & 0xFFFFFFFFFFFFFFFF).to_bytes(8, "little"))

    def putd(self, pa: int, x: float):
        self.put(pa, struct.pack("<d", x))

    def read48(self, pa: int):
        if self.n48 >= self.cap48:
            raise RuntimeError("0x48 session cap %d reached" % self.cap48)
        if not all((pa + i) in self.mem for i in range(4)):
            raise KeyError("FakeCam unreadable PA %s" % fmt_ptr(pa))
        self.n48 += 1
        return bytes(self.mem[pa + i] for i in range(4))

    def close(self):
        pass

    def write_bytes(self, *a, **kw):  # pragma: no cover
        self.writes += 1
        raise AssertionError("read_pring must never write")


def _fill_base(mode=1, p60=1.0, pa8=9822, p8a=1, k=12000, idx=313, row=7,
               rowcode=0x8000, trow=30000, s16f0=-12000, s16f1=-12100,
               a7c=29000, a80=29500, a84=30500, s74=28822, s4=28822, sb0=30010,
               sd0=35752, s78=1, s70=None, sa8=9822, sac=42081, w02=0, d56=2, d58=1,
               ring_slot=0):
    fc = FakeCam()
    slot_va = RING_BASE_VA + ring_slot * SLOT_STRIDE
    slot_pa = slot_va + 0x3_00000000
    if s70 is None:
        s70 = (idx << 16) | (row << 8) | 15
    # S
    for off, val, n in [(0x0, 0, 4), (0x4, s4, 4), (0x10, 0, 4), (0x70, s70, 4), (0x74, s74, 4),
                        (0x78, s78, 4), (0x80, 0, 4), (0x98, 0, 4), (0xA4, 0, 4),
                        (0xA8, sa8, 4), (0xAC, sac, 4), (0xB0, sb0, 4), (0xB8, 1, 4),
                        (0xBC, 52, 4), (0xC0, slot_va, 8), (0xD0, sd0, 4),
                        (0xD8, (1 << 16), 4)]:
        fc.put32(S_PA + off, val, n)
    fc.put32(STATE_PA, 0, 4)
    fc.put32(D_PA + 0x54, d56 << 16, 4)
    fc.put32(D_PA + 0x58, d58, 4)
    fc.put32(W02_PA - 2, (w02 << 16), 4)
    # ring
    fc.put32(slot_pa + 0, 1, 4)
    fc.put32(slot_pa + 4, 0x12345678, 4)
    fc.put(slot_pa + ROI_OFF, bytes([15, 5, 13, 6]))
    for i in range(19):
        fc.put32(slot_pa + T_OFF + 4 * i, trow if i == row else 30000 + i, 4)
        fc.put32(slot_pa + ROWCODE_OFF + 4 * i, rowcode if i == row else 0x8000, 4)
    fc.put32(slot_pa + K_OFF, k, 4)
    fc.put32(slot_pa + 0x61BC, 0x10000, 4)
    fc.put32(slot_pa + 0x61C4, 0, 4)
    fc.put32(slot_pa + 0x61C8, 1, 4)
    fc.put32(slot_pa + 0x61CC, 30000, 4)
    fc.put32(slot_pa + MODE_OFF, mode, 4)
    fc.putd(slot_pa + P60_OFF, p60)
    fc.put(slot_pa + 0x6238, struct.pack("<HH", 800, 2))
    fc.put32(slot_pa + 0x624C, a7c, 4)
    fc.put32(slot_pa + 0x6250, a80, 4)
    fc.put32(slot_pa + 0x6254, a84, 4)
    fc.put32(slot_pa + 0x6258, 0, 4)
    fc.put32(slot_pa + 0x625A, p8a, 2)
    fc.put32(slot_pa + 0x625C, 0, 4)
    fc.put32(slot_pa + PA8_OFF, pa8, 4)
    fc.put32(slot_pa + 0x627C, 1000, 4)
    b0 = trow + ((k * s16f0 + 0x8000) >> 16)
    b1 = trow + ((k * s16f1 + 0x8000) >> 16)
    fc.put(slot_pa + REC0_OFF + 16 * idx, struct.pack("<I", s70))
    fc.put32(slot_pa + REC0_OFF + 16 * idx + 4, b0, 4)
    fc.put32(slot_pa + REC0_OFF + 16 * idx + 8, b0, 4)
    fc.put32(slot_pa + REC0_OFF + 16 * idx + 0xC, 30, 4)
    fc.put(slot_pa + REC1_OFF + 16 * idx, struct.pack("<I", s70))
    fc.put32(slot_pa + REC1_OFF + 16 * idx + 4, b1, 4)
    fc.put32(slot_pa + REC1_OFF + 16 * idx + 8, b1, 4)
    fc.put32(slot_pa + REC1_OFF + 16 * idx + 0xC, 25, 4)
    for base, val in ((slot_pa + S16_OFF + 2 * idx, s16f0),
                      (slot_pa + S16_OFF + 2 * 0xC36 + 2 * idx, s16f1)):
        a = base & ~3
        off = base - a
        word = bytearray(4)
        word[off:off + 2] = struct.pack("<h", val)
        fc.put(a, bytes(word))
    fc.put32(slot_pa + MODE2_CACHE_OFF + 4 * row, 0, 4)
    return fc


def _mk_scenario(kind):
    if kind == "30p_in":
        return _fill_base()
    if kind == "60p_a":
        s16 = 20000
        k = 10000
        b0 = 42000 + ((k * s16 + 0x8000) >> 16)
        fc = _fill_base(k=k, p60=1.0, pa8=9822, idx=425, row=10, rowcode=0x10000,
                        trow=42000, s16f0=s16, s16f1=s16 + 10, a7c=42000, a80=42000,
                        a84=42000, s74=b0, s4=b0, sb0=42081, sd0=42080, s78=0,
                        d58=2)
        return fc
    if kind == "60p_d":
        s16 = 20000
        pa8, p60, trow = 9822, 0.1, 30000
        m1 = trow + int((pa8 * s16) / 100000.0 / p60)
        fc = _fill_base(k=100, p60=p60, pa8=pa8, idx=313, row=7, rowcode=0x1000,
                        trow=trow, s16f0=s16, s16f1=s16, a7c=30000, a80=30000,
                        a84=30000, s74=m1, s4=m1, sb0=42081, sd0=41000, s78=0,
                        d58=4)
        return fc
    if kind == "60p_e":
        return _fill_base(mode=2, s74=45000, s4=45000, sb0=42081, sd0=40000, s78=0, d58=2)
    if kind == "60p_c":
        s16 = -20000
        trow = 45000
        m1 = trow + int((9822 * s16) / 100000.0 / 1.0)
        fc = _fill_base(k=10000, idx=425, row=10, rowcode=0x20000, trow=trow,
                        s16f0=s16, s16f1=s16, a7c=45000, a80=45000, a84=45000,
                        s74=m1, s4=m1, sb0=42081, sd0=42080, s78=0, d58=2)
        return fc
    if kind == "guard_bad":
        fc = _fill_base()
        fc.put64(S_PA + 0xC0, 0x2_0FD61E18)     # high32=2
        return fc
    if kind == "guard_mmio":
        fc = _fill_base()
        fc.put64(S_PA + 0xC0, 0x1_16003000)     # MMIO window
        return fc
    if kind == "guard_zero":
        fc = _fill_base()
        fc.put64(S_PA + 0xC0, 0)
        return fc
    raise ValueError(kind)


def human_summary(res):
    v, out = res.get("verdict", {}), []
    out.append("  conclusion=%s  cause=%s  codes=%s" % (v.get("conclusion"), v.get("cause"),
                                                        ",".join(v.get("codes", []))))
    for r in v.get("reasons", []):
        out.append("  " + r)
    if res.get("warnings"):
        out.append("  warnings=%s" % res["warnings"])
    if v.get("next"):
        out.append("  [next] " + v["next"])
    out.append("  [BAR] n48=%d cap_hit=%s skipped=%d errors=%d"
               % (res.get("n48", 0), res.get("cap_hit"), len(res.get("skipped", [])),
                  len(res.get("errors", []))))
    return "\n".join(out)


def self_test():
    FAIL, PASS = [], []

    def ck(n, c, d=""):
        (PASS if c else FAIL).append(n)
        print(("  [PASS] " if c else "  [FAIL] ") + n + (("  (" + str(d) + ")") if d and not c else ""))

    print("== read_pring self-test (offline FakeCam) ==")
    # 1) 30p in range
    fc = _mk_scenario("30p_in")
    r = read_all(fc)
    ck("30p_in：指针守卫通过、in_ring_base_range、slot0",
       r["p_ring"]["guard_ok"] and r["p_ring"]["in_ring_base_range"] is True
       and r["p_ring"]["pa"] == fmt_ptr(RING_BASE_VA + 0x3_00000000))
    ck("30p_in：T 复算 match(30000)、base 复算==rec、S74==mode1(f0)、IN_RANGE",
       r["recompute"]["T_match"] is True and r["recompute"]["Trow"] == 30000
       and r["recompute"]["base_exp0"] == r["recompute"]["rec_base0"]
       and r["recompute"]["mode1_f0"] == 28822
       and r["verdict"]["conclusion"] == "PRING_IN_RANGE", (r["recompute"], r["verdict"]))
    ck("30p_in：n48 约 70（<190）、无 errors/skipped、无写入",
       40 <= r["n48"] <= 120 and not r["errors"] and not r["skipped"] and fc.writes == 0,
       (r["n48"], len(r["errors"]), len(r["skipped"])))
    # 2) 60p A
    r = read_all(_mk_scenario("60p_a"))
    ck("60p_a：S74==base0（外域）、T 复算 match、根因 A_BASE_K_TERM、结论 PRING_A_BASE_EARLY",
       r["verdict"]["conclusion"] == "PRING_A_BASE_EARLY"
       and r["verdict"]["cause"] == "A_BASE_K_TERM"
       and r["recompute"]["T_match"] is True
       and r["recompute"]["base_exp0"] == r["recompute"]["rec_base0"], (r["verdict"], r["recompute"]))
    # 3) 60p D
    r = read_all(_mk_scenario("60p_d"))
    ck("60p_d：T 域内、mode1 复算==S+74>AC、根因 D_PD_TERM、结论 PRING_D_PD_TERM",
       r["recompute"]["Trow"] == 30000 and r["recompute"]["mode1_f0"] == 49644
       and r["verdict"]["cause"] == "D_PD_TERM"
       and r["verdict"]["conclusion"] == "PRING_D_PD_TERM", (r["verdict"], r["recompute"]))
    # 4) 60p C
    r = read_all(_mk_scenario("60p_c"))
    ck("60p_c：T=45000>AC/锚点异常、根因 C_T_EXTRAP、结论 PRING_C_T_EXTRAP",
       r["verdict"]["cause"] == "C_T_EXTRAP"
       and r["verdict"]["conclusion"] == "PRING_C_T_EXTRAP", r["verdict"])
    # 5) 60p E
    r = read_all(_mk_scenario("60p_e"))
    ck("60p_e：mode2、根因 E_MODE2、结论 PRING_E_MODE2",
       r["verdict"]["cause"] == "E_MODE2" and r["verdict"]["conclusion"] == "PRING_E_MODE2")
    # 6) guards
    r = read_all(_mk_scenario("guard_bad"))
    ck("guard_bad（high32=2）→ PRING_PTR_GUARD，不读环槽",
       r["verdict"]["conclusion"] == "PRING_PTR_GUARD" and "high32" in r["p_ring"]["guard_reason"])
    r = read_all(_mk_scenario("guard_mmio"))
    ck("guard_mmio（0x1_16003000）→ PRING_PTR_GUARD",
       r["verdict"]["conclusion"] == "PRING_PTR_GUARD" and "MMIO" in r["p_ring"]["guard_reason"])
    r = read_all(_mk_scenario("guard_zero"))
    ck("guard_zero（S+0xC0=0）→ PRING_PTR_GUARD",
       r["verdict"]["conclusion"] == "PRING_PTR_GUARD" and r["p_ring"]["guard_reason"] == "null-pointer")
    # 7) W02 gate
    r = read_all(_fill_base(w02=0x08, s74=45052, s4=45052, s78=0))
    ck("W02 bit3=1 → 根因 B_GATE_W02 / 结论 PRING_B_MODE / codes W02_GATE",
       r["verdict"]["cause"] == "B_GATE_W02" and r["verdict"]["conclusion"] == "PRING_B_MODE"
       and "W02_GATE" in r["verdict"]["codes"], r["verdict"])
    # 8) T mismatch
    fc = _fill_base()
    fc.put32(RING_BASE_VA + 0x3_00000000 + T_OFF + 4 * 7, 30500, 4)  # 存储 T 改成 30500
    r = read_all(fc)
    ck("T 存储与复算不符 → warnings 含 T[row] 复算；T_RECOMP_MISMATCH 概念",
       any("T[row] 复算" in w for w in r["warnings"]) and r["recompute"]["T_match"] is False,
       r["warnings"])
    # 9) sentinel / row invalid
    fc = _fill_base(s70=0x030B1329)
    r = read_all(fc)
    ck("S+70 哨兵：row_ok=False（idx=0x30b>778）、不读 rec/s16、warnings 提示哨兵",
       r["sel"]["row_ok"] is False and r["sel"]["sentinel"] is True
       and r["rec"]["face0"] == {} and any("哨兵" in w for w in r["warnings"]))
    # 10) cap48
    fc = _mk_scenario("30p_in")
    r = read_all(fc, cap48=5)
    ck("cap48=5：cap_hit=True，未崩，跳过项记录", r["cap_hit"] is True and len(r["skipped"]) > 0)
    # 11) json/human smoke
    js = json.dumps(read_all(_mk_scenario("30p_in")), ensure_ascii=False)
    ck("JSON 可序列化 & human_summary", len(js) > 1000 and "PRING_IN_RANGE" in human_summary(read_all(_mk_scenario("30p_in"))))
    print("== read_pring self-test：%d PASS / %d FAIL ==" % (len(PASS), len(FAIL)))
    return 0 if not FAIL else 1


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="S0b：服务模式只读 S+0xC0→P_ring 并复算 S+74/T/base（A–E）")
    ap.add_argument("--out", default=str(HERE / "read_pring.json"))
    ap.add_argument("--log", default=str(HERE / "read_pring.log"))
    ap.add_argument("--no-log", action="store_true")
    ap.add_argument("--cap48", type=int, default=190)
    ap.add_argument("--mode", default="60p_afzone2")
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--fake", choices=["30p_in", "60p_a", "60p_d", "60p_c", "60p_e",
                                       "guard_bad", "guard_mmio", "guard_zero"])
    ap.add_argument("--no-human", action="store_true")
    a = ap.parse_args(argv)
    if a.self_test:
        return self_test()
    if a.fake:
        cam = _mk_scenario(a.fake)
        res = read_all(cam, cap48=a.cap48)
        res["mode"] = "fake:" + a.fake
    else:
        try:
            import el3warm  # lazy
        except Exception as e:  # pragma: no cover
            print("ERROR: cannot import work/el3warm: %s: %s" % (type(e).__name__, e))
            return 2
        logpath = None if a.no_log else a.log
        try:
            cam = el3warm.Cam(logpath=logpath, cap48=a.cap48)
        except Exception as e:  # pragma: no cover
            print("ERROR: cannot open service-mode camera (04DA:2370): %s: %s" % (type(e).__name__, e))
            return 2
        res = read_all(cam, cap48=a.cap48)
        res["mode"] = "real:" + a.mode
        try:
            cam.close()
        except Exception:
            pass
    out = Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(res, ensure_ascii=False, indent=1), encoding="utf-8")
    if not a.no_human:
        print(human_summary(res))
    print("JSON -> %s" % out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
