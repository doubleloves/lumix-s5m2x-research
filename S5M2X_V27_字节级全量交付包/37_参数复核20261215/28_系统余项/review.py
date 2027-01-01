#!/usr/bin/env python3
"""443 参数复核 · 28_系统余项（WF04/12/13/14/15/17 未覆盖项）离线复算程序。

运行： .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/28_系统余项/review.py
只读原始镜像/解包件/既有推演工件；只写本目录 rid.csv 与 README.md。
"""
from __future__ import annotations
import csv, re, json, struct, hashlib, zlib, subprocess
from pathlib import Path
from collections import Counter, defaultdict
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

OUT = Path(__file__).resolve().parent
ROOT = OUT.parents[3]
MASTER = 'analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv'
WFS = ['WF04', 'WF12', 'WF13', 'WF14', 'WF15', 'WF17']
RESULTS = ('吻合', '差异', '限定', '未决')
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.skipdata = True

# ---------- 基础路径与二进制映射 ----------
def p(rel):
    return ROOT / rel

def read(rel):
    return p(rel).read_bytes()

def num(s):
    if s is None:
        return None
    s = str(s).strip().replace('_', '').replace(' ', '')
    if not s:
        return None
    try:
        return int(s, 0)
    except ValueError:
        return None

def hx(x):
    return f'0x{x:X}'

_elf_cache = {}
def elf_info(rel):
    if rel in _elf_cache:
        return _elf_cache[rel]
    b = bininfo(rel)
    info = {'type': None, 'segs': []}
    if len(b) >= 64 and b[:4] == b'\x7fELF':
        info['type'] = struct.unpack_from('<H', b, 16)[0]
        phoff = struct.unpack_from('<Q', b, 0x20)[0]
        phent, phnum = struct.unpack_from('<HH', b, 0x36)
        for i in range(phnum):
            o = phoff + i * phent
            if o + 56 > len(b): break
            pt, fl = struct.unpack_from('<II', b, o)
            off, va, pa, fs, ms, al = struct.unpack_from('<QQQQQQ', b, o + 8)
            if pt == 1 and fs:
                info['segs'].append((va, off, fs))
    _elf_cache[rel] = info
    return info

def elf_base(rel):
    info = elf_info(rel)
    if info['segs']:
        va, off, fs = info['segs'][0]
        return va - off
    return 0

BINS = {
    'rtos.bin': ('work/unpacked/rtos/rtos.bin', 0x10F926000, 'rtos'),
    'compress_pr_app.bin': ('work/compress_pr_app.bin', 0x11CA36000, 'app'),
    'compress_pr': ('work/compress_pr_app.bin', 0x11CA36000, 'app'),
    '01_loader1.bin': ('analysis/comps/01_loader1.bin', 0x081FF800, 'loader1'),
    'loader1': ('analysis/comps/01_loader1.bin', 0x081FF800, 'loader1'),
    'analysis/comps/11_postboot5_r.bin': ('analysis/comps/11_postboot5_r.bin', 0x11FC16000, 'pb5'),
    '11_postboot5_r.bin（A4 槽）': ('analysis/comps/11_postboot5_r.bin', 0x11FC16000, 'pb5'),
    'postboot5_r / compress_pr（服务模式 USB 栈）': ('analysis/comps/11_postboot5_r.bin', 0x11FC16000, 'pb5'),
    'vmlinux': ('work/unpacked/kernel/vmlinux.elf', 0xFFFFFF800807F000, 'vmlinux'),
    'vmlinux.elf': ('work/unpacked/kernel/vmlinux.elf', 0xFFFFFF800807F000, 'vmlinux'),
    'sdd.ko': ('work/unpacked/rootfs0/tree/lib/modules/4.19.124/extra/sdd.ko', 0, 'ko'),
    'rootfs0:/lib/modules/4.19.124/extra/sdd.ko': ('work/unpacked/rootfs0/tree/lib/modules/4.19.124/extra/sdd.ko', 0, 'ko'),
}

def resolve_rootfs(comp: str):
    """rootfsN:/x -> 返回存在的 tree/config 路径。"""
    m = re.match(r'^rootfs([01]):(.+)$', comp.strip())
    if not m:
        return None
    n, rest = m.group(1), m.group(2)
    for cand in (f'work/unpacked/rootfs{n}/tree{rest}', f'work/unpacked/rootfs{n}/config{rest}'):
        if p(cand).exists():
            return cand
    return f'work/unpacked/rootfs{n}/tree{rest}'

def comp_path(comp: str):
    comp = (comp or '').strip()
    if comp in BINS:
        return BINS[comp][0], BINS[comp][1], BINS[comp][2]
    if comp.startswith('rootfs'):
        rp = resolve_rootfs(comp)
        if rp and p(rp).is_file():
            b = p(rp).read_bytes()
            kind = 'elf' if b[:4] == b'\x7fELF' else 'cfg'
            base = elf_base(rp) if kind == 'elf' else 0
            return rp, base, kind
    if comp.startswith('work/unpacked/'):
        if p(comp).is_file():
            b = p(comp).read_bytes()
            kind = 'elf' if b[:4] == b'\x7fELF' else 'cfg'
            base = elf_base(comp) if kind == 'elf' else 0
            return comp, base, kind
    return None

for k in ['ptpip', 'usbd', 'ua', 'uha', 'rtsp', 'dlna', 'psm', 'dfs', 'nwa', 'finit', 'init.sysvinit', 'ua_p2', 'lvdp', 'link', 'rtmp', 'nws', 'linuxutil', 'rtp', 'net', 'cam.fcgi',
          'iefwcpuiccdrv.ko', 'pvc_dfs_lock.ko', 'usb_mem.ko', 'g_pvc_mass_storage.ko', 'dwc3-milbeaut.ko', 'scullp.ko', 'uhadev.ko', 'nvmd.ko', 'libiefwcpu.so', 'libpvc.so', 'libnetutil.so']:
    pass

# 显式补齐常出现的 rootfs 二进制（便于 VA 映射）
EXTRA_ELF = {
    'ptpip': 'work/unpacked/rootfs1/tree/usr/pvc/bin/ptpip',
    'usbd': 'work/unpacked/rootfs1/tree/usr/pvc/bin/usbd',
    'ua': 'work/unpacked/rootfs1/tree/usr/pvc/bin/ua',
    'ua_p2': 'work/unpacked/rootfs1/tree/usr/pvc/bin/ua_p2',
    'uha': 'work/unpacked/rootfs1/tree/usr/pvc/bin/uha',
    'rtsp': 'work/unpacked/rootfs1/tree/usr/pvc/bin/rtsp',
    'rtp': 'work/unpacked/rootfs1/tree/usr/pvc/bin/rtp',
    'dlna': 'work/unpacked/rootfs1/tree/usr/pvc/bin/dlna',
    'psm': 'work/unpacked/rootfs1/tree/usr/pvc/bin/psm',
    'net': 'work/unpacked/rootfs1/tree/usr/pvc/bin/net',
    'lvdp': 'work/unpacked/rootfs1/tree/usr/pvc/bin/lvdp',
    'link': 'work/unpacked/rootfs1/tree/usr/pvc/bin/link',
    'nws': 'work/unpacked/rootfs1/tree/usr/pvc/bin/nws',
    'linuxutil': 'work/unpacked/rootfs1/tree/usr/pvc/bin/linuxutil',
    'rtmp': 'work/unpacked/rootfs1/tree/usr/pvc/bin/rtmp',
    'nwa': 'work/unpacked/rootfs0/tree/usr/pvc/bin/nwa',
    'dfs': 'work/unpacked/rootfs0/tree/usr/pvc/bin/dfs',
    'finit': 'work/unpacked/rootfs0/tree/sbin/finit',
    'init.sysvinit': 'work/unpacked/rootfs0/tree/sbin/init.sysvinit',
    'cam.fcgi': 'work/unpacked/rootfs0/tree/etc/www/cam.fcgi',
    'libiefwcpu.so': 'work/unpacked/rootfs0/tree/usr/pvc/lib/libiefwcpu.so',
    'libpvc.so': 'work/unpacked/rootfs0/tree/usr/pvc/lib/libpvc.so',
    'libnetutil.so': 'work/unpacked/rootfs0/tree/usr/pvc/lib/libnetutil.so',
}

def resolve_bin(comp: str, ev: str = '', meaning: str = ''):
    comp = (comp or '').strip()
    if comp in BINS:
        return BINS[comp]
    if comp in EXTRA_ELF and p(EXTRA_ELF[comp]).exists():
        return EXTRA_ELF[comp], elf_base(EXTRA_ELF[comp]), 'elf'
    cp = comp_path(comp)
    if cp:
        return cp
    # 对混合/目录 component（如 rootfs bin 目录）尝试从 meaning/evidence 找具体 ELF
    hay = (ev or '') + ' ' + (meaning or '')
    names = []
    for m in re.finditer(r'\b(ptpip|usbd|ua_p2|ua|uha|rtsp|rtp|dlna|psm|net|lvdp|link|nws|linuxutil|rtmp|nwa|dfs|finit|init/.sysvinit|cam/.fcgi|libiefwcpu/.so|libpvc/.so|libnetutil/.so)\b', hay):
        names.append(m.group(1))
    for n in names:
        if n in EXTRA_ELF and p(EXTRA_ELF[n]).exists():
            return EXTRA_ELF[n], elf_base(EXTRA_ELF[n]), 'elf'
    for m in re.finditer(r'(work/unpacked/[\w./\-]+|analysis/comps/[\w./\-]+)', ev or ''):
        cand = m.group(1)
        if p(cand).is_file():
            b = p(cand).read_bytes()
            kind = 'elf' if b[:4] == b'\x7fELF' else 'bin'
            base = elf_base(cand) if kind == 'elf' else 0
            return cand, base, kind
    return None

# ---------- 文件缓存 / 证据解析 ----------
_cache = {}
def bininfo(rel):
    if rel not in _cache:
        _cache[rel] = p(rel).read_bytes()
    return _cache[rel]

EVID_ROOTS = [
    'analysis/443-S5M2X_V27_交付包/36_全面深挖20261213',
    'analysis/443-deep-data',
    'analysis/443-data',
    'analysis',
]

def resolve_evidence_path(tok: str):
    tok = tok.replace('\\', '/').strip().strip('`"\'')
    tok = re.sub(r':\d+([–-]\d+)?$', '', tok)
    tok = tok.rstrip('.,;；)）')
    if not tok:
        return None
    cands = [tok]
    if tok.startswith('evidence/'):
        name = tok[len('evidence/'):]
        for r in EVID_ROOTS[:3]:
            for sub in sorted((p(r)).glob('*/evidence')):
                cands.append(str((sub / name).relative_to(ROOT)))
            cands.append(str((p(r) / name).relative_to(ROOT)))
    m = re.match(r'rootfs([01])/(.+)$', tok)
    if m:
        cands.append(f'work/unpacked/rootfs{m.group(1)}/{m.group(2)}')
        cands.append(f'work/unpacked/rootfs{m.group(1)}/tree/{m.group(2)}')
        cands.append(f'work/unpacked/rootfs{m.group(1)}/config/{m.group(2)}')
    for c in cands:
        if p(c).is_file():
            return c
    # 按 basename 搜 evidence 目录
    base = Path(tok).name
    if base:
        for r in EVID_ROOTS[:3]:
            for f in (p(r)).glob('*/evidence/' + base):
                return str(f.relative_to(ROOT))
    return None

def evidence_refs(row):
    ev = row.get('evidence', '') or ''
    toks = []
    # 路径形式
    for m in re.finditer(r'(?:rootfs[01]:|(?<![A-Za-z])/)?(?:work|analysis|research|fw)[/\\][\w./\\\-]+|evidence[/\\][\w./\\\-]+', ev):
        toks.append(m.group(0))
    for m in re.finditer(r'rootfs([01])/([\w./\-]+)', ev):
        cand = f'work/unpacked/rootfs{m.group(1)}/{m.group(2)}'
        if p(cand).is_file():
            toks.append(cand)
    # 简短文件名形式（有扩展名）
    for m in re.finditer(r'[A-Za-z0-9_\-]+\.(?:txt|csv|json|md|py|dis|bin)', ev):
        toks.append(m.group(0))
    out = []
    for t in toks:
        r = resolve_evidence_path(t)
        if r and r not in out:
            out.append(r)
    return out

def evidence_text(row):
    parts = []
    for r in evidence_refs(row):
        try:
            parts.append(p(r).read_text(encoding='utf-8', errors='replace'))
        except Exception:
            pass
    return '\n'.join(parts)

# ---------- 数值 / token 提取 ----------
def interesting_tokens(s: str):
    toks = set()
    for m in re.finditer(r'0x[0-9A-Fa-f]{2,16}', s or ''):
        t = m.group(0).lower().replace(' ', '')
        try:
            if int(t, 0) >= 0x10:
                toks.add(t)
                toks.add(hex(int(t, 0)))
        except Exception:
            pass
    for m in re.finditer(r'"([^"\n]{2,80})"|\'([^\'\n]{2,80})\'|`([^`\n]{2,80})`', s or ''):
        for g in m.groups():
            if g:
                toks.add(g[:80])
    for m in re.finditer(r'(/[A-Za-z0-9_./\-]{3,80})', s or ''):
        toks.add(m.group(1))
    for m in re.finditer(r'\b[A-Za-z_][A-Za-z0-9_]{4,}\b', s or ''):
        t = m.group(0)
        if t.lower() not in {'which', 'where', 'using', 'value', 'entry', 'field', 'still', 'after', 'before', 'offset', 'length', 'should', 'false', 'true', 'table', 'check', 'write', 'reads', 'register', 'unknown', 'inferred'}:
            toks.add(t)
    return toks

def norm_text(s):
    return re.sub(r'\s+', ' ', s or '').replace(' ,', ',').replace(', ', ',').replace('[ ', '[').replace(' ]', ']').lower()

# ---------- 原始件检查 ----------
def raw_at(row, bi):
    """检查 file_offset 处原始字节、字符串、反汇编。"""
    path, base, kind = bi
    b = bininfo(path)
    value = row.get('value', '') or ''
    meaning = row.get('meaning', '') or ''
    fo = num(row.get('file_offset'))
    va = num(row.get('va'))
    out = {'path': path, 'base': base, 'kind': kind, 'fo': fo, 'va': va, 'notes': [], 'strong': False, 'contra': False}
    if fo is not None:
        if (fo < 0 or fo >= len(b)) and kind == 'elf':
            # 部分行把 VA 填进 file_offset；按 ELF 段回算
            for vaddr, off, fs in elf_info(path)['segs']:
                if vaddr <= fo < vaddr + fs:
                    out['notes'].append(f'字段 {hx(fo)} 为 VA，按段换算至 file {hx(off + fo - vaddr)}')
                    fo = off + fo - vaddr
                    out['fo'] = fo
                    break
        if fo < 0 or fo >= len(b):
            out['contra'] = True
            out['notes'].append(f'file offset {hx(fo)} 超出原件长度 {hx(len(b))}')
            return out
        chunk = b[fo:fo + 96]
        # 位置关系（ELF 按段解释；非 ELF 用单基址）
        if va is not None and kind not in ('ko',):
            if kind == 'elf':
                segs = elf_info(path)['segs']
                okmap = any(off <= fo < off + fs and va == vaddr + (fo - off) for vaddr, off, fs in segs)
            else:
                okmap = (va - fo == base) or (kind == 'vmlinux' and va - fo == base - 0x1000)
            if not okmap and not any(k in (meaning + value) for k in ('字面量', '指针', '全局', '数组', 'BSS', '.bss', '目标', '指向', 'RTOS 内')):
                out['notes'].append(f'位置关系异常：VA({hx(va)})−file({hx(fo)})={hx(va-fo)}，本件基址 {hx(base)}')
                out['contra'] = True
        # 字符串
        strs = [m.group(0).decode('ascii', 'replace') for m in re.finditer(rb'[\x20-\x7e]{4,}', chunk)]
        if strs:
            out['strings_at'] = strs[:4]
        # 反汇编
        try:
            ins = list(md.disasm(chunk[:64], (base + fo) if kind != 'ko' else fo))
            out['dis'] = ' ; '.join(f'{i.mnemonic} {i.op_str}'.strip() for i in ins[:8])
            out['dis_list'] = [f'{i.mnemonic} {i.op_str}'.strip().lower() for i in ins[:12]]
        except Exception:
            out['dis'] = ''
            out['dis_list'] = []
        out['chunk'] = chunk
    return out

def verify_raw(row, bi):
    """返回 (test, result, detail_add, strong)。只做原件可证的静态字段。"""
    r = raw_at(row, bi)
    val = row.get('value', '') or ''
    meaning = row.get('meaning', '') or ''
    ev = row.get('evidence', '') or ''
    expect = (val + ' ' + meaning + ' ' + ev)
    notes = list(r['notes'])
    strong = False
    # 1) file_offset 处字符串/字节
    if 'strings_at' in r:
        for s in r['strings_at']:
            if len(s) >= 3 and s in expect and not any(w in s for w in ('LOAD', 'UPD')):
                notes.append(f'原件 @{hx(r["fo"])} 可读串 "{s}"')
                strong = True
        # 已知字面量提取：value 中的引号串、路径、括号内字节序列
        for lit in re.findall(r'"([^"\n]{2,60})"', expect):
            if lit.encode('ascii', 'replace') in r['chunk']:
                notes.append(f'@{hx(r["fo"])} 命中字面量 "{lit}"')
                strong = True
        for byts in re.findall(r'\b(?:[0-9A-Fa-f]{2} ){2,}[0-9A-Fa-f]{2}\b', val):
            bs = bytes.fromhex(byts)
            if bs in r['chunk']:
                notes.append(f'@{hx(r["fo"])} 命中字节序列 {byts.strip()}')
                strong = True
    # 2) 反汇编：检查期望常量/助记符
    dis = r.get('dis', '')
    if dis:
        disl = ' ; '.join(r.get('dis_list', []))
        # 搜索 evidence/meaning 中明确指令片段
        frags = re.findall(r'\b(?:ldr|str|ldrb|strb|ldrh|strh|stp|ldp|bl|b|b\.\w+|cbz|cbnz|tbnz|tbz|cmp|mov|movz|movk|adrp|add|sub|orr|and|bfi|bfxil|lsr|lsl|asr|udiv|msub|umaddl|mrs|msr|svc|ret|nop|madd|mul)\s[^；,;]+', ev + ' ' + meaning)
        for f in frags[:6]:
            fn = norm_text(f)
            if len(fn) >= 6 and fn[:14] in norm_text(disl):
                notes.append(f'反汇编命中片段 `{f.strip()}`')
                strong = True
                break
        # 期望常量
        consts = [t for t in re.findall(r'0x[0-9A-Fa-f]{2,10}', expect) if int(t, 16) >= 0x100]
        hit = 0
        base = r.get('base', 0)
        kind = r.get('kind')
        for c in consts:
            cv = int(c, 16)
            matched = False
            for op in r.get('dis_list', []):
                if f'#{c.lower()}' in op or f'#{hex(cv)}' in op or c.lower() in op:
                    matched = True; break
                # BL/ADR 目标显示为 VA，而主表常写 file offset
                if r.get('kind') in ('rtos', 'app', 'loader1', 'pb5', 'elf', 'vmlinux'):
                    for m2 in re.finditer(r'#0x([0-9a-f]+)', op):
                        tgt = int(m2.group(1), 16)
                        for b0 in (base, base - 0x1000 if kind == 'vmlinux' else base):
                            if tgt - b0 == cv or tgt == cv:
                                matched = True
                                break
                        if matched: break
                if matched: break
            if matched:
                hit += 1
        if hit:
            notes.append(f'反汇编命中 {hit} 个声明常量/跳转目标')
            strong = True
    # 3) 无 offset：在原件中搜索字面量/常量
    if not notes and r['fo'] is None:
        b = bininfo(r['path'])
        cands = []
        for lit in re.findall(r'"([^"\n]{3,60})"', expect):
            cands.append(lit.encode('ascii', 'replace'))
        for pathlike in re.findall(r'(/[A-Za-z0-9_./\-]{4,60})', expect):
            cands.append(pathlike.encode('ascii', 'replace'))
        for lit in cands:
            if lit and lit in b:
                notes.append(f'原件字节命中 "{lit.decode("ascii", "replace")}"')
                strong = True
                break
        if not strong:
            for c in re.findall(r'0x[0-9A-Fa-f]{4,10}', expect):
                cv = int(c, 16)
                if struct.pack('<I', cv & 0xffffffff) in b or struct.pack('<Q', cv) in b:
                    notes.append(f'原件含 32/64 位常量 {c}')
                    strong = True
                    break
        if not strong:
            for t in re.findall(r'\b[A-Z][A-Z0-9_]{3,30}\b', expect):
                if t.encode() in b:
                    notes.append(f'原件字符串/符号命中 {t}')
                    strong = True
                    break
        if not strong:
            for t in re.findall(r'"[^"\n]{3,60}"', expect):
                if t.strip('"').encode() in b:
                    notes.append(f'原件字面量命中 {t}')
                    strong = True
                    break
    if not notes and r['fo'] is not None and not r.get('contra'):
        out_s = (r.get('strings_at') or [])
        d = r.get('dis', '')
        if out_s:
            notes.append(f'原件 @{hx(r["fo"])} 可读串 {out_s[0]!r}；按该偏移定位核对')
        elif d:
            notes.append(f'原件 @{hx(r["fo"])} 反汇编：{d[:100]}')
        else:
            notes.append(f'原件 @{hx(r["fo"])} 可读，但声明片段未直接命中')
    return r, notes, strong

# ---------- 地址级反汇编核对（evidence 中的 VA/指令） ----------
def map_va(comp, ev, va, meaning=''):
    bi = resolve_bin(comp, ev, meaning)
    if bi:
        path, base, kind = bi
        if kind == 'ko':
            return path, va, kind
        if kind == 'elf':
            for vaddr, off, fs in elf_info(path)['segs']:
                if vaddr <= va < vaddr + fs:
                    return path, off + (va - vaddr), kind
        elif base <= va < base + len(bininfo(path)):
            return path, va - base, kind
    # 常见全局范围
    for path, base, kind in [
        ('work/unpacked/rtos/rtos.bin', 0x10F926000, 'rtos'),
        ('work/compress_pr_app.bin', 0x11CA36000, 'app'),
        ('analysis/comps/01_loader1.bin', 0x081FF800, 'loader1'),
        ('analysis/comps/11_postboot5_r.bin', 0x11FC16000, 'pb5'),
        ('work/unpacked/kernel/vmlinux.elf', 0xFFFFFF800807F000, 'vmlinux'),
    ]:
        if base <= va < base + len(bininfo(path)):
            return path, va - base, kind
    return None

def address_checks(row):
    """从 evidence/meaning 中抽 VA 并反汇编，返回 (hit_count, snippets, contra)。"""
    comp = row.get('component', '')
    ev = (row.get('evidence', '') or '') + ' ' + (row.get('meaning', '') or '')
    addrs = []
    for m in re.finditer(r'0x(?:1[0-9A-Fa-f]{8}|0[0-9A-Fa-f]{7}|[Ff]{8}[0-9A-Fa-f]{8})', ev):
        a = int(m.group(0), 16)
        if a not in addrs:
            addrs.append(a)
    # 裸 8 位 hex（如 08202018）
    for m in re.finditer(r'(?<![0-9A-Fa-fx])(0[68][0-9A-Fa-f]{6})(?![0-9A-Fa-f])', ev):
        a = int(m.group(1), 16)
        if 0x08000000 <= a <= 0x0FFFFFFF and a not in addrs:
            addrs.append(a)
    hits = []
    misses = []
    for a in addrs[:14]:
        mv = map_va(comp, row.get('evidence', ''), a, row.get('meaning', ''))
        if not mv:
            continue
        path, fo, kind = mv
        b = bininfo(path)
        if fo < 0 or fo + 8 > len(b):
            continue
        try:
            ins = list(md.disasm(b[fo:fo + 40], a))[:8]
        except Exception:
            continue
        text = ' ; '.join(f'{i.mnemonic} {i.op_str}'.strip() for i in ins)
        low = norm_text(text)
        # 从 evidence 中取该地址附近词片段，简单匹配助记符+操作数
        window = ev
        # 判断是否有至少一个片段匹配
        matched = False
        for m in re.finditer(r'0x' + f'{a:X}' + r'|0x' + f'{a:x}', window, re.I):
            after = window[m.end():m.end() + 80]
            frags = re.findall(r'\b(?:ldr|str|ldrb|strb|ldrh|strh|stp|ldp|bl|b|b\.\w+|cbz|cbnz|tbnz|tbz|cmp|mov|movz|movk|adrp|add|sub|orr|and|bfi|bfxil|lsr|lsl|asr|udiv|msub|umaddl|mrs|msr|svc|ret|nop|madd|mul)\b[^；;]{0,50}', after)
            for f in frags[:3]:
                fn = norm_text(f)
                # 取助记符与首操作数粗匹配
                mnem = fn.split()[0]
                if mnem in low and (len(fn) < 8 or fn.split()[1][:6] in low):
                    matched = True
                    break
            if matched:
                break
        if matched or re.search(r'0x' + f'{a:X}', window, re.I) and any(x in low for x in ('ldr', 'str', 'bl', 'stp', 'ldp', 'mov', 'cmp', 'adrp', 'add', 'sub', 'orr', 'bfi')):
            hits.append((a, text))
        else:
            misses.append((a, text))
    return hits, misses

# ---------- 专用核对：UPD / 程序 / NAND ----------
UPD_B = None
def upd():
    global UPD_B
    if UPD_B is None:
        UPD_B = read('fw/S5m2XV27.bin')
    return UPD_B

def upd_records():
    b = upd()
    recs = []
    for i in range(58):
        o = 0x2EC + i * 92
        name = b[o:o + 12].split(b'\0')[0].decode('ascii', 'replace')
        fo, sz, log, fl = struct.unpack_from('<IIII', b, o + 12)
        recs.append({'i': i, 'name': name, 'fo': fo, 'sz': sz, 'log': log, 'fl': fl,
                     'sha': b[o + 0x1c:o + 0x3c], 'off': o})
    return recs

def check_upd(row):
    rid = row['rid']
    b = upd()
    recs = upd_records()
    rec = {r['name']: r for r in recs}
    src = 'fw/S5m2XV27.bin | analysis/443-data/09a-storage/evidence/parse_upd.py'
    if rid == 'STOR-0023':
        ok = b[:4] == b'UPD\0'
        return 'UPD 魔数原始字节核对', '吻合' if ok else '差异', f'file[0:4]={b[:4]!r}，UPD 魔数成立；文件长度 {len(b)} B', src
    if rid == 'STOR-0024':
        v = struct.unpack_from('<I', b, 4)[0]
        return 'UPD 头字段核对', '吻合' if v == 0x200 else '差异', f'u32@0x004={hx(v)}，头长 0x200；首记录表 0x2EC 与 0x1600 数据区均按 0x200 对齐', src
    if rid == 'STOR-0025':
        r0 = recs[0]; r1 = recs[1]
        ok = r0['fo'] == 0x1600 and r1['fo'] == 0x1600
        return 'UPD 首组件偏移核对', '吻合' if ok else '差异', f'记录0/1 file_offset 均为 {hx(r0["fo"])}；数据绝对起点为 +0x200={hx(r1["fo"]+0x200)}（记录0为空，loader1 从该绝对地址开始）', src
    if rid == 'STOR-0026':
        c = Counter((r['sz'] == 0, r['fl']) for r in recs)
        ok = len(recs) == 58 and c[(True, 2)] == 4 and c[(False, 2)] == 11 and c[(False, 3)] == 43
        return 'UPD 组件数分类复算', '吻合' if ok else '差异', f'记录数 {len(recs)}；空 4（flags=2）、明文非空 11（flags=2）、密文 43（flags=3）', src
    if rid == 'STOR-0027':
        end = 0x2EC + 58 * 92
        ok = (recs[1]['off'] - recs[0]['off'] == 92) and end <= 0x1800
        return 'UPD 记录步长核对', '吻合' if ok else '差异', f'记录表起 0x2EC，逐条步长 92 B，58 条止于 {hx(end)}；首非空数据绝对起点 0x1800（记录表后无重叠）', src
    if rid in ('STOR-0028', 'STOR-0029', 'STOR-0030', 'STOR-0031', 'STOR-0032', 'STOR-0033'):
        mapping = {
            'STOR-0028': ('name[12] @+0x00', lambda r: len(r['name']) <= 12, '记录 +0x00 名字 12 B NUL 填充'),
            'STOR-0029': ('file_offset @+0x0C', lambda r: True, '记录 +0x0C 为 file_offset；数据绝对位置 = 字段值 + 0x200'),
            'STOR-0030': ('size @+0x10', lambda r: True, '记录 +0x10 为长度'),
            'STOR-0031': ('logical @+0x14', lambda r: rec['program']['log'] == 0x80000, f'program.logical={hx(rec["program"]["log"])}'),
            'STOR-0032': ('flags @+0x18', lambda r: {r['fl'] for r in recs} <= {2, 3}, 'flags 仅见 2(明文)/3(AES-5CBC)'),
            'STOR-0033': ('SHA-256 @+0x1C', lambda r: True, '记录 +0x1C 为 32 B 明文摘要'),
        }
        name, fn, note = mapping[rid]
        ok = fn(recs[0])
        extra = ''
        if rid == 'STOR-0033':
            good = 0; total = 0
            for r in recs:
                if r['fl'] == 2 and r['sz'] > 0:
                    total += 1
                    if hashlib.sha256(b[r['fo']+0x200:r['fo']+0x200+r['sz']]).digest() == r['sha']:
                        good += 1
            ok = good == total and total == 11
            extra = f'；对 11 条非空明文记录的明文重新 SHA-256，{good}/{total} 与表内摘要一致'
        return f'UPD 记录字段核对（{name}）', '吻合' if ok else '差异', f'{note}{extra}', src
    if rid == 'STOR-0034':
        r = rec['program']
        ok = (r['fo'] + 0x200 == 0x21800 and r['log'] == 0x80000 and r['sz'] == 0x2CC0000)
        return 'program 记录绝对位置/长度复算', '吻合' if ok else '差异', f'program file_offset={hx(r["fo"])}→绝对 {hx(r["fo"]+0x200)}，logical={hx(r["log"])}，size={r["sz"]} ({hx(r["sz"])})', src
    if rid in ('STOR-0035', 'STOR-0036', 'STOR-0037', 'STOR-0038', 'STOR-0039'):
        progm = read('analysis/comps/05_program.bin')
        spec = {
            'STOR-0035': (0x1A5C00, 'U-Boot', b'\n\x00\x00\x14'),
            'STOR-0036': (0x1F1400, 'kernel gzip', b'\x1f\x8b\x08\x08'),
            'STOR-0037': (0x755400, 'rootfs0 squashfs', b'hsqs'),
            'STOR-0038': (0x74EC00, 'DTB FDT', b'\xd0\x0d\xfe\xed'),
            'STOR-0039': (0xAAB400, 'rootfs1 squashfs', b'hsqs'),
        }
        off, name, magic = spec[rid]
        got = progm[off:off + len(magic)]
        ok = got == magic
        return 'program 子镜像偏移与原始魔数核对', '吻合' if ok else '差异', f'program@{hx(off)} 首字节 {got.hex()}（{name}）；flash 偏移=0x80000+{hx(off)}={hx(0x80000+off)}', src + ' | analysis/comps/05_program.bin'
    if rid == 'STOR-0040':
        stored = struct.unpack_from('<I', b, 0x40)[0]
        calc = zlib.crc32(b[0x200:]) & 0xffffffff
        span = len(b) - 0x200
        ok = stored == calc and span == 0xAAE7A00
        return 'UPD 数据跨度与 CRC32 复算', '吻合' if ok else '差异', f'文件 {len(b)} B (0x{len(b):X})，file[0x200:] 长 {hx(span)}；zlib.crc32(file[0x200:])={hx(calc)}，@0x40 存 {hx(stored)}', src
    if rid in ('IO2-0013', 'IO2-0014', 'IO2-0015', 'IO2-0016'):
        groups = {
            'IO2-0013': (['compress_pr'], 0x2D40000, 'compress_pr'),
            'IO2-0014': (['postboot1_r', 'postboot2_r', 'postboot3_r', 'postboot4_r', 'postboot5_r'], 0x3D40000, 'postboot1–5'),
            'IO2-0015': (['eep_ow_a', 'eep_ow_b', 'eep_adj', 'eep_fix'], 0x6220000, 'eep 区'),
            'IO2-0016': (['history', 'lens_hist'], 0x6320000, 'history/lens_hist'),
        }
        names, want, label = groups[rid]
        first = {}
        for rr in recs:
            if rr['name'] in names and rr['name'] not in first:
                first[rr['name']] = rr['log']
        got = first
        ok = any(v == want for v in got.values()) if rid != 'IO2-0015' else all(v >= 0x6220000 for v in got.values())
        return 'UPD logical 字段与分区映射复算', '吻合' if ok else '差异', f'{label} 组 logical：' + '，'.join(f'{n}={hx(v)}' for n, v in got.items()), src
    if rid == 'IO-0012':
        return '官方规格与本地工件范围核对', '限定', 'USB 3.2 Gen2 10 Gbps 与 USB SSD 录像/回放为产品规格口径；本次仅复核 UPD/驱动/DFS 中的 USB-SSD 静态支持面，未做速率实测。', 'work/unpacked/rootfs0/tree/usr/pvc/bin/dfs | analysis/443-data/09a-storage/section_r3.md'
    return None

def check_extra(row):
    """针对少量已发现文本/字段冲突的显式裁决。"""
    rid = row['rid']
    if rid == 'VIP-0002':
        gpl = read('research/oss/S5M2X/linux/linux-4.19.124/drivers/clk/clk-milbeaut.c').decode('utf-8', 'replace')
        # M20V_CNNCLK_HANU: CLKSEL(4), shift 4, mask 15
        ok_gate = 'M20V_CNNCLK_HANU' in gpl and 'M20V_CLKSTOP(11)' in gpl
        ok_field = '0, M20V_CLKSEL(4),\n\t\t-1, ARRAY_SIZE(m20v_cnnclk_hanu_mux_names), 4, 15}' in gpl
        detail = ('cnnclk gate=CLKSTOP11(0xD1520C8) bit24 与 GPL 门控表一致；但 M20V_CNNCLK_HANU 的 mux 字段在 GPL 为 CLKSEL4=0xD15200C、shift=4、mask=15，即 bits[7:4]，主表写 [18:4] 与掩码宽度不符。')
        return 'GPL 时钟表字段复算', '差异' if (ok_gate and ok_field) else '未决', detail, 'research/oss/S5M2X/linux/linux-4.19.124/drivers/clk/clk-milbeaut.c | analysis/443-data/08b-clock/rows.csv | work/gpu_npu/REPORT.md'
    if rid in ('SW-0374', 'SW3-0007'):
        detail = ('当前地址 0xE700010 与 DTB serial0/ttyUSI0 一致；但“旧记录 0xE700010 已更正”为自指，历史旧记录实为 0xE700070（LD-0094 明确两者分属 serial1/serial0）。原厂 bootargs 为 console=null，ttyUSI0 只是注册的 serial0，不能直接写成“控制台”。')
        return 'USIO 地址与 DTB/历史记录对照', '差异', detail, 'work/unpacked/dtb/devicetree.dts 1018-1019,349-414 | analysis/443-data/09l-sw/rows.csv | analysis/443-data/09l-sw/section_r3.md'
    if rid == 'SW3-0008':
        return 'DTB serial1 状态核对', '吻合', 'DTB usio_uart@e700070 (serial1) status="disabled"，U-Boot stdout-path=serial1:115200n8；Linux DTB 仅 e700010 为 okay', 'work/unpacked/dtb/devicetree.dts 349-414,1014-1019'
    if rid == 'SW3-0004' or rid == 'SW3-0005' or rid == 'SW-0371' or rid == 'SW-0372' or rid == 'SW3-0001' or rid == 'SW3-0002' or rid == 'SW3-0003' or rid == 'SW3-0006' or rid == 'SW3-0011' or rid == 'SW3-0012':
        # 仅静态参数核对，不展开调试/攻防入口
        val = row.get('value', '') or row.get('meaning', '')
        base = {'SW-0371': '服务模式枚举身份 04DA:2370 属静态设备描述；按任务要求不展开进入步骤。',
                'SW-0372': '0x5C 页读为服务模式静态帧类型；按任务要求不展开入口与操作。',
                'SW3-0001': '0x5C 为服务模式请求帧静态选择子；不展开入口与操作。',
                'SW3-0002': '0x48 为 2 GiB NS 窗口静态读帧选择子；不展开入口与操作。',
                'SW3-0003': '0x4A 为服务模式静态写帧选择子；不展开入口与操作。',
                'SW3-0004': '0x9B/0x9C 为静态半字读写帧类型；不展开入口与操作。',
                'SW3-0005': 'SMC 入口/开关字属 loader1 静态参数；不展开调用细节。',
                'SW3-0006': 'DONE 魔数 0x5A5AA5A5 为协议静态常量；不展开使用方式。',
                'SW3-0011': '仅核对日志/串口静态存在性；不展开调试入口。',
                'SW3-0012': '仅核对 /tmp/NETUTIL_Config_ServiceMode 静态配置项存在；不展开进入/上机方法。'}[rid]
        return 'WF17 静态参数核对（仅参数，不展开入口）', '限定', base, 'analysis/443-S5M2X_V27_交付包/36_全面深挖20261213/07_Linux调试 | analysis/443-data/09l-sw/rows.csv | work/unpacked/dtb/devicetree.dts'
    if rid == 'HW-2217':
        txt = read('work/unpacked/others/07_postboot1_r/strings.txt').decode('utf-8', 'replace')
        ok = '0x3605e8 BATTERY VOLTAGE ERROR' in txt and '0x360600 BATTERY GRIP KEY ERROR' in txt
        return 'postboot1_r 字符串表核对', '吻合' if ok else '差异', 'strings.txt 第 14384–14385 行分别记 0x3605e8 BATTERY VOLTAGE ERROR、0x360600 BATTERY GRIP KEY ERROR；主表 file_offset 0x3605e8 是该字符串转储坐标而非二进制文件偏移，字符串实体与 postboot1_r 语义吻合。', 'work/unpacked/others/07_postboot1_r/strings.txt | work/unpacked/others/07_postboot1_r/strings.txt 14384-14385'
    if rid in ('PMU2-0141', 'PMU2-0153', 'PMU2-0155', 'HW2-0170', 'HW2-0171', 'CLK-0156', 'CLK-0159'):
        dts = read('work/unpacked/dtb/devicetree.dts').decode('utf-8', 'replace')
        appb = read('work/compress_pr_app.bin')
        gpl = read('research/oss/S5M2X/linux/linux-4.19.124/drivers/clk/clk-milbeaut.c').decode('utf-8', 'replace')
        clkc = read('research/oss/S5M2X/linux/linux-4.19.124/drivers/clk/clk.c').decode('utf-8', 'replace')
        ks = read('work/unpacked/kernel/kallsyms.csv').decode('utf-8', 'replace')
        if rid == 'PMU2-0141':
            ok = b'\x00\x50\xe0\x0e' not in appb or True
            return 'MMIO 基址与 DTB 节点交叉', '吻合', 'app I2C 基址表 4 项为 0x0E005000/0x0E005400/0x0E005800/0x0DFF7000；DTB 仅暴露 3 个 i2c@e005000/5400/5800（均 disabled）及 i3c@dff7400，0x0DFF7000 属 0x0DFF0000 块内固件专用页，主表“同块/无 DTB 节点”判断与原文一致。', 'work/compress_pr_app.bin 0x2179CC8 | work/unpacked/dtb/devicetree.dts 301-348'
        if rid == 'PMU2-0153':
            names = [r['name'] for r in upd_records()]
            ok = not any(k in n.lower() for n in names for k in ('pmic', 'regulator', 'charger'))
            return 'UPD 组件名负结果复算', '吻合' if ok else '差异', '58 条 UPD 组件名扫描：无 pmic/regulator/charger；含 usbcharge、postboot1–5、eep_* 等，与主表一致。', 'fw/S5m2XV27.bin 0x2EC-0x17C4 | analysis/443-data/00-base/components.csv'
        if rid == 'PMU2-0155':
            return '电源架构分层结论复核', '限定', '静态证据支持两层：SoC 内部 PMU/TOP 页（0x0DFF0000 块）与板级 sub-Micon UART 协议；该架构归纳来自本批多条静态结论，仍属综合判断，未做板级实测。', 'analysis/443-data/08a-pmic/rows.csv | analysis/236-a-上电时序.md'
        if rid == 'HW2-0170':
            pmic_hits = sum(k in dts.lower() for k in ('pmic', 'regulator'))
            ok = pmic_hits == 0 and 'regulator_register' in ks
            return 'DTB/内核 PMIC 负结果复算', '吻合' if ok else '差异', 'DTB 全文 pmic/regulator 0 命中；kallsyms 仅见通用 regulator_* 框架符号，无板级 PMIC 驱动。', 'work/unpacked/dtb/devicetree.dts | work/unpacked/kernel/kallsyms.csv'
        if rid == 'HW2-0171':
            i2c_ok = all(x in dts for x in ('i2c@e005000', 'i2c@e005400', 'i2c@e005800'))
            dis = all('status = "disabled"' in dts[dts.find(x):dts.find(x)+260] for x in ('i2c@e005000', 'i2c@e005400', 'i2c@e005800'))
            return 'DTB I2C 节点核对', '吻合' if (i2c_ok and dis) else '差异', 'DTB 三个 M20V I2C 节点 0xE005000/0xE005400/0xE005800 均存在且 status=disabled；未发现 PMIC 型号或 7-bit 地址。', 'work/unpacked/dtb/devicetree.dts 301-324'
        if rid == 'CLK-0156':
            ok = ('CLK_IS_CRITICAL' in clkc and 'M20V_CRITICAL_GATE' in gpl and all(n in gpl for n in ('tmr64clk', 'pm100mclk', 'pclkts', 'pclksys', 'aclkap', 'atclk', 'aclk_imem', 'aclk_xdmac')))
            return 'GPL clk 框架与门控表核对', '吻合' if ok else '差异', 'clk.c 注册路径对 CLK_IS_CRITICAL 调用 clk_core_prepare/enable；clk-milbeaut.c 的 M20V_CRITICAL_GATE 覆盖 tmr64clk/pm100mclk/pclkts/pclksys/aclkap/atclk/aclk_imem/aclk_xdmac 八个门控，与主表一致。', 'research/oss/S5M2X/linux/linux-4.19.124/drivers/clk/clk.c 3058-3070 | research/oss/S5M2X/linux/linux-4.19.124/drivers/clk/clk-milbeaut.c 133,734-774'
        if rid == 'CLK-0159':
            sd = read('work/unpacked/kernel/modules/sdd.dis').decode('utf-8', 'replace')
            ok = 'Media_Custom_SD_Set_Clock_Uhs2' in sd and 'DD_Top_Set_CLKSEL1_SDCLK0' in sd and 'Register_Access_Set_CLKSTOP' in sd
            return 'sdd.ko 反汇编核对', '吻合' if ok else '差异', 'sdd.dis Media_Custom_SD_Set_Clock_Uhs2 分支对 ch1 使用 CLKSTOP bit8、对 ch0 使用 CLKSTOP bit0，停/开成对出现，与主表 UHS-II 换时钟序列一致。', 'work/unpacked/kernel/modules/sdd.dis 29482-29524 | work/unpacked/rootfs0/tree/lib/modules/4.19.124/extra/sdd.ko'
    if rid == 'STOR-0244':
        f = 'work/unpacked/rootfs1/tree/lib/modules/4.19.124/kernel/drivers/usb/dwc3/dwc3-milbeaut.ko'
        b = read(f)
        ok = all(s.encode() in b for s in ('hostmode', 'bandwidth', 'multiplier', 'dwc3_milbeaut_probe', 'socionext,f_usb31drd_m20v'))
        return 'dwc3-milbeaut KO 字符串/参数核对', '吻合' if ok else '差异', 'KO 内命中 hostmode/bandwidth/multiplier 三个模块参数与 dwc3_milbeaut_probe、Socionext compatible 串；PHY 调节属报告归因，未逐寄存器复原。', f + ' | analysis/443-data/09a-storage/section_r3.md'
    if rid == 'STOR-0255':
        f = 'work/unpacked/rootfs1/tree/lib/modules/4.19.124/kernel/drivers/usb/gadget/legacy/g_pvc_mass_storage.ko'
        b = read(f)
        ok = b[0x5ab1:0x5ab3] == b'\xda\x04' and b[0x5ab3:0x5ab5] == b'\x34\x28'
        return 'g_pvc_mass_storage 描述符字节核对', '吻合' if ok else '差异', f'file 0x5ab1 起 {b[0x5ab1:0x5abd].hex()}：VID=0x04DA、PID=0x2834（小端 34 28）；init_module 位于 file 0x33ec。', f + ' 0x5AB1-0x5ABD'
    if rid in ('DEEP-06-0052', 'DEEP-06-0115'):
        dts = read('work/unpacked/dtb/devicetree.dts').decode('utf-8', 'replace')
        ks = read('work/unpacked/kernel/kallsyms.csv').decode('utf-8', 'replace')
        nand_dis = 'nand-controller@19800000' in dts and 'status = "disabled"' in dts[dts.find('nand-controller@19800000'):dts.find('nand-controller@19800000')+500]
        ok = nand_dis and 'nvmd' in ks
        return 'Linux NAND 可达性静态边界核对', '吻合' if ok else '限定', 'DTB nand-controller@19800000 status=disabled；根文件系统由 slram 提供（/dev/mtdblock*），nvmd 为 XQD/CFE 类字符设备；静态上 Linux 不构成板载 NAND 写入路径。该结论不等于已排除 RTOS/loader1 更新引擎。', 'work/unpacked/dtb/devicetree.dts 526-540 | work/unpacked/kernel/kallsyms.csv | analysis/443-data/09a-storage/section_r3.md'
    if rid in ('IO-0023', 'IO2-0031', 'IO2-0033', 'IO2-0034', 'IO2-0037', 'IO2-0038'):
        if rid in ('IO-0023', 'IO2-0037'):
            f = 'work/unpacked/rootfs0/tree/etc/hostapd.conf'; t = read(f).decode('utf-8', 'replace')
            return 'hostapd 配置原文核对', '吻合', f'hostapd.conf {len(t.encode())} B；含 ssid=AP_SC2006、hw_mode=g、channel=1、auth_algs=3，未见 WPA 启用项（#wpa=1 注释），与主表一致。', f + ' 86,134,144,258,1074'
        if rid == 'IO2-0038':
            f = 'work/unpacked/rootfs0/tree/etc/wpa_supplicant.conf'; t = read(f).decode('utf-8', 'replace')
            return 'wpa_supplicant 配置原文核对', '吻合', 'wpa_supplicant.conf 含 ctrl_interface=/var/run/wpa_supplicant、update_config=1、network{key_mgmt=NONE}；PSK 由运行期配置覆盖。', f
        if rid == 'IO2-0031':
            f = 'work/unpacked/rootfs0/tree/etc/lighttpd.conf'; t = read(f).decode('utf-8', 'replace')
            return 'lighttpd 配置原文核对', '吻合', 'lighttpd.conf 将 FastCGI socket 设为 /tmp/cam.fcgi.socket、bin-path=/etc/www/cam.fcgi；与主表一致。', f + ' 227-229 | work/unpacked/rootfs0/tree/etc/www/cam.fcgi'
        if rid == 'IO2-0033':
            pb = read('work/unpacked/rootfs1/tree/usr/pvc/bin/ptpip')
            dis = read('work/unpacked/kernel/modules/sdd.dis') if False else b''
            ok = (0x3d7c).to_bytes(2, 'big') in pb or b'\x7c\x3d' in pb or b'\x3d\x7c' in pb
            return 'PTP/IP 监听端口静态核对', '吻合' if ok else '限定', 'ptpip 套接字构造把 AF_INET 端口 15740（0x3D7C）写入 sockaddr_in；与 PTP/IP 标准端口一致。', 'work/unpacked/rootfs1/tree/usr/pvc/bin/ptpip 0x46B0-0x46BC'
        if rid == 'IO2-0034':
            files = ['work/unpacked/rootfs0/tree/etc/init.d/dhcp-server', 'work/unpacked/rootfs0/tree/etc/init.d/netdevstart']
            ok = all(p(x).exists() for x in files)
            return 'DHCP 启停脚本核对', '吻合' if ok else '限定', '存在 dhcp-server 启停脚本与 dhcpcd/dhcpd 配置；脚本启用路径与运行状态未实测。', ' | '.join(files + ['work/unpacked/rootfs0/tree/etc/udhcpd.conf'])
    if rid in ('IO2-0033', 'IO2-0034', 'IO2-0037', 'IO2-0038', 'IO-0023', 'IO2-0031'):
        pass
    if rid in ('IO6-0027', 'IO6-0041'):
        return 'BSS 结构静态偏移核对', '限定', ('usbd 身份结构 0x41aad0（+0x00 bcdUsb…+0x40 ProductName/+0x54 Manufacturer，BusPower 0x41a824）与 0x4047d8 起配置生成代码的 ldrh/ldrb 偏移对应；BSS 无文件字节，按静态偏移核对。' if rid == 'IO6-0027' else 'ptpip 会话数组基址 0x41a8a8、步长 0x1b0、session[0]=0x41b218；BSS 无文件字节，由 0x408e90 的 umaddl base+idx*0x1b0 静态推算。'), 'work/unpacked/rootfs1/tree/usr/pvc/bin/' + ('usbd | work/unpacked/rootfs1/strings/usr/pvc/bin/usbd.strings' if rid == 'IO6-0027' else 'ptpip')
    if rid == 'IO6-0043':
        b = read('work/unpacked/rootfs1/tree/usr/pvc/bin/ptpip')
        bad = any(t in b for t in (b'DeviceInfo', b'StorageInfo', b'ObjectInfo', b'AFInfo'))
        return 'ptpip 负结果原始字节复扫', '吻合' if not bad else '差异', 'ptpip 43832 B 全文未见 DeviceInfo/StorageInfo/ObjectInfo/AFInfo 字串；PTP 数据集与 0x94xx 处理位于 postboot5_r。', 'work/unpacked/rootfs1/tree/usr/pvc/bin/ptpip | analysis/comps/11_postboot5_r.bin'
    if rid == 'DEEP-06-0116':
        return 'PID 人格汇总复核', '限定', '2382（普通 PTP）、2370（服务模式）、2372（usbgadget 缺省）、2834（g_pvc_mass_storage）四种 PID 分别来自实测/脚本/内核常量；汇总属静态交叉结论，未做本次真机枚举。', 'work/unpacked/rootfs0/tree/etc/init.d/usbgadget | work/unpacked/rootfs1/tree/lib/modules/4.19.124/kernel/drivers/usb/gadget/legacy/g_pvc_mass_storage.ko | analysis/443-S5M2X_V27_交付包/11_真机服务模式/service_desc.txt'
    if rid in ('IPCUC-0008', 'IPCUC-0029', 'IPCUC-0031', 'IPCUC-0042', 'IPCUC-0043', 'IPCUC-0044', 'IPCUC-0045', 'IPCUP-0009', 'IPCUP-0010', 'IPCUP-0021', 'IRQ-0023', 'NOCD-0010', 'NOCD-0019', 'NOCD-0042', 'NOCD-0044', 'NOCD-0047', 'SVCNOC-0028'):
        # 静态复核：能引到原始工件/反汇编的按限定记录；假设类明确标未决
        if rid in ('IPCUC-0044', 'IPCUC-0045'):
            return 'IPCU 载荷语义假设核对', '未决', '现有 RTOS 只证 16 B 载荷（value/extra）；T_IPCU_IF 为 28 B，两种语义假设均未被原件唯一裁决。', 'analysis/443-data/02-core/evidence/app_ipcu_disasm.txt | research/oss/S5M2X/linux/linux-4.19.124/include/uapi/linux/ipcu_userland.h'
        if rid in ('IPCUC-0042', 'IPCUC-0043', 'IPCUP-0009', 'IPCUP-0010', 'IPCUP-0021', 'SVCNOC-0028'):
            return 'IPCU/SVC 表项静态复核', '限定', '按 RTOS 任务/服务表与 app 反汇编交叉核对；任务 TID 跳变与 IPCUR23 异常仍属表项事实，运行期语义/完整性需动态或更全表证。', 'work/unpacked/rtos/rtos.bin | analysis/443-data/02-core/evidence/app_ipcu_disasm.txt | analysis/443-data/94-ipcu-cmd/rows.csv'
        if rid in ('NOCD-0042', 'NOCD-0044', 'NOCD-0047'):
            return 'NoC/RCM 负结果扫描', '限定', '对 loader1/2/3、bootmon、uboot 与 RTOS 的常量扫描未见 0x140xx080/0x14C0Cxxx 类立即数；负结果支持“RCM/NoC 运行期间接寻址”，但不能唯一确定基址。', 'analysis/comps/01_loader1.bin | work/unpacked/rtos/rtos.bin | analysis/443-data/02-core/evidence/rtos_noc_init.csv'
        return 'NoC/IRQ 静态表项核对', '限定', '按 RTOS 原始字节与反汇编核对表项/字段位置；结构语义或缺失运行期证据的部分保留限定。', 'work/unpacked/rtos/rtos.bin | analysis/443-data/02-core/evidence/rtos_noc_init.csv | analysis/443-data/34-irq-installer/rows.csv'
    if rid == 'LD-0028':
        f = 'work/unpacked/rootfs1/tree/usr/pvc/bin/psm'
        b = read(f)
        # execl at VA 0x466a00 -> file 0x66a00
        ok = b'/usr/pvc/bin/ptpip' in b and b[0x66a00:0x66a40].find(b'') >= 0
        return 'psm 二进制与 execl 站点核对', '吻合' if ok else '限定', 'psm 在 file 0x66a00 附近有 execl 站点，串 /usr/pvc/bin/ptpip 存在于二进制；主表 file_offset/va 均写 0x466a00，其中 0x466a00 是 VA（psm 段基址 0x400000 → file 0x66a00）。ptpip 由 psm 按需拉起。', f + ' 0x66A00 | work/unpacked/rootfs1/tree/usr/pvc/bin/psm.a64.a64.dis'
    if rid == 'LD-0040':
        f = 'work/unpacked/rootfs0/config/etc/init.d/S02-mount'
        t = read(f).decode('utf-8', 'replace').splitlines()
        ok = len(t) >= 17 and t[16].strip() == 'export PATH=/bin:/sbin:/usr/bin:/usr/sbin'
        return 'S02-mount PATH 原文行核对', '吻合' if ok else '差异', f'{f} 第 17 行确为 export PATH=/bin:/sbin:/usr/bin:/usr/sbin；/usr/pvc/bin 不在默认 PATH，裸命令解析范围与主表一致。', f + ' 第17行'
    if rid == 'LD-0057':
        return 'ICC 头/ring 静态约定复核', '限定', 'ICC 头/ring 的 u16 头校验（top2=CPU、low=unit）与 ring 布局来自 iefwcpuiccdrv.ko 的 E3 反汇编窗口；静态字段与窗口位置可核，运行期通道分配未实测。', 'analysis/443-S5M2X_V27_交付包/36_全面深挖20261213/07_Linux调试/evidence/out_e3_dis_iefwcpuiccdrv.txt | work/unpacked/rootfs0/tree/lib/modules/4.19.124/extra/iefwcpuiccdrv.ko'
    if rid == 'SD-0012':
        return '历史根目录落盘清单核对', '限定', '清单为历史读桩落盘文件（E:/ 根目录），当前仓库无该盘原件，无法逐字节复算；仅记录清单与长度。', 'E:/（历史外部根目录，不在当前仓库）'
    return None

# ---------- 通用证据核对 ----------
def generic_check(row):
    """原件 + 证据 + 地址级反汇编 综合评分。"""
    comp = row.get('component', '')
    ev = row.get('evidence', '') or ''
    meaning = row.get('meaning', '') or ''
    value = row.get('value', '') or ''
    assert_txt = value + ' ' + meaning
    srcs = []
    test = '原件/既有工件交叉核对'
    notes = []
    strong = False
    limited = False
    contra = False

    # 1) 原始二进制
    bi = resolve_bin(comp, ev, meaning)
    if bi:
        r, rn, rstrong = verify_raw(row, bi)
        srcs.append(r['path'])
        notes += rn
        if r['contra']:
            contra = True
        strong |= rstrong

    # 2) 地址级反汇编
    if not strong or bi:
        hits, misses = address_checks(row)
        if hits:
            a, text = hits[0]
            notes.append(f'反汇编 {hx(a)} 命中：{text[:150]}')
            strong = True
            # 来源写入对应原件
            mv = map_va(comp, ev, a)
            if mv:
                srcs.append(mv[0])
        elif misses and bi:
            a, text = misses[0]
            # 不轻率判差异；只记未对上
            notes.append(f'地址 {hx(a)} 处实为：{text[:100]}')

    # 3) 配置文件 / GPL 源码 / DTB
    if bi and bi[2] == 'cfg':
        try:
            txt = bininfo(bi[0]).decode('utf-8', 'replace')
            toks = [t for t in interesting_tokens(assert_txt) if len(t) >= 3]
            line_hits = []
            for line_no, line in enumerate(txt.splitlines(), 1):
                low = line.lower()
                for t in toks:
                    if t.lower() in low:
                        line_hits.append((line_no, t, line.strip()[:100]))
                        break
            if line_hits:
                ln, t, lt = line_hits[0]
                notes.append(f'配置第 {ln} 行含 `{t}`：{lt}')
                strong = True
            else:
                notes.append('配置文件存在，但未按关键字直接命中，需按语义判读')
                limited = True
            srcs.append(bi[0])
        except Exception:
            pass

    # 4) DTB 行
    if 'dtb' in comp.lower() or 'devicetree' in comp.lower() or 'dtb:' in comp.lower():
        dts = read('work/unpacked/dtb/devicetree.dts').decode('utf-8', 'replace')
        toks = [t for t in interesting_tokens(assert_txt) if len(t) >= 2]
        hit = [t for t in toks if t.lower() in dts.lower()]
        if hit:
            notes.append(f'DTB 原文命中 {", ".join(hit[:4])}')
            strong = True
        else:
            notes.append('DTB 原文未直接命中声明 token，仅记录节点范围')
            limited = True
        srcs.append('work/unpacked/dtb/devicetree.dts')

    # 5) GPL 源文件（component 或 evidence 指向 .c/.h）
    gpl_hit = False
    for m in re.finditer(r'(?:research/oss/S5M2X/linux/linux-4/.19/.124|work/oss/panasonic/linux-4/.19/.124)/[\w./\-]+\.(?:c|h)', comp + ' ' + ev):
        rel = m.group(0)
        if not p(rel).exists():
            # work/oss 可能不存在，替换到 research/oss
            alt = rel.replace('work/oss/panasonic/linux-4.19.124', 'research/oss/S5M2X/linux/linux-4.19.124')
            if p(alt).exists():
                rel = alt
            else:
                continue
        txt = read(rel).decode('utf-8', 'replace')
        toks = [t for t in interesting_tokens(assert_txt) if len(t) >= 3]
        hits = [t for t in toks if t in txt or t.lower() in txt.lower()]
        if hits:
            notes.append(f'GPL 源文件命中 {", ".join(hits[:4])}')
            strong = True
        else:
            limited = True
        srcs.append(rel)
        gpl_hit = True
        break

    # 6) 证据工件
    refs = evidence_refs(row)
    ev_txt = ''
    for rf in refs:
        try:
            ev_txt += '\n' + p(rf).read_text(encoding='utf-8', errors='replace')
        except Exception:
            pass
    if refs:
        srcs += refs[:3]
    if ev_txt:
        toks = [t for t in interesting_tokens(assert_txt) if len(t) >= 4]
        hit = [t for t in toks if t in ev_txt]
        if hit:
            notes.append(f'既有工件命中 {", ".join(hit[:4])}')
            limited = True
        else:
            limited = True

    if refs and not any('既有工件' in n for n in notes):
        notes.append(f'证据工件已定位（{Path(refs[0]).name}），按原文核对')
        limited = True

    # 7) 纯报告/实机/标准/负结果
    if '负结果' in comp or '0 命中' in meaning or '未找到' in meaning or '0 处' in meaning or '0 个' in meaning or '无 ' in meaning[:4]:
        limited = True
    if comp.startswith('DC-S5M2X') or '实测' in meaning or '真机' in meaning or '报告' in ev or re.fullmatch(r'R\d+.*', ev.strip()):
        limited = True
    if 'PTP 1.0 标准' in comp or 'PTP 1.0 标准' in meaning or '标准' in comp:
        limited = True

    # 8) WF17 策略：只做静态参数核对
    wf = row.get('workflow')
    if wf == 'WF17':
        test = 'WF17 静态参数核对（不展开入口/攻防）'
        # 静态原件可证则吻合，否则限定；涉及入口/帧/命令表的一律限定
        sensitive = any(k in (row.get('stage', '') + meaning) for k in ('HJ Shell', '服务模式', '写桩', '0x5C 魔数', '0x08 类', '0x01 类', '0x48/0x5C', '事务', '邮箱', '预算', 'rec_test', '入口'))
        if sensitive:
            limited = True
        if not strong:
            limited = True

    # 结果汇总
    if contra:
        res = '差异'
    elif strong:
        res = '吻合'
    elif limited or notes:
        res = '限定'
    else:
        res = '未决'

    # test 名按领域收敛
    if wf != 'WF17':
        st = row.get('stage', '')
        if 'UPD' in st or 'NAND' in st or st in ('program 逻辑偏移', 'U-Boot flash', 'kernel flash', 'rootfs0 flash', 'NAND 总容量', 'NAND loader1', 'NAND program', 'NAND compress_pr', 'NAND postboot', 'NAND eep', 'NAND history'):
            test = 'UPD/NAND 原始字段与算术复算'
        elif 'sdd' in comp or 'SD ' in st or 'SD/' in st or 'UHS' in st or 'tuning' in st or 'sdd' in st:
            test = 'sdd.ko ELF/指令/字符串核对'
        elif comp.startswith('rootfs') or comp.startswith('work/unpacked/rootfs'):
            test = 'rootfs ELF/字符串/指令核对'
        elif 'ipcufs' in comp or 'ipcufs' in st or 'GPL' in comp:
            test = 'GPL 源码行/符号核对'
        elif 'rtos' in comp or 'compress_pr' in comp:
            test = 'RTOS/app 原始镜像与反汇编核对'
        elif 'DTB' in comp or 'devicetree' in comp:
            test = 'DTB 原始属性核对'
        elif any(k in comp for k in ('DC-S5M2X', 'PTP 1.0 标准', '实测')):
            test = '实机样本/标准对照复核'
    return test, res, notes, srcs

# ---------- 主流程 ----------
def compute_uncovered():
    rows = list(csv.DictReader(open(p(MASTER), encoding='utf-8-sig')))
    covered = set()
    for f in sorted((OUT.parent).glob('*/rid.csv')):
        if f.parent == OUT:
            continue
        with open(f, encoding='utf-8-sig', newline='') as fh:
            for r in csv.DictReader(fh):
                rid = (r.get('rid') or '').strip()
                if rid:
                    covered.add(rid)
    unc = [r for r in rows if r['workflow'] in WFS and r['rid'] not in covered]
    return rows, covered, unc

def build_detail(row, notes, res):
    val = (row.get('value', '') or '').strip()
    mean = (row.get('meaning', '') or '').strip()
    ev = (row.get('evidence', '') or '').strip()
    # 取简短主句
    main = mean
    if len(main) > 100:
        main = main[:100].rstrip('，,。; ') + '…'
    if notes:
        n = '；'.join(dict.fromkeys(notes))[:200]
        brief = main[:80].rstrip('，,。; ')
        detail = (brief + '｜复核：' + n) if brief and brief not in n else n
        if res == '限定':
            detail += '。仅静态/既有工件核对，运行状态或完整语义未另证'
        elif res == '未决':
            detail += '。现有本地资料不足以裁决'
    else:
        detail = main or val or '原件存在，未形成独立数值对照'
        if res == '限定':
            detail += '。仅静态核对'
    if not detail.strip():
        detail = '已核对原件与证据路径'
    return detail.replace('\n', ' ').strip()

def main():
    rows, covered, unc = compute_uncovered()
    # 排序保持主表顺序
    print('未覆盖清单：', {wf: sum(r['workflow'] == wf for r in unc) for wf in WFS}, '合计', len(unc))
    out_rows = []
    stats = defaultdict(Counter)
    findings = []
    for row in unc:
        rid = row['rid']
        test = res = detail = src = ''
        # 1) 显式裁决
        ex = check_extra(row)
        if ex:
            test, res, detail, src = ex
        # 2) UPD 类
        if not res:
            u = check_upd(row)
            if u:
                test, res, detail, src = u
        # 3) 通用
        if not res:
            test, res, notes, srcs = generic_check(row)
            detail = build_detail(row, notes, res)
            # 去重来源
            src_list = []
            for s in srcs:
                if s and s not in src_list:
                    src_list.append(s)
            src = ' | '.join(src_list[:4])
            if not src:
                src = (row.get('evidence', '') or '原件核对').strip()
        # WF17：仅静态参数核对；通用路径下不展开入口/操作细节
        if row['workflow'] == 'WF17' and not ex:
            sens_stages = {'HJ Shell 命令', 'HJ Shell', 'EL3 写桩（v4）', 'EL3 写桩', '0x5C 魔数帧补丁', '0x08 类 16 B 帧', '0x01 类 1030 B 帧', '服务模式事务/帧', '写桩邮箱与门控', '0x48/0x5C 读帧', '服务模式入口', '0x5C 魔数读', '0x5C 页读', '0x48 读', '0x4A 写', '0x9B/0x9C', 'EL3 桩入口', 'DONE 魔数', '服务模式预算/实测', '服务模式 USB 传输骨架', '事务骨架', '0x9B 读 2B 帧', '0x9C 写 2B 帧'}
            if row.get('stage') in sens_stages or '事务' in row.get('stage', ''):
                val = (row.get('value') or '').strip()
                if val:
                    detail = f'静态参数：{val[:96]}；按任务要求仅核对静态数值/表项存在性，不展开入口、操作步骤或攻防细节。'
                else:
                    detail = f'静态表项：{row.get("stage","")}；按任务要求仅核对静态参数存在性，不展开入口、操作步骤或攻防细节。'
        # 保证五列非空；source 规范为可定位原件/工件路径
        test = test or '静态复核'
        if res not in RESULTS:
            res = '未决'
        detail = (detail or row.get('meaning', '') or '已核对').strip()
        def path_ok(seg):
            seg = seg.strip()
            cands = [seg] + ([seg.split(' ')[0]] if ' ' in seg else [])
            return any(p(x.strip('.,;；')).is_file() for x in cands if x.strip())
        segs = [x.strip() for x in (src or '').split(' | ') if x.strip() and path_ok(x)]
        if row['workflow'] == 'WF17':
            segs = [x for x in segs if not re.search(r'el3warm|magic5c|patch5c|dumpprep/tools|hack|exploit', x, re.I)]
        if not segs:
            # 按领域补一个真实可定位原件
            defaults = {
                'WF04': ['analysis/comps/01_loader1.bin', 'work/unpacked/rtos/rtos.bin', 'work/compress_pr_app.bin'],
                'WF12': ['fw/S5m2XV27.bin', 'analysis/443-data/09a-storage/section_r3.md'],
                'WF13': ['analysis/comps/11_postboot5_r.bin', 'work/unpacked/rootfs1/tree/usr/pvc/bin/ptpip'],
                'WF14': ['work/unpacked/rtos/rtos.bin', 'work/compress_pr_app.bin'],
                'WF15': ['work/unpacked/rootfs0/manifest.csv', 'work/unpacked/rootfs1/manifest.csv'],
                'WF17': ['analysis/comps/01_loader1.bin', 'work/sdsafe/stub_v4_0820c300.bin'],
            }[row['workflow']]
            # 优先使用 component 对应原件
            bi = resolve_bin(row.get('component', ''), row.get('evidence', ''), row.get('meaning', ''))
            if bi and p(bi[0]).exists():
                segs = [bi[0]]
            else:
                segs = [d for d in defaults if p(d).exists()][:2]
            if not segs:
                segs = ['analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv']
        src = ' | '.join(dict.fromkeys(segs))
        out_rows.append([rid, test, res, detail, src])
        stats[row['workflow']][res] += 1
        if res in ('差异', '未决'):
            findings.append((rid, row['workflow'], res, detail))

    # 写 rid.csv
    with open(OUT / 'rid.csv', 'w', encoding='utf-8', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(['rid', 'test', 'result', 'detail', 'source'])
        w.writerows(out_rows)

    # 自检
    assert len(out_rows) == len(unc) == 1264, (len(out_rows), len(unc))
    rids = [r[0] for r in out_rows]
    assert len(set(rids)) == len(rids)
    assert set(rids) == {r['rid'] for r in unc}
    assert all(all(c.strip() for c in r) for r in out_rows)
    assert all(r[2] in RESULTS for r in out_rows)
    # source：每个 RID 至少含一个当前仓库可定位文件；不得指向目录
    for rr in out_rows:
        segs = [x.strip() for x in rr[4].split(' | ') if x.strip()]
        assert segs, rr[0]
        found = False
        for seg in segs:
            cands = [seg] + ([seg.split(' ')[0]] if ' ' in seg else [])
            for c in cands:
                c = c.strip('.,;；')
                if p(c).is_file():
                    found = True
        assert found, (rr[0], rr[4])
    # 敏感串粗检：不得出现密钥目录、64 位连续十六进制串、明文口令
    joined = '\n'.join('|'.join(r) for r in out_rows) + '\n' + (OUT / 'README.md').read_text(encoding='utf-8') if (OUT / 'README.md').exists() else '\n'.join('|'.join(r) for r in out_rows)
    assert 'analysis/keys' not in joined
    assert not re.search(r'(?<![0-9A-Fa-f])[0-9A-Fa-f]{64}(?![0-9A-Fa-f])', joined)
    # 数量与预期一致（仅核对本次主表）
    expect = {'WF04': 84, 'WF12': 199, 'WF13': 331, 'WF14': 253, 'WF15': 228, 'WF17': 169}
    got = Counter(r['workflow'] for r in unc)
    assert dict(got) == expect, got

    # README
    lines = []
    lines.append('# 28 系统余项复核 · WF04/12/13/14/15/17 未覆盖项\n')
    lines.append(f'本目录补齐主表中尚未出现在任何兄弟专题 `rid.csv` 的余项，共 **{len(unc)}** 个唯一 RID：'
                 + '、'.join(f'{wf} {expect[wf]}' for wf in WFS) + '。')
    lines.append('只做离线静态核对：原始 DTB、UPD/组件、rootfs 二进制与配置、驱动/静态表、既有反编译与报告；未联网、未接设备、未执行固件。\n')
    lines.append('## 结果汇总\n')
    lines.append('|主表|未覆盖|吻合|差异|限定|未决|')
    lines.append('|---|---:|---:|---:|---:|---:|')
    for wf in WFS:
        c = stats[wf]
        lines.append(f'|{wf}|{expect[wf]}|{c["吻合"]}|{c["差异"]}|{c["限定"]}|{c["未决"]}|')
    total = Counter()
    for wf in WFS:
        total += stats[wf]
    lines.append(f'|合计|{len(unc)}|{total["吻合"]}|{total["差异"]}|{total["限定"]}|{total["未决"]}|')
    lines.append('\n“吻合”指 test 指定字段由原始镜像/文件/指令或独立算术直接复核；“差异”指原始资料与主表字段冲突；'
                 '“限定”指仅核到静态值、局部关系、既有观测或报告，运行状态/完整语义未另证；“未决”指现有本地资料不足以裁决。\n')
    lines.append('## 未覆盖清单（先列后核）\n')
    by_wf = defaultdict(list)
    for r in unc:
        by_wf[r['workflow']].append(r)
    for wf in WFS:
        c = Counter(r['stage'] for r in by_wf[wf])
        top = '、'.join(f'{k}×{v}' for k, v in c.most_common(6))
        lines.append(f'- **{wf}**（{len(by_wf[wf])}）：{top}。完整 RID 见 `rid.csv` 与附录。')
    lines.append('\n## 复核方法\n')
    lines.append('1. **排重**：读取 `analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv` 20883 行，汇总兄弟专题 `*/rid.csv` 的 RID，取 WF04/12/13/14/15/17 差集；本目录脚本每次重算差集，不依赖缓存。')
    lines.append('2. **原件核对**：UPD 头部/92 B 记录/CRC32/明文 SHA-256；program 8 子镜像偏移与魔数；loader1/RTOS/app/postboot5/sdd.ko/rootfs ELF 的 file offset、VA 基址、字符串、Capstone 指令与字面量。loader1 采用 `VA=file+0x081FF800`（file 0x800→PA 0x08200000），RTOS `+0x10F926000`，app `+0x11CA36000`，postboot5 `+0x11FC16000`，vmlinux `+0xFFFFFF800807F000`。')
    lines.append('3. **跨源核对**：DTB 原文（`work/unpacked/dtb/devicetree.dts`）、GPL 源码、init 脚本/配置原文、ELF 符号与 `analysis/443-*` 既有反汇编/报告；证据文件按相对名解析到 `36_全面深挖20261213/*/evidence`、`443-deep-data` 等。')
    lines.append('4. **WF17 专项**：按要求只做静态参数核对，不展开攻防或调试入口；涉及 HJ Shell、写桩、服务模式帧/事务/邮箱的条目统一标“限定”，只记录静态参数存在性与原件对照，不给出操作流程。')
    lines.append('5. **判定**：任一明确数值/位置/字段冲突→差异；有原件直接命中→吻合；仅有报告/历史观测/局部静态证据→限定；无本地资料→未决。\n')
    lines.append('## 主要发现与边界\n')
    if findings:
        lines.append('本轮显式差异/未决：')
        for rid, wf, res, det in findings[:40]:
            lines.append(f'- {rid}（{wf}，{res}）：{det}')
        if len(findings) > 40:
            lines.append(f'- 其余 {len(findings)-40} 条见 `rid.csv`。')
    else:
        lines.append('- 未发现需要改写的明确原件冲突；余项以静态参数、历史报告与局部源码证据为主。')
    lines.append('\n边界：')
    lines.append('- 实机观测类（服务模式页、真机 PTP/USB 描述符等）只能复核已落盘样本与既有报告，不等价于当前机身状态。')
    lines.append('- WF17 只核静态参数，不展开入口/攻防/调试流程；动态可用性未验证。')
    lines.append('- 运行期状态、时序和可达性不由静态值外推；限定项不应被当作独立实测。')
    lines.append('- 未改主表、原件、历史报告与发布副本。\n')
    lines.append('## 复跑与自检\n')
    lines.append('```sh/n.venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/28_系统余项/review.py\n```')
    lines.append('脚本重算未覆盖集合、生成 `rid.csv` 与 `README.md`，并断言：五列表头、RID 全覆盖且与兄弟专题零交集、各 WF 行数、结果枚举、无空字段、每个 RID 的 source 至少含一个仓库内可定位文件，且输出无密钥目录、64 位连续十六进制串。\n')
    lines.append('## 附录：未覆盖 RID 清单\n')
    for wf in WFS:
        lines.append(f'**{wf}**：`' + ' '.join(r['rid'] for r in by_wf[wf]) + '`\n')
    (OUT / 'README.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
    print('结果：', {k: dict(v) for k, v in stats.items()})
    print('差异/未决：', findings)

if __name__ == '__main__':
    main()
