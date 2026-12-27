#!/usr/bin/env python3
"""sim_verify_ui.py — 端到端离线模拟器交互验证：开机 → 注入 Google HDR 补丁 → 按键进入菜单 → 截屏实证

全程在本地 QEMU 模拟器运行，零碰真机。
"""
import json
import os
import socket
import subprocess
import sys
import tempfile
import time
from pathlib import Path
import cv2

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, "<user>/emu-s5m2x/aux")
import google_hdr_menu_patch as patcher
import power_run_local as prl

EMU_ROOT = Path(os.environ.get("EMU_ROOT", str(Path(__file__).resolve().parents[2] / "emulator")))
QEMU = EMU_ROOT / "build/qemu-system-aarch64"
NAND = EMU_ROOT / "aux/boot/s5m2x-loader1-console.raw"
SHOT_DIR = Path(__file__).resolve().parent / "shots"
SHOT_DIR.mkdir(parents=True, exist_ok=True)
OSD_PA = 0x4212D9F40

def qmp_call(qf, cmd, **kw):
    msg = {"execute": cmd}
    if kw:
        msg["arguments"] = kw
    qf.write((json.dumps(msg) + "\n").encode())
    qf.flush()
    while True:
        line = qf.readline()
        if not line:
            raise RuntimeError("QMP closed")
        obj = json.loads(line)
        if "return" in obj:
            return obj["return"]
        if "error" in obj:
            raise RuntimeError(f"QMP error: {obj['error']}")

def send_key(qf, qcode, hold=0.12):
    for down in (True, False):
        qmp_call(qf, "input-send-event", events=[{
            "type": "key",
            "data": {"key": {"type": "qcode", "data": qcode}, "down": down}
        }])
        if down:
            time.sleep(hold)

def send_wheel(qf, button="wheel-up", hold=0.12):
    for down in (True, False):
        qmp_call(qf, "input-send-event", events=[{
            "type": "btn",
            "data": {"button": button, "down": down}
        }])
        if down:
            time.sleep(hold)

def read_osd(qf, scratch):
    qmp_call(qf, "pmemsave", val=OSD_PA, size=32, filename=str(scratch))
    raw = scratch.read_bytes()
    w = [int.from_bytes(raw[i:i+4], "little") for i in range(0, 32, 4)]
    return w[1], w[2]

def save_shot(qf, name):
    ppm = SHOT_DIR / f"{name}.ppm"
    png = SHOT_DIR / f"{name}.png"
    qmp_call(qf, "screendump", filename=str(ppm))
    img = cv2.imread(str(ppm))
    if img is not None:
        cv2.imwrite(str(png), img)
    print(f"  [shot] {png}", flush=True)
    return png

def main():
    work = Path(tempfile.mkdtemp(prefix="ghdr-ui-", dir="/tmp"))
    qmp_sock = work / "qmp"
    gdb_sock = work / "gdb"
    uart_log = work / "uart.log"
    scratch = work / "osd.bin"

    profile = work / "micon.bin"
    profile.write_bytes(prl.loader1_micon_profile(EMU_ROOT / "aux/m1/s5m2_sram_08400000.bin"))
    stub = EMU_ROOT / "aux/m1/rom_stub.bin"
    boot_area = EMU_ROOT / "aux/boot/loader1.plain"

    env = {k: v for k, v in os.environ.items() if not k.startswith("S5M2_")}
    env.update(
        S5M2_LOADER1_BOARD="1", S5M2_NAND_CMD="1", S5M2_NAND_RAW=str(NAND),
        S5M2_LOADER1_CONTROL="1", S5M2_LOADER1_DDR="1", S5M2_MICON="1",
        S5M2_LOADER1_MICON=str(profile), S5M2_LOADER1_MICON_STATUS="000000",
        S5M2_DISP="1", S5M2_GPU_VG="gc355", S5M2_I2C="1",
        S5M2_KEYS="1", S5M2_BIS_SPI="1", S5M2_SENSOR_SYNC="1",
        S5M2_BOOTROM="1", S5M2_BOOTROM_STUB=str(stub), S5M2_BOOT_AREA=str(boot_area),
    )

    qemu = [
        str(QEMU), "-M", "s5m2", "-m", "4041M", "-smp", "4",
        "-display", "none", "-monitor", "none", "-serial", "stdio",
        "-S", "-no-reboot", "-snapshot",
        "-qmp", f"unix:{qmp_sock},server=on,wait=off",
        "-gdb", f"unix:{gdb_sock},server=on,wait=off",
    ]

    print(f"[1/5] Launching S5M2X Camera-UI emulator...", flush=True)
    uf = uart_log.open("wb")
    proc = subprocess.Popen(qemu, cwd=str(work), env=env, stdin=subprocess.DEVNULL, stdout=uf, stderr=uf)
    try:
        for _ in range(50):
            if qmp_sock.exists():
                break
            time.sleep(0.1)
        qs = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        qs.connect(str(qmp_sock))
        qf = qs.makefile("rwb", buffering=0)
        qf.readline()
        qmp_call(qf, "qmp_capabilities")
        qmp_call(qf, "cont")

        t0 = time.time()
        while time.time() - t0 < 60:
            if uart_log.exists() and b"bootup done" in uart_log.read_bytes():
                break
            time.sleep(0.5)
        time.sleep(2.5)
        print(f"[2/5] Bootup done ({time.time()-t0:.1f}s). Scanning string table & injecting DUAL-MODE Google HDR (Fast + Full)...", flush=True)
        # 1) 严格使用“只增不改”补丁（仅启用隐藏槽 entry[17] -> GHDR Fast 与 entry[15] -> GHDR Full，原厂 20 个槽位零修改！）
        patcher.cmd_gdb(str(gdb_sock))
        qmp_call(qf, "cont")
        time.sleep(1.5)

        # 3) 通过开机向导进入取景器 (page 0x1001)
        print("[3/5] Navigating first-boot setup -> viewfinder...", flush=True)
        for step in range(8):
            msg, pg = read_osd(qf, scratch)
            print(f"  osd step {step}: msg={msg:#x} page={pg:#x}", flush=True)
            if pg == 0x1001 and msg == 0:
                break
            if pg == 0x02 and msg == 0:
                send_wheel(qf, "wheel-up"); time.sleep(0.5)
            send_key(qf, "ret"); time.sleep(1.2)
        save_shot(qf, "01_viewfinder")

        # 4) 确定性菜单导航：进入 MENU (page 0x1002) -> left*3 归零到第 1 栏 -> right -> right -> ret 打开 Photo Style！
        print("[4/5] Deterministic MENU nav -> Photo Style -> Google HDR...", flush=True)
        send_key(qf, "p", hold=0.2); time.sleep(0.6)
        for _ in range(4):
            msg, pg = read_osd(qf, scratch)
            if pg == 0x1002:
                break
            send_key(qf, "ret", hold=0.2); time.sleep(1.0)
        # 归零到第 1 栏大图标
        for _ in range(3):
            send_key(qf, "left", hold=0.2); time.sleep(0.5)
        # 逐次按 ret 并监测 OSD page，直到真正离开主菜单 0x1002 进入 Photo Style 子页面！
        for step in range(6):
            send_key(qf, "ret", hold=0.25); time.sleep(1.0)
            msg, pg = read_osd(qf, scratch)
            print(f"  enter Photo Style step {step}: msg={msg:#x} page={pg:#x}", flush=True)
            if pg != 0x1002:
                break
        save_shot(qf, "03_photostyle_std")

        # 逐格向左滚动，自动去重捕捉每个不同的 Photo Style 槽位（MY4 -> MY3 -> MY2 -> MY1 -> GHDR Fast -> GHDR Full -> V-Log）！
        import numpy as np
        prev_img = cv2.imread(str(SHOT_DIR / "03_photostyle_std.png"))
        distinct = 0
        for i in range(18):
            send_key(qf, "left", hold=0.11); time.sleep(0.75)
            ppm = SHOT_DIR / "_tmp_step.ppm"
            qmp_call(qf, "screendump", filename=str(ppm))
            cur = cv2.imread(str(ppm))
            if cur is not None and (prev_img is None or float(np.mean(np.abs(cur.astype(np.int16) - prev_img.astype(np.int16)))) > 0.3):
                distinct += 1
                png = SHOT_DIR / f"add_slot_{distinct:02d}.png"
                cv2.imwrite(str(png), cur)
                print(f"  [slot {distinct:02d}] (press {i}) -> {png}", flush=True)
                prev_img = cur
                if distinct >= 9:
                    break

        # 按 ret 确认选中，返回主菜单看 Photo Style 右侧图标变为 GHDR！
        send_key(qf, "ret", hold=0.25); time.sleep(1.2)
        save_shot(qf, "05_google_hdr_selected")

        print("[5/5] Done! Shutting down emulator cleanly.", flush=True)
        qmp_call(qf, "quit")
        qs.close()
    finally:
        proc.terminate()
        try:
            proc.wait(timeout=5)
        except subprocess.TimeoutExpired:
            proc.kill()
        uf.close()

if __name__ == "__main__":
    main()
