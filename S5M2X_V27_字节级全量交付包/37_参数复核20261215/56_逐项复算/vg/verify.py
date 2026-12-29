"""Static AArch64 evidence checks. No execution of target code or writes."""
from collections import Counter
import csv
from hashlib import sha256
from pathlib import Path
import re
from struct import unpack_from
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN

HERE = Path(__file__).resolve().parent
ROOT = next(d for d in HERE.parents if (d / 'work/compress_pr_app.bin').is_file())
BASELINE = ROOT / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215'
OSS = ROOT / 'research/oss/S5M2X/linux/linux-4.19.124/drivers/gpu/drm/etnaviv'
app = (ROOT / 'work/compress_pr_app.bin').read_bytes()
if not __debug__:
    raise RuntimeError('Keep assertions enabled')
assert len(app) == 36160000 and sha256(app).hexdigest()[:16] == '75a4946f2b762f0b'
md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
md.detail = True
seen = set()


def ins(pc):
    seen.add(pc)
    return next(md.disasm(app[pc:pc+4], pc))


def check(pc, *sequence):
    for expected in sequence:
        op = ins(pc)
        actual = (op.mnemonic + ' ' + op.op_str).strip()
        assert actual == expected, (hex(pc), actual, expected)
        pc += 4


def imm(pc):
    return ins(pc).operands[-1].imm & 0xffffffff


def pair(pc, reg, lo, hi):
    check(pc, f'mov {reg}, #{hex(lo) if lo >= 10 else lo}',
          f'movk {reg}, #{hi:#x}, lsl #16')
    return imm(pc) | (imm(pc+4) << 16)


def ptr(pc):
    seen.add(pc)
    return unpack_from('<Q', app, pc)[0] - 0x11ca36000


def constants(name):
    text = (OSS / name).read_text(encoding='utf8')
    return {k: int(v, 0) for k, v in re.findall(
        r'^#define\s+(VIV\w+)\s+(0x[\da-fA-F]+|\d+)\b', text, re.M)}


fe = constants('cmdstream.xml.h')
state = constants('state.xml.h')
assert fe['VIV_FE_LOAD_STATE_HEADER_OP__SHIFT'] == 27
assert fe['VIV_FE_LOAD_STATE_HEADER_OFFSET__SHR'] == 2
assert fe['VIV_FE_LOAD_STATE_HEADER_COUNT__MASK'] == 0x3ff0000
assert fe['VIV_FE_LOAD_STATE_HEADER_OFFSET__MASK'] == 0xffff
check(0xb42d78, 'ldp w1, w3, [x2, #0x68]')
check(0xb42db0, 'ubfx x0, x1, #0x1c, #1', 'dup v0.4s, w0', 'mov v0.s[1], w4',
      'mov v0.s[2], w5', 'mov v0.s[3], w3', 'str q0, [x2, #0x570]')

# Named paths reach the buffer writer and the draw job. The strings are API labels.
for ref, literal, label in [(0xb8e9bc, 0xb8eb60, b'vgAppendPathData'),
                            (0xb8ec34, 0xb8ee38, b'vgModifyPathCoords'),
                            (0xb8f2dc, 0xb8f368, b'vgDrawPath')]:
    check(ref, f'adrp x0, #{literal & ~4095:#x}', f'ldr x1, [x0, #{literal & 4095:#x}]')
    assert app.startswith(label + b'\0', ptr(literal))
check(0xb8f360, 'bl #0xb8e110')
check(0xb8e24c, 'ldr x1, [x27, #0x58]', 'bl #0xb557a0')
check(0xb8e2c8, 'ldr x1, [x27, #0x88]', 'bl #0xb557a0')
check(0xb557bc, 'mov x21, x1')
check(0xb559ec, 'mov x2, x21', 'mov w1, w19', 'ldr x0, [x23, #0x18]', 'bl #0xb47d30')
check(0xb47d40, 'mov x22, x2')
check(0xb48310, 'mov x2, x22', 'ldr x0, [x19, #0x18]', 'bl #0xb3be00')
check(0xb3be08, 'mov x22, x2')
check(0xb8eb44, 'bl #0xb982e0')
check(0xb9839c, 'bl #0xb43db0')
check(0xb8edd8, 'bl #0xb43db0')
check(0xb43e20, 'ldr w3, [x28, #0x14]', 'ldr w21, [x28, #0x1c]', 'add x27, x28, x3')
check(0xb43e44, 'udiv w19, w19, w25', 'ldr w0, [sp, #0x78]',
      'ldr x24, [x28, #0x30]', 'str w19, [x28, #0x20]')

# Graphics layout: operation 0x30 copies 0x38 bytes with unit=8 at relative +0x10.
check(0xb17da0, 'bl #0xb2ccb0')
check(0xb2ccb4, 'mov w1, #8', 'ldr w2, [x0, #0x20]', 'stur d0, [x0, #0x34]', 'str w1, [x0, #0x44]')
check(0xb36918, 'ldr w0, [x19]', 'sub w0, w0, #1', 'cmp w0, #0x47')
check(0xb3695c, 'adrp x1, #0xb36000', 'ldr x1, [x1, #0xe20]',
      'ldrh w0, [x1, w0, uxtw #1]', 'adr x1, #0xb36974', 'add x0, x1, w0, sxth #2', 'br x0')
check(0xb42d20, 'mov w0, #0x30')
assert ptr(0xb36e20) == 0x2181b70
assert 0xb36974 + 4*unpack_from('<h', app, ptr(0xb36e20) + 2*(imm(0xb42d20)-1))[0] == 0xb36b18
check(0xb36b18, 'add x1, x19, #0x28', 'ldr x0, [x22, #0xf8]', 'ldr x0, [x0, #0x20]', 'bl #0xb18290')
check(0xb1829c, 'mov x2, #0x38', 'add x1, x0, #0x34', 'mov x0, x3', 'bl #0xb33830')
check(0xb33844, 'bl #0x10a4')
check(0xb42d60, 'mov x2, #0x38', 'add x1, sp, #0x58', 'add x0, x8, #0x20', 'bl #0x10a4')
check(0xb454d4, 'mov x2, #0x38', 'add x1, x1, #0x20', 'mov x0, x19', 'bl #0x10a4')
check(0xb54b78, 'add x1, x0, #0x30', 'ldr x0, [x0, #0x18]', 'bl #0xb454b0')
check(0xb43de4, 'ldr w25, [x1, #0x40]')
assert 0x44 - 0x34 == 0x40 - 0x30 == 0x3c - 0x2c == 0x30 - 0x20

# END, independent event mask and FE event register.
check(0xb44090, 'ldr w0, [sp, #0x8c]', 'cmp w0, #0x1f', 'b.hi #0xb4414c', 'str w0, [x22]')
check(0xb48508, 'cmp w20, #0x1f', 'b.hi #0xb48594', 'str w20, [x19]',
      'cbz x21, #0xb48560', 'mov x0, #8', 'str x0, [x21]')
check(0xb2d01c, 'and w2, w2, #0x1f')
assert imm(0xb2d01c) == state['VIVS_GL_EVENT_EVENT_ID__MASK']
assert pair(0xb4853c, 'w0', 0xe01, 0x801) == 0x08010e01
check(0xb48544, 'orr w20, w20, #0x20', 'stp w0, w20, [x19]',
      'mov w0, #0x10000000', 'str w0, [x19, #8]')
assert imm(0xb48544) == state['VIVS_GL_EVENT_FROM_FE']
assert imm(0xb4854c) == fe['VIV_FE_END_HEADER_OP_END']

# SEMAPHORE and STALL: compare the same mode bits in the FE and VG cases.
check(0xb4c63c, 'mov w4, #3', 'mov w3, #8', 'mov w2, #0', 'mov x1, #0')
check(0xb4c658, 'bl #0xb46540')
check(0xb46550, 'mov w23, w2', 'mov w24, w3', 'mov w19, w4')
assert ptr(0xb46898) == 0x2183270 and ptr(0xb468a0) == 0x2183280
seen.add(0x2183280)
assert unpack_from('<4I', app, ptr(0xb46898)) == (0, 8, 8, 16)
target = unpack_from('<I', app, ptr(0xb468a0) + imm(0xb4c640)*4)[0]
check(0xb465c8, 'and w2, w19, #1', 'adrp x0, #0xb46000', 'ldr x1, [x0, #0x8a0]',
      'ldr w0, [x1, w24, uxtw #2]', 'cbnz w23, #0xb46664', 'ldr w1, [x21, #0x570]',
      'cbz w1, #0xb466c8', 'cbz w2, #0xb46610')
check(0xb465f4, 'and w1, w0, #0x1f', 'orr w1, w1, #0x10000000', 'str w1, [x2]')
check(0xb4660c, 'str wzr, [x1]', 'tbz w19, #1, #0xb4667c',
      'and w0, w0, #0x1f', 'orr w0, w0, #0x20000000')
check(0xb46628, 'str w0, [x1]', 'ldr x0, [sp, #0x40]', 'str wzr, [x0]')
check(0xb46610, 'tbz w19, #1, #0xb4667c')
check(0xb466e4, 'mov w1, #0x48000000', 'str w1, [x0]')
assert imm(0xb466e4) == fe['VIV_FE_STALL_HEADER_OP_STALL']
assert pair(0xb46810, 'w0', 0xe02, 0x801) == 0x08010e02
assert pair(0xb46774, 'w0', 0xe02, 0x3001) == 0x30010e02
assert pair(0xb467c0, 'w0', 0xf00, 0x3001) == 0x30010f00
assert imm(0xb46774)*4 == state['VIVS_GL_SEMAPHORE_TOKEN']
assert imm(0xb467c0)*4 == state['VIVS_GL_STALL_TOKEN']
sync = [imm(pc) | (target & imm(pc-4)) for pc in (0xb465f8, 0xb46618)]
assert sync == [0x10000007, 0x20000007]

# LOAD_STATE: compare field widths and independent immediate constructions.
check(0xb47464, 'ldr w0, [x0, #0x570]', 'cbnz w0, #0xb4749c')
check(0xb47470, 'ubfiz w0, w19, #0x10, #0xa', 'and w20, w20, #0xffff',
      'orr w20, w20, #0x8000000', 'orr w20, w0, w20', 'str w20, [x22]')
check(0xb474a0, 'ubfiz w0, w19, #0x10, #0xc', 'and w20, w20, #0xfff',
      'orr w1, w20, #0x30000000', 'orr w20, w0, w1', 'str w20, [x22]')
check(0xb474b8, 'add x19, x19, #1', 'lsl x19, x19, #2', 'str x19, [x21]')
shift, width = [op.imm for op in ins(0xb474a0).operands[2:]]
def load(reg, n):
    return imm(0xb474a8) | ((n & ((1 << width)-1)) << shift) | (reg & imm(0xb474a4))
assert load(0xa00, 1) == pair(0xb477ac, 'w0', 0xa00, 0x3001)
check(0xb477b4, 'str w0, [x21]', 'ldr w1, [x19, #0xd84]',
      'ldr x0, [sp, #0x30]', 'str w1, [x0, #4]')
assert load(state['VIVS_GL_EVENT']//4, 1) == pair(0xb2cec0, 'w2', 0xe01, 0x3001)
check(0xb2cecc, 'bl #0xb337c0')
check(0xb337c8, 'str w2, [x1]')
check(0xb2cefc, 'str w22, [x21, #4]')
assert load(0x1abc, 0x800) == 0x38000abc

# DATA: fixed four-point shape, eight floating-point values and five tags.
check(0xb43ed4, 'udiv w0, w0, w25', 'and w0, w0, #0xffff',
      'orr w0, w0, #0x40000000', 'str w0, [x23]')
check(0xb473c8, 'and w19, w19, #0xffff', 'orr w19, w19, #0x40000000', 'str w19, [x21]')
check(0xb473dc, 'mov w1, #8', 'str w1, [x20]')
check(0xb49ef4, 'add x3, sp, #0xb4', 'mov x2, #0', 'mov x1, #0')
check(0xb49f18, 'bl #0xb47390')
check(0xb49f2c, 'ldr w0, [sp, #0xb4]', 'add w0, w0, #0x38')
data = pair(0xb49f94, 'w0', 7, 0x4000)
check(0xb49f9c, 'str w0, [x19]')
check(0xb49fb0, 'mov w2, #2', 'strb w2, [x1, x0]')
check(0xb49fe4, 'mov w0, #4', 'strb w0, [x1, #4]')
for pc in (0xb4a018, 0xb4a048):
    check(pc, 'strb w0, [x1, #4]')
check(0xb4a078, 'strb wzr, [x0, #4]')
coords = [ins(pc).op_str.split(',')[0] for pc in range(0xb49fb8, 0xb4a078, 4)
          if ins(pc).mnemonic == 'str' and ins(pc).op_str.startswith('s')]
assert coords == ['s15', 's9', 's14', 's8', 's12', 's10', 's13', 's11']
assert data == imm(0xb473cc) | 7 and (data & imm(0xb473c8))*8 == imm(0xb49f30) == 56
assert 0x138 + imm(0xb473dc) + 56 == 0x178
check(0xb49f48, 'add x0, sp, #0x138', 'mov x3, #0', 'mov w2, #0', 'add x1, sp, #0x178')
check(0xb49f60, 'bl #0xb484d0')

# LINK/CALL: actual masks versus 16-bit FE and count boundary test.
check(0xb43ef4, 'ldr w23, [x28, #0x10]')
check(0xb43f0c, 'mov w2, #0x50000000', 'ldr w1, [x0, #0x570]', 'and w0, w19, #0xffff',
      'orr w0, w0, #0x40000000', 'and w19, w19, #0x1fffff', 'orr w19, w19, w2',
      'cmp w1, #0', 'csel w19, w19, w0, ne')
check(0xb43f3c, 'stp w19, w23, [x22]')
check(0xb2ce08, 'and w3, w3, #0x1fffff', 'mov w2, #0x50000000', 'orr w2, w3, w2')
check(0xb2ce50, 'and w2, w3, #0xffff', 'orr w2, w2, #0x40000000')
assert imm(0xb2ce50) == fe['VIV_FE_LINK_HEADER_PREFETCH__MASK']
assert imm(0xb2ce54) == fe['VIV_FE_LINK_HEADER_OP_LINK']
check(0xb48318, 'bl #0xb3be00')
check(0xb3bed8, 'ldr w2, [x22, #0x10]', 'ldr w3, [x22, #0x20]',
      'ldr x0, [x19, #0x18]', 'bl #0xb48420')
check(0xb3befc, 'lsl w1, w1, #3')
check(0xb48460, 'and w0, w21, #0x1fffff', 'orr w0, w0, #0x60000000', 'stp w0, w20, [x19]')
check(0xb4847c, 'lsl w1, w21, #3')
edge = [imm(op) | (0x10000 & imm(mask)) for op, mask in [(0xb43f0c, 0xb43f1c), (0xb48464, 0xb48460)]]
assert edge == [0x50010000, 0x60010000]

# RETURN and alignment fill. Shared capability 0x29 governs two sites.
check(0xb54b40, 'mov w1, #0x29')
check(0xb54b50, 'bl #0xb46ae0', 'str w0, [x19, #0x24]')
check(0xb3ac68, 'mov w1, #0x29')
check(0xb3ac78, 'bl #0xb46ae0', 'ldr x1, [sp, #0x70]', 'add x1, x1, #0x2c', 'str w0, [x19, #0x28]')
check(0xb3be2c, 'ldr w2, [x0, #0x28]', 'cbnz w2, #0xb3be68')
check(0xb3be68, 'cbz x3, #0xb3bed0')
check(0xb46cbc, 'cmp w19, #0x29', 'b.ne #0xb46d58', 'ldr x0, [x0, #0x60]',
      'ldrb w0, [x0, #0xba]', 'ubfx x0, x0, #2, #1')
check(0xb43f68, 'ldr x0, [sp, #0x80]', 'ldr w0, [x0, #0x24]', 'cbz w0, #0xb44068')
check(0xb43f9c, 'mov w0, #0x70000000', 'str w0, [x22]')
check(0xb47f68, 'add w1, w0, w25', 'add w21, w1, #0x3f',
      'and w21, w21, #0xffffffc0', 'sub w21, w21, w1')
check(0xb48118, 'mov w25, #-0x80000000', 'ldr w0, [x19, #0x30]', 'udiv w21, w21, w0')
check(0xb48150, 'str w25, [x20]', 'add w27, w27, #1', 'cmp w21, w27')
check(0xb48164, 'add x20, x20, x0')

# RESTART: backfill and terminating variant.
check(0xb48190, 'bl #0xb3bc80')
check(0xb4826c, 'bl #0xb3bc80')
check(0xb3bce8, 'ldr x0, [x21, #0x1c8]', 'str x0, [x1]', 'str x1, [x21, #0x1c8]')
check(0xb3bd1c, 'mov w3, #0', 'mov w2, #0')
check(0xb3bd30, 'bl #0xb48370')
check(0xb3b9d4, 'sub x0, x1, x19', 'ldr w2, [x19, #0x14]', 'sub w0, w0, w2',
      'ldr w2, [x19, #0x10]', 'add w2, w0, w2')
check(0xb3b9f0, 'udiv w3, w0, w3', 'sub w3, w5, w3')
check(0xb3ba08, 'bl #0xb48370')
check(0xb483b0, 'cmp w19, #0', 'cset w0, eq', 'and w19, w19, #0x1fffff',
      'mov w3, #-0x70000000', 'orr w19, w19, w3', 'orr w19, w19, w0, lsl #24',
      'stp w19, w22, [x20]')
assert imm(0xb483bc) | (1 << 24) == 0x91000000
heads = [31, *sync, load(0xa00, 1), data, *edge, imm(0xb43f9c), imm(0xb48118), imm(0xb483bc)]
assert [h >> 28 for h in heads] == list(range(10))


def read_csv(path):
    with path.open(encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))


rows = read_csv(HERE / 'rid.csv')
ids = [f'GPUDE-{i:04d}' for i in range(36, 47)]
original = read_csv(BASELINE / '53_GPU命令流/rid.csv')
assert [row['rid'] for row in rows] == [row['rid'] for row in original] == ids
assert [r['test'] for r in rows] == [r['test'] for r in original]
assert all(r['result'] == '未决' for r in original)
expected = '吻合 限定 吻合 限定 吻合 限定 差异 差异 限定 限定 限定'.split()
assert [r['result'] for r in rows] == expected
for row in rows:
    assert list(row) == ['rid', 'test', 'result', 'detail', 'source'] and all(row.values())
    anchors = [int(x, 16) for x in re.findall(r'0x[0-9A-F]+', row['source'])]
    assert len(anchors) >= 3 and set(anchors) <= seen, (row['rid'], set(anchors)-seen)
print('PASS static VG 0..9', len(seen), 'sites, DATA 7 x 8 B, LINK/CALL', *map(hex, edge))
print('PASS', len(rows), 'RID', dict(Counter(r['result'] for r in rows)))
