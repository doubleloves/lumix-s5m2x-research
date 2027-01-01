# 超级防抖 & 视频硬件 ISP 栈（S5M2X）

本目录集中存放面向 **Panasonic LUMIX DC-S5M2X** 的两层防抖与视频画质优化方案：
1. **机内硬件防抖 & 视频 ISP 补丁**（`video_isp_patch/`）：13 项硬件级改写（MAX-LOCK 三轴 `BIS+OIS+EIS=1000` 全焦段矩阵、Walk 响应与 3.3× IIR 滤波、`eis.c` 云台阻尼、V-Log 纯净 CNR 4KB、PDAF F18.0、3DNR 13 档高感表、电影高光滚落 17³ TDL），4K60p/6K 0 掉帧。
2. **开源离线/C99 超级防抖与暗光视频降噪**（根目录脚本与 C99 引擎）：Google L1-Optimal + MeshFlow 非刚性去果冻 + Gyroflow 同源 C99 四元数双向 SLERP/去果冻核 + 5 帧 2D DFT 视频降噪。

## 目录结构

```
防抖算法/
├── video_isp_patch/           # S5M2X V2.7 13 项视频/防抖/对焦硬件 ISP 补丁
│   ├── build_video_isp_assets.py  # 生成 eep_fix + compress_pr 全部二进制资产与 .cube LUT
│   ├── video_isp_patcher.py       # 离线校验 (plan) 与本地 QEMU 模拟器运行期验证 (emu)
│   └── data/                      # 生成的二进制补丁数据（63,328 B）
├── video_stabilize.py         # Google L1-Optimal (HiGHS LP) + MeshFlow (8x12) + Lanczos-4 超级防抖
├── gyro_stab.c                # Gyroflow 同源 C99 四元数双向零相位 SLERP + 14ms APS-C 去果冻 + .gcsv
├── gyro_stab                  # Mac 原生编译产物
├── gyro_stab_a64              # S5M2X 静态 aarch64-linux-musl 编译产物
├── video_denoise.py           # 5 帧滑动窗口 16x16 2D DFT Pairwise Temporal Wiener 夜景视频降噪
└── results/                   # 对比视频、.gcsv 陀螺仪样表与可直拷 SD 卡的电影感 .cube LUT
    └── s5m2x_cinema_rolloff.cube
```

## 常用命令

以下命令在仓库根目录执行；固件解包文件请通过 `LUMIX_ROOT` 指向自己的工作区，
本地 QEMU 模拟器用 `EMU_ROOT`（默认 `~/emu-s5m2x`）：

```bash
# 1. 重建并离线校验 13 项机内硬件防抖 + 视频 ISP 补丁
LUMIX_ROOT=<包含 work/sdlogic/upd_v27_plain 的本地工作区> \
  python3 防抖算法/video_isp_patch/build_video_isp_assets.py
LUMIX_ROOT=<包含 work/sdlogic/upd_v27_plain 的本地工作区> \
  python3 防抖算法/video_isp_patch/video_isp_patcher.py plan

# 2. 对实拍视频运行开源三合一超级防抖（Google L1-Optimal + MeshFlow）
python3 防抖算法/video_stabilize.py <输入视频.MP4> \
  --algo l1+mesh --compare /tmp/stab_compare.mp4

# 3. 运行 Gyroflow 同源 C99 四元数去果冻核心自测
./防抖算法/gyro_stab

# 4. 暗光夜景视频 5 帧频域降噪
python3 防抖算法/video_denoise.py <夜景视频.MP4> --out /tmp/denoised.mp4
```

> 详细字节级地址与整合实施总手册见
> 852 · 全栈计算摄影与超级防抖整合实施总手册（原资料已归档）。

> ⚠ **TDL 冲突提示**：本目录 `video_isp_patch` 的电影高光滚落 17³ TDL 与 `谷歌相机算法/` 的 Google HDR 17³ TDL 使用**同一组 3 个 TDL 平面**（`0x41E9018F0/0x41E9065B4/0x41E90B278`，58,956 B），同一份 `compress_pr_app.bin` **只能二选一**，不能同时写入。详见 852 总手册 §122.6（原资料已归档）。
