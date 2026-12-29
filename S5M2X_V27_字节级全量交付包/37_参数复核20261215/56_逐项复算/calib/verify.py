"""Read-only offline cross-check. Run with python -B from the project root."""
import csv
import hashlib
import struct
from pathlib import Path

import capstone as cs

if not __debug__:
    raise RuntimeError('Run without -O')
HERE = Path(__file__).resolve().parent
WORK = Path('work')
F = 0x10F870000
app = (WORK / 'compress_pr_app.bin').read_bytes()
md = cs.Cs(cs.CS_ARCH_ARM64, cs.CS_MODE_LITTLE_ENDIAN)
md.detail = True


def ins(pc, mnemonic=None):
    i = next(md.disasm(app[pc:pc + 4], pc))
    if mnemonic:
        assert i.mnemonic == mnemonic, (hex(pc), i.mnemonic, mnemonic)
    return i


def check(pc, *ops):
    for j, expected in enumerate(ops):
        i = ins(pc + j * 4)
        actual = i.mnemonic + ' ' + i.op_str
        assert actual == expected, (hex(i.address), actual, expected)


def ptr(page_pc, load_pc, offset=0):
    a = ins(page_pc, 'adrp').operands
    b = ins(load_pc, 'ldr').operands
    assert a[0].reg == b[1].mem.base
    p = a[1].imm + b[1].mem.disp
    assert p % 8 == 0 and struct.unpack_from('<Q', app, p)[0] == F + offset
    return p


# Pin complete instruction intervals, including intervening branches and registers.
for start, end, expected in (
    (0x3730ec, 0x373120, 'd58143873598ab00'),
    (0x3734dc, 0x373508, '30b3eb3d81414e87'),
    (0x38a694, 0x38a6b8, 'a25a86d5d2741a84'),
    (0x326d70, 0x326eac, 'c015ce7ac04309bf'),
    (0x920da0, 0x921090, 'ea1e86fd5fd4b89c'),
    (0x91abc0, 0x91ade0, '3d549304e7a5f2be'),
    (0x2eedbc, 0x2eee70, '756445e0318f6f18'),
    (0x2eeac0, 0x2eec88, 'abf081027d1fe49d'),
    (0x2ef034, 0x2ef05c, '975c798a075940fd'),
    (0x2e9470, 0x2e95c4, 'ec3235f56f1a54b4'),
    (0x979490, 0x979920, '4632181434bc6e7a'),
    (0x977bcc, 0x977c44, 'e4a94f46829d4065'),
    (0x9790f0, 0x979178, 'ad371a5b87fede0b'),
):
    assert hashlib.sha256(app[start:end]).hexdigest()[:16] == expected, hex(start)

# Limit reads of the parameter files to the named imaging fields.
def fields(path):
    with path.open('rb') as f:
        def get(off, fmt):
            f.seek(off)
            return struct.unpack('<' + fmt, f.read(struct.calcsize('<' + fmt)))
        return (get(0x2ac0, '2h'), get(0x2b00, '8h'), get(0x5000, '5H'),
                get(0x5020, '188H'), get(0x5c28, '2B'), get(0x6130, '6H'))


fixtures = {}
for x, versions, transition in (
    (True, [*range(11, 16), *range(20, 28)], 24),
    (False, [11, *range(20, 25), *range(30, 38)], 34),
):
    for v in versions:
        folder = WORK / (f'upd_tools/out/v{v}_plain' if x else f'featurerm/s5m2_v{v}_plain')
        path, = folder.glob('*_eep_fix.bin')
        base, overrides, header, table, af, roi = fixtures[x, v] = fields(path)
        assert base == (-500, -500)
        if v >= transition:
            assert overrides == (-1400, -1400, 594, 594, -1400, -1400, 405, 405)
            assert header == (0, 0, 0, 256, 0) and af == (50, 50)
            assert table == (32768,) * 92 + (0,) * 4 + (32768,) * 92
            assert roi == (20, 216, 200, 2818, 3038, 4)
        else:
            assert not any(overrides + header + table + roi)
            assert af == ((95, 95) if v >= transition - 4 else (208, 7))
assert len(fixtures) == 27
base, overrides, header, table, af, roi = fixtures[True, 27]
print('PASS imaging windows: X 13, non-X 14')

# VDSEM-0101. Distinguish the two byte loads from a single halfword.
assert ptr(0x3730f8, 0x3730fc) == ptr(0x3734dc, 0x3734e0) == 0x3738b0
assert ptr(0x38a694, 0x38a698) == 0x38a708
check(0x3730f0, 'tbnz w0, #2, #0x3734dc', 'tbnz w0, #1, #0x37379c')
check(0x373100, 'add x0, x0, #5, lsl #12', 'ldrb w2, [x0, #0xc29]', 'mov w4, #0')
check(0x3734e4, 'add x0, x0, #5, lsl #12', 'ldrb w2, [x0, #0xc28]')
check(0x3734f4, 'mov w4, #1', 'ldr w0, [x0]', 'sub w2, w2, w0',
      'add w2, w2, w22', 'b #0x37310c')
check(0x38a6a4, 'add x0, x0, #5, lsl #12', 'ldrb w2, [x0, #0xc28]')
for pc in (0x37311c, 0x38a6b4):
    check(pc, 'bl #0x326d70')
check(0x326d84, 'and w27, w4, #0xff')
check(0x326e80, 'add w1, w2, w1', 'cmp w27, #0', 'csel w2, w1, w2, eq',
      'cmp w2, #0xc8', 'mov w0, #0xc8', 'csel w27, w2, w0, le',
      'cmp w27, #0', 'csinc w27, w27, wzr, gt', 'strb w27, [x19, #0xdc]',
      'ubfx x0, x27, #8, #8', 'strb w0, [x19, #0xdd]')
print('PASS 0101: two u8 paths and direct input, signed clamp 1..200')

# VDSEM-0103. Recover the absolute pointers and the two fill ranges independently.
for off, first, second in ((0x5020, 0x977fe8, 0x979920), (0x50e0, 0x977ff8, 0x979918)):
    assert app.count(struct.pack('<Q', F + off)) == 2
    assert ptr(0x977bd4 if off == 0x5020 else 0x977c10,
               0x977bd8 if off == 0x5020 else 0x977c14, off) == first
    assert ptr(0x9794dc if off == 0x5020 else 0x9794d4,
               0x9794e0 if off == 0x5020 else 0x9794d8, off) == second
    j = (off - 0x5020) // 2
    assert table[j:j + 23*4] == (0x8000,) * (23*4)
    pc = 0x977bf0 if off == 0x5020 else 0x977c28
    ptr(0x977bcc, pc - (20 if off == 0x5020 else 16))
    end = ins(pc - (16 if off == 0x5020 else 12), 'mov').operands[1].imm
    assert end - off == 22*8
    assert [ins(pc + 4*k, 'strh').operands[1].mem.disp for k in range(4)] == [0, 2, 4, 6]
    assert ins(pc + 16, 'add').operands[2].imm == 8
    assert ins(pc + 24, 'b.ne').operands[0].imm == pc
assert ptr(0x9794a8, 0x9794ac) == 0x979930
check(0x9794b8, 'add x0, x21, #4, lsl #12', 'ldrh w0, [x0, #0x1000]',
      'tbz w0, #2, #0x9796b8')
assert not header[0] & 4
check(0x979540, 'ldr w0, [x19, #0xc8]', 'add w0, w0, w7', 'and w17, w0, #0xffff')
check(0x979558, 'add x5, x13, w17, uxth #3')
check(0x979604, 'add x0, x14, w17, uxth #3')
for starts in ((0x979700, 0x9795b8, 0x979570, 0x9796dc),
               (0x979850, 0x979660, 0x979618, 0x97982c)):
    for pc, seq in zip(starts, ('3210', '1032', '2301', '0123')):
        for n, src in enumerate(seq):
            load = ins(pc + 8*n, 'ldrh').operands
            store = ins(pc + 8*n + 4, 'strh').operands
            assert load[1].mem.disp == 2*int(src) and load[0].reg == store[0].reg
ptr(0x9790f0, 0x9790f4)
for n in range(4):
    assert ins(0x979118 + n*8, 'ldrh').operands[1].mem.disp == 0x1006
    assert ins(0x97911c + n*8, 'strh').operands[1].mem.disp == 0x38 + 2*n
    assert ins(0x979138 + n*16, 'cmp').operands[1].imm == 511
print('PASS 0103: four pointers, 22 fill records vs 23 template records, two sets of four permutations')

# Signed overrides. The pair is selected by ctx[0x12] in distinct branches.
for p in (0x920dc8, 0x920fc4):
    assert ptr(p, p + 4) == 0x921090
    assert ins(p + 8, 'add').operands[2].imm == 2
check(0x921048, 'cmp w4, #0xf', 'b.eq #0x921070', 'cmp w4, #0x10', 'b.ne #0x920f38')
check(0x920fac, 'cmp w2, #0xf', 'b.eq #0x921040', 'cmp w2, #0x10', 'b.ne #0x920e14')
for pc, j in ((0x921070, 0), (0x921040, 1), (0x921060, 4), (0x920fbc, 5)):
    assert ins(pc, 'ldrsh').operands[1].mem.disp == 0xb00 + 2*j
    assert overrides[j] == -1400 and base[j % 2] == -500
check(0x921020, 'mov w3, #0x7fff', 'cmp w0, w3', 'csel w2, w2, w0, eq')
check(0x920e08, 'mov w2, #0x7fff', 'cmp w0, w2', 'csel w3, w3, w0, eq')
print('PASS 0103: 15/16, signed overrides, 0x7fff fallback')
assert ptr(0x91acf0, 0x91acf4) == ptr(0x91ad70, 0x91ad74) == 0x91ade0
check(0x91ace0, 'cmp w0, #0xf', 'b.eq #0x91ad70', 'cmp w0, #0x10', 'b.ne #0x91ac94')
for pc, j in ((0x91adb8, 2), (0x91ad80, 3), (0x91ad00, 6), (0x91add8, 7)):
    assert ins(pc, 'ldrh').operands[1].mem.disp == 0xb00 + 2*j
    assert (overrides[j] + 16) >> 5 == (19 if j < 4 else 13)
check(0x91ad0c, 'add w0, w0, #0x10', 'lsr w0, w0, #5', 'sub w1, w3, w0',
      'and w1, w1, #0xffff', 'cmp w3, w0', 'csel w3, w1, wzr, hi')
print('PASS 0103: unsigned terms reduce by 19 and 13')

# Spatial sampling and parity bins. No samples or execution are required.
assert ptr(0x2eeb64, 0x2eeb68) == 0x2ef910
check(0x2eeb74, 'ldrh w1, [x0, #0x130]', 'cbz w1, #0x2ef1d4')
check(0x2ef04c, 'ldrh w0, [x0, #0x130]', 'cmp w0, w1',
      'str w1, [sp, #0x70]', 'b.hi #0x2eebb0')
check(0x2eebf0, 'ldrh w8, [x0, #0x136]', 'ldrh w28, [x0, #0x132]',
      'add w28, w28, w8', 'sub w28, w28, #1', 'ldrh w3, [x0, #0x134]',
      'ldrh w20, [x0, #0x13a]', 'ldr w0, [sp, #0x70]', 'madd w20, w3, w0, w20')
check(0x2eec3c, 'bl #0x2e9470')
check(0x2eec7c, 'add w8, w8, #2', 'cmp w28, w8', 'b.gt #0x2eec18')
check(0x2e94e0, 'and w3, w5, #1', 'orr w3, w3, w11', 'ldrh w9, [x7], #2')
check(0x2e9538, 'lsr w6, w3, #1', 'add x1, x6, x1', 'mov w3, w3', 'udiv x1, x1, x3')
check(0x2eedd0, 'ldrh w8, [x0, #0x138]', 'ldrh w28, [x0, #0x132]')
check(0x2eee1c, 'bl #0x2e9470')
check(0x2eee5c, 'add w8, w8, #2', 'cmp w28, w8', 'b.gt #0x2eedf8')
bands, width, height, x0, x1, y0 = roi
xx = range(x0, x0 + width - 1, 2)
right = range(x1, x1 + width - 1, 2)
assert (len(right), right[-1], x1 - x0 - width) == (108, 3252, 4)
yy = [y0 + i*height for i in range(bands)]
assert (len(yy), len(xx), yy[-1], xx[-1]) == (20, 108, 3804, 3032)
bins = [0] * 4
for y in range(yy[0], yy[0]+height):
    for x in (xx[0], xx[0]+1):
        bins[(y & 1)*2 + (x & 1)] += 1
assert bins == [100]*4
print('PASS 0103: 20 x 2 x 108 windows, parity-bin counts', bins)

for path in ('v11v27/apps/v24_app.bin', 'v11v27/apps/v26_app.bin', 'keytest2/compare/s5m2_v37_app.bin'):
    other = (WORK / path).read_bytes()
    matches = []
    for start, size in ((0x979530, 0xa4), (0x2e94d4, 0x7c), (0x326e80, 0x2c), (0x979118, 0x60)):
        fragment = app[start:start+size]
        assert other.count(fragment) == 1
        matches.append(hex(other.index(fragment)))
    print('PASS local code alignment', path, matches)

with (HERE / 'rid.csv').open(encoding='utf-8-sig', newline='') as f:
    reader = csv.DictReader(f)
    assert reader.fieldnames == 'rid test result detail source'.split()
    rows = list(reader)
    assert [(r['rid'], r['result']) for r in rows] == [('VDSEM-0101', '限定'), ('VDSEM-0103', '差异')]
    assert all(len(r) == 5 and all(r.values()) for r in rows)
print('PASS rid.csv')
