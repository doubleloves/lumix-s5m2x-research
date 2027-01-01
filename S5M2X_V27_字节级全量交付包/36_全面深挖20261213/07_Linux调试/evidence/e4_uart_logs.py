#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""E4: WF17 调试面 —— UART/USIO 拓扑、console、日志路径（纯离线）。

数据源：
  work/unpacked/dtb/devicetree.dts      V2.7 program#4 DTB（反编译文本）
  work/unpacked/kernel/Image            Linux 4.19.124 解压镜像（VA = 0xffffff8008080000 + file）
  work/unpacked/kernel/kallsyms.csv     VA/file/类型/名字（72,706 符号）
  rootfs0 /etc/init.d/S02-mount|finit  日志/控制台行为
输出：out_e4_uart.csv / out_e4_kernel_syms.csv / out_e4_logs.csv / out_e4_summary.json
"""
import csv
import json
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
OUT = Path(__file__).resolve().parent
K = ROOT / "work" / "unpacked" / "kernel"
IMG = (K / "Image").read_bytes()
BASE = 0xFFFFFF8008080000


def u32(va):
    o = va - BASE
    return struct.unpack_from("<I", IMG, o)[0]


def u64(va):
    o = va - BASE
    return struct.unpack_from("<Q", IMG, o)[0]


def main():
    # ---------- 1) DTS UART 节点 ----------
    dts = (ROOT / "work" / "unpacked" / "dtb" / "devicetree.dts").read_text(errors="replace")
    uart_rows = []
    for m in re.finditer(r"usio_uart@([0-9a-f]+)\s*\{(.*?)\};", dts, re.S):
        node, body = m.group(1), m.group(2)
        reg = re.search(r"reg = <0x0 0x([0-9a-f]+) 0x0 0x([0-9a-f]+)>", body)
        irq = re.search(r"interrupts = <(.*?)>", body)
        status = re.search(r'status = "(\w+)"', body)
        uart_rows.append({
            "node": "usio_uart@" + node,
            "reg_base": "0x" + reg.group(1) if reg else "",
            "reg_size": "0x" + reg.group(2) if reg else "",
            "interrupts": (irq.group(1).strip() if irq else ""),
            "status": status.group(1) if status else "",
            "compatible": "socionext,milbeaut-usio-uart" if "milbeaut-usio-uart" in body else "",
        })
    # aliases + chosen
    aliases = dict(re.findall(r'(serial\d) = "/soc/usio_uart@([0-9a-f]+)"', dts))
    bootargs = re.search(r'bootargs = "([^"]*)"', dts).group(1)
    stdout_path = re.search(r'stdout-path = "([^"]*)"', dts).group(1)
    with open(OUT / "out_e4_uart.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["node", "reg_base", "reg_size", "interrupts",
                                          "status", "compatible"])
        w.writeheader()
        w.writerows(uart_rows)

    # ---------- 2) mlb_usio_uart_driver 结构 ----------
    syms = {}
    for ln in (K / "kallsyms.csv").read_text(errors="replace").splitlines():
        p = ln.split(",")
        if len(p) == 5:
            try:
                syms[p[2]] = (p[0], p[1], int(p[3], 16), int(p[4]))
            except ValueError:
                continue
    uart_drv_va = int(syms["mlb_usio_uart_driver"][0], 16)
    fields = {
        "owner": u64(uart_drv_va + 0x00),
        "driver_name": u64(uart_drv_va + 0x08),
        "dev_name": u64(uart_drv_va + 0x10),
        "major": u32(uart_drv_va + 0x18),
        "minor": u32(uart_drv_va + 0x1C),
        "nr": u32(uart_drv_va + 0x20),
        "cons": u64(uart_drv_va + 0x28),
    }
    # .rela.dyn 在 Image 内：找 24B 项 {r_offset, r_info=0x403, r_addend}
    # 结构区 [uart_drv_va, +0x40) 的重定位补出字符串指针
    rela_hits = []
    for off in range(0, len(IMG) - 24, 8):
        ro, ri, ra = struct.unpack_from("<QQQ", IMG, off)
        if ri == 0x403 and uart_drv_va <= ro < uart_drv_va + 0x40:
            rela_hits.append((ro - uart_drv_va, ra, off))
    def cstr(va, n=48):
        o = va - BASE
        return IMG[o:o + n].split(b"\0")[0].decode("latin1", "replace")
    resolved = []
    for delta, addend, off in sorted(rela_hits):
        resolved.append({"struct_off": "0x%02x" % delta, "addend": "0x%x" % addend,
                         "string": cstr(addend) if BASE <= addend < BASE + len(IMG) else "",
                         "rela_file_off": "0x%x" % off})
    # ---------- 3) kallsyms: USIO/UART/console/日志 相关符号 ----------
    want = re.compile(r"(mlb_usio|usio_|ttyUSI|uart_|earlycon|printk|console_|syslog|klogd)")
    sym_rows = []
    for name, (va, typ, off, size) in syms.items():
        if want.search(name):
            sym_rows.append({"symbol": name, "va": va, "type": typ,
                             "file_off": "0x%x" % off, "size": str(size)})
    sym_rows.sort(key=lambda r: r["file_off"])
    with open(OUT / "out_e4_kernel_syms.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["symbol", "va", "type", "file_off", "size"])
        w.writeheader()
        w.writerows(sym_rows)

    # ---------- 4) 日志/控制台路径（rootfs 与内核字符串） ----------
    log_rows = []
    for p in [ROOT / "work" / "alldiff" / "rootfs" / "v27_r0_x" / "etc" / "init.d" / "S02-mount",
              ROOT / "work" / "alldiff" / "rootfs" / "v27_r0_x" / "etc" / "init.d" / "netstart"]:
        if p.is_file():
            for no, ln in enumerate(p.read_text(errors="replace").splitlines(), 1):
                if re.search(r"/var/log|dmesg|syslog|klog|/tmp/.*log|console|tty", ln):
                    log_rows.append({"source": str(p.relative_to(ROOT)), "line": no,
                                     "text": ln.strip()[:160]})
    kstrs = (K / "kernel.strings.txt").read_text(errors="replace").splitlines()
    for ln in kstrs:
        if re.search(r"(/var/log|/dev/kmsg|klogd|syslogd|console=|loglevel)", ln):
            log_rows.append({"source": "kernel.strings.txt", "line": 0,
                             "text": ln.strip()[:160]})
    with open(OUT / "out_e4_logs.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["source", "line", "text"])
        w.writeheader()
        w.writerows(log_rows)

    summ = {"dts_uarts": len(uart_rows), "aliases": aliases, "bootargs": bootargs,
            "stdout_path": stdout_path,
            "uart_driver": {k: (hex(v) if isinstance(v, int) and v > 0x10000 else v)
                            for k, v in fields.items()},
            "uart_driver_addrs": {"va": hex(uart_drv_va), "file_off": "0x%x" % (uart_drv_va - BASE)},
            "uart_driver_relocs": resolved,
            "kernel_sym_rows": len(sym_rows), "log_rows": len(log_rows)}
    (OUT / "out_e4_summary.json").write_text(json.dumps(summ, ensure_ascii=False, indent=1))
    print(json.dumps(summ, ensure_ascii=False, indent=1)[:4000])


if __name__ == "__main__":
    main()
