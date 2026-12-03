# -*- coding: utf-8 -*-
"""P14: raw hexdump around key tables."""
import sys
from pathlib import Path

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()

def hd(start, n):
    print(f"\n=== 0x{start:08x} ({n} bytes) ===")
    for i in range(0, n, 16):
        a = start + i
        c = p[a - BASE:a - BASE + 16]
        hexs = " ".join(f"{b:02x}" for b in c)
        asc = "".join(chr(b) if 32 <= b < 127 else "." for b in c)
        print(f"{a:08x}  {hexs:<47}  {asc}")

for s, n in [(0x0820c000, 0x100), (0x0820c060, 0x80), (0x0820c03e, 0x40),
             (0x0820d270, 0x60), (0x0820dc90, 0x60), (0x0820dc00, 0x20)]:
    hd(s, n)
