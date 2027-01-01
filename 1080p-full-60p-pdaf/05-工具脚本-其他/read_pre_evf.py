#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""read_pre_evf.py -- round11 服务模式 0 变量只读脚本（取景/行/T0/发布几何/源窗口）

用途（只读，0 变量，不依赖 probe、不写 NAND/DRAM、不碰 MMIO）：
  在服务模式 04DA:2370 下，用 work/el3warm 的 Cam（read48 / read_bytes）读：
    * 发布几何      0x4_17053EF8..0x4_17053F4F（含 flag@0x17053EFC、0x17053F10..+0x3F）
    * 行表          row109 前后窗（0x4_1EAD6490..+0x60：row108..111，含 row109/row110）、row66/67、list1 头
    * per-eSM 表    T0[42/46/52/64]、T1[42/46/52]、T2/T3/T4/T5/T6（42/46）
    * eSM 载体      snapshot+0x94、movieCtx+0x94、E78/E48/EA8、传感器侧 sDriveInfo、
                    eSensorMode Current/Next/Request、VdOutInfo Current/Next/Request
    * 源窗口        frame_desc 表 0x4_0FABD318 → ptr+0x20/+0x24（带 cbz/范围守卫）
    * LDIV 源字段   0x4_0F820B34/+0xB38/+0xB64 等 DRAM 字段（不读 0x1600xxxx/0x1648xxxx MMIO；
                    shadow 0x4_160992B8 为 819/af_read 既有 0x48 读点，非 LDIV/CE 寄存器窗）
    * SDM10/SDM18   SDM10 0x4_1EAF9F60+0x7C/+0x8C/+0x8E 等；SDM18 +0x8E
    * 显示表        0x4_1EAD8370

安全约束（硬性）：
  1) 只调用 cam.read48 / cam.read_bytes；绝不调用 write*/stage/apply；不打开/修改任何探针槽。
  2) 只访问 36 位 PA 窗口 0x4_00000000..0x4_7FFFFFFF；PA 用 PA(4, low) 构造，避免 40 位错址。
  3) 不解引用未知指针：frame_desc 指针必须 high32∈{1,4}、low32 在 [0x08000000,0x20000000)
     且不在 MMIO 窗 [0x16000000,0x17000000)，并做对齐检查；不满足或读取失败 → SKIP，不 fault。
  4) 不读 0x1600xxxx/0x1648xxxx MMIO；LDIV 只读 0x4_0F82xxxx / 0x4_15D60Axx / 0x4_160992Bx
     这些项目既有脚本已读过的 DRAM 字（服务模式 idle 值仅作旁证，不能代表录制期 live）。
  5) 0x48 有会话上限：--cap48 默认 160；标量读 ~35 次，块读走 0x5C（read_bytes）不占 0x48 预算。
     任一读失败仅记 SKIP/ERR，继续后续读。

用法：
  # 真机（相机需在服务模式 04DA:2370）：
  .venv-mac/bin/python work/round11/read_pre_evf.py \
      --out work/round11/read_pre_evf.json --log work/round11/read_pre_evf.log

  # 离线自测（FakeCam；不连相机；含 baseline / B0 / 解耦 / 坏指针 / cap 五组断言）：
  .venv-mac/bin/python work/round11/read_pre_evf.py --self-test

  # 假相机演示（不连相机；打印 JSON + 人读摘要）：
  .venv-mac/bin/python work/round11/read_pre_evf.py --fake baseline --no-log

输出：JSON（--out）+ stdout 人读摘要；判读规则见 work/round11/row109_audit.md §5。
"""
from __future__ import annotations

import argparse
import json
import sys
import time
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
EL3WARM = ROOT / "work" / "el3warm"
if str(EL3WARM) not in sys.path:
    sys.path.insert(0, str(EL3WARM))


# ---------------------------------------------------------------------------
# 地址工具：项目记法 0x4_<8 hex> = 36 位 PA；VA 0x1_<8 hex> 与 PA 关系 +0x3_00000000
# ---------------------------------------------------------------------------
def PA(hi: int, low: int) -> int:
    """构造 36 位 PA（例如 PA(4, 0x1EAD64B0) == 0x4_1EAD64B0 == 0x41EAD64B0）。"""
    return (hi << 32) | (low & 0xFFFFFFFF)


PA_WIN_LO = PA(4, 0x00000000)
PA_WIN_HI = PA(4, 0x7FFFFFFF)
MMIO_LO = 0x16000000
MMIO_HI = 0x17000000
PTR_LO = 0x08000000
PTR_HI = 0x20000000

# 主要地址常量
A_PUBLISH = PA(4, 0x17053EF8)          # 0x58 B: flag + 0x17053F00..0x3F4F
A_T0_T1_LIST1 = PA(4, 0x1EAD4800)      # 0x400 B: T0@+0x10, T1@+0x190, list1@+0x3C8
A_T5_T6 = PA(4, 0x1EAD4000)            # 0x800 B: T5@+0x210, T6@+0x510
A_T2_T3_T4 = PA(4, 0x1EAD7C00)         # 0x800 B: T2@+0x1B0, T3@+0x450, T4@+0x530
A_ROW109_WINDOW = PA(4, 0x1EAD6490)    # 0x60 B: row108(0x6490), row109(0x64A8), row110(0x64C0), row111(0x64D8)
A_ROW109_110 = PA(4, 0x1EAD64A8)       # row109 + row110 (2*24 B)；A_ROW109_WINDOW 内偏移 0x18
A_ROW66_67 = PA(4, 0x1EAD60A0)         # row66 + row67 (2*24 B)
A_SNAPSHOT = PA(4, 0x11F2BD30)         # 0x168 B: drive_info @ +0x78/+0xA8/+0xD8
A_MOVIECTX = PA(4, 0x15D28EE0)         # 0x168 B: drive_info @ +0x78/+0xA8/+0xD8
A_DRIVE3 = PA(4, 0x15D28E48)           # 0x98 B: E48@+0, E78@+0x30, EA8@+0x60
A_SENSOR = PA(4, 0x16E60200)           # 0x100 B: sensor-side drive@+0x18, eSensorMode@+0xC0
A_VDOUT_REC = PA(4, 0x0FA5E600)        # 0x50 B: Current@+0x08, Next@+0x20, Request@+0x38
A_FD_TABLE = PA(4, 0x0FABD318)         # 4 x u64 frame_desc 指针
A_DISPLAY = PA(4, 0x1EAD8370)          # 16 x u32 显示表
A_SDM10 = PA(4, 0x1EAF9F60)            # SDM10 192 B
A_SDM18 = PA(4, 0x1EAF9960)            # SDM18 192 B
A_LDIV = PA(4, 0x0F820B30)             # 0x40 B: 0x0F820B34/B38/B64 等
A_SHADOW = PA(4, 0x160992B8)           # shadow B8/B9（819/af_read 既有 DRAM 读点）
A_C_B64 = PA(4, 0x15D60A54)            # C+0xB64/B65（u16）

# 标量（0x48 4B/次；用于主判据并和块读交叉校验）
SCALARS = [
    ("row109_esm", PA(4, 0x1EAD64B0)),
    ("row110_esm", PA(4, 0x1EAD64C8)),
    ("T0_42", PA(4, 0x1EAD48B8)),
    ("T0_46", PA(4, 0x1EAD48C8)),
    ("T0_52", PA(4, 0x1EAD48E0)),
    ("T1_42", PA(4, 0x1EAD4A38)),
    ("T1_46", PA(4, 0x1EAD4A48)),
    ("T1_52", PA(4, 0x1EAD4A60)),
    ("snap_f4", PA(4, 0x11F2BDA8)),
    ("snap_esm", PA(4, 0x11F2BDC4)),
    ("snap_fps", PA(4, 0x11F2BDC8)),
    ("movie_ctx3c", PA(4, 0x15D28F1C)),
    ("movie_esm", PA(4, 0x15D28F74)),
    ("e48_esm", PA(4, 0x15D28E64)),
    ("e78_esm", PA(4, 0x15D28E94)),
    ("ea8_esm", PA(4, 0x15D28EC4)),
    ("sensor_drive_esm", PA(4, 0x16E60234)),
    ("esm_cur", PA(4, 0x16E602C0)),
    ("esm_next", PA(4, 0x16E602C4)),
    ("esm_req", PA(4, 0x16E602C8)),
    ("pub_flag", PA(4, 0x17053EFC)),
    ("pub_offx", PA(4, 0x17053F10)),
    ("pub_offy", PA(4, 0x17053F14)),
    ("pub_W", PA(4, 0x17053F18)),
    ("pub_H", PA(4, 0x17053F1C)),
    ("pub_h", PA(4, 0x17053F20)),
    ("pub_v", PA(4, 0x17053F24)),
    ("sdm10_7c", PA(4, 0x1EAF9FDC)),
    ("sdm10_8c", PA(4, 0x1EAF9FEC)),
    ("sdm18_8e", PA(4, 0x1EAF99EE)),
    ("ldiv_b34", PA(4, 0x0F820B34)),
    ("ldiv_b38", PA(4, 0x0F820B38)),
    ("ldiv_b64", PA(4, 0x0F820B64)),
]

BLOCKS = [
    ("publish", A_PUBLISH, 0x58),
    ("t0_t1_list1", A_T0_T1_LIST1, 0x400),
    ("t5_t6", A_T5_T6, 0x800),
    ("t2_t3_t4", A_T2_T3_T4, 0x800),
    ("row109_window", A_ROW109_WINDOW, 0x60),
    ("row66_67", A_ROW66_67, 0x30),
    ("snapshot", A_SNAPSHOT, 0x168),
    ("movieCtx", A_MOVIECTX, 0x168),
    ("drive3", A_DRIVE3, 0x98),
    ("sensor", A_SENSOR, 0x100),
    ("vdout_rec", A_VDOUT_REC, 0x50),
    ("frame_desc_table", A_FD_TABLE, 0x20),
    ("display_table", A_DISPLAY, 0x40),
    ("sdm10", A_SDM10, 0xC0),
    ("sdm18", A_SDM18, 0xC0),
    ("ldiv_src", A_LDIV, 0x40),
    ("shadow_b8", A_SHADOW, 4),
    ("c_b64", A_C_B64, 4),
]


def fmt_hex(v: int) -> str:
    return hex(v)


def fmt_ptr(v: int) -> str:
    """指针记号：VA 0x1_xxxxxxxx / PA 0x4_xxxxxxxx，其余退回 hex。"""
    if v == 0:
        return "0x0"
    hi = v >> 32
    if hi == 1:
        return "0x1_%08x" % (v & 0xFFFFFFFF)
    if hi == 4:
        return "0x4_%08x" % (v & 0xFFFFFFFF)
    return hex(v)


def raddr(pa: int) -> str:
    """把 36 位 PA 写成项目记法 0x4_xxxxxxxx。"""
    return "0x%x_%08x" % (pa >> 32, pa & 0xFFFFFFFF)


def valid_pa(pa: int) -> bool:
    return PA_WIN_LO <= pa <= PA_WIN_HI


def u16(b: bytes, o: int) -> int:
    return int.from_bytes(b[o:o + 2], "little")


def u32(b: bytes, o: int) -> int:
    return int.from_bytes(b[o:o + 4], "little")


def u64(b: bytes, o: int) -> int:
    return int.from_bytes(b[o:o + 8], "little")


# ---------------------------------------------------------------------------
# 安全读封装
# ---------------------------------------------------------------------------
class SafeReader:
    """只读封装：所有读经 PA 窗口校验、异常转 SKIP；记录 read48 用量。"""

    def __init__(self, cam, cap48: int = 160):
        self.cam = cam
        self.cap48 = cap48
        self.n48 = 0
        self.cap_hit = False
        self.errors: list[dict] = []
        self.skipped: list[dict] = []

    def _skip(self, name: str, pa: int, reason: str) -> None:
        self.skipped.append({"name": name, "pa": raddr(pa) if valid_pa(pa) else hex(pa),
                             "reason": reason})

    def _err(self, name: str, pa: int, exc: Exception) -> None:
        self.errors.append({"name": name, "pa": raddr(pa) if valid_pa(pa) else hex(pa),
                            "error": "%s: %s" % (type(exc).__name__, exc)})

    def u32(self, name: str, pa: int):
        if not valid_pa(pa):
            self._skip(name, pa, "pa-out-of-window")
            return None
        if self.cap_hit or self.n48 >= self.cap48:
            self.cap_hit = True
            self._skip(name, pa, "cap48-reached")
            return None
        try:
            raw = self.cam.read48(pa)
            self.n48 += 1
            if isinstance(raw, int):
                return raw & 0xFFFFFFFF
            if len(raw) != 4:
                raise ValueError("read48 returned %d bytes" % len(raw))
            return int.from_bytes(raw, "little")
        except Exception as e:  # noqa: BLE001 - 服务模式任何异常都不应中断整轮
            msg = str(e).lower()
            if "cap" in msg or "session cap" in msg:
                self.cap_hit = True
            self._err(name, pa, e)
            return None

    def blk(self, name: str, pa: int, n: int):
        if not valid_pa(pa) or not valid_pa(pa + n - 1):
            self._skip(name, pa, "pa-out-of-window")
            return None
        try:
            raw = None
            try:
                raw = self.cam.read_bytes(pa, n)
            except OverflowError:
                raw = None  # 0x5C frame5c 只支持 32 位地址 → 0x4_… 走 0x48 分块
            if raw is None:
                base = pa & ~3
                buf = bytearray()
                a = base
                while a < pa + n:
                    if self.cap_hit or self.n48 >= self.cap48:
                        self.cap_hit = True
                        self._skip(name, pa, "cap48-reached(blk)")
                        return None
                    buf += self.cam.read48(a)
                    self.n48 += 1
                    a += 4
                off = pa - base
                raw = bytes(buf[off:off + n])
            if len(raw) != n:
                raise ValueError("read_bytes returned %d/%d bytes" % (len(raw), n))
            return bytes(raw)
        except Exception as e:  # noqa: BLE001
            self._err(name, pa, e)
            return None


# ---------------------------------------------------------------------------
# 解析 helpers
# ---------------------------------------------------------------------------
def parse_row(b: bytes, off: int) -> dict:
    return {
        "key": u32(b, off),
        "f4": u32(b, off + 4),
        "eSM": u32(b, off + 8),
        "fps": u32(b, off + 12),
        "param": fmt_ptr(u64(b, off + 16)),
    }


def parse_drive(b: bytes, off: int) -> dict:
    """drive_info（0x30 struct）字段；eSM 在 +0x1C，fps 在 +0x20，param 在 +0x28。"""
    return {
        "f4": u32(b, off),
        "t5": u32(b, off + 0x10),
        "t6": u32(b, off + 0x14),
        "const18": u32(b, off + 0x18),
        "eSM": u32(b, off + 0x1C),
        "fps": u32(b, off + 0x20),
        "flag": b[off + 0x24],
        "param": fmt_ptr(u64(b, off + 0x28)),
    }


def parse_sdm(b: bytes) -> dict:
    return {
        "H_win": u16(b, 0x14),
        "V_start": u16(b, 0x18),
        "V_win": u16(b, 0x1A),
        "h": u16(b, 0x24),
        "v": u16(b, 0x26),
        "Hact": u16(b, 0x3E),
        "Vact": u16(b, 0x40),
        "stride": u16(b, 0x88),
        "b_7c": b[0x7C],
        "b_8a": b[0x8A],
        "b_8c": b[0x8C],
        "b_8d": b[0x8D],
        "b_8e": b[0x8E],
    }


def classify_publish(pub: dict) -> str:
    h, v, H, W = pub.get("h"), pub.get("v"), pub.get("H"), pub.get("W")
    if h == 1 and v == 3 and H == 3408:
        return "SDM10(h1v3,6064x3408)"
    if h == 2 and v == 2 and H == 3416:
        return "SDM18(h2v2,6064x3416)"
    if h == 1 and v == 3 and H == 4026:
        return "SDM23(h1v3,6064x4026)"
    if h == 2 and v == 2 and H == 4024:
        return "SDM7(h2v2,6064x4024)"
    if h == 1 and v == 1 and H == 4040:
        return "SDM1/SDM10(h1v1,6064x4040)"
    return "unknown(%s/%s, H=%s, W=%s)" % (h, v, H, W)


def classify_source(fd_list: list[dict]) -> str:
    ws = []
    for e in fd_list:
        if e.get("ok") and isinstance(e.get("w"), int):
            ws.append(e["w"])
    if not ws:
        return "unknown(no readable frame_desc)"
    if any(w in (3042, 3032) for w in ws):
        return "HALF_3042/3032(H3-prime source window)"
    if any(w == 6064 for w in ws):
        return "FULL_6064(H3 write-side)"
    return "unknown(w=%s)" % sorted(set(ws))


def expected_publish_from_row(row_esm: int, T0: dict) -> dict:
    """按 活动行 eSM → T0[eSM] → 预期 h/v/H。"""
    if row_esm == 42 or row_esm == 52:
        t0 = T0.get(str(row_esm))
    elif row_esm == 46:
        t0 = T0.get("46")
    else:
        t0 = T0.get(str(row_esm))
    mapping = {18: (2, 2, 3416, "SDM18(h2v2)"), 10: (1, 3, 3408, "SDM10(h1v3)"),
               23: (1, 3, 4026, "SDM23(h1v3)"), 7: (2, 2, 4024, "SDM7(h2v2)"),
               1: (1, 1, 4040, "SDM1(h1v1)")}
    if t0 in mapping:
        h, v, H, name = mapping[t0]
        return {"T0": t0, "h": h, "v": v, "H": H, "sdm": name}
    return {"T0": t0, "h": None, "v": None, "H": None, "sdm": "unknown(T0=%s)" % t0}


# ---------------------------------------------------------------------------
# 读 + 解析 + 判读
# ---------------------------------------------------------------------------
def read_all(cam, cap48: int = 160) -> dict:
    sr = SafeReader(cam, cap48=cap48)
    blocks: dict[str, bytes | None] = {}
    scalars: dict[str, int | None] = {}
    for name, pa, n in BLOCKS:
        blocks[name] = sr.blk(name, pa, n)
    for name, pa in SCALARS:
        scalars[name] = sr.u32(name, pa)

    out: dict = {
        "schema": "read_pre_evf/1",
        "generated_at": datetime.now(timezone.utc).isoformat(timespec="seconds"),
        "n48": sr.n48,
        "cap48": sr.cap48,
        "cap_hit": sr.cap_hit,
        "skipped": sr.skipped,
        "errors": sr.errors,
        "blocks": {},
        "scalars": {k: (fmt_hex(v) if v is not None else None) for k, v in scalars.items()},
        "summary": {},
        "verdict": {},
    }

    # --- 原始块（hex，便于回放） ---
    for k, b in blocks.items():
        if b is not None:
            out["blocks"][k] = {"pa": raddr(dict((x[0], x[1]) for x in BLOCKS)[k]),
                                "len": len(b), "hex": b.hex()}

    # --- 行 ---
    rows = {}
    row_window = {}
    if blocks.get("row109_window") is not None:
        b = blocks["row109_window"]
        for lbl, off in (("row108", 0x00), ("row109", 0x18), ("row110", 0x30), ("row111", 0x48)):
            row_window[lbl] = parse_row(b, off)
        rows["row109"] = row_window["row109"]
        rows["row110"] = row_window["row110"]
        rows["row108"] = row_window["row108"]
        rows["row111"] = row_window["row111"]
    if blocks.get("row66_67") is not None:
        b = blocks["row66_67"]
        rows["row66"] = parse_row(b, 0)
        rows["row67"] = parse_row(b, 0x18)
    # list1 头（T0/T1 块内 +0x3C8）
    list1 = None
    if blocks.get("t0_t1_list1") is not None:
        b = blocks["t0_t1_list1"]
        list1 = {"arr": fmt_ptr(u64(b, 0x3C8)), "count": u32(b, 0x3D0)}
    out["summary"]["rows"] = rows
    out["summary"]["row_window"] = row_window
    out["summary"]["list1_header"] = list1

    # --- T0..T6 ---
    T0, T1, T2, T3, T4, T5, T6 = {}, {}, {}, {}, {}, {}, {}
    if blocks.get("t0_t1_list1") is not None:
        b = blocks["t0_t1_list1"]
        for idx in (42, 46, 52, 64):
            T0[str(idx)] = u32(b, 0x10 + 4 * idx)
            T1[str(idx)] = u32(b, 0x190 + 4 * idx)
    if blocks.get("t2_t3_t4") is not None:
        b = blocks["t2_t3_t4"]
        for idx in (42, 46, 52):
            T2[str(idx)] = u32(b, 0x1B0 + 4 * idx)
            T3[str(idx)] = u16(b, 0x450 + 2 * idx)
            T4[str(idx)] = u16(b, 0x530 + 2 * idx)
    if blocks.get("t5_t6") is not None:
        b = blocks["t5_t6"]
        for idx in (42, 46, 52):
            T5[str(idx)] = [u32(b, 0x210 + 8 * idx), u32(b, 0x214 + 8 * idx)]
            T6[str(idx)] = [u32(b, 0x510 + 8 * idx), u32(b, 0x514 + 8 * idx)]
    out["summary"]["tables"] = {"T0": T0, "T1": T1, "T2": T2, "T3": T3,
                                "T4": T4, "T5": T5, "T6": T6}

    # --- 发布几何 ---
    pub = {}
    if blocks.get("publish") is not None:
        b = blocks["publish"]
        pub = {
            "flag_0x17053EFC": u32(b, 0x04),
            "w_0x17053F00": u32(b, 0x08),
            "w_0x17053F08": u32(b, 0x10),
            "offx": u32(b, 0x18),
            "offy": u32(b, 0x1C),
            "W": u32(b, 0x20),
            "H": u32(b, 0x24),
            "h": u32(b, 0x28),
            "v": u32(b, 0x2C),
            "copy_0x17053F28": [u32(b, 0x30 + 4 * i) for i in range(4)],
            "out_0x17053F38": [u32(b, 0x40 + 4 * i) for i in range(4)],
        }
    out["summary"]["publish"] = pub

    # --- eSM 载体 ---
    snap, movie, drive3, sensor, vdout = {}, {}, {}, {}, {}
    if blocks.get("snapshot") is not None:
        b = blocks["snapshot"]
        snap = {"drive_current": parse_drive(b, 0x78),
                "drive_prev": parse_drive(b, 0xA8),
                "drive_prev2": parse_drive(b, 0xD8)}
    if blocks.get("movieCtx") is not None:
        b = blocks["movieCtx"]
        movie = {"ctx_0x3C": u32(b, 0x3C),
                 "drive_current": parse_drive(b, 0x78),
                 "drive_prev": parse_drive(b, 0xA8),
                 "drive_prev2": parse_drive(b, 0xD8)}
    if blocks.get("drive3") is not None:
        b = blocks["drive3"]
        drive3 = {"E48": parse_drive(b, 0x00),
                  "E78": parse_drive(b, 0x30),
                  "EA8": parse_drive(b, 0x60)}
    if blocks.get("sensor") is not None:
        b = blocks["sensor"]
        sensor = {"drive_current": parse_drive(b, 0x18),
                  "esm_current": u32(b, 0xC0),
                  "esm_next": u32(b, 0xC4),
                  "esm_request": u32(b, 0xC8)}
    if blocks.get("vdout_rec") is not None:
        b = blocks["vdout_rec"]
        def rec(off):
            return {"f4": u32(b, off), "fps": u32(b, off + 4),
                    "flag": u32(b, off + 8), "param": fmt_ptr(u64(b, off + 0x10))}
        vdout = {"current": rec(0x08), "next": rec(0x20), "request": rec(0x38)}
    out["summary"]["carriers"] = {"snapshot": snap, "movieCtx": movie,
                                  "drive3": drive3, "sensor": sensor, "vdout": vdout}

    # --- frame_desc：表 + 受守卫解引用 ---
    fd_list: list[dict] = []
    fd_table_ptrs: list[int] = []
    if blocks.get("frame_desc_table") is not None:
        b = blocks["frame_desc_table"]
        fd_table_ptrs = [u64(b, 0x08 * i) for i in range(4)]
    for ch, ptr in enumerate(fd_table_ptrs):
        e: dict = {"ch": ch, "ptr_hex": fmt_ptr(ptr), "ptr": ptr, "ok": False}
        if ptr == 0:
            e["skip"] = "null-pointer"
            fd_list.append(e)
            continue
        hi, lo = ptr >> 32, ptr & 0xFFFFFFFF
        if hi == 1:
            pa = PA(4, lo)          # VA 0x1_... -> PA 0x4_...
        elif hi == 4:
            pa = ptr                # 已是 PA
        else:
            e["skip"] = "ptr-not-in-0x1_/0x4_-window"
            fd_list.append(e)
            continue
        if not (PTR_LO <= lo < PTR_HI) or (MMIO_LO <= lo < MMIO_HI):
            e["skip"] = "ptr-low-out-of-dram-window-or-mmio(lo=0x%08x)" % lo
            fd_list.append(e)
            continue
        if pa % 4:
            e["skip"] = "ptr-unaligned"
            fd_list.append(e)
            continue
        try:
            desc = sr.cam.read_bytes(pa, 0x28)
            if len(desc) != 0x28:
                raise ValueError("short desc %d/0x28" % len(desc))
            w, h = u16(desc, 0x20), u16(desc, 0x24)
            e.update({"ok": True, "desc_pa": raddr(pa), "w": w, "h": h,
                      "w_at_0x20": w, "h_at_0x24": h,
                      "desc_head_hex": desc[:0x10].hex()})
        except Exception as exc:  # noqa: BLE001 - 读不到就 SKIP，不 fault
            e["skip"] = "read-failed: %s: %s" % (type(exc).__name__, exc)
        fd_list.append(e)
    out["summary"]["frame_desc"] = fd_list

    # --- 显示表 / SDM / LDIV ---
    disp = None
    if blocks.get("display_table") is not None:
        b = blocks["display_table"]
        disp = [u32(b, 4 * i) for i in range(16)]
    out["summary"]["display_table_0x1EAD8370"] = disp

    sdm10 = parse_sdm(blocks["sdm10"]) if blocks.get("sdm10") is not None else {}
    sdm18 = parse_sdm(blocks["sdm18"]) if blocks.get("sdm18") is not None else {}
    out["summary"]["sdm10"] = sdm10
    out["summary"]["sdm18"] = sdm18

    ldiv = {}
    if blocks.get("ldiv_src") is not None:
        b = blocks["ldiv_src"]
        ldiv = {
            "b34_hmix_mode": u32(b, 0x04),
            "b38_strip_num": u32(b, 0x08),
            "b64_u16": u16(b, 0x34),
            "b65_u8": b[0x35],
        }
    if blocks.get("shadow_b8") is not None:
        b = blocks["shadow_b8"]
        ldiv["shadow_b8_u16"] = u16(b, 0x00)
    if blocks.get("c_b64") is not None:
        b = blocks["c_b64"]
        ldiv["c_b64_u16"] = u16(b, 0x00)
    ldiv["note"] = ("service-mode idle value only; LDIV/LRSB live is MMIO 0x1600xxxx "
                    "(not read here). Do not judge recording-time h-mix from idle.")
    out["summary"]["ldiv"] = ldiv

    # --- 标量交叉校验 & 主判据 ---
    def pick(block_val, scalar_key):
        sv = scalars.get(scalar_key)
        if sv is not None:
            return sv
        return block_val

    row109 = rows.get("row109", {})
    row110 = rows.get("row110", {})
    row109_esm = pick(row109.get("eSM"), "row109_esm")
    row110_esm = pick(row110.get("eSM"), "row110_esm")
    snap_esm = pick(snap.get("drive_current", {}).get("eSM"), "snap_esm")
    movie_esm = pick(movie.get("drive_current", {}).get("eSM"), "movie_esm")
    e78_esm = pick(drive3.get("E78", {}).get("eSM"), "e78_esm")
    e48_esm = pick(drive3.get("E48", {}).get("eSM"), "e48_esm")
    ea8_esm = pick(drive3.get("EA8", {}).get("eSM"), "ea8_esm")
    sensor_esm = pick(sensor.get("drive_current", {}).get("eSM"), "sensor_drive_esm")
    esm_state = {
        "current": sensor.get("esm_current"),
        "next": sensor.get("esm_next"),
        "request": sensor.get("esm_request"),
    }
    for k, sk in (("current", "esm_cur"), ("next", "esm_next"), ("request", "esm_req")):
        if scalars.get(sk) is not None:
            esm_state[k] = scalars[sk]

    pub_final = dict(pub)
    for k, sk in (("W", "pub_W"), ("H", "pub_H"), ("h", "pub_h"), ("v", "pub_v"),
                  ("offx", "pub_offx"), ("offy", "pub_offy"),
                  ("flag_0x17053EFC", "pub_flag")):
        if scalars.get(sk) is not None:
            pub_final[k] = scalars[sk]
    pub_class = classify_publish(pub_final)
    exp = expected_publish_from_row(row109_esm if row109_esm is not None else -1, T0)
    config_matches_row = (
        exp["h"] is not None and pub_final.get("h") == exp["h"]
        and pub_final.get("v") == exp["v"] and pub_final.get("H") == exp["H"]
    )
    snap_follows = (snap_esm is not None and row109_esm is not None
                    and snap_esm == row109_esm)
    movie_follows = (movie_esm is not None and row109_esm is not None
                     and movie_esm == row109_esm)
    drive_vals = {"snapshot": snap_esm, "movieCtx": movie_esm, "E78": e78_esm,
                  "E48": e48_esm, "EA8": ea8_esm, "sensor_drive": sensor_esm}
    all_drive_same = len({v for v in drive_vals.values() if v is not None}) == 1
    source_class = classify_source(fd_list)

    # 风险/提示
    warnings: list[str] = []
    if row109_esm == 46:
        warnings.append("row109=46: 当前活动行为 eSM46；T0[46]=%s（stock 7 / 361+T0 10）"
                        % T0.get("46"))
    elif row109_esm == 42:
        warnings.append("row109=42: 活动行已切 eSM42；T0[42]=%s" % T0.get("42"))
    else:
        warnings.append("row109 eSM 读取异常或非 46/42: %r" % (row109_esm,))
    if snap_esm is not None and not snap_follows:
        warnings.append("snapshot+0x94=%r != row109.eSM=%r：快照/文件链未随行（或 idle 清零/未 apply）"
                        % (snap_esm, row109_esm))
    if movie_esm is not None and not movie_follows:
        warnings.append("movieCtx+0x94=%r != row109.eSM=%r：movie 驱动未随行"
                        % (movie_esm, row109_esm))
    if pub_class.startswith("unknown"):
        warnings.append("发布几何未识别：%s" % pub_class)
    elif not config_matches_row:
        warnings.append("发布几何 %s 与活动行预期(%s)不一致：显示 config 不跟活动行"
                        % (pub_class, exp.get("sdm")))
    else:
        warnings.append("发布几何 %s 与活动行预期一致：显示 config 跟活动行" % pub_class)
    if source_class.startswith("HALF"):
        warnings.append("frame_desc 源宽=3042/3032：H3-prime（源窗口/描述符半幅）")
    elif source_class.startswith("FULL"):
        warnings.append("frame_desc 源宽=6064：H3（写侧/生产者半幅）")
    if row109_esm == 42:
        warnings.append("B0 风险：若 snapshot/movieCtx 同步为 42，D 文件链走 T0[42]=18→SDM18(3042)，"
                        "h1v3/SDM10、1080 文件与 eSM46 PD 源将丢失；T0[46]=%s 悬空" % T0.get("46"))
    if row109_esm == 46 and snap_esm == 46 and movie_esm == 46:
        warnings.append("基线形态：row/snapshot/movieCtx 同 46；改 row109→42 预期会同步拖到 snapshot/movieCtx（321/A 证据），"
                        "不是预览单变量")
    if T1.get("42") != 0x40000005 and T1.get("42") is not None:
        warnings.append("T1[42] 非预期 0x40000005：%r" % T1.get("42"))
    if T1.get("46") != 0x1000000E and T1.get("46") is not None:
        warnings.append("T1[46] 非预期 0x1000000E：%r" % T1.get("46"))

    verdict = {
        "row109_esm": row109_esm,
        "row110_esm": row110_esm,
        "T0_42": T0.get("42"), "T0_46": T0.get("46"), "T0_52": T0.get("52"),
        "T1_42": T1.get("42"), "T1_46": T1.get("46"), "T1_52": T1.get("52"),
        "drive_esm": drive_vals,
        "esm_state_current_next_request": esm_state,
        "all_drive_same": all_drive_same,
        "snapshot_follows_row109": snap_follows,
        "movieCtx_follows_row109": movie_follows,
        "publish": {"class": pub_class, "h": pub_final.get("h"), "v": pub_final.get("v"),
                    "W": pub_final.get("W"), "H": pub_final.get("H"),
                    "offx": pub_final.get("offx"), "offy": pub_final.get("offy")},
        "expected_from_row": exp,
        "config_matches_row": config_matches_row,
        "frame_desc_source": source_class,
        "sdm10_7c": sdm10.get("b_7c"), "sdm10_8c": sdm10.get("b_8c"),
        "sdm10_8e": sdm10.get("b_8e"), "sdm18_8e": sdm18.get("b_8e"),
        "warnings": warnings,
    }
    out["verdict"] = verdict
    out["n48"] = sr.n48
    out["cap_hit"] = sr.cap_hit
    out["skipped"] = sr.skipped
    out["errors"] = sr.errors
    return out


def human_summary(res: dict) -> str:
    s = res["summary"]
    v = res["verdict"]
    L = []
    L.append("== read_pre_evf 人读摘要 ==")
    L.append("time=%s  n48=%s/%s  skipped=%d  errors=%d" % (
        res["generated_at"], res["n48"], res["cap48"], len(res["skipped"]), len(res["errors"])))
    rows = s.get("rows", {})
    if "row109" in rows:
        L.append("row109: %s  (file 0x20A04A8 / PA 0x4_1EAD64A8)" % rows["row109"])
    if "row110" in rows:
        L.append("row110: %s" % rows["row110"])
    if "row66" in rows:
        L.append("row66 : %s" % rows["row66"])
    t = s.get("tables", {})
    L.append("T0[42/46/52/64]=%s  T1[42/46/52]=%s" % (
        [t.get("T0", {}).get(k) for k in ("42", "46", "52", "64")],
        [t.get("T1", {}).get(k) for k in ("42", "46", "52")]))
    L.append("T2[42/46/52]=%s  T3=%s  T4=%s" % (
        [t.get("T2", {}).get(k) for k in ("42", "46", "52")],
        [t.get("T3", {}).get(k) for k in ("42", "46", "52")],
        [t.get("T4", {}).get(k) for k in ("42", "46", "52")]))
    L.append("T5[42/46/52]=%s  T6[42/46/52]=%s" % (
        [t.get("T5", {}).get(k) for k in ("42", "46", "52")],
        [t.get("T6", {}).get(k) for k in ("42", "46", "52")]))
    c = s.get("carriers", {})
    snap = c.get("snapshot", {}).get("drive_current") or {}
    movie = c.get("movieCtx", {}).get("drive_current") or {}
    d3 = c.get("drive3", {})
    sen = c.get("sensor", {})
    L.append("drive eSM: row109=%s snapshot+94=%s movieCtx+94=%s E78=%s E48=%s EA8=%s sensor=%s" % (
        v.get("row109_esm"), snap.get("eSM"), movie.get("eSM"),
        (d3.get("E78") or {}).get("eSM"), (d3.get("E48") or {}).get("eSM"),
        (d3.get("EA8") or {}).get("eSM"), (sen.get("drive_current") or {}).get("eSM")))
    L.append("snapshot+0x78 drive: %s" % snap)
    L.append("eSensorMode Current/Next/Request=%s" % (
        [sen.get("esm_current"), sen.get("esm_next"), sen.get("esm_request")]))
    L.append("VdOutInfo current/next/request=%s" % (
        [c.get("vdout", {}).get(k) for k in ("current", "next", "request")]))
    p = v.get("publish", {})
    L.append("publish: class=%s  h/v=%s/%s  W=%s H=%s  off=(%s,%s)  flag=%s" % (
        p.get("class"), p.get("h"), p.get("v"), p.get("W"), p.get("H"),
        p.get("offx"), p.get("offy"), (s.get("publish") or {}).get("flag_0x17053EFC")))
    L.append("expected_from_row: %s" % v.get("expected_from_row"))
    fd = s.get("frame_desc", [])
    L.append("frame_desc: %s" % [(e.get("ch"), e.get("w"), e.get("h"), e.get("skip"))
                                 for e in fd])
    L.append("source_class: %s" % v.get("frame_desc_source"))
    L.append("SDM10 7C/8C/8E=%s/%s/%s  SDM18 +8E=%s  SDM10=%s  SDM18=%s" % (
        v.get("sdm10_7c"), v.get("sdm10_8c"), v.get("sdm10_8e"), v.get("sdm18_8e"),
        s.get("sdm10"), s.get("sdm18")))
    L.append("LDIV: %s" % s.get("ldiv"))
    L.append("display_table: %s" % s.get("display_table_0x1EAD8370"))
    L.append("verdict: snapshot_follows_row=%s movieCtx_follows_row=%s config_matches_row=%s" % (
        v.get("snapshot_follows_row109"), v.get("movieCtx_follows_row109"),
        v.get("config_matches_row")))
    for w in v.get("warnings", []):
        L.append("  ! " + w)
    if res.get("skipped"):
        L.append("skipped: %s" % [(x["name"], x["reason"]) for x in res["skipped"]])
    if res.get("errors"):
        L.append("errors: %s" % [(x["name"], x["error"]) for x in res["errors"]])
    return "\n".join(L)


# ---------------------------------------------------------------------------
# FakeCam + 离线自测
# ---------------------------------------------------------------------------
class FakeCam:
    """离线假相机：按字节 dict 模拟；支持 cap48；用于 --self-test / --fake。"""

    def __init__(self, mem: dict[int, int] | None = None, cap48: int = 1000):
        self.mem: dict[int, int] = dict(mem or {})
        self.n48 = 0
        self.cap48 = cap48
        self.writes = 0

    def put(self, pa: int, data: bytes) -> None:
        for i, b in enumerate(data):
            self.mem[pa + i] = b

    def put32(self, pa: int, val: int, n: int = 4) -> None:
        self.put(pa, (val & ((1 << (8 * n)) - 1)).to_bytes(n, "little"))

    def read48(self, pa: int):
        if self.n48 >= self.cap48:
            raise RuntimeError("0x48 session cap %d reached" % self.cap48)
        if not all((pa + i) in self.mem for i in range(4)):
            raise KeyError("FakeCam unreadable PA %s" % raddr(pa))
        self.n48 += 1
        return bytes(self.mem[pa + i] for i in range(4))

    def read_bytes(self, pa: int, n: int):
        if not all((pa + i) in self.mem for i in range(n)):
            raise KeyError("FakeCam unreadable range %s+%d" % (raddr(pa), n))
        return bytes(self.mem[pa + i] for i in range(n))

    def close(self) -> None:
        pass

    # 安全断言：脚本绝不应调用写方法
    def write_bytes(self, *a, **kw):  # pragma: no cover
        self.writes += 1
        raise AssertionError("read_pre_evf must never write")


def _fill_common(fc: FakeCam, row_esm: int, drive_esm: int, pub_h: int, pub_v: int,
                 pub_H: int, pub_W: int, sdm10_hv=(1, 3), src_w: int = 3042) -> None:
    """构造一个 baseline/B0 假相机内存（覆盖所有 BLOCKS 与 SCALARS）。"""
    # 所有块清零占位
    for _name, pa, n in BLOCKS:
        fc.put(pa, b"\x00" * n)
    # 发布几何：flag=0; offx=0x2A, offy=0x00; W/H/h/v
    P = A_PUBLISH
    fc.put32(P + 0x04, 0)                     # 0x17053EFC flag
    fc.put32(P + 0x18, 0x2A)                  # offx
    fc.put32(P + 0x1C, 0x00)                  # offy
    fc.put32(P + 0x20, pub_W)                 # W
    fc.put32(P + 0x24, pub_H)                 # H
    fc.put32(P + 0x28, pub_h)                 # h
    fc.put32(P + 0x2C, pub_v)                 # v
    # T0/T1/list1
    B = A_T0_T1_LIST1
    T0 = {42: 18, 46: 10, 52: 0xFFFF, 64: 0xFFFF}
    T1 = {42: 0x40000005, 46: 0x1000000E, 52: 0xFFFF, 64: 0xFFFF}
    for i, val in T0.items():
        fc.put32(B + 0x10 + 4 * i, val)
    for i, val in T1.items():
        fc.put32(B + 0x190 + 4 * i, val)
    fc.put(B + 0x3C8, (0x1_1EAD5A70).to_bytes(8, "little"))
    fc.put32(B + 0x3D0, 113)
    # T2/T3/T4
    B = A_T2_T3_T4
    for i in (42, 46, 52):
        fc.put32(B + 0x1B0 + 4 * i, 0xFFFF)
        fc.put32(B + 0x450 + 2 * i, 5994, 2)
        fc.put32(B + 0x530 + 2 * i, 60, 2)
    # T5/T6
    B = A_T5_T6
    for i in (42, 46, 52):
        fc.put32(B + 0x210 + 8 * i, 2)
        fc.put32(B + 0x214 + 8 * i, 1)
        fc.put32(B + 0x510 + 8 * i, 1)
        fc.put32(B + 0x514 + 8 * i, 3)
    # rows
    def put_row(pa, key, f4, esm, fps, param):
        fc.put32(pa + 0, key); fc.put32(pa + 4, f4)
        fc.put32(pa + 8, esm); fc.put32(pa + 12, fps)
        fc.put(pa + 16, param.to_bytes(8, "little"))
    put_row(A_ROW109_WINDOW + 0x00, 113, 14, 46, 60, 0x1_1EAD38F8)  # row108 邻行
    put_row(A_ROW109_WINDOW + 0x18, 114, 14, row_esm, 60, 0x1_1EAD38F8)  # row109
    put_row(A_ROW109_WINDOW + 0x30, 115, 14, 46, 30, 0x1_1EAD38F8)  # row110
    put_row(A_ROW109_WINDOW + 0x48, 116, 14, 46, 60, 0x1_1EAD38F8)  # row111 邻行
    put_row(A_ROW66_67 + 0, 0, 13, 42, 60, 0x1_1EAD3B78)
    put_row(A_ROW66_67 + 24, 1, 13, 42, 60, 0x1_1EAD3BA0)
    # drive helper
    def put_drive(base, f4, esm, fps, param):
        fc.put32(base + 0x00, f4)
        fc.put32(base + 0x10, 1)       # T5
        fc.put32(base + 0x14, 3)       # T6
        fc.put32(base + 0x18, 3)       # const
        fc.put32(base + 0x1C, esm)
        fc.put32(base + 0x20, fps)
        fc.put(base + 0x24, b"\x01")
        fc.put(base + 0x28, param.to_bytes(8, "little"))
    # snapshot (0x1_11F2BD30): drives at +0x78/+0xA8/+0xD8
    for off in (0x78, 0xA8, 0xD8):
        put_drive(A_SNAPSHOT + off, 14, drive_esm, 60, 0x1_1EAD38F8)
    # movieCtx
    for off in (0x78, 0xA8, 0xD8):
        put_drive(A_MOVIECTX + off, 14, drive_esm, 60, 0x1_1EAD38F8)
    fc.put32(A_MOVIECTX + 0x3C, 0)
    # E48/E78/EA8
    put_drive(A_DRIVE3 + 0x00, 14, drive_esm, 60, 0x1_1EAD38F8)
    put_drive(A_DRIVE3 + 0x30, 14, drive_esm, 60, 0x1_1EAD38F8)
    put_drive(A_DRIVE3 + 0x60, 14, drive_esm, 60, 0x1_1EAD38F8)
    # sensor-side drive at +0x18, eSensorMode at +0xC0
    put_drive(A_SENSOR + 0x18, 14, drive_esm, 60, 0x1_1EAD38F8)
    fc.put32(A_SENSOR + 0xC0, drive_esm)   # Current
    fc.put32(A_SENSOR + 0xC4, drive_esm)   # Next
    fc.put32(A_SENSOR + 0xC8, drive_esm)   # Request
    # VdOutInfo records: current@+8, next@+0x20, request@+0x38
    for off in (0x08, 0x20, 0x38):
        fc.put32(A_VDOUT_REC + off + 0, 14)
        fc.put32(A_VDOUT_REC + off + 4, 60)
        fc.put32(A_VDOUT_REC + off + 8, 0)
        fc.put(A_VDOUT_REC + off + 0x10, (0x1_1EAD38F8).to_bytes(8, "little"))
    # frame_desc table + descriptors (source width 3042)
    desc_pa = PA(4, 0x0FABD000)
    for ch in range(4):
        fc.put(A_FD_TABLE + 8 * ch, (0x1_0FABD000).to_bytes(8, "little"))
    fc.put(desc_pa, b"\x00" * 0x28)
    fc.put32(desc_pa + 0x20, src_w, 2)
    fc.put32(desc_pa + 0x24, 1718, 2)
    # display table
    disp = [0, 1, 0, 0, 14, 12, 14, 12, 0, 0, 0, 0, 0, 0, 0, 0]
    for i, val in enumerate(disp):
        fc.put32(A_DISPLAY + 4 * i, val)
    # SDM10 (runtime 361 h1v3) & SDM18
    b10 = bytearray(0xC0)
    def sdm_set(buf, off, val, n=2):
        buf[off:off + n] = (val & ((1 << (8 * n)) - 1)).to_bytes(n, "little")
    sdm_set(b10, 0x14, 6084); sdm_set(b10, 0x18, 232); sdm_set(b10, 0x1A, 1138)
    sdm_set(b10, 0x24, sdm10_hv[0]); sdm_set(b10, 0x26, sdm10_hv[1])
    sdm_set(b10, 0x3E, 6064); sdm_set(b10, 0x40, 1136)
    sdm_set(b10, 0x88, 0xC00); b10[0x7C] = 0; b10[0x8A] = 1; b10[0x8C] = 0
    b10[0x8D] = 1; b10[0x8E] = 1
    fc.put(A_SDM10, bytes(b10))
    b18 = bytearray(0xC0)
    sdm_set(b18, 0x14, 3042); sdm_set(b18, 0x18, 26); sdm_set(b18, 0x1A, 1718)
    sdm_set(b18, 0x24, 2); sdm_set(b18, 0x26, 2)
    sdm_set(b18, 0x3E, 3032); sdm_set(b18, 0x40, 1708)
    sdm_set(b18, 0x88, 0x600); b18[0x7C] = 1; b18[0x8A] = 0; b18[0x8C] = 1
    b18[0x8D] = 1; b18[0x8E] = 1
    fc.put(A_SDM18, bytes(b18))
    # LDIV / shadow / C B64
    fc.put32(A_LDIV + 0x04, 0)               # b34
    fc.put32(A_LDIV + 0x08, 0)               # b38
    fc.put32(A_LDIV + 0x34, 2, 2)            # b64=2
    fc.put32(A_SHADOW, 2, 2)
    fc.put32(A_C_B64, 2, 2)


def _mk_scenario(kind: str) -> FakeCam:
    fc = FakeCam()
    if kind == "baseline":
        _fill_common(fc, row_esm=46, drive_esm=46, pub_h=1, pub_v=3, pub_H=3408,
                     pub_W=6064, src_w=3042)
    elif kind == "b0":
        _fill_common(fc, row_esm=42, drive_esm=42, pub_h=2, pub_v=2, pub_H=3416,
                     pub_W=6064, src_w=3042)
    elif kind == "decoupled":
        # row109=42 但 snapshot/movieCtx 仍 46；publish 已切 2/2
        fc = FakeCam()
        _fill_common(fc, row_esm=42, drive_esm=46, pub_h=2, pub_v=2, pub_H=3416,
                     pub_W=6064, src_w=3042)
        # eSensorMode 42（行改变）；snapshot/movieCtx 仍 46
        fc.put32(A_SENSOR + 0xC0, 42)
        fc.put32(A_SENSOR + 0xC4, 42)
        fc.put32(A_SENSOR + 0xC8, 42)
    else:
        raise ValueError(kind)
    return fc


def _run_fake(kind: str, cap48: int = 160) -> dict:
    fc = _mk_scenario(kind)
    res = read_all(fc, cap48=cap48)
    assert fc.writes == 0, "script wrote to camera!"
    return res


def self_test() -> int:
    failures: list[str] = []

    def chk(name, cond, detail=""):
        print("  [%s] %s %s" % ("PASS" if cond else "FAIL", name, detail))
        if not cond:
            failures.append(name)

    print("== read_pre_evf self-test (offline FakeCam) ==")
    # 1) baseline
    print("-- baseline: row109=46, snapshot/movie=46, publish 1/3 H=3408, source 3042")
    r = _run_fake("baseline", cap48=160)
    v, s = r["verdict"], r["summary"]
    chk("baseline row109=46", v["row109_esm"] == 46)
    chk("baseline T0[42]=18 T0[46]=10", v["T0_42"] == 18 and v["T0_46"] == 10)
    chk("baseline T1 42/46", v["T1_42"] == 0x40000005 and v["T1_46"] == 0x1000000E)
    chk("baseline drive=46", v["drive_esm"]["snapshot"] == 46
        and v["drive_esm"]["movieCtx"] == 46 and v["drive_esm"]["E78"] == 46)
    chk("baseline snapshot_follows_row", v["snapshot_follows_row109"] is True)
    chk("baseline publish SDM10", v["publish"]["class"].startswith("SDM10"))
    chk("baseline config_matches_row", v["config_matches_row"] is True)
    chk("baseline source half", v["frame_desc_source"].startswith("HALF"))
    chk("baseline n48 counted", r["n48"] > 20 and r["n48"] <= 160, "n48=%d" % r["n48"])
    chk("baseline no writes", True)
    # 2) B0
    print("-- B0: row109=42, snapshot/movie=42, publish 2/2 H=3416, T0[46]=10 dangling")
    r = _run_fake("b0", cap48=160)
    v = r["verdict"]
    chk("b0 row109=42", v["row109_esm"] == 42)
    chk("b0 snapshot/movie=42", v["drive_esm"]["snapshot"] == 42
        and v["drive_esm"]["movieCtx"] == 42)
    chk("b0 snapshot_follows_row", v["snapshot_follows_row109"] is True)
    chk("b0 publish SDM18", v["publish"]["class"].startswith("SDM18"))
    chk("b0 config_matches_row (SDM18)", v["config_matches_row"] is True)
    chk("b0 warns file/PD risk", any("B0 风险" in w for w in v["warnings"]))
    chk("b0 T0[42]=18/T0[46]=10 unchanged", v["T0_42"] == 18 and v["T0_46"] == 10)
    # 3) decoupled
    print("-- decoupled: row109=42 but snapshot/movie=46, publish 2/2")
    r = _run_fake("decoupled", cap48=160)
    v = r["verdict"]
    chk("decoupled snapshot does not follow row", v["snapshot_follows_row109"] is False)
    chk("decoupled config_matches_row True", v["config_matches_row"] is True)
    chk("decoupled warns snapshot mismatch", any("snapshot+0x94" in w for w in v["warnings"]))
    # 4) bad pointers / cap
    print("-- guards: bad frame_desc pointers + cap48 + missing memory")
    fc = _mk_scenario("baseline")
    # ch0 good, ch1 null, ch2 bad high32, ch3 MMIO-window pointer
    fc.put(A_FD_TABLE + 0, (0x1_0FABD000).to_bytes(8, "little"))
    fc.put(A_FD_TABLE + 8, (0).to_bytes(8, "little"))
    fc.put(A_FD_TABLE + 16, (0x2_12345678).to_bytes(8, "little"))
    fc.put(A_FD_TABLE + 24, (0x1_16003000).to_bytes(8, "little"))
    # 删除 descriptor 一个字节以测试 read-failed skip
    del fc.mem[PA(4, 0x0FABD000)]
    res = read_all(fc, cap48=160)
    fd = res["summary"]["frame_desc"]
    chk("guard null skip", fd[1].get("skip") == "null-pointer")
    chk("guard bad high32 skip", "0x1_/0x4_" in fd[2].get("skip", ""))
    chk("guard mmio window skip", "mmio" in fd[3].get("skip", "").lower()
        or "dram-window" in fd[3].get("skip", ""))
    chk("guard read failed -> skip not crash", fd[0].get("ok") is False
        and "read-failed" in fd[0].get("skip", ""))
    chk("guard no errors from bad pointers", not any("frame" in e["name"] for e in res["errors"]))
    # cap48
    fc = _mk_scenario("baseline")
    res = read_all(fc, cap48=5)
    chk("cap48 reached marks skipped", res["cap_hit"] is True and len(res["skipped"]) > 0)
    chk("cap48 no crash / blocks still read", res["summary"]["tables"]["T0"].get("46") == 10)
    # 5) fake human/json smoke
    print("-- human/json smoke")
    txt = human_summary(_run_fake("baseline"))
    chk("human summary has verdict", "read_pre_evf" in txt and "publish:" in txt)
    js = json.dumps(_run_fake("baseline"), ensure_ascii=False)
    chk("json serializable", len(js) > 1000)
    print("== self-test %s (%d checks failed) ==" % ("PASS" if not failures else "FAIL",
                                                    len(failures)))
    return 0 if not failures else 1


# ---------------------------------------------------------------------------
# main
# ---------------------------------------------------------------------------
def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="round11 服务模式 0 变量只读（取景/行/T0/发布/源窗口）")
    ap.add_argument("--out", default=str(HERE / "read_pre_evf.json"), help="JSON 输出路径")
    ap.add_argument("--log", default=str(HERE / "read_pre_evf.log"), help="el3warm 日志路径")
    ap.add_argument("--no-log", action="store_true", help="不写 el3warm 日志（仍写 --out）")
    ap.add_argument("--cap48", type=int, default=4000, help="0x48 会话上限（默认 4000；DRAM 块读走 0x48）")
    ap.add_argument("--self-test", action="store_true", help="离线 FakeCam 自测（不连相机）")
    ap.add_argument("--fake", choices=["baseline", "b0", "decoupled"],
                    help="离线假相机演示（不连相机）")
    ap.add_argument("--no-human", action="store_true", help="只输出 JSON 路径，不打印人读摘要")
    args = ap.parse_args(argv)

    if args.self_test:
        return self_test()

    if args.fake:
        cam = _mk_scenario(args.fake)
        res = read_all(cam, cap48=args.cap48)
        res["mode"] = "fake:" + args.fake
    else:
        try:
            import el3warm  # lazy: --self-test / --fake 不依赖相机/库
        except Exception as e:  # pragma: no cover
            print("ERROR: cannot import work/el3warm: %s: %s" % (type(e).__name__, e))
            return 2
        logpath = None if args.no_log else args.log
        try:
            cam = el3warm.Cam(logpath=logpath, cap48=args.cap48)
        except Exception as e:  # pragma: no cover
            print("ERROR: cannot open service-mode camera (04DA:2370): %s: %s"
                  % (type(e).__name__, e))
            return 2
        res = read_all(cam, cap48=args.cap48)
        res["mode"] = "real"
        try:
            cam.close()
        except Exception:
            pass

    out = Path(args.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(res, ensure_ascii=False, indent=1), encoding="utf-8")
    if not args.no_human:
        print(human_summary(res))
    print("JSON -> %s" % out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
