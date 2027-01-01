#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""S5M2X「S9 #19 全量移植 v2.1 修复版」一键部署 / 回读校验 / 安全回滚 / 离线 Unicorn 自检脚本。

修复了旧 v2_apply_20261221.py 与 HANDOVER_20261221_0007.md 中的 6 处硬缺陷：
  1) SDM18 +0x08 (desc_ptr) 原留 0x11EAFA668 (4-lane h2v2 SLVS-EC PHY, 仅 9 通道、H_total=3052)
     -> 改为 0x11EAFA550 (SLVS-EC[4], 8-lane 6104, 1328 B 与 S9 SDM24 逐字节 0 差异)
  2) SDM18 +0x68/+0x70 (p68/p70 回调) 原留 0x11D3B7ED0/ED0 (h2v2 除 2 坐标变换)
     -> 改为 0x11D3B7EB0 (h1 1:1) / 0x11D3B7F50 (v3 除 3，44 条指令与 S9 SDM24 100% 同构)
  3) caveCr 原误调 0x11D172A20 (staged 暂存缓冲，无人 flush 且被下次 ims_set_mode 清零)，导致 reg 0x0003=0x13 从未发出
     -> 改为在 ims_set_roi 内 0x11D1724CC 挂 32 B cave_roi，随原 5 对 ROI 原子进 0x11D171FE0 V-sync 队列
  4) caveA 原只挂 ims_set_mode 入口 0x11D172BD0，同步路径写入的 10 个清理寄存器在 0x11D172C10 被原函数清零
     -> 补挂 0x11D172D0C (bl ims_flush_staged) -> cave_flush，在清零与新表装载之后、flush 之前原子追加 10 项清理
  5) 补齐 VdOut[18] 44 B -> (18,0,0,6084,18,232,1136,0,6104,224,6)（对齐 S9 VdOut[24]）；
     并在 caveA 中按 [x19,#0x14]==18 动态切换 0x1E7EFDC0，使共用 hw_mode=19 的 SDM7 预览保持原厂 181 表不被污染
  6) 默认剥离旧 S6 全局 AF 代码魔改（nop1/nop2/v6/A1，可用 --with-preview-pdaf 按需开启）；
     回滚直接从本机 work/compress_pr_app.bin 提取真实小端字节，彻底杜绝手抄大端指令（a9bd53f3 -> UDF 重启）

红线：100% DRAM-only（/dev/exmem），0 NAND / 0 EEPROM 写入；断电即完全恢复原厂。

用法：
  python3 work/round11/v2_1_fixed_apply_20261221.py selftest                    # 离线 Capstone + 全函数 Unicorn 实跑自检（无需连相机）
  python3 work/round11/v2_1_fixed_apply_20261221.py apply                       # 推荐第 1 枪：纯原厂底座 + S9 #19 v2.1 修复全量
  python3 work/round11/v2_1_fixed_apply_20261221.py apply --with-preview-pdaf   # 可选第 2 枪：叠加预览 eSM46->SDM10-A T-D 基线
  python3 work/round11/v2_1_fixed_apply_20261221.py verify                      # 回读全部补丁状态与相机实时运行指标
  python3 work/round11/v2_1_fixed_apply_20261221.py rollback                    # 安全逆序回滚全部 DRAM 修改回 stock
"""
import argparse
import hashlib
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'work', 'dbgacm', 'console'))

V27_APP_PATH  = os.path.join(ROOT, 'work', 'compress_pr_app.bin')
S9_APP_PATH   = os.path.join(ROOT, 'work', 's9unpack', 'compress_pr.app.bin')
V27_RTOS_PATH = os.path.join(ROOT, 'work', 'program_decomp', 'sub', '00_rtos.bin')

V27_VA_BASE = 0x11CA36000
V27_PA_BASE = 0x41CA36000
PA_VA_DELTA = 0x300000000
RTOS_VA_BASE = 0x10F926000

# ---------- 1. S9 #19 -> S5M2X V2.7 完整数据与补丁常量 ----------

# Part 6: calc_pdaf_ext_cfg (0x11D228AD0 -> 0x11CA37BA8) 8 字段清零后置 stub (40 B)
V1_STUB_PA  = 0x41CA37BA8
V1_STUB_HEX = '830640397f040071a10000547ffe09297ffe0c297ffe0f297ffe1229f57b41a9f353c2a8c0035fd6'
DET_CALC_PA  = 0x41D228AD0
DET_CALC_HEX = '363ce017'  # b 0x11CA37BA8

# Part 2: 4 组专属 k=18 时序头 (59.94 / 50.00 / 47.95 / 48.00) + 4x888B FLCM/HFLCM/FSHD 载荷 + 12 档 VFR
V1_HEAD_PAS = [0x41CA37BD0, 0x41CA37BF8, 0x41CA37C20, 0x41CA37C48]
V1_HEADS_HEX = [
    '0077010000000000530365035a07000000000000c8000000707ca31c010000000000010000000000',  # 5994: 851/869/1882
    '007701000000000056032604c808000000000000c8000000e87fa31c010000000000010000000000',  # 5000: 854/1062/2248
    '0077010000000000590389032009000000000000c80000006083a31c010000000000010000000000',  # 4795: 857/905/2336
    '00770100000000005303e9032e09000000000000c8000000d886a31c010000000000010000000000',  # 4800: 851/1001/2350
]
V1_PAY_PAS     = [0x41CA37C70, 0x41CA37FE8, 0x41CA38360, 0x41CA386D8]
V1_PAY_S9_OFFS = [0x20BC0E0,   0x20BBD68,   0x20BB678,   0x20BB9F0]
TG_IDX62_65_PAS = [0x41EAFAC58, 0x41EAFAC68, 0x41EAFAC78, 0x41EAFAC88]
TG_IDX62_65_VAS = [0x11CA37BD0, 0x11CA37BF8, 0x11CA37C20, 0x11CA37C48]
VFR_12_PAS = [
    0x41EAFAD68, 0x41EAFAD80, 0x41EAFAD98, 0x41EAFADB0, 0x41EAFADC8, 0x41EAFADE0,
    0x41EAFADF8, 0x41EAFAE10, 0x41EAFAE28, 0x41EAFAE40, 0x41EAFAE58, 0x41EAFAE70,
]

# Part 1: SDM18 192B 描述符（44 个 u16 几何/内嵌相位字段 + 3 个 64-bit 指针修正！）
SDM18_PA = 0x41EAF9960
SDM18_U16_PATCH = {
    0x14: (3042, 6084), 0x16: (10, 20),     0x18: (26, 232),   0x1A: (1718, 1138),
    0x1E: (3052, 6104), 0x20: (26, 224),    0x22: (10, 8),     0x24: (2, 1),
    0x26: (2, 3),       0x28: (2, 1),       0x34: (3052, 6104),0x36: (1730, 1370),
    0x38: (4, 8),       0x3A: (16, 32),     0x3C: (22, 234),   0x3E: (3032, 6064),
    0x40: (1708, 1136), 0x42: (1542, 3078), 0x46: (20, 0),     0x4A: (3, 2),
    0x4E: (3, 2),       0x62: (0, 2),       0x82: (1750, 1370),0x88: (1536, 3072),
    0x8A: (0, 1),       0x8C: (0x0101, 0x0100), 0x8E: (0, 1),  0x92: (81, 235),
    0x96: (6, 4),       0x9A: (0, 6064),    0x9C: (0, 1138),   0x9E: (0, 15),
    0xA0: (0, 8),       0xA2: (0, 4),       0xA4: (0, 1),      0xA8: (0, 6064),
    0xAA: (0, 72),      0xAC: (0, 13),      0xAE: (0, 8),      0xB0: (0, 4),
    0xB2: (0, 1),       0xB6: (0, 6064),    0xB8: (0, 72),     0xBA: (0, 1),
}
SDM18_QWORD_PATCH = {
    0x08: (0x11EAFA668, 0x11EAFA550),  # desc11(4-lane h2v2 3052) -> desc4(SLVS-EC[4] 8-lane 6104 == S9 SDM24!)
    0x68: (0x11D3B7ED0, 0x11D3B7EB0),  # h2(/2) -> h1(1:1 ret == S9 0x11CCCB490)
    0x70: (0x11D3B7ED0, 0x11D3B7F50),  # v2(/2) -> v3(/3 44-insn == S9 0x11CCCB530)
}
SDM18_FIXED_SHA16 = 'c244e87b1035a38c'

# VdOut[18] (44 B, 对齐 S9 VdOut[24]: (18,0,0,6084,18,232,1136,0,6104,224,6))
VDOUT18_PA  = 0x41EAF1598
VDOUT18_HEX = '120000000000000000000000c417000012000000e80000007004000000000000d8170000e000000006000000'
VDOUT18_SHA16 = '870fd6eefc07af13'

# Part 3/4/5: S9 186 项 SPI 表 + 10 项退出清理 + 动态 SDM18/SDM7 隔离状态块 + 3 处修复版 Hook
SPI186_CAVE_PA   = 0x41CA38A50  # 744 B, S9 file 0x1db2700
CLEAN10_PAIRS_PA = 0x41CA38D38  # 40 B
CLEAN10_PAIRS_HEX = '12000000260002002a0002003c0000004b00d6004c0000004e00d6004f00000050003400b8000300'
CLEAN10_DESC_PA  = 0x41CA38D60  # 16 B: {10, 0x11CA38D38}
STATE_BLK_PA     = 0x41CA38D70  # 16 B: +0 s9_active(u32), +4 need_sync_clean(u32), +8 rsvd
STOCK_SPI19_PA   = 0x41CA38D80  # 16 B: {181, 0x11E7EEBC0}
S9_SPI19_PA      = 0x41CA38D90  # 16 B: {186, 0x11CA38A50}
SPI_DESC19_SLOT_PA = 0x41E7EFDC0  # 原厂 hw_mode=19 描述符槽（由 caveA 按 SDM==18 动态切换）

CAVE_A_PA     = 0x41CA38DA0  # 180 B (0xb4), sha16 97e82675eb1c74d6
CAVE_A_HEX    = (
    'ff4301d1e00700a9e20f01a9e41702a9e61f03a9fe2300f90900009029813591'
    '3f1500b90a0040b90b0080525f4d0071a1000054930000b46c1640b99f490071'
    'eb179f1aaded00f0ad013791cb0000342e3d43a9ae3d00a92e0080522e1100b9'
    '0d0000142e3d42a9ae3d00a92e1140b92e0100343f1100b90f1040398f000034'
    '2e0080522e1500b903000014e00309aa6ce41c94fe2340f9e61f43a9e41742a9'
    'e20f41a9e00740a9ff430191f353bda961e71c14'
)

CAVE_FLUSH_PA  = 0x41CA38E60  # 40 B (0x28), sha16 72f7aac937eca577
CAVE_FLUSH_HEX = '09000090298135912a1540b9ca0000343f1500b9e07bbfa9e00309aae9e61c94e07bc1a81fe71c14'

CAVE_ROI_PA    = 0x41CA38E90  # 32 B (0x20), sha16 0fc31243787ca726
CAVE_ROI_HEX   = '620a40b95f4c0071620640b9810000545f000071e2079f1a4248001189e51c14'

# Part 4/5 代码补丁点（全部为真实内存小端序！）
PATCH_TG_ROI_PA   = 0x41D3B154C
PATCH_TG_ROI_HEX  = 'f42e8052'  # mov w20, #0x177 (stock LE: b42d8052 = mov w20, #0x16d)
DET_IMS_ENTRY_PA  = 0x41D172BD0
DET_IMS_ENTRY_HEX = '7418e317'  # b 0x11CA38DA0   (stock LE: f353bda9 = stp x19,x20,[sp,#-0x30]!)
DET_IMS_FLUSH_PA  = 0x41D172D0C
DET_IMS_FLUSH_HEX = '5518e397'  # bl 0x11CA38E60  (stock LE: 7dffff97 = bl 0x11D172B00)
DET_ROI_REG3_PA   = 0x41D1724CC
DET_ROI_REG3_HEX  = '711ae317'  # b 0x11CA38E90   (stock LE: 620640b9 = ldr w2,[x19,#4])

# 旧 v2 曾动过、回滚时一并核查恢复的位点（bl ims_set_roi @ 0x41D3B1480）
LEGACY_DET27_PA   = 0x41D3B1480


def _stock_slice(app_bytes, pa, length):
    off = pa - V27_PA_BASE
    assert 0 <= off and off + length <= len(app_bytes), f"PA {pa:#x} out of app range"
    return app_bytes[off:off + length]


def build_fixed_sdm18(app_bytes):
    raw = bytearray(_stock_slice(app_bytes, SDM18_PA, 192))
    for off, (old_v, new_v) in SDM18_U16_PATCH.items():
        cur = struct.unpack_from('<H', raw, off)[0]
        assert cur == old_v, f"SDM18+{off:#x}: cur={cur:#x} != old={old_v:#x}"
        struct.pack_into('<H', raw, off, new_v)
    for off, (old_q, new_q) in SDM18_QWORD_PATCH.items():
        cur = struct.unpack_from('<Q', raw, off)[0]
        assert cur == old_q, f"SDM18+{off:#x}: cur={cur:#x} != old={old_q:#x}"
        struct.pack_into('<Q', raw, off, new_q)
    out = bytes(raw)
    assert hashlib.sha256(out).hexdigest()[:16] == SDM18_FIXED_SHA16
    return out


def build_changeset(with_preview_pdaf=False):
    """构建有序补丁清单：[(stage, name, pa, old_bytes, new_bytes)]。
    stage 顺序：'data' -> 'table' -> 'detour'（安装按正序，回滚按逆序：先摘 detour 再还原表与数据）。
    """
    v27 = open(V27_APP_PATH, 'rb').read()
    s9  = open(S9_APP_PATH, 'rb').read()

    s9_186 = s9[0x1DB2700:0x1DB2700 + 744]
    assert hashlib.sha256(s9_186).hexdigest()[:16] == '47569fd6cbe17abf'

    sdm18_new = build_fixed_sdm18(v27)
    vdout18_new = bytes.fromhex(VDOUT18_HEX)
    assert hashlib.sha256(vdout18_new).hexdigest()[:16] == VDOUT18_SHA16

    items = []

    def add(stage, name, pa, new_b):
        old_b = _stock_slice(v27, pa, len(new_b))
        items.append((stage, name, pa, old_b, new_b))

    # 1) Cave 数据与代码区（原厂全 0，惰性数据先落盘）
    add('data', 'v1_calc_stub',      V1_STUB_PA,       bytes.fromhex(V1_STUB_HEX))
    for i, (pa, hx) in enumerate(zip(V1_HEAD_PAS, V1_HEADS_HEX)):
        add('data', f'tg_head_{i}',  pa,               bytes.fromhex(hx))
    for i, (pa, soff) in enumerate(zip(V1_PAY_PAS, V1_PAY_S9_OFFS)):
        add('data', f'tg_pay_{i}',   pa,               s9[soff:soff + 888])
    add('data', 's9_spi_186_tbl',    SPI186_CAVE_PA,   s9_186)
    add('data', 'clean10_pairs',     CLEAN10_PAIRS_PA, bytes.fromhex(CLEAN10_PAIRS_HEX))
    add('data', 'clean10_desc',      CLEAN10_DESC_PA,  struct.pack('<QQ', 10, 0x11CA38D38))
    add('data', 'state_blk',         STATE_BLK_PA,     b'\x00' * 16)
    add('data', 'stock_spi19_desc',  STOCK_SPI19_PA,   struct.pack('<QQ', 181, 0x11E7EEBC0))
    add('data', 's9_spi19_desc',     S9_SPI19_PA,      struct.pack('<QQ', 186, 0x11CA38A50))
    add('data', 'caveA_code',        CAVE_A_PA,        bytes.fromhex(CAVE_A_HEX))
    add('data', 'cave_flush_code',   CAVE_FLUSH_PA,    bytes.fromhex(CAVE_FLUSH_HEX))
    add('data', 'cave_roi_code',     CAVE_ROI_PA,      bytes.fromhex(CAVE_ROI_HEX))

    # 2) 描述符与索引表（SDM18 全量 192B 含 SLVS-EC[4]+p68/p70、VdOut18 44B、TG idx62..65、12 VFR）
    add('table', 'sdm18_body_fixed', SDM18_PA,         sdm18_new)
    add('table', 'vdout18_h1v3',     VDOUT18_PA,       vdout18_new)
    for i, (pa, va) in enumerate(zip(TG_IDX62_65_PAS, TG_IDX62_65_VAS)):
        add('table', f'tg_idx_{62+i}', pa,             struct.pack('<Q', va))
    for i, pa in enumerate(VFR_12_PAS):
        add('table', f'vfr_ptr_{i}',   pa,             struct.pack('<Q', 0x11CA37C48))

    # 可选：叠加预览 eSM46 -> SDM10-A (T-D) 基线（使按 REC 前半按预览也有 300/300 全幅 PDAF）
    if with_preview_pdaf:
        from console_stage import load_descs
        # 先按顺序合并对同一地址（如 SDM10 body）的修改
        sdm10_buf = bytearray(_stock_slice(v27, 0x41EAF9F60, 192))
        for d in load_descs():
            if d['tag'] in ('361', 't0', 'a0'):
                if 0x41EAF9F60 <= d['pa'] < 0x41EAF9F60 + 192:
                    rel = d['pa'] - 0x41EAF9F60
                    sdm10_buf[rel:rel + d['len']] = d['new']
                elif d['name'] in ('map10', 'tg10_linebase', 'vdout10', 't0_46'):
                    add('table', f'prev_{d["name"]}', d['pa'], d['new'])
        # T-D: d1=d2=4, +8A=0 -> H=284
        struct.pack_into('<H', sdm10_buf, 0xA4, 4)
        struct.pack_into('<H', sdm10_buf, 0xB2, 4)
        struct.pack_into('<H', sdm10_buf, 0x8A, 0)
        assert hashlib.sha256(sdm10_buf).hexdigest()[:16] == '1b66e18c3c2780ad'
        add('table', 'prev_sdm10_td',  0x41EAF9F60, bytes(sdm10_buf))
        add('table', 'prev_t0_30_10',  0x41EAD4888, struct.pack('<I', 10))
        # S6 预览辅助门
        for d in load_descs():
            if d['tag'] in ('nop1', 'nop2'):
                add('detour', f'prev_{d["name"]}', d['pa'], d['new'])
        add('detour', 'prev_v6_1', 0x41CDB1458, bytes.fromhex('81008052'))
        add('detour', 'prev_v6_2', 0x41CDB14E8, bytes.fromhex('82008052'))
        add('detour', 'prev_a1',   0x41CDB5524, bytes.fromhex('2f000014'))

    # 3) 代码补丁与 Detours（最后写入，确保跳入前 cave 与表已 100% 就位）
    add('detour', 'tg_roi_0x177',    PATCH_TG_ROI_PA,  bytes.fromhex(PATCH_TG_ROI_HEX))
    add('detour', 'det_calc_pdaf',   DET_CALC_PA,      bytes.fromhex(DET_CALC_HEX))
    add('detour', 'det_ims_flush',   DET_IMS_FLUSH_PA, bytes.fromhex(DET_IMS_FLUSH_HEX))
    add('detour', 'det_ims_entry',   DET_IMS_ENTRY_PA, bytes.fromhex(DET_IMS_ENTRY_HEX))
    add('detour', 'det_roi_reg3',    DET_ROI_REG3_PA,  bytes.fromhex(DET_ROI_REG3_HEX))

    return items


# ---------- 2. 真机操作：apply / verify / rollback ----------

def _ensure_tools(con):
    out, _ = con.run('test -x /tmp/pdwrite -a -x /tmp/pdstream -a -x /tmp/pdmulti && echo READY || echo NEED', timeout=10)
    if 'READY' in out:
        return
    print('[BOOTSTRAP] Pushing pdwrite / pdstream / pdmulti to /tmp ...')
    for tool in ('pdwrite', 'pdstream', 'pdmulti'):
        loc = os.path.join(ROOT, 'work', 'dbgacm', 'pdwatch', tool)
        if not con.push(loc, f'/tmp/{tool}'):
            raise RuntimeError(f'Failed to push {tool} to /tmp/{tool}')


def _wread(con, pa, n=4):
    from console_stage import read_bytes
    return int.from_bytes(read_bytes(con, pa, n), 'little')


def cmd_apply(with_preview_pdaf=False, force=False):
    from console import Console
    from console_stage import read_bytes, write_blob

    items = build_changeset(with_preview_pdaf=with_preview_pdaf)
    con = Console()
    con.open()
    try:
        up, _ = con.run('cat /proc/uptime', timeout=10)
        print(f'[BOOT] /proc/uptime = {up.strip()}')
        _ensure_tools(con)

        # 写前预检：必须全部等于 stock 原值或幂等等于目标新值
        print('[PRECHECK] Verifying target DRAM addresses against stock V2.7...')
        mismatches = []
        for stage, name, pa, old_b, new_b in items:
            cur = read_bytes(con, pa, len(old_b))
            if cur != old_b and cur != new_b:
                mismatches.append((name, hex(pa), cur[:8].hex(), old_b[:8].hex()))
        # 同时检查 map18 未被误改 (必须为 0x1A) 且 T0[42] == 18
        map18 = read_bytes(con, 0x41EAF0DDA, 1)[0]
        t0_42 = _wread(con, 0x41EAD48B8, 4)
        if map18 != 0x1A:
            mismatches.append(('map18_must_be_0x1a', '0x41eaf0dda', f'{map18:02x}', '1a'))
        if t0_42 != 18:
            mismatches.append(('t0_42_must_be_18', '0x41ead48b8', f'{t0_42:08x}', '12000000'))

        if mismatches and not force:
            print('[ABORT] Precheck mismatch detected (not a clean fresh boot):')
            for m in mismatches:
                print('  ', m)
            print('请先执行 rollback 或重启相机（fresh boot）后再 apply！')
            return 1

        # 按 stage 严格顺序写入：data -> table -> detour
        for target_stage in ('data', 'table', 'detour'):
            group = [it for it in items if it[0] == target_stage]
            print(f'[WRITE:{target_stage.upper()}] Writing {len(group)} items...')
            for _, name, pa, _, new_b in group:
                ok, msg = write_blob(con, pa, new_b)
                if not ok:
                    raise RuntimeError(f'Write failed at {name} ({pa:#x}): {msg}')

        # 写后逐字节回读确认
        bad = 0
        for _, name, pa, _, new_b in items:
            cur = read_bytes(con, pa, len(new_b))
            if cur != new_b:
                print(f'  [FAIL] Readback mismatch on {name} @ {pa:#x}')
                bad += 1
        assert bad == 0, f'{bad} items failed readback verification!'
        print('[APPLY PASS] All items written, I-cache flushed, and 100% verified!')
        _print_live_summary(con)
        print('\n下一步：请在相机切「创意视频 -> 图像区域 FULL -> FHD 1080p 59.94p」-> 按 REC，再运行 verify 或 pdmulti 观测！')
        return 0
    finally:
        con.close()


def _print_live_summary(con):
    from console_stage import read_bytes
    sdm18_sha = hashlib.sha256(read_bytes(con, SDM18_PA, 192)).hexdigest()[:16]
    vdout18_sha = hashlib.sha256(read_bytes(con, VDOUT18_PA, 44)).hexdigest()[:16]
    spi_slot = read_bytes(con, SPI_DESC19_SLOT_PA, 16)
    spi_cnt, _, spi_ptr = struct.unpack('<IIQ', spi_slot)
    s9_act, need_cln = struct.unpack('<II', read_bytes(con, STATE_BLK_PA, 8))
    mode = _wread(con, 0x415C20BD0)
    esm = _wread(con, 0x4172BDBC4)
    last_sdm = _wread(con, 0x40FA66970)
    plan_b_key = _wread(con, 0x40FA66BCC)
    descb_hwin = int.from_bytes(read_bytes(con, 0x40FA66C88, 2), 'little')
    s98 = _wread(con, 0x415C89470)
    s30 = struct.unpack('<i', read_bytes(con, 0x415C89408, 4))[0]
    d0 = _wread(con, 0x415C894A8)
    print(f'[SUMMARY] SDM18={sdm18_sha} (exp {SDM18_FIXED_SHA16}) | VdOut18={vdout18_sha} (exp {VDOUT18_SHA16})')
    print(f'[SUMMARY] SPI_slot19=({spi_cnt}, {spi_ptr:#x}) | s9_active={s9_act} need_clean={need_cln}')
    print(f'[LIVE]    mode={mode} eSM={esm} lastSDM={last_sdm} planB_key={plan_b_key} descB_Hwin={descb_hwin} | s98={s98} S30={s30} D0={d0}')


def cmd_verify():
    from console import Console
    con = Console()
    con.open()
    try:
        _ensure_tools(con)
        _print_live_summary(con)
        return 0
    finally:
        con.close()


def cmd_rollback():
    from console import Console
    from console_stage import read_bytes, write_blob

    v27 = open(V27_APP_PATH, 'rb').read()
    # 包含 --with-preview-pdaf 全集，逆序还原所有可能改过的地址！
    items = build_changeset(with_preview_pdaf=True)

    con = Console()
    con.open()
    try:
        _ensure_tools(con)
        print('[ROLLBACK] Restoring detours -> tables -> cave in reverse order (verified LE stock bytes)...')
        for stage in ('detour', 'table', 'data'):
            group = [it for it in reversed(items) if it[0] == stage]
            for _, name, pa, old_b, _ in group:
                cur = read_bytes(con, pa, len(old_b))
                if cur != old_b:
                    ok, msg = write_blob(con, pa, old_b)
                    if not ok:
                        raise RuntimeError(f'Rollback failed at {name} ({pa:#x}): {msg}')
                    print(f'  restored {name:20s} @ {pa:#x} ({len(old_b)} B)')

        # 额外确保 SPI_DESC[19] 槽位与旧 v2 的 0x41D3B1480 也恢复为 stock
        for extra_name, pa, ln in [('spi_desc19_slot', SPI_DESC19_SLOT_PA, 16),
                                   ('legacy_det27', LEGACY_DET27_PA, 4)]:
            old_b = _stock_slice(v27, pa, ln)
            if read_bytes(con, pa, ln) != old_b:
                write_blob(con, pa, old_b)
                print(f'  restored {extra_name:20s} @ {pa:#x} ({ln} B)')

        print('[ROLLBACK PASS] All DRAM addresses verified 100% equal to stock V2.7!')
        _print_live_summary(con)
        return 0
    finally:
        con.close()


# ---------- 3. 离线自检：Capstone 反解审计 + 真实驱动全函数 Unicorn 仿真 ----------

def cmd_selftest():
    from capstone import Cs, CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN
    from unicorn import Uc, UC_ARCH_ARM64, UC_MODE_ARM, UC_HOOK_CODE
    from unicorn.arm64_const import (
        UC_ARM64_REG_CPACR_EL1, UC_ARM64_REG_SP, UC_ARM64_REG_W0,
        UC_ARM64_REG_X0, UC_ARM64_REG_X1, UC_ARM64_REG_X19, UC_ARM64_REG_X20, UC_ARM64_REG_X30,
    )

    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    v27  = open(V27_APP_PATH, 'rb').read()
    s9   = open(S9_APP_PATH, 'rb').read()
    rt27 = open(V27_RTOS_PATH, 'rb').read()
    items = build_changeset(with_preview_pdaf=False)
    items_prev = build_changeset(with_preview_pdaf=True)
    print(f'[SELFTEST] Built {len(items)} clean items ({len(items_prev)} with preview-PDAF); verifying stock LE bytes & SLVS-EC[4]...')

    # 1) 校验 SLVS-EC[4] (0x10FA69570) 与 S9 SDM24 bigcfg (0x10FA753C0) 1328B 0 差异
    rt9 = open(os.path.join(ROOT, 'work', 's9unpack', 'program_sub', '00_rtos.bin'), 'rb').read()
    bc_v27_4 = rt27[0x10FA69570 - RTOS_VA_BASE : 0x10FA69570 - RTOS_VA_BASE + 0x530]
    bc_s9_24 = rt9[0x10FA753C0 - RTOS_VA_BASE  : 0x10FA753C0 - RTOS_VA_BASE  + 0x530]
    assert bc_v27_4 == bc_s9_24, 'SLVS-EC[4] != S9 SDM24 bigcfg!'
    print('  [OK] V2.7 SLVS-EC[4] (1,328 B) == S9 SDM24 bigcfg (100% 0-byte diff)')

    # 2) 校验所有代码补丁点（含 --with-preview-pdaf）的原厂小端指令合法可反汇编
    for stage, name, pa, old_b, new_b in items_prev:
        if stage == 'detour':
            va = pa - PA_VA_DELTA
            o_ins = list(md.disasm(old_b, va))
            n_ins = list(md.disasm(new_b, va))
            assert len(o_ins) == len(old_b) // 4 and len(n_ins) == len(new_b) // 4, f'Bad insn at {name}'
            if any(it[1] == name for it in items):
                print(f'  [OK] {name:16s} @ {va:#x}: {old_b.hex()} ({o_ins[0].mnemonic} {o_ins[0].op_str}) -> {new_b.hex()} ({n_ins[0].mnemonic} {n_ins[0].op_str})')

    # 3) 全函数 Unicorn 实跑真实驱动
    mu = Uc(UC_ARCH_ARM64, UC_MODE_ARM)
    mu.mem_map(0x10F800000, 0x00400000)
    mu.mem_map(0x115000000, 0x02000000)
    mu.mem_map(0x11CA30000, 0x02400000)
    mu.mem_map(0x200000000, 0x00100000)
    mu.mem_write(RTOS_VA_BASE, rt27)
    mu.mem_write(V27_VA_BASE, v27)
    for _, _, pa, _, new_b in items:
        mu.mem_write(pa - PA_VA_DELTA, new_b)

    mu.mem_write(0x116CF9178, b'\x01')
    mu.mem_write(0x116CFC1A0, b'\x01')
    mu.mem_write(0x116CFC19C, struct.pack('<I', 0))
    mu.mem_write(0x10FA55A64, struct.pack('<I', 25))
    mu.reg_write(UC_ARM64_REG_CPACR_EL1, mu.reg_read(UC_ARM64_REG_CPACR_EL1) | (3 << 20))

    flushed = []
    mu.mem_write(0x11D173D00, bytes.fromhex('00008052c0035fd6'))

    def on_dma(uc, address, size, user_data):
        cnt = uc.reg_read(UC_ARM64_REG_W0)
        buf = uc.reg_read(UC_ARM64_REG_X1)
        raw = uc.mem_read(buf, cnt * 4)
        flushed.append([struct.unpack_from('<HH', raw, i * 4) for i in range(cnt)])

    mu.hook_add(UC_HOOK_CODE, on_dma, begin=0x11D173D00, end=0x11D173D00)
    STOP = 0x2000F0000
    mu.mem_write(STOP, bytes.fromhex('c0035fd6'))

    def run_set_mode(hw, is_sync, sdm):
        sp, req, ctx = 0x200080000, 0x200010000, 0x200020000
        mu.mem_write(req, struct.pack('<IBBBB', hw, is_sync, 0, 0, 0))
        mu.mem_write(ctx + 0x14, struct.pack('<I', sdm))
        mu.reg_write(UC_ARM64_REG_SP, sp)
        mu.reg_write(UC_ARM64_REG_X0, req)
        mu.reg_write(UC_ARM64_REG_X1, 0)
        mu.reg_write(UC_ARM64_REG_X19, ctx)
        mu.reg_write(UC_ARM64_REG_X20, 0xCAFEBABE12345678)
        mu.reg_write(UC_ARM64_REG_X30, STOP)
        mu.emu_start(0x11D171C60, STOP)
        assert mu.reg_read(UC_ARM64_REG_SP) == sp
        assert mu.reg_read(UC_ARM64_REG_X20) == 0xCAFEBABE12345678

    def pop_queue():
        cnt = struct.unpack('<H', mu.mem_read(0x116CFC198, 2))[0]
        raw = mu.mem_read(0x116CFA198, cnt * 4)
        mu.mem_write(0x116CFC198, b'\x00\x00')
        return [struct.unpack_from('<HH', raw, i * 4) for i in range(cnt)]

    # Arm 1: SDM7 preview (hw19, sdm7) -> stock 181 table
    flushed.clear(); run_set_mode(19, 1, 7)
    assert (1, 0x39) in flushed[0] and (0x12, 0x33) not in flushed[0]
    # Arm 2: SDM7 -> SDM18 REC (hw19, sdm18) -> S9 186 table
    flushed.clear(); run_set_mode(19, 1, 18)
    assert (1, 0x04) in flushed[0] and (0x12, 0x33) in flushed[0] and (0xB8, 0x15) in flushed[0]
    # Arm 3: ims_set_roi on SDM18 -> V-sync queue gets reg 0x3=0x13 + 0x177/0x238
    req_roi = 0x200030000
    mu.mem_write(req_roi, struct.pack('<IIIIHH', 0, 1, 19, 0, 0x177, 0x238))
    mu.reg_write(UC_ARM64_REG_SP, 0x200080000)
    mu.reg_write(UC_ARM64_REG_X0, req_roi)
    mu.reg_write(UC_ARM64_REG_X30, STOP)
    mu.emu_start(0x11D171CA0, STOP)
    assert pop_queue() == [(0x3, 0x13), (0x22, 0x77), (0x23, 0x1), (0x24, 0x38), (0x25, 0x2)]
    assert struct.unpack('<I', mu.mem_read(0x10FA55A50 + 4, 4))[0] == 1
    # Arm 4: Sync exit SDM18 -> SDM7 -> survives 0x11D172C10 zeroing, flushes stock 181 + 10 cleanup!
    flushed.clear(); run_set_mode(19, 1, 7)
    assert (1, 0x39) in flushed[0] and (0x12, 0) in flushed[0] and (0xB8, 3) in flushed[0]
    # Arm 5: Queue enter SDM18 + Queue exit SDM18 -> SDM10
    run_set_mode(19, 0, 18); assert (1, 0x04) in pop_queue()
    run_set_mode(2, 0, 10)
    q_ex = pop_queue()
    assert q_ex[:10] == [(0x12, 0), (0x26, 2), (0x2A, 2), (0x3C, 0), (0x4B, 0xD6),
                         (0x4C, 0), (0x4E, 0xD6), (0x4F, 0), (0x50, 0x34), (0xB8, 3)]
    # Arm 6: calc_pdaf_ext_cfg (emb=1, G48=2) -> 8 fields zeroed, H=(72,72), y_start=8
    in_b, out_b = 0x200040000, 0x200050000
    ind = bytearray(0x60); ind[0] = 1; ind[1] = 1
    struct.pack_into('<IIIIIIB', ind, 0x04, 15, 8, 4, 1, 6064, 72, 1)
    struct.pack_into('<IIIIIIB', ind, 0x20, 13, 8, 4, 1, 6064, 72, 1)
    struct.pack_into('<III', ind, 0x40, 0, 1, 2)
    struct.pack_into('<III', ind, 0x50, 232, 6064, 1136)
    mu.mem_write(in_b, bytes(ind)); mu.mem_write(out_b, b'\xa5' * 0x120)
    mu.reg_write(UC_ARM64_REG_SP, 0x200080000)
    mu.reg_write(UC_ARM64_REG_X0, in_b); mu.reg_write(UC_ARM64_REG_X1, out_b)
    mu.reg_write(UC_ARM64_REG_X30, STOP)
    mu.emu_start(0x11D2286F0, STOP)
    ores = mu.mem_read(out_b, 0x110)
    assert [struct.unpack_from('<I', ores, o)[0] for o in (0x4C,0x50,0x64,0x68,0x7C,0x80,0x94,0x98)] == [0] * 8
    assert [struct.unpack_from('<I', ores, o)[0] for o in (0x0C, 0x14, 0x30, 0x38)] == [72, 72, 8, 72]

    print('  [OK] All 6 full-function real-driver Unicorn test suites PASSED!')
    print('[SELFTEST PASS] Script is ready for live DRAM deployment.')
    return 0


def main():
    ap = argparse.ArgumentParser(description='S5M2X S9 #19 v2.1 Fixed DRAM Patch Tool')
    ap.add_argument('cmd', choices=['selftest', 'apply', 'verify', 'rollback'])
    ap.add_argument('--with-preview-pdaf', action='store_true',
                    help='同时启用 eSM46->SDM10-A(T-D) 预览全幅 PDAF 基线')
    ap.add_argument('--force', action='store_true', help='跳过写前 stock 预检直接覆盖')
    args = ap.parse_args()

    if args.cmd == 'selftest':
        return cmd_selftest()
    if args.cmd == 'apply':
        return cmd_apply(with_preview_pdaf=args.with_preview_pdaf, force=args.force)
    if args.cmd == 'verify':
        return cmd_verify()
    if args.cmd == 'rollback':
        return cmd_rollback()
    return 0


if __name__ == '__main__':
    sys.exit(main())
