#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Try LZ4 decompression at several offsets/sizes for the V2.7 container."""
import ctypes
import sys
from pathlib import Path

lib = ctypes.CDLL("liblz4.so.1")
lib.LZ4_decompress_safe.argtypes = [ctypes.c_char_p, ctypes.c_void_p,
                                    ctypes.c_int, ctypes.c_int]
lib.LZ4_decompress_safe.restype = ctypes.c_int

raw = Path(sys.argv[1]).read_bytes()
IMAGE = 0x227C200
print("file", len(raw))
for off in (0x0, 0x200, 0x400, 0x800, 0xA00, 0x1000):
    for size in (0xE1942B, len(raw) - off, 0xE176AD):
        if off + size > len(raw):
            continue
        out = ctypes.create_string_buffer(IMAGE)
        n = lib.LZ4_decompress_safe(raw[off:off + size], out, size, IMAGE)
        print("off=0x%X size=0x%X -> %d" % (off, size, n))
        if n == IMAGE:
            Path(sys.argv[2]).write_bytes(out.raw)
            print("WROTE", sys.argv[2])
            sys.exit(0)
sys.exit(1)
