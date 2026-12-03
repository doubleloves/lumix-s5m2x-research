# -*- coding: utf-8 -*-
"""P11: find MILBEAUT occurrences in the full firmware image and nearby structure."""
import sys
from pathlib import Path

path = sys.argv[1]
b = Path(path).read_bytes()
pat = b"MILBEAUT"
i = b.find(pat)
n = 0
while i != -1:
    print(f"MILBEAUT @ file 0x{i:x}")
    # dump 64 bytes before and 64 after
    s = max(0, i - 32)
    chunk = b[s:i + 96]
    print("   ", chunk.hex(" "))
    n += 1
    if n > 40:
        break
    i = b.find(pat, i + 1)
print("total shown", n)
