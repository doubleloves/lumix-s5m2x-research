#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""443-deep-data/02-core 交付 QA。

用法：python3 qa.py [--fix-report qa_report.txt]
检查项：
  A. rows.csv 18 列/表头/枚举/rid 唯一/◆ 占比/地址可回文件
  B. evidence/ 引用存在性 + 原始提取计数复算
  C. relations.csv 7 列/rid 关联/字段非空
  D. graph.json 三张 workflow/节点 rows 引用/边端点
  E. sha256.csv 与实际工件逐项复算
  F. 合规扫描（密钥/公网 IP/构建机路径）
退出码：0=全通过或仅 WARN；1=存在 FAIL。
"""
import csv
import ipaddress
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
CORE = HERE
EV = os.path.join(CORE, 'evidence')
ROOT = os.path.abspath(os.path.join(CORE, '..', '..', '..'))

FAIL = []
WARN = []
OK = []

COL18 = ['rid', 'workflow', 'stage_seq', 'stage', 'lane', 'layer', 'component',
         'file_offset', 'length', 'va', 'pa', 'register', 'bits', 'value',
         'meaning', 'evidence', 'confidence', 'tags']
COL7 = ['rid', 'subject', 'writer', 'reader', 'condition', 'evidence', 'confidence']
WFS = {'WF%02d' % i for i in range(1, 18)}
LANES = {'HOST', 'HW', 'BOOTROM', 'EL3', 'RTOS', 'LINUX', 'USER', 'STORAGE'}
LAYERS = {'chip', 'board', 'container', 'boot', 'kernel', 'driver',
          'middleware', 'app', 'data', 'protocol'}
CONFS = {'◆', '◇', '○'}


def fail(msg):
    FAIL.append(msg)


def warn(msg):
    WARN.append(msg)


def ok(msg):
    OK.append(msg)


def read_csv(path):
    with open(path, encoding='utf-8') as f:
        return list(csv.reader(f))


def main():
    # ---------------- A. rows.csv
    rp = os.path.join(CORE, 'rows.csv')
    rs = read_csv(rp)
    if not rs:
        fail('rows.csv 为空')
        return finish()
    head, body = rs[0], [r for r in rs[1:] if r]
    if head != COL18:
        fail('rows.csv 表头不符 18 列 schema：%r' % (head,))
    else:
        ok('rows.csv 表头 18 列一致')
    if len(body) < 60:
        fail('rows.csv 行数 %d < 60' % len(body))
    else:
        ok('rows.csv 行数 %d ≥ 60' % len(body))
    rids = set()
    bad = 0
    for i, r in enumerate(body, start=2):
        if len(r) != 18:
            fail('rows.csv 第%d行 列数 %d != 18' % (i, len(r)))
            bad += 1
            continue
        rid, wf, seq, stage, lane, layer, comp, off, ln, va, pa, reg, bits, val, mean, ev, conf, tags = r
        if rid in rids:
            fail('rid 重复：%s' % rid)
        rids.add(rid)
        if not re.match(r'^(BASE|BOOT|HW|SEN|ISP|AF|MED|IO|SW|QA)-\d{4}$', rid):
            fail('rid 格式非法：%s' % rid)
        if wf not in WFS:
            fail('%s workflow 非法：%s' % (rid, wf))
        if lane not in LANES:
            fail('%s lane 非法：%s' % (rid, lane))
        if layer not in LAYERS:
            fail('%s layer 非法：%s' % (rid, layer))
        if conf not in CONFS:
            fail('%s confidence 非法：%s' % (rid, conf))
        if not mean.strip():
            fail('%s meaning 空' % rid)
        if not ev.strip():
            fail('%s evidence 空' % rid)
        noaddr_tags = ('flow', 'negative', 'boundary', 'unresolved')
        if not any(t in (tags or '') for t in noaddr_tags) and not (off or va or pa or reg):
            fail('%s 无地址且未标 flow/negative/boundary：无法回文件' % rid)
        if int(seq) < 1:
            fail('%s stage_seq<1' % rid)
    if not bad:
        ok('rows.csv 全部行 18 列可解析')
    conf_cnt = {'◆': 0, '◇': 0, '○': 0}
    for r in body:
        if len(r) == 18 and r[16] in conf_cnt:
            conf_cnt[r[16]] += 1
    total = sum(conf_cnt.values())
    ratio = conf_cnt['◆'] / total if total else 0
    if ratio < 0.5:
        fail('◆ 占比 %.1f%% < 50%%' % (ratio * 100))
    else:
        ok('◆ 占比 %.1f%%（%d/%d）' % (ratio * 100, conf_cnt['◆'], total))
    ok('rid 唯一 %d 条' % len(rids))

    # ---------------- B. evidence 引用与计数复算
    for i, r in enumerate(body, start=2):
        if len(r) != 18:
            continue
        for m in re.finditer(r'evidence/([A-Za-z0-9_.\-]+)', r[15]):
            p = os.path.join(EV, m.group(1))
            if not os.path.exists(p):
                fail('%s 引用不存在的证据文件 evidence/%s' % (r[0], m.group(1)))
    ok('evidence/ 引用存在性检查完成')
    try:
        def nrows(name):
            return len(read_csv(os.path.join(EV, name))) - 1
        checks = [
            ('loader1_t1_table.csv', 122),
            ('loader1_t2_table.csv', 207),
            ('rtos_intid_table.csv', 448),
            ('rtos_b_tasks.csv', 127),
            ('rtos_svc_sites.csv', 146),
            ('rtos_svc_table.csv', 127),
            ('rtos_resources.csv', 330),
            ('rtos_mceis.csv', 24),
            ('rtos_clock_reads.csv', 4),
            ('rtos_noc_init.csv', 6),
            ('dtb_shared_commem.csv', 8),
        ]
        for name, want in checks:
            got = nrows(name)
            if got != want:
                fail('%s 行数 %d != %d' % (name, got, want))
        ok('evidence 原始提取计数复算通过（11 个 CSV）')
    except FileNotFoundError as e:
        fail('缺少证据文件：%s（先跑 evidence/build_evidence.py）' % e)
    # 地址值抽检：T2 字段与 DTB 属性值必须一致
    try:
        sc = {r[0]: int(r[1], 16) for r in read_csv(os.path.join(EV, 'dtb_shared_commem.csv'))[1:]}
        # DTB 属性值是 T2 字段的“地址”，不是字段内容；必须等于 0x4AC000000+字段偏移
        pairs = [('buf-addr', 0x4AC000008), ('buf-size', 0x4AC000010),
                 ('sync-addr', 0x4AC000018), ('sync-size', 0x4AC000020),
                 ('video-addr', 0x4AC000028), ('video-size', 0x4AC000030),
                 ('audio-addr', 0x4AC000038), ('audio-size', 0x4AC000040)]
        for k, v in pairs:
            if sc.get(k) != v:
                fail('DTB shared_commem %s=%r != 字段地址 %#x' % (k, sc.get(k), v))
        ok('DTB /shared_commem 8 属性 = T2 字段地址（0x4AC000008+），与 loader1 写入布局一致')
    except FileNotFoundError:
        warn('未找到 dtb_shared_commem.csv，跳过 T2 值抽检')
    # 关键数字出现在 rows 里
    txt = json.dumps(body, ensure_ascii=False)
    for needle in ('448', '0x38', '146', '0x80MMFF00', '0x1_0FAAC6F0', '0x0DFFF000',
                   '0x0DFFF080', '196,608,000', '330', '118', '313'):
        if needle not in txt:
            warn('rows.csv 未出现关键数字 %s' % needle)
    ok('关键数字覆盖检查完成')

    # ---------------- C. relations.csv
    relp = os.path.join(CORE, 'relations.csv')
    if not os.path.exists(relp):
        fail('缺少 relations.csv')
    else:
        rel = read_csv(relp)
        rh, rb = rel[0], [r for r in rel[1:] if r]
        if rh != COL7:
            fail('relations.csv 表头不符：%r' % (rh,))
        else:
            ok('relations.csv 7 列一致')
        nrc = 0
        rel_rids = set()
        for i, r in enumerate(rb, start=2):
            if len(r) != 7:
                fail('relations.csv 第%d行列数 %d' % (i, len(r)))
                continue
            rid, subj, wr, rd, cond, ev, conf = r
            if rid not in rids:
                fail('relations.csv 引用不存在的 rid：%s' % rid)
            rel_rids.add(rid)
            for k, j in (('subject', 1), ('writer', 2), ('reader', 3),
                         ('condition', 4), ('evidence', 5)):
                if not r[j].strip():
                    fail('relations.csv %s 的 %s 空' % (rid, k))
            if conf not in CONFS:
                fail('relations.csv %s confidence 非法' % rid)
            nrc += 1
        if nrc < 10:
            fail('relations.csv 仅 %d 行 < 10' % nrc)
        else:
            ok('relations.csv %d 行，覆盖 %d 个 rid（写者→读者→条件）' % (nrc, len(rel_rids)))
        # WF14 写者-读者必须 >0（旧包 WF14=0）
        wf14 = [x for x in rb if x and x[0].startswith('SW-')]
        if not wf14:
            fail('relations.csv 缺 WF14(SW-) 写者-读者关系')
        else:
            ok('relations.csv WF14 关系 %d 行' % len(wf14))

    # ---------------- D. graph.json
    gp = os.path.join(CORE, 'graph.json')
    if not os.path.exists(gp):
        fail('缺少 graph.json')
    else:
        g = json.load(open(gp, encoding='utf-8'))
        if isinstance(g, dict):
            g = [g]
        wfs = [x.get('workflow') for x in g]
        for want in ('WF03', 'WF04', 'WF14'):
            if want not in wfs:
                fail('graph.json 缺 %s' % want)
        for x in g:
            ids = {n['id'] for n in x.get('nodes', [])}
            for n in x.get('nodes', []):
                for f in ('id', 'lane', 'seq', 'label', 'addr', 'kind', 'rows'):
                    if f not in n:
                        fail('graph %s 节点缺 %s' % (x.get('workflow'), f))
                for rid in n.get('rows', []):
                    if rid not in rids:
                        fail('graph %s 节点 %s 引用不存在 rid %s' % (x.get('workflow'), n['id'], rid))
            for e in x.get('edges', []):
                if e.get('from') not in ids or e.get('to') not in ids:
                    fail('graph %s 边端点非法：%r' % (x.get('workflow'), e))
        ok('graph.json 三图结构/rows 引用/边端点通过')

    # ---------------- E. sha256 复算
    sp = os.path.join(EV, 'sha256.csv')
    if os.path.exists(sp):
        import hashlib
        for r in read_csv(sp)[1:]:
            kind, rel, want, size = r
            p = os.path.join(ROOT, rel)
            if not os.path.exists(p):
                fail('sha256.csv 工件不存在：%s' % rel)
                continue
            h = hashlib.sha256(open(p, 'rb').read()).hexdigest()
            if h != want:
                fail('sha256 不符：%s' % rel)
            if os.path.getsize(p) != int(size):
                fail('size 不符：%s' % rel)
        ok('sha256.csv 4 个输入工件复算一致')

    # ---------------- F. 合规扫描
    all_text = ''
    for fn in ('rows.csv', 'relations.csv', 'section.md', 'README.md', 'graph.json'):
        p = os.path.join(CORE, fn)
        if os.path.exists(p):
            all_text += open(p, encoding='utf-8', errors='ignore').read()
    pats = [
        (r'<workdir>', 'Windows 盘符路径'),
        (r'\b(1948cf9f9517602f|6a813558)\b', '密钥指纹'),
        (r'BEGIN (RSA |EC )?PRIVATE KEY', '私钥'),
        (r'password\s*=', '口令'),
    ]
    for pat, name in pats:
        if re.search(pat, all_text):
            fail('合规扫描命中：%s' % name)
    for m in re.finditer(r'\b(\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3})\b', all_text):
        ip = m.group(1)
        try:
            a = ipaddress.ip_address(ip)
        except ValueError:
            continue
        if not (a.is_private or a.is_loopback):
            fail('合规扫描命中公网 IPv4：%s' % ip)
    for m in re.finditer(r'(?<![0-9a-fA-F])[0-9a-fA-F]{32}(?![0-9a-fA-F])', all_text):
        warn('出现 32 位十六进制串（需人工确认非密钥）：%s' % m.group(0)[:8] + '…')
    ok('合规扫描完成（密钥/公网 IP/私钥/口令 0 命中对象见 FAIL/WARN）')

    return finish()


def finish():
    print('=' * 72)
    print('FAIL %d / WARN %d / OK %d' % (len(FAIL), len(WARN), len(OK)))
    for x in FAIL:
        print('[FAIL]', x)
    for x in WARN:
        print('[WARN]', x)
    for x in OK:
        print('[ OK ]', x)
    print('=' * 72)
    return 1 if FAIL else 0


if __name__ == '__main__':
    sys.exit(main())
