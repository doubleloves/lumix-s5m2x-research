#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""e1_mode.py — S5M2X V2.7 视频模式表(18 容器/516 行/T0..T4)与 row109/row66 冲突取证。

纯离线只读 work/compress_pr_app.bin。输出 evidence/e1_mode.out.txt，并把 516 行完整落
evidence/rows_516.csv 供复核。
"""
import csv
import hashlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
APP = ROOT / 'work/compress_pr_app.bin'
OUT = Path(__file__).resolve().parent
BASE = 0x11CA36000  # app VA = file + 0x1_1CA36000


def main():
    b = APP.read_bytes()
    w = []
    p = w.append
    p('# e1_mode.py output — app sha256=%s... size=%d' % (hashlib.sha256(b).hexdigest()[:16], len(b)))
    p('# app VA=file+0x1_1CA36000; PA=VA+0x3_00000000')

    # ---- 1. 18 container heads @ 0x209EBB8 ----
    heads = []
    for i in range(18):
        arr, cnt, pad = struct.unpack_from('<QII', b, 0x209EBB8 + 16 * i)
        heads.append((arr, cnt, pad))
        p('CT[%02d] head=0x%X arr=0x%X (file 0x%X) count=%d pad=0x%X'
          % (i, 0x209EBB8 + 16 * i, arr, arr - BASE, cnt, pad))
    p('counts=%s sum=%d' % ([h[1] for h in heads], sum(h[1] for h in heads)))

    # ---- 2. 516 rows ----
    rows = []  # (container, idx, file_off, key, f4, esm, fps, param)
    for ci, (arr, cnt, _) in enumerate(heads):
        for j in range(cnt):
            fo = arr - BASE + j * 24
            key, f4, esm, fps, param = struct.unpack_from('<IIIIQ', b, fo)
            rows.append((ci, j, fo, key, f4, esm, fps, param))
    assert len(rows) == 516, len(rows)
    csvp = OUT / 'rows_516.csv'
    with open(csvp, 'w', newline='', encoding='utf-8') as f:
        wr = csv.writer(f)
        wr.writerow(['container', 'idx', 'file_off', 'key', 'f4', 'esm', 'fps', 'param_ptr', 't0_sdm'])
        for r in rows:
            wr.writerow([r[0], r[1], hex(r[2]), r[3], r[4], r[5], r[6], hex(r[7]), ''])
    p('ROWS written %s (%d rows)' % (csvp.name, len(rows)))

    # f4 distribution per container
    for ci in range(18):
        sub = [r for r in rows if r[0] == ci]
        from collections import Counter
        c = Counter(r[4] for r in sub)
        p('CT[%02d] n=%3d f4=%s fps=%s' % (ci, len(sub), dict(sorted(c.items())),
                                           sorted(set(r[6] for r in sub))))

    # ---- 3. T0..T4 + aux tables ----
    T0 = struct.unpack_from('<96I', b, 0x209E810)
    T1 = struct.unpack_from('<96I', b, 0x209E990)
    T3 = struct.unpack_from('<96H', b, 0x20A2050)
    T4 = struct.unpack_from('<96H', b, 0x20A2130)
    p('T0[0..95]=%s' % [hex(x) for x in T0])
    p('T1[0..95]=%s' % [hex(x) for x in T1])
    p('T3[0..95]=%s' % list(T3))
    p('T4[0..95]=%s' % list(T4))
    T1b = struct.unpack_from('<42I', b, 0x209EB10)
    p('T1b/aux 42xu32 @0x209EB10 = %s (values=%s)' % (list(T1b), sorted(set(T1b))))
    t3b = struct.unpack_from('<16H', b, 0x20A2110)
    p('0x20A2110 16xu16 = %s' % list(t3b))
    for esm in (30, 31, 32, 33, 42, 43, 44, 45, 46, 47, 48, 49, 66, 67, 68, 69, 78, 79, 80, 81):
        p('ESM[%d] T0=%d T1=0x%08X T3=%d T4=%d' % (esm, T0[esm], T1[esm], T3[esm], T4[esm]))

    # ---- 4. SDM pointer table + raw 0xC0 for id18/id7 ----
    p('--- SDM pointer table 0x20C4320 (24 x {u64 id, u64 va}) ---')
    sdm = {}
    for i in range(24):
        sid, sva = struct.unpack_from('<QQ', b, 0x20C4320 + 16 * i)
        fo = sva - BASE
        sdm[sid] = (sva, fo, b[fo:fo + 0xC0].hex())
        p('PTR[%2d] id=%-2d va=0x%X file=0x%X' % (i, sid, sva, fo))
    for sid in (7, 18, 13, 1):
        sva, fo, hx = sdm[sid]
        raw = bytes.fromhex(hx)
        u16 = lambda o: struct.unpack_from('<H', raw, o)[0]
        u32 = lambda o: struct.unpack_from('<I', raw, o)[0]
        p('SDM[id=%d] file=0x%X sha16=%s' % (sid, fo, hashlib.sha256(raw).hexdigest()[:16]))
        p('  Hwin=+0x14=%d Hstart=+0x16=%d Vstart=+0x18=%d Vwin=+0x1A=%d Htotal=+0x1E=%d h=+0x24=%d v=+0x26=%d'
          % (u16(0x14), u16(0x16), u16(0x18), u16(0x1A), u16(0x1E), u16(0x24), u16(0x26)))
        p('  Hact=+0x3E=%d Vact=+0x40=%d class84=+0x84=0x%X stride=+0x88=%d 8A=+0x8A=%d 8C=+0x8C=0x%X 8E=+0x8E=%d'
          % (u16(0x3E), u16(0x40), u16(0x84), u16(0x88), u16(0x8A), u16(0x8C), u16(0x8E)))
        p('  desc_ptr=+0x08=0x%X -> slot=%d' % (struct.unpack_from('<Q', raw, 8)[0],
                                                (struct.unpack_from('<Q', raw, 8)[0] - BASE - 0x20C44B0) // 0x28))
        p('  raw192=%s' % ' '.join(hx[i:i+32] for i in range(0, len(hx), 32)))

    # ---- 5. desc @0x20C44B0 + VdOut @0x20BB280 + map @0x20BADC8 ----
    for slot in range(24):
        cl, gate, big, timing, area = struct.unpack_from('<5Q', b, 0x20C44B0 + 40 * slot)
        p('DESC[%02d] class=0x%X gate=%d bigcfg=0x%X timing=0x%X area=0x%X'
          % (slot, cl, gate, big, timing, area))
    for sid in (7, 18, 13, 1):
        v = struct.unpack_from('<11I', b, 0x20BB280 + 44 * sid)
        p('VdOut[id=%d] raw44=%s' % (sid, [hex(x) for x in v]))
    p('map 24 B @0x20BADC8 = %s' % [hex(x) for x in struct.unpack_from('<24B', b, 0x20BADC8)])

    # ---- 6. row66/67/109/110 逐字段 + param 块 bit ----
    def row_by(ci, j):
        return [r for r in rows if r[0] == ci and r[1] == j][0]
    for ci, j in ((1, 66), (1, 67), (1, 94), (1, 95), (1, 109), (1, 110)):
        r = row_by(ci, j)
        p('ROW c%d[%d] file=0x%X key=0x%X(%d) f4=%d esm=%d -> T0=%d(SDM%d) fps=%d param=0x%X'
          % (ci, j, r[2], r[3], r[3], r[4], r[5], T0[r[5]], T0[r[5]], r[6], r[7]))
        po = r[7] - BASE
        flags = b[po:po + 40]
        p('   param40 @file 0x%X = %s' % (po, flags.hex()))
        p('   set bits = %s' % [i for i in range(40) if flags[i]])

    # ---- 7. 静态 GOT/指针块：表地址 → 槽地址 ----
    p('--- static GOT slots (qword literals pointing to mode tables) ---')
    targets = {
        'container_head': (0x209EBB8, None), 'T0': (0x209E810, None), 'T1': (0x209E990, None),
        'T2': (0x20A1DB0, None), 'T3': (0x20A2050, None), 'T4': (0x20A2130, None),
        'T1b': (0x209EB10, None), 'aux0x20A1FA0': (0x20A1FA0, None), 'aux0x20A21F0': (0x20A21F0, None),
        'aux0x20A1FB0': (0x20A1FB0, None), 'desc': (0x20C44B0, None), 'sdm_ptr': (0x20C4320, None),
        'vdout': (0x20BB280, None), 'map': (0x20BADC8, None), 'rows': (0x209ECD8, None),
    }
    for name, (fo, _) in targets.items():
        va = BASE + fo
        pat = struct.pack('<Q', va)
        hits = []
        i = b.find(pat)
        while i >= 0:
            hits.append(i)
            i = b.find(pat, i + 1)
        p('TABLE %-14s file=0x%X va=0x%X qword_slots=%s' % (name, fo, va, [hex(x) for x in hits]))

    # accessor readers for known GOT slots
    p('--- accessor functions reading GOT slots (file off: instruction) ---')
    import scanlib  # noqa: E402  (same dir)
    sr = scanlib.scan(b, BASE)
    for slot in (0x83BD20, 0x83C5D0, 0x83CC10, 0x83CC18, 0x83CC90, 0x83CCB8, 0x83CCE0,
                 0x83CD10, 0x83CD40, 0x83CDD0, 0x83D350, 0x83D358):
        va = BASE + slot
        hits = [h for h in sr['adrp_ldst'] if h[2] == va]
        p('GOT 0x%X readers=%s' % (slot, [(hex(h[0]), h[4]) for h in hits]))

    OUT.joinpath('e1_mode.out.txt').write_text('\n'.join(w), encoding='utf-8')
    print('\n'.join(w[:40]))
    print('...')
    print('WROTE', OUT / 'e1_mode.out.txt')


if __name__ == '__main__':
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    main()
