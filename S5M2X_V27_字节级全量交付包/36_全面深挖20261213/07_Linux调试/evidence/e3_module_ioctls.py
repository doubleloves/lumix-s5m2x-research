#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""E3: 内核模块字符设备面 —— fops → unlocked_ioctl → 命令常量。

方法（全部本地只读）：
 1) objdump -t 取模块 .rodata/.data 里的 fops 对象（名字含 fops）；
 2) objdump -r 取该对象区间内的 R_AARCH64_ABS64 重定位，按 Linux 4.19
    struct file_operations 布局映射字段（0x10 read / 0x18 write / 0x40 poll /
    0x48 unlocked_ioctl / 0x50 compat_ioctl / 0x68 open / 0x78 release …）；
 3) objdump -d 反汇编 handler，抽取 cmp 立即数与字段偏移；
 4) 把每个 handler 的反汇编窗口落盘 evidence/out_e3_dis_*.txt 供复核。

输出：out_e3_fops.csv / out_e3_ioctl_cmds.csv / out_e3_summary.json
"""
import csv
import json
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
OUT = Path(__file__).resolve().parent
R0 = ROOT / "work" / "alldiff" / "rootfs" / "v27_r0_x"
R1 = ROOT / "work" / "alldiff" / "rootfs" / "v27_r1_x"
MODS = [
    ("iefwcpuiccdrv", R0 / "lib/modules/4.19.124/extra/iefwcpuiccdrv.ko"),
    ("iefwcpuicsmdrv", R0 / "lib/modules/4.19.124/extra/iefwcpuicsmdrv.ko"),
    ("pvc_eepromdrv", R0 / "lib/modules/4.19.124/extra/pvc_eepromdrv.ko"),
    ("usb_mem", R0 / "lib/modules/4.19.124/extra/usb_mem.ko"),
    ("scullp", R1 / "lib/modules/4.19.124/kernel/drivers/pvc/buffer/scullp.ko"),
    ("uhadev", R1 / "lib/modules/4.19.124/kernel/drivers/char/uha/uhadev.ko"),
]
# Linux 4.19 file_operations（arm64）字段偏移
FOP_FIELDS = {0x00: "owner", 0x08: "llseek", 0x10: "read", 0x18: "write",
              0x20: "read_iter", 0x28: "write_iter", 0x30: "iopoll",
              0x38: "iterate", 0x40: "poll", 0x48: "unlocked_ioctl",
              0x50: "compat_ioctl", 0x58: "mmap", 0x68: "open",
              0x70: "flush", 0x78: "release", 0x80: "fsync"}


def sh(cmd):
    return subprocess.run(cmd, capture_output=True, text=True).stdout


def symbols(ko):
    syms = []
    for ln in sh(["objdump", "-t", str(ko)]).splitlines():
        m = re.match(r"^([0-9a-f]{16})\s+(\w)\s+(\w)\s+(\S+)\s+([0-9a-f]{16})\s+(\S+)$", ln)
        if m:
            syms.append({"value": int(m.group(1), 16), "flags": m.group(2) + m.group(3),
                         "sec": m.group(4), "size": int(m.group(5), 16),
                         "name": m.group(6)})
    return syms


def relocs(ko):
    out = {}
    cur = None
    for ln in sh(["objdump", "-r", str(ko)]).splitlines():
        m = re.match(r"^RELOCATION RECORDS FOR \[(.*)\]:", ln)
        if m:
            cur = m.group(1)
            out.setdefault(cur, [])
            continue
        m = re.match(r"^([0-9a-f]{16})\s+(\S+)\s+(\S+)([+-][0-9a-fx]+)?", ln)
        if m and cur:
            val = m.group(3)
            off = int(val.split("+")[1], 16) if "+" in val else 0
            out[cur].append({"off": int(m.group(1), 16), "type": m.group(2),
                             "target": m.group(3), "addend": off})
    return out


def disasm_range(ko, start, end):
    return sh(["objdump", "-d", "--start-address=0x%x" % start,
               "--stop-address=0x%x" % end, str(ko)])


def main():
    fops_rows, cmd_rows, summ = [], [], {}
    for name, ko in MODS:
        if not ko.is_file():
            continue
        syms = symbols(ko)
        byname = {s["name"]: s["value"] for s in syms if s["sec"] in (".text", ".init.text")}
        rl = relocs(ko)
        fops = [s for s in syms if "fops" in s["name"].lower() and s["sec"] in (".rodata", ".data")]
        if not fops:
            # scullp 等可能把 fops 命名成 xxx_fops 之外的匿名对象：全 .rodata 里找含 unlocked_ioctl 槽的对象
            fops = []
        for f in fops:
            sec = f["sec"]
            base = f["value"]
            rel = {r["off"]: r for r in rl.get(sec, [])}
            slots = {}
            for off in FOP_FIELDS:
                if base + off in rel:
                    slots[off] = rel[base + off]
            for off, r in sorted(slots.items()):
                fops_rows.append({
                    "module": name, "fops": f["name"], "section": sec,
                    "slot_off": "0x%02x" % off, "field": FOP_FIELDS[off],
                    "target": r["target"], "target_off": "0x%x" % r["addend"]})
            io = slots.get(0x48)
            if not io:
                continue
            # 目标可能是本地符号名（scullp_ioctl），解析成 .text 偏移
            start = io["addend"]
            if start == 0 and io["target"] in byname:
                start = byname[io["target"]]
            end = min(start + 0xA00, 0x20000)
            txt = disasm_range(ko, start, end)
            (OUT / ("out_e3_dis_%s.txt" % name)).write_text(txt, encoding="utf-8")
            # 抽取 cmp 常量、str/ldr 字段偏移、BL 目标
            cmds = []
            for ln in txt.splitlines():
                m = re.match(r"^\s*([0-9a-f]+):\s+[0-9a-f ]+\t(\w+)\s+(.*)$", ln)
                if not m:
                    continue
                a, mn, ops = int(m.group(1), 16), m.group(2), m.group(3).split("//")[0].strip()
                if mn in ("cmp", "subs", "mov", "movk", "and"):
                    for mm in re.finditer(r"#0x([0-9a-f]+)", ops):
                        v = int(mm.group(1), 16)
                        if v >= 0x1000:
                            cmds.append(("const", a, mn, ops))
                            break
                elif mn in ("str", "ldr", "ldrh", "strh", "ldrb", "strb") and "#0x" in ops:
                    v = int(re.search(r"#0x([0-9a-f]+)", ops).group(1), 16)
                    if v != 0:
                        cmds.append(("field", a, mn, ops))
            for kind, a, mn, ops in cmds:
                if kind != "const":
                    continue
                m2 = re.search(r"#0x([0-9a-f]+)", ops)
                cmd_rows.append({"module": name, "handler_off": "0x%x" % start,
                                 "insn_off": "0x%x" % a, "mnemonic": mn,
                                 "imm": "0x" + m2.group(1), "ops": ops})
        summ[name] = {"ko": str(ko), "fops": [f["name"] for f in fops],
                      "has_ioctl": any(r.get("field") == "unlocked_ioctl" for r in fops_rows
                                       if r["module"] == name)}
    with open(OUT / "out_e3_fops.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["module", "fops", "section", "slot_off",
                                          "field", "target", "target_off"])
        w.writeheader()
        w.writerows(fops_rows)
    with open(OUT / "out_e3_ioctl_cmds.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["module", "handler_off", "insn_off",
                                          "mnemonic", "imm", "ops"])
        w.writeheader()
        w.writerows(cmd_rows)
    (OUT / "out_e3_summary.json").write_text(json.dumps(summ, ensure_ascii=False, indent=1))
    print(json.dumps(summ, ensure_ascii=False, indent=1))
    print("fops rows", len(fops_rows), "cmd rows", len(cmd_rows))


if __name__ == "__main__":
    main()
