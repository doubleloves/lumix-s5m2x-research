#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""30_版本缺口：复核 versiondiff_rows.csv 中未被任何既有 version.csv 覆盖的 130 条 VDG/VDC/VDD。

只读访问本地原始件（fw/、work/upd_tools/out/、work/alldiff/、analysis/443-...07_版本差分），
只在 analysis/443-S5M2X_V27_交付包/37_参数复核20261215/30_版本缺口/ 写 version.csv、缺口清单.csv。
不联网、不接触设备、不改原件；安全敏感项只做静态存在性与元数据核对，不展开利用/密钥内容。
运行： .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/30_版本缺口/verify.py
"""
from pathlib import Path
import csv, json, os, re, struct, zlib, subprocess, hashlib, statistics, sys, difflib

OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[3]
sys.path.insert(0, str(ROOT / 'work/upd_tools'))
import lz4_pr  # noqa: E402

SRC = ROOT / 'analysis/443-S5M2X_V27_交付包/07_版本差分/versiondiff_rows.csv'
VERS = list(range(21, 28))
V = VERS
PROG = {v: ROOT / f'work/upd_tools/out/v{v}_plain/05_program.bin' for v in V}
ROOTFS = ROOT / 'work/alldiff/rootfs'
AI = json.loads((ROOT / 'work/alldiff/all_imaging.json').read_text())['versions']
RDIFF = json.loads((ROOT / 'work/alldiff/rootfs_file_diff.json').read_text())


def sha(b):
    return hashlib.sha256(b).hexdigest()


def h16(b):
    return sha(b)[:16]


def rd(p):
    return (ROOT / p).read_bytes()


def num4(b, o):
    return struct.unpack_from('<I', b, o)[0]


def eep_path(v):
    return f'work/upd_tools/out/v{v}_plain/{"17" if v < 24 else "18"}_eep_fix.bin'


# ---------- 读取 130 条缺口 ----------
with SRC.open(encoding='utf-8-sig', newline='') as f:
    ALL = list(csv.DictReader(f))
assert len(ALL) == 1334
covered = set()
for p in sorted((OUT.parent).glob('*/version.csv')):
    if p.parent == OUT:
        continue
    with p.open(encoding='utf-8-sig', newline='') as f:
        for r in csv.DictReader(f):
            covered.add(r['rid'].strip())
GAP = [r for r in ALL if r['rid'] not in covered]
assert len(GAP) == 130, len(GAP)
GAP_BY = {r['rid']: r for r in GAP}
assert {r['rid'][:3] for r in GAP} == {'VDG', 'VDC', 'VDD'}
counts = {k: sum(1 for r in GAP if r['rid'].startswith(k)) for k in ('VDG', 'VDC', 'VDD')}
assert counts == {'VDG': 72, 'VDC': 31, 'VDD': 27}, counts

# 缺口清单（只读来源表字段，供追溯）
with (OUT / '缺口清单.csv').open('w', encoding='utf-8', newline='') as f:
    w = csv.writer(f, lineterminator='\n')
    w.writerow(['rid', 'workflow', 'stage', 'component', 'file_offset', 'length', 'value', 'meaning', 'evidence'])
    for r in GAP:
        w.writerow([r[k] for k in ('rid', 'workflow', 'stage', 'component', 'file_offset', 'length', 'value', 'meaning', 'evidence')])

# ---------- 启动/内核/DTB 原始件 ----------
def subparts(v):
    p = PROG[v].read_bytes()
    out = {}
    for i in range(0, 8):
        load, entry, st, ct, ast, act = struct.unpack_from('<QQIIII', p, i * 32)
        out[i] = (load, entry, st * 512, ct * 512, p[st * 512:st * 512 + ct * 512])
    return out


SP = {v: subparts(v) for v in V}
P_BYTES = {v: PROG[v].read_bytes() for v in V}
UB = {v: SP[v][2][4] for v in V}
DTB = {v: SP[v][4][4] for v in V}
IMG7 = {v: SP[v][7][4] for v in V}
KW = {}
for v in V:
    z = zlib.decompressobj(31)
    KW[v] = z.decompress(SP[v][3][4]) + z.flush()
assert all(len(KW[v]) == 13834248 for v in V)
assert len(set(sha(DTB[v]) for v in V)) == 1 and len(set(sha(IMG7[v]) for v in V)) == 1


def uboot_diff(a, b):
    ix = [i for i, (x, y) in enumerate(zip(UB[a], UB[b])) if x != y]
    return len(ix), (ix[0], ix[-1]) if ix else None


def kernel_diff(a, b):
    ix = [i for i, (x, y) in enumerate(zip(KW[a], KW[b])) if x != y]
    code = [i for i in ix if i < 0x6E0000]
    return len(ix), len(code), len(ix) - len(code)


KD = {(a, b): kernel_diff(a, b) for a, b in zip(V, V[1:])}
UD = {(a, b): uboot_diff(a, b) for a, b in zip(V, V[1:])}

# U-Boot default_environment
ENV = UB[27][0x35058:0x35058 + 2018]
assert all(UB[v][0x35058:0x35058 + 2018] == ENV for v in V)
env_entries = ENV.rstrip(b'\0').split(b'\0')
ENV_KV = [e for e in env_entries if e]
assert len(ENV_KV) == 32 and len(env_entries) == 33 and env_entries[1] == b''


def env_entry(name):
    i = ENV.find(name + b'=')
    assert i >= 0
    e = ENV[i:ENV.index(0, i)]
    return 0x35058 + i, len(e), e


# DTB 属性（大端 FDT）
def dtparse(b):
    h = struct.unpack_from('>10I', b)
    assert h[0] == 0xD00DFEED
    q = h[2]
    stack = []
    nodes = set()
    props = {}
    while q < h[3]:
        t = struct.unpack_from('>I', b, q)[0]
        q += 4
        if t == 1:
            j = b.index(0, q)
            stack.append(b[q:j].decode())
            q = (j + 4) & ~3
            nodes.add('/'.join(stack) or '/')
        elif t == 2:
            stack.pop()
        elif t == 3:
            n, s = struct.unpack_from('>II', b, q)
            q += 8
            s += h[3]
            name = b[s:b.index(0, s)].decode()
            props[('/'.join(stack) or '/') + ':' + name] = (q, b[q:q + n])
            q = (q + n + 3) & ~3
        elif t == 9:
            break
        else:
            assert t == 4
    return h, nodes, props


FDT_H, FDT_NODES, FDT_PROPS = dtparse(DTB[27])
assert all(DTB[v] == DTB[27] for v in V)
TOP = sorted(n for n in FDT_NODES if n != '/' and n.count('/') == 1)
assert len(TOP) == 12

# ---------- 应用明文（V21..23 在 program#0；V24..27 在 compress_pr） ----------
APP_LEN = {21: 62202700, 22: 62399820, 23: 62313804, 24: 36097920, 25: 36114560, 26: 36053504, 27: 36160000}


def app_of(v):
    if v < 24:
        rtos = P_BYTES[v][SP[v][0][2]:SP[v][0][2] + SP[v][0][3]]
        return rtos[0x170B4:0x170B4 + APP_LEN[v]]
    comp = (ROOT / f'work/upd_tools/out/v{v}_plain/06_compress_pr.bin').read_bytes()
    return lz4_pr.decompress(comp)[:APP_LEN[v]]


AP = {v: app_of(v) for v in V}
AP20 = (P_BYTES[20] if False else None)


def app20():
    p = rd('work/upd_tools/out/v20_plain/05_program.bin')
    load, entry, st, ct, ast, act = struct.unpack_from('<QQIIII', p, 0)
    rtos = p[st * 512:st * 512 + ct * 512]
    return rtos[0x170B4:0x170B4 + 61236044]


AP20 = app20()
assert h16(AP[21]) == '20610753fe6e586b' and len(AP[21]) == 62202700
assert h16(AP[27]) == '75a4946f2b762f0b' and len(AP[27]) == 36160000

# ---------- 容器 / 组件清单 ----------
M = {v: json.loads((ROOT / f'work/upd_tools/out/v{v}_plain/manifest.json').read_text()) for v in V}
M20 = json.loads((ROOT / 'work/upd_tools/out/v20_plain/manifest.json').read_text())
M[20] = M20


def comp(v, name, occ=1):
    for r in M[v]['records']:
        if r['name'] == name and r.get('occurrence', 1) == occ:
            return r
    return None


def compmap(v):
    return {(r['name'], r.get('occurrence', 1)): r for r in M[v]['records']}


PKG = {v: (ROOT / f'fw/S5m2XV{v}.bin').stat().st_size for v in V}
PKG20 = (ROOT / 'fw/S5m2XV20.bin').stat().st_size
assert PKG20 == 196901376 and M20['count'] == 53

# ---------- gamma 全表（126×208） ----------
GSEED = AP[27][0x1D0D1A0:0x1D13800]
GSEED2 = AP[27][0x1D0D1A0 + 208:0x1D0D1A0 + 208 * 10]


def gamma_full(a):
    go = a.find(GSEED)
    if go < 0:
        go = a.find(GSEED2) - 208
    assert go >= 0
    recs = []
    for k in range(126):
        c = a[go + 208 * k:go + 208 * k + 208]
        xy = struct.unpack_from('<98H', c, 12)
        X, Y = xy[:49], xy[49:]
        recs.append((X, Y, c))
    return go, recs


def gamma_old(recs):
    out = []
    for X, Y, c in recs:
        if X[0] == 0 and X[48] == 16383 and all(Y[i] <= Y[i + 1] for i in range(48)):
            out.append((X, Y))
    dig = sha(b''.join(struct.pack('<49H', *x) + struct.pack('<49H', *y)
                       for x, y in sorted(out, key=lambda z: (z[1], z[0]))))
    return len(out), len({y for _, y in out}), dig


G = {}
for v in V:
    go, recs = gamma_full(AP[v])
    full_dig = sha(AP[v][go:go + 126 * 208])
    oc, oy, od = gamma_old(recs)
    G[v] = dict(go=go, recs=recs, full_dig=full_dig, full_y=len({y for _, y, _ in recs}),
                old_cnt=oc, old_y=oy, old_dig=od)
GO20 = AP20.find(GSEED2) - 208
assert GO20 == 0x1D1CA9C
REC20 = []
for k in range(118):
    c = AP20[GO20 + 208 * k:GO20 + 208 * k + 208]
    xy = struct.unpack_from('<98H', c, 12)
    REC20.append((xy[:49], xy[49:], c))
G20_FULL_DIG = sha(AP20[GO20:GO20 + 118 * 208])
G20_FULL_Y = len({y for _, y, _ in REC20})
G20_OLD = gamma_old(REC20)
assert (G20_FULL_Y, G20_OLD[0], G20_OLD[1]) == (53, 117, 52)
NEW_RECS = [k for k in range(126) if G[21]['recs'][k][2] not in {c for _, _, c in REC20}]
assert NEW_RECS == list(range(40, 48))

# 影像资产（V20/V21 原始重算；LTM 用 all_imaging 摘要交叉）
def asset_hash(a, off, n):
    return sha(a[off:off + n])


A20_OFF = dict(vlog=30547116, style=30550652, lut=32052476, rcg=31650412)
A21_OFF = dict(vlog=0x1D2E81C, style=AI['v21']['style_off'], lut=AI['v21']['lut_block_off'], rcg=AI['v21']['rcg_off'])
VLOGH = {v: sha(AP[v][AI[f'v{v}']['vlog_off']:AI[f'v{v}']['vlog_off'] + 208]) for v in V}

# ---------- 代码/数据锚点（V27 窗口在其余各版回找） ----------
ANCH = [('AF_PULSE', 0x382C98, 32), ('AF_STABLE', 0x382D68, 32), ('AF_PDZONE', 0x38811C, 32),
        ('CNR_READER', 0x801C10, 32), ('CNR_K', 0x8020AC, 32), ('AUDIO_HP', 0x748DD4, 32)]
DATA = [('T0_ESM', 0x209E8B8, 48), ('SDM18', 0x20C3960, 64), ('MAP10', 0x20BADD2, 24),
        ('TG10', 0x20BDB4C, 24), ('VDOUT10', 0x20BB438, 48), ('STYLE7_CC2', 0x1D158FC, 24),
        ('VLOG_LUT', 0x1F30520, 48), ('VLOG_GAMMA', 0x1D12A30, 48), ('GAMMA0', 0x1D0D1A0, 48),
        ('RCG', 0x1E2F8A0, 24), ('LUT_PTR', 0x827BD0, 32)]
V27 = AP[27]


def best_prefix(a, win):
    for n in range(len(win), 3, -1):
        i = a.find(win[:n])
        if i >= 0:
            return i, n
    return -1, 0


ANCH_RES = {}
for name, off, wlen in ANCH:
    win = V27[off:off + wlen]
    ANCH_RES[name] = {v: best_prefix(AP[v], win) for v in V}
# 补充：旧 probe_anchor2 的 24B/回退定义，供 AF_PULSE 位移对齐
ANCH_RES['AF_PULSE24'] = {v: best_prefix(AP[v], V27[0x382C98:0x382C98 + 24]) for v in V}
DATA_POS = {}
for name, off, wlen in DATA:
    win = V27[off:off + wlen]
    DATA_POS[name] = {v: AP[v].find(win) for v in V}
DRIFT = {}
for v in range(21, 27):
    ds = [DATA_POS[name][v] - off for name, off, _ in DATA if name != 'LUT_PTR' and DATA_POS[name][v] >= 0]
    DRIFT[v] = (statistics.median(ds), min(ds), max(ds), len(ds))
assert len(DRIFT[21]) and DRIFT[21][0] == 114156 and DRIFT[26][0] == -106272
LUT_WIN_FOUND = {v: AP[v].find(V27[0x827BD0:0x827BD0 + 32]) for v in range(21, 27)}
LUT_PTRS27 = struct.unpack_from('<36Q', V27, 0x827BD0)

# ---------- eep ----------
E = {v: rd(eep_path(v)) for v in V}
assert all(len(E[v]) == 131072 for v in V)
HEAD_DIFF = {b: sum(1 for a, c in zip(E[b - 1][:0xC000], E[b][:0xC000]) if a != c) for b in range(22, 28)}
HEAD_DIFF_ALL = {}
for b in range(22, 28):
    ix = [i for i, (a, c) in enumerate(zip(E[b - 1][:0xC000], E[b][:0xC000])) if a != c]
    HEAD_DIFF_ALL[b] = (len(ix), (ix[0], ix[-1]) if ix else None)
CNR_TEST = {
    'V21_da00_eq_V22_d800': E[21][0xDA00:0xDA00 + 4096] == E[22][0xD800:0xD800 + 4096],
    'V22_27_d800_same': len({E[v][0xD800:0xD800 + 4096] for v in range(22, 28)}) == 1,
    'V22_27_ca00_same': len({E[v][0xCA00:0xCA00 + 4096] for v in range(22, 28)}) == 1,
    'aligned_c200_12c40_diff': sum(1 for a, c in zip(E[21][0xC400:0x12C40], E[22][0xC200:0x12C40]) if a != c),
}
assert all([CNR_TEST['V21_da00_eq_V22_d800'], CNR_TEST['V22_27_d800_same'], CNR_TEST['V22_27_ca00_same']])
assert CNR_TEST['aligned_c200_12c40_diff'] == 0
POLICY = {v: E[v][0x1801A:0x1801C].hex() for v in V}
AF_TH = {v: struct.unpack_from('<H', E[v], 0x5C26)[0] for v in V}
ROI = {v: E[v][0x56A0:0x56A4].hex() for v in V}
MARGIN = {v: struct.unpack_from('<H', E[v], 0x5C20)[0] for v in V}

# ---------- 根文件系统：unsquashfs 计数 / 权限 / 文件哈希 ----------
def uq(v, n):
    out = subprocess.run(['unsquashfs', '-ll', str(ROOTFS / f'v{v}_r{n}.sqfs')],
                         capture_output=True, text=True, check=True).stdout
    ents = [ln for ln in out.splitlines() if ln[:1] in '-lcbp']
    suid = sum(1 for ln in ents if any(c in ln.split()[0][1:10] for c in 'sS'))
    return len(ents), suid


UQ = {(v, n): uq(v, n) for v in V for n in (0, 1)}
assert UQ[(21, 0)][0] == 896 and UQ[(27, 0)][0] == 899
assert UQ[(21, 1)][0] == 473 and UQ[(27, 1)][0] == 474
assert all(x[1] == 0 for x in UQ.values())


def rf(v, n, rel):
    p = ROOTFS / f'v{v}_r{n}_x' / rel
    return p.read_bytes() if p.exists() else None


def bin_diff(a, b):
    ix = [i for i, (x, y) in enumerate(zip(a, b)) if x != y]
    return len(ix), (ix[0], ix[-1]) if ix else None


def text_diff(a, b):
    al = a.decode('latin-1').splitlines()
    bl = b.decode('latin-1').splitlines()
    add = rem = 0
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, al, bl, autojunk=False).get_opcodes():
        if tag in ('replace', 'insert'):
            add += j2 - j1
        if tag in ('replace', 'delete'):
            rem += i2 - i1
    return add, rem


def routes(v):
    s = rf(v, 0, 'etc/lighttpd_json_ssl.conf').decode('latin-1')
    return re.findall(r'"(/[^"]*)"\s*=>', s)


ROUTES = {v: routes(v) for v in V}
R_ADD = {b: sorted(set(ROUTES[b]) - set(ROUTES[b - 1])) for b in range(22, 28)}
assert (len(ROUTES[21]), len(ROUTES[22]), len(ROUTES[24]), len(ROUTES[27])) == (32, 42, 55, 57)

# VDD 关键文件
VDD_F = {}
for name, n, rel, vs in [
    ('make_cert_root', 0, 'etc/init.d/make_cert_root', range(21, 28)),
    ('lighttpd_ssl', 0, 'etc/lighttpd_ssl.conf', range(21, 28)),
    ('make_cert_server', 0, 'etc/init.d/make_cert_server', range(21, 28)),
    ('lighttpd', 0, 'etc/lighttpd.conf', range(21, 28)),
    ('lighttpd_json', 0, 'etc/lighttpd_json_ssl.conf', range(21, 28)),
    ('echainiv', 0, 'lib/modules/4.19.124/kernel/crypto/echainiv.ko', range(21, 28)),
    ('p7s', 1, 'lib/firmware/wlan_org/regulatory.db.p7s', range(21, 28)),
    ('psm', 1, 'usr/pvc/bin/psm', range(21, 28)),
    ('shadow', 0, 'etc/shadow', (26, 27)),
    ('pam_unix', 0, 'lib/security/pam_unix.so', (26, 27)),
    ('busybox', 1, 'bin/busybox.nosuid', (26, 27)),
    ('camfcgi', 0, 'etc/www/cam.fcgi', (26, 27)),
    ('sdd', 0, 'lib/modules/4.19.124/extra/sdd.ko', range(21, 28)),
    ('iccdrv', 0, 'lib/modules/4.19.124/extra/iefwcpuiccdrv.ko', range(21, 28)),
    ('icsmdrv', 0, 'lib/modules/4.19.124/extra/iefwcpuicsmdrv.ko', range(21, 28)),
    ('usbd', 1, 'usr/pvc/bin/usbd', range(21, 28)),
]:
    for v in vs:
        VDD_F[(name, v)] = rf(v, n, rel)

# 根文件系统树（仅 V26/V27 及 V21 用于计数核验；外壳大小写碰撞文件另行单列）
def tree_files(v, n):
    base = ROOTFS / f'v{v}_r{n}_x'
    out = {}
    for dp, dn, fn in os.walk(base):
        for f in fn:
            p = Path(dp) / f
            if p.is_file():
                out[str(p.relative_to(base))] = sha(p.read_bytes())
    return out


TREE = {(v, n): tree_files(v, n) for v in (21, 22, 24, 25, 26, 27) for n in (0, 1)}
# 9 个仅大小写不同的 xtables 文件在 macOS 展开树中互相覆盖；用 unsquashfs -cat 补回
CASE_FILES = ['usr/lib/xtables/' + x for x in ('libip6t_HL.so', 'libipt_TTL.so', 'libxt_CONNMARK.so',
                                               'libxt_DSCP.so', 'libxt_MARK.so', 'libxt_RATEEST.so',
                                               'libxt_SET.so', 'libxt_TCPMSS.so', 'libxt_TOS.so')]


def uq_cat(v, n, rel):
    p = subprocess.run(['unsquashfs', '-cat', str(ROOTFS / f'v{v}_r{n}.sqfs'), rel],
                       capture_output=True, check=True)
    return sha(p.stdout)


CASE_H = {(v, f): uq_cat(v, 1, f) for v in (21, 26, 27) for f in CASE_FILES}
CASE_21_26_SAME = all(CASE_H[(21, f)] == CASE_H[(26, f)] for f in CASE_FILES)
CASE_26_27_CHANGED = sum(1 for f in CASE_FILES if CASE_H[(26, f)] != CASE_H[(27, f)])
assert CASE_21_26_SAME and CASE_26_27_CHANGED == 9

# 图像级一致性（V24/V25/V26 卷逐字节相同）
SQFS_SHA = {v: (sha((ROOTFS / f'v{v}_r0.sqfs').read_bytes()), sha((ROOTFS / f'v{v}_r1.sqfs').read_bytes())) for v in V}
assert SQFS_SHA[24] == SQFS_SHA[25] == SQFS_SHA[26]

# ---------- postboot5 人类可读字符串（沿用 postboot_strings.py 口径） ----------
PAT = re.compile(rb'[\x20-\x7e]{8,}')


def real_strings(b):
    out = set()
    for m in PAT.finditer(b):
        s = m.group().decode('latin1')
        if not re.search(r'[A-Za-z]{4}', s):
            continue
        if ' ' not in s and '%' not in s and '_' not in s:
            continue
        letters = sum(c.isalpha() or c.isdigit() or c in " _-.:/%()[],\"'" for c in s)
        if letters < 0.9 * len(s):
            continue
        out.add(s)
    return out


PB5_FILE = {v: ('10_postboot5_r.bin' if v < 24 else '11_postboot5_r.bin') for v in V}
PB5 = {v: (ROOT / f'work/upd_tools/out/v{v}_plain/{PB5_FILE[v]}').read_bytes() for v in V}
PBS = {v: real_strings(PB5[v]) for v in V}
assert len(PBS[26] - PBS[21]) == 57 and len(PBS[27] - PBS[26]) == 6
LUT_ARRI = {v: PB5[v].find(b'Data.lut_arrilog') for v in V}
assert LUT_ARRI[27] >= 0 and all(LUT_ARRI[v] < 0 for v in range(21, 27))

# ---------- 结果登记 ----------
RES = {}


def add(rid, test, result, detail, source):
    assert rid in GAP_BY, rid
    assert rid not in RES, rid
    assert result in ('吻合', '差异', '限定', '未决'), result
    assert not any(ch in detail + source for ch in ('\r', '\n'))
    RES[rid] = [rid, test, result, detail, source]


def pick(cond, good='吻合', bad='差异'):
    return good if cond else bad


# ================= VDG（72 条） =================
S_APP = 'work/upd_tools/out/v21..27_plain/05_program.bin(或06_compress_pr.bin)'
S_AI = 'work/alldiff/all_imaging.json + ' + S_APP
S_UB = 'work/upd_tools/out/v21..27_plain/05_program.bin#2 + #3 + #4'
S_EE = 'work/upd_tools/out/v{21..27}_plain/*_eep_fix.bin'
S_FS = 'work/alldiff/rootfs/v{21..27}_r{0,1}_x/* 与 work/alldiff/rootfs/v{21..27}_r{0,1}.sqfs'

# VDG-0001
add('VDG-0001', 'gamma 全表条数与摘要', '差异',
    f'全表按 126 条×208 B 复算：V20 有效 118 条/{G20_FULL_Y} 种 Y，V21 126 条/{G[21]["full_y"]} 种 Y；原记 117→125 条/52→56 种 Y 系旧筛选漏掉 rec26（X 末点 65535）所致。原摘要 fe7d6505→b4ee698e 仅覆盖旧子集；全表 SHA-256 V20 {G20_FULL_DIG[:12]}、V21 {G[21]["full_dig"][:12]}（V21–V27 相同）。扩库 +8 条/+4 种 Y 与原有曲线保留仍成立。',
    S_AI + '；旧口径见 analysis/443-S5M2X_V27_交付包/37_参数复核20261215/19_应用版本')
# VDG-0002
new_sums = [sum(G[21]['recs'][k][1]) for k in NEW_RECS]
new_ys = {G[21]['recs'][k][1] for k in NEW_RECS}
new_steps = sorted({G[21]['recs'][k][0][i + 1] - G[21]['recs'][k][0][i] for k in NEW_RECS for i in range(48)})
new_xmax = {G[21]['recs'][k][0][-1] for k in NEW_RECS}
new_ymax = {max(G[21]['recs'][k][1]) for k in NEW_RECS}
add('VDG-0002', 'V2.1 新增曲线逐条复算', '差异',
    f'新增 8 条记录（rec40–47）、4 种 Y；4 组 Y 的逐点之和为 {sorted(set(new_sums))}（原记 26000/26383/26149/26040 即这些和，非 Y 值本身）。X 范围 0..16383、Y 在 1023 饱和（max={sorted(new_ymax)}）成立；但 X 步长取 {new_steps}，并非“均布”。',
    S_APP)
# VDG-0003
vlog21 = AP[21][0x1D2E81C:0x1D2E81C + 208]
assert sha(vlog21).startswith('f36a5875') and vlog21 == AP20[A20_OFF['vlog']:A20_OFF['vlog'] + 208]
add('VDG-0003', 'V-Log 208 B 记录未变', '吻合',
    f'V21 0x1D2E81C 起 208 B 摘要 {sha(vlog21)[:16]}，与 V20 0x1D2192C 逐字节相同；V21–V27 摘要一致。',
    S_APP)
# VDG-0004
leica = AP[21][0x1EA7394:0x1EA7394 + 32]
names = [x for x in leica.split(b'\0') if x]
style20 = AP20[A20_OFF['style']:A20_OFF['style'] + 20 * 0x424]
style21 = AP[21][A21_OFF['style']:A21_OFF['style'] + 20 * 0x424]
lut20 = AP20[A20_OFF['lut']:A20_OFF['lut'] + 707536]
lut21 = AP[21][A21_OFF['lut']:A21_OFF['lut'] + 707536]
assert style20 == style21 and lut20 == lut21 and names[:4] == [b'L.CLASN', b'L.MONOD', b'L.MONOS', b'L.MONO']
add('VDG-0004', 'Leica 名称与影像表旁证', '差异',
    f'0x1EA7394 起 4 个名称 {b"/".join(names[:4]).decode()} 均在，但含终止符占 31 B（0x1EA7394–0x1EA73B2），原记 len=24 只覆盖前 3 个名称。Photo Style 20×0x424（摘要 {sha(style21)[:12]}）与 3D LUT 数据块 707536 B（摘要 {sha(lut21)[:12]}）V20→V21 逐字节未变；“style→curve 索引未找到”属解释边界。',
    S_APP)
# VDG-0005
c20 = compmap(20)
c21 = compmap(21)
newcomp = [k for k in c21 if k not in c20]
assert newcomp == [('lut2_data', 1)] and c21[newcomp[0]]['size'] == 8781824
lut2 = (ROOT / 'work/upd_tools/out/v21_plain/41_lut2_data.bin').read_bytes()
assert len(lut2) == 8781824 and not any(lut2)
add('VDG-0005', 'V2.1 组件表新增项', '吻合',
    f'组件数 53→54，唯一新增为 lut2_data 8,781,824 B，明文 8,781,824 B 全 0；未新增代码组件。',
    'fw/S5m2XV20.bin + fw/S5m2XV21.bin + work/upd_tools/out/v21_plain/41_lut2_data.bin')
# VDG-0006
assert PKG[21] - PKG20 == 8782336 == 8781824 + 512
add('VDG-0006', '包体增长来源', '吻合',
    f'包体 196,901,376→205,683,712（+8,782,336 B），等于新增 lut2_data 8,781,824 B + 记录/对齐 512 B；全零明文 8,781,824 B。',
    'fw/S5m2XV20.bin + fw/S5m2XV21.bin + work/upd_tools/out/v21_plain/manifest.json')
# VDG-0012
a20_hashes = {
    'vlog': sha(AP20[A20_OFF['vlog']:A20_OFF['vlog'] + 208]),
    'style': sha(style20), 'lut': sha(lut20),
    'rcg': sha(AP20[A20_OFF['rcg']:A20_OFF['rcg'] + 64]),
}
a21_hashes = {
    'vlog': sha(vlog21), 'style': sha(style21), 'lut': sha(lut21),
    'rcg': sha(AP[21][A21_OFF['rcg']:A21_OFF['rcg'] + 64]),
}
assert a20_hashes == a21_hashes
ltm_same = all(AI['v20'][k] == AI['v21'][k] for k in ('ltm_knee_sha256', 'ltm_ylog_sha256', 'ltm_map_a_sha256', 'ltm_map_b_sha256'))
assert ltm_same and G20_FULL_DIG != G[21]['full_dig']
add('VDG-0012', 'V2.1 影像资产冻结范围', '限定',
    f'原始重算 V-Log/Photo Style/3D LUT 块/RCG 四项 V20→V21 摘要一致；LTM knee/ylog/map_a/map_b 四项摘要一致（all_imaging）；曲线表已扩库。3DNR/WNR/YSPR/CC2 未在本轮逐表重算，沿用 R192 冻结结论，故只给限定。',
    S_AI)
# VDG-0013
assert UD[(21, 22)] == (12, (0x3ED38, 0x3ED4D)) and KD[(21, 22)] == (90, 0, 90) and DTB[21] == DTB[22]
add('VDG-0013', 'V2.1→V2.2 启动件差分', '吻合',
    f'U-Boot 仅 12 B 不同（0x3ED38–0x3ED4D 日期串）；kernel Image 90 B 全在 0x6E0000 以后（版本串）；DTB/image7 0 差异。',
    S_UB)
# VDG-0014
assert len(AP[21]) == 62202700
p21 = ANCH_RES['AF_PULSE24'][21]
assert p21[0] == 0x3AB824 and p21[1] == 24 and (p21[0] - 0x382C98) == 166796
add('VDG-0014', 'V2.1 app 内嵌与锚点', '吻合',
    f'V21 app 仍在 program#0+0x170B4，长 62,202,700 B；AF 脉冲 24 B 窗口在 0x3AB824 完整命中，与 V27 的 0x382C98 字节相同、位移 +166,796。',
    S_APP)
# VDG-0019
assert CNR_TEST['aligned_c200_12c40_diff'] == 0
add('VDG-0019', 'V2.2 对齐后校准窗口', '限定',
    f'V22 0xC200 起 27,200 B 与 V21 0xC400 起逐字节相同（0 差异），对应 CNR 核心/降噪窗口；R2Y 布局位移与记录变长沿用 18_校准的 R2Y 复算，本轮未重解其语义。',
    S_EE + ' + analysis/443-S5M2X_V27_交付包/37_参数复核20261215/18_校准')
# VDG-0020 / 0021 / 0022
assert comp(22, 'hm_d_nw_6th')['size'] == 1441792 and comp(22, 'hm_d_nw_7th')['size'] == 1441792
assert M[21]['count'] == 54 and M[22]['count'] == 56 and PKG[22] - PKG[21] == 2883584
add('VDG-0020', 'V2.2 新增模型槽', '吻合',
    'V22 新增 hm_d_nw_6th、hm_d_nw_7th 两槽，各 1,441,792 B；组件数 54→56。',
    'fw/S5m2XV22.bin + work/upd_tools/out/v22_plain/manifest.json')
add('VDG-0021', 'V2.2 包体增长核算', '吻合',
    '包体 205,683,712→208,567,296（+2,883,584 B），等于 2×1,441,792 B 两模型槽。',
    'fw/S5m2XV21.bin + fw/S5m2XV22.bin + manifest.json')
add('VDG-0022', 'V2.2 组件表新增项', '吻合',
    '组件记录数 54→56，只新增 2 个 NN 模型槽，无新增代码组件。',
    'work/upd_tools/out/v22_plain/manifest.json')
# VDG-0024
assert UD[(22, 23)] == (7, (0x3ED39, 0x3ED4D)) and KD[(22, 23)] == (4720, 151, 4569)
add('VDG-0024', 'V2.2 启动件稳定性', '吻合',
    'V21→V22 U-Boot 12 B 日期、kernel 90 B 版本串、DTB/image7 0；启动语义未变（V22 与 V21 启动代码相同）。',
    S_UB)
# VDG-0025
sdd21 = sha(VDD_F[('sdd', 21)])[:10]
sdd22 = sha(VDD_F[('sdd', 22)])[:10]
assert sdd21 == '07f6dc80e0' and sdd22 == 'c93f9b9594'
assert UQ[(21, 0)][0] == 896 and UQ[(22, 0)][0] == 898
add('VDG-0025', 'V2.2 SD 模块与根文件系统', '吻合',
    f'sdd.ko 摘要 {sdd21}→{sdd22}；rootfs0 条目 896→898（unsquashfs 计数）。',
    S_FS)
# VDG-0027
assert CNR_TEST['V21_da00_eq_V22_d800']
add('VDG-0027', 'eep 头部偏移回移', '吻合',
    'V22 的 0xD800 V-Log CNR 窗口在 V21 位于 0xDA00（+0x200），V22–V27 该 4096 B 窗口全部同址同字节；回移规则仅适用于头区/CNR 窗口，尾区不整体平移。',
    S_EE)
# VDG-0031 / 0032
assert KD[(22, 23)] == (4720, 151, 4569)
add('VDG-0031', 'V2.3 kernel 逐字节差分', '吻合',
    'V22→V23 kernel Image 解压后 4,720 B 不同：代码区（<0x6E0000）151 B、尾部 4,569 B；V2.3 首次改内核代码。',
    S_UB)
assert UD[(22, 23)] == (7, (0x3ED39, 0x3ED4D)) and DTB[22] == DTB[23] and IMG7[22] == IMG7[23]
add('VDG-0032', 'V2.3 U-Boot/DTB', '吻合',
    'V22→V23 U-Boot 仅 7 B 日期串不同；DTB 与 image7 0 差异。',
    S_UB)
# VDG-0033
assert [sha(VDD_F[(k, 23)])[:10] for k in ('sdd', 'usbd', 'psm')] == ['614f995b81', 'b366bb5cf4', '9a60245919']
assert [sha(VDD_F[(k, 22)])[:10] for k in ('sdd', 'usbd', 'psm')] == ['c93f9b9594', 'd99dddf765', 'c02022e049']
add('VDG-0033', 'V2.3 SD/用户态重建', '吻合',
    'V22→V23 sdd.ko c93f9b9594→614f995b81；usbd d99dddf765→b366bb5cf4、psm c02022e049→9a60245919 同步变化。',
    S_FS)
# VDG-0034
add('VDG-0034', 'V2.3 rootfs 条目计数', '差异',
    f'rootfs0 V21 896→V23 898 成立；rootfs1 实际为 473 项（V21–V23），非 464。原 464 来自大小写不敏感展开树漏掉 9 个仅大小写不同的 xtables 文件。',
    'work/alldiff/rootfs/v{21,23}_r{0,1}.sqfs (unsquashfs -ll)')
# VDG-0035 / 0036
assert APP_LEN[23] == 62313804 and SP[23][0][3] == 62408192
assert SP[23][0][3] == 62408192 and len(P_BYTES[23]) == 97517568 and comp(23, 'compress_pr') is None
add('VDG-0035', 'V2.3 app 仍内嵌', '吻合',
    'V23 app 仍在 program#0+0x170B4，长度 62,313,804 B；未拆 compress_pr。',
    'work/upd_tools/out/v23_plain/05_program.bin')
add('VDG-0036', 'V2.3 program 布局', '吻合',
    'program 97,517,568 B、8 个子镜像；#0 长 62,408,192 B 含 app；尚无 compress_pr。',
    'work/upd_tools/out/v23_plain/05_program.bin + manifest.json')
# VDG-0038 / 0062 / 0093（gamma 条数口径）
for rid, vv, lab in [('VDG-0038', 23, 'V2.3'), ('VDG-0062', 25, 'V2.5'), ('VDG-0093', 27, 'V2.7')]:
    assert G[vv]['full_dig'] == G[21]['full_dig']
    add(rid, f'{lab} gamma 未扩库（全表口径）', '差异',
        f'{lab} 全表仍 126 条/{G[vv]["full_y"]} 种 Y，整表 SHA {G[vv]["full_dig"][:12]}，与 V21 相同；原记“125 条/56 种 Y（b4ee698e…）”是漏 rec26 的旧筛选计数/摘要（该子集确实未变，结论“无新增”成立）。',
        S_APP + '；口径见 19_应用版本')
# VDG-0040
p23 = ANCH_RES['AF_PULSE24'][23]
assert p23[0] == 0x3B9C04 and p23[0] - 0x382C98 == 225132 and p23[1] == 24
assert DRIFT[23][1] == 179340 and DRIFT[23][2] == 232916
add('VDG-0040', 'V2.3 app 锚点漂移', '吻合',
    f'AF 脉冲 24 B 窗口在 V23 位于 0x3B9C04（较 V27 +225,132），完整 24 B 相同；9 个数据锚点对 V27 漂移 +179,340..+232,916。',
    S_APP)
# VDG-0042 / 0043
cp24 = (ROOT / 'work/upd_tools/out/v24_plain/06_compress_pr.bin').read_bytes()
raw24, cmp24 = struct.unpack_from('<II', cp24, 0)
assert len(cp24) == 16777216 and raw24 == 36097920 and SP[24][0][3] == 1737728
add('VDG-0042', 'V2.4 app 拆出容器', '吻合',
    'V24 首现 compress_pr 16,777,216 B，LZ4 单块解压 36,097,920 B；program#0 RTOS 由 62,408,192 B 缩到 1,737,728 B。',
    'work/upd_tools/out/v24_plain/05_program.bin + 06_compress_pr.bin')
a23 = {k: v['size'] for k, v in compmap(23).items()}
a24 = {k: v['size'] for k, v in compmap(24).items()}
assert PKG[23] - PKG[24] == 29360128
assert a23[('program', 1)] - a24[('program', 1)] == 50593792
assert a24[('compress_pr', 1)] == 16777216 and a24[('grid_data', 1)] == 2359296
post_delta = sum(a24[k] - a23[k] for k in a23 if k[0].startswith('postboot'))
assert post_delta == 2097152
add('VDG-0043', 'V2.4 包体下降核算', '吻合',
    '包体 208,567,296→179,207,168（−29,360,128 B）；program −50,593,792、compress_pr +16,777,216、grid_data +2,359,296，另有 postboot1_r_2 +2,359,296 与 postboot3/5_r_2 各 −131,072，合计闭合。',
    'fw/S5m2XV23.bin + fw/S5m2XV24.bin + manifest.json')
# VDG-0048
assert KD[(23, 24)] == (4738, 151, 4587) and UD[(23, 24)] == (9, (0x3ED38, 0x3ED4D))
assert DTB[23] == DTB[24] and IMG7[23] == IMG7[24]
add('VDG-0048', 'V2.4 启动件差分', '吻合',
    'V23→V24 kernel 4,738 B（151 B 代码+4,587 B 尾部串）；U-Boot 9 B 日期；DTB/image7 0。',
    S_UB)
# VDG-0049 / 0058 / 0073 / 0084 / 0102
mod_hash = {v: {k: sha(VDD_F[(k, v)])[:10] for k in ('sdd', 'iccdrv', 'icsmdrv', 'usbd', 'psm')} for v in V}
assert mod_hash[24]['sdd'] == '37f41bd930' and mod_hash[24] == mod_hash[25] == mod_hash[26]
assert mod_hash[27]['sdd'] == 'ac8ed5fe38' and mod_hash[27] != mod_hash[26]
assert mod_hash[21]['sdd'] == '07f6dc80e0' and mod_hash[22]['sdd'] == 'c93f9b9594' and mod_hash[23]['sdd'] == '614f995b81'
add('VDG-0049', 'V2.4 模块集群冻结起点', '吻合',
    f'V24 sdd.ko 摘要 {mod_hash[24]["sdd"]}，V24–V26 sdd/iccdrv/icsm/usbd/psm 全部同哈希（V24={mod_hash[24]}）。',
    S_FS)
add('VDG-0058', 'V2.5 模块与 V2.4 相同', '吻合',
    'V25 的 sdd/iccdrv/icsm/usbd/psm 摘要与 V24 完全一致；V24–V26 同簇。',
    S_FS)
add('VDG-0073', 'V2.6 SD 模块沿用 V2.4', '吻合',
    'V26 sdd.ko 仍为 37f41bd930，与 V24/V25 相同，为第 3 个可直移版本。',
    S_FS)
add('VDG-0084', 'V2.7 模块集群重建', '吻合',
    f'V27 sdd.ko 37f41bd930→ac8ed5fe38；iccdrv、icsm 同时变化：{mod_hash[27]}。',
    S_FS)
add('VDG-0102', '模块集群可移植边界', '限定',
    '哈希复算确认 V24–V26 五模块同哈希、V27 全变、V21–V23 逐版不同；"补丁可直移"是静态字节结论，未实测补丁生效。',
    S_FS)
# VDG-0050
offs24 = [(i, SP[24][i][2], SP[24][i][3]) for i in range(2, 8)]
assert len(P_BYTES[24]) == 46923776 and offs24 == [(i, SP[25][i][2], SP[25][i][3]) for i in range(2, 8)]
assert [hex(SP[24][i][2]) for i in range(2, 8)] == ['0x1a8600', '0x1f3e00', '0x751600', '0x757e00', '0xaaae00', '0x1d00e00']
add('VDG-0050', 'V2.4 program 布局', '差异',
    'V24 program 46,923,776 B，V24–V26 的 8 项表完全一致；实际 #1–#7 偏移为 0x1A8600/0x1F3E00/0x751600/0x757E00/0xAAAE00/0x1D00E00（#0 0x200）；原记 #6 0xAABE00 比实际高 0x1000。',
    'work/upd_tools/out/v{24,25,26}_plain/05_program.bin')
# VDG-0051
add('VDG-0051', 'V2.4 UI/控制面进入 compress_pr', '限定',
    'V24 app 移入 compress_pr（36,097,920 B，VA 基址 0x1_1CA36000，见 19_应用版本）；UI/OSD/AF/编码/更新器均在 app 内属静态归属，未运行验证。',
    S_APP + ' + analysis/443-S5M2X_V27_交付包/37_参数复核20261215/19_应用版本')
# VDG-0052
assert SP[24][5][3] == 3485696 and SP[24][6][3] == 19226624 and SP[27][5][2] == 0x755400
add('VDG-0052', 'V2.4 rootfs 尺寸与计数', '差异',
    'V24 rootfs0 3,485,696 B、rootfs1 19,226,624 B 正确；但原 file_offset/length 0x755400/3,497,984 是 V27 的 rootfs0（V24 应为 0x757E00/3,485,696），且 rootfs1 条目数为 474（V24 起），非 465。',
    'work/alldiff/rootfs/v24_r{0,1}.sqfs + work/upd_tools/out/v24_plain/05_program.bin')
# VDG-0053
p24 = ANCH_RES['AF_PULSE24'][24]
assert p24[0] == 0x37FBF8 and p24[1] == 24 and p24[0] - 0x382C98 == -12448
add('VDG-0053', 'V2.4 app 补丁目标断裂', '吻合',
    'V24 app 由 program#0 改为 compress_pr（VA 基址 0x1_1CA36000）；AF 脉冲 24 B 窗口由 V23 0x3B9C04 移到 0x37FBF8（对 V27 −12,448），字节不变；为 V2.1–V2.7 最大可移植性断点。',
    S_APP + ' + 19_应用版本')
# VDG-0055
assert APP_LEN[25] - APP_LEN[24] == 16640 and sha(AP[25]) != sha(AP[24]) and comp(25, 'compress_pr')['size'] == 16777216
add('VDG-0055', 'V2.5 app 小改', '吻合',
    f'V25 app 36,097,920→36,114,560（+16,640），摘要 {h16(AP[24])}→{h16(AP[25])}；compress_pr 容器仍 16,777,216 B。',
    S_APP + ' + manifest.json')
# VDG-0057 / 0068
assert UB[24] == UB[25] and KW[24] == KW[25] and KD[(24, 25)] == (0, 0, 0)
add('VDG-0057', 'V2.5 启动件全同', '吻合',
    'V24/V25 U-Boot 摘要同为 cb880dcdaa9c、kernel Image 摘要同为 43e390ebde；DTB/image7 逐字节相同。',
    S_UB)
assert UB[25] == UB[26] and KW[25] == KW[26] and KD[(25, 26)] == (0, 0, 0)
add('VDG-0068', 'V2.6 启动件全同', '吻合',
    'V25/V26 U-Boot、kernel Image、DTB、image7 逐字节相同；program 8 子镜像偏移同 V24/V25。',
    S_UB)
# VDG-0059
assert SQFS_SHA[24] == SQFS_SHA[25]
add('VDG-0059', 'V2.5 rootfs 未变', '差异',
    'V25 两卷大小 3,485,696/19,226,624 B 且卷镜像与 V24 逐字节相同（SHA 相同）；但 rootfs1 条目数实际 474（V24 起），非 465；原记 465 同样受大小写不敏感展开影响。',
    'work/alldiff/rootfs/v{24,25}_r{0,1}.sqfs')
# VDG-0060
assert DRIFT[25][0] == -45216 and (DRIFT[25][1], DRIFT[25][2]) == (-47456, -43904)
p25 = ANCH_RES['AF_PULSE24'][25]
assert p25[0] == 0x37EC18 and p25[1] == 24 and ANCH_RES['AUDIO_HP'][25][0] != ANCH_RES['AUDIO_HP'][24][0]
add('VDG-0060', 'V2.5 数据锚点漂移', '吻合',
    f'数据锚点对 V27 中位漂移 {DRIFT[25][0]:+d}（范围 {DRIFT[25][1]:+d}..{DRIFT[25][2]:+d}）；AF 脉冲/AUDIO_HP 24 B 内容相同但位置较 V24 再变（AF 0x37FBF8→0x37EC18）。',
    S_APP)
# VDG-0064 / 0065 / 0066
assert M[25]['count'] == 58 and PKG[25] == 179207168
add('VDG-0064', 'V2.5 组件数与包体', '吻合',
    'V25 组件数仍 58，包体仍 179,207,168 B；变化只在既有组件内容。',
    'fw/S5m2XV25.bin + work/upd_tools/out/v25_plain/manifest.json')
chg2425 = [k for k in compmap(24) if compmap(24)[k]['plain_sha256'] != compmap(25)[k]['plain_sha256']]
assert len(chg2425) == 7
add('VDG-0065', 'V2.5 变化组件清单', '吻合',
    f'V24→V25 共 7 个组件摘要变化：{", ".join(n + ("" if o == 1 else f"#{o}") for n, o in chg2425)}；gamma/V-Log/LUT/RCG 摘要未变，无影像表项变化。',
    'work/upd_tools/out/v24_plain/manifest.json + v25_plain/manifest.json')
assert {k for k in compmap(24)} == {k for k in compmap(25)}
add('VDG-0066', 'V2.5 升级容器结构', '吻合',
    'V24→V25 包体 179,207,168 B 与 58 个组件表项（名/出现次序）完全一致；升级容器结构未新增步骤。',
    'work/upd_tools/out/v24_plain/manifest.json + v25_plain/manifest.json')
# VDG-0067
assert APP_LEN[25] - APP_LEN[26] == 61056
p26 = ANCH_RES['AF_PULSE24'][26]
assert p26 == ANCH_RES['AF_PULSE24'][25] and ANCH_RES['AUDIO_HP'][26] == ANCH_RES['AUDIO_HP'][25]
assert all(DATA_POS[n][25] - DATA_POS[n][26] == 61056 for n, _, _ in DATA if n not in ('LUT_PTR', 'SDM18'))
add('VDG-0067', 'V2.6 app 缩小与锚点', '吻合',
    f'V26 app 36,114,560→36,053,504（−61,056 B）；AF 脉冲与 AUDIO_HP 24 B 窗口与 V25 同址；9 个数据锚点整体较 V25 下移 61,056 B。',
    S_APP)
# VDG-0069 / 0070 / 0071
assert rf(22, 0, 'etc/init.d/make_cert_root') == VDD_F[('make_cert_root', 22)]
assert rf(21, 0, 'etc/init.d/make_cert_root') is None and rf(21, 0, 'etc/lighttpd_ssl.conf') is None
assert rf(24, 0, 'usr/pvc/lib/libparson.so') is not None and rf(23, 0, 'usr/pvc/lib/libparson.so') is None
assert SQFS_SHA[25] == SQFS_SHA[26]
add('VDG-0069', 'V2.6 口径下的 HTTPS/JSON 文件', '限定',
    '按 V2.1→V2.6 累计口径，rootfs0 新增 make_cert_root、lighttpd_ssl.conf（实际在 V2.2 加入）与 usr/pvc/lib/libparson.so（V2.4 加入），条目 896→899；V2.5→V2.6 两卷逐字节相同、0 新增，故“V2.6 新增”不是时点事实。',
    S_FS + ' + work/alldiff/rootfs_file_diff.json')
add('VDG-0070', 'V2.6 Web 控制面时点', '差异',
    'HTTPS 证书脚本/SSL 配置在 V2.2 加入，libparson.so 在 V2.4 加入；V2.5→V2.6 两卷逐字节相同（SHA 相同）、文件变化为 0。原行把能力获得记在 V2.6，时点错误；“不影响影像管线”静态成立。',
    S_FS + ' + work/alldiff/rootfs_file_diff.json')
assert RDIFF['v21_v26_r0']['n_changed'] == 19 and RDIFF['v21_v26_r0']['n_added'] == 3
assert RDIFF['v21_v26_r1']['n_changed'] == 98 and RDIFF['v21_v26_r1']['n_added'] == 1
add('VDG-0071', 'V2.1→V2.6 rootfs 累计变化', '吻合',
    'V2.1→V2.6 累计 rootfs0 改 19 项/新增 3 项、rootfs1 改 98 项/新增 1 项（新增清单实测为 r0 3 项、r1 libparson.so 1 项）；r1 的 9 个大小写碰撞文件在 V21→V26 未变，故 98 成立。V2.6 本身相对 V2.5 为 0 变化。',
    S_FS + ' + work/alldiff/rootfs_file_diff.json')
# VDG-0074
add('VDG-0074', 'postboot5 字符串增量', '吻合',
    f'按 postboot_strings.py 的 real_strings 口径（长≥8、含词形/空格或%或_、字母数字占比≥0.9），postboot5 字符串 V21→V26 +{len(PBS[26]-PBS[21])}/−{len(PBS[21]-PBS[26])}，V26→V27 +{len(PBS[27]-PBS[26])}/−{len(PBS[26]-PBS[27])}，与原记 +57、再 +6 一致。',
    'work/upd_tools/out/v{21..27}_plain/10或11_postboot5_r.bin')
# VDG-0077
# V25 T0_ESM -> V26 T0_ESM = -61056；V26 -> V25 = +61056；对 V27 分别为 -45216/-106272。
t25 = DATA_POS['T0_ESM'][25]
t26 = DATA_POS['T0_ESM'][26]
t27 = DATA_POS['T0_ESM'][27]
assert t25 - t26 == 61056 and t25 - t27 == -45216 and t26 - t27 == -106272
assert ANCH_RES['AF_PULSE24'][25][0] == ANCH_RES['AF_PULSE24'][26][0]
add('VDG-0077', 'V2.6 补丁偏移方向', '差异',
    f'V2.5→V2.6 数据表补丁应 −61,056（T0_ESM 0x{t25:X}→0x{t26:X}）；反向 V2.6→V2.5 为 +61,056；对 V2.7 则 V25 −45,216、V26 −106,272，均非原记“V2.7→V2.5 −61,056”。代码锚点 V2.5/V2.6 同址成立（AF 脉冲窗口均 0x37EC18、AUDIO_HP 均 0x739C74）。',
    S_APP)
# VDG-0079
assert M[25]['count'] == M[26]['count'] == 58 and PKG[26] == 179207168 and comp(26, 'compress_pr')['size'] == 16777216
add('VDG-0079', 'V2.6 升级容器不变', '吻合',
    'V25→V26 包体均 179,207,168 B、58 组件；compress_pr 容器仍 16,777,216 B；有 7 个既有组件内容变化，容器结构未改。',
    'fw/S5m2XV25.bin + fw/S5m2XV26.bin + work/upd_tools/out/v26_plain/manifest.json')
# VDG-0080
assert APP_LEN[27] - APP_LEN[26] == 106496 and h16(AP[27]) == '75a4946f2b762f0b'
add('VDG-0080', 'V2.7 app 重编', '限定',
    'V27 app 36,160,000 B（较 V2.6 +106,496），摘要 75a4946f2b762f0b；代码段大面积重编属静态差异统计。原记“构建树 tree4→tree2”来自 R192，本轮未从二进制独立重建构建树标签。',
    S_APP + ' + R192 §5.1')
# VDG-0081
assert UD[(26, 27)] == (12, (0x3ED38, 0x3ED4D)) and KD[(26, 27)] == (272, 0, 272)
assert DTB[26] == DTB[27] and IMG7[26] == IMG7[27]
add('VDG-0081', 'V2.7 启动件差分', '吻合',
    'V26→V27 U-Boot 12 B 日期串、kernel 272 B 全在尾部版本串区（代码 0）、DTB/image7 0 差异。',
    S_UB)
# VDG-0082
assert RDIFF['v26_v27_r0']['n_changed'] == 97 and RDIFF['v26_v27_r1']['n_changed'] == 415
assert RDIFF['v26_v27_r0']['n_added'] == RDIFF['v26_v27_r1']['n_added'] == 0
r1_actual = 415 + CASE_26_27_CHANGED
add('VDG-0082', 'V2.6→V2.7 rootfs 重建', '差异',
    f'V26→V27 rootfs0 97 项、rootfs1 实际 {r1_actual} 项变化（0 新增/删除）；原记 rootfs1 415 漏了 9 个仅大小写不同的 xtables 文件（V21/V26 9 文件哈希相同、V27 全部变化）。变化集中于 bin/*、ld-2.27.so、shadow、cam.fcgi、lighttpd_json_ssl.conf。',
    'work/alldiff/rootfs/v{26,27}_r{0,1}.sqfs (unsquashfs -ll / -cat) + work/alldiff/rootfs_file_diff.json')
# VDG-0083
assert VDD_F[('camfcgi', 26)] != VDD_F[('camfcgi', 27)] and VDD_F[('shadow', 26)] != VDD_F[('shadow', 27)]
assert VDD_F[('lighttpd_json', 26)] != VDD_F[('lighttpd_json', 27)]
add('VDG-0083', 'V2.7 Web 控制与认证文件', '限定',
    '静态核对：V26→V27 cam.fcgi（实际路径 rootfs0:etc/www/cam.fcgi，原记 rootfs1:usr/pvc/bin/cam.fcgi 有误）、etc/shadow、etc/lighttpd_json_ssl.conf 均变化。安全敏感项仅核存在性/摘要/元数据，不验证认证、证书或远程接口行为。',
    S_FS + '（仅静态元数据）')
# VDG-0085
tbl_same = all(AI['v27'][k] == AI['v26'][k] for k in ('style_sha256', 'lut_block_sha256', 'rcg_sha256', 'vlog_sha256', 'ltm_knee_sha256', 'ltm_ylog_sha256', 'ltm_map_a_sha256', 'ltm_map_b_sha256'))
assert tbl_same and G[27]['full_dig'] == G[26]['full_dig']
add('VDG-0085', 'postboot5 新增 XML 字段', '限定',
    f'Data.lut_arrilog 仅在 V27 postboot5 出现（偏移 0x{LUT_ARRI[27]:X}），V21–V26 未命中；V27 的 3D LUT 块/风格/RCG/V-Log/LTM 摘要及 gamma 全表与 V26 相同。字段用途（网络侧 LUT 元数据或 ARRI Log/UI）未做运行期验证，语义保留边界。',
    'work/upd_tools/out/v27_plain/11_postboot5_r.bin + work/alldiff/all_imaging.json')
# VDG-0088
p26b = ANCH_RES['AF_PULSE24'][26]
p27b = ANCH_RES['AF_PULSE24'][27]
assert p27b[0] == 0x382C98 and p26b[0] == 0x37EC18 and p27b[0] - p26b[0] == 16512
assert all(AF_TH[v] == 0x320 for v in range(24, 28)) and AF_TH[26] == AF_TH[27]
add('VDG-0088', 'V2.7 AF 门限与锚点', '吻合',
    'eep 0x5C26 在 V24–V27 为 800（0x0320，V21–V23 为 0），V26→V27 门限未变；AF 脉冲 24 B 窗口 V26 0x37EC18→V27 0x382C98（+16,512），字节相同，须按内容重定位。',
    S_APP + ' + ' + S_EE)
# VDG-0089
assert DRIFT[26][0] == -106272 and all(LUT_WIN_FOUND[v] < 0 for v in range(21, 27))
add('VDG-0089', 'V2.7 数据锚点与 LUT 指针', '吻合',
    '数据锚点相对 V2.6 上移 106,272 B（V26 对 V27 中位 −106,272）；V27 LUT 指针表 0x827BD0 的 32 B 窗口在 V21–V26 均找不到，指针是映射后 VA，须按版重算。',
    S_APP)
# VDG-0090
assert all(POLICY[v] == '0000' for v in V)
add('VDG-0090', 'eep 策略字段静态值', '限定',
    '7 版 eep_fix 0x1801A 字节均为 0000（静态元数据）。仅核静态值，不验证服务模式、旁路或任何利用路径；另 V24 相对 V23 头区实有 251 B 变化、V26→V27 有 2 B 变化，“布局与 V2.2+ 相同”不能按逐字节等同理解。',
    S_EE + '（安全敏感，仅静态）')
# VDG-0091
assert SP[27][4][2] == 0x74EC00 and SP[27][5][2] == 0x755400 and SP[27][6][2] == 0xAAB400
assert all(SP[26][i][2] - SP[27][i][2] == 0x2A00 for i in range(2, 6))
assert all(SP[26][i][2] - SP[27][i][2] == -0x600 for i in range(6, 8))
add('VDG-0091', 'V2.7 program 子镜像偏移', '差异',
    'V27 program 仍 46,923,776 B；#1–#5 偏移较 V2.6 整体 −0x2A00（DTB 0x74EC00、rootfs0 0x755400），但 rootfs0 增 0x3000 B 使 #6/#7 反而 +0x600：rootfs1 0xAAAE00→0xAAB400、image7 0x1D00E00→0x1D01400；#0 RTOS 缩 10,752 B。',
    'work/upd_tools/out/v27_plain/05_program.bin')
# VDG-0092
cp27 = (ROOT / 'work/upd_tools/out/v27_plain/06_compress_pr.bin').read_bytes()
raw27, cmp27 = struct.unpack_from('<II', cp27, 0)
slack = len(cp27) - 0x800 - cmp27
assert len(cp27) == 16777216 and raw27 == 36160000 and cmp27 == 14783531 and slack == 1991637
add('VDG-0092', 'V2.7 容器余量', '吻合',
    'compress_pr 容器 16,777,216 B，压缩流 14,783,531 B，余量 1,991,637 B；app 36,160,000 B 可装入。',
    'work/upd_tools/out/v27_plain/06_compress_pr.bin')
# VDG-0095
h21_22 = sum(1 for a, c in zip(E[21][0xC000:0xC200], E[22][0xC000:0xC200]) if a != c)
h26_27 = HEAD_DIFF_ALL[27][0]
assert HEAD_DIFF_ALL[22][0] == 31 and h21_22 == 138 and HEAD_DIFF_ALL[24][0] == 251 and h26_27 == 2
add('VDG-0095', 'eep 头区逐版比对', '差异',
    f'0x0–0xC000 逐版差异：V21→22 31 B（加 0xC000–0xC1FF 138 B 共 169 B）、V23→24 251 B、V26→27 2 B（0x619C/0x619E）；V22→23、V24→25、V25→26 均 0。原记漏了 V26→V27 的 2 B，并把 138 B 混入 0xC000 以内。',
    S_EE)
# VDG-0098
assert comp(23, 'compress_pr') is None and comp(24, 'compress_pr')['size'] == 16777216
assert SP[21][0][3] - 0x170B4 == APP_LEN[21] and SP[23][0][3] - 0x170B4 == APP_LEN[23]
add('VDG-0098', 'app 打包分界与 VA 基址', '吻合',
    'V2.1–V2.3 app 在 program#0+0x170B4；V2.4–V2.7 在 compress_pr 并以 VA 基址 0x1_1CA36000 运行（基址见 19_应用版本）。V2.4 为交付方式唯一断点。',
    'work/upd_tools/out/v2{1..7}_plain/05_program.bin + 06_compress_pr.bin + 19_应用版本')
# VDG-0099 / 0100
for off, ln in [(0xDABC, 8), (0x4B314, 16), (0x4B390, 16)]:
    assert len({UB[v][off:off + ln] for v in V}) == 1
add('VDG-0099', 'U-Boot 可移植窗口', '限定',
    'U-Boot 7 版均 309,248 B；0xDABC（8 B）、0x4B314/0x4B390（各 16 B）逐字节相同；差异仅在 0x3ED38 附近日期串。原表所列 7/7 同字节窗口成立；补丁实际生效未在本轮运行验证。',
    S_UB)
assert all(DTB[v] == DTB[27] and IMG7[v] == IMG7[27] for v in V)
add('VDG-0100', 'DTB/image7 全系列稳定', '限定',
    'DTB 26,624 B 与 image7 303,104 B 在 V2.1–V2.7 逐字节相同（各自单一 SHA）；按偏移打补丁的字节前提成立，但未执行补丁验证。',
    S_UB)
# VDG-0101
assert KD[(22, 23)][1] == 151 and KD[(23, 24)][1] == 151 and KD[(24, 25)] == (0, 0, 0) and KD[(25, 26)] == (0, 0, 0)
assert KD[(26, 27)][1] == 0 and KD[(26, 27)][0] == 272
add('VDG-0101', 'kernel 非全系列冻结', '吻合',
    'V22→23、V23→24 各有 151 B 代码变化（另 4,569/4,587 B 尾部串）；V24–V26 0 差异；V27 仅 272 B 尾部版本串（代码 0）。原 R192 仅抽样 V2.1/2.6/2.7 故未显示 V2.3/V2.4 改码。',
    S_UB)
# VDG-0103
assert [DRIFT[v][0] for v in range(21, 27)] == [114156, 288348, 203292, -61856, -45216, -106272]
add('VDG-0103', '数据表内容寻址漂移', '吻合',
    f'9 个数据锚点对 V27 中位漂移：V21 +114,156、V22 +288,348、V23 +203,292、V24 −61,856、V25 −45,216、V26 −106,272；V20/V21 资产内容一致，偏移不一致，必须按内容重定位。',
    S_APP)
# VDG-0104
assert all(LUT_WIN_FOUND[v] < 0 for v in range(21, 27)) and 0x11E966520 in LUT_PTRS27
add('VDG-0104', '3D LUT 指针表不可复制', '吻合',
    f'V27 LUT 指针表 0x827BD0 的 36 个 u64 均为映射后 VA（范围 {min(LUT_PTRS27):#x}..{max(LUT_PTRS27):#x}，含原记示例 0x11E966520）；其 32 B 窗口在 V21–V26 全部未命中，不能按字节复制指针。',
    S_APP)
# VDG-0105
af = ANCH_RES
four = ['AF_PULSE', 'AF_PDZONE', 'AUDIO_HP', 'CNR_READER']
assert all(af[n][v][1] == 32 for n in four for v in range(21, 27))
assert all(af['CNR_K'][v][1] == 32 for v in range(22, 27)) and af['CNR_K'][21][1] == 0
assert [af['AF_STABLE'][v][1] for v in range(21, 27)] == [17, 17, 15, 17, 17, 17]
add('VDG-0105', '代码锚点可移植分级', '吻合',
    '6 个代码锚点对 V27 32 B 窗口回找：AF 脉冲、AF PD 区门、AUDIO_HP、CNR 读者在 V21–V26 均完整 32/32；CNR_K 在 V22–V26 32/32、V21 未命中（需换窗口）；AF_STABLE 仅 15–17 B（17/17/15/17/17/17）。',
    S_APP)
# VDG-0108
assert all(ROI[v] == '50000000' for v in V) and all(MARGIN[v] == 0x30 for v in V)
add('VDG-0108', 'eep 常量静态核对', '限定',
    '7 版 eep 0x1801A=0、0x56A0=0x0050、0x5C20=0x0030（u16）均静态一致；V24 起 0x5C22 另变为 0x0320。仅核静态常量，不推断补丁前提或任何绕过/利用效果。',
    S_EE + '（安全敏感，仅静态）')

# ================= VDC（31 条） =================
S_KC = 'work/upd_tools/out/v21..27_plain/05_program.bin#2/#3/#4（解压/解析）'
# VDC-0175
base = 0xAE9E10
T0, T1 = 0xAE9D98, 0xC1DEE0
# 表格结构范围与 V22→V23 差分
rec_start = T0
while rec_start - 24 >= 0 and struct.unpack_from('<Q', KW[21], rec_start - 24 + 8)[0] == 0x403:
    rec_start -= 24
rec_end = base
while rec_end + 24 <= len(KW[21]) and struct.unpack_from('<Q', KW[21], rec_end + 8)[0] == 0x403:
    rec_end += 24
assert (rec_start, rec_end) == (T0, T1) and (rec_end - rec_start) // 24 == 52579
reg_ix = [i for i in range(base, 0xAEDBC1 + 1) if KW[22][i] != KW[23][i]]
rec_diffs = []
for o in range(T0, T1, 24):
    a = struct.unpack_from('<QQQ', KW[22], o)
    b = struct.unpack_from('<QQQ', KW[23], o)
    if a != b:
        rec_diffs.append((o, a, b))
p1d = sum(1 for _, a, b in rec_diffs if a[0] != b[0])
p3d = sum(1 for _, a, b in rec_diffs if a[2] != b[2])
assert len(reg_ix) == 681 and len(rec_diffs) == 702 and p1d == 659 and p3d == 46
add('VDC-0175', 'kernel 24 B 记录表差分', '差异',
    f'0xAE9E10–0xAEDBC1（658 整条+2 B）确为 24 B 记录表切片，V22→V23 区内 681 B 变（658 个 p1 −8、3 个 p3 −8）；但该结构实际连续 0xAE9D98–0xC1DEE0、52,579 条，V22→V23 全表 702 条记录变化（p1 −8 共 659 条、p3 −8 共 46 条），区外还有 44 B 变化。V21=V22 在此区无差异，V23 的变化在 V24 回到 V21 值；“V22”标签与全表范围不准确。',
    'work/upd_tools/out/v21..27_plain/05_program.bin#3 解压后 0xAE9D98–0xC1DEE0')
# VDC-0178
first = struct.unpack_from('<I', UB[27], 0)[0]
assert first == 0x1400000A and all(struct.unpack_from('<I', UB[v], 0)[0] == first for v in V)
fields = struct.unpack_from('<8I', UB[27], 8)
assert fields == (0x180000, 4, 0x4AC00, 0, 0x4AC00, 0, 0x51208, 0)
add('VDC-0178', 'U-Boot 入口头字段', '吻合',
    f'首指令 0x1400000A（b #0x28）；0x4 为 NOP；0x8–0x27 为 8×u32：{[hex(x) for x in fields]}，含 0x4AC00（内嵌 FDT 偏移）。7 版同一字面。字段用途不作运行推断。',
    'work/upd_tools/out/v21..27_plain/05_program.bin#2')
# VDC-0203..0217 U-Boot env
assert sha(ENV) == 'a7ba19bd15d3ffa11392ad940ba4762bceaeb13ff8f8242ee2468bdc58bed281'
add('VDC-0203', 'U-Boot default_environment', '吻合',
    f'0x35058 起 2,018 B；32 个 key=value 加 1 个空串；SHA-256 {sha(ENV)}；7 版逐字节相同。',
    'work/upd_tools/out/v21..27_plain/05_program.bin#2')
assert UB[27][0x3509F] == 0 and env_entry(b'bootdelay')[0] == 0x350A0
add('VDC-0204', 'env 空串/对齐项', '吻合',
    '0x3509F 单字节 00（bootcmd 后空串/对齐），使 bootdelay 条目自 0x350A0 开始；7 版同字节。',
    'work/upd_tools/out/v21..27_plain/05_program.bin#2')
add('VDC-0205', 'env 七版一致性', '吻合',
    f'7 版 env 区 SHA-256 均为 {sha(ENV)}，bootcmd/bootdelay/boot_targets/distro_bootcmd 等全部同字节。',
    'work/upd_tools/out/v21..27_plain/05_program.bin#2')
env_checks = [
    ('VDC-0206', 'bootcmd', 0x35058, 70, b'bootcmd=unzip 0x400200000 0x403700000; booti 0x403700000 - 0x401290000'),
    ('VDC-0207', 'bootdelay', 0x350A0, 12, b'bootdelay=-2'),
    ('VDC-0208', 'boot_targets', 0x35308, 23, b'boot_targets=mmc0 mmc1 '),
    ('VDC-0209', 'distro_bootcmd', 0x357ED, 76, b'distro_bootcmd=for target in ${boot_targets}; do run bootcmd_${target}; done'),
    ('VDC-0210', 'bootcmd_mmc0', 0x357A5, 35, b'bootcmd_mmc0=devnum=0; run mmc_boot'),
    ('VDC-0211', 'bootcmd_mmc1', 0x357C9, 35, b'bootcmd_mmc1=devnum=1; run mmc_boot'),
    ('VDC-0212', 'legacyboot', 0x351B9, 164, b'legacyboot=fatload mmc 0 $kernel_addr_r KERNEL.BIN &&fatload mmc 0 $fdt_addr_r DTB.BI &&fatload mmc 0 $ramdisk_addr_r RAMFS.BIN &&booti $kernel_addr_r - $fdt_addr_r'),
    ('VDC-0213', 'kernel_addr_r', 0x3513B, 25, b'kernel_addr_r=0x480000000'),
    ('VDC-0214', 'fdt_addr_r', 0x35155, 22, b'fdt_addr_r=0x482000000'),
    ('VDC-0215', 'ramdisk_addr_r', 0x3516C, 26, b'ramdisk_addr_r=0x482010000'),
    ('VDC-0216', 'board', 0x350F4, 17, b'board=sc2006a-evb'),
    ('VDC-0217', 'baudrate', 0x350AD, 15, b'baudrate=115200'),
]
for rid, nm, off, ln, val in env_checks:
    got = UB[27][off:off + ln]
    assert got == val and all(UB[v][off:off + ln] == val for v in V), (nm, got)
    add(rid, f'U-Boot env {nm}', '吻合',
        f'0x{off:X} 起 {ln} B 与记录逐字节相同：{val.decode()}；7 版一致。',
        'work/upd_tools/out/v21..27_plain/05_program.bin#2')
# VDC-0218
fdt_embed = UB[27][0x4AC00:0x4AC00 + 2711]
assert fdt_embed[:4] == b'\xd0\x0d\xfe\xed' and sha(fdt_embed) == '78fb2681fec7b14d6c0509944488106aea608fc4f2ae5287103fcd9c776b88a6'
assert all(UB[v][0x4AC00:0x4AC00 + 2711] == fdt_embed for v in V)
add('VDC-0218', 'U-Boot 内嵌控制 FDT', '吻合',
    f'0x4AC00 起 totalsize=2711 的 FDT（magic d00dfeed），SHA-256 {sha(fdt_embed)}；7 版逐字节相同。',
    'work/upd_tools/out/v21..27_plain/05_program.bin#2')
# VDC-0219
assert UB[27][:4] not in (b'\x27\x05\x19\x56', b'\xd0\x0d\xfe\xed')
add('VDC-0219', 'U-Boot 镜像容器形态', '吻合',
    '0x0 首 4 B 为 0x1400000A，不是 uImage 魔数 0x27051956，也不是 FIT/FDT 魔数 0xD00DFEED；按裸 ARM64 二进制直接载入。',
    'work/upd_tools/out/v21..27_plain/05_program.bin#2')
# VDC-0241
expected_top = {'/aliases', '/chosen', '/clocks', '/cpus', '/gpio-leds', '/memory@4,03700000', '/nor_mem@20000000',
                '/psci', '/shared_commem', '/snipcufs_rtos@0', '/soc', '/timer'}
assert set(TOP) == expected_top
add('VDC-0241', 'DTB 顶层节点', '吻合',
    f'根下 12 个顶层节点：{", ".join(sorted(x.lstrip("/") for x in TOP))}；另有根节点，共 13 个节点路径。7 版 DTB 同字节。',
    'work/upd_tools/out/v27_plain/05_program.bin#4（FDT 解析）')
# DTB 属性逐项
def prop_val(key):
    o, v = FDT_PROPS[key]
    return o, v


dtb_checks = [
    ('VDC-0252', '/chosen:bootargs', 0x5CC0, 157, b'rdinit=/sbin/finit root=/dev/mtdblock0 slram=slram0,0x4012A0000,+0x00400000,slram1,0x4016A0000,+0x02060000 rootwait nr_cpu=1 nokaslr loglevel=0 console=null\x00'),
    ('VDC-0253', '/chosen:stdout-path', 0x5D6C, 17, b'serial1:115200n8\x00'),
    ('VDC-0254', '/aliases:serial0', 0x5C68, 23, b'/soc/usio_uart@e700010\x00'),
    ('VDC-0255', '/aliases:serial1', 0x5C8C, 23, b'/soc/usio_uart@e700070\x00'),
    ('VDC-0272', '/soc/usio_uart@e700010:compatible', 0x23C4, 29, b'socionext,milbeaut-usio-uart\x00'),
    ('VDC-0273', '/soc/usio_uart@e700010:reg', 0x23F0, 16, b'\x00\x00\x00\x00\x0ep\x00\x10\x00\x00\x00\x00\x00\x00\x00\x10'),
    ('VDC-0274', '/soc/usio_uart@e700010:status', 0x2458, 5, b'okay\x00'),
]
for rid, key, off, ln, val in dtb_checks:
    o, v = prop_val(key)
    assert DTB[27][off:off + ln] == val and v == val and all(DTB[vv][off:off + ln] == val for vv in V), (key, v, val)
    add(rid, f'DTB {key}', '吻合',
        f'属性值在 0x{off:X} 起 {ln} B，逐字节与记录一致；7 版该属性区相同（DTB 整区同字节）。',
        'work/upd_tools/out/v27_plain/05_program.bin#4（FDT 解析）')
# VDC-0286
banners = [re.search(rb'Linux version [^\x00]+', KW[v]).group(0).decode('latin-1') for v in V]
ubvers = [UB[v][0x3ED1E:UB[v].index(0, 0x3ED1E)].decode('latin-1') for v in V]
assert len(set(banners)) == 5 and len({re.search(r'\(([^@]+)@', b).group(1) for b in banners}) == 4
assert all('2019.07-svn284200' in x for x in ubvers) and len(set(ubvers)) == 5
assert not any(s in DTB[27] for s in (b'<build-user>', b'<build-user>', b'<build-user>', b'Linux version', b'U-Boot'))
add('VDC-0286', '启动三联构建身份序列', '吻合',
    f'kernel 版本串 5 种（builder/日期组合）：V21/22 <build-user>→V23 <build-user>→V24–26 <build-user>→V27 v10.<build-user>，builder 名 4 种；U-Boot SVN 284200 恒定、仅 5 种日期时间；DTB/镜像内无 builder、Linux version、U-Boot 或年份串，故整段不变。',
    'work/upd_tools/out/v21..27_plain/05_program.bin#2/#3/#4')
# VDC-0288
add('VDC-0288', 'kernel 24 B 记录字段语义', '未决',
    f'已确认 24 B 记录为 {{u64 rodata 指针; u64 0x403; u64 rodata 指针}}，但连续结构实际覆盖 0xAE9D98–0xC1DEE0 共 52,579 条（原记 0xAE9E10–0xAEDBC1/约 658 条只是其 658 条切片）；第二字段与表用途仍未能结合消费者代码定名。',
    'work/upd_tools/out/v21..27_plain/05_program.bin#3 解压后 0xAE9D98–0xC1DEE0')
# VDC-0289
add('VDC-0289', 'U-Boot 入口字段区语义', '吻合',
    '首指令 b #0x28 跳过 0x4–0x27 的 NOP + 8×u32 字段区（0x180000、4、0x4AC00、0、0x4AC00、0、0x51208、0）；0x4AC00 与内嵌 FDT 偏移对应。字段具体用途仍未验证，结构核对成立。',
    'work/upd_tools/out/v21..27_plain/05_program.bin#2')
# VDC-0290
add('VDC-0290', 'U-Boot env 来源边界', '限定',
    '本表解析的是 309,248 B U-Boot 镜像内编译进的 default_environment（0x35058 起 2,018 B、32 条）；仅静态镜像证据。真机若存在保存 env（EEPROM/介质），需另读，本表不能外推其内容。',
    'work/upd_tools/out/v21..27_plain/05_program.bin#2')

# ================= VDD（27 条） =================
S_RF = 'work/alldiff/rootfs/v{21..27}_r{0,1}_x/* + v*.sqfs'
S_SEC = S_RF + '（安全敏感，仅静态存在性/元数据）'


def fsize(name, v):
    b = VDD_F[(name, v)]
    return None if b is None else (len(b), sha(b)[:16])


# VDD-0038
assert VDD_F[('make_cert_root', 21)] is None and fsize('make_cert_root', 22) == (1722, '8b6e862fc586b89b')
add('VDD-0038', 'V2.2 新增证书脚本(静态)', '限定',
    'V21 无该文件；V22 起 rootfs0:etc/init.d/make_cert_root 存在，1,722 B，SHA-256 8b6e862fc586b89b…。仅核文件存在性、尺寸、摘要与静态文本元数据；不执行脚本、不读取或展开任何密钥/证书内容。',
    S_SEC)
# VDD-0039
assert VDD_F[('lighttpd_ssl', 21)] is None and fsize('lighttpd_ssl', 22) == (12666, '82ab23d4240adbed')
add('VDD-0039', 'V2.2 新增 TLS 站点配置(静态)', '限定',
    'V21 无该文件；V22 rootfs0:etc/lighttpd_ssl.conf 12,666 B，SHA-256 82ab23d4240adbed…；静态文本含 ssl.use-sslv2/3 相关禁用项而尚无 use-tlsv1 项。仅静态元数据，未做握手/证书/密钥核验。',
    S_SEC)
# VDD-0043
a, b = VDD_F[('make_cert_server', 21)], VDD_F[('make_cert_server', 22)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (1633, 'ff59fd0a2ccd9baf', 2198, 'b5645d39ea1f05ba')
assert text_diff(a, b) == (25, 12)
add('VDD-0043', 'V2.2 证书签发脚本差分(静态)', '限定',
    'make_cert_server V21 1,633 B→V22 2,198 B（+565），摘要 ff59fd0a2ccd9baf→b5645d39ea1f05ba；文本行差 +25/−12，与记录一致。仅静态元数据，脚本未执行，不展开证书/密钥内容。',
    S_SEC)
# VDD-0044
a, b = VDD_F[('lighttpd', 21)], VDD_F[('lighttpd', 22)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (11746, '7cc8605b94ddc9e1', 11848, 'dfc3579aa5df03a2')
assert text_diff(a, b) == (6, 0) and b'OPTIONS' in b and b'deny-all' in b and b'OPTIONS' not in a
add('VDD-0044', 'V2.2 lighttpd 方法加固(静态)', '限定',
    'lighttpd.conf 11,746→11,848 B（+102），摘要 7cc8605b94ddc9e1→dfc3579aa5df03a2；文本 +6/−0，V22 新含 OPTIONS 与 deny-all 块。仅静态配置元数据，未发请求验证访问控制。',
    S_SEC)
# VDD-0045
a, b = VDD_F[('lighttpd_json', 21)], VDD_F[('lighttpd_json', 22)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (20641, '31cd0b6a893a7fdf', 23857, '5e1c37d0e3bdecda')
assert text_diff(a, b) == (107, 1) and len(R_ADD[22]) == 10
add('VDD-0045', 'V2.2 JSON/HTTPS 路由差分(静态)', '限定',
    f'lighttpd_json_ssl.conf 20,641→23,857 B（+3,216），摘要 31cd0b6a893a7fdf→5e1c37d0e3bdecda；文本 +107/−1。新增路由 10 条：7 条 /remote/* 与 3 条 /media/transfer/*（route 总数 32→42）。仅静态路由/配置元数据，不访问远程接口、不涉及认证绕过或证书/密钥内容。',
    S_SEC)
# VDD-0056
a, b = VDD_F[('echainiv', 21)], VDD_F[('echainiv', 22)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (6832, '263a332766400d7b', 6832, '5348ced13fa6f0a8')
assert bin_diff(a, b)[0] == 20
add('VDD-0056', 'V2.2 echainiv 构建重链接(静态)', '限定',
    'V21→V22 echainiv.ko 均 6,832 B，摘要 263a332766400d7b→5348ced13fa6f0a8；仅 20 B 不同（0x50–0x63 构建标识区），代码段/长度不变。仅静态 ELF 元数据，不分析或验证加密行为。',
    S_SEC)
# VDD-0074
for vv, exp in [(22, 'efcd547a23ecd179'), (23, 'd8b97277095343fd'), (24, 'deb3d4aa0456702b')]:
    assert fsize('p7s', vv)[0] == 1182
a, b = VDD_F[('p7s', 21)], VDD_F[('p7s', 22)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (1182, '8367d226f73bec30', 1182, 'efcd547a23ecd179')
assert bin_diff(a, b)[0] == 584
add('VDD-0074', 'V2.2 管制域库签名重签(静态)', '限定',
    'regulatory.db.p7s 1,182→1,182 B，摘要 8367d226f73bec30→efcd547a23ecd179；二进制 584 B 不同。原“正文 +23/−32 行”按文本/二进制切分均不稳定复现（实测 584 B 差异、文本切分为 +25/−36），对 DER/PKCS#7 不宜按行计。仅静态元数据，不解析签名/证书或密钥内容。',
    S_SEC)
# VDD-0076
assert b'start_ssl' in VDD_F[('psm', 22)] and b'make_cert_root' in VDD_F[('psm', 22)]
assert b'start_ssl' not in VDD_F[('psm', 21)] and b'make_cert_root' not in VDD_F[('psm', 21)]
assert VDD_F[('make_cert_root', 22)] is not None
add('VDD-0076', 'V2.2 证书链功能面(静态)', '限定',
    '静态核对：V22 起 make_cert_root 存在、make_cert_server 改为调用 RCA 路径（+25/−12），psm 由 V21 无 start_ssl/make_cert_root 字符串变为 V22 含二者（另含 make_cert_server）。仅文件/字符串与元数据，不执行签发、不读取证书或密钥，不判断 TLS 实际安全性。',
    S_SEC + ' + usr/pvc/bin/psm 字符串')
# VDD-0077
psm21, psm22 = len(VDD_F[('psm', 21)]), len(VDD_F[('psm', 22)])
assert psm22 - psm21 == 32968 and len(R_ADD[22]) == 10
for r in ('/remote/get-setting', '/remote/set-setting', '/remote/camctrl', '/media/transfer/count', '/media/transfer/info', '/media/transfer/notify'):
    assert r.encode() in VDD_F[('psm', 22)]
add('VDD-0077', 'V2.2 远程控制路由与 psm(静态)', '限定',
    f'psm 647,032→680,000 B（+32,968）；lighttpd_json_ssl.conf 路由 32→42，新增 /remote/{{get-setting,set-setting,get-state,camctrl,get-lvport,start-stream,stop-stream}} 与 /media/transfer/{{count,info,notify}}；psm 字符串含相应路径。仅静态路由/字符串元数据，不调用接口、不展开远程控制行为或利用。',
    S_SEC)
# VDD-0079
a, b = VDD_F[('lighttpd', 21)], VDD_F[('lighttpd', 22)]
assert text_diff(a, b) == (6, 0) and b'OPTIONS' in b and b'access.deny-all' in b
add('VDD-0079', 'V2.2 OPTIONS 拒绝块(静态)', '限定',
    'lighttpd.conf V21→V22 文本 +6/−0，新增请求方法 OPTIONS 的拒绝块（含 deny-all 与 url.access-deny）；仅静态配置核对，未发请求验证。',
    S_SEC)
# VDD-0080
a, b = VDD_F[('make_cert_server', 22)], VDD_F[('make_cert_server', 23)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (2198, 'b5645d39ea1f05ba', 2541, '8f9bf962c32f8c20')
assert text_diff(a, b) == (14, 0)
add('VDD-0080', 'V2.2→V2.3 证书脚本差分(静态)', '限定',
    'make_cert_server 2,198→2,541 B（+343），摘要 b5645d39ea1f05ba→8f9bf962c32f8c20；文本 +14/−0，与记录一致。仅静态元数据，不执行、不读取证书/密钥内容。',
    S_SEC)
# VDD-0081
a, b = VDD_F[('lighttpd_ssl', 22)], VDD_F[('lighttpd_ssl', 23)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (12666, '82ab23d4240adbed', 12644, '0934e4b212fb3ebe')
assert text_diff(a, b) == (3, 1) and b'ssl.use-tlsv1' in b and b'ssl.use-tlsv1.1' in b and b'ssl.use-tlsv1' not in a
add('VDD-0081', 'V2.2→V2.3 TLS 配置差分(静态)', '限定',
    'lighttpd_ssl.conf 12,666→12,644 B（−22），摘要 82ab23d4240adbed→0934e4b212fb3ebe；文本 +3/−1。V22 文本无 ssl.use-tlsv1，V23 起含 ssl.use-tlsv1 与 ssl.use-tlsv1.1。仅静态配置元数据，未做握手/协议测试或证书密钥检查。',
    S_SEC)
# VDD-0090
a, b = VDD_F[('echainiv', 22)], VDD_F[('echainiv', 23)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (6832, '5348ced13fa6f0a8', 6832, '76a3d24448be8404')
assert bin_diff(a, b)[0] == 20
add('VDD-0090', 'V2.2→V2.3 echainiv 重链接(静态)', '限定',
    'echainiv.ko 均 6,832 B，摘要 5348ced13fa6f0a8→76a3d24448be8404；20 B 不同（同为构建标识区）。仅静态 ELF 元数据，不分析加密实现。',
    S_SEC)
# VDD-0106
for vv, exp in [(22, 'efcd547a23ecd179'), (23, 'd8b97277095343fd')]:
    assert sha(VDD_F[('p7s', vv)])[:16] == exp
assert bin_diff(VDD_F[('p7s', 22)], VDD_F[('p7s', 23)])[0] == 807
add('VDD-0106', 'V2.2→V2.3 签名重签(静态)', '限定',
    'regulatory.db.p7s 均 1,182 B，摘要 efcd547a23ecd179→d8b97277095343fd；二进制 807 B 不同（DER 重签，非等长文本行差）。仅静态元数据，不解析签名/证书/密钥内容。',
    S_SEC)
# VDD-0108
s23 = VDD_F[('lighttpd_ssl', 23)].decode('latin-1')
assert 'ssl.use-tlsv1' in s23 and 'ssl.use-tlsv1.1' in s23
add('VDD-0108', 'V2.3 TLS1.0/1.1 禁用(静态)', '限定',
    'V23 lighttpd_ssl.conf 静态文本含 ssl.use-tlsv1 与 ssl.use-tlsv1.1 禁用项（V22 尚无），cipher-list 同步变化；仅静态配置元数据，未做 TLS 握手或协议有效性测试。',
    S_SEC)
# VDD-0109
a, b = VDD_F[('lighttpd_json', 23)], VDD_F[('lighttpd_json', 24)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (23857, '5e1c37d0e3bdecda', 27917, '0eb9a4eca680ef05')
assert text_diff(a, b) == (130, 0) and len(R_ADD[24]) == 13
add('VDD-0109', 'V2.3→V2.4 Flow 路由差分(静态)', '限定',
    f'lighttpd_json_ssl.conf 23,857→27,917 B（+4,060），摘要 5e1c37d0e3bdecda→0eb9a4eca680ef05；文本 +130/−0；新增 13 条 /flow/* fastcgi 路由（route 42→55）。仅静态路由/配置元数据，不调用接口或测试远程能力。',
    S_SEC)
# VDD-0118
a, b = VDD_F[('echainiv', 23)], VDD_F[('echainiv', 24)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (6832, '76a3d24448be8404', 6832, 'a9e34c51e4c28910')
add('VDD-0118', 'V2.3→V2.4 echainiv 重链接(静态)', '限定',
    'echainiv.ko 均 6,832 B，摘要 76a3d24448be8404→a9e34c51e4c28910；20 B 构建标识区变化。仅静态 ELF 元数据。',
    S_SEC)
# VDD-0133
assert bin_diff(VDD_F[('p7s', 23)], VDD_F[('p7s', 24)])[0] == 805
add('VDD-0133', 'V2.3→V2.4 签名重签(静态)', '限定',
    'regulatory.db.p7s 均 1,182 B，摘要 d8b97277095343fd→deb3d4aa0456702b；二进制 805 B 不同。仅静态元数据，不解析签名/证书/密钥内容。',
    S_SEC)
# VDD-0135
assert len(R_ADD[24]) == 13 and rf(24, 0, 'usr/pvc/lib/libparson.so') is not None
assert rf(23, 0, 'usr/pvc/lib/libparson.so') is None
add('VDD-0135', 'V2.4 Flow API 与 libparson(静态)', '限定',
    '静态核对：V24 lighttpd_json_ssl.conf +130 行、新增 13 条 /flow/* 路由（42→55）；rootfs0/rootfs1 新增 usr/pvc/lib/libparson.so；psm 内可见 json_* 符号/字符串（本轮统计到 15 处 json_* 字符串，原记 34 处符号未独立复核）。仅静态存在性/元数据，不调用接口、不验证 JSON 行为。',
    S_SEC + ' + manifest/rootfs 文件清单')
# VDD-0143
a, b = VDD_F[('shadow', 26)], VDD_F[('shadow', 27)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (518, '3702a6ba16490770', 518, 'a9f4e21649f7d447')
dates26 = {ln.split(':')[2] for ln in a.decode('latin-1').splitlines() if ln.count(':') >= 2}
dates27 = {ln.split(':')[2] for ln in b.decode('latin-1').splitlines() if ln.count(':') >= 2}
assert dates26 == {'19816'} and dates27 == {'20445'}
add('VDD-0143', 'V2.6→V2.7 shadow 日期字段(静态)', '限定',
    'etc/shadow 均 518 B，摘要 3702a6ba16490770→a9f4e21649f7d447；仅日期字段（第 3 列）19816→20445（20 行一致）。仅做摘要/尺寸/日期元数据核对，不读取或输出口令哈希内容，不做认证测试。',
    S_SEC + '（仅元数据）')
# VDD-0144
a, b = VDD_F[('lighttpd_json', 26)], VDD_F[('lighttpd_json', 27)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (27917, '0eb9a4eca680ef05', 28536, '16599999f67d51d6')
assert text_diff(a, b) == (20, 0) and len(R_ADD[27]) == 2
add('VDD-0144', 'V2.6→V2.7 JSON 路由差分(静态)', '限定',
    f'lighttpd_json_ssl.conf 27,917→28,536 B（+619），摘要 0eb9a4eca680ef05→16599999f67d51d6；文本 +20/−0；新增 /frame/start-edit、/frame/ctrl-edit（route 55→57）。仅静态路由/配置元数据，不调用接口。',
    S_SEC)
# VDD-0148
a, b = VDD_F[('pam_unix', 26)], VDD_F[('pam_unix', 27)]
assert (len(a), sha(a)[:16], len(b), sha(b)[:16]) == (43496, '257ee30b31c78799', 43496, 'e254dbd2273cccbf')
# 统计 lib/security 下 39 个普通文件全部变化
pam26 = {f.name for f in (ROOTFS / 'v26_r0_x/lib/security').iterdir() if f.is_file()}
pam27 = {f.name for f in (ROOTFS / 'v27_r0_x/lib/security').iterdir() if f.is_file()}
pam_chg = sum(1 for f in pam26 if (ROOTFS / f'v26_r0_x/lib/security/{f}').read_bytes() != (ROOTFS / f'v27_r0_x/lib/security/{f}').read_bytes())
assert len(pam26) == 39 and pam_chg == 39 and pam26 == pam27
add('VDD-0148', 'V2.6→V2.7 PAM 模块重建(静态)', '限定',
    'pam_unix.so 均 43,496 B，摘要 257ee30b31c78799→e254dbd2273cccbf；lib/security 下 39 个模块全部变化（等长，构建标识/重链接特征）。仅静态 ELF 元数据，不做认证/权限行为测试。',
    S_SEC)
# VDD-0165
assert bin_diff(VDD_F[('p7s', 26)], VDD_F[('p7s', 27)])[0] == 809
add('VDD-0165', 'V2.6→V2.7 签名重签(静态)', '限定',
    'regulatory.db.p7s 均 1,182 B，摘要 deb3d4aa0456702b→a75238949e104abc；二进制 809 B 不同（重签，签名时间随构建日）。仅静态元数据，不解析签名/证书/密钥内容。',
    S_SEC)
# VDD-0167
dates = (dates26, dates27)
bb26 = VDD_F[('busybox', 26)]
bb27 = VDD_F[('busybox', 27)]
assert b'BusyBox v1.27.2 (2024-04-03 09:34:40 UTC)' in bb26 and b'BusyBox v1.27.2 (2025-12-23 12:01:11 UTC)' in bb27
add('VDD-0167', 'V2.7 userland 重建日(静态)', '限定',
    '静态元数据：shadow 日期字段 19816→20445（2024-04-03→2025-12-23），BusyBox 版本串 (2024-04-03 09:34:40 UTC)→(2025-12-23 12:01:11 UTC)；V26/V27 busybox 均 562,096 B。仅静态构建日期/文件元数据，不推断二进制功能等价或运行状态。',
    S_SEC + ' + v{26,27}_r1_x/bin/busybox.nosuid')
# VDD-0168
ko_paths = {}
for v in (21, 23, 24, 27):
    hits = set()
    for rel in ('lib/modules/4.19.124/extra/sdd.ko', 'lib/modules/4.19.124/extra/iefwcpuiccdrv.ko'):
        b = VDD_F[('sdd' if 'sdd' in rel else 'iccdrv', v)]
        if b is None:
            b = rf(v, 0, rel)
        hits |= {m.decode('latin-1') for m in re.findall(rb'/home/[A-Za-z0-9_./-]{5,90}', b)}
    ko_paths[v] = sorted(hits)[0] if hits else None
assert '<build-user>' in ko_paths[21] and '<build-user>/linux_branch/MC8223_EU_SEC' in ko_paths[23]
assert '<build-user>' in ko_paths[24] and 'v10.<build-user>/linux_branch/Linux_MC8223' in ko_paths[27]
add('VDD-0168', 'V2.7 模块构建根变化', '吻合',
    f'ko 调试路径静态字符串：V21 /home/<build-user>/Linux_MC8223_FWUP_202410→V23 /home/<build-user>/linux_branch/MC8223_EU_SEC→V24 /home/<build-user>/dsc/MC8223_branch/MC8223X_Linux→V27 /home/v10.<build-user>/linux_branch/Linux_MC8223（sdd/iccdrv 一致）。仅调试字符串，不推断源码或运行差异。',
    'work/alldiff/rootfs/v{21,23,24,27}_r0_x/lib/modules/4.19.124/extra/{sdd,iefwcpuiccdrv}.ko')
# VDD-0169
assert VDD_F[('camfcgi', 26)] is not None and VDD_F[('camfcgi', 27)] is not None
assert b'/firmware/send' not in VDD_F[('camfcgi', 26)] and b'/firmware/send' in VDD_F[('camfcgi', 27)]
assert b'/frame/start-edit' in VDD_F[('psm', 27)] and b'/frame/start-edit' not in VDD_F[('psm', 26)]
add('VDD-0169', 'V2.7 新增 HTTP 入口(静态)', '限定',
    '静态核对：rootfs0:etc/www/cam.fcgi 在 V26 不含 /firmware/send、V27 含之（摘要 41874fd6fb17→be7d9d66228d）；psm 在 V27 新增 /frame/start-edit（V26 无）；lighttpd_json_ssl.conf 新增 2 条路由（55→57）。仅静态存在性/字符串/路由元数据，不访问远程接口、不展开固件传输或利用。',
    S_SEC + ' + etc/www/cam.fcgi / psm / lighttpd_json_ssl.conf')
# VDD-0174
tot = {v: (UQ[(v, 0)][0], UQ[(v, 1)][0]) for v in V}
assert all(UQ[(v, 0)][1] == 0 and UQ[(v, 1)][1] == 0 for v in V)
add('VDD-0174', 'rootfs SUID/SGID 静态审计', '限定',
    f'unsquashfs -ll 扫描 14 个卷：SUID/SGID 位均为 0；条目数 r0 为 {",".join(str(tot[v][0]) for v in V)}，r1 为 {",".join(str(tot[v][1]) for v in V)}（V27 为 899/474，与记录一致）。仅静态 mode 位统计，不构成运行期权限/提权/漏洞结论。',
    'work/alldiff/rootfs/v{21..27}_r{0,1}.sqfs（unsquashfs -ll）')

# ---------- 自检并写 version.csv ----------
assert set(RES) == set(GAP_BY), (set(GAP_BY) - set(RES), set(RES) - set(GAP_BY))
assert len(RES) == 130
order = [r['rid'] for r in GAP]
with (OUT / 'version.csv').open('w', encoding='utf-8', newline='') as f:
    w = csv.writer(f, lineterminator='\n')
    w.writerow(['rid', 'test', 'result', 'detail', 'source'])
    for rid in order:
        w.writerow(RES[rid])

from collections import Counter
cnt = Counter(v[2] for v in RES.values())
print('rows:', len(RES), dict(cnt))
for k in ('VDG', 'VDC', 'VDD'):
    c = Counter(RES[r['rid']][2] for r in GAP if r['rid'].startswith(k))
    print(k, len([r for r in GAP if r['rid'].startswith(k)]), dict(c))
print('wrote', OUT / 'version.csv', 'and 缺口清单.csv')
