#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""ddrtrain_parse.py -- parse a DC-S5M2X DDR-PHY training record ("MILBEAUT").

Record layout (proved from loader1 V2.7 `0x08204280` and V1.02 `FUN_08204180`):

    0x0000  9 B   "MILBEAUT"  (the 9th NUL is overwritten by timing[0])
    0x0008  0x6C  DRAM timing snapshot (27 registers, low u16s then high u16s)
    0x0074  0x1204 low u16 of PHY registers 0x902-image
    0x1278  0x1204 high u16 of the same 0x902 registers
    0x247C  .. 0x3FFF  0xFF fill (memset of 3*0x20000 bytes)
    0x4000  0x25F8 0x4BF entries x 8 B: {u32 phy_reg_index, u16 low, u16 high}
    0x65F8  end            (NAND write length, partition 1 sector 0)

The loader writes the same record three times in DRAM for board type 7:
    0x4_80000000, 0x4_80020000, 0x4_80040000   (0x20000 apart)

What the tools can and cannot conclude is stated in the printed report: the
index table lets us map the anonymous 0x902 image back to PHY register
addresses, which is the missing link for rank/channel questions.

Usage:
    python ddrtrain_parse.py train_copy0.bin
    python ddrtrain_parse.py train_copy0.bin train_copy1.bin --json out.json
"""

import argparse
import json
import os
import struct
import sys
from collections import Counter, defaultdict

SIG = b"MILBEAUT"
REC_SIZE = 0x65F8
TIMING_OFF, TIMING_LEN = 0x0008, 0x6C
MIRROR_OFF, MIRROR_LEN = 0x0074, 0x2408
HALF_LEN = 0x1204
TABLE_OFF, TABLE_LEN = 0x4000, 0x25F8
TABLE_ENTRIES = 0x4BF

# 27 PHY registers captured into the 0x6C timing struct, in struct order.
# Table @ loader1 0x0820DC28 (V2.7) / 0x0820D428 (V1.02), 27 x u32.
TIMING_REGS = (
    [0x54000, 0x54003]
    + list(range(0x54019, 0x54025))
    + list(range(0x54032, 0x5403F))
)
# struct positions overwritten by opcode 4 from registers 0x54026/27/40
DERIVED_POS = {5: 0x54026, 11: 0x54027, 18: 0x54040, 24: 0x54040}

# The quickboot path restores the saved 0x902 image to PHY slots 0x54800.. :
#   0x10152000 / 0x10952000 = 0x10000000 + 4*(0x54800 + i)
# This is the best-supported base for the anonymous image.  The op6 index
# table can confirm or replace it (see align_table()).
MIRROR_BASE_DEFAULT = 0x54800

# LPDDR4 MR8 density field (JEDEC): OP[5:3].  Kept as a *hypothesis* only.
MR8_DENSITY = {
    0b001: "4Gb", 0b010: "6Gb", 0b011: "8Gb",
    0b100: "12Gb", 0b101: "16Gb", 0b110: "24Gb", 0b111: "32Gb",
}
MR8_WIDTH = {0b000: "x8", 0b001: "x16", 0b010: "x32"}


def u16(buf, off):
    return struct.unpack_from("<H", buf, off)[0]


def u32(buf, off):
    return struct.unpack_from("<I", buf, off)[0]


# ---------------------------------------------------------------------------
# record sections
# ---------------------------------------------------------------------------
def parse_timing(d):
    """Return the 27 (reg, low, high, derived) tuples and the reconstructed
    raw values of the four op4 source registers."""
    out = []
    for i, reg in enumerate(TIMING_REGS):
        lo = u16(d, TIMING_OFF + 2 * i)
        hi = u16(d, TIMING_OFF + 2 * (i + 27))
        out.append({"pos": i, "reg": reg, "low": lo, "high": hi,
                    "value": lo | (hi << 16),
                    "derived_from": DERIVED_POS.get(i)})

    # invert opcode 4 (2.7: 0x082049DC..0x08204A34)
    t = out
    w4 = ((t[5]["low"] >> 8) & 0xFF) | (((t[5]["high"] >> 8) & 0xFF) << 24)
    w3 = ((t[11]["low"] >> 8) & 0xFF) | (((t[11]["high"] >> 8) & 0xFF) << 16)
    w0 = ((t[18]["low"] & 0xFF)
          | ((t[24]["low"] & 0xFF) << 8)
          | ((t[18]["high"] & 0xFF) << 16)
          | ((t[24]["high"] & 0xFF) << 24))
    raw = {0x54026: w4, 0x54027: w3, 0x54040: w0}
    return out, raw


def parse_mirror(d, base=MIRROR_BASE_DEFAULT):
    """Assemble the 0x902 u32 registers from low/high u16 halves."""
    low = d[MIRROR_OFF:MIRROR_OFF + HALF_LEN]
    high = d[MIRROR_OFF + HALF_LEN:MIRROR_OFF + 2 * HALF_LEN]
    regs = []
    for i in range(HALF_LEN // 2):
        regs.append({
            "i": i,
            "reg": base + i,
            "low": u16(low, 2 * i),
            "high": u16(high, 2 * i),
            "value": u16(low, 2 * i) | (u16(high, 2 * i) << 16),
        })
    return regs


def parse_table(d):
    """0x4BF self-describing entries {index, low, high}."""
    entries = []
    if len(d) < TABLE_OFF + TABLE_LEN:
        return entries, False
    for i in range(TABLE_ENTRIES):
        off = TABLE_OFF + 8 * i
        idx = u32(d, off)
        lo = u16(d, off + 4)
        hi = u16(d, off + 6)
        entries.append({"i": i, "index": idx, "low": lo, "high": hi,
                        "value": lo | (hi << 16)})
    return entries, True


# ---------------------------------------------------------------------------
# analysis
# ---------------------------------------------------------------------------
def _runlengths(vals, want, minlen=8):
    runs, start = [], None
    for i, v in enumerate(vals):
        if v == want:
            if start is None:
                start = i
        else:
            if start is not None and i - start >= minlen:
                runs.append((start, i - start))
            start = None
    if start is not None and len(vals) - start >= minlen:
        runs.append((start, len(vals) - start))
    return runs


def _uniqueness(vals):
    c = Counter(vals)
    return c, len(c)


def block_analysis(vals):
    """Try candidate per-instance block sizes and look for empty blocks.

    The strongest pattern is a contiguous run of 0x00000000 or 0xFFFFFFFF
    whose start and length are exact multiples of a candidate block size.
    Sub-multiples also fit, so larger block sizes are ranked first: a
    576-register run is one empty 0x240 block, not 36 empty 0x10 blocks.
    """
    candidates = [0x901, 0x900, 0x768, 0x600, 0x480, 0x481, 0x300,
                  0x240, 0x200, 0x180, 0x120, 0x100, 0x80, 0x40, 0x20, 0x10]
    rows = []
    for b in candidates:
        for start in (0, 2):
            n = (len(vals) - start) // b
            if not (2 <= n <= 16):
                continue
            blocks = [vals[start + k * b:start + (k + 1) * b] for k in range(n)]
            stats = []
            for blk in blocks:
                z = sum(1 for v in blk if v == 0)
                f = sum(1 for v in blk if v == 0xFFFFFFFF)
                nz = sum(1 for v in blk if v not in (0, 0xFFFFFFFF))
                stats.append({"zero": z, "ff": f, "nz": nz, "n": len(blk)})
            empty = [k for k, s in enumerate(stats)
                     if (s["zero"] + s["ff"]) / s["n"] > 0.98]
            data = [k for k, s in enumerate(stats)
                    if (s["zero"] + s["ff"]) / s["n"] < 0.5]
            if not empty:
                continue
            sims = []
            for k in range(n - 1):
                eq = sum(1 for a, c in zip(blocks[k], blocks[k + 1]) if a == c)
                sims.append(eq / b)
            rows.append({
                "block": b, "start": start, "n": n,
                "empty_blocks": empty, "data_blocks": data,
                "mean_adjacent_similarity": (sum(sims) / len(sims)) if sims else 0,
                "stats": stats,
            })
    # largest block first; then the partition with the most empty instances
    rows.sort(key=lambda r: (r["block"], len(r["empty_blocks"])), reverse=True)
    return rows[:6]


def lag_analysis(vals):
    lags = [0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x120, 0x180,
            0x200, 0x240, 0x300, 0x480, 0x481, 0x600]
    out = []
    for lag in lags:
        if lag >= len(vals):
            continue
        eq = sum(1 for i in range(len(vals) - lag) if vals[i] == vals[i + lag])
        out.append({"lag": lag, "equal_fraction": eq / (len(vals) - lag)})
    out.sort(key=lambda r: r["equal_fraction"], reverse=True)
    return out


def align_table(regs, entries):
    """Recover the mirror base index by voting: for every table value found
    in the mirror at position p, base = table_index - p."""
    mirror_vals = [r["value"] for r in regs]
    pos = defaultdict(list)
    for i, v in enumerate(mirror_vals):
        if v not in (0, 0xFFFFFFFF):
            pos[v].append(i)
    votes = Counter()
    used = 0
    for e in entries:
        if e["value"] in (0, 0xFFFFFFFF):
            continue
        p = pos.get(e["value"])
        if not p or len(p) > 8:
            continue
        used += 1
        for q in p:
            b = e["index"] - q
            if 0 <= b <= 0x1000000:
                votes[b] += 1
    top = []
    for b, v in votes.most_common(10):
        # exact match rate over all entries that fall inside the image
        inside = [e for e in entries
                  if 0 <= e["index"] - b < len(mirror_vals)]
        matched = sum(1 for e in inside
                      if mirror_vals[e["index"] - b] == e["value"])
        top.append({"base": b, "votes": v, "entries_inside": len(inside),
                    "matched": matched,
                    "match_rate": (matched / len(inside)) if inside else 0.0})
    return {"used_entries": used, "candidates": top}


def mr8_hypothesis(raw):
    """Print byte-level guesses; explicitly a hypothesis, not a measurement."""
    b = {
        "0x54026.b1": (raw[0x54026] >> 8) & 0xFF,
        "0x54026.b3": (raw[0x54026] >> 24) & 0xFF,
        "0x54027.b0": raw[0x54027] & 0xFF,
        "0x54027.b2": (raw[0x54027] >> 16) & 0xFF,
        "0x54040.b0": raw[0x54040] & 0xFF,
        "0x54040.b1": (raw[0x54040] >> 8) & 0xFF,
        "0x54040.b2": (raw[0x54040] >> 16) & 0xFF,
        "0x54040.b3": (raw[0x54040] >> 24) & 0xFF,
    }
    guesses = []
    for name, v in b.items():
        dens = (v >> 3) & 0x7
        width = v & 0x7
        if v != 0 and dens in MR8_DENSITY and width in MR8_WIDTH:
            guesses.append({"byte": name, "value": v,
                            "density": MR8_DENSITY[dens],
                            "io_width": MR8_WIDTH[width]})
    return b, guesses


def summarise(path):
    d = open(path, "rb").read()
    out = {"file": os.path.abspath(path), "size": len(d),
           "signature_ok": d[:8] == SIG,
           "record_complete": len(d) >= REC_SIZE,
           "table_present": False}
    if not out["signature_ok"]:
        out["note"] = "no MILBEAUT signature at +0"
        return out

    timing, raw = parse_timing(d)
    regs = parse_mirror(d)
    entries, table_ok = parse_table(d)
    out["table_present"] = table_ok

    vals = [r["value"] for r in regs]
    uniq, nuniq = _uniqueness(vals)
    out["timing"] = timing
    out["timing_raw"] = {hex(k): v for k, v in raw.items()}
    out["mirror"] = {
        "count": len(regs),
        "base_assumed": MIRROR_BASE_DEFAULT,
        "nonzero": sum(1 for v in vals if v),
        "zero": sum(1 for v in vals if v == 0),
        "all_ff": sum(1 for v in vals if v == 0xFFFFFFFF),
        "unique": nuniq,
        "most_common": [{"value": v, "count": c}
                        for v, c in uniq.most_common(8)],
        "zero_runs": _runlengths(vals, 0),
        "ff_runs": _runlengths(vals, 0xFFFFFFFF),
    }
    out["blocks"] = block_analysis(vals)[:8]
    out["lags"] = lag_analysis(vals)[:8]

    if table_ok:
        idxs = [e["index"] for e in entries]
        out["table"] = {
            "entries": len(entries),
            "index_min": min(idxs), "index_max": max(idxs),
            "unique_indices": len(set(idxs)),
            "zero_values": sum(1 for e in entries if e["value"] == 0),
            "ff_values": sum(1 for e in entries if e["value"] == 0xFFFFFFFF),
            "alignment": align_table(regs, entries),
        }
    out["mr8_bytes"], out["mr8_guesses"] = mr8_hypothesis(raw)
    if out.get("table"):
        out["table"]["entries_hex"] = [
            {"index": hex(e["index"]), "value": hex(e["value"])}
            for e in entries[:16]
        ]
    return out


# ---------------------------------------------------------------------------
# printing
# ---------------------------------------------------------------------------
def print_report(r):
    print("=" * 78)
    print("文件: %s  (%d B)" % (r["file"], r["size"]))
    if not r["signature_ok"]:
        print("!! 无 MILBEAUT 签名 -- 这里不是训练记录，或记录已被覆盖。")
        first = open(r["file"], "rb").read(64)
        print("   前 64 B: %s" % first.hex(" "))
        return
    print("签名: OK   记录完整(>=0x65F8): %s   自描述表: %s"
          % (r["record_complete"], r["table_present"]))

    print("\n--- ① 0x6C 时序结构体（27 个 PHY 寄存器，低/高 16 位）---")
    print(" pos  reg       low     high    value      note")
    for t in r["timing"]:
        note = ""
        if t["derived_from"]:
            note = "op4 派生自 0x%05X" % t["derived_from"]
        print(" %2d   0x%05X  0x%04X  0x%04X  0x%08X  %s"
              % (t["pos"], t["reg"], t["low"], t["high"], t["value"], note))
    print(" op4 还原的原始寄存器: " + "  ".join(
        "%s=0x%08X" % (k, v) for k, v in r["timing_raw"].items()))
    print(" 8 个候选 MR 字节:")
    for k, v in r["mr8_bytes"].items():
        print("   %-11s = 0x%02X" % (k, v))
    if r["mr8_guesses"]:
        print(" 若这些是 LPDDR4 MR8（密度/位宽），可能的解释:")
        for g in r["mr8_guesses"]:
            print("   %s = 0x%02X -> density=%s width=%s"
                  % (g["byte"], g["value"], g["density"], g["io_width"]))
    else:
        print(" 没有一个字节能按 LPDDR4 MR8 的密度/位宽位解出（正常，"
              "因为 MR 读取的存放顺序未证实）。")

    m = r["mirror"]
    print("\n--- ② 0x902 PHY 镜像（假定基址 slot 0x%05X）---"
          % m["base_assumed"])
    print(" 总数 %d; 非零 %d; 全零 %d; 全FF %d; 不同值 %d"
          % (m["count"], m["nonzero"], m["zero"], m["all_ff"], m["unique"]))
    print(" 最常见值: " + ", ".join("0x%08X×%d" % (x["value"], x["count"])
                                  for x in m["most_common"]))
    if m["zero_runs"]:
        print(" 连续全零段: " + ", ".join("[%d..%d)" % (a, a + n)
                                        for a, n in m["zero_runs"][:8]))
    if m["ff_runs"]:
        print(" 连续全FF段: " + ", ".join("[%d..%d)" % (a, a + n)
                                        for a, n in m["ff_runs"][:8]))

    print("\n--- ③ 分块（找 per-rank/per-channel 结构）---")
    if not r["blocks"]:
        print(" 没有发现连续的 0/FF 空块 -> 各实例难以用'空块'区分。")
    print(" block  start  n  empty_blocks   data_blocks  adj_sim")
    for b in r["blocks"]:
        print(" 0x%03X  %2d    %2d  %-14s  %-12s %.3f"
              % (b["block"], b["start"], b["n"],
                 str(b["empty_blocks"][:8]), str(b["data_blocks"][:8]),
                 b["mean_adjacent_similarity"]))
    if r["blocks"]:
        best = r["blocks"][0]
        print(" 最可能的划分: 块大小 0x%X，共 %d 个实例，空实例 %s"
              % (best["block"], best["n"], best["empty_blocks"]))
        print(" 判读: 空块只能是'未训练/被跳过'的候选；若四个实例都非空，"
              "6 GiB 就更像地址解码/strap 限制而不是训练失败。")
    print(" 相邻块相似度最高的 lag:")
    for l in r["lags"][:5]:
        print("   lag=0x%03X (%4d regs): equal=%.3f"
              % (l["lag"], l["lag"], l["equal_fraction"]))

    if r["table_present"]:
        t = r["table"]
        print("\n--- ④ 0x4BF 自描述表（u32 index + u16 low + u16 high）---")
        print(" 条目 %d; index 范围 0x%05X..0x%05X; 不同 index %d; "
              "value=0 的 %d 条, value=FF 的 %d 条"
              % (t["entries"], t["index_min"], t["index_max"],
                 t["unique_indices"], t["zero_values"], t["ff_values"]))
        print(" 前 16 条: " + ", ".join("%s:%s" % (e["index"], e["value"])
                                      for e in t["entries_hex"]))
        a = t["alignment"]
        print(" 用 (index,value) 对镜像做基址投票（用掉 %d 条）:" % a["used_entries"])
        for c in a["candidates"][:6]:
            print("   base=0x%06X votes=%d  inside=%d matched=%d rate=%.2f"
                  % (c["base"], c["votes"], c["entries_inside"],
                     c["matched"], c["match_rate"]))
        if a["candidates"]:
            best = a["candidates"][0]
            if best["match_rate"] > 0.8:
                print(" => 镜像基址很可能就是 slot 0x%06X（表与镜像自洽）"
                      % best["base"])
            else:
                print(" => 表与镜像没有高置信对齐；可能表里是另一组寄存器，"
                      "或读取不完整。")
    else:
        print("\n--- ④ 自描述表缺失（只读了 0x247C）---")
        print(" 需要再读 0x4_80004000..0x4_800065F8（0x25F8 B）才能拿到 "
              "0x4BF 个 (index,value)。")

    print("\n--- ⑤ 判读边界 ---")
    print(" · 本工具只给证据；'3 个还是 4 个 rank 被训练'要看分块里是否有"
          "全零/全FF块，以及表/镜像是否自洽。")
    print(" · 基址 0x54800 来自 quickboot 的回写地址 0x10152000，"
          "不是 PHY 手册；表对齐可以证实/推翻它。")
    print(" · 若所有值都为 0，记录存在但内容为空：说明这次不是 full training "
          "写出的有效快照。")


def main(argv=None):
    ap = argparse.ArgumentParser(description="parse DC-S5M2X DDR training record")
    ap.add_argument("files", nargs="+")
    ap.add_argument("--json", help="write full machine-readable result here")
    args = ap.parse_args(argv)
    try:
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    except Exception:
        pass

    results = []
    for p in args.files:
        r = summarise(p)
        print_report(r)
        results.append(r)
    if args.json:
        with open(args.json, "w", encoding="utf-8") as f:
            json.dump(results if len(results) > 1 else results[0], f,
                      indent=1, ensure_ascii=False)
        print("\n[json] %s" % args.json)
    return 0


if __name__ == "__main__":
    sys.exit(main())
