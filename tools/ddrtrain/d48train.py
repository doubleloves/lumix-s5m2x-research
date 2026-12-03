#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""d48train.py -- one-command DDR-training-record dumper for DC-S5M2X.

It wraps the already-verified `d48dump.py` (0x48 64-bit physical read) and then
runs `ddrtrain_parse.py` on whatever was read.

Why this tool exists
--------------------
The DDR training record is not the 9,340-byte "MILBEAUT + 0x6C + 2*0x1204"
blob alone.  loader1 (V2.7 0x08204280, V1.02 FUN_08204180) writes:

    0x0000  MILBEAUT
    0x0008  0x6C timing
    0x0074  0x2408 PHY image
    0x4000  0x25F8 self-describing table (0x4BF x {u32 index,u16 low,u16 high})
    0x65F8  end

and, for board type 7 (this camera), copies it three times:
    0x4_80000000 / 0x4_80020000 / 0x4_80040000   (0x20000 apart)

The +0x4000 table is the only way to map the anonymous 0x902-register image
back to real PHY register indices.  Reading only 0x247C loses it.

Commands
--------
    # 1) cheap probe: 0x40 bytes from each of the three copies
    python d48train.py probe

    # 2) dump the first copy whose header is MILBEAUT, 0x65F8 bytes,
    #    then parse it
    python d48train.py dump

    # safe / fast session presets
    python d48train.py dump --safe
    python d48train.py dump --fast

    # only the 0x247C core (saves ~1/3 of the sessions)
    python d48train.py dump --core-only

    # offline parse of an already dumped file
    python d48train.py parse train_copy0.bin

Safety
------
* Reads only; never sends 0x9C or any write.
* One d48dump session is bounded; if the camera's 0x48 handler dies, the
  supervisor stops and tells you to re-enter service mode.  Do not retry a
  wedged handler blindly.
"""

import argparse
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
D48 = os.path.join(HERE, "..", "rtosdump", "d48dump.py")
PARSE = os.path.join(HERE, "ddrtrain_parse.py")

COPIES = [0x4_80000000, 0x4_80020000, 0x4_80040000]
CORE_LEN = 0x247C
FULL_LEN = 0x65F8


def run(cmd, dry):
    print("[cmd] " + " ".join(cmd))
    if dry:
        return 0
    return subprocess.call(cmd)


def d48(base, length, out, cap, session, pace, restart, dry, extra):
    cmd = [sys.executable, D48,
           "--base", hex(base), "--length", hex(length), "--out", out,
           "--cap-start", str(cap), "--cap-max", str(cap),
           "--fixed-cap", "--pace", str(pace),
           "--session-seconds", str(session)]
    if restart:
        cmd.append("--restart")
    cmd += extra
    return run(cmd, dry)


def read_head(path):
    try:
        with open(path, "rb") as f:
            return f.read(64)
    except OSError:
        return b""


def probe(args):
    ok = []
    for i, base in enumerate(COPIES):
        out = os.path.join(args.outdir, "probe_copy%d.bin" % i)
        rc = d48(base, 0x40, out, 16, 1.0, 0.0, True, args.dry_run,
                 args.passthrough)
        head = read_head(out)
        sig = head[:8] == b"MILBEAUT"
        print("  copy%d @ 0x%09X: rc=%s size=%d sig=%s head=%s"
              % (i, base, rc, os.path.getsize(out) if os.path.exists(out) else -1,
                 "YES" if sig else "no", head[:16].hex(" ")))
        if sig:
            ok.append(i)
    if not ok:
        print("\n[probe] no MILBEAUT header found in the three record copies.")
        print("        The record may have been overwritten, or the camera is")
        print("        not in service mode / not answering 0x48.")
    return ok


def dump(args):
    os.makedirs(args.outdir, exist_ok=True)
    if args.copy is not None:
        candidates = [args.copy]
        found = True
    else:
        print("[dump] probing three copies first ...")
        candidates = probe(args)
        found = bool(candidates)
        if not found:
            print("[dump] fallback: dumping the 0x247C core of copy0 for diagnosis")
            candidates = [0]

    idx = candidates[0]
    base = COPIES[idx]
    length = CORE_LEN if (args.core_only or not found) else FULL_LEN
    out = os.path.join(args.outdir, "train_copy%d.bin" % idx)
    print("\n[dump] copy%d @ 0x%09X, %d bytes (0x%X)" % (idx, base, length, length))
    print("[dump] output: %s" % out)

    if args.safe:
        cap, session, pace = 190, 1.9, 0.008
    elif args.fast:
        cap, session, pace = 700, 2.4, 0.0
    else:
        cap, session, pace = args.cap, args.session_seconds, args.pace

    rc = d48(base, length, out, cap, session, pace, args.fresh, args.dry_run,
             args.passthrough)
    if args.dry_run:
        return 0
    if rc == 5:
        print("\n[dump] 0x48 handler is dead (anchor failed after retries).")
        print("       Re-enter service mode (PLAY+AF-ON + power), then rerun.")
        return 5
    if rc == 4:
        print("\n[dump] link error.  Rerun to resume; if it keeps failing, re-enter")
        print("       service mode.  Do not raise the cap after a timeout.")
        return 4
    if not os.path.exists(out):
        print("[dump] no output file")
        return 3
    print("[dump] got %d B" % os.path.getsize(out))
    if not args.no_parse:
        return parse_file(out, args)
    return 0


def parse_file(path, args):
    cmd = [sys.executable, PARSE, path,
           "--json", os.path.join(os.path.dirname(os.path.abspath(path)),
                                  os.path.basename(path) + ".parse.json")]
    return run(cmd, args.dry_run)


def main(argv=None):
    ap = argparse.ArgumentParser(
        description="dump/parse the DC-S5M2X DDR training record")
    ap.add_argument("--outdir", default=os.path.join(HERE, "out"),
                    help="where to put probe/train files (default: ./out)")
    ap.add_argument("--dry-run", action="store_true",
                    help="print commands only")
    ap.add_argument("--product", default=None,
                    help="passthrough --product (default: DC-S5M2X)")
    ap.add_argument("--any-product", action="store_true",
                    help="passthrough --any-product")
    sub = ap.add_subparsers(dest="cmd", required=True)

    p = sub.add_parser("probe", help="read 0x40 B from each of the 3 copies")
    p.set_defaults(func=probe)

    p = sub.add_parser("dump", help="probe then dump the full 0x65F8 record")
    p.add_argument("--copy", type=int, choices=[0, 1, 2], default=None)
    p.add_argument("--core-only", action="store_true",
                   help="read only 0x247C (no +0x4000 index table)")
    p.add_argument("--safe", action="store_true",
                   help="190 words/1.9 s/8 ms preset")
    p.add_argument("--fast", action="store_true",
                   help="700 words/2.4 s preset")
    p.add_argument("--cap", type=int, default=400)
    p.add_argument("--session-seconds", type=float, default=2.0)
    p.add_argument("--pace", type=float, default=0.001)
    p.add_argument("--fresh", action="store_true",
                   help="truncate an existing output/manifest")
    p.add_argument("--no-parse", action="store_true")
    p.set_defaults(func=dump)

    p = sub.add_parser("parse", help="parse an existing record")
    p.add_argument("file")
    p.add_argument("--json", default=None)
    p.set_defaults(func=lambda a: subprocess.call(
        [sys.executable, PARSE, a.file] + (["--json", a.json] if a.json else [])))

    args = ap.parse_args(argv)
    os.makedirs(args.outdir, exist_ok=True)
    args.passthrough = []
    if args.product:
        args.passthrough += ["--product", args.product]
    if args.any_product:
        args.passthrough += ["--any-product"]
    return args.func(args)


if __name__ == "__main__":
    sys.exit(main())
