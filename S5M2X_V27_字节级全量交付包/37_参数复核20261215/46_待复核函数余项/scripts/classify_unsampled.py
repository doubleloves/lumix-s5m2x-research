#!/usr/bin/env python3
"""46_待复核函数余项：对 37_代码未定位/待复核函数相关性排序.csv 中 181 个未抽核函数做自动/静态分类。

只读：
  analysis/443-S5M2X_V27_交付包/37_参数复核20261215/37_代码未定位/待复核函数相关性排序.csv
  analysis/443-S5M2X_V27_交付包/37_参数复核20261215/10_反编译/伪代码/{module}/{entry}.c
  work/check443_1215/native/{module}/{entry}.{c,pc,blocks}
  work/compress_pr_app.bin
  work/unpacked/rtos/rtos.bin
  work/upd_tools/out/v27_plain/07_postboot1_r.bin
  work/upd_tools/out/v27_plain/09_postboot3_r.bin

只写：本目录 函数复核.csv 与 scripts/summary.json。
离线只读，不联网、不运行设备/模拟器。
"""
from __future__ import annotations

import collections
import csv
import json
import re
import struct
import sys
from pathlib import Path

import capstone

ROOT = Path(__file__).resolve().parents[5]
O = ROOT / "analysis/443-S5M2X_V27_交付包/37_参数复核20261215"
HERE = O / "46_待复核函数余项"
SRC_CSV = O / "37_代码未定位/待复核函数相关性排序.csv"
PSEUDO = O / "10_反编译/伪代码"
NATIVE = ROOT / "work/check443_1215/native"

MODS = {
    "app": (ROOT / "work/compress_pr_app.bin", 0x11CA36000, 0x1110000),
    "rtos": (ROOT / "work/unpacked/rtos/rtos.bin", 0x10F926000, 0xa9800),
    "pb1": (ROOT / "work/upd_tools/out/v27_plain/07_postboot1_r.bin", 0x11EDB6000, 0x640000),
    "pb3": (ROOT / "work/upd_tools/out/v27_plain/09_postboot3_r.bin", 0x11F416000, 0x7e0000),
}

CS = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_LITTLE_ENDIAN)
CS.detail = False

IMGS = {m: p.read_bytes() for m, (p, _b, _s) in MODS.items()}


def load_csv(p: Path):
    with p.open(encoding="utf-8-sig", newline="") as f:
        return list(csv.DictReader(f))


def norm_entry(s: str) -> str:
    return "0x" + format(int(s, 16), "X")


def off_of(s: str) -> int:
    return int(s, 16)


def dis(m: str, off: int, n: int = 1):
    """Disassemble at file offset off; capstone addresses/targets are file offsets."""
    if off < 0 or off >= len(IMGS[m]):
        return []
    return list(CS.disasm(IMGS[m][off:off + 4 * n], off))


def raw_at(m: str, off: int):
    x = dis(m, off, 1)
    return x[0] if x else None


def fmt_ins(i) -> str:
    return f"{i.mnemonic} {i.op_str}".strip()


def target_of(i):
    """Return direct branch/call/adr target operand as file offset if present."""
    if i is None:
        return None
    if i.mnemonic in ("bl", "b", "b.eq", "b.ne", "b.ls", "b.lo", "b.hi", "b.hs", "b.ge", "b.lt", "b.gt", "b.le", "cbz", "cbnz", "tbz", "tbnz", "adr", "adrp"):
        m = re.search(r"#(-?0x[0-9a-fA-F]+)", i.op_str)
        if m:
            return int(m.group(1), 16)
    return None


# ---- global static indexes -------------------------------------------------
def build_indexes():
    bl_targets = collections.defaultdict(set)
    all_branch_targets = collections.defaultdict(set)
    for m, (_p, _b, size) in MODS.items():
        im = IMGS[m]
        lim = min(len(im), size)
        for off in range(0, lim, 4):
            w = struct.unpack_from("<I", im, off)[0]
            if w >> 26 == 0x25:  # BL
                imm = w & 0x3FFFFFF
                if imm & 0x2000000:
                    imm -= 0x4000000
                t = off + imm * 4
                if t >= 0:
                    bl_targets[m].add(t)
                # collect as branch target too
                if t >= 0:
                    all_branch_targets[m].add(t)
            # B/B.cond/CBZ/TBZ targets: scan using capstone only for BL was too slow;
            # branches are collected per-entry on demand; BL is the strongest signal.
    pc_sets = collections.defaultdict(dict)
    for m in MODS:
        d = NATIVE / m
        if not d.is_dir():
            continue
        for f in d.glob("*.pc"):
            try:
                s = set(int(x, 16) for x in f.read_text().split())
            except Exception:
                continue
            if s:
                pc_sets[m][f.stem.lower()] = s
    return bl_targets, all_branch_targets, pc_sets


BL_TARGETS, ALL_BRANCH_TARGETS, PC_SETS = build_indexes()


# ---- warning parsing -------------------------------------------------------
def parse_warnings(m: str, entry: str):
    p = PSEUDO / m / f"{entry}.c"
    txt = p.read_text(errors="replace")
    out = {"PIC": [], "DEL": [], "JT": [], "TYPE": 0, "LOOP": 0, "IND": 0, "REST": 0, "OTHER": []}
    base = MODS[m][1]
    for line in txt.splitlines():
        if "WARNING" not in line:
            continue
        addr = None
        mm = re.search(r"0x([0-9a-fA-F]+)", line)
        if mm:
            addr = int(mm.group(1), 16) - base
        if "Possible PIC construction" in line:
            out["PIC"].append(addr)
        elif "Removing unreachable block" in line:
            out["DEL"].append(addr)
        elif "Could not recover jumptable" in line:
            out["JT"].append(addr)
        elif "Type propagation" in line:
            out["TYPE"] += 1
        elif "Do nothing block with infinite loop" in line:
            out["LOOP"] += 1
        elif "Treating indirect jump as call" in line:
            out["IND"] += 1
        elif "Restarted to delay deadcode" in line:
            out["REST"] += 1
        else:
            out["OTHER"].append(line.split("WARNING:")[1].strip())
    return out, txt


def warn_type_str(w, summary: str) -> str:
    parts = []
    if w["JT"]:
        parts.append(f"跳表未恢复×{len(w['JT'])}")
    if w["IND"]:
        parts.append(f"间接跳转当调用×{w['IND']}")
    if w["PIC"]:
        parts.append(f"PIC改调用为分支×{len(w['PIC'])}")
    if w["DEL"]:
        parts.append(f"删不可达块×{len(w['DEL'])}")
    if w["TYPE"]:
        parts.append(f"类型传播未收敛×{w['TYPE']}")
    if w["LOOP"]:
        parts.append(f"死循环空块×{w['LOOP']}")
    if w["REST"]:
        parts.append(f"延迟死码消除×{w['REST']}")
    if w["OTHER"]:
        parts.append("其他WARNING×%d" % len(w["OTHER"]))
    if not parts:
        return "无"
    return "+".join(parts)


# ---- entry features --------------------------------------------------------
def entry_features(m: str, entry: str):
    e = off_of(entry)
    first = dis(m, e, 8)
    first_txt = [fmt_ins(i) for i in first]
    # prologue within first 4 instructions
    pro4 = False
    pro_ins = ""
    for i in first[:4]:
        s = fmt_ins(i)
        if re.match(r"^(stp .*\[sp, #-|sub sp, sp, #|str x30, \[sp, #-|stp .*\[sp\], #-)", s):
            pro4 = True
            pro_ins = s
            break
    # previous instruction
    prev = None
    prev_txt = ""
    if e >= 4:
        pi = raw_at(m, e - 4)
        if pi:
            prev = pi.mnemonic
            prev_txt = fmt_ins(pi)
    # own pc set
    pcs = PC_SETS[m].get(entry.lower(), set())
    pcmin = min(pcs) if pcs else e
    pcmax = max(pcs) if pcs else e
    span = len(pcs) * 4
    # containing functions (other pc sets)
    inside = []
    for k, s in PC_SETS[m].items():
        if k == entry.lower():
            continue
        if e in s:
            inside.append((k, min(s), max(s)))
    bl_tgt = e in BL_TARGETS[m]
    return {
        "e": e,
        "first": first_txt,
        "pro4": pro4,
        "pro_ins": pro_ins,
        "prev": prev,
        "prev_txt": prev_txt,
        "pcmin": pcmin,
        "pcmax": pcmax,
        "span": span,
        "inside": inside,
        "bl_tgt": bl_tgt,
    }


def entry_status(feat, unaff: int):
    e = feat["e"]
    pcmin = feat["pcmin"]
    inside = feat["inside"]
    pro4 = feat["pro4"]
    bl = feat["bl_tgt"]
    prev = feat["prev"]
    terminal_prev = prev in ("udf", "nop", "ret", "br", "b") or prev is None
    # Strong real entry: prologue, or BL target with no containing function / boundary,
    # or a leaf entry right after padding/ret with pc_min == entry.
    if pro4:
        return "真实入口"
    if bl and not inside:
        return "真实入口"
    if prev in ("udf", "nop", "ret") and pcmin == e and not inside:
        return "真实入口"
    if not inside and pcmin == e and unaff == 0 and bl:
        return "真实入口"
    if not inside and pcmin == e and prev == "b" and unaff == 0 and bl:
        return "真实入口"
    if not inside and pcmin == e and unaff == 0 and prev in ("udf", "nop", "ret"):
        return "真实入口"
    if inside or pcmin < e or unaff > 0:
        return "中途入口"
    return "真实入口"


# ---- warning address analysis ---------------------------------------------
def is_near(delta: int, span: int) -> bool:
    return -0x100 <= delta <= max(int(span * 1.25) + 0x200, 0x1000)


def jt_kind(m: str, off: int, floor=None):
    """Classify an indirect-jump warning at file offset off."""
    at = raw_at(m, off)
    if at is None:
        return "other", "无法解码"
    pv = []
    for k in range(1, 46):
        po = off - 4 * k
        if floor is not None and po < floor:
            break
        prev_i = raw_at(m, po)
        if prev_i is not None:
            pv.append(prev_i)
    pv.reverse()
    txt = [fmt_ins(i) for i in pv]
    at_txt = fmt_ins(at)
    # real switch table: adr xR, #(warn+4) + add ... sxtb/sxth #2 + br
    adr_next = False
    for i in pv[-8:]:
        if i.mnemonic == "adr":
            t = target_of(i)
            if t == off + 4:
                adr_next = True
    add_sxt = any(i.mnemonic == "add" and ("sxtb #2" in i.op_str or "sxth #2" in i.op_str) for i in pv[-8:])
    table_ld = any(i.mnemonic in ("ldrh", "ldrb", "ldrsh", "ldrsb") for i in pv[-8:])
    if at.mnemonic == "br" and adr_next and add_sxt:
        return "switch", f"raw@{off:X}: {at_txt}；前文 adr #{off + 4:X}+add sxtb/sxth#2+{'ldrh/ldrb' if table_ld else '表索引'} → 真实 switch 跳表"
    # log/event indirect tail call: bl #0x8dc getter in prior ~40 insns
    bls = [i for i in pv if i.mnemonic == "bl"]
    log_getter = any(re.search(r"#0x8dc\b", i.op_str) for i in bls)
    if log_getter:
        # locate last bl #0x8dc and following mov
        return "log_tail", f"raw@{off:X}: {at_txt}；同窗有 bl #0x8dc（运行期日志/事件回调 getter）→ 间接日志尾调用误标为跳表"
    # indirect tail via getter: bl then mov xN,x0 then epilogue then br xN
    mbr = re.match(r"br\s+(x\d+)", at_txt)
    if at.mnemonic == "br" and mbr:
        reg = mbr.group(1)
        # nearest preceding bl
        last_bl = None
        for i in pv:
            if i.mnemonic == "bl":
                last_bl = i
        if last_bl is not None:
            after = [i for i in pv if i.address > last_bl.address]
            mov_reg = any(i.mnemonic == "mov" and i.op_str.replace(" ", "") == f"{reg},x0" for i in after)
            epi = any(i.mnemonic == "ldp" and "sp" in i.op_str for i in after[-6:])
            if mov_reg:
                return "log_tail", f"raw@{off:X}: {at_txt}；前文 bl {last_bl.op_str} → mov {reg},x0 + 栈恢复 → 间接回调/日志尾调用误标为跳表"
    # callback table / pointer loaded into br register
    if at.mnemonic == "br":
        mbr = re.match(r"br\s+(x\d+)", at_txt)
        reg = mbr.group(1) if mbr else "?"
        ldr = any(i.mnemonic.startswith("ldr") and i.op_str.replace(" ", "").startswith(reg + ",") for i in pv[-16:])
        if ldr:
            return "callback", f"raw@{off:X}: {at_txt}；{reg} 由前文 ldr/回调表/对象槽加载，非 adr 跳表 → 间接回调/尾调用（非 switch）"
        return "indirect", f"raw@{off:X}: {at_txt}；无 adr+表索引模式 → 间接尾调用（非 switch）"
    return "other", f"raw@{off:X}: {at_txt}（非 br，待人工复核）"


def pic_raw(m: str, off: int):
    at = raw_at(m, off)
    if at is None:
        return None, "无法解码"
    if at.mnemonic == "bl":
        return "bl", f"raw@{off:X}: {fmt_ins(at)}（bl 被改 branch）"
    return at.mnemonic, f"raw@{off:X}: {fmt_ins(at)}"


# ---- main classification ---------------------------------------------------
def classify_row(r):
    m = r["module"]
    entry = norm_entry(r["entry"])
    unaff = int(r["unaff_数"] or 0)
    w, txt = parse_warnings(m, r["entry"])
    feat = entry_features(m, entry)
    e = feat["e"]
    span = feat["span"]
    status = entry_status(feat, unaff)

    # --- entry evidence ---
    if feat["pro4"]:
        ent_ev = f"入口 prologue：{feat['pro_ins']}"
    elif feat["first"]:
        ent_ev = f"入口无标准 prologue，首指令：{feat['first'][0]}"
    else:
        ent_ev = "入口无法解码"
    sig = []
    if feat["bl_tgt"]:
        sig.append("是 BL 直接目标")
    if feat["pcmin"] < e and not (feat["pcmin"] < 0x1000 and e > 0x1000):
        sig.append(f"pc_min=0x{feat['pcmin']:X}<entry")
    if feat["inside"]:
        ins_names = ",".join(k for k, _a, _b in feat["inside"][:3])
        if feat["pro4"]:
            sig.append(f"虽在其他函数 .pc 覆盖内（{ins_names}），但入口有 prologue，判真实入口（覆盖来自尾调合并）")
        else:
            sig.append("落在其他函数 .pc 覆盖内：" + ins_names)
    if feat["prev"]:
        sig.append(f"前指令 {feat['prev_txt']}")
    ent_ev += "；" + "，".join(sig) if sig else ""

    # --- warning classification ---
    near = {"PIC": [], "DEL": [], "JT": [], "FAR_PIC": [], "FAR_DEL": [], "FAR_JT": []}
    for k in ("PIC", "DEL", "JT"):
        for a in w[k]:
            if a is None:
                continue
            d = a - e
            tgt = near[k] if is_near(d, span) else near["FAR_" + k]
            tgt.append((a, d))

    warn_ev = []
    labels = []
    advice = []

    # JT near
    jt_near_kinds = []
    for a, d in near["JT"]:
        kind, ev = jt_kind(m, a, floor=max(e, a - 4 * 45))
        jt_near_kinds.append((kind, ev, a, d))
        warn_ev.append(f"JT告警@{a:X}(Δ{d:+#x})：{ev}")
    # JT far
    jt_far_kinds = []
    for a, d in near["FAR_JT"]:
        kind, ev = jt_kind(m, a, floor=None)
        jt_far_kinds.append((kind, ev, a, d))
        warn_ev.append(f"JT告警@{a:X}(Δ{d:+#x}，本体外)：{ev}")

    if jt_near_kinds:
        kinds = {k for k, _ev, _a, _d in jt_near_kinds}
        midtag = "宿主函数内" if status == "中途入口" else ""
        if kinds == {"switch"}:
            labels.append(f"{midtag}真实警告（真实 switch 跳表未恢复，case 缺失）")
            advice.append("按 raw 补读跳表项与 case 指令；伪代码只保留分派器，不可据其判 case 分支")
        elif kinds <= {"log_tail"}:
            labels.append(f"{midtag}假阳性（间接日志尾调用误标为跳表）")
            advice.append("告警可忽略；入口本体伪代码主体可用，参数读写仍以 raw 复核")
        elif ("callback" in kinds or "indirect" in kinds) and "log_tail" in kinds:
            labels.append(f"{midtag}混合（真实间接回调 + 间接日志尾调用误标）")
            advice.append("逐条按 raw 区分：回调槽/对象函数指针项按真实间接调用；日志 getter 项忽略告警")
        elif kinds <= {"callback", "indirect", "log_tail"}:
            labels.append(f"{midtag}真实警告（间接回调/尾调用，非 switch）")
            advice.append("非 switch；按 raw 判定回调目标，伪代码主体可用于本函数")
        elif "switch" in kinds and (kinds & {"log_tail", "callback", "indirect"}):
            labels.append(f"{midtag}混合（真实 switch 跳表 + 间接回调/日志尾调用误标）")
            advice.append("逐条按 raw 区分：switch 项补读 case；回调/日志项忽略告警")
        else:
            labels.append("待人工复核（跳表告警模式未归类）")
            advice.append("回看 raw 分派器与目标表")

    # PIC near / DEL near
    pic_near = near["PIC"]
    del_near = near["DEL"]
    if pic_near:
        examples = []
        for a, d in pic_near[:3]:
            mn, ev = pic_raw(m, a)
            examples.append(f"@{a:X}(Δ{d:+#x}) {ev}")
        warn_ev.append("PIC告警：" + "；".join(examples))
        if m == "rtos" and entry == "0x1B310":
            labels.append("真实警告（PIC 改调用为分支，伪代码几乎全丢；尾调同 callee 0x2E610 触发 contained-call）")
            advice.append("伪代码不可用；以 raw 为准：44×bl 0x2E610 初始化指针表（w0=0..0x59），末尾 b 0x2E610")
        else:
            midtag = "宿主函数内" if status == "中途入口" else ""
            labels.append(f"{midtag}真实警告（PIC 改调用为分支，伪代码不完整/丢路径）")
            advice.append("回看 raw 中 bl 调用与分支；被改 branch 的调用/后续块不可依赖伪代码")
    if del_near and not pic_near:
        warn_ev.append("删块告警：" + ",".join(f"@{a:X}(Δ{d:+#x})" for a, d in del_near[:4]) + ("…" if len(del_near) > 4 else ""))
        if status == "中途入口":
            labels.append(f"告警位于宿主/覆盖范围内（删不可达块×{len(del_near)}，需随宿主函数复核）")
            advice.append("不单独作为函数入口；先归并到宿主函数，再按宿主 raw 判删块是否成立")
        else:
            # inspect whether deleted block is reachable from preceding fallthrough/branch
            reach = []
            for a, d in del_near[:3]:
                pi = raw_at(m, a - 4)
                at = raw_at(m, a)
                reach.append(f"@{a:X}: 前指令 {fmt_ins(pi) if pi else '?'}，块首 {fmt_ins(at) if at else '?'}")
            warn_ev.append("删块上下文：" + "；".join(reach))
            labels.append("真实警告（删不可达块，raw 显示可达路径被删/伪代码丢路径）")
            advice.append("按 raw 补回被删块；伪代码仅保留部分路径")
    elif del_near and pic_near:
        warn_ev.append(f"删块 {len(del_near)} 处，与 PIC 同源（地址紧随 bl）；例：" + ",".join(f"@{a:X}" for a, d in del_near[:5]))

    # far warnings (outside the entry body estimate)
    had_local = bool(labels)
    has_far_picdel = bool(near["FAR_PIC"] or near["FAR_DEL"])
    has_far_jt = bool(near["FAR_JT"])
    if has_far_picdel:
        ds = [d for _a, d in near["FAR_PIC"] + near["FAR_DEL"]]
        warn_ev.append(f"本体外 PIC/删块 {len(near['FAR_PIC'])}/{len(near['FAR_DEL'])} 处，Δ范围 {min(ds):+#x}..{max(ds):+#x}")
    if has_far_jt:
        fs = [d for _a, d in near["FAR_JT"]]
        warn_ev.append(f"本体外 JT 告警 {len(near['FAR_JT'])} 处，Δ范围 {min(fs):+#x}..{max(fs):+#x}")
    if has_far_picdel or has_far_jt:
        far_kinds = {k for k, _ev, _a, _d in jt_far_kinds}
        if had_local:
            labels.append("混合（本体告警 + 拖入区/覆盖范围告警）")
            advice.append("本体按 raw 复核；拖入/覆盖区告警可忽略")
        elif status == "中途入口":
            if far_kinds == {"switch"}:
                labels.append("告警位于宿主函数/覆盖范围内（真实 switch 跳表）")
            elif far_kinds <= {"log_tail"} and far_kinds:
                labels.append("告警位于宿主函数/覆盖范围内（间接日志尾调用误标）")
            elif has_far_picdel:
                labels.append("告警位于宿主函数/覆盖范围内（PIC/删不可达块）")
            else:
                labels.append("告警位于宿主函数/覆盖范围内（间接跳转/回调）")
            advice.append("不单独作为函数入口；告警随宿主函数复核，按宿主 raw 使用")
        else:
            if has_far_picdel and far_kinds == {"switch"}:
                labels.append("假阳性（相对入口本体；PIC/删块与 switch 告警均来自尾调/拖入区）")
            elif has_far_picdel and has_far_jt:
                labels.append("假阳性（相对入口本体；PIC/删块与间接跳转告警来自尾调/拖入区）")
            elif has_far_picdel:
                labels.append("假阳性（相对入口本体；PIC/删块告警来自尾调/拖入区）")
            elif far_kinds == {"switch"}:
                labels.append("假阳性（相对入口本体；告警来自尾调/拖入区的真实 switch）")
            elif far_kinds <= {"log_tail"} and far_kinds:
                labels.append("假阳性（相对入口本体；告警来自尾调/拖入区的日志尾调用）")
            else:
                labels.append("假阳性（相对入口本体；JT 告警来自尾调/拖入区）")
            advice.append("以入口本体 raw/伪代码为准；告警属被并入的尾调/拖入区，不影响本体语义")

    # type propagation
    if w["TYPE"]:
        if labels:
            labels.append("类型传播未收敛（过程性提示，非控制流缺陷）")
        else:
            labels.append("假阳性（类型不收敛）")
            advice.append("唯一告警为类型传播不收敛；无控制流影响，伪代码可用于本函数")

    # infinite loop
    if w["LOOP"]:
        if m == "rtos" and entry == "0x16870":
            # locate self-loop in raw
            loop_ev = ""
            for off in range(e, e + max(span, 0x200), 4):
                i = raw_at(m, off)
                if i and i.mnemonic == "b" and target_of(i) == off:
                    loop_ev = f"raw@{off:X}: b 0x{off:X}（b . 自环）"
                    break
            warn_ev.append("死循环告警：" + (loop_ev or "do{}while(true)"))
            labels.append("真实警告但非伪代码缺陷（raw 自环等待/挂死）")
            advice.append("raw 自环前完成写寄存器/内存操作；按 raw 判语义，伪代码可保留自环")
        else:
            labels.append("真实警告（死循环空块）")
            advice.append("回看 raw 自环是否真实错误/等待路径")

    # other warnings
    if w["REST"]:
        if not labels:
            labels.append("假阳性（过程性提示：重启延迟死码消除）")
            advice.append("无控制流影响，可按伪代码使用")
        warn_ev.append("另有 Restarted to delay deadcode elimination 提示")

    # --- no warnings ---
    if not labels:
        if unaff == 0:
            labels.append("无控制流告警（入口/主体干净）")
            advice.append("可直接使用该函数伪代码/raw")
        else:
            if status == "中途入口":
                labels.append("无控制流告警；unaff 真实（中途入口缺上下文）")
                advice.append("不单独作为函数入口；归并到宿主函数后使用")
            elif feat["pcmin"] < e or feat["inside"]:
                labels.append("无控制流告警；unaff 来自并入的尾调/覆盖区")
                advice.append("入口本体可用；unaff 出现处回看 raw 补上下文")
            else:
                labels.append("无控制流告警；unaff 为伪代码寄存器恢复伪影/待 raw 复核")
                advice.append("unaff 处不可直接引用；按 raw 复核寄存器来源")

    # combine
    judgment = f"{status}；" + "；".join(labels)
    # evidence
    ev_parts = [ent_ev]
    if unaff:
        ev_parts.append(f"unaff={unaff}")
    if w["JT"] or w["PIC"] or w["DEL"] or w["TYPE"] or w["LOOP"] or w["REST"]:
        ev_parts.extend(warn_ev)
        if not warn_ev:
            ev_parts.append(f"WARNING: {w}")
    else:
        ev_parts.append("伪代码无 WARNING")
    evidence = "；".join(ev_parts)
    if not advice:
        advice.append("按伪代码/raw 使用；无特殊告警")

    # dedup advice / labels preserving order
    def uniq(xs):
        seen = set()
        out = []
        for x in xs:
            if x not in seen:
                seen.add(x)
                out.append(x)
        return out

    judgment = f"{status}；" + "；".join(uniq(labels))
    advice_s = "；".join(uniq(advice))
    return {
        "module": m,
        "entry": entry,
        "相关层级": r["相关层级"],
        "原状态": r["状态"],
        "是否抽核": "否",
        "警告类型": warn_type_str(w, r["警告摘要"]),
        "判定": judgment,
        "证据": evidence,
        "建议": advice_s,
        "_debug": {
            "status": status,
            "unaff": unaff,
            "warn": {k: len(v) if isinstance(v, list) else v for k, v in w.items()},
            "span": span,
            "entry": e,
        },
    }


def main():
    rows = load_csv(SRC_CSV)
    todo = [r for r in rows if r["是否抽核"] != "是"]
    assert len(rows) == 250 and len(todo) == 181, (len(rows), len(todo))
    out_rows = []
    for r in todo:
        out_rows.append(classify_row(r))
    cols = ["module", "entry", "相关层级", "原状态", "是否抽核", "警告类型", "判定", "证据", "建议"]
    out_csv = HERE / "函数复核.csv"
    with out_csv.open("w", encoding="utf-8-sig", newline="") as f:
        wr = csv.DictWriter(f, fieldnames=cols, extrasaction="ignore")
        wr.writeheader()
        wr.writerows(out_rows)

    summary = {
        "total": len(out_rows),
        "by_module": dict(collections.Counter(x["module"] for x in out_rows)),
        "by_level": dict(collections.Counter(x["相关层级"] for x in out_rows)),
        "by_status": dict(collections.Counter(x["_debug"]["status"] for x in out_rows)),
        "by_warn_type": dict(collections.Counter(x["警告类型"] for x in out_rows)),
        "judgment_head": dict(collections.Counter(x["判定"].split("；", 1)[0] for x in out_rows)),
    }
    with (HERE / "scripts/summary.json").open("w", encoding="utf-8") as f:
        json.dump(summary, f, ensure_ascii=False, indent=2)
    print(json.dumps(summary, ensure_ascii=False, indent=2))


if __name__ == "__main__":
    main()
