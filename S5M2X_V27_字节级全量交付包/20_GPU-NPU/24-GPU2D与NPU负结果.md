# 24 · GPU2D / NPU 静态定位（section）

> 只读静态分析。未启动/连接 QEMU 或模拟器，未上机，未改任何固件/相机。
> 对象：`work/compress_pr_app.bin`（36,160,000 B，V2.7 明文，VA 0x1_1CA36000）、`work/unpacked/dtb/devicetree.dts`、`work/unpacked/rtos/*`、`linux-4.19.124` GPL 源码（`work/oss/...`）。
> 证据等级：◆ 字节/指令直证或源码直证｜◇ 推断｜○ 未验证。
> 复现细节见 `work/gpu_npu/REPORT.md`；逐项行见 `gpu_npu.csv`。

---

## 0. 一句话结论

1. **GPU2D 的 MMIO 基址 = `0x16E00000`，窗口 `0x1000`，IRQ 151（0x97）**。这是 galcore 在本机配置里的 **VG（OpenVG）寄存器窗口**（`registerMemBaseVG/registerMemSizeVG/irqLineVG`），2D 基址字段为 0（不单独使用）。◆
2. **驱动 = Vivante galcore 6.2.4.180378 + OpenVG 1.1 + EGL，无 3D/GLES**；`compress_pr` 里 46 个 `vg*` API。◆
3. **2D 的 blit/fill/scale/rotate 不是一组固定 MMIO 功能寄存器**；它们编码在 **command buffer** 里，由 `+0x654`（FE_COMMAND_ADDRESS）+ `+0x658`（FE_COMMAND_CONTROL，`0x10000 | size>>3`）提交。2D 前端解析器状态的字符串是 `PAR_2DRECT0/1_ST`、`PAR_2DDATA0/1_ST`。◆（机制）/◇（逐条 2D 命令字段未解）
4. **GPU2D 服务 UI/合成**：驱动栈是 OpenVG/EGL；219 的“拿掉 GPU”模拟器实验里 LCD 960×640/25 色真实 UI 变 800×600 纯黑（PSM 仍 bootup）。**未发现 GPU 参与 ISP/CE/RSZ/编码图像采集管线**的字符串或调用点。◆（UI）/◇（图像管线负结果）。
5. **NPU 负结果（规范表述）**：**未发现名为 `npu`/`neural`/`tensor` 的独立节点或字符串**；但存在 **VeriSilicon VIP**（DTB `cnn_drv`，IRQ 95，disabled）、`cnn_peri`（0x1d000000 窗口，disabled）、**VIP Lite** 运行时串、7 个 **VPMN** 模型，以及 CEVA-XM6 CDNN。即 **AI 加速器存在，但由 RTOS 独占，Linux DTB 全部关闭**；不能写“没有 NPU”。◆
6. **master_rows.csv 的 NPU 命中复核**：本版 master 有 7 行 `neural`（BASE-0077..0083，`hm_d_nw_1st..7th` = VPMN neural model），**是真实语义命中，不是 INPUT 子串**；独立 `NPU` 词 0 行。“npu 子串误命”只发生在 `INPUT` 这类词上（词边界扫描 0）。◆

---

## 1. GPU2D 块图

```
                 ┌──────────────────────────── RTOS core0-2 (T-Kernel) ────────────────────────────┐
                 │  compress_pr_app.bin (VA 0x1_1CA36000)                                      │
                 │                                                                              │
                 │  UI/菜单/OSD 绘制 ──► EGL ──► OpenVG 1.1 (46 vg* API)                         │
                 │                              │                                               │
                 │                              ▼                                               │
                 │                     Vivante galcore 6.2.4.180378 (kernel driver)             │
                 │                              │                                               │
                 │                     命令缓冲 (command buffer, GPU VA/PA)                     │
                 │                              │                                               │
                 │        ┌─────────────────────┴─────────────────────┐                         │
                 │        │ 内核命令流提交                                 │                         │
                 │        │ 0xB23D30: 写 +0x14 (INTR_ENBL)                │                         │
                 │        │          写 +0x654 = cmd buffer addr           │                         │
                 │        │          写 +0x658 = 0x10000|(size>>3)        │                         │
                 │        │          (安全模式写 +0x3A4)                  │                         │
                 │        └─────────────────────┬─────────────────────┘                         │
                 └──────────────────────────────┼───────────────────────────────────────────────┘
                                                │ MMIO (base 0x16E00000, 0x1000)
                                                ▼
                 ┌──────────────────────── Vivante GC355 级 2D/VG 核 ─────────────────────────┐
                 │  HI 块: +0x000 时钟/复位  +0x004 idle  +0x018/1C/20/24 身份/特性         │
                 │  MC/MMU: +0x18C +0x388..0x3A8 (MMUv2)  +0x400..0x42C (页表/基址)        │
                 │  FE/2D: +0x654/0x658 命令提交; DE 2D 前端解析 PAR_2DRECT/PAR_2DDATA    │
                 │  VG: OpenVG 路径填充/描边/图像绘制 (vgDrawPath/vgDrawImage/vgRotate…)  │
                 └──────────────────────────────┬───────────────────────────────────────────────┘
                                                │ 写 framebuffer / OSD surface
                                                ▼
                 ┌──────────────── DISP / OSD / GFX 图层 + LCD 扫描输出 960×640 ──────────────┐
                 │  compress_pr 里 IM_DISP_Set_OSD_* / Set_OSD_Area_Addr / Set_OSD_Alpha 等   │
                 └──────────────────────────────────────────────────────────────────────────────┘
```

**要点：**

- GPU 只负责“把 UI 画进内存/图层”；**LCD 扫描输出和视频 OSD 叠加在 DISP 侧**。二者是两条不同的寄存器窗口（GPU 0x16E00000，DISP 0x16480000）。
- GPU 任务的 5 个 entry 全部在 galcore 代码区：`GPUS000 0xB31F80`、`GPUS001 0xB4D800`、`GPUU000 0xB2E510`、`GPUU001 0xB1BAE0`、`GPUU002 0xB0DAD0`（TID 505/508/506/507/509，pri 93/94，8 KiB 栈）。名串在 file 0x114BD28/0x114BD38。
- CCU 时钟：`gpu2dclk` 门控 `0xD1520BC bit0`（bit1 写使能），父时钟 `M20V_GPU2D_HANU`；`aclk_gpu2d bit6`、`hclk_gpu2d bit4`；选择器 `M20V_MUX_GPU2D` = `0xD152020 [27:21]`，`M20V_GPU2D_HANU` = `0xD152020 [14:0]`。门控 **bit=1 为停**（`CLK_GATE_SET_TO_DISABLE`）。

---

## 2. GPU2D 驱动路径（静态）

### 2.1 配置默认值 → 寄存器基址（◆ 指令级）

初始化函数 `file 0xB1E8C0`（galcore 构造/配置默认值）：

```
0xB1E930  adrp x2, page 0xB1E000
0xB1E934  ldr  q0, [x2, #0xbc0]      ; q0 = {0xFFFFFFFF, 0, 0xFFFFFFFF, 0xFFFFFFFF}
0xB1E938  stur q0, [x0, #0x3c]
0xB1E93C  mov  w2, #0x97
0xB1E940  str  w2, [x0, #0x4c]       ; cfg+0x4c = irqLineVG = 0x97
0xB1E944  adrp x2, page 0xB1E000
0xB1E948  ldr  q0, [x2, #0xbd0]      ; q0 = {0x80000000, 0, 0x16E00000, 0x800}
0xB1E94C  str  q0, [x0, #0xb0]       ; cfg+0xb8 = 0x16E00000 (VG base), +0xbc = 0x800
0xB1E950  mov  w2, #0x800
0xB1E970  str  w2, [x0, #0xc0]       ; cfg+0xc0 = 0x800 (2D size)
0xB1E974  mov  w2, #0x1000
0xB1E978  str  w2, [x0, #0xc4]       ; cfg+0xc4 = 0x1000 (VG size)
```

配置结构在 RTOS 内存 VA `0x1178B5CA0`（PA `0x4_178B5CA0`）。选项打印函数 `file 0xB1D3D0`/`0xB1E300` 把字段映射为：

| cfg 偏移 | 打印串（file） | 语义 |
|---|---|---|
| +0x44 | 0x217FD28 `irqLine` | 3D IRQ（默认 -1） |
| +0xb0 | 0x217FD48 `registerMemBase` | 3D base（默认 0x80000000） |
| +0xbc | 0x217FD70 `registerMemSize` | 3D size（0x800） |
| +0x48 | 0x217FD98 `irqLine2D` | 2D IRQ（默认 -1） |
| +0xb4 | 0x217FDB8 `registerMemBase2D` | **2D base（默认 0）** |
| +0xc0 | 0x217FDE0 `registerMemSize2D` | 2D size（0x800） |
| +0x4c | 0x217FE08 `irqLineVG` | **VG IRQ（0x97）** |
| +0xb8 | 0x217FE28 `registerMemBaseVG` | **VG base = 0x16E00000** |
| +0xc4 | 0x217FE50 `registerMemSizeVG` | **VG size = 0x1000** |

设备构造函数 `file 0xB1C360` 把 cfg+0xb8 写入“每 GPU 寄存器基址槽”（`w20 = [cfg+0x4c]`，`cmn w20,#1` 为 VG 存在判据），随后槽值被零扩展成指针存到 `[device + 0x110]`；读写 helper `file 0xB32540 / 0xB32600` 正是：

```
0xB32570  ldr  x1, [x20, #8]          ; device 数组
0xB32574  add  x1, x1, w19, uxtw #3   ; + idx*8
0xB32578  ldr  x0, [x1, #0x110]       ; register base (0x16E00000)
0xB3257C  ldr  w0, [x0, w21, uxtw]    ; MMIO read: base + offset
```

⇒ **0x16E00000 是 galcore 实际 deref 的 GPU 寄存器基址**（不是仅出现在总线表里的地址）。◆

### 2.2 命令提交（2D/VG 的“kick”点，◆）

`file 0xB23D30`（命令提交函数）：

```
0xB23D48  mov  w2, #0x14
0xB23D4C  ...                          ; 写 +0x14 (INTR_ENBL) = -1
0xB23D5C  mov  w3, w21                 ; w21 = 命令缓冲物理地址
0xB23D60  mov  w2, #0x654
0xB23D6C  bl   0xB32600                ; 写 +0x654 = FE_COMMAND_ADDRESS
0xB23D74  add  x20, x20, #7
0xB23D78  ubfx w20, w20, #3, #0x10      ; size/8
0xB23D7C  orr  w0, w20, #0x10000        ; ENABLE
0xB23D80  mov  w2, #0x210000
0xB23D88  ...
0xB23D9C  bl   0xB32D00                ; 事件/中断登记
0xB23DAC  cmp  w0, #1                   ; [hw+0x8c] == 1 -> 安全模式
0xB23DB8  mov  w2, #0x3a4               ; MMUv2_SEC_COMMAND_CONTROL
0xB23DF0  mov  w2, #0x658               ; 否则 FE_COMMAND_CONTROL
```

同形提交点：`0xB248F0/0xB24964`、`0xB2B4F0/0xB2B608`、`0xB2D92C`。命令控制字 = `0x10000 | (size>>3)`（`0x200000` 变体为附加标志 ◇）。

**2D 操作不在 MMIO 里逐项编程**：blit/fill/scale/rotate 由命令流里的 2D 命令描述（`FE_OPCODE_DRAW_2D = 0x04`，`cmdstream.xml.h:45`；DE 字段经 `LOAD_STATE` 写入），GPU 端由 2D 前端解析器执行（状态名 `PAR_2DRECT0_ST/PAR_2DRECT1_ST/PAR_2DDATA0_ST/PAR_2DDATA1_ST`，file 0x2181860–0x2181890）。◇（候选字段未逐条解）

### 2.3 其余关键寄存器（firmware helper 偏移，◆ 使用 / ◇ 语义）

| 偏移 | 名称（公共 Vivante GC 映射） | 固件证据 | 置信 |
|---|---|---|---|
| +0x000 | HI_CLOCK_CONTROL | helper 读写 offset 0 出现（30 写） | ◆用/◇义 |
| +0x004 | HI_IDLE_STATE | helper 读 9 处；dump 判定 FE/DE/VG idle | ◆ |
| +0x010/+0x014 | INTR_ACKNOWLEDGE / INTR_ENBL | 提交前写 +0x14=-1；dump 读 +0x10 | ◆ |
| +0x018/1C/20/24/34/74 | CHIP_IDENTITY/FEATURE/MODEL/REV/minor | dump/identity 读；0xB290DC 打印 ChipModel | ◆ |
| +0x18C | MMUv2_CONTROL | 0xB29FAC 读 | ◆ |
| +0x388/38C/390–3A8 | MMUv2 SEC/PTA/AHB | helper 偏移出现；0x3A4 安全命令控制 | ◆ |
| +0x400/404/408/40C/410 | MC MMU FE/TX/PE/PEZ/RA 页表 | 0xB29F0C–0xB29F6C 连续写；0xB2DA38 第二处 | ◆ |
| +0x418/41C/420/424/428 | MC MEMORY_BASE_ADDR RA/FE/TX/PEZ/PE | 0xB2A62C–0xB2A698 连续写 | ◆ |
| +0x42C | MC MEMORY_TIMING_CONTROL | helper 偏移 0x42C 出现 | ◇ |
| +0x448/450/460/464/468/470–478 | MC profile/config | 0xB26xxx 快照读；写 0x474/478/470 最多 | ◇ |
| +0x554/558/55C/564–574 | MC_START_COMPOSITION/FLAGS/L2/PROFILE_L2 | helper 偏移出现 | ◇ |
| +0x654/658 | FE_COMMAND_ADDRESS/CONTROL | 提交函数写（见 2.2） | ◆ |
| +0x660/664/668/66C | 命令状态/提交戳 | dump 0xB29368 循环读 0x660/664 等 500 次 | ◆用/◇义 |
| +0x7DC/7E4 | 未命名（疑似 power/clock） | 0xB2C350 写、0xB2C23C 读 | ◇ |

> **没有**“blit 寄存器 / fill 寄存器 / scale 寄存器 / rotate 寄存器”这种固定偏移；2D 操作都在命令流里。若后续要做寄存器级 2D 逆向，应解 `LOAD_STATE` 的 DE 字段（`state_2d`），而不是继续扫 MMIO 写点。

---

## 3. GPU2D 是否只服务 UI/合成

**结论：GPU2D 服务 UI/合成（◆）；未发现它参与图像采集管线（◇，负结果）。**

证据：

1. **驱动栈只有 OpenVG/EGL**：46 个 `vg*` API（含 `vgRotate`/`vgScale`/`vgDrawPath`/`vgDrawImage`）、EGL 层、galcore；**无 GLES/3D**（219 已全字节 0 命中 `glCreateProgram/glDrawArrays/glLinkProgram/GLES2`）。◆
2. **219 无 GPU 模拟器实验（◆ 实测，非本轮）**：拿掉 GPU 设备后 `PSM bootup done` 仍出现 1 次，但 LCD 从 960×640/25 色真实菜单变成 800×600 纯黑 —— GPU 是 **显示/UI 段**的一环，不在控制面启动关键路径。
3. **DISP/OSD 负责合成/扫描**：`compress_pr` 有 `IM_DISP_Set_OSD_Area_Addr/Set_OSD_Alpha/Set_OSD_Resize/Y2R`、`GFX1/GFX2/OSD1/OSD2` 图层、IPU blend；显示合成在 DISP/IPU，不在 GPU。◆
4. **负结果**：在 `compress_pr` 全 36.16 MB、DTB、RTOS 名表中，未发现 ISP/CE/RSZ/编码路径引用 GPU/OpenVG 的字符串或调用点；GPU 任务/驱动都集中在 0xB0D000–0xB4D800 图形栈区。◇（扫描范围见 REPORT.md；不做动态验证）

> 边界：不能据此断言“GPU 永远不会碰图像数据”；能断言的是 **现有固件的 GPU 代码栈/任务只承担 UI 绘制**，图像管线证据链全部指向 ISP/CE/DISP/编码器专用硬件。

---

## 4. NPU / AI 加速器扫描

### 4.1 扫描范围与方法

| 范围 | 方法 | 结果 |
|---|---|---|
| DTB `devicetree.dts`（1099 行） | 全文搜 `npu/neural/tensor/cnn/vip/ai` | **2 个 CNN 节点**（`cnn_drv`、`cnn_peri`），无 `npu` 命名 |
| app `compress_pr_app.bin`（36,160,000 B） | ASCII 串 + 词边界正则 `\b(npu|neural|tensor)\b` | **0 命中**；`input` 子串误命已排除 |
| app 关键词 | `VIP/vipcore/nbg/vip buffer/vip lite` | **7 条**（0x2184708–0x2184858） |
| app 关键词 | `human_detect` | **6 条**（0x1D622C8–0x1D62418） |
| CCU 时钟表（GPL `clk-milbeaut.c`） | `cnnclk/aclk_cnn/dspclk0/1/M20V_CNNCLK_HANU` | **命中**（见 4.3） |
| RTOS 名表 `rtos_descriptor_tables.csv`（999 行） | `gpu/hanu/npu/cnn` 不区分大小写 | **0 命中**（该表不含 TCB 全表） |
| master_rows.csv（7992 行） | `\bnpu\b/neural/tensor` | `neural` **7 行**（BASE-0077..0083，VPMN neural model）；`NPU` 0 行 |

### 4.2 DTB 命中/误命中

**命中（真实 NPU 类节点，全部 disabled）：**

- `cnn_drv`（行 605–611）：`compatible = "verisilicon,vip-device"`；`interrupts = <0x0 0x5f 0x4>` = **GIC IRQ 95**；`dma-ranges` 存在；**无 reg**；`status = "disabled"`。这是 **VeriSilicon VIP（Vivante Intelligence Processor）**，即相机 AI 主体检测用的 NPU；Linux 不 probe。
- `cnn_peri`（行 749–754，`dsp_32bus` 下）：`compatible = "socionext,dsp-peri-device"`；`is-xm6 = 0`（表示 CNN 不是 XM6）；`reg = <0x1d000000 0xcc 0x1d04042c 0x4>`；`status = "disabled"`。与 XM6 DSP 共用 0x1d000000 外设窗口。
- 相关（非 NPU 本体）：`xm6_peri`、`dsp_ipcu_0..3`、`xm6_ipcu_2/3` 全部 disabled —— Linux 侧 XM6/CNN 驱动框架被关。

**未命中（明确 0）：** `npu`、`neural`、`tensor`、`mali`、`powervr`、`adreno`、`ai_` 节点/字符串。

### 4.3 CCU 时钟表命中（◆ 源码级）

`linux-4.19.124/drivers/clk/clk-milbeaut.c`：

```c
{"cnnclk", M20V_CNNCLK_HANU, CLK_IGNORE_UNUSED, M20V_CLKSTOP(11), M20V_CNNCLK_ID, 24},
{"aclk_cnn", M20V_AXIDSPCLK, CLK_IGNORE_UNUSED, M20V_CLKSTOP(11), M20V_ACLK_CNN_ID, 26},
{"hclk_dsp", M20V_AHBDSPCLK, CLK_IGNORE_UNUSED, M20V_CLKSTOP(11), M20V_HCLK_DSP_ID, 6},
{"dspclk1", M20V_DSPCLK1_HANU, CLK_IGNORE_UNUSED, M20V_CLKSTOP(11), M20V_DSPCLK1_ID, 2},
{"dspclk0", M20V_DSPCLK0_HANU, CLK_IGNORE_UNUSED, M20V_CLKSTOP(11), M20V_DSPCLK0_ID, 0},
```

- `M20V_CLKSTOP(n) = (n-1)*4 + 0xA0` ⇒ CLKSTOP(11) = **0xC8**；CCU 基址 0xD152000 ⇒ **cnnclk 门控 = 0xD1520C8 bit24**（bit25 写使能），aclk_cnn bit26，hclk_dsp bit6，dspclk1 bit2，dspclk0 bit0。
- 选择器：`M20V_CNNCLK_HANU` = `M20V_CLKSEL(4)`(0xD15200C) `[18:4]`；`M20V_DSPCLK0/1_HANU` = 0xD15200C `[22:8]`/`[26:12]`。
- 门控极性：`CLK_GATE_SET_TO_DISABLE`，**bit=1 停**；bit=0 运行。loader1 交接时 GPU2D/CNN/DSP 均“停”（`443-data/02-hw`），后续由 RTOS 驱动按需打开（动态值 ○）。

### 4.4 app 字符串命中（◆）

```
0x21847C8  vipcore, no this state=%d in set power clk
0x21847F8  ### VIP Lite Version %d.%d.%d Patched 2022/10/11 ###
0x2184830  nbg request buffer dims:
0x2184858  , vip buffer dims:
0x1D622C8  human_detect_get_ian_ipu_out
0x1D622E8  human_detect_mid_vip_line
0x1D62308  human_detect_middle.c
0x1D623D8  human_detect_middle_api.c
0x1D623F8  human_detect_middle_isp.c
0x1D62418  human_detect_middle_nand.c
```

- **VIP Lite** = VeriSilicon 轻量 NPU 运行时；`nbg` = Network Binary Graph（VPMN 容器）。
- `human_detect_mid_vip_line` 把“主体检测”和“VIP”直接绑定；模型为 7 × `hm_d_nw_1st..7th`（各 1,441,792 B = 合计 10,092,544 B，VPMN/NBG v1.14，hw_target 0x84；见 209/167）。
- **独立 NPU 命名词 0**：没有 `npu` 设备节点、没有 `/dev/npu`、没有任务叫 NPU；AI 加速器由 RTOS 的 AF 主体检测闭环调用（`human_detect_middle` → IAN_ObjectDetector → VIP Lite → VPMN）。

### 4.5 master_rows / RTOS 名表复核

- `master_rows.csv`：`neural` 7 行（BASE-0077..0083）是 **VPMN neural model** 的真实描述，不是 `INPUT` 误命；`NPU` 独立词 0 行。任务卡里“master 的 NPU 命中是 INPUT 子串”**在本版 master 不成立**（可能是旧版扫描或把 app 串扫描的误命混入）。
- `rtos_descriptor_tables.csv`（999 行）无 gpu/hanu/npu/cnn 条目 —— 但该表是描述符（SEM/DTQ/TSK ID）表，不是全部 TCB；GPU 任务在 TCB/任务表（236-b/248）中，故这**不构成“没有 GPU/NPU 任务”的反证**。

### 4.6 NPU 规范结论（负结果措辞）

> **未发现独立命名的 NPU**（扫描范围：DTB 1099 行、compress_pr_app.bin 36,160,000 B 的 ASCII 字符串、CCU 时钟表、RTOS 描述符名表、master_rows.csv 7992 行；方法：词边界正则 `\b(npu|neural|tensor)\b` + 关键词 + 结构对照）。
> **但存在 AI 加速硬件路径**：VeriSilicon VIP（DTB `cnn_drv`，IRQ 95）+ `cnn_peri`（0x1d000000）+ VIP Lite 运行时 + 7 个 VPMN 模型 + CEVA-XM6 CDNN；这些在 Linux DTB 中全部 `disabled`，由 RTOS 侧 `human_detect_middle` 闭环使用。
> ⇒ 正确写法是“**没有名为 NPU 的独立节点/设备，但存在 RTOS 独占的 VeriSilicon VIP AI 加速器**”，不能写“没有 NPU”。

---

## 5. 置信度与未决

| 项 | 置信 | 说明 |
|---|---|---|
| GPU2D base 0x16E00000 / size 0x1000 / IRQ 0x97 | ◆ | 固件自身 galcore 配置默认值 + 选项打印字段映射 + device 构造 + 读写 helper 直证 |
| 2D/VG command 提交 0x654/0x658 | ◆ | 提交函数逐指令；字段语义与公共 Vivante 映射一致 |
| blit/fill/scale/rotate 在命令流而非 MMIO | ◆机制/◇字段 | 2D 解析器状态名 + FE_OPCODE_DRAW_2D；具体 DE 字段未逐条解 |
| GPU 服务 UI/合成 | ◆ | OpenVG/EGL 栈 + 219 无 GPU 实验 + DISP/OSD 合成 |
| GPU 不参与图像采集管线 | ◇ | 负结果（静态扫描范围有限，未动态验证） |
| 芯片型号 GC355 vs GC555 | ◇ | 静态不可分；需运行期读 base+0x20（219 §7.3） |
| NPU 独立命名 0 命中 | ◆ | 词边界扫描；DTB/串/CCU/名表/master 全覆盖 |
| VIP/CNN 存在且 Linux disabled | ◆ | DTB + 串 + VPMN + 209/167 |
| VIP 运行期是否常开/占空比 | ○ | 需 RTOS 打点或真机寄存器读，静态不可得 |

**未决：**
1. GC355 vs GC555：运行期读 `0x16E00020`（ChipModel）/`0x24`（Rev）/`0x1C`/`0x34`/`0x74`。只读方案：真机 root shell + devmem（报告 177/185 通道），或模拟器注入不同身份做“固件是否报 Feature database not found”的对照（零风险，不能证明真机）。
2. 2D 命令流里 blit/fill/scale/rotate 的具体 DE 字段：需解 `LOAD_STATE`/`DRAW_2D` 命令流（state_2d），本轮未展开。
3. `+0x7DC/+0x7E4` 语义未定（疑似 power/clock），需对照 galcore 6.2.4 源码。

---

## 6. 合规声明

- 全程只读静态：未启动/连接 QEMU/emulator，未上机，未改固件/相机/EEPROM，未上传任何内容。
- 本文件与 `gpu_npu.csv`、`work/gpu_npu/REPORT.md` 为本任务允许写出的三个产物；未改动 `master_rows.csv` 或其它既有文件。
- 未写入密钥、序列号、公网 IP、服务器凭据。
