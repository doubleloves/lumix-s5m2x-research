#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""gen_rows.py — 生成 05-media 的 rows.csv(18 列) 与 relations.csv(7 列)。

每行 = 一个可回 file/VA/PA/反汇编/字节的事实；evidence 必填并指向本目录 evidence/*.out.txt
或既有工件。运行后由 QA 复核列数/rid 唯一/◆ 比例/证据存在性。
"""
import csv
import hashlib
from pathlib import Path

OUT = Path(__file__).resolve().parents[1]
EVID = Path(__file__).resolve().parents[0]
E = 'analysis/443-deep-data/05-media/evidence'

COLS = ['rid', 'workflow', 'stage_seq', 'stage', 'lane', 'layer', 'component', 'file_offset',
        'length', 'va', 'pa', 'register', 'bits', 'value', 'meaning', 'evidence', 'confidence', 'tags']
RCOLS = ['rid', 'subject', 'writer', 'reader', 'condition', 'evidence', 'confidence']

rows = []


def R(rid, wf, seq, stage, lane, layer, comp, foff='', ln='', va='', pa='', reg='', bits='', val='',
      mean='', ev='', conf='◆', tags=''):
    rows.append([rid, wf, seq, stage, lane, layer, comp, foff, ln, va, pa, reg, bits, val, mean, ev, conf, tags])


APP = 'work/compress_pr_app.bin'
L1 = 'work/upd_tools/out/v27_plain/01_loader1.bin'
PB3 = 'work/upd_tools/out/v27_plain/09_postboot3_r.bin'
RTOS = 'rtos_x27.bin'
E1 = f'{E}/e1_mode.out.txt'
E2 = f'{E}/e2_mp4.out.txt'
E2J = f'{E}/e2_mp4_files.json'
E3 = f'{E}/e3_disp.out.txt'
E4 = f'{E}/e4_audio.out.txt'
EA = 'analysis/443-data/09h-audio/section_r3.md'
EF = 'analysis/443-data/12-format-disp/section.md'
E120 = 'analysis/443-data/120-disp-slots/section.md'

# ======================= WF09 视频录制 =======================
R('MED-0001', 'WF09', 1, '18 容器头表', 'USER', 'app', APP, '0x209EBB8', '288', '0x1_1EAD4BB8', '0x4_1EAD4BB8',
  'CT[18]', '[31:0]', 'counts=[14,113,70,51,36,36,36,36,22,22,10×8] sum=516',
  '18×16 B 容器头 {u64 arr; u32 count; u32 pad}；18 张行表首尾相接共 516 行', f'{E1} CT[00..17]；file 0x209EBB8', '◆', 'video;mode-table')
R('MED-0002', 'WF09', 1, '容器域划分', 'USER', 'app', APP, '0x209FA70', '2712', '', '', '', '', 'f4={12,13,14,15}',
  'CT1(NTSC,113 行) 是录制主表：f4=12/13/14/15 各 15/28/50/20 行；fps∈{24,30,48,60,120}', f'{E1} CT[01]', '◆', 'video;mode-table;f4')
R('MED-0003', 'WF09', 1, '容器域划分', 'USER', 'app', APP, '0x20A0508', '1680', '', '', '', '', 'f4={12,13,14,15}',
  'CT2(PAL,70 行) 录制表；CT3(51 行) 24/48 表；CT4..CT7(36×4) S&Q/VFR 表', f'{E1} CT[02..07]', '◆', 'video;mode-table')
R('MED-0004', 'WF09', 1, '容器域划分', 'USER', 'app', APP, '0x20A1918', '1056', '', '', '', '', 'f4={13}',
  'CT8/CT9(22 行) 只含 f4=13（慢动作 VFR）；CT0+CT10..17(10 行×9) 为 live/usage 小表 f4∈{0,1,2,4,7,8}', f'{E1} CT[00,08..17]', '◆', 'video;mode-table')
R('MED-0005', 'WF09', 2, '行记录布局', 'USER', 'app', APP, '0x209ECD8', '24', '', '', '', '[31:0]', 'key/f4/eSM/fps/param',
  '516 行记录 = 24 B {u32 key, u32 f4, u32 eSM, u32 fps, u64 param_ptr}；eSM 是 T0..T4 的索引', f'{E1} ROW c1[66] 等；rows_516.csv', '◆', 'video;mode-table')
R('MED-0006', 'WF09', 2, 'row66（MOV 1080p60）', 'USER', 'app', APP, '0x20A00A0', '24', '0x1_1EADA0A0', '',
  'row c1[66]', '[31:0]', 'key=0 f4=13 eSM=42 fps=60',
  'CT1[66]：MOV 族(F4=13) FF1080p59.94 行，eSM42→T0[42]=18→SDM18；param=0x1_1EAD3B78', f'{E1} ROW c1[66]；T0[42]=18', '◆', 'video;row;1080p60')
R('MED-0007', 'WF09', 2, 'row67（MOV 变体 B）', 'USER', 'app', APP, '0x20A00B8', '24', '0x1_1EADA0B8', '',
  'row c1[67]', '[31:0]', 'key=1 f4=13 eSM=42 fps=60',
  'CT1[67]：同 1080p59.94 MOV 的第二质量变体（key 奇偶），param=0x1_1EAD3BA0（与 row66 不同块）', f'{E1} ROW c1[67] param40 对比', '◆', 'video;row;1080p60')
R('MED-0008', 'WF09', 2, 'row109（MP4 1080p60）', 'USER', 'app', APP, '0x20A04A8', '24', '0x1_1EADA4A8', '',
  'row c1[109]', '[31:0]', 'key=0x72 f4=14 eSM=46 fps=60',
  'CT1[109]：MP4 族(f4=14) FF1080p59.94 行，eSM46→T0[46]=7→SDM7；param=0x1_1EAD38F8', f'{E1} ROW c1[109]；T0[46]=7', '◆', 'video;row;1080p60')
R('MED-0009', 'WF09', 2, 'row110', 'USER', 'app', APP, '0x20A04C0', '24', '0x1_1EADA4C0', '',
  'row c1[110]', '[31:0]', 'key=0x73 f4=14 eSM=46 fps=30',
  'CT1[110]：同 eSM46/同一 param 指针 0x1_1EAD38F8，但 fps 字段=30（与 row109 的 60 不同）', f'{E1} ROW c1[110]', '◆', 'video;row')
R('MED-0010', 'WF09', 2, 'row94/95（f4=12）', 'USER', 'app', APP, '0x20A0340', '48', '', '', 'row c1[94/95]',
  '[31:0]', 'key=0x76/0x77 f4=12 eSM=42 fps=60',
  'CT1[94/95]：f4=12（FHD-only 平台族）也复用 eSM42→SDM18；说明 T0 按读出而非格式族分派', f'{E1} ROW c1[94][95]', '◆', 'video;row;f4')
R('MED-0011', 'WF09', 3, 'T0 eSM→SDM', 'USER', 'app', APP, '0x209E810', '384', '0x1_1EAD4810', '0x4_1EAD4810',
  'T0[96]', '[31:0]', 'T0[42..45]=18；T0[46..49]=7',
  'T0 是 u32[96] eSM→SDM：eSM42 家族(60/50/48/48) 全指 SDM18；eSM46 家族全指 SDM7', f'{E1} T0 全表；ESM[42..49]', '◆', 'video;T0;sdm')
R('MED-0012', 'WF09', 3, 'T1 aux', 'USER', 'app', APP, '0x209E990', '384', '0x1_1EAD4990', '0x4_1EAD4990',
  'T1[96]', '[31:0]', 'T1[42..45]=0x40000005/06/08/08；T1[46..49]=0x1000000E/0F/11/10',
  'T1 是 eSM 的辅助字；42 族高位段 0x4、46 族高位段 0x1（像 class/容器族标签，语义未定 ◇）', f'{E1} T1 全表', '◆', 'video;T1')
R('MED-0013', 'WF09', 3, 'T2/T3/T4', 'USER', 'app', APP, '0x20A1DB0', '384', '0x1_1EAD7DB0', '0x4_1EAD7DB0',
  'T2[96]', '[31:0]', '低 eSM=3；42 等=0xFFFF',
  'T2 u32[96]；T3=u16[96] @0x20A2050（42..45=5994/5000/4795/4800）、T4=u16[96] @0x20A2130（60/50/48/48）',
  f'{E1} T2/T3/T4 全表；宽度直证', '◆', 'video;T2;T3;T4')
R('MED-0014', 'WF09', 3, 'T1b/aux 表（新）', 'USER', 'app', APP, '0x209EB10', '168', '0x1_1EAD4B10', '0x4_1EAD4B10',
  'T1b[42]', '[31:0]', '42×u32，值只 ∈{3,9}',
  '新定位：T1 之后 0x209EB10 还有 42×u32 辅助表（值只 3/9）；被 GOT 槽 0x83D358 引用，按“eSM 字段结构”读取',
  f'{E1} T1b/aux 行；GOT 槽 0x83D358', '◆', 'video;aux-table;new')
R('MED-0015', 'WF09', 3, 'aux 表（新）', 'USER', 'app', APP, '0x20A1FA0', '144', '', '', 'aux0xA1FA0',
  '[31:0]', '0x0700050B...；16 B 记录 {ptr,count,flag,pad}',
  '新定位三张辅助表：0x20A1FA0(144 B)、0x20A21F0(u32 序列 1..9,0)、0x20A1FB0(16 B 记录 ptr/count/flag/pad)',
  f'{E1} TABLE aux*；GOT 槽 0x83C5D0/0x83CC10/0x83CC18', '◆', 'video;aux-table;new')
R('MED-0016', 'WF09', 4, 'GOT 指针块', 'USER', 'app', APP, '0x83BD20', '8', '0x1_1D271D20', '',
  'slot container', '[63:0]', '0x1_1EAD4BB8',
  '静态 GOT 块：0x83BD20→容器头表、0x83CD10→T0、0x83CD40→T1、0x83D350→T2、0x83CCE0/0x83CDD0→T3、0x83CC90/0x83CCB8→T4、0x83D358→T1b',
  f'{E1} TABLE/GOT 行', '◆', 'video;xref;new')
R('MED-0017', 'WF09', 4, '行查找函数（新）', 'USER', 'app', APP, '0x83BCC0', '0x58', '0x1_1D271CC0', '',
  'container 查找', '[31:0]', 'stride 0x18；count@+8',
  '函数 0x83BCC0：按 container idx(×0x10) 取 {arr,count}，再按 24 B 行线性搜索 key；命中返回 1', f'{E1} GOT 0x83BD20 readers；e1 disasm', '◆', 'video;accessor;new')
R('MED-0018', 'WF09', 4, 'eSM getter（新）', 'USER', 'app', APP, '0x83CCFC', '0x40', '0x1_1D272CFC', '',
  'T0[eSM]', '[31:0]', 'ldr w1,[x0,#0x1c]; ldr w0,[T0+4*w1]',
  '函数 0x83CCFC：从上下文对象 +0x1C 取出 eSM，再查 T0 得 SDM id（T1/T2/T3/T4 各有同型 getter 0x83CD2C/0x83CF28/0x83CCE0/0x83CC90）',
  f'{E1} GOT readers；e1 输出的 accessor 反汇编', '◆', 'video;accessor;new')
R('MED-0019', 'WF09', 4, '能力 getter 簇（新）', 'USER', 'app', APP, '0x83CE00', '0x400', '0x1_1D272E00', '',
  'T1b 字段', '[31:0]', 'ldr w0,[x0,#0x58/0x64/0x74/0x88/0x98]',
  '0x83CE00 起一簇 getter 从 T1b 结构按 +0x1C..+0x98 字段取 eSM，再索引 T2/T3/T4；字段语义未定 ○',
  f'{E1} GOT 0x83D358 readers=14 处；e1 反汇编', '◆', 'video;accessor;new')
R('MED-0020', 'WF09', 5, 'SDM7/18 结构', 'USER', 'app', APP, '0x20C3A20', '192', '0x1_1EAF9420', '0x4_1EAF9420',
  'SDM[7]', '[15:0]', 'Hwin3042/Hstart10/Vstart26/Vwin2026/h2v2/Hact3032/Vact2012/class12/stride1536',
  'SDM7（row109 目标）：2×2 合并、3032×2012 交付、desc slot12；+0x8A=0 +0x8E=0（PD 双关）',
  f'{E1} SDM[id=7] raw192；desc slot=12', '◆', 'video;sdm;1080p60')
R('MED-0021', 'WF09', 5, 'SDM7/18 结构', 'USER', 'app', APP, '0x20C3960', '192', '0x1_1EAF9360', '0x4_1EAF9360',
  'SDM[18]', '[15:0]', 'Hwin3042/Vwin1718/h2v2/Hact3032/Vact1708/class12/stride1536',
  'SDM18（row66/67 目标）：2×2、3032×1708 交付、desc slot11；+0x8E=0', f'{E1} SDM[id=18] raw192', '◆', 'video;sdm;1080p60')
R('MED-0022', 'WF09', 5, 'VdOut[7]/[18]', 'USER', 'app', APP, '0x20BB280', '1056', '0x1_1EAF1280', '0x4_1EAF1280',
  'VdOut[7/18]', '[15:0]', 'SDM7=3042/8/26/2024/2530/512/26/8；SDM18=3042/8/26/1716/2536/512/26/8',
  '24×44 B VdOut：+0x0C H_win、+0x10 H_start-2、+0x14 V_start、+0x18 V_win-2、+0x1C/?、+0x20=512、+0x24=V_start 副本',
  f'{E1} VdOut raw44；09o/728a 字段口径复算', '◆', 'video;vdout')
R('MED-0023', 'WF09', 5, 'mode→RCP 名表', 'USER', 'app', APP, '0x14DFA0', '10864', '0x1_1CB83FA0', '',
  'RCP 指针数组', '[63:0]', '1358×u64；串池 0x11F7DD8..0x120957A',
  'RCP 名表：1358 项指针数组 + 串池；RCP_MODE_* 共 1358 条（池内其它串不计）；族统计 MP4=190/MOV=147/AVC=23',
  f'{E2} RCP name pool/families', '◆', 'video;rcp')
R('MED-0024', 'WF09', 5, '真实文件↔RCP（MP4）', 'USER', 'app', APP, '0x14EA88', '8', '0x1_1CB83FA8', '',
  'RCP_MODE_MP4_1920x1080_60P_60P_HIGH_IBBP_CABAC_28M', '[63:0]', 'array idx 349',
  'P1074915.MP4（ftyp=mp42、avcC profile=100 High、27.34 Mbps、stss IDR 间隔 30、AAC 128k）与该 RCP 名逐项吻合',
  f'{E2} RCP 名匹配 + real-file P1074915 行', '◆', 'video;rcp;realfile')
R('MED-0025', 'WF09', 5, '真实文件↔RCP（MOV）', 'USER', 'app', APP, '0x14F988', '8', '', '',
  'RCP_MODE_MOV_1920x1080_60P_60P_HIGH_IIII_CAVLC_200M', '[63:0]', 'array idx 829',
  'P1061690.MOV（ftyp=qt、avcC profile=122 High4:2:2、无 stss=全 I、187.55 Mbps）与该 MOV IIII/CAVLC 200M 名吻合',
  f'{E2} RCP 名匹配 + real-file P1061690 行', '◆', 'video;rcp;realfile')
R('MED-0026', 'WF09', 5, '真实文件↔RCP（HEVC）', 'USER', 'app', APP, '0x153FC8', '8', '', '',
  'RCP_MODE_3840x2160_HEVC_420_IPPP_150M_29p_2CORE', '[63:0]', 'array idx 3077',
  'P1061691.MOV（hvc1、3840×2160、29.97、143.44 Mbps、stss IDR 间隔 15）与该 HEVC IPPP 150M 名吻合',
  f'{E2} RCP 名匹配 + real-file P1061691 行', '◆', 'video;rcp;realfile')
R('MED-0027', 'WF09', 6, '封装器（postboot3）', 'USER', 'app', PB3, '0x5D77F8', '4', '0x1_1F9ED7F8', '',
  'ftyp 串', '[31:0]', 'ftyp/moov/mdat/stss/stts/avcC/hvcC/esds/mp42/qt',
  'MP4/MOV 封装器在 postboot3：上述 box 类型串全部命中，且各有 adrp+add 代码引用（如 ftyp 0x3161BC/0x31BBA0、moov 0x31AF58、stss 0x32F88C）',
  f'{E2} PB3 string/xrefs 段', '◆', 'video;muxer;new')
R('MED-0028', 'WF09', 6, '封装器字段', 'USER', 'app', PB3, '0x521040', '4', '0x1_1F595040', '',
  'IDR/GOP/FrameRate', '[31:0]', 'IDR×22、GOP×50、FrameRate×62 串',
  'postboot3 内含 IDR/GOP/FrameRate/I-frame 参数名族（0x52xxxx 段），为码率/GOP/IDR 参数的编码器配置面',
  f'{E2} PB3 string IDR/GOP/FrameRate 行', '◆', 'video;encoder-config;new')
R('MED-0029', 'WF09', 6, '真实文件 GOP/IDR', 'HOST', 'app', 'work/videos/P1074915.MP4', '', '', '', '', 'stss/stts',
  '[31:0]', 'IDR 25 个/间隔 30 帧；stts [750,3003]',
  'MP4：750 帧、每 30 帧一个 IDR（1 s GOP）、timescale 180000⇒59.94fps；与“编码器配置面 IDR 间隔”可对照',
  f'{E2J}；{E2} P1074915 段', '◆', 'video;realfile;idr')
R('MED-0030', 'WF09', 6, '真实文件 GOP/IDR', 'HOST', 'app', 'work/videos/P1061691.MOV', '', '', '', '', 'stss',
  '[31:0]', 'IDR 18 个/间隔 15 帧',
  'HEVC MOV：270 帧、每 15 帧一个 IDR（0.5 s）；与 MP4 的 30 帧间隔不同 ⇒ GOP 由编码档位确定，不是统一值',
  f'{E2J}；{E2} P1061691 段', '◆', 'video;realfile;idr')
R('MED-0031', 'WF09', 6, '真实文件 All-I', 'HOST', 'app', 'work/videos/P1061690.MOV', '', '', '', '', 'stss',
  '[31:0]', '无 stss ⇒ 每帧同步',
  'AVC 4:2:2 All-I MOV 无 stss 表（全部帧为 I 帧），与 RCP_MODE MOV_..._IIII_CAVLC 一致',
  f'{E2J}；{E2} P1061690 段', '◆', 'video;realfile;all-i')
R('MED-0032', 'WF09', 7, '共享区 video 环', 'EL3', 'boot', L1, '0x0CCC', '8', '0x082004CC', '0x4_C27E0000',
  'shared_commem+0x28', '[63:0]', '0x4_C27E0000',
  'loader1 在 PA 0x4_AC000000 描述符 +0x28 写 video 环基址 0x4_C27E0000；+0x30 写 size 0xB400000(180 MiB)',
  f'{E4} loader1 共享区描述符 writer 段', '◆', 'video;ring;el3')
R('MED-0033', 'WF09', 7, '共享区 video 环', 'HW', 'data', 'work/flashpath/linux_v27.dtb', '', '', '', '',
  'shared_commem:video-addr/video-size', '[63:0]', 'ptr→0x4_AC000028 / 0x4_AC000030',
  'DTB shared_commem 的 video-addr/video-size 属性值是指向描述符字段的指针（0x4_AC000028/0x4_AC000030）',
  f'{E4} DTB shared_commem 段', '◆', 'video;ring;dtb')
R('MED-0034', 'WF09', 7, '编码器上下文', 'USER', 'app', APP, '0x151388', '8', '0x1_1DAB7388', '0x4_1DAB7388',
  'ctx base literal', '[63:0]', '0x1_150CE178',
  '编码器上下文表基址 0x1_150CE178 的静态字面量槽：全镜像 20 处（0x150BD0..0x151B18），本处 0x151388',
  f'{E1} 外；本表复核 qword@0x151388；9.4 §④', '◆', 'video;encoder-ctx')
R('MED-0035', 'WF09', 8, 'row109/row66 冲突', 'USER', 'app', APP, '0x20A04A8', '24', '', '', 'row109 vs row66',
  '[31:0]', '未闭环',
  '同一“FF 1080p59.94”在 CT1 有两条容器行：row66/67(f4=13→SDM18) 与 row109/110(f4=14→SDM7)；静态字节两者都成立，'
  '“哪条对应真机哪个文件”在纯离线不可判 ⇒ 未闭环（判据：MP4 文件→1080p59.94 走 row109 的运行时绑定仅见 R321/343/361 转引，本文未能重证）',
  f'{E1} ROW c1[66/67/109/110]；112-mode-f4 §0；R321/R343/R361 转引', '○', 'video;conflict;open')
R('MED-0036', 'WF09', 8, 'f4 语义', 'USER', 'app', APP, '0x209ECD8', '24', '', '', 'f4 字段', '[31:0]',
  '13=MOV/14=MP4（◇15=ProRes◇）', 'f4 是录制格式族：13 唯一含 48p/120p/All-I→MOV；14 有运行时 MP4 绑定→MP4；15 边界似 ProRes；12 为平台保留',
  f'{E1} CT f4 分布；112-mode-f4 §2', '◇', 'video;f4;semantics')

# ======================= WF10 取景/显示 =======================
R('MED-0050', 'WF10', 1, 'DISP1 层寄存器', 'HW', 'chip', 'page_16484000.bin', '0x200', '4', '', '0x16484200',
  '+0x200 LIDT[0]', '[31:0]', '0x00000203',
  '真机 DISP ch1 LIDT[0]=0x203（页面与 disp_layer.txt 两会话一致）⇒ 输入格式描述低字', f'{E3} PAGE/page_16484000 与 disp_layer 段', '◆', 'disp;ch1;live')
R('MED-0051', 'WF10', 1, 'DISP1 层寄存器', 'HW', 'chip', 'page_16484000.bin', '0x204', '4', '', '0x16484204',
  '+0x204 LIDT[1]', '[31:0]', '0x00005220',
  '真机 DISP ch1 LIDT[1]=0x5220（两会话一致）', f'{E3} PAGE 段', '◆', 'disp;ch1;live')
R('MED-0052', 'WF10', 1, 'DISP1 层寄存器', 'HW', 'chip', 'page_16484000.bin', '0x208', '4', '', '0x16484208',
  '+0x208 LISIZE', '[29:0]', '0x028003C0',
  'LISIZE：H=0x3C0=960、V=0x280=640；与 lisize.txt 独立工件一致', f'{E3} PAGE + lisize.txt', '◆', 'disp;ch1;live')
R('MED-0053', 'WF10', 1, 'DISP1 层寄存器', 'HW', 'chip', 'page_16484000.bin', '0x250', '8', '', '0x16484250',
  '+0x250/+0x254 L0YHGA/L0CHGA', '[31:0]', '0x600/0x600',
  'Y/C 行 pitch=0x600=1536 B；FHSIZE0(+0x270)=0x400=1024 ⇒ 1024×12bit packed 行宽假设再获真机直证',
  f'{E3} PAGE 段；{EF}', '◆', 'disp;ch1;stride')
R('MED-0054', 'WF10', 1, 'DISP1 层寄存器', 'HW', 'chip', 'page_16484000.bin', '0x2C0', '4', '', '0x164842C0',
  '+0x2C0 THSIZE|TVSIZE', '[31:0]', '0x028003C0',
  'THSIZE|TVSIZE=960|640<<16，与 LISIZE 同值（层几何一致）', f'{E3} PAGE 段', '◆', 'disp;ch1;live')
R('MED-0055', 'WF10', 1, 'DISP1 层寄存器', 'HW', 'chip', 'page_16484000.bin', '0x20C', '4', '', '0x1648420C',
  '+0x20C ID 常量', '[31:0]', '0x03020100',
  'ch0/ch1/ch2 三通道同值 0x03020100（含未活动 ch0/ch2）⇒ 硬连线 IP 版本/ID 常量', f'{E3} PAGE 三通道段', '◆', 'disp;slot;id')
R('MED-0056', 'WF10', 1, 'DISP1 层寄存器', 'HW', 'chip', 'page_16484000.bin', '0x280', '8', '', '0x16484280',
  '+0x280/+0x284', '[31:0]', '0x103/0x220',
  '+0x280=0x103 是 LIDT_EXT 格式字（不是 640 尺寸）；+0x284=0x220=初值，子格式字段全 0',
  f'{E3} PAGE 段；{E120} §4 注 3', '◆', 'disp;slot;format')
R('MED-0057', 'WF10', 2, 'Y/C 缓冲地址', 'HW', 'chip', 'page_16484000.bin', '0x210', '8', '', '0x16484210',
  '+0x210/+0x214', '[63:0]', '0xC_A0106D00（page）vs 0xC_A1D26D00（txt）',
  'ch1 Y 缓冲=single 64-bit 地址（低 36 位有效），两会话不同但都 …6D00 结尾；C 缓冲 0xD_A5EC6E00/0xD_A42A6E00', f'{E3} PAGE 段', '◆', 'disp;addr;live')
R('MED-0058', 'WF10', 2, '输出窗口', 'HW', 'chip', 'disp_ovsize.txt', '', '', '', '0x16485328/0x1648532C',
  '+0x1328/+0x132C OVSIZE/OHSIZE', '[15:0]', '640/960',
  '真机 OVSIZE=640、OHSIZE=960（disp_ovsize 与 disp_outsize 两工件一致；outsize 4 字 [0,0,640,960] 定位 +0x1320..+0x132C）',
  f'{E3} OVSIZE/outsize 段；{EF} §2.3', '◆', 'disp;ovsize;live')
R('MED-0059', 'WF10', 2, 'CLBDT', 'HW', 'chip', 'disp_clbdt.txt', '', '64', '', '0x16485440',
  'CLBDT[0..15]', '[31:0]', 'CLBDT[0]=0x00808000，其余 0',
  '真机 ch1 CLBDT[0..15]：仅 [0]=0x00808000（Color Bar 首色），其余 0；CLBDT 不是 OVSIZE/OHSIZE/timing',
  f'{E3} CLBDT 段；{EF} §2.2', '◆', 'disp;clbdt;live')
R('MED-0060', 'WF10', 2, 'CLBDT 写者', 'USER', 'app', APP, '0x105ECA0', '0x340', '0x1_1DA94CA0', '',
  'IM_DISP_Set_Color_Bar', '[31:0]', '循环写 +0x1440..+0x147C 16 字',
  'Set_Color_Bar 0x105ECA0 把 16 个 u32 写 CLBDT[0..15]；与真机 [0]=0x00808000 的“只写首色”现象相容',
  f'{E3} 命名槽 writer 段；{EF} §2.2', '◆', 'disp;clbdt;writer')
R('MED-0061', 'WF10', 2, '显示位置写者', 'USER', 'app', APP, '0x105E0B0', '0x100', '0x1_1DA94E0B0', '',
  'IM_DISP_Set_Display_Position', '[31:0]', 'ldr w1,[x19]; str w1,[x20,#0x800]',
  'Set_Display_Position 只写 DISP+0x800（X|Y<<16），不是格式 setter；ch1 目标 0x16484800',
  f'{E3} 命名槽 writer 段；{EF} §2.1', '◆', 'disp;position;writer')
R('MED-0062', 'WF10', 2, '层寄存器写者', 'USER', 'app', APP, '0x105CB30', '0x120', '0x1_1DA94B30', '',
  'LIDT[0]/LIDT[1]', '[31:0]', 'str w1,[x20,#0x200]；str w0,[x20,#0x204]',
  'IM_DISP_Set_Input_Data_Transfer 0x105CB00 写 +0x200/+0x204（LIDT）', f'{E3} 命名槽 writer 段', '◆', 'disp;lid;writer')
R('MED-0063', 'WF10', 2, '层寄存器写者', 'USER', 'app', APP, '0x105D0E0', '0x60', '0x1_1DA950E0', '',
  'LISIZE/pitch/FHSIZE/THSIZE', '[31:0]', 'str w1,[x0,#0x208/0x250/0x254/0x270/0x274/0x2C0/0x2C4]',
  'IM_DISP_Set_Input_Size 0x105CC00 写 +0x208(LISIZE)/+0x250/+0x254(pitch)/+0x270(FHSIZE0)/+0x274(HSP0)/+0x2C0/+0x2C4',
  f'{E3} 命名槽 writer 段', '◆', 'disp;writer;geometry')
R('MED-0064', 'WF10', 2, 'OVSIZE 写者', 'USER', 'app', APP, '0x1060BA0', '0x10', '0x1_1DAC0BA0', '',
  'OVSIZE/OHSIZE writer', '[15:0]', 'ldrh w0,[x20,#0x30]; str w0,[x23,#0x1328]',
  '输出控制 0x1060BA0/BA8 把配置块 +0x30/+0x32 的 u16 写 +0x1328/+0x132C（OVSIZE/OHSIZE）；配置源是 app 外 DRAM 表',
  f'{E3} 命名槽 writer 段；{EF} §2.3', '◆', 'disp;ovsize;writer')
R('MED-0065', 'WF10', 3, '非活动通道', 'HW', 'chip', 'page_16480000.bin', '0', '1024', '', '0x16480000',
  'ch0 全页', '[31:0]', '6 个非零字',
  'ch0/ch2 各仅 6 个非零字（+0x0/+0x100/+0x204/+0x20C/+0x284/+0x2A8），无 LISIZE/pitch/FHSIZE ⇒ ch1 是唯一活动显示通道（LCD）',
  f'{E3} PAGE 三通道段', '◆', 'disp;ch-state;live')
R('MED-0066', 'WF10', 3, 'VIF T 描述符', 'RTOS', 'data', RTOS, '', '', '', '0x4_17CE84B8',
  'VIF T +0x18/+0x1C', '[63:0]', 'Y=0x4_4F273680、C=0x4_52603700',
  '真机 VIF T：Y/C 缓冲地址（+0x18/+0x1C、+0x20/+0x24）；源=服务模式只读快照 vif_t.txt', f'{E3} VIF T 段', '◆', 'vif;descriptor;live')
R('MED-0067', 'WF10', 3, 'VIF T 描述符', 'RTOS', 'data', RTOS, '', '', '', '0x4_17CE84B8',
  'VIF T +0x28/+0x2C', '[31:0]', '0x600/0x600',
  'VIF T 行 stride 0x600（Y、C 各一）=1536 B/行，与 DISP pitch 0x600 一致', f'{E3} VIF T 段', '◆', 'vif;stride;live')
R('MED-0068', 'WF10', 3, 'VIF T 描述符', 'RTOS', 'data', RTOS, '', '', '', '0x4_17CE84B8',
  'VIF T +0x48..+0x5C', '[15:0]', 'W/H=960/640 @+0x48/+0x4C；crop W/H=960/640 @+0x58/+0x5C',
  '真机 VIF T 两处宽高字段都是 960×640 满宽 ⇒ H3′（480/3042 半宽）被字节级排除；crop 矩形 = 960×640',
  f'{E3} VIF T 段；{EF} §4.2', '◆', 'vif;crop;h3p')
R('MED-0069', 'WF10', 3, 'VIF D 描述符', 'RTOS', 'data', RTOS, '', '152', '', '0x4_17CE8688',
  'VIF D +0x00..+0x90', '[31:0]', '仅 +0x04=1，其余 0',
  '真机 VIF D 描述符 38 字中只 1 个非零（+0x04=1）⇒ 服务模式菜单态没有 live 预览描述符；crop 字段(0x58)仍=0',
  f'{E3} VIF D 段；14-realread §4', '◆', 'vif;d;live')
R('MED-0070', 'WF10', 4, 'HDMI-TX1', 'HW', 'chip', 'page_16496000.bin', '0', '1024', '', '0x16496000',
  'HDMI-TX1 全页', '[31:0]', '74 个非零字；+0x90=0xE400',
  'HDMI-TX1 0x16496000 页：74 个非零寄存器（+0x90=0xE400、+0x94=0x3FF0000…），是 HDMI 输出链路的活动硬件面',
  f'{E3} PAGE page_16496000 段', '◆', 'hdmi;live')
R('MED-0071', 'WF10', 4, 'HDMI-TX2', 'HW', 'chip', 'page_16497000.bin', '0', '1024', '', '0x16497000',
  'HDMI-TX2 全页', '[31:0]', '150 个非零字；+0x00=0x5412',
  'HDMI-TX2 0x16497000 页：150 个非零寄存器（+0x00=0x5412、+0x1C=0x68000000…），与 TX1 不对称 ⇒ 两路 TX 状态不同',
  f'{E3} PAGE page_16497000 段', '◆', 'hdmi;live')
R('MED-0072', 'WF10', 4, '窗口登记', 'USER', 'app', APP, '0x114A228', '8', '', '', 'IEFW resource',
  '[63:0]', '0x16496000',
  'HDMI-TX1/TX2 窗口基址只在 IEFW 资源表（0x114A228/0x114A240）登记，app 代码 0 处字面量/直接 adrp 引用（◆ 负结果）',
  f'{E3} WIN/IEFW slot 段', '◆', 'hdmi;resource-table;negative')
R('MED-0073', 'WF10', 5, 'FDL/LUT 描述符', 'USER', 'app', APP, '0x11499C8', '0x180', '', '', 'display gamma/LUT desc',
  '[63:0]', 'src=ch+0xA80/0xA94；dst=0x16C8C000/D000/E000',
  '三路显示 gamma/LUT 描述符表：每通道 {src=DISP ch 窗口+0xA80/+0xA94、dst=gamma 块 0x16C8C000/0x16C8D000/0x16C8E000、另一 VA 指针 0x1E6DE2xx}',
  f'{E3} FDL desc 表段', '◆', 'osd;fdl;lut;new')
R('MED-0074', 'WF10', 5, 'FDL/LUT 消费者', 'USER', 'app', APP, '0x11499C8', '', '', '', 'display gamma/LUT desc',
  '[63:0]', '0 adrp+add 引用',
  '描述符表 0x11499C8 在 app 内 0 处 adrp+add 直接引用（◆ 负结果）⇒ 消费者不在 app 直接寻址（可能经 IEFW 资源装载器/其它组件）○',
  f'{E3} FDL desc refs 段', '◆', 'osd;fdl;negative')
R('MED-0075', 'WF10', 6, 'VdOut 消费者（新）', 'USER', 'app', APP, '0x97E190', '0x5A0', '0x1_1D3B4190', '',
  'VdOut reader', '[31:0]', 'GOT 0x97EDA0→0x1_1EAF1280；loop cmp#0x18 stride 0x2C',
  'VdOut 唯一静态读者 0x97E190：从 GOT 槽 0x97EDA0 取 VdOut 静态表，按 44 B×24 线性搜索 [ctx+0x14] 匹配 id，取 +0x0C/+0x10/+0x14/+0x18/+0x1C/+0x20/+0x24/+0x28 字段',
  f'{E3} VdOut 消费者段；{E1} vdout GOT', '◆', 'vdout;consumer;new')
R('MED-0076', 'WF10', 6, 'VdOut→crop 结构（新）', 'USER', 'app', APP, '0x97E294', '0x60', '0x1_1D3B4294', '',
  'crop struct build', '[15:0]', 'sp+0x190..0x1CA 共 14 个 u16',
  '匹配后把 VdOut 字段（H_win/H_start/V_start/V_win/512 等）摊成栈上 14 个 u16 的 crop 结构，再调 0x98B440',
  f'{E3} VdOut 消费者段', '◆', 'vdout;crop;new')
R('MED-0077', 'WF10', 6, 'VdOut→crop 调用', 'USER', 'app', APP, '0x98B440', '', '0x1_1D3C1440', '',
  'crop/VIF setter（候选）', '[31:0]', 'bl 0x11D3C1440',
  'VdOut 消费者尾部调用 file 0x98B440（VA 0x1_1D3C1440）——crop/VIF 提交候选；其内部到 MMIO 的落点未在本轮展开 ○',
  f'{E3} consumer tail call 段', '◇', 'vdout;vif;open')
R('MED-0078', 'WF10', 7, '72 无名槽', 'HW', 'chip', 'page_16484000.bin', '0x220', '0xDC', '', '0x1648xxxx',
  '0x2xx 无名槽', '[31:0]', 'ch1 除 +0x20C 外全 0',
  '0x2xx 段 36 偏移×2 通道=72 槽：本批复核的真机 ch1 页只有已命名槽非零，无名槽全 0（与 120-disp-slots 一致）；'
  '语义仍缺 SDK 名表/取景态 live 一项观测',
  f'{E3} PAGE 段；{E120}', '◇', 'disp;slot;open')

# ======================= WF11 音频 =======================
R('MED-0100', 'WF11', 1, 'AVIO 页', 'HW', 'chip', 'page_0E200000.bin', '0', '1024', '', '0x0E200000',
  'AVIO 全页', '[31:0]', '40 个非零字（+0x18=3/+0x1C=3/+0x20=6/+0x34=0x3F/+0x100=1/+0x114=0xFFF8/+0x128=0x7FFF…）',
  '真机 AVIO 0x0E200000 页有 40 个非零寄存器（首字 0 与 14-realread “读 0”相容）；这是 AVIO 硬件面的第一份逐字真机值',
  f'{E4} AVIO page 段', '◆', 'audio;avio;live;new')
R('MED-0101', 'WF11', 1, 'AVIO 访问面', 'USER', 'app', APP, '0x3DBE20', '0x180', '0x1_1CE11E20', '',
  'audio_get_adu_reg', '[31:0]', '33 个 movz/movk 常量：0x0E200004..0x0E200094',
  'AVIO 访问函数 0x3DBE20 用 movz/movk 拼 0x0E200000 基址，读 +0x004..+0x094 共 33 个 32-bit 寄存器',
  f'{E4} AVIO accessors 段', '◆', 'audio;avio;accessor;new')
R('MED-0102', 'WF11', 1, 'AVIO 通道结构', 'HW', 'chip', 'page_0E200000.bin', '0x134', '16', '', '0x0E200134',
  '通道尺寸候选', '[31:0]', '0x400000 ×4（+0x134/+0x138/+0x13C/+0x140）',
  'AVIO +0x134..+0x140 四个 0x400000（4 MiB）常量：与 09h“ch0 0x134–0x140=0x400000×4”候选一致 ⇒ AVIO 通道窗口尺寸/基址派生候选 ◇',
  f'{E4} AVIO page 段；{EA} §13', '◆', 'audio;avio;ring')
R('MED-0103', 'WF11', 2, 'AVIO 主控', 'HW', 'chip', 'page_0E200000.bin', '0x100', '0x50', '', '0x0E200100',
  '主控 0x100..0x14C', '[31:0]', '+0x100=1/+0x108=1/+0x110=8/+0x114=0xFFF8/+0x128=0x7FFF/+0x14C=1',
  '真机 AVIO 主控窗 +0x100（总开关）读 1 ⇒ 服务模式该次快照中 AVIO 已使能（与 avio.txt 全 0 会话不同状态）',
  f'{E4} AVIO page 段', '◆', 'audio;avio;live')
R('MED-0104', 'WF11', 2, 'AVIO 会话冲突', 'HW', 'chip', 'avio.txt', '0', '16', '', '0x0E200000',
  'avio.txt', '[31:0]', '4 字全 0',
  '既有工件冲突：avio.txt（16 B 全 0）vs page_0E200000.bin（40 非零）；两工件采集状态不同 ⇒ “AVIO 活值”必须标注会话，不可混用 ○',
  f'{E4} AVIO dump 段', '◇', 'audio;avio;open')
R('MED-0105', 'WF11', 3, 'Codec SPI 帧', 'USER', 'app', APP, '0x748540', '0x180', '0x1_1D17E540', '',
  'AudioICIf_SendData', '[31:0]', '4 B 大端地址(bit31=R/W)+2/4 B 数据',
  'Codec 控制帧=4 B 大端寄存器地址（bit31 读写位）+2/4 B 数据 ⇒ Cirrus 32-bit SPI 帧，不是 I2C（复核 09h §4.1）',
  f'{EA} §4.1；本表复核函数入口', '◇', 'audio;codec;spi')
R('MED-0106', 'WF11', 3, 'Codec AIF/I2S 写序', 'USER', 'app', APP, '0x3DFF9C', '0x170', '0x1_1CE0BF9C', '',
  'CRUS write seq', '[15:0]', '0x102:3→4；0x500:0xD→0xF；0x504=2；0x507=0x1820；0x519/0x51A=3',
  'Codec 初始化写序列（08c 证据 CSV 逐调用点，220 条）：采样率 0x102 3→4；AIF1/2 BCLK_Ctrl 0x500/0x540 0xD→0xF；Format 0x504/0x544=2(I2S)；Frame 0x507/0x547=0x1820；TX/RX Enables=3',
  f'analysis/443-data/08c-audio/evidence/crus_write_calls.csv（220 行）；{EA} §5/§6.1', '◆', 'audio;codec;i2s;bclk')
R('MED-0107', 'WF11', 3, 'I2S 格式名', 'USER', 'app', APP, '0x1530BE0', '0x50', '0x1_1DF66BE0', '',
  'AIF_I2S_FORMAT', '[31:0]', 'L_JUST/R_JUST/I2S',
  'app 字符串 AIF_I2S_FORMAT_L_JUST/R_JUST/I2S（0x1530BE0/BF8/C10）⇒ I2S 三种格式枚举存在；Codec Format=2 对应标准 I2S',
  f'{E4} I2S/Codec 名表段', '◆', 'audio;i2s;format')
R('MED-0108', 'WF11', 3, 'AVIO 时钟名', 'USER', 'app', APP, '0x15375C0', '0x60', '0x1_1DF6D5C0', '',
  'AudioClockControl/OutEnable', '[31:0]', 'name strings',
  'AVIO 名表含 AudioClockControl、AudioClockOutEnable(0:Slave,1:Master)（0x15375C0/0x15375E0）；app 内 0 处 adrp+add 直接引用（◆ 负结果）',
  f'{E4} 名表段', '◆', 'audio;clock;name-table')
R('MED-0109', 'WF11', 4, 'AAC 码率表', 'USER', 'app', PB3, '0x14AD10', '0x100', '0x1_1F556D10', '',
  'convAudioBitrate', '[31:0]', 'bps=枚举×1000：0x20→32000、0x30→48000、0x180→384000…',
  'postboot3 convAudioBitrate 反汇编：入参 kbps 枚举，返回 bps=枚举×1000；0x80(128) 对应 128 kbps 与真机 MP4 AAC 平均码率吻合',
  f'{E4} convAudioBitrate 段', '◆', 'audio;aac;bitrate')
R('MED-0110', 'WF11', 4, 'AAC 采样率表', 'USER', 'app', PB3, '0x14AF30', '0x90', '0x1_1F556F30', '',
  'convAudioSamplingRate', '[31:0]', '0→48000、1→44100、2→32000、6→24000、4→96000、5→192000',
  'convAudioSamplingRate 反汇编复核：6 档采样率（48k/44.1k/32k/24k/96k/192k），未支持值走 assert 回落',
  f'{E4} convAudioSamplingRate 段', '◆', 'audio;aac;samplerate')
R('MED-0111', 'WF11', 4, 'AAC 帧长', 'HOST', 'app', 'work/videos/P1074915.MP4', '', '', '', '', 'stts/esds',
  '[31:0]', '589 帧×1024=603136=mdhd_duration；esds DSI=0x1190',
  '真机 MP4 AAC 交叉：589 帧、每帧 1024 样本、总 603136 样本=mdhd duration（PASS）；DecoderSpecificInfo 0x1190=AAC-LC 48kHz stereo',
  f'{E4} AAC real-file 段；{E2J}', '◆', 'audio;aac;realfile')
R('MED-0112', 'WF11', 4, 'AAC 每帧字节', 'HOST', 'app', 'work/videos/P1074915.MP4', '', '', '', '', 'stsz',
  '[31:0]', '总 196108 B/589 帧≈333 B；bitrate/375=341 B',
  'AAC 每帧字节公式（码率/375，见 453-E40）与真机 128 kbps 文件平均 333 B/帧吻合（VBR 偏低）◇',
  f'{E4} AAC real-file 段；453-E40', '◇', 'audio;aac;frame')
R('MED-0113', 'WF11', 4, '音频封装', 'HOST', 'app', 'work/videos/P1061690.MOV', '', '', '', '', '4×lpcm',
  '[31:0]', '4 条 lpcm 轨，48 kHz，每轨 408408 样本×3 B',
  'MOV 封装音频为 4 条 LPCM 轨（每条 24-bit/48 kHz，1,225,224 B=408408×3）；MP4 为单条 AAC 2ch ⇒ f4=13(MOV) 与 f4=14(MP4) 的音频封装不同',
  f'{E2J}；{E2} P1061690 段', '◆', 'audio;lpcm;mov;realfile')
R('MED-0114', 'WF11', 5, 'PCM 环（新）', 'EL3', 'boot', L1, '0x0CE0', '0x18', '0x082004E0', '0x4_ACF08000',
  'shared_commem+0x38/+0x40', '[63:0]', 'base=0x4_ACF08000 size=0x180000',
  'PCM/audio 环静态锚点（新）：loader1 在 PA 0x4_AC000000 描述符 +0x38 写 base=0x4_ACF08000、+0x40 写 size=0x180000（1.5 MiB）',
  f'{E4} loader1 共享区描述符 writer 段；file 0x0CE0..0x0CF8', '◆', 'audio;pcm-ring;el3;new')
R('MED-0115', 'WF11', 5, 'PCM 环 DTB', 'HW', 'data', 'work/flashpath/linux_v27.dtb', '', '', '', '',
  'shared_commem:audio-addr/audio-size', '[63:0]', 'ptr→0x4_AC000038 / 0x4_AC000040',
  'DTB shared_commem 的 audio-addr/audio-size 属性值 = 指向描述符 +0x38/+0x40 的指针，与 loader1 写入位置互证',
  f'{E4} DTB shared_commem 段', '◆', 'audio;pcm-ring;dtb;new')
R('MED-0116', 'WF11', 5, 'PCM 环 DTB 状态', 'HW', 'data', 'work/flashpath/linux_v27.dtb', '', '', '', '',
  'shared_commem:status', '[63:0]', 'linux_v27.dtb=disable；模拟 dtb_x27_cam.dtb=okay',
  '共享区 status：出厂/升级 DTB(linux_v27.dtb)="disable"，模拟构建 dtb_x27_cam.dtb="okay" ⇒ 内核是否映射共享区取决于 DTB；与 video/audio 可用性直接相关',
  f'{E4} DTB 段', '◆', 'audio;shared-mem;dtb')
R('MED-0117', 'WF11', 5, 'PCM 环消费者', 'RTOS', 'rtos', RTOS, '', '', '', '', '0x4_ACF08000',
  '[63:0]', 'app/rtos/pb3 均 0 命中',
  'PCM 环基址 0x4_ACF08000 在 app/rtos/postboot3 均无 qword 字面量（◆ 负结果）⇒ 消费者按运行期描述符/指针传递，未定位；'
  '403/524 收束边界保持：只到“静态声明 base/size”，未定位读写者',
  f'{E4} literal 负结果段；524 §13', '○', 'audio;pcm-ring;consumer;open')
R('MED-0118', 'WF11', 6, 'RTOS 音频设备', 'RTOS', 'rtos', RTOS, '0xA8420', '0x30', '0x1_0F9CB420', '0x4_0F9CB420',
  'DEV AUDIN', '[31:0]', 'class=0x41 id=0xBA；名字在 0xA8430',
  'RTOS 设备描述符 AUDIN/AUDOUT：class 0x41、id 0xBA/0xBB（名字串内嵌 0xA8430/0xA8458）',
  f'{E4} RTOS 音频描述符段', '◆', 'audio;rtos;device')
R('MED-0119', 'WF11', 6, 'RTOS 音频任务', 'RTOS', 'rtos', RTOS, '0xA9B40', '0x68', '0x1_0F9CB1D40', '0x4_0F9CB1D40',
  'AUD_IN/AUD_OUT task', '[31:0]', 'prio 27/56、stack 0x3000/0x8000',
  'RTOS 任务对象 AUD_IN(0xA9B40) 与 AUD_OUT(0xA9BA8)：attr 3/4、prio 27/56、栈 0x3000/0x8000（串亦在 0xACEF8/0xACF00）',
  f'{E4} RTOS 任务对象段', '◆', 'audio;rtos;task')
R('MED-0120', 'WF11', 6, '音频封装器', 'USER', 'app', PB3, '0x5536C0', '0x100', '0x1_1F8B96C0', '',
  'StcCodecIfEncMovVclAAC', '[31:0]', 'AAC 串 0x5526D3/0x5536A4…',
  'postboot3 有 StcCodecIfEncMovVclAAC 类（0x5536C0 起符号串）⇒ AAC 编码+MOV 封装在 postboot3 同层',
  f'{E2} PB3 AAC strings；{EA} §7.1', '◆', 'audio;aac;muxer')


def main():
    out = OUT / 'rows.csv'
    with open(out, 'w', newline='', encoding='utf-8') as f:
        wr = csv.writer(f)
        wr.writerow(COLS)
        wr.writerows(rows)
    # 统计
    n = len(rows)
    conf = {}
    for r in rows:
        conf[r[16]] = conf.get(r[16], 0) + 1
    print('rows.csv:', n, 'confidence', conf, '◆ ratio=%.1f%%' % (100.0 * conf.get('◆', 0) / n))
    # relations.csv
    rel = [
        # rid, subject, writer, reader, condition, evidence, confidence
        ('MED-0001', '18 容器头表(18×16B)', '静态镜像表区（V2.7 app file 0x209EBB8）', '0x83BCC0 行查找函数（container idx→{arr,count}）',
         '每次按 menu container + key 选行', f'{E1} GOT 0x83BD20 readers', '◆'),
        ('MED-0005', '516 行记录(24B)', '静态镜像表区（file 0x209ECD8 起）', '0x83BCC0 striding 0x18/key 比较',
         '行选择请求', f'{E1} 0x83BCC0 反汇编', '◆'),
        ('MED-0011', 'T0 eSM→SDM(96×u32)', '静态镜像表区（file 0x209E810）', '0x83CCFC T0[eSM] getter（eSM=ctx+0x1C）',
         '取 SR 读出模式', f'{E1} T0 全表 + GOT 0x83CD10', '◆'),
        ('MED-0012', 'T1 aux(96×u32)', '静态镜像表区（0x209E990）', '0x83CD2C getter', '按 eSM 取辅助字', f'{E1} T1/GOT 0x83CD40', '◆'),
        ('MED-0013', 'T2/T3/T4', '静态镜像表区（0x20A1DB0/0x20A2050/0x20A2130）', '0x83CF28/0x83CCE0/0x83CC90 getter',
         '按 eSM 取 aux/fps', f'{E1} T2/T3/T4 + GOT 槽', '◆'),
        ('MED-0014', 'T1b aux 42×u32', '静态镜像表区（0x209EB10）', '0x83CE00 起 getter 簇（按字段取 eSM）',
         '能力查询', f'{E1} GOT 0x83D358 14 处读者', '◆'),
        ('MED-0020', 'SDM7 结构', '运行期 package builder 写 gate/bigcfg（静态 gate=0）', '0x97B350 per-mode switch / 0x42 desc 消费者',
         'SR 模式切换', f'{E1} SDM raw192；42-mode-table §6', '◇'),
        ('MED-0021', 'SDM18 结构', '同上', '同上', 'SR 模式切换', f'{E1} SDM raw192；42 §6', '◇'),
        ('MED-0022', 'VdOut 24×44B', '静态镜像表区（0x20BB280）', '0x97E190 VdOut consumer（0x18 次循环、stride 0x2C）',
         '取景/显示 crop 配置', f'{E3} VdOut 消费者段', '◆'),
        ('MED-0032', 'video 环 180 MiB', 'loader1 file 0x0CCC/0x0CD8（PA 0x082004CC/D8）',
         'postboot3 VCL StcRingPointer(+0x18/+0x20) / VclRingBuffer(+0x18/+0x20)',
         '编码启动', f'{E4} loader1 描述符；05-media §9.4 §6', '◆'),
        ('MED-0034', '编码器上下文表 5×0x1268', '分配器 0x1CB86AA0（写 +0x00/+0x04/+0x125C/+0x1264）',
         '参数消费者 0x1CB87270（写 +0x11D0/+0x121C/+0x11E8）/ 取用 0x1CB86C90',
         '每个编码会话', f'{E1} ctx literal 20 槽；05-media §9.4 §④', '◆'),
        ('MED-0023', 'RCP 名表/指针数组', '静态镜像（0x14DFA0 1358×u64 + 0x11F7DD8 串池）', '编码器组件/名分派 0x1CB7FFC0（app 内 0 直接引用）',
         'RCP id→名', f'{E2} RCP 段；112 §3', '◆'),
        ('MED-0027', 'MP4/MOV 封装器(pb3)', 'postboot3 代码（ftyp/moov/mdat/stss/stts/stsd box 写入点）', '封装库调用者（StcMp4Lib 等）',
         '录制停止/写卡', f'{E2} PB3 xrefs 段', '◆'),
        ('MED-0029', 'IDR 间隔', '编码器 RCP 参数（GOP/IDR 字段）', '真实文件 stss 表（MP4=30 帧、HEVC=15 帧）',
         '编码 GOP 设置', f'{E2J}；{E2} IDR/GOP 串', '◆'),
        ('MED-0052', 'LISIZE(+0x208)', 'IM_DISP_Set_Input_Size 0x105D0E0（cfg+4/cfg+8 打包）', 'DISP1 硬件（页面 +0x208）',
         '取景配置提交', f'{E3} writer 段 + PAGE 段', '◆'),
        ('MED-0053', 'L0YHGA/L0CHGA pitch', 'IM_DISP_Set_Input_Size 0x105D0E8/F0（cfg+0xC/+0x10）', 'DISP1 硬件 +0x250/+0x254',
         '取景配置提交', f'{E3} writer 段', '◆'),
        ('MED-0058', 'OVSIZE/OHSIZE', 'IM_DISP_Ctrl_Output 0x1060BA0/BA8（DRAM 表 rec 0xBC 的 +0x3C/+0x40）', 'DISP1 硬件 +0x1328/+0x132C',
         '输出通道配置', f'{E3} writer 段；{EF} §2.3', '◆'),
        ('MED-0059', 'CLBDT[0..15]', 'IM_DISP_Set_Color_Bar 0x105ECA0（16×u32）', 'DISP1 硬件 +0x1440..+0x147C',
         '测试图/Color Bar', f'{E3} CLBDT 段', '◆'),
        ('MED-0061', '显示位置(+0x800)', 'IM_DISP_Set_Display_Position 0x105E0B0', 'DISP1 硬件 +0x800', 'UI 布局', f'{E3}', '◆'),
        ('MED-0066', 'VIF T 描述符', '运行期 VIF 合成/提交代码（未定位 ○）', 'VIF 硬件（crop/stride 读取）',
         '每帧取景', f'{E3} VIF T；14-realread §4', '◇'),
        ('MED-0068', 'VIF crop 960×640', '同上', 'VIF/CE 取景链路', '取景提交', f'{E3} VIF T 段', '◇'),
        ('MED-0075', 'VdOut→crop 结构', '0x97E190 消费者（读 VdOut 静态表）', '0x98B440（crop/VIF setter 候选）', '取景配置', f'{E3}', '◇'),
        ('MED-0073', 'FDL/LUT 描述符表', '静态镜像（0x11499C8）', 'IEFW 资源装载/其它组件（app 0 直接 xref ○）',
         '显示 gamma/LUT 加载', f'{E3} FDL 段', '◇'),
        ('MED-0101', 'AVIO 寄存器面 0x0E200000', '状态/控制由 AVIO 初始化序列写（app 访问函数 0x3DBE20 等）', 'AVIO 硬件（页面 +0x004..+0x094）',
         '音频启动', f'{E4} AVIO 段', '◆'),
        ('MED-0106', 'Codec AIF/BCLK', 'app CRUS_Initialize 0x3DFE80（经 AudioICIf_SendData 0x748540 SPI 帧）', 'CS47L90/Madera Codec（SPI 从设备）',
         '音频初始化', f'crus_write_calls.csv；{EA} §5/§6.1', '◆'),
        ('MED-0109', 'AAC 码率', 'postboot3 convAudioBitrate 0x14AD10', 'VCL AAC 编码器初始化', '录音/录像启动', f'{E4}', '◆'),
        ('MED-0111', 'AAC 1024 样本/帧', 'VCL AAC 编码器（postboot3）', 'MP4 封装器 stts（真机 589×1024）', 'AAC 录音', f'{E4}；{E2J}', '◆'),
        ('MED-0114', 'PCM 环 1.5 MiB', 'loader1 描述符写 +0x38/+0x40（PA 0x082004E0..F4）', 'RTOS AUD_IN/AUD_OUT 任务（消费面未定位 ○）',
         '音频数据面启动', f'{E4} loader1 段', '◆'),
        ('MED-0117', 'PCM 环消费者', '—（未定位）', '—（app/rtos/pb3 0 字面量）', '运行期指针传递（○）', f'{E4} 负结果段', '○'),
        ('MED-0118', 'RTOS AUDIN/AUDOUT 设备', 'RTOS 设备表（file 0xA8420/0xA8450）', 'AUD_IN/AUD_OUT 任务（0xA9B40/0xA9BA8）',
         '音频任务启动', f'{E4} RTOS 段', '◆'),
    ]
    rout = OUT / 'relations.csv'
    with open(rout, 'w', newline='', encoding='utf-8') as f:
        wr = csv.writer(f)
        wr.writerow(RCOLS)
        wr.writerows(rel)
    print('relations.csv:', len(rel), 'rows')
    # sha256 manifest
    man = []
    for p in sorted(EVID.glob('*')):
        if p.is_file() and p.name != 'MANIFEST.sha256':
            man.append('%s  %s' % (hashlib.sha256(p.read_bytes()).hexdigest(), p.name))
    (EVID / 'MANIFEST.sha256').write_text('\n'.join(man) + '\n', encoding='utf-8')
    print('MANIFEST.sha256:', len(man), 'files')


if __name__ == '__main__':
    main()
