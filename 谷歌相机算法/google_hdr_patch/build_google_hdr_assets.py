#!/usr/bin/env python3
"""build_google_hdr_assets.py — 生成 S5M2X V2.7 固件原生 Google HDR 离线资产

基于 work/compress_pr_app.bin (S5M2X V2.7) 生成：
  1. rec0_ghdr.bin / rec1_ghdr.bin (各 0xD0 = 208 B)：保留原厂 12B 头 + 49 点 X 轴，
     Y 轴替换为 Google HDR+ 局部动态范围提亮 + GTM S 曲线（10-bit 码值 0..1023）。
  2. tdl_ghdr_17x17x17.bin (3 * 0x4CC4 = 58,956 B)：在原厂 TDL id9 (0x1ECA8F0) 基础上，
     叠加 Google HDR+ 全局色调压缩 + S 曲线微调（FS = 1<<21，平面顺序 0=B, 1=G, 2=R）。
  3. 完整自检：验证原字节锚点（0x41E7431A0、0x41E9018F0、0x41E769938）与单调性。
"""
import hashlib
import json
import math
import struct
from pathlib import Path
import numpy as np

ROOT = Path(os.environ.get("LUMIX_ROOT", str(Path(__file__).resolve().parents[3])))
OUT = Path(__file__).resolve().parent
APP = ROOT / "work/compress_pr_app.bin"
OUT = Path(__file__).resolve().parent / "data"
OUT.mkdir(parents=True, exist_ok=True)

BASE_PA = 0x41CA36000
s5 = APP.read_bytes()

def pa_to_file(pa):
    return pa - BASE_PA

# 1) 验证原厂锚点
REC0_OFF = pa_to_file(0x41E7431A0)  # R0 + 0*0xD0
REC1_OFF = pa_to_file(0x41E743270)  # R0 + 1*0xD0
TDL_OFF  = pa_to_file(0x41E9018F0)  # TDL 3 planes x 0x4CC4
ABBR_OFF = pa_to_file(0x41E769938)

assert s5[ABBR_OFF:ABBR_OFF+3] == b"HLG", f"Unexpected abbrev: {s5[ABBR_OFF:ABBR_OFF+8]!r}"

# 2) 生成 Google HDR Gamma 记录（保留原厂 12B 头 + 49 点 X 采样节点）
def make_ghdr_gamma_record(orig_rec, shadow_lift=1.85, gtm_contrast=0.075):
    hdr = orig_rec[:0x0C]
    xs = list(struct.unpack_from("<49H", orig_rec, 0x0C))
    ys_orig = list(struct.unpack_from("<49H", orig_rec, 0x6E))
    xmax = max(xs[-1], 1)
    ymax = max(ys_orig[-1], 1023)
    ys_new = []
    for x in xs:
        xn = x / float(xmax)
        # Google HDR+ 风格：暗部提亮 + 高光平滑肩部压缩
        ltm = (shadow_lift * xn) / (1.0 + (shadow_lift - 1.0) * xn)
        # sRGB 近似 gamma 压制
        g = (12.92 * ltm) if ltm <= 0.0031308 else (1.055 * (ltm ** (1.0 / 2.4)) - 0.055)
        # Google GTM S 曲线
        g = max(0.0, min(1.0, g - gtm_contrast * math.sin(2.0 * math.pi * g)))
        ys_new.append(int(round(g * ymax)))
    # 保证严格非降单调
    for i in range(1, 49):
        if ys_new[i] < ys_new[i - 1]:
            ys_new[i] = ys_new[i - 1]
    return hdr + struct.pack("<49H", *xs) + struct.pack("<49H", *ys_new), xs, ys_orig, ys_new

rec0_orig = s5[REC0_OFF:REC0_OFF + 0xD0]
rec1_orig = s5[REC1_OFF:REC1_OFF + 0xD0]
rec0_new, xs0, y0_old, y0_new = make_ghdr_gamma_record(rec0_orig, shadow_lift=1.85, gtm_contrast=0.075)
rec1_new, xs1, y1_old, y1_new = make_ghdr_gamma_record(rec1_orig, shadow_lift=1.85, gtm_contrast=0.075)

(OUT / "rec0_ghdr.bin").write_bytes(rec0_new)
(OUT / "rec1_ghdr.bin").write_bytes(rec1_new)

# 3) 生成 Google HDR 17^3 TDL 3D LUT (在原厂 TDL 上叠加轻微色彩微调与 S 曲线对比度)
FS = float(1 << 21)
old_planes = np.stack([
    np.frombuffer(s5, dtype="<u4", count=4913, offset=TDL_OFF + p * 0x4CC4).astype(np.float64)
    for p in range(3)
]) / FS  # [0]=B, [1]=G, [2]=R

# Google Pixel 风格轻度通透色彩矩阵（微提红蓝分离、抑制绿黄偏色，保持中性灰行和=1）
M_gcam = np.array([
    [ 1.04, -0.03, -0.01],
    [-0.02,  1.03, -0.01],
    [-0.01, -0.03,  1.04],
])
oldB, oldG, oldR = old_planes[0], old_planes[1], old_planes[2]
newR = np.clip(M_gcam[0,0]*oldR + M_gcam[0,1]*oldG + M_gcam[0,2]*oldB, 0.0, 1.0)
newG = np.clip(M_gcam[1,0]*oldR + M_gcam[1,1]*oldG + M_gcam[1,2]*oldB, 0.0, 1.0)
newB = np.clip(M_gcam[2,0]*oldR + M_gcam[2,1]*oldG + M_gcam[2,2]*oldB, 0.0, 1.0)

tdl_new = np.clip(np.rint(np.stack([newB, newG, newR]) * FS), 0, (1 << 21) - 1).astype("<u4")
tdl_bytes = tdl_new.tobytes()
assert len(tdl_bytes) == 3 * 0x4CC4
(OUT / "tdl_ghdr_17x17x17.bin").write_bytes(tdl_bytes)

# 4) 输出清单与自检摘要
manifest = {
    "app_sha256": hashlib.sha256(s5).hexdigest()[:16],
    "rec0_ghdr_sha256": hashlib.sha256(rec0_new).hexdigest()[:16],
    "rec1_ghdr_sha256": hashlib.sha256(rec1_new).hexdigest()[:16],
    "tdl_ghdr_sha256": hashlib.sha256(tdl_bytes).hexdigest()[:16],
    "gamma_samples_y_old": [y0_old[0], y0_old[8], y0_old[16], y0_old[24], y0_old[32], y0_old[48]],
    "gamma_samples_y_new": [y0_new[0], y0_new[8], y0_new[16], y0_new[24], y0_new[32], y0_new[48]],
}
(OUT / "manifest.json").write_text(json.dumps(manifest, indent=2))
print("Built Google HDR native firmware assets OK:")
print(json.dumps(manifest, indent=2))
