#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""qa.py — 05-media 交付物质量门（纯离线）。

检查：
 A. rows.csv：18 列固定表头、≥70 行、rid 唯一且前缀 MED-、workflow∈枚举、confidence∈{◆,◇,○}、
    meaning/evidence 非空、◆ 占比 ≥50%、非 flow 行至少有 file/va/pa/register 之一、无未转义英文逗号列数错位。
 B. relations.csv：7 列固定表头、rid 存在、writer/reader/evidence 非空。
 C. graph.json：恰好 WF09/WF10/WF11 三图；每图 8–25 节点；lane 在 lanes 内；edges 只连存在节点；
    rows 引用的 rid 都存在。
 D. evidence/：MANIFEST.sha256 逐文件校验；所有 evidence 中以
    analysis/443-deep-data/05-media/evidence/ 开头的路径存在。
 E. 合规：不出现 64 位 hex 密钥式串、公网 IPv4、本机盘符 <workdir>、构建机用户名。

退出码 0=PASS；非 0=FAIL（逐项打印）。
"""
import csv
import hashlib
import json
import re
import sys
from pathlib import Path

OUT = Path(__file__).resolve().parent
EVID = OUT / 'evidence'
FAIL = []
OK = []


def ok(msg):
    OK.append(msg)


def bad(msg):
    FAIL.append(msg)


def main():
    # ---------- A rows.csv ----------
    COLS = ['rid', 'workflow', 'stage_seq', 'stage', 'lane', 'layer', 'component', 'file_offset',
            'length', 'va', 'pa', 'register', 'bits', 'value', 'meaning',
            'evidence', 'confidence', 'tags']
    rows = []
    with open(OUT / 'rows.csv', encoding='utf-8') as f:
        rd = csv.reader(f)
        header = next(rd)
        if header != COLS:
            bad('rows.csv 表头不是 18 列 schema: %r' % header)
        for ln, r in enumerate(rd, start=2):
            if len(r) != 18:
                bad('rows.csv 第 %d 行列数=%d' % (ln, len(r)))
                continue
            rows.append(r)
    ok('rows.csv 解析：%d 行' % len(rows))
    if len(rows) < 70:
        bad('rows.csv 行数 %d < 70' % len(rows))
    rids = [r[0] for r in rows]
    if len(set(rids)) != len(rids):
        bad('rid 不唯一')
    for r in rows:
        rid, wf, conf = r[0], r[1], r[16]
        if not re.match(r'^MED-\d{4}$', rid):
            bad('%s rid 前缀/格式不合规' % rid)
        if wf not in ('WF08', 'WF09', 'WF10', 'WF11'):
            bad('%s workflow=%r 不在枚举' % (rid, wf))
        if conf not in ('◆', '◇', '○'):
            bad('%s confidence=%r' % (rid, conf))
        if not r[14].strip():
            bad('%s meaning 空' % rid)
        if not r[15].strip():
            bad('%s evidence 空' % rid)
        flow = 'flow' in r[17].lower()
        if not flow and not any(r[i].strip() for i in (7, 9, 10, 11)):
            bad('%s 非 flow 行但无 file/va/pa/register' % rid)
    conf_cnt = {}
    for r in rows:
        conf_cnt[r[16]] = conf_cnt.get(r[16], 0) + 1
    ratio = 100.0 * conf_cnt.get('◆', 0) / max(1, len(rows))
    if ratio < 50.0:
        bad('◆ 占比 %.1f%% < 50%%' % ratio)
    else:
        ok('◆ 占比 %.1f%%（%s）' % (ratio, conf_cnt))
    wfs = {}
    for r in rows:
        wfs[r[1]] = wfs.get(r[1], 0) + 1
    for wf in ('WF09', 'WF10', 'WF11'):
        if wfs.get(wf, 0) == 0:
            bad('rows.csv 缺 %s 行' % wf)
    ok('workflow 行数 %s' % wfs)

    # ---------- B relations.csv ----------
    RCOLS = ['rid', 'subject', 'writer', 'reader', 'condition', 'evidence', 'confidence']
    with open(OUT / 'relations.csv', encoding='utf-8') as f:
        rd = csv.reader(f)
        rhead = next(rd)
        rel = list(rd)
    if rhead != RCOLS:
        bad('relations.csv 表头不是 7 列: %r' % rhead)
    for i, r in enumerate(rel, start=2):
        if len(r) != 7:
            bad('relations.csv 第 %d 行列数=%d' % (i, len(r)))
            continue
        if r[0] not in rids:
            bad('relations.csv rid %s 不在 rows.csv' % r[0])
        for j, name in ((2, 'writer'), (3, 'reader'), (5, 'evidence')):
            if not r[j].strip():
                bad('relations.csv 第 %d 行 %s 空' % (i, name))
        if r[6] not in ('◆', '◇', '○'):
            bad('relations.csv 第 %d 行 confidence=%r' % (i, r[6]))
    ok('relations.csv：%d 行，rid 全部存在' % len(rel))

    # ---------- C graph.json ----------
    try:
        graphs = json.loads((OUT / 'graph.json').read_text(encoding='utf-8'))
    except Exception as e:
        bad('graph.json 解析失败: %r' % e)
        graphs = []
    if isinstance(graphs, dict):
        graphs = [graphs]
    gws = [g.get('workflow') for g in graphs]
    for wf in ('WF09', 'WF10', 'WF11'):
        if wf not in gws:
            bad('graph.json 缺 %s' % wf)
    for g in graphs:
        wf = g.get('workflow')
        nodes = g.get('nodes', [])
        edges = g.get('edges', [])
        lanes = set(g.get('lanes', []))
        if not (8 <= len(nodes) <= 25):
            bad('%s 节点数 %d 不在 8–25' % (wf, len(nodes)))
        nid = {}
        for n in nodes:
            if n.get('id') in nid:
                bad('%s 节点 id 重复 %s' % (wf, n.get('id')))
            nid[n.get('id')] = n
            if n.get('lane') not in lanes:
                bad('%s 节点 %s lane 不在 lanes' % (wf, n.get('id')))
            for rid in n.get('rows', []):
                if rid not in rids:
                    bad('%s 节点 %s 引用未知 rid %s' % (wf, n.get('id'), rid))
        for e in edges:
            if e.get('from') not in nid or e.get('to') not in nid:
                bad('%s edge 指向不存在节点 %r' % (wf, e))
        ok('%s 图：%d 节点 / %d 边' % (wf, len(nodes), len(edges)))

    # ---------- D evidence ----------
    man = EVID / 'MANIFEST.sha256'
    if not man.exists():
        bad('evidence/MANIFEST.sha256 缺失')
    else:
        n = 0
        for line in man.read_text(encoding='utf-8').splitlines():
            if not line.strip():
                continue
            sha, name = line.split('  ', 1)
            fp = EVID / name
            if not fp.exists():
                bad('MANIFEST 列出的文件缺失 %s' % name)
                continue
            if hashlib.sha256(fp.read_bytes()).hexdigest() != sha:
                bad('sha256 不符 %s' % name)
            n += 1
        ok('MANIFEST 校验 %d 文件' % n)
    pref = 'analysis/443-deep-data/05-media/evidence/'
    root = OUT.parents[2]  # <workdir>
    checked = 0
    for r in rows:
        ev = r[15]
        for tok in re.findall(r'analysis/443-deep-data/05-media/evidence/[\w./-]+', ev):
            p = root / tok
            if not p.exists():
                bad('%s evidence 路径不存在 %s' % (r[0], tok))
            checked += 1
    ok('rows evidence 路径检查 %d 处' % checked)

    # ---------- E compliance ----------
    blobs = []
    for p in list(OUT.glob('*.md')) + list(OUT.glob('*.csv')) + list(OUT.glob('*.json')) + \
             list(EVID.glob('*.txt')) + list(EVID.glob('*.py')):
        try:
            blobs.append((p.name, p.read_text(encoding='utf-8', errors='replace')))
        except Exception:
            pass
    keypat = re.compile(r'\b[0-9a-fA-F]{64}\b')
    pubip = re.compile(r'\b(?!10\.|192/.168\.|172\.(?:1[6-9]|2[0-9]|3[01])\.)'
                       r'(?:[1-9]\d?|1\d\d|2[0-4]\d|25[0-5])\.(?:\d{1,3}\.){2}(?:\d{1,3})\b')
    for name, txt in blobs:
        if keypat.search(txt):
            # 64 hex 只有 sha256 清单允许
            if name != 'MANIFEST.sha256':
                bad('%s 出现 64 位 hex（疑密钥式串）' % name)
        if pubip.search(txt):
            bad('%s 出现疑似公网 IPv4' % name)
        if '<workdir>' in txt:
            bad('%s 出现本机盘符路径' % name)
        for u in ('<build-user>', '<build-user>', '<build-user>'):
            if u in txt:
                bad('%s 出现构建机用户名 %s' % (name, u))
    ok('合规扫描 %d 文件' % len(blobs))

    # ---------- 汇总 ----------
    print('=== 05-media QA ===')
    for m in OK:
        print('  OK  ', m)
    if FAIL:
        print('--- FAIL ---')
        for m in FAIL:
            print('  FAIL', m)
        print('RESULT: FAIL (%d)' % len(FAIL))
        return 1
    print('RESULT: PASS')
    return 0


if __name__ == '__main__':
    sys.exit(main())
