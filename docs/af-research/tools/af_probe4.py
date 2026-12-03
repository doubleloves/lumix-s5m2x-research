#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""af_probe4.py -- boot, confirm camera UI, scan two 16 MiB hiram windows for
the eep AF signature, print candidate bases and +0x56A0.

Also tries the RTOS virtual address on CPU1 (no physical mode) as a fallback.
"""
import argparse
import json
import os
import socket
import struct
import subprocess
import time
from pathlib import Path

REPO = Path('/home/<user>/s5m2-emulator')
OUT = Path('/home/<user>/emus5m2x')
X27 = Path('/home/<user>/emus5m2x/x27')
NAND = Path('/home/<user>/emus5m2x/nand/s5m2x-pristine.raw')
APP = Path('/home/<user>/emus5m2x/06_compress_pr.v27x.lz4')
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
        r = json.loads(line)
        if 'return' in r:
            return r['return']
        if 'error' in r:
            raise RuntimeError(r['error'])


def qmp_connect(path, deadline, proc):
    while time.monotonic() < deadline:
        if proc.poll() is not None:
            raise RuntimeError('QEMU exited')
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

    def _recv(self):
        buf = b''
        while True:
            c = self.s.recv(1)
            if not c:
                raise RuntimeError('closed')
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
        self.s.sendall(b'$' + payload + b'#' + ('%02x' % (sum(payload) & 0xFF)).encode())
        return self._recv()

    def phy(self):
        return self.cmd(b'Qqemu.PhyMemMode:1')

    def read(self, addr, length):
        r = self.cmd(b'm%x,%x' % (addr, length))
        if not r or r[:1] in (b'E', b'-'):
            return None, r
        return bytes.fromhex(r.decode()), r

    def close(self):
        try:
            self.cmd(b'D')
        except Exception:
            pass
        self.s.close()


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
    ap.add_argument('--gdb-port', type=int, default=1246)
    ap.add_argument('--patch', type=int, default=None)
    args = ap.parse_args()

    OUT.joinpath('logs').mkdir(parents=True, exist_ok=True)
    sock = Path('/tmp/qmp-%s.sock' % args.tag)
    if sock.exists():
        sock.unlink()
    env = dict(os.environ,
               S5M2_LOG=str(OUT / 'logs' / ('%s-uart.log' % args.tag)),
               S5M2_TIMEOUT='0', S5M2_RTOS_ANY='1',
               S5M2_GPU_VG='gc355', S5M2_LENS_GPIO='4')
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
        qsock = qmp_connect(sock, time.monotonic() + 90, proc)
        with qsock, qsock.makefile('rwb', buffering=0) as stream:
            qmp(stream, 'qmp_capabilities')
            print('booted; waiting %.0f s' % args.wait, flush=True)
            time.sleep(args.wait)
            print('status', qmp(stream, 'query-status'), flush=True)
            osd = qmp(stream, 'human-monitor-command',
                      **{'command-line': 'xp /6wx 0x4212D9F40'})
            print('OSD:', osd.strip(), flush=True)
            shot = OUT / 'shots' / ('%s.ppm' % args.tag)
            qmp(stream, 'screendump', filename=str(shot), format='ppm')
            print('screen ->', shot, flush=True)

            rsp = Rsp(args.gdb_port)
            rsp.phy()
            for base in (0x10F870000, 0x40F870000):
                head, _ = rsp.read(base, 32)
                print('HEAD 0x%X = %s' % (base, head.hex() if head else None), flush=True)
            hits = []
            for start in (0x10F000000, 0x40F000000):
                print('scan 0x%X + 16MiB' % start, flush=True)
                step = 0x100000
                for k in range(16):
                    a = start + k * step
                    blob, _ = rsp.read(a, step)
                    if blob:
                        for off in find_all(blob, SIG):
                            hits.append(a + off)
                            print('HIT base=0x%X' % (a + off - 0x5D80), flush=True)
            print('hits', [hex(h) for h in hits], flush=True)
            for pa in hits:
                base = pa - 0x5D80
                full, _ = rsp.read(base, 128)
                print('  base=0x%X head=%s' % (base, full.hex() if full else None), flush=True)
                data, _ = rsp.read(base + 0x56A0, 8)
                if data:
                    print('  56A0=%d 5DAE=%d' % (
                        int.from_bytes(data[:2], 'little'),
                        int.from_bytes(rsp.read(base + 0x5DAE, 2)[0], 'little')), flush=True)
                if args.patch is not None:
                    print('write', rsp.cmd(b'M%x,2:%s' % (base + 0x56A0,
                          struct.pack('<H', args.patch).hex().encode())), flush=True)
                    back, _ = rsp.read(base + 0x56A0, 2)
                    print('readback', int.from_bytes(back, 'little'), flush=True)
            rsp.close()
    finally:
        proc.terminate()
        try:
            proc.wait(timeout=8)
        except subprocess.TimeoutExpired:
            proc.kill()
            proc.wait()
        log.close()
    print('== done rc=%s' % proc.returncode, flush=True)


if __name__ == '__main__':
    main()
