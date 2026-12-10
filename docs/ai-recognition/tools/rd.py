#!/usr/bin/env python3
"""AI识别全景 只读分析工具：xref 扫描 + 反汇编 + 字符串（compress_pr_app.bin）。

用法:
  rd.py xref <hexoff> [<hexoff> ...]      # 找 ADRP+ADD / ADRP+LDR / 字面量 对该 file offset 的引用
  rd.py dis <hexstart> <hexend>           # 反汇编（带字符串/分支注释）
  rd.py str <hexstart> <hexend>           # 打印字符串
  rd.py grep <正则> [max]                  # 在字符串表里搜
"""
import re, struct, sys
import numpy as np
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM, CS_OP_IMM, CS_OP_REG

PATH = r"work/compress_pr_app.bin"
BASE = 0x11CA36000
DATA = open(PATH, 'rb').read()
WORDS = np.frombuffer(DATA[:len(DATA) // 4 * 4], dtype=np.uint32)
N = len(WORDS)

STR = {}
def _build():
    for m in re.finditer(rb'[ -~]{4,}', DATA):
        STR[m.start()] = m.group().decode('latin1')
_build()

MD = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
MD.detail = True


def str_at(off):
    return STR.get(off)


def adrp_targets():
    """返回 dict: 指令 index -> (adrp 结果页基)"""
    w = WORDS
    out = {}
    idx = np.nonzero((w & 0x9F000000) == 0x90000000)[0]
    for i in idx:
        x = int(w[i])
        immhi = (x >> 5) & 0x7FFFF
        immlo = (x >> 29) & 0x3
        imm = (immhi << 2) | immlo
        if imm & (1 << 20):
            imm -= 1 << 21
        rd = x & 0x1F
        pc = int(i) * 4
        out[int(i)] = ((pc & ~0xFFF) + (imm << 12), rd)
    return out


ADRP = adrp_targets()


def find_xrefs(off):
    """返回 [(insn_off, kind, extra)]"""
    res = []
    # ADRP + ADD/LDR 相邻（允许 1 条间隔）
    for i in sorted(ADRP):
        page, rd = ADRP[i]
        for j in (i + 1, i + 2):
            if j >= N:
                break
            x = int(WORDS[j])
            # add xd, xn, #imm12  (64-bit) 1001000100 imm12 Rn Rd
            if (x & 0xFF800000) == 0x91000000:
                rn = (x >> 5) & 0x1F
                if rn != rd:
                    continue
                imm = (x >> 10) & 0xFFF
                sh = (x >> 22) & 1
                if sh:
                    imm <<= 12
                tgt = page + imm
                if tgt == off:
                    res.append((int(j) * 4, 'adrp+add', int(i) * 4))
            # ldr xt, [xn, #imm12*8]
            elif (x & 0xFFC00000) == 0xF9400000:
                rn = (x >> 5) & 0x1F
                if rn != rd:
                    continue
                imm = ((x >> 10) & 0xFFF) * 8
                tgt = page + imm
                if tgt == off:
                    res.append((int(j) * 4, 'adrp+ldr', int(i) * 4))
            # ldr w t, [xn, #imm12*4]
            elif (x & 0xFFC00000) == 0xB9400000:
                rn = (x >> 5) & 0x1F
                if rn != rd:
                    continue
                imm = ((x >> 10) & 0xFFF) * 4
                tgt = page + imm
                if tgt == off:
                    res.append((int(j) * 4, 'adrp+ldrw', int(i) * 4))
    # 64 位字面量
    tgt_va = BASE + off
    for i in range(N - 1):
        if int(WORDS[i]) == (tgt_va & 0xFFFFFFFF) and int(WORDS[i + 1]) == (tgt_va >> 32):
            res.append((i * 4, 'lit64', None))
    return res


def annotate(start, end):
    chunk = DATA[start:min(end, len(DATA))]
    regs = {}
    for ins in MD.disasm(chunk, start):
        s = f"{ins.mnemonic:<9}{ins.op_str}"
        com = ''
        ops = ins.operands
        if ins.mnemonic == 'adrp' and len(ops) == 2:
            try:
                regs[ins.reg_name(ops[0].reg)] = ops[1].imm
            except Exception:
                pass
        elif ins.mnemonic == 'add' and len(ops) == 3 and ops[2].type == CS_OP_IMM:
            base = ins.reg_name(ops[1].reg)
            if base in regs:
                t = regs[base] + ops[2].imm
                s2 = str_at(t - BASE)
                com = f'; "{s2[:90]}"' if s2 else f'; -> off {t-BASE:#x}'
        elif ins.mnemonic == 'ldr' and len(ops) == 2:
            base = ins.reg_name(ops[1].mem.base) if ops[1].type == 5 else None
            if base in regs:
                t = regs[base] + ops[1].mem.disp
                if 0 <= t - BASE <= len(DATA) - 8:
                    p = struct.unpack_from('<Q', DATA, t - BASE)[0]
                    s2 = str_at(p - BASE) if BASE <= p < BASE + len(DATA) else None
                    com = f'; *{t-BASE:#x} -> "{s2[:70]}"' if s2 else f'; [off {t-BASE:#x}]'
        elif ins.mnemonic in ('bl', 'b', 'cbz', 'cbnz', 'tbz', 'tbnz') and ops:
            if ops[0].type == CS_OP_IMM:
                com = f'; {ops[0].imm:#x}'
        print(f"{ins.address:08x}: {s:<48}{com}")
    print()


def main():
    cmd = sys.argv[1]
    if cmd == 'xref':
        for a in sys.argv[2:]:
            off = int(a, 16)
            print(f"=== xref off {off:#x}  VA {BASE+off:#x}  str={str_at(off)!r}")
            for site, kind, base in find_xrefs(off):
                print(f"   {site:#08x}  {kind}  (adrp@{base:#x})" if base else f"   {site:#08x}  {kind}")
            print()
    elif cmd == 'dis':
        annotate(int(sys.argv[2], 16), int(sys.argv[3], 16))
    elif cmd == 'str':
        lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
        for m in re.finditer(rb'[ -~]{4,}', DATA[lo:hi]):
            print(hex(lo + m.start()), m.group().decode('latin1'))
    elif cmd == 'grep':
        rx = re.compile(sys.argv[2].encode())
        mx = int(sys.argv[3]) if len(sys.argv) > 3 else 200
        n = 0
        for off in sorted(STR):
            if rx.search(STR[off].encode()):
                print(hex(off), STR[off][:120])
                n += 1
                if n >= mx:
                    break
    else:
        print(__doc__)


if __name__ == '__main__':
    main()
