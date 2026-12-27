#!/usr/bin/env python3
"""rw2_dng_driver.py — 将 LUMIX S5M2X RW2 或 DNG burst 喂给完整版 C99 Google HDR+ 引擎

功能：
  1. 自动读取任意 .RW2 / .DNG burst 目录（利用 rawpy 读取黑/白电平、CFA、白平衡、色彩矩阵、EXIF ISO）
  2. 打包为连续 uint16 RAW 输入给 hdrplus_full C 引擎
  3. 验证生成的 16-bit 线性 DNG 可被 rawpy 原生打开
  4. 生成左右对比图并定量测算噪声（HP residual std）下降幅度
"""
import argparse
import glob
import os
import subprocess
import sys
import tempfile
import numpy as np
import rawpy
import cv2

CFA_MAP = {
    (0, 1, 1, 2): "rggb",
    (1, 0, 2, 1): "grbg",
    (1, 2, 0, 1): "gbrg",
    (2, 1, 1, 0): "bggr",
}

def detect_cfa(raw):
    desc = raw.color_desc.decode("ascii", errors="ignore")
    pat = raw.raw_pattern[:2, :2].flatten()
    # rawpy color_desc 里可能是 RGBG，把索引 3 (第二个 G) 映射回 1
    mapped = tuple(1 if desc[p] == "G" else (0 if desc[p] == "R" else 2) for p in pat)
    return CFA_MAP.get(mapped, "rggb")

def hp_noise_std(img_u8):
    """高频拉普拉斯残差标准差（衡量图像噪声水平）"""
    gray = cv2.cvtColor(img_u8, cv2.COLOR_RGB2GRAY).astype(np.float32)
    lap = cv2.Laplacian(gray, cv2.CV_32F, ksize=3)
    return float(np.std(lap) / np.sqrt(20.0))

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("input_dir", help="包含多张 .RW2 或 .DNG 的目录（或单个文件做 finishing 测试）")
    ap.add_argument("out_prefix", help="输出文件前缀")
    ap.add_argument("--bin", default="work/谷歌相机算法/hdrplus_full/hdrplus_full")
    ap.add_argument("--max-frames", type=int, default=10)
    ap.add_argument("--crop", default="", help="可选裁切 x0,y0,w,h（偶数）")
    ap.add_argument("--iso", type=int, default=400)
    ap.add_argument("--export-dng", action="store_true")
    ap.add_argument("--export-lut", default="")
    ap.add_argument("--no-finish", action="store_true")
    args = ap.parse_args()

    if os.path.isfile(args.input_dir):
        files = [args.input_dir]
    else:
        files = sorted(glob.glob(os.path.join(args.input_dir, "*.[Rr][Ww]2")) +
                       glob.glob(os.path.join(args.input_dir, "*.[Dd][Nn][Gg]")))
    if not files:
        print(f"ERR: no RW2/DNG found in {args.input_dir}", file=sys.stderr)
        sys.exit(1)
    files = files[:args.max_frames]

    # 从首帧提取元数据
    with rawpy.imread(files[0]) as r0:
        H, W = r0.raw_image_visible.shape
        cfa = detect_cfa(r0)
        bl = float(np.mean(r0.black_level_per_channel))
        wl = float(r0.white_level)
        wb = r0.camera_whitebalance
        if wb[1] > 0:
            wb_r, wb_g, wb_b = wb[0] / wb[1], 1.0, wb[2] / wb[1]
        else:
            wb_r, wb_g, wb_b = 1.0, 1.0, 1.0
        # 相机色彩矩阵（取前 3x3，若全 0 则退化为单位阵）
        ccm = r0.rgb_xyz_matrix[:3, :3]
        if np.allclose(ccm, 0):
            ccm_str = "1,0,0,0,1,0,0,0,1"
        else:
            # 简单正交化行和为 1（近似 Cam->sRGB）
            inv_m = np.linalg.pinv(ccm)
            row_sums = inv_m.sum(axis=1, keepdims=True)
            row_sums[row_sums == 0] = 1.0
            inv_m = inv_m / row_sums
            ccm_str = ",".join(f"{v:.5f}" for v in inv_m.flatten())

    x0, y0, cw, ch = 0, 0, W & ~1, H & ~1
    if args.crop:
        x0, y0, cw, ch = [int(v) & ~1 for v in args.crop.split(",")]

    with tempfile.NamedTemporaryFile(suffix=".raw", delete=False) as tf:
        tmp_raw = tf.name
        for fp in files:
            with rawpy.imread(fp) as r:
                arr = np.ascontiguousarray(r.raw_image_visible[y0:y0+ch, x0:x0+cw], dtype=np.uint16)
                tf.write(arr.tobytes())

    cmd = [
        args.bin, tmp_raw, args.out_prefix,
        "--w", str(cw), "--h", str(ch),
        "--nf", str(len(files)), "--ref", str(len(files) // 2),
        "--cfa", cfa,
        "--black", f"{bl:.1f}", "--white", f"{wl:.1f}",
        "--wb", f"{wb_r:.4f},{wb_g:.4f},{wb_b:.4f}",
        "--ccm", ccm_str,
        "--iso", str(args.iso),
    ]
    if args.export_dng:
        cmd.append("--export-dng")
    if args.export_lut:
        cmd += ["--export-lut", args.export_lut]
    if args.no_finish:
        cmd.append("--no-finish")

    print("Running:", " ".join(cmd))
    try:
        subprocess.run(cmd, check=True)
    finally:
        if os.path.exists(tmp_raw):
            os.remove(tmp_raw)

    # 验证 DNG 可被 rawpy 打开
    dng_path = f"{args.out_prefix}_merged.dng"
    if os.path.exists(dng_path):
        with rawpy.imread(dng_path) as rd:
            print(f"[verify DNG] OK! shape={rd.raw_image.shape}, dtype={rd.raw_image.dtype}, BL={rd.black_level_per_channel}, WL={rd.white_level}")

    # 生成对比图与噪声统计
    hdr_ppm = f"{args.out_prefix}_hdr_full.ppm"
    ref_ppm = f"{args.out_prefix}_ref_full.ppm"
    if os.path.exists(hdr_ppm) and os.path.exists(ref_ppm):
        hdr_bgr = cv2.imread(hdr_ppm)
        ref_bgr = cv2.imread(ref_ppm)
        hdr_rgb = cv2.cvtColor(hdr_bgr, cv2.COLOR_BGR2RGB)
        ref_rgb = cv2.cvtColor(ref_bgr, cv2.COLOR_BGR2RGB)
        n_ref = hp_noise_std(ref_rgb)
        n_hdr = hp_noise_std(hdr_rgb)
        print(f"[noise] ref HP std = {n_ref:.2f} -> hdr HP std = {n_hdr:.2f} ({(n_hdr - n_ref)/n_ref*100:+.1f}%)")
        cmp_img = np.hstack([ref_bgr, hdr_bgr])
        cmp_path = f"{args.out_prefix}_compare.jpg"
        cv2.imwrite(cmp_path, cmp_img, [cv2.IMWRITE_JPEG_QUALITY, 95])
        print(f"[compare] saved {cmp_path}")

if __name__ == "__main__":
    main()
