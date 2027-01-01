#!/usr/bin/env python3
"""Offline, read-only self-check for the GPUDE unresolved review (39_GPU未决).

No network, no emulator/QEMU, no device access, no writes outside this directory.
Run from repository root or anywhere:
    .venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/39_GPU未决/review.py
"""
from __future__ import annotations

import csv
import re
import struct
import sys
from collections import Counter
from pathlib import Path

from capstone import CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN, Cs

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
MASTER = ROOT / "analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv"
APP = ROOT / "work/compress_pr_app.bin"
RTOS = ROOT / "work/unpacked/rtos/rtos.bin"
EMU = ROOT / "work/emus5m2x/s5m2.c"
ETNAVIV_CMD = ROOT / "work/oss/panasonic/linux-4.19.124/drivers/gpu/drm/etnaviv/cmdstream.xml.h"
ETNAVIV_STATE = ROOT / "work/oss/panasonic/linux-4.19.124/drivers/gpu/drm/etnaviv/state.xml.h"

EXPECTED_RIDS = [f"GPUDE-{n:04d}" for n in list(range(36, 47)) + [60]]
EXPECTED_RESULTS = {rid: ("限定" if rid == "GPUDE-0060" else "未决") for rid in EXPECTED_RIDS}
ALLOWED_RESULTS = {"吻合", "限定", "差异", "未决"}
VMMIO_W = 0xB32600
VMMIO_R = 0xB32540
VMMIO_R2 = 0xB325C0
VG_SUBMIT = 0xB2D8B0
FE_SUBMIT = 0xB23D30
VG_SUBMIT_CALLERS = {0xB167C0, 0xB16800, 0xB16840, 0xB16880, 0xB169A4, 0xB18640, 0xB18C2C}
FE_SUBMIT_CALLERS = {0xB14944, 0xB2A000, 0xB2ABFC}


def check(cond: bool, msg: str) -> None:
    if not cond:
        raise AssertionError(msg)


def u32(data: bytes, off: int) -> int:
    return struct.unpack_from("<I", data, off)[0]


def branch_xrefs(data: bytes, targets: set[int]) -> list[tuple[int, int]]:
    """Return (pc, target) for direct BL/B instructions targeting targets."""
    out: list[tuple[int, int]] = []
    for i in range(len(data) // 4):
        w = struct.unpack_from("<I", data, i * 4)[0]
        if (w & 0xFC000000) not in (0x94000000, 0x14000000):
            continue
        imm = w & 0x03FFFFFF
        if imm & 0x02000000:
            imm -= 0x04000000
        tgt = i * 4 + imm * 4
        if tgt in targets:
            out.append((i * 4, tgt))
    return out


def disasm(data: bytes, start: int, end: int) -> list:
    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    return list(md.disasm(data[start:end], start))


def text_of(ins) -> str:
    return f"{ins.mnemonic} {ins.op_str}"


def main() -> int:
    # 1. Source set: exactly the 12 GPUDE unresolved rows in the master table.
    with MASTER.open(encoding="utf-8-sig", newline="") as f:
        master = list(csv.DictReader(f))
    expected = [r["RID"] for r in master if r["RID"].startswith("GPUDE") and r["总体结论"] == "未决"]
    check(expected == EXPECTED_RIDS, f"master GPUDE unresolved set mismatch: {expected}")

    # 2. rid.csv schema, coverage, and result values.
    with (HERE / "rid.csv").open(encoding="utf-8-sig", newline="") as f:
        reader = csv.DictReader(f)
        check(reader.fieldnames == ["rid", "test", "result", "detail", "source"], f"bad rid.csv header: {reader.fieldnames}")
        rows = list(reader)
    check([r["rid"] for r in rows] == EXPECTED_RIDS, f"rid.csv RID order/coverage mismatch")
    for r in rows:
        check(r["result"] in ALLOWED_RESULTS, f"bad result for {r['rid']}: {r['result']}")
        check(r["result"] == EXPECTED_RESULTS[r["rid"]], f"unexpected verdict for {r['rid']}: {r['result']}")
        check(r["test"].strip() and r["detail"].strip() and r["source"].strip(), f"empty field for {r['rid']}")
    counts = Counter(r["result"] for r in rows)
    check(counts == Counter({"未决": 11, "限定": 1}), f"result summary mismatch: {counts}")

    # 3. targets.csv: every RID covered, fields present.
    with (HERE / "targets.csv").open(encoding="utf-8-sig", newline="") as f:
        treader = csv.DictReader(f)
        check(treader.fieldnames == ["rid", "module", "offset", "topic"], f"bad targets.csv header: {treader.fieldnames}")
        trows = list(treader)
    check({r["rid"] for r in trows} == set(EXPECTED_RIDS), "targets.csv must cover all 12 RIDs")
    check(all(r["module"] in {"app", "rtos", "emulator"} for r in trows), "unexpected target module")

    app = APP.read_bytes()
    rtos = RTOS.read_bytes()
    emu = EMU.read_text(encoding="utf-8", errors="replace")
    cmd_h = ETNAVIV_CMD.read_text(encoding="utf-8", errors="replace")
    state_h = ETNAVIV_STATE.read_text(encoding="utf-8", errors="replace")
    check(len(app) == 36_160_000, f"unexpected app size {len(app)}")

    # 4. GPU MMIO helper call census: 524 BL to 0xB32600/0xB32540; no direct 0x2800..0x3804 w2 immediate.
    xrefs = branch_xrefs(app, {VMMIO_W, VMMIO_R, VMMIO_R2, VG_SUBMIT, FE_SUBMIT})
    def call_kind(pc: int) -> str:
        w = u32(app, pc)
        return "BL" if (w & 0xFC000000) == 0x94000000 else "B"

    bl_w = [pc for pc, t in xrefs if t == VMMIO_W and call_kind(pc) == "BL"]
    bl_r = [pc for pc, t in xrefs if t == VMMIO_R and call_kind(pc) == "BL"]
    check(len(bl_w) == 268 and len(bl_r) == 256, f"unexpected helper BL counts: W={len(bl_w)} R={len(bl_r)}")
    check(len(bl_w) + len(bl_r) == 524, "expected 524 GPU MMIO helper BL sites")

    md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
    w2_imms: dict[int, int] = {}
    for pc, _ in [(pc, VMMIO_W) for pc in bl_w] + [(pc, VMMIO_R) for pc in bl_r]:
        for ins in md.disasm(app[max(0, pc - 40):pc], max(0, pc - 40)):
            m = re.match(r"mov w2, #(0x[0-9a-f]+|\d+)$", text_of(ins))
            if m:
                w2_imms[pc] = int(m.group(1), 0)
    check(0x654 in w2_imms.values() and 0x658 in w2_imms.values(), "0x654/0x658 helper writes not found")
    check(0x500 in w2_imms.values() and 0x504 in w2_imms.values(), "0x500/0x504 helper writes not found")
    check(not (set(w2_imms.values()) & set(range(0x2800, 0x3805))), "unexpected VG state offset in helper w2 immediates")

    # 5. VG submit function at 0xB2D8B0.
    vg_ins = disasm(app, VG_SUBMIT, 0xB2D948)
    vg_text = "\n".join(text_of(i) for i in vg_ins)
    for needed in ["#0x14", "[x19, #0x38]", "#0x500", "#0x504", "#0x654", "#0x658", "#0x10000"]:
        check(needed in vg_text, f"VG submit missing {needed}")
    check("#0x14" in vg_text and "mov w1, #9" in vg_text, "VG submit idx/INTR_ENBL check failed")
    check(any(i.address == 0xB2D8F4 and i.mnemonic == "bl" and "#0xb32600" in i.op_str for i in vg_ins), "0x500 write call missing")
    check(any(i.address == 0xB2D90C and i.mnemonic == "bl" and "#0xb32600" in i.op_str for i in vg_ins), "0x504/0x658 write call missing")
    check(any(i.address == 0xB2D92C and i.mnemonic == "bl" and "#0xb32600" in i.op_str for i in vg_ins), "0x654 write call missing")
    vg_callers = {pc for pc, t in xrefs if t == VG_SUBMIT}
    check(VG_SUBMIT_CALLERS <= vg_callers, f"missing VG submit callers: {sorted(VG_SUBMIT_CALLERS - vg_callers)}")

    # 6. General FE submit at 0xB23D30.
    fe_ins = disasm(app, FE_SUBMIT, 0xB23E10)
    fe_text = "\n".join(text_of(i) for i in fe_ins)
    for needed in ["#0x14", "#0x654", "ubfx", "#0x10000", "#0x210000", "#0x658", "#0x3a4", "[x19, #0x98]", "[x19, #0x8c]"]:
        check(needed in fe_text, f"FE submit missing {needed}")
    fe_callers = {pc for pc, t in xrefs if t == FE_SUBMIT}
    check(FE_SUBMIT_CALLERS <= fe_callers, f"missing FE submit callers: {sorted(FE_SUBMIT_CALLERS - fe_callers)}")

    # 7. 29-slot event dispatcher at 0xB21570 and ISR read at 0xB2DF40.
    ev_ins = disasm(app, 0xB21570, 0xB21670)
    ev_text = "\n".join(text_of(i) for i in ev_ins)
    check("#0x1d" in ev_text and "#0x30" in ev_text and "[x3, #0x10]" in ev_text, "29-slot event structure check failed")
    isr_ins = disasm(app, 0xB2DF40, 0xB2DF60)
    isr_text = "\n".join(text_of(i) for i in isr_ins)
    check("#0x10" in isr_text and "mov w1, #9" in isr_text, "ISR +0x10 idx9 check failed")

    # 8. RTOS GC355 capability records used by the emulator profile.
    check([u32(rtos, o) for o in (0x14C72C, 0x14C730, 0x14C7E0, 0x14C7E4, 0x14C7E8)] ==
          [0x355, 0x1215, 0x1E2C7CC8, 0x0024207F, 0x00010104], "RTOS GC355 record 0 mismatch")
    check([u32(rtos, o) for o in (0x157EA4, 0x157EA8, 0x157F58, 0x157F5C, 0x157F60)] ==
          [0x355, 0x1215, 0x1E2C7CC8, 0x0024207F, 0x00010104], "RTOS GC355 copy A mismatch")
    check([u32(rtos, o) for o in (0x16CF4C, 0x16CF50, 0x16D000, 0x16D004, 0x16D008)] ==
          [0x355, 0x1215, 0x1E2C7CC8, 0x0024207F, 0x00010104], "RTOS GC355 copy B mismatch")

    # 9. Emulator VG model / GC355 profile evidence.
    for needle in [
        "unsigned opcode = header >> 28;",
        "#define S5M2_GPU_VG_FE_ADDR   0x500",
        "#define S5M2_GPU_VG_FE_COUNT  0x504",
        "#define S5M2_VG_CONTROL       (0x2800 / 4)",
        "#define S5M2_VG_EVENT         (0x3804 / 4)",
        "if (s->gpu_gc355 && offset == S5M2_GPU_VG_FE_COUNT)",
        "S5M2_GPU_CHIP_MODEL:",
        "s->gpu_gc355 = g_strcmp0(vg_profile, \"gc355/") == 0;",
    ]:
        check(needle in emu, f"emulator evidence missing: {needle}")
    for op in ("case 0:", "case 1:", "case 2:", "case 3:", "case 4:", "case 5:", "case 6:", "case 7:", "case 8:", "case 9:"):
        check(op in emu, f"emulator opcode case missing: {op}")

    # 10. Public GPL etnaviv: 5-bit FE opcodes and FE_COMMAND address/control; no VG state defs locally.
    for needle in ["FE_OPCODE_LOAD_STATE", "0x00000001", "FE_OPCODE_END", "0x00000002", "FE_OPCODE_DRAW_2D", "0x00000004"]:
        check(needle in cmd_h, f"etnaviv cmdstream evidence missing: {needle}")
    for needle in ["VIVS_FE_COMMAND_ADDRESS", "0x00000654", "VIVS_FE_COMMAND_CONTROL", "0x00000658", "VIVS_FE_COMMAND_CONTROL_ENABLE", "0x00010000"]:
        check(needle in state_h, f"etnaviv state evidence missing: {needle}")
    check("VIVS_VG_" not in state_h, "unexpected VG state definition in local etnaviv state.xml.h")

    # 11. galcore state-name strings: present/absent names limit what they can prove.
    for off, name in [(0x2181600, "PRE_STACK"), (0x2181610, "CMD_STACK"), (0x2181860, "PAR_2DRECT0_ST"),
                      (0x2181880, "PAR_2DDATA0_ST"), (0x21818C0, "PAR_LINK_ST"), (0x21818D0, "PAR_END_ST"),
                      (0x21818E0, "PAR_STALL_ST")]:
        check(app[off:off + len(name)] == name.encode(), f"missing state string {name} @ {off:#x}")
    for absent in [b"PAR_LOAD_STATE", b"PAR_SEMAPHORE", b"PAR_CALL", b"PAR_RETURN", b"PAR_NOP", b"PAR_RESTART", b"PAR_DATA_ST"]:
        check(absent not in app[0x2181600:0x2181A00], f"unexpected state string {absent!r}")

    print("PASS: GPUDE 12 rows (11 未决 + 1 限定 GPUDE-0060); "
          "firmware VG/FE submit paths, 524 MMIO call-site census, GC355 RTOS records, "
          "emulator model and etnaviv cross-checks all verified.")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except AssertionError as exc:
        print(f"FAIL: {exc}", file=sys.stderr)
        sys.exit(1)
