# 377 · S5M2X RTOS 底层机制与软件注入

> 2026-12-04｜对象 MC8223X V2.7｜◆ 直证（字节/地址可复核）◇ 推断 ○ 未决
> 性质：只读静态 + 209 模拟器（QEMU `s5m2`）；未碰真机、未写 NAND。
> 样本：`rtos_x27.bin` 1,726,976 B，SHA-256 `d5560d15…d843d7`，与 `program #0` 逐字节相同。

## ① 结论

RTOS 是**库式 T-Kernel**：内核与任务同处 EL1、任务切换是直接函数调用；1.7 MB 镜像只含内核/BSP，**业务任务全在 34.48 MB 的 `compress_pr`（416 个入口）与 postboot 模块（92 个入口）里**。加软件不必改内核，最小做法是钩应用里的常驻函数 + 用镜像内 5,568 B 代码洞。

## ② 架构

```
A53×4（AMP，非虚拟化）
core0–2  T-Kernel 1.00.01 SMP（secure EL1）      core3  Linux 4.19.124
 ├ InitTask → 510 个 TCB                          ├ U-Boot 2019.07 → kernel
 ├ 硬实时：SEN/SRO/B2B/R2Y/IPU/RSZ/JPEG/AUD       ├ rootfs×2（squashfs/SLRAM）
 ├ 核间：IPCUS/IPCUR×24（IPCU 门铃）              └ 网络/文件前端（dfs/psm）
 └ 应用：KEY/UI/AF/录像（compress_pr）
```

- 全镜像 `svc=1 / hvc=0 / smc=0 / eret=0`：无 syscall 门、无 hypervisor、任务间无 MMU 隔离（◆）。
- 内存：镜像 `0x4_0F926000–0x4_0FACBA00`；BSS/堆 `0x4_1464EE20–0x4_17D3A5F0`（54.92 MiB）；TCB `0x4_17D7D2B0`；栈区 `0x4_17E64810–0x4_19133810`；应用 `0x4_1CA36000`。

## ③ 镜像结构（入口、段、BSS、堆）

| 偏移 | 内容 |
|---|---|
| `+0x000` | 启动 stub：`mpidr&3==3`→WFE；core0 设 `VBAR_EL1=0x1_0F936800`、`SP=0x1_14660000`、清 BSS、写 `0xBEEFCAFE`→`0x0840FFF0`、`blr 0x1_0F938020` |
| `+0x10000` | T-Kernel 主体；`+0x10800` EL1 向量；`+0x12020` 内核入口 |
| `+0xA8000` | 998×0x28 中断/外设描述符（INTID 159–329） |
| `+0xC0000` | `.data`：`knl` 指针 +0xC1ED8、堆块表 +0xC08D0、AES 槽 +0xC0B90 |
| `+0x197F48` | 1730×8 B 对象名表（1572 个真名） |
| `+0x1A5A00` | 镜像尾 |

BSS **不在镜像里**：stub 显式清零 54.92 MiB；堆（MPF/MPL）就在这段内，TCB 池与栈在它之后；每核栈 `0x1_1466/67/68/690000`（间隔 64 KiB）。

## ④ 任务表与调度

- 510 个 TCB：TID1 `InitTask`（pri0，`0x1_0F988B70`）、TID2（pri5，SLog）、TID3–510 应用任务；198 命名 + 310 匿名 `TSK####`。
- TCB 步长 `0x150`：`+0x28` 入口、`+0x38` 栈大小、`+0x40` 优先级、`+0x118` 栈顶、`+0x120` SP、`+0x140` 名。
- 调度：优先级 0–125（小=高）抢占式 SMP；每核 current 数组 `0x4_17D2A638`（按 MPIDR affinity）；IRQ 由 GIC `IROUTER` 定核；帧中断 187 @60 Hz→core1。
- 关键任务：`TSK1001` pri3 `0x1_1D174110`（app 文件 0x73E110，启动任务）；`TSK1119` pri90 `0x1_1D133D50`（shell）。

| TID | 任务 | pri | 入口 | 作用 |
|---:|---|---:|---|---|
| 3 | AUD_IN | 27 | `0x1_1D3E1DD0` | 音频入 |
| 7 | SEN_TOP | 12 | `0x1_1D4C9E70` | 传感器读出 |
| 78 | JPEG | 13 | `0x1_1D4ECAE0` | 编码 |
| 79 | IPCUS0 | 47 | `0x1_1D4EC900` | 核间发送 |
| 129 | KEY | 44 | `0x1_1D535D60` | 按键 |
| 503 | IAFPTSK | 52 | `0x1_1DA79620` | AF 点 |

- 任务间通信用 T-Kernel 的 MBX（49）/DTQ（274）/SEM（438）对象，TCB `+0x18` 指向等待对象；**只有跨 OS 才走 IPCU**。
- 209 可 dump 全部 TCB/内存、下断点、单步；但 QEMU 无 sensor/ISP 模型，稳态三核 idle——能验任务表与启动 stub，不能验真实帧负载。

## ⑤ 启动链与加载地址

BootROM → **loader1**（`0x08200000`，128 KiB，EL3，全镜像无 SHA/ECDSA 常量）→ 按 program 表 8 项 DMA → **RTOS #0** → RTOS 用 LZ4 解 app（`0x1_0F9580A8`；staging `0x4_2D0E0000`→`0x4_1CA36000`，只验 LZ4 合法+长度）→ app `PSCI CPU_ON(3)` → **U-Boot** → kernel。

program 表无 magic/CRC/签名，loader1 只按 load/size/offset 搬；子镜像首尾相接、无备份表。

| # | 镜像 | load | 备注 |
|---|---|---|---|
| 0 | rtos | `0x4_0F926000` | entry 同 load，1,726,976 B |
| 1 | linux_entry | `0x4_03700000` | 空槽（size 0） |
| 2 | uboot | `0x4_00180000` | 309,248 B |
| 3 | kernel | `0x4_00200000` | gzip→13,834,248 B |
| 4 | dtb | `0x4_01290000` | 26,624 B |
| 5 | rootfs0 | `0x4_012A0000` | 3,497,984 B |
| 6 | rootfs1 | `0x4_016A0000` | 19,226,624 B |
| 7 | image7 | `0` | 303,104 B，不搬 |

- **ECDSA 不在启动链上，只在升级写入时验签**（“一层验、层层不验”）：固件里唯一可见的 P-256 验签器在 app 更新器（验签包装 `0x1_1D1FA650`、调用 `0x1_1D205148`、公钥 `0x1_1E2CCB0`），policy=`eep_fix+0x1801A`（1=跳过）。BootROM 验 loader1 只有同硅片 GP2 外部实证（◇）。

## ⑥ 加软件的三条路

| 路 | 改动量 | 持久性 | 主要风险 |
|---|---|---|---|
| A SD loader | 4 B + 1,000 B + 604 B 桩 | 仅 warm boot 会话 | 洞页 RWX 未验；模块可碰任意地址 |
| B shell 脚本 | 212 B / 4 处 | 仅本次开机 | 已实测卡死，只能拔电池 |
| C postboot/app | 4 B 起 | 冷启动仍在 | app/#0 不可救；postboot 可救 |

**A. SD loader（RTOS 内 loader）：钩现有任务 + 代码洞（最小、非持久）**

- 4 B：`0x1_1D1A6A70` 的 `str w22,[x23]`（`f6 02 00 b9`）→ `bl 0x1_1CA37BA8`（`4e 44 e2 97`）；位于按键扫描主函数，每轮扫描必过。
- 1,000 B loader 入洞 `0x1_1CA37BA8–0x1_1CA39168`（5,568 B 全零，file `0x1BA8`；前为 PLT 跳板、后接 cache 例程）；模块缓冲 4,543 B；从 SD `A:\PANALOAD.BIN` 经 `fs_open/read/close` 读入，`dc civac`+`ic iallu` 后 `blr`（x0=API 表）。
- 投送：EL3 桩 604 B→SRAM `0x0820C300`，改 SMC 派发 BL 低半字 `0x0820CC2C`（原 `0xFC64`）；2 条描述符、1,004 B。warm boot 保留、拔电池失效；洞页 RWX 未实测（先 16 B canary）。

**B. shell 自动脚本（真机已验，一次性）**

- 4 处 / 212 B：`0x4_1D133E74` 4 B `bl`→cave；cave `0x4_1CA37BA8` 172 B 垫片（`script A:\AUTO.TXT`，失败 `wait 5000` 重试×12）；串 `0x4_1CA37CC0` 32 B；`0x4_1D19A7E8` 4 B `mov w24,#3` 启 TSK1119。
- 2026-12-04 真机：两条 `wr` 均执行、文件落盘；但触发点在 shell 初始化，脚本返回后卡“请稍候”，拔电池恢复。适合开机一次性 dump，不适合常驻。

**C. 持久化（写 NAND，按可恢复性分级）**

- 首选 **postboot**（`07/09/11_postboot*_r.bin`）：LOAD 到 `0x1_1EDB6000+` 窗口，92 个任务入口在 `0x1_1EE4AB80–0x1_1FD024A0`；改一个入口或追加代码即冷启动常驻。postboot 属“可救”资源（官方 UPD/盲刷可回），安装需 policy=1 或换信任锚。
- 次选 app：416 个入口都在此，改 4 B 即常驻；但更新器在 app 内，写坏无恢复通道；`program #0` 同。仅第二机身/编程器就绪后做。
- 单改 TCB 无效：`0x4_17D7D2B0` 的 `+0x28/+0x40/+0x118` 可写，但就绪队列与栈须 `tk_cre_tsk` 建；最小做法是劫持已有任务入口，不是伪造 TCB。

## ⑦ 底层参数

| 项 | 值 |
|---|---|
| 时钟 | `CNTFRQ_EL0=0x016E3600`=24 MHz（loader1 `0x082003A0` 写入），CNTPCT 41.67 ns/tick |
| 中断 | GICv3：GICD `0x0D000000`（64 KiB）+GICR（512 KiB）；GICD_CTLR=0x53；RTOS 227 SPI；IRQ187 传感器、171 IPCU、326 eMMC、231 NAND、305–312 UART |
| 邮箱 | IPCU unit0/1/2=`0x0C851000/20/30`，各 8 箱×36 B；ipcufs 用 unit0 mb7 发/mb6 收；sync 写 `0xBEEFCAFE` |
| 共享内存 | 描述块 `0x4_AC000000`：buf `0x4_AC100000`/768 KiB、sync `0x4_AC1C0000`/96 B、audio `0x4_ACF08000`/1.5 MiB、video `0x4_C27E0000`/180 MiB |
| SMC | `VBAR_EL3=0x0820C800`，sync 入口 `0x0820CC00`，派发 BL `0x0820CC2C`→`0x0820BDBC`（PSCI/SiP） |
| IPC 事件 | 非硬件：请求号 `0x1F9`（分派 `0x202B50/0x203D80`）→事件 `0x5E`（`0x204DF4`）→处理 `0x205808`→`0x5CC650`；u16 参数在 `ctx+0xBDA`（例：PDAF 使能） |
| 内核对象 | TSK310/SEM438/DTQ274/FLG194/MTX149/MPF89/MBX49/ALM38/MPL21/CYC10 |

`0x5E/0x1F9` 是 app 内部事件总线的“事件号/请求号”，**不是硬件中断**：请求先到分派器，转成事件后由 `0x205808` 消费，u16 参数走固定槽 `ctx+0xBDA`；跨 OS 的 IPCU 才有硬件门铃与 36 B mailbox。

## ⑧ 边界

- 不写 flash 的一切手段只活到**拔电池**；SRAM 桩过不了 warm boot，DRAM 补丁能过。
- 未决：代码洞页 RWX、postboot LOAD 表语义、`prop(0x89)` 盲刷门、SMC 桩仅服务模式会话内可用。非目标机型内容仅本地。
