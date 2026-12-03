#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""d48dump.py -- DC-S5M2X service-mode 0x48 (64-bit physical address) dumper.

Design facts this tool is built around
--------------------------------------
* One 0x48 transaction returns 4 bytes and costs 6 USB operations:
    ctrl(0x40, wIndex=0) -> bulk OUT 0x01 (16 B frame) -> ctrl(0x40, wIndex=1)
    -> bulk IN 0x81 (1 B type) -> ctrl(0x40, wIndex=1) -> bulk IN 0x81 (16 B reply)
* The camera's 0x48 handler stops answering after a short, finite burst:
    - S1R2 (the reference package): ~200 frames, so it caps at 190 and restarts;
    - our S5M2X, 2026-12-03: 3712 B = 928 frames at ~3.1 ms/frame (~2.9 s).
  Once a transfer actually times out, the handler is wedged: even 0x9B times
  out afterwards.  Therefore the rule is: STOP BEFORE THE TIMEOUT.
* Recovery ladder (cheapest first):
    1. close the device fd, reopen, 0x9B anchor == 0x03E0, 0x48 anchor == 0xAA1F03E0
    2. if the anchor fails: USB reset (libusb dev.reset()), wait, reopen, anchor
    3. if still dead: re-enter service mode (buttons), then power cycle
  A full power cycle is the LAST resort, not the first.

What this tool does
-------------------
* reads `--base .. --base+--length` as 4-byte words with 0x48;
* one process = one session: at most `--cap` words and `--session-seconds`
  seconds, whichever comes first;
* checkpoints every 64 B into `<out>` and `<out>.json`;
* a supervisor process respawns the worker until the range is complete
  (same model as S1R2: a fresh process = a fresh fd = a fresh session);
* `--mode inproc` keeps one process and closes/reopens the device between
  sessions.  Try it; if its anchor check fails after reopen, use the default
  process mode.

Usage
-----
  # probe only (anchor + first 8 words)
  python d48dump.py --base 0x4_0F926000 --length 0x1A5A00 \
                    --out rtos_runtime.bin --probe

  # full dump, adaptive cap 400 -> 800 words/session
  python d48dump.py --base 0x4_0F926000 --length 0x1A5A00 \
                    --out rtos_runtime.bin

  # conservative reference recipe (S1R2): 190 words, 10 ms pace
  python d48dump.py --base 0x4_0F926000 --length 0x1A5A00 \
                    --out rtos_runtime.bin --fixed-cap --cap-start 190 --pace 0.010

Exit codes
----------
  0 complete; 2 session cap (healthy, continue); 4 link error (retry with
  reset and a smaller cap); 5 anchor dead (re-enter service mode); 3 fatal.
"""
import argparse
import hashlib
import json
import os
import sys
import time

try:
    import usb.core
    import usb.util
except ImportError:
    usb = None

VID, PID = 0x04DA, 0x2370
ANCHOR_ADDR = 0x08200000
ANCHOR_9B = 0x03E0                  # low halfword of 0xAA1F03E0 (mov x0, xzr)
ANCHOR_48 = bytes.fromhex("e0031faa")   # 0xAA1F03E0, little-endian bytes
EP_OUT, EP_IN = 0x01, 0x81


class LinkError(Exception):
    pass


# ---------------------------------------------------------------------------
# frames
# ---------------------------------------------------------------------------
def gsum(frame):
    return sum(frame[1:len(frame) - 2]) & 0xFF


def f9b(addr):
    """0x9B read halfword; checksum at [14] (our verified S5M2X form)."""
    f = bytearray(16)
    f[0], f[2], f[3] = 0x08, 0xFF, 0x9B
    f[4:8] = (addr & 0xFFFFFFFF).to_bytes(4, "little")
    f[14] = sum(f[1:14]) & 0xFF
    return bytes(f)


def f48(addr):
    """0x48 read 4 bytes from a 64-bit physical address; checksum at [14]."""
    f = bytearray(16)
    f[0], f[1], f[2], f[3] = 0x08, 0x00, 0xFF, 0x48
    f[4], f[5] = 0x00, 0x03
    f[6:14] = (addr & 0xFFFFFFFFFFFFFFFF).to_bytes(8, "little")
    f[14] = sum(f[1:14]) & 0xFF
    f[15] = 0
    return bytes(f)


# ---------------------------------------------------------------------------
# USB transport: exactly six operations, same as S1R2's rd48()
# ---------------------------------------------------------------------------
def ctrl(dev, index, timeout_ms):
    dev.ctrl_transfer(0x40, 0x00, 0x0000, index, None, timeout=timeout_ms)


def xfer(dev, tx, rx_len, timeout_ms, settle=0.0):
    """One service-mode transaction.  Returns (type_byte, reply_bytes)."""
    ctrl(dev, 0, timeout_ms)
    written = dev.write(EP_OUT, tx, timeout=timeout_ms)
    if written is not None and written != len(tx):
        # A short write means the camera did not accept the whole frame.
        # Do NOT continue: the next read would wait for a reply that will
        # never come, and the handler would be left mid-frame.
        raise LinkError("short bulk OUT: %d/%d bytes" % (written, len(tx)))
    if settle:
        time.sleep(settle)
    ctrl(dev, 1, timeout_ms)
    t = bytes(dev.read(EP_IN, 1, timeout=timeout_ms))
    ctrl(dev, 1, timeout_ms)
    rx = bytes(dev.read(EP_IN, rx_len, timeout=timeout_ms))
    return t, rx


def read9b(dev, addr, timeout_ms):
    t, rx = xfer(dev, f9b(addr), 16, timeout_ms)
    if (len(t) != 1 or t[0] != 0x08 or len(rx) != 16
            or rx[3] != 0x36 or rx[14] != (sum(rx[1:14]) & 0xFF) or rx[15] != 0):
        raise LinkError("invalid 0x9B reply at %#010x: type=%s rx=%s"
                        % (addr, t.hex(), rx.hex()))
    return rx[4] | (rx[5] << 8)


def read48(dev, addr, timeout_ms):
    """Returns 4 bytes, or None if the reply is not a valid 0x49 frame."""
    t, rx = xfer(dev, f48(addr), 16, timeout_ms)
    if len(t) != 1 or t[0] != 0x08:
        return None
    if len(rx) != 16 or rx[3] != 0x49:
        return None
    if rx[14] != (sum(rx[1:14]) & 0xFF) or rx[15] != 0:
        return None
    return rx[5:9]


# ---------------------------------------------------------------------------
# device lifecycle
# ---------------------------------------------------------------------------
def open_cam(args):
    if usb is None:
        raise LinkError("pyusb missing: pip install pyusb libusb-package")
    try:
        import libusb_package
        backend = libusb_package.get_libusb1_backend()
    except Exception:
        backend = None
    dev = usb.core.find(idVendor=VID, idProduct=PID, backend=backend)
    if dev is None:
        raise LinkError("04DA:2370 not found -- camera not in service mode?")
    if not args.any_product:
        try:
            prod = usb.util.get_string(dev, dev.iProduct)
        except Exception:
            prod = None
        if prod != args.product:
            raise LinkError("product string is %r, not %r; refusing"
                            % (prod, args.product))
    try:
        dev.set_configuration()
    except Exception:
        pass
    # Linux: detach the kernel driver and claim the interface.
    try:
        if dev.is_kernel_driver_active(0):
            dev.detach_kernel_driver(0)
    except Exception:
        pass
    try:
        usb.util.claim_interface(dev, 0)
    except Exception:
        pass
    return dev


def close_cam(dev):
    if dev is None:
        return
    try:
        usb.util.release_interface(dev, 0)
    except Exception:
        pass
    try:
        usb.util.dispose_resources(dev)
    except Exception:
        pass


def check_anchor(dev, timeout_ms):
    """Return (ok, message).  Two different probes catch two failure modes."""
    try:
        v9 = read9b(dev, ANCHOR_ADDR, timeout_ms)
    except Exception as e:
        return False, "0x9B anchor failed: %s" % e
    if v9 != ANCHOR_9B:
        return False, "0x9B anchor = 0x%04X (want 0x%04X)" % (v9, ANCHOR_9B)
    try:
        v48 = read48(dev, ANCHOR_ADDR, timeout_ms)
    except Exception as e:
        return False, "0x48 anchor failed: %s" % e
    if v48 != ANCHOR_48:
        return False, "0x48 anchor = %s (want e0031faa)" % (
            "None" if v48 is None else v48.hex())
    return True, "9B=0x%04X 48=%s" % (v9, v48.hex())


def recover(args, dev):
    """USB reset + reopen + anchor.  Returns a live device or None."""
    print("[recover] anchor failed; USB reset + reopen ...")
    try:
        dev.reset()
    except Exception as e:
        print("[recover] reset: %s" % e)
    close_cam(dev)
    time.sleep(1.5)
    for i in range(args.reset_tries):
        try:
            d = open_cam(args)
        except Exception as e:
            print("[recover] open %d/%d: %s" % (i + 1, args.reset_tries, e))
            time.sleep(0.5)
            continue
        ok, msg = check_anchor(d, args.timeout)
        if ok:
            print("[recover] OK after reset: %s" % msg)
            return d
        print("[recover] anchor %d/%d: %s" % (i + 1, args.reset_tries, msg))
        close_cam(d)
        time.sleep(0.5)
    return None


# ---------------------------------------------------------------------------
# manifest / checkpointing
# ---------------------------------------------------------------------------
def sha256_file(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def load_manifest(out, base, length, restart=False):
    path = out + ".json"
    m = None
    if os.path.exists(path):
        try:
            with open(path, "r", encoding="utf-8") as f:
                m = json.load(f)
        except Exception as e:
            print("[manifest] unreadable (%s)" % e)
    if m is None:
        if os.path.exists(out) and os.path.getsize(out) > 0 and not restart:
            raise SystemExit(
                "FATAL: %s exists but %s is missing/corrupt; refusing to "
                "truncate it. Recover the manifest, or pass --restart to "
                "start over (this truncates the image)." % (out, path))
        m = {"file": os.path.basename(out), "base": hex(base), "length": length,
             "written": 0, "status": "running", "sessions": 0,
             "sha256": "", "updated": ""}
    if int(str(m.get("base")), 0) != base or int(m.get("length", -1)) != length:
        raise SystemExit("FATAL: manifest base/length differ from arguments")
    return m


def save_manifest(out, m, with_sha=False):
    path = out + ".json"
    if with_sha and os.path.exists(out):
        m["sha256"] = sha256_file(out)
    m["updated"] = time.strftime("%Y-%m-%dT%H:%M:%S")
    tmp = path + ".tmp"
    with open(tmp, "w", encoding="utf-8") as f:
        json.dump(m, f, indent=1, ensure_ascii=False)
    os.replace(tmp, path)


# ---------------------------------------------------------------------------
# one session
# ---------------------------------------------------------------------------
def run_session(args, cap):
    """Open, anchor, read at most `cap` words / --session-seconds, checkpoint.

    Returns 0 complete, 2 cap/time reached, 4 link error, 5 anchor dead.
    """
    base, length, out = args.base, args.length, args.out
    m = load_manifest(out, base, length, args.restart)
    written = int(m.get("written", 0))
    if written >= length:
        print("[session] already complete: %d/%d" % (written, length))
        return 0

    if not os.path.exists(out):
        open(out, "wb").close()
    fh = open(out, "r+b")
    fh.seek(0, os.SEEK_END)
    size = fh.tell()
    if size < written:
        written -= written % 4
        written = min(written, size - size % 4)
        print("[session] manifest ahead of file; rollback to %d" % written)
        m["written"] = written
    elif size > written:
        fh.truncate(written)
    fh.seek(written)

    dev = None
    n = 0
    t0 = 0.0
    try:
        dev = open_cam(args)
        ok, msg = check_anchor(dev, args.timeout)
        if not ok:
            print("[session] anchor: %s" % msg)
            dev = recover(args, dev)
            if dev is None:
                print("[session] ANCHOR DEAD -- re-enter service mode (buttons).")
                return 5
            print("[session] anchor: OK")
        else:
            print("[session] anchor: %s" % msg)

        m["sessions"] = int(m.get("sessions", 0)) + 1
        t0 = time.time()          # the camera's 0x48 budget starts here
        while written < length and n < cap:
            if args.session_seconds and (time.time() - t0) >= args.session_seconds:
                break
            if args.pace:
                time.sleep(args.pace)
            w = read48(dev, base + written, args.timeout)
            if w is None:
                fh.flush()
                m["written"] = written
                m["last_error"] = "invalid 0x48 reply at 0x%X" % (base + written)
                save_manifest(out, m, with_sha=True)
                print("[session] invalid 0x48 reply at 0x%X" % (base + written))
                return 4
            fh.write(w)
            written += 4
            n += 1
            if written % 64 == 0:
                fh.flush()
                m["written"] = written
                save_manifest(out, m)
        fh.flush()
        m["written"] = written
        dt = max(time.time() - t0, 1e-9)
        rate = (4 * n / dt) if n else 0.0
        m["rate_bps"] = round(rate, 1)
        save_manifest(out, m, with_sha=True)
        print("[session] %d words (%d B) in %.2fs = %.0f B/s; total %d/%d (%.2f%%)"
              % (n, 4 * n, dt, rate, written, length,
                 100.0 * written / length))
        if written >= length:
            m["status"] = "complete"
            save_manifest(out, m, with_sha=True)
            print("[session] COMPLETE %d/%d" % (written, length))
            return 0
        m["status"] = "running"
        save_manifest(out, m)
        return 2
    except Exception as e:
        m["written"] = written
        m["last_error"] = "%s: %s" % (type(e).__name__, e)
        try:
            fh.flush()
        except Exception:
            pass
        save_manifest(out, m, with_sha=True)
        print("[session] LINK ERROR at 0x%X: %s" % (base + written, e))
        return 4
    finally:
        try:
            fh.close()
        except Exception:
            pass
        close_cam(dev)


# ---------------------------------------------------------------------------
# supervisors
# ---------------------------------------------------------------------------
def print_progress(args):
    m = load_manifest(args.out, args.base, args.length, args.restart)
    w = int(m.get("written", 0))
    print("[progress] %d/%d B (%.2f%%), sessions=%s, rate=%s B/s"
          % (w, args.length, 100.0 * w / args.length,
             m.get("sessions", 0), m.get("rate_bps", 0)))
    return w


def run_process_mode(args):
    """One child process per session: the exact S1R2 model."""
    import subprocess
    cap = args.cap_start
    sessions = 0
    fails = 0
    while True:
        if args.max_sessions and sessions >= args.max_sessions:
            print("[supervisor] max sessions reached")
            return 2
        cmd = [sys.executable, os.path.abspath(__file__),
               "--worker", "--cap", str(cap),
               "--base", hex(args.base), "--length", hex(args.length),
               "--out", args.out,
               "--timeout", str(args.timeout),
               "--session-seconds", str(args.session_seconds),
               "--pace", str(args.pace), "--settle", str(args.settle),
               "--product", args.product, "--reset-tries", str(args.reset_tries)]
        if args.any_product:
            cmd.append("--any-product")
        if args.force:
            cmd.append("--force")
        if args.restart:
            cmd.append("--restart")
        rc = subprocess.call(cmd)
        sessions += 1
        w = print_progress(args)
        if rc == 0 or w >= args.length:
            print("[supervisor] done: %d B in %d session(s)" % (w, sessions))
            return 0
        if rc == 5:
            print("[supervisor] anchor dead. Re-enter service mode, then rerun.")
            return 5
        if rc == 4:
            fails += 1
            if fails >= args.max_failures:
                print("[supervisor] %d consecutive link errors; giving up. "
                      "Check service mode / cable, then rerun." % fails)
                return 5
            if not args.fixed_cap:
                cap = max(args.cap_min, cap - args.cap_down)
                print("[supervisor] link error; cap -> %d" % cap)
            time.sleep(args.retry_delay)
            continue
        if rc == 2:
            fails = 0
            if not args.fixed_cap:
                cap = min(args.cap_max, cap + args.cap_step)
            continue
        print("[supervisor] fatal child exit %d" % rc)
        return rc


def run_inproc_mode(args):
    """One process, close/reopen the device between sessions."""
    cap = args.cap_start
    sessions = 0
    fails = 0
    while True:
        if args.max_sessions and sessions >= args.max_sessions:
            print("[supervisor] max sessions reached")
            return 2
        rc = run_session(args, cap)
        sessions += 1
        w = print_progress(args)
        if rc == 0 or w >= args.length:
            print("[supervisor] done: %d B in %d session(s)" % (w, sessions))
            return 0
        if rc == 5:
            print("[supervisor] anchor dead. Re-enter service mode, then rerun.")
            return 5
        if rc == 4:
            fails += 1
            if fails >= args.max_failures:
                print("[supervisor] %d consecutive link errors; giving up. "
                      "Check service mode / cable, then rerun." % fails)
                return 5
            if not args.fixed_cap:
                cap = max(args.cap_min, cap - args.cap_down)
                print("[supervisor] link error; cap -> %d" % cap)
            time.sleep(args.retry_delay)
            continue
        if rc == 2:
            fails = 0
            if not args.fixed_cap:
                cap = min(args.cap_max, cap + args.cap_step)
            continue
        print("[supervisor] fatal exit %d" % rc)
        return rc


# ---------------------------------------------------------------------------
# CLI
# ---------------------------------------------------------------------------
def parse_args(argv):
    ap = argparse.ArgumentParser(
        description="S5M2X service-mode 0x48 DRAM dumper (session-bounded)")
    ap.add_argument("--base", type=lambda s: int(s, 0),
                    help="first physical address (4-byte aligned)")
    ap.add_argument("--length", type=lambda s: int(s, 0),
                    help="bytes to read (multiple of 4)")
    ap.add_argument("--out", help="output image")
    ap.add_argument("--cap-start", type=int, default=400,
                    help="words in the first session (default 400)")
    ap.add_argument("--cap-min", type=int, default=200)
    ap.add_argument("--cap-max", type=int, default=700)
    ap.add_argument("--cap-step", type=int, default=100,
                    help="increase after a full healthy session")
    ap.add_argument("--cap-down", type=int, default=150,
                    help="decrease after a link error")
    ap.add_argument("--fixed-cap", action="store_true",
                    help="do not adapt the cap")
    ap.add_argument("--session-seconds", type=float, default=2.0,
                    help="wall-clock budget per session (default 2.0 s)")
    ap.add_argument("--pace", type=float, default=0.0,
                    help="sleep before each word (S1R2 used 0.010)")
    ap.add_argument("--settle", type=float, default=0.0,
                    help="sleep between bulk OUT and ctrl(1); 0 = off")
    ap.add_argument("--timeout", type=int, default=5000, help="ms")
    ap.add_argument("--retry-delay", type=float, default=1.0)
    ap.add_argument("--max-failures", type=int, default=5,
                    help="give up after N consecutive link errors (default 5)")
    ap.add_argument("--reset-tries", type=int, default=10)
    ap.add_argument("--max-sessions", type=int, default=0)
    ap.add_argument("--mode", choices=("process", "inproc"), default="process")
    ap.add_argument("--product", default="DC-S5M2X")
    ap.add_argument("--any-product", action="store_true")
    ap.add_argument("--probe", action="store_true",
                    help="anchor + first 8 words, then exit")
    ap.add_argument("--force", action="store_true",
                    help="allow addresses outside 0x4_00000000..0x4_FFFFFFFF")
    ap.add_argument("--restart", action="store_true",
                    help="allow a new manifest when the image exists (truncates)")
    ap.add_argument("--selftest", action="store_true")
    ap.add_argument("--worker", action="store_true", help=argparse.SUPPRESS)
    ap.add_argument("--cap", type=int, default=0, help=argparse.SUPPRESS)
    return ap.parse_args(argv)


def main(argv=None):
    args = parse_args(argv if argv is not None else sys.argv[1:])

    if args.selftest:
        assert f48(0x08200000).hex() == "0800ff48000300002008000000007200"
        assert f48(0x4_0F926000).hex() == "0800ff4800030060920f040000004f00"
        assert f9b(0x08200000)[14] == 0xC2
        print("selftest OK: f48/f9b frames match the verified 2026-12-03 bytes")
        return 0

    if args.base is None or args.length is None or not args.out:
        raise SystemExit("--base, --length and --out are required")
    if args.base % 4 or args.length % 4:
        raise SystemExit("base and length must be multiples of 4")
    if not args.force and not (0x4_00000000 <= args.base
                               and args.base + args.length <= 0x5_00000000):
        raise SystemExit("range outside 0x4_00000000..0x5_00000000; use --force")

    if args.probe:
        try:
            dev = open_cam(args)
        except Exception as e:
            print("[probe] %s" % e)
            return 5
        try:
            ok, msg = check_anchor(dev, args.timeout)
            print("[probe] anchor: %s" % msg)
            if not ok:
                return 5
            for i in range(8):
                a = args.base + 4 * i
                w = read48(dev, a, args.timeout)
                print("  %#012x: %s" % (a, "None" if w is None else w.hex(" ")))
        finally:
            close_cam(dev)
        return 0

    if args.worker:
        if args.cap <= 0:
            args.cap = args.cap_start
        return run_session(args, args.cap)

    if args.mode == "inproc":
        return run_inproc_mode(args)
    return run_process_mode(args)


if __name__ == "__main__":
    sys.exit(main())
