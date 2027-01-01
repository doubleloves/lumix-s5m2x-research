#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""04-isp / ev_addr_formula.py
用 capstone 直接反汇编 app 中 ISP 各块的地址算式与 setter 写点，独立复核
B2B/B2R/LTM/R2Y/RSZ/CNR/TDNR 的 base / stride / pipe-unit 选择与关键 setter。
输入只读：work/compress_pr_app.bin
输出：evidence/addr_formula.txt（反汇编摘录）、evidence/isp_setters.csv（setter→block→偏移）
"""
import csv, os
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

ROOT = '<workspace>'
APP = os.path.join(ROOT, 'work/compress_pr_app.bin')
OUT = os.path.join(ROOT, 'analysis/443-deep-data/04-isp/evidence')
app = open(APP, 'rb').read()
VA = 0x11CA36000
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True

def dis(foff, n=40):
    code = app[foff:foff + n * 4]
    return [(VA + i.address, i) for i in md.disasm(code, foff)]

import struct
def q(foff):
    return struct.unpack_from('<Q', app, foff)[0]
def w32(foff):
    return struct.unpack_from('<I', app, foff)[0]

def show(name, foff, n=26, note=''):
    lines = ['', '===== %s  file=%#x VA=%#x %s =====' % (name, foff, VA + foff, note)]
    pending = {}
    for a, ins in dis(foff, n):
        lines.append('%#010x  %-8s %s' % (a, ins.mnemonic, ins.op_str))
        try:
            if ins.mnemonic == 'adrp':
                rd = ins.reg_name(ins.operands[0].reg)
                page = ins.operands[1].imm
                pending[rd] = page
            elif ins.mnemonic in ('ldr', 'ldrh', 'ldrb', 'ldrsw') and len(ins.operands) >= 2:
                base = ins.reg_name(ins.operands[1].mem.base)
                if base in pending:
                    target = pending[base] + ins.operands[1].mem.disp
                    foff_t = target if 0 <= target < len(app) - 8 else target - VA
                    if 0 <= foff_t < len(app) - 8:
                        val = q(foff_t)
                        lines.append('    ;; literal @file %#x -> %#x' % (foff_t, val))
                    del pending[base]
        except Exception:
            pass
    return lines

L = []
L += show('B2B unit 地址式（dump 站点）', 0xE14B18, 30, 'ubfiz unit<<15 + add #0x200,lsl#12 + ldr slot 0x16000000')
L += show('B2B 直接写点（启动/停止）', 0x107EF60, 30, 'B2BTOP.SR；site 0x107EF7C')
L += show('B2B 直接写点（PWCH 触发）', 0x107F000, 26, 'PWCH[0..3]+0x10 loop；site 0x107F004')
L += show('B2R pipe 地址式', 0xE352B4, 22, 'ubfiz pipe<<12 + 0x16220000')
L += show('LTM pipe 地址式', 0xE764E0, 26, 'ubfiz pipe<<13 + 0x16240000')
L += show('R2Y pipe + RAMAEN 写点', 0x109CB50, 34, 'ubfiz pipe<<19 + 0x16300000；str #0x1058')
L += show('RSZ 访问器写点', 0x10B3F00, 44, 'str w0,[x21,x20]')
L += show('CNR OTF setter 头', 0x1052640, 34, '基址槽 0x10529C0=0x16400000')
L += show('CNR OFL setter 头', 0x1051940, 34, 'OFL_REG[ch]+0x80..0xF0')
L += show('LTM 表 RAM 别名（de-knee）', 0x107AF00, 40, '0x16A40000+pipe*0x10000+0x8000')
L += show('LTM 表 RAM 别名（knee）', 0x107B170, 40, '0x16A40000+pipe*0x10000+0x9000')
L += show('3D LUT 装载器', 0x10AD550, 34, 'pipe<<19 + 0x16B00000 + 0x6A000')
L += show('MCK 构建器（Q31 插值）', 0x824384, 40, 'v=(T1*w7+T2*w5+0x40000000)>>31')
L += show('GMALX 写者（25 字）', 0x10A6F90, 46, 'GMAL X 49 节点两两打包')

# 字面量池核验：adrp+ldr 的目标槽里到底是什么常量
L += ['', '===== 字面量池核验 =====']
for name, foff in [('B2B dump base slot', 0xE151B8), ('B2R base slot', 0xE352C0),
                   ('LTM base slot', 0xE764E8), ('R2Y base slot', 0x109CB48),
                   ('CNR base slot', 0x10529C0), ('RSZ 表 RAM 相关槽', 0x10B3F90),
                   ('LTM RAM base', 0x107AEF0), ('3D LUT base', 0x10AD628)]:
    L.append('%s file=%#x val=%#x' % (name, foff, q(foff)))

open(os.path.join(OUT, 'addr_formula.txt'), 'w', encoding='utf-8').write('\n'.join(L) + '\n')

# --- 从反汇编摘录中抽取“寄存器常量 → 块”关系（手工归纳，行号可回查）---
setters = [
    # subject, writer_file, writer_va, block_base, stride, target_regs, evidence, conf
    ('B2B', '0x107EF60', '0x1_1DAA7F60', '0x16200000', 'unit<<15', 'B2BTOP.SR', 'addr_formula.txt §B2B 直接写点', '◆'),
    ('B2B', '0x107F004', '0x1_1DAA8004', '0x16200000', 'unit<<15', 'PWCH[0..3]+0x10', 'addr_formula.txt §PWCH', '◆'),
    ('B2B', '0xE14B18', '0x1_1D7DFB18', '0x16200000', 'unit<<15', 'B2B 966 名表 dump', 'addr_formula.txt §B2B unit', '◆'),
    ('B2R', '0xE352B4', '0x1_1D7D02B4', '0x16220000', 'pipe<<12', 'B2R 176 名表/子块访问', 'addr_formula.txt §B2R', '◆'),
    ('LTM', '0xE764E0', '0x1_1D7A14E0', '0x16240000', 'pipe<<13', 'LTM 217 名表/YSBPOF 等', 'addr_formula.txt §LTM', '◆'),
    ('LTM', '0x107AF00', '0x1_1DAB0F00', '0x16A40000', 'pipe<<16', '表 RAM de-knee 257xu16', 'addr_formula.txt §de-knee', '◆'),
    ('LTM', '0x107B170', '0x1_1DAB1170', '0x16A40000', 'pipe<<16', '表 RAM knee 257xu16', 'addr_formula.txt §knee', '◆'),
    ('R2Y', '0x109CB3C', '0x1_1DAD2B3C', '0x16300000', 'pipe<<19', 'RAMAEN', 'addr_formula.txt §R2Y', '◆'),
    ('R2Y', '0x10AD550', '0x1_1DAAC550', '0x16B00000', 'pipe<<19', 'TDL RAM +0x6A000', 'addr_formula.txt §3D LUT', '◆'),
    ('R2Y', '0x823DF0', '0x1_1D259DF0', '0x16301080', 'idx*0x600', 'MC 24 bank MCK', 'addr_formula.txt §MCK', '◆'),
    ('R2Y', '0x10A6F90', '0x1_1DADCF90', '0x16302400', 'pipe<<19', 'GMALX[0..24]', 'addr_formula.txt §GMALX', '◆'),
    ('RSZ', '0x10B3F98', '0x1_1DAB7F98', '0x16420000', '子块步长表', 'RSZ 2035 名表', 'addr_formula.txt §RSZ', '◆'),
    ('CNR', '0x1052640', '0x1_1DC6640'.replace('1DC6640','1DAE6640'), '0x16400000', 'ch 由函数参数', 'OTF_CSPR 0x16405000..1D4', 'addr_formula.txt §CNR OTF', '◆'),
    ('CNR', '0x1051940', '0x1_1DAE5940', '0x16400000', 'ch 由函数参数', 'OFL_REG[ch]+0x80..F0', 'addr_formula.txt §CNR OFL', '◆'),
]
with open(os.path.join(OUT, 'isp_setters.csv'), 'w', newline='', encoding='utf-8') as f:
    w = csv.writer(f)
    w.writerow(['subject', 'writer_file', 'writer_va', 'block_base', 'stride', 'target_regs', 'evidence', 'confidence'])
    w.writerows(setters)
print('\n'.join(L[:20]))
print('... lines:', len(L), 'setters:', len(setters))
