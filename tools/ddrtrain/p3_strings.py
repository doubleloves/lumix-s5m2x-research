# -*- coding: utf-8 -*-
"""P3: list all ASCII strings >=4 with address; and scan all 64-bit literal constants."""
import re, struct
from pathlib import Path
from collections import Counter

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()

print("=== strings >=5 chars ===")
for m in re.finditer(rb"[\x20-\x7e]{5,}\x00", p):
    s = m.group()[:-1]
    if len(s) >= 5:
        print(f"0x{BASE+m.start():08x}  {s.decode()}")

print("\n=== 64-bit words that look like absolute addresses (0x08xxxxxx / 0x1xxxxxxx / 0x4xxxxxxxx) ===")
seen = Counter()
for off in range(0, len(p) - 7, 8):
    v = struct.unpack_from("<Q", p, off)[0]
    if 0x08000000 <= v < 0x08220000:
        seen[v] += 1
        print(f"0x{BASE+off:08x}: 0x{v:08x}")
print("done")
