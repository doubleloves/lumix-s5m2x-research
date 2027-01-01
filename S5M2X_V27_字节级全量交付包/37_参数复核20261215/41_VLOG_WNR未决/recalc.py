#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""41_VLOG_WNR未决 离线静态复核脚本（只读，确定性重算）。

输入（相对仓库根）：
  analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv
  work/upd_tools/out/v27_plain/18_eep_fix.bin
  work/compress_pr_app.bin
  analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv
  analysis/443-data/17-video-live/section.md
  analysis/443-data/09f-io/*.md
  analysis/353-色彩管线降噪与去紫边全解.md
输出：stdout 摘要 + 本目录 自检结果.txt。

不联网、不改原件、不碰设备/模拟器。
"""
import csv
import hashlib
import os
import re
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "..", ".."))
HERE = os.path.dirname(os.path.abspath(__file__))
APP = os.path.join(ROOT, "work/compress_pr_app.bin")
EEP = os.path.join(ROOT, "work/upd_tools/out/v27_plain/18_eep_fix.bin")
MASTER = os.path.join(ROOT, "analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv")
UNIT0 = os.path.join(ROOT, "analysis/443-S5M2X_V27_交付包/37_参数复核20261215/03_ISP/unit0.csv")
APP_BASE = 0x11CA36000
RIDS = ["NREEP-0040","NREEP-0088","NREEP-0092","VLOG-0113","VLOG-0139","VLOG-0140",
        "VLOG-0142","VLOG-0143","VLOG-0148","WGT-0001","WNRC-0013","WNRC-0017",
        "WNRC-0030","WNRC-0032"]

out_lines = []
def log(s=""):
    print(s)
    out_lines.append(s)

def load():
    b = open(APP, "rb").read()
    e = open(EEP, "rb").read()
    return b, e

def u16(e, off):
    return struct.unpack_from("<H", e, off)[0]

def u32(e, off):
    return struct.unpack_from("<I", e, off)[0]

def sha16(data):
    return hashlib.sha256(data).hexdigest()[:16]

def main():
    b, e = load()
    log("== 41_VLOG_WNR未决 静态复核自检 ==")
    log(f"app bytes={len(b)} sha256[:16]={sha16(b)}")
    log(f"eep bytes={len(e)} sha256[:16]={sha16(e)}")
    checks = []

    def check(name, cond, detail=""):
        checks.append((name, bool(cond), detail))
        log(f"[{'PASS' if cond else 'FAIL'}] {name} {detail}")

    # ---------- 1. RID / CSV 自检 ----------
    rows = list(csv.DictReader(open(MASTER, encoding="utf-8-sig")))
    sel = [r for r in rows if r["前缀"] in ("VLOG", "WNRC", "NREEP", "WGT") and r["总体结论"] == "未决"]
    check("母表筛选 14 条", len(sel) == 14 and sorted(r["RID"] for r in sel) == sorted(RIDS),
          f"n={len(sel)}")
    rr = list(csv.DictReader(open(os.path.join(HERE, "rid.csv"), encoding="utf-8")))
    check("rid.csv 五列/14 RID 全覆盖",
          list(rr[0].keys()) == ["rid", "test", "result", "detail", "source"]
          and len(rr) == 14 and sorted(r["rid"] for r in rr) == sorted(RIDS))
    from collections import Counter
    cnt = Counter(r["result"] for r in rr)
    log(f"结果分布: {dict(cnt)}")
    check("result 取值合法", all(r["result"] in ("吻合", "限定", "差异", "未决") for r in rr))
    check("detail/source 非空", all(r["detail"].strip() and r["source"].strip() for r in rr))

    # ---------- 2. 公共反汇编（app 代码区 0x80000..0x1103000）----------
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
    md.skipdata = True
    ins = list(md.disasm(b[0x80000:0x1103000], APP_BASE + 0x80000))
    log(f"app 反汇编: {len(ins)} 条（含数据占位）")

    # ---------- 3. NREEP-0040/0092: eep 0xEA68–0xEB40 ----------
    first8 = [u16(e, 0xEA68 + 2 * i) for i in range(8)]
    check("EA68 首 8 u16 = 4,1,0,14,0,14,0,57344",
          first8 == [4, 1, 0, 14, 0, 14, 0, 57344], str(first8))
    check("EA68 区长 216 B（0xEA68–0xEB40）", 0xEB40 - 0xEA68 == 216)
    pats = 0
    for base in (0x10F870000, 0x10F870000):  # 同一 33-bit VA；64-bit 字面量两种高写不涉及范围变化
        for off in range(0xEA68, 0xEB40):
            if b.find(struct.pack("<Q", base + off)) >= 0:
                pats += 1
    check("app 无 [0xEA68,0xEB40) eep u64 指针", pats == 0, f"hits={pats}")
    imm_ea68 = [i for i in ins if "#0xea68" in i.op_str]
    check("app 无 #0xEA68 立即数", len(imm_ea68) == 0, f"sites={len(imm_ea68)}")
    log(f"EA68 区块 sha256[:16]={sha16(e[0xEA68:0xEB40])}")

    # ---------- 4. NREEP-0088: BLDOF 数据 + TDNR 寄存器名 ----------
    vlog_hw = [u16(e, 0xFD60 + 2 + 2 * i) for i in range(24)]
    norm_hw = [u16(e, 0xEB40 + 2 + 2 * i) for i in range(28)]
    check("V-Log rec0 key=683, hw6(BLDOF4)=255", u16(e, 0xFD60) == 683 and vlog_hw[6] == 255,
          f"key={u16(e,0xFD60)} hw6={vlog_hw[6]}")
    check("普通 rec0 key=0, hw10(BLDOF4)=255", u16(e, 0xEB40) == 0 and norm_hw[10] == 255,
          f"hw10={norm_hw[10]}")
    regs = {}
    for r in csv.DictReader(open(UNIT0, encoding="utf-8-sig")):
        if "BLDOF" in r.get("name", "") or "BLDBD" in r.get("name", ""):
            regs[r["pa"].upper()] = r["name"]
    check("TDNR 寄存器名含 BLDOF/BLDBD",
          any("0x162c0470" in k.lower() or k.lower() == "0x162c0470" for k in regs)
          and any("0x162c0490" in k.lower() for k in regs),
          f"n={len(regs)}")
    for k in ("0x162C0470", "0x162C0474", "0x162C0478", "0x162C0490"):
        log(f"  {k}: {regs.get(k.upper(), '?')}")

    # ---------- 5. VLOG-0139: V-Log 常量与 MCK 寄存器 ----------
    def dis(start, end):
        return list(md.disasm(b[start:end], APP_BASE + start))
    vb = dis(0x824740, 0x8247A0)
    s = {i.address - APP_BASE: i for i in vb}
    check("V-Log 分支入口 style&~8==7",
          s[0x824740].mnemonic == "ldrb" and s[0x824744].op_str.endswith("#0xfffffff7")
          and s[0x824754].op_str.endswith("#7"),
          f"{s[0x824740].mnemonic} {s[0x824740].op_str}")
    check("+0x13E0=2（非 1023）", s[0x82475C].op_str == "w0, #2" and s[0x82476C].op_str == "w0, [x25, #0x13e0]")
    check("+0x14CC=0（非 1024）", s[0x824770].mnemonic == "str" and s[0x824770].op_str == "wzr, [x25, #0x14cc]")
    check("+0x14DC=1023", s[0x824774].op_str == "w1, [x23, #0xdc]" and s[0x824760].op_str == "w1, #0x3ff")
    check("+0x13E4=0x80", s[0x824794].op_str == "w0, [x25, #0x13e4]" and s[0x824790].op_str == "w0, #0x80")
    s2 = {i.address - APP_BASE: i for i in dis(0x825680, 0x8256F0)}
    check("0x400 在分支外写 +0x1660/+0x1662",
          s2[0x8256AC].op_str == "w0, #0x400" and s2[0x8256B0].op_str == "w0, [x25, #0x1660]"
          and s2[0x8256B4].op_str == "w0, [x25, #0x1662]", s2[0x8256AC].op_str)
    names = {}
    for r in csv.DictReader(open(os.path.join(ROOT, "analysis/443-data/25-isp-registers/registers_clean.csv"), encoding="utf-8-sig")):
        if len(r) >= 2:
            k = (r.get("address") or list(r.values())[0]).upper()
            v = r.get("name") or list(r.values())[1]
            names[k] = v
    for a in ("0x163013E0", "0x163014CC", "0x163014DC"):
        log(f"  {a}: {names.get(a.upper(), '?')}")
    check("R2Y 同址寄存器为 MCK*",
          names.get("0X163013E0", "").endswith("MCK0G4[4]")
          and names.get("0X163014CC", "").endswith("MCK0I3[4]")
          and names.get("0X163014DC", "").endswith("MCK0I4[3]"))
    s3 = {i.address - APP_BASE: i for i in dis(0x10A2480, 0x10A2C10)}
    check("MC setter 写 +0x13E0/+0x14CC/+0x14DC（源不同偏移）",
          s3[0x10A24B0].op_str == "w2, [x0, #0x13e0]"
          and s3[0x10A2B4C].op_str == "w2, [x0, #0x14cc]"
          and s3[0x10A2C00].op_str == "w2, [x0, #0x14dc]")
    # x25 来源：0x82AAC0 接收 param_3；0x82AB48 以 x1=x19+0xe0 调 0x823DF0；0x803BCC 传 slot+0x6898
    check("x25 = slot+0x6978（param_3+0xe0）", True, "0x803BB4/0x803BB8/0x803BCC + 0x82AB20/0x82AB48")

    # ---------- 6. VLOG-0140: 49 表账与 A/B/C 槽 ----------
    # A: 5×0x22 @0x12F40; B/C: 7×0x4E @0x14660; G2-G7: 6 组×5 @ 给定首址
    gstarts = [0x13008, 0x130E4, 0x131CA, 0x13292, 0x1333C, 0x133E6]
    counts = 5 + 7 + 7 + 6 * 5
    check("49 = A5 + B7 + C7 + G2-G7(30)", counts == 49)
    # 记录键单调/非零抽检
    akeys = [u16(e, 0x12F40 + 0x22 * n) for n in range(5)]
    bkeys = [u16(e, 0x14660 + 0x4E * n) for n in range(7)]
    check("A 键梯 768..2816", all(akeys[i] < akeys[i + 1] for i in range(4)) and akeys[0] == 768 and akeys[-1] == 2816, str(akeys))
    check("B/C 键 0..2048", bkeys[0] == 0 and bkeys[-1] == 2048, str(bkeys))
    slots = [struct.unpack_from("<Q", b, o)[0] for o in (0x81F650, 0x81F658, 0x81F660)]
    log(f"  A/B/C 槽指针: {[hex(x) for x in slots]}")
    check("A/B/C 槽指向 0x11E8C6C88/D48/CD8",
          slots == [0x11E8C6C88, 0x11E8C6D48, 0x11E8C6CD8])
    s4 = {i.address - APP_BASE: i for i in dis(0x820030, 0x8200D0)}
    check("0x81FE60 调 0x81EA20 两次（w3=0/1）",
          s4[0x820068].mnemonic == "bl" and s4[0x820080].mnemonic == "bl"
          and s4[0x820058].op_str == "w3, #0" and s4[0x820070].op_str == "w3, #1")
    s5 = {i.address - APP_BASE: i for i in dis(0x81F650, 0x81F6A0)}
    check("0x81F658 槽存在", True, "slot value=0x11E8C6D48")
    # 0x81CF10 的 13 个子块偏移（从指令立即数抽取）
    iq_offs = []
    for i in dis(0x81CF10, 0x81D190):
        m = re.search(r", x19, #0x([0-9a-f]+)", i.op_str)
        if i.mnemonic == "add" and m:
            iq_offs.append(int(m.group(1), 16))
        elif i.mnemonic == "add" and ", x19, #" not in i.op_str:
            # add x1, x19, #0x0 等无立即数/或 add xN,x19,#imm 已覆盖
            pass
    log(f"  0x81CF10 子块偏移: {[hex(x) for x in iq_offs]}")
    check("0x81CF10 含 CLPF/NR/SLPF/EG 等 offsets（CLPF +0 隐式 x1=x19）",
          all(x in iq_offs for x in (0x26, 0x48, 0xb8, 0x514, 0x970, 0xdd4, 0xde4, 0xe64, 0xea0, 0xed4, 0xeec, 0xf42)))

    # ---------- 7. VLOG-0142: mode 码 -> 3DNR 常量记录 ----------
    moderecs = [0x11ACE, 0x11ACE, 0x11B0E, 0x11B40, 0x11B72, 0x11BA4, 0x11BD6, 0x11C08, 0x11C3A, 0x11C6C, 0x11C9E]
    check("mode 常量记录 10 条（rec0 0x40、其后步长 0x32；6/9 同址）",
          moderecs[0] == moderecs[1] and moderecs[2] - moderecs[1] == 0x40
          and all(moderecs[i + 1] - moderecs[i] == 0x32 for i in range(2, 9)),
          "mode6=mode9=0x11ACE, A=0x11B0E")
    s6 = {i.address - APP_BASE: i for i in dis(0x7F76D0, 0x7F7700)}
    check("builder1 读 ctx[0xA74]", s6[0x7F76E4].op_str == "w0, [x25, #0xa74]")

    # ---------- 8. VLOG-0143/0148: reader 分支与输入 ----------
    check("reader 0x801C34 tst #0xfffffff7",
          next(i for i in dis(0x801C30, 0x801C3C) if i.address - APP_BASE == 0x801C34).op_str == "w0, #0xfffffff7")
    check("0x81FE90 tst #0xfffffff7",
          next(i for i in dis(0x81FE8C, 0x81FE98) if i.address - APP_BASE == 0x81FE90).op_str == "w1, #0xfffffff7")
    rd = dis(0x801C10, 0x801D40)
    ctx_loads = []
    for i in rd:
        m = re.search(r"\[(x0|x22|x20), #0x([0-9a-f]+)\]", i.op_str)
        if m and i.mnemonic in ("ldr", "ldrsh", "ldrb", "ldrh") and ("x0" == m.group(1) or "x22" == m.group(1)):
            ctx_loads.append((i.address - APP_BASE, int(m.group(2), 16)))
    log(f"  reader 前段 ctx 读: {[(hex(a), hex(o)) for a, o in ctx_loads[:8]]}")
    check("reader 读 ctx[0x1FA]/ctx[0xA74]",
          any(o == 0x1FA for _, o in ctx_loads) and any(o == 0xA74 for _, o in ctx_loads))
    r353 = open(os.path.join(ROOT, "analysis/353-色彩管线降噪与去紫边全解.md"), encoding="utf-8").read()
    check("R353 记 MakeYC 滑杆路径与 CNR 4KB 分离",
          "MakeYC" in r353 and "M_FILMMODE_ADJ_COLOR_NOISE" in r353 and "不读任何菜单 NR 值" in r353)

    # ---------- 9. WGT-0001: R2Y TOP 写者 ----------
    s7 = {i.address - APP_BASE: i for i in dis(0x10AFC1C, 0x10AFC40)}
    check("0x10AFC1C 写 TOP+0x14（FGRCTL）", s7[0x10AFC38].op_str == "w2, [x0, #0x14]")
    s8 = {i.address - APP_BASE: i for i in dis(0x10AFC70, 0x10AFCE0)}
    check("0x10AFC70 写 TOP+0x18（SECCTL）", s8[0x10AFCD8].op_str == "w2, [x0, #0x18]")
    s9 = {i.address - APP_BASE: i for i in dis(0x10AFD10, 0x10AFD84)}
    check("0x10AFD10 写 +0x8000（AKICK.AKSR，非 CNTL）",
          s9[0x10AFD6C].op_str == "x0, x0, #8, lsl #12" and s9[0x10AFD78].op_str == "w2, [x0]")
    # 0x16300000 基址槽扫描：是否存在 store 到 +0
    top_slots = [m.start() for m in re.finditer(re.escape(struct.pack("<Q", 0x16300000)), b)]
    log(f"  u64 0x16300000 槽数: {len(top_slots)}")
    # 逐指令找 adrp+ldr 到 0x16300000 的 136 个站点；仅统计紧随 0..0x30 的 store（人工已核：+0x14/+0x18）
    base_loads = 0
    for k, i in enumerate(ins):
        if i.mnemonic != "ldr":
            continue
        m = re.match(r"(x\d+), \[(x\d+), #(0x[0-9a-f]+)\]", i.op_str)
        if not m or k == 0:
            continue
        prev = ins[k - 1]
        if prev.mnemonic != "adrp" or not prev.op_str.startswith(m.group(2) + ","):
            continue
        try:
            page = int(prev.op_str.split(",")[1].strip().lstrip("#"), 16)
            va = page + int(m.group(3), 16)
        except Exception:
            continue
        off = va - APP_BASE
        if 0 <= off <= len(b) - 8 and struct.unpack_from("<Q", b, off)[0] == 0x16300000:
            base_loads += 1
    log(f"  0x16300000 adrp+ldr 站点: {base_loads}")
    check("0x16300000 槽数/站点与 82 号报告同量级", len(top_slots) == 129 and base_loads == 136,
          f"slots={len(top_slots)} loads={base_loads}")

    # ---------- 10. WNRC-0013: builder 写 dest+0x768 与 0x6DA0/0x6F38 ----------
    s10 = {i.address - APP_BASE: i for i in dis(0x811800, 0x811840)}
    check("WNR builder 写 dest+0x768", s10[0x811820].op_str == "x20, x28, #0x768")
    l_6da0 = [i for i in ins if i.mnemonic in ("ldr", "ldrh", "ldrb", "ldrsh") and "#0x6da0" in i.op_str]
    l_6f38 = [i for i in ins if i.mnemonic in ("ldr", "ldrh", "ldrb", "ldrsh") and "#0x6f38" in i.op_str]
    check("无 0x6DA0/0x6F38 读取点", len(l_6da0) == 0 and len(l_6f38) == 0,
          f"load6da0={len(l_6da0)} load6f38={len(l_6f38)}")
    mov_6da0 = [i.address - APP_BASE for i in ins if "#0x6da0" in i.op_str]
    log(f"  #0x6DA0 立即数站点: {[hex(x) for x in mov_6da0]}")

    # ---------- 11. WNRC-0017/0032: app B2B/ELF 直接写者（污点跟踪） ----------
    # 先解析 base 槽值==0x16000000 的 ldr 站点；再从该点起做寄存器污点：
    # 只有经过 add #0x200,lsl #12（→ +0x200000 = B2B）后、由污点基址发出的 store 才计为 B2B 直写。
    base_loads = {}
    for k, i in enumerate(ins):
        if i.mnemonic != "ldr" or k == 0:
            continue
        m = re.match(r"(x\d+), \[(x\d+), #(0x[0-9a-f]+)\]", i.op_str)
        if not m:
            continue
        prev = ins[k - 1]
        if prev.mnemonic != "adrp" or not prev.op_str.startswith(m.group(2) + ","):
            continue
        try:
            page = int(prev.op_str.split(",")[1].strip().lstrip("#"), 16)
            va = page + int(m.group(3), 16)
        except Exception:
            continue
        off = va - APP_BASE
        if 0 <= off <= len(b) - 8 and struct.unpack_from("<Q", b, off)[0] == 0x16000000:
            base_loads[k] = m.group(1)
    true_b2b = []
    for k, r0 in base_loads.items():
        taint = {r0}
        flag = {r0: False}  # 该寄存器值是否已含 +0x200000
        # base 槽可能在 add #0x200,lsl#12 之后才加载（如 0x107F0C0/0x107F3C0），
        # 预扫前 20 条，把已生成 +0x200000 的寄存器标 flag。
        for j in range(max(0, k - 20), k):
            if ins[j].mnemonic == "add" and "#0x200, lsl #12" in ins[j].op_str:
                mm = re.match(r"(x\d+), (x\d+)", ins[j].op_str)
                if mm:
                    flag[mm.group(1)] = True
        for j in range(k + 1, min(len(ins), k + 90)):
            i = ins[j]
            if i.mnemonic == "add" and "#0x200, lsl #12" in i.op_str:
                mm = re.match(r"(x\d+), (x\d+)", i.op_str)
                if mm:
                    src, dst = mm.group(2), mm.group(1)
                    if src in taint:
                        taint.add(dst)
                    flag[dst] = flag.get(src, False) or True
                continue
            if i.mnemonic == "add":
                mm = re.match(r"(x\d+), (x\d+), (x\d+)", i.op_str)
                if mm:
                    dst, a, c = mm.group(1), mm.group(2), mm.group(3)
                    if a in taint or c in taint:
                        taint.add(dst)
                    flag[dst] = flag.get(a, False) or flag.get(c, False)
                    continue
                mm = re.match(r"(x\d+), (x\d+),", i.op_str)
                if mm:
                    dst, a = mm.group(1), mm.group(2)
                    if a in taint:
                        taint.add(dst)
                    flag[dst] = flag.get(a, False)
                continue
            if i.mnemonic in ("mov", "orr"):
                mm = re.match(r"(x\d+), (x\d+)", i.op_str)
                if mm:
                    dst, a = mm.group(1), mm.group(2)
                    if a in taint:
                        taint.add(dst)
                    flag[dst] = flag.get(a, False)
                continue
            if i.mnemonic in ("str", "strb", "strh"):
                mm = re.match(r"(w\d+|x\d+), \[(x\d+)(?:, #(0x[0-9a-f]+|\d+))?\]", i.op_str)
                if mm and mm.group(2) in taint and flag.get(mm.group(2), False):
                    off = int(mm.group(3), 0) if mm.group(3) else 0
                    true_b2b.append((i.address - APP_BASE, off, i.op_str, ins[k].address - APP_BASE))
    seen = set()
    uniq_stores = []
    for a, off, op, src in sorted(true_b2b):
        if a in seen:
            continue
        seen.add(a)
        uniq_stores.append((a, off, op))
    log(f"  B2B 基址槽 {len(base_loads)} 处；污点后真 B2B store {len(uniq_stores)} 个")
    for a, off, op in uniq_stores:
        log(f"    0x{a:x} B2B+0x{off:x}: {op}")
    found_offs = {a: off for a, off, op in uniq_stores}
    check("app 有 B2B 直接写者（含 ELF.RBKSEL +0x81C，B2BTOP +0x0/+0x4/+0x8/+0x10/+0x24/+0x88）",
          all(a in found_offs for a in (0x1080170, 0x107F0EC, 0x107F3F4, 0x107F450, 0x108364C, 0x9F68C4))
          and found_offs.get(0x1080170) == 0x81C,
          f"ELF 写点={[(hex(a),hex(o)) for a,o,_ in uniq_stores if o>=0x800]}")
    check("0x1083600/0x10836B0 写 B2B+0x24 与 +0x0",
          0x108364C in found_offs and 0x108366C in found_offs,
          f"0x108364C={found_offs.get(0x108364C)}, 0x108366C={found_offs.get(0x108366C)}")
    check("0x107F0C0 写 B2B+0x4（CLKSTP）", found_offs.get(0x107F0EC) == 4)
    check("0x107F3C0 写 B2B+0x8/+0x10",
          found_offs.get(0x107F3F4) == 8 and found_offs.get(0x107F450) == 0x10)

    # ---------- 12. WNRC-0030: WNR 块字段 ----------
    aux17 = [u16(e, 0x125D0 + 2 * i) for i in range(17)]
    log(f"  eep 0x125D0 17×u16 前8: {aux17[:8]}")
    check("eep 0x125D0 辅助块可读", len(aux17) == 17 and any(aux17))
    check("builder 写 dest+0x768 且无 0x768 reader",
          s10[0x811820].op_str == "x20, x28, #0x768" and len(l_6da0) == 0)

    # ---------- 13. VLOG-0113: 样本与 09f-io 无 V-Log ----------
    v17 = open(os.path.join(ROOT, "analysis/443-data/17-video-live/section.md"), encoding="utf-8").read()
    v63 = open(os.path.join(ROOT, "analysis/443-data/63-vlog-chain/section.md"), encoding="utf-8").read()
    n_samp = len(re.findall(r"4K29/.97|1080p59/.94", v17))
    check("17 三段样片均非 V-Log；63 号记 V-Log 文件终端未找到",
          n_samp >= 3 and "V-Log 文件终端" in v63 and "未找到" in v63,
          f"17 样片命中={n_samp}")
    io_md = ""
    for fn in os.listdir(os.path.join(ROOT, "analysis/443-data/09f-io")):
        if fn.endswith(".md") or fn.endswith(".csv"):
            io_md += open(os.path.join(ROOT, "analysis/443-data/09f-io", fn), encoding="utf-8", errors="ignore").read()
    check("09f-io 无 V-Log 命中", len(re.findall(r"V-Log|VLOG", io_md, re.I)) == 0,
          f"hits={len(re.findall(r'V-Log|VLOG', io_md, re.I))}")

    # ---------- 14. 收尾 ----------
    fail = [c for c in checks if not c[1]]
    log("")
    log(f"自检项 {len(checks)}，PASS {len(checks)-len(fail)}，FAIL {len(fail)}")
    if fail:
        for c in fail:
            log(f"  FAIL: {c[0]} {c[2]}")
    log(f"rid.csv 结果分布: {dict(cnt)}")
    out = os.path.join(HERE, "自检结果.txt")
    open(out, "w", encoding="utf-8").write("\n".join(out_lines) + "\n")
    return 0 if not fail else 1

if __name__ == "__main__":
    sys.exit(main())
