#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""af_probe5.py -- boot the S5M2X V2.7 model with -S, patch the RTOS payload
descriptor to the V2.7 sizes (the QEMU build hardcodes V3.7 sizes), then run
and locate the eep AF block.

Descriptor: lowram + 0x80100 = PA 0x400080100
  +0 u32 unpacked size   0x227C200 (36,160,000)
  +4 u32 packed size     0xE1942B  (14,782,507)
  +8 u8  0
"""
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
APP = Path('/home/<user>/emus5m2x/06_compress_pr.v27x.lz4')
DESC = 0x400080100
UNPACKED = 0x227C200
PACKED = 0xE1942B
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


def connect(path, deadline, proc):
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

    def read(self, addr, length):
        r = self.cmd(b'm%x,%x' % (addr, length))
        if not r or r[:1] in (b'E', b'-'):
            return None
        return bytes.fromhex(r.decode())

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
        self.s.close()


def find_all(buf, pat):
    out, i = [], buf.find(pat)
    while i >= 0:
        out.append(i)
        i = buf.find(pat, i + 1)
    return out


def main():
    tag = sys.argv[1] if len(sys.argv) > 1 else 'afq8'
    wait = float(sys.argv[2]) if len(sys.argv) > 2 else 100
    patch = int(sys.argv[3]) if len(sys.argv) > 3 else 65
    port = 1248
    OUT.joinpath('logs').mkdir(parents=True, exist_ok=True)
    sock = Path('/tmp/qmp-%s.sock' % tag)
    if sock.exists():
        sock.unlink()
    env = dict(os.environ,
               S5M2_LOG=str(OUT / 'logs' / ('%s-uart.log' % tag)),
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
           '--qemu-args', '-monitor', 'none', '-S',
           '-qmp', 'unix:%s,server=on,wait=off' % sock,
           '-gdb', 'tcp:127.0.0.1:%d' % port,
           '--camera-ui']
    log = open(str(OUT / 'logs' / ('%s-qemu.log' % tag)), 'wb')
    proc = subprocess.Popen(cmd, cwd=str(REPO), env=env, stdout=log,
                            stderr=subprocess.STDOUT, start_new_session=True)
    try:
        qsock = connect(sock, time.monotonic() + 60, proc)
        with qsock, qsock.makefile('rwb', buffering=0) as stream:
            qmp(stream, 'qmp_capabilities')
            rsp = Rsp(port)
            print('phy', rsp.cmd(b'Qqemu.PhyMemMode:1'), flush=True)
            before = rsp.read(DESC, 9)
            print('descriptor before:', before.hex() if before else None, flush=True)
            print('write desc', rsp.write(DESC, struct.pack('<II', UNPACKED, PACKED) + b'\x00'), flush=True)
            after = rsp.read(DESC, 9)
            print('descriptor after :', after.hex() if after else None, flush=True)
            rsp.cont()
            print('continued; waiting %.0f s' % wait, flush=True)
            time.sleep(wait)
            print('status', qmp(stream, 'query-status'), flush=True)
            osd = qmp(stream, 'human-monitor-command',
                      **{'command-line': 'xp /6wx 0x4212D9F40'})
            print('OSD:', osd.strip(), flush=True)
            shot = OUT / 'shots' / ('%s.ppm' % tag)
            qmp(stream, 'screendump', filename=str(shot), format='ppm')
            print('screen ->', shot, flush=True)

            rsp.stop()
            rsp.cmd(b'Qqemu.PhyMemMode:1')
            hits = []
            for start in (0x10F000000, 0x40F000000):
                print('scan 0x%X + 16MiB' % start, flush=True)
                for k in range(16):
                    a = start + k * 0x100000
                    blob = rsp.read(a, 0x100000)
                    if blob:
                        for off in find_all(blob, SIG):
                            hits.append(a + off)
                            print('HIT base=0x%X' % (a + off - 0x5D80), flush=True)
            print('hits', [hex(h) for h in hits], flush=True)
            for pa in hits:
                base = pa - 0x5D80
                data = rsp.read(base + 0x56A0, 8)
                print('base=0x%X 56A0=%d 5DAE=%d' % (
                    base, int.from_bytes(data[:2], 'little'),
                    int.from_bytes(rsp.read(base + 0x5DAE, 2), 'little')), flush=True)
                print('write', rsp.write(base + 0x56A0, struct.pack('<H', patch)), flush=True)
                print('readback', int.from_bytes(rsp.read(base + 0x56A0, 2), 'little'), flush=True)
            rsp.cont()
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
