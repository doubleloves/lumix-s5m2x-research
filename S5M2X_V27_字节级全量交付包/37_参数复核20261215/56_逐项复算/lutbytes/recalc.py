"""V27 display LUT. Read local inputs only. No firmware execution."""
import csv
import io
import struct
import sys
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64

out = Path(__file__).resolve().parent
root = next(d for d in out.parents if (d/'work/compress_pr_app.bin').is_file())
image = root / 'work/compress_pr_app.bin'
b = image.read_bytes()
base = 0x11CA36000
cs = Cs(CS_ARCH_ARM64, 0)
assert __debug__ and len(b) == 36160000


def vals(p, fmt):
    return struct.unpack_from('<' + fmt, b, p)


def ptr(p):
    return vals(p, 'Q')[0] - base


def text(p):
    a = ptr(p)
    assert 0 <= a < len(b)
    return b[a:b.index(0, a, a+128)].decode('ascii')


def check(p, *ops):
    for op in ops:
        _, _, m, s = next(cs.disasm_lite(b[p:p+4], p))
        assert m + ' ' + s == op, (hex(p), m, s, op)
        p += 4


check(0x3ffc9c, 'mov x2, #0x78', 'adrp x0, #0x3ff000', 'ldr x1, [x0, #0xe58]',
      'add x1, x1, #0xb68', 'add x0, sp, #0x68', 'str x30, [sp, #0x50]', 'bl #0x10a4')
table = ptr(0x3ffe58) + 0xb68
assert table == 0x11499c8 and ptr(0x3fff90) + 0xbe0 == table + 0x78
check(0x3ffea0, 'mov x2, #0x330', 'adrp x0, #0x3ff000', 'ldr x1, [x0, #0xf90]', 'add x1, x1, #0xbe0')
check(0x3ffcd0, 'cmp w0, #2', 'b.hi #0x3ffe34', 'sxtw x0, w0', 'mov x19, #0x28',
      'mul x19, x0, x19', 'add x0, sp, #0x78', 'str x24, [sp, #0x28]', 'ldr x24, [x0, x19]',
      'ldr w0, [x24]', 'and w0, w0, #0xff', 'cmp w0, #0x10', 'b.ne #0x3ffe20')
assert text(0x3ffe60).startswith('3D-LUT is not Enable!')
assert text(0x3ffe70).startswith('SRAM[%d][%4d]')
assert '0:LCD 1:EVF 2:TV' in text(0x3ffe78)
check(0x3ffd28, 'str wzr, [x24]', 'bl #0x6f9490', 'add x0, sp, #0x88', 'ldr x20, [x0, x19]',
      'add x0, sp, #0x80', 'ldr x25, [x0, x19]', 'add x0, sp, #0x70', 'ldrb w26, [x0, x19]',
      'mov w21, w22', 'add w0, w22, w22', 'orr w0, w0, #1', 'mov w19, #0xa', 'str w0, [x25]')
check(0x3ffd68, 'ldr w0, [x24]', 'cbz w0, #0x3ffd78', 'subs w19, w19, #1', 'b.ne #0x3ffd60',
      'cbnz w26, #0x3ffe0c', 'adrp x0, #0x3ff000', 'ldr x0, [x0, #0xe50]', 'ldrh w19, [x0, x22, lsl #1]')
check(0x3ffe10, 'bl #0x400450')
check(0x400458, 'adrp x1, #0x400000', 'ldr x1, [x1, #0x470]', 'ldrh w0, [x1, w0, sxtw #1]')
check(0x3ffdbc, 'ldr w4, [x28]', 'bl #0x6f9490', 'add x28, x28, #4', 'cmp x19, x28',
      'b.hs #0x3ffda8', 'add x22, x22, #1', 'cmp x22, #8', 'str wzr, [x25]', 'b.ne #0x3ffd48',
      'mov w0, #0x10', 'movk w0, #1, lsl #16', 'str w0, [x24]')

for i, (name, ch) in enumerate([('LUTL', 1), ('LUTE', 2), ('LUTT', 0)]):
    row = table + i*40
    flag = b[row+8]
    assert text(row) == name and flag == (ch == 1)
    pa = 0x16480000 + ch*0x4000
    assert vals(row+16, '3Q') == (pa+0xa80, pa+0xa94, 0x16c8c000+ch*0x1000)
    count = vals(ptr(0x400470 if flag else 0x3ffe50), '8H')
    assert count == vals(ptr(0x10651f0)+32*ch, '8I')
    assert sum(count) == (17 if flag else 9)**3
    print(name, ch, count, sum(count))
    # Raw, unnamed rows in each generic DISP-MAIN printer.
    slot = (0x409a58, 0x409d88, 0x40a170)[i]
    region = ptr(slot) + (0x30, 0x210, 0x3c0)[i]
    assert text(region) == f'DISP{ch}-MAIN' and vals(region+8, 'QQ') == (pa, pa+0xb00)
    if i < 2:
        assert [text(region-48), text(region-24)] == ['CLOCK', 'SSG']
    check((0x409868, 0x409b98, 0x409ec8)[i], 'ldr w2, [x27]', 'ldr w3, [x27, #4]',
          'ldr w4, [x27, #8]', 'ldr w5, [x27, #0xc]', 'bl #0x6f9490', 'add x27, x27, #0x10')
    sample = root / f'work/realread/20261207/page_{pa:08X}.bin'
    assert sample.stat().st_size == 0x400 < 0xa80

assert ptr(0x3ff278) == ptr(0x3ffe58) == 0x1148e60
check(0x3ff24c, 'ldrh w2, [x0, x1]', 'adrp x0, #0x3ff000', 'ldr x0, [x0, #0x280]',
      'ldrh w0, [x0, x2, lsl #1]', 'add x2, sp, #0x2e', 'ldrh w1, [x2, x1]', 'add w0, w0, w1')
starts = vals(ptr(0x3ff280), '8H')
lengths = vals(ptr(0x3ffe50), '8H')
assert starts == tuple(sum(lengths[:i]) for i in range(8))
pairs = [vals(ptr(0x3ff278)+4*i, 'HH') for i in range(729)]
assert all(j < lengths[g] for g, j in pairs)
assert sorted(starts[g]+j for g, j in pairs) == list(range(729))
assert ptr(0x400138) == ptr(0x400438) == 0x1ca8380
assert ptr(0x400140) == ptr(0x400440) == ptr(0x400470) == 0x1cab280
assert sorted(vals(ptr(0x400138), '4913H')) == list(range(4913))
for n, weights in [(9,(1,2,4)),(17,(1,4,2))]:
    lengths = vals(ptr(0x3ffe50 if n == 9 else 0x400470), '8H')
    starts = [sum(lengths[:g]) for g in range(8)]
    if n == 9:
        groups = [g for g, _ in pairs]
    else:
        groups = [sum(o <= pos for o in starts)-1 for pos in vals(ptr(0x400138),'4913H')]
    assert all(group == sum((i // (n**j) % n & 1)*w for j,w in enumerate(weights))
               for i,group in enumerate(groups))
assert '9Grid -> 17Grid' in text(0x3ffba0)
check(0x3ffaec, 'bl #0x400150')
check(0x40030c, 'ubfiz w1, w1, #0x14, #0xa')
check(0x400334, 'ubfiz w2, w2, #0xa, #0xa')
check(0x400354, 'ubfx x1, x1, #3, #0xa', 'orr w1, w2, w1', 'str w1, [x3, x30, lsl #2]')

for p, fn in [(0x1026324,0x1064ba0),(0x1026394,0x1064ba0),(0x10263f0,0x1064ba0),
              (0x102637c,0x1064dc0),(0x1026408,0x1064dc0),(0x102641c,0x1064f00)]:
    check(p, f'bl #{fn:#x}')
for p in [0x1064db0, 0x1064ee8, 0x10651d8]:
    assert vals(p,'Q')[0] == 0x16480000
check(0x1064ce4, 'orr w0, w0, #2', 'b #0x1064d90')
check(0x1064d8c, 'orr w0, w0, #1', 'str w0, [x21, #0xa80]')
check(0x1064de4, 'ldr w0, [x20, #0xa94]', 'tbnz w0, #0, #0x1064e9c')
check(0x1064e10, 'cbnz w23, #0x1064ec0', 'ldr w0, [x20, #0xa80]',
      'and w0, w0, #0xffffffef', 'str w0, [x20, #0xa80]')
for bit, p in enumerate([0x1064e20,0x1064e2c,0x1064e40,0x1064e4c,0x1064e58],24):
    r, x = ('w0','x20') if bit < 26 else ('w1','x0')
    check(p, f'ldr {r}, [{x}, #0xa90]', f'and {r}, {r}, #{0xffffffff^(1<<bit):#x}',
          f'str {r}, [{x}, #0xa90]')
check(0x1064ec4, 'orr w0, w0, #0x1000000', 'str w0, [x20, #0xa90]', 'ldr w0, [x20, #0xa90]',
      'orr w0, w0, #0x2000000', 'str w0, [x20, #0xa90]', 'ldr w0, [x20, #0xa80]',
      'orr w0, w0, #0x10', 'str w0, [x20, #0xa80]', 'b #0x1064e38')

isp = root / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP'
for name, n in [('dictionary',13318),('calls',13549)]:
    with (isp / (name+'.csv')).open(encoding='utf-8-sig') as f:
        records = list(csv.DictReader(f))
    assert len(records) == n
    assert not any(v.lower().startswith('0x1648') for r in records for k,v in r.items() if 'pa' in k and v)
assert (root/'work/h3review/online_20261205/disp_ch1.bin').stat().st_size == 0xd0
buf = io.StringIO()
writer = csv.writer(buf, lineterminator='\n')
writer.writerow(['rid','test','result','detail','source'])
writer.writerow(['B2-0102','DISP 原厂 LUT 打印器跨页引用及控制位','未决',
    '0x3FFC90 从 file 0x1148E60 加 0xB68 定位 0x11499C8 并复制 3×40 B。记录+8 取 u8 选八组长度，LCD/EVF/TV 各 4913/729/729 字，与装载上限逐组一致。打印器检 +A80 低字节等于 0x10，借 +A94 选组读取 SRAM。0x1064DC0 联动 +A80.bit4 与 +A90[28:24]。通用打印器覆盖五字，+A84/88/8C 无字段名，原始三页仅到 +3FF，不能认定连续五参数或实际值。',
    'work/compress_pr_app.bin@0x3FFC90/0x3FFE58/0x3FFD44/0x400450/0x409868/0x409B98/0x409EC8/0x1064DC0/0x11499C8/0x22543E8 | work/realread/20261207/page_1648{0,4,8}000.bin'])
csv_path = out / 'rid.csv'
if '--write' in sys.argv:
    csv_path.write_bytes(buf.getvalue().encode())
assert csv_path.read_bytes() == buf.getvalue().encode()
print('B2-0102 PASS')
