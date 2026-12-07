# 454 · 「loader1 救砖 + USB debug + Type-C 5Gbps」说法核验

> 日期：2026-12-07｜对象：DC-S5M2X（MC8223X）V2.7｜性质：**只读静态分析 + 本地二进制实证**；
> 未连接相机、未写 flash。2026-12-07 归档发布（发布版已泛化外部来源标识）。
> 证据口径：◆ 直证（本轮反汇编/字节）｜◇ 强推断｜○ 未验证（外部单源或需真机）
> 前置：`268`（ROMMode 表）`282`（compress_pr 恢复）`298`（284 B 桩）`338`（SD/救砖复盘）
> `393`（直连通道）`414`（USB-C 调试通道）`AGENTS` 事实 #5

---

## ① 一句话结论

**这个说法把三个不同层级的东西压成了一句话，其中"loader1 里有 USB"这一条是错的。**

- **loader1 里没有任何 USB 代码**——不是"有但没启用"，是"整份 128 KiB 里连 USB 的地址数字都不存在"。
  本轮全量反汇编：741 条 `ADRP`、162 个页，命中 USB 控制器 `0x19880000` / wrapper `0x1BA60000`
  **各 0 处**；字符串 `USB/usb/DFU/dfu/download/recovery/fastboot/gadget/dwc3` **0 命中**。◆
- **有 USB 的是 BootROM（loader1 之前）**：`268` 记录的外部研究把 Mode 4 标为「USB，入口 `0x0000E518`」。○
  但 GP2（同硅片）一手证据是：BootROM **只接受签名的 SD.DAT 或 USB 镜像**才跑 EL3 代码，
  原文写"a third party recovery tool may not be possible if the camera is bricked"。◇
- **"Type-C 5Gbps" 是事实，但它说的是物理链路，不是调试能力**：那个口是 DWC3 USB3 Gen1
  （5 Gbps），在正常模式下跑的是 PTP/Storage（`04DA:2372`），在服务模式下跑的是私有帧。
  5 Gbps 只能证明"带宽够传固件"，不能证明"有一条 PC↔相机 的调试协议"。◆/◇
- **我们自己的 loader1 救砖是真的，但它走 SD 卡，不走 USB**：
  在 loader1 里加桩 → 调 ROM 的 `0xE190(2)/(3)` 从 SD 读 `SD.DAT`。`298` 已把桩和包做出来，
  压着四个 Gate（部分包接受性、boot 块写入、ROM 是否验 loader1、`0xE190` 约定）。◇/○

> **一句话：** USB 救砖只可能在 **BootROM 那一级**，而在那一级它要求签名；
> loader1 这一级根本没有 USB；我们手上真正可做的是 **SD 通道的 loader1 救援桩**。

---

## ② 说法先拆开：三句混成一句

| 听说的内容 | 归属层级 | 判定 |
|---|---|---|
| 「loader1 阶段有 USB debug 口」 | loader1（`0x08200000`，128 KiB，EL3） | ❌ **不成立**（见 ③） |
| 「Type-C 5Gbps 能连 PC」 | USB3 DWC3 物理链路 | ✅ 事实，但只在 BootROM Mode 4 或正常/服务模式有协议（见 ④⑤） |
| 「能救砖」 | 取决于镜像签名与进入条件 | ⚠️ **BootROM 那级要签名；loader1 那级走 SD**（见 ⑥） |

这三个层级在时间轴上完全不重叠：

```
上电
 ├─ BootROM（Mask ROM，不可读）        ← USB 只可能在这里（Mode 4, 0xE518）
 ├─ loader1（0x08200000, 128 KiB, EL3）← 本轮实证：0 处 USB
 ├─ RTOS / compress_pr（0x4_1CA36000） ← 服务模式私有帧 0x9B/0x9C/0x5C/0x48
 └─ Linux core3                        ← PTP / Storage（USB 5 Gbps 实测在这）
```

把"loader1"和"USB"放在一起，是因为外部材料把 **BootROM 的 Mode 4** 和
**loader1 的 284 B 桩**写在同一段里（`268` §Mode 表、`298` §3.7 最后一行
"三键同按走 Mode 4 USB `0xE518`"）。传出来就变成了"loader1 有个 USB debug 口"。

---

## ③ 本轮实证：loader1 里到底有什么外设

**方法**：`01_loader1.bin`（131,072 B）取 payload 129,024 B，基址 `0x08200000`，
用 capstone 5.0.7 **带 skipdata 全量反汇编**（越过中间 10,568 B 字面量池），
收集 741 条 `ADRP` 及其后续 `ADD` 立即数，得到代码真正构造过的完整地址；
另做 8 字节字面量池扫描和全串扫描。产物 `D:\lumix\work\usbreview\`。

**结果（◆）：**

| 目标 | 基址 | ADRP 命中 | 结论 |
|---|---|---:|---|
| USB3 控制器 DWC3 | `0x19880000` | **0** | 无 |
| USB3 wrapper | `0x1BA60000` | **0** | 无 |
| 安全处理器 | `0x19840000` | 0 | 无 |
| **Boot mode 寄存器 MDR** | **`0x15150000`** | **0** | **连"我在哪个启动模式"都不读** |
| SDHCI 槽 1 / 槽 2 | `0x19820000` / `0x19824000` | 0 / 0 | 无（与 `338` §1.2 一致） |
| eMMC | `0x19810000` | 0 | 无 |
| pinctrl | `0x0D151000` | **0** | 代码不直接构造该页（见 ③.2） |
| 时钟 | `0x0D150000` | 16 | 有 |
| NAND | `0x19800000` | 12 | 有 |
| GIC distributor | `0x0D000000` | 3 | 有 |
| SRAM | `0x08400000` | 172 | 有（栈/描述符） |

**loader1 实际只干四件事：配时钟、读 NAND、开 GIC、搬数据到 SRAM/DRAM。**
它连 UART 都不开（与 `393` §② 一致），更没有 USB——这与外部同 SoC 的独立结论完全对上（见 ⑦）。

### ③.1 字符串：0 命中

对 `USB / usb / DFU / dfu / download / recovery / fastboot / BROM / JTAG /
gadget / dwc3 / SuperSpeed / ssusb / xhci / mass / Storage` 全串扫描：**0 条**。
`414` §③④ 早先记录的"242 条字符串里 0 条 USB"由此得到独立复核。

### ③.2 附带发现：loader1 里有一张 pinmux 表，但**不含**外部方案用的那两个地址

`file 0x113f0`（VA `0x08210bf0`）起是一串 8 字节地址，紧接着前面
`file 0x113a0` 是一串 `0x3f00/0x093f/0x0001/0x013e…` 的 16 位对——典型的
**「引脚功能码 + 目标寄存器地址」配置表**：

```
pinmux 表地址段（selected）：
  0x0D151110 .. 0x0D151144   （连续 14 项，DDR +0x10 起）
  0x0D15115C / 0x0D151160 / 0x0D151164
  0x0D151210 .. 0x0D151228
  0x0DFFB100 / 0x0DFFB104 / 0x0DFFB10C
```

- 关键点：**表里没有 `0xD15101C`、也没有 `0xD151030`** —— 那正是外部 284 B 方案
  当作 "Playback / Half-Shutter 按键" 读的两个 PDR 地址。
- ⇒ `298` §3.7 的判断（"这两处大概率不是按键输入"）得到**独立加强**：
  loader1 自己的 pinmux 表只配到 `+0x110` 之后的 DDR 区，压根不碰 `+0x1C/+0x30` 的 PDR。
- 待办：这张表被哪条代码引用、写入顺序如何，本轮没跟（不属于本问题）。

### ③.3 为什么"读 pinctrl 当按键"这条路本来就悬

S5M2X 的物理按键是**副 MCU（sub-MICON）扫描后走 UART** 送给 compress_pr 的
（`214` §3.0、`236-e`）。loader1 跑在 RTOS 之前，副 MCU 还没起来，
所以 loader1 入口读 pinctrl 读到的只可能是引脚电平/锁存状态，不是"用户按了 Playback"。
本轮又证明 loader1 代码里没有构造 pinctrl 基址的 `ADRP`——两者叠加，
"用 pinctrl 判键"这条设计基本可以判死。

---

## ④ BootROM 的 USB：有，但要签名（这是"USB 救砖"唯一可能的真身）

**本地证据（◆）：**

- `00_boot.bin` = **0 B**（`MANIFEST.json` 里 `encMode: empty`）⇒ BootROM 不在 UPD 包里，无法静态分析。
- `fw/S5m2XV27.zip` 只有 `S5m2XV27.bin`，**没有 PC 端 USB 刷写工具**；
  我们见过松下的更新流程只有"SD 根目录放 `.bin` → 菜单更新"和"盲刷 `MC8223X.upd`"，两条都是 SD。◆
- rootfs 里的 USB 脚本/模块全是**正常模式**：`usbgadget` 默认 `idProduct=0x2372`、
  `g_pvc_mass_storage.ko`；没有 `emergency/download/recovery` 字符串。◆

**外部证据（○ 单源，同硅片）：**

| 来源 | 内容 | 对我们的意义 |
|---|---|---|
| `268` §Mode 表（外部材料） | Mode 2 = `0xE190(2)` SD1；Mode 3 = `0xE190(3)` SD2；**Mode 4 = `0x0000E518` USB** | 0xE518 就是 USB 启动模式的入口 |
| HYPOXIC GP2（同 SC2006 硅片） | BootROM "**requires a signed SD.DAT or USB supplied image** to run EL3 security level code"；"a third party recovery tool may not be possible if the camera is bricked" | BootROM 收 USB 镜像，但**验签**（ECDSA-P256，公钥在 eFuse Key0） |
| HYPOXIC GP1（上一代 SC2000） | 工厂 SD 路径 = **无电池 + 按住记录键 + 插 USB 供电** 触发；`SECURE.PAR` 在 GP1 上不使用 | USB/SD 工厂通道的触发方式是**硬件级**（要抢在 BROM 采样启动模式之前） |

**⇒ 结论：**

- Mode 4（`0xE518`）大概率存在，做的事是"从 USB 收一个镜像当启动介质"，这就是
  "USB 救砖"的技术真身——**它属于 BootROM，不属于 loader1**。
- 但它有三道门，我们**一道都没有钥匙**：

| 门 | 内容 | 我们的状态 |
|---|---|---|
| ① 进入 | MDR（`0x15150000`）是硬件 strap，零售机锁 Mode 7；改它要动主板 | ❌ 无 strap 表、无测试点资料 |
| ② 签名 | 镜像要松下 ECDSA-P256 签名（GP2 同族） | ❌ 无私钥；UPD 外层也是这条签名 |
| ③ 协议 | PC↔BROM 的端点/命令/分包/校验 | ❌ **零公开资料**；且 ROM 读不到（见 ⑦） |

**"Type-C 5Gbps" 在这里的作用**：只是让 Mode 4 有足够带宽传几十 MB 镜像
（USB2 480 Mbps 传 46.9 MB 要十几分钟，工厂不会这么设计）。
它是**物理层的必要条件**，不是**协议层的证据**。

---

## ⑤ Type-C 5 Gbps 到底是什么（别和 debug 混）

本地证据（◆）：

- Linux DTS：`dwc3@19880000`（`reg = <0x19880000 0x10000>`），外层 `usb31@19880000`
  （`reg = <0x1BA60000 0x20000>`），**`dr_mode = "peripheral"`** ⇒ 设备模式，不能当主机。◆
- rootfs：`venus_usb_module_para=hostmode=0`、`usbdevicestart` 用 `dwc3-milbeaut.ko hostmode=0`。◆
- 实测带宽：`12-SD卡写入慢排查.md` 记录 "USB 模式 1 | PC(Tether)（PTP，interface 6/1/1，
  **USB 5Gbps**）"——**这是正常模式 PTP，不是调试通道**。◆
- 服务模式（`04DA:2370`）跑在同一条链路上，但协议是私有的 `0x01/0x81/0x82` 帧，
  `0x9B` 读 2 B / `0x9C` 写 2 B / `0x5C` 读 1 KiB / `0x48` 读 64 位地址 4 B（`414`/`210` 真机帧）。◆
- **没有 USB-JTAG 桥证据**：DWC3 是 device-only；同硅片 GP2 的 JTAG 是**独立的 6 根 1.8 V 引脚**。◆

**⇒ 说法里的 "USB debug" 若指"USB 上的调试协议"，那我们已经有了（服务模式私有帧），
但它的天花板是"内存级读写"，**没有 halt/寄存器/断点**（`414` §⑥）。若指"loader1 阶段的
USB 下载模式"，那不存在。**

---

## ⑥ 我们自己的 loader1 救砖路线（真的存在，但走 SD）

`298` 已经把工件做到可执行，这里只复述关键判断（不重复施工图）：

```
改 0x08200000 一条：mov x0,xzr  →  b 0x08216000        （4 B）
0x08216000 放桩（8 / 96 / 172 / 284 B 七个变体）
桩里：判条件 → 切 SP=0x08410000 → blr 0xE190(2)/(3)  → ROM 读 SD 的 /SD.DAT → 0xE320 跳转
两槽都没有 → canary 检查 0x08200000 是否仍是 0x14005800 → 回正常开机
```

**四个 Gate（都没过）：**

| Gate | 内容 | 状态 |
|---|---|---|
| G0 | 官方更新器接受**单记录部分包** | ○ 未验（`266` 没测到） |
| G1 | `loader1` 单记录包被接受并写入 boot 块 | ○ 未验 |
| G2 | BootROM **不验 loader1** | ◇ 强推断（2 KiB 头无签名槽，且跨 V1.1/V2.0/V2.7 逐字节相同） |
| G3 | `0xE190` 调用约定 + 按键判据 | ○；**按键判据大概率不成立**（本轮 ③.2/③.3 加强） |

**⇒ 这条路的重心不是 USB，而是"写 loader1"这一件事**：
写 loader1 是单向门（`335`：loader1 坏 = 盲刷通道不存在），
所以 `298` 的 Stage 0→5 阶梯、`338` 的 S0' 子范围探针，都是为了**先别拿 boot 块赌博**。

---

## ⑦ 外部同 SoC 的独立结论（三条，把这条路彻底关死）

来源：外部同机型研究（私有仓库，同 SoC；只引用结论，不发布原文）。

| # | 结论 | 方法 |
|---|---|---|
| 1 | boot monitor（= 我们的 loader1）**Ghidra 反编译了全部 312 个函数**，`no 0x9B/0x9C compare and **no USB3 access**`，证明服务模式 handler 不在片上 | 全量反编译 |
| 2 | GH6 的 boot monitor **没有任何 recovery/download-mode 字符串**（只有 `ddrphy_*` / `MILBEAUT`）；`loader2/3` 在包里是空的；**download mode 只可能在未 dump 的 mask ROM 里** | 字符串 + 包结构 |
| 3 | **mask-ROM 路线被硬件重映射关掉**：ROM 在 reset 时映射到 `0x0`，启动后重映射到 SRAM，`0x0` 变成已知 trampoline 别名 ⇒ 服务模式路径读不到 ROM（"clean negative, no blind probing"） | EL3 stub 读 `RVBAR_EL3`/`SCTLR_EL3` |

**这三条合起来的意思：**

- "loader1 有 USB" —— 人家用 Ghidra 把 312 个函数全看了，**没有**。跟我们本轮的 741 条 ADRP 一致。
- "BootROM 有 USB 下载" —— 大概率有，但**读不出来**（重映射），所以**协议永远静态未知**。
- "第三方救砖工具可能不存在" —— 这是 GP2 作者的原文判断，也是我们 3 条门全空的现实。

---

## ⑧ 结论表

| 断言 | 判定 | 一句话依据 |
|---|---|---|
| loader1 里有 USB debug 口 | ❌ **假** | 741 ADRP / 162 页，USB 控制器 0 命中；字符串 0；外部 Ghidra 312 函数无 USB3 |
| Type-C 是 5 Gbps USB3 | ✅ 真 | DWC3 `0x19880000`/wrapper `0x1BA60000`，`dr_mode=peripheral`；实测 PTP 跑 5 Gbps |
| BootROM 有 USB 下载模式（Mode 4 / `0xE518`） | ◇ **很可能有** | `268` 外部 Mode 表；GP2 原文"USB supplied image" |
| 这个 USB 模式能救第三方砖 | ❌ **对我们等于关闭** | 要签名的镜像（无松下私钥）+ MDR strap 锁 Mode 7 + 协议零资料 + ROM 重映射读不出 |
| loader1 救援桩能救砖 | ◇ **机制成立、工件就绪、未上机** | `298` 七个变体 + 单记录包全绿；四个 Gate 未过 |
| 救援桩走 USB | ❌ | 走 SD：`0xE190(2)/(3)` → FAT → `/SD.DAT` → `0xE320` |
| pinctrl 判键（`0xD15101C bit7` / `0xD151030 bit2`） | ❌ **大概率不成立** | loader1 的 pinmux 表只到 `+0x110` 起的 DDR 区；按键主链走 sub-MICON UART |

---

## ⑨ 如果要继续往前走，唯一值得做的一件事

**不是去追 USB，是把 `0xE190` 这条 SD 通路的实测成本压到最低。**

`282` §7 的三步只读预检（零写入、最坏重启）今天就能做：

```
1. 0x48 探 0x4_2D0E0000 前 4 B（确认 compress_pr 载荷还在）
2. 0x5C 读 0x0840C990 的 2 KiB（loader1 头）
3. 0x48 读 0x4_00080100 的 12 B（unpacked / packed / flag）
   以及 0xD1500A0 / 0xD150000（SD 时钟门默认状态，338 §5.2 一直没读）
```

`0xD1500A0` 这一项尤其值得补：`338` 已经把"必须先解决 SD 时钟门"
降级为"待只读确认的保险"，但**一直没人读**。读一次就能决定
"将来 U-Boot 走 SD 要不要带 `gate_clk` 补丁"，零风险。

**明确不要做的：**

- 不要为了"USB debug"去改 MDR/strap（不可逆，且没有 strap 表）。
- 不要在没做 `298` 的 Stage 0/1（`lens_hist` / `loader1` identity）之前写 boot 块。
- 不要把"Type-C 能跑 5 Gbps"当成"有调试协议"的证据。

---

## ⑩ 未确认（诚实清单）

| # | 未确认 | 等级 | 怎么补 |
|---|---|---|---|
| 1 | BootROM 是否真在本机实现了 Mode 4，`0xE518` 是否真是入口 | ○ 单源 | ROM dump（已被重映射挡住）；或第二台改 strap |
| 2 | 松下是否烧了 eFuse Key0 / 是否验 loader1 | ○ | 299 的 trampoline 实验（第二台） |
| 3 | S5M2X 主板上的 MDR strap 电阻/测试点 | ○ | 拆机拍主板 + 芯片手册（没有） |
| 4 | BROM↔PC 的 USB 协议 | ○ | 静态不可得（ROM 重映射）；只能逻辑分析仪抓一次真机 Mode 4 |
| 5 | `0xE190` 入参/返回/是否返回 | ○ | ROM dump 或 EL3 stub probe |
| 6 | 官方更新器是否接受单记录部分包 | ○ | `298` Stage 0 |
| 7 | loader1 的 pinmux 表（`0x08210bf0`）被谁引用、写入时序 | ○ | 反汇编引用者（`0x08210000` 页有 26 条 ADRP） |

---

## 附录 · 本轮产物

```
D:\lumix\work\usbreview\
  scan_loader1_usb.py    第一版（线性反汇编，672 B 即中断——记录该坑）
  scan2.py               skipdata 全量版：741 ADRP / 162 页 / 目标命中表 / 字面量池 / 字符串
```

复现：

```powershell
& D:\lumix\.venv\Scripts\python.exe -X utf8 D:\lumix\work\usbreview\scan2.py
```

---

*454 完。没有连相机、没有写 flash。核心一句：USB 救砖只可能在 BootROM 那一级，
而那一级要签名、要改 strap、协议还读不出来；loader1 那一级根本没有 USB，
我们真正能做的是 SD 通道的 284 B 救援桩。*
