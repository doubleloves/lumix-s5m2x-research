# -*- coding: utf-8 -*-
"""P5: decode register-write list tables at 0x82040a0 format (u32 addr, u16 val, u16 pad) until addr==0."""
import struct
from pathlib import Path

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()

def decode(a, limit=400):
    off = a - BASE
    out = []
    for i in range(limit):
        addr, val = struct.unpack_from("<IH", p, off + 8 * i)
        if addr == 0:
            out.append((a + 8 * i, 0, 0))
            break
        out.append((a + 8 * i, addr, val))
    return out

for start, name in [(0x082105f0, "head-script?")]:
    print(f"=== {name} @0x{start:08x} ===")
    for off, addr, val in decode(start):
        if addr == 0:
            print(f"  0x{off:08x}: END")
            break
        print(f"  0x{off:08x}: [0x{addr:08x}] = 0x{val:04x}")

print("\n=== raw text region 0x082105c0-0x08210820 ===")
for i in range(0x105c0, 0x10820, 16):
    chunk = p[i:i+16]
    print(f"0x{BASE+i:08x}  {chunk.hex(' '):<48}  " + "".join(chr(c) if 32 <= c < 127 else '.' for c in chunk))
