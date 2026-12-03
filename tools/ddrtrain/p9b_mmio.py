# -*- coding: utf-8 -*-
"""P9b: constant propagation to build MMIO access map (robust shift handling)."""
import struct
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True
md.skipdata = True
insns = list(md.disasm(p, BASE))

def sh_of(op):
    try:
        s = op.shift
        if s.type != 0:
            return s.value
    except Exception:
        pass
    return 0

regs = {}
acc = []

WRITERS = {"ldr","ldrh","ldrb","ldrsw","ldur","ldurb","ldurh","adr","adrp","mrs",
           "lsl","lsr","asr","and","orr","eor","add","sub","subs","adds","mul","udiv",
           "csel","csinc","cset","csetm","ubfx","ubfiz","sbfx","mvn","tst","cmp","neg",
           "sxtw","sxtb","sxth","uxtw","bfi","bfxil","ccmp","ldp","ldnp","rev","clz"}

skipped = 0
processed = 0
for ins in insns:
    m = ins.mnemonic
    if ins.id == 0 or m.startswith(".byte"):
        skipped += 1
        continue
    processed += 1
    ops = ins.operands
    if ins.address in (0x082076ac, 0x082076b0, 0x082076b8):
        print("DBG", hex(ins.address), m, len(ops), "regs=", {k: hex(v) for k, v in regs.items() if k == 218})
    try:
        if m == "movz" and len(ops) == 2:
            regs[ops[0].reg] = (ops[1].imm & 0xFFFF) << sh_of(ops[1])
        elif m == "movk" and len(ops) == 2:
            r = ops[0].reg
            if r in regs:
                s = sh_of(ops[1])
                regs[r] = (regs[r] & ~(0xFFFF << s)) | ((ops[1].imm & 0xFFFF) << s)
        elif m == "mov" and len(ops) == 2 and ops[1].type == 2:
            regs[ops[0].reg] = ops[1].imm
        elif m == "orr" and len(ops) == 3 and ops[1].type == 1 and ops[2].type == 2:
            a = regs.get(ops[1].reg)
            s = sh_of(ops[2])
            if a is not None:
                regs[ops[0].reg] = a | ((ops[2].imm & 0xFFFFFFFF) << s)
        elif m == "add" and len(ops) == 3 and ops[1].type == 1 and ops[2].type == 2:
            a = regs.get(ops[1].reg)
            s = sh_of(ops[2])
            if a is not None:
                regs[ops[0].reg] = a + ((ops[2].imm & 0xFFFFFFFF) << s)
        elif m == "adrp" and len(ops) == 2:
            regs[ops[0].reg] = ops[1].imm
        elif m in ("str","strh","strb","strw","stur","sturh","sturb",
                   "ldr","ldrh","ldrb","ldrsw","ldur","ldurh","ldurb","ldrsh","ldursh") and len(ops) >= 2:
            mem = None
            try:
                if ops[1].type == 3:
                    mem = ops[1].mem
            except Exception as e:
                print("MEMERR", hex(ins.address), e)
            if ins.address == 0x082076b8:
                print("IN STR", mem, ops[1].type)
            if mem is not None and regs.get(mem.mem.base) is not None:
                acc.append((regs[mem.mem.base] + mem.mem.disp, ins.address, m))
                if ins.address == 0x082076b8:
                    print("HIT str at 0x82076b8 ->", hex(acc[-1][0]))
            if ops[0].type == 1 and m.startswith("ld"):
                regs.pop(ops[0].reg, None)
        else:
            if ops and ops[0].type == 1 and m in WRITERS:
                regs.pop(ops[0].reg, None)
    except Exception:
        pass
    if m in ("b","bl","br","blr","ret","cbz","cbnz","tbz","tbnz","eret"):
        regs = {}

seen = {}
print("DEBUG acc len =", len(acc), "processed", processed, "skipped", skipped, "total", len(insns))
for a, site, kind in acc:
    seen.setdefault(a, []).append((site, kind))

for a in sorted(seen):
    sites = seen[a]
    print(f"0x{a:011x}  n={len(sites):3d}  first@0x{sites[0][0]:08x} {sites[0][1]}")
