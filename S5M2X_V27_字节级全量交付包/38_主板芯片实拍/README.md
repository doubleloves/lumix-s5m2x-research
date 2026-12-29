# 38 · S5M2X 主板主要芯片实拍辨识（2026-12-24）

> **触发证据**：用户提供 6 张 S5M2X 主板微距实拍（1773×2364 JPEG，见 [`evidence/`](evidence/)）。
> **性质**：丝印读数 + 公开数据手册/订货信息交叉核对。未上机、未改相机、未改固件。
> **证据等级**：型号级（实拍丝印 + 公开手册/订货信息能对上）标 ◆；板上用途/系统角色属推断标 ◇；认不出标 ○。
> **边界**：照片只能定型号，不能代替原理图/走线。下表“在 S5M2X 上”一列是结合板级布局、同机固件字符串与公开拆解作出的推断，**不是**量测结果。

## 0. 一览

| 照片 | 实拍丝印 | 判读型号 | 封装 | 功能 | 在 S5M2X 上（推断） | 等级 |
|---|---|---|---|---|---|---|
| `01_NXP_PCA9546A_546A.jpg` | `NXP / 546A / 0102 / TXD339-` | **NXP PCA9546ABS** | HVQFN16（4×4 mm） | 4 通道 I²C 总线开关（带复位） | I²C 总线分流/隔离；具体四路接谁未测 | ◆ 型号 / ◇ 用途 |
| `02_STM32F091VCH6.jpg` | `STM32F 091VCH6 / 7BA7C 9C / PHL 337 1` | **ST STM32F091VCH6** | UFBGA100（7×7×0.6 mm） | Cortex-M0 48 MHz 单片机 | 副 MCU/板级管家；对应固件包里的 `usbcharge` 组件 | ◆ 型号 / ◇ 用途（固件强印证） |
| `03_Renesas_R2J30516MLG.jpg` | `R2J30516 / MLG / 33100L / JAPAN` | **Renesas R2J30516MLG** | 100-pin TFLGA（5.5×5.5 mm） | 镜头/防抖电机驱动 SoC（H8S CPU + DSP） | 最可能是机身 IBIS 的 VCM 音圈电机伺服；需走线确认 | ◆ 型号 / ◇ 用途 |
| `04_ROHM_BD93F10MWV_and_NXP_PCA9546A.jpg` | `D93F10 / 3413`（同图下方另有 `NXP 546A`） | **ROHM BD93F10MWV** | UQFN040（5.0×5.0×1.0 mm） | USB Type-C PD 控制器（Sink/UFP） | USB-C 口的 PD 取电/供电协商 | ◆ 型号 |
| `05_unknown_1C313.jpg` | `1C313 / C66.2G / BYBV13 / 2336A3` | **未识别** | 无引脚小封装 | 未定 | **未定** | ○ |
| `06_MPS_MP8891_TI_TPS62363.jpg` | `MPRX 8891 / 253`；`TPS62363 / TI34A5CKI` | **MPS MP8891**；**TI TPS62363** | QFN-22（3×4 mm）；16-bump DSBGA（2×2 mm） | 4 路降压 PMIC；单路 3 A 处理器核心 Buck | 整机主 PMIC；主处理器核心电源轨 | ◇ 强（MP8891 丝印含 8891）/ ◆（TPS62363） |

> `04` 那张里又出现了一颗 `NXP 546A`，与 `01` 是同一型号 PCA9546A；`06` 里 `MPRX 8891` 与 `01` 图底部露出的 `MPRX 8891 150` 亦为同一型号（`150`/`253` 是批次）。

## 1. 逐颗说明

### 1.1 NXP PCA9546ABS —— 4 通道 I²C 总线开关

- 实拍丝印：`NXP / 546A / 0102 / TXD339-`。**`546A` 是订货信息里的 top-side mark**（PCA9546ABS，HVQFN16）；其余是日期/批次类代码。
- 4 路双向 I²C/SMBus 开关：上游一对 SCL/SDA 扇出四对下游（SC0/SD0 … SC3/SD3），由控制寄存器选择任意通道组合；支持 100 kHz / 400 kHz。
- 3 个地址脚 A0–A2 → 同一总线最多 8 颗（7-bit 地址 0x70–0x77）；RESET 低有效（某路下挂总线卡死时可复位状态机）；上电默认全部通道断开。
- VDD 2.3–5.5 V；传输门可做 1.8/2.5/3.3 V ↔ 5 V 电平转换；所有 I/O 5 V 耐压。
- **在相机上**：用作 I²C 总线扩建/分区/地址冲突隔离（相机上大量器件共用 I²C 地址或需要分区上电）。**不能从这张照片知道四路各接了谁**，要靠原理图或量测。
- 注意：它不是电源开关，不走 MIPI/图像数据。

来源：[NXP PCA9546A 产品页](https://www.nxp.com.cn/products/interfaces/ic-spi-i3c-interface-devices/ic-i3c-multiplexers-switches/four-channel-ic-bus-switch-with-reset:PCA9546A)、[PCA9546A 数据手册（含订货信息表：PCA9546ABS top-side mark = 546A）](https://www.chipfind.ru/datasheet/pdf/philips/pca9546a.pdf)。

### 1.2 ST STM32F091VCH6 —— 副 MCU / 板级管家

- 实拍丝印：`STM32F / 091VCH6 / 7BA7C 9C / PHL 337 1`。**型号 STM32F091VCH6**；`7BA7C 9C`、`PHL 337 1` 为批次/产地类代码。
- 规格：ARM Cortex-M0，最高 48 MHz；256 KB Flash / 32 KB SRAM；UFBGA100（7×7×0.6 mm）；2.0–3.6 V；−40–85 °C。外设含 2×I²C、2×SPI（1 路 I²S）、最多 8×USART、CAN、HDMI CEC、12-bit ADC（19 通道）、2 路 12-bit DAC、多个定时器/PWM、DMA。
- **它在这台相机上跑什么（强推断）**：S5M2X V2.7 固件包里有 `33_usbcharge.bin`
  （`work/sdlogic/upd_v27_plain/33_usbcharge.bin`，SHA-256 `8472e58e015093f8f7702d3bd79e83d00a53435580c51cd3b6ea9fe73c7e8820`），是一个 STM32F0 的 Cortex-M0 镜像：向量表指向 `0x08000000` Flash、初始 SP 在 `0x2000xxxx` SRAM；文件里有源码路径
  `C:\usr\wrk\trunk\MC8223\Src\pwm_control_fan.c`、`stm32f0xx_hal_msp.c`、`StopMode.c`、`timer.c` 以及
  `USBCHARGE` 魔数和 FreeRTOS 任务名：
  `UsbPortDetTask`、`ChargingTask`、`CheckCycleTask`、`EventScanTask`、`KeyScanTask`、`SmmTask`、`AplTask`、`BATDChatteringTask`、`ChatteringBATTask`、`ChatteringUSBTask`、`ChatteringBGTask`、`RemoteIntChatteringTask`、`IdleTask`。
  这组任务名/源码路径属于 S5M2X（MC8223）自己的 `usbcharge` 组件，和本颗 STM32F0 对得上。
- 因此**角色推断**：USB 口/充电状态机、电池/USB 输入的消抖、按键扫描、风扇 PWM（S1M2/S1M2E 同族固件还有 `pwm_control_led.c`）以及 Stop 低功耗模式等“板级杂务”。**它不跑 Linux、不做 ISP/影像算法**。
- 边界：固件里没有直接写“本芯片型号 = STM32F091VCH6”，也没有引脚印证；具体引脚接哪条 I²C/UART 要量线。

来源：[ST STM32F091VC 产品页](https://www.st.com/zh/microcontrollers-microprocessors/stm32f091vc.html)（该页表格：STM32F091VCH6 = UFBGA 100 7×7×0.6 mm，256 KB Flash / 32 KB RAM）、[STM32F091xB/xC 数据手册](https://static.stmcu.com.cn/upload/pdf_html/fb3301693d57e6dbd870c73d81ad66b8.html)。

### 1.3 Renesas R2J30516MLG —— 镜头/防抖电机驱动 SoC

- 实拍丝印：`R2J30516 / MLG / 33100L / JAPAN`。**型号 R2J30516MLG**（`MLG` 为封装/规格后缀；`33100L`、`JAPAN` 为批次、产地）。
- 规格（Renesas/代理商产品描述）：内置 **H8S 16 位 CPU 核** + **专用 DSP**（高速运算、数字滤波），面向 **OIS 伺服控制**；多通道镜头驱动电路（IS 图像稳定 / VCM 音圈电机驱动），常规 **6 通道**、专用控制模式 **7 通道**；高速 PWM + 512 步微步控制（静音）；12-bit ADC；带陀螺仪传感器的数字接口；I²C/SPI/UART 主机接口；100-pin LGA，5.5×5.5 mm。分销商列的输出配置为 8 个半桥（Half Bridge ×8）。多家分销商标 **Obsolete（停产）**。
- **在相机上（推断）**：这是“自带 CPU 的智能电机驱动器”，很可能承担 **机身五轴防抖（IBIS）的线圈/VCM 伺服**（S5M2 拆解报道提到传感器防抖组件有大规模线圈与多块磁铁）；也可能是镜头 OIS/光圈/快门等微电机中的一路。**具体推哪几路电机，照片看不出来**。
- 边界：它不是 ISP，不参与图像信号处理；与上一颗 STM32 是两颗不同的副处理器（一颗做板务、一颗做运动控制）。

来源：[LCSC R2J30516MLG 参数（H8S + DSP、6/7 通道、100-LGA 5.5×5.5、陀螺仪接口）](https://www.lcsc.com/product-detail/Motor-Driver-ICs_RENESAS-R2J30516MLG-U0_C17316271.html)、[Rochester：SoC, Lens Motor Driver for Camera Solution](https://www.rocelec.com/part/01t4w00000PPyV2AAL-R2J30516LGU4)、[Renesas R2J30516 系列 PCN（停产/工艺变更）](https://www.sekorm.com/doc/59546.html)。

### 1.4 ROHM BD93F10MWV —— USB Type-C PD 控制器（Sink）

- 实拍丝印：`D93F10 / 3413`。**ROHM 数据手册 Marking Diagram：D93F10**（型号 BD93F10MWV）；`3413` 是批次码。
- 封装 **UQFN040V5050（40 脚，5.0×5.0×1.0 mm）**；集成 32-bit ARM Cortex-M0 与 PD 策略引擎；USB Type-C 规范 1.3、USB PD 3.0；**Power Role = Sink（UFP）**，Alternate Mode = No；支持 Dead Battery；VBUS 3.67–22 V、VDD 3.1–5.5 V；CC 引脚 28 V 耐压；内置 VBUS N 沟道 MOSFET 栅极驱动与 VBUS 放电开关；带 I²C 主机接口；固件 Rev.7525（1D65h）。
- **在相机上**：负责 USB-C 口的 PD 握手/取电（和充电器谈电压、功率），把电源送进后级充电/电源电路；硬件上与 STM32 `usbcharge` 的充电状态机配合。它只做 PD 协议和前端驱动，**不是**主充电变换器，也不承担 USB 数据（UFP/无 Alternate Mode）。

来源：[ROHM BD93F10MWV 产品页](https://www.rohm.com/products/interface/usb-type-c-power-delivery/controller/bd93f10mwv-product)、[BD93F10MWV 数据手册（含 Marking Diagram）](https://fscdn.rohm.com/jp/products/databook/datasheet/ic/interface/usb_pd/bd93f10mwv-j.pdf)。

### 1.5 未识别：丝印 `1C313 / C66.2G / BYBV13 / 2336A3`

- 图 `05_unknown_1C313.jpg`，另附放大裁切 `05b_unknown_1C313_marking_crop.png`（1020×1080）。
- 读到的丝印：第一行 **`1C313`**，第二行 **`C66.2G`**，第三行 **`BYBV13`**，第四行 **`2336A3`**（第四行疑似 2023 年第 36 周；第二、三行可能是批次/追溯码）。
- **查证结果：没对上型号。** TI 器件标记查询 `partNumber=1C313` 返回未找到；SMDMark 丝印库 `1C313` 只有不相关的 SOT-23/DPAK 记录（Torex XC9201C31AKR 等），封装、引脚数都不符。
- 外形：无引脚小封装（QFN/DFN 类，约 2–3 mm 量级），周围是成排的大容量 MLCC、上方有金属壳晶振，位于**电源/时钟密集区**——只能说“疑似小型电源或时钟类辅助 IC”，**不能定型号，也不能定用途**。
- 搜索同串会命中 O2Micro **OZ1C313**（手机 50 W 电荷泵），那只是子串命中，**不能**当成这块板上的器件；本次未发现任何可核对的封装/丝印依据。
- 建议补证：正上方微距（对焦在丝印上，带侧光）、读旁边的板级位号（U?? / 丝印）、或原理图。有了其中一项再查。

### 1.6 MPS MP8891 + TI TPS62363 —— 主 PMIC 与处理器核心电源

#### MPS MP8891（丝印 `MPRX 8891`，批次 `253`）

- MPS 产品页：**集成全数字、可配置四路降压的 12 V 电源管理 IC（PMIC）**。4 路 Buck 分别 **3 A / 3 A / 2 A / 2 A**；输入 **4–16 V**；COT 控制；开关频率 **500 kHz–1.6 MHz**；输出电压可通过 I²C 调，或用 **MTP（可编程 3 次）** 预设电压和上下电时序；支持移相同步、通道并联；保护 UVLO/OCP/过温；**QFN-22（3×4 mm）**。
- **在相机上**：主系统 PMIC，给主 SoC/ISP/DDR 等产生几路低压电源；周围大片 1210/0805 电容和电感就是它的 Buck 滤波。`01` 图底部还露出同型号 `MPRX 8891 150`（批次不同）。
- 置信说明：丝印 `8891` 与 MPS MP8891 型号对上，但本次没拿到该型号的 marking diagram 原文，**列 ◇ 强推断**。

来源：[MPS MP8891 产品页](https://www.monolithicpower.cn/cn/mp8891.html)。

#### TI TPS62363（丝印 `TPS62363`，批次码 `TI34A5CKI`）

- 单路高频同步降压（Buck）：**3 A 峰值**；输入 **2.5–5.5 V**；输出 **0.5–1.77 V**（10 mV 步进，I²C 可编程）；典型开关频率 **2.5 MHz**；DCS-Control；差分远端采样（remote sense）；16-bump DSBGA，**2×2 mm**；−40–85 °C。
- TI 器件标记查询：`TPS62363YZHT` 的 marking 正是 `TPS62363`。
- **在相机上**：给主处理器（SoC）**核心电压轨**供电并做 DVFS 调压；旁边是它的大电感和去耦电容。与 MP8891 的“多路系统供电”分工不同。

来源：[TI TPS62363 产品页](https://www.ti.com.cn/product/cn/TPS62363)、[TPS6236x 数据手册](https://www.ti.com/lit/ds/symlink/tps62360.pdf)、[TI 器件标记查找（marking = TPS62363）](https://www.ti.com.cn/packaging/docs/partlookup.tsp?parent=pf&partNumber=TPS62363)。

## 2. 照片与哈希（SHA-256）

| 文件 | 尺寸 | 字节 | SHA-256 |
|---|---:|---:|---|
| `evidence/01_NXP_PCA9546A_546A.jpg` | 1773×2364 | 458,509 | `9df94587f0701efbd5ce596e4533da593eeea97d6e885d663bd39cbdc3c73e3b` |
| `evidence/02_STM32F091VCH6.jpg` | 1773×2364 | 525,460 | `7554b429cd9e1183ddb93f716e9cd8139a75de5de00ce9ed765b7e293746c19b` |
| `evidence/03_Renesas_R2J30516MLG.jpg` | 1773×2364 | 501,660 | `1a40281e2e2d5a463e5a05cf60ef6d2327d6264504810e918eead99f75bf81e2` |
| `evidence/04_ROHM_BD93F10MWV_and_NXP_PCA9546A.jpg` | 1773×2364 | 395,691 | `7f6c85e522c12180626f91341501b27991a203f08c89747fde2e368fc0d16dbb` |
| `evidence/05_unknown_1C313.jpg` | 1773×2364 | 807,353 | `9aac4edd761e6a93002d16231938d9035165d29f49e2d0d781c75ad013eb4a08` |
| `evidence/05b_unknown_1C313_marking_crop.png` | 1020×1080 | 1,486,609 | `77bedbc72b14e596aa57bc86ac9f4dce1aac972c58a0a90757ff502f2fd86c16` |
| `evidence/06_MPS_MP8891_TI_TPS62363.jpg` | 1773×2364 | 708,529 | `81b32f240ff4a0744f312d7b21393016a11f2097fc4b676cea39d6c411c8cf82` |

6 张原图均为用户提供的 1773×2364 JPEG；`05b` 是从 `05` 裁切放大的标记裁切图（UTF-8 文件名、PNG）。

## 3. 与现有成果的关系、未决

- 本页只做**硬件实物辨识**，不改变任何寄存器/固件结论：`05_数据/master_rows.csv`、`01_图谱/`、`02_总表/` 未改；`03_报告` 只追加 §123，`README.md` 只加上文/目录/§四十七。
- 与本包既有内容互证：
  - `14_视频音频/18-Codec实拍与音频能力边界-20261224.md` 的 CS47L35（音频 Codec）是另一颗实拍芯片，不在此页 6 张图的视野里。
  - `33_usbcharge.bin` 的字符串（见 1.2）是本页 STM32 角色推断的固件侧依据。
- 未决（需要走线/原理图/更清晰照片）：
  1. PCA9546A 的四路下游分别是哪些器件；
  2. STM32F091 与主 SoC/USB PD 的接口连线（I²C/UART/中断）；
  3. R2J30516 的输出到底接 IBIS 线圈、快门还是其它电机；
  4. `05` 未知芯片的型号与功能（需微距/位号/原理图）；
  5. MP8891 的型号级确认（需该型号 datasheet 的 marking diagram 或实物对位）。

## 4. 主要参考

- NXP PCA9546A：<https://www.nxp.com.cn/products/interfaces/ic-spi-i3c-interface-devices/ic-i3c-multiplexers-switches/four-channel-ic-bus-switch-with-reset:PCA9546A>
- ST STM32F091VC：<https://www.st.com/zh/microcontrollers-microprocessors/stm32f091vc.html>
- Renesas R2J30516MLG（LCSC）：<https://www.lcsc.com/product-detail/Motor-Driver-ICs_RENESAS-R2J30516MLG-U0_C17316271.html>
- ROHM BD93F10MWV：<https://www.rohm.com/products/interface/usb-type-c-power-delivery/controller/bd93f10mwv-product>
- MPS MP8891：<https://www.monolithicpower.cn/cn/mp8891.html>
- TI TPS62363：<https://www.ti.com.cn/product/cn/TPS62363>
- S5M2 拆解（第三方，背景参考）：<https://post.smzdm.com/p/avxke9z7/>
