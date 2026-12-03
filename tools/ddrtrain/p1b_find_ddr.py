# -*- coding: utf-8 -*-
"""P1b: full sweep with skipdata; find refs to ddrphy strings (adrp+add, ldr literal, raw u64 ptrs)."""
import struct
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()

strings = [b"ddrphy_quickboot start", b"ddrphy_fulltraining start",
           b"ddrphy_exit_retention start", b"ddrphy NG", b"ddrphy OK"]
str_addrs = {}
for s in strings:
    i = p.find(s)
    while i != -1:
        str_addrs[BASE + i] = s.decode()
        i = p.find(s, i + 1)
print("string addrs:", {hex(k): v for k, v in str_addrs.items()})

md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True
md.skipdata = True
insns = list(md.disasm(p, BASE))
print("insns", len(insns), "last", hex(insns[-1].address) if insns else None)

# index by address
byaddr = {i.address: i for i in insns}

# 1) adrp + add pairs
n_adrp = 0
for i in insns:
    if i.mnemonic != "adrp":
        continue
    n_adrp += 1
print("adrp count", n_adrp)

hits = []
for i in insns:
    if i.mnemonic != "adrp" or len(i.operands) < 2:
        continue
    reg = i.operands[0].reg
    page = i.operands[1].imm
    # look ahead up to 8 instrs for add reg, reg, #imm
    a = i.address + 4
    for _ in range(8):
        j = byaddr.get(a)
        if j is None:
            break
        if j.mnemonic == "add" and len(j.operands) == 3:
            try:
                if j.operands[0].reg == reg and j.operands[1].reg == reg:
                    tgt = page + j.operands[2].imm
                    if tgt in str_addrs:
                        hits.append((i.address, j.address, tgt, str_addrs[tgt]))
            except Exception:
                pass
        a += 4
for h in hits:
    print("ADRP+ADD adrp@0x%08x add@0x%08x -> 0x%08x %s" % h)

# 2) raw u64 pointers to string addrs anywhere
raw = []
for off in range(0, len(p) - 7, 4):
    v = struct.unpack_from("<Q", p, off)[0]
    if v in str_addrs:
        raw.append((BASE + off, v))
for r in raw:
    print("RAWPTR @0x%08x -> 0x%08x %s" % (r[0], r[1], str_addrs[r[1]]))

# 3) ldr literal: check all ldr with memory operand whose address in file
for i in insns:
    if i.mnemonic not in ("ldr", "ldrb", "ldrh", "ldrsw"):
        continue
    try:
        mem = i.operands[1]
        if not mem.type == 3:  # ARM64_OP_MEM
            continue
        if mem.mem.base != 0:
            continue
        tgt = mem.mem.disp
        if tgt in str_addrs or tgt in range(BASE, BASE + len(p)):
            pass
    except Exception:
        pass
