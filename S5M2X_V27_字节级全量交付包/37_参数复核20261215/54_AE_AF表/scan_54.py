# -*- coding: utf-8 -*-
"""54 · 0xACDFB0 调用者/返回值消费者、AE/AWB 配置表与 AF 表静态扫描（离线只读）。

只读 work/compress_pr_app.bin、work/emus5m2x/s5m2.c、analysis/226/227 报告与既有 CSV。
用法：.venv-mac/bin/python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/54_AE_AF表/scan_54.py
"""
import os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
APP = os.path.join(ROOT, 'work', 'compress_pr_app.bin')
B = 0x11CA36000
d = open(APP, 'rb').read()
print('app:', len(d), 'bytes; VA = file + 0x%X' % B)

def u32(o): return struct.unpack_from('<I', d, o)[0]
def u64(o): return struct.unpack_from('<Q', d, o)[0]

def bl_target(o):
    w = u32(o)
    if (w & 0xFC000000) != 0x94000000:
        return None
    imm = w & 0x03FFFFFF
    if imm & 0x02000000:
        imm -= 0x04000000
    return o + imm * 4

def bl_callers(tfile):
    return [o for o in range(0, len(d) - 3, 4) if bl_target(o) == tfile]

print('\n== 0xACDFB0 调用者（BL → file 0xACDFB0 / VA 0x11D503FB0）')
callees = {
    0xACDFB0: 'CE_STAT_AEAWB_Ctrl 设置入口',
    0x109C100: '0x11DAD2100',
    0x109C460: '0x11DAD2460',
    0x109C700: '0x11DAD2700',
    0x1090B30: '0x11DAC6B30',
    0x109C820: '0x11DAD2820',
    0xCD9BD0: '配置应用函数 0xCD9BD0',
}
for tf, name in callees.items():
    c = bl_callers(tf)
    print('  file 0x%06X %-28s callers: %s' % (tf, name, ', '.join('0x%X' % x for x in c) or '(none)'))

print('\n== 0xACE680 字符串指针表（CE_STAT_AEAWB_Ctrl 语义）')
for off in range(0xACE678, 0xACE6E8, 8):
    v = u64(off)
    note = ''
    if B <= v < B + len(d):
        note = d[v - B:v - B + 64].split(b'\0')[0].decode('utf-8', 'replace')
    print('  [0x%X] = 0x%X %s' % (off, v, note))

print('\n== 0xCD9BD0 配置表来源与指针')
print('  [0xACE690] = 0x%X (4×0x38 B unit 状态对象)' % u64(0xACE690))
print('  [0xCDC020] = 0x%X (0xCD9BD0 的 [0x11D712020] 配置对象表)' % u64(0xCDC020))
pat = struct.pack('<Q', u64(0xCDC020))
pos, p = [], 0
while True:
    p = d.find(pat, p)
    if p < 0: break
    pos.append(p); p += 1
print('  0x%X qword 引用: %s' % (u64(0xCDC020), ', '.join('0x%X' % x for x in pos)))

print('\n== 调用点返回值消费')
for o in [0xcda010, 0xcda014, 0xcda654, 0xcda658]:
    print('  file 0x%X: %08X' % (o, u32(o)))

print('\n== PD/AF 表与 0x38A020 / 0x937050')
print('  [0x38A0F8] = 0x%X -> file 0x%X' % (u64(0x38A0F8), u64(0x38A0F8) - B))
print('  0x1500DC0 7×20B 首列:', [u32(0x1500DC0 + i * 20) for i in range(7)])
print('  0x1500CE0 u32[0..5]:', [u32(0x1500CE0 + i * 4) for i in range(6)])
for o in [0x38A05C, 0x9370DC, 0x9370E0, 0x93710C]:
    print('  file 0x%X: %08X' % (o, u32(o)))

print('\n== MICON / 菜单字符串')
for kw in [b'MICON', b'AF-S', b'AF-C', b'sub_micon_ctrl_add.c', b'AFFrameDisplay', b'PDAFFrame']:
    print('  %-24s %d' % (kw.decode(), d.count(kw)))
print('  IO_PRO.STAT.AF 字段名 @0x222a000:', d[0x222a000:0x222a050].split(b'\0')[0])
print('\nSCAN DONE')
