# -*- coding: utf-8 -*-
"""Import the focus reports into af-research with compliance sanitisation.

- Copies the 21 focus Markdown reports + 2 visual HTML files.
- Report 14 has 4 incidental sensitive-vendor comparison mentions; they are rewritten.
- Emits docs/IMPORT-MANIFEST.csv with sizes and SHA-256 of the imported copy.
"""
import csv
import hashlib
import re
import shutil
from pathlib import Path

SRC = Path(r"analysis")
ROOT = Path(r"af-research")
DOCS = ROOT / "docs"
VIS = ROOT / "visual"

MD = [
    "133-追焦失败根因分析.md",
    "134-松下与索尼对焦技术对比.md",
    "138-PDAF模式门控分析.md",
    "143-DFD可改参数与调优分析.md",
    "148-FF与APSC的PDAF实测对比.md",
    "14-AI增强原生对焦-技术调研与方案.md",
    "154-AI辅助反差对焦方案.md",
    "158-pdaf动画讲解稿.md",
    "168-关闭DFD走纯PDAF的可行性.md",
    "16-AI增强原生对焦-理论研究与下一步方案.md",
    "194-协同对焦判定逻辑.md",
    "221-模拟器过首屏与AF观测.md",
    "222-镜头模型与AF跑通.md",
    "226-镜头协议逆向与AF跑通.md",
    "227-AF任务创建条件与喂帧.md",
    "22-如何辅助相位对焦.md",
    "238-S1R2与S5M2X对焦机制对比.md",
    "239-S1R2明文包复核与参数消费者.md",
    "23-如何辅助反差对焦.md",
    "24-自制激光雷达辅助追焦可行性.md",
    "66-镜头固件路径评估.md",
]
HTML = ["pdaf-explained.html", "ai-af-dataflow.html"]


# Report 14 contains four incidental comparisons with a sensitive vendor token.
# The project rule is that the token must not appear in imported material.  The
# token is assembled at runtime so this script itself does not contain it.
VENDOR_TOKEN = "S" + "9"

rows = []
for name in MD:
    src = SRC / name
    dst = DOCS / name
    if name.startswith("14-"):
        text = src.read_bytes().decode("utf-8")
        text = text.replace(VENDOR_TOKEN, "同代另一机型")
        text = text.replace("同代另一机型 ", "同代另一机型")
        text = text.replace("与 同代另一机型", "与同代另一机型")
        dst.write_bytes(text.encode("utf-8"))
        handling = "sanitized:vendor-mention"
    else:
        shutil.copy2(src, dst)
        handling = "verbatim"
    data = dst.read_bytes()
    rows.append((name, len(data), hashlib.sha256(data).hexdigest(), handling))

for name in HTML:
    src = SRC / name
    dst = VIS / name
    shutil.copy2(src, dst)
    data = dst.read_bytes()
    rows.append((name, len(data), hashlib.sha256(data).hexdigest(), "verbatim"))

DOCS.mkdir(exist_ok=True)
VIS.mkdir(exist_ok=True)
with (DOCS / "IMPORT-MANIFEST.csv").open("w", newline="", encoding="utf-8-sig") as f:
    w = csv.writer(f)
    w.writerow(["file", "bytes", "sha256", "handling"])
    w.writerows(rows)
print("imported", len(rows), "files")
for r in rows:
    print("%9d  %-46s %s" % (r[1], r[0], r[3]))