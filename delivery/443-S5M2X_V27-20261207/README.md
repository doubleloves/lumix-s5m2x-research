# LUMIX DC-S5M2X 固件 V2.7 — 字节级/寄存器级拆解交付包

> **📦 本包定位（2026-12-07 起）**：这里只放**正经成果**（主表/图谱/报告/勘误/实测数据）。
> 过程性与试验性产物已移出到 `analysis/444-过程与试错/`（含 A/B 组批量、八线并行批次）。
> **对外交付副本**：`S5M2X_V27_交付_20261207\`（238 文件 / 约 30 MB）与 `dist\S5M2X_V27_交付_20261207.zip`（约 8 MB）；**2026-12-09 已并入运行期业务流程增补（03_报告 第 117 章 / 本 README §三十八）**。


> 对象：Panasonic LUMIX DC-S5M2X（机型码 MC8223X），固件 V2.7（BCD `0x0274`）。
> 性质：离线静态分析 + 既有模拟器/真机只读实测归纳；不碰相机、不改固件。2026-12-10 归档发布（发布版已脱敏本机路径、构建机用户名与外部来源标识）。
> 生成时间：2026-12-07；数据源：`analysis\443-data\`。
> 2026-12-09 补充：运行期整机业务流程与 USB-C 调试控制台（见 §三十八 / 03_报告 第 117 章）。

---

## 一、目录

```
443-S5M2X_V27_交付包/
├─ 01_图谱/
│   └─ S5M2X_V27_全工作流图谱.html      单文件离线交互图谱（3.86 MB）
├─ 02_总表/
│   └─ S5M2X_V27_字节级总表.xlsx        23 个工作表（1.76 MB）
├─ 03_报告/
│   ├─ S5M2X_V27_字节级寄存器级全拆解.md 8 章 + 4 附录 + 第三轮补充（3.1 MB / 4.8 万行）+ 第 117 章运行期业务流程（2026-12-09 增补）
│   ├─ lt.csv                            LTM/TDNR 逐寄存器表（409 行）
│   ├─ eep.csv                           eep 五区表
│   └─ diff_table.csv                    13 版 eep 差分表（5505 行）
├─ 04_QA/
│   ├─ QA报告_基础39项.md               自动检查 39/39 通过
│   ├─ QA报告_最终.md                   7834 行最终 QA（320 抽样/P1·P2 修复）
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
│   ├─ master_rows.csv                  7834 行 × 18 列机器可读总表
│   ├─ schema.md                        18 列字段规范
│   └─ CANON.md                         地址口径与基准事实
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
│   ├─ 95-codec-pll/   CS47L90 + FLL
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
└─ README.md
```

## 二、统计

| 指标 | 数值 |
|---|---:|
| 总行数 | **20063** |
| 覆盖工作流 | **17 / 17** |
| 寄存器/地址条目（去重） | **10174** |
| 有地址字段的行（register/va/pa/file_offset 任一） | **16913** |
| 涉及组件/文件 | **904** |
| ◆ 直证 / ◇ 强推断 / ○ 未定 | **15407 / 3895 / 761** |
| 地址覆盖率（file/VA/PA/register 至少一项） | **90.7%**（flow 行 729 不计入时 **100%**） |
| 版本差分（V2.1–V2.7） | **1334 条 / 7 版 / 305 flow 行** |
| 2026-12-09 增补 | 运行期业务流程 **1 章**（03_报告 第 117 章）+ README §三十八；**数据行统计不变** |

## 三、怎么用

### 1. HTML 图谱（推荐先看）

- 双击打开即可，完全离线，无需服务器。
- 左侧 17 条工作流：WF01 容器、WF02 启动、WF03 内存、WF04 时钟/复位/电源/中断、WF05 传感器、WF06 ISP/色彩、WF07 AF/AE/AWB、WF08 拍照、WF09 视频、WF10 显示、WF11 音频、WF12 存储、WF13 USB/PTP/网络、WF14 RTOS、WF15 Linux、WF16 升级恢复、WF17 调试。
- 点节点看关联的字节/寄存器明细；顶部“总表检索”可按 rid/地址/寄存器/含义/证据搜索。

### 2. XLSX 总表

- `总览`：指标与 17 条工作流行数。
- `全部明细`：7834 行全量。
- 17 张工作流分表。
- `寄存器索引`、`组件索引`、`证据索引`、`未决清单`。

### 3. Markdown 总报告

- 第 1 章总览；第 2–8 章按领域；每章末有“未决清单”。
- 第三轮补充并入 02/04/05/06 章的 `## 9. 第三轮补充（R3）`：
  - 9.1 PMIC/PMU 与上电域
  - 9.2 CCU 运行时门控与写者
  - 9.3 AWB 色温/增益与闪烁检测
  - 9.4 音频控制器/I2S/Codec（最终版）
  - 9.5 编码器 RCP 与码流环
  - 9.6 EXIF/DNG 元数据
  - 9.7 USB 描述符与 PTP 结构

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
- 全部产物本地保存；**本交付包为脱敏后的发布版**。AES 密钥本体不随包分发，报告与表格里只留 SHA-256 指纹。

## 六、复现

```powershell
cd <workdir>
python analysis\443-data\00-base\make_base.py
python analysis\443-data\00-base\gen_legacy_rows.py
python analysis\443-data\00-base\gen_extra_rows.py
python analysis\443-data\00-base\add_more_rows.py
python analysis\443-data\00-base\gen_gap_rows.py
python analysis\443-data\00-base\make_graphs.py
python analysis\443-data\00-base\install_graphs.py
& "$env:DSH_PYTHON" analysis\443-data\00-base\build_atlas.py
python analysis\443-data\90-qa\qa_checks.py
```

> `DSH_PYTHON` 指带 xlsxwriter 的 DSH 内置 Python；系统 Python 缺少该库。

## 七、修改施工索引

- `06_修改索引/修改施工索引.csv`：55 项可改目标（AF 光圈门、V-Log CNR、视频 T0/SDM、U-Boot、USB、LUT、显示、SD 等），每项给原值/建议值/消费者/风险/恢复/验证。
- `修改施工索引说明.md`：L0–L3 风险分级、验证流程、禁止清单；改任何字节前先读它。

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
- **E96 Codec = CS47L90**（◇）；`Fout = FRATIO×(N+THETA/LAMBDA)×Fref`；MCLK1 = 9.216 MHz；EFS 不进 Fout。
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

- 本包是**静态 + 既有实测归纳**，不是运行期遥测；`○` 548 行仍需真机/模拟器闭环。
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
