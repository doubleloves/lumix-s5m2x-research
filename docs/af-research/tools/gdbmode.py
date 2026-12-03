#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Probe QEMU gdbstub physical-memory mode semantics."""
import socket
import sys


def cmd(s, payload, timeout=8):
    cks = sum(payload) & 0xFF
    s.sendall(b'$' + payload + b'#' + ('%02x' % cks).encode())
    s.settimeout(timeout)
    buf = b''
    while True:
        c = s.recv(1)
        if not c:
            raise RuntimeError('closed')
        if c == b'$':
            while True:
                d = s.recv(1)
                if d == b'#':
                    break
                buf += d
            s.recv(2)
            s.sendall(b'+')
            return buf
        if c == b'\x03':
            continue


def main():
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 1243
    s = socket.create_connection(('127.0.0.1', port), timeout=8)
    for pkt in [b'qSupported:multiprocess+;swbreak+;hwbreak+',
                b'qemu.PhyMemMode:1',
                b'qemu.PhyMemMode',
                b'm40000000,8',
                b'm10f870000,8',
                b'm0,8']:
        try:
            print(pkt.decode(), '->', repr(cmd(s, pkt)))
        except Exception as exc:
            print(pkt.decode(), 'ERR', repr(exc))
            break
    s.close()


if __name__ == '__main__':
    main()
