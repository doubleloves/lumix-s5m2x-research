#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""04-isp / ev_isp_blocks.py  (v2)
纯离线只读复算：ISP 块表、B2B 966 逐寄存器覆盖台账、R2Y 1439 分组、CNR/RSZ 子块统计。
输入只读：analysis/443-data/{25-isp-registers,64-r2y-regs,84-b2b-bits,103-b2b-masks,
          119-b2b-mask2,124-b2b-live-masks}
输出：evidence/isp_blocks.csv / isp_b2b_ledger.csv / isp_regcov_b2b.csv /
      r2y_groups.csv / isp_subblocks.csv / checks_isp.txt
"""
import csv, os, re
from collections import Counter, defaultdict

ROOT = '<workspace>'
D = os.path.join(ROOT, 'analysis/443-data')
OUT = os.path.join(ROOT, 'analysis/443-deep-data/04-isp/evidence')
os.makedirs(OUT, exist_ok=True)

def rd(p):
    with open(p, encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))

def wcsv(path, rows, fields=None):
    if not rows: return
    fields = fields or list(rows[0].keys())
    with open(path, 'w', newline='', encoding='utf-8') as f:
        w = csv.DictWriter(f, fieldnames=fields)
        w.writeheader(); w.writerows(rows)

log = []
regs = rd(os.path.join(D, '25-isp-registers/registers_clean.csv'))
blocks = rd(os.path.join(D, '25-isp-registers/blocks.csv'))
log.append('registers_clean rows=%d blocks=%d' % (len(regs), len(blocks)))

# ---------- 1) 块级表（dictionary 侧）----------
def classify(name):
    # IO_R2Y[0].F_R2Y.MCYC / IO_CNR.OTF_CSPR[0] / IO_RSZ.CONV[0].CONV_EN / IO_PRO.SEN.SENTOP.SR
    n = re.sub(r'^IO_', '', name)
    if n.startswith('PRO.'):
        n = n[4:]
    if n.startswith('SEN.'):
        return 'IO_PRO.SEN.' + re.match(r'([A-Z0-9]+)', n[4:]).group(1)
    if n.startswith('STAT.'):
        return 'IO_PRO.STAT.' + re.match(r'([A-Z0-9]+)', n[5:]).group(1)
    return 'IO_' + re.match(r'([A-Z0-9]+)', n).group(1)

cnt = Counter(); rng = {}
for r in regs:
    b = classify(r['name']); cnt[b] += 1
    a = int(r['addr'], 16)
    rng.setdefault(b, [a, a]); rng[b][0] = min(rng[b][0], a); rng[b][1] = max(rng[b][1], a)
blk_rows = []
for b in sorted(cnt, key=lambda x: rng[x][0]):
    blk_rows.append(dict(block=b, regs=cnt[b], addr_min=hex(rng[b][0]), addr_max=hex(rng[b][1]), span=hex(rng[b][1]-rng[b][0]+4)))
wcsv(os.path.join(OUT, 'isp_blocks.csv'), blk_rows)

# ---------- 2) R2Y / CNR / RSZ 子块统计 ----------
def sub_of(name, top):
    # 取 top 之后的第一段（去掉 [i]）
    n = name.replace('IO_', '')
    idx = n.find(top)
    if idx < 0: return '?'
    tail = n[idx+len(top):]
    m = re.match(r'\.([A-Za-z0-9_]+)', tail)
    return m.group(1) if m else '?'
sub_rows = []
for top in ['R2Y', 'CNR', 'RSZ', 'TDNR']:
    sel = [r for r in regs if r['name'].startswith('IO_' + top)]
    if not sel: continue
    sc = Counter(sub_of(r['name'], top) for r in sel)
    for s, c in sorted(sc.items(), key=lambda kv: -kv[1]):
        sub_rows.append(dict(top=top, subblock=s, n=c))
wcsv(os.path.join(OUT, 'isp_subblocks.csv'), sub_rows)
log.append('subblocks: R2Y=%d CNR=%d RSZ=%d' % (
    len([r for r in regs if r['name'].startswith('IO_R2Y')]),
    len([r for r in regs if r['name'].startswith('IO_CNR')]),
    len([r for r in regs if r['name'].startswith('IO_RSZ')])))

# ---------- 3) R2Y 1439 分组复算 ----------
r2y = rd(os.path.join(D, '64-r2y-regs/regs.csv'))
order = []
for r in r2y:
    if r['group'] not in order: order.append(r['group'])
grp = []
for gname in order:
    sub = [r for r in r2y if r['group'] == gname]
    ad = [int(r['addr'], 16) for r in sub]
    wset = sorted(set(x['writer'] for x in sub if x['writer'].strip()))
    grp.append(dict(group=gname, n=len(sub), addr_min=hex(min(ad)), addr_max=hex(max(ad)),
                    n_writer=len([1 for x in sub if x['writer'].strip()]), writers=';'.join(wset)))
wcsv(os.path.join(OUT, 'r2y_groups.csv'), grp)
log.append('R2Y regs=%d groups=%d MC=%d GM=%d' % (
    len(r2y), len(grp),
    next((g['n'] for g in grp if g['group'] == 'MC'), 0),
    next((g['n'] for g in grp if g['group'] == 'GM'), 0)))

# ---------- 4) B2B 966 台账 ----------
bits = rd(os.path.join(D, '84-b2b-bits/bits.csv'))
REG = {}
for r in bits:
    if not r['item'].startswith('REG.'): continue
    parts = r['item'].split('.')  # REG.SUB.NAME
    sub = parts[1]
    m = re.search(r'0x([0-9A-Fa-f]+)', r['address_or_value'])
    if not m: continue
    REG[(sub, parts[2])] = dict(addr=int(m.group(1), 16), width=('d64' if 'dword' in r['notes'] else 'w32'),
                                site='', notes=r['notes'])
log.append('bits REG rows=%d' % len(REG))

# 103 bm.csv: STORE / FIELD
bm = rd(os.path.join(D, '103-b2b-masks/bm.csv'))
store = {}; field103 = {}
for r in bm:
    kind = r['item'].strip()
    if kind not in ('STORE', 'FIELD'): continue
    m = re.search(r'B2B\+0x([0-9A-Fa-f]+)', r['address_or_value'])
    if not m: continue
    off = int(m.group(1), 16)
    site = ''
    ms = re.search(r'site=0x([0-9a-f]+)', (r['evidence'] or '') + ' ' + (r['notes'] or ''))
    if ms: site = ms.group(1)
    (store if kind == 'STORE' else field103)[off] = site
log.append('103 STORE=%d FIELD=%d' % (len(store), len(field103)))

# 119 bm2: COVER.<SUB> n=... writer x/y；APP.new.* 等
bm2 = rd(os.path.join(D, '119-b2b-mask2/bm2.csv'))
cover119 = {}
for r in bm2:
    m = re.match(r'COVER\.([A-Za-z0-9_\[\]]+)', r['item'])
    if not m: continue
    blob = (r['address_or_value'] or '') + ' ' + (r['evidence'] or '')
    mm = re.search(r'writer (\d+)/(\d+)', blob)
    fb = re.search(r'位域 (\d+)/(\d+)', blob)
    if mm:
        cover119[m.group(1)] = dict(writer=int(mm.group(1)), n=int(mm.group(2)),
                                    field=int(fb.group(1)) if fb else 0)
log.append('119 COVER rows=%d (sum n=%d)' % (len(cover119), sum(v['n'] for v in cover119.values())))

# 124 动态位段
f124 = rd(os.path.join(D, '124-b2b-live-masks/b2b_fields.csv'))
dyn = defaultdict(list)
for r in f124:
    try:
        off = int(r['offset'], 16) if r['offset'].startswith('0x') else int(r['offset'])
        dyn[off].append('[%s:%s]' % (r['lsb'], r['width']))
    except Exception:
        pass
log.append('124 dynamic bitfield offsets=%d' % len(dyn))

# 119 APP.* 行里的显式新写点（+0x10/+0x04/+0x20/0x0 等）
app_offs = set()
for r in bm2:
    if not r['item'].startswith('APP.'):
        continue
    blob = (r['address_or_value'] or '') + ' ' + (r['evidence'] or '')
    for mm in re.finditer(r'0x([0-9A-Fa-f]{1,4})\b', blob):
        v = int(mm.group(1), 16)
        if 0 <= v < 0x8000:
            app_offs.add(v)
# 范围记法 0x3604..0x3C04（PRCH 0..6）
if re.search(r'0x3604/./.0x3C04', ' '.join((r['address_or_value'] or '') for r in bm2)):
    app_offs.update(0x3604 + i * 0x100 for i in range(7))
# PWCH trig 0x2A10/0x2B10/0x2C10/0x2D10 / PWCH param 0x2A20..0x2D20 已在显式集合
log.append('119 APP explicit offsets=%d' % len(app_offs))

# 写者/位域集合（103 + 124；119 用于核对）
writer_offs = set(store) | set(field103) | set(dyn)
field_offs = set(field103) | set(dyn)

ledger = []
for (sub, name), v in sorted(REG.items(), key=lambda kv: kv[1]['addr']):
    off = v['addr'] - 0x16200000
    wsrc = '103' if off in store else ('103F' if off in field103 else '')
    if off in dyn: wsrc = (wsrc + '+124' if wsrc else '124')
    ws = off in store or off in field103 or off in app_offs
    wd = off in dyn
    led = dict(subblock=sub, name=name, addr=hex(v['addr']), off=hex(off), width=v['width'],
               writer_static=('Y' if ws else 'N'),
               writer_live=('Y' if wd else 'N'),
               writer_src=';'.join([x for x in ('103' if (off in store or off in field103) else '', '119' if off in app_offs else '', '124' if wd else '') if x]),
               bitfield_static=('Y' if off in field103 else 'N'),
               bitfield_live=('Y' if off in dyn else 'N'),
               dyn_bits=';'.join(dyn.get(off, [])[:4]))
    ledger.append(led)
wcsv(os.path.join(OUT, 'isp_b2b_ledger.csv'), ledger)

# 每子块覆盖汇总 + 与 119 对账
bysub = defaultdict(lambda: dict(n=0, ws=0, wl=0, fs=0, fl=0))
for l in ledger:
    s = bysub[l['subblock']]; s['n'] += 1
    s['ws'] += l['writer_static'] == 'Y'; s['wl'] += l['writer_live'] == 'Y'
    s['fs'] += l['bitfield_static'] == 'Y'; s['fl'] += l['bitfield_live'] == 'Y'
cov = []
for sub, v in sorted(bysub.items(), key=lambda kv: kv[1]['n'], reverse=True):
    c119 = cover119.get(sub, {})
    cov.append(dict(subblock=sub, n=v['n'], writer_static=v['ws'], writer_live=v['wl'],
                    bitfield_static=v['fs'], bitfield_live=v['fl'],
                    n_119=c119.get('n', ''), writer_119=c119.get('writer', ''), field_119=c119.get('field', ''),
                    match=('Y' if c119.get('n') == v['n'] else ('-' if not c119 else 'N'))))
wcsv(os.path.join(OUT, 'isp_regcov_b2b.csv'), cov)
nws = sum(1 for l in ledger if l['writer_static'] == 'Y')
nwl = sum(1 for l in ledger if l['writer_live'] == 'Y')
nfs = sum(1 for l in ledger if l['bitfield_static'] == 'Y')
nfl = sum(1 for l in ledger if l['bitfield_live'] == 'Y')
log.append('B2B ledger n=%d writer_static=%d(%.1f%%) writer_live=%d(%.1f%%) bitfield_static=%d bitfield_live=%d' %
           (len(ledger), nws, 100.0*nws/max(1, len(ledger)), nwl, 100.0*nwl/max(1, len(ledger)), nfs, nfl))
noname = sorted(writer_offs - set(int(l['off'], 16) for l in ledger))
log.append('write offsets not in 966 named list: %d %s' % (len(noname), [hex(x) for x in noname][:20]))
nosub = [sub for sub in bysub if sub not in cover119]
log.append('subblocks without 119 COVER: %s' % nosub)

with open(os.path.join(OUT, 'checks_isp.txt'), 'w', encoding='utf-8') as f:
    f.write('\n'.join(log) + '\n')
    f.write('\n--- per-subblock ---\n')
    for r in cov:
        f.write('%(subblock)-8s n=%(n)3d ws=%(writer_static)3d wl=%(writer_live)3d fs=%(bitfield_static)3d fl=%(bitfield_live)3d | 119 n=%(n_119)s w=%(writer_119)s f=%(field_119)s %(match)s\n' % r)
print('\n'.join(log))
