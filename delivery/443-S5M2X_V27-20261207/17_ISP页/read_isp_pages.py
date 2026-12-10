#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""read_isp_pages.py — read the 16 ISP/CE 1 KiB pages in one service session.

Usage:
  python work\realread\read_isp_pages.py --tag base
  python work\realread\read_isp_pages.py --tag vlog
The tag names the output folder: work\realread\ISP\<tag>\.
Read-only: only 0x5C page reads; no writes.
"""
import argparse
import struct
import sys
from datetime import datetime
from pathlib import Path

sys.path.insert(0, r"work\ctl")
import lumixctl  # noqa: E402

ADDRS = [0x16000000 + i * 0x400 for i in range(16)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="base")
    ap.add_argument("--outroot", default=r"work\realread\ISP")
    a = ap.parse_args()
    out = Path(a.outroot) / a.tag
    out.mkdir(parents=True, exist_ok=True)
    s = lumixctl.Session(budget=420)
    print("session ready; tag=%s; out=%s" % (a.tag, out))
    lines = ["tag=%s time=%s" % (a.tag, datetime.now().isoformat(timespec="seconds"))]
    ok = 0
    for addr in ADDRS:
        p = out / ("page_%08X.bin" % addr)
        try:
            b = s.read1k(addr)
        except Exception as e:  # noqa: BLE001
            print("0x%08X FAIL %s" % (addr, e))
            lines.append("0x%08X FAIL %s" % (addr, e))
            break
        p.write_bytes(b)
        nz = sum(1 for i in range(0, len(b), 4) if struct.unpack_from("<I", b, i)[0])
        first = []
        for i in range(0, len(b), 4):
            v = struct.unpack_from("<I", b, i)[0]
            if v and len(first) < 4:
                first.append("+0x%03X=0x%08X" % (i, v))
        msg = "0x%08X ok nonzero=%d %s" % (addr, nz, " ".join(first))
        print(msg)
        lines.append(msg)
        ok += 1
    lines.append("pages_ok=%d used=%d" % (ok, s.used))
    (out / "manifest.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("pages_ok=%d used=%d" % (ok, s.used))


if __name__ == "__main__":
    main()
