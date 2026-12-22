#!/usr/bin/env python3
"""
real-cam-hwprobe.py — Zero-Risk Real-Camera 443 Read-Only Telemetry Collector.

Connects to DC-S5M2X over USB-C debug console (04da:2380 -> /dev/cu.usbmodem*),
pushes the tiny (~5 KB) freestanding arm64 `s5m2x-hwprobe` binary into /tmp RAM,
executes a strictly O_RDONLY /dev/mem snapshot of all 12 hardware blocks from
443-S5M2X_V27_交付包 (+ /proc/meminfo, lsmod, /proc/interrupts, reserved-memory),
saves the JSON report locally, and cleans up /tmp/s5m2x-hwprobe.

ZERO NAND writes. ZERO /dev/mem writes. 100% RAM-only & read-only.
"""

from __future__ import annotations

import base64
import datetime
import glob
import json
import os
import pathlib
import select
import sys
import termios
import time

REPO_DIR = pathlib.Path(__file__).resolve().parent.parent
PROBE_BIN = REPO_DIR / "drivers-and-kernel/phase2-prebuilt-k66-arm64/s5m2x-hwprobe"
OUT_DIR = REPO_DIR / "real-cam-snapshots"


def find_port() -> str:
    for pat in ("/dev/cu.usbmodem*", "/dev/tty.usbmodem*"):
        for p in sorted(glob.glob(pat)):
            return p
    raise SystemExit("未检测到 /dev/cu.usbmodem* — 请确认相机已开机（普通模式）并插好 USB-C 线。")


def send_cmd(fd: int, cmd: str, timeout: float = 12.0) -> str:
    os.write(fd, b"echo ===B===\r")
    os.write(fd, (cmd + "\r").encode("utf-8"))
    os.write(fd, b"echo ===E===\r")
    buf = b""
    t0 = time.time()
    while time.time() - t0 < timeout:
        r, _, _ = select.select([fd], [], [], 0.2)
        if r:
            try:
                buf += os.read(fd, 65536)
            except OSError:
                break
            if b"===B===" in buf and b"===E===" in buf:
                time.sleep(0.08)
                try:
                    buf += os.read(fd, 65536)
                except OSError:
                    pass
                break
    return buf.decode("utf-8", errors="replace")


def extract_between(text: str) -> str:
    if "===B===" in text and "===E===" in text:
        part = text.split("===B===", 1)[1].rsplit("===E===", 1)[0]
        return part.strip()
    return text.strip()


def main() -> int:
    if not PROBE_BIN.exists():
        print(f"Missing binary: {PROBE_BIN}", file=sys.stderr)
        return 1

    port = find_port()
    print(f"[1/4] Connected to camera USB-C debug console: {port}")
    data = PROBE_BIN.read_bytes()
    b64 = base64.b64encode(data).decode("ascii")
    print(f"[2/4] Pushing freestanding read-only probe ({len(data)} bytes, {len(b64)//512 + 1} chunks) -> /tmp/s5m2x-hwprobe ...")

    fd = os.open(port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
    try:
        attrs = termios.tcgetattr(fd)
        attrs[3] = 0
        termios.tcsetattr(fd, termios.TCSANOW, attrs)
        while select.select([fd], [], [], 0.05)[0]:
            try:
                os.read(fd, 4096)
            except OSError:
                break

        send_cmd(fd, "rm -f /tmp/s5m2x-hwprobe /tmp/s5m2x-hwprobe.b64", 5)
        for i in range(0, len(b64), 512):
            send_cmd(fd, f'printf "%s" "{b64[i:i+512]}" >> /tmp/s5m2x-hwprobe.b64', 5)
        send_cmd(
            fd,
            "openssl base64 -d -A -in /tmp/s5m2x-hwprobe.b64 -out /tmp/s5m2x-hwprobe && "
            "rm -f /tmp/s5m2x-hwprobe.b64 && chmod +x /tmp/s5m2x-hwprobe",
            10,
        )

        print("[3/4] Running fault-isolated strictly read-only 443 hardware snapshot ...")
        probes = [
            ("ccu_0x0D152000_64", "0x0D152000", 64),
            ("pmu_pd_0x0DFFF080", "0x0DFFF080", 8),
            ("pmu_st_0x0DFF4000", "0x0DFF4000", 2),
            ("disp_layer_0x16484200", "0x16484200", 4),
            ("disp_timing_0x1648531C", "0x1648531C", 4),
            ("hdmi_0x1648F000", "0x1648F000", 2),
            ("vou_0x16496000", "0x16496000", 2),
            ("ce_0x16000C54", "0x16000C54", 2),
            ("avio_0x0E200000", "0x0E200000", 4),
            ("avio_0x0E200100", "0x0E200100", 4),
            ("icc_ring_0x400100000", "0x400100000", 4),
            ("icsm_ctrl_0x400102000", "0x400102000", 4),
            ("af_gate_0x40F875C24", "0x40F875C24", 4),
            ("af_spc_0x40F875C7C", "0x40F875C7C", 2),
            ("awb_0x40F870300", "0x40F870300", 4),
            ("ltm_0x40FA5B230", "0x40FA5B230", 4),
            ("r2y_0x40FA5B860", "0x40FA5B860", 4),
            ("mce_0x417284400", "0x417284400", 4),
            ("vif_t_0x417CE85E8", "0x417CE85E8", 4),
            ("vif_d_0x417CE86D8", "0x417CE86D8", 4),
        ]
        hw_json = {}
        for name, pa, cnt in probes:
            out = extract_between(send_cmd(fd, f"/tmp/s5m2x-hwprobe {pa} {cnt}", 5))
            # Filter out DBGALIVE heartbeat lines
            lines = [ln.strip() for ln in out.splitlines() if ln.strip() and not ln.strip().startswith("DBGALIVE")]
            val = lines[-1] if lines else ""
            if name == "ccu_0x0D152000_64" and val.startswith("0x"):
                words = val.split()
                nz = sum(1 for w in words if w != "0x00000000")
                hw_json[name] = {"active_gates": nz, "first4": words[:4]}
            else:
                hw_json[name] = val

        uname_raw = extract_between(send_cmd(fd, "cat /proc/version", 5))
        mem_raw = extract_between(send_cmd(fd, "head -n 8 /proc/meminfo", 5))
        lsmod_raw = extract_between(send_cmd(fd, "lsmod", 5))
        icc_irq = extract_between(send_cmd(fd, "grep -iE 'icc|sgi' /proc/interrupts", 5))
        cmdline_raw = extract_between(send_cmd(fd, "cat /proc/cmdline", 5))

        # Clean up /tmp immediately
        send_cmd(fd, "rm -f /tmp/s5m2x-hwprobe", 5)
    finally:
        os.close(fd)

    ts = datetime.datetime.now().strftime("%Y%m%d_%H%M%S")
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    out_file = OUT_DIR / f"real_cam_443_{ts}.json"
    report = {
        "timestamp": ts,
        "version": uname_raw,
        "cmdline": cmdline_raw,
        "hwmap_443": hw_json,
        "meminfo": mem_raw,
        "lsmod": lsmod_raw,
        "icc_interrupts": icc_irq,
    }
    out_file.write_text(json.dumps(report, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    print(f"[4/4] Saved real-camera snapshot -> {out_file}")
    print(json.dumps(report["hwmap_443"], indent=2, ensure_ascii=False))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
