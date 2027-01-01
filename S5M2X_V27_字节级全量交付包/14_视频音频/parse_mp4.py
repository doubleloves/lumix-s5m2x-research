#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""parse_mp4.py — minimal MP4/MOV box parser for camera video/audio evidence."""
import json
import struct
import sys
from pathlib import Path

CONTAINERS = {b"moov", b"trak", b"mdia", b"minf", b"stbl", b"dinf", b"edts", b"udta", b"meta", b"ilst"}


def u32(b, o):
    return struct.unpack_from(">I", b, o)[0]


def u64(b, o):
    return struct.unpack_from(">Q", b, o)[0]


def boxes(b, start=0, end=None):
    end = len(b) if end is None else end
    o = start
    out = []
    while o + 8 <= end:
        sz = u32(b, o)
        typ = b[o + 4:o + 8]
        hdr = 8
        if sz == 1:
            sz = u64(b, o + 8); hdr = 16
        elif sz == 0:
            sz = end - o
        if sz < hdr or o + sz > end:
            break
        out.append((typ, o, sz, hdr))
        o += sz
    return out


def find(b, start, end, typ):
    for t, o, sz, hdr in boxes(b, start, end):
        if t == typ:
            return o, sz, hdr
    return None


def parse_mvhd(b, o, sz, hdr):
    v = b[o + hdr]
    if v == 1:
        ts = u32(b, o + hdr + 20); dur = u64(b, o + hdr + 24)
    else:
        ts = u32(b, o + hdr + 12); dur = u32(b, o + hdr + 16)
    return {"timescale": ts, "duration": dur, "seconds": round(dur / ts, 3) if ts else None}


def parse_tkhd(b, o, sz, hdr):
    v = b[o + hdr]
    if v == 1:
        track_id = u32(b, o + hdr + 20); w = u32(b, o + sz - 8); h = u32(b, o + sz - 4)
    else:
        track_id = u32(b, o + hdr + 12); w = u32(b, o + sz - 8); h = u32(b, o + sz - 4)
    return {"track_id": track_id, "width": round(w / 65536, 3), "height": round(h / 65536, 3)}


def parse_mdhd(b, o, sz, hdr):
    v = b[o + hdr]
    if v == 1:
        ts = u32(b, o + hdr + 20); dur = u64(b, o + hdr + 24); lang = struct.unpack_from(">H", b, o + hdr + 32)[0]
    else:
        ts = u32(b, o + hdr + 12); dur = u32(b, o + hdr + 16); lang = struct.unpack_from(">H", b, o + hdr + 20)[0]
    chars = [((lang >> 10) & 0x1F) + 0x60, ((lang >> 5) & 0x1F) + 0x60, (lang & 0x1F) + 0x60]
    return {"timescale": ts, "duration": dur, "seconds": round(dur / ts, 3) if ts else None,
            "language": "".join(chr(c) for c in chars)}


def parse_hdlr(b, o, sz, hdr):
    ht = b[o + hdr + 8:o + hdr + 12].decode("latin1", "replace")
    name = b[o + hdr + 24:o + sz].split(b"\x00")[0].decode("utf-8", "replace")
    return {"handler": ht, "name": name}


def parse_stts(b, o, sz, hdr):
    n = u32(b, o + hdr + 4)
    entries = []
    total = 0
    for i in range(n):
        p = o + hdr + 8 + i * 8
        cnt, delta = struct.unpack_from(">II", b, p)
        entries.append([cnt, delta]); total += cnt
    return {"entries": entries, "sample_count": total}


def parse_stsz(b, o, sz, hdr):
    sample_size = u32(b, o + hdr + 4)
    count = u32(b, o + hdr + 8)
    sizes = []
    if sample_size == 0:
        sizes = [u32(b, o + hdr + 12 + 4 * i) for i in range(count)]
    return {"sample_size": sample_size, "count": count,
            "total_bytes": sample_size * count if sample_size else sum(sizes),
            "min": min(sizes) if sizes else sample_size,
            "max": max(sizes) if sizes else sample_size}


def parse_stco(b, o, sz, hdr, co64=False):
    n = u32(b, o + hdr + 4)
    width = 8 if co64 else 4
    vals = [u64(b, o + hdr + 8 + width * i) if co64 else u32(b, o + hdr + 8 + width * i) for i in range(n)]
    return {"chunks": n, "first": vals[:3], "last": vals[-1:]}


def parse_stss(b, o, sz, hdr):
    n = u32(b, o + hdr + 4)
    return {"sync_samples": n}


def parse_avcc(b, o, sz, hdr):
    d = b[o + hdr:o + sz]
    if len(d) < 7:
        return {}
    return {"configurationVersion": d[0], "profile": d[1], "compat": d[2], "level": d[3],
            "lengthSize": (d[4] & 3) + 1, "numSPS": d[5] & 0x1F}


def parse_hvcc(b, o, sz, hdr):
    d = b[o + hdr:o + sz]
    if len(d) < 23:
        return {}
    return {"configurationVersion": d[0], "profile_space": d[1] >> 6,
            "profile_idc": d[1] & 0x1F, "level_idc": d[12],
            "chroma_format": d[16] & 3,
            "bit_depth_luma": (d[17] & 7) + 8,
            "bit_depth_chroma": (d[18] & 7) + 8,
            "num_arrays": d[22]}


def parse_esds(b, o, sz, hdr):
    d = b[o + hdr:o + sz]
    out = {}

    def desc(i, end):
        while i + 2 <= end:
            tag = d[i]; i += 1
            ln = 0
            for _ in range(4):
                c = d[i]; i += 1
                ln = (ln << 7) | (c & 0x7F)
                if not c & 0x80:
                    break
            dend = min(i + ln, end)
            if tag == 0x03:
                out["es_id"] = struct.unpack_from(">H", d, i)[0]
                i += 3
                desc(i, dend)
            elif tag == 0x04:
                out["objectTypeIndication"] = d[i]
                out["streamType"] = d[i + 1] >> 2
                out["bufferSize"] = int.from_bytes(d[i + 2:i + 5], "big")
                out["maxBitrate"] = u32(d, i + 5)
                out["avgBitrate"] = u32(d, i + 9)
                i += 13
                desc(i, dend)
            elif tag == 0x05:
                asc = d[i:dend]
                out["AudioSpecificConfig"] = asc.hex()
                if len(asc) >= 2:
                    bits = int.from_bytes(asc, "big")
                    total = len(asc) * 8
                    out["AOT"] = (bits >> (total - 5)) & 0x1F
                    out["freq_index"] = (bits >> (total - 9)) & 0xF
                    out["channels"] = (bits >> (total - 13)) & 0xF
            i = dend

    desc(4, len(d))
    return out


def parse_sample_entry(b, o, sz, hdr):
    fmt = b[o + 4:o + 8].decode("latin1", "replace")
    d = {"format": fmt, "size": sz}
    if fmt in ("avc1", "avc3", "hvc1", "hev1", "mp4v"):
        d["width"] = struct.unpack_from(">H", b, o + 32)[0]
        d["height"] = struct.unpack_from(">H", b, o + 34)[0]
        d["depth"] = struct.unpack_from(">H", b, o + 82)[0]
        for t, oo, ssz, hh in boxes(b, o + 8 + 78, o + sz):
            if t == b"avcC":
                d["avcC"] = parse_avcc(b, oo, ssz, hh)
            elif t in (b"hvcC",):
                d["hvcC"] = parse_hvcc(b, oo, ssz, hh)
            elif t == b"colr":
                d["colr"] = b[oo + hh:oo + ssz].hex()
    elif fmt == "lpcm":
        payload = o + 8
        ver = struct.unpack_from(">H", b, payload + 8)[0]
        if ver == 2:
            d["sample_rate"] = struct.unpack_from(">d", b, payload + 32)[0]
            d["channels"] = u32(b, payload + 40)
            d["bits_per_channel"] = u32(b, payload + 48)
            d["bytes_per_packet"] = u32(b, payload + 56)
            d["frames_per_packet"] = u32(b, payload + 60)
        else:
            d["channels"] = struct.unpack_from(">H", b, payload + 16)[0]
            d["sample_size"] = struct.unpack_from(">H", b, payload + 18)[0]
            d["sample_rate"] = u32(b, payload + 24) >> 16
        d["version"] = ver
    elif fmt == "mp4a":
        d["channels"] = struct.unpack_from(">H", b, o + 24)[0]
        d["sample_size"] = struct.unpack_from(">H", b, o + 26)[0]
        d["sample_rate"] = u32(b, o + 32) >> 16
        for t, oo, ssz, hh in boxes(b, o + 8 + 28, o + sz):
            if t == b"esds":
                d["esds"] = parse_esds(b, oo, ssz, hh)
    return d


def parse_stsd(b, o, sz, hdr):
    n = u32(b, o + hdr + 4)
    p = o + hdr + 8
    out = []
    for _ in range(n):
        esz = u32(b, p)
        out.append(parse_sample_entry(b, p, esz, 8))
        p += esz
    return out


def parse_trak(b, o, sz, hdr):
    d = {"tkhd": None, "mdhd": None, "hdlr": None, "stsd": [], "stts": None,
         "stsz": None, "stco": None, "stss": None}
    for t, oo, ssz, hh in boxes(b, o + hdr, o + sz):
        if t == b"tkhd":
            d["tkhd"] = parse_tkhd(b, oo, ssz, hh)
        elif t == b"mdia":
            for t2, o2, s2, h2 in boxes(b, oo + hh, oo + ssz):
                if t2 == b"mdhd":
                    d["mdhd"] = parse_mdhd(b, o2, s2, h2)
                elif t2 == b"hdlr":
                    d["hdlr"] = parse_hdlr(b, o2, s2, h2)
                elif t2 == b"minf":
                    for t3, o3, s3, h3 in boxes(b, o2 + h2, o2 + s2):
                        if t3 == b"stbl":
                            for t4, o4, s4, h4 in boxes(b, o3 + h3, o3 + s3):
                                if t4 == b"stsd":
                                    d["stsd"] = parse_stsd(b, o4, s4, h4)
                                elif t4 == b"stts":
                                    d["stts"] = parse_stts(b, o4, s4, h4)
                                elif t4 == b"stsz":
                                    d["stsz"] = parse_stsz(b, o4, s4, h4)
                                elif t4 == b"stco":
                                    d["stco"] = parse_stco(b, o4, s4, h4)
                                elif t4 == b"co64":
                                    d["stco"] = parse_stco(b, o4, s4, h4, co64=True)
                                elif t4 == b"stss":
                                    d["stss"] = parse_stss(b, o4, s4, h4)
    return d


def main():
    p = Path(sys.argv[1])
    b = p.read_bytes()
    out = {"file": p.name, "size": len(b), "ftyp": None, "mvhd": None, "tracks": []}
    for t, o, sz, hdr in boxes(b):
        if t == b"ftyp":
            out["ftyp"] = {"major": b[o + hdr:o + hdr + 4].decode("latin1"),
                           "minor": u32(b, o + hdr + 4),
                           "compatible": [b[o + hdr + 8 + 4 * i:o + hdr + 12 + 4 * i].decode("latin1")
                                          for i in range((sz - hdr - 8) // 4)]}
        elif t == b"moov":
            for t2, o2, s2, h2 in boxes(b, o + hdr, o + sz):
                if t2 == b"mvhd":
                    out["mvhd"] = parse_mvhd(b, o2, s2, h2)
                elif t2 == b"trak":
                    out["tracks"].append(parse_trak(b, o2, s2, h2))
    print(json.dumps(out, ensure_ascii=False, indent=1))
    p.with_suffix(".json").write_text(json.dumps(out, ensure_ascii=False, indent=1), encoding="utf-8")


if __name__ == "__main__":
    main()
