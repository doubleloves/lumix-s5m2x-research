#!/usr/bin/env python3
"""nandtool.py — PC-side host for NAND RAW READER v6 (USB-CDC).

Protocol (little-endian), matches 05_固件_firmware/main.c:
  request : A5 cmd arglen args[arglen] dlen:u16 data[dlen]
  response: 5A cmd status len:u16 data[len]

Commands:
  id / info / status / reset / wp on|off / diag / ping / led
  readpage BLOCK PAGE [COL] [LEN]      -> raw bytes (incl OOB if col>=2048)
  dump OUT [--blocks N] [--double]     -> raw dump (2176 B/page) + sha256
  verify FILE [--blocks N]             -> re-read and compare against FILE
  erase BLOCK --yes                    -> erase one GOOD block (needs WP on + jumper)
  restore FILE --yes [--blocks N]      -> raw write-back (needs WP on + jumper)

Write safety:
  * --blocks N means the first N blocks (1..2048); omitted = whole chip.
  * erase/restore require --yes and verify the NAND ID + INFO before writing.
  * restore checks the input file size exactly before any erase, skips bad
    blocks (OOB column 0 == 0x00), auto-verifies written blocks, and turns
    WP off afterwards unless --keep-wp.  Use --dry-run for a summary only.

Self-test (no hardware): python3 nandtool.py selftest
"""
import argparse
import hashlib
import os
import struct
import sys
import time


CMD_ID, CMD_READPAGE, CMD_STATUS, CMD_ERASE, CMD_PROGRAM, CMD_WP, CMD_RESET, CMD_INFO, CMD_PING, CMD_LOOP, CMD_LED, CMD_DIAG, CMD_PINSCAN = range(1, 14)
ST_OK, ST_ERR, ST_BADPARAM, ST_TIMEOUT, ST_PROTECTED = range(5)
ST_NAME = {0: "OK", 1: "ERR", 2: "BADPARAM", 3: "TIMEOUT", 4: "PROTECTED"}
CMD_NAME = {
    CMD_ID: "ID", CMD_READPAGE: "READPAGE", CMD_STATUS: "STATUS", CMD_ERASE: "ERASE",
    CMD_PROGRAM: "PROGRAM", CMD_WP: "WP", CMD_RESET: "RESET", CMD_INFO: "INFO",
    CMD_PING: "PING", CMD_LOOP: "LOOP", CMD_LED: "LED", CMD_DIAG: "DIAG",
    CMD_PINSCAN: "PINSCAN",
}

PAGE_RAW = 2176
PAGE_MAIN = 2048
PAGE_SPARE = 128
PAGES_PER_BLOCK = 64
BLOCK_BYTES = PAGES_PER_BLOCK * PAGE_RAW
EXPECTED_ID = bytes([0x98, 0xDA, 0x90, 0x15, 0x76])
EXPECTED_INFO = (PAGE_RAW, PAGES_PER_BLOCK, 2048)
MAX_ARGS = 16
MAX_DATA = 4096
MAX_RESPONSE = 4096

# Payload length of a successful (ST_OK) reply; READPAGE and PING are derived
# or variable and handled in expected_response_len().
_RESPONSE_LEN = {
    CMD_ID: 5,
    CMD_STATUS: 1,
    CMD_ERASE: 0,
    CMD_PROGRAM: 0,
    CMD_WP: 0,
    CMD_RESET: 0,
    CMD_INFO: 8,
    CMD_LOOP: 1,
    CMD_LED: 0,
    CMD_DIAG: 15,
    CMD_PINSCAN: 15,
}


class NandError(IOError):
    """Validation / protocol / safety error (CLI prints it without a traceback)."""


def expected_response_len(cmd, args=b""):
    """Expected payload length for ST_OK, or None if variable/unknown."""
    if cmd == CMD_READPAGE:
        if len(args) >= 10:
            return struct.unpack_from("<H", args, 8)[0]
        return None
    if cmd == CMD_PING:
        return None
    return _RESPONSE_LEN.get(cmd)


class SerialTransport:
    """USB-CDC serial transport with stale-input flush, frame resync and one
    total deadline for the whole response (not one timeout per read)."""

    def __init__(self, port=None, ser=None, timeout=6.0):
        self.timeout = timeout
        self.ser = ser
        if ser is None:
            import serial  # pyserial (not needed for selftest)
            self.ser = serial.Serial(port, 115200, timeout=timeout)
            time.sleep(0.2)
            self.ser.reset_input_buffer()

    def _discard_stale(self):
        """Drop bytes left over from an earlier / timed-out transaction."""
        try:
            self.ser.reset_input_buffer()
        except (AttributeError, OSError):
            pass

    def request(self, cmd, args=b"", data=b""):
        if not isinstance(cmd, int) or not 0 <= cmd <= 0xFF:
            raise NandError("invalid command byte %r" % (cmd,))
        if len(args) > MAX_ARGS:
            raise NandError("request args too long (%d > %d)" % (len(args), MAX_ARGS))
        if len(data) > MAX_DATA:
            raise NandError("request data too long (%d > %d)" % (len(data), MAX_DATA))
        pkt = bytes([0xA5, cmd, len(args)]) + bytes(args) + struct.pack("<H", len(data)) + bytes(data)
        self._discard_stale()
        self.ser.write(pkt)
        self.ser.flush()
        deadline = time.monotonic() + self.timeout
        return self._read_response(cmd, args, deadline)

    def _read(self, n, deadline=None):
        """Read exactly n bytes before ONE overall deadline (not n x timeout)."""
        if deadline is None:
            deadline = time.monotonic() + self.timeout
        buf = b""
        while len(buf) < n:
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                break
            try:
                self.ser.timeout = remaining
            except Exception:
                pass
            chunk = self.ser.read(n - len(buf))
            if chunk:
                buf += chunk
            elif time.monotonic() >= deadline:
                break
            else:
                # FakeSerial / non-blocking readers return b"" immediately.
                time.sleep(0.001)
        if len(buf) != n:
            raise NandError("timeout reading %d/%d response bytes (total %.1fs)"
                            % (len(buf), n, self.timeout))
        return buf

    def _read_response(self, cmd, args, deadline):
        exp_ok = expected_response_len(cmd, args)
        buf = b""
        while True:
            # Resync: drop junk until a 0x5A sync byte.  A late reply for a
            # different cmd is dropped too (buf[1:] then search again).
            idx = buf.find(b"\x5A")
            if idx < 0:
                buf = b""
                if self._read(1, deadline) == b"\x5A":
                    buf = b"\x5A"
                continue
            if idx:
                buf = buf[idx:]
            if len(buf) < 5:
                buf += self._read(5 - len(buf), deadline)
            rc, st = buf[1], buf[2]
            ln = struct.unpack_from("<H", buf, 3)[0]
            if rc != cmd:
                buf = buf[1:]
                continue
            exp = exp_ok if st == ST_OK else 0
            if ln > MAX_RESPONSE or (exp is not None and ln != exp):
                raise NandError(
                    "bad response length for cmd %s: got %d, expected %s (status %s); "
                    "serial framing may be out of sync"
                    % (CMD_NAME.get(cmd, cmd), ln, "any" if exp is None else str(exp),
                       ST_NAME.get(st, st)))
            if len(buf) < 5 + ln:
                buf += self._read(5 + ln - len(buf), deadline)
            return st, bytes(buf[5:5 + ln])


class FakeSerial:
    """Loopback transport: encodes/decodes the exact firmware wire protocol."""
    def __init__(self, dev):
        self.dev = dev
        self.inbuf = b""
        self.junk_once = b""       # optional garbage prepended to next reply (resync test)
        self.timeout = None

    def write(self, pkt):
        if pkt[0] != 0xA5:
            raise ValueError("request sync")
        cmd = pkt[1]
        al = pkt[2]
        args = pkt[3:3 + al]
        dl = struct.unpack("<H", pkt[3 + al:5 + al])[0]
        data = pkt[5 + al:5 + al + dl]
        if len(pkt) != 5 + al + dl:
            raise ValueError("request length")
        st, payload = self.dev.request(cmd, args, data)
        resp = bytes([0x5A, cmd, st]) + struct.pack("<H", len(payload)) + payload
        self.inbuf += self.junk_once + resp
        self.junk_once = b""
        return len(pkt)

    def read(self, n):
        out, self.inbuf = self.inbuf[:n], self.inbuf[n:]
        return out

    def reset_input_buffer(self): self.inbuf = b""
    def flush(self): pass


class FakeNAND:
    """In-memory NAND emulator for self-test.

    Default geometry is the real TC58NVG1S3HBAI6 (2176 B/page, 64 pages/block,
    2048 blocks) so require_known_chip() is exercised with production constants.
    Block bytes are generated lazily and materialised only on write.  A block's
    page0/page1 OOB column 0 is 0x00 for a bad block and `good_marker` otherwise
    (0x5A is used by selftest to prove "non-FF is legal metadata, not bad").
    """
    def __init__(self, blocks=EXPECTED_INFO[2], bad=(3,), good_marker=0xFF):
        self.blocks = blocks
        self.bad = set(bad)
        self.good_marker = good_marker
        self._data = {}
        self.wp = False
        self.id5 = EXPECTED_ID
        self.erase_count = 0
        self.program_count = 0
        self.program_bytes = 0
        self.zero_program_count = 0

    def _default_slice(self, b, off, ln):
        out = bytearray(ln)
        base = 13 + b * 131
        for j in range(ln):
            out[j] = ((off + j) * 7 + base) & 0xFF
        for p in (0, 1):
            idx = p * PAGE_RAW + PAGE_MAIN - off
            if 0 <= idx < ln:
                out[idx] = 0x00 if b in self.bad else self.good_marker
        return bytes(out)

    def _read_slice(self, b, off, ln):
        blk = self._data.get(b)
        if blk is None:
            return self._default_slice(b, off, ln)
        return bytes(blk[off:off + ln])

    def _materialise(self, b):
        blk = self._data.get(b)
        if blk is None:
            blk = bytearray(self._default_slice(b, 0, BLOCK_BYTES))
            self._data[b] = blk
        return blk

    def fingerprint(self, blocks):
        """sha256 over the first `blocks` blocks (for memory-unchanged asserts)."""
        h = hashlib.sha256()
        for b in range(blocks):
            h.update(self._read_slice(b, 0, BLOCK_BYTES))
        return h.hexdigest()

    def request(self, cmd, args=b"", data=b""):
        if cmd == CMD_ID:
            return ST_OK, bytes(self.id5)
        if cmd == CMD_PING:
            return ST_OK, b"NAND_RAW_READER v0.9"
        if cmd == CMD_LOOP:
            return ST_OK, bytes([3])
        if cmd == CMD_LED:
            return ST_OK, b""
        if cmd == CMD_DIAG:
            id5 = bytes(self.id5)
            sample = self._read_slice(0, 0, 8)
            flags = 0
            if id5 == EXPECTED_ID: flags |= 0x01
            if id5 == b"\x00" * 5: flags |= 0x02
            if id5 == b"\xff" * 5: flags |= 0x04
            flags |= 0x08 | 0x10 | 0x80
            if sample == b"\xff" * 8: flags |= 0x20
            if sample == b"\x00" * 8: flags |= 0x40
            return ST_OK, bytes([flags]) + id5 + bytes([0xE0]) + sample
        if cmd == CMD_INFO:
            return ST_OK, struct.pack("<HHI", PAGE_RAW, PAGES_PER_BLOCK, self.blocks)
        if cmd == CMD_STATUS:
            return ST_OK, bytes([0xE0])
        if cmd == CMD_RESET:
            return ST_OK, b""
        if cmd == CMD_WP:
            if len(args) < 1:
                return ST_BADPARAM, b""
            self.wp = args[0] != 0
            return ST_OK, b""
        if cmd == CMD_READPAGE:
            if len(args) < 10:
                return ST_BADPARAM, b""
            b, p, c, l = struct.unpack("<IHHH", args[:10])
            if l > PAGE_RAW or c + l > PAGE_RAW or p >= PAGES_PER_BLOCK or b >= self.blocks:
                return ST_BADPARAM, b""
            return ST_OK, self._read_slice(b, p * PAGE_RAW + c, l)
        if cmd == CMD_ERASE:
            if len(args) < 4:
                return ST_BADPARAM, b""
            if not self.wp:
                return ST_PROTECTED, b""
            b = struct.unpack("<I", args[:4])[0]
            if b >= self.blocks:
                return ST_BADPARAM, b""
            self._data[b] = bytearray(b"\xff" * BLOCK_BYTES)
            self.erase_count += 1
            return ST_OK, b""
        if cmd == CMD_PROGRAM:
            if len(args) < 10:
                return ST_BADPARAM, b""
            if not self.wp:
                return ST_PROTECTED, b""
            b, p, c, l = struct.unpack("<IHHH", args[:10])
            if l > len(data) or c + l > PAGE_RAW or p >= PAGES_PER_BLOCK or b >= self.blocks:
                return ST_BADPARAM, b""
            blk = self._materialise(b)
            off = p * PAGE_RAW + c
            blk[off:off + l] = data[:l]
            self.program_count += 1
            self.program_bytes += l
            if l == 0:
                self.zero_program_count += 1
            return ST_OK, b""
        return ST_BADPARAM, b""


class DumpResult(str):
    """SHA-256 hex string with dump metadata attached (still compares as str)."""
    def __new__(cls, digest, size, blocks, block_sha256):
        obj = str.__new__(cls, digest)
        obj.sha256 = digest
        obj.size = size
        obj.blocks = blocks
        obj.block_sha256 = block_sha256
        return obj


class NandTool:
    def __init__(self, transport):
        self.t = transport
        info = self.cmd(CMD_INFO)
        if len(info) != 8:
            raise NandError("INFO: expected 8 bytes, got %d" % len(info))
        self.page_raw, self.ppb, self.blocks = struct.unpack("<HHI", info)
        if not self.page_raw or not self.ppb or not self.blocks:
            raise NandError("INFO returned invalid geometry: page_raw=%d pages/block=%d blocks=%d"
                            % (self.page_raw, self.ppb, self.blocks))

    def cmd(self, cmd, args=b"", data=b""):
        st, payload = self.t.request(cmd, args, data)
        if st != ST_OK:
            raise NandError("cmd %s -> %s" % (CMD_NAME.get(cmd, cmd), ST_NAME.get(st, st)))
        return payload

    def id(self):
        ident = self.cmd(CMD_ID)
        if len(ident) != 5:
            raise NandError("ID: expected 5 bytes, got %d" % len(ident))
        return ident

    def require_known_chip(self):
        """Sent before erase/restore: exact NAND ID and INFO must match."""
        ident = self.id()
        if ident != EXPECTED_ID:
            raise NandError("unexpected NAND ID %s (expected 98 DA 90 15 76); refusing write"
                            % " ".join("%02X" % x for x in ident))
        info = self.cmd(CMD_INFO)
        if len(info) != 8:
            raise NandError("INFO: expected 8 bytes, got %d" % len(info))
        geom = struct.unpack("<HHI", info)
        if geom != EXPECTED_INFO:
            raise NandError("unexpected NAND geometry page_raw=%d pages/block=%d blocks=%d "
                            "(expected 2176/64/2048); refusing write" % geom)
        self.page_raw, self.ppb, self.blocks = geom
        return geom

    def set_wp(self, enabled):
        self.cmd(CMD_WP, bytes([1 if enabled else 0]))

    def _resolve_blocks(self, blocks):
        """--blocks N = prefix [0, N); None = whole chip.  0/-1/out-of-range fail."""
        if blocks is None:
            return self.blocks
        if isinstance(blocks, bool) or not isinstance(blocks, int):
            raise NandError("blocks must be an integer, got %r" % (blocks,))
        if blocks < 1 or blocks > self.blocks:
            raise NandError("blocks must be in 1..%d (got %d)" % (self.blocks, blocks))
        return blocks

    def read_page(self, b, p, col=0, length=None):
        """Read EXACTLY `length` raw bytes (default: whole page) from one page."""
        if length is None:
            length = self.page_raw
        if isinstance(b, bool) or not isinstance(b, int) or not 0 <= b < self.blocks:
            raise NandError("block out of range: %r (valid 0..%d)" % (b, self.blocks - 1))
        if isinstance(p, bool) or not isinstance(p, int) or not 0 <= p < self.ppb:
            raise NandError("page out of range: %r (valid 0..%d)" % (p, self.ppb - 1))
        if isinstance(col, bool) or not isinstance(col, int) or not 0 <= col < self.page_raw:
            raise NandError("col out of range: %r (valid 0..%d)" % (col, self.page_raw - 1))
        if (isinstance(length, bool) or not isinstance(length, int)
                or not 1 <= length <= self.page_raw or col + length > self.page_raw):
            raise NandError("invalid readpage length %r at col %d "
                            "(must be 1..%d and col+len <= %d)"
                            % (length, col, self.page_raw, self.page_raw))
        data = self.cmd(CMD_READPAGE, struct.pack("<IHHH", b, p, col, length))
        if len(data) != length:
            raise NandError("READPAGE returned %d bytes, expected %d (block %d page %d)"
                            % (len(data), length, b, p))
        return data

    def _bad_marker(self, b, page):
        return self.read_page(b, page, self.page_raw - PAGE_SPARE, 1)[0]

    def get_bad_blocks(self):
        """Bad-block map per the KIOXIA datasheet: OOB column 0 == 0x00 is bad.

        Page 0's first spare byte is authoritative; page 1 is checked as a
        supplement.  Any other value (e.g. 0x5A from ECC/FTL metadata) is NOT a
        bad block -- this replaces the old and wrong `!= 0xFF` rule.
        """
        bad = []
        for b in range(self.blocks):
            if self._bad_marker(b, 0) == 0x00 or self._bad_marker(b, 1) == 0x00:
                bad.append(b)
        return bad

    def bad_blocks(self):
        return self.get_bad_blocks()

    def dump(self, out, blocks=None, double=False):
        """Raw dump. Returns DumpResult(str): sha256 + size/blocks/block_sha256."""
        n = self._resolve_blocks(blocks)
        expected = n * self.ppb * self.page_raw
        h = hashlib.sha256()
        h2 = hashlib.sha256() if double else None
        block_sha256 = []
        written = 0
        t0 = time.time()
        with open(out, "wb") as f:
            for b in range(n):
                hb = hashlib.sha256()
                for p in range(self.ppb):
                    data = self.read_page(b, p)
                    f.write(data)
                    h.update(data)
                    hb.update(data)
                    written += len(data)
                    if double:
                        again = self.read_page(b, p)
                        if again != data:
                            raise NandError("double-read mismatch block %d page %d" % (b, p))
                        h2.update(again)
                block_sha256.append(hb.hexdigest())
                print("block %d/%d (%d%%) %.1fs"
                      % (b + 1, n, 100 * (b + 1) // n, time.time() - t0), file=sys.stderr)
            f.flush()
        if written != expected or os.path.getsize(out) != expected:
            raise NandError("dump size check failed: wrote %d bytes, expected %d" % (written, expected))
        digest = h.hexdigest()
        if double and h2.hexdigest() != digest:
            raise NandError("double-read sha mismatch")
        return DumpResult(digest, written, n, block_sha256)

    def verify(self, path, blocks=None, skip_bad=False):
        """Compare device with FILE.  File size must be EXACTLY blocks*ppb*page_raw
        (trailing bytes fail).  Returns (ok, digest-or-message)."""
        n = self._resolve_blocks(blocks)
        expected = n * self.ppb * self.page_raw
        try:
            actual = os.path.getsize(path)
        except OSError as e:
            return False, "cannot stat %s: %s" % (path, e)
        if actual != expected:
            return False, ("size mismatch: file is %d B, expected %d B "
                           "(%d blocks x %d pages x %d B)"
                           % (actual, expected, n, self.ppb, self.page_raw))
        bad = set(self.get_bad_blocks()) if skip_bad else set()
        h = hashlib.sha256()
        with open(path, "rb") as f:
            for b in range(n):
                if b in bad:
                    f.seek(self.ppb * self.page_raw, os.SEEK_CUR)
                    continue
                for p in range(self.ppb):
                    data = self.read_page(b, p)
                    ref = f.read(self.page_raw)
                    if len(ref) != self.page_raw:
                        return False, ("short file read at block %d page %d: got %d B, expected %d"
                                       % (b, p, len(ref), self.page_raw))
                    if ref != data:
                        return False, "mismatch block %d page %d" % (b, p)
                    h.update(data)
            if f.read(1):
                return False, "trailing data beyond expected %d B" % expected
        return True, h.hexdigest()

    def _file_bad_blocks(self, path, n):
        """Bad-block map recorded in a raw dump (same 0x00 rule as the device)."""
        col = self.page_raw - PAGE_SPARE
        pages = (0, 1) if self.ppb >= 2 else (0,)
        bad = set()
        with open(path, "rb") as f:
            for b in range(n):
                for p in pages:
                    f.seek(b * self.ppb * self.page_raw + p * self.page_raw + col)
                    m = f.read(1)
                    if len(m) != 1:
                        raise NandError("short read while checking bad-block marker: block %d page %d" % (b, p))
                    if m == b"\x00":
                        bad.add(b)
                        break
        return bad

    def _verify_erased(self, block):
        ff = b"\xff" * self.page_raw
        for p in range(self.ppb):
            data = self.read_page(block, p)
            if data != ff:
                raise NandError("erase verify FAILED: block %d page %d is not all 0xFF" % (block, p))

    def erase(self, block, verify=True, wp_off=False, dry_run=False):
        """Erase one GOOD block; refuses bad blocks and unverified chips.

        verify=True reads the block back and requires every byte to be 0xFF.
        wp_off=True turns WP off afterwards (also on error).
        """
        if isinstance(block, bool) or not isinstance(block, int):
            raise NandError("block must be an integer, got %r" % (block,))
        if not 0 <= block < self.blocks:
            raise NandError("block %r out of range 0..%d" % (block, self.blocks - 1))
        self.require_known_chip()
        bad = set(self.get_bad_blocks())
        if block in bad:
            raise NandError("block %d is a factory bad block (OOB column 0 == 0x00); "
                            "refusing to erase" % block)
        print("erase plan: block %d (%d pages x %d B); post-verify=%s; wp off after=%s"
              % (block, self.ppb, self.page_raw, "yes" if verify else "no",
                 "yes" if wp_off else "no"), file=sys.stderr)
        if dry_run:
            print("dry-run: no erase performed", file=sys.stderr)
            return {"block": block, "erased": False, "verified": False, "dry_run": True}
        try:
            self.cmd(CMD_ERASE, struct.pack("<I", block))
            verified = False
            if verify:
                self._verify_erased(block)
                verified = True
            return {"block": block, "erased": True, "verified": verified, "dry_run": False}
        finally:
            if wp_off:
                try:
                    self.set_wp(False)
                except Exception as e:
                    print("warning: wp off failed: %s" % e, file=sys.stderr)

    def restore(self, path, blocks=None, verify=True, wp_off=False, dry_run=False):
        """Raw write-back with preflight: exact size -> known chip -> bad map ->
        source bad-map match.  Never erases before all checks pass; each block's
        pages are read (must be exactly page_raw) before that block is erased.
        Bad blocks are skipped and counted.  Post-verify compares good blocks.
        """
        n = self._resolve_blocks(blocks)
        try:
            actual = os.path.getsize(path)
        except OSError as e:
            raise NandError("cannot stat %s: %s" % (path, e))
        expected = n * self.ppb * self.page_raw
        if actual != expected:
            raise NandError(
                "input size mismatch: %s is %d B, expected exactly %d B "
                "(= %d blocks x %d pages x %d B); nothing erased"
                % (path, actual, expected, n, self.ppb, self.page_raw))
        if actual == 0:
            raise NandError("input file is empty; nothing to program (nothing erased)")

        self.require_known_chip()
        bad = set(self.get_bad_blocks())
        target_bad = set(b for b in bad if b < n)
        good = [b for b in range(n) if b not in bad]
        if not good:
            raise NandError("all %d blocks in range are bad; nothing to restore "
                            "(nothing erased)" % n)

        source_bad = self._file_bad_blocks(path, n)
        if source_bad != target_bad:
            raise NandError(
                "source bad-block map %s != device bad-block map %s for blocks 0..%d; "
                "dump must be from the same chip/range; nothing erased"
                % (sorted(source_bad), sorted(target_bad), n - 1))

        print("restore plan: file=%s size=%d B (%d blocks x %d pages x %d B)"
              % (path, actual, n, self.ppb, self.page_raw), file=sys.stderr)
        print("  chip ID=98 DA 90 15 76 INFO=%d/%d/%d; target blocks 0..%d"
              % (self.page_raw, self.ppb, self.blocks, n - 1), file=sys.stderr)
        print("  bad blocks skipped: %s (%d block(s), %d page(s)); good blocks to write: %d (%d pages)"
              % (sorted(target_bad) or "none", len(target_bad), len(target_bad) * self.ppb,
                 len(good), len(good) * self.ppb), file=sys.stderr)
        print("  post-verify=%s; wp off after=%s"
              % ("yes" if verify else "no", "yes" if wp_off else "no"), file=sys.stderr)

        if dry_run:
            print("dry-run: no erase/program performed", file=sys.stderr)
            return {"blocks": n, "written_blocks": 0, "skipped_bad": len(target_bad),
                    "pages": 0, "bytes": 0, "verified": False, "sha256": None,
                    "dry_run": True}

        written_blocks = 0
        pages_written = 0
        skipped = 0
        verified = False
        digest = None
        try:
            with open(path, "rb") as f:
                for b in range(n):
                    pages = []
                    for p in range(self.ppb):
                        page = f.read(self.page_raw)
                        if len(page) != self.page_raw:
                            raise NandError(
                                "short read at block %d page %d: got %d B, expected %d; "
                                "block %d NOT erased"
                                % (b, p, len(page), self.page_raw, b))
                        pages.append(page)
                    if b in target_bad:
                        skipped += 1
                        print("skip bad block %d (OOB column 0 == 0x00)" % b, file=sys.stderr)
                        continue
                    self.cmd(CMD_ERASE, struct.pack("<I", b))
                    for p, page in enumerate(pages):
                        if not page or len(page) != self.page_raw:
                            raise NandError("refusing to program an empty/short page "
                                            "(block %d page %d)" % (b, p))
                        self.cmd(CMD_PROGRAM,
                                 struct.pack("<IHHH", b, p, 0, self.page_raw), page)
                        pages_written += 1
                    written_blocks += 1
                    print("restored block %d/%d (%d%%)"
                          % (b + 1, n, 100 * (b + 1) // n), file=sys.stderr)
            if verify:
                ok, msg = self.verify(path, n, skip_bad=True)
                if not ok:
                    raise NandError("post-restore verify FAILED: %s" % msg)
                verified = True
                digest = msg
                print("restore: post-verify OK (%d good blocks; %d bad block(s) skipped)"
                      % (written_blocks, skipped), file=sys.stderr)
        finally:
            if wp_off:
                try:
                    self.set_wp(False)
                except Exception as e:
                    print("warning: wp off failed: %s" % e, file=sys.stderr)
        return {"blocks": n, "written_blocks": written_blocks, "skipped_bad": skipped,
                "pages": pages_written, "bytes": pages_written * self.page_raw,
                "verified": verified, "sha256": digest, "dry_run": False}


def selftest():
    import tempfile
    fake = FakeNAND(good_marker=0x5A)       # block 3 bad; good blocks' marker = 0x5A
    ser = FakeSerial(fake)
    t = NandTool(SerialTransport(ser=ser, timeout=2.0))
    assert t.id() == EXPECTED_ID, "id"
    _dp = t.cmd(CMD_DIAG)
    flags, id5, st, sample = _dp[0], _dp[1:6], _dp[6], _dp[7:15]
    assert flags == 0x99 and id5 == EXPECTED_ID and st == 0xE0, "diag"
    assert sample == bytes(((i * 7 + 13) & 0xFF) for i in range(8)), "diag sample"
    assert (t.page_raw, t.ppb, t.blocks) == EXPECTED_INFO, "geometry"

    # Bad-block rule: OOB column 0 == 0x00 only; a legal non-FF marker (0x5A)
    # on good blocks must not be misclassified (the old !=0xFF rule failed here).
    assert t.read_page(0, 0, 2048, 1) == b"\x5A", "good block spare[0]"
    assert t.read_page(3, 0, 2048, 1) == b"\x00", "bad block marker"
    assert t.bad_blocks() == [3], "bad block map / 0x00 rule"
    assert t.get_bad_blocks() == [3], "get_bad_blocks"

    # readpage LEN=0 must not silently become a full page.
    try:
        t.read_page(0, 0, 0, 0)
        raise AssertionError("readpage LEN=0 should fail")
    except NandError:
        pass
    assert len(t.read_page(0, 0, 0, None)) == t.page_raw, "readpage default length"

    # Transport: junk before a valid reply is skipped (resync), stale input is
    # flushed, and a response with the wrong payload length raises.
    ser.junk_once = b"\x00\xffjunk-before-reply\x5a\x03"
    assert t.id() == EXPECTED_ID, "resync after junk"
    ser.inbuf = b"\x5A\x08\x00\x04\x00"
    assert t.id() == EXPECTED_ID, "stale input flushed"

    class BadLenSerial(FakeSerial):
        def write(self, pkt):
            rc = super().write(pkt)
            ln = struct.unpack_from("<H", self.inbuf, 3)[0]
            self.inbuf = self.inbuf[:3] + struct.pack("<H", ln + 1) + self.inbuf[5:]
            return rc

    try:
        SerialTransport(ser=BadLenSerial(FakeNAND(blocks=8)), timeout=1.0).request(CMD_INFO)
        raise AssertionError("wrong response length should raise")
    except NandError:
        pass

    # require_known_chip must reject a geometry other than 2176/64/2048.
    t_small = NandTool(SerialTransport(ser=FakeSerial(FakeNAND(blocks=8)), timeout=2.0))
    try:
        t_small.require_known_chip()
        raise AssertionError("wrong INFO geometry should be rejected")
    except NandError:
        pass

    with tempfile.TemporaryDirectory() as td:
        p1 = os.path.join(td, "dump1.bin")
        n = 4
        d1 = t.dump(p1, blocks=n, double=True)
        assert isinstance(d1, str) and d1 == d1.sha256, "dump sha"
        assert d1.size == n * t.ppb * t.page_raw == os.path.getsize(p1), "dump size"
        assert d1.blocks == n and len(d1.block_sha256) == n, "dump block hashes"
        with open(p1, "rb") as f:
            assert hashlib.sha256(f.read()).hexdigest() == d1.sha256, "dump digest"
        assert fake.fingerprint(n) == d1.sha256, "dump equals fake memory"
        ok, d2 = t.verify(p1, blocks=n)
        assert ok and d2 == d1.sha256, "verify"
        # The dump's OOB marker (0x5A) is not a bad block.
        assert len(d1.block_sha256) == 4, "block digests"

        # verify must reject trailing bytes and short files (exact size).
        ptail = os.path.join(td, "dump1_tail.bin")
        with open(p1, "rb") as src, open(ptail, "wb") as dst:
            dst.write(src.read())
            dst.write(b"\x00")
        ok, msg = t.verify(ptail, blocks=n)
        assert not ok and "size mismatch" in msg, "trailing bytes must fail verify"
        pshort = os.path.join(td, "dump1_short.bin")
        with open(p1, "rb") as src, open(pshort, "wb") as dst:
            dst.write(src.read()[:-1])
        ok, msg = t.verify(pshort, blocks=n)
        assert not ok and "size mismatch" in msg, "short file must fail verify"

        # --blocks 0/-1/out-of-range must fail for dump, verify and restore.
        pbad = os.path.join(td, "badblocks.bin")
        for v in (0, -1, t.blocks + 1):
            for call in (lambda v=v: t.dump(pbad, blocks=v),
                         lambda v=v: t.verify(p1, blocks=v),
                         lambda v=v: t.restore(p1, blocks=v)):
                try:
                    call()
                    raise AssertionError("blocks=%r should fail" % (v,))
                except NandError:
                    pass
        assert not os.path.exists(pbad), "invalid --blocks must not create a dump"

        # Truncated / empty input: rejected BEFORE any erase, memory unchanged.
        fp0 = fake.fingerprint(n)
        before = (fake.erase_count, fake.program_count, fake.zero_program_count)
        pempty = os.path.join(td, "empty.bin")
        open(pempty, "wb").close()
        ptrunc = os.path.join(td, "trunc.bin")
        with open(ptrunc, "wb") as f:
            f.write(b"\x00" * 100)
        for badpath in (pempty, ptrunc, ptail):
            try:
                t.restore(badpath, blocks=n)
                raise AssertionError("restore should reject %s" % badpath)
            except NandError:
                pass
            assert (fake.erase_count, fake.program_count, fake.zero_program_count) == before, \
                "no write before length validation"
            assert fake.fingerprint(n) == fp0, "memory changed by rejected restore"

        # Bad-block erase is refused (even with WP enabled) and leaves memory intact.
        t.set_wp(True)
        fp1 = fake.fingerprint(n)
        ecount = fake.erase_count
        try:
            t.erase(3)
            raise AssertionError("erase of bad block must be refused")
        except NandError:
            pass
        assert fake.erase_count == ecount and fake.fingerprint(n) == fp1, \
            "bad block erase touched memory"
        assert t.bad_blocks() == [3], "bad block marker must remain"

        # Unknown ID: restore refused before any erase (valid file, WP on).
        saved_id = fake.id5
        fake.id5 = b"\x00" * 5
        try:
            t.restore(p1, blocks=n)
            raise AssertionError("restore must reject unknown ID")
        except NandError:
            pass
        fake.id5 = saved_id
        assert fake.erase_count == ecount and fake.fingerprint(n) == fp1, \
            "unknown-ID restore touched memory"

        # Happy path: erase a good block -> verify fails -> restore rewrites it.
        t.erase(0)
        assert fake.erase_count == ecount + 1, "erase good block"
        ok, _ = t.verify(p1, blocks=n)
        assert not ok, "erase should corrupt block0"
        fp_erased = fake.fingerprint(n)
        stats_dry = t.restore(p1, blocks=n, dry_run=True)
        assert stats_dry["dry_run"] and fake.fingerprint(n) == fp_erased, \
            "dry-run must not change memory"
        assert fake.erase_count == ecount + 1, "dry-run must not erase"

        stats = t.restore(p1, blocks=n, wp_off=True)
        assert stats["written_blocks"] == 3 and stats["skipped_bad"] == 1, "restore counts"
        assert stats["pages"] == 3 * t.ppb, "restore page count"
        assert stats["verified"] is True, "post-restore verify"
        assert not fake.wp, "restore wp_off should disable WP"
        assert fake.zero_program_count == 0, "no zero-length program was sent"
        ok, d3 = t.verify(p1, blocks=n)
        assert ok and d3 == d1.sha256, "restore round-trip"
        assert fake.fingerprint(n) == d1.sha256, "restore memory matches dump"

        # WP off: erase must be protected.
        try:
            t.erase(0)
            raise AssertionError("erase should be protected")
        except NandError:
            pass

        # All blocks in range bad -> restore refuses before any erase.
        fake_all = FakeNAND(bad=(0, 1, 2, 3), good_marker=0x5A)
        t_all = NandTool(SerialTransport(ser=FakeSerial(fake_all), timeout=2.0))
        p_all = os.path.join(td, "allbad.bin")
        t_all.dump(p_all, blocks=n)
        fake_all.wp = True
        before_all = (fake_all.erase_count, fake_all.program_count, fake_all.fingerprint(n))
        try:
            t_all.restore(p_all, blocks=n)
            raise AssertionError("restore must refuse when all blocks are bad")
        except NandError:
            pass
        assert (fake_all.erase_count, fake_all.program_count, fake_all.fingerprint(n)) == before_all, \
            "all-bad restore touched memory"

        # Source dump bad-map != device bad-map -> refuse before any erase.
        before_m = (fake.erase_count, fake.program_count, fake.fingerprint(n))
        try:
            t.restore(p_all, blocks=n)
            raise AssertionError("source/device bad-block mismatch should be refused")
        except NandError:
            pass
        assert (fake.erase_count, fake.program_count, fake.fingerprint(n)) == before_m, \
            "bad-map mismatch restore touched memory"

    print("SELFTEST PASS  sha=%s" % d1.sha256)
    return 0


def _blocks_arg(s):
    try:
        v = int(s)
    except ValueError:
        raise argparse.ArgumentTypeError("must be an integer")
    if v < 1 or v > EXPECTED_INFO[2]:
        raise argparse.ArgumentTypeError("must be in 1..%d" % EXPECTED_INFO[2])
    return v


def build_parser():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("command", choices=["selftest", "ping", "loopback", "led", "diag", "id",
                                         "info", "status", "reset", "wp", "readpage", "dump",
                                         "verify", "erase", "restore"])
    ap.add_argument("args", nargs="*", metavar="ARG")
    ap.add_argument("--port", default="/dev/tty.usbmodem*",
                    help="serial port (glob allowed); default /dev/tty.usbmodem*")
    ap.add_argument("--blocks", type=_blocks_arg, metavar="N",
                    help="first N blocks (1..2048) of the chip; default = whole chip; "
                         "dump/verify/restore only")
    ap.add_argument("--double", action="store_true", help="dump: read every page twice and compare")
    ap.add_argument("--yes", action="store_true",
                    help="required for erase/restore (destructive writes) unless --dry-run")
    ap.add_argument("--dry-run", action="store_true",
                    help="erase/restore: preflight + summary only, no writes")
    ap.add_argument("--no-verify", action="store_true",
                    help="erase/restore: skip post-write read-back verification")
    ap.add_argument("--keep-wp", action="store_true",
                    help="erase/restore: do not turn WP off afterwards")
    ap.add_argument("--skip-bad", action="store_true",
                    help="verify: skip device bad blocks when comparing")
    return ap


def _need_args(ap, a, lo, hi, usage):
    if not lo <= len(a.args) <= hi:
        ap.error("%s: expected %s (got %d argument(s))" % (a.command, usage, len(a.args)))


def _int_arg(ap, a, i, name):
    try:
        return int(a.args[i])
    except ValueError:
        ap.error("%s: %s must be an integer, got %r" % (a.command, name, a.args[i]))


def main(argv=None):
    ap = build_parser()
    a = ap.parse_args(argv)

    if a.command == "selftest":
        if a.args:
            ap.error("selftest takes no arguments")
        return selftest()

    # Validate CLI arguments BEFORE opening the serial port (no traceback).
    if a.command in ("ping", "loopback", "diag", "id", "info", "status", "reset"):
        _need_args(ap, a, 0, 0, "no arguments")
    elif a.command == "wp":
        _need_args(ap, a, 1, 1, "on|off")
        if a.args[0] not in ("on", "off"):
            ap.error("wp: argument must be exactly 'on' or 'off' (got %r)" % a.args[0])
    elif a.command == "led":
        _need_args(ap, a, 3, 3, "R G B (0..255 each)")
        rgb = [_int_arg(ap, a, i, "LED channel") for i in range(3)]
        if any(x < 0 or x > 255 for x in rgb):
            ap.error("led: channels must be 0..255 (got %r)" % (rgb,))
    elif a.command == "readpage":
        _need_args(ap, a, 2, 4, "BLOCK PAGE [COL] [LEN]")
        for i, name in enumerate(("BLOCK", "PAGE", "COL", "LEN")[:len(a.args)]):
            _int_arg(ap, a, i, name)
    elif a.command == "dump":
        _need_args(ap, a, 1, 1, "OUT")
    elif a.command == "verify":
        _need_args(ap, a, 1, 1, "FILE")
    elif a.command == "erase":
        _need_args(ap, a, 1, 1, "BLOCK")
        _int_arg(ap, a, 0, "BLOCK")
        if not (a.yes or a.dry_run):
            ap.error("erase writes the NAND: pass --yes (or use --dry-run for a summary)")
    elif a.command == "restore":
        _need_args(ap, a, 1, 1, "FILE")
        if not (a.yes or a.dry_run):
            ap.error("restore writes the NAND: pass --yes (or use --dry-run for a summary)")

    if a.blocks is not None and a.command not in ("dump", "verify", "restore"):
        ap.error("--blocks is only valid with dump, verify and restore")
    if a.double and a.command != "dump":
        ap.error("--double is only valid with dump")
    if a.skip_bad and a.command != "verify":
        ap.error("--skip-bad is only valid with verify")
    if ((a.yes or a.dry_run or a.no_verify or a.keep_wp)
            and a.command not in ("erase", "restore")):
        ap.error("--yes/--dry-run/--no-verify/--keep-wp are only valid with erase and restore")

    if a.command == "loopback":
        print("ERROR: CMD_LOOP is hard-coded for the v3/v5 pinmap and is disabled for v6. "
              "Do NOT jumper GP0->GP8 on a v6 board (GP0=WP_CTL, GP8=CE_N); "
              "use id/diag/readpage instead.", file=sys.stderr)
        return 2

    import glob
    port = a.port
    if "*" in port:
        m = sorted(glob.glob(port))
        if not m:
            print("no serial device matching %s" % port, file=sys.stderr)
            return 2
        port = m[0]

    try:
        t = NandTool(SerialTransport(port))
        if a.command == "ping":
            print(t.cmd(CMD_PING).decode("ascii", "replace"))
        elif a.command == "led":
            r, g, b = (int(x) for x in a.args[:3])
            t.cmd(CMD_LED, bytes([r, g, b]))
            print("LED -> (%d,%d,%d)" % (r, g, b))
        elif a.command == "diag":
            payload = t.cmd(CMD_DIAG)
            flags, id5, st, sample = payload[0], payload[1:6], payload[6], payload[7:15]
            def yn(bit): return "yes" if bit else "no"
            print("flags      : 0x%02X" % flags)
            print("  ID_OK    :", yn(flags & 0x01), " (expected 98 DA 90 15 76)")
            print("  ID_all00 :", yn(flags & 0x02), " (bus low / no device)")
            print("  ID_allFF :", yn(flags & 0x04), " (bus high / no device)")
            print("  READ_OK  :", yn(flags & 0x08), "  attempted:", yn(flags & 0x10))
            print("  PAGE_FF  :", yn(flags & 0x20), "  PAGE_00:", yn(flags & 0x40))
            print("  STATUS_RDY (I/O6):", yn(flags & 0x80), "  WP(status I/O8)=%d" % ((st >> 7) & 1))
            print("id         :", " ".join("%02X" % x for x in id5))
            print("status     : %02X" % st)
            print("sample[0:8]:", " ".join("%02X" % x for x in sample))
            if not (flags & 0x01):
                print(">>> 异常：ID 不匹配 → 检查 NAND 焊接/供电/CE#（v6: CE#=GP8）")
            elif not (flags & 0x08):
                print(">>> 异常：读页超时 → RY/BY# 没就绪（v6: RYBY=GP13）")
            elif flags & 0x40:
                print(">>> 可疑：读出全 00 → 检查数据线短路/虚焊")
            elif flags & 0x20:
                print(">>> 注意：读出全 FF（空片/已擦除属正常；若刚写过则可能写入失败）")
            else:
                print(">>> ID 正常，读页成功")
        elif a.command == "id":
            print(" ".join("%02X" % x for x in t.id()))
        elif a.command == "info":
            print("page_raw=%d pages/block=%d blocks=%d" % (t.page_raw, t.ppb, t.blocks))
        elif a.command == "status":
            print("%02X" % t.cmd(CMD_STATUS)[0])
        elif a.command == "reset":
            t.cmd(CMD_RESET)
            print("reset ok")
        elif a.command == "wp":
            t.set_wp(a.args[0] == "on")
            print("wp", a.args[0])
        elif a.command == "readpage":
            b, p = int(a.args[0]), int(a.args[1])
            col = int(a.args[2]) if len(a.args) > 2 else 0
            ln = int(a.args[3]) if len(a.args) > 3 else None
            sys.stdout.buffer.write(t.read_page(b, p, col, ln))
            sys.stdout.buffer.flush()
        elif a.command == "dump":
            r = t.dump(a.args[0], blocks=a.blocks, double=a.double)
            print("sha256", r.sha256)
            print("bytes", r.size, "blocks", r.blocks, "page_raw", t.page_raw)
        elif a.command == "verify":
            ok, msg = t.verify(a.args[0], blocks=a.blocks, skip_bad=a.skip_bad)
            print("VERIFY", "OK" if ok else "FAIL", msg)
            return 0 if ok else 1
        elif a.command == "erase":
            r = t.erase(int(a.args[0]), verify=not a.no_verify,
                        wp_off=not a.keep_wp, dry_run=a.dry_run)
            if r["dry_run"]:
                print("dry-run: no erase performed")
            else:
                print("erase ok (post-verify=%s)" % ("OK" if r["verified"] else "skipped"))
        elif a.command == "restore":
            r = t.restore(a.args[0], blocks=a.blocks, verify=not a.no_verify,
                          wp_off=not a.keep_wp, dry_run=a.dry_run)
            if r["dry_run"]:
                print("dry-run: no write performed")
            else:
                print("restore ok: written_blocks=%d skipped_bad=%d pages=%d verified=%s"
                      % (r["written_blocks"], r["skipped_bad"], r["pages"], r["verified"]))
    except NandError as e:
        print("ERROR: %s" % e, file=sys.stderr)
        return 1
    except OSError as e:
        print("ERROR: %s" % e, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
