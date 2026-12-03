# -*- coding: utf-8 -*-
"""Disassemble the S5M2X AF centre-crop consumer at 0x1_1CD7CC64."""
import capstone
from pathlib import Path

APP = Path(r"local-work/compress_pr_app.bin")
BASE = 0x1_1CA36000
TARGET = 0x1_1CD7CC64


def main():
    code = APP.read_bytes()
    print("app bytes", len(code), "mapped end 0x%X" % (BASE + len(code)))
    off = TARGET - BASE
    print("file offset 0x%X" % off)
    start = TARGET - 0x60
    blob = code[off - 0x60:off + 0xC0]
    md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    md.detail = True
    for ins in md.disasm(blob, start):
        mark = "  <== 0x56A0 read" if "0x16a0" in ins.op_str else ""
        print("0x%X  %-8s %s%s" % (ins.address, ins.mnemonic, ins.op_str, mark))
        if ins.address > TARGET + 0x80:
            break


if __name__ == "__main__":
    main()
