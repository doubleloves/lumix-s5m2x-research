#!/usr/bin/env python3
"""pico_selftest.py — automated smoke/selftest of the v6 firmware on a Pico.

Run after flashing 05_固件_firmware/nand_reader_v6_pico.uf2 (BOOTSEL + drag .uf2).

    python3 pico_selftest.py --port /dev/tty.usbmodem...   # no wires needed
    python3 pico_selftest.py --diag                        # NAND fitted: read-only health check
    python3 pico_selftest.py --led                         # LED visual test

v6 pin map (firmware nand.h default), NOT the old v3/v5 GP0..GP14 order:
  GP0 WP_CTL, GP1 ALE, GP2 RE#, GP3 D0, GP4 D1, GP5 D2, GP6 CLE, GP7 D3,
  GP8 CE#, GP9 D4, GP10 WE#, GP11 D5, GP12 D6, GP13 RYBY#, GP14 D7
  LEDs: GP16 green / GP17 yellow / GP18 red.

What it proves:
  * firmware boots, USB-CDC enumerates, framing works (PING / INFO)
  * command error handling (unknown cmd / bad page -> BADPARAM)
  * status/reset/wp commands respond
  * --diag: CMD_DIAG flags / ID / status / sample
It does NOT prove NAND timing/electrical behaviour: that needs the real
NAND chip (ID = 98 DA 90 15 76) fitted.

--loopback is DISABLED for v6.  CMD_LOOP is hard-coded for the v3/v5 pin map
(drive GP0..6, read GP8..14); on v6 those pins are NAND bus signals
(WP/ALE/RE/D0/D1/D2/CLE vs CE/D4/WE/D5/D6/RYBY/D7).  Do NOT jumper GP0->GP8.
"""
import argparse, glob, struct, sys
from nandtool import (SerialTransport, CMD_PING, CMD_INFO, CMD_STATUS, CMD_RESET,
                      CMD_WP, CMD_READPAGE, CMD_LED, CMD_DIAG, ST_OK, ST_BADPARAM, ST_PROTECTED)

PING = b"NAND_RAW_READER v0.9"
EXPECT_INFO = (2176, 64, 2048)


def find_port(explicit=None):
    if explicit:
        return explicit
    for pat in ("/dev/cu.usbmodem*", "/dev/tty.usbmodem*", "/dev/ttyACM*"):
        m = sorted(glob.glob(pat))
        if m:
            return m[0]
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port")
    ap.add_argument("--loopback", action="store_true",
                    help="DISABLED for v6: CMD_LOOP is hard-coded for the v3/v5 pin map only")
    ap.add_argument("--led", action="store_true",
                    help="cycle LED colours; v6 carrier: red=GP18, green=GP16, yellow=GP17; "
                         "RP2040-Zero WS2812=GP16; standard Pico LED=GP25")
    ap.add_argument("--diag", action="store_true", help="run CMD_DIAG (NAND health check; needs NAND fitted)")
    a = ap.parse_args()
    if a.loopback:
        print("ERROR: --loopback is disabled for v6. CMD_LOOP drives GP0..6 / reads GP8..14, "
              "which is the old v3/v5 pin map; on v6 those are NAND bus pins. "
              "Do NOT jumper GP0->GP8.  Use id/diag/readpage instead.", file=sys.stderr)
        sys.exit(2)
    port = find_port(a.port)
    if not port:
        print("no USB-CDC port found (look for /dev/cu.usbmodem*); pass --port", file=sys.stderr)
        sys.exit(2)
    print("port:", port)

    t = SerialTransport(port)
    fails = 0

    def chk(name, ok, detail=""):
        nonlocal fails
        print(("PASS " if ok else "FAIL ") + name + (("  " + detail) if detail and not ok else ""))
        if not ok:
            fails += 1

    st, p = t.request(CMD_PING)
    chk("PING -> version string", st == ST_OK and p == PING, "%r" % p)

    st, p = t.request(CMD_INFO)
    ok = st == ST_OK and len(p) == 8 and struct.unpack("<HHI", p) == EXPECT_INFO
    chk("INFO -> 2176/64/2048", ok, "%r" % p)

    st, p = t.request(CMD_STATUS)
    chk("STATUS returns 1 byte", st == ST_OK and len(p) == 1, "%r st=%d" % (p, st))
    print("   status byte = 0x%02X (floating bus without NAND -> not meaningful)" % p[0] if p else "")

    st, p = t.request(0x7F)                       # unknown command
    chk("unknown command -> BADPARAM", st == ST_BADPARAM, "st=%d" % st)

    st, p = t.request(CMD_READPAGE, struct.pack("<IHHH", 0, 0, 0, 3000))
    chk("len>2176 -> BADPARAM", st == ST_BADPARAM, "st=%d" % st)

    st, p = t.request(CMD_READPAGE, struct.pack("<IHHH", 0, 64, 0, 16))
    chk("page=64 -> BADPARAM", st == ST_BADPARAM, "st=%d" % st)

    st, p = t.request(CMD_WP, b"\x01"); chk("WP on -> OK or PROTECTED (JP1 open)", st in (ST_OK, ST_PROTECTED), "st=%d" % st)
    st, p = t.request(CMD_WP, b"\x00"); chk("WP off -> OK", st == ST_OK, "st=%d" % st)
    st, p = t.request(CMD_RESET);   chk("RESET -> OK", st == ST_OK, "st=%d" % st)
    st, p = t.request(CMD_PING);    chk("PING after RESET", st == ST_OK and p == PING, "%r" % p)

    if a.led:
        import time as _time
        print("LED test: v6 载板=三颗灯 (红 GP18 / 绿 GP16 / 黄 GP17); "
              "RP2040-Zero WS2812=GP16; 普通 Pico 板载灯=GP25 单色")
        # 亮 1.5s / 灭 0.8s 各三次：普通 Pico 单色 LED 能看出闪 3 次；RP2040-Zero 能看出颜色
        for nm, rgb in (("红 RED", (0x60, 0, 0)), ("绿 GREEN", (0, 0x60, 0)), ("蓝 BLUE", (0, 0, 0x60))):
            st, _ = t.request(CMD_LED, bytes(rgb))
            print("  ->", nm, "亮 1.5 秒")
            _time.sleep(1.5)
            t.request(CMD_LED, bytes((0, 0, 0)))
            _time.sleep(0.8)
        st, _ = t.request(CMD_LED, bytes((0, 0, 0)))   # off; auto status resumes after 2 s idle
        chk("LED colour commands accepted", st == ST_OK, "st=%d" % st)
    else:
        print("SKIP LED visual test (加 --led 让它循环显示 红/绿/蓝)")

    if a.diag:
        st, p = t.request(CMD_DIAG)
        if st == ST_OK and len(p) == 15:
            fl = p[0]; id5 = p[1:6]; sta = p[6]; smp = p[7:15]
            print("DIAG flags=%02X id=%s status=%02X sample=%s" % (fl, " ".join("%02X" % x for x in id5), sta, " ".join("%02X" % x for x in smp)))
            chk("DIAG response", True)
            chk("DIAG ID matches 98 DA 90 15 76", bool(fl & 0x01), "flags=%02X" % fl)
            if fl & 0x01:
                print("   READ_OK=%s PAGE_FF=%s PAGE_00=%s STATUS_READY(I/O6)=%s" % (bool(fl & 0x08), bool(fl & 0x20), bool(fl & 0x40), bool(fl & 0x80)))
        else:
            chk("DIAG response", False, "st=%d len=%d" % (st, len(p)))

    print()
    print("PICO SELFTEST: %s (%d failure)" % ("PASS" if fails == 0 else "FAIL", fails))
    if fails == 0:
        print("→ 基础协议 OK。下一步：按 v6 pinmap 接上 NAND，`id` 应回 98 DA 90 15 76，再跑 --diag")
    sys.exit(0 if fails == 0 else 1)


if __name__ == "__main__":
    main()
