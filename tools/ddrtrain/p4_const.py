# -*- coding: utf-8 -*-
"""P4: find raw little-endian u32 constants in the payload (data tables & literal pools)."""
import struct, sys
from pathlib import Path

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()

targets = [int(x, 16) for x in sys.argv[1:]]
for t in targets:
    b = struct.pack("<I", t)
    n = 0
    i = p.find(b)
    while i != -1:
        print(f"0x{t:08x} at file 0x{i:06x} addr 0x{BASE+i:08x}")
        n += 1
        i = p.find(b, i + 1)
    if n == 0:
        print(f"0x{t:08x} : not found as raw u32")
