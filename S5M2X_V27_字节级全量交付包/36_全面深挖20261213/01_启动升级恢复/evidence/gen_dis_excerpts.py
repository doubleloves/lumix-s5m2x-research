#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""生成 evidence/dis_boot_chain.txt：本次新增结论对应的逐指令反汇编摘录（可复跑）。
用法：python3 gen_dis_excerpts.py
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from a64 import dis  # noqa: E402

ROOT = "<workspace>"
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "dis_boot_chain.txt")

SECTIONS = [
    # (kind, file_off, size, title)
    ("boot", 0x1E0, 0xB0, "loader1 EL3 入口/按核分发（VBAR 之前）"),
    ("boot", 0x408, 0x50, "core1/2 eret EL1 路径（ELR=[0x08400200]）"),
    ("boot", 0x20A8, 0x220, "loader1 main：T1 读 → 冷/热 RTOS 载入 → compress_pr 头/载荷 → 交接"),
    ("boot", 0x1550, 0x50, "boot mode 来源 0x08201550"),
    ("boot", 0x1D84, 0x70, "core3 下一级交接写入 0x084001F0/F8（U-Boot entry）"),
    ("boot", 0x1DF4, 0x60, "core0/1/2 交接写入 0x08400200（RTOS entry）+ eret"),
    ("boot", 0xB3D0, 0x30, "EL3→下一级通用交接 0x0820B3D0"),
    ("boot", 0xB468, 0x60, "core3 冷启动路径：读 0x084001F8/F0"),
    ("boot", 0xBF70, 0x40, "EL3 park 服务：写 quickboot 魔数对并 wfi（魔数写者）"),
    ("boot", 0xBDFC, 0x60, "EL3 SMC 分发尾/cmd 处理（含 0xD151244=8/0xD150424=0x80000 写）"),
    ("rtos", 0x32060, 0x80, "RTOS compress_pr LZ4 loader：读 PA 0x4_00080100/104/108 → 门控/解压/入口"),
    ("app", 0x7CF340, 0x160, "更新引擎 parse：读 0x200 头 + 'UPD\\0'/header+4/+8 校验 + 反相分支"),
    ("app", 0x7CFE40, 0x150, "记录取出：data_align>0x1FF → 92B 步长，否则 24B 步长"),
    ("app", 0x7D12C0, 0x140, "更新引擎入口：暂存区 0x4_2D0E0000 / limit / ctx"),
    ("app", 0x7D14AC, 0x150, "头部校验：format/strcmp/model/version/mode/crc/enc"),
    ("app", 0x7D15F4, 0xA0, "AES key 源 RTOS VA 0x1_0F9E6B90(16B) → ctx+0x60；verify 调用 0x7CF630"),
    ("app", 0x7CF630, 0x100, "组件校验入口：span/record 表 + CRC/enc 分流"),
    ("app", 0x7CE6B8, 0x90, "CRC/enc 分流：crc_mode 0/2/3，enc_mode 0/2/3"),
    ("app", 0x7D18A8, 0x50, "写记录前初始化：NAND 相对基址常量 0x80000（=UPD program.logical）"),
    ("app", 0x7D19F4, 0x120, "记录遍历（keep-alive 跳过表）"),
    ("app", 0x7D1C10, 0x130, "记录写：0x7E4DF0 / 0x7E4E40(逻辑偏移) + 进度 + 提交 0x1003460"),
    ("app", 0x7D1DBC, 0xD0, "eep_fix 特例保活：+0x1C020/+0x1C040/+0x17E00/+0x1FE00"),
    ("app", 0x7E4DF0, 0xA0, "写记录 A/B：size→512 向上取整 → 0x1003140(part 0)"),
    ("app", 0x1003140, 0x100, "分区写 0x1003140：分区表 dev+0x60、4×12B 项、范围校验、转 0x1101590"),
    ("app", 0x1101590, 0xD0, "FTL 扇区写：几何 struct +0x0C/+0x10/+0x18/+0x1C，越界 -2"),
    ("app", 0x1100380, 0x140, "FTL 块写：+0x14/+0x18/+0x1C 几何、0x10FFD60 页编程"),
    ("app", 0x988710, 0x120, "盲刷扫描入口：500×0x697 等待、身份填充、a: 探测、路径串、引擎调用"),
    ("app", 0x747410, 0x50, "盲刷条件1：prop(0x89)==1"),
    ("app", 0x771CE0, 0x60, "盲刷条件2：去抖 + 拨盘==3 + ADC(0x11)<=0x4D9 + prop(0x43)==0"),
    ("app", 0x770320, 0xB0, "拨盘 ADC 解码：6 个 ±0xDF 窗口 → 2/0/7/8/4/3"),
    ("app", 0x7F2C80, 0xC0, "prop() 入口：按 id&0xF000 分类，class0 → 表"),
    ("app", 0x7F2DF4, 0x40, "prop class0：value_table[id] → 描述符/指针表/bit/反相"),
    ("app", 0x131F40, 0x100, "app 写 quickboot 魔数 0xDEADCAFE0001BEEF → PA 0x4_00080C08"),
    ("app", 0x132040, 0x120, "app 重启状态机：清魔数 / 0x4_036FFFC 标记 / 0x7D27E0/0x7D29A0 loaders"),
    ("app", 0x7D2A80, 0x30, "对 PA 0x4_00080C00 的 cache 维护（0x9A0EA0）"),
]


def main():
    lines = ["# 443-deep-data/01-boot 逐指令证据摘录（自动生成，勿手改）",
             "# 地址口径: app VA=file+0x1_1CA36000 / PA=VA+0x3_00000000;",
             "# loader1 载荷 file0=PA 0x08200000; RTOS file0=VA 0x1_0F926000",
             ""]
    for kind, off, size, title in SECTIONS:
        lines.append(f"===== [{kind}] file 0x{off:X} +0x{size:X}  {title} =====")
        lines.extend(dis(kind, off, size))
        lines.append("")
    open(OUT, "w").write("\n".join(lines) + "\n")
    print("wrote", OUT, len(lines), "lines")


if __name__ == "__main__":
    main()
