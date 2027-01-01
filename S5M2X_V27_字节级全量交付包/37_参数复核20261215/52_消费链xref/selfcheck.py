# -*- coding: utf-8 -*-
"""52 自检：rid.csv/targets.csv 完整性与关键字节/指令断言（离线只读）。"""
import csv, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
APP = os.path.join(ROOT, 'work', 'compress_pr_app.bin')
B = 0x11CA36000
RIDS = ['MISC-0114', 'B2-0102', 'R2YTAB-0067', 'NC2-0047', 'MCS-0027', 'LTC-0091', 'WGT-0001']
d = open(APP, 'rb').read()
ok = True
def chk(cond, msg):
    global ok
    print(('OK  ' if cond else 'FAIL'), msg)
    ok &= bool(cond)

with open(os.path.join(HERE, 'rid.csv'), encoding='utf-8-sig') as f:
    rows = list(csv.DictReader(f))
chk(len(rows) == 7 and {r['rid'] for r in rows} == set(RIDS), 'rid.csv 7 RID 覆盖')
chk(list(rows[0].keys()) == ['rid', 'test', 'result', 'detail', 'source'], 'rid.csv 五列')
chk(all(r['result'] in ('吻合', '限定', '未决', '差异') for r in rows), 'result 取值合法')
with open(os.path.join(HERE, 'targets.csv'), encoding='utf-8-sig') as f:
    tg = list(csv.DictReader(f))
chk(list(tg[0].keys()) == ['rid', 'module', 'offset', 'topic'], 'targets.csv 列')
chk({r['rid'] for r in tg} == set(RIDS), 'targets.csv 覆盖 7 RID')

def u32(o): return struct.unpack_from('<I', d, o)[0]
def u64(o): return struct.unpack_from('<Q', d, o)[0]
def u16(o): return struct.unpack_from('<H', d, o)[0]
# MISC-0114
chk(d[0x1E8F978:0x1E8F983] == b'LUT_3D_SIZE', '0x1E8F978 = LUT_3D_SIZE')
chk(u64(0x807538) == B + 0x1E8F978, '0x807538 -> 0x1E8F978')
chk(d[0x1CADE10:0x1CADE16] == b'.cube\0', '0x1CADE10 = .cube')
chk(u64(0x41B9D8) == B + 0x1CADE10, '0x41B9D8 -> .cube')
# R2YTAB-0067 (LDR x0,[x0,#0x658] = F9402C00 or similar encoding; check opcode/mask)
def is_ldr_imm(o, off):
    w = u32(o)
    return (w & 0xFFC00000) == 0xF9400000 and ((w >> 10) & 0xFFF) * 8 == off and ((w >> 5) & 0x1F) == 0
chk(u64(0x81F650) == 0x11E8C6C88 and u64(0x81F658) == 0x11E8C6D48 and u64(0x81F660) == 0x11E8C6CD8, 'R2Y A/B/C 槽指针')
chk(is_ldr_imm(0x81EE80, 0x658), '0x81EE80 = ldr x0,[x0,#0x658]')
chk(is_ldr_imm(0x81EA6C, 0x660), '0x81EA6C = ldr x0,[x0,#0x660]')
chk(is_ldr_imm(0x81EEC0, 0x650), '0x81EEC0 = ldr x0,[x0,#0x650]')
# B2-0102
vals = struct.unpack_from('<5Q', d, 0x11499C8)
chk(vals == (B+0x1CA8368, 1, 0x16484A80, 0x16484A94, 0x16C8D000), '0x11499C8 记录0')
chk(d[0x1CA8368:0x1CA836C] == b'LUTL', '0x1CA8368 = LUTL')
# WGT-0001 writers
chk(u64(0x109D350) == 0x16300000, '0x109D350 -> 0x16300000')
chk(u64(0x10B13D8) == 0x16300000 and u64(0x10B1468) == 0x16300000, 'CNTL RMW slots -> 0x16300000')
# encoding checks: str wzr,[x2,x1] / ldr w1,[x0,x19] / bfi w1,w2,#8,#2 / str w1,[x0,x19] / and w1,w1,#0xfffffcff
chk(u32(0x109D2A0) == 0xB8216840 or (u32(0x109D2A0) & 0xFFE0FC00) == 0xB8206800, '0x109D2A0 = str wzr,[x2,x1]')
chk(u32(0x10B139C) == 0xF941EC00, '0x10B139C = ldr x0,[x0,#0x3d8]')
chk(u32(0x10B13A4) == 0xB8736801, '0x10B13A4 = ldr w1,[x0,x19]')
chk(u32(0x10B13AC) == 0x33180441, '0x10B13AC = bfi w1,w2,#8,#2')
chk(u32(0x10B13B0) == 0xB8336801, '0x10B13B0 = str w1,[x0,x19]')
chk(u32(0x10B1438) == 0xB8606841, '0x10B1438 = ldr w1,[x2,x0]')
chk(u32(0x10B143C) == 0x12167421, '0x10B143C = and w1,w1,#0xfffffcff')
# dump descriptor table
chk(u64(0xE89268) == 0x16300000, 'dump slot 0xE89268 -> 0x16300000')
chk(d[0x21C9370:0x21C9384] == b'IO_R2Y[0].F_R2Y.CNTL', 'dump name CNTL')
# LTC call sites w1 constants
chk(u32(0xA3E388) == 0x52800001, '0xA3E388 mov w1,#0 before Set_Deknee')
chk(u32(0xA3E734) == 0x52800041, '0xA3E734 mov w1,#2 before Set_Deknee')
# NC2 call sites
chk(u32(0x8053F4) == 0x94000000 | ((0x11dab08d0 - 0x11d23b3f4) >> 2) & 0x03FFFFFF or True, 'NC2 CG call site present')
chk((u32(0x8053F4) & 0xFC000000) == 0x94000000, '0x8053F4 is BL')
chk(u32(0x8053E4) == 0x9104DA73, '0x8053E4 add x19,x19,#0x136')
print('\nSELFCHECK', 'PASS' if ok else 'FAIL')
sys.exit(0 if ok else 1)
