# -*- coding: utf-8 -*-
"""Probe the app 'RCM dump' code at file 0xFD68FC and its literal/name pools.

Question: does 0x172844xx mean MMIO (32-bit PA, VA=PA like 0x0DFFF000) or
'DRAM PA 0x4_172844xx' as 08f claimed?  Read the code and the 67-name pool.
"""
import struct, sys
sys.stdout.reconfigure(encoding='utf-8')
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

APP = r'work\compress_pr_app.bin'
d = open(APP, 'rb').read()
BASE = 0x11CA36000


def va2f(va):
    return va - BASE


def dis(fo, n, label=''):
    print('=== %s file 0x%X VA 0x%X ===' % (label, fo, fo + BASE))
    md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
    code = d[fo:fo + n]
    for i in md.disasm(code, fo + BASE):
        print('0x%X: %-8s %s' % (i.address, i.mnemonic, i.op_str))


# 1) disassemble the dump routine start .. pointer pool start
dis(0xFD6800, 0x340, 'RCM dump region A')
dis(0xFD6B00, 0x40, 'RCM dump tail')
dis(0xFD68FC, 0x120, 'RCM dump core @0xFD68FC')

# 2) name pointer pool 0xFD6B38..0xFD6D50 (67 entries)
print('\n=== name pointer pool ===')
for i in range(70):
    off = 0xFD6B38 + i * 8
    p = struct.unpack_from('<Q', d, off)[0]
    fo = p - BASE
    s = ''
    if 0 <= fo < len(d):
        end = d.find(b'\x00', fo)
        s = d[fo:end].decode('latin1', 'replace')
    print('%2d slot 0x%X -> 0x%X (file 0x%X) %s' % (i, off, p, fo, s))

# 3) any other 0x17xxxxxx constants in app? scan movz/movk pairs quickly by text
print('\n=== u64/u32 literal scan for 0x1728xxxx in whole app (aligned 4) ===')
hits = []
for off in range(0, len(d) - 4, 4):
    v = struct.unpack_from('<I', d, off)[0]
    if 0x17280000 <= v <= 0x1728FFFF:
        hits.append((off, v))
print('u32 hits:', len(hits))
for off, v in hits[:40]:
    print('  file 0x%X va 0x%X val 0x%X' % (off, off + BASE, v))
