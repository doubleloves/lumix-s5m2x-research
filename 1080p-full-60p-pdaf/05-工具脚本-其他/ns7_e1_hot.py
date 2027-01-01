#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""ns7_e1_hot.py — E1 快读（REC 中打，<~3-5 s）：判同代 / S30 与 P block 关系
reads: S 标量 + Punit0/8 + R + P b0/b1 + R b0/b1 + T2 + anchor/K/w0
usage: python3 work/round11/ns7_e1_hot.py --tag e1hot
"""
import argparse, json, os, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "work", "dbgacm", "console"))
from console import Console  # noqa: E402
from console_stage import read_bytes  # noqa: E402

PD = 0x300000000

def rd(con, pa, n):
    out = bytearray()
    while len(out) < n:
        k = min(2048, n - len(out))
        out += read_bytes(con, pa + len(out), k)
    return bytes(out)

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--tag", default="e1hot"); a = ap.parse_args()
    ts = time.strftime("%H%M%S"); t0 = time.time()
    con = Console(); con.open(); out = {"ts": time.strftime("%Y-%m-%d %H:%M:%S"), "tag": a.tag}
    try:
        sc = {"S0": (0x415C893D8, 4), "S10": (0x415C893E8, 1), "S14": (0x415C893EC, 2), "S80": (0x415C89458, 4),
              "S30": (0x415C89408, 4), "S34": (0x415C8940C, 4), "S3C": (0x415C89414, 4), "S40": (0x415C89418, 4),
              "S44": (0x415C8941C, 4), "S2C": (0x415C89404, 4), "S70": (0x415C89448, 4), "S74": (0x415C8944C, 4),
              "S78": (0x415C89450, 4), "S98": (0x415C89470, 4), "S8C": (0x415C89464, 4), "SB8": (0x415C89490, 4),
              "S4C": (0x415C89424, 4), "S88": (0x415C89460, 4), "S94": (0x415C8946C, 1),
              "D0": (0x415C894A8, 4), "mode": (0x415C20BD0, 1), "eSM": (0x4172BDBC4, 4),
              "D56": (0x415C890A6, 1), "D58": (0x415C890A8, 1), "D36f": (0x415C893BF, 1)}
        for k, (pa, n) in sc.items():
            out[k] = int.from_bytes(read_bytes(con, pa, n), "little")
        out["Punit0"] = hex(int.from_bytes(read_bytes(con, 0x4_15C21A70, 8), "little"))
        out["Punit8"] = hex(int.from_bytes(read_bytes(con, 0x4_15C21A78, 8), "little"))
        out["R"] = hex(int.from_bytes(read_bytes(con, 0x415C89498, 8), "little"))
        P = int(out["Punit0"], 16); R = int(out["R"], 16)
        if P:
            p0 = rd(con, P + PD + 0xC0, 1558); p1 = rd(con, P + PD + 0x192C, 1558)
            out["P_b0_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", p0, 2*i)[0] != 0x7FFF)
            out["P_b1_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", p1, 2*i)[0] != 0x7FFF)
            v1 = [struct.unpack_from("<h", p1, 2*i)[0] for i in range(779)]
            out["P_b1_minabs"] = min((abs(x) for x in v1 if x != 0x7FFF), default=None)
            out["P_b1_small"] = sum(1 for x in v1 if x != 0x7FFF and abs(x) <= 20)
            open(os.path.join(HERE, f"e1_{a.tag}_{ts}_Pb0.raw"), "wb").write(p0)
            open(os.path.join(HERE, f"e1_{a.tag}_{ts}_Pb1.raw"), "wb").write(p1)
        if R:
            r0 = rd(con, R + PD + 0x6290, 1558); r1 = rd(con, R + PD + 0x7AFC, 1558)
            out["R_b0_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", r0, 2*i)[0] != 0x7FFF)
            out["R_b1_nvalid"] = sum(1 for i in range(779) if struct.unpack_from("<h", r1, 2*i)[0] != 0x7FFF)
            out["same_gen"] = (P != 0 and p0 == r0 and p1 == r1)
            out["same_gen_b0"] = (P != 0 and p0 == r0); out["same_gen_b1"] = (P != 0 and p1 == r1)
            out["anchor"] = int.from_bytes(read_bytes(con, R + PD + 0x61CC, 4), "little")
            out["K"] = int.from_bytes(read_bytes(con, R + PD + 0x61B8, 4), "little")
            out["w0"] = int.from_bytes(read_bytes(con, R + PD + 0x61C4, 4), "little")
            open(os.path.join(HERE, f"e1_{a.tag}_{ts}_T2.raw"), "wb").write(rd(con, R + PD + 0x30B8, 779 * 16))
            u0 = rd(con, R + PD + 0x68A8, 3116); u1 = rd(con, R + PD + 0x8114, 3116)
            open(os.path.join(HERE, f"e1_{a.tag}_{ts}_u0.raw"), "wb").write(u0)
            open(os.path.join(HERE, f"e1_{a.tag}_{ts}_u1.raw"), "wb").write(u1)
            if P:
                arr = p1 if out["S80"] else p0
                out["s16_P_at_S14"] = struct.unpack_from("<h", arr, 2 * out["S14"])[0] if out["S14"] < 779 else None
                out["S30_eq_P_at_S14"] = (out["s16_P_at_S14"] == out["S30"])
                v = struct.unpack_from("<%dh" % 779, arr, 0)
                out["S30_in_Pblock"] = out["S30"] in v
                out["S14_eq_S70idx"] = (out["S14"] == (out["S70"] >> 16) if out["S70"] < 0x7fffffff else None)
                U0 = struct.unpack("<779I", u0); U1 = struct.unpack("<779I", u1)
                v0 = struct.unpack("<779h", p0); v1b = struct.unpack("<779h", p1)
                for tag2, vv, UU in (("b0", v0, U0), ("b1", v1b, U1)):
                    g = [(i, vv[i], UU[i]) for i in range(779) if vv[i] != 0x7FFF and abs(vv[i]) <= 20]
                    out["good_" + tag2] = g[:20]
                    out["good_acc_" + tag2] = [x for x in g if x[2] <= 1][:20]
        out["dt_s"] = round(time.time() - t0, 2)
        fn = os.path.join(HERE, f"e1_{a.tag}_{ts}.json")
        json.dump(out, open(fn, "w"), ensure_ascii=False, indent=1)
        print(json.dumps(out, ensure_ascii=False)); print("saved", fn)
    finally:
        con.close()

if __name__ == "__main__":
    main()
