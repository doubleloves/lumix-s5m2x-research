#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""ro_p2.py -- u113 P2 手读清单（只读/0 变量；相机需在服务模式 04DA:2370）。
用法: .venv-mac/bin/python work/round11/ro_p2.py
"""
import sys, json
sys.path.insert(0, 'work/el3warm')
import el3warm

READS = [
    # 命令块（u113：cam 之前 -0x1A0..-0x184）
    ('CMD', 0x4_172BC240), ('M', 0x4_172BC244),
    ('TBL0', 0x4_172BC250), ('TBL1', 0x4_172BC254), ('TBL2', 0x4_172BC258), ('TBL3', 0x4_172BC25C),
    ('BC264', 0x4_172BC264), ('BC3D0', 0x4_172BC3D0), ('C3F2E', 0x4_172C3F2E),
    ('C3F2D', 0x4_172C3F2D), ('C3F30_74', 0x4_172C3F30), ('C3F34', 0x4_172C3F34), ('C3F38', 0x4_172C3F38),
    ('C3F3C', 0x4_172C3F3C), ('C3F40', 0x4_172C3F40), ('C3F44', 0x4_172C3F44), ('C3F70', 0x4_172C3F70),
    ('BF460', 0x4_172BF460), ('BF468', 0x4_172BF468), ('BF469', 0x4_172BF469),
    ('BC6F8', 0x4_172BC6F8),  # cam+0x318 指针 → 再解引用
    ('D11C', 0x4_172BD11C), ('D120', 0x4_172BD120), ('D144', 0x4_172BD144),
    ('D0B5', 0x4_172BD0B5), ('D0B8', 0x4_172BD0B8), ('D078', 0x4_172BD078), ('D088', 0x4_172BD088), ('D0B0', 0x4_172BD0B0),
    ('U_5AE10', 0x4_0FA5AE10), ('U_5AE18', 0x4_0FA5AE18), ('U_5AE24', 0x4_0FA5AE24),
    ('E60254', 0x4_16E60254), ('E60260', 0x4_16E60260),
    # 当前状态/门字段
    ('state_15BE5CA0', 0x4_15BE5CA0),
    ('D38', 0x4_172BD118), ('cam_AA0', 0x4_172BCE80), ('cam_D9C', 0x4_172BD17C), ('cam_9EC', 0x4_172BCDDC),
    ('ctx_6F0', 0x4_15C0C8D0), ('ctx_6F8', 0x4_15C0C8D8), ('ctx_700', 0x4_15C0C8E0), ('ctx_704', 0x4_15C0C8E4),
    ('CD_1CD74658', 0x4_1CD74658), ('CD_val_FA3AF94', 0x4_0FA3AF94),
    ('S_98', 0x4_15C89470), ('S_B4', 0x4_15C8948C), ('S_B8', 0x4_15C89490), ('S_C0', 0x4_15C89498),
    ('S_A0', 0x4_15C89478), ('S_A4', 0x4_15C8947C), ('S_BF', 0x4_15C89497), ('S_10', 0x4_15C893E8), ('S_78', 0x4_15C89450),
]

def main():
    cam = el3warm.Cam(logpath='work/round11/ro_p2.log', cap48=120)
    out = {}
    for name, pa in READS:
        if not (0x4_00000000 <= pa < 0x4_80000000):
            print(f'{name:16s} SKIP out-of-range PA {hex(pa)}'); continue
        try:
            v = int.from_bytes(cam.read48(pa), 'little')
            out[name] = {'pa': hex(pa), 'u32': hex(v)}
            print(f'{name:16s} {hex(pa):16s} {hex(v)}')
        except Exception as e:
            out[name] = {'pa': hex(pa), 'err': f'{type(e).__name__}: {e}'}
            print(f'{name:16s} {hex(pa):16s} ERR {type(e).__name__}: {e}')
            break
    # cam+0x318 指针解引用（若可读）
    if 'BC6F8' in out and 'u32' in out['BC6F8']:
        p = int(out['BC6F8']['u32'], 16)
        if p == 0:
            print('BC6F8 is NULL -> skip deref'); p = None
        cand = None
        if p:
            cand = p | 0x300000000 if p < 0x100000000 else p
        try:
            if not cand: raise ValueError('null')
            v = int.from_bytes(cam.read48(cand), 'little')
            out['BC6F8_deref'] = {'pa': hex(cand), 'u32': hex(v)}
            print(f'BC6F8_deref      {hex(cand):16s} {hex(v)}  (u32[cam+0x318])')
        except Exception as e:
            print(f'BC6F8_deref ERR {type(e).__name__}: {e}')
    json.dump(out, open('work/round11/ro_p2.json', 'w'), indent=1, ensure_ascii=False)
    print('n48 =', cam.n48)

if __name__ == '__main__':
    main()
