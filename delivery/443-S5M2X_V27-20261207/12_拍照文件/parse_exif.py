#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""parse_exif.py — minimal JPEG APP1 / RW2 TIFF IFD parser (read-only)."""
import struct
import sys
from pathlib import Path

TYPES = {1: 1, 2: 1, 3: 2, 4: 4, 5: 8, 6: 1, 7: 1, 8: 2, 9: 4, 10: 8, 11: 4, 12: 8}
TAG = {
    0x0100: "ImageWidth", 0x0101: "ImageLength", 0x0102: "BitsPerSample",
    0x0103: "Compression", 0x0106: "PhotometricInterpretation",
    0x010E: "ImageDescription", 0x010F: "Make", 0x0110: "Model",
    0x0111: "StripOffsets", 0x0112: "Orientation", 0x0115: "SamplesPerPixel",
    0x0116: "RowsPerStrip", 0x0117: "StripByteCounts", 0x011A: "XResolution",
    0x011B: "YResolution", 0x011C: "PlanarConfiguration", 0x0128: "ResolutionUnit",
    0x0131: "Software", 0x0132: "DateTime", 0x013B: "Artist",
    0x0201: "JPEGInterchangeFormat", 0x0202: "JPEGInterchangeFormatLength",
    0x0213: "YCbCrPositioning", 0x829A: "ExposureTime", 0x829D: "FNumber",
    0x8822: "ExposureProgram", 0x8827: "ISOSpeedRatings", 0x8830: "SensitivityType",
    0x9000: "ExifVersion", 0x9003: "DateTimeOriginal", 0x9004: "DateTimeDigitized",
    0x9201: "ShutterSpeedValue", 0x9202: "ApertureValue", 0x9204: "ExposureBiasValue",
    0x9207: "MeteringMode", 0x9209: "Flash", 0x920A: "FocalLength",
    0x927C: "MakerNote", 0x9286: "UserComment", 0xA000: "FlashpixVersion",
    0xA001: "ColorSpace", 0xA002: "PixelXDimension", 0xA003: "PixelYDimension",
    0xA405: "FocalLengthIn35mmFilm", 0xA431: "BodySerialNumber",
    0xA434: "LensModel", 0xC4A5: "PrintImageMatching",
}


def read_ifd(b, off, endian="<"):
    n = struct.unpack_from(endian + "H", b, off)[0]
    out = []
    for i in range(n):
        p = off + 2 + i * 12
        tag, typ, cnt = struct.unpack_from(endian + "HHI", b, p)
        size = TYPES.get(typ, 1) * cnt
        raw = b[p + 8:p + 8 + (4 if size <= 4 else 4)]
        if size <= 4:
            val = raw[:size]
        else:
            voff = struct.unpack_from(endian + "I", b, p + 8)[0]
            val = b[voff:voff + size]
        out.append((tag, typ, cnt, val, p))
    nxt = struct.unpack_from(endian + "I", b, off + 2 + n * 12)[0]
    return out, nxt


def fmt(tag, typ, cnt, val, endian="<"):
    name = TAG.get(tag, "0x%04X" % tag)
    try:
        if typ == 2:
            s = val.rstrip(b"\x00").decode("utf-8", "replace")
            return name, s
        if typ in (3, 4):
            fmtc = "H" if typ == 3 else "I"
            if cnt > 8:
                return name, "count=%d" % cnt
            return name, [struct.unpack_from(endian + fmtc, val, i * (2 if typ == 3 else 4))[0]
                          for i in range(cnt)]
        if typ in (5, 10):
            return name, "rational count=%d" % cnt
        return name, val[:16].hex()
    except Exception:
        return name, "?"


def jpeg(path):
    b = Path(path).read_bytes()
    print("JPEG", path, len(b))
    i = 2
    while i + 4 < len(b):
        if b[i] != 0xFF:
            i += 1; continue
        m = b[i + 1]
        if m in (0xD8, 0xD9):
            i += 2; continue
        ln = struct.unpack_from(">H", b, i + 2)[0]
        seg = b[i + 4:i + 2 + ln]
        if m == 0xE1 and seg.startswith(b"Exif\x00\x00"):
            t = seg[6:]
            endian = "<" if t[:2] == b"II" else ">"
            off = struct.unpack_from(endian + "I", t, 4)[0]
            print("APP1 Exif TIFF", t[:8].hex(), "IFD0@0x%X" % off)
            ifd, nxt = read_ifd(t, off, endian)
            for e in ifd:
                print("  ", fmt(*e[:4], endian=endian))
            if nxt:
                print("IFD1@0x%X" % nxt)
                ifd1, _ = read_ifd(t, nxt, endian)
                for e in ifd1:
                    print("  IFD1", fmt(*e[:4], endian=endian))
            return
        i += 2 + ln


def rw2(path):
    b = Path(path).read_bytes()
    print("RW2", path, len(b), "head", b[:16].hex())
    endian = "<" if b[:2] == b"II" else ">"
    off = struct.unpack_from(endian + "I", b, 4)[0]
    print("IFD0@0x%X" % off)
    ifd, nxt = read_ifd(b, off, endian)
    for e in ifd:
        print("  ", fmt(*e[:4], endian=endian))
    if nxt:
        print("next IFD 0x%X" % nxt)


if __name__ == "__main__":
    p = sys.argv[1]
    if p.lower().endswith((".jpg", ".jpeg")):
        jpeg(p)
    else:
        rw2(p)
