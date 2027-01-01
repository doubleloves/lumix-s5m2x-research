#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""443-deep-data/01-boot QA 校验器。
检查：
1) rows.csv：18 列/schema 枚举/rid 唯一/必填非空/地址格式/◆ 占比/行数
2) relations.csv：7 列/rid 交叉存在/必填/confidence
3) graph.json：workflow/lanes/nodes/edges/rows 引用/无重复 id/无环
4) evidence/：必需文件存在非空；输入工件 SHA-256 与 JSON 记录一致
退出码 0=全过，1=有 FAIL。
"""
import csv
import hashlib
import json
import os
import re
import sys

BASE = os.path.dirname(os.path.abspath(__file__))
ROOT = "<workspace>"

ROWS_HDR = ["rid", "workflow", "stage_seq", "stage", "lane", "layer", "component",
            "file_offset", "length", "va", "pa", "register", "bits", "value",
            "meaning", "evidence", "confidence", "tags"]
REL_HDR = ["rid", "subject", "writer", "reader", "condition", "evidence", "confidence"]
WF = {"WF01", "WF02", "WF16"}
LANE = {"HOST", "HW", "BOOTROM", "EL3", "RTOS", "LINUX", "USER", "STORAGE"}
LAYER = {"chip", "board", "container", "boot", "kernel", "driver", "middleware",
         "app", "data", "protocol"}
KIND = {"hw", "cpu", "fw", "data", "proto", "human"}
CONF = {"◆", "◇", "○"}
HEX = re.compile(r"^0x[0-9A-Fa-f][0-9A-Fa-f_]*$")
INT = re.compile(r"^\d+$")

fails, warns = [], []


def fail(msg):
    fails.append(msg)


def warn(msg):
    warns.append(msg)


# ---------- 1. rows.csv ----------
rows = []
with open(BASE + "/rows.csv", newline="", encoding="utf-8") as f:
    rdr = list(csv.reader(f))
if not rdr:
    fail("rows.csv 为空")
else:
    if rdr[0] != ROWS_HDR:
        fail(f"rows.csv 表头不符: {rdr[0]}")
    for i, r in enumerate(rdr[1:], start=2):
        if len(r) != 18:
            fail(f"rows.csv 第 {i} 行列数 {len(r)} != 18")
            continue
        rows.append(dict(zip(ROWS_HDR, r)))
if len(rows) < 50:
    fail(f"rows.csv 行数 {len(rows)} < 50")
rids = set()
for r in rows:
    rid = r["rid"]
    if not re.match(r"^BOOT-\d{4}$", rid):
        fail(f"{rid}: rid 格式不符 BOOT-####")
    if rid in rids:
        fail(f"{rid}: rid 重复")
    rids.add(rid)
    if r["workflow"] not in WF:
        fail(f"{rid}: workflow {r['workflow']} 非法")
    if not INT.match(r["stage_seq"] or "") or int(r["stage_seq"]) < 1:
        fail(f"{rid}: stage_seq 非法 {r['stage_seq']!r}")
    if r["lane"] not in LANE:
        fail(f"{rid}: lane {r['lane']} 非法")
    if r["layer"] not in LAYER:
        fail(f"{rid}: layer {r['layer']} 非法")
    for k in ("stage", "component", "meaning", "evidence", "confidence"):
        if not r[k].strip():
            fail(f"{rid}: 必填列 {k} 为空")
    if r["confidence"] not in CONF:
        fail(f"{rid}: confidence {r['confidence']!r} 非法")
    for k in ("file_offset", "va", "pa"):
        if r[k] and not HEX.match(r[k]):
            fail(f"{rid}: {k} 不是合法 hex: {r[k]!r}")
    if r["length"] and not INT.match(r["length"]):
        fail(f"{rid}: length 非法 {r['length']!r}")
    # 36 位地址必须写下划线
    for k in ("va", "pa"):
        v = r[k]
        if (v.startswith("0x") and len(v.split("0x")[1]) > 8 and "_" not in v
                and not v.startswith("0xffffff")):
            warn(f"{rid}: {k} {v} 超过 32 位但未用下划线分组")
conf = [r["confidence"] for r in rows]
if conf:
    ratio = conf.count("◆") * 100.0 / len(conf)
    if ratio < 50.0:
        fail(f"◆ 占比 {ratio:.1f}% < 50%")
addr_rows = [r for r in rows if "flow" not in r["tags"]]
addr_ok = [r for r in addr_rows if r["file_offset"] or r["va"] or r["pa"] or r["register"]]
if addr_rows:
    cov = len(addr_ok) * 100.0 / len(addr_rows)
    if cov < 80.0:
        warn(f"非 flow 行地址覆盖 {cov:.1f}% 偏低")

# ---------- 2. relations.csv ----------
rels = []
with open(BASE + "/relations.csv", newline="", encoding="utf-8") as f:
    rdr = list(csv.reader(f))
if not rdr or rdr[0] != REL_HDR:
    fail("relations.csv 表头不符")
else:
    for i, r in enumerate(rdr[1:], start=2):
        if len(r) != 7:
            fail(f"relations.csv 第 {i} 行列数 {len(r)} != 7")
            continue
        rels.append(dict(zip(REL_HDR, r)))
if len(rels) < 10:
    fail(f"relations.csv 行数 {len(rels)} < 10")
for r in rels:
    if r["rid"] not in rids:
        fail(f"relations.csv rid {r['rid']} 不在 rows.csv")
    for k in ("subject", "writer", "reader", "condition", "evidence"):
        if not r[k].strip():
            fail(f"relations.csv {r['rid']}: {k} 为空")
    if r["confidence"] not in CONF:
        fail(f"relations.csv {r['rid']}: confidence {r['confidence']!r} 非法")

# ---------- 3. graph.json ----------
g = json.load(open(BASE + "/graph.json", encoding="utf-8"))
if isinstance(g, dict):
    g = [g]
seen_wf = set()
for w in g:
    wf = w.get("workflow")
    if wf not in WF:
        fail(f"graph: workflow {wf} 非法")
        continue
    if wf in seen_wf:
        fail(f"graph: workflow {wf} 重复")
    seen_wf.add(wf)
    lanes = w.get("lanes") or []
    if not lanes:
        fail(f"graph {wf}: lanes 为空")
    nodes = w.get("nodes") or []
    if not (8 <= len(nodes) <= 25):
        fail(f"graph {wf}: 节点数 {len(nodes)} 不在 8..25")
    ids, rows_ref = set(), []
    for n in nodes:
        nid = n.get("id")
        if not nid or nid in ids:
            fail(f"graph {wf}: 节点 id 缺失/重复 {nid!r}")
        ids.add(nid)
        if n.get("lane") not in lanes:
            fail(f"graph {wf}/{nid}: lane {n.get('lane')} 不在 lanes")
        if n.get("kind") not in KIND:
            fail(f"graph {wf}/{nid}: kind {n.get('kind')} 非法")
        for r in (n.get("rows") or []):
            rows_ref.append(r)
            if r not in rids:
                fail(f"graph {wf}/{nid}: rows 引用 {r} 不存在")
    adj = {i: [] for i in ids}
    for e in (w.get("edges") or []):
        a, b = e.get("from"), e.get("to")
        if a not in ids or b not in ids:
            fail(f"graph {wf}: edge {a}->{b} 指向不存在节点")
            continue
        adj[a].append(b)
    # 环检测
    color = {i: 0 for i in ids}

    def dfs(u, stack):
        color[u] = 1
        stack.add(u)
        for v in adj[u]:
            if color[v] == 1:
                fail(f"graph {wf}: 检测到环 {u}->{v}")
            elif color[v] == 0:
                dfs(v, stack)
        color[u] = 2
        stack.discard(u)

    for u in ids:
        if color[u] == 0:
            dfs(u, set())
    if not rows_ref:
        warn(f"graph {wf}: 所有节点 rows 均为空")
for wf in WF - seen_wf:
    fail(f"graph: 缺少 workflow {wf}")

# ---------- 4. evidence ----------
need = ["upd_program_crosscheck.json", "prop_registry.json", "dis_boot_chain.txt",
        "a64.py", "parse_upd_program.py", "prop_decode.py", "gen_dis_excerpts.py",
        "build_rows.py", "sha256.txt"]
for f in need:
    p = BASE + "/evidence/" + f
    if not os.path.exists(p) or os.path.getsize(p) == 0:
        fail(f"evidence/{f} 缺失或为空")

cross = json.load(open(BASE + "/evidence/upd_program_crosscheck.json", encoding="utf-8"))
art = cross.get("artifacts", {})
for key, meta in art.items():
    p = ROOT + "/" + meta["path"]
    if not os.path.exists(p):
        fail(f"工件缺失 {meta['path']}")
        continue
    h = hashlib.sha256(open(p, "rb").read()).hexdigest()
    if h != meta["sha256"]:
        fail(f"工件 SHA 不符 {meta['path']}: {h} != {meta['sha256']}")
    if os.path.getsize(p) != meta["size"]:
        fail(f"工件大小不符 {meta['path']}")
if cross.get("sha_match_count") != 58:
    fail(f"58 记录 SHA 对照数 {cross.get('sha_match_count')} != 58")
if not cross.get("t1_alt0_sum_equals_entry1_start"):
    fail("T1 alt 自洽检查失败")

# ---------- 汇总 ----------
print(f"rows={len(rows)}  relations={len(rels)}  graphs={len(g)}  "
      f"◆={conf.count('◆')} ◇={conf.count('◇')} ○={conf.count('○')}  "
      f"◆占比={conf.count('◆')*100.0/max(1,len(conf)):.1f}%")
print(f"WF 分布: " + ", ".join(f"{w}={sum(1 for r in rows if r['workflow']==w)}" for w in sorted(WF)))
if warns:
    print(f"\nWARN {len(warns)}:")
    for w in warns:
        print("  -", w)
if fails:
    print(f"\nFAIL {len(fails)}:")
    for m in fails:
        print("  ✗", m)
    sys.exit(1)
print("\nQA PASS：rows.csv / relations.csv / graph.json / evidence 全部通过")
