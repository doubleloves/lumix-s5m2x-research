# -*- coding: utf-8 -*-
"""P9: lightweight constant propagation over the whole boot monitor to list literal
addresses used as load/store bases (MMIO access map)."""
import struct
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True
md.skipdata = True
insns = list(md.disasm(p, BASE))

# first pass: collect branch targets (to reset state)
targets = set()
for i in insns:
    if i.mnemonic in ("b", "bl", "cbz", "cbnz", "tbz", "tbnz", "br", "blr") and i.operands:
        try:
            if i.operands[-1].type == 2 or i.operands[-1].type == 1:  # imm
                targets.add(i.operands[-1].imm)
        except Exception:
            pass
# also treat every instruction after a ret/br as boundary
targets.add(BASE)

regs = {}
acc = []   # (addr, insn, kind, value)

def const_of(op):
    # capstone: op.type 2 = IMM
    if op.type == 2:
        return op.imm & 0xFFFFFFFFFFFFFFFF
    if op.type == 1:  # REG
        return regs.get(op.reg)
    return None

prev = None
for ins in insns:
    if ins.address in targets and (prev is None or prev.mnemonic not in ("b",)):
        pass
    m = ins.mnemonic
    ops = ins.operands
    if m in ("b", "bl", "br", "blr", "ret", "cbz", "cbnz", "tbz", "tbnz") and ins.address + 4 in targets:
        regs = {}
    if m == "movz" and len(ops) == 2:
        v = const_of(ops[1])
        if v is not None:
            regs[ops[0].reg] = v
    elif m == "movk" and len(ops) == 2:
        sh = ops[1].shift
        v = const_of(ops[1])
        if v is not None and regs.get(ops[0].reg) is not None:
            regs[ops[0].reg] = (regs[ops[0].reg] & ~(0xFFFF << sh)) | (v << sh)
    elif m == "mov" and len(ops) == 2:
        v = const_of(ops[1])
        regs[ops[0].reg] = v
    elif m in ("orr", "add") and len(ops) == 3:
        a = const_of(ops[1]); b = const_of(ops[2])
        if a is not None and b is not None:
            regs[ops[0].reg] = (a | b) if m == "orr" else (a + b)
        else:
            regs.pop(ops[0].reg, None)
    elif m == "adrp" and len(ops) == 2:
        regs[ops[0].reg] = ops[1].imm
    elif m in ("str", "strh", "strb", "strw", "ldr", "ldrh", "ldrb", "ldrsw", "ldur", "stur") and len(ops) >= 2:
        try:
            mem = ops[1] if ops[1].type == 3 else None
        except Exception:
            mem = None
        if mem is not None and regs.get(mem.mem.base) is not None:
            addr = regs[mem.mem.base] + mem.mem.disp
            acc.append((addr & 0xFFFFFFFFFFFFFFFF, ins.address, m, ops[0].reg))
    else:
        if ops:
            for o in ops:
                pass
        # crude invalidation for anything else that writes a reg
        if m in ("ldr", "ldrh", "ldrb", "ldrsw", "ldur", "adr", "adrp", "mrs", "lsl", "lsr", "and", "orr", "add", "sub", "mul", "udiv", "csel", "ubfx", "ubfiz", "eor", "mvn", "tst", "cmp", "neg", "sxtw", "uxtw", "sbfx", "bfi", "bfxil", "cset", "csetm", "csinc", "ccmp", "subs", "adds"):
            try:
                if ops[0].type == 1:
                    regs.pop(ops[0].reg, None)
            except Exception:
                pass

# report sorted unique addresses
seen = {}
for a, site, kind, rt in acc:
    seen.setdefault(a, []).append((site, kind))

def region(a):
    top = a >> 32
    if top == 0:
        return "low"
    return f"0x{top:x}_"

for a in sorted(seen):
    sites = seen[a]
    print(f"0x{a:011x}  n={len(sites):3d}  first@0x{sites[0][0]:08x}")
