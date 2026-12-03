# -*- coding: utf-8 -*-
"""P6: xref finder.
  p6.py bl <target>         -> list BL sites to target
  p6.py data <lo> <hi>      -> list adrp+add / ldr-literal refs into [lo,hi)
"""
import sys, struct
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True
md.skipdata = True
insns = list(md.disasm(p, BASE))
byaddr = {i.address: i for i in insns}

def bl_sites(target):
    out = []
    for i in insns:
        if i.mnemonic in ("bl", "b") and i.operands and i.operands[0].imm == target:
            out.append((i.address, i.mnemonic))
    return out

def data_refs(lo, hi):
    out = []
    for i in insns:
        if i.mnemonic == "adrp" and len(i.operands) >= 2:
            reg = i.operands[0].reg
            page = i.operands[1].imm
            if not (lo - 0x2000 <= page <= hi):
                continue
            a = i.address + 4
            for _ in range(10):
                j = byaddr.get(a)
                if j is None:
                    break
                if j.mnemonic in ("add", "ldr", "str", "ldrb", "ldrh", "strh", "strb") and j.operands:
                    if j.mnemonic == "add" and len(j.operands) == 3 and j.operands[0].reg == reg and j.operands[1].reg == reg:
                        t = page + j.operands[2].imm
                        out.append((i.address, j.address, t, "adrp+add"))
                        break
                    if j.operands[0].reg == reg and len(j.operands) > 1 and j.operands[1].type == 3:
                        m = j.operands[1].mem
                        if m.base == reg:
                            t = page + m.disp
                            out.append((i.address, j.address, t, "adrp+mem"))
                            break
                a += 4
    # ldr literal
    for i in insns:
        if i.mnemonic in ("ldr", "ldrb", "ldrh", "ldrsw") and len(i.operands) >= 2:
            try:
                m = i.operands[1].mem
                if m.base == 0 and lo <= m.disp < hi:
                    out.append((i.address, i.address, m.disp, "ldr-lit"))
            except Exception:
                pass
    return out

if __name__ == "__main__":
    if sys.argv[1] == "bl":
        t = int(sys.argv[2], 16)
        for a, m in bl_sites(t):
            print(f"{m} 0x{a:08x} -> 0x{t:08x}")
    else:
        lo = int(sys.argv[2], 16); hi = int(sys.argv[3], 16)
        for a, b, t, kind in data_refs(lo, hi):
            print(f"{kind:9s} 0x{a:08x} (insn 0x{b:08x}) -> 0x{t:08x}")
