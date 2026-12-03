# -*- coding: utf-8 -*-
from pathlib import Path
BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()
def hd(start, n):
    print(f"\n=== 0x{start:08x} ===")
    for i in range(0, n, 16):
        a = start + i
        c = p[a - BASE:a - BASE + 16]
        print(f"{a:08x}  " + " ".join(f"{b:02x}" for b in c))
hd(0x0820453c, 0x140)
