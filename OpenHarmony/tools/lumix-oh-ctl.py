#!/usr/bin/env python3
"""
lumix-oh-ctl.py — macOS Companion Control Client for DC-S5M2X Clean Linux 6.6 + OH DSoftBus-Lite.

Supports:
  - UDP 5684  : CoAP LAN discovery (`discover`)
  - TCP 37025 : Control Plane (`ping`, `info`, `icc`, `params`, `sd-list`, `sd-get`,
                               `shutter`, `set-param`, `lut-list`, `lut-push`, `nas-sync`)
  - HTTP 8080 : REST/Media API (see 05-App控制协议与OpenAPI文档.md)
"""

from __future__ import annotations

import argparse
import json
import os
import socket
import sys


def cmd_discover(host: str, port: int, timeout: float) -> int:
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.setsockopt(socket.SOL_SOCKET, socket.SO_BROADCAST, 1)
    s.settimeout(timeout)
    s.sendto(b"OH_DISCOVER", (host, port))
    found = 0
    try:
        while True:
            data, peer = s.recvfrom(4096)
            found += 1
            text = data.decode("utf-8", errors="replace").strip()
            try:
                obj = json.loads(text)
                print(f"[{peer[0]}:{peer[1]}]\n{json.dumps(obj, indent=2, ensure_ascii=False)}")
            except Exception:
                print(f"[{peer[0]}:{peer[1]}] {text}")
            if host != "255.255.255.255":
                break
    except socket.timeout:
        pass
    finally:
        s.close()
    if found == 0:
        print("No OH-DSoftBus-Lite devices responded.", file=sys.stderr)
        return 1
    return 0


def cmd_tcp(host: str, port: int, command: str, timeout: float) -> int:
    with socket.create_connection((host, port), timeout=timeout) as s:
        s.settimeout(timeout)
        s.sendall((command + "\nQUIT\n").encode("utf-8"))
        chunks = []
        while True:
            data = s.recv(4096)
            if not data:
                break
            chunks.append(data)
    out = b"".join(chunks).decode("utf-8", errors="replace").strip()
    try:
        obj = json.loads(out)
        print(json.dumps(obj, indent=2, ensure_ascii=False))
    except Exception:
        print(out)
    return 0


def cmd_sd_get(host: str, port: int, relpath: str, out_file: str, timeout: float) -> int:
    with socket.create_connection((host, port), timeout=timeout) as s:
        s.settimeout(timeout)
        s.sendall(f"SD_GET {relpath}\n".encode("utf-8"))
        buf = b""
        while b"\n" not in buf:
            chunk = s.recv(1024)
            if not chunk:
                print("Connection closed before header", file=sys.stderr)
                return 1
            buf += chunk
        hdr, rest = buf.split(b"\n", 1)
        hdr_s = hdr.decode("utf-8", errors="replace").strip()
        if not hdr_s.startswith("OK "):
            print(f"Error: {hdr_s}", file=sys.stderr)
            return 1
        total = int(hdr_s.split()[1])
        got = len(rest)
        with open(out_file, "wb") as f:
            if rest:
                f.write(rest[:total])
            while got < total:
                chunk = s.recv(min(65536, total - got))
                if not chunk:
                    break
                f.write(chunk)
                got += len(chunk)
        print(f"[OK] Downloaded {relpath} -> {out_file} ({got}/{total} bytes)")
        return 0 if got == total else 1


def cmd_lut_push(host: str, port: int, local_file: str, name: str, timeout: float) -> int:
    data = open(local_file, "rb").read()
    lut_name = name or os.path.basename(local_file)
    with socket.create_connection((host, port), timeout=timeout) as s:
        s.settimeout(timeout)
        s.sendall(f"LUT_PUT {lut_name} {len(data)}\n".encode("utf-8"))
        s.sendall(data)
        s.sendall(b"QUIT\n")
        resp = b""
        while True:
            c = s.recv(4096)
            if not c:
                break
            resp += c
    print(resp.decode("utf-8", errors="replace").strip())
    return 0


def main() -> int:
    p = argparse.ArgumentParser(description="DC-S5M2X OH-DSoftBus-Lite macOS Control Client")
    p.add_argument("--host", default="192.168.7.2", help="Camera IP (or 255.255.255.255 for broadcast discover)")
    p.add_argument("--coap-port", type=int, default=5684)
    p.add_argument("--session-port", type=int, default=37025)
    p.add_argument("--timeout", type=float, default=5.0)
    sub = p.add_subparsers(dest="cmd", required=True)

    sub.add_parser("discover", help="UDP 5684 CoAP discovery")
    sub.add_parser("ping", help="TCP 37025 PING")
    sub.add_parser("info", help="Device & kernel capability descriptor")
    sub.add_parser("icc", help="RTOS ICC/ICSM bridge status")
    sub.add_parser("params", help="Camera telemetry (ISO/F/Shutter/LUT/SD)")
    sub.add_parser("sd-list", help="List DCIM photos/videos on /mnt/sd1")

    p_get = sub.add_parser("sd-get", help="Download original photo/RAW from /mnt/sd1 via SD_GET")
    p_get.add_argument("relpath", help="Relative path on SD1, e.g. DCIM/100_PANA/P1000001.JPG")
    p_get.add_argument("out", help="Local destination file path")

    p_sh = sub.add_parser("shutter", help="Trigger shutter via RTOS ICC (press|half|release)")
    p_sh.add_argument("action", default="press", nargs="?", choices=["press", "half", "release"])

    p_sp = sub.add_parser("set-param", help="Set camera parameter via RTOS ICC (iso|aperture|shutter|wb|lut)")
    p_sp.add_argument("key")
    p_sp.add_argument("value")

    sub.add_parser("lut-list", help="List uploaded LUTs on camera")
    p_lp = sub.add_parser("lut-push", help="Upload a .cube/.vlt LUT file to camera")
    p_lp.add_argument("file", help="Local .cube/.vlt file")
    p_lp.add_argument("--name", default="", help="Optional target filename on camera")

    p_af = sub.add_parser("af-point", help="Set AF tracking coordinate (0..1000)")
    p_af.add_argument("x", type=int); p_af.add_argument("y", type=int)

    p_fs = sub.add_parser("focus-stack", help="Run focus stacking sequence (shots, step)")
    p_fs.add_argument("shots", type=int, default=5, nargs="?")
    p_fs.add_argument("step", type=int, default=10, nargs="?")

    p_tl = sub.add_parser("timelapse", help="Run intervalometer timelapse (shots, interval_ms)")
    p_tl.add_argument("shots", type=int, default=3, nargs="?")
    p_tl.add_argument("interval_ms", type=int, default=100, nargs="?")

    p_rec = sub.add_parser("rec", help="Start or stop video recording via ICC")
    p_rec.add_argument("state", choices=["start", "stop"])

    p_osd = sub.add_parser("osd-set", help="Draw text + optional QR URL on LCD/EVF OSD overlay")
    p_osd.add_argument("text")
    p_osd.add_argument("--qr", default="")

    sub.add_parser("telemetry", help="Read battery, temp, Fn-key, Wi-Fi power, SD owner, OSD & Gyro status")

    p_fn = sub.add_parser("fn-bind", help="Bind camera Fn1 key action (e.g. nas_sync, wifi_toggle)")
    p_fn.add_argument("action")

    p_wp = sub.add_parser("wifi-power", help="Control QCA9377 power via RTOS ICC (on|off)")
    p_wp.add_argument("state", choices=["on", "off"])

    p_sd = sub.add_parser("sd-arb", help="Safe SD1 arbitration (linux_ro|rtos_rw)")
    p_sd.add_argument("owner", choices=["linux_ro", "rtos_rw"])

    p_gy = sub.add_parser("gyro-capture", help="Capture IBIS Gyroflow .gcsv log (samples)")
    p_gy.add_argument("samples", type=int, default=50, nargs="?")

    p_sync = sub.add_parser("nas-sync", help="Trigger direct SD1 -> WebDAV NAS incremental upload")
    p_sync.add_argument("url", help="WebDAV URL (http://...:5005/... or https://dav.*.5ddd.com:443/...)")
    p_sync.add_argument("--user", default="", help="Optional Basic Auth user:pass")

    args = p.parse_args()
    if args.cmd == "discover":
        return cmd_discover(args.host, args.coap_port, args.timeout)
    mapping = {
        "ping": "PING",
        "info": "INFO",
        "icc": "ICC_STATUS",
        "params": "CAM_PARAMS",
        "sd-list": "SD_LIST",
        "lut-list": "LUT_LIST",
        "telemetry": "TELEMETRY",
    }
    if args.cmd in mapping:
        return cmd_tcp(args.host, args.session_port, mapping[args.cmd], args.timeout)
    if args.cmd == "af-point":
        return cmd_tcp(args.host, args.session_port, f"AF_POINT {args.x} {args.y}", args.timeout)
    if args.cmd == "focus-stack":
        return cmd_tcp(args.host, args.session_port, f"FOCUS_STACK {args.shots} {args.step}", max(args.timeout, 15.0))
    if args.cmd == "timelapse":
        return cmd_tcp(args.host, args.session_port, f"TIMELAPSE {args.shots} {args.interval_ms}", max(args.timeout, 15.0))
    if args.cmd == "rec":
        return cmd_tcp(args.host, args.session_port, f"REC {args.state}", args.timeout)
    if args.cmd == "osd-set":
        payload = f"{args.text}|{args.qr}" if args.qr else args.text
        return cmd_tcp(args.host, args.session_port, f"OSD_SET {payload}", args.timeout)
    if args.cmd == "fn-bind":
        return cmd_tcp(args.host, args.session_port, f"FN_BIND {args.action}", args.timeout)
    if args.cmd == "wifi-power":
        return cmd_tcp(args.host, args.session_port, f"WIFI_POWER {args.state}", args.timeout)
    if args.cmd == "sd-arb":
        return cmd_tcp(args.host, args.session_port, f"SD_ARB {args.owner}", args.timeout)
    if args.cmd == "gyro-capture":
        return cmd_tcp(args.host, args.session_port, f"GYRO_CAPTURE {args.samples}", args.timeout)
    if args.cmd == "sd-get":
        return cmd_sd_get(args.host, args.session_port, args.relpath, args.out, max(args.timeout, 30.0))
    if args.cmd == "shutter":
        return cmd_tcp(args.host, args.session_port, f"SHUTTER {args.action}", args.timeout)
    if args.cmd == "set-param":
        return cmd_tcp(args.host, args.session_port, f"SET_PARAM {args.key} {args.value}", args.timeout)
    if args.cmd == "lut-push":
        return cmd_lut_push(args.host, args.session_port, args.file, args.name, max(args.timeout, 15.0))
    if args.cmd == "nas-sync":
        cmd_s = f"NAS_SYNC {args.url}" + (f" {args.user}" if args.user else "")
        return cmd_tcp(args.host, args.session_port, cmd_s, max(args.timeout, 60.0))
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
