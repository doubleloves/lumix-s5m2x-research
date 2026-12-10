# -*- coding: utf-8 -*-
"""Copy selected focus-work artifacts into af-research/work (local-only set).

Excludes:
  - firmware/vendor binaries and multi-hundred-MB unpack products;
  - credential-bearing upload/ssh helpers (never publish those);
  - external PDF text (third-party report).
"""
import csv
import hashlib
import shutil
from pathlib import Path

SRC = Path(r"work")
ROOT = Path(r"af-research")
WORK = ROOT / "work"
EV = ROOT / "evidence"
TOOLS = ROOT / "tools"

EXCLUDE_NAMES = {
    "remote.py", "rsh.py", "upload.py", "rs.py", "up.py",
    "get209.py", "host122.py", "put209.py", "patch_trace.py",
    "pdf1_text.txt", "pdf2_text.txt",
}
EXCLUDE_SUFFIX = {".bin", ".raw", ".plf", ".zip", ".image", ".ppm", ".rgb", ".pyc"}
EXCLUDE_DIRS = {"__pycache__", "fw", "s1r2_v16", "s1r2_v16_full"}

PLAN = {
    "afcompare": WORK / "afcompare",
    "lensmodel": WORK / "lensmodel",
    "lensmodel2": WORK / "lensmodel2",
    "lensmodel3": WORK / "lensmodel3",
    "emufirst": WORK / "emufirst",
}

rows = []
for src_dir, dst_dir in PLAN.items():
    base = SRC / src_dir
    for p in base.rglob("*"):
        if not p.is_file():
            continue
        if p.name in EXCLUDE_NAMES or p.suffix.lower() in EXCLUDE_SUFFIX:
            continue
        if any(part in EXCLUDE_DIRS for part in p.parts):
            continue
        rel = p.relative_to(base)
        target = dst_dir / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(p, target)
        rows.append((src_dir + "/" + str(rel).replace("\\", "/"), target.stat().st_size))

# Evidence: the two comparison tables and the S1R2 evidence ledger.
EV.mkdir(exist_ok=True)
for name, dst in {
    "param_compare.csv": EV / "S1R2-vs-S5M2X-param-compare.csv",
    "evidence.csv": EV / "S1R2-vs-S5M2X-evidence.csv",
}.items():
    shutil.copy2(SRC / "afcompare" / name, dst)

# Tools: the offline scanners live next to the project's own scripts.
TDST = TOOLS / "afcompare"
TDST.mkdir(parents=True, exist_ok=True)
for p in (SRC / "afcompare").glob("*.py"):
    if p.name in EXCLUDE_NAMES:
        continue
    shutil.copy2(p, TDST / p.name)

with (WORK / "COPY-MANIFEST.csv").open("w", newline="", encoding="utf-8-sig") as f:
    w = csv.writer(f)
    w.writerow(["original", "bytes"])
    w.writerows(sorted(rows))
print("copied", len(rows), "work files")
for d in PLAN.values():
    files = list(d.rglob("*"))
    size = sum(x.stat().st_size for x in files if x.is_file())
    print("%-28s %4d files %8.1f KB" % (d.name, sum(1 for x in files if x.is_file()), size / 1024))
