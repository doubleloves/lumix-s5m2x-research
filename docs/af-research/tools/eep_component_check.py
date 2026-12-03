# -*- coding: utf-8 -*-
"""Compare the 18_eep_fix component embedded in NAND at 0x108000 with local file."""
import struct
from pathlib import Path

COMP = Path(r"../comps")
NAND = Path(r"work/s5m2x-pristine-head.raw")
loc = (COMP / "18_eep_fix.bin").read_bytes()
raw = NAND.read_bytes()
base = 0x108000
blob = raw[base:base + len(loc)]
diff = [i for i in range(len(loc)) if loc[i] != blob[i]]
print("component at 0x108000: diff_bytes=", len(diff), "first=", [hex(x) for x in diff[:10]])
print("local 56A0", struct.unpack_from("<H", loc, 0x56A0)[0], "nand", struct.unpack_from("<H", blob, 0x56A0)[0])
print("local 5DAE", struct.unpack_from("<H", loc, 0x5DAE)[0], "nand", struct.unpack_from("<H", blob, 0x5DAE)[0])
print("local head", loc[:16].hex())
print("nand  head", blob[:16].hex())

# If it is verbatim, what surrounds it (component header)?
print("before", raw[base - 32:base].hex())
print("after ", raw[base + len(loc):base + len(loc) + 32].hex())
