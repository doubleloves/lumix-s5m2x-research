#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""verify.py -- verify one AES key against every component of one or more UPD packages.

This is the manual companion to `blindkey.py scan`.  The blind path never
takes a key; this tool is for checking a key you already have (for example
after a run) without re-scanning.

Usage:
  python verify.py --pkg S5m2XV27.bin --key-hex <32 hex>
  python verify.py --pkg S5m2XV27.bin --key-file KEY_DC-S5M2X.txt

Exit code 0 = every component matches, 3 = at least one mismatch.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import blindkey


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--pkg", action="append", default=None,
                    help="UPD package (repeat for several versions; "
                         "default: BLINDKEY_PKG)")
    ap.add_argument("--key-hex", default=None, help="16-byte key, 32 hex chars")
    ap.add_argument("--key-file", default=os.environ.get("BLINDKEY_KEY_FILE"),
                    help="file with a 'key=<32 hex>' line")
    a = ap.parse_args()
    if not a.key_hex and not a.key_file:
        ap.error("--key-hex or --key-file is required")
    return blindkey.cmd_verify(a)


if __name__ == "__main__":
    sys.exit(main())
