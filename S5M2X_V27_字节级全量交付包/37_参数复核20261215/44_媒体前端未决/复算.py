#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""44_媒体前端未决 离线复算/自检（只读本仓库文件；不联网、不碰设备/模拟器）。
用法：.venv-mac/bin/python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/44_媒体前端未决/复算.py
"""
import csv, hashlib, os, struct, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
D = ROOT / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/44_媒体前端未决'
MAIN = ROOT / 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv'
V27 = ROOT / 'work/upd_tools/out/v27_plain'
REAL = ROOT / 'work/realread/20261207'

checks = []
def ck(name, cond, msg=''):
    checks.append((name, bool(cond), msg))
    print(('PASS ' if cond else 'FAIL ') + name + ((' | ' + msg) if msg and not cond else ''))

def rd(p):
    return Path(p).read_bytes()

# 1. 主表筛选：总体结论=='未决' 且前缀属于所列集合（含 MED 3 条；当前表无 MED3 前缀行）
want_pref = {'CPLL','AAC','AUDMAP','CODEC','MED4','MED3','MED','MISC','EXIF2','FMT','SEN5','SEN','BOOT'}
with open(MAIN, encoding='utf-8-sig', newline='') as f:
    allrows = list(csv.DictReader(f))
sel = [r for r in allrows if r['总体结论'] == '未决' and r['前缀'] in want_pref]
selset = [r['RID'] for r in sel]
ck('主表筛选 24 条', len(sel) == 24, f'got {len(sel)}')
ck('前缀集合与计数', sorted(set(r['前缀'] for r in sel)) == sorted(['BOOT','SEN','MISC','EXIF2','MED','FMT','AAC','AUDMAP','CODEC','CPLL','MED4','SEN5']),
   str(sorted(set(r['前缀'] for r in sel))))
from collections import Counter
cnt = Counter(r['前缀'] for r in sel)
ck('前缀计数', cnt == Counter({'CPLL':3,'AAC':2,'AUDMAP':2,'CODEC':1,'MED4':1,'MED':3,'MISC':3,'EXIF2':1,'FMT':2,'SEN5':3,'SEN':1,'BOOT':2}), str(dict(cnt)))

# 2. rid.csv 五列/覆盖/结果分布
with open(D / 'rid.csv', encoding='utf-8-sig', newline='') as f:
    rr = list(csv.reader(f))
ck('rid.csv 表头五列', rr[0] == ['rid','test','result','detail','source'], str(rr[0]))
ridrows = rr[1:]
ck('rid.csv 24 行', len(ridrows) == 24, str(len(ridrows)))
ck('rid 集合等于筛选集', [r[0] for r in ridrows] == selset, f'{set(r[0] for r in ridrows)^set(selset)}')
ck('rid 无重复', len(set(r[0] for r in ridrows)) == 24)
ck('result 四值之一', all(r[2] in {'吻合','差异','限定','未决'} for r in ridrows))
ck('detail/source 非空', all(r[3].strip() and r[4].strip() for r in ridrows))
res = Counter(r[2] for r in ridrows)
ck('结果分布 限定2/未决22', res == Counter({'限定':2,'未决':22}), str(dict(res)))
ck('限定项为 FMT-0023/0024', {r[0] for r in ridrows if r[2]=='限定'} == {'FMT-0023','FMT-0024'})

# 3. targets.csv 结构与偏移有效性
with open(D / 'targets.csv', encoding='utf-8-sig', newline='') as f:
    tr = list(csv.DictReader(f))
ck('targets 表头', list(tr[0].keys()) == ['rid','module','offset','topic'], str(list(tr[0].keys())))
ck('targets RID 均在 rid 集', all(r['rid'] in selset for r in tr)
   and len(set(r['rid'] for r in tr)) == 24, f"rids={len(set(r['rid'] for r in tr))}")
sizes = {'app': len(rd(ROOT/'work/compress_pr_app.bin')), 'pb1': len(rd(V27/'07_postboot1_r.bin')),
         'pb3': len(rd(V27/'09_postboot3_r.bin')), 'pb3_2': len(rd(V27/'13_postboot3_r_2.bin')),
         'loader1': len(rd(V27/'01_loader1.bin')), 'rtos': len(rd(ROOT/'rtos_x27.bin')) if (ROOT/'rtos_x27.bin').exists() else None}
bad = []
for r in tr:
    off, mod = r['offset'], r['module']
    if off in ('-', '') or off.startswith('0x25_') or not off.startswith('0x'):
        continue
    if mod in sizes and sizes[mod] is not None:
        v = int(off, 16)
        if v >= sizes[mod]:
            bad.append((r['rid'], mod, off, sizes[mod]))
ck('targets 可校验偏移均在文件内', not bad, str(bad[:5]))
ck('targets 每 RID 至少 1 行', all(any(r['rid']==x for r in tr) for x in selset))

# 4. 关键原始数据与代码复算
app = rd(ROOT/'work/compress_pr_app.bin')
# 4.1 FMT live/服务模式页
p16485 = rd(REAL/'page_16485000.bin'); p16484 = rd(REAL/'page_16484000.bin')
u32 = lambda b,o: struct.unpack_from('<I', b, o)[0]
ck('DISP ch1 OVSIZE/OHSIZE=640/960', (u32(p16485,0x328), u32(p16485,0x32c)) == (640,960))
ck('DISP ch1 LIDT/LISIZE/L0YHGA/FHSIZE0', (u32(p16484,0x200),u32(p16484,0x208),u32(p16484,0x250),u32(p16484,0x270)) == (0x203,0x28003c0,0x600,0x400))
ck('新发现：DISP ch1 +0x13A8/+0x13AC=480/640', (u32(p16485,0x3a8),u32(p16485,0x3ac)) == (480,640))
r14 = (ROOT/'analysis/443-S5M2X_V27_交付包/11_真机服务模式/14-真机服务模式只读.md').read_text(encoding='utf-8')
ck('14 报告记 OHSIZE=960/OVSIZE=640 与 H3′ 排除', ('OHSIZE=960' in r14 or 'OHSIZE=+0x132C=960' in r14) and 'OVSIZE=640' in r14 and 'H3′（输出窗口半幅）正式排除' in r14)
# 4.2 AVIO 配置写路径与未启动态页
pavio = rd(REAL/'page_0E200000.bin')
ck('AVIO 未启动态页关键值', (u32(pavio,0x100),u32(pavio,0x108),u32(pavio,0x110),u32(pavio,0x114),u32(pavio,0x128)) == (1,1,8,0xfff8,0x7fff))
try:
    from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    BASE = 0x11CA36000
    def insns(off, n=256):
        return list(md.disasm(app[off:off+n], BASE+off))
    def bl_tgts(off, n=256):
        out=[]
        for i in insns(off,n):
            if i.mnemonic == 'bl' and i.op_str.startswith('#'):
                out.append(int(i.op_str[1:],16)-BASE)
        return out
    ck('0xAFED20 调用 AVIO 配置包装 0x99D170', 0x99D170 in bl_tgts(0xAFED20, 0x400))
    ck('0x99D170 调用 0x99D7A0 配置写者', 0x99D7A0 in bl_tgts(0x99D170, 0x40))
    ck('0x103FD00 附近调用 0xAFED20', 0xAFED20 in bl_tgts(0x103FCC0, 0x80))
    w110 = [i for i in insns(0x99D7A0, 0x200) if i.mnemonic=='str' and '0xe20' in i.op_str]
    # 通过助手：列出 0x99D7A0 中所有 mov/movk + str 到 0xE20xxxx 的粗略出现
    txt = '\n'.join(f'{i.mnemonic} {i.op_str}' for i in insns(0x99D7A0,0x200))
    ck('0x99D7A0 写 +0x110/+0x114（AVIO 主控窗）',
       'mov x2, #0x110' in txt and 'str w3, [x2]' in txt and 'str w3, [x2, #4]' in txt and '0xe20' in txt)
    # Codec FLL init at 0x3DFF00
    code = '\n'.join(f'{i.mnemonic} {i.op_str}' for i in insns(0x3DFF00,0x90))
    ck('0x3DFF00 写 FLL1/SYSCLK 初值(0x172=8,0x176=0,0x100=0x42,0x101=0x444)',
       all(x in code for x in ['#0x172','#0x176','#0x100','#0x101','#0x444','#0x42']))
except Exception as ex:
    ck('capstone 反汇编检查', False, repr(ex))
# 4.3 Codec/PLL 原始资料存在
ck('95-codec-pll 结论文件存在', (ROOT/'analysis/443-data/95-codec-pll/section.md').exists())
ck('madera 寄存器头存在', (ROOT/'work/oss/panasonic/linux-4.19.124/include/linux/mfd/madera/registers.h').exists())
ck('Codec FLL1 配置注记(0x176=0 MCLK1, N=8)', 'N=8' in (ROOT/'analysis/443-data/95-codec-pll/section.md').read_text(encoding='utf-8'))
# 4.4 music / LUT / grid / EXIF / DNG / loader1
ck('app 含 audio_slideshow/SoundPlay 串族区', b'audio_slideshow' in app[0x153d500:0x153dc00] and b'MusicStop' in app[0x153d500:0x153dc00])
ck('music 组件 3,538,944 B', os.path.getsize(V27/'25_music.bin') == 3538944)
ck('LUT 字符串/组件名存在', app.find(b'LUT_3D_SIZE',0x1e8f000)==0x1e8f978 and app.find(b'lut_data',0x1e2cf00)==0x1e2d060)
ck('app 标准 TIFF 头字面量 0 / Exif 标识 1', app.count(b'II*\x00')==0 and app.count(b'MM\x00*')==0 and app.count(b'Exif\x00\x00')==1)
ck('app LJPEG 表 0', app.count(b'LJPEG')==0)
ck('loader1 原始字节无 ECDSA/P-256 明文标记', app is not None and rd(V27/'01_loader1.bin').count(b'ECDSA')==0 and rd(V27/'01_loader1.bin').count(b'P-256')==0)
gd = [rd(ROOT/f'work/upd_tools/out/v{v}_plain/49_grid_data.bin') for v in (24,25,26,27)]
ck('V24–V27 grid_data 全零 2,359,296 B', all(len(d)==2359296 and d.count(0)==len(d) for d in gd) and all(hashlib.sha256(d).hexdigest()[:8]=='96a12dee' for d in gd))
# 4.5 SEN 页覆盖缺口：两批存档无 AFPB/STAT.AF 页
pages = list((ROOT/'analysis/443-S5M2X_V27_交付包/17_ISP页').glob('page_*.bin')) + list((ROOT/'analysis/443-S5M2X_V27_交付包/11_真机服务模式').glob('page_*.bin'))
names = {p.name for p in pages}
ck('两批页无 1600E000/16022000/16024000', not any(x in names for x in ('page_1600E000.bin','page_16022000.bin','page_16024000.bin')))
# 4.6 PMU 页与服务模式记录
ck('PMU 0x0DFF0000 全 0 / 0x0DFFF000 非零', rd(REAL/'page_0DFF0000.bin').count(0)==1024 and rd(REAL/'page_0DFFF000.bin').count(0)<1024)
ck('14 报告 PMU 页关键值', '0x08160217' in r14 and '0x70000007' in r14)
# 4.7 README/产物齐全
ck('目录四件齐全', all((D/x).exists() for x in ['rid.csv','targets.csv','README.md','复算.py']) and not (D/'自检.txt').exists())
ck('README 覆盖 24 条与四文件名', (D/'README.md').exists() and all(x in (D/'README.md').read_text(encoding='utf-8') for x in ['24','rid.csv','targets.csv','复算.py','FMT-0023','BOOT-0010']))

nfail = sum(1 for _,ok,_ in checks if not ok)
print(f'媒体前端未决 自检: {len(checks)-nfail}/{len(checks)} PASS, {nfail} FAIL')
print(f'== {len(checks)-nfail}/{len(checks)} PASS, {nfail} FAIL ==')
sys.exit(1 if nfail else 0)
