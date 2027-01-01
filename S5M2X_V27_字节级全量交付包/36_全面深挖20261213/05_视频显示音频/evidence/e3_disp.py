#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""e3_disp.py — WF10 取景/显示：真机 DISP ch1 活值、CLBDT、OVSIZE/OHSIZE、VIF T/D、HDMI 页、FDL/LUT 描述符。

纯离线只读既有工件：
  analysis/443-S5M2X_V27_交付包/11_真机服务模式/{disp_ovsize,disp_outsize,disp_clbdt,disp_layer,lisize,
    vif_d_ch1,vif_t}.txt + page_1648*.bin / page_1649*.bin
  analysis/443-S5M2X_V27_交付包/23_ISP寄存器字典/registers_clean.csv
  work/compress_pr_app.bin
"""
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import scanlib  # noqa: E402

import capstone

ROOT = Path(__file__).resolve().parents[4]
P = ROOT / 'analysis/443-S5M2X_V27_交付包'
SVC = P / '11_真机服务模式'
APP = ROOT / 'work/compress_pr_app.bin'
OUT = Path(__file__).resolve().parent
BASE = 0x11CA36000
MD = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)


def dec_hexdump(p):
    raw = Path(p).read_bytes()
    s = raw.decode('utf-16') if raw[:2] in (b'\xff\xfe', b'\xfe\xff') else raw.decode('utf-16-le', 'replace')
    s = ''.join(s.split())
    return bytes.fromhex(s)


def main():
    app = APP.read_bytes()
    w = []
    p = w.append
    p('# e3_disp.py — WF10 DISP/VIF/HDMI/FDL 证据（纯离线，既有工件）')

    # ---------- A. 真机文本 dump ----------
    dumps = {}
    for name in ('disp_ovsize', 'disp_outsize', 'disp_clbdt', 'disp_layer', 'lisize', 'vif_d_ch1', 'vif_t'):
        fp = SVC / (name + '.txt')
        if not fp.exists():
            p('MISSING %s' % fp)
            continue
        b = dec_hexdump(fp)
        words = list(struct.unpack('<%dI' % (len(b) // 4), b[:len(b) // 4 * 4]))
        dumps[name] = (b, words)
        p('DUMP %-12s bytes=%d words=%d' % (name, len(b), len(words)))

    # A1 命名位置（offsets 按 120-disp-slots/445 的静态身份）
    b, ws = dumps['disp_layer']
    p('--- disp_layer: 64 words, base = DISP1+0x200 ---')
    for i, v in enumerate(ws):
        if v:
            p('  DISP1+0x%03X = 0x%08X' % (0x200 + 4 * i, v))
    b2, ws2 = dumps['disp_ovsize']
    p('OVSIZE/OHSIZE ch1: +0x1328=0x%X(%d) +0x132C=0x%X(%d)  [disp_ovsize]' % (ws2[0], ws2[0], ws2[1], ws2[1]))
    b3, ws3 = dumps['disp_outsize']
    p('outsize 4w (+0x1320..0x132C): %s' % [hex(x) for x in ws3])
    b4, ws4 = dumps['lisize']
    p('LISIZE(+0x208) = 0x%08X  H=%d V=%d' % (ws4[0], ws4[0] & 0x3FFF, (ws4[0] >> 16) & 0x3FFF))
    b5, ws5 = dumps['disp_clbdt']
    p('CLBDT[0..15] ch1 (+0x1440..+0x147C): %s' % [hex(x) for x in ws5[:16]])

    # ---------- B. 真机页 ----------
    pages = {}
    for fn in sorted(SVC.glob('page_1648*.bin')) + sorted(SVC.glob('page_1649*.bin')):
        b = fn.read_bytes()
        pages[fn.stem] = b
        nz = [(i * 4, struct.unpack_from('<I', b, i * 4)[0]) for i in range(len(b) // 4)
              if struct.unpack_from('<I', b, i * 4)[0]]
        p('PAGE %-14s bytes=%d nonzero=%d %s' % (fn.stem, len(b), len(nz),
                                                 [(hex(o), hex(v)) for o, v in nz[:24]]))
    # ch0/ch1/ch2 名称/值对照
    for stem in ('page_16480000', 'page_16484000', 'page_16488000'):
        if stem not in pages:
            continue
        b = pages[stem]
        base = int(stem.split('_')[1], 16)
        p('--- %s (ch %d) named-slot snapshot ---' % (stem, (base - 0x16480000) // 0x4000))
        names = {0x200: 'LIDT0', 0x204: 'LIDT1', 0x208: 'LISIZE', 0x20C: 'ID-const',
                 0x210: 'YADDR0_lo', 0x214: 'YADDR0_hi', 0x230: 'CADDR0_lo', 0x234: 'CADDR0_hi',
                 0x250: 'L0YHGA', 0x254: 'L0CHGA', 0x270: 'FHSIZE0', 0x274: 'HSP0',
                 0x280: 'LIDT_EXT0', 0x284: 'LIDT_EXT1', 0x2C0: 'THSIZE|TVSIZE'}
        for off, nm in names.items():
            if off + 4 <= len(b):
                p('   +0x%03X %-12s = 0x%08X' % (off, nm, struct.unpack_from('<I', b, off)[0]))

    # ---------- C. VIF T/D ----------
    b, ws = dumps['vif_t']
    p('--- VIF T 描述符 0x4_17CE84B8（vif_t.txt, 76 words）---')
    for off, nm in ((0x00, 'state0'), (0x04, 'state1'), (0x08, 'state2'), (0x0C, 'state3'),
                    (0x10, 'state4'), (0x18, 'YADDR_lo'), (0x1C, 'YADDR_hi'), (0x20, 'CADDR_lo'),
                    (0x24, 'CADDR_hi'), (0x28, 'Yhstride?'), (0x2C, 'Chstride?'),
                    (0x48, 'W?'), (0x4C, 'H?'), (0x58, 'cropW?'), (0x5C, 'cropH?')):
        i = off // 4
        if i < len(ws):
            p('  T+0x%02X %-10s = 0x%X (%d)' % (off, nm, ws[i], ws[i]))
    b, ws = dumps['vif_d_ch1']
    p('--- VIF D 描述符 0x4_17CE8688（vif_d_ch1.txt, %d words）---' % len(ws))
    p('  nonzero: %s' % [(hex(4 * i), hex(v)) for i, v in enumerate(ws) if v])

    # ---------- D. HDMI / FDL / LUT 窗口与描述符 ----------
    p('--- qword 字面量槽（窗口基址被登记的位置）---')
    for nm, t in (('DISP0', 0x16480000), ('DISP1', 0x16484000), ('DISP2', 0x16488000),
                  ('HDMI-TX1', 0x16496000), ('HDMI-TX2', 0x16497000), ('DECOMP-DISP0', 0x16680000),
                  ('GAMMA0', 0x16C8C000), ('GAMMA1', 0x16C8D000), ('GAMMA2', 0x16C8E000)):
        pat = struct.pack('<Q', t)
        hits = []
        i = app.find(pat)
        while i >= 0 and len(hits) < 30:
            hits.append(i)
            i = app.find(pat, i + 1)
        p('WIN %-12s 0x%X slots=%s' % (nm, t, [hex(x) for x in hits[:12]]))
    p('--- FDL/LUT 描述符表 file 0x11499C8（16 B 记录）---')
    for k in range(24):
        o = 0x11499C8 + 16 * k
        a, bb = struct.unpack_from('<QQ', app, o)
        tag = ''
        if 0x16000000 <= a <= 0x17000000:
            tag = ' WINDOW'
        elif a >= BASE:
            tag = ' VA->file 0x%X' % (a - BASE)
        p('  [%02d] 0x%012X 0x%012X%s' % (k, a, bb, tag))
    # 描述符表 VA 的代码引用
    va = BASE + 0x11499C8
    sr = scanlib.scan(app, BASE)
    hits = [(h[0], h[2]) for h in sr['adrp_add'] if h[2] in (va, va + 0x10, va + 0x20)]
    p('FDL desc-table VA 0x%X adrp+add refs=%s' % (va, [(hex(x), hex(y)) for x, y in hits]))
    # IEFW 资源表里 HDMI 槽的代码引用
    for slot in (0x114A228, 0x114A240, 0x1149A48, 0x1149DA8):
        sva = BASE + slot
        rh = [(h[0], h[2], h[4]) for h in sr['adrp_ldst'] if h[2] == sva]
        p('IEFW slot 0x%X (0x%X) code refs=%s' % (slot, sva, [(hex(a), hex(b), c) for a, b, c in rh]))

    # ---------- E. 命名槽 writer 指令直证 ----------
    p('--- 命名槽 writer 指令（capstone 直读）---')
    for off, note in ((0x105CB30, '+0x200 LIDT[0]'), (0x105CB38, '+0x204 LIDT[1]'),
                      (0x105D0E0, '+0x208 LISIZE'), (0x105D0E8, '+0x250 L0YHGA'),
                      (0x105D0F0, '+0x254 L0CHGA'), (0x105D0C8, '+0x270 FHSIZE0'),
                      (0x105D100, '+0x274 HSP0'), (0x105D118, '+0x2C0 THSIZE|TVSIZE'),
                      (0x105D130, '+0x2C4 IDSH0|varea'), (0x1060BA0, '+0x1328 OVSIZE'),
                      (0x1060BA8, '+0x132C OHSIZE'), (0x105ECA0, 'Set_Color_Bar entry'),
                      (0x105E0B0, 'Set_Display_Position entry')):
        ins = list(MD.disasm(app[off:off + 8], BASE + off))
        p('  file 0x%06X %-26s : %s' % (off, note,
                                        ' ; '.join('%s %s' % (i.mnemonic, i.op_str) for i in ins)))

    # ---------- F. VdOut 消费者链 ----------
    p('--- VdOut 静态表 0x20BB280 的消费者 0x97E190（WF10 VdOut 格式表）---')
    for i in MD.disasm(app[0x97e190:0x97e1c8], BASE + 0x97e190):
        p('  file 0x%06X %-8s %s' % (i.address - BASE, i.mnemonic, i.op_str))
    p('  GOT: 0x97ED90/98/A0 slots -> %s' % [hex(struct.unpack_from('<Q', app, x)[0]) for x in (0x97ed90, 0x97ed98, 0x97eda0)])
    p('  24-entry loop: cmp #0x18, stride 0x2C（=VdOut 44 B/项）, match key [x2] vs [x25+0x14]')
    for i in MD.disasm(app[0x97e294:0x97e2e0], BASE + 0x97e294):
        p('  file 0x%06X %-8s %s' % (i.address - BASE, i.mnemonic, i.op_str))
    # call target of consumer
    p('  consumer tail call: bl 0x11D3C1440 -> file 0x%X (VIF/crop setter candidate)' % (0x11D3C1440 - BASE))

    (OUT / 'e3_disp.out.txt').write_text('\n'.join(w), encoding='utf-8')
    print('\n'.join(w))
    print('WROTE', OUT / 'e3_disp.out.txt')


if __name__ == '__main__':
    main()
