#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""E6: V2.6 → V2.7 Linux 侧差分（rootfs0 脚本 + 关键二进制/模块），支撑 rows LD-0042/0043。

只读 work/alldiff/rootfs/v26_r0_x 与 v27_r0_x（解包内容）。
输出：out_e6_version_diff.csv / out_e6_summary.json
"""
import csv
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
AD = ROOT / "work" / "alldiff" / "rootfs"
OUT = Path(__file__).resolve().parent
V26, V27 = AD / "v26_r0_x", AD / "v27_r0_x"


def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()


def main():
    rows = []
    if not (V26.is_dir() and V27.is_dir()):
        raise SystemExit("missing v26/v27 trees")
    # 1) init.d 全部
    names = sorted(set(p.name for p in (V26 / "etc/init.d").iterdir())
                   | set(p.name for p in (V27 / "etc/init.d").iterdir()))
    for n in names:
        a, b = V26 / "etc/init.d" / n, V27 / "etc/init.d" / n
        if a.is_file() and b.is_file():
            st = "SAME" if sha(a) == sha(b) else "CHANGED"
        elif b.is_file():
            st = "ONLY_V27"
        else:
            st = "ONLY_V26"
        rows.append({"group": "init.d", "path": "/etc/init.d/" + n, "status": st,
                     "size_v27": str(b.stat().st_size) if b.is_file() else ""})
    # 2) 关键二进制/模块
    keys = ["usr/pvc/bin/nwa", "usr/pvc/bin/dfs", "sbin/finit", "sbin/init.sysvinit",
            "lib/modules/4.19.124/extra/iefwcpuiccdrv.ko",
            "lib/modules/4.19.124/extra/iefwcpuicsmdrv.ko",
            "lib/modules/4.19.124/extra/sdd.ko",
            "lib/modules/4.19.124/extra/pvc_eepromdrv.ko"]
    for rel in keys:
        a, b = V26 / rel, V27 / rel
        if a.is_file() and b.is_file():
            st = "SAME" if sha(a) == sha(b) else "CHANGED"
        elif b.is_file():
            st = "ONLY_V27"
        else:
            st = "ONLY_V26"
        rows.append({"group": "binary", "path": "/" + rel, "status": st,
                     "size_v27": str(b.stat().st_size) if b.is_file() else ""})
    with open(OUT / "out_e6_version_diff.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["group", "path", "status", "size_v27"])
        w.writeheader()
        w.writerows(rows)
    summ = {}
    for g in ("init.d", "binary"):
        sub = [r for r in rows if r["group"] == g]
        summ[g] = {"count": len(sub),
                   "same": sum(1 for r in sub if r["status"] == "SAME"),
                   "changed": sum(1 for r in sub if r["status"] == "CHANGED"),
                   "changed_list": [r["path"] for r in sub if r["status"] == "CHANGED"]}
    (OUT / "out_e6_summary.json").write_text(json.dumps(summ, ensure_ascii=False, indent=1))
    print(json.dumps(summ, ensure_ascii=False, indent=1))


if __name__ == "__main__":
    main()
