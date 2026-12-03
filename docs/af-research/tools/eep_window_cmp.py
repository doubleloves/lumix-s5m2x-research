# -*- coding: utf-8 -*-
"""Compare AF parameter windows between 18_eep_fix and the NAND candidate."""
from pathlib import Path

COMP = Path(r"../comps")
NAND = Path(r"work/s5m2x-pristine-head.raw")
loc = (COMP / "18_eep_fix.bin").read_bytes()
raw = NAND.read_bytes()
cand = 0x669C2C0
for start, n in ((0x56A0, 32), (0x5D80, 96), (0xAD60, 32)):
    print(f"--- +0x{start:X} ---")
    print("local", loc[start:start + n].hex())
    print("nand ", raw[cand + start:cand + start + n].hex())

for start, n in ((0x5D80, 96), (0x5D90, 16), (0x56A0, 16)):
    pat = loc[start:start + n]
    hits, i = [], raw.find(pat)
    while i >= 0 and len(hits) < 10:
        hits.append(i)
        i = raw.find(pat, i + 1)
    print(f"local +0x{start:X} len={n} hits={[hex(h) for h in hits]}")

# How many non-zero bytes in local eep, and where do they cluster?
nz = [i for i, b in enumerate(loc) if b]
print("nonzero bytes:", len(nz), "first", hex(nz[0]), "last", hex(nz[-1]))
