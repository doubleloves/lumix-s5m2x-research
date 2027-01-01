# -*- coding: utf-8 -*-
"""52 · 消费链 xref 扫描器（离线只读）。

用法:
  python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/52_消费链xref/xref_scan.py [--bin app|rtos|eep] [--dump-dir DIR] <target> [<target> ...]

target 语法:
  va:0x11d255658       绝对 VA（按二进制基址换算 file offset）
  file:0x81f658        文件偏移
  off:0x658            在指定 ADRP 页内（需 --page 0x11d255000）
  --page 0x11d255000   限定页内偏移搜索
  --callers 0x11d254a20  仅查 BL 调用者
  --ptr                只查 8 字节指针对（默认同时做 ADRP/ADD、literal、ALU）
"""
import argparse, struct, sys, os
from collections import defaultdict

try:
    import capstone
    from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM
    HAVE_CS = True
except Exception:
    HAVE_CS = False

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
BINS = {
    'app':  (os.path.join(ROOT, 'work', 'compress_pr_app.bin'), 0x11CA36000),
    'rtos': (os.path.join(ROOT, 'work', 'unpacked', 'rtos', 'rtos.bin'), 0x10F926000),
    'eep':  (os.path.join(ROOT, 'work', 'upd_tools', 'out', 'v27_plain', '18_eep_fix.bin'), 0x10F870000),
}


def sxt(v, bits):
    m = 1 << (bits - 1)
    return (v ^ m) - m


def load(name):
    path, base = BINS[name]
    data = open(path, 'rb').read()
    return data, base


def u32(data, off):
    return struct.unpack_from('<I', data, off)[0]


def u64(data, off):
    return struct.unpack_from('<Q', data, off)[0]


class Scanner:
    def __init__(self, data, base, name='app'):
        self.d = data
        self.B = base
        self.name = name
        self.n = len(data)
        self.words = struct.unpack('<%dI' % (self.n // 4), data[:self.n // 4 * 4])
        self.md = Cs(CS_ARCH_ARM64, CS_MODE_ARM) if HAVE_CS else None
        if self.md:
            self.md.detail = True

    # ---- raw scans ----
    def qword_hits(self, vals, align=8):
        """8/4-byte aligned qword equal one of vals (VA or raw)."""
        out = []
        vals = set(vals)
        for off in range(0, self.n - 8 + 1, align):
            q = struct.unpack_from('<Q', self.d, off)[0]
            if q in vals:
                out.append((off, q))
        return out

    def u32_hits(self, vals, align=4):
        out = []
        vals = set(vals)
        for off in range(0, self.n - 4 + 1, align):
            w = self.words[off // 4]
            if w in vals:
                out.append((off, w))
        return out

    # ---- ADRP ----
    def adrp_list(self):
        res = []
        W = self.words
        for i, w in enumerate(W):
            if (w & 0x9F000000) != 0x90000000:
                continue
            rd = w & 0x1F
            imm = (((w >> 5) & 0x7FFFF) << 2) | ((w >> 29) & 3)
            imm = sxt(imm, 21) << 12
            pc = self.B + i * 4
            page = (pc & ~0xFFF) + imm
            res.append((i * 4, rd, page))
        return res

    def br_info(self, w, off):
        """返回 ('bl'|'b'|'bcond'|'cbz'|'tbz', target_file_off or None)"""
        pc = self.B + off
        if (w & 0xFC000000) == 0x94000000:
            return 'bl', (pc + sxt(w & 0x3FFFFFF, 26) * 4) - self.B
        if (w & 0xFC000000) == 0x14000000:
            return 'b', (pc + sxt(w & 0x3FFFFFF, 26) * 4) - self.B
        if (w & 0xFF000010) == 0x54000000:
            return 'bcond', (pc + sxt((w >> 5) & 0x7FFFF, 19) * 4) - self.B
        if (w & 0x7E000000) == 0x34000000:
            return 'cbz', (pc + sxt((w >> 5) & 0x7FFFF, 19) * 4) - self.B
        if (w & 0x7E000000) == 0x35000000:
            return 'cbnz', (pc + sxt((w >> 5) & 0x7FFFF, 19) * 4) - self.B
        if (w & 0x7E000000) == 0x36000000:
            return 'tbz', (pc + sxt((w >> 5) & 0x3FFF, 14) * 4) - self.B
        if (w & 0x7E000000) == 0x37000000:
            return 'tbnz', (pc + sxt((w >> 5) & 0x3FFF, 14) * 4) - self.B
        return None, None

    def callers(self, target_va=None, target_file=None):
        """所有 BL/B/Bcond 到 target 的站点。"""
        out = []
        tgt_f = target_file if target_file is not None else target_va - self.B
        for i, w in enumerate(self.words):
            k, tf = self.br_info(w, i * 4)
            if tf == tgt_f:
                out.append((i * 4, k, self.B + i * 4))
        return out

    def follow_adrp(self, off, rd, page, targets, maxins=10):
        """跟踪 ADRP 之后最多 maxins 条指令，返回 (hit_off, hit_va, desc, insn_list)。
        targets: dict va -> label
        """
        hits = []
        if not self.md:
            return hits
        # disassemble a sliding window; capstone from off
        code = self.d[off: off + 4 * (maxins + 2)]
        insns = list(self.md.disasm(code, self.B + off))
        if not insns:
            return hits
        from capstone.arm64 import (ARM64_OP_REG, ARM64_OP_IMM, ARM64_OP_MEM,
                                    ARM64_SFT_LSL)
        def ridx(ins, regid):
            nm = ins.reg_name(regid)
            if not nm:
                return None
            if nm in ('sp', 'wsp'):
                return 31
            if nm[0] in 'xw' and nm[1:].isdigit():
                return int(nm[1:])
            return None

        regs = {rd: page}  # encoding index -> value
        for ins in insns:
            m = ins.mnemonic
            ops = ins.operands
            if m in ('bl', 'b', 'ret', 'br'):
                break
            if m in ('cbz', 'cbnz', 'tbz', 'tbnz') or m.startswith('b.'):
                continue
            # ADD/SUB immediate
            if m in ('add', 'sub') and len(ops) == 3 and ops[0].type == ARM64_OP_REG and ops[1].type == ARM64_OP_REG and ops[2].type == ARM64_OP_IMM:
                rn = ridx(ins, ops[1].reg)
                val = regs.get(rn)
                if val is not None:
                    scale = 1
                    if ops[2].shift and ops[2].shift.type == ARM64_SFT_LSL:
                        scale = 1 << ops[2].shift.value
                    v2 = val + (ops[2].imm * scale) * (1 if m == 'add' else -1)
                    rd2 = ridx(ins, ops[0].reg)
                    if rd2 is not None:
                        regs[rd2] = v2
                    if v2 in targets:
                        hits.append((off, ins.address, v2, targets[v2], m + ' ' + ins.op_str))
            # ADD/SUB register (e.g. add xN, xPage, xOff) - copy page value
            elif m in ('add', 'sub') and len(ops) == 3 and ops[0].type == ARM64_OP_REG and ops[1].type == ARM64_OP_REG and ops[2].type == ARM64_OP_REG:
                rn = ridx(ins, ops[1].reg)
                val = regs.get(rn)
                if val is not None:
                    # could be page+reg; keep as page+0 if second reg is imm-like; skip exact
                    pass
            # MOV reg
            elif m == 'mov' and len(ops) == 2 and ops[0].type == ARM64_OP_REG and ops[1].type == ARM64_OP_REG:
                rn = ridx(ins, ops[1].reg)
                if rn in regs:
                    regs[ridx(ins, ops[0].reg)] = regs[rn]
            # LDR/STR immediate (and ldp/stp)
            elif m in ('ldr', 'ldrb', 'ldrh', 'ldrsw', 'ldrsb', 'ldrsh', 'str', 'strb', 'strh', 'ldp', 'stp') and len(ops) >= 2 and ops[0].type == ARM64_OP_REG and ops[1].type == ARM64_OP_MEM:
                base_reg = ops[1].mem.base
                if base_reg == 0:
                    if m.startswith('ldr'):
                        lit = ins.address + ops[1].mem.disp
                        if self.B <= lit < self.B + self.n:
                            fo = lit - self.B
                            q = u64(self.d, fo)
                            if q in targets:
                                hits.append((fo, lit, q, targets[q], m + ' ' + ins.op_str + ' [lit]'))
                    continue
                b_idx = ridx(ins, base_reg)
                val = regs.get(b_idx)
                if val is None:
                    continue
                disp = ops[1].mem.disp
                for d2 in ([disp] if m not in ('ldp', 'stp') else [disp, disp + 8]):
                    addr = val + d2
                    if addr in targets:
                        hits.append((off, ins.address, addr, targets[addr], m + ' ' + ins.op_str))
        return hits

    def adrp_xrefs(self, targets, maxins=10):
        """targets: dict va->label"""
        pages = defaultdict(set)
        for va in targets:
            pages[va & ~0xFFF].add(va)
        res = []
        for off, rd, page in self.adrp_list():
            if page in pages:
                # filter: only run follow if page contains target
                hits = self.follow_adrp(off, rd, page, targets, maxins=maxins)
                res.extend(hits)
        # dedup
        seen = set()
        out = []
        for h in res:
            key = (h[0], h[1], h[2])
            if key in seen:
                continue
            seen.add(key)
            out.append(h)
        return out

    def disasm(self, off, size=32):
        if not self.md:
            return ''
        code = self.d[off:off + size]
        lines = []
        for ins in self.md.disasm(code, self.B + off):
            lines.append('%08X  %-8s %s' % (ins.address, ins.mnemonic, ins.op_str))
        return '\n'.join(lines)


def parse_target(t):
    if t.startswith('va:'):
        return ('va', int(t[3:], 0))
    if t.startswith('file:'):
        return ('file', int(t[5:], 0))
    if t.startswith('off:'):
        return ('off', int(t[4:], 0))
    return ('va', int(t, 0))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--bin', default='app', choices=list(BINS))
    ap.add_argument('--page', default=None, help='ADRP page (hex) for off: targets')
    ap.add_argument('--callers', default=None, help='function VA (hex) to list callers')
    ap.add_argument('--dump', type=int, default=40, help='context bytes to dump around hit')
    ap.add_argument('--maxins', type=int, default=10)
    ap.add_argument('--quiet', action='store_true')
    ap.add_argument('targets', nargs='*')
    args = ap.parse_args()

    data, base = load(args.bin)
    sc = Scanner(data, base, args.bin)
    print('# bin=%s size=%d base=%#x' % (args.bin, len(data), base))

    if args.callers:
        c = int(args.callers, 0)
        print('== callers of VA %#x (file %#x) ==' % (c, c - base))
        for off, kind, va in sc.callers(target_va=c):
            print('  %s @ file %#x / VA %#x' % (kind, off, va))
            print(sc.disasm(max(0, off - 8), 16))
        return

    targets = {}
    for t in args.targets:
        k, v = parse_target(t)
        if k == 'va':
            targets[v] = 'va:%#x' % v
        elif k == 'file':
            targets[base + v] = 'file:%#x (VA %#x)' % (v, base + v)
        elif k == 'off':
            if args.page is None:
                raise SystemExit('off: requires --page')
            targets[int(args.page, 0) + v] = 'page+%#x' % v
    if not targets:
        return

    # 1) ADRP/ADD/LDR xrefs
    print('\n== ADRP/ADD/LDR xrefs ==')
    hits = sc.adrp_xrefs(targets, maxins=args.maxins)
    for off, site, va, label, desc in hits:
        print('  target %s (%#x) <- %s @ file %#x VA %#x' % (label, va, desc, site - base, site))

    # 2) qword literal/pointer hits
    print('\n== qword hits (8B aligned; VA values) ==')
    qh = sc.qword_hits([v for v in targets if v >= base and v < base + len(data)])
    for off, q in qh:
        print('  qword %#x @ file %#x (VA %#x) label=%s' % (q, off, base + off, targets.get(q, '?')))

    # 3) raw file-offset / lower-32 hits (report only, filtered)
    print('\n== direct u32 offset hits (target file offsets low32) ==')
    for v, label in targets.items():
        fo = v - base
        for off, w in sc.u32_hits([fo & 0xFFFFFFFF], align=4):
            print('  u32 %#x @ file %#x label=%s' % (w, off, label))

    # 4) show context around ADRP sites
    if not args.quiet:
        print('\n== context ==')
        seen = set()
        for off, site, va, label, desc in hits:
            if site in seen:
                continue
            seen.add(site)
            print('--- %s @ file %#x (page hit %s) ---' % (desc, site - base, label))
            print(sc.disasm(max(0, (site - base) - 24), 64))


if __name__ == '__main__':
    main()
