# -*- coding: utf-8 -*-
"""P12: disassemble RTOS boot stub (page table build) at 0x40F926220..0x40F9263C0."""
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x40F926000
p = Path(r"work\unpacked\rtos\rtos.bin").read_bytes()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True
md.skipdata = True

start, end = 0x40F926220, 0x40F9263C0
code = p[start - BASE:end - BASE]
for ins in md.disasm(code, start):
    print(f"{ins.address:011x}  {ins.bytes.hex():>8}  {ins.mnemonic:8} {ins.op_str}")
