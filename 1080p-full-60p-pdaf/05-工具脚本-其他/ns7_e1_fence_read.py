#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""ns7_e1_fence_read.py — E1 围栏全读（0 改）：判 H01 同代 + P block/S30 关系

一次 read 抓：
  - scalars: S30 S34 S3C S40 S44 S2C S0 S10(u8) S12(u16) S14(u16) S80 S70 S78 S98 S8C SB8
             S4C S24 S1C S20 S88 S89 S90 S94 D0 sB0 s74 sA8 sAC
  - Punit0/Punit8, R
  - P block: P+0xC0 / P+0x192C (s16 1558B) + u32 P+0x6D8 / P+0x1F44
  - R copy blocks: R+0x6290 / R+0x7AFC ; T2 R+0x30B8 ; T1 R+8 ; u0 R+0x68A8 ; u1 R+0x8114
  - anchor R+0x61CC ; K R+0x61B8 ; w0 R+0x61C4 ; ROI R+0x6168
  - ring: ctx+0x790 ptr, ctx+0x798 count, latest 2 slots
  - hdr 7 slots, x4 (0x1_16CC3FB0: byte 0x25, byte 0x4D), A/B caches
  - D: 0x415C89095..4C, D56, D58, D36e, D36f
judge:
  same_gen = (Pb0==Rb0) and (Pb1==Rb1) ; S30 == Pblock[S80][S14]? ; S30 in Pblock? ; etc.

usage: python3 work/round11/ns7_e1_fence_read.py --tag e1pre
"""
import argparse, json, os, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "work", "dbgacm", "console"))
from console import Console  # noqa: E402
from console_stage import read_bytes  # noqa: E402

PD = 0x300000000
CTX = 0x4_15C0C1E0
BUF = 0x4_15D1E1A8
RING_HDR, RING_SLOT, RING_N = 0xEE, 0x1B0, 18


def rd(con, pa, n):
    out = bytearray()
    while len(out) < n:
        k = min(2048, n - len(out))
        out += read_bytes(con, pa + len(out), k)
    return bytes(out)


def u(con, pa, n=4):
    return int.from_bytes(read_bytes(con, pa, n), "little")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="e1")
    a = ap.parse_args()
    ts = time.strftime("%H%M%S")
    con = Console(); con.open()
    out = {"ts": time.strftime("%Y-%m-%d %H:%M:%S"), "tag": a.tag}
    try:
        # scalars
        sc = {"S0": (0x415C893D8, 4), "S10": (0x415C893E8, 1), "S12": (0x415C893EA, 2), "S14": (0x415C893EC, 2),
              "S80": (0x415C89458, 4), "S30": (0x415C89408, 4), "S34": (0x415C8940C, 4), "S3C": (0x415C89414, 4),
              "S40": (0x415C89418, 4), "S44": (0x415C8941C, 4), "S2C": (0x415C89404, 4),
              "S70": (0x415C89448, 4), "S74": (0x415C8944C, 4), "S78": (0x415C89450, 4), "S98": (0x415C89470, 4),
              "S8C": (0x415C89464, 4), "SB8": (0x415C89490, 4), "S4C": (0x415C89424, 4),
              "S24": (0x415C893FC, 4), "S1C": (0x415C893F4, 4), "S20": (0x415C893F8, 4),
              "S88": (0x415C89460, 4), "S89": (0x415C89461, 1), "S90": (0x415C89462, 1), "S94": (0x415C8946C, 1),
              "D0": (0x415C894A8, 4), "sB0": (0x415C89488, 4), "sA8": (0x415C89480, 4), "sAC": (0x415C89484, 4),
              "D56": (0x415C890A6, 1), "D58": (0x415C890A8, 1), "D36e": (0x415C893BE, 1), "D36f": (0x415C893BF, 1),
              "mode": (0x415C20BD0, 1), "eSM": (0x4172BDBC4, 4)}
        for k, (pa, n) in sc.items():
            out[k] = int.from_bytes(read_bytes(con, pa, n), "little")
        out["D45"] = read_bytes(con, 0x415C89095, 1)[0]
        out["D46"] = read_bytes(con, 0x415C89096, 1)[0]
        out["D47"] = read_bytes(con, 0x415C89097, 1)[0]
        out["D48"] = read_bytes(con, 0x415C89098, 1)[0]
        out["D49"] = read_bytes(con, 0x415C89099, 1)[0]
        out["D4a"] = read_bytes(con, 0x415C8909A, 1)[0]
        out["D4b"] = read_bytes(con, 0x415C8909B, 1)[0]
        out["D4c"] = read_bytes(con, 0x415C8909C, 1)[0]

        out["Punit0"] = hex(u(con, 0x4_15C21A70, 8)); out["Punit8"] = hex(u(con, 0x4_15C21A78, 8))
        R = u(con, 0x415C89498, 8); out["R"] = hex(R)

        P = u(con, 0x4_15C21A70, 8)
        if P:
            p0 = rd(con, P + PD + 0xC0, 1558); p1 = rd(con, P + PD + 0x192C, 1558)
            out["P_b0_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", p0, 2 * i)[0] != 0x7FFF)
            out["P_b1_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", p1, 2 * i)[0] != 0x7FFF)
            pv1 = [struct.unpack_from("<h", p1, 2 * i)[0] for i in range(779)]
            out["P_b1_minabs"] = min((abs(x) for x in pv1 if x != 0x7FFF), default=None)
            out["P_b1_small"] = sum(1 for x in pv1 if x != 0x7FFF and abs(x) <= 20)
            open(os.path.join(HERE, f"e1_{a.tag}_{ts}_Pb0.raw"), "wb").write(p0)
            open(os.path.join(HERE, f"e1_{a.tag}_{ts}_Pb1.raw"), "wb").write(p1)
        if R:
            r0 = rd(con, R + PD + 0x6290, 1558); r1 = rd(con, R + PD + 0x7AFC, 1558)
            out["R_b0_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", r0, 2 * i)[0] != 0x7FFF)
            out["R_b1_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", r1, 2 * i)[0] != 0x7FFF)
            out["same_gen"] = (P != 0 and p0 == r0 and p1 == r1)
            out["same_gen_b0"] = (P != 0 and p0 == r0)
            out["same_gen_b1"] = (P != 0 and p1 == r1)
            out["anchor"] = u(con, R + PD + 0x61CC); out["K"] = u(con, R + PD + 0x61B8); out["w0"] = u(con, R + PD + 0x61C4)
            out["ROI"] = hex(u(con, R + PD + 0x6168))
            open(os.path.join(HERE, f"e1_{a.tag}_{ts}_T2.raw"), "wb").write(rd(con, R + PD + 0x30B8, 779 * 16))
            open(os.path.join(HERE, f"e1_{a.tag}_{ts}_T1.raw"), "wb").write(rd(con, R + PD + 8, 779 * 16))
            open(os.path.join(HERE, f"e1_{a.tag}_{ts}_u0.raw"), "wb").write(rd(con, R + PD + 0x68A8, 3116))
            open(os.path.join(HERE, f"e1_{a.tag}_{ts}_u1.raw"), "wb").write(rd(con, R + PD + 0x8114, 3116))
            # judges
            if P:
                S80 = out["S80"]; S14 = out["S14"]
                arr = p1 if S80 else p0
                out["s16_P_at_S14"] = struct.unpack_from("<h", arr, 2 * S14)[0] if S14 < 779 else None
                out["S30_eq_P_at_S14"] = (out["s16_P_at_S14"] == out["S30"])
                v = struct.unpack_from("<%dh" % 779, p1 if S80 else p0, 0)
                out["S30_in_Pblock"] = out["S30"] in v
            # S14 vs S70>>16
            out["S70_idx"] = out["S70"] >> 16 if out["S70"] < 0x7FFFFFFF else None

        # ring
        bufptr = u(con, CTX + 0x790, 8); cnt = struct.unpack("<H", read_bytes(con, CTX + 0x798, 2))[0]
        out["ring_ptr"] = hex(bufptr); out["ring_count"] = cnt
        recs = []
        if cnt:
            for k in range(2):
                s = (cnt - 1 - k) % RING_N
                rec = rd(con, BUF + RING_HDR + s * RING_SLOT, RING_SLOT)
                vals = struct.unpack("<%dH" % (RING_SLOT // 2), rec)
                recs.append({"slot": s, "seq": vals[0x1AE // 2], "anchor": vals[0], "idx": vals[0x17A // 2]})
            out["ring_latest"] = recs

        # hdr / x4 / A-B
        out["hdr"] = [[int.from_bytes(read_bytes(con, 0x4_15C2D354 + 0xE2B8 * s + off, 2), "little") for off in (0, 8, 0x10, 0x18)] for s in range(7)]
        out["x4_b25"] = read_bytes(con, 0x4_16CC3FB0 + 0x25, 1)[0]
        out["x4_b4d"] = read_bytes(con, 0x4_16CC3FB0 + 0x4D, 1)[0]
        out["x4_0c"] = int.from_bytes(read_bytes(con, 0x4_16CC3FB0 + 0x0C, 4), "little")
        A = rd(con, 0x4_15C86A54, 779 * 2); Bc = rd(con, 0x4_15C85E28, 779 * 4)
        av = struct.unpack("<779H", A); bv = struct.unpack("<779I", Bc)
        out["A_at_S14"] = av[out["S14"]] if out["S14"] < 779 else None
        out["B_at_S14"] = bv[out["S14"]] if out["S14"] < 779 else None
        out["Ad0_at_S14"] = round(av[out["S14"]] * 65536 / bv[out["S14"]], 2) if out["S14"] < 779 and bv[out["S14"]] else None

        fn = os.path.join(HERE, f"e1_{a.tag}_{ts}.json")
        json.dump(out, open(fn, "w"), ensure_ascii=False, indent=1)
        print(json.dumps({k: v for k, v in out.items() if k not in ("hdr", "ring_latest")}, ensure_ascii=False))
        print("saved", fn)
    finally:
        con.close()


if __name__ == "__main__":
    main()
