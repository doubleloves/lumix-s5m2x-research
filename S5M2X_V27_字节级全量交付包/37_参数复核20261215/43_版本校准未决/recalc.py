#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""43_版本校准未决：VDSEM(3)/EEPR(2)/EEB(1)/EET(1) 七条未决 + VDC-0288 离线复算与自检。

只读本地 UPD 组件、eep/版本表、kernel Image、RTOS 与既有 CSV；
只写本目录 rid.csv、version.csv、targets.csv。
运行：.venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/43_版本校准未决/recalc.py
检查：同上加 --check（只比较，不落盘）。
"""
from __future__ import annotations

from collections import Counter
from pathlib import Path
import csv
import glob
import hashlib
import re
import struct
import sys
import zlib

import numpy as np

OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[3]
BASE443 = OUT.parent
PLAIN = ROOT / 'work/upd_tools/out'
VERS = [11, 12, 13, 14, 15, 20, 21, 22, 23, 24, 25, 26, 27]
KERN_VERS = list(range(21, 28))
EBS = 0x10F870000          # V27 eep_fix VA base (app/RTOS absolute literals)
KERN_BASE = 0xFFFFFF8008080000
KERN_KIMAGE = 0xFFFFFF8008000000
KERN_LEN = 0xD31808
KS, KE = 0xAE9D98, 0xC1DEE0       # .rela.dyn valid R_AARCH64_RELATIVE entries
KZ = 0xC4CF20                     # __rela_size end
KDATA = 0xC50000                  # _data / __sdata / __init_end
NVALID = 52579
NSLOTS = 60603


def rd(p):
    return (ROOT / p).read_bytes()


def sha(b):
    return hashlib.sha256(b).hexdigest()


def eep_path(v):
    return next(PLAIN.joinpath(f'v{v}_plain').glob('*_eep_fix.bin'))


_eep = {}


def eep(v):
    if v not in _eep:
        _eep[v] = eep_path(v).read_bytes()
    return _eep[v]


def kernel(v):
    b = rd(f'work/upd_tools/out/v{v}_plain/05_program.bin')
    st, ct = struct.unpack_from('<II', b, 3 * 32 + 16)
    z = zlib.decompressobj(31)
    return z.decompress(b[st * 512:st * 512 + ct * 512]) + z.flush()


def u16(b, o):
    return struct.unpack_from('<H', b, o)[0]


def u64(b, o):
    return struct.unpack_from('<Q', b, o)[0]


def qword_scan(files, ranges):
    """8-byte aligned qword scan; ranges are (tag, lo, hi) VA ranges."""
    hits = []
    for p in files:
        b = p.read_bytes()
        n = len(b) // 8
        arr = np.frombuffer(b[:n * 8], dtype='<u8')
        for tag, lo, hi in ranges:
            idx = np.flatnonzero((arr >= lo) & (arr < hi))
            for i in idx:
                hits.append((p.name, int(i) * 8, int(arr[i]), tag))
    return hits


# ---------- 输入选择：必须恰为 7 条 + VDC-0288 ----------
sel_rid = {r['RID'] for r in csv.DictReader(open(BASE443 / '全量逐项复核.csv', encoding='utf-8-sig'))
           if r['前缀'] in ('VDSEM', 'EEPR', 'EEB', 'EET') and r['总体结论'] == '未决'}
assert sel_rid == {'VDSEM-0101', 'VDSEM-0103', 'VDSEM-0107', 'EEPR-0085', 'EEPR-0086',
                   'EEB-0015', 'EET-0066'}, sel_rid
sel_ver = {r['RID'] for r in csv.DictReader(open(BASE443 / '全量版本复核.csv', encoding='utf-8-sig'))
           if r['总体结论'] == '未决'}
assert sel_ver == {'VDC-0288'}, sel_ver

# ---------- VDC-0288：kernel .rela.dyn ----------
ksyms = {r['name']: int(r['offset'], 16)
         for r in csv.DictReader(open(ROOT / 'work/unpacked/kernel/kallsyms.csv'))}
assert ksyms['__per_cpu_end'] == KS
assert ksyms['_data'] == KDATA and ksyms['_sdata'] == KDATA and ksyms['__init_end'] == KDATA
assert ksyms['__relocate_kernel'] == 0x6EA2B4
assert ksyms['kimage_vaddr'] == 0x6EA000
assert ksyms['__secondary_switched'] == 0x6EA1FC
assert ksyms['__primary_switched'] == 0xA40280
assert ksyms['regoffset_table'] == 0x6F0148

K = {v: kernel(v) for v in KERN_VERS}
assert all(len(k) == KERN_LEN for k in K.values())
assert (KDATA - KZ, KZ - KE, KE - KS) == (0x30E0, 0x2F040, 0x134148)
assert NSLOTS == (KZ - KS) // 24 and NVALID == (KE - KS) // 24
assert (KZ - KE) // 24 == 8024 and (KZ - KS) % 24 == 0
assert KDATA - KZ == 0x30E0

code_span = slice(0x6EA2B4, 0x6EA328)
assert all(K[v][code_span] == K[27][code_span] for v in KERN_VERS)
assert K[27][0x6EA2DC:0x6EA2E0] == bytes.fromhex('2bb1c1a8')  # ldp x11,x12,[x9],#24
assert K[27][0x6EA2E0:0x6EA2E4] == bytes.fromhex('2d815ff8')  # ldur x13,[x9,#-8]
assert K[27][0x6EA2E4:0x6EA2E8] == bytes.fromhex('9f0d1071')  # cmp w12,#0x403
assert K[27][0x6EA310:0x6EA314] == struct.pack('<I', 0x00B69D98)  # __rela_offset
assert K[27][0x6EA314:0x6EA318] == struct.pack('<I', 0x00163188)  # __rela_size
assert 0x00B69D98 == KS + 0x80000        # offset relative to KIMAGE_VADDR
assert 0x00163188 == NSLOTS * 24

tbl_hits = 0
valid_counts = {}
for v in KERN_VERS:
    k = K[v]
    assert k[KE:KZ] == b'\0' * (KZ - KE)
    assert k[KZ:KDATA] == b'\0' * (KDATA - KZ)
    nvalid = 0
    ro = []
    ra = []
    for j in range(NSLOTS):
        o = KS + j * 24
        p1, ri, p2 = struct.unpack_from('<QQQ', k, o)
        if ri == 0x403:
            nvalid += 1
            ro.append(p1 - KERN_BASE)
            ra.append(p2 - KERN_BASE)
        else:
            assert (p1, ri, p2) == (0, 0, 0), (v, j, hex(p1), hex(ri), hex(p2))
    assert nvalid == NVALID
    valid_counts[v] = nvalid
    assert min(ro) == 0x6EA000 and max(ro) == 0xD21D38
    assert min(ra) == -0x80000 and max(ra) == 0xDD3000
    assert not any(KS <= x < KE for x in ro)
    assert not any(KS <= x < KE for x in ra)

# 表 VA 区间内无任何 qword（外部引用/表内指针均无）
table_va = (KERN_BASE + KS, KERN_BASE + KE)
hits = qword_scan([ROOT / 'work/unpacked/kernel/Image'],
                  [('table', table_va[0], table_va[1])])
assert hits == [], hits[:5]

# 首条与 x0..x29 名串
k27 = K[27]
assert u64(k27, KS + 0) == KERN_BASE + 0x6EA000
assert u64(k27, KS + 8) == 0x403
assert u64(k27, KS + 16) == KERN_KIMAGE
assert u64(k27, KS + 24) == KERN_BASE + 0x6EA318 and u64(k27, KS + 40) == KERN_BASE + 0x6EA1FC
assert u64(k27, KS + 48) == KERN_BASE + 0x6EA320 and u64(k27, KS + 64) == KERN_BASE + 0xA40280
assert u64(k27, KS + 72) == KERN_BASE + 0x6EA380 and u64(k27, KS + 88) == KERN_BASE + 0x137A4
assert u64(k27, KS + 96) == KERN_BASE + 0x6EB808 and u64(k27, KS + 112) == KERN_BASE + 0x1800
for i in range(30):
    o = KS + (5 + i) * 24
    assert u64(k27, o) == KERN_BASE + 0x6F0148 + 0x10 * i
    s = u64(k27, o + 16) - KERN_BASE
    assert k27[s:s + 4].split(b'\0')[0] == f'x{i}'.encode(), (i, k27[s:s + 4])

# 表内地址是第 6 条记录（0-based 5），对应 regoffset_table/x0
assert KS + 5 * 24 == 0xAE9E10
assert u64(k27, 0xAE9E10) == KERN_BASE + 0x6F0148
assert k27[u64(k27, 0xAE9E10 + 16) - KERN_BASE:][:3] == b'x0\0'

# V23 与其余六版：V23 差 702 条，其余逐条一致
base_tbl = k27[KS:KE]
diffs = {}
for v in KERN_VERS:
    diffs[v] = sum(1 for j in range(NVALID)
                   if K[v][KS + j * 24:KS + j * 24 + 24] != base_tbl[j * 24:j * 24 + 24])
assert diffs == {21: 0, 22: 0, 23: 702, 24: 0, 25: 0, 26: 0, 27: 0}, diffs

# ---------- EEB-0015：RTOS 指针表定位 12 条 658 B 记录 ----------
e27 = eep(27)
ptrs = [EBS + 0x14EF2 + i * 0x292 for i in range(12)]
assert [EBS + off for off in (0x14EF2, 0x15184, 0x15416, 0x156A8, 0x1593A, 0x15BCC,
                              0x15E5E, 0x160F0, 0x16382, 0x16614, 0x168A6, 0x16B38)] == ptrs
assert ptrs[-1] - EBS + 658 == 0x16DCA
assert 0x16E20 - 0x16DCA == 0x56
assert 0x14EF2 - 0x14DBE == 0x134

rtos = rd('work/unpacked/rtos/rtos.bin')
prog27 = rd('work/upd_tools/out/v27_plain/05_program.bin')
assert prog27[0x200:0x200 + len(rtos)] == rtos and len(rtos) == 0x1A5A00
tbl_rtos = 0x1372D8
assert u64(rtos, tbl_rtos - 8) == EBS + 0x14C60          # eep+0x14C60 头指针
assert [u64(rtos, tbl_rtos + 8 * i) for i in range(12)] == ptrs
assert u64(prog27, 0x1374D8 - 8) == EBS + 0x14C60
assert [u64(prog27, 0x1374D8 + 8 * i) for i in range(12)] == ptrs

# V21–V27：05_program 中均存在同一 12 指针表，目标偏移逐版一致
tbl_pos = {}
for v in KERN_VERS:
    b = rd(f'work/upd_tools/out/v{v}_plain/05_program.bin')
    off0 = b.find(struct.pack('<Q', ptrs[0]))
    assert off0 >= 0
    got = [u64(b, off0 + 8 * i) for i in range(12)]
    assert got == ptrs
    tbl_pos[v] = off0 - 0x200
assert tbl_pos == {21: 0x2335F68, 22: 0x2365FA8, 23: 0x2350FA8,
                   24: 0x139EE8, 25: 0x139EE8, 26: 0x139EE8, 27: 0x1372D8}, {k: hex(x) for k, x in tbl_pos.items()}

# 只读记录样本
assert [u16(e27, 0x14EF2 + 2 * i) for i in range(10)] == [0, 1, 2, 4, 6, 12, 1152, 1600, 3008, 4672]
assert [u16(e27, 0x16B38 + 2 * i) for i in range(8)] == [0, 30, 164, 239, 299, 624, 1152, 1792]
assert [u16(e27, 0x14EF2 + 0x292 + 2 * i) for i in range(10)] == [0, 1, 3, 5, 8, 20, 1088, 1664, 2752, 4608]

# ---------- EEPR-0085：xtk 模板全零与 X 64 KiB 导出 ----------
xtk_hashes = set()
for v in VERS:
    f = next(PLAIN.joinpath(f'v{v}_plain').glob('*_xtk.bin'))
    b = f.read_bytes()
    assert len(b) == 131072 and not any(b)
    xtk_hashes.add(sha(b)[:16])
assert xtk_hashes == {'fa43239bcee7b97c'}
x1 = rd('work/eeprom_sd/S5M2XX.bin')
x2 = rd('work/eeprom/S5M2XX_xtk.bin')
x3 = rd('work/eeprom/eep_xtk_64k.bin')
assert len(x1) == 65536 and x1 == x2 == x3
assert sha(x1)[:16] == 'ec194eabac943096'
x_nz = sum(1 for b in x1 if b)
assert x_nz == 4783 and x1[0] != 0

runs = []
st = None
for i, b in enumerate(x1):
    if b and st is None:
        st = i
    if not b and st is not None:
        if i - st >= 16:
            runs.append((st, i))
        st = None
if st is not None:
    runs.append((st, len(x1)))
assert len(runs) == 167
assert runs[:4] == [(0x0, 0x1C), (0x40, 0x5C), (0x80, 0x9C), (0x100, 0x11C)]

for name, p in [('U', 'work/eeprom/eep_ow_live.bin'), ('F', 'work/eeprom/eep_fix.bin'),
                ('A', 'work/eeprom/eep_adj.bin'), ('ow', 'work/upd_tools/out/v27_plain/15_eep_ow_a.bin')]:
    d = rd(p)
    assert len(d) == 131072
    best = 0
    for h in (0, 1):
        half = d[h * 65536:(h + 1) * 65536]
        best = max(best, sum(1 for a, b in zip(x1, half) if a == b and a != 0))
    assert best <= 9, (name, best)

# ---------- EEPR-0086：A/B 模板与字面量统计 ----------
ow_hash = {}
for kind, expect in (('eep_ow', {'3ba279f05cee', '24455f01ae33'}),
                     ('eep_act', {'3bdcb4d0d033'}),
                     ('eep_exp', {'9eb84b8d7df4'})):
    hs = set()
    for v in VERS:
        ab = []
        for s in 'ab':
            fs = list(PLAIN.joinpath(f'v{v}_plain').glob(f'*_{kind}_{s}.bin'))
            assert len(fs) == 1, (v, kind, s)
            ab.append(fs[0].read_bytes())
        assert ab[0] == ab[1], (kind, v)
        h = sha(ab[0])[:12]
        hs.add(h)
        ow_hash.setdefault(kind, {})[v] = h
        if kind == 'eep_act':
            assert len(ab[0]) == 512
            assert [i for i, x in enumerate(ab[0]) if x] == [0x1FE, 0x1FF]
    assert hs == expect, (kind, hs)
assert all(ow_hash['eep_ow'][v] == '3ba279f05cee' for v in VERS if v < 20)
assert all(ow_hash['eep_ow'][v] == '24455f01ae33' for v in VERS if v >= 20)

scan_files = sorted(PLAIN.joinpath('v27_plain').glob('*.bin')) + [
    ROOT / 'work/compress_pr_app.bin', ROOT / 'work/unpacked/rtos/rtos.bin',
    ROOT / 'work/unpacked/kernel/Image']
a_pat, b_pat = struct.pack('<Q', 0x10F810000), struct.pack('<Q', 0x10F830000)
a_by = {}
b_by = {}
for p in scan_files:
    b = p.read_bytes()
    ca, cb = b.count(a_pat), b.count(b_pat)
    if ca:
        a_by[p.name] = ca
    if cb:
        b_by[p.name] = cb
assert a_by == {'07_postboot1_r.bin': 19, '09_postboot3_r.bin': 51, '11_postboot5_r.bin': 23,
                'compress_pr_app.bin': 1891}, a_by
assert b_by == {'11_postboot5_r.bin': 2, 'compress_pr_app.bin': 1}, b_by

# ---------- EET-0066：R6 冻结与组件级负扫描 ----------
r6 = slice(0x1E400, 0x20000)
r6_ref = eep(27)[r6]
for v in VERS:
    assert eep(v)[r6] == r6_ref
r6_hits = qword_scan(scan_files, [('EET-R6', EBS + 0x1E400, EBS + 0x20000)])
assert r6_hits == [], r6_hits[:5]

# ---------- VDSEM-0101：阈值静态值（汇总项子项） ----------
for v in (20, 21, 22, 23):
    assert [u16(eep(v), o) for o in (0x5C26, 0x5C40, 0x5C7E, 0x5DB8)] == [0, 800, 800, 0], v
for v in (24, 25, 26, 27):
    assert [u16(eep(v), o) for o in (0x5C26, 0x5C40, 0x5C7E, 0x5DB8)] == [800, 1800, 1800, 100], v

# ---------- VDSEM-0103：V2.3→V2.4 eep_fix 264 B / 221 段 ----------
e23, e24 = eep(23), eep(24)
diff_offs = [i for i, (a, b) in enumerate(zip(e23, e24)) if a != b]
assert len(diff_offs) == 264
assert sum(1 for j, i in enumerate(diff_offs) if j == 0 or i != diff_offs[j - 1] + 1) == 221
assert sum(1 for i in diff_offs if i < 0xC000) == 251
assert sum(1 for i in diff_offs if 0x181E2 <= i < 0x181F6) == 10
assert sum(1 for i in diff_offs if i >= 0x181F6) == 3
assert [hex(i) for i in diff_offs if i >= 0x181F6] == ['0x1d044', '0x1d045', '0x1d048']
assert [struct.unpack_from('<h', e24, 0x2B00 + 2 * i)[0] for i in range(8)] == \
       [-1400, -1400, 594, 594, -1400, -1400, 405, 405]
odd80 = [i for i in diff_offs if 0x5020 <= i < 0x5198]
assert odd80 == [i for i in range(0x5021, 0x5198, 2)
                 if i not in (0x50D9, 0x50DB, 0x50DD, 0x50DF)] and len(odd80) == 184
assert all(e24[i] == 0x80 for i in odd80)
assert all(e24[i] == 0 for i in (0x50D9, 0x50DB, 0x50DD, 0x50DF))
assert (e23[0x4A9D], e24[0x4A9D]) == (0x70, 0x60)
assert (e23[0x5007], e24[0x5007]) == (0, 1)
assert (e23[0xACF8], e24[0xACF8]) == (0, 5)
assert (e23[0xB5A2], e24[0xB5A2]) == (0, 1)
assert struct.unpack_from('<H', e23, 0x1D044)[0] == 1000
assert struct.unpack_from('<H', e24, 0x1D044)[0] == 244
assert any(0x6130 <= i <= 0x613A for i in diff_offs)
a23 = next(PLAIN.joinpath('v23_plain').glob('*_eep_adj.bin')).read_bytes()
a24 = next(PLAIN.joinpath('v24_plain').glob('*_eep_adj.bin')).read_bytes()
assert [i for i, (x, y) in enumerate(zip(a23, a24)) if x != y] == [0x18843]
assert (a23[0x18843], a24[0x18843]) == (0xFF, 0x0F)
vd103_hits = qword_scan(scan_files, [
    ('vd0103', EBS + 0x2B00, EBS + 0x2B20), ('vd0103', EBS + 0x4A9D, EBS + 0x4A9E),
    ('vd0103', EBS + 0x5007, EBS + 0x5008), ('vd0103', EBS + 0x6130, EBS + 0x613C),
    ('vd0103', EBS + 0xACF8, EBS + 0xACF9), ('vd0103', EBS + 0xB5A2, EBS + 0xB5A3),
    ('vd0103', EBS + 0x1D044, EBS + 0x1D046), ('vd0103', EBS + 0x18843, EBS + 0x18844),
])
assert vd103_hits == [], vd103_hits[:5]

# ---------- VDSEM-0107：V2.4→V2.5/V2.5→V2.6 应用大改 ----------
app_sz = {}
for v in (24, 25, 26):
    app_sz[v] = struct.unpack_from('<I', rd(f'work/upd_tools/out/v{v}_plain/06_compress_pr.bin'), 0)[0]
assert (app_sz[24], app_sz[25], app_sz[26]) == (36097920, 36114560, 36053504)
assert app_sz[25] - app_sz[24] == 16640 and app_sz[26] - app_sz[25] == -61056
for x, y in ((24, 25), (25, 26), (24, 26)):
    d = [i for i, (a, b) in enumerate(zip(eep(x), eep(y))) if a != b]
    assert len(d) == 8 and all(0x181E2 <= i < 0x181F6 for i in d), (x, y, d)

anchors = {r['v'] + '->' + r['w']: r for r in csv.DictReader(
    open(BASE443 / '19_应用版本/anchors.csv', encoding='utf-8-sig'))}
for key, pct, code in (('24->25', 64.55, 7695024), ('25->26', 74.95, 11312694)):
    r = anchors[key]
    assert r['pct'] == str(pct) and int(r['code']) == code and int(r['data']) == 4194304
code_mib = 18 * 1024 * 1024
assert round(7695024 * 100 / code_mib, 2) == 40.77
assert round(11312694 * 100 / code_mib, 2) == 59.94

# ---------- 结果与目标 ----------
row_common = [
    ("EEB-0015", "校准表小端字段、长度或边界", "限定",
     "RTOS内发现本区指针表：V27 rtos.bin 0x1372D0为eep+0x14C60指针，0x1372D8起12个绝对指针依次指向eep+0x14EF2…0x16B38（步长0x292=658 B；V21–V27同目标值；05_program.bin +0x200即RTOS，同表在0x1374D8）。故12×658 B记录起于0x14EF2而非0x14DBE，末条止于0x16DCA；0x14DBE–0x14EF2为308 B前置块、0x16DCA–0x16E20为86 B尾部，均不在12指针目标内。记录内为首条[0,1,2,4,6,12,1152,1600,3008,4672,…]的u16混合序列；按ISO/模式分档的物理轴、字段名及RTOS代码侧使用点仍未证，保留限定。",
     "work/upd_tools/out/v27_plain/18_eep_fix.bin@0x14DBE..0x16E20; work/unpacked/rtos/rtos.bin@0x1372D0..0x137338; work/upd_tools/out/v27_plain/05_program.bin@0x1374D0..0x137538"),
    ("EEPR-0085", "校准表小端字段、长度或边界", "未决",
     "13版xtk组件均131,072 B全零（SHA-256前16 fa43239bcee7b97c）；X区导出65,536 B（work/eeprom_sd/S5M2XX.bin=work/eeprom/S5M2XX_xtk.bin=work/eeprom/eep_xtk_64k.bin，SHA-256前16 ec194eabac943096）、4,783非零字节，内部以0x40为基本周期（0x0–0x1c、0x40–0x5c、0x80–0x9c、0x100–0x11c…，≥16 B非零段167段）。与F/A/U/eep_ow任一半区（0–64 KiB或64–128 KiB）逐字节相同非零字节最多9，不能由内容定位其对应模板前半/后半或A/B槽；另64 KiB仍未知。保留未决；缺口=第二台机/工厂128 KiB X区导出或模板槽位布局。",
     "work/eeprom_sd/S5M2XX.bin; work/eeprom/S5M2XX_xtk.bin; work/eeprom/eep_xtk_64k.bin; work/upd_tools/out/v{11..15,20..27}_plain/*_xtk.bin"),
    ("EEPR-0086", "校准表小端字段、长度或边界", "未决",
     "13版eep_ow_a与eep_ow_b逐字节相同（V11–V15前12位3ba279f05cee；V20–V27前12位24455f01ae33）；eep_act_a/b（非零字节仅在0x1fe/0x1ff）与eep_exp_a/b亦逐字节相同。全V27组件8 B字面量扫描：eep_ow_a基址0x10F810000共1,984处（app 1,891、postboot3 51、postboot5 23、postboot1 19），eep_ow_b基址0x10F830000共3处（postboot5 2、app 1）；loader1/RTOS/kernel/05_program为0。静态引用仍强烈偏向A槽，但两模板相同且无启动/引导/运行期激活选择证据，无法判定U落A槽还是B槽；保留未决。",
     "work/upd_tools/out/v{11..15,20..27}_plain/*_eep_ow_{a,b}.bin; work/{compress_pr_app.bin,upd_tools/out/v27_plain/07_postboot1_r.bin,09_postboot3_r.bin,11_postboot5_r.bin}"),
    ("EET-0066", "R2 边界与未决", "未决",
     "字段语义命名（分档轴/字段名）未证；0x1A000–0x1BC00与头段0x00000–0x17E00不在本包；R6（0x1E400–0x20000）13版逐字节冻结。按统一VA基址0x10F870000对V27全组件（含app/loader/RTOS/kernel/postboot）做8 B对齐qword扫描，无任何指针落入eep+0x1E400–0x20000；消费者仍未定位，保留未决。缺口=运行期/DSP或非指针偏移访问证据。",
     "work/upd_tools/out/v27_plain/18_eep_fix.bin; work/upd_tools/out/v{11..15,20..27}_plain/*_eep_fix.bin"),
    ("VDSEM-0101", "语义未决项", "未决",
     "汇总项。静态侧已补：0102（V2.1–V2.3等价光圈函数不读0x5C26，V2.4+才读；静态eep V20–V23的0x5C26/5C40/5C7E/5DB8=0/800/800/0，V24–V27=800/1800/1800/100）、0104（V2.7五处新值均定位消费者）、0105（V2.2菜单+25与mp4lite串）、0106（V27 DMS/XLR串与4ch基础设施）。仍未决：0x5C28/0x18843消费者、V2.5/V2.6修复函数、V2.2 MP4-lite/3.8K运行可用性、V2.7 4ch/DMS实际启用及0x5C26运行效果；静态字节不能替代运行期验证。",
     "work/upd_tools/out/v{20..27}_plain/*_eep_fix.bin; 36_版本固件未决/rid.csv; 48-vd-semantic/rows.csv"),
    ("VDSEM-0103", "普通校准版本差分", "未决",
     "V2.3→V2.4 eep_fix差264 B/221段：0x0000–0xBFFF 251 B、版本窗口[0x181E2,0x181F6) 10 B、尾部3 B（0x1D044/45/48）。关键新值：0x2B00起8×i16=(-1400,-1400,594,594,-1400,-1400,405,405)；0x5021–0x5197奇数偏移184处置0x80（0x50D9/DB/DD/DF仍为0）；0x4A9D 0x70→0x60、0x5007 0→1、0x6130–0x613A新增、0xACF8 0→5、0xB5A2 0→1、0x1D044 u16 1000→244；相邻eep_adj 0x18843 FF→0F。V27全组件8 B指针扫描未见指向这些字段的绝对指针，app/RTOS指令立即数扫描无唯一消费者；字段物理含义与消费者仍未证；保留未决。",
     "work/upd_tools/out/v23_plain/17_eep_fix.bin; work/upd_tools/out/v24_plain/18_eep_fix.bin; work/upd_tools/out/v27_plain/18_eep_fix.bin"),
    ("VDSEM-0107", "语义未决项", "未决",
     "V2.4→V2.5 app 36,097,920→36,114,560 B（+16,640 B），对齐相同64.55%；V2.5→V2.6 36,114,560→36,053,504 B（−61,056 B），相同74.95%；代码区0–18 MiB相同率40.77%/59.94%（7,695,024/11,312,694 B），数据区24–28 MiB均100%（4,194,304 B）。V2.4→V2.6 eep_fix仅版本窗口8 B差（0x181E2..0x181F3），app无符号表/DWARF，现有块对齐未映射到函数，官方“录像停止/环状噪声/四角缺失”修复未定位；保留未决。缺口=函数级对齐/反编译或运行期A/B验证。",
     "work/upd_tools/out/v{24,25,26}_plain/06_compress_pr.bin; 19_应用版本/anchors.csv; 19_应用版本/images.csv"),
]

VC_DETAIL = (
    "24 B记录即Linux arm64内核.rela.dyn的ELF64重定位项（Elf64_Rela）：{u64 r_offset; u64 r_info; u64 r_addend}，"
    "中字段恒0x403=R_AARCH64_RELATIVE（r_info低32位，sym=0），不是普通常量。表起于0xAE9D98（__per_cpu_end；VA 0xffffff8008b69d98），"
    "非0xAE9E10（那是第6条/index 5，r_offset=regoffset_table、r_addend=x0串）；V27有效项52,579条至0xC1DEE0，"
    "其后8,024条全零24 B槽至0xC4CF20，再0x30E0对齐至_data 0xC50000；__rela_size=0x163188=60,603槽。"
    "消费者为__relocate_kernel@0x6EA2B4（V21–V27同址同字节）：以字面量__rela_offset=0xB69D98、__rela_size=0x163188逐条执行"
    "ldp x11,x12,[x9],#24; ldur x13,[x9,#-8]; cmp w12,#0x403; str x13+x23→[x11+x23]（x23=KASLR偏移；本内核CONFIG_RANDOMIZE_BASE=n，x23=0）。"
    "故该表用于启动期把r_addend写到r_offset处8 B字面量：首条r_offset=0x6EA000（kimage_vaddr）、r_addend=KIMAGE_VADDR 0xffffff8008000000；"
    "第2–5条依次写__secondary_switched/__primary_switched/_cpu_resume/vectors字面量；第6–35条为regoffset_table的x0..x29名串指针。"
    "表外无qword指向表（表由__rela_offset字面量定位）；r_offset与r_addend均无一条落在表内（更正36“首/次指针可指向表内”）。"
    "V21–V27同址同长且r_info恒0x403；V23有702条与其余六版不同，其余六版逐条相同。"
    "更正原登记0xAE9E10/约658条/“rodata指针+0x403常量”表述，用途与字段语义已由内核代码+链接结构闭合。"
)
VC_SOURCE = ("work/upd_tools/out/v21..27_plain/05_program.bin#3解压后0xAE9D98–0xC50000; "
             "work/unpacked/kernel/Image@0x6EA2B4..0x6EA328; work/unpacked/kernel/kallsyms.csv; "
             "work/oss/vanilla/linux-4.19.124/arch/arm64/kernel/{head.S,vmlinux.lds.S}")

TARGETS = [
    ("EEB-0015", "eep_fix", "0x14DBE", "308 B前置块首"),
    ("EEB-0015", "eep_fix", "0x14EF2", "12条658 B记录首（RTOS指针目标0）"),
    ("EEB-0015", "eep_fix", "0x16DCA", "末条记录结束/86 B尾起"),
    ("EEB-0015", "rtos", "0x1372D0", "eep+0x14C60头指针"),
    ("EEB-0015", "rtos", "0x1372D8", "12条记录指针表首（V27）"),
    ("EEB-0015", "05_program", "0x1374D8", "同一指针表（RTOS@+0x200）"),
    ("EEPR-0085", "eep_xtk", "0x0", "13版xtk全零模板"),
    ("EEPR-0085", "X_export", "0x0", "X 64 KiB导出（0x40周期结构）"),
    ("EEPR-0086", "eep_ow", "0x0", "13版A/B模板逐字节相同"),
    ("EEPR-0086", "app", "0x0", "eep_ow_a字面量1,891处/eep_ow_b 1处"),
    ("EEPR-0086", "postboot1_r", "0x0", "eep_ow_a字面量19处"),
    ("EEPR-0086", "postboot3_r", "0x0", "eep_ow_a字面量51处"),
    ("EEPR-0086", "postboot5_r", "0x0", "eep_ow_a 23处/eep_ow_b 2处"),
    ("EET-0066", "eep_fix", "0x1E400", "R6首"),
    ("EET-0066", "eep_fix", "0x20000", "R6尾"),
    ("VDSEM-0101", "eep_fix", "0x5C26", "V20–V23=0；V24–V27=800"),
    ("VDSEM-0101", "eep_fix", "0x5C40", "V20–V23=800；V24–V27=1800"),
    ("VDSEM-0101", "eep_fix", "0x5C7E", "V20–V23=800；V24–V27=1800"),
    ("VDSEM-0101", "eep_fix", "0x5DB8", "V20–V23=0；V24–V27=100"),
    ("VDSEM-0103", "eep_fix", "0x2B00", "V2.3→V2.4新增8×i16"),
    ("VDSEM-0103", "eep_fix", "0x5021", "奇数偏移184处置0x80（至0x5197；0x50D9/DB/DD/DF为0）"),
    ("VDSEM-0103", "eep_fix", "0x6130", "新增字节段至0x613A"),
    ("VDSEM-0103", "eep_fix", "0x1D044", "u16 1000→244"),
    ("VDSEM-0103", "eep_adj", "0x18843", "FF→0F"),
    ("VDSEM-0107", "app", "0x0", "V2.4→V2.5 +16,640 B；V2.5→V2.6 −61,056 B"),
    ("VDSEM-0107", "eep_fix", "0x181E2", "V2.4→V2.6仅版本窗口8 B"),
    ("VDC-0288", "kernel", "0xAE9D98", ".rela.dyn首（__per_cpu_end）"),
    ("VDC-0288", "kernel", "0xC1DEE0", "52,579条0x403有效项末尾"),
    ("VDC-0288", "kernel", "0xC4CF20", "__rela_size结束（含8,024条零槽）"),
    ("VDC-0288", "kernel", "0x6EA2B4", "__relocate_kernel"),
    ("VDC-0288", "kernel", "0x6EA310", "__rela_offset=0xB69D98字面量"),
    ("VDC-0288", "kernel", "0x6EA314", "__rela_size=0x163188字面量"),
    ("VDC-0288", "kernel", "0x6EA000", "首条r_offset（kimage_vaddr）"),
    ("VDC-0288", "kernel", "0x6EA318", "__secondary_switched字面量"),
    ("VDC-0288", "kernel", "0x6EA320", "__primary_switched字面量"),
    ("VDC-0288", "kernel", "0xC50000", "_data/__init_end对齐终点"),
]


def write_csv(path, header, rows):
    with open(path, 'w', encoding='utf-8', newline='') as f:
        w = csv.writer(f)
        w.writerow(header)
        w.writerows(rows)


def verify(rows_rid, rows_ver, rows_tgt):
    assert len(rows_rid) == 7 and {r[0] for r in rows_rid} == sel_rid
    assert len(rows_ver) == 1 and rows_ver[0][0] == 'VDC-0288'
    allowed = {'吻合', '限定', '差异', '未决', '跳过'}
    for r in rows_rid + rows_ver:
        assert len(r) == 5 and all(str(x).strip() for x in r), r[0]
        assert r[2] in allowed, r[0]
        for x in r:
            s = str(x)
            assert '\n' not in s and '\r' not in s, r[0]
            assert '/Users/' not in s and 'D:\\' not in s and 'http' not in s, r[0]
            assert not re.search(r'[0-9a-fA-F]{32,}', s), r[0]
        src = r[4]
        assert 'work/' in src or 'analysis/' in src, r[0]
    for r in rows_tgt:
        assert len(r) == 4 and all(str(x).strip() for x in r), r
        assert r[0] in sel_rid or r[0] == 'VDC-0288', r
        assert re.fullmatch(r'0x[0-9A-Fa-f]+', r[2]), r
    assert len(rows_tgt) == len(TARGETS)


def main():
    rows_rid = [list(x) for x in row_common]
    rows_ver = [["VDC-0288", "kernel 24 B 记录字段语义", "差异", VC_DETAIL, VC_SOURCE]]
    rows_tgt = [list(x) for x in TARGETS]
    verify(rows_rid, rows_ver, rows_tgt)

    files = {
        'rid.csv': (['rid', 'test', 'result', 'detail', 'source'], rows_rid),
        'version.csv': (['rid', 'test', 'result', 'detail', 'source'], rows_ver),
        'targets.csv': (['rid', 'module', 'offset', 'topic'], rows_tgt),
    }
    if '--check' in sys.argv:
        for name, (header, rows) in files.items():
            tmp = OUT / (name + '.tmp')
            write_csv(tmp, header, rows)
            same = tmp.read_bytes() == (OUT / name).read_bytes()
            tmp.unlink()
            assert same, f'{name} differs'
        print('CHECK PASS')
        return
    for name, (header, rows) in files.items():
        write_csv(OUT / name, header, rows)
    print('rid.csv', len(rows_rid), Counter(r[2] for r in rows_rid))
    print('version.csv', len(rows_ver), Counter(r[2] for r in rows_ver))
    print('targets.csv', len(rows_tgt))
    print('hashes', {n: sha((OUT / n).read_bytes())[:16] for n in files})
    print('PASS')


if __name__ == '__main__':
    main()
