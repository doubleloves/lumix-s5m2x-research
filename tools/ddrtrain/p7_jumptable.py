# -*- coding: utf-8 -*-
"""P7: decode the opcode jump table at 0x820dc08 and dump DDR data tables."""
import struct
from pathlib import Path

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()

print("=== jump table @0x820dc08 (16 x s16 offsets from 0x82047c4) ===")
tbl = 0x0820dc08 - BASE
for i in range(16):
    off = struct.unpack_from("<h", p, tbl + 2 * i)[0]
    print(f"opcode {i:2d} (0x{i:x}): off={off:6d} -> 0x{0x082047c4 + off*4:08x}")

print("\n=== 0x0820dbf0 - 0x0820dc50 raw ===")
for i in range(0x0dbf0, 0x0dc50, 16):
    c = p[i:i+16]
    print(f"0x{BASE+i:08x}  {c.hex(' ')}")

# also dump the dcb8 table (used at 0x82042c8: adrp 0x820d000 + 0xbf0, ldrb -> jump table)
print("\n=== byte jump table @0x820dbf0 ===")
for i in range(8):
    print(f"idx {i}: 0x{p[0x0dbf0+i]:02x}")
