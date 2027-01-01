#!/usr/bin/env python3
"""S5M2X 本地模拟器 driver（自有 QMP 连接 + gdbstub 内存读写）。

用法：
  python3 work/round11/emu_s5m2x_drive.py --tag t1 --actions '[["wait",5],["shot","a"],["key","menu"],["wait",1],["shot","b"]]'
动作：
  ["wait", secs] / ["shot", name] / ["key", name] / ["read", hexaddr, hexlen]
  / ["gread", hexaddr, hexlen]  (gdbstub, physical)
  / ["gwrite", hexaddr, hexbytes]
  / ["peek", hexaddr, hexlen]   (alias of read)
"""
import argparse, json, os, re, shutil, socket, subprocess, sys, tempfile, time, struct
from pathlib import Path

BASE = Path('<user>/emu-s5m2x')
QEMU = BASE / 'build/qemu-system-aarch64'
NAND = BASE / 'aux/boot/s5m2x-loader1-console.raw'
LOADER1 = BASE / 'aux/boot/loader1.plain'
OUTROOT = Path('<workdir>/work/round11/emu_runs')


class QMP:
    def __init__(self, path, timeout=30):
        self.s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM); self.s.settimeout(timeout)
        deadline = time.time() + timeout
        while True:
            try:
                self.s.connect(str(path)); break
            except OSError:
                if time.time() > deadline: raise
                time.sleep(0.05)
        self.f = self.s.makefile('rwb'); self._read(); self.cmd('qmp_capabilities')

    def _read(self):
        while True:
            line = self.f.readline()
            if not line: raise EOFError('QMP closed')
            msg = json.loads(line)
            if 'event' in msg: continue
            return msg

    def cmd(self, name, **args):
        p = {'execute': name}
        if args: p['arguments'] = args
        self.f.write(json.dumps(p).encode() + b'\n'); self.f.flush()
        msg = self._read()
        if 'error' in msg: raise RuntimeError(f'QMP {name}: {msg["error"]}')
        return msg.get('return')

    def hmp(self, line, cpu=None):
        a = {'command-line': line}
        if cpu is not None: a['cpu-index'] = cpu
        return self.cmd('human-monitor-command', **a)

    def read(self, addr, size):
        with tempfile.NamedTemporaryFile(dir='/tmp', delete=False) as f:
            p = f.name
        self.cmd('pmemsave', val=addr, size=size, filename=p)
        d = Path(p).read_bytes(); os.unlink(p); return d

    def key(self, name):
        KEYS = {'half-shutter': 'spc', 'shutter': 'f', 'play': 'backspace', 'quick': 'tab',
                'menu': 'ret', 'display': 'd', 'back': 'esc', 'left': 'left',
                'right': 'right', 'up': 'up', 'down': 'down'}
        WHEEL = {'previous': 'wheel-up', 'next': 'wheel-down'}
        if name in KEYS:
            self.cmd('send-key', keys=[{'type': 'qcode', 'data': KEYS[name]}], **{'hold-time': 40})
        else:
            events = [{'type': 'btn', 'data': {'button': WHEEL[name], 'down': d}} for d in (True, False)]
            self.cmd('input-send-event', events=events)


def _ppm_title_sig(path):
    """顶部标题区粗粒度二值指纹（忽略高亮差异，用于认页）。"""
    data = Path(path).read_bytes()
    tokens = []; pos = 0
    while len(tokens) < 4:
        while data[pos:pos+1].isspace(): pos += 1
        s = pos
        while not data[pos:pos+1].isspace(): pos += 1
        tokens.append(data[s:pos])
    w = int(tokens[1]); pos += 1
    cw, ch = 32, 20
    bits = []
    for j in range(ch):
        for i in range(cw):
            sx = (w * i) // cw; sy = (640 * j) // ch
            px = pos + (sy * w + sx) * 3
            g = (data[px] + data[px+1] + data[px+2]) // 3
            bits.append(1 if g > 70 else 0)
    return bits


def _hamming(a, b):
    return sum(1 for x, y in zip(a, b) if x != y)


class GDB:
    """极简 gdbstub RSP 客户端（读/写物理内存）。"""
    def __init__(self, path, timeout=20):
        self.s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM); self.s.settimeout(timeout)
        deadline = time.time() + timeout
        while True:
            try:
                self.s.connect(str(path)); break
            except OSError:
                if time.time() > deadline: raise
                time.sleep(0.05)
        self.buf = b''

    def _send(self, body: bytes):
        ck = sum(body) & 0xff
        self.s.sendall(b'$' + body + b'#' + ('%02x' % ck).encode())

    def _pkt(self, timeout=15):
        # skip acks / noise until a packet
        self.s.settimeout(timeout)
        while True:
            if self.buf.startswith(b'+') or self.buf.startswith(b'-'):
                self.buf = self.buf[1:]; continue
            i = self.buf.find(b'$')
            if i < 0:
                self.buf += self.s.recv(65536); continue
            j = self.buf.find(b'#', i)
            if j < 0 or len(self.buf) < j + 3:
                self.buf += self.s.recv(65536); continue
            body = self.buf[i + 1:j]
            self.buf = self.buf[j + 3:]
            self.s.sendall(b'+')
            return body

    def cmd(self, body: bytes, timeout=15) -> bytes:
        self._send(body)
        return self._pkt(timeout)

    def phy(self):
        r = self.cmd(b'Qqemu.PhyMemMode:1')
        return r

    def read(self, addr: int, n: int) -> bytes:
        r = self.cmd(('m%x,%x' % (addr, n)).encode(), timeout=30)
        if r.startswith(b'E'): raise RuntimeError('gdb read ' + r[:20].decode('latin1'))
        return bytes.fromhex(r.decode())

    def cont(self):
        self._send(b'c')

    def intr(self):
        self.s.sendall(b'\x03')
        return self._pkt(timeout=15)

    def write(self, addr: int, data: bytes):
        r = self.cmd(('M%x,%x:' % (addr, len(data))).encode() + data.hex().encode(), timeout=20)
        if r != b'OK': raise RuntimeError('gdb write ' + r[:20].decode('latin1'))
        return r


def loader1_micon_profile(snapshot: Path) -> bytes:
    data = snapshot.read_bytes()
    reset_vector = struct.pack('<IIQ', 0x58000040, 0xd61f0000, 0x08200000)
    if len(data) < 0x98 or data[:len(reset_vector)] != reset_vector:
        raise SystemExit('micon SRAM capture does not look like 0x08400000')
    out = bytearray()
    for record, size in ((0x48, 3), (0x58, 23), (0x68, 3), (0x78, 3), (0x88, 3)):
        if data[record] != 1:
            raise SystemExit(f'missing cached Micon record at {record:#x}')
        (ptr,) = struct.unpack_from('<Q', data, record + 8)
        off = ptr - 0x08400000
        if not 0x98 <= off <= len(data) - size:
            raise SystemExit('Micon result outside the SRAM capture')
        out += data[off:off + size]
    return bytes(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--tag', default='drv')
    ap.add_argument('--actions', default='[["wait",5],["shot","a"]]')
    ap.add_argument('--seconds', type=float, default=600)
    ap.add_argument('--settle', type=float, default=8)
    ap.add_argument('--mode-dial', default='')
    ap.add_argument('--gdb', action='store_true')
    ap.add_argument('--nand', default=str(NAND))
    ap.add_argument('--card', default='')
    args = ap.parse_args()

    actions = json.loads(args.actions)
    out = OUTROOT / f'{args.tag}-{time.strftime("%H%M%S")}'
    out.mkdir(parents=True, exist_ok=True)
    work = Path(tempfile.mkdtemp(prefix='s5d-', dir='/tmp'))
    qmp_path = work / 'qmp'; gdb_path = work / 'gdb'

    env = {k: v for k, v in os.environ.items() if not k.startswith('S5M2_')}
    profile = work / 'micon.bin'
    profile.write_bytes(loader1_micon_profile(BASE / 'aux/m1/s5m2_sram_08400000.bin'))
    env.update(S5M2_LOADER1_MICON=str(profile),
               S5M2_LOADER1_BOARD='1', S5M2_NAND_CMD='1', S5M2_NAND_RAW=args.nand,
               S5M2_NAND_TRACE='1', S5M2_NAND_TRACE_MAX='6000', S5M2_LOADER1_CONTROL='1',
               S5M2_LOADER1_DDR='1', S5M2_MICON='1', S5M2_LOADER1_MICON_STATUS='000000',
               S5M2_DISP='1', S5M2_GPU_VG='gc355', S5M2_I2C='1', S5M2_KEYS='1',
               S5M2_BIS_SPI='1', S5M2_SENSOR_SYNC='1',
               S5M2_BOOTROM='1', S5M2_BOOTROM_STUB=str(BASE / 'aux/m1/rom_stub.bin'),
               S5M2_BOOT_AREA=str(LOADER1))
    if args.mode_dial: env['S5M2_MODE_DIAL'] = args.mode_dial

    qemu = [str(QEMU), '-M', 's5m2', '-m', '4041M', '-smp', '4', '-display', 'none',
            '-monitor', 'none', '-serial', 'stdio', '-S', '-no-reboot', '-snapshot',
            '-qmp', f'unix:{qmp_path},server=on,wait=off']
    if args.gdb: qemu += ['-gdb', f'unix:{gdb_path},server=on,wait=off']
    if args.card: qemu += ['-drive', f'if=sd,index=0,file={args.card},format=raw']
    qemu += ['-d', 'unimp', '-D', str(out / 'qemu.log')]

    uart = (out / 'uart.log').open('wb')
    proc = subprocess.Popen(qemu, cwd=str(work), env=env,
                            stdin=subprocess.DEVNULL, stdout=uart, stderr=uart)
    (out / 'cmdline.txt').write_text(' '.join(qemu) + '\n')
    try:
        q = QMP(qmp_path); q.cmd('cont')
        t0 = time.time()
        while time.time() - t0 < 120:
            txt = (out / 'uart.log').read_bytes()
            if b'bootup done' in txt: break
            time.sleep(0.3)
        print('boot marker after %.1fs' % (time.time() - t0))
        time.sleep(args.settle)
        g = None  # gdbstub 连接会停住 VM —— 惰性：第一次 gread/gwrite 才连
        for i, act in enumerate(actions):
            op = act[0]
            if op == 'wait': time.sleep(float(act[1]))
            elif op == 'shot':
                q.cmd('screendump', filename=str(out / f'{act[1]}.ppm'))
                print('shot', act[1])
            elif op == 'key':
                q.key(act[1]); time.sleep(0.4 if act[1] not in ('left','right','up','down') else 0.25)
                print('key', act[1])
            elif op == 'read':
                a = int(act[1], 16); n = int(act[2], 16)
                d = q.read(a, n); print('read %#x(%d): %s' % (a, n, d.hex()))
            elif op == 'gread':
                if g is None: g = GDB(gdb_path); print('gdb phy mode:', g.phy())
                a = int(act[1], 16); n = int(act[2], 16)
                d = g.read(a, n); print('gread %#x(%d): %s' % (a, n, d.hex()))
            elif op == 'gwrite':
                if g is None: g = GDB(gdb_path); print('gdb phy mode:', g.phy())
                a = int(act[1], 16); data = bytes.fromhex(act[2])
                g.write(a, data); print('gwrite %#x %s' % (a, data.hex()))
            elif op == 'seek':
                # ["seek", "<md5_prefix>", "<key>", maxn] — 连按 key 直到截图 md5 命中
                import hashlib
                target, k, n = act[1], act[2], int(act[3])
                found = False
                probe = out / '_probe.ppm'
                for i in range(n):
                    q.cmd('screendump', filename=str(probe))
                    h = hashlib.md5(probe.read_bytes()).hexdigest()
                    if h.startswith(target):
                        print('seek hit %s at step %d' % (target, i)); found = True; break
                    q.key(k); time.sleep(0.5)
                if not found:
                    print('seek MISS', target, 'last', h[:8])
            elif op == 'seekimg':
                # ["seekimg", "<ref.ppm>", "<key>", n] — 按标题区像素指纹找目标页
                ref, k, n = act[1], act[2], int(act[3])
                rb = _ppm_title_sig(ref); probe = out / '_probe.ppm'; hit = False
                for i in range(n):
                    q.cmd('screendump', filename=str(probe))
                    d = _hamming(_ppm_title_sig(probe), rb)
                    print('  seekimg', i, 'dist', d)
                    if d <= 15:
                        print('seekimg hit at', i); hit = True; break
                    q.key(k); time.sleep(0.5)
                if not hit: print('seekimg MISS')
            elif op == 'keyh':
                # ["keyh", name, holdms] — 长按
                K = {'shutter': 'f', 'half-shutter': 'spc', 'menu': 'ret', 'display': 'd', 'back': 'esc',
                     'quick': 'tab', 'play': 'backspace', 'left': 'left', 'right': 'right', 'up': 'up', 'down': 'down'}
                q.cmd('send-key', keys=[{'type': 'qcode', 'data': K[act[1]]}], **{'hold-time': int(act[2])})
                time.sleep(0.5); print('keyh', act[1], act[2])
            elif op == 'step':
                # ["step", "<key>", maxn] — 按 key 直到屏幕 md5 变化（丢键就重按；变了停）
                import hashlib
                k, n = act[1], int(act[2]); probe = out / '_probe.ppm'
                q.cmd('screendump', filename=str(probe))
                prev = hashlib.md5(probe.read_bytes()).hexdigest()
                for i in range(n):
                    q.key(k); time.sleep(0.5)
                    q.cmd('screendump', filename=str(probe))
                    h = hashlib.md5(probe.read_bytes()).hexdigest()
                    if h != prev:
                        print('step %s changed -> %s (try %d)' % (k, h[:8], i)); break
                else:
                    print('step %s no change after %d' % (k, n))
            elif op == 'gcont':
                g.cont(); print('gcont'); time.sleep(0.8); print('status after gcont:', q.cmd('query-status'))
            elif op == 'gstop':
                r = g.intr(); print('gstop', r[:60])
            elif op == 'qkey':
                q.cmd('send-key', keys=[{'type': 'qcode', 'data': act[1]}], **{'hold-time': 60})
                time.sleep(0.4); print('qkey', act[1])
            elif op == 'zbrk':
                a = int(act[1], 16); print('zbrk', g.cmd(b'Z0,%x,4' % a))
            elif op == 'grunwait':
                g._send(b'c')
                try: print('grunwait stop:', g._pkt(timeout=5)[:120])
                except Exception as e: print('grunwait timeout:', e)
            elif op == 'zwatch':
                a = int(act[1], 16); print('zwatch', g.cmd(b'Z2,%x,4' % a))
            elif op == 'preg':
                print('preg', act[1], g.cmd(('p%s' % act[1]).encode()))
            elif op == 'hmp':
                print('hmp', act[1], '=>', (q.hmp(act[1]) or '')[:400].replace('\n', ' | '))
            else: print('unknown action', act)
    finally:
        try: proc.terminate(); proc.wait(timeout=5)
        except Exception: proc.kill()
        uart.close(); shutil.rmtree(work, ignore_errors=True)
    print('OUT', out)


if __name__ == '__main__':
    main()
