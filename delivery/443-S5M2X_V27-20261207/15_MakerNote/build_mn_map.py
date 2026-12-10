#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Build MakerNote-197 / CameraIFD-89 mapping tables (read-only)."""
import csv
import json
import re
import struct
from pathlib import Path

JPG = Path(r"work\photos\P1074903.JPG")
OUT = Path(r"work\photos")
EXIF_ROWS = Path(r"analysis\443-data\09n-exif\rows.csv")

TYPE_SIZE = {1: 1, 2: 1, 3: 2, 4: 4, 5: 8, 6: 1, 7: 1, 8: 2, 9: 4, 10: 8, 11: 4, 12: 8}


def get_makernote(b):
    i = 2
    while i + 4 < len(b):
        if b[i] != 0xFF:
            i += 1
            continue
        m = b[i + 1]
        ln = struct.unpack_from(">H", b, i + 2)[0]
        seg = b[i + 4:i + 2 + ln]
        if m == 0xE1 and seg.startswith(b"Exif\x00\x00"):
            t = seg[6:]
            e = "<" if t[:2] == b"II" else ">"
            off = struct.unpack_from(e + "I", t, 4)[0]
            n = struct.unpack_from(e + "H", t, off)[0]
            ex = None
            for k in range(n):
                p = off + 2 + k * 12
                tag, typ, cnt = struct.unpack_from(e + "HHI", t, p)
                if tag == 0x8769:
                    ex = struct.unpack_from(e + "I", t, p + 8)[0]
            if ex:
                n2 = struct.unpack_from(e + "H", t, ex)[0]
                for k in range(n2):
                    p = ex + 2 + k * 12
                    tag, typ, cnt = struct.unpack_from(e + "HHI", t, p)
                    if tag == 0x927C:
                        voff = struct.unpack_from(e + "I", t, p + 8)[0]
                        return t, voff, cnt
        i += 2 + ln
    return None, None, None


def parse_mn(mn):
    assert mn[:12].startswith(b"Panasonic"), mn[:12]
    o = 12
    n = struct.unpack_from("<H", mn, o)[0]
    rows = []
    for k in range(n):
        p = o + 2 + k * 12
        tag, typ, cnt = struct.unpack_from("<HHI", mn, p)
        size = TYPE_SIZE.get(typ, 1) * cnt
        val_off = p + 8 if size <= 4 else struct.unpack_from("<I", mn, p + 8)[0]
        raw = mn[val_off:val_off + min(size, 32)]
        ascii_v = ""
        if typ == 2 and size <= 256:
            ascii_v = raw.rstrip(b"\x00").decode("utf-8", "replace")
        rows.append({"index": k + 1, "tag": "0x%04X" % tag, "type": typ,
                     "count": cnt, "size": size, "value_offset": "0x%X" % val_off,
                     "hex_prefix": raw.hex(), "ascii": ascii_v})
    return n, rows


def build_cameraifd():
    rows = list(csv.DictReader(open(EXIF_ROWS, encoding="utf-8-sig")))
    out = []
    for r in rows:
        rid = r["rid"]
        m = re.match(r"EXIF2-(\d+)$", rid)
        if not m or not (7 <= int(m.group(1)) <= 95):
            continue
        mean = r["meaning"]
        t = re.search(r"tag (0x[0-9A-Fa-f]+)", mean)
        ty = re.search(r"type (0x[0-9A-Fa-f]+)（每元素 (\d+) B）", mean)
        cnt = re.search(r"count (\d+)", mean)
        name = re.search(r"表名 ([^，]+)，", mean)
        src = re.search(r"值来源 ([^；]+)", mean)
        out.append({
            "index": len(out) + 1, "tag": t.group(1) if t else "",
            "type": ty.group(1) if ty else "", "elem_size": ty.group(2) if ty else "",
            "count": cnt.group(1) if cnt else "", "exiftool_name": name.group(1) if name else "",
            "value_source": src.group(1) if src else "",
            "source_rid": rid, "mapping": "外部映射" if name else "未映射",
        })
    return out


def main():
    b = JPG.read_bytes()
    t, off, cnt = get_makernote(b)
    mn = t[off:off + cnt]
    n, rows = parse_mn(mn)
    with open(OUT / "makernote_197.csv", "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
        w.writeheader()
        w.writerows(rows)
    cifd = build_cameraifd()
    with open(OUT / "cameraifd_89.csv", "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(cifd[0].keys()))
        w.writeheader()
        w.writerows(cifd)
    types = {}
    for r in rows:
        types[r["type"]] = types.get(r["type"], 0) + 1
    named = [x for x in cifd if x["exiftool_name"]]
    summary = {
        "makernote_bytes": cnt, "makernote_entries": n,
        "type_hist": types,
        "cameraifd_fields": len(cifd), "cameraifd_named": len(named),
        "tag_id_overlap": sorted(set(int(r["tag"], 16) for r in rows) &
                                 set(int(x["tag"], 16) for x in cifd)),
        "makernote_top_arrays": sorted(rows, key=lambda r: -r["size"])[:8],
        "cameraifd_named_list": named,
    }
    json.dump(summary, open(OUT / "mn_summary.json", "w", encoding="utf-8"),
              ensure_ascii=False, indent=1)
    print(json.dumps({k: v for k, v in summary.items() if k not in ("makernote_top_arrays", "cameraifd_named_list")},
                     ensure_ascii=False, indent=1))
    print("named", len(named), "of", len(cifd))


if __name__ == "__main__":
    main()
