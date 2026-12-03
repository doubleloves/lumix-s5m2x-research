# -*- coding: utf-8 -*-
"""P16: find code in rtos.bin that references addrconv strings, dump surrounding function."""
import struct
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x40F926000
p = Path(r"work\unpacked\rtos\rtos.bin").read_bytes()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True
md.skipdata = True
insns = list(md.disasm(p, BASE))
print("insns", len(insns))

# string addresses
strs = {}
for s in [b"iefw:[addrconv]region data config error", b"iefw:[addrconv]fw addr is out of",
          b"iefw:[addrconv]slave address config error", b"iefw:ADDRCOV ERROR : context check failed",
          b"iefw:[addrconv]noc setting error"]:
    i = p.find(s)
    print(s.decode(), "->", hex(BASE + i) if i >= 0 else "not found")
    if i >= 0:
        strs[BASE + i] = s.decode()

# find adrp+add to any of these (allow landing inside)
hits = []
for idx, ins in enumerate(insns):
    if ins.id == 0 or ins.mnemonic != "adrp" or len(ins.operands) < 2:
        continue
    reg = ins.operands[0].reg
    page = ins.operands[1].imm
    a = ins.address + 4
    for _ in range(8):
        j = None
        for k in range(idx + 1, min(idx + 9, len(insns))):
            if insns[k].address == a:
                j = insns[k]
                break
        if j is None:
            break
        if j.mnemonic == "add" and len(j.operands) == 3 and j.operands[0].reg == reg and j.operands[1].reg == reg:
            t = page + j.operands[2].imm
            for sa, name in strs.items():
                if t == sa:
                    hits.append((ins.address, j.address, t, name))
            break
        a += 4
for h in hits:
    print("XREF 0x%011x -> %s (0x%011x)" % (h[0], h[3], h[2]))
