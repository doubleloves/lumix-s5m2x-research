# -*- coding: utf-8 -*-
"""AUD-09/04: independent verification of WF09 RCP / bitrate / ring / ustream claims."""
import csv, struct, sys, re
sys.stdout.reconfigure(encoding='utf-8')
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM
from collections import Counter, defaultdict

APP = r'work\compress_pr_app.bin'
PB3 = r'work\upd_tools\out\v27_plain\09_postboot3_r.bin'
APPBASE = 0x11CA36000
PB3BASE = 0x11F416000
app = open(APP, 'rb').read()
pb3 = open(PB3, 'rb').read()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)


def dis(data, fo, n, base, label=''):
    print('\n=== %s file 0x%X VA 0x%X ===' % (label, fo, fo + base))
    for i in md.disasm(data[fo:fo + n], fo + base):
        print('0x%X: %-8s %s' % (i.address, i.mnemonic, i.op_str))


print('#### 1. RCP full-table counts / unresolved ids')
rows = list(csv.DictReader(open(r'analysis\443-data\09g-video\evidence\rcp_full.csv', encoding='utf-8')))
print('rcp_full.csv rows =', len(rows), 'by seg =', Counter(r['seg'] for r in rows))

# re-walk the tables to find ids with name-only / block-only / neither
NAME_TAB = 0x116D524
NAME_STUB = 0x149FF4
SEGS = [('A', 0x0001, 0x0242, 0x116BC00, 0x141084),
        ('B', 0x1001, 0x1240, 0x116C084, 0x1410B8),
        ('C', 0x2001, 0x20BA, 0x116C504, 0x1410EC),
        ('D', 0x3001, 0x3094, 0x116C678, 0x14111C)]


def u16(o): return struct.unpack_from('<H', app, o)[0]
def u32(o): return struct.unpack_from('<I', app, o)[0]
def q(o): return struct.unpack_from('<Q', app, o)[0]


def stub_target(stub_off):
    a = u32(stub_off); b = u32(stub_off + 4)
    if a & 0x9F000000 != 0x90000000: return None, 'no-adrp'
    if b & 0xFFC00000 != 0xF9400000: return None, 'no-ldr'
    imm = ((a >> 29) & 3) | (((a >> 5) & 0x7FFFF) << 2)
    if imm & (1 << 20): imm -= 1 << 21
    page = ((APPBASE + stub_off) & ~0xFFF) + (imm << 12)
    slot = page + ((b >> 10) & 0xFFF) * 8
    fo = slot - APPBASE
    if not (0 <= fo < len(app) - 8): return None, 'slot-range'
    return q(fo), None


def name_for(idv):
    off = u16(NAME_TAB + (idv - 1) * 2)
    if off == 0: return None
    va, err = stub_target(NAME_STUB + off * 4)
    if err or not va: return None
    fo = va - APPBASE
    if not (0 <= fo < len(app)): return None
    end = app.find(b'\x00', fo)
    return app[fo:end].decode('latin1', 'replace')


def block_for(idv):
    for tag, lo, hi, tab, stub0 in SEGS:
        if lo <= idv <= hi:
            off = u16(tab + (idv - lo) * 2)
            if off == 0: return None, tag, 'off0'
            rec, err = stub_target(stub0 + off * 4)
            if err or not rec: return None, tag, err or 'no-rec'
            rfo = rec - APPBASE
            if not (0 <= rfo < len(app) - 0x30): return None, tag, 'rec-range'
            return rec, tag, None
    return None, None, 'outside'


all_ids = set()
for tag, lo, hi, tab, stub0 in SEGS:
    all_ids.update(range(lo, hi + 1))
name_only = block_only = both = neither = 0
unres = defaultdict(list)
for idv in sorted(all_ids):
    nm = name_for(idv)
    rec, tag, reason = block_for(idv)
    if nm and rec: both += 1
    elif nm: name_only += 1; unres[tag].append((idv, 'name-only', nm))
    elif rec: block_only += 1; unres[tag].append((idv, 'block-only', None))
    else: neither += 1; unres[tag].append((idv, 'neither:' + str(reason), None))
print('ids with name+block=%d name-only=%d block-only=%d neither=%d' % (both, name_only, block_only, neither))
for tag in 'ABCD':
    print(' seg %s unresolved %d : %s' % (tag, len(unres[tag]), unres[tag][:6]))
# how many entries in name pointer arrays
print('name pointer array A (file 0x14DFA0) first/last:', hex(q(0x14DFA0)), hex(q(0x14DFA0 + 1357 * 8)))
print('name pointer array B (file 0x14E038) first/last:', hex(q(0x14E038)), hex(q(0x14E038 + 1338 * 8)))

print('\n#### 2. RCP field distributions (from rcp_full.csv)')
def I(r, k):
    v = r[k]
    return int(v) if v != '' else 0

# family by name token
def fam(n):
    n = n.upper()
    if 'PRORES_RAW' in n or 'RAW_29' in n or 'RAW_25' in n: return 'RAW'
    if 'PRORES' in n: return 'PRORES'
    if 'HEVC' in n: return 'HEVC'
    if 'AVC' in n: return 'AVC'
    if 'QOS' in n: return 'QOS'
    return 'OTHER'

print('B0 by seg:', Counter((r['seg'], I(r, 'B0')) for r in rows))
print('B1 by seg:', Counter((r['seg'], I(r, 'B1')) for r in rows).most_common(12))
print('A1 distinct:', Counter(I(r, 'A1') for r in rows).most_common())
print('C15 distinct:', Counter(I(r, 'C15') for r in rows).most_common())
print('C20 nonzero:', sum(1 for r in rows if I(r, 'C20')), 'by fam:', Counter(fam(r['name']) for r in rows if I(r, 'C20')))
print('C21 nonzero:', sum(1 for r in rows if I(r, 'C21')), 'by fam:', Counter(fam(r['name']) for r in rows if I(r, 'C21')))
print('C22 nonzero:', [(r['id'], r['name'], I(r, 'C22'), I(r, 'C23')) for r in rows if I(r, 'C22')])
print('C23 nonzero:', [(r['id'], r['name'], I(r, 'C22'), I(r, 'C23')) for r in rows if I(r, 'C23')])
print('C20 values:', Counter(I(r, 'C20') for r in rows if I(r, 'C20')).most_common())
print('C21 values:', Counter(I(r, 'C21') for r in rows if I(r, 'C21')).most_common())
print('A0 multiple of 1MiB:', sum(1 for r in rows if I(r, 'A0') and I(r, 'A0') % 0x100000 == 0), '/ non-zero', sum(1 for r in rows if I(r, 'A0')))
print('A2 multiple of 1MiB:', sum(1 for r in rows if I(r, 'A2') and I(r, 'A2') % 0x100000 == 0), '/ non-zero', sum(1 for r in rows if I(r, 'A2')))
print('A3 multiple of 1MiB:', sum(1 for r in rows if I(r, 'A3') and I(r, 'A3') % 0x100000 == 0), '/ non-zero', sum(1 for r in rows if I(r, 'A3')))
# B0 by family
print('B0 by family:', Counter((fam(r['name']), I(r, 'B0')) for r in rows).most_common(12))

print('\n#### 3. bitrate formula at app file 0x151270 (VA 0x1_1CB87270)')
dis(app, 0x151270, 0x140, APPBASE, 'consumer 0x1CB87270')
for pat in (0x5B8D800, 0x5F5E100, 0x11E8, 0x121C, 0x125C):
    print('search imm', hex(pat), 'as movz/movk:',
          [hex(i) for i in range(0x151270, 0x1513C0, 4)
           if struct.unpack_from('<I', app, i)[0] == pat])

print('\n#### 4. loader1 video ring descriptor')
L1 = r'work\upd_tools\out\v27_plain\01_loader1.bin'
l1 = open(L1, 'rb').read()
dis(l1, 0x4A0, 0x60, 0x081FF800, 'loader1 ring desc')
print('qwords at file 0x4CC..0x4F4:', [hex(struct.unpack_from('<Q', l1, 0x4CC + 8 * i)[0]) for i in range(6)])

print('\n#### 5. postboot3 symbol strings at claimed file offsets')
for fo, expect in [(0x5794D8, 'StcRingPointer'), (0x5795F0, 'StcRingbuffer'),
                   (0x5652B0, 'StcRingBufferManager'), (0x555750, 'analyzeUstreamHeader'),
                   (0x5555F0, 'get32bitVal'), (0x5556C8, 'searchUstreamPacket'),
                   (0x555648, 'analyzeSpsPps')]:
    end = pb3.find(b'\x00', fo)
    print('file 0x%X -> %r' % (fo, pb3[fo:end].decode('latin1', 'replace')))
print('start codes at 0x555738..0x555750:', pb3[0x555730:0x555760].hex())

print('\n#### 6. StcRingPointer / StcRingbuffer method bodies (postboot3)')
dis(pb3, 0x271E80, 0x60, PB3BASE, 'StcRingPointer ctor 0x1F686E80')
dis(pb3, 0x271E50, 0x30, PB3BASE, 'StcRingPointer ctor2 0x1F686E50')
dis(pb3, 0x2711AC, 0x120, PB3BASE, 'StcRingbuffer methods 0x2711AC')
dis(pb3, 0x2711AC, 0, PB3BASE)
print('file 0x2711AC..0x27198C strings/bytes:', pb3[0x2711AC:0x27198C].hex()[:120])

print('\n#### 7. ustream analyze/getter')
dis(pb3, 0x1E0E00, 0x2C0, PB3BASE, 'get32bitVal/search/analyze')
dis(pb3, 0x1E1400, 0x120, PB3BASE, 'frame getter 0x1F5F7470')
dis(pb3, 0x1E6970, 0x100, PB3BASE, 'consumer 0x1E6970')

print('\n#### 8. VclRingBuffer')
dis(pb3, 0x180530, 0x120, PB3BASE, 'VclRingBuffer ctor/setRP/setWP')
