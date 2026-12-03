# -*- coding: utf-8 -*-
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True
md.skipdata = True
target = 0x082076ac
for ins in md.disasm(p[target-BASE:target-BASE+0x20], target):
    print(hex(ins.address), ins.mnemonic, ins.op_str, "id=", ins.id)
    try:
        for i, o in enumerate(ins.operands):
            print("   op", i, "type", o.type, "reg", o.reg if o.type == 1 else "-", "imm", o.imm if o.type in (2, 3) else "-")
            if o.type == 3:
                print("      mem.base", o.mem.base, "disp", o.mem.disp)
    except Exception as e:
        print("   ERR", e)
