# -*- coding: utf-8 -*-
"""P18: build artifacts: DDR region disassembly, opcode table, 0/F pattern analysis."""
import struct, json
from pathlib import Path
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

BASE = 0x08200000
OUT = Path(r"tools/ddrtrain")
p = Path(r"work\smcentry\bootmon_27_full.bin").read_bytes()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
md.detail = True
md.skipdata = True

# 1) annotated disassembly of the DDR region
lines = []
start, end = 0x08204400, 0x08204C90
for ins in md.disasm(p[start - BASE:end - BASE], start):
    note = ""
    try:
        if ins.mnemonic in ("ldr", "ldrh", "ldrb") and len(ins.operands) >= 2 and ins.operands[1].type == 3:
            m = ins.operands[1].mem
            if m.base == 0:
                a = m.disp
                note = f"   ; [0x{a:08x}]"
                if BASE <= a < BASE + len(p):
                    note += " = 0x%016x" % struct.unpack_from("<Q", p, a - BASE)[0]
    except Exception:
        pass
    lines.append(f"{ins.address:08x}  {ins.bytes.hex():>8}  {ins.mnemonic:8} {ins.op_str}{note}")
(OUT / "ddr_region_0x08204400_0x08204C90.dis").write_text("\n".join(lines), encoding="utf-8")
print("wrote ddr region dis,", len(lines), "insns")

# 2) opcode table
tbl = 0x0820dc08 - BASE
ops = []
for i in range(16):
    off = struct.unpack_from("<h", p, tbl + 2 * i)[0]
    ops.append({"opcode": i, "target": 0x082047c4 + off * 4})
(OUT / "opcode_table.json").write_text(json.dumps(ops, indent=1), encoding="utf-8")
for o in ops:
    print("opcode %2d -> 0x%08x" % (o["opcode"], o["target"]))

# 3) 0/F pattern check
samples = {
    0x00000000: 0x00000000, 0x10000000: 0x00000000,
    0x20000000: 0xFFFFFFFF, 0x30000000: 0xFFFFFFFF,
    0x40000000: 0xFFFFFFFF, 0x50000000: 0xFFFFFFFF,
    0x60000000: 0x00000000, 0x70000000: 0x00000000,
}
print("\n0/F analysis (upper word offset):")
for off, v in sorted(samples.items()):
    b30 = (off >> 30) & 1
    b29 = (off >> 29) & 1
    pred = 0xFFFFFFFF if (b30 ^ b29) else 0
    print(f"  +0x{off:08x}: read=0x{v:08X} b30={b30} b29={b29} xor={b30^b29} pred=0x{pred:08X} {'OK' if pred==v else 'MISMATCH'}")
