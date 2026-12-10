#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""x-field finalize: conflicts.csv + seed_adjudication.csv + section.md + stats.json.
Reads canonical_fields.csv produced by build.py; writes only under x-field/.
"""
import csv, json, re, sys, io, os
from collections import Counter, defaultdict

sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')
ROOT = r'<workdir>'
OUT = ROOT + r'\analysis\443-data\90-audit\x-field'
rows = list(csv.DictReader(open(OUT + r'\canonical_fields.csv', encoding='utf-8-sig')))
scan = json.load(open(ROOT + r'\work\audit\scan.json', encoding='utf-8'))
dup = list(csv.DictReader(open(ROOT + r'\work\audit\dup_reg.csv', encoding='utf-8-sig')))
byid = {r['field_id']: r for r in rows}

# reconstruct the missing work/audit/same_addr.csv from scan.json (read-only source of the 106 groups)
with open(OUT + r'\same_addr_from_scan.csv', 'w', encoding='utf-8-sig', newline='') as f:
    w = csv.writer(f)
    w.writerow(['group', 'component', 'file_offset', 'registers', 'count', 'rids'])
    for i, x in enumerate(scan['same_addr'], 1):
        w.writerow(['S%03d' % i, x['component'], x['file_offset'],
                    ' | '.join(x['registers']), x['count'], ';'.join(x['rids'])])

# ------------------------------------------------------------------ conflicts
COLS = ['conflict_id', 'kind', 'severity', 'scope', 'identity', 'claimants',
        'verdict', 'canonical', 'evidence', 'source_rids', 'fix_action', 'status', 'notes']
C = []
def add(kind, sev, scope, ident, claimants, verdict, canonical, evidence, rids, fix, status, notes=''):
    C.append(dict(conflict_id='CF-%03d' % (len(C) + 1), kind=kind, severity=sev, scope=scope,
                  identity=ident, claimants=claimants, verdict=verdict, canonical=canonical,
                  evidence=evidence, source_rids=rids, fix_action=fix, status=status, notes=notes))

add('same_addr_diff_name', 'P1', 'DISP +0x1470',
    'DISP ch0/ch1 输出块 +0x1470（0x16481470/0x16485470）',
    'HW-0082/HW-0162: "OVSIZE / OHSIZE（输出时序块第12字）" ◆ ; FMT-0011: "CLBDT[12]" ◆',
    '同一地址两名互斥；writer 是 IM_DISP_Set_Color_Bar，写的是 Color Bar 表',
    'CLBDT[12]（16×u32 色条数据，+0x1440..+0x147C）',
    '0x105ECA0=IM_DISP_Set_Color_Bar，16 字写 +0x1440..+0x147C（445 §2.2；446 E1；字符串 0x22503D0）；真正 OVSIZE/OHSIZE 在 +0x1328/+0x132C',
    'HW-0082;HW-0162;FMT-0011;FMT-0010', '把 HW-0082/HW-0162 的 register 语义改为 CLBDT[12]，删去 OVSIZE/OHSIZE 字样', 'resolved')
add('same_addr_diff_name', 'P1', 'DISP +0x1474',
    'DISP ch0/ch1 输出块 +0x1474（0x16481474/0x16485474）',
    'HW-0083/HW-0163: "输出时序块第13字" ○ ; FMT-0012: "CLBDT[13]" ◆',
    '旧名 OHSIZE 高半已被 445 否定；该字是 Color Bar 数据',
    'CLBDT[13]', '445 §2.2；FMT-0012 证据 work/format_disp/dis_1060C20.txt',
    'FMT-0012;HW-0083;HW-0163', '改 CLBDT[13]；旧报告"OHSIZE 高半"整段删除', 'resolved')
add('semantic_conflict', 'P1', 'DISP +0x1440..+0x147C',
    'DISP 输出块 16 字（+0x1440..+0x147C）',
    'HW-0070..HW-0085/HW-0150..HW-0165: "输出时序块第 N 字，字段未解" ○ ; 445/446: "CLBDT[0..15] Color Bar"',
    '整块身份已定：Color Bar 数据表，不是输出 timing；逐字字段仍未解',
    'CLBDT[0..15]（u32×16）',
    '0x105ECA0 = IM_DISP_Set_Color_Bar（445 §2.2/446 E1）；HW-0070 等行自身写"字段未解"，不构成反证',
    'FMT-0010;FMT-0011;HW-0070;HW-0150', '把 32 行的"输出时序块"改为"CLBDT[n]（Color Bar）"；字段值仍标 ○', 'resolved')
add('address_discrepancy', 'P1', 'PMU PD 顺序表',
    'PD 扫描/排序表（8×u32=0x00..0x1F 恒等序列）',
    'BOOT-2005/PMU2-0094: register=0x0DFF0800 ; PMU2-0026/PMU2-0090: 0x0DFFF080',
    '地址写法冲突（0x0DFF0800 少一位 F）。loader1 代码构址 0x0DFFF080',
    'PMU_PD_ORDER @ 0x0DFFF080',
    'loader1 dis 08201F8C: mov x1,#0xF080; movk x1,#0xDFF,lsl#16 ⇒ 0x0DFFF080；文件 work/loader1_a64_full.dis',
    'BOOT-2005;PMU2-0094;PMU2-0026;PMU2-0090', '把 BOOT-2005/PMU2-0094 的 register 改为 0x0DFFF080（或 PMU_PD_ORDER）', 'resolved')
add('address_discrepancy', 'P1', 'USIO 控制台',
    'ttyUSI0 控制台 UART 基址',
    '旧记录: 0xE700070 ; SW-0374/SW3-0007/LIN-0263: 0xE700010',
    '旧地址错；0xE700070 只是 USIO 8 通道表(0xE700000+7*0x10)中的第 7 项，不是 ttyUSI0',
    'ttyUSI0 @ 0xE700010',
    'R185/R177；PMU2-0126 USIO_BASE_TABLE 8×u64 stride 0x10（0xE700000..0xE700070）',
    'SW-0374;SW3-0007;LIN-0263;PMU2-0126', '旧记录 0xE700070 全部标注已更正；不要把 USIO 第 7 通道当控制台', 'resolved')
add('synonym_diff_name', 'P2', 'LVDS+CE 输入面积 +0x54',
    'LVDS 通道 +0x54（0x16000C54 + ch*0x200）',
    'LVDS[0..3].LVDSDATS（名表） ; SEN4-0242: CE_AREA_CH0.pos',
    '同一寄存器两个域内合法名：LVDS 名表名 + CE 输入面积语义；并存而非互斥',
    'LVDSDATS（别名 CE_AREA_CH0.pos；14 bit；ch0..3）',
    'HW-0471 名表 file 0xF1A150；SEN4-0242 ◆（writer 0x1087950 bfxil #0,#14）',
    'HW-0471;SEN4-0242', 'canonical 用 LVDSDATS；CE 文档写 "LVDSDATS/CE_AREA_CH0.pos"；不要只写一个名字', 'synonym')
add('synonym_diff_name', 'P2', 'LVDS+CE 输入面积 +0x58',
    'LVDS 通道 +0x58（0x16000C58 + ch*0x200）',
    'LVDS[0..3].LHSADD ; SEN4-0243: CE_AREA_CH0.size',
    '同上：一个寄存器两种域内名',
    'LHSADD（别名 CE_AREA_CH0.size；14 bit）',
    'HW-0472 名表 file 0xF1A160；SEN4-0243 ◆（worker 0x1087964）',
    'HW-0472;SEN4-0243', 'canonical 用 LHSADD；CE 侧写交叉别名', 'synonym')
add('synonym_diff_name', 'P2', 'CCU 寄存器命名',
    'CCU 0xD1520A0 等门控/选择寄存器',
    'CLKSTOP1 (0xD1520A0) / CCU_CLKSTOP1+0xA0 / CCU_CLKSTOP(n) 三种写法',
    '同一寄存器族三种命名（裸名+地址 / 前缀+偏移 / 通配 n）；组级模型行不应成为字段',
    'CCU.CLKSTOP1 @+0xA0（块限定名）',
    'CLK-0013..；HW2-0001..；PMU2 行 CCU_CLKSTOP(n) 为族定义',
    'CLK-0013;HW2-0001', '统一 BLOCK.REG[bit]；通配 (n) 行降级为 DEF，不进字段表', 'naming')
add('homonym_diff_meaning', 'P2', 'CLKSEL1 同名两址',
    'CLKSEL1：CCU 0xD152000 vs MISC_TOP 0xD150000',
    'CCU 行: CLKSEL1 (0x0D152000) 分频器组 ; STOR-0166/0167: misc_top@0xD150000 的 CLKSEL1_SDCLK0/1（低6位选源/bit7 使能）',
    '同名不同块不同义；必须块限定',
    'CCU.CLKSEL1 @0xD152000 / MISC_TOP.CLKSEL1_SDCLK0 @0xD150000 / .SDCLK1 @0xD150008',
    'CLK-0001 区 rows；STOR-0166/0167（sdd.ko）',
    'STOR-0166;STOR-0167;CLKSEL1(CCU)', 'canonical 加块前缀；SD 侧保留 CLKSEL1_SDCLK0/1 全名', 'naming')
add('level_confusion', 'P2', 'SDM 数组/字段/实例',
    'SDM 结构体 24×0xC0（slot 排列，id 置换）',
    'SEN4-0001 SDM_ARRAY / SEN4-0002 SDM_PTR_TABLE / SDM[].H_win 等字段 / SDM23.FULL / SDM[id=23]（slot=4）',
    '容器、条目、字段三层混用；id 与 slot 不是同一索引',
    'SDM[] 数组 + SDM.<field> 字段 + SDM_PTR_TABLE[id→slot]',
    'SEN4-0001..0004（slot≠id，id→ptr 表 0x20C4320）',
    'SEN4-0001;SEN4-0002;SEN4-0003;SEN4-0004', '字段名一律 SDM.<field>；条目写 SDM[id=N]（slot=M）；禁止用 id×0xC0 线性寻址', 'naming')
add('level_confusion', 'P2', 'TG 索引边界伪项',
    '0x20C4D60 = TG_INDEX[79] 还是 TG_VFR[0]',
    'SEN4-0061: TG_VFR 表首项 ; SEN4-0073: 边界伪项（0x20C4870+79×16）',
    '地址重合；按索引格式解会得伪项 {18,3200,VA}，实际是 VFR[0]',
    'TG_VFR[0]；TG_INDEX 有效项 0..78',
    'SEN4-0048/SEN4-0061/SEN4-0073 ◆',
    'SEN4-0048;SEN4-0061;SEN4-0073', 'TG_INDEX 上限 78；0x20C4D60 归 TG_VFR', 'resolved')
add('homonym_diff_meaning', 'P2', 'I2C_BASE 一名多址',
    'I2C_BASE / i2c@… 用于 4 个控制器基址',
    'HW2-0145/0146/0147/0148: 0xE005000/5400/5800/0xE007000 都叫 I2C 基址; HW2-0145 同段称 E007000 为 I3C',
    '标签过载：I2C0/1/2 与 I3C0 不能共用一个 "I2C_BASE"',
    'I2C0_CR@0xE005000 / I2C1_CR@0xE005400 / I2C2_CR@0xE005800 / I3C0_CR@0xE007000',
    'DTB 节点 i2c@e005000/5400/5800、i3c-master@e007000；HW2-0145',
    'HW2-0145;HW2-0146;HW2-0147;HW2-0148', '按通道编号限定；I3C 单独块', 'naming')
add('level_confusion', 'P3', 'DECOMP 子窗口命名',
    '0x16684020/0x16686020/0x16692020/0x16694020',
    'HW-0670/0675/0680/0685: DECOMP-DISPx-INT（表 B 子窗口）; HW-0694/0695/0714/0715: DECOMP-DISPx（表 D 粗粒度）',
    '同一地址两种粒度名；+0x4020 是 INT 偏移，粗名省略了 INT',
    'DECOMP-DISPx-INT（保留子窗口后缀）',
    'vout 表 B/C/D 记录 0x114A3B8 等；两表同址',
    'HW-0670;HW-0694;HW-0675;HW-0695', '表 D 的块名补 -INT，或在 notes 标"块级粗名"', 'naming')
add('semantic_conflict', 'P2', 'MONIBLLMAX 语义',
    'MONI +0x38（4 通道，名表 MONIBLLMAX）',
    'HW-0181/0204/0227/0250: "MONIBLLMAX（名表）" ; 421: 把该组称"几何"（Set_Area）',
    '名表名与 421 的几何解释冲突；Set_Area 只是同一组寄存器的一个 writer',
    'MONIBLLMAX（BLL 上限；exposure 组）',
    '名表 file 0xF29700；HW-0181 自身已标注"421 与名表冲突，见 §3.4"',
    'HW-0181;HW-0204;HW-0227;HW-0250', '保留名表名；421 的"几何"改为 writer 视角注记', 'open')
add('non_field_identity', 'P3', '音频/镜头共享传输函数',
    'compress_pr_app.bin file 0x748540',
    'AUD2-0018/MED-1060: AudioICIf_SendData（Codec 32-bit SPI 帧）; AF4-0276: 镜头写命令 API（6 B 头 + 2/4 B 载荷）',
    '同一函数被音频与镜头两域分别命名/使用；可能是共用 IOS 外设传输封装，需反汇编确认调用者',
    '待定：IOS_peri_transfer 之上的共用封装（0x748540）',
    '两行均给 0x748540 与 6/8 B 帧；AF4-0276 另有多写版 0x748870',
    'AUD2-0018;MED-1060;AF4-0276', '先按 caller 拆名：Codec 路径 vs 镜头路径；确认前不要写"音频专有"', 'open')
add('synonym_diff_name', 'P3', 'IOS_peri_transfer 名字带参',
    '0x7F3D50 = 0x1_1D229D50',
    'AUD2-0021: IOS_peri_transfer(dev=0xC) ; MED-1062: IOS_peri_transfer',
    '同一函数名带/不带参数后缀',
    'IOS_peri_transfer',
    'AUD2-0021/MED-1062 给同一 VA；device=0xC 是调用参数不是函数名',
    'AUD2-0021;MED-1062', '字段/符号名去掉 (dev=0xC)，参数写 notes', 'synonym')
add('synonym_diff_name', 'P3', 'CRUS_WriteReg 名字带参',
    'file 0x3DFE80',
    'AUD2-0027: CRUS_WriteReg ; MED-1057: CRUS_WriteReg(w0=reg,w1=val)',
    '同一 wrapper 两种写法',
    'CRUS_WriteReg',
    '两行同 file/VA；w0/w1 是签名',
    'AUD2-0027;MED-1057', '符号名统一 CRUS_WriteReg，签名进 notes', 'synonym')
add('synonym_diff_name', 'P3', 'AIF_I2S_FORMAT 枚举名',
    'file 0x1530BE0 等 3 个枚举串',
    'MED5-0036: AIF_I2S_FORMAT ; AUD2-0240/MED-1098: AIF_I2S_FORMAT_*',
    '枚举族名与成员名混用（_* 是通配，不是符号）',
    'AIF_I2S_FORMAT_L_JUST / _R_JUST / _I2S',
    '3 个串分别在 file 0x1530BE0/0x1530BF8/0x1530C10',
    'MED5-0036;MED5-0037;MED5-0038;AUD2-0240', '禁用 _*；按成员名分别引用', 'synonym')
add('unit_conflict', 'P2', 'ipcufs_info_table 尺寸',
    'Linux↔RTOS 通用消息体 struct ipcufs_info_table',
    'IO7-0037: 2048 B（+0 action/+4 buffer_num/+8 plane_num/+12..31 reserved/+32 union 2016 B）; STOR-0224: 头 0x20 + 1024×u32 联合体，总 0x800 B',
    '两行组成描述不自洽：0x20+1024×4=0x1020，不是 0x800；2048 B=0x800 与 IO7 的分段自洽',
    '2048 B（0x800）：头 0x20 B + 联合体 2016 B',
    'ipcufs_transfer 固定 0x800；行内字段布局自洽',
    'IO7-0037;STOR-0224', 'STOR-0224 的 "1024×u32" 改为 "504×u32=2016 B"，总量 0x800', 'resolved')
add('non_field_identity', 'P3', 'AUDIO_API 桶名',
    'file 0x152EC18/0x1530DB0/0x1530E80/0x1531220/0x153C740/0x153CD88 等字符串',
    'MED5-0011..0035: register=AUDIO_API ; MED-1112..1124: register=具体 API 名',
    '桶名（AUDIO_API）与具体名混用；同一地址两行各自对',
    '具体 API 名（vAUDIO_init / AUDIO_HeadPhoneChange / AVIO_AUDIO_* 等）',
    '字符串地址与 API 名一一对应；MED5 行缺 xref 地址，MED 行有',
    'MED5-0011;MED-1112;MED5-0012;MED-1121', 'AUDIO_API 只作分组标签，不再作 register 值', 'naming')
add('level_confusion', 'P3', 'PMUCRSC 名字/条目/搜索标签',
    'rtos.bin file 0xA83E8（条目）与 0xA8408（名字）',
    'HW-2001: PMUCRSC=名字串 ; HW-2002: PMUCRSC_ENTRY=40B 条目 ; PMU2-0002: PMUCRSC_NAME ; PMU2-0006: PMUCRSC_XREF_SCAN',
    '名字字段、条目、负结果标签共用 PMUCRSC 前缀',
    'PMUCRSC.entry@0xA83E8（+0x20 名字字段）/ PMUCRSC.name@0xA8408',
    'RTOS_RES_TABLE 40 B 项布局：+0x20 name；HW-2002/HW2-0169',
    'HW-2001;HW-2002;PMU2-0002;PMU2-0006', '条目用 PMUCRSC.entry；名字字段用 .name；扫描标签不进字段表', 'naming')
add('level_confusion', 'P3', 'CNR 窗口/主记录',
    'eep_fix 0xD800',
    'SEN4-0265: CNR_WINDOW（4 KB 窗口）; SEN4-0267: CNR main record（窗口内首记录）',
    '窗口与记录两个层级共用 0xD800',
    'CNR_WINDOW@eep+0xD800；CNR.main_record@eep+0xD800',
    'SEN4-0265/SEN4-0267；主表 7×0x8E',
    'SEN4-0265;SEN4-0267', '引用记录时写 CNR.main_record，引用窗口时写 CNR_WINDOW', 'naming')
add('semantic_conflict', 'P1', 'OVSIZE/OHSIZE 真址',
    'DISP +0x1328/+0x132C',
    '旧: +0x1470 打包 OVSIZE/OHSIZE ; FMT-0013/0014/0026: +0x1328=OVSIZE, +0x132C=OHSIZE（独立 u16）',
    '旧地址错位；真值在 +0x1328/+0x132C，live 640/960',
    'OVSIZE@+0x1328（u16）/ OHSIZE@+0x132C（u16）',
    '0x1060BA0/BA8 ldrh out+0x30/0x32 → +0x1328/+0x132C；模拟器 live 0x280/0x3C0（445 §2.3/§5）',
    'FMT-0013;FMT-0014;FMT-0026;FMT-0011', '旧 +0x1470=OVSIZE 说法全部改到 +0x1328/+0x132C', 'resolved')
add('level_confusion', 'P3', 'MONI +0x04 无名字段',
    'MONI 通道 +0x04（0x16002C04 + ch*0x100）',
    'HW-0168: meaning "MONI 模式/类型常量 ... HAL +0x04" ; 另一行 register="MONI HAL Set_Area"',
    'HAL 函数名被当成字段名；该偏移名表无名',
    'MONI+0x04（未命名；模式/类型常量，bit0/bit4）',
    'HW-0168；名表无 +0x04 项；HW-0729 MONI HAL Set_Area 是函数',
    'HW-0168;HW-0729', '字段名用 MONI+0x04（未命名），函数名只作 writer 证据', 'naming')
add('non_field_identity', 'P3', 'x16 与服务码切片',
    'rtos.bin SVC 桩的 x16 寄存器（90 行）',
    'SW4 系列按不同位段解释 x16：[23:16] 功能号 / [31:0] 服务码 / 0x80 命名空间',
    'x16 是 ABI 寄存器不是字段；多行是同一寄存器的不同切片/视角',
    '排除出字段表；作为 SVC 协议字段见 notes',
    'SW4-0009/SW4-0012/SW4-0013 等同一寄存器多视角',
    'SW4-0009;SW4-0012;SW4-0013', '不要把 x16 当寄存器字段；SVC 协议单列', 'non-field')
add('non_field_identity', 'P3', 'ESR_EL1 多切片',
    'ARM 系统寄存器 ESR_EL1（61 行）',
    'SW4-0002: [31:26] EC ; SW4-0003: [20:5] SVC 立即数 ; 各站行给不同 EC 值',
    '同一 sysreg 的多个位段被拆成 61 行；不是 61 个字段名',
    'ESR_EL1（EC[31:26]/IL[25]/ISS[24:0]）',
    '61 行均为同一寄存器切片；字典只保留 1 条寄存器级',
    'SW4-0002;SW4-0003', '按位段合并；字典保留 ESR_EL1 一条，位段进 notes', 'non-field')
add('non_field_identity', 'P3', 'DTB reg 单元被当地址',
    'devicetree 节点 reg=<0x1>/<0x2>/<0x3>/<0x4>',
    'dup_reg 把 0x1..0x4 当同名寄存器（5/4/4/2 行）',
    'DTB 单元值不是 MMIO 地址，不能进寄存器字典',
    '排除',
    'DTB 行含 /cpu@N、spiN@N、memory@4,03700000',
    'HW-0932;HW-0952;HW-1030', '地址解析只接受 0x08000000..0x1_00000000 且落入已知窗口', 'non-field')
add('duplicate_write', 'P3', 'CRUS 重复写',
    'CRUS 0x880/0x882/0x884/0x888/0x400 等',
    '同一寄存器在 ANALOG_VOL/ROUTE1/DRC1_EQ3 序列中被多次写不同值',
    '重复写不是同名不同义；每次写对应不同初始化阶段',
    '按 (reg) 保留一条，各次写值进 notes',
    'AUD2 系列写序列第 N 条；写者 file 0x3E0170/0x3E1120 等',
    'AUD2-0079;AUD2-0091;AUD2-0112;AUD2-0142', '同名多值不算冲突；如需阶段语义应新增"序列步"列', 'non-field')
add('synonym_diff_name', 'P3', 'DECOMP/CCU 实例名',
    '多个通道/实例寄存器',
    '同名字带通道号（LVDS[0..3].X / MONI[0..3]）被写成不同 register 串',
    '同一字段的实例后缀，不应成为不同字段',
    '字段名去掉通道实例；实例地址进 address_instances',
    'LVDS/MONI/DISP 4/4/2 实例，同名同偏移',
    'HW-0471;HW-0258', '命名规范：字段名不含实例号；实例在地址列', 'naming')
add('unit_conflict', 'P3', 'L0YHGA / 0x600 单位',
    'DISP +0x250 与 0x600',
    '386/旧: "960×2 的 16-bit 行" ; 445 §3: "1024×12-bit packed = 1536 B/行"',
    '单位/布局二义已被 445 排除：1024×12/8=1536，FHSIZE0=1024',
    'L0YHGA=1536 B/行（1024 px×12 bit，960 有效+64 pad）',
    '445 §3 表；FHSIZE0 live 1024；真机 VIF stride=0x600',
    'FMT-0017;FMT-0004;FMT-0001', '旧 960×2 解释删除；保留 1024×12-bit packed', 'resolved')

# auto synonyms from aliases (cap)
AUTO = []
for r in rows:
    if len(AUTO) >= 18:
        break
    al = [x.strip() for x in r['aliases'].split('|') if x.strip()]
    if len(al) < 1 or int(r['n_rows']) < 2:
        continue
    def norm(x):
        return re.sub(r'[^A-Za-z0-9]', '', x).lower()
    diff = [x for x in al if norm(x) != norm(r['canonical_name']) and not x.startswith('0x')]
    if not diff:
        continue
    AUTO.append(dict(conflict_id='CF-%03d' % (len(C) + len(AUTO) + 1), kind='synonym_diff_name', severity='P3',
                     scope='%s %s' % (r['block'], r['offset']),
                     identity='%s（%s）' % (r['canonical_name'], r['field_id']),
                     claimants='%s ; %s' % (r['canonical_name'], ' | '.join(diff[:4])),
                     verdict='同址同义，仅命名不统一', canonical=r['canonical_name'],
                     evidence='canonical_fields.csv 同址别名聚合（%d 行）' % int(r['n_rows']),
                     source_rids=r['evidence_rids'][:90], fix_action='统一用 canonical_name，别名仅作检索',
                     status='synonym', notes='自动聚合'))
C.extend(AUTO)

with open(OUT + r'\conflicts.csv', 'w', encoding='utf-8-sig', newline='') as f:
    w = csv.DictWriter(f, fieldnames=COLS)
    w.writeheader()
    w.writerows(C)
print('conflicts', len(C), Counter((c['kind'], c['severity']) for c in C).most_common())

# ------------------------------------------------------------------ seed adjudication
def addr_of_reg(reg):
    m = re.fullmatch(r'0x([0-9A-Fa-f]+)', reg.strip())
    if m: return int(m.group(1), 16)
    m = re.search(r'\(0x([0-9A-Fa-f_]+)\)', reg)
    if m: return int(m.group(1).replace('_', ''), 16)
    return None
def jac(a, b):
    ta = set(re.findall(r'[A-Za-z0-9_]{2,}', a)); tb = set(re.findall(r'[A-Za-z0-9_]{2,}', b))
    if not ta or not tb: return 0.0
    return len(ta & tb) / len(ta | tb)

SEED = []
# dup_reg
for gi, d in enumerate(dup, 1):
    reg = d['register']; rids = d['rids'].split(';'); meanings = d['meanings'].split(' | ')
    verdict, cat, cid, reason = '伪冲突-同义复述', 'not-a-conflict', '', '同名 register 的多行只是描述粒度/数值不同'
    if re.search(r'函数|API|字符串|日志|xref|代码块|routine|_Init|_Read|_Write|WriteReg|SendData|Initialize|handler', reg, re.I) or reg in ('AUDIO_API', 'char* slot', 'x16'):
        verdict, cat, reason = '伪冲突-非字段标签', 'non-field', 'register 值是函数/API/字符串/ABI 寄存器，不是硬件字段'
    elif re.search(r'\[|\]|\(\d+\)|\(n\)|NAME_TABLE|RES_TABLE|LIST|ARRAY|ESR_EL|REPLY|PD_NAME', reg):
        verdict, cat, reason = '伪冲突-同寄存器多字段/多实例', 'multi-field', '同寄存器多位段或同表多实例'
    elif reg in ('0x1', '0x2', '0x3', '0x4', '0x1d000000'):
        verdict, cat, reason = '伪冲突-DTB reg 单元', 'non-field', 'DTB reg 单元被当地址'
    elif any(a and a > 0x0D000000 for a in [addr_of_reg(reg)]) and addr_of_reg(reg) < 0x08000000:
        verdict, cat, reason = '伪冲突-DTB reg 单元', 'non-field', '低值地址来自 DTB reg 单元'
    elif len(meanings) >= 2 and max(jac(meanings[0], m) for m in meanings[1:]) < 0.08:
        verdict, cat, reason, cid = '候选-同名不同义（待人工）', 'candidate', '同名多行语义差异大，需逐个地址核对', ''
        if reg == '0x16480000':
            verdict, cat = '伪冲突-同名多表实例', 'multi-instance'
    SEED.append(dict(seed_type='dup_reg', seed_id='G%03d' % gi, subject=reg, member_rids=';'.join(rids),
                     verdict=verdict, category=cat, conflict_id=cid, reason=reason))
# same_addr
for si, x in enumerate(scan['same_addr'], 1):
    comp = x['component']; fo = x['file_offset']; regs = [r for r in x['registers'] if r]
    rids = x['rids']
    verdict, cat, reason = '伪冲突-同址多结构/多点写', 'multi-instance', '同 component+file_offset 汇聚了多条指令/多个结构字段'
    if not regs:
        verdict, cat, reason = '伪冲突-缺名行', 'unnamed', '同址行中有一侧 register 为空，属缺名不是冲突'
    elif comp.startswith('compress_pr_app.bin') and any(r.startswith(('SDM', 'VdOut', 'TG_', 'MQ_')) for r in regs):
        verdict, cat, reason = '伪冲突-结构体多字段', 'struct', '结构体内不同字段共用 base file_offset'
    elif any(re.match(r'^SDM\[', r) for r in regs):
        verdict, cat, reason = '伪冲突-结构体多字段', 'struct', 'SDM 结构体字段共用 base file_offset'
    elif len({addr_of_reg(r) for r in regs if addr_of_reg(r)}) >= 2:
        verdict, cat, reason = '伪冲突-一指令写多址', 'multi-instance', '同名指令对 ch0/ch1 或多寄存器通用'
    elif len(regs) >= 2 and len({re.sub(r'[^A-Za-z0-9]', '', r).lower() for r in regs}) == 1:
        verdict, cat, reason = '伪冲突-同义名写法', 'synonym', '仅大小写/地址写法不同'
    SEED.append(dict(seed_type='same_addr', seed_id='S%03d' % si, subject='%s %s' % (comp, fo),
                     member_rids=';'.join(rids), verdict=verdict, category=cat,
                     conflict_id='', reason=reason))

with open(OUT + r'\seed_adjudication.csv', 'w', encoding='utf-8-sig', newline='') as f:
    w = csv.DictWriter(f, fieldnames=['seed_type', 'seed_id', 'subject', 'member_rids', 'verdict', 'category', 'conflict_id', 'reason'])
    w.writeheader(); w.writerows(SEED)
print('seed rows', len(SEED), Counter(s['verdict'] for s in SEED).most_common())

# ------------------------------------------------------------------ stats + section
stats = {
    'master_rows': 7860,
    'canonical_fields': len(rows),
    'blocks': dict(Counter(r['block'] for r in rows)),
    'spaces': dict(Counter(r['space'] for r in rows)),
    'directions': dict(Counter(r['direction'] for r in rows)),
    'status': dict(Counter(r['status'] for r in rows)),
    'with_writers': sum(1 for r in rows if r['writers']),
    'with_readers': sum(1 for r in rows if r['readers']),
    'unnamed': sum(1 for r in rows if r['status'] == 'unnamed'),
    'conflicts': len(C),
    'conflicts_p1': sum(1 for c in C if c['severity'] == 'P1'),
    'conflicts_p2': sum(1 for c in C if c['severity'] == 'P2'),
    'conflicts_p3': sum(1 for c in C if c['severity'] == 'P3'),
    'seed_dup': len(dup), 'seed_same_addr': len(scan['same_addr']),
    'seed_verdicts': dict(Counter(s['verdict'] for s in SEED)),
}
json.dump(stats, open(OUT + r'\stats.json', 'w', encoding='utf-8'), ensure_ascii=False, indent=1)

def rowset(sev):
    out = []
    for c in C:
        if c['severity'] == sev:
            out.append('| %s | %s | %s | %s | %s |' % (c['conflict_id'], c['kind'], c['identity'],
                                                       c['claimants'].replace('|', '/')[:120], c['verdict'][:120]))
    return '\n'.join(out)

sec = []
sec.append('# 90-audit / x-field · 跨域字段字典（canonical_fields + conflicts）\n')
sec.append('> 生成时间 2026-12-07；输入 `analysis/443-data/00-base/master_rows.csv`（7860 行）、'
           '`work/audit/dup_reg.csv`（155 组同名多义）、`work/audit/scan.json` 的 `same_addr`（106 组同址多寄存器）；'
           '判据参考 `analysis/446-全库一致性审计.md`（E1–E10）与 `445-格式与DISP深挖.md`。\n')
sec.append('## 1. 方法\n')
sec.append('1. **实体化**：把 7860 行按"块 + 绝对地址/块内偏移"或"结构体字段名"归并为 609 个实体，再筛掉 46 个非字段/非窗口实体，得 **%d 个 canonical 字段**（`canonical_fields.csv`）。' % len(rows))
sec.append('2. **地址归一**：MMIO 窗口按块基址+通道步长归一（LVDS 4×0x200、MONI 4×0x100、DISP 2×0x4000、I2C 3×0x400）；'
           '字段名去通道实例、`.word`、尾随 `[hi:lo]`/地址；CCU 门控/分频/选择器拆成 125 条 1-bit/多-bit 子字段。')
sec.append('3. **方向/写者/读者**：从 meaning/evidence 的"写者/写入器/读者/消费者/worker"标签与写/读动词窗口提取；'
           '行内 `va` 为代码地址时按行语义归入 writer/reader/code_ref；无法判定的保留"未定"，不臆造。')
sec.append('4. **冲突判定**：同址两名互斥 = 真冲突；同址多名可并存 = 同义/双域名；一名多址 = 同名不同义/重载；'
           '容器/条目/字段混用 = 层级混淆；函数/字符串/ABI 寄存器被当字段 = 非字段（伪冲突）。\n')
sec.append('## 2. 统计\n')
sec.append('| 项 | 数值 |\n|---|---:|\n| master 行 | 7,860 |\n| canonical 字段 | %d |\n| 有 writer | %d |\n| 有 reader | %d |\n'
           '| direction 未定 | %d |\n| 未命名（仅地址/偏移） | %d |\n| 冲突/命名问题记录 | %d（P1 %d / P2 %d / P3 %d） |\n'
           % (len(rows), stats['with_writers'], stats['with_readers'], stats['directions'].get('未定', 0),
              stats['unnamed'], len(C), stats['conflicts_p1'], stats['conflicts_p2'], stats['conflicts_p3']))
sec.append('\n按块（前 12）：\n\n| block | 字段数 |\n|---|---:|\n')
for b, n in Counter(r['block'] for r in rows).most_common(12):
    sec.append('| %s | %d |\n' % (b, n))
sec.append('\n按空间：`%s`\n' % '`, `'.join('%s=%d' % (k, v) for k, v in Counter(r['space'] for r in rows).most_common()))
sec.append('\n按方向：`%s`\n' % '`, `'.join('%s=%d' % (k, v) for k, v in Counter(r['direction'] for r in rows).most_common()))
sec.append('\n## 3. 命名规范（本字典采用的 canonical 规则）\n')
sec.append('1. **块限定**：`BLOCK.NAME`（如 `CCU.CLKSTOP1`、`DISP.L0YHGA`、`MONI.MONICTL`、`SDM.H_win`）；'
           '跨块同名必须带块前缀（`CCU.CLKSEL1` vs `MISC_TOP.CLKSEL1_SDCLK0`）。')
sec.append('2. **偏移/地址**：MMIO 用块内偏移 `+0xNNN`，通道实例地址列在 `address_instances`；绝对地址仅用于无块归属的 SRAM/全局寄存器。')
sec.append('3. **位段**：`REG.field[bit]`（如 `CLKSTOP1.aclk_pcie1[28]`），位宽列给 bit 数。')
sec.append('4. **实例不进名**：`LVDS.LVDSPAEN` 而不是 `LVDS[2].LVDSPAEN`；实例号在地址列。')
sec.append('5. **层级分清**：数组/窗口用 `SDM[]`/`CNR_WINDOW`，条目用 `SDM[id=N]`，字段用 `SDM.H_win`；函数/字符串不作字段名。')
sec.append('6. **别名保留**：同一字段多域名（如 `LVDSDATS` = `CE_AREA_CH0.pos`）在 `aliases` 并列，不强行二选一。\n')
sec.append('## 4. 真正冲突（P1，需回填修正）\n')
sec.append('| id | kind | identity | claimants（节选） | verdict |\n|---|---|---|---|---|\n' + rowset('P1') + '\n')
sec.append('\n**P1 说明**：CF-001/002/003 是同一组 DISP Color Bar 误标（446 E1/E2；445 §2.2）；CF-004 是 PD 顺序表地址笔误（'
           'loader1 dis 08201F8C 实证 0x0DFFF080）；CF-005 是 ttyUSI0 控制台旧址 0xE700070（真址 0xE700010）；'
           'CF-023 是 OVSIZE/OHSIZE 旧址 +0x1470（真址 +0x1328/+0x132C）。\n')
sec.append('## 5. 命名不统一（P2）\n')
sec.append('| id | kind | identity | claimants（节选） | verdict |\n|---|---|---|---|---|\n' + rowset('P2') + '\n')
sec.append('\n## 6. 非字段/伪冲突（P3 与 seed 判读）\n')
sec.append('`seed_adjudication.csv` 对 155 组 dup_reg + 106 组 same_addr 逐组给了判读：%s。\n'
           % '；'.join('%s=%d' % (k, v) for k, v in stats['seed_verdicts'].items()))
sec.append('主要伪冲突类型：\n')
sec.append('- **同寄存器多字段/多实例**：CLKSTOP1 的 13 个 bit 门控、ESR_EL1 的 61 个位段切片、LVDS/MONI/DISP 的 4/4/2 通道同名寄存器；')
sec.append('- **重复写/重复行**：CRUS 0x880 等在同一初始化序列被多次写不同值；')
sec.append('- **非字段标签**：`AUDIO_API`、`char* slot`、`PMU_INIT_ROUTINE`、`x16`、日志字符串、函数名（`AudioICIf_SendData` 等）；')
sec.append('- **DTB reg 单元**：`0x1..0x4` 被扫描器当同名寄存器；')
sec.append('- **结构体 base 撞地址**：compress_pr_app.bin 的 86 组 same_addr 中 48 组是 SDM/描述符表字段共用 base offset。\n')
sec.append('真正的跨域函数身份争议保留在 P3/open：`0x748540` 同时被音频（AudioICIf_SendData）与 AF（镜头写命令）引用，'
           '疑似共用 IOS 外设传输封装，需按 caller 拆分后才能定名。\n')
sec.append('## 7. 未闭环与限制\n')
sec.append('1. **direction 未定 %d 条**：多为"值来自表/由上游初始化"的寄存器（SDM 字段、部分 CCU/I2C、R2Y 组）；缺 writer/reader 观测，按 446 标准只能 ◇。' % stats['directions'].get('未定', 0))
sec.append('2. **writer/reader 覆盖 %d/%d 与 %d/%d**：来自文本标签与代码地址提取；未命中不等于无访问者。' % (stats['with_writers'], len(rows), stats['with_readers'], len(rows)))
sec.append('3. **PMU 寄存器名**（PMU_CMD/PD_ON/PD_OFF/PD_STATUS/PATH_EN/ACK）来自 DD_PMU/loader1 行；0x0DFFC000 基址与 0x0DFFF000 页的关系保留在 notes。')
sec.append('4. **SDM id≠slot**：字段名按 id 归一，实例地址按 slot；见 `SDM[]`/`SDM_PTR_TABLE` notes。')
sec.append('5. **未命名 39 条**为名表无名/未解字段（MONI +0x00/+0x24、DISP 部分 +0x14xx 等），保留地址不臆造名。')
sec.append('6. **输入缺口**：`work/audit/same_addr.csv` 实际不存在；本表由 `work/audit/scan.json` 的 `same_addr` 数组还原（106 组，见 `same_addr_from_scan.csv`）。\n')
sec.append('## 8. 复现\n')
sec.append('```powershell\ncd <workdir>\npython analysis\\443-data\\90-audit\\x-field\\build.py       # canonical_fields.csv（约 5 s）\n'
           'python analysis\\443-data\\90-audit\\x-field\\finalize.py  # conflicts/seed/section（约 2 s）\n```\n')
sec.append('辅助证据：`review_names.txt`（多名字段候选）、`build.out.txt`（构建统计）、`stats.json`。\n')
sec.append('## 9. 合规\n')
sec.append('无密钥/IV/S9/序列号/公网 IP；只读源文件，未改 master/seed；未上传。\n')
open(OUT + r'\section.md', 'w', encoding='utf-8').write('\n\n'.join(sec))
print('wrote section.md', len(sec), 'lines-ish')

