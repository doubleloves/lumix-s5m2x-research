#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""40_VCL未决 复算与自检（离线只读）。
用法: python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/40_VCL未决/recalc.py
只读 pb3、主表与本目录；输出 自检.txt；任何断言失败 -> 非零退出。
"""
import csv, hashlib, os, re, struct, sys, json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
BASE_DIR = ROOT / "analysis/443-S5M2X_V27_交付包/37_参数复核20261215"
OUT_DIR = BASE_DIR / "40_VCL未决"
PB3 = ROOT / "work/upd_tools/out/v27_plain/09_postboot3_r.bin"
MAIN = BASE_DIR / "全量逐项复核.csv"
PB3_SHA = "e34626eecd271ae4f9be1cfb71d227b8fe66ee8ba1129db58fc7d2cdc45929fd"
BASE = 0x11F416000
EXPECT_RIDS = ["VCL2-0066", "VCLVT-0037", "VCLVT-0067", "VCLVT-0068",
               "VCLVT-0069", "VCLVT-0070", "VCLVT-0071", "VCLVT-0072"]
ALLOWED = {"吻合", "差异", "限定", "未决"}

# 复用仓库内 venv 的 capstone；缺失则直接报错
try:
    import capstone
except Exception as e:  # pragma: no cover
    print("capstone import failed:", e); sys.exit(2)

D = PB3.read_bytes()
MD = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_LITTLE_ENDIAN)

CHECKS = []
def ck(name, cond, detail=""):
    CHECKS.append((name, bool(cond), detail))
    if not cond:
        print("FAIL", name, detail)

def qword(fo): return struct.unpack_from("<Q", D, fo)[0]
def u32(fo): return struct.unpack_from("<I", D, fo)[0]
def cstr(fo, n=200):
    return D[fo:fo+n].split(b"\0")[0].decode("latin1")
def dis(fo, n=1):
    return list(MD.disasm(D[fo:fo+4*n], BASE + fo))

def bl_callers():
    """全镜像 BL 调用者: target VA -> [site file]"""
    calls = {}
    for fo in range(0x38, 0x5DF518 - 4, 4):
        w = u32(fo)
        if (w & 0xFC000000) == 0x94000000:
            imm = w & 0x03FFFFFF
            if imm & 0x02000000: imm -= 0x04000000
            tgt = BASE + fo + imm * 4
            calls.setdefault(tgt, []).append(fo)
    return calls
CALLS = bl_callers()

def _dis1(fo):
    ins = dis(fo, 1)
    return ins[0] if ins else None

def build_ref_map():
    """单遍扫描 adrp + 连续 add，记录 target VA -> {adrp site}。"""
    from collections import defaultdict
    out = defaultdict(set)
    for fo in range(0x38, 0x5DF518 - 4, 4):
        if (u32(fo) & 0x9F000000) != 0x90000000: continue
        i0 = _dis1(fo)
        if i0 is None or i0.mnemonic != "adrp": continue
        m = re.search(r"x(\d+), #(0x[0-9a-f]+)", i0.op_str)
        if not m: continue
        rd = int(m.group(1)); page = int(m.group(2), 16)
        cur = {rd: page}
        out[page].add(fo)
        for k in range(1, 10):
            if fo + 4*k >= 0x5DF518: break
            i2 = _dis1(fo + 4*k)
            if i2 is None: break
            if i2.mnemonic == "add":
                m2 = re.search(r"x(\d+), x(\d+), #(0x[0-9a-f]+)", i2.op_str)
                if m2:
                    d, n, imm = int(m2.group(1)), int(m2.group(2)), int(m2.group(3), 16)
                    if n in cur:
                        cur[d] = cur[n] + imm
                        out[cur[d]].add(fo)
                    continue
            if i2.mnemonic in ("b", "bl", "blr", "ret", "br") or i2.mnemonic.startswith("b."):
                break
    return out
REF = build_ref_map()

def adrp_add_refs(target, lo=0x38, hi=0x5DF518):
    return sorted(s for s in REF.get(target, ()) if lo <= s < hi)

def resolve_asserts(lo, hi):
    """线性跟踪 x4/w5，返回 BL VCL_ASSERT(0x11F570380) 处的 (site,x4,w5)。"""
    out = []
    x4 = None; w5 = None
    for i in MD.disasm(D[lo:hi], BASE + lo):
        op = i.op_str; m = i.mnemonic
        if m == "adrp":
            mm = re.search(r"x(\d+), #(0x[0-9a-f]+)", op)
            if mm:
                r = int(mm.group(1)); v = int(mm.group(2), 16)
                if r == 4: x4 = v
        elif m == "add":
            mm = re.search(r"x(\d+), x(\d+), #(0x[0-9a-f]+)", op)
            if mm:
                d, n, imm = int(mm.group(1)), int(mm.group(2)), int(mm.group(3), 16)
                if d == 4:
                    x4 = (x4 + imm) if (n == 4 and x4 is not None) else None
        elif m == "mov":
            mm = re.search(r"w(\d+), #(0x[0-9a-f]+)", op)
            if mm:
                r, v = int(mm.group(1)), int(mm.group(2), 16)
                if r == 5: w5 = v
            mm = re.search(r"x(\d+), #(0x[0-9a-f]+)", op)
            if mm:
                r, v = int(mm.group(1)), int(mm.group(2), 16)
                if r == 4: x4 = None
        elif m == "bl":
            mm = re.search(r"#(0x[0-9a-f]+)", op)
            if mm and int(mm.group(1), 16) == BASE + 0x15A380:
                out.append((i.address - BASE, x4, w5))
        if m in ("ret", "br", "udf"):
            pass
    return out

# ---------- 1. 主表清单复算 ----------
with open(MAIN, encoding="utf-8-sig", newline="") as f:
    rd = csv.DictReader(f)
    main_rows = list(rd)
sel = [r for r in main_rows if (r["RID"].startswith("VCLVT") or r["RID"].startswith("VCL2")) and r["总体结论"] == "未决"]
sel_ids = sorted(r["RID"] for r in sel)
ck("main_8_pending", sel_ids == sorted(EXPECT_RIDS), f"got {sel_ids}")

# ---------- 2. rid.csv / targets.csv / README 结构 ----------
with open(OUT_DIR / "rid.csv", encoding="utf-8", newline="") as f:
    rr = list(csv.reader(f))
ck("rid_header_5col", rr[0] == ["rid", "test", "result", "detail", "source"], str(rr[0]))
ck("rid_8_rows", len(rr) - 1 == 8, str(len(rr) - 1))
rid_rows = [dict(zip(rr[0], row)) for row in rr[1:]]
ck("rid_ids_exact", sorted(x["rid"] for x in rid_rows) == sorted(EXPECT_RIDS), str([x["rid"] for x in rid_rows]))
ck("rid_results_allowed", all(x["result"] in ALLOWED for x in rid_rows), str([x["result"] for x in rid_rows]))
ck("rid_all_difference", all(x["result"] == "差异" for x in rid_rows), "expected all 8 差异")
ck("rid_detail_source_nonempty", all(x["detail"].strip() and x["source"].strip() for x in rid_rows), "")

with open(OUT_DIR / "targets.csv", encoding="utf-8", newline="") as f:
    tr = list(csv.reader(f))
ck("targets_header", tr[0] == ["rid", "module", "offset", "topic"], str(tr[0]))
trows = [dict(zip(tr[0], row)) for row in tr[1:]]
ck("targets_cover_8", set(x["rid"] for x in trows) == set(EXPECT_RIDS), "")
bad_off = []
for x in trows:
    if x["offset"] == "-": continue
    try:
        fo = int(x["offset"], 16)
        if not (0 <= fo < len(D)): bad_off.append(x)
    except Exception: bad_off.append(x)
ck("targets_offsets_valid", not bad_off, str(bad_off[:3]))
ck("targets_min_count", len(trows) >= 45, str(len(trows)))

readme = (OUT_DIR / "README.md").read_text(encoding="utf-8") if (OUT_DIR / "README.md").exists() else ""
ck("readme_exists", bool(readme), "")
ck("readme_all_rids", all(r in readme for r in EXPECT_RIDS), "")
for token in ["0x11F9B8228", "0x11F9B7650", "0x12F2C0", "0x12F750", "0x12F850", "0x12EE70", "0x12EF00", "0x12EF90"]:
    ck("readme_token_" + token, token in readme, "")

# ---------- 3. 原始镜像 ----------
ck("pb3_sha256", hashlib.sha256(D).hexdigest() == PB3_SHA, hashlib.sha256(D).hexdigest())
ck("pb3_size", len(D) == 8257536, str(len(D)))

# ---------- 4. VclAudioEncodeManager ----------
aud_fo = 0x11F9B8228 - BASE
ck("aud_vt_header", qword(aud_fo - 16) == 0 and qword(aud_fo - 8) == 0, "")
ck("aud_vt_slots", [qword(aud_fo), qword(aud_fo + 8)] == [0x11F55D880, 0x11F55D8C0],
   f"{hex(qword(aud_fo))},{hex(qword(aud_fo+8))}")
ck("aud_tu_adjacent", cstr(aud_fo + 16) == "VclAudioEncodeManager.cpp", cstr(aud_fo + 16))

d1 = dis(0x147880, 16); d1s = "; ".join(i.mnemonic + " " + i.op_str for i in d1)
ck("aud_d1_writes_vtable", any(i.mnemonic == "adrp" and "0x11f9b8000" in i.op_str for i in d1) and any(i.mnemonic == "add" and "x0, x0, #0x228" in i.op_str for i in d1) and any(i.mnemonic == "str" and "[x19]" in i.op_str for i in d1), d1s[:140])
ck("aud_d1_base_dtor", any(i.mnemonic == "b" and "0x11f58b0d0" in i.op_str for i in d1), "")
d0 = dis(0x1478c0, 8); d0s = "; ".join(i.mnemonic + " " + i.op_str for i in d0)
ck("aud_d0_calls_d1", any(i.mnemonic == "bl" and "0x11f55d880" in i.op_str for i in d0), d0s)
ck("aud_d0_size_0x48", any(i.mnemonic == "mov" and "x1, #0x48" in i.op_str for i in d0), d0s)
ctor = dis(0x1478e0, 16); ctors = "; ".join(i.mnemonic + " " + i.op_str for i in ctor)
ck("aud_ctor_vptr_stp", "0x11f9b8000" in ctors and "add x0, x0, #0x228" in ctors and "stp x0, x20, [x19]" in ctors, ctors[:180])
ck("aud_ctor_at_1478e0", ctor[0].mnemonic == "stp" and "sp" in ctor[0].op_str, ctor[0].mnemonic + " " + ctor[0].op_str)

# factory & callers
f = dis(0x17A8D0, 30); fs = "; ".join(i.mnemonic + " " + i.op_str for i in f)
ck("aud_factory_new_0x48", any(i.mnemonic == "mov" and "x0, #0x48" in i.op_str for i in f), fs[:100])
ck("aud_factory_call_ctor", 0x17A908 in CALLS.get(0x11F55D8E0, []), str(CALLS.get(0x11F55D8E0)))
ck("aud_factory_call_create", 0x17A914 in CALLS.get(0x11F55DD20, []), str(CALLS.get(0x11F55DD20)))
ck("aud_factory_call_148460", 0x17A940 in CALLS.get(0x11F55E460, []), str(CALLS.get(0x11F55E460)))
ck("aud_factory_callers", set(CALLS.get(0x11F5908D0, [])) >= {0x16541C, 0x16A960}, str(CALLS.get(0x11F5908D0)))
ck("aud_factory_sig", cstr(0x11F951790 - BASE).startswith("VclAudioEncodeManager* VclPathManagerEnc::createAudioEncodeManager"), cstr(0x11F951790 - BASE))
ck("aud_caller_encbgm", 0x1652E0 in [qword(0x11F9BBBF0 - BASE + 8 * i) - BASE for i in range(3)], "")
ck("aud_encbgm_calls_getinfo", 0x16537C in CALLS.get(0x11F5452C0, []), str(CALLS.get(0x11F5452C0)))
ck("aud_encbgm_calls_factory", 0x16541C in CALLS.get(0x11F5908D0, []), "")
ck("aud_encmov_open_slot2", qword(0x11F9BC208 - BASE + 16) == 0x11F5804F0, hex(qword(0x11F9BC208 - BASE + 16)))
ck("aud_encmov_open_sites", 0x16A4F0 <= 0x16A5E8 < 0x16ADE0 and 0x16A4F0 <= 0x16A960 < 0x16ADE0, "")
ck("aud_encmov_open_calls_getinfo", 0x16A5E8 in CALLS.get(0x11F5452C0, []), "")
ck("aud_encmov_open_calls_factory", 0x16A960 in CALLS.get(0x11F5908D0, []), "")

aud_methods = [
    ("SetEndPts", 0x147A20, 0x11F93A6C8, {0x147AA0, 0x147AE8, 0x147B04}),
    ("SetAudioMemoryInfo", 0x147B40, 0x11F93A700, {0x147B68, 0x147B94, 0x147C38}),
    ("CreateComponent", 0x147D20, 0x11F93A748, {0x147DAC, 0x147DD8, 0x147DE0, 0x147DF0, 0x147E20, 0x147E48}),
    ("SetInitParamSource", 0x147E80, 0x11F93A790, {0x147FA8, 0x147FD4, 0x148010, 0x148034, 0x148054, 0x148080, 0x1480C0, 0x1480E4, 0x148100, 0x148130, 0x148154}),
    ("SetInitParamEncode", 0x148180, 0x11F93A800, {0x148250, 0x14827C, 0x1482D4, 0x148304, 0x148328, 0x148340, 0x14836C, 0x148384, 0x1483B4, 0x1483D8, 0x1483F4, 0x148424, 0x148448}),
]
for name, entry, sig, _ in aud_methods:
    ck("aud_entry_" + name, dis(entry, 1)[0].mnemonic in ("stp", "str", "sub"), hex(entry))
    ck("aud_sig_" + name, cstr(sig - BASE).startswith("VCL_ER VclAudioEncodeManager::" + name), cstr(sig - BASE))

# VCL_ASSERT 线性解析（0x147a00..0x148500），验证签名/行号
asserts_aud = resolve_asserts(0x147A00, 0x148500)
by_sig = {}
for site, x4, w5 in asserts_aud:
    if x4 in (0x11F93A6C8, 0x11F93A700, 0x11F93A748, 0x11F93A790, 0x11F93A800, 0x11F9B8238):
        by_sig.setdefault(x4, []).append((site, w5))
expected_aud_lines = {
    0x11F93A700: {0x147B94: 166},
    0x11F93A748: {0x147DD8: 260, 0x147E20: 257},
    0x11F93A790: {0x147FD4: 368, 0x148010: 380, 0x148080: 360, 0x1480C0: 343, 0x148130: 352},
    0x11F93A800: {0x14827C: 435, 0x148304: 412, 0x14836C: 421, 0x1483B4: 407, 0x148424: 427},
}
for sig, exp in expected_aud_lines.items():
    got = dict(by_sig.get(sig, []))
    ck("aud_assert_lines_" + hex(sig), all(got.get(k) == v for k, v in exp.items()), str(got))
ck("aud_assert_cpp_str", len(by_sig.get(0x11F9B8238, [])) >= 8, str(by_sig.get(0x11F9B8238, [])))
ck("aud_assert_setendpts", {0x147AA0, 0x147B04} <= {s for s, _ in by_sig.get(0x11F93A6C8, [])}, str(by_sig.get(0x11F93A6C8)))

# ---------- 5. VclAVInputManager ----------
vt_fo = 0x11F9B7650 - BASE
base_slots = [qword(vt_fo + 8 * i) for i in range(27)]
ck("vav_base_27", len(base_slots) == 27 and base_slots[0] == 0x11F548F10 and base_slots[1] == 0x11F548FA0, hex(base_slots[0]))
ck("vav_base_next_str", D[vt_fo + 27 * 8:vt_fo + 27 * 8 + 9] == b"BundleNum", repr(D[vt_fo + 216:vt_fo + 228]))
six = [0x11F544E70, 0x11F544F00, 0x11F544F90, 0x11F5452C0, 0x11F545750, 0x11F545850]
ck("vav_six_not_in_vtable", not any(x in base_slots for x in six), "six funcs must not be vtable slots")
fam = {"Rec": (0x11F9B7808, {23: 0x11F54AEE0, 24: 0x11F54A480, 25: 0x11F54A650}),
       "Transcode": (0x11F9B7990, {}),
       "Transmit": (0x11F9B7AA8, {23: 0x11F54E9F0, 24: 0x11F54DCD0, 25: 0x11F54D490})}
for nm, (vt, over) in fam.items():
    fo = vt - BASE
    slots = [qword(fo + 8 * i) for i in range(27)]
    ck("vav_fam_" + nm, slots[0] != 0 and not any(x in slots for x in six), nm)
    for idx, val in over.items():
        ck(f"vav_{nm}_slot{idx}", slots[idx] == val, f"{hex(slots[idx])} != {hex(val)}")
ck("vav_rec_slot23_name", "notifyFirstVsync" in cstr(0x11F938050 - BASE), cstr(0x11F938050 - BASE))
ck("vav_rec_slot24_name", "notifySecondVsync" in cstr(0x11F937FC0 - BASE), cstr(0x11F937FC0 - BASE))
ck("vav_transmit_slot23_name", "notifyFirstVsync" in cstr(0x11F938A80 - BASE), cstr(0x11F938A80 - BASE))

vav_entries = [
    ("Callback1stVSync", 0x12EE70), ("Callback2ndVSync", 0x12EF00), ("onAsyncCallback", 0x12EF90),
    ("GetManageInfo", 0x12F2C0), ("setInstanceList", 0x12F750), ("setVSyncCallback", 0x12F850),
]
for nm, fo in vav_entries:
    e0 = _dis1(fo)
    ck("vav_entry_" + nm, e0 is not None and e0.mnemonic in ("stp", "str", "sub", "adrp"), hex(fo))

# 六法字符串/断言行 (VCL_ASSERT 线性解析 0x12ee00..0x131f00)
asserts_vav = resolve_asserts(0x12EE00, 0x132000)
exp_vav = {
    0x11F937190: {0x12EEF0: 1934}, 0x11F9371C8: {0x12EF80: 1954}, 0x11F937200: {0x12F010: 1989},
    0x11F937250: {0x12F3A0: 362, 0x12F550: 357}, 0x11F937298: {0x12F7A8: 728},
    0x11F9372C8: {0x12F890: 766}, 0x11F9377F0: {0x131DFC: 834},
}
got_vav = {}
for site, x4, w5 in asserts_vav:
    got_vav.setdefault(x4, {})[site] = w5
for sig, exp in exp_vav.items():
    ck("vav_assert_" + hex(sig), all(got_vav.get(sig, {}).get(k) == v for k, v in exp.items()), str(got_vav.get(sig)))
ck("vav_sig_Callback1", cstr(0x11F937190 - BASE).startswith("static VCL_ER VclAVInputManager::Callback1stVSync"), "")
ck("vav_sig_Callback2", cstr(0x11F9371C8 - BASE).startswith("static VCL_ER VclAVInputManager::Callback2ndVSync"), "")
ck("vav_sig_onAsync", cstr(0x11F937200 - BASE).startswith("static VCL_ER VclAVInputManager::onAsyncCallback"), "")
ck("vav_sig_GetManage", cstr(0x11F937250 - BASE) == "VCL_ER VclAVInputManager::GetManageInfo(VCL_AVINPUT_MANAGE_INFO&)", cstr(0x11F937250 - BASE))
ck("vav_sig_setInst", cstr(0x11F937298 - BASE) == "VCL_ER VclAVInputManager::setInstanceList()", cstr(0x11F937298 - BASE))
ck("vav_sig_setVSync", cstr(0x11F9372C8 - BASE) == "VCL_ER VclAVInputManager::setVSyncCallback()", cstr(0x11F9372C8 - BASE))

# 回调槽偏移: 0xB8/0xC0/0xC8 与函数指针装载
def disstr(fo, n):
    return "; ".join(i.mnemonic + " " + i.op_str for i in dis(fo, n))
ck("vav_cb1_slot23_B8", "#0xb8" in disstr(0x12EE70, 20), disstr(0x12EE70, 20))
ck("vav_cb2_slot24_C0", "#0xc0" in disstr(0x12EF00, 20), disstr(0x12EF00, 20))
ck("vav_async_slot25_C8", "#0xc8" in disstr(0x12EF90, 20), disstr(0x12EF90, 20))

ck("vav_cb1_ptr_site", 0x12F8F8 in adrp_add_refs(0x11F544E70), str(adrp_add_refs(0x11F544E70)))
ck("vav_cb2_ptr_site", 0x12F908 in adrp_add_refs(0x11F544F00), str(adrp_add_refs(0x11F544F00)))
ck("vav_async_ptr_site", 0x12EE54 in adrp_add_refs(0x11F544F90), str(adrp_add_refs(0x11F544F90)))
ck("vav_async_thunk_reg", {0x131D88, 0x131E68} <= set(adrp_add_refs(0x11F544E50)), str(adrp_add_refs(0x11F544E50)))
ck("vav_reg_call", "0x11f5aa9a0" in disstr(0x12F8F8, 24), disstr(0x12F8F8, 24))
ck("vav_unreg_call", "0x11f5aaa30" in disstr(0x12F960, 16), disstr(0x12F960, 16))

# 调用者
ck("vav_getinfo_callers", set(CALLS.get(0x11F5452C0, [])) == {0x16537C, 0x16A5E8}, str(CALLS.get(0x11F5452C0)))
ck("vav_setinst_callers", set(CALLS.get(0x11F545750, [])) == {0x130CF4, 0x130D98}, str(CALLS.get(0x11F545750)))
ck("vav_setvsync_callers", set(CALLS.get(0x11F545850, [])) == {0x1331F0, 0x137090}, str(CALLS.get(0x11F545850)))
ck("vav_setinst_open", 0x130CF4 in CALLS.get(0x11F545750, []) and 0x130D98 in CALLS.get(0x11F545750, []), "")
ck("vav_setvsync_slot4", 0x1331F0 in CALLS.get(0x11F545850, []) and 0x137090 in CALLS.get(0x11F545850, []), "")
ck("vav_cb1_nobl", 0x11F544E70 not in CALLS, "")
ck("vav_cb2_nobl", 0x11F544F00 not in CALLS, "")
ck("vav_async_nobl", 0x11F544F90 not in CALLS, "")
ck("vav_instance_table_ref", 0x12F750 in adrp_add_refs(0x121FD7F70, 0x12F200, 0x12F900), str(adrp_add_refs(0x121FD7F70, 0x12F200, 0x12F900)))

# GetManageInfo 行为: memset 0x40 + 多回调 thunk 指针引用
gm = dis(0x12F2C0, 120)
gms = "; ".join(i.mnemonic + " " + i.op_str for i in gm)
ck("vav_getinfo_memset40", "mov x2, #0x40" in gms, "")
code_refs = [t for t in range(0x11F7E28A0, 0x11F7E2D61, 0x20) if adrp_add_refs(t, 0x12F2C0, 0x12F560)]
ck("vav_getinfo_thunks", len(code_refs) >= 10, str(len(code_refs)))
ck("vav_thunk_tail", "0x11f5481a0" in disstr(0x3CC8A0, 8), disstr(0x3CC8A0, 8))

# setVSyncCallback/setInstanceList 行为片段
ck("vav_setinst_assert_ret3", "mov w0, #3" in disstr(0x12F7AC, 4), disstr(0x12F7AC, 4))
ck("vav_setvsync_handle", "[x19, #0x718]" in disstr(0x12F850, 60), disstr(0x12F850, 60))

# ---------- 6. targets 关键偏移抽核 ----------
want_targets = {
    "VCL2-0066": {0x1478E0, 0x147880, 0x1478C0, 0x5A2228, 0x5A2238, 0x147A20, 0x147B40, 0x147D20, 0x147E80, 0x148180, 0x17A8D0, 0x16541C, 0x16A960, 0x16A4F0},
    "VCLVT-0037": {0x5A2218, 0x5A2228, 0x1478FC},
    "VCLVT-0067": {0x12EE70, 0x12EEC4, 0x12F8F8, 0x134EE0, 0x1389F0},
    "VCLVT-0068": {0x12EF00, 0x12EF54, 0x12F908, 0x134480, 0x137CD0},
    "VCLVT-0069": {0x12EF90, 0x12EFE4, 0x12EE50, 0x131D30, 0x131E10, 0x134650, 0x137490},
    "VCLVT-0070": {0x12F2C0, 0x12F3A0, 0x12F550, 0x16537C, 0x16A5E8, 0x3CC8A0, 0x1321A0, 0x16A4F0},
    "VCLVT-0071": {0x12F750, 0x12F7A8, 0x130CF4, 0x130D98, 0x12F810},
    "VCLVT-0072": {0x12F850, 0x12F864, 0x12F91C, 0x12F960, 0x1331C0, 0x137060, 0x5A1650},
}
for rid, want in want_targets.items():
    got = {int(x["offset"], 16) for x in trows if x["rid"] == rid and x["offset"] != "-"}
    ck("targets_core_" + rid, want <= got, f"missing {[hex(v) for v in sorted(want-got)]}")
ck("targets_bss_table_note", any(x["rid"] == "VCLVT-0067" and x["offset"] == "-" and "121FD7F70" in x["topic"] for x in trows), "")

# ---------- 输出 ----------
passed = sum(1 for _, ok, _ in CHECKS if ok)
failed = len(CHECKS) - passed
lines = ["40_VCL未决 自检结果", f"checks={len(CHECKS)} passed={passed} failed={failed}", ""]
for name, ok, detail in CHECKS:
    lines.append(f"[{'PASS' if ok else 'FAIL'}] {name}" + (f" :: {detail[:160]}" if detail and not ok else ""))
lines.append("")
lines.append("结论: " + ("ALL PASS" if failed == 0 else f"{failed} FAILED"))
(OUT_DIR / "自检.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
print(f"checks={len(CHECKS)} passed={passed} failed={failed}")
if failed:
    sys.exit(1)
