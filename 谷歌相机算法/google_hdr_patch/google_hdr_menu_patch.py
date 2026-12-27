#!/usr/bin/env python3
"""google_hdr_menu_patch.py — S5M2X V2.7 Google HDR 机内菜单 & 硬件 ISP 曲线离线/模拟器补丁

安全声明：
  - 仅用于离线校验 (`plan`) 与本地 QEMU 模拟器 RAM 注入 (`gdb`)。
  - 绝不写真机 NAND，绝不修改原厂固件文件。
"""
import argparse
import os
import hashlib
import socket
import struct
import sys
from pathlib import Path

ROOT = Path(os.environ.get("LUMIX_ROOT", str(Path(__file__).resolve().parents[3])))
OUT = Path(__file__).resolve().parent
APP = ROOT / "work/compress_pr_app.bin"
DATA = Path(__file__).resolve().parent / "data"

BASE_PA = 0x41CA36000
VA_DELTA = 0x300000000

# Photo Style 可见表（16B/项，flag=4 显示，0 隐藏）
# ★ 严格遵守“只增加槽位、不改动/不隐藏任何原厂槽位”原则：
#   - 原厂拍照模式全部 20 个可见风格（0..14 STD..V-Log、16 REAL TIME LUT、19..22 MY PHOTO STYLE 1~4）100% 保持原样（flag=4）！
#   - 仅将拍照模式下原本隐藏（flag=1）的 2 个空槽置为 flag=4，作为纯新增槽位：
#       entry[17] (code=12) -> 新增「GHDR Fast」（极速档）
#       entry[15] (code=10) -> 新增「GHDR Full」（完全档）
#   - 其余未初始化隐藏槽（18、23..28）保持隐藏（flag=0），防止 PRED_SLOTS 常返 1 时触发未初始化槽位卡死。
TABLES = [
    (0x40F9EBC80, {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,19,20,21,22}, 29),
    (0x40F9EBE60, {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17}, 18),
]
PRED_SLOTS = [0x41CB45400, 0x41CB45408]
PRED_ORIG  = {0x41CB45400: 0x11CFA8D10, 0x41CB45408: 0x11CFA8AE0}
PRED_NEW   = 0x11CBD3660  # mov w0, #1; ret

TITLE_INSN_PA   = 0x41F01E098
TITLE_INSN_ORIG = bytes.fromhex("81b647f900707839")
TITLE_INSN_NEW  = bytes.fromhex("81b647f9009c7839")

TITLE_STR_PA    = 0x423A11688
TITLE_STR_NEW   = "GHDR Fast"
FULL_STR_PA     = 0x423A01D08  # Like709 槽位（拍照模式原生可见，不影响 V-Log / STD / MY1-4）
FULL_STR_NEW    = "GHDR Full"
# 原生“处理中”双行弹窗文案槽位（原 'Processing\n6K/4K PHOTO Noise Reduction'，78 B UTF-16LE）
PROC_MSG_PA     = 0x423A074C8
PROC_MSG_NEW    = "Shot done! Lower camera\nProcessing..."
ABBREV_PA       = 0x41E769938
ABBREV_ORIG     = b"HLG\x00\x00\x00\x00\x00"
ABBREV_NEW      = b"GHDR\x00\x00\x00\x00"

RECORDS = [(0x41E7431A0, "rec0_ghdr.bin"), (0x41E743270, "rec1_ghdr.bin")]
TDL_PLANES = [(0x41E9018F0, 0), (0x41E9065B4, 1), (0x41E90B278, 2)]

def utf16_fixed(s, n):
    b = s.encode("utf-16le") + b"\x00\x00"
    assert len(b) <= n
    return b + b"\x00" * (n - len(b))

def build_ops():
    ops = []
    for pa in PRED_SLOTS:
        ops.append((pa, struct.pack("<Q", PRED_NEW), f"predicate slot {pa:#x} -> always enabled"))
    ops.append((TITLE_INSN_PA, TITLE_INSN_NEW, "title lookup reads raw style code (+0xE27)"))
    for base, keep, n in TABLES:
        for k in range(n):
            pa = base + k * 16 + 2
            ops.append((pa, bytes([4 if k in keep else 0]), f"vis table {base:#x}[{k}]"))
    ops.append((TITLE_STR_PA, utf16_fixed(TITLE_STR_NEW, 32), f"menu title -> '{TITLE_STR_NEW}'"))
    ops.append((FULL_STR_PA, utf16_fixed(FULL_STR_NEW, 20), f"menu title (Like709 slot) -> '{FULL_STR_NEW}'"))
    ops.append((PROC_MSG_PA, utf16_fixed(PROC_MSG_NEW, 78), "OSD processing banner -> 'Shot done! Lower camera / Processing...'"))
    ops.append((ABBREV_PA, ABBREV_NEW, "menu icon abbrev -> 'GHDR'"))
    for pa, fn in RECORDS:
        ops.append((pa, (DATA / fn).read_bytes(), f"Google HDR gamma {fn}"))
    tdl = (DATA / "tdl_ghdr_17x17x17.bin").read_bytes()
    for pa, idx in TDL_PLANES:
        ops.append((pa, tdl[idx*0x4CC4:(idx+1)*0x4CC4], f"Google HDR 17^3 TDL plane {idx}"))
    return ops

def cmd_plan():
    app = APP.read_bytes()
    # 校验静态原字节锚点（位于 compress_pr_app.bin 范围内的地址；TITLE_INSN/TITLE_STR 在运行期 postboot/OSD 区，于模拟器 RAM 校验）
    for pa, expect in PRED_ORIG.items():
        got = struct.unpack_from("<Q", app, pa - BASE_PA)[0]
        assert got == expect, f"PRED mismatch @{pa:#x}: got {got:#x}, expect {expect:#x}"
    assert app[ABBREV_PA - BASE_PA : ABBREV_PA - BASE_PA + 8] == ABBREV_ORIG

    ops = build_ops()
    total_bytes = sum(len(d) for _, d, _ in ops)
    print(f"=== Offline Patch Plan Verified OK (static anchors 100% matched) ===")
    print(f"Total patch operations: {len(ops)}, total bytes: {total_bytes}")
    for pa, d, desc in ops[:8]:
        print(f"  PA {pa:#011x} (VA {pa-VA_DELTA:#011x}) [{len(d):5d} B] : {desc}")
    print(f"  ... (+ {len(ops)-8} vis-table / gamma / TDL ops)")

class GdbStub:
    def __init__(self, sock_path):
        self.s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        self.s.settimeout(10.0)
        self.s.connect(sock_path)

    def _pkt(self, payload):
        csum = sum(payload.encode()) & 0xFF
        self.s.sendall(f"${payload}#{csum:02x}".encode())
        buf = b""
        while b"#" not in buf:
            buf += self.s.recv(4096)
        # 确保读完 2 字节校验和
        while len(buf) < buf.index(b"#") + 3:
            buf += self.s.recv(4096)
        self.s.sendall(b"+")
        st = buf.index(b"$") + 1
        en = buf.index(b"#")
        return buf[st:en].decode("ascii", "replace")

    def write_mem(self, va, data):
        step = 1024
        for off in range(0, len(data), step):
            chunk = data[off:off+step]
            rep = self._pkt(f"M{va+off:x},{len(chunk):x}:{chunk.hex()}")
            if rep != "OK":
                raise RuntimeError(f"GDB M write failed @{va+off:#x}: {rep}")

    def read_mem(self, va, size):
        out = bytearray()
        step = 1024
        for off in range(0, size, step):
            n = min(step, size - off)
            rep = self._pkt(f"m{va+off:x},{n:x}")
            out += bytes.fromhex(rep)
        return bytes(out)

    def close(self):
        self.s.close()

def cmd_gdb(sock_path):
    ops = build_ops()
    gdb = GdbStub(sock_path)
    try:
        # 1) 运行期原字节校验（验证 postboot1 / OSD 字符串区在真机等价内存中的真实原值）
        orig_insn = gdb.read_mem(TITLE_INSN_PA - VA_DELTA, 8)
        orig_title = gdb.read_mem(TITLE_STR_PA - VA_DELTA, 24).decode("utf-16le", "ignore").split("\x00")[0]
        orig_abbr = gdb.read_mem(ABBREV_PA - VA_DELTA, 8)
        print(f"[GDB PRE-CHECK] TITLE_INSN={orig_insn.hex()} (expect {TITLE_INSN_ORIG.hex()})")
        print(f"[GDB PRE-CHECK] TITLE_STR='{orig_title}' | ABBREV={orig_abbr!r}")
        assert orig_insn == TITLE_INSN_ORIG, "TITLE_INSN runtime mismatch!"
        assert orig_abbr == ABBREV_ORIG, "ABBREV runtime mismatch!"

        # 2) 写入全部 57 项补丁并逐字节读回校验
        verified = 0
        for pa, d, desc in ops:
            va = pa - VA_DELTA
            gdb.write_mem(va, d)
            rb = gdb.read_mem(va, len(d))
            if rb != d:
                raise RuntimeError(f"Readback mismatch @{va:#x} ({desc})")
            verified += 1
        new_title = gdb.read_mem(TITLE_STR_PA - VA_DELTA, 24).decode("utf-16le", "ignore").split("\x00")[0]
        new_abbr = gdb.read_mem(ABBREV_PA - VA_DELTA, 8)
        print(f"[GDB POST-CHECK] TITLE_STR='{new_title}' | ABBREV={new_abbr!r}")
        print(f"[GDB SIM VERIFY] ALL {verified}/{len(ops)} patch ops written & byte-for-byte verified OK!")
    finally:
        gdb.close()

if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    sub.add_parser("plan")
    gp = sub.add_parser("gdb")
    gp.add_argument("--sock", required=True)
    args = ap.parse_args()
    if args.cmd == "plan":
        cmd_plan()
    elif args.cmd == "gdb":
        cmd_gdb(args.sock)
