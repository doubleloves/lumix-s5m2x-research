# -*- coding: utf-8 -*-
"""P8: decode the DDR command list at 0x821c000."""
import struct
from pathlib import Path

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()

START = 0x0821c000
END = 0x0821f800

def u32(a): return struct.unpack_from("<I", p, a - BASE)[0]
def u16(a): return struct.unpack_from("<H", p, a - BASE)[0]

print("=== raw first 64 bytes of 0x821c000 ===")
for i in range(0, 64, 16):
    print(f"0x{START+i:08x}  {p[START-BASE+i:START-BASE+i+16].hex(' ')}")

n = 0
a = START
while a < END and n < 2200:
    w0 = u32(a)
    op = w0 >> 28
    idx = w0 & 0x0FFFFFFF
    w1 = u32(a + 4)
    print(f"0x{a:08x}  op={op:x} idx=0x{idx:07x} w1=0x{w1:08x}")
    a += 8
    n += 1
    if op == 15:
        print("   (opcode 15 = end)")
        break
print("records:", n)
