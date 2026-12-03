# -*- coding: utf-8 -*-
"""P1: locate ddrphy strings, find ADRP+ADD xrefs, dump DDR init function."""
import struct
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()

strings = [b"ddrphy_quickboot start", b"ddrphy_fulltraining start",
           b"ddrphy_exit_retention start", b"ddrphy NG", b"ddrphy OK"]
str_addrs = []
for s in strings:
    i = p.find(s)
    while i != -1:
        print(f"{s.decode():32s} file_off=0x{i:06x} addr=0x{BASE+i:08x}")
        str_addrs.append((s, BASE + i))
        i = p.find(s, i + 1)
print("len", len(p), hex(len(p)))

md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True
insns = list(md.disasm(p, BASE))
print("insns", len(insns))

# Build map: for each ADRP, record page; then find following ADD imm that lands on a string addr
adrp = {}   # addr -> page
xrefs = []
for idx, ins in enumerate(insns):
    if ins.mnemonic == "adrp":
        # operand: xN, #imm
        try:
            reg = ins.operands[0].reg
            imm = ins.operands[1].imm
        except Exception:
            continue
        adrp[ins.address] = (reg, imm, ins)
for idx, ins in enumerate(insns):
    for addr, (reg, page, ains) in adrp.items():
        if ins.address <= addr or ins.address - addr > 4 * 40:
            continue
        if ins.mnemonic not in ("add",):
            continue
        try:
            if ins.operands[0].reg != reg or ins.operands[1].reg != reg:
                continue
            target = page + ins.operands[2].imm
        except Exception:
            continue
        for s, sa in str_addrs:
            if target == sa:
                xrefs.append((addr, ins.address, s.decode(), target))
for x in xrefs:
    print("XREF adrp@0x%08x add@0x%08x -> %s (0x%08x)" % x)
