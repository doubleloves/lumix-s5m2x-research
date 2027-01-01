# LUMIX DC-S5M2X 固件 V2.7 — 字节级/寄存器级拆解交付包

> **📦 本包定位（2026-12-07 起）**：这里只放**正经成果**（主表/图谱/报告/勘误/实测数据）。
> 过程性与试验性产物已移出到 `analysis/444-过程与试错/`（含 A/B 组批量、八线并行批次）。
> **本机复核更新 · 2026-12-16**　上轮 59 条未决，按原来要回答的问题逐项验收，**10 项静态命题已有直接证据，49 项仍缺部分或全部证据**。其中 26 项总体判为未决。
> 复核结果见原报告第 120 章及 [第七轮证据](37_参数复核20261215/56_逐项复算/README.md)。本机交付副本同步本次文档与校验结果，未更新发布仓库。文件数按本机清单加清单自身计算。
> **2026-12-16 报告追加**：`03_报告` 末尾追加 §119.45–§119.53（60p PDAF/取景几何/镜头链离线复盘、v95conv 首轮与 v95pd2/v95s74/v95pd4 读数、PD 位表/plane2 与 PBLM producer；**§119.52：30p v95pb 对照（W_raw=45/43 同 60p、npatB 173/302、Y1=301、B0≈D0）与 u224/u228 收口**；**§119.53：eep_v6 失败 / 高对比 / v6gate_skip / g3thr_100 四轮与 u230–u246 收口（v95nx 计数更正、P0-1 行为轮、全链路 v4；含 u243–u246）**；只追加，不改主表 20,883 行与 1–119 章旧文；详见 §四十二）。
> **2026-12-16 晚并入**：按用户要求，PhotoStyle/ARRI LogC3 候选 **PS-0040–PS-0063（24 行，按 `37_参数复核` 修订）** 已直接并入 `05_数据/master_rows.csv`、`deep_rows*.csv`、`relations.csv`、`color_tables.csv`、`02_总表`、`01_图谱` 与 `03_报告` 第 121 章；canonical 主表现 **20,907 行 / ◆16,177 ◇3,955 ○775**。详见 §四十三。
> **2026-12-17 报告追加**：`03_报告` 末尾续追加 **§119.54**（v95s16 / v95drv / v95c9 三枪与 u253–u268 收口：**v95drv A/B 窗混计更正** → B 后 Y1=1046 全 code2 other、CALL=0；v95c9 wr9 111→B 后 79、9→dispatch 111；D 路/face/G_A clamp/9EC→B8/dispatch→lens 链；u268 估数与 H1 定量；u257–u260 历史检索）；只追加，报告 **55,471 行**；详见 §四十四。
> **2026-12-24 音频 Codec 实拍更正**：用户提供主板实拍，Codec 丝印 **CS47L35**（`CS47L35 / NRA1YS2311 / TW`，照片 `14_视频音频/evidence/CS47L35_board_20261224.jpg`），推翻 §112 / 95-codec-pll 的 CS47L90/91 推断。按 CS47L35 手册更正 MCLK1=**12.288 MHz**、SYSCLK=**98.304 MHz**、DSPCLK=**147.456 MHz**。新增 §122 与 [14_视频音频/18-Codec实拍与音频能力边界-20261224.md](14_视频音频/18-Codec实拍与音频能力边界-20261224.md)；报告 **55,563 行**。`95-codec-pll` 的 `pll.csv`/`rows.csv` 为更正前快照，以 §112 顶部更正与 §122 为准。
> **2026-12-29 救砖可行性深挖增补**：`36_全面深挖20261213/01_启动升级恢复/` 追加 BOOT-0137–BOOT-0157（21 行，共 157 行；relations 27 条）与 `section.md §9`（BootROM / loader1(s3) / U-Boot 0x0379 / RTOS DFS+NAND / boot task 0x73E110 逐字节审计）；软件层在零售 mode 7 下无自触发恢复入口。
> **2026-12-24 主板芯片实拍辨识**：用户提供 6 张主板微距实拍，新增 [38_主板芯片实拍](38_主板芯片实拍/README.md) 与报告 §123（报告 **55,598 行**）：NXP **PCA9546ABS**（4 通道 I²C 开关）、ST **STM32F091VCH6**（副 MCU / `usbcharge`）、Renesas **R2J30516MLG**（OIS/IBIS 电机驱动 SoC）、ROHM **BD93F10MWV**（USB Type-C PD 控制器）、MPS **MP8891**（4 路 PMIC）、TI **TPS62363**（处理器核心 Buck）；另有 1 颗丝印 `1C313 / C66.2G / BYBV13 / 2336A3` 未识别。型号级 ◆、板上用途为推断 ◇。

> **本包当前（合并版，2026-12-29）**：公开副本 **6,310 文件**（含 `38_主板芯片实拍/`、`05_数据/round11_60pPDAF_20261218/` 等新增原始数据；合规排除 3 个文件、不含 `.DS_Store`/`__pycache__`）。主表 **20,964 行**；`03_报告` **55,598 行 / 第 1–123 章**；`36_全面深挖20261213/01_启动升级恢复/` 追加 2026-12-29 救砖深挖（BOOT-0137–BOOT-0157，共 157 行 / 27 关系）。
> **2026-12-21 合并**：**FULL 1080p 全制式真 PDAF** 已并入本包 —— `05_数据/master_rows.csv` 追加 **21 行 `PD2121-*`**（20,883→20,904）、`03_报告` 追加 **第 121 章**、`02_总表` XLSX 同步 + `06_修改索引` 指向 §121。
> **2026-12-22 合并**：**第 122–123 章**并入本包 —— `05_数据/master_rows.csv` 追加 **60 行 `GC22-*` / `STAB22-*` / `AF22-*`**（20,904→20,964）；`03_报告` 追加 **第 122–123 章**；`02_总表` XLSX 全部明细 / 17 张 WF 表 / 总览同步；**无新增文件数**（仍 5,180 文件）。⚠ §122.2/§122.3 的 cinema TDL 与 Google HDR TDL 共用同一组 TDL 平面，只能二选一；见 §122.6。
> **权威口径（只保留正确的版本）**：`03_报告`、`02_总表`、`01_图谱` 为唯一全量文件；`37_参数复核20261215/` 为唯一复核与反编译附件（原独立目录已并入，不再单独存在）。第 1–119 章与主表中被复核标为「差异/需更正」的条目，一律以第 120 章与 `37_参数复核20261215/关键更正.csv` 为准；`05_数据/master_rows.csv` 保留为复核前的 canonical 原表（复核不改原表，逐 RID 结论见 `37_参数复核20261215/全量逐项复核.csv`）；2026-12-16 晚按用户要求已将 PS-0040–PS-0063（24 行，按 37_复核修订）并入，当前 canonical 20,907 行，复核轮快照 20,883 行见 §四十/§四十三。

> 对象：Panasonic LUMIX DC-S5M2X（机型码 MC8223X），固件 V2.7（BCD `0x0274`）。
> 性质：离线静态分析 + 既有模拟器/真机只读实测归纳；不碰相机、不改固件、不上传。
> 生成时间：2026-12-07；数据源：`analysis/443-data/`。
> 2026-12-09 补充：运行期整机业务流程与 USB-C 调试控制台（见 §三十八 / 03_报告 第 117 章）。

---

## 一、目录

```
443-S5M2X_V27_交付包/
├─ 01_图谱/
│   └─ S5M2X_V27_全工作流图谱.html      单一全量交互图谱（含「深挖增补视图」；10.8 MiB）
├─ 02_总表/
│   └─ S5M2X_V27_字节级总表.xlsx        单一全量总表：38 个工作表（含 15 张“深挖-*”；7.0 MiB）
├─ 03_报告/
│   └─ S5M2X_V27_字节级寄存器级全拆解.md 单一全量报告：8 章 + 4 附录 + 第 117–121 章 + §119.45–§119.54 + 七域正文（55,471 行 / 4.1 MB）
├─ 04_QA/
│   ├─ QA报告_基础39项.md               自动检查 39/39 通过
│   ├─ QA报告_最终.md                   7,834 行历史 QA（320 抽样/P1·P2 修复）
│   ├─ QA报告_最终_w4.md                独立复核完整报告（273 行）
│   ├─ QA_最终_fixes.csv                37 条 P1/P2/P3 修正
│   ├─ QA_最终_scan.json                最终全量扫描
│   ├─ QA_最终_sample.csv               320 条抽样明细
│   ├─ QA报告_R3复核摘要.md             R3 摘要（P1 5/5 已修）
│   ├─ QA报告_R3复核_完整.md            381 行完整复核报告
│   ├─ R3_fixes_精选.csv                20 条精选修正
│   ├─ R3_fixes_逐行.csv                4162 条逐行修正
│   ├─ R3_sample.csv                    120 条抽样
│   ├─ R3_rows_复核明细.csv             664 条 R3 复核明细
│   └─ R3_fullscan.json                 4673 行全量扫描
├─ 05_数据/
│   ├─ master_rows.csv                  20,907 行 × 18 列（canonical，含 820 行深挖 + 24 行 PS-0040–PS-0063）
│   ├─ master_rows_20261207_baseline.csv 20,063 行（合并前基线，保留）
│   ├─ deep_rows.csv                    844 行 × 18 列（820 深挖 + 24 PS 候选）
│   ├─ relations.csv                    242 条写者→读者关系（228 + 14 PS）
│   ├─ schema.md                        18 列字段规范
│   ├─ CANON.md                         地址口径与基准事实
│   └─ round11_60pPDAF_20261218/        ★ 2026-12-18 数据增补：round11 60pPDAF 真机采样原始数据（1028 数据文件 / 21 MB：pdmulti×33 + readout×83 + raw×23 + logs×865 + t0_read×7 + aux×8 + patches×9 + fields.csv）
├─ 06_修改索引/
│   ├─ 修改施工索引.csv                 55 项：目标/原值/新值/消费者/风险/恢复/验证
│   └─ 修改施工索引说明.md              512 行使用说明 + L0–L3 风险分级
├─ 07_版本差分/
│   ├─ S5M2X_V21-V27_版本差分图谱.html   单文件交互版（V2.1–V2.7，1334 条）
│   ├─ S5M2X_V21-V27_版本差分总表.xlsx   9 个工作表
│   ├─ S5M2X_V21-V27_版本差分报告.md     254 KB，按版本/资产分章
│   └─ versiondiff_rows.csv              1334 行 × 18 列聚合表
├─ 08_格式深挖/
│   ├─ 445-格式与DISP深挖.md            0x105E0B0/0x105D0E8/0x105ECA0/0x1060970 字段级
│   └─ format_disp_rows.csv             26 条格式/stride/OVSIZE 事实
├─ 09_审计/
│   ├─ 446-全库一致性审计.md            280 条修正、203 条 gap、扫描口径
│   ├─ 447-历史报告勘误.md              384/386/397/192 的旧结论→新结论
│   ├─ 449-全项目链路完整性审计.md      17 条链路矩阵、P0/P1/P2
│   ├─ 453-全库勘误与未闭环总表.md      ★ 权威口径：勘误 26 条 + 未闭环 16 项
│   ├─ 458-20261209补充校验.md          ★ 2026-12-09 增补校验（第 117 章/§三十八 与副本 diff 0 差异）
│   ├─ errata_total.csv                 280 条批量修正逐条
│   ├─ gaps_total.csv                   16 项未闭环：缺什么/怎么闭
│   ├─ chain_status.csv                 17 条链路状态与缺的那一段
│   └─ 90-audit/                        7 领域 fixes + 553 字段字典 + 48 冲突
├─ 10_实机只读/
│   ├─ 13-普通模式USB-PTP只读.md        PID 2382、端点、19 ops、20 events
│   ├─ usb_descriptors.txt              设备/配置/端点描述符原始 dump
│   └─ deviceinfo_public.json           PTP DeviceInfo（序列号已脱敏）
│   └─ 459-真机只读执行手册.md        ★ 上机前先读：命令/预算/判据/安全
├─ 11_真机服务模式/
│   ├─ 14-真机服务模式只读.md           PID 2370、OVSIZE/OHSIZE=640/960
│   ├─ 448-全系统只读方案.md            页/结构/文件清单与预算
│   └─ disp_*.txt / vif_*.txt / pmu.txt 服务模式原始读数
├─ 12_拍照文件/
│   ├─ 15-真机JPEG-RW2解析.md           IFD0/ExifIFD/IFD1/RW2 实测
│   ├─ parse_exif.py                    最小 JPEG APP1/RW2 解析器
│   └─ thumb_P1074903.jpg               IFD1 缩略图（5421 B）
├─ 13_SD卡内容/
│   ├─ 16-SD卡与EEPROM实测.md          5 区 dump、F 区 5 B 差异、policy
│   ├─ F_diff.csv                       真机 F 区 vs 静态 eep_fix 5 处
│   └─ parse_eep_txt.py                 TXT→BIN（16-bit 字节交换）
├─ 14_视频音频/
│   ├─ 17-真机MP4视频音频.md            1080p AVC/AAC + 4K10bit HEVC/4ch LPCM
│   ├─ parse_mp4.py                     最小 MP4/MOV box 解析器
│   ├─ P1074915_boxes.json              MP4 轨道/样本/码率
│   ├─ P1061690_MOV_boxes.json          1080p 4:2:2 All-I MOV
│   └─ P1061691_MOV_boxes.json          4K10bit HEVC MOV
├─ 15_MakerNote/
│   ├─ 450-MakerNote-197与CameraIFD-89.md  两者不是同一 IFD，零 tag 交集
│   ├─ makernote_197.csv                真机 JPEG 197 条私有 tag
│   ├─ cameraifd_89.csv                 09n 89 字段（19 个有名）
│   ├─ crosswalk_candidates.csv         17 条语义候选（非硬映射）
│   └─ build_mn_map.py                  解析/生成脚本
├─ 16_子系统/
│   ├─ 451-非格式子系统可读清单.md      ISP/GPU/NPU/色彩/降噪/PMU 清单
│   └─ subsystem_status.csv             14 个子系统：已知/缺口/读法
├─ 17_ISP页/
│   ├─ 20-ISP-CE-16页基线.md            0x16000000–0x16003FFF 真机页表
│   ├─ isp_pages.csv                    16 页非零/标签/关键值
│   ├─ page_1600xxxx.bin                16×1 KiB 原始页
│   └─ read_isp_pages.py                批量只读脚本
├─ 18_色彩表/
│   ├─ 21-色彩表静态清单.md             CCM/gamma/3D LUT/RCG/AWB
│   ├─ color_tables.csv                 26 张表：地址/长度/证据
│   ├─ color_rows.csv                   17 条 443 行
│   └─ color_tables_REPORT.md           反汇编引用点与更正
├─ 19_主ISP/
│   ├─ 22-主ISP色链块图.md              B2B/B2R/LTM/R2Y/RSZ/3D LUT
│   ├─ isp_blocks.csv                   8 块 base/stride/reg_count
│   └─ isp_rows.csv                     10 条 443 行
├─ 20_GPU-NPU/
│   ├─ 24-GPU2D与NPU负结果.md           GPU2D 0x16E00000 / VIP AI
│   ├─ gpu_npu.csv                      38 条证据
│   └─ gpu_npu_rows.csv                 10 条 443 行
├─ 21_色彩语义/
│   ├─ 23-CC0-gamma-LUT语义.md          CC0 24→12 / gamma / LUT id
│   ├─ semantics.csv                    40 条语义
│   └─ semantics_rows.csv               11 条 443 行
├─ 22_交接/
│   ├─ 0-全项目交接-20261207.md         下一位先读：现状/剩余/流程
│   └─ HANDOVER_README.md               三条线总览
├─ 23_ISP寄存器字典/
│   ├─ 25-ISP命名寄存器字典.md          13,318 条 / 162 块
│   ├─ registers_clean.csv              逐条 addr,name
│   ├─ blocks.csv                       162 块：寄存器数/地址范围
│   └─ register_rows.csv                23 条 443 行（块级摘要）
├─ 24_编码器VCL/
│   ├─ 25-编码器VCL固件.md              VA 基址/无 MMIO/RTOS R_RCM
│   ├─ vcl.csv                          52 条证据
│   ├─ rtos_rcm.csv                      RTOS R_RCM 名表/寄存器组
│   ├─ noc_rcm.csv                       NoC bar/bank/range 地址表
│   └─ vcl_rows.csv                      28 条 443 行
├─ 25_并行八线/
│   ├─ 26-svc-noc/    SVC 服务表 83 码 + NoC 6 条 init
│   ├─ 27-mce-isr/    MCE 中断：DRAM 表运行期安装
│   ├─ 28-ipu/        IPU 独立块；gamma/LUT 实为 R2Y
│   ├─ 29-color-bind/ LUT 名/CC0 写入者/style→gamma
│   ├─ 30-audio/      AVIO 47 名/BCLK/IOS 0xC/AAC 链
│   ├─ 31-dng-cif/    0x0120 存在（0x0064 子 IFD）
│   ├─ 32-af-lens/    0x5C22/AFFace 负结果/镜头查询
│   └─ 33-boot-update/ 入口 0x4_0388_0000 + 升级状态机
├─ 26_并行八线二/
│   ├─ 34-irq-installer/ IRQ 两层表 + 安装者
│   ├─ 35-ipu-wrap/      IPU 窗口 0x1668C000
│   ├─ 36-style-gamma/   enum→compact→LUT/gamma
│   ├─ 37-noc-decode/    NoC 位域 + 6 条 init 记录
│   ├─ 38-lens-cmd/      CMD16 运行期来源
│   ├─ 39-cameraifd/     89/89 字段值
│   ├─ 40-aac/           convAudioFrame/BCLK/AAC
│   └─ 41-r2y-sharp/     EG 锐度三段 + CLPF=ColorNR
├─ 27_离线八线/
│   ├─ 42-mode-table/   24 模式全 SLVS-EC
│   ├─ 43-photostyle/   纯色彩矩阵 DB
│   ├─ 44-nr-eep/       CNR/3DNR/WNR/YSPR 全切分
│   ├─ 45-rtos-roster/  998 行=4 表+B 任务表
│   ├─ 46-codec/        Cirrus Madera + AIF
│   ├─ 47-strings/      488k 字符串 + 熵图
│   ├─ 48-vd-semantic/  版本→行为变化
│   └─ 49-fw-unresolved/ 47 包/11 未解
├─ 28_离线八线三/
│   ├─ 50-r2y-iq/      EG/DRC/NR 参数取自 eep
│   ├─ 51-task-map/    127 任务全表
│   ├─ 52-ipu-func/     IPU base 0x1EC00000
│   ├─ 53-cnr-modes/   CNR 模式表选择树
│   ├─ 54-dnr-trigger/ 3DNR 三套触发
│   ├─ 55-osd-fdl/     8 个 FDL 字体容器
│   ├─ 56-fw-cross/    100 跨机型共享组件
│   └─ 57-ipcu/        IPCU=邮箱 + 设备族
├─ 29_离线八线四/
│   ├─ 58-r2y-tables/ 49 张 eep 表→IQ 子块
│   ├─ 59-ce-registry/ 37 项消息 ID 表
│   ├─ 60-fdl-glyph/   FDL 是向量命令流
│   ├─ 61-ipcu-proto/  邮箱消息 0x38 B
│   ├─ 62-drc-path/    DRC 帧级影子链
│   ├─ 63-vlog-chain/  V-Log 端到端差异表
│   └─ 64-r2y-regs/    R2Y 1439 寄存器语义
├─ 30_离线八线五/
│   ├─ 65-mc-banks/    MC 24 bank 结构
│   ├─ 66-gm-gamma/    GM 5 族 ×25 reg
│   ├─ 67-iq-landing/  49 表落点
│   ├─ 68-fdl-grammar/ FDL 装载器与注册表
│   ├─ 69-chain-order/ ISP 唯一链序
│   ├─ 70-ce-core/     CE 7 函数 + pipe/ctx
│   ├─ 71-cnr-setter/  CNR setter 负结果
│   └─ 72-wnr/         WNR/ELF 结构
├─ 31_离线八线六/
│   ├─ 73-mc-axes/     MC 上游槽区
│   ├─ 74-gmyb/        GMYB 位宽误读纠正
│   ├─ 75-cnr-ipc/     CNR setter 找回
│   ├─ 76-fdl-raster/  05_program 无 LOAD 块
│   ├─ 77-wnr-consumer/ WNR ELF 227 寄存器
│   ├─ 78-ipu-ops/     IPU 算子 + DROP_IPU
│   ├─ 79-b2b-b2r/     B2B 38 子块 / B2R 16 组
│   └─ 80-ltm-tdnr/    LTM 217 / TDNR 154
├─ 32_A组收尾/
│   ├─ 81-cnr-map/     CNR 34 字段全映射
│   ├─ 82-r2y-wgt/     R2Y wrapper 13 setter
│   ├─ 83-b2b-rtos/    B2B 写者在 app
│   ├─ 84-b2b-bits/    B2B 966 寄存器
│   ├─ 85-elf-bits/    ELF 参数镜像
│   ├─ 86-ltm-curve/   曲线 RAM 0x16A40000
│   ├─ 87-drop-ipu/    DROP_IPU 只在 still
│   ├─ 88-fdl-ovg/     OpenVG 命令流格式
│   ├─ 89-mc-default/  默认槽 #0x108
│   └─ 90-hw-slots/    DISP 无名槽位
├─ 33_B组一批/
│   ├─ 91-menu/        1,582 菜单模板
│   ├─ 92-cif-tags/    CameraIFD 70 tag
│   ├─ 93-af-tlv/      AF Info 13 TLV
│   ├─ 94-ipcu-cmd/    IPCU 命令=邮箱号
│   ├─ 95-codec-pll/   CS47L35 + FLL（2026-12-24 实拍更正；旧 L90 数字作废）
│   ├─ 96-gpu-de/      GPU2D 寄存器/命令
│   ├─ 97-mode-product/ 24 模式档位
│   └─ 98-vcl-vtable/  452 类 vtable
├─ 34_B组二批/
│   ├─ 99-eep13/       13 版 eep 5,504 差异
│   ├─ 100-pipe/       1PIPE/2PIPE 语义
│   ├─ 101-fdl-dec/    FDL 解码器链
│   ├─ 102-node-conv/  BLD/CG 入参
│   ├─ 103-b2b-masks/  B2B 234 写记录
│   ├─ 104-eep-regions/ 五区边界 + F 49 块
│   ├─ 105-dng-res/    DNG 负结果闭合
│   └─ 106-cross-color/ 跨机型色彩对照
├─ 35_V-Log_CNR回退/
│   ├─ README.md                        V1.1 CNR 4KB 回退/验证/回滚
│   ├─ vlog_cnr_v11_k1024.bin           4,096 B donor + k=1024
│   └─ S5M2X_V2.7_18_eep_fix_P2V11.bin  V2.7 patched eep_fix
├─ 36_全面深挖20261213/                   七域正文/证据/关系/源索引（2026-12-13，见其 README）
├─ 37_参数复核20261215/                   ★ 全量参数复核与反编译（2026-12-15 并入；原独立附件已合并）：复核报告/CSV/XLSX、10_反编译 1,414 函数伪代码、00–55 专题复核
├─ 38_主板芯片实拍/                     6 张主板微距原图 + 丝印—手册对照 README（2026-12-24；报告 §123）
└─ README.md
```

## 二、统计

| 指标 | 数值 |
|---|---:|
| 总行数 | **20907**（20,907；复核轮 20,883 保留于 37_ 快照） |
| 覆盖工作流 | **17 / 17** |
| 寄存器/地址条目（去重） | **10597** |
| 有地址字段的行（register/va/pa/file_offset 任一） | **16913** |
| 涉及组件/文件 | **1091** |
| ◆ 直证 / ◇ 强推断 / ○ 未定 | **16177 / 3955 / 775** |
| 地址覆盖率（file/VA/PA/register 至少一项） | **99.7%**（17,614/17,669；无地址 flow 行 3,214 不计入） |
| 版本差分（V2.1–V2.7） | **1334 条 / 7 版 / 305 flow 行** |
| round11 真机采样数据（`05_数据/round11_60pPDAF_20261218/`） | **1028 数据文件 / 21 MB**（2026-12-18 数据增补） |
| 2026-12-09 增补 | 运行期业务流程 **1 章**（03_报告 第 117 章）+ README §三十八；**数据行统计不变** |
| 2026-12-13 增补 | 七域深挖 **820 行** + **228 条关系** + 第 118 章 + `36_全面深挖20261213/`；20,063 行基线保留 |
| **2026-12-14 合并** | **深挖已全部并入三个全量文件**：canonical `master_rows.csv`（20,883 行）、`02_总表` XLSX（38 表）、`01_图谱` HTML（含深挖视图）、`03_报告` 第 118 章（含七域正文）；基线单独保留；原 3 个“增补”文件已删除 |
| **2026-12-15 合并** | **原独立复核附件 `443-参数复核-20261215/` 并入 `37_参数复核20261215/`**；主报告追加第 119/120 章；主表 20,883/20,883 RID、版本表 1,334/1,334 RID 复核；1,414 函数/375,694 指令反编译；剩 59 未决、93 安全跳过、0 版本未决；原独立目录删除 |
| **2026-12-16 报告追加** | **`03_报告` 末尾追加 §119.45–§119.53**（60p PDAF/取景几何/镜头链离线复盘 + v95conv 首轮 + v95pd2/v95s74/v95pd4 读数 + PD 位表/plane2 与 PBLM producer；**§119.52：30p v95pb 对照（W_raw=45/43 同 60p、npatB 173/302、Y1=301、B0=15385≈D0=15350）+ u224 W/H 收束与 u228 30p 预期收口**；**§119.53：eep_v6 失败 / 高对比 / v6gate_skip（0x714B78 NOP）/ g3thr_100 四轮与 u230–u246 收口——v95nx 计数更正、P0-1 行为轮、全链路 v4（含 u243–u246）**）；主表 20,883 行与第 120 章复核统计不变；报告 **55,142 行 / 4.1 MB**；README 与 MANIFEST 同步更新 |
| **2026-12-16 晚并入** | **按用户要求将 PhotoStyle/ARRI LogC3 候选 PS-0040–PS-0063（24 行，按 `37_参数复核` 修订）并入主表/总表/图谱/第 121 章**；主表 20,907 行、relations 242 条、color_tables 31 行；37_ 复核的 20,883 统计为复核轮快照（不重算）；详见 §四十三 |
| **2026-12-17 报告追加** | **`03_报告` 末尾续追加 §119.54**（v95s16 / v95drv / v95c9 三枪与 u253–u268 收口：**v95drv A/B 窗混计更正** —— B 后 Y1=1046 全 other code2、CALL=0；v95c9 wr9 111→B 后 79、9→dispatch 111；D 路、face、G_A clamp、9EC→B8、dispatch→lens、D38/DE2/6FC；u268 估数 + H1 定量；u257–u260 历史检索）；报告 **55,471 行 / 4.1 MB**；主表/图谱/XLSX 未改；README 与 MANIFEST 同步 |
| **2026-12-18 数据增补** | **`05_数据/round11_60pPDAF_20261218/`**：round11 60pPDAF **原始数据全量**（1028 数据文件 / 21 MB：pdmulti×33、t0_read×7、readout_json×83、raw_dumps×23、logs×865、aux×8、patches×9；`fields.csv` 字段字典、`INDEX.csv`、`README.md`）；**只加数据、不加分析**；`03_报告` / `02_总表` / `01_图谱` / XLSX 未改 |
| **2026-12-22 合并** | **第 122–123 章**并入：`master_rows.csv` 追加 60 行 `GC22-*` / `STAB22-*` / `AF22-*`（20,904→20,964）；`02_总表` XLSX 明细 / 17 张 WF 表 / 总览 / 寄存器·组件·证据索引重建 |
| **2026-12-24 实拍与原厂边界更新** | `14_视频音频/18-Codec实拍与音频能力边界-20261224.md`（CS47L35 实拍更正，§112/§122）；`38_主板芯片实拍/`（6 张主板微距 + 芯片辨识，§123） |
| **2026-12-29 救砖深挖** | `36_全面深挖20261213/01_启动升级恢复/` 追加 BOOT-0137–BOOT-0157（21 行，rows 157 / relations 27）与 `section.md §9`；新增 BOOTROM / loader1(s3) / U-Boot 0x0379 / RTOS DFS+NAND / boot task 0x73E110 逐字节审计 |

## 三、怎么用

### 1. HTML 图谱（推荐先看）

- 双击打开即可，完全离线，无需服务器。
- 左侧 17 条工作流：WF01 容器、WF02 启动、WF03 内存、WF04 时钟/复位/电源/中断、WF05 传感器、WF06 ISP/色彩、WF07 AF/AE/AWB、WF08 拍照、WF09 视频、WF10 显示、WF11 音频、WF12 存储、WF13 USB/PTP/网络、WF14 RTOS、WF15 Linux、WF16 升级恢复、WF17 调试。
- 点节点看关联的字节/寄存器明细；顶部“总表检索”可按 rid/地址/寄存器/含义/证据搜索。
- 右上角「深挖增补视图」打开 2026-12-13 七域视图（820 行 / 228 关系）。

### 2. XLSX 总表

- `总览`：指标与 17 条工作流行数。
- `全部明细`：20,883 行全量（含 820 行深挖）。
- 17 张工作流分表。
- `寄存器索引`、`组件索引`、`证据索引`、`未决清单`。
- 15 张 `深挖-*` 表：深挖明细、关系、七域分表、旧包纠错、源文件索引、组件清单等。

### 3. Markdown 总报告

- 第 1 章总览；第 2–8 章按领域；每章末有“未决清单”。
- 第 118 章 = 2026-12-13 深挖全量（含 §118.10 七域正文）；不再有单独的“增补报告”。
- 第三轮补充并入 02/04/05/06 章的 `## 9. 第三轮补充（R3）`：
  - 9.1 PMIC/PMU 与上电域
  - 9.2 CCU 运行时门控与写者
  - 9.3 AWB 色温/增益与闪烁检测
  - 9.4 音频控制器/I2S/Codec（最终版）
  - 9.5 编码器 RCP 与码流环
  - 9.6 EXIF/DNG 元数据
  - 9.7 USB 描述符与 PTP 结构

### 4. 参数复核与反编译（`37_参数复核20261215/`，2026-12-15 并入）

- 先读 `37_参数复核20261215/README.md`（总报告：复核对象/方法/覆盖统计/硬错清单/边界）。
- 查单个 RID：`全量逐项复核.csv`（每 RID 一行：复核状态、总体结论、各结果计数、核心结论）→ `复核明细.csv`（每检查一行 test/detail/source）→ `10_反编译/代码定位.csv` → `10_反编译/伪代码/{app,rtos,pb1,pb3}/*.c`（附 `.pc` 指令地址与 `.blocks` 基本块）。
- 最值得先看：`关键更正.csv`（114 条硬错）、`未决复核对照.csv`（354 改判/152 维持）、`参数复核.xlsx`（可筛选工作簿）、各专题 `00_证据`…`55_未决验证计划`。
- 复核轮**不改原表**：`05_数据/master_rows.csv` 当时仍为 20,883 行 canonical；2026-12-16 晚按用户要求并入 PS-0040–PS-0063 24 行（按 37_复核修订）后为 20,907 行；冲突时以第 120 章 + `37_参数复核20261215/` 为准（复核轮统计见 §四十）。

## 四、本轮新增的关键结论（R3）

- **PMU 寄存器页** `0x0DFFF000–0x0DFFF04F`：`+0x18` PD 状态、`+0x20` ON 掩码、`+0x40` OFF 掩码、`+0x00=0xAA0x` 命令、`+0x0C[5:4]` 回执；32 项 PD 表；loader1 `0x08201EAC` 起上电顺序。
- **CCU** `0xD152000`：56 个门控（20 RUN / 36 STOP）；EL3 loader1 的 T1/T2 表（file 0xD7F0 / 0xDC10）；RTOS 只写 CLKSTOP2/4；`sdd.ko` 独立 ioremap。
- **AWB**：描述符表 `file 0x1CB8398 / VA 0x1_1E6EE398`（27 条×24B，1800–11500K）；eep 曲线 `+0x300 / VA 0x1_0F870300`；R2Y WB `0x16300048/4C`、`0x16300060..74`。
- **音频**：Codec = Cirrus Logic（10 组寄存器，147 个 `CRUS_ADR_*`）；写路径 `CRUS_WriteReg 0x1_1CE15E80 → AudioICIf_SendData 0x1_1D17E540 → IOS 0x1_1D229D50`；AVIO API/I2S 格式已定位。
- **USB**：usbd FFS 描述符（PTP class 06/01/01，EP 02/81 bulk、83 int）；VID/PID 04DA:2372/2382/2370/2834；PTP DeviceInfo 235 B 逐字段；0x94xx handler 表在 postboot5 file 0x108420。
- **视频**：RCP 名称池 + 0x80 B 参数块（A16+B16+C96）；编码器 5 上下文×0x1268；码流环 `0x4_C27E0000`/180 MiB + `VclRingBuffer` 0x28 B。
- **EXIF/DNG**：postboot1 内嵌 JPEG+EXIF 模板 `0x315DA0–0x31823E`；私有 IFD 写出器 `0x99AD90`（89 字段）；RW2 头构造 `0x833900`；DNG 写出链不存在。

## 五、QA 与合规

- 基础自动检查：**39 / 39 通过**（UPD 大小/magic/CRC/58 记录、program 8 子镜像/尾部 FF、app/RTOS 锚点、DTB/U-Boot 字符串、rid 唯一、18 列、证据非空、VA 区间、36 位写法）；R3 独立复核 P1 **5/5 已修**，可核坐标命中率 **98/98 = 100%**（旧数据抽样）、**93.8%**（R3 664 行）。
- 全局 rid：**4673 个唯一**，0 冲突；R3 号段 `HW-2001+ / CLK-* / MED-1001+ / IO6-* / AF-0701+ / VID-* / MED-0801+`。
- 合规扫描：密钥前缀 **0**、非私网 IPv4 **0**、S9 细节 **0**（仅合规声明中出现“S9”字样）。
- 全部产物本地保存，**不上传、不发布**；密钥只在 `analysis/keys/`。

## 六、复现

```powershell
cd <workdir>
python analysis/443-data/00-base/make_base.py
python analysis/443-data/00-base/gen_legacy_rows.py
python analysis/443-data/00-base/gen_extra_rows.py
python analysis/443-data/00-base/add_more_rows.py
python analysis/443-data/00-base/gen_gap_rows.py
python analysis/443-data/00-base/make_graphs.py
python analysis/443-data/00-base/install_graphs.py
& "$env:DSH_PYTHON" analysis/443-data/00-base/build_atlas.py
python analysis/443-data/90-qa/qa_checks.py
```

> `DSH_PYTHON` 指带 xlsxwriter 的 DSH 内置 Python；系统 Python 缺少该库。

## 七、修改施工索引

- `06_修改索引/修改施工索引.csv`：55 项可改目标（AF 光圈门、V-Log CNR、视频 T0/SDM、U-Boot、USB、LUT、显示、SD 等），每项给原值/建议值/消费者/风险/恢复/验证。
- `修改施工索引说明.md`：L0–L3 风险分级、验证流程、禁止清单；改任何字节前先读它。
- `35_V-Log_CNR回退/`：S5M2 V1.1 donor 的 4 KB 替换块 + V2.7 patched `eep_fix`/TXT（CNR 精确回退；先读其 README）。
- ARRI LogC3 曲线/标定/色域：见 `analysis/543-ARRI-LogC3原生曲线与标定-20261210.md`；后期产物在 `work/arrigap/native/`（65³/33³/17³ `.cube`、exact DCTL、49 节点 CSV）。只换 gamma ≠ 原生，AWG3 色域/元数据/许可证才是差距。

## 八、版本差分（V2.1–V2.7）

- `07_版本差分/S5M2X_V21-V27_版本差分图谱.html`：按版本/资产检索 1334 条差分事实。
- `S5M2X_V21-V27_版本差分总表.xlsx`：9 表（组件矩阵、app、kernel/UBoot/DTB、rootfs、eep、LUT/NPU、语义）。
- `S5M2X_V21-V27_版本差分报告.md`：逐版“改了什么/没改什么/补丁能否跨版”。
- 关键结论：V2.4 是结构断点（app 拆入 compress_pr）；U-Boot/DTB/image7 七版可直移；kernel 在 V2.3/V2.4 有 151 B 代码变化；eep V2.2–V2.7 偏移一致。

## 九、格式/stride/OVSIZE 深挖

- `08_格式深挖/445-格式与DISP深挖.md`：`0x105E0B0`=IM_DISP_Set_Display_Position、`0x105ECA0`=IM_DISP_Set_Color_Bar、`0x105D0E8` 层字段、`0x1060970` 输出控制。
- 关键更正：`+0x1470/+0x1474` 是 Color Bar CLBDT[12]/[13]，不是 OVSIZE/OHSIZE；真 OVSIZE/OHSIZE = `+0x1328/+0x132C`，两个独立 u16。
- 0x600=1536 B/行、FHSIZE0=1024 ⇒ **1024×12-bit packed 行（960 有效 +64 padding）**；P010/10-bit 已排除。H3 描述符半宽已被真机 VIF 过滤环排除，H3′ 只差 live 读 `+0x132C` 或 `D+0x58..+0x67` 的裁剪 w。

## 十、全库审计（280 条修正）

- `09_审计/446-全库一致性审计.md`：审计标准（writer/reader/string/live 四项取三）、280 条修正、真 gap 判定（当前 master 带 `gap` 标签 167 行）。
- `09_审计/447-历史报告勘误.md`：384/386/397/192 的旧 DISP/内核/eep/grid/UPD 结论修正。
- `09_审计/90-audit/`：DISP/音频/EXIF/AF/视频-PMU/传感器/字段字典 7 组 fixes + `canonical_fields.csv`（553 行）+ `conflicts.csv`（48 条）。
- `09_审计/449-全项目链路完整性审计.md`：17 条工作流的入口→变换→终端矩阵；标出 C09 视频、C16 升级、C11 音频为 ✗ 断链，C10 显示等为 ◐ 部分。
- **`09_审计/453-全库勘误与未闭环总表.md`（权威口径）**：勘误 26 条（含 E16 RCG、E17 CC0、E19 AF 取值、E20 写者口径）+ 未闭环 16 项（P0/P1/P2）+ 扫描假阳性说明 + 7 条防复发规则。
- `09_审计/errata_total.csv`（280 条逐条）、`09_审计/gaps_total.csv`（16 项缺什么/怎么闭）为机器可读版。
- 核心规则：旧报告的名字不再单独作为字段身份依据；歧义行统一 `gap` 标签，必须写缺哪项观测。

## 十一、实机只读（普通模式已实测）

- `10_实机只读/13-普通模式USB-PTP只读.md`：VID:PID `04DA:2382`、bcdUSB `0x0210`、端点 `0x01/0x81/0x82`、PTP DeviceInfo（19 ops / 20 events / 5 formats）。
- 端点冲突已裁决：普通模式 `0x01/0x81/0x82`，静态 FFS `0x02/0x81/0x83` 是另一模式，不矛盾。
- 仅只读：OpenSession→GetDeviceInfo→CloseSession；未下载/删除文件、未改设置；序列号已脱敏。

## 十二、真机服务模式只读（决定性）

- `11_真机服务模式/14-真机服务模式只读.md`：PID `2370`、服务模式接口 `FF/A0/B0`；`snap` 只读。
- `11_真机服务模式/448-全系统只读方案.md`：按子系统列出 MMIO 页、关键结构、文件与预算；0x48/0x5C 上限与推荐清单。
- **真机 DISP ch1 `+0x1328=640`、`+0x132C=960`** ⇒ OVSIZE=640、OHSIZE=960，输出窗口 **960×640**，**H3′ 正式排除**。
- 真机 LISIZE=`0x028003C0`（960×640）、L0YHGA/CHGA=`0x600`、FHSIZE0=`0x400`（1024）⇒ 0x600=1536 B、12-bit packed 得到真机复核。
- `+0x1440` 读到 `0x00808000`（CLBDT[0]），再次确认它不是 OVSIZE。
- 只读：未装桩、未写寄存器、未写 flash；原始读数在 `disp_*.txt/vif_*.txt/pmu.txt`。

## 十三、真机拍照文件

- `12_拍照文件/15-真机JPEG-RW2解析.md`：真实 JPEG APP1 IFD0/ExifIFD/IFD1 + RW2 0x18 IFD0。
- JPEG：Make/Model/Ver2.7、1/60、F3.6、ISO400、21mm、6000×4000、LUMIX S 20-60、MakerNote 29268 B。
- IFD1 缩略图 5421 B，`FFD8…FFD9` 有效；RW2 33,309,184 B，IFD0@0x18，6008×4008，内嵌预览 JPEG。
- C08 从“静态构造器”推进到“真实文件样本”；DNG/动态 IFD0 写入仍未覆盖。

## 十四、SD 卡与 EEPROM

- `13_SD卡内容/16-SD卡与EEPROM实测.md`：SD 根目录 V2.7 官方固件备份、A/F/K/U/X 五区 EEPROM dump、DCIM 统计。
- **F 区真机 dump 与静态 `eep_fix` 只差 5 B**：`0x5C26=0x0708`（AF 门限 1800）、`0x1801A=0x0001`（policy=1）、`0x56A0/0x1C042` 校准差异。
- 这解释了 14-realread 的 AF live 值 0x0708；静态 eep_fix 0x0320 不是本机活值。
- 原始 EEPROM dump 只留本地；交付包只放 `F_diff.csv`（5 个偏移）与解析脚本。

## 十五、真机视频/音频文件

- `14_视频音频/17-真机MP4视频音频.md`：`P1074915.MP4`（1080p59.94 AVC/AAC）+ `P1061690.MOV`（1080p59.94 AVC High 4:2:2 All-I/4ch LPCM）+ `P1061691.MOV`（4K29.97 HEVC Main10/4ch LPCM）。
- 4K MOV：3840×2160、HEVC Main10 4:2:0 10-bit、L5.1、29.97 fps、143.44 Mbps、4× mono 24-bit/48k LPCM（4.608 Mbps）、总 150.26 Mbps。
- 1080p MOV：1920×1080、AVC High 4:2:2（profile 122）、59.94 fps、187.55 Mbps、全 I 帧、4× LPCM、总 204.36 Mbps。

## 十六、MakerNote 197 vs CameraIFD 89

- `15_MakerNote/450-MakerNote-197与CameraIFD-89.md`：两者**不是同一个 IFD**，tag 空间零交集，不能按 tag 号一一映射。
- 真机 JPEG MakerNote：29268 B / 197 条，tag `0x0001–0x00AF`；`0x0021` 24584 B 是 AF 候选。
- 09n CameraIFD：89 条，tag `0x1000–0x4003`；19 个有 ExifTool 名。
- 本机 RW2 **没有 tag 0x0120**，所以拿不到 89 字段真实值；只能做 schema/语义候选（17 条）。
- 下一步：找带 0x0120 的 RW2，或从运行期 `x21+…` 结构读 89 个值。

## 十七、非格式子系统（ISP/GPU/NPU/色彩/降噪）

- `16_子系统/451-非格式子系统可读清单.md`：14 个子系统的“已知/还能读/怎么读/优先级”。
- 重点：ISP/CE 16 页块图、色彩表（CCM/gamma/LUT/RCG）、3DNR/CNR/WNR、GPU2D、VIF/DISP、PMU/CCU。
- **GPU 只有 2D**（`M20V_GPU2D_HANU`/`gpu2dclk`/GPUS 任务），没有 Mali/PowerVR/Adreno 3D 证据。
- **未发现独立 NPU**：master 里的 NPU 命中是 `INPUT` 子串；AI AF 更可能走 CPU/DSP + ISP 统计，需 DTB/strings 负结果确认。
- 下一步：先做 ISP 16 页块图 + 色彩表静态清单，再做 3DNR/CNR 的 ISO 阶梯 live。

## 十八、ISP/CE 16 页基线（真机）

- `17_ISP页/20-ISP-CE-16页基线.md`：`0x16000000–0x16003FFF` 16 页，16/16 成功、16 次请求。
- 已确认：`0x16000C00+ch*0x200`=CE/LVDS（ch0/ch2 各 8 非零）；`0x16002C00+ch*0x100`=SEN.MONI；`0x16003800/3C00` 成对块。
- 16 页已全部归属：CE PHY、CE-LVDS Ctrl/data、SLVS-EC ch0–3、SEN.MIPID/MPIMBRD/LDIV/LNR/MONI。
- `0x16002400/2800/3000/3800` = SEN.MIPID/MPIMBRD/LDIV/LNR；`0x16003400/3C00` 是 LDIV ch2/3、LNR ch4–7 的通道窗口（ch 偏移写者覆盖），不是“无写者”。
- **重要**：这 16 页全是 SEN/CE 前端；主 ISP 色链在 `0x1620xxxx` 起（B2B 0x1620xxxx、B2R 0x16220000、LTM 0x16240000、R2Y 0x16300000、RSZ 0x16420000）。
- 12 个未定页标 ○；服务模式只给复位基线，per-mode 需 emulator/live hook。

## 十九、色彩表静态清单（CCM / gamma / 3D LUT / RCG / AWB）

- `18_色彩表/21-色彩表静态清单.md`：26 张表，17 条进 master。
- Photo Style 20 条（CC0 12×s16 + CC2 A/B 9×s16）；V-Log CC2 = `540,-39,11 / -20,591,-59 / 32,-306,786`（Q9，行和 512）。
- gamma：126 条 49 节点曲线（`0x1D0D1A0`）+ 95 条描述符（`0x1D0B618`）+ V-Log 记录（`0x1D12A30`）。
- 3D LUT：36 指针表（12 组×3 平面）+ 12×3×4913 u32 表体；V-Log id7 = `0x1F30520`。
- **RCG 更正**：真表 `0x1E8F8A0`（32×u16 0..59151），旧报告 `0x1E2F8A0` 是误归属。
- AWB：27 点 locus（eep+0x300）+ 27×0x18 温度描述符。
- 负结果：无独立 s32 CCM 表、无静态 1024/4096 项 u16 gamma LUT、无独立 WB R/B 增益表。

## 二十、主 ISP 色链（B2B/B2R/LTM/R2Y/RSZ）

- `19_主ISP/22-主ISP色链块图.md`：8 块 base/stride/寄存器数，来自 app 自带 iefw dump 元数据。
- B2B `0x16200000`（0x8000/unit，559 regs）；B2R `0x16220000`（0x1000，176）；LTM `0x16240000`（0x2000，217）；R2Y `0x16300000/0x16380000`（0x80000，1439）；RSZ `0x16420000`（2035）；3D LUT `0x16B00000`（0x80000/pipe）；TDNR `0x162C0000`（154/unit）。
- 更正：B2B 不是 `0x16202004`（那是块内 LGM/MTX 偏移）；`0x162C0000` 是 TDNR。
- 负结果：app 内无 IPU/MCEIS MMIO 基址（○）。

## 二十一、GPU2D 与 AI 加速器（VIP）

- `20_GPU-NPU/24-GPU2D与NPU负结果.md`：GPU2D MMIO `0x16E00000`、窗口 `0x1000`、IRQ 151；galcore 6.2.4.180378 + OpenVG 1.1。
- GPU2D 是 UI/合成（OpenVG/EGL），未发现参与 ISP/CE/RSZ/编码采集。
- **AI 加速器更正**：没有独立“NPU”命名，但存在 **Verisilicon VIP**（DTB `cnn_drv`，IRQ95，status=disabled；`cnn_peri` 0x1D000000/0x1D04042C；CCU `cnnclk` 0xD1520C8 bit24；7×VPMN 模型 1,441,792 B）。
- 早先“master 的 NPU 命中是 INPUT 子串”不成立：BASE-0077..0083 的 7 条 neural 模型是真实命中。

## 二十二、CC0/gamma/3D LUT 语义

- `21_色彩语义/23-CC0-gamma-LUT语义.md`：CC0 不是 12 系数，而是 **24×s16 → 12×s16**（A 9 + B 9 + offset 3+3，Q31 混合）。
- 77/150/29 是 R2Y 的硬编码 BT.601 字节，不是 CC0 系数（旧 CT-006 已更正）。
- V-Log style id = 7/15；gamma 四家族 1023/771/1302/57787；desc id26→V-Log、id45→HLG、id90→16-bit。
- 3D LUT：style→id 映射已直证（7/15→id7=V-Log）；12 组名称候选但 id→名称排序未定。

## 二十三、交接流程

- `22_交接/0-全项目交接-20261207.md`：下一位接手先读；含现状、交付物地图、已确认事实、P0/P1/P2、真机只读、构建、合规、验收清单。
- `HANDOVER/README.md` 顶部已加“最新全项目交接（2026-12-07）”入口。
- 关键提醒：master 只通过 `analysis/443-data/<dir>/rows.csv` + `build_atlas.py` 更新；真机只用 `info/snap/page`；`0x19828000` 不读。

## 二十四、ISP 命名寄存器字典（13,318 条）

- `23_ISP寄存器字典/25-ISP命名寄存器字典.md`：从 app 的 `iefw:dump_*` 元数据提取，**13,318 条命名寄存器 / 162 块**。
- 新增块：**IO_CNR 基址 `0x16400000`（2124 regs）**、**STAT.AF[0/1] 各 513 regs**、SEN.SDC[0..13]（14×117）、OBD/OBT/P2M/PWCH/PRCH/PTG/FSHD/AFPB/LRSB/LINKMG、STAT.AEAWB/HIST/FLCK/LBUF。
- 复核：上一轮 16 页归属（PHYCTL/SENTOP/LVDS/SLVS/MIPID/MPIMBRD/LDIV/LNR/MONI）**全部被固件名表证实**。
- 用法：`registers_clean.csv` 按地址查名；`blocks.csv` 看块范围；master 只收块级摘要（`register_rows.csv`）。
- 局限：名字=寄存器名，不等于位域语义；B2B/B2R/LTM 与编码器不在本表。

## 二十五、编码器 VCL 固件（C09）

- `24_编码器VCL/25-编码器VCL固件.md`：postboot3 VCL 模块 VA=`0x11F416000`，入口 `0x11F9F5518`。
- **关键负结果**：postboot3 内 `0x16000000` 窗口 ADRP/MOVZ/字面量全 0；`MCE`/`RCM`/`VENC` 名 0 ⇒ **编码器不由 postboot3 配置**。
- 编码器在 **RTOS**：`R_RCM_*` 服务名表 rtos file `0x18D008`，`MCEIS0..23` 中断对象 `0xA58C0–0xA5C58`。
- VCL 模型：`VclDirector::changeRateConfig → createRateController → doRateControl`、`insertIDR`、`convSplitYCInfoH265`、码流经 `VclRingBuffer/StcRingbuffer` ustream 环（◇）。
- 下一步：解析 rtos `+0x33000` SVC 服务表（91 码）→ 取 NoC 调用点实参 → 得 RCM 窗口 base；再按 ID 30–53 找 `tk_def_int` → MCE ISR。

### 25.1 RTOS 侧（section2）

- `rtos.bin` = `05_program.bin[0x200:+0x1A5A00]` 逐字节全等（program#0）；PA `0x40F926000`，VA `0x10F926000`，向量表 `0x10F936800`。
- `R_RCM_*` 67 条名表 file `0x18D008`：**无函数指针、ADRP xref=0** ⇒ 寄存器名表，不是分派表。
- RCM 寄存器 8 组：控制 / 编解码 / 地址 / 窗口 / Huffman(17) / Gamma(12) / INIT(4) / **IRQ(STATUS/RAW/CLR/EN)** / **CLKCFG_AXI/RCM/RCM_ENC/RCM_DEC** / **SRAM_SLP/CE**。
- `MCEIS0..23`：24×0x28 在 file `0xA58B0–0xA5C48`，ID=30..53，无 handler 指针。

### 25.2 NoC（section3，决定性）

- DTB `noc@14c0a000`（bar02/bar11/bar12，`status=disabled`）⇒ Linux 不驱动，RTOS 独占 NoC。
- RTOS 地址表 file `0xAE918–0xAEA80`：bar02 `0x14C0A000/04/14/18/1C/20/24`、**bank 寄存器 `0x14C0C004+4n`（16 个）**、bar11 `0x14C0D000..D014`、bar12 `0x14C0E000/04`、per-bridge range `0x14007080/0x1400F080/0x14013080` + `0x1402x080..0x14073080`（步长 `0x4000`）。
- API 语义（◇，由名称+错误串+寄存器表）：`Set_Addr_Range(x0=bridge_id, x1=addr, x2=size)`、`Set_Bank(x0=bridge_id, x1=bank)`。
- **RCM/MCE 无编译期基址**：窗口由 NoC 运行期映射 ⇒ NoC 架构必然结果，不是扫描遗漏。

## 二十六、并行八线（2026-12-07 晚）

- `25_并行八线/`：8 个静态子任务，共 516 条新数据进 master。
- **E27 入口再更正**：kernel 入口 `0x4_0388_0000`（dst `0x4_0368_0000` + 2 MiB 对齐 + text_offset）。
- **E28 CameraIFD**：真机 RW2 的 `0x0120` 存在，挂在 IFD0 `0x0064` 子 IFD；89/89 字段与 app 写出器一致。
- **E29 PhotoStyle enum**：VLOG=10、VLOGL=11、HLG=12、46=sentinel。
- **E30 IPU 归属**：gamma/3D LUT/CC2/DRC/锐度在 R2Y；IPU 是独立 RAW 域块（base ○）。
- **E31 AVIO**：47 名（非 49）。**E32 MCEIS**：`+0x18` 是 IM 对象号非 IRQ；IRQ 表在 DRAM 运行期装。
- **E33 NoC**：RTOS init 自管，app 不能经 SVC 改窗口；SVC 服务码→模块 handler 已闭环。
- 另：C16 升级状态机 / prop(0x89)=GPIO0xC5 低有效 / dial3=Self Timer（◇）。

## 二十七、并行八线二（2026-12-07 深夜）

- `26_并行八线二/`：8 个静态子任务，共 536 条新数据。
- **E34 IRQ 两层**：真实 ISR 表 `0x117D2A850[INTID]`，安装者 rtos `0x10F97FFD0`；`0x117D2CA98` 只装默认分发器。
- **E35 IPU 窗口**：`0x1668C000`（DECOMP_YUV_IPU）；`0x16680000` 是 DECOMP-DISP0。
- **E36 锐度**：R2Y `EG` 三段（High/Medium/Low），CLPF=Color NR；IPU 无 YUV 锐度。
- **E37 style→LUT**：enum→compact 12/12 吻合；VLOG=15、VLOGL=7。
- **E38 镜头**：无静态 CMD16 表，命令值运行期从镜头管理器读。
- **E39 CameraIFD**：89/89 字段值全部解出（含 5 个越界数组）。
- **E40/E41 音频**：convAudioFrame 只算帧字节数；BCLK=`0x500/0x540`，64 fs，公式定 A。
- **NoC**：range `0x140xx080` 裸写（+0=addr、+8=size）；bank `0x14C0C004+4n` [3:0]=ARBA/[19:16]=AWBA；RCM 主端口候选 bid 0x63。

## 二十八、离线八线（2026-12-08 凌晨）

- `27_离线八线/`：8 个纯离线子任务，新增 1,524 条 master 数据。
- **E42 PhotoStyle DB = 纯色彩矩阵**（仅 49/1060 B 随 style 变；EG/DRC/NR/gamma 不在本表）。
- **E43/E44 NR 全切分 + 13/13 冻结**：CNR/3DNR 三套/WNR/YSPR 全定位，YSPR 在 V2.7 全关；R2Y 变更点是 **V2.1→V2.2**。
- **E45 Codec = Cirrus Madera**；`0x500/0x540`=BCLK_FREQ 13/15（3.072/6.144 MHz），Codec 是 BCLK 从设备。
- **E46 24 模式全 SLVS-EC**（LVDS 0/24）；1080p=slot11/SDM18，4K=slot1/SDM1。
- **E47 RTOS 998 行=4 张 0x28 表（106/53/67/330）+ B 表 127 任务**。
- **E48 V2.4 AF 门限变更**：0x5C40/0x5C7E→1800（解释本机 0x0708）。
- **E49 fw/ 实为 47 包**；11 未解中 3 个旧钥匙可解（S1H/S5/S9）；S1R=MC891 非 S1R2。
- 字符串：488k 行、186k 未用；高熵仅已知压缩区，无未知加密大块。

## 二十九、离线八线三（2026-12-08 凌晨）

- `28_离线八线三/`：8 个纯离线子任务，新增 1,157 条 master 数据。
- **E50 IPU 主 base = `0x1EC00000`**（IPUWRAP_SetWrapper/CPUOutVD 字面量）；`0xA2C000` 段 37 函数已切。
- **E51 EG/DRC/NR 参数源 = eep R2Y 增益区 `0x12C40–0x14B94`** + app 描述符表 A/B/C；轴是 ISO，不是 PhotoStyle。
- **E52 3DNR 三套**：V-Log=style 10/11；HLG 族=style {12,19,25,34}；其余普通套。
- **E53 V-Log CNR 不是关闭**，是换套（阈值满量程 + H=V/8 + LCEN=1）。
- **E54 127 任务全在 compress_pr**；pri 是创建优先级；AUD_IN/AUD_OUT 记录错位已更正。
- **E55 IPCU=核间邮箱**（`0xC851000+0x1000*unit`）；HDMAC/XDMA/TM32 地址表全给。
- **E56 100 个跨机型同哈希组件**；S1M2E 免费 45/58、S1M2 44/58、GH7 32/51。
- **E57 OSD = 8 个 FDL Font 容器** + 524,755 项指针表 + UTF-16 文本 + 24×24 1bpp 点阵；非加密。

## 三十、离线八线四（2026-12-08 凌晨）

- `29_离线八线四/`：7 个纯离线子任务，新增 1,893 条 master 数据。
- **E58 R2Y 语义覆盖真相**：27 组里 MC 626 + GM 381 = 70% 仍是系数 bank；写者覆盖仅 43.8%。
- **E59 49 张 eep 表 = A5+B7+C7+G2–G7 30**；A/C→载入器 `0x81EA20`（w3=0/1）→ 2×128 B 曲线；G 组→构建器。
- **E60 `0x1_1D237C10` 是 pq_cnr 读者**，R2Y 载入器是 `0x81EA20`。
- **E61 CE 无注册表**，只有 37 项消息 ID 跳转表（file `0x20F1370`）；`prepare_iq_default`=ID 0x08（只 trace）、`set_iq`=ID 0x06。
- **E62 DRC 帧级写的是 cam 影子**，真 MMIO 只有 IQ setter `0x10A8020`；钳位 53/40、跨度门限 180。
- **E63 IPCU 消息 `0x38 B`** + 寄存器窗 + 通道映射（unit=n//8, mb=n%8）。
- **E64 FDL = DynaComware 字体描述语言**（向量命令流），装载器 `0x49714`；24×24 1bpp 已渲染。
- **E65 V-Log 不是独立链**，是同一 ISP + 一个 flag + 四处换套；降噪重主因是 CNR。

## 三十一、离线八线五（2026-12-08 凌晨）

- `30_离线八线五/`：8 个纯离线子任务，新增 1,494 条 master 数据。
- **E66 MC 626 条解开**：26 header + 600 MCK；24 bank = 12 字母 × 2 index；120 个 3×3 矩阵；setter `0x10A07A0`/`0x10A63E0`。
- **E67 GM 381 条解开**：5 族(GMAL/GMR/GMG/GMB/GMYB) × 3 数组 × 25 reg；25 reg 打包 49 个 16-bit 节点；GMR/GMG/GMB 无固件写者。
- **E68 49 表落点**：13 池属 `0x81FE60`；25+4 池属 `0x820930`；G 组只落 EG-HW/MW/LW/DT/CMP。
- **E69 ISP 唯一链序**：SEN→SRO→B2B(RAW+WNR)→B2R→LTM→TDNR→MEM→R2Y→CNR(C)→IPU→RSZ。
- **E70 CE 7 函数**：pipe `0x117875938` stride 0x2D0；ctx 6 描述符 +0x1A0..0x1F0；CE 握手寄存器。
- **E71 CNR setter 在 app 内不存在**（负结果），参数走 IPC 序列化器 `0x1072EF0`。
- **E72 FDL**：`0x49714` 是绘制对象构造器；格式注册表 `0x1C660`；rasterizer 在共享库。
- **E73 WNR**：表边界 `0x11CE0–0x125A0`；读者 `0x8114F0`；全局因子是 21 档斜坡第 11 项。

## 三十二、离线八线六（2026-12-08 凌晨）

- `31_离线八线六/`：8 个纯离线子任务，新增 1,030 条 master 数据。
- **E74 MC 上游**：调用者 `0x827D60`；参数块 = 槽 `0x110C83000+idx*0x9A00+0x69B8`；无静态默认表（运行期填）。
- **E75 GMYB 冲突不存在**：`ubfiz #0x11` 是 word 索引；bit12=0（V2.7）⇒ GMYB 死代码；HLG 1302 走 GMAL。
- **E76 CNR setter 找回**：`IM_CNR_OTF_Ctrl_C` file `0x1052640`（34 str 写满 `0x16405000..`）；71 的负结果作废。
- **E77 IPU**：main_process 入口 `0xA32720`；DCE 由 RTOS 编；消息表 `0x20E969C`；DROP_IPU 存在。
- **E78 LUTL/LUTE/LUTT 是 DISP 显示 LUT**，不是 B2R。
- **E79 B2B 38 子块 / B2R 16 组**（含 HFA、RSZ 多相系数 57）。
- **E80 LTM = RBK 43 + MAP 58 + LTM 116；TDNR = 帧缓存 15 + 混合 48**。
- **E81 05_program 无 LOAD 区块**（20 串是 LZO 片段）；veneer 目标在 compress_pr；rasterizer 仍未定位。

## 三十三、A 组收尾（2026-12-08 凌晨）

- `32_A组收尾/`：10 个纯离线子任务，新增 1,562 条 master 数据。
- **E82 CNR**：V-Log/普通不是 OTF/OFL 之分（`ctx[9]` 只在 reader 选数值）；OTF/OFL 由 pq 工作项类型选；34 个 str 全映射。
- **E83 R2Y**：`0x827D60` 自身 0 写，13 个 setter；WGT = 2D 权重图。
- **E84 B2B = 966 reg/unit（不是 559）**：ELF 227 / LGM 105 / AKICK 84 / PGAINP 47 / FSHD 43。
- **E85 B2B 写者在 app**（用 `[0x16000000]+unit<<15+0x200000` 公式，非字面量）。
- **E86 ELF**：参数镜像 `dest+0x900`；`ELFRWNR` 恒 0；WNR 与 ELF 是相邻两个子块。
- **E87 LTM**：257×u16 曲线直写表 RAM 别名 `0x16A40000`（514 B/表，LSRAMEN bit12/13）；`eep+0x17D22/0x17D30` 在 app 内 0 xref。
- **E88 DROP_IPU 只在 still**；13 份“路由表”是同一 prefab 名数组副本（VA `0x1_1D633398`）。
- **E89 `0xB4FF0` 是 Vivante 自测**；真字形链 `0x1EDD07C0 → 0x1EDD0130`，int16 命令格式已解（1/2/3/4 → MOVE/LINE/QUAD/CLOSE）。
- **E90 MC 无静态默认表**；默认槽 #0x108；`0x8DE` 是 TLV 源偏移。
- **E91 DISP 名表不存在**；94 槽全在 DISP0/1-MAIN 0x2xx；22 候选 + 72 仍无名。

## 三十四、B 组第一批（2026-12-08 凌晨）

- `33_B组一批/`：8 个纯离线子任务，新增 475 条 master 数据。
- **E92 菜单**：1,582 模板 / 1,425 唯一 / 58 组；`enable` 只有 `%s`；硬隐藏 4 项；音频 0 项；`crtv_ctrl_*` 是遗留块。
- **E93 CameraIFD 70 tag**：15 组，28 个可定性（0x3000–0x310B = WB 预置 R/B×1024 等）；写出器 6 类来源。
- **E94 AF Info = 13 条 TLV**（填满 4936 B）；tag 表真实起点 `0xB4228`；`0x1_22368090` 属 AFFrameDisplay。
- **E95 IPCU 无 opcode**：命令类型 = 邮箱号 0–23；`data[0]` 是通道号（更正 61 的 TID）；业务码在载荷。
- **E96 Codec = CS47L35**（2026-12-24 实拍更正；原 CS47L90 推断作废）；按 L35 手册：`FVCO=FREF×3×FRATIO×(N+THETA/LAMBDA)`，SYSCLK=FVCO/3，DSPCLK=FVCO/2；MCLK1 = 12.288 MHz。详见 §112 顶部更正与 §122。
- **E97 GPU2D ISR 读 `+0x10` 不是 `+0x20`**（`+0x20` = CHIP_MODEL）；提交 `0xB23D30`；VG opcode 0–9。
- **E98 24 模式档位**：516 行产品表；**全幅 6K/4K 60p 物理不存在**；1080p59.94 运行时 = SDM7。
- **E99 VCL 符号地址全部是名字串**（25-encoder 的 7 个“函数地址”需降级）；VclRingBuffer vtable `0x11F9BD9D8`。

## 三十五、B 组第二批（2026-12-08 凌晨）

- `34_B组二批/`：8 个纯离线子任务，新增 716 条 master 数据。
- **E100 13 版 eep**：5,504 行差异；5 对仅版本戳；**唯一未解释 U1 = V1.2→V1.3 的 3,316 B**；**V2.4 整块重写 AF 光圈门**（0x5C26 0→800、0x5C40/0x5C7E 800→1800）。
- **E101 pipe**：数量由 prefab 的 1PIPE/2PIPE 决定（非模式描述符）；pipe1 跑完整链；2PIPE = 前段吞吐并行。
- **E102 FDL 解码器已定位**：font ops vtable `0x1EDE0068` → `0x1EDE8F70/0x1EDE90F0` → 令牌解释器 `0x1F03E230` + token reader `0x1F03E1A0`。
- **E103 BLD/CG**：BLD 入参 0x4B（12/12/12）；CG 入参 0x2E 是 **8+8+7=23**；**7/4 节点消费者 0 命中**（负结果）。
- **E104 B2B 位域**：37 wrapper + 36 helper → **260 写记录/234 寄存器**（24%）、**111 位域/104 寄存器**（11%）。
- **E105 eep 五区**：A/K/U/X 不是 eep_fix 内部区，是**五个独立服务 ROM 区**；F 切成 49 块。
- **E106 DNG 负结果闭合**：kernel/rootfs 全解压后 11/12 token=0，无驱动无库 ⇒ 无 DNG 写出路径（◆）。
- **E107 跨机型色彩**：RCG/LUT 全平台相同；MC/GM 结构同；CC0/CC2/gamma 机型专属；**S5M2 ≡ S5M2X 表级**。

## 三十五点五、普通模式 PTP 实测（2026-12-08）

- 真机 `04DA:2382`：DeviceInfo = **19 ops / 1 prop / 20 events / 5 image formats**；属性只有 `0x5001`（电量 100%）。
- StorageIDs = `0x10000`(SD1) / `0x20000`(SD2)；**GetStorageInfo 全部 0x2008**。
- `GetObjectHandles` 仅 `storage=ALL + fmt=0/0x3001 + parent=0` 返回 1 个句柄 `0x11000000`=DCIM；**层级遍历 0x2006/0x2013 ⇒ 普通模式不能列文件**。
- **一次不支持操作超时会卡死 PTP OUT 端点，只能拔插恢复**（usb reset / claim 无效）。
- 结论：普通模式只读价值有限；寄存器级要读必须进**服务模式**（见 454 手册）。

## 三十五点六、服务模式实测（2026-12-08）

- **MCE 真实 ISR 表已读到**（`0x4_17D2A850`）：INTID 30/32–45 共 15 个有效，33–45 在 app（`0x1_1D5EC280` 起步长 0xF0），30/32 在 RTOS。
- 默认分发器表：30/32–45 = `0x10F95A190`；**31 = `0x10F95ADF0`**（另一分发器）。
- **推翻“表是运行期才装”**：表本体在 `rtos file 0x1866F0`，447 项 × 0x38 静态可读，handler 全在 app，与真机逐项吻合。
- MCE 单元 3–15 的 `+0x30` 回调静态为 0；RTOS 侧 INTID 30 handler 是 `ret`，32 是真函数。
- **事故**：`page 0x14023000`（NoC）触发 I/O error 并把相机踢回普通模式；NoC 页必须单页试、且放在会话最后。

### 35.6.1 服务模式会话 2（2026-12-08）

- **MCE 单元回调运行期也为 0**：IRQ 表 idx 3–33（含 MCE 3–15）的 `+0x30` 全 0 ⇒ INTID 33–45 的 trampoline 只做 EOI。
- **GM 曲线首次读到**：`GMAL` 读回全 0（只写别名），**曲线要从 `GMYB` 读**；49 点 = 0,32,…,12288,13003,14336,15360,16383（单调）。
- **IPU wrapper 实值**：+0x00=0x300、+0x04=0x200、+0x40=0x0FE00000、+0x44=0x0FEF0000（与静态常量一致）。
- **CNR 阈值实值**：OTF_CSPR +0x28/0x30/0x38=0x02400300、+0x2C/0x34/0x3C=0x00C00180；CSPREN/MCEN=1。
- **DISP ch1 复核**：960×640、L0Y/L0C HGA=0x600、FHSIZE0=0x400、OVSIZE=640/OHSIZE=960；ch0 全 0。
- **R2Y[1] 三页全 0** ⇒ 服务模式只跑 pipe0。
- **NoC 段不可读（第二次实证）**：`0x14C0A000` 立即掉模式 ⇒ `0x140xxxxx/0x14C0xxxxx` 整段放弃。

## 三十六、真机只读执行手册

- `10_实机只读/459-真机只读执行手册.md`：把 453 §8.2 的 10 项拆成可执行步骤。
- **只读三命令**：`info` / `snap`（0x48，4 B/请求，任意 64-bit PA）/ `page`（0x5C，1 KiB/请求，仅 32-bit + 1 KiB 对齐）。
- **禁用写路径**：`install/stage/arm/put/go/canary`。
- **禁读**：`0x19828000`（SD2/UHS-II，读一次即 wedge → 拔插）。
- **预算** 420 请求/会话；建议 4 次会话：S1 MCE+NoC+IPU+GM（≈110）、S2/S3 MC 矩阵（≈530）、S4 VIF crop live（≈20）。
- 判据速查与数据回灌流程见手册 §7/§6。

### 36.1 B 组第二轮（E116–E121）

| # | 结论 |
|---|---|
| E116 | **FDL 是 LE24 不是 BE24**（107 反了）：reader `orr w2,w3,w2,lsl#8` = LE16；3B 表 = `b0\|b1<<8\|b2<<16`；`rev/rev16/rev32` 全镜像 0 条。**按正确语义重跑 tpl 容器 ASCII 95/95 精确消费**（原 0/95）；记录格式 `[u8 flags][度量对][u16 payload_len][payload]` 闭环 |
| E117 | **VclAVInputManager 真表 = `0x11F9B7650`（27 槽）**，slot16–19 = changeRateInternal/insertIDRInternal/changeRateConfigInternal/compChangeVideoSizeInternal；`0x11F54B540` 不是工厂；**VclDirector slot75–80 = 六个 ret-only 空 virtual**（109 名称全部是 +0x10 错标）；补漏 VclDirectorEncPCM `0x11F9BC7F0` |
| E118 | **MCK = 1080×u16 = 120 个 3×3**（600 是寄存器数）；`0x823DF0` 用 Q31 插值从 **PhotoStyle DB `0x1D13800` 的 4 张 12×9 表（17 entry×0x424）** 生成，**17/17 全单位阵**；“66 矩阵”是 600/9 伪影；**非平凡系数全库未发现** |
| E119 | **RTOS 无 B2B 写者**（43 万指令 7 类构造全 0）；app 再补 +2 位域、+14 写者偏移；覆盖率 **147/966（15.2%）**；**696 个寄存器连写者都没有** |
| E120 | **DISP 72 槽 = 36 偏移 × 2 通道**：4 槽是 64-bit 地址高半、2 槽是硬连线常量（`+0x20C`=0x03020100）、**66 槽 0 写者 0 读者**；960×640 全由已命名槽承载；**`+0x280`=640 是格式 EXT 字不是尺寸槽** |
| E121 | **eep 尾部多条更正**：`0x18800–0x19E9D` 是活参数区（347 条直读）；`0x1BC00` 全零但有 2 指针；`0x1C800 "LUMIX"`；`0x1E000` 44 B 活参数块；**`0x1E400–0x20000` 是尺寸/ROI 表（0.875 缩放精确）** |

### 36.2 模拟器收尾（E122–E123）

- **B2B 写序抓全了**：TCG 插件 `b2bwatch.c`（mem callback + 物理区间过滤）抓到 **4255 次写 / 574 寄存器 / 314 写者 PC**，全在 cpu3；**只有 unit 0 与 unit 4 被初始化**；**197 个是新写者**（377 个已在册）。
- **FDL 缩放全局**：槽 `0x1_1F041F88` → `0x1_121176888`，结构首字 `0x00060000` = **768×512**，与 IPU wrapper 真机值逐值吻合 ⇒ 就是 FDL/IPU 渲染目标尺寸。
- 产物：`10_实机只读/b2b_writes_emulator.log`、`fdl_scale.bin`、`b2bwatch.c`；数据集 `35_B组收尾/122-b2b-seq`、`123-fdl-scale`。

### 36.3 插件读源寄存器（E124–E125）

- **负结果**：QEMU 插件在 mem 回调里读源寄存器**不可靠**——同一 pc / 同一寄存器两次运行值不同（`0x16200004`: `0x1F14D3CC` vs `0xD9E03D7B`），且 B2B MMIO 读回恒 0，无法交叉验证。
- **补救得了更好的东西**：对 4951 条写事件做「动态写序 + 静态回溯」，命中 `bfi` 1381 条 / `bfxil` 991 条，其 `(lsb,width)` 就是该次写更新的位段 ⇒ **283 个 B2B 寄存器拿到位域掩码**（原 104）。例：`0x1620000C`=[8:9]、`0x16200808`=[0][4][8][12]、`0x16200304`=[0:16]、`0x16201420`=[16:29]。
- 产物：`35_B组收尾/124-b2b-live-masks/`（283 行 + 469 段位域 CSV）。

## 三十七、边界

- 本包是**静态 + 既有实测归纳**，不是运行期遥测；`○` **774** 行仍需真机/模拟器闭环（旧文 548 已过期）。
- 主要未决：PMIC 型号/地址、PMUCRSC 与 0x0DFF 块的名字级绑定、CCU 活频率、Codec 真实总线/地址、USB 完整描述符、AWB 两列物理量纲、闪烁检测算法本体、视频逐帧描述符、DNG 写出链。

## 三十八、2026-12-09 补充 · 运行期整机业务流程与 USB-C 调试控制台

> 本包 2026-12-07 版以**静态字节/寄存器级拆解**为主。2026-12-09 补入“运行期整机业务流程”这一层：启动链 → Linux 初始化 → RTOS/Linux ICC → USB 人格/gadget → 服务模式 → 更新/恢复 → 调试控制台。正文见 `03_报告/S5M2X_V27_字节级寄存器级全拆解.md` **第 117 章**；本节为摘要与导航。

### 38.1 一句话流程

**ROM/loader1 拉起 RTOS 与 Linux → `nwa` 经 ICC 与 RTOS 握手 → RTOS 发 `0x5004` → `netstart` 挂 rootfs1、拉起 `usbd/ua/psm/dfs` → `usbd` 按 ICC 身份表选 USB 人格并建 configfs gadget → 宿主看到对应 USB 设备。**

### 38.2 新增结论（对应原包缺口）

| 层 | 补充内容 | 数据/证据 |
|---|---|---|
| 启动链 | ROM→loader1（`0x08200000`，T1 表/DMA 8 子镜像/compress_pr）→RTOS→U-Boot→kernel/DTB→rootfs0 | 500；`CLK-0013/0014/0024` |
| Linux 初始化 | `finit`→rc.local→S02/S03/S10；`/mnt/rfs2` 由 netstart 挂；SD 是 char dev 非块挂载 | 500；`IO7-0005`；`RR-0018` |
| ICC | `nwa` 通过 `/dev/icc*` 与 RTOS 通信；`0x5004` 触发 netstart/usbdevstart；模拟器 ASSERT 根因=CPU 亲和性错位 | 506 |
| USB 人格 | `usbd` 身份表 7×32 B（`IO6-0016`）；PID 由 RTOS 经 ICC 选：2382 PTP / 2370 服务 / 2372 默认 / 2834 旧 UMS | `10_实机只读`；`11_真机服务模式`；500 |
| gadget 机制 | `UDC=19880000.dwc3` 来自 DT；configfs `i_size==0`（不能用 `-s`）；原厂 `libcomposite.ko` 单 gadget 限制（`android0`，第二个 gadget EEXIST→误报 ENOMEM） | 503/504 |
| 服务模式 | `04DA:2370` + `ffs.mnt`；212 op；任意 DRAM 读写；OVSIZE/OHSIZE=640/960 | `11_真机服务模式/`；448 |
| 更新/恢复 | UPD 引擎在 `06_compress_pr`；SD 盲刷 `MC8223X.upd`；policy=1；loader1 s3 + 黑屏陷阱 ⇒ 软件救援判死 | AGENTS 第 5 条；468 |
| **调试控制台** | **v9.3a（0x0361）：复用 g1（order D）+ sysfs tty 节点 + clocal + fd3 常开 + icrnl → `04DA:2380` + root shell（`id`→uid=0）** | 511/512 |

### 38.3 调试控制台（本包新增能力）

- 版本：v9.3a / UPD `0x0361`（SHA `8711ccfb…`）；回滚 `0x0363`（`6146dbf5…`）；
- 真机判据：宿主 `04DA:2380` / `LUMIX S5M2X ACM debug`，`/dev/cu.usbmodem1102` 打开后收到 `DBGACMCONSOLE READY` + `DBGALIVE`，`id` → `uid=0 gid=0`；
- 代价：控制台模式下 `usbd` SIGSTOP、产品 PTP 暂停；可改为条件触发（标志文件/按键）以保留日常 PTP；
- 设计逐项依据见 `03_报告` 第 117.8 节；全流程复盘（五层错误 + 成功动作）见 `analysis/512-USB-C控制台全流程复盘-错在哪与怎么成功-20261209.md`。

### 38.4 导航

| 内容 | 位置 |
|---|---|
| 第 117 章正文 | `03_报告/S5M2X_V27_字节级寄存器级全拆解.md` §117 |
| 真机成功实证 | `analysis/511-真机USB-C调试控制台打通-20261209.md` |
| 全流程复盘 | `analysis/512-USB-C控制台全流程复盘-错在哪与怎么成功-20261209.md` |
| 启动链/USB 栈建模 | `analysis/500-启动链与USB栈-完整建模-20261209.md` |
| 模拟器 USB 环境/数据面 | `analysis/504`、`analysis/507` |
| 上电/服务模式缺口 | `analysis/508` |
| 救援链判死 | `analysis/468-救援链黑屏定位-20261209.md` |

### 38.5 边界声明

- 本补充**不改变**原包已有的静态拆解结论与数据行，只新增运行期业务流程章节与摘要；
- 原包“未决清单”仍然有效；新增的未闭环项见 `03_报告` §117.10；
- 调试控制台是**非原厂分支**，上机前需评估风险；本机当前 loader1=s3、无软件救援，写 NAND 前必须有编程器/第二机身。

## 三十九、2026-12-13 全面深挖增补（第 118 章）

> 2026-12-13 对 443 包做全面深挖：7 个域、17 条工作流、纯离线；**保留原 20,063 行基线，canonical master 已合并为 20,883 行，不改 1–117 章**。

### 39.1 为什么还有得挖

旧包之前说的“收尾”只是 `513` 的**交付一致性校验**（文件/副本/zip/SHA），不是“固件已被穷尽”。`728a/738a` 复核发现包内仍有未消化证据、错解与未读硬件面；FULL 1080p60 后来继续挖，是因为 443 只覆盖“读出一侧”，请求→capture ctx→PAS→StatPas→CE/PD 是 443 之后才打开的层。

### 39.2 新增内容

| 内容 | 位置 | 规模 |
|---|---|---:|
| 第 118 章 | `03_报告/S5M2X_V27_字节级寄存器级全拆解.md`（第 118 章，含 §118.10 七域正文） | 单一全量文件 |
| 七域原始证据 | `36_全面深挖20261213/` | 见其 README（正文已并入第 118 章） |
| 新增事实行 | `05_数据/deep_rows.csv` | **844** 行（820 深挖 + 24 PS 候选） |
| 写者-读者关系 | `05_数据/relations.csv` | 见文件 |
| 源数据索引 | `05_数据/443data_file_index.csv` | **1,159** 文件 |
| 旧包纠错 | `05_数据/corrections.csv` | C01–C26（含 C02b，共 27 条） |
| 证据归并 | `05_数据/post443_evidence_map.csv` | 443 后关键报告 |
| 本机交付副本 | `S5M2X_V27_交付_20261207/` | 已全量覆盖为 500 文件（2026-12-14 合并后） |

### 39.3 统计口径

- 基线：20,063 行 / ◆15,407 / ◇3,895 / ○761（`master_rows_20261207_baseline.csv`，保留）；
- canonical：20,907 行 / ◆16,177 / ◇3,955 / ○775（已同步 XLSX/HTML；2026-12-16 晚并入 24 行 PS 候选后）；复核轮快照 20,883 行 / ◆16,162 / ◇3,947 / ○774 保留于 37_ 复核与 §四十。
- 新增行：2026-12-13 深挖 820 行见 `36_全面深挖20261213/README.md`；2026-12-16 晚并入 PS 候选 24 行（`deep_rows.csv` 共 844 行）。
- 旧包 README 中 235 文件/7,834 行/548 ○ 等历史数字保留在原文，以本节与第 118 章为准。

### 39.4 边界

新增内容仍为离线静态/既有工件分析；不连接相机、不跑 QEMU、不写 NAND。深层运行期观测仍标 ○，下一轮按“先离线、后只读”推进。

## 四十、复核与逐项证据（2026-12-16）

本轮重算主表 1,158 个 RID 和版本表 14 个 RID。上轮 59 项的汇总判定为吻合 4、差异 15、限定 14、未决 26。

- 主表 20,883 项。吻合 10,033、差异/需更正 4,318、限定 6,413、未决 26、跳过 93。
- 版本表 1,334 项。吻合 949、差异/需更正 88、限定 297、未决 0。
- 关键更正 139 条。代码定位 4,862 项有 PC 证据，另列 429 项数据和跨组件引用。

从 [参数复核工作簿](37_参数复核20261215/参数复核.xlsx) 第 20 表查看原 59 项。也可直接打开 [逐项验收](37_参数复核20261215/56_逐项复算/原59项验收.csv) 或 [复核报告](37_参数复核20261215/README.md)。

## 四十一、合并后的权威口径与保留清单（2026-12-15）

- **唯一全量文件**：`01_图谱/S5M2X_V27_全工作流图谱.html`、`02_总表/S5M2X_V27_字节级总表.xlsx`、`03_报告/S5M2X_V27_字节级寄存器级全拆解.md`。
- **唯一复核附件**：`37_参数复核20261215/`（原独立目录 `443-参数复核-20261215/` 已并入，不再单独存在）；`README.md` 为复核报告，`全量逐项复核.csv` / `关键更正.csv` / `未决复核对照.csv` / `参数复核.xlsx` 为逐条结果，`10_反编译/` 为函数级反编译证据。
- **权威顺序**：`03_报告` 第 120 章 + `37_参数复核20261215/` 复核结论 ＞ 主包旧章节（1–119）与主表旧表述；冲突处一律以复核为准。`05_数据/master_rows.csv` 在复核轮为 20,883 行；2026-12-16 晚按用户要求并入 PS-0040–PS-0063 24 行（按复核意见修订，20,907 行），复核轮统计与 37_ 报告保留为快照；逐 RID 结论见 `37_参数复核20261215/全量逐项复核.csv`。
- **历史证据保留**：`05_数据/master_rows_20261207_baseline.csv`（20,063 基线）、`deep_rows*.csv`、`04_QA/`、`09_审计/`、`36_全面深挖20261213/` 为历史与溯源保留；引用时以最新复核/第 120 章为准。
- **已合并/去重**：2026-12-14 合并三份“深挖增补”文件；2026-12-15 合并原独立复核附件及其 `PUBLISH-NOTES`；根目录只保留一份 `README.md`、`README-给接收方.md`、`PUBLISH-NOTES.md`、`MANIFEST_SHA256.txt`。

## 四十二、2026-12-16 报告追加索引（§119.45–§119.53）

`03_报告` 在 2026-12-15/16 已追加第 119/120 章之后，**在文件末尾续追加 §119.45–§119.53**（位于第 120 章之后，不覆盖第 120 章与 1–119 章旧文）；发布时 **55,142 行 / 4.1 MB**（原 54,064 行；§119.50 追加前 54,395 行；§119.51 追加前 54,563 行；§119.52 追加前 54,708 行；§119.53 追加前 54,942 行）；**2026-12-16 晚追加第 121 章后为 55232 行 / 4.10 MB**；**2026-12-17 追加 §119.54 后为 55,471 行 / 4.1 MB**。本轮只追加报告与 README/MANIFEST，主表、图谱、XLSX 与 `37_参数复核20261215/` 复核数据未改。

| 节 | 日期 | 主题 |
|---|---|---|
| §119.45 | 2026-12-15 | 补正之三十三：60p AF 链逐层定位（state18→6F0→SDM18+0x8E→w20/98→P_ring） |
| §119.46 | 2026-12-15 | 补正之三十四：60p AF 消费链打通与行为复验（NOP-1/NOP-2、gate 1755、PD_CONSUMED、H1V3_ONLY_FRESH、取景 T0[46]→7） |
| §119.47 | 2026-12-16 | 补正之三十五：60p PDAF 离线总复盘（SDM23/取景左半/PD 值/30p 对照/最终口径/早退门） |
| §119.48 | 2026-12-16 | 补正之三十六：fast-path/掉点门/W06·W34/取景几何与上机手册（v95conv/v95drop/v95geom） |
| §119.49 | 2026-12-16 | 补正之三十七：47728 来源定案、eSM 写者/C5 链、FD 站更正、v95conv 首轮（38 次/目标=AC）与全流程复盘 |
| §119.50 | 2026-12-16 | 补正之三十八：PD 位表/plane2 与 PBLM producer 收官——v95pd2/v95s74/v95pd4 读数、block 结构与取景 LDIV 更正 |
| §119.51 | 2026-12-16 | 补正之三十九：v95pb 首读（W_raw=45/43、path B 477/12、Y1=1255）与 u205–u223 收口——弱 main、A4 轮换、D56 闭合、PBLM 门分裂 |
| §119.52 | 2026-12-16 | 补正之四十：30p v95pb 对照（W_raw=45/43 同 60p、npatB 173/302、Y1=301、B0≈D0）与 u224/u228 收口——A 非 60p 特有、目标链为下一枪 |
| §119.53 | 2026-12-16 | 补正之四十一：eep_v6 失败 / 高对比、v6gate_skip 0x714B78 NOP 与 u240 计数更正（nb7c/v6e=5.09% 未决矛盾）、g3thr_100（g3fail 227、nb7c 70,414、main 757 全 code1）、P0-1 行为轮与 u230–u246 收口（全链路 v4；含 u243–u246） |

- 本轮验收状态未变：60p AF-C 合焦/追焦、取景满幅等门槛仍未过（NOT ACCEPTED）；§119.49–§119.53 只增加离线与真机只读证据（W06/W34 live、v95conv 首轮、v95pd2/v95s74/v95pd4 读数、u173–u202 复盘、v95pb 60p 首读与 u205–u223 收口、v95pb 30p 对照与 u224/u228 收口、v95nx 四轮与 g3thr_100 读数、u230–u246 收口）。
- §119.50 新增：v95pd2（13:37，冷 941/941、score fail 99.4%、state0 96.5%）、v95s74（13:15，other=5×76、S+B0=A8）、v95pd4（17:52，`60P_PD4_A_SOURCE_SPARSE`）读数；block/评分/`S+A4` 更正、41×19 vs 41×13 排除、PBLM producer（u202）、取景 LDIV/OVW 指纹、44B/验收与试错台账。
- §119.51 新增：v95pd4 修正读数（`A_PLANE2_EMPTY`、弱 main、out 码=S78）；u205–u214 口径更正（S74 哨兵、P60/P_A8/anchors、GATE=desc、S+A8 写者、7 条对账）；u207 门静态 + u219/u223 D56/GATE 闭合；**v95pb 60p 首读**（W_raw=45/43、范围门 43.6%/33.3%、path B 477/12、Y1=1255、B0=AC/D0=41906、GATE 5020=4×1255、resid 28027/nc2c≠npatB）；u215–u222 探针/静态（v95drv/v95g2 未上机、cand/target、mode2/u32、A4/anchors、entry gate）；取景 LDIV 三档；u213 修复预研与 W_raw；34 行修正表与下一步。
- §119.52 新增：**v95pb 30p 对照**（20:49:37，`30P_PB_W_H_DEVIATION`；W_raw=45/43 同 60p、nvrange 42.9%/40.1%、npatB 173/302、Y1=301、S+B0=15385≈S+D0=15350、GATE 1204=4×301、score 1 pass/1249）；**结论反转**（A 非 60p 特有/非不合焦充分原因，差别在目标链：30p B0≈D0 vs 60p pb AC / pd4 19808）；u224 W/H 收束（45=带全宽、41=带内有效宽，cam+0xCC4 为 desc8 索引 0..7）；u228 30p 预期被否/成立与验收执行单 v2 状态；resid 65,117、nc2c≠npatB、S+A4 与 P_cur+B0 不一致、nelem 缺口；12 行修正表与下一步（v95mx/v95drv/v95g2/v95geom3/验收）。
- §119.53 新增：**eep_v6**（W `5C4F/55` 1→4 写后 0104/0104、录后 0101/0101 重载回 1 → EEP 路死）；**高对比轮**（G3 95.5%、nb7c 2,898、main 0 → 场景非因；w16 100–149 修正 1,141,471）；**v6gate_skip**（`0x714B78 b.ls→NOP`，5 次回读；u240 计数更正 v6e 49,815 / nb7c 2,537 / v6fail 47,278，nb7c/v6e=5.09% → 未决矛盾；main 1093 全 code1、S74=S+B0=48,016、S+D0=42,083、S98 3:1122/4:26/5:3）；**g3thr_100**（G3 150→100：g3fail 227=0.08%、nb7c 70,414=25.58% w27p、v6fail 96,516、u32 invalid 72.75%、main 757 全 code1、S74=10,553≈D0、行为「没有任何对焦动作」）；**P0-1 无探针行为轮**（「有对焦动作、只动了两下就停」）；u230–u246 前情（nbb8 四因、invalid/s16 哨兵链、v8=round(v4/64)、v6 出身、S+B0 写者、v95mx 21:09 读数、全链路 v4、s16、30p 基线）；**u243–u246 23:44–23:47 并入**（loss budget 前二 v6fail 35.06% + pathB 21.36%；s98=5→w21=0，752/757 帧不 CALL；`u32≤1` 仅 612；s16 表 `R+0x6290+2·(face·0xC36+idx)` / idx434→`R+0x65F4`、`R+0x7E60`；T 候选 10553/10554→s16≈0；S74 在域内非早退；30p「正常」仅口述、S74 哨兵、drop30 CALL 50.6%；u243 反对叠 v6gate_skip）；36 行修正表与下一步。
- 本节追加后，`03_报告`、`README.md`、`README-给接收方.md` 的 SHA-256 已在 `MANIFEST_SHA256.txt` 重算；清单按现有生成器对当前包内文件全量重算（条目数见清单文件）。


## 四十三、2026-12-16 晚：PhotoStyle / ARRI LogC3 候选并入（PS-0040–PS-0063）

按用户要求，将 `arrilogc3/661–664` 的 PhotoStyle/ARRI LogC3 深挖参数**直接并入原文件**（不新增外挂报告）；并入前逐条采用 `37_参数复核20261215/04_色彩/candidates.csv` 的复核意见（差异/限定/未决），不把试验/跨机/历史模拟器日志升级为原厂或成品结论。本次改动：

- `05_数据/master_rows.csv` +24 行（PS-0040–PS-0063，WF06，stage_seq 105–111）→ **20,907 行**；`deep_rows.csv`/`deep_rows_v2.csv` → **844 行**；`relations.csv` +14 → **242 条**。
- `18_色彩表/color_tables.csv`：更新 CT-001/002/008/009 notes；新增 CT-027（R2Y 运行期 gamma 缓存）/CT-028（试验数据镜像）/CT-029（可见性三表）/CT-030（标题表/查询）/CT-031（LUT compact10 分支与 TDL 指针表）→ **31 行**。
- `03_报告` 追加 **第 121 章**（含复核修订逐条表、地址速查、边界、复现资料）。
- `02_总表/S5M2X_V27_字节级总表.xlsx`：`全部明细`/`WF06 ISP 与色彩管线`/`深挖-01_深挖明细`/`深挖-06_ISP拍照` 追加 24 行；`深挖-02_关系` +14；`总览` 计数同步（总行数 20,907、WF06 7,930、寄存器 10,597、组件 1,091、◆16,177/◇3,955/○775、WF06 图节点 41）。
- `01_图谱/S5M2X_V27_全工作流图谱.html`：`window.__ATLAS__` 追加 24 行；WF06 新增 10 节点/10 边（PhotoStyle 记录→可见性表→MY/20项→标题链→选择状态→compact源→gamma缓存→LUT id9/TDL→试验数据→边界→真机历史）；stats/头部计数/生成时间同步。
- `05_数据/README_深挖增补.md`、`18_色彩表/21-色彩表静态清单.md`、`18_色彩表/color_tables_REPORT.md`、`19_主ISP/22-主ISP色链块图.md`、`21_色彩语义/23-CC0-gamma-LUT语义.md`、`37_参数复核20261215/README.md`、`37_参数复核20261215/04_色彩/README.md` 加注并入说明/更正。
- `MANIFEST_SHA256.txt` 重算；备份在 `work/deep443/backup_20261216_arri/`。

**口径与更正**：37_复核的 20,883 行 / PS 止于 0039 / 候选未纳入主表统计为**复核轮快照**，复核结论保留并适用于并入行（见第 121 章表 121.1）。旧文中的历史计数不改写，当前 canonical 以本节与第 121 章为准。并入行已落实的关键更正：完整 `program` 偏移 +0x200（PS-0040/41/42/45/46）；entry17 在 RTOS 0xC5D90（完整 program 0xC5F90，**0xC5DF0 为 entry23**）；set45 表 VA/PA=`0x11E741618`/`0x41E741618`、原厂 Y 末 1302（PS-0055）；PS-0059 第 2 轮回原厂 Y、32/64/96 非 Y 判据；PS-0060 仅负对照未证 sprite；PS-0052 仅模拟器 t139 图标、未证机身提交；PS-0061 未决。


## 四十四、2026-12-17 报告追加索引（§119.54）

`03_报告` 在 2026-12-16 晚并入第 121 章之后，末尾续追加 **§119.54**（位于第 121 章之后，不覆盖 §119.45–§119.53、第 121 章与 1–120 章旧文）。**只追加**；主表（20,907 行）、图谱、XLSX 与 `37_参数复核20261215/` 复核数据未改；README 与 `MANIFEST_SHA256.txt` 同步重算。报告追加后 **55,471 行 / 4.1 MB**。

| 节 | 日期 | 主题 |
|---|---|---|
| §119.54 | 2026-12-17 | 补正之四十二：v95s16 / v95drv / v95c9 三枪与 u253–u268 收口——v95drv **A/B 窗混计更正**（B 后 Y1=1046 全 code2 other、CALL=0；A 窗 main30/B8=4/s98=3/state0 不属录制态）；v95c9 wr9 111→B 后 79、9→dispatch 111、抽动一次；D 路、face、G_A clamp、9EC→B8（30p=B8=1）、dispatch→lens 链、D38/DE2/6FC；u268 估数 + H1 定量；u257–u260 历史检索；32 行更正表与下一步 |

- 验收状态未变：60p AF-C 合焦/追焦、取景满幅等门槛仍未过（**NOT ACCEPTED**）；§119.54 只增加离线与真机只读证据。
- §119.54 新增（要点）：
  - **v95s16（00:12，单批 A）**：`n_s16=953`、`last_s16=1174`、`T=10553`、`base=16775`、`mode2=953/953`；953 主体为 **D 路**（0x381160 第二入口 `0x382C38←0x382B20←0x386ED8`，pre-FSM），主路上界 ≤238 Y1（大概率 0）；`s98=0` 是 pre-FSM 快照。
  - **v95drv（01:03）**：`gate=4184=4×1046`（B 站）→ **B 后 Y1=1046 全 other code2、CALL=0**；A 窗 Y1=30 全 main code0；`cmdh_9=0` 与 B 后 0 CALL 自洽；`main30/B8=4/s98=3/state0/CALL 快照` 降为 A 窗（非录制态）。
  - **v95c9（01:47）**：pre_hole 非零（A 窗 en=17293/pre=17299/rd=17309/disp=16/wr9=0/e390=0）；post `wr9=111`、`disp=123`（h9=111）、`e390=1297`；B 后 `call=79`、`exit=en=3246`；**9→dispatch 111→111→111→111 全链闭合**；`wr9 111=32 前窗+79 B 后`；用户「对焦抽动了一次，就没反应了」。
  - **u253–u267**：D 路、arg10=每趟 pass 的 desc 字段（上轮 face0 不成立）、G_A 越界=clamp、`code1↔out[0]` 无关、`cam+0x9EC`=AF 子相位（0/1/2）→ B8=4/1（仅 state0→18 由 9EC 选；30p=B8=1；B8=4 只偶发 2 次；D38=3 从未出现；DE2 bit1/6FC bit3 清 9EC）、dispatch→lens 链（lensFocus 表→0x79E9D0→0x783570→0x77A430→0x77A4B0→0x77CC20→CSIO；lens+0x151 在途旗）。
  - **u268**：v95c9 B 后 Y1∈[850,1130]（post≈1132）、main∈[79,114]、other∈[736,1052]；H1 定量：res=−22→S+3C=−14→1 步 D0 27370→27356、2–4 步→27348→fast-path；call=79 分不了 H1/H2。
  - **u257–u260**：旧 `CMD_NOT_REACHED_364350` 被窗口更正推翻；S9 更严门仍 60p → 「G3 150 太高」站不住；S1M2E 16:9 60p 是 h1v3、mode29≡S9 id24、无 PBLM 同族门不可比；S9/S1R2 af_lens_drive 与 S5 同构。
- 本节追加后，`03_报告`、`README.md`、`README-给接收方.md` 的 SHA-256 已在 `MANIFEST_SHA256.txt` 重算（`work/deep443/make_manifest.py` 全量）；条目数见清单文件。

## 四十五、2026-12-18 数据增补（`05_数据/round11_60pPDAF_20261218/`）

**只加原始数据，不加分析**（分析文档留 `work/round11/`，不进包）；`03_报告` / `02_总表` / `01_图谱` / XLSX 未改。

| 子目录 | 数量 | 内容 |
|---|---:|---|
| `pdmulti/` | 33 | `pdmulti` 50 ms 采样（`pdmulti_60p_*.txt` ×32 + `pdmulti_30p_stock.txt` ×1）|
| `t0_read/` | 7 | ns1 / ns2 的 T0 直读 JSON + `copy.raw`；ns1 record T1/T2 raw + summary |
| `readout_json/` | 83 | round11 各轮探针/直读 JSON |
| `raw_dumps/` | 23 | 块 raw dump（`pdctx60_*`、`cg*_h*`、`nx60_*` …）|
| `logs/` | 865 | round11 读数/探针日志 |
| `aux/v95nx_corrected/` + `aux/zero_holes/` | 6 + 2 | 修正版读数 / zero-hole 批 |
| `patches/` | 9 | 补丁/描述符 build 记录（`build_*.json`）|
| `fields.csv` / `INDEX.csv` / `README.md` | 3 | 字段字典（40 条） / 逐文件清单 / 说明 |

- 字段字典：`fields.csv`（地址 → 字段名/宽度/说明）；完整列见每份 pdmulti 第 2 行 `#f`（14 种列集）。
- 逐文件 SHA-256：`INDEX.csv`（1030 条 = 1028 数据 + `README.md` + `fields.csv`）；全包 `MANIFEST_SHA256.txt` 同步。

## 四十六、2026-12-24 音频 Codec 实拍更正（§112 修订 / §122 追加）

**证据**：用户提供 S5M2X 主板实拍，芯片丝印 `CS47L35 / NRA1YS2311 / TW`；图 `14_视频音频/evidence/CS47L35_board_20261224.jpg`，SHA-256 `0aa9ebec30198ca9f5ef6859df393d5bc2e354ab47fbd238c30118997782c77c`。

| 项 | 旧（按 CS47L90 手册） | 更正（按 CS47L35 DS1085F3） |
|---|---|---|
| 料号 | CS47L90/CS47L91 | **CS47L35** |
| `0x17A` 复位值 | 旧文以 L35 默认 0x0B06 排除 L35 | L35 手册 p.246 复位值就是 **0x2906h**，旧指纹无效 |
| `0x101=0x444`（SYSCLK_FREQ=4） | 73.728 MHz | **98.304 MHz**（p.192） |
| `0x120=0x444`（DSPCLK） | 73.728 MHz | **147.456 MHz**（p.193，范围码 4） |
| FLL → SYSCLK / DSPCLK | 无分频 | FVCO/3、FVCO/2（p.197–198）；FVCO=**294.912 MHz** |
| MCLK1 | 9.216 MHz | **12.288 MHz**（256 fs@48k） |
| `0x100=0x42` 的 32k 源 | 未解 | `CLK_32K_SRC=2` = SYSCLK 自动分频（p.191） |

**音频能力结论**：真机 MOV 4×mono LPCM 24-bit/48k 与 MP4 AAC-LC 2ch/48k/16-bit 都成立；Codec 只用 AIF1+AIF2 各 2ch I2S、48/96k 两档。CS47L35 是 4 ADC、24-bit hub；6 路模拟输入是 mux，不等于 6ch 同时录音。192k、AIF1 6ch TDM、AIF3、SLIMbus、PDM、S/PDIF 及多麦 NR/AEC 等未进入当前链；“未用满”成立，不能据此断言“故意软件阉割”。若全部补齐，上限是 4ch/24-bit/192k + 更多数字 I/O/DSP；没有 32-bit float，也没有 6 路模拟同时录音。详见 [§122](03_报告/S5M2X_V27_字节级寄存器级全拆解.md) 与 [18-Codec实拍与音频能力边界-20261224.md](14_视频音频/18-Codec实拍与音频能力边界-20261224.md)。

仅文档修订（§112 重写 + §122 追加 + 新音频说明 + 照片）；主表/图谱/XLSX/复核数据未改；`MANIFEST_SHA256.txt` 已重算。

## 四十七、2026-12-24 主板主要芯片实拍辨识（新增 38_主板芯片实拍 / §123）

用户提供 6 张 S5M2X 主板微距实拍（1773×2364 JPEG），新增 [38_主板芯片实拍/README.md](38_主板芯片实拍/README.md)（evidence/ 6 张原图 + 1 张未识别芯片丝印裁切）与 03_报告 §123。照片为**丝印读数 → 公开数据手册/订货信息**核对（未上机、未改相机/固件）；型号级 ◆、板上用途为推断 ◇。

| 实拍丝印 | 判读型号 | 功能/封装 | 在 S5M2X 上（推断） |
|---|---|---|---|
| `NXP 546A` | **NXP PCA9546ABS** | 4 通道 I²C 总线开关，HVQFN16 4×4 | I²C 分流/隔离；四路下游未测 |
| `STM32F091VCH6` | **ST STM32F091VCH6** | Cortex-M0 48 MHz、256 KB Flash / 32 KB SRAM，UFBGA100 | 副 MCU/板级管家；对应固件 `33_usbcharge.bin` 的任务名/源码路径（USB 口/充电、按键、风扇 PWM、Stop 等） |
| `R2J30516 MLG` | **Renesas R2J30516MLG** | H8S CPU + DSP、6/7 通道 VCM 驱动 SoC，100-TFLGA 5.5×5.5 | 最可能为机身 IBIS/OIS 音圈电机伺服；需走线确认 |
| `D93F10` | **ROHM BD93F10MWV** | USB Type-C PD 控制器（Sink/UFP、PD 3.0），UQFN040 5×5 | USB-C 口的 PD 取电/供电协商 |
| `MPRX 8891` | **MPS MP8891**（◇ 强） | 4 路 Buck PMIC：3/3/2/2 A、4–16 V、I²C + MTP，QFN-22 3×4 | 整机主 PMIC；`01` 图底部 `MPRX 8891 150` 为同型号 |
| `TPS62363` | **TI TPS62363** | 3 A 同步 Buck、0.5–1.77 V（10 mV 步进）、I²C、2.5 MHz，16-bump DSBGA 2×2 | 主处理器核心电压（DVFS） |
| `1C313 / C66.2G / BYBV13 / 2336A3` | **未识别 ○** | 无引脚小封装；TI 标记查询、SMDMark 均无匹配 | 未定（电源/时钟密集区）；需更清晰微距或位号/原理图 |

边界：照片只能定型号，不能代替走线；未改 `05_数据/master_rows.csv`、`01_图谱/`、`02_总表/`、`37_参数复核20261215/`。`MANIFEST_SHA256.txt` 已重算。


## 四十八、2026-12-29 救砖可行性深挖增补（01_启动升级恢复 / BOOT-0137–BOOT-0157）

仅在现有 [36_全面深挖20261213/01_启动升级恢复](36_全面深挖20261213/01_启动升级恢复/README.md) 内做数据增补，不新建目录、不改主表/图谱/XLSX/复核数据：
- `rows.csv` +21 行（BOOT-0137–BOOT-0157，共 157 行；WF02 55 / WF16 50），覆盖 BootROM mode 分派与 `/SD.DAT` 免签、Mode 4 USB、Mode 7 不降级、ROM 别名窗口；`s3 loader1` 210B diff 与 cave 必挂；U-Boot `0379` bootcmd/CCU/UART7/bootdelay；RTOS 本地 DFS/NAND 栈、盲刷链与 boot task `0x73E110`。
- `relations.csv` +4 条（共 27 条）；`section.md` 追加 §9。
- 结论：纯软件层在零售 mode 7 下无自触发恢复/刷写入口；本地 NAND 写能力仅封闭在 EEP/LUT/校准等内部业务；下一步仍是硬件侧 30-pin 上电实测、`BOOT_STRAP` 扫描、UART7/JTAG、BGA67 编程器兜底。
- `MANIFEST_SHA256.txt` 重算。
