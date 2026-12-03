#!/usr/bin/env python3
# -*- coding: utf-8 -*-
import sys
from pathlib import Path

try:
    import lz4.block
except ImportError:
    print("no lz4.block")
    sys.exit(2)

p = Path(sys.argv[1])
b = p.read_bytes()
print("file", p, len(b), b[:16].hex())
try:
    d = lz4.block.decompress(b, uncompressed_size=36160000)
    print("decompressed", len(d), d[:32].hex())
except Exception as exc:
    print("ERR", repr(exc))
