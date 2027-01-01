#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""04-isp / ev_color_tables.py
纯离线只读：直读 app 内色彩/系数/曲线表，给出“表实际内容”，复核 443 旧包 E16/E17/E18/E42/
E66/E67/E74/E90/E118 等结论。
输出：evidence/photostyle_cc.csv、mc_tables_identity.csv、gm_records.csv、rcg_table.csv、
      colortab_checks.txt
"""
import csv, os, struct, hashlib

ROOT = '<workspace>'
APP = os.path.join(ROOT, 'work/compress_pr_app.bin')
OUT = os.path.join(ROOT, 'analysis/443-deep-data/04-isp/evidence')
app = open(APP, 'rb').read()
VA = 0x11CA36000
log = []

def u16(off, n=1): return list(struct.unpack_from('<%dH' % n, app, off))
def s16(off, n=1): return list(struct.unpack_from('<%dh' % n, app, off))
def u32(off, n=1): return list(struct.unpack_from('<%dI' % n, app, off))

# ---------- 1) PhotoStyle DB：20×0x424 ----------
DB = 0x1D13800
NSTYLE = 20
rows = []
for i in range(NSTYLE):
    base = DB + i * 0x424
    # CC0: CT-006 说 12 个 s16 在 +0x02/+0x14/+0x26/+0x2C 各 3 个（A/B/off 布局），另给 +0x00..0x40 原样
    cc0 = s16(base + 0x00, 32)          # 0x40 B 原始 32×s16（含 12 有效）
    cc0_eff = s16(base + 0x02, 3) + s16(base + 0x14, 3) + s16(base + 0x26, 3) + s16(base + 0x2C, 3)
    cc2a = s16(base + 0x400, 9)
    cc2b = s16(base + 0x412, 9)
    rows.append(dict(style=i, file_off=hex(base), va=hex(VA + base),
                     cc0_head=' '.join('%d' % x for x in cc0[:16]),
                     cc0_eff=' '.join('%d' % x for x in cc0_eff),
                     cc2A=' '.join('%d' % x for x in cc2a),
                     cc2B=' '.join('%d' % x for x in cc2b)))
with open(os.path.join(OUT, 'photostyle_cc.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=list(rows[0].keys())); w.writeheader(); w.writerows(rows)

# 与 style0 的差异字节（验证 E42：只有 49 B 随 style 变）
base0 = app[DB:DB + 0x424]
diff_pos = set()
for i in range(1, NSTYLE):
    b = app[DB + i * 0x424: DB + (i + 1) * 0x424]
    for j in range(0x424):
        if b[j] != base0[j]:
            diff_pos.add(j)
log.append('PhotoStyle DB: 20×0x424；与 style0 不同的字节位置数=%d（E42 说 49 B 随 style 变）' % len(diff_pos))
log.append('  差异位置: %s' % sorted(diff_pos))

# ---------- 2) MC 4 张 12×9 s16 表（PhotoStyle DB +0x8C/+0x164/+0x23C/+0x314）----------
mc_rows = []
ident_cnt = 0; tot = 0
for i in range(17):
    base = DB + i * 0x424
    for k, tname in enumerate(['T1', 'T2', 'T3', 'T4']):
        toff = base + 0x8C + k * 0xD8
        vals = s16(toff, 108)   # 12×9
        ident = all(vals[m * 9 + n] == (0x400 if n in (0, 4, 8) else 0) for m in range(12) for n in range(9))
        tot += 1; ident_cnt += ident
        mc_rows.append(dict(style=i, table=tname, file_off=hex(toff),
                            first9=' '.join('%d' % x for x in vals[:9]),
                            is_identity=('Y' if ident else 'N'),
                            sha=hashlib.sha256(struct.pack('<108h', *vals)).hexdigest()[:16]))
with open(os.path.join(OUT, 'mc_tables_identity.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=list(mc_rows[0].keys())); w.writeheader(); w.writerows(mc_rows)
log.append('MC 静态表: 17 style × 4 表 = %d，单位阵判定 %d/%d（E118 17/17 全单位阵）' % (tot, ident_cnt, tot))

# ---------- 3) gamma 记录：126×0xD0 (12B 头 + X49 + Y49) ----------
REC = 0x1D0D1A0; RSTRIDE = 0xD0; NREC = 126
rec_rows = []
for r in range(NREC):
    base = REC + r * RSTRIDE
    hdr = app[base:base + 12]
    X = u16(base + 0x0C, 49); Y = u16(base + 0x6E, 49)
    rec_rows.append(dict(rec=r, file_off=hex(base), va=hex(VA + base),
                         hdr=hdr.hex(), xmax=max(X), ymax=max(Y),
                         x_first8=' '.join('%d' % v for v in X[:8]),
                         y_last3=' '.join('%d' % v for v in Y[-3:]),
                         x_mono=('Y' if all(X[i] <= X[i + 1] for i in range(48)) else 'N'),
                         y_mono=('Y' if all(Y[i] <= Y[i + 1] for i in range(48)) else 'N'),
                         sha=hashlib.sha256(struct.pack('<49H', *X) + struct.pack('<49H', *Y)).hexdigest()[:16]))
with open(os.path.join(OUT, 'gm_records.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=list(rec_rows[0].keys())); w.writeheader(); w.writerows(rec_rows)
# 关键记录全文
for r, name in [(109, 'V-Log'), (0, 'HLG'), (1, 'HLG2'), (88, 'Std-candidate'), (90, 'SDR'), (26, '16bit')]:
    base = REC + r * RSTRIDE
    X = u16(base + 0x0C, 49); Y = u16(base + 0x6E, 49)
    log.append('gamma rec%d (%s) file=%#x hdr=%s Xmax=%d Ymax=%d' % (r, name, base, app[base:base+12].hex(), max(X), max(Y)))
    log.append('   X[0..12]=%s' % X[:13])
    log.append('   Y[0..12]=%s' % Y[:13])

# ---------- 4) 描述符表 95×0x48 {u32 id; u32 pad; u64 rec[8]} ----------
DESC = 0x1D0B618
ptr = {}
for i in range(95):
    base = DESC + i * 0x48
    did = u32(base, 1)[0]
    recs = []
    for j in range(8):
        v = struct.unpack_from('<Q', app, base + 8 + j * 8)[0]
        if 0 <= v - VA < len(app):
            recs.append((v - VA - REC) // RSTRIDE)
    ptr[did] = recs
log.append('desc 表: desc0=%s desc9=%s desc26=%s desc45=%s desc90=%s（复核 66 §4.1）' %
           (ptr.get(0), ptr.get(9), ptr.get(26), ptr.get(45), ptr.get(90)))
# 18 项风格索引表
idx = u32(0x1D0B5D0, 18)
log.append('18 项风格索引表 file 0x1D0B5D0 = %s' % list(idx))

# ---------- 5) RCG 表（E16 更正地址 0x1E8F8A0，64 B）----------
RCG = 0x1E8F8A0
rcg = u32(RCG, 16)
old = u32(0x1E2F8A0, 16)
rcg_rows = [dict(table='RCG(new,0x1E8F8A0)', file_off=hex(RCG), va=hex(VA+RCG), n=16,
                 values=' '.join('0x%08X' % v for v in rcg)),
            dict(table='0x1E2F8A0(old-claimed)', file_off=hex(0x1E2F8A0), va=hex(VA+0x1E2F8A0), n=16,
                 values=' '.join('0x%08X' % v for v in old))]
with open(os.path.join(OUT, 'rcg_table.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=list(rcg_rows[0].keys())); w.writeheader(); w.writerows(rcg_rows)
log.append('RCG new %#x = %s' % (RCG, rcg))
log.append('RCG old %#x = %s' % (0x1E2F8A0, old))
# 引用点复核：0x1D23BB40 literal / 0x1D23BB4C memcpy 0x40
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM); md.detail = True
# E16 的 0x1D23BB40/0x1D23BB4C 是 VA，换算 file=VA-0x1CA36000
for va0 in (0x1D23BB20,):
    f0 = va0 - 0x1CA36000
    log.append('RCG 引用点反汇编 VA %#x (file %#x):' % (va0, f0))
    for ins in md.disasm(app[f0:f0 + 0x60], f0):
        log.append('  %#010x  %-8s %s' % ((0x1CA36000 + ins.address), ins.mnemonic, ins.op_str))
# 直接找 RCG 表指针槽：qword == 0x1_1E8F8A0
target = VA + RCG
import re
slots = []
for off in range(0, len(app) - 8, 4):
    if struct.unpack_from('<Q', app, off)[0] == target:
        slots.append(off)
log.append('RCG 表指针槽 (qword==0x%X): %s' % (target, [hex(x) for x in slots[:10]]))

with open(os.path.join(OUT, 'colortab_checks.txt'), 'w', encoding='utf-8') as f:
    f.write('\n'.join(log) + '\n')
print('\n'.join(log))
