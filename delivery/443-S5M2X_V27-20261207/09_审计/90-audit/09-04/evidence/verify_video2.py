# -*- coding: utf-8 -*-
"""AUD-09/04 second video probe: corrected offsets for StcRing* bodies and ustream header."""
import struct, sys
sys.stdout.reconfigure(encoding='utf-8')
from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM

PB3 = r'work\upd_tools\out\v27_plain\09_postboot3_r.bin'
BASE = 0x11F416000
d = open(PB3, 'rb').read()
md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)


def dis(fo, n, label=''):
    print('\n=== %s file 0x%X VA 0x%X ===' % (label, fo, BASE + fo))
    for i in md.disasm(d[fo:fo + n], BASE + fo):
        print('0x%X (+0x%X): %-8s %s' % (i.address, i.address - BASE, i.mnemonic, i.op_str))


# 09g: StcRingPointer ctor 0x1_1F686E80, second 0x1_1F686E50 (file = VA - 0x1F416000)
dis(0x270E30, 0x120, 'StcRingPointer 0x1F686E50/0x1F686E80 region')
# 09g: StcRingbuffer methods file 0x2711AC-0x27198C
dis(0x2711AC, 0x100, 'StcRingbuffer getInPtr..')
dis(0x2712A0, 0x100, 'StcRingbuffer next')
# ustream analyze 0x1F5F7270 = file 0x1E1270
dis(0x1E1270, 0x180, 'analyzeUstreamHeader 0x1F5F7270')
dis(0x1E1470, 0x120, 'frame getter 0x1F5F7470')
# consumer 0x1F5FC970 = file 0x1E6970
dis(0x1E6970, 0xC0, '0x1F5FC970 consumer')
# StcUstreamHeader size/consts near 0x555700-0x555760
print('\nraw bytes 0x555700..0x555760:', d[0x555700:0x555760].hex())
for fo in (0x555700, 0x555708, 0x555710, 0x555718, 0x555720, 0x555728, 0x555730, 0x555738):
    end = d.find(b'\x00', fo)
    print('file 0x%X str %r raw %s' % (fo, d[fo:end].decode('latin1', 'replace')[:80], d[fo:fo + 16].hex()))
