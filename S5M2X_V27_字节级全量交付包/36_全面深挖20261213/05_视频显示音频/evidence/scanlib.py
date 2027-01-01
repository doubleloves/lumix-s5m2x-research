#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""scanlib.py — pure-offline AArch64 literal/xref scanner for LUMIX S5M2X V2.7 components.

No camera, no QEMU, no network. Reads component files only.

Address conventions (per analysis/443-S5M2X_V27_交付包/05_数据/CANON.md):
  app (work/compress_pr_app.bin)     : VA = file + 0x1_1CA36000 ; PA = VA + 0x3_00000000
  09_postboot3_r.bin                 : VA = file + 0x1_21576000 ; PA = VA + 0x3_00000000
  rtos_x27.bin                       : VA = file + 0x1_0F926000
  0x0xxxxxxx                         : low-4GiB MMIO, VA == PA

Usage: import scanlib as S; S.adrp_add_xrefs(data, base_va, targets) ...
"""
import struct

M32 = 0xFFFFFFFF


def u32(b, o):
    return struct.unpack_from('<I', b, o)[0]


def u64(b, o):
    return struct.unpack_from('<Q', b, o)[0]


def sx(v, bits):
    if v & (1 << (bits - 1)):
        v -= (1 << bits)
    return v


def is_adrp(w):
    return (w & 0x9F000000) == 0x90000000


def adrp_target(w, off):
    immlo = (w >> 29) & 3
    immhi = (w >> 5) & 0x7FFFF
    imm = sx((immhi << 2) | immlo, 21) << 12
    rd = w & 0x1F
    page = (off & ~0xFFF)
    return rd, (page + imm) & 0xFFFFFFFFF  # 36-bit space is enough (app VA < 0x2_00000000)


def is_add_imm64(w):
    return (w & 0xFF800000) == 0x91000000


def add_imm(w):
    sh = (w >> 22) & 1
    imm = (w >> 10) & 0xFFF
    if sh:
        imm <<= 12
    rn = (w >> 5) & 0x1F
    rd = w & 0x1F
    return rd, rn, imm


def is_ldst64(w):
    # LDR/STR (unsigned offset) 64-bit: 0xF9400000 / 0xF9000000
    return (w & 0xFFC00000) in (0xF9400000, 0xF9000000)


def is_ldst32(w):
    return (w & 0xFFC00000) in (0xB9400000, 0xB9000000)


def ldst_addr(w, base):
    imm = ((w >> 10) & 0xFFF) * 8
    rn = (w >> 5) & 0x1F
    rt = w & 0x1F
    return rt, rn, base + imm


def is_movz(w):
    return (w & 0xFF800000) in (0xD2800000, 0x52800000)


def is_movk(w):
    return (w & 0xFF800000) in (0xF2800000, 0x72800000)


def movz_val(w):
    return ((w >> 5) & 0xFFFF) << (16 * ((w >> 21) & 3))


def movk_val(w):
    return ((w >> 5) & 0xFFFF) << (16 * ((w >> 21) & 3))


def scan(data, va_base=0):
    """Return dict of candidate lists:
       'adrp_add': [(file_off, rd, va)]
       'adrp_ldst': [(file_off, rd, va, is_store, is64)]
       'movconst': [(file_off, rd, value32)]  (movz [|movk] chains, max 4 insns)
    """
    n = len(data) // 4
    words = struct.unpack_from('<%dI' % n, data, 0)
    out = {'adrp_add': [], 'adrp_ldst': [], 'movconst': []}
    pending = {}  # rd -> (off, page)
    mz = {}       # rd -> (off, value)
    for i in range(n):
        w = words[i]
        off = i * 4
        # movz/movk chain (32-bit constants)
        if is_movz(w):
            rd = w & 0x1F
            mz[rd] = (off, movz_val(w))
        elif is_movk(w) and (w & 0x1F) in mz:
            rd = w & 0x1F
            o0, v = mz[rd]
            v |= movk_val(w)
            if i * 4 - o0 <= 12:
                mz[rd] = (o0, v)
                out['movconst'].append((o0, rd, v & M32))
            else:
                del mz[rd]
        elif not is_movk(w):
            mz.clear() if not is_movz(w) else None
        # adrp tracking
        if is_adrp(w):
            rd, tgt = adrp_target(w, off)
            pending[rd] = (off, tgt)
            continue
        # add xd, xn, #imm
        if is_add_imm64(w):
            rd, rn, imm = add_imm(w)
            if rn in pending:
                o0, page = pending[rn]
                out['adrp_add'].append((o0, rd, (page + imm + va_base) & 0xFFFFFFFFF))
            continue
        # ldr/str xN, [xM, #imm]
        if is_ldst64(w) or is_ldst32(w):
            rn = (w >> 5) & 0x1F
            if rn in pending:
                o0, page = pending[rn]
                is_store = ((w >> 22) & 1) == 0  # opc: 00 load / 01 store (unsigned-offset)
                out['adrp_ldst'].append((o0, w & 0x1F, page + ((w >> 10) & 0xFFF) * 8 + va_base,
                                         is_store, is_ldst64(w)))
            pending.pop(rn, None)
            continue
        # any other instruction that writes the adrp register invalidates it
        rd_writes = _rd_write(w)
        for r in rd_writes:
            pending.pop(r, None)
            mz.pop(r, None)
    return out


def _rd_write(w):
    """Conservative: list of GPR indices an instruction may write (only common encodings)."""
    res = []
    # most data-processing register forms: Rd = bits[4:0]
    top = w & 0x1F000000
    if top in (0x0A000000, 0x2A000000, 0x4A000000, 0x6A000000,  # and/orr/eor reg (32)
               0x8A000000, 0xAA000000, 0xCA000000, 0xEA000000,  # 64
               0x0B000000, 0x2B000000, 0x4B000000, 0x6B000000,  # add/sub shifted reg
               0x8B000000, 0xAB000000, 0xCB000000, 0xEB000000,
               0x1A000000, 0x3A000000, 0x5A000000, 0x7A000000,  # sbfm/ubfm family
               0x9A000000, 0xBA000000,
               0x11000000, 0x31000000, 0x51000000, 0x71000000,  # add/sub imm
               0x91000000, 0xB1000000, 0xD1000000, 0xF1000000,
               0x12800000, 0x32800000,  # movn/movz 32
               0x92800000, 0xB2800000,  # movn/movz 64
               0x12000000, 0x32000000, 0x52000000, 0x72000000,  # and/orr/eor imm (32)
               0x92000000, 0xB2000000, 0xD2000000, 0xF2000000,
               0x1B000000, 0x9B000000, 0x1AC00000, 0x9AC00000):
        res.append(w & 0x1F)
    return res


def find_xrefs(scanres, va, slack=0):
    """All adrp+add / adrp+ldst / movconst hits equal (or within slack of) va."""
    hits = []
    if isinstance(va, int):
        targets = [va]
    else:
        targets = list(va)
    for t in targets:
        for kind in ('adrp_add',):
            for off, rd, got in scanres[kind]:
                if got == t:
                    hits.append((kind, off, rd, got))
        for off, rd, got, is_store, is64 in scanres['adrp_ldst']:
            for t in targets:
                if got == t:
                    hits.append(('adrp_ldst', off, rd, t))
        for off, rd, got in scanres['movconst']:
            for t in targets:
                if got == t:
                    hits.append(('movconst', off, rd, t))
    return hits


def strings(data, minlen=4):
    """Yield (file_off, bytes) for printable ASCII runs."""
    out = []
    cur = []
    start = 0
    for i, c in enumerate(data):
        if 0x20 <= c <= 0x7E:
            if not cur:
                start = i
            cur.append(c)
        else:
            if len(cur) >= minlen:
                out.append((start, bytes(cur)))
            cur = []
    if len(cur) >= minlen:
        out.append((start, bytes(cur)))
    return out


def find_string(data, s):
    if isinstance(s, str):
        s = s.encode()
    res = []
    i = data.find(s)
    while i >= 0:
        res.append(i)
        i = data.find(s, i + 1)
    return res
