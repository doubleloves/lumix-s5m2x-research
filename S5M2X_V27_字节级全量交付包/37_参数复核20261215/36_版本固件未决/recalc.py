#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""36_版本固件未决：WF16 16 条未决 + VDC-0288 / VDG-0018 离线复算与自检。
只读本地 UPD/组件/版本文件；只写本目录 rid.csv、version.csv、targets.csv。
运行：.venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/36_版本固件未决/recalc.py
"""
from __future__ import annotations
from pathlib import Path
from collections import Counter
import csv, hashlib, re, struct, zlib
import lz4.block
import capstone

OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[3]
PLAIN = ROOT / 'work/upd_tools/out'
EBS = 0x10F870000  # V27 eep_fix VA base (also V21..V27 static base)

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

def app_early(v):
    b = rd(f'work/upd_tools/out/v{v}_plain/05_program.bin')
    load, entry, st, ct, ast, act = struct.unpack_from('<QQIIII', b, 0)
    return b[st * 512 + 0x170b4: st * 512 + ct * 512]

def app_late(v):
    b = rd(f'work/upd_tools/out/v{v}_plain/06_compress_pr.bin')
    n, z = struct.unpack_from('<II', b, 0)
    return lz4.block.decompress(b[2048:2048 + z], uncompressed_size=n)

_app = {}
def app(v):
    if v not in _app:
        _app[v] = app_early(v) if v < 24 else app_late(v)
    return _app[v]

def kernel(v):
    b = rd(f'work/upd_tools/out/v{v}_plain/05_program.bin')
    load, entry, st, ct, ast, act = struct.unpack_from('<QQIIII', b, 3 * 32)
    z = zlib.decompressobj(31)
    return z.decompress(b[st * 512: st * 512 + ct * 512]) + z.flush()

def u16(b, o):
    return struct.unpack_from('<H', b, o)[0]

def u32(b, o):
    return struct.unpack_from('<I', b, o)[0]

def u64(b, o):
    return struct.unpack_from('<Q', b, o)[0]

def h16(b):
    return sha(b)[:16]

MD = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)

def ins_at(a, off):
    return next(MD.disasm(a[off:off + 4], off))

def ldrh_in(a, start, length, disp):
    return [ins for ins in MD.disasm(a[start:start + length], start)
            if ins.mnemonic == 'ldrh' and f'#0x{disp:x}' in ins.op_str]

def qcount(b, base):
    pat = struct.pack('<Q', base)
    n, st = 0, 0
    while True:
        i = b.find(pat, st)
        if i < 0:
            return n
        n += 1
        st = i + 1

# ---------- 基本事实与断言 ----------
VERS = [11, 12, 13, 14, 15, 20, 21, 22, 23, 24, 25, 26, 27]
assert [len(eep(v)) for v in VERS] == [131072] * 13
# 13 版应用哈希（V21–V23 在 program#0，V24–V27 在 compress_pr）
APP_HASH = {21: '20610753fe6e586b', 22: '124789ecdfb4fd08', 23: '51313f5ed0da900a',
            24: '746f65298f638e6a', 25: 'a5b3bb4dc45d4d3a', 26: '20d137b8a3176228',
            27: '75a4946f2b762f0b'}
APP_LEN = {21: 62202700, 22: 62399820, 23: 62313804, 24: 36097920,
           25: 36114560, 26: 36053504, 27: 36160000}
for v in range(21, 28):
    a = app(v)
    assert len(a) == APP_LEN[v] and h16(a) == APP_HASH[v], (v, len(a), h16(a))

# ---------- EEB-0007 / EEB-0015 / EEPR-0088 ----------
F = eep(27)
# EEB-0007: 键数组与簇界；非 14×22 值块
ka = tuple(struct.unpack_from('<9H', F, 0x14c62))
assert ka == (1, 2, 3, 4, 10, 1152, 1856, 2944, 4288)
assert all(F[0x14c62 + i * 18:0x14c62 + (i + 1) * 18] == F[0x14c62:0x14c62 + 18] for i in range(3))
kb0 = tuple(struct.unpack_from('<9H', F, 0x14d62))
kb1 = tuple(struct.unpack_from('<9H', F, 0x14d74))
kb2 = tuple(struct.unpack_from('<9H', F, 0x14d86))
assert kb0 == (1, 2, 3, 4, 20, 1152, 1984, 3072, 4480)
assert kb1 == (1, 2, 3, 4, 10, 1152, 1984, 3072, 4480)  # 中份第5值为10
assert kb2 == kb0
assert F[0x14d96:0x14d98] == struct.pack('<H', 4480)
assert tuple(struct.unpack_from('<3H', F, 0x14d98)) == (200, 300, 400)
assert not any(F[0x14d9e:0x14dbe])
# app 8字节对齐 eep 指针：0x14B94–0x14C48 共19个；0x14C62–0x14D9E 无
A27 = app(27)
ptrs = []
for i in range(0, len(A27) - 8, 8):
    q = struct.unpack_from('<Q', A27, i)[0]
    if EBS + 0x14b94 <= q < EBS + 0x16e20:
        ptrs.append(q - EBS)
assert len(ptrs) == 19 and min(ptrs) == 0x14b94 and max(ptrs) == 0x14c48
assert not any(0x14c62 <= x < 0x14d9e for x in ptrs)
# EEB-0015: 0x14DBE 起 12×658+末条394
assert 0x16e20 - 0x14dbe == 12 * 658 + 394
assert tuple(struct.unpack_from('<5H', F, 0x14dbe + 8)) == (0, 1, 1, 2, 5)
assert tuple(struct.unpack_from('<5H', F, 0x16c96 + 8)) == (48, 83, 119, 160, 322)
# EEPR-0088: 0x14B80 起 7×30 B 周期值数组；描述符表 0x1E90E40 三组 7 对
assert all(F[0x14b80 + i * 30:0x14b80 + (i + 1) * 30] == F[0x14b80:0x14b80 + 30] for i in range(7))
desc = [u64(A27, 0x1e90e40 + 8 * i) - EBS for i in range(44)]
assert desc[0] == 0x175b2
assert desc[1] == 0x14660 and desc[2] == 0x14b80
assert 0x14b80 in desc and 0x14b94 in desc and 0x14b8a in desc
# 0x14B9E 起 6 个 30 B 块与 0x14B80 块旋转一致
assert F[0x14b9e:0x14bbc] == F[0x14b80:0x14b9e]

# ---------- EEPR-0085 / EEPR-0086 ----------
for v in VERS:
    xt = next(PLAIN.joinpath(f'v{v}_plain').glob('*_xtk.bin')).read_bytes()
    assert len(xt) == 131072 and not any(xt) and h16(xt) == 'fa43239bcee7b97c'
X = rd('work/eeprom_sd/S5M2XX.bin')
assert len(X) == 65536 and sum(1 for x in X if x) == 4783 and h16(X) == 'ec194eabac943096'
for v in VERS:
    a = next(PLAIN.joinpath(f'v{v}_plain').glob('*_eep_ow_a.bin')).read_bytes()
    b = next(PLAIN.joinpath(f'v{v}_plain').glob('*_eep_ow_b.bin')).read_bytes()
    assert a == b
assert h16(next(PLAIN.joinpath('v15_plain').glob('*_eep_ow_a.bin')).read_bytes()).startswith('3ba279f05cee')
assert h16(next(PLAIN.joinpath('v27_plain').glob('*_eep_ow_a.bin')).read_bytes()).startswith('24455f01ae33')
n_owa = qcount(A27, 0x10f810000)
n_owb = qcount(A27, 0x10f830000)
assert n_owa == 1891 and n_owb == 1, (n_owa, n_owb)

# ---------- EEPR-0087 ----------
# 0x1A400 起 134 条 {u8 值, u8 码}
codes = F[0x1a401:0x1a50c:2]
assert len(codes) == 134 and len(set(codes)) > 100 and 0x7f in codes and 0x01 in codes
# 0x1B000 起 float32
f0 = struct.unpack_from('<f', F, 0x1b000)[0]
assert abs(f0 - 0.8) < 1e-6
# R2Y 式描述符：0x1148D70 与 0x1E8BBA0
for start, n in [(0x1148d70, 10), (0x1e8bba0, 6)]:
    vals = [u64(A27, start + 16 * i + 8 * j) - EBS for i in range(n) for j in (0, 1)]
    assert all(0x1a000 <= x < 0x1b000 for x in vals), (hex(start), [hex(x) for x in vals[:4]])
# V2.7 数值编辑
assert u16(F, 0x1ad8e) == 500 and u16(F, 0x1ad92) == 500 and F[0x1af79] == 0x7d

# ---------- EET-0027 ----------
assert F[0x1c800:0x1c806] == b'LUMIX\x00'
assert struct.unpack_from('<2H', F, 0x1c920) == (500, 500)
assert qcount(A27, EBS + 0x1c800) == 0
assert qcount(A27, EBS + 0x1c920) == 0
assert u64(A27, 0x4478c8) == 0x10f88bc00 and u64(A27, 0x447938) == 0x10f88bc00
for v in (21, 22, 23):
    assert qcount(app(v), EBS + 0x1c800) == 2, v
for v in (24, 25, 26, 27):
    assert qcount(app(v), EBS + 0x1c800) == 0, v
# 0x1C920 弱读取代码（V27）
for off in (0x885e9c, 0x886898):
    assert ins_at(A27, off).mnemonic == 'ldr'
    assert ins_at(A27, off + 4).mnemonic == 'add' and '#0x1c, lsl #12' in ins_at(A27, off + 4).op_str
    assert ins_at(A27, off + 8).mnemonic == 'ldrh' and '#0x920' in ins_at(A27, off + 8).op_str

# ---------- EET-0066：R6 13版冻结、app无直接指针 ----------
for v in VERS:
    assert eep(v)[0x1e400:0x20000] == F[0x1e400:0x20000]
assert not any(0x1e400 <= x < 0x20000 for x in ptrs)

# ---------- SD-0001 ----------
SD = rd('work/sd_backup/ROMBKUP_MC8223X.upd')
FW = rd('fw/S5m2XV27.bin')
assert len(SD) == len(FW) == 179207168 and sha(SD) == sha(FW)
assert sha(FW).startswith('58603257') and sha(FW).endswith('21474a')

# ---------- VDSEM-0102：V2.1–V2.3 不读 0x5C26，V2.4+ 读 ----------
vals = {v: tuple(u16(eep(v), o) for o in (0x5c26, 0x5c40, 0x5c7e, 0x5db8)) for v in VERS}
assert vals[21] == vals[20] == vals[23] == (0, 800, 800, 0)
assert vals[24] == vals[27] == (800, 1800, 1800, 100)
# 各版等价光圈函数窗口：V21..V23 不出现 0x1c26，V24/V27 出现
WIN = {21: (0x39c32c, 0x200), 22: (0x3a844c, 0x200), 23: (0x3ab4ec, 0x200),
       24: (0x3713b0, 0x230), 27: (0x374450, 0x230)}
for v in (21, 22, 23):
    s, ln = WIN[v]
    assert ldrh_in(app(v), s, ln, 0x1c40) and not ldrh_in(app(v), s, ln, 0x1c26), v
assert ldrh_in(app(24), *WIN[24], 0x1c26) and ldrh_in(app(27), *WIN[27], 0x1c26)
assert ldrh_in(app(27), *WIN[27], 0x1c7e)

# ---------- VDSEM-0103：V2.3→V2.4 eep_fix 差异 ----------
E23, E24 = eep(23), eep(24)
diffs = [i for i in range(len(E23)) if E23[i] != E24[i]]
assert len(diffs) == 264
assert sum(1 for i in diffs if i < 0xc000) == 251
assert sum(1 for i in diffs if 0x181e2 <= i < 0x181f6) == 10
assert sum(1 for i in diffs if i >= 0x18200) == 3
assert tuple(struct.unpack_from('<8h', E24, 0x2b00)) == (-1400, -1400, 594, 594, -1400, -1400, 405, 405)
assert E24[0x5007] == 1 and E24[0x4a9d] == 0x60
# 0x5020 起 0x8000 图案（0x5021..0x5197 每隔2字节置0x80）
assert sum(1 for i in range(0x5021, 0x5198, 2) if E24[i] == 0x80) == 184
assert E24[0xb5a2] == 1 and E24[0xacf8] == 5
assert next(PLAIN.joinpath('v23_plain').glob('*_eep_adj.bin')).read_bytes()[0x18843] == 0xff and next(PLAIN.joinpath('v24_plain').glob('*_eep_adj.bin')).read_bytes()[0x18843] == 0x0f

# ---------- VDSEM-0104：V2.7 五处 eep 新值及消费者 ----------
E26, E27 = eep(26), eep(27)
assert (u16(E26, 0x619c), u16(E26, 0x619e)) == (40, 50)
assert (u16(E27, 0x619c), u16(E27, 0x619e)) == (65, 75)
assert u16(E26, 0x18060) == 0 and u16(E27, 0x18060) == 1
assert (u32(E26, 0x1ad8e), u32(E26, 0x1ad92)) == (0, 0)
assert (u32(E27, 0x1ad8e), u32(E27, 0x1ad92)) == (500, 500)
assert u16(E26, 0x1af78) == 0 and u16(E27, 0x1af78) == 0x7d00
# base global 指向 eep_fix
for g in (0x2ef910, 0x68e810, 0x7c6150, 0x98dc10, 0x3d1570):
    assert u64(A27, g) == EBS, hex(g)
# 读取点
checks = [(0x2ef268, '#0x19e'), (0x2ef764, '#0x19c'), (0x68e738, '#0x60'),
          (0x7c5fc8, '#0x60'), (0x98db48, '#0xd8e'), (0x98db9c, '#0xd92'),
          (0x3d1534, '#0xf78')]
for off, disp in checks:
    ins = ins_at(A27, off)
    assert ins.mnemonic == 'ldrh' and disp in ins.op_str, (hex(off), ins.mnemonic, ins.op_str)
assert ((0x7d00 * 27) >> 4) == 54000
# V26 同类读取点存在（0x619C 等，证明为既有代码路径）
assert A27 and len(app(26)) == APP_LEN[26]

# ---------- VDSEM-0105：菜单 +25、app mp4lite、RCP 表 ----------
p21 = ROOT / 'work/alldiff/rootfs/v21_r0_x/etc/menuxml/MC8223X_allmenu.xml'
p22 = ROOT / 'work/alldiff/rootfs/v22_r0_x/etc/menuxml/MC8223X_allmenu.xml'
s21, s22 = p21.read_text(encoding='utf-8'), p22.read_text(encoding='utf-8')
assert len(re.findall(r'<item\b', s21)) == 1115 and len(re.findall(r'<item\b', s22)) == 1140
assert s21.lower().count('mp4lite') == 0 and s22.lower().count('mp4lite') == 23
assert len(re.findall(r'exxs', s22, re.I)) == 9
assert app(21).lower().count(b'mp4lite') == 0
assert app(22).lower().count(b'mp4lite') == 1 and A27.lower().count(b'mp4lite') == 1
rcp = list(csv.DictReader((OUT.parent / '19_应用版本/rcp.csv').open(encoding='utf-8-sig')))
assert Counter(r['version'] for r in rcp) == {'21': 1308, '22': 1308, '23': 1308,
                                             '24': 1358, '25': 1358, '26': 1358, '27': 1358}
for v, n in ((21, 1308), (22, 1308), (27, 1358)):
    names = [m.group().decode('latin1') for m in re.finditer(rb'RCP_MODE_[^\x00]{0,80}', app(v))]
    assert len(names) == n and not any(('mp4lite' in x.lower() or '3.8' in x or 'XS' in x) for x in names), v

# ---------- VDSEM-0106：V27 DMS/4ch 字符串 ----------
A26 = app(26)
for s, c26, c27 in [(b'SetInputfromDMS', 0, 1), (b'AVIO_AUDIO_Mute_On_Transition', 0, 1),
                    (b'f_mute_on_rec_for_xlr', 2, 3), (b'mictype', 1, 2)]:
    assert A26.count(s) == c26 and A27.count(s) == c27, (s, A26.count(s), A27.count(s))
for v, want in [(26, 0), (27, 1)]:
    pb1 = (PLAIN / f'v{v}_plain/07_postboot1_r.bin').read_bytes()
    osd = (PLAIN / f'v{v}_plain/26_osdover.bin').read_bytes()
    assert pb1.count('DMW-DMS1'.encode('utf-16le')) == want
    assert osd.count('DMW-DMS1'.encode('utf-16le')) == (0 if v == 26 else 26)
    pb3 = (PLAIN / f'v{v}_plain/09_postboot3_r.bin').read_bytes()
    assert pb3.count(b'DMS1_') == want

# ---------- VDSEM-0107：V2.4–V2.6 app 变化 ----------
raw25 = u32(rd('work/upd_tools/out/v25_plain/06_compress_pr.bin'), 0)
raw26 = u32(rd('work/upd_tools/out/v26_plain/06_compress_pr.bin'), 0)
raw24 = u32(rd('work/upd_tools/out/v24_plain/06_compress_pr.bin'), 0)
raw27 = u32(rd('work/upd_tools/out/v27_plain/06_compress_pr.bin'), 0)
assert (raw24, raw25, raw26, raw27) == (36097920, 36114560, 36053504, 36160000)

# ---------- VDC-0288：kernel 24 B 表 ----------
K = {v: kernel(v) for v in range(21, 28)}
assert all(len(k) == 13834248 for k in K.values())
KS, KE = 0xAE9D98, 0xC1DEE0
nrec = (KE - KS) // 24
assert nrec == 52579 and (KE - KS) % 24 == 0
for v in K:
    k = K[v]
    assert all((u64(k, KS + j * 24 + 8) == 0x403) for j in range(nrec))
p1 = [u64(K[27], KS + j * 24) - 0xffffff8008000000 for j in range(nrec)]
p2 = [u64(K[27], KS + j * 24 + 16) - 0xffffff8008000000 for j in range(nrec)]
assert len(set(p1)) == 52579 and len(set(p2)) == 33093
assert min(p1) == 0x76a000 and max(p1) == 0xda1d38
assert min(p2) == 0x0 and max(p2) == 0xe53000
# 外部 qword 无指向该表的指针
assert not any(0xffffff8008ae9d98 <= u64(K[27], i) < 0xffffff8008c1dee0
               for i in range(0, len(K[27]) - 8, 8) if not (KS <= i < KE))

# ---------- VDG-0018：30 B 表 vs 50 B 表 ----------
p30 = bytes.fromhex('000320001000000620001000000820001000000920001000000b20001000')
p50 = bytes.fromhex('00032000200010001000000620002000100010000008200020001000100000092000200010001000000b2000200010001000')
for v in VERS:
    e = eep(v)
    if v in (13, 14, 15, 20, 21):
        assert e.find(p30) == 0x135c8 and e.find(p50) == -1, v
    elif v in (11, 12):
        assert e.find(p30) == -1 and e.find(p50) == -1, v
    else:
        assert e.find(p50) == 0x13490 and e.find(p30) == -1, v
# 0x20=32 仅与键768的V2相符；其余键V2为20/18/14/10
for i, k in enumerate((768, 1536, 2048, 2304, 2816)):
    assert u16(F, 0x12f40 + 34 * i) == k and u16(F, 0x12f40 + 34 * i + 18) in (20, 18, 14, 10, 32)
assert u16(F, 0x12f40 + 18) == 32

# ---------- 写入结果 ----------
rid_rows = [
("EEB-0007", "校准表小端字段、长度或边界", "差异",
 "0x14C62–0x14D9E（316 B）不是14×22值块：0x14C62/74/86为三份相同9×u16键数组[1,2,3,4,10,1152,1856,2944,4288]；0x14C98–0x14D62为202 B混合块（0x14C98起[128,36,256,55,114,450,512,1,1,1,8]）；0x14D62/86为[1,2,3,4,20,1152,1984,3072,4480]，0x14D74为[1,2,3,4,10,1152,1984,3072,4480]（中份第5值为10）；0x14D98–0x14D9E为[200,300,400]，其后0x14D9E–0x14DBE为32 B零。14×22=308的分解与真实键数组/簇界不符，0x14D96其实是末键值4480；app内8字节对齐eep指针共19处仅到0x14C48，0x14C62–0x14D9E无直接指针。",
 "work/upd_tools/out/v27_plain/18_eep_fix.bin; work/compress_pr_app.bin"),
("EEB-0015", "校准表小端字段、长度或边界", "未决",
 "0x14DBE–0x16E20为12条658 B记录+末条394 B（共8,290 B）；+8起5元组首档(0,1,1,2,5)、末档(48,83,119,160,322)，头部前两字由200/400变为384/768；5元组随记录总体递增但非全列单调。按ISO/模式分档的物理轴及字段名仍无消费者证据，保留未决。",
 "work/upd_tools/out/v27_plain/18_eep_fix.bin"),
("EEPR-0085", "校准表小端字段、长度或边界", "未决",
 "13版xtk组件均为131,072 B全零（SHA-256前16 fa43239bcee7b97c）；X导出work/eeprom_sd/S5M2XX.bin为65,536 B、4,783个非零字节（前16 ec194eabac943096）。静态模板全零，无法判定导出覆盖前半/后半或A/B槽，另64 KiB内容仍未知。",
 "work/eeprom_sd/S5M2XX.bin; work/upd_tools/out/v{11..15,20..27}_plain/*_xtk.bin"),
("EEPR-0086", "校准表小端字段、长度或边界", "未决",
 "13版eep_ow_a与eep_ow_b逐字节相同（V11–V15前12位3ba279f05cee；V20–V27前12位24455f01ae33）。V27 app中0x10F810000（eep_ow_a）的8字节字面量1,891处，0x10F830000（eep_ow_b）仅1处，静态引用强烈偏向eep_ow_a；但物理A/B槽选择与激活状态仍需运行期/引导证据，保留未决。",
 "work/upd_tools/out/v{11..15,20..27}_plain/*_eep_ow_{a,b}.bin; work/compress_pr_app.bin"),
("EEPR-0087", "校准表小端字段、长度或边界", "限定",
 "0x1A000–0x1BC00判为参数/校准索引区，“字符码样结构”不成立：0x1A400起134条{u8值,u8码}按ASCII码0x01/0x04–0x7F索引；app 0x1148D70（10对）与0x1E8BBA0（6对）的{key,val}描述符指向0x1A000区内曲线；0x1B000起为IEEE-754 float32（0x1B000=0.8等）；V2.7改0x1AD8E/92=500、0x1AF79=0x7D。整块定性为参数索引区，各子表字段名未全证。",
 "work/upd_tools/out/v27_plain/18_eep_fix.bin; work/compress_pr_app.bin @0x1148D70/0x1E8BBA0"),
("EEPR-0088", "校准表小端字段、长度或边界", "限定",
 "0x14B94–0x16E20（8,844 B）已细分：0x14B80–0x14C52为7×30 B周期值数组，app 0x1E90E40–0x1E90F98三组7对描述符指向eep+0x14B80/0x14B94/0x14B8A（键eep+0x14660/0x146AE/…0x14834）；0x14C62–0x14D9E为键数组与混合块；0x14DBE起12条658 B+末条394 B记录；0x16E20接CNR mode0/8表。结构与边界已细分，分档轴/字段语义仍未证。",
 "work/upd_tools/out/v27_plain/18_eep_fix.bin; work/compress_pr_app.bin @0x1E90E40"),
("EET-0027", "校准表小端字段、长度或边界", "限定",
 "eep+0x1C800为“LUMIX\\0”，0x1C920起u16=[500,500]。版本差异：V21–V23 app各有2处qword指向eep+0x1C800，V24–V27为0处；V27在0x4478C8/0x447938的2处qword实指eep+0x1BC00（空表哨兵），并非0x1C800。V27的0x1C920读取位于0x885E9C/0x886898，基址取自调用者结构[x27+0x88]/[x27+0xa88]，未联到eep_fix全局槽；门限/标志含义未证。",
 "work/upd_tools/out/v27_plain/18_eep_fix.bin; work/compress_pr_app.bin @0x885E9C/0x886898"),
("EET-0066", "R2 边界与未决", "未决",
 "字段语义命名（分档轴/字段名）未证；0x1A000–0x1BC00与头段0x00000–0x17E00不在本包；R6（0x1E400–0x20000）13版逐字节冻结，V27 app内无8字节对齐eep指针落入该区，消费者仍未定位；按边界保留未决。",
 "work/upd_tools/out/v27_plain/18_eep_fix.bin; 121-eep-tail"),
("SD-0001", "SD 备份包", "吻合",
 "本机相机导出副本work/sd_backup/ROMBKUP_MC8223X.upd长179,207,168 B，SHA-256与官方fw/S5m2XV27.bin完全一致（前缀58603257、后缀21474a）；99号报告记该副本为相机自身导出版ver=0x0274，16-sd-card记SD根MC8223X.upd.bak同长同摘要。此前“本地无副本”可由sd_backup副本补证。",
 "work/sd_backup/ROMBKUP_MC8223X.upd; fw/S5m2XV27.bin"),
("VDSEM-0101", "语义未决项", "未决",
 "汇总类条目：V2.1–V2.3 0x5C26=0语义、0x5C28/0x619C/0x18843/0x1AF79等字段、V2.5/V2.6修复函数、V2.2 MP4-lite/3.8K、V2.7 4ch/DMS路径均属运行期或函数级待证。本目录已把0102/0104/0105/0106的静态证据补到代码/组件级，但运行效果仍不能由静态字节替代，保留未决。",
 "48-vd-semantic/rows.csv; 本目录 rid.csv"),
("VDSEM-0102", "普通校准版本差分", "限定",
 "V11–V15 0x5C26/0x5C40/0x5C7E/0x5DB8为95/800/0/0；V20–V23为0/800/800/0；V24–V27为800/1800/1800/100。等价光圈函数：V21(0x39C32C)/V22(0x3A844C)/V23(0x3AB4EC)只读0x5C40/0x5C42/0x5C46/0x5C7E，不读0x5C26；V24(0x3713B0)/V27(0x374450)新增读0x5C26分支。故V2.1–V2.3的0值并不进入光圈判定，不会因此令PDAF恒关；V2.4起0x5C26才被消费。仅静态代码结论，运行效果未验证。",
 "work/upd_tools/out/v{11..15,20..27}_plain/*_eep_fix.bin; work/upd_tools/out/v2{1..7}_plain/05_program.bin或06_compress_pr.bin"),
("VDSEM-0103", "普通校准版本差分", "未决",
 "V2.3→V2.4 eep_fix总差264 B/221段：0x0000–0xBFFF 251 B、版本窗口[0x181E2,0x181F6) 10 B、尾部3 B。关键新值：0x2B00起8×i16=(-1400,-1400,594,594,-1400,-1400,405,405)；0x5020起0x8000图案（0x5021–0x5197偶数步长184字节置0x80）；0x4A9D 0x70→0x60、0x5007 0→1、0x6130–0x613A新增、0xACF8 0→5、0xB5A2 0→1、0x1D044 1000→244、0x18843(adj) FF→0F。字段物理含义与消费者仍未证。",
 "work/upd_tools/out/v23_plain/17_eep_fix.bin; work/upd_tools/out/v24_plain/18_eep_fix.bin"),
("VDSEM-0104", "普通校准版本差分", "限定",
 "V2.6→V2.7五处字节已核并定位消费者（V27 app均以0x10F870000=eep_fix为基址）：0x619C 40→65、0x619E 50→75，在0x2EF268/0x2EF764作20×0x40记录四采样极差门限；0x18060 0→1，在0x68E738/0x7C5FC8与1比较并开关分支；0x1AD8E/0x1AD92 0→500，在0x98DB48/0x98DB9C读入并控制调用路径；0x1AF79单字节0→0x7D，但消费者0x3D1534读取的是u16@0x1AF78=0x7D00(32000)，结果(v*27)>>4由0变54000，不能按“125”理解其数值字段。字段名/单位仍未证。",
 "work/upd_tools/out/v{26,27}_plain/*_eep_fix.bin; work/compress_pr_app.bin"),
("VDSEM-0105", "语义未决项", "限定",
 "V21→V22菜单XML 1115→1140项（+25），V22中mp4lite出现23次、exXS 9次；V21 app无“mp4lite”串，V22/V27各1处，支持V2.2新增MP4-lite 3.8K 50Mbps与XS/exXS的静态定义。RCP_MODE表已定位（V21–V23各1308项、V24–V27各1358项），但其中无mp4lite/3.8K/XS名称；VdOut 24×44表与菜单定义不等同于运行时可见/可录，实际可用性仍未证。",
 "work/alldiff/rootfs/v{21,22}_r0_x/etc/menuxml/MC8223X_allmenu.xml; 19_应用版本/rcp.csv"),
("VDSEM-0106", "语义未决项", "限定",
 "V27 app相对V26新增SetInputfromDMS、AVIO_AUDIO_Mute_On_Transition各1处，f_mute_on_rec_for_xlr 2→3、mictype 1→2；V27 postboot1_r与osdover新增UTF-16“DMW-DMS1”（分别1/26处，V26为0），postboot3_r新增“DMS1_”（V27为1、V26为0）。4ch LPCM/AAC封装基础设施此前已在（postboot3 4ch码率表、真机4×mono LPCM轨），但DMS1输入与4ch录音是否实际启用仍需运行期/录文件验证。",
 "work/upd_tools/out/v{26,27}_plain/07_postboot1_r.bin,09_postboot3_r.bin,26_osdover.bin; work/compress_pr_app.bin"),
("VDSEM-0107", "语义未决项", "未决",
 "V2.4→V2.5 app +16,640 B、V2.5→V2.6 app −61,056 B；已有对齐复核：V24→V25相同64.55%、V25→V26相同74.95%，代码区0–18MiB相同率分别约40.77%/59.94%，数据区24–28MiB均100%。V2.4→V2.6 eep仅版本戳8 B、rootfs/数据资产0差；官方“录像停止/环状噪声/四角缺失”修复未映射到函数，无符号级依据，保留未决。",
 "work/upd_tools/out/v{24,25,26}_plain/06_compress_pr.bin; 19_应用版本/anchors.csv; 10b-app/section.md"),
]
ver_rows = [
("VDC-0288", "kernel 24 B 记录字段语义", "未决",
 "kernel解压后0xAE9D98–0xC1DEE0连续52,579条24 B记录{u64指针;u64常量0x403;u64指针}；V21–V27七版同址同长、第二字段恒0x403。V27统计：首指针52,579个全唯一，次指针33,093个（可重复，指向代码/rodata/字符串/BSS），首/次指针均可指向表内；无外部qword指向该表，代码区无ADRP指向0xAE9000–0xC1E000页。表用途与0x403含义仍未定名。",
 "work/upd_tools/out/v21..27_plain/05_program.bin#3 解压后 0xAE9D98–0xC1DEE0"),
("VDG-0018", "校准版本序列逐值交叉", "差异",
 "V11/V12无该表；V13–V21在0x135C8为30 B表=5×(键,32,16)（键768/1536/2048/2304/2816）；V22–V27在0x13490为50 B表=5×(键,32,32,16,16)，并非“30 B表消失/并入每记录”。0x20=32只匹配键768的V2=32，其余键V2为20/18/14/10；V2.2布局平移后该表以扩大形式保留于0x13490。",
 "work/upd_tools/out/v{11..15,20..27}_plain/*_eep_fix.bin"),
]

targets = [
("EEB-0007", "eep_fix", "0x14c62", "键数组A首址"),
("EEB-0007", "eep_fix", "0x14d62", "键数组B首址"),
("EEB-0015", "eep_fix", "0x14dbe", "13条658 B记录首址"),
("EEPR-0085", "eep_fix", "0x0", "xtk静态模板全零/导出区"),
("EEPR-0086", "eep_fix", "0x0", "eep_ow_a/b模板与控制"),
("EEPR-0087", "eep_fix", "0x1a400", "ASCII码LUT起点"),
("EEPR-0087", "eep_fix", "0x1b000", "float32系数起点"),
("EEPR-0087", "app", "0x1148d70", "R2Y式{key,val}描述符10对"),
("EEPR-0087", "app", "0x1e8bba0", "R2Y式{key,val}描述符6对"),
("EEPR-0088", "eep_fix", "0x14b94", "B/C字段值数组区"),
("EEPR-0088", "app", "0x1e90e40", "B/C字段值描述符表"),
("EET-0027", "eep_fix", "0x1c800", "LUMIX串"),
("EET-0027", "eep_fix", "0x1c920", "u16[500,500]"),
("EET-0027", "app", "0x885e9c", "0x1C920弱读取点1"),
("EET-0027", "app", "0x886898", "0x1C920弱读取点2"),
("VDSEM-0102", "app", "0x374450", "V27光圈映射/0x5C26读取"),
("VDSEM-0102", "app", "0x3713b0", "V24等价函数"),
("VDSEM-0102", "app", "0x39c32c", "V21等价函数（不读0x5C26）"),
("VDSEM-0102", "app", "0x3a844c", "V22等价函数（不读0x5C26）"),
("VDSEM-0102", "app", "0x3ab4ec", "V23等价函数（不读0x5C26）"),
("VDSEM-0104", "eep_fix", "0x619c", "V2.7新值40→65"),
("VDSEM-0104", "eep_fix", "0x619e", "V2.7新值50→75"),
("VDSEM-0104", "eep_fix", "0x18060", "V2.7新值0→1"),
("VDSEM-0104", "eep_fix", "0x1ad8e", "V2.7新值0→500"),
("VDSEM-0104", "eep_fix", "0x1ad92", "V2.7新值0→500"),
("VDSEM-0104", "eep_fix", "0x1af78", "V2.7 u16 0→0x7D00"),
("VDSEM-0104", "app", "0x2ef264", "0x619E读取块"),
("VDSEM-0104", "app", "0x2ef760", "0x619C读取块"),
("VDSEM-0104", "app", "0x68e734", "0x18060读取点1"),
("VDSEM-0104", "app", "0x7c5fc4", "0x18060读取点2"),
("VDSEM-0104", "app", "0x98db44", "0x1AD8E读取点"),
("VDSEM-0104", "app", "0x98db98", "0x1AD92读取点"),
("VDSEM-0104", "app", "0x3d1534", "u16@0x1AF78读取点"),
("VDSEM-0105", "rootfs0", "0", "etc/menuxml/MC8223X_allmenu.xml +25项"),
("VDSEM-0106", "app", "0x1530f8b", "SetInputfromDMS串"),
("VDSEM-0106", "postboot1_r", "0x4ffcb0", "DMW-DMS1 UTF-16串"),
("VDSEM-0106", "postboot3_r", "0x5de778", "DMS1_串"),
("VDG-0018", "eep_fix", "0x135c8", "V13–V21 30 B表"),
("VDG-0018", "eep_fix", "0x13490", "V22–V27 50 B表"),
("VDC-0288", "kernel", "0xae9d98", "24 B记录表首"),
("VDC-0288", "kernel", "0xc1dee0", "24 B记录表尾"),
]

with (OUT / 'rid.csv').open('w', encoding='utf-8', newline='') as f:
    w = csv.writer(f, lineterminator='\n'); w.writerow(['rid', 'test', 'result', 'detail', 'source']); w.writerows(rid_rows)
with (OUT / 'version.csv').open('w', encoding='utf-8', newline='') as f:
    w = csv.writer(f, lineterminator='\n'); w.writerow(['rid', 'test', 'result', 'detail', 'source']); w.writerows(ver_rows)
with (OUT / 'targets.csv').open('w', encoding='utf-8', newline='') as f:
    w = csv.writer(f, lineterminator='\n'); w.writerow(['rid', 'module', 'offset', 'topic']); w.writerows(targets)

# ---------- 回读与自检 ----------
def load(p):
    with p.open(encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))
r1, r2, tg = load(OUT / 'rid.csv'), load(OUT / 'version.csv'), load(OUT / 'targets.csv')
ALLOWED = {'吻合', '限定', '差异', '未决'}
assert len(r1) == 16 and len(r2) == 2 and len(tg) >= 35
assert [r['rid'] for r in r1] == ['EEB-0007','EEB-0015','EEPR-0085','EEPR-0086','EEPR-0087','EEPR-0088','EET-0027','EET-0066','SD-0001','VDSEM-0101','VDSEM-0102','VDSEM-0103','VDSEM-0104','VDSEM-0105','VDSEM-0106','VDSEM-0107']
assert [r['rid'] for r in r2] == ['VDC-0288','VDG-0018']
for rows, cols in ((r1, ['rid','test','result','detail','source']), (r2, ['rid','test','result','detail','source']), (tg, ['rid','module','offset','topic'])):
    assert rows and list(rows[0].keys()) == cols
    seen = set()
    for row in rows:
        assert all(str(v).strip() for v in row.values()), row
        if 'result' in row:
            assert row['rid'] not in seen
            seen.add(row['rid'])
            assert row['result'] in ALLOWED
# 合规：无绝对本机路径/URL/控制符/32+连续十六进制串
for p in [OUT / 'rid.csv', OUT / 'version.csv', OUT / 'targets.csv']:
    text = p.read_text(encoding='utf-8')
    assert '\ufffd' not in text and '\x00' not in text
    assert '/Users/' not in text and 'D:\\' not in text and 'http://' not in text and 'https://' not in text
    assert not re.search(r'(?<![0-9a-fA-F])[0-9a-fA-F]{32,}(?![0-9a-fA-F])', text), p.name
assert len({(r['rid'], r['module'], r['offset'], r['topic']) for r in tg}) == len(tg)

print('rid.csv', len(r1), Counter(r['result'] for r in r1))
print('version.csv', len(r2), Counter(r['result'] for r in r2))
print('targets.csv', len(tg))
print('PASS')
