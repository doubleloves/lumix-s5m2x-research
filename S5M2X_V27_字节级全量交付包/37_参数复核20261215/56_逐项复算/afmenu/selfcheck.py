"""Read-only checks. Run in the repository root with Python -B."""
import csv
from collections import Counter
from fractions import Fraction
from pathlib import Path
from struct import unpack_from

from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

OUT = Path(__file__).resolve().parent
PACK = Path('analysis/443-S5M2X_V27_交付包/37_参数复核20261215')
PHOTO = PACK / '07_照片/明细'
if not __debug__:
    raise RuntimeError('Run without -O')


def rows(path):
    with path.open(encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))


def sample(path, label, info):
    with path.open('rb') as f:
        b = f.read(65536)
    def num(fmt, p):
        return unpack_from('<' + fmt, b, p)

    def entry(p, tag):
        n, = num('H', p)
        assert p + 2 + n * 12 <= len(b)
        for pos in range(p + 2, p + 2 + n * 12, 12):
            if num('H', pos)[0] == tag:
                return num('HII', pos + 2)
        return None

    if label == 'R1':
        assert b[:4] == b'IIU\0'
        _, size, offset = entry(num('I', 4)[0], 0x2e)
        assert size == int(info['slot_B']) and offset == 0x1800
        b = b[offset:]
    else:
        assert path.stat().st_size == int(info['slot_B'])
    assert b[:4] == b'\xff\xd8\xff\xe1' and b[6:16] == b'Exif\0\0II*\0'
    limit = 4 + int.from_bytes(b[4:6], 'big')
    assert limit == 4 + int(info['APP1_length']) <= len(b)
    b = b[12:limit]  # Relative to TIFF, including the two external RATIONALs.
    d, = num('I', 4)
    for tag, value in [(0x110, b'DC-S5M2X'), (0x131, b'Ver.2.7')]:
        t, n, pos = entry(d, tag)
        assert t == 2 and b[pos:pos+n].strip(b' \0') == value
    assert entry(d, 0x112) == (3, 1, 1)
    e = entry(d, 0x8769)[2]
    w, h = (entry(e, k)[2] for k in (0xa002, 0xa003))
    assert f'{w}×{h}' == info['Exif_dimensions'] and w * 2 == h * 3
    assert entry(e, 0x9214) is None and entry(e, 0xa214) is None
    typ, size, m = entry(e, 0x927c)
    assert typ == 7 and b[m:m+12] == b'Panasonic\0\0\0' and m+size <= len(b)
    assert num('H', m+12) == (197,)
    a, r, p = (entry(m+12, k) for k in (7, 15, 77))
    assert (a[:2], r[:2], p[:2]) == ((3, 1), (1, 2), (5, 2))
    assert m + 14 + 197*12 <= p[2] <= m + size - 16
    if label == 'J':
        loc = next(row for row in rows(PHOTO/'maker.csv') if row['tag'] == '0x4D')
        assert p[2]+12 == int(loc['value_J'], 0)
    x, dx, y, dy = num('4I', p[2])
    assert dx == dy == 1024
    return a[2] & 65535, tuple(r[2].to_bytes(4, 'little')[:2]), (x, y)


files = [Path('work/photos/P1074903.JPG'), Path('work/photos/P1074777.RW2')]
files += sorted(Path('work/sdcard_backup/LUMIX_20261209/DCIM/106_PANA').glob('P*.JPG'))
info = rows(PHOTO/'samples.csv')
assert len(info) == len(files) == 16
data = {s['sample']: sample(p, s['sample'], s) for s, p in zip(info, files)}
assert list(data) == ['J', 'R1'] + [f'B{i:02}' for i in range(1, 15)]
assert Counter((a,r) for a,r,_ in data.values()) == {(1,(16,0)):7, (5,(16,0)):8, (5,(17,0)):1}
assert [a for a,_,_ in data.values()] == [1,5] + [1]*6 + [5]*8
assert data['R1'][1] == (17, 0)
sentinel = (0xffffffff,)*2
points = [p for _,_,p in data.values()]
assert points == [(499,485),(512,610),(460,370)] + [(560,475)]*4 + [(505,471)]*2 + [(448,485)]*3 + [sentinel]*3 + [(448,485)]
assert tuple(v*n//1024 for v,n in zip(data['B06'][2], (6000,4000))) == (2958,1839)
valid = [p for p in points if max(p) <= 1024]
assert len(valid) == 13 and len(set(valid)) == 6


def best(step):
    def gap(v, n):
        return min(abs(v-Fraction(k*1024,2*n)) for k in range(1,2*n,step))
    return min(max(gap(x,41),gap(y,19)) for x,y in valid)


assert best(2) == Fraction(186,19) > 1 and best(1) == Fraction(21,41) > Fraction(1,2)
cs = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
with Path('work/compress_pr_app.bin').open('rb') as f:
    def read(p, n):
        f.seek(p)
        return f.read(n)

    def ptr(p):
        return int.from_bytes(read(p,8),'little')

    base = 0x11ca36000
    assert ptr(0x389ee8) == ptr(0x38a0f8) == base+0x1500ce0
    assert ptr(0x389f10) == ptr(0x388ed0) == base+0x1500cf8
    assert ptr(0x389f18) == base+0x1500dc0
    assert ptr(0x389ef8) == ptr(0x388ec0) == ptr(0x38a100) != 0
    assert ptr(0x937518) == ptr(0x376828) != 0
    assert ptr(0x389f10)-ptr(0x389ee8) == 6*4
    assert ptr(0x389f18)-ptr(0x389f10) == 10*20
    assert [unpack_from('<I',read(0x1500cf8+i*20,4))[0] for i in range(10)] == list(range(10))
    for pos, expected in {
        0x38943c:'cbz w0, #0x389938', 0x38993c:'cset w1, ne',
        0x389454:'ldr w1, [x1, x0]', 0x389470:'mov x2, #0x14',
        0x3893d8:'ldr w26, [x1, w0, uxtw #2]', 0x389444:'ldr w0, [x20, #0xa0]',
        0x38945c:'str w1, [x0, #0xa4]', 0x389484:'str w21, [x0, #0xb8]',
        0x388338:'ldr w22, [x21, #0xa4]', 0x3883d0:'madd x0, x22, x0, x24',
        0x9372a4:'cbz x0, #0x9371f0', 0x9371f4:'strb wzr, [x0, #0xd70]',
        0x9371f8:'strb wzr, [x0, #0xd71]', 0x937214:'ret',
        0x9372c0:'cbz w1, #0x9371fc', 0x9372d8:'str w1, [x0, #0xd74]',
        0x37505c:'tbz w0, #0, #0x375428', 0x37542c:'b #0x375080',
        0x375078:'b.ne #0x375a5c', 0x37509c:'stp w3, w2, [x1, #4]',
        0x375060:'ldr w2, [x1, #0xd38]', 0x375068:'cbz w2, #0x375080',
        0x375090:'ldr w4, [x4, #0xd74]', 0x375094:'str w4, [x3, #0x24]',
        0x388164:'mov x0, #0x3188', 0x388180:'mov w9, #0x29',
        0x3881ac:'sub w4, w4, #0x13', 0x3881ec:'ldrb w2, [x21, w3, sxtw]',
        0x38834c:'mov x0, #0x1329', 0x388350:'movk x0, #0x30b, lsl #16',
        0x388364:'str x0, [x21, #0x70]', 0x388380:'bl #0x388100',
        0x38838c:'b.eq #0x3883ac', 0x3883a8:'ret',
        0x388400:'ldr w0, [sp, #0x128]', 0x388404:'cmp w0, #1',
        0x388408:'b.ls #0x3884f0', 0x388538:'stp w1, w28, [x21, #0x70]',
    }.items():
        ins = next(cs.disasm(read(pos,4),pos))
        assert (ins.mnemonic+' '+ins.op_str).rstrip() == expected, hex(pos)

assert unpack_from('<BBH',(0x030b1329).to_bytes(4,'little')) == (41,19,779)
old = {r['rid']:r['result'] for r in rows(OUT.parent/'af/rid.csv')}
new = rows(OUT/'rid.csv')
assert len(new) == 4 and {r['rid'] for r in new} == {'AF4-0334','AF4-0335','AF2-0007','AF5-0030'}
for r in new:
    assert list(r) == 'rid test result detail source'.split() and all(r.values())
    assert r['result'] == old[r['rid']]
    assert all((PACK/p).is_file() for p in r['source'].split('、'))
print('PASS 4 RID unchanged | 16 Exif | 13 in range | 6 distinct | gaps', best(2), best(1), '| static consumers OK')
