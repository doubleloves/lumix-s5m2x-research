#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""bin2uf2.py -- convert a raw RP2040 binary into a UF2 file.

Useful when you have a .bin (e.g. from a vendor toolchain) and no elf2uf2, or
when you want to script flashing without the SDK.

UF2 block format (512 bytes):
    0x000  u32 magicStart0 = 0x0A324655  ("UF2\\n")
    0x004  u32 magicStart1 = 0x9E5D5157
    0x008  u32 flags        = 0x00002000  (familyID present)
    0x00C  u32 targetAddr
    0x010  u32 payloadSize  = 256
    0x014  u32 blockNo
    0x018  u32 numBlocks
    0x01C  u32 familyID
    0x020  476 bytes: 256 payload + 220 zero
    0x1FC  u32 magicEnd     = 0x0AB16F30

Usage
    python bin2uf2.py firmware.bin firmware.uf2 [--base 0x10000000]
"""
import argparse
import struct
import sys

MAGIC0 = 0x0A324655
MAGIC1 = 0x9E5D5157
MAGICE = 0x0AB16F30
FLAG_FAMILY = 0x00002000
FAMILY_RP2040 = 0xE48BFF56
PAYLOAD = 256


def make_uf2(data, base=0x10000000, family=FAMILY_RP2040):
    n = (len(data) + PAYLOAD - 1) // PAYLOAD
    out = bytearray()
    for i in range(n):
        chunk = data[i * PAYLOAD:(i + 1) * PAYLOAD]
        if len(chunk) < PAYLOAD:
            chunk += b"\x00" * (PAYLOAD - len(chunk))
        blk = bytearray(512)
        struct.pack_into("<IIIIIIII", blk, 0,
                         MAGIC0, MAGIC1, FLAG_FAMILY,
                         base + i * PAYLOAD, PAYLOAD, i, n, family)
        blk[32:32 + PAYLOAD] = chunk
        struct.pack_into("<I", blk, 508, MAGICE)
        out += blk
    return bytes(out), n


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("dst")
    ap.add_argument("--base", type=lambda s: int(s, 0), default=0x10000000)
    a = ap.parse_args()
    with open(a.src, "rb") as f:
        data = f.read()
    uf2, n = make_uf2(data, a.base)
    with open(a.dst, "wb") as f:
        f.write(uf2)
    print("  %s (%d B) -> %s (%d B, %d blocks)" % (a.src, len(data), a.dst, len(uf2), n))


if __name__ == "__main__":
    sys.exit(main())
