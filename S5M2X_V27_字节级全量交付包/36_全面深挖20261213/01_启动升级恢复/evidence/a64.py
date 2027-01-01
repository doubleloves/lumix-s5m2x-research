#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""通用 AArch64 反汇编辅助：把 file 偏移换算成 VA/PA 后逐指令打印，BL/B 目标自动回填 file 偏移。
用法:
  python3 dis.py app 0x7D12C0:0x200
  python3 dis.py boot 0x28A8:0x120          # loader1 载荷（file 0 = PA 0x08200000）
  python3 dis.py rtos 0x32060:0x100         # rtos.bin（file 0 = VA 0x1_0F926000）
  python3 dis.py app --bltarget 0x7D12C0    # 扫描 app 内所有 BL 目标 = 0x7D12C0 的调用点
"""
import sys
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM
from capstone.arm64 import ARM64_OP_IMM, ARM64_OP_MEM

ROOT = "<workspace>"
BASE = {
    # key: (path, file0_va, va_to_pa_delta)
    "app": (ROOT + "/work/compress_pr_app.bin", 0x11CA36000, 0x300000000),
    "boot": (ROOT + "/work/smcentry/bootmon_27_full.bin", 0x08200000, 0),
    "rtos": (ROOT + "/work/upd_tools/out/v27_plain/05_program.bin", None, None),
}
# rtos 特殊：program#0 在 05_program.bin 的 file 0x200 起
CACHE = {}


def load(kind):
    if kind in CACHE:
        return CACHE[kind]
    if kind == "rtos":
        d = open(ROOT + "/work/upd_tools/out/v27_plain/05_program.bin", "rb").read()
        # 子镜像 0：program file 0x200 起，size 0x1A5A00
        buf = d[0x200:]
        base_va = 0x10F926000
        CACHE[kind] = (buf, base_va, 0x300000000)
    else:
        path, base_va, dpa = BASE[kind]
        buf = open(path, "rb").read()
        CACHE[kind] = (buf, base_va, dpa)
    return CACHE[kind]


def dis(kind, foff, size, compact=False):
    buf, base_va, dpa = load(kind)
    md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
    md.detail = True
    md.skipdata = True
    va0 = foff + base_va
    out = []
    for ins in md.disasm(buf[foff:foff + size], va0):
        f = ins.address - base_va
        line = f"{f:07X} {ins.address:011X}  {ins.mnemonic:8s} {ins.op_str}"
        if ins.mnemonic in ("bl", "b", "bl.any", "cbz", "cbnz", "tbz", "tbnz") or ins.mnemonic.startswith("b."):
            try:
                last = ins.operands[-1]
                if last.type == ARM64_OP_IMM:
                    t = last.imm
                    line += f"   ; -> file 0x{t-base_va:X} VA 0x{t:X}"
                    if dpa:
                        line += f" PA 0x{t+dpa:X}"
            except Exception:
                pass
        # adr/adrp
        if ins.mnemonic in ("adr", "adrp") and ins.operands:
            try:
                op = ins.operands[-1]
                if op.type == ARM64_OP_IMM:
                    t = op.imm
                    if ins.mnemonic == "adrp":
                        line += f"   ; page 0x{t:X} => file 0x{t-base_va:X}"
                    else:
                        line += f"   ; adr VA 0x{t:X} => file 0x{t-base_va:X}"
            except Exception:
                pass
        out.append(line)
    return out


def bl_targets(kind, target_va):
    """扫描 .text 全段，找出 BL 到 target_va 的调用点。"""
    buf, base_va, _ = load(kind)
    md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
    md.detail = True
    md.skipdata = True
    hits = []
    for ins in md.disasm(buf, base_va):
        if ins.mnemonic == "bl" and ins.operands and ins.operands[0].type == ARM64_OP_IMM:
            if ins.operands[0].imm == target_va:
                hits.append(ins.address - base_va)
    return hits


def main():
    kind = sys.argv[1]
    if sys.argv[2] == "--bltarget":
        tgt = int(sys.argv[3], 16)
        for h in bl_targets(kind, tgt):
            print(f"BL @ file 0x{h:X}  VA 0x{h+load(kind)[1]:X}")
        return
    spec = sys.argv[2]
    foff, size = spec.split(":")
    lines = dis(kind, int(foff, 16), int(size, 16))
    print(f"# {kind} file 0x{int(foff,16):X} +0x{int(size,16):X}")
    for l in lines:
        print(l)


if __name__ == "__main__":
    main()
