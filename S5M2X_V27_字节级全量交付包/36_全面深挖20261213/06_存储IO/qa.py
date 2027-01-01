#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""qa.py - 443 深挖 06-io 产物的离线自检。

检查：
 1) rows.csv 表头 = 18 列固定 schema、每行 18 列、rid 唯一、必填非空；
 2) workflow ∈ {WF12,WF13}、lane/layer/confidence 枚举合法；
 3) 行数 ≥60、◆ 占比 ≥50%；
 4) 有地址的行可回 file/VA/PA/register（flow 行除外）；无地址行 tags 必须含 flow；
 5) relations.csv 固定 7 列、rid 必须存在于 rows.csv；
 6) graph.json 为 WF12/WF13 两图，node.rows 引用的 rid 必须存在、edges 端点存在；
 7) section.md / README.md / evidence/ 存在且非空；
 8) 关键工件 sha256 与 evidence/e8-sha256.txt 一致（若存在）。

只读本地文件；不连相机/网络/模拟器。退出码 0=PASS，1=FAIL。
"""
import csv
import hashlib
import json
import os
import sys

BASE = os.path.dirname(os.path.abspath(__file__))
ERRORS = []
WARN = []

ROWS_HEADER = ["rid", "workflow", "stage_seq", "stage", "lane", "layer", "component",
               "file_offset", "length", "va", "pa", "register", "bits", "value",
               "meaning", "evidence", "confidence", "tags"]
REL_HEADER = ["rid", "subject", "writer", "reader", "condition", "evidence", "confidence"]
LANES = {"HOST", "HW", "BOOTROM", "EL3", "RTOS", "LINUX", "USER", "STORAGE"}
LAYERS = {"chip", "board", "container", "boot", "kernel", "driver", "middleware",
          "app", "data", "protocol"}
WFS = {"WF12", "WF13"}


def err(msg):
    ERRORS.append(msg)


def check_rows():
    p = os.path.join(BASE, "rows.csv")
    if not os.path.isfile(p):
        err("rows.csv 不存在")
        return []
    with open(p, newline="", encoding="utf-8") as f:
        rd = csv.reader(f)
        rows = list(rd)
    if not rows:
        err("rows.csv 为空")
        return []
    if rows[0] != ROWS_HEADER:
        err("表头不是 18 列固定 schema: %r" % (rows[0],))
    data = rows[1:]
    seen = set()
    for i, r in enumerate(data, 2):
        if len(r) != 18:
            err("rows.csv 第 %d 行列数=%d != 18" % (i, len(r)))
            continue
        rid, wf, seq, stage, lane, layer, comp, fo, ln, va, pa, reg, bits, val, meaning, ev, conf, tags = r
        if not rid:
            err("第 %d 行 rid 为空" % i)
        if rid in seen:
            err("rid 重复: %s" % rid)
        seen.add(rid)
        if wf not in WFS:
            err("%s workflow 非法: %r" % (rid, wf))
        if not seq.isdigit() or int(seq) < 1:
            err("%s stage_seq 非法: %r" % (rid, seq))
        if not stage:
            err("%s stage 为空" % rid)
        if lane not in LANES:
            err("%s lane 非法: %r" % (rid, lane))
        if layer not in LAYERS:
            err("%s layer 非法: %r" % (rid, layer))
        if not comp:
            err("%s component 为空" % rid)
        if not meaning:
            err("%s meaning 为空" % rid)
        if not ev:
            err("%s evidence 为空" % rid)
        if conf not in ("◆", "◇", "○"):
            err("%s confidence 非法: %r" % (rid, conf))
        has_addr = any([fo, va, pa, reg])
        if not has_addr and "flow" not in (tags or ""):
            err("%s 无地址且 tags 不含 flow（%r）" % (rid, tags))
    return data


def check_ratio(data):
    if len(data) < 60:
        err("rows 行数 %d < 60" % len(data))
    direct = sum(1 for r in data if len(r) == 18 and r[16] == "◆")
    ratio = direct / len(data) if data else 0
    print("rows=%d, ◆=%d (%.1f%%), ◇=%d, ○=%d" % (
        len(data), direct, ratio * 100,
        sum(1 for r in data if len(r) == 18 and r[16] == "◇"),
        sum(1 for r in data if len(r) == 18 and r[16] == "○")))
    if ratio < 0.5:
        err("◆ 占比 %.1f%% < 50%%" % (ratio * 100))


def check_relations(rids):
    p = os.path.join(BASE, "relations.csv")
    if not os.path.isfile(p):
        WARN.append("relations.csv 不存在（可选产物）")
        return 0
    with open(p, newline="", encoding="utf-8") as f:
        rows = list(csv.reader(f))
    if not rows or rows[0] != REL_HEADER:
        err("relations.csv 表头不是固定 7 列")
        return 0
    n = 0
    for i, r in enumerate(rows[1:], 2):
        if len(r) != 7:
            err("relations.csv 第 %d 行列数=%d != 7" % (i, len(r)))
            continue
        n += 1
        rid, subject, writer, reader, cond, ev, conf = r
        if rid not in rids:
            err("relations.csv 第 %d 行 rid %r 不在 rows.csv" % (i, rid))
        if not all([subject, writer, reader, ev]):
            err("relations.csv 第 %d 行必填字段为空" % i)
        if conf not in ("◆", "◇", "○"):
            err("relations.csv 第 %d 行 confidence 非法: %r" % (i, conf))
    return n


def check_graph(rids):
    p = os.path.join(BASE, "graph.json")
    if not os.path.isfile(p):
        err("graph.json 不存在")
        return
    try:
        g = json.load(open(p, encoding="utf-8"))
    except Exception as e:  # noqa
        err("graph.json 解析失败: %s" % e)
        return
    if not isinstance(g, list):
        err("graph.json 顶层应为 workflow 数组")
        return
    wfs = set()
    for wf in g:
        for k in ("workflow", "title", "summary", "lanes", "nodes", "edges"):
            if k not in wf:
                err("graph.json %r 缺字段 %s" % (wf.get("workflow"), k))
        wfs.add(wf.get("workflow"))
        ids = {n["id"] for n in wf.get("nodes", [])}
        for n in wf.get("nodes", []):
            for rid in n.get("rows", []):
                if rid not in rids:
                    err("graph.json %s 节点 %s 引用未知 rid %s" % (wf.get("workflow"), n.get("id"), rid))
        for e in wf.get("edges", []):
            if e.get("from") not in ids or e.get("to") not in ids:
                err("graph.json %s 边端点未知: %r" % (wf.get("workflow"), e))
    if not {"WF12", "WF13"} <= wfs:
        err("graph.json 未同时包含 WF12/WF13: %r" % (wfs,))


def check_files():
    for fn, min_size in (("section.md", 5000), ("README.md", 1500)):
        p = os.path.join(BASE, fn)
        if not os.path.isfile(p):
            err("%s 不存在" % fn)
        elif os.path.getsize(p) < min_size:
            err("%s 过小 (%d B)" % (fn, os.path.getsize(p)))
    ev = os.path.join(BASE, "evidence")
    if not os.path.isdir(ev):
        err("evidence/ 不存在")
    else:
        n = len([f for f in os.listdir(ev) if os.path.isfile(os.path.join(ev, f))])
        print("evidence files=%d" % n)
        if n < 5:
            err("evidence/ 文件过少: %d" % n)


def check_sha256():
    p = os.path.join(BASE, "evidence", "e8-sha256.txt")
    if not os.path.isfile(p):
        WARN.append("evidence/e8-sha256.txt 不存在")
        return
    bad = 0
    n = 0
    for line in open(p, encoding="utf-8"):
        line = line.strip()
        if not line or line.startswith("#") or "  " not in line:
            continue
        digest, path = line.split("  ", 1)
        full = path if os.path.isabs(path) else os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(BASE))), path)
        if not os.path.isfile(full):
            WARN.append("sha256 目标不存在: %s" % path)
            continue
        n += 1
        h = hashlib.sha256(open(full, "rb").read()).hexdigest()
        if h != digest:
            err("sha256 不符: %s" % path)
            bad += 1
    print("sha256 checked=%d bad=%d" % (n, bad))


def main():
    data = check_rows()
    check_ratio(data)
    rids = {r[0] for r in data if r}
    nrel = check_relations(rids)
    check_graph(rids)
    check_files()
    check_sha256()
    print("relations=%d" % nrel)
    for w in WARN:
        print("WARN:", w)
    if ERRORS:
        print("QA FAIL (%d)" % len(ERRORS))
        for e in ERRORS:
            print(" -", e)
        return 1
    print("QA PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
