# -*- coding: utf-8 -*-
"""55 自检：验证计划.csv 与当前未决集合/专题覆盖/安全边界一致性（离线只读）。"""
import csv
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
BASE = os.path.dirname(HERE)
SRC = os.path.join(BASE, "全量逐项复核.csv")
CMP = os.path.join(BASE, "未决复核对照.csv")
OUT = os.path.join(HERE, "验证计划.csv")
HEADER = ["rid", "prefix", "stage", "缺口", "建议观测", "判据", "证据类型", "安全边界"]
EVID_PREFIX = [
    "离线/外部",
    "离线+模拟器只读",
    "模拟器只读",
    "外部+模拟器只读",
    "模拟器或真机只读",
    "离线+真机只读",
]
ok = True


def chk(cond, msg):
    global ok
    print(("OK  " if cond else "FAIL"), msg)
    ok &= bool(cond)


def load(path):
    with open(path, encoding="utf-8-sig", newline="") as f:
        return list(csv.DictReader(f))


und = [r for r in load(SRC) if r["总体结论"] == "未决"]
plan = load(OUT)
fields = list(plan[0].keys()) if plan else []
chk(fields == HEADER, f"表头8列={HEADER}")
chk(len(plan) == len(und), f"行数={len(plan)} (期望{len(und)})")
chk([r["rid"] for r in plan] == [r["RID"] for r in und], f"RID集合与顺序=源表未决{len(und)}条")
src_by = {r["RID"]: r for r in und}
chk(all(r["prefix"] == src_by[r["rid"]]["前缀"] for r in plan), "prefix 全部等于源表")
chk(all(r["stage"] == src_by[r["rid"]]["阶段"] for r in plan), "stage 全部等于源表")

chk(all(r["rid"] and r["prefix"] and r["stage"] for r in plan), "rid/prefix/stage 非空")
chk(all(r["缺口"].strip() and r["建议观测"].strip() and r["判据"].strip() for r in plan),
    "缺口/建议观测/判据 全部非空")
chk(all(r["证据类型"].startswith(tuple(EVID_PREFIX)) for r in plan), "证据类型前缀均在受控分类内")
chk(all(len(r["缺口"]) >= 20 and len(r["建议观测"]) >= 20 and len(r["判据"]) >= 20 for r in plan),
    "三列均为实质内容（>=20字符）")

# 判据必须能区分至少两种结果：至少出现2次“若”或含“→”
chk(all(r["判据"].count("若") >= 2 or "→" in r["判据"] for r in plan),
    "判据含可区分结果（>=2个“若”或“→”）")
chk(all(re.search(r"0x[0-9A-Fa-f]+|0x[0-9A-Fa-f]|file |字段|寄存器|页", r["建议观测"]) for r in plan),
    "建议观测含最小地址/字段锚点")

# 安全边界：只读 + 禁止项 + 不执行
chk(all("只读" in r["安全边界"] and "不" in r["安全边界"] and "本任务不执行" in r["安全边界"] for r in plan),
    "安全边界均含只读/禁止项/本任务不执行")
chk(all("真机" not in r["安全边界"] or "暂缓" in r["安全边界"] or "不" in r["安全边界"] for r in plan),
    "真机只读相关边界均带暂缓/禁止说明")

# 不出现密钥样/长十六进制串；不出现正面调试/绕过/注入动作
long_hex = [r["rid"] for r in plan if re.search(r"[0-9A-Fa-f]{32,}", " ".join(r.values()))]
chk(not long_hex, f"无32位以上十六进制串（疑似密钥）: {long_hex}")
bad_actions = [r["rid"] for r in plan if re.search(r"(?<!不)(?<!不设)(?:下断点|设断点|注入命令|注入中断|绕过验签|读取密钥|写NAND)", " ".join(r.values()))]
chk(not bad_actions, f"无正面调试/绕过/注入/密钥动作: {bad_actions}")

# 对照表与专题覆盖
cmp_by = {r["RID"]: r for r in load(CMP)}
chk(all(r["rid"] in cmp_by for r in plan), f"{len(plan)}条均在未决复核对照.csv中")
from collections import Counter

topics = Counter(cmp_by[r["rid"]]["深挖专题"] for r in plan)
chk(len(topics) >= 10, f"深挖专题去重数={len(topics)} (期望>=10)")
missing_dirs = [t for t in topics if not os.path.isdir(os.path.join(BASE, t))]
chk(not missing_dirs, f"专题目录均存在: {missing_dirs}")
chk(all(os.path.exists(os.path.join(BASE, t, "README.md")) for t in topics), f"{len(topics)}个专题README均存在")

# 统计
ev = Counter()
for r in plan:
    for p in EVID_PREFIX:
        if r["证据类型"].startswith(p):
            ev[p] += 1
            break
print("\n证据类型分布:")
for p in EVID_PREFIX:
    print(f"  {p}: {ev[p]}")
print("专题分布:")
for t, c in sorted(topics.items(), key=lambda x: (-x[1], x[0])):
    print(f"  {t}: {c}")

print("\nSELFCHECK", "PASS" if ok else "FAIL")
sys.exit(0 if ok else 1)
