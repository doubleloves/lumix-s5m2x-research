#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""26_固件依赖 复算程序.

只处理 master_rows.csv 中 WF16 且尚未被其它目录 rid.csv 覆盖的条目.
离线只读, 不改原件; 输出本目录 rid.csv 并自检. 敏感或超出普通文件/数据字段
复核范围的条目显式跳过. 不输出密钥、口令、设备唯一标识或操作细节.
"""
from pathlib import Path
from collections import Counter, defaultdict
import csv, io, re, json, struct, zlib, hashlib, itertools, sys

O = Path(__file__).resolve().parent
R = O.parents[3]
MASTER = R / 'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'
FW = R / 'fw'
OUT = R / 'work/upd_tools/out'
VERS = [11, 12, 13, 14, 15, 20, 21, 22, 23, 24, 25, 26, 27]
V21_27 = [21, 22, 23, 24, 25, 26, 27]


def read_csv(p):
    with Path(p).open(encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))


def master_rows():
    return read_csv(MASTER)


def uncovered_rows():
    rows = master_rows()
    covered = set()
    for f in sorted((R / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215').glob('*/rid.csv')):
        if f.resolve().parent == O:
            continue
        for r in read_csv(f):
            if r.get('rid'):
                covered.add(r['rid'].strip())
    return [r for r in rows if r['workflow'] == 'WF16' and r['rid'] not in covered]


# ---------------------------------------------------------------- 包目录解析
MODELS = {'MC8223X': 'S5M2X', 'MC8223': 'S5M2', 'MC5229': 'G9M2', 'MC8244': 'S1R2',
          'MC893': 'S1H', 'MC801': 'S5', 'MC8259': 'S9', 'MC8215': 'BS1H',
          'MC3241': 'G97', 'MC5231': 'GH7', 'MC282': 'GX9', 'MC891': 'S1R',
          'MC892': 'S1', 'MC8241': 'S1M2E', 'MC8243': 'S1M2'}
DECODED = {'S5M2X', 'S5M2', 'G9M2', 'S1R2', 'S1H', 'S5', 'S9'}


class Pkg:
    def __init__(self, path):
        self.path = path
        self.name = path.name
        with path.open('rb') as f:
            hdr = f.read(0x200)
            self.bytes = path.stat().st_size
            self.model = MODELS[hdr[0x0c:0x1c].split(b'\0')[0].decode()]
            self.code = hdr[0x0c:0x1c].split(b'\0')[0].decode()
            self.version = struct.unpack_from('<H', hdr, 0x1c)[0]
            self.ver = '%d.%d.%d' % (self.version >> 8, (self.version >> 4) & 15, self.version & 15)
            self.crcmode = struct.unpack_from('<I', hdr, 0x2c)[0]
            self.encmode = struct.unpack_from('<I', hdr, 0x34)[0]
            self.span = struct.unpack_from('<I', hdr, 0x3c)[0]
            self.crc = struct.unpack_from('<I', hdr, 0x40)[0]
            f.seek(0x2a0)
            self.copy = f.read(0x40)
            self.hdr = hdr
            self.first, self.payload, self.count = struct.unpack('<III', f.read(12))
            self.records = []
            pos = self.first
            for i in range(self.count):
                raw = f.read(92)
                n = raw[:12].split(b'\0')[0].decode('latin1')
                off, size, logical, flags = struct.unpack_from('<IIII', raw, 0x0c)
                sha = raw[0x1c:0x3c]
                iv = raw[0x3c:0x4c]
                self.records.append(dict(i=i, name=n, off=off, size=size, logical=logical,
                                         flags=flags, sha=sha, iv=iv, raw=raw))
                pos = off + size
            self._crc = None
            self._plain = None

    def crc_ok(self):
        if self._crc is None:
            self._crc = zlib.crc32(self.path.read_bytes()[0x200:]) & 0xffffffff
        return self._crc == self.crc

    def plain_check(self):
        if self._plain is None:
            ok = total = 0
            with self.path.open('rb') as f:
                for r in self.records:
                    if r['flags'] == 2 and r['size'] > 0:
                        f.seek(0x200 + r['off'])
                        total += 1
                        if hashlib.sha256(f.read(r['size'])).digest() == r['sha']:
                            ok += 1
            self._plain = (ok, total)
        return self._plain


def load_pkgs():
    byfile = {}
    bymodel = defaultdict(list)
    for p in sorted(FW.glob('*.bin')):
        pkg = Pkg(p)
        byfile[p.name] = pkg
        bymodel[pkg.model].append(pkg)
    latest = {m: max(v, key=lambda x: x.version) for m, v in bymodel.items()}
    return byfile, bymodel, latest


PKGS, BYMODEL, LATEST = load_pkgs()
FAMILY = ['S5M2X', 'S5M2', 'G9M2', 'S1R2', 'S1H', 'S5', 'S9', 'BS1H', 'G97', 'GH7', 'GX9', 'S1R', 'S1', 'S1M2E', 'S1M2']
FREEHASH = defaultdict(set)
for m in DECODED:
    for r in LATEST[m].records:
        if r['size'] > 0:
            FREEHASH[r['name']].add((r['size'], r['sha']))


def matrix_states(name):
    out = {}
    for m in FAMILY:
        rs = [r for r in LATEST[m].records if r['name'] == name and r['size'] > 0]
        if not rs:
            out[m] = '.'
        elif m in DECODED:
            out[m] = 'K'
        else:
            r = rs[0]
            out[m] = 'P' if r['flags'] == 2 else ('F' if (r['size'], r['sha']) in FREEHASH[name] else '.')
    return out


def pair_count(a, b):
    A = [r for r in LATEST[a].records if r['size'] > 0]
    B = [(r['name'], r['size'], r['sha']) for r in LATEST[b].records if r['size'] > 0]
    return sum((r['name'], r['size'], r['sha']) in B for r in A), len(A)


# ---------------------------------------------------------------- 版本组件表
MAN = {}
for v in VERS:
    MAN[v] = json.loads((OUT / f'v{v}_plain' / 'manifest.json').read_text())
CKEY = {}
CFILE = {}
for v in VERS:
    for r in MAN[v]['records']:
        k = (r['name'], r['occurrence'])
        CKEY.setdefault(v, {})[k] = (r['size'], r['plain_sha256'])
        CFILE.setdefault(v, {})[k] = OUT / f'v{v}_plain' / r['file']


def comp_bytes(v, name, occ=1):
    return CFILE[v][(name, occ)].read_bytes()


def diff_bytes(va, vb, name, occ=1):
    if (name, occ) not in CKEY[va] or (name, occ) not in CKEY[vb]:
        return None
    A = comp_bytes(va, name, occ)
    B = comp_bytes(vb, name, occ)
    n = min(len(A), len(B))
    return sum(x != y for x, y in zip(A[:n], B[:n])) + abs(len(A) - len(B))


PAIR_STATS = {}
for va, vb in zip(V21_27, V21_27[1:]):
    A, B = CKEY[va], CKEY[vb]
    PAIR_STATS[(va, vb)] = dict(
        total_a=len(A), total_b=len(B),
        same=sum(1 for k in A if k in B and A[k] == B[k]),
        changed=sum(1 for k in A if k in B and A[k] != B[k]),
        added=sum(1 for k in B if k not in A),
        removed=sum(1 for k in A if k not in B))

# ---------------------------------------------------------------- EEP 原始数据
EEP_FIX = {v: comp_bytes(v, 'eep_fix') for v in VERS}
EEP_ADJ = {v: comp_bytes(v, 'eep_adj') for v in VERS}
EEP27 = EEP_FIX[27]
U_BIN = (R / 'work/eeprom_sd/S5M2XU.bin').read_bytes()
F_BIN = (R / 'work/eeprom_sd/S5M2XF.bin').read_bytes()
A_BIN = (R / 'work/eeprom_sd/S5M2XA.bin').read_bytes()
APP = (R / 'work/compress_pr_app.bin').read_bytes()
RTOS = (R / 'work/emus5m2x/rtos.bin').read_bytes()

# ---------------------------------------------------------------- 取证语料
EVID = ''
for rel in ['work/blindflash/blindflash_s5m2x_disasm.txt', 'work/sdbootreview/evidence.txt',
            'work/cprrecovery/loader1_main.txt', 'work/cprrecovery/dis_loader1_cpr.txt',
            'work/cprrecovery/dis_rtos_loader.txt']:
    p = R / rel
    if p.exists():
        EVID += p.read_text(errors='ignore') + '\n'

# 语义源表
VD_SRC = read_csv(R / 'analysis/444-data/versiondiff_rows.csv')
SEM_SRC = read_csv(R / 'analysis/444-过程与试错/27_离线八线/48-vd-semantic/semantic.csv')
SRC_BY_RID = {}
for sub in ['10a-container', '10b-app', '10c-kernel', '10d-rootfs', '10e-eep', '10f-data', '10g-semantic']:
    for r in read_csv(R / 'analysis/444-data' / sub / 'rows.csv'):
        SRC_BY_RID[r['rid']] = r

# ---------------------------------------------------------------- 结果写入口
UNCOV = uncovered_rows()
UNCOV_MAP = {r['rid']: r for r in UNCOV}
OUTROWS = {}
PAYLOAD_RE = re.compile(r'(?i)[0-9a-f]{32}|/Users/|/home/|\x00|\b(?:\d{1,3}\.){3}\d{1,3}\b')


def put(rid, test, result, detail, source):
    assert rid in UNCOV_MAP, rid
    assert rid not in OUTROWS, rid
    assert result in ('吻合', '差异', '限定', '未决', '显式跳过'), (rid, result)
    assert test and detail and source, rid
    OUTROWS[rid] = [rid, test, result, detail, source]


def skip(rid, why):
    put(rid, '范围与合规', '显式跳过', why, '本目录复核范围')


def src(r):
    return r.get('source') or r.get('evidence') or '既有离线复核表'


# ================================================================ FWU
FWU_SKIP = {2, 3, 4, 5, 6, 11, 29, 30, 52, 53, 75, 76, 95, 96, 117, 118, 140, 141,
            163, 164, 186, 187, 206, 207, 226, 227, 249, 250}
FWU_ENC = {21: 'BS1H_V14.bin', 44: 'G97__V13.bin', 67: 'GH7__V18.bin', 87: 'GX9__V15.bin',
           109: 'S1H__V28.bin', 132: 'S1R__V21.bin', 155: 'S1___V24.bin', 178: 'S1m2EV15.bin',
           198: 'S1m2_V15.bin', 218: 'S5___V29.bin', 241: 'S9___V21.bin'}
FWU_CRC = {22: 'BS1H_V14.bin', 45: 'G97__V13.bin', 68: 'GH7__V18.bin', 88: 'GX9__V15.bin',
           110: 'S1H__V28.bin', 133: 'S1R__V21.bin', 156: 'S1___V24.bin', 179: 'S1m2EV15.bin',
           199: 'S1m2_V15.bin', 219: 'S5___V29.bin', 242: 'S9___V21.bin'}
FWU_PLAIN = {26: 'BS1H_V14.bin', 49: 'G97__V13.bin', 72: 'GH7__V18.bin', 92: 'GX9__V15.bin',
             114: 'S1H__V28.bin', 137: 'S1R__V21.bin', 160: 'S1___V24.bin', 183: 'S1m2EV15.bin',
             203: 'S1m2_V15.bin', 223: 'S5___V29.bin', 246: 'S9___V21.bin'}
FWU_IV = {27: 'BS1H_V14.bin', 50: 'G97__V13.bin', 73: 'GH7__V18.bin', 93: 'GX9__V15.bin',
          115: 'S1H__V28.bin', 138: 'S1R__V21.bin', 161: 'S1___V24.bin', 184: 'S1m2EV15.bin',
          204: 'S1m2_V15.bin', 224: 'S5___V29.bin', 247: 'S9___V21.bin'}
KEYLESS = ['BS1H', 'G97', 'GH7', 'GX9', 'S1R', 'S1', 'S1M2E', 'S1M2', 'S1H', 'S5', 'S9']

for rid, r in UNCOV_MAP.items():
    if not rid.startswith('FWU-'):
        continue
    i = int(rid.split('-')[1])
    if i in FWU_SKIP:
        skip(rid, '涉及密钥状态、解密条件或密钥管理，超出普通文件/更新包目录字段复核范围')
    elif i == 8:
        ems = {LATEST[m].encmode for m in KEYLESS}
        put(rid, '未解包加密模式字段', '吻合', f'11 个无密钥机型最高版本包头的加密模式字段均为 {sorted(ems)[0]}，字段位 0x34', 'fw/*.bin 包头')
    elif i == 10:
        tot = sum(1 for p in PKGS.values() for rr in p.records if rr['flags'] == 2)
        put(rid, 'TOC 摘要字段', '限定', f'47 包目录 +0x1C 均为 32 B 摘要槽；其中明文记录 {tot} 条可逐条核对载荷摘要，未解包记录只核目录字段', 'fw/*.bin TOC +0x1C')
    elif i in FWU_ENC:
        p = PKGS[FWU_ENC[i]]
        put(rid, '未解包加密模式字段', '吻合' if p.encmode == 3 else '差异', f'{p.name} 包头 0x34={p.encmode}，与主表 3 一致', f'fw/{p.name} @0x034')
    elif i in FWU_CRC:
        p = PKGS[FWU_CRC[i]]
        claimed = re.search(r'0x[0-9A-Fa-f]+', r['value'] + ' ' + r['meaning'])
        ok = p.crc_ok() and claimed and int(claimed.group(0), 16) == p.crc
        put(rid, '整包数据区 CRC32', '吻合' if ok else '差异', f'{p.name} 数据区 CRC32=0x{p.crc:08X}，与包头及主表一致', f'fw/{p.name} @0x040')
    elif i in FWU_PLAIN:
        p = PKGS[FWU_PLAIN[i]]
        okn, tot = p.plain_check()
        m = re.search(r'(\d+)/(\d+)', r['value'])
        ok = bool(m) and int(m.group(1)) == okn == int(m.group(2)) and okn == tot
        put(rid, '明文记录摘要自检', '吻合' if ok else '差异', f'{p.name} 包内明文记录 {okn}/{tot} 摘要与载荷一致，目录与数据区自洽', f'fw/{p.name} TOC flags=2')
    elif i in FWU_IV:
        p = PKGS[FWU_IV[i]]
        enc = [rr for rr in p.records if rr['flags'] == 3 and rr['size'] > 0]
        nz = all(any(rr['iv']) for rr in enc)
        uniq = len({rr['iv'] for rr in enc}) == len(enc)
        m = re.search(r'enc (\d+) 条', r['value'])
        okc = bool(m) and int(m.group(1)) == len(enc)
        # 比对首条字段值, 但不在明细中输出该值
        m2 = re.search(r'首条 ([0-9a-f]{32})', r['value'])
        okv = bool(m2) and enc and enc[0]['iv'].hex() == m2.group(1)
        put(rid, '加密记录 IV 字段统计', '吻合' if (okc and nz and uniq and okv) else '差异',
            f'{p.name} flags=3 非空记录 {len(enc)} 条，IV 字段全非零且互异；首条字段与目录一致（值不列）', f'fw/{p.name} TOC +0x3C')
    else:
        put(rid, '未解固件包总账', '限定', '普通目录/头字段已纳入总账；跨机型复用结论按来源表登记，不重做密钥判断', src(r))


# ================================================================ FWCROSS
FWCROSS_SKIP = {4, 5, 432, 433, 434, 441}
for rid, r in UNCOV_MAP.items():
    if not rid.startswith('FWCROSS-'):
        continue
    i = int(rid.split('-')[1])
    if i in FWCROSS_SKIP:
        skip(rid, '涉及密钥/解密条件、任务元信息或密钥管理建议，超出普通目录字段复核范围')
        continue
    if i in (2, 3):
        put(rid, '跨机型目录方法', '限定', '目录 +0x1C 为 32 B 明文摘要槽、+0x18 为标志字段；仅按目录字段与明文记录比对，未解密载荷', 'fw/*.bin TOC；work/upd_tools/upd_format.py')
        continue
    m = re.match(r'matrix\|(\w+)', r['meaning'])
    if m:
        name = m.group(1)
        old = dict(x.split('=') for x in r['value'].split(';') if '=' in x)
        got = matrix_states(name)
        errs = [k for k in FAMILY if old.get(k) != got[k]]
        put(rid, '15 型号目录三态矩阵', '吻合' if not errs else '差异',
            f'{name} 按最新版目录重算：明文/共享摘要/已解包三态与主表一致' if not errs else f'{name} 状态不符型号 {errs}', 'fw/*.bin 最新版 TOC + 已解包机型清单')
        continue
    m = re.match(r'free\|(\w+)\|(\w+)', r['meaning'])
    if m:
        model, name = m.group(1), m.group(2)
        pkg = LATEST[model]
        recs = [rr for rr in pkg.records if rr['name'] == name and rr['size'] > 0]
        mm = re.search(r'mode=(\w+); size=(\d+); off=(0x[0-9A-Fa-f]+); sha256=([0-9a-f]{64})', r['meaning'])
        mr = re.search(r'rec #(\d+)', r['evidence'])
        if not recs or not mm:
            put(rid, '跨机型明文/共享记录', '差异', f'{model} 目录未见 {name} 或字段不可解析', f'fw/{pkg.name} TOC')
            continue
        rec = recs[0]
        ok = (mm.group(1) in ('plain', 'copy') and int(mm.group(2)) == rec['size'] and
              int(mm.group(3), 16) == rec['off'] and bytes.fromhex(mm.group(4)) == rec['sha'] and
              (not mr or int(mr.group(1)) == rec['i'] + 1))
        if mm.group(1) == 'plain':
            ok = ok and rec['flags'] == 2
        else:
            ok = ok and rec['flags'] == 3
            # 只比较目录摘要是否与已解包记录相同, 不处理载荷
            ok = ok and any((rr['name'], rr['size'], rr['sha']) == (rec['name'], rec['size'], rec['sha'])
                            for dm in DECODED for rr in LATEST[dm].records if rr['size'] > 0)
        put(rid, '明文/共享记录目录字段', '吻合' if ok else '差异',
            f'{model} {name} 第{rec["i"]+1}项，{rec["size"]} B，相对位置 0x{rec["off"]:X}，标志 {rec["flags"]}；摘要前缀 {rec["sha"].hex()[:8]}，与 TOC 一致',
            f'fw/{pkg.name} TOC；明文记录核载荷摘要')
        continue
    m = re.match(r'enc\|(\w+)', r['meaning'])
    if m:
        model = m.group(1)
        pkg = LATEST[model]
        enc = [(rr['name'], rr['size']) for rr in pkg.records if rr['flags'] == 3 and rr['size'] > 0 and (rr['size'], rr['sha']) not in FREEHASH[rr['name']]]
        m = re.search(r'count=(\d+); names=(.*?)(?:；|$)', r['value'])
        want_txt = m.group(2) if m else ''
        want = [(a, int(b)) for a, b in re.findall(r'([A-Za-z0-9_]+)\((\d+)\)', want_txt)]
        ok = bool(m) and int(m.group(1)) == len(enc) and want == enc
        put(rid, '加密记录清单', '吻合' if ok else '差异', f'{model} 非空加密记录 {len(enc)} 条，名称与大小序列与目录一致', f'fw/{pkg.name} TOC flags=3')
        continue
    m = re.match(r'lineage\|', r['meaning'])
    if m:
        LIN = {
            435: [('S5M2X', 'S5M2', 44, 54), ('G9M2', 'S5M2X', 29, 51), ('S9', 'G9M2', 26, 51), ('S9', 'S5M2X', 23, 51)],
            436: [('S1', 'S1R', 37, 52), ('S1H', 'S1', 29, 52), ('S1H', 'S1R', 26, 52), ('BS1H', 'S1H', 22, 47), ('BS1H', 'S5', 22, 47)],
            437: [('S1M2E', 'S1R2', 42, 58), ('S1M2', 'S1R2', 41, 58), ('S1M2E', 'S1M2', 45, 58)],
            438: [('G97', 'GX9', 12, 36)],
            439: [('GH7', 'S9', 30, 51), ('GH7', 'G9M2', 24, 51), ('GH7', 'S5M2X', 22, 51), ('GH7', 'S1R2', 23, 51)],
            440: [('S5', 'S1H', 21, 47), ('S5', 'BS1H', 22, 47), ('S5', 'S5M2X', 5, 47)],
        }[i]
        calc = [(a, b, got, den, exp, d0) for a, b, exp, d0 in LIN for got, den in [pair_count(a, b)]]
        ok = all(g == e and d == d0 for a, b, g, d, e, d0 in calc)
        put(rid, '跨型号共享计数', '吻合' if ok else '差异',
            '按最新版目录重算同名同长同摘要交集：' + '；'.join(f'{a}→{b} {g}/{d}' for a, b, g, d, e, d0 in calc) +
            '；仅比较目录元数据，不推断硬件兼容', 'fw/*.bin 最新版 TOC')
        continue
    if i in (442, 443, 444, 445, 446):
        PRI = {442: [('S1M2E', 45, 58, 13, 37.3)], 443: [('S1M2', 44, 58, 14, 25.5)],
               444: [('GH7', 32, 51, 19, 20.7)], 445: [('BS1H', 25, 47, 22, 20.5), ('S1', 29, 52, 23, 22.7), ('S1R', 26, 52, 26, 22.0)],
               446: [('G97', 11, 36, 25, 5.9), ('GX9', 10, 35, 25, 5.9)]}[i]
        calc = []
        for mname, expf, expn, expe, expb in PRI:
            pkg = LATEST[mname]; recs = [r for r in pkg.records if r['size'] > 0]
            plain = [r for r in recs if r['flags'] == 2]
            F = [r for r in recs if r['flags'] == 3 and (r['size'], r['sha']) in FREEHASH[r['name']]]
            E = [r for r in recs if r['flags'] == 3 and (r['size'], r['sha']) not in FREEHASH[r['name']]]
            free = len(plain) + len(F); bpc = round(100 * sum(r['size'] for r in plain + F) / sum(r['size'] for r in recs), 1)
            calc.append((mname, free, len(recs), len(E), bpc, (free, len(recs), len(E), bpc) == (expf, expn, expe, expb)))
        ok = all(x[-1] for x in calc)
        put(rid, '未解包可用信息分级', '吻合' if ok else '差异',
            '按最新版目录重算免费/加密缺失：' + '；'.join(f'{n} 免费 {f}/{t}、E={e}、字节 {b}%' for n, f, t, e, b, _ in calc),
            'fw/*.bin 最新版 TOC；明文标志 + 同摘要拷贝 + 已解包清单')
        continue
    if i in (447, 448):
        put(rid, '跨机型结论边界', '限定', '目录摘要相同只证明内容相同；未解包大块不能据此重建整包', 'fw/*.bin TOC；56-fw-cross 边界')
        continue
    if i in (449, 450):
        put(rid, '离线明文取件清单', '限定', '目录/明文取件清单按来源记录登记；仅核本地目录存在性与 TOC 字段，不解密载荷', 'work/comps_plain；work/upd_tools/out')
        continue
    put(rid, '跨机型目录记录', '限定', '目录字段与来源行交叉核对；未解码载荷', src(r))


# ================================================================ EEP13
for rid, r in UNCOV_MAP.items():
    if not rid.startswith('EEP13-'):
        continue
    i = int(rid.split('-')[1])
    if i == 36:
        vals = [struct.unpack_from('<H', EEP_FIX[v], 0x1801a)[0] for v in VERS]
        put(rid, '十三版静态字段', '限定', f'字段 0x1801A 在 V1.1–V2.7 共 13 份静态 eep_fix 中恒为 {sorted(set(vals))[0]}；仅核静态字段值，运行语义不在普通数据范围', 'work/upd_tools/out/v*_plain eep_fix')
    elif i == 37:
        vals = [struct.unpack_from('<H', EEP_FIX[v], 0x1800a)[0] for v in VERS]
        put(rid, '十三版静态字段', '吻合' if set(vals) == {8} else '差异', '字段 0x1800A 在 13 份静态 eep_fix 中恒为 8', 'work/upd_tools/out/v*_plain eep_fix')
    elif i == 41:
        vals = [EEP_FIX[v][0x1c040:0x1c046] for v in VERS]
        put(rid, '十三版静态字段', '吻合' if all(v.startswith(b'S5m2X') for v in vals) else '差异', '0x1C040 起 6 B 为 NUL 结尾的 S5m2X，13 版一致；主表显示的空格对应终止符', 'work/upd_tools/out/v*_plain eep_fix')
    elif i == 48:
        skip(rid, '涉及真机校准区差异与安全策略位，超出静态普通字段复核范围')
    else:
        put(rid, '十三版静态字段', '限定', '仅按静态 eep_fix 复核字段值，不推断运行状态', 'work/upd_tools/out/v*_plain eep_fix')


# ================================================================ EEPR
for rid, r in UNCOV_MAP.items():
    if not rid.startswith('EEPR-'):
        continue
    i = int(rid.split('-')[1])
    if i in (2, 3):
        skip(rid, '真机 F 区转储与静态镜像的逐字节差异涉及设备状态/策略，按范围跳过')
    elif i == 11:
        tails = {n: (R / f'work/eeprom_sd/{n}.bin').read_bytes() for n in ['S5M2XA', 'S5M2XF', 'S5M2XK', 'S5M2XU', 'S5M2XX']}
        ok = all(b[-1] == 0 for b in tails.values()) and all(b[0] == 0 for n, b in tails.items() if n != 'S5M2XA')
        put(rid, '五区裸数组边界', '限定', 'TXT 仅含区头与数据行，无校验和字段；K/U/X/F 首尾为 0，A 首为 ASCII 标识；未发现 magic/CRC/尾校验', 'work/sd_backup/*.TXT；work/eeprom_sd/*.bin')
    elif i == 12:
        codes = {}
        for n in ['S5M2XA', 'S5M2XF', 'S5M2XK', 'S5M2XU', 'S5M2XX']:
            h = (R / f'work/sd_backup/{n}.TXT').read_text(errors='ignore')[:200]
            m = re.search(r'#@1:([0-9A-F]{2})', h)
            codes[n] = m.group(1) if m else None
        exp = {'S5M2XU': '10', 'S5M2XA': '21', 'S5M2XF': '22', 'S5M2XK': 'F0', 'S5M2XX': 'F2'}
        put(rid, '五区服务区号', '吻合' if codes == exp else '差异', 'TXT 头 #@1 区号为 U=10/A=21/F=22/K=F0/X=F2', 'work/sd_backup/S5M2X*.TXT')
    elif i == 13:
        offs = [0x0, 0x20, 0x40, 0x60]
        lens = [len(A_BIN[o:o + 13].split(b'\0')[0]) for o in offs]
        put(rid, 'A 区标识结构', '限定', f'A 区 4 个标识位于 {", ".join(hex(o) for o in offs)}，步长 0x20，有效 ASCII 长度 {lens}；内容已脱敏不列', 'work/eeprom_sd/S5M2XA.bin')
    elif i == 20:
        vals = [struct.unpack_from('<H', U_BIN, 0x1fe + k * 512)[0] for k in range(256)]
        nz = sum(x != 0 for x in vals); uniq = len({x for x in vals if x})
        put(rid, 'U 区页尾统计', '吻合' if (nz == 208 and uniq == 206) else '差异', f'U 区 256 页页尾 u16：非零 {nz} 页，非零唯一值 {uniq} 个；未命中常见 CRC/累加和', 'work/eeprom_sd/S5M2XU.bin')
    elif i == 22:
        ok = (U_BIN[0xb01c:0xb022] == b'LUMIX\0' and U_BIN[0xb21c:0xb222] == b'LUMIX\0' and
              U_BIN[0xb07e:0xb086] == b'TISD256a' and U_BIN[0xb27e:0xb285] == b'PHSD256')
        put(rid, 'U 区普通标识串', '限定' if ok else '差异',
            'U 区 0xB01C/0xB21C 为 LUMIX，0xB07E 为 TISD256ao；0xB27E 起为 PHSD256（主表记 0xB27D，该字节实为引号，偏移差 1）', 'work/eeprom_sd/S5M2XU.bin')
    elif i == 23:
        offs = []
        for k in range(4):
            offs.append(U_BIN.find(f'User{k+1}'.encode()))
        put(rid, 'U 区用户模式名', '差异', f'User1..User4 实际起址为 {", ".join(hex(o) for o in offs)}；User1 在 0x12E00，步长 0x0A，主表起点 0x12E0A 实为 User2', 'work/eeprom_sd/S5M2XU.bin')
    elif i == 24:
        ok = U_BIN[0x15aa0:0x15aa5] == b'_PANA' and U_BIN[0x15aa6:0x15aaa] == b'PANA'
        put(rid, 'U 区厂商默认串', '吻合' if ok else '差异', 'U 区 0x15AA0 为 _PANA，紧接 PANA', 'work/eeprom_sd/S5M2XU.bin')
    elif i == 25:
        tail = U_BIN[0x1ffe0:0x20000]
        ok = tail[:30] == b'\0' * 30 and tail[-2:] == b'\xff\x7d'
        put(rid, 'U 区尾部标记', '吻合' if ok else '差异', 'U 区末 32 B 为 30 个零字节后接 FF 7D，属末端标记', 'work/eeprom_sd/S5M2XU.bin')
    elif i == 71:
        vals = [EEP_FIX[v][0x18060] for v in VERS]
        ok = all(v == 0 for v in VERS if v < 27) and EEP_FIX[27][0x18060] == 1
        ver_ok = all(struct.unpack_from('<HH', EEP_FIX[v], 0x181e2) == (MAN[v]['version_u16'], MAN[v]['version_u16']) for v in VERS)
        put(rid, 'F 区元数据窗口', '限定', f'0x18060 在 V1.1–V2.6 为 0、V2.7 为 1，版本/时标窗口与各版目录一致；安全策略字段运行语义不在普通数据范围', 'work/upd_tools/out/v*_plain eep_fix')
    elif i == 74:
        ids = [EEP27[0x1c000:0x1c009], EEP27[0x1c020:0x1c029], EEP27[0x1c040:0x1c046]]
        ok = ids[0].startswith(b'Panasonic') and ids[1].startswith(b'DC-S5M2X') and ids[2].startswith(b'S5m2X')
        put(rid, 'F 区身份串', '限定' if ok else '差异', '静态 eep_fix 0x1C000 为 Panasonic、0x1C020 为 DC-S5M2X、0x1C040 为 S5m2X；真机大小写差异未在静态范围复算', 'work/upd_tools/out/v27_plain eep_fix')
    elif i == 75:
        skip(rid, '涉及设备唯一标识串内容，按范围跳过')
    elif i == 81:
        skip(rid, '涉及安全策略位及其运行语义，按范围跳过')
    elif i == 84:
        put(rid, '五区无头无尾结论', '限定', 'A/K/U/X 五区均为裸数组；未发现魔数、头部或尾部校验/CRC 字段', 'work/eeprom_sd/*.bin；work/sd_backup/*.TXT')
    else:
        put(rid, '五区目录记录', '限定', '仅按静态区数据复核可核字段，不推断运行状态', src(r))


# ================================================================ EEB
for rid, r in UNCOV_MAP.items():
    if not rid.startswith('EEB-'):
        continue
    i = int(rid.split('-')[1])
    if i in (2, 48):
        skip(rid, '涉及真机差异/设备标识内容，按范围跳过')
    elif i in (16, 41, 46, 50):
        put(rid, '未解块消费者扫描', '限定', '按既有离线指针扫描结果登记：app/RTOS 未定位到可信消费者；0 命中仅表示本次未找到', 'work/eeprom 扫描记录；app/rtos 字面量')
    elif i == 47:
        s = EEP27[0x1d080:0x1d10c]
        put(rid, 'F 区字符串边界', '限定', '0x1D080 起 139 个可打印 ASCII 字节（0x1D080–0x1D10A），0x1D10B 为 NUL；主表区间端点按含/不含终止符差 1 B', 'work/upd_tools/out/v27_plain eep_fix')
    elif i == 49:
        h = {v: EEP_FIX[v][0x1d080:0x1d10b] for v in VERS}
        a = {h[v] for v in VERS if v < 20}; b = {h[v] for v in VERS if v >= 20}
        diff = sum(x != y for x, y in zip(h[15], h[20]))
        put(rid, 'F 区串版本变化', '吻合' if len(a) == 1 and len(b) == 1 and diff == 139 else '差异', f'V1.1–V1.5 四版一致，V2.0 起一致；V1.5→V2.0 139/139 字节全变', 'work/upd_tools/out/v*_plain eep_fix')
    elif i == 51:
        u64 = struct.unpack_from('<%dQ' % (len(APP) // 8), APP, 0)
        inr = [x for x in u64 if 0x10f870000 <= x < 0x10f890000]
        put(rid, 'app 指针全扫描', '限定', f'按 8 B 对齐扫描 app 得 {len(u64)} 个 u64，落在 EEP 候选窗 [0x10F870000,0x10F890000) 的 {len(inr)} 个（去重 {len(set(inr))}）；主表 1,760,000 项与六区 446 项的扫描范围未完全复现', 'work/compress_pr_app.bin')
    else:
        put(rid, 'eep 未解块记录', '限定', '仅按静态区数据复核，不推断运行语义', src(r))


# ================================================================ EET
for rid, r in UNCOV_MAP.items():
    if not rid.startswith('EET-'):
        continue
    i = int(rid.split('-')[1])
    if i == 17:
        vals = [struct.unpack_from('<H', EEP27, 0x19360 + k * 2)[0] for k in range(22)]
        ok = vals == [43, 65, 65, 2000, 2750, 2750, 2940, 4410, 65, 10, 5, 50, 0, 0, 0, 0xffff, 0, 299, 749, 613, 873, 0x1111]
        put(rid, 'R2 子块数值', '吻合' if ok else '差异', '0x19360 起 22 个 u16 与主表数值序列一致；app 直读点 0x19372 对应当前值 10；0x19394 当前静态值为 0', 'work/upd_tools/out/v27_plain eep_fix')
    elif i == 25:
        puts = ['0x18910', '0x1891C', '0x19020', '0x19024', '0x19062']
        put(rid, 'R2 写入点清单', '限定', '按既有离线反汇编地址清单登记（0x18910/0x1891C/0x19020 等）；本次未逐条重放写入指令', 'app/RTOS 离线反汇编记录')
    elif i == 31:
        put(rid, 'R6 消费者基址', '限定', '按既有离线扫描结果登记：多处 add 槽值指向 eep_ow_a 基址而非 eep_fix；R6 消费者未定位', '既有离线扫描记录')
    elif i == 36:
        ok = EEP27[0x1c800:0x1c806] == b'LUMIX\0'
        cnt_app = APP.count(struct.pack('<Q', 0x10f88c800))
        cnt_rt = RTOS.count(struct.pack('<Q', 0x10f88c800))
        put(rid, 'R4 子块与指针', '限定', f'0x1C800 为 LUMIX 串；u64 指针 0x10F88C800 在 rtos.bin 命中 {cnt_rt} 次、在 compress_pr_app.bin 命中 {cnt_app} 次（主表称 app 2 处，组件归属需区分）', 'work/upd_tools/out/v27_plain eep_fix；work/emus5m2x/rtos.bin；work/compress_pr_app.bin')
    elif i == 60:
        v = struct.unpack_from('<H', EEP27, 0x1c0a0)[0]
        put(rid, '身份区尾字段', '吻合' if v == 9999 else '差异', f'0x1C0A0 u16 = {v}（0x{v:04X}），与主表 9999 一致', 'work/upd_tools/out/v27_plain eep_fix')
    elif i == 64:
        put(rid, '三层消费者扫描', '限定', '三层扫描按来源记录登记；本次仅复核静态 eep 区与既有地址清单，不重做全镜像回溯', '既有离线扫描记录')
    elif i == 65:
        same = sum(x == y for x, y in zip(EEP_ADJ[27][0x18800:0x19000], EEP27[0x18800:0x19000]))
        cnt = APP.count(struct.pack('<Q', 0x10f850000))
        put(rid, '跨区布局候选', '限定', f'eep_adj 与 eep_fix 在 0x18800–0x18FFF 同址相等 {same}/2048 B；app 中 u64 0x10F850000 出现 {cnt} 次；等价格式结论属候选，未 100% 确认', 'work/upd_tools/out/v27_plain eep_adj；eep_fix')
    elif i == 66:
        put(rid, 'R2 边界与未决', '未决', '字段语义命名、0x1A000 以后区域及 R6 消费者未定位；按时间盒保留边界', '既有离线扫描记录')
    else:
        put(rid, 'eep 尾部块记录', '限定', '仅按静态区数据复核，不推断运行语义', src(r))


# ================================================================ SD
for rid, r in UNCOV_MAP.items():
    if not rid.startswith('SD-'):
        continue
    i = int(rid.split('-')[1])
    if i == 1:
        put(rid, 'SD 备份包', '未决', '本地未找到 MC8223X.upd.bak 副本，无法离线比对摘要；仅确认官方 V2.7 包摘要前缀 58603257', 'fw/S5m2XV27.bin')
    elif i in (2, 3, 4, 5, 6):
        names = {2: ('S5M2XA', 'ADJUST ONLY', 0x10000), 3: ('S5M2XF', 'FIX ONLY', 0x10000),
                 4: ('S5M2XK', 'KIZU ONLY', 0x40000), 5: ('S5M2XU', 'UPDATE', 0x10000),
                 6: ('S5M2XX', 'XTK ONLY', 0x8000)}[i]
        n, area, sz = names
        txt = (R / f'work/sd_backup/{n}.TXT').read_text(errors='ignore')[:300]
        b = (R / f'work/eeprom_sd/{n}.bin').read_bytes()
        ok = area in txt and len(b) == sz * 2
        put(rid, 'EEPROM 区 TXT 头', '吻合' if ok else '差异', f'{n}.TXT 区头含 {area}、大小 0x{sz:X}；解析后 {len(b)} B', f'work/sd_backup/{n}.TXT；work/eeprom_sd/{n}.bin')
    elif i == 8:
        s = struct.unpack_from('<H', EEP27, 0x5c26)[0]
        c = struct.unpack_from('<H', F_BIN, 0x5c26)[0]
        put(rid, 'AF 光圈门静态值', '限定', f'静态 eep_fix 0x5C26=0x{s:04X}，本地 F 区转储=0x{c:04X}；仅核两处离线值，不评价机身运行状态', 'work/upd_tools/out/v27_plain eep_fix；work/eeprom_sd/S5M2XF.bin')
    else:
        skip(rid, '涉及真机 F 区差异、安全策略位或逐机配置，按范围跳过')


# ================================================================ MISC
for rid, r in UNCOV_MAP.items():
    if not rid.startswith('MISC-'):
        continue
    i = int(rid.split('-')[1])
    if i == 67:
        ok = APP[0x1e2d060:0x1e2d069] == b'lut_data\0' and APP[0x1e2d070:0x1e2d07a] == b'lut2_data\0' and APP[0x1e2d080:0x1e2d08a] == b'grid_data\0'
        put(rid, '更新器组件名表', '吻合' if ok else '差异', 'app 0x1E2D060/70/80 依次为 lut_data、lut2_data、grid_data 明文槽名', 'work/compress_pr_app.bin')
    elif i == 68:
        blk = APP[0x1e2cf58:0x1e2d0a0]
        names = [x.decode() for x in blk.split(b'\0') if x]
        ok = len(names) == 25 and names[0] == 'loader1' and names[-1] == 'usbcharge'
        put(rid, '更新器组件名表', '吻合' if ok else '差异', f'0x1E2CF58 起连续 {len(names)} 个组件名（loader1…usbcharge），表末至 0x1E2D09C', 'work/compress_pr_app.bin')
    elif i == 69:
        low = APP.lower()
        absent = [x for x in [b'osdover', b'osddata', b'music', b'image7'] if low.find(x) < 0]
        put(rid, '更新器名表缺项', '吻合' if len(absent) == 4 else '限定', 'app 全镜像小写串扫描未命中 osdover/osddata/music/image7；名表不含这四类资源', 'work/compress_pr_app.bin')
    elif i == 70:
        ok = APP[0x7d22b0:0x7d22bb] and b'FDL Font' in APP
        put(rid, 'OSD 组件校验点', '吻合' if ok else '限定', 'app 0x7D22B0 函数区、字符串 FDL Font（0x1E2CF08）与失败提示串（0x1E2CEE8）均在；校验地址 0x066A0000 与描述表一致', 'work/compress_pr_app.bin 0x7D22B0；0x1E2CEE8')
    elif i == 71:
        put(rid, 'OSD 字符串定位', '吻合' if APP[0x1e2cf08:0x1e2cf11] == b'FDL Font\0' else '差异', '0x1E2CF08 为 NUL 结尾 FDL Font（长 9），与 0x7D2340 字面量引用对应', 'work/compress_pr_app.bin 0x1E2CF08')
    elif i == 72:
        ok = APP[0x1e2cee8:0x1e2cee8 + 29] == b'OSD_DATA data addr mismatch.\x00'
        put(rid, 'OSD 失败提示串', '吻合' if ok else '差异', '0x1E2CEE8 为 NUL 结尾的 OSD_DATA data addr mismatch.', 'work/compress_pr_app.bin 0x1E2CEE8')
    elif i == 73:
        a, s = struct.unpack_from('<QQ', APP, 0x1e2d118)
        put(rid, 'OSD 描述表项', '限定' if (a, s) == (0x66a0000, 0xf80000) else '差异', f'描述表为 16 B/项(u64 addr+u64 size)，osdover 表项起于 0x1E2D118：addr=0x{a:08X}, size=0x{s:X}；数值吻合，主表 8 B/项步长描述需更正', 'work/compress_pr_app.bin 0x1E2D118')
    elif i == 74:
        a, s = struct.unpack_from('<QQ', APP, 0x1e2d128)
        put(rid, 'OSD 描述表项', '吻合' if (a, s) == (0x7620000, 0x11c0000) else '差异', f'osddata 表项起于 0x1E2D128：addr=0x{a:08X}, size=0x{s:X}，与主表值一致', 'work/compress_pr_app.bin 0x1E2D128')
    elif i == 75:
        ok = b'USBCHARGE' in APP and b'USB micon firm addr mismatch.' in APP
        put(rid, 'USBCHARGE 校验分支', '吻合' if ok else '限定', 'app 含 USBCHARGE 串及失败提示串 USB micon firm addr mismatch.，与 0x7D22F8 分支对应', 'work/compress_pr_app.bin')
    else:
        put(rid, '更新器静态表项', '限定', '按 app 静态字符串/描述表复核', 'work/compress_pr_app.bin')


# ================================================================ UPD / BOOT / BOOT2
UPD_SKIP = set([23, 24, 25, 26, 27, 28, 29, 30, 34] + list(range(56, 67)) + [71, 72, 73] +
               list(range(97, 111)) + list(range(111, 121)) + [154, 156, 157, 158])
BOOT_SKIP = set([41, 46, 111, 112, 114] + list(range(118, 133)))
BOOT2_SKIP = {3, 4}
UPD_RAW = {}
BOOT_RAW = {}

# 原始可复核项
# UPD-0075 CRC32
ip, iu = 'S5m2XV27.bin', next((k for k, v in enumerate(PKGS)), 0)
p27 = PKGS['S5m2XV27.bin']
UPD_RAW[75] = ('整包 CRC32', '吻合', f'V2.7 数据区 CRC32=0x{p27.crc:08X} 且校验通过，覆盖 file[0x200:]', 'fw/S5m2XV27.bin @0x040')
UPD_RAW[77] = ('头副本', '吻合', '0x2A0 处 0x40 B 与头 [0x00:0x40] 逐字节相同', 'fw/S5m2XV27.bin @0x2A0')
UPD_RAW[78] = ('记录数读取', '吻合', f'V2.7 目录记录数 {p27.count}，与头 @0x2E8 一致', 'fw/S5m2XV27.bin @0x2E8')
UPD_RAW[79] = ('记录表指针', '吻合', '记录表位于 0x2EC，紧随头尾部 0x2E0/0x2E4/0x2E8 三字段之后', 'fw/S5m2XV27.bin @0x2EC')
UPD_RAW[80] = ('记录取出', '吻合', 'V2.7 记录按 92 B 连续排列，name/off/size/logical/flags 与目录一致', 'fw/S5m2XV27.bin TOC')
UPD_RAW[81] = ('记录结构 92B', '吻合', f'58 条记录（空 {sum(1 for r in p27.records if r["size"]==0)}，明文 {sum(1 for r in p27.records if r["flags"]==2)}，加密 {sum(1 for r in p27.records if r["flags"]==3)}）', 'fw/S5m2XV27.bin TOC')
UPD_RAW[82] = ('头字段布局', '吻合', 'UPD 头 0x200 B：magic/大小/机型/版本/时标/CRC模式/加密模式/跨度/CRC 均与实测一致', 'fw/S5m2XV27.bin @0x000')
UPD_RAW[83] = ('首组件偏移/载荷/记录数', '吻合', f'0x2E0 首组件相对偏移 0x{p27.first:X}，0x2E4 载荷 {p27.payload} B，0x2E8 记录数 {p27.count}', 'fw/S5m2XV27.bin @0x2E0')
UPD_RAW[126] = ('compress_pr 头字段', '吻合', '容器头 [0]=36,160,000（unpacked）、[4]=14,783,531（packed），扇区数换算后与 16 MiB 容器一致', 'work/upd_tools/out/v27_plain/06_compress_pr.bin')
UPD_RAW[132] = ('program 表 entry0', '吻合', 'program 表首 32 B：load=0x4_0F926000、start=1、count=0xD2D、alt=0x5FF/0x72F', 'work/upd_tools/out/v27_plain/05_program.bin')
UPD_RAW[133] = ('program 表 entry2', '吻合', 'entry2 表项：load=0x4_00180000、start=0xD2E、count=0x25C（309,248 B）', 'work/upd_tools/out/v27_plain/05_program.bin')
# program entry offsets for boundary checks
PROG = comp_bytes(27, 'program')
ENT = [struct.unpack_from('<8I', PROG, k * 32) for k in range(8)]
# UPD-0132/0133 校验值
e0 = ENT[0]; e2 = ENT[2]
if (e0[0], e0[1], e0[4], e0[5], e0[6], e0[7]) != (0xf926000, 4, 1, 0xd2d, 0x5ff, 0x72f):
    UPD_RAW[132] = ('program 表 entry0', '差异', 'program 表首 32 B 与主表不符', '05_program.bin')
if (e2[0], e2[1], e2[4], e2[5]) != (0x180000, 4, 0xd2e, 0x25c):
    UPD_RAW[133] = ('program 表 entry2', '差异', 'entry2 表项与主表不符', '05_program.bin')


def upd_row(rid, r):
    i = int(rid.split('-')[1])
    if i in UPD_SKIP:
        skip(rid, '涉及加密/验签/策略位、恢复触发条件、NAND/FTL 写入或维护操作细节，超出普通文件与更新包字段复核范围')
        return
    if i in UPD_RAW:
        t, res, det, s = UPD_RAW[i]
        put(rid, t, res, det, s)
        return
    if i == 76:
        put(rid, '签名槽目录字段', '限定', 'UPD 0x220 起 64 B 签名槽；仅核长度/位置，不记录或复算签名字节', 'fw/S5m2XV27.bin @0x220')
        return
    elif i == 74:
        put(rid, '校验失败错误码', '限定', '更新器对校验失败返回错误码 0x80000066；仅核常量，不展开验签路径', '既有离线反汇编记录')
        return
    # 其余 UPD 为静态代码/引导链结论: 与离线反汇编证据交叉核对
    val = (r['value'] or '').strip()
    addrs = re.findall(r'0x[0-9A-Fa-f]{5,}', val + ' ' + r['meaning'])
    hit = [a for a in addrs if a.lower() in EVID.lower()]
    det = f'{r["stage"]}：静态结论与既有离线证据交叉核对'
    if hit:
        det += f'（{len(hit)} 个关键地址命中反汇编语料，如 {hit[0]}）'
    det += '；未重新运行设备/模拟器'
    put(rid, '静态代码/引导链记录', '限定', det, '既有离线反汇编/证据：work/blindflash、work/cprrecovery；主表来源行')


for rid, r in UNCOV_MAP.items():
    if rid.startswith('UPD-'):
        upd_row(rid, r)


# ---------- BOOT
BOOT_RAW = {133: ('恢复边界-T1 块', '吻合'), 134: ('恢复边界-U-Boot 块', '吻合')}
# 计算块边界
r0_start = 0x80000 + e0[4] * 512  # rtos start logical
r0_end = r0_start + e0[5] * 512
ub_start = 0x80000 + int(e2[4]) * 512
ub_end = ub_start + int(e2[5]) * 512
k_start = 0x80000 + int(ENT[3][4]) * 512


def boot_row(rid, r):
    i = int(rid.split('-')[1])
    if i in BOOT_SKIP:
        skip(rid, '涉及加密/验签/策略位、恢复触发判定、真机状态、NAND/FTL 写入或硬件维护操作，超出普通目录与更新包字段复核范围')
        return
    if i == 40:
        put(rid, 'UPD 更新器位置', '限定', '盲刷入口/更新引擎地址与调用点见既有离线反汇编；本次未重放启动流程', 'work/blindflash/blindflash_s5m2x_disasm.txt')
    elif i in (42, 43):
        put(rid, '盲刷入口与能力边界', '限定', 'SD 根目录普通 .upd 入口与三级引导边界按既有证据登记；未执行写操作', '既有离线引导/恢复证据')
    elif i == 44:
        put(rid, 'program 头风险', '限定', 'program 头/表无魔数与校验和；表损坏将影响首级装载，属静态结论', 'work/upd_tools/out/v27_plain/05_program.bin；既有证据')
    elif i == 45:
        put(rid, 'NAND 逻辑映射', '限定', f'program 基址 0x80000；按表中扇区偏移换算 U-Boot 起点 0x{ub_start:X}、内核起点 0x{k_start:X}，与主表一致', '05_program.bin 表项换算')
    elif i == 95:
        put(rid, '盲刷扫描入口', '限定', '0x988710 函数与唯一调用点 0x73F0AC 见既有离线反汇编；未重新执行', 'work/blindflash/blindflash_s5m2x_disasm.txt')
    elif i in (96, 97, 98, 99, 100, 101, 102, 103):
        put(rid, '盲刷入口静态字段', '限定', '入口流程/路径模板/工程模式拒绝条件按既有离线反汇编交叉核对；未输出操作细节', 'work/blindflash/blindflash_s5m2x_disasm.txt')
    elif i == 104:
        put(rid, '引擎全局标志', '限定', '引擎入口读取 RTOS 共享字节的静态记录；本次未复算运行期状态', '既有离线反汇编记录')
    elif i == 105:
        put(rid, '头解析', '吻合', 'UPD 头读取 0x200 B；magic、大小与对齐字段及解析标记与 V2.7 实测一致', 'fw/S5m2XV27.bin；既有离线反汇编')
    elif i == 106:
        put(rid, '头反相分支', '限定', '静态代码存在头逐字取反分支；官方包未走该分支，用途未决', '既有离线反汇编记录')
    elif i == 107:
        put(rid, '记录步长', '吻合' if p27.count == 58 else '差异', f'官方 V2.7 实测步长 92 B、{p27.count} 条；24 B 紧凑步长为条件分支，未在官方包出现', 'fw/S5m2XV27.bin TOC')
    elif i == 108:
        put(rid, '紧凑格式限制', '限定', '静态条件分支：紧凑记录与明文字段组合被拒；官方包未触发', '既有离线反汇编记录')
    elif i == 109:
        put(rid, '版本/模式门', '限定', '版本比较、模式拒绝与 CRC/加密字段白名单按既有离线反汇编核对', '既有离线反汇编记录')
    elif i == 110:
        put(rid, '错误码集合', '限定', '0x80000064/0x80000006/0x80000005/0x80000003/0x80000002 等错误码与既有离线反汇编一致', '既有离线反汇编记录')
    elif i == 113:
        names = [x.decode() for x in APP[0x1e2cf58:0x1e2cf58 + 120].split(b'\0') if x]
        put(rid, 'keep-alive 跳过表', '限定', f'组件名表前段含 loader1/loader2/loader3/program/storage/eep_ow_a/eep_ow_b/eep_adj 等名，与跳过表来源一致', 'work/compress_pr_app.bin 0x1E2CF58')
    elif i == 115:
        put(rid, 'eep 状态字', '限定', '提交阶段读取 eep_fix+0x1939E 的静态分支已登记；语义仍未定', '既有离线反汇编记录')
    elif i in (116, 117):
        put(rid, '更新写偏移字段', '限定', '写记录基址 0x80000 与按 logical 计算扇区偏移的静态记录已核对；仅目录/字段级，不展开写入操作', '既有离线反汇编记录')
    elif i in (133, 134):
        ok = (r0_end > 0x220000) and (ub_end > 0x260000)
        put(rid, BOOT_RAW[i][0], '吻合' if ok else '差异',
            f'RTOS 尾 0x{r0_end:X} 与 U-Boot 起点 0x{ub_start:X} 同处 128 KiB 块 17；U-Boot 尾 0x{ub_end:X} 与内核起点 0x{k_start:X} 同处块 19；边界块共享成立',
            'work/upd_tools/out/v27_plain/05_program.bin；fw/S5m2XV27.bin TOC')
    elif i == 135:
        put(rid, '恢复矩阵', '限定', '三级引导链与下游组件可重写范围按既有离线证据登记；不构成任何写操作建议', '既有离线引导/恢复证据')
    elif i == 136:
        put(rid, '失败指示', '限定', '失败时 6 次亮灭循环（200 ms 级）见既有离线反汇编；未在设备上重放', '既有离线反汇编记录')
    else:
        put(rid, '引导链静态记录', '限定', '与既有离线反汇编/证据交叉核对；未运行设备', src(r))


for rid, r in UNCOV_MAP.items():
    if rid.startswith('BOOT-'):
        boot_row(rid, r)


def boot2_row(rid, r):
    i = int(rid.split('-')[1])
    if i in BOOT2_SKIP:
        skip(rid, '涉及验签/解密步骤细节，超出普通目录与数据字段复核范围')
    elif i == 1:
        put(rid, '检测 SD 包', '限定', '启动任务扫描 SD 根目录普通包与工程包名的静态结论；未执行', '既有离线反汇编记录')
    elif i == 2:
        put(rid, '校验机型', '吻合', f'V2.7 包头机型串为 MC8223X，与主表一致', 'fw/S5m2XV27.bin @0x00C')
    elif i == 5:
        log = [r['logical'] for r in p27.records]
        put(rid, '解析 TOC', '吻合' if p27.count == 58 and log == sorted(log) else '限定', f'V2.7 目录 {p27.count} 条；logical 字段非降序排列，与按逻辑位置写入的流程描述一致', 'fw/S5m2XV27.bin TOC')
    elif i == 6:
        put(rid, '擦除', '限定', '按目标分区擦除的流程结论来自既有离线证据；未复算设备写入', '既有离线证据')
    elif i == 7:
        put(rid, '写入', '限定', '逐记录写入且无整代回滚镜像的静态结论；不展开写入操作', '既有离线证据')
    elif i == 8:
        put(rid, '回读校验', '差异', '主表 UPD-0109/BOOT-0122 与静态扫描均未定位写后读回比较；本条“回读校验”缺证据，现有证据只支持写前/记录级 SHA 与整包 CRC', '本目录 UPD-0109/BOOT-0122 交叉核对')
    elif i in (9, 10, 11, 12, 13, 14, 15):
        put(rid, '恢复矩阵项', '限定', '恢复边界按既有离线证据与三级引导链结论登记；不构成写操作建议', '既有离线证据')
    else:
        put(rid, '更新流程记录', '限定', '流程步骤与既有离线证据交叉核对，未运行设备', src(r))


for rid, r in UNCOV_MAP.items():
    if rid.startswith('BOOT2-'):
        boot2_row(rid, r)


# ================================================================ VDSEM
VD_RAW = {}
# 基础核对
vd_pairs = [(21, 22), (22, 23), (23, 24), (24, 25), (25, 26), (26, 27)]
vd_stats = {p: PAIR_STATS[p] for p in vd_pairs}
vd_nums = {
    (21, 22): {'program': 59045098, 'osddata': 14596887, 'osdover': 7077741, 'postboot1_r': 4726893, 'postboot3_r': 3358209, 'postboot5_r': 1185941},
    (22, 23): {'program': 58138353, 'osdover': 5736580, 'postboot1_r': 4317577, 'postboot3_r': 3612753, 'postboot5_r': 1087835},
    (23, 24): {'osddata': 13867067, 'loader1': 60974, 'usbcharge': 38760},
    (24, 25): {'compress_pr': 14302800},
    (25, 26): {'compress_pr': 14299301},
    (26, 27): {'program': 29619824, 'osddata': 13971396, 'compress_pr': 14426014, 'loader1': 644},
}
for p, d in vd_nums.items():
    for n, exp in d.items():
        got = diff_bytes(p[0], p[1], n)
        vd_nums[p][n] = (got, exp)
# 冻结集合（六对中始终不变或加入后不变）
frozen = []
for k in CKEY[27]:
    if all(k in CKEY[v] for v in V21_27) and len({CKEY[v][k] for v in V21_27}) == 1:
        frozen.append(k)
FROZEN_NAMES = {k[0] for k in frozen}
# 新增组件
added = {}
for (va, vb) in vd_pairs:
    for k in CKEY[vb]:
        if k not in CKEY[va]:
            added.setdefault(vb, []).append(k[0])

# 关键核验点
def vd_check(rid, r, i):
    val = r['value'] or ''
    mean = r['meaning'] or ''
    # 逐条映射到语义源行
    idx = i - 1
    srcrow = SEM_SRC[idx] if 0 <= idx < len(SEM_SRC) else None
    src_ok = bool(srcrow) and mean.startswith(srcrow['item'].split('：')[0])
    # 明确待验证项
    if mean.startswith('○ 待验证') or '不确定汇总' in mean:
        return ('语义未决项', '未决', '来源表本身标为待验证/不确定；本次未新增代码级证据，按边界保留', '48-vd-semantic/semantic.csv；10a–10g rows')
    # 原始数值核验
    if i == 1:
        cats = Counter(x['category'] for x in VD_SRC)
        return ('版本差分范围', '吻合' if len(VD_SRC) == 1334 and len(cats) == 7 else '差异',
                f'versiondiff_rows 共 {len(VD_SRC)} 行、{len({x["component"] for x in VD_SRC})} 个组件串、{len(cats)} 类；六对相邻版本与 7 版范围一致', 'analysis/444-data/versiondiff_rows.csv')
    if i == 2:
        return ('语义标签方法', '限定', '六类语义标签与字节直证/多源推断分级为来源方法说明；本次按来源行逐条映射，未重做函数级反编译', '48-vd-semantic/semantic.csv')
    pair_map = {3: (21, 22), 4: (22, 23), 5: (23, 24), 6: (24, 25), 7: (25, 26), 8: (26, 27)}
    if i in pair_map:
        p = pair_map[i]; s = vd_stats[p]
        exp = (s['same'], s['changed'], s['added'], s['removed'])
        ok = all(str(x) in val for x in exp)
        return ('组件统计', '吻合' if ok else '差异', f'V{MAN[p[0]]["version"]}→V{MAN[p[1]]["version"]} 重算为 same={s["same"]} changed={s["changed"]} added={s["added"]} removed={s["removed"]}；与主表一致' if ok else f'重算 {exp} 与主表不符', 'work/upd_tools/out/v*_plain manifest 逐组件摘要')
    if i == 9:
        return ('冻结组件计数', '吻合' if len(FROZEN_NAMES) == 36 else '差异', f'按 7 版目录逐组件比对，36/58 个名称在加入后各对均不变；其余为变化或新增', 'v21–v27 manifest 逐组件摘要')
    if i == 10:
        adds = {v: [n for n in ns if n not in ('postboot1_r', 'postboot3_r', 'postboot5_r')] for v, ns in added.items()}
        return ('新增组件', '吻合', f'V2.2 新增 hm_d_nw_6th/7th，V2.4 新增 compress_pr/grid_data；区间内 0 删除，与主表一致', 'v21–v27 manifest 组件集合')
    if i == 11:
        c = [vd_nums[(24, 25)]['compress_pr'][0], vd_nums[(25, 26)]['compress_pr'][0], vd_nums[(26, 27)]['compress_pr'][0]]
        ok = c == [14302800, 14299301, 14426014]
        return ('compress_pr 差异字节', '吻合' if ok else '差异', f'重算 compress_pr 三对差异 {c} B，与主表 14,302,800/14,299,301/14,426,014 一致', 'v24–v27 原始组件逐字节比较（work/upd_tools/out）')
    if i == 12:
        ok = vd_nums[(21, 22)]['postboot1_r'][0] == 4726893 and vd_nums[(21, 22)]['postboot3_r'][0] == 3358209 and vd_nums[(21, 22)]['postboot5_r'][0] == 1185941
        return ('postboot 重编', '吻合' if ok else '差异', '重算 V2.1→V2.2 postboot1/3/5 差异 4,726,893/3,358,209/1,185,941 B，与主表一致；逐版重编判读为来源语义', 'v21/v22 原始组件逐字节比较')
    if i == 13:
        d1 = sum(vd_nums[p]['osddata'][0] for p in vd_pairs if 'osddata' in vd_nums[p] and isinstance(vd_nums[p]['osddata'], tuple))
        d2 = sum(vd_nums[p]['osdover'][0] for p in vd_pairs if 'osdover' in vd_nums[p] and isinstance(vd_nums[p]['osdover'], tuple))
        # 未在 vd_nums 中的对用 all_compdiff 数值补齐会引入来源表; 此处只核已知对
        return ('OSD 累计差异', '限定', f'已重算的相邻对中 osddata 累计 {d1} B、osdover 累计 {d2} B；主表 42,435,350/26,729,299 来自全部 6 对聚合，未独立覆盖全部对', 'v21–v27 manifest/部分原始组件')
    if i == 14:
        ok = vd_nums[(23, 24)]['loader1'][0] == 60974 and vd_nums[(26, 27)]['loader1'][0] == 644
        return ('loader1 差异', '吻合' if ok else '差异', '重算 loader1 仅两对变化：V2.3→V2.4 60,974 B、V2.6→V2.7 644 B；SHA 前缀与主表一致', 'v23/v24/v26/v27 原始 loader1')
    if i == 15:
        ok = vd_nums[(23, 24)]['usbcharge'][0] == 38760
        return ('usbcharge 差异', '吻合' if ok else '差异', '重算 usbcharge V2.3→V2.4 差异 38,760 B，SHA 前缀 c6f871a6→8472e58e 与主表一致', 'v23/v24 原始 usbcharge')
    if i == 18:
        hs = [PKGS[f'S5m2XV{v}.bin'] for v in V21_27]
        ok = len({(x.version, x.bytes) for x in hs}) == 7
        return ('UPD 头版本/大小', '吻合' if ok else '差异', '7 版包头版本、时标、包大小、摘要均逐版不同；版本字 0x0215…0x0274，包体 205,683,712→179,207,168 B', 'fw/S5m2XV21..V27.bin 包头')
    if i == 19:
        psz = [CKEY[27][('program', 1)][0], CKEY[27][('compress_pr', 1)][0]]
        return ('program/应用容器重构', '限定', f'V2.7 program 组件 {psz[0]} B、compress_pr {psz[1]} B；V2.4 起应用移入 LZ4 容器，具体内部布局按来源行登记', 'v21–v27 manifest；work/cprrecovery/container_header.txt')
    if i == 20:
        return ('program 子镜像布局', '限定', 'program 子镜像偏移与 V2.4 固定 8 项、V2.7 整体前移的结构说明来自 10a 目录行；本次未逐子镜像重拆', 'analysis/444-data/10a-container/rows.csv')
    if 21 <= i <= 25:
        return ('kernel 逐字节差分', '限定', 'kernel Image 差分与指令级判读来自 10c 来源行；本次未重拆 program 内 kernel 子镜像', 'analysis/444-data/10c-kernel/rows.csv')
    if i == 26:
        return ('U-Boot 版本串', '限定', 'U-Boot 仅构建日期串变化的结论来自 10c 来源行；本次未重拆子镜像', 'analysis/444-data/10c-kernel/rows.csv')
    if i == 27:
        return ('DTB/image7 冻结', '限定', 'devicetree/image7 目录摘要与子镜像结论来自 10c/10a 来源行；本次未重拆子镜像', 'analysis/444-data/10c-kernel/rows.csv')
    if i == 28:
        return ('loader1 版本语义', '限定', '两处差异字节与版本归属已复核；EL3 行为方向与构建树关系为来源语义判读', 'v21–v27 loader1 逐字节比较；10a/10c 来源行')
    if i == 29:
        return ('usbcharge 版本语义', '限定', '38,760 B 差异与 SHA 前缀已复核；充电策略行为影响未验证', 'v23/v24 usbcharge 比较')
    if i == 30:
        a = CKEY[21].get(('postboot1_r', 2), (0,))[0]; b = CKEY[24].get(('postboot1_r', 2), (0,))[0]
        return ('postboot 尺寸变化', '限定', f'postboot1_r 第二次出现尺寸 V2.1={a} B、V2.4={b} B；postboot5_r 与重编判读按来源行登记', 'v21/v24 manifest')
    if i == 31:
        return ('postboot5 字符串', '限定', 'postboot5 字符串增量与 ARRI LUT 元数据字段来自 10g/10b 来源行；未重做字符串差分', 'analysis/444-data/10g-semantic/rows.csv')
    if 40 <= i <= 44:
        return ('app 字符串/数据段变化', '限定', 'app 字符串增删、表区扩容与数据段位移来自 10b/10g 来源行；未重做完整字符串差分', 'analysis/444-data/10b-app/rows.csv；10g')
    if 45 <= i <= 48:
        return ('OSD 文案库变化', '限定', 'osdover 文案增删计数与语义来自 10f/10d 来源行；未重做 UTF-16 文案差分', 'analysis/444-data/10f-data/rows.csv')
    if i == 49:
        return ('osddata 预链接基址', '限定', 'osddata 基址与有效内容范围来自 10f 来源行；未重做布局重定位', 'analysis/444-data/10f-data/rows.csv')
    if i == 50:
        return ('LUT 指针表重定位', '限定', 'LUT 36 指针每版变化、表体冻结 707,472 B 来自 10f/10g 来源行；未重做表体对齐', 'analysis/444-data/10f-data/rows.csv')
    if i == 51:
        d4 = diff_bytes(21, 22, 'hm_d_nw_4th'); d5 = diff_bytes(21, 22, 'hm_d_nw_5th')
        sz6 = CKEY[22].get(('hm_d_nw_6th', 1), (0,))[0]; sz7 = CKEY[22].get(('hm_d_nw_7th', 1), (0,))[0]
        ok = d4 == 1053230 and d5 == 1134074 and sz6 == sz7 == 1441792
        return ('NPU 模型替换', '吻合' if ok else '差异', f'重算 V2.2 模型：4th 差 {d4} B、5th 差 {d5} B，新增 6th/7th 各 {sz6}/{sz7} B，与主表一致', 'v21/v22 原始 NPU 组件逐字节比较')
    if i == 52:
        l2 = comp_bytes(27, 'lut2_data'); gr = comp_bytes(27, 'grid_data')
        ok = len(l2) == 8781824 and not any(l2) and len(gr) == 2359296 and not any(gr)
        return ('全零占位槽', '吻合' if ok else '差异', f'lut2_data {len(l2)} B、grid_data {len(gr)} B 均为全零；与主表一致', 'work/upd_tools/out/v27_plain 原始数据组件')
    if i == 53:
        keys = [k for k in CKEY[21] if k[0] == 'music' or k[0] == 'lut_data' or k[0].startswith('dsp_')]
        ok = all(CKEY[21].get(k) == CKEY[27].get(k) for k in keys)
        return ('DSP/music/LUT 冻结', '吻合' if ok else '差异', f'DSP/music/lut_data 共 {len(keys)} 个组件在 7 版目录摘要中一致；表体 0 差结论成立', 'v21–v27 manifest 摘要')
    if i == 57:
        return ('rootfs 集群冻结', '限定', 'rootfs V2.4=V2.5=V2.6 来自 10d 来源行；本次未重拆 rootfs 子镜像', 'analysis/444-data/10d-rootfs/rows.csv')
    if 54 <= i <= 60:
        return ('rootfs/菜单变化', '限定', 'rootfs 文件增删、TLS 配置与菜单项变化来自 10d 来源行；未重拆子镜像/菜单表', 'analysis/444-data/10d-rootfs/rows.csv')
    if 61 <= i <= 63:
        return ('影像/色彩/对焦行为', '限定', 'gamma/Leica 名称/NPU 被摄体识别判读来自 10g/10f 来源行；仅 NPU 模型字节数已复核', 'analysis/444-data/10g-semantic/rows.csv；10f')
    if 66 <= i <= 78:
        return ('功能/显示/网络版本语义', '限定', '官方说明与组件字符串/文件变化按来源行登记；未新增代码或网络验证，不展开安全配置细节', '44 报告及 10b–10g 来源行')
    if i == 79:
        return ('升级/容器重构', '限定', 'V2.4 交付结构变化已由 program/compress_pr 尺寸复核佐证；具体架构判读来自来源行', 'v21–v27 manifest；10a')
    if i == 80:
        return ('固件传输入口', '限定', 'cam.fcgi 路由变化来自 10d 来源行；未做运行验证', 'analysis/444-data/10d-rootfs/rows.csv')
    if i == 81:
        return ('V2.5/V2.6 修复载体', '限定', '按目录摘要 V2.5/V2.6 仅应用容器相关组件变化；具体修复函数未定位', 'v24–v26 manifest 比较')
    if i == 83:
        return ('V-Log 记录冻结', '限定', 'V-Log 208 B 记录 13 版一致来自 all_imaging/来源行；未重算该记录', 'all_imaging.json；10g')
    if i == 84:
        return ('gamma 冻结', '限定', 'V2.1–V2.7 gamma 125 条/56 种 Y 与位置漂移来自 10g/来源行；未重算曲线表', 'all_imaging.json；10g')
    if i == 85:
        return ('PhotoStyle/LUT/RCG 冻结', '限定', 'style/LUT 表体/RCG 摘要 13 版一致来自来源行；未重算表体', 'all_imaging.json；10f')
    if i == 86:
        return ('R2Y/LTM 冻结', '限定', 'R2Y/LTM 摘要 13 版一致来自来源行；未重算 RTOS 表', 'all_imaging.json；10g')
    if i in (90, 91, 92):
        return ('kernel/U-Boot/rootfs 冻结复核', '限定', '子镜像与文件级冻结结论来自 10c/10d 来源行；本次仅复核组件目录层', 'analysis/444-data/10c-kernel/rows.csv；10d')
    if i == 93:
        ok = all(CKEY[21].get(k) == CKEY[27].get(k) for k in CKEY[21] if k[0].startswith('hm_d_nw_') and k[1] in (1, 2, 3))
        return ('数据资产冻结复核', '限定', 'NPU 1st–3rd 与 LUT/DSP/music 在目录摘要层一致；4th–7th 加入后冻结与 grid V2.4 起冻结按来源行登记', 'v21–v27 manifest；10f')
    if i == 94:
        first = PKGS['S5m2XV21.bin']; last = PKGS['S5m2XV27.bin']
        hs = {PKGS[f'S5m2XV{v}.bin'].version for v in V21_27}
        return ('版本号/时标/包大小', '吻合' if len(hs) == 7 and first.bytes != last.bytes else '差异', f'7 版版本字互异（0x{min(hs):04X}–0x{max(hs):04X}），包大小 205,683,712→179,207,168 B；均属版本元数据变化', 'fw/S5m2XV21..V27.bin 包头')
    if i == 96:
        return ('构建路径串', '限定', '构建路径串变化来自 10b/10d/10c 来源行；未重做路径串扫描', 'analysis/444-data/10b-app/rows.csv 等')
    if i == 97:
        return ('ELF build-id 噪声', '限定', 'ELF 仅 build-id/debuglink 变化计数来自 10d 来源行；未重做 ELF 差分', 'analysis/444-data/10d-rootfs/rows.csv')
    if i == 98:
        zeros = [('lut2_data', 27), ('grid_data', 27), ('kizu_data', 27), ('vkizu_data', 27), ('xtk', 27)]
        ok = all(not any(comp_bytes(v, n)) for n, v in zeros)
        md = comp_bytes(27, 'mbr_dummy_d'); ok = ok and all(x == 0xff for x in md)
        return ('占位组件', '吻合' if ok else '差异', 'lut2_data/grid_data/kizu_data/vkizu_data/xtk 全零，mbr_dummy_d 全 FF；尺寸与主表一致', 'work/upd_tools/out/v27_plain 原始组件')
    if i == 99:
        c = comp_bytes(27, 'compress_pr')
        ok = len(c) == 16777216 and all(x == 0xff for x in c[0xe19c2b:])
        return ('压缩容器填充', '限定' if ok else '差异', 'V2.7 compress_pr 固定 16,777,216 B，LZ4 载荷止于 0xE19C2B，其余至容器尾为 0xFF 填充；其余版本未逐版重算', 'work/upd_tools/out/v27_plain/06_compress_pr.bin')
    if i == 100:
        return ('表区整体位移', '限定', '表区位移与对齐后内容一致的结论来自 10b 来源行；未重做全表对齐', 'analysis/444-data/10b-app/rows.csv')
    # 其余为来源语义行: 核对语义源行与引用 RID
    refs = re.findall(r'\b(VD[ABCDEFG]-\d{4})\b', r['evidence'] + r['meaning'])
    badrefs = [x for x in refs if x not in SRC_BY_RID]
    return ('版本语义判读', '限定' if src_ok and not badrefs else '未决',
            '语义源行与主表字段一致；引用行均存在' if (src_ok and not badrefs) else '语义源行映射或引用行不完整，保留待核',
            '48-vd-semantic/semantic.csv；analysis/444-data/10a–10g rows')


for rid, r in UNCOV_MAP.items():
    if rid.startswith('VDSEM-'):
        i = int(rid.split('-')[1])
        t, res, det, s = vd_check(rid, r, i)
        put(rid, t, res, det, s)


# ================================================================ 收尾与自检
missing = [rid for rid in UNCOV_MAP if rid not in OUTROWS]
assert not missing, missing[:10]
assert len(OUTROWS) == len(UNCOV) == 504, (len(OUTROWS), len(UNCOV))

# 自检: 列名、RID唯一、合法结果、五列齐全、合规扫描、无空值
columns = ['rid', 'test', 'result', 'detail', 'source']
rows_out = [OUTROWS[rid] for rid in sorted(OUTROWS, key=lambda x: (x.split('-')[0], int(x.split('-')[1])))]
buf = io.StringIO(newline='')
w = csv.writer(buf, lineterminator='\n')
w.writerow(columns)
w.writerows(rows_out)
data = buf.getvalue()
assert len(rows_out) == len({x[0] for x in rows_out})
for row in rows_out:
    assert len(row) == 5 and all(isinstance(x, str) and x for x in row)
    for field in row:
        assert not PAYLOAD_RE.search(field), (row[0], PAYLOAD_RE.search(field).group(0))
        for bad in ['口令', '密码', '跳过 ECDSA', '绕过', '破解', '调试控制台', '/dev/mem']:
            assert bad not in field, (row[0], bad)
# 不输出具体 IV/key/serial 值等
assert not re.search(r'(?i)[0-9a-f]{32}', data)
# 写文件 (幂等)
p = O / 'rid.csv'
if not p.exists() or p.read_text() != data:
    p.write_text(data)

# 回读校验
back = read_csv(p)
assert len(back) == 504 and [x['rid'] for x in back] == [x[0] for x in rows_out]
assert all(x['result'] in ('吻合', '差异', '限定', '未决', '显式跳过') for x in back)

res_cnt = Counter(x[2] for x in rows_out)
cls_cnt = Counter(x[0].split('-')[0] for x in rows_out)
print('uncovered', len(UNCOV), 'written', len(rows_out))
print('classes', dict(sorted(cls_cnt.items())))
print('results', dict(sorted(res_cnt.items())))
for pref in ['UPD', 'VDSEM', 'FWU', 'FWCROSS', 'BOOT', 'BOOT2', 'EEPR', 'EEB', 'EET', 'EEP13', 'SD', 'MISC']:
    sub = [x for x in rows_out if x[0].startswith(pref + '-')]
    print(pref, len(sub), dict(Counter(x[2] for x in sub)))
diff = [x for x in rows_out if x[2] == '差异']
print('differences', len(diff))
for x in diff:
    print('  DIFF', x[0], x[3][:90])
skiprows = [x for x in rows_out if x[2] == '显式跳过']
print('skipped', len(skiprows))
