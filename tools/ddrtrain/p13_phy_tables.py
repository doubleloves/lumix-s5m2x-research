# -*- coding: utf-8 -*-
"""P13: dump/compare DDR PHY quickboot tables."""
import struct
from pathlib import Path

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()

def u16s(addr, n):
    return list(struct.unpack_from("<%dH" % n, p, addr - BASE))

def dump(name, addr, n, per=8):
    vals = u16s(addr, n)
    print(f"\n=== {name} @0x{addr:08x}  n={n} ===")
    for i in range(0, n, per):
        row = vals[i:i+per]
        print(f"  [{i:4d}] " + " ".join(f"{v:04x}" for v in row))

a = 0x0820c008
dump("ch0 small", a, 0x36 // 2)
dump("ch1 small", 0x0820c03e, 0x36 // 2)
dump("ch0 big(0x1e5)", 0x0820c074, 0x1e5)
dump("ch1 big(0x1e5)", 0x0820d278, 0x1e5)

v0 = u16s(0x0820c074, 0x1e5)
v1 = u16s(0x0820d278, 0x1e5)
diff = [(i, x, y) for i, (x, y) in enumerate(zip(v0, v1)) if x != y]
print(f"\nch0 vs ch1 big diff count = {len(diff)}")
for d in diff[:60]:
    print("  idx %d: ch0=%04x ch1=%04x" % d)
