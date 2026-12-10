#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""build_fixes.py — 生成 AUD-05/06 的修正建议 CSV（不改源文件）。

输出：fixes.csv（rid,field,old,new,action,reason,evidence,confidence）
old 一律从 00-base/master_rows.csv 现场取，避免手抄错。
action: fix / downgrade / move / delete / keep / annotate
confidence: 应用本修正后该行/该断言的证据等级（◆直证 / ◇强推断 / ○未验证）
"""
import csv
import sys

sys.stdout.reconfigure(encoding="utf-8")
ROOT = r"<workdir>"
MASTER = ROOT + r"\analysis\443-data\00-base\master_rows.csv"
OUT = ROOT + r"\analysis\443-data\90-audit\05-06\fixes.csv"

rows = list(csv.DictReader(open(MASTER, encoding="utf-8-sig")))
idxs = {}
for r in rows:
    idxs.setdefault(r["rid"], []).append(r)


def get(rid, field):
    rs = idxs.get(rid)
    if not rs:
        raise KeyError("rid not found: " + rid)
    return rs[0][field]


F = []  # (rid, field, old_override|None, new, action, reason, evidence, confidence)


def add(rid, field, new, action, reason, evidence, conf):
    F.append((rid, field, None, new, action, reason, evidence, conf))


def addold(rid, field, old, new, action, reason, evidence, conf):
    F.append((rid, field, old, new, action, reason, evidence, conf))


EV = "analysis/443-data/90-audit/05-06/evidence.txt"

# ---------- A. 12 条歧义逐条 ----------
for rid in ("HW-0281", "HW-0377", "HW-0473", "HW-0569"):
    add(rid, "confidence", "○", "annotate",
        "维持 ○：名表把 LHSIZE 列在 +0x60，但驱动 Set_Area 只写 +0x54/+0x58，本路不写 +0x60；名表↔驱动存在 4–8 B 偏移歧义，不能升级",
        "analysis/328-CE输入面积的定位.md §5.4/§4（Set_Area 写 +0x54/+0x58；LHSIZE 列 +0x60 为 dump 名表）；work/regtable/REGS.csv R0281/R0377/R0473/R0569 行",
        "○")
add("SEN4-0036", "confidence", "○", "downgrade",
    "表地址/16×u32 值直读（◆），但语义行内自述 ○，且无代码 xref（只有两个类块 +0x30 自指）；行级 confidence 不能给 ◆，按一row一事实应拆锚点◆/语义○",
    "直读 0x20C5D50；0x11EAFBD50 仅出现在类块 +0x30（file 0x20C5E00/0x20C5E38）；" + EV + " §8",
    "○")
add("SEN4-0043", "meaning",
    "SDM 尾部 28 B（14×u16）：SDM1/12/13/23 非 0（SDM1={81,4,12,0,6055,3997,13,81,4,12,0,6055,3997,0}；SDM12={83,4,12,0,0,0,13,…}；SDM13={85,4,12,0,0,0,13,…}；SDM23={37,4,4,0,6055,1333,13,37,4,4,0,6055,1333,1}），其余 20 项全 0；读者未定位（○），是“末像素/有效末坐标”候选",
    "fix",
    "更正“只有 SDM23 非 0”：24 项直读见 4 项非零；值本身◆，语义仍○",
    "24 项结构体 +0xA0..+0xBB 直读（id1/12/13/23 非零）；" + EV + " §1；09o-sensor section §2.1/§3.4 的“只有 SDM23”口径需同步更正",
    "○")
add("SEN4-0043", "confidence", "○", "downgrade",
    "值直读但读者未定位、语义行内自述 ○；行级不能给 ◆",
    "同上；09o §11 未决 #1",
    "○")
add("SEN4-0052", "confidence", "○", "downgrade",
    "值域直读（0/FFFC/FFFE），但读者未定位；TG 合成 0x9829A0 只读记录 +0x00/+0x08/+0x0A/+0x0C/+0x0E/+0x14，不读 +0x04，语义 ○",
    "反汇编 0x9829A0（" + EV + " §9）；09o §4.2/§11",
    "○")
add("SEN4-0057", "confidence", "◇", "downgrade",
    "ext_ptr 非 0 指向 0x1EAF3DE0+k×0x378（24 块共 0x5340 B，正好接 SDM 数组 0x20C3120）——结构◆；但扩展块字段语义 ○，整行降 ◇",
    "78 条记录 +0x18 直读；0x20BDDE0+24×0x378=0x20C3120；" + EV + " §8；09o §11 未决 #5",
    "◇")
add("SEN4-0058", "confidence", "○", "downgrade",
    "flag_b 值域直读，但读者未定位；0x9829A0 不读 +0x20；语义 ○",
    "反汇编 0x9829A0（" + EV + " §9）；09o §4.2/§11",
    "○")
add("SEN4-0059", "confidence", "◇", "downgrade",
    "24 块×0x378 B 锚点◆（0x20BDDE0..0x20C3120），但块内字段语义 ○；整行降 ◇",
    "直读 24 块边界；" + EV + " §8；09o §11 未决 #5",
    "◇")
add("SEN4-0241", "confidence", "◇", "annotate",
    "维持 ◇：CE LVDS init 0x10100E0 读取的 bigcfg 偏移清单可复核，但完整字段表仍 ○；行内已明确标 ○，不虚高",
    "反汇编 0x10100E0（+0x160 起）；09o §7.1；" + EV + " §9",
    "◇")
add("MISC-0114", "confidence", "○", "annotate",
    "维持 ○：lut_data/lut2_data → LUT 硬件的函数级 xref 未完成，是真实 gap 行",
    "09o §11；00-base/master_rows.csv MISC-0114",
    "○")

# ---------- B. 主题性修正 ----------
add("SEN-0008", "meaning",
    "78 条 TG 记录×40 B；+0x14 linebase；79 索引+103 VFR=182 行（idx78 为 mode=24 终止项，可用 181）；fps 复算 178/179 条<1%，mode10 3467 条 1.01% 越界",
    "fix",
    "更正“184 条全部自洽”：真实 79 索引+103 VFR=182 行，且 1 条 1.01% 越界",
    "app 0x20C4870(79×16)/0x20BD1B0(78×40)/0x20C4D60(103×24) 直读；" + EV + " §2；09o §4.1/§4.5",
    "◆")
add("SEN-0009", "meaning",
    "IMX410 ims：14 个 preset 实现（13×181+1×130=2483 条 {reg,val}）+ 12 个空桩；24 个 SDM 只用 14 个",
    "fix",
    "更正“24 个 preset 已实现，2 空槽”：实际 14 实现 + 12 空桩",
    "0x20BADC8 map（14 个不同 preset 值）、0x1DB9D40 22 项描述符（14 张≥100 条主表）；" + EV + " §3；09o §5.1",
    "◆")
add("SEN-0011", "value", "0x0B", "fix",
    "mode 号错：0x12=18 是 h2v2（SDM18），与 meaning 的 h=1 不符；h=1 全宽 60p 是 mode 11（0x0B，H_win 6084/V_win 2388）",
    "SDM[11] file 0x20C4020 直读 H_win=6084 V_win=2388 h=1；SDM[18] h=2；09o evidence_fix_03.csv SEN-0011 note",
    "◆")
add("SEN-0011", "meaning",
    "SDM11（0x0B）：全宽 6084×2388、h1v1 的 60p；PDAF 是否保留取决于 PD 行/间隔等 ISP 侧参数（○，不能仅凭 h=1 断言）；视频容器引用",
    "fix",
    "按 SDM11 直读值重写 value/meaning 对应关系；同时按 03 §10 #9 收窄“保留 PDAF”",
    "SDM[11] 直读；analysis/142 §5；01 §3.7；09o §10 #9",
    "◇")
add("SEN-0011", "confidence", "◇", "downgrade",
    "“保留 PDAF”未被 ISP 侧参数证实；h=1 只保证相位对未被片内相加",
    "01 §3.7；09o §10 #9",
    "◇")
add("SEN-0013", "meaning",
    "PDAF 为水平 L/R 半像素对；h-mix=1 时相位对未被片内相加（保留资格），h-mix=2/3 在片内相加后丢失；最终是否启用还需 PD 行/间隔等 ISP 侧参数（未定位，○）",
    "fix",
    "收窄“h-mix=1 保留”为“保留资格”；PDAF 启用条件未闭环",
    "R138/R142/R284；01 §3.7；09o §10 #9",
    "◇")
add("SEN-0013", "confidence", "◇", "downgrade",
    "h=1 只证明相位对未被片内相加，不能证明 PDAF 被启用",
    "01 §3.7；09o §10 #9",
    "◇")
add("SEN-0015", "meaning",
    "14-bit pos/size（pos≤0x3000、size≤0x3FFF，0..16383）；ch*0x200；worker 0x1087950 用 bfxil #0,#0xe 截 14 bit",
    "fix",
    "更正“24-bit”：bfxil 位宽 #0xe=14；area 模板 size[4]=16 也远小于 24-bit",
    "反汇编 0x1087950：bfxil w4,w1,#0,#0xe / str [x0,#0x54]；0x20BD120 模板；" + EV + " §4；09o §0 #7/§10 #5",
    "◆")
addold("SEN-0015", "file_offset→register",
    "file_offset=0x16000C54; register=''; va=''; pa=0x16000C54",
    "file_offset=''; register=0x16000C54; va=0x16000C54; pa=0x16000C54",
    "move",
    "file_offset 填的是 MMIO 地址，不是 component 内偏移；MMIO 行应 register+va=pa",
    "schema.md §2；09o evidence_fix_03.csv SEN-0015 note；" + EV + " §4",
    "◆")
addold("SEN-0016", "file_offset→register",
    "file_offset=0x1010FF0; register=''; va=''; pa=0x1010FF0",
    "file_offset=''; register=0x1010FF0; va=0x1010FF0; pa=0x1010FF0",
    "move",
    "同上：0x1010FF0 是 SLVS-EC 门 MMIO，不是 app 偏移",
    "schema.md §2；09o evidence_fix_03.csv SEN-0016 note",
    "◆")
addold("SEN-0017", "file_offset→register",
    "file_offset=0x16002C00; register=''; va=''; pa=0x16002C00",
    "file_offset=''; register=0x16002C00; va=0x16002C00; pa=0x16002C00",
    "move",
    "同上：0x16002C00 是 MONI MMIO，不是 app 偏移",
    "schema.md §2；09o evidence_fix_03.csv SEN-0017 note",
    "◆")
add("SEN-0028", "component", "program#0 rtos", "fix",
    "0x135860 是 program#0(rtos.bin) 偏移（>128 KiB），不是 eep_fix/app；component 应写 program#0 rtos",
    "program_images.csv 行0 load_pa=0x40F926000→VA 0x1_0F926000；0x1_0F926000+0x135860=0x1_0FA5B860；09o §10 注 3；90-qa/final",
    "◆")
add("SEN-0028", "meaning",
    "LTM 输出 knee 257×u16 @rtos+0x135860（VA 0x1_0FA5B860）；R2Y deknee @+0x135230（VA 0x1_0FA5B230）；LTM YLOG 512×u32 @+0x135A90（VA 0x1_0FA5BA90，副本 +0x1362A0/VA 0x1_0FA5C2A0）；MAP YLOG A/B @+0x136AB0/+0x136EC0（VA 0x1_0FA5CAB0/0x1_0FA5CEC0；不是 +0x135AB0/+0x135EC0）",
    "fix",
    "补齐三表偏移/VA，并纠正 236-g §4.2 的 YLOG 主 VA 与 MAP 偏移（+0x135AB0 落在 YLOG 表内）",
    "rtos.bin 0x135A90/0x1362A0 同内容；0x135AB0∈[0x135A90,0x136290)；MAP 直读 0x136AB0/0x136EC0；" + EV + " §5；09o §3.3/§10 #8",
    "◆")
add("SEN-0031", "file_offset", "0x827BD0", "fix",
    "3D LUT 指针表起点错 0x70：正确 0x827BD0（36×u64）；0x827C40 是表内第 14 个指针",
    "app 0x827BD0 36 项连续指针，第 37 项越界；0x827C40−0x827BD0=0x70；" + EV + " §6；09o §10 #7",
    "◆")
addold("SEN-0031", "va+pa", "va=0x1_1D25DC40; pa=0x4_1D25DC40",
        "va=0x1_1D25DBD0; pa=0x4_1D25DBD0", "fix",
        "随 file_offset 同步 −0x70（VA=file+0x1_1CA36000）",
        "0x827BD0+0x1_1CA36000=0x1_1D25DBD0；" + EV + " §6",
        "◆")
add("SEN-0031", "length", "36×u64（12 组×3 平面）", "fix",
        "更正 18×u64：实际 36 个 u64 = 12 组内置 LUT × 3 平面",
        "app 0x827BD0 直读 36 项；" + EV + " §6",
        "◆")
add("SEN-0031", "meaning",
    "内置 12 组（id0..11）×3 平面 = 36×u64；用户 RAM 槽不在静态表；V-Log id7 三平面 0x1_1E966520/0x1_1E96B1E4/0x1_1E96FEA8，每平面 0x4CC4 B",
    "fix",
    "更正“内置 12 组 + 用户槽”的歧义：静态表只有 12 组×3 平面；用户槽是运行时 RAM",
    "36 项指针直读；236-g 勘误头 L3-26；09o §10 #7",
    "◆")
add("SEN-0033", "meaning",
    "eep_fix 0xC200–0x13200 是 R155 口径的 ISP 降噪大块（CNR 色度/3DNR/WNR/CNR 亮度/R2Y Ynr）；其中 CNR 4 KB 窗口在 eep_fix 0xD800–0xE800（V2.1 为 0xDA00–0xEA00），勿把两者合并成一个地址",
    "fix",
    "分注两个口径：0xC200–0x13200 是大块总数；CNR 读者窗口是 0xD800–0xE800",
    "analysis/190 §CNR 分区；236-g §9.1；18_eep_fix.bin 0xD800 直读；09o §10 注 6",
    "◆")
addold("SEN2-0248", "row",
    "TG 记录 #79：mode=18 fps=3200 param_file=34330488（file_offset 0x20BD778）",
    "(删除；同一 VFR[0] 已由 SEN4-0074 承载，边界伪项说明见 SEN4-0073)",
    "delete",
    "idx79 不是索引：0x20C4870+79×16=0x20C4D60 正是 VFR 表首项；本行与 SEN4-0074 重复且标成“TG 记录 #79”",
    "app 0x20C4D60 直读 VFR[0] mode18/fps3200；" + EV + " §2；09o §10 注 1/evidence_fix_03 SEN2-0248",
    "◆")
add("SEN4-0182", "meaning",
    "14 张主表合计 2483 条 {reg,val}（13×181+1×130=9932 B）：val 最大 240（desc8/9 的 reg 0x72A），无一条 ≥256；ims25 单表最大 238、28 条为 0",
    "fix",
    "更正“val 最大 238”：全 14 表最大 240（desc8/9 reg 0x72A）；238 只是 ims25 单表值",
    "0x1DB9D40 描述符 + 14 表逐条统计；" + EV + " §3",
    "◆")
add("SEN4-0183", "confidence", "◆", "keep",
    "复核通过：ims25 181 条 val max=238、28 条为 0、无 ≥256",
    "0x1DB8060 直读；" + EV + " §3",
    "◆")
add("SEN4-0242", "confidence", "◆", "keep",
    "复核通过：pos 14-bit，写者 0x1087950 的 bfxil #0,#0xe + str [x0,#0x54]；ch1..3 +0x200",
    "反汇编 0x1087950；" + EV + " §4",
    "◆")
add("SEN4-0243", "confidence", "◆", "keep",
    "复核通过：size 14-bit，写者 0x1087950 的 bfxil #0,#0xe + str [x0,#0x58]",
    "反汇编 0x1087950；" + EV + " §4",
    "◆")
add("SEN-0001", "confidence", "◆", "keep",
    "复核通过：24 项结构体（24×0xC0）+指针表 24×16 全部直读一致；144/144 字段行、24/24 摘要行无差异",
    EV + " §1",
    "◆")
add("SEN-0004", "confidence", "◆", "keep",
    "复核通过：SDM10 = slot19（file 0x20C3F60），+0x68 回调与 0x70 钩子与行义一致",
    EV + " §1",
    "◆")
add("SEN4-0274", "confidence", "◆", "keep",
    "复核通过：ISP 分级顺序 B2B→B2R→R2Y→CNR→TDNR→IPU→LTM→JPEGC 与 236-g §13 一致",
    "analysis/236-g §13；09o §9",
    "◆")

# ---------- 写 CSV ----------
out = []
for rid, field, old, new, action, reason, ev, conf in F:
    if old is None:
        old = get(rid, field)
    out.append({"rid": rid, "field": field, "old": old, "new": new,
                "action": action, "reason": reason, "evidence": ev, "confidence": conf})

with open(OUT, "w", encoding="utf-8", newline="") as f:
    w = csv.DictWriter(f, fieldnames=["rid", "field", "old", "new", "action",
                                      "reason", "evidence", "confidence"])
    w.writeheader()
    w.writerows(out)
print("wrote", OUT, len(out), "rows")
import collections
print(collections.Counter(x["action"] for x in out))
print("rids", len(set(x["rid"] for x in out)))
