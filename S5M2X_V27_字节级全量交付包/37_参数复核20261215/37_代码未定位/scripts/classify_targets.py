#!/usr/bin/env python3
"""37_代码未定位：把 10_反编译/代码定位.csv 中的 582 条「未定位」按目标性质分类。

只读输入：
  analysis/443-S5M2X_V27_交付包/37_参数复核20261215/10_反编译/代码定位.csv
  analysis/443-S5M2X_V27_交付包/37_参数复核20261215/*/targets.csv, */manual.csv
  analysis/443-S5M2X_V27_交付包/37_参数复核20261215/复核明细.csv
  work/compress_pr_app.bin
  work/unpacked/rtos/rtos.bin
  work/upd_tools/out/v27_plain/07_postboot1_r.bin
  work/upd_tools/out/v27_plain/09_postboot3_r.bin
  work/upd_tools/out/v27_plain/13_postboot3_r_2.bin

只写本目录：代码定位分类.csv
"""
from __future__ import annotations

import csv
import re
import struct
from collections import OrderedDict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[5]
O = ROOT / "analysis/443-S5M2X_V27_交付包/37_参数复核20261215"
HERE = O / "37_代码未定位"

MODS = {
    "app": (ROOT / "work/compress_pr_app.bin", 0x11CA36000),
    "rtos": (ROOT / "work/unpacked/rtos/rtos.bin", 0x10F926000),
    "pb1": (ROOT / "work/upd_tools/out/v27_plain/07_postboot1_r.bin", 0x11EDB6000),
    "pb3": (ROOT / "work/upd_tools/out/v27_plain/09_postboot3_r.bin", 0x11F416000),
}
EXTRA_COMPONENT = ROOT / "work/upd_tools/out/v27_plain/13_postboot3_r_2.bin"

IMGS = {m: p.read_bytes() for m, (p, _) in MODS.items()}
SIZES = {m: len(b) for m, b in IMGS.items()}

try:
    from capstone import CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN, Cs

    MD = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
except Exception:  # pragma: no cover - script still works without capstone
    MD = None


def number(v):
    v = (v or "").strip().replace("_", "").replace(",", "")
    if re.fullmatch(r"0[xX][\da-fA-F]+", v):
        return int(v, 16)
    if re.fullmatch(r"[0-9]+", v):
        return int(v)
    return None


def hx(n):
    return f"0x{n:X}"


def va(m, off):
    return MODS[m][1] + off


def ascii_preview(data: bytes, limit: int = 56) -> str:
    out = []
    for c in data[:limit]:
        out.append(chr(c) if 32 <= c < 127 else ".")
    return "".join(out)


def qwords(m, off, n=4):
    b = IMGS[m][off:off + 8 * n]
    return [struct.unpack_from("<Q", b, 8 * i)[0] for i in range(len(b) // 8)]


def disasm(m, off, n=4):
    b = IMGS[m][off:off + 4 * n]
    if MD is None:
        return b.hex(" ")
    rows = []
    for ins in MD.disasm(b, off):
        rows.append(f"{hx(ins.address)}:{ins.mnemonic} {ins.op_str}".strip())
        if len(rows) >= n:
            break
    return "；".join(rows) if rows else f"<不可解码> bytes={b.hex(' ')}"


def auto_evidence(kind, m, off, auto):
    if not auto:
        return ""
    if auto == "str":
        s = ascii_preview(IMGS[m][off:off + 80])
        return f"原始字节首段ASCII='{s}'"
    if auto == "ptrs":
        qs = qwords(m, off, 4)
        return "首4个qword=" + "/".join(hx(q) for q in qs)
    if auto == "hex":
        return f"首32B={IMGS[m][off:off + 32].hex(' ')}"
    if auto == "dis":
        return "首指令=" + disasm(m, off, 3)
    return ""


# 分类常量（与任务要求一致）
DATA = "数据/表地址（非代码）"
CONST = "误把常量/数据当代码"
ENTRY = "代码入口未被覆盖"
CROSS = "跨组件目标"
INNER = "函数内部点"

M = {}


def add(mod, off, cat, kind, sub, concl, ev, action, status, auto=None, corrected=None):
    key = (mod, off)
    assert key not in M, f"duplicate mapping {key}"
    M[key] = dict(
        cat=cat,
        kind=kind,
        sub=sub,
        concl=concl,
        ev=ev,
        action=action,
        status=status,
        auto=auto,
        corrected=corrected,
    )


# ---------------------------------------------------------------------------
# 1) 地址口径纠偏：原 offset 是 VA（缺 0x1_ 前缀），不是模块文件偏移
# ---------------------------------------------------------------------------
add("app", 0x1D026400, ENTRY, "代码", "函数入口（VA误作文件偏移；纠偏后已有native覆盖）",
    "PhotoStyle 主 setter 入口。原 offset 0x1D026400 实为 VA 0x1_1D026400 少写“0x1_”，按 app 基址 0x11CA36000 纠偏为 file 0x5F0400；该入口已在 1414 函数清单中并已还原（0x5F0400.c）。",
    "VA=0x1_1D026400→file 0x5F0400；入口首指令 stp x19,x20,[sp,#-0x20]!，随后 strb w0,[x19,#0xcb4]（与 SG 行 arg w0→+0xCB4/+0xAE8 相符）；函数清单 app 0x5F0400 状态=已还原+待复核。",
    "口径纠偏；复用既有 native 伪代码", "纠偏后已覆盖（既有 native 0x5F0400.c）",
    auto=None, corrected=0x5F0400)

add("app", 0x1D22D6A0, ENTRY, "代码", "函数入口（VA误作文件偏移；纠偏后已有native覆盖）",
    "3DNR builder #1 入口。原 offset 0x1D22D6A0 实为 VA 0x1_1D22D6A0；纠偏 file 0x7F76A0，已在 1414 函数清单中并已还原（0x7F76A0.c）；04_色彩 已确认 0x7F76A0 为第一构造器。",
    "VA=0x1_1D22D6A0→file 0x7F76A0；首指令 stp x19,x20,[sp,#-0x90]!；函数清单 app 0x7F76A0 已还原+待复核；DNRT-0003 记 0x7F76A0 为第一构造器。",
    "口径纠偏；复用既有 native 伪代码", "纠偏后已覆盖（既有 native 0x7F76A0.c）",
    auto=None, corrected=0x7F76A0)

add("app", 0x1D2474F0, ENTRY, "代码", "函数入口（VA误作文件偏移；纠偏后已有native覆盖）",
    "WNR builder 入口。原 offset 0x1D2474F0 实为 VA 0x1_1D2474F0；纠偏 file 0x8114F0，已在 1414 函数清单中并已还原（0x8114F0.c）。",
    "VA=0x1_1D2474F0→file 0x8114F0；首指令 stp x19,x20,[sp,#-0x110]!；WNR-0024 行同时记 “VA 0x1_1D2474F0 / file 0x8114F0”；函数清单 app 0x8114F0。",
    "口径纠偏；复用既有 native 伪代码", "纠偏后已覆盖（既有 native 0x8114F0.c）",
    auto=None, corrected=0x8114F0)

add("app", 0x1D3C8888, INNER, "代码", "函数内部点（VA误作文件偏移；纠偏后已有native覆盖）",
    "V-Log 标志代码点。原 offset 0x1D3C8888 实为 VA 0x1_1D3C8888；纠偏 file 0x992888，落在既有函数 0x992750 的还原指令内：0x992890–0x9928A0 计算 (style-10)<=1 并写 [x28,#9]（V-Log 判别位）。",
    "VA=0x1_1D3C8888→file 0x992888；指令 0x992888 ldrb w0,[x19,#0xbf]; 0x992890 sub w0,w0,#0xa; 0x992898 cmp w0,#1; 0x99289c cset w0,ls; 0x9928a0 strb w0,[x28,#9]；0x992888/0x9929B0 均在函数 0x992750 的 .pc 内；VLOG-0001 记 0x1D3C8888-0x1D3C88A0 的 sub/cmp/cset。",
    "口径纠偏；复用既有 native 伪代码（函数 0x992750）", "纠偏后已覆盖（既有 native 0x992750）",
    auto=None, corrected=0x992888)

# ---------------------------------------------------------------------------
# 2) 真正未覆盖的代码入口（本次补反编译；详见 新增或复核函数.csv）
# ---------------------------------------------------------------------------
add("app", 0xDC9F00, ENTRY, "代码", "大函数入口（native 超 24000 指令上限）",
    "统计流大函数入口（以 w0 为流索引、x1 为请求）。既有 1414 函数清单中没有该入口：native 与本次补跑均报 Flow exceeded maximum allowable instructions；代码跨度 0xDC9F00–0xDE68AC（约 0x3C9AC B≈62k 指令）超过 gh443 的 24000 指令上限。21_边界 §2 已手工还原关键分支；本次另从内部块 0xDDF8F0 补得部分片段（10,928 指令）覆盖 0xDDF8F0，但 0xDCA490 仍未覆盖。",
    "入口首指令 0xDC9F00 sub sp,sp,#0x150，随后保存 x19..x28；native/app/0xDC9F00.log 与本次 gh443 重跑均='ERR Flow exceeded maximum allowable instructions'；代码止于 0xDE68AC（0xDE68B0 起为数据）；既有部分 native 0xDCF340/0xDDECF0 为中途入口片段；21_边界/manual.csv 与 §2；片段输出见 反编译补充/app/0xDDF8F0_fragment/。",
    "限界补反编译未完成（24000指令上限）；保留 21_边界 手工还原 + 0xDDF8F0 片段", "保留边界：入口未完整反编译；DDF8F0 片段已补，DCA490 保留指令/手工还原", auto="dis")

add("app", 0x3E1820, ENTRY, "代码", "函数入口（native 解析报错，尾跳越界）",
    "音频策略函数入口。代码区 0x3E1820–0x3E1954 共 312 B（21_边界 与 MED-1055 已证）；0x3E1958 起为字面量/后续函数，旧 544 B 范围误含池。既有 native 尝试报 Could not find op at target address (ram,0x10f93cbf0)；本次以 0x3E1954 尾跳流覆盖（override callreturn）补反编译成功：78 指令/6 基本块/312 B，无 WARNING/unaff_。",
    "首指令 stp x19,x20,[sp,#-0x20]!；0x3E1954 b 0x3E1640 为尾跳（伪代码中表现为 func_0x00011ce17640()，不可当返回调用）；0x3E1840 经字面量 0x3E1958 取全局指针；伪代码确认 0x740/0x748 按 param_2 写 0x73/0x63（MED-1055）；输出见 反编译补充/app/0x3E1820/。",
    "已补反编译（override 0x3E1954）", "本次新增反编译（78指令/6基本块/312B；无WARNING/unaff）", auto="dis")

add("rtos", 0x32060, ENTRY, "代码", "函数入口（native 解析报错，跨镜像目标）",
    "启动链校验/处理函数入口。代码自 0x32060 起，含内部块 0x32088（cmp/b.ls）、0x320D0（自环 b）、0x320D4（bl 0x113D4→尾跳 0x11294）；既有 1414 函数清单无 0x32060，native 尝试报 target 0x11d5e63a0 越界。本次以 0x320DC 尾跳流覆盖补反编译成功：32 指令/9 基本块/128 B，覆盖 0x32088/0x320D4；3 处“Do nothing block with infinite loop”对应真实 b . 自环。",
    "首指令 stp x19,x30,[sp,#-0x10]!；x19=0x4_0008_0100；0x3209c–0x320d4 建立 x1=0x1_1CA36000(app 基址)、x0=0x1_2D0E0000、x3=0x2380000 后 bl 0x320E0；raw 0x320D4 bl 0x113D4、0x320DC b 0x11294；伪代码中 func_0x00010f937294() 是尾跳 0x11294 被 override 的表现；输出见 反编译补充/rtos/0x32060/。",
    "已补反编译（override 0x320DC）", "本次新增反编译（32指令/9基本块/128B；覆盖0x32088/0x320D4；3处b.自环真实）", auto="dis")

add("pb3", 0x180720, ENTRY, "代码", "短方法入口（native 未收录）",
    "pb3 方法入口。0x180720–0x180740：ldp x1,x2,[x0,#0x18]; cmp; b.lo; ldr/add/sub; ret；前后为 nop 与相邻方法 0x1806C0/0x180750。既有 1414 函数清单无该入口（VID2-0106 已记方法入口存在）；本次补反编译成功：9 指令/3 基本块/36 B，无 WARNING/unaff_；语义=按 (x2-x1) vs 回绕 (x2+*(x0+0x10)-x1) 返回剩余空间。",
    "0x180720 ldp x1,x2,[x0,#0x18]；0x180724 cmp x1,x2；0x180728 b.lo 0x18073c；0x180738 ret；0x180744–0x18074c nop；相邻函数 0x1806C0（止于 0x180718）与 0x180750；伪代码见 反编译补充/pb3/0x180720/；VID2-0106 说明。",
    "已补反编译", "本次新增反编译（9指令/3基本块/36B；无WARNING/unaff）", auto="dis")

# ---------------------------------------------------------------------------
# 3) 函数内部点（跳表 case 块 / 大函数内部块 / 随入口补反编译）
# ---------------------------------------------------------------------------
add("app", 0xA6F2DC, INNER, "代码", "跳表 case 块（调度函数 0xA6EBA0 内）",
    "非独立入口；是调度函数 0xA6EBA0 的 case 块（param_2<0x25，跳表在 0xA6ECA8 经 0x11D4A7688 索引）。因 jumptable 未恢复而未落入 native .pc；CERG-0049 已定性“内联标签不充当独立入口”。本次以 0xA6F2DC 起补得片段反编译（36 指令/5 块，含共享尾 0xA6EC50/0xA6ED60），伪代码显示按标志位条件调用日志回调并读 [x26+0x650]+x27*0x2d0+4；unaff_x26/x27 系中途入口。",
    "0xA6F2DC 起 adrp/ldr/ldr/tbz/…/blr x5/…/b 0xA6EC50；0xA6EBA0.c 有 WARNING: Could not recover jumptable at 0x11d4a4cb8 / Treating indirect jump as call；0xA6EBA0.pc 不含 0xA6F2DC；CERG-0049 说明；片段见 反编译补充/app/0xA6F2DC_fragment/。",
    "已补内部块片段反编译（入口 0xA6F2DC；非独立入口）", "函数内部点；片段伪代码 + 0xA6EBA0 调度器可核",
    auto="dis")

add("app", 0x1B5BBC, INNER, "代码", "跳表 case 块 + setter 调用点（调度器 0x1B52E0 内）",
    "SG-0008 的 setter callsite 之一：0x1CBEBBBC→file 0x1B5BBC，位于 0x1B52E0 跳表调度器的 case 块（与 0x1B5B10 同族），0x1B5BBC 处 bl 0x5F0400（PhotoStyle setter）。因 jumptable 未恢复不在 native .pc。本次以 0x1B5BAC 起补得片段反编译（14 指令/1 主块），伪代码直接显示 func_0x00011d026400(*(xunknown2 *)(...+0x4bdc))（=setter VA 0x1D026400）与 +0x910 置 1。",
    "0x1B5BAC adrp/ldr/add/ldrh → 0x1B5BBC bl 0x5F0400 → 0x1B5BC0 b 0x1B5374；0x1B52E0.c WARNING: Could not recover jumptable at 0x11cbeb318；0x1B5B10.pc 不含 0x1B5BBC；SG-0008 记 setter_callers=0x1CBEBBBC/0x1CC2D4EC/0x1CC88958（首项即 0x1B5BBC）；片段见 反编译补充/app/0x1B5BAC_fragment/。",
    "已补调用点片段反编译（入口 0x1B5BAC；非独立入口）", "函数内部点；片段直接显示 setter 调用与 +0x910 写",
    auto="dis")

add("app", 0xDCA490, INNER, "代码", "大函数 DC9F00 内部点（三列 16 项指针复制）",
    "DC9F00 内部点：0xDCA48C–0xDCA530 把源 +0x90/+0x110/+0x190 的 16 项指针复制到 ctx+0x368/+0x3E8/+0x468；不是独立入口。因 DC9F00 超 24000 指令未进 native .pc；从 0xDCA490 补跑报 Flow exceeded；起始 0xDCA48C 的块尾为 cbz，runner 不支持 CBRANCH override，无法限界。故保留原始指令 + 21_边界 §2 手工还原。",
    "0xDCA490 str x1,[x20,#0x368]; 0xDCA494 ldr x1,[x19,#0x110]; 0xDCA498 str x1,[x20,#0x3e8]; 0xDCA49c ldr x1,[x19,#0x190]; 0xDCA4a0 str x1,[x20,#0x468]；同块 0xDCA48C–0xDCA530 为 16 组三列复制；21_边界 §2 DCA48C–4A0；AF-0007 说明。",
    "不单独补入口；保留原始指令与 21_边界 手工还原（大函数超限）", "函数内部点；保留反汇编/手工还原（未进伪代码）", auto="dis")

add("app", 0xDDF8F0, INNER, "代码", "大函数 DC9F00 内部点（StatPas 调用与 +0x4B4 写回）",
    "DC9F00 内部统计 B 路径：0xDDF8F0 bl 0xCEEE80（StatPas），随后按 0xA18 流步长定位 ctx 并写 [ctx+0x4B4]=w0；不是独立入口。本次以 0xDDF8F0 为入口补得片段反编译（10,928 指令/3,780 块；pc 0xDCA050–0xDE68AC，覆盖 0xDDF8F0，不覆盖 0xDCA490）；伪代码开头即 `iVar7=func_0x11d724e80(); *(int4*)(iVar17+0x4b4)=iVar7`，与 raw 一致；unaff_x25/x26 因中途入口。",
    "0xDDF8F0 bl 0xCEEE80; 0xDDF8F4 ldr x1,[x25,#0xda0]; 0xDDF8F8 mov x2,#0xa18; 0xDDF8FC madd x27,x26,x2,x1; 0xDDF900 str w0,[x27,#0x4b4]；片段伪代码行 45–46；21_边界 §2 DDF8EC–F904；片段见 反编译补充/app/0xDDF8F0_fragment/。",
    "已补部分片段反编译（入口 0xDDF8F0；非完整函数）", "函数内部点；片段显示 bl CEEE80→+0x4B4 写回；unaff_因中途入口", auto="dis")

add("rtos", 0x32088, INNER, "代码", "函数 0x32060 内部点（cmp/b.ls 分支）",
    "0x32060 内部比较块：cmp x0,x1; b.ls 0x3209c; b 0x32090（自环）；不是独立函数入口。已随 0x32060 补反编译覆盖（0x32060.pc 含 0x32088；伪代码保留 b.ls 分支）。",
    "0x32088 cmp x0,x1; 0x3208c b.ls 0x3209c; 0x32090 b 0x32090; 0x32094 ldp x19,x30,[sp],#0x10; ret；BOOT-0082 候选=上溯 BL 0x32060；0x32088 在 反编译补充/rtos/0x32060/0x32060.pc 内。",
    "随 0x32060 已补反编译", "随入口覆盖（0x32060 伪代码）", auto="dis")

add("rtos", 0x320D4, INNER, "代码", "函数 0x32060 内部点（尾调用块）",
    "0x32060 内部尾调用块：bl 0x113D4；ldp x19,x30,[sp],#0x10；b 0x11294。原 0x320D0 被 native 单独当入口只解出“b .”自环（伪入口）；真实所属为 0x32060 的 b.eq 目标。已随 0x32060 补反编译覆盖（0x320D4 在 0x32060.pc 内；尾跳 0x11294 被 override 表现为 func_0x00010f937294()）。",
    "0x320D4 bl 0x113D4; 0x320D8 ldp x19,x30,[sp],#0x10; 0x320DC b 0x11294；0x320D0 b 0x320D0（自环）；native/rtos/0x320D0.c 仅 do{}while(true)；BOOT-0083 说明；0x320D4/0x320D8/0x320DC 在 0x32060.pc 内。",
    "随 0x32060 已补反编译", "随入口覆盖（0x32060 伪代码）", auto="dis")

# ---------------------------------------------------------------------------
# 4) 跨组件目标
# ---------------------------------------------------------------------------
add("pb3", 0x89B4A0, CROSS, "数据", "另一组件常量池（13_postboot3_r_2.bin；JPEG/EXIF）",
    "实际组件为 13_postboot3_r_2.bin（13,893,632 B），不是本目录 pb3 镜像 09_postboot3_r.bin（8,257,536 B）；原 module=pb3 是按名“postboot3”误映射。目标在 13_ 文件中是 JPEG/EXIF 常量池（数据），非代码。",
    "目标文件 work/upd_tools/out/v27_plain/13_postboot3_r_2.bin 存在且 size=0xD40000；0x89B4A0 起字节含 HEAPJPGM/Exif/JFIF/MPF/FFD8；EXIF2-0188 记 384 B 常量池；09_postboot3_r.bin 仅 0x7E0000 B，越界。",
    "不适用代码反编译；转实际组件 13_postboot3_r_2.bin 复核为数据", "跨组件；实际组件已核为数据",
    auto="str")

add("pb3", 0x89B6F0, CROSS, "数据", "另一组件常量池（13_postboot3_r_2.bin；XMP 模板）",
    "实际组件为 13_postboot3_r_2.bin（同上），原 module=pb3 误映射；目标为 XMP 段模板字符串（数据），非代码。",
    "13_postboot3_r_2.bin 0x89B6F0 起 128 B：'http://ns.adobe.com/xap/1.0/ … <?xpacket begin='；EXIF2-0189；09_postboot3_r.bin size=0x7E0000 不含该偏移。",
    "不适用代码反编译；转实际组件复核为数据", "跨组件；实际组件已核为数据",
    auto="str")

# ---------------------------------------------------------------------------
# 5) 误把常量/数据当代码：代码区内/紧邻的指针字面量、qword 常量、指针池
# ---------------------------------------------------------------------------
for off, concl, auto_ev in [
    (0x803828, "MCA-0003 的 [0x11D239828]=0x110C83000 指针槽；0x803828 是代码区内字面量池的 qword 字面量（前一函数 0x8037B0 在 0x803824 nop 后结束），不是指令；槽表 0x110C83000 为运行期 PQ/LUT 工作缓冲。", "qword=0x110C83000"),
    (0x803840, "MCA-0009 的默认槽指针槽：x25=[0x11D239840]=0x111676898；0x803840 是字面量池 qword（前接 0x803838 指针/0x803840 起多枚指针），不是指令。", "qword=0x111676898"),
    (0x8038B8, "CMAP-0009 的 OTF 基址槽：P=[0x11D2398B8]+idx*0x9A00+0x8FF8；0x8038B8 是代码前字面量池 qword=0x110C83000，不是指令（函数 0x803850 的 adrp/ldr 引用它）。", "qword=0x110C83000"),
    (0x8038C8, "CMAP-0010 的 x2 基址槽：[0x11D2398C8]+0x128（详情记 0x116E3B700）；0x8038C8 位于函数 0x8038D0 之前的字面量池，qword 静态=0x116E3B6D8，不是指令。", "qword=0x116E3B6D8"),
    (0x803948, "CMAP-0011 的 OFL 基址槽：x2=[0x11D239948]+0x108；0x803948 位于函数 0x8038D0 之前的字面量池，qword 静态=0x116E3B6D8，随后 0x803950 才是指令，不是代码点。", "qword=0x116E3B6D8"),
    (0x803FC8, "CMAP-0014 的 reader.output.R 基址槽：[0x11D239FC8] 静态=0x110C83000；0x803FC8 是字面量池 qword（函数 0x803F70 在 0x803FC4 结束），不是指令。", "qword=0x110C83000"),
    (0x814468, "WNR-0026 的 eep 基址全局：rodata 0x1D24A468 = 0x10F870000（eep 映射基址）；0x814468 是 rodata/字面量 qword，不是指令。", "qword=0x10F870000"),
    (0x827AF8, "MCS-0010 的 MCK 风格表基址槽：[0x11D25DAF8]=0x11E749800（指向 file 0x1D13800 的 PhotoStyle DB）；0x827AF8 是 rodata 指针槽，不是指令。", "qword=0x11E749800"),
    (0x1004D20, "AUD2-0023 的表基址字面量：IOS 表基址 0x1_17CDF148 作为 qword 字面量出现在 file 0x1004D20/1004D78/1004F00/1004FF8/1005368/1005740 等 8 处；0x1004D20 本身是字面量池 qword（下一函数 0x1004D30），不是指令。", "qword=0x117CDF148"),
    (0x1C638, "MISC-0065 的格式串字面量指针：pb1 的 0x1C638/0x1C640/0x1C648=0x11F062560/0x11F062570/0x11F062580，指向 pb1 file 0x2AC560/570/580 的 FDL Font/DCW ICON/STARTFONT；0x1C638 本身是字面量池 qword，不是指令。", "qwords=0x11F062560/0x11F062570/0x11F062580"),
]:
    mod = "pb1" if off == 0x1C638 else "app"
    add(mod, off, CONST, "数据", "rodata/字面量池指针/常量（非指令）",
        concl,
        f"原始字节 {auto_ev}；位于代码区内的字面量池（nop/函数边界后）而非可执行指令；对应行见 25_ISP余项/复核明细。",
        "不适用代码反编译；按数据字面量/rodata 引用", "复核为常量/数据（非代码）",
        auto="ptrs")

# ---------------------------------------------------------------------------
# 6) 数据/表地址（非代码）：指针表、结构/描述符表、名称表、字符串
# ---------------------------------------------------------------------------
# 6.1 指针表和结构表
add("rtos", 0x18DD20, DATA, "数据", "名称表（59×50 B，56 非空）",
    "Config_All 名称表起点：rtos 0x18DD20 起 59 槽×50 B，56 非空（空槽 13–15），槽 0=WNR_FUNC_SW；非代码。",
    "首项 ASCII 'WNR_FUNC_SW'；B2M-0295..0350 共 56 行指向该表；22_管线 README：“WNR 从 RTOS 0x18DD20 读 59 个 50 B 槽，56 非空”。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="str")

add("app", 0x827BD0, DATA, "数据", "指针表（36×u64 = 12 组×3 平面）",
    "LUT 指针表：file 0x827BD0/VA 0x1_1D25DBD0 起 36 个 u64（12 组×3 平面）互异指针；非代码。",
    "首4 qword=0x11E949880/0x11E94E544/0x11E953208/0x11E957ED0；CBIND-0001、SEN4-0270、XCOL 行；SEN4-0270 记第37项越界、id7 三平面 0x11E966520/0x11E96B1E4/0x11E96FEA8。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0xBFD398, DATA, "数据", "名称指针表（prefab / 1PIPE-2PIPE / DROP）",
    "prefab/1PIPE-2PIPE 名称指针表：102 条 DROP/ORDER/PIPE 行都指向该指针数组；非代码。",
    "首4 qword=0x11EBBD690/0x11EBBD698/0x11EBBD6A0/0x11EBBD6C0，均指向 app 内名称串；ORDER/DROP/PIPE 行及 25_ISP余项 PREFIX_TARGET。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0x20C44B0, DATA, "数据", "模式/SDM 指针表（24 项）",
    "24 模式描述符/主 ISP 块图指针表起点：0x20C44B0 起为指针表（模式记录），64 条 MODE/ISP/ISP2 行指向该表；非代码。",
    "首4 qword=0x11EAFBE08/0/0x10FA680B0/0x11EAF3140；MED-0010 记 app 0x20C4320 起 24×16 B 的 SDM 表，MODE-0002 记 desc_field+0x00 指针→0x11EAFBDD0/0x11EAFBE08。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0x20C5DD0, DATA, "数据", "模式描述符结构区（40 B/项）",
    "24 个模式描述符结构区起点（40 B=5×u64 描述符）；字段含 class/timing/area/SDM 几何；非代码。",
    "首16 B=01 00 00 00 01 00 00 00 20 1c 00 00 00 84 03 00；MODE-0002/0005/0006/0019 与 22_管线 modes.csv（24 指针/192 B 模式/40 B 描述符）。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("app", 0x20C5E08, DATA, "数据", "模式描述符结构（SDM0 记录）",
    "mode[slot00]/SDM0 描述符记录（40 B 结构，class_ptr=0x11EAFBE08 等字段）；非代码。",
    "首16 B 与 0x20C5DD0 同构；MODE-0019 记 SDM id=0、bigcfg=0x10FA680B0、W=6064 H=4040、bits44=14、stride=3072。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("app", 0x20BD140, DATA, "数据", "描述符字段/共享 timing 占位区",
    "MODE-0005 的 desc_field+0x18 timing 字段：24/24 指向同一共享时序头 0x11EAF3140（file 0x20BD140 区域为静态占位/零区）；非代码。",
    "0x20BD140 起连续 0x00；MODE-0005 记 timing=0x11EAF3140（24/24 相同），0x70 B 共享时序头+TG 记录；22_管线 modes.csv。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("app", 0x20BD120, DATA, "数据", "描述符字段/area 静态占位区",
    "MODE-0006 的 desc_field+0x20 area 字段：24/24 指向 0x11EAF3120（静态占位）；0x20BD120 区域为零/0x1000 重复的静态数据；非代码。",
    "0x20BD120 首32B 全零，其后见 10 00 10 00×4；MODE-0006 记 area=0x11EAF3120（24/24 相同，仅 LVDS 路径消费）；22_管线 modes.csv。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("app", 0x999500, DATA, "数据", "描述符/指针表（BLD/CG/RCG A/B 二选一）",
    "NCONV-0025 的 Builder_interp_path 描述符表 A/B：0x999500=VA 0x1_1D3CF500，0x999508=0x1D3CF508；两地址为表 A/B 描述符；非代码。",
    "首4 qword=0x11EAFF668/0x11EB011F8/0x10F870000/0x11EB011D0；NCONV-0025 记 sel==0→table A(0x1D3CF500)，否则 B(0x1D3CF508)，依据 0x996158–0x99617C。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0x1D13800, DATA, "数据", "PhotoStyle DB 结构表（20×0x424）",
    "PhotoStyle 数据库起点：20 条×0x424 B 记录（含 CC0 矩阵/CC2 参数等）；非代码。",
    "首32 B=02 00 ea ff d8 ff f8 ff c4 ff ...；PS-0004/0030、SEN4-0273、MCS-0010（风格表基址 [0x827AF8]=0x11E749800→file 0x1D13800）；DB 访问式 mov x2,#0x424; mul。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("app", 0x1F30520, DATA, "数据", "R2Y id7 LUT 平面 0 数据（4913×4 B）",
    "R2Y id7 平面 0 数据起点：三平面各 4913×4 B，值域 21-bit；非代码。",
    "首32 B=00 00 00 00 a6 15 00 00 df 26 00 00 a8 33 00 00 ...；SEN4-0271 记 id7 平面0=file 0x1F30520、三平面各 4913×4 B。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("app", 0x1D12A30, DATA, "数据", "R2Y rec109 表（X[49]/Y[49]）",
    "R2Y rec109 记录表：头 31 0e 0a 00…，X[49] 0..16383、Y[49] 0..771；非代码。",
    "首16 B=31 0e 0a 00 00 00 00 00 2b ff 00 00 00 00 00 08；SEN4-0272 记 sha16=f36a5875b1fb09f9。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("app", 0x803010, DATA, "数据", "全局槽指针表（24 项，链接期常量）",
    "MCD-0009 的 MC 槽全局指针表：0x11D239010+ 起 24 项链接期指针常量（非 malloc），0x803010 是该表起点；非代码。",
    "首4 qword=0x110C83000/0x11E8C5848/0x116E3B6C8/0x116E3B6CC；MCD-0009 记 slot_ptr_globals_24: 0x11D239010+，说明基址是链接期常量；0x803000 处为前一函数返回，0x803010 起为字面量池。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0x8145C0, DATA, "数据", "描述符表（6 组×16 B）",
    "WNR-0027 的套/模式描述符表：rodata 0x1D24A5C0..0x1D24A618（6 组×16 B），每 16 B=(key-array 描述符指针, eep 因子/辅助区指针)；非代码。",
    "首4 qword=0x11E8C6228/0x11E8C6298/0x10F88282C/0x10F8825A0；WNR-0027 说明。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0xE3C788, DATA, "数据", "IEFW dump 描述表（16 B/项）",
    "VID2-0090/0091 的 IEFW 寄存器 dump 描述表：16 B/项 = 符号名 VA + 32 位 MMIO 地址 + 0；非代码。",
    "首16 B=0x11EBE87A8 + 0x16401008；次项=0x11EBE87C8 + 0x1640100C；VID2-0090 说明（样例 IO_CNR.OFL_REG[0].）。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0xFD6B38, DATA, "数据", "名称指针池（67×u64）",
    "VID-0043 的 RCM 名字指针池：67×u64 指针，前 3 项 0x11EC73A20/0x11EBE6BB8/0x11EC73A30，指向 0x223DA20 起的 RCM_RCM_* 名字；非代码。",
    "首4 qword=0x11EC73A20/0x11EBE6BB8/0x11EC73A30/0x11EC73A40；VID-0043 说明 67 项指针池与断言一致。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0x3D4DB0, DATA, "数据", "AVIO 名字对字面量表（16 B/对）",
    "AVIO 名字对：16 B 字面量（长名指针+短码指针），如 0x3D4DB0/0x3D5B80/0x3D8BD8 族，由 dump 函数 PC 相对取用；非代码。",
    "首4 qword=0x11DF6D770/0x11DF6D780/0x11DB7EC58/0x11EC9A4D8；AUDMAP-0030 说明。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0x7D2110, DATA, "数据", "更新器组件名指针表（25 项）",
    "更新器名表：0x7D2110 起 25 个名字指针（loader1..usbcharge，含 xtk），无 music/osdover/osddata；非代码。",
    "首4 qword=0x11E862F58/0x11E862F60/0x11E862F68/0x11E862F70；MISC-0102 说明 25 个串名。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0x1E8BE88, DATA, "数据", "3DNR 段指针数组",
    "DNRT-0039 的 3DNR 模式 A/B 段描述符/指针数组（行内示例 0x11E8C1E88/0x11E8C22E8 映射到本表附近）；非代码。",
    "首4 qword=0x10F880FDC/0x10F880FDE/0x10F88100E/0x10F881010；DNRT-0039 记 mode B 段A/普通 mode A 段A 表索引 2/1。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0x20C4320, DATA, "数据", "SDM 指针表（24×16 B）",
    "MED-0010 的 24 项 SDM 指针表：app file 0x20C4320 起 24×16 B（id/指针/字段），落在 app 内的指针 0/24；非代码。",
    "首16 B=00×8 + 0x11EAF9120；后续项 (id=1, ptr=0x11EAF91E0) 等；MED-0010 说明。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="ptrs")

add("app", 0x20C3A20, DATA, "数据", "SDM7 描述符结构",
    "DEEP-05-0020 的 SDM[7] 结构：Hwin=3042/Hstart=10/Vstart=26/Vwin=2026/Hact=3032/Vact=2012/stride=1536；非代码（行内 VA 断言比实址偏 -0x600）。",
    "首32 B=00 00 00 00 64 00 01 00 68 a6 af 1e 01 00 00 00 01 00 00 00 e2 0b 0a 00 ...；DEEP-05-0020 差异说明 VA 应为 0x1EAF9A20。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("app", 0x20C3960, DATA, "数据", "SDM18 描述符结构",
    "DEEP-05-0021 的 SDM[18] 结构：Hwin=3042/Hstart=10/Vstart=26/Vwin=1718/Hact=3032/Vact=1708/stride=1536；非代码（行内 VA 断言比实址偏 -0x600）。",
    "首32 B 与 SDM7 同构，Vwin 字段不同；DEEP-05-0021 差异说明 VA 应为 0x1EAF9960。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("app", 0x20BB280, DATA, "数据", "VdOut 表（24×44 B）",
    "DEEP-05-0022 的 VdOut[7/18] 结构区：app file 0x20BB280（VA 0x1EAF1280）起 1056 B=24×44 B；SDM7/18 字段从 +0x0C 起；非代码。",
    "首32 B=00×12 + c4 17 00 00 12 00 00 00 1e 00 00 00 e4 0f ...；DEEP-05-0022 说明。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("app", 0x1E2D128, DATA, "数据", "osddata 暂存描述表项",
    "MISC-0088 的 osddata 暂存描述表项：app file 0x1E2D128/0x1E2D130 给出 staging addr=0x07620000、size=0x11C0000（与 27_osddata 18,612,224 B 相同）；非代码。",
    "0x1E2D128 起 qword=0x07620000、0x011C0000；MISC-0074/0088 说明；原始 09m-misc/gen_rows.py 记 app 0x1E2D128 表。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

# 6.2 字符串 / 名称表（逐项带实际首串）
STRING_GROUPS = [
    # (mod, off, sub, concl, ev, auto)
    ("rtos", 0xA83B8, "记录表（XM6ELF0，48 B/项）", "MISC-0033 的 RTOS XM6ELF 名字表项：rtos 0xA83B8 起 'XM6ELF0'（48 B/项）；非代码。", "MISC-0033；首串 'XM6ELF0'。", "str"),
    ("rtos", 0xA83E0, "记录表（XM6ELF1，48 B/项）", "MISC-0034 的 RTOS XM6ELF 名字表项：rtos 0xA83E0 起 'XM6ELF1'；非代码。", "MISC-0034；首串 'XM6ELF1'。", "str"),
    ("pb1", 0x32BEC8, "字符串/格式串", "EXIF2-0169 的缩略图日志格式串：pb1 0x32BEC8='Thumbnail size %d x %d '；非代码。", "EXIF2-0169；首串见右。", "str"),
    ("pb1", 0x32BF10, "字符串/格式串", "EXIF2-0170 的缩略图日志格式串：pb1 0x32BF10='RAWMain_LoadBigThumbnail YData = %x '；非代码。", "EXIF2-0170。", "str"),
    ("pb1", 0x32BF70, "字符串/格式串", "EXIF2-0171 的缩略图日志格式串：pb1 0x32BF70=' big thumbnail YCWidth %d, YCHeight %d '；非代码。", "EXIF2-0171。", "str"),
    ("app", 0x1D5A830, "字符串/源文件名", "EXIF2-0200 的源文件名：app 0x1D5A830='gpp_util.c'；相邻 '%04d:%02d:%02d'、'WGS-84 ' 均命中；非代码。", "EXIF2-0200。", "str"),
    ("app", 0x1D2D410, "字符串（XM6 相关）", "MISC-0030 的 XM6 字符串：app 0x1D2D410='PD25 DSP-XM6 CH0'；非代码。", "MISC-0030。", "str"),
    ("app", 0x1D2D428, "字符串（XM6 相关）", "MISC-0031 的 XM6 字符串：app 0x1D2D428='PD26 DSP-XM6 CH1'；非代码。", "MISC-0031。", "str"),
    ("app", 0x217A63B, "字符串（XM6 日志）", "MISC-0032 的 XM6 日志串：app 0x217A63B='XM6(PD%d) and ELF%d semaphore release error. erc…'；非代码。", "MISC-0032。", "str"),
    ("app", 0x21CA000, "字符串（R2Y/OF 名称串表）", "目标偏移 0x21CA000 落在 app 名称串表（首串 'OF[0]'、'IO_R2Y[0].F_R2Y.EGHWCLPP…'）；非代码。RR-0048 的真机页说明（page_1EC00000.bin）对应的 realread 目标不在 app 镜像内，本行 app 目标仅串表位置。", "0x21CA000 起串 'OF[0]\\0IO_R2Y[0].F_R2Y.EGHWCLPPOF[1]…'；RR-0048 说明为真机页只读快照，与 app 串地址不同口径。", "str"),
    ("app", 0x1D2A512, "字符串（起点实际 0x1D2A511）", "MED-0890 的日志串：'[WriteYcData (Input)]' 实测起点 app 0x1D2A511，目标 0x1D2A512 落在串内 'W'（差 1 B）；非代码。", "MED-0890 差异说明；两套日志串存在，地址列需拆分。", "str"),
    ("app", 0x11FFA18, "字符串表（RCP_MODE_*）", "MED-0013 的 RCP_MODE_* 字符串表起点：app 0x11FFA18='RCP_MODE_1920x1080_HEVC_420_IPPP_008M_59p…'；非代码。", "MED-0013。", "str"),
    ("app", 0x223DA20, "字符串池（RCM_RCM_*）", "VID-0042 的 app RCM 寄存器名池：0x223DA20 起 1304 B，首串 'RCM_RCM_ON'，含 67 条 RCM_RCM_*；非代码。", "VID-0042。", "str"),
    ("app", 0x218F968, "字符串/格式串", "VID-0050 的 IEFW RCM 控制/状态 API 串区：app 0x218F968='iefw:[%d] [E] %s(%i): IM_STAT_RCM…'；非代码。", "VID-0050；'IM_STAT_RCM_Get_Status' 命中 0x218f97f。", "str"),
    ("app", 0x21845F0, "字符串（OpenVG 字体 API 名）", "MISC-0120 的 app OpenVG 字体 API 名：0x21845F0='vgDestroyFont'（计时日志包装，非 FDL 渲染器）；非代码。", "MISC-0120。", "str"),
    ("pb1", 0x3183C8, "字符串/源文件名", "MISC-0121 的 FDL 字体引擎源文件名：pb1 0x3183C8='fontapi.c'；非代码。", "MISC-0121。", "str"),
    ("pb1", 0x3183F8, "字符串/源文件名", "MISC-0123 的 FDL 字体引擎源文件名：pb1 0x3183F8='fontapi_ovg.c'；非代码。", "MISC-0123。", "str"),
    ("pb1", 0x318A08, "字符串/源文件名", "MISC-0124 的 FDL 字体引擎源文件名：pb1 0x318A08='gmw_font_draw_gfx.c'；非代码。", "MISC-0124。", "str"),
    ("app", 0x20B5E69, "字符串（内存属性枚举）", "MED-8053 的拍照/视频内存属性枚举串起点：app 0x20B5E69 起 'JPG_GRP…'，含 eSMU_ATR_JPG_GRP/JPG/MOVWORK_GRP 等；非代码。", "MED-8053。", "str"),
    ("pb3", 0x5246C8, "字符串（AAC 符号）", "AAC-0020 的 PB3 符号串：0x5246C8='VCL_ER VclAudioEncodeManager::SetEndPts(uint64_t&)'；非代码。", "AAC-0020；名称与偏移均符。", "str"),
    ("pb3", 0x524790, "字符串（AAC 符号）", "AAC-0022 的 PB3 符号串：0x524790 起 SetInitParamSource 串头（原 0x5247AE 为类名子串起点）；非代码。", "AAC-0022。", "str"),
    ("pb3", 0x524800, "字符串（AAC 符号）", "AAC-0023 的 PB3 符号串：0x524800 起 SetInitParamEncode 串头（原 0x52481E 为类名子串起点）；非代码。", "AAC-0023。", "str"),
    ("pb3", 0x524320, "字符串（AAC 符号）", "AAC-0025 的 PB3 符号串：0x524320=DecodeManager::SetAudioMemoryInfo(3参)；非代码。", "AAC-0025。", "str"),
    ("pb3", 0x5B79D0, "字符串/格式串", "AAC-0026/AUDMAP-0057 的 AVD 缓冲上报格式串：0x5B79D0='AVD_getAudioBufferInfo() : Address=0x%x, Size=0x%x'；非代码。", "AAC-0026/AUDMAP-0057；引用点 f0x1FEF4C 指向该串。", "str"),
    ("pb3", 0x553680, "字符串（AAC 符号）", "AAC-0029 的封装时间源符号串：0x553680='virtual uint64_t StcCodecIfEncMovVclAAC::getEncodeTime()'；非代码。", "AAC-0029。", "str"),
    ("pb3", 0x53C018, "字符串（PTS 延迟表符号）", "AAC-0031 的 PTS 延迟表符号串：0x53C018='void VclPtsDelayList::entryPtsInfo(...)'；非代码。", "AAC-0031。", "str"),
    ("app", 0x1538BB0, "字符串（A/V 同步寄存器名）", "AAC-0032/MED4-0009 的 A/V 同步寄存器名串：0x1538BB0='AudioVDSyncControl'、0x1538BC8='AUVDSYCCTL'；非代码。", "AAC-0032；未见独立 MMIO 写点，寄存器归属仅名称级。", "str"),
    ("app", 0x15375C0, "字符串（AVIO 时钟/格式名）", "AAC-0045/AUDMAP-0029/0031/0071 的 AVIO 名串：0x15375C0='AudioClockControl'；非代码。", "AAC-0045/AUDMAP 行；候选 A 仅获 AVIO 分频枚举支持。", "str"),
    ("app", 0x2179CC8, "基址表（I2C 3 项 + 后续）", "AUD2-0026/AUDMAP-0042/MED-1070 的 I2C 基址表：app 0x2179CC8 起 3 项 0x0E005000/400/800（另有 0x0DFF7000 等）；非代码。", "AUD2-0026；音频代码区无 0xE005xxx 常量，表由 I2C 驱动 0xAF0780 族加载。", "hex"),
    ("app", 0x1537770, "字符串（AVIO 格式/时钟名）", "AUD2-0241 的 AVIO 名字表：0x1537770='AudioControl'、'AUCR'、'DataOutR…'，含 AudioDataOutFormat/AudioDataInFormat/AudioClockControl/AudioClockOutEnable；非代码。", "AUD2-0241。", "str"),
    ("app", 0x1537630, "字符串（AVIO 分频枚举）", "AUDMAP-0032 的 AVIO 分频枚举串：0x1537630 起 '1-div'/'2-div'/'4-div'/'6-div'…；DIVMCK 17 档、DIVCK 48/64-div；非代码。", "AUDMAP-0032。", "str"),
    ("app", 0x1537610, "字符串（DIVE 字段）", "AUDMAP-0053 的 DIVE 串：0x1537610='ClockDividingEnable'、'DIVE'；非代码。", "AUDMAP-0053；位位置与 AUCC 内 bit 未定。", "str"),
    ("pb3", 0x521D10, "字符串（AAC 符号）", "AUDMAP-0054/MED4-0008 的录音侧取缓冲符号串：0x521D10='virtual VCL_ER VclAVInputManagerRec::getAudioBufferInternal…'；非代码。", "AUDMAP-0054；原 0x521D1F 为类名子串起点。", "str"),
    ("pb3", 0x522298, "字符串（AAC 符号）", "AUDMAP-0055 的转码侧取缓冲符号串：0x522298 起；非代码。", "AUDMAP-0055；原 0x5222AD 为子串起点。", "str"),
    ("pb3", 0x522408, "字符串（AAC 符号）", "AUDMAP-0056 的输入音频帧符号串：0x522408='VCL_ER VclAVInputManagerTranscode::inputAudioFrame…'；非代码。", "AUDMAP-0056；原 0x52242B 为子串。", "str"),
    ("pb3", 0x5536C0, "字符串（AAC 符号）", "AUDMAP-0059 的 StcCodecIfEncMovVclAAC 方法串：0x5536C0='virtual void StcCodecIfEncMovVclAAC::notifyGopDeleted…'；非代码。", "AUDMAP-0059；11 方法未逐一复核。", "str"),
    ("app", 0x153D760, "字符串/源文件名", "AUDMAP-0072/MISC-0101 的 music 串：0x153D760='audio_slideshow.c'，紧邻 0x153D778='aud_MusicStop()'；非代码。", "AUDMAP-0072/MISC-0101；music NAND 读取函数仍未定位（音乐资源消费边界）。", "str"),
    ("app", 0x1DBA5A0, "字符串/源文件名", "MED-1063 的 IOS 音频接口源文件名：0x1DBA5A0='ios_audio_ic_if.c'，同块 'iosTask.c'、'Jack Detect'、'Ext Mic Detect'；非代码。", "MED-1063。", "str"),
    ("app", 0x1DBA600, "字符串（错误码）", "MED-1064 的 Audio IC 错误串：0x1DBA600 起 'Not Task Context'/'Rx Data Buffer NULL'/'Invalid Reg Address' 等 7 条；非代码。", "MED-1064。", "str"),
    ("app", 0x153C300, "字符串（Codec 调试命令帮助）", "MED-1065 的 Codec 写命令帮助串：0x153C300='%s <address> <write_value>'；读帮助 0x153A610；非代码。", "MED-1065。", "str"),
    ("app", 0x2179DA8, "基址表 + 字符串（I3C）", "MED-1074 的 I3C 基址：0x2179DA8/DB0 两个 qword=0xE007000/0xDFF7400（与 DTS i3c-master 一致），随后为 'sdk:DD_I3C_Ctrl_Get_Stat…' 串；非代码。", "MED-1074；音频代码未引用。", "hex"),
    ("app", 0x1E8BA80, "字符串/源文件名", "MED-1079 的 Codec SPI 物理层串：0x1E8BA80='peri_spi_api.c'；非代码。", "MED-1079；SPI 物理总线/片选/时钟在运行期表内，仍 ◇。", "str"),
    ("app", 0x1531220, "字符串（耳机输出 API）", "MED-1113 的耳机输出 API 串：0x1531220='AVIO_AUDIO_SetHeadphone_out'；非代码。", "MED-1113。", "str"),
    ("app", 0x153A4E0, "字符串（Codec 写日志格式）", "MED-1114 的 Codec 写日志格式串：0x153A4E0='Send %08X:%08X (%d)'；非代码。", "MED-1114；位于 Codec 写/错误日志路径。", "str"),
    ("app", 0x153C320, "字符串（AudioICIf 错误日志）", "MED-1115 的 AudioICIf 错误日志串：0x153C320='AudioICIf_SendData() error…'、0x153A648='RecvData() error…'；非代码。", "MED-1115。", "str"),
    ("app", 0x1530FA8, "字符串（MIC 输入 API）", "MED4-0001 的 MIC 输入 API 串：0x1530FA8='AVIO_AUDIO_SetInputfromXLR(enable…'；非代码。", "MED4-0001；模拟输入链与引脚未静态证实。", "str"),
    ("app", 0x153A230, "字符串（Audio IC 启动失败）", "MED5-0040 的 Audio IC 启动失败串：0x153A230='AUDIO IC boot failed'；非代码。", "MED5-0040。", "str"),
    ("app", 0x1530F08, "字符串（HDMI 音频 API）", "MED5-0041 的 HDMI 音频 API 串：0x1530F08='AVIO_AUDIO_SetHdmiAudioOut(fs:%d…'；非代码。", "MED5-0041。", "str"),
    ("app", 0x1531088, "字符串（SDI 音频 API）", "MED5-0043 的 SDI 音频 API 串：0x1531088='AVIO_AUDIO_SetSdiAudioGain(gain:…'；非代码。", "MED5-0043。", "str"),
    ("app", 0x153A680, "字符串（Codec 分组标题）", "CODEC-0003 的 AUDIO_IC 组标题串：0x153A680='AUDIO_IC_CLOCK_REGISTER' 等 10 组；非代码。", "CODEC-0003。", "str"),
    ("app", 0x153D748, "字符串（music NAND 读取边界）", "MISC-0103 的 music 串：0x153D748='avio_audio_rec_stop()…'；非代码。", "MISC-0103；music 资源 NAND 读取函数未定位。", "str"),
    ("app", 0x1E8F978, "字符串（LUT 解析）", "MISC-0104/0110/0114 的 LUT 解析串起点：app 0x1E8F978 起 'LUT_3D_SIZE'（另见 'LUT_3D_SIZE %d' 等）；非代码。", "MISC-0110；LUT 硬件/解析函数级 xref 仍未决。", "str"),
    ("app", 0x14E7ED8, "字符串（LUT 解析）", "MISC-0111 的 LUT 串块：0x14E7ED8 起 'LUT_3D_SIZE '、'%s.%s'，同块含 '#LUMIXPHOTOSTYLE'；非代码。", "MISC-0111。", "str"),
    ("app", 0x1CA8203, "字符串（LUT 日志）", "MISC-0112 的 LUT 日志串：0x1CA8203='LUT is not Enable! %08x'；非代码。", "MISC-0112。", "str"),
    ("app", 0x1CA8368, "字符串（LUT 单元名）", "MISC-0113 的 LUT 单元名串：0x1CA8368 起 'LUTL'/'LUTE'/'LUTT'；非代码。", "MISC-0113；显示/ISP LUT 硬件单元名语义为推断。", "str"),
    ("pb1", 0x2B85D0, "字体容器数据（FDL Font）", "MISC-0061/0122 的 postboot1 内置 FDL 字体容器头：pb1 0x2B85D0='FDL Font'，+0x38 u16=0x101、+0x3A u32=0x572ED；非代码。", "MISC-0061/0122；与内置 tpl 容器（103 字形、data_size=0x572ED）一致。", "str"),
    ("pb1", 0x2B8608, "字体容器数据（FDL 头/表字段）", "MISC-0062 的 postboot1 内置 FDL 字体容器数据：目标落于 0x2B85D0 起容器头/表字段区（+0x38 附近），非代码。", "MISC-0062；0x2B85D0='FDL Font' 容器头+表字段。", "hex"),
    ("pb1", 0x2B861C, "字体容器数据（FDL 字形/DCW 表）", "MISC-0063 的 postboot1 内置 FDL 字体容器数据：目标落于容器内表/字形区，非代码。", "MISC-0063；0x2B85D0='FDL Font' 容器内数据。", "hex"),
    ("pb3", 0x5795F0, "字符串（StcRingbuffer 方法名）", "VID-0064 的 postboot3 StcRingbuffer 方法名串：0x5795F0–0x579700，含 getInPtr/getOutPtr/OutTria 等 8 个方法名；非代码。", "VID-0064。", "str"),
    ("pb3", 0x5794D8, "字符串（StcRingPointer 方法名）", "VID-0065/AAC-0027 的 StcRingPointer 类方法名串：0x5794D8–0x5795B8（ctor 等）；非代码。", "VID-0065；AAC-0027。", "str"),
    ("pb3", 0x5652B0, "字符串（StcRingBufferManager 构造签名）", "VID-0066 的 StcRingBufferManager 构造签名字符串：0x5652B0 起；非代码。", "VID-0066；实现体未定位。", "str"),
    ("pb3", 0x555750, "字符串（StcUstreamHeader 解析族）", "VID-0067 的 StcCommIfOutNwbUstream::analyzeUstreamHeader 符号串：0x555750 起；非代码。", "VID-0067。", "str"),
    ("pb3", 0x53DB80, "字符串（VclSystemMuxManager 方法名）", "VID2-0134 的 VclSystemMuxManager 方法名串：0x53DB80='VCL_ER VclSystemMuxManager::SetInitParamTSMux…'；非代码。", "VID2-0134。", "str"),
    ("pb3", 0x555738, "常量/表数据（ustream 起始码等）", "VID2-0123 的 ustream 起始码/常量数据：0x555738 起 00 00 01 E0/C0/E1 与 00 00 00 01 模式，后接 0x555750 字符串；非代码。", "VID2-0123；断言与实测一致。", "hex"),
]

for mod, off, sub, concl, ev, auto in STRING_GROUPS:
    add(mod, off, DATA, "数据", sub, concl, ev, "不适用代码反编译", "复核为数据/表地址（非代码）", auto=auto)

# 6.3 16 位/32 位名称记录表（rtos）
add("rtos", 0x18D008, DATA, "数据", "名称表（67×50 B，R_RCM_*）",
    "VID-0045 的 RTOS RCM 名表：rtos 0x18D008 起 67×50 B，首 'R_RCM_RCM_ON'、末 'R_RCM_RCM_SRAM_CE'，无地址字段；非代码。",
    "VID-0045；首串 'R_RCM_RCM_ON'；VID2-0087/0088/0089 同引用。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="str")

add("rtos", 0x18CC20, DATA, "数据", "名称表块组（87×50 B）",
    "VID-0046 的 RCM 名表块组：0x18CC20 起 87 槽（20 条 GATING/FUNCTION + 67 R_RCM）跨度 4350 B；非代码。",
    "首串 'FUNCTION_SW'；VID-0046 记 87 槽/4350 B。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="str")

add("rtos", 0xAD600, DATA, "数据", "字符串（NoC 桥 ID 名）",
    "VID-0047 的 RTOS RCM NoC 桥 ID 名：rtos 0xAD600='D_IM_NOC_BRIDGE_ID_SIB_USER_STATP_RCM_M'；非代码。",
    "VID-0047。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="str")

add("rtos", 0xA4BB4, DATA, "数据", "硬件对象记录（JPEGC）",
    "VID-0051/VID2-0085 的 RTOS JPEGC 记录：0xA4BB4 起 class=0x49、name='JPEGC'、+0x1C=55（对应 JPEGD 0xA463C）；非代码。",
    "首串 'JPEGC'；VID-0051/VID2-0085。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("rtos", 0xA463C, DATA, "数据", "硬件对象记录（JPEGD）",
    "VID2-0086 的 RTOS JPEGD 记录：0xA463C 起 class=0x49、name='JPEGD'、+0x1C=55；非代码。",
    "首串 'JPEGD'；VID2-0086。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("rtos", 0xA58B0, DATA, "数据", "硬件对象记录组（MCEIS0..23，40 B/项）",
    "VID-0052/VID2-0083/0084 的 MCEIS 对象组：0xA58B0 起 24 条 40 B，u0=0x41、u1=0x1000、u2=0x80、name='MCEIS0..23'、+0x18=30..52/-1；非代码。",
    "首串 'MCEIS0'；VID2-0083 记 24 条 40 B。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("rtos", 0xA9AF0, DATA, "数据", "任务记录表（AUD 任务）",
    "AUDMAP-0065/MED-1111 的 AUD 任务记录区：记录内 +0x10 为 TCB 指针 0x11D3E1DD0/0x11D3E58A0，名字串在 0xA9B40/0xA9BA8；目标 0xA9AF0 落于任务记录区，非代码。",
    "0xA9AF0 起 +0x8=0x1041、+0x10=0x11D3E1DD0、+0x18=27；AUDMAP-0065 记 pri27/栈0x3000。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

add("rtos", 0xA8430, DATA, "数据", "设备记录表（AUDIN/AUDOUT，步长 0x28）",
    "AUDMAP-0066 的 AUD 设备表：0xA8430 起 AUDIN（id 0xBA@+8，class 0x41@+0x18，高字@+0x20），AUDOUT 起 0xA8458；非代码。",
    "首串 'AUDIN'；id 0xBA at +8；AUDMAP-0066 差异说明。",
    "不适用代码反编译", "复核为数据/表地址（非代码）", auto="hex")

# ---------------------------------------------------------------------------
# 主流程
# ---------------------------------------------------------------------------
def main():
    loc = list(csv.DictReader((O / "10_反编译/代码定位.csv").open(encoding="utf-8-sig")))
    unresolved = [r for r in loc if r["覆盖状态"] != "已覆盖"]
    assert len(unresolved) == 582, len(unresolved)

    # 1) 把 582 条未定位行映射回来源 targets/manual 表
    def comp_mod(c):
        c = str(c or "")
        for key, mod in (("compress_pr", "app"), ("rtos", "rtos"), ("postboot1", "pb1"),
                         ("postboot3", "pb3"), ("postboot5", "pb5"), ("01_loader1", "loader1")):
            if key in c:
                return mod
        return None

    target_rows = []
    for f in sorted(O.glob("*/targets.csv")) + sorted(O.glob("*/manual.csv")):
        for t in csv.DictReader(f.open(encoding="utf-8-sig")):
            if t.get("module"):
                mod = t["module"].strip()
                off = number(t.get("offset", ""))
                topic = t.get("topic", "")
            else:
                mod = comp_mod(t.get("component"))
                off = number(t.get("file_offset", ""))
                topic = (t.get("workflow", "") + " " + t.get("component", "") + " " + t.get("source", "")).strip()[:180]
            if mod and off is not None:
                target_rows.append((str(f.relative_to(O)), t.get("rid", ""), mod, off, topic))

    src_by_key = {}
    for src, rid, mod, off, topic in target_rows:
        k = (rid, topic, mod, off)
        src_by_key.setdefault(k, []).append(src)

    # 2) 详情索引（便于在证据里保留原始行等级/说明）
    det = {}
    for f in sorted(O.glob("*/rid.csv")):
        for r in csv.DictReader(f.open(encoding="utf-8-sig")):
            det.setdefault(r.get("rid", ""), r)
    for r in csv.DictReader((O / "复核明细.csv").open(encoding="utf-8-sig")):
        det.setdefault(r["RID"], {"rid": r["RID"], "test": r["检查项目"], "result": r["结果"], "detail": r["说明"]})

    # 3) 逐行分类
    out_rows = []
    missing = set()
    known_keys = set()
    for r in unresolved:
        mod = r["module"]
        off = int(r["目标文件偏移"], 16)
        key = (mod, off)
        known_keys.add(key)
        m = M.get(key)
        if m is None:
            missing.add(key)
            m = dict(cat="待分类", kind="?", sub="?", concl="待分类", ev="", action="待定", status="待定", auto=None, corrected=None)
        corrected = m["corrected"] if m["corrected"] is not None else off
        auto_ev = auto_evidence(m["kind"], mod, corrected, m["auto"])
        ev = m["ev"]
        if auto_ev:
            ev = ev + "；" + auto_ev
        src = src_by_key.get((r["rid"], r["topic"], mod, off), [])
        out_rows.append({
            "原RID": r["rid"],
            "topic": r["topic"],
            "module": mod,
            "offset": r["目标文件偏移"],
            "纠偏文件偏移": hx(corrected),
            "地址性质": m["kind"],
            "分类": m["cat"],
            "细类": m["sub"],
            "结论": m["concl"],
            "证据": ev,
            "来源目标表": ";".join(sorted(set(src))) if src else "未匹配",
            "原候选入口": r["候选入口"],
            "处理动作": m["action"],
            "复核后状态": m["status"],
        })

    if missing:
        print("MISSING mappings:", sorted(missing))
    extra = set(M) - known_keys
    if extra:
        print("EXTRA mappings:", sorted(extra))

    out = HERE / "代码定位分类.csv"
    head = ["原RID", "topic", "module", "offset", "纠偏文件偏移", "地址性质", "分类", "细类",
            "结论", "证据", "来源目标表", "原候选入口", "处理动作", "复核后状态"]
    with out.open("w", encoding="utf-8-sig", newline="") as f:
        w = csv.DictWriter(f, fieldnames=head)
        w.writeheader()
        w.writerows(out_rows)

    from collections import Counter
    print("rows:", len(out_rows))
    print("by category:", Counter(x["分类"] for x in out_rows))
    print("by kind:", Counter(x["地址性质"] for x in out_rows))
    print("unique targets:", len(M), "mapped:", len(known_keys), "missing:", len(missing), "extra:", len(extra))
    print("wrote", out)


if __name__ == "__main__":
    main()
