# 03 · 算力与延迟：S5M2X 的 NPU 到底是什么、能跑多快

> 子报告 / 2026-12-08 / 只读静态分析 + 公开资料检索
> 对象：LUMIX DC-S5M2X（MC8223X）V2.7；SoC SC2006B / Milbeaut M20V
> 证据分级：**◆ 直证**（字节/寄存器/源码/实测）｜**◇ 推断**（有证据链，未闭环）｜**○ 未验证**
> 边界：**没有改固件、没有写相机、没有上传任何文件**。公开资料全部带 URL；官方数据与第三方/媒体分开标。
> 配套数据表：`data/compute_spec.csv`、`data/latency_model.csv`、`data/competitor_compute.csv`

---

## 0. 一屏结论

### 0.1 八个必答问题

| # | 问题 | 答案 | 等级 |
|---|---|---|---|
| 1 | SoC 规格 | 4×Cortex-A53，800 MHz 常态 / 1 GHz overdrive；TSMC 12FFC；LPDDR4X-4266，8 GiB 物理 / 4 GiB 固件窗口；ISP/编码无公开 datasheet，产品级证据到 6K30 / C4K60 / 1080p180 | ◇/◆ |
| 2 | VIP 是哪一代 | **VeriSilicon VIPNano-DI（PID 0x84）**，chipModel `0x8000`，属 **VIP8000 世代**；不是 VIP9000PICO。工具链目标配置 **8 core × 64 MAD = 512 MAC/cycle**；INT8/INT16、无 FP16、EVIS=2、PPU 在 | ◆/◇ |
| 3 | 时钟与峰值 | `cnnclk` 可选 **800 MHz**（PLL01_3/2）或 **500 MHz**（PLL09/4），HANU 再除 1–8（600/700 也是原生档）。按 512 MAC/cycle：**0.614 / 0.819 / 1.024 TOPS @600/800/1000 MHz** | ◆ 时钟树 / ◇ 实际频率 |
| 4 | Roofline 延迟 | 0.3–0.9 GMAC、320×256、1.04 MB 权重 + 677 KB pool；**计算受限**；单次 NPU 段 **1.5–15.2 ms**，中位 **4.7 ms**；DDR 只需 **0.26–1.7 GB/s** | ◇ |
| 5 | 公开同类实测 | A311D（VIPNano-QI）YOLOv5s 640 = **71.51 ms**；MobileNetV2 224 = **6.9 ms**（A311D）/ **21 ms**（i.MX8MP）；A733 = **2.0 ms**。**没有找到 320×256 NanoDet 在 VIP 上的公开精确实测** | ◆ 来源 / ○ 精确同类 |
| 6 | DDR 与总线 | 固件读不到 DDR 类型/位宽/频率；拆机 2×4 GB LPDDR4X-4266、64-bit 推定 ⇒ **34.1 GB/s**（32-bit 则 17.1）。NoC 只有 **4-bit 优先级**，没有带宽配额；**NoC 表里没有 CNN bank**，GPU2D 挂在 ISP_GPU_2D bank | ◆/◇ |
| 7 | 竞品算力 | 索尼/尼康/佳能**都没有公开 TOPS**；官方只给“8× 处理速度”“约 10× 引擎速度”“DIGIC Accelerator”这类代际/架构说法。三家都无可靠媒体 TOPS 可引 | ◆ 官方说法 / ○ TOPS |
| 8 | 本地可测 | 510 op、84,760 B 命令流、677,376 B pool、131,072 B SRAM、1,041,728 B 权重、CCU 门控默认 STOP——全部 ◆；NPU 初始化耗时、实际频率、实际利用率——○ | ◆/○ |

### 0.2 与任务书口径的 4 处更正（必须先看）

| # | 任务书口径 | 本报告证据 | 应该怎么写 |
|---|---|---|---|
| **C1** | “SC2006B / M20V（= GoPro GP2 ‘Karine’）” | 同一 **M20V/Karine IP 家族**可以确认；但 GP2 的公开资料把推理硬件写成 **XM6 内的 CEVA NeuPro**，**未见 VIP**；VIPLite 是 GP3（Mission 1）才列为新增的块。S5M2X 有 VIPNano-DI。另：GP2/GP3 GPU 是 Takumi GV380/GV380S，S5M2X 固件用 Vivante GC355 级 2D；DRAM 2/4 GB vs 8 GB | 写“**同 M20V 家族/同 BSP 的客户变体**”（◆）；**不要写“同一 die”**（○） |
| **C2** | “DRAM 4 GiB” | 4 GiB 是**固件可见窗口**；2026-12-03 拆机确认 **2×4 GB LPDDR4X-4266 = 8 GiB 物理**（236-h） | 写“8 GiB 物理 / 4 GiB 固件窗口” |
| **C3** | “模型输入 320×256” | NBG 张量确实是 **320×256**；但 01-pipeline 实测 CE 适配框是 **320×240**（3:2 → 320×212），240→256 的 16 行由谁补仍 ○ | 算力按 320×256 张量计；注明“有效像素可能少 6–25%” |
| **C4** | “`M20V_CNNCLK_HANU = 0xD15200C[18:4]`” | 驱动源码 `m20v_mux_factor_data` 里该项是 **shift=4 / mask=0xF** ⇒ 字段 **bits[7:4]**；`[18:4]` 与 mask 冲突 | 以驱动为准：`0xD15200C[7:4]`；`0xD152004[11:8]` 是上一级 mux |

> C1 不影响本节的 NPU 结论（PID/模型/时钟都是本机直证），但它决定了“哪些 SoC 规格可以从 GP2 外推”。**CPU/制程/内存按同家族外推（◇）；NPU/GPU 不能按 GP2 外推（GP2 没有 VIP）。**

### 0.3 一句话给决策者

> **S5M2X 的 NPU 是一颗 0.6–1.0 TOPS 级（主口径；物理阵列不确定时上限可到 1.5）的 VeriSilicon VIPNano-DI，不是“大算力 AI 引擎”。** 它跑 320×256、约 0.6 GMAC 的 NanoDet 家族，单次中位 **4.7 ms**、保守可到 15 ms；算力足够，真正的限制在模型分辨率、后处理契约和 AF 链的调度，不在 TOPS。

### 0.4 配套数据表

- [compute_spec.csv](../data/compute_spec.csv)：SoC/VIP/CPU/DDR 规格 + 来源 + 可信度
- [latency_model.csv](../data/latency_model.csv)：情景/频率/MACs/带宽/延迟/占空比
- [competitor_compute.csv](../data/competitor_compute.csv)：索尼/尼康/佳能/松下对比 + 官方 vs 媒体标注

---

## 1. SoC 规格（必答 1）

### 1.1 能确认的规格

| 项目 | 值 | 等级 | 依据 / 说明 |
|---|---|---|---|
| 平台名 | Socionext **SC2006B / Milbeaut M20V**（Karine 家族） | ◆ | 松下 DTS `compatible = "socionext,sc2006"`、注释 “Socionext Milbeaut M20V Evaluation Board”（`pvc04v-MC8223X.dts:2,22`）；U-Boot `milbeaut-sc2006b`（`arch/arm/dts/pvc04v-MC8223X.dts:17`） |
| CPU | **4× Cortex-A53**，AArch64 | ◆ | DTB `cpus` 节点；GP2 公开资料 |
| CPU 主频 | **800 MHz 常态 / 1 GHz overdrive** | ◇ | [HYPOXIC GP2 Research](https://gethypoxic.com/blogs/technical/socionext-gopro-gp2-research)；本机时钟树 `PLL01_3/2 = 800 MHz` 与 800 常态吻合；无 cpufreq 节点，1 GHz 是否启用未读 |
| L1 I / D | 64 KiB / 32 KiB | ◇ | 同上（GP2 公开） |
| L2 | 1 MiB | ◇ | 同上；本地 236-h 写“512 KB/核”，两者冲突，本表取公开值并标 ◇ |
| 制程 | **TSMC 12FFC FinFET** | ◇ | [TechInsights DFR-2202-803](https://www.techinsights.com/products/dfr-2202-803)（GP2 die floorplan；SC2006B 同家族假设） |
| DRAM 类型 | **LPDDR4X-4266**，2×4 GB | ◆ | 2026-12-03 拆机，236-h |
| DRAM 物理容量 | **8 GiB** | ◆ | 同上 |
| 固件可见窗口 | **4 GiB**（低区 `0x4_0000_0000–0x4_FFFF_FFFF`） | ◆ | loader/DTB 地址表；上层 `0x5_` 是否训练未证（236-k） |
| DRAM 位宽 | **64-bit 推定**（2×32-bit） | ◇ | 236-h；32-bit 备选。无 DRAM 控制器寄存器直读 |
| DRAM 带宽 | **34.1 GB/s**（64-bit）/ **17.1 GB/s**（32-bit） | ◇ | 4266 MT/s × 位宽 ÷ 8 |
| ISP 像素率 | **~994 Mpix/s**（传感器上限） | ◇ | 184/188 的传感器/后端分析；不是 SoC datasheet |
| 视频后端 | **10.6 Gbps ≈ 1.33 GB/s** | ◆ | 184/188：6K30 HEVC、C4K60 ProRes、5.8K30 ProRes 三档都贴 10.58–10.62 Gbps |
| ISP/编码 datasheet | **不存在公开版** | ○ | Socionext 官网 Milbeaut 产品页只到 SC2000/SC2002；SC2006 只在客户 GPL 源码和 GoPro 逆向里出现 |
| GPU | **Vivante GC355 级 2D/VG**（固件按 ChipModel 0x355 配置） | ◆ 固件 / ◇ 硬件 | galcore 配置 VG base `0x16E00000`、IRQ 151；硬件型号需运行期读 `0x16E00000+0x20`（219/24-gpu-npu） |
| DSP | **CEVA-XM6** + CDNN | ◆ | `hm_d_ddr` 的 `CDNNManager/CDNNNetwork/DetectionOutputLayer`；DTB `xm6_peri` |
| NPU | **VeriSilicon VIPNano-DI（PID 0x84）** | ◆ | 见 §2 |

### 1.2 “GP2 = M20V = SC2006B 同一 die”吗？

**结论：同家族可以写 ◆；同一 die 只能写 ○。**

支持“同家族”的证据（◆）：

1. 松下 DTS 的 `compatible` 同时出现 `socionext,sc2006` 和 `socionext,milbeaut-sc2006b`，注释直接写 “Milbeaut M20V Evaluation Board”（`pvc04v-MC8223X.dts:2,22`；U-Boot `arch/arm/dts/pvc04v-MC8223X.dts:17`）。
2. 与 GoPro GP2 共用同一套 **Linux 4.19.124 BSP**、同一套 `clk-milbeaut.c`、同一套 T-Kernel + IPCU 架构。
3. GP2 公开资料把 M20V 称为 “Karine”，松下 DTS 的 SoC 名也是 M20V。
4. 目前能确认的 SC2006A/B 差别在 U-Boot 串口驱动：A 用 150 MHz UART 时钟，B 用 200 MHz（`serial_milbeaut.c:113-114`）——这是**同一设计的不同 revision/SKU**，不是另一个架构。

不能写“同一 die”的反证（◇/◆）：

| 维度 | GoPro GP2 | S5M2X（SC2006B） | 含义 |
|---|---|---|---|
| NPU 推理硬件 | **XM6 内的 CEVA NeuPro**；公开资料未见 VIP | **VeriSilicon VIPNano-DI（PID 0x84）** + XM6 CDNN | 推理硬件配置不同；GP3 才把 VIPLite 列为新增块，S5M2X 是另一条客户配置 |
| GPU | **Takumi GV380（GP2）/ GV380S（GP3）**（display composition） | **Vivante GC355 级 2D**（固件） | GPU 配置不同 |
| DRAM | 2 GB（HERO10）/ 4 GB（HERO11 Mini）LPDDR | **8 GB LPDDR4X-4266** | 封装/容量配置不同 |
| UART | GP2 资料未逐项列 | SC2006A 150 MHz / **SC2006B 200 MHz** | 至少是 revision/SKU 差异 |

来源：GP2 推理硬件、GP3 新增 VIPLite 的对比见 [HYPOXIC GP3 Architecture](https://gethypoxic.com/blogs/technical/gopro-mission-1-gp3-image-pipeline)（第三方深度逆向）；GP2 GPU/DRAM 见 [HERO10 Teardown](https://gethypoxic.com/blogs/technical/gopro-hero10-teardown) 与 [GP2 Research](https://gethypoxic.com/blogs/technical/socionext-gopro-gp2-research)。

> **正确写法**：`SC2006B 是 Socionext M20V（Karine）家族里、松下定制的客户 SKU；与 GoPro GP2 同 IP 家族/同 BSP，但不是同一颗已证实的 die。`
>
> 从 NPU 配置看，S5M2X 更像 GP3 的“M20V + VIP”思路（GP3 也是 VIPLite + XM6），但它的制程/GPU/DRAM 仍是 12FFC 世代（GP3 是 5nm、GV380S、LPDDR5 级）。**它不是 GP2 的简单同 die，也不是 GP3 的 5nm 版本，而是中间的 12FFC + VIP 客户变体。**（◇）
>
> 这对本节的影响：**CPU/制程/内存**可以从 GP2 外推（◇）；**NPU/GPU** 不能——S5M2X 的 VIP 是 GP2 没有的块，必须用本机证据。

### 1.3 ISP / 编码规格：公开资料能说到哪

**没有 SC2006B 的公开 datasheet、block diagram 或 ISP 规格表。** 能拿到的只有产品级证据：

| 层级 | 证据 | 等级 |
|---|---|---|
| GoPro GP2 产品 | HERO10：5.3K60、4K120、2.7K240、23 MP stills | ◆ 产品规格（不等于 SoC datasheet） |
| Panasonic S5M2X 产品 | 6K30、C4K60、5.8K30 ProRes、1080p180、14-bit RAW | ◆ 官方/实测产品规格 |
| 本机后端 | 三档最高模式都贴 **10.58–10.62 Gbps**；传感器像素率 ~994 Mpix/s | ◆/◇ 184/188 |
| SoC ISP 内部 | 13-bit/14-bit pipeline、LTM/CNR/3DNR 等块名 | ◆ 固件块名 / ○ 位宽/吞吐细节 |

**结论**：可以写“这颗 SoC 的 ISP/编码能力至少覆盖 6K30 / C4K60 / 1080p180”，但不能写“SC2006B datasheet 规定 ISP 是 X Mpix/s”。后者不存在公开来源。

---

## 2. VIP 是哪一代（必答 2）

### 2.1 PID 0x84 的身份：VIPNano-DI，不是 VIP9000PICO

四条独立证据：

| # | 证据 | 内容 | 等级 |
|---|---|---|---|
| 1 | 本机 NBG 头 | `VPMN` / version `0x00010014` / `hw_target = 0x84` | ◆ 167 |
| 2 | 本机工具链配置 | `viv_vipnanodi_pid0x84.config`：`chipModel=0x8000; chipRevision=0x7131; productID=0x25080009; customerID=0x84` | ◆ 171 |
| 3 | VeriSilicon 仿真器配置表 | `{"VIPNANODI_PID0X84", 0x8000, 0x7131, 0x25080009, 0x0, 0x84}` | ◆ [gc_vsim_configs.h](https://atomgit.com/openharmony/device_board_unionman/blob/192036a383f97e4d030ef52967584fdbdeb3a41c/unionpi_tiger/kernel/drivers/npu/kernel/inc/gc_vsim_configs.h) |
| 4 | 公开 GH7 自制模型项目 | 明确写 `VIPNANODI_PID0X84`（128 KiB VIP SRAM、uint8、320×256、[7,1680]） | ◆ [gh7-unlocker](https://github.com/kajeagentspi/gh7-unlocker)（第三方，但与本机契约逐项吻合） |

**判定**：

- `0x84` 是 **customerID / hw_target**，不是通用 PID；`productID = 0x25080009`、`chipModel = 0x8000`、`chipRevision = 0x7131` 才是芯片识别参数。
- 产品名是 **VIPNano-DI**，属 **VIP8000 世代**（chipModel `0x8000`）。
- **不是 VIP9000PICO**：VIP9000PICO 的 PID 是 `0xEE`，`chipModel` 是 `0x9000`；Radxa/Allwinner 文档里的 `--optimize VIP9000PICO_PID0XEE` 是另一代目标（[Radxa Acuity 文档](https://docs.radxa.com/en/cubie/a5e/app-dev/npu-dev/cubie-acuity-sdk)）。
- GH7 用同一个 `0x84` target，说明**松下在 GH7/S5M2X 这一代复用了同一 target/同一代 VIPNano-DI**；这不是 S5M2X 独有的私有 NPU。

> 旁证：GH7 项目要求 TIM-VX **v1.1.42 / v1.1.50** 才能产 `VPMN 0x00010014`，与本机 NBG 版本完全一致；其 README 的 stock pool 目标 **≤661.5 KiB（677,376 B）** 与本机 1st 的 pool 677,376 B 精确吻合；其 `GH7_AI.NB` 实际 pool 680,960 B，略大但仍在硬上限 796.4 KiB 内。这条外证把“0x84 = VIPNano-DI + 320×256 + 1.44 MB 槽位 + 661.5 KiB pool”从单机证据提升到**跨机型复现**。

### 2.2 阵列规模与精度

工具链的 `[device]` 配置（`work/acuity/deliverable/VIPNANODI_PID0X84`）：

```
core = 8
mad_per_core = 64
input_buffer_depth = 12
float16_support = False
dynamic_fixed_point-8_support = True
dynamic_fixed_point-16_support = True
asymmetric_quantized-u8_support = True
evis = 2
```

⇒ **8 × 64 = 512 MAC/cycle**（INT8），这是本报告的主口径。

**必须标注的保留项**：这份 `[device]` 文件是 171 从同系列 `VIPNANOQI_PID0X88` 复制、只改 target/pid 得到的（171 §3.2 明说）；它不是 `vcmdtools/cfg/viv_vipnanodi_pid0x84.config` 里的硬件字段。后者只给 `chipModel/chipRevision/productID/customerID`，**没有 MAC 数**。所以：

- `512 MAC/cycle` = **工具链声明的编译目标参数**（◆ 文件直读）；
- “物理阵列就是 512 MAC” = **◇ 推断**，不是 datasheet 实证。

用公开家族规格做交叉：

| 来源 | 型号 | MAC/cycle | 备注 |
|---|---|---:|---|
| [Khronos 2017 VeriSilicon 幻灯片](https://www.khronos.org/assets/uploads/developers/library/2017-embedded-vision-summit/13_VeriSilicon-Vision-Processor-Highlight_May17.pdf) | VIP Nano-D | **768** | “768 MACS/cycle, 30 fps @800 MHz (800×600)” |
| [NXP AN13854](https://www.nxp.com.cn/docs/en/application-note/AN13854.pdf) | VIP8000Nano（i.MX 8M Plus） | **1152** | 1000 MHz，2.3 TOPS |
| 本机工具链 | VIPNano-DI PID 0x84 | **512** | 8×64；比 Nano-D 低一档，属家族低配 |

⇒ 512 在家族里是**合理低配值**；如果实际是 768，峰值要 ×1.5。本报告在 §2.3 给出敏感性行。

> 另一条公开旁证：A311D 的 Khadas 论坛引 datasheet 页 99 写 **768 MAC/cycle（INT8）**（[Khadas 论坛](https://forum.khadas.com/t/vim3-npu/9334/5)），Embedded Recipes 2023 的驱动报告写 VIPNano-QI 有 **8 个 NN（convolution）unit**（[PDF](http://embedded-recipes.org/2023/wp-content/uploads/2023/10/Accelerated-ML-at-the-edge-with-mainline-Tomeu.pdf)）。这与 `core=8` 的“8 个 NN unit”对得上，但说明 `mad_per_core=64` 是**编译器目标值**，未必等于物理上每个 unit 的 MAC 数。**512 是下限估计，768 是更接近 A311D 同级的估计，1152 是 i.MX8MP 级。**

**精度/特性**：

| 项 | 值 | 等级 |
|---|---|---|
| INT8 | 支持（模型是 uint8 量化） | ◆ |
| INT16 | 支持（`dynamic_fixed_point-16_support=True`） | ◆ |
| FP16 | **不支持**（`float16_support=False`） | ◆ |
| 非对称 uint8 量化 | 支持 | ◆ |
| EVIS | **2**（`evis=2`） | ◆ |
| PPU | 在（SH op / `ppu_param_table` 机制），模型只用 3 条 SH op：NV12 预处理 + 2 个 TensorScale | ◆/◇ |
| 输入 buffer 深度 | 12 | ◆ 工具链配置 |

> 注意：`core=8` 与 GP3 公开资料里的 “VIPLite 8-core NPU block” 对得上（[HYPOXIC GP3](https://gethypoxic.com/blogs/technical/gopro-mission-1-gp3-image-pipeline)）。这提高了“8 core”的可信度，但仍不能证明每个 core 就是 64 MAC。

### 2.3 INT8 峰值算力（三档 + 敏感性）

按 **512 MAC/cycle**、1 MAC = 2 ops：

| 频率 | GMAC/s | GOPS | **TOPS** | 说明 |
|---:|---:|---:|---:|---|
| 600 MHz | 307.2 | 614.4 | **0.614** | 800 × 6/8 = 600（HANU pre2，div=8/6） |
| 800 MHz | 409.6 | 819.2 | **0.819** | PLL01_3/2 上限（本报告中位） |
| 1000 MHz | 512.0 | 1024.0 | **1.024** | overdrive 假设，不是 Linux 时钟表原生档 |

敏感性（若物理阵列是 768 MAC/cycle）：

| 频率 | GMAC/s | **TOPS** |
|---:|---:|---:|
| 600 MHz | 460.8 | **0.922** |
| 800 MHz | 614.4 | **1.229** |
| 1000 MHz | 768.0 | **1.536** |

**这三个数就是本报告对“S5M2X NPU 算力”的完整答案**：主口径 **0.61–1.02 TOPS**；若实际是 500 MHz 则下行到 **0.51 TOPS**，若物理阵列是 768 MAC/cycle 则上行到 **1.54 TOPS**。不是 5 TOPS、也不是 10 TOPS。

---

## 3. 时钟与峰值（必答 3）

### 3.1 从时钟树能算出的硬事实

DTB 的 `UCLKXI = 48000000`（48 MHz，`work/unpacked/dtb/devicetree.dts` 第 1022–1026 行）。`clk-milbeaut.c` 的 PLL 公式：

```
PLL01_3   = UCLKXI/2 × 200/3 = 48/2 × 66.667 = 1600 MHz
PLL01_3/2 = 800 MHz      ← cnnclk 的父之一
PLL01_3/4 = 400 MHz      ← aclk_cnn 的父（axidsp）
PLL09     = UCLKXI × 125/3 = 2000 MHz
PLL09/4   = 500 MHz      ← cnnclk 的另一个父
```

`cnnclk` 的完整路径：

```
PLL01_3/2 (800) ─┐
                 ├─ MUX_CNNCLK (0xD152004[11:8]) ─ HANU (0xD15200C[7:4], /1../8) ─ cnnclk gate (0xD1520C8 bit24)
PLL09/4  (500) ─┘
```

| 项 | 值/字段 | 等级 | 依据 |
|---|---|---|---|
| CCU base | `0xD152000`，窗口 `0x3000` | ◆ | DTB `clk@d152000` |
| `cnnclk` gate | `0xD1520C8` bit24（bit25 写使能） | ◆ | `m20v_gate_factor_data`；443 HW2-0045 |
| `aclk_cnn` gate | `0xD1520C8` bit26 | ◆ | 同上 |
| `hclk_dsp` gate | `0xD1520C8` bit6 | ◆ | 同上 |
| `dspclk0/1` gate | bit0 / bit2 | ◆ | 同上 |
| `MUX_CNNCLK` | `0xD152004` bits[11:8]，2 选 1 | ◆ | 驱动 shift=8/mask=0xF |
| `HANU_CNNCLK` | `0xD15200C` bits[7:4]，8 选 1 | ◆ | 驱动 shift=4/mask=0xF；00b/443 的 `[18:4]` 与驱动 mask 不符，建议以驱动为准 |
| HANU 分频 | pre0=/1, pre1=/1.1429, pre2=/1.333, pre3=/1.6, pre4=/2, pre5=/2.667, pre6=/4, pre7=/8 | ◆ | 驱动表 `{8,8}/{8,7}/…/{8,1}` |
| 原生 cnnclk 档（选 800 父） | **800 / 700 / 600 / 500 / 400 / 300 / 200 / 100 MHz** | ◆ 算术 | HANU /1../8 |
| 原生 cnnclk 档（选 500 父） | 500 / 437.5 / 375 / 312.5 / 250 / 187.5 / 125 / 62.5 MHz | ◆ 算术 | 同上 |
| `aclk_cnn` 父 | `axidsp`（PLL01_3/4 = 400 MHz，经只读分频） | ◇ | 驱动表；分频值未读 |
| `hclk_dsp` 父 | `ahbdsp`（同源 PLL01_3/4，经只读分频；名字暗示 200 MHz，未读） | ◇ | 驱动表；分频值未读 |
| PD27 | **“CNN” 电源域** | ◆ | 443 PMU2-0057 |

### 3.2 loader1 交付时的默认值：NPU 是关着的

`analysis/443-data/08b-clock/rows.csv` 的 CLK-0055/0056：

```
CLKSTOP11 (0xD1520C8):
  T1#1 = 0x0F0300CF
  T1#2 = 0x0F2AAAAF
  bit24 cnnclk  = 1  → STOP
  bit26 aclk_cnn= 1  → STOP
  bit6  hclk_dsp= 0  → RUN
  bit0  dspclk0 = 1  → STOP
  bit2  dspclk1 = 1  → STOP
```

⇒ **冷启动后 NPU 的计算时钟和 AXI 时钟都是 STOP**；只有 DSP 的 AHB 总线是 RUN。NPU 由 RTOS 在第一次使用时按需开（`compress_pr` 的 `IAN_ObjectDetector_Initialize` / 7 模型循环，01-pipeline §1.3）。Linux 侧 DTB `cnn_drv status="disabled"`，不会去开。

> 这也解释了为什么启动日志里没有 NPU 初始化打印：**NPU 不是 boot 关键路径**，初始化是 lazy 的（见 §8）。

### 3.3 实际频率：800 是中位，不是实测

| 情景 | 频率 | 依据 | 可信度 |
|---|---:|---|---|
| 保守 | **600 MHz** | 800 父 × 6/8，原生 HANU 档 | ◇ |
| 中位 | **800 MHz** | PLL01_3/2 上限；与 CPU/AXI 同域；GP2 CPU 800；GP3 VIPLite 推理 720 MHz（外证） | ◇ |
| 乐观 | **1000 MHz** | GP2 “1 GHz overdrive”；Linux 时钟表无此档，需 RTOS 改 PLL | ◇/○ |
| 下行风险 | **500 MHz** | 若 RTOS 选 PLL09/4 父，峰值只有 0.512 TOPS | ◇ |

**为什么中位取 800**：

1. `cnnclk` 的两个父是 800 和 500；800 是上限，也是与 CPU/AXI 同 PLL 域的档位。
2. GP2 公开 CPU 800 MHz；GP3 公开 VIPLite 推理 720 MHz、空闲 500 MHz（第三方，但同家族）。
3. 没有读到 `0xD15200C` 的运行期值；也不能从 loader1 的 T1 值推断（T1 只给 gate，不给 mux）。
4. 1000 MHz 只在“overdrive”说法里出现，不能当默认。

> **不确定度**：如果实际是 500 MHz，峰值 0.512 TOPS；如果是 600 MHz，0.614 TOPS；如果是 800 MHz，0.819 TOPS。**任何单点数字都必须带这个区间。**

---

## 4. Roofline 延迟模型（必答 4）

### 4.1 硬数据：模型到底有多大

| 模型 | layer | op | NN op | TP op | SH op | 有效命令字节 | pool (B) | SRAM (B) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 1st animal4class | 169 | 510 | 194 | 312 | 3 | **84,760** | 677,376 | 131,072 |
| 2nd human2class | 169 | 501 | 194 | 303 | 3 | **83,032** | 677,376 | 131,072 |
| 4th train | 168 | 489 | 190 | 295 | 3 | **80,984** | 815,488 | 131,072 |
| 3rd/5th/6th/7th | 169 | 501 | 194 | 303 | 3 | 83,032 | 677,376 | 131,072 |

- 命令字节 = NN `194×128` + TP `312×192` + SH `3×8`（1st）；不是整个模型 1.44 MB。
- 权重：123 个 coefficient 块合计 **1,041,728 B**（1st），约 1.04 MB。
- 模型文件：**1,441,792 B**（0x160000，UPD 槽位定长）。
- 输入：Y `320×256` + UV `320×128`，NV12；输出 `[N,1680]` uint8，N=7/8/9。
- 123 个 Conv 层，169 个图节点；典型 NanoDet/ShuffleNetV2 式轻量检测网。

> MACs 总量采用 S2 子代理的口径：**0.3–0.9 GMAC**（约 1 M 参数、320×256）。本节不重复逐层形状分析，只做 roofline；中位取 **0.6 GMAC**。

> 与 01-pipeline 的口径对齐：模型张量是 320×256，但 CE 适配框是 320×240（3:2 → 320×212）。**本模型按 320×256 计 MACs，是上限**；有效像素少 6–25%，实际 MACs 可能低同样比例。

### 4.2 计算受限还是带宽受限？

**机器平衡点**：

```
峰值吞吐 = 512 MAC/cycle × 800 MHz = 409.6 GMAC/s
DRAM 带宽 = 17.1 GB/s（32-bit 保守）～34.1 GB/s（64-bit）
机器平衡 = 409.6 / 17.1 = 24.0 MAC/B   （64-bit 时 12.0 MAC/B）
```

**模型算术强度**（中位情景）：

```
MACs = 0.6 GMAC
每次推理 DDR 流量 ≈ 权重 1.04 MB + pool 0.68 MB × 2–4 + I/O 0.14 MB
                  ≈ 3.2 MB（2.6–3.9 MB 区间）
算术强度 = 0.6e9 / 3.2e6 = 187.5 MAC/B
```

⇒ **187.5 MAC/B ≫ 24 MAC/B，计算受限约 7.8×**（64-bit 时约 15.6×）。

**逐项流量**：

| 项 | 每次推理 | 说明 |
|---|---:|---|
| 权重 | 1.04 MB | 1,041,728 B，必须从 DRAM/LCD 流一次（128 KiB SRAM 放不下全部） |
| pool | 0.68 MB × 2–4 | 张量池读写；最坏每层都换入换出 |
| 输入 NV12 | 0.12 MB | 320×256×1.5 |
| 输出 | 0.015 MB | 9×1680 |
| **合计** | **2.6–3.9 MB** | 中位取 3.2 MB |

**结论**：不是带宽受限。即使按最坏的“无复用” 20 MB/次，4.7 ms 下也只有 4.3 GB/s，仍低于 17 GB/s；正常复用下 0.7 GB/s。

### 4.3 单次推理延迟：三情景

> 口径：**NPU 段**（含 0.2–0.3 ms 的派发/中断/PPU 预处理开销），**不含** CE 缩放、AF 回调、镜头驱动。CE 缩放按 01-pipeline 至少一次全图重采样，量级 ◇ 0.5–2 ms，未计入。

| 情景 | 频率 | MAC/cycle | MACs | 利用率 | 峰值 | 计算时间 | 内存时间 | 开销 | **延迟** |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 保守 | 600 MHz | 512 | 0.90 G | 20% | 0.614 TOPS | 14.65 ms | 0.23 ms | 0.30 | **15.18 ms** |
| **中位** | **800 MHz** | **512** | **0.60 G** | **35%** | **0.819 TOPS** | **4.19 ms** | **0.19 ms** | **0.30** | **4.67 ms** |
| 乐观 | 1000 MHz | 512 | 0.30 G | 50% | 1.024 TOPS | 1.17 ms | 0.15 ms | 0.20 | **1.52 ms** |
| 敏感性 | 800 MHz | 768 | 0.60 G | 35% | 1.229 TOPS | 2.79 ms | 0.19 ms | 0.30 | **3.28 ms** |
| 公开类比 | 800 MHz | 512 | 0.60 G | 28.1% | 0.819 TOPS | 5.22 ms | 0.19 ms | 0.30 | **5.71 ms** |

“公开类比”行：用 Khadas VIM3 的 YOLOv5s 640 实测 **71.51 ms / 8.25 GMAC = 115 GMAC/s** 作为有效吞吐，反推 0.6 GMAC 的耗时；与中位 4.67 ms 同量级。

**延迟区间**：**1.5–15.2 ms**；中位 **4.7 ms**；若含 CE 缩放 0.5–2 ms，端到端 **2–17 ms**，中位 **5–7 ms**。

### 4.4 AF 30/60/120 fps 下的占空比

**先对齐 01-pipeline 的调度事实**：检测不是“每个 AF 帧同步跑一次”，而是**完成驱动的自时钟环**：5 深请求环 + 推理完成后提交下一帧。请求率高于推理率时，**帧被覆盖丢弃，不排队**。所以占空比应写成：

```
duty = min(100%, t_infer_ms × fps / 1000)
有效检测率 = min(fps, 1000 / t_infer_ms)
```

| 情景 | 延迟 | 30 fps | 60 fps | 120 fps | 120 fps 有效检测率 |
|---|---:|---:|---:|---:|---:|
| 保守 | 15.18 ms | **45.5%** | **91.1%** | **100%（饱和）** | **65.9 Hz** |
| 中位 | 4.67 ms | **14.0%** | **28.0%** | **56.1%** | 120 Hz（不饱和） |
| 乐观 | 1.52 ms | **4.6%** | **9.1%** | **18.3%** | 120 Hz |
| 敏感性 768 | 3.28 ms | 9.8% | 19.7% | 39.3% | 120 Hz |

**读法**：

- 中位情景下，30 fps 只占 NPU **14%**，60 fps 占 **28%**，120 fps 占 **56%**——**NPU 不是 60/120 fps 的瓶颈**。
- 保守情景下，60 fps 已占 **91%**，120 fps 直接饱和（只能做到 ~66 Hz 检测）；这时“120 fps 每帧都检测”不成立，但相机本来也不需要每帧都检测。
- 乐观情景下，NPU 大量空闲。
- 如果相机把检测抽到 30 Hz（很可能），占空比再按 30/实际检测率比例下降。

> 这一节和 01-pipeline 的结论一致：**AF 帧率只决定请求产生速率，不决定检测速率；请求超过 5 深环后被覆盖。** 所以“120 fps 下 NPU 占空比 179%”是错误写法——上限是 100%，超出部分变成丢帧。

### 4.5 DDR 带宽需求

**瞬时**（推理期间）：

| 情景 | 流量/次 | 延迟 | **瞬时带宽** | 30 fps 平均 | 60 fps 平均 | 120 fps 平均 |
|---|---:|---:|---:|---:|---:|---:|
| 保守 | 3.9 MB | 15.18 ms | **0.257 GB/s** | 0.117 GB/s | 0.234 GB/s | 0.468 GB/s |
| 中位 | 3.2 MB | 4.67 ms | **0.685 GB/s** | 0.096 GB/s | 0.192 GB/s | 0.384 GB/s |
| 乐观 | 2.6 MB | 1.52 ms | **1.706 GB/s** | 0.078 GB/s | 0.156 GB/s | 0.312 GB/s |

**最坏情况**（无激活复用，按 20 MB/次）：中位 4.3 GB/s，仍低于 17 GB/s。

**结论**：NPU 的 DDR 需求是 **0.1–1.7 GB/s** 量级，相对 17–34 GB/s 的总带宽只占 **1–10%**；即使按最坏 4.3 GB/s，也只占 25%。**NPU 不会和 ISP/编码抢到影响画质的程度。**

---

## 5. 对照实测 / 公开同类（必答 5）

### 5.1 公开实测表

> 说明：**没有找到“NanoDet 320×256 在 VeriSilicon VIP 上”的公开精确实测**。下表是同一 IP 家族、相近模型规模/分辨率的公开数据，用来给 S5M2X 的建模提供锚点。

| 平台 | NPU | 模型 | 输入 | 实测延迟 | 有效 GMAC/s | 来源 | 类型 |
|---|---|---|---:|---:|---:|---|---|
| Khadas VIM3 / Amlogic A311D（5 TOPS） | VIPNano-QI | YOLOv5s uint8 | 640×640 | **71.51 ms** | 115 | [Tengine/TIM-VX 实测](http://zihanachai.com/post/tengine-zhi-chi-npu-mo-xing-bu-shu-yolov5s/) | 第三方实测 |
| Amlogic A311D | VIPNano-QI | MobileNetV2 uint8 | 224×224 | **6.9 ms** | 43.5 | [Mesa Teflon 文档](https://docs.mesa3d.org/teflon.html) | 第三方实测 |
| NXP i.MX 8M Plus（2.3 TOPS） | VIP8000Nano | MobileNetV2 uint8 | 224×224 | **21 ms** | 14.3 | 同上 | 第三方实测 |
| Allwinner A733 | VIP9000 | MobileNetV2 | 224×224 | **2.0 ms**（run） | 150 | [Radxa 文档](https://docs.radxa.com/en/cubie/a5e/app-dev/npu-dev/model-zoo/mobilenetv2) | 厂商实测 |
| Allwinner T527 | VIP9000 | MobileNetV2 | 224×224 | **3.1 ms**（run） | 96.8 | 同上 | 厂商实测 |
| Atlas 200 DK（非 VIP，参照） | Ascend | NanoDet-s | 320×320 | **8.0 ms** | 45 | [公开 benchmark 转载](https://blog.csdn.net/billyhhzh/article/details/121166081) | 第三方实测 |

### 5.2 怎么读这张表

1. **VIP 的“有效 GMAC/s”远低于标称 TOPS**：A311D 标称 5 TOPS（=2500 GMAC/s），YOLOv5s 只有 115 GMAC/s（≈4.6% 利用率）；MobileNetV2 只有 43.5 GMAC/s（≈1.7%）。小模型被启动/调度/内存开销主导。
2. **大模型更能吃到算力**：YOLOv5s 640 的 115 GMAC/s 是最有参考价值的“有效吞吐”；S5M2X 的 0.6 GMAC 按这个效率是 **5.2 ms**，与中位 4.7 ms 同量级。
3. **MobileNetV2 224 的 2–21 ms 不适合直接外推**：模型太小，时间主要花在固定开销上；A733/T527 的 2–3 ms 说明新一代 VIP + 更好的 runtime 可以把小模型压到 2 ms 级，但 S5M2X 是 2021–2022 年的 VIPNano-DI + VIP Lite，不能按 2024 的 VIP9000 算。
4. **没有“320×256 NanoDet”精确实测**：S5M2X 的 1st 模型是 4 类动物、123 Conv、1.04 MB 权重；公开 NanoDet 是 80 类 COCO、输入 320×320。两者不是同一个模型，不能把 8 ms/10.23 ms 直接当 S5M2X 的实测。

### 5.3 对标结论

| 对象 | 延迟量级 | 依据 |
|---|---:|---|
| S5M2X NPU 段（中位） | **4.7 ms** | 0.6 GMAC / 35% × 0.819 TOPS |
| S5M2X NPU 段（公开类比） | **5.7 ms** | 115 GMAC/s 有效吞吐 |
| S5M2X 端到端（含 CE） | **5–7 ms** | +0.5–2 ms CE 缩放 |
| 公开 VIP 小模型 | 2–21 ms | MobileNetV2 表 |
| 公开 VIP 中模型 | 71.5 ms | YOLOv5s 640 |

⇒ S5M2X 的 4.7–5.7 ms 落在“公开 VIP 小模型”和“中模型”之间，**量级自洽**；但不能说“实测 4.7 ms”——这是建模值（◇）。

---

## 6. DDR 与总线（必答 6）

### 6.1 从 loader / U-Boot / DTB / NoC 能读到什么

| 来源 | 能读到 | 读不到 | 等级 |
|---|---|---|---|
| DTB `memory@4,03700000` | Linux RAM 窗口 `0x4_0370_0000 + 0xA000000`（160 MiB）；DRAM 基址 `0x4_0000_0000` | DDR 类型、位宽、频率、rank | ◆ |
| U-Boot | `CONFIG_SYS_TEXT_BASE=0x4_00180000`、`kernel_addr_r=0x4_8000_0000` 等 EVB 默认值；**不做 DDR 初始化** | DDR 参数 | ◆ 136 |
| loader1 | DDR PHY training 表：2 个 channel（PHY base + `0x800000`）、3 个 phase、1215 个 retention CSR；`MUX/STATUS/ACK/MAIL` 邮箱 | 频率、位宽、容量、rank 的**人类可读字段** | ◆ 训练脚本 / ○ 参数语义 |
| NoC | 3 个 BAR：`0x14c0a000` / `0x14c0d000` / `0x14c0e000`；每 master 一个 32-bit 寄存器，低 4 bit ARBA、高 4 bit AWBA | 带宽配额、CNN 专用 bank | ◆ |
| 拆机 | **2×4 GB LPDDR4X-4266 = 8 GiB 物理** | 位宽/rank 拓扑（236-k 未闭环） | ◆ 容量 / ◇ 位宽 |

**结论**：

- **DDR 类型/频率/位宽在固件里读不到**（236-d 也明确写“dts 和 bootloader 都没有”）。
- 4 GiB 是固件窗口，不是物理容量；8 GiB 是拆机事实。
- 位宽 64-bit 是推定：2 个 package × 32-bit；若实际 2×16-bit，带宽减半到 17.1 GB/s。
- 频率 4266 MT/s 来自拆机颗粒型号，不是 DRAM 控制器寄存器。

### 6.2 NoC：只有优先级，没有“带宽分配”

`drivers/bus/milbeaut_noc.c`：

```c
#define ARBA_BIT_SHIFT 16
#define BA_BIT_MASK    GENMASK(3, 0)
...
writel(param->awba << 16 | param->arba, ioaddr);
```

⇒ 每个 master 只有 **4-bit 读优先级 + 4-bit 写优先级**（0–15），**没有带宽百分比/配额**。所谓“NoC 带宽分配”在本 SoC 上不成立；能配的只是仲裁优先级。

Bank 表（17 项）里与 AI/图像相关的只有：

| Bank | 区域 | 含义 |
|---|---|---|
| `E_NOC_BANK_DSP_AHBM` | AREA_02 | DSP AHB master |
| `E_NOC_BANK_DSP_XM6_AXIMP0/1` | AREA_02 | XM6 AXI master ports |
| `E_NOC_BANK_DSP_XM6_AXIMD0/1` | AREA_02 | XM6 AXI data ports |
| `E_NOC_BANK_ISP_GPU_2D_GPU2D` | AREA_12 | **ISP/GPU2D 共用 bank** |

**关键负结果**：

- **NoC 表里没有 CNN/VIP 条目**。VIP 的流量要么走 `aclk_cnn` 直接进 AXI/NoC，要么复用 XM6 的 AXIM bank；静态没有独立“CNN bank”（◇）。
- GPU2D 与 ISP 在同一个 `ISP_GPU_2D_GPU2D` bank 里，UI 刷新会和 ISP 抢优先级；这也是为什么 UI 重绘时可能影响实时取景的带宽（◇）。
- Linux 的 NoC 节点 `status="disabled"`，运行期优先级由 RTOS 设置；具体值未读（○）。

### 6.3 NPU 与 ISP/编码争带宽的量级

| 流量 | 量级 | 依据 |
|---|---:|---|
| NPU 瞬时 | **0.26–1.71 GB/s** | §4.5 |
| NPU 最坏（无复用） | **4.3 GB/s** | 20 MB/4.67 ms |
| 图像后端（编码/取景） | **1.33 GB/s** | 10.6 Gbps |
| ISP/编码工作缓冲 | **3–5 GB/s** | 236-h 估算（◇） |
| DRAM 总带宽 | **17.1–34.1 GB/s** | 4266 MT/s × 32/64-bit |

⇒ NPU 正常只占 **1–10%**，最坏 **~25%**；**不是瓶颈**。真正会争带宽的是 ISP/编码自身（236-h 的“10.6 Gbps 墙”），NPU 只是轻量旁路。

---

## 7. 竞品算力（必答 7）

### 7.1 三家官方说法（只列官方能查到的）

| 品牌/机型 | 引擎 | 年份 | 官方说法 | 官方 TOPS | 专用 AI 单元 | 主体识别 | 来源 |
|---|---|---|---:|---|---|---|---|
| Sony α7R V | BIONZ XR + **专用 AI 处理单元** | 2022 | BIONZ XR + 独立 AI 单元；官方强调主体识别/人姿态估计 | **未公布** | **是**（独立单元） | 人/动物/鸟/昆虫/汽车/火车/飞机；人姿态估计；眼/头/身 | [Sony 官方](https://www.sony.com/za/interchangeable-lens-cameras/products/ilce-7rm5/feature1) |
| Sony α6700 | BIONZ XR + AI 单元 | 2023 | BIONZ XR “up to 8×”；AI 单元增强主体识别 | **未公布** | 是 | 人/动物/鸟/昆虫/汽车/火车/飞机 | [Sony 官方](https://www.sony.com.sg/interchangeable-lens-cameras/products/ilce-6700) |
| Nikon Z 9 | EXPEED 7 | 2021 | “approximately 10× faster than Z 7II” | **未公布** | 未公布独立单元（官方描述为 EXPEED 7 + 深度学习） | 9 类：人/狗/猫/鸟/汽车/摩托/自行车/飞机/火车 | [Nikon 官方新闻稿](https://www.nikonusa.com/press-room/z-9-wwa)；[Nikon FAQ](https://nij.nikon.com/support/faq/products/article?articleNo=000046095) |
| Canon EOS R5 | DIGIC X | 2020 | 深度学习 AF；官方未提独立加速器 | **未公布** | 未公布独立单元（DIGIC X 内深度学习） | 人/动物/车辆（后期固件加车辆） | [Canon 官方](https://www.canon.co.uk/cameras/eos-r5/) |
| Canon EOS R1 / R5 Mark II | DIGIC X + **DIGIC Accelerator** | 2024 | 新 “Accelerated Capture” 平台；Accelerator 做深度学习 AF/AE 分析 | **未公布** | **是**（独立加速器） | 人（脸/上半身）；Action Priority；动物/车辆检测（产品页） | [Canon 官方新闻稿](https://www.canon.co.uk/press-centre/press-releases/2024/07/canon-launches-flagship-eos-r1-and-advanced-eos-r5-mark-ii-mirrorless-cameras/)；[R5 II 产品页](https://www.canon.co.uk/cameras/eos-r5-mark-ii/) |
| Panasonic DC-S5M2X | VIPNano-DI + CEVA-XM6 | 2023 | 无官方 TOPS；官方只讲识别 AF/主体检测 | **未公布** | 是（VIP） | 人（眼/脸/身/头）、动物、火车（本地 7 模型）；菜单还列汽车/摩托/火车/飞机 | [Panasonic 说明书](https://eww.pavc.panasonic.co.jp/dscoi/DC-S5M2X/html/DC-S5M2X_DVQP2992_eng/0041.html)；[Panasonic 规格](https://panasonic.jp/dc/products/DC-S5M2XW/spec.html) |

### 7.2 官方数据 vs 媒体估算：必须分开

- **官方只给“倍率”和“架构名词”**：Sony 8×、Nikon 10×、Canon “Accelerated Capture”、Sony “dedicated AI processing unit”、Canon “DIGIC Accelerator”。这些**都不是 AI TOPS**：8×/10× 是整机图像处理/引擎速度的代际比较，不能换算成 NPU 算力。
- **三家都没有公布 TOPS**。本报告检索了官方新闻稿、产品页、FAQ，均无 TOPS 数字。
- **没有找到可信的媒体 TOPS 估算**。网上若出现“BIONZ XR = X TOPS”“EXPEED 7 = Y TOPS”“DIGIC X = Z TOPS”，均为论坛/自媒体猜测，**本报告不引用**。
- 媒体/论坛常把 EXPEED 说成“Milbeaut 定制”，但这不是官方确认；现代 EXPEED 7 是否 Milbeaut、哪一代，均 **○**。不要把它当事实写进结论。

| 品牌 | 官方给的最强数字 | 官方 TOPS | 可信媒体 TOPS | 本报告采用 |
|---|---|---|---|---|
| Sony | BIONZ XR “up to 8×”（A6700 页） | **未公布** | 未找到可信值 | 不采用任何 TOPS |
| Nikon | EXPEED 7 “approximately 10× faster than Z 7II” | **未公布** | 未找到可信值 | 不采用任何 TOPS |
| Canon | 无倍率；DIGIC Accelerator / Accelerated Capture | **未公布** | 未找到可信值 | 不采用任何 TOPS |
| Panasonic | 无倍率；只讲识别 AF | **未公布** | 未找到可信值 | 用本机建模 0.61–1.02 TOPS（◇） |

### 7.3 “主体识别”的算力代际差

| 代际 | 代表 | AI 硬件形态 | 主体识别能力 | 相对 S5M2X |
|---|---|---|---|---|
| 2020 | Canon EOS R5（DIGIC X） | 主 SoC 内深度学习 | 人/动物/车辆；脸/眼 | 同代，无独立 AI 单元 |
| 2021 | Nikon Z 9（EXPEED 7） | 主 SoC 内，10× 引擎 | 9 类主体；深学习 AF | 算法/主体类型领先一代 |
| 2022 | Sony α7R V（BIONZ XR + AI 单元） | **独立 AI 单元** | 7 类主体 + 人姿态估计 + 眼/头/身 | 架构领先一代；算力未知 |
| 2023 | **Panasonic S5M2X（VIPNano-DI + XM6）** | **独立 VIP NPU（0.6–1.0 TOPS 主口径）+ XM6** | 人/动物/火车；320×256、7 个小模型、≤40 框 | 本代 |
| 2024 | Canon R1/R5II（DIGIC X + Accelerator） | **独立加速器** | 人/动物/车辆 + Action Priority + 人脸注册 | 架构再领先一代 |

**结论**：

1. **架构上**，S5M2X 和 Sony/Canon 一样走“独立 AI 单元 + 主 ISP”路线；Nikon 则把 AI 集成在主引擎里。所以 S5M2X 不是“没有 AI 硬件”，而是**AI 硬件很小**。
2. **算力上**，S5M2X 的 0.6–1.0 TOPS 是“always-on 小检测器”级别；Sony/Canon 的独立 AI 单元没有公开 TOPS，不能量化比较，但它们的模型输入/主体类型/姿态估计明显更重。
3. **代际差**主要不在 TOPS，而在：
   - 输入分辨率：S5M2X 320×256；Sony/Canon 用更高分辨率做姿态/人脸；
   - 主体类型：S5M2X 本地 7 个模型覆盖人/动物/火车；Sony 7 类、Nikon 9 类；
   - 模型任务：S5M2X 只做“框 + 类别 + 置信度”，没有姿态/关键点/人脸识别；
   - 后处理：S5M2X 输出 40 框给 AF 选主体；Sony/Canon 的 AI 单元参与 AF/AE 检测（具体分工未公开）。
4. **不要写“S5M2X 的 NPU 比 BIONZ XR 强/弱 X 倍”**：没有可比的公开 TOPS，也没有同模型实测。能写的只有“量级更低、任务更窄”。

---

## 8. 本地可测的：实测 vs 建模 vs 未知（必答 8）

| 项 | 实测/直读（◆） | 建模（◇） | 未知（○） |
|---|---|---|---|
| 模型 op 数 | **510**（1st）；501（2nd/3rd/5th/6th/7th）；489（4th） | — | — |
| 命令字节数 | **84,760 B**（1st 有效）；83,032 B（2nd）；80,984 B（4th） | — | 运行时实际执行的 op 数（可能有跳过） |
| pool 占用 | **677,376 B**（1st/2nd/3rd/5th/6th/7th）；815,488 B（4th） | — | 运行时实际峰值 pool |
| SRAM 占用 | **131,072 B**（128 KiB） | — | 实际 bank 分配/复用 |
| 权重 | **1,041,728 B**（1st，123 个 coefficient 块） | — | 压缩编码的精确展开 |
| 模型文件 | **1,441,792 B**（0x160000） | — | — |
| CCU 门控默认值 | **cnnclk STOP / aclk_cnn STOP / hclk_dsp RUN**（CLKSTOP11 T1#2=0x0F2AAAAF） | — | RTOS 运行期实际门控序列 |
| cnnclk 可选父 | **800 / 500 MHz**（PLL01_3/2、PLL09/4） | **实际 600/800/1000** | 运行期 `0xD15200C` 的值 |
| 峰值算力 | — | **0.614 / 0.819 / 1.024 TOPS** @600/800/1000 | 物理阵列是否 512 MAC/cycle |
| 单次 NPU 延迟 | — | **1.5–15.2 ms，中位 4.7 ms** | 真机 perf 计数 |
| AF 占空比 | — | **14/28/56%** @30/60/120 fps（中位） | 实际检测 Hz（01-pipeline U8） |
| DDR 带宽需求 | — | **0.26–1.71 GB/s** | 真机 DDR 计数器 |
| NPU 启动初始化耗时 | **启动日志里没有**（无 VIP/VIP Lite/vipcore/nbg 打印） | 首次网络创建 ~3–8 ms（按 Radxa 6.2 ms/3.6 MB 类比） | 真实 lazy init 时间 |
| 实际 MACs | — | **0.3–0.9 GMAC**（S2 口径） | 逐层形状/稀疏性 |
| DDR 类型/位宽/频率 | 拆机 **2×4 GB LPDDR4X-4266** | **64-bit / 34.1 GB/s** | DRAM 控制器寄存器 |
| NoC CNN bank | **NoC 表里没有 CNN 条目** | 复用 XM6 AXIM bank | RTOS 实际 ARBA/AWBA 值 |
| 竞品 TOPS | **官方均未公布** | — | 任何具体 TOPS |
| GP2 同 die | **同 M20V 家族** | — | **同一 die（○）** |

**“启动日志里 NPU 初始化耗时”专项**：

- 扫描 `work` 下全部 `*.log`，`VIP Lite` / `vipcore` / `nbg request` 只在 `work/evolution/evo6.log` 里作为**二进制字符串 diff** 出现，不是启动打印。
- loader1/UART 启动日志里没有 NPU 初始化段落；`compress_pr` 的 `IAN_ObjectDetector_Initialize`、7 模型循环都是**首次检测时 lazy 调用**（01-pipeline §1.3）。
- 因此“启动日志里的 NPU 初始化耗时”**不存在**；能给的只有“首次网络创建/准备”的公开类比：Radxa A733 VIP Lite 创建 6.2 ms + 准备 1.5 ms（3.6 MB 模型），S5M2X 1.44 MB 模型按比例 ~3–8 ms（◇），但这不是启动时间。

---

## 9. 不确定度与未决

| # | 不确定项 | 当前取值 | 影响 | 怎么验证 |
|---|---|---|---|---|
| U1 | **MAC/cycle 是 512 还是 768** | 512（工具链 8×64） | 峰值 ±50% | 运行期读 VIP 寄存器/性能计数器；或拿 VIPNano-DI  datasheet（NDA） |
| U2 | **实际 cnnclk** | 600/800/1000 三档 | 峰值 ±25% | 真机只读 `0xD15200C`/`0xD1520C8`；或 RTOS trace |
| U3 | **MACs 总量** | 0.3–0.9 GMAC，中位 0.6 | 延迟 ±50% | S2 的逐层形状；或 NBG NN/TP 命令解码 |
| U4 | **延迟没有真机实测** | 1.5–15.2 ms | 中位 4.7 ms 是建模 | 真机 perf / 在 `0xBD29C0` 前后打时间戳（模拟器/真机） |
| U5 | **DDR 位宽/频率** | 64-bit / 4266 MT/s | 带宽 17.1 vs 34.1 | 读 DRAM 控制器寄存器 / 颗粒丝印 |
| U6 | **NoC CNN bank 映射** | 复用 XM6 AXIM（◇） | 争带宽优先级 | 读 NoC ARBA/AWBA；或 RTOS 代码 |
| U7 | **竞品 TOPS** | 全部 unknown | 无法量化代际差 | 官方不公布，只能定性 |
| U8 | **SC2006B 与 GP2 同 die** | 同家族 ◆ / 同 die ○ | SoC 规格外推的可信度 | die shot / 封装丝印 / eFuse 配置 |
| U9 | **NPU 启动初始化耗时** | 无日志 | 不影响推理延迟 | 真机 UART + 首次检测时间戳 |
| U10 | **320×240 vs 320×256** | 模型 320×256；CE 框 320×240 | MACs 上限高 6–25% | 01-pipeline U2：抓 AI 输入 buffer 看 240–256 行 |
| U11 | **7 个模型与菜单主体类型的对应** | 人/动物/火车 + ABeye | 影响“主体识别能力”表述 | 逐个切菜单 + dump 模型选择 |
| U12 | **官方 8×/10× 的真实含义** | 整机处理速度，不是 AI TOPS | 不能换算 TOPS | 官方白皮书/采访；目前无 |

---

## 附录 A · 关键寄存器/地址速查

| 地址/字段 | 含义 | 等级 |
|---|---|---|
| `0xD152000` | CCU base（窗口 0x3000） | ◆ |
| `0xD152004[11:8]` | `MUX_CNNCLK`（800/500 二选一） | ◆ |
| `0xD15200C[7:4]` | `HANU_CNNCLK`（/1../8，8 选 1） | ◆ |
| `0xD1520C8` bit24 | `cnnclk` gate（1=STOP） | ◆ |
| `0xD1520C8` bit26 | `aclk_cnn` gate（1=STOP） | ◆ |
| `0xD1520C8` bit6 | `hclk_dsp` gate（1=STOP） | ◆ |
| `0xD1520C8` bit0/bit2 | `dspclk0`/`dspclk1` gate | ◆ |
| `0xD1520C8` T1#2 | `0x0F2AAAAF`（loader1 冷启动终值） | ◆ |
| `0x1D000000` | `cnn_peri` / `xm6_peri` 共用外设窗口 | ◆ |
| `0x1D04042C` | `cnn_peri` 单寄存器 | ◆ |
| IRQ 95 | `cnn_drv` GIC SPI | ◆ |
| PD27 | “CNN” 电源域 | ◆ |
| `0x16E00000` | GPU2D VG base（size 0x1000，IRQ 151） | ◆ |
| `0x14C0A000 / 0x14C0D000 / 0x14C0E000` | NoC BAR02/11/12（各 0x80） | ◆ |
| `0x4_0370_0000` | Linux RAM 窗口起点（160 MiB） | ◆ |
| `0x4_0000_0000` | DRAM 基址（4 GiB 窗口） | ◆ |

## 附录 B · 复现命令

```powershell
# 1) 解析 7 个 VPMN，生成/复核层、op、段表、pool
.venv/Scripts/python.exe work/vpmn/vpmn_full.py

# 2) 统计 op 类型与命令字节（本报告用的口径）
.venv/Scripts/python.exe -c "
import json,struct,collections
d=json.load(open(r'work/vpmn/vpmn_summary.json',encoding='utf-8'))
for k,v in d.items():
    p=v['file']; s=v['sections']; off=s['operation_table']['offset']; size=s['operation_table']['size']
    data=open(p,'rb').read()[off:off+size]; c=collections.Counter()
    for i in range(size//28):
        c[struct.unpack_from('<I',data,i*28)[0]]+=1
    nn=c.get(2,0); tp=c.get(3,0); sh=c.get(1,0)
    print(k, dict(c), 'cmd_valid=', nn*128+tp*192+sh*8)
"

# 3) 时钟树（源码）
Select-String -Path "work/oss/panasonic/linux-4.19.124/drivers/clk/clk-milbeaut.c" `
  -Pattern "PLL01_3|PLL09|M20V_MUX_CNNCLK|M20V_CNNCLK_HANU|cnnclk|aclk_cnn"

# 4) loader1 门控终值
.venv/Scripts/python.exe -c "
import csv
for r in csv.reader(open(r'work/audit/dup_reg.csv',encoding='utf-8',errors='replace')):
    if r and r[0].startswith('CLKSTOP11'): print(r)
"

# 5) 模型/工具链配置
Get-Content "work\acuity\deliverable\VIPNANODI_PID0X84"
Get-Content "work/acuity/deliverable/viv_vipnanodi_pid0x84.config"

# 6) DTS / DTB
Select-String -Path "work/unpacked/dtb/devicetree.dts" -Pattern "cnn_drv|clk@d152000|memory@4"
```

## 附录 C · 来源清单

### 官方 / 厂商

1. Sony α7R V AI-driven performance（专用 AI 单元、姿态估计、7 类主体）：  
   https://www.sony.com/za/interchangeable-lens-cameras/products/ilce-7rm5/feature1
2. Sony α6700（BIONZ XR 8×、AI 单元）：  
   https://www.sony.com.sg/interchangeable-lens-cameras/products/ilce-6700
3. Nikon Z 9 官方新闻稿（EXPEED 7 约 10×）：  
   https://www.nikonusa.com/press-room/z-9-wwa
4. Nikon FAQ（9 类主体）：  
   https://nij.nikon.com/support/faq/products/article?articleNo=000046095
5. Canon EOS R1 / R5 Mark II 官方新闻稿（DIGIC Accelerator + DIGIC X）：  
   https://www.canon.co.uk/press-centre/press-releases/2024/07/canon-launches-flagship-eos-r1-and-advanced-eos-r5-mark-ii-mirrorless-cameras/
6. Canon EOS R5 官方页（DIGIC X、深度学习 AF）：  
   https://www.canon.co.uk/cameras/eos-r5/
7. Panasonic S5M2X 英文说明书（人/动物检测）：  
   https://eww.pavc.panasonic.co.jp/dscoi/DC-S5M2X/html/DC-S5M2X_DVQP2992_eng/0041.html
8. Panasonic S5M2X 日文规格（菜单主体类型）：  
   https://panasonic.jp/dc/products/DC-S5M2XW/spec.html
9. NXP AN13854（VIP8000Nano 1152 MAC/cycle、2.3 TOPS）：  
   https://www.nxp.com.cn/docs/en/application-note/AN13854.pdf
10. Radxa Acuity 文档（VIP9000PICO_PID0XEE 等目标）：  
    https://docs.radxa.com/en/cubie/a5e/app-dev/npu-dev/cubie-acuity-sdk

### 第三方逆向 / 实测

11. HYPOXIC GP2 Research（CPU 800/1000、LPDDR、12FFC、CEVA-XM6）：  
    https://gethypoxic.com/blogs/technical/socionext-gopro-gp2-research
12. HYPOXIC HERO10 Teardown（GP2=M20V Karine、Takumi GV380、2 GB）：  
    https://gethypoxic.com/blogs/technical/gopro-hero10-teardown
13. HYPOXIC GP3 Architecture（**GP2 无 VIP、GP3 加 VIPLite 8-core**；VIPLite 720 MHz）：  
    https://gethypoxic.com/blogs/technical/gopro-mission-1-gp3-image-pipeline
14. TechInsights GP2 12FFC floorplan（付费）：  
    https://www.techinsights.com/products/dfr-2202-803
15. VeriSilicon 仿真器配置表 `gc_vsim_configs.h`（VIPNANODI_PID0X84 条目）：  
    https://atomgit.com/openharmony/device_board_unionman/blob/192036a383f97e4d030ef52967584fdbdeb3a41c/unionpi_tiger/kernel/drivers/npu/kernel/inc/gc_vsim_configs.h
16. GH7 unlocker（同 target 0x84、128 KiB SRAM、320×256、[7,1680]）：  
    https://github.com/kajeagentspi/gh7-unlocker
17. Khronos 2017 VeriSilicon 幻灯片（VIP Nano-D 768 MAC/cycle）：  
    https://www.khronos.org/assets/uploads/developers/library/2017-embedded-vision-summit/13_VeriSilicon-Vision-Processor-Highlight_May17.pdf
18. Mesa Teflon 文档（A311D/i.MX8MP MobileNetV2 实测）：  
    https://docs.mesa3d.org/teflon.html
19. Tengine/TIM-VX YOLOv5s 640 实测 71.51 ms：  
    http://zihanachai.com/post/tengine-zhi-chi-npu-mo-xing-bu-shu-yolov5s/
20. Radxa A733/T527 MobileNetV2 实测（2.0/3.1 ms）：  
    https://docs.radxa.com/en/cubie/a5e/app-dev/npu-dev/model-zoo/mobilenetv2

### 本地（只读）

21. `work/oss/panasonic/linux-4.19.124/drivers/clk/clk-milbeaut.c`
22. `work/unpacked/dtb/devicetree.dts`
23. `analysis\167-VPMN格式逆向.md`
24. `analysis\171-老版Acuity工具链追查.md`
25. `analysis\209-NPU-GPU与负载分析.md`
26. `analysis\236-d-CPU与内存分配.md`
27. `analysis\236-h-性能分析与压榨空间.md`
28. `analysis\236-k-另外4GiB去向调查方案.md`
29. `analysis/443-data/08b-clock/rows.csv`、`section_r3.md`
30. `analysis\AI识别全景\sections\01-pipeline.md`、`06-feasibility.md`
31. `work/gpu_npu/REPORT.md`

---

*03 节完。所有本地数字可由附录 B 复现；所有公开数字带 URL。没有改固件/相机，没有上传。*
