#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""upd.py -- Panasonic LUMIX UPD firmware-container tool.

Supports S5 / S5M2 / S5M2X / S9 / S1 / S1R / S1H / BS1H / S1M2 / S1RM2 style packages
(the container layout is the same across the MC801/MC8xxx families).

Commands
    info    <fw.bin>                      header summary + sanity checks
    list    <fw.bin>                      one line per directory record
    layout  <fw.bin>                      flash map sorted by `logical` address
    verify  <fw.bin>                      container CRC + per-component status
    extract <fw.bin> -o comps/            write each stored component to disk
    pack    <fw.bin> -s comps/ -o out.bin [--rehash]

The tool is read-only with respect to hardware: it only reads and writes files.

Container layout (verified across 13 official images)
    0x0000  outer header (0x200 bytes)
    0x0200  "panasonic" marker, 64-byte ECDSA signature, inner header copy
    0x02E0  u32 first_file_offset / u32 payload_size / u32 entry_count
    0x02EC  directory: entry_count x 92-byte records
    0x0200 + file_offset  = component data

Cipher note: components with flags == 3 are wrapped in a 5-round AES-128-CBC variant.
This tool does NOT decrypt them (the MC8xxx key is not public); see tools/README.
"""
import argparse
import hashlib
import os
import struct
import sys
import zlib

HDR_LEN = 0x200        # start of the signed/CRC-covered region
TOC_START = 0x2EC
TOC_REC = 92
COUNT_OFF = 0x2E8
FIRST_OFF_OFF = 0x2E0
PAYLOAD_LEN_OFF = 0x3C
CRC_OFF = 0x40
VERSION_OFFS = (0x1C, 0x1E, 0x2BC, 0x2BE)

FLAG_NAMES = {0: "unknown", 1: "raw", 2: "plain", 3: "encrypted"}


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def crc_field(data):
    return u32(data, CRC_OFF)


def crc_calc(data):
    return zlib.crc32(data[HDR_LEN:]) & 0xFFFFFFFF


class UPD:
    def __init__(self, data, path="<mem>"):
        self.d = data
        self.path = path
        if data[:4] != b"UPD\x00":
            raise ValueError("%s: not a UPD container (magic=%r)" % (path, data[:4]))
        self.model = data[0x0C:0x14].split(b"\x00")[0].decode("latin1")
        self.versions = tuple(u16(data, o) for o in VERSION_OFFS)
        self.toc_count = u32(data, COUNT_OFF) if len(data) > COUNT_OFF + 4 else 0
        self.first_off = u32(data, FIRST_OFF_OFF) if len(data) > FIRST_OFF_OFF + 4 else 0
        self.payload_len = u32(data, PAYLOAD_LEN_OFF)
        self.entries = self._parse_toc()

    def _parse_toc(self):
        out = []
        # The count at 0x2E8 is authoritative, but tolerate a broken count by
        # stopping at the first record whose name is not printable ASCII.
        limit = self.toc_count if 0 < self.toc_count < 4096 else 4096
        for i in range(limit):
            r = TOC_START + i * TOC_REC
            if r + TOC_REC > len(self.d):
                break
            raw = self.d[r:r + 12]
            name = raw.split(b"\x00")[0]
            if not name or any(c < 0x20 or c > 0x7E for c in name):
                break
            out.append(dict(
                index=i,
                name=name.decode("latin1"),
                file_offset=u32(self.d, r + 0x0C),
                size=u32(self.d, r + 0x10),
                logical=u32(self.d, r + 0x14),
                flags=u32(self.d, r + 0x18),
                sha=self.d[r + 0x1C:r + 0x3C],
                iv=self.d[r + 0x3C:r + 0x4C],
                rec=r,
            ))
        return out

    def component(self, e):
        start = HDR_LEN + e["file_offset"]
        return self.d[start:start + e["size"]]

    def status(self, e):
        """Classify a stored component. Encryption can only be *proven* by decrypting;
        here we prove *plaintext* via SHA-256, and label the rest 'encrypted' when flags==3."""
        blob = self.component(e)
        if e["size"] == 0:
            return "empty"
        if len(blob) < e["size"]:
            return "truncated"
        if hashlib.sha256(blob).digest() == e["sha"]:
            return "plain-ok"
        if blob == b"\x00" * len(blob):
            return "zero"
        return "encrypted" if e["flags"] == 3 else "sha-mismatch"

    def checks(self):
        res = []
        res.append(("magic UPD\\0", self.d[:4] == b"UPD\x00", repr(self.d[:4])))
        res.append(("payload length", self.payload_len == len(self.d) - HDR_LEN,
                    "field 0x%X vs actual 0x%X" % (self.payload_len, len(self.d) - HDR_LEN)))
        total = sum(e["size"] for e in self.entries)
        field_sum = u32(self.d, 0x2E4)
        res.append(("size sum", total == field_sum,
                    "sum 0x%X vs field 0x%X" % (total, field_sum)))
        res.append(("payload covers data", total + self.first_off == self.payload_len,
                    "sum 0x%X + first 0x%X vs payload 0x%X"
                    % (total, self.first_off, self.payload_len)))
        res.append(("crc32", crc_field(self.d) == crc_calc(self.d),
                    "field 0x%08X vs calc 0x%08X" % (crc_field(self.d), crc_calc(self.d))))
        res.append(("version words equal", len(set(self.versions)) == 1,
                    " ".join("0x%04X" % v for v in self.versions)))
        return res


def load(path):
    with open(path, "rb") as f:
        return UPD(f.read(), path)


# ---------------------------------------------------------------- commands

def cmd_info(a):
    u = load(a.fw)
    print("file            : %s" % u.path)
    print("size            : %d bytes (0x%X)" % (len(u.d), len(u.d)))
    print("platform code   : %s" % u.model)
    print("version words   : %s" % " ".join("0x%04X" % v for v in u.versions))
    print("directory       : %d records" % len(u.entries))
    print("first data off  : 0x%X (file 0x%X)" % (u.first_off, HDR_LEN + u.first_off))
    print("payload length  : 0x%X" % u.payload_len)
    print()
    ok = True
    for name, good, detail in u.checks():
        ok &= good
        print("  [%s] %-18s %s" % ("ok" if good else "!!", name, detail))
    print()
    stats = {}
    for e in u.entries:
        s = u.status(e)
        stats[s] = stats.get(s, 0) + 1
    print("components      : " + "  ".join("%s=%d" % kv for kv in sorted(stats.items())))
    return 0 if ok else 1


def cmd_list(a):
    u = load(a.fw)
    print("%-3s %-14s %10s %10s %10s %5s %-11s %s"
          % ("#", "name", "file_off", "logical", "size", "flag", "status", "iv"))
    for e in u.entries:
        print("%-3d %-14s 0x%08X 0x%08X 0x%08X %5d %-11s %s"
              % (e["index"], e["name"], e["file_offset"], e["logical"], e["size"],
                 e["flags"], u.status(e),
                 "-" if e["iv"] == b"\x00" * 16 else e["iv"].hex()))
    return 0


def cmd_layout(a):
    u = load(a.fw)
    rows = sorted(u.entries, key=lambda e: e["logical"])
    print("flash map (sorted by target address)\n")
    print("%10s  %10s  %-14s %-8s %s" % ("logical", "size", "name", "flags", "end"))
    prev_end = None
    for e in rows:
        if e["size"] == 0:
            continue
        end = e["logical"] + e["size"]
        gap = ""
        if prev_end is not None and e["logical"] > prev_end:
            gap = "  (+0x%X gap)" % (e["logical"] - prev_end)
        print("0x%08X  0x%08X  %-14s %-8s 0x%08X%s"
              % (e["logical"], e["size"], e["name"], FLAG_NAMES.get(e["flags"], e["flags"]), end, gap))
        prev_end = end if prev_end is None else max(prev_end, end)
    print("\nend of package-defined flash: 0x%08X (%d MiB)"
          % (prev_end or 0, (prev_end or 0) // (1024 * 1024)))
    return 0


def cmd_verify(a):
    u = load(a.fw)
    ok = True
    for name, good, detail in u.checks():
        ok &= good
        print("[%s] %-18s %s" % ("ok" if good else "!!", name, detail))
    counts = {}
    bad = []
    for e in u.entries:
        s = u.status(e)
        counts[s] = counts.get(s, 0) + 1
        if s not in ("plain-ok", "encrypted", "empty", "zero"):
            bad.append((e, s))
    print("components: " + "  ".join("%s=%d" % kv for kv in sorted(counts.items())))
    for e, s in bad:
        print("  !! %-14s %s flags=%d" % (e["name"], s, e["flags"]))
    ok = ok and not bad
    print("result: %s" % ("PASS" if ok else "FAIL"))
    return 0 if ok else 1


def cmd_extract(a):
    u = load(a.fw)
    os.makedirs(a.out, exist_ok=True)
    manifest = ["file\tname\tfile_off\tsize\tflags\tsha256\tstatus"]
    for e in u.entries:
        blob = u.component(e)
        fn = "%02d_%s.bin" % (e["index"], e["name"])
        with open(os.path.join(a.out, fn), "wb") as f:
            f.write(blob)
        manifest.append("%s\t%s\t0x%X\t%d\t%d\t%s\t%s"
                        % (fn, e["name"], e["file_offset"], e["size"], e["flags"],
                           hashlib.sha256(blob).hexdigest(), u.status(e)))
    with open(os.path.join(a.out, "manifest.tsv"), "w", encoding="utf-8") as f:
        f.write("\n".join(manifest) + "\n")
    print("extracted %d components to %s" % (len(u.entries), a.out))
    print("note: encrypted components are stored *as stored* (still ciphertext)")
    return 0


def cmd_pack(a):
    u = load(a.fw)
    out = bytearray(u.d)
    changed = []
    for e in u.entries:
        if e["size"] == 0:
            continue
        fn = os.path.join(a.src, "%02d_%s.bin" % (e["index"], e["name"]))
        if not os.path.exists(fn):
            continue
        with open(fn, "rb") as f:
            blob = f.read()
        if blob == u.component(e):
            continue
        if len(blob) != e["size"]:
            print("!! %s: size changed (%d vs %d); this tool does not resize records"
                  % (e["name"], len(blob), e["size"]))
            return 2
        start = HDR_LEN + e["file_offset"]
        out[start:start + e["size"]] = blob
        changed.append((e, blob))

    if a.rehash and changed:
        for e, blob in changed:
            out[e["rec"] + 0x1C:e["rec"] + 0x3C] = hashlib.sha256(blob).digest()
        struct.pack_into("<I", out, CRC_OFF, zlib.crc32(bytes(out[HDR_LEN:])) & 0xFFFFFFFF)

    if a.version is not None:
        for off in VERSION_OFFS:
            struct.pack_into("<H", out, off, a.version)
        struct.pack_into("<I", out, CRC_OFF, zlib.crc32(bytes(out[HDR_LEN:])) & 0xFFFFFFFF)

    with open(a.out, "wb") as f:
        f.write(bytes(out))

    print("wrote %s (changed components: %d)" % (a.out, len(changed)))
    print("byte-identical to input: %s" % (bytes(out) == u.d))
    if changed and not a.rehash:
        print("warning: directory SHA-256 and CRC32 were NOT recomputed (--rehash missing)")
    if changed or a.version is not None:
        print("warning: the ECDSA signature is now invalid; the camera only accepts this")
        print("         package when the eep_fix policy word (offset +0x1801A) is 1.")
    return 0


def main():
    ap = argparse.ArgumentParser(description="LUMIX UPD container tool (read-only)")
    sub = ap.add_subparsers(dest="cmd")

    p = sub.add_parser("info"); p.add_argument("fw"); p.set_defaults(f=cmd_info)
    p = sub.add_parser("list"); p.add_argument("fw"); p.set_defaults(f=cmd_list)
    p = sub.add_parser("layout"); p.add_argument("fw"); p.set_defaults(f=cmd_layout)
    p = sub.add_parser("verify"); p.add_argument("fw"); p.set_defaults(f=cmd_verify)
    p = sub.add_parser("extract"); p.add_argument("fw"); p.add_argument("-o", "--out", required=True)
    p.set_defaults(f=cmd_extract)
    p = sub.add_parser("pack")
    p.add_argument("fw")
    p.add_argument("-s", "--src", required=True)
    p.add_argument("-o", "--out", required=True)
    p.add_argument("--rehash", action="store_true", help="recompute record SHA-256 and container CRC32")
    p.add_argument("--version", type=lambda s: int(s, 0), default=None,
                   help="overwrite all four version words, e.g. --version 0x0276")
    p.set_defaults(f=cmd_pack)

    a = ap.parse_args()
    if not getattr(a, "f", None):
        ap.print_help()
        return 2
    return a.f(a)


if __name__ == "__main__":
    sys.exit(main())
