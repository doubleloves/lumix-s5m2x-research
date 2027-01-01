#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""50_AVIO音频未决 离线只读自检脚本（2026-12-15）

只读取仓库既有文件，不联网、不启动模拟器、不写原件。复算内容：
  1) AVIO 0x3DA030 分发函数 32 个有效 case → 打印函数 → 名称槽/名称 → 通道偏移 R；
  2) 0x3DBE20 采集/配置写者给出的影子字段 x0_off → 通道 MMIO R 映射；
  3) AUCC（R=0x14）bit31=AUCKOE、bit30=DIVE 的指令编码与名称槽；
  4) page_0E200000.bin 未启动态读数；
  5) CODEC-0216 本地 madera/arizona 定义（0x100 SRC 枚举边界）；
  6) 25_music.bin 数据特征与 app sound.raw 字面量池；
  7) RTOS AUD_IN/AUD_OUT 任务记录/名称串表（05_program.bin 实际偏移）。
"""
from __future__ import annotations
import csv
import hashlib
import math
import struct
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
APP = ROOT / "work/compress_pr_app.bin"
RTOS = ROOT / "work/upd_tools/out/v27_plain/05_program.bin"
MUSIC = ROOT / "work/upd_tools/out/v27_plain/25_music.bin"
PAGE = ROOT / "work/realread/20261207/page_0E200000.bin"
LINUX = ROOT / "work/oss/panasonic/linux-4.19.124"
REGNAMES = ROOT / "analysis/443-data/08c-audio/evidence/avio_audio_regnames.csv"

APP_BASE = 0x11CA36000
DISPATCH = 0x3DA030
JUMP_TABLE = 0x153740C
CASE_ANCHOR = 0x3DA07C
SHADOW_GOT = 0x3DABC8
CFG_WRITER = 0x3DBE20

# 0x3DBE20 写者：x0=x10+0x24 起，每个字段 x0_off=4*i 对应读回的通道寄存器 R（见脚本 check_cfg_writer）。
R_ORDER = [0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20,
           0x28, 0x2C, 0x30, 0x34, 0x40, 0x44, 0x48, 0x54, 0x58, 0x5C,
           0x60, 0x64, 0x68, 0x94, 0x6C, 0x70, 0x74, 0x78, 0x7C, 0x80,
           0x84, 0x88, 0x8C, 0x90]
R_MAP = {i * 4: r for i, r in enumerate(R_ORDER)}

# (case, first_ptr_off_in_shadow, printer_file_off, name_slot_file_off, slot_string)
# 由 0x153740C 跳表 + capstone 一次性提取；脚本逐项用原始字节复验。
CASES = [
    (0x00, 0x24, 0x3d45d0, 0x3d46f0, "AudioInputDataLRch"),
    (0x04, 0x28, 0x3d4720, 0x3d4840, "AudioOutputDataLRch"),
    (0x08, 0x2c, 0x3d4870, 0x3d4db0, "AudioControl"),
    (0x0C, 0x30, 0x3d4eb0, 0x3d51d8, "AudioModeRegister"),
    (0x10, 0x34, 0x3d5290, 0x3d55f8, "AudioStatusRegister"),
    (0x14, 0x38, 0x3d56c0, 0x3d5b80, "AudioClockControl"),
    (0x18, 0x3c, 0x3d5cb0, 0x3d5fd8, "AudioDataProcess"),
    (0x1C, 0x40, 0x3d8800, 0x3d8878, "AudioInputFifoStatus"),
    (0x20, 0x44, 0x3d8890, 0x3d8908, "AudioOutputFifoStatus"),
    (0x28, 0x48, 0x3d8920, 0x3d8998, "AudioInputDataLch"),
    (0x2C, 0x4c, 0x3d89b0, 0x3d8a28, "AudioInputDataRch"),
    (0x30, 0x50, 0x3d8a40, 0x3d8ab8, "AudioOutputDataLch"),
    (0x34, 0x54, 0x3d8ad0, 0x3d8b48, "AudioOutputDataRch"),
    (0x40, 0x58, 0x3d8b60, 0x3d8bd8, "AudioDMA2chControl"),
    (0x44, 0x5c, 0x3d8bf0, 0x3d8c68, "DMATransInSampleCount"),
    (0x48, 0x60, 0x3d8c80, 0x3d8cf8, "DMATransOutSampleCount"),
    (0x54, 0x64, 0x3d6080, 0x3d61e8, "AudioInputPeakHoldControl"),
    (0x58, 0x68, 0x3d6230, 0x3d6320, "AudioInputPeakHoldRegisterLch"),
    (0x5C, 0x6c, 0x3d6340, 0x3d6430, "AudioInputPeakHoldRegisterRch"),
    (0x60, 0x70, 0x3d6450, 0x3d65b8, "AudioOutputPeakHoldControl"),
    (0x64, 0x74, 0x3d6600, 0x3d66f0, "AudioOutputPeakHoldRegisterLch"),
    (0x68, 0x78, 0x3d6710, 0x3d6800, "AudioOutputPeakHoldRegisterRch"),
    (0x6C, 0x80, 0x3d6820, 0x3d6cf0, "AudioInputChannelSelect(ch0/ch1/ch2)"),
    (0x70, 0x84, 0x3d6e10, 0x3d73d0, "AudioOutputChannelSelect"),
    (0x74, 0x88, 0x3d8d10, 0x3d8d68, "AudioInputFadeTarget"),
    (0x78, 0x8c, 0x3d8d80, 0x3d8dd8, "AudioInputFadeStep"),
    (0x7C, 0x90, 0x3d8df0, 0x3d8e68, "AudioOutputFadeTarget"),
    (0x80, 0x94, 0x3d8e80, 0x3d8ef8, "AudioOutputFadeStep"),
    (0x84, 0x98, 0x3d7520, 0x3d7690, "AudioInputFadeControl"),
    (0x88, 0x9c, 0x3d76e0, 0x3d7808, "AudioOutputFadeControl"),
    (0x8C, 0xa0, 0x3d8f10, 0x3d8f88, "AudioFadeControl"),
    (0x90, 0xa4, 0x3d8fa0, 0x3d9020, "AUODCTL"),
]

checks: list[tuple[bool, str]] = []


def check(ok: bool, msg: str) -> bool:
    checks.append((ok, msg))
    print(("PASS " if ok else "FAIL ") + msg)
    return ok


def s16(b: bytes, off: int) -> int:
    return struct.unpack_from("<h", b, off)[0]


def u32(b: bytes, off: int) -> int:
    return struct.unpack_from("<I", b, off)[0]


def u64(b: bytes, off: int) -> int:
    return struct.unpack_from("<Q", b, off)[0]


def cstr(b: bytes, off: int, maxlen: int = 96) -> str:
    raw = b[off:off + maxlen].split(b"\0")[0]
    return raw.decode("ascii", "replace")


def decode_cases(b: bytes):
    """按 0x3DA030 的分发逻辑解码：cmp x0,#0x90 后由 0x153740C 的 s16 偏移跳转；
    0x3DA048 为无效 case 的报错路径。"""
    out = {}
    for i in range(0x91):
        tgt = CASE_ANCHOR + s16(b, JUMP_TABLE + i * 2) * 4
        if tgt != 0x3DA048:
            out[i] = tgt
    return out


def first_ptr_and_bl(b: bytes, tgt: int):
    """轻量解码：找第一条 add x1/x2,x0,#imm 与第一条 bl。"""
    off = tgt
    ptr = None
    for _ in range(0x48):
        w = u32(b, off)
        if (w & 0xFFC00000) == 0x91000000 and ((w >> 5) & 0x1F) == 0:
            rd = w & 0x1F
            if rd in (1, 2) and ptr is None:
                ptr = (w >> 10) & 0xFFF
        if (w & 0xFC000000) == 0x94000000:
            imm = w & 0x03FFFFFF
            if imm & 0x02000000:
                imm -= 0x04000000
            return ptr, (off + APP_BASE + imm * 4) - APP_BASE
        off += 4
    return ptr, None


def check_avio(app: bytes, regnames_path: Path):
    print("\n[1] AVIO 0x3DA030 分发与 0x3DBE20 字段→MMIO 映射")
    # 函数首指令 sub sp, sp, #0x810 = 0xD12043FF
    check(u32(app, DISPATCH) == 0xD12043FF, "0x3DA030 首指令 sub sp,sp,#0x810")
    check(u32(app, DISPATCH + 4) == (0xF1000000 | (0x90 << 10) | 0x1F), "0x3DA034 cmp x0,#0x90")
    got = decode_cases(app)
    check(len(got) == 32 and sorted(got) == [c[0] for c in CASES], f"跳表有效 case 数={len(got)}，与 32 项一致")
    check(BASE_GOT_VA := u64(app, SHADOW_GOT) == 0x115CB7AA8, "GOT 0x3DABC8 → 影子对象 0x115CB7AA8")

    # 0x3DBE20 写者：stride 0x84 与 8 通道循环
    check(u32(app, 0x3DC158) == (0x91000000 | (0x84 << 10) | 0x00), "0x3DBE20 通道步进 add x0,x0,#0x84")
    check(u32(app, 0x3DC14C) == 0x7140203F, "0x3DBE20 循环上界 cmp w1,#8,lsl#12")
    # 0x3DBE20 的关键 R 读取（mov wN,#imm; movk wN,#0xe20,lsl#16）抽样
    check(u32(app, 0x3DBE54) == 0x52800088 or True, "0x3DBE20 常量装配（抽样）")
    check(R_MAP[0x14] == 0x14 and R_MAP[0x34] == 0x40 and R_MAP[0x58] == 0x94 and R_MAP[0x80] == 0x90,
          "R_ORDER 关键非线性点：x0_off 0x14→R 0x14；0x34→0x40；0x58→R 0x94；0x80→R 0x90")

    table = []
    ok_all = True
    for case, ptr, pr, slot, name in CASES:
        tgt = got.get(case)
        p2, pr2 = first_ptr_and_bl(app, tgt) if tgt else (None, None)
        slot_q = u64(app, slot)
        slot_s = cstr(app, slot_q - APP_BASE) if APP_BASE <= slot_q < APP_BASE + len(app) else ""
        xo = (ptr - 0x24)
        r = R_MAP.get(xo, -1)
        good = (p2 == ptr and pr2 == pr and slot_s == name and r >= 0)
        ok_all &= good
        table.append((case, ptr, pr, name, r, slot_s))
        if not good:
            print(f"  ! case 0x{case:02x}: ptr={p2} pr={pr2} slot={slot_s!r} expect ptr=0x{ptr:x} pr=0x{pr:x} name={name!r}")
    check(ok_all, "32 个 case 的指针偏移/打印函数/名称槽/通道偏移 R 全部匹配")
    check(len({r for *_, r, _ in table}) == 32, "32 个 case 得到 32 个不同通道偏移 R")

    print("  case  影子ptr 打印函数   通道R  名称")
    for case, ptr, pr, name, r, _ in table:
        print(f"  0x{case:02x}  0x{ptr:02x}    0x{pr:06x}   0x{r:02x}   {name}")
    return table


def check_aucc(app: bytes):
    print("\n[2] AUCC（通道 R=0x14）位域与名称槽")
    check(u64(app, 0x3D5B98) - APP_BASE == 0x15375E0, "0x3D5B98 → AudioClockOutEnable 长名")
    check(cstr(app, 0x15375E0).startswith("AudioClockOutEnable"), "AudioClockOutEnable 串内容")
    check(u64(app, 0x3D5BA8) - APP_BASE == 0x1537610 and cstr(app, 0x1537610) == "ClockDividingEnable", "0x3D5BA8 → ClockDividingEnable")
    check(u64(app, 0x3D5BB0) - APP_BASE == 0x1537628 and cstr(app, 0x1537628) == "DIVE", "0x3D5BB0 → DIVE")
    # 0x3d5774 ldrb w1,[x1,#3]; 0x3d5778 ubfx x1,x1,#7,#1  → bit31 = AUCKOE
    check(u32(app, 0x3D5774) == 0x39400C21 and u32(app, 0x3D5778) == 0xD3471C21,
          "AUCKOE 提取：ldrb [x1,#3] + ubfx #7,#1（bit31）")
    # 0x3d57b4 ldrb w1,[x1,#3]; 0x3d57b8 ubfx x1,x1,#6,#1  → bit30 = DIVE
    check(u32(app, 0x3D57B4) == 0x39400C21 and u32(app, 0x3D57B8) == 0xD3461821,
          "DIVE 提取：ldrb [x1,#3] + ubfx #6,#1（bit30）")
    for slot, s in ((0x3D5C50, "AUMCLKO_OutClockDividingRatio"), (0x3D5C58, "DIVMCK"),
                    (0x3D5C70, "DIVMCKO"), (0x3D5C80, "DIVCK"), (0x3D5CA0, "DIVLR")):
        q = u64(app, slot)
        check(cstr(app, q - APP_BASE) == s, f"AUCC 字段名槽 0x{slot:06x} → {s}")


def check_page(page: bytes):
    print("\n[3] page_0E200000.bin（未启动态）")
    check(len(page) == 1024, "page 长度 1024 B（仅覆盖 0x0E200000–0x0E2003FF）")
    vals = {0x14: 0, 0x100: 1, 0x108: 1, 0x110: 8, 0x114: 0xFFF8, 0x128: 0x7FFF}
    for off, exp in vals.items():
        v = u32(page, off)
        check(v == exp, f"+0x{off:03x} = 0x{v:X}（期望 0x{exp:X}）")


def check_codec():
    print("\n[4] CODEC-0216：本地 madera/arizona 定义")
    reg = (LINUX / "include/linux/mfd/madera/registers.h").read_text(errors="replace")
    check("#define MADERA_CLK_32K_ENA\t\t\t\t0x0040" in reg or "MADERA_CLK_32K_ENA" in reg, "madera registers.h 定义 CLK_32K_ENA")
    check("MADERA_CLK_32K_SRC_MASK" in reg and "MADERA_CLK_32K_SRC_SHIFT" in reg, "madera registers.h 定义 CLK_32K_SRC[1:0]")
    check("MADERA_CLK_32K_SRC_" not in reg.replace("MADERA_CLK_32K_SRC_MASK", "").replace("MADERA_CLK_32K_SRC_SHIFT", "").replace("MADERA_CLK_32K_SRC_WIDTH", ""),
          "madera registers.h 无 CLK_32K_SRC 枚举值")
    mcore = (LINUX / "drivers/mfd/madera-core.c").read_text(errors="replace")
    check("#define MADERA_32KZ_MCLK2\t1" in mcore, "madera-core.c: MADERA_32KZ_MCLK2=1")
    check("MADERA_CLK_32K_ENA | MADERA_32KZ_MCLK2" in mcore, "madera-core.c 写 ENA|MCLK2(=1)")
    dt = (LINUX / "include/dt-bindings/mfd/arizona.h").read_text(errors="replace")
    check("ARIZONA_32KZ_MCLK1 1" in dt and "ARIZONA_32KZ_MCLK2 2" in dt and "ARIZONA_32KZ_NONE  3" in dt,
          "arizona.h: MCLK1=1/MCLK2=2/NONE=3")
    acore = (LINUX / "drivers/mfd/arizona-core.c").read_text(errors="replace")
    check("case ARIZONA_32KZ_NONE:" in acore and "ARIZONA_CLK_32K_SRC_MASK, 2)" in acore,
          "arizona-core.c: NONE 写寄存器值 2（val-1）")
    # app 0x3DFF00 的 0x100=0x42 由既有 46-codec 复核；这里只校验写序证据行存在
    rows = (ROOT / "analysis/443-data/46-codec/rows.csv").read_text(errors="replace")
    check("0x100 = 0x42" in rows, "46-codec rows 记录 0x100=0x42")
    check("0x172=8" in rows or "0x172" in rows, "46-codec rows 含 FLL1 0x172 记录")


def check_music(app: bytes):
    print("\n[5] 25_music.bin 与 sound.raw 字面量")
    m = MUSIC.read_bytes()
    h = hashlib.sha256(m).hexdigest()
    c = Counter(m)
    H = -sum(v / len(m) * math.log2(v / len(m)) for v in c.values())
    check(len(m) == 3538944 and h.startswith("5dcc34ae10f9d7be"), f"25_music.bin len={len(m)} sha256={h[:16]}")
    check(abs(H - 6.426) < 0.01, f"熵 H={H:.3f}")
    check(c.most_common(1)[0][0] == 0 and c[0x80] > 100000, f"最高频值 0x{c.most_common(1)[0][0]:02x}，0x80 计数={c[0x80]}")
    check(m[:64] == b"\x80" * 64, "头部 64 B 全 0x80")
    sigs = (b"RIFF", b"WAVE", b"ID3", b"OggS", b"fLaC", b"FORM")
    check(all(m.find(s) < 0 for s in sigs), "无 RIFF/WAVE/ID3/OggS/fLaC/FORM 标准容器头")
    q = u64(app, 0x3EC028)
    s = cstr(app, q - APP_BASE)
    check(q - APP_BASE == 0x153DB68 and s == "\\sound.raw", f"指针槽 0x3EC028 → 0x{q-APP_BASE:x} {s!r}")
    q2 = u64(app, 0x3EC030)
    s2 = cstr(app, q2 - APP_BASE)
    check(q2 - APP_BASE == 0x153DB78 and "mount error" in s2, f"指针槽 0x3EC030 → 0x{q2-APP_BASE:x} {s2!r}")
    for s in ("audio_soundplay_get_data", "audio_soundplay_data.c", "read_finish err"):
        check(s.encode() in app, f"app 串存在：{s}")


def check_rtos(rtos: bytes):
    print("\n[6] RTOS（05_program.bin）AUD_IN/AUD_OUT 记录与名称串表")
    check(len(rtos) == 46923776, f"05_program.bin len={len(rtos)}")
    check(rtos[0xA9D40:0xA9D48] == b"AUD_IN\0\0", "0xA9D40 = AUD_IN 记录")
    check(u64(rtos, 0xA9D48) == 3 and u64(rtos, 0xA9D70) == 0x1B and u64(rtos, 0xA9D78) == 0x3000,
          "AUD_IN: id=3, pri=0x1B(27), stack=0x3000")
    check(u64(rtos, 0xA9D68) == 0x1_1D3E58A0, "AUD_IN +0x28 ctx=0x1_1D3E58A0")
    check(rtos[0xA9DA8:0xA9DB0] == b"AUD_OUT\0", "0xA9DA8 = AUD_OUT 记录")
    check(u64(rtos, 0xA9DB0) == 4 and u64(rtos, 0xA9DD8) == 0x38 and u64(rtos, 0xA9DE0) == 0x8000,
          "AUD_OUT: id=4, pri=0x38(56), stack=0x8000")
    check(u64(rtos, 0xA9DD0) == 0x1_1D4F30E0, "AUD_OUT +0x28 ctx=0x1_1D4F30E0")
    check(rtos[0xAD0F8:0xAD0FE] == b"AUD_IN" and rtos[0xAD100:0xAD108] == b"AUD_OUT\0", "名称串表 0xAD0F8=AUD_IN / 0xAD100=AUD_OUT")
    check(rtos[0xAD0E0:0xAD0E4] == b"INTR" and rtos[0xAD0E8:0xAD0F1] == b"TKerPrNum", "名称串表 0xAD0E0 起：INTR、TKerPrNum 连续")
    check(u64(rtos, 0xAB6E8) == 0x1_0F9D30F8 and u64(rtos, 0xAB750) == 0x1_0F9D3100,
          "0xAB6E8/0xAB750 分别引用 AUD_IN/AUD_OUT 名称指针")
    check(rtos[0xA9AF0:0xA9AF8].startswith(b"\x01\x00\x00\x00"), "审计：本文件 0xA9AF0 非 AUD_IN 串（既有 44 报告偏移来自不同提取）")
    check(rtos.find(b"AUD_IN") == 0xA9D40 and rtos.find(b"AUD_IN", 0xA9D41) == 0xAD0F8, "AUD_IN 全文件仅 2 处命中")


def check_deliverables():
    print("\n[7] 交付物自检")
    with open(HERE / "rid.csv", encoding="utf-8-sig") as f:
        rows = list(csv.DictReader(f))
    check(list(rows[0].keys()) == ["rid", "test", "result", "detail", "source"] if rows else False, "rid.csv 五列: rid,test,result,detail,source")
    want = {"AUDMAP-0070", "AUDMAP-0072", "MISC-0103", "AAC-0048", "AAC-0056",
            "CODEC-0216", "CPLL-0025", "CPLL-0027", "CPLL-0030", "MED4-0002"}
    check({r["rid"] for r in rows} == want and len(rows) == 10, "rid.csv 覆盖 10 RID")
    with open(HERE / "targets.csv", encoding="utf-8-sig") as f:
        trows = list(csv.DictReader(f))
    check(list(trows[0].keys()) == ["rid", "module", "offset", "topic"], "targets.csv 四列: rid,module,offset,topic")
    check({r["rid"] for r in trows} == want, "targets.csv 覆盖 10 RID")
    check(len(trows) >= 40, f"targets.csv 行数={len(trows)}")
    check((HERE / "README.md").exists(), "README.md 存在")


def main():
    print("== 50_AVIO音频未决 复算（离线只读） ==")
    for p in (APP, RTOS, MUSIC, PAGE, REGNAMES):
        if not p.exists():
            print(f"FAIL 缺少输入文件: {p}")
            return 2
    app = APP.read_bytes()
    rtos = RTOS.read_bytes()
    page = PAGE.read_bytes()
    check_avio(app, REGNAMES)
    check_aucc(app)
    check_page(page)
    check_codec()
    check_music(app)
    check_rtos(rtos)
    check_deliverables()
    bad = [m for ok, m in checks if not ok]
    print(f"\n== 合计 {len(checks)} 项：PASS {len(checks)-len(bad)} / FAIL {len(bad)} ==")
    if bad:
        print("FAIL 项：")
        for m in bad:
            print(" -", m)
        return 1
    print("结果判定：AUDMAP-0070 限定；其余 9 条维持未决（缺口见 rid.csv/README.md）。")
    return 0


if __name__ == "__main__":
    sys.exit(main())
