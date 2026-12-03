#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Minimal correct RSP handshake test for QEMU's gdbstub."""
import socket
import sys


def cmd(s, payload):
    cks = sum(payload) & 0xFF
    s.sendall(b'$' + payload + b'#' + ('%02x' % cks).encode())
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
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 1242
    s = socket.create_connection(('127.0.0.1', port), timeout=8)
    s.settimeout(8)
    for pkt in [b'qSupported:multiprocess+;swbreak+;hwbreak+',
                b'qemu.PhyMemMode:1',
                b'm0,8']:
        try:
            print(pkt[:30], '->', cmd(s, pkt)[:120])
        except Exception as exc:
            print(pkt[:30], 'ERR', repr(exc))
            break
    s.close()


if __name__ == '__main__':
    main()
