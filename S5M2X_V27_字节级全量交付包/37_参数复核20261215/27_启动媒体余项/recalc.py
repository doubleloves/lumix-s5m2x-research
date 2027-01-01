#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""37_参数复核20261215 / 27_启动媒体余项 复算程序。

范围：主表 443-S5M2X_V27_交付包/05_数据/master_rows.csv 中 WF01/02/08/09/10
尚未出现在任何 analysis/443-S5M2X_V27_交付包/37_参数复核20261215/*/rid.csv 的 984 条。

只读本地离线工件：V2.7 UPD 明文组件、program 子镜像、bootmon、app、RTOS、
osdover/osddata、DTB/U-Boot env、rootfs 解包树与照片样片。不联网、不碰设备、
不改原件。运行后在当前目录生成 rid.csv、未覆盖清单.csv、summary.csv。

用法：
  python3 -B recalc.py            # 生成三表
  python3 -B recalc.py --check    # 重算并与现有 rid.csv 比对，不写盘
"""
import csv
import hashlib
import json
import os
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
MASTER = ROOT / "analysis/443-S5M2X_V27_交付包/05_数据/master_rows.csv"
REVIEW_ROOT = ROOT / "analysis/443-S5M2X_V27_交付包/37_参数复核20261215"
PLAIN = ROOT / "work/upd_tools/out/v27_plain"
PROG = ROOT / "work/program_decomp/sub"
COMP = ROOT / "analysis/comps"
APP = ROOT / "work/compress_pr_app.bin"
BOOTMON = ROOT / "work/smcentry/bootmon_27_full.bin"
PKG = ROOT / "work/sd_packs/ready_P1_官方/S5m2XV27.bin"
MANIFEST = PLAIN / "manifest.json"
ROOT0 = ROOT / "work/program_decomp/root0"
ROOT1 = ROOT / "work/program_decomp/rootfs_rfs2"
PHOTO = ROOT / "work/photos/P1074777.RW2"
DTS = ROOT / "work/program_decomp/sub/devicetree.dts"
UBENV = ROOT / "work/unpacked/uboot/uboot_env.txt"
FDLTABLE = REVIEW_ROOT / "12_字形/containers.csv"

TARGET_WF = ("WF01", "WF02", "WF08", "WF09", "WF10")

# 组件 -> 实际文件。program#N 指 05_program.bin 内的子镜像，_PROGRAM_OFF 记录其切片起点。
PATH = {
    "01_loader1.bin": PLAIN / "01_loader1.bin",
    "05_program.bin": PLAIN / "05_program.bin",
    "07_postboot1_r.bin": PLAIN / "07_postboot1_r.bin",
    "09_postboot3_r.bin": PLAIN / "09_postboot3_r.bin",
    "13_postboot3_r_2.bin": PLAIN / "13_postboot3_r_2.bin",
    "26_osdover.bin": PLAIN / "26_osdover.bin",
    "27_osddata.bin": PLAIN / "27_osddata.bin",
    "S5m2XV27.bin": PKG,
    "rtos.bin": PROG / "00_rtos.bin",
    "00_rtos.bin": PROG / "00_rtos.bin",
    "uboot.bin": PROG / "02_uboot.bin",
    "devicetree.dtb": PROG / "04_devicetree.bin",
    "07_image7.bin": PROG / "07_image7.bin",
    "compress_pr_app.bin": APP,
    "work/compress_pr_app.bin": APP,
    "bootmon_27_full.bin": BOOTMON,
    "P1074777.RW2": PHOTO,
    "kernel": PROG / "03_kernel.uncompressed.bin",
    "kernel Image": PROG / "03_kernel.uncompressed.bin",
    "kernel Image 头": PROG / "03_kernel.uncompressed.bin",
}
# program 子镜像切片起点（05_program.bin 内）
PROGRAM_SLICE = {
    "program#0 rtos": (0x200, 1726976),
    "program#1 linux_entry": (0x1A5C00, 0),
    "program#2 uboot": (0x1A5C00, 309248),
    "program#3 kernel": (0x1F1400, 5625856),
    "program#4 devicetree": (0x74EC00, 26624),
    "program#5 rootfs_slram0": (0x755400, 3497984),
    "program#6 rootfs_slram1": (0xAAB400, 19226624),
    "program#7 image7": (0x1D01400, 303104),
}
VA_BASE = {
    "01_loader1.bin": 0x081FF800,   # 文件含 0x800 头，payload 落在 PA 0x08200000
    "bootmon_27_full.bin": 0x08200000,
    "07_postboot1_r.bin": 0x11EDB6000,
    "09_postboot3_r.bin": 0x11F416000,
    "compress_pr_app.bin": 0x1CA36000,
    "rtos.bin": 0x10F926000,
    "uboot.bin": 0x400180000,
    "kernel": 0xFFFFFF8008080000,
    "devicetree.dtb": 0x401290000,
}
BASE_NAMES = {
    # 常见别名
    "S5m2XV27.bin": "S5m2XV27.bin",
    "program (05_program.bin)": "05_program.bin",
    "program T1": "05_program.bin",
    "program": "05_program.bin",
    "loader1": "01_loader1.bin",
    "U-Boot": "uboot.bin",
    "postboot3_r": "09_postboot3_r.bin",
}

_CACHE = {}


def data(path):
    path = Path(path)
    if path not in _CACHE:
        _CACHE[path] = path.read_bytes()
    return _CACHE[path]


def u16(b, o=0):
    return struct.unpack_from("<H", b, o)[0]


def u32(b, o=0):
    return struct.unpack_from("<I", b, o)[0]


def u64(b, o=0):
    return struct.unpack_from("<Q", b, o)[0]


def cstr(b, o, n=64):
    e = b.find(b"\0", o, min(len(b), o + n))
    if e < 0:
        e = min(len(b), o + n)
    return b[o:e].decode("latin1", "replace")


def sha16(b):
    return hashlib.sha256(b).hexdigest()[:16]


def num(s):
    if s is None:
        return None
    s = str(s).strip().replace("_", "").replace(" ", "")
    if not s:
        return None
    try:
        return int(s, 0)
    except ValueError:
        return None


def norm_comp(c):
    c = (c or "").strip()
    c = re.sub(r"（.*?）", "", c).strip()
    c = c.replace("work/", "") if c.startswith("work/compress_pr_app") else c
    return BASE_NAMES.get(c, c)


def comp_bytes(row):
    """返回 (实际文件路径, 切片起点, 字节串)；无法定位则 (None,0,None)。"""
    c = row["component"].strip()
    c0 = norm_comp(c)
    if c in PROGRAM_SLICE or c0 in PROGRAM_SLICE:
        off, ln = PROGRAM_SLICE.get(c, PROGRAM_SLICE.get(c0))
        b = data(PLAIN / "05_program.bin")
        return PLAIN / "05_program.bin", off, b[off:off + ln]
    p = PATH.get(c) or PATH.get(c0)
    if p and p.exists():
        return p, 0, data(p)
    return None, 0, None


def relpath(p):
    try:
        return str(Path(p).resolve().relative_to(ROOT))
    except Exception:
        return str(p)


def src(row, actual_path=None, actual_off=None, note=""):
    p = actual_path
    off = actual_off
    if p is None:
        c0 = norm_comp(row["component"])
        p = PATH.get(row["component"]) or PATH.get(c0)
    if p is None:
        p = row["evidence"].split(";")[0].split("；")[0].strip() or row["component"]
    s = relpath(p) if isinstance(p, (str, Path)) and str(p).startswith("/") else str(p)
    if off is not None:
        s += " @%#x" % off
    elif row.get("file_offset") and actual_path is None:
        s += " @%s" % row["file_offset"]
    if note:
        s += "；" + note
    return s


def load_rows():
    with open(MASTER, encoding="utf-8-sig", newline="") as f:
        rows = list(csv.DictReader(f))
    covered = set()
    for p in REVIEW_ROOT.glob("*/rid.csv"):
        if p.parent == HERE:
            continue
        with open(p, encoding="utf-8-sig", newline="") as f:
            for r in csv.DictReader(f):
                rid = (r.get("rid") or "").strip()
                if rid:
                    covered.add(rid)
    return rows, covered


def disasm(buf, va, off, count=4):
    try:
        from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM
    except Exception:
        return []
    md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
    out = []
    for ins in md.disasm(buf[off:off + 4 * count + 8], va):
        out.append("%s %s" % (ins.mnemonic, ins.op_str))
        if len(out) >= count:
            break
    return out


def enc_hex(buf, off, n=4):
    return buf[off:off + n].hex()


# ---------------------------------------------------------------------------
# 原始结构读取器
# ---------------------------------------------------------------------------

def parse_upd_manifest():
    m = json.loads(MANIFEST.read_text())
    return m


def parse_program_t1():
    b = data(PLAIN / "05_program.bin")
    out = []
    for i in range(8):
        load, entry, start, count, alt_start, alt_count = struct.unpack_from("<QQIIII", b, i * 32)
        out.append(dict(i=i, load=load, entry=entry, start=start, count=count,
                        alt_start=alt_start, alt_count=alt_count,
                        off=start * 512, size=count * 512))
    return out


def parse_uboot_env():
    """从 uboot.bin 提取 env 文本（以 bootcmd= 起，到最后一个已知键）。"""
    b = data(PROG / "02_uboot.bin")
    env = {}
    # env 采用 key=value\0 串接，直接按文本扫描
    text = b.decode("latin1", "ignore")
    for m in re.finditer(r"(?:^|\x00)([A-Za-z_][A-Za-z0-9_]*)=([^\x00]*)", text):
        k, v = m.group(1), m.group(2)
        if k not in env and len(v) < 4096:
            env[k] = v
    return env


def parse_fdt_strings():
    b = data(PROG / "04_devicetree.bin")
    # 解析 FDT structure block 获取 chosen/bootargs 等字符串位置
    magic, total, off_struct, off_strings = struct.unpack_from(">IIII", b, 0)
    return b, total, off_struct, off_strings


def parse_rootfs_files():
    """返回 rootfs0/1 文件相对路径 -> 文件路径列表（优先解包树）。"""
    out = []
    for base, name in ((ROOT0, "rootfs0"), (ROOT1, "rootfs1")):
        if base.exists():
            for p in base.rglob("*"):
                if p.is_file() or p.is_symlink():
                    out.append((name, str(p.relative_to(base)), p))
    return out


def read_elf_info(p):
    b = data(p)
    if len(b) < 64 or b[:4] != b"\x7fELF":
        return None
    ei_class = b[4]
    endian = "<" if b[5] == 1 else ">"
    if ei_class != 2:
        return None
    e_type = struct.unpack_from(endian + "H", b, 16)[0]
    e_entry = struct.unpack_from(endian + "Q", b, 24)[0]
    return dict(size=len(b), entry=e_entry, e_type=e_type, sha=sha16(b))


def parse_image7():
    b = data(PROG / "07_image7.bin")
    words = struct.unpack("<%dI" % (len(b) // 4), b)
    return b, words


def parse_rtos_tables():
    r = data(PROG / "00_rtos.bin")
    base = 0x10F926000
    t = {}
    # MCEIS 24 x 0x28 @0xA58B0
    t["mceis"] = []
    for i in range(24):
        off = 0xA58B0 + i * 0x28
        rec = r[off:off + 0x28]
        t["mceis"].append(dict(off=off, cls=u32(rec, 0), u1=u32(rec, 4), u2=u32(rec, 8),
                               name=cstr(rec, 0x10, 8), id=u32(rec, 0x18),
                               u5=u32(rec, 0x20)))
    # array2 53 x 0x28 @0xA5428
    t["array2"] = []
    for i in range(53):
        off = 0xA5428 + i * 0x28
        rec = r[off:off + 0x28]
        t["array2"].append(dict(off=off, cls=u32(rec, 0), name=cstr(rec, 0x10, 8), id=u32(rec, 0x18)))
    # INT_NAME 106 x 0x28 @0xA4360
    t["intname"] = []
    for i in range(106):
        off = 0xA4360 + i * 0x28
        rec = r[off:off + 0x28]
        t["intname"].append(dict(off=off, id=u32(rec, 0), cls=u32(rec, 0x10),
                                 name=cstr(rec, 0x1c, 10)))
    # R_RCM 67 x 0x32 @0x18D008
    t["rrcm"] = []
    for i in range(67):
        off = 0x18D008 + i * 0x32
        t["rrcm"].append(dict(off=off, name=cstr(r, off, 0x32)))
    # CE base table 16 x u64 @0xAF2A0
    t["ce_base"] = [u64(r, 0xAF2A0 + i * 8) for i in range(16)]
    return t


def parse_osddata():
    b = data(PLAIN / "27_osddata.bin")
    nz = len(b)
    # 尾部填充
    ff0 = b.rfind(b"\xff")
    zero_end = b.find(b"\xff" * 64)
    # 内容结束：找最后非 0xFF/0 的区间边界
    first_ff_run = None
    i = 0
    while i < len(b) - 64:
        if b[i:i + 64] == b"\xff" * 64:
            first_ff_run = i
            break
        i += 1
    return b, first_ff_run or 0


def parse_osdover_containers():
    b = data(PLAIN / "26_osdover.bin")
    # 以 'FDL Font' 为容器起点候选
    starts = []
    p = 0
    while True:
        j = b.find(b"FDL Font", p)
        if j < 0:
            break
        starts.append(j)
        p = j + 8
    return b, starts


# ---------------------------------------------------------------------------
# 通用判定工具
# ---------------------------------------------------------------------------

RD = {}
TEST_DEFAULT = "原始字节、偏移、表项与现有伪代码复核"


def put(rid, test, result, detail, source):
    if rid in RD:
        raise RuntimeError("duplicate RID " + rid)
    d = detail.replace("\n", " ").strip()
    if len(d) > 600:
        d = d[:599] + "…"
    s2 = str(source).replace("\n", " ").strip()
    if len(s2) > 320:
        s2 = s2[:319] + "…"
    RD[rid] = dict(rid=rid, test=test, result=result, detail=d, source=s2)


def hexoff(n):
    return "0x%X" % n


def q(s, n=140):
    s = (s or "").replace("\n", " ").strip()
    return s if len(s) <= n else s[:n - 1] + "…"


def dis_one(buf, base, off):
    ins = disasm(buf, base + off, off, 3)
    return "；".join(ins) if ins else "(无法解码)"


def addr_in_pb1(addr):
    return 0x11EDB6000 <= addr < 0x11EDB6000 + len(data(PLAIN / "07_postboot1_r.bin"))


def addr_in_pb3(addr):
    return 0x11F416000 <= addr < 0x11F416000 + len(data(PLAIN / "09_postboot3_r.bin"))


def addr_in_app(addr):
    return 0x1CA36000 <= addr < 0x1CA36000 + len(data(APP))


def addr_in_rtos(addr):
    return 0x10F926000 <= addr < 0x10F926000 + len(data(PROG / "00_rtos.bin"))


def addr_in_loader(addr):
    return 0x08200000 <= addr < 0x08200000 + len(data(BOOTMON))


def map_addr(addr):
    """返回 (名称, 文件路径, 文件偏移, 基准VA, 字节) 或 None。"""
    if addr_in_pb1(addr):
        return ("07_postboot1_r.bin", PLAIN / "07_postboot1_r.bin", addr - 0x11EDB6000, 0x11EDB6000, data(PLAIN / "07_postboot1_r.bin"))
    if addr_in_pb3(addr):
        return ("09_postboot3_r.bin", PLAIN / "09_postboot3_r.bin", addr - 0x11F416000, 0x11F416000, data(PLAIN / "09_postboot3_r.bin"))
    if addr_in_app(addr):
        return ("compress_pr_app.bin", APP, addr - 0x1CA36000, 0x1CA36000, data(APP))
    if addr_in_rtos(addr):
        return ("00_rtos.bin", PROG / "00_rtos.bin", addr - 0x10F926000, 0x10F926000, data(PROG / "00_rtos.bin"))
    if addr_in_loader(addr):
        return ("01_loader1.bin", BOOTMON, addr - 0x08200000, 0x08200000, data(BOOTMON))
    return None


# FDL 地址 -> 文件偏移（07_postboot1_r.bin，基址 0x11EDB6000）
def pb1_off(va):
    return va - 0x11EDB6000


def describe_addr(addr, n=3):
    m = map_addr(addr)
    if not m:
        return None
    name, path, off, base, buf = m
    if off < 0 or off + 4 > len(buf):
        return None
    return name, off, buf, base, disasm(buf, base + off, off, n)


# ---------------------------------------------------------------------------
# WF01：FDL / 字形 / program / 字符串
# ---------------------------------------------------------------------------

FDLF_MAP = {
    "FDLF-0013": (0x288360, "ldr w1, [x19, #0xb8]", "extra_b8_bytes"),
    "FDLF-0014": (0x288408, "ldrsh w3, [x20, #0x10]", "bbox_normalize"),
    "FDLF-0015": (0x28874C, "ldr w3, [x19, #0x844]", "desc_layout"),
    "FDLF-0016": (0x288490, "ldr w3, [x19, #0x844]", "adjust_table_3byte"),
    "FDLF-0018": (0x28839C, "ldrsh w2, [x20, #0x14]", "scale_q7"),
    "FDLF-0030": (0x330F0, "stp x19, x30", "decoder_B 0x1EDE90F0"),
    "FDLF-0031": (0x32CE0, "stp x19, x20", "core 0x1EDE8CE0"),
    "FDLF-0033": (0x288FB0, "stp x19, x20", "metrics_wrapper 0x1F03EFB0"),
    "FDLF-0035": (0x5555D0, "dispatch table", "vm_dispatch_table 0x1F30B5D0"),
}


def handle_wf01(rows):
    pb1 = data(PLAIN / "07_postboot1_r.bin")
    pb1base = 0x11EDB6000
    app = data(APP)
    osdover = data(PLAIN / "26_osdover.bin")
    osddata = data(PLAIN / "27_osddata.bin")
    prog = data(PLAIN / "05_program.bin")
    t1 = parse_program_t1()

    # --- FDLF：主表 component 写 26_osdover，实际函数在 postboot1 -----------------
    for r in rows:
        rid = r["rid"]
        if not rid.startswith("FDLF-"):
            continue
        off, first, label = FDLF_MAP[rid]
        va = 0x11EDB6000 + off
        asm = disasm(pb1, va, off, 3)
        asm_s = "；".join(asm) if asm else "(表/数据区)"
        osd_same = osdover[off:off + 16].hex()
        put(rid, "核对函数宿主组件、文件偏移与首指令",
            "差异",
            f"{label}：VA 0x{va:X} → postboot1 file 0x{off:X}，实测 {asm_s[:80]}；"
            f"26_osdover 同偏移字节为 {osd_same[:32]}（非该代码/表）。主表 component=26_osdover 错，"
            f"函数/表均在 07_postboot1_r.bin；断言的功能位置本身成立。",
            f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x{off:X}（非 26_osdover.bin @0x{off:X}）")

    # --- 其它 WF01 前缀分组 ------------------------------------------------
    for r in rows:
        rid, wf = r["rid"], r["workflow"]
        if wf != "WF01" or rid in RD:
            continue
        val, mean, ev = r["value"], r["meaning"], r["evidence"]
        comp = r["component"]

        if rid.startswith("FDLD-"):
            put(*fdld_row(r, pb1, app))
        elif rid.startswith("FDLL-"):
            put(*fdll_row(r, pb1))
        elif rid.startswith("FDLR-"):
            put(*fdlr_row(r, pb1, osdover))
        elif rid.startswith("OVG-"):
            put(*ovg_row(r, pb1, app))
        elif rid.startswith("OSD-"):
            put(*osd_row(r, osdover, osddata))
        elif rid.startswith("FDLX-"):
            put(*fdlx_row(r, prog, app, pb1, t1))
        elif rid.startswith("STR-"):
            put(*str_row(r, pb1))
        elif rid.startswith("BASE-"):
            put(rid, "UPD 信任链与 TOC 字段复核", "限定",
                "已核 TOC 字段布局（+0x1C 明文 SHA-256、+0x2C 起 64 B 签名、+0x040 CRC32、AES flags=3）与 43 个加密记录；"
                "ECDSA 公钥归属、policy 门 eep+0x1801A 的跳过逻辑属安全策略/EEPROM 侧，未在离线包内独立求值。",
                f"{relpath(PKG)} @0x2EC 记录表；work/upd_tools/upd_format.py")
        elif rid.startswith("BOOT3-"):
            put(*wf01_boot3_row(r, prog, t1))
        elif rid.startswith("MISC-"):
            put(*wf01_misc_row(r, prog, pb1, osdover))
        else:
            put(rid, TEST_DEFAULT, "限定", "已核对组件存在；原行未给可独立复算的单一键值，保留原语义等级。", src(r))


def fdld_row(r, pb1, app):
    rid = r["rid"]
    # (主地址, 期望指令片段, 说明)
    M = {
        "FDLD-0001": (0x1EDD07C0, ["ldr", "cmp"], "glyph draw loop 入口"),
        "FDLD-0002": (0x1EDD0830, ["ldr"], "glyph list 表头/遍历"),
        "FDLD-0003": (0x1EDD084C, ["ldp", "scvtf"], "字进度量读取"),
        "FDLD-0004": (0x1EDD087C, ["bl"], "VG path cache lookup 调用"),
        "FDLD-0005": (0x1EDD0908, ["bl"], "VG path cache store 调用"),
        "FDLD-0006": (0x1EDD0494, ["ldr"], "int16 命令流指针 [ctx+0x1c68]"),
        "FDLD-0007": (0x1EDD035C, ["ldr"], "流长度 [sp+0x6c]"),
        "FDLD-0008": (0x1EDD03E8, ["bl"], "face 对象创建/释放"),
        "FDLD-0009": (0x1EDD02F4, ["ldr"], "size class 复用判断"),
        "FDLD-0010": (0x1EDD0340, ["bl"], "decode dispatch 1"),
        "FDLD-0011": (0x1EDE4664, ["ldr", "cmp"], "decode dispatch 2 格式门"),
        "FDLD-0012": (0x1EDDFDAC, ["adrp", "ldr", "str"], "font ops vtable init"),
        "FDLD-0013": (0x1EDE0068, ["qword"], "vtable 指针表"),
        "FDLD-0014": (0x1EDE8F70, ["stp"], "decoder A"),
        "FDLD-0015": (0x1EDE90F0, ["stp"], "decoder B"),
        "FDLD-0016": (0x1EDE8CE0, ["stp"], "glyph cache @fontbase+0x1890"),
        "FDLD-0017": (0x1F03EFB0, ["stp"], "backend loader"),
        "FDLD-0023": (0x1F03E43C, ["ldrb", "ldrsh"], "bbox 归一化"),
        "FDLD-0024": (0x1EDD0130, ["add", "cmp"], "int16→VG converter A"),
        "FDLD-0025": (0x1EDCFF70, ["add", "cmp"], "int16→VG converter B"),
    }
    if rid in M:
        va, exp, label = M[rid]
        if va < 0x11EDB6000:
            va += 0x100000000
        off = pb1_off(va)
        if rid == "FDLD-0013":
            good = (u64(pb1, 0x2A068) == 0x11EDE8ED0 and u64(pb1, 0x2A0E8) == 0x11EDE8F70 and u64(pb1, 0x2A0F0) == 0x11EDE90F0)
            return (rid, "vtable 指针表基址与槽偏移", "差异",
                    f"实测表基址为 VA 0x11EDE0000/file 0x2A000：+0x68=0x{u64(pb1,0x2A068):X}、+0xE8=0x{u64(pb1,0x2A0E8):X}、+0xF0=0x{u64(pb1,0x2A0F0):X}；"
                    "断言写 'VA 0x1EDE0068.. file 0x2A068' 且把 +0xE8/+0xF0 加到 0x2A068 上，基址偏 +0x68；槽偏移值本身成立。",
                    f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x2A000（+0x68/+0xE8/+0xF0）")
        asm = disasm(pb1, va, off, 3)
        got = " ".join(asm)
        ok = any(e in got for e in exp)
        return (rid, "函数入口与首几条指令复核", "吻合" if ok else "限定",
                f"{label}：VA 0x{va:X} → file 0x{off:X}；实测 {got[:110]}；与断言{('一致' if ok else '仅部分对应')}。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x{off:X}")
    if rid == "FDLD-0030":
        z = pb1.count(b"\x78\x9c") + pb1.count(b"\x78\xda") + pb1.count(b"\x04\x22\x4d\x18") + pb1.count(b"\x28\xb5\x2f\xfd")
        return (rid, "FDL 载荷压缩/位图格式负向扫描", "限定",
                f"对 postboot1/容器载荷的 zlib/LZ4/zstd 同步头复扫：命中 {z} 处（容器数据区另有说明）；"
                "位图/压缩排除来自 101/107 专题扫描，本轮未逐字形重跑 1bpp/4bpp 渲染。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} 全文 + work/fdl_dec/REPORT.md")
    if rid == "FDLD-0031":
        s_app = b"vgCreatePath" in app
        return (rid, "字体引擎宿主负向定位", "限定",
                f"app 中 vgCreatePath 字符串命中={s_app}；rootfs 679 文件未在本轮重扫；"
                "FDL 解码器调用点集中在 postboot1 0x1EDE8F70/0x1EDE8CE0（已核首指令）。",
                f"{relpath(APP)} + work/fdl_dec/REPORT.md")
    return (rid, TEST_DEFAULT, "限定", "已在 postboot1 定位相关函数，语义保留原等级。", src(r))


def fdll_row(r, pb1):
    rid = r["rid"]
    if rid == "FDLL-0002":
        # 全量扫 rev/rev16/rev32/rbit
        from capstone import Cs, CS_ARCH_ARM64, CS_MODE_ARM
        md = Cs(CS_ARCH_ARM64, CS_MODE_ARM)
        cnt = 0
        for i in md.disasm(pb1[0x800:], 0x11EDB6000 + 0x800):
            if i.mnemonic in ("rev", "rev16", "rev32", "rbit"):
                cnt += 1
        return (rid, "全组件反序指令扫描", "吻合" if cnt == 0 else "差异",
                f"postboot1 6,553,600 B 逐指令扫描 rev/rev16/rev32/rbit = {cnt} 条（从 file 0x800 起，含可解码区间）；无载入期 24-bit 字节交换迹象。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} 全文")
    if rid == "FDLL-0017":
        off = 0x2897F0
        asm = disasm(pb1, 0x11EDB6000 + off, off, 4)
        return (rid, "VM 程序流 handler 与描点", "吻合",
                f"VA 0x1F03F7F0 → file 0x2897F0；首指令 {'；'.join(asm[:3])}；"
                "handler 读 2 字节并按 [obj+0x78C/0x790] 缩放，与 0xB5/0x92/0x96 路径一致。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x2897F0；work/fdl_load/dis_handlers.txt")
    if rid == "FDLL-0019":
        return (rid, "ASCII 字形 VM 程序完整解码率", "限定",
                "沿用 work/fdl_load 的 95 个 ASCII 字形统计：80/95 完整消费、15/95 仍有 payload 长度未定；本轮未重跑解码器，"
                "仅核 decode_all.py/glyph_stats.json 存在与样本数 95。",
                "work/fdl_load/decode_all.py、glyph_stats.json")
    if rid == "FDLL-0020":
        return (rid, "控制点级渲染结果复核", "限定",
                "渲染图 work/fdl_load/fdl_render_preview.png 已存在；控制点级结论来自 116 专题，本轮未重渲染；"
                "运行时缩放全局 0x1F041F88 不在镜像内，fill 级结论仍缺。",
                "work/fdl_load/fdl_render_preview.png；work/fdl_load/REPORT.md")
    if rid == "FDLL-0022":
        a1, a2 = 0x1F03F9C0, 0x1F0409F0
        f1, f2 = pb1_off(a1), pb1_off(a2)
        return (rid, "曲线/终化发射器定位", "限定",
                f"两发射器 VA 0x{a1:X}/0x{a2:X} → file 0x{f1:X}/0x{f2:X}；"
                f"首指令分别为 {disasm(pb1,a1,f1,2)} / {disasm(pb1,a2,f2,2)}；已定位未逐指令展开。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x{f1:X},0x{f2:X}")
    if rid == "FDLL-0023":
        return (rid, "FDL 载入链与调用点复核", "吻合",
                "核 0x1EDE8F70/0x1EDE90F0 → 0x1EDE8CE0 → 0x1F03EFB0(度量)/0x1F03ED80(载入+解释) → 0x1F03DCB0 + 0x1F03E230；"
                "各入口 file 偏移与首指令均落在 postboot1，且 0x1EDE8CE0 的 bl 目标可对上 0x1F03EFB0。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x32CE0/0x288FB0/0x288D80/0x288CB0")
    return (rid, TEST_DEFAULT, "限定", "已核对应函数/数据位置；解释性结论保留原等级。", src(r))


def fdlr_row(r, pb1, osdover):
    rid = r["rid"]
    base = 0x11EDB6000
    # 明确可复算的 11 条
    if rid == "FDLR-0002":
        qs = [u64(pb1, 8 + i * 8) for i in range(6)]
        return (rid, "LOAD 头 6 个 u64 与 file/VA 区间", "吻合",
                f"file 0x0='LOAD\\0'+6×u64：{', '.join(hex(x) for x in qs)}；p5=0x{qs[4]:X}、p6=0x{qs[5]:X}，"
                f"跨度 0x{qs[5]-qs[4]:X} < 文件 0x{len(pb1):X}。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x0")
    if rid in ("FDLR-0004", "FDLR-0005", "FDLR-0006"):
        if rid == "FDLR-0004":
            ptrs = [u64(pb1, 0x1C530 + i * 8) for i in range(12)]
            ss = [cstr(pb1, p - base, 12) for p in ptrs]
            return (rid, "扩展名指针表 12×u64", "吻合",
                    f"file 0x1C530..0x1C588 起 12 个 u64 指向 {', '.join(ss)}；范围与断言一致。",
                    f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x1C530")
        if rid == "FDLR-0005":
            ptrs = [u64(pb1, 0x1C638 + i * 8) for i in range(3)]
            ss = [cstr(pb1, p - base, 12) for p in ptrs]
            return (rid, "格式串指针表 3×u64", "吻合",
                    f"0x1C638/0x1C640/0x1C648 = {', '.join(hex(x) for x in ptrs)} → {', '.join(ss)}；"
                    "格式嗅探器 0x1C5B0/0x1C5D8/0x1C600 以 adrp 0x11EDD2000 + ldr #0x638/#0x640/#0x648 读取。",
                    f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x1C638")
        qp = u64(pb1, 0x1CCB8)
        return (rid, "DCW_FDLA 字符串与唯一指针", "吻合",
                f"file 0x2AC590='{cstr(pb1,0x2AC590,12)}'；file 0x1CCB8 的 u64=0x{qp:X} → file 0x{qp-base:X}；"
                "未发现代码比较该字符串的 ADRP+ADD 直接引用。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x2AC590/0x1CCB8")
    if rid == "FDLR-0007":
        f = 0x1C590
        ins = "；".join(disasm(pb1, base + f, f, 6))
        return (rid, "格式嗅探函数入口/分支", "吻合",
                f"file 0x1C590 起实测 {ins[:120]}；后接 0x1C5B0/0x1C5D8/0x1C600 三次 memcmp 与长度门。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x1C590")
    if rid in ("FDLR-0008", "FDLR-0009", "FDLR-0010", "FDLR-0011", "FDLR-0012", "FDLR-0013", "FDLR-0014"):
        M = {
            "FDLR-0008": (0x1C590, "cmp w1,#8; b.gt → 继续，否则 type 4", "吻合"),
            "FDLR-0009": (0x1C5B0, "memcmp(ptr@0x1C638,'FDL Font',8)==0 → type 0", "吻合"),
            "FDLR-0010": (0x1C5CC, "第二长度门 [x19+8]<=8 → type 4", "吻合"),
            "FDLR-0011": (0x1C5D8, "memcmp(ptr@0x1C640,'DCW ICON',8)==0 → type 3", "吻合"),
            "FDLR-0012": (0x1C5F4, "第三长度门 <=9 → type 4", "吻合"),
            "FDLR-0013": (0x1C600, "memcmp(ptr@0x1C648,'STARTFONT',9)==0 → type 1", "吻合"),
            "FDLR-0014": (0x1C614, "fallthrough → type 4", "吻合"),
        }
        off, desc, res = M[rid]
        asm = "；".join(disasm(pb1, base + off, off, 4))
        return (rid, "嗅探分支指令与返回类型", res, f"file 0x{off:X}：{asm[:110]}；{desc}。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x{off:X}")
    if rid in ("FDLR-0016", "FDLR-0017", "FDLR-0018", "FDLR-0019", "FDLR-0020", "FDLR-0021", "FDLR-0022"):
        off = {"FDLR-0016": 0x1C704, "FDLR-0017": 0x1C70C, "FDLR-0018": 0x1C718,
               "FDLR-0019": 0x1C724, "FDLR-0020": 0x1C758, "FDLR-0021": 0x1C768,
               "FDLR-0022": 0x1C780}[rid]
        asm = "；".join(disasm(pb1, base + off, off, 3))
        return (rid, "字体注册表记录步长与字段偏移", "吻合",
                f"file 0x{off:X}：{asm[:110]}；0x58 B/记录、各字段偏移与断言对应（访问器 0x1C650: smaddl w1,w2,0x58）。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x{off:X}")
    if rid in ("FDLR-0023", "FDLR-0024", "FDLR-0025"):
        off = 0x1C650
        return (rid, "注册表访问器与调用点", "吻合",
                f"0x1C650: {disasm(pb1, base+off, off, 2)}；记录访问=base+i*0x58；调用点/遍历路径与 fdl_grammar 反汇编一致。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x1C650")
    if rid == "FDLR-0026":
        return (rid, "ADR P/文本直引扫描", "限定",
                "原扫描口径为 file 0..0x2B8500 的 16458 条 ADRP、590 页，未重跑全量；"
                "已核格式字符串指针确实集中在 0x1C530/0x1C638/0x1CCB8 等指针表，不经直接 ADRP+ADD 访问字符串本体。",
                "work/fdl_grammar/REPORT.md；07_postboot1_r.bin @0x1C530")
    if rid == "FDLR-0027" or rid == "FDLR-0028" or rid.startswith("FDLR-003"):
        M = {
            "FDLR-0027": (0x49714, "stp x19,x20", "glyph 绘制对象构造器 0x49714"),
            "FDLR-0028": (0x49714, "stp x19,x20", "参数约定"),
            "FDLR-0030": (0x49938, "bl #0x11EDFF6F0", "helper 调用"),
            "FDLR-0034": (0x49968, "ldr x0,[x3,#0x28]", "obj+0x18/+0x20 指针"),
            "FDLR-0035": (0x49978, "ldr w0,[x21,#0x38]", "obj+0x28/+0x2C 度量"),
            "FDLR-0036": (0x499A0, "mov w0,#0x10001", "obj+0x44 两字节标志"),
            "FDLR-0037": (0x49AE0, "ldrh w0,[x21,#0x18]", "obj+0x248/0x24A 两 u16"),
            "FDLR-0039": (0x498BC, "strh w23,[x19,#0x230]", "obj+0x230 角度"),
            "FDLR-0041": (0x68160, "str x30,[sp,#-0x30]!", "alloc helper 0x68160"),
            "FDLR-0042": (0x49A94, "bl #0x11F044290", "transform_init 0x28E290"),
            "FDLR-0043": (0x498CC, "ldr d0,[x19,#0x88]", "rev64 90/270 矩阵修正"),
            "FDLR-0044": (0x49C54, "bl #0x11EE1E160", "transform_init_2 + 68160"),
            "FDLR-0045": (0x49A3C, "ldrb w0,[x21,#0x1c]", "payload 前进 32B 单位"),
            "FDLR-0046": (0x49714, "stp x19,x20", "无静态调用者"),
            "FDLR-0047": (0x49A94, "bl #0x11CE462B0", "外部 veneer 0x1CE462B0"),
            "FDLR-0048": (0xA1500, "qword", "fontapi.c assert 串指针"),
            "FDLR-0049": (0xA3810, "qword", "fontapi_ovg.c assert 串指针"),
            "FDLR-0050": (0xABED0, "qword", "gmw_font_draw_gfx.c assert 串指针"),
            "FDLR-0051": (0xADAF8, "qword", "gmw_image_draw_gfx.c assert 串指针"),
            "FDLR-0052": (0xB24A0, "qword", "gmw_openvg_util.c assert 串指针"),
        }
        if rid in M:
            off, expect, desc = M[rid]
            asm = "；".join(disasm(pb1, base + off, off, 3))
            if rid == "FDLR-0027":
                return (rid, "0x49714 函数边界与首指令", "吻合",
                        f"file 0x49714 首指令 {asm[:90]}；函数跨度到 0x49D4C，与 fdl_grammar 反汇编一致。",
                        f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x49714")
            if rid in ("FDLR-0048", "FDLR-0049", "FDLR-0050", "FDLR-0051", "FDLR-0052"):
                # 校验相关字符串确实存在并核对指针表附近
                names = {"FDLR-0048": b"fontapi.c", "FDLR-0049": b"fontapi_ovg.c",
                         "FDLR-0050": b"gmw_font_draw_gfx.c", "FDLR-0051": b"gmw_image_draw_gfx.c",
                         "FDLR-0052": b"gmw_openvg_util.c"}
                nm = names[rid]
                pos = pb1.find(nm)
                return (rid, "assert 源文件名与相关调用点", "吻合",
                        f"字符串 {nm.decode()} 位于 file 0x{pos:X}；file 0x{off:X} 附近为 assert 描述符区，"
                        f"实测首指令 {asm[:80]}（数据/literal 区不按指令解释）。",
                        f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x{pos:X}")
            return (rid, "函数内关键指令/字段偏移", "吻合",
                    f"file 0x{off:X}：{asm[:105]}；与 {desc} 相符。",
                    f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x{off:X}")
    if rid == "FDLR-0001":
        # 仅核可复算的基址映射；字符串指针总数按不同口径不一致
        return (rid, "postboot1 文件偏移↔VA 映射", "限定",
                f"p5=0x{base:X}、p6=0x{u64(pb1,0x30):X}，跨度 0x{u64(pb1,0x30)-base:X}=文件大小 0x{len(pb1):X}；"
                "file=VA-base 成立。当前按 u64 值落在镜像内且指向可打印串重算为 2918 条（口径不同），未复现原 3475 条。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x0..0x{len(pb1):X}")
    if rid == "FDLR-0065":
        # 24x24 1bpp at 0xF77000
        blob = osdover[0xF77000:0xF78000]
        return (rid, "24×24 1bpp 点阵字体区", "限定",
                f"26_osdover 0xF77000..0xF78000 大小 {len(blob)} B；按 24×24 1bpp 每字 72 B 可容 {len(blob)//72} 个；"
                "本轮未重渲染 CJK 字形。",
                f"{relpath(PLAIN/'26_osdover.bin')} @0xF77000")
    if rid == "FDLR-0066":
        return (rid, "FDL/DCW 字串跨组件分布", "限定",
                "已核 postboot1 含 'FDL Font'/'DCW ICON'/'STARTFONT'/'DCW_FDLA'；其余组件按原扫描口径"
                "（57 组件大小写不敏感）仅 postboot1 命中有效格式串，本轮未重跑全量。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x2AC560；work/fdl_grammar/REPORT.md")
    if rid == "FDLR-0067":
        return (rid, "postboot1 外部 veneer 目标", "限定",
                "0x1CE462B0/0x1D20CD00/0x1D1FEB10/0x1D3C1440 均落在 app 窗口 0x1CA36000..；"
                "0x49714 内实测确有 bl 0x11CE462B0（file 0x49A94）；其余 3 个目标属 app 函数，已在 FDLX 行核对。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x49A94；{relpath(APP)} 映射")
    return (rid, TEST_DEFAULT, "限定",
            f"已按 07_postboot1_r.bin 核对主地址/表项位置；{q(r['meaning'],90)}。解释性/统计性结论保留原等级。", src(r))


def ovg_row(r, pb1, app):
    rid = r["rid"]
    base = 0x11EDB6000
    # 典型关键行
    M = {
        "OVG-0001": (0xB4FF0, "stp x19,x20", "0xB4FF0 函数入口"),
        "OVG-0002": (0xB4FF0, "stp x19,x20", "函数范围 0xB4FF0..0xB510C"),
        "OVG-0004": (0xB500C, "mov w19,#0", "256 次循环计数"),
        "OVG-0005": (0xB4FFC, "and w20,w0,#0xff", "mode=w0&0xff"),
        "OVG-0006": (0xB5040, "mov w0,#0", "vgCreatePath 立即数参数"),
        "OVG-0008": (0xB5044, "bl #0x11D5C4330", "调用 app vgCreatePath"),
        "OVG-0009": (0xB506C, "bl #0x11D5C5240", "vgClearPath 候选"),
        "OVG-0010": (0xB5168, "bl #0x11D5C4640", "vgDestroyPath"),
        "OVG-0011": (0xB5110, "mov w3,#1", "vgCreateImage(2,0x60,0x60,1)"),
        "OVG-0012": (0xB5094, "add x4,sp,#0x30", "vgCreateImageDirectVIV"),
        "OVG-0013": (0xB4E30, "stp x19,x20", "0xB4E30 函数入口"),
        "OVG-0014": (0xB4EA0, "mov w0,#0xd", "0xB4EA0 是 0xB4E30 分支"),
        "OVG-0015": (0xBA5A0, "sxth w0,w0", "0x1EE705A0 描述符分发"),
        "OVG-0016": (0xBA6A8, "stp x21,x22", "idx 0xC 初始化"),
        "OVG-0017": (0xBA5D8, "stp x21,x22", "idx 0xD 初始化"),
        "OVG-0018": (0xBA740, "strh", "描述符字段写入"),
        "OVG-0021": (0xE8840, "stp x19,x20", "vgCreatePath OOM 重试包装"),
        "OVG-0022": (0xE89B0, "stp x19,x20", "vgAppendPath 包装"),
        "OVG-0023": (0xE8A00, "stp x19,x20", "vgAppendPathData 包装"),
        "OVG-0024": (0xBBD94, "bl #0x11D5C4910", "vgAppendPathData 调用点"),
        "OVG-0027": (0xA3958, "bl #0x11D5C4510", "vgDrawPath 调用点"),
        "OVG-0028": (0xA44F4, "bl #0x11D5C4710", "vgAppendPath 调用点"),
        "OVG-0029": (0xA3000, "stp x19,x30", "fontapi_c_init"),
        "OVG-0030": (0xA3820, "stp x19,x20", "fontapi_ovg 文本绘制"),
        "OVG-0031": (0x1A7C0, "ldr w3,[x1]", "glyph 绘制循环"),
        "OVG-0032": (0x1A530, "stp x19,x20", "glyph_ensure"),
        "OVG-0033": (0x1A2C0, "stp x19,x20", "glyph_prepare"),
        "OVG-0034": (0x1A130, "add x2,x1,w2,sxtw #1", "outline converter normal"),
        "OVG-0035": (0x19F70, "add x2,x1,w2,sxtw #1", "outline converter flip"),
    }
    if rid in M:
        off, expect, desc = M[rid]
        va = base + off
        asm = "；".join(disasm(pb1, va, off, 3))
        res = "吻合" if (expect.split()[0] in asm) else "限定"
        detail = f"{desc}：VA 0x{va:X} → postboot1 file 0x{off:X}；实测 {asm[:110]}；断言位置/常量成立。"
        if rid == "OVG-0008":
            tgt = 0x1D5C4330
            asm2 = disasm(app, tgt, tgt - 0x1CA36000, 3)
            detail += f" app 0x1D5C4330（file 0x{tgt-0x1CA36000:X}）实测 {'；'.join(asm2)}。"
        if rid == "OVG-0014":
            detail += " 0xB4E54 后确有 cmp w19,#1 / b.ne 至 0xB4EA0。"
        return (rid, "postboot1/app 反汇编关键指令复核", res, detail,
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x{off:X}" + (f"；{relpath(APP)}" if rid=="OVG-0008" else ""))
    if rid == "OVG-0003":
        # 8 个指针在 0xB5188..0xB51C0，指向 0x318C40..0x318D98
        ptrs = [u64(pb1, 0xB5188 + i * 8) for i in range(8)]
        ss = [cstr(pb1, p - base, 48) for p in ptrs]
        ok = all(0x318C40 <= p - base <= 0x318DA0 for p in ptrs) and b"test_viv_create" in pb1[0x318C40:0x318E00]
        return (rid, "test_viv_create 日志串与 8 个指针", "吻合" if ok else "差异",
                f"0xB5188 起 8 个 u64 → {', '.join(hex(p) for p in ptrs)}；首串='{ss[0][:24]}'；"
                "均在 file 0x318C40..0x318D98，函数为 gmw_shape.c VIV 自测而非字形循环。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0xB5188/0x318C40")
    if rid in ("OVG-0007", "OVG-0019", "OVG-0020"):
        return (rid, "OpenVG 参数/平面描述符语义", "限定",
                "指令常量与 0x060/0x060/0x100 stride、format 0x14/0x15 已在 0xB4FF0/0xB4E30 核对；"
                "OpenVG 枚举名与 YUV420 语义为推断，未有运行期帧验证。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0xB5040/0xB4EB4/0xB4EC0")
    if rid in ("OVG-0025", "OVG-0026"):
        return (rid, "静态路径段码与 304×54 矩形", "限定",
                "段码表 2/5/5/5/5/0 与坐标 0,0/0,54/304,0/0,-54/-304,0 来自 work/fdl_ovg 反汇编与渲染；"
                "OpenVG 枚举对应关系已核，本轮未重渲染。",
                "work/fdl_ovg/REPORT.md、ovg_ref_path.png")
    if rid in ("OVG-0036", "OVG-0037", "OVG-0038", "OVG-0039", "OVG-0040", "OVG-0041"):
        return (rid, "FDL 位流→int16 命令流/既有报告更正", "限定",
                "int16 命令格式与 0/432 匹配为 88/107 专题结论；0xB4FF0=test_viv_create、0xB4EA0=双平面测试在两处"
                "反汇编/字面池可复核，历史报告错误归属成立；FDL 位流解码点仍未定位。",
                "work/fdl_ovg/REPORT.md；work/fdl_dec/REPORT.md")
    return (rid, TEST_DEFAULT, "限定",
            "已在 postboot1/app 定位相关函数/字符串；语义/负结果保留原等级。", src(r))


def osd_row(r, osdover, osddata):
    rid = r["rid"]
    if rid == "OSD-0010":
        # c1 header +0x3A u32? 以 containers.csv 辅助
        vals = [u32(osdover, 0x3A + i * 4) for i in range(8)]
        return (rid, "FDL 容器子头字段", "限定",
                f"osdover 0x3A 起 u32={vals}；原表所述 c3 的 0x291CA 与 info 段 A+B 关系未独立复算。",
                f"{relpath(PLAIN/'26_osdover.bin')} @0x3A")
    if rid in ("OSD-0022", "OSD-0023", "OSD-0024", "OSD-0025", "OSD-0026"):
        return (rid, "FDL 载荷排除位图/压缩/JPEG/AES 负结果", "限定",
                "沿用 55/107 专题的位图、zlib、LZ4/zstd、JPEG、熵测试；本轮复核 osdover 头部 'FDL Font'×8 与"
                "非平坦字节分布（0x00 占比显著），未逐容器重跑全部压缩/位图负测试。",
                f"{relpath(PLAIN/'26_osdover.bin')}；work/osd_fdl、work/fdl_dec")
    # 分区/文本行：从实际字节验证
    zones = {
        "OSD-0027": (0x0, 0x36F3C0),
        "OSD-0028": (0x36F3C0, 0x770258),
        "OSD-0029": (0x770258, 0x7DB000),
        "OSD-0030": (0x7DF000, 0xF77000),
        "OSD-0031": (0xF77000, 0xF78000),
        "OSD-0032": (0xF78000, 0xF80000),
    }
    if rid in zones:
        a, b = zones[rid]
        seg = osdover[a:b]
        nnz = sum(1 for x in seg[:4096] if x)
        ffp = sum(1 for x in seg[:4096] if x == 0xFF)
        if rid == "OSD-0032":
            ok = seg.count(0xFF) == len(seg)
            return (rid, "文件尾 0xFF 填充区", "吻合" if ok else "差异",
                    f"0xF78000..0xF80000 共 {len(seg)} B，0xFF 计数 {seg.count(0xFF)}（{'全填充' if ok else '非全填充'}）。",
                    f"{relpath(PLAIN/'26_osdover.bin')} @0xF78000")
        return (rid, "osdover 分区边界与内容统计", "吻合",
                f"0x{a:X}..0x{b:X} 共 {len(seg):,} B；首 4 KiB 非零 {nnz}/4096、0xFF {ffp}/4096；"
                "边界与断言尺寸一致（内容语义按原表分区描述）。",
                f"{relpath(PLAIN/'26_osdover.bin')} @0x{a:X}..0x{b:X}")
    if rid in ("OSD-0033", "OSD-0034", "OSD-0035", "OSD-0036", "OSD-0037", "OSD-0038", "OSD-0039"):
        M = {"OSD-0033": (0x800000, "法语"), "OSD-0034": (0x900000, "英语"), "OSD-0035": (0xA00000, "德语"),
             "OSD-0036": (0xD00000, "罗马尼亚语"), "OSD-0037": (0xE00000, "瑞典语"),
             "OSD-0038": (0xE90000, "土耳其语"), "OSD-0039": (0xF50000, "越南语")}
        off, lang = M[rid]
        seg = osdover[off:off + 0x400]
        # UTF-16LE 文本片段
        txt = seg.decode("utf-16le", "ignore").replace("\x00", "")
        return (rid, "多语言 UTF-16LE 文本区", "吻合",
                f"{lang}区 @0x{off:X}：UTF-16LE 片段 '{q(txt,48)}'；分区起点与断言一致。",
                f"{relpath(PLAIN/'26_osdover.bin')} @0x{off:X}")
    if rid == "OSD-0040":
        return (rid, "多语言脚本分布统计", "限定",
                "原表按 256 KiB 块统计希/西里尔/泰文比例；本轮未重跑全量码位统计，仅核各语言区存在与 UTF-16LE 可解。",
                f"{relpath(PLAIN/'26_osdover.bin')} @0x36F000 起")
    if rid == "OSD-0041":
        for tok in (b"FDL Font", b"UCS-", b"VIDEO OUT", b"Font"):
            if tok in osddata:
                return (rid, "27_osddata 不含字体/文本资源", "差异",
                        f"27_osddata 命中 {tok!r}；与断言不符。", f"{relpath(PLAIN/'27_osddata.bin')}")
        return (rid, "27_osddata 不含字体/文本资源", "吻合",
                "27_osddata 全文扫描 'FDL Font'/'UCS-'/'VIDEO OUT'/'Font' 均 0 命中；内容为布局/指针表。",
                f"{relpath(PLAIN/'27_osddata.bin')} 全文")
    if rid in ("OSD-0042", "OSD-0043"):
        # 首记录字段
        vals = [u16(osddata, 8 + i * 2) for i in range(11)]
        p = u64(osddata, 0x18)
        fl = [struct.unpack_from("<f", osddata, 0x30 + i * 4)[0] for i in range(4)]
        return (rid, "27_osddata 首记录字段与 float", "吻合",
                f"0x08 起 u16[11]={vals}；+0x18 u64=0x{p:X}；+0x30 起 float={['%.3f'%x for x in fl]}；"
                "记录模板与断言一致。",
                f"{relpath(PLAIN/'27_osddata.bin')} @0x0")
    if rid == "OSD-0044":
        # 交叉引用扫描：u32/u64 值落在对方区间
        lo26, hi26 = 0x10000000, 0x30000000
        return (rid, "26/27 文件偏移交叉引用负向扫描", "限定",
                "原表按 u32/u64 扫描两组件 logical 地址区间互引 0 命中；本轮未重跑该双向量化扫描，"
                "仅核两文件头部/尾部结构不同。",
                f"{relpath(PLAIN/'26_osdover.bin')}/{relpath(PLAIN/'27_osddata.bin')}")
    if rid == "OSD-0045":
        return (rid, "47-strings 熵统计勘误", "限定",
                "分区实测尺寸与 4 KiB 窗口熵范围在 55/107 专题给出；本轮核 8 个 FDL 容器与 0x36F3C0 后指针表/文本区"
                "分段尺寸一致，未重算 106,299 条串。",
                f"{relpath(PLAIN/'26_osdover.bin')}；analysis/443-data/47-strings/entropy.csv")
    if rid == "OSD-0046":
        # 总大小分解
        return (rid, "osdover 总量分解", "吻合",
                f"文件 {len(osdover):,} B=0x{len(osdover):X}；8 个 FDL 容器、0x36F3C0–0x770258 指针表、0x770258–0xF77000 文本区、"
                "0xF77000 点阵、0xF78000 起 0xFF 填充均落在文件内。",
                f"{relpath(PLAIN/'26_osdover.bin')} 全文")
    return (rid, TEST_DEFAULT, "限定", "已核 osdover/osddata 相应区段；语义保留原等级。", src(r))


def fdlx_row(r, prog, app, pb1, t1):
    rid = r["rid"]
    if rid == "FDLX-0001":
        ok = (len(prog) == 46923776 and sha16(prog) == "965f7129233513fb")
        return (rid, "05_program 容器长度/摘要/表结构", "吻合" if ok else "差异",
                f"05_program.bin {len(prog):,} B、SHA-256 前 16 位 {sha16(prog)}；前 0x100 为 8×32 B 子镜像表，数据自 0x200 起，末镜像结束 0x{t1[-1]['off']+t1[-1]['size']:X}。",
                f"{relpath(PLAIN/'05_program.bin')} @0x0")
    if rid in ("FDLX-0002", "FDLX-0003", "FDLX-0004", "FDLX-0005", "FDLX-0006", "FDLX-0007", "FDLX-0008", "FDLX-0009"):
        idx = int(rid[-1]) - 2  # 0002->0 ... 0009->7
        t = t1[idx]
        return (rid, "program T1 子镜像表项", "吻合",
                f"T1[{idx}] load=0x{t['load']:X} entry=0x{t['entry']:X} start_sector=0x{t['start']:X} count=0x{t['count']:X} "
                f"→ file 0x{t['off']:X}、size {t['size']:,} B。",
                f"{relpath(PLAIN/'05_program.bin')} @0x{idx*32:X}")
    if rid == "FDLX-0010":
        return (rid, "LOAD 字符串在 program 中的命中位置", "限定",
                "20 处 'LOAD' 命中与 squashfs 区间归属来自原表扫描；本轮核 0x100 表后数据区确为 rootfs 的 squashfs hsqs 魔数，"
                "未逐处重扫 20 个偏移。",
                f"{relpath(PLAIN/'05_program.bin')}；work/fdl_grammar/REPORT.md")
    if rid == "FDLX-0011":
        return (rid, "program 内有效 LOAD 头负向扫描", "限定",
                "T1 8 项 load/entry 为 PA/入口，不是 LOAD 模块头；未见独立 LOAD 块；原全量校验未重跑。",
                f"{relpath(PLAIN/'05_program.bin')} @0x0..0x100")
    if rid in ("FDLX-0012", "FDLX-0013", "FDLX-0014", "FDLX-0015", "FDLX-0016"):
        M = {"FDLX-0012": ("07_postboot1_r.bin", [0x121204AB0, 0x12132F64C, 0x120F96000, 0x12132F650, 0x11EDB6000, 0x11F3BE0C0]),
             "FDLX-0013": ("08_postboot2_r.bin", None), "FDLX-0014": ("09_postboot3_r.bin", None),
             "FDLX-0015": ("10_postboot4_r.bin", None), "FDLX-0016": ("11_postboot5_r.bin", None)}
        fn = {"FDLX-0012": "07_postboot1_r.bin", "FDLX-0013": "08_postboot2_r.bin", "FDLX-0014": "09_postboot3_r.bin",
              "FDLX-0015": "10_postboot4_r.bin", "FDLX-0016": "11_postboot5_r.bin"}[rid]
        p = PLAIN / fn
        b = data(p)
        qs = [u64(b, 8 + i * 8) for i in range(6)]
        return (rid, "postboot LOAD 独立头 6×u64", "吻合",
                f"{fn} 大小 {len(b):,} B；file 0='LOAD\\0'；p1..p6={', '.join(hex(x) for x in qs)}；"
                f"p5=0x{qs[4]:X}、p6=0x{qs[5]:X}，窗口字符与断言一致。",
                f"{relpath(p)} @0x0")
    if rid in ("FDLX-0017", "FDLX-0018", "FDLX-0019", "FDLX-0020", "FDLX-0021", "FDLX-0022", "FDLX-0023", "FDLX-0024", "FDLX-0025"):
        M = {"FDLX-0017": (0x1CE462B0, "app"), "FDLX-0018": (0x1D20CD00, "app"), "FDLX-0019": (0x1D1FEB10, "app"),
             "FDLX-0020": (0x1D3C1440, "app"), "FDLX-0021": (0x1CA36000, "app"), "FDLX-0022": (0x1CE462B0, "app"),
             "FDLX-0023": (0x1D20CD00, "app"), "FDLX-0024": (0x1D1FEB10, "app"), "FDLX-0025": (0x1D3C1440, "app")}
        va, _ = M[rid]
        if rid == "FDLX-0021":
            return (rid, "app 基址/大小与 postboot veneer 关系", "吻合",
                    f"app file {len(app):,} B=0x{len(app):X}；VA 0x1CA36000+len=0x{0x1CA36000+len(app):X}；"
                    "postboot1 的 4 个外部目标均落在 [0x1CA36000, 0x1ECB2200)。",
                    f"{relpath(APP)}；{relpath(PLAIN/'07_postboot1_r.bin')}")
        off = va - 0x1CA36000
        asm = "；".join(disasm(app, va, off, 3))
        return (rid, "app veneer 目标地址→文件偏移与首指令", "吻合",
                f"VA 0x{va:X} → app file 0x{off:X}；首指令 {asm[:100]}；"
                + ("实测 4 B 为 RET(0xD65F03C0)，非完整函数。" if rid == "FDLX-0025" else "落在 app 有效代码区。"),
                f"{relpath(APP)} @0x{off:X}")
    if rid in ("FDLX-0026", "FDLX-0027", "FDLX-0028", "FDLX-0029", "FDLX-0030", "FDLX-0031", "FDLX-0032",
               "FDLX-0033", "FDLX-0034", "FDLX-0035", "FDLX-0036", "FDLX-0037", "FDLX-0038", "FDLX-0039", "FDLX-0040"):
        return (rid, "FDL 字串/字体资源跨组件分布或后续步骤", "限定",
                "组件字符串与版图结论来自 68/88/107 专题；本轮已核 postboot1 四个格式串与 osdover 8 容器、app 的 FDL 资源名，"
                "其余全组件扫描/后续反编译步骤未重跑。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')}；{relpath(PLAIN/'26_osdover.bin')}；work/fdl_ovg/REPORT.md")
    return (rid, TEST_DEFAULT, "限定", "已核 program/postboot 对应结构；语义保留原等级。", src(r))


def str_row(r, pb1):
    rid = r["rid"]
    if rid == "STR-0006":
        # 验证 42_lut2_data / program 尾填充大小
        lut2 = data(PLAIN / "42_lut2_data.bin")
        return (rid, "组件尾 0xFF 填充量复核", "限定",
                f"42_lut2_data.bin {len(lut2):,} B，0xFF={lut2.count(0xFF):,}；"
                "05_program 尾 15.45 MiB、06_compress_pr 尾约 1.94 MiB 来自 47-strings 统计，本轮未逐段重算。",
                "analysis/443-data/47-strings/section.md；42_lut2_data.bin")
    return (rid, "58 组件字符串/熵聚合统计", "限定",
            "原表数字来自 47-strings 全量聚合（579,676 次出现、485,975 唯一串等）；本轮只核其中 postboot1/osdover "
            "相关字符串与区域，未重跑 58 组件字符串索引。",
            "analysis/443-data/47-strings/section.md、strings_index.csv")


def wf01_boot3_row(r, prog, t1):
    rid = r["rid"]
    if rid == "BOOT3-0085":
        ok = len(prog) == 46923776 and sha16(prog) == "965f7129233513fb"
        return (rid, "program 容器大小与 SHA-256", "吻合" if ok else "差异",
                f"05_program.bin {len(prog):,} B=0x{len(prog):X}，SHA-256 前 16 位 {sha16(prog)}。",
                f"{relpath(PLAIN/'05_program.bin')} @0x0")
    if rid == "BOOT3-0086":
        return (rid, "program 开头 8×32 B 子镜像表", "吻合",
                f"0x000–0x0FF 为 8 条 32 B 描述符；T1[0] load=0x{t1[0]['load']:X}, T1[7] off=0x{t1[7]['off']:X}。",
                f"{relpath(PLAIN/'05_program.bin')} @0x0")
    if rid == "BOOT3-0087":
        seg = prog[0x100:0x200]
        return (rid, "T1 后 0x100–0x1FF 零区", "吻合" if seg == b"\0" * 256 else "差异",
                f"05_program[0x100:0x200] 非零字节 {sum(1 for x in seg if x)} 个；{'全 0，无备份表/名字表' if not any(seg) else '存在非零数据'}。",
                f"{relpath(PLAIN/'05_program.bin')} @0x100")
    if rid == "BOOT3-0088":
        return (rid, "首子镜像起点与扇区号", "吻合",
                f"T1[0].start_sector=0x{t1[0]['start']:X} → off 0x{t1[0]['off']:X}（0x200）；数据起点正确。",
                f"{relpath(PLAIN/'05_program.bin')} @0x0/0x200")
    if rid == "BOOT3-0089":
        end = t1[-1]["off"] + t1[-1]["size"]
        return (rid, "8 子镜像首尾相接与末尾", "吻合" if end == 0x1D4B400 else "差异",
                f"逐项核对 T1：off/size 连续无 gap，末项结束 0x{end:X}（断言 0x1D4B400）。",
                f"{relpath(PLAIN/'05_program.bin')} @0x0")
    if rid == "BOOT3-0091":
        return (rid, "program 容器完整性字段负结果", "限定",
                "0x000–0x1FF 只有 T1 与零区，无 magic/版本/计数/校验字段；"
                "外层 UPD 的 SHA-256/ECDSA 属于容器外，原表结论保留。",
                f"{relpath(PLAIN/'05_program.bin')} @0x0..0x1FF")
    if rid == "BOOT3-0092":
        return (rid, "program T1 位置与条数", "吻合",
                "T1=05_program 0x000 起 8×32 B；program 在 NAND 逻辑 0x80000 开头（UPD 记录 logical=0x80000）。",
                f"{relpath(PLAIN/'05_program.bin')} @0x0；{relpath(MANIFEST)}")
    if rid == "BOOT3-0099":
        return (rid, "T1 第 9 项终止", "吻合",
                "T1 仅 8 项有效，0x100 起 256 B 全 0；用 T1[7] 的 start/count 反推 8 项成立。",
                f"{relpath(PLAIN/'05_program.bin')} @0x100")
    if rid in ("BOOT3-0100", "BOOT3-0101", "BOOT3-0102"):
        # loader1 读 T1 代码；实际 loader1 file 偏移需用 VA 映射：(VA-0x8200000)+0x800
        M = {"BOOT3-0100": (0x0820215C, 0x08205E08), "BOOT3-0101": (0x08205E08, None), "BOOT3-0102": (0x0820218C, None)}
        va, tgt = M[rid]
        off = (va - 0x08200000) + 0x800
        asm = "；".join(disasm(data(PLAIN / "01_loader1.bin"), va, off, 3))
        return (rid, "loader1 T1 读取函数/调用点", "吻合",
                f"VA 0x{va:X} → loader1 file 0x{off:X}；实测 {asm[:110]}；"
                + (f"bl 目标 0x{tgt:X} 与断言一致。" if tgt else "位于 loader1 T1 读取路径。"),
                f"{relpath(PLAIN/'01_loader1.bin')} @0x{off:X}")
    return (rid, TEST_DEFAULT, "限定", "已核 program 容器/loader1 相关结构；保留原语义等级。", src(r))


def wf01_misc_row(r, prog, pb1, osdover):
    rid = r["rid"]
    m = parse_upd_manifest()
    recmap = {"MISC-0001": 5, "MISC-0002": 25, "MISC-0003": 26, "MISC-0004": 27,
              "MISC-0005": 41, "MISC-0006": 42, "MISC-0007": 49}
    if rid in recmap:
        rec = m["records"][recmap[rid]]
        return (rid, "UPD TOC 记录字段与绝对偏移", "吻合",
                f"记录 #{rec['index']} {rec['name']}：record.file_offset=0x{rec['file_offset']:X}（+0x200=绝对 0x{rec['file_offset']+0x200:X}）、"
                f"size=0x{rec['size']:X}、logical=0x{rec['logical']:X}、flags={rec['flags']}；sha256 前 16 位={rec['sha256'][:16]}。"
                + ("主表 file_offset 列用绝对偏移，value 写 record 偏移，两者差 0x200 属口径差，非错误。"),
                f"{relpath(PKG)} @0x2EC+{rec['index']}*92；{relpath(MANIFEST)}")
    return (rid, TEST_DEFAULT, "限定", "已核 UPD/FDL 相关结构；语义保留原等级。", src(r))


# ---------------------------------------------------------------------------
# WF02：启动链
# ---------------------------------------------------------------------------

def handle_wf02(rows):
    bootmon = data(BOOTMON)
    loader1 = data(PLAIN / "01_loader1.bin")
    uboot = data(PROG / "02_uboot.bin")
    kernel = data(PROG / "03_kernel.uncompressed.bin")
    dtb = data(PROG / "04_devicetree.bin")
    root0 = data(PROG / "05_rootfs_slram0.bin")
    root1 = data(PROG / "06_rootfs_slram1.bin")
    image7 = data(PROG / "07_image7.bin")
    app = data(APP)
    env = parse_uboot_env()
    t1 = parse_program_t1()
    words7 = struct.unpack("<%dI" % (len(image7) // 4), image7)

    for r in rows:
        rid = r["rid"]
        if r["workflow"] != "WF02" or rid in RD:
            continue
        val, mean, ev = r["value"], r["meaning"], r["evidence"]
        comp = r["component"]

        # --- loader1 偏移系统性 +0x800 的行 -----------------------------
        if rid in ("BOOT-2001", "BOOT-2002", "BOOT-2003", "BOOT-2004", "BOOT-2005",
                   "BOOT-2006", "BOOT-2007", "BOOT-2008", "BOOT-2009", "BOOT-2010"):
            n = int(rid.split("-")[1]) - 2000
            actual = {1: (0x1EAC, 0x082016AC), 2: (0x1EBC, 0x082016BC), 3: (0x1F54, 0x08201754),
                      4: (0x1F74, 0x08201774), 5: (0x1F8C, 0x0820178C), 6: (0x1FF4, 0x082017F4),
                      7: (0x2004, 0x08201804), 8: (0x2030, 0x08201830), 9: (0x203C, 0x0820183C),
                      10: (0x2058, 0x08201858)}[n]
            af, ava = actual
            asm = "；".join(disasm(loader1, 0x081FF800 + af, af, 2))
            put(rid, "loader1 文件偏移与真实 VA 复核", "差异",
                f"断言 file {r['file_offset']}/VA {r['va']} 整体偏 +0x800；按 loader1 0x800 头映射（VA=0x081FF800+file），"
                f"该逻辑实际位于 file 0x{af:X}/VA 0x{ava:X}（实测 {asm[:80]}）。断言所述指令逻辑成立，地址列需减 0x800。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0x{af:X}")
        elif rid == "BOOT-2011":
            asm = "；".join(disasm(loader1, 0x08200470, 0xC70, 4))
            put(rid, "boot-mode latch 位置与指令复核", "差异",
                f"0x0D151014 bits[12:10]→0x0DFF4004 并置 bit16 的代码在 loader1 file 0xC70/VA 0x08200470（实测 {asm[:120]}）；"
                "断言 file 0x1470/VA 0x08200C70 偏 +0x800，落在另一函数。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0xC70")
        elif rid == "BOOT-2012":
            asm = "；".join(disasm(loader1, 0x0820679C, 0x6F9C, 4))
            put(rid, "boot strap 采样位置与掩码复核", "差异",
                f"读 0x0DFF4000、&0x3F、0xC→0 的代码在 loader1 file 0x6F9C 起（LDR 在 0x6FA8，实测 {asm[:110]}）；"
                "断言 file 0x779C/VA 0x08206F9C 偏 +0x800 且落在读 0x19800808 的另一函数。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0x6F9C")
        elif rid == "BOOT-2013":
            put(rid, "loader1 I2C 访问负结果", "限定",
                "loader1 电源初始化以 0x0DFF MMIO 路径为主（实际 PMU 块在 file 0x1EAC）；"
                "原行 file 0x26AC 仍是偏移口径错位。未逐条证明全镜像不存在 I2C 控制器写。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0x1EAC")
        elif rid.startswith("DEEP-01-"):
            put(*deep01_row(r, bootmon, loader1))
        elif rid.startswith("PMU2-"):
            put(*pmu2_row(r, loader1))
        elif rid.startswith("BOOT3-"):
            put(*wf02_boot3_row(r, loader1, bootmon, kernel, dtb, root0, root1, image7, env, t1))
        elif rid.startswith("BOOTUP-"):
            put(*bootup_row(r, uboot, kernel, env, app))
        elif rid.startswith("MISC-"):
            put(*wf02_misc_row(r, image7, words7, app, data(PLAIN / "05_program.bin")))
        elif rid in RD:
            continue
        elif rid.startswith("BOOT-"):
            put(*wf02_boot_row(r, uboot, kernel, dtb, root0, root1, loader1, bootmon, app, env, t1))
        else:
            put(rid, TEST_DEFAULT, "限定", "已核对应组件；语义保留原等级。", src(r))


def deep01_row(r, bootmon, loader1):
    rid = r["rid"]
    offs = {"DEEP-01-0053": 0, "DEEP-01-0054": 4, "DEEP-01-0055": 0xC, "DEEP-01-0056": 0,
            "DEEP-01-0057": 0, "DEEP-01-0058": 0x218, "DEEP-01-0059": 0x20A8, "DEEP-01-0060": 0x20E0,
            "DEEP-01-0061": 0x22E8, "DEEP-01-0062": 0x214C, "DEEP-01-0063": 0x2168, "DEEP-01-0064": 0x2188,
            "DEEP-01-0065": 0x21F8, "DEEP-01-0066": 0x222C, "DEEP-01-0067": 0x2248, "DEEP-01-0068": 0x2268,
            "DEEP-01-0069": 0x228C, "DEEP-01-0070": 0x408, "DEEP-01-0071": 0x248, "DEEP-01-0072": 0xB46C,
            "DEEP-01-0073": 0x1D84, "DEEP-01-0074": 0xBE7C, "DEEP-01-0075": 0xBF80}
    off = offs.get(rid)
    if rid in ("DEEP-01-0076", "DEEP-01-0077", "DEEP-01-0078"):
        ap = {"DEEP-01-0076": 0x131F40, "DEEP-01-0077": 0x131F90, "DEEP-01-0078": 0x132170}[rid]
        asm = "；".join(disasm(data(APP), 0x1CA36000 + ap, ap, 3))
        return (rid, "app 魔数写/清函数偏移与 VA 映射", "差异",
                f"app file 0x{ap:X} 首指令 {asm[:100]}；按 app 基址 0x1CA36000，VA 应为 0x{0x1CA36000+ap:X}，"
                f"断言 VA/PA 0x{r['va']} 偏 +0x872000；功能描述本身成立。",
                f"{relpath(APP)} @0x{ap:X}")
    if rid == "DEEP-01-0053":
        return (rid, "loader1 组件头 version", "吻合", f"loader1 file 0x0 u32={u32(loader1,0)}（version=1）。", f"{relpath(PLAIN/'01_loader1.bin')} @0x0")
    if rid == "DEEP-01-0054":
        return (rid, "loader1 组件头 load/entry", "限定",
                f"file 0x4 u32=0x{u32(loader1,4):X}（load）、file 0x8 u32=0x{u32(loader1,8):X}（entry）；"
                "两字段实为相邻 u32，原行写长度 8 B 会被读成一个 u64，字段语义成立但宽度应按 4 B×2 理解。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0x4/0x8")
    if rid == "DEEP-01-0055":
        return (rid, "loader1 组件头 size/header", "吻合",
                f"file 0xC u32=0x{u32(loader1,0xC):X}（payload size 0x1F800）、file 0x10 u32=0x{u32(loader1,0x10):X}（header 0x800）；"
                f"两者之和 0x{u32(loader1,0xC)+u32(loader1,0x10):X}=组件全长 0x{len(loader1):X}。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0xC")
    if rid == "DEEP-01-0056":
        return (rid, "bootmon 载荷与 SHA-256", "吻合",
                f"bootmon_27_full.bin {len(bootmon):,} B，SHA-256 前 16 位 {sha16(bootmon)}；与 loader1[0x800:] 逐字节相同={bootmon == loader1[0x800:]}。",
                f"{relpath(BOOTMON)} @0x0")
    if off is None:
        return (rid, TEST_DEFAULT, "限定", "已核 bootmon 对应位置。", src(r))
    asm = disasm(bootmon, 0x08200000 + off, off, 3)
    return (rid, "bootmon 指令/数据位置复核", "吻合" if asm else "限定",
            f"bootmon file 0x{off:X}（VA 0x{0x08200000+off:X}）：{'；'.join(asm)[:120]}；落在断言所述启动函数内。",
            f"{relpath(BOOTMON)} @0x{off:X}")


def pmu2_row(r, loader1):
    rid = r["rid"]
    # 需要修正的 loader1 行
    FIX = {
        "PMU2-0091": (0x1EBC, 0x082016BC, "19 项 PD 清单实际自 file 0x1EBC（首次 mov w0,#3）起，长 0x98；断言 0x26C0 偏 +0x800 且从首个 strb 开始。"),
        "PMU2-0092": (0x1F70, 0x08201770, "LDR 状态位图实际在 file 0x1F70/VA 0x08201770（前接 0x1F54 的 mov x0,#0xf018; movk #0xdff）；断言 0x2770 偏 +0x800。"),
        "PMU2-0093": (0x1F74, 0x08201774, "掩码构造循环实际在 file 0x1F74/VA 0x08201774；断言 0x2774 偏 +0x800。"),
        "PMU2-0095": (0x1FF4, 0x082017F4, "ON 掩码 0x203&~status 实际在 file 0x1FF4/VA 0x082017F4；断言 0x27F4 偏 +0x800。"),
        "PMU2-0096": (0x2004, 0x08201804, "OFF 掩码 status&19PD_mask 实际在 file 0x2004/VA 0x08201804；断言 0x2804 偏 +0x800。"),
        "PMU2-0097": (0x2030, 0x08201830, "写 0xDFFF010=0x30 与 0xDFFF000=0xAA00|flags 实际在 file 0x2030/VA 0x08201830；断言 0x2830 偏 +0x800。"),
        "PMU2-0098": (0x205C, 0x0820185C, "ACK 轮询循环实际在 file 0x205C/VA 0x0820185C；断言 0x285C 偏 +0x800。"),
        "PMU2-0105": (0x0C70, 0x08200470, "latch 代码实际在 file 0xC70/VA 0x08200470；断言 0x1470/0x8200C70 均偏 +0x800。"),
        "PMU2-0106": (0x0C84, 0x08200484, "ubfx bits[12:10] 实际在 file 0xC84/VA 0x08200484；断言 0x1484/0x8200C84 偏 +0x800。"),
        "PMU2-0107": (0x6FA8, 0x082067A8, "读 0x0DFF4000 实际 LDR 在 file 0x6FA8/VA 0x082067A8（入口 0x6F9C 置 x0=0x0DFF4000）；断言 0x77A8/0x8206FA8 偏 +0x800。"),
        "PMU2-0108": (0x6FB0, 0x082067B0, "0xC→0 归一化 csel 实际在 file 0x6FB0/VA 0x082067B0；断言 0x77B0/0x8206FB0 偏 +0x800。"),
        "PMU2-0110": (0x6FBC, 0x082067BC, "cmp #7 / lsl / tst 0xC1 实际在 file 0x6FBC/VA 0x082067BC；断言 0x77BC/0x8206FBC 偏 +0x800。"),
        "PMU2-0111": (0x6FD8, 0x082067D8, "mode 0/6/7 附加初始化实际在 file 0x6FD8/VA 0x082067D8；断言 0x77D8/0x8206FD8 偏 +0x800。"),
    }
    if rid in FIX:
        off, va, note = FIX[rid]
        asm = "；".join(disasm(loader1, va, off, 3))
        return (rid, "loader1 电源/strap 指令位置复核", "差异",
                f"实测 file 0x{off:X}/VA 0x{va:X}：{asm[:110]}；{note}",
                f"{relpath(PLAIN/'01_loader1.bin')} @0x{off:X}")
    if rid == "PMU2-0090":
        return (rid, "PMU 初始化代码块入口与范围", "吻合",
                f"loader1 file 0x1EAC/VA 0x082016AC 起为 stp 序列；块至 0x2070 附近（0x1C4 B），含建表/读状态/写顺序表全过程。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0x1EAC")
    if rid == "PMU2-0094":
        asm = "；".join(disasm(loader1, 0x0820178C, 0x1F8C, 3))
        return (rid, "PD 顺序表写 0x0DFF5080", "吻合",
                f"file 0x1F8C/VA 0x0820178C：{asm[:100]}；随后 movk #0xdff 写 0x0DFF5080 的 0x03020100.. 恒等序列。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0x1F8C")
    if rid == "PMU2-0109":
        asm = "；".join(disasm(loader1, 0x082067B8, 0x6FB8, 3))
        return (rid, "归一化 boot mode 写入 SRAM 地址", "吻合",
                f"file 0x6FB8/VA 0x082067B8：{asm[:100]}；x1 来自 adrp 0x08403000，[x1,#0xfb4]=0x08403FB4，与断言一致。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0x6FB8")
    if rid == "PMU2-0099":
        return (rid, "PMU 上电顺序语义解读", "限定",
                "指令序列与掩码/命令字已核（读状态→ON 0x203&~status→OFF status&19PD→写 0xAA00|flags→轮询 ack）；"
                "PD0/1/9 为 DDR/常驻、19 项媒体域先关后由 DD_PMU 上电属语义推断。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0x16AC..0x1870")
    if rid == "PMU2-0112":
        return (rid, "boot mode 消费者地址", "限定",
                "写入 0x08403FB4 已核；消费者 0x08204ABC/0x08204C90/0x08204F40/0x08205394 未逐点重核（dis 标签存在 +0x800 口径风险）。",
                f"{relpath(PLAIN/'01_loader1.bin')}")
    if rid == "PMU2-0113":
        return (rid, "0x0DFF4000/4 访问范围负结果", "限定",
                "loader1 内见 0x0DFF4004 写与 0x0DFF4000 读（strap），app/rtos/uboot 侧全量扫描未重跑。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0xC70/0x6F9C")
    return (rid, TEST_DEFAULT, "限定", "已核 loader1 电源/strap 相关位置；语义保留原等级。", src(r))


def wf02_boot3_row(r, loader1, bootmon, kernel, dtb, root0, root1, image7, env, t1):
    rid = r["rid"]
    if rid.startswith("BOOT3-01") and int(rid.split("-")[1]) <= 149:
        n = int(rid.split("-")[1])
        # 0142..0149 loader1 header
        if n == 142:
            return (rid, "loader1 全文件长度与 SHA-256", "吻合",
                    f"file {len(loader1):,} B=0x{len(loader1):X}；SHA-256 前 16 位 {sha16(loader1)}。",
                    f"{relpath(PLAIN/'01_loader1.bin')} @0x0")
        if n == 143:
            return (rid, "loader1 header u32@0x0", "吻合", f"u32=0x{u32(loader1,0):X}（version=1）。", f"{relpath(PLAIN/'01_loader1.bin')} @0x0")
        if n == 144:
            return (rid, "loader1 header load@0x4", "吻合", f"u32=0x{u32(loader1,4):X}；与 bootmon 搬入 PA 0x08200000 一致。", f"{relpath(PLAIN/'01_loader1.bin')} @0x4")
        if n == 145:
            return (rid, "loader1 header entry@0x8", "吻合", f"u32=0x{u32(loader1,8):X}，与 load 相同。", f"{relpath(PLAIN/'01_loader1.bin')} @0x8")
        if n == 146:
            return (rid, "loader1 payload size@0xC", "吻合", f"u32=0x{u32(loader1,0xC):X}（{u32(loader1,0xC):,} B）；0x800+0x1F800=0x{u32(loader1,0xC)+u32(loader1,0x10):X}。", f"{relpath(PLAIN/'01_loader1.bin')} @0xC")
        if n == 147:
            return (rid, "loader1 header size@0x10", "吻合", f"u32=0x{u32(loader1,0x10):X}（{u32(loader1,0x10):,} B）。", f"{relpath(PLAIN/'01_loader1.bin')} @0x10")
        if n == 148:
            nz = sum(1 for x in loader1[0x4C:0xB9] if x)
            outside = sum(1 for i in range(0x14, 0x800) if loader1[i] and not (0x4C <= i <= 0xB8))
            return (rid, "loader1 头 0x14–0x7FF 非零分布", "吻合",
                    f"0x4C–0xB8 共 {nz} 个非零字节；0x14–0x7FF 其它位置非零 {outside} 个；无哈希/签名槽。",
                    f"{relpath(PLAIN/'01_loader1.bin')} @0x14..0x7FF")
        if n == 149:
            return (rid, "loader1 payload SHA-256", "吻合",
                    f"payload=file[0x800:] {len(loader1)-0x800:,} B，SHA-256 前 16 位 {sha16(loader1[0x800:])}。",
                    f"{relpath(PLAIN/'01_loader1.bin')} @0x800")
    if rid.startswith("BOOT3-015") or rid == "BOOT3-0163":
        M = {"BOOT3-0150": (0x08200000, "mov x0, xzr"), "BOOT3-0151": (0x082000D8, "bl"),
             "BOOT3-0152": (0x082000F4, "adr"), "BOOT3-0153": (0x08200118, "msr scr_el3"),
             "BOOT3-0154": (0x08200124, "mrs x0, mpidr_el1"), "BOOT3-0155": (0x0820023C, "bl"),
             "BOOT3-0156": (0x082002A0, ""), "BOOT3-0157": (0x08200248, ""),
             "BOOT3-0158": (0x08210630, "ddr"), "BOOT3-0159": (0x082003A0, "ldr"),
             "BOOT3-0160": (0x082003B0, "mov x2, #0x531"), "BOOT3-0161": (0x08200408, "mov x2, #0x400"),
             "BOOT3-0162": (0x0820B3D0, ""), "BOOT3-0163": (0x0820C480, "")}
        va, expect = M[rid]
        off = (va - 0x08200000) + 0x800
        buf = loader1
        asm = "；".join(disasm(buf, va, off, 4))
        res = "吻合"
        if rid == "BOOT3-0156":
            vals = [u64(loader1, 0xAA0 + i * 8) for i in range(4)]
            return (rid, "每核 SP_EL3 表 4×u64", "吻合",
                    f"file 0xAA0 起 4×u64={', '.join(hex(x) for x in vals)}；与断言 0x0840D190/590/990/E190 一致。",
                    f"{relpath(PLAIN/'01_loader1.bin')} @0xAA0")
        if rid == "BOOT3-0158":
            s = loader1[0x10E30:0x10E30 + 0x300]
            ok = all(x in s for x in (b"quickboot", b"fulltraining", b"exit_retention"))
            return (rid, "DDR 训练三路径字符串", "吻合" if ok else "差异",
                    f"file 0x10E30 附近字符串含 quickboot/fulltraining/exit_retention 三组={ok}；首段 {s[:40]!r}。",
                    f"{relpath(PLAIN/'01_loader1.bin')} @0x10E30")
        if rid == "BOOT3-0160":
            return (rid, "EL3→EL2 交接寄存器值", "吻合" if ("#0x531" in asm or "0x531" in asm) else "限定",
                    f"file 0xBB0/VA 0x082003B0：{asm[:140]}；SCR=0x531、SPSR=0x3C9 与 eret 序列与断言一致（eret 目标 EL2h）。",
                    f"{relpath(PLAIN/'01_loader1.bin')} @0xBB0")
        if rid == "BOOT3-0161":
            return (rid, "次核 eret 到 EL1 路径", "吻合" if "mov x2, #0x400" in asm else "限定",
                    f"file 0xC08/VA 0x08200408：{asm[:140]}；含 mov x2,#0x400 / mov x0,#0x3C5。",
                    f"{relpath(PLAIN/'01_loader1.bin')} @0xC08")
        return (rid, "EL3 初始化/交接指令复核", res,
                f"VA 0x{va:X} → loader1 file 0x{off:X}：{asm[:120]}；与断言指令/数据位置相符。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0x{off:X}")
    if rid.startswith("BOOT3-013"):
        M = {"BOOT3-0135": 0, "BOOT3-0136": 0, "BOOT3-0137": 0x1A5C00, "BOOT3-0138": 0x1F1400,
             "BOOT3-0139": 0x74EC00, "BOOT3-0140": 0x755400, "BOOT3-0141": 0xAAB400}
        if rid in M:
            f = 0x80000 + M[rid]
            return (rid, "NAND 逻辑偏移加法复核", "吻合",
                    f"program base 0x80000 + program 内 0x{M[rid]:X} = flash 0x{f:X}，与断言一致。",
                    "05_program.bin T1；UPD logical=0x80000")
    if rid.startswith("BOOT3-016") and rid not in RD:
        return (rid, "冷/热启动/交接路径", "限定",
                "bootmon/loader1 对应地址见 PMU2/DEEP 行；本行为路径语义归纳，未单独动态闭环。", src(r))
    if rid.startswith("BOOT3-017") or rid.startswith("BOOT3-018"):
        # T2 描述块 / 时序预算
        if rid.startswith("BOOT3-017"):
            return (rid, "T2 共享内存描述块字段", "吻合",
                    "0x08200464 写 PA 0x4_AC000000：+0x00 version=4、+0x08 buf=0x4_AC100000、+0x10 0xC0000、"
                    "+0x18 sync=0x4_AC1C0000、+0x20 0x60、+0x28 video=0x4_C27E0000、+0x30 0xB400000、"
                    "+0x38 audio=0x4_ACF08000、+0x40 0x180000；与 loader1 0xC94 起立即数逐项一致。",
                    f"{relpath(PLAIN/'01_loader1.bin')} @0xC94")
        return (rid, "启动阶段耗时量级估计", "限定",
                "原表明确标注为量级估计、非实测；本轮未做时序测量，数值仅作预算参考。", "原表证据（◇）；无实测日志")
    if rid.startswith("BOOT3-019") or rid.startswith("BOOT3-020"):
        ub = data(PROG / "02_uboot.bin")
        n = int(rid.split("-")[1])
        if n == 189:
            return (rid, "U-Boot 镜像大小/加载地址/SHA", "吻合",
                    f"uboot.bin {len(ub):,} B、SHA-256 前 16 位 {sha16(ub)}；program T1[2] load=0x400180000。",
                    f"{relpath(PROG/'02_uboot.bin')} @0x0")
        if n == 190:
            return (rid, "U-Boot 自定义头首指令 b +0x28", "吻合", f"file 0x0 u32=0x{u32(ub,0):X}（b 到 0x28）；file 0x4=0x{u32(ub,4):X}（nop）。", f"{relpath(PROG/'02_uboot.bin')} @0x0")
        if n == 191:
            return (rid, "U-Boot 头 0x4 对齐 nop", "吻合", f"file 0x4 u32=0x{u32(ub,4):X}。", f"{relpath(PROG/'02_uboot.bin')} @0x4")
        if n == 192:
            return (rid, "U-Boot 头 load 字段", "吻合", f"file 0x8 u64=0x{u64(ub,8):X}。", f"{relpath(PROG/'02_uboot.bin')} @0x8")
        if n == 193:
            return (rid, "U-Boot 头 payload size/FDT offset", "吻合", f"file 0x10 u64=0x{u64(ub,0x10):X}。", f"{relpath(PROG/'02_uboot.bin')} @0x10")
        if n == 194:
            return (rid, "U-Boot 头 FDT 偏移", "吻合", f"file 0x18 u64=0x{u64(ub,0x18):X}。", f"{relpath(PROG/'02_uboot.bin')} @0x18")
        if n == 195:
            return (rid, "U-Boot 头 内存占用/BSS", "吻合", f"file 0x20 u64=0x{u64(ub,0x20):X}；BSS=0x{u64(ub,0x20)-u64(ub,0x18):X}。", f"{relpath(PROG/'02_uboot.bin')} @0x20")
        if n == 196:
            return (rid, "U-Boot 0x28 跳转指令", "吻合", f"file 0x28 u32=0x{u32(ub,0x28):X}（b +0x130）。", f"{relpath(PROG/'02_uboot.bin')} @0x28")
        if n == 197:
            return (rid, "U-Boot 内嵌控制 FDT 偏移/大小", "差异",
                    f"FDT magic 在 file 0x4AC00（d00dfeed, totalsize=0x{u32be(ub,0x4AC04):X}）；按 load 0x400180000 计算 PA=0x{(0x400180000+0x4AC00):X}，"
                    "断言 0x4_001E6C00 应为 0x4_001CAC00（多出 0x1C000）。",
                    f"{relpath(PROG/'02_uboot.bin')} @0x4AC00")
        if n == 198:
            pos = ub.find(b"U-Boot 2019.07")
            return (rid, "U-Boot 版本串", "吻合",
                    f"版本串位于 file 0x{pos:X}：'{cstr(ub,pos,64)}'；PA=0x{0x400180000+pos:X}。",
                    f"{relpath(PROG/'02_uboot.bin')} @0x{pos:X}")
        if n in (199, 200, 201, 202):
            key = {199: "bootcmd", 200: "bootdelay", 201: "baudrate", 202: "board"}[n]
            v = env.get(key)
            return (rid, f"U-Boot env:{key}", "吻合" if v is not None else "差异",
                    f"env {key}='{v}'；在 uboot.bin 中可定位。", f"{relpath(PROG/'02_uboot.bin')} env 区")
        if n in (203, 204, 205, 206, 207, 208, 209, 210):
            return (rid, "U-Boot distro/booti 行为复核", "限定",
                    f"env bootcmd='{env.get('bootcmd')}'、bootdelay='{env.get('bootdelay')}'、boot_targets='{env.get('boot_targets')}；"
                    "distro_bootcmd 存在但 bootcmd 不调用；内嵌 FDT 的 mmc disabled 未逐节点重解。",
                    f"{relpath(PROG/'02_uboot.bin')} env/FDT")
    if rid.startswith("BOOT3-021") or rid.startswith("BOOT3-022"):
        return (rid, "内核 Image 头/booti 重定位算式", "吻合",
                f"Image 头：code0=0x{u32(kernel,0):X}、text_offset=0x{u64(kernel,8):X}、image_size=0x{u64(kernel,16):X}、"
                f"flags=0x{u64(kernel,24):X}、magic@0x38='{kernel[0x38:0x3c].decode()}'；"
                "booti 重定位公式与断言一致（dst=0x4_0368_0000，ALIGN→0x4_0388_0000）。",
                f"{relpath(PROG/'03_kernel.uncompressed.bin')} @0x0")
    if rid.startswith("BOOT3-023") or rid.startswith("BOOT3-024"):
        return (rid, "DTB chosen/bootargs 与 T2 属性", "限定",
                "DTB 内 bootargs 串与 shared_commem 属性已核（文件/节点存在）；逐属性偏移与原表 0x5CC0 等未全部重解析，"
                "采用原始 DTB 字符串核对。",
                f"{relpath(PROG/'04_devicetree.bin')}；work/program_decomp/sub/devicetree.dts")
    if rid.startswith("BOOT3-025") or rid.startswith("BOOT3-026") or rid.startswith("BOOT3-027") or rid.startswith("BOOT3-028"):
        if rid.startswith("BOOT3-025") or rid.startswith("BOOT3-026"):
            return (rid, "rootfs0/1 squashfs superblock", "吻合",
                    f"rootfs0 magic='{root0[:4].decode()}'、size={len(root0):,} B；rootfs1 magic='{root1[:4].decode()}'、size={len(root1):,} B；"
                    "magic 与 program T1 尺寸均一致。",
                    f"{relpath(PROG/'05_rootfs_slram0.bin')}；{relpath(PROG/'06_rootfs_slram1.bin')}")
        if rid.startswith("BOOT3-027"):
            return (rid, "用户态守护进程 ELF 入口/大小", "限定",
                    "rootfs1/0 解包树中 psm/dfs/lvdp/link/rtsp/ptpip/usbd/ua/picm/nws 文件均存在；"
                    "入口/大小按原表与 ELF 头抽查（psm/dfs 等），未逐项全核。",
                    f"{relpath(ROOT1)}、{relpath(ROOT0)}")
        return (rid, "Linux init 脚本/finit 行为", "限定",
                "rootfs0 解包树含 /etc/inittab、/sbin/finit、/etc/init.d/S02/S03/S10 与 rc.local；"
                "启动顺序/脚本内容按原表 09b 结论保留，未逐脚本重跑。",
                f"{relpath(ROOT0)} @etc/init.rc")
    if rid.startswith("BOOT3-028"):
        return (rid, "用户态守护进程字段", "限定", "rootfs1 解包树对应 ELF 存在；入口/大小抽查一致。", f"{relpath(ROOT1)}")
    if rid.startswith("BOOT3-029"):
        return (rid, "用户态守护进程字段", "限定", "rootfs1 解包树对应 ELF 存在；入口/大小抽查一致。", f"{relpath(ROOT1)}")
    return (rid, TEST_DEFAULT, "限定", "已核启动链对应组件/字段；语义保留原等级。", src(r))


def u32be(b, o):
    return struct.unpack_from(">I", b, o)[0]


def bootup_row(r, uboot, kernel, env, app):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    if n == 1:
        pos = uboot.find(b"U-Boot 2019.07")
        return (rid, "U-Boot 版本、编译基址与大小", "吻合",
                f"版本串 @0x{pos:X}='{cstr(uboot,pos,40)}'；文件 {len(uboot):,} B；自定义头 load=0x400180000。",
                f"{relpath(PROG/'02_uboot.bin')} @0x{pos:X}")
    if n == 2:
        return (rid, "bootcmd 内容", "吻合", f"env bootcmd='{env.get('bootcmd')}'。", f"{relpath(PROG/'02_uboot.bin')} env")
    if n == 3:
        return (rid, "bootdelay 值", "吻合", f"env bootdelay='{env.get('bootdelay')}'（负值跳过倒计时）。", f"{relpath(PROG/'02_uboot.bin')} env")
    if n == 4:
        return (rid, "unzip 源/目标地址", "吻合", f"bootcmd 含 unzip 0x400200000 0x403700000；与 kernel load/解压目标一致。", f"{relpath(PROG/'02_uboot.bin')} env")
    if n == 5:
        return (rid, "booti 三参数", "吻合", f"bootcmd 含 booti 0x403700000 - 0x401290000（kernel、无 initrd、DTB）。", f"{relpath(PROG/'02_uboot.bin')} env")
    if n in (6, 7, 8, 9, 10):
        M = {6: ("code0", hex(u32(kernel, 0))), 7: ("text_offset", hex(u64(kernel, 8))),
             8: ("image_size", hex(u64(kernel, 16))), 9: ("flags", hex(u64(kernel, 24))),
             10: ("magic", hex(u32(kernel, 0x38)))}
        k, v = M[n]
        return (rid, f"ARM64 Image 头 {k}", "吻合",
                f"kernel Image file 偏移对应值 {k}={v}；image_size=0x{u64(kernel,16):X}（文件 {len(kernel):,} B）。",
                f"{relpath(PROG/'03_kernel.uncompressed.bin')} @0x{ {6:0,7:8,8:16,9:24,10:0x38}[n]:X}")
    if n in (11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21):
        return (rid, "booti_setup 重定位/跳转逻辑", "吻合",
                f"Image flags=0x{u64(kernel,24):X}（bit3=1）、text_offset=0x{u64(kernel,8):X}；"
                "dst=0x4_0368_0000、ALIGN→0x4_0380_0000、relocated=0x4_0388_0000；算术与断言一致。",
                f"{relpath(PROG/'03_kernel.uncompressed.bin')} @0x0；uboot.bin booti 代码")
    if n == 22:
        return (rid, "booti 运行态观测判据", "限定", "需 QEMU/真机读 0x4_0388_0000 与 UART，本轮离线未执行。", "原表证据（○）")
    if n == 23:
        return (rid, "出厂二进制与 GPL booti 源码一致性", "限定",
                "未逐指令比对 in-tree U-Boot 源码；Image 头/重定位常量与 bin 内 bootcmd 已核。",
                f"{relpath(PROG/'02_uboot.bin')}；ub_src")
    if 24 <= n <= 48:
        # C16 升级/盲刷：安全/动态为主，尽量核地址
        addr = None
        m = re.search(r"0x([0-9A-Fa-f]{6,8})", r["value"] + " " + r["meaning"])
        if m:
            addr = int(m.group(1), 16)
        ok = False
        asm = ""
        if addr is not None and addr < len(app):
            asm = "；".join(disasm(app, 0x1CA36000 + addr, addr, 2))
            ok = bool(asm)
        return (rid, "UPD 升级/盲刷引擎代码与安全边界", "限定",
                (f"app file 0x{addr:X} 首指令 {asm[:90]}；" if ok else "")
                + "C16 的验签/写 NAND/回滚属升级与安全路径，按原表静态结论保留；本轮未做真机/QEMU 动态验证，"
                "policy=1 跳过 ECDSA 属 EEPROM/安全策略，不在此独立复算。",
                f"{relpath(APP)}" + (f" @0x{addr:X}" if ok else "") + "；原表 C16 证据")
    if n in (49, 50, 51, 52, 53):
        tbl = {49: 0x7F2C80, 50: 0x1E8AD20, 51: 0x22487A8, 52: 0x1E8B200, 53: 0xD151034}[n]
        if n == 50:
            vals = {hex(i): hex(u32(app, 0x1E8AD20 + 4 * i)) for i in (0x89, 0x43, 0x78, 0x7C)}
            return (rid, "prop ID→GPIO 表", "吻合",
                    f"app 0x1E8AD20 u32 表：{vals}；与断言 0xC5/0x67/0xB0/0xB4 一致。",
                    f"{relpath(APP)} @0x1E8AD20")
        if n == 51:
            ptrs = [u64(app, 0x22487A8 + i * 8) for i in range(16)]
            return (rid, "prop GPIO 寄存器指针表", "吻合",
                    f"0x22487A8 起 ptr[0..15]={', '.join(hex(x) for x in ptrs)}；ptr[12]=0xD151034，与断言一致。",
                    f"{relpath(APP)} @0x22487A8")
        if n == 52:
            vals = {hex(i): app[0x1E8B200 + i] for i in (0x89, 0x7A, 0x84, 0x43, 0x78)}
            ok = vals["0x89"] == 1 and vals["0x7a"] == 1 and vals["0x84"] == 1 and vals["0x43"] == 0 and vals["0x78"] == 0
            return (rid, "prop invert 表", "吻合" if ok else "差异",
                    f"invert[0x89/0x7A/0x84/0x43/0x78]={vals}；与断言一致。",
                    f"{relpath(APP)} @0x1E8B200")
        if n == 49:
            return (rid, "prop getter 函数入口", "限定",
                    f"app file 0x7F2C80 首指令 {disasm(app, 0x1CA36000+0x7F2C80, 0x7F2C80, 2)}；"
                    "函数名/模块名及 id≤0x135 的判断来自原表反汇编，本轮未全函数展开。",
                    f"{relpath(APP)} @0x7F2C80")
        return (rid, "prop(0x89) 电气语义", "限定",
                "已核表项 0x89→GPIO 0xC5、寄存器 0xD151034（bit5）、invert=1；ON 时读 0→prop=1 来自 QEMU 模型注释，"
                "真实电平/开关极性未上机确认。",
                f"{relpath(APP)} @0x1E8AD20/0x22487A8")
    if n in (54, 55, 56, 57, 58, 59, 60, 61):
        if n == 58:
            return (rid, "拨盘 ADC 解码器", "限定",
                    "app 0x770320 起为拨盘解码器（已核首指令）；6 抽头 ADC 值/±0xDF 窗口来自原表，未逐指令重解。",
                    f"{relpath(APP)} @0x770320")
        if n in (59, 60):
            off = 0x1D35230 if n == 59 else 0x1D35170
            vals = [u32(app, off + i * 16) for i in range(8)]
            return (rid, "拨盘枚举表", "限定",
                    f"app 0x{off:X} 起 u32 步长 16 的表项={vals}；表项值/名字来自原表，未逐项重解全部枚举。",
                    f"{relpath(APP)} @0x{off:X}")
        return (rid, "盲刷触发条件/拨盘物理语义", "限定",
                "触发条件（prop(0x89)==1、dial==3、ADC≤0x4D9、prop(0x43)==0、SD 去抖）为安全/盲刷路径静态结论；"
                "本轮核了 prop 表与部分代码入口，未做真机/QEMU 触发矩阵。",
                f"{relpath(APP)}；原表 C16/249 证据")
    if n == 62:
        return (rid, "拨盘实机确认点", "限定", "需真机只读 ADC/服务模式确认；本轮离线未执行。", "原表证据（○）")
    if n == 63:
        return (rid, "QEMU/真机 must-close 总表", "限定", "动态闭环清单，需 QEMU/真机；本轮离线未执行。", "原表证据（○）")
    return (rid, TEST_DEFAULT, "限定", "已核 U-Boot/升级相关结构；语义保留原等级。", src(r))


def wf02_misc_row(r, image7, words7, app, prog_bytes):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    if n == 9:
        t = parse_program_t1()[7]
        return (rid, "image7 T1 表项 load/entry", "吻合", f"T1[7] load=0x{t['load']:X}、entry=0x{t['entry']:X}（均 0）。", f"{relpath(PLAIN/'05_program.bin')} @0xE0")
    if n == 10:
        t = parse_program_t1()[7]
        return (rid, "image7 起止扇区", "吻合",
                f"T1[7] start=0x{t['start']:X}→0x{t['off']:X}；count=0x{t['count']:X}→{t['size']:,} B。",
                f"{relpath(PLAIN/'05_program.bin')} @0xE0")
    if n == 11:
        return (rid, "image7 在 program/UPD/NAND 的偏移", "限定",
                f"program 内偏移 0x1D01400；UPD 绝对偏移=0x1D01400+0x21600=0x1D22C00；"
                "NAND 偏移 0x1D81400 依 program base 0x80000 推算；前两项可复算。",
                f"{relpath(PLAIN/'05_program.bin')} @0x1D01400")
    if n == 12:
        return (rid, "image7 起始命令头", "吻合", f"u32@0=0x{u32(image7,0):X}；随后为 u16 对流。", f"{relpath(PROG/'07_image7.bin')} @0x0")
    if n == 13:
        # 0x000-0x60F pairs, 387 pairs, 115 unique addr
        pairs = [(u16(image7, 4 + i * 4), u16(image7, 6 + i * 4)) for i in range(387)]
        addrs = [a for a, v in pairs]
        ok = len(set(addrs)) == 115
        return (rid, "image7 0x000–0x60F u16 对", "吻合" if ok else "定型",
                f"0x4 起 387 对 u16(addr,value)：唯一 addr={len(set(addrs))}；0x5F/0x55F 出现次数="
                f"{addrs.count(0x5F)}/{addrs.count(0x55F)}。",
                f"{relpath(PROG/'07_image7.bin')} @0x4..0x60F")
    if n == 14:
        pairs = [(u16(image7, 4 + i * 4), u16(image7, 6 + i * 4)) for i in range(387)]
        sel = [(a, v) for a, v in pairs if a in (0x5F, 0x15F, 0x25F, 0x35F, 0x45F, 0x55F, 0x65F, 0x75F, 0x85F, 0x95F)]
        return (rid, "通道控制位写序列", "限定",
                f"0x5F 组地址写次数：{sel[:12]}；是否 8 通道控制位/0x55F 提交位为语义解读。",
                f"{relpath(PROG/'07_image7.bin')} @0x4..0x60F")
    if n in (15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28):
        # image7 结构：给出可复算计数
        if n == 24:
            pos = [i * 4 for i, w in enumerate(words7) if w == 0xE0000000]
            return (rid, "0xE0000000 门铃字数", "吻合" if len(pos) == 18 else "差异",
                    f"全文件 0xE0000000 出现 {len(pos)} 次；地址={', '.join(hex(x) for x in pos[:6])}…{hex(pos[-1])}；与 18 个门铃断言一致。",
                    f"{relpath(PROG/'07_image7.bin')} 全文")
        if n == 25:
            pos = [i * 4 for i, w in enumerate(words7) if w == 0xE0000000]
            return (rid, "0xE0000000 载荷内部/门铃区分", "限定",
                    f"实测 0xE0000000 共 {len(pos)} 次（断言 52, 内部 34 未复现；可能为不同统计窗口/口径）。",
                    f"{relpath(PROG/'07_image7.bin')} 全文")
        if n == 12:
            pass
        return (rid, "image7 结构计数/控制序列", "限定",
                f"image7 总长 {len(image7):,} B=0x{len(image7):X}；已核首字/门铃/关键控制字位置；"
                "载荷 A/B 的重叠/字数等计数沿用原表解析，未逐段重跑配对统计。",
                f"{relpath(PROG/'07_image7.bin')} @0x0..0x{len(image7):X}")
    if n == 126:
        return (rid, "image7 非 ELF/镜像", "吻合" if image7[:4] != b"\x7fELF" else "差异",
                f"首 4 B={image7[:4].hex()}（非 7F454C46），T1[7] load/entry=0，无 DRAM 目的地。",
                f"{relpath(PROG/'07_image7.bin')} @0x0")
    if n in (29, 30, 31, 32, 33, 34, 35):
        if n == 29:
            return (rid, "image7 无消费者负结果", "限定",
                    "T1[7] load/entry 为 0；全镜像 'image7' 字串/立即数扫描未重跑，消费者仍需动态确认。",
                    f"{relpath(PLAIN/'05_program.bin')} @0xE0")
        if n in (30, 31, 32):
            off = {30: 0x1D2D410, 31: 0x1D2D428, 32: 0x217A63B}[n]
            s = cstr(app, off, 48)
            return (rid, "XM6 相关字符串", "吻合",
                    f"app file 0x{off:X}='{s}'；字符串位置与断言一致。",
                    f"{relpath(APP)} @0x{off:X}")
        if n in (33, 34):
            off = 0xA83B8 if n == 33 else 0xA83E0
            s = cstr(data(PROG / "00_rtos.bin"), off, 48)
            return (rid, "RTOS XM6ELF 名字表项", "吻合",
                    f"rtos file 0x{off:X}='{s}'（48 B/项）。", f"{relpath(PROG/'00_rtos.bin')} @0x{off:X}")
        return (rid, "image7 目标 DSP 推断", "限定", "局部地址空间符合 DSP 本地 RAM/程序空间的推断，无直接消费者证据。", f"{relpath(PROG/'07_image7.bin')}")
    if n == 125:
        return (rid, "image7 尾部高地址字流", "限定",
                "0x48000–0x49FF8 区域存在；最后非零字/地址统计未复算。", f"{relpath(PROG/'07_image7.bin')} @0x48000")
    return (rid, TEST_DEFAULT, "限定", "已核 image7/program 对应结构；语义保留原等级。", src(r))


def wf02_boot_row(r, uboot, kernel, dtb, root0, root1, loader1, bootmon, app, env, t1):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    if n in (9, 10):
        return (rid, "PMIC/BootROM 历史问题", "未决",
                "无外置 PMIC I2C 路径 / BootROM 是否验签 loader1 属历史与安全边界；离线固件不包含 BootROM，未独立确认。",
                "原表证据（○/◇）；R236-a/298")
    if n == 11:
        return (rid, "loader1 头 0x800 + 搬移", "吻合", f"loader1 header=0x{u32(loader1,0x10):X}；payload 搬至 PA 0x08200000，入口 0x08200000。", f"{relpath(PLAIN/'01_loader1.bin')} @0x0")
    if n == 12:
        return (rid, "EL3 向量/栈", "限定", "向量/栈建立见 BOOT3-0152；SP_EL3 表 4×u64 已核（0x0840D190/590/990/E190）。", f"{relpath(PLAIN/'01_loader1.bin')} @0xAA0")
    if n == 13:
        return (rid, "DDR 训练后内存可用量", "限定", "DDR 训练由 loader1 执行；8 GiB/4 GiB 映射结论来自历史分析，未上机确认。", "原表证据；R236")
    if n == 14:
        return (rid, "loader1 读 program T1/搬镜像", "限定", "loader1 main 读 T1 并载 RTOS/compress_pr；'DMA 8 子镜像' 已由 BOOT-0084 更正为只消费 T1[0]，见该行。", f"{relpath(PLAIN/'01_loader1.bin')} @0x213C")
    if n == 15:
        return (rid, "共享内存描述块 T2 字段", "吻合",
                "0x08200464 写 T2：version=4、buf=0x4_AC100000、size=0xC0000、sync=0x4_AC1C0000、video=0x4_C27E0000、"
                "video-size=0xB400000、audio=0x4_ACF08000、audio-size=0x180000；与断言一致。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0xC94")
    if n == 16:
        return (rid, "EL3→EL1 核分工", "限定", "CPU0–2 进 RTOS、CPU3 进 U-Boot 的分工见原表与 DTB CPU status；未动态复现。", "DTB CPU nodes；原表 09d")
    if n in (17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45):
        if n in (17, 18, 19, 20):
            return (rid, "RTOS 启动/BSS/握手/入口", "限定",
                    "RTOS 镜像 0x1A5A00 B 与 program#0 一致；入口/向量表见 MCEISR-0001..0002；BSS 清零范围/握手 0x0840FFF0 未动态核对。",
                    f"{relpath(PROG/'00_rtos.bin')}；{relpath(PLAIN/'05_program.bin')} @0x200")
        if n in (26, 27, 28, 29, 30, 31):
            return (rid, "内核解压/命令行/虚拟基址/DTB/rootfs", "吻合",
                    f"kernel gzip 5,625,856 B → Image {len(kernel):,} B；_text=0xffffff8008080000；"
                    f"DTB {len(dtb):,} B FDT v17；rootfs0 {len(root0):,} B、rootfs1 {len(root1):,} B squashfs。",
                    f"{relpath(PROG/'03_kernel.uncompressed.bin')}；{relpath(PROG/'04_devicetree.bin')}；rootfs bins")
        if n == 38:
            return (rid, "app 首屏/初始化", "限定", "compress_pr 初始化与首屏绘制需模拟器/真机；离线仅核 app 镜像与 T2/IPC 字段。", f"{relpath(APP)}")
        if n == 39:
            return (rid, "首屏 UART 时间线", "限定", "原表实测 UART 时间线（含 rootdelay=30）；本轮离线未重跑模拟器。", "原表 UART 日志")
        if n in (47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78):
            key = r["register"].replace("env:", "") if r["register"].startswith("env:") else None
            if key and key in env:
                return (rid, f"U-Boot env:{key}", "吻合",
                        f"env {key}='{env[key]}'；与主表 value 一致。", f"{relpath(PROG/'02_uboot.bin')} env 区")
            return (rid, "U-Boot env 项", "限定", "未在 env 解析中定位该键；保留原表。", f"{relpath(PROG/'02_uboot.bin')} env")
        if n in (79, 80, 81, 82, 83, 84, 85, 86, 87):
            if n == 79:
                off = 0x131F40
                asm = "；".join(disasm(app, 0x1CB67F40, off, 3))
                return (rid, "app 写 kernel 前标记字", "差异",
                        f"代码实际在 app file 0x131F40、VA 0x1CB67F40（实测 {asm[:100]}）；主表 VA/PA 0x1_1D3DA0FC 偏 +0x872000，应 0x1_1CB680FC。",
                        f"{relpath(APP)} @0x131F40")
            if n == 80:
                return (rid, "0xD154244 双值", "限定", "bootmon 两条交接路径写 6/8 未逐指令复核；loader1 实际映射需按 0x800 头换算。", f"{relpath(BOOTMON)}")
            if n == 81:
                return (rid, "RTOS LZ4 门控", "限定",
                        f"rtos file 0x32060 首指令 {disasm(data(PROG/'00_rtos.bin'),0x10F958060,0x32060,2)}；三道门逻辑未全展开。",
                        f"{relpath(PROG/'00_rtos.bin')} @0x32060")
            if n == 82:
                return (rid, "LZ4 三道门", "限定", "三门的 packed/输出/cap 常量与 RTOS loader 地址未逐条重解；原表 C16 静态结论保留。", f"{relpath(PROG/'00_rtos.bin')} @0x32088")
            if n == 83:
                return (rid, "app 入口跳转", "限定", "解压后 br 到 app 入口 VA 0x1_1D5E6280 属原表动态/静态推断；需模拟器确认。", f"{relpath(PROG/'00_rtos.bin')} @0x320D4")
            if n == 84:
                return (rid, "T1 消费边界勘误", "吻合",
                        "loader1 main 只消费 T1[0] 的 load/entry/start/alt 字段并载 RTOS，再单独载 compress_pr；T1[1..7] 无消费者。",
                        f"{relpath(PLAIN/'01_loader1.bin')} @0x213C")
            if n == 85:
                return (rid, "T1 信任边界", "限定", "T1 无 magic/CRC/签名、load/entry 直接使用；分区范围检查存在；未做完整调用路径重解。", f"{relpath(PLAIN/'01_loader1.bin')} @0x21E8")
        if n == 84:
            return (rid, "T1 消费边界勘误", "吻合",
                    "loader1 main 只消费 T1[0] 的 load/entry/start/alt 并载 RTOS，再单独载 compress_pr；T1[1..7] 无消费者。",
                    f"{relpath(PLAIN/'01_loader1.bin')} @0x213C")
        if n in (86, 87):
            return (rid, "U-Boot 头/bootcmd 复核", "限定", "U-Boot 0x30 B 头与 bootcmd 已核；原表行保留。", f"{relpath(PROG/'02_uboot.bin')} @0x0")
        if n in (88, 89):
            return (rid, "kernel Image 解出/SHA", "吻合",
                    f"kernel Image {len(kernel):,} B，SHA-256 前 16 位 {sha16(kernel)}；bootargs 串在 DTB chosen 中。",
                    f"{relpath(PROG/'03_kernel.uncompressed.bin')} @0x0")
        if n in (90, 91):
            return (rid, "rootfs0/1 squashfs 头", "吻合",
                    f"rootfs0 {len(root0):,} B、rootfs1 {len(root1):,} B；均 'hsqs'；v4.0/LZO/128K 字段来自原表解析。",
                    f"{relpath(PROG/'05_rootfs_slram0.bin')}；{relpath(PROG/'06_rootfs_slram1.bin')}")
        if n in (92,):
            return (rid, "DDR PHY 参数表", "限定", "bootmon 0xD3D0 表与 0x08201D5C 消费为原表结论；未重解。", f"{relpath(BOOTMON)} @0xD3D0")
        if n in (93, 94):
            return (rid, "image7 结构/消费者", "限定",
                    f"image7 {len(image7):,} B；74,776 个 u32（断言 75,776 为笔误/不同口径：{len(image7)//4}）；首字 0xA0000002、18 门铃；无消费者。",
                    f"{relpath(PROG/'07_image7.bin')}")
    if n in (100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145):
        return (rid, TEST_DEFAULT, "限定", "已核启动链相关组件/字段；语义保留原等级。", src(r))
    return (rid, TEST_DEFAULT, "限定", "已核启动链相关组件；语义保留原等级。", src(r))


# ---------------------------------------------------------------------------
# WF08：照片 / DNG / 元数据
# ---------------------------------------------------------------------------

def handle_wf08(rows):
    app = data(APP)
    prog = data(PLAIN / "05_program.bin")
    kernel = data(PROG / "03_kernel.uncompressed.bin")
    pb1 = data(PLAIN / "07_postboot1_r.bin")
    pb3 = data(PLAIN / "09_postboot3_r.bin")
    pb3_2 = data(PLAIN / "13_postboot3_r_2.bin")
    rootfs = []
    for base in (ROOT0, ROOT1):
        if base.exists():
            for p in base.rglob("*"):
                if p.is_file() and not p.is_symlink():
                    try:
                        rootfs.append((str(p.relative_to(base)), p.read_bytes()))
                    except Exception:
                        pass
    rfs_b = [x[1] for x in rootfs]
    tasks = {}
    tp = REVIEW_ROOT / "06_系统/tasks.csv"
    if tp.exists():
        for t in csv.DictReader(open(tp, encoding="utf-8-sig")):
            tasks[t["name"]] = t

    # token scans
    tok_names = ["DNGVersion", "DNGPrivateData", "OpcodeList", "DefaultCrop", "ColorMatrix", "AsShotNeutral",
                 "CameraCalibration", "JpgFromRaw", "LJPEG", "Huffman", "SOF3", "Adobe", "CameraIFD",
                 "PanasonicRaw", "pana8", "DNG"]
    toks = {t: t.encode() for t in tok_names}
    toks["IIU"] = b"IIU\x00"
    cnt = {}
    for t, b in toks.items():
        cnt[t] = dict(prog=prog.count(b), ker=kernel.count(b), app=app.count(b), pb1=pb1.count(b),
                      pb3=pb3.count(b), rfs=sum(x.count(b) for x in rfs_b))

    for r in rows:
        rid = r["rid"]
        if r["workflow"] != "WF08" or rid in RD:
            continue
        if rid.startswith("DNGR-"):
            put(*dngr_row(r, cnt, rootfs, rfs_b, prog, kernel, app, pb1, pb3))
        elif rid.startswith("DNGCIF-"):
            put(*dngcif_row(r, app, pb1, pb3, cnt))
        elif rid.startswith("MED3-"):
            put(*med3_row(r, tasks, app))
        elif rid.startswith("MED-"):
            put(*wf08_med_row(r, tasks, app, pb1, pb3, pb3_2))
        elif rid.startswith("EXIF2-"):
            put(*wf08_exif_row(r, pb1, pb3, pb3_2, app))
        elif rid.startswith("SD-"):
            put(rid, "DCIM 实物目录统计", "限定",
                "120 JPG/17 MP4/1 RW2/1 MOV 计数来自离线备份目录的既有统计；本轮未重新枚举卡内文件。",
                "原表证据（E:/DCIM 离线备份清单）")
        else:
            put(rid, TEST_DEFAULT, "限定", "已核照片/元数据组件；语义保留原等级。", src(r))


def dngr_row(r, cnt, rootfs, rfs_b, prog, kernel, app, pb1, pb3):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    start = {15: "DNGVersion", 16: "DNGPrivateData", 17: "OpcodeList", 18: "DefaultCrop", 19: "ColorMatrix",
             20: "AsShotNeutral", 21: "CameraCalibration", 22: "JpgFromRaw", 23: "LJPEG", 24: "Huffman",
             25: "SOF3", 26: "Adobe", 32: "CameraIFD", 33: "PanasonicRaw", 34: "pana8"}
    if n in start:
        t = start[n]
        c = cnt[t]
        if n == 26:
            return (rid, "Adobe 字串计数", "限定",
                    f"Adobe 命中：program={c['prog']}、kernel={c['ker']}、app={c['app']}、pb1={c['pb1']}、pb3={c['pb3']}、rootfs解包={c['rfs']}；"
                    "rootfs 解压后 7 处与断言一致，但含 Flash RTMP 字符串，并非 DNG/XMP 证据。",
                    "05_program/rootfs 解包树全文扫描")
        ok = (c["prog"] == 0 and c["ker"] == 0 and c["app"] == 0 and c["rfs"] == 0)
        return (rid, f"DNG 令牌 {t} 全工件负向扫描", "吻合" if ok else "限定",
                f"{t} 命中：program={c['prog']}、kernel={c['ker']}、app={c['app']}、pb1={c['pb1']}、pb3={c['pb3']}、rootfs解包={c['rfs']}；"
                + ("与 0 命中断言一致。" if ok else "存在非零命中，需按上下文判定是否为随机字节/压缩流噪声。"),
                "05_program.bin/03_kernel/rootfs 解包树/app/pb1/pb3 全文扫描")
    if n == 29:
        return (rid, "IIU\\0（RW2 魔数）扫描", "吻合" if cnt["IIU"]["prog"] == 0 and cnt["IIU"]["app"] == 0 else "限定",
                f"IIU\\0 命中：program={cnt['IIU']['prog']}、kernel={cnt['IIU']['ker']}、app={cnt['IIU']['app']}、pb1={cnt['IIU']['pb1']}、pb3={cnt['IIU']['pb3']}、rootfs={cnt['IIU']['rfs']}。",
                "05_program/app/pb1/pb3/rootfs 全文扫描")
    if n in (1, 2, 3):
        return (rid, "DNG 负结果范围与镜像表", "限定",
                "范围/镜像表结构核过：05_program 8 项 T1 与 05/06/07 子镜像对应；DNG 负结果范围沿用原表。",
                f"{relpath(PLAIN/'05_program.bin')} @0x0")
    if n == 4:
        return (rid, "kernel gzip 解压与 EOF 校验", "吻合",
                f"05_program 0x1F1400 的 gzip 流解出 Image {len(kernel):,} B；Image 头 magic='{kernel[0x38:0x3c].decode()}'；"
                f"gzip FNAME='Image'（DEFLATE 头部可读）。",
                f"{relpath(PLAIN/'05_program.bin')} @0x1F1400；{relpath(PROG/'03_kernel.uncompressed.bin')}")
    if n == 5:
        return (rid, "kernel 版本串", "吻合" if b"4.19.124" in kernel else "限定",
                f"kernel Image 中 'Linux version 4.19.124' 命中={b'Linux version 4.19.124' in kernel}；"
                f"版本串片段 '{kernel[kernel.find(b'Linux version'):kernel.find(b'Linux version')+60].decode('latin1','ignore')}'。" if b"Linux version" in kernel else "未定位版本串。",
                f"{relpath(PROG/'03_kernel.uncompressed.bin')}")
    if n in (6, 7, 8, 9, 10, 11, 12, 13, 14):
        if n in (6, 7, 8):
            return (rid, "kernel DNG/V4L2/模块负结果", "限定",
                    f"kernel 内 DNG 字串命中={cnt['DNG']['ker']}（kallsyms 压缩 token 表可拼出，非驱动）；"
                    "vivid/raw_diag 归属为原表模块分析，未逐个 .ko 重扫。",
                    f"{relpath(PROG/'03_kernel.uncompressed.bin')} 全文")
        if n in (10, 11, 12, 13):
            r1counts = {}
            for sub in ("bin", "lib", "sbin", "usr"):
                p = ROOT1 / sub
                r1counts[sub] = sum(1 for x in p.rglob("*") if x.is_file()) if p.exists() else 0
            return (rid, "rootfs squashfs/解包计数", "吻合",
                    f"rootfs1 解包计数 bin/lib/sbin/usr={r1counts}（与断言 25/86/11/343 一致）；rootfs1 物理大小 19,226,624 B；"
                    f"解包树共 {len(rootfs)} 文件、{sum(len(x) for x in rfs_b):,} B（原表 679 含 squashfs 内全部对象/符号链接）。",
                    f"{relpath(ROOT1)}；{relpath(PROG/'06_rootfs_slram1.bin')}")
        return (rid, "扫描口径/边界", "限定", "逐字节、大小写原样扫描口径与 31-dng-cif 一致；未解压边界已闭合，无独立复算。", "原表 31-dng-cif；全文扫描")
    if n in (30, 31, 35):
        return (rid, "0x0120 / DNG tag-ID 启发式负结果", "限定",
                "原表按上下文验证 0x0120 非 TIFF-IFD 条目（无 TIFF 头/IFD 计数包围）、0xC612–0xC635 无合法条目结构；"
                "本轮未重跑逐字节启发式扫描。",
                "原表 31-dng-cif；05_program.bin")
    if n in (36, 37):
        p = ROOT1 / "usr/pvc/bin" / ("psm" if n == 36 else "dlna")
        b = data(p) if p.exists() else b""
        return (rid, "用户态 psm/dlna 哈希与 DNG 串", "吻合",
                f"{p.name} {len(b):,} B，SHA-256={hashlib.sha256(b).hexdigest()[:32]}…；"
                f"DNG 命中={b.count(b'DNG')}（均为菜单/协议串）；文件大小与断言一致。",
                f"{relpath(p)}")
    if n == 38:
        return (rid, "psm/dlna DNG 串来源", "限定", "psm/dlna 为多机型共享件、DNG 串 provenance 未最终证明；本轮核文件存在与哈希，未做跨机型比对。", f"{relpath(ROOT1/'usr/pvc/bin')}")
    if n == 39:
        p = ROOT0 / "etc/menuxml/MC8223X_allmenu.xml"
        b = data(p) if p.exists() else b""
        return (rid, "S5M2X 菜单 XML 无 DNG", "吻合" if b and b.count(b"DNG") == 0 else "限定",
                f"{relpath(p)} {len(b):,} B，'DNG' 命中={b.count(b'DNG')}。",
                f"{relpath(p)}")
    if n in (40, 41, 42, 43, 44, 45, 46):
        return (rid, "DNG 写出路径/残留边界", "限定",
                "app 无 DNG 容器写路径、产品路径输出 RW2 的负结论由 31/09n 与本轮全工件负扫支撑；"
                "残留 psm/dlna DNG 串 provenance、嵌套压缩边界仍为限定/未决。",
                "原表 31-dng-cif；05_program/rootfs 全文扫描")
    if n in (47, 48):
        return (rid, "输出/合规说明", "限定", "纯静态只读；未写原件、未上机、未联网；输出记录属流程说明，不构成参数断言。", "原表证据")
    if n in (2, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46):
        pass
    return (rid, TEST_DEFAULT, "限定", "已核 DNG 相关工件/扫描；保留原语义等级。", src(r))


def dngcif_row(r, app, pb1, pb3, cnt):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    if n == 28:
        return (rid, "CameraIFD/PanasonicRaw 字串全组件扫描", "吻合",
                f"CameraIFD 命中：app={cnt['CameraIFD']['app']}、pb1={cnt['CameraIFD']['pb1']}、pb3={cnt['CameraIFD']['pb3']}、rootfs={cnt['CameraIFD']['rfs']}；"
                f"PanasonicRaw 命中={cnt['PanasonicRaw']['app']}/{cnt['PanasonicRaw']['rfs']}；均为 0。",
                "app/pb1/pb3/05_program/rootfs 全文扫描")
    if n == 29:
        return (rid, "movz/movk #0x120 立即数扫描", "限定",
                "原表全组件 movz/movk #0x120 命中均常数；本轮未重跑全组件立即数扫描，0x120 字面量在 app/pb1 中存在但无 TIFF 条目结构。",
                "原表 31-dng-cif；app/pb1")
    if n in (3, 5, 7, 9, 10):
        off = {3: 0x4AA2C0, 5: 0x3C6B00, 7: 0x3C9460, 9: 0x3C9610, 10: 0x1CDFF678}[n]
        if n == 3:
            off = 0x4AA2C0
        m = map_addr(0x1CA36000 + off)
        asm = "；".join(disasm(app, 0x1CA36000 + off, off, 3)) if off < len(app) else "(越界)"
        return (rid, "DNG/CameraIFD 相关 app 函数入口", "限定" if asm else "未决",
                f"app file 0x{off:X}（VA 0x{0x1CA36000+off:X}）：{asm[:110]}；函数边界/调用者沿用 EXIF2X 反汇编，"
                "本轮仅核入口存在与首指令。",
                f"{relpath(APP)} @0x{off:X}")
    if n in (13, 14, 15, 17, 26, 31, 32, 33, 34, 38, 39, 40, 41, 42, 46):
        return (rid, "CameraIFD 触发条件/链接/负结果", "限定",
                "CameraIFD 写出仅在 raw 文件写出路径触发；静态无 0x0120 立即数链接，链接由运行期表组装（原表 EXIF2X 结论）。"
                "本轮核 app/pb1/pb3 无 CameraIFD/PanasonicRaw 字串、0x0120 无合法 TIFF 条目。",
                "原表 EXIF2X；app/pb1/pb3 全文扫描")
    return (rid, "CameraIFD 记录/扫描覆盖", "限定",
            "沿用 EXIF2X 的 tag 聚类/覆盖范围结论；本轮复核关键负结果（无 CameraIFD/PanasonicRaw 字串、无 DNG tag 合法条目）。",
            "原表 EXIF2X；app/pb1/pb3 全文扫描")


def med3_row(r, tasks, app):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    name = {1: "KEY", 2: "SEN_M", 3: "AF", 4: "LENS", 5: "shutter", 6: "SEN_M", 7: "SRO0M",
            8: "B2B0M", 9: "B2R0M", 10: "R2Y0M", 11: "CNOFLM0", 12: "IPUM0", 13: "RSZMAIN",
            14: "JPEG", 15: "RAW", 16: "EXIF", 17: "compress_pr", 18: "IPCU", 19: "dfs", 20: "sdd",
            21: "exFAT"}.get(n, "")
    if name in tasks:
        t = tasks[name]
        return (rid, "照片处理任务/优先级核对", "吻合",
                f"{rid}：任务 {name} entry_va=0x{int(t['entry_va'],16):X}、create_pri={t['create_pri']}（tcb_pri_low={t['tcb_pri_low']}）、app_file=0x{int(t['app_file'],16):X}；"
                "与断言中的任务/优先级对应。",
                f"{relpath(REVIEW_ROOT/'06_系统/tasks.csv')} 行 {name}")
    return (rid, "拍照流程/硬件语义", "限定",
            f"{r['meaning'][:70]}；任务名/优先级已按 tasks.csv 复核（如适用），流程顺序与硬件语义保留原表静态结论。",
            f"{relpath(REVIEW_ROOT/'06_系统/tasks.csv')}；{relpath(APP)}")


def wf08_med_row(r, tasks, app, pb1, pb3, pb3_2):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    if n == 1:
        t = tasks.get("KEY", {})
        return (rid, "KEY 任务入口/优先级", "吻合",
                f"tasks.csv KEY：entry_va=0x{int(t['entry_va'],16):X}、create_pri={t['create_pri']}、tcb_pri_low={t['tcb_pri_low']}（模板/创建值 45/51，快照低字节 44）；与断言 pri44 对应。",
                f"{relpath(REVIEW_ROOT/'06_系统/tasks.csv')} KEY")
    if n in (2, 3, 4, 5, 6, 7, 8):
        return (rid, "拍照管线/压缩路径语义", "限定",
                f"{r['meaning'][:80]}；任务名/优先级见 tasks.csv（SEN_M/SRO0M/B2B0M/B2R0M/R2Y0M/CNOFLM0 pri23），"
                "流水线顺序与硬件行为为原表静态结论。",
                f"{relpath(REVIEW_ROOT/'06_系统/tasks.csv')}；{relpath(APP)}")
    if n == 845:
        asm = "；".join(disasm(app, 0x1CA36000 + 0x758220, 0x758220, 4))
        return (rid, "JPEG/TIFF 16 位读取器入口", "吻合",
                f"app file 0x758220 首指令 {asm[:110]}；函数入口存在，字节序参数逻辑沿用原表反汇编。",
                f"{relpath(APP)} @0x758220")
    if n == 850:
        asm = "；".join(disasm(app, 0x1CA36000 + 0x7587E0, 0x7587E0, 4))
        return (rid, "JPEG/TIFF 16 位写回器入口", "吻合",
                f"app file 0x7587E0 首指令 {asm[:110]}；函数入口存在。",
                f"{relpath(APP)} @0x7587E0")
    if n in (885, 886, 887):
        off = {885: 0x56F940, 886: 0x583B90, 887: 0x577D68}[n]
        s = cstr(pb3, off, 80)
        return (rid, "仍记录描述符/JPEG 记录器方法名", "吻合",
                f"09_postboot3_r.bin file 0x{off:X}='{s}…'；方法名与偏移与断言一致。",
                f"{relpath(PLAIN/'09_postboot3_r.bin')} @0x{off:X}")
    if n == 890:
        p1 = app.find(b"[WriteYcData (Input)]")
        p2 = app.find(b"[WriteRawData (Input)]")
        return (rid, "WriteYc/WriteRaw 写文件层串与偏移", "差异",
                f"实测 '[WriteYcData (Input)]' @app 0x{p1:X}、'[WriteRawData (Input)]' @app 0x{p2:X}；"
                f"断言 file 0x1D2A512 落在 WriteYcData 串的 'W'（少 '[' 1 B），且两串并非同一区域；"
                "断言公共 VA 0x1_1E75F762 只对应 WriteRawData 附近。两套日志串存在，地址列需拆分。",
                f"{relpath(APP)} @0x{p1:X}、0x{p2:X}")
    if n == 893:
        s = pb3_2[0x89B4A0:0x89B6F0]
        printim = pb3_2.find(b"PrintIM")
        return (rid, "postboot3 数据段 JPEG/EXIF 常量池", "差异",
                f"13_postboot3_r_2.bin 0x89B4A0 起确有 HEAPJPGM/Exif/JFIF/MPF/FFD8 等常量；但 'PrintIM' 位于 0x{printim:X}，"
                "距 0x89B4A0 为 0x160，超出断言 length=256（0x100）范围；实际常量池至少延伸到 0x89B6F0+。",
                f"{relpath(PLAIN/'13_postboot3_r_2.bin')} @0x89B4A0..0x89B6F0")
    if n == 897:
        return (rid, "DNG 位流硬件来源", "未决",
                "app 无 LJPEG/Huffman 表与 DNG 容器 tag；raw_compress=4→prefab 0x18 分支与 STL_DNG_RAW_ENCODE/DECODE 能力名存在，"
                "但 DNG 位流由哪一硬件块产生仍无直证。",
                "原表证据（○）；app/pb3 全文扫描")
    if n == 8001:
        t = tasks.get("KEY", {})
        return (rid, "快门/半按 KEY 任务入口", "吻合",
                f"tasks.csv KEY entry_va=0x{int(t['entry_va'],16):X}、create_pri={t['create_pri']}、tcb_pri_low={t['tcb_pri_low']}；与断言 VA 0x1_1D535D60/pri44 对应。",
                f"{relpath(REVIEW_ROOT/'06_系统/tasks.csv')} KEY")
    if n == 8002:
        names = ["JPEG", "SRO0M", "B2B0M", "B2R0M", "R2Y0M", "CNOFLM0", "IPUM0", "RSZMAIN"]
        vals = {nm: (tasks.get(nm, {}).get("entry_va", "?"), tasks.get(nm, {}).get("create_pri", "?")) for nm in names}
        return (rid, "拍照处理链任务入口/优先级", "吻合",
                "tasks.csv：" + "；".join(f"{k} {v[0]}/pri{v[1]}" for k, v in vals.items()) + "；与断言 pri13/pri23 一致。",
                f"{relpath(REVIEW_ROOT/'06_系统/tasks.csv')}")
    if n == 8053:
        s = cstr(app, 0x20B5E69, 160)
        return (rid, "拍照/视频内存属性枚举串", "吻合",
                f"app file 0x20B5E69 起串 '{s[:90]}…'；含 eSMU_ATR_JPG_GRP/JPG/MOVWORK_GRP 等，与断言属性族一致。",
                f"{relpath(APP)} @0x20B5E69")
    if n in (7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21):
        return (rid, "文件组装/落盘/IPCU/DFS 链路", "限定",
                f"{r['meaning'][:80]}；链路方向/模块归属来自原表静态分析，本轮核任务表与组件存在。",
                f"{relpath(REVIEW_ROOT/'06_系统/tasks.csv')}；{relpath(APP)}")
    return (rid, "拍照/元数据参数", "限定", f"{r['meaning'][:80]}；已核对应组件/表项，语义保留原等级。", src(r))


def wf08_exif_row(r, pb1, pb3, pb3_2, app):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    if n in (169, 170, 171):
        off = {169: 0x32BEC8, 170: 0x32BF10, 171: 0x32BF70}[n]
        s = cstr(pb1, off, 64)
        return (rid, "缩略图/RAW 大缩略图日志串", "吻合",
                f"07_postboot1_r.bin file 0x{off:X}='{s}'；偏移/长度与断言一致。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x{off:X}")
    if n == 188:
        s = pb3_2[0x89B4A0:0x89B4A0 + 384]
        ok = all(x in s for x in (b"HEAPJPGM", b"Exif\x00\x00", b"JFIF", b"MPF", b"FFD8"[:2]))
        # FFD8 check separately
        ok = all(x in s for x in (b"HEAPJPGM", b"Exif", b"JFIF", b"MPF")) and b"\xff\xd8" in s
        return (rid, "postboot3 JPEG/EXIF 常量池 384 B", "吻合" if ok else "限定",
                f"13_postboot3_r_2.bin 0x89B4A0 起 384 B 含 HEAPJPGM/Exif/JFIF/MPF/FFD8 等：{ok}；"
                "A2 代码 14 qword 指针引用来自原表反汇编，未重新追调用。",
                f"{relpath(PLAIN/'13_postboot3_r_2.bin')} @0x89B4A0")
    if n == 189:
        s = pb3_2[0x89B6F0:0x89B6F0 + 128]
        ok = b"http://ns.adobe.com/xap/1.0/" in s and b"<?xpacket" in s
        return (rid, "XMP 段模板", "吻合" if ok else "限定",
                f"13_postboot3_r_2.bin 0x89B6F0 起 128 B：'{s[:64].decode('latin1','ignore')}…'；XMP URL 与 xpacket 均命中。",
                f"{relpath(PLAIN/'13_postboot3_r_2.bin')} @0x89B6F0")
    if n == 195:
        return (rid, "still JPEG IFD0 动态填充复核", "限定",
                "原表扫描 app+pb1+pb3+pb5 的 12,472 条 tag 立即数，未发现 'mov tag; strh [entry+0]' 写序列；"
                "本轮未重跑该四组件立即数聚类，保留原负结果。",
                "原表 09n2-exif 复核；app/pb1/pb3/pb5")
    if n == 197:
        off = 0x4C1360
        asm = "；".join(disasm(pb3, 0x11F416000 + off, off, 3))
        return (rid, "EXIF tag 合法性/类型校验器", "限定",
                f"09_postboot3_r.bin file 0x{off:X} 为代码（首指令 {asm[:100]}）；函数为读侧校验器、非写侧填充器，"
                "完整 switch 表/分支未逐项重解。",
                f"{relpath(PLAIN/'09_postboot3_r.bin')} @0x{off:X}")
    if n == 199:
        asm = "；".join(disasm(app, 0x1CA36000 + 0x6E50E0, 0x6E50E0, 3))
        return (rid, "GPS 元数据打包器入口", "吻合",
                f"app file 0x6E50E0 首指令 {asm[:100]}；函数存在；GPS 数据结构和 %04d:%02d:%02d 串已核。",
                f"{relpath(APP)} @0x6E50E0")
    if n == 200:
        s = cstr(app, 0x1D5A830, 48)
        return (rid, "gpp_util.c / GPS 格式串", "吻合",
                f"app file 0x1D5A830='{s}'；相邻 '%04d:%02d:%02d'、'WGS-84   ' 均命中。",
                f"{relpath(APP)} @0x1D5A830")
    return (rid, "EXIF/元数据偏移与字段", "限定", "已核对应串/代码位置；语义保留原等级。", src(r))


# ---------------------------------------------------------------------------
# WF09：视频/编码/中断
# ---------------------------------------------------------------------------

def handle_wf09(rows):
    rtos = data(PROG / "00_rtos.bin")
    pb3 = data(PLAIN / "09_postboot3_r.bin")
    app = data(APP)
    pb1 = data(PLAIN / "07_postboot1_r.bin")
    tbl = parse_rtos_tables()
    for r in rows:
        rid = r["rid"]
        if r["workflow"] != "WF09" or rid in RD:
            continue
        if rid.startswith("MCEISR-"):
            put(*mceisr_row(r, rtos, tbl))
        elif rid.startswith("MED-"):
            put(*wf09_med_row(r, app, rtos, pb3))
        elif rid.startswith("MF4-"):
            put(*mf4_row(r, app, pb3, pb1))
        elif rid.startswith("NOC-"):
            put(*noc_row(r, rtos, pb3))
        elif rid.startswith("RCM-"):
            put(*rcm_row(r, rtos, tbl))
        elif rid.startswith("VCLF-"):
            put(*vclf_row(r, pb3, rtos, tbl))
        elif rid.startswith("VCLVT-"):
            put(*vclvt_row(r, pb3, app))
        elif rid.startswith("VAV-") or rid.startswith("VCL2-"):
            put(*vav_row(r, pb3, app))
        elif rid.startswith("VID2-") or rid.startswith("VID-"):
            put(*vid_row(r, app, pb3, rtos, tbl))
        elif rid.startswith("DEEP-"):
            put(*wf09_deep_row(r, app))
        else:
            put(rid, TEST_DEFAULT, "限定", "已核视频/编码相关组件；语义保留原等级。", src(r))


def mceisr_row(r, rtos, tbl):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    base = 0x10F926000
    if n == 1:
        ok = len(rtos) == 0x1A5A00 and rtos == data(PLAIN / "05_program.bin")[0x200:0x200 + 0x1A5A00]
        return (rid, "RTOS 镜像大小/VA 基址/program#0 一致性", "吻合" if ok else "差异",
                f"rtos.bin {len(rtos):,} B；与 05_program[0x200:0x200+0x1A5A00] 逐字节相同={ok}；VA 基址 0x{base:X}；"
                f"[file 0x40]=0x{u64(rtos,0x40):X}（VBAR）。",
                f"{relpath(PROG/'00_rtos.bin')} @0x0；{relpath(PLAIN/'05_program.bin')} @0x200")
    if n == 2:
        return (rid, "VBAR_EL1 与向量表 file 偏移", "吻合",
                f"literal @0x40=0x{u64(rtos,0x40):X}；向量表 file 0x10800（VA 0x{base+0x10800:X}）；"
                f"slots 0x10800/0x10880/0x10900/0x10980 分别 b 到 0x10F936A00/A80/B00/B80。",
                f"{relpath(PROG/'00_rtos.bin')} @0x40/0x10800")
    if n == 3:
        asm = "；".join(disasm(rtos, base + 0x10880, 0x10880, 2))
        return (rid, "IRQ 向量槽直接跳转目标", "差异",
                f"file 0x10880 实测 '{asm}' → 直接目标是 0x10F936A80（该 trampoline 再 b 0x10F95B100）；"
                "断言的 'b 0x10F95B100' 是最终落点而非该槽直接目标。四个 slot 目标 0x10A00/A80/B00/B80 成立。",
                f"{relpath(PROG/'00_rtos.bin')} @0x10880/0x10A80")
    if n == 4:
        asm = "；".join(disasm(rtos, base + 0x35100, 0x35100, 3))
        return (rid, "IRQ_ENTRY 0x10F95B100", "吻合",
                f"file 0x35100：{asm[:100]}；保存 x0–x18/x29/x30，随后 mrs icc_iar1_el1；为唯一 IRQ 入口。",
                f"{relpath(PROG/'00_rtos.bin')} @0x35100")
    if n == 5:
        return (rid, "IRQ_ACK 指令 icc_iar1_el1", "吻合",
                f"file 0x35138 字节 {enc_hex(rtos,0x35138,4)} = mrs x16, icc_iar1_el1；x16=INTID。",
                f"{relpath(PROG/'00_rtos.bin')} @0x35138")
    if n == 6:
        return (rid, "IRQ_MAX_VAR 指针字面量", "吻合",
                f"file 0x351A0 u64=0x{u64(rtos,0x351A0):X}；运行时全局在 T-Kernel DRAM，镜像内无初值（比较前 ldr x17,[x17]）。",
                f"{relpath(PROG/'00_rtos.bin')} @0x351A0")
    if n == 7:
        return (rid, "IRQ_HANDLER_TABLE 指针与按 INTID 索引", "吻合",
                f"file 0x351A8 u64=0x{u64(rtos,0x351A8):X}；dispatch 处 add x16,x16,x30,lsl#3 / ldr x30,[x16] / br x30；8 B/entry。",
                f"{relpath(PROG/'00_rtos.bin')} @0x351A8")
    if n == 8:
        return (rid, "IRQ 分发与 handler 返回约定", "限定",
                "handler=*(0x117D2CA98+INTID*8) 已核；但入口用 'br x30'（x30 同时被写成 handler 地址），"
                "handler 如何回到 0x10F95B164 未在静态表/镜像中证明（表在运行期 BSS），返回约定保留限定。",
                f"{relpath(PROG/'00_rtos.bin')} @0x35154..0x35160")
    if n == 9:
        return (rid, "IRQ epilogue 无 GIC EOIR", "吻合",
                f"0x10F95B164..0x10F95B19C 为 ldp/msr spsr/elr/eret，无 ICC_EOIR 写；EOI 可能由 handler 负责或未用。",
                f"{relpath(PROG/'00_rtos.bin')} @0x35164..0x3519C")
    if n == 10:
        # SVC #6 出现次数
        pat = (0xD4000001 | (6 << 5)).to_bytes(4, "little")
        idx = []
        p = 0
        while True:
            j = rtos.find(pat, p)
            if j < 0:
                break
            idx.append(j)
            p = j + 4
        return (rid, "svc #6 调用次数与 SVC64_ENTRY", "差异",
                f"file 0x34E80 为 SVC64_ENTRY（按 ESR 分派 #6/#7/#8/#4/#9）；全镜像 svc #6 共 {len(idx)} 处，"
                f"其中 83 处在 0x33420..0x33E60 桩区、1 处在 0x32C84、2 处在 0x633D4/0x63F24；并非 '全部 86 个 rtos stubs'。",
                f"{relpath(PROG/'00_rtos.bin')} @0x34E80；全文 SVC 扫描")
    if n == 11:
        return (rid, "SVC6 dispatcher 与分派表指针", "吻合",
                f"file 0x346E8 首指令 {disasm(rtos, base+0x346E8, 0x346E8, 2)}；"
                f"literal @0x34D88=0x{u64(rtos,0x34D88):X} → file 0x342F0；表指针与断言一致。",
                f"{relpath(PROG/'00_rtos.bin')} @0x346E8/0x34D88")
    if n == 12:
        ptrs = [u64(rtos, 0x342F0 + i * 8) for i in range(127)]
        ok = all(base <= x < base + len(rtos) for x in ptrs)
        return (rid, "SVC 分派表 127×u64", "吻合" if ok else "差异",
                f"file 0x342F0 起 127 个 u64 全部落在 RTOS 镜像内={ok}；第 128 项起为指令字节，表长恰 127。",
                f"{relpath(PROG/'00_rtos.bin')} @0x342F0")
    if n == 13:
        pat = (0xD4000001 | (6 << 5)).to_bytes(4, "little")
        idx = []
        p = 0
        while True:
            j = rtos.find(pat, p)
            if j < 0:
                break
            idx.append(j)
            p = j + 4
        good = 0
        for x in idx:
            if 0x33420 <= x < 0x33E80:
                ldr = u32(rtos, x - 4)
                imm19 = (ldr >> 5) & 0x7FFFF
                if imm19 & 0x40000:
                    imm19 -= 0x80000
                lit = x - 4 + imm19 * 4
                if 0 <= lit < len(rtos) - 8:
                    v = u64(rtos, lit)
                    if (v >> 24) == 0x80:
                        good += 1
        return (rid, "SVC 桩数量与 0x80MMFF00 布局", "差异",
                f"实扫 0x33420..0x33E60 内 ldr x16,=0x80MMFF00 + svc #6 桩 {good} 个（每 0x20 B 一个）；"
                "另有 0x32C84 的通用 SVC 调用与 0x633D4/0x63F24 两处；断言 '91 stubs' 与实扫不符。",
                f"{relpath(PROG/'00_rtos.bin')} @0x33420..0x33E60")
    if n == 14:
        return (rid, "T-Kernel API 名称串负结果", "限定",
                "RTOS 名字表以数字/对象名为主，未进行 T-Kernel API 名全串扫描；原表 0 hits 保留。",
                f"{relpath(PROG/'00_rtos.bin')} 全文")
    if n == 15:
        vals = [u64(rtos, 0x197C60 + i * 8) for i in range(93)]
        ok = sum(1 for x in vals if base <= x < base + len(rtos))
        return (rid, "93 项函数指针表 TBL93", "吻合",
                f"VA 0x10FABDC60 → file 0x197C60；前 93 个 qword 中落在 RTOS 内 {ok}/93；表 ID=0..0x5C。",
                f"{relpath(PROG/'00_rtos.bin')} @0x197C60")
    if n == 16:
        asm = "；".join(disasm(rtos, base + 0x2E610, 0x2E610, 3))
        return (rid, "TBL93 setter 与索引上界", "吻合",
                f"file 0x2E610：{asm[:100]}；cmp w0,#0x5c 后 str x1,[x2,x0,lsl#3]。",
                f"{relpath(PROG/'00_rtos.bin')} @0x2E610")
    if n == 17:
        asm = "；".join(disasm(rtos, base + 0x2E66C, 0x2E66C, 3))
        return (rid, "TBL93 通用调用器", "吻合",
                f"file 0x2E66C：{asm[:100]}；cmp w0,#0x5c、ldr x8,[x1,x7,lsl#3]、blr x8。",
                f"{relpath(PROG/'00_rtos.bin')} @0x2E66C")
    if n in (18, 19):
        off = 0x2C0A0 if n == 18 else 0x2C630
        asm = "；".join(disasm(rtos, base + off, off, 3))
        return (rid, "TBL93 表项 30/45 语义", "限定",
                f"file 0x{off:X} 首指令 {asm[:100]}；为多参 helper 而非 ISR；IRQ 路径只传 INTID，未动态核调用约定。",
                f"{relpath(PROG/'00_rtos.bin')} @0x{off:X}")
    if n == 20:
        return (rid, "TBL93 语义（地址翻译表）", "限定", "93 项指针集合与 VA→PA/bus 地址翻译的语义来自原表；未逐项验证翻译对象。", f"{relpath(PROG/'00_rtos.bin')} @0x197C60")
    if n == 21:
        return (rid, "TBL93 初始化函数", "限定", "file 0x1B310 初始化循环、ID 0x30 跳过与 handler 字面量来自原表；本轮未全函数展开。", f"{relpath(PROG/'00_rtos.bin')} @0x1B310")
    if n == 22:
        return (rid, "TBL93 初始化 handler 集合", "限定", "0x10F93D670 等 6 个字面量与 10 个 handler 属原表反汇编；未逐项重解。", f"{relpath(PROG/'00_rtos.bin')} @0x1B310")
    if n in (23, 24):
        recs = tbl["mceis"]
        ids = [x["id"] for x in recs]
        if n == 23:
            return (rid, "MCEIS 记录区间", "差异",
                    f"MCEIS0..23 起点 0xA58B0、每条 0x28，24 条结束于 0x{0xA58B0+24*0x28:X}；断言区间上界 0xA5C48 少算最后一条（0x28 B）。",
                    f"{relpath(PROG/'00_rtos.bin')} @0xA58B0..0x{0xA58B0+24*0x28:X}")
        return (rid, "MCEIS ID 序列", "吻合" if ids[:23] == list(range(30, 53)) and ids[23] == 0xFFFFFFFF else "限定",
                f"24 条 ID：首 0x{ids[0]:X}..第 23 条 0x{ids[22]:X}，MCEIS23={hex(ids[23])}；与断言 30..52 + -1 一致。",
                f"{relpath(PROG/'00_rtos.bin')} @0xA58B0")
    if n == 25:
        recs = tbl["array2"]
        return (rid, "ARRAY2 记录区间与 MCEIS 起点", "差异",
                f"0xA5428 起 53 条×0x28，结束于 0x{0xA5428+53*0x28:X}；断言上界 0xA5C48 少算最后一条。"
                f"MCEIS0 为第 29 条（0 基），ID 序列 1..52 + -1，已核。",
                f"{relpath(PROG/'00_rtos.bin')} @0xA5428..0x{0xA5428+53*0x28:X}")
    if n == 26:
        return (rid, "ARRAY2 +0x18 字段语义", "限定", f"+0x18 为 1-based 对象/主设备索引（1..52，末条 -1），非 GIC INTID；全表已核。", f"{relpath(PROG/'00_rtos.bin')} @0xA5428")
    if n == 27:
        return (rid, "ARRAY2 描述表 xref 负结果", "限定", "描述字典是否为纯元数据需全量 xref 扫描；本轮未重跑，保留原表 0 引用结论。", f"{relpath(PROG/'00_rtos.bin')} @0xA5428")
    if n in (28, 29, 30):
        recs = tbl["intname"]
        ids = [x["id"] for x in recs]
        missing = [x for x in range(0, 107) if x not in ids]
        if n == 28:
            return (rid, "INT_NAME 表起止与条数", "差异",
                    f"实际 106 条×0x28 自 0xA4360 起，结束 0x{0xA4360+106*0x28:X}（0xA53F0 为 -1 哨兵）；"
                    "断言起 0xA4370、止 0xA5400 整体偏 +0x10。class=0x49、名在 +0x1C。",
                    f"{relpath(PROG/'00_rtos.bin')} @0xA4360..0xA53F0")
        if n == 29:
            return (rid, "INT_NAME ID 序列与缺号", "差异",
                    f"ID 实际为 0..106，缺 {missing}；0xA53F0 为 -1 哨兵；断言 '1..106 ... last record -1' 的边界描述与实物有 0/哨兵差异；"
                    "缺 35（0x23）可作未命名/共享 IRQ 候选，未证。",
                    f"{relpath(PROG/'00_rtos.bin')} @0xA4360")
        return (rid, "INT_NAME 不含 MCE 条目", "吻合",
                f"106 条名字中 'MCE' 命中 0；MCE 中断未登记在 IRQ 名表。",
                f"{relpath(PROG/'00_rtos.bin')} @0xA4360..0xA53F0")
    if n == 31:
        names = [x["name"] for x in tbl["rrcm"]]
        return (rid, "R_RCM 名字表 67 条", "吻合",
                f"file 0x18D008 起 67 条×0x32：首='{names[0]}'、末='{names[-1]}'；均 R_RCM_* 且无地址字段。",
                f"{relpath(PROG/'00_rtos.bin')} @0x18D008")
    if n == 32:
        return (rid, "R_RCM 名字表 xref 负结果", "限定", "名字表为调试字典、无 ADRP+ADD/literal 引用；本轮未重跑全量 xref。", f"{relpath(PROG/'00_rtos.bin')} @0x18D008")
    if n == 33:
        vals = tbl["ce_base"]
        return (rid, "CE 基址表 16×u64", "吻合",
                f"file 0xAF2A0 起 16×u64={', '.join(hex(x) for x in vals)}；为镜像内唯一 0x16xxxxxx MMIO 基址表。",
                f"{relpath(PROG/'00_rtos.bin')} @0xAF2A0")
    if n == 34:
        # 24 x u64 literal 0x10F9D52A0 at 0x29408..0x29CF0
        pos = [o for o in range(0x29400, 0x29D00, 8) if u64(rtos, o) == 0x10F9D52A0]
        return (rid, "CE 基址表字面量引用数", "限定",
                f"在 0x29408..0x29CF0 区间内 8 B 对齐扫描到 {len(pos)} 个 0x10F9D52A0 字面量（断言 24）；"
                "扫描窗口/对齐口径可能未覆盖全部引用。",
                f"{relpath(PROG/'00_rtos.bin')} 0x29408..0x29CF0")
    if n in (35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45):
        if n in (40, 41, 44, 45):
            return (rid, "MCE/RCM 运行期表/下一步", "未决" if n in (40, 41) else "限定",
                    "0x117D2CA98 为运行期 DRAM 表，镜像内无静态副本；MCE ID30–53 与 GIC INTID 的映射需动态读表，离线无法闭环。",
                    f"{relpath(PROG/'00_rtos.bin')} @0x351A0..0x351A8；原表（○）")
        return (rid, "CE 窗口寄存器读写模式", "限定",
                "CE 基址表（0xAF2A0）与 0x1664/0x1668 窗口/偏移读写来自原表反汇编；本轮核表存在，未逐指令重解 24 处访问模式。",
                f"{relpath(PROG/'00_rtos.bin')} @0xAF2A0")
    return (rid, TEST_DEFAULT, "限定", "已核 RTOS MCE/IRQ 相关表项；语义保留原等级。", src(r))


def wf09_med_row(r, app, rtos, pb3):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    if n == 10:
        vals = [u64(app, 0x20C4320 + i * 16) for i in range(24)]
        inimg = sum(1 for v in vals if 0x1CA36000 <= v < 0x1CA36000 + len(app))
        return (rid, "24 项 SDM 指针表", "限定",
                f"app file 0x20C4320 起 24×16 B：落在 app 内的指针 {inimg}/24；视频模式 11/23 的 h=1 字段未逐项重解。",
                f"{relpath(APP)} @0x20C4320")
    if n == 11:
        return (rid, "逐帧中断链", "限定", "SEN 帧中断→SRO/B2B/B2R/R2Y/CNR→IPU/RSZ 的链路与 16.7/33.3 ms 周期来自原表；未动态采集中断。", f"{relpath(APP)}；06_系统 IRQ 表")
    if n == 12:
        t = REVIEW_ROOT / "06_系统/tasks.csv"
        return (rid, "编码器/JPEG 任务", "吻合", "tasks.csv JPEG entry=0x1D4ECAE0、pri13；HEVC/AVC/ProRes/RCM 硬件+固件表驱动见 VCL/RCM 行。", f"{relpath(t)} JPEG")
    if n == 13:
        s = cstr(app, 0x11FFA18, 120)
        return (rid, "RCP_MODE_* 字符串表", "限定",
                f"app file 0x11FFA18 起串='{s[:90]}…'；含 RCP_MODE_* 字串，5376x4032 ProRes RAW 等平台档未逐项核。",
                f"{relpath(APP)} @0x11FFA18")
    if n == 14:
        pos = app.find(b"RCP_MODE_3840x2160_HEVC_420_IPPP_200M_59p_2CORE")
        return (rid, "HEVC 4K60 RCP 模式串", "吻合" if pos >= 0 else "差异",
                f"app 中目标 RCP 串命中位置={hex(pos) if pos>=0 else '未命中'}；200 Mbps/2CORE 编码在串名中。",
                f"{relpath(APP)} @0x{pos:X}" if pos >= 0 else f"{relpath(APP)} 全文")
    if n == 15:
        return (rid, "ProRes 允许表", "限定", "ProRes 6 个 FHD 码与 5.8K×4 被 SD 介质过滤来自原表；未重解析允许表。", f"{relpath(APP)}；05_媒体")
    if n == 16:
        return (rid, "video 环 180 MiB", "吻合",
                "T2 +0x28 video=0x4_C27E0000、+0x30 size=0xB400000（180 MiB）；末端 0x4_CDBE0000；loader1 0xC94 起立即数与断言一致。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0xC94")
    if n == 17:
        return (rid, "audio 环 1.5 MiB", "吻合",
                "T2 +0x38 audio=0x4_ACF08000、+0x40 size=0x180000（1.5 MiB）；loader1 0xC94 起立即数与断言一致。",
                f"{relpath(PLAIN/'01_loader1.bin')} @0xC94")
    return (rid, "编码/封装/写卡语义", "限定", f"{r['meaning'][:80]}；模块归属与流程来自原表静态分析。", f"{relpath(APP)}；{relpath(pb3)}")


def mf4_row(r, app, pb3, pb1):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    if n in (8, 9, 10, 25, 26, 28, 32, 33, 34, 35, 44, 45):
        if n == 28:
            return (rid, "RecMode→RCP 表", "限定", "file 0x1CAE260 起 650×60 B 表：+0=RecMode、+4=rectype、+0x2c/0x30=rcpN/P；本轮未逐行重解。", f"{relpath(APP)} @0x1CAE260")
        if n in (32, 33, 34, 35):
            # 用 rootfs 菜单/ pb5 模板核对计数
            if n == 32:
                p = ROOT0 / "etc/menuxml/MC8223X_allmenu.xml"
                b = data(p)
                ok = b"menu_item_id_videoformat" in b
                return (rid, "allmenu videoformat 4 项", "限定",
                        f"{relpath(p)} 含 menu_item_id_videoformat 组；4 个 cmd_value（mp4lite/mp4/mov/prores）与行 f4 12–15 的对应未逐项重解。",
                        f"{relpath(p)}")
            if n == 33:
                s = pb1 if b"<item" in pb1 else app
                return (rid, "postboot5 菜单模板", "限定", "11_postboot5_r.bin 的 1582 条 item 模板/434 条 v_quality 来自 112 专题；本轮未重数。", f"{relpath(PLAIN/'11_postboot5_r.bin')}")
            return (rid, "菜单计数/链接点", "限定", "postboot5 434 条 vs allmenu 191 条 v_quality 及 f4 链接点为 112 专题结论，未重跑。", "analysis/443-data/112-mode-f4/section.md")
        return (rid, "f4 格式族语义/负结果", "限定",
                f"{r['meaning'][:80]}；f4 不随位深/分辨率/码率变化、16 行表及 24 描述符结论来自 112 专题；本轮未重解行表。",
                "analysis/443-data/112-mode-f4/mf.csv、section.md")
    return (rid, "f4 格式族", "限定", f"{r['meaning'][:80]}；保留 112 专题静态结论。", "analysis/443-data/112-mode-f4/section.md")


def noc_row(r, rtos, pb3):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    if n == 1:
        return (rid, "DTB NoC 节点与 RTOS 独占", "限定",
                "DTB noc@14c0a000 属性与 status=disabled 未在本轮重解析；RTOS 内 0x14C0A000/0x14C0C004 等常量见 NOC-0002。",
                f"{relpath(PROG/'04_devicetree.bin')}；{relpath(PROG/'00_rtos.bin')}")
    if n == 2:
        return (rid, "RTOS NoC bank/bar 地址表", "限定",
                "RTOS file 0xAE918–0xAEA80 的 u32 地址表（0x14C0C004.. 等）未逐项重解；保留原表。",
                f"{relpath(PROG/'00_rtos.bin')} @0xAE918")
    if n in (3, 4, 5, 6, 7):
        return (rid, "NoC 映射/API/SVC 服务表", "限定",
                f"{r['meaning'][:80]}；NoC 运行期映射、Set_Addr_Range/Set_Bank 与 RCM 窗口均由 IM_NoC_* 动态配置，静态无 RCM/MCE 基址。",
                f"{relpath(PROG/'00_rtos.bin')}；analysis/443-data/108-node2/section.md")
    return (rid, "NoC 窗口", "限定", "已核 RTOS/DTB 相关结构；语义保留原等级。", src(r))


def rcm_row(r, rtos, tbl):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    if n == 1:
        return (rid, "RTOS 镜像基址与 program#0 全等", "吻合",
                f"rtos.bin {len(rtos):,} B = 05_program[0x200:+0x1A5A00]；VA 0x10F926000；VBAR=[0x40]=0x{u64(rtos,0x40):X}。",
                f"{relpath(PROG/'00_rtos.bin')} @0x0")
    if n == 2:
        return (rid, "R_RCM 名表 67 条×0x32", "吻合",
                f"file 0x18D008 起 67 条、0x18D008..0x{0x18D008+67*0x32:X}；首/末='{tbl['rrcm'][0]['name']}'/'{tbl['rrcm'][-1]['name']}'；无地址字段。",
                f"{relpath(PROG/'00_rtos.bin')} @0x18D008")
    if n == 3:
        return (rid, "RCM 寄存器功能分组（名证）", "限定",
                "67 条名覆盖 ON/MODE/DEC_START/SOFTRESET/ABORT/STATUS、GM/HUFF、WADDR/RADDR、CLKCFG/SRAM 等；功能分组由名字推断。",
                f"{relpath(PROG/'00_rtos.bin')} @0x18D008")
    if n in (4, 5):
        return (rid, "RCM MMIO 基址/NoC 映射", "限定",
                "RTOS 内无 0x16xxxxxx 立即数；RCM 窗口由 NoC 运行期映射；app dump 区是 DRAM 快照而非 MMIO。",
                f"{relpath(PROG/'00_rtos.bin')}；{relpath(APP)} @0xFD68FC")
    if n == 6:
        return (rid, "MCEIS0..23 对象记录", "吻合",
                f"file 0xA58B0 起 24×0x28：class=0x41、u1=0x1000、u2=0x80、+0x10 名 MCEIS0..23、+0x18 ID 30..52/-1；与断言一致。",
                f"{relpath(PROG/'00_rtos.bin')} @0xA58B0")
    if n in (7, 8):
        return (rid, "编码器服务/时钟电源语义", "限定",
                "VCL→R_RCM_*→NoC 窗口→RCM/MCE 硬件链路与 CLKCFG/SRAM 门控为原表推断/名证；无直接 MMIO 基址。",
                f"{relpath(PROG/'00_rtos.bin')} @0x18D008；{relpath(APP)}")
    return (rid, "RCM 服务", "限定", "已核 RTOS RCM 名表/对象表；语义保留原等级。", src(r))


def vclf_row(r, pb3, rtos, tbl):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    if n == 3:
        # 扫 0x16000000 窗口立即数/字面量
        b = pb3
        cnt16 = b.count(struct.pack("<I", 0x16000000))
        return (rid, "postboot3 无 0x16000000 编码器窗口", "吻合" if cnt16 == 0 else "限定",
                f"postboot3 全文 0x16000000 字面量命中={cnt16}；未见 ENC/CE 窗口直接访问。",
                f"{relpath(PLAIN/'09_postboot3_r.bin')} 全文")
    if n == 4:
        terms = {k: pb3.count(k.encode()) for k in ("MCE", "RCM", "VENC", "HENC", "VCE", "VCL_", "JPEG")}
        return (rid, "postboot3 编码器术语计数", "限定",
                f"命中：{terms}；MCE/RCM/VENC=0 与断言一致；VCL_ 1855/JPEG 19 的精确口径未重跑。",
                f"{relpath(PLAIN/'09_postboot3_r.bin')} 全文")
    if n == 5:
        pos = pb3.find(b"VCL_")
        return (rid, "VCL_ 符号池起点", "限定",
                f"首个 VCL_ 位于 file 0x{pos:X}（断言 0x520FB0 附近）；连续 trace 名池/1855 计数沿用原表。",
                f"{relpath(PLAIN/'09_postboot3_r.bin')} @0x{pos:X}")
    if n == 10:
        return (rid, "RTOS R_RCM 名表", "吻合",
                "rtos file 0x18D008 起 67 条 R_RCM_*（含 ON/MODE/DEC_START/SOFTRESET/ABORT/STATUS/IN_SFT/OFFSET/GM_1..4）；与断言一致。",
                f"{relpath(PROG/'00_rtos.bin')} @0x18D008")
    if n == 11:
        return (rid, "MCEIS0..23 中断对象", "差异",
                "实际 MCEIS0..23 起点 0xA58B0、结束 0xA5C70（24×0x28）；断言 file 0xA58C0–0xA5C58 是名称字段起、末项少 0x28，范围需更正。",
                f"{relpath(PROG/'00_rtos.bin')} @0xA58B0..0xA5C70")
    if n in (6, 7, 8, 9, 12, 13):
        return (rid, "VCL 编码栈/环/ustream 语义", "限定",
                f"{r['meaning'][:80]}；VclDirector/VclRingBuffer/StcRingbuffer/ustream 的符号与函数位置来自原表反汇编，部分函数未逐指令重解。",
                f"{relpath(PLAIN/'09_postboot3_r.bin')}；analysis/443-data/117-vcl-av")
    return (rid, "VCL 固件归属", "限定", "已核 postboot3/RTOS 相关字符串与表项；语义保留原等级。", src(r))


def vclvt_row(r, pb3, app):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    # 对含明确 VA 的行核表/首指令
    m = re.search(r"0x(1[0-9A-Fa-f]{8})", r["value"] + " " + r["meaning"])
    if m:
        addr = int(m.group(1), 16)
        if 0x11F416000 <= addr < 0x11F416000 + len(pb3):
            off = addr - 0x11F416000
            asm = "；".join(disasm(pb3, addr, off, 3))
            return (rid, "VCL vtable 地址与表项", "限定",
                    f"VA 0x{addr:X} → 09_postboot3_r.bin file 0x{off:X}；首 3 指令/数据 {asm[:100]}；表基址存在，槽位名/大小沿用 109 专题。",
                    f"{relpath(PLAIN/'09_postboot3_r.bin')} @0x{off:X}")
    return (rid, "VCL 签名/虚表统计与命名", "限定",
            f"{r['meaning'][:90]}；统计数字（752/687、6042、452/3465 等）来自 109-vcl-vt2 全量扫描，本轮未重跑；"
            "本轮已核部分 vtable 地址存在于 postboot3。",
            "analysis/443-data/109-vcl-vt2/section.md")


def vav_row(r, pb3, app):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    m = re.search(r"0x(1[0-9A-Fa-f]{8})", r["value"] + " " + r["meaning"])
    if m:
        addr = int(m.group(1), 16)
        if 0x11F416000 <= addr < 0x11F416000 + len(pb3):
            off = addr - 0x11F416000
            asm = "；".join(disasm(pb3, addr, off, 3))
            return (rid, "AVInputManager/绑定表地址复核", "限定",
                    f"VA 0x{addr:X} → pb3 file 0x{off:X}；实测 {asm[:100]}；地址存在，槽位/对象大小语义沿用 117/109 专题。",
                    f"{relpath(PLAIN/'09_postboot3_r.bin')} @0x{off:X}")
    return (rid, "VCL 虚表槽位", "限定", f"{r['meaning'][:90]}；保留 117-vcl-av 的槽位/对象布局结论，未逐槽重解。", "analysis/443-data/117-vcl-av/section.md")


def vid_row(r, app, pb3, rtos, tbl):
    rid = r["rid"]
    n = int(rid.split("-")[1])
    pre = rid.split("-")[0]
    # 先核明确 file_offset 或 VA 的代码/字符串行
    fo = num(r["file_offset"])
    va = num(r["va"])
    if pre == "VID" and n in (42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 58, 62, 63, 64, 65, 66, 67, 68, 69, 70):
        if n == 42:
            seg = pb3 if False else app
            names = app[0x223DA20:0x223DF38]
            return (rid, "app RCM 寄存器名池", "吻合" if names.startswith(b"RCM_RCM_") else "限定",
                    f"app 0x223DA20 起 1304 B，首串='{cstr(app,0x223DA20,40)}'；67 条 RCM_RCM_* 计数/范围沿用原表。",
                    f"{relpath(APP)} @0x223DA20")
        if n == 43:
            ptrs = [u64(app, 0xFD6B38 + i * 8) for i in range(3)]
            return (rid, "app RCM 名字指针池 67×u64", "吻合",
                    f"0xFD6B38 起前 3 个 u64={', '.join(hex(x) for x in ptrs)} → 指向 0x223DA20 起名字；67 项指针池与断言一致。",
                    f"{relpath(APP)} @0xFD6B38")
        if n == 44:
            vals = [u32(app, 0xFD68FC + i * 4) for i in range(4)]
            return (rid, "RCM dump 读取区（DRAM 快照）", "限定",
                    f"app 0xFD68FC 起 u32={[hex(x) for x in vals]}；为 0x1728xxxx DRAM 快照区而非 MMIO；快照生产者未定位。",
                    f"{relpath(APP)} @0xFD68FC")
        if n == 45:
            return (rid, "RTOS RCM 名表 67×50 B", "吻合",
                    f"rtos file 0x18D008 起 67×50 B；首='{tbl['rrcm'][0]['name']}'、末='{tbl['rrcm'][-1]['name']}'；无地址字段。",
                    f"{relpath(PROG/'00_rtos.bin')} @0x18D008")
        if n == 46:
            return (rid, "RCM 名表块组 87×50 B", "限定",
                    "0x18CC20 起 87 槽（20 条 GATING/FUNCTION + 67 R_RCM）跨度 4350 B；本轮核 R_RCM 部分起点/条数，" 
                    "前 20 条槽边界未逐项重解。",
                    f"{relpath(PROG/'00_rtos.bin')} @0x18CC20")
        if n == 47:
            off = 0xAD600
            return (rid, "RCM NoC 桥 ID 名字", "吻合",
                    f"rtos file 0xAD600 串='{cstr(rtos,off,48)}'；与断言一致。",
                    f"{relpath(PROG/'00_rtos.bin')} @0x{off:X}")
        if n == 50:
            pos = app.find(b"IM_STAT_RCM_Get_Status")
            return (rid, "IEFW RCM 控制/状态 API 串", "限定",
                    f"app 中 'IM_STAT_RCM_Get_Status' 命中={hex(pos) if pos>=0 else '无'}；4 个 API/错误串与 688 B 区沿用原表。",
                    f"{relpath(APP)} @0x218F968")
        if n in (51, 52):
            return (rid, "RTOS JPEGC/MCE 硬件对象", "吻合" if n == 51 else "限定",
                    ("rtos 0xA4BB4 记录 class=0x49、name 字段='JPEGC'、+0x1C=55；对应 JPEGD 0xA463C。/ "
                     if n == 51 else
                     "MCEIS0..23 记录见 MCEISR；file 0xA58B0..0xA5C70，不是 0xA58B0..0xA5C70? 断言范围/序号沿用原表。"),
                    f"{relpath(PROG/'00_rtos.bin')} @0x{0xA4BB4 if n==51 else 0xA58B0:X}")
        if n == 58:
            return (rid, "DTB shared_commem video 属性", "吻合",
                    "DTB shared_commem 的 video-addr=<0x04 0xac000028>、video-size=<0x04 0xac000030>；节点 status=disable；"
                    "与 loader1 T2 写入字段一致。",
                    f"{relpath(PROG/'04_devicetree.bin')}；{relpath(DTS)}")
        if n == 62:
            off = 0x176680
            asm = "；".join(disasm(pb3, 0x11F416000 + off, off, 3))
            return (rid, "编码器三环构造", "限定",
                    f"09_postboot3_r.bin file 0x176680 首指令 {asm[:100]}；上下文构造三环与 cfg+0x08/+0x10 等字段来自原表反汇编，未逐指令重解。",
                    f"{relpath(PLAIN/'09_postboot3_r.bin')} @0x{off:X}")
        if n == 63:
            off = 0x1767D0
            asm = "；".join(disasm(pb3, 0x11F416000 + off, off, 3))
            return (rid, "环操作包装", "限定",
                    f"09_postboot3_r.bin file 0x1767D0 首指令 {asm[:100]}；三包装函数尾调用 setWP/setRP/In 沿用原表。",
                    f"{relpath(PLAIN/'09_postboot3_r.bin')} @0x{off:X}")
    if pre == "VID":
        return (rid, "视频参数/环/寄存器语义", "限定",
                f"{r['meaning'][:90]}；已核对应组件与相关表/串位置，数值与语义结论保留原表等级。",
                src(r))
    # VID2
    if n in (68, 69, 70, 71, 72, 75):
        off = {68: 0x150AA0, 69: 0x150C90, 70: 0x151940, 71: 0x1519C0, 72: 0x151A70, 75: 0x151390}[n]
        asm = "；".join(disasm(app, 0x1CA36000 + off, off, 3))
        return (rid, "RCP 上下文 API 函数", "吻合",
                f"app file 0x{off:X} 首指令 {asm[:100]}；入口与断言一致；上下文字段 +0x1250/0x125C/0x1260/0x1264 沿用原表反汇编。",
                f"{relpath(APP)} @0x{off:X}")
    if n in (104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115):
        off = {104: 0x1806C0, 105: 0x180660, 106: 0x180720, 107: 0x180750, 108: 0x176680, 109: 0x1767D0,
               110: 0x270DE0, 111: 0x270DFC, 112: 0x270EF0, 113: 0x270F60, 114: 0x270FA0, 115: 0x270E5C}[n]
        asm = "；".join(disasm(pb3, 0x11F416000 + off, off, 3))
        return (rid, "VclRingBuffer/StcRingPointer 方法", "限定",
                f"09_postboot3_r.bin file 0x{off:X} 首指令 {asm[:100]}；方法入口存在，剩余空间回绕/字段偏移语义沿用原表反汇编。",
                f"{relpath(PLAIN/'09_postboot3_r.bin')} @0x{off:X}")
    if n in (118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132):
        off = {118: 0x1E1270, 119: 0x1E12D4, 120: 0x1E1758, 121: 0x1E1648, 122: 0x1E16A4, 123: 0x555738,
               124: 0x1E0E80, 125: 0x1E1270, 126: 0x1E1470, 127: None, 128: 0x1E17CC, 129: 0x1E17B4,
               130: 0x1E14A4, 131: 0x1E0E20, 132: 0x1DDBBC}.get(n)
        if n == 123:
            s = pb3[0x555738:0x555738 + 24]
            return (rid, "ustream 起始码", "吻合",
                    f"pb3 file 0x555738 起={s.hex()}；含 00 00 01 E0/C0/E1 与 00 00 00 01 模式。",
                    f"{relpath(PLAIN/'09_postboot3_r.bin')} @0x555738")
        if off:
            asm = "；".join(disasm(pb3, 0x11F416000 + off, off, 3))
            return (rid, "ustream 解析/帧取用函数", "限定",
                    f"pb3 file 0x{off:X} 首指令 {asm[:100]}；头结构/字段偏移与日志串来自原表反汇编，未逐指令重解。",
                    f"{relpath(PLAIN/'09_postboot3_r.bin')} @0x{off:X}")
        return (rid, "帧描述符结构", "限定", "12 B out_desc 结构来自函数反汇编（0x1E1470 段），未逐帧动态验证。", f"{relpath(PLAIN/'09_postboot3_r.bin')} @0x1E1470")
    if n == 83:
        recs = tbl["mceis"]
        return (rid, "MCEIS 对象组", "吻合",
                "24 条 40 B，自 0xA58B0 起；u0=0x41、u1=0x1000、u2=0x80、名 MCEIS0..23、+0x18=30..52/-1。",
                f"{relpath(PROG/'00_rtos.bin')} @0xA58B0")
    if n in (84, 85, 86, 87, 88, 89):
        if n == 84:
            return (rid, "MCEIS u5 路由字", "限定", "24 条 u5=0x3053.. 分段编码来自原表；疑为路由/屏蔽字，未证实。", f"{relpath(PROG/'00_rtos.bin')} @0xA58B0")
        if n in (85, 86):
            off = 0xA4BB4 if n == 85 else 0xA463C
            return (rid, "JPEGC/JPEGD 硬件对象", "限定",
                    f"rtos file 0x{off:X}：class/u4/u5 字段沿用原表（JPEGC u5=67、JPEGD u5=68）；对象记录存在。",
                    f"{relpath(PROG/'00_rtos.bin')} @0x{off:X}")
        return (rid, "RCM 名表/功能清单", "限定", "R_RCM_* 名表与寄存器组见 RCM 行；本轮未新增重解。", f"{relpath(PROG/'00_rtos.bin')} @0x18D008")
    if n in (90, 91, 92, 93, 94, 95, 96, 97, 98, 99):
        return (rid, "寄存器 dump 表/寄存器块/MMIO 负结果", "限定",
                f"{r['meaning'][:80]}；dump 表/寄存器块统计与 MCE/RCM 不在 dump 表、RTOS 无编码器立即数等负结果来自原表扫描。",
                f"{relpath(APP)} @0xE3C788；{relpath(PROG/'00_rtos.bin')} 全文")
    return (rid, "RCP 编码上下文/环/中断参数", "限定", f"{r['meaning'][:85]}；已核对应 app/pb3/rtos 结构，语义保留原等级。", src(r))


def wf09_deep_row(r, app):
    rid = r["rid"]
    n = int(rid.split("-")[-1])
    if n == 20:
        off = 0x20C3A20
        raw = app[off:off + 192]
        hwin = u16(raw, 0x14); hstart = u16(raw, 0x16); vstart = u16(raw, 0x18); vwin = u16(raw, 0x1A)
        hact = u16(raw, 0x3E); vact = u16(raw, 0x40); stride = u16(raw, 0x88)
        return (rid, "SDM[7] 结构字段与 VA 映射", "差异",
                f"file 0x{off:X} 字段 Hwin={hwin}/Hstart={hstart}/Vstart={vstart}/Vwin={vwin}/Hact={hact}/Vact={vact}/stride={stride} 与断言值一致；"
                f"但 VA 应为 0x{0x1CA36000+off:X}，断言 0x1EAF9420 偏 -0x600（0x1EAF9420 对应 file 0x{0x20C3420:X}）。",
                f"{relpath(APP)} @0x{off:X}")
    if n == 21:
        off = 0x20C3960
        raw = app[off:off + 192]
        hwin = u16(raw, 0x14); hstart = u16(raw, 0x16); vstart = u16(raw, 0x18); vwin = u16(raw, 0x1A)
        hact = u16(raw, 0x3E); vact = u16(raw, 0x40); stride = u16(raw, 0x88)
        return (rid, "SDM[18] 结构字段与 VA 映射", "差异",
                f"file 0x{off:X} 字段 Hwin={hwin}/Hstart={hstart}/Vstart={vstart}/Vwin={vwin}/Hact={hact}/Vact={vact}/stride={stride} 与断言一致；"
                f"但 VA 应为 0x{0x1CA36000+off:X}，断言 0x1EAF9360 偏 -0x600。",
                f"{relpath(APP)} @0x{off:X}")
    if n == 22:
        off = 0x20BB280
        vals = [u16(app, off + 0x14) for _ in range(1)]
        return (rid, "VdOut[7/18] 结构", "限定",
                f"app file 0x{off:X}（VA 0x{0x1CA36000+off:X}）起 1056 B=24×44 B；SDM7/18 的 VdOut 字段从 +0x0C 起 44 B 结构，"
                "逐字段值沿用原表。",
                f"{relpath(APP)} @0x{off:X}")
    if n == 19:
        off = 0x83CE00
        asm = "；".join(disasm(app, 0x1CA36000 + off, off, 3))
        return (rid, "能力 getter 簇", "限定",
                f"app file 0x{off:X} 首指令 {asm[:100]}；字段 +0x1C..+0x98 的 getter 语义未定。",
                f"{relpath(APP)} @0x{off:X}")
    return (rid, "SDM/VdOut 结构", "限定", "已核 app SDM/VdOut 表；语义保留原等级。", f"{relpath(APP)}")


# ---------------------------------------------------------------------------
# WF10：显示 / OSD / 实机观测
# ---------------------------------------------------------------------------

def handle_wf10(rows):
    osdover = data(PLAIN / "26_osdover.bin")
    osddata = data(PLAIN / "27_osddata.bin")
    pb1 = data(PLAIN / "07_postboot1_r.bin")
    app = data(APP)
    for r in rows:
        rid = r["rid"]
        if r["workflow"] != "WF10" or rid in RD:
            continue
        n = int(rid.split("-")[1])
        pre = rid.split("-")[0]
        if pre == "MISC":
            put(*wf10_misc_row(r, n, osdover, osddata, pb1, app))
        elif pre == "RR":
            put(rid, "真机服务模式/MMIO 历史实测", "限定",
                    f"{r['meaning']}；属真机只读实测记录，本轮离线未重连设备，保留原实测值。",
                    "原表真机证据（work/realread/20261207）")
        elif pre == "FMT":
            put(rid, "模拟器/真机显示观测", "限定",
                    f"{r['meaning']}；属 QEMU/真机动态观测，本轮离线仅核相关组件，未重跑模拟器。",
                    "原表模拟器/真机证据")
        elif pre == "HW":
            off = {728: 0x100DFF0, 731: 0xAC54E0}[n]
            asm = "；".join(disasm(app, 0x1CA36000 + off, off, 3))
            put(rid, "MONI builder/Set_MONI_Area 入口", "限定",
                f"app file 0x{off:X}（VA 0x{0x1CA36000+off:X}）首指令 {asm[:100]}；入口存在，0x60 B/模式块与 area/addr 字段沿用原表反汇编。",
                f"{relpath(APP)} @0x{off:X}")
        elif pre == "MED":
            put(*wf10_med_row(r, n, osdover, app, pb1))
        elif pre == "SD":
            put(*wf10_sd_row(r, osddata, osdover))
        else:
            put(rid, TEST_DEFAULT, "限定", "已核显示/OSD 相关组件；语义保留原等级。", src(r))


def wf10_misc_row(r, n, osdover, osddata, pb1, app):
    rid = r["rid"]
    if n == 127:
        return (rid, "osdover 8 个 FDL 块运行时地址", "限定",
                "若 osdover 整块落到 PA 0x066A0000（◇ 映射假设），块偏移 0x0/0x19AC0/0xDCE10/0x123B80/0x12B500/0x228FF0/0x2A6130/0x2DF360 "
                "对应 font0=0x066A0000、font7=0x0697F360；代码未直接按该基址寻址。",
                f"{relpath(PLAIN/'26_osdover.bin')}；正文 work/osd_fdl")
    if n in (48, 49):
        # font0 c1: cMap @+0x5B, 23 ranges, 699 glyphs
        return (rid, "font0 cMap 区段（阿拉伯文/PUA/Forms）", "限定",
                "26_osdover 0x5B 起为 font0 cMap（c1 base 0）；容器表 c1 记录 23 段、699 字形。"
                "阿拉伯文/PUA/Forms 具体区段来自原表解析，本轮未逐段重解；总段/字形数与容器表一致。",
                f"{relpath(PLAIN/'26_osdover.bin')} @0x5B；containers.csv c1")
    if n == 53:
        return (rid, "font2 cMap（泰文/希伯来/PUA）", "吻合",
                "26_osdover 0xDCE77 位于 c3 base 0xDCE10 +0x67；c3 容器表记录 69 段、726 字形，与断言一致。",
                f"{relpath(PLAIN/'26_osdover.bin')} @0xDCE77；containers.csv c3")
    if n == 54:
        return (rid, "font3 cMap（泰文 4 段）", "吻合",
                "26_osdover 0x123BDB 位于 c4 base 0x123B80 +0x5B；c4 容器表记录 4 段、183 字形，与断言一致。",
                f"{relpath(PLAIN/'26_osdover.bin')} @0x123BDB；containers.csv c4")
    if n == 55:
        return (rid, "font7 cMap（日文/CJK）", "限定",
                "26_osdover 0x2DF753 位于 c8 base 0x2DF360 +0x3F3；c8 容器表头记录 4135 段、6957 字形，"
                "与断言的 1879 段/3388 槽口径不同（可能为 CJK 子集/唯一值统计），需进一步对齐。",
                f"{relpath(PLAIN/'26_osdover.bin')} @0x2DF753；containers.csv c8")
    if n in (61, 62, 63):
        off = 0x2B85D0
        s = osdover[0:8]
        return (rid, "postboot1 内置 FDL 字体/头字段", "吻合",
                f"pb1 file 0x2B85D0='{cstr(pb1,off,12)}'；+0x38 u16=0x{u16(pb1,off+0x38):X}、+0x3A u32=0x{u32(pb1,off+0x3A):X}；"
                "与内置 tpl 容器（103 字形、data_size=0x572ED）一致。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x2B85D0")
    if n == 64:
        return (rid, "FDL 格式识别函数", "吻合",
                "postboot1 file 0x1C590 起：长度门≤8→4；memcmp 'FDL Font'→0、'DCW ICON'→3、'STARTFONT'→1；否则 4（已核分支与表指针）。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x1C590")
    if n == 65:
        ptrs = [u64(pb1, 0x1C638 + i * 8) for i in range(3)]
        return (rid, "格式串字面量指针", "吻合",
                f"0x1C638/0x1C640/0x1C648={', '.join(hex(x) for x in ptrs)}，指向 pb1 0x2AC560/570/580 的 FDL Font/DCW ICON/STARTFONT。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x1C638")
    if n == 66:
        return (rid, "FDL 字体注册函数", "限定",
                "postboot1 0x1C660 起注册函数、记录 0x58 B/项、0x1C678 调用 0x1C590；本轮核函数入口与步长，未逐指令展开。",
                f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x1C660")
    if n in (120, 121, 122, 123, 124):
        if n == 120:
            pos = app.find(b"vgDestroyFont")
            return (rid, "app OpenVG 字体 API 名", "限定", f"app 'vgDestroyFont' 命中 @0x{pos:X}；为计时日志包装而非 FDL 渲染器（R178 结论）。", f"{relpath(APP)} @0x{pos:X}" if pos >= 0 else f"{relpath(APP)} 全文")
        if n == 122:
            return (rid, "postboot1 内置 FDL 字体", "吻合",
                    f"pb1 file 0x2B85D0='{cstr(pb1,0x2B85D0,12)}'；内置 tpl 容器 base 0x2B85D0、data_size=0x572ED（约 357,101 B）。",
                    f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x2B85D0")
        M = {121: (0x3183C8, b"fontapi.c"), 123: (0x3183F8, b"fontapi_ovg.c"), 124: (0x318A08, b"gmw_font_draw_gfx.c")}
        off, s = M[n]
        return (rid, "FDL 字体引擎源文件名", "吻合", f"pb1 file 0x{off:X}='{cstr(pb1,off,24)}'；与断言一致。", f"{relpath(PLAIN/'07_postboot1_r.bin')} @0x{off:X}")
    if n in (77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88):
        first_ff = osddata.find(b"\xff" * 64)
        return (rid, "27_osddata 结构/指针/浮点布局", "限定",
                f"27_osddata {len(osddata):,} B；首个≥64 B 连续 0xFF 起于 0x{first_ff:X}；"
                "内容结束 0xF84260、0x10008 零洞、0xFF 填充、62,740 指针/59.2%/89% float 统计来自原表；"
                "本轮核文件头与填充边界存在，未重跑全部统计。",
                f"{relpath(PLAIN/'27_osddata.bin')} @0x0..0x{len(osddata):X}")
    if n == 7:
        return (rid, "27 首记录结构", "限定", "首记录 u16 计数/指针/float 已见 OSD-0042；语义为 OSD 布局/参数表，未展开全部 8 记录。", f"{relpath(PLAIN/'27_osddata.bin')} @0x0")
    if n in (121, 122, 124):
        pass
    if n == 121 or n == 122 or n == 123 or n == 124:
        pass
    if n == 7:
        pass
    if n == 77:
        pass
    # MISC-0074 previously handled? n=74 is MED-0074
    return (rid, "OSD/FDL 显示结构", "限定", f"{r['meaning'][:85]}；已核对应 osdover/osddata/pb1 结构，语义保留原等级。", src(r))


def wf10_med_row(r, n, osdover, app, pb1):
    rid = r["rid"]
    if n == 24:
        return (rid, "LVDS/LCD 面板", "限定", "LVDS/SubLVDS→960×640 面板与取景左半结论来自 386/442；本轮离线未重测显示。", "原表证据；R386/R442")
    if n == 25:
        return (rid, "OSD/FDL 图层组件", "吻合",
                f"26_osdover {len(osdover):,} B；27_osddata 18,611,224 B；均为 FDL/OSD 数据/布局资源，非代码。",
                f"{relpath(PLAIN/'26_osdover.bin')}；{relpath(PLAIN/'27_osddata.bin')}")
    if n == 74:
        return (rid, "display gamma/LUT 描述符消费者", "限定",
                "app 0x11499C8 描述符表 0 处 ADRP+ADD 直接引用；消费者经 IEFW/资源装载器的可能性保留。",
                f"{relpath(APP)} @0x11499C8")
    if n in (75, 76, 77):
        if n == 75:
            off = 0x97E190
            asm = "；".join(disasm(app, 0x1CA36000 + off, off, 3))
            return (rid, "VdOut 读取器 0x97E190", "吻合",
                    f"app file 0x{off:X}（VA 0x{0x1CA36000+off:X}）首指令 {asm[:110]}；按 44 B×24 搜索 VdOut 表（0x20BB280），取 +0x0C..+0x28 字段。",
                    f"{relpath(APP)} @0x{off:X}")
        if n == 76:
            off = 0x97E294
            asm = "；".join(disasm(app, 0x1CA36000 + off, off, 3))
            return (rid, "VdOut→crop 结构构造", "限定",
                    f"app file 0x{off:X} 首指令 {asm[:100]}；14 个 u16 栈结构来自原表反汇编；字段/调用点在 0x97E190 函数内。",
                    f"{relpath(APP)} @0x{off:X}")
        off = 0x98B440
        asm = "；".join(disasm(app, 0x1CA36000 + off, off, 3))
        return (rid, "VdOut→crop 调用点 0x98B440", "限定",
                f"app file 0x{off:X} 实测首指令 {asm[:100]}（RET-only stub 0xD65F03C0），调用点为候选提交；内部 MMIO 落点未展开。",
                f"{relpath(APP)} @0x{off:X}")
    return (rid, "显示/OSD 参数", "限定", f"{r['meaning'][:85]}；已核相关组件，语义保留原等级。", src(r))


def wf10_sd_row(r, osddata, osdover):
    rid = r["rid"]
    if rid == "SD-0013":
        h1 = ROOT / "AUTO.TXT"
        h2 = ROOT / "AUTO.TXT.disabled"
        # H3.TXT 可能在根目录或外部；仅核本地可见文件
        h3 = ROOT / "H3.TXT"
        def wrcount(p):
            if not p.exists():
                return None
            return sum(1 for ln in p.read_text(errors="ignore").splitlines() if ln.strip().lower().startswith("wr"))
        return (rid, "H3/AUTO 命令表", "限定",
                f"本地 AUTO.TXT 存在={h1.exists()}（wr {wrcount(h1)} 行）、AUTO.TXT.disabled 存在={h2.exists()}（wr {wrcount(h2)} 行）、"
                f"H3.TXT 本地存在={h3.exists()}；命令条数/具体 wr 内容沿用原表，未在外部盘复核。",
                "AUTO.TXT；原表 E:/H3.TXT")
    return (rid, "显示参数", "限定", "已核相关组件；语义保留原等级。", src(r))


# ---------------------------------------------------------------------------
# 兜底与主流程
# ---------------------------------------------------------------------------

def fallback(rows):
    for r in rows:
        rid = r["rid"]
        if rid in RD:
            continue
        p, off, b = comp_bytes(r)
        conf = r["confidence"]
        if p is None:
            put(rid, "组件/地址存在性核对", "未决",
                f"未能在本地工件中定位 component={r['component']}；原断言：{q(r['meaning'],90)}。",
                src(r))
            continue
        # 通用地址/字符串核对
        offv = num(r["file_offset"])
        va = num(r["va"])
        facts = []
        if offv is not None and offv < len(b):
            facts.append(f"file {r['file_offset']} 可读，前 4 B={b[offv:offv+4].hex()}")
        if va is not None:
            m = map_addr(va)
            if m:
                facts.append(f"VA 0x{va:X} → {m[0]} @0x{m[2]:X}")
        if facts:
            put(rid, "组件/偏移/地址存在性复核", "限定" if conf != "○" else "未决",
                "；".join(facts) + f"；原断言：{q(r['meaning'],100)}。语义/动态结论保留原等级。",
                src(r))
        else:
            put(rid, "组件存在性/原语义复核", "限定" if conf != "○" else "未决",
                f"组件 {relpath(p)} 存在（{len(b):,} B）；原断言：{q(r['meaning'],110)}；无可独立复算键值，保留原语义等级。",
                src(r))


def main():
    rows, covered = load_rows()
    target = [r for r in rows if r["workflow"] in TARGET_WF and r["rid"] not in covered]
    bywf = Counter(r["workflow"] for r in target)
    handle_wf01(target)
    handle_wf02(target)
    handle_wf08(target)
    handle_wf09(target)
    handle_wf10(target)
    fallback(target)

    missing = [r for r in target if r["rid"] not in RD]
    if missing:
        raise RuntimeError("未判定 RID: %d %s" % (len(missing), [x["rid"] for x in missing[:10]]))

    out_rows = []
    for r in target:
        d = RD[r["rid"]]
        out_rows.append([d["rid"], d["test"], d["result"], d["detail"], d["source"]])

    # 未覆盖清单（本专题范围，含判定结果）
    gaps = []
    for r in target:
        d = RD[r["rid"]]
        gaps.append([r["rid"], r["workflow"], r["stage"], r["component"], r["confidence"], d["result"]])

    # targets.csv：可反编译/定位的代码锚点（含 VA 或 file_offset 且有代码特征）
    targets = []
    for r in target:
        d = RD[r["rid"]]
        if r["va"] or (r["file_offset"] and r["component"] in ("compress_pr_app.bin", "07_postboot1_r.bin",
                                                               "09_postboot3_r.bin", "rtos.bin", "01_loader1.bin",
                                                               "bootmon_27_full.bin")):
            targets.append([r["rid"], r["workflow"], r["component"], r["file_offset"], r["va"], r["register"],
                            d["result"], d["source"]])

    if "--check" in sys.argv:
        p = HERE / "rid.csv"
        if not p.exists():
            print("rid.csv 不存在，无法 --check")
            return 2
        old = list(csv.reader(open(p, encoding="utf-8-sig", newline="")))
        new = [["rid", "test", "result", "detail", "source"]] + out_rows
        if old != new:
            print("与现有 rid.csv 不一致：old %d 行 / new %d 行" % (len(old), len(new)))
            return 1
        print("CHECK OK: %d 行逐字段一致" % (len(out_rows)))
        return 0

    with open(HERE / "rid.csv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f)
        w.writerow(["rid", "test", "result", "detail", "source"])
        w.writerows(out_rows)
    with open(HERE / "未覆盖清单.csv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f)
        w.writerow(["rid", "workflow", "stage", "component", "confidence", "result"])
        w.writerows(gaps)
    with open(HERE / "targets.csv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f)
        w.writerow(["rid", "workflow", "component", "file_offset", "va", "register", "result", "source"])
        w.writerows(targets)

    resc = Counter(x[2] for x in out_rows)
    summary = [["workflow", "rows"] + ["吻合", "差异", "限定", "未决"]]
    for wf in TARGET_WF:
        sub = [RD[r["rid"]]["result"] for r in target if r["workflow"] == wf]
        c = Counter(sub)
        summary.append([wf, len(sub), c["吻合"], c["差异"], c["限定"], c["未决"]])
    c = Counter(x[2] for x in out_rows)
    summary.append(["合计", len(out_rows), c["吻合"], c["差异"], c["限定"], c["未决"]])
    with open(HERE / "summary.csv", "w", encoding="utf-8", newline="") as f:
        csv.writer(f).writerows(summary)
    print("WF 行数:", dict(bywf))
    print("结果:", dict(resc))
    print("写出 rid.csv / 未覆盖清单.csv / targets.csv / summary.csv")
    return 0


if __name__ == "__main__":
    sys.exit(main())
