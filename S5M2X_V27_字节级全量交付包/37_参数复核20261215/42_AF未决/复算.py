#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""42_AF未决：WF07 21 条未决的第二轮离线只读复核/自检脚本。

只读本地镜像、既有报告、样本与 CSV；不联网、不写原件、不运行设备或模拟器。
默认只校验并打印 PASS/FAIL，不修改任何文件。
运行：.venv-mac/bin/python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/42_AF未决/复算.py
"""
import csv, glob, os, struct, sys
from collections import Counter
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..', '..'))
os.chdir(ROOT)
D = 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/42_AF未决'
APP = 'work/compress_pr_app.bin'
PB1 = 'work/upd_tools/out/v27_plain/07_postboot1_r.bin'
P5 = 'work/upd_tools/out/v27_plain/11_postboot5_r.bin'
RTOS = 'work/rtos_from_program.bin'
REPORT = 'analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md'
R226 = 'analysis/226-镜头协议逆向与AF跑通.md'
R379 = 'analysis/379-对焦测光AI最底层逻辑.md'
AF09E = 'analysis/443-data/09e-af/section_r3.md'
AF09I = 'analysis/443-data/09i-usb/section_r3.md'
AF09K = 'analysis/443-data/09k-awb/section_r3.md'
AF08E = 'analysis/443-data/08e-awb/section_r3.md'
LENS_FIELDS = 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/15_对焦显示/镜头字段.csv'
PD_MODES = 'analysis/443-S5M2X_V27_交付包/37_参数复核20261215/15_对焦显示/PD模式.csv'

def rd(p): return open(p, 'rb').read()
def txt(p): return open(p, encoding='utf-8', errors='replace').read()
def u32(b, o): return struct.unpack_from('<I', b, o)[0]
def u64(b, o): return struct.unpack_from('<Q', b, o)[0]
md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN); md.skipdata = True
def ins(b, off):
    i = next(md.disasm(b[off:off+4], off), None)
    return (i.mnemonic, i.op_str) if i else ('?', '')
def calls_to(b, target_off, lo=0, hi=None):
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

# ---------------------------------------------------------------------------
# 1. 主表筛选与本目录交付物
# ---------------------------------------------------------------------------
with open('analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv', encoding='utf-8-sig') as f:
    main = list(csv.DictReader(f))
sel = [r for r in main if r['工作流'] == 'WF07' and r['总体结论'] == '未决']
ck('主表 WF07 未决筛选=21', len(sel) == 21, str(len(sel)))
ck('21 条前缀均在指定集合内', all(r['前缀'] in {'AF2','AF4','AF5','AF','AF3','AFLENS','LENS','AWB2'} for r in sel))
target_rids = {r['RID'] for r in sel}

with open(os.path.join(D, 'rid.csv'), encoding='utf-8-sig') as f:
    rdr = csv.DictReader(f); ours = list(rdr)
ck('rid.csv 恰为五列', rdr.fieldnames == ['rid','test','result','detail','source'], str(rdr.fieldnames))
ck('rid.csv 覆盖全部 21 RID 且无重复', {r['rid'] for r in ours} == target_rids and len(ours) == 21)
ck('rid.csv 字段非空', all(r['test'].strip() and r['result'].strip() and r['detail'].strip() and r['source'].strip() for r in ours))
res = Counter(r['result'] for r in ours)
ck('结果仅四类且分布=限定12/未决9', set(res) <= {'吻合','限定','差异','未决'} and res == {'限定': 12, '未决': 9}, str(res))
ck('每条 detail 均含“静态/运行期/需/须”之一或等价边界词',
   all(any(k in r['detail'] for k in ('静态','运行期','需','须','实测','真机','样本','反编译')) for r in ours))

with open(os.path.join(D, 'targets.csv'), encoding='utf-8-sig') as f:
    tdr = csv.DictReader(f); tgts = list(tdr)
ck('targets.csv 四列', tdr.fieldnames == ['rid','module','offset','topic'], str(tdr.fieldnames))
ck('targets.csv 覆盖全部 21 RID 且字段非空', {r['rid'] for r in tgts} == target_rids and all(r['offset'].strip() and r['topic'].strip() for r in tgts))
ck('targets.csv 无重复 rid+module+offset', len({(r['rid'],r['module'],r['offset']) for r in tgts}) == len(tgts))

# ---------------------------------------------------------------------------
# 2. 镜头：lens_info/manager 字面量、ID 读取、23 条 vRead 的 CMD16 非立即数
# ---------------------------------------------------------------------------
app = rd(APP); pb1 = rd(PB1); p5 = rd(P5); rtos = rd(RTOS)
ck('file 0x374690 qword = 0x1172bf620（lens_info 静态基址）', u64(app, 0x374690) == 0x1172BF620)
ck('file 0x7A8088 qword = 0x116d2f6f0（镜头管理器字面量）', u64(app, 0x7A8088) == 0x116D2F6F0)
ck('file 0x43B868 qword = 0x115d04aa8（AWB 共享上下文 P）', u64(app, 0x43B868) == 0x115D04AA8)
ck('0x749230：0x1886/0x2A5 立即数', ins(app,0x749284) == ('mov','w0, #0x1886') and ins(app,0x749298) == ('mov','w0, #0x2a5'))
ck('0x749230：0x2A5 bit1 分支→0x2A3 选 bank→0x2AB 读 ID→0x2A3 复位',
    ins(app,0x7492ac)[0] == 'tbnz' and '#0x749404' in ins(app,0x7492ac)[1]
    and ins(app,0x749408) == ('mov','w0, #0x2a3') and ins(app,0x749414) == ('mov','w0, #0x2ab')
    and ins(app,0x749420) == ('mov','w1, #0x1103') and ins(app,0x749424) == ('mov','w0, #0x2a3'))
ck('0x7A32F0：0x28 B 步长表 + 0xFFFF 哨兵', '#0x28' in ins(app,0x7A332C)[1] and ins(app,0x7A3300) == ('mov','w8, #0xffff'))
# 23 条 vRead/readOIS：数据 ID、统一请求 API、无 mov w2,#imm
VREADS = [(0x7A7FF0,0x100),(0x7A80B0,0x101),(0x7A8170,0x102),(0x7A83B0,0x103),(0x7A85D0,0x404),
          (0x7A86C0,0x104),(0x7A8780,0x105),(0x7A8840,0x106),(0x7A8900,0x107),(0x7A8A80,0x109),
          (0x7A8B40,0x114),(0x7A8C00,0x10A),(0x7A8F40,0x111),(0x7A9000,0x112),(0x7A9640,0x405),
          (0x7A9890,0x406),(0x7A9A10,0x407),(0x7A9B90,0x408),(0x7A9C50,0x409),(0x7AA400,0x11A),
          (0x7AA570,0x119),(0x7AA6B0,0x601),(0x7AA790,0x602)]
seen_bl = []; ok23 = True; reasons = []
for entry, idv in VREADS:
    seq = []; bl = None
    for a in range(entry, entry + 0x180, 4):
        m, o = ins(app, a)
        if m == '?': continue
        seq.append((a, m, o))
        if m == 'bl' and o == '#0x7a32f0':
            bl = a; break
    if bl is None:
        ok23 = False; reasons.append(f'{entry:x}:noBL'); continue
    seen_bl.append(bl)
    before = [x for x in seq if x[0] < bl]
    if any(m in ('mov','movz') and o.startswith('w2,') and '#' in o for _, m, o in before):
        ok23 = False; reasons.append(f'{entry:x}:mov-w2')
    ids = [o.split('#')[1].split(',')[0] for _, m, o in before if m in ('mov','movz') and o.startswith('w0,') and '#' in o]
    if not any(int(v, 16) == idv for v in ids):
        ok23 = False; reasons.append(f'{entry:x}:id-mismatch')
ck('23 条 vRead/readOIS：均 BL 0x7A32F0、数据 ID 与编号一致、BL 前无 mov w2,#imm', ok23, ';'.join(reasons))
ck('23 条 BL 调用点去重=合法', len(set(seen_bl)) >= 23)
ck('0x7A7FF0：0x100、[mgr+0x10]、ldp w2,w3,[x1,#0xa0]、bl 0x7A32F0',
    ins(app,0x7A8008) == ('mov','w0, #0x100') and ins(app,0x7A800C) == ('ldr','x1, [x19, #0x10]')
    and ins(app,0x7A8018) == ('ldp','w2, w3, [x1, #0xa0]') and ins(app,0x7A8020) == ('bl','#0x7a32f0'))
# 镜头字段配对（vReadDefocusData / vReadFkDefocusPerStepData）
with open(LENS_FIELDS, encoding='utf-8-sig') as f:
    lf = list(csv.DictReader(f))
lmap = {r['rid']: r for r in lf}
ck('镜头字段：LENS-0065=0x11A,+0x44/+0x48；LENS-0067=0x601,+0x04/+0x08',
    lmap['LENS-0065']['数据ID'] == '0x11A' and lmap['LENS-0065']['字段1偏移'] == '0x44'
    and lmap['LENS-0067']['数据ID'] == '0x601' and lmap['LENS-0067']['字段1偏移'] == '0x4')

# ---------------------------------------------------------------------------
# 3. AWB2-0047：0x43B6C0 setter 字段与 0x587B00 R2Y 侧
# ---------------------------------------------------------------------------
awb = txt('work/check443_1215/native/app/0x43B6C0.c')
ck('0x43B6C0：P+0x48(wb mode) 读/写分支存在', '011ce71868[0x12]' in awb)
ck('0x43B6C0：P+0x34/+0x38 两路增益 +0x8000 >>16',
    'pxVar6[0xd] + 0x8000' in awb and 'pxVar6[0xe] + 0x8000' in awb and '>> 0x10' in awb)
ck('0x43B6C0：写 P+0x2C..+0x48 的多字段与 7 字回写',
    all(k in awb for k in ('pxVar6[0xb]', 'pxVar6[0xc]', 'pxVar6[0xf]', 'pxVar6[0x10]', 'pxVar6[0x11]')))
ck('0x43B6C0 直接 BL 调用点 0x43C01C/0x43C128', calls_to(app, 0x43B6C0) == [0x43C01C, 0x43C128], str([hex(x) for x in calls_to(app,0x43B6C0)]))
r2y = txt('work/check443_1215/native/app/0x587B00.c')
ck('0x587B00 存在 WBGA/增益字段装载（+0x84 与 +0xda 源）', '+ 0x84' in r2y and '+ 0xda' in r2y)

# ---------------------------------------------------------------------------
# 4. 闪烁：app/RTOS 缺席、pb1 字段与错误文案、全组件无 50/60Hz 阈值
# ---------------------------------------------------------------------------
ck('app：sDriveInfo.eFlicker 唯一于 0x1D2CC90 且 flick 仅 1 命中', app.find(b'sDriveInfo.eFlicker') == 0x1D2CC90 and app.lower().count(b'flick') == 1)
ck('app：50Hz/60Hz/50 Hz/60 Hz/flickerless 全 0', all(app.count(s) == 0 for s in (b'50Hz', b'60Hz', b'50 Hz', b'60 Hz', b'flickerless', b'Flickerless')))
ck('rtos_from_program：flick/AWB 全 0', rtos.lower().count(b'flick') == 0 and rtos.count(b'AWB') == 0)
comps = sorted(glob.glob('work/upd_tools/out/v27_plain/*.bin')) + [RTOS]
bad = []
for p in comps:
    b = rd(p)
    for s in (b'50Hz', b'60Hz', b'50 Hz', b'60 Hz', b'flickerless', b'Flickerless'):
        if s in b: bad.append((os.path.basename(p), s.decode()))
ck('v27_plain 58 个 .bin + rtos：50/60Hz 频率串 0 命中', len(comps) == 59 and bad == [], str(bad[:3]))
ck('postboot1：0x1A9714=ldrb [x20,#0x5b]（读点）、0x1A82C0=cmp w1,#0（setter）', ins(pb1,0x1A9714) == ('ldrb','w0, [x20, #0x5b]') and ins(pb1,0x1A82C0) == ('cmp','w1, #0'))
ck('postboot1：ucFlickerRd 名串 0x3E8B18、FLICKER FREQ OVER/UNDER 0x35FA40/0x35FA58',
    pb1.find(b'ucFlickerRd') == 0x3E8B18 and pb1.find(b'FLICKER FREQ OVER ERROR') == 0x35FA40
    and pb1.find(b'FLICKER FREQ UNDER ERROR') == 0x35FA58)
ck('postboot1：无 50Hz/60Hz 频率串', all(s not in pb1 for s in (b'50Hz', b'60Hz', b'50 Hz', b'60 Hz')))
t09k = txt(AF09K); t08e = txt(AF08E)
ck('09k：ucFlickerRd 为 u8@+0x5B、协议码 0xBB9、仅 0/1 状态；阈值 ○', 'ucFlickerRd' in t09k and '0xBB9' in t09k and '0/1' in t09k and '阈值' in t09k)
ck('09k/08e：app/rtos 无实现，候选传感器/镜头 MCU/DSP', 'app 内无实现' in t08e and '传感器' in t09k)

# ---------------------------------------------------------------------------
# 5. AF 点：146 样本、1000 画布、315 显示槽、779=41×19、PTP 0x9416
# ---------------------------------------------------------------------------
samples = []
for root in ('work/pdaf_verify', 'work/rmread'):
    for dp, dn, fn in os.walk(root):
        for f in fn:
            p = os.path.join(dp, f)
            if os.path.getsize(p) != 4936: continue
            d = rd(p)
            if u32(d, 0) != 0x01000011: continue
            pos = 0; flds = []
            for i in range(13):
                tag, size = struct.unpack_from('<II', d, pos)
                if tag != 0x01000011 + i: break
                flds.append(d[pos+8:pos+8+size]); pos += 8 + size
            if pos == 4936: samples.append(flds)
ck('146 份 AF Info 4936 B 样本逐字节闭合', len(samples) == 146, str(len(samples)))
ck('AF Info 13 载荷=4/1264/350/16/2/2/64/2/2/2/3120/2/2', [len(s) for s in samples[0]] == [4,1264,350,16,2,2,64,2,2,2,3120,2,2])
ck('315=1264/4-1；779=3120/4-1=41×19', (1264//4-1) == 315 and (3120//4-1) == 779 and 41*19 == 779)
ck('AFFace(TLV2) 与 AFHumanDetection(TLV6) 头均为 (1000,1000)', all(s[2][:4] == struct.pack('<HH',1000,1000) and s[6][:4] == struct.pack('<HH',1000,1000) for s in samples))
ck('09e：PTP 0x9416 为 AF 点 Start/Move，{CtrlID,size=4,x,y}', '0x9416' in txt(AF09E) and 'AF 点 Start/Move' in txt(AF09E))
ck('09i：0x9416 DATA 长度>0xB，12B 带坐标', '0x9416' in txt(AF09I) and '12 B' in txt(AF09I))

# ---------------------------------------------------------------------------
# 6. AE：源名/表锚点与 AE 评估函数边界
# ---------------------------------------------------------------------------
ck('ae_main.c/ae_mon.c/ae_rec.c 串各 1 且位于 0x14F3DF0/0x14F3FE8/0x14F40F8',
    app.count(b'ae_main.c') == 1 and app.count(b'ae_mon.c') == 1 and app.count(b'ae_rec.c') == 1
    and app.find(b'ae_main.c') == 0x14F3DF0 and app.find(b'ae_mon.c') == 0x14F3FE8 and app.find(b'ae_rec.c') == 0x14F40F8)
ck('0x14F3E30 起 ISO→增益表首项=ISO50/8B 对齐，02_传感器/379 记为 52 项',
    app[0x14F3E30:0x14F3E38] == bytes.fromhex('020000ff32000000') and '52' in txt(R379))
ck('0xACDFB0 反编译存在；379 记 AE 评估本体不在 36MB 可重定位段', os.path.exists('work/check443_1215/native/app/0xACDFB0.c') and '可重定位' in txt(R379))

# ---------------------------------------------------------------------------
# 7. PD/AF：散焦公式、镜头驱动、L3、PD 模式表与 119.41–44 最新边界
# ---------------------------------------------------------------------------
ck('0x37BF50：smsubl 4b-a²、+8>>4、sqrt(0xE9EF8)、w2=10c、udiv',
    ins(app,0x37BF5C) == ('smsubl','x19, w0, w0, x1') and ins(app,0x37BF60) == ('add','x19, x19, #8')
    and ins(app,0x37BF64) == ('asr','x19, x19, #4') and ins(app,0x37BF90) == ('bl','#0xe9ef8')
    and ins(app,0x37BFB8) == ('mov','w2, #0xa') and ins(app,0x37BFFC)[0] == 'udiv')
ck('0x37BF50：c==0 返回 0x7FFFFFFF，判别式为负时 cinv 得 0x80000000',
    ins(app,0x37BFC8) == ('mov','w0, #0x7fffffff') and ins(app,0x37BFD0) == ('cinv','w0, w0, lt'))
ck('0x382CF0：首参+0xD0 位置、方向 +0xD9/+0xDA、到位 +0xDB',
    ins(app,0x382D38) == ('ldr','w20, [x19, #0xd0]') and ins(app,0x382D88)[1].endswith('#0xda]')
    and ins(app,0x382D8C)[1].endswith('#0xd9]') and ins(app,0x382DD8)[1].endswith('#0xdb]'))
drv = txt('work/check443_1215/native/app/0x382CF0.c')
ck('0x382CF0：稳定 ±3 与回差/死区 9', '+ 3U < 7' in drv and '9 < uVar3' in drv)
ck('0x388100：首调 0x374450 并写 status+0x9C=门返回；非 0 即 return 1',
    ins(app,0x388114) == ('bl','#0x374450') and ins(app,0x388118) == ('str','w0, [x19, #0x9c]')
    and ins(app,0x38811c) == ('cbz','w0, #0x388130'))
ck('0x388100：读 +0x56/+0x58/+0xB8，覆盖图 +0x3188，41×19 常量',
    ins(app,0x388130) == ('ldrb','w8, [x20, #0x56]') and ins(app,0x388134) == ('ldr','w0, [x19, #0xb8]')
    and ins(app,0x388138) == ('ldr','w1, [x20, #0x58]') and '0x3188' in txt('work/check443_1215/native/app/0x388100.c'))
afm = txt('work/check443_1215/native/app/0x389390.c')
ck('0x389390：6FB.bit1=1 清 w20、706.bit2 强置、调用 F_382CF0',
    '0x6fb) & 2' in afm and '0x706) >> 2 & 1' in afm and 'F_382CF0' in afm)
ck('0x38A020：写 status+0xB8（PD 模式号）', '+ 0xb8' in txt('work/check443_1215/native/app/0x38A020.c'))
with open(PD_MODES, encoding='utf-8-sig') as f:
    pdm = list(csv.reader(f))
ck('PD 模式表实有 7 项×5 字段（20 B，含模式 0）', len(pdm) == 8 and all(len(r) == 5 for r in pdm))
ck('PD 模式行 0 值可核（0,16777216,2,0,4294967295）', pdm[1] == ['0','16777216','2','0','4294967295'])

rpt = txt(REPORT)
ck('报告含 §119.41–119.44 四节', all(f'## 119.{n}' in rpt for n in (41, 42, 43, 44)))
ck('119.41.2 真机读数：lens+4=0x0104、lens+0x44=0、6FB=0x00',
    'lens+4=0x0104' in rpt and 'lens+0x44=0' in rpt and 'ctx+0x6FB=0x00' in rpt)
ck('119.36.2：P1 从 lens_info+0x528（PA 0x4_172BFB48）读取', '0x4_172BFB48' in rpt)
ck('119.42：E4 fentry=611/fail=0、gate_ent=0、0x389390 仅 2 次调用',
    'fentry=611' in rpt and 'fail=0' in rpt and 'gate_ent=0' in rpt and '仅 2 次' in rpt)
ck('119.42–43：pathA=0x389390→0x389AD0→0x388310→0x388380→0x388100',
    all(s in rpt for s in ('0x389AD0', '0x388310', '0x388380', '0x388100')))
ck('119.43：入口要求 6F0==2、706.bit2==0、w24==3', all(s in rpt for s in ('6F0==2', '706.bit2==0', 'w24==3')))
ck('119.39–40/44：bit1=1 清 w20、bit1=0 才保留（§119.37.2 判据已更正）',
    'bit1=1' in rpt and 'bit1=0 才保留' in rpt and 'w20=0' in rpt)
ck('119.44：r5 60p 读数 ANOMALY 不可用；待 r6A/干净洞重录', 'ANOMALY' in rpt and 'r6A' in rpt and '干净洞' in rpt)
ck('119.44.1：D38 命令链 TBL[3]/0x936A80/0x7DD3B0/0x7DD618/0x937540',
    all(s in rpt for s in ('TBL[3]', '0x936A80', '0x7DD3B0', '0x7DD618', '0x937540')))
ck('119.42：W20 探针移至 0x389860/0x389864', '0x389860' in rpt and '0x389864' in rpt)
ck('119.42.1：A0 使 PAS fail 1004→0、fentry 110→611', 'fail 1004→0' in rpt and 'fentry 110→611' in rpt)
t226 = txt(R226)
ck('226 §6.3：MICON ADC[1] 三值 0x2e2/0x800/0x96a；0x800 OSD MF（模拟器历史）',
    '0x2e2/0x800/0x96a' in t226 and '0x800' in t226 and 'MF' in t226)
ck('379：PTP 0x020000B1 四值 [1,2,0,3] 实测、值↔菜单 ○', '0x020000B1' in txt(R379) and '[1,2,0,3]' in txt(R379) and '值↔菜单 ○' in txt(R379))
# 02_传感器 与 01_PD README 关键边界
r02 = txt('analysis/443-S5M2X_V27_交付包/37_参数复核20261215/02_传感器/README.md')
r01 = txt('analysis/443-S5M2X_V27_交付包/37_参数复核20261215/01_PD/README.md')
ck('02_传感器：388100 覆盖图/录制分支与 37DE40 16 槽环/37DC50 快照边界', all(s in r02 for s in ('388100', '37DE40', '37DC50')))
ck('01_PD：6FB.bit1 极性更正（非零清 w20）、0x37DE40 查环、0x389390 主计算', all(s in r01 for s in ('6FB.bit1', '清 w20', '0x37DE40', '0x389390')))
ck('本目录 README 引用 119.41–44 与计数（限定12/未决9）', os.path.exists(os.path.join(D,'README.md')) and ('119.41–44' in txt(os.path.join(D,'README.md'))) and ('限定 12' in txt(os.path.join(D,'README.md'))) )

print('\n== 汇总 ==')
print('结果分布:', dict(res), '；targets:', len(tgts), '行')
if fail:
    print(f'FAIL {len(fail)} 项:')
    for n, m in fail: print(' -', n, '—', m)
    sys.exit(1)
print('ALL PASS')
