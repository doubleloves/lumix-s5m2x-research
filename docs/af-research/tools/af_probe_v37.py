#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""af_probe_v37.py -- same runtime probe as af_probe4, but on the stock
S5M2 V3.7 model (which reaches the 960x640 UI reliably).  Used to verify the
method and the eep location/value on a sibling firmware when the S5M2X model
does not reach the camera UI.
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
    tag = sys.argv[1] if len(sys.argv) > 1 else 'v37probe'
    wait = float(sys.argv[2]) if len(sys.argv) > 2 else 60
    patch = int(sys.argv[3]) if len(sys.argv) > 3 else 65
    gdb_port = 1247
    OUT.joinpath('logs').mkdir(parents=True, exist_ok=True)
    sock = Path('/tmp/qmp-%s.sock' % tag)
    if sock.exists():
        sock.unlink()
    env = dict(os.environ,
               S5M2_LOG=str(OUT / 'logs' / ('%s-uart.log' % tag)),
               S5M2_TIMEOUT='0', S5M2_GPU_VG='gc355', S5M2_LENS_GPIO='4')
    cmd = [str(REPO / 'emulator/run.sh'), '--display', 'none',
           '--qemu-args', '-monitor', 'none',
           '-qmp', 'unix:%s,server=on,wait=off' % sock,
           '-gdb', 'tcp:127.0.0.1:%d' % gdb_port,
           '--camera-ui']
    log = open(str(OUT / 'logs' / ('%s-qemu.log' % tag)), 'wb')
    proc = subprocess.Popen(cmd, cwd=str(REPO), env=env, stdout=log,
                            stderr=subprocess.STDOUT, start_new_session=True)
    try:
        qsock = connect(sock, time.monotonic() + 60, proc)
        with qsock, qsock.makefile('rwb', buffering=0) as stream:
            qmp(stream, 'qmp_capabilities')
            print('booted; waiting %.0f s' % wait, flush=True)
            time.sleep(wait)
            osd = qmp(stream, 'human-monitor-command',
                      **{'command-line': 'xp /6wx 0x4212D9F40'})
            print('OSD:', osd.strip(), flush=True)

            def key(qcode):
                for down in (True, False):
                    qmp(stream, 'input-send-event', events=[
                        {'type': 'key', 'data': {'key': {'type': 'qcode', 'data': qcode},
                                                 'down': down}}])
                    if down:
                        time.sleep(0.15)
                time.sleep(1.0)

            # First-time setup: timezone -> clock -> lens prompt -> viewfinder.
            for q in ('ret', 'ret', 'ret'):
                key(q)
            qmp(stream, 'input-send-event', events=[
                {'type': 'btn', 'data': {'button': 'wheel-up', 'down': True}}])
            time.sleep(0.15)
            qmp(stream, 'input-send-event', events=[
                {'type': 'btn', 'data': {'button': 'wheel-up', 'down': False}}])
            time.sleep(0.8)
            for q in ('ret', 'ret', 'ret'):
                key(q)
            time.sleep(2.0)
            print('after keys OSD:', qmp(stream, 'human-monitor-command',
                  **{'command-line': 'xp /6wx 0x4212D9F40'}).strip(), flush=True)
            shot = OUT / 'shots' / ('%s.ppm' % tag)
            qmp(stream, 'screendump', filename=str(shot), format='ppm')
            print('screen ->', shot, flush=True)
            rsp = Rsp(gdb_port)
            print('phy', rsp.cmd(b'Qqemu.PhyMemMode:1'), flush=True)
            hits = []
            for start in (0x10F000000, 0x40F000000, 0x400000000, 0x420000000):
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
                print('write', rsp.cmd(b'M%x,2:%s' % (base + 0x56A0,
                      struct.pack('<H', patch).hex().encode())), flush=True)
                back = rsp.read(base + 0x56A0, 2)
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
