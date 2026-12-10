#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Build 10-disp/fixes.csv from the current source rows (old values read live)."""
import csv
import os

ROOT = r"<workdir>"
HW = os.path.join(ROOT, r"analysis\443-data\02-hw\rows.csv")
FMT = os.path.join(ROOT, r"analysis\443-data\12-format-disp\rows.csv")
OUT = os.path.join(ROOT, r"analysis\443-data\90-audit\10-disp\fixes.csv")
COLS = ["rid", "field", "old", "new", "action", "reason", "evidence", "confidence"]

def load(p):
    return {r["rid"]: r for r in csv.DictReader(open(p, encoding="utf-8-sig"))}

hw = load(HW)
fmt = load(FMT)
rows = []

def add(rid, field, new, action, reason, evidence, confidence, table=None, old=None):
    r = (table or {})[rid]
    if old is None:
        old = r[field]
    rows.append(dict(rid=rid, field=field, old=old, new=new, action=action,
                     reason=reason, evidence=evidence, confidence=confidence))

CLB_EV = ("work/dispfunc/DISP_FUNCS.md §2.3/§5；analysis/442-H1左半_app显示层与MONI面积排除.md:279-295；"
          "work/probe8_disp_ch1.txt:328-331（+0x1440=0x00808000 纯色值、+0x1470=0）；"
          "work/compress_pr_app.bin:0x22503D0（IM_DISP_Set_Color_Bar 错误串）")
OVS_EV = ("work/dispfunc/DISP_FUNCS.md §2.2/§4（0x1060BA0 str +0x1328、0x1060BA8 str +0x132C 来自 trg+0x30/+0x32）；"
          "work/probe8_disp_ch1.txt:310（0x16485328=0x280 640、0x1648532C=0x3C0 960）；"
          "analysis/442-H1左半_app显示层与MONI面积排除.md:280")
UNIT_EV = ("work/dispfunc/DISP_FUNCS.md §3.2（0x105D0E8/0x105D0F0/0x105D0C8 原样写 cfg+0xC/+0x10/+0x0）；"
           "analysis/442-H1左半_app显示层与MONI面积排除.md:274/293；analysis/445-格式与DISP深挖.md §3")
POS_EV = ("analysis/442-H1左半_app显示层与MONI面积排除.md:271/288；analysis/445-格式与DISP深挖.md §2.1；"
          "work/compress_pr_app.bin:0x2250728（IM_DISP_Set_Display_Position 错误串）；"
          "work/dispfunc/DISP_FUNCS.md §6 #16（0x105E0B0 写 +0x800）")

# ---------- A. +0x1440..+0x147C = CLBDT data（含 +0x146C/1470/1474） ----------
add("HW-0002", "meaning",
    "DISP0-DCORE1：DISP0 DCORE1 窗口 0x16481100..0x164815DC（vout 表 A #1）；+0x1440..+0x147C（16×u32 CLBDT=Color Bar 数据）落在此窗口",
    "fix", "窗口描述把 CLB 块写成 +0x147F；实际为 16×u32 = +0x1440..+0x147C", CLB_EV, "◆", hw)

for rid in ("HW-0070", "HW-0081", "HW-0082", "HW-0161", "HW-0162"):
    r = hw[rid]
    add(rid, "meaning", r["meaning"], "keep",
        "已按基线改为 CLBDT[n]；复核 writer(0x105ECDC)+string(IM_DISP_Set_Color_Bar)+live(probe8 +0x1440=色值/+0x1470=0) 自洽，不再是 timing/OVSIZE",
        CLB_EV, "◆", hw)

add("HW-0741", "meaning",
    "IM_DISP_Set_Color_Bar（0x105ECA0）：校验 count≤0x10（w2==0 直接成功），把 w2 个 u32 从 x1 写到 DISP +0x1440+4i（i<count，ch*0x4000）；由 IM_DISP_Ctrl_Output 0x1060C78 以 16 字（trg+0x20..0x5F）调用；不是通用 copy helper",
    "fix", "旧行只写“16-word copy helper”，未给出函数身份；错误串与调用者证明它就是 IM_DISP_Set_Color_Bar，块=CLB 数据", CLB_EV, "◆", hw)
add("HW-0740", "meaning",
    "DISP IM_DISP_Ctrl_Output（0x1060970）：43 条输出寄存器写；+0x1328/+0x132C=OVSIZE/OHSIZE（源 trg+0x30/+0x32）、+0x131C/+0x1320/+0x1324=HBLK/VDLY/HDLY；并调 Set_Color_Bar_Size(+0x1430)/Set_Color_Bar(+0x1440..+0x147C) 等；入口 file 0x1060970",
    "fix", "旧行把 Ctrl_Output 简化为“16 字拷到 CLB 块”；实际 43 条写中 CLB 只是其中一步，OVSIZE/OHSIZE 也在此函数", OVS_EV + "；" + CLB_EV, "◆", hw)

# ---------- B. +0x1470 / +0x1474 ----------
for rid in ("FMT-0010", "FMT-0011", "FMT-0012"):
    r = fmt[rid]
    add(rid, "meaning", r["meaning"], "keep",
        "已正确：+0x1440..+0x147C=CLBDT 16 字，+0x1470/1474=CLBDT[12]/[13]；stale.csv 的命中来自句中“不是 OVSIZE/OHSIZE”否定句，非错误",
        CLB_EV, "◆", fmt)

# ---------- C. +0x1328 / +0x132C ----------
for rid in ("FMT-0013", "FMT-0014"):
    r = fmt[rid]
    add(rid, "meaning", r["meaning"], "keep",
        "已正确：+0x1328=OVSIZE、+0x132C=OHSIZE，两个独立 u16；writer 0x1060BA0/BA8，live ch1 640/960 复核一致",
        OVS_EV, "◆", fmt)
add("FMT-0019", "value", "0x3C0=960（live 已读）", "fix",
    "判据行仍写“960 or 480”；probe8 已读 live ch1 0x1648532C=0x3C0=960", OVS_EV, "◆", fmt)
add("FMT-0021", "meaning",
    fmt["FMT-0021"]["meaning"] +
    "；注：同一模拟器后续 live 读到 +0x1328=0x280(640)、+0x132C=0x3C0(960)（probe8/FMT-0026）；首屏全 0 只是配置前快照，不能推出“完整 DISP 不可配置”",
    "annotate", "首屏 0 与后续 live 640/960 是两个时点；补注避免把“首屏未配置”误读为“DISP 不可配置”", OVS_EV, "◆", fmt)
add("FMT-0026", "meaning",
    fmt["FMT-0026"]["meaning"] +
    "；注：960 宽只排除“输出窗口半幅”；若 H3′ 指 VIF 描述符裁剪 w=480，仍需 live 采 D+0x58..+0x67（442 §10/§11；446 §5）",
    "annotate", "live 值正确；但“H3′ 排除”只对输出窗口成立，VIF 裁剪 w 仍未采，避免过度外推", OVS_EV, "◆", fmt)
add("FMT-0025", "meaning", fmt["FMT-0025"]["meaning"], "keep",
    "模式表 +0x3C/+0x40=640/960 与 live OVSIZE/OHSIZE 口径一致；仍只是模拟器表，真机复核待做（保留◇）",
    "work/probe9_tables.txt:4；analysis/445-格式与DISP深挖.md §5.1", "◇", fmt)

# ---------- D. 0x600 = 1024×12-bit packed / L0YHGA 单位 ----------
add("HW-0026", "meaning",
    "L0YHGA（驱动字段 input_size->y_global_size）：Y 平面行字节 pitch，不是像素宽度；0x105D0E8 把 cfg+0xC 原样写入 +0x250；ch1=0x600=1536 B/行，与 FHSIZE0=1024 × 12 bit/px 自洽（960 有效+64 pad）；ch0 绝对地址 0x16480250",
    "fix", "旧行“全局/行尺寸、单位未钉死”；442/445 已把单位钉为字节行 pitch：1536 B = 1024 px × 12 bit", UNIT_EV, "◆", hw)
add("HW-0106", "meaning",
    "L0YHGA（驱动字段 input_size->y_global_size）：Y 平面行字节 pitch，不是像素宽度；0x105D0E8 把 cfg+0xC 原样写入 +0x250；ch1=0x600=1536 B/行，与 FHSIZE0=1024 × 12 bit/px 自洽（960 有效+64 pad）；ch1 绝对地址 0x16484250",
    "fix", "同上（ch1）", UNIT_EV, "◆", hw)
add("HW-0027", "meaning",
    "L0CHGA（input_size->c_global_size）：C 平面行字节 pitch；0x105D0F0 把 cfg+0x10 原样写入 +0x254；与 L0YHGA 同源（同值候选，ch1 未单独 live 读）；ch0 绝对地址 0x16480254",
    "fix", "旧行只写“C 全局/行尺寸”；补“字节行 pitch”，并注明 ch1 同值未单独实测", UNIT_EV, "◆", hw)
add("HW-0107", "meaning",
    "L0CHGA（input_size->c_global_size）：C 平面行字节 pitch；0x105D0F0 把 cfg+0x10 原样写入 +0x254；与 L0YHGA 同源（同值候选，ch1 未单独 live 读）；ch1 绝对地址 0x16484254",
    "fix", "同上（ch1）", UNIT_EV, "◆", hw)
add("HW-0034", "meaning",
    "FHSIZE0：full_h_size，输入层整行像素宽（32 像素对齐）；0x105D0C8 把 cfg+0x000&0xFFFF 写入 +0x270；live 0x400=1024 px（960 有效+64 pad），与 L0YHGA=0x600=1024×12/8 自洽",
    "fix", "旧行只写“32 对齐”未给单位/活值；补 1024 px 与 1536 B/行 的换算关系", UNIT_EV, "◆", hw)
add("HW-0114", "meaning",
    "FHSIZE0：full_h_size，输入层整行像素宽（32 像素对齐）；0x105D0C8 把 cfg+0x000&0xFFFF 写入 +0x270；live 0x400=1024 px（960 有效+64 pad），与 L0YHGA=0x600=1024×12/8 自洽",
    "fix", "同上（ch1）", UNIT_EV, "◆", hw)
add("FMT-0017", "meaning", fmt["FMT-0017"]["meaning"], "keep",
    "0x600=1536 B/行 = 1024×12-bit packed（960+64 pad）；10-bit/P010 已排除，保留◇强（缺一次 live 格式码交叉）",
    "analysis/445-格式与DISP深挖.md §3；analysis/442-H1左半_app显示层与MONI面积排除.md:274", "◇", fmt)
add("FMT-0018", "confidence", "○", "downgrade",
    "3042/2 向上 32 对齐=1536 仅为数值巧合；442 §10 已把 3042×2024 归到 VIF 填充描述符、0x600 两态相同，不能解释 DISP stride；无独立证据",
    "analysis/442-H1左半_app显示层与MONI面积排除.md:217/274；analysis/445-格式与DISP深挖.md §3", "◆", fmt)
add("FMT-0004", "meaning", fmt["FMT-0004"]["meaning"], "keep",
    "FHSIZE0 live 1024（32 像素对齐）与 L0YHGA 0x600=1024×12/8 互证，无需改",
    UNIT_EV, "◆", fmt)

# ---------- E. 0x105E0B0 = IM_DISP_Set_Display_Position ----------
for rid in ("FMT-0008", "FMT-0009"):
    r = fmt[rid]
    add(rid, "meaning", r["meaning"], "keep",
        "已正确：0x105E0B0=IM_DISP_Set_Display_Position（字符串 0x2250728），只写 +0x800 的 X/Y（D[0]=X|Y<<16），不是格式 setter",
        POS_EV, "◆", fmt)

# ---------- F. 附带：FMT-0016 列错位（CSV 未转义逗号把 5 列挤乱） ----------
add("FMT-0016", "value", "crop(x,y,w,h)", "fix",
    "列错位：旧 value='crop(x' 是未转义逗号截断；恢复原文并补全字段", "schema §2（CSV 转义）；analysis/442 §11", "◆", fmt)
add("FMT-0016", "meaning", "D+0x58..+0x67 是裁剪矩形 (x,y,w,h)，与限幅矩形求交；不是格式字；+0x68=resize 使能，值送 0x105D2F0 写 +0x400..+0x40C", "fix",
    "列错位；按 442 §11 恢复裁剪矩形语义", "analysis/442-H1左半_app显示层与MONI面积排除.md:272；work/dispfunc/DISP_FUNCS.md §1", "◆", fmt)
add("FMT-0016", "evidence", "analysis/442-H1左半_app显示层与MONI面积排除.md:272；work/dispfunc/DISP_FUNCS.md §1/§6", "fix",
    "列错位；补正确证据路径", "同上", "◆", fmt)
add("FMT-0016", "confidence", "◇", "fix",
    "列错位；crop 矩形身份=◆（代码/442），但 w=480/960 未 live 采 → 整行取◇", "analysis/442 §10/§11；446 §5", "◆", fmt)
add("FMT-0016", "tags", "DISP;crop;resize", "fix",
    "列错位；恢复 tags", "schema §2", "◆", fmt)

# ---------- G. 附带：12-format-disp 源 rows 的 va/pa 基础地址漂移（master 已正确） ----------
for rid in list(fmt):
    r = fmt[rid]
    fo = r["file_offset"].strip()
    va = r["va"].strip()
    if not fo or not va:
        continue
    f = int(fo, 16)
    e8 = 0x1CA36000 + f
    new = "0x1_%08X / 0x4_%08X" % (e8, e8)
    old = "%s / %s" % (va, r["pa"].strip())
    add(rid, "va,pa", new, "fix",
        "源 rows 用 base 0x1_1C000000（少加 0xA36000）；按 schema §5 规则1 VA=file+0x1_1CA36000、PA=VA+0x3_00000000；master_rows 同 rid 已是新值（normalize_sources.py 可批量修）",
        "schema §5 规则1；00-base/master_rows.csv 同 rid；00-base/normalize_sources.py", "◆", fmt, old=old)

os.makedirs(os.path.dirname(OUT), exist_ok=True)
with open(OUT, "w", encoding="utf-8", newline="") as fh:
    w = csv.DictWriter(fh, fieldnames=COLS)
    w.writeheader()
    w.writerows(rows)
print("wrote", OUT, "rows", len(rows))
from collections import Counter
print("action", dict(Counter(r["action"] for r in rows)))
print("rids", dict(Counter(r["rid"] for r in rows)))
