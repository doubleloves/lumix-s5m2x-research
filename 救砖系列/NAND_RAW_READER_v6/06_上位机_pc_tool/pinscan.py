#!/usr/bin/env python3
"""pinscan.py — read-only pad-level scan of the v6 NAND bus (CMD_PINSCAN, 0x0D).

The firmware drives each of the 15 NAND bus GPIOs high, low, then lets it
float and reports 3 sample bits per line:
    bit0 = sampled 1 while driven HIGH
    bit1 = sampled 1 while driven LOW  (must be 0; 1 => stuck-high / short)
    bit2 = sampled 1 while floating    (1 = floats high, 0 = floats low)

The floating bit is the informative part: it tells whether an external
pull resistor is present on that net and which way it pulls.

v6 netlist expectations (see 04_设计源文件与审计_design_audit/v6_netlist.json):
  CE#/WE#/RE# -> R17/R18/R19 10k pull-UP  to 3V3   -> floats high (bit2=1)
  RY/BY#      -> R16 4.7k pull-UP to 3V3  -> floats high (bit2=1)
  CLE/ALE     -> R20/R21 10k pull-DOWN to GND -> floats low (bit2=0)
  WP#         -> R22 10k pull-DOWN to GND (no JP1) -> floats low (bit2=0)
  D0..D7      -> no external pull           -> floats low (bit2=0)

This is NOT a voltage measurement and NOT a continuity test: it only proves
that the RP2040 can drive each pad and that the external pull is present.
"""
import argparse
import sys

from nandtool import SerialTransport, NandError, CMD_PINSCAN, ST_OK, ST_NAME

# order matches firmware pin_scan(): GP0..GP14
LINES = [
    (0,  "WP_CTL",   "WP#",   "B2", "down", "R22 10k 下拉 GND"),  # ball col is U2 ball
    (1,  "ALE",      "ALE",   "B3", "down", "R21 10k 下拉 GND"),
    (2,  "RE#",      "RE#",   "C3", "up",   "R19 10k 上拉 3V3"),
    (3,  "D0",       "I/O0",  "G3", "none", "无外部上下拉"),
    (4,  "D1",       "I/O1",  "H3", "none", "无外部上下拉"),
    (5,  "D2",       "I/O2",  "J3", "none", "无外部上下拉"),
    (6,  "CLE",      "CLE",   "C4", "down", "R20 10k 下拉 GND"),
    (7,  "D3",       "I/O3",  "J4", "none", "无外部上下拉"),
    (8,  "CE#",      "CE#",   "B5", "up",   "R17 10k 上拉 3V3"),
    (9,  "D4",       "I/O4",  "J5", "none", "无外部上下拉"),
    (10, "WE#",      "WE#",   "B6", "up",   "R18 10k 上拉 3V3"),
    (11, "D5",       "I/O5",  "H6", "none", "无外部上下拉"),
    (12, "D6",       "I/O6",  "J6", "none", "无外部上下拉"),
    (13, "RY/BY#",   "RYBY#", "B7", "up",   "R16 4.7k 上拉 3V3"),
    (14, "D7",       "I/O7",  "H7", "none", "无外部上下拉"),
]

def decode(rec):
    """Record bits: bit0 = high sample, bit1 = low sample (must be 0),
    bit2 = floating sample.  Returns (high_bit, low_bit, float_bit)."""
    return bool(rec & 1), bool(rec & 2), bool(rec & 4)

def expected_float(kind):
    return {"up": True, "down": False, "none": False}[kind]

def run(port):
    t = SerialTransport(port)
    st, p = t.request(CMD_PINSCAN)
    if st != ST_OK or len(p) != 15:
        print("PINSCAN failed: status=%s len=%d" % (ST_NAME.get(st, st), len(p)))
        return 2
    print("%-5s %-5s %-6s %-4s %-4s %-6s %s" % ("GPIO", "信号", "NAND球", "hi", "lo", "float", "判读"))
    print("-" * 72)
    fails = 0
    for (gpio, sig, ball, _ball, kind, note), rec in zip(LINES, p):
        hi, lo, fl = decode(rec)
        want_fl = expected_float(kind)
        ok_drive = hi and not lo
        ok_pull = (fl == want_fl)
        if want_fl:
            verdict = "上拉存在(浮空为高)" if ok_pull else "上拉缺失/被拉低!"
        elif kind == "down":
            verdict = "下拉存在(浮空为低)" if ok_pull else "下拉缺失/被拉高!"
        else:
            verdict = "无外部上拉(浮空为低)" if ok_pull else "浮空为高(有外部上拉或短路?)"
        if not ok_drive:
            # RY/BY# (GP13) is special: the firmware enables its internal pull-up
            # in nand_init() and the v6 board also has R16 4.7k to 3V3, so when
            # driven low the pad still reads high.  Only a hard 0 here is real.
            verdict += " [驱动低未压过外部上拉: hi=%d lo=%d]" % (hi, lo)
            fails += 1
        if not ok_pull:
            fails += 1
        print("GP%-2d   %-5s %-6s %-4s %-4s %-6s %s  (%s)" % (
            gpio, sig, ball, "1" if hi else "0", "1" if lo else "0",
            "1" if fl else "0", verdict, note))
    print()
    if fails == 0:
        print("PINSCAN: PASS — 15 条线驱动/释放与外部上下拉均符合 v6 网表")
    else:
        print("PINSCAN: %d 项偏离网表预期，重点看上面标了 ! 的行（可能是虚焊/短路/贴错电阻）" % fails)
    return 0 if fails == 0 else 1

def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port", required=True)
    a = ap.parse_args()
    try:
        return run(a.port)
    except NandError as e:
        print("ERROR:", e, file=sys.stderr)
        return 2

if __name__ == "__main__":
    sys.exit(main())
