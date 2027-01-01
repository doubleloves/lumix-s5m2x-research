#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""04-isp / qa.py — 交付自检（纯离线只读）
检查：rows.csv 18 列/rid 唯一/必填/枚举/◆ 占比/地址格式/证据存在；
relations.csv 列与引用；graph.json 结构；section.md 必需小节；evidence 完整性。
不通过网络/相机/QEMU，不修改任何文件。
"""
import csv, json, os, re, sys

ROOT = '<workspace>'
D = os.path.join(ROOT, 'analysis/443-deep-data/04-isp')
EV = os.path.join(D, 'evidence')
ok = 0; fail = 0
def chk(cond, msg):
    global ok, fail
    if cond:
        ok += 1; print('PASS  ' + msg)
    else:
        fail += 1; print('FAIL  ' + msg)

FIELDS = ['rid', 'workflow', 'stage_seq', 'stage', 'lane', 'layer', 'component', 'file_offset',
          'length', 'va', 'pa', 'register', 'bits', 'value', 'meaning', 'evidence', 'confidence', 'tags']
WF = {'WF%02d' % i for i in range(1, 18)}
LANES = {'HOST', 'HW', 'BOOTROM', 'EL3', 'RTOS', 'LINUX', 'USER', 'STORAGE'}
LAYERS = {'chip', 'board', 'container', 'boot', 'kernel', 'driver', 'middleware', 'app', 'data', 'protocol'}
CONF = {'◆', '◇', '○'}

# ---------- rows.csv ----------
rows = []
rp = os.path.join(D, 'rows.csv')
chk(os.path.exists(rp), 'rows.csv 存在')
with open(rp, encoding='utf-8-sig', newline='') as f:
    rd = csv.reader(f)
    header = next(rd)
    for line in rd:
        rows.append(line)
chk(header == FIELDS, 'rows.csv 18 列表头顺序完全一致')
chk(len(rows) >= 70, 'rows 行数 ≥70（实际 %d）' % len(rows))
bad_len = [r[0] for r in rows if len(r) != 18]
chk(not bad_len, '每行 18 列（坏行 %s）' % (bad_len[:5] if bad_len else '无'))
dicts = [dict(zip(FIELDS, r)) for r in rows]
rids = [d['rid'] for d in dicts]
chk(len(rids) == len(set(rids)), 'rid 唯一（重复 %s）' % (len(rids) - len(set(rids))))
chk(all(re.match(r'^(BASE|BOOT|HW|SEN|ISP|AF|MED|IO|SW|QA)-\d{4}$', x) for x in rids), 'rid 前缀/4 位编号合规')
chk(all(d['workflow'] in WF for d in dicts), 'workflow 枚举合规')
chk(all(d['lane'] in LANES for d in dicts), 'lane 枚举合规')
chk(all(d['layer'] in LAYERS for d in dicts), 'layer 枚举合规')
chk(all(d['meaning'].strip() for d in dicts), 'meaning 非空')
chk(all(d['evidence'].strip() for d in dicts), 'evidence 非空')
chk(all(d['confidence'] in CONF for d in dicts), 'confidence ∈ {◆,◇,○}')
from collections import Counter
cc = Counter(d['confidence'] for d in dicts)
ratio = cc['◆'] / len(dicts)
chk(ratio >= 0.50, '◆ 占比 ≥50%%（实际 %.1f%%，◆%d/◇%d/○%d）' % (100 * ratio, cc['◆'], cc['◇'], cc['○']))
# 地址格式
hexre = re.compile(r'^0x[0-9A-Fa-f_]+$')
bad_addr = [d['rid'] for d in dicts if d['file_offset'] and not hexre.match(d['file_offset'])]
chk(not bad_addr, 'file_offset 均为 hex（坏 %s）' % bad_addr[:5])
bad_va = [d['rid'] for d in dicts if d['va'] and not hexre.match(d['va'])]
chk(not bad_va, 'va 均为 hex（坏 %s）' % bad_va[:5])
# 证据文件存在性（evidence 里引用 analysis/.../evidence/xxx 或其它相对路径）
missing = []
for d in dicts:
    for m in re.finditer(r'(?:analysis|work)/[^\s；;、,)）]+', d['evidence']):
        p = os.path.join(ROOT, m.group(0).rstrip('。，'))
        if not os.path.exists(p):
            missing.append((d['rid'], m.group(0)))
chk(not missing, 'evidence 引用的本地路径存在（缺 %s）' % missing[:5])
# stage_seq 为正整数
chk(all(d['stage_seq'].strip().isdigit() and int(d['stage_seq']) >= 1 for d in dicts), 'stage_seq 为正整数')

# ---------- relations.csv ----------
relp = os.path.join(D, 'relations.csv')
chk(os.path.exists(relp), 'relations.csv 存在')
RF = ['rid', 'subject', 'writer', 'reader', 'condition', 'evidence', 'confidence']
with open(relp, encoding='utf-8-sig', newline='') as f:
    rr = csv.reader(f); rh = next(rr); rels = [dict(zip(RF, x)) for x in rr if len(x) == 7]
chk(rh == RF, 'relations 7 列固定')
chk(len(rels) >= 20, 'relations ≥20 条（实际 %d）' % len(rels))
chk(all(r['subject'].strip() and r['writer'].strip() and r['reader'].strip() for r in rels),
    'relations subject/writer/reader 非空')
chk(all(r['confidence'] in CONF for r in rels), 'relations confidence 枚举合规')
rel_rid_dup = [k for k, v in Counter(r['rid'] for r in rels).items()]
chk(len(rel_rid_dup) == len(set(rel_rid_dup)), 'relations rid 可重复（同 rid 多行合法）')

# ---------- graph.json ----------
gp = os.path.join(D, 'graph.json')
chk(os.path.exists(gp), 'graph.json 存在')
gj = json.load(open(gp, encoding='utf-8'))
chk(isinstance(gj, list) and len(gj) >= 2, 'graph.json 为数组且含 ≥2 图')
wfs = {g['workflow'] for g in gj}
chk(wfs == {'WF06', 'WF08'}, 'graph 覆盖 WF06/WF08（实际 %s）' % wfs)
for g in gj:
    ids = {n['id'] for n in g['nodes']}
    chk(8 <= len(g['nodes']) <= 25, '%s 节点 8–25（%d）' % (g['workflow'], len(g['nodes'])))
    chk(len(ids) == len(g['nodes']), '%s 节点 id 唯一' % g['workflow'])
    chk(all(n['lane'] in g['lanes'] for n in g['nodes']), '%s 节点 lane 在 lanes 内' % g['workflow'])
    bad_edges = [e for e in g['edges'] if e['from'] not in ids or e['to'] not in ids]
    chk(not bad_edges, '%s 边两端节点存在' % g['workflow'])
    chk(all(n['kind'] in {'hw', 'cpu', 'fw', 'data', 'proto', 'human'} for n in g['nodes']), '%s kind 枚举' % g['workflow'])

# ---------- section.md ----------
sp = os.path.join(D, 'section.md')
chk(os.path.exists(sp), 'section.md 存在')
sec = open(sp, encoding='utf-8').read()
for k in ['## 1. ISP 块图', '## 2. B2B 966', '## 3. R2Y 1439', '## 5. CNR / 3DNR',
          '## 7. WF08 拍照链', '## 9. 与 443 旧勘误交叉复核', '## 10. 未决清单', '## 11. 复现']:
    chk(k in sec, 'section 含小节 %s' % k)
chk('## 8. 旧包' in sec, 'section 含旧包 ○ 升级台账')

# ---------- evidence ----------
chk(os.path.isdir(EV), 'evidence/ 目录存在')
need = ['addr_formula.txt', 'isp_blocks.csv', 'isp_b2b_ledger.csv', 'isp_regcov_b2b.csv',
        'b2b_uncovered.txt', 'r2y_groups.csv', 'mc_tables_identity.csv', 'gm_records.csv',
        'photostyle_cc.csv', 'rcg_table.csv', 'cnr_normal_vlog.csv', 'nr_blocks_13ver.csv',
        'nr_windows.csv', 'eep_checks.txt', 'r2y_eep_tables.csv', 'ltm_eep_nodes.csv',
        'jpeg_ifd.csv', 'rw2_tags.csv', 'makernote197.csv', 'exif_template.csv',
        'photo_checks.txt', 'wf06_wf08_open_upgrades.csv', 'SHA256SUMS.txt']
miss = [n for n in need if not os.path.exists(os.path.join(EV, n))]
chk(not miss, 'evidence 必需工件齐全（缺 %s）' % miss)
# SHA256SUMS 校验
import hashlib
sums = os.path.join(EV, 'SHA256SUMS.txt')
bad_sha = []
for line in open(sums, encoding='utf-8'):
    if not line.strip(): continue
    h, name = line.split()
    p = os.path.join(EV, name)
    if not os.path.exists(p) or hashlib.sha256(open(p, 'rb').read()).hexdigest() != h:
        bad_sha.append(name)
chk(not bad_sha, 'SHA256SUMS 全部匹配（坏 %s）' % bad_sha[:5])

# ---------- 汇总 ----------
print('\n== 汇总 ==')
print('rows=%d %s' % (len(rows), dict(cc)))
print('relations=%d' % len(rels))
print('QA: %d PASS / %d FAIL' % (ok, fail))
sys.exit(1 if fail else 0)
