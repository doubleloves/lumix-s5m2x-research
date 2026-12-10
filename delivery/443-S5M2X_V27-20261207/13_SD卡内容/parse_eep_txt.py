#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Parse Lumix EEPROM .TXT dumps from SD card into .bin."""
import re
from pathlib import Path

SRC = Path("E:/")
OUT = Path(r"work\eeprom_sd")
OUT.mkdir(parents=True, exist_ok=True)

FILES = ["S5M2XA.TXT", "S5M2XF.TXT", "S5M2XK.TXT", "S5M2XU.TXT", "S5M2XX.TXT"]

for name in FILES:
    p = SRC / name
    if not p.exists():
        print("missing", p)
        continue
    txt = p.read_text(encoding="utf-8", errors="replace").splitlines()
    area = size = None
    for line in txt[:6]:
        m = re.search(r"AREA\s+:\s+(.+)", line)
        if m:
            area = m.group(1).strip()
        m = re.search(r"DATA\s+SIZE\s+:\s+0x([0-9A-Fa-f]+)", line)
        if m:
            size = int(m.group(1), 16)
    data = bytearray()
    for line in txt:
        if not line.startswith("H"):
            continue
        body = line.split(None, 1)[1] if " " in line else ""
        for tok in body.split(","):
            tok = tok.strip()
            if len(tok) == 4:
                data += bytes.fromhex(tok)
    out = OUT / (p.stem + ".bin")
    data = bytearray(data)
    data[0::2], data[1::2] = data[1::2], data[0::2]
    out.write_bytes(bytes(data))
    print("%s area=%-14s size=%d parsed=%d -> %s" % (name, area, size or -1, len(data), out))
