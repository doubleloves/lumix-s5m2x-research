# -*- coding: utf-8 -*-
"""Compare 18_eep_fix variants and locate the AF parameter block inside a NAND image."""
import struct
from pathlib import Path

COMP = Path(r"../comps")
NAND = Path(r"work/s5m2x-pristine-head.raw")
SIG = bytes.fromhex("12001800300048006000c00080018001")


def fields(b, base=0):
    return {
        "56A0": struct.unpack_from("<H", b, base + 0x56A0)[0],
        "5DAE": struct.unpack_from("<H", b, base + 0x5DAE)[0],
        "5DB0": struct.unpack_from("<H", b, base + 0x5DB0)[0],
        "5DB2": struct.unpack_from("<H", b, base + 0x5DB2)[0],
        "5DB8": struct.unpack_from("<H", b, base + 0x5DB8)[0],
        "AD72": struct.unpack_from("<H", b, base + 0xAD72)[0],
    }


for name in ["15_eep_ow_a.bin", "16_eep_ow_b.bin", "17_eep_adj.bin",
             "18_eep_fix.bin", "18_eep_fix_V27_56A0_65.bin"]:
    p = COMP / name if name != "18_eep_fix_V27_56A0_65.bin" else Path(
        r"local-work/afcompare\patches\18_eep_fix_V27_56A0_65.bin")
    if not p.exists():
        print(name, "MISSING")
        continue
    b = p.read_bytes()
    print(f"{name:34s} len={len(b):7d} {fields(b)}")

raw = NAND.read_bytes()
print("NAND size", len(raw))
i = raw.find(SIG)
print("signature at 0x%X" % i)
eep = i - 0x5D90
print("candidate eep base 0x%X" % eep)
print("fields", fields(raw, eep))
print("head", raw[eep:eep + 16].hex())

# Which local component best matches the 128 KiB at candidate base?
blob = raw[eep:eep + 131072]
for name in ["15_eep_ow_a.bin", "16_eep_ow_b.bin", "17_eep_adj.bin", "18_eep_fix.bin"]:
    c = (COMP / name).read_bytes()
    if len(c) != len(blob):
        print(name, "size mismatch")
        continue
    diff = [k for k in range(len(c)) if c[k] != blob[k]]
    print(f"{name:20s} diff_bytes={len(diff)} first={diff[:8]}")
