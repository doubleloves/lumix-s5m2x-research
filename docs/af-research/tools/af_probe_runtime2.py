#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""af_probe_runtime2.py -- fast gdbstub-based probe of the S5M2X eep AF block.

Boots the S5M2X V2.7 model, then uses the QEMU gdbstub in physical-memory mode
to scan a small window for the eep AF parameter block, read +0x56A0, optionally
patch it to 65, and read it back.

  python3 af_probe_runtime2.py afq1 --wait 100 --patch 65
"""
import argparse
import json
import os
import socket
import struct
import subprocess
import sys
import time
from pathlib import Path

REPO = Path('/home/<user>/s5m2-emulator')
OUT = Path('/home/<user>/emus5m2x')
X27 = Path('/home/<user>/emus5m2x/x27')
NAND = Path('/home/<user>/emus5m2x/nand/s5m2x-pristine.raw')
APP = Path('/home/<user>/emus5m2x/06_compress_pr.v27x.bin')

SIG = bytes.fromhex(
    "00000000000000000000101010101006"
    "12001800300048006000c00080018001"
    "0b00f40190012c01000000003200"
    "140014001400c8006400640000000000"
    "000002004b0000000000000000000000"
    "00000000000000000000000000000000")


def qmp(stream, command, **arguments):
    stream.write(json.dumps({"execute": command, "arguments": arguments}).encode() + b"\n")
    while True:
        line = stream.readline()
        if not line:
            raise RuntimeError('QMP closed')
        reply = json.loads(line)
        if 'return' in reply:
            return reply['return']
        if 'error' in reply:
            raise RuntimeError(reply['error'])


def connect(path, deadline, proc):
    while time.monotonic() < deadline:
        if proc is not None and proc.poll() is not None:
            raise RuntimeError('QEMU exited before the QMP socket appeared')
        if Path(path).exists():
            s = socket.socket(socket.AF_UNIX)
            try:
                s.settimeout(max(0.5, min(20, deadline - time.monotonic())))
                s.connect(str(path))
                return s
            except OSError:
                s.close()
        time.sleep(0.3)
    raise TimeoutError('QMP socket never appeared')


class Rsp:
    def __init__(self, port):
        self.s = socket.create_connection(('127.0.0.1', port), timeout=20)
        self.s.settimeout(20)
        self.cmd(b'qSupported:multiprocess+;swbreak+;hwbreak+')
        self.cmd(b'qemu.PhyMemMode:1')
        # Connecting stops the VM; make sure we are in a known stop state.
        self.cmd(b'?')

    def _recv(self):
        buf = b''
        while True:
            c = self.s.recv(1)
            if not c:
                raise RuntimeError('gdbstub closed')
            if c == b'$':
                while True:
                    d = self.s.recv(1)
                    if d == b'#':
                        break
                    buf += d
                self.s.recv(2)
                self.s.sendall(b'+')
                return buf
            if c == b'\x03':
                continue

    def cmd(self, payload):
        cks = sum(payload) & 0xFF
        self.s.sendall(b'$' + payload + b'#' + ('%02x' % cks).encode())
        return self._recv()

    def read(self, addr, length):
        out = bytearray()
        while len(out) < length:
            n = min(0x1000, length - len(out))
            r = self.cmd(b'm%x,%x' % (addr + len(out), n))
            if not r or r[:1] in (b'E', b'-'):
                raise RuntimeError('read failed at 0x%X: %r' % (addr + len(out), r[:20]))
            out += bytes.fromhex(r.decode())
        return bytes(out)

    def write(self, addr, data):
        return self.cmd(b'M%x,%x:%s' % (addr, len(data), data.hex().encode()))

    def cont(self):
        self.s.sendall(b'$c#63')

    def stop(self):
        self.s.sendall(b'\x03')
        return self._recv()

    def close(self):
        try:
            self.cmd(b'D')
        except Exception:
            pass
        try:
            self.s.close()
        except OSError:
            pass


def find_all(buf, pat):
    out, i = [], buf.find(pat)
    while i >= 0:
        out.append(i)
        i = buf.find(pat, i + 1)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('tag')
    ap.add_argument('--wait', type=float, default=100)
    ap.add_argument('--patch', type=int, default=None)
    ap.add_argument('--gdb-port', type=int, default=1236)
    ap.add_argument('--scan', action='append', default=[],
                    help='phys_start:length, repeatable; default targeted windows')
    ap.add_argument('--screen', action='store_true')
    args = ap.parse_args()

    scans = []
    for item in args.scan:
        a, b = (int(x, 0) for x in item.split(':'))
        scans.append((a, b))
    if not scans:
        scans = [(0x1_0F000000, 0x0A00000),   # likely eep / shared window
                 (0x1_0F900000, 0x0020000),
                 (0x1_0F870000, 0x0020000)]

    OUT.joinpath('logs').mkdir(parents=True, exist_ok=True)
    sock = Path('/tmp/qmp-%s.sock' % args.tag)
    if sock.exists():
        sock.unlink()
    env = dict(os.environ,
               S5M2_LOG=str(OUT / 'logs' / ('%s-uart.log' % args.tag)),
               S5M2_TIMEOUT='0')
    cmd = [str(REPO / 'emulator/run.sh'), '--display', 'none',
           '--nand-raw', str(NAND),
           '--rtos', str(X27 / 'rtos_x27.bin'),
           '--rtos-lz4', str(APP),
           '--kernel', str(X27 / 'kernel_x27.img'),
           '--dtb', str(X27 / 'dtb_x27_cam.dtb'),
           '--rootfs1', str(X27 / 'rfs1_x27.image'),
           '--rootfs2', str(X27 / 'rfs2_x27.image'),
           '--qemu-args', '-monitor', 'none',
           '-qmp', 'unix:%s,server=on,wait=off' % sock,
           '-gdb', 'tcp:127.0.0.1:%d' % args.gdb_port,
           '--camera-ui']
    log = open(str(OUT / 'logs' / ('%s-qemu.log' % args.tag)), 'wb')
    proc = subprocess.Popen(cmd, cwd=str(REPO), env=env, stdout=log,
                            stderr=subprocess.STDOUT, start_new_session=True)
    try:
        qsock = connect(sock, time.monotonic() + 90, proc)
        with qsock, qsock.makefile('rwb', buffering=0) as stream:
            qmp(stream, 'qmp_capabilities')
            print('booted; waiting %.0f s' % args.wait, flush=True)
            time.sleep(args.wait)
            print('status', qmp(stream, 'query-status'), flush=True)
            rsp = Rsp(args.gdb_port)
            hits = []
            for start, length in scans:
                print('scan 0x%X + 0x%X' % (start, length), flush=True)
                step = 0x100000
                a = start
                while a < start + length:
                    n = min(step, start + length - a)
                    try:
                        blob = rsp.read(a, n)
                    except Exception as exc:
                        print('  skip 0x%X: %s' % (a, exc), flush=True)
                        a += n
                        continue
                    for off in find_all(blob, SIG):
                        hits.append(a + off)
                        print('HIT eep-base=0x%X' % (a + off - 0x5D80), flush=True)
                    a += n
            print('hits:', [hex(h) for h in hits], flush=True)
            for pa in hits:
                eep = pa - 0x5D80
                raw = rsp.read(eep, 0x20000)
                def u16(o):
                    return int.from_bytes(raw[o:o + 2], 'little')
                print('  base=0x%X 56A0=%d 5DAE=%d 5DB0=%d 5DB2=%d 5DB8=%d AD72=%d'
                      % (eep, u16(0x56A0), u16(0x5DAE), u16(0x5DB0), u16(0x5DB2),
                         u16(0x5DB8), u16(0xAD72)), flush=True)
            if args.patch is not None and hits:
                for pa in hits:
                    eep = pa - 0x5D80
                    reply = rsp.write(eep + 0x56A0, struct.pack('<H', args.patch))
                    print('write 0x%X <- %d reply=%r' % (eep + 0x56A0, args.patch, reply), flush=True)
                rsp.cont()
                time.sleep(2.0)
                rsp.stop()
                for pa in hits:
                    eep = pa - 0x5D80
                    back = rsp.read(eep + 0x56A0, 2)
                    print('readback-after-continue base=0x%X 56A0=%d'
                          % (eep, int.from_bytes(back, 'little')), flush=True)
            rsp.cont()
            rsp.close()
            if args.screen:
                path = OUT / 'shots' / ('%s.ppm' % args.tag)
                qmp(stream, 'screendump', filename=str(path), format='ppm')
                print('screen ->', path, flush=True)
    finally:
        proc.terminate()
        try:
            proc.wait(timeout=8)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()
        log.close()
    print('== %s done rc=%s' % (args.tag, proc.returncode), flush=True)


if __name__ == '__main__':
    main()
