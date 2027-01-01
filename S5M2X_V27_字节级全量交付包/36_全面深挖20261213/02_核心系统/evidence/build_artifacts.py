#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""443-deep-data/02-core 产物生成器：rows.csv / relations.csv / graph.json。

数据来源：同目录 evidence/ 下的原始提取 CSV（由 build_evidence.py 生成，可复跑）。
本脚本只读 evidence/ 与仓库内只读工件，输出三个交付文件；不含任何密钥/序列号/公网地址。
列定义严格遵循 analysis/443-S5M2X_V27_交付包/05_数据/schema.md §2（18 列）。
"""
import csv
import json
import os
import struct

HERE = os.path.dirname(os.path.abspath(__file__))
EV = HERE
CORE = os.path.dirname(HERE)
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..', '..'))

APP_BASE = 0x1_1CA36000
RTOS_BASE = 0x1_0F926000
L1_BASE = 0x081FF800
PA = 0x3_00000000


def u32(b, o):
    return struct.unpack_from('<I', b, o)[0]


def u64(b, o):
    return struct.unpack_from('<Q', b, o)[0]


def load_csv(name):
    with open(os.path.join(EV, name), encoding='utf-8') as f:
        return list(csv.DictReader(f))


def rd(rel):
    with open(os.path.join(ROOT, rel), 'rb') as f:
        return f.read()


ROWS = []
REL = []
_seen = set()


def R(rid, wf, seq, stage, lane, layer, comp, *args):
    # 允许 off,ln,va,pa,reg,bits,value,meaning,ev,conf,tags = 11 个位置参数；
    # 若多给 1 个（常见于 meaning 重复），自动合并到 meaning。
    if len(args) == 11:
        fields = list(args)
    elif len(args) == 12:
        fields = list(args[:7]) + [args[7] + '；' + args[8]] + list(args[9:])
    else:
        raise TypeError('R(%s) got %d optional args' % (rid, len(args)))
    assert rid not in _seen, rid
    _seen.add(rid)
    ROWS.append([rid, wf, seq, stage, lane, layer, comp] + fields)


def RELROW(rid, subject, writer, reader, condition, ev, conf='◆'):
    REL.append([rid, subject, writer, reader, condition, ev, conf])


# ------------------------------------------------------------------ 读证据
t1 = load_csv('loader1_t1_table.csv')
t2 = load_csv('loader1_t2_table.csv')
intid = load_csv('rtos_intid_table.csv')
bt = load_csv('rtos_b_tasks.csv')
svc = load_csv('rtos_svc_sites.csv')
svctab = load_csv('rtos_svc_table.csv')
res = load_csv('rtos_resources.csv')
clockr = load_csv('rtos_clock_reads.csv')
noc = load_csv('rtos_noc_init.csv')
pmu = load_csv('app_pmu_callers.csv')
sc = load_csv('dtb_shared_commem.csv')
ipcu_callers = load_csv('app_ipcu_callers.csv')

T1_CCU = [r for r in t1 if 0xD152000 <= int(r['addr'], 16) < 0xD155000]
T1_PMU = [r for r in t1 if 0xDFFE000 <= int(r['addr'], 16) < 0xE000000]
T2_MISC = [r for r in t2 if 0xD150000 <= int(r['addr'], 16) < 0xD152000]
T2_PMU = [r for r in t2 if 0xDFF0000 <= int(r['addr'], 16) < 0xE000000]

# ------------------------------------------------------------------ WF03 内存/地址空间
R('HW-9001', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xC64', '0x48', '0x08200464', '0x08200464', '', '', 'T2 描述块写入函数',
  'loader1 在 eret 前写 9 个 8 B 字段到 PA 0x4_AC000000（IPC 共享内存描述块，72 B）',
  'evidence/loader1_ipc_t2_disasm.txt；R443 §3.4 T2', '◆', 'ipc;sharedmem;loader1')
R('HW-9002', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xC94-0xCA0', '8', '0x08200494', '0x08200494', 'PA+0x00', '[63:0]', '4',
  'T2[+0x00]=4（描述块版本/头）；消费者未定位，Linux ipcufs 不读该字段',
  'evidence/loader1_ipc_t2_disasm.txt', '◆', 'ipc;sharedmem;version')
R('HW-9003', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xCA4-0xCAC', '8', '0x082004A4', '0x082004A4', 'PA+0x08', '[63:0]', '0x4_AC100000',
  'T2[+0x08]=IPC buf 地址；DTB /shared_commem buf-addr 属性指向该字段地址',
  'evidence/loader1_ipc_t2_disasm.txt；evidence/dtb_shared_commem.csv', '◆', 'ipc;sharedmem')
R('HW-9004', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xCB0-0xCB4', '8', '0x082004B0', '0x082004B0', 'PA+0x10', '[63:0]', '0xC0000',
  'T2[+0x10]=buf 大小 768 KiB',
  'evidence/loader1_ipc_t2_disasm.txt', '◆', 'ipc;sharedmem')
R('HW-9005', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xCB8-0xCC0', '8', '0x082004B8', '0x082004B8', 'PA+0x18', '[63:0]', '0x4_AC1C0000',
  'T2[+0x18]=IPC sync 区地址（96 B）',
  'evidence/loader1_ipc_t2_disasm.txt', '◆', 'ipc;sharedmem;sync')
R('HW-9006', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xCC4-0xCC8', '8', '0x082004C4', '0x082004C4', 'PA+0x20', '[63:0]', '0x60',
  'T2[+0x20]=sync 区大小 96 B',
  'evidence/loader1_ipc_t2_disasm.txt', '◆', 'ipc;sharedmem;sync')
R('HW-9007', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xCCC-0xCD4', '8', '0x082004CC', '0x082004CC', 'PA+0x28', '[63:0]', '0x4_C27E0000',
  'T2[+0x28]=video 帧环地址（180 MiB 共享窗口起点）',
  'evidence/loader1_ipc_t2_disasm.txt', '◆', 'ipc;sharedmem;video')
R('HW-9008', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xCD8-0xCDC', '8', '0x082004D8', '0x082004D8', 'PA+0x30', '[63:0]', '0xB400000',
  'T2[+0x30]=video 环大小 180 MiB',
  'evidence/loader1_ipc_t2_disasm.txt', '◆', 'ipc;sharedmem;video')
R('HW-9009', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xCE0-0xCEC', '8', '0x082004E0', '0x082004E0', 'PA+0x38', '[63:0]', '0x4_ACF08000',
  'T2[+0x38]=audio PCM 环地址',
  'evidence/loader1_ipc_t2_disasm.txt', '◆', 'ipc;sharedmem;audio')
R('HW-9010', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xCF0-0xCF4', '8', '0x082004F0', '0x082004F0', 'PA+0x40', '[63:0]', '0x180000',
  'T2[+0x40]=audio 环大小 1.5 MiB',
  'evidence/loader1_ipc_t2_disasm.txt', '◆', 'ipc;sharedmem;audio')
R('HW-9011', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xCF8', '4', '0x082004F8', '0x082004F8', '', '', 'dsb sy',
  'T2 写完后 dsb sy 保序，随后 memset 0x0840FFF0 16 B',
  'evidence/loader1_ipc_t2_disasm.txt', '◆', 'ipc;barrier')
R('HW-9012', 'WF03', 1, 'loader1→共享内存', 'EL3', 'boot', '01_loader1.bin',
  '0xD04-0xD0C', '16', '0x08200504', '0x08200504', '0x0840FFF0', '[127:0]', '0',
  'loader1 清零 SRAM 0x0840FFF0–0x0840FFFF（16 B）；RTOS 镜像 file 0x1F0 也存该地址字面量',
  'evidence/loader1_ipc_t2_disasm.txt；evidence/rtos_bss_literals.txt', '◆', 'sram;handoff')
R('HW-9013', 'WF03', 1, 'T2 消费者', 'LINUX', 'driver', 'devicetree.dtb',
  '', '', '', '0x4_AC000000', '', '', '/shared_commem（值=字段地址）',
  'DTB /shared_commem 的 8 个属性值等于 T2 字段地址（buf-addr=0x4AC000008 等），不是字段值本身；status=disable',
  'evidence/dtb_shared_commem.csv；evidence/dtb_key_props.csv', '◆', 'ipc;dtb')
R('HW-9014', 'WF03', 1, 'T2 消费者', 'LINUX', 'driver', 'devicetree.dtb',
  '', '', '', '0x4_AC000008', '', '', 'reg=<0x4 0xac000008 0x1000>',
  'DTB /snipcufs_rtos@0 把 T2 所在 4 KiB 页注册给 ipcufs 内核驱动；唯一可确证静态消费者',
  'evidence/dtb_key_props.csv', '◆', 'ipc;ipcufs;dtb')
R('HW-9015', 'WF03', 2, 'program 加载映射', 'BOOTROM', 'boot', 'program#2 uboot',
  '0x1A5C00', '0x4B800', '', '0x4_00180000', '', '[63:0]', '0x4_00180000',
  'U-Boot 目标 PA 0x4_0018_0000（T1 #2 记录；309,248 B；loader1 不消费 T1[1..7]）',
  'R443 §2.5 T1 表；evidence 无（443 原始 T1 直读）', '◆', 'memory;program;load')
R('HW-9016', 'WF03', 2, 'program 加载映射', 'BOOTROM', 'boot', 'program#3 kernel',
  '0x1F1400', '0x55D800', '', '0x4_00200000', '', '[63:0]', '0x4_00200000',
  'kernel gzip 载体载入 PA 0x4_0020_0000（5,625,856 B）',
  'R443 §2.5 T1 表', '◆', 'memory;program;load')
R('HW-9017', 'WF03', 2, 'program 加载映射', 'BOOTROM', 'boot', 'program#4 devicetree',
  '0x74EC00', '0x6800', '', '0x4_01290000', '', '[63:0]', '0x4_01290000',
  'DTB 载入 PA 0x4_0129_0000（26,624 B），U-Boot 以 x0 传给 kernel',
  'R443 §2.5 T1 表', '◆', 'memory;program;load;dtb')
R('HW-9018', 'WF03', 2, 'program 加载映射', 'BOOTROM', 'boot', 'program#5 rootfs0',
  '0x755400', '0x356000', '', '0x4_012A0000', '', '[63:0]', '0x4_012A0000',
  'rootfs0 squashfs 载入 PA 0x4_012A_0000（3,497,984 B，slram0）',
  'R443 §2.5 T1 表', '◆', 'memory;program;load')
R('HW-9019', 'WF03', 2, 'program 加载映射', 'BOOTROM', 'boot', 'program#6 rootfs1',
  '0xAAB400', '0x1256000', '', '0x4_016A0000', '', '[63:0]', '0x4_016A0000',
  'rootfs1 squashfs 载入 PA 0x4_016A_0000（19,226,624 B，slram1）',
  'R443 §2.5 T1 表', '◆', 'memory;program;load')
R('HW-9020', 'WF03', 2, 'program 加载映射', 'BOOTROM', 'boot', 'program#0 rtos',
  '0x200', '0x1A5A00', '0x1_0F926000', '0x4_0F926000', '', '[63:0]', '0x4_0F926000',
  'RTOS 载入 PA 0x4_0F92_6000、链接 VA 0x1_0F92_6000，PA=VA+0x3_00000000 由此直证',
  'R443 §2.5 T1 表；evidence/loader1_t1_summary.txt', '◆', 'memory;program;load;rtos')
R('HW-9021', 'WF03', 2, 'program 加载映射', 'BOOTROM', 'boot', 'program#7 image7',
  '0x1D01400', '0x4A000', '', '', '', '[63:0]', 'load=0',
  'image7 的 load_addr=0，loader1 不搬运（无 DRAM 落点）；消费者未定位',
  'R443 §2.5 T1 表', '◆', 'memory;program;load;image7')
R('HW-9022', 'WF03', 3, 'Linux DRAM 窗口', 'LINUX', 'kernel', 'devicetree.dtb',
  '', '', '', '0x4_03700000', '', 'reg=<0x4 0x03700000 0 0x0A000000>', '160 MiB',
  'DTB /memory@4,03700000 只声明 Linux 可用窗口 0x4_03700000–0x4_0D700000（160 MiB）；无 reserved-memory 节点',
  'evidence/dtb_key_props.csv；evidence/dtb_nodes.csv', '◆', 'memory;dtb;linux')
R('HW-9023', 'WF03', 3, 'Linux DRAM 窗口', 'LINUX', 'kernel', 'devicetree.dtb',
  '', '', '', '', '/chosen bootargs', '', 'slram0,0x4012A0000,+0x00400000,slram1,0x4016A0000,+0x02060000',
  'bootargs 让 Linux 用 slram 把 rootfs0/1 窗口映射为 mtdblock0/1（4 MiB / 32.375 MiB）',
  'evidence/dtb_key_props.csv', '◆', 'memory;linux;rootfs')
R('HW-9024', 'WF03', 3, 'RTOS 镜像范围', 'RTOS', 'kernel', 'rtos.bin',
  '0x0', '0x1A5A00', '0x1_0F926000', '0x4_0F926000', '', '[31:0]', '0x1A5A00',
  'RTOS 镜像 1,726,976 B，PA 0x4_0F926000–0x4_0FACB9FF；之后为 BSS（零初始化，不占镜像）',
  'work/unpacked/rtos/rtos.bin；evidence/sha256.csv', '◆', 'memory;rtos;bss')
R('HW-9025', 'WF03', 3, 'RTOS BSS 边界', 'RTOS', 'kernel', 'rtos.bin',
  '0x1E0', '8', '0x1_1464EE20', '0x4_1464EE20', '', '[63:0]', '0x1_1464EE20',
  'BSS 起点：RTOS 镜像头 file 0x1E0 直接存 BSS 起始 VA；BSS 由启动代码清零',
  'evidence/rtos_bss_literals.txt', '◆', 'memory;rtos;bss')
R('HW-9026', 'WF03', 3, 'RTOS BSS 边界', 'RTOS', 'kernel', 'rtos.bin',
  '0x1E8', '8', '0x1_17D3A5F0', '0x4_17D3A5F0', '', '[63:0]', '0x1_17D3A5F0',
  'BSS 终点：file 0x1E8 存 BSS 结束 VA；BSS 大小 0x36EB7D0 = 57,587,664 B（54.92 MiB）',
  'evidence/rtos_bss_literals.txt', '◆', 'memory;rtos;bss')
R('HW-9027', 'WF03', 3, 'RTOS BSS 边界', 'RTOS', 'kernel', 'rtos.bin',
  '0x1F0', '8', '0x0840FFF0', '0x0840FFF0', '', '[63:0]', '0x0840FFF0',
  'RTOS 镜像头另存 SRAM 指针 0x0840FFF0，与 loader1 清零地址同址（EL3→RTOS 交接块，语义 ○）',
  'evidence/rtos_bss_literals.txt；evidence/loader1_ipc_t2_disasm.txt', '◇', 'memory;sram;handoff')
R('HW-9028', 'WF03', 4, '地址映射规则', 'RTOS', 'kernel', 'rtos.bin',
  '', '', '0x1_0F926000', '0x4_0F926000', '', '', 'PA=VA+0x3_00000000',
  'RTOS/app 共享同一 EL1 映射：VA 0x1_xxxxxxxx ↔ PA 0x4_xxxxxxxx；由 RTOS 加载 PA 与链接 VA 直证',
  'R443 §2 地址口径；HW-9020', '◆', 'memory;va;pa')
R('HW-9029', 'WF03', 4, '地址映射规则', 'RTOS', 'kernel', 'compress_pr',
  '', '', '0x1_1CA36000', '0x4_1CA36000', '', '', 'app VA 基址',
  'compress_pr 解压镜像 app 的链接 VA 基址 0x1_1CA36000（36,160,000 B），PA=VA+0x3_00000000',
  'evidence/sha256.csv；R443 §2', '◆', 'memory;va;app')
R('HW-9030', 'WF03', 4, '地址映射规则', 'RTOS', 'kernel', 'MMU/EL1',
  '', '', '0x1_00000000–0x1_40000000', '0x4_00000000–0x4_40000000', '', '', '',
  '勘误：02-hw 原文“VA 0x1_00000000–0x1_40000000 映射 PA 0x4_00000000–0x7_00000000（2 GiB 窗口）”算术不自洽（VA 跨 1 GiB、PA 跨 3 GiB）；按 PA=VA+0x3 规则应为 0x4_00000000–0x4_40000000',
  'R443 §2（原文）；本目录 HW-9028/HW-9029 推导', '◆', 'memory;va;pa;errata')
R('HW-9031', 'WF03', 4, '地址映射规则', 'HW', 'chip', 'MMU/EL1',
  '', '', 'VA 窗口上限', 'PA 窗口上限', 'TTBR0_EL1', '', '0x4_0FBD0000',
  'EL1 页表根 TTBR0_EL1=0x4_0FBD0000 位于 RTOS BSS（运行期值，静态镜像不可读）；VA 实际可映射上限 ○',
  'R443 §2（引用 236-b）；本目录边界', '○', 'memory;mmu;boundary')
R('HW-9032', 'WF03', 5, 'T2 命名冲突澄清', 'EL3', 'boot', 'loader1',
  '', '', '', '', '', '', '两套 T1/T2',
  '澄清：R443 §9.2 的 T1/T2=loader1 SRAM 表（T1=CCU 122 项@0x0820CFF0、T2=misc_top 207 项@0x0820D410）；§3.4 的 T2=IPC 共享内存描述块（PA 0x4_AC000000）。同名不同物，引用必须带基址',
  'evidence/loader1_t1_summary.txt；evidence/loader1_ipc_t2_disasm.txt；R443 §3.4/§9.2', '◆', 'errata;naming;loader1;flow')
R('HW-9033', 'WF03', 5, 'T2 命名冲突澄清', 'EL3', 'boot', 'loader1',
  '0xD7E8', '8', '0x0820CFE8', '0x0820CFE8', '', '[63:0]', '0x0820CFF0',
  'loader1 main 通过 [0x0820CFE8] 取 CCU 表指针 T1=0x0820CFF0（file 0xD7F0，122×8 B）',
  'evidence/loader1_t1_summary.txt', '◆', 'clock;loader1;table')
R('HW-9034', 'WF03', 5, 'T2 命名冲突澄清', 'EL3', 'boot', 'loader1',
  '0xDC08', '8', '0x0820D408', '0x0820D408', '', '[63:0]', '0x0820D410',
  'loader1 main 通过 [0x0820D408] 取 misc_top 表指针 T2=0x0820D410（file 0xDC10，207×8 B）',
  'evidence/loader1_t2_table.csv', '◆', 'clock;loader1;table')
R('HW-9035', 'WF03', 6, 'SRAM 交接', 'EL3', 'boot', 'loader1',
  '', '', '', '', '0x08400000–0x0840FFFF', '', '0x08400000–0x0840FFFF',
  'loader1 EL3 工作 SRAM 64 KiB（每核 SP_EL3 位于 0x0840D190/590/990/E190）',
  'R443 §3.1 loader1 布局', '◆', 'sram;loader1')
R('HW-9036', 'WF03', 7, '内存段消费者', 'RTOS', 'kernel', 'rtos.bin',
  '0xA6728', '0x28*330', '0x1_0F9CC728', '0x4_0F9CC728', '', '', '330 项',
  'RTOS 资源表 330×0x28（A4）登记 PMUCRSC 等设备实例；资源表不携带 MMIO 基址，基址在驱动代码中',
  'evidence/rtos_resources.csv；evidence/rtos_resources_summary.txt', '◆', 'memory;resource')
R('HW-9037', 'WF03', 7, '内存段消费者', 'RTOS', 'kernel', 'rtos.bin',
  '0xA83E8', '0x28', '0x1_0F9CE3E8', '0x4_0F9CE3E8', '', 'id=0xB8', 'PMUCRSC',
  '资源 ID 0xB8=184，+0x08 ptr=0、flags=0x1_0000_0041、cnt=1；名称 file 0xA8408',
  'evidence/rtos_resources.csv', '◆', 'memory;pmu;resource')

# ------------------------------------------------------------------ WF04 时钟/复位/电源/中断/GPIO
R('HW-9101', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0x28A8', '0x18', '0x082020A8', '0x082020A8', '', '', 'bl 0x082016A8; bl 0x08201604',
  'loader1 main 依次应用 T1（0x082016A8，含 PD 初始化）与 T2（0x08201604，misc_top 207 项）',
  'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆', 'clock;reset;power;loader1')
R('HW-9102', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0xD7F0', '122*8', '0x0820CFF0', '', '', '', '122 项 {u32 addr,u32 value}',
  'T1 表：103 项写 CCU 窗口 0xD152000–0xD154FFF（CLKSTOP/CLKSEL/PLLCNT/CRDMN），19 项写 PMU/TOP 0xDFFE0xx–0xDFFE3xx；两次遍历（先停钟后终值）',
  'evidence/loader1_t1_table.csv；evidence/loader1_t1_summary.txt', '◆', 'clock;ccu;table')
R('HW-9103', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0xDC10', '207*8', '0x0820D410', '', '', '', '207 项 {u32 addr,u32 value}',
  'T2（SRAM 版）表：183 项写 misc_top 0xD150000–0xD151FFF、24 项写 0xDFFxxxx（PMU/TOP）',
  'evidence/loader1_t2_table.csv；evidence/loader1_t1_summary.txt', '◆', 'clock;misc_top;table')
R('HW-9104', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0x1604', '0xB0', '0x08201604', '0x08201604', '', '', '表应用器',
  '通用 MMIO 表应用器：循环读 {addr,value} 直到 addr==0；结束时清 0x0E006000 与 0x0DFF7800（0xDFF7800 疑为 DDR 训练完成门，◇）',
  'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆', 'clock;loader1;table')
R('HW-9105', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0x1764', '0x13', '0x08201764', '0x08201764', 'sp+0x4D', '[7:0]×19',
  '03 04 05 08 0A 0C 0E 0F 10 14 15 16 17 18 19 1A 1B 1C 1D',
  'PD 初始化名单 19 项（PD3/4/5/8/10/12/14/15/16/20/21/22/23/24/25/26/27/28/29），用于构造 ON/OFF 掩码',
  'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆', 'power;pd;loader1')
R('HW-9106', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0x178C-0x17F0', '0x20', '0x0820178C', '0x0820178C', '0x0DFFF080', '[31:0]×8',
  '0x03020100,0x07060504,…,0x1F1E1D1C',
  '写 PD 顺序表 0x0DFFF080–0x0DFFF09F：字节恒等序列 0x00..0x1F（硬件按 PD 号扫描）',
  'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆', 'power;pd;order')
R('HW-9107', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0x17F4-0x1810', '8', '0x082017F4', '0x082017F4', '0x0DFFF020', '[31:0]', '0x203 & ~status',
  'ON 掩码只对 PD0/PD1/PD9（SDRAM PHY×2 + STAT_SRD）请求上电；读取源为 [0x0DFFF018] 状态位图',
  'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆', 'power;pd;mask')
R('HW-9108', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0x178C-0x1814', '8', '0x08201800', '0x08201800', '0x0DFFF040', '[31:0]', 'status & 19PD_mask',
  'OFF 掩码 = 当前状态位图 ∩ 19 PD 名单：把媒体域请求关断，运行期由 app 按需上电',
  'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆', 'power;pd;mask')
R('HW-9109', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0x182C-0x1844', '8', '0x0820182C', '0x0820182C', '0x0DFFF010', '[5:4]', '0x30',
  '通路使能：bit4=ON 通路、bit5=OFF 通路同时写 1',
  'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆', 'power;pd;path')
R('HW-9110', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0x1848-0x1854', '8', '0x08201848', '0x08201848', '0x0DFFF000', '[15:8]=0xAA,[1:0]=flags', '0xAA00|flags',
  '写 PMU 命令字：0xAA 头 + flags（bit0=ON 请求、bit1=OFF 请求）',
  'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆', 'power;pmu;cmd')
R('HW-9111', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0x1858-0x1868', '4', '0x08201858', '0x08201858', '0x0DFFF00C', '[5:4]', 'flags<<4',
  '轮询 ACK：([0x0DFFF00C] & 0x30)==flags<<4 才继续；随后再写 0x0DFFF010=0x30',
  'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆', 'power;pmu;ack')
R('HW-9112', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0x1874-0x18D0', '8', '0x08201874', '0x08201874', '0xD153000/0xD153080', '[2:0]',
  '0x0D153000/0x0D153080 握手',
  'T1 应用器遇到 addr=0xD153000 时先等 [0xD153080]&7==0 再写；同类门控还有 0xD154030 bit0 与 0xDFFE030 bit0 清零等待',
  'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆', 'clock;handshake')
R('HW-9113', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0x18E4-0x19A8', '0xC4', '0x082018E4', '0x082018E4', 'srcratch 0x08400238', '[63:0]',
  'PLLCNT1..15 影子',
  'PLLCNT1/3..15 先写入 SRAM 影子区 0x08400238+（非 0x08401238）；遇到末项统一回填 CCU，再延时 100 µs',
  'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆', 'clock;pll;errata')
R('HW-9114', 'WF04', 1, 'loader1 表应用', 'EL3', 'boot', '01_loader1.bin',
  '0xC70-0xC90', '0x24', '0x08200C70', '0x08200C70', '0xD151014→0x0DFF4004', '[12:10]',
  'boot-mode latch',
  '读 0xD151014 bits[12:10] 写 boot latch 0x0DFF4004，再 OR 0x10000 写第二次（T2 函数内）',
  'evidence/loader1_ipc_t2_disasm.txt', '◆', 'boot;latch;loader1')
R('HW-9115', 'WF04', 2, 'PMU 驱动', 'RTOS', 'driver', 'compress_pr',
  '0xAF3510', '0xCC', '0x1_1D529510', '0x4_1D529510', '', '', 'DD_PMU_Get_Status',
  'DD_PMU_Get_Status：pd>0x1F 返回错误 0x00020001；否则读 [0x0DFFF018] bit[pd] 返回',
  'R443 §4.4；evidence/app_pmu_callers.csv', '◆', 'power;pmu;driver')
R('HW-9116', 'WF04', 2, 'PMU 驱动', 'RTOS', 'driver', 'compress_pr',
  '0xAF3610', '0x24C', '0x1_1D529610', '0x4_1D529610', '', '', 'DD_PMU_PD_Off',
  'DD_PMU_PD_Off：取信号量→写 OFF 掩码→0x0DFFF010 bit5→0x0DFFF000=0xAA02→轮询 bit5→释放；错误 0x00020013 超时/0x00020002 信号量',
  'R443 §4.4；evidence/app_pmu_callers.csv', '◆', 'power;pmu;driver')
R('HW-9117', 'WF04', 2, 'PMU 驱动', 'RTOS', 'driver', 'compress_pr',
  '0xAF38B0', '0x428', '0x1_1D5298B0', '0x4_1D5298B0', '', '', 'DD_PMU_PD_On',
  'DD_PMU_PD_On：写 ON 掩码→0x0DFFF010 bit4→0x0DFFF000=0xAA01→轮询 bit4；PD25/26 另取 XM6+ELF 双信号量',
  'R443 §4.4；evidence/app_pmu_callers.csv', '◆', 'power;pmu;driver')
R('HW-9118', 'WF04', 2, 'PMU 驱动', 'RTOS', 'driver', 'compress_pr',
  '0xA6728', '330*40', '0x1_0F9CC728', '0x4_0F9CC728', '', '', 'PMUCRSC id=0xB8',
  'PMUCRSC 资源记录（ID 0xB8，+0x08 ptr=0、cnt=1）；与 0x0DFFF000 页的绑定只能由 DD_PMU 代码推（◇）',
  'evidence/rtos_resources.csv', '◆', 'power;pmu;resource')
R('HW-9119', 'WF04', 2, 'PMU 驱动', 'RTOS', 'driver', 'compress_pr',
  '0x1D2D258', '', '0x1_1E763258', '', '', '', '32 项 PD 名称',
  'PD 名称表 32 项（PD0 SDRAM0/1-PHY … PD31 Reserved）；PD25/26=DSP-XM6 CH0/1、PD27=CNN、PD20=DISP_CORE1',
  'R443 §5 PD 表', '◆', 'power;pd;names')
# PD On 调用点
on_pd = [(0x525E1C, 25), (0xBD4F64, 4), (0xE11154, 15), (0xE11250, 8),
         (0xE1134C, 12), (0xE11488, 3), (0xE115D8, 14), (0xE1171C, 5),
         (0xE11804, 16), (0xE118AC, 10), (0x1037AE0, 20), (0x1044208, 27)]
# PD Off 调用点
off_pd = [(0x526070, 25), (0x6F06D8, 26), (0x7720E8, 26), (0xE12D2C, 16),
          (0xE12E38, 15), (0xE12EE0, 14), (0xE12F88, 12), (0xE13030, 10),
          (0xE13120, 5), (0xE131C8, 8), (0xE132B0, 3), (0x1037AF0, 20),
          (0x104413C, 27)]
def fmt36(v):
    return '0x%X_%08X' % (v >> 32, v & 0xFFFFFFFF)


seq = 3
for site, pdn in on_pd:
    R('HW-91%02d' % (20 + on_pd.index((site, pdn))), 'WF04', seq, 'PD 上电调用',
      'RTOS', 'app', 'compress_pr', hex(site), '4', fmt36(APP_BASE + site),
      fmt36(APP_BASE + site + PA), '', '', 'DD_PMU_PD_On(%d)' % pdn,
      'DD_PMU_PD_On 静态调用点：请求 PD%d 上电（w0 立即数直证）' % pdn,
      'evidence/app_pmu_callers.csv + 本目录反汇编复核（evidence/build_evidence.py）',
      '◆', 'power;pd;caller')
seq = 4
for site, pdn in off_pd:
    R('HW-91%02d' % (40 + off_pd.index((site, pdn))), 'WF04', seq, 'PD 断电调用',
      'RTOS', 'app', 'compress_pr', hex(site), '4', fmt36(APP_BASE + site),
      fmt36(APP_BASE + site + PA), '', '', 'DD_PMU_PD_Off(%d)' % pdn,
      'DD_PMU_PD_Off 静态调用点：请求 PD%d 断电（w0 立即数直证）' % pdn,
      'evidence/app_pmu_callers.csv + 本目录反汇编复核',
      '◆', 'power;pd;caller')
R('HW-9170', 'WF04', 5, 'PMIC 负结果', 'HW', 'board', 'devicetree.dtb',
  '', '', '', '', '', '', 'pmic/regulator 节点=0',
  'DTB 131 节点中 0 个 pmic/regulator 节点；无外置 PMIC 的 DTS 描述（负结果）',
  'evidence/dtb_pmic_negative.txt', '◆', 'power;pmic;negative;flow')
R('HW-9171', 'WF04', 5, 'PMIC 负结果', 'RTOS', 'driver', 'compress_pr/rtos',
  '', '', '', '', '', '', 'PMIC token 0 命中',
  'app/RTOS 原始字符串对 PMIC/BD7/BD9/MAX/RT5/TPS/ISL/BQ/PCA/regulator 计数全 0（RTOS 仅 PMUCRSC 自身）',
  'evidence/app_rtos_pmic_tokens.txt', '◆', 'power;pmic;negative;flow')
R('HW-9172', 'WF04', 5, 'PMIC 负结果', 'EL3', 'boot', '01_loader1.bin',
  '', '', '', '', '', '', '无 I2C 控制器访问',
  'loader1 电源初始化只写 0x0DFF 块，不访问任何 I2C 控制器（0xE005xxx）⇒ 固件无“SoC→外置 PMIC”I2C 配置路径',
  'R443 §8.2；evidence/mmio_constant_counts.txt', '◆', 'power;pmic;negative;flow')
R('HW-9173', 'WF04', 5, 'PMIC 负结果', 'HW', 'board', 'PMIC',
  '', '', '', '', '', '', '型号=○',
  'PMIC 型号未定：固件/DTB/内核均无；若存在只可能挂 sub-Micon 私有总线（UART 侧），静态不可见',
  'R443 §8.2；453 HW-2211/HW-2212', '○', 'power;pmic;unresolved;flow')
R('HW-9174', 'WF04', 5, 'PMIC 负结果', 'HW', 'board', 'PMIC',
  '', '', '', '', '', '', '7-bit I2C 地址=○',
  'PMIC 7-bit 从地址未定；固件中唯一可确证 7-bit 设备是 I3C_1 上的 usbcclogic=0x1D（DTB usbcclogic@1d）',
  'evidence/dtb_key_props.csv；R443 §8.1', '○', 'power;pmic;unresolved;flow')
R('HW-9175', 'WF04', 6, 'CCU 静态配置', 'HW', 'chip', 'devicetree.dtb',
  '', '', '', '0xD152000', 'soc/clk@d152000', '', 'reg=0xD152000+0x3000',
  'CCU 基址 0xD152000、窗口 0x3000；compatible=socionext,milbeaut-m20v-2-ccu；clocks=UCLKXI/AUMCLKI/GENCLK',
  'evidence/dtb_key_props.csv', '◆', 'clock;ccu;dtb')
R('HW-9176', 'WF04', 6, 'CCU 静态配置', 'HW', 'chip', 'devicetree.dtb',
  '', '', '', '', '/clocks', '', 'uclk48xi=48 MHz',
  'DTB 固定时钟：uclk48xi=0x02DC6C00=48,000,000 Hz；aumclk=0x0BAEB900、genclk=0x019BFCC0（CCU 的父时钟）',
  'evidence/dtb_key_props.csv；evidence/dtb_pmic_negative.txt', '◆', 'clock;dtb')
R('HW-9177', 'WF04', 6, 'CCU 静态配置', 'EL3', 'boot', '01_loader1.bin',
  '0xD7F0', '122*8', '0x0820CFF0', '', '', '', 'T1: 103 CCU + 19 PMU/TOP',
  'CCU 初始化全部由 loader1 的 T1 表完成（103 项落在 0xD152000 窗口：CLKSTOP/CLKSEL/PLLCNT/CRDMN 等）',
  'evidence/loader1_t1_table.csv；evidence/loader1_t1_summary.txt', '◆', 'clock;ccu;loader1')
R('HW-9178', 'WF04', 6, 'CCU 静态配置', 'EL3', 'boot', '01_loader1.bin',
  '0xD988', '8', '0x0820D988', '', 'PLLCNT1', '[31:0]', '0x0001022A',
  'PLLCNT1=0x0001022A（T1 file 0xD988）——PLL 由 bootloader 设定，Linux clk 驱动按 fixed-factor 处理',
  'evidence/loader1_t1_table.csv', '◆', 'clock;pll')
R('HW-9179', 'WF04', 6, 'CCU 静态配置', 'EL3', 'boot', '01_loader1.bin',
  '0xD990', '8', '0x0820D990', '', 'PLLCNT3', '[18:16]', '0x00000000',
  'PLLCNT3=0，bits[18:16]=0 ⇒ pll7sel=0；按 GPL clk-milbeaut M20V 表 rate=196,608,000 Hz',
  'evidence/loader1_t1_table.csv；GPL clk-milbeaut.c m20v_pll7rate', '◆', 'clock;pll;pll7')
R('HW-9180', 'WF04', 6, 'CCU 静态配置', 'HW', 'chip', 'CCU/PLL',
  '', '', '', '', 'pll1-2', '', '2,400,000,000 Hz',
  'pll1-2 = uclk48xi/2 × 200/2 = 24 MHz×100 = 2.4 GHz（GPL fixed-factor；loader1 不写 PLL 倍频，按 SoC 默认）',
  'GPL clk-milbeaut.c m20v_pll_fixed_data + DTB uclk48xi', '◆', 'clock;pll;computed')
R('HW-9181', 'WF04', 6, 'CCU 静态配置', 'HW', 'chip', 'CCU/PLL',
  '', '', '', '', 'pll1-3', '', '1,600,000,000 Hz',
  'pll1-3 = uclk48xi/2 × 200/3 = 24 MHz×66.67 = 1.6 GHz（GPL fixed-factor）',
  'GPL clk-milbeaut.c m20v_pll_fixed_data + DTB uclk48xi', '◆', 'clock;pll;computed')
R('HW-9182', 'WF04', 6, 'CCU 静态配置', 'HW', 'chip', 'CCU/PLL',
  '', '', '', '', 'pll5-2', '', '2,160,000,000 Hz',
  'PLLCNT3.bit5=0 ⇒ pll5-2 父=uclk/2、mult=180/2；24 MHz×90 = 2.16 GHz（GPL 分支直证）',
  'evidence/loader1_t1_table.csv；GPL clk-milbeaut.c PLL5 分支', '◆', 'clock;pll;computed')
R('HW-9183', 'WF04', 6, 'CCU 静态配置', 'RTOS', 'kernel', 'rtos.bin',
  '0x1D100', '0x28', '0x1_0F943100', '0x4_0F943100', '0x0DFFE100', '[7:0]', '100MHz/(v+1)',
  'RTOS 时钟读取函数 #1：base=0x0DC00000+0x3FC000、读 0x0DFFE100[7:0]，返回 100 MHz/(div+1)',
  'evidence/rtos_clock_reads.csv', '◆', 'clock;rtos;monitor')
R('HW-9184', 'WF04', 6, 'CCU 静态配置', 'RTOS', 'kernel', 'rtos.bin',
  '0x1D130', '0x28', '0x1_0F943130', '0x4_0F943130', '0x0DFFE110', '[7:0]', '100MHz/(v+1)',
  'RTOS 时钟读取函数 #2：读 0x0DFFE110[7:0]',
  'evidence/rtos_clock_reads.csv', '◆', 'clock;rtos;monitor')
R('HW-9185', 'WF04', 6, 'CCU 静态配置', 'RTOS', 'kernel', 'rtos.bin',
  '0x1D160', '0x28', '0x1_0F943160', '0x4_0F943160', '0x0DFFE140', '[7:0]', '100MHz/(v+1)',
  'RTOS 时钟读取函数 #3：读 0x0DFFE140[7:0]',
  'evidence/rtos_clock_reads.csv', '◆', 'clock;rtos;monitor')
R('HW-9186', 'WF04', 6, 'CCU 静态配置', 'RTOS', 'kernel', 'rtos.bin',
  '0x1D190', '0x28', '0x1_0F943190', '0x4_0F943190', '0x0DFFE150', '[7:0]', '100MHz/(v+1)',
  'RTOS 时钟读取函数 #4：读 0x0DFFE150[7:0]；四路均为“监视分频值”，不是 PLL 输出实测',
  'evidence/rtos_clock_reads.csv', '◆', 'clock;rtos;monitor')
R('HW-9187', 'WF04', 6, 'CCU 静态配置', 'HW', 'chip', 'CCU/活频率',
  '', '', '', '', '0xD152000', '', '活频率=○',
  '“CCU 活频率”边界：PLL 由 bootloader 定（本目录给计算值），但 CPU/总线实际频率、DVFS 档位需运行期读 CCU/监视寄存器；静态不可测',
  '本目录 HW-9179..9186；453 CLK-0154', '○', 'clock;frequency;boundary')
R('HW-9188', 'WF04', 7, '复位', 'HW', 'chip', 'devicetree.dtb',
  '', '', '', '0x1BA00200', 'soc/reset', '', 'reg=0x1BA00200+0xE00,0x1BB00E00+0x80',
  '复位控制器：主窗口 0x1BA00200（0xE00）+ APB 窗口 0x1BB00E00（0x80）；GPL reset-milbeaut 给出 12 个 reset ID',
  'evidence/dtb_key_props.csv；R443 §6.2', '◆', 'reset;dtb')
R('HW-9189', 'WF04', 7, '复位', 'HW', 'chip', 'CHIPTOP',
  '', '', '', '', 'RESSIGT0', 'bit15', '0xD1501AC',
  'CHIPTOP RESSIGT0=0xD1501AC bit15 EMMEINTS（eMMC 复位信号），属 loader1 写 0xD150000 页的一部分',
  'R443 §6.2（引 reset-milbeaut）', '◇', 'reset;chitop')
R('HW-9190', 'WF04', 8, 'GPIO', 'HW', 'chip', 'devicetree.dtb',
  '', '', '', '0xD151000', 'soc/pinctrl@d151000', '', 'reg=0xD151000+0x1000,0xC86F000+0x1000',
  '主 pinctrl：0xD151000（0x1000）+ 0xC86F000（0x1000）；22 banks×16 pin=352 pin',
  'evidence/dtb_key_props.csv；R443 §6.3', '◆', 'gpio;dtb')
R('HW-9191', 'WF04', 8, 'GPIO', 'HW', 'chip', 'devicetree.dtb',
  '', '', '', '0xDFFB000', 'soc/pinctrl@dffb000', '', 'reg=0xDFFB000+0x1000,0xDFF3000+0x1000',
  'PMC pinctrl：0xDFFB000 + 0xDFF3000（status=disabled）；PMC 4 banks×16 pin=64 pin',
  'evidence/dtb_key_props.csv', '◆', 'gpio;pmc;dtb')
R('HW-9192', 'WF04', 8, 'GPIO', 'HW', 'chip', 'devicetree.dtb',
  '', '', '', '', 'i3c@dff7400/usbcclogic@1d', '', 'reg=0x1D',
  'I3C_1 上唯一 7-bit 从设备 usbcclogic（sni,usbcclogic）地址 0x1D；也是全固件唯一可确证 7-bit 设备地址',
  'evidence/dtb_key_props.csv', '◆', 'gpio;i3c;usbc')
R('HW-9193', 'WF04', 9, 'GIC/中断', 'HW', 'chip', 'devicetree.dtb',
  '', '', '', '0x0D000000', 'GIC distributor', '', '0x10000',
  'GICv3 分配器 0x0D000000（64 KiB）；DTB arm,gic-v3',
  'evidence/dtb_key_props.csv；R443 §5', '◆', 'irq;gic;dtb')
R('HW-9194', 'WF04', 9, 'GIC/中断', 'HW', 'chip', 'devicetree.dtb',
  '', '', '', '0x0D080000', 'GIC redistributor', '', '0x80000',
  'GICv3 重分配器 0x0D080000（512 KiB）',
  'evidence/dtb_key_props.csv；R443 §5', '◆', 'irq;gic;dtb')
R('HW-9195', 'WF04', 9, '两层 IRQ 表', 'RTOS', 'kernel', 'rtos.bin',
  '0x1866F0', '448*0x38', '0x1_0FAAC6F0', '0x4_0FAAC6F0', '', '448 项', '0x38 B/项',
  'INTID 默认描述符表 448 项×0x38 B（INTID 0..447）：+0x00 intid|hi<<32、+0x08 flags、+0x10 handler、+0x18 cpu_mask、+0x20/+0x28、+0x30 callback',
  'evidence/rtos_intid_table.csv；evidence/rtos_intid_summary.txt', '◆', 'irq;intid;table')
R('HW-9196', 'WF04', 9, '两层 IRQ 表', 'RTOS', 'kernel', 'rtos.bin',
  '0x1866F0', '448*0x38', '0x1_0FAAC6F0', '', '', 'flags=0x20001', '448/448',
  '全部 448 项 flags 恒 0x20001（bit0=写二级表、bit17=CPU 私有）；handler 全部非 0 且全部落在 app',
  'evidence/rtos_intid_summary.txt', '◆', 'irq;intid;flags')
R('HW-9197', 'WF04', 9, '两层 IRQ 表', 'RTOS', 'kernel', 'rtos.bin',
  '0x1866F0', '448*0x38', '0x1_0FAAC6F0', '', '', 'q0_hi=1', '118 项',
  '118 项 q0 高位=1（+0x04 字节=1）被 app 安装器跳过，只安装其余 330 项',
  'evidence/rtos_intid_summary.txt；evidence/app_irq_installer_disasm.txt', '◆', 'irq;intid;install')
R('HW-9198', 'WF04', 9, '两层 IRQ 表', 'RTOS', 'kernel', 'rtos.bin',
  '0x1866F0', '448*0x38', '0x1_0FAAC6F0', '', '', 'cpu_mask', '0/1/2/3=295/71/37/45',
  'cpu_mask 分布：0→295、1→71、2→37、3→45；安装器用 {1,2,4,8} 表把 0..3 翻成真实 CPU 位',
  'evidence/rtos_intid_summary.txt', '◆', 'irq;intid;cpu')
R('HW-9199', 'WF04', 9, '两层 IRQ 表', 'RTOS', 'kernel', 'rtos.bin',
  '0x1866F0', '448*0x38', '0x1_0FAAC6F0', '', '', '+0x28 extra', '0/1/2/3/4=41/21/119/185/82',
  'extra 字段分布（+0x28）：0→41、1→21、2→119、3→185、4→82；语义未定（候选：INTID 类型/触发方式，○）',
  'evidence/rtos_intid_summary.txt', '◇', 'irq;intid;unresolved')
R('HW-9200', 'WF04', 9, '两层 IRQ 表', 'RTOS', 'kernel', 'rtos.bin',
  '0x1866F0', '448*0x38', '0x1_0FAAC6F0', '', '', '+0x30 callback', '313 项非 0',
  '313 项带非 0 callback（app 内 16 B thunk 数组 0x10CC800+n*0x10）；entry151 例：handler=0x11D5F4D40、callback=0x11DB02E90',
  'evidence/rtos_intid_table.csv；evidence/rtos_intid_summary.txt', '◆', 'irq;intid;callback')
R('HW-9201', 'WF04', 9, '两宿 IRQ 表', 'RTOS', 'kernel', 'rtos.bin',
  '0x1887F8', '0x38', '0x1_0FAAE7F8', '0x4_0FAAE7F8', '', 'INTID 151',
  '{id=0x97,flags=0x20001,handler=0x11D5F4D40,cpu=0,cb=0x11DB02E90}',
  'INTID 151（GPU2D）静态描述符逐字段；处理器在 app file 0xBBED40',
  'evidence/rtos_intid_table.csv；R443 §20.1', '◆', 'irq;intid;gpu')
R('HW-9202', 'WF04', 9, 'IRQ 安装链', 'RTOS', 'app', 'compress_pr',
  '0xBB5D80', '0x2D4', '0x1_1D5EBF80', '0x4_1D5EBF80', '', '', 'external_irq init',
  'app 安装器：i=0..447 循环、descriptor_lookup(i) 拷 0x38 B、跳过 +0x04=1 的 118 项、CPU mask 翻位、SVC 0x80430200→irq_attach(i,desc)',
  'evidence/app_irq_installer_disasm.txt', '◆', 'irq;install;app')
R('HW-9203', 'WF04', 9, 'IRQ 安装链', 'RTOS', 'app', 'compress_pr',
  '0xBD0380', '0x50', '0x1_1D606380', '0x4_1D606380', '', '', 'descriptor_lookup',
  '查表函数：w0<=0x1BF、base=[0x1D6063D0]=0x1FAAC6F0+0x300000000?（实为 RTOS VA）……复制 entry[w0] 0x38 B；app file 0xBD03D0 字面量=0x10FAAC6F0',
  'evidence/app_intid_lookup_disasm.txt', '◆', 'irq;install;lookup')
R('HW-9204', 'WF04', 9, 'IRQ 安装链', 'RTOS', 'app', 'compress_pr',
  '0xBB5F80', '448*0xF0', '0x1_1D5EBF80', '', '', 'per-INTID stub', '448 条',
  '448 条 0xF0 B 句柄记录（0xF0=0x30 尾部+0xC0 FP/SIMD 上下文保存）；INTID i 的 handler=0x1_1D5EBFB0+i*0xF0',
  'evidence/app_intid_stub_samples.txt；evidence/rtos_intid_summary.txt', '◆', 'irq;stub;app')
R('HW-9205', 'WF04', 9, 'IRQ 安装链', 'RTOS', 'app', 'compress_pr',
  '0xBB7BA0', '0x30', '0x1_1D5EBFA0+30*0xF0', '', '', 'INTID30 tail', 'w0=0x1f',
  '句柄尾部：mov w0,#INTID+1 → bl descriptor_lookup → 取 entry+0x30 callback → blr；无 callback 走错误/默认路径',
  'evidence/app_intid_stub_samples.txt', '◆', 'irq;stub;tail')
R('HW-9206', 'WF04', 9, 'IRQ 安装链', 'RTOS', 'app', 'compress_pr',
  '0xBB5E80', '0x100', '0x1_1D5EBE80', '', 'GICD', '0xD000000+0x80+(intid>>5)*4', 'bit intid%32',
  'IGROUPR 写',
  'GIC 编程函数：按 intid 读改写 GICD_IGROUPR0（0x0D000000+0x80+idx*4，bit=intid%32）=设 group1',
  'evidence/app_gic_program_disasm.txt', '◆', 'irq;gic;route')
R('HW-9207', 'WF04', 9, 'IRQ 安装链', 'RTOS', 'app', 'compress_pr',
  '0xBB5F08', '0x24', '0x1_1D5EBF08', '', 'GICD_IROUTER', '0xD000000+0x6000+intid*8', '[63:0]',
  'affinity',
  '同函数写 GICD_IROUTER[intid]（0xD006000+intid*8）=目标 CPU affinity，与 q+0x18 cpu_mask 呼应',
  'evidence/app_gic_program_disasm.txt', '◆', 'irq;gic;affinity')
R('HW-9208', 'WF04', 9, 'IRQ 语义', 'RTOS', 'driver', 'rtos.bin',
  '0x166F0', '', '', '', '', '', 'INTID 站',
  '注：INTID 0..15 为 SGI/PPI；app 安装器从 0 开始循环对 0..447 统一处理（是否对 SGI 生效需运行期验证，○）',
  'evidence/rtos_intid_summary.txt', '◇', 'irq;intid;boundary')
R('HW-9209', 'WF04', 10, 'MCE', 'RTOS', 'driver', 'rtos.bin',
  '0xA58B0', '24*0x28', '0x1_0F9CE8B0', '0x4_0F9CE8B0', '', '24 条',
  'MCEIS0..23',
  'A2 中断/事件对象表内 MCEIS0..23 记录（class=0x41、u1=0x1000、u2=0x80、name@+0x10、seq@+0x18）',
  'evidence/rtos_mceis.csv', '◆', 'mce;irq;table')
R('HW-9210', 'WF04', 10, 'MCE', 'RTOS', 'driver', 'rtos.bin',
  '0xA58B0', '24*0x28', '0x1_0F9CE8B0', '', '', '+0x18 seq', '30,31,…,52,-1',
  'MCEIS0..22 的 +0x18 依次 30..52（MCEIS23=0xFFFFFFFF），是 1 基 IM 对象序号，不是 INTID',
  'evidence/rtos_mceis.csv；453 E32', '◆', 'mce;irq;errata')
R('HW-9211', 'WF04', 10, 'MCE', 'RTOS', 'driver', 'rtos.bin',
  '', '', '0x1_17D2A850', '0x4_17D2A850', '', '', 'MCE IRQ=○',
  'MCE 真实 ISR 与 INTID 静态不可得：INTID 描述符表 30..53 的项存在通用 handler（其 callback 部分为空/为 SDC 等 demux），但无字节证据证明这些项=MCE 通道；需运行期读 0x117D2A850[30..53]',
  'evidence/rtos_intid_table.csv；453 E32/E34；34-irq-installer §5', '○', 'mce;irq;unresolved')
R('HW-9212', 'WF04', 11, 'NoC', 'RTOS', 'kernel', 'rtos.bin',
  '0x130C58', '6*12', '0x1_0FA56C58', '0x4_0FA56C58', '', '6 条', 'bid=0x16/0x63/0x6B/0x4D/0x3E/0x27',
  'RTOS NoC 初始化 6 条 12 B 记录：{u32 bid/u32 win0/u32 win1}，窗口值集中在 0x110FFF/0x110080/0x110020（fw 窗口候选）',
  'evidence/rtos_noc_init.csv', '◆', 'noc;table')
R('HW-9213', 'WF04', 11, 'NoC', 'RTOS', 'app', 'compress_pr',
  '', '', '', '', '', '', '0 处写者',
  'app 侧 NoC 不可达（负结果）：127 模块分派表无 NoC API、app 内无 NoC range/bank 立即数写者；NoC 由 RTOS init 自管',
  '453 E33；evidence/mmio_constant_counts.txt', '◇', 'noc;app;negative;flow')
R('HW-9214', 'WF04', 12, 'IRQ 语义', 'HW', 'chip', 'devicetree.dtb',
  '', '', '', '', 'I2C0/1/2=236/237/238,I3C=240/241,WDT=10', '', 'I2C 236/237/238',
  'DTB 中断号样例：I2C0/1/2=236/237/238、I3C0/1=240/241、SP805 WDT=10、timer64=225；全部节点 status=disabled 的居多',
  'evidence/dtb_key_props.csv', '◆', 'irq;dtb')
R('HW-9215', 'WF04', 13, '0x38B 口径勘误', 'RTOS', 'kernel', 'rtos.bin',
  '0x1866F0', '', '', '', '', '', '0x38 B/项',
  '勘误：R443 §20 写“448 项 × 0x38B”应为“448 项 × 0x38 B”；0x38B 不是消息长度。IPC 邮箱消息头是另一个 0x38 B（IPCU ipcu_mng），见 SW-91xx',
  '本目录 HW-9195；R443 §20.1.1 原文', '◆', 'errata;irq;ipc')

# ------------------------------------------------------------------ WF14 RTOS 内核/SVC/IPC
R('SW-9001', 'WF14', 1, '任务派发表', 'RTOS', 'kernel', 'rtos.bin',
  '0xA9B00', '127*0x68', '0x1_0F9D0B00', '0x4_0F9D0B00', '', '127 条', '0x68 B/条',
  'B 表 127 条×0x68（104 B）：126 命名任务 + KEY 结束条；字段 +0x00 entry、+0x08 itskpri、+0x10 stack、+0x40 name[8]、+0x48 TID、+0x50 名字池、+0x60 attr',
  'evidence/rtos_b_tasks.csv；evidence/rtos_b_tasks_summary.txt', '◆', 'task;table;rtos')
R('SW-9002', 'WF14', 1, '任务派发表', 'RTOS', 'kernel', 'rtos.bin',
  '0xA9B00', '126*0x68', '0x1_0F9D0B00', '', '', 'entry 126/126', 'app 区',
  '126/126 任务入口都落在 compress_pr（app）区间，没有一条在 RTOS/postboot 内 ⇒ 业务任务整体在 app',
  'evidence/rtos_b_tasks_summary.txt', '◆', 'task;entry;app')
R('SW-9003', 'WF14', 1, '任务派发表', 'RTOS', 'kernel', 'rtos.bin',
  '0xA9B00', '0x68', '0x1_0F9D0B00', '', '', 'stack', '12,288 B',
  '首条 AUD_IN：TID=3、itskpri=27、stack=0x3000、entry=0x11D3E1DD0（app file 0x9ABDD0）；与 443/236-b 逐字段一致',
  'evidence/rtos_b_tasks.csv', '◆', 'task;audio')
R('SW-9004', 'WF14', 1, '任务派发表', 'RTOS', 'kernel', 'rtos.bin',
  '0xA9B68', '0x68', '0x1_0F9D0B68', '', '', 'stack', '12,288 B',
  '第 2 条 AUD_OUT：TID=4、itskpri=27、stack=0x3000、entry=0x11D3E58A0（app file 0x9AF8A0）',
  'evidence/rtos_b_tasks.csv', '◆', 'task;audio')
R('SW-9005', 'WF14', 1, '任务派发表', 'RTOS', 'kernel', 'rtos.bin',
  '0xA9B00', '126*0x68', '0x1_0F9D0B00', '', '', 'stack 合计', '1,046,528 B',
  '126 任务栈合计 1,046,528 B；443 的 1,047,552 B 含 KEY 结束条 1,024 B ⇒ 勘误',
  'evidence/rtos_b_tasks_summary.txt', '◆', 'task;stack;errata')
R('SW-9006', 'WF14', 1, '任务派发表', 'RTOS', 'kernel', 'rtos.bin',
  '0xA9B00', '127*0x68', '0x1_0F9D0B00', '', '', 'attr', '0x1041×124/0x21041×2/0×1',
  'attr 分布：0x1041→124 条、0x21041→2 条（IPCUR23、IDLE0）、0→KEY；0x20000 位与 TCB 状态位同形（◇）',
  'evidence/rtos_b_tasks_summary.txt', '◆', 'task;attr')
R('SW-9007', 'WF14', 1, '任务派发表', 'RTOS', 'kernel', 'rtos.bin',
  '0xAB9E0', '0x68', '0x1_0F9D19E0', '', '', 'IPCUS0', 'entry 0x11D4EC900',
  'IPCUS0：TID=79、itskpri=60、stack=0x2000、entry=0x11D4EC900（app file 0xAB6900，24 个 IPCUS 共用）',
  'evidence/rtos_b_tasks.csv；443 61-ipcu §1', '◆', 'task;ipcu')
R('SW-9008', 'WF14', 1, '任务派发表', 'RTOS', 'kernel', 'rtos.bin',
  '0xAC3A0', '0x68', '0x1_0F9D23A0', '', '', 'IPCUR0', 'entry 0x11D4EC7D0',
  'IPCUR0：TID=103、itskpri=60、stack=0x2000、entry=0x11D4EC7D0（app file 0xAB67D0，24 个 IPCUR 共用）',
  'evidence/rtos_b_tasks.csv；443 61-ipcu §1', '◆', 'task;ipcu')
R('SW-9009', 'WF14', 1, '任务派发表', 'RTOS', 'kernel', 'rtos.bin',
  '0xA9B00', '127*0x68', '0x1_0F9D0B00', '', '', 'TID', '3..135；KEY=-1',
  'TID 范围 3..135（126 任务），KEY 结束条 TID=-1；与 443 §1.2 的 510 TCB 槽不同层（B 表只是命名任务派发）',
  'evidence/rtos_b_tasks.csv', '◆', 'task;tid')
R('SW-9010', 'WF14', 1, '任务栈', 'RTOS', 'kernel', 'rtos.bin',
  '0x1E0', '0x10', '0x1_1464EE20', '0x4_1464EE20', '', '', 'BSS start/end',
  'RTOS BSS 边界字面量（file 0x1E0/0x1E8）为 TCB/栈池所在；TCB 池 0x4_17D7D2B0 是运行期对象，静态不可读（○）',
  'evidence/rtos_bss_literals.txt；R236-b', '◇', 'task;tcb;bss')
R('SW-9011', 'WF14', 2, 'SVC 服务面', 'RTOS', 'kernel', 'rtos.bin',
  '0x32C60', '0x13A0', '0x1_0F958C60', '', '', '', '146 站',
  'SVC 站 146：SVC#6×86、#8×52、#4×4、#7×3、#9×1；#6/#9 携 0x80MMFF00 服务码，#8 调度门、#7 中断/返回门、#4 eret 门',
  'evidence/rtos_svc_sites.csv；evidence/rtos_svc_summary.txt', '◆', 'svc;rtos')
R('SW-9012', 'WF14', 2, 'SVC 服务面', 'RTOS', 'kernel', 'rtos.bin',
  '0x32C60', '0x13A0', '0x1_0F958C60', '', '', '', '0x80MMFF00',
  '服务码格式：bit31=0x80 前缀、[30:16]=功能号 0..0x7E、[15:8]=参数个数 0..5、[7:0]=0；84 个有效码全部满足',
  'evidence/rtos_svc_summary.txt', '◆', 'svc;format')
R('SW-9013', 'WF14', 2, 'SVC 服务面', 'RTOS', 'kernel', 'rtos.bin',
  '0x32C60', '0x13A0', '0x1_0F958C60', '', '', '', '87 携码站',
  '87 站携码：84 有效 + 3 死桩（0x01000311/0x00210301/0x10000109，分发器比较后拒绝）',
  'evidence/rtos_svc_sites.csv；evidence/rtos_svc_summary.txt', '◆', 'svc;dead')
R('SW-9014', 'WF14', 2, 'SVC 服务面', 'RTOS', 'kernel', 'rtos.bin',
  '0x34E80', '0x50', '0x1_0F95AE80', '0x4_0F95AE80', '', 'ESR&0x1FFFFFF', '6/7/8/9/4',
  'SVC 总派发器：读 ESR_EL1[24:0]（SVC 立即数）比较 6/7/8/9/4 分支；#6 → 0x10F95A6E8',
  'evidence（capstone 复核）；R443 §8.2.1', '◆', 'svc;dispatch')
R('SW-9015', 'WF14', 2, 'SVC 服务面', 'RTOS', 'kernel', 'rtos.bin',
  '0x34CB0', '4', '0x1_0F95ACB0', '0x4_0F95ACB0', '', '[31:0]', '0xFFFF807E',
  'SVC#6 入口用 0xFFFF807E 做有效码边界（(code>>16) 算术右移后比较），再 and #0x7FFF 取功能号 → 表索引；这是 0x80MMFF00 格式的机器级证据',
  'evidence/rtos_svc_summary.txt；#6 入口反汇编', '◆', 'svc;boundary')
R('SW-9016', 'WF14', 2, 'SVC 服务面', 'RTOS', 'kernel', 'rtos.bin',
  '0x342F0', '127*8', '0x1_0F95A2F0', '0x4_0F95A2F0', '', '127 项', 'handler VA',
  '功能分派表 127×8 B（索引 0..0x7E，功能号 0x7F 会读进 SVC#6 入口字节故非法）；表项 126 个不同 handler',
  'evidence/rtos_svc_table.csv', '◆', 'svc;table')
R('SW-9017', 'WF14', 2, 'SVC 服务面', 'RTOS', 'kernel', 'rtos.bin',
  '0x342F0', '127*8', '0x1_0F95A2F0', '', '', 'argc 分布', '0:4/1:33/2:39/3:5/4:2/5:1',
  '84 个有效码的参数个数分布（低 16 位 >>8）：2 参 39 个、1 参 33 个；最大 5 参（tk_unl_mtx）',
  'evidence/rtos_svc_summary.txt', '◆', 'svc;argc')
R('SW-9018', 'WF14', 2, 'SVC 服务面', 'RTOS', 'app', 'compress_pr',
  '', '', '', '', '', '', 'app 内 SVC#6=0',
  'app（36 MB）内 SVC 编码 5 处但立即数均非 #6（0xEA0/0xEE0/0xBD1F/0x7E58，疑数据区误命中）；T-Kernel 服务入口全在 RTOS 镜像 → app 任务通过 RTOS 内 API 桩/函数指针跨镜像调用',
  'evidence/app_svc_and_crossbl.txt', '◇', 'svc;app;boundary;flow')
R('SW-9019', 'WF14', 2, '跨镜像调用', 'RTOS', 'app', 'compress_pr',
  '', '', '', '', '', '', 'BL into RTOS=0',
  'app 对 RTOS 区（0x1_0F926000–0x1_0FACBA00）的直接 BL 目标 0 个（243,142 个 BL 站全查）⇒ 跨镜像调用不是 BL，只能经函数指针/数据表（运行期绑定）',
  'evidence/app_svc_and_crossbl.txt', '◆', 'rtos;app;call;flow')
R('SW-9020', 'WF14', 2, '跨镜像调用', 'RTOS', 'app', 'compress_pr',
  '0xBB0660', '8', '0x1_178B6EF8', '0x4_178B6EF8', '', '', 'RTOS 内字面量',
  'app 数据区存在指向 RTOS 镜像的 8 B 字面量（如 0x1178B6EF8 在 app file 0xBB0660 起多处），说明跨镜像表/函数指针是静态可见的接口面（具体表语义 ○）',
  'evidence/app_svc_and_crossbl.txt；evidence/rtos_intid_summary.txt', '◇', 'rtos;app;pointer')
R('SW-9021', 'WF14', 3, 'IPCU 邮箱消息', 'RTOS', 'driver', 'compress_pr',
  '0xAF2A80', '0x1C0', '0x1_1D528A80', '0x4_1D528A80', '', '', 'DD_IPCU_Ctrl',
  'DD_IPCU_Ctrl(unit,mb,mng)：校验 unit<=2、mb<=7、mng≠0、data_size<=0x24、src_ch<=0xF、dst_ch_bit≠0',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;driver')
R('SW-9022', 'WF14', 3, 'IPCU 邮箱消息', 'RTOS', 'driver', 'compress_pr',
  '0xAF2A80', '', '', '', '', 'ipcu_mng', '结构长 0x38 B',
  '消息结构 ipcu_mng 长 0x38 B（不是 0x38B）：+0x00 mode、+0x04 src_ch_num、+0x08 dst_ch_bit、+0x0C dst_ch_num、+0x10 data[36]、+0x34 data_size',
  'evidence/app_ipcu_disasm.txt；453 E63', '◆', 'ipcu;struct')
R('SW-9023', 'WF14', 3, 'IPCU 邮箱消息', 'RTOS', 'driver', 'compress_pr',
  '0xAF2C74', '0x4', '', '', 'mng+0x00', '[31:0]', 'mode<=4',
  '校验 mng+0x00 mode<=4（0..4 五种模式）',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;field;mode')
R('SW-9024', 'WF14', 3, 'IPCU 邮箱消息', 'RTOS', 'driver', 'compress_pr',
  '0xAF2BB4', '0x4', '', '', 'mng+0x04', '[31:0]', 'src_ch<=0xF',
  '校验 mng+0x04 src_ch_num<=0xF（源通道位图按位）',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;field;src')
R('SW-9025', 'WF14', 3, 'IPCU 邮箱消息', 'RTOS', 'driver', 'compress_pr',
  '0xAF2BC4', '0x8', '', '', 'mng+0x08', '[15:0]', 'dst_ch_bit≠0',
  '校验 mng+0x08 dst_ch_bit 非 0（16 位位图）',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;field;dst')
R('SW-9026', 'WF14', 3, 'IPCU 邮箱消息', 'RTOS', 'driver', 'compress_pr',
  '0xAF2CEC', '0x4', '', '', 'mng+0x0C', '[31:0]', 'dst_ch_num',
  'mng+0x0C=目标通道号，写入窗口 +0x20',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;field;dst')
R('SW-9027', 'WF14', 3, 'IPCU 邮箱消息', 'RTOS', 'driver', 'compress_pr',
  '0xAF2D84', '0x24', '', '', 'mng+0x10', 'data[36]', '≤36 B',
  'mng+0x10 data[36] 载荷；按 ceil(data_size/4)*4 字节拷到邮箱窗口 +0x40',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;payload')
R('SW-9028', 'WF14', 3, 'IPCU 邮箱消息', 'RTOS', 'driver', 'compress_pr',
  '0xAF2B4C', '0x4', '', '', 'mng+0x34', '[31:0]', 'data_size<=0x24',
  '校验 mng+0x34 data_size<=0x24（36=最大 payload）',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;field;size')
R('SW-9029', 'WF14', 3, 'IPCU 寄存器窗', 'RTOS', 'driver', 'compress_pr',
  '0xAF2EF0', '0x14', '0x1_1D528EF0', '', 'unit_base', '0xC851000', '',
  '窗口基址 0xC851000；窗口地址 = 0xC851000 + 0x100 + unit*0x1000 + mb*0x80（unit≤2、mb≤7）',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;window')
R('SW-9030', 'WF14', 3, 'IPCU 寄存器窗', 'RTOS', 'driver', 'compress_pr',
  '0xAF2D18', '0x4', '', '', 'win+0x00', '[31:0]', 'source bitmap',
  'win+0x00=源通道位图（1<<src_ch，写后回读比对，失败 0x5018）',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;register')
R('SW-9031', 'WF14', 3, 'IPCU 寄存器窗', 'RTOS', 'driver', 'compress_pr',
  '0xAF2D84', '0x4', '', '', 'win+0x04', '[31:0]', 'mode',
  'win+0x04=mode',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;register')
R('SW-9032', 'WF14', 3, 'IPCU 寄存器窗', 'RTOS', 'driver', 'compress_pr',
  '0xAF2EFC', '0x4', '', '', 'win+0x08', 'bit0', '1=发送',
  'DD_IPCU_Start 写 win+0x08=1 触发发送',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;register')
R('SW-9033', 'WF14', 3, 'IPCU 寄存器窗', 'RTOS', 'driver', 'compress_pr',
  '0xAF2D7C', '0x4', '', '', 'win+0x10', '[31:0]', 'dst bitmap',
  'win+0x10=目的通道位图（dst_ch_bit）',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;register')
R('SW-9034', 'WF14', 3, 'IPCU 寄存器窗', 'RTOS', 'driver', 'compress_pr',
  '0xAF2D80', '0x4', '', '', 'win+0x20', '[31:0]', 'dst_ch_num',
  'win+0x20=目的通道号',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;register')
R('SW-9035', 'WF14', 3, 'IPCU 寄存器窗', 'RTOS', 'driver', 'compress_pr',
  '', '', '', '', 'win+0x30/+0x38', '', 'ACK/RECV 位图',
  'win+0x30=ACK 位图、win+0x38=已收通道位图（接收路径 0xAF3240 读/写；由 61-ipcu 与 453 E63 给值，本目录未逐指令复读）',
  'R443 61-ipcu §5.3；453 E63', '◇', 'ipcu;register')
R('SW-9036', 'WF14', 3, 'IPCU 邮箱消息', 'RTOS', 'driver', 'compress_pr',
  '0xAF2CC0-0xAF2CF0', '0x30', '', '', 'app data 0x11EBAFF48', '', '0x24 B/箱',
  '每邮箱运行期状态 0x24 B（unit*0x120+mb*0x24，3×8 箱）；Ctrl 先 memset 再写窗口',
  'evidence/app_ipcu_disasm.txt', '◆', 'ipcu;state')
R('SW-9037', 'WF14', 3, 'IPCU 发送任务', 'RTOS', 'app', 'compress_pr',
  '0xAB6900', '0xEC', '0x1_1D4EC900', '0x4_1D4EC900', '', '', 'IPCUS 入口',
  'IPCUS 发送任务入口（app file 0xAB6900）：组 16 B 载荷 {TID, u64 value, u32 extra}、调 DD_IPCU_Ctrl+Start、死循环',
  'R443 61-ipcu §2；evidence/app_ipcu_callers.csv', '◆', 'ipcu;task;send')
R('SW-9038', 'WF14', 3, 'IPCU 接收任务', 'RTOS', 'app', 'compress_pr',
  '0xAB67D0', '0xFC', '0x1_1D4EC7D0', '0x4_1D4EC7D0', '', '', 'IPCUR 入口',
  'IPCUR 接收任务入口（app file 0xAB67D0）：等事件→读每通道 0x24 B 状态→回调→DD_IPCU_Recv/Ack',
  'R443 61-ipcu §3；evidence/app_ipcu_callers.csv', '◆', 'ipcu;task;recv')
R('SW-9039', 'WF14', 3, 'IPCU 通道映射', 'RTOS', 'app', 'compress_pr',
  '0x1EB9F438', '24*4', '0x1_2CA9F438', '', '', '24 项', 'cfg[unit,mb,ch,8+mb]',
  'IPCUS/IPCUR 24 通道 cfg 表（每项 4 B）；unit=n//8、mb=n%8 的映射由静态 cfg 表直证',
  'R443 61-ipcu §1；453 E63', '◆', 'ipcu;channel')
R('SW-9040', 'WF14', 4, 'ICC 边界', 'LINUX', 'driver', 'kernel',
  '', '', '', '0x4_AC000008', '', '', 'ipcufs 消费 T2',
  'Linux ipcufs 内核驱动（kallsyms 有 sn_ipcufs_probe/ipcufs_transfer 等符号）经 /snipcufs_rtos reg=0x4AC000008 映射 T2 页；与 IPCU 邮箱是两套不同机制（ICC/IPCU/ipcufs 三套并存）',
  'evidence/dtb_key_props.csv；work/unpacked/kernel/kallsyms.csv:12224+', '◆', 'icc;ipcufs;linux')
R('SW-9041', 'WF14', 4, 'ICC 边界', 'LINUX', 'driver', 'kernel',
  '', '', '', '', '', '', 'ICC=○',
  'ICC 8 B 头+≤128 B 载荷、/dev/icc0..15 的完整协议在 Linux 侧 ELF/kernel 内（本域只做边界，不展开 WF15 细节）',
  'R443 §8.5.2；07-linux-debug 域', '○', 'icc;boundary;flow')
R('SW-9042', 'WF14', 5, 'RTOS 资源表', 'RTOS', 'kernel', 'rtos.bin',
  '0xA6728', '330*0x28', '0x1_0F9CC728', '0x4_0F9CC728', '', '330 项', '0x28 B/条',
  'A4 设备实例表 330 条（PMUCRSC 等），另有 A1=106/A2=53/A3=67；表项只有名字/类/序号，无 IRQ/MMIO 基址',
  'evidence/rtos_resources.csv；45-rtos-roster', '◆', 'resource;rtos')
R('SW-9043', 'WF14', 5, 'RTOS 资源表', 'RTOS', 'kernel', 'rtos.bin',
  '0xA83E8', '0x28', '0x1_0F9CE3E8', '0x4_0F9CE3E8', '', 'id=0xB8', 'PMUCRSC',
  'PMUCRSC 记录逐字节：id=0xB8、ptr=0、flags=0x1_0000_0041、cnt=1、name="PMUCRSC"',
  'evidence/rtos_resources.csv', '◆', 'resource;pmu')
R('SW-9044', 'WF14', 6, 'SVC 语义', 'RTOS', 'kernel', 'rtos.bin',
  '0x342F0', '127*8', '0x1_0F95A2F0', '', '', '功能号 0..0x7E', 'T-Kernel API',
  '功能表 127 项覆盖 T-Kernel 任务/信号量/邮箱/内存池/中断 API（含 tk_loc_mtx/tk_rcv_mbx_u/tk_def_int 等）；0x7E 为末槽',
  'evidence/rtos_svc_table.csv；R443 §8.2.2', '◆', 'svc;t-kernel')
R('SW-9045', 'WF14', 6, 'T-Kernel 任务', 'RTOS', 'kernel', 'rtos.bin',
  '', '', '0x1_17D7D2B0', '0x4_17D7D2B0', '', '', 'TCB 槽 510 / TSK####310 / 命名 198',
  'T-Kernel 任务三层口径：TCB 槽 510（TID1–510）、TSK#### 310、命名任务 198；B 表只给 126 个命名任务派发（运行期 TCB 池 0x4_17D7D2B0 ○）',
  'R236-b；R443 §1.2；evidence/rtos_b_tasks_summary.txt', '◇', 'task;tcb')

# sort rows by workflow then rid for stable output
ROWS.sort(key=lambda r: (r[1], r[0]))

# ------------------------------------------------------------------ relations
RELROW('HW-9001', 'T2 IPC 描述块 72 B @PA 0x4_AC000000',
       'loader1 0x08200464（file 0xC64，9 次 str + dsb）',
       'Linux ipcufs（/snipcufs_rtos reg=0x4_AC000008）；RTOS/IPC 使用者（字段地址经 DTB 属性暴露）',
       '每次冷启动/热启动 loader1 写一次；运行期只读',
       'evidence/loader1_ipc_t2_disasm.txt；evidence/dtb_shared_commem.csv', '◆')
RELROW('HW-9003', 'IPC buf 字段 T2[+0x08]',
       'loader1 0x082004A4', 'ipcufs / 跨核消息搬运（◇）',
       'boot 写一次', 'evidence/loader1_ipc_t2_disasm.txt', '◆')
RELROW('HW-9007', 'video 帧环 T2[+0x28]', 'loader1 0x082004CC',
       'video 帧环消费者（VCL/显示，◇）', 'boot 写一次',
       'evidence/loader1_ipc_t2_disasm.txt', '◆')
RELROW('HW-9009', 'audio PCM 环 T2[+0x38]', 'loader1 0x082004E0',
       '音频环消费者（AUD_IN/OUT，◇）', 'boot 写一次',
       'evidence/loader1_ipc_t2_disasm.txt', '◆')
RELROW('HW-9025', 'RTOS BSS 边界', 'RTOS 镜像头 file 0x1E0/0x1E8（link-time 常量）',
       'RTOS 启动 BSS 清零代码（◇ 无直接引用，仅头字段）', 'boot 一次',
       'evidence/rtos_bss_literals.txt', '◆')
RELROW('HW-9012', 'SRAM 0x0840FFF0 交接块', 'loader1 0x08200504 memset(0x0840FFF0,0,16)',
       'RTOS 镜像 file 0x1F0 存同址字面量（◇ 交接参数）', 'boot 一次',
       'evidence/loader1_ipc_t2_disasm.txt；evidence/rtos_bss_literals.txt', '◇')
RELROW('HW-9020', 'program 子镜像 PA 映射表 T1',
       'T1[0] loader1 0x082020A8；T1[1..7] 写入者 ○（C24）',
       'U-Boot/kernel/DTB/rootfs0/1 各自的执行核（PA 映射）', '每次 boot',
       'R443 §2.5/§3.3；evidence/loader1_t1_summary.txt', '◆')
RELROW('HW-9102', 'CCU 初始化表 T1（122 项）', 'loader1 main 0x082020A8 → 应用器 0x082016A8',
       'CCU 寄存器 0xD152000 窗口；RTOS 时钟读取函数 0x1D100/130/160/190 读 0xDFFE1xx 监视值',
       'boot 一次（loader1 交付态）',
       'evidence/loader1_t1_table.csv；evidence/rtos_clock_reads.csv', '◆')
RELROW('HW-9103', 'misc_top 初始化表 T2（207 项）', 'loader1 main → 表应用器 0x08201604',
       'misc_top 0xD150000 窗口 / PMU 0xDFFxxxx', 'boot 一次',
       'evidence/loader1_t2_table.csv', '◆')
RELROW('HW-9105', 'PD 19 项名单 + ON/OFF 掩码', 'loader1 0x082016A8',
       'PMU 状态位图 0x0DFFF018 / 掩码 0x0DFFF020/040',
       'boot 一次；掩码由 status 决定',
       'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆')
RELROW('HW-9110', 'PMU 命令字 0xAA00|flags', 'loader1 0x08201848（boot）；DD_PMU_PD_On/Off（运行期）',
       'PMU ACK 0x0DFFF00C[5:4]（轮询）', '每命令一次，超时 1 s',
       'evidence/loader1_pd_init_t1_applier_disasm.txt；R443 §4.3', '◆')
RELROW('HW-9113', 'PLLCNT1..15 影子区', 'T1 应用器（PLLCNT 分支）写 SRAM 0x08400238+',
       '同一应用器在 PLLCNT15 后统一回填 CCU PLLCNT 寄存器', '仅在 T1 含 PLLCNT 项时',
       'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆')
RELROW('HW-9116', 'PD_Off 调用点（13 处）', 'app 各电源管理调用者（PD=3/5/8/10/12/14/15/16/20/25/26/27）',
       'DD_PMU_PD_Off → 0x0DFFF040/0x0DFFF000/0x0DFFF010',
       '运行期按模式/子系统关闭', 'evidence/app_pmu_callers.csv + 反汇编复核', '◆')
RELROW('HW-9117', 'PD_On 调用点（12 处）', 'app 各电源管理调用者（PD=3/4/5/8/10/12/14/15/16/20/25/27）',
       'DD_PMU_PD_On → 0x0DFFF020/0x0DFFF000/0x0DFFF010',
       '运行期按需上电', 'evidence/app_pmu_callers.csv + 反汇编复核', '◆')
RELROW('HW-9175', 'CCU 活时钟树', 'SoC 固定时钟 uclk48xi=48 MHz + bootloader PLL 设定',
       'Linux clk 驱动（fixed-factor）/RTOS 时钟监视读取', '运行期只读',
       'evidence/dtb_key_props.csv；GPL clk-milbeaut.c', '◆')
RELROW('HW-9195', 'INTID 默认描述符表（448×0x38 @RTOS file 0x1866F0）',
       '静态镜像（链接期常量）',
       'app 安装器 0xBB5D80（descriptor_lookup i=0..447 → irq_attach）',
       '每次 boot 安装 330 项（118 项跳过）',
       'evidence/rtos_intid_table.csv；evidence/app_irq_installer_disasm.txt', '◆')
RELROW('HW-9202', 'irq_attach 调用', 'app 安装器 0xBB5D80 → SVC trampoline app 0x8FC → RTOS SVC 0x80430200 → 0x10F97FFD0',
       'RTOS 一级表 0x117D2CA98[INTID] 与二级表 0x117D2A850[INTID]',
       'boot 安装；运行期被 IRQ 入口读',
       'evidence/app_irq_installer_disasm.txt；34-irq-installer §1', '◆')
RELROW('HW-9206', 'IRQ 安装后的 GIC 路由', 'app 0xBB5E80（GICD_IGROUPR + GICD_IROUTER）',
       'GIC distributor 0xD000000', '安装/使能时', 'evidence/app_gic_program_disasm.txt', '◆')
RELROW('HW-9204', '每 INTID 句柄 stub', '静态 stub 数组 app 0xBB5F80+i*0xF0（0x30 尾部+0xC0 上下文）',
       '硬件 IRQ → RTOS 二级表 → app handler stub → callback(+0x30)',
       '运行期每次中断', 'evidence/app_intid_stub_samples.txt', '◆')
RELROW('HW-9212', 'NoC 初始化记录', 'RTOS init（6×12 B @file 0x130C58）',
       'NoC range/bank 寄存器（运行期映射，地址 ○）', 'boot 一次',
       'evidence/rtos_noc_init.csv；453 E33', '◇')
RELROW('SW-9001', 'B 表 127×0x68 任务派发表', '静态镜像（链接期常量）',
       'RTOS 任务创建/启动（T-Kernel init，◇）', 'boot 创建任务时',
       'evidence/rtos_b_tasks.csv', '◆')
RELROW('SW-9011', 'SVC 服务入口桩（RTOS +0x33000 一带）', 'app 任务代码（经 RTOS API 桩/函数指针，◇）',
       'SVC 总派发器 0x10F95AE80 → #6 入口 0x10F95A6E8', '每次 T-Kernel API 调用',
       'evidence/rtos_svc_sites.csv', '◆')
RELROW('SW-9016', 'SVC 功能分派表 127×8 B', '静态镜像 file 0x342F0',
       'SVC#6 入口按功能号索引后 blr', '每次 service call',
       'evidence/rtos_svc_table.csv', '◆')
RELROW('SW-9021', 'IPCUS→IPCU 发送', 'IPCUS0..23（app 0xAB6900）→ DD_IPCU_Ctrl/Start',
       'IPCU 窗口 0xC851000+0x100+unit*0x1000+mb*0x80（+0x00/+0x04/+0x10/+0x20/+0x40）',
       '每个 IPCUS 死循环组一条消息', 'evidence/app_ipcu_disasm.txt', '◆')
RELROW('SW-9032', 'IPCU 发送触发', 'DD_IPCU_Start（app 0xAF2EE0+）写 win+0x08=1',
       'IPCU 硬件发送引擎（◇）', '每消息一次', 'evidence/app_ipcu_disasm.txt', '◆')
RELROW('SW-9038', 'IPCUR 接收', 'IPCU win+0x30/0x38（ACK/已收位图）→ RTOS 事件',
       'IPCUR0..23（app 0xAB67D0）→ 回调数组 → DD_IPCU_Recv/Ack',
       '每收到一条消息', 'R443 61-ipcu §3；evidence/app_ipcu_disasm.txt', '◆')
RELROW('SW-9040', 'ipcufs 共享内存', 'loader1 T2（PA 0x4_AC000000）',
       'Linux ipcufs 内核驱动（sn_ipcufs_probe 等）', 'ipcufs mount/enable 时',
       'evidence/dtb_key_props.csv；kernel kallsyms', '◆')
RELROW('SW-9042', 'RTOS 资源表 A4（330×0x28）', '静态镜像 file 0xA6728',
       '资源管理器/驱动按 ID 取记录（运行期，◇）', 'boot/驱动 probe',
       'evidence/rtos_resources.csv', '◆')
RELROW('HW-9120', 'DD_PMU_PD_On 调用点①', 'app site 0x525E1C（w0=25）',
       'DD_PMU_PD_On → PMU', '运行期', 'evidence/app_pmu_callers.csv', '◆')
RELROW('HW-9124', 'DD_PMU_PD_On 调用点②（ISP 前端）', 'app 0xE111XX..（PD=15/8/12/3/14/5/16/10）',
       'DD_PMU_PD_On → PMU', '运行期按模式', 'evidence/app_pmu_callers.csv', '◆')

RELROW('HW-9107', 'PMU 状态位图 0x0DFFF018', 'PMU 硬件',
       'loader1 PD 初始化（决定 ON/OFF 掩码）', 'boot 一次',
       'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆')
RELROW('HW-9109', 'PMU 通路使能 0x0DFFF010', 'loader1 0x0820182C（0x30）',
       'PMU ON/OFF 通路', '每轮命令一次', 'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆')
RELROW('HW-9112', 'CCU 握手门', 'loader1 T1 应用器',
       '0xD153080 / 0xD154030 / 0xDFFE030（bit 清零等待）', '应用对应表项时',
       'evidence/loader1_pd_init_t1_applier_disasm.txt', '◆')
RELROW('HW-9114', 'boot-mode latch 0x0DFF4004', 'loader1 0x08200C70（读 0xD151014 bits12:10）',
       'boot 后续阶段/RTOS（◇ 读者未定位）', 'boot 一次',
       'evidence/loader1_ipc_t2_disasm.txt', '◆')
RELROW('HW-9195', 'INTID 描述符表 handler 列', '静态镜像',
       'RTOS 二级表 0x117D2A850[INTID]（irq_attach 写入后由分发器读）',
       'install 后每次中断', 'evidence/rtos_intid_table.csv；34-irq-installer §2', '◆')
RELROW('HW-9205', 'INTID wrapper→callback', 'static wrapper tail（mov w0,#INTID+1 → descriptor_lookup）',
       'app callback thunk 16 B 数组 0x10CC800+n*0x10', '每次中断',
       'evidence/app_intid_stub_samples.txt', '◆')
RELROW('SW-9005', '任务栈大小（B 表 +0x10）', '静态镜像 B 表',
       'T-Kernel 任务创建（TCB +0x38=+0x2000，◇ 由 236-b 真机 dump 反推）', 'boot 创建任务',
       'evidence/rtos_b_tasks_summary.txt；R236-b', '◇')
RELROW('SW-9014', 'SVC 立即数→派发分支', 'app/RTOS 服务桩（svc #6/#7/#8/#9/#4）',
       'RTOS SVC 总派发器 0x10F95AE80（读 ESR[24:0]）', '每次 SVC 异常',
       'evidence/rtos_svc_sites.csv', '◆')
RELROW('SW-9027', 'IPCU 36 B 载荷', 'DD_IPCU_Ctrl 从 ipcu_mng+0x10 拷贝',
       'IPCU 窗口 +0x40..0x63（硬件）', '每次发送', 'evidence/app_ipcu_disasm.txt', '◆')
RELROW('SW-9036', 'IPCU 每邮箱状态 0x24 B', 'DD_IPCU_Ctrl memset(0x11EBAFF48+unit*0x120+mb*0x24,0,0x24)',
       'DD_IPCU_Start/Recv（同一状态区，◇ 具体字段未拆）', '每消息前清/后读',
       'evidence/app_ipcu_disasm.txt', '◆')
RELROW('HW-9189', 'CHIPTOP 复位信号', 'SoC/loader1（0xD150000 页写者）',
       'eMMC 控制器（EMMEINTS），◇', '复位时机',
       'R443 §6.2（引 reset-milbeaut）', '◇')

# ------------------------------------------------------------------ graph.json
def node(nid, lane, seq, label, sub, addr, kind, rows):
    return {'id': nid, 'lane': lane, 'seq': seq, 'label': label, 'sub': sub,
            'addr': addr, 'kind': kind, 'rows': rows}


graph = [
    {
        'workflow': 'WF03',
        'title': '内存与地址空间：PA/VA、carveout、IPC 共享内存、T2 描述块',
        'summary': 'T1 的 PA 目标表（T1[0] loader1；T1[1..7] 消费者 ○，C24）与 PA 0x4_AC000000 的 T2 IPC 描述块；RTOS BSS/TCB 池在其后；Linux 只拿到 0x4_03700000 起的 160 MiB 窗口',
        'lanes': ['HW', 'BOOTROM', 'EL3', 'RTOS', 'LINUX'],
        'nodes': [
            node('wf03-01', 'HW', 1, 'DRAM 物理空间', '8 GiB，已用低 2 GiB', '0x4_00000000–0x4_7FFFFFFF', 'hw', ['HW-9022']),
            node('wf03-02', 'EL3', 2, 'loader1 读 program T1', '8×32 B 子镜像表', '0x0820CFF0 / NAND 0x80000', 'boot', ['HW-9020', 'HW-9021']),
            node('wf03-03', 'EL3', 3, 'T1 子镜像落位', 'T1[0] loader1；T1[1..7] 消费者 ○（C24）', '0x4_00180000 … 0x4_016A0000', 'boot', ['HW-9015', 'HW-9016', 'HW-9017', 'HW-9018', 'HW-9019']),
            node('wf03-04', 'EL3', 4, '写 T2 IPC 描述块', '9×8 B @PA 0x4_AC000000', '0x08200464', 'boot', ['HW-9001', 'HW-9003']),
            node('wf03-05', 'RTOS', 5, 'RTOS 镜像+BSS', '1.65 MiB 镜像 + 54.92 MiB BSS', '0x4_0F926000 / 0x4_1464EE20–0x4_17D3A5F0', 'kernel', ['HW-9024', 'HW-9025', 'HW-9026']),
            node('wf03-06', 'RTOS', 6, 'TCB/栈池（运行期）', 'BSS 内对象', '0x4_17D7D2B0（○ 运行期）', 'kernel', ['SW-9010']),
            node('wf03-07', 'LINUX', 7, 'Linux 160 MiB 窗口', '/memory@4,03700000 + slram0/1', '0x4_03700000–0x4_0D700000', 'kernel', ['HW-9022', 'HW-9023']),
            node('wf03-08', 'LINUX', 8, 'ipcufs 映射 T2 页', '/snipcufs_rtos reg=0x4AC000008', '0x4_AC000000', 'driver', ['HW-9013', 'HW-9014']),
        ],
        'edges': [
            {'from': 'wf03-01', 'to': 'wf03-02', 'label': 'T1 读'},
            {'from': 'wf03-02', 'to': 'wf03-03', 'label': 'DMA'},
            {'from': 'wf03-03', 'to': 'wf03-04', 'label': '建共享内存'},
            {'from': 'wf03-03', 'to': 'wf03-05', 'label': 'RTOS 落位'},
            {'from': 'wf03-05', 'to': 'wf03-06', 'label': 'BSS 内分配'},
            {'from': 'wf03-01', 'to': 'wf03-07', 'label': 'DTB memory'},
            {'from': 'wf03-04', 'to': 'wf03-08', 'label': 'DTB ipcufs'},
        ],
    },
    {
        'workflow': 'WF04',
        'title': '时钟/复位/电源/中断/GPIO',
        'summary': 'loader1 用 T1/T2 两张写表交付 CCU/misc_top/PMU 初态；运行期 app 通过 DD_PMU 调 PD；IRQ 由 app 安装器把 RTOS 静态 448 项描述符装入两级表并编 GIC 路由',
        'lanes': ['HW', 'EL3', 'RTOS', 'LINUX'],
        'nodes': [
            node('wf04-01', 'EL3', 1, 'T1/T2 表应用', 'T1=122 项 CCU/PMU；T2=207 项 misc_top', '0x082020A8 → 0x082016A8/0x08201604', 'boot', ['HW-9101', 'HW-9102', 'HW-9103', 'HW-9104']),
            node('wf04-02', 'EL3', 2, 'PD 初始化', '19 项名单+ON/OFF 掩码+0xAA00 命令', '0x082016A8', 'boot', ['HW-9105', 'HW-9106', 'HW-9107', 'HW-9108', 'HW-9109', 'HW-9110', 'HW-9111']),
            node('wf04-03', 'HW', 3, 'PMU 寄存器页', '0x0DFFF000–0x0DFFF0A0', '0x0DFFF018/020/040/00C', 'hw', ['HW-9110', 'HW-9111']),
            node('wf04-04', 'RTOS', 4, 'DD_PMU 运行期', 'On/Off/Get_Status + 26 调用点', '0x1_1D5298B0/0x1D529610/0x1D529510', 'driver', ['HW-9115', 'HW-9116', 'HW-9117']),
            node('wf04-05', 'HW', 5, 'CCU 0xD152000', 'PLL/gate/div 由 bootloader 定', '0xD152000+0x3000', 'hw', ['HW-9175', 'HW-9177', 'HW-9179']),
            node('wf04-06', 'RTOS', 6, 'CCU 监视读', '100 MHz/(div+1)', '0x0DFFE100/110/140/150', 'kernel', ['HW-9183', 'HW-9184', 'HW-9185', 'HW-9186']),
            node('wf04-07', 'HW', 7, 'GIC distributor/redistributor', 'GICv3', '0x0D000000/0x0D080000', 'hw', ['HW-9193', 'HW-9194']),
            node('wf04-08', 'RTOS', 8, 'INTID 描述符表', '448×0x38 B 静态默认表', '0x1_0FAAC6F0', 'kernel', ['HW-9195', 'HW-9196', 'HW-9197', 'HW-9198', 'HW-9200']),
            node('wf04-09', 'RTOS', 9, 'app IRQ 安装器', '448 循环/跳 118/安装 330/编 GIC', '0x1_1D5EBF80 (file 0xBB5D80)', 'app', ['HW-9202', 'HW-9204', 'HW-9206', 'HW-9207']),
            node('wf04-10', 'RTOS', 10, '两级 IRQ 表', '一级 0x117D2CA98 / 二级 0x117D2A850', 'BSS 运行期', 'kernel', ['HW-9202']),
            node('wf04-11', 'RTOS', 11, 'MCEIS 记录', '24 条 IM 对象（非 IRQ 号）', '0x1_0F9CE8B0', 'driver', ['HW-9209', 'HW-9210', 'HW-9211']),
        ],
        'edges': [
            {'from': 'wf04-01', 'to': 'wf04-05', 'label': 'CCU 写'},
            {'from': 'wf04-01', 'to': 'wf04-02', 'label': 'T1 内 PD 分支'},
            {'from': 'wf04-02', 'to': 'wf04-03', 'label': '掩码/命令'},
            {'from': 'wf04-04', 'to': 'wf04-03', 'label': '运行期 On/Off'},
            {'from': 'wf04-05', 'to': 'wf04-06', 'label': '监视寄存器'},
            {'from': 'wf04-08', 'to': 'wf04-09', 'label': '描述符表'},
            {'from': 'wf04-09', 'to': 'wf04-10', 'label': 'irq_attach SVC 0x80430200'},
            {'from': 'wf04-10', 'to': 'wf04-07', 'label': 'GIC IAR/EOI'},
            {'from': 'wf04-09', 'to': 'wf04-07', 'label': 'IGROUPR/IROUTER'},
        ],
    },
    {
        'workflow': 'WF14',
        'title': 'RTOS 内核与服务：T-Kernel 任务/SVC/IPCU 邮箱',
        'summary': '126 个命名任务全部落在 app，经 RTOS 内 T-Kernel API 桩（SVC#6 + 0x80MMFF00 服务码 + 127 项功能表）调用内核；IPCU 是 3 unit×8 箱的 0x38 B 消息头邮箱，IPCUS/IPCUR 各 24 任务收发自闭环',
        'lanes': ['RTOS', 'USER', 'LINUX'],
        'nodes': [
            node('wf14-01', 'RTOS', 1, 'B 表任务派发表', '126 任务 + KEY', '0x1_0F9D0B00', 'kernel', ['SW-9001', 'SW-9002', 'SW-9003', 'SW-9004']),
            node('wf14-02', 'USER', 2, 'app 任务入口', '126/126 在 compress_pr', '0x1_1D…', 'app', ['SW-9002']),
            node('wf14-03', 'RTOS', 3, 'SVC 站/服务码', '146 站；84 有效码 0x80MMFF00', 'rtos +0x32C60..0x34000', 'kernel', ['SW-9011', 'SW-9012', 'SW-9013']),
            node('wf14-04', 'RTOS', 4, 'SVC 总派发/功能表', 'ESR→6/7/8/9/4；表 127×8', '0x1_0F95AE80 / 0x1_0F95A2F0', 'kernel', ['SW-9014', 'SW-9016', 'SW-9017']),
            node('wf14-05', 'RTOS', 5, 'T-Kernel 内核', '任务/信号量/邮箱/内存池 API', 'rtos 0x10F95…', 'kernel', ['SW-9044', 'SW-9045']),
            node('wf14-06', 'RTOS', 6, 'IPCU 邮箱硬件', '3 unit×8 mb×0x80 B 窗', '0xC851000+0x100+unit*0x1000+mb*0x80', 'hw', ['SW-9029', 'SW-9030', 'SW-9032', 'SW-9033']),
            node('wf14-07', 'USER', 7, 'IPCUS0..23 发送', '16 B 载荷', 'app 0xAB6900', 'app', ['SW-9037', 'SW-9021']),
            node('wf14-08', 'USER', 8, 'IPCUR0..23 接收', '中断→回调→ACK', 'app 0xAB67D0', 'app', ['SW-9038']),
            node('wf14-09', 'LINUX', 9, 'ipcufs/IPCU 边界', 'Linux 侧 24 个 snrtos 节点 disabled', '0x4_AC000008', 'driver', ['SW-9040', 'SW-9041']),
        ],
        'edges': [
            {'from': 'wf14-01', 'to': 'wf14-02', 'label': 'entry VA'},
            {'from': 'wf14-02', 'to': 'wf14-03', 'label': 'API 桩'},
            {'from': 'wf14-03', 'to': 'wf14-04', 'label': 'SVC #6'},
            {'from': 'wf14-04', 'to': 'wf14-05', 'label': 'blr handler'},
            {'from': 'wf14-07', 'to': 'wf14-06', 'label': 'Ctrl/Start'},
            {'from': 'wf14-06', 'to': 'wf14-08', 'label': '事件/ACK'},
            {'from': 'wf14-05', 'to': 'wf14-07', 'label': '任务调度'},
            {'from': 'wf14-09', 'to': 'wf14-08', 'label': '（边界，未证实）'},
        ],
    },
]


def main():
    assert len(ROWS) >= 60, len(ROWS)
    with open(os.path.join(CORE, 'rows.csv'), 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f)
        w.writerow(['rid', 'workflow', 'stage_seq', 'stage', 'lane', 'layer',
                    'component', 'file_offset', 'length', 'va', 'pa', 'register',
                    'bits', 'value', 'meaning', 'evidence', 'confidence', 'tags'])
        for r in ROWS:
            w.writerow(r)
    with open(os.path.join(CORE, 'relations.csv'), 'w', newline='', encoding='utf-8') as f:
        w = csv.writer(f)
        w.writerow(['rid', 'subject', 'writer', 'reader', 'condition', 'evidence', 'confidence'])
        for r in REL:
            w.writerow(r)
    with open(os.path.join(CORE, 'graph.json'), 'w', encoding='utf-8') as f:
        json.dump(graph, f, ensure_ascii=False, indent=1)
    from collections import Counter
    conf = Counter(r[16] for r in ROWS)
    wf = Counter(r[1] for r in ROWS)
    print('rows', len(ROWS), 'conf', dict(conf), 'wf', dict(wf))
    print('relations', len(REL))
    print('graph workflows', [g['workflow'] for g in graph])


if __name__ == '__main__':
    main()
