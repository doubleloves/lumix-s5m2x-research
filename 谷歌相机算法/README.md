# Google Camera 计算摄影栈（S5M2X）

本目录集中存放面向 **Panasonic LUMIX DC-S5M2X** 的全部 Google Camera 计算摄影算法、机内双槽菜单/OSD 补丁与实拍验证产物。

## 目录结构

```
work/谷歌相机算法/
├── hdrplus_full/          # C99/NEON 核心引擎（Google HDR+ / Night Sight 15帧 / Super Res Zoom 2x / Pixel 5+ 包围 / LiveComposite 0x4DF4D0 1:1 借壳核）
│   ├── align.c            # Stage 1: int16x8_t NEON 4层金字塔 + 亚像素位移场 + EV 包围归一化
│   ├── merge.c            # Stage 2 (v8): 无二次转置 2D FFT + Hermitian 半谱 Wiener(-43.75%除法) + 全核条带并行(3核提速2.03x) + 软膝高光恢复
│   ├── finish.c           # Finishing: Malvar 5x5 + 高光色度重建(防品红) + 保边净彩 + Mertens 7层 LTM + 纯亮度 Y 三层 USM
│   ├── superres.c         # Google Super Res Zoom (Wronski 2019): 2x2 结构张量核 + 双带宽 G/RB + Post-LTM 净彩
│   ├── livecomp_hook.c    # S5M2X 0x4DF4D0 1:1 借壳流式核（stride=0x3200，AtBlendComplete 回调）
│   ├── io_dng_lut.c       # 16-bit 线性 DNG 1.4 / PPM / 17^3 .cube 导出
│   ├── auto_hdr_batch.py  # 一键 EXIF 连拍自动分组 & 批量出片工具
│   ├── hdrplus_full       # Mac 原生编译产物
│   └── hdrplus_full_a64   # S5M2X 静态 aarch64-linux-musl 编译产物
├── google_hdr_patch/      # 机内「只增不改」双槽菜单 (GHDR Fast / GHDR Full) + 免持稳 OSD 提示补丁
│   ├── build_google_hdr_assets.py
│   ├── google_hdr_menu_patch.py  # 59 项只增不改补丁（保留原厂全部 20 槽）
│   └── sim_verify_ui.py          # 本地 S5M2X Camera-UI 模拟器实屏验证
└── results/               # 24MP 真机对比图、DNG、ISP 曲线表与可直拷 SD 卡的 Google .cube LUT
    ├── s5m2x_google_look.cube
    ├── real_burst_107/
    ├── isp_tables/       # v1 旧表
    └── isp_tables_v2/    # v2: Google HDR+ LTM Knee L1/L2/L3 + R2Y GM49 + 真机 RW2 仿真对比
```

## 流程图：单拍快门 → 机内自动连拍合成 → 成片落盘

![S5M2X 单拍快门 → 机内自动连拍合成流程图](hdrplus_full/shutter_flow.png)

> 矢量版：[shutter_flow.svg](hdrplus_full/shutter_flow.svg) · Mermaid 源码：[shutter_flow.mmd](hdrplus_full/shutter_flow.mmd) · 复现生成：[make_shutter_flow_svg.py](hdrplus_full/make_shutter_flow_svg.py)

## 常用命令

```bash
# 1. 重编 Mac + S5M2X aarch64 引擎（零警告）
cd work/谷歌相机算法/hdrplus_full && make clean && make && make aarch64

# 2. 自动分拣并批量处理真机 .RW2 连拍目录
.venv-mac/bin/python \
  work/谷歌相机算法/hdrplus_full/auto_hdr_batch.py \
  <user>/Movies/DCIM/107_PANA --dry-run

# 3. 校验 59 项「只增不改」双槽菜单与免持稳 OSD 补丁
.venv-mac/bin/python \
  work/谷歌相机算法/google_hdr_patch/google_hdr_menu_patch.py plan
```

> 详细字节级地址与整合实施总手册见 `analysis/852-S5M2X全栈影像与超级防抖整合实施总手册-20261222.md`。


> 🆕 2026-12-27 更新：机内双档位调度 `s5m2x_hw_hdr`（H1 XM6 / H2 流式异步 `IM_3DNR` 双 Pipe）、LTM 自动选档、`int16x8_t` 定点 FFT、多线程 LUT Finishing、Google Ultra HDR Gain Map、单拍→自动连拍 HRS 桥接与 `s5m2x_hw_hdr_rtos.bin` 均已同步；20/20 Mock 单测通过。
