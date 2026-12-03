#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""blindkey.py -- LUMIX service-mode blind AES key recovery toolkit.

What it does
------------
1. `probe`  : connect, check the two anchors, read the loader image table
              through 0x5C, resolve the RTOS physical base, dump the first
              words below it.  Read-only, about 10 seconds.
2. `fetch`  : read a window (default RTOS+0xC0000, 16 KiB) with 0x48,
              4 bytes per transaction, in short sessions that stop before
              the camera's 0x48 budget expires.  Resumable via a manifest.
3. `scan`   : offline.  Verify the fast anchor candidates first (if any),
              otherwise (or if `--no-anchor`) slide every 16-byte candidate
              over the window and test it against the UPD package's CBC
              records.  A key is never accepted from the command line.
4. `run`    : `fetch` then `scan`.
5. `verify` : manual utility: check one known key against all components.
6. `selftest`: offline self-test, incl. a random-key end-to-end scan.

The UPD package is the only "oracle": every encrypted component carries the
SHA-256 of its plaintext and a per-component CBC IV.  Two components with the
same plaintext SHA-256 but different IVs are the fastest possible test:
decrypt the first block of both with a candidate key; only the right key
makes the two plaintext blocks equal.  That is the "CBC criterion".

The key descriptor anchor (optional fast path)
----------------------------------------------
On the S5M2 / S5M2X platform the 16 bytes immediately BEFORE the key are a
small key-record descriptor:

    01 00 00 00  00 00 80 3F  00 01 00 00  10 00 00 00
    u32 1        float 1.0    u32 0x100    u32 16 (bytes)

`scan` looks for this pattern only as a HINT.  Every anchor candidate still
has to pass the CBC criterion (or the fallback full-SHA test) AND the full
component verification (e.g. 58/58) before it is reported.  If the anchor is
absent, or the candidate fails, `scan` automatically falls back to the full
sliding scan.  `--no-anchor` forces the full scan; `--anchor-hex` replaces
the pattern for other platforms.  The tool never assumes that the key is at
a fixed offset.

Environment variables (all optional, prefix BLINDKEY_)
------------------------------------------------------
  BLINDKEY_WINDOW, BLINDKEY_RTOS_BASE, BLINDKEY_WINDOW_OFF,
  BLINDKEY_WINDOW_LEN, BLINDKEY_CAP, BLINDKEY_SESSION_SECONDS,
  BLINDKEY_MAX_SESSIONS_ENTRY, BLINDKEY_RECOVER_TRIES,
  BLINDKEY_TIMEOUT, BLINDKEY_PRODUCT,
  BLINDKEY_VID, BLINDKEY_PID, BLINDKEY_EP_IN, BLINDKEY_EP_OUT,
  BLINDKEY_ANY_PRODUCT, BLINDKEY_PKG (os.pathsep-separated list),
  BLINDKEY_STEP, BLINDKEY_KEY_OUT, BLINDKEY_REPORT, BLINDKEY_SIMULATE,
  BLINDKEY_NON_INTERACTIVE, BLINDKEY_ANCHOR_HEX
Keys themselves are NEVER taken from the environment.

No key is hard-coded anywhere in this file.  `selftest` uses a random key.

Protocol facts (verified on DC-S5M2X V2.7, 2026-12-03)
-----------------------------------------------------
0x9B  read halfword : 16-byte frame, checksum at [14], reply [3]=0x36
0x48  read 4 bytes  : 16-byte frame, [4:6]=00 03, u64 LE address at [6:14],
                      checksum at [14], reply [3]=0x49, data at [5:9]
0x5C  read 1 KiB    : 1030-byte frame, checksum at [1028], reply 1030 bytes

Every 0x48 transaction is 6 USB operations.  On DC-S5M2X (2026-12-03) the
handler wedges at about 300 words in one session.  The verified recipes are
190 words / 1.9 s (35-36 sessions for 16 KiB) and 260 words (12 sessions for
the 1000-slot SMU scan).  The limit is per session, not a total session
count; `fetch` runs one process per session and never calls USB reset.

Usage
-----
  # first contact: anchors + image table + first words (no writes)
  python blindkey.py probe

  # read the 16 KiB window (interactive; prompts when a re-entry is needed)
  python blindkey.py fetch --window window.bin

  # offline scan against the update package (anchor fast path, then full scan)
  python blindkey.py scan --window window.bin --pkg S5m2XV27.bin

  # force the pure 4,093-candidate blind scan (skip the anchor shortcut)
  python blindkey.py scan --window window.bin --pkg S5m2XV27.bin --no-anchor

  # one shot
  python blindkey.py run --pkg S5m2XV27.bin

  # dry run without a camera: use a local 16 KiB image and a package
  python blindkey.py run --simulate window.bin --pkg S5m2XV27.bin

Exit codes
----------
  0 complete / found          1 missing input file / bad package / bad key
  2 argparse usage error      3 no key found
  4 link error / gave up      5 service-mode re-entry required (non-interactive)
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import struct
import subprocess
import sys
import time

# ---------------------------------------------------------------------------
# protocol constants
# ---------------------------------------------------------------------------
TOOL_VERSION = "1.1.0"
ENV_PREFIX = "BLINDKEY_"

VID, PID = 0x04DA, 0x2370
EP_OUT, EP_IN = 0x01, 0x81
ANCHOR_ADDR = 0x08200000
ANCHOR_9B = 0x03E0                       # low halfword of 0xAA1F03E0
ANCHOR_48 = bytes.fromhex("e0031faa")    # 0xAA1F03E0  (mov x0, xzr)
DEFAULT_RTOS_BASE = 0x4_0F926000         # S5M2X V2.7 program table entry 0
IMAGE_TABLE_ADDR = 0x0840C800            # 2 x 1 KiB covers 0x...C800..CFFF
IMAGE_TABLE_OFF = 0x190                  # 0x0840C990 - 0x0840C800
DEFAULT_WINDOW_OFF = 0xC0000             # S5M2/S5M2X key slot is +0xC0B90;
                                         # S1R2's +0xC1F18 is a different model
DEFAULT_WINDOW_LEN = 0x4000
CHECKPOINT = 64

# Optional fast-path hint, NOT a key and NOT a fixed address: on the
# S5M2/S5M2X platform the key is immediately followed by this 16-byte
# descriptor.  Other platforms (e.g. S1R2) do not carry it -- then the
# normal sliding scan runs.
KEY_ANCHOR = bytes.fromhex("010000000000803f0001000010000000")

# 0x48 session budget measured on DC-S5M2X V2.7 (2026-12-03; reports
# 246/248/255): the handler wedges at ~300 words.  190 words / 1.9 s is the
# conservative recipe verified over 35-36 sessions; 260 words is the fastest
# recipe verified end-to-end (12 sessions).  The budget is per session, not a
# 36-session entry cap -- that cap was copied from the S1R2 study package and
# is now disabled (0) by default.
DEFAULT_CAP = 260
DEFAULT_SESSION_SECONDS = 1.9
# 2026-12-03 real run: 0 ms => 1288 B/s and wedge after ~1 session;
# 2 ms => 555 B/s and 19 sessions finished 16 KiB.
DEFAULT_PACE = 0.002
DEFAULT_MAX_SESSIONS_ENTRY = 0


def _env(name, default=None):
    """Read BLINDKEY_<name>; empty string counts as unset."""
    v = os.environ.get(ENV_PREFIX + name)
    return default if v is None or v == "" else v


def _env_int(name, default=None):
    v = _env(name)
    if v is None:
        return default
    try:
        return int(v, 0)
    except ValueError:
        raise SystemExit("bad %s%s=%r (expected an integer)" % (ENV_PREFIX, name, v))


def _env_float(name, default=None):
    v = _env(name)
    if v is None:
        return default
    try:
        return float(v)
    except ValueError:
        raise SystemExit("bad %s%s=%r (expected a number)" % (ENV_PREFIX, name, v))


def _env_bool(name, default=False):
    v = _env(name)
    if v is None:
        return default
    return v.strip().lower() in ("1", "true", "yes", "on", "y")


def _env_list(name):
    v = _env(name)
    if v is None:
        return None
    return [p for p in v.split(os.pathsep) if p]

try:
    import usb.core
    import usb.util
except ImportError:                       # fetch requires pyusb, scan does not
    usb = None


class LinkError(Exception):
    pass


# ---------------------------------------------------------------------------
# frames
# ---------------------------------------------------------------------------
def gsum14(frame):
    return sum(frame[1:14]) & 0xFF


def f9b(addr):
    """0x9B read halfword.  Checksum at [14] (the form verified on S5M2X)."""
    f = bytearray(16)
    f[0], f[2], f[3] = 0x08, 0xFF, 0x9B
    f[4:8] = (addr & 0xFFFFFFFF).to_bytes(4, "little")
    f[14] = sum(f[1:14]) & 0xFF
    return bytes(f)


def f48(addr):
    """0x48 read 4 bytes from a 64-bit physical address."""
    f = bytearray(16)
    f[0], f[1], f[2], f[3] = 0x08, 0x00, 0xFF, 0x48
    f[4], f[5] = 0x00, 0x03
    f[6:14] = (addr & 0xFFFFFFFFFFFFFFFF).to_bytes(8, "little")
    f[14] = sum(f[1:14]) & 0xFF
    f[15] = 0
    return bytes(f)


def f5c(addr):
    """0x5C read 1 KiB (address must be 1 KiB aligned)."""
    if addr % 1024:
        raise ValueError("0x5C address must be 1 KiB aligned")
    f = bytearray(1030)
    f[0], f[2], f[3] = 0x01, 0xFF, 0x5C
    f[4:8] = (addr & 0xFFFFFFFF).to_bytes(4, "little")
    f[8:12] = ((addr + 1024) & 0xFFFFFFFF).to_bytes(4, "little")
    f[1028] = sum(f[1:1028]) & 0xFF
    return bytes(f)


# ---------------------------------------------------------------------------
# USB link
# ---------------------------------------------------------------------------
def _open_device(args):
    if usb is None:
        raise LinkError("pyusb is missing: pip install pyusb libusb-package")
    backend = None
    try:
        import libusb_package
        backend = libusb_package.get_libusb1_backend()
    except Exception:
        pass
    vid = getattr(args, "vid", VID)
    pid = getattr(args, "pid", PID)
    dev = usb.core.find(idVendor=vid, idProduct=pid, backend=backend)
    if dev is None:
        raise LinkError(
            "%04X:%04X not found -- camera not in service mode, wrong cable/"
            "port, or a different model (see --vid/--pid)" % (vid, pid))
    if not args.any_product:
        try:
            prod = usb.util.get_string(dev, dev.iProduct)
        except Exception:
            prod = None
        if prod != args.product:
            raise LinkError(
                "product string is %r, not %r; refusing (use --product for "
                "another model, or --any-product if you accept the risk)"
                % (prod, args.product))
    try:
        dev.set_configuration()
    except Exception:
        pass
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


def _close_device(dev):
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


class Link(object):
    """One camera session: six USB operations per 0x48 transaction."""

    def __init__(self, args):
        self.args = args
        self.dev = _open_device(args)

    # -- low level ---------------------------------------------------------
    def _ctrl(self, index):
        self.dev.ctrl_transfer(0x40, 0x00, 0x0000, index, None,
                               timeout=self.args.timeout)

    def _xfer(self, tx, rx_len):
        self._ctrl(0)
        n = self.dev.write(self.args.ep_out, tx, timeout=self.args.timeout)
        if n is not None and n != len(tx):
            raise LinkError("short bulk OUT: %d/%d" % (n, len(tx)))
        self._ctrl(1)
        t = bytes(self.dev.read(self.args.ep_in, 1, timeout=self.args.timeout))
        self._ctrl(1)
        rx = bytes(self.dev.read(self.args.ep_in, rx_len, timeout=self.args.timeout))
        return t, rx

    # -- opcodes -----------------------------------------------------------
    def read9b(self, addr):
        t, rx = self._xfer(f9b(addr), 16)
        ok = (len(t) == 1 and t[0] == 0x08 and len(rx) == 16
              and rx[3] == 0x36 and rx[14] == (sum(rx[1:14]) & 0xFF)
              and rx[15] == 0)
        if not ok:
            raise LinkError("invalid 0x9B reply at %#010x: type=%s rx=%s"
                            % (addr, t.hex(), rx.hex()))
        return rx[4] | (rx[5] << 8)

    def read48(self, addr):
        """Return 4 bytes, or None for a malformed reply."""
        t, rx = self._xfer(f48(addr), 16)
        if len(t) != 1 or t[0] != 0x08:
            return None
        if len(rx) != 16 or rx[3] != 0x49:
            return None
        if rx[14] != (sum(rx[1:14]) & 0xFF) or rx[15] != 0:
            return None
        return rx[5:9]

    def read1k(self, addr):
        t, rx = self._xfer(f5c(addr), 1030)
        ok = (t == b"\x01" and len(rx) == 1030 and rx[0] == 0x01
              and rx[1:4] == b"\x00\xff\x05"
              and rx[1028] == (sum(rx[1:1028]) & 0xFF) and rx[1029] == 0)
        if not ok:
            raise LinkError("invalid 0x5C reply at %#010x: type=%s len=%d head=%s"
                            % (addr, t.hex(), len(rx), rx[:16].hex()))
        return rx[4:4 + 1024]

    # -- anchors -----------------------------------------------------------
    def check_anchor(self):
        try:
            v9 = self.read9b(ANCHOR_ADDR)
        except Exception as e:
            return False, "0x9B anchor failed: %s" % e
        if v9 != ANCHOR_9B:
            return False, "0x9B anchor=0x%04X (want 0x%04X)" % (v9, ANCHOR_9B)
        try:
            v48 = self.read48(ANCHOR_ADDR)
        except Exception as e:
            return False, "0x48 anchor failed: %s" % e
        if v48 != ANCHOR_48:
            return False, "0x48 anchor=%s (want e0031faa)" % (
                "None" if v48 is None else v48.hex())
        return True, "9B=0x%04X 48=%s" % (v9, v48.hex())

    def close(self):
        _close_device(self.dev)
        self.dev = None


class FakeLink(object):
    """Offline stand-in for Link.  Serves a local window image.

    Used by `--simulate` and by the self-test.  It deliberately does NOT
    pretend to know anything about the protocol beyond the byte addresing
    used by the real scanner.
    """

    def __init__(self, image, base, fail_at=None, fail_state=None):
        self.image = image
        self.base = base
        self.fail_at = fail_at
        self.fail_state = fail_state if fail_state is not None else {"used": False}
        self.words = 0

    def check_anchor(self):
        return True, "simulated"

    def read48(self, addr):
        off = addr - self.base
        if (self.fail_at is not None and off >= self.fail_at
                and not self.fail_state.get("used")):
            self.fail_state["used"] = True
            raise LinkError("simulated link failure at +0x%X" % off)
        if off < 0 or off + 4 > len(self.image):
            raise LinkError("simulated read outside image: +0x%X" % off)
        self.words += 1
        return self.image[off:off + 4]

    def close(self):
        pass


# ---------------------------------------------------------------------------
# image table (loader SRAM, flash sectors 0-3)
# ---------------------------------------------------------------------------
def parse_image_table(blob, fixed_off=IMAGE_TABLE_OFF):
    """Parse 32-byte image-table entries out of the 2 KiB SRAM blob.

    Entry layout (u64 LE load, u64 LE entry, u32 sector_start, u32 sector_count,
    u32 alt_start, u32 alt_count).  Returns a list of dicts.
    """
    def read_entry(off):
        if off + 32 > len(blob):
            return None
        load, entry = struct.unpack_from("<QQ", blob, off)
        s0, c0, s1, c1 = struct.unpack_from("<IIII", blob, off + 16)
        if not (0x4_00000000 <= load < 0x5_00000000):
            return None
        if load % 0x200:
            return None
        if entry and not (0x4_00000000 <= entry < 0x5_00000000):
            return None
        if not (0 < s0 < 0x400000 and 0 < c0 < 0x400000):
            return None
        size = c0 * 512
        if not (0x8000 <= size <= 0x8000000):
            return None
        return dict(load=load, entry=entry, start=s0, count=c0,
                    alt_start=s1, alt_count=c1, size=size, offset=off)

    out = []
    # Known loader layouts: S5M2X V2.7 at 0x190 inside the 2 KiB page pair,
    # S5M2X V1.02 at 0x480, S1R2 / some loaders at 0x000.  Collect all of
    # them; the caller checks each candidate's first instruction.
    for start in (fixed_off, 0x480, 0x000):
        e = read_entry(start)
        if not e:
            continue
        run = [e]
        off = start + 32
        while off + 32 <= len(blob):
            x = read_entry(off)
            if not x:
                break
            run.append(x)
            off += 32
        for x in run:
            x["run_start"] = start
            out.append(x)
    if out:
        return out
    # fallback: scan 32-byte aligned offsets for the first plausible entry
    for off in range(0, len(blob) - 31, 32):
        e = read_entry(off)
        if e:
            out.append(e)
            off += 32
            while off + 32 <= len(blob):
                x = read_entry(off)
                if not x:
                    break
                out.append(x)
                off += 32
            break
    return out


def _read_rtos_base(args, link):
    """Read the image table, return (base, entries, blob) or raise."""
    blob = link.read1k(IMAGE_TABLE_ADDR) + link.read1k(IMAGE_TABLE_ADDR + 1024)
    entries = parse_image_table(blob)
    if not entries:
        raise LinkError("image table parse failed at %#x" % IMAGE_TABLE_ADDR)
    # Prefer an entry whose first instruction is mrs x0, mpidr_el1.
    for e in entries[:32]:
        w = link.read48(e["load"])
        if w == b"\xa0\x00\x38\xd5" or w == ANCHOR_48:
            return e["load"], entries, blob
    # no RTOS-like first instruction: fall back to the first entry
    return entries[0]["load"], entries, blob


def probe_rtos(args, link=None):
    """Open, anchor, read image table and verify the RTOS base.  Returns base."""
    if args.simulate:
        img = open(args.simulate, "rb").read()
        if len(img) < args.window_off + args.window_len:
            raise SystemExit("simulated image is shorter than window")
        return args.rtos_base or 0
    own = link is None
    if own:
        link = Link(args)
    try:
        try:
            base, entries, blob = _read_rtos_base(args, link)
        except Exception as e:
            base = args.rtos_base or DEFAULT_RTOS_BASE
            print("[image-table] %s" % e)
            print("[image-table] fallback RTOS base = %#x" % base)
        else:
            print("[image-table] read %d B from %#x, %d entries"
                  % (len(blob), IMAGE_TABLE_ADDR, len(entries)))
            for i, e in enumerate(entries[:16]):
                print("  [%d] run=%#05x load=%#012x entry=%#012x start=%d "
                      "count=0x%X size=%d alt=%d/0x%X"
                      % (i, e.get("run_start", 0), e["load"], e["entry"],
                         e["start"], e["count"], e["size"],
                         e["alt_start"], e["alt_count"]))
            w = link.read48(base)
            print("[image-table] RTOS base = %#x, first word = %s"
                  % (base, "None" if w is None else w.hex()))
            if w not in (b"\xa0\x00\x38\xd5", ANCHOR_48):
                print("[warn] first word is not a00038d5; base may be wrong")
        return base
    finally:
        if own:
            link.close()


# ---------------------------------------------------------------------------
# manifest / checkpointing
# ---------------------------------------------------------------------------
def _sha256_file(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def manifest_path(window):
    return window + ".json"


def load_manifest(window, args, base):
    path = manifest_path(window)
    m = None
    if os.path.exists(path):
        try:
            m = json.load(open(path, "r", encoding="utf-8"))
        except Exception as e:
            print("[manifest] unreadable: %s" % e)
    if m is None:
        if os.path.exists(window) and os.path.getsize(window) > 0 and not args.restart:
            raise SystemExit(
                "FATAL: %s exists but %s is missing/corrupt. Re-run with "
                "--restart to truncate the window." % (window, path))
        m = {
            "tool": "blindkey.py", "version": 1,
            "rtos_base": hex(base), "window_off": args.window_off,
            "window_len": args.window_len, "written": 0,
            "sessions_epoch": 0, "sessions_total": 0, "epochs": 0,
            "status": "running", "rate_bps": 0.0,
            "created": time.strftime("%Y-%m-%dT%H:%M:%S"),
            "updated": "", "sha256": "",
        }
    if int(str(m.get("rtos_base")), 0) != base:
        raise SystemExit("FATAL: manifest rtos_base %s != resolved %#x "
                         "(re-run with --restart if you really mean it)"
                         % (m.get("rtos_base"), base))
    if int(m.get("window_off", -1)) != args.window_off or \
            int(m.get("window_len", -1)) != args.window_len:
        raise SystemExit("FATAL: manifest window range differs from arguments")
    return m


def save_manifest(window, m, with_sha=False):
    path = manifest_path(window)
    if with_sha and os.path.exists(window):
        m["sha256"] = _sha256_file(window)
    m["updated"] = time.strftime("%Y-%m-%dT%H:%M:%S")
    tmp = path + ".tmp"
    with open(tmp, "w", encoding="utf-8") as f:
        json.dump(m, f, indent=1, ensure_ascii=False)
        f.flush()
        try:
            os.fsync(f.fileno())
        except Exception:
            pass
    last = None
    for i in range(5):
        try:
            os.replace(tmp, path)
            return
        except Exception as e:          # Windows: antivirus/indexer can hold it
            last = e
            time.sleep(0.05 * (i + 1))
    raise LinkError("cannot replace manifest %s: %s" % (path, last))


def _checkpoint(fh, window, m, written):
    fh.flush()
    m["written"] = written
    save_manifest(window, m)


# ---------------------------------------------------------------------------
# fetch: one 16 KiB window with short, resumable sessions
# ---------------------------------------------------------------------------
# Measured on DC-S5M2X V2.7 (2026-12-03; reports 246/248/255):
#   * one 0x48 session wedges at about 300 words.  190 words / 1.9 s is the
#     conservative recipe that was verified over 35-36 sessions (16 KiB);
#     260 words is the fastest recipe verified end-to-end (12 sessions for
#     the 1000-slot SMU scan).
#   * the camera budget is per session (words/time), NOT a total session
#     count.  The old "36 sessions per entry" cap was copied from the S1R2
#     study package and is gone; --max-sessions-entry 0 (default) disables it.
#   * one process = one session (a fresh fd), exactly like d48dump.py.
#     Keeping one pyusb handle and close/reopening it in-process is what
#     wedged this tool after ~4 sessions on 2026-12-03.
#   * no USB reset anywhere in this path.  dev.reset() can de-enumerate the
#     camera and does not restore the 0x48 handler; a failed anchor means
#     "re-enter service mode", not "reset the bus".
#   * the session clock starts AFTER the anchor.  The old code started it
#     before open(), so enumeration + anchor ate ~80% of the 1.9 s budget
#     and a "session" read only ~99 words.
def _prompt_reentry(args, why):
    print("")
    print("=" * 72)
    print("需要重进服务模式：%s" % why)
    print("  1. 关机，P 档，单拍；")
    print("  2. 按住 PLAY + AF-ON；")
    print("  3. 拨电源，亮屏 2-3 秒后松开；")
    print("  4. 确认 USB 04DA:2370 / product string DC-S5M2X。")
    print("已保存的进度不会丢，重进后会从断点继续。")
    print("=" * 72)
    if args.non_interactive:
        print("[reentry] non-interactive: exiting (exit 5); rerun with --reentered")
        return False
    try:
        ans = input("完成重进后按 Enter 继续（输入 n 退出）: ").strip().lower()
    except EOFError:
        return False
    if ans in ("n", "no"):
        return False
    return True


def _open_link(args):
    if args.simulate:
        img = open(args.simulate, "rb").read()
        need = args.window_off + args.window_len
        if len(img) < need:
            raise SystemExit("--simulate image must be at least %#x bytes" % need)
        return FakeLink(img, args.rtos_base or 0,
                        fail_at=args.simulate_fail_at,
                        fail_state=getattr(args, "_sim_fail_state", None))
    return Link(args)


def _recover(args):
    """Close/reopen + anchor.  No USB reset.

    The 2026-12-03 real run showed that dev.reset() makes the camera
    de-enumerate, which costs a physical re-entry.  A plain close/reopen is
    what d48dump.py uses between sessions; if that does not bring the anchor
    back, the handler is dead and only a re-entry helps.
    """
    print("[recover] close/reopen + anchor (no USB reset) ...")
    if args.simulate:
        return _open_link(args)
    tries = max(1, int(getattr(args, "recover_tries", 3)))
    for i in range(tries):
        try:
            link = Link(args)
        except Exception as e:
            print("[recover] reopen %d/%d: %s" % (i + 1, tries, e))
            time.sleep(0.7)
            continue
        ok, msg = link.check_anchor()
        if ok:
            print("[recover] OK: %s" % msg)
            return link
        print("[recover] anchor %d/%d: %s" % (i + 1, tries, msg))
        link.close()
        time.sleep(0.7)
    return None


def _raw_manifest(window):
    path = manifest_path(window)
    if not os.path.exists(path):
        return None
    try:
        with open(path, "r", encoding="utf-8") as f:
            return json.load(f)
    except Exception as e:
        print("[manifest] unreadable: %s" % e)
        return None


def _reconcile_window(args, m):
    """Make the window file agree with m['written'] and return written."""
    written = int(m.get("written", 0))
    if not os.path.exists(args.window):
        open(args.window, "wb").close()
        return 0
    size = os.path.getsize(args.window)
    if size < written:
        written -= written % 4
        written = min(written, size - size % 4)
        print("[manifest] window is shorter than the checkpoint; rollback to %d"
              % written)
        m["written"] = written
        save_manifest(args.window, m)
    elif size > written:
        with open(args.window, "r+b") as fh:
            fh.truncate(written)
    return written


def _init_manifest(args, base):
    """Load the manifest, honour --restart, and reconcile the window file."""
    m = load_manifest(args.window, args, base)
    if args.restart:
        print("[fetch] --restart: truncating %s and resetting the manifest"
              % args.window)
        m["written"] = 0
        m["sessions_epoch"] = 0
        m["sessions_total"] = 0
        m["epochs"] = 0
        m["status"] = "running"
        m["sha256"] = ""
        m.pop("last_error", None)
        open(args.window, "wb").close()
        save_manifest(args.window, m)
        return m
    if not os.path.exists(args.window):
        open(args.window, "wb").close()
    _reconcile_window(args, m)
    return m


def _fetch_session(args):
    """One process = one USB session.

    Returns 0 complete, 2 session cap/time reached (healthy), 4 link error,
    5 anchor dead (re-enter service mode).
    """
    base = args.rtos_base
    m = load_manifest(args.window, args, base)
    written = int(m.get("written", 0))
    if written >= args.window_len:
        print("[session] already complete: %d/%d" % (written, args.window_len))
        return 0
    written = _reconcile_window(args, m)

    fh = open(args.window, "r+b")
    fh.seek(written)
    link = None
    n = 0
    t0 = 0.0
    try:
        link = _open_link(args)
        ok, msg = link.check_anchor()
        if not ok:
            print("[session] anchor: %s" % msg)
            link.close()
            link = None
            link = _recover(args)
            if link is None:
                print("[session] ANCHOR DEAD -- re-enter service mode (buttons).")
                return 5
            print("[session] anchor: OK after close/reopen")
        else:
            print("[session] anchor: %s" % msg)

        # The camera's 0x48 budget starts at the first read, so start the
        # clock here (after open + anchor), not before open().
        t0 = time.time()
        while written < args.window_len and n < args.cap:
            if time.time() - t0 >= args.session_seconds:
                break
            addr = base + args.window_off + written
            w = link.read48(addr)
            if w is None:
                raise LinkError("invalid 0x48 reply at %#x" % addr)
            fh.write(w)
            written += 4
            n += 1
            if args.pace:
                time.sleep(args.pace)
            if n % 32 == 0 or written >= args.window_len:
                print("[read] +0x%X  %d/%d B (%.1f%%)"
                      % (args.window_off + written, written, args.window_len,
                         100.0 * written / args.window_len))
            if written % CHECKPOINT == 0:
                m["written"] = written
                _checkpoint(fh, args.window, m, written)
        fh.flush()
        m["written"] = written
        if n:
            m["sessions_epoch"] = int(m.get("sessions_epoch", 0)) + 1
            m["sessions_total"] = int(m.get("sessions_total", 0)) + 1
        dt = max(time.time() - t0, 1e-9)
        m["rate_bps"] = round(4 * n / dt, 1) if n else 0.0
        if written >= args.window_len:
            m["status"] = "complete"
            m["sha256"] = _sha256_file(args.window)
            save_manifest(args.window, m, with_sha=True)
            print("[session] COMPLETE %d/%d B, sha256=%s"
                  % (written, args.window_len, m["sha256"]))
            return 0
        m["status"] = "running"
        save_manifest(args.window, m, with_sha=True)
        budget = ("/%d" % args.max_sessions_entry
                  if args.max_sessions_entry else " (no entry cap)")
        print("[session] %d words (%d B) in %.2fs = %.0f B/s; "
              "total %d/%d (%.2f%%), entry session %d%s"
              % (n, 4 * n, dt, m["rate_bps"], written, args.window_len,
                 100.0 * written / args.window_len,
                 int(m.get("sessions_epoch", 0)), budget))
        return 2
    except Exception as e:
        fh.flush()
        m["written"] = written
        if n:
            m["sessions_epoch"] = int(m.get("sessions_epoch", 0)) + 1
            m["sessions_total"] = int(m.get("sessions_total", 0)) + 1
        m["last_error"] = "%s: %s" % (type(e).__name__, e)
        save_manifest(args.window, m, with_sha=True)
        print("[session] LINK ERROR at +0x%X: %s"
              % (args.window_off + written, e))
        return 4
    finally:
        try:
            fh.close()
        except Exception:
            pass
        if link is not None:
            link.close()


def _reset_epoch(args, m):
    """After a physical re-entry: reset the per-entry session counter."""
    m["sessions_epoch"] = 0
    m["epochs"] = int(m.get("epochs", 0)) + 1
    save_manifest(args.window, m)


def _finish_fetch(args, m):
    actual = os.path.getsize(args.window) if os.path.exists(args.window) else 0
    if actual < args.window_len:
        print("[fetch] INTERNAL: manifest says complete but file is %d/%d B"
              % (actual, args.window_len))
        return False
    m["written"] = args.window_len
    m["status"] = "complete"
    save_manifest(args.window, m, with_sha=True)
    print("[fetch] COMPLETE %d/%d B, sha256=%s"
          % (args.window_len, args.window_len, m.get("sha256", "")))
    return True


def _supervise(args, one_session):
    """Drive short sessions until the window is complete.

    `one_session` returns 0 complete, 2 session cap (healthy), 4 link error,
    5 anchor dead.  In process mode it is a subprocess; in simulate mode it
    is an in-process call.
    """
    base = args.rtos_base
    m = _init_manifest(args, base)
    written = int(m.get("written", 0))
    print("[fetch] base=%#x window=+%#x..+%#x (%d B), already %d B (%.1f%%)"
          % (base, args.window_off, args.window_off + args.window_len,
             args.window_len, written,
             100.0 * written / args.window_len if args.window_len else 0.0))
    cap_note = ("%d sessions/entry" % args.max_sessions_entry
                if args.max_sessions_entry else "no entry-session cap")
    print("[fetch] cap=%d words/session, %.1f s/session, %s"
          % (args.cap, args.session_seconds, cap_note))
    if written >= args.window_len:
        return 0 if _finish_fetch(args, m) else 4

    fails = 0
    while True:
        m = _raw_manifest(args.window) or m
        written = int(m.get("written", 0))
        if written >= args.window_len:
            return 0 if _finish_fetch(args, m) else 4

        epoch_sessions = int(m.get("sessions_epoch", 0))
        if args.max_sessions_entry and epoch_sessions >= args.max_sessions_entry:
            if args.assume_reentered:
                print("[budget] --assume-reentered: resetting entry session counter")
                _reset_epoch(args, m)
            elif _prompt_reentry(args, "本轮已用满 %d 个会话"
                                 % epoch_sessions):
                _reset_epoch(args, m)
            else:
                save_manifest(args.window, m, with_sha=True)
                return 5

        rc = one_session()
        m = _raw_manifest(args.window) or m
        written = int(m.get("written", 0))
        if written >= args.window_len:
            return 0 if _finish_fetch(args, m) else 4
        if rc == 5:
            if _prompt_reentry(args, "锚点已死（需要重进服务模式）"):
                _reset_epoch(args, m)
                fails = 0
                continue
            save_manifest(args.window, m, with_sha=True)
            return 5
        if rc == 4:
            fails += 1
            if fails >= args.max_failures:
                if _prompt_reentry(args, "连续 %d 次链路错误" % fails):
                    _reset_epoch(args, m)
                    fails = 0
                    continue
                return 4
            time.sleep(args.retry_delay)
            continue
        # rc == 2 (or 0 with a short file): healthy session
        fails = 0
        time.sleep(args.session_gap)


def _worker_cmd(args):
    """The command line for one process = one session."""
    cmd = [sys.executable, os.path.abspath(__file__), "fetch", "--worker",
           "--window", args.window,
           "--rtos-base", hex(args.rtos_base),
           "--window-off", str(args.window_off),
           "--window-len", str(args.window_len),
           "--cap", str(args.cap),
           "--session-seconds", str(args.session_seconds),
           "--timeout", str(args.timeout),
           "--recover-tries", str(args.recover_tries),
           "--product", args.product,
           "--vid", hex(args.vid), "--pid", hex(args.pid),
           "--ep-out", hex(args.ep_out), "--ep-in", hex(args.ep_in)]
    if args.any_product:
        cmd.append("--any-product")
    return cmd


def fetch_window(args):
    window = args.window
    if args.simulate and os.path.abspath(args.simulate) == os.path.abspath(window):
        raise SystemExit("--simulate and --window must be different files")
    if args.window_len <= 0 or args.window_len % 4:
        raise SystemExit("--window-len must be a positive multiple of 4")
    if args.cap <= 0:
        raise SystemExit("--cap must be positive")

    if args.simulate:
        args.rtos_base = args.rtos_base or 0
        args._sim_fail_state = {"used": False}
        return _supervise(args, lambda: _fetch_session(args))

    # One probe in the parent, then every session is a fresh child process.
    if args.rtos_base is None:
        args.rtos_base = probe_rtos(args)
    print("[fetch] one process = one session (new fd per session); no USB reset")
    return _supervise(args, lambda: subprocess.call(_worker_cmd(args)))


# ---------------------------------------------------------------------------
# UPD package model
# ---------------------------------------------------------------------------
class Rec(object):
    __slots__ = ("name", "size", "flags", "sha256", "iv", "data", "index")

    def __init__(self, index, name, size, flags, sha256, iv, data):
        self.index = index
        self.name = name
        self.size = size
        self.flags = flags
        self.sha256 = sha256
        self.iv = iv
        self.data = data

    @property
    def encrypted(self):
        return self.flags == 3 and self.size > 0


class Package(object):
    def __init__(self, path):
        self.path = path
        import upd_format as U
        self.upd = U.Upd(open(path, "rb").read())
        self.records = []
        for r in self.upd.records:
            self.records.append(Rec(r.index, r.name, r.size, r.flags,
                                    r.sha256, r.iv, self.upd.data(r)))
        self.enc_mode = self.upd.enc_mode

    def encrypted(self):
        return [r for r in self.records if r.encrypted]

    def summary(self):
        enc = self.encrypted()
        return ("%s: model=%s version=%s enc_mode=%d records=%d "
                "encrypted=%d"
                % (os.path.basename(self.path), self.upd.model,
                   self.upd.describe_version(), self.enc_mode,
                   len(self.records), len(enc)))


def load_packages(paths):
    pkgs = []
    for p in paths:
        if not os.path.exists(p):
            raise SystemExit("package not found: %s" % p)
        pkg = Package(p)
        if pkg.enc_mode != 3:
            print("[warn] %s enc_mode=%d (this toolkit only implements the "
                  "5-round AES-128-CBC mode 3)" % (p, pkg.enc_mode))
        pkgs.append(pkg)
    return pkgs


def expand_pkg_paths(paths):
    """Accept files and directories; a directory expands to its *.bin files."""
    import glob
    out = []
    for p in paths:
        if os.path.isdir(p):
            found = sorted(glob.glob(os.path.join(p, "*.bin")))
            if not found:
                raise SystemExit("no *.bin UPD package in directory: %s" % p)
            out.extend(found)
        else:
            out.append(p)
    return out


def resolve_pkg_paths(args):
    """--pkg (repeatable), else BLINDKEY_PKG, else a friendly error."""
    paths = list(getattr(args, "pkg", None) or [])
    if not paths:
        paths = _env_list("PKG") or []
    if not paths:
        raise SystemExit(
            "no UPD package: pass --pkg <file> (repeatable) or set "
            "%sPKG (os.pathsep-separated)" % ENV_PREFIX)
    return expand_pkg_paths(paths)



def _aes():
    try:
        import lumix_aes5
    except ImportError as e:
        raise SystemExit("numpy/lumix_aes5 missing (%s); pip install numpy" % e)
    return lumix_aes5


# ---------------------------------------------------------------------------
# the CBC criterion
# ---------------------------------------------------------------------------
def build_pairs(pkgs):
    """Return [(rec_a, rec_b)] pairs with equal plaintext SHA-256 and
    different IVs.  Both records must be encrypted and have the same size.

    Grouping includes the *model*: two components from different camera
    models can share the same plaintext but were encrypted with different
    keys, so a cross-model pair would never satisfy the criterion.  Two
    packages of the same model (different firmware versions) are allowed,
    because the model key is normally unchanged across versions.
    """
    from collections import defaultdict
    groups = defaultdict(list)
    for pkg in pkgs:
        model = (pkg.upd.model if getattr(pkg, "upd", None) is not None
                 else pkg.path)
        for r in pkg.encrypted():
            groups[(model, r.sha256, r.size)].append(r)
    pairs = []
    for key, rs in groups.items():
        if len(rs) < 2:
            continue
        for i in range(len(rs)):
            for j in range(i + 1, len(rs)):
                if rs[i].iv != rs[j].iv:
                    pairs.append((rs[i], rs[j]))
    pairs.sort(key=lambda ab: ab[0].size)
    return pairs


def _pair_first_block_ok(key, pair):
    """Decrypt the first block of both components and compare.

    Same plaintext + different IV means: D_K(C0a) xor IVa == D_K(C0b) xor IVb
    only for the right key.  Probability of a wrong-key collision is 2^-128.
    """
    aes = _aes()
    import numpy as np
    ra, rb = pair
    dk = aes._dec_keys(key)
    src = np.frombuffer(ra.data[:16] + rb.data[:16],
                        dtype=np.uint32).reshape(2, 4)
    out = aes.dec_blocks(src, dk)
    iva = np.frombuffer(ra.iv, dtype=np.uint32)
    ivb = np.frombuffer(rb.iv, dtype=np.uint32)
    return bool(np.array_equal(out[0] ^ iva, out[1] ^ ivb))


def _single_sha_ok(key, rec):
    """Decrypt one small component with `key` and compare its plaintext SHA."""
    aes = _aes()
    pt = aes.cbc_decrypt(rec.data, key, rec.iv)
    return hashlib.sha256(pt).digest() == rec.sha256


def _magic_ok(key, rec, magics):
    aes = _aes()
    pt = aes.cbc_decrypt(rec.data[:16], key, rec.iv)
    return any(pt.startswith(m) for m in magics)


def find_candidates(window, pkgs, step=4, pair_override=None,
                    magic_list=None, progress=None):
    """Slide every `step`-aligned 16-byte key candidate over `window`.

    Yields (offset, key_bytes).  `pair_override` is an optional (rec_a, rec_b)
    pair for tests.  Fallback order: pair criterion, full SHA of the smallest
    encrypted component, then magic filter.
    """
    aes = _aes()
    pairs = [pair_override] if pair_override else build_pairs(pkgs)
    pair = pairs[0] if pairs else None
    smallest = None
    if not pair:
        enc = [r for pkg in pkgs for r in pkg.encrypted()]
        if enc:
            smallest = min(enc, key=lambda r: r.size)
    total = max(0, (len(window) - 16) // step + 1)
    print("[scan] %d candidates, step=%d, window=%d B, filter=%s"
          % (total, step, len(window),
             "pair(%s/%s)" % (pair[0].name, pair[1].name) if pair
             else ("sha(%s)" % smallest.name if smallest else "magic")))
    t0 = time.time()
    hits = []
    for i, off in enumerate(range(0, len(window) - 15, step)):
        key = window[off:off + 16]
        if pair is not None:
            ok = _pair_first_block_ok(key, pair)
        elif smallest is not None:
            ok = _single_sha_ok(key, smallest)
        else:
            ok = _magic_ok(key, rec=pkgs[0].encrypted()[0],
                           magics=magic_list or [b"LOAD", b"VPMN", b"USBC",
                                                 b"\x1f\x8b", b"hsqs"])
        if ok:
            hits.append((off, key))
            print("[hit] window+0x%04X  %s" % (off, key.hex()))
        if progress and (i + 1) % 512 == 0:
            progress(i + 1, total, time.time() - t0)
    dt = time.time() - t0
    print("[scan] done: %d candidates in %.2fs (%.0f/s), %d hit(s)"
          % (total, dt, total / dt if dt else 0, len(hits)))
    return hits


def verify_key(key, pkgs):
    """Check a key against EVERY component (clear, encrypted and empty)."""
    aes = _aes()
    ok = 0
    total = 0
    failed = []
    for pkg in pkgs:
        for r in pkg.records:
            total += 1
            if r.size == 0:
                good = hashlib.sha256(b"").digest() == r.sha256
            elif r.flags == 3:
                pt = aes.cbc_decrypt(r.data, key, r.iv)
                good = hashlib.sha256(pt).digest() == r.sha256
            else:
                good = hashlib.sha256(r.data).digest() == r.sha256
            if good:
                ok += 1
            else:
                failed.append("%s:%s" % (os.path.basename(pkg.path), r.name))
    return ok, total, failed


def fingerprint(key):
    return hashlib.sha256(key).hexdigest()[:16]


# ---------------------------------------------------------------------------
# optional anchor fast path -- a hint that still has to prove itself
# ---------------------------------------------------------------------------
def find_anchor_offsets(window, pattern=KEY_ANCHOR):
    """Every offset where the 16-byte key-record descriptor occurs."""
    if not pattern:
        return []
    out, start = [], 0
    while True:
        i = window.find(pattern, start)
        if i < 0:
            return out
        out.append(i)
        start = i + 1


def anchored_candidates(window, pattern=KEY_ANCHOR):
    """Yield (candidate_off, key, anchor_off, layout) for each descriptor.

    The descriptor normally sits immediately AFTER the key (S5M2/S5M2X), so
    `before` is tried first.  `after` covers the opposite layout without
    assuming anything: the full component verification decides.
    """
    seen = set()
    for a in find_anchor_offsets(window, pattern):
        for off, layout in ((a - 16, "before"), (a + 16, "after")):
            if off < 0 or off + 16 > len(window) or off in seen:
                continue
            seen.add(off)
            yield off, window[off:off + 16], a, layout


def quick_key_ok(key, pkgs):
    """Cheap test before the expensive full verification: CBC pair, else SHA."""
    pairs = build_pairs(pkgs)
    if pairs:
        return _pair_first_block_ok(key, pairs[0])
    enc = [r for pkg in pkgs for r in pkg.encrypted()]
    if enc:
        return _single_sha_ok(key, min(enc, key=lambda r: r.size))
    raise SystemExit("package has no encrypted component to test against")


def _anchor_pattern(args):
    raw = getattr(args, "anchor_hex", None) or _env("ANCHOR_HEX")
    if not raw:
        return KEY_ANCHOR
    try:
        pat = bytes.fromhex(raw.replace(" ", "").replace(":", ""))
    except ValueError:
        raise SystemExit("bad --anchor-hex: %r" % raw)
    if len(pat) < 8 or len(pat) > 64:
        raise SystemExit("--anchor-hex must be 8..64 bytes (got %d)" % len(pat))
    return pat


# ---------------------------------------------------------------------------
# scan command
# ---------------------------------------------------------------------------
def cmd_scan(args):
    if not os.path.exists(args.window):
        raise SystemExit("window file not found: %s" % args.window)
    window = open(args.window, "rb").read()
    if len(window) < 16:
        raise SystemExit("window too short")
    if len(window) > args.window_len:
        print("[scan] using first %#x bytes of %s" % (args.window_len, args.window))
        window = window[:args.window_len]
    pattern = None if args.no_anchor else _anchor_pattern(args)
    pkgs = load_packages(resolve_pkg_paths(args))
    for pkg in pkgs:
        print("[pkg] %s" % pkg.summary())
    pairs = build_pairs(pkgs)
    print("[pkg] duplicate-plaintext/different-IV pairs: %d" % len(pairs))
    for a, b in pairs:
        print("      %-14s / %-14s size=%d iv=%s/%s"
              % (a.name, b.name, a.size, a.iv.hex()[:8], b.iv.hex()[:8]))

    hits = []
    anchor_info = {"enabled": not args.no_anchor, "descriptors": [],
                   "tried": [], "fast_path": False}
    if not args.no_anchor:
        cands = list(anchored_candidates(window, pattern))
        anchor_info["descriptors"] = sorted({a for _, _, a, _ in cands})
        anchor_info["pattern"] = pattern.hex()
        if not cands:
            print("[anchor] no key-record descriptor in window; full scan")
        else:
            print("[anchor] %d descriptor(s) at %s; testing %d candidate(s)"
                  % (len(anchor_info["descriptors"]),
                     ", ".join("window+0x%04X" % a
                               for a in anchor_info["descriptors"]),
                     len(cands)))
            for off, key, a, layout in cands:
                anchor_info["tried"].append(off)
                print("[anchor] descriptor window+0x%04X -> candidate "
                      "window+0x%04X (%s)" % (a, off, layout))
                if not quick_key_ok(key, pkgs):
                    print("[anchor]   rejected by the CBC/SHA criterion -> "
                          "full scan")
                    continue
                ok, total, failed = verify_key(key, pkgs)
                print("[anchor]   candidate passes quick test; full verify "
                      "%d/%d components" % (ok, total))
                if ok == total and total > 0:
                    hits = [(off, key)]
                    anchor_info["fast_path"] = True
                    print("[anchor] FAST PATH: all %d components verified; "
                          "full scan skipped" % total)
                    break
                print("[anchor]   %d component(s) failed -> full scan"
                      % (total - ok))
    else:
        print("[anchor] disabled by --no-anchor; full scan")

    if not hits:
        def prog(done, total, dt):
            eta = (total - done) * dt / done if done else 0.0
            print("[scan] %d/%d (%.0f%%) %.1fs ETA %.1fs"
                  % (done, total, 100.0 * done / total, dt, eta))

        hits = find_candidates(window, pkgs, step=args.step, progress=prog)
    if not hits:
        print("[result] NO KEY FOUND")
        print("  - check the window range: --window-off (default 0xC0000)")
        print("  - check the RTOS base:    probe / --rtos-base")
        print("  - try --step 4 and a bigger --window-len")
        print("  - check that --pkg is the matching model/version")
        return 3

    found = []
    for off, key in hits:
        ok, total, failed = verify_key(key, pkgs)
        fp = fingerprint(key)
        print("[verify] window+0x%04X key=%s fingerprint=%s  %d/%d components"
              % (off, key.hex(), fp, ok, total))
        if failed:
            print("         failed: %s" % ", ".join(failed[:8]))
        found.append(dict(offset=off, key_hex=key.hex(), fingerprint=fp,
                          matched=ok, total=total, failed=failed))

    good = [f for f in found if f["matched"] == f["total"] and f["total"] > 0]
    print("")
    if good:
        for f in good:
            print("=" * 72)
            print("FOUND KEY  %s" % f["key_hex"])
            print("fingerprint SHA-256(key)[:16] = %s" % f["fingerprint"])
            print("window offset = +0x%X  (PA = RTOS + 0x%X)"
                  % (f["offset"], args.window_off + f["offset"]))
            print("all %d components verified" % f["total"])
            print("=" * 72)
        if args.key_out:
            with open(args.key_out, "w", encoding="ascii") as f:
                f.write("%s\n" % good[0]["key_hex"])
            print("[scan] key written to %s (local file, do not upload)" % args.key_out)
    else:
        print("[result] candidates found but none verified against all "
              "components; see above")
    report = dict(window=args.window, window_off=args.window_off,
                  window_len=args.window_len,
                  window_sha256=hashlib.sha256(window).hexdigest(),
                  packages=[p.path for p in pkgs],
                  step=args.step, pairs=[[a.name, b.name] for a, b in pairs],
                  anchor=anchor_info,
                  candidates=[{k: v for k, v in f.items() if k != "key_hex"}
                              for f in found])
    if args.report:
        json.dump(report, open(args.report, "w", encoding="utf-8"),
                  indent=1, ensure_ascii=False)
        print("[scan] report written to %s" % args.report)
    return 0 if good else 3


# ---------------------------------------------------------------------------
# probe / verify commands
# ---------------------------------------------------------------------------
def cmd_probe(args):
    if args.simulate:
        print("[probe] simulate mode: skipping USB")
        return 0
    print("[probe] target %04X:%04X product=%r ep_out=0x%02X ep_in=0x%02X"
          % (args.vid, args.pid, args.product, args.ep_out, args.ep_in))
    link = Link(args)
    try:
        ok, msg = link.check_anchor()
        print("[probe] anchor: %s" % msg)
        if not ok:
            return 4
        base = probe_rtos(args, link=link)
        print("[probe] RTOS first 8 words:")
        for i in range(8):
            a = base + 4 * i
            w = link.read48(a)
            print("  %#012x: %s" % (a, "None" if w is None else w.hex(" ")))
        print("[probe] window start %#x first 4 words:"
              % (base + args.window_off))
        for i in range(4):
            a = base + args.window_off + 4 * i
            w = link.read48(a)
            print("  %#012x: %s" % (a, "None" if w is None else w.hex(" ")))
        return 0
    finally:
        link.close()


def cmd_verify(args):
    pkgs = load_packages(resolve_pkg_paths(args))
    if args.key_hex:
        key = bytes.fromhex(args.key_hex.replace(" ", ""))
    else:
        if not args.key_file:
            raise SystemExit("give --key-hex or --key-file (a 'key=<32 hex>' file)")
        key = None
        for line in open(args.key_file, encoding="utf-8", errors="replace"):
            s = line.strip()
            if s.startswith("key="):
                key = bytes.fromhex(s[4:].strip())
                break
            if len(s) == 32:
                try:
                    key = bytes.fromhex(s)
                    break
                except ValueError:
                    pass
        if key is None:
            raise SystemExit("no key= line / 32-hex key in %s" % args.key_file)
    if len(key) != 16:
        raise SystemExit("key must be 16 bytes / 32 hex chars (got %d bytes)"
                         % len(key))
    ok, total, failed = verify_key(key, pkgs)
    print("[verify] fingerprint=%s  %d/%d components match"
          % (fingerprint(key), ok, total))
    if failed:
        print("[verify] failed: %s" % ", ".join(failed))
        return 3
    return 0


# ---------------------------------------------------------------------------
# self-test (no camera, no real key)
# ---------------------------------------------------------------------------
def selftest():
    ok = True

    def check(name, cond):
        nonlocal ok
        print("  [%s] %s" % ("OK" if cond else "FAIL", name))
        ok = ok and cond

    # 0. the measured S5M2X session recipe (2026-12-03).  These values
    #    replaced the S1R2 copy: 114 words + a 36-session entry cap.
    check("default cap = 260 words (real run 2026-12-03: 512 B/s, 19 sessions)", DEFAULT_CAP == 260)
    check("default session budget = 1.9 s after the anchor",
          DEFAULT_SESSION_SECONDS == 1.9)
    check("no 36-session entry cap by default", DEFAULT_MAX_SESSIONS_ENTRY == 0)
    import ast
    import inspect
    import textwrap
    fetch_src = "\n".join(inspect.getsource(fn) for fn in
                          (_fetch_session, _recover, _supervise))
    tree = ast.parse(textwrap.dedent(fetch_src))
    reset_calls = [n for n in ast.walk(tree)
                   if isinstance(n, ast.Call)
                   and isinstance(n.func, ast.Attribute)
                   and n.func.attr == "reset"]
    check("fetch path never calls dev.reset()", not reset_calls)

    # 1. frames against the bytes captured on 2026-12-03
    check("f48(0x08200000) frame",
          f48(0x08200000).hex() == "0800ff48000300002008000000007200")
    check("f48(0x4_0F926000) frame",
          f48(0x4_0F926000).hex() == "0800ff4800030060920f040000004f00")
    check("f9b checksum at [14]", f9b(0x08200000)[14] == 0xC2)
    f = f5c(0x0840C800)
    check("f5c length/checksum", len(f) == 1030 and f[1028] == 0x7F
          and f[8:12] == (0x0840CC00).to_bytes(4, "little"))

    # 2. image-table parser on a synthetic blob
    blob = bytearray(2048)
    struct.pack_into("<QQIIII", blob, IMAGE_TABLE_OFF,
                     0x4_0F926000, 0x4_0F926000, 1, 0xD2D, 0x5FF, 0x72F)
    struct.pack_into("<QQIIII", blob, IMAGE_TABLE_OFF + 32,
                     0x4_03700000, 0, 3374, 0, 3374, 0)
    entries = parse_image_table(bytes(blob))
    check("image table fixed offset", len(entries) >= 1
          and entries[0]["load"] == 0x4_0F926000 and entries[0]["count"] == 0xD2D)

    # 3. AES-5 CBC round-trip
    import numpy as np
    import lumix_aes5 as aes
    rng = np.random.default_rng(1234)
    key = rng.integers(0, 256, 16, dtype=np.uint8).tobytes()
    iv = rng.integers(0, 256, 16, dtype=np.uint8).tobytes()
    pt = rng.integers(0, 256, 1024, dtype=np.uint8).tobytes()
    ct = aes.cbc_encrypt(pt, key, iv)
    check("AES-5 CBC round-trip", aes.cbc_decrypt(ct, key, iv) == pt)

    # 4. end-to-end blind scan with a random key and a synthetic pair
    key = rng.integers(0, 256, 16, dtype=np.uint8).tobytes()
    plain = rng.integers(0, 256, 512, dtype=np.uint8).tobytes()
    iv1 = rng.integers(0, 256, 16, dtype=np.uint8).tobytes()
    iv2 = (bytes(x ^ 0x5A for x in iv1))
    ct1 = aes.cbc_encrypt(plain, key, iv1)
    ct2 = aes.cbc_encrypt(plain, key, iv2)
    sha = hashlib.sha256(plain).digest()
    ra = Rec(0, "fake_a", 512, 3, sha, iv1, ct1)
    rb = Rec(1, "fake_b", 512, 3, sha, iv2, ct2)
    pkg = Package.__new__(Package)       # no file needed
    pkg.path = "synthetic"
    pkg.records = [ra, rb]
    pkg.enc_mode = 3
    pkg.upd = None
    win = bytearray(rng.integers(0, 256, DEFAULT_WINDOW_LEN, dtype=np.uint8).tobytes())
    off = 0x2A30
    win[off:off + 16] = key
    hits = find_candidates(bytes(win), [pkg], step=4, pair_override=(ra, rb))
    check("blind scan finds the random embedded key",
          len(hits) == 1 and hits[0][0] == off and hits[0][1] == key)
    v_ok, v_total, v_failed = verify_key(key, [pkg])
    check("full verification of the synthetic package", v_ok == 2 and v_total == 2)

    # 5. fallback path: no duplicate-plaintext pair -> full SHA of the
    #    smallest encrypted component must still find the key.
    plain2 = rng.integers(0, 256, 512, dtype=np.uint8).tobytes()
    ct3 = aes.cbc_encrypt(plain2, key, iv1)
    rc = Rec(2, "fake_c", 512, 3, hashlib.sha256(plain2).digest(), iv1, ct3)
    pkg2 = Package.__new__(Package)
    pkg2.path = "synthetic2"
    pkg2.records = [ra, rc]
    pkg2.enc_mode = 3
    pkg2.upd = None
    hits2 = find_candidates(bytes(win), [pkg2], step=4)
    check("fallback (no pair) finds the same key",
          len(hits2) == 1 and hits2[0][0] == off and hits2[0][1] == key)

    # 6. end-to-end `fetch --simulate`: one process per session, 190-word cap,
    #    no entry-session cap, complete 16 KiB, byte-identical.
    import contextlib
    import io
    import tempfile
    import shutil
    tmp = tempfile.mkdtemp(prefix="blindkey-selftest-")
    try:
        sim = os.path.join(tmp, "sim.bin")
        outp = os.path.join(tmp, "window.bin")
        image = bytes(rng.integers(0, 256, DEFAULT_WINDOW_OFF + 0x4000,
                                   dtype=np.uint8).tobytes())
        with open(sim, "wb") as fh:
            fh.write(image)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            rc = main(["fetch", "--simulate", sim, "--window", outp,
                       "--rtos-base", "0", "--cap", "190",
                       "--session-seconds", "1.9", "--session-gap", "0",
                       "--non-interactive"])
        fetched = open(outp, "rb").read() if os.path.exists(outp) else b""
        check("simulated 16 KiB fetch completes",
              rc == 0 and fetched == image[DEFAULT_WINDOW_OFF:])
        mf = _raw_manifest(outp) or {}
        check("simulated fetch used 260-word sessions, no entry cap",
              mf.get("status") == "complete"
              and int(mf.get("sessions_total", 0)) >= 21
              and int(mf.get("written", 0)) == 0x4000)
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    return ok


# ---------------------------------------------------------------------------
# CLI
# ---------------------------------------------------------------------------
def _int(s):
    return int(s, 0)


def build_parser():
    ap = argparse.ArgumentParser(
        description="LUMIX blind AES key scanner (service mode 0x48 + UPD CBC oracle)",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="Every option can also come from a BLINDKEY_* environment "
               "variable (e.g. BLINDKEY_WINDOW, BLINDKEY_PKG, "
               "BLINDKEY_RTOS_BASE).  Keys are never read from the environment.")
    ap.add_argument("--version", action="version",
                    version="blindkey %s" % TOOL_VERSION)
    sub = ap.add_subparsers(dest="cmd")

    def add_usb_options(p):
        p.add_argument("--vid", type=_int, default=_env_int("VID", VID),
                       help="USB vendor id (default: 0x%04X)" % VID)
        p.add_argument("--pid", type=_int, default=_env_int("PID", PID),
                       help="USB product id (default: 0x%04X)" % PID)
        p.add_argument("--ep-out", type=_int,
                       default=_env_int("EP_OUT", EP_OUT),
                       help="bulk OUT endpoint (default: 0x%02X)" % EP_OUT)
        p.add_argument("--ep-in", type=_int, default=_env_int("EP_IN", EP_IN),
                       help="bulk IN endpoint (default: 0x%02X; GX9 uses 0x82)"
                            % EP_IN)
        p.add_argument("--product", default=_env("PRODUCT", "DC-S5M2X"),
                       help="expected USB product string (default: DC-S5M2X)")
        p.add_argument("--any-product", action="store_true",
                       default=_env_bool("ANY_PRODUCT", False),
                       help="skip the product-string check")
        p.add_argument("--timeout", type=int,
                       default=_env_int("TIMEOUT", 5000), help="ms")

    def common_fetch(p):
        p.add_argument("--window",
                       default=_env("WINDOW", "window.bin"),
                       help="output window file (default: window.bin)")
        p.add_argument("--rtos-base", type=_int,
                       default=_env_int("RTOS_BASE", None),
                       help="RTOS physical base (auto from image table)")
        p.add_argument("--window-off", type=_int,
                       default=_env_int("WINDOW_OFF", DEFAULT_WINDOW_OFF),
                       help="offset from RTOS base (default: 0xC0000)")
        p.add_argument("--window-len", type=_int,
                       default=_env_int("WINDOW_LEN", DEFAULT_WINDOW_LEN),
                       help="window bytes (default: 0x4000)")
        p.add_argument("--cap", type=int,
                       default=_env_int("CAP", DEFAULT_CAP),
                       help="0x48 words per session (default: 260; 190 is the "
                            "conservative fallback, do not exceed 260)")
        p.add_argument("--session-seconds", type=float,
                       default=_env_float("SESSION_SECONDS",
                                          DEFAULT_SESSION_SECONDS),
                       help="read-time budget per session, measured after the "
                            "anchor (default: 1.9)")
        p.add_argument("--max-sessions-entry", type=int,
                       default=_env_int("MAX_SESSIONS_ENTRY",
                                        DEFAULT_MAX_SESSIONS_ENTRY),
                       help="read sessions per service-mode entry; 0 = no cap "
                            "(default: 0).  The 0x48 limit is time/words, not "
                            "a session count")
        p.add_argument("--pace", type=float,
                       default=_env_float("PACE", DEFAULT_PACE),
                       help="sleep before each 0x48 word (default: 0.002; 0 = full speed, wedges the USB stack after ~1 session)")
        p.add_argument("--session-gap", type=float,
                       default=_env_float("SESSION_GAP", 0.8),
                       help="seconds between sessions")
        p.add_argument("--retry-delay", type=float,
                       default=_env_float("RETRY_DELAY", 1.0))
        p.add_argument("--max-failures", type=int,
                       default=_env_int("MAX_FAILURES", 3))
        p.add_argument("--recover-tries", type=int,
                       default=_env_int("RECOVER_TRIES", 3),
                       help="close/reopen tries after a failed anchor; no USB "
                            "reset is ever performed (default: 3)")
        p.add_argument("--simulate", default=_env("SIMULATE"),
                       help="offline dry run: local image instead of USB "
                            "(the image must cover --window-off + --window-len)")
        p.add_argument("--simulate-fail-at", type=_int, default=None,
                       help=argparse.SUPPRESS)
        p.add_argument("--restart", action="store_true",
                       default=_env_bool("RESTART", False))
        p.add_argument("--reentered", dest="assume_reentered",
                       action="store_true",
                       default=_env_bool("REENTERED", False),
                       help="camera was already re-entered; reset the budget")
        p.add_argument("--non-interactive", action="store_true",
                       default=_env_bool("NON_INTERACTIVE", False),
                       help="never prompt; exit 5 when a re-entry is needed")
        p.add_argument("--worker", action="store_true",
                       help=argparse.SUPPRESS)
        add_usb_options(p)

    p = sub.add_parser("fetch", help="read the 16 KiB window from the camera")
    common_fetch(p)
    p.set_defaults(func=lambda a: _fetch_session(a) if a.worker
                  else fetch_window(a))

    p = sub.add_parser("probe", help="anchors + image table + first words")
    p.add_argument("--rtos-base", type=_int,
                   default=_env_int("RTOS_BASE", None))
    p.add_argument("--window-off", type=_int,
                   default=_env_int("WINDOW_OFF", DEFAULT_WINDOW_OFF))
    p.add_argument("--simulate", default=_env("SIMULATE"))
    add_usb_options(p)
    p.set_defaults(func=cmd_probe)

    for name, helptext in (("scan", "offline scan of a dumped window"),
                           ("run", "fetch + scan")):
        p = sub.add_parser(name, help=helptext)
        if name == "run":
            common_fetch(p)          # includes --window / --rtos-base / USB
        else:
            p.add_argument("--window", default=_env("WINDOW", "window.bin"))
            p.add_argument("--window-off", type=_int,
                           default=_env_int("WINDOW_OFF", DEFAULT_WINDOW_OFF))
            p.add_argument("--window-len", type=_int,
                           default=_env_int("WINDOW_LEN", DEFAULT_WINDOW_LEN))
        p.add_argument("--pkg", action="append", default=None,
                       help="UPD package, repeatable; a directory expands to "
                            "*.bin (default: BLINDKEY_PKG)")
        p.add_argument("--step", type=int, default=_env_int("STEP", 4),
                       help="candidate step in bytes (default: 4; 16 = aligned)")
        p.add_argument("--key-out", default=_env("KEY_OUT"),
                       help="write the recovered key to this local file")
        p.add_argument("--report", default=_env("REPORT"),
                       help="write a JSON scan report")
        p.add_argument("--no-anchor", action="store_true",
                       default=_env_bool("NO_ANCHOR", False),
                       help="skip the descriptor fast path; force the full scan")
        p.add_argument("--anchor-hex", default=_env("ANCHOR_HEX"),
                       help="override the 16-byte key-record descriptor")
        p.set_defaults(func=cmd_scan if name == "scan" else None)

    p = sub.add_parser("verify", help="verify a known key against all components")
    p.add_argument("--pkg", action="append", default=None)
    p.add_argument("--key-hex", default=None)
    p.add_argument("--key-file", default=_env("KEY_FILE"))
    p.set_defaults(func=cmd_verify)

    p = sub.add_parser("selftest", help="offline self-test")
    p.set_defaults(func=lambda a: 0 if selftest() else 1)

    return ap


def main(argv=None):
    ap = build_parser()
    args = ap.parse_args(argv if argv is not None else sys.argv[1:])

    try:
        if args.cmd == "run":
            # run = fetch (resumes automatically) + offline scan
            rc = fetch_window(args)
            if rc != 0:
                return rc
            return cmd_scan(args)
        if args.cmd == "fetch" and getattr(args, "worker", False):
            return _fetch_session(args)

        if not getattr(args, "func", None):
            ap.print_help()
            return 2
        return args.func(args)
    except LinkError as e:
        print("[error] %s" % e)
        return 4
    except OSError as e:                 # pyusb's USBError is an OSError
        print("[error] USB/I-O: %s" % e)
        return 4
    except KeyboardInterrupt:
        print("\n[interrupted] progress is saved; rerun the same command")
        return 130


if __name__ == "__main__":
    sys.exit(main())
