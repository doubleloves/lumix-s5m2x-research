#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""38_显式跳过复核（WF16 117 条）.

逐条复核 `全量逐项复核.csv` 中总体结论为“跳过/未展开”的 117 条 RID：
- 真正属于加密/验签/密钥/策略/恢复触发/真机状态/写入或维护操作的条目，
  继续保持“显式跳过”，只登记范围与理由，不展开细节；
- 只是普通包目录、计数、型号码、共享组件数、公开常量位置或过程元信息的条目，
  用本地只读明文目录/包目录/TOC 独立复核，给出 吻合/限定/差异。

只读本地文件；不读取密钥内容、不解密、不碰设备/网络/模拟器、不改原件；
只写本目录 rid.csv。自检见文件末尾。
"""
from pathlib import Path
from collections import Counter, defaultdict
import csv
import re
import struct

O = Path(__file__).resolve().parent
R = O.parents[3]
FULL = R / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv'
R26 = R / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/26_固件依赖/rid.csv'
MASTER = R / 'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'
BASE = R / 'analysis/443-S5M2X_V27_交付包/05_数据/master_rows_20261207_baseline.csv'
R463 = R / 'analysis/463-S1M2_S1M2E_固件字节级拆解/README-给接收方.md'
APP = R / 'work/compress_pr_app.bin'
FW = R / 'fw'
KEYS = R / 'analysis/keys'
DEC = R / 'work/s1m2e_base/decrypted'

RESULTS = ('吻合', '限定', '差异', '未决', '显式跳过')
MODELS = {
    'MC8223X': 'S5M2X', 'MC8223': 'S5M2', 'MC5229': 'G9M2', 'MC8244': 'S1R2',
    'MC893': 'S1H', 'MC801': 'S5', 'MC8259': 'S9', 'MC8215': 'BS1H',
    'MC3241': 'G97', 'MC5231': 'GH7', 'MC282': 'GX9', 'MC891': 'S1R',
    'MC892': 'S1', 'MC8241': 'S1M2E', 'MC8243': 'S1M2',
}
EXPECT_PKG_COUNTS = {
    'S5M2X': 13, 'S5M2': 14, 'G9M2': 8, 'S1R2': 1, 'S1H': 1, 'S5': 1, 'S9': 1,
    'BS1H': 1, 'G97': 1, 'GH7': 1, 'GX9': 1, 'S1R': 1, 'S1': 1, 'S1M2E': 1, 'S1M2': 1,
}


def read_csv(p):
    with Path(p).open(encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))


# ---------------------------------------------------------------- 117 条范围
all_rows = read_csv(FULL)
skip_rows = [r for r in all_rows if r['总体结论'] == '跳过/未展开']
assert len(skip_rows) == 117, len(skip_rows)
assert {r['工作流'] for r in skip_rows} == {'WF16'}
skip_ids = [r['RID'] for r in skip_rows]
assert len(set(skip_ids)) == 117
r26_skip = {r['rid'] for r in read_csv(R26) if r['result'] == '显式跳过'}
assert r26_skip == set(skip_ids), (len(r26_skip), len(set(r26_skip) ^ set(skip_ids)))
master = {r['rid']: r for r in read_csv(MASTER)}
assert set(skip_ids) <= set(master)

# ---------------------------------------------------------------- 只读包目录
class Pkg:
    def __init__(self, path):
        self.name = path.name
        with path.open('rb') as f:
            hdr = f.read(0x200)
            self.code = hdr[0x0c:0x1c].split(b'\0')[0].decode('ascii')
            self.model = MODELS[self.code]
            self.ver = struct.unpack_from('<H', hdr, 0x1c)[0]
            self.encmode = struct.unpack_from('<I', hdr, 0x34)[0]
            f.seek(0x2a0)
            f.read(0x40)
            self.first, self.payload, self.count = struct.unpack('<III', f.read(12))
            self.records = []
            for _ in range(self.count):
                raw = f.read(92)
                assert len(raw) == 92
                n = raw[:12].split(b'\0')[0].decode('latin1')
                off, size, logical, flags = struct.unpack_from('<IIII', raw, 0x0c)
                sha = raw[0x1c:0x3c]
                self.records.append(dict(name=n, off=off, size=size,
                                         flags=flags, sha=sha))
            assert f.tell() <= 0x200 + self.first
            assert 0x200 + self.first + self.payload == path.stat().st_size
            pos = self.first
            for r in self.records:
                assert r['off'] == pos, (path.name, r['name'], r['off'], pos)
                pos += r['size']
            assert pos == self.first + self.payload

    def nonempty(self):
        return [r for r in self.records if r['size'] > 0]

    def enc_nonempty(self):
        return [r for r in self.nonempty() if r['flags'] == 3]


pkg_by_file = {}
by_model = defaultdict(list)
for p in sorted(FW.glob('*.bin')):
    pkg = Pkg(p)
    pkg_by_file[p.name] = pkg
    by_model[pkg.model].append(pkg)
assert len(pkg_by_file) == 47
assert len(by_model) == 15
for m, n in EXPECT_PKG_COUNTS.items():
    assert len(by_model[m]) == n, (m, len(by_model[m]), n)
latest = {m: max(ps, key=lambda x: x.ver) for m, ps in by_model.items()}
for m, p in latest.items():
    assert p.model == m


def match_counts(a, b):
    la = [(r['name'], r['size'], r['sha']) for r in a.nonempty()]
    lb = [(r['name'], r['size'], r['sha']) for r in b.nonempty()]
    bs = {h for _, _, h in lb}
    meta = sum(x in lb for x in la)
    digest = sum(h in bs for _, _, h in la)
    return meta, digest


# 1) 最新版目录非空/加密记录计数（只读 TOC，不读载荷）
fan = {}
for m in ('S1H', 'S5', 'S9'):
    p = latest[m]
    fan[m] = (p.name, len(p.records), len(p.records) - len(p.nonempty()),
              len(p.nonempty()), len(p.enc_nonempty()))
assert fan['S1H'] == ('S1H__V28.bin', 53, 1, 52, 46), fan['S1H']
assert fan['S5'] == ('S5___V29.bin', 48, 1, 47, 41), fan['S5']
assert fan['S9'] == ('S9___V21.bin', 55, 4, 51, 42), fan['S9']

v27 = pkg_by_file['S5m2XV27.bin']
assert v27.encmode == 3
assert len(v27.enc_nonempty()) == 43
assert (len(v27.records), len(v27.nonempty())) == (58, 54)

# 2) 型号码核对
assert pkg_by_file['GX9__V15.bin'].code == 'MC282'
assert pkg_by_file['S1R__V21.bin'].code == 'MC891'
assert pkg_by_file['S1Rm2V16.bin'].code == 'MC8244'
assert pkg_by_file['S1___V24.bin'].code == 'MC892'

# 3) 共享明文组件数（目录同名同长同摘要口径）
gh7 = latest['GH7']
gh7_matches = {m: match_counts(gh7, latest[m]) for m in ('S5M2X', 'S5M2', 'G9M2', 'S1R2')}
assert {m: v[0] for m, v in gh7_matches.items()} == {
    'S5M2X': 22, 'S5M2': 22, 'G9M2': 24, 'S1R2': 23}, gh7_matches
assert {m: v[1] for m, v in gh7_matches.items()} == {
    'S5M2X': 25, 'S5M2': 25, 'G9M2': 25, 'S1R2': 23}, gh7_matches
assert match_counts(gh7, latest['S9'])[0] == 30
s1m2e_r2 = match_counts(latest['S1M2E'], latest['S1R2'])
s1m2_r2 = match_counts(latest['S1M2'], latest['S1R2'])
assert s1m2e_r2 == (42, 42), s1m2e_r2
assert s1m2_r2 == (41, 41), s1m2_r2

# 4) 密钥文件清单与 S1M2/S1M2E 明文目录（只列文件名，不读内容）
key_files = sorted(KEYS.glob('KEY_DC-*.txt'))
key_models = sorted(p.name[len('KEY_DC-'):-len('.txt')] for p in key_files)
assert key_models == ['G9M2', 'S1M2', 'S1M2E', 'S1R2', 'S5M2', 'S5M2X'], key_models
keyless_now = sorted(set(by_model) - set(key_models))
assert keyless_now == ['BS1H', 'G97', 'GH7', 'GX9', 'S1', 'S1H', 'S1R', 'S5', 'S9'], keyless_now
legacy_models = ['S1H', 'S5', 'S9']
assert all(m in keyless_now for m in legacy_models)
assert all((KEYS / ('KEY_DC-%s.txt' % m)).exists() is False for m in legacy_models)
r463_text = R463.read_text(encoding='utf-8')
assert '2026-12-08' in r463_text and '49/49' in r463_text
dec_counts = {m: len(list((DEC / m).glob('*.bin'))) for m in ('S1M2', 'S1M2E')}
assert dec_counts == {'S1M2': 49, 'S1M2E': 49}, dec_counts
for m in ('S1H', 'S5', 'S9'):
    assert len(list((R / 'work/comps_plain' / {
        'S1H': 'S1HV28', 'S5': 'S5V29', 'S9': 'S9V21'}[m]).glob('*.bin'))) > 0

# 5) 公开标准 AES S-box 与 NAND 控制器字面量（只读本地 app 二进制）
def gf_mul(a, b):
    p = 0
    for _ in range(8):
        if b & 1:
            p ^= a
        hi = a & 0x80
        a = (a << 1) & 0xff
        if hi:
            a ^= 0x1b
        b >>= 1
    return p


def gf_inv(a):
    if a == 0:
        return 0
    r, base, e = 1, a, 254
    while e:
        if e & 1:
            r = gf_mul(r, base)
        base = gf_mul(base, base)
        e >>= 1
    return r


def rotl8(x, n):
    return ((x << n) | (x >> (8 - n))) & 0xff


SBOX = bytes(
    gf_inv(x) ^ rotl8(gf_inv(x), 1) ^ rotl8(gf_inv(x), 2) ^
    rotl8(gf_inv(x), 3) ^ rotl8(gf_inv(x), 4) ^ 0x63
    for x in range(256)
)
assert SBOX[:8].hex(' ').upper() == '63 7C 77 7B F2 6B 6F C5'
app_bytes = APP.read_bytes()
assert len(app_bytes) == 36160000
assert app_bytes[0x1E29F30:0x1E29F30 + 256] == SBOX
nand_pat = (0x19800000).to_bytes(8, 'little')
nand_pos = [i for i in range(0, len(app_bytes) - 7, 8)
            if app_bytes[i:i + 8] == nand_pat]
assert len(nand_pos) == 12, len(nand_pos)
assert nand_pos[0] == 0x10CF4E8, hex(nand_pos[0])
# 同时确认该常量不会在非 8 字节对齐处被误计
nand_any = [m.start() for m in re.finditer(re.escape(nand_pat), app_bytes)]
assert len(nand_any) == 12, len(nand_any)

# 6) 过程元信息与 12-07 基线日期
assert '2026-12-07' in BASE.read_text(encoding='utf-8')
assert BASE.exists() and MASTER.exists()

# ---------------------------------------------------------------- 分类表
SRC_SKIP = 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv | 26_固件依赖/rid.csv'
SKIP_GROUPS = [
    ('加密/验签/策略位',
     '涉及加密/验签/策略位或密钥缓冲语义，属安全敏感项，保持显式跳过；不展开算法、密钥、策略值或操作语义',
     ['BOOT-0041', 'BOOT2-0003', 'BOOT2-0004',
      'UPD-0056', 'UPD-0057', 'UPD-0058', 'UPD-0059', 'UPD-0060', 'UPD-0061',
      'UPD-0064', 'UPD-0065', 'UPD-0066', 'UPD-0071', 'UPD-0072', 'UPD-0073',
      'UPD-0111', 'UPD-0112', 'UPD-0113', 'UPD-0114', 'UPD-0115', 'UPD-0116',
      'UPD-0117', 'UPD-0118', 'UPD-0119', 'UPD-0120',
      'BOOT-0111', 'BOOT-0112', 'BOOT-0114', 'EEPR-0081']),
    ('恢复触发/真机判定',
     '涉及恢复触发/特殊开机条件或真机状态判定，属操作敏感项，保持显式跳过；不展开条件、取值或步骤',
     ['UPD-0023', 'UPD-0024', 'UPD-0025', 'UPD-0026', 'UPD-0027', 'UPD-0028',
      'UPD-0029', 'UPD-0030', 'UPD-0034',
      'BOOT-0123', 'BOOT-0124', 'BOOT-0125', 'BOOT-0126', 'BOOT-0127', 'BOOT-0128',
      'BOOT-0129', 'BOOT-0130', 'BOOT-0131', 'BOOT-0132']),
    ('NAND/FTL 写入与维护',
     '涉及 NAND/FTL 写入、工程/维护操作或恢复兜底，属操作敏感项，保持显式跳过；不展开写入步骤或地址细节',
     ['UPD-0097', 'UPD-0098', 'UPD-0099', 'UPD-0100', 'UPD-0101', 'UPD-0102',
      'UPD-0103', 'UPD-0104', 'UPD-0105', 'UPD-0106', 'UPD-0107', 'UPD-0109',
      'UPD-0110', 'UPD-0154', 'UPD-0156', 'UPD-0157', 'UPD-0158',
      'BOOT-0046', 'BOOT-0118', 'BOOT-0119', 'BOOT-0120', 'BOOT-0121', 'BOOT-0122']),
    ('真机状态/设备标识',
     '涉及真机 EEPROM 差异、逐机标识或设备状态，保持显式跳过；不读取、不输出具体值',
     ['EEB-0002', 'EEB-0048', 'EEP13-0048', 'EEPR-0002', 'EEPR-0003',
      'EEPR-0075', 'SD-0007', 'SD-0009', 'SD-0010']),
    ('密钥状态/管理',
     '涉及密钥状态、旧钥匙或密钥管理，属安全边界，保持显式跳过；不读取、不输出密钥，不重做密钥判断',
     ['FWCROSS-0441', 'FWU-0011', 'FWU-0029', 'FWU-0030', 'FWU-0052', 'FWU-0053',
      'FWU-0075', 'FWU-0095', 'FWU-0117', 'FWU-0140', 'FWU-0163', 'FWU-0226',
      'FWU-0249']),
]
skip_map = {}
for label, detail, ids in SKIP_GROUPS:
    for rid in ids:
        assert rid not in skip_map, rid
        skip_map[rid] = (label, detail)
assert len(skip_map) == 93, len(skip_map)

meta = {}


def put(rid, test, result, detail, source):
    assert rid not in meta, rid
    assert result in ('吻合', '限定', '差异', '未决')
    meta[rid] = (test, result, detail, source)


# 过程元信息
put('FWCROSS-0004', '过程元信息核对', '限定',
    '任务只读约束属过程元信息，非固件字段；本次复核同样仅本地只读、不碰设备/网络/原件/密钥，与约束同向；无法由固件或本地数据独立证明',
    'analysis/443-S5M2X_V27_交付包/05_数据/master_rows_20261207_baseline.csv | analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv')
put('FWCROSS-0005', '过程元信息核对', '限定',
    '日期属过程元信息，非固件字段；与 443 基线文件 master_rows_20261207_baseline 的 2026-12-07 口径一致',
    'analysis/443-S5M2X_V27_交付包/05_数据/master_rows_20261207_baseline.csv | analysis/444-data/10f-data/section.md')

# 旧钥匙三包 nonempty 计数
for rid, m, expected in (('FWCROSS-0432', 'S1H', 52), ('FWCROSS-0433', 'S5', 47),
                         ('FWCROSS-0434', 'S9', 51)):
    name, total, empty, nonempty, encn = fan[m]
    assert nonempty == expected
    put(rid, '目录非空计数核对', '限定',
        '%s 目录 %d 项、空 %d 项，非空 %d 与 nonempty=%d 一致；全量可解包与摘要校验涉及旧脚本钥匙，本目录未重跑、未读取密钥值'
        % (name, total, empty, nonempty, expected),
        'fw/%s TOC | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/20_目录对照/catalogue.csv' % name)

# 固件包总账（12-07 基线 vs 当前本地状态）
put('FWU-0002', '可解包总数与清单核对', '差异',
    '原表 39=13+14+8+1+1+1+1 可按本地 fw 分型号包数复算；但 S1M2/S1M2E 已于 2026-12-08 全量解密（R463 各 49/49，本地 decrypted 各 49 件），当前可全量解包为 41；39 系 12-07 基线口径',
    'fw/*.bin 目录(47 包/15 型号) | analysis/463-S1M2_S1M2E_固件字节级拆解/README-给接收方.md | work/s1m2e_base/decrypted/S1M2 | work/s1m2e_base/decrypted/S1M2E')
put('FWU-0003', 'KEY_DC 覆盖计数核对', '差异',
    '原表 36=13+14+8+1 可按包数复算；当前 analysis/keys/ 有 6 个 KEY_DC-*.txt（新增 S1M2、S1M2E），同口径覆盖应为 38；未读取密钥内容、未重跑解密',
    'analysis/keys/ 目录清单 | fw/*.bin 目录 | analysis/463-S1M2_S1M2E_固件字节级拆解/README-给接收方.md')
put('FWU-0004', '旧钥匙三包计数核对', '限定',
    'S1H__V28/S5___V29/S9___V21 三包存在，目录 flags=3 非空记录分别为 46/41/42，与 46/46、41/41、42/42 的计数口径一致；analysis/keys/ 无这三型号 KEY_DC 文件；未读取钥匙值、未重跑解密',
    'fw/S1H__V28.bin TOC | fw/S5___V29.bin TOC | fw/S9___V21.bin TOC | analysis/keys/ 目录清单')
put('FWU-0005', '无 KEY_DC 清单核对', '差异',
    '原 11 个型号清单与 12-07 的 4 个 KEY_DC 口径一致；当前 analysis/keys/ 含 6 个 KEY_DC，名单内 S1M2E、S1M2 已于 2026-12-08 补入并有 R463 全量明文；当前无 KEY_DC 的为 9 个：BS1H/G97/GH7/GX9/S1H/S1R/S1/S5/S9',
    'analysis/keys/ 目录清单 | fw/*.bin 型号清单 | analysis/463-S1M2_S1M2E_固件字节级拆解/README-给接收方.md')
put('FWU-0006', '未解包清单核对', '差异',
    '原 8 个=11 个无 KEY_DC 型号扣除 S1H/S5/S9 三个旧钥匙机型；当前再扣除已补密钥的 S1M2E、S1M2 后为 6 个：BS1H/G97/GH7/GX9/S1R/S1；8 个系 12-07 口径',
    'analysis/keys/ 目录清单 | fw/*.bin 型号清单 | analysis/463-S1M2_S1M2E_固件字节级拆解/README-给接收方.md')

# 每型号密钥状态行中的普通元数据子项
put('FWU-0076', '共享明文组件数核对', '限定',
    '按目录同名同长同摘要重算，GH7 与 4 个 KEY_DC 已解机型（S5M2X/S5M2/G9M2/S1R2）匹配数为 22/22/24/23，落在 22–24；若并入旧钥匙 S9 则为 30；主表“已解机型”口径未写明，保留限定；密钥状态不重测',
    'fw/GH7__V18.bin TOC 与各已解包 TOC | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/20_目录对照/pair_counts.csv')
put('FWU-0096', '型号码核对', '限定',
    'fw/GX9__V15.bin 包头 0x0C 型号码为 MC282，与“老机型 MC282”一致；密钥从未获得属密钥状态，本目录不重测',
    'fw/GX9__V15.bin@0x0C | analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv')
put('FWU-0118', '旧钥匙包记录数核对', '限定',
    'fw/S1H__V28.bin 目录 flags=3 非空记录 46 条，与“46/46 通过”的计数口径一致；旧脚本存在、analysis/keys/ 无 S1H 的 KEY_DC 文件；未读取钥匙值、未重跑解密',
    'fw/S1H__V28.bin TOC | analysis/keys/ 目录清单 | analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv')
put('FWU-0141', '型号码核对', '限定',
    'fw/S1R__V21.bin 包头 0x0C 为 MC891，fw/S1Rm2V16.bin 为 MC8244，与“MC891=S1R、不是 S1R2”一致；密钥状态不重测',
    'fw/S1R__V21.bin@0x0C | fw/S1Rm2V16.bin@0x0C')
put('FWU-0164', '型号码核对', '限定',
    'fw/S1___V24.bin 包头 0x0C 为 MC892，与“MC892=S1”一致；密钥状态不重测',
    'fw/S1___V24.bin@0x0C')
put('FWU-0186', '密钥到位状态核对', '差异',
    '原表“无密钥（0 命中）”为 12-07 口径；当前 analysis/keys/ 已有 S1M2E 的 KEY_DC 文件，R463 记 2026-12-08 补齐并全量解密 49/49，本地 decrypted/S1M2E 有 49 件明文；未读取密钥值',
    'analysis/keys/ 目录清单 | analysis/463-S1M2_S1M2E_固件字节级拆解/README-给接收方.md | work/s1m2e_base/decrypted/S1M2E')
put('FWU-0187', '共享组件数与密钥状态核对', '差异',
    'S1M2E 与 S1R2 的目录同名同长同摘要匹配数重算为 42，与“共享 42 个同明文组件”一致；但“机型密钥从未获得”已不成立：当前已有 S1M2E 的 KEY_DC 文件，R463 记 2026-12-08 全量解密 49/49；未读取密钥值',
    'fw/S1m2EV15.bin TOC 与 fw/S1Rm2V16.bin TOC | analysis/463-S1M2_S1M2E_固件字节级拆解/README-给接收方.md | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/20_目录对照/pair_counts.csv')
put('FWU-0206', '密钥到位状态核对', '差异',
    '原表“无密钥（0 命中）”为 12-07 口径；当前 analysis/keys/ 已有 S1M2 的 KEY_DC 文件，R463 记 2026-12-08 补齐并全量解密 49/49，本地 decrypted/S1M2 有 49 件明文；未读取密钥值',
    'analysis/keys/ 目录清单 | analysis/463-S1M2_S1M2E_固件字节级拆解/README-给接收方.md | work/s1m2e_base/decrypted/S1M2')
put('FWU-0207', '共享组件数与密钥状态核对', '差异',
    'S1M2 与 S1R2 的目录同名同长同摘要匹配数重算为 41，与“共享 41 个同明文组件”一致；但“机型密钥从未获得”已不成立：当前已有 S1M2 的 KEY_DC 文件，R463 记 2026-12-08 全量解密 49/49；未读取密钥值',
    'fw/S1m2_V15.bin TOC 与 fw/S1Rm2V16.bin TOC | analysis/463-S1M2_S1M2E_固件字节级拆解/README-给接收方.md | analysis/443-S5M2X_V27_交付包/37_参数复核20261215/20_目录对照/pair_counts.csv')
put('FWU-0227', '旧钥匙包记录数核对', '限定',
    'fw/S5___V29.bin 目录 flags=3 非空记录 41 条，与“41/41 通过”的计数口径一致；旧脚本存在、analysis/keys/ 无 S5 的 KEY_DC 文件；未读取钥匙值、未重跑解密',
    'fw/S5___V29.bin TOC | analysis/keys/ 目录清单 | analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv')
put('FWU-0250', '旧钥匙包记录数核对', '限定',
    'fw/S9___V21.bin 目录 flags=3 非空记录 42 条，与“42/42 通过”的计数口径一致；旧脚本存在、analysis/keys/ 无 S9 的 KEY_DC 文件；未读取钥匙值、未重跑解密',
    'fw/S9___V21.bin TOC | analysis/keys/ 目录清单 | analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv')

# UPD 中的公开常量/外层目录字段
put('UPD-0062', '公开常量位置核对', '吻合',
    'work/compress_pr_app.bin 文件 0x1E29F30 起 256 B 与按标准算法生成的 AES S-box 逐字节一致，前 8 B 为 63 7C 77 7B F2 6B 6F C5；仅核对公开标准常量与位置，未涉及密钥或解密',
    'work/compress_pr_app.bin@0x1E29F30')
put('UPD-0063', '包头与加密记录数核对', '限定',
    'fw/S5m2XV27.bin 包头 0x34 为 3、目录 flags=3 非空记录 43 条，与 enc_mode=3 及 43 个加密记录一致；“3=5 轮、2=10 轮”的算法语义需解密实现验证，本目录未重跑；未输出密钥或记录字段具体值',
    'fw/S5m2XV27.bin@0x034 与 TOC')
put('UPD-0108', '静态字面量计数核对', '限定',
    'work/compress_pr_app.bin 中 u64 LE 0x19800000 字面量恰 12 处，首处 file 0x10CF4E8 与主表一致；仅本地静态字面量计数，未访问 NAND/MMIO 或设备；RTOS 侧 handler 字面量未单独复核',
    'work/compress_pr_app.bin 字面量扫描 | analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv')

assert len(meta) == 24, len(meta)
assert len(skip_map) + len(meta) == 117
assert set(skip_map) | set(meta) == set(skip_ids)
assert not (set(skip_map) & set(meta))

# ---------------------------------------------------------------- 输出
out_rows = []
for rid in skip_ids:
    if rid in skip_map:
        test, detail = skip_map[rid]
        out_rows.append((rid, test, '显式跳过', detail, SRC_SKIP))
    else:
        test, result, detail, source = meta[rid]
        out_rows.append((rid, test, result, detail, source))

OUT = O / 'rid.csv'
buf = []
buf.append('rid,test,result,detail,source\n')
for rs in out_rows:
    for v in rs:
        assert '\n' not in v and '\r' not in v
    q = []
    for v in rs:
        if any(c in v for c in ',"'):
            q.append('"' + v.replace('"', '""') + '"')
        else:
            q.append(v)
    buf.append(','.join(q) + '\n')
data = ''.join(buf)
if not OUT.exists() or OUT.read_text(encoding='utf-8') != data:
    OUT.write_text(data, encoding='utf-8')

# ---------------------------------------------------------------- 自检
check = read_csv(OUT)
assert list(check[0].keys()) == ['rid', 'test', 'result', 'detail', 'source']
assert len(check) == 117
assert [r['rid'] for r in check] == skip_ids
assert len({r['rid'] for r in check}) == 117
for r in check:
    assert r['result'] in RESULTS, r
    assert r['test'] and r['detail'] and r['source'], r
    assert not r['source'].startswith('/') and ':' not in r['source'][:3], r['source']
text = OUT.read_text(encoding='utf-8')
assert not re.search(r'(?i)[0-9a-f]{32}', text)
assert not re.search(r'/Users/|/home/|\b[A-Za-z]:\\', text)
assert not re.search(r'\b(?:\d{1,3}\.){3}\d{1,3}\b', text)
assert '\x00' not in text
for bad in ('绕过', '破解', '免签', '口令', '利用步骤'):
    assert bad not in text, bad
assert re.search(r'[0-9a-f]{2}(?: [0-9A-F]{2}){7}', text)  # 仅 S-box 前 8 B，字节间有空格
counts = Counter(r['result'] for r in check)
assert counts == Counter({'显式跳过': 93, '限定': 15, '差异': 8, '吻合': 1}), counts
print('rows=%d results=%s' % (len(check), dict(sorted(counts.items()))))
print('skip groups=%s' % dict(Counter(r['test'] for r in check if r['result'] == '显式跳过')))
print('meta results=%s' % [(r['rid'], r['result']) for r in check if r['result'] != '显式跳过'])
print('self-check OK; wrote %s' % OUT.relative_to(R))
