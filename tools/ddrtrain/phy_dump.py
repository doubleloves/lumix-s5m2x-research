#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""phy_dump.py -- read-only DDR PHY register dump over service mode (04DA:2370).

What it reads (all inside the low 4 GiB, so the 32-bit 0x9B read is enough):

  timing  : 0x010150000 + 4*i , i = 0 .. 0x46   ( 71 words, low half )
            0x010950000 + 4*i , i = 0 .. 0x46   ( 71 words, high half )
  extra   : 0x01015011C + 4*i , i = 0 .. 0x1E4  (485 words, low half )
            0x01095011C + 4*i , i = 0 .. 0x1E4  (485 words, high half )
  image   : 0x010152000 + 4*i , i = 0 .. 0x901  (2306 words, low half )
            0x010952000 + 4*i , i = 0 .. 0x901  (2306 words, high half )

Rationale (report 243 §7.1):
  loader1 writes these blocks in quickboot (0x08204568-0x0820467C):
    - 0x10150000 / 0x10950000 : timing/config block (0x47 u16 each half)
    - 0x1015011C / 0x1095011C : extra params   (0x1E5 u16 each half)
    - 0x10152000 / 0x10952000 : 0x902-register image (0x902 u16 each half)
  The low/high windows are the two 16-bit halves of ONE 32-bit register file,
  i.e.  reg[i] = low[i] | high[i] << 16   (see 0x8204128).

Read-only: this tool never issues 0x9C (write) except inside common.write16,
which it does not call.  It does not touch flash/EEPROM.

Usage:
  python phy_dump.py --dry-run                 # print the plan, no device
  python phy_dump.py --stage timing            # 142 halfword reads
  python phy_dump.py --stage all --out out/phy # everything (~5724 reads)
"""
import argparse
import csv
import os
import sys
import time

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                "..", "dumpprep", "tools"))
import common  # noqa: E402


BLOCKS = {
    "probe":  [(0x010150000, 4, "low"), (0x010950000, 4, "high"),
               (0x010152000, 4, "low"), (0x010952000, 4, "high")],
    "timing": [(0x010150000, 0x47, "low"), (0x010950000, 0x47, "high")],
    "extra":  [(0x01015011C, 0x1E5, "low"), (0x01095011C, 0x1E5, "high")],
    "image":  [(0x010152000, 0x902, "low"), (0x010952000, 0x902, "high")],
}


def plan(stages):
    total = 0
    for st in stages:
        for base, n, half in BLOCKS[st]:
            print("  %-6s %-4s  base=0x%09x  n=%4d  end=0x%09x"
                  % (st, half, base, n, base + 4 * (n - 1)))
            total += n
    print("  total halfword reads: %d" % total)


def run(stages, outdir, timeout, limit, method="half"):
    os.makedirs(outdir, exist_ok=True)
    link = common.Link(logpath=os.path.join(outdir, "link.jsonl"), timeout=timeout)
    try:
        h = link.health()
        print("health:", h)
        if not h.get("ok"):
            raise common.CameraError("health check failed: %s" % h.get("error"))

        rows = []
        t0 = time.time()
        done = 0
        for st in stages:
            for base, n, half in BLOCKS[st]:
                vals = []
                if method == "block":
                    # one 0x5C block = 1024 B; slice every 4th u16 out of it
                    end = base + 4 * n
                    cur = base & ~0x3FF
                    buf = b""
                    buf_addr = None
                    for i in range(n):
                        a = base + 4 * i
                        blk = a & ~0x3FF
                        if blk != buf_addr:
                            buf = link.read1k(blk)
                            buf_addr = blk
                        off = a - buf_addr
                        vals.append(buf[off] | (buf[off + 1] << 8))
                        done += 1
                else:
                    for i in range(n):
                        if limit and done >= limit:
                            print("limit reached (%d reads); stopping." % done)
                            break
                        a = base + 4 * i
                        v = link.read16(a)
                        vals.append(v)
                        done += 1
                        if done % 50 == 0:
                            dt = time.time() - t0
                            print("  %d reads, %.1f/s, last=0x%09x -> 0x%04x"
                                  % (done, done / max(dt, 1e-6), a, v))
                rows.append((st, half, base, n, vals))
                if limit and done >= limit:
                    break
            if limit and done >= limit:
                break
    finally:
        link.close()

    # write one csv + one raw u16 bin per (stage, half)
    for st, half, base, n, vals in rows:
        if not vals:
            continue
        tag = "%s_%s_%09x" % (st, half, base)
        csvp = os.path.join(outdir, tag + ".csv")
        with open(csvp, "w", newline="", encoding="utf-8") as f:
            w = csv.writer(f)
            w.writerow(["index", "addr", "value16"])
            for i, v in enumerate(vals):
                w.writerow([i, "0x%09x" % (base + 4 * i), "0x%04x" % v])
        binp = os.path.join(outdir, tag + ".u16")
        with open(binp, "wb") as f:
            for v in vals:
                f.write(int(v).to_bytes(2, "little"))
        print("wrote %s  (%d values)" % (csvp, len(vals)))

    # combined 32-bit view: reg[i] = low | high<<16 (only when both halves present)
    for st in stages:
        got = {(h, b): v for (s, h, b, n, v) in rows if s == st}
        lows = [(b, v) for (h, b), v in got.items() if h == "low"]
        highs = [(b, v) for (h, b), v in got.items() if h == "high"]
        if not lows or not highs:
            continue
        lb, lv = lows[0]
        hb, hv = highs[0]
        m = min(len(lv), len(hv))
        p = os.path.join(outdir, "%s_32bit.csv" % st)
        with open(p, "w", newline="", encoding="utf-8") as f:
            w = csv.writer(f)
            w.writerow(["index", "reg32"])
            for i in range(m):
                w.writerow([i, "0x%08x" % (lv[i] | (hv[i] << 16))])
        print("wrote %s  (%d regs)" % (p, m))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--stage", default="timing",
                    choices=["probe", "timing", "extra", "image", "all"])
    ap.add_argument("--out", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "out"))
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--timeout", type=int, default=4000)
    ap.add_argument("--limit", type=int, default=0, help="stop after N reads (0 = no limit)")
    ap.add_argument("--method", default="half", choices=["half", "block"],
                    help="half = 0x9B halfword read (safe); block = 0x5C 1 KiB read (fast)")
    a = ap.parse_args()
    stages = ["timing", "extra", "image"] if a.stage == "all" else [a.stage]

    print("PHY dump plan (read-only, service mode 04DA:2370), method=%s:" % a.method)
    plan(stages)
    if a.dry_run:
        print("dry-run: no device opened.")
        return 0
    run(stages, a.out, a.timeout, a.limit, a.method)
    return 0


if __name__ == "__main__":
    sys.exit(main())
