# -*- coding: utf-8 -*-
"""AUD-09/04: independent verification of WF04 PMU/clock/PD/strap/I2C claims."""
import struct, sys, re, json
sys.stdout.reconfigure(encoding='utf-8')
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

APP = r'work\compress_pr_app.bin'
RTOS = r'work\unpacked\rtos\rtos.bin'
L1 = r'work\upd_tools\out\v27_plain\01_loader1.bin'
app = open(APP, 'rb').read()
rtos = open(RTOS, 'rb').read()
l1 = open(L1, 'rb').read()
APB = 0x11CA36000
RB = 0x10F926000
LB = 0x81FF800
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)


def dis(data, fo, n, base, label=''):
    print('\n=== %s file 0x%X VA 0x%X ===' % (label, fo, base + fo))
    for i in md.disasm(data[fo:fo + n], base + fo):
        print('0x%X (file 0x%X): %-8s %s' % (i.address, i.address - base, i.mnemonic, i.op_str))


def q(d, o): return struct.unpack_from('<Q', d, o)[0]
def u32(d, o): return struct.unpack_from('<I', d, o)[0]


print('#### 1. loader1 PD init block file 0x26AC..0x28A8')
dis(l1, 0x26AC, 0x200, LB, 'loader1 PD init')
print('\n-- hexdump of 19-byte PD list candidate 0x26B0..0x26E0')
print(l1[0x26B0:0x26F0].hex())
print('\n-- constants 0x0E005xxx / 0x0DFF7000 in 0x26AC..0x28A8:',
      [hex(i) for i in range(0x26AC, 0x28A8, 4)
       if 0x0E005000 <= u32(l1, i) <= 0x0E005FFF or u32(l1, i) == 0x0DFF7000])
print('-- 0x0DFF constants in block:',
      sorted(set(hex(u32(l1, i)) for i in range(0x26AC, 0x28A8, 4)
                 if 0x0DFF0000 <= u32(l1, i) <= 0x0DFFFFFF)))

print('\n#### 2. loader1 strap normalization at file 0x779C..0x77D4 (VA 0x08206F9C)')
dis(l1, 0x7750, 0xC0, LB, 'loader1 strap')

print('\n#### 3. loader1 video/audio ring descriptor file 0xCA0..0xD20 (VA 0x082004A0..)')
dis(l1, 0xC90, 0x90, LB, 'loader1 shared desc')

print('\n#### 4. app DD_PMU region file 0xAF3500..0xAF3E00')
dis(app, 0xAF3600, 0x180, APB, 'DD_PMU_PD_Off head')
dis(app, 0xAF3720, 0x60, APB, 'DD_PMU PATH_EN RMW')
dis(app, 0xAF3880, 0x60, APB, 'DD_PMU_PD_On literal/base')
dis(app, 0xAF39A0, 0x60, APB, 'DD_PMU PD_On PATH_EN/CMD')
dis(app, 0xAF39C0, 0x60, APB, 'DD_PMU timeout?')
# find sleeps and 0x64/0x2710 immediates in region
print('\n-- mov #0x64 / mov #0x2710 in DD_PMU region:')
for i in range(0xAF3500, 0xAF3E00, 4):
    v = u32(app, i)
    if v in (0x52800C80, 0x52800C81):  # movz w0,#0x64
        print('  file 0x%X: %08X (mov w0,#0x64)' % (i, v))
    if (v & 0xFFE0001F) == 0x52800000:  # movz w*
        imm = (v >> 5) & 0xFFFF
        if imm in (0x64, 0x2710):
            print('  file 0x%X: movz w%d,#0x%X' % (i, v & 0x1F, imm))

print('\n#### 5. PMUCRSC rtos 0xA83E8')
print('bytes:', rtos[0xA83E8:0xA8410].hex())
print('id +0x00:', hex(u32(rtos, 0xA83E8)), ' ptr +0x08:', hex(q(rtos, 0xA83F0)),
      ' flags +0x10:', hex(q(rtos, 0xA83F8)), ' cnt +0x18:', hex(q(rtos, 0xA8400)),
      ' name:', rtos[0xA8408:0xA8410])

print('\n#### 6. rtos CLKSTOP2 writer 0x2E95C')
dis(rtos, 0x2E8C0, 0x120, RB, 'rtos 0x2E95C')
print('-- callers: scan rtos for bl to 0x1_0F95495C (file 0x2E95C)')
for i in range(0, len(rtos) - 4, 4):
    v = u32(rtos, i)
    if (v & 0xFC000000) == 0x94000000:
        off = v & 0x3FFFFFF
        if off & 0x2000000: off -= 0x4000000
        tgt = i + off * 4
        if tgt == 0x2E95C:
            print('  file 0x%X bl -> 0x2E95C (VA 0x%X)' % (i, RB + i))

print('\n#### 7. DD_I2C_Start_Master app VA 0x1_1D527540 (file 0xAF4540)')
dis(app, 0xAF4500, 0x120, APB, 'DD_I2C Start_Master')
print('\n#### 8. app I2C base table file 0x2179CC8')
for i in range(4):
    print('  i2c[%d] = 0x%X' % (i, q(app, 0x2179CC8 + 8 * i)))
print('  i3c table file 0x2179DA8:',
      [hex(q(app, 0x2179DA8 + 8 * i)) for i in range(2)])

print('\n#### 9. peri_uart map & DD_UART_Open')
print('  app string near file 0x1E8BAB8:', app[0x1E8BAB8:0x1E8BAE0])
mapva = 0x11EC7F000
mapfo = mapva - APB
print('  map literal target file 0x%X, first bytes %s' % (mapfo, app[mapfo:mapfo + 64].hex()))
print('  as u8 :', list(app[mapfo:mapfo + 32]))
print('  as u32:', [u32(app, mapfo + 4 * i) for i in range(8)])
dis(app, mapfo - 0x40, 0xC0, APB, 'peri_uart map use site (file -0x40)')
dis(app, 0xAF56D0, 0x60, APB, 'DD_UART_Open (VA 0x1_1D5316D0)')

print('\n#### 10. sub-Micon cmd/len checks: row file 0x934E38 (VA 0x1_1D36AE38) vs text 0x933038')
dis(app, 0x932F00, 0x320, APB, 'sub-micon cmd check region A (0x932F00..)')
dis(app, 0x934D00, 0x180, APB, 'sub-micon row region B (0x934D00..)')
print('-- cmp #0xc / cmp #8 instructions in 0x930000..0x936000:')
for i in range(0x930000, 0x936000, 4):
    v = u32(app, i)
    # cmp w*, #imm  => subs wzr, w*, #imm : 0x7100001F | (imm<<10) | rn
    if (v & 0xFFC0001F) == 0x7100001F:
        imm = (v >> 10) & 0xFFF
        if imm in (0xC, 8):
            print('  file 0x%X VA 0x%X: cmp w%d,#0x%X' % (i, i + APB, (v >> 5) & 0x1F, imm))

print('\n#### 11. app RTC string / literal')
sfo = 0x20B8A80
print('  file 0x%X = %r' % (sfo, app[sfo:sfo + 40]))
lfo = 0x9577A0
print('  literal at file 0x9577A0 = 0x%X -> file 0x%X' % (q(app, lfo), q(app, lfo) - APB))
print('  at target:', app[q(app, lfo) - APB:q(app, lfo) - APB + 40])

print('\n#### 12. 32 PD name table: file 0x1D2D258, pointer array file 0x114A8A0')
for i in range(32):
    p = q(app, 0x114A8A0 + 8 * i)
    fo = p - APB
    end = app.find(b'\x00', fo)
    print('  PD%-2d ptr-file 0x%X  %s' % (i, 0x114A8A0 + 8 * i, app[fo:end].decode('latin1')))

print('\n#### 13. CLK gate table from 08b clock_extract.json')
try:
    j = json.load(open(r'analysis\443-data\08b-clock\evidence\clock_extract.json', encoding='utf-8'))
    print('  top keys:', list(j.keys())[:8] if isinstance(j, dict) else type(j))
except Exception as e:
    print('  ERR', e)

print('\n#### 14. DTB / kernel negative check')
dts = open(r'work\unpacked\dtb\devicetree.dts', encoding='utf-8', errors='replace').read()
print('  dts lines matching pmic|regulator:', [l.strip() for l in dts.splitlines() if re.search(r'pmic|regulator', l, re.I)][:5])
print('  dts i2c nodes:', [l.strip() for l in dts.splitlines() if re.search(r'i2c@', l, re.I)][:8])
print('  i2c@e005000 status line context:')
for i, l in enumerate(dts.splitlines()):
    if 'i2c@e005000' in l:
        print('   ', dts.splitlines()[i:i + 6])
ks = r'work\unpacked\kernel\kallsyms.csv'
try:
    kt = open(ks, encoding='utf-8', errors='replace').read()
    import csv, io
    rows = list(csv.reader(io.StringIO(kt)))
    print('  kallsyms rows:', len(rows))
    pm = [r for r in rows if r and 'pmic' in r[-1].lower() and 'regulator' not in r[-1].lower()]
    print('  pmic symbol hits:', len(pm), pm[:5])
except Exception as e:
    print('  kallsyms ERR', e)
