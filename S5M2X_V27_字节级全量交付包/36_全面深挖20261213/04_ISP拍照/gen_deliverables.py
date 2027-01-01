#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""04-isp / gen_deliverables.py
生成 rows.csv(18 列) / relations.csv / graph.json，全部行带可回查 evidence。
"""
import csv, json, os, hashlib

ROOT = '<workspace>'
OUT = os.path.join(ROOT, 'analysis/443-deep-data/04-isp')
EV = os.path.join(OUT, 'evidence')
F = 'analysis/443-deep-data/04-isp/evidence'

def E(name):
    return F + '/' + name

rows = []
FIELDS = ['rid', 'workflow', 'stage_seq', 'stage', 'lane', 'layer', 'component', 'file_offset', 'length',
          'va', 'pa', 'register', 'bits', 'value', 'meaning', 'evidence', 'confidence', 'tags']
def R(*a):
    if len(a) == 17:      # 缺省 bits 列
        a = list(a); a.insert(12, '')
    assert len(a) == 18, (len(a), a[0])
    rows.append(dict(zip(FIELDS, a)))

APP = 'compress_pr_app.bin'
VA = lambda off: '0x1_%X' % (0x1CA36000 + off)
PA = lambda off: '0x4_%X' % (0x1CA36000 + off)

# ============ WF06 / ISP 块级 ============
R('ISP-8001', 'WF06', 1, 'ISP 块图', 'RTOS', 'driver', APP, '0xE14B18', 20, VA(0xE14B18), PA(0xE14B18),
  '0x16200000', '[31:0]', 'ubfiz unit<<15 + add #0x200,lsl#12',
  'B2B 地址式：base 槽 file 0xE151B8=0x16000000，+unit*0x8000+0x200000 ⇒ B2B0=0x16200000', E('addr_formula.txt'), '◆', 'isp;b2b;base;addr')
R('ISP-8002', 'WF06', 2, 'ISP 块图', 'RTOS', 'driver', APP, '0xE151B8', 8, '0x1_1D7DF1B8', '0x4_1D7DF1B8',
  '0x16200000', '[31:0]', '0x16000000',
  'B2B dump 单元基址字面量槽 = ISP 公共基 0x16000000（本轮直接读 qword）', E('addr_formula.txt'), '◆', 'isp;b2b;literal')
R('ISP-8003', 'WF06', 3, 'ISP 块图', 'RTOS', 'driver', APP, '0xE355A0', 8, '0x1_1D7D05A0', '0x4_1D7D05A0',
  '0x16220000', '[31:0]', '0x16220000',
  'B2R 基址字面量 = 0x16220000（pipe<<12 由 ubfiz x21,#12 给出）', E('addr_formula.txt'), '◆', 'isp;b2r;base')
R('ISP-8004', 'WF06', 4, 'ISP 块图', 'RTOS', 'driver', APP, '0xE764E0', 24, VA(0xE764E0), PA(0xE764E0),
  '0x16240000', '[31:0]', 'ubfiz pipe<<13',
  'LTM 地址式：pipe<<13 + 0x16240000（pipe0=0x16240000, pipe1=0x16242000）', E('addr_formula.txt'), '◆', 'isp;ltm;base')
R('ISP-8005', 'WF06', 5, 'ISP 块图', 'RTOS', 'driver', APP, '0x109CB50', 28, VA(0x109CB50), PA(0x109CB50),
  '0x16300000', '[31:0]', 'ubfiz pipe<<19 + add #0x8000',
  'R2Y pipe 地址式：0x16300000+pipe*0x80000+0x8000；R2Y[1]=0x16380000', E('addr_formula.txt'), '◆', 'isp;r2y;base')
R('ISP-8006', 'WF06', 6, 'ISP 块图', 'RTOS', 'driver', APP, '0x109CB64', 12, VA(0x109CB64), PA(0x109CB64),
  '0x16309058', '[0]', 'bfxil w2,w1,#0,#1 → str',
  'RAMAEN@0x16309058 的单比特 RMW 写点（本轮反汇编直证）', E('addr_formula.txt'), '◆', 'isp;r2y;ramaen;setter')
R('ISP-8007', 'WF06', 7, 'ISP 块图', 'RTOS', 'driver', APP, '0x10B4010', 8, VA(0x10B4010), PA(0x10B4010),
  '0x16420000', '[31:0]', '0x16420000',
  'RSZ 基址字面量；地址式 (ch+0x10)<<8 ⇒ 0x16420000+0x1000+ch*0x100（INCH）', E('addr_formula.txt'), '◆', 'isp;rsz;base')
R('ISP-8008', 'WF06', 8, 'ISP 块图', 'RTOS', 'driver', APP, '0x10529C0', 8, VA(0x10529C0), PA(0x10529C0),
  '0x16400000', '[31:0]', '0x16400000',
  'CNR 基址字面量（IM_CNR_OTF_Ctrl_C 内）；CNR MMIO base=0x16400000 由本轮直读确认', E('addr_formula.txt'), '◆', 'isp;cnr;base')
R('ISP-8009', 'WF06', 9, 'ISP 块图', 'RTOS', 'driver', APP, '0x1051B28', 8, VA(0x1051B28), PA(0x1051B28),
  '0x16400000', '[31:0]', '0x16400000',
  'CNR OFL setter（IM_CNR_OFL_Ctrl@file 0x1051940）内同一基址字面量', E('addr_formula.txt'), '◆', 'isp;cnr;base;setter')
R('ISP-8010', 'WF06', 10, 'ISP 块图', 'RTOS', 'driver', APP, '0x107AEF0', 8, VA(0x107AEF0), PA(0x107AEF0),
  '0x16A40000', '[31:0]', '0x16A40000',
  'LTM 表 RAM 别名窗口 = 0x16240000+0x800000（de-knee/knee 257×u16 由 CPU 直写）', E('addr_formula.txt'), '◆', 'isp;ltm;ram')
R('ISP-8011', 'WF06', 11, 'ISP 块图', 'RTOS', 'driver', APP, '0x10AD628', 8, VA(0x10AD628), PA(0x10AD628),
  '0x16B00000', '[31:0]', '0x16B00000',
  'R2Y TDL/3D LUT RAM 窗口基址（pipe<<19 + 0x6A000 平面）', E('addr_formula.txt'), '◆', 'isp;r2y;tdl;lut')
R('ISP-8012', 'WF06', 12, 'ISP 块图', 'RTOS', 'data', 'analysis/443-data/25-isp-registers/registers_clean.csv', '', '', '', '',
  '13,318 命名寄存器/162 块', '', '固件自带 iefw dump 名表：本轮复算 IO_R2Y=2878、IO_CNR=2124、IO_RSZ=2035', E('isp_blocks.csv'), '◆', 'isp;register;dict')
R('ISP-8013', 'WF06', 13, 'ISP 块图', 'RTOS', 'data', 'analysis/443-data/25-isp-registers/registers_clean.csv', '', '', '', '',
  'CNR 2124', '0x16400000..0x16409D58', 'IO_CNR 块 2124 个命名寄存器（span 0x9D58，含 OFL_CSPR 多通道）', E('isp_blocks.csv'), '◆', 'isp;cnr;regs')
R('ISP-8014', 'WF06', 14, 'ISP 块图', 'RTOS', 'data', 'analysis/443-data/25-isp-registers/registers_clean.csv', '', '', '', '',
  'RSZ 2035', '0x16420000..0x16432818', 'IO_RSZ 单实例 2035 reg：INCH/OUTCH/CORE/CUBIC/CONV/BLEND/AKICK 子块', E('isp_subblocks.csv'), '◆', 'isp;rsz;regs')
R('ISP-8015', 'WF06', 15, 'ISP 块图', 'RTOS', 'data', 'analysis/443-data/25-isp-registers/registers_clean.csv', '', '', '', '',
  'R2Y 2878=1439×2', '0x16300000..0x16389340', 'IO_R2Y[0]/[1] 各 1439 reg；R2Y[1]=R2Y[0]+0x80000', E('r2y_groups.csv'), '◆', 'isp;r2y;regs')

# ============ B2B 966 ============
R('ISP-8020', 'WF06', 20, 'B2B 966', 'RTOS', 'data', 'analysis/443-data/84-b2b-bits/bits.csv', '', '', '', '',
  '966', '38 子块', 'B2B=966 名寄存器/unit（38 子块），不是 79 报告的 559；本轮从 bits.csv 复算 966/38', E('isp_b2b_ledger.csv'), '◆', 'b2b;966;coverage')
R('ISP-8021', 'WF06', 21, 'B2B 966', 'RTOS', 'data', 'analysis/443-data/84-b2b-bits/bits.csv', '', '', '', '',
  'w32=797 d64=169', '', 'B2B 966 的访问宽度：797 个 .word(32-bit) + 169 个 .dword(64-bit)；位域名不可从此层提取', E('checks_isp.txt'), '◆', 'b2b;width')
R('ISP-8022', 'WF06', 22, 'B2B 966', 'RTOS', 'data', 'analysis/443-data/119-b2b-mask2/bm2.csv', '', '', '', '',
  'writer 270/966(28.0%)', '位域 147/966(15.2%)', 'B2B 静态覆盖：270/966 有写者、147/966 有位域来源（119 COVER 38 行合计）', E('isp_regcov_b2b.csv'), '◆', 'b2b;coverage;writer')
R('ISP-8023', 'WF06', 23, 'B2B 966', 'RTOS', 'data', 'analysis/443-data/124-b2b-live-masks/b2b_fields.csv', '', '', '', '',
  '281 offsets', '283 位段字段', '124 模拟器动态写序给出 281 个寄存器偏移的 283 个位段（本表按既有工件引用，未复跑）', E('isp_b2b_ledger.csv'), '◇', 'b2b;bitfield;dynamic')
R('ISP-8024', 'WF06', 24, 'B2B 966', 'RTOS', 'data', 'analysis/443-data/103-b2b-masks/bm.csv', '', '', '', '',
  'STORE 23 / FIELD 234', '', '103 静态写者位域：23 个直写 STORE + 234 个经 helper 的 FIELD（unique offset）', E('isp_b2b_ledger.csv'), '◆', 'b2b;writer')
R('ISP-8025', 'WF06', 25, 'B2B 966 未覆盖', 'RTOS', 'data', 'analysis/443-data/84-b2b-bits/bits.csv', '', '', '', '',
  'B2BTOP 13/18', '位域 0/18', 'B2BTOP 18 reg 中 13 有静态写者、0 有位域（COVER 复核）', E('isp_regcov_b2b.csv'), '◆', 'b2b;uncovered')
R('ISP-8026', 'WF06', 26, 'B2B 966 未覆盖', 'RTOS', 'data', 'analysis/443-data/84-b2b-bits/bits.csv', '', '', '', '',
  'ELF 190/227', '位域 114/227', 'ELF 子块 227 reg：190 有写者（最多），114 有位域', E('isp_regcov_b2b.csv'), '◆', 'b2b;elf;wnr')
R('ISP-8027', 'WF06', 27, 'B2B 966 未覆盖', 'RTOS', 'data', 'analysis/443-data/84-b2b-bits/bits.csv', '', '', '', '',
  'LGM 0/105', 'AKICK 1/84', 'LGM 105/AKICK 84 在静态面几乎无写者（0 与 1），是本域最大未覆盖子块', E('isp_regcov_b2b.csv'), '◆', 'b2b;uncovered;lgm;akick')
R('ISP-8028', 'WF06', 28, 'B2B 966 未覆盖', 'RTOS', 'data', 'analysis/443-data/84-b2b-bits/bits.csv', '', '', '', '',
  'P2M 0/16 ×4', 'M2P 0/8 ×6', 'P2M（4×16）/M2P（6×8）静态写者 0；通道地址由运行期提供', E('isp_regcov_b2b.csv'), '◆', 'b2b;uncovered;p2m;m2p')
R('ISP-8029', 'WF06', 29, 'B2B 966 未覆盖', 'RTOS', 'data', 'analysis/443-data/119-b2b-mask2/bm2.csv', '', '', '', '',
  'PWCH 2/21 ×4', 'PRCH 2/21 ×7', 'PWCH/PRCH 每通道仅 2 个静态写点（+0x10 触发 / +0x20 参数 / +0x04），其余无名偏移无写者', E('isp_regcov_b2b.csv'), '◆', 'b2b;pwch;prch')
# B2B 子块关键结构
R('ISP-8030', 'WF06', 30, 'B2B 子块', 'RTOS', 'data', APP, '', '', '', '', 'LGM', '105 reg',
  'LGMBR[49]/BX[25]/BY[25]', 'LGM 子块：105 reg = TRG/CTL+SEED[4]+BX[25]+BY[25]+BR[49]（BR 49=7×7 增益，BX/BY 5×5 坐标）', '443-data/84-b2b-bits §4.1', '◇', 'b2b;lgm')
R('ISP-8031', 'WF06', 31, 'B2B 子块', 'RTOS', 'data', APP, '', '', '', '', 'MTX', '17 w32 + 1 d64',
  '4×4 MTXK + MTXCLIP', 'MTX 子块：4×4=16 个 32-bit 系数 + 64-bit clip；定点格式未证', '443-data/84-b2b-bits §4.2', '◇', 'b2b;mtx')
R('ISP-8032', 'WF06', 32, 'B2B 子块', 'RTOS', 'data', APP, '', '', '', '', 'PWCH', '13 w32+8 d64',
  'PWSAA[4]+PWSAB[4]', 'PWCH 每通道 21 reg，含 8×u64 写地址（4A+4B）与 PWLSIZE/PWDW', '443-data/84-b2b-bits §5.2', '◆', 'b2b;pwch;addr')

# ============ R2Y 分组与 MC/GM 实际内容 ============
R('ISP-8040', 'WF06', 40, 'R2Y 分组', 'RTOS', 'data', 'analysis/443-data/64-r2y-regs/regs.csv', '', '', '', '',
  '27 组', '1439', 'R2Y[0] 1439 reg 切 27 组：TOP6/WB10/CC0 16/TDL4/MC626/WGT8/TC20/CC1 9/GM381/CC2 9/YC6/DRC3/NR7/EG 三频段 66/SLPF25/CLPF11/CSY14/AKICK80/OUT71 等', E('r2y_groups.csv'), '◆', 'r2y;groups')
R('ISP-8041', 'WF06', 41, 'R2Y 分组', 'RTOS', 'data', 'analysis/443-data/64-r2y-regs/regs.csv', '', '', '', '',
  'writer 631/1439', '43.8%', 'R2Y 有具体写者 file 偏移的 631 条（43.8%）；MC/AKICK/OUT 等组 0 写者', E('r2y_groups.csv'), '◆', 'r2y;coverage')
R('ISP-8042', 'WF06', 42, 'R2Y MC', 'RTOS', 'data', APP, '0x1D13800', '', VA(0x1D13800), PA(0x1D13800),
  'PhotoStyle DB', '17×0x424', 'MC 4 静态表 @+0x8C/+0x164/+0x23C/+0x314',
  'MCK 生成用 4 张 12×9 s16 静态表（PhotoStyle DB 内），本轮直读 68/68 表全为单位阵（0x400=1.0 Q10）', E('mc_tables_identity.csv'), '◆', 'r2y;mc;identity')
R('ISP-8043', 'WF06', 43, 'R2Y MC', 'RTOS', 'data', APP, '0x823DF0', '', VA(0x823DF0), PA(0x823DF0),
  '0x16301080', '[u16×1080]', 'MCK=1080 u16 = 120×3×3',
  'MCK 由 0x823DF0 用 Q31 双路插值 v=(T1·w7+T2·w5+0x40000000)>>31 生成，落 600 个 32-bit 寄存器（24 bank×25）', E('addr_formula.txt'), '◆', 'r2y;mc;builder')
R('ISP-8044', 'WF06', 44, 'R2Y MC', 'RTOS', 'data', 'analysis/443-data/64-r2y-regs/regs.csv', '', '', '', '',
  'MC 626=26+600', '', 'MC 组 626 reg = 26 个 header（MCRC 等）+600 MCK；24 bank=12 字母×2 idx', 'E66/64-r2y-regs', '◆', 'r2y;mc')
R('ISP-8045', 'WF06', 45, 'R2Y MC 边界', 'RTOS', 'data', 'analysis/443-data/118-mc-src/section.md', '', '', '', '',
  '非平凡系数 0', '', '边界：静态表全单位阵、eep/12 份 dump 无 12-bit 非平凡系数 ⇒ “非平凡 MC 系数不存在于静态工件”；运行期 120 矩阵在 DRAM 槽未读', 'E118 118-mc-src §4；本轮 mc_tables_identity.csv', '◆', 'r2y;mc;boundary')
R('ISP-8046', 'WF06', 46, 'R2Y GM', 'RTOS', 'data', APP, '0x1D0D1A0', '', VA(0x1D0D1A0), PA(0x1D0D1A0),
  'gamma record', '126×0xD0', '49 节点曲线记录：12B 头+X[49]u16+Y[49]u16',
  'GM gamma 静态记录表 126×0xD0；本轮直读 rec109(VLog) Xmax16383/Ymax771、rec0/1(HLG) Ymax1302、rec90(SDR) Ymax1023', E('gm_records.csv'), '◆', 'r2y;gm;gamma')
R('ISP-8047', 'WF06', 47, 'R2Y GM', 'RTOS', 'data', APP, '0x1D12A30', '', VA(0x1D12A30), PA(0x1D12A30),
  'rec109', '0xD0', 'X=0,8,12,16,20,26… Y=0,42,63,81,97,117…',
  'V-Log gamma 记录 rec109 实际曲线（前 13 节点）；X 0..16383、Y 0..771', E('gm_records.csv'), '◆', 'r2y;gm;vlog')
R('ISP-8048', 'WF06', 48, 'R2Y GM', 'RTOS', 'data', APP, '0x1D13800', '', VA(0x1D13800), PA(0x1D13800),
  'CC2 style7', '9×s16', '540 -39 11 / -20 591 -59 / 32 -306 786',
  'V-Log (style7) CC2 输出矩阵实际值（本轮直读）；style15 与 style7 CC0/CC2 逐值相同', E('photostyle_cc.csv'), '◆', 'r2y;cc2;vlog')
R('ISP-8049', 'WF06', 49, 'R2Y GM', 'RTOS', 'data', APP, '', '', '', '', 'GM 381=375+6', '15×25 曲线 + 6 控制',
  'GM 组=5 族(GMAL/GMR/GMG/GMB/GMYB)×3 数组×25 reg(=49 节点两两打包)+6 控制；GMAL 为全通道写别名', 'E67/66-gm-gamma', '◆', 'r2y;gm')
R('ISP-8050', 'WF06', 50, 'R2Y 色彩', 'RTOS', 'data', APP, '0x20C', '', '', '', '0x03020100', '[31:0]', '0x03020100',
  'ISP 0x16000024 与 DISP ch0+0x20C 同值 0x03020100 的硬连线常量（DISP 72 槽研究结论；ISP 侧为 SENTOP 旁证）', '443-data/90-hw-slots；本轮未复验 DISP', '◇', 'isp;disp;const')

# ============ CNR / 3DNR / WNR / YSPR ============
R('ISP-8060', 'WF06', 60, 'CNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0xD800', 4096, '0x1_0F87D800', '0x4_0F87D800',
  'eep+0xD800', '', 'V-Log CNR 4KB 窗',
  'CNR V-Log 参数窗 eep 0xD800–0xE800：主表 994B + 9×模式表 2772B + 固定记录 104B + k + 9×开关记录', E('nr_windows.csv'), '◆', 'cnr;eep;vlog')
R('ISP-8061', 'WF06', 61, 'CNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0xC800', 4096, '0x1_0F87C800', '0x4_0F87C800',
  'eep+0xC800', '', '普通 CNR 4KB 窗',
  'CNR 普通风格参数窗 0xC800–0xD800，与 V-Log 窗同 4KB 分区形状（本轮 sha 复核 89ecfd69…）', E('nr_windows.csv'), '◆', 'cnr;eep;normal')
R('ISP-8062', 'WF06', 62, 'CNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0xD800', 2, '0x1_0F87E71E', '0x4_0F87E71E',
  'eep+0xE71E', '', 'k=128 (VLog)',
  'V-Log CNR H 方向系数 k=128（本轮直读）；下发 MCCTHH=V*k/1024=[128 96 64 32]、LCCTHH=[128 60 15 8]', E('eep_checks.txt'), '◆', 'cnr;vlog;k')
R('ISP-8063', 'WF06', 63, 'CNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0xD71E', 2, '0x1_0F87C71E', '0x4_0F87C71E',
  'eep+0xD71E', '', 'k=2 (normal)',
  '普通 CNR H 方向系数 k=2（本轮直读，对比 VLog 128）；⇒ 普通套几乎不做 H 向各向异性色度低通，V-Log 强 64×', E('eep_checks.txt'), '◆', 'cnr;normal;k')
R('ISP-8064', 'WF06', 64, 'CNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0xD800', 142, '0x1_0F87D800', '0x4_0F87D800',
  'eep+0xD800', '', 'MCYTH=1023 768 512 256',
  'V-Log CNR 主记录 7 条记录参数逐字节同（仅增益键不同）：MCYTH/LCYTH 顶满 10-bit 量程 ⇒ 边缘保持失效退化纯低通', E('cnr_normal_vlog.csv'), '◆', 'cnr;vlog;threshold')
R('ISP-8065', 'WF06', 65, 'CNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0xE6B6', 104, '0x1_0F87E6B6', '0x4_0F87E6B6',
  'eep+0xE6B6', '', 'fixed 52 halfword',
  'CNR VLog 固定记录 52 halfword 实际值（含 LCEN=1、边缘曲线节点 463/575/687/799/911）；普通窗差异：前导多 1、边缘 332/412/496/588', E('eep_checks.txt'), '◆', 'cnr;vlog;fixed')
R('ISP-8066', 'WF06', 66, 'CNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0xDF7E', 7 * 0x2C, '0x1_0F87DF7E', '0x4_0F87DF7E',
  'eep+0xDF7E', '', 't3/t5 MCCTH=102 76 51 25',
  'CNR VLog 9 张模式表中 t3(0xDF7E)/t5(0xE1E6) 只把色度阈值压到 102,76,51,25 / 102,48,12,6，亮度阈值不变', E('cnr_normal_vlog.csv'), '◆', 'cnr;modes')
R('ISP-8067', 'WF06', 67, '3DNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0xFB1C', 2, '0x1_0F87FB1C', '0x4_0F87FB1C',
  'eep+0xFB1C', '', 'FMDEN=1',
  '3DNR 普通套 FMDEN=1（本轮直读）', E('eep_checks.txt'), '◆', 'dnr;normal')
R('ISP-8068', 'WF06', 68, '3DNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0x10B0C', 2, '0x1_0F880B0C', '0x4_0F880B0C',
  'eep+0x10B0C', '', 'FMDEN=1',
  '3DNR V-Log 套 FMDEN=1（本轮直读；与 ctx[9] 选套一致）', E('eep_checks.txt'), '◆', 'dnr;vlog')
R('ISP-8069', 'WF06', 69, '3DNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0x11ACC', 2, '0x1_0F881ACC', '0x4_0F881ACC',
  'eep+0x11ACC', '', 'FMDEN=1',
  '3DNR 第三套（HLG 族）FMDEN=1（本轮直读）', E('eep_checks.txt'), '◆', 'dnr;hlg')
R('ISP-8070', 'WF06', 70, '3DNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0xEB40', 0x1220, '0x1_0F87EB40', '0x4_0F87EB40',
  'eep+0xEB40', '', '3DNR normal/VLog/third',
  '3DNR 三套参数窗：normal 0xEB40–0xFD60、VLog 0xFD60–0x10D20、third 0x10D20–0x11CE2；13 版冻结（本轮 13/13 哈希一致）', E('nr_blocks_13ver.csv'), '◆', 'dnr;eep;freeze')
R('ISP-8071', 'WF06', 71, 'WNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0x11CE2', 0x8C0, '0x1_0F881CE2', '0x4_0F881CE2',
  'eep+0x11CE2', '', 'WNR normal 10×0xE0',
  'WNR/ELF 共享记录 10 张表 0x11CE0–0x125A0（读者 0x1_1D2474F0）；13 版冻结', E('nr_blocks_13ver.csv'), '◆', 'wnr;eep')
R('ISP-8072', 'WF06', 72, 'WNR 参数', 'RTOS', 'data', 'eep_fix.bin', '0x127A0', 0x8C, '0x1_0F8827A0', '0x4_0F8827A0',
  'eep+0x127A0', '', 'keys 683,1365,1366,2219,2475,2731,2987',
  'WNR V-Log 键数组与因子记录区 0x127A0/0x1282C 实际值（本轮直读 7 键）', E('eep_checks.txt'), '◆', 'wnr;vlog')
R('ISP-8073', 'WF06', 73, 'YSPR 参数', 'RTOS', 'data', 'eep_fix.bin', '0x12BA0', 0xA0, '0x1_0F882BA0', '0x4_0F882BA0',
  'eep+0x12BA0', '', 'V2.7 全关',
  'YSPR 表 0x12BA0–0x12C40；使能 0x12C02=0、0x12C1E=0 ⇒ V2.7 全关（本轮直读）', E('eep_checks.txt'), '◆', 'yspr;off')
R('ISP-8074', 'WF06', 74, 'NR 13 版冻结', 'RTOS', 'data', 'eep_fix.bin', '', '', '', '', '13 版',
  '13/13 唯一哈希=1', 'CNR/3DNR/WNR/YSPR/SRO 全部子块 13 版逐字节冻结（本轮 13 份 eep_fix 哈希矩阵复算）', E('nr_blocks_13ver.csv'), '◆', 'nr;freeze;13ver')
R('ISP-8075', 'WF06', 75, 'NR 13 版冻结', 'RTOS', 'data', 'eep_fix.bin', '', '', '', '', 'R2Y 4 个哈希 / LTM 3 个哈希',
  '', '唯一动过的参数区是 R2Y 表区（4 个版本哈希：V1.1/V1.2/V1.3–V2.1/V2.2–V2.7）与 LTM 页（3 个）', E('nr_blocks_13ver.csv'), '◆', 'r2y;ltm;version')
R('ISP-8076', 'WF06', 76, 'V-Log 换套', 'RTOS', 'app', APP, '0x1D3C8888', '', VA(0x1D3C8888), PA(0x1D3C8888),
  'ctx+9', 'bit0', 'style∈{10,11}→1',
  'V-Log 判别位 ctx[9]：PhotoStyle enum 10/11 时置 1（sub #0xA; cmp #1; cset ls）', 'E65/63-vlog-chain §1.2', '◆', 'vlog;flag')
R('ISP-8077', 'WF06', 77, 'V-Log 换套', 'RTOS', 'data', 'eep_fix.bin', '0xD800', 4096, '', '', 'eep+0xD800', '', '4 处换套之一：CNR',
  'V-Log 四处参数换套：CNR 0xD800、3DNR 0xFD60、WNR 0x127A0/0x1282C、R2Y style 记录（desc26/rec109）；非独立硬件链', 'E65 + 本轮直读', '◆', 'vlog;swap')
R('ISP-8078', 'WF06', 78, 'V-Log 换套', 'RTOS', 'data', APP, '0x1D154FC', '', VA(0x1D154FC), PA(0x1D154FC),
  'PhotoStyle style7', '0x424', 'CC0/CC2 与 style15 同',
  'style7 与 style15 的 CC0/CC2 逐值相同（本轮 20 条记录比对）⇒ VLOG/VLOGL 色彩参数同一套', E('photostyle_cc.csv'), '◆', 'vlog;cc0;cc2')

# ============ RCG / CC0 / PhotoStyle ============
R('ISP-8080', 'WF06', 80, 'RCG', 'RTOS', 'data', APP, '0x1E8F8A0', 64, VA(0x1E8F8A0), PA(0x1E8F8A0),
  'RCG 表', '16×u32', 'sha e7b658fb…',
  'RCG 曲线真表 file 0x1E8F8A0（16×u32）；本轮 sha256 前 8 位 e7b658fb 与 E107 跨机型同值吻合', E('rcg_table.csv'), '◆', 'rcg;table')
R('ISP-8081', 'WF06', 81, 'RCG', 'RTOS', 'app', APP, '0x805B3C', 16, VA(0x805B3C), PA(0x805B3C),
  '0x1D23BB40', '', 'mov x2,#0x40; ldr x1,RAM; memcpy',
  'RCG 引用点：file 0x805B40 adrp/ldr 槽 0x806088 取 RCG 表 → mov x2,#0x40 → memcpy 到 ctx+0x17E（E16 直证）', E('colortab_checks.txt'), '◆', 'rcg;xref')
R('ISP-8082', 'WF06', 82, 'RCG', 'RTOS', 'data', APP, '0x1E2F8A0', 64, VA(0x1E2F8A0), PA(0x1E2F8A0),
  '0x1E2F8A0', '16×u32', '1310 1328 1335 1413…',
  'E16 旧地址 0x1E2F8A0 的内容是小整数数组（1310,1328,…），不是 RCG 曲线；真表在 0x1E8F8A0', E('rcg_table.csv'), '◆', 'rcg;errata16')
R('ISP-8083', 'WF06', 83, '色彩表', 'RTOS', 'data', APP, '0x1D13800', 0x424, VA(0x1D13800), PA(0x1D13800),
  'PhotoStyle DB', '20×0x424', '49 B 随 style 变',
  'PhotoStyle DB 20×0x424；本轮逐字节 diff：与 style0 不同的只有 49 B（CC0 区 0x02..0x31 + CC2 区 0x400..0x42A），其余 1011 B 全同（E42 复核）', E('colortab_checks.txt'), '◆', 'photostyle;diff')
R('ISP-8084', 'WF06', 84, '色彩表', 'RTOS', 'data', APP, '0x1D13800', 0x40, VA(0x1D13800), PA(0x1D13800),
  'CC0', '12×s16', '-22 -40 -8 / 0…',
  'CC0 12 个有效 s16（A/B/offset 布局）在 +0x02/+0x14/+0x26/+0x2C 各 3 个；逐 style 值见 evidence', E('photostyle_cc.csv'), '◆', 'cc0')
R('ISP-8085', 'WF06', 85, '色彩表', 'RTOS', 'data', APP, '0x1D13800', 0x124, '', '', 'CC2', '9×s16 ×2', 'style0 632 -113 -7…',
  'CC2 矩阵 @+0x400 与 +0x412 各 9×s16（本轮逐 style 直读；两处值相同=固件双写）', E('photostyle_cc.csv'), '◆', 'cc2')

# ============ LTM ============
R('ISP-8090', 'WF06', 90, 'LTM 曲线', 'RTOS', 'app', APP, '0x107AF00', 0x120, VA(0x107AF00), PA(0x107AF00),
  '0x16A48000', '', 'de-knee 257×u16 514B',
  'LTM de-knee 257×u16 表由 Set_Deknee_Table(0x107AF00) CPU 直写 0x16A40000+pipe*0x10000+0x8000+bank*0x400，写前后 hold LSRAMEN bit12', E('addr_formula.txt'), '◆', 'ltm;table;ram')
R('ISP-8091', 'WF06', 91, 'LTM 曲线', 'RTOS', 'app', APP, '0x107B170', 0x120, VA(0x107B170), PA(0x107B170),
  '0x16A49000', '', 'knee 257×u16 514B',
  'LTM knee 表由 Set_Knee_Table(0x107B170) 写 0x16A40000+...+0x9000+bank*0x400，hold LSRAMEN bit13', E('addr_formula.txt'), '◆', 'ltm;table;knee')
R('ISP-8092', 'WF06', 92, 'LTM 曲线', 'RTOS', 'data', 'eep_fix.bin', '0x17D22', 14, '0x1_0F886D22', '0x4_0F886D22',
  'eep+0x17D22', '7×u16', '0 178 203 228',
  'LTM 4/7 节点实际值：0x17D22={0,178,203,228}(+tail 76,25,3)、0x17D30={0,64,192,306,592,788,910}（本轮直读，三份副本 0x17D30/0x17D4C/0x17D68 同值）', E('ltm_eep_nodes.csv'), '◆', 'ltm;eep;nodes')
R('ISP-8093', 'WF06', 93, 'LTM 曲线', 'RTOS', 'data', 'eep_fix.bin', '0x17D76', 6, '0x1_0F886D76', '0x4_0F886D76',
  'eep+0x17D76', '3×u16', '162 / 102 / 4096',
  'LTM 缩放常数 0x17D76=162、0x17D78=102、0x17D7A=4096（12-bit 满量程）；0x17D7A 是 app 唯一 eep 常量 xref(0x805B14)', E('ltm_eep_nodes.csv'), '◆', 'ltm;const')
R('ISP-8094', 'WF06', 94, 'LTM 曲线', 'RTOS', 'data', APP, '', '', '', '', '0x17D22/0x17D30', '', 'app 0 xref',
  '边界：eep 7/4 节点→BLD/CG(12/8 knot) 重采样函数在 app/rtos/postboot 全 0 命中 ⇒ 落点 ○', 'E87/86-ltm-curve', '◆', 'ltm;boundary')
R('ISP-8095', 'WF06', 95, 'LTM 曲线', 'RTOS', 'data', APP, '', '', '', '', 'BLD/CG', '12/8 knot', 'BLD=12 CG=8',
  'LTM 曲线型寄存器：BLD 三段(BLDOF/BLDGA/BLDBD[0..5]) 12 knot、CG(CGOF/CGGA/CGBD[0..3]) 8 knot；每 reg 打包 2×13bit', '443-data/86-ltm-curve', '◇', 'ltm;bld;cg')

# ============ RSZ / TDNR / 链序 ============
R('ISP-8100', 'WF06', 100, 'RSZ', 'RTOS', 'data', 'analysis/443-data/25-isp-registers/registers_clean.csv', '', '', '', '',
  '2035', '子块 IN/OUT/CORE/CUBIC/CONV/BLEND/AKICK', 'IO_RSZ 2035 reg；INCH 18/ch、OUTCH 20/ch、CORE 14/ch、CUBIC 67/ch、CONV 230/ch、BLEND 295、AKICK 15/ch', E('isp_subblocks.csv'), '◆', 'rsz;blocks')
R('ISP-8101', 'WF06', 101, 'RSZ', 'RTOS', 'app', APP, '0x10B3FB4', 12, VA(0x10B3FB4), PA(0x10B3FB4),
  '0x1642xxxx', '', 'ldr/orr #1/str',
  'RSZ 访问器写点实例：ldr w0,[x21,x20] → orr #1 → str（单比特 RMW）', E('addr_formula.txt'), '◆', 'rsz;setter')
R('ISP-8102', 'WF06', 102, 'TDNR', 'RTOS', 'data', 'analysis/443-data/25-isp-registers/registers_clean.csv', '', '', '', '',
  '0x162C0000', '154 reg/unit', 'TDNR base 0x162C0000（E22）；154 reg = 帧缓存 15 + 混合 48 + 其余；app 直接 MMIO 写 0 条', 'E22/E80', '◇', 'tdnr')
R('ISP-8103', 'WF06', 103, 'ISP 链序', 'RTOS', 'app', APP, '', '', '', '', '唯一链序', '', 'SEN→SRO→B2B→B2R→LTM→TDNR→MEM→R2Y→CNR→[IPU]→RSZ→编码（E69）', 'E69/69-chain-order', '◇', 'chain;order')
R('ISP-8104', 'WF06', 104, 'pipe 选择', 'RTOS', 'data', 'analysis/443-data/100-pipe/section.md', '', '', '', '',
  '1PIPE/2PIPE', '', 'pipe 数由 prefab usecase 档决定，只落 SRO→B2B / SEN→TDNR 前段；单 pipe 主链用实例 1', 'E101', '◇', 'pipe;select')

# ============ WF08 拍照链 ============
R('MED-8001', 'WF08', 1, '快门链', 'RTOS', 'app', APP, '', '', '0x1_1D535D60', '0x4_1D535D60',
  'KEY 任务', 'pri44', '', '快门/半按 KEY 任务入口 VA 0x1_1D535D60（pri44）；→AE/AF 锁定→镜头光圈→机械快门', '443-data/05-media §1（旧包转引，本轮未复验任务体）', '◇', 'photo;key;shutter')
R('MED-8002', 'WF08', 2, '拍照处理链', 'RTOS', 'app', APP, '', '', '0x1_1D4ECAE0', '0x4_1D4ECAE0',
  'JPEG 任务', 'pri13', '', 'JPEG 任务入口 0x1_1D4ECAE0(pri13)；SRO0M/B2B0M/B2R0M/R2Y0M/CNOFLM0/IPUM0/RSZMAIN 各 pri23', '443-data/05-media §1', '◇', 'photo;task')
R('MED-8003', 'WF08', 3, 'JPEG 编码', 'RTOS', 'app', APP, '0x21694FE', '', VA(0x21694FE), PA(0x21694FE),
  'CE_JPEG_Encode_Start', '', 'ce_jpeg.c',
  'JPEG 编码 API 字符串 ce_jpeg.c 与 CE_JPEG_Encode_Start 日志锚点（file 0x21694xx）；JPEGC 对象在 RTOS 对象表（非 MMIO 名表）', '443-data/05-media 9.2 §5.4；本轮 app 串扫', '◇', 'photo;jpeg;api')
R('MED-8010', 'WF08', 10, 'RW2 文件', 'USER', 'data', 'P1074777.RW2', '0x00', 8, '', '', 'RW2 头', '', '4949550018000000',
  'RW2 文件级头 = "IIU\\0" + IFD0 偏移 0x18（本轮直读，fix EXIF2-0209 的“文件级头未定位”）', E('photo_checks.txt'), '◆', 'rw2;header')
R('MED-8011', 'WF08', 11, 'RW2 文件', 'USER', 'data', 'P1074777.RW2', '0x18', 2, '', '', 'IFD0 count', '', '59',
  'RW2 IFD0 count=59（本轮解析）；entry46 tag 0x0064 → 私有 sub-IFD 0x684', E('rw2_tags.csv'), '◆', 'rw2;ifd0')
R('MED-8012', 'WF08', 12, 'RW2 文件', 'USER', 'data', 'P1074777.RW2', '0x684', 6, '', '', 'sub-IFD', '', '0x0038/0x0120/0x0121/0x0122/0x0124/0x0125',
  '私有 sub-IFD @0x684 含 6 条（0x0120 CameraIFD、0x0121 Multishot=0、0x0122 文件长 0x1FC4200…）', E('rw2_tags.csv'), '◆', 'rw2;subifd')
R('MED-8013', 'WF08', 13, 'RW2 文件', 'USER', 'data', 'P1074777.RW2', '0x6D2', 2048, '', '', 'CameraIFD', '', 'count=89',
  'CameraIFD @0x6D2（0x800 B 块），count=89；与 app 写出器 0x99AD90 的 89 字段表 tag/type/count 89/89 全同（本轮三方核对）', E('photo_checks.txt'), '◆', 'rw2;cameraifd')
R('MED-8014', 'WF08', 14, 'RW2 文件', 'USER', 'data', 'P1074777.RW2', '0x1800', 466711, '', '', '0x002E JpgFromRaw', '', 'FFD8FFE1…FFD9',
  'RW2 内嵌预览 = IFD0 0x002E JpgFromRaw：file 0x1800、466,711 B 完整 JPEG（本轮直读）', E('photo_checks.txt'), '◆', 'rw2;preview;jpgfromraw')
R('MED-8015', 'WF08', 15, 'RW2 文件', 'USER', 'data', 'P1074777.RW2', '0x73800', 4191744, '', '', '0x0127 JpgFromRaw2', '', 'FFD8FFDB…',
  'RW2 第二个内嵌 JPEG = IFD0 0x0127 JpgFromRaw2：file 0x73800、4,191,744 B（大图/全尺寸预览，本轮直读）', E('photo_checks.txt'), '◆', 'rw2;preview2')
R('MED-8016', 'WF08', 16, 'RW2 文件', 'USER', 'data', 'P1074777.RW2', '', '', '', '', '0x0111/0x0117', '', '本机无此两 tag',
  '边界：本机 RW2 IFD0 无 0x0111/0x0117 条目（有 0x0118），预览由 0x002E/0x0127 承载；固件写预览 tag 的代码未定位', E('photo_checks.txt'), '◆', 'rw2;boundary')
R('MED-8020', 'WF08', 20, 'JPEG 文件', 'USER', 'data', 'P1074903.JPG', '0x02', 4, '', '', 'APP1', '', 'FFE1 "Exif\\0\\0"',
  'JPEG APP1 Exif 段起点 file 0x02（本轮直读）', E('photo_checks.txt'), '◆', 'jpeg;app1')
R('MED-8021', 'WF08', 21, 'JPEG 文件', 'USER', 'data', 'P1074903.JPG', '', '', '', '', 'IFD0', '', '15 条',
  'JPEG IFD0 count=15、ExifIFD 45 条、IFD1 8 条（本轮独立解析；对应 15-真机JPEG 的 IFD0/Exif/IFD1 结构）', E('jpeg_ifd.csv'), '◆', 'jpeg;ifd0')
R('MED-8022', 'WF08', 22, 'JPEG 文件', 'USER', 'data', 'P1074903.JPG', '0x5CA', 29268, '', '', 'MakerNote 0x927C', '', 'Panasonic\\0',
  'MakerNote 实体 file 0x5CA、29,268 B；IFD@+12、197 条 12B 条目（本轮直读，与 450 报告一致）', E('makernote197.csv'), '◆', 'jpeg;makernote')
R('MED-8023', 'WF08', 23, 'JPEG MakerNote', 'USER', 'data', 'P1074903.JPG', '', 24584, '', '', '0x0021', 'type=7 count=24584', '非零 u16=6815/12292',
  'MakerNote 0x0021 数组 24,584 B：u16 范围 [0,65535]、12292 个 u16 中 6815 非零（AF 私有数组候选；结构未解）', E('photo_checks.txt'), '◆', 'makernote;0021')
R('MED-8024', 'WF08', 24, 'JPEG MakerNote', 'USER', 'data', 'P1074903.JPG', '', 26888, '', '', '数据区', '', '47 条越界/26,890 B',
  'MakerNote 账：8 B 头 + 197×12 B 条目 + 数据区 26,888 B（=29,268−2,380）；47 条越界 size 合计 26,890、覆盖 26,890 唯一字节 ⇒ 比数据区多 2 B（尾对齐口径 ○）', E('photo_checks.txt'), '◆', 'makernote;layout')
R('MED-8025', 'WF08', 25, 'JPEG 缩略图', 'USER', 'data', 'P1074903.JPG', '0x7E00', 5421, '', '', 'IFD1 0x0201/0x0202', '', '160×120',
  'JPEG IFD1 缩略图：file 0x7E00、5,421 B、SOF0=160×120（本轮解析；thumb_P1074903.jpg 同长）', E('photo_checks.txt'), '◆', 'jpeg;thumbnail')
R('MED-8030', 'WF08', 30, 'CameraIFD 89', 'USER', 'data', 'P1074777.RW2', '0x6D2', 2048, '', '', '89 字段', '', '89/89 writer 对齐',
  '89 字段与 app 写出器逐项对齐：tag 89/89、type 89/89、count 89/89（本轮用 09n writer CSV 与 RW2 实体独立核对）', E('photo_checks.txt'), '◆', 'cameraifd;89')
R('MED-8031', 'WF08', 31, 'CameraIFD 89', 'USER', 'data', 'P1074777.RW2', '', '', '', '', '语义覆盖', '', '47/89 定性',
  '89 字段语义：19 个 ExifTool 有名 + 28 语义候选 = 47/89；41 个仍无名（○）', '443-data/92-cif-tags §①；本轮复算 writer 对齐', '◇', 'cameraifd;semantics')
R('MED-8032', 'WF08', 32, 'CameraIFD 89', 'USER', 'data', 'P1074777.RW2', '', '', '', '', '私有类型码', '0x101/0x102', '1B/4B',
  'CameraIFD 私有类型码 0x101=1 B、0x102=4 B（app helper 0x11D3CF580；文件侧解出同尺寸）', '443-data/39-cameraifd §①；本轮 photo_checks', '◆', 'cameraifd;types')
R('MED-8040', 'WF08', 40, 'EXIF 模板', 'RTOS', 'data', '07_postboot1_r.bin', '0x315DA0', 0x249E, '0x1_1F0C0DA0', '0x4_1F0C0DA0',
  'JPEG+EXIF 模板', '9374 B', 'FFD8FFE1 1350 Exif…',
  'postboot1 静态 JPEG+EXIF 模板 file 0x315DA0、0x249E B；TIFF 头 @0x315DAC（II*\\0，IFD0 off 8）', E('exif_template.csv'), '◆', 'exif;template')
R('MED-8041', 'WF08', 41, 'EXIF 模板', 'RTOS', 'data', '07_postboot1_r.bin', '0x315DB6', 120, '0x1_1F0C0DB6', '0x4_1F0C0DB6',
  'IFD0', '10 条', 'Panasonic/PHOTOfunSTUDIO/2013:02:26',
  '模板 IFD0 10 条（Make=Panasonic、Model=PHOTOfunSTUDIO、Software=2.01L013、DateTime 2013:02:26）⇒ 构建期占位头，不是产品真头', E('exif_template.csv'), '◆', 'exif;template;ifd0')
R('MED-8042', 'WF08', 42, 'EXIF 模板', 'RTOS', 'data', '07_postboot1_r.bin', '0x315FA8', 0x114C, '0x1_1F0C0FA8', '0x4_1F0C0FA8',
  '模板缩略图', '4428 B', '160×120',
  '模板 IFD1 缩略图 @0x315FA8、0x114C=4,428 B、SOF0=160×120（与模板 A002/A003=160/120 自洽）', E('photo_checks.txt'), '◆', 'exif;thumbnail')
R('MED-8043', 'WF08', 43, 'EXIF 模板', 'RTOS', 'data', '07_postboot1_r.bin', '0x8A670', 20, '0x1_1EE40670', '0x4_1EE40670',
  'get_template_ptr', '', 'adrp/ldr/ret',
  '模板 getter @file 0x8A670：literal 0x8A680=0x1_1F0CBDA0 → VA 0x1_1EE40670（基址 0x1_1EDB6000 自洽）', '443-data/05-media 9.3 §③⑤', '◇', 'exif;getter')
R('MED-8044', 'WF08', 44, 'EXIF 动态', 'RTOS', 'app', APP, '', '', '', '', 'IFD0 动态写者', '', '未定位',
  '边界：标准 still JPEG 的 IFD0 动态填充函数未单点确认（app 无 II*\\0 静态模板；makeJpegHeader 仅是 RTTI 名）', '05-media 9.3 §⑦；本轮 app 串扫', '○', 'exif;open')
R('MED-8050', 'WF08', 50, 'DNG 负结果', 'RTOS', 'app', APP, '', '', '', '', 'DNG', '', '0 命中',
  'DNG 负结果：app 内 DNGVersion/OpcodeList/DefaultCrop/ColorMatrix/AsShotNeutral/Adobe 全 0；仅 raw_compress=4→prefab 0x18 休眠分支', 'E106/105-dng-res', '◆', 'dng;negative')
R('MED-8051', 'WF08', 51, 'DNG 负结果', 'RTOS', 'app', APP, '0xD81174', '', VA(0xD81174), PA(0xD81174),
  'prefab', '', 'cmp w0,#4; csel 0x18/0x19',
  'raw_compress=4 时 prefab=0x18（DNG 布局分支）否则 0x19；S5M2X 无 DNG 写出链路', 'E106/05-media 9.3', '◇', 'dng;prefab')
R('MED-8052', 'WF08', 52, '文件命名', 'RTOS', 'app', APP, '0x1D01A74', '', VA(0x1D01A74), PA(0x1D01A74),
  'DCIM 模板', '', '%c:\\DCIM\\%03d_PANA\\P%03d%04d.DAT',
  'app 内 DCIM 路径模板仅用于调试日志（.DAT/.CSV/.log/BE.CSV），不是 still 文件命名；.JPG/.RW2 扩展名字面量 0 命中 ⇒ 文件命名在其它组件/运行期', E('photo_checks.txt'), '◆', 'naming;boundary')
R('MED-8053', 'WF08', 53, '拍照内存池', 'RTOS', 'app', APP, '0x20B5E69', '', VA(0x20B5E69), PA(0x20B5E69),
  'eSMU_ATR_*', '', 'RAW_RCM/RAW_DNG/JPG/SUB_RAW/SUB_JPG/HRSWORK/HLGWORK',
  '拍照/视频工作内存属性枚举 eSMU_ATR_{RAW_GRP,RAW,RAW_WBM,JPG_GRP,JPG,SUB_RAW,SUB_JPG,HRSWORK,HLGWORK}（app 串 0x20B5E69 起）', E('photo_checks.txt'), '◇', 'photo;memory')

# ---------------- 写 rows.csv ----------------
FIELDS = ['rid', 'workflow', 'stage_seq', 'stage', 'lane', 'layer', 'component', 'file_offset', 'length',
          'va', 'pa', 'register', 'bits', 'value', 'meaning', 'evidence', 'confidence', 'tags']
with open(os.path.join(OUT, 'rows.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=FIELDS)
    w.writeheader()
    for r in rows:
        w.writerow(r)

# ---------------- relations.csv ----------------
rel = []
def RL(rid, subject, writer, reader, condition, evidence, conf):
    rel.append(dict(rid=rid, subject=subject, writer=writer, reader=reader,
                    condition=condition, evidence=evidence, confidence=conf))

RL('REL-0001', 'B2B MMIO 块', 'dump 地址式 file 0xE14B18（ubfiz unit<<15+0x200<<12）', 'B2B 966 名表 38 子块', 'unit ∈ {0,1}', E('isp_b2b_ledger.csv'), '◆')
RL('REL-0002', 'B2BTOP.SR', 'file 0x107EF7C str；x1=(unit+0x40)<<15', 'B2B 核启动/停止', '上电初始化', '443-data/119-b2b-mask2 APP.new.0x0', '◆')
RL('REL-0003', 'PWCH[0..3]+0x10', 'file 0x107F004 loop w5=0..3 str #1', 'PWCH 触发', '每通道一次', '443-data/119-b2b-mask2 APP.PWCH.trig', '◆')
RL('REL-0004', 'PRCH[0..6]+0x04', 'file 0x107F080 loop w0=0..6 str #3', 'PRCH 触发', '常量 3', '443-data/119-b2b-mask2 APP.PRCH.trig', '◆')
RL('REL-0005', 'B2R 块', 'dump 地址式 file 0xE352B4 + 字面量 0xE355A0=0x16220000', 'B2R 176 reg/16 组', 'pipe<<12', E('addr_formula.txt'), '◆')
RL('REL-0006', 'LTM 块', 'dump 地址式 file 0xE764E0 ubfiz pipe<<13', 'LTM 217 reg/pipe', 'pipe∈{0,1}', E('addr_formula.txt'), '◆')
RL('REL-0007', 'LTM 表 RAM(de-knee)', 'Set_Deknee_Table file 0x107AF00（514B strh/memcpy）', 'LTM 硬件 de-knee 257×u16', 'hold LSRAMEN bit12', E('addr_formula.txt'), '◆')
RL('REL-0008', 'LTM 表 RAM(knee)', 'Set_Knee_Table file 0x107B170', 'LTM 硬件 knee 257×u16', 'hold LSRAMEN bit13', E('addr_formula.txt'), '◆')
RL('REL-0009', 'R2Y RAMAEN', 'file 0x109CB6C str w2,[x0,#0x1058]（bfxil bit0）', 'R2Y 输出 RAM 访问使能', 'pipe<<19+0x8000', E('addr_formula.txt'), '◆')
RL('REL-0010', 'R2Y TDL/3D LUT RAM', 'loader file 0x10AD550（ldrh/strh 循环）', 'TDL 曲线表 +0x6A000/6A400/6A800', 'pipe<<19', E('addr_formula.txt'), '◆')
RL('REL-0011', 'RSZ 寄存器', '访问器 file 0x10B3FB4 ldr/orr#1/str', 'RSZ 子块控制位', 'ch*0x100+子块偏移', E('addr_formula.txt'), '◆')
RL('REL-0012', 'CNR OTF_CSPR', 'IM_CNR_OTF_Ctrl_C file 0x1052640（34 str）', 'CNR OTF 通道参数 0x16405000..0x164051D4', '由 pq 工作项块类型选 OTF/OFL', 'addr_formula.txt；E76/E82', '◆')
RL('REL-0013', 'CNR OFL_REG', 'IM_CNR_OFL_Ctrl file 0x1051940', 'CNR OFL 通道 +0x80..0xF0', '同上', E('addr_formula.txt'), '◆')
RL('REL-0014', 'MCK 寄存器', '0x823DF0（Q31 双路插值，4 张静态表）', 'R2Y MCK 600 reg（24 bank）', 'ctx[0x1ce]&0xff 选 style；w7/w5 插值权重', 'addr_formula.txt；118-mc-src', '◆')
RL('REL-0015', 'GMAL X/Y/R', '0x81D6F0 49 节点 → IQ 块 → 0x81C6B0 apply', 'GMAL 0x16302400/480/500', 'GMCTL 控制；R 斜率恒 0', '66-gm-gamma §4.2', '◆')
RL('REL-0016', 'GM gamma 记录', '0x811D2C 逐点复制 rec X/Y 到 ctx+0x2E14/+0x2E76', 'GM 曲线 49 节点', 'desc→rec；VLog=rec109/HLG=rec0', '66-gm-gamma §4.2', '◆')
RL('REL-0017', 'PhotoStyle CC0/CC2', 'R2Y selector 0x1D259F98/0x1D259FD0 读 DB+0x00/+0x400', 'CC0/CC2 寄存器组', 'style base+mul id,0x424', '21-color-tables CT-004/006', '◇')
RL('REL-0018', 'RCG 曲线', 'file 0x805B40 adrp/ldr 槽 0x806088 → memcpy 0x40 B', 'ctx+0x17E（RQ 曲线）', '固定一次', E('colortab_checks.txt'), '◆')
RL('REL-0019', 'CNR 参数窗', 'pq_cnr reader 0x1_1D237C10（eep 基址+0x16000 页）', 'CNR 0x16400000 块（经 setter）', 'ctx[9] 选普通 0xC800/VLog 0xD800；ctx[0xA74] 选模式表', 'E60/E65/E76/E82', '◇')
RL('REL-0020', '3DNR 三套参数', 'builder 0x1_1D22D6A0 + #2 0x1_1D230BA0（每帧 0x1D239CA4 调用）', 'TDNR 0x162C0000 参数块', 'ctx[9]=VLog→0xFD60；ctx[0xA]=HLG→0x10D20；否则 0xEB40', 'E52/E65/54-dnr-trigger', '◆')
RL('REL-0021', 'WNR 参数', 'builder file 0x7FABA0（builder#2）', 'B2B ELF 子块 227 reg', 'VLog key 0x127A0/因子 0x1282C；普通 0x11CE2', 'E73/E77', '◇')
RL('REL-0022', 'YSPR', 'eep 0x12BA0 表（V2.7 使能=0）', 'CNR OFL_CSPR[0] 0x16406D00/04', 'V2.7 全关', 'E65/E43 + 本轮直读', '◆')
RL('REL-0023', 'CNR 固定记录', 'eep 0xE6B6/0xD6B6 52 halfword', 'CNR 边缘曲线/固定系数寄存器', '经 reader→setter', 'E76/E82 + 本轮直读', '◇')
RL('REL-0024', 'RW2 文件', 'still 拍照路径（RTOS 组文件→IPCU→Linux dfs）', 'P1074777.RW2：IIU\\0@0 + IFD0@0x18 + CameraIFD@0x6D2', 'RAW 拍照', '05-media §1 + 本轮直读', '◆')
RL('REL-0025', 'RW2 内嵌预览', '拍照路径 JPEG 编码器（JPEGC）', 'IFD0 0x002E JpgFromRaw@0x1800(466711B)', 'RAW 拍照', E('photo_checks.txt'), '◆')
RL('REL-0026', 'CameraIFD 89 字段', 'app 写出器 0x99AD90（add_field×89）', 'RW2 CameraIFD@0x6D2', 'RAW 拍照（每帧）', '39-cameraifd + 本轮 89/89 核对', '◆')
RL('REL-0027', 'JPEG MakerNote', 'JPEG 头构造（动态写者未定位）', 'P1074903.JPG MakerNote@0x5CA', 'JPEG 拍照', E('photo_checks.txt'), '◇')
RL('REL-0028', 'JPEG 缩略图', 'JPEG 编码器（缩略图 YC→RSZ→CE_JPEG_Encode）', 'IFD1 0x0201/0x0202 → file 0x7E00(160×120)', 'JPEG 拍照', '05-media 9.3 §⑥ + 本轮直读', '◆')
RL('REL-0029', 'EXIF 模板', 'postboot1 模板 getter 0x8A670 → 0x94410 memcpy 到 ctx+0x3B78', '标准 still JPEG 头（候选）', '产品路径是否使用未 trace', '05-media 9.3 §③⑤', '◇')
RL('REL-0030', 'DNG 分支', 'raw_compress==4 → prefab 0x18 @0xD81174', 'DNG 布局（休眠）', 'S5M2X 实际不写 DNG', 'E106/05-media 9.3', '◇')
RL('REL-0031', 'B2B 966 名表', 'dump 单元函数 ldr w5,[x20,#off]（值缓冲由 RTOS 填）', 'iefw printf 日志', '诊断路径', '84-b2b-bits §3.1', '◆')
RL('REL-0032', 'B2B 写者', 'app 直写 13 偏移 + 103 的 23 STORE/234 FIELD', 'B2B 0x16200000 块', '上电/模式切换', '103/119；E104/E119', '◆')

with open(os.path.join(OUT, 'relations.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.DictWriter(f, fieldnames=['rid', 'subject', 'writer', 'reader', 'condition', 'evidence', 'confidence'])
    w.writeheader(); w.writerows(rel)

# ---------------- graph.json ----------------
wf06_nodes = [
    ('wf06-01', 'HW', 1, 'SEN/SRO 输出', 'RAW12/14 帧', '0x16000000 前端', 'hw', ['ISP-8001']),
    ('wf06-02', 'RTOS', 2, 'B2B 0x16200000', 'unit*0x8000；966 reg/38 子块', '0x16200000', 'fw', ['ISP-8001', 'ISP-8020', 'ISP-8022']),
    ('wf06-03', 'RTOS', 3, 'B2R 0x16220000', 'pipe*0x1000；176 reg', '0x16220000', 'fw', ['ISP-8003']),
    ('wf06-04', 'RTOS', 4, 'LTM 0x16240000', 'RBK/MAP/LTM；217 reg；表 RAM 0x16A40000', '0x16240000', 'fw', ['ISP-8004', 'ISP-8090', 'ISP-8092']),
    ('wf06-05', 'RTOS', 5, 'TDNR 0x162C0000', '154 reg；三套 eep 参数', '0x162C0000', 'fw', ['ISP-8070', 'ISP-8102']),
    ('wf06-06', 'RTOS', 6, 'R2Y 0x16300000', '1439 reg/27 组；MC/GM/CC0/CC2/EG', '0x16300000', 'fw', ['ISP-8040', 'ISP-8042', 'ISP-8046']),
    ('wf06-07', 'RTOS', 7, 'CNR 0x16400000', '2124 reg；OTF/OFL setter', '0x16400000', 'fw', ['ISP-8008', 'ISP-8060', 'REL-0012']),
    ('wf06-08', 'RTOS', 8, 'IPU（可选）', 'DROP_IPU 决定；DCE 由 RTOS 配', '未定位 MMIO', 'fw', ['ISP-8103']),
    ('wf06-09', 'RTOS', 9, 'RSZ 0x16420000', '2035 reg；缩放/裁剪', '0x16420000', 'fw', ['ISP-8100']),
    ('wf06-10', 'RTOS', 10, 'JPEGC/编码', 'JPEG/HEVC/AVC', 'RTOS 对象表', 'fw', ['MED-8003']),
    ('wf06-11', 'RTOS', 11, 'eep_fix 参数区', 'CNR/3DNR/WNR/YSPR/R2Y/LTM', '0xC800–0x17E00', 'data', ['ISP-8060', 'ISP-8074', 'ISP-8075']),
    ('wf06-12', 'RTOS', 12, 'PhotoStyle DB', '20×0x424；CC0/CC2/MC 表', '0x1D13800', 'data', ['ISP-8083', 'ISP-8084', 'ISP-8085']),
    ('wf06-13', 'RTOS', 13, '3D LUT/TDL RAM', '0x16B00000；曲线 3×257 u16', '0x16B00000', 'data', ['ISP-8011', 'REL-0010']),
    ('wf06-14', 'RTOS', 14, 'RCG 表', '0x1E8F8A0 64B；风格无关', '0x1E8F8A0', 'data', ['ISP-8080', 'ISP-8081']),
]
wf06_edges = [('wf06-01', 'wf06-02', 'SRO→B2B'), ('wf06-02', 'wf06-03', 'B2B→B2R'), ('wf06-03', 'wf06-04', 'B2R→LTM'),
              ('wf06-04', 'wf06-05', 'LTM→TDNR'), ('wf06-05', 'wf06-06', 'MEM→R2Y'), ('wf06-06', 'wf06-07', 'R2Y→CNR'),
              ('wf06-07', 'wf06-08', 'CNR→[IPU]'), ('wf06-08', 'wf06-09', '[IPU]→RSZ'), ('wf06-09', 'wf06-10', 'RSZ→编码'),
              ('wf06-11', 'wf06-07', 'CNR 参数'), ('wf06-11', 'wf06-05', '3DNR 参数'), ('wf06-11', 'wf06-04', 'LTM 节点'),
              ('wf06-12', 'wf06-06', 'CC0/CC2/MC'), ('wf06-13', 'wf06-06', 'TDL'), ('wf06-14', 'wf06-06', 'RCG')]
wf08_nodes = [
    ('wf08-01', 'USER', 1, '快门键', 'KEY 任务 0x1_1D535D60 pri44', '—', 'human', ['MED-8001']),
    ('wf08-02', 'RTOS', 2, 'AE/AF/光圈/快门', 'AE-AF 锁定→镜头→机械快门', '—', 'fw', ['MED-8001']),
    ('wf08-03', 'HW', 3, 'SEN 24.5MP 读出', 'SHR/SVR；mode 0/1', '0x16000000', 'hw', ['MED-8002']),
    ('wf08-04', 'RTOS', 4, 'ISP 链', 'B2B→B2R→R2Y→CNR→IPU→RSZ', '0x16200000..', 'fw', ['ISP-8103']),
    ('wf08-05', 'RTOS', 5, 'RAW worker', 'raw_compress 0→RCM/pana8；4→prefab0x18(DNG 休眠)', '0xD81174', 'fw', ['MED-8051']),
    ('wf08-06', 'RTOS', 6, 'JPEG 编码', 'CE_JPEG_Encode；主图+预览+缩略图', 'ce_jpeg.c', 'fw', ['MED-8003']),
    ('wf08-07', 'RTOS', 7, 'EXIF/MakerNote/CameraIFD', '模板+写出器 0x99AD90+197 MN', '0x315DA0/0x99AD90', 'data', ['MED-8022', 'MED-8030', 'MED-8040']),
    ('wf08-08', 'RTOS', 8, '组文件/IPCU', '元数据→文件块', 'IPCU', 'fw', ['REL-0024']),
    ('wf08-09', 'LINUX', 9, 'DFS/sdd.ko', '组文件→exFAT', '—', 'fw', ['MED-8052']),
    ('wf08-10', 'STORAGE', 10, 'SD/SSD 文件', 'P1074777.RW2 / P1074903.JPG', '—', 'data', ['MED-8010', 'MED-8020', 'MED-8014']),
]
wf08_edges = [('wf08-01', 'wf08-02', '按键'), ('wf08-02', 'wf08-03', '曝光/读出'), ('wf08-03', 'wf08-04', '帧'),
              ('wf08-04', 'wf08-05', 'YUV/RAW'), ('wf08-04', 'wf08-06', 'YC'), ('wf08-05', 'wf08-07', 'raw 元数据'),
              ('wf08-06', 'wf08-07', 'EXIF/缩略图'), ('wf08-05', 'wf08-08', 'RAW 文件'), ('wf08-06', 'wf08-08', 'JPEG 文件'),
              ('wf08-07', 'wf08-08', '头/元数据'), ('wf08-08', 'wf08-09', 'IPCU→dfs'), ('wf08-09', 'wf08-10', '写卡')]
graph = []
for wf, title, summary, nodes, edges in [
    ('WF06', 'ISP 与色彩管线', '传感器读出→B2B/B2R/LTM/TDNR→R2Y（MC/GM/CC0/CC2）→CNR→IPU→RSZ→编码；eep/PhotoStyle/RCG 为参数源',
     wf06_nodes, wf06_edges),
    ('WF08', '拍照（快门→RAW/JPEG/RW2 文件）', '快门事件→传感器读出→ISP→RAW worker/JPEG 编码→EXIF/MakerNote/CameraIFD→组文件→dfs→SD',
     wf08_nodes, wf08_edges)]:
    graph.append(dict(workflow=wf, title=title, summary=summary,
                      lanes=['HOST', 'HW', 'RTOS', 'LINUX', 'USER', 'STORAGE'],
                      nodes=[dict(id=n[0], lane=n[1], seq=n[2], label=n[3], sub=n[4], addr=n[5], kind=n[6], rows=n[7]) for n in nodes],
                      edges=[dict(**{'from': a, 'to': b, 'label': c}) for a, b, c in edges]))
with open(os.path.join(OUT, 'graph.json'), 'w', encoding='utf-8') as f:
    json.dump(graph, f, ensure_ascii=False, indent=1)

# ---------------- SHA256SUMS ----------------
lines = []
for name in sorted(os.listdir(EV)):
    p = os.path.join(EV, name)
    if os.path.isfile(p) and name != 'SHA256SUMS.txt':
        lines.append('%s  %s' % (hashlib.sha256(open(p, 'rb').read()).hexdigest(), name))
open(os.path.join(EV, 'SHA256SUMS.txt'), 'w', encoding='utf-8').write('\n'.join(lines) + '\n')

print('rows=%d' % len(rows))
from collections import Counter
print('confidence:', Counter(r['confidence'] for r in rows))
print('workflow:', Counter(r['workflow'] for r in rows))
print('relations=%d' % len(rel))
print('evidence files=%d' % len(lines))
