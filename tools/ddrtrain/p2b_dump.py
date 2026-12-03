# -*- coding: utf-8 -*-
"""P2b: dump with skipdata (tolerant)."""
import struct, sys
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x08200000
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True
md.skipdata = True

def dump(start, end, label=""):
    off = start - BASE
    code = p[off:end - BASE]
    print(f"\n===== {label} 0x{start:08x} - 0x{end:08x} =====")
    for ins in md.disasm(code, start):
        note = ""
        try:
            if ins.mnemonic in ("ldr", "ldrsw", "ldrb", "ldrh", "ldrsh", "prfm") and len(ins.operands) >= 2 and ins.operands[1].type == 3:
                m = ins.operands[1].mem
                if m.base == 0:
                    a = m.disp
                    note = f"   ; [0x{a:08x}]"
                    if BASE <= a < BASE + len(p):
                        note += " = 0x%016x" % struct.unpack_from("<Q", p, a - BASE)[0]
        except Exception:
            pass
        print(f"{ins.address:08x}  {ins.bytes.hex():>8}  {ins.mnemonic:8} {ins.op_str}{note}")

if __name__ == "__main__":
    dump(int(sys.argv[1], 16), int(sys.argv[2], 16), "region")
