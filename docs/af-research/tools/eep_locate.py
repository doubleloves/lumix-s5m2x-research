# -*- coding: utf-8 -*-
"""Locate every copy of the eep AF block in the NAND image and test base shifts."""
import struct
from pathlib import Path

COMP = Path(r"../comps")
NAND = Path(r"work/s5m2x-pristine-head.raw")
SIG = bytes.fromhex("12001800300048006000c00080018001")
raw = NAND.read_bytes()
loc = (COMP / "18_eep_fix.bin").read_bytes()


def all_offsets(buf, pat):
    out, i = [], buf.find(pat)
    while i >= 0:
        out.append(i)
        i = buf.find(pat, i + 1)
    return out


print("signature copies:", [hex(x) for x in all_offsets(raw, SIG)])

# Locate the local file head (64 B) inside NAND, if present verbatim.
head = loc[:64]
print("local head copies:", [hex(x) for x in all_offsets(raw, head)][:10])

for i in all_offsets(raw, SIG):
    eep = i - 0x5D90
    print(f"\ncandidate 0x{eep:X}")
    for off in (0x56A0, 0x5DAE, 0x5DB8, 0xAD72):
        v = struct.unpack_from("<H", raw, eep + off)[0]
        print(f"  +0x{off:X} = {v}")

# Search for the exact 16-byte block around 0x56A0 of the local file.
for off in (0x5690, 0x56A0, 0x56B0):
    pat = loc[off:off + 16]
    hits = all_offsets(raw, pat)
    print(f"local +0x{off:X} {pat.hex()} -> {[hex(h) for h in hits][:6]}")
