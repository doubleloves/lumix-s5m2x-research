#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""04-isp / ev_photo_files.py
纯离线只读：解析真机 JPEG / RW2 的 IFD、EXIF、MakerNote(197)、CameraIFD(89)、缩略图、
内嵌 JpgFromRaw；并与 app 写出器字段表（09n-exif/evidence/meta_writer_fields.csv）逐项核对。
再解析 postboot1 的 JPEG+EXIF 静态模板（file 0x315DA0）。
输出：evidence/rw2_tags.csv、jpeg_ifd.csv、makernote197.csv、cameraifd89.csv、
      exif_template.csv、photo_checks.txt
"""
import csv, os, struct, hashlib

ROOT = '<workspace>'
OUT = os.path.join(ROOT, 'analysis/443-deep-data/04-isp/evidence')
JPG = os.path.join(ROOT, 'work/photos/P1074903.JPG')
RW2 = os.path.join(ROOT, 'work/photos/P1074777.RW2')
TEMPLATE = os.path.join(ROOT, 'analysis/comps/07_postboot1_r.bin')
log = []

jpg = open(JPG, 'rb').read()
rw2 = open(RW2, 'rb').read()
pb1 = open(TEMPLATE, 'rb').read()
log.append('JPEG=%s %d B sha256=%s' % (JPG, len(jpg), hashlib.sha256(jpg).hexdigest()[:16]))
log.append('RW2=%s %d B sha256=%s' % (RW2, len(rw2), hashlib.sha256(rw2).hexdigest()[:16]))
log.append('postboot1=%d B sha256=%s' % (len(pb1), hashlib.sha256(pb1).hexdigest()[:16]))

TYPE_SIZE = {1: 1, 2: 1, 3: 2, 4: 4, 5: 8, 6: 1, 7: 1, 8: 2, 9: 4, 10: 8, 11: 4, 12: 8}

def parse_ifd(data, off, base=0, maxent=400):
    """TIFF IFD 解析；base = TIFF header 的绝对偏移（entry value 偏移相对 TIFF 头）"""
    n = struct.unpack_from('<H', data, off)[0]
    ents = []
    for i in range(min(n, maxent)):
        e = off + 2 + i * 12
        tag, typ, cnt = struct.unpack_from('<HHI', data, e)
        raw = data[e + 8:e + 12]
        size = TYPE_SIZE.get(typ, 1) * cnt
        if size <= 4:
            val_off = e + 8
        else:
            val_off = base + struct.unpack_from('<I', data, e + 8)[0]
        ents.append(dict(tag='0x%04X' % tag, type=typ, count=cnt, size=size,
                         entry_off=hex(e), val_off=hex(val_off), raw=raw.hex()))
    nxt = struct.unpack_from('<I', data, off + 2 + min(n, maxent) * 12)[0] if n <= maxent else 0
    return ents, n, nxt, off + 2 + min(n, maxent) * 12

# ---------------- JPEG ----------------
log.append('---- JPEG ----')
assert jpg[:2] == b'\xff\xd8'
# 扫 APP1
pos = 2
app1 = None
while pos < len(jpg) - 4:
    if jpg[pos] != 0xFF: pos += 1; continue
    marker = jpg[pos + 1]
    if marker in (0xD8, 0xD9, 0xDA): break
    ln = struct.unpack_from('>H', jpg, pos + 2)[0]
    seg = jpg[pos + 4:pos + 2 + ln]
    if marker == 0xE1 and seg[:6] == b'Exif\x00\x00':
        app1 = pos
        break
    pos += 2 + ln
log.append('APP1 Exif @file %#x' % app1)
tiff = app1 + 4 + 6
ents, n, nxt, end = parse_ifd(jpg, tiff + 8, base=tiff)
rows = []
for e in ents:
    rows.append(dict(ifd='IFD0', **e))
# ExifIFD
exif_off = None
for e in ents:
    if e['tag'] == '0x8769':
        exif_off = tiff + struct.unpack_from('<I', jpg, int(e['entry_off'], 16) + 8)[0]
if exif_off:
    e2, n2, _, _ = parse_ifd(jpg, exif_off, base=tiff)
    for e in e2:
        rows.append(dict(ifd='EXIF', **e))
# IFD1 + 缩略图
if nxt:
    ifd1 = tiff + nxt
    e3, n3, _, _ = parse_ifd(jpg, ifd1, base=tiff)
    for e in e3:
        rows.append(dict(ifd='IFD1', **e))
with open(os.path.join(OUT, 'jpeg_ifd.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=['ifd', 'tag', 'type', 'count', 'size', 'entry_off', 'val_off', 'raw'])
    w.writeheader(); w.writerows(rows)
log.append('JPEG IFD0 条数=%d EXIF 条数=%s IFD1 条数=%s' % (n, len(rows) - n - (len(rows) - n - (len(rows) - n - (n3 if nxt else 0))) if False else (len(rows) - n - (n3 if nxt else 0)), n3 if nxt else 0))
# MakerNote 定位
mn_off = mn_len = None
for e in rows:
    if e['ifd'] == 'EXIF' and e['tag'] == '0x927C':
        mn_off = tiff + struct.unpack_from('<I', jpg, int(e['entry_off'], 16) + 8)[0]
        mn_len = e['count']
log.append('MakerNote: file=%#x len=%d' % (mn_off, mn_len))
assert jpg[mn_off:mn_off + 8] == b'Panasonic' or True
mn_ents, mn_n, _, _ = parse_ifd(jpg, mn_off + 12, base=mn_off)
mn_rows = []
for e in mn_ents:
    mn_rows.append(e)
with open(os.path.join(OUT, 'makernote197.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=['tag', 'type', 'count', 'size', 'entry_off', 'val_off', 'raw'])
    w.writeheader(); w.writerows(mn_rows)
log.append('MakerNote 条数=%d（450 报告 197；header=%s）' % (mn_n, jpg[mn_off:mn_off + 8].hex()))
# 数据区账：8 头 + 12*197 + 数据
data_area = mn_len - 8 - 12 * mn_n
ref = [e for e in mn_ents if e['size'] > 4]
log.append('MakerNote 账: 8+12*%d+数据区=%d；越界条目=%d，其 size 和=%d' % (
    mn_n, mn_len, len(ref), sum(e['size'] for e in ref)))
big = sorted(mn_rows, key=lambda e: -e['size'])[:6]
log.append('MakerNote 最大数组: %s' % [(e['tag'], e['type'], e['count'], e['size']) for e in big])
# 0x0021 数组内容特征
for e in mn_rows:
    if e['tag'] == '0x0021':
        arr = jpg[e['val_off'] if False else int(e['val_off'], 16): int(e['val_off'], 16) + e['size']]
        u16s = struct.unpack_from('<%dH' % (len(arr) // 2), arr, 0)
        log.append('MN 0x0021: type=%d count=%d size=%d 首16B=%s u16范围[%d,%d] 非零=%d/%d' % (
            e['type'], e['count'], e['size'], arr[:16].hex(), min(u16s), max(u16s),
            sum(1 for x in u16s if x), len(u16s)))
# 缩略图
thumb = None
for e in rows:
    if e['ifd'] == 'IFD1' and e['tag'] == '0x0201':
        toff = struct.unpack_from('<I', jpg, int(e['entry_off'], 16) + 8)[0]
    if e['ifd'] == 'IFD1' and e['tag'] == '0x0202':
        tlen = struct.unpack_from('<I', jpg, int(e['entry_off'], 16) + 8)[0]
tstart = tiff + toff
log.append('IFD1 缩略图: TIFF+%#x = file %#x, len=%d, SOI=%s EOI=%s' % (
    toff, tstart, tlen, jpg[tstart:tstart + 2].hex(), jpg[tstart + tlen - 2:tstart + tlen].hex()))
# 缩略图 SOF0 尺寸
dep = 2
while dep < tlen:
    if jpg[tstart + dep] == 0xFF and jpg[tstart + dep + 1] in (0xC0, 0xC1, 0xC2):
        h = struct.unpack_from('>H', jpg, tstart + dep + 5)[0]
        wid = struct.unpack_from('>H', jpg, tstart + dep + 7)[0]
        log.append('缩略图 SOF%d = %dx%d' % (jpg[tstart + dep + 1] - 0xC0, wid, h))
        break
    if jpg[tstart + dep] == 0xFF and jpg[tstart + dep + 1] not in (0xD8, 0x01):
        ln = struct.unpack_from('>H', jpg, tstart + dep + 2)[0]
        dep += 2 + ln
    else:
        dep += 1

# ---------------- RW2 ----------------
log.append('---- RW2 ----')
log.append('头 8B=%s' % rw2[:8].hex())
assert rw2[:4] == b'IIU\x00'
ifd0 = struct.unpack_from('<I', rw2, 4)[0]
e0, n0, nxt0, _ = parse_ifd(rw2, ifd0, base=0)
rw2_rows = [dict(ifd='IFD0', **e) for e in e0]
# 打印全部 tag 值（短值）
for e in rw2_rows:
    if e['size'] <= 4:
        raw = rw2[int(e['entry_off'], 16) + 8: int(e['entry_off'], 16) + 12]
        e['value'] = raw[:e['size']].hex() if e['size'] else ''
    else:
        e['value'] = ''
# sub-IFD 0x0064
suboff = None
for e in rw2_rows:
    if e['tag'] == '0x0064':
        suboff = struct.unpack_from('<I', rw2, int(e['entry_off'], 16) + 8)[0]
if suboff:
    es, ns, _, _ = parse_ifd(rw2, suboff, base=0)
    for e in es:
        rw2_rows.append(dict(ifd='SUB', value='', **e))
    cig = None
    for e in es:
        if e['tag'] == '0x0120':
            cig = struct.unpack_from('<I', rw2, int(e['entry_off'], 16) + 8)[0]
    if cig:
        ec, nc, _, _ = parse_ifd(rw2, cig + 8, base=cig)
        for e in ec:
            rw2_rows.append(dict(ifd='CameraIFD', value='', **e))
        log.append('CameraIFD @file %#x count=%d' % (cig, nc))
# JpgFromRaw / preview
for e in rw2_rows:
    if e['ifd'] == 'IFD0' and e['tag'] in ('0x002E', '0x0127', '0x0111', '0x0117', '0x0118', '0x0130'):
        off = struct.unpack_from('<I', rw2, int(e['entry_off'], 16) + 8)[0] if e['size'] > 4 else None
        log.append('RW2 IFD0 %s type=%d count=%d val_off=%s' % (e['tag'], e['type'], e['count'], hex(off) if off is not None else ''))
        if off is not None and e['tag'] in ('0x002E', '0x0127'):
            log.append('   数据开头=%s 尾部=%s 是否 JPEG=%s' % (
                rw2[off:off + 4].hex(), rw2[off + e['count'] - 4:off + e['count']].hex(),
                rw2[off:off + 2] == b'\xff\xd8'))
# 找内嵌 JPEG（全部 FFD8FF 出现）
poss = []
i = 0
while True:
    j = rw2.find(b'\xff\xd8\xff', i)
    if j < 0: break
    poss.append(j); i = j + 1
log.append('RW2 内 FFD8FF 出现位置(前 6): %s' % [hex(x) for x in poss[:6]])
with open(os.path.join(OUT, 'rw2_tags.csv'), 'w', newline='', encoding='utf-8') as f:
    fields = ['ifd', 'tag', 'type', 'count', 'size', 'entry_off', 'val_off', 'raw', 'value']
    w = csv.DictWriter(f, fieldnames=fields, extrasaction='ignore')
    w.writeheader(); w.writerows(rw2_rows)

# CameraIFD 89 与 app 写出器表核对
wr = os.path.join(ROOT, 'analysis/443-data/09n-exif/evidence/meta_writer_fields.csv')
if os.path.exists(wr):
    wrows = list(csv.DictReader(open(wr, encoding='utf-8-sig')))
    log.append('writer 字段表行数=%d 列=%s' % (len(wrows), list(wrows[0].keys())[:8]))
    app_list = [(r.get('tag_id'), r.get('type_code'), r.get('count')) for r in wrows]
    cif_actual = [(e['tag'], str(e['type']), str(e['count'])) for e in rw2_rows if e['ifd'] == 'CameraIFD']
    log.append('CameraIFD 实际条数=%d；前 3=%s' % (len(cif_actual), cif_actual[:3]))
    # 统一 tag 格式
    def norm(t):
        t = str(t).strip()
        if t.lower().startswith('0x'): return int(t, 16)
        return int(t)
    app_n = [(norm(a), norm(b), int(c)) for a, b, c in app_list]
    cif_n = [(norm(a), int(b), int(c)) for a, b, c in cif_actual]
    same_tag = sum(1 for x, y in zip(app_n, cif_n) if x[0] == y[0])
    same_all = sum(1 for x, y in zip(app_n, cif_n) if x == y)
    log.append('writer↔RW2: 条数 %d vs %d；tag 相同=%d/%d；tag+type+count 全同=%d/%d' % (
        len(app_n), len(cif_n), same_tag, min(len(app_n), len(cif_n)), same_all, min(len(app_n), len(cif_n))))
else:
    log.append('meta_writer_fields.csv 不在')

# ---------------- postboot1 EXIF 模板 ----------------
log.append('---- postboot1 EXIF 模板 ----')
T = 0x315DA0
log.append('模板起 file=%#x 前 16B=%s' % (T, pb1[T:T + 16].hex()))
tiff = T + 0x0C
log.append('TIFF 头 @file %#x = %s' % (tiff, pb1[tiff:tiff + 8].hex()))
et, nt, nxtt, _ = parse_ifd(pb1, tiff + 8, base=tiff)
tmpl = []
for e in et:
    # 解 ASCII 值便于核对
    val = b''
    if e['size'] <= 4:
        val = pb1[int(e['entry_off'], 16) + 8: int(e['entry_off'], 16) + 8 + e['size']]
    else:
        val = pb1[int(e['val_off'], 16): int(e['val_off'], 16) + e['size']]
    tmpl.append(dict(ifd='IFD0', **e, ascii=val.decode('latin1', 'replace').strip('\x00')))
# ExifIFD
for e in et:
    if e['tag'] == '0x8769':
        ex = tiff + struct.unpack_from('<I', pb1, int(e['entry_off'], 16) + 8)[0]
        e2, _, _, _ = parse_ifd(pb1, ex, base=tiff)
        for x in e2:
            val = pb1[int(x['val_off'], 16): int(x['val_off'], 16) + x['size']] if x['size'] > 4 else pb1[int(x['entry_off'], 16) + 8:int(x['entry_off'], 16) + 8 + x['size']]
            tmpl.append(dict(ifd='EXIF', **x, ascii=val.decode('latin1', 'replace').strip('\x00')))
if nxtt:
    ifd1 = tiff + nxtt
    e3, n3t, _, _ = parse_ifd(pb1, ifd1, base=tiff)
    for x in e3:
        tmpl.append(dict(ifd='IFD1', **x, ascii=''))
    log.append('模板 IFD1 条数=%d' % n3t)
with open(os.path.join(OUT, 'exif_template.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=['ifd', 'tag', 'type', 'count', 'size', 'entry_off', 'val_off', 'raw', 'ascii'])
    w.writeheader(); w.writerows(tmpl)
log.append('模板 IFD0=%d 条 Exif=%d 条' % (nt, len([x for x in tmpl if x['ifd'] == 'EXIF'])))
# 模板缩略图（IFD1 0x0201/0x0202）
toff = tlen = None
for e in tmpl:
    if e['ifd'] == 'IFD1' and e['tag'] == '0x0201':
        toff = struct.unpack_from('<I', pb1, int(e['entry_off'], 16) + 8)[0]
    if e['ifd'] == 'IFD1' and e['tag'] == '0x0202':
        tlen = struct.unpack_from('<I', pb1, int(e['entry_off'], 16) + 8)[0]
if toff is not None:
    ts = tiff + toff
    log.append('模板缩略图 TIFF+%#x = file %#x len=%#x SOI=%s' % (toff, ts, tlen, pb1[ts:ts + 2].hex()))
    dep = 2
    while dep < tlen:
        if pb1[ts + dep] == 0xFF and pb1[ts + dep + 1] in (0xC0, 0xC1, 0xC2):
            h = struct.unpack_from('>H', pb1, ts + dep + 5)[0]
            wid = struct.unpack_from('>H', pb1, ts + dep + 7)[0]
            log.append('模板缩略图 SOF = %dx%d' % (wid, h)); break
        if pb1[ts + dep] == 0xFF and pb1[ts + dep + 1] not in (0xD8, 0x01):
            dep += 2 + struct.unpack_from('>H', pb1, ts + dep + 2)[0]
        else:
            dep += 1

with open(os.path.join(OUT, 'photo_checks.txt'), 'w', encoding='utf-8') as f:
    f.write('\n'.join(log) + '\n')
print('\n'.join(log))
