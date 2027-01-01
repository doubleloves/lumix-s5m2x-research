#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""ns3_watch_t2.py — 轮询 record T2 的 score/s16，等「好候选」出现（→ 立刻按 REC）

原理（2026-12-18）：A1 在机时 pick = argmin|bucket−30|；若 T2 里有 score∈{29,30,31,32}
的 valid 行 → 会选中它 → s16∈[−20,20] → F2 三闸可过 → S4C → s98=5 → CALL 停。
（证据：12:41 ns1 的 T2 idx342 score=32 → s16≈19。）

读什么：R=[S+0xC0] → T2 = R+0x30B8（779×16 B：+4 base(s32)、+0xC score(u16)）
        anchor=R+0x61CC、K=R+0x61B8、rs=(R−R0)/0x96B8、byte0=u8[R]
判据：valid = score ≤ 0x3C；对每条算 s16≈(base−anchor)*65536/K；
      HIT ⇔ 存在 valid 且 |s16|≤20（等价 score∈{29..32}）。

用法：
  python3 work/round11/ns3_watch_t2.py                # 一直轮询，HIT 时打印并继续
  python3 work/round11/ns3_watch_t2.py --once          # 只读一次并打印
  python3 work/round11/ns3_watch_t2.py --interval 1.0  # 轮询间隔（秒）
（HIT 后由人「按 REC」；本脚本只读、不写相机。）
"""
import argparse
import struct
import sys
import time
import os

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "work", "dbgacm", "console"))
from console import Console  # noqa: E402
from console_stage import read_bytes  # noqa: E402

S = 0x415C89498   # S+0xC0 (R)
R0 = 0x10FD61E18
T2OFF = 0x30B8
T2LEN = 779 * 16


def rd(con, pa, n):
    out = bytearray()
    while len(out) < n:
        k = min(2048, n - len(out))
        out += read_bytes(con, pa + len(out), k)
    return bytes(out)


def u32(con, pa):
    return int.from_bytes(read_bytes(con, pa, 4), "little")


def scan(con):
    R = int.from_bytes(read_bytes(con, S, 8), "little")
    if not R:
        return {"R": 0, "hit": False, "reason": "R=0"}
    PA = R + 0x300000000
    b0 = read_bytes(con, PA, 1)[0]
    anchor = u32(con, PA + 0x61CC)
    K = u32(con, PA + 0x61B8)
    raw = rd(con, PA + T2OFF, T2LEN)
    vals = []
    for i in range(779):
        s = int.from_bytes(raw[i * 16 + 12:i * 16 + 14], "little")
        if s <= 0x3C:
            b = int.from_bytes(raw[i * 16 + 4:i * 16 + 8], "little", signed=True)
            s16 = round((b - anchor) * 65536 / K) if K else 0
            vals.append((i, s, b, s16))
    if not vals:
        return {"R": R, "rs": (R - R0) // 0x96B8, "byte0": b0, "anchor": anchor,
                "K": K, "nvalid": 0, "hit": False}
    vals.sort(key=lambda x: abs(x[1] - 30))
    best = vals[0]
    hit = abs(best[1] - 30) <= 2 and abs(best[3]) <= 20
    return {"R": R, "rs": (R - R0) // 0x96B8, "byte0": b0, "anchor": anchor,
            "K": K, "nvalid": len(vals), "best": best, "hit": hit,
            "n_small": sum(1 for v in vals if abs(v[3]) <= 20)}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--interval", type=float, default=1.0)
    ap.add_argument("--once", action="store_true")
    a = ap.parse_args()
    con = Console()
    con.open()
    try:
        while True:
            try:
                r = scan(con)
            except Exception as e:  # noqa: BLE001
                print(time.strftime("%H:%M:%S"), "read err:", str(e)[:120], flush=True)
                time.sleep(a.interval)
                continue
            ts = time.strftime("%H:%M:%S")
            if r.get("nvalid"):
                i, s, b, s16 = r["best"]
                print("%s R=%s rs=%s byte0=%s nvalid=%d | best: idx=%d score=%d s16=%+d | n_small=%d %s" % (
                    ts, hex(r["R"]), r["rs"], r["byte0"], r["nvalid"], i, s, s16,
                    r.get("n_small", 0), "*** HIT → 按 REC ***" if r.get("hit") else ""), flush=True)
            else:
                print("%s R=%s rs=%s byte0=%s nvalid=0" % (ts, hex(r.get("R", 0)), r.get("rs"), r.get("byte0")), flush=True)
            if a.once:
                break
            time.sleep(a.interval)
    finally:
        con.close()


if __name__ == "__main__":
    main()
