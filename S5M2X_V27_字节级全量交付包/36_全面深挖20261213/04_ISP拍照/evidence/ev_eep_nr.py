#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""04-isp / ev_eep_nr.py
纯离线只读：直读 13 版 eep_fix + V2.7 stock，复核 CNR/3DNR/WNR/YSPR 参数区、
V-Log 四处换套、R2Y 49 张增益表实际值、LTM 7/4 节点实际值，并做 13 版冻结矩阵。
输出：evidence/nr_blocks_13ver.csv、cnr_normal_vlog.csv、nr_windows.csv、
      r2y_eep_tables.csv、ltm_eep_nodes.csv、eep_checks.txt
"""
import csv, os, struct, hashlib

ROOT = '<workspace>'
OUT = os.path.join(ROOT, 'analysis/443-deep-data/04-isp/evidence')
os.makedirs(OUT, exist_ok=True)
log = []

def load(p):
    return open(p, 'rb').read()

# 13 版：V1.1–V2.1 用 17_eep_fix.bin（NR 基址 +0x200），V2.2–V2.7 用 18_eep_fix.bin
# 版本目录 → eep_fix 文件（组件编号在 V2.2/V2.3 仍是 17_eep_fix.bin）
def find_eep(ver):
    d = os.path.join(ROOT, 'work/upd_tools/out/v%s_plain' % ver)
    for c in ('18_eep_fix.bin', '17_eep_fix.bin'):
        p = os.path.join(d, c)
        if os.path.exists(p):
            return p
    return None

SIG = bytes.fromhex('ab02ff03000300020001')  # 主记录签名（683,1023,768,512,256）
VERS = []
eeps = {}
for ver in ['11', '12', '13', '14', '15', '20', '21', '22', '23', '24', '25', '26', '27']:
    p = find_eep(ver)
    data = load(p)
    # 布局判定：V2.2+ 新布局签名在 0xD800，旧布局在 0xDA00
    shift = 0 if data.find(SIG, 0xD800, 0xD900) >= 0 else 0x200
    name = 'V%s.%s' % (ver[0], ver[1])
    VERS.append((name, p, shift))
    eeps[name] = (data, shift)
log.append('eep_fix 版本数=%d；布局: %s' % (len(eeps), [(n, hex(s)) for n, _, s in VERS]))

stock = load(os.path.join(ROOT, 'analysis/comps/18_eep_fix.bin'))
log.append('stock v27 sha256=%s' % hashlib.sha256(stock).hexdigest()[:16])
log.append('v27_plain sha256=%s' % hashlib.sha256(eeps['V2.7'][0]).hexdigest()[:16])

# 区段（统一到新布局坐标）
BLOCKS = [
    ('CNR_normal', 0xC800, 0xD800),
    ('CNR_vlog', 0xD800, 0xE800),
    ('SRO_7node', 0xE800, 0xEB40),
    ('3DNR_normal', 0xEB40, 0xFD60),
    ('3DNR_vlog', 0xFD60, 0x10D20),
    ('3DNR_third_HLG', 0x10D20, 0x11CE2),
    ('WNR_normal', 0x11CE2, 0x125A2),
    ('WNR_aux', 0x125A2, 0x127A0),
    ('WNR_vlog_keys', 0x127A0, 0x1282C),
    ('WNR_vlog_factors', 0x1282C, 0x12BA0),
    ('YSPR', 0x12BA0, 0x12C40),
    ('R2Y_tables', 0x12C40, 0x14B94),
    ('LTM_page', 0x17B00, 0x17E00),
]
ver_rows = []
for name, p, shift in VERS:
    data = eeps[name][0]
    shift = eeps[name][1]
    row = {'version': name}
    for b, lo, hi in BLOCKS:
        seg = data[lo + shift:hi + shift]
        row[b] = hashlib.sha256(seg).hexdigest()[:12]
    ver_rows.append(row)
with open(os.path.join(OUT, 'nr_blocks_13ver.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=list(ver_rows[0].keys())); w.writeheader(); w.writerows(ver_rows)

# 冻结统计：每个 block 有多少唯一 sha
frozen = {}
for b, lo, hi in BLOCKS:
    shas = {}
    for r in ver_rows:
        shas.setdefault(r[b], []).append(r['version'])
    frozen[b] = (len(shas), {k: v for k, v in shas.items()})
    log.append('%s: 唯一哈希=%d  %s' % (b, len(shas), {k: v[:4] for k, v in list(shas.items())[:3]}))

# ---------- V2.7 stock 值级内容 ----------
def u16(data, off): return struct.unpack_from('<H', data, off)[0]
def s16(data, off): return struct.unpack_from('<h', data, off)[0]

# CNR 主记录：994 B / 7 条 × 0x8E（71 halfword）
cnr_rows = []
for win, base in [('normal', 0xC800), ('vlog', 0xD800)]:
    for i in range(7):
        rec = base + i * 0x8E
        h = [s16(stock, rec + 2 * j) for j in range(71)]
        cnr_rows.append(dict(window=win, rec=i, key=h[0],
                             MCYTH=' '.join(map(str, h[1:5])),
                             MCCTH=' '.join(map(str, h[5:9])),
                             MCYDYMDT=' '.join(map(str, h[9:11])),
                             MCYSCL=' '.join(map(str, h[11:18])),
                             MCCSCL=' '.join(map(str, h[18:25])),
                             MCSSCL=' '.join(map(str, h[25:32])),
                             LCYTH=' '.join(map(str, h[32:36])),
                             LCCTH=' '.join(map(str, h[36:40])),
                             LCYDYMDT=' '.join(map(str, h[40:42])),
                             LCYSCL=' '.join(map(str, h[42:49])),
                             LCCSCL=' '.join(map(str, h[49:56])),
                             LCSSCL=' '.join(map(str, h[56:63])),
                             tail=' '.join(map(str, h[63:71]))))
with open(os.path.join(OUT, 'cnr_normal_vlog.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=list(cnr_rows[0].keys())); w.writeheader(); w.writerows(cnr_rows)
# 固定记录 / k / 开关
for win, base in [('normal', 0xC800), ('vlog', 0xD800)]:
    fx = base + 0x8E * 7 + 0x134 * 9   # 0xC800+0x6B6=0xCEB6? 实为 base+0x8E*7+0x134*9
    # 直接按 44-nr-eep 的偏移：fixed=base+0x6B6, k=base+0x71E, sw=base+0x720
    fixed_off = base + 0xEB6
    k_off = base + 0xF1E
    sw_off = base + 0xF20
    fixed = [u16(stock, fixed_off + 2 * j) for j in range(52)]
    k = u16(stock, k_off)
    sw = [[u16(stock, sw_off + i * 0x16 + 2 * j) for j in range(11)] for i in range(9)]
    log.append('CNR[%s] fixed=%s' % (win, fixed))
    log.append('CNR[%s] k=%d  H=[%d %d %d %d]  H_low=[%d %d %d %d]' % (
        win, k,
        *[min(1023, (k * 64 * v + 0x8000) >> 16) for v in (1023, 768, 512, 256)],
        *[min(1023, (k * 64 * v + 0x8000) >> 16) for v in (1023, 480, 120, 60)]))
    log.append('CNR[%s] switch9=%s' % (win, sw[0]))

# CNR normal vs vlog 差异（主记录 + 模式表 + 固定 + k + 开关）
for win_a, win_b in [('CNR normal', 0xC800), ('CNR vlog', 0xD800)]:
    pass
seg_n = stock[0xC800:0xD800]; seg_v = stock[0xD800:0xE800]
diff = [i for i in range(0x1000) if seg_n[i] != seg_v[i]]
log.append('CNR normal vs VLog: 差异字节=%d/4096；首个差异=%#x；主记录差异半字数=%d/71' % (
    len(diff), diff[0] if diff else -1,
    sum(1 for j in range(71) if s16(seg_n, j * 2) != s16(seg_v, j * 2))))

# ---------- 3DNR / WNR / YSPR 窗口统计 ----------
def segstat(name, lo, hi):
    seg = stock[lo:hi]
    nz = sum(1 for b in seg if b)
    return dict(block=name, off=hex(lo), length=hi - lo, nonzero=nz,
                sha=hashlib.sha256(seg).hexdigest()[:16], head=seg[:16].hex())
win_rows = []
for name, lo, hi in BLOCKS:
    if name in ('CNR_normal', 'CNR_vlog', 'R2Y_tables'):
        seg = stock[lo:hi]
        win_rows.append(dict(block=name, off=hex(lo), length=hi - lo,
                             nonzero=sum(1 for b in seg if b), sha=hashlib.sha256(seg).hexdigest()[:16],
                             head=seg[:16].hex()))
    elif name.startswith(('3DNR', 'WNR', 'YSPR', 'SRO', 'LTM')):
        win_rows.append(segstat(name, lo, hi))
with open(os.path.join(OUT, 'nr_windows.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=list(win_rows[0].keys())); w.writeheader(); w.writerows(win_rows)

# 3DNR FMDEN
for name, off in [('3DNR_normal', 0xFB1C), ('3DNR_vlog', 0x10B0C), ('3DNR_third', 0x11ACC)]:
    log.append('%s FMDEN @eep+%#x = %d' % (name, off, u16(stock, off)))
# WNR V-Log keys（0x127A0 起 7 键？）与 normal 10 表头键
wnr_keys = [s16(stock, 0x127A0 + 2 * i) for i in range(8)]
log.append('WNR VLog keys @0x127A0 = %s' % wnr_keys)
log.append('WNR VLog factors @0x1282C 前 16 字节 = %s' % stock[0x1282C:0x1283C].hex())
# YSPR（V2.7 全关：0x12C02=0、0x12C1E=0）
yspr = stock[0x12BA0:0x12C40]
log.append('YSPR 0x12C02=%#x 0x12C1E=%#x  非零字节=%d' % (
    u16(stock, 0x12C02), u16(stock, 0x12C1E), sum(1 for b in yspr if b)))

# ---------- R2Y eep 49 表实际值 ----------
r2y_rows = []
# A: 5 条键记录 @0x12F40 stride 0x22；值块 @0x13820 stride 0x16 (11 u16)
for i in range(5):
    k = 0x12F40 + i * 0x22
    rec = [u16(stock, k + 2 * j) for j in range(17)]
    vals = [u16(stock, 0x13820 + i * 0x16 + 2 * j) for j in range(11)]
    r2y_rows.append(dict(group='A', idx=i, key_off=hex(k), key=rec[0],
                         nodes=' '.join(map(str, rec[3:8])), V1=rec[8], V2=rec[9],
                         values=' '.join(map(str, vals))))
# B/C: 7 条键记录 @0x14660 stride 0x4E；值 0x149C0 (B) / 0x149D6 (C) stride 0x2C
for i in range(7):
    k = 0x14660 + i * 0x4E
    rec = [u16(stock, k + 2 * j) for j in range(39)]
    vb = [u16(stock, 0x149C0 + i * 0x2C + 2 * j) for j in range(11)]
    vc = [u16(stock, 0x149D6 + i * 0x2C + 2 * j) for j in range(11)]
    r2y_rows.append(dict(group='B', idx=i, key_off=hex(k), key=rec[0],
                         nodes=' '.join(map(str, rec[3:9])), V1=rec[9], V2=rec[10],
                         values=' '.join(map(str, vb))))
    r2y_rows.append(dict(group='C', idx=i, key_off=hex(k), key=rec[0],
                         nodes=' '.join(map(str, rec[3:9])), V1=rec[9], V2=rec[10],
                         values=' '.join(map(str, vc))))
# G2 5 条键记录 @0x13008 stride 0x22
for i in range(5):
    k = 0x13008 + i * 0x22
    rec = [u16(stock, k + 2 * j) for j in range(17)]
    r2y_rows.append(dict(group='G2', idx=i, key_off=hex(k), key=rec[0],
                         nodes=' '.join(map(str, rec[3:8])), V1=rec[8], V2=rec[9],
                         values='(记录内字段)'))
with open(os.path.join(OUT, 'r2y_eep_tables.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=list(r2y_rows[0].keys())); w.writeheader(); w.writerows(r2y_rows)
log.append('R2Y eep 表: A/B/C/G2 抽读 %d 行（全 49 表结构见 58-r2y-tables）' % len(r2y_rows))

# ---------- LTM 7/4 节点实际值（eep 0x17B00–0x17E00）----------
ltm_rows = []
for name, off, n in [('node4@0x17D22', 0x17D22, 4), ('node7@0x17D30', 0x17D30, 7),
                     ('tail@0x17D2A', 0x17D2A, 3), ('mono@0x17D3E', 0x17D3E, 7),
                     ('node7_2@0x17D4C', 0x17D4C, 7), ('node7_3@0x17D68', 0x17D68, 7),
                     ('const@0x17D76', 0x17D76, 1), ('const@0x17D78', 0x17D78, 1),
                     ('const@0x17D7A', 0x17D7A, 1)]:
    vals = [u16(stock, off + 2 * i) for i in range(n)]
    ltm_rows.append(dict(name=name, off=hex(off), n=n, values=' '.join(map(str, vals)),
                         sha=hashlib.sha256(struct.pack('<%dH' % n, *vals)).hexdigest()[:12]))
with open(os.path.join(OUT, 'ltm_eep_nodes.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=list(ltm_rows[0].keys())); w.writeheader(); w.writerows(ltm_rows)
for r in ltm_rows:
    log.append('LTM %-16s @%s = %s' % (r['name'], r['off'], r['values']))

with open(os.path.join(OUT, 'eep_checks.txt'), 'w', encoding='utf-8') as f:
    f.write('\n'.join(log) + '\n')
print('\n'.join(log))
