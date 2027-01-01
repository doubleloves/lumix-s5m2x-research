#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""ns5_catch_rec_t2.py — 等 REC 起来（mode byte 0→2）后立刻抓 T2/block/S 的快照

用途：判 H1 vs H2（REC 后那一瞬 candidate 表是否被换）。
流程：轮询 mode 字节（0x415C20BD0）；==2 → 立刻读：
  - R = [S+0xC0] (u64) → rs
  - T2 = R+0x30B8 (779×16) → ns5_rec_T2.raw
  - block s16: R+0x6290 (b0) / R+0x7AFC (b1) → raw
  - T1 = R+0x8 (779×16) → raw
  - anchor/K/w0 (R+0x61CC / R+0x61B8 / R+0x61C4)
  - S 字段快照: S30 s70 S34 S3C S40 s98 s78 sB8 s8C S0 S2C BF EC mode eSM D0
  - 之后 2 秒内每 ~100 ms 追读 S30/s70/s78/s98（看第一次 main）
保存: work/round11/ns5_rec_<HHMMSS>_{T2,T1,b0,b1}.raw + ns5_rec_<HHMMSS>.json
用法: python3 work/round11/ns5_catch_rec_t2.py [--timeout 120]
（只读；不写相机。）
"""
import argparse
import json
import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "work", "dbgacm", "console"))
from console import Console  # noqa: E402
from console_stage import read_bytes  # noqa: E402

CB = 0x415C20BD0  # mode byte
S = {
    "S30": 0x415C89408, "S34": 0x415C8940C, "S3C": 0x415C89414, "S40": 0x415C89418,
    "s78": 0x415C89450, "s98": 0x415C89470, "s70": 0x415C89448, "s74": 0x415C8944C,
    "sB0": 0x415C89488, "D0": 0x415C894A8, "sB8": 0x415C89490, "s8C": 0x415C89464,
    "S0": 0x415C893D8, "S2C": 0x415C89404, "BF": 0x415C89497, "EC": 0x415C894C4,
    "eSM": 0x4172BDBC4, "s4C": 0x415C89424,
}
S_WIDTH = {"BF": 1, "EC": 1, "eSM": 4, "sB8": 4, "s8C": 4}


def rd(con, pa, n):
    out = bytearray()
    while len(out) < n:
        k = min(2048, n - len(out))
        out += read_bytes(con, pa + len(out), k)
    return bytes(out)


def snap(con):
    d = {}
    for k, pa in S.items():
        n = S_WIDTH.get(k, 4)
        d[k] = int.from_bytes(read_bytes(con, pa, n), "little")
    return d


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--timeout", type=float, default=180.0)
    a = ap.parse_args()
    con = Console()
    con.open()
    ts = time.strftime("%H%M%S")
    try:
        print("waiting for REC (mode==2) ... (timeout %.0fs)" % a.timeout, flush=True)
        t0 = time.time()
        while time.time() - t0 < a.timeout:
            m = read_bytes(con, CB, 1)[0]
            if m == 2:
                break
            time.sleep(0.05)
        else:
            print("timeout: no REC detected"); return
        t_rec = time.time()
        print("REC detected at", time.strftime("%H:%M:%S"), flush=True)
        R = int.from_bytes(read_bytes(con, 0x415C89498, 8), "little")
        PA = R + 0x300000000
        out = {"R": hex(R), "rs": (R - 0x10FD61E18) // 0x96B8, "t": time.strftime("%Y-%m-%d %H:%M:%S")}
        for nm, off, ln in (("T2", 0x30B8, 779 * 16), ("T1", 8, 779 * 16),
                            ("b0", 0x6290, 1558), ("b1", 0x7AFC, 1558),
                            ("u0", 0x68A8, 3116), ("u1", 0x8114, 3116)):
            raw = rd(con, PA + off, ln)
            open(os.path.join(HERE, "ns5_rec_%s_%s.raw" % (ts, nm)), "wb").write(raw)
        for k, off in (("anchor", 0x61CC), ("K", 0x61B8), ("w0", 0x61C4), ("ROI", 0x6168)):
            out[k] = int.from_bytes(read_bytes(con, PA + off, 4), "little")
        out["snap0"] = snap(con)
        out["S14"] = int.from_bytes(read_bytes(con, 0x415C893EC, 4), "little")
        out["S80"] = int.from_bytes(read_bytes(con, 0x415C89458, 4), "little")
        # follow S30/s70 for 2 s
        tr = []
        t1 = time.time()
        while time.time() - t1 < 2.0:
            d = snap(con)
            tr.append((round(time.time() - t_rec, 2), d["S30"], d["s70"], d["s78"], d["s98"], d["sB8"]))
            time.sleep(0.08)
        out["trace"] = tr
        out["snap1"] = tr[-1] if tr else None
        fn = os.path.join(HERE, "ns5_rec_%s.json" % ts)
        json.dump(out, open(fn, "w"), ensure_ascii=False, indent=1)
        print("saved", fn, "R", hex(R), "rs", out["rs"])
        print("t0 snap:", {k: out["snap0"][k] for k in ("S30", "s70", "s78", "s98", "sB8", "s8C", "S0", "S2C", "D0")})
        for r in tr[:15]:
            print("  +%.2fs S30=%d s70=%d s78=%d s98=%d sB8=%d" % r)
    finally:
        con.close()


if __name__ == "__main__":
    main()
