#!/usr/bin/env python3
"""S5M2X「S9 #19 全量移植 v2」= v1(20条) + v2(21–41) 的 apply 脚本。

前提（fresh boot 之后）：
  1) 相机在 04da:2380 控制台；`dbgacm_conloop_v3.sh` 已起（且老的 /etc/dbgacm_conloop.sh bash 已 kill）
  2) /tmp/pdwrite /tmp/pdstream /tmp/pdmulti 已 push
  3) 调 add_s6_baseline(c)（或手工已装 S6+T-D+T0[30]=10）
  4) 调 apply_v1(c); apply_v2(c)

用法：python3 work/round11/v2_apply_20261221.py
（脚本自己从 fresh boot 起：读 /proc/uptime 确认，然后按顺序 apply。相机断线时不要用。）
"""
import sys, hashlib, struct, os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'work', 'dbgacm', 'console'))
from console import Console
from console_stage import load_descs, read_bytes, write_blob

S9_PATH = os.path.join(ROOT, 'work', 's9unpack', 'compress_pr.app.bin')


def _wread(c, pa, n=4):
    return int.from_bytes(read_bytes(c, pa, n), 'little')


# ---------- S6 baseline（与 12-20 19:45 / 21:31 / 23:14 的 baseline 相同）----------

def add_s6_baseline(c):
    for d in load_descs():
        if d['tag'] in ('361', 't0', 'a0', 'sdm18', 'nop1', 'nop2'):
            write_blob(c, d['pa'], d['new'])
    for pa, hx in ((0x41CDB1458, '81008052'), (0x41CDB14E8, '82008052')):
        write_blob(c, pa, bytes.fromhex(hx))
    write_blob(c, 0x41CDB5524, bytes.fromhex('2f000014'))      # A1 pick
    # T-D on SDM10-A: d1=d2=4, +8A=0  (H=284)
    write_blob(c, 0x41EAFA004, bytes.fromhex('0400'))
    write_blob(c, 0x41EAFA012, bytes.fromhex('0400'))
    write_blob(c, 0x41EAF9FEA, bytes.fromhex('0000'))
    write_blob(c, 0x41EAD4888, bytes.fromhex('0a000000'))      # T0[30]=10 (APS-C eSM30→SDM10-A)
    print('[S6] loaded: SDM10-A %s  SDM18 %s  T0[42]=%d T0[46]=%d T0[30]=%d' % (
        hashlib.sha256(read_bytes(c, 0x41EAF9F60, 192)).hexdigest()[:16],
        hashlib.sha256(read_bytes(c, 0x41EAF9960, 192)).hexdigest()[:16],
        _wread(c, 0x41EAD48B8), _wread(c, 0x41EAD48C8), _wread(c, 0x41EAD4888)))


# ---------- v1（20 条；见 offline_s9_19_final_changeset_20261220.md §3）-----------

V1_HEADS = [
    '0077010000000000530365035a07000000000000c8000000707ca31c010000000000010000000000',
    '007701000000000056032604c808000000000000c8000000e87fa31c010000000000010000000000',
    '0077010000000000590389032009000000000000c80000006083a31c010000000000010000000000',
    '00770100000000005303e9032e09000000000000c8000000d886a31c010000000000010000000000',
]
V1_HEAD_PAS = [0x41CA37BD0, 0x41CA37BF8, 0x41CA37C20, 0x41CA37C48]
V1_PAY_S9_OFFS = [0x20BC0E0, 0x20BBD68, 0x20BB678, 0x20BB9F0]
V1_PAY_PAS = [0x41CA37C70, 0x41CA37FE8, 0x41CA38360, 0x41CA386D8]
V1_STUB = bytes.fromhex(
    '830640397f040071a10000547ffe09297ffe0c297ffe0f297ffe1229f57b41a9f353c2a8c0035fd6')
V1_SDM18_PATCH = {0x14: (3042, 6084), 0x16: (10, 20), 0x18: (26, 232), 0x1A: (1718, 1138),
                  0x1E: (3052, 6104), 0x20: (26, 224), 0x22: (10, 8), 0x24: (2, 1), 0x26: (2, 3),
                  0x28: (2, 1), 0x34: (3052, 6104), 0x36: (1730, 1370), 0x38: (4, 8),
                  0x3A: (16, 32), 0x3C: (22, 234), 0x3E: (3032, 6064), 0x40: (1708, 1136),
                  0x42: (1542, 3078), 0x46: (20, 0), 0x4A: (3, 2), 0x4E: (3, 2), 0x62: (0, 2),
                  0x82: (1750, 1370), 0x88: (1536, 3072), 0x8A: (0, 1), 0x8C: (0x0101, 0x0100),
                  0x8E: (0, 1), 0x92: (81, 235), 0x96: (6, 4), 0x9A: (0, 6064),
                  0x9C: (0, 1138), 0x9E: (0, 15), 0xA0: (0, 8), 0xA2: (0, 4), 0xA4: (0, 1),
                  0xA8: (0, 6064), 0xAA: (0, 72), 0xAC: (0, 13), 0xAE: (0, 8), 0xB0: (0, 4),
                  0xB2: (0, 1), 0xB6: (0, 6064), 0xB8: (0, 72), 0xBA: (0, 1)}


def apply_v1(c):
    s9 = open(S9_PATH, 'rb').read()
    write_blob(c, 0x41CA37BA8, V1_STUB)
    for pa, hx in zip(V1_HEAD_PAS, V1_HEADS):
        write_blob(c, pa, bytes.fromhex(hx))
    for pa, off in zip(V1_PAY_PAS, V1_PAY_S9_OFFS):
        write_blob(c, pa, s9[off:off + 888])
    # SDM18 body -> a959 (S9 #19 7-wide 映射；44 u16)
    b = bytearray(read_bytes(c, 0x41EAF9960, 192))
    for o, (old, new) in V1_SDM18_PATCH.items():
        struct.pack_into('<H', b, o, new)
    assert hashlib.sha256(b).hexdigest()[:16] == 'a959e266671149ac'
    write_blob(c, 0x41EAF9960, bytes(b))
    # TG idx62..65 -> cave heads
    for pa, v in ((0x41EAFAC58, 0x11CA37BD0), (0x41EAFAC68, 0x11CA37BF8),
                  (0x41EAFAC78, 0x11CA37C20), (0x41EAFAC88, 0x11CA37C48)):
        write_blob(c, pa, v.to_bytes(8, 'little'))
    # detour @ 0x7F2AD0 (calc_pdaf_ext_cfg epilogue) -> 40B stub 0x1CA37BA8
    write_blob(c, 0x41D228AD0, bytes.fromhex('363ce017'))
    print('[v1] written (SDM18 a959 / TG62..65 / hook detour)')


# ---------- v2（21–41；见 offline_s9_19_v2_port_map_s5m2x_20261220.md §6）---------

V2_CAVE_A = bytes.fromhex(
    'ff4301d1e00700a9e20f01a9e41702a9e61f03a9fe2300f9090040b9ca3900f04a9940f94a0140b95f4d0071410100543f4d0071000100540b10403900000090008035916b0000358ae41c940200001418e71c94fe2340f9e61f43a9e41742a9e20f41a9e00740a9ff430191f353bda97de71c14')
V2_CAVE_CR = bytes.fromhex(
    'ff0301d1e00700a9e20f01a9fe1300f9a8e31c94ea0340f9490940b93f4d0071e10100544b0540b94c0280526d0280527f010071ac118c1a6d008052ed530079ec5700792b0080d2eb1b00f9eba30091eb1f00f9e0c30091f6e61c94fe1340f9e20f41a9e00740a9ff030191c0035fd6')
V2_VFR_PAS = [0x41EAFAD68, 0x41EAFAD80, 0x41EAFAD98, 0x41EAFADB0, 0x41EAFADC8, 0x41EAFADE0,
              0x41EAFADF8, 0x41EAFAE10, 0x41EAFAE28, 0x41EAFAE40, 0x41EAFAE58, 0x41EAFAE70]


def apply_v2(c):
    s9 = open(S9_PATH, 'rb').read()
    table = s9[0x1db2700:0x1db2700 + 744]               # S9 hw_mode=26, 186 x 4B (SMD 0x0001=0x0004)
    assert hashlib.sha256(table).hexdigest()[:16] == '47569fd6cbe17abf'
    write_blob(c, 0x41CA38A50, table)                   # 21: S9 186 项 SPI 表
    write_blob(c, 0x41CA38D38, bytes.fromhex(
        '12000000260002002a0002003c0000004b00d6004c0000004e00d6004f00000050003400b8000300'))  # 22
    write_blob(c, 0x41CA38D60, bytes.fromhex('0a00000000000000388da31c01000000'))  # 23: cleanup desc
    write_blob(c, 0x41CA38D70, V2_CAVE_A)               # 24: caveA 116 B
    write_blob(c, 0x41CA38DF0, V2_CAVE_CR)              # 25: caveCr 112 B
    write_blob(c, 0x41D3B154C, bytes.fromhex('f42e8052'))  # 28: tg_ims_ctrl 0x16d->0x177
    write_blob(c, 0x41E7EFDC0, bytes.fromhex('ba00000000000000508aa31c01000000'))  # 29: SPI desc {186,0x1CA38A50}
    for pa in V2_VFR_PAS:                               # 30-41: 12 VFR rec ptr -> 4800 cave head
        write_blob(c, pa, (0x11CA37C48).to_bytes(8, 'little'))
    # detours last
    write_blob(c, 0x41D172BD0, bytes.fromhex('6818e317'))   # 26: ims_set_mode -> caveA
    write_blob(c, 0x41D3B1480, bytes.fromhex('5c1eda97'))   # 27: bl ims_set_roi -> caveCr
    print('[v2] written (SPI 186 table/desc + cleanup + caveA/caveCr + ROI 4B + VFR12)')


def verify(c):
    print('SDM18', hashlib.sha256(read_bytes(c, 0x41EAF9960, 192)).hexdigest()[:16],
          '| SPI desc', read_bytes(c, 0x41E7EFDC0, 16).hex(),
          '| tg4B', read_bytes(c, 0x41D3B154C, 4).hex())
    print('caveA', hashlib.sha256(read_bytes(c, 0x41CA38D70, len(V2_CAVE_A))).hexdigest()[:16],
          '| caveCr', hashlib.sha256(read_bytes(c, 0x41CA38DF0, len(V2_CAVE_CR))).hexdigest()[:16],
          '| det', read_bytes(c, 0x41D172BD0, 4).hex(), read_bytes(c, 0x41D3B1480, 4).hex())


def main():
    c = Console(); c.open()
    add_s6_baseline(c)
    apply_v1(c)
    apply_v2(c)
    verify(c)
    print('DONE — 请切 创意视频 → 图像区域 FULL → FHD 1080p 59.94p → 按 REC')


if __name__ == '__main__':
    main()
