#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Decompress the S5M2X V2.7 compress_pr container (LZ4 block at 0x200)."""
import ctypes
import sys
from pathlib import Path

BLOCK_OFFSET = 0x200
BLOCK_SIZE = 0xE1942B
IMAGE_SIZE = 0x227C200

lib = ctypes.CDLL("liblz4.so.1")
lib.LZ4_decompress_safe.argtypes = [ctypes.c_char_p, ctypes.c_void_p,
                                    ctypes.c_int, ctypes.c_int]
lib.LZ4_decompress_safe.restype = ctypes.c_int

src = Path(sys.argv[1])
dst = Path(sys.argv[2])
raw = src.read_bytes()
block = raw[BLOCK_OFFSET:BLOCK_OFFSET + BLOCK_SIZE]
out = ctypes.create_string_buffer(IMAGE_SIZE)
n = lib.LZ4_decompress_safe(block, out, len(block), IMAGE_SIZE)
print("decompressed", n, "expected", IMAGE_SIZE)
if n != IMAGE_SIZE:
    sys.exit(1)
data = out.raw
dst.write_bytes(data)
print("head", data[:32].hex())
