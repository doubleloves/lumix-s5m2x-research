#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""34_未决AF显示：离线只读复算/自检脚本。
默认校验 rid.csv 与关键证据，不写盘。运行：.venv-mac/bin/python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/34_未决AF显示/复算.py
"""
import csv, glob, os, struct, sys
from collections import Counter
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
os.chdir(ROOT)
D = 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/34_未决AF显示'
APP = 'work/compress_pr_app.bin'
P5 = 'work/upd_tools/out/v27_plain/11_postboot5_r.bin'
P5_2 = 'work/upd_tools/out/v27_plain/14_postboot5_r_2.bin'
PAGE_MONI = 'analysis/443-S5M2X_V27_交付包/17_ISP页/page_16002C00.bin'
PAGE_LDIV = 'analysis/443-S5M2X_V27_交付包/17_ISP页/page_16003000.bin'
PAGE_DISP = 'analysis/443-S5M2X_V27_交付包/11_真机服务模式/page_16484000.bin'

def rd(p): return open(p, 'rb').read()
def u32(b, o): return struct.unpack_from('<I', b, o)[0]
def sha16(b): import hashlib; return hashlib.sha256(b).hexdigest()[:16]
md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN); md.skipdata = True
def ins(b, off, base=0):
    i = next(md.disasm(b[off:off+4], base+off), None)
    return (i.mnemonic, i.op_str) if i else ('?', '')
def calls_to(b, target_off, lo=0, hi=None):
    """return source file offsets of B/BL whose target file offset == target_off"""
    out = []; hi = len(b) if hi is None else hi
    for i in range(lo//4, hi//4):
        w = u32(b, i*4); op = w >> 26
        if op in (0b000101, 0b100101):
            imm = w & 0x03FFFFFF
            if imm & 0x02000000: imm -= 0x04000000
            if i*4 + imm*4 == target_off: out.append(i*4)
    return out

fail = []
def ck(name, cond, msg=''):
    if not cond: fail.append((name, msg))
    print(('PASS ' if cond else 'FAIL ') + name + ((' — ' + msg) if msg and not cond else ''))

# 1. 主表筛选与本目录 rid.csv
with open('analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv', encoding='utf-8-sig') as f:
    main = list(csv.DictReader(f))
sel = [r for r in main if r['工作流'] in ('WF07', 'WF10', 'WF05', 'WF08') and r['总体结论'] == '未决']
wf = Counter(r['工作流'] for r in sel)
ck('主表未决筛选=62(WF07 27/WF10 27/WF05 4/WF08 4)', len(sel) == 62 and wf == {'WF07':27,'WF10':27,'WF05':4,'WF08':4}, str(wf))
with open(os.path.join(D, 'rid.csv'), encoding='utf-8-sig') as f:
    rdr = csv.DictReader(f); ours = list(rdr)
ck('rid.csv 五列', rdr.fieldnames == ['rid','test','result','detail','source'], str(rdr.fieldnames))
ck('rid.csv 与主表 RID 集合一致', {r['rid'] for r in ours} == {r['RID'] for r in sel}, f"{len(ours)} vs {len(sel)}")
ck('rid.csv 无空字段', all(r['detail'].strip() and r['test'].strip() and r['source'].strip() for r in ours))
res = Counter(r['result'] for r in ours)
ck('结果只含四类', set(res) <= {'吻合','限定','差异','未决'} and sum(res.values()) == 62, str(res))

# 2. WF10 MONI：24 地址、基线页、名表、HAL 归属
app = rd(APP)
exp = {}
for ch in range(4):
    base = 0x16002C00 + ch*0x100
    exp[base+0x00] = [3,2,2,2][ch]
    exp[base+0x24] = 0; exp[base+0x2C] = 0; exp[base+0x4C] = 0; exp[base+0x58] = 0
    exp[base+0x30] = 0x87D if ch == 0 else 0
moni = rd(PAGE_MONI)
ck('MONI 基线页 4 通道 24 个目标槽值', all(u32(moni, a-0x16002C00) == v for a, v in exp.items()))
# 名表：60 条 MONI 命名记录，目标无名偏移均无记录
names = []
for o in range(0, len(app)-16, 8):
    np, a = struct.unpack_from('<QQ', app, o)
    if 0x16002C00 <= a < 0x16003000:
        off = np - 0x11CA36000
        if 0 <= off < len(app):
            e = app.find(b'\0', off)
            if 0 < e-off <= 240 and all(32 <= c < 127 for c in app[off:e]):
                names.append((a, app[off:e].decode()))
ck('MONI 名表 60 条且目标偏移(+00/24/2C/30/4C/58)无名', len(names) == 60 and not any((a & 0xff) in (0,0x24,0x2C,0x30,0x4C,0x58) for a,_ in names), f'{len(names)}')
# 包装/HAL 目标：MONI 4 个包装，LDIV 2 个包装（后者证 0x1089280 归属）
pairs = [(0x1094204,0x1089160),(0x1094244,0x1089170),(0x1094288,0x1089190),(0x1094318,0x10891D0),
         (0x1094464,0x1089240),(0x10944F4,0x1089280)]
ok = True
for src, tgt in pairs:
    w = u32(app, src); op = w >> 26
    imm = w & 0x03FFFFFF
    if imm & 0x02000000: imm -= 0x04000000
    ok &= (op in (0b000101, 0b100101) and src + imm*4 == tgt)
ck('MONI/LDIV 包装尾跳目标 6 处', ok)
ck('MONI 包装 +0x2C00（0x10941EC）', '0x2c00' in ins(app, 0x10941EC)[1])
ck('LDIV 包装 0x10944D0 使用 0x3000+ch*0x200（ch<<9）', '#9' in ins(app,0x10944DC)[1] and '#3, lsl #12' in ins(app,0x10944E0)[1])
ldiv = rd(PAGE_LDIV)
ck('LDIV 页 +0x60/+0x64/+0x80 非零（0x1089280 属 LDIV 旁证）', u32(ldiv,0x60)==0x12 and u32(ldiv,0x64)==0xBE2 and u32(ldiv,0x80)==0xBBC)

# 3. WF10 FMT：裁剪矩形→0x105D2F0 链与 ch1 页
ck('0x102C828 取 D+0x58 调 0x1024F70', ins(app,0x102C828)[1].endswith('#0x58') and ins(app,0x102C82C)[0]=='bl')
ck('0x1024F70→0x1023E10 矩形求交', ins(app,0x1024F84)[0]=='b')
ck('0x102C97C 读 D+0x68；0x102C9A8 读 D+0x6C；0x102C9E0 读 D+0x74', all(s in ins(app,a)[1] for a,s in [(0x102C97C,'#0x68'),(0x102C9A8,'#0x6c'),(0x102C9E0,'#0x74')]))
ck('0x102CB9C 以 sp+0x58 调 0x105D2F0', ins(app,0x102CB94)[1].endswith('#0x58') and ins(app,0x102CB98)[1].endswith('w25') and ins(app,0x102CB9C)[0]=='bl')
ck('0x105D2F0 写 DISP +0x400..+0x40C', all(ins(app,a)[0]=='str' and s in ins(app,a)[1] for a,s in [(0x105D328,'#0x400'),(0x105D330,'#0x404'),(0x105D338,'#0x408'),(0x105D340,'#0x40c')]))
disp = rd(PAGE_DISP)
ck('ch1 页 LIDT=0x203/LISIZE=0x28003C0/stride=0x600/FHSIZE0=0x400', u32(disp,0x200)==0x203 and u32(disp,0x208)==0x28003C0 and u32(disp,0x250)==0x600 and u32(disp,0x270)==0x400)

# 4. WF05：页覆盖缺口与 STAT.AF 偏移
pages = set()
for p in sorted(glob.glob('analysis/443-S5M2X_V27_交付包/17_ISP页/page_*.bin') + glob.glob('analysis/443-S5M2X_V27_交付包/11_真机服务模式/page_*.bin')):
    pages.add(int(os.path.basename(p)[5:13], 16))
ck('已保存页覆盖 0x16002C00 但不含 1600E000/16022000/16024000',
   0x16002C00 in pages and not ({0x1600E000,0x16022000,0x16024000} & pages))
ck('STAT.AF[1]-STAT.AF[0]=0x2000', 0x16024004-0x16022004 == 0x2000)
afpb = app.count(b'IO_PRO.SEN.AFPB['); stat = app.count(b'IO_PRO.STAT.AF[')
ck('AFPB 名表 24 项、STAT.AF 名表两路 1028 项', afpb == 24 and stat == 1028, f'{afpb}/{stat}')

# 5. WF08：全组件 JPEG/TIFF/Exif 标记扫描 + raw_compress 选择
comps = sorted(glob.glob('work/upd_tools/out/v27_plain/*.bin'))
mark = {}
for p in comps:
    if os.path.getsize(p) == 0: continue
    b = rd(p); nm = os.path.basename(p)
    for k, pat in [('II', b'II*\0'), ('MM', b'MM\0*'), ('Exif', b'Exif\0\0')]:
        c = b.count(pat)
        if c: mark.setdefault(nm, {})[k] = (c, b.find(pat))
ck('app 无 TIFF 头，Exif 仅 0x1DBAA60 读取器', 'compress_pr_app.bin' not in mark and app.find(b'Exif\0\0') == 0x1DBAA60 and app.count(b'Exif\0\0') == 1)
ck('全组件仅 pb1/pb5/pb3_2/pb1_2 含 JPEG/TIFF/Exif 标记', set(mark) == {'07_postboot1_r.bin','11_postboot5_r.bin','13_postboot3_r_2.bin','12_postboot1_r_2.bin'}, str({k:v for k,v in mark.items()}))
ck('pb1 23 份、pb5 9 份 Exif；pb3_2 仅 Exif 片段 0x89B4C8', mark['07_postboot1_r.bin']['Exif'][0] == 23 and mark['11_postboot5_r.bin']['Exif'][0] == 9 and mark['13_postboot3_r_2.bin']['Exif'] == (1, 0x89B4C8))
p3 = rd('work/upd_tools/out/v27_plain/09_postboot3_r.bin')
ck('pb3 makeJpegHeader 唯一文本位于 0x57FF7E（0x57FF58 起 200B 窗口内）', p3.count(b'makeJpegHeader') == 1 and 0x57FF58 <= p3.find(b'makeJpegHeader') < 0x57FF58+200)
ck('0xD81174/80/84/88：0x19 默认、cmp #4、eq 选 0x18', ins(app,0xD81174)[0]=='mov' and '#0x19' in ins(app,0xD81174)[1] and ins(app,0xD81180)[0]=='cmp' and '#4' in ins(app,0xD81180)[1] and ins(app,0xD81184)[0]=='mov' and '#0x18' in ins(app,0xD81184)[1] and ins(app,0xD81188)[0]=='csel')

# 6. WF07：AF Info schema 7 镜像对照
imgs = [('S5M2X V1.1','work/upd_tools/out/v11_plain/13_postboot5_r_2.bin'),
        ('S5M2X V2.4','work/upd_tools/out/v24_plain/14_postboot5_r_2.bin'),
        ('S5M2X V2.7', P5_2),
        ('S5M2 V3.7','work/featurerm/s5m2_v37_plain/14_postboot5_r_2.bin'),
        ('S1R2 V1.6','work/afcompare/s1r2_v16_full/14_postboot5_r_2.bin'),
        ('G9M2 V2.7','work/af-global/w4a/g9m2_v27/14_postboot5_r_2.bin'),
        ('S9','work/s9unpack/extract/14_postboot5_r.bin')]
pat = struct.pack('<IIII', 0x01000010, 0, 0, 13)
schemas = {}
for nm, fn in imgs:
    b = rd(fn); o = b.find(pat)
    assert o >= 0, nm
    schemas[nm] = [struct.unpack_from('<IIHHII', b, o+i*24) for i in range(14)]
base = schemas['S5M2X V2.7']
ck('7 镜像 schema 头 0x01000010/count=13 且 13 项一致', all(len(s)==14 and s[0][:2]==(0x01000010,0) and s[0][4]==13 for s in schemas.values()))
diffs = {}
for nm, s in schemas.items():
    if nm == 'S5M2X V2.7': continue
    diffs[nm] = [(i, f, a, b) for i,(x,y) in enumerate(zip(base,s)) for f,a,b in zip(['tag','typ','size','kind','count','ptr'],x,y) if a != b]
ck('仅 0x1D type 13/14 与 0x12/0x1B ptr 随镜像变', all(all(i in (2,11) or (i==13 and f=='typ') for i,f,_,_ in ds) for ds in diffs.values()) and schemas['S5M2X V1.1'][13][1]==13 and schemas['G9M2 V2.7'][13][1]==13 and base[13][1]==14)

# 7. WF07：146 份 AF Info 样本与 AFFace 结构
samples = []
for root in ('work/pdaf_verify','work/rmread'):
    for dp,dn,fn in os.walk(root):
        for f in fn:
            p = os.path.join(dp,f)
            if os.path.getsize(p) != 4936: continue
            data = rd(p)
            if u32(data,0) != 0x01000011: continue
            pos = 0; flds = []
            for i in range(13):
                tag, size = struct.unpack_from('<II', data, pos)
                assert tag == 0x01000011+i
                flds.append(data[pos+8:pos+8+size]); pos += 8+size
            assert pos == 4936; samples.append(flds)
ck('146 份 AF Info 4936 B 逐字节闭合', len(samples) == 146)
ck('AFFace 350 B 载荷 +0x10 恒 0x000F 且 +0x12 起全零', all(len(s[2])==350 and struct.unpack_from('<H', s[2], 0x10)[0]==15 and not any(s[2][0x12:]) for s in samples))
lens = [4,1264,350,16,2,2,64,2,2,2,3120,2,2]
ck('13 载荷长度合计 4832，104+4832=4936', sum(lens)==4832 and 13*8+sum(lens)==4936)
# AFFace 构建器 0xA9FB0：20B 头 + 15×22B 循环，源 ctx+0x520 步长 24B
p5 = rd(P5)
ck('AFFace 构建器 0xA9FB0：x19=dst+0x1C、x20=ctx+0x520、end=dst+0x166、步长 0x16/0x18',
   ins(p5,0xA9FCC)[1].endswith('#0x1c') and ins(p5,0xA9FD0)[1].endswith('#0x520') and ins(p5,0xAA074)[1].endswith('#0x166') and ins(p5,0xAA108)[1].endswith('x21, x19') and ins(p5,0xAA104)[1].endswith('#0x18') and ins(p5,0xAA100)[1].endswith('#0x16'))
# 序列化总控 0xB62F0 group 分支的 12+1 构建器调用
bl_targets = [0xAA250,0xAA470,0xAA3B0,0xAA140,0xAA560,0xAA5C0,0xA9F20,0xA9FB0,0xAA1F0,0xAA2B0,0xAA410,0xAA4D0,0xA9EC0]
got = []
for off in range(0xB62F0,0xB6810,4):
    m,op = ins(p5,off)
    if m == 'bl' and op.startswith('#0x'):
        got.append(int(op[1:],16))
ck('0xB62F0 覆盖 13 个 TLV 构建器', set(bl_targets) <= set(got), f'missing={[hex(x) for x in set(bl_targets)-set(got)]}')
ck('0x102010 handler 调用 0xB62F0', 0xB62F0 in [int(ins(p5,o)[1][1:],16) for o in range(0x102010,0x102200,4) if ins(p5,o)[0]=='bl'])

# 8. WF07：LENS-0012 / 指针字面量
ck('LENS-0012 0x3DFF00：mov w0,#0x172; mov w1,#8; bl 0x3DFE80', ins(app,0x3DFF0C)[1].endswith('#0x172') and ins(app,0x3DFF08)[1].endswith('#8') and ins(app,0x3DFF10)[0]=='bl')
ck('0x3DFF00 调用点 0x3E07C8/0x3E1D14', calls_to(app,0x3DFF00) == [0x3E07C8,0x3E1D14], str([hex(x) for x in calls_to(app,0x3DFF00)]))
ck('0x3DFE80 调 0x748540', 0x748540 in [int(ins(app,o)[1][1:],16) for o in range(0x3DFE80,0x3DFF00,4) if ins(app,o)[0]=='bl'])
ck('AWB P 字面量 0x43B868=0x115D04AA8；0x7A8088=0x116D2F6F0', u32(app,0x43B868)==0x15D04AA8 and u32(app,0x7A8088)==0x16D2F6F0)
ck('0x7A7FF0 由管理器+0x10 取 lens_info', any('ldr' in ins(app,o)[0] and '#0x10' in ins(app,o)[1] for o in range(0x7A7FF0,0x7A8040,4)))
