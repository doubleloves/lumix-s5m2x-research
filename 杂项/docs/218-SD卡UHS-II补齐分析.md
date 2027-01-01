# 218 - SD 卡 UHS-II 补齐分析（S5M2X 双槽 UHS-II / sdd.ko 完整 UHS-II 栈）

> 分析对象：`work\unpacked\rootfs0\tree\lib\modules\4.19.124\extra\sdd.ko`（459,896 B，`.symtab` 完整；与 179/180 同一份）
> 辅助材料：`research\oss\S5M2X\linux\linux-4.19.124`（松下开源内核，含 `sdhci-milbeaut.c` / `sdhci-uhs2.c` / `uhs2.c`）、`work\unpacked\dtb\devicetree.dts`、松下官方规格/说明书
> 方法：反汇编 + ELF 符号/重定位 + 开源内核源码对照 + 官方规格；纯静态，未接触相机
> 地址约定：`0xNNNN` = `sdd.ko` `.text` 偏移；数据符号给 `.data` / `.bss` / `.rodata` 偏移
> 配图：[218-SD卡UHS-II.svg](../images/218-SD卡UHS-II.svg) / [.png](../images/218-SD卡UHS-II.png)（一页看完硬件、两条路径、速度表）

---

## ① 一句话结论

**S5M2X 的两个 SD 卡槽都支持 UHS-II；`sdd.ko` 里有一套完整的 UHS-II 协议栈（每通道 98 个 `MD_SD*U2_*` 函数，两通道共 196 个），默认 `gSD*_Available_Mode = 0x7F`（bit6 开），插 UHS-II 卡会先走 `mode 6` 的 UHS2 路径，不经过 UHS-I 的 5→0 降档阶梯。**

**之前的 179/180/181 不是“完全没提”**：179 的档位表第 6 行、180 的 §2.2 第 6 行、181 的 §3.2 脚注和 §7② 都提到过 UHS-II。但都只是**一句话级提及**——把它当成“另一条路 / 一个买卡建议”，没有解释：

- UHS-II 的物理形态（第二排触点、2 条差分 lane）；
- 相机硬件在哪（M20V SD40 macro、两套 UHS2 寄存器）；
- `sdd.ko` 怎么初始化它（PHY 上电 / 链路训练 / DeviceInit / Enumeration / Configuration / SpeedRange）；
- 它为什么绕开 UHS-I 的 BUG；
- 以及**它自己也有一个坑**：一次 UHS2 传输错误会被通用降档路径清掉 bit6，静默退回 UHS-I。

**所以答案是：硬件有、固件有、实测也跑到过（137 MB/s > UHS-I 理论上限 104 MB/s，只能是 UHS-II）；漏的是文档，不是功能。**

> 顺带纠正 181 的一个误判：`dfs` 的 `ioctl(0x5D06, {0x3F,...})` **不是**“写允许档位位图”，而是 8 字节 in/out 的**能力查询**（首 u32 = 查询掩码，第二 u32 = 返回位图），handler 还明确拒绝 bit6。它不会关掉 UHS-II；181 §8 路线 A（改成 `0x1F`）的前提需要重做。

---

## ② 硬件判据

### 2.1 官方规格：卡槽 1/2 都支持 UHS-II（A 级）

松下官方说明书 “Memory Cards That Can Be Used” 原文（英文页）：

> Card slot 1/Card slot 2: SD memory card
> The camera supports UHS-I/UHS-II UHS Speed Class 3 standard and UHS-II Video Speed Class 90 standard SD cards.

规格页也写：

> Recording media: SD memory card / SDHC memory card / SDXC memory card
> Compliant with UHS-I/UHS-II UHS Speed Class 3, UHS-II Video Speed Class 90
> Double slot recording function is available.

香港官网规格表更直接：

> 卡槽 1、卡槽 2 ... 与 UHS-I/UHS-II UHS Speed Class 3 标准 SDHC/SDXC 记忆卡和 UHS-II Video Speed Class 90 标准 SDXC 记忆卡相容。

⇒ 不是“只支持 UHS-I、UHS-II 是卡的事”；机身明确声明 UHS-II，两个槽都声明。

**物理触点（A）**：UHS-II 卡保持标准 SD 形状，第一排 9 pin（pin 1–9，兼容 UHS-I），第二排 8 pin（pin 10–17），共 17 个触点。第二排承载 RCLK±、D0±、D1±、VDD2 等；这也是“UHS-II 卡可以向下兼容 UHS-I、UHS-I 卡不能向上跑 UHS-II”的物理原因。依据：SD 物理层简化规范 3.7.2 / Table 3-3（<https://www.sdcard.org/cms/wp-content/themes/sdcard-org/dl.php?f=Part1_Physical_Layer_Simplified_Specification_Ver9.00.pdf>）。

- 英文说明书：<https://eww.pavc.panasonic.co.jp/dscoi/DC-S5M2X/html/DC-S5M2X_DVQP2992_eng/0007.html>
- 英文规格：<https://eww.pavc.panasonic.co.jp/dscoi/DC-S5M2X/html/DC-S5M2X_DVQP2992_eng/0164.html>
- 香港规格：<https://www.panasonic.hk/zh-cht/item/9623--dc-s5m2x>

### 2.2 SoC / 控制器：M20V 的 SD40 macro（A 级）

- SoC：Socionext SC2006B / Milbeaut M20V（项目已确认）。
- 松下开源内核 `drivers/mmc/host/sdhci-milbeaut.c` 里有 `MIL_SD_VARIANT_M20V_SD40` 变体，配套：
  - 独立 UHS-II 寄存器资源 `"uhs2"`、`"uhs2_sn"`；
  - 独立中断 `"uhs2"`；
  - `sd40_enable` / `sd40_exe` / `sd40_macro` 状态；
  - `sdhci_f_sdh40_uhs1_to_uhs2()` / `uhs2_to_uhs1()`；
  - `MMC_CAP_UHS2`、`SDHCI_SUPPORT_VDD2_180` 等。
- `drivers/mmc/host/Makefile` 第 12 行：

  ```make
  obj-$(CONFIG_MMC_SDHCI) += sdhci.o sdhci-uhs2.o
  ```

  UHS-II 栈**无条件编进 `sdhci.ko`**。所以 kernel config 里没有 `CONFIG_MMC_SDHCI_UHS2` 这一项（不是“没开”，是这个 vendor 内核没有把它做成独立配置）。
- `modules.builtin` 里确实有 `kernel/drivers/mmc/host/sdhci-uhs2.ko`；`kallsyms.csv` 里有 `sdhci_uhs2_add_host`、`sdhci_uhs2_do_detect_init`、`mmc_uhs2_try_frequency`、`uhs2_change_speed` 等完整符号。
- DTB：`mmc0@19830000` 的 compatible 是 `socionext,milbeaut-m20v-sdhci-3.0`，只声明 `sd-uhs-sdr25`，没有 `uhs2` 资源/IRQ。**这是标准 Linux sdhci 路径的节点，不是生产路径的判据**（见 2.4）。

### 2.3 sdd.ko 的物理证据：两套 UHS2 寄存器，两个通道（A 级）

`MD_SD1_Reg_Init` / `MD_SD2_Reg_Init` 里有两组 `__ioremap`（地址为物理地址，size 为映射长度）：

| 通道 | 映射 | 物理基址 | 长度 | 目标符号 |
|---|---|---|---|---|
| SD1 | SD40/SD30 寄存器 | `0x19820000` | `0x254` | `io_sd_ch1_uhs1_virt`（`.bss+0x530`） |
| SD1 | **UHS2 寄存器** | `0x19828000` | `0x324` | `io_sd_ch1_uhs2_virt`（`.bss+0x538`） |
| SD2 | SD40/SD30 寄存器 | `0x19824000` | `0x254` | `io_sd_ch2_uhs1_virt`（`.bss+0x6E0`） |
| SD2 | **UHS2 寄存器** | `0x1982C000` | `0x324` | `io_sd_ch2_uhs2_virt`（`.bss+0x6E8`） |

证据：`sdd.dis` 0x170D8~0x17160（SD1）、0x24078~0x24100（SD2）；符号表 `io_sd_ch1/2_uhs2_virt`、`addr_rng_uhs2_reg_phys`。

这四段不是“同一个控制器的别名”：UHS2 段的基址比 SD40/SD30 段高 `0x8000`（ch1: 0x19820000→0x19828000；ch2: 0x19824000→0x1982C000），长度也不同（0x324 vs 0x254）。这是**两个独立 UHS-II 通道**的寄存器窗口。

更硬的对照：sdd.ko 写的偏移与开源 `sdhci-milbeaut.c` 的 SD40 寄存器定义逐项对上：

| sdd.ko 偏移 | 开源定义 | 用途 |
|---|---|---|
| 0x224 | `SRS09` / `MLB_CR_SET2` | UHS2 GAP/DAP/MAXBLEN/NFCU |
| 0x228 | `SRS10` | UHS2 控制 |
| 0x22C | `SRS11` | UHS2 控制 |
| 0x234 | `SRS13` | UHS2 控制 |
| 0x238 | `SRS14` | UHS2 控制 |
| 0x23C | `SRS15` | UHS2 控制（开源驱动在此查 `U2IE`） |
| 0x240 | `SRS16` | SDHCI caps（开源驱动读） |
| 0x244 | `SRS17` | SDHCI caps1（开源驱动读） |
| 0x2C0 | `SRS48` | UHS2 状态 |
| 0x2C8 | `SRS50` | UHS2 状态 |
| 0x2CC | `SRS51` | UHS2 状态 |
| 0x304 | `ERS01` | **`SPDR` bit6 = Speed Range B** |

sdd.ko 里 `MD_SD1_Init_Cardif` 写 `reg[0x224]`、`reg[0x250]`，`MD_SD1U2_Uhs2CardCheck` 写 `reg[0x228]/[0x22C]/[0x23C]/[0x244]`，`MD_SD1U2_Initialize` 写 `reg[0x2C0]/[0x2C8]/[0x2CC]`，`MD_SD1U2_Set_SpeedRange` 写 `reg[0x304]` bit6 —— 这些都不是“通用 SDHCI 寄存器”，而是 **SD40 macro 的 UHS-II 专用寄存器**。

⇒ 硬件判据成立：**板子把两路 UHS-II 都接出来了，sdd.ko 也真的在操作它们。**

### 2.4 为什么 DTB 看起来“没有 UHS-II”（陷阱）

`devicetree.dts` 里只有：

```dts
mmc0@19830000 {
    compatible = "socionext,milbeaut-m20v-sdhci-3.0";
    reg = <0x19830000 0x4000>;
    interrupts = <0x0 0xba 0x4>;
    bus-width = <0x4>;
    ...
    sd-uhs-sdr25 = <>;
    max-clock-with-jitter = <>;
};
```

- compatible 是 **3.0**，不是 `m20v-sdhci-4.0`；
- 没有 `"uhs2"` / `"uhs2_sn"` 内存资源；
- 没有 `"uhs2"` 中断；
- 没有 `sd40_enable`；
- 只声明了 `sd-uhs-sdr25`（连 SDR50/SDR104 都没声明）。

只看这段，结论会是“只到 UHS-I SDR25，更没有 UHS-II”。但这是**标准 Linux `sdhci-milbeaut` 驱动的节点**：它按 DT 资源决定 `sd40_macro`，没有 `uhs2` 资源就只跑 SD30。生产路径不是它——`sdd.ko` 用 `MD_SD1/2_Reg_Init` 直接 `__ioremap(0x19820000 / 0x19828000 / ...)`，不依赖这个节点。项目此前的结论（报告 145 / 179 / 182）也是“SD 控制器由 RTOS / `sdd.ko` 独占”。

⇒ **DTB 不是“硬件有没有 UHS-II”的判据**；它只说明“标准内核驱动没被配置成 SD40”。这也是 179/180 没继续追 UHS-II 的一个客观原因（DTB 看起来不像有）。

### 2.5 结论

| 判据 | 结论 | 置信度 |
|---|---|---|
| 官方规格 | 卡槽 1/2 支持 UHS-I/UHS-II UHS Speed Class 3、UHS-II VSC90 | A |
| SoC/控制器 | M20V 有 SD40 macro；开源内核有完整 `sdhci-uhs2` | A |
| sdd.ko 寄存器 | 两通道各一套 UHS2 寄存器（0x19828000 / 0x1982C000），偏移与 SD40 定义逐项对上 | A |
| DTB | 只声明 SD3.0/SDR25，无 uhs2 资源；是标准 Linux 路径，不是生产路径 | A（但**不能**用来否定 UHS-II） |
| 实测 | 137 MB/s > UHS-I 理论上限 104 MB/s，只能是 UHS-II（或测试误差，但幅度上不可能是 UHS-I） | B（沿用前文实测，未复测） |

**⇒ “UHS-II 为什么没说明”的答案不是“它本来就没有”，而是“它有，之前的文档只把它当脚注”。**

---

## ③ sdd.ko 里的速度模式全表

### 3.1 内部档位 vs 标准模式

sdd.ko 的内部档位（`gSD*_Operation_Mode`）与 SD 标准模式是两套编号。内部档位表 `sdd_clock_mode_tbl`（`.rodata+0x00`，7 项 × 8 字节，降序）为：

```
mode 6 → bit 0x40
mode 5 → bit 0x20
mode 4 → bit 0x10
mode 3 → bit 0x08
mode 2 → bit 0x04
mode 1 → bit 0x02
mode 0 → bit 0x01
```

对应关系（沿用 180 §2.2 的修正）：

| 内部 mode | 语义 | 访问模式 / CMD6 参数 | 时钟上限 | 备注 |
|---|---|---|---|---|
| 0 | Default Speed（DS） | access 0（非 UHS 路径） | 25 MHz | `MD_SD1_Init_Card` 最低档 |
| 1 | High Speed（HS） | 非 UHS，`MD_SD1_Set_High_Speed` | 50 MHz | 不进 CMD6 UHS 切换 |
| 2 | UHS-I SDR12 | access 0 | 25 MHz | `Set_Switch_Func(0)` |
| 3 | UHS-I SDR25 | access 1 | 50 MHz | 180 修正了 179 的“DDR50”错误 |
| 4 | UHS-I SDR50 | access 2 | 100 MHz | `Set_Clock_Divide` 走 Uhs2 ÷2 |
| 5 | UHS-I SDR104 | access 3 | 206,440 kHz（200/208 MHz） | 需要 tuning；BUG 所在档 |
| 6 | **UHS-II** | 不走 CMD6 阶梯 | 51,610 kHz RCLK | **本文主题**；独立 UHS2 路径 |

> 注 1：DDR50（access 4）**不在这条 5→0 阶梯里**，sdd.ko 也没有 DDR50 内部档；DDR50 卡会退回 SDR50/SDR25 协商（180 §2.2 已给出支持位/循环证据）。
>
> 注 2：阶梯按内部 mode 号降，不看时钟单调性。最后一步 mode 2（SDR12 25 MHz）→ mode 1（High Speed 50 MHz）反而会升频，这是 180 已记录的真实代码顺序，不是笔误。

### 3.2 UHS-II 的两档：FD156 / HD312

UHS-II 不是“更快的 4-bit 并行”，而是第二套串行接口：

| 项 | FD156（Speed Range A） | HD312（Speed Range B） |
|---|---|---|
| 全/半双工 | 全双工（1 lane 收 + 1 lane 发） | 半双工（2 lane 同向） |
| 每 lane 速率 | 1.56 Gbps | 3.12 Gbps |
| RCLK | 26 MHz | 52 MHz |
| 理论带宽 | 156 MB/s | 312 MB/s |
| 协议开销后 | ~140–150 MB/s 量级 | ~280–300 MB/s 量级 |
| 代码里的选择 | `ERS01.SPDR=0` / `gSD1U2_Speed_Range=0` | `ERS01.SPDR=1` / `gSD1U2_Speed_Range=1`（**默认**） |

证据：

- `include/linux/mmc/uhs2.h`：`UHS2_RCLK_MAX 52000000` / `UHS2_RCLK_MIN 26000000`；`UHS2_DEV_CONFIG_PHY_SET_SPEED_A/B`（bit6）。
- `drivers/mmc/core/uhs2.c`：`if (host->uhs2_caps.speed_range == UHS2_DEV_CONFIG_PHY_SET_SPEED_B) host->flags |= MMC_UHS2_SPEED_B;`；`uhs2_change_speed()` 成功时打印 “Change to Speed Range B succeeds.”。
- `sdhci-milbeaut.c`：`ERS01_SPDR = BIT(6)`（0x304）；`F_SDH40_MIN_CLOCK = 26000000`。
- `sdd.ko`：`gSD1_Max_Clk` 默认 `0x0000C99A` = 51,610 kHz（≈52 MHz）；`gSD1U2_Speed_Range` 默认 1；`MD_SD1U2_Set_SpeedRange` 置 `ERS01` bit6；`MD_SD1U2_Get_UHS2_Mode` 读回该位。

> **默认是 Speed B（HD312）**：`gSD1U2_Speed_Range=1`、`gSD1_Max_Clk=51610`。实际协商到 A 还是 B 取决于卡的 PHY 能力与 `Configuration` 结果；要坐实需运行时读 `gSD1U2_Duplex_Mode`（`.bss+0x4F8`）和 `ERS01` bit6（C 级待实测）。

### 3.3 完整速度模式表

> 带宽按“时钟 × 位宽 ÷ 8”算；UHS-II 按串行 lane 算。`S5M2X 支持?` 分三层：**硬件支持 / 固件实现 / 实际会选**。

| 模式 | 代号 | 时钟 | 位宽/通道 | 理论带宽 | 固件位置（sdd.ko） | S5M2X 支持？ |
|---|---|---|---|---|---|---|
| Default Speed | DS | 25 MHz | 4-bit | 12.5 MB/s | mode 0；`MD_SD1_Init_Card` 最低档 | ✅ 硬件/固件/会选 |
| High Speed | HS | 50 MHz | 4-bit | 25 MB/s | mode 1；`MD_SD1_Set_High_Speed` 0x6D20 | ✅ |
| UHS-I SDR12 | SDR12 | 25 MHz | 4-bit | 12.5 MB/s | mode 2；`Set_Switch_Func(0)` | ✅ |
| UHS-I SDR25 | SDR25 | 50 MHz | 4-bit | 25 MB/s | mode 3；`Set_Switch_Func(1)` | ✅ |
| UHS-I SDR50 | SDR50 | 100 MHz | 4-bit | 50 MB/s | mode 4；`Set_Switch_Func(2)` | ✅ |
| UHS-I DDR50 | DDR50 | 50 MHz DDR | 4-bit | 50 MB/s | **无内部档/无分支** | ❌ 不走（卡会退回 SDR50/SDR25） |
| UHS-I SDR104 | SDR104 | 206.44 MHz（卡常报 200） | 4-bit | 104 MB/s | mode 5；`Set_Switch_Func(3)` + `Tuning_Execute` | ✅（但走 BUG 路径） |
| **UHS-II FD156** | FD156 / Speed A | 26 MHz RCLK | 2 lane 差分（1 收 1 发） | 156 MB/s | `MD_SD1U2_*`；`gSD1_Max_Clk=51610`；`SPDR=0` | ✅ 硬件/固件；实际看卡 |
| **UHS-II HD312** | HD312 / Speed B | 52 MHz RCLK | 2 lane 差分（半双工） | 312 MB/s | 同上；`SPDR=1`（默认） | ✅ 硬件/固件；实际看卡 |
| UHS-III FD312/FD624 | UHS-III | — | 2 lane | 312/624 MB/s | 无 | ❌ 未实现（SD40 只到 312） |
| SD Express | PCIe/NVMe | — | PCIe lane | 985/1969 MB/s | 无 | ❌ 不存在（无 PCIe/NVMe SD 路径） |

> 注意：`Media_Custom_SD_Set_Clock_Uhs2`（0x17E48）虽然名字里有 `Uhs2`，但它是**共享的高频时钟发生器**，UHS-I 的 SDR50/SDR104 也用它（÷2/÷4）。不能因为看到这个函数就认为“已经在做 UHS-II”；真正的 UHS-II 协议栈是 `MD_SD*U2_*` + `io_sd_ch*_uhs2_virt`。

### 3.4 UHS-II 的初始化链（代码级）

`MD_SD1_Init_Card`（0xD370）入口：

```
D39C  w0 = gSD1_Available_Mode
D3A0  tbnz w0,#6 → D4D8             ; bit6 = 允许尝试 UHS-II
D4D8  bl MD_SD1U2_Uhs2CardCheck     ; 0xE8B0
D4DC  w20 = 返回值
D4E0  cbz w20 → D518                ; 0 = UHS2 PHY/链路 OK
D4E8  cmn w20,#1 → 若 == -1 → D3B0  ; -1 = 不是 UHS-II 卡/PHY 失败 → 回 UHS-I 阶梯
```

`MD_SD1U2_Uhs2CardCheck`（0xE8B0，1364 B）做的是 **UHS-II PHY 上电/链路训练**，不是 SD 命令：

1. `Media_Custom_SD_Set_Clock_Uhs2(min(gSD1_Max_Clk, 51609))`；
2. `Media_Custom_SD_Set_Power` 上电，`MD_SD1_Card_Check` 轮询卡检测（最多 2000 × 1 ms）；
3. 写 UHS2 寄存器：`0x228` bit0、`0x23C` bit8、`0x22C` bit0、等 `0x22C` bit1、查 `0x244` bit3、写 `0x228` byte1=0x0F/0xB0、`0x23C`、等 `Ramp_Up_Time`、置 `0x22C` bit2、查 `0x224` bit31/30、写 `0x94`/`0x78` 等；
4. 成功返回 0；`0x244` bit3 不就绪 / PHY 锁超时返回 -1；卡检测超时返回 -2。

成功后 `MD_SD1_Init_Card` 的 UHS2 分支（0xD518）：

```
D530  gSD1_Max_Clk = 0xC99A (51,610 kHz)
D53C  gSD1_Access_Mode = 6
D544  bl MD_SD1U2_Initialize        ; 0x16398
D574  bl MD_SD1U2_Get_UHS2_Mode     ; 0xEE08 → devinf 双工/SPDR
```

`MD_SD1U2_Initialize`（0x16398，820 B）的协议顺序：

```
MD_SD1U2_Send_DeviceInit     0x15780  ; UHS2 DEVICE_INIT
MD_SD1U2_Send_Enumeration    0x15920  ; UHS2 ENUMERATE
MD_SD1U2_Configuration       0x15DC0  ; INQUIRY_CONFIG / SET_CONFIG
  ├─ MD_SD1U2_Send_InquiryConfig   0x15A70
  ├─ MD_SD1U2_Send_SetCommonConfig 0x15C18
  └─ 读 card caps，填 gSD1_N_FCU / gSD1U2_Duplex_Mode / gSD1U2_Support_Mode
MD_SD1U2_Set_SpeedRange      0x16330  ; 若 gSD1U2_Speed_Range==1 → ERS01.SPDR=1
MD_SD1U2_Send_Command00 ×2 / Command08 / Initialize_Core
MD_SD1U2_Initialize_Core     0x15250  ; ACMD41/CMD2/3/7/13/9/16/51/6 ...（UHS2 链路上的 SD 初始化）
```

⇒ UHS-II **不做 UHS-I 的 8 次 CMD19 tuning**；它的“调”发生在 PHY 层（lane sync / detect init），一次完成。这就是它绕开 `MD_SD1_Soft_Phase_Select` / tuning 失败降档 BUG 的原因。

---

## ④ 降档阶梯的完整解释

### 4.1 5→0 阶梯（UHS-I）

`MD_SD1_Init_Card` 的 UHS-I 分支（0xD3A4~0xD4AC）：

```
mode = 5
loop:
  if (!(gSD1_Available_Mode & (1<<mode))) { mode--; if (mode != -1) loop; }
  MD_SD1_BCLK_Control()      ; 断电 15ms → 上电 → 400kHz
  gSD1_Access_Mode = mode
  MD_SD1_Initialize()
  if (failed) { print retry; mode--; loop; }
```

- 起点永远是 **mode 5 / SDR104**（`mov w19,#5`）；
- 每降一档都整卡断电/上电 + 400 kHz 全套命令 + tuning；
- `gSD1_Operation_Mode` 的清零在循环外（0xD3E0），切换失败路径不清 → 180 §4 的“降档不降时钟”放大器；
- mode 6 **不在**这条循环里，入口就分叉了。

### 4.2 UHS-II 不进这条阶梯

- 入口 `tbnz w0,#6` 直接跳 `MD_SD1U2_Uhs2CardCheck`；
- 成功：`gSD1_Access_Mode=6`，走 UHS2 初始化；没有 5→4→3→2→1→0 的 for 循环；
- 失败（-1）：回 UHS-I 阶梯，从 mode 5 起；
- 卡不在（-2）：直接返回“未插卡”。

所以 181 §7② 说“UHS-II 不经过 5→0 阶梯、不做 UHS-I tuning”**方向是对的**，但正文没解释“为什么”和“代价”。

### 4.3 新发现：一次 UHS2 错误会把卡静默踢回 UHS-I（B 级）

这是 181 没有的、也是“UHS-II 为什么会被忽略”的最可能机制。

`Sdd_ReadWrite_sub`（0x2DB80）的通用错误恢复入口 0x2D958（不是 UHS2 专用）：

```
2D98C  w21 = dev->ch
2D994  MD_SD_Get_Dev_Info(dev, &info)
2D9A4  next = Sdd_GetNextLowClockMode(dev, info.current_mode)
2D9AC  if (next == current) return 0
2D9C8  pattern = Sdd_GetAccessModePattern(dev, next)
2D9CC  cfg[0] = pattern
2D9D0  cfg[1..] = devinfo 的其它字段（UHS2 Interface/Speed/Power 等）
2D9F4  MD_SD_Ctrl_Common(ch, cfg)   ; → gSD1_Available_Mode = cfg[0]
2DA00  MD_SD_Init_Card(ch)          ; 重新初始化
```

关键：`Sdd_GetNextLowClockMode(dev, 6)` 从表项 1（mode 5）开始找“更低且可用”的档；`Sdd_GetAccessModePattern(dev, next)` 生成的是 **从 `next` 往下**的位图，**不包含 bit6**。于是：

```
gSD1_Available_Mode: 0x7F (bit6=1, UHS-II 允许)
   ↓ 一次 UHS2 读/写错误
0x2D958: next=5 (或 4)，pattern=0x3F (或更小，bit6=0)
   ↓
gSD1_Available_Mode = 0x3F
   ↓
MD_SD_Init_Card: tbnz w0,#6 不成立 → 走 UHS-I 5→0 阶梯
```

而且：

- `MD_SD1U2_Err_Recovery`（0xEF18）是 **8 字节空桩**：`mov w0,#0; ret`；UHS2 没有自己的错误恢复，错误落到通用路径；
- 全模块没有看到“错误后恢复 bit6”的代码；`gSD1_Available_Mode` 只通过 `MD_SD1_Ctrl_Common`（0xD660，来自 cfg[0]）写，调用点包括 open/attach 和 0x2D958 错误路径；
- 因此一旦 demote，**同一模块生命周期内会一直用 UHS-I**，除非重新下发包含 bit6 的配置或重载 `sdd.ko`。重插卡不一定会恢复（`MD_SD_Init_Card` 只读当前位图）。
- 但注意：open/attach 也会通过 `Sdd_GetAccessModePatternSingle` 改写这张位图；`dfs` 的 open 标志没有逐行追，所以“运行中 bit6 何时保持”还有 C 级不确定性。默认 `.data=0x7F` 和 137 MB/s 实测只能证明“UHS-II 确实被用过”，不能证明“全程保持”。

**置信度 B**：静态路径完整，但“一次 UHS2 错误是否真的走 0x2D958”需要运行时日志/打点确认；`Sdd_GetAccessModePattern` 的精确位图也建议用一次台架读回验证。**这是 218 相对 181 的新发现，也是“UHS-II 卡有时也会卡”的一个候选解释。**

### 4.4 顺带纠正：`dfs` 的 0x5D06 是查询，不是设置（A- 级）

181 §3.2 / §8 路线 A 的依据是：

```
ioctl(0x5D06, &{0x3F,…})   ; 8 字节结构首 qword = 0x3F
```

但反汇编显示：

- `SDD_Ioctl`（0x1D28）的 `0x5D06` 分支在 0x2288：
  - `__arch_copy_from_user` 8 字节 → 栈；
  - 调内部 cmd 13（`SDD_Ioctl(dev, 13, 0, &buf)`）；
  - `__arch_copy_to_user` 8 字节 → 用户。
- 内部 cmd 13 的 handler 在 0xCD8：
  - `w1 = [buf]`，要求非 0 且 `(w1 & 0xFFFFFFC0)==0`（**只允许 bit0~5，bit6 被拒绝**）；
  - `[buf+4] = 0`；
  - 调 0xC20 填返回位图；
  - 返回 0。
- 它**没有**写 `gSD1_Available_Mode`。

⇒ 8 字节结构是 **in/out**：首 u32=0x3F 是“查询哪些档”的掩码，第二 u32 是驱动返回的“卡支持哪些档”的位图。`dfs` 拿它做能力查询，不是下发允许档位。

**影响：**

1. `0x5D06` 本身不会关掉 UHS-II；它不写 `gSD1_Available_Mode`。`gSD1_Available_Mode` 默认 0x7F 仍然生效（除非错误路径改了它，或 dfs 拿返回值再下发别的 ioctl——后者未闭环）。
2. 181 §8 路线 A（把 0x3F 改成 0x1F 掩掉 SDR104）**前提不成立**；需要重新找真正的“设置允许档位”入口（可能是 0x5D13/52 字节那组，未闭环）。
3. 0x5D06 的 handler 明确拒绝 bit6，说明用户态 ABI 本来就不让应用直接查询/设置 UHS-II；UHS-II 是驱动内部按 bit6 自己决定 —— 这也解释了为什么应用日志里看不到 UHS-II。

> 置信度：内核侧 A-；`dfs` 侧只看了调用点（0x4105CC），没有逐行追它怎么用返回值，标 B+。

---

## ⑤ 为什么之前漏了

### 5.1 179/180/181 实际写了什么

| 报告 | 位置 | 原文 | 性质 |
|---|---|---|---|
| 179 | §3.1 表第 6 行 | `6 / 特殊：被判为 "UHS-II 卡" / —` | 一行 |
| 179 | §3.1 注 | `bit6 = "允许尝试 UHS-II"，由用户态配置位决定` | 一句 |
| 179 | §7 | “改用 UHS-II 卡：UHS-II 走 `MD_SD1U2_*` 完全不同的路径…最稳的快卡方案” | 建议 |
| 180 | §2.2 表第 6 行 | `6 / UHS-II 探测（不是 DDR50） / … 0xD3A0 tbnz w0,#6 → MD_SD1U2_Uhs2CardCheck` | 一行 |
| 180 | §2.2 末 | “DDR50 不在这条阶梯里…mode 6 是 UHS-II” | 一句 |
| 181 | §3.2 脚注 | “mode 6 是 UHS-II 探测，不在这条 5→0 阶梯里” | 一句 |
| 181 | §7② | “换 UHS-II 卡…走完全不同的代码路径…不经过 UHS-I 的 5→0 降档阶梯” | 建议段 |

⇒ **不是完全没提**，是“三次一句话 + 一段买卡建议”，没有独立章节、没有速度表、没有硬件判据、没有错误路径分析。

### 5.2 为什么会这样

1. **题目范围**：179/180/181 的问题是“为什么 UHS-I 快卡会卡”，分析对象天然锁定在 5→0 阶梯；UHS-II 是“另一条路”，被归到“解法”而不是“分析对象”。
2. **命名误导**：`Media_Custom_SD_Set_Clock_Uhs2` 被 UHS-I SDR50/SDR104 共用，名字里的 `Uhs2` 看起来像“时钟发生器”，不像“第二套协议”。只扫这个函数，会以为 UHS-II 只是时钟分频。
3. **DTB 陷阱**：`mmc0` 是 `m20v-sdhci-3.0`、只有 `sd-uhs-sdr25`、没有 `uhs2` 资源。只看 DTB 会得到“硬件没有 UHS-II”的错误结论；真正证据在 `sdd.ko` 的 `MD_SD*_Reg_Init` 硬编码映射里。
4. **bit6 被当成“配置位”**：179 说“由用户态配置位决定”，但没查 `.data+0x20` 的默认值是 `0x7F`（bit6 **默认开**），也没查 `dfs` 的 0x5D06 到底是读还是写；于是把“UHS-II 可能被配置关掉”当成结论，没继续追默认路径。
5. **181 的体裁**：181 是“10 分钟看懂 UHS-I BUG”的科普文，UHS-II 只适合当“换卡”建议；要讲清 UHS-II 需要另一张图、另一张速度表，正文没空间。

### 5.3 诚实结论

**漏的是“把 UHS-II 当一等主题”，不是“没扫到字符串”。** 179/180 甚至已经写出了 `MD_SD1U2_*`、`Uhs2CardCheck`、`mode 6`，只是没有继续往下走。用户问得对：这块应该补。

---

## ⑥ 对 181 文档的补充

### 6.1 建议新增 §10（已写入 181）

标题：**“补遗：UHS-II 为什么没在正文里（以及它是什么）”**

内容要点：

1. 一句话：双槽 UHS-II；`sdd.ko` 有完整栈；181 只讲 UHS-I，UHS-II 被当脚注。
2. 硬件：官方规格 + 两套 UHS2 寄存器（0x19828000/0x1982C000）+ DTB 陷阱。
3. 代码：mode 6 → Uhs2CardCheck → Initialize → DeviceInit/Enumeration/Configuration/SpeedRange → 52 MHz；FD156/HD312；不走 5→0 / 不做 CMD19 tuning。
4. 新坑：一次 UHS2 错误 → 0x2D958 → bit6 被清 → 退回 UHS-I（B 级）。
5. 修正：0x5D06 是查询不是设置；路线 A 需重验。

### 6.2 181 正文的最小改动

| 位置 | 改什么 |
|---|---|
| 开头引用块 | 加一行“补遗：本文只覆盖 UHS-I；UHS-II 见 218 / §10” |
| §3.2 阶梯块 | 加 mode 6 行：`6 / UHS-II（第二排触点） / 52 MHz RCLK / 156/312 MB/s` |
| §3.2 脚注 | 改成“mode 6 = UHS-II，不进这条阶梯；详见 §10 / 218” |
| §7② | 保留“换 UHS-II 卡”建议，但加一句“UHS2 出错会被通用降档清 bit6，可能退回 UHS-I” |
| §8 路线 A | 加“0x5D06 是查询，不是写位图；路线 A 前提未闭环” |
| §9 术语 | 加 UHS-II / FD156 / HD312 / Speed A/B |
| 文末 | 新增 §10（简版），指向 218 |

### 6.3 SVG/PNG 要不要改？

**181 原图主体不需要改，只加了一行脚注。** 理由：

- 181 图讲的是 UHS-I 的两个错位（“声明≠能跑”“档位降了时钟没降”），这两块仍然正确；
- UHS-II 是第三块独立信息，硬塞进 1600×1000 的现有版式会挤压原有三块，得不偿失；
- 实际改动：181 SVG 画布从 1000 扩到 1020，底部加一行“UHS-II 是第二排触点的另一条路 —— 见报告 218 / 218 图”；PNG 已按 3200×2040 重渲染。
- UHS-II 的完整图在 `work\sduhs2\218-SD卡UHS-II.svg` / `.png`，也在 `analysis\218-SD卡UHS-II.svg` / `.png`。

---

## ⑦ 附录

### A. 关键地址/符号

| 符号 | 地址/偏移 | 作用 |
|---|---|---|
| `MD_SD1_Init_Card` | 0xD370 | 档位入口；`tbnz #6` 分叉 UHS2 |
| `MD_SD1U2_Uhs2CardCheck` | 0xE8B0 | UHS2 PHY 上电/链路训练 |
| `MD_SD1U2_Initialize` | 0x16398 | UHS2 协议初始化 |
| `MD_SD1U2_Initialize_Core` | 0x15250 | UHS2 链路上的 SD 初始化 |
| `MD_SD1U2_Configuration` | 0x15DC0 | INQUIRY/SET_CONFIG |
| `MD_SD1U2_Set_SpeedRange` | 0x16330 | ERS01.SPDR |
| `MD_SD1U2_Get_UHS2_Mode` | 0xEE08 | 双工标志 + SPDR |
| `MD_SD1U2_Get_Transfer_Clock` | 0xF9D0 | mode6 → 51610 kHz |
| `MD_SD1U2_Err_Recovery` | 0xEF18 | **空桩**（ret） |
| `Sdd_ReadWrite_sub` | 0x2DB80 | 通用读写/错误恢复 |
| 0x2D958 | — | 错误降档：改位图 + 重初始化 |
| `MD_SD1_Ctrl_Common` | 0xD660 | `gSD1_Available_Mode = cfg[0]` |
| `gSD1_Available_Mode` | `.data+0x20` | 默认 `0x7F`（bit6 开） |
| `gSD1_Max_Clk` | `.data+0x14` | 默认 51610；UHS2 成功再写 51610 |
| `gSD1U2_Speed_Range` | `.data+0x31` | 默认 1（Speed B） |
| `gSD1U2_Detect_time` | `.data+0x2C` | 6 |
| `gSD1U2_Duplex_Mode` | `.bss+0x4F8` | 0 / 0x400000 |
| `io_sd_ch1_uhs1_virt` | `.bss+0x530` | 0x19820000, 0x254 |
| `io_sd_ch1_uhs2_virt` | `.bss+0x538` | 0x19828000, 0x324 |
| `io_sd_ch2_uhs1_virt` | `.bss+0x6E0` | 0x19824000, 0x254 |
| `io_sd_ch2_uhs2_virt` | `.bss+0x6E8` | 0x1982C000, 0x324 |

### B. 证据清单（文件:行）

- `work\unpacked\kernel\modules\sdd.strings.txt:802-820` — `SDIO1 initialize(UHS2)..`、`UHS2 detect time`、`PHY Init Timeout`。
- `sdd.strings.txt:1629/1643/1660` — `Media_Custom_SD_Set_Clock_Uhs2`、`MD_SD2U2_Get_UHS2_Mode`、`Media_Custom_SD_Get_Clock_Uhs2`。
- `sdd.strings.txt:1677` — `addr_rng_uhs2_reg_phys`。
- `sdd.dis:15782-16038` — `MD_SD1_Init_Card` 的 UHS2 分叉。
- `sdd.dis:17643-18075` — `MD_SD1U2_Uhs2CardCheck`。
- `sdd.dis:27288-27572` — `MD_SD1U2_Initialize`。
- `sdd.dis:27255-27286` — `MD_SD1U2_Set_SpeedRange`。
- `sdd.dis:18077-18093` — `MD_SD1U2_Get_UHS2_Mode`。
- `sdd.dis:19050-19168` — `MD_SD1U2_Get_Transfer_Clock`。
- `sdd.dis:56671+` — `Sdd_ReadWrite_sub`；0x2D958 错误降档。
- `sdd.dis:30377+` — `MD_SD_Ctrl_Common` → `MD_SD1_Ctrl_Common`。
- `sdd.dis` 0x170D8-0x17160 — SD1 `__ioremap(0x19820000/0x19828000)`。
- `sdd.dis` 0x24078-0x24100 — SD2 `__ioremap(0x19824000/0x1982C000)`。
- `research\oss\S5M2X\linux\linux-4.19.124\drivers\mmc\host\sdhci-milbeaut.c:70-110` — SD40 寄存器定义（SRS09..SRS17、ERS01_SPDR）。
- `sdhci-milbeaut.c:1202-1236` — `"uhs2"` / `"uhs2_sn"` / `"sd40_enable"`。
- `sdhci-milbeaut.c:1055-1068` — M20V_SD30/SD40 compatible 表。
- `drivers/mmc/host/Makefile:12` — `sdhci-uhs2.o` 编入 `CONFIG_MMC_SDHCI`。
- `drivers/mmc/core/uhs2.c:817-820` — Speed B 标志。
- `include/linux/mmc/uhs2.h:273-274` — `UHS2_RCLK_MAX/MIN`。
- `work\unpacked\dtb\devicetree.dts:514-525` — mmc0 节点（3.0/SDR25）。

### C. 未闭环 / 待实测

1. **实际协商到 FD156 还是 HD312**：读 `gSD1U2_Duplex_Mode`（`.bss+0x4F8`）和 `ERS01` bit6；或用已知 HD312 卡跑大于 160 MB/s 的顺序读。
2. **UHS2 错误是否真的走 0x2D958**：用 181 §8 路线 B 的计数器打点，或在 `Sdd_ReadWrite_sub` 错误分支加计数器；确认 demote 后的 `gSD1_Available_Mode` 值。
3. **demote 后是否能恢复**：重插卡 / 重新 open / 重载模块，分别读 `gSD1_Available_Mode`；确认是否有未发现的恢复路径。
4. **0x5D06 的 dfs 用法**：反汇编 `dfs` 0x4105CC 之后，看它是否读第二 u32、是否用返回值做档位决策；确认 181 路线 A 的替代入口（可能是 0x5D13/52 字节）。
5. **137 MB/s 的测试条件**：卡型号、读/写、文件系统、缓存；确认不是缓存命中。
6. **两槽同时插 UHS-II 卡**：是否都进 mode 6；`pvc_dfs_lock` 下 UHS2 初始化是否串行（推断是）。

### D. 术语

| 词 | 意思 |
|---|---|
| UHS-II | SD 4.x 的第二套接口：第二排触点、2 条差分 lane、RCLK 26/52 MHz |
| FD156 | UHS-II 全双工 156 MB/s（Speed A，1.56 Gbps/lane） |
| HD312 | UHS-II 半双工 312 MB/s（Speed B，3.12 Gbps/lane） |
| Speed A/B | UHS-II PHY 的两档速度范围（26/52 MHz RCLK） |
| SD40 macro | M20V 里的 UHS-II 控制器宏（SRS/ERS 寄存器组） |
| mode 6 | sdd.ko 内部“UHS-II 档”，不是 CMD6 access mode 6 |
| 位图 | `gSD*_Available_Mode`，bit N=1 表示允许内部 mode N |
| tuning | UHS-I 高速档的 8 次 CMD19 采样相位训练；UHS-II 不做 |
| demote | UHS2 出错后，通用降档把 bit6 清掉、退回 UHS-I 的行为（本文新发现） |

---

**最后一句：**

UHS-II 不是“SD 卡的另一个传说”，它是这台机器的第二排触点、两套 `0x1982xxxx` 寄存器、196 个 `MD_SD*U2_*` 函数；之前没讲，是因为分析只盯着 UHS-I 的 5→0 阶梯。补上之后，181 的“换 UHS-II 卡”才真正有依据——但也多了一个新坑：**UHS2 一旦出错，可能被自己的降档逻辑静默踢回 UHS-I。**
