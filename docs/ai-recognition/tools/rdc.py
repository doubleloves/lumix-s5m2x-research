#!/usr/bin/env python3
"""组件通用只读工具（AI识别全景 · 116a 菜单线专用）

用法:
  rdc.py grep   <comp> <regex> [max]                ASCII 串扫描（>=4 可打印）
  rdc.py ctx    <comp> <hexoff> <len>               十六进制+ASCII 转储
  rdc.py xml    <comp> <hexoff> <len>               同 ctx，但按 XML 片段换行
  rdc.py xref   <comp> <hexoff> [...]               ADRP+ADD / ADRP+LDR / 8 字节字面量指向该 offset
  rdc.py dis    <comp> <hexstart> <hexend>          反汇编（带串注释）
  rdc.py tables <comp> <hexlo> <hexhi>              找 [hexlo,hexhi) 内的 8 字节指针并标注目标串
"""
import re, struct, sys, os
import numpy as np
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM, CS_OP_IMM, CS_OP_REG

COMPS = r"analysis\comps"
_cache = {}


def load(name):
    if name in _cache:
        return _cache[name]
    p = os.path.join(COMPS, name) if not os.path.isabs(name) else name
    data = open(p, "rb").read()
    words = np.frombuffer(data[:len(data) // 4 * 4], dtype=np.uint32)
    _cache[name] = (data, words)
    return data, words


def strings(data, minlen=4):
    out = {}
    for m in re.finditer(rb'[\x20-\x7e]{%d,}' % minlen, data):
        out[m.start()] = m.group().decode('latin1')
    return out


def _adrp(words):
    out = {}
    idx = np.nonzero((words & 0x9F000000) == 0x90000000)[0]
    for i in idx:
        x = int(words[i])
        immhi = (x >> 5) & 0x7FFFF
        immlo = (x >> 29) & 0x3
        imm = (immhi << 2) | immlo
        if imm & (1 << 20):
            imm -= 1 << 21
        rd = x & 0x1F
        pc = int(i) * 4
        out[int(i)] = ((pc & ~0xFFF) + (imm << 12), rd)
    return out


def find_xrefs(comp, off):
    data, words = load(comp)
    adrp = _adrp(words)
    N = len(words)
    res = []
    for i in sorted(adrp):
        page, rd = adrp[i]
        for j in (i + 1, i + 2):
            if j >= N:
                break
            x = int(words[j])
            if (x & 0xFF800000) == 0x91000000:
                rn = (x >> 5) & 0x1F
                if rn != rd:
                    continue
                imm = (x >> 10) & 0xFFF
                if (x >> 22) & 1:
                    imm <<= 12
                if page + imm == off:
                    res.append((int(j) * 4, 'adrp+add', int(i) * 4))
            elif (x & 0xFFC00000) == 0xF9400000:
                rn = (x >> 5) & 0x1F
                if rn != rd:
                    continue
                imm = ((x >> 10) & 0xFFF) * 8
                if page + imm == off:
                    res.append((int(j) * 4, 'adrp+ldr', int(i) * 4))
            elif (x & 0xFFC00000) == 0xB9400000:
                rn = (x >> 5) & 0x1F
                if rn != rd:
                    continue
                imm = ((x >> 10) & 0xFFF) * 4
                if page + imm == off:
                    res.append((int(j) * 4, 'adrp+ldrw', int(i) * 4))
    # 8 字节字面量（指针表）—— 需要已知基址；调用者用 --base 传，缺省按 page 对齐猜
    return res


def annotate(comp, start, end):
    data, _ = load(comp)
    STR = strings(data)
    md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
    md.detail = True
    chunk = data[start:min(end, len(data))]
    regs = {}
    for ins in md.disasm(chunk, start):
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
                com = f'; "{STR.get(t, "")[:90]}"' if t in STR else f'; -> off {t:#x}'
        elif ins.mnemonic == 'ldr' and len(ops) == 2 and ops[1].type == 5:
            base = ins.reg_name(ops[1].mem.base)
            if base in regs:
                t = regs[base] + ops[1].mem.disp
                if 0 <= t <= len(data) - 8:
                    p = struct.unpack_from('<Q', data, t)[0]
                    com = f'; [{t:#x}] -> {p:#x} "{STR.get(p, "")[:60]}"'
        elif ins.mnemonic in ('bl', 'b', 'cbz', 'cbnz', 'tbz', 'tbnz') and ops:
            if ops[0].type == CS_OP_IMM:
                com = f'; {ops[0].imm:#x}'
        print(f"{ins.address:08x}: {s:<46}{com}")
    print()


def dump_xml(comp, off, ln):
    data, _ = load(comp)
    s = data[off:off + ln].decode('latin1')
    s = re.sub(r'[\x00-\x08\x0b\x0c\x0e-\x1f]', '.', s)
    print(s)


def main():
    try:
        sys.stdout.reconfigure(encoding='utf-8', errors='replace')
    except Exception:
        pass
    cmd = sys.argv[1]
    comp = sys.argv[2]
    if cmd == 'grep':
        data, _ = load(comp)
        rx = re.compile(sys.argv[3].encode())
        mx = int(sys.argv[4]) if len(sys.argv) > 4 else 200
        n = 0
        for off, s in sorted(strings(data).items()):
            if rx.search(s.encode()):
                print(f"{off:#08x} {s[:150]}")
                n += 1
                if n >= mx:
                    break
    elif cmd in ('ctx', 'xml'):
        off = int(sys.argv[3], 16)
        ln = int(sys.argv[4], 16)
        data, _ = load(comp)
        if cmd == 'xml':
            dump_xml(comp, off, ln)
            return
        for i in range(off, min(off + ln, len(data)), 16):
            seg = data[i:i + 16]
            h = ' '.join(f"{x:02x}" for x in seg)
            a = ''.join(chr(x) if 32 <= x < 127 else '.' for x in seg)
            print(f"{i:08x}  {h:<48}  {a}")
    elif cmd == 'xref':
        for a in sys.argv[3:]:
            off = int(a, 16)
            print(f"=== xref {comp} off {off:#x}  str={strings(load(comp)[0]).get(off)!r}")
            for site, kind, base in find_xrefs(comp, off):
                print(f"   {site:#08x}  {kind}  (adrp@{base:#x})")
            print()
    elif cmd == 'dis':
        annotate(comp, int(sys.argv[3], 16), int(sys.argv[4], 16))
    elif cmd == 'tables':
        data, _ = load(comp)
        STR = strings(data)
        lo, hi = int(sys.argv[3], 16), int(sys.argv[4], 16)
        for i in range(lo, hi, 8):
            p = struct.unpack_from('<Q', data, i)[0]
            if 0 <= p < len(data) and p in STR:
                print(f"{i:08x}: -> {p:08x}  \"{STR[p][:100]}\"")
    else:
        print(__doc__)


if __name__ == '__main__':
    main()
