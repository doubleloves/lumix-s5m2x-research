"""Offline verification. Read project files only, never import acquisition code."""
import csv
import json
import re
import struct
from collections import Counter
from pathlib import Path

import capstone as cs

if not __debug__:
    raise SystemExit('Run without -O to retain checks')
HERE = Path(__file__).resolve().parent
ROOT = next(d for d in HERE.parents if (d/'work/compress_pr_app.bin').is_file())
W = ROOT / 'work'
PKG = ROOT / 'analysis/443-S5M2X_V27_交付包'
REV = PKG / '37_参数复核20261215'
IDS = {'SEN-0014': '未决', 'SEN5-0060': '限定', 'SEN5-0061': '差异',
       'SEN5-0080': '未决', 'AF2-0017': '限定'}


def rows(path):
    with path.open(encoding='utf-8-sig', newline='') as handle:
        yield from csv.DictReader(handle)


def load(path):
    return json.loads(path.read_text(encoding='utf-8-sig'))


def q(offset):
    return struct.unpack_from('<Q', app, offset)[0]


def ins(offset):
    op = next(dis.disasm(app[offset:offset + 4], offset))
    return op.mnemonic + ' ' + op.op_str


def check_ins(expect):
    for offset, text in expect.items():
        assert ins(offset) == text, (hex(offset), ins(offset), text)


src = [x for x in rows(REV / '全量逐项复核.csv') if x['RID'] in IDS]
assert Counter(x['RID'] for x in src) == Counter(IDS.keys())
for x in src:
    print(x['RID'], x['登记值'], x['原含义'])
app = (W / 'compress_pr_app.bin').read_bytes()
rt = (W / 'rtos_from_program.bin').read_bytes()
assert (len(app), len(rt)) == (36160000, 1726976)
dis = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_LITTLE_ENDIAN)

# Field names must be whole NUL-terminated identifiers, not substring matches.
fields = {m.start(): m.group().decode() for m in re.finditer(
    rb'(?<=\x00)H?FLCM_[A-Za-z0-9_]+(?=\x00)', rt)}
assert len(fields) == len(set(fields.values())) == 246
assert rt[0x18cc20:].startswith(b'FUNCTION_SW\0')
for p, start, last, holes in [('FLCM_', 0x18e8a8, 0x19039c, {0x18eace, 0x18f172}),
                               ('HFLCM_', 0x1903d0, 0x1918e8, set())]:
    names = {a: n for a, n in fields.items() if n.startswith(p)}
    slots = set(range(start, last + 1, 50))
    assert names.keys() == slots - holes
    assert all(rt[a:a+50] == fields.get(a, '').encode().ljust(50, b'\0') for a in slots)
    print(p, hex(start), hex(last), 'slots', len(slots), 'names', len(names),
          'offset mod 50', (start - 0x18cc20) % 50)
assert sum('50' in s or '60' in s for s in fields.values()) == 37
for hz in (50, 60):
    assert f'FLCM_FLCM_DET{hz}' in fields.values()
    assert f'HFLCM_HFLC_PARAMSET_{hz}HZ' in fields.values()
    for trig in ('COS', 'SIN'):
        for i in range(6):
            assert f'HFLCM_HFLC_{trig}TBL_{hz}HZ_{i}' in fields.values()
assert app.lower().count(b'flick') == 1 and app[0x1d2cc90:].startswith(b'sDriveInfo.eFlicker')

# Validate call index against app literals and actual indirect branch instructions.
calls = list(rows(REV / '03_ISP/calls.csv'))
old = list(rows(PKG / '23_ISP寄存器字典/registers_clean.csv'))


def dictionary(prefix, nsites, nkeys):
    sites = [x for x in calls if x['name'].startswith(prefix)]
    assert len(sites) == len({x['print_file'] for x in sites}) == nsites
    result = set()
    for x in sites:
        name = x['name']
        pos = q(int(x['name_slot'], 0)) - 0x11ca36000
        assert app[pos:pos + len(name) + 1] == name.encode() + b'\0'
        assert ins(int(x['print_file'], 0)) in ('br x5', 'blr x5')
        addr = q(int(x['pa_slot'], 0))
        if name.endswith('.AFTRG.word'):
            site = int(x['print_file'], 0)
            add = {0xfa3444: 0xfa3428, 0xfb3250: 0xfb3234}[site]
            assert addr == 0x16000000
            addr += ((struct.unpack_from('<I', app, add)[0] >> 10) & 4095) << 12
        assert addr == int(x['pa'], 0)
        result.add((addr, name))
    assert len(result) == len({a for a, _ in result}) == nkeys
    print(prefix, 'sites', nsites, 'unique', len(result))
    return dict(result)


check_ins({0xfa3428: 'add x2, x2, #0x22, lsl #12', 0xfa342c: 'ldr w3, [x0, #0x2000]',
           0xfa3424: 'add x0, x2, #0x20, lsl #12', 0xfb3234: 'add x2, x2, #0x24, lsl #12',
           0xfb3248: 'ldr w3, [x2]', 0xced2a0: 'bl #0x1096170', 0x1096198: 'b #0x1089bb0',
           0x1089bf8: 'bfxil w2, w1, #0, #3', 0x1089bfc: 'str w2, [x0, #0x1c]',
           0xcec934: 'cmp w15, #7', 0xcec93c: 'sub w4, w4, w3', 0xcec940: 'add w4, w4, #8',
           0xcec944: 'strb w4, [x0, #0x10]', 0xa13798: 'ldp w22, w21, [x2, #0x18]',
           0xa1379c: 'ldr w20, [x2, #0x20]'})
afpb = dictionary('IO_PRO.SEN.AFPB[', 24, 24)
dictionary('IO_PRO.STAT.FLCK[', 46, 46)
af = {}
for unit in range(2):
    prefix = f'IO_PRO.STAT.AF[{unit}].'
    base = 0x16022000 + unit * 0x2000
    block = dictionary(prefix, 538, 514)
    legacy = {int(x['addr'], 0): x['name'] for x in old if x['name'].startswith(prefix)}
    assert len(legacy) == 513 and block == {**legacy, base: prefix + 'AFGBAL.AFTRG.word'}
    assert block[base + 4].endswith('.AFPAEN.word')
    assert block[base + 12].endswith('._AFINTFLG.word')
    assert len({s.split('.')[3] for s in block.values() if '.AFWIN[' in s}) == 18
    assert len({s.split('.')[3] for s in block.values() if '.AFTIL[' in s}) == 2
    af.update(block)
assert all(af[a+0x2000] == n.replace('AF[0]', 'AF[1]') for a,n in af.items() if a < 0x16024000)
for folder, count in [('11_真机服务模式', 24), ('17_ISP页', 16)]:
    pages = list((PKG / folder).rglob('page_*.bin'))
    assert len(pages) == count
    for f in pages:
        start = int(f.stem[5:], 16)
        assert f.stat().st_size == 1024
        assert not any(start <= a < start + 1024 for a in af.keys() | afpb.keys())

# Only saved sample items, never the summaries or expected values.
samples = {}
for f in sorted((W / 'round11').glob('*.json')) + sorted((W / 'af_read').glob('*.json')):
    d = load(f)
    if not isinstance(d, dict) or d.get('tool') != 'af_read.py':
        continue
    assert d['mode'] == 'apply' and d['read_only'] and d['aborted'] is None
    items = [x for g in d['groups'] for x in g['items']]
    samples[f.stem] = {x['key']: x for x in items}
    assert not any(0x16022000 <= (x['pa'] or 0) < 0x16026000 for x in items)
    hits = [x for x in items if x['pa'] in afpb]
    assert len(hits) == (24 if f.stem == 'step0_default' else 0)
    print(f.name, d['timestamp'], 'requests', d['budget']['n48_used'], 'items', len(items),
          'non-null', sum(x['value'] is not None for x in items), 'read_errors', len(d['read_errors']))
    if f.stem == 'e1_req44_dto':
        assert len(d['read_errors']) == 1 and d['read_errors'][0][0] == 0x416ea6c70
    else:
        assert not d['read_errors']
    if hits:
        assert d['timestamp'] == '2026-12-15T10:48:38' and d['budget']['n48_used'] == 142
        assert len(items) == 118 and all(x['value'] is not None for x in items)
        assert sum(x['verdict'] == 'FAIL' for x in items) == 13
        assert Counter(x['verdict'] for x in hits) == {'OK': 12, 'INFO': 12}
        assert {x['pa'] for x in hits} == afpb.keys()
        for ch in range(4):
            group = sorted((x for x in hits if x['ch'] == ch), key=lambda x: x['pa'])
            assert all(x['width'] == 'u32' and x['pa'] == 0x1600e800 + ch*256 + x['off'] for x in group)
            assert [x['off'] for x in group] == [0,4,8,12,16,28]
            assert [x['value'] for x in group] == [2,0,0,2,1,0]
            print('AFPB', ch, [x['value'] for x in group])
extra = load(W / 'round11/step0_extra.json')
assert extra['n48'] == 26 and 'err' in extra['lastframe']
valid = [x for x in extra.values() if isinstance(x, dict) and 'u32' in x]
assert len(valid) == 26 and all(int.from_bytes(bytes.fromhex(x['hex']), 'little') == x['u32'] for x in valid)
assert extra['camAA0']['u32'] & 255 == 5
assert [samples['step0_default'][k]['value'] for k in ('t0_42','t0_46','cd8','ctx6f0')] == [18,7,0,1]
for tag in ('e1', 'e4'):
    data = samples[tag + '_req44_dto']
    for arm in 'AB':
        assert all(data[f'req44_req{arm}_{off}']['verdict'] == 'SKIP' for off in ('18', '1c', '20'))
        buf = bytes.fromhex(data['req44_stg'+arm]['value'])
        triple = struct.unpack_from('<III', buf, 24)
        assert len(buf) == 44 and (triple == (2,4,0 if arm == 'A' else 26) if tag == 'e1' else not any(buf))
        print(tag, 'staging', arm, triple)
late = samples['af_read_ldiv_20261215_214439']
assert (late['ldiv_mr_c4c5']['value'] >> 8) & 255 == late['ldiv_mr_f8']['value'] == 0
for arm in 'AB':
    vals = [late[f'ldiv_req{arm}_{off}']['value'] for off in ('0c', '18', '1c', '20')]
    assert vals == [0,2,4,0 if arm == 'A' else 10]
    print('idle request', arm, vals)

# Separate the five-entry mode template from the eight-entry diagnostic path.
sdm18 = next(r for r in rows(REV / '02_传感器/复算明细/sdm.csv') if r['id'] == '18')
vact = struct.unpack_from('<H', app, int(sdm18['file'], 0) + 0x40)[0]
assert vact == int(sdm18['u16_40']) == 1708
check_ins({0x97b54c: 'mov w20, #0x16d', 0x97b554: 'ldrh w19, [x0, #0x40]',
           0x97b558: 'lsr w19, w19, #1'})
baseline = (0x16d, vact >> 1)
check_ins({0x97b480: 'bl #0x73bca0', 0x73bca0: 'b #0x73c490', 0x73c4fc: 'bl #0x73bfe0',
           0x73c4d4: 'ldrh w2, [x19, #0x10]', 0x73c4e8: 'ldrh w2, [x19, #0x12]',
           0x73c52c: 'str w2, [x1, #0x10]', 0x73c3bc: 'ldr x0, [x0, #0x480]'})
assert q(0x73c550) == 0x10fa55a50
assert app[q(0x73c480)-0x11ca36000:].startswith(b'SMD, MSMD, LESS_Shut: %4x SHR: %4x %4x SVR: %4x %4x')
for ptr, commands in [(0x73c548, [3,34,35,36,37]), (0x73c460, [2,5,6,7,8,9,10,17])]:
    pos = q(ptr) - 0x10f926000
    got = [struct.unpack_from('<H', rt, pos + 4*i)[0] for i in range(len(commands))]
    assert got == commands
    print('ims', hex(pos), [hex(c) for c in got])
for i, off in enumerate((6,10,14,18)):
    assert ins(0x73c3b0-4*i) == f'ldrh w{i+2}, [x20, #{off if off < 10 else hex(off)}]'
for path, expected in [('el3run/v0.log', [(0,0)] + [baseline]*7),
                       ('el3run/v0b.log', [(0,0)]), ('s9portrun/probe_record.log', [(0,0)]*2)]:
    saved = []
    with (W / path).open(encoding='utf-8-sig') as handle:
        for line in handle:
            if '"r48"' not in line or '"0x40fa55a60"' not in line.lower():
                continue
            record = json.loads(line)
            assert record['ok'] is True and int(record['addr'], 0) == 0x40fa55a60
            saved.append(struct.unpack_from('<HH', bytes.fromhex(record['rx']), 5))
    assert saved == expected
    print(path, 'success', len(saved), Counter(saved))
assert 2156 + 761 + 4 == 2921 and 2156*80 + 761*736 + 16+32+40+72 == 732736

out = list(rows(HERE / 'rid.csv'))
assert len(out) == 5 and {x['rid']: x['result'] for x in out} == IDS
assert all(list(x) == ['rid','test','result','detail','source'] and all(x.values()) for x in out)
print('PASS', len(out), 'RID', Counter(IDS.values()))
