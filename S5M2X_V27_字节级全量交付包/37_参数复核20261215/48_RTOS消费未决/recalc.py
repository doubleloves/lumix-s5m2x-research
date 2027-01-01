#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""48_RTOS消费未决 离线复算/自检（只读、确定性）。

运行（项目根）：
  source work/mac/env.sh && python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/48_RTOS消费未决/recalc.py

检查内容：
  1) rid.csv 五列/7 RID/合法 result；targets.csv 非空。
  2) RTOS 全镜像 eep_fix 绝对指针分布（645 个，目标四区均为 0）。
  3) app / postboot1·3·5 / V27 组件 / kernel / rootfs 707 文件 eep_fix 指针与 R6 切片。
  4) EET-0066：R6 唯一性、eep_ow_a R6 偏移区 10 个 app 指针。
  5) 52/56 后复核锚点：EA68 分步取址、WGT TOP.CNTL 索引写者、LTC-0091 六调用点、
     R2YTAB-0067 B 槽 0x81EE80。
未联网、未运行模拟器/真机、未改动任何原件；仅写本目录 自检结果.txt。
"""
from __future__ import annotations

import csv
import hashlib
import struct
import sys
from pathlib import Path

import capstone
import numpy as np

RIDS = ["NREEP-0040", "NREEP-0088", "NREEP-0092", "EET-0066",
        "WGT-0001", "LTC-0091", "R2YTAB-0067"]
APP_BASE = 0x11CA36000
EBS = 0x10F870000          # eep_fix 运行期 VA 基址
OWA = 0x10F810000          # eep_ow_a
OWB = 0x10F830000
ADJ = 0x10F850000
TARGET_ZONES = [("EA68", 0xEA68, 0xEB40), ("3DNR", 0xEB40, 0x11CE2),
                ("R2Y", 0x12C40, 0x14B94), ("R6", 0x1E400, 0x20000)]
KEY_SLICE = (0x1E580, 0x1E5A0)


def find_root() -> Path:
    p = Path(__file__).resolve().parent
    while p != p.parent:
        if (p / "work/compress_pr_app.bin").exists() and (p / "work/unpacked/rtos/rtos.bin").exists():
            return p
        p = p.parent
    raise SystemExit("找不到项目根（work/compress_pr_app.bin）")


ROOT = find_root()
HERE = Path(__file__).resolve().parent
OUT = []
FAILS = []


def log(s=""):
    print(s)
    OUT.append(s)


def check(name, cond, detail=""):
    ok = bool(cond)
    log(f"[{'PASS' if ok else 'FAIL'}] {name}" + (f"  {detail}" if detail else ""))
    if not ok:
        FAILS.append(name)
    return ok


def sha16(b):
    return hashlib.sha256(b).hexdigest()[:16]


def load_bin(rel):
    return (ROOT / rel).read_bytes()


def u64_at(b, off):
    return struct.unpack_from("<Q", b, off)[0]


def u16_at(b, off):
    return struct.unpack_from("<H", b, off)[0]


def eep_range_counts(b, base=EBS, aligned=True):
    """返回 {zone: n} 与命中列表 [(file_off, eep_off)]（aligned=8B，否则逐字节滑动）。"""
    res = {}
    all_hits = []
    if aligned:
        m = len(b) // 8 * 8
        v = np.frombuffer(b[:m], dtype="<u8")
        pos = np.arange(0, m, 8, dtype=np.int64)
    else:
        if len(b) < 8:
            v = np.zeros(0, dtype=np.uint64)
            pos = np.zeros(0, dtype=np.int64)
        else:
            arr = np.frombuffer(b, dtype=np.uint8)
            win = np.lib.stride_tricks.sliding_window_view(arr, 8)
            v = np.zeros(len(b) - 7, dtype=np.uint64)
            for i in range(8):
                v |= win[:, i].astype(np.uint64) << np.uint64(8 * i)
            pos = np.arange(len(b) - 7, dtype=np.int64)
    idx = np.nonzero((v >= base) & (v < base + 0x20000))[0]
    offs = (v[idx] - np.uint64(base)).astype(np.int64)
    for name, lo, hi in TARGET_ZONES:
        res[name] = int(((offs >= lo) & (offs < hi)).sum())
    all_hits = list(zip(pos[idx].tolist(), offs.tolist()))
    return res, all_hits


def main():
    log("== 48_RTOS消费未决 离线复算/自检 ==")
    app = load_bin("work/compress_pr_app.bin")
    rtos = load_bin("work/unpacked/rtos/rtos.bin")
    eep = load_bin("work/upd_tools/out/v27_plain/18_eep_fix.bin")
    log(f"app={len(app)} B sha16={sha16(app)} | rtos={len(rtos)} B sha16={sha16(rtos)} | "
        f"eep_fix={len(eep)} B sha16={sha16(eep)}")
    check("eep_fix 大小 131072 B", len(eep) == 0x20000)
    check("eep+0xEA68 首 8×u16=(4,1,0,14,0,14,0,57344)",
          [u16_at(eep, 0xEA68 + 2 * i) for i in range(8)] == [4, 1, 0, 14, 0, 14, 0, 57344])
    check("eep+0xEA68 首值 u16=4", u16_at(eep, 0xEA68) == 4)

    # ---------- 1. CSV 自检 ----------
    rr = list(csv.DictReader(open(HERE / "rid.csv", encoding="utf-8-sig")))
    check("rid.csv 五列", list(rr[0].keys()) == ["rid", "test", "result", "detail", "source"])
    check("rid.csv 覆盖 7 RID", len(rr) == 7 and sorted(r["rid"] for r in rr) == sorted(RIDS),
          f"n={len(rr)}")
    check("result 合法", all(r["result"] in ("吻合", "限定", "差异", "未决") for r in rr),
          "分布=" + str({k: sum(1 for r in rr if r["result"] == k) for k in ("吻合", "限定", "差异", "未决")}))
    check("detail/source 非空", all(r["detail"].strip() and r["source"].strip() for r in rr))
    tt = list(csv.DictReader(open(HERE / "targets.csv", encoding="utf-8-sig")))
    check("targets.csv 四列且非空", len(tt) >= 40 and list(tt[0].keys()) == ["rid", "module", "offset", "topic"],
          f"n={len(tt)}")
    check("targets.csv RID 覆盖 7", sorted(set(t["rid"] for t in tt)) == sorted(RIDS))

    # ---------- 2. RTOS eep 指针全扫（逐字节滑动） ----------
    rtos_z, rtos_hits = eep_range_counts(rtos, aligned=False)
    offs = np.array([o for _, o in rtos_hits], dtype=np.int64)
    log(f"RTOS eep_fix 绝对指针：{len(rtos_hits)} 处，8B 对齐={sum(1 for p, _ in rtos_hits if p % 8 == 0)}，"
        f"不同目标={len(set(offs.tolist()))}")
    check("RTOS eep_fix 指针 645 处且全部 8B 对齐",
          len(rtos_hits) == 645 and all(p % 8 == 0 for p, _ in rtos_hits), f"n={len(rtos_hits)}")
    check("RTOS 目标四区指针 0/0/0/0",
          [rtos_z[k] for k, _, _ in TARGET_ZONES] == [0, 0, 0, 0], str(rtos_z))
    clusters = [("0x600E..0x6F3E", 0x600E, 0x6F3F, 28), ("0x14C60..0x14EF2", 0x14C60, 0x14EF3, 2),
                ("0x15184..0x15E5E", 0x15184, 0x15E5F, 6), ("0x160F0..0x16B38", 0x160F0, 0x16B39, 5),
                ("0x1A000..0x1AEF0", 0x1A000, 0x1AEF1, 580), ("0x1B820..0x1B874", 0x1B820, 0x1B875, 22),
                ("0x1C800", 0x1C800, 0x1C801, 2)]
    for nm, lo, hi, want in clusters:
        got = int(((offs >= lo) & (offs < hi)).sum())
        check(f"RTOS 指针簇 {nm} = {want}", got == want, f"got={got}")
    check("RTOS 0x1A000–0x1BC00 计数 602", int(((offs >= 0x1A000) & (offs < 0x1BC00)).sum()) == 602)
    check("RTOS 0x14C60–0x16B38 计数 12", int(((offs >= 0x14C60) & (offs < 0x16B38)).sum()) == 12)

    # ---------- 3. app / postboot / kernel / rootfs / 组件 ----------
    app_z, _ = eep_range_counts(app, aligned=True)
    log(f"app 8B 对齐 eep_fix 指针分区：{app_z}")
    check("app 目标四区 0/1321/621/0", [app_z[k] for k, _, _ in TARGET_ZONES] == [0, 1321, 621, 0], str(app_z))

    for rel in ("07_postboot1_r.bin", "09_postboot3_r.bin", "11_postboot5_r.bin"):
        b = load_bin("work/upd_tools/out/v27_plain/" + rel)
        z, hits = eep_range_counts(b, aligned=True)
        check(f"{rel} 目标四区=0", [z[k] for k, _, _ in TARGET_ZONES] == [0, 0, 0, 0], str(z))
        if rel == "07_postboot1_r.bin":
            check("postboot1 含 eep+0x1E000（R5，非 R6）", any(o == 0x1E000 for _, o in hits))

    rootfs_files = []
    for d in ("work/unpacked/rootfs0/tree", "work/unpacked/rootfs1/tree"):
        rootfs_files += [p for p in (ROOT / d).rglob("*") if p.is_file()]
    log(f"rootfs0+rootfs1 普通文件数={len(rootfs_files)} 合计={sum(p.stat().st_size for p in rootfs_files)} B")
    check("rootfs 文件数 707", len(rootfs_files) == 707, f"n={len(rootfs_files)}")

    scan_others = [p for p in sorted((ROOT / "work/upd_tools/out/v27_plain").glob("*.bin"))
                   if "eep" not in p.name]
    scan_others += [p for p in sorted((ROOT / "work/unpacked/others").rglob("*.bin"))]
    scan_others += [ROOT / "work/unpacked/kernel/Image"]
    eep_ea68 = eep_r6 = 0
    for p in rootfs_files + scan_others:
        try:
            b = p.read_bytes()
        except OSError:
            continue
        m = len(b) // 8 * 8
        if m < 8:
            continue
        v = np.frombuffer(b[:m], dtype="<u8")
        eep_ea68 += int(((v >= EBS + 0xEA68) & (v < EBS + 0xEB40)).sum())
        eep_r6 += int(((v >= EBS + 0x1E400) & (v < EBS + 0x20000)).sum())
    check("rootfs+组件+kernel 无 eep_fix EA68 绝对 u64", eep_ea68 == 0, f"hits={eep_ea68}")
    check("rootfs+组件+kernel 无 eep_fix R6 绝对 u64", eep_r6 == 0, f"hits={eep_r6}")

    # ---------- 4. EET-0066：R6 切片唯一 + eep_ow_a 指针 ----------
    sl = eep[KEY_SLICE[0]:KEY_SLICE[1]]
    hits = []
    for p in [Path("work/compress_pr_app.bin"), Path("work/unpacked/rtos/rtos.bin"),
              Path("work/unpacked/kernel/Image"), Path("work/upd_tools/out/v27_plain/18_eep_fix.bin")] \
            + [q for q in rootfs_files] + [q for q in scan_others]:
        try:
            b = p.read_bytes()
        except OSError:
            continue
        if sl in b:
            hits.append(str(p))
    check("R6 代表切片仅 eep_fix 命中", len(hits) == 1 and hits[0].endswith("18_eep_fix.bin"),
          f"hits={[h.split('/')[-1] for h in hits]}")
    d = app
    m = len(d) // 8 * 8
    v = np.frombuffer(d[:m], dtype="<u8")
    owahits = []
    for base, nm in ((OWA, "eep_ow_a"), (OWB, "eep_ow_b"), (ADJ, "eep_adj")):
        for i in np.nonzero((v >= base + 0x1E400) & (v < base + 0x20000))[0]:
            owahits.append((nm, int(i) * 8, int(v[i]) - base))
    exp = [("eep_ow_a", o, x) for o, x in [
        (0x7CCBC0, 0x1F0C0), (0x7CCBC8, 0x1F0F0), (0x7CCBD0, 0x1F100), (0x7CCBD8, 0x1F0E0),
        (0x7CCBE0, 0x1F0D0), (0x7CCD10, 0x1F0D0), (0x7CCD18, 0x1F0C0), (0x7CCD20, 0x1F0E0),
        (0x7CCD28, 0x1F100), (0x7CCD30, 0x1F0F0)]]
    check("app eep_ow_a R6 偏移区指针 10 处且地址/目标吻合", owahits == exp,
          f"n={len(owahits)}")
    check("eep_ow_a/eep_ow_b/eep_adj 的 R6 区与 eep_fix 不同布局",
          all(load_bin("work/upd_tools/out/v27_plain/" + f)[0x1E400:0x20000] != eep[0x1E400:0x20000]
              for f in ("15_eep_ow_a.bin", "16_eep_ow_b.bin", "17_eep_adj.bin")))
    check("eep_ow_a+0x1F0C0..+0x1F100 静态为 0",
          all(x == 0 for x in load_bin("work/upd_tools/out/v27_plain/15_eep_ow_a.bin")[0x1F0C0:0x1F101]))

    # ---------- 5. 指令锚点（capstone） ----------
    md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)

    def ins(off, n=1):
        return [(i.mnemonic, i.op_str) for i in md.disasm(app[off:off + 4 * n + 16], APP_BASE + off)][:n]

    def at(off, mn, op):
        got = ins(off, 1)
        return got == [(mn, op)], got

    def bl_tgt(off):
        got = ins(off, 1)
        if not got or got[0][0] != "bl":
            return None
        return int(got[0][1].lstrip("#"), 16) - APP_BASE

    # 5.1 NREEP-0092/0040 后续 56 静态读者（SRO 分步取址）
    check("0x808CD8 bl 0x818EC0（SRO 读取链）", bl_tgt(0x808CD8) == 0x818EC0, str(bl_tgt(0x808CD8)))
    for off, mn, op in [(0x819B04, "ldr", "x0, [sp, #0x60]"),
                        (0x819B08, "ldr", "x0, [x0, #0xea0]"),
                        (0x819B0C, "add", "x0, x0, #0xe, lsl #12"),
                        (0x819B30, "ldrh", "w1, [x0, #0xa68]"),
                        (0x819B34, "str", "w1, [x21, #0xb8]")]:
        ok, got = at(off, mn, op)
        check(f"EA68 分步取址锚点 {off:#x}: {mn} {op}", ok, str(got) if not ok else "")
    check("eep+0xE000+0xA68 的 u16=4", u16_at(eep, 0xEA68) == 4)

    # 5.2 WGT-0001 TOP.CNTL 名称表 + 索引写者
    check("R2Y dump 描述符：0x16300000↔\"IO_R2Y[0].F_R2Y.CNTL/"",
          u64_at(app, 0xE89268) == 0x16300000
          and u64_at(app, 0xE89270) == 0x11EBFF370
          and app[0x11EBFF370 - APP_BASE:0x11EBFF370 - APP_BASE + 20] == b"IO_R2Y[0].F_R2Y.CNTL")
    check("R2Y dump 描述符 +0x14/+0x18",
          u64_at(app, 0xE892B0) == 0x16300014 and u64_at(app, 0xE892C0) == 0x16300018)
    for off, mn, op in [(0x109D2A0, "str", "wzr, [x2, x1]"),
                        (0x10B13A4, "ldr", "w1, [x0, x19]"),
                        (0x10B13AC, "bfi", "w1, w2, #8, #2"),
                        (0x10B13B0, "str", "w1, [x0, x19]"),
                        (0x10B1438, "ldr", "w1, [x2, x0]"),
                        (0x10B143C, "and", "w1, w1, #0xfffffcff"),
                        (0x10B1440, "str", "w1, [x2, x0]")]:
        ok, got = at(off, mn, op)
        check(f"TOP.CNTL 索引写者锚点 {off:#x}: {mn} {op}", ok, str(got) if not ok else "")
    rtos32 = np.frombuffer(rtos[:len(rtos) // 4 * 4], dtype="<u4")
    check("RTOS 对齐 4B 无 0x16300000", int((rtos32 == 0x16300000).sum()) == 0)

    # 5.3 LTC-0091 六调用点与路径约束
    ce_calls = [(0xA3E394, 0x107AF00, "mov w1, #0", 0xA3E388),
                (0xA3E434, 0x107B170, "mov w1, #0", 0xA3E428),
                (0xA3E5F0, 0x107B170, "mov w1, w22", 0xA3E5E4),
                (0xA3E648, 0x107AF00, "mov w1, w26", 0xA3E63C),
                (0xA3E714, 0x107B170, "mov w1, #2", 0xA3E708),
                (0xA3E740, 0x107AF00, "mov w1, #2", 0xA3E734)]
    for off, tgt, pre, poff in ce_calls:
        ok = bl_tgt(off) == tgt and ins(poff, 1) == [(pre.split()[0], " ".join(pre.split()[1:]))]
        check(f"CE LTM 调用 {off:#x} → {tgt:#x}（{pre}）", ok,
              f"bl={bl_tgt(off)} pre={ins(poff, 1)}")
    for off, mn, op in [(0xA3DE6C, "ldrb", "w26, [x25, #0x32]"),
                        (0xA3DE70, "cmp", "w26, #1"),
                        (0xA3DE74, "b.eq", "#0x11d47437c"),
                        (0xA3DE7C, "ldrb", "w22, [x25, #0x2c]"),
                        (0xA3DE80, "cmp", "w22, #1"),
                        (0xA3DE84, "b.eq", "#0x11d474428")]:
        ok, got = at(off, mn, op)
        check(f"LTM 路径约束 {off:#x}: {mn} {op}", ok, str(got) if not ok else "")

    # 5.4 R2YTAB-0067 B 槽
    check("A/B/C 槽值", [u64_at(app, o) for o in (0x81F650, 0x81F658, 0x81F660)]
          == [0x11E8C6C88, 0x11E8C6D48, 0x11E8C6CD8])
    for off, mn, op in [(0x81EA5C, "cbz", "w3, #0x11d254e74"),
                        (0x81EE80, "ldr", "x0, [x0, #0x658]"),
                        (0x81EA6C, "ldr", "x0, [x0, #0x660]"),
                        (0x81EEC0, "ldr", "x0, [x0, #0x650]"),
                        (0x820068, "bl", "#0x11d254a20"),
                        (0x820080, "bl", "#0x11d254a20")]:
        ok, got = at(off, mn, op)
        check(f"R2Y 锚点 {off:#x}: {mn} {op}", ok, str(got) if not ok else "")
    check("成对调用 w3=0/1（0x820058/0x820070）",
          ins(0x820058, 1) == [("mov", "w3, #0")] and ins(0x820070, 1) == [("mov", "w3, #1")])

    # ---------- 6. 52/56 后复核对照（仅打印，不改写） ----------
    for rel in ("../52_消费链xref/rid.csv", "../56_逐项复算/rid.csv"):
        p = (HERE / rel).resolve()
        if not p.exists():
            log(f"后复核对照 {rel}: 文件不存在（跳过）")
            continue
        rows = list(csv.DictReader(open(p, encoding="utf-8-sig")))
        log(f"后复核对照 {rel}（同 RID 当前判定，原表可为多行/多测试）：")
        for rid in RIDS:
            sel = [r for r in rows if r.get("rid") == rid]
            for r in sel[:2]:
                log(f"  {rid}: {r.get('result')} | {r.get('test','')[:30]}")
        log("")

    log("")
    if FAILS:
        log(f"结果：FAIL {len(FAILS)} 项 -> {FAILS}")
    else:
        log("结果：全部 PASS")
    (HERE / "自检结果.txt").write_text("\n".join(OUT) + "\n", encoding="utf-8")
    return 1 if FAILS else 0


if __name__ == "__main__":
    sys.exit(main())
