#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""WF07 audit: targeted disassembly + table checks (read-only)."""
import struct, os
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

ROOT = r"<workdir>"
APP = os.path.join(ROOT, r"work\compress_pr_app.bin")
EEP = os.path.join(ROOT, r"work\upd_tools\out\v27_plain\18_eep_fix.bin")
OUT = os.path.dirname(os.path.abspath(__file__))
app = open(APP, "rb").read()
eep = open(EEP, "rb").read()
BASE = 0x11CA36000  # app VA = BASE + file_offset

md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
log = []
def p(s=""):
    log.append(s)

def dis(name, off, size, note=""):
    p(""); p(f"--- {name}: file 0x{off:X} (VA 0x{BASE+off:X}) {note}")
    for ins in md.disasm(app[off:off+size], BASE + off):
        p(f"  {ins.address:011X}: {ins.mnemonic:8s} {ins.op_str}")

def q(off, n=8, fmt="<Q"):
    return struct.unpack_from(fmt, app, off)[0]

# ---- 1. 0x37C400 eep-PD-param reader ----
dis("1. 0x37C400 (claimed reads eep+0x5C20)", 0x37C400, 0x120)

# ---- 2. AF-0725 getters ----
dis("2a. 0x439108 (claimed getter of eep+0x32C pair)", 0x4390E0, 0xA0)
dis("2b. 0x43B5A8 (claimed getter of eep+0x32C pair)", 0x43B580, 0xA0)

# ---- 3. R2Y WBGA packer + literal ----
dis("3a. 0x587B00 (R2Y context fill)", 0x587B00, 0x120)
p(); p("3b. literal slots 0x587FB8-0x587FD8: " + " ".join(f"0x{q(0x587FB8+i*8):X}" for i in range(4)))
dis("3c. 0xE893D4 (flush side WBGA read)", 0xE893A0, 0x90)

# ---- 4. lens protocol ----
dis("4a. 0x748350 lens channel init", 0x748350, 0xC0)
dis("4b. 0x7486B0 lens read API", 0x7486B0, 0xA0)
dis("4c. 0x1005370 lens dispatcher", 0x1005370, 0x90)
dis("4d. 0x7F3D50 lens transport wrapper", 0x7F3D50, 0x60)
p(); p("4e. channel table VA 0x11EC7ECE0 -> file 0x%X; +12*4 value = %d, +0x30 value = %d" %
       (0x11EC7ECE0 - BASE, struct.unpack_from("<I", app, 0x11EC7ECE0 - BASE + 12*4)[0],
        struct.unpack_from("<I", app, 0x11EC7ECE0 - BASE + 0x30)[0]))
p("4f. 12.5 Mbaud constant 0xBEBC20 dec = %d" % 0xBEBC20)

# ---- 5. AWB locus/tint + gain affine ----
dis("5a. 0x4356B0 (locus/tint core) first 0x60", 0x4356B0, 0x60)
dis("5b. 0x435AC0 (temp->2gain affine) first 0x80", 0x435AC0, 0x80)
dis("5c. 0x435240 (B->mired) first 0x60", 0x435240, 0x60)

# ---- 6. AWB eep read sites cited by rows ----
for name, off in [("AF-0764 0x43AEA0", 0x43AEA0), ("AF-0765 0x43947C", 0x43947C),
                  ("AF-0766 0x434090", 0x434090), ("AF-0767 0x4404B8", 0x4404B8),
                  ("AF-0768 0x442560", 0x442560), ("AF-0769 0x433690", 0x433690),
                  ("AF-0763 0x434CF0", 0x434CF0)]:
    dis("6. " + name, off, 0x50)

# ---- 7. eep param block bytes ----
p(); p("7. EEP +0x5C22 neighbours: " + " ".join(f"{struct.unpack_from('<H', eep, 0x5C20+i*2)[0]}" for i in range(10)))

open(os.path.join(OUT, "verify_dis.out.txt"), "w", encoding="utf-8").write("\n".join(log))
print("written verify_dis.out.txt", len(log), "lines")
