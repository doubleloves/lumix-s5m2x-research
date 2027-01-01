#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""ns1_t0_read.py — a1rt 之后「下一枪」的 T0 同 boot 直读（0 改）

读什么（依据 NEXT_SHOT_PLAN_20261218.md §2 / §2.4.1）：
  1) S+0xC0 → R（record 槽 rs）；Punit[0] → P；0x15C8706C/6D；7 槽 PD_CTX[i][0]
  2) R 元数据: byte0, key, ROI(+0x6168), K(+0x61B8), w0(+0x61C4), anchor(+0x61CC)
  3) 【第一决定项】copy = R+0x61D0，0x3498 B（fill 真正读到的 snapshot 证物）
       copy.AC(copy+0xAC) / copy+0x6C(key) / +0xA0 / +0xB0 / +0x74
       copy+0xC0  s16[779]   ← fill 读的 s16 地址（face0）
       copy+0x192C s16[779]  ← face1
       copy+0x3188 覆盖图(0x30B)
       copy+0x191C+5..8 (block1 头 ROI)
  4) source PD_CTX[k] = argmin |copy.AC − (PD_CTX[k]+8)| → 读它的 block0/block1 全量 + flags
       block0: head +0xAEAC / s16 +0xAEBC / u32 +0xB4D4 / bit +0xC100 (+0x155F 第二表)
       block1: head +0xC718 / s16 +0xC728 / u32 +0xCD40 / bit +0xD96C
       flags : +0xADE8 flag0 / +0xADEC recval0 / +0xADF0 flag1 / +0xADF4 recval1
       另读 ps=0x15C8706C 的 block0/1（若不同）
  5) W+0x5C03（bit0 → M2 一票否）、desc8[idx]（cam+0xCC4 → 0x1_16E5B2A8+idx*0x2C0）、
     *0x1_0FA3B424(dedup key)、0x1_16EA66F0(last cold DTO 指针) / 0x1_16EA66EC、
     若 DTO 指针看着可读 → DTO+0xA074 / DTO+0xADE0 flags / DTO+0xA07E 抽检
  6) 末尾再读一次 S+0xC0：变了 → 本次快照已过时（作废重读）

用法:
  python3 work/round11/ns1_t0_read.py            # 读 + 打印 + 存 ns1_t0_<ts>.json / .raw
  python3 work/round11/ns1_t0_read.py --tag after
输出: work/round11/ns1_t0_<tag>_<HHMMSS>.json  (raw 块另存 .raw)

判读（§4 T0）：
  copy.s16 n_valid>0 → H2c（再看 ROI→H2d）；copy 全 0x7FFF → 进计数/ M1/M2
  copy.AC 命中 k≠6 或 copy.s16 ≠ PD_CTX[6].s16 → H2f
  W+0x5C03 bit0 ==0 → M2 否 → M1 首选
  block0+0x155F 第二表有 1 → M2 实锤（只有 P2 写）
  ROI H=0/W=0 → H2d
"""
import os
import sys
import json
import time
import struct
import argparse

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "work", "dbgacm", "console"))
from console import Console  # noqa: E402
from console_stage import read_bytes  # noqa: E402

# ---- 常量 ----
S = 0x1_15C893D8
PA_S = 0x4_15C893D8
R0 = 0x1_0FD61E18
PD_CTX = 0x1_15C22500
PD_STRIDE = 0xE2B8
PD_CTX_PA = 0x4_15C22500
PUNIT0_PA = 0x4_15C21A70
PUNIT8_PA = 0x4_15C21A78
DEDUP_PA = 0x4_0FA3B424
W5C03_PA = 0x4_0F875C03
CAM_CC4_PA = 0x4_172BD0A4
DESC8 = 0x1_16E5B2A8
LASTDTO_PA = 0x4_16EA66F0
LASTSLOT_PA = 0x4_16EA66EC
HEAD_PA = 0x4_15C8898C
CURSLOT_PA = 0x4_15C8706C
NEXTSLOT_PA = 0x4_15C8706D


def rd(con, pa, n):
    """分块读 n 字节（每块 2048B）。"""
    out = bytearray()
    while len(out) < n:
        k = min(2048, n - len(out))
        out += read_bytes(con, pa + len(out), k)
    return bytes(out)


def u32(con, pa):
    return int.from_bytes(read_bytes(con, pa, 4), "little")


def u64(con, pa):
    return int.from_bytes(read_bytes(con, pa, 8), "little")


def hist_s16(b):
    v = struct.unpack("<%dh" % (len(b) // 2), b)
    nv = sum(1 for x in v if x != 0x7FFF)
    vals = [x for x in v if x != 0x7FFF][:40]
    return nv, vals


def hist_u32(b):
    v = struct.unpack("<%dI" % (len(b) // 4), b)
    h = {}
    for x in v:
        h[x] = h.get(x, 0) + 1
    return {str(k): n for k, n in sorted(h.items(), key=lambda kv: -kv[1])[:6]}


def bitcount(b):
    return sum(bin(x).count("1") for x in b)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="run")
    args = ap.parse_args()
    ts = time.strftime("%H%M%S")
    out = {"ts": time.strftime("%Y-%m-%d %H:%M:%S"), "tag": args.tag}

    con = Console()
    con.open()

    # 1) pointers
    R = u64(con, PA_S + 0xC0)
    P0 = u64(con, PUNIT0_PA)
    P8 = u64(con, PUNIT8_PA)
    curslot = read_bytes(con, CURSLOT_PA, 1)[0]
    nextslot = read_bytes(con, NEXTSLOT_PA, 1)[0]
    head = read_bytes(con, HEAD_PA, 1)[0]
    out["R"] = hex(R)
    out["rs"] = (R - R0) // 0x96B8 if R else None
    out["Punit0"] = hex(P0)
    out["Punit8"] = hex(P8)
    out["curslot"] = curslot
    out["nextslot"] = nextslot
    out["head"] = head
    out["dedup_key"] = hex(u32(con, DEDUP_PA))
    out["W5C03"] = read_bytes(con, W5C03_PA, 1)[0]

    out["pdctx0"] = [u32(con, PD_CTX_PA + i * PD_STRIDE) for i in range(7)]

    if not R:
        print(json.dumps(out, ensure_ascii=False, indent=1))
        print("!! S+0xC0 == 0 → 无 record（0x37DE40 未命中）")
        con.close()
        return

    # 2) R metadata
    out["R_byte0"] = read_bytes(con, R + 0x300000000, 1)[0]
    out["R_key"] = hex(u32(con, R + 0x300000000 + 4))
    out["ROI"] = list(read_bytes(con, R + 0x300000000 + 0x6168, 4))
    out["K"] = u32(con, R + 0x300000000 + 0x61B8)
    out["w0"] = u32(con, R + 0x300000000 + 0x61C4)
    out["anchor"] = u32(con, R + 0x300000000 + 0x61CC)

    # 3) copy = R+0x61D0 (0x3498)
    copy = rd(con, R + 0x300000000 + 0x61D0, 0x3498)
    open(os.path.join(HERE, "ns1_t0_%s_%s_copy.raw" % (args.tag, ts)), "wb").write(copy)
    out["copy_AC"] = hex(int.from_bytes(copy[0xAC:0xB0], "little"))
    out["copy_6C"] = hex(int.from_bytes(copy[0x6C:0x70], "little"))
    out["copy_A0"] = int.from_bytes(copy[0xA0:0xA4], "little")
    out["copy_B0"] = int.from_bytes(copy[0xB0:0xB4], "little")
    out["copy_74"] = copy[0x74]
    b0 = copy[0xC0:0xC0 + 1558]
    b1 = copy[0x192C:0x192C + 1558]
    out["copy_s16_face0_nvalid"], out["copy_s16_face0_sample"] = hist_s16(b0)
    out["copy_s16_face1_nvalid"], out["copy_s16_face1_sample"] = hist_s16(b1)
    out["copy_cover_nz"] = sum(1 for x in copy[0x3188:0x3188 + 0x30B] if x)
    out["copy_roi_b1_head"] = list(copy[0x191C:0x191C + 12])

    # 4) source PD_CTX slot from copy.AC == PD_CTX[k]+8
    ac = int.from_bytes(copy[0xAC:0xB0], "little")
    src = None
    for i in range(7):
        tgt = PD_CTX + i * PD_STRIDE + 8
        if tgt == ac:
            src = i
            break
    out["copy_AC_match_slot"] = src

    slots_to_read = sorted(set([x for x in (src, curslot, 6) if x is not None and 0 <= x < 7]))

    def read_block(slot):
        base = PD_CTX_PA + slot * PD_STRIDE
        r = {}
        h0 = rd(con, base + 0xAEAC, 16)
        h1 = rd(con, base + 0xC718, 16)
        r["head0"] = list(h0)
        r["head1"] = list(h1)
        r["roi0"] = list(h0[5:9])
        r["roi1"] = list(h1[5:9])
        s0 = rd(con, base + 0xAEBC, 1558)
        s1 = rd(con, base + 0xC728, 1558)
        r["s16_0_nvalid"], r["s16_0_sample"] = hist_s16(s0)
        r["s16_1_nvalid"], r["s16_1_sample"] = hist_s16(s1)
        u0 = rd(con, base + 0xB4D4, 3116)
        u1 = rd(con, base + 0xCD40, 3116)
        r["u32_0_hist"] = hist_u32(u0)
        r["u32_1_hist"] = hist_u32(u1)
        bit0 = rd(con, base + 0xC100, 779)
        bit1 = rd(con, base + 0xD96C, 779)
        r["bit0_nz"] = sum(1 for x in bit0 if x)
        r["bit1_nz"] = sum(1 for x in bit1 if x)
        r["bit0_pop"] = bitcount(bit0)
        r["bit1_pop"] = bitcount(bit1)
        r["flags"] = {
            "flag0": read_bytes(con, base + 0xADE8, 1)[0],
            "recval0": u32(con, base + 0xADEC),
            "flag1": read_bytes(con, base + 0xADF0, 1)[0],
            "recval1": u32(con, base + 0xADF4),
        }
        r["second_tbl_155F_nz"] = sum(1 for x in rd(con, base + 0x155F, 0x30B) if x)
        # save raw for the source slot
        if slot == src:
            open(os.path.join(HERE, "ns1_t0_%s_%s_pdctx%d_block0.raw" % (args.tag, ts, slot)), "wb").write(s0)
            open(os.path.join(HERE, "ns1_t0_%s_%s_pdctx%d_block1.raw" % (args.tag, ts, slot)), "wb").write(s1)
        return r

    out["slots"] = {}
    for slot in slots_to_read:
        out["slots"][str(slot)] = read_block(slot)

    # 5) W5C03 bit0 / desc8 / last DTO
    out["W5C03_bit0"] = out["W5C03"] & 1
    idx = u32(con, CAM_CC4_PA)
    out["cam_CC4_desc_idx"] = idx
    try:
        d8 = rd(con, DESC8 + 0x300000000 + idx * 0x2C0, 0x2C0)
        out["desc8_flag0"] = int.from_bytes(d8[0x16C:0x170], "little")
        out["desc8_recval0"] = int.from_bytes(d8[0x170:0x174], "little")
        out["desc8_flag1"] = int.from_bytes(d8[0x174:0x178], "little")
        out["desc8_recval1"] = int.from_bytes(d8[0x178:0x17C], "little")
    except Exception as e:  # noqa: BLE001
        out["desc8_err"] = str(e)[:120]

    try:
        dto = u64(con, LASTDTO_PA)
        out["last_DTO"] = hex(dto)
        out["last_slot"] = u32(con, LASTSLOT_PA)
        if dto and dto < 0x1_000000000:
            pa = dto + 0x300000000
            out["DTO_A074"] = u32(con, pa + 0xA074)
            out["DTO_ADE0_flags"] = read_bytes(con, pa + 0xADE0, 12).hex()
    except Exception as e:  # noqa: BLE001
        out["dto_err"] = str(e)[:120]

    # 6) re-read S+0xC0 for staleness
    R2 = u64(con, PA_S + 0xC0)
    out["R_after"] = hex(R2)
    out["R_changed"] = (R2 != R)

    con.close()
    fn = os.path.join(HERE, "ns1_t0_%s_%s.json" % (args.tag, ts))
    json.dump(out, open(fn, "w"), ensure_ascii=False, indent=1)
    print(json.dumps(out, ensure_ascii=False, indent=1))
    print("\n[saved]", fn)


if __name__ == "__main__":
    main()
