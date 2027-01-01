#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""51_IFD0未决 离线复算/自检（只读本仓库文件；不联网、不碰设备/模拟器）。

用法：.venv-mac/bin/python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/51_IFD0未决/复算.py
"""
import csv, hashlib, os, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
D = ROOT / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/51_IFD0未决'
MAIN = ROOT / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv'
V27 = ROOT / 'work/upd_tools/out/v27_plain'
APP = ROOT / 'work/compress_pr_app.bin'
RTOS = ROOT / 'rtos_x27.bin'
SUBS = ROOT / 'work/program_decomp/sub'
R0 = ROOT / 'work/v11v27/rootfs/v27_img5'
R1 = ROOT / 'work/v11v27/rootfs/v27_img6'
S5M2_DIR = ROOT / 'work/featurerm'
WRONG49 = ROOT / 'analysis/out/comps_WRONG_OFFSET_20261123/49_grid_data.bin'

RIDS = ['EXIF2-0194', 'MED-0894', 'MED-8044', 'MED-0897', 'MISC-0119']
checks = []

def ck(name, cond, msg=''):
    checks.append((name, bool(cond), msg))
    print(('PASS ' if cond else 'FAIL ') + name + ((' | ' + str(msg)) if msg and not cond else ''))

def rd(p):
    return Path(p).read_bytes()

def u32(b, o):
    return struct.unpack_from('<I', b, o)[0]

# 1. 主表与 rid.csv / targets.csv
with open(MAIN, encoding='utf-8-sig', newline='') as f:
    mainrows = list(csv.DictReader(f))
mainmap = {r['RID']: r for r in mainrows}
ck('主表 5 条未决 RID 均存在', all(r in mainmap for r in RIDS), str([r for r in RIDS if r not in mainmap]))
ck('主表 5 条当前均为未决', all(mainmap[r]['总体结论'] == '未决' for r in RIDS),
   str({r: mainmap[r]['总体结论'] for r in RIDS}))

with open(D / 'rid.csv', encoding='utf-8-sig', newline='') as f:
    rr = list(csv.reader(f))
ck('rid.csv 五列表头', rr[0] == ['rid', 'test', 'result', 'detail', 'source'], str(rr[0]))
ridrows = rr[1:]
ck('rid.csv 5 行且覆盖 5 RID', len(ridrows) == 5 and {r[0] for r in ridrows} == set(RIDS) and len({r[0] for r in ridrows}) == 5,
   str([r[0] for r in ridrows]))
ck('rid.csv 无空字段且结果合法', all(len(r) == 5 and r[1].strip() and r[2] in {'吻合', '差异', '限定', '未决'} and r[3].strip() and r[4].strip() for r in ridrows))
ck('rid.csv 5 条均为未决（与主表一致）', all(r[2] == mainmap[r[0]]['总体结论'] for r in ridrows))
ck('rid.csv 关键新证据落盘', all(any(x in r[3] for r in ridrows) for x in ['0x99ADE4', 'prefab 0x18', '0x1E2D080', '0x9FE0000']))

with open(D / 'targets.csv', encoding='utf-8-sig', newline='') as f:
    tr = list(csv.DictReader(f))
ck('targets.csv 四列表头', list(tr[0].keys()) == ['rid', 'module', 'offset', 'topic'], str(list(tr[0].keys())))
ck('targets.csv 覆盖 5 RID 且每 RID 至少 1 行', {r['rid'] for r in tr} == set(RIDS) and all(any(r['rid'] == x for r in tr) for x in RIDS))
app = rd(APP)
pb1 = rd(V27 / '07_postboot1_r.bin')
pb1_2 = rd(V27 / '12_postboot1_r_2.bin')
pb3 = rd(V27 / '09_postboot3_r.bin')
pb3_2 = rd(V27 / '13_postboot3_r_2.bin')
pb5 = rd(V27 / '11_postboot5_r.bin')
rtos = rd(RTOS)
c49 = rd(ROOT / 'analysis/comps/49_grid_data.bin')
sizes = {'app': len(app), 'pb1': len(pb1), 'pb1_2': len(pb1_2), 'pb3': len(pb3),
         'pb3_2': len(pb3_2), 'pb5': len(pb5), 'rtos': len(rtos), 'comp49': len(c49)}
bad = []
for r in tr:
    off, mod = r['offset'], r['module']
    if not off.startswith('0x') or mod not in sizes:
        continue
    if int(off, 16) >= sizes[mod]:
        bad.append((r['rid'], mod, off, sizes[mod]))
ck('targets.csv 可校验偏移均在文件内', not bad, str(bad[:5]))
ck('targets.csv 关键站点均收录', all(any(r['module'] == m and r['offset'] == o for r in tr)
   for m, o in [('app', '0x99ADE4'), ('app', '0x99ADE8'), ('app', '0x99AE00'), ('app', '0xD81180'),
                ('pb3', '0x4C3B30'), ('pb3_2', '0x89B4C8'), ('rtos', '0x18D008'), ('app', '0x1E2D080'), ('comp49', '0x0')]))

# 2. 组件 / 模板 / 根文件系统扫描
def tok(d, s):
    return d.count(s)

ck('app 字面量负结果与唯一命中', tok(app, b'II*\x00') == 0 and tok(app, b'MM\x00*') == 0 and tok(app, b'Exif\x00\x00') == 1
   and tok(app, b'jpeg_header') == 1 and tok(app, b'LJPEG') == 0 and tok(app, b'grid_data') == 1)
ck('RTOS 无 TIFF/Exif/jpeg_header/DNG/grid_data 字面量', all(tok(rtos, s) == 0 for s in [b'II*\x00', b'MM\x00*', b'Exif\x00\x00', b'jpeg_header', b'DNG', b'LJPEG', b'grid_data']))
ck('pb1 模板计数 II*23/Exif23', tok(pb1, b'II*\x00') == 23 and tok(pb1, b'Exif\x00\x00') == 23 and tok(pb1, b'MM\x00*') == 0)
ck('pb1_2 独立 TIFF 1 份（无 Exif）', tok(pb1_2, b'II*\x00') == 1 and tok(pb1_2, b'Exif\x00\x00') == 0)
ck('pb3 无 Exif 模板，仅 makeJpegHeader RTTI 与 .DNG 扩展名', tok(pb3, b'Exif\x00\x00') == 0 and tok(pb3, b'makeJpegHeader') == 1 and tok(pb3, b'II*\x00') == 0 and tok(pb3, b'DNG') == 3)
ck('pb3_2 单处 Exif\\0\\0', tok(pb3_2, b'Exif\x00\x00') == 1 and tok(pb3_2, b'II*\x00') == 0)
ck('pb5 模板计数 II*5+MM*4=9 Exif', tok(pb5, b'II*\x00') == 5 and tok(pb5, b'MM\x00*') == 4 and tok(pb5, b'Exif\x00\x00') == 9)
def has(blob, off, s):
    return blob[off:off + len(s)] == s
ck('关键串偏移一致', has(app, 0x1DBAA60, b'Exif') and has(app, 0x1DBAA68, b'jpeg_header.c')
   and has(pb3, 0x57FF7E, b'makeJpegHeader') and has(pb3_2, 0x89B4C8, b'Exif\x00\x00')
   and pb1[0x315DA0:0x315DB0] == bytes.fromhex('ffd8ffe1135045786966000049492a00')
   and pb1[0x567940:0x567950] == bytes.fromhex('ffd8ffe12d7745786966000049492a00'))
ck('pb3 片段访问器/填充函数入口字节一致', pb3[0x4C3B30:0x4C3B34] == bytes.fromhex('f353bda9')
   and pb3[0x4C3BA0:0x4C3BA4] == bytes.fromhex('f353bda9') and pb3[0x4C3C10:0x4C3C14] == bytes.fromhex('f353bda9')
   and pb3[0x4C3C80:0x4C3C84] == bytes.fromhex('f353bda9') and pb3[0x4C3CF0:0x4C3CF4] == bytes.fromhex('f353bda9')
   and pb3[0x4C3D60:0x4C3D64] == bytes.fromhex('f353bda9'))

# kernel / rootfs
ker = rd(SUBS / '03_kernel.uncompressed.bin')
ck('kernel DNG=1（kallsyms 残留），无 TIFF/Exif/grid_data', tok(ker, b'DNG') == 1 and all(tok(ker, s) == 0 for s in [b'II*\x00', b'MM\x00*', b'Exif\x00\x00', b'grid_data']))
rf_files, rf_bytes = 0, 0
rf_hits = {m: [] for m in [b'II*\x00', b'MM\x00*', b'Exif\x00\x00', b'jpeg_header', b'DNG', b'LJPEG', b'grid_data']}
for root in (R0, R1):
    for dp, dn, fn in os.walk(root, followlinks=False):
        for f in fn:
            p = Path(dp) / f
            if p.is_symlink() or not p.is_file():
                continue
            try:
                d = p.read_bytes()
            except OSError:
                continue
            rf_files += 1
            rf_bytes += len(d)
            for m in rf_hits:
                if m in d:
                    rf_hits[m].append((p.name, d.count(m)))
ck('V27 rootfs0+1 扫描规模 1,364 文件/54,642,592 B', rf_files == 1364 and rf_bytes == 54642592, f'{rf_files}/{rf_bytes}')
ck('rootfs 无 II*/MM*/Exif/jpeg_header/grid_data', all(not rf_hits[m] for m in [b'II*\x00', b'MM\x00*', b'Exif\x00\x00', b'jpeg_header', b'grid_data']))
ck('rootfs DNG 7 处（psm 1、dlna 6）', sum(c for _, c in rf_hits[b'DNG']) == 7 and {n: c for n, c in rf_hits[b'DNG']} == {'psm': 1, 'dlna': 6}, str(rf_hits[b'DNG']))

# 3. 动态 TIFF 头 / JPEG 读取器 / DNG 分支指令
try:
    from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    BASE = 0x11CA36000
    def ins(off, n=1):
        return list(md.disasm(app[off:off + 4 * n], BASE + off))
    i0 = ins(0x99AD90); i1 = ins(0x99ADE4, 2)
    ck('0x99AD90 为独立 TIFF 块写者入口（stp 帧）', i0 and i0[0].mnemonic == 'stp')
    ck('0x99ADE4/E8 动态拼 II*\\0（movz/movk）',
       i1[0].mnemonic == 'mov' and '#0x4949' in i1[0].op_str and i1[1].mnemonic == 'movk' and '#0x2a, lsl #16' in i1[1].op_str,
       str([(x.mnemonic, x.op_str) for x in i1]))
    i2 = ins(0x99AE00)
    ck('0x99AE00 stp 写入 TIFF 头', i2 and i2[0].mnemonic == 'stp' and '[x19]' in i2[0].op_str and 'w0' in i2[0].op_str)
    i3 = ins(0x999948, 2)
    ck('0x999948 读取侧比较 #0x4949', i3[0].mnemonic == 'mov' and '#0x4949' in i3[0].op_str and i3[1].mnemonic == 'cmp')
    i4 = ins(0x7581B8); i5 = ins(0x758278)
    ck('0x7581B8/0x758278 读取侧 #0x4d4d 分支', all(x and x[0].mnemonic == 'mov' and '#0x4d4d' in x[0].op_str for x in (i4, i5)))
    j0 = ins(0xD81174); j1 = ins(0xD81180, 3)
    ck('DNG 分支 0xD81174/0xD81180/0xD81188',
       j0[0].mnemonic == 'mov' and '#0x19' in j0[0].op_str
       and j1[0].mnemonic == 'cmp' and '#4' in j1[0].op_str
       and j1[1].mnemonic == 'mov' and '#0x18' in j1[1].op_str
       and j1[2].mnemonic == 'csel' and 'eq' in j1[2].op_str,
       str([(x.mnemonic, x.op_str) for x in j0 + j1]))
except Exception as ex:
    ck('Capstone 指令校验', False, repr(ex))

# DNG / RCM 字符串与 RCM 名表
ck('DNG 关键串偏移一致',
   has(app, 0x21A4EA7, b'raw_compress = %d (0:uncomp, 4:dng)')
   and has(app, 0x2187888, b'STL_DNG_RAW_ENCODE') and has(app, 0x21878A0, b'STL_DNG_RAW_DECODE')
   and has(app, 0x2187870, b'STL_RCM_RAW_DECODE') and has(app, 0x1D19C48, b'COMPRESSED_DNG')
   and has(app, 0x21A4B81, b'output:raw.dng') and has(app, 0x21A4C71, b'input:raw.dng')
   and has(app, 0x20B6318, b'RAW_DNG') and has(app, 0x20B62F8, b'RAW_RCM')
   and has(app, 0x20B68C8, b'eSMU_ATR_RAW_DNG') and has(app, 0x20B3630, b'DNG_%u')
   and has(app, 0x218FC18, b'Isp_common_RcmEncEnd') and has(app, 0x218FC30, b'Isp_common_RcmDecEnd')
   and has(app, 0x218FAAF, b'IM_STAT_RCM_Control_RcmMode') and has(app, 0x218FA36, b'iefw_isp_common_rcm.c'))
rnames = []
for i in range(80):
    s = rtos[0x18D008 + i * 0x32:0x18D008 + (i + 1) * 0x32].split(b'\x00')[0]
    if not s.startswith(b'R_RCM'):
        break
    rnames.append(s.decode())
ck('RTOS R_RCM 名表 67 条且含 ENC_TOTAL_SIZE', len(rnames) == 67 and has(rtos, 0x18DA68, b'RCM_ENC_TOTAL_SIZE')
   and any('HUFF' in x for x in rnames) and any('GM_' in x for x in rnames) and any('RCM_ENC' in x for x in rnames))

# 4. grid_data：全零、更新器名表、NAND 槽假阳性、错偏移旧样本
gfiles = [ROOT / f'work/upd_tools/out/v{v}_plain/49_grid_data.bin' for v in (24, 25, 26, 27)]
gfiles += [S5M2_DIR / f's5m2_v{v}_plain/49_grid_data.bin' for v in (34, 35, 36, 37)]
gok = all(p.exists() and p.stat().st_size == 2359296 and rd(p).count(0) == 2359296
          and hashlib.sha256(rd(p)).hexdigest() == '96a12deebdc8a3421e923d2fc00a649326f0b5167b48ffd231941a415777308c' for p in gfiles)
ck('8 份 grid_data（V2.4–2.7 + S5M2 V3.4–3.7）均 2,359,296 B 全 0 且 SHA 一致', gok)
ck('64^3*9 == 2,359,296', 64 ** 3 * 9 == 2359296)
# manifests
def mnames(vdir):
    m = __import__('json').loads((vdir / 'manifest.json').read_text())
    return m['records'], [r['name'] for r in m['records']]
m27, n27 = mnames(V27)
ck('V27 manifest 58 条/54 非空', len(m27) == 58 and sum(1 for r in m27 if r.get('size', 0) > 0) == 54)
r49 = next(r for r in m27 if r['index'] == 49)
ck('UPD#49 字段（grid_data/2,359,296/0x9FE0000/0x9EE7A00/flags2）',
   r49['name'] == 'grid_data' and r49['size'] == 2359296 and r49['logical'] == 0x9FE0000
   and r49['file_offset'] == 0x9EE7A00 and r49['flags'] == 2 and r49['status'] == 'plain')
_, n21 = mnames(ROOT / 'work/upd_tools/out/v21_plain')
_, n24 = mnames(ROOT / 'work/upd_tools/out/v24_plain')
ck('V21–V23 无 grid_data、V24–V27 有', 'grid_data' not in n21 and 'grid_data' in n24 and all('grid_data' in n for n in [n24, mnames(ROOT / 'work/upd_tools/out/v25_plain')[1], mnames(ROOT / 'work/upd_tools/out/v26_plain')[1], n27]))
ck('grid_data 仅 app 更新器名表 0x1E2D080 命中', app[0x1E2D080:0x1E2D08A] == b'grid_data\x00'
   and app[0x1E2D060:0x1E2D069] == b'lut_data\x00' and app[0x1E2D070:0x1E2D07A] == b'lut2_data\x00'
   and app.count(b'grid_data') == 1 and rtos.count(b'grid_data') == 0 and not rf_hits[b'grid_data'] and tok(ker, b'grid_data') == 0)
app_g = [m for m in [b'ce_display_param_check_grid', b'IM_DISP_Set_Grid', b'avio_get_lut MONW 9Grid'] if m in app]
ck('app 内 grid 相关串为显示/9Grid LUT 族', len(app_g) == 3 and has(app, 0x1CA79B0, b'avio_get_lut MONW 9Grid -> 17Grid interpolation Set') and b'avio_get_lut MONW 9Grid Set' in app)
# NAND 槽常量假阳性：app 0x14F20C6 是递增 u32 表 0x9F1/0x9FE 跨字子串
ck('0x9FE0000 命中为递增表跨字子串（0x9F1/0x9FE）',
   app.find(struct.pack('<I', 0x09FE0000)) == 0x14F20C6
   and u32(app, 0x14F20C0) == 0x9E4 and u32(app, 0x14F20C4) == 0x9F1
   and u32(app, 0x14F20C8) == 0x9FE and u32(app, 0x14F20CC) == 0xA0B)
# 旧错偏移样本
w49 = rd(WRONG49)
nz_first = next(i for i, b in enumerate(w49) if b)
ck('旧错偏移 49_grid_data 非全零但为伪影（zeros 1,314,811 / sha 75b52b47）',
   len(w49) == 2359296 and w49.count(0) == 1314811 and hashlib.sha256(w49).hexdigest()[:8] == '75b52b47' and nz_first == 0x140000)

# 5. 产物/README/边界
ck('目录仅四件且齐全', sorted(p.name for p in D.iterdir()) == ['README.md', 'rid.csv', 'targets.csv', '复算.py'])
readme = (D / 'README.md').read_text(encoding='utf-8')
ck('README 覆盖 5 RID 与四文件名', all(x in readme for x in RIDS + ['rid.csv', 'targets.csv', '复算.py', '0x99ADE4', '0x1E2D080', 'prefab 0x18']))
ck('README 明确只读边界', '离线静态只读' in readme and '未联网' in readme and '未接触真机/模拟器' in readme)

nfail = sum(1 for _, ok, _ in checks if not ok)
print(f'51_IFD0未决 自检: {len(checks) - nfail}/{len(checks)} PASS, {nfail} FAIL')
print(f'== {len(checks) - nfail}/{len(checks)} PASS, {nfail} FAIL ==')
sys.exit(1 if nfail else 0)
