#!/usr/bin/env python3
"""gen_isp_tables.py — 生成 S5M2X 硬件 ISP 可直接装载的 Google HDR+ 257×u16 (514 B) 曲线表

对应 compress_pr_app.bin 指令级实锤的装载器格式：
  1. LTM De-Knee 表 (514 B, 257 x uint16 LE) -> IM_LTM_LTM_Set_Deknee_Table @ file 0x107AF00 (RAM 0x16A48000)
  2. LTM Knee 表    (514 B, 257 x uint16 LE) -> IM_LTM_LTM_Set_Knee_Table   @ file 0x107B170 (RAM 0x16A49000)
  3. R2Y 曲线表     (514 B, 257 x uint16 LE) -> R2Y 装载器                  @ file 0x10AD550 (RAM 0x16B6A000)
"""
import math
import os
import struct

OUT_DIR = os.environ.get("LUMIX_ISP_OUT", str(__import__("pathlib").Path(__file__).resolve().parent.parent / "results" / "isp_tables"))
os.makedirs(OUT_DIR, exist_ok=True)

def save_u16_257(path, vals):
    assert len(vals) == 257
    with open(path, "wb") as f:
        for v in vals:
            iv = max(0, min(65535, int(round(v))))
            f.write(struct.pack("<H", iv))

# 1) LTM Knee 表（12-bit/14-bit 域动态范围柔化：提暗部 + 压高光肩部，近似 Google LTM）
#    输入节点 i = 0..256 (归一化 x = i/256.0)，输出 12-bit (0..4095)
ltm_knee = []
for i in range(257):
    x = i / 256.0
    # Reinhard/Mertens 风格局部色调映射全局近似：阴影增益 ~2.2x，高光平滑压缩至 1.0
    y = (2.2 * x) / (1.0 + 1.2 * x)
    ltm_knee.append(y * 4095.0)
save_u16_257(os.path.join(OUT_DIR, "google_ltm_knee_257.bin"), ltm_knee)

# 2) LTM De-Knee 表（线性化反曲线，输入 0..256 -> 输出 14-bit 0..16383）
ltm_deknee = [int(round((i / 256.0) * 16383.0)) for i in range(257)]
save_u16_257(os.path.join(OUT_DIR, "google_ltm_deknee_257.bin"), ltm_deknee)

# 3) R2Y 257 点 Google GTM S 曲线（x - 0.075*sin(2*pi*x)，10-bit 域 0..1023）
r2y_scurve = []
for i in range(257):
    x = i / 256.0
    y = max(0.0, min(1.0, x - 0.075 * math.sin(2.0 * math.pi * x)))
    r2y_scurve.append(y * 1023.0)
save_u16_257(os.path.join(OUT_DIR, "google_r2y_scurve_257.bin"), r2y_scurve)

print("Generated 514-byte S5M2X ISP hardware tables in:", OUT_DIR)
for fn in sorted(os.listdir(OUT_DIR)):
    fp = os.path.join(OUT_DIR, fn)
    print(f"  {fn:30s} {os.path.getsize(fp)} bytes")
