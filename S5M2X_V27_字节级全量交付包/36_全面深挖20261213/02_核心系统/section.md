# 02-core · WF03/WF04/WF14 深挖（S5M2X V2.7）

> 对象：LUMIX DC-S5M2X（MC8223X）V2.7.4，`fw/S5m2XV27.bin`（179,207,168 B）。
> 范围：WF03 内存与地址空间、WF04 时钟/复位/电源/中断/GPIO、WF14 RTOS 内核与服务（T-Kernel/SVC/IPCU）。
> 方法：**纯离线只读**。直接读 `work/compress_pr_app.bin`、`work/unpacked/rtos/rtos.bin`、
> `work/sdlogic/upd_v27_plain/01_loader1.bin`、`work/unpacked/dtb/devicetree.dtb`，并用
> capstone 5.0.7 定点反汇编；另用本地 GPL 内核源 `drivers/clk/clk-milbeaut.c`（M20V）作寄存器语义交叉核对。
> **未连接相机、未启动 QEMU/模拟器、未联网、未改任何固件包/镜像/共享文件。**
> 地址口径：`file`=组件内偏移；app `VA=file+0x1_1CA36000`、RTOS `VA=file+0x1_0F926000`、
> loader1 `VA=file+0x081FF800`（file 0x800 → PA 0x08200000）；`PA=VA+0x3_00000000`；低 4 GiB MMIO 用 `0x0xxxxxxxx`。
> 等级：**◆** 字节/指令直证（含由直证字节+Bootloader 表+GPL 公式确定性计算）｜**◇** 强推断｜**○** 未闭环。

## 0. 一句话结论

1. **T2 的两个含义被彻底分开**：`PA 0x4_AC000000` 的 9×8 B **IPC 共享内存描述块**（T2-IPC，loader1 0x08200464 写）
   与 loader1 SRAM 里的 **misc_top 写表 T2**（0x0820D410，207 项）是两件东西；443 原文同名，已在本册改正。
2. **WF04 的“PMIC 型号/地址”仍是 ○**，但**“PMU 电源域控制”已全链直证**：loader1 19 项 PD 名单 + ON/OFF 掩码 +
   `0xAA00|flags` 命令 + ACK 轮询；运行期 `DD_PMU_PD_On/Off` 共 **25 个静态调用点、14 个不同 PD**（比 443 日志版 8 个 PD 更全）。
3. **CCU 活频率**：PLL 由 bootloader 固定（T1 表可读），本册给出 **PLL7=196.608 MHz、PLL1-2=2.4 GHz、PLL1-3=1.6 GHz、
   PLL5-2=2.16 GHz** 的确定性计算值；真正“CPU/总线当前频率”仍需运行期读监视寄存器（○）。
4. **IRQ 两层表已从“结构”推进到“数据”**：RTOS 静态 **448×0x38 B** INTID 描述符表全量解出（flags 恒 0x20001、
   118 项跳过、330 项安装、313 项带 callback、每 INTID 一条 0xF0 B app 句柄）；app 安装器与 GIC 编程
   （IGROUPR + **IROUTER**）逐指令直证；`0x117D2A850[INTID]` 二级表仍是运行期 BSS（○）。
5. **WF14 的 SVC 面已量化**：146 站（#6×86/#8×52/#4×4/#7×3/#9×1）、87 携码站、84 个有效 `0x80MMFF00`
   服务码（参数 0–5）、127 项功能表、分发边界 `0xFFFF807E`。
6. **“IPC 邮箱 0x38B 消息”勘误**：实际是 **0x38 B（56 字节）的 `ipcu_mng` 消息头**（mode/src_ch/dst_ch_bit/
   dst_ch_num/data[36]/data_size），不是 0x38B；443 §20 的“448 项 × 0x38B”是 `448 × 0x38 B` 的排版粘连。
7. **T-Kernel 任务面**：B 表 127×0x68（126 任务 + KEY）全量解析；126/126 入口在 app；任务栈合计
   **1,046,528 B**（443 的 1,047,552 B 含 KEY 哨兵 1,024 B，已勘误）；TCB 池 0x4_17D7D2B0 仍为运行期对象（○）。

## 1. 输入工件与 SHA-256（全部本地只读）

| 组件 | 路径 | 大小 | SHA-256 前 16 位 |
|---|---|---:|---|
| app（compress_pr 解压） | `work/compress_pr_app.bin` | 36,160,000 | `75a4946f2b762f0b…` |
| RTOS（program#0） | `work/unpacked/rtos/rtos.bin` | 1,726,976 | `d5560d157761dd32…` |
| loader1（UPD 记录解密后） | `work/sdlogic/upd_v27_plain/01_loader1.bin` | 131,072 | `f2fd6cd3d04f30e4…` |
| DTB（program#4） | `work/unpacked/dtb/devicetree.dtb` | 26,624 | `d7d5db723a62833f…` |

loader1 的 payload（file 0x800 起，129,024 B）与 `work/smcentry/bootmon_27_full.bin` 逐字节相同
（SHA-256 `382274de…`），即“loader1=EL3 bootmon”这一口径在本机可复算。

复跑：

```bash
cd analysis/443-deep-data/02-core/evidence
../../../../.venv-mac/bin/python build_evidence.py   # 生成原始提取 CSV/反汇编
../../../../.venv-mac/bin/python build_artifacts.py  # 生成 rows.csv / relations.csv / graph.json
cd .. && <workspace>/.venv-mac/bin/python qa.py   # 期望 FAIL 0
```

---

# WF03 · 内存与地址空间

## 2. 地址空间账本（本册复算）

| 区间（PA） | 大小 | 对象 | 写入者 | 证据 |
|---|---:|---|---|---|
| `0x4_00000000` | 1.5 MiB | 程序表/保留 | loader1 | R443 §3 |
| `0x4_00180000` | 309,248 B | U-Boot | 后续 loader（T1 #2 记录目标；loader1 0x082020A8 只消费 T1[0]，T1[1..7] 消费者 ○；C24） | HW-9015 |
| `0x4_00200000` | 5,625,856 B | gzip kernel | 后续 loader（T1 #3 记录目标；同上，C24） | HW-9016 |
| `0x4_01290000` | 26,624 B | DTB | 后续 loader（T1 #4 记录目标；同上，C24） | HW-9017 |
| `0x4_012A0000` | 3,497,984 B | rootfs0（slram0） | 后续 loader（T1 #5 记录目标；同上，C24） | HW-9018 |
| `0x4_016A0000` | 19,226,624 B | rootfs1（slram1） | 后续 loader（T1 #6 记录目标；同上，C24） | HW-9019 |
| `0x4_03700000` | **160 MiB** | Linux `/memory` 窗口 | DTB | HW-9022 |
| `0x4_0F926000` | 1,726,976 B | RTOS 镜像 | loader1（T1 #0） | HW-9020、HW-9024 |
| `0x4_1464EE20` | 57,587,664 B | RTOS BSS | RTOS 启动清零 | HW-9025、HW-9026 |
| `0x4_1CA36000` | 36,160,000 B | compress_pr（app） | loader1/RTOS | HW-9029 |
| `0x4_AC000000` | 72 B | **T2-IPC 描述块** | loader1 0x08200464 | HW-9001…9011 |
| `0x4_AC100000` | 768 KiB | IPC buf | loader1（T2 字段） | HW-9003/9004 |
| `0x4_AC1C0000` | 96 B | IPC sync | loader1 | HW-9005/9006 |
| `0x4_ACF08000` | 1.5 MiB | audio PCM 环 | loader1 | HW-9009/9010 |
| `0x4_C27E0000` | 180 MiB | video 帧环 | loader1 | HW-9007/9008 |
| `0x4_17D7D2B0` | — | TCB/栈池（运行期） | RTOS | SW-9010（○ 运行期） |

**注**：DTB 无 `reserved-memory` 节点；Linux 只拿到 `0x4_03700000+0x0A000000` 的 160 MiB 窗口，
其外（含 RTOS/app/共享环）全靠 loader1 直写 PA，不受 Linux 管理 ⇒ 443 中“CMA 在 0x4_0C800000”之类
内核日志口径不在 DTB，属运行期 Linux 自管（WF15 域，本册不展开）。

## 3. T2-IPC 描述块（`PA 0x4_AC000000`，9×8 B）

loader1 函数 `0x08200464`（file 0xC64）在 eret 前逐条 `str` 写入 9 个字段，最后 `dsb sy`：

| # | 偏移 | 值 | 语义 | 消费者 |
|---:|---|---|---|---|
| 1 | +0x00 | `4` | 描述块版本/头（消费者未定位） | — |
| 2 | +0x08 | `0x4_AC100000` | IPC buf 地址（768 KiB） | ipcufs/跨核消息搬运（◇） |
| 3 | +0x10 | `0xC0000` | buf 大小 | 同上 |
| 4 | +0x18 | `0x4_AC1C0000` | IPC sync 地址（96 B） | 同上 |
| 5 | +0x20 | `0x60` | sync 大小 | 同上 |
| 6 | +0x28 | `0x4_C27E0000` | video 帧环地址 | VCL/显示（◇） |
| 7 | +0x30 | `0xB400000` | video 环大小 180 MiB | 同上 |
| 8 | +0x38 | `0x4_ACF08000` | audio PCM 环地址 | AUD（◇） |
| 9 | +0x40 | `0x180000` | audio 环大小 1.5 MiB | 同上 |

**DTB 侧消费者**：`/shared_commem` 的 8 个属性值 = **字段地址**（`buf-addr=0x4AC000008` … `audio-size=0x4AC000040`），
不是字段内容；`status="disable"`。`/snipcufs_rtos@0` 的 `reg=<0x4 0xac000008 0x1000>` 把 T2 所在 4 KiB 页
注册给 Linux ipcufs（kallsyms 有 `sn_ipcufs_probe`/`ipcufs_transfer` 等，◆）⇒ **唯一可静态确证的 T2 消费者**。

另有两条与本块同函数的小动作（易被漏读）：`dsb sy` 后 `memset(0x0840FFF0, 0, 16)`（HW-9012），
以及同一函数前段 `0xD151014[12:10] → 0x0DFF4004` 的 boot-latch（HW-9114）。

## 4. PA/VA 规则与勘误

- 规则：`PA = VA + 0x3_00000000`。直证：RTOS 加载 PA `0x4_0F926000` / 链接 VA `0x1_0F926000`（HW-9020）；
  app 链接 VA `0x1_1CA36000`（HW-9029）；T2 字段地址在 DTB 中以 `0x4_AC000008` 出现（HW-9013）。
- **勘误 HW-9030**：02-hw 原文“VA `0x1_00000000–0x1_40000000` 映射 PA `0x4_00000000–0x7_00000000`（2 GiB 窗口）”
  算术不自洽：VA 跨 `0x40000000`（1 GiB），PA 跨 `0x3_00000000`（3 GiB）。按 `PA=VA+0x3` 应为
  **PA `0x4_00000000–0x4_40000000`（1 GiB）**；真实页表窗口上限仍需运行期读 TTBR/TCR（○，HW-9031）。
- **澄清 HW-9032**：T1/T2 存在两套同名不同物：
  - T1 = loader1 SRAM 写表：`0x0820CFF0`（file 0xD7F0，122 项），T2 = `0x0820D410`（file 0xDC10，207 项）——本文 §5.1；
  - `09d-boot` 的 T1 = program 8×32 B 子镜像表（NAND 0x80000）、T2 = PA `0x4_AC000000` IPC 描述块——本文 §2/§3。
  引用时必须带基址，否则“T2 写了什么”会得到完全不同的答案。

---

# WF04 · 时钟、复位、电源、中断、GPIO

## 5. loader1 的两张写表（bootloader 交付的硬件初态）

### 5.1 T1（122 项 `{u32 addr; u32 value}` @file 0xD7F0，指针 literal file 0xD7E8 → `0x0820CFF0`）

| 目标块 | 项数 | 明细 |
|---|---:|---|
| CCU 窗口 `0xD152000–0xD154FFF` | **103** | CLKSTOP 42 项（21 寄存器×2 遍）、CLKSEL 14、PLLCNT 13、CRDMN 13（`0xD154110..0xD1541D0`）、其它 21（`0xD152080/084/100/104/300/400/500/504/508`、`0xD153000/004/040/080`、`0xD154030/240..248/340..348`） |
| PMU/TOP `0xDFFE0xx–0xDFFE3xx` | 19 | `0xDFFE100/110/130/140/150` 等（时钟监视/分频值） |

应用器 `0x082016A8` 的特殊处理（◆，本册逐指令复核）：
- `PLLCNT1/3..15` **不立即落寄存器**，先写 SRAM 影子区 **`0x08400238+`**（注意：R443 §9.1 写的
  `0x08401238` 偏 0x1000，已勘误 HW-9113），遇到末项（PLLCNT15/`0xD1520C0` 路径）统一回填并延时 100 µs；
- 遇 `0xD153000` 先等 `[0xD153080]&7==0`；遇 `0xD154030`/`0xDFFE030` 等 bit0 清零（HW-9112）；
- 两次遍历：①先逐项停钟（CLKSTOP 首遍 `0x30F0F/0x3303FFFF/0x0FFFFFFF…`）②再写终值。

### 5.2 T2（207 项 @file 0xDC10，指针 literal file 0xDC08 → `0x0820D410`）

| 目标块 | 项数 |
|---|---:|
| misc_top `0xD150000–0xD151FFF` | 183 |
| PMU/TOP `0xDFFxxxx` | 24 |

应用器 `0x08201604`（通用 `{addr,value}` 应用器，读到 addr==0 结束）在结束时清 `0x0E006000` 与 `0x0DFF7800`
（后者疑 DDR 训练完成门，◇）。

## 6. PMU 电源域（PD）全链

### 6.1 boot 期（loader1 0x082016A8，◆）

1. 栈上写 **19 项 PD 名单**：`{3,4,5,8,0xA,0xC,0xE,0xF,0x10,0x14,0x15,0x16,0x17,0x18,0x19,0x1A,0x1B,0x1C,0x1D}`；
2. 写顺序表 `0x0DFFF080..0x0DFFF09F` = 字节恒等 `0x00..0x1F`；
3. 写 ON 掩码 `[0x0DFFF020] = 0x203 & ~status`（只 PD0/1/9：SDRAM PHY×2 + STAT_SRD）；
4. 写 OFF 掩码 `[0x0DFFF040] = status & 19PD_mask`；
5. 通路使能 `[0x0DFFF010] = 0x30`；命令 `[0x0DFFF000] = 0xAA00|flags`；
6. 轮询 `([0x0DFFF00C] & 0x30) == flags<<4`（1 s 量级），成功后 `[0x0DFFF010] = 0x30`。

### 6.2 运行期（DD_PMU + 25 个静态调用点，◆）

| API | file | 行为/要点 |
|---|---:|---|
| `DD_PMU_Get_Status(pd)` | 0xAF3510 | pd>0x1F→`0x00020001`；读 `0x0DFFF018` bit[pd] |
| `DD_PMU_PD_Off(pd)` | 0xAF3610 | OFF 掩码→bit5→`0xAA02`→轮询 bit5；错误 `0x00020013`/`0x00020002` |
| `DD_PMU_PD_On(pd)` | 0xAF38B0 | ON 掩码→bit4→`0xAA01`→轮询 bit4；PD25/26 取 XM6+ELF 双信号量 |

**静态调用点（本册逐点反汇编取 w0）**：

| API | 调用点（app file） | PD |
|---|---|---|
| PD_On（12） | 0x525E1C, 0xBD4F64, 0xE11154, 0xE11250, 0xE1134C, 0xE11488, 0xE115D8, 0xE1171C, 0xE11804, 0xE118AC, 0x1037AE0, 0x1044208 | 25, 4, 15, 8, 12, 3, 14, 5, 16, 10, 20, 27 |
| PD_Off（13） | 0x526070, 0x6F06D8, 0x7720E8, 0xE12D2C, 0xE12E38, 0xE12EE0, 0xE12F88, 0xE13030, 0xE13120, 0xE131C8, 0xE132B0, 0x1037AF0, 0x104413C | 25, 26, 26, 16, 15, 14, 12, 10, 5, 8, 3, 20, 27 |

PD 名称表（app file 0x1D2D258，32 项）：PD3=LTM1,TDNR1；PD4=B2B0(ELF)；PD5=SRO1,B2B1,B2R1；PD8=B2B1(ELF)；
PD10=IPU_DCE0/1；PD12=R2Y1；PD14=RAW；PD15=HDR；PD16=Bayer-Comp.Decomp；PD20=DISP_CORE1；PD25/26=DSP-XM6 CH0/1；PD27=CNN。
与 443 “板级 PD3/5/8/10/12/14/15/16（8 个）”相比，静态调用面多出 **PD1/4/20/25/26/27** ⇒ 旧结论是子集，不是全集。

### 6.3 PMIC（负结果，型号/地址仍 ○）

| 检查 | 结果 |
|---|---|
| DTB 131 节点 | `pmic`/`regulator` 节点 **0**（dtb_pmic_negative.txt） |
| app/RTOS 字符串 | `PMIC/BD7/BD9/MAX/RT5/TPS/ISL/BQ/PCA/regulator` 全 0（RTOS 只命中 `PMUCRSC` 自身） |
| loader1 | 电源初始化只写 `0x0DFF` 块，**不访问任何 I2C 控制器** |
| 唯一 7-bit 地址 | I3C_1 上 `usbcclogic@1d` = 0x1D（DTB） |
| PMIC 型号/7-bit 地址 | **○**：若真机有外置 PMIC，只能挂 sub-Micon 私有总线（UART 侧），静态固件不可见 |

## 7. CCU（`0xD152000`，窗口 0x3000）与活频率

- DTB `/soc/clk@d152000`：`compatible="socionext,milbeaut-m20v-2-ccu"`，clocks=`UCLKXI/AUMCLKI/GENCLK`；
  固定时钟 `uclk48xi=48,000,000 Hz`（`0x02DC6C00`）等。
- 全部 CCU 初态由 loader1 T1 表交付（103 项，§5.1）；Linux clk 驱动按 **fixed-factor** 处理 PLL
  （GPL 源注释：“PLLs are set by bootloader”）。
- 由 T1 字节 + GPL 公式确定性计算（◆）：

| 时钟 | 依据 | 计算值 |
|---|---|---:|
| PLL7 | `PLLCNT3=0x0`，`(>>16)&7=0`；GPL `m20v_pll7rate[0]` | **196,608,000 Hz** |
| PLL1-2 | `uclk48xi/2 × 200/2` | **2,400,000,000 Hz** |
| PLL1-3 | `uclk48xi/2 × 200/3` | **1,600,000,000 Hz** |
| PLL5-2 | `PLLCNT3.bit5=0` ⇒ 父 `uclk/2`、`×180/2` | **2,160,000,000 Hz** |

- RTOS 时钟“监视读”函数 4 个（file 0x1D100/130/160/190）：base literal `0x0DC00000`→`+0x3FC000`，
  读 `0x0DFFE100/110/140/150`，`rate = 100,000,000 / ((reg&0xFF)+1)`（◆）。
- **边界**：以上是“bootloader 交付态/静态可算值”；CPU/总线**当前频率**、DVFS 档位、门控实时开关
  仍需运行期读 CCU/监视寄存器（○，HW-9187）。443 的“CCU 活频率 ○”本册只能收窄到“PLL 部分已定”。

## 8. 复位 / GPIO

| 项 | 值 | 证据 |
|---|---|---|
| 复位控制器 | `0x1BA00200`（0xE00）+ `0x1BB00E00`（0x80）；12 个 reset ID（PCIE/NETSEC/USB/NAND/EMMC） | DTB + GPL reset-milbeaut（R443 §6.2） |
| CHIPTOP RESSIGT0 | `0xD1501AC` bit15 `EMMEINTS`（eMMC 复位） | R443 §6.2（◇） |
| 主 pinctrl | `0xD151000`(0x1000) + `0xC86F000`(0x1000)；22 banks×16 pin | DTB（HW-9190） |
| PMC pinctrl | `0xDFFB000`(0x1000) + `0xDFF3000`(0x1000)，status=disabled | DTB（HW-9191） |
| I3C_1 | `0xDFF7400`，IRQ 241，子节点 usbcclogic@1d（0x1D） | DTB（HW-9192/9214） |

## 9. 中断：两层表 + 安装链 + GIC 路由（本册核心增量）

### 9.1 静态数据（全部 ◆）

- **INTID 描述符表**：RTOS file `0x1866F0`（VA `0x1_0FAAC6F0`）**448 项 × 0x38 B**（INTID 0..447；
  file 0x1866F0–0x18C8F0）。每项 7×u64：
  `+0x00 intid|hi<<32`、`+0x08 flags`、`+0x10 handler`、`+0x18 cpu_mask`、`+0x20 q20`、`+0x28 extra`、`+0x30 callback`。
- 全表 `flags=0x20001`（bit0=写二级表、bit17=CPU 私有）；`handler` 448/448 非 0 且全部落在 app 区。
- **118 项** `q0` 高位=1（即 entry 第 5 字节=1）⇒ app 安装器跳过；**330 项**被安装。
- `cpu_mask` 分布 0/1/2/3 = 295/71/37/45；`extra(+0x28)` = 0/1/2/3/4 = 41/21/119/185/82（语义 ○）；
  `callback(+0x30)` 非 0 = **313** 项，全部为 app 内 16 B thunk（`0x10CC800+n*0x10`）。
- **每 INTID 一条 0xF0 B 句柄记录**：app `0xBB5F80 + i*0xF0`（448 条，止于 0xBD0380）。
  每条 = `[0x00] 尾部 0x30 B`（`mov w0,#INTID+1 → bl 0xBD0380` 查表 → 取 entry+0x30 callback → `blr`）
  + `[0x30] 0xC0 B FP/SIMD 上下文保存/恢复`；`handler[i] = 0x1_1D5EBFB0 + i*0xF0`。
- **app 侧查表函数** `0xBD0380`：`cmp w0,#0x1BF`（448 上限）、`madd base+idx*0x38`、复制 0x38 B；
  base literal app file `0xBD03D0 = 0x10FAAC6F0`（= RTOS 表 VA，◆ 交叉验证）。

### 9.2 安装链（◆ 逐指令）

```
app external_irq init（app file 0xBB5D80）
  loop i=0..0x1BF (448)
    descriptor_lookup(i, sp+0x48)          ; 复制 entry[i] 0x38 B；返回 0
    ldrb w1,[sp+0x4C] ; eor w1,#1          ; entry+0x04 字节（=q0 高位）
    if rc==0 && that byte==0:              ; 只安装 330 项
       desc->cpu_mask = {1,2,4,8}[entry+0x18]
       STG 0x1178B6EF8[i] = 0（清运行期表）
       bl app 0x8FC  → rtos 0x10F9595C0 → SVC#6 code 0x80430200 → rtos 0x10F97FFD0
       (irq_attach: 0x117D2CA98[i]=0x10F95A190；flags bit0 时 0x117D2A850[i]=handler)
       后续 app 0x11D5EBD20 / 0x11D5EBC20 等门控（+0x20 位）
app GIC program（app file 0xBB5E80）
  GICD_IGROUPR0（GIC base 0xD000000 + 0x80 + (intid>>5)*4，bit=intid%32）
  GICD_IROUTER[intid]（0xD006000 + intid*8）= 目标 CPU affinity
```

- RTOS 侧两级表（引用 34-irq-installer/453 E34，本册复核语义一致）：一级 `0x117D2CA98[INTID]` 恒为默认分发器
  `0x10F95A190`；二级 `0x117D2A850[INTID]` 才是设备 handler；容量 1024 项（`memset 0x2000`）。
  两级表都在 RTOS BSS（运行期安装，静态镜像无值）。
- **勘误 HW-9215**：443 §20 的“448 项 × 0x38B”应读作 **448 × 0x38 B**；0x38B 不是任何消息长度。

### 9.3 MCE / IRQ 语义边界

- `MCEIS0..23` 记录（rtos file 0xA58B0，24×0x28）：class=0x41、u1=0x1000、u2=0x80、name、`+0x18` seq=30..52
  （MCEIS23=0xFFFFFFFF）⇒ `+0x18` 是 **1 基 IM 对象序号，不是 INTID**（HW-9210，勘误 453 E32）。
- INTID 30..53 的默认描述符项确实存在（handler 全在 app），但 `+0x30` callback 在 30..33 为 0、34..41 指向
  SDC 类 demux `0x11D534A80`、43..50 指向 `0x11D529060`、51..58 指向 `0x11D528F30` —— 无字节证据证明这些项
  就是“MCE 通道”。**MCE 真实 ISR / INTID 语义仍为 ○**（HW-9211）；解锁需运行期读 `0x117D2A850[30..53]`。

### 9.4 NoC 可达性（保持 453 结论并补证据）

- RTOS NoC init 6 条 12 B 记录 @file 0x130C58：`{bid,win0,win1}`，bid=`0x16/0x63/0x6B/0x4D/0x3E/0x27`，
  窗口值集中 `0x110FFF/0x110080/0x110020`（fw 窗口候选，◇）。
- app 侧 NoC **不可达**（负结果）：127 模块分派表无 NoC API，app 内无 NoC range/bank 写者（453 E33 一致）。

---

# WF14 · RTOS 内核与服务

## 10. T-Kernel 任务派发表（B 表，126 任务 + KEY）

| 项 | 值 | 证据 |
|---|---|---|
| 表基址/步长/条数 | rtos file `0xA9B00`，0x68 B，**127 条** | SW-9001 |
| 字段 | `+0x00 entry VA` / `+0x08 itskpri` / `+0x10 stack` / `+0x40 name[8]` / `+0x48 TID` / `+0x50 namepool` / `+0x60 attr` | SW-9001 |
| 入口分布 | 126/126 在 app（compress_pr），0 条在 RTOS/postboot | SW-9002 |
| 栈合计 | 126 任务 **1,046,528 B**；连 KEY 哨兵 1,024 B 为 1,047,552 B（**443 把哨兵算进合计**，勘误 HW/SW-9005） | SW-9005 |
| TID | 3..135（126 任务），KEY = −1 | SW-9009 |
| attr | `0x1041`×124、`0x21041`×2（IPCUR23/IDLE0）、0×1 | SW-9006 |
| 代表项 | AUD_IN TID3 pri27 stack 0x3000 entry `0x11D3E1DD0`；IPCUS0 TID79 pri60 entry `0x11D4EC900`；IPCUR0 TID103 entry `0x11D4EC7D0` | SW-9003/9004/9007/9008 |

TCB 池（`0x4_17D7D2B0`，508×0x150）与任务栈池是运行期 BSS 对象，静态镜像不可读（○，SW-9010）；
但 BSS 边界本身有静态字面量：rtos file 0x1E0=`0x1_1464EE20`、0x1E8=`0x1_17D3A5F0`（◆，HW-9025/9026）。

## 11. SVC 服务面（`0x80MMFF00`）

| 项 | 值 |
|---|---|
| SVC 站 | **146**：`svc #6`×86、`#8`×52、`#4`×4、`#7`×3、`#9`×1 |
| 携码站 | **87**（#6×86 + #9×1）；其中 **84 个有效码**、3 个死桩（`0x01000311`/`0x00210301`/`0x10000109`） |
| 服务码格式 | `bit31=0x80` 前缀；`[30:16]`=功能号 0..0x7E；`[15:8]`=参数个数 0..5；`[7:0]`=0 |
| 参数分布 | 2 参×39、1 参×33、3 参×5、0 参×4、4 参×2、5 参×1（共 84 码） |
| 总派发器 | `0x10F95AE80`：读 ESR_EL1[24:0]（SVC 立即数）→ 6/7/8/9/4 分支 |
| #6 入口 | `0x10F95A6E8`：`w17=(code>>16) asr 16`；与 **`0xFFFF807E`**（rtos file 0x34CB0）比较拒绝非法码；`and #0x7FFF` 取功能号 |
| 功能表 | `0x10F95A2F0`（rtos file 0x342F0），**127×8 B**，索引 0..0x7E；0x7F 会读进入口字节故非法 |
| app 侧 | app 内**无 `svc #6`**；app 对 RTOS 区 **0 个直接 BL**（243,142 个 BL 站全查）⇒ 跨镜像调用经函数指针/桩（运行期绑定） |

> 与 443 对照：443 §8.2 的“146 站/84 有效码/52 个被调码/676 次调用”口径一致；本册补上
> **参数个数分布**、**`0xFFFF807E` 边界字面量地址**、**app→RTOS BL=0 的负结果**。

## 12. IPCU 邮箱：0x38 B 消息（“0x38B”勘误）

### 12.1 消息结构（`ipcu_mng`，0x38 B）

| 偏移 | 宽 | 字段 | 校验/取值 |
|---:|---:|---|---|
| +0x00 | 4 | mode | ≤4 |
| +0x04 | 4 | src_ch_num | ≤0xF |
| +0x08 | 4 | dst_ch_bit | 16 位位图，非 0 |
| +0x0C | 4 | dst_ch_num | — |
| +0x10 | 36 | data[36] | 载荷 |
| +0x34 | 4 | data_size | ≤0x24 |

### 12.2 寄存器窗（◆）

```
window(unit,mb) = 0xC851000 + 0x100 + unit*0x1000 + mb*0x80      (unit≤2, mb≤7)
  +0x00 源通道位图（1<<src_ch，写后回读校验，失败 0x5018）
  +0x04 mode
  +0x08 发送触发（DD_IPCU_Start 写 1）
  +0x10 目的通道位图
  +0x20 目的通道号
  +0x30 ACK 位图 / +0x38 已收通道位图（接收路径，◇ 未逐指令复读）
  +0x40..0x63 36 B 载荷（按 ceil(data_size/4)*4 拷贝）
```

另有 app 侧每邮箱运行期状态 **0x24 B**（`0x11EBAFF48 + unit*0x120 + mb*0x24`，Ctrl 每次先 memset）。

### 12.3 收发任务

| 任务 | 入口 | 行为 |
|---|---|---|
| IPCUS0..23 | app 0xAB6900（`0x1_1D4EC900`） | 组 16 B 载荷 `{u32 TID; u64 value; u32 extra}`、`DD_IPCU_Ctrl`+`Start`、死循环 |
| IPCUR0..23 | app 0xAB67D0（`0x1_1D4EC7D0`） | 等事件→读每通道 0x24 B 状态→回调数组→`DD_IPCU_Recv/Ack` |

通道映射：`unit=n//8、mb=n%8`（IPCUS/IPCUR 各 24 个），由静态 cfg 表（app 0x1EB9F438，24×4 B）直证。
**ICC/ipcufs 是另外两套机制**：ICC 8 B 头+≤128 B 载荷（Linux `/dev/icc*`）、ipcufs 28 B 描述符走
`0x4_AC000008`（T2 页）；本册只做 T2/邮箱边界，ICC 用户态协议属 WF15（不展开）。

---

# 13. 与 443 旧结论的纠正表

| # | 旧口径（443/02-hw/07-sw） | 本册结论 | 等级/证据 |
|---|---|---|---|
| C1 | 02-hw：`VA 0x1_00000000–0x1_40000000 ↔ PA 0x4_00000000–0x7_00000000（2 GiB）` | VA 跨 1 GiB、PA 跨 3 GiB 不自洽；按 PA=VA+0x3 应为 PA `0x4_00000000–0x4_40000000`；真实窗口上限 ○ | ◆ 算术（HW-9030/9031） |
| C2 | 09d-boot 与 09.2 都用“T1/T2”命名 | T1/T2 有两套同名对象（loader1 写表 vs program 子镜像/IPC 描述块），必须带基址 | ◆（HW-9032） |
| C3 | 443 §20.1：“448 项 × 0x38B” | 应读作 448 项 × **0x38 B**；0x38B 非消息长度 | ◆（HW-9195/9215） |
| C4 | 443 §9.1：PLLCNT 影子区 `0x08401238` | 实为 **`0x08400238`**（偏 0x1000） | ◆（HW-9113） |
| C5 | 443 §6.7/02-hw：PMUCRSC 只到“基址未定 ○” | 已全链直证：19 PD 名单/掩码/0xAA00/ACK + DD_PMU + 25 调用点 | ◆（§6） |
| C6 | 443 §4.4：“板级 PD 集 = PD3/5/8/10/12/14/15/16” | 静态调用面 **14 个 PD**（多 1/4/20/25/26/27），旧 8 个是日志子集 | ◆（§6.2） |
| C7 | 443 §8.2：146 站/84 码 | 一致；新增参数个数分布、`0xFFFF807E` 边界、app→RTOS BL=0 | ◆（§11） |
| C8 | 07-sw §1.2：B 表栈合计 1,047,552 | 126 任务 **1,046,528**；差额=KEY 哨兵 1,024 B | ◆（SW-9005） |
| C9 | 453 E32：“MCEIS +0x18=id” | 是 1 基 IM 对象序号（30..52），不是 INTID | ◆（HW-9210） |
| C10 | 443 §9.2：“CCU 活频率 ○” | 收窄：PLL 已可静态确定（4 个计算值），仅 CPU/总线“当前频率”仍 ○ | ◆/○（§7） |
| C11 | 443 §9.2：“T1=program 子镜像表 / T2=IPC 描述块” | 该命名与 R3 CCU 章节的 T1/T2 冲突；建议改用 T1-prog/T2-IPC 与 T1-CCU/T2-misc | ◆（§4/§5） |
| C12 | 443 §10（GPU ISR）：“448 项 × 0x38B” | 同 C3；另 entry151 逐字段与本册一致（id=0x97、flags=0x20001、handler=0x1_1D5F4D40、cb=0x1_1DB02E90） | ◆（HW-9201） |

# 14. 未闭环清单（○/◇）与下一步（均为只读，不含写入）

| # | 未决点 | 现状 | 需要的观测/证据 |
|---:|---|---|---|
| 1 | 0x117D2A850[INTID] 真实设备 handler（含 MCE 30–53） | ○ 运行期 BSS | 只读读 `0x117D2A850[0..447]`（服务模式 0x48/0x5C 页读） |
| 2 | INTID 描述符表 `extra(+0x28)`/`q20` 语义 | ○ | 对照 GIC INTID 类型（SPI/PPI/SGI/电平）与 DTB interrupts |
| 3 | PMIC 型号/7-bit 地址 | ○ | 真机板号/料号或 Micon UART 抓包（本任务禁止） |
| 4 | CCU/CPU 当前频率、DVFS、门控实时状态 | ○ | 运行期读 `0x0DFFE1xx`、CCU CLKSTOP 镜像 |
| 5 | TCB 池 0x4_17D7D2B0 逐字段（510 槽） | ○ 运行期 | 0x48 exmem 读或真机 dump |
| 6 | T2-IPC 字段 4 个环的“生产者/消费者”与 IPC 协议 | ◇ 仅地址/大小直证 | 运行期队列指针/服务模式页读 |
| 7 | NoC bank/range 寄存器地址与写者 | ◇ 453 框架 + 本册 6 条记录 | 运行期读 NoC range/bank（453 P0 清单） |
| 8 | 0x0DFFF000 命令 0xAA00/01/02 的硬件语义 | ◇ | 运行期读 ACK/PD_STATUS 变化 |
| 9 | PA/VA 页表窗口上限（TTBR/TCR 实际值） | ○ | 运行期读 TTBR0_EL1/TCR_EL1（RTOS BSS 页表不可静态读） |
| 10 | loader1 DMA 搬运 alt_start/alt_count 的消费方式 | ◇ | 反汇编 0x08205E08 深度或运行期跟踪 |

# 15. 与其他域的交叉/去重

| 交叉点 | 本册处理 | 去重建议 |
|---|---|---|
| BF/01-boot（task-1） | program 8 子镜像 load PA、loader1 主流程、T1-prog 表 | 本册只保留 WF03“内存落点”行；逐字节 loader1 细节以 01-boot 为准 |
| WF15（07-linux-debug） | ipcufs 内核驱动、ICC 用户态协议 | 本册只做“T2→ipcufs 映射”与边界，不展开用户态 |
| WF09/WF05（05-media/03-sensor-af） | video/audio 环地址、IPCUS 业务载荷语义 | 本册只给 T2/IPCU 结构与地址，业务码不展开 |
| WF06/WF17 | 0x0DFF 块兼作 TOP/PMU、EL3 写桩 | 0xDFF/loader1 属本册；EL3 写桩属 WF17 |

# 16. 产物清单

| 文件 | 内容 |
|---|---|
| `rows.csv` | **172 行 × 18 列**（WF03 37 / WF04 90 / WF14 45；◆156=90.7%） |
| `relations.csv` | **41 行** 写者→读者→条件 关系（含 WF14 12 行；旧包 WF14=0 的缺口） |
| `graph.json` | WF03/WF04/WF14 三张工作流图（节点均引用 rows rid） |
| `evidence/` | 30+ 个原始提取 CSV/TXT + `build_evidence.py`/`build_artifacts.py` + capstone 反汇编摘录 |
| `qa.py` | 18 列/枚举/rid/◆ 占比/地址回文件/证据引用/计数复算/graph/relations/sha256/合规 15 项检查 |
| `README.md` | 复跑、边界、结论索引 |

> 合规：本目录不含密钥本体/密钥指纹、相机序列号、公网 IP、口令；未上传、未修改共享文件
> （`analysis/443-S5M2X_V27_交付包/`、`analysis/443-data/`、`INDEX/TODO` 均未触碰）。
