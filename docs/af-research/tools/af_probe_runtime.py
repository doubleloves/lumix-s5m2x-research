#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""af_probe_runtime.py -- boot S5M2X V2.7 in the QEMU model, locate the eep AF
parameter block in guest RAM, optionally patch +0x56A0 at runtime, read it back.

Run on the emulator host (192.168.5.209).  This is a *memory-level* verification
only: it proves which value the firmware's eep buffer holds.  It does not prove
that AF runs (IAFPTSK is still blocked, see report 227).

  python3 af_probe_runtime.py afp1 --wait 100 --scan 0x40000000:0x180000000
  python3 af_probe_runtime.py afp2 --wait 100 --patch 65
"""
import argparse
import json
import re
import socket
import subprocess
import sys
import time
from pathlib import Path

REPO = Path('/home/<user>/s5m2-emulator')
OUT = Path('/home/<user>/emus5m2x')
SCRATCH = Path('/tmp/s5m2-afprobe.bin')
X27 = Path('/home/<user>/emus5m2x/x27')
NAND = Path('/home/<user>/emus5m2x/nand/s5m2x-pristine.raw')
APP = Path('/home/<user>/emus5m2x/06_compress_pr.v27x.bin')

# 96 bytes at 18_eep_fix.bin +0x5D80 (u16[8] step table and neighbours)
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
            sock = socket.socket(socket.AF_UNIX)
            try:
                sock.settimeout(max(0.5, min(20, deadline - time.monotonic())))
                sock.connect(str(path))
                return sock
            except OSError:
                sock.close()
        time.sleep(0.3)
    raise TimeoutError('QMP socket %s never appeared' % path)


def read_phys(stream, address, length):
    qmp(stream, 'pmemsave', val=address, size=length, filename=str(SCRATCH))
    return SCRATCH.read_bytes()


def find_all(buf, pat):
    out, i = [], buf.find(pat)
    while i >= 0:
        out.append(i)
        i = buf.find(pat, i + 1)
    return out


class Rsp:
    """Minimal GDB remote-serial-protocol client, physical-memory mode."""

    def __init__(self, port):
        self.s = socket.create_connection(('127.0.0.1', port), timeout=15)
        self.s.settimeout(15)
        self.s.sendall(b'qSupported:multiprocess+;swbreak+;hwbreak+')
        self._recv()
        self.cmd(b'qemu.PhyMemMode:1')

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

    def write(self, addr, data):
        reply = self.cmd(b'M%x,%x:%s' % (addr, len(data), data.hex().encode()))
        return reply

    def close(self):
        try:
            self.s.close()
        except OSError:
            pass


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('tag')
    ap.add_argument('--wait', type=float, default=100)
    ap.add_argument('--scan', default='0x40000000:0x1c0000000',
                    help='phys_start:phys_end')
    ap.add_argument('--chunk', type=lambda x: int(x, 0), default=0x10000000)
    ap.add_argument('--patch', type=int, default=None,
                    help='new u16 for eep+0x56A0 (e.g. 65)')
    ap.add_argument('--gdb-port', type=int, default=1235)
    ap.add_argument('--screen', action='store_true')
    args = ap.parse_args()

    OUT.joinpath('logs').mkdir(parents=True, exist_ok=True)
    sock = Path('/tmp/qmp-%s.sock' % args.tag)
    if sock.exists():
        sock.unlink()
    start, end = (int(x, 0) for x in args.scan.split(':'))
    env = dict(__import__('os').environ,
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
    hits = []
    try:
        stream_sock = connect(sock, time.monotonic() + 90, proc)
        with stream_sock, stream_sock.makefile('rwb', buffering=0) as stream:
            qmp(stream, 'qmp_capabilities')
            print('booted; waiting %.0f s' % args.wait, flush=True)
            time.sleep(args.wait)
            print('status', qmp(stream, 'query-status'), flush=True)
            base = 0
            addr = start
            while addr < end:
                n = min(args.chunk, end - addr)
                try:
                    blob = read_phys(stream, addr, n)
                except Exception as exc:  # hole or QMP error
                    print('  skip 0x%X (%s)' % (addr, exc), flush=True)
                    addr += n
                    continue
                for off in find_all(blob, SIG):
                    pa = addr + off
                    hits.append(pa)
                    print('HIT eep-base=0x%X' % (pa - 0x5D80), flush=True)
                addr += n
            print('hits:', [hex(h) for h in hits], flush=True)
            for pa in hits:
                eep = pa - 0x5D80
                raw = read_phys(stream, eep, 0x20000)
                def u16(o):
                    return int.from_bytes(raw[o:o + 2], 'little')
                print('  base=0x%X 56A0=%d 5DAE=%d 5DB0=%d 5DB2=%d 5DB8=%d AD72=%d'
                      % (eep, u16(0x56A0), u16(0x5DAE), u16(0x5DB0), u16(0x5DB2),
                         u16(0x5DB8), u16(0xAD72)), flush=True)
            if args.patch is not None and hits:
                rsp = Rsp(args.gdb_port)
                import struct
                for pa in hits:
                    eep = pa - 0x5D80
                    reply = rsp.write(eep + 0x56A0, struct.pack('<H', args.patch))
                    print('write 0x%X <- %d reply=%r' % (eep + 0x56A0, args.patch, reply), flush=True)
                rsp.close()
                time.sleep(1.0)
                for pa in hits:
                    eep = pa - 0x5D80
                    back = read_phys(stream, eep + 0x56A0, 2)
                    print('readback base=0x%X 56A0=%d' % (eep, int.from_bytes(back, 'little')), flush=True)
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
        if SCRATCH.exists():
            SCRATCH.unlink()
    print('== %s done rc=%s' % (args.tag, proc.returncode), flush=True)


if __name__ == '__main__':
    main()
