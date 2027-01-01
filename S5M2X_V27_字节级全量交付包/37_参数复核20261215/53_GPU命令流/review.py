#!/usr/bin/env python3
"""Offline, read-only self-check for 53_GPU命令流 (VG command-stream producers).

No network, no emulator/QEMU, no device access, no writes outside this directory.
Run from repository root or anywhere:
    .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/53_GPU命令流/review.py
"""
from __future__ import annotations

import csv
import struct
import sys
from pathlib import Path

from capstone import CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN, Cs

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
MASTER = ROOT / "analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv"
APP = ROOT / "work/compress_pr_app.bin"
RTOS = ROOT / "work/unpacked/rtos/rtos.bin"
EMU = ROOT / "work/emus5m2x/s5m2.c"

EXPECTED_RIDS = [f"GPUDE-{n:04d}" for n in range(36, 47)]
ALLOWED_RESULTS = {"吻合", "限定", "差异", "未决"}
BASE = 0x11CA36000
VG_SUBMIT = 0xB2D8B0
VG_CALLERS = {0xB167C0, 0xB16800, 0xB16840, 0xB16880, 0xB169A4, 0xB18640, 0xB18C2C}
WRAPPERS = [
    # (function start, submit pc, callback literal addr, callback file offset)
    (0xB167A0, 0xB167C0, 0xB167D8, 0xB17630),
    (0xB167E0, 0xB16800, 0xB16818, 0xB16EC0),
    (0xB16820, 0xB16840, 0xB16858, 0xB17700),
    (0xB16860, 0xB16880, 0xB16898, 0xB16720),
]
DISPATCH_TABLE = 0x217FB30
DISPATCH_HANDLERS = [0xB164C0, 0xB166A0, 0xB16D10, 0xB16C90, 0xB16D90,
                     0xB16B50, 0xB16AC0, 0xB16A70, 0xB16750, 0xB16A00]
INIT_TABLE = 0x217FA60
INIT_KEYS = [1, 5, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 0]
INIT_FUNCS = [0xB177D0, 0xB178A0, 0xB16DF0, 0xB17490, 0xB17150, 0xB16FB0,
              0xB17080, 0xB16EE0, 0xB17560, 0xB172F0, 0xB173C0, 0xB17220, 0xB168A0]


def check(cond: bool, msg: str) -> None:
    if not cond:
        raise AssertionError(msg)


def u32(data: bytes, off: int) -> int:
    return struct.unpack_from("<I", data, off)[0]


def u64(data: bytes, off: int) -> int:
    return struct.unpack_from("<Q", data, off)[0]


def ptr_file(data: bytes, off: int) -> int:
    q = u64(data, off)
    check(BASE <= q < BASE + len(data), f"pointer @ {off:#x} not in app VA range: {q:#x}")
    return q - BASE


def disasm(data: bytes, start: int, end: int, skipdata: bool = False):
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    md.skipdata = skipdata
    return list(md.disasm(data[start:end], start))


def text(ins) -> str:
    return f"{ins.mnemonic} {ins.op_str}"


def direct_xrefs(data: bytes, target: int) -> list[tuple[int, str]]:
    out = []
    for i in range(0, len(data) - 4, 4):
        w = u32(data, i)
        if (w & 0xFC000000) not in (0x94000000, 0x14000000):
            continue
        imm = w & 0x03FFFFFF
        if imm & 0x02000000:
            imm -= 0x04000000
        if i + imm * 4 == target:
            out.append((i, "BL" if (w & 0xFC000000) == 0x94000000 else "B"))
    return out


def parse_vg_cmd(data: bytes, pos: int, limit: int):
    """Strict single-command parse using the emulator's 4-bit opcode model.

    VG only: LOAD_STATE regs restricted to VG word offsets 0xA00..0xE20
    (i.e. 0x2800..0x3804 / 4); LINK/CALL units/addresses plausibility-filtered.
    """
    if pos + 8 > limit:
        return None
    h, a = struct.unpack_from("<II", data, pos)
    op = h >> 28
    if op == 0:
        return (8, ("END", h)) if h <= 31 else None
    if op in (1, 2, 8, 9):
        return (8, (op, 0))
    if op == 3:
        cnt, reg = (h >> 16) & 0xFFF, h & 0xFFF
        if cnt == 0 or cnt > 0x10 or not (0xA00 <= reg <= 0xE20):
            return None
        size = (4 + cnt * 4 + 7) & ~7
        return (size, ("LOAD", cnt, reg)) if pos + 4 + size <= limit else None
    if op == 4:
        cnt = h & 0xFFFF
        if cnt == 0 or cnt > 32 or pos + 8 + cnt * 8 > limit:
            return None
        return (8 + cnt * 8, ("DATA", cnt))
    if op == 5:
        units = h & 0xFFFF
        if units == 0 or units > 0x1000 or not (0x100000 <= a < 0x80000000):
            return None
        return (8, ("LINK", a, units))
    if op == 6:
        units = h & 0xFFFF
        if units == 0 or units > 0x1000 or not (0x100000 <= a < 0x80000000):
            return None
        return (8, ("CALL", a, units))
    if op == 7:
        return (8, ("RET", 0))
    return None


def main() -> int:
    app = APP.read_bytes()
    rtos = RTOS.read_bytes()
    emu = EMU.read_text(encoding="utf-8", errors="replace")
    check(len(app) == 36_160_000, f"unexpected app size {len(app)}")

    # 1. Master table: these 11 GPUDE rows are unresolved; GPUDE-0060 is already 限定.
    with MASTER.open(encoding="utf-8-sig", newline="") as f:
        master = list(csv.DictReader(f))
    unresolved = [r["RID"] for r in master if r["RID"].startswith("GPUDE") and r["总体结论"] == "未决"]
    check(unresolved == EXPECTED_RIDS, f"master GPUDE unresolved mismatch: {unresolved}")

    # 2. rid.csv: five columns, exact 11 RID coverage/order, all 未决.
    with (HERE / "rid.csv").open(encoding="utf-8-sig", newline="") as f:
        reader = csv.DictReader(f)
        check(reader.fieldnames == ["rid", "test", "result", "detail", "source"],
              f"bad rid.csv header: {reader.fieldnames}")
        rid_rows = list(reader)
    check([r["rid"] for r in rid_rows] == EXPECTED_RIDS, "rid.csv RID order/coverage mismatch")
    for r in rid_rows:
        check(r["result"] in ALLOWED_RESULTS, f"bad result {r['result']} for {r['rid']}")
        check(r["result"] == "未决", f"{r['rid']} expected 未决, got {r['result']}")
        check(all(r[k].strip() for k in ("test", "detail", "source")), f"empty field in {r['rid']}")
        check(len(r["detail"]) >= 80, f"detail too thin for {r['rid']}")

    # 3. targets.csv schema and full RID coverage.
    with (HERE / "targets.csv").open(encoding="utf-8-sig", newline="") as f:
        treader = csv.DictReader(f)
        check(treader.fieldnames == ["rid", "module", "offset", "topic"],
              f"bad targets.csv header: {treader.fieldnames}")
        trows = list(treader)
    check({r["rid"] for r in trows} == set(EXPECTED_RIDS), "targets.csv must cover all 11 RIDs")
    check(all(r["module"] in {"app", "rtos", "emulator", "other"} for r in trows), "unexpected module")

    # 4. 0xB2D8B0: exactly 7 direct callers, all BL; key register flow and branch selection.
    xr = direct_xrefs(app, VG_SUBMIT)
    check({pc for pc, _ in xr} == VG_CALLERS, f"VG submit caller set mismatch: {sorted(pc for pc, _ in xr)}")
    check(all(kind == "BL" for _, kind in xr), "all VG submit xrefs must be BL")
    vg = "\n".join(text(i) for i in disasm(app, VG_SUBMIT, 0xB2D944))
    for needle in ["#0x14", "mov w1, #9", "[x19, #0x38]", "#0x500", "#0x504",
                   "#0x654", "#0x658", "#0x10000", "#0xffff"]:
        check(needle in vg, f"0xB2D8B0 missing {needle}")

    # 5. Four small wrappers: callback literal, desc+0x10/+0x20 sources, csel 0x12.
    for start, call_pc, lit, expected_cb in WRAPPERS:
        check(ptr_file(app, lit) == expected_cb, f"wrapper callback @ {lit:#x} mismatch")
        body = disasm(app, start, call_pc + 0x14)
        body_t = "\n".join(text(i) for i in body)
        for needle in ["str x2, [x1, #8]", "ldr x3, [x1]", "ldr w1, [x3, #0x10]",
                       "ldr w2, [x3, #0x20]", "ldr x0, [x0, #0x10]", "bl #0xb2d8b0",
                       "mov w1, #0x12", "csel w0, w0, w1, lt"]:
            check(needle in body_t, f"wrapper {start:#x} missing {needle}")
        call_ins = [i for i in body if i.address == call_pc]
        check(len(call_ins) == 1 and call_ins[0].mnemonic == "bl", f"wrapper {start:#x} call mismatch")

    # 6. Queue/submission producers 0xB168A0, 0xB184A0, 0xB18660: shared descriptor layout.
    q = "\n".join(text(i) for i in disasm(app, 0xB168A0, 0xB16A00))
    for needle in ["ldr x22, [x0, #0x20]", "ldr x24, [x22, #0x6a0]", "add x19, x19, #0x10",
                   "blr x2", "cmp w0, #0x12", "ldr w1, [x0, #0x10]", "ldr w2, [x0, #0x20]",
                   "ldr x0, [x22, #0x18]", "bl #0xb2d8b0"]:
        check(needle in q, f"0xB168A0 missing {needle}")
    a1 = "\n".join(text(i) for i in disasm(app, 0xB184A0, 0xB18652))
    for needle in ["ldr x0, [x4, #8]", "ldr x0, [x0]", "ldr w1, [x0, #0x10]",
                   "ldr w2, [x0, #0x20]", "ldr x0, [x20, #0x18]", "bl #0xb2d8b0"]:
        check(needle in a1, f"0xB184A0 path missing {needle}")
    a2 = "\n".join(text(i) for i in disasm(app, 0xB18660, 0xB18C40, skipdata=True))
    for needle in ["ldr x0, [x5, #8]", "ldr x0, [x0]", "ldr w1, [x0, #0x10]",
                   "ldr w2, [x0, #0x20]", "ldr x0, [x19, #0x18]", "bl #0xb2d8b0"]:
        check(needle in a2, f"0xB18660 path missing {needle}")

    # 7. VG object init: [obj+0x38] is derived from a config bit; 0x20/0x24 CHIP reads.
    init = "\n".join(text(i) for i in disasm(app, 0xB2D380, 0xB2D620, skipdata=True))
    for needle in ["ubfx x0, x2, #0x1c, #1", "str d0, [x1, #0x38]", "stp w3, w2, [x1, #0x40]",
                   "str w0, [x1, #0x48]", "#0x20", "#0x24", "mov w1, #9"]:
        check(needle in init, f"VG object init missing {needle}")

    # 8. 0xB166A0 dispatch: table pointer literal, 10 handlers, and resource-op semantics.
    check(ptr_file(app, 0xB16710) == DISPATCH_TABLE, "dispatch table pointer literal mismatch")
    check([ptr_file(app, DISPATCH_TABLE + 8 * i) for i in range(10)] == DISPATCH_HANDLERS,
          "dispatch handler table mismatch")
    disp = "\n".join(text(i) for i in disasm(app, 0xB166A0, 0xB16714))
    for needle in ["ldr w19, [x2, #4]", "ldr x2, [x22, x1, lsl #3]", "blr x2"]:
        check(needle in disp, f"0xB166A0 dispatcher missing {needle}")
    h2 = "\n".join(text(i) for i in disasm(app, 0xB16D10, 0xB16D8C))
    h3 = "\n".join(text(i) for i in disasm(app, 0xB16C90, 0xB16D0C))
    check("add w0, w0, #1" in h2, "0xB16D10 expected refcount +1")
    check("sub w0, w0, #1" in h3, "0xB16C90 expected refcount -1")

    # 9. 0x217FA60 init table: 13 (key, fn) entries used by VG context setup via literal 0xB18068.
    check(ptr_file(app, 0xB18068) == INIT_TABLE, "init table pointer literal mismatch")
    keys = [u32(app, INIT_TABLE + 0x10 * i) for i in range(13)]
    fns = [ptr_file(app, INIT_TABLE + 0x10 * i + 8) for i in range(13)]
    check(keys == INIT_KEYS, f"init table keys mismatch: {keys}")
    check(fns == INIT_FUNCS, f"init table funcs mismatch: {fns}")

    # 10. Negative scans: no LOAD_STATE-like immediate in OpenVG region; no static VG command stream.
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    md.skipdata = True
    ls_imms, op_imms = [], []
    for ins in md.disasm(app[0xB50000:0xBA0000], 0xB50000):
        if ins.mnemonic not in ("mov", "movz", "movk", "orr"):
            continue
        for part in ins.op_str.split(","):
            part = part.strip()
            if not part.startswith("#"):
                continue
            try:
                v = int(part[1:], 0)
            except ValueError:
                continue
            if not (0 <= v <= 0xFFFFFFFF):
                continue
            if (v >> 28) == 3 and 0xA00 <= (v & 0xFFF) <= 0xE01 and 1 <= ((v >> 16) & 0xFFF) <= 0x40:
                ls_imms.append((ins.address, hex(v)))
            if v in (0x10000000, 0x20000000, 0x50000000, 0x60000000,
                     0x70000000, 0x80000000, 0x90000000):
                op_imms.append((ins.address, hex(v)))
    check(len(ls_imms) == 0, f"unexpected LOAD_STATE-like immediates in VG lib: {ls_imms[:5]}")
    check({a for a, _ in op_imms} == {0xB9AA10, 0xB9AB24},
          f"unexpected single-opcode immediates in VG lib: {op_imms[:8]}")

    # Strict static command streams: must be a run of >=3 commands using VG reg window,
    # with an END terminator and at least one LOAD_STATE. Count must be 0.
    cands = []
    for off in range(0, len(app) - 32, 8):
        if (u32(app, off) >> 28) != 3:
            continue
        pos, ops, ended = off, [], False
        while pos < len(app) - 8 and len(ops) < 12:
            r = parse_vg_cmd(app, pos, len(app))
            if r is None:
                break
            ops.append(r[1])
            pos += r[0]
            if r[1][0] == "END":
                ended = True
                break
        if ended and len(ops) >= 3 and any(o[0] == "LOAD" for o in ops):
            cands.append((off, ops))
    check(len(cands) == 0, f"unexpected static VG-like command stream candidates: {cands[:3]}")
    # Accidental parse in high-entropy data (no END) is recorded as negative evidence only.
    acc = [parse_vg_cmd(app, 0x207B2B0, len(app)), parse_vg_cmd(app, 0x207B2B8, len(app))]
    check(acc[0] is not None and acc[1] is not None and all(x[1][0] != "END" for x in acc),
          "0x207b2b0 accidental parse note mismatch")

    # 11. Strings / assets: no VG opcode-name strings, no GPU firmware in rootfs, OpenVG users only.
    for absent in (b"PAR_LOAD_STATE", b"PAR_SEMAPHORE", b"PAR_CALL", b"PAR_RETURN",
                   b"PAR_NOP", b"PAR_RESTART", b"GC355"):
        check(absent not in app, f"unexpected app string {absent!r}")
    for present in (b"PAR_END_ST", b"PAR_LINK_ST", b"PAR_STALL_ST"):
        check(present in app, f"missing app string {present!r}")
    pb1 = (ROOT / "work/unpacked/others/07_postboot1_r/strings.txt").read_text(encoding="utf-8", errors="replace")
    pb5 = (ROOT / "work/unpacked/others/11_postboot5_r/strings.txt").read_text(encoding="utf-8", errors="replace")
    check("gmw_openvg_util.c" in pb1 and "OpenVG error" in pb1, "postboot1 OpenVG user string missing")
    check("OpenVG GMW Debug" in pb5, "postboot5 OpenVG user string missing")
    for rd in ("work/unpacked/rootfs0/strings", "work/unpacked/rootfs1/strings"):
        p = ROOT / rd
        if p.exists():
            blob = b"\n".join(x.read_bytes() for x in p.rglob("*.strings"))
            for token in (b"galcore", b"Vivante", b"GC355", b"OpenVG"):
                check(token not in blob, f"unexpected GPU token {token!r} in {rd}")
    for off, val in ((0x14C72C, 0x355), (0x14C730, 0x1215), (0x14C7E0, 0x1E2C7CC8),
                     (0x14C7E4, 0x0024207F), (0x14C7E8, 0x00010104)):
        check(u32(rtos, off) == val, f"RTOS GC355 record mismatch @ {off:#x}")
    for needle in ["unsigned opcode = header >> 28;", "case 0:", "case 9:",
                   "#define S5M2_GPU_VG_FE_ADDR   0x500", "#define S5M2_GPU_VG_FE_COUNT  0x504"]:
        check(needle in emu, f"emulator evidence missing: {needle}")

    print("PASS: 11 GPUDE 未决 rows; 7 VG submit callers, 4 wrappers, 3 queue/submit producers, "
          "desc+0x10/+0x20 layout, 0x500/0x504 vs 0x654/0x658 branch, 0xB166A0/0x217FB30 "
          "(resource-op dispatch, not VG opcodes), 0x217FA60 init table, negative opcode/static-stream "
          "scans, and GPU asset checks all verified.")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except AssertionError as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        sys.exit(1)
