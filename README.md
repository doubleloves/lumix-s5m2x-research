> **欢迎交流！B站：醒目不醒目**

# LUMIX DC-S5M2X 逆向研究

面向 **Panasonic LUMIX DC-S5M2X**（平台码 `MC8223X`，固件 V2.7，SoC `SC2006B / Milbeaut M20V`）的固件逆向、影像/对焦算法、模拟器与只读工具仓库。

仓库按**项目文件夹**组织：根目录下的每个一级目录是一个可独立阅读的项目；共享报告、旧项目资料和通用工具统一放在 [`杂项/`](杂项/README.md)。内容以静态分析、QEMU 模拟器和只读真机验证为主；**不发布固件本体、密钥、序列号、EEPROM dump 或凭据**。

[English README](README.EN.md)

---

## 一、当前状态（2026-12-29）

| 维度 | 现状 |
|---|---|
| 固件基线 | V2.7（内部 BCD `0x0274`）；58 个组件；UPD / 启动链 / RTOS / Linux / rootfs / 主程序 / 影像管线均有拆解 |
| 报告 | **604 份公开**：主系列 596 份（[`杂项/docs/`](杂项/docs/README.md)）+ af-research 8 份（[`af-research/`](af-research/README.md)）；另有教程与专题项目目录 |
| 全量交付包 | [`S5M2X_V27_字节级全量交付包/`](S5M2X_V27_字节级全量交付包/README.md)：**20,964 行**主表、38 表 XLSX、**55,598 行 / 第 1–123 章**主报告，**6,310 文件**（含 12-24 主板实拍/Codec 与 12-29 救砖深挖，约 134 MB） |
| 最新真机进展 | **FULL 1080p 60p 真 PDAF**（2026-12-21，全制式）；**机内原生精准追焦四模块 660 B 真机 DRAM 生效**（2026-12-22，7/7 回读）；**S5M2X 内建 ARRI LogC3**（2026-12-17，S1M2E 原生 1:1） |
| 模拟器 | 自制 QEMU `s5m2` 模型能跑真固件到首屏；上电／存储／USB／镜头／音频／传感器／ICC 七线已收束并统一构建（[`杂项/docs/519-模拟器1比1差距矩阵与补齐计划-20261209.md`](杂项/docs/519-模拟器1比1差距矩阵与补齐计划-20261209.md)、[`530-模拟器整体收束与回归-20261210.md`](杂项/docs/530-模拟器整体收束与回归-20261210.md)） |
| OpenHarmony | 根目录 [`OpenHarmony/`](OpenHarmony/README.md)：Linux 6.6.166 LTS + OpenHarmony 轻量软总线 / QCA9377 无线 / GPL RTOS 桥接；6.6/OH 阶段 1–2 在本地 QEMU 验证通过，尚未上真机；另已在原厂 4.19 真机完成只读硬件采样 |
| 只读工具 | **CamTop v2.8**（[`CamTop性能监测软件/`](CamTop性能监测软件/README.md)，macOS 14+ / Apple Silicon）；USB-C 控制台工具与只读探针 |
| 当前机身状态 | **2026-12-23 U-Boot `0x0379` 实机事故后变砖**（CPU3/Linux 未起，RTOS 取景 UI 仍可亮；USB 控制台、SD、菜单升级、盲刷均不可用）；`loader1=s3` / RTOS / `compress_pr` / EEP 未动。2026-12-29 救砖软件/低硬件深挖结论：零售 strap mode 7 下无软件自触发恢复入口，转 30-pin 上电实测 / BOOT_STRAP 扫描 / JTAG / BGA67 编程器兜底（见 `HANDOVER/S5M2X救砖调研交接-20261229.md`、`analysis/855`、`856` 及交付包 `36_全面深挖20261213/01_启动升级恢复/` BOOT-0137–BOOT-0157） |
| 研究边界 | 真机以只读为主；可回滚的 DRAM 补丁（拔电池恢复）单独标注；不写 NAND、不刷自制固件；危险步骤见各项目 README / 交付包说明 |


---

## 二、按文件夹看项目

> 顺序按“影像算法 → OpenHarmony 系统改造 → 对焦/AI → 色彩/系统/工具 → 全量交付 → 共享资料”。每个项目自己的 README 是第一手入口。
>
> 根目录同时保留 GitHub 标准文件：`README.md`（本文件）、`README.EN.md`、`README.zh-CN.md`、`LICENSE`、`.gitignore`。

### 1. [`谷歌相机算法/`](谷歌相机算法/README.md) — Google HDR+ 计算摄影栈

- **是什么**：面向 S5M2X 的 Google Camera 风格计算摄影算法与机内双槽菜单/OSD 补丁研究。目标是在机内（或离线）复现 HDR+、Night Sight、Super Res Zoom 与 LiveComposite 流式融合。
- **有什么**：`hdrplus_full/`（C99/NEON v10：`align.c` / `merge.c` / `finish.c` / `superres.c` / `livecomp_hook.c` / `io_dng_lut.c` / `s5m2x_hw_hdr.c/.h` / `pack_ultrahdr.py` / `gen_isp_tables_v2.py`，Mac 与 aarch64 构建、批处理工具，以及流程图 `shutter_flow.png/.svg/.md/.mmd`）；`google_hdr_patch/`（`GHDR Fast` / `GHDR Full` 双槽「只增不改」菜单、免持稳 OSD、硬件 Gamma/TDL 生成脚本与截图）；`results/`（24MP 真拍 JPG/DNG、`isp_tables/` v1 与 `isp_tables_v2/` L1/L2/L3 257×u16 硬件曲线表 + R2Y GM49、`.cube` LUT）。
- **进度**：C99/NEON 引擎已完成并升级至 v10（多线程 LUT Finishing / Ultra HDR Gain Map / `int16x8_t` 定点 FFT / Lucky Frame 选帧）；24MP 实拍验证 HDR+ / Night Sight，15 帧 24MP + 2× Super Res；LiveComposite `0x4DF4D0` 流式核与批处理 1:1 等价；59/59 项双槽菜单写回在本地 Camera-UI 模拟器通过。机内双档位 `s5m2x_hw_hdr`（H1 XM6 24MP / H2 流式异步 IM_3DNR 双 Pipe / 单拍→自动连拍 HRS 桥接 / LTM 自动曲线 / PD26 预热 / GyroEIS 回调）已代码落地并 **20/20 Mock 单测通过**，产出 16 KB `s5m2x_hw_hdr_rtos.bin`；单拍快门→机内自动连拍合成全链路流程图见 [`谷歌相机算法/README.md`](谷歌相机算法/README.md)。**全机内闭环尚待 QEMU/真机接线与实机校准**；`852` 总手册 §10–§11 与交付包 `§122` 是最新汇总。⚠ Google HDR 17³ TDL 与 `防抖算法/` 的 cinema TDL 共用同一组 TDL 平面，**只能二选一**。

### 2. [`防抖算法/`](防抖算法/README.md) — 视频硬件 ISP 与超级防抖

- **是什么**：解决 S5M2X 视频防抖、视频画质与高光层次的两层方案：机内硬件 ISP / MAX-LOCK 防抖补丁，以及离线 C99/Python 超级防抖与暗光视频降噪。
- **有什么**：`video_isp_patch/`（13 项硬件补丁的生成/校验脚本和 `data/`：PDAF F18、GyroEIS Walk 斜坡、全焦段 `BIS+OIS+EIS=1000` 矩阵、Walking IIR、V-Log 纯净 CNR 4KB、3DNR 13 档、`eis.c` 阻尼、17³ cinema TDL）；`video_stabilize.py`（Google L1-Optimal + MeshFlow + Lanczos-4）；`gyro_stab.c` 及 Mac/aarch64 产物（四元数零相位 SLERP + 去果冻）；`video_denoise.py`（5 帧 2D DFT 时域降噪）；`results/` 对比视频、陀螺仪 `.gcsv`、电影感 `.cube`。
- **进度**：13 项机内补丁在本地 QEMU 模拟器 13/13 写回校验通过；L1+MeshFlow 高频抖动自测 RMS 7.08→0；gyro / denoise 自测通过。**尚未刷入真机**。⚠ 与 `谷歌相机算法/` 的 Google HDR TDL 二选一（见交付包 `§122.6`）。

### 3. [`OpenHarmony/`](OpenHarmony/README.md) — Linux 6.6.166 LTS + OpenHarmony 轻量软总线与无线改造

- **是什么**：在保留 Core 0–2 原厂 RTOS 影像管线的前提下，把 Core 3 的 Linux 4.19 升级为 Linux 6.6.166 LTS + OpenHarmony 轻量软总线/控制面；含 QCA9377 无线、闭源 RTOS 桥接驱动开源重写、SD→NAS 直传与类 LUMIX Lab 控制面。
- **有什么**：`01-架构与协议调研/`（可行性、协议、上屏/内存边界等 27 份报告与 `H1-OH.md`）；`02-OH-L2主系统与去界面路线/`（OH-L2 综合报告、439–457 系列、demo/research/scripts/svc.jsonl）；`03-代码原型与模拟器脚本/`（ICC/ICSM/exmem 接管层与总线原型、48 项验收）；`04-外部鸿蒙生态联动/`；`05-App控制协议与OpenAPI文档.md`、`05-内核升级与无线驱动重写工程清单.md`；`drivers-and-kernel/`（4.19 SDIO/BT 补丁、3 个 GPL 桥接驱动源码与 `.ko`、5.10 平台驱动源码、6.6 内核/DTB/initramfs/用户态预编译）；`tools/`（`run-k66-emu-nas.sh`、`lumix-oh-ctl.py`、`lumix-dbg.py`）。
- **对比原厂 Linux 4.19.124 新增**：内核由 4.19 升至 **6.6.166 LTS**；QCA9377 SDIO 由 44.4 MHz 解锁到 **200 MHz**，改用主线 `ath10k_sdio`、`hci_qca`（BT 5.0）和 `USB NCM`；3 个闭源 RTOS 桥接 `.ko` 改为 **100% GPL C 重写**（16 槽硬件环 + 跨核自旋锁 + GICv3 SGI 15）；initramfs 约 **3.3 MB**、仅 3 个常驻进程、开机约 **12 MB RAM**（原厂约 48 MB）；SD 卡支持内核只读挂载 `/mnt/sd1` + TLS 1.3 WebDAV/NAS；控制面新增单进程 `oh_dsoftbus_lite` 的 UDP 5684 发现、TCP 37025 控制与 HTTP 8080 REST/媒体流。
- **进度**：本地 QEMU 中阶段 1 已全链路闭环（SDIO 200MHz、开源 `.ko` 加载、蓝牙 5.0 应答）；阶段 2 `Image-6.6.166-s5m2x` + `ath10k_sdio`/`hci_qca` + GICv3 SGI 15 + 纯净 initramfs（~12 MB RAM）+ SD→WebDAV/NAS 全链路通过。**均为本地模拟器/离线验证，未上真机写入**；真机红线不变。删减与脱敏说明见 [`OpenHarmony/PUBLISH-NOTES.md`](OpenHarmony/PUBLISH-NOTES.md)。
- **最新增补（2026-12-22 晚）**：[`07-443交付包RTOS与SMU能力深挖总表.md`](OpenHarmony/07-443交付包RTOS与SMU能力深挖总表.md) 汇总 12 组只读硬件遥测；`oh_dsoftbus_lite` 新增默认 OFF 的 Feature Menu、`/api/hwmap`、`/api/telemetry`、`/api/liveview.*`、`/api/gyro/latest`、`/dav/` 只读 WebDAV 与新 TCP 命令；新增 `oh_hdcd_lite`（TCP 8710）、HiChain/CoAP、Samgr/KV、HiLog 与 443 hwmap 只读采集源码；`lumix-oh-ctl.py` 已加对应子命令。

- **真机只读探针（2026-12-22 19:22–19:28）**：新增 `s5m2x-hwprobe`（1.7 KB，`/dev/mem` O_RDONLY）+ `tools/real-cam-hwprobe.py` 与 `real-cam-snapshots/`；原厂 Linux 4.19.124 真机确认 CCU 50 个 active gate 与 PMU/AF/AWB/LTM/R2Y/ICC/ICSM 可读，`0x16484200` 触发 Bus error → `rtos_443_hwmap.h` 改读安全 DISP 地址 `0x1648531C`/`0x16485328`。

### 4. [`af-research/`](af-research/README.md) — 对焦系统专题

- **是什么**：从索尼、尼康、S1R2 对标到 S5M2X 原生追焦改造的对焦专题；主报告 000–004b，外加 `af-global/`、`docs/`、`visual/`、`tools/`、`evidence/`、`work/` 等资料。
- **有什么**：000–004b 对焦总览/对比/原理；AF 报告、图表与调研证据；**`机内原生精准追焦优化/`** 新专题：853 总报告、826 回归报告、`manifest-precision.json`、`src/`（`cell_hyst.S` / `mov_lock.S` / `slot_hyst.S` / `tail_zero.S` / `roi2x.S` / `point_or.S`）与 `scripts/` 验证脚本。
- **进度**：**4 模块 660 B 精准对焦栈**（`PDAF-F18`、`CellHyst`、`MovLock`、`SlotHyst`）已完成 Unicorn 回归、本地 x27 首启（`diff_px=0`）与 **2026-12-22 真机 `04DA:2370` EL3 v4 纯 DRAM 7/7 回读**；P0（60Hz PDAF + S1R2 AF-C）、`TailZero`、`B3v2`、`ROI2x` 已完成 Unicorn 验证并离线打包，**尚未上真机**；S1R2 `59_hm_d_reid.bin` / 眼部模型仅调研评估。与 [`1080p-full-60p-pdaf/`](1080p-full-60p-pdaf/README.md) 的硬件读出专题职责独立、可叠加。

### 5. [`ai-recognition/`](ai-recognition/README.md) — AI 识别与 Sony AF 专题

- **是什么**：S5M2X 机内 AI 识别（“AI 看见谁 → AF 对谁”）的全景分析、Sony AF 移植/仿真与优化路线；与 `517-外置AI识别-总方案.md` 一并归档。
- **有什么**：470–499 / 514–517 系列报告，[`AI识别全景-合订本.md`](ai-recognition/AI识别全景-合订本.md)，多份 HTML 图谱与 5 份 XLSX 数据表，`sections/ data/ evidence/ tools/`；[`517-外置AI识别-总方案.md`](ai-recognition/517-外置AI识别-总方案.md)。
- **进度**：已完成静态架构梳理（两套 AI 栈、7 个模型、320×212 输入、两阶段推理、13×5 选格、AI→AF 交接、全链路优化与失败重试分析）；原生补丁 A/B1/B2/B3、AF v2 等完成 Unicorn/x27 级离线验证，**部分待真机 A/B，未进行真机写入**。CFA/分辨率/路线以各报告为准。

### 6. [`arrilogc3/`](arrilogc3/README.md) — 原生 ARRI LogC3

- **是什么**：S5M2X 内建 ARRI LogC3 的可行性、曲线标定、S1M2E 参数对齐、机内 LUT / 原生录制链与真机验证。
- **有什么**：164 / 176 / 543 / 544 与 591–667 系列报告；`paired/` 对齐计划/脚本/数据；[`s1m2e_1to1/`](arrilogc3/s1m2e_1to1/) 复现包（`apply_camera.py`、`prepare_data.py`、CSV 数据源、manifest、runbook）；[`ARRILogC3-安装学习指南.md`](arrilogc3/ARRILogC3-安装学习指南.md)、`arrilog-extract/`、`tools/`、`images/`、`emu/`。
- **进度**：**2026-12-17 S5M2X 内建 ARRI LogC3 真机通过**（S1M2E 原生 1:1）；提供三条安装路线与“怎么改”的 667 教程/复现包。大体积 LUT 与官方第三方包不公开，二进制片段由 CSV 重建。

### 7. [`lumix-core/`](lumix-core/README.md) — S5M2X 功能底座

- **是什么**：S5M2X 功能与 UI 的离线原型：插件宿主、中文菜单网页、设备端菜单与 OSD 叠加实验。
- **有什么**：`core.c`、`plugins/`、`Makefile`；[`menu/Lumix-Core.html`](lumix-core/menu/Lumix-Core.html)（1140 项原厂菜单 + 8 套主题，单文件离线网页）与构建/校验脚本；`device/`（aarch64 静态设备端菜单，仅本地模拟器）；`images/overlay6–8` 等 OSD 安全区实验截图。
- **进度**：宿主/网页菜单已完成，设备端菜单在本地模拟器上屏并可操作（960×640，`diff` 对照通过）；相机界面共存、硬件按键测试在模拟器上有初步结果。**未连接真机，真机帧缓冲/按键/表单尚未验证**；“原厂功能”只可浏览，不能修改；输入归属、UI 弹窗避让等仍待解决。

### 8. [`CamTop性能监测软件/`](CamTop性能监测软件/README.md) — 只读性能监测器

- **是什么**：macOS 14+ / Apple Silicon 原生**只读**性能与内存监视器，经 USB-C 调试控制台（`04da:2380`）读取 RTOS 三核、Linux CPU3、508 个任务、SMU 账本与任务栈。
- **有什么**：[`源码/`](CamTop性能监测软件/源码/)（Swift + build.py + 相机端只读 `readmem` 工具）；[`软件/CamTop.app`](CamTop性能监测软件/软件/CamTop.app) 与 `CamTop-Mac.zip`；`文档/`（SMU/RTOS 内存、性能影响、任务身份、等待口径与复核）；`预览/`（真实采样图表和界面）。
- **进度**：**v2.8（build 20）**，2026-12-21 真机验收通过：state43 真状态、`rdy`/`tick` 单进程采样、GPU2D 真实占空等；16 项测试 PASS、`--offline-check` PASS。只读 `/dev/exmem` + `/proc`，**不写相机 RAM/NAND/固件/SD**；无相机时可日志回放。

### 9. [`1080p-full-60p-pdaf/`](1080p-full-60p-pdaf/README.md) — FULL 1080p 60p 真 PDAF（硬件读出）

- **是什么**：FULL 图像区域 1920×1080 >30p 时，把传感器读出从原厂 h2v2 的 `SDM18` 切到 `ims25` 1×3 的 `SDM10`，恢复相位信息的硬件读出专题。
- **有什么**：置顶 [`FULL_1080P60_TRUE_PDAF_GUIDE_20261221.md`](1080p-full-60p-pdaf/FULL_1080P60_TRUE_PDAF_GUIDE_20261221.md)；01 成功路径与工具、02 离线分析（246 份）、03 阶段报告/总纲（192 份）、04 实验数据/日志（1,194 份）、05 工具、06 历史文档、07 重复文件清单；总计 1,724 文件。
- **进度**：**2026-12-21 真机多制式实拍通过**（59.94p / 50p / 48p / 47.95p / VFR；合焦 + 满幅 + 追焦）；配方 29 段 / 172 B，核心结论已并入交付包 [`§121`](S5M2X_V27_字节级全量交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md) 与 `PD2121-*` 行。100% DRAM-only，不写 NAND/EEPROM，拔电池回滚。**已收束**。

### 10. [`S5M2X_V27_字节级全量交付包/`](S5M2X_V27_字节级全量交付包/README.md) — 443 全量交付包（权威数据）

- **是什么**：本仓库的**单一全量成果包**（原名 443 交付包）：字节/寄存器级拆解、实测、图表、复核与反编译的权威入口；不是单独的“项目文档”，而是所有项目可回流的数据底账。
- **有什么**：`01_图谱`（单文件交互 HTML）、`02_总表`（38 表 XLSX）、`03_报告`（单一全量报告，55,598 行，第 1–123 章）、`04_QA`、`05_数据/master_rows.csv`（20,964 行 × 18 列）、`06_修改索引`、`07_版本差分`、`08–24` 各域证据、`36_全面深挖20261213/`、`37_参数复核20261215/`（复核 + 1,414 函数/375,694 指令伪代码）。
- **进度**：2026-12-21 并入 FULL 1080p60 真 PDAF（`PD2121-*` 21 行 + §121）；**2026-12-22 只增不改地并入**新增的 60 行 `GC22-*` / `STAB22-*` / `AF22-*`（20,904→20,964）及 **§122–§123**，并同步 XLSX 明细/WF 表/总览与索引。**原有 20,904 行记录与既有章节保留，新增为追加**。不包含固件本体、密钥、EEPROM dump 与凭据；合规排除项见包内 [`PUBLISH-NOTES.md`](S5M2X_V27_字节级全量交付包/PUBLISH-NOTES.md)。
- **重要边界**：Google HDR 17³ TDL 与 cinema 17³ TDL 写同一组平面，只能二选一（[`§122.6`](S5M2X_V27_字节级全量交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md)）；`37_参数复核20261215/` 以旧 20,883 行快照复核，新的增补不改写其结论；与旧章节冲突时按新章节/复核口径。

### 11. [`杂项/`](杂项/README.md) — 共享资料与历史归档

- **是什么**：2026-12-22 将原根目录的共享资料归并到这里，根目录只保留项目文件夹与 GitHub 标准文件。
- **有什么**：[`docs/`](杂项/docs/README.md)（主系列 596 份编号报告，以及 `README.md`/`INDEX.md`/`UPDATE-CHECKLIST.md` 与 852 总手册）；[`projects/`](杂项/projects/README.md)（8 个项目：handover、af-tracker-v3、af-native-s5x27 等）；`images/`、`visual/`、`tools/`（UPD/PTP/exFAT/PICO/blindkey/rtosdump/ddrtrain）、`data/`。
- **进度**：已随 2026-12-22 根目录整理迁移，全库相对链接与索引同步；后续共享工具/旧报告放这里，**新项目仍直接放根目录**。

---

## 三、当前主要成果

- **固件与写入原语**：UPD 包解密/解析/重打包；通过修改 UPD 目录记录 `logical` 可写任意 flash 地址；`eep_fix+0x1801A` 的 policy 控制 ECDSA 跳过。恢复通道只在部分下游分区成立，`loader1` / `program#0` / `compress_pr` 损坏无软件恢复（当前机 `loader1=s3`，`PLAY+半快门` 是黑屏陷阱）。
- **画质“变差”的原因**：S5M2 V1.1 → V2.0 的 V-Log 色度降噪从 `148/111/74/37` 变为满量程 `1023/768/512/256`，后续版本保持——解释了“更新后 V-Log 变糊”的观感。
- **对焦机制**：`0x374450` 是“镜头位置 → 光圈 F 值”的门限判断（不是 DFD 判定）；S5M2X 默认 F8.0 以上把 PDAF 回退 DFD，S1R2 更宽松；相关结论见 `284–286` 与交付包早期章节。
- **FULL 1080p 60p**：不再移植 S9 #19，改用本机 `ims25` 1×3 的 SDM10 + OB/TG/param 的 29 段 172 B；真机多制式通过（`§121`）。
- **机内原生精准追焦**：4 模块 660 B 真机 DRAM 7/7 回读；P0 / TailZero / B3v2 / ROI2x 在 Unicorn/x27 验证并离线打包（`§123`、853）。
- **计算摄影与防抖**：Google HDR+ / Night Sight / Super Res / LiveComposite 本地引擎；13 项视频 ISP/MAX-LOCK 防抖补丁与离线超级防抖（`§122`、852）。
- **OpenHarmony 系统改造**：Linux 4.19 SDIO 200MHz/蓝牙 5.0 解锁；Linux 6.6.166 内核 + 重写 GPL RTOS 桥接 + OpenHarmony 轻量软总线 + SD→NAS 全链路，本地 QEMU 已通过，未上真机。
- **模拟器与工具**：真固件 QEMU 首屏与多子系统；CamTop v2.8 只读性能监测；`杂项/tools` 的 UPD/PTP/exFAT 等只读工具链。

---

## 四、推荐阅读路径

1. **想知道全貌** → 本页 → [`S5M2X_V27_字节级全量交付包/README.md`](S5M2X_V27_字节级全量交付包/README.md) → 主报告 `§121–§123`。
2. **对焦** → [`af-research/README.md`](af-research/README.md) → [`机内原生精准追焦优化/README.md`](af-research/机内原生精准追焦优化/README.md) → 853 → 交付包 `§123`。
3. **Google Camera / 防抖** → [`谷歌相机算法/README.md`](谷歌相机算法/README.md)、[`防抖算法/README.md`](防抖算法/README.md) → 852 → 交付包 `§122`。
4. **AI 识别 / ARRI LogC3 / 功能底座** → [`ai-recognition/`](ai-recognition/README.md)、[`arrilogc3/`](arrilogc3/README.md)、[`lumix-core/`](lumix-core/README.md)。
5. **OpenHarmony 系统改造** → [`OpenHarmony/README.md`](OpenHarmony/README.md) → `drivers-and-kernel/README.md` → 项目内 `02-OH-L2…/reports/`。
6. **历史编号报告** → [`杂项/docs/README.md`](杂项/docs/README.md) 与 [`杂项/docs/INDEX.md`](杂项/docs/INDEX.md)（文档索引/分类）。
7. **版本差分、复核与反编译** → [`杂项/docs/443-S5M2X_V27_字节级寄存器级全拆解.md`](杂项/docs/443-S5M2X_V27_字节级寄存器级全拆解.md) 摘要指针 → 交付包 `37_参数复核20261215/`。

---

## 五、安全、合规与许可

- **只做自有设备研究**：以静态分析、模拟器和只读真机为主；不碰他人设备。
- **真机红线**：不写 `/dev/nvmd0`（NAND）；不用 `/dev/mem` 改 `loader1` / `program#0` / `compress_pr` 等关键区；不按 `PLAY + 半快门`；只走已标注可回滚的 DRAM 补丁（拔电池 5–10 秒恢复原厂），危险变更须先具备恢复条件；SD 卡更新只走官方 UPD 路径。
- **发布边界**：不发布固件本体、解密组件、密钥（只留指纹）、相机序列号、EEPROM dump、服务器凭据或他人私有材料。完整说明：[`S5M2X_V27_字节级全量交付包/PUBLISH-NOTES.md`](S5M2X_V27_字节级全量交付包/PUBLISH-NOTES.md)。
- **许可**：代码 MIT；文档 CC BY-NC 4.0。详见 [`LICENSE`](LICENSE)。仅供研究，不提供担保；刷机/改机有风险，后果自负。
- **发布纪律**：报告、索引、README 同批更新；写报告前查重、真机前先读代码、只改一个变量（见 [`杂项/docs/UPDATE-CHECKLIST.md`](杂项/docs/UPDATE-CHECKLIST.md)）。

---

## 六、更新记录

> 完整历史在下方（也见 git log）；每次同步要求报告、索引和 README 同批更新。路径自 2026-12-22 起：主系列文档在 [`杂项/docs/`](杂项/docs/README.md)，共享资料在 [`杂项/`](杂项/README.md)。

| 日期 | 新增 | 说明 | 提交 |
|---|---|---|---|
| 2026-11-30 | 初始发布 | 21 篇英文文档（2026-12-10 已撤下）、工具链、两条写入原语 | `4ffaf38` |
| 2026-12-01 | 127–158（30 份） | 固件白盒、追焦根因、色彩管线差分、隐藏功能 | `896b4cc` |
| 2026-12-02 | 160–173（14 份） | 模拟器跑真固件、NBG/Acuity 工具链、关 DFD 补丁、使用手册 | `d835c41` |
| 2026-12-02 | 174–201（27 份） | **画质"变差"结案**（V-Log CNR 148→1023）、**无恢复通道**、**S5M2 钥匙确认**、带宽 ≈10.6 Gbps、模拟器运行时补丁、协同对焦、SD 卡 BUG | `a2d67b1` |
| 2026-12-02 | 202–229（23 份） | 模拟器过首屏、镜头握手、**U-Boot SD 补丁验证并修正**、**EL3/SMC 入口**、32 位 DRAM 别名、EEPROM 备份（`policy=1`）、8 字节 SD 驱动修复、公开项目侦察 | `1fe1b5c` |
| 2026-12-03 | 235–250（30 份） | **0x48 64 位读**、**盲扫找钥匙闭环**、**恢复通道修正**（原厂 `.upd` 分区块可救）、27 版功能考古（0 砍）、510 TCB、去 Linux 化评估、整机 236 系列 | `0caf738` |
| 2026-12-03 | 230 / 231 / 234 / 251–253（6 份） | **DDR 训练记录 `0x65F8` 定案**（8 GiB 物理 / 6 GiB 地址空间）、**0x48 非安全 2 GiB 窗口**（地图重绘）、EL3 stub 三版硬伤定案、闪光灯故障分流、第五批归档说明（公开版） | `1f612e5` |
| 2026-12-03 | 244 更新 + 254–261（8 份） | **4 KiB / 4 会话 / ≈8 秒找钥匙**、**TrustZone 边界**、SMU 1000 槽账本、8 GiB 占用审计、模拟器 `eeb9469`、恢复通道 QEMU（`0xC201`）、blindkey 首跑、S1R2 审计；`tools/blindkey` 升到 1.1.0 | `eceea4f` |
| 2026-12-03 | 262（补传 1 份） | **SD 卡启动系统深挖**：loader1 只走 NAND、无 SD 头字段；U-Boot 层可用 MBR+FAT32 + 官方 `kernel.gz`/DTB 从 SD 启动；Boot ROM 的 SD 路径仍未证 | `a7ef722` |
| 2026-12-03 | 265 + af-research 000–004b（7 份）+ 2 个 HTML | **450 MiB“未归因内存”= 地址空间补集**（真实内容 ≈68 MiB，308 点真机扫描）；**mode 18 vs 23**（水平合并杀死 PDAF）；**13×5 是几何选择层、不是降采样**；两处补丁 = “DFD 可用时也建 PD 区”；**尼康 Z6 基址 `0x10000000` 与模块布局**；`pdaf-explained.html` 18 幕、新增 `memory-8g-explained.html` 15 幕 | `15b11e5` |
| 2026-12-03 | 268–286（11 份）+ 190 / 194 更新 | **对焦机制重大更正**（`0x374450` 是光圈/F 值门，PDAF 先、光圈门不过才回退 DFD）；**h=1 五项补丁 QEMU 全验证**；真机十个 AF 参数 10/10（默认 F8 分支）；**compress_pr 写坏无软件恢复**；SD 启动三条路径与救砖矩阵；CineD 引文溯源（没测过 S5M2）；S1M2/G9M2 色彩管线；连拍 180 张限制真相 | `90b331a` |
| 2026-12-04 | 372–379（7 份；374 留本地） | **HJ Shell 185 条命令 + 文件式调试台真机首跑**（212 B DRAM 补丁，`wr` 落盘成功，拔电池回滚）；**取景左半**收敛到显示路径（改 `VdOut[18]` 无效，需 EL3 读桩）与 VOU 13 段表；console tee 三补丁定案；**RTOS 库式 T-Kernel + 三条注入路**；**色彩/对焦/测光/AI 四套最底层参数**（41×19 PD、光圈门 F8/F18、CC2 9 矩阵、AI 13×5） | `3f85c74f65c1d11085d5d2af710acfa71db04ad5` |
| 2026-12-06 | PDAF 勘误（无新报告） | **旧 11/18 幕动画存档**，`pdaf-explained.html` 换为更正版单页；134 / 158 加勘误头（"DFD 为主"被 284/285/286 推翻——真实结构是 **PDAF 先、光圈门/覆盖不过才回退 DFD**，`0x374450` 是光圈门非 DFD 判定）；三份 README/INDEX 同步。 | `b225ce6` |
| 2026-12-07 | 442–453（12 份）+ ram-patch-tutorial（1 份） | **全库字节级/寄存器级拆解**（443，15k 行）+ V21–V27 版本差分 + DISP/格式深挖（445）+ **全库一致性审计 280 条修正**（446/453）+ 全项目链路完整性审计（449）+ MakerNote 197 与 CameraIFD 89 不对应结案（450）+ 只读系统清单（451）+ SD 优先/NAND 回退方案（452）+ H1 左半显示层排除（442）。452 重号已解决：勘误表改为 453。 | `3605d4f` |
| 2026-12-07 | 444 正篇 + 454（2 份，补发） | 补齐第十二批遗漏：444 逐字节差分正篇（3263 行）、454 loader1/USB 救砖说法核验（741 条 ADRP 实证 loader1 内 0 处 USB）；同步修复 README 中英文进度表与目录树统计不一致（163/176 → 178），`docs/INDEX.md` 补第十二批分类表。发布版按清单泛化私有仓库标识与构建机用户名。 | `a42fdf8` |
| 2026-12-10 | 443 交付包（初始 238 文件 / 约 30 MB；2026-12-14 已全量更新为 500 文件 / 约 47 MB） | **443 全量资料入库** `S5M2X_V27_字节级全量交付包/`：4.8 万行完整版（含 2026-12-09 §117 运行期业务流程）、8022 行总表 xlsx、17 工作流交互图谱 HTML、QA/审计 CSV、13 版 eep 差分表与真机寄存器页 dump（43 个 1 KiB）；`docs/443` 加完整版指针。发布版脱敏本机路径、构建机用户名与外部来源标识，密钥本体 0 命中。 | `99f7ad7` |
| 2026-12-10 | 撤下 docs/01–21（21 份） | 早期英文专题从公开树移除，46 处引用改指中文报告（132/128/183/137/131/130/136/145/210/204/453/161/156）；`docs/README` 未收录说明记录撤下；`UPDATE-CHECKLIST` 增“第 0 步：同步与脱敏三查”。 | `1ea5a33` |
| 2026-12-10 | 53 份漂移报告回填 | `analysis/` 比 `docs/` 新的 53 份全部重新脱敏同步（盘符/构建账号/外部材料名/密钥路径/代理出口 IP 已泛化）；`docs/INDEX` 报告大小与总数重算；扫描 CLEAN、`.md` 断链 0。 | `2796d7f` |
| 2026-12-10 | af-research 全集 + AI 识别全景 | `af-research/af-global/` 51 份框架文档、`af-research/docs/` 对焦系列（含 14/16/18–27、534/536）、`af-research/visual/`、`research/` 调研笔记；`ai-recognition/` 470–490（含合订本 589 KB、5 张 xlsx、4 张图谱、sections/data/tools）；`517-外置AI识别-总方案.md`；另有 `af-research/work/` 纯文本证据 127 份（md/txt/csv，1.6 MB）。已脱敏并 0 断链。 | `a62fb45` |
| 2026-12-10 | 发布规则（无新报告） | 固化“每次同步必须同批更新 README”：`publish.py log` 生成日志行、`status` 检测“改了 docs 没改 README”；UPDATE-CHECKLIST 第 0 步增 README 检查项。 | `3ea50c9` |
| 2026-12-14 | 443 全量更新 + projects/ 9 个项目 | **443 交付包全量换代**：`S5M2X_V27_字节级全量交付包/`（500 文件 / 约 47 MB，含 2026-12-13 深挖增补 35/36 目录、第 118 章、20,883 行 canonical 表；合规裁掉 3 个 EEPROM/固件/参数块文件，见包内 `PUBLISH-NOTES.md`）；**项目资料归档** `projects/`：60pPDAF 交接包、arrilogc3、handover、oh-l2、openharmony、camprof、win-service-handoff、v5-package-docs、misc-learning；新增 `visual/h1_h2_oversampling.gif`。全库重新脱敏（家目录 / 盘符 / 构建账号 / 公网地址 / 外部标识）；另同步 808 到最新（新增 §34 R26 AFPB/STAT.AF 归因实验）。`.md` 断链 0。 | `2b9edc8` |
| 2026-12-14 | 443 深挖合并（单一全量文件） | **把 2026-12-13 深挖全部并入三个主文件**：`03_报告` 第 118 章全量 + §118.10 七域正文（单一全量报告 51,592 行 / 3.4 MB）；`02_总表` 合并 15 张“深挖-*”表（共 38 表）；`01_图谱` 合并深挖视图（单文件 11.3 MB）；删除原 118 增补报告 / 深挖增补总表 / 深挖增补图谱 3 个文件；`36_全面深挖20261213/` 保留为原始证据。发布副本 498 文件 / 约 48.7 MB，`.md` 断链 0、扫描 CLEAN。 | `be6b0f8` |
| 2026-12-14 | arrilogc3 提升为一级目录 | **把 ARRI LogC3 同项目文件归并到顶层 `arrilogc3/`**：原 `projects/arrilogc3/`（86 文件）+ `analysis/164/176/543/544` 报告 + `ARRILogC3-安装学习指南.md` + `arrilog-extract/` + `tools/`（arrilogport / post_lut / arrigap 脚本与 DCTL）+ `emu/`（模拟器 patch 配置）；大体积 LUT、ARRI 官方第三方包、`.bin` 固件记录留本地（见 `arrilogc3/PUBLISH-NOTES.md`）；`projects/` 由 9 个项目调为 8 个。`.md` 断链 0、扫描 CLEAN。 | `35133ec` |
| 2026-12-15 | 809–825（17 份）+ 443 更新 + 新项目 | **真机 PDAF 定位总报告（810）与 A12-W 真机（809）**：FULL 16:9 59.94p 录制打通、真 PDAF 根因（PD 走 fill 链 vs 361 文件链）；上机执行单/未闭环台账/离线收口（813–820）；**AF Lab v3.3–v3.5** 与索尼/尼康对比（821–824）；**S1M2E 对比**（824/825）；round11 交接/复盘（822/823）。**443 交付包追加第 119/120 章** + 附件 `S5M2X_V27_字节级全量交付包/37_参数复核20261215/`（4,682 文件 / 51.8 MB）；`arrilogc3/` 新增 636–664；新增一级目录 `lumix-core/` 与 `projects/af-tracker-v3/`、`projects/af-native-s5x27/`。全库重新脱敏（盘符/家目录/构建账号/构建主机/外部标识）；`.md` 断链 0、扫描 CLEAN。 | `de351fb` |
| 2026-12-15 | 443 合并为唯一交付文件夹 | **原独立复核附件并入 443 交付包**：`S5M2X_V27_字节级全量交付包/`（**5,180 文件 / 约 101.3 MB**）成为唯一交付文件夹，内含 `37_参数复核20261215/`（复核报告、20,883 RID 逐项复核 CSV、`参数复核.xlsx`、114 条关键更正、1,414 函数 / 375,694 指令伪代码）；原 `delivery/443-S5M2X_V27-20261214/` 与 `delivery/443-参数复核-20261215/` 合并删除；主包 README / README-给接收方 / 报告 / 复核说明统一口径（权威顺序、合并与去重、历史证据保留）；本地 `analysis/443-S5M2X_V27_交付包/37_参数复核20261215/`、AGENTS/analysis 文档与复跑脚本路径同步更新。`.md` 断链 0、扫描 CLEAN。 | `f717d4b` |
| 2026-12-14 | 455–808（407 份）+ 3 份更新 | **60p/FULL16:9 PDAF 全量战役**（534–808：最早断点、v7–v8 探针、注册行 / 行身份 / fatal 链、P6/P2/P3 上机、全量总文档 788 与可行路径 796）；**USB-C 调试控制台真机打通**（511/512）；**模拟器七线收束与统一构建**（519–527/530/535）；**原生 ARRI LogC3**（543/544/591/592）；camprof（578–581）；**机内原生追焦 N1/N1-B**（799–806）；救援链收尾（455–468）。发布副本统一脱敏（家目录 / 盘符 / 构建账号 / 外部标识），密钥 0 命中、`.md` 断链 0。漂移豁免：`analysis/README.md` / `analysis/INDEX.md` 为本地工作索引（与公开树同名不同文件，不参与同步）；`443` 保持精简公开版 + `S5M2X_V27_字节级全量交付包/` 完整版指针，不覆盖。 | `0fac2c9` |
| 2026-12-17 | `arrilogc3` 665–667 + `s1m2e_1to1/` | **S5M2X 内建 ARRI LogC3（S1M2E 原生 1:1）真机通过**：665 原生实现对照与数据缺口；666 可上机包 + 真机执行/首拍；**667 改造教程（怎么改）** + `s1m2e_1to1/` 复现包（CSV→prepare_data.py 重建 .bin，SHA 校验）。数据链：set54 rec27/28 variantC、S1M2E 原生 TDL id9、CC0/CC2、20 项 UI、E0C 选择。同曝光三脚架 Standard→ARRI 验证 log 响应；无 S1M2E 实拍参照，边界（图标仍 HLG 2100）已注明。`.md` 断链 0、扫描 CLEAN。 | `4f50fd8` |
| 2026-12-18 | `CamTop性能监测软件/` | **CamTop 2.3（build 15）源码 + 可运行 App 公开**：macOS 原生只读监视器——RTOS 三核 + Linux CPU3、508 任务逐核/功能分组、SMU 1000 槽账本 + RTOS 内存/任务栈、5 Hz 高频采样自动出图、各核峰值 Top3 任务（TSK 编号 + 中文业务 + busy%）、SMU/RTOS 内存面板；`源码/`（Swift + build.py + 相机端 readmem/camrec 工具源码与预编译）+ `软件/`（CamTop.app、CamTop-Mac.zip）+ 文档 + 预览。只读 `/dev/exmem`，不含固件/dump/密钥；`Tests.swift` 依赖的本地夹具未随包发布。`.md` 断链 0、扫描 CLEAN。 | `64100e0` |
| 2026-12-18 | AF / AI 专题提升为根目录 + 相关文档梳理 | **`docs/af-research/` → `af-research/`、`docs/ai-recognition/` → `ai-recognition/`**（243 / 141 文件，各约 4.3 MB）；`517-外置AI识别-总方案.md` 从 `docs/` 归入 `ai-recognition/`；根 README 目录树/报告计数、`docs/README.md`、`docs/INDEX.md`、两专题 README、`projects/handover/README.md` 及全仓库相对链接同步（`.md` 断链 0、扫描 CLEAN）；`docs/` 保留 596 份主系列编号报告。 | `a63c4bf` |
| 2026-12-18 | 交付包改名并提升到根目录 | **`delivery/443-S5M2X_V27-20261215/` → 根目录 `S5M2X_V27_字节级全量交付包/`**：去掉 `delivery/` 层；根 README（目录树/引用）、`docs/README.md`、`docs/INDEX.md`、`docs/UPDATE-CHECKLIST.md`、`docs/443-…`、CamTop 文档、`.gitignore` 例外及交付包内 4 条跨级 docs 链接同步（`.md` 断链 0、扫描 CLEAN）。 | `59eade8` |
| 2026-12-19 | CamTop 2.4（build 16） | **加速器 / 专用模块 + 等待/就绪分析 + 任务身份复核**：9 类任务 busy 代理（GPU 5 / NPU-AI worker 2 / AF 5 / ISP 76 / postboot3 74 / postboot1 7 / postboot5 11 / Sensor 12 / Audio 2）；`readmem mem` ACC 9 列 + 采样图表 1200×1250；`readmem hw` 只读探测 GPU2D/CNN/XM6（实验性）；`readmem states` 20 Hz 采样 active/current B + TCB 队列链 → run/ready/wait/other + 唤醒/s + 非CPU%；按 248/236-b/443 收紧归属（NPU 与 AF 分列、postboot3/1 不再统称 VCL/图形）；App/zip v2.4 build 16；`.md` 断链 0、扫描 CLEAN；`readmem hw/states` 真机待验证（相机离线）。 | `4aa3168` |
| 2026-12-20 | CamTop 2.4 真机验证 | **真机实测通过（2026-12-20 08:09–08:12）**：5 s 扫描 508/508；加速器 9 类实值（GPU 0.02%、NPU-AI 0.25%、AF 0.67%、ISP 28.69%、postboot1 3.13%…）；`readmem hw` 成功（`/dev/mem`：GPU2D idle=`0x7FFFFFFF`/model `0x355`、CNN_CTRL1=`0x0000F411`、PSUMON0=`0x00030003`）；`readmem states` 100 样本/20 Hz/5 s（平均 运行 3.0/就绪 194.7/等待 304.8/其它 5.5）；IAFPTSK 等待 97.0%；5 Hz 采样 51 样本/10 s、29 列 CSV、2400×2500 图表；真机图表 `预览/freq-chart-real-20261220.png`。状态分类仍为推断；直方图 A/B 未做。 | `bda1f03` |
| 2026-12-20 | CamTop 直方图 ON/OFF A/B | **真机 ABBA（ON→OFF→OFF→ON，4 轮 × 5 s 扫描 + 10 s/20 Hz 状态采样；508 任务）**：未发现“关直方图→AF 等待下降/CPU 降低”的支持证据——全机平均状态几乎一致（ON 就绪 194.5–194.8 / 等待 304.7–304.8；OFF 194.4–194.5 / 305.0–305.1）；TSK1042/1043、ISP 前端、VIF 基本重合；IAFPTSK ON 均值 wait 96.3% vs OFF 98.0%、wake 0.67 vs 0.35/s，但 ON1b=98.0%/0.4/s 与 OFF 一致（ON 组内不一致）；CPU busy 轮间波动远大于疑似效应；仅测调度/CPU 代理，非 AF 实际速度/准确度。报告+原始数据 `CamTop性能监测软件/文档/ab-histogram-20261220.md` 与 `…/ab-histogram-20261220/`。 | `b6f891f` |
| 2026-12-20 | CamTop 直接指标方案 + 录像分析器 | **AF 实际合焦时间 / 追焦成功率 / 视频流畅度 + 显示内容 D0/D1/D2 矩阵方案**：1080p60 清晰度跌落→恢复（合焦时间代理；PTP 可用时 AFStatus `0xFFFE→0x0000`）、移动目标 ROI 清晰帧占比/失焦段（追焦保持率）、`stts` 帧间隔/重复冻结帧/目标位移跳变（流畅度）；新增 `源码/tools/video_focus_analyzer.py`（OpenCV + 自解析 MP4/MOV `stts`），已在 1080p60/4K30 样本（510/270 帧，16.68/33.37 ms）与合成 AF-S（恢复 983/500 ms）/追焦（in-focus 66.7%、位移中位 5.00 px）验证。相机离线、无 HDMI 采集卡/SD 挂载、2380 调试口下 PTP 不可用 → 真机数据待采集；方案见 `CamTop性能监测软件/文档/direct-af-video-measurement-plan-20261220.md`。 | `7ac9fba` |
| 2026-12-20 | CamTop 等待口径勘误 + CPU 占用复核 | **旧“就绪%”不是等 CPU**：5 段 20 Hz 状态 + 5 次扫描复核发现约 **192 个 `a_ticks=0`/busy=0 任务 Q2=100%**，构成旧“就绪 194.7”的主体；CPU0 活跃任务 Q2 合计 78.6% 仍 > 空闲 60.9% → 不可能是 runnable。撤回“就绪=等 CPU/CPU 排队”解读；AF/AI 高 wait 是对象等待。当前 CPU 未饱和：非空闲 **37.5–44.0% / 10.2–18.7% / 30.9–44.0%**（CPU0/1/2；空闲 56–90%），无持续 CPU 排队证据；SCOJTSK/IAFPTSK wait 100/97%。真正 CPU 等待需 TCB 状态字/就绪队列或 wake→run 延迟（未定位）。报告 `文档/cpu-wait-recheck-20261220.md` + 数据 `文档/ab-histogram-20261220/{analyze_cpu_wait.py,cpu-wait-analysis.txt}`。 | `2397e0a` |
| 2026-12-20 | CamTop CPU 峰值 + 多核均衡复核 | **1008 个 1 s 实时样本**：CPU0 均值 40.0%（max 55.0）、CPU1 15.5%（max 48.8）、CPU2 39.7%（**max 82.1%**）；CPU2 18 次 >60%、1 次 >80%，无 >90 / 持续满载；**CPU1 在 1005/1008 样本中最低**（亲和 242/141/120/5；GPU multi 0.2%）；CPU2>60% 时 CPU1 也升至均值 28.3%（max 48.8），最高峰 09:03:21 = 47.2/47.3/82.1 → 不是“CPU2 爆满、CPU1 闲置”；峰值窗口与切显示/插 SD 操作重合，需事件标记复测。报告 `文档/cpu-wait-recheck-20261220.md` §6。 | `3dee775` |
| 2026-12-20 | CamTop 2.5（build 17）逻辑修正 | **Q2 口径落地 + 等待导出 + 串口健壮性**：旧 ready→Q2（`readmem states` 输出 q2，旧 ready 兼容解析）；UI 改 Q2（旧称就绪）、增活跃/休眠列、删“等CPU”文案；等待/Q2 采样导出 CSV+JSON（508 行 + 元数据）；串口 open 20×150ms 重试 + 连接 2.5s echo 探针 + 无响应自动重试；`readmem` 加 `v2.5-q2` 自动重传；逐核 core=亲和掩码/核分工说明；16 项测试 PASS、`--offline-check` PASS；真机验证（21:59–22:00，全显示 ON）：扫描 508/508 CPU0 63.9/CPU1 55.3/CPU2 82.6%，等待/Q2 100 样本 运行 3.0/Q2 177.6/等待 311.6/其它 15.8（活跃 112/休眠 396），导出 508 行 CSV/JSON 成功；zip SHA-256 `1684743516b2d5c02fec3e7a27b9ac7cc43bf0540ebe21ea41824302b693bcb6`。 | `f6ea110` |
| 2026-12-21 | 1080p FULL 60p 真 PDAF 达成（并入 443） | **FULL 图像区域 · 1080p 全制式（59.94p/50p/48p/47.95p/VFR）原生相位对焦真机通过**：`ims25` 1×3 / `T0[42..49]=10` / SDM10 7×u16 相位子表 / ÷3 回调 / OB(24,8)·VdOut10 OB(24,6) / TG linebase 200 / 12 行 param byte7=1；共 29 段 172 B。已并入 443 交付包（不新增目录）：主表 +21 行 `PD2121-*`（20,883→20,904）、03_报告 第 121 章、02_总表 XLSX 同步。 | — |
| 2026-12-21 17:25 | 恢复 `1080p-full-60p-pdaf/` 独立专题证据目录 | 提交 `3299ffb`（15:36，合并进 443）当时把 1,724 文件/约 50 MB 的专题目录整个撤掉，只并入少量核心结论（§121、21 行、29 段等），其余 1,654 文件不在 HEAD。已从 `6fa59b8` **原样恢复 1,724 文件**（1,194 实验数据/日志、246 离线分析、192 阶段报告等）；`README` 加恢复说明并回链 443 §121，443 合并结果保持不动。 | — |
| 2026-12-21 | CamTop 2.8（build 20）— state43 真状态/rdy/tick/HW 占空 + 真机验收与 D2 更正 | **v2.5→v2.8**：`readmem states` 改 **state43 真状态**（`+0x43`；`rdy`=state1 且不在 B=真等CPU；`+0x18` 等待对象；`wait`=事件等待；`other`=0/4/6/8；UI `等CPU%`+等待对象；旧 Q2 日志兼容）；`readmem rdy` 单进程快照+自动重试；`readmem tick [mem]` 单进程；`readmem trace`+`trace_analyzer.py`；`readmem hw [ms] [hz]` 500Hz（GPU2D 引擎 busy；NPU/DSP 仅唤醒态，非利用率）。**真机**：v2.8 验收 13:53–13:54 `tick` CPU 42.6/19.5/34.9%、`states` 60样本/2.95s 平均 3.0/6.2/306.8/192.0、`rdy` 5/5 一致、`trace` 3s 49.5/17.2/35.8%；v2.7 低负载 `rdy` 30次13次一致（一次 13就绪/3运行/10等CPU）、trace 5/8s；录像中 CPU2 88–95%，旧 D2（21:59）与录像1 r=0.98，但拔电池后 4K30+叠加全开录像仅 38–39/32–36/78–83%，未复现 D2 CPU0/1 → 来源未定位；直接 AF 未测，无“关显示提高追焦”证据。16测试 PASS、offline-check PASS；zip `d4ca1b1c…`；详见 `CamTop性能监测软件/文档/v28-真机验证与状态口径-20261221.md`。 | — |
| 2026-12-22 | 新增「谷歌相机算法」「防抖算法」一级目录 + 机内原生精准追焦专题 + 根目录整理 | **新增** `谷歌相机算法/`（HDR+ / Night Sight / Super Res 2× / LiveComposite 流式核 / 59 项双槽菜单与 OSD）、`防抖算法/`（13 项视频 ISP + MAX-LOCK 防抖 / L1-Optimal + MeshFlow / Gyroflow 四元数 / 5 帧 DFT 降噪）、`af-research/机内原生精准追焦优化/`（4 模块 660 B + P0/B3v2/ROI2x，826/853）、`杂项/docs/852…总手册`；非项目共享目录 `docs/projects/images/visual/tools/data` 统一归入 `杂项/`，项目目录保留根目录；全库相对链接同步，扫描 CLEAN。 | `fe0e9f1` |
| 2026-12-22 | 443 交付包增补 GC22 / STAB22 / AF22 + §122–§123 | **交付包同步**：`master_rows.csv` +60 行（20,904→20,964；`GC22-*` 22 / `STAB22-*` 16 / `AF22-*` 22）；`03_报告` 追加第 122 章（Google HDR+ / 视频 ISP / 超级防抖）与第 123 章（机内原生精准追焦优化）；`02_总表` XLSX 全部明细/WF 表/总览/寄存器·组件·证据索引重建；README、接收说明、PUBLISH-NOTES、修改索引、MANIFEST 同步；⚠ Google HDR TDL 与 cinema TDL 共用同一组平面，只能二选一（§122.6） | `ca66d44` |
| 2026-12-22 | 首页 README 重写 | 首页改为项目文件夹导向：逐项说明“是什么 / 有什么 / 进度”，补充当前成果、推荐阅读路径与安全合规；旧的按章节发现列表不再重复，详细内容由各项目 README 与交付包维护。README.EN 同步。 | `f970eee` |
| 2026-12-22 | 新增根目录 `OpenHarmony/` 项目 | 并入 Linux 6.6.166 LTS / OpenHarmony 轻量软总线 / QCA9377 无线 / GPL RTOS 桥接 / SD→NAS 全链路资料；原 `杂项/projects/openharmony/` 与 `oh-l2/` 合并移除；清理 `.git`、已打补丁的 `compress_pr` 16MB 固件片段、`.dis` 草稿；文本脱敏、`.ko` 去调试信息、内核构建字符串脱敏；首页与中英文索引同步。 | `1fd8c0a` |
| 2026-12-22 | OpenHarmony 对比图 | 新增 `OpenHarmony/images/linux-6.6-vs-4.19-advantages.png` / `.svg`：原厂 Linux 4.19 与 Linux 6.6.166 + OpenHarmony 轻量软总线 5 个维度对比（SDIO、内存、常驻进程、GPL 桥接、控制面），已嵌入 OpenHarmony README（首页改为文字概述）。 | `b2e761a` |
| 2026-12-22 | OpenHarmony 晚间新增能力同步 | 新增 `07-443交付包RTOS与SMU能力深挖总表.md`；同步新版 `oh_dsoftbus_lite`（默认 OFF Feature Menu、hwmap/telemetry/liveview/gyro/WebDAV 等 REST、AF_POINT 等 TCP 命令）、`oh_hdcd_lite`、HiChain/CoAP、Samgr/KV、HiLog、443 hwmap 只读采集源码与工具/OpenAPI 文档；更新预编译 `oh_dsoftbus_lite` / `oh_hdcd_lite` / initramfs（去除内嵌 .ko 调试路径）与对比图 initramfs 体积标注。 | `26cd31e` |
| 2026-12-22 | OpenHarmony 真机只读探针与快照 | 新增 `s5m2x-hwprobe.c` / 预编译 `s5m2x-hwprobe`（1.7 KB，O_RDONLY `/dev/mem`）、`tools/real-cam-hwprobe.py` 与 3 份 `real-cam-snapshots/`；原厂 4.19 真机确认 CCU 50 active gate 与 PMU/AF/AWB/LTM/R2Y/ICC/ICSM 可读，`0x16484200` 触发 Bus error → `rtos_443_hwmap.h` 改读 `0x1648531C`/`0x16485328`；同步 `oh_dsoftbus_lite`、`s5m2x-nas-sync`、`oh_hdcd_lite`、`iefwcpuiccdrv_oss.c` 与预编译产物；修复更新日志中历史回填多出的空列。 | `2c54c18` |
| 2026-12-22 | 首页 OpenHarmony 板块去图片、改文字 | 首页 README 移除对比图，改为文字列出相对原厂 Linux 4.19.124 的新增：6.6.166 LTS、SDIO 200MHz、主线 ath10k_sdio/hci_qca/USB NCM、GPL C 重写 RTOS 桥接、约 3.3MB initramfs / 12MB RAM / 3 常驻进程、只读 SD/WebDAV NAS 与控制面；OpenHarmony 项目 README 保留对比图；initramfs 体积标注同步 3.3MB。 | `28cf710` |
| 2026-12-27 | 谷歌相机算法 v9/10 全栈更新 | `谷歌相机算法/` 同步：`hdrplus_full` v9 多线程 LUT Finishing + Ultra HDR Gain Map + `int16x8_t` 定点 FFT + Lucky Frame 选帧；新增 `s5m2x_hw_hdr` 机内双档位调度（H1 XM6 24MP / H2 流式异步 IM_3DNR 双 Pipe / AUTO 选档 / LTM 自动曲线 / 单拍→自动连拍 HRS 桥接 / PD26 预热 / GyroEIS 回调）与 16 KB `s5m2x_hw_hdr_rtos.bin`；新增 `pack_ultrahdr.py`、`gen_isp_tables_v2.py`、流程图 `shutter_flow.md/.mmd` 与 `results/isp_tables_v2/`；同步 852 总手册 §10–§11（单拍自动多帧全链 + 流程图）；脚本路径改为 `LUMIX_ROOT`/`EMU_ROOT` 可移植；20/20 Mock 单测通过，扫描 CLEAN。 | `60346c0` |
| 2026-12-29 | 443 交付包救砖深挖增补 | 同步 `S5M2X_V27_字节级全量交付包/` 本地新增：`38_主板芯片实拍/`、`14_视频音频/18-Codec实拍与音频能力边界-20261224.md`、`05_数据/round11_60pPDAF_20261218/` 原始数据、`37_参数复核20261215/` 补漏；`36_全面深挖20261213/01_启动升级恢复/` 追加 BOOT-0137–BOOT-0157（21 行，rows 157 / relations 27）与 `section.md §9`（BootROM/loader1/U-Boot 0379/RTOS DFS+NAND/boot task 0x73E110 逐字节审计）。发布副本已脱敏并重算 MANIFEST。 | `3372e0b` |
---

*最新首页重写：2026-12-22 — 项目导向目录（每个文件夹：是什么 / 有什么 / 进度）+ 当前成果 + 推荐阅读 + 更新记录。旧的“按章节罗列发现”已由项目 README 与 443 主报告继续维护。*
