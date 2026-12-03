# -*- coding: utf-8 -*-
"""P17: dump RTOS region around addrconv callers."""
import sys
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x40F926000
p = Path(r"work\unpacked\rtos\rtos.bin").read_bytes()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True
md.skipdata = True

a = int(sys.argv[1], 16)
b = int(sys.argv[2], 16)
for ins in md.disasm(p[a - BASE:b - BASE], a):
    print(f"{ins.address:011x}  {ins.bytes.hex():>8}  {ins.mnemonic:8} {ins.op_str}")
