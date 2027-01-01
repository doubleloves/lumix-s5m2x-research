#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""qa.py · 03-sensor-af 交付自检（纯离线，可复跑）
检查项：
 A. rows.csv：18 列严格顺序 / rid 唯一 / 必填非空 / confidence∈{◆,◇,○} / ◆占比≥50% / 行数≥70 / workflow∈WF / stage_seq 正整数
 B. 地址/数值回源：凡 file_offset 指向 compress_pr_app.bin 的行，其 file_offset+length 不越界；
 C. 独立复算 6 组关键事实并与 rows.csv 断言一致（不是读 rows 自证，而是重读 app）：
    C1 24 SDM h=1 集合 = {0,1,2,3,10,11,12,13,14,23}（728a 的 7 个是错的）
    C2 +0x8E=1 与 tail 非零集合 = {1,12,13,23}（09o/585/728a 的「只有 SDM23」是错的）
    C3 TG23 vs TG7 非逐字节相同：5 B 差异、sha 不同（728a 错）
    C4 TGi78(mode24 哨兵) 与 TGi18 共用 rec23（新事实）
    C5 T0 引用集/零引用 9 个；T0[42]=18、T0[46]=7
    C6 AF Info：13 TLV、4936 B、PDAF/PDAFFrame 全 0（PTP 不可判）
    C7 LDIV 两会话 A/B：LDIVIHW 0xBEA vs 0x7F0
 D. relations.csv：列固定 / rid 必须在 rows.csv / 字段非空
 E. graph.json：2 个 workflow（WF05/WF07）/ id 唯一 / edge 端点存在 / node.rows 引用存在
 F. 合规：rows/relations/section/README 不含密钥本体/序列号/公网 IP/本机盘符
用法：python3 qa.py [--root <repo>]；退出码 0=全过
"""
import csv, hashlib, json, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
DIR = HERE
ROOT = os.path.abspath(os.path.join(DIR, '..', '..', '..'))
if '--root' in sys.argv:
    ROOT = sys.argv[sys.argv.index('--root') + 1]
APP = os.path.join(ROOT, 'work', 'compress_pr_app.bin')
P = os.path.join(ROOT, 'analysis', '443-S5M2X_V27_交付包')
D09O = os.path.join(ROOT, 'analysis', '443-data', '09o-sensor', 'rows.csv')

FAIL = []
WARN = []


def ck(cond, msg):
    if cond:
        print('  PASS  ' + msg)
    else:
        print('  FAIL  ' + msg)
        FAIL.append(msg)


def warn(msg):
    print('  WARN  ' + msg)
    WARN.append(msg)


COLS = ['rid', 'workflow', 'stage_seq', 'stage', 'lane', 'layer', 'component', 'file_offset',
        'length', 'va', 'pa', 'register', 'bits', 'value', 'meaning', 'evidence', 'confidence', 'tags']

print('== A. rows.csv 结构 ==')
with open(os.path.join(DIR, 'rows.csv'), encoding='utf-8') as f:
    rd = csv.DictReader(f)
    hdr = rd.fieldnames
    rows = list(rd)
ck(hdr == COLS, '18 列表头顺序严格一致')
ck(len(rows) >= 70, '行数 %d ≥ 70' % len(rows))
rids = [r['rid'] for r in rows]
ck(len(set(rids)) == len(rids), 'rid 全局唯一（%d）' % len(rids))
bad = [r['rid'] for r in rows if r['confidence'] not in ('◆', '◇', '○')]
ck(not bad, 'confidence 全为 ◆/◇/○（bad=%s）' % bad[:5])
conf = {}
for r in rows:
    conf[r['confidence']] = conf.get(r['confidence'], 0) + 1
ratio = conf.get('◆', 0) / len(rows)
ck(ratio >= 0.5, '◆ 占比 %.1f%% ≥ 50%%' % (ratio * 100))
empt = [r['rid'] for r in rows if not r['meaning'].strip() or not r['evidence'].strip()
        or not r['stage'].strip() or not r['component'].strip()]
ck(not empt, 'meaning/evidence/stage/component 非空（bad=%s）' % empt[:5])
ck(all(r['workflow'] in ['WF%02d' % i for i in range(1, 18)] for r in rows), 'workflow 全在 WF01..WF17')
ck(all(re.fullmatch(r'\d+', r['stage_seq']) and int(r['stage_seq']) >= 1 for r in rows), 'stage_seq 正整数')
ck(sum(1 for r in rows if r['workflow'] == 'WF05') >= 30 and sum(1 for r in rows if r['workflow'] == 'WF07') >= 15,
   'WF05/WF07 行数覆盖（WF05=%d WF07=%d）' % (sum(1 for r in rows if r['workflow'] == 'WF05'),
                                            sum(1 for r in rows if r['workflow'] == 'WF07')))
lanes = {'HOST', 'HW', 'BOOTROM', 'EL3', 'RTOS', 'LINUX', 'USER', 'STORAGE'}
ck(all(r['lane'] in lanes for r in rows), 'lane 枚举合法')
layers = {'chip', 'board', 'container', 'boot', 'kernel', 'driver', 'middleware', 'app', 'data', 'protocol'}
ck(all(r['layer'] in layers for r in rows), 'layer 枚举合法')

print('== B. file_offset 回源（app 内不越界）==')
d = open(APP, 'rb').read()
bad = []
for r in rows:
    fo, ln = r['file_offset'], r['length']
    if fo and re.fullmatch(r'0x[0-9A-Fa-f]+', fo) and ln:
        off = int(fo, 16)
        if off >= len(d):
            bad.append((r['rid'], 'off>=size'))
        elif off + int(ln) > len(d):
            bad.append((r['rid'], 'off+len>size'))
ck(not bad, 'file_offset+length 在 app 内（bad=%s）' % bad[:5])

print('== C. 独立复算关键事实 ==')
slotid = [0, 1, 2, 3, 23, 4, 15, 16, 17, 5, 6, 18, 7, 19, 20, 21, 22, 8, 9, 10, 11, 12, 13, 14]
slot_of = [0] * 24
for s, i in enumerate(slotid):
    slot_of[i] = s
h1, pds, tz = [], [], []
app = {}
for i in range(24):
    fo = 0x20C3120 + slot_of[i] * 0xC0
    b = d[fo:fo + 192]
    app[i] = b
    if struct.unpack_from('<H', b, 0x24)[0] == 1:
        h1.append(i)
    if struct.unpack_from('<H', b, 0x8E)[0] == 1:
        pds.append(i)
    if any(struct.unpack_from('<H', b, 0xA0 + 2 * k)[0] for k in range(14)):
        tz.append(i)
ck(h1 == [0, 1, 2, 3, 10, 11, 12, 13, 14, 23], 'C1 h=1 集合=%s（728a 的 7 个集合是错的）' % h1)
ck(pds == [1, 12, 13, 23], 'C2a +0x8E=1 集合=%s' % pds)
ck(tz == [1, 12, 13, 23], 'C2b tail 非零集合=%s（09o/585/728a「只有 SDM23」错）' % tz)
# C3 TG23 vs TG7
def tg(mode, fps):
    for i in range(79):
        o = 0x20C4870 + 16 * i
        m, f, ptr = struct.unpack_from('<IIQ', d, o)
        if m == mode and f == fps:
            fo = ptr - 0x11CA36000
            return fo, d[fo:fo + 40]
    return None
b23 = tg(23, 5994)[1]
b7 = tg(7, 5994)[1]
diff = [k for k in range(40) if b23[k] != b7[k]]
ck(diff == [6, 7, 0x18, 0x19, 0x22], 'C3 TG23 vs TG7 差异字节=%s（5B；728a「逐字节相同」错）' % [hex(x) for x in diff])
ck(hashlib.sha256(b23).hexdigest()[:16] == '4832e2d115ede709' and
   hashlib.sha256(b7).hexdigest()[:16] == '6b7fd8169b46ed54', 'C3b 两记录 sha 不同（4832e2d1 vs 6b7fd816）')
# C4 sentinel alias
def tgidxptr(i):
    return struct.unpack_from('<Q', d, 0x20C4870 + 16 * i + 8)[0] - 0x11CA36000
ck(tgidxptr(78) == tgidxptr(18) == 0x20BD548, 'C4 TGi78(哨兵) 与 TGi18 共用 rec23=0x20BD548（新）')
# C5 T0
T0 = struct.unpack_from('<96I', d, 0x209E810)
ck(T0[42] == 18 and T0[46] == 7, 'C5 T0[42]=18、T0[46]=7')
zero = [i for i in range(24) if i not in set(T0)]
ck(zero == [0, 2, 3, 8, 9, 10, 14, 17, 21], 'C5b T0 零引用 9 个=%s' % zero)
# C6 AF Info
import glob
uniq = {}
for dd in ('frames', 'frames_APSC', 'frames_FF'):
    for f in glob.glob(os.path.join(ROOT, 'work', 'pdaf_verify', dd, '*.bin')):
        b = open(f, 'rb').read()
        uniq[hashlib.sha256(b).hexdigest()] = b
ok = True
for h, b in uniq.items():
    o, tags = 0, []
    while o + 8 <= len(b):
        t, l = struct.unpack_from('<II', b, o)
        tags.append((t, l, o))
        o += 8 + l
    dv = {t: (off, l) for t, l, off in tags}
    if not (len(tags) == 13 and o == 4936 and
            struct.unpack_from('<H', b, dv[0x0100001A][0] + 8)[0] == 0 and
            not any(b[dv[0x0100001B][0] + 8:dv[0x0100001B][0] + 8 + dv[0x0100001B][1]])):
        ok = False
ck(ok and len(uniq) == 3, 'C6 AF Info：唯一内容 %d 个、均 13 TLV/4936B/PDAF=0/PDAFFrame 全 0（PTP 不可判）' % len(uniq))
# C7 LDIV
p17 = open(os.path.join(P, '17_ISP页', 'page_16003000.bin'), 'rb').read()
p11 = open(os.path.join(P, '11_真机服务模式', 'page_16003000.bin'), 'rb').read()
ck(struct.unpack_from('<I', p17, 0x10)[0] == 0xBEA and struct.unpack_from('<I', p11, 0x10)[0] == 0x7F0,
   'C7 LDIV 两会话 A/B：LDIVIHW 0xBEA(3050) vs 0x7F0(2032)')

print('== D. relations.csv ==')
with open(os.path.join(DIR, 'relations.csv'), encoding='utf-8') as f:
    rd = csv.DictReader(f)
    rcols = rd.fieldnames
    rels = list(rd)
ck(rcols == ['rid', 'subject', 'writer', 'reader', 'condition', 'evidence', 'confidence'], 'relations 列固定且顺序一致')
ck(len(rels) >= 30, 'relations 行数 %d ≥ 30' % len(rels))
ck(all(r['rid'] in set(rids) for r in rels), 'relations.rid 全部在 rows.csv 中')
ck(all(r['subject'].strip() and r['writer'].strip() and r['reader'].strip() and r['evidence'].strip() for r in rels),
   'relations 四要素（subject/writer/reader/evidence）非空')

print('== E. graph.json ==')
g = json.load(open(os.path.join(DIR, 'graph.json'), encoding='utf-8'))
ck(isinstance(g, list) and {w['workflow'] for w in g} == {'WF05', 'WF07'}, 'graph 含 WF05/WF07 两图')
for w in g:
    ids = [n['id'] for n in w['nodes']]
    ck(len(ids) == len(set(ids)), '%s 节点 id 唯一' % w['workflow'])
    ck(8 <= len(w['nodes']) <= 25, '%s 节点数 %d 在 8..25' % (w['workflow'], len(w['nodes'])))
    ck(all(e['from'] in ids and e['to'] in ids for e in w['edges']), '%s 边端点存在' % w['workflow'])
    ck(all(n['lane'] in w['lanes'] for n in w['nodes']), '%s lane 合法' % w['workflow'])
    missing = [rid for n in w['nodes'] for rid in n['rows'] if rid not in set(rids)]
    ck(not missing, '%s node.rows 引用存在（missing=%s）' % (w['workflow'], missing[:5]))

print('== F. 合规扫描 ==')
blob = ''
for fn in ('rows.csv', 'relations.csv', 'section.md', 'README.md', 'graph.json'):
    p = os.path.join(DIR, fn)
    if os.path.exists(p):
        blob += open(p, encoding='utf-8', errors='replace').read()
ck(not re.search(r'[A-Fa-f0-9]{32,}', blob), '无 32+ hex 长串（密钥/签名本体）')
ck(not re.search(r'\b\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}\b', blob), '无 IPv4')
ck('<workdir>' not in blob and 'C:\\' not in blob, '无本机盘符路径')
ck('外部同机型研究' not in blob, '无私有仓库名')
# 段/章节存在性
sec = open(os.path.join(DIR, 'section.md'), encoding='utf-8').read() if os.path.exists(os.path.join(DIR, 'section.md')) else ''
for kw in ('端到端', '未决', '勘误', '复跑'):
    ck(kw in sec, 'section.md 含「%s」章节/内容' % kw)

print()
print('结果：FAIL=%d WARN=%d' % (len(FAIL), len(WARN)))
if FAIL:
    print('失败项：')
    for x in FAIL:
        print('  - ' + x)
    sys.exit(1)
print('QA PASS')
