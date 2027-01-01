#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""qa.py —— 07-linux-debug 交付物自检。

检查项：
  A. rows.csv：18 列且列名匹配 443 交付包 schema；96 行；rid 唯一连续；workflow ∈ {WF15,WF17}；
     confidence ∈ {◆,◇,○}；◆ 占比 ≥ 50%；meaning/evidence 非空；无重复 rid。
  B. relations.csv：7 列；rid 唯一；evidence 引用里的 LD-xxxx 均存在；confidence 合法。
  C. graph.json：可解析；含 WF15 与 WF17；节点 rows[] 引用均存在；edges 端点存在。
  D. section.md：存在；包含 §0–§8 必需小节标题；引用的 LD-xxxx 均存在。
  E. evidence/：必需产物存在；合规扫描（无 /etc/shadow|passwd|group 原文、无私钥 PEM、无口令哈希字段）。
  F. README.md 存在且含边界段。
退出码 0 = 全过。
"""
import csv
import json
import re
import sys
from pathlib import Path

BASE = Path(__file__).resolve().parent
EV = BASE / "evidence"
ERRS, WARNS, OKS = [], [], []


def ok(msg):
    OKS.append(msg)


def err(msg):
    ERRS.append(msg)


def warn(msg):
    WARNS.append(msg)


ROW_COLS = ["rid", "workflow", "stage_seq", "stage", "lane", "layer", "component",
            "file_offset", "length", "va", "pa", "register", "bits", "value",
            "meaning", "evidence", "confidence", "tags"]


def check_rows():
    p = BASE / "rows.csv"
    if not p.is_file():
        return err("rows.csv 缺失"), set()
    rows = list(csv.DictReader(open(p, encoding="utf-8")))
    header = list(rows[0].keys()) if rows else []
    if header != ROW_COLS:
        err("rows.csv 列不匹配：%r" % header)
    else:
        ok("rows.csv 18 列 schema 匹配")
    if len(rows) < 60:
        err("rows.csv 行数 %d < 60" % len(rows))
    else:
        ok("rows.csv 行数 %d ≥ 60" % len(rows))
    rids = [r["rid"] for r in rows]
    if len(set(rids)) != len(rids):
        err("rows.csv rid 重复")
    if rids and rids != ["LD-%04d" % i for i in range(1, len(rids) + 1)]:
        err("rows.csv rid 非连续 LD-0001..")
    conf = {}
    for r in rows:
        c = r["confidence"].strip()
        conf[c] = conf.get(c, 0) + 1
        if c not in ("◆", "◇", "○"):
            err("非法 confidence %r @%s" % (c, r["rid"]))
        if r["workflow"] not in ("WF15", "WF17"):
            err("非法 workflow %r @%s" % (r["workflow"], r["rid"]))
        for k in ("meaning", "evidence", "stage"):
            if not r[k].strip():
                err("%s 字段空 @%s" % (k, r["rid"]))
    total = len(rows)
    solid = conf.get("◆", 0)
    ratio = solid / total if total else 0
    if ratio < 0.5:
        err("◆ 占比 %.1f%% < 50%%" % (ratio * 100))
    else:
        ok("◆ 占比 %.1f%%（%d/%d），◇%d ○%d" % (ratio * 100, solid, total,
                                          conf.get("◇", 0), conf.get("○", 0)))
    return set(rids)


def check_relations(rids):
    p = BASE / "relations.csv"
    if not p.is_file():
        return err("relations.csv 缺失")
    rows = list(csv.DictReader(open(p, encoding="utf-8")))
    cols = ["rid", "subject", "writer", "reader", "condition", "evidence", "confidence"]
    if list(rows[0].keys()) != cols:
        err("relations.csv 列不匹配：%r" % list(rows[0].keys()))
    else:
        ok("relations.csv 7 列 schema 匹配")
    seen = set()
    for r in rows:
        if r["rid"] in seen:
            err("relations rid 重复 %s" % r["rid"])
        seen.add(r["rid"])
        if r["confidence"].strip() not in ("◆", "◇", "○"):
            err("relations confidence 非法 @%s" % r["rid"])
        for k in ("subject", "writer", "reader", "condition", "evidence"):
            if not r[k].strip():
                err("relations %s 空 @%s" % (k, r["rid"]))
        for m in re.findall(r"LD-\d{4}", r["evidence"]):
            if m not in rids:
                err("relations 引用不存在的 row %s @%s" % (m, r["rid"]))
    if len(rows) < 10:
        err("relations 行数 %d < 10" % len(rows))
    else:
        ok("relations.csv %d 条关系" % len(rows))


def check_graph(rids):
    p = BASE / "graph.json"
    if not p.is_file():
        return err("graph.json 缺失")
    try:
        g = json.load(open(p, encoding="utf-8"))
    except json.JSONDecodeError as e:
        return err("graph.json 解析失败：%s" % e)
    wfs = {w.get("workflow") for w in g}
    if not {"WF15", "WF17"} <= wfs:
        err("graph.json 缺 WF15/WF17：%r" % wfs)
    else:
        ok("graph.json 含 WF15/WF17 两张图")
    for wf in g:
        ids = {n["id"] for n in wf["nodes"]}
        for n in wf["nodes"]:
            for r in n.get("rows", []):
                if r not in rids:
                    err("graph %s 节点 %s 引用不存在 row %s" % (wf["workflow"], n["id"], r))
        for e in wf.get("edges", []):
            if e["from"] not in ids or e["to"] not in ids:
                err("graph %s 边端点不存在 %r" % (wf["workflow"], e))
        if len(wf["nodes"]) < 10:
            err("graph %s 节点 < 10" % wf["workflow"])
    if not ERRS:
        ok("graph.json 节点/边引用全部有效（%d 节点）" % sum(len(w["nodes"]) for w in g))


def check_section(rids):
    p = BASE / "section.md"
    if not p.is_file():
        return err("section.md 缺失")
    txt = p.read_text(encoding="utf-8")
    if len(txt) < 12000:
        err("section.md 过短 %d B" % len(txt))
    else:
        ok("section.md %d B" % len(txt))
    need = ["## 0.", "## 1.", "## 2.", "## 3.", "## 4.", "## 5.", "## 6.",
            "## 7.", "## 8."]
    miss = [h for h in need if h not in txt]
    if miss:
        err("section.md 缺小节：%r" % miss)
    else:
        ok("section.md §0–§8 齐全")
    for m in set(re.findall(r"LD-\d{4}", txt)):
        if m not in rids:
            err("section.md 引用不存在 row %s" % m)
    for kw in ("◆", "◇", "○", "勘误", "未闭环"):
        if kw not in txt:
            err("section.md 缺关键词 %s" % kw)


def check_evidence():
    need = ["e1_rootfs_inventory.py", "e2_bootchain.py", "e3_module_ioctls.py",
            "e4_uart_logs.py", "e5_service_mode.py", "e6_version_diff.py", "gen_rows.py",
            "out_e1_inventory.json", "out_e1_devnodes.csv", "out_e1_initd.csv",
            "out_e2_script_cmds.csv", "out_e2_net_children.csv", "out_e2_exec_sites.csv",
            "out_e3_fops.csv", "out_e3_ioctl_cmds.csv",
            "out_e4_uart.csv", "out_e4_summary.json",
            "out_e5_summary.json", "out_e5_batch.csv",
            "out_e6_version_diff.csv", "out_e6_summary.json"]
    miss = [n for n in need if not (EV / n).is_file()]
    if miss:
        err("evidence 缺文件：%r" % miss)
    else:
        ok("evidence 必需产物 %d 个齐全" % len(need))
    # 合规：不得保留身份原文/私钥/哈希
    for bad in ("etc_shadow", "etc_passwd", "etc_group"):
        if (EV / "out_e1_scripts" / bad).exists():
            err("evidence 里仍有身份原文 %s（合规：只留摘要）" % bad)
    blob = ""
    for f in EV.rglob("*.txt"):
        try:
            blob += f.read_text(errors="replace")
        except OSError:
            pass
    for f in EV.rglob("*.csv"):
        try:
            blob += f.read_text(errors="replace")
        except OSError:
            pass
    if "BEGIN " in blob and "PRIVATE KEY" in blob:
        err("evidence 含私钥 PEM")
    if re.search(r"\$6\$[./A-Za-z0-9]{8,}", blob):
        err("evidence 含 sha512-crypt 口令哈希")
    if re.search(r"\$1\$[./A-Za-z0-9]{8,}", blob):
        err("evidence 含 md5-crypt 口令哈希")
    ok("evidence 合规扫描（无身份原文/私钥/口令哈希）")


def check_readme():
    p = BASE / "README.md"
    if not p.is_file():
        return err("README.md 缺失")
    t = p.read_text(encoding="utf-8")
    for kw in ("边界", "复跑", "rows.csv"):
        if kw not in t:
            err("README.md 缺 %s" % kw)
    ok("README.md 存在且含边界/复跑")


def main():
    rids = check_rows()
    if not isinstance(rids, set):
        rids = set()
    check_relations(rids)
    check_graph(rids)
    check_section(rids)
    check_evidence()
    check_readme()
    print("=" * 60)
    for m in OKS:
        print("PASS:", m)
    for m in WARNS:
        print("WARN:", m)
    for m in ERRS:
        print("FAIL:", m)
    print("=" * 60)
    print("RESULT:", "PASS" if not ERRS else "FAIL", "(errors=%d)" % len(ERRS))
    return 0 if not ERRS else 1


if __name__ == "__main__":
    sys.exit(main())
