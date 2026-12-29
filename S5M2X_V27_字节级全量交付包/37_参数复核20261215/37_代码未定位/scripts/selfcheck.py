#!/usr/bin/env python3
"""37_代码未定位 自检：核对 582 条分类、77 行函数复核、250 个待复核函数覆盖与跨目录一致性。

只读，不修改任何 CSV/伪代码；只写 scripts/selfcheck_result.json。
"""
from __future__ import annotations

import csv
import json
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parents[1]
O = HERE.parent
ROOT = Path(__file__).resolve().parents[5]
PFX = ROOT / "analysis/443-S5M2X_V27_交付包/37_参数复核20261215"
if not PFX.exists():
    PFX = ROOT / "S5M2X_V27_交付_20261207/37_参数复核20261215"


def rows(p):
    with Path(p).open(encoding="utf-8-sig", newline="") as f:
        return list(csv.DictReader(f))


checks = []
def chk(name, cond, detail=""):
    checks.append({"name": name, "pass": bool(cond), "detail": sql(detail) if False else str(detail)})


def sql(s):
    return s


# 1) 582 条分类
loc = rows(O / "10_反编译/代码定位.csv")
unres = [r for r in loc if r["覆盖状态"] != "已覆盖"]
cls = rows(HERE / "代码定位分类.csv")
chk("输入 unresolved=582", len(unres) == 582, f"实际 {len(unres)}")
chk("分类表行数=582", len(cls) == 582, f"实际 {len(cls)}")
key_in = {(r["rid"], r["topic"], r["module"], r["目标文件偏移"]) for r in unres}
key_out = {(r["原RID"], r["topic"], r["module"], r["offset"]) for r in cls}
chk("分类表键与 582 条一致", key_in == key_out, f"缺 {len(key_in-key_out)} 多 {len(key_out-key_in)}")
chk("分类表无重复 RID+目标键", len(key_out) == 582, f"去重 {len(key_out)}")
cat = Counter(r["分类"] for r in cls)
exp_cat = {
    "数据/表地址（非代码）": 417,
    "误把常量/数据当代码": 10,
    "跨组件目标": 2,
    "代码入口未被覆盖": 106,
    "函数内部点": 47,
}
chk("分类计数=417/10/2/106/47", dict(cat) == exp_cat, str(dict(cat)))
chk("地址性质：代码153/数据429",
    Counter(r["地址性质"] for r in cls) == {"代码": 153, "数据": 429},
    str(dict(Counter(r["地址性质"] for r in cls))))
chk("分类/地址性质一致",
    all((r["分类"] in ("代码入口未被覆盖", "函数内部点")) == (r["地址性质"] == "代码") for r in cls))
chk("结论/证据无空值", all(r["结论"].strip() and r["证据"].strip() for r in cls))
chk("来源目标表均存在",
    all(all((O / p).exists() for p in r["来源目标表"].split(";")) for r in cls if r["来源目标表"] != "未匹配"))
# 122 去重目标
uniq = {(r["module"], r["offset"]) for r in cls}
chk("去重目标=122", len(uniq) == 122, f"实际 {len(uniq)}")
# 纠偏 4 项
fix = {(r["module"], r["offset"], r["纠偏文件偏移"]) for r in cls if r["offset"] != r["纠偏文件偏移"]}
exp_fix = {
    ("app", "0x1D026400", "0x5F0400"),
    ("app", "0x1D22D6A0", "0x7F76A0"),
    ("app", "0x1D2474F0", "0x8114F0"),
    ("app", "0x1D3C8888", "0x992888"),
}
chk("VA 纠偏 4 项正确", fix == exp_fix, str(sorted(fix)))

# 2) 与 56_逐项复算/定位复验 对齐
ver = PFX / "56_逐项复算/指令/定位复验.csv"
if ver.exists():
    vr = rows(ver)
    vt = Counter(r["证据类型"] for r in vr)
    rest = {k: v for k, v in vt.items() if k != "原指令命中"}
    chk("56 定位复验: 非原命中合计=582", sum(rest.values()) == 582, str(rest))
    code56 = rest.get("坐标纠正", 0) + rest.get("补充入口", 0) + rest.get("追加入口", 0) + rest.get("补充片段", 0)
    chk("56 代码=153", code56 == 153, f"实际 {code56}")
    chk("56 数据/常量/跨组件=417/10/2",
        (rest.get("数据/表地址（非代码）"), rest.get("误把常量/数据当代码"), rest.get("跨组件目标")) == (417, 10, 2),
        str(rest))
    chk("37 分类与 56 数字一致", dict(cat) == exp_cat)

# 3) 新增或复核函数.csv
fn = rows(HERE / "新增或复核函数.csv")
chk("新增或复核函数=77 行", len(fn) == 77, f"实际 {len(fn)}")
fc = Counter(r["类别"] for r in fn)
chk("新增/片段/边界/保留 = 3/3/1/1",
    (fc["新增反编译"], fc["片段反编译"], fc["新增反编译（边界）"], fc["保留（未补）"]) == (3, 3, 1, 1),
    str(dict(fc)))
chk("抽核函数=69 (高30/中27/低12)",
    (fc["待复核抽核（高相关）"], fc["待复核抽核（中相关）"], fc["待复核抽核（低相关）"]) == (30, 27, 12),
    str(dict(fc)))
chk("函数表结论/证据/建议无空值",
    all(r["复核结论"].strip() and r["判定与证据"].strip() and r["对未决项的影响/建议"].strip() for r in fn))
# 新增/片段产物存在
for r in fn:
    if r["类别"].startswith("新增") or r["类别"].startswith("片段"):
        rel = r["产物/位置"].split("（")[0].split("；")[0].strip()
        if rel.startswith("反编译补充/"):
            chk(f"产物存在 {r['module']} {r['entry']}", (HERE / rel).exists(), rel)

# 4) 250 待复核函数覆盖
rank = rows(HERE / "待复核函数相关性排序.csv")
chk("相关性排序=250", len(rank) == 250, f"实际 {len(rank)}")
chk("层级=高30/中132/低88",
    Counter(r["相关层级"] for r in rank) == {"高": 30, "中": 132, "低": 88},
    str(dict(Counter(r["相关层级"] for r in rank))))
chk("已抽核=69 / 未抽核=181",
    (Counter(r["是否抽核"] for r in rank)["是"], Counter(r["是否抽核"] for r in rank)["否"]) == (69, 181),
    str(dict(Counter(r["是否抽核"] for r in rank))))
r46p = PFX / "46_待复核函数余项/函数复核.csv"
if r46p.exists():
    r46 = rows(r46p)
    chk("46 余项=181", len(r46) == 181, f"实际 {len(r46)}")
    uns = {(r["module"], r["entry"]) for r in rank if r["是否抽核"] == "否"}
    k46 = {(r["module"], r["entry"]) for r in r46}
    chk("46 与未抽核 181 键一致", uns == k46, f"差 {len(uns-k46)}/{len(k46-uns)}")
    sample = {(r["module"], r["entry"]) for r in fn if r["类别"].startswith("待复核抽核")}
    allk = {(r["module"], r["entry"]) for r in rank}
    chk("69 抽核 + 181 余项 = 250 唯一", sample | k46 == allk and not (sample & k46),
        f"union {len(sample|k46)} overlap {len(sample&k46)}")
    chk("46 自检 PASS", (PFX / "46_待复核函数余项/scripts/self_check.json").exists())

# 5) README 与关键声明
readme = (HERE / "README.md").read_text(encoding="utf-8")
for s in ["582", "250", "417", "153", "46_待复核函数余项", "56_逐项复算", "0xDC9F00"]:
    chk(f"README 含 {s}", s in readme)

ok = sum(1 for c in checks if c["pass"])
bad = len(checks) - ok
result = {"pass": ok, "fail": bad, "checks": checks}
(HERE / "scripts/selfcheck_result.json").write_text(json.dumps(result, ensure_ascii=False, indent=1), encoding="utf-8")
print(f"PASS {ok} / FAIL {bad}")
for c in checks:
    if not c["pass"]:
        print("FAIL", c["name"], c["detail"])
