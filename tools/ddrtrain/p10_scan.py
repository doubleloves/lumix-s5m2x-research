# -*- coding: utf-8 -*-
"""P10: scan a binary for u32/u64 constants of interest."""
import struct, sys
from pathlib import Path

path = sys.argv[1]
base = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0
b = Path(path).read_bytes()
targets64 = [0x180000000, 0x200000000, 0x400000000, 0x500000000, 0x580000000,
             0x600000000, 0x480000000, 0x4C0000000, 0x1_00000000, 0x80000000,
             0x100000000, 0x140000000]
print(f"file={path} size={len(b)} base=0x{base:x}")
for t in targets64:
    if t > 0xFFFFFFFF:
        pat = struct.pack("<Q", t)
        i = b.find(pat); n = 0
        while i != -1 and n < 20:
            print(f"  u64 0x{t:x} @ file 0x{i:x} vaddr 0x{base+i:x}")
            n += 1; i = b.find(pat, i + 1)
    # also unaligned 4-byte halves
    low = t & 0xFFFFFFFF
    high = (t >> 32) & 0xFFFFFFFF
    if high:
        pl = struct.pack("<I", low); ph = struct.pack("<I", high)
        hits = []
        i = b.find(pl)
        while i != -1 and len(hits) < 30:
            if i + 8 <= len(b) and struct.unpack_from("<I", b, i + 4)[0] == high:
                hits.append(i)
            i = b.find(pl, i + 1)
        if hits:
            print(f"  u32pair 0x{low:08x},0x{high:08x} @ {[hex(h) for h in hits[:10]]}")
