#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""ns6_zerochange_read.py — 0 改动的「新发现字段」直读（2026-12-18 18:50 版）

读：
 1) 指针/标量：Punit0/Punit8, R, S14/S80/S10/S12/S70/S30/S34/S3C/S40/S44/S2C/S0
 2) P block（S30 的真正来源）：P+0xC0 / P+0x192C  s16 1558B 各，nvalid、min|s16|
 3) R copy block：R+0x6290 / R+0x7AFC；memcmp(Pblock, Rcopy)
 4) A/B 缓存（s16 的 A·d0）：A=0x4_15C86A54 (779 u16)，B=0x4_15C85E28 (779 u32)
 5) hdr：0x4_15C2D354 + 0xE2B8*s（7 槽）
 6) x4 门表：0x4_16CC3FB0 周边（x4[0]/[4]/[0x25]），class 0x4_16D2F53C / 0x4_172BF6A7
 7) ctx+0x798 AF-PD 调试环：buf=[ctx+0x790]=0x1_15D1E1A8, count=[ctx+0x798] (u16)，
    槽 rec(s)=buf+0xEE+s*0x1B0（18 槽）→ dump 最新 2 槽
 8) DFD 门：0x4_15BE35F7, ctx+0x6F0, 0x1_15BED168 等
用法: python3 work/round11/ns6_zerochange_read.py [--tag x]
（只读，不写相机。）
"""
import argparse
import json
import os
import struct
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "work", "dbgacm", "console"))
from console import Console  # noqa: E402
from console_stage import read_bytes  # noqa: E402

PD = 0x300000000
CTX = 0x4_15C0C1E0
BUF = 0x4_15D1E1A8
RING_HDR = 0xEE
RING_SLOT = 0x1B0
RING_N = 18


def rd(con, pa, n):
    out = bytearray()
    while len(out) < n:
        k = min(2048, n - len(out))
        out += read_bytes(con, pa + len(out), k)
    return bytes(out)


def u32(con, pa):
    return int.from_bytes(read_bytes(con, pa, 4), "little")


def u64(con, pa):
    return int.from_bytes(read_bytes(con, pa, 8), "little")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="a")
    args = ap.parse_args()
    ts = time.strftime("%H%M%S")
    con = Console()
    con.open()
    out = {"ts": time.strftime("%Y-%m-%d %H:%M:%S"), "tag": args.tag}
    try:
        # 1) scalar state
        for nm, pa, n in (("S30", 0x415C89408, 4), ("S34", 0x415C8940C, 4), ("S3C", 0x415C89414, 4),
                          ("S40", 0x415C89418, 4), ("S44", 0x415C8941C, 4), ("S2C", 0x415C89404, 4),
                          ("S0", 0x415C893D8, 4), ("S14", 0x415C893EC, 4), ("S80", 0x415C89458, 4),
                          ("S10", 0x415C893E8, 4), ("S12", 0x415C893F0, 4), ("S70", 0x415C89448, 4),
                          ("S4C", 0x415C89424, 4), ("S78", 0x415C89450, 4), ("S98", 0x415C89470, 4),
                          ("S8C", 0x415C89464, 4), ("SB8", 0x415C89490, 4), ("D0", 0x415C894A8, 4),
                          ("sB0", 0x415C89488, 4), ("s74", 0x415C8944C, 4)):
            out[nm] = int.from_bytes(read_bytes(con, pa, n), "little")
        out["Punit0"] = hex(u64(con, 0x4_15C21A70))
        out["Punit8"] = hex(u64(con, 0x4_15C21A78))
        out["R"] = hex(u64(con, 0x415C89498))
        out["mode"] = read_bytes(con, 0x415C20BD0, 1)[0]
        out["eSM"] = u32(con, 0x4172BDBC4)

        # 2)+3) P block vs R copy
        P = u64(con, 0x4_15C21A70)
        R = u64(con, 0x415C89498)
        out["P_meta"] = {}
        if P:
            for nm, off, n in (("6C", 0x6C, 4), ("70", 0x70, 4), ("74", 0x74, 1), ("A0", 0xA0, 4),
                               ("A8", 0xA8, 2), ("AC", 0xAC, 4), ("B0", 0xB0, 4)):
                out["P_meta"][nm] = int.from_bytes(read_bytes(con, P + PD + off, n), "little")
            p0 = rd(con, P + PD + 0xC0, 1558)
            p1 = rd(con, P + PD + 0x192C, 1558)
            out["P_b0_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", p0, 2 * i)[0] != 0x7FFF)
            out["P_b1_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", p1, 2 * i)[0] != 0x7FFF)
            v1 = [struct.unpack_from("<h", p1, 2 * i)[0] for i in range(779)]
            v1v = [x for x in v1 if x != 0x7FFF]
            out["P_b1_minabs"] = min((abs(x) for x in v1v), default=None)
            out["P_b1_small"] = sum(1 for x in v1v if abs(x) <= 20)
            open(os.path.join(HERE, "ns6_%s_%s_Pb0.raw" % (args.tag, ts)), "wb").write(p0)
            open(os.path.join(HERE, "ns6_%s_%s_Pb1.raw" % (args.tag, ts)), "wb").write(p1)
        if R:
            r0 = rd(con, R + PD + 0x6290, 1558)
            r1 = rd(con, R + PD + 0x7AFC, 1558)
            out["R_b0_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", r0, 2 * i)[0] != 0x7FFF)
            out["R_b1_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", r1, 2 * i)[0] != 0x7FFF)
            if P:
                out["same_gen"] = (p0 == r0) and (p1 == r1)
                out["Punit0_eq_8"] = (out["Punit0"] == out["Punit8"])

        # 4) A/B caches
        A = rd(con, 0x4_15C86A54, 779 * 2)
        Bc = rd(con, 0x4_15C85E28, 779 * 4)
        av = struct.unpack("<779H", A)
        bv = struct.unpack("<779I", Bc)
        out["A_stats"] = {"min": min(av), "max": max(av), "mean": round(sum(av) / 779, 1)}
        out["B_stats"] = {"min": min(bv), "max": max(bv)}
        idx = out["S14"]
        if 0 <= idx < 779:
            out["A_at_idx"] = av[idx]
            out["B_at_idx"] = bv[idx]
            out["Ad0_at_idx"] = round(av[idx] * 65536 / bv[idx], 3) if bv[idx] else None
            out["s16_at_idx_from_P"] = struct.unpack_from("<h", p1 if out.get("S80") else p0, 2 * idx)[0] if P else None
        open(os.path.join(HERE, "ns6_%s_%s_A.raw" % (args.tag, ts)), "wb").write(A)
        open(os.path.join(HERE, "ns6_%s_%s_B.raw" % (args.tag, ts)), "wb").write(Bc)

        # 5) hdr 7 slots
        out["hdr"] = []
        for s in range(7):
            b = read_bytes(con, 0x4_15C2D354 + 0xE2B8 * s, 0x20)
            out["hdr"].append([int.from_bytes(b[i:i + 2], "little") for i in (0, 8, 0x10, 0x18)])

        # 6) x4 gate / class
        x4 = rd(con, 0x4_16CC3FB0, 0x80)
        out["x4_f0"] = list(struct.unpack_from("<16H", x4, 0))
        out["x4_25"] = struct.unpack_from("<H", x4, 0x25 * 2)[0]
        out["class_lens2AC"] = u32(con, 0x4_16D2F53C)
        out["lensinfo87"] = read_bytes(con, 0x4_172BF6A7, 1)[0]

        # 7) AF-PD ring
        bufptr = u64(con, CTX + 0x790)
        cnt = struct.unpack("<H", read_bytes(con, CTX + 0x798, 2))[0]
        out["ring_ptr"] = hex(bufptr)
        out["ring_count"] = cnt
        recs = []
        for k in range(2):
            s = (cnt - 1 - k) % RING_N
            rec = rd(con, BUF + RING_HDR + s * RING_SLOT, RING_SLOT)
            vals = struct.unpack("<%dH" % (RING_SLOT // 2), rec)
            recs.append({"slot": s, "seq": vals[0x1AE // 2] if len(vals) > 0x1AE // 2 else None,
                         "anchor": vals[0], "idx": vals[0x17A // 2] if len(vals) > 0x17A // 2 else None,
                         "s16_0_head": list(vals[1:9]),
                         "s16_1_head": list(vals[0xB8 // 2:0xB8 // 2 + 8])})
        out["ring_latest"] = recs

        # 8) DFD gate bits
        out["DFD_enable_15BE35F7"] = read_bytes(con, 0x4_15BE35F7, 1)[0]
        out["ctx6F0"] = read_bytes(con, CTX + 0x6F0, 1)[0]

        fn = os.path.join(HERE, "ns6_%s_%s.json" % (args.tag, ts))
        json.dump(out, open(fn, "w"), ensure_ascii=False, indent=1)
        print(json.dumps({k: out[k] for k in out if k not in ("hdr", "ring_latest", "x4_f0")},
                         ensure_ascii=False, indent=1))
        print("saved", fn)
    finally:
        con.close()


if __name__ == "__main__":
    main()
