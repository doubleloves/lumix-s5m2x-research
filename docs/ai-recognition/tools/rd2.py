#!/usr/bin/env python3
"""列出 BL 调用者： rd2.py callers <hexoff> [<hexoff>...] ；rd2.py blall <lo> <hi> 列出区间内所有 BL 目标"""
import struct, sys
import numpy as np

PATH = r"work/compress_pr_app.bin"
BASE = 0x11CA36000
DATA = open(PATH, 'rb').read()
WORDS = np.frombuffer(DATA[:len(DATA) // 4 * 4], dtype=np.uint32)
N = len(WORDS)


def bl_pairs():
    w = WORDS
    idx = np.nonzero((w & 0xFC000000) == 0x94000000)[0]
    imm = (w[idx] & 0x03FFFFFF).astype(np.int64)
    imm = np.where(imm >= (1 << 25), imm - (1 << 26), imm)
    return idx.astype(np.int64) * 4, idx.astype(np.int64) * 4 + imm * 4


SITES, TGTS = bl_pairs()


def callers(t):
    m = TGTS == t
    return sorted(int(x) for x in SITES[m])


if __name__ == '__main__':
    cmd = sys.argv[1]
    if cmd == 'callers':
        for a in sys.argv[2:]:
            t = int(a, 16)
            cs = callers(t)
            print(f"{t:#08x}: {len(cs)} -> " + ' '.join(f'{c:#08x}' for c in cs))
    elif cmd == 'blall':
        lo, hi = int(sys.argv[2], 16), int(sys.argv[3], 16)
        m = (SITES >= lo) & (SITES < hi)
        for s, t in sorted(zip(SITES[m], TGTS[m])):
            print(f"{int(s):08x} bl {int(t):08x}")
