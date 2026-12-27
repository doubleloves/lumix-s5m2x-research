#!/usr/bin/env python3
"""auto_hdr_batch.py — S5M2X 一键自动连拍分拣 & Google HDR+ / Night Sight / 包围 HDR / 2x 超分批量出片工具

用法示例：
  python3 auto_hdr_batch.py <user>/Movies/DCIM/107_PANA --out work/谷歌相机算法/results/auto_batch
  python3 auto_hdr_batch.py <user>/Movies/DCIM/107_PANA --superres 2 --max-groups 1

功能：
  1. 自动扫描目录中所有 .RW2，读取 EXIF（拍摄时间、ISO、快门、光圈）与 RAW 色彩元数据（WB / CCM / CFA）；
  2. 按时间间隔（默认 <= 2.5s）自动将高速连拍照片分组；
  3. 自动判断每组最佳模式：
     - 存在 >= 0.8 EV 快门/ISO 差异 -> 自动启用 Pixel 5+ 非等曝光包围 (--ev)；
     - >= 10 张连拍 -> 自动启用 Night Sight 极限夜景模式；
     - 2..9 张连拍  -> 自动启用标准 Google HDR+ 模式；
  4. 调用 v10 hdrplus_full 引擎（int16x8_t 定点 FFT + Lucky Imaging `--ref auto` + Ultra HDR Gain Map）
     高速并行出片，输出 16-bit 线性合并 DNG + 标准 Google Ultra HDR JPG（兼容所有 SDR 查看器）！
"""
import argparse
import os
import math
import struct
import subprocess
import sys
import tempfile
import time
from datetime import datetime
from pathlib import Path

import cv2
import numpy as np
import rawpy

SCRIPT_DIR = Path(__file__).resolve().parent
BIN = Path(os.environ.get("LUMIX_HDR_BIN", str(SCRIPT_DIR / "hdrplus_full")))
if str(SCRIPT_DIR) not in sys.path:
    sys.path.insert(0, str(SCRIPT_DIR))
from pack_ultrahdr import pack_ultrahdr, verify_ultrahdr


def parse_rw2_exif_quick(path: Path):
    """快速从 RW2 TIFF/EXIF 头解析 mtime、ISO、曝光时间（零外部依赖，失败回退文件时间）"""
    st = path.stat()
    ts = st.st_mtime
    iso = 400
    exp_s = 1.0 / 60.0
    try:
        # 使用 rawpy + 简易 TIFF IFD0/ExifIFD 解析（兼容松下 RW2 0x55 魔数）
        data = path.read_bytes()[:65536]
        if data[:2] == b"II":
            endian = "<"
        elif data[:2] == b"MM":
            endian = ">"
        else:
            return ts, iso, exp_s

        def u16(o): return struct.unpack_from(endian + "H", data, o)[0]
        def u32(o): return struct.unpack_from(endian + "I", data, o)[0]

        def scan_ifd(off, depth=0):
            nonlocal ts, iso, exp_s
            if depth > 3 or off <= 0 or off + 2 > len(data):
                return
            n = u16(off)
            if n > 200 or off + 2 + n * 12 > len(data):
                return
            for i in range(n):
                e = off + 2 + i * 12
                tag, typ, cnt, val = struct.unpack_from(endian + "HHII", data, e)
                if tag == 0x8769:  # ExifIFD
                    scan_ifd(val, depth + 1)
                elif tag == 0x8827 and typ == 3:  # ISOSpeedRatings
                    iso = val & 0xFFFF
                elif tag == 0x829A and typ == 5 and val + 8 <= len(data):  # ExposureTime (RATIONAL)
                    num, den = struct.unpack_from(endian + "II", data, val)
                    if den > 0 and num > 0:
                        exp_s = num / den
                elif tag in (0x9003, 0x0132) and typ == 2 and val + 19 <= len(data):  # DateTimeOriginal
                    s = data[val:val + 19].decode("ascii", "ignore")
                    try:
                        ts = datetime.strptime(s, "%Y:%m:%d %H:%M:%S").timestamp()
                    except ValueError:
                        pass

        ifd0 = u32(4)
        scan_ifd(ifd0)
    except Exception:
        pass
    return ts, iso, exp_s


def group_bursts(rw2_files, max_gap_s=2.5, max_frames=15):
    infos = []
    for p in sorted(rw2_files):
        ts, iso, exp_s = parse_rw2_exif_quick(p)
        infos.append(dict(path=p, ts=ts, iso=iso, exp_s=exp_s))
    infos.sort(key=lambda x: (x["ts"], x["path"].name))

    groups = []
    cur = []
    for item in infos:
        if not cur:
            cur = [item]
        else:
            gap = item["ts"] - cur[-1]["ts"]
            if gap <= max_gap_s and len(cur) < max_frames:
                cur.append(item)
            else:
                if len(cur) >= 2:
                    groups.append(cur)
                cur = [item]
    if len(cur) >= 2:
        groups.append(cur)
    return groups


def process_group(grp, out_dir: Path, group_idx: int, superres_scale: int = 0, threads: int = 8,
                  ref_mode: str = "auto", ultrahdr: bool = True, quality: int = 95,
                  keep_intermediate: bool = False):
    names = [x["path"].name for x in grp]
    evs = []
    base_ev = math.log2(max(1e-6, grp[0]["exp_s"] * grp[0]["iso"]))
    for x in grp:
        ev = math.log2(max(1e-6, x["exp_s"] * x["iso"])) - base_ev
        evs.append(round(ev, 2))
    is_bracket = (max(evs) - min(evs)) >= 0.8
    mode = "SuperRes2x" if superres_scale >= 2 else ("BracketHDR" if is_bracket else ("NightSight" if len(grp) >= 10 else "HDR+"))

    print(f"\n[Group {group_idx:02d}] {mode} | {len(grp)} frames: {names[0]} .. {names[-1]} | ISO={grp[0]['iso']} | EVs={evs[:6]}{'...' if len(evs)>6 else ''}", flush=True)

    frames = []
    meta = None
    for x in grp:
        with rawpy.imread(str(x["path"])) as r:
            raw = r.raw_image_visible.copy()
            h, w = raw.shape[0] & ~1, raw.shape[1] & ~1
            frames.append(raw[:h, :w].astype(np.uint16))
            if meta is None:
                wb = r.camera_whitebalance
                g_wb = wb[1] if wb[1] > 0 else 1.0
                wb_n = (wb[0] / g_wb, 1.0, wb[2] / g_wb)
                bl = float(np.mean(r.black_level_per_channel))
                wl = float(r.white_level)
                xyz_cam = r.rgb_xyz_matrix[:3, :3]
                if np.linalg.det(xyz_cam) != 0:
                    cam_xyz = np.linalg.inv(xyz_cam)
                    xyz_srgb = np.array([
                        [ 3.2404542, -1.5371385, -0.4985314],
                        [-0.9692660,  1.8760108,  0.0415560],
                        [ 0.0556434, -0.2040259,  1.0572252],
                    ])
                    ccm = xyz_srgb @ cam_xyz
                    ccm = ccm / np.maximum(ccm.sum(axis=1, keepdims=True), 1e-6)
                else:
                    ccm = np.eye(3)
                pat = r.raw_pattern
                desc = r.color_desc.decode("ascii")
                cfa = "".join(desc[pat[y, x]] for y in range(2) for x in range(2)).lower()
                meta = dict(w=w, h=h, bl=bl, wl=wl, wb=wb_n, ccm=",".join(f"{v:.5f}" for v in ccm.flatten()), cfa=cfa)

    stem = f"{grp[0]['path'].stem}_{mode}_{len(grp)}f"
    prefix = str(out_dir / stem)
    tmp_raw = Path(tempfile.gettempdir()) / f"autobatch_{stem}.raw"
    np.stack(frames, axis=0).tofile(str(tmp_raw))

    effective_ref = "0" if (is_bracket and ref_mode == "auto") else ref_mode
    use_gainmap = ultrahdr and (superres_scale == 0)

    cmd = [
        str(BIN), str(tmp_raw), prefix,
        "--w", str(meta["w"]), "--h", str(meta["h"]),
        "--nf", str(len(frames)), "--ref", effective_ref,
        "--cfa", meta["cfa"],
        "--black", f"{meta['bl']:.1f}", "--white", f"{meta['wl']:.1f}",
        "--wb", f"{meta['wb'][0]:.4f},{meta['wb'][1]:.4f},{meta['wb'][2]:.4f}",
        "--ccm", meta["ccm"],
        "--iso", str(max(100, grp[0]["iso"])),
        "--threads", str(threads),
        "--export-dng",
    ]
    if is_bracket:
        cmd += ["--ev", ",".join(f"{e:.2f}" for e in evs)]
    if superres_scale > 0:
        cmd += ["--superres", str(superres_scale)]
    if use_gainmap:
        cmd += ["--export-gainmap"]

    t0 = time.time()
    res = subprocess.run(cmd, capture_output=True, text=True, check=True)
    tmp_raw.unlink(missing_ok=True)
    for ln in res.stdout.splitlines():
        if any(k in ln for k in ("[dng]", "[finish]", "[superres", "[bracket]", "[ref]", "[lucky]", "[gainmap]", "TIMES")):
            print(" ", ln, flush=True)

    ppm = Path(f"{prefix}_superres_{superres_scale}x.ppm") if superres_scale > 0 else Path(f"{prefix}_hdr_full.ppm")
    gm_pgm = Path(f"{prefix}_gainmap.pgm")
    gm_json = Path(f"{prefix}_gainmap.json")

    if use_gainmap and ppm.exists() and gm_pgm.exists() and gm_json.exists():
        uhdr_jpg = Path(f"{prefix}_ultrahdr.jpg")
        info = pack_ultrahdr(ppm, gm_pgm, gm_json, uhdr_jpg, quality=quality)
        verify_ultrahdr(uhdr_jpg)
        if not keep_intermediate:
            ppm.unlink(missing_ok=True)
            gm_pgm.unlink(missing_ok=True)
            gm_json.unlink(missing_ok=True)
        print(
            f"  [ultrahdr] {uhdr_jpg.name} ({info['total_size']/1024:.1f} KB = "
            f"Primary {info['primary_size']/1024:.1f} KB + GainMap {info['gainmap_size']/1024:.1f} KB, "
            f"headroom=+{info['gain_map_max_ev']:.2f} EV, VERIFY OK, {time.time()-t0:.2f}s)",
            flush=True,
        )
    elif ppm.exists():
        img = cv2.imread(str(ppm))
        jpg = ppm.with_suffix(".jpg")
        cv2.imwrite(str(jpg), img, [cv2.IMWRITE_JPEG_QUALITY, quality])
        if not keep_intermediate:
            ppm.unlink(missing_ok=True)
        print(f"  [out] {jpg.name} ({time.time()-t0:.2f}s)", flush=True)


def main():
    ap = argparse.ArgumentParser(description="S5M2X 一键自动连拍分拣 & Google HDR+ / Ultra HDR 批量处理")
    ap.add_argument("input_dir", help="包含 .RW2 文件的目录（如 <user>/Movies/DCIM/107_PANA）")
    ap.add_argument("--out", default="work/谷歌相机算法/results/auto_batch")
    ap.add_argument("--gap", type=float, default=2.5, help="连拍分组最大时间间隔（秒）")
    ap.add_argument("--max-frames", type=int, default=15)
    ap.add_argument("--max-groups", type=int, default=0, help="0=全部处理，>0 仅处理最新 N 组")
    ap.add_argument("--superres", type=int, default=0, choices=[0, 1, 2])
    ap.add_argument("--threads", type=int, default=8)
    ap.add_argument("--ref", default="auto", help="参考帧选择：auto（Lucky Imaging 自动选最锐利帧）或帧编号如 0")
    ap.add_argument("--no-ultrahdr", action="store_true", help="关闭 Ultra HDR Gain Map 封装，仅输出普通 SDR JPG")
    ap.add_argument("--quality", type=int, default=95, help="输出 JPEG 质量 (默认 95)")
    ap.add_argument("--keep-intermediate", action="store_true", help="保留中间 PPM/PGM/JSON 文件")
    ap.add_argument("--dry-run", action="store_true", help="仅列出自动分组结果，不执行计算")
    args = ap.parse_args()

    in_dir = Path(args.input_dir)
    out_dir = Path(args.out)
    out_dir.mkdir(parents=True, exist_ok=True)

    rw2s = sorted(list(in_dir.glob("*.RW2")) + list(in_dir.glob("*.rw2")))
    groups = group_bursts(rw2s, max_gap_s=args.gap, max_frames=args.max_frames)
    print(f"Scanned {len(rw2s)} RW2 files -> detected {len(groups)} burst group(s).", flush=True)
    if args.max_groups > 0:
        groups = groups[-args.max_groups:]

    for idx, g in enumerate(groups, 1):
        if args.dry_run:
            print(f"  Group {idx:02d}: {len(g):2d} frames ({g[0]['path'].name} .. {g[-1]['path'].name}), ISO={g[0]['iso']}, exp={g[0]['exp_s']:.4f}s")
        else:
            process_group(
                g, out_dir, idx,
                superres_scale=args.superres,
                threads=args.threads,
                ref_mode=args.ref,
                ultrahdr=not args.no_ultrahdr,
                quality=args.quality,
                keep_intermediate=args.keep_intermediate,
            )


if __name__ == "__main__":
    main()
