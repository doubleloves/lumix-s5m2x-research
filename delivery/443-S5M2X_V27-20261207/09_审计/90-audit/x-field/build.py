#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""x-field stage 2: build canonical_fields.csv + review dumps (UTF-8).

Rules are documented in section.md. All inputs read-only; outputs under
analysis/443-data/90-audit/x-field/ only.
"""
import csv, json, re, sys, io, os
from collections import Counter, defaultdict, OrderedDict

sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')
ROOT = r'<workdir>'
OUT = ROOT + r'\analysis\443-data\90-audit\x-field'
MASTER = ROOT + r'\analysis\443-data\00-base\master_rows.csv'

# ------------------------------------------------------------------ windows
# order matters: most specific first
WINDOWS = [
    ('I2C_3',    0x0DFF7000, 0x100,  None, 1),
    ('MISC_TOP', 0x0D150000, 0x1000, None, 1),
    ('SYS_PMC',  0x0D151000, 0x1000, None, 1),
    ('CCU',      0x0D152000, 0x4000, None, 1),
    ('BOOT_STRAP', 0x0DFF4000, 0x3000, None, 1),
    ('TOP',      0x0DFF0000, 0x4000, None, 1),
    ('PMC',      0x0DFFB000, 0x1000, None, 1),
    ('PMU_CTRL', 0x0DFFC000, 0x1000, None, 1),
    ('PMU',      0x0DFFF000, 0x1000, None, 1),
    ('I2C',      0x0E005000, 0x1000, 0x400, 3),
    ('I3C',      0x0E007000, 0x1000, None, 1),
    ('HDMAC',    0x0E100000, 0x40000, None, 1),
    ('AVIO',     0x0E200000, 0x100000, None, 1),
    ('CE',       0x16000000, 0x0C00, None, 1),
    ('LVDS',     0x16000C00, 0x800, 0x200, 4),
    ('VIDEO_FRONT', 0x16001400, 0x1800, None, 1),
    ('MONI',     0x16002C00, 0x400, 0x100, 4),
    ('R2Y',      0x16300000, 0x10000, None, 1),
    ('DISP',     0x16480000, 0x4000, 0x4000, 2),
    ('DISP2',    0x16488000, 0x4000, None, 1),
    ('DECOMP',   0x16680000, 0x20000, None, 1),
    ('SDMA',     0x19000000, 0x10000, None, 1),
    ('NAND',     0x19800000, 0x8000, None, 1),
    ('EMMC',     0x19810000, 0x4000, None, 1),
    ('SD1',      0x19820000, 0x8000, None, 1),
    ('SD2',      0x19824000, 0x8000, None, 1),
    ('DSP_PERI', 0x1D000000, 0x100000, None, 1),
    ('SRAM',     0x08400000, 0x10000, None, 1),
]
BASE_NAMES = {'CE': '0x16000000', 'LVDS': '0x16000C00', 'MONI': '0x16002C00',
              'DISP': '0x16480000', 'DISP2': '0x16488000', 'R2Y': '0x16300000',
              'CCU': '0x0D152000', 'PMU': '0x0DFFF000', 'PMU_CTRL': '0x0DFFC000',
              'I2C': '0x0E005000', 'I3C': '0x0E007000', 'AVIO': '0x0E200000',
              'DECOMP': '0x16680000', 'TOP': '0x0DFF0000', 'PMC': '0x0DFFB000',
              'BOOT_STRAP': '0x0DFF4000', 'MISC_TOP': '0x0D150000', 'SYS_PMC': '0x0D151000'}

def win_of(addr):
    for name, base, size, stride, count in WINDOWS:
        span = size * (count if stride else 1)
        if base <= addr < base + span:
            if stride:
                rel = addr - base
                ch, off = divmod(rel, stride)
                if ch < count:
                    return name, off, ch
                continue
            return name, addr - base, None
    return None, None, None

PURE = re.compile(r'^0x([0-9A-Fa-f]+)$')
PAREN = re.compile(r'\(0x([0-9A-Fa-f_]+)\)')
NAMEOFF = re.compile(r'^([A-Za-z_][\w./ #\-]*?)\s*\+\s*0x([0-9A-Fa-f]+)$')
CRUSRE = re.compile(r'^CRUS:0x([0-9A-Fa-f]+)$')
LEADNAME = re.compile(r'^\s*([A-Za-z_][A-Za-z0-9_.\[\]/#+\- ]{0,70}?)\s*[：:]')
REL_BLOCK = re.compile(r'(?:\bDISP\b|\bD\b|\bMONI\b|\bCE\b|\bLVDS\b|\bR2Y\b|\bCNR\b|\bVIF\b|\bTG\b)\s*\+\s*0x([0-9A-Fa-f]+)')
RELVAL = re.compile(r'\+\s*0x([0-9A-Fa-f]{2,4})\s*=')
TRAILBITS = re.compile(r'\s*\[[0-9]+:[0-9]+\]\s*$')
TRAILADDR = re.compile(r'\s+0x[0-9A-Fa-f]{6,}\s*$')
CODE_RE = re.compile(r'0x(?:[0-9A-Fa-f]{1,2}_)?[0-9A-Fa-f]{5,9}')

def hx(s):
    s = s.strip().lower().replace('_', '')
    return int(s, 16) if re.fullmatch(r'0x[0-9a-f]+', s) else None

def reg_addr(reg):
    reg = reg.strip()
    if not reg:
        return None
    m = PURE.match(reg)
    if m:
        return int(m.group(1), 16)
    m = PAREN.search(reg)
    if m:
        return int(m.group(1).replace('_', ''), 16)
    return None

def meaning_name(meaning):
    m = LEADNAME.match(meaning)
    if not m:
        return None
    n = m.group(1).strip()
    if n in ('—', '-', '0x', '') or n.lower().startswith('0x') or len(n) < 2:
        return None
    return n

def clean_name(n, block=None):
    if not n:
        return None
    n = TRAILADDR.sub('', n.strip())
    n = TRAILBITS.sub('', n).strip()
    n = re.sub(r'\s+', ' ', n)
    # strip explicit block/channel prefixes: LVDS[2].xxx / MONI[0].xxx / DISP[1].xxx
    n = re.sub(r'^(LVDS|MONI|DISP|DECOMP)\[\d+\]\.', '', n)
    n = re.sub(r'\.word$', '', n)
    # CCU register aliases: CCU_CLKSTOP1 -> CLKSTOP1
    m = re.match(r'^CCU_(CLKSTOP|CLKSEL|PLLCNT|CRDMN)\d+$', n)
    if m:
        n = n[4:]
    return n

def norm_width(bits):
    b = bits.strip().lower()
    if not b:
        return None, None
    raw = bits.strip()
    m = re.search(r'\[\s*(\d+)\s*:\s*(\d+)\s*\]', b)
    if m:
        return abs(int(m.group(1)) - int(m.group(2))) + 1, raw
    m = re.search(r'bit\s*(\d+)', b)
    if m:
        return 1, raw
    if b in ('u8', 'byte'):
        return 8, raw
    if b == 'u16':
        return 16, raw
    if b in ('u32', '32', 'word'):
        return 32, raw
    if b in ('u64', '64'):
        return 64, raw
    m = re.search(r'(\d+)\s*[×x]\s*u(\d+)', b)
    if m:
        return int(m.group(1)) * int(m.group(2)), raw
    m = re.search(r'^(\d+)$', b)
    if m:
        return int(m.group(1)), raw
    return None, raw

def is_code(addr):
    if addr is None:
        return False
    if addr >= 0x1_00000000:
        return True
    if 0x08000000 <= addr < 0x0D000000:
        return True
    return False

BLOCK_ROW = re.compile(r'窗口|块级|每块|寄存器窗口表|block$|BLOCK|通道块|基址块|地址块')
NONFIELD = re.compile(r'函数|API|入口|xref|字符串|日志|代码块|命令|handler|指令|枚举|宏|errno|状态机|模型|结论|扫描|复核|负结果')
FIELD_PREFIX = re.compile(r'^(SDM|TG_|VdOut|MQ_|MOVIE_QUALITY|CRUS:|PMUCRSC|RTOS_RES_TABLE|PD_NAME_TABLE|ipcufs|struct ipcufs|eep|EEP|CNR|VLOG|PHOTO_STYLE|USB|PTP|ICC|I2C_|CE_AREA|ims|ESR_EL|ELR_EL|SPSR_EL|MPIDR_EL|SCR_EL|VBAR_EL|CNTFRQ_EL|R2Y|AVIO|BIGCFG|RCP|LUT|LTM|WNR|3DNR|YSPR|CC2|EXIF|IFD|RW2|DNG|USB\d|AF_|AE_|AWB)')
GENERIC = {'AUDIO_API', 'char* slot', '日志字符串', 'init script', 'x16', 'MMIO', 'table', '—', '-', 'flags', 'cmd'}

def extract_refs(text):
    writers, readers, plain = set(), set(), set()
    # explicit labelled refs
    for m in re.finditer(r'(?:写者|写入器|写入者)[:：]?\s*(?:是|为)?\s*(?:file\s*)?(0x[0-9A-Fa-f_]{4,})', text):
        v = hx(m.group(1))
        if v is not None:
            writers.add(('file' if 'file' in m.group(0) else 'code', v))
    for m in re.finditer(r'(?:读者|读取器|消费者|唯一读者|consumer)[:：]?\s*(?:是|为)?\s*(?:file\s*)?(0x[0-9A-Fa-f_]{4,})', text):
        v = hx(m.group(1))
        if v is not None:
            readers.add(('file' if 'file' in m.group(0) else 'code', v))
    # worker / file-offset code refs (app code is often cited as a 7-hex file offset)
    for m in re.finditer(r'(?:worker|写者|写入器|写入者|send|写)[^。；]{0,18}?(?:file\s*)?(0x[0-9A-Fa-f]{5,9})', text):
        v = hx(m.group(1))
        if v is not None and v < 0x08000000 and v >= 0x10000:
            writers.add(('file', v))
    for m in re.finditer(r'(?:读者|消费者|reader)[^。；]{0,18}?(?:file\s*)?(0x[0-9A-Fa-f]{5,9})', text):
        v = hx(m.group(1))
        if v is not None and v < 0x08000000 and v >= 0x10000:
            readers.add(('file', v))
    # code addresses with verb windows
    for m in CODE_RE.finditer(text):
        raw = m.group(0)
        a = hx(raw)
        if a is None or not is_code(a):
            continue
        pre = text[max(0, m.start() - 30):m.start()]
        post = text[m.end():m.end() + 30]
        if re.search(r'写|置|存|str\b', pre) or re.search(r'写|置|存|str\b', post):
            writers.add(('code', a))
        elif re.search(r'读|轮询|取|ldr\b|消费', pre) or re.search(r'读|轮询|取|ldr\b|消费', post):
            readers.add(('code', a))
        else:
            plain.add(('code', a))
    return writers, readers, plain

def block_from_keywords(text):
    order = [
        ('R2Y', r'\bR2Y\b'), ('CNR', r'\bCNR\b|色度降噪'), ('3DNR', r'\b3DNR\b'), ('WNR', r'\bWNR\b'),
        ('LTM', r'\bLTM\b'), ('YSPR', r'\bYSPR\b'), ('LUT', r'\bLUT\b'), ('CC2', r'\bCC2\b'),
        ('MONI', r'\bMONI\b'), ('DISP', r'\bDISP\b|IM_DISP|L0YHGA|FHSIZE|OVSIZE|OHSIZE|CLBDT'),
        ('LVDS', r'\bLVDS\b'), ('TG', r'\bTG\b|TG_VFR|TG_INDEX|TG_REC'), ('SDM', r'\bSDM\b'),
        ('CE', r'\bCE\b|CE_AREA'), ('CCU', r'\bCCU\b|CLKSTOP|CLKSEL|PLLCNT|CRDMN'),
        ('PMU', r'\bPMU\b|PD_ON|PD_OFF|PD_STATUS|PMUCRSC'), ('I2C', r'\bI2C\b'),
        ('I3C', r'\bI3C\b'), ('AVIO', r'\bAVIO\b'), ('CRUS', r'\bCRUS\b'), ('Codec', r'\bCodec\b'),
        ('SD', r'\bSD[12]?\b|UHS'), ('NAND', r'\bNAND\b'), ('USB', r'\bUSB\b|PTP'),
        ('eMMC', r'\beMMC\b'), ('SYSREG', r'EL[0-3]\b'), ('EXIF', r'\bEXIF\b|IFD'),
        ('DNG', r'\bDNG\b|RW2'), ('DFS', r'\bDFS\b|ipcufs'),
    ]
    for blk, pat in order:
        if re.search(pat, text, re.I):
            return blk
    return None

def norm_block_hint(nm):
    for blk, pat in [('MISC_TOP', r'misc_top|MISC_TOP'),
                     ('LTM', r'\bLTM\b'),
                     ('R2Y', r'R2Y'), ('DISP', r'DISP|L0YHGA|L0CHGA|LISIZE|LIDT|FHSIZE|HSP0|THSIZE|OVSIZE|OHSIZE|CLBDT|HDLY|VDLY|HBLK'),
                     ('MONI', r'MONI'), ('LVDS', r'LVDS'), ('CE', r'CE_AREA'),
                     ('CCU', r'CLKSTOP|CLKSEL|PLLCNT|CRDMN|CCU'), ('PMU', r'PMU|PD_|DD_PMU|ERR_INVALID_PD|ERR_TIMEOUT|ERR_SEM'),
                     ('I2C', r'I2C'), ('I3C', r'I3C'), ('AVIO', r'AVIO'), ('CRUS', r'CRUS|AudioICIf'),
                     ('SD', r'\bSD[12]|UHS|ACMD|^CMD'), ('USB', r'USB'), ('IPC', r'AF_UNIX|ICC|IPCU'),
                     ('TG', r'TG_|BIGCFG|MQ_|MOVIE_QUALITY|ims'), ('SDM', r'SDM')]:
        if re.search(pat, nm):
            return blk
    return 'UNKNOWN'

# ------------------------------------------------------------------ build
rows = list(csv.DictReader(open(MASTER, encoding='utf-8-sig')))
ents = OrderedDict()

def new_ent(key, kind, space, block):
    return {'key': key, 'kind': kind, 'space': space, 'block': block,
            'rows': [], 'names': Counter(), 'addrs': set(), 'instances': set(),
            'rel': None, 'bits': Counter(), 'width_raw': Counter(),
            'writers': set(), 'readers': set(), 'code_refs': set(),
            'conf': Counter(), 'dirs': Counter(), 'file_offsets': set(), 'vas': set(),
            'note_extra': [], 'fields_note': [], 'table_entry': None}

def ent_for(key, kind, space, block):
    if key not in ents:
        ents[key] = new_ent(key, kind, space, block)
    e = ents[key]
    if block and e['block'] in (None, 'UNKNOWN'):
        e['block'] = block
    return e

dropped = Counter()

for r in rows:
    reg = r['register'].strip()
    meaning = r['meaning'].strip()
    tags = r['tags'].strip()
    comp = r['component'].strip()
    wf = r['workflow']
    conf = r['confidence'].strip()
    a = reg_addr(reg)
    if a is None:
        v = hx(r['va'])
        if v is not None and 0x08000000 <= v < 0x1_00000000 and reg and not re.fullmatch(r'[\d.]+', reg):
            a = v
    name = None
    rel = None
    block = None
    kind = None
    space = 'MMIO'
    addrs = set()
    insts = set()

    # ---- CRUS / CODEC registers -------------------------------------
    m = CRUSRE.match(reg)
    if m:
        num = int(m.group(1), 16)
        key = 'C:CRUS:0x%X' % num
        e = ent_for(key, 'CODEC_REG', 'CODEC_REG', 'CRUS')
        e['rows'].append(r)
        e['names']['CRUS:0x%X' % num] += 1
        e['bits'] = e['bits']
        wb, wraw = norm_width(r['bits'])
        if wb: e['bits'][wb] += 1
        if r['bits'].strip(): e['width_raw'][r['bits'].strip()] += 1
        e['conf'][conf] += 1
        e['file_offsets'].add(r['file_offset'].strip())
        continue

    # ---- relative register "+0xNN" ---------------------------------
    if re.fullmatch(r'\+0x[0-9A-Fa-f]+', reg):
        rel = int(reg[1:], 16)
        nm = meaning_name(meaning)
        block = block_from_meaning = None
        for blk, pat in [('DISP', r'\bDISP\b|\bD\b'), ('MONI', r'\bMONI\b'), ('CE', r'\bCE\b'),
                         ('LVDS', r'\bLVDS\b'), ('R2Y', r'\bR2Y\b')]:
            if re.search(pat, meaning):
                block = blk
                break
        if block is None:
            block = 'DISP' if wf == 'WF10' else 'UNKNOWN'
        if wf == 'WF10' and block == 'CE':
            block = 'DISP'  # CE 只作为 Color Bar 数据来源出现，字段本身属 DISP
        key = 'R:%s:0x%X' % (block, rel)
        e = ent_for(key, 'MMIO_REL', 'MMIO', block)
        e['rel'] = rel
        e['rows'].append(r)
        if nm:
            e['names'][clean_name(nm, block)] += 1
        e['conf'][conf] += 1
        e['dirs'][('W' if '写' in meaning else '') + ('R' if '读' in meaning else '')] += 1
        continue

    # ---- address-identified registers ------------------------------
    if a is not None:
        typo = None
        if a == 0x0DFF0800:  # 446 E11 candidate: loader1 builds 0x0DFFF080 (mov/movk 0xDFF,0xF080)
            typo = 0x0DFF0800
            a = 0x0DFFF080
        blk, woff, ch = win_of(a)
        if a < 0x1000 or blk is None:
            dropped['addr_not_in_window'] += 1
            continue
        if BLOCK_ROW.search(meaning) or 'BLOCK' in tags.upper() or re.search(r'块级窗口|窗口 0x', meaning):
            dropped['block_window_row'] += 1
            continue
        if blk in ('SRAM',) and a >= 0x08400000:
            pass
        rel = woff
        key = 'R:%s:0x%X' % (blk, rel) if rel is not None else 'A:0x%08X' % a
        e = ent_for(key, 'MMIO_REL' if rel is not None else 'MMIO_ABS', 'MMIO', blk)
        e['rel'] = rel
        e['addrs'].add(a)
        if ch is not None:
            e['instances'].add(ch)
        nm = clean_name(meaning_name(meaning), blk)
        if nm:
            e['names'][nm] += 1
        # register may carry a mnemonic prefix, e.g. "CLKSTOP1 (0xD1520A0)" or "CCU+0x100 (...)"
        if reg and not PURE.match(reg):
            pref = reg.split('(')[0].strip() if '(' in reg else reg
            rn = clean_name(pref, blk)
            if rn and not re.match(r'^0x', rn):
                e['names'][rn] += 1
        e['rows'].append(r)
        e['conf'][conf] += 1
        if typo:
            e['note_extra'].append('旧行 register 写 0x0DFF0800；loader1 dis 08201F8C: mov x1,#0xF080; movk x1,#0xDFF,lsl#16 ⇒ 真实地址 0x0DFFF080')
            if 'PD 顺序' in meaning:
                e['names']['PMU_PD_ORDER'] += 1
        wb, wraw = norm_width(r['bits'])
        if wb: e['bits'][wb] += 1
        if r['bits'].strip(): e['width_raw'][r['bits'].strip()] += 1
        e['file_offsets'].add(r['file_offset'].strip())
        e['vas'].add(r['va'].strip())
        continue

    # ---- named / structured fields ---------------------------------
    if not reg:
        dropped['no_identity'] += 1
        continue
    base = reg
    base = re.sub(r'\[\d+\]', '[]', base)
    base = re.sub(r'\(n\)', '(n)', base)
    base = re.sub(r'^SDM\d+\.', 'SDM.', base)
    base = re.sub(r'^SDM id=\d+.*$', 'SDM_ENTRY', base)
    base = re.sub(r'^SDM\d+\.FULL$', 'SDM_ENTRY', base)
    base = TRAILBITS.sub('', base).strip()
    nm = clean_name(base)
    if not nm:
        dropped['no_identity'] += 1
        continue
    # rows that name a block-relative field in their meaning (e.g. FMT-0004 "+0x270 = FHSIZE0")
    mrel = REL_BLOCK.search(meaning)
    mrelv = RELVAL.search(meaning)
    if mrel or (mrelv and (wf == 'WF10' or re.search(r'DISP|MONI|LVDS|CE|R2Y', meaning))):
        relv = int(mrel.group(1), 16) if mrel else int(mrelv.group(1), 16)
        blk = block_from_keywords(meaning + ' ' + nm)
        if blk is None and wf == 'WF10':
            blk = 'DISP'
        if blk:
            key = 'R:%s:0x%X' % (blk, relv)
            e = ent_for(key, 'MMIO_REL', 'MMIO', blk)
            e['rel'] = relv
            e['rows'].append(r)
            e['names'][nm] += 1
            e['conf'][conf] += 1
            wb, wraw = norm_width(r['bits'])
            if wb: e['bits'][wb] += 1
            if r['bits'].strip(): e['width_raw'][r['bits'].strip()] += 1
            e['file_offsets'].add(r['file_offset'].strip())
            e['vas'].add(r['va'].strip())
            continue
    # CCU registers named without address: CLKSTOPn / CLKSELn / PLLCNTn / CRDMNn
    mccu = re.match(r'^(CLKSTOP|CLKSEL|PLLCNT|CRDMN)(\d+)$', nm)
    if mccu:
        pre, num = mccu.group(1), int(mccu.group(2))
        STOP = {1: 0xA0, 2: 0xA4, 4: 0xAC, 7: 0xB8, 8: 0xBC, 11: 0xC8, 13: 0xD0, 14: 0xD4}
        relv = None
        if pre == 'CLKSTOP':
            relv = STOP.get(num)
        elif pre == 'CLKSEL':
            relv = (num - 1) * 4
        elif pre == 'PLLCNT':
            relv = 0x40 + (num - 1) * 4
        elif pre == 'CRDMN':
            relv = 0x4110 + (num - 1) * 0x10
        if relv is not None:
            key = 'R:CCU:0x%X' % relv
            e = ent_for(key, 'MMIO_REL', 'MMIO', 'CCU')
            e['rel'] = relv
            e['rows'].append(r)
            e['names'][nm] += 1
            e['conf'][conf] += 1
            wb, wraw = norm_width(r['bits'])
            if wb: e['bits'][wb] += 1
            if r['bits'].strip(): e['width_raw'][r['bits'].strip()] += 1
            e['file_offsets'].add(r['file_offset'].strip())
            e['vas'].add(r['va'].strip())
            continue
    # explicit table/struct spaces
    kind, space, block = 'FIELD', 'FIELD', None
    key = None
    msdm = re.match(r'^SDM(?:\[\])?\.(.+)$', nm)
    if msdm:
        fld = msdm.group(1)
        nm = 'SDM.' + fld
        kind, space, block, key = 'STRUCT_FIELD', 'STRUCT', 'SDM', 'S:SDM:' + fld
    elif nm in ('SDM_ENTRY', 'SDM[]', 'SDM_ARRAY') or nm.startswith('SDM['):
        kind, space, block, key = 'TABLE', 'STRUCT', 'SDM', 'T:SDM_ARRAY'
    elif nm.startswith('TG_VFR'):
        kind, space, block, key = 'TABLE', 'TABLE', 'TG', 'T:TG_VFR_TABLE'
    elif nm.startswith('TG_INDEX'):
        kind, space, block, key = 'TABLE', 'TABLE', 'TG', 'T:TG_INDEX'
    elif nm.startswith('TG_REC'):
        kind, space, block, key = 'TABLE', 'TABLE', 'TG', 'T:TG_RECORD_ARRAY'
    elif re.match(r'^VdOut(\[\])?\+0x', nm):
        kind, space, block = 'STRUCT_FIELD', 'STRUCT', 'VdOut'
        off = re.search(r'\+0x([0-9A-Fa-f]+)', nm).group(1)
        key = 'S:VdOut:0x%s' % off.upper()
    elif nm.startswith('MQ_') or nm.startswith('MOVIE_QUALITY'):
        kind, space, block, key = 'TABLE', 'TABLE', 'TG', 'T:MOVIE_QUALITY_CONTAINER'
    elif nm.startswith('PD_NAME_TABLE'):
        kind, space, block, key = 'TABLE', 'TABLE', 'PMU', 'T:PD_NAME_TABLE'
    elif nm.startswith('RTOS_RES_TABLE'):
        kind, space, block, key = 'TABLE', 'TABLE', 'RTOS', 'T:RTOS_RES_TABLE'
    elif nm.startswith('PMUCRSC'):
        kind, space, block = 'STRUCT_FIELD', 'STRUCT', 'PMU'
        key = 'S:PMUCRSC:' + nm
    elif nm.startswith('ipcufs') or nm.startswith('struct ipcufs'):
        kind, space, block, key = 'STRUCT_FIELD', 'STRUCT', 'IPC', 'S:IPC:' + nm
    elif re.match(r'^(eep|EEP)', nm):
        kind, space, block, key = 'EEPROM_FIELD', 'EEPROM', 'EEPROM', 'E:' + nm
    elif nm.startswith('CNR'):
        kind, space, block, key = 'EEPROM_FIELD', 'EEPROM', 'CNR', 'E:' + nm
    elif nm.startswith('USB'):
        kind, space, block = 'FIELD', 'PHY_REG', 'USB'
        key = 'P:USB:' + nm
    elif re.match(r'^(ESR_EL|ELR_EL|SPSR_EL|MPIDR_EL|SCR_EL|VBAR_EL|CNTFRQ_EL)', nm):
        kind, space, block, key = 'SYSREG', 'SYSREG', 'ARM', 'Y:' + nm
    elif FIELD_PREFIX.match(nm):
        key = 'F:%s:%s' % (norm_block_hint(nm), nm)
        kind, space, block = 'FIELD', 'FIELD', norm_block_hint(nm)
    else:
        # keep only whitelisted-ish names that look like registers and have a location
        if not (r['va'].strip() or r['file_offset'].strip() not in ('', '0x0', '0')):
            dropped['analysis_label'] += 1
            continue
        if NONFIELD.search(meaning) or re.search(r'函数|API|字符串', meaning):
            dropped['nonfield'] += 1
            continue
        if re.match(r'^[A-Z][A-Za-z0-9_]*$', nm) and len(nm) >= 4:
            kind, space, block, key = 'FIELD', 'FIELD', 'UNKNOWN', 'F:UNKNOWN:' + nm
        else:
            dropped['nonfield'] += 1
            continue
    e = ent_for(key, kind, space, block)
    e['rows'].append(r)
    e['names'][nm] += 1
    e['conf'][conf] += 1
    wb, wraw = norm_width(r['bits'])
    if wb: e['bits'][wb] += 1
    if r['bits'].strip(): e['width_raw'][r['bits'].strip()] += 1
    e['file_offsets'].add(r['file_offset'].strip())
    e['vas'].add(r['va'].strip())

print('entities', len(ents))
print('dropped', dropped.most_common())

# ---- CCU child fields (gates / dividers / muxes) -------------------
def gate_token(meaning):
    m = re.search(r'门控\s+([A-Za-z_][\w]*)', meaning)
    if m:
        return m.group(1)
    m = re.search(r'分频器\s+([A-Za-z0-9_]+)', meaning)
    if m:
        return m.group(1)
    m = re.search(r'时钟选择器\s+([A-Za-z0-9_]+)', meaning)
    if m:
        return m.group(1)
    return None

def block_from_keywords(text):
    order = [
        ('R2Y', r'\bR2Y\b'), ('CNR', r'\bCNR\b|色度降噪'), ('3DNR', r'\b3DNR\b'), ('WNR', r'\bWNR\b'),
        ('LTM', r'\bLTM\b'), ('YSPR', r'\bYSPR\b'), ('LUT', r'\bLUT\b'), ('CC2', r'\bCC2\b'),
        ('MONI', r'\bMONI\b'), ('DISP', r'\bDISP\b|IM_DISP|L0YHGA|FHSIZE|OVSIZE|OHSIZE|CLBDT'),
        ('LVDS', r'\bLVDS\b'), ('TG', r'\bTG\b|TG_VFR|TG_INDEX|TG_REC'), ('SDM', r'\bSDM\b'),
        ('CE', r'\bCE\b|CE_AREA'), ('CCU', r'\bCCU\b|CLKSTOP|CLKSEL|PLLCNT|CRDMN'),
        ('PMU', r'\bPMU\b|PD_ON|PD_OFF|PD_STATUS|PMUCRSC'), ('I2C', r'\bI2C\b'),
        ('I3C', r'\bI3C\b'), ('AVIO', r'\bAVIO\b'), ('CRUS', r'\bCRUS\b'), ('Codec', r'\bCodec\b'),
        ('SD', r'\bSD[12]?\b|UHS'), ('NAND', r'\bNAND\b'), ('USB', r'\bUSB\b|PTP'),
        ('eMMC', r'\beMMC\b'), ('SYSREG', r'EL[0-3]\b'), ('EXIF', r'\bEXIF\b|IFD'),
        ('DNG', r'\bDNG\b|RW2'), ('DFS', r'\bDFS\b|ipcufs'),
    ]
    for blk, pat in order:
        if re.search(pat, text, re.I):
            return blk
    return None

def norm_block_hint(nm):
    for blk, pat in [('MISC_TOP', r'misc_top|MISC_TOP'),
                     ('LTM', r'\bLTM\b'),
                     ('R2Y', r'R2Y'), ('DISP', r'DISP|L0YHGA|L0CHGA|LISIZE|LIDT|FHSIZE|HSP0|THSIZE|OVSIZE|OHSIZE|CLBDT|HDLY|VDLY|HBLK'),
                     ('MONI', r'MONI'), ('LVDS', r'LVDS'), ('CE', r'CE_AREA'),
                     ('CCU', r'CLKSTOP|CLKSEL|PLLCNT|CRDMN|CCU'), ('PMU', r'PMU|PD_|DD_PMU|ERR_INVALID_PD|ERR_TIMEOUT|ERR_SEM'),
                     ('I2C', r'I2C'), ('I3C', r'I3C'), ('AVIO', r'AVIO'), ('CRUS', r'CRUS|AudioICIf'),
                     ('SD', r'\bSD[12]|UHS|ACMD|^CMD'), ('USB', r'USB'), ('IPC', r'AF_UNIX|ICC|IPCU'),
                     ('TG', r'TG_|BIGCFG|MQ_|MOVIE_QUALITY|ims'), ('SDM', r'SDM')]:
        if re.search(pat, nm):
            return blk
    return 'UNKNOWN'

childs = []
for key, e in list(ents.items()):
    if e['kind'] != 'MMIO_REL' or e['block'] != 'CCU':
        continue
    groups = defaultdict(list)
    for r in e['rows']:
        tok = gate_token(r['meaning'])
        if not tok:
            continue
        wb, _ = norm_width(r['bits'])
        if not wb or wb > 4:
            continue
        groups[(r['bits'].strip(), tok)].append(r)
    for (bits_raw, tok), rs in groups.items():
        wb, _ = norm_width(bits_raw)
        ck = '%s#%s#%s' % (key, bits_raw.replace(' ', ''), tok)
        c = ent_for(ck, 'MMIO_FIELD', 'MMIO', 'CCU')
        c['rows'].extend(rs)
        pname = e['names'].most_common(1)[0][0] if e['names'] else 'CCU+0x%X' % e['rel']
        bitnum = re.sub(r'[^0-9]', '', bits_raw)
        c['names']['%s.%s[%s]' % (pname, tok, bitnum)] += len(rs)
        c['bits'][wb] += len(rs)
        c['width_raw'][bits_raw] += len(rs)
        c['rel'] = e['rel']
        c['parent'] = key
        c['tok'] = tok
        c['bits_raw'] = bits_raw
        for r in rs:
            c['conf'][r['confidence'].strip()] += 1
        childs.append(ck)
print('CCU child fields', len(childs))

# ---- direction / writers / readers --------------------------------
for e in ents.values():
    w_all, r_all, p_all = set(), set(), set()
    dirs = Counter()
    for r in e['rows']:
        meaning = r['meaning']
        text = meaning + ' ；' + r['evidence']
        w, rd, p = extract_refs(text)
        w_all |= w; r_all |= rd; p_all |= p
        # row-level accessor location
        va = hx(r['va'])
        if va is not None and is_code(va):
            wd = '写' in meaning
            rr = '读' in meaning
            if not wd and not rr and re.search(r'shift=|mask=|终值|首遍|门控|分频器|时钟选择器', meaning):
                w_all.add(('code', va))
            elif wd and not rr:
                w_all.add(('code', va))
            elif rr and not wd:
                r_all.add(('code', va))
            else:
                p_all.add(('code', va))
        if '写' in meaning: dirs['W'] += 1
        if '读' in meaning: dirs['R'] += 1
    e['writers'] = w_all; e['readers'] = r_all; e['code_refs'] = p_all
    if w_all and r_all: e['dir'] = 'R/W'
    elif w_all: e['dir'] = 'W'
    elif r_all: e['dir'] = 'R'
    else: e['dir'] = '未定'
    e['dirs'] = dirs

def fmt_ref(ref, comp_hint=''):
    kind, a = ref
    if kind == 'file':
        return 'file:0x%X' % a
    return '0x%X' % a

# ---- canonical name / status --------------------------------------
OVERRIDE = {
    'R:DISP:0x1470': ('CLBDT[12]', 'conflict-resolved', '446 E1 / 445 §2.2：+0x1470=Color Bar 第12字，不是 OVSIZE'),
    'R:DISP:0x1474': ('CLBDT[13]', 'conflict-resolved', '446 E2：+0x1474=CLBDT[13]，不是 OHSIZE'),
    'R:DISP:0x1328': ('OVSIZE', 'canonical', '445 §2.3：+0x1328=OVSIZE（垂直），live 640'),
    'R:DISP:0x132C': ('OHSIZE', 'canonical', '445 §2.3：+0x132C=OHSIZE（水平），live 960'),
    'R:PMU:0x0': ('PMU_CMD', 'canonical', 'bits[15:8]=0xAA 命令头，bits[1:0]=ON/OFF flags'),
    'R:PMU:0x20': ('PMU_PD_ON', 'canonical', 'ON 请求掩码，每 bit 一个 PD'),
    'R:PMU:0x40': ('PMU_PD_OFF', 'canonical', 'OFF 请求掩码，每 bit 一个 PD'),
    'R:PMU:0x18': ('PMU_PD_STATUS', 'canonical', 'PD 状态位图，每 bit 一个 PD'),
    'R:PMU:0x80': ('PMU_PD_ORDER', 'conflict-resolved', '旧行 register=0x0DFF0800 为笔误；loader1 08201F8C: mov #0xF080 + movk #0xDFF ⇒ 0x0DFFF080'),
}
for key, e in ents.items():
    if key in OVERRIDE:
        cname, status, note = OVERRIDE[key]
        e['canonical'], e['status'], e['note'] = cname, status, note
        e['aliases'] = [n for n in e['names'] if n != cname]
        continue
    names = [(n, c) for n, c in e['names'].items() if n and n not in GENERIC]
    if names:
        def score(item):
            n, c = item
            s = 0.0
            if re.match(r'^0x', n): s -= 5
            if ' ' in n: s -= 1.5
            if re.search(r'[A-Za-z]', n): s += 2
            if re.match(r'^[A-Z_][A-Z0-9_.\[\]]+$', n): s += 2
            if re.search(r'—|未解|窗口|块头|保留|表$|模型|结论', n): s -= 4
            if len(n) > 44: s -= 2
            s += min(c, 6) * 0.4
            return s
        names.sort(key=score, reverse=True)
        cname = names[0][0]
        e['canonical'] = cname
        e['aliases'] = [n for n, c in names if n != cname]
        e['status'] = 'canonical'
        e['note'] = ''
    else:
        e['aliases'] = []
        e['status'] = 'unnamed'
        if e['rel'] is not None:
            e['canonical'] = '%s+0x%X（未命名）' % (e['block'], e['rel'])
        elif e['addrs']:
            e['canonical'] = '0x%08X（未命名）' % min(e['addrs'])
        else:
            e['canonical'] = e['names'].most_common(1)[0][0] if e['names'] else 'UNNAMED'
        if e['rows']:
            e['note'] = (e['rows'][0]['meaning'].strip()[:110])

# DISP Color Bar block: 0x105ECA0 = IM_DISP_Set_Color_Bar writes CLBDT[0..15] to +0x1440..+0x147C (445 §2.2)
for key, e in ents.items():
    if key.startswith('R:DISP:0x14') and e['rel'] is not None and 0x1440 <= e['rel'] <= 0x147C and (e['rel'] - 0x1440) % 4 == 0:
        idx = (e['rel'] - 0x1440) // 4
        e['canonical'] = 'CLBDT[%d]' % idx
        e['status'] = 'conflict-resolved' if idx in (12, 13) else 'canonical'
        e['bits'] = Counter({32: 1})
        e['width_raw'] = Counter({'u32': 1})
        e['note'] = '445 §2.2：0x105ECA0=IM_DISP_Set_Color_Bar 把 16×u32 写到 +0x1440..+0x147C = CLBDT[0..15]；不是输出 timing/OVSIZE'

# ------- table / struct metadata notes ------------------------------
TABLE_INFO = {
    'T:SDM_ARRAY': ('SDM 模式结构体数组（24×0xC0 B，按 slot 排列；id→slot 有置换；id→指针表见 SDM_PTR_TABLE）', '0x20C3120 file / 0x1_1EAF9120 VA'),
    'T:TG_VFR_TABLE': ('TG VFR 表（103×24 B：mode/fps×100/p1/p2）', '0x20C4D60'),
    'T:TG_INDEX': ('TG 索引表（79×16 B：mode/fps×100/参数记录 VA）', '0x20C4870'),
    'T:TG_RECORD_ARRAY': ('TG 参数记录数组（78×40 B：clock/flag_a/HD/HD2/VD/linebase/ext/flag_b）', '0x20BD1B0'),
    'T:MOVIE_QUALITY_CONTAINER': ('影片质量容器（18×16 B {行表指针,行数}；行 24 B）', '0x209EBB8'),
    'T:PD_NAME_TABLE': ('PD 名称表（PD0..PD31 名称串 + 指针槽；32 个 PD）', 'file 0x1D2D258 / 指针数组 0x114A8A0'),
    'T:RTOS_RES_TABLE': ('RTOS 外设/中断资源表（330 项×40 B：+0x00 id/+0x08 ptr/+0x10 flags/+0x18 cnt/+0x20 name）', '0x0A6728'),
    'T:SDM_PTR_TABLE': None,
}
for key, e in ents.items():
    if key in TABLE_INFO and TABLE_INFO[key]:
        desc, loc = TABLE_INFO[key]
        e['note'] = (e['note'] + '；' if e['note'] else '') + desc + '；位置 ' + loc
        e['space'] = e['space'] if e['space'] != 'FIELD' else 'TABLE'

# ------- CSV --------------------------------------------------------
COLS = ['field_id', 'canonical_name', 'block', 'space', 'offset', 'offset_kind',
        'width_bits', 'width_raw', 'direction', 'writers', 'readers', 'aliases',
        'address_instances', 'n_rows', 'confidence', 'evidence_rids', 'status', 'notes']

def best_conf(c):
    for k in ('◆', '◇', '○'):
        if c.get(k):
            return k
    return '○'

def addr_text(e):
    if e['addrs']:
        aa = sorted(e['addrs'])
        if len(aa) == 1:
            return '0x%08X' % aa[0]
        return ' '.join('0x%08X' % x for x in aa[:8]) + (' …' if len(aa) > 8 else '')
    return ''

def offset_text(e):
    if e['space'] == 'EEPROM':
        m = re.search(r'(eep_fix\+\S+|CNR[^+]*\+0x[0-9A-Fa-f]+)', e.get('canonical', ''))
        if m:
            return m.group(1)
    if e['rel'] is not None:
        return '+0x%X' % e['rel']
    if e['addrs']:
        return '0x%08X' % min(e['addrs'])
    # file offset / VA of table
    fos = sorted({hx(x) for x in e['file_offsets'] if hx(x) not in (None, 0)})
    if fos:
        return 'file 0x%X' % fos[0]
    vas = sorted({hx(x) for x in e['vas'] if hx(x) is not None})
    if vas:
        return '0x%X' % vas[0]
    return ''

def offset_kind(e):
    if e['rel'] is not None:
        return 'block_rel'
    if e['addrs']:
        return 'abs_addr'
    if any(hx(x) not in (None, 0) for x in e['file_offsets']):
        return 'file_offset'
    if any(hx(x) is not None for x in e['vas']):
        return 'va'
    return 'name'

def width_text(e):
    if e['bits']:
        return max(e['bits'])
    return ''

def width_raw_text(e):
    if e['width_raw']:
        return ' / '.join(k for k, v in e['width_raw'].most_common(2))
    return ''

def refs_text(e, which):
    refs = sorted(e[which])
    if not refs:
        return ''
    return '; '.join(fmt_ref(x) for x in refs[:8]) + (' …' if len(refs) > 8 else '')

out_rows = []
missing = [k for k, e in ents.items() if 'canonical' not in e]
print('MISSING canonical:', len(missing), missing[:5])
for i, (key, e) in enumerate(sorted(ents.items(), key=lambda kv: (kv[1]['block'] or '', kv[1]['canonical'] or '')), 1):
    if e['block'] == 'UNKNOWN' and e['space'] == 'FIELD':
        continue
    if e.get('canonical', '').startswith('ipcufs_') and not any(hx(x) not in (None, 0) for x in e['file_offsets']):
        continue
    if e.get('canonical', '').startswith('CNR reader'):
        continue
    if e['space'] == 'FIELD' and re.search(r'(API|_Set|_Get|_Init|_Send|_Recv|_Start|_Stop|_Open|_Read|_Write|_Ctrl|_Initialize)', e.get('canonical', '')):
        continue
    if e.get('kind') == 'MMIO_FIELD':
        pass
    rid_rows = []
    for r in e['rows']:
        rid_rows.append((0 if r['confidence'].strip() == '◆' else 1, r['rid']))
    rid_rows.sort()
    rids = []
    for _, rid in rid_rows:
        if rid not in rids:
            rids.append(rid)
    out_rows.append({
        'field_id': key,
        'canonical_name': e['canonical'],
        'block': e['block'],
        'space': e['space'],
        'offset': offset_text(e),
        'offset_kind': offset_kind(e),
        'width_bits': width_text(e),
        'width_raw': width_raw_text(e),
        'direction': e['dir'],
        'writers': refs_text(e, 'writers'),
        'readers': refs_text(e, 'readers'),
        'aliases': ' | '.join(e['aliases'][:8]),
        'address_instances': addr_text(e),
        'n_rows': len(e['rows']),
        'confidence': best_conf(e['conf']),
        'evidence_rids': ';'.join(rids[:8]) + (' …' if len(rids) > 8 else ''),
        'status': e['status'],
        'notes': '；'.join([x for x in ([e['note']] + e.get('note_extra', [])) if x]),
    })

with open(OUT + r'\canonical_fields.csv', 'w', encoding='utf-8-sig', newline='') as f:
    w = csv.DictWriter(f, fieldnames=COLS)
    w.writeheader()
    w.writerows(out_rows)

print('wrote canonical_fields.csv rows', len(out_rows))
print('by space', Counter(r['space'] for r in out_rows).most_common())
print('by status', Counter(r['status'] for r in out_rows).most_common())
print('by direction', Counter(r['direction'] for r in out_rows).most_common())
print('with writers', sum(1 for r in out_rows if r['writers']), 'with readers', sum(1 for r in out_rows if r['readers']))
print('UNKNOWN block', sum(1 for r in out_rows if r['block'] == 'UNKNOWN'))
print('unnamed', sum(1 for r in out_rows if r['status'] == 'unnamed'))

# review dump: entities with multiple names
with open(OUT + r'\review_names.txt', 'w', encoding='utf-8') as f:
    for key, e in ents.items():
        if len(set(e['names'])) > 1:
            f.write('%s | %s | %s | n=%d | names=%s\n' % (key, e['block'], e['canonical'],
                    len(e['rows']), ' ; '.join('%s(%d)' % (n, c) for n, c in e['names'].most_common())))
print('wrote review_names.txt')
