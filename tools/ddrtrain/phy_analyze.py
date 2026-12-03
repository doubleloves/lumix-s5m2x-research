#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""phy_analyze.py -- summarize a phy_dump.py output directory.

Compares the dumped 'extra' block against the ROM default table at 0x0820DC94
(0x1E5 u16) inside bootmon_27_full.bin, and prints per-block stats.
"""
import csv
import glob
import os
import struct
import sys

BOOTMON = r"work\smcentry\bootmon_27_full.bin"
BASE = 0x08200000
ROM_EXTRA = 0x0820DC94
ROM_N = 0x1E5


def load(path):
    out = []
    with open(path, newline="", encoding="utf-8") as f:
        r = csv.reader(f)
        next(r, None)
        for row in r:
            out.append(int(row[2], 16))
    return out


def main():
    d = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "out")
    files = sorted(glob.glob(os.path.join(d, "*.csv")))
    if not files:
        print("no csv in", d)
        return 1
    rom = None
    if os.path.exists(BOOTMON):
        with open(BOOTMON, "rb") as f:
            blob = f.read()
        rom = list(struct.unpack_from("<%dH" % ROM_N, blob, ROM_EXTRA - BASE))

    for p in files:
        n = os.path.basename(p)
        v = load(p)
        nz = sum(1 for x in v if x)
        print("%-46s n=%5d nonzero=%5d (%4.1f%%)  first8=%s"
              % (n, len(v), nz, 100.0 * nz / max(len(v), 1),
                 " ".join("%04x" % x for x in v[:8])))
        if n.startswith("extra_") and rom and len(v) >= ROM_N:
            same = sum(1 for i in range(ROM_N) if v[i] == rom[i])
            print("    vs ROM 0x0820DC94: %d/%d identical" % (same, ROM_N))
            diffs = [(i, rom[i], v[i]) for i in range(ROM_N) if v[i] != rom[i]]
            for i, r, x in diffs[:12]:
                print("      idx %3d: rom=%04x dump=%04x" % (i, r, x))
            if len(diffs) > 12:
                print("      ... %d more" % (len(diffs) - 12))
    return 0


if __name__ == "__main__":
    sys.exit(main())
