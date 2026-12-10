#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""WF07 audit binary verifier (read-only).
- EEP gate/per-AF params from 18_eep_fix.bin
- AF gate function disassembly @app file 0x374450 (VA 0x1_1CDAA450)
- F-value table + index mapping
- AE ISO table 52x8B
- AF Info 4936B TLV schema in postboot5
- AWB temp[2] descriptors / eep curve / getters
Writes outputs next to this script; never modifies firmware.
"""
import struct, os, io, json

ROOT = r"<workdir>"
APP = os.path.join(ROOT, r"work\compress_pr_app.bin")
EEP = os.path.join(ROOT, r"work\upd_tools\out\v27_plain\18_eep_fix.bin")
EEP26 = os.path.join(ROOT, r"work\upd_tools\out\v26_plain\18_eep_fix.bin")
PB5 = os.path.join(ROOT, r"analysis\comps\11_postboot5_r.bin")
OUT = os.path.dirname(os.path.abspath(__file__))

app = open(APP, "rb").read()
eep = open(EEP, "rb").read()
eep26 = open(EEP26, "rb").read() if os.path.exists(EEP26) else b""

log = []
def p(s=""):
    log.append(s)

# ---------- 1. EEP dump ----------
p("=" * 70); p("1. 18_eep_fix.bin (V2.7) 0x5C00-0x5D00 u16 dump (offset:value/dec)")
for off in range(0x5C00, 0x5D00, 2):
    v = struct.unpack_from("<H", eep, off)[0]
    sv = struct.unpack_from("<h", eep, off)[0]
    if 0x5C1C <= off <= 0x5C84 or 0x5CD0 <= off <= 0x5CF0:
        p(f"  0x{off:05X}: {v:5d} (0x{v:04X}) signed={sv}")
p()
p("1b. claim check (V2.6 vs V2.7):")
for off in [0x5C20,0x5C22,0x5C24,0x5C26,0x5C2A,0x5C2E,0x5C30,0x5C40,0x5C42,0x5C46,0x5C60,0x5C62,0x5C64,0x5C66,0x5C7E,0x5CE4,0x5D90,0x5DAE,0x5DB8,0x56A0]:
    v27 = struct.unpack_from("<H", eep, off)[0]
    v26 = struct.unpack_from("<H", eep26, off)[0] if eep26 else -1
    p(f"   +0x{off:04X}: V27={v27:5d}  V26={v26:5d}")

# ---------- 2. F table ----------
p(""); p("=" * 70); p("2. F-value table @ app file 0x14F4DF0 (28 x u16)")
ft = struct.unpack_from("<28H", app, 0x14F4DF0)
p("   " + " ".join(str(x) for x in ft))
# claimed 1/3-stop sequence F1.0..F22 x100
std = [100,110,120,140,160,180,200,220,250,280,320,350,400,450,500,560,
       630,710,800,900,1000,1100,1300,1400,1600,1800,2000,2200]
p("   matches claimed F1.0-F22 (1/3 stop) sequence: " + str(list(ft) == std))
# index mapping: idx = 3*(code>>8) + ((code&0xFF)//85); test synthetic codes
def fval(code):
    idx = 3 * (code >> 8) + ((code & 0xFF) // 85)
    return ft[idx] if 0 <= idx < 28 else None
tests = {0x0000:100, 0x0055:110, 0x00AA:120, 0x0100:140, 0x0155:160, 0x01AA:180,
         0x0200:200, 0x0255:220, 0x02AA:250, 0x0300:280, 0x0355:320, 0x03AA:350,
         0x0400:400, 0x0455:450, 0x04AA:500, 0x0500:560, 0x0555:630, 0x05AA:710,
         0x0600:800, 0x0655:900, 0x06AA:1000, 0x0700:1100, 0x0755:1300, 0x07AA:1400,
         0x0800:1600, 0x0855:1800, 0x08AA:2000, 0x0900:2200}
bad = [(hex(c), fval(c), exp) for c, exp in tests.items() if fval(c) != exp]
p(f"   index formula check over 28 synthetic codes: {'OK' if not bad else 'MISMATCH '+str(bad)}")

# ---------- 3. ISO table ----------
p(""); p("=" * 70); p("3. AE ISO table @ app file 0x14F3E30 (claimed 52 x 8B)")
p("   off      code(u16) frac(s16) ISO(u32)")
rows = []
for i in range(52):
    off = 0x14F3E30 + i * 8
    code, frac, iso = struct.unpack_from("<HhI", app, off)
    rows.append((i, off, code, frac, iso))
    if i < 6 or i > 45 or iso in (12800,25600,51200,102400,204800):
        p(f"   [{i:2d}] 0x{off:07X} {code:5d} {frac:6d} {iso:7d}")
# check 0x14F3FD0 (after table) is next blob/zero
p(f"   byte after table @0x14F3FD0: {app[0x14F3FD0:0x14F3FD8].hex(' ')}")
# formula check
import math
err = 0
for i, off, code, frac, iso in rows:
    c = round(8 + 6 * math.log2(iso / 100.0))
    f = round(256 * math.log2(iso / 100.0))
    if c != code or f != frac:
        err += 1
        if err <= 10:
            p(f"   formula-mismatch [{i}] ISO={iso} code={code} pred={c} frac={frac} pred={f}")
p(f"   formula code=round(8+6*log2(ISO/100)), frac=round(256*log2(ISO/100)): mismatches={err}/52")
p(f"   ISO range {rows[0][4]}..{rows[-1][4]}; entries={len(rows)}; bytes={len(rows)*8} (0x{len(rows)*8:X})")
dups = {}
for i, off, code, frac, iso in rows:
    dups.setdefault(iso, []).append((i, code, frac))
p("   duplicate ISO values (dual-gain candidates):")
for iso, lst in dups.items():
    if len(lst) > 1:
        p(f"     ISO {iso}: {lst}")

# ---------- 4. AF gate disassembly ----------
p(""); p("=" * 70); p("4. AF gate @app file 0x374450 (VA 0x1_1CDAA450), capstone")
try:
    from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM
    md = Cs(CS_ARCH_ARM64, CS_MODE_ARM); md.detail = False
    base = 0x11CDAA450
    code = app[0x374450:0x3746C0]
    for ins in md.disasm(code, base):
        p(f"   {ins.address:09X}: {ins.mnemonic:8s} {ins.op_str}")
except Exception as e:
    p("   capstone error: " + repr(e))

# ---------- 5. eep pointer literal scan near gate ----------
p(""); p("=" * 70); p("5. literal-pool values 0x1_0F87xxxx referenced near 0x374450-0x374700")
litpat = b"\x00\x00\x87\x0f"
p("   (manual grep of raw 8B words not attempted; disassembly above shows adrp/ldr)")

# ---------- 6. AF Info schema in postboot5 ----------
p(""); p("=" * 70); p("6. AF Info 4936B schema @ analysis/comps/11_postboot5_r.bin file 0xB4228")
if os.path.exists(PB5):
    pb = open(PB5, "rb").read()
    tag, cnt = struct.unpack_from("<II", pb, 0xB4228)
    p(f"   group header: tag=0x{tag:08X} count={cnt}")
    total_payload = 0
    for i in range(min(cnt, 20)):
        t, tid, szkind, count, ptr, flag = struct.unpack_from("<IIIIII", pb, 0xB4240 + i * 24)
        size = szkind & 0xFFFF; kind = szkind >> 16
        payload = size * count
        total_payload += payload
        p(f"   [{i:2d}] tag=0x{t:08X} type_id={tid:2d} size={size} kind=0x{kind:04X} count={count} ptr=0x{ptr:08X} flag={flag} payload={payload}")
    p(f"   sum(payload over {cnt} members) = {total_payload}; +{cnt}*8 TLV headers = {total_payload + cnt*8}")
else:
    p("   postboot5 not found")

# ---------- 7. AWB temp descriptor + eep curve ----------
p(""); p("=" * 70); p("7. AWB temp[2] descriptors @app file 0x1CB8398 (27 x 0x18)")
for i in range(27):
    off = 0x1CB8398 + i * 0x18
    kelvin, mired = struct.unpack_from("<II", app, off)
    pa, pb_ = struct.unpack_from("<QQ", app, off + 8)
    exp_mired = round(1e6 / kelvin * 65536)
    ok = "OK" if abs(exp_mired - mired) <= 1 else f"DIFF(exp {exp_mired})"
    if i < 4 or i > 23 or i == 11:
        p(f"   [{i:2d}] K={kelvin:6d} mired=0x{mired:08X} ({mired/65536:.2f}) {ok} A_ptr=0x{pa:X} B_ptr=0x{pb_:X}")
p()
p("7b. eep curve 0x300 27 x (u16 A,u16 B):")
curve = []
for i in range(27):
    a, b = struct.unpack_from("<HH", eep, 0x300 + i * 4)
    curve.append((a, b))
p("   " + ", ".join(f"{a}/{b}" for a, b in curve))
p("   first/last: A " + f"{curve[0][0]}->{curve[-1][0]}" + ", B " + f"{curve[0][1]}->{curve[-1][1]}")
p("   index 11 (K=5000) pair = " + str(curve[11]) + "  (claim 2060/2054)")
p("   bytes after curve 0x36C-0x380: " + eep[0x36C:0x380].hex(" "))

# ---------- 8. EEP params around 0x384 / 0x3C0 / 0x44C / 0x690 / 0xC00 / 0x200/0x220 ----------
p(""); p("=" * 70); p("8. AWB eep param blocks (V2.7)")
for start, n, label in [(0x384,6,"0x384 6xu16"),(0x3C0,16,"0x3C0 16xu16"),(0x44C,8,"0x44C 8xu16"),
                        (0x690,3,"0x690 3xu16"),(0xC00,16,"0xC00 16xu16")]:
    vals = struct.unpack_from("<%dH" % n, eep, start)
    p(f"   {label}: {vals}")
for start in (0x200, 0x220, 0x300):
    vals = struct.unpack_from("<16H", eep, start)
    mono = all(vals[i] <= vals[i+1] for i in range(15))
    p(f"   0x{start:03X} 16xu16 (monotonic={mono}): {vals}")

open(os.path.join(OUT, "verify_bin.out.txt"), "w", encoding="utf-8").write("\n".join(log))
print("written", os.path.join(OUT, "verify_bin.out.txt"), len(log), "lines")
