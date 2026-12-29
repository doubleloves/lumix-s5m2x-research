"""Read-only spot checks for two AE scene branches and local exposure metadata."""
import csv
import struct
from collections import Counter
from fractions import Fraction
from pathlib import Path
import capstone as cs

HERE = Path(__file__).resolve().parent
ROOT = next(d for d in HERE.parents if (d/'work/compress_pr_app.bin').is_file())
DETAIL = ROOT / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/07_照片/明细'
if not __debug__:
    raise RuntimeError('Assertions must be enabled')


def rows(path):
    with path.open(encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))


app = (ROOT / 'work/compress_pr_app.bin').read_bytes()
VA = 0x11CA36000
md = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_ARM)


def ptr(off):
    return struct.unpack_from('<Q', app, off)[0]


def check(off, *lines):
    code = list(md.disasm_lite(app[off:off+4*len(lines)], off))
    assert len(code) == len(lines), hex(off)
    for (addr, _, op, args), expected in zip(code, lines):
        assert f'{op} {args}'.strip() == expected, (hex(addr), op, args, expected)


assert len(app) == 36160000
for slot, off, name in [(0x313C98, 0x14F4620, b'ae_scn.c\0'),
                        (0x2FF120, 0x14F3FE8, b'ae_mon.c\0')]:
    assert ptr(slot) == VA+off and app.startswith(name, off)
assert ptr(0x313C88) == ptr(0x2FF0C0) == ptr(0x30D710) == 0x115CA5BD0
assert ptr(0x313C90) == 0x115BE2CC0
check(0x2FE110, 'adrp x21, #0x2ff000', 'ldr x20, [x21, #0xc0]')
check(0x2FE2BC, 'ldr x23, [x21, #0xc0]')
check(0x2FE318, 'mov x2, x24', 'mov x1, x19', 'mov x0, x22',
      'ldr w3, [x24, #0xc]', 'bl #0x310d10', 'ldp w1, w0, [x23, #0x90]', 'bl #0x319b50')
check(0x2FE340, 'ldr w1, [x23, #0x94]', 'ldr w0, [x24]', 'cmp w1, w0')
check(0x310D18, 'mov x19, x1')
check(0x310D2C, 'mov x21, x2')
check(0x310D70, 'adrp x0, #0x313000', 'str x0, [sp, #0x68]', 'ldr x0, [x0, #0xc88]')
check(0x310D8C, 'ldrb w0, [x19]', 'cmp w0, #6', 'str w0, [sp, #0x78]', 'b.ls #0x311110')
check(0x310DF4, 'ldr x0, [sp, #0x68]', 'ldr x0, [x0, #0xc88]',
      'str w23, [x0, #0x94]', 'str w20, [x21]')
check(0x310E30, 'ldr w0, [sp, #0x78]', 'cmp w0, #3', 'b.eq #0x310e18',
      'b.hi #0x311074', 'cmp w0, #1', 'b.eq #0x3110bc', 'b.ls #0x311144')
check(0x310EF0, 'ldrb w0, [x19, #0x1e]', 'cbz w0, #0x311b78', 'cmp w0, #2', 'b.eq #0x311210')
check(0x310F0C, 'tbz w0, #1, #0x312c80')
check(0x312C80, 'mov w6, #0', 'mov w0, #0xffff', 'str w0, [sp, #0x70]',
      'str wzr, [sp, #0xa4]', 'b #0x3127d0')

# The 288-byte block is exactly an outer product, including the zero border.
assert ptr(0x313CF0) == VA+0x14F4630
weights = struct.unpack_from('<144H', app, ptr(0x313CF0)-VA)
axis = (0, 3, 6, 11, 16, 16, 16, 16, 11, 6, 3, 0)
assert weights == tuple(a*b for a in axis for b in axis)
assert (sum(weights), weights.count(0), weights.count(256)) == (10816, 44, 16)
check(0x310F40, 'mov x25, #1', 'mov w0, #0xffff', 'mov w24, #0')
check(0x310F60, 'adrp x0, #0x313000', 'ldr x26, [x0, #0xcf0]')
check(0x310F74, 'add x25, x25, #1', 'cmp x25, #0x90', 'b.eq #0x312768',
      'add x2, x25, x25', 'ldrh w3, [x2, x26]', 'cbz w3, #0x310f74',
      'ldr x4, [x20, #0xc88]', 'ldr x0, [x4, #0x318]', 'ldrh w1, [x0, x2]')
check(0x310FBC, 'ldr x0, [x4, #0x320]', 'ldrh w0, [x0, x2]')
check(0x310FDC, 'ldr x4, [x4, #0x328]', 'ldrh w2, [x4, x2]')
for pc, reg in [(0x310FA0, 'w1'), (0x310FC8, 'w0'), (0x310FEC, 'w2')]:
    check(pc, f'mul {reg}, {reg}, w3', f'lsr {reg}, {reg}, #8')
check(0x31103C, 'cmp w0, w24', 'b.ls #0x310f74', 'and w1, w25, #0xffff',
      'mov w24, w0', 'str w1, [sp, #0x70]', 'b #0x310f74')
check(0x3127D8, 'ldr x0, [x0, #0xc90]', 'strh w6, [x0, #0x1e]',
      'strh w22, [x0, #0x1c]', 'ldrh w1, [sp, #0x70]', 'strh w1, [x0, #0x20]')

# The other branch takes a per-cell maximum before its adaptive second pass.
check(0x311084, 'cmp w0, #6', 'b.ne #0x310d9c', 'bl #0x30d5a0', 'mov w23, w0')
check(0x30D5A8, 'adrp x2, #0x30d000', 'ldr x0, [x2, #0x710]')
check(0x30D5E4, 'ldr x11, [x0, #0x318]', 'ldr x9, [x0, #0x320]', 'ldr x10, [x0, #0x328]')
check(0x30D618, 'cmp w4, w3', 'csel w6, w4, w3, hs', 'cmp w6, w1', 'b.lo #0x30d63c',
      'mov w1, w4', 'cmp w4, w3', 'b.hs #0x30d63c', 'add w0, w0, #1', 'mov w1, w3',
      'str w1, [x19, x2, lsl #2]', 'add w5, w5, w1', 'add x2, x2, #1',
      'cmp x2, #0x90', 'b.ne #0x30d5f8')
check(0x30D650, 'mov w20, #0x8e39', 'movk w20, #0x38e3, lsl #16',
      'umull x5, w5, w20', 'lsr x20, x5, #0x25', 'cmp w20, #0', 'csinc w20, w20, wzr, ne')
check(0x30D680, 'bl #0x319770', 'mov x3, x19', 'add x6, sp, #0x260',
      'mov w4, #0', 'and w0, w0, #0xff')
check(0x30D698, 'mov w1, #0x100', 'ldr w2, [x3]', 'sub w5, w2, w20',
      'tbnz w5, #0x1f, #0x30d6c0', 'lsl w1, w2, #8', 'udiv w1, w1, w20',
      'sub w1, w1, #0x100', 'mul w1, w1, w0', 'asr w1, w1, #8', 'add w1, w1, #0x100',
      'mul w1, w2, w1', 'add w4, w4, w1, lsr #8', 'add x3, x3, #4', 'cmp x6, x3',
      'b.ne #0x30d698', 'mov w0, #0x8e39', 'movk w0, #0x38e3, lsl #16',
      'umull x0, w4, w0', 'lsr x0, x0, #0x25')
assert 0x38E38E39*144 - (1 << 37) == 16 and 16*(2**32-1) < 2**37


def header(path):
    with path.open('rb') as stream:
        return stream.read(0x12000)


def ifd(buf, start):
    n, = struct.unpack_from('<H', buf, start)
    entries = {tag: (kind, count, value) for tag, kind, count, value in
               struct.iter_unpack('<HHII', buf[start+2:start+2+n*12])}
    assert len(entries) == n
    return entries


def exif(buf, base):
    offset, = struct.unpack_from('<I', buf, base+4)
    fields = ifd(buf, base+ifd(buf, base+offset)[0x8769][2])
    assert 0x9203 not in fields
    data = []
    for tag in (0x9207, 0x8822, 0xA402, 0xA406, 0x8827):
        kind, n, value = fields[tag]
        assert kind == 3 and n == 1
        data.append(value & 65535)
    for tag in (0x920A, 0x9204, 0x829A, 0x829D):
        kind, n, offset = fields[tag]
        assert n == 1 and kind == (10 if tag == 0x9204 else 5)
        data.append(Fraction(*struct.unpack_from('<ii' if kind == 10 else '<II', buf, base+offset)))
    return tuple(data)


def jpeg(buf, pos=0):
    assert buf[pos:pos+4] == b'\xff\xd8\xff\xe1'
    assert buf[pos+6:pos+16] == b'Exif\0\0II*\0'
    return exif(buf, pos+12)


raw = header(ROOT/'work/photos/P1074777.RW2')
assert raw[:4] == b'IIU\0'
preview = ifd(raw, struct.unpack_from('<I', raw, 4)[0])[0x2E][2]
samples = {'J': jpeg(header(ROOT/'work/photos/P1074903.JPG')), 'R1': jpeg(raw, preview)}
assert samples['R1'] == exif(raw, 0)
folder = ROOT/'work/sdcard_backup/LUMIX_20261209/DCIM/106_PANA'
for i, p in enumerate(sorted(folder.glob('P*.JPG')), 1):
    samples[f'B{i:02d}'] = jpeg(header(p))
assert len(samples) == 16 and all(v[:4] == (5, 2, 0, 0) for v in samples.values())
assert all(int(r['approved_numbers']) == 5 for r in rows(DETAIL/'directories.csv')
           if r['directory'] == 'Exif' and r['tag'] == '0x9207')
for r in rows(DETAIL/'samples.csv'):
    actual = samples[r['sample']]
    assert actual[4:6]+actual[7:] == tuple(Fraction(r[k]) for k in ('ISO','focal_mm','exposure_s','aperture'))
group = Counter(v[4] for k,v in samples.items() if k.startswith('B') and
                v[5:] == (85, 0, Fraction(1,100), Fraction(18,10)))
assert group == {160:1, 250:3, 320:4, 1600:1, 4000:1}
rid = rows(HERE/'rid.csv')
assert list(rid[0]) == ['rid','test','result','detail','source'] and all(all(r.values()) for r in rid)
assert [(r['rid'],r['result']) for r in rid] == [('AF-0013','未决'), ('AF2-0014','限定'), ('AF2-0015','未决')]
print('PASS 2 scene branches, 144 weights, 16 Exif samples, 10 comparable settings, 3 RIDs')
