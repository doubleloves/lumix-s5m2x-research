#!/usr/bin/env python3
"""只读：在 analysis/comps 全部组件里统计菜单相关标记串的命中数（ASCII + UTF-16LE）。"""
import os, re, sys

COMPS = r"analysis\comps"
PATS = [b"menuxml", b"menu_item_id_", b"allmenu", b"record_menu", b"<item ",
        b"enable=\"", b"title_id", b"XML_Parse", b"mxml", b"expat", b"pugixml",
        b"tinyxml", b"libxml", b"menu_save", b"menuinfo", b"menu_item"]

rows = []
for name in sorted(os.listdir(COMPS)):
    if not name.endswith(".bin"):
        continue
    p = os.path.join(COMPS, name)
    data = open(p, "rb").read()
    if not data:
        continue
    u = data.decode("utf-16-le", "ignore").encode("ascii", "ignore")
    hits = {}
    for pat in PATS:
        c1 = data.count(pat)
        c2 = u.count(pat)
        if c1 or c2:
            hits[pat.decode()] = (c1, c2)
    if hits:
        rows.append((name, len(data), hits))

for name, ln, hits in rows:
    print(f"{name}  {ln:,}")
    for k, (a, b) in hits.items():
        print(f"    {k:<16} ascii={a:<6} utf16={b}")
