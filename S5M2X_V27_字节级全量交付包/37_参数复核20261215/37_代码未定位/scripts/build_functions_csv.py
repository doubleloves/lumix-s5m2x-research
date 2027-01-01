#!/usr/bin/env python3
"""37_代码未定位：生成 新增或复核函数.csv 与 待复核函数相关性排序.csv。

只读：10_反编译/函数清单.csv、10_反编译/代码定位.csv、10_反编译/伪代码/**、全量逐项复核.csv。
只写：本目录下两个 CSV。
"""
from __future__ import annotations

import csv
import re
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[5]
O = ROOT / "analysis/443-S5M2X_V27_交付包/37_参数复核20261215"
HERE = O / "37_代码未定位"
PSEUDO = O / "10_反编译/伪代码"
SUP = HERE / "反编译补充"


def entry_norm(s: str) -> str:
    return "0x" + format(int(s, 16), "X")


def load_csv(p):
    with Path(p).open(encoding="utf-8-sig", newline="") as f:
        return list(csv.DictReader(f))


MASTER = {r["RID"]: r for r in load_csv(O / "全量逐项复核.csv")}
LOC = load_csv(O / "10_反编译/代码定位.csv")
FUNCS = load_csv(O / "10_反编译/函数清单.csv")
FLAGGED = [r for r in FUNCS if r["需复核标记"] != "无"]

# 代码定位中“已覆盖”行 → 函数关联 RID
byfunc = defaultdict(set)
for r in LOC:
    if r["目标偏移是否落在还原指令内"] == "是":
        for f in r["函数伪代码文件"].split(","):
            if f.endswith(".c"):
                byfunc[(r["module"], f)].add(r["rid"])

# 未定位目标关联（用于标注与 37_代码未定位 的直接关系）
byfunc_unres = defaultdict(set)
for r in LOC:
    if r["覆盖状态"] != "已覆盖":
        # 未定位行通常没有函数伪代码；仅用于按模块+offset 标注
        pass


BASES = {"app": 0x11CA36000, "rtos": 0x10F926000, "pb1": 0x11EDB6000, "pb3": 0x11F416000}


def warn_profile(r):
    p = PSEUDO / r["module"] / r["伪代码文件"]
    txt = p.read_text(errors="replace")
    fams = Counter()
    addr_warns = defaultdict(list)
    base = BASES.get(r["module"], 0)
    for line in txt.splitlines():
        if "WARNING" not in line:
            continue
        if "Removing unreachable block" in line:
            fams["删不可达块"] += 1
            m = re.search(r"0x([0-9a-fA-F]{8,})", line)
            if m:
                addr_warns["删不可达块"].append(f"{int(m.group(1), 16) - base:X}")
        elif "Possible PIC construction" in line:
            fams["PIC改调用为分支"] += 1
            m = re.search(r"0x([0-9a-fA-F]{8,})", line)
            if m:
                addr_warns["PIC改调用为分支"].append(f"{int(m.group(1), 16) - base:X}")
        elif "Could not recover jumptable" in line:
            fams["跳表未恢复"] += 1
            m = re.search(r"0x([0-9a-fA-F]{8,})", line)
            if m:
                addr_warns["跳表未恢复"].append(f"{int(m.group(1), 16) - base:X}")
        elif "Treating indirect jump as call" in line:
            fams["间接跳转当调用"] += 1
        elif "Type propagation" in line:
            fams["类型传播未收敛"] += 1
        elif "Do nothing block with infinite loop" in line:
            fams["死循环空块"] += 1
        elif "Control flow encountered bad instruction" in line or "Bad instruction" in line:
            fams["坏指令数据"] += 1
        elif "Does not return" in line:
            fams["不返回"] += 1
        elif "Globals starting" in line:
            fams["全局符号重叠"] += 1
        elif "Restarted to delay" in line:
            fams["重启动延迟死码消除"] += 1
        else:
            fams["其它警告"] += 1
    unaff = len(re.findall(r"unaff_", txt))
    return fams, addr_warns, unaff


def fmt_warn(fams, addr_warns):
    if not fams:
        return "无"
    parts = []
    for k, v in fams.most_common():
        addrs = addr_warns.get(k, [])
        tail = ""
        if addrs:
            tail = "@" + ",".join(addrs[:4]) + ("…" if len(addrs) > 4 else "")
        parts.append(f"{k}×{v}{tail}")
    return "；".join(parts)


# 全量 250 个待复核函数的相关性排序与抽样结论
# 抽样原则：全部高相关（链到未决 RID）30 个；中相关按告警族/主题分层抽 27 个；
# 低相关/特殊告警族（坏指令、死循环、误入口等）抽 12 个。共 69 个。
REVIEW = {}

def rev(mod, entry, level, concl, evidence, impact):
    REVIEW[(mod, entry_norm(entry))] = dict(level=level, concl=concl, evidence=evidence, impact=impact)

# ---- 高相关（链到未决 RID）：全部 30 个 ----
rev("app", "0x823DF0", "高", "真实警告",
    "入口 prologue 合法（stp x19..），unaff=0；3 处跳表警告 0x825EE4/0x825E0C/0x826530 均为 adrp/ldrh 表索引 + br xN 的真实 switch 跳表；伪代码只保留分派器，case 目标缺失。",
    "MCK/R2Y 分发 case 证据未完全还原；MCS-0027/28、R2YTAB-0067、MCB-0020/22 中依赖 case 的未决项应以跳表逐项指令复核；已还原常量/字段不受影响。")
rev("app", "0x808C80", "高", "混合（真实跳表警告 + 尾调/合并区 unaff）",
    "真实跳表 2 处 @0x813954/0x813AA4（ldrh+br）；unaff_ 42（x30×24、x19 等）集中在错误/日志路径（如第1486行调用 0x11d3c1460），非参数主路径。",
    "WNRC-0002、ELFB-0021 的跳表 case 需按指令补读；unaff_ 日志路径不影响已还原的 WNR/ELF 参数布局，但伪代码不能整体当 C 语义。")
rev("app", "0x8114F0", "高", "混合（真实跳表警告 + 尾调/合并区 unaff）",
    "与 0x808C80 同一组跳表 @0x813954/0x813AA4；unaff_x30 22 处全部出现在错误日志路径；入口 prologue 合法。",
    "同 0x808C80；WNR builder 本体参数写入仍可按指令与伪代码主页核对；跳表 case 需补。")
rev("app", "0x8037B0", "高", "假阳性（相对入口本体；告警来自被拖入的 callee 区）",
    "12×PIC +36×删块 的地址全在 0x827FD0–0x828660，距入口 0x8037B0 很远；被拖入区与 0x98B440 公共调用区对应。入口本体 0x8037B0– 的槽分发（param_1>0x108、0x9a00 步长、[+0x6898] 非零）可读，无 unaff_。",
    "WGT-0001、MCD-0026 的槽/打印逻辑可用本体伪代码+指令；0x827xxx 区的 PIC/删块告警不要归到本入口。")
rev("app", "0xE14A90", "高", "假阳性（间接日志尾调用被误标为跳表）",
    "唯一跳表警告 @0xE1517C 实为 `br x7`，x7 来自前文 `bl 0x8dc`（运行期日志/回调函数指针）；栈恢复后尾跳，并非 switch 跳表；入口 prologue 合法。",
    "B2BIT-1091、B2-0081 的条件/字段读取未受该告警破坏；仅日志回调目标运行期未知。")
rev("app", "0x1083600", "高", "真实警告（间接回调表，非 switch）",
    "警告 @0x1083690 实为 `br x1`；x1 来自 `[x1+x0]` 回调表，x0=[+8] 为参数。位域更新（+0x200024 & 0x11 与 +0x200020）在伪代码中清晰可见，最终回调目标运行期解析。",
    "BM2-0073/74 的位域写/掩码逻辑可用；若未决点依赖最终回调目标，则静态不可闭，需按表/运行期证据另立边界。")
rev("app", "0xA6EBA0", "高", "真实警告",
    "警告 @0xA6ECB8 为真实跳表（adrp/ldrh 表 + adr/add + br x0）；case 块未恢复，其中之一即本次补片段 0xA6F2DC。",
    "CEC-0040 与 0xA6F2DC 相关未决需按跳表/case 指令逐项核；本次已补 0xA6F2DC 片段，其余 case 未穷尽。")
rev("app", "0x803A20", "高", "假阳性（相对入口本体；unaff/删块来自尾调 callee 0x801C10）",
    "4×删块地址 0x801F70–0x802594 与 unaff_x25/x26/x27 均位于尾调 callee 0x801C10（0x803C24 `b 0x801C10`）之内；入口本体已在 0x803A60–0x803A94 给 x25/x26/x27 赋值。",
    "WNRC-0013 应使用入口本体（0x803A20 起）伪代码+指令；不要把 0x801C10 区的 unaff 当成入口缺口。")
rev("app", "0x827D60", "高", "假阳性（相对入口本体；告警来自被拖入的 callee 区）",
    "12×PIC+36×删块地址与 0x8037B0 完全相同（0x827FD0–0x828660），均在入口本体之后被拖入的公共区；本体 param_1+8/+0x14/+0x18 逻辑可读，无 unaff_。",
    "WGT-0001 的本体槽/调度逻辑可用；告警区不应计入本入口缺陷。")
rev("app", "0x1083350", "高", "真实警告（间接回调表，非 switch）",
    "警告 @0x10835D0 为 `br x1`，x1 来自 `[x0+x19]` 回调表；回调前位域处理可见，目标运行期解析。",
    "B2BIT-1091 若依赖回调目标则静态不可闭；位域处理本身可用。")
rev("app", "0x54F950", "高", "真实警告",
    "警告 @0x54F994 为真实 switch 跳表：w0&0x7fff<0x1fa，经 0x11CF868B8 表取 s16 偏移 + br x5；伪代码仅保留分派器。",
    "MF4-0043 若落在带内 case，其逻辑不在伪代码中；需按跳表/case 指令补读。")
rev("app", "0xE16580", "高", "假阳性（间接日志尾调用被误标为跳表）",
    "警告 @0xE16BB8 为 `br x7`，x7 来自 `bl 0x8dc`；非 switch。",
    "B2BIT-1090 的字段/条件读取仍可用。")
rev("app", "0xE182C0", "高", "假阳性（间接日志尾调用被误标为跳表）",
    "警告 @0xE18AC4 为 `br x7`，x7 来自 `bl 0x8dc`；非 switch。",
    "B2BIT-1091 的字段/条件读取仍可用。")
rev("app", "0xE2EAB0", "高", "假阳性（间接日志尾调用被误标为跳表）",
    "警告 @0xE310E0 为 `br x7`，x7 来自 `bl 0x8dc`；非 switch。",
    "B2BIT-1087 的字段/条件读取仍可用。")
rev("app", "0xE31480", "高", "假阳性（间接日志尾调用被误标为跳表）",
    "警告 @0xE31B70 为 `br x7`，x7 来自 `bl 0x8dc`；非 switch。",
    "B2BIT-1088 的字段/条件读取仍可用。")
rev("pb3", "0x4C3B30", "高", "真实警告（伪代码丢失成功路径，严重）",
    "WARNING 删不可达块 0x4C3B60；raw 0x4C3B30–0x4C3B90：调 0x4B9BE0，返回 0→0xb；否则 w2=[sp+0x2c]，w2=0→0xb，否则 bl 0x15C、*x19=w2、return 0。伪代码把两路都写成 return 0xb。",
    "MED-0894 五个装配入口不能以伪代码为准；按 raw 指令还原成功路径与返回码。")
rev("pb3", "0x4C3BA0", "高", "真实警告（伪代码丢失成功路径，严重）",
    "WARNING 删不可达块 0x4C3BD0；raw 与 0x4C3B30 同模板，callee 0x4B9C00；伪代码两路均 return 0xb。",
    "MED-0894；同 0x4C3B30，须按 raw 0x4C3BA0–0x4C3C00 还原。")
rev("pb3", "0x4C3C10", "高", "真实警告（伪代码丢失成功路径，严重）",
    "WARNING 删不可达块 0x4C3C40；同模板 callee 0x4B9C20；伪代码两路均 return 0xb。",
    "MED-0894；同 0x4C3B30，须按 raw 还原。")
rev("pb3", "0x4C3C80", "高", "真实警告（伪代码丢失成功路径，严重）",
    "WARNING 删不可达块 0x4C3CB0；同模板 callee 0x4B9C40；伪代码两路均 return 0xb。",
    "MED-0894；同 0x4C3B30，须按 raw 还原。")
rev("pb3", "0x4C3CF0", "高", "真实警告（伪代码丢失成功路径，严重）",
    "WARNING 删不可达块 0x4C3D20；同模板 callee 0x4B9C60；伪代码两路均 return 0xb。",
    "MED-0894；同 0x4C3B30，须按 raw 还原。")
rev("app", "0xE155E0", "高", "假阳性（间接日志尾调用被误标为跳表）",
    "警告 @0xE15C74 为 `br x7`，x7 来自 `bl 0x8dc`；非 switch。",
    "B2BIT-1086 的字段/条件读取仍可用。")
rev("app", "0xE2CAF0", "高", "假阳性（间接日志尾调用被误标为跳表）",
    "警告 @0xE2DADC 为 `br x7`，x7 来自 `bl 0x8dc`；非 switch。",
    "B2BIT-1089 的字段/条件读取仍可用。")
rev("app", "0x823EB0", "高", "真实警告（中途入口 + 真实跳表）",
    "入口无 prologue（mov w0,#0x100; strh [x25,#6]…），x25/x19 未定义 → unaff_ 715；与 0x823DF0 相同 3 处真实跳表 0x825EE4/0x825E0C/0x826530；应视为 0x823DF0 内部块/后续块。",
    "MCB-0022 应以 0x823DF0 父函数 + 指令为准；本行 unaff 是入口切分问题，不是参数缺失。")
rev("app", "0x3D7E20", "高", "真实警告（伪代码漏/错置 AVIO 位字段调用）",
    "3×PIC @0x3D7E54/0x3D7E8C/0x3D7EC4 均为 `bl 0x6F9490` 被改 branch；raw 0x3D7E34–0x3D7EDC 顺序对 param_1 位 6/5/4/3/2/1 做 ubfx 后 bl 0x6F9490；伪代码未保留这些调用。",
    "AUDMAP-0070 的 AVIO 位→偏移需按 raw 指令逐位读取；伪代码不足以证明各 bit 调用目标。")
rev("app", "0x8013A0", "高", "真实警告（PIC 改 call→branch，伪代码删块）",
    "13×PIC（0x80158C–0x80177A）把 bl 改为 branch，并删 15 个不可达块；伪代码仅保留部分校验链，raw 中多处 bl 校验调用不完整。",
    "CNRI-0064 的 reader/OTF 校验链需以 raw 指令为准；勿将伪代码当完整校验路径。")
rev("app", "0x803850", "高", "假阳性（相对入口本体；告警来自尾调 callee 0x8013A0）",
    "告警地址 0x80158C–0x80177A 全部位于尾调 callee 0x8013A0（0x8038B0 `b 0x8013A0`）内；入口本体 0x803850–0x8038B0 干净，匹配 CMAP-0009 的 P=[0x8038B8]+idx*0x9A00+0x8FF8。",
    "CNRI-0064 中与 OTF wrapper 相关的入口本体可按伪代码/指令核对；告警区按 0x8013A0 处理。")
rev("app", "0x827910", "高", "真实警告（中途入口 + 真实跳表）",
    "入口无 prologue（adrp x1,#0x827000; ldr x1,[x1,#0xc60]; mov w0,#6…），unaff_ 538；与 0x823DF0 相同 3 处真实跳表 0x825EE4/0x825E0C/0x826530。",
    "MCB-0022 应以 0x823DF0 父函数+跳表 case 为准。")
rev("app", "0xE2E340", "高", "假阳性（间接日志尾调用被误标为跳表）",
    "警告 @0xE2E91C 为 `br x7`，x7 来自 `bl 0x8dc`；非 switch。",
    "B2BIT-1092 的字段/条件读取仍可用。")
rev("app", "0xE39270", "高", "假阳性（间接日志尾调用被误标为跳表）",
    "警告 @0xE39334 为 `br x7`（x7 来自 `bl 0x8dc`），x7 为日志回调；非 switch。入口/字段判定清晰。",
    "B2-0085 的实例地址/数量读取不受影响。")
rev("app", "0xE3BE00", "高", "假阳性（间接日志尾调用被误标为跳表）",
    "警告 @0xE3BEC4 为 `br x7`（x7 来自 `bl 0x8dc`）；非 switch。",
    "B2-0094 的实例地址/数量读取不受影响。")

# ---- 中相关 / 分层抽样 ----
rev("app", "0xEA5150", "中", "假阳性（间接日志尾调用被误标为跳表）",
    "唯一跳表警告 @0xEA6770 为 `br x5`，x5 来自 `bl 0x8dc`；入口 prologue 合法、unaff=0；81 条关联 RID 的 41 差异来自原表/语义比对，不是该告警。",
    "41 差异 RID 应以原表/指令逐项裁决；本函数伪代码本体可用，告警不影响字段读取。")
rev("app", "0xEA5190", "中", "真实警告（非独立入口；伪代码缺 x19/x20）",
    "0xEA5190 是 0xEA5150 内 `tbnz w0,#1,#0xEA5190` 的目标（raw 0xEA516C），无 prologue，pc min 0xEA5170；unaff_x19/x20=209。伪代码把 0xEA5190 当入口导致未定义寄存器。",
    "81 条关联 RID 应统一使用 0xEA5150；0xEA5190 行不应作为独立函数证据。")
rev("app", "0xE31D50", "中", "假阳性（间接日志尾调用被误标为跳表）",
    "警告 @0xE31E64 为 `br x2`，x2 来自 `bl 0x8dc`；非 switch；unaff=0。",
    "57 条限定/吻合 RID 的条件字段可用；告警不影响。")
rev("app", "0x803C70", "中", "真实警告（中途入口；unaff 真实）",
    "入口即 `mov x0,#0x9a00; madd x0,x25,x0,x20`（0x803C70），x25/x20 未定义；raw 0x803AF8 `tbnz w0,#0x14,#0x803c70` 表明它是 0x803A20 内部分支目标；unaff_ 66。",
    "45 条关联限定 RID 应以 0x803A20 父函数+指令为准；本入口不可独立当函数。")
rev("rtos", "0x0", "中", "真实但非伪代码缺陷（真实死循环/等待）",
    "入口为 mpidr/DAIF 启动序；CPU3 分支 WaitForEvent 后 do{}while(true) 对应真实自环等待；unaff=0，无其它警告。",
    "与 39 条关联 RID 的启动/任务表结论不冲突；保留为真实等待路径，不是反编译失败。")
rev("app", "0xA358C0", "中", "真实警告",
    "警告 @0xA359C8 为真实跳表（ldrh 表 + adr/add + br x0）；伪代码只保留分派器；90 指令/14 块。",
    "30 条关联 RID 中依赖 s16 case 的限定项应按跳表补读；已还原的分派键范围可用。")
rev("app", "0x119150", "中", "真实警告（PIC 改调用为分支，伪代码严重不完整）",
    "8×PIC @0x119174–0x119288 为 `bl 0x29d9d0`、`bl 0x5e6520` 等被改 branch + 19×删块；raw 处理 0x25c/0x2ce/0x2cf 等；伪代码只剩一条 0x25c 路径。",
    "16 条关联限定 RID 必须回看 raw 指令；伪代码不足以证明各分支/错误码。")
rev("app", "0x992750", "中", "真实警告（跳表 case 缺失）；V-Log 判别式本身在已覆盖路径",
    "跳表警告 @0x9934CC 为真实 switch 表（ldrh+br）；该函数含 V-Log 判别式 0x992890 sub/cmp/cset/strb（target 0x992888）与 0x9929B0 ldr w0,[x21,#0xae8]；9 条关联 RID（8限定1差异）。",
    "V-Log 标志链可按 0x992890–0x9928A0 指令核对；PhotoStyle/LUT 跳表 case 需补；与 0x993140 中途入口应区分。")
rev("rtos", "0x121A0", "中", "真实但非伪代码缺陷（错误路径 b . 挂死）",
    "5 处 do{}while(true) 对应 iVar4<0 后的 `b .` 自环（raw 0x122xx），属错误挂死路径；入口 prologue 合法、unaff=0；KEY 任务逻辑与 21_边界/06_系统一致。",
    "8 条关联 RID（7差异1吻合）的差异来自任务表/索引，不是该告警；错误路径仍应按真实死循环记录。")
rev("app", "0x7F76A0", "中", "真实警告",
    "2 处真实跳表 @0x7F98F0/0x7F9B5C（ldrh 表+br x0）；3DNR builder 主体 2859 指令；无 unaff；VA-fix 目标 0x1D22D6A0→file 0x7F76A0。",
    "3DNR builder 的跳表 case（模式/套选择）需按指令补；VN 相关未决若落在 case 内不能仅凭伪代码。")
rev("app", "0x812350", "中", "真实警告（中途入口 + 真实跳表）",
    "入口无 prologue（cmp w0,#9; b.eq…），pc min 0x811594，unaff_ 468；与 0x808C80/0x8114F0 相同真实跳表 0x813954/0x813AA4。",
    "4 条关联限定 RID 应以 0x808C80/0x8114F0 父函数+跳表 case 为准。")
rev("app", "0x993140", "中", "真实警告（中途入口；unaff 真实）",
    "入口从 `ldrsh w0,[x22,#0x24]` 开始，pc min 0x992b58，unaff_ 227；无 WARNING 但非独立函数，属 0x992750 内部分支目标。",
    "4 条关联限定 RID 应以 0x992750 父函数为准；不得把本行 unaff 当作参数缺失。")
rev("app", "0x38E1C0", "中", "真实警告（中途入口；unaff 真实）",
    "入口从 `str x24,[sp,#0x28]; ldr x24,[x19,#0x468]` 开始，pc min 0x38DFEC，unaff_ 294；无 WARNING 但非独立函数。",
    "3 条关联限定 RID 需回到包含 0x38DFEC 的父函数/调用点；本行不作独立语义证据。")
rev("app", "0x3D0600", "中", "假阳性（相对入口本体；告警来自被拖入的尾调区）",
    "2×PIC+2×删块地址 0x3E0BCC/0x3E05FC 距入口 0x3D0600 很远；21_边界 记 0x3D0600 只有尾跳；unaff 12 位于被拖入区；本体入口 prologue 正常。",
    "15 条关联 RID（音频 XLR/DMS/HFR）以 21_边界/3D0650/3D06C0/3D0730 独立入口为准；0x3D0600 仅尾跳。")
rev("app", "0x803580", "中", "假阳性（相对入口本体；告警来自被拖入的 callee 区）",
    "7×PIC+64×删块地址均在 0x805168 之后，远离入口 0x803580；unaff=0；本体是小 helper（cmp w0,#0x108、[x1+0x5e8]）。",
    "3 条关联 RID 的槽查找逻辑可用本体；0x805xxx 告警区不要归入本入口。")
rev("app", "0x132040", "中", "假阳性（符号重叠提示）",
    "唯一警告 `Globals starting with '_' overlap smaller symbols`；无 unaff、无控制流警告；223 指令控制流正常。",
    "对参数语义无影响；保留为命名/符号重叠提示即可。")
rev("app", "0x141050", "中", "真实警告",
    "4 处真实跳表 @0x141080/0x1410B4/0x1410E8/0x141118（adrp/ldrh/adr/add/br）；51 指令/12 块；伪代码只保留分派器与范围判断。",
    "2 条关联 RID 若落于跳表 case，需按 raw 表/case 指令补读。")
rev("app", "0x5F0400", "中", "假阳性（相对 setter 本体；尾调 0x5ECBC0 区 unaff）",
    "setter 本体 0x5F0400–0x5F046C 干净：写 [x19+0xfcb4]/[x20+0x5ae8]（+0xCB4/+0xAE8）、cmp w21,#3 清 bit2；0x5F0444/0x5F046C 尾跳 0x5ECBC0；伪代码并入 0x5ECBC0，unaff_x30 6 只出现在并入区。VA-fix 目标 0x1D026400→本入口。",
    "SG/PhotoStyle 设置链用本体指令（0x5F0400–0x5F046C）即可；不要把并入的 0x5ECBC0 语义算到 setter。")
rev("app", "0x1B52E0", "中", "真实警告",
    "真实跳表 @0x1B5318（ldrh 表 0x11CBEC110? 索引+br x0）；case 块未恢复，0x1B5B10/0x1B5BAC 等 case 不在 native .pc；与 SG-0008 调用点相关。",
    "SG-0008 的 setter 调用点之一 0x1B5BBC 已用 0x1B5BAC 片段补；其余 case 未穷尽，调度器入口本身仍缺 case 级证据。")
rev("app", "0x5F0F10", "中", "真实警告（PIC 改 call→branch 导致 callee 被错误并入）",
    "PIC 警告 @0x5F0F44 对应 `bl 0x5ECBC0` 被改 branch；unaff_ 22（x19..x30）与伪代码中的 register0x00000008 均来自错误并入的 0x5ECBC0；入口 prologue 正常。",
    "该函数本体需按 raw 指令与 0x5ECBC0 分离后使用；伪代码不能直接当 C 语义。")
rev("app", "0xCEEE80", "中", "假阳性（过程性提示）",
    "唯一警告 `Restarted to delay deadcode elimination for space: stack`；无 unaff、无控制流警告；3088 指令/2024 行；StatPas 函数。",
    "伪代码完整度较高，可继续用于 AF-0007 的 StatPas 路径；关键常量/写点仍以指令核对。")
rev("app", "0x442BC0", "中", "真实警告（入口落在指针/数据表，非函数）",
    "raw 字节为 qword 表（0x115CA5EE0/0x11E735EB8/0x10F810000/0x1172BC3E0…），非指令；反编译退化为 UndefinedInstructionException + Does not return。",
    "该“函数”不是代码；不应作为参数消费者/写者证据；相关 RID 需找真正代码点。")
rev("app", "0x4452E0", "中", "真实警告（入口落在指针/数据表，非函数）",
    "raw 字节为 qword 表（0x10F870000/0x11E736408/0x115D07D48…），非指令；反编译为 UndefinedInstructionException + Does not return。",
    "同 0x442BC0：剔除该伪入口，相关 RID 需找真代码点。")
rev("app", "0x391E30", "中", "假阳性（类型不收敛）",
    "唯一警告 `Type propagation algorithm not settling`；无 unaff/跳表/PIC；控制流正常。",
    "控制流可参考；字段宽度/符号类型若用于未决项须回看指令。")
rev("app", "0xA32720", "中", "假阳性（类型不收敛）",
    "唯一警告 `Type propagation algorithm not settling`；无 unaff/其它警告；784 指令。",
    "控制流/常量可参考；类型结论需按指令核对。")
rev("app", "0xA61C60", "中", "假阳性（类型不收敛）",
    "唯一警告 `Type propagation algorithm not settling`；无 unaff/其它警告；1493 指令。",
    "同上；对应 5 条限定 RID 的类型/宽度结论需回看指令。")
rev("app", "0x1005370", "中", "假阳性（类型不收敛）",
    "唯一警告 `Type propagation algorithm not settling`；无 unaff/其它警告；243 指令。",
    "控制流正常；RID 差异来自原表/语义，不是该告警。")

# ---- 低相关 / 特殊告警族 ----
rev("pb1", "0x32BE30", "低", "真实警告（入口落在字符串/非指令数据）",
    "raw 0x32BE30 起为 ASCII/格式串数据（如 'prm.effect.ucFilmMode_Se…'），不是指令；伪代码报坏指令并 halt_baddata；unaff 来自伪指令解码。",
    "该入口应剔除；与 WF10 字符串目标 0x32BEC8 邻近但并非函数。")
rev("pb1", "0x32BE70", "低", "真实警告（入口落在字符串/非指令数据）",
    "raw 0x32BE70 起同为格式串数据；伪代码坏指令 + halt_baddata。",
    "剔除该伪入口。")
rev("pb1", "0x32BEA0", "低", "真实警告（入口落在数据/非指令）",
    "raw 0x32BEA0 起为字符串尾部/数据；1 条指令即坏指令 halt_baddata。",
    "剔除该伪入口。")
rev("pb3", "0x555680", "低", "真实警告（入口落在字符串/非指令数据）",
    "raw 0x555680 起为 C++ 签名串（'int32_t&, uint32_t&, …'）；伪代码坏指令 + halt_baddata。",
    "不是函数；与 VID-0067 的 0x555750 字符串相邻，勿把该入口当方法体。")
rev("pb3", "0x5B60C0", "低", "真实警告（入口落在数据/字符串区）",
    "raw 0x5B60C0 位于 'Ending\\0WAIT\\0CHANGE2REC' 数据串中；伪代码坏指令 + 不返回；无有效控制流。",
    "剔除该伪入口。")
rev("pb3", "0x5B7750", "低", "真实警告（入口落在数据/字符串区）",
    "raw 0x5B7750 位于 'MH=%p, RecSysType = %s\\n' 串附近；坏指令 + halt_baddata。",
    "剔除该伪入口。")
rev("pb3", "0x5B6080", "低", "真实警告（入口落在数据/字符串区）",
    "raw 0x5B6080 位于 'None\\0Detected' 字符串区；伪代码为 UndefinedInstructionException + 不返回。",
    "剔除该伪入口。")
rev("rtos", "0x320D0", "低", "真实但非伪代码缺陷（误当函数入口；实为 0x32060 内自环）",
    "raw 0x320D0=`b 0x320D0`（自环）；是 0x32060 内 b.eq 目标（0x320c8→0x320d4? 相邻块）；伪代码 do{}while(true) 与 raw 一致，但入口定位错误；本次已按 0x32060 重解覆盖。",
    "BOOT-0083 相关：以 0x32060 新伪代码为准；0x320D0 保留为 0x32060 内 trap 标签。")
rev("rtos", "0x121C0", "低", "真实警告（中途入口 + 错误路径 b .）",
    "入口无 prologue（ldr x1,[x21,#0x3b0]），是 0x121A0 内部块；unaff_ 11；5 处死循环警告仍是真实错误路径 b .。",
    "任务/KEY 相关分析统一用 0x121A0；0x121C0 不作为独立入口。")
rev("rtos", "0x12310", "低", "真实警告（中途入口 + 错误路径 b .）",
    "入口无 prologue（ldr x1,[x25,#0x3e8]），是 0x121A0 内部块；unaff_ 34；1 处死循环警告。",
    "统一用 0x121A0；本行不作独立语义证据。")
rev("app", "0x8140D0", "低", "真实警告（混合：中途/合并入口 + 真实跳表）",
    "入口无 prologue（adrp/ldr/bl），pc min 0x811594；与 0x8114F0 同组真实跳表 0x813954/0x813AA4；unaff_ 452。",
    "WNR/ELF 产物应以 0x8114F0/0x808C80 父函数 + 跳表 case 为准。")
rev("app", "0x1B5B10", "低", "真实警告（跳表 case 入口；w20 依赖调度器上下文）",
    "0x1B5B10 是 0x1B52E0 调度器的一个 case（raw 分支目标），无 prologue；unaff_w20；伪代码显示按 [ptr+0x4bda]==0x9c 分支后调用 0x11D023C40/0x11D023CA0 并写 +0x910=1。",
    "SG-0008 相关：0x1B5BBC 已由 0x1B5BAC 片段补；0x1B5B10 仅作 case 块，不作独立函数证据。")


def main():
    # 读取所有待复核函数的告警画像，建立相关性排序
    ranking = []
    for r in FLAGGED:
        key = (r["module"], entry_norm(r["entry_file_offset"]))
        fams, addr_warns, unaff = warn_profile(r)
        rids = byfunc.get((r["module"], r["伪代码文件"]), set())
        res = Counter(MASTER[x]["总体结论"] for x in rids if x in MASTER)
        und_rids = sorted([x for x in rids if x in MASTER and MASTER[x]["总体结论"] == "未决"])
        topics = Counter(MASTER[x]["复核主题"] for x in rids if x in MASTER)
        if res.get("未决", 0) > 0:
            tier = "高"
        elif res.get("限定", 0) > 0 or res.get("差异/需更正", 0) > 0:
            tier = "中"
        else:
            tier = "低"
        rv = REVIEW.get(key)
        ranking.append({
            "module": r["module"],
            "entry": r["entry_file_offset"],
            "伪代码文件": r["伪代码文件"],
            "状态": r["状态"],
            "指令数": r["指令数"],
            "伪代码行数": r["伪代码行数"],
            "链表未决": res.get("未决", 0),
            "链表限定": res.get("限定", 0),
            "链表差异": res.get("差异/需更正", 0),
            "链表吻合": res.get("吻合", 0),
            "关联未决RID": ";".join(und_rids),
            "关联主题Top": "；".join(f"{k}({v})" for k, v in topics.most_common(3)),
            "警告摘要": fmt_warn(fams, addr_warns),
            "unaff_数": unaff,
            "相关层级": tier,
            "是否抽核": "是" if rv else "否",
            "抽核结论": rv["concl"] if rv else "",
        })

    rank_head = ["module", "entry", "伪代码文件", "状态", "指令数", "伪代码行数", "链表未决", "链表限定",
                 "链表差异", "链表吻合", "关联未决RID", "关联主题Top", "警告摘要", "unaff_数",
                 "相关层级", "是否抽核", "抽核结论"]
    with (HERE / "待复核函数相关性排序.csv").open("w", encoding="utf-8-sig", newline="") as f:
        w = csv.DictWriter(f, fieldnames=rank_head)
        w.writeheader()
        w.writerows(ranking)

    # 校验 REVIEW 全部命中 250 个 flagged 函数
    flagged_keys = {(r["module"], entry_norm(r["entry_file_offset"])) for r in FLAGGED}
    missing_review = set(REVIEW) - flagged_keys
    assert not missing_review, f"REVIEW 中有不在函数清单的入口: {sorted(missing_review)}"

    # 抽样统计
    sampled = [row for row in ranking if row["是否抽核"] == "是"]
    tier_counts = Counter(row["相关层级"] for row in sampled)
    concl_counts = Counter(REVIEW[(row["module"], entry_norm(row["entry"]))]["concl"] for row in sampled)

    # ---- 新增/补充反编译与 VA 纠偏复用函数 ----
    new_rows = []
    def add_new(cat, mod, entry, assoc, concl, evidence, impact, artifact, state):
        new_rows.append({
            "类别": cat,
            "module": mod,
            "entry": entry,
            "关联RID/目标": assoc,
            "警告/异常": state,
            "unaff_数": 0,
            "复核结论": concl,
            "判定与证据": evidence,
            "对未决项的影响/建议": impact,
            "产物/位置": artifact,
        })

    add_new("新增反编译", "app", "0x3E1820", "MED-1055；21_边界 manual；05_媒体 targets",
            "已补（函数入口；尾跳限定）",
            "78 指令/6 基本块/312 B，与 21_边界 的 0x3E1820–0x3E1954 完全一致；入口首指令 stp x19,x20,[sp,#-0x20]!；0x3E1954 尾跳 0x3E1640 用 override callreturn 截断；伪代码确认 0x740/0x748 按 param_2 低字节写 0x73/0x63（MED-1055），0x3E1958 起字面量未混入；无 WARNING/unaff_。",
            "MED-1055 的 312B 边界与 0x740/0x748 取值已由新伪代码直接支持；旧 544B 范围应废弃。",
            "反编译补充/app/0x3E1820/（.c/.pc/.blocks）",
            "无 WARNING/unaff_")
    add_new("新增反编译", "rtos", "0x32060", "BOOT-0081/0082/0083；21_边界 manual；27_启动媒体余项",
            "已补（函数入口 + 内部点 0x32088/0x320D4）",
            "32 指令/9 基本块/128 B；raw 0x32060–0x320DC 覆盖 0x32088 与 0x320D4；override 0x320DC（尾跳 0x11294）使函数收束；伪代码保留 b.ls 分支与 3 处 do{}while(true) 自环（raw b .）；0x320D0 被证明是内部自环标签而非函数入口。",
            "BOOT-0081/82/83 均落在 0x32060 伪代码内；后续以 0x32060 入口为准，废弃 0x320D0 伪入口。",
            "反编译补充/rtos/0x32060/（.c/.pc/.blocks）",
            "3×死循环空块（真实 b .）")
    add_new("新增反编译", "pb3", "0x180720", "VID2-0106；27_启动媒体余项",
            "已补（短方法入口）",
            "9 指令/3 基本块/36 B；伪代码：uVar1=*(u64*)(x0+0x18); uVar2=*(u64*)(x0+0x20); if uVar1<uVar2 return uVar2-uVar1; else return (uVar2+*(u64*)(x0+0x10))-uVar1；与 VID2-0106 的 ldp/cmp/b.lo 及剩余空间/回绕语义一致；无 WARNING/unaff_。",
            "VID2-0106 方法入口已补齐；其余 StcRingPointer 方法名串仍为字符串证据，未逐一反编译。",
            "反编译补充/pb3/0x180720/（.c/.pc/.blocks）",
            "无 WARNING/unaff_")
    add_new("新增反编译（边界）", "app", "0xDC9F00", "§119.3；AF-0007；21_边界 manual",
            "未完整补（超出 gh443 24000 指令上限）",
            "入口首指令 sub sp,sp,#0x150；既有 native 与本次重跑均报 Flow exceeded maximum allowable instructions；代码区 0xDC9F00–0xDE68AC 约 0x3C9AC B≈62k 指令；0xDE68B0 起为数据。既有 native 0xDCF340/0xDDECF0 为中途入口片段；21_边界 §2 已手工还原关键分支。",
            "AF-0007/§119.3 的 StatPas 调用、流上下文恢复等以 21_边界 手工还原 + 原始指令为准；本次补充 0xDDF8F0 片段与 0xDCA490 指令证据；完整函数反编译留边界。",
            "反编译补充/app/0xDDF8F0_fragment/；0xDCA490 保留指令证据",
            "超出 24000 指令上限")
    add_new("片段反编译", "app", "0xA6F2DC", "CERG-0049；0xA6EBA0 跳表 case",
            "已补片段（非独立入口）",
            "36 指令/5 基本块；入口为 0xA6EBA0 调度器跳表 case 块；伪代码显示按全局标志条件调用运行期日志回调，并读 [x26+0x650]+x27*0x2d0+4；unaff_x26/x27 因中途入口；共享尾 0xA6EC50/0xA6ED60 被并入。",
            "CERG-0049 的“内联标签不充当独立入口”得到片段印证；0xA6F2DC 不再只是空白未定位。",
            "反编译补充/app/0xA6F2DC_fragment/（.c/.pc/.blocks）",
            "unaff_x26/x27（中途入口）")
    add_new("片段反编译", "app", "0x1B5BAC", "SG-0008；0x1B5BBC setter callsite；0x1B52E0 调度器",
            "已补片段（非独立入口；覆盖 0x1B5BBC）",
            "以块首 0x1B5BAC 为入口，14 指令/1 主块；伪代码显示 func_0x00011d026400(*(xunknown2 *)(iRam0x11cbec118+0x4bdc))（=PhotoStyle setter VA 0x1D026400）并写 +0x910=1；raw 0x1B5BBC `bl 0x5F0400`、0x1B5BC0 `b 0x1B5374`；属于 0x1B52E0 跳表 case。",
            "SG-0008 的 setter caller 0x1CBEBBBC→file 0x1B5BBC 已由片段+指令闭合到 setter 0x5F0400；其余两个 caller 仍待各自定位。",
            "反编译补充/app/0x1B5BAC_fragment/（.c/.pc/.blocks）",
            "无 WARNING；单块")
    add_new("片段反编译", "app", "0xDDF8F0", "AF-0007；DC9F00 内部 StatPas 调用点",
            "已补片段（非完整函数；覆盖 0xDDF8F0）",
            "10,928 指令/3,780 块；pc 0xDCA050–0xDE68AC；伪代码开头 `iVar7=func_0x00011d724e80(); iVar17=*(int8*)(x25+0xda0)+x26*0xa18; *(int4*)(iVar17+0x4b4)=iVar7`，对应 raw 0xDDF8F0 bl 0xCEEE80 + str w0,[x27,#0x4b4]；unaff_x25/x26 因中途入口；不覆盖 0xDCA490。",
            "AF-0007 的两处 StatPas 返回落 +0x4B4 已由片段伪代码直接支持；0xDCA490 仍需 21_边界/原始指令。",
            "反编译补充/app/0xDDF8F0_fragment/（.c/.pc/.blocks）",
            "unaff_x25/x26（中途入口）；非完整函数")
    add_new("保留（未补）", "app", "0xDCA490", "AF-0007；DC9F00 内部三列 16 项复制",
            "保留原始指令 + 21_边界 手工还原",
            "0xDCA48C–0xDCA530 为 16 组 ldr/str 三列复制（源 +0x90/0x110/0x190 → ctx +0x368/+0x3E8/+0x468）；0xDCA48C 块尾为 cbz，runner 不支持 CBRANCH override；从 0xDCA490 或 0xDC9F00 补跑均超 24000 指令上限；21_边界 §2 已逐项还原。",
            "AF-0007 的指针安装路径以 0xDCA48C–0xDCA530 指令与 21_边界 §2 为准；不需伪代码即可核字段映射。",
            "代码定位分类.csv 行（AF-0007, app, 0xDCA490）；21_边界 §2",
            "超出 24000 指令上限；CBRANCH override 不支持")

    # 将 VA 纠偏复用的既有 flagged 函数也标注在新增或复核表中（0x5F0400/0x7F76A0/0x8114F0/0x992750 已在抽核；此处不再重复）
    # 合并抽样 flagged 行
    for row in sampled:
        key = (row["module"], entry_norm(row["entry"]))
        rv = REVIEW[key]
        fams, addr_warns, unaff = warn_profile(next(r for r in FLAGGED if r["module"] == row["module"] and entry_norm(r["entry_file_offset"]) == key[1]))
        new_rows.append({
            "类别": f"待复核抽核（{row['相关层级']}相关）",
            "module": row["module"],
            "entry": row["entry"],
            "关联RID/目标": row["关联未决RID"] or row["关联主题Top"],
            "警告/异常": row["警告摘要"],
            "unaff_数": unaff,
            "复核结论": rv["concl"],
            "判定与证据": rv["evidence"],
            "对未决项的影响/建议": rv["impact"],
            "产物/位置": "10_反编译/伪代码/" + row["module"] + "/" + row["伪代码文件"],
        })

    head = ["类别", "module", "entry", "关联RID/目标", "警告/异常", "unaff_数", "复核结论",
            "判定与证据", "对未决项的影响/建议", "产物/位置"]
    with (HERE / "新增或复核函数.csv").open("w", encoding="utf-8-sig", newline="") as f:
        w = csv.DictWriter(f, fieldnames=head)
        w.writeheader()
        w.writerows(new_rows)

    print("flagged:", len(FLAGGED), "ranking rows:", len(ranking))
    print("sampled:", len(sampled), "by tier:", dict(tier_counts))
    print("sample conclusions:", dict(concl_counts))
    print("new/fragment rows:", len(new_rows) - len(sampled), "total functions rows:", len(new_rows))
    print("wrote", HERE / "新增或复核函数.csv")
    print("wrote", HERE / "待复核函数相关性排序.csv")


if __name__ == "__main__":
    main()
