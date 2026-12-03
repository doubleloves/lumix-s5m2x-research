# 236-d — CPU 与内存分配：3+1 核、8 GiB 物理 / 4 GiB 固件窗口、五块共享内存

> **2026-12-03 硬件修订**：用户拆机确认 **2×4GB LPDDR4X-4266 = 8 GiB 物理内存**。固件地址表仍只覆盖低 4 GiB；本报告把「8 GiB 物理」与「4 GiB 固件可见」分开写。

> 属于 [236 总览](236-相机完整工作原理框架.md)。
> **口径**：◆ = 本机二进制/模拟器实测；◇ = 强推断；○ = 未决。
> **一句话**：CPU 是 **3 核 RTOS + 1 核 Linux** 的硬分区，不是「Linux 只用了一个核」的配置失误；内存是 **160 MiB Linux + 1.65 MiB RTOS 内核 + 54.92 MiB RTOS 系统内存 + 34.48 MiB 应用 + 180 MiB 视频环 + 2.25 MiB 共享区**；低 4 GiB 里剩下约 3.5 GiB 没有可读分配表，另外 **上层 4 GiB 物理未映射**。

---

## 目录

- [① CPU 分区：为什么是 3+1](#-cpu-分区为什么是-31)
- [② RTOS 的 SMP 调度](#-rtos-的-smp-调度)
- [③ Linux 的调度](#-linux-的调度)
- [④ 中断分配](#-中断分配)
- [⑤ CPU 负载实测](#-cpu-负载实测)
- [⑥ 内存地图（8 GiB 物理 / 4 GiB 固件窗口）](#-内存地图8-gib-物理--4-gib-固件窗口)
- [⑦ 每个区域的细节](#-每个区域的细节)
- [⑧ Linux 内存账本](#-linux-内存账本)
- [⑨ RTOS 的 54.92 MiB 系统内存](#-rtos-的-5492-mib-系统内存)
- [⑩ 共享内存四区](#-共享内存四区)
- [⑪ 可回收空间](#-可回收空间)
- [⑫ 内存地图（ASCII）](#-内存地图ascii)
- [⑬ 未决清单](#-未决清单)

---

## ① CPU 分区：为什么是 3+1

### 1.1 硬事实

| 项 | 值 | 证据 |
|---|---|---|
| SoC | 4× Cortex-A53 | ◆ |
| RTOS 核 | CPU0/1/2 | ◆ RTOS 启动 stub + `nr_cpu=1` |
| Linux 核 | CPU3 | ◆ 日志 `Booting Linux on physical CPU 0x3` |
| Linux 可见核数 | 1 | ◆ `smp: Brought up 1 node, 1 CPU` |
| DTB CPU 状态 | cpu0/1 `disabeld`（拼写错）、cpu2 `disabled`、cpu3 `okay` | ◆ 137 §6.5 |
| bootargs | `nr_cpu=1` | ◆ |
| RTOS SMP | T-Kernel 1.00.01 SMP | ◆ 字符串 |

### 1.2 一个常见误解：「DTB 三个 bug 抵消，所以只跑 1 核」

按字节复核，这个方向是**反的**（◆ 205 §4.1）：

| 证据 | 内容 |
|---|---|
| `cpu@0/@1` | `disabeld`（拼写错）；内核 `of_device_is_available()` 只认 `disabled/fail/fail-sss`，所以这两个节点被当成 **available** |
| `cpu@2` | 真正的 `disabled` |
| `cpu@3` | `okay` |
| `nr_cpu=1` | **arm64 只认 `nr_cpus`**，这个参数无效 |
| 真实原因 | PSCI 拉不起 core0/1，因为它们**已经在 EL1 跑 RTOS** |

**结论：** 「Linux 只跑 1 核」不是配置漏洞，是「3 核归 RTOS、1 核归 Linux」这个分区的表现。拼写错的作用是「让内核去试一次、失败、退回单核」，而不是「限制成单核」。

**为什么不能改 DTB 开 4 核：**

- 把 `cpu@0/@1` 拼对成 `disabled` → Linux 只会更确定地用 1 核；
- 把 `cpu@2` 也改 `okay` → Linux 会去 `CPU_ON` 一个正在跑 RTOS 的核；
- 最好情况：返回 `ALREADY_ON`，内核打一行 `CPU2 failed to come online` 继续跑；
- 最坏情况：PSCI 真的复位了那个核 → **AF/ISP 当场死**。

> 这是一个「改完只会更糟」的开关。

### 1.3 核的物理编号与软件编号

| 物理 | 真机角色 | 模拟器 QEMU CPU | RTOS affinity | Linux 视角 |
|---:|---|---:|---:|---|
| CPU0 | RTOS | CPU1 | 0 | 不存在 |
| CPU1 | RTOS | CPU2 | 1 | 不存在 |
| CPU2 | RTOS | CPU3 | 2 | 不存在 |
| CPU3 | Linux | CPU0 | 3 | `cpu0` |

> 模拟器把 Linux 放在 QEMU CPU0、RTOS 放 CPU1–3，与真机相反。**看 affinity，不要看 QEMU CPU 号。**

### 1.4 CPU 分配图

```
┌─────────────────────────────────────────────────────────────────────┐
│ 4× Cortex-A53                                                       │
│                                                                     │
│  CPU0 ── T-Kernel 1.00.01 ── 传感器/ISP 流水线/编码/显示/存储         │
│  CPU1 ── T-Kernel 1.00.01 ── 同上；模拟器里帧中断 187 路由到此核     │
│  CPU2 ── T-Kernel 1.00.01 ── 同上                                   │
│  CPU3 ── Linux 4.19.124 ── 网络/文件/HTTP/PTP/RTSP                  │
│                                                                     │
│  中断：                                                             │
│    RTOS：SEN 187 / SRO 189 / B2B 193 / NOC 181 / IPCU 171 / …（227） │
│    Linux：iccdrv 4 / arch_timer 7 / ttyUSI0 10-11 / ttyUSI1 12-13   │
│                                                                     │
│  调度：                                                             │
│    RTOS：优先级抢占（0–125），3 核 SMP，无硬亲和性证据（◇）          │
│    Linux：CFS，PREEMPT_NONE，单核，无 RT 进程                       │
└─────────────────────────────────────────────────────────────────────┘
```

---

## ② RTOS 的 SMP 调度

### 2.1 基本事实

| 项 | 值 | 证据 |
|---|---|---|
| 内核 | T-Kernel 1.00.01 SMP | ◆ 字符串 |
| 核数 | 3 | ◆ |
| 任务数 | 508 TCB / 310 TSK / 198 命名 | ◆ 215 |
| 优先级 | 0–125（越小越高） | ◆ TCB `+0x40` |
| 调度 | 优先级抢占 + 时间片（◇） | T-Kernel 标准 |
| 对象 | 438 SEM / 274 DTQ / 194 FLG / 149 MTX / 49 MBX / 38 ALM | ◆ 名表 |
| 任务切换 | 函数调用（无 syscall） | ◆ 136 §3.2.3 |

### 2.2 有没有核亲和性

- **没有看到硬亲和性字段/API**（◇）。
- TCB 里没有明显的 `affinity` 字段；`current task` 数组按 MPIDR affinity 索引，只是「每核当前任务」，不是「任务绑定」。
- 中断可以路由到指定核（GIC `IROUTER`）；帧中断 187 在模拟器里路由 CPU1（affinity 0）。
- T-Kernel 1.00.01 是否支持 task affinity，**离线没有源码**（○）。

### 2.3 调度策略推断

```
就绪队列（按优先级分档）
   │
   ├─ 最高优先级任务 → 任意空闲核（或抢占最低优先级核）
   ├─ 同优先级 → 时间片轮转（◇）
   └─ 无任务 → per-CPU idle（WFI）
```

**为什么这样设计：**

- ISP 流水线是「级间并行」：B2B/R2Y/IPU 可以同时在不同核跑；
- 每级任务 pri 12、主控 pri 23，保证流水线节拍；
- IPCU 任务 pri 47，低于 ISP，避免核间消息抢像素路径；
- idle pri 123–125，最低。

### 2.4 优先级反转风险

- 149 个互斥锁；
- T-Kernel 1.00.01 是否支持优先级继承，**未确认**（○）；
- 如果 pri 12 的流水线任务等一个被 pri 23 任务持有的锁，而 pri 23 又被更高优先级抢占，就会反转；
- 这是 RTOS 侧「锁越多、风险越大」的另一面。

---

## ③ Linux 的调度

### 3.1 配置

| 项 | 值 | 含义 |
|---|---|---|
| `CONFIG_PREEMPT_NONE` | y | 无抢占，吞吐优先 |
| `CONFIG_SMP` | y | 编译了 SMP，但只 1 核 |
| `NR_CPUS` | 64 | 编译上限 |
| `CONFIG_NO_HZ_FULL` | y | 无滴答 |
| CFS | 默认 | 普通进程 |
| RT 进程 | **无** | 没有 `SCHED_FIFO/RR` 用户进程（◇） |
| 上下文切换 | 59 次/秒 | ◆ 209 |
| 定时器中断 | ~1 次/秒 | ◆ 209 |

### 3.2 调度行为

- 所有用户进程都阻塞在 `poll/select/futex` 上；
- 空闲时 CPU 0.48%，loadavg 0.00–0.07；
- 没有 CPU 大户：14 个进程加起来 <0.5% 单核；
- 唯一「重」的是启动期的模块加载和 `psm` 初始化。

### 3.3 为什么不用 RT 调度

- Linux 侧没有硬实时任务；
- 视频帧的实时性由 RTOS 保证，Linux 只搬文件/网络；
- 用 CFS 反而简单、吞吐好。

---

## ④ 中断分配

### 4.1 GIC 总览

| 项 | 值 | 证据 |
|---|---|---|
| 控制器 | GICv3（GICD 64 KiB + GICR 512 KiB） | DTB |
| GICD_CTLR | `0x53`（DS=1, ARE=1, EnableGrp0=1, EnableGrp1NS=1） | ◆ 模拟器 |
| SPI 使能 | **227 / 384** | ◆ 模拟器 |
| RTOS 中断名表 | **168 项，INTID 159–329** | ◆ 215 |
| Linux 中断源 | **5 个** | ◆ 209 |

### 4.2 RTOS 关键中断

| 名称 | INTID | 用途 |
|---|---:|---|
| `SEN` | 187 | 传感器帧起始 |
| `SENPRC` | 188 | 传感器处理 |
| `SRO0` | 189 | 读出 0 |
| `B2B0` | 193 | Bayer→Bayer 0 |
| `NOC` | 181 | 片上网络 |
| `IPCU2_1` | 171 | 核间邮箱 |
| `CIPCU0` | 298 | 核间 |
| `MWEMMC` | 326 | eMMC 中间件 |
| `RSZ` | 171（模型） | 缩放 |
| `TDNR` | 206/207 | 时域降噪 |
| `JPEG` | 152 | JPEG |
| `LCD/DISP` | 141 | 显示 |
| `GPU` | 151 | GC355 |
| `NAND` | 231 | NAND |
| `UART0–7` | 305–312 | 串口 |
| `CSIO8` | 345/354 | 传感器串行 |
| `ADC` | 394 | ADC |
| `I2C` | 268–270 | I2C |

> 187 是「有完整 SEN/CE 处理链」的那个；模型作者曾把 sensor V-sync 抬到 181（NOC），语义不对（◆ 215 §5.5）。

### 4.3 Linux 的 5 个中断

| IRQ | 源 | 计数 | 说明 |
|---:|---|---:|---|
| 4 | `iccdrv` | 3（开机至今） | Linux↔RTOS IPC |
| 7 | `arch_timer` | 7,504 → 7,531 | ~1 次/秒（NO_HZ） |
| 10/11 | `ttyUSI0` | 0 / 4 | console |
| 12/13 | `ttyUSI1` | 797 → 837 | finit shell |
| IPI0–8 | — | 全 0 | 含「Receive SGI from RTOS」 |

**含义：**

- Linux 空闲时每秒只有约 1 个定时器中断；
- 没有存储/网络/RTOS 门铃中断；
- 相机待机时 Linux 几乎不参与；
- RTOS 的 227 个 SPI 在 Linux 的 `/proc/interrupts` 里**一个都看不到**（Linux 没 `request_irq`）。

### 4.4 中断路由

- RTOS 自己配置 GIC：`IROUTER` 决定哪个核收；
- Linux 的 GIC 驱动有「中断黑名单」（`bl_arr[1020]`），防止 Linux 改 RTOS 的中断（◆ 137 §7.4）；
- 帧中断 187 在模拟器里路由 CPU1（affinity 0），实测 54.9/s 送达；
- 真机路由未测（○）。

---

## ⑤ CPU 负载实测

### 5.1 Linux（◆ 209）

| 指标 | 值 |
|---|---|
| loadavg（空闲 6 分钟） | 0.00 0.04 0.01 |
| CPU 空闲窗口 | **0.48%**（busy 12/2,499 tick） |
| 开机至今平均 | 5.8%（含 boot/模块/shell） |
| 上下文切换 | 59 次/秒 |
| 中断 | ~1 次/秒 |

### 5.2 每进程 CPU（◆ 209，累计 470 s）

| 进程 | 累计 CPU(s) | 占单核 |
|---|---:|---:|
| psm | 0.37 | 0.08% |
| frameio | 0.31 | 0.07% |
| bt | 0.15 | 0.03% |
| link | 0.13 | 0.03% |
| nwa | 0.12 | 0.03% |
| picm/lvdp/rtmp | 0.10–0.11 | ~0.02% |
| 其余 | ≤0.07 | <0.02% |

### 5.3 RTOS（◆ 模拟器）

| 核 | PC 采样 | 判定 |
|---|---|---|
| CPU1（aff0） | `0x11D5E6598` 98/99 | idle |
| CPU2（aff1） | `0x11D5E6598` 99/99 | idle |
| CPU3（aff2） | `0x11D5E6598` 99/99 | idle |

- 帧中断 187 每 16.7 ms 唤醒一次，SEN wrapper 54.9/s；
- ISR 很短，PC 采样看不到；
- **这不是「RTOS 不干活」，是「模拟器没有 sensor/ISP 数据」**。

### 5.4 真机负载（◇，不可当实测）

| 场景 | Linux | RTOS |
|---|---:|---:|
| 菜单/待机 | <1% | 低（个位数 %） |
| 实时取景 60p | 1–3% | 5–20%/核 |
| 4K60 录制 | 3–10% | 15–40%/核 |
| Wi-Fi/USB 传输 | 5–20% | 基本不变 |

> 表中 RTOS 列是「按硬件路径和中断频率推的量级」，**不是 perf 数据**。

---

## ⑥ 内存地图（8 GiB 物理 / 4 GiB 固件窗口）

> DRAM 基址 `0x4_0000_0000`。**物理 8 GiB**（2×4GB LPDDR4X-4266，用户拆机确认）；**固件可见/已映射只有低 4 GiB**（`0x4_0000_0000–0x4_FFFF_FFFF`）。上层 `0x5_0000_0000–0x5_FFFF_FFFF` 是否可访问、是否被训练，见 236-i T0/T1（○）。
> 这张表把 136/209/212/128 的数据合并，并修正了 209 的一个加法错误（video 末端应为 `0x4_CDBE0000`，不是 `0x4_CD3E0000`）。

| 起始 PA | 结束 PA | 大小 | 内容 | 谁分配 | 证据 |
|---|---|---|---:|---|---|
| `0x4_0000_0000` | `0x4_0018_0000` | 1.5 MiB | 程序表/低区保留 | loader1 | ◆ |
| `0x4_0018_0000` | `0x4_001C_B800` | 309 KiB | U-Boot | loader1 | ◆ |
| `0x4_0020_0000` | `0x4_0075_D800` | 5.37 MiB | gzip 内核 | loader1 | ◆ |
| `0x4_0129_0000` | `0x4_0129_6800` | 26 KiB | DTB | loader1 | ◆ |
| `0x4_012A_0000` | `0x4_016A_0000` | 4 MiB 窗口 | rootfs0（镜像 3.34 MiB） | loader1 | ◆ |
| `0x4_016A_0000` | `0x4_0370_0000` | 32.375 MiB 窗口 | rootfs1（镜像 18.34 MiB） | loader1 | ◆ |
| `0x4_0370_0000` | `0x4_0D70_0000` | **160 MiB** | Linux RAM | DTB `memory` | ◆ |
| `0x4_0F92_6000` | `0x4_0FA_CBA00` | 1.65 MiB | RTOS 镜像 | loader1 | ◆ |
| `0x4_1464_EE20` | `0x4_17D3_A5F0` | **54.92 MiB** | RTOS 系统内存（BSS） | T-Kernel | ◆ 212 |
| `0x4_1CA3_6000` | `0x4_1ECB_2200` | **34.48 MiB** | compress_pr 应用 | loader1/RTOS | ◆ |
| `0x4_AC00_0000` | `0x4_AC00_0048` | 72 B | IPC 描述块 | loader1 | ◆ |
| `0x4_AC10_0000` | `0x4_AC1C_0000` | 768 KiB | IPC buf | loader1 | ◆ |
| `0x4_AC1C_0000` | `0x4_AC1C_0060` | 96 B | IPC sync | loader1 | ◆ |
| `0x4_ACF0_8000` | `0x4_AD08_8000` | 1.5 MiB | audio | loader1 | ◆ |
| `0x4_C27E_0000` | `0x4_CDBE_0000` | **180 MiB** | video 帧环 | loader1 | ◆ |
| 其余 | — | **≈3.5 GiB（低 4 GiB 内）+ 4 GiB 上层未映射** | 未确认 | — | ○ |

### 6.1 间隙（没有被任何已知结构覆盖的洞）

| 洞 | 大小 | 说明 |
|---|---:|---|
| U-Boot → gzip | 0.21 MiB | 对齐 |
| gzip → DTB | 11.20 MiB | 内核解压/保留 |
| DTB → rootfs0 | 0.04 MiB | 对齐 |
| rootfs0 → rootfs1 | 0.66 MiB | 窗口冗余 |
| rootfs1 → Linux | 14.04 MiB | 窗口冗余 |
| Linux → RTOS | 34.15 MiB | 未用/保留 |
| RTOS → sysmem | 75.51 MiB | 未用/保留 |
| sysmem → compress_pr | 76.98 MiB | 未用/保留 |
| compress_pr → IPC | **2259.30 MiB** | 最大的洞 |
| IPC desc → buf | 1.00 MiB | 描述块窗口 |
| sync → audio | 13.28 MiB | 保留 |
| audio → video | 343.34 MiB | 保留 |
| video 之后 | ≈805 MiB | 保留 |

**注意：** 「洞」不等于「空闲可用」。ISP/编码器/RTOS 堆可能在这些洞里，只是没有可读的分配表（○）。**不要把它们当免费内存。**

---

## ⑦ 每个区域的细节

### 7.1 引导区（0–6 MiB）

| 区域 | 地址 | 大小 | 说明 |
|---|---|---:|---|
| 程序表/保留 | `0x4_0000_0000` | 1.5 MiB | loader1 的栈/表/临时缓冲 |
| U-Boot | `0x4_0018_0000` | 309 KiB | 0x30 头 + 载荷 + 内嵌 FDT |
| gzip 内核 | `0x4_0020_0000` | 5.37 MiB | 解压源 |
| DTB | `0x4_0129_0000` | 26 KiB | Linux 设备树 |

### 7.2 rootfs 窗口

| 区域 | 窗口 | 镜像 | 冗余 |
|---|---:|---:|---:|
| rootfs0 | 4.00 MiB | 3.34 MiB | 0.66 MiB |
| rootfs1 | 32.375 MiB | 18.34 MiB | **14.04 MiB** |

- rootfs0/1 都是 squashfs 4.0 LZO，loader1 整块搬进 DRAM；
- 内核用 `slram` 把这两段 DRAM 伪装成 MTD 块设备，再挂 squashfs；
- 好处：读 rootfs 没有 flash 延迟，启动不需要 NAND 驱动；
- 代价：窗口比镜像大，浪费 14.7 MiB（可回收 13.4 MiB，见 ⑪）。

### 7.3 Linux RAM（160 MiB）

```
0x4_0370_0000  _text 物理落点
0x4_0378_0000  _text 虚拟基址 0xffffff8008080000
0x4_0D70_0000  窗口结束（160 MiB）
```

- 内核代码 ~7.1 MiB、rwdata 0.9 MiB、rodata 3.3 MiB、init 2.1 MiB、bss 0.6 MiB；
- CMA 16 MiB @ `0x4_0C80_0000`；
- `MemTotal` 131.5 MiB（160 − 内核保留/CMA ~28 MiB）。

### 7.4 RTOS 镜像（1.65 MiB）

```
0x4_0F92_6000  启动 stub
0x4_0F93_6800  EL1 向量表
0x4_0F93_8020  T-Kernel 入口
0x4_0F9C_E000  外设/中断名表（168 × 0x28）
0x4_0F9D_66C0  T-Kernel 配置项名
0x4_0F9E_6B90  密钥区（内容不入报告）
0x4_0FAB_DF48  对象名表（1730 × 8 B）
0x4_0FBD_0000  MMU 页表
```

### 7.5 RTOS 系统内存（54.92 MiB）

```
0x4_1464_EE20  BSS 起点
0x4_17D3_A5F0  BSS 终点
```

内容：TCB、SEM/DTQ/FLG/MTX/MBX/ALM 控制块、任务栈、内核栈、堆、全局变量、ready queue、当前任务指针。

### 7.6 compress_pr（34.48 MiB）

```
0x4_1CA3_6000  应用基址（VA 0x1_1CA36000）
0x4_1ECB_2200  结束
```

- AArch64 裸镜像，36,160,000 B；
- 含 AF/AE/AWB、UI、录像、拍照、文件、色彩参数、VIP Lite、galcore/OpenVG；
- 所有 508 个任务入口都在这里（◆）。

### 7.7 共享内存（2.25 MiB + 180 MiB）

见 ⑩。

---

## ⑧ Linux 内存账本

### 8.1 启动时内核打的账（◆ 209）

```
Memory limited to 160MB
cma: Reserved 16 MiB at 0x40c800000
Memory: 116200K/163840K available
        (7102K kernel code, 902K rwdata, 3332K rodata,
         2112K init, 626K bss, 31256K reserved, 16384K cma-reserved)
```

### 8.2 运行时 `/proc/meminfo`（◆ 209）

| 项 | MiB | 说明 |
|---|---:|---|
| MemTotal | 131.5 | 160 − 28 |
| MemFree | 65.7 | 含未分配 CMA 15.75 |
| MemAvailable | 87.6 | 可回收后 |
| Buffers | 6.6 | squashfs |
| Cached | 13.6 | page cache |
| Slab | 16.4 | SReclaimable 7.0 / SUnreclaim 9.3 |
| AnonPages | 4.6 | 用户进程 |
| KernelStack | 0.94 | 48 个任务 |
| PageTables | 0.45 | — |
| CmaTotal/Free | 16.0/15.75 | 几乎没用 |
| Committed_AS | 104.5 | 虚拟承诺 |

**结论：** 实际用 66 MiB，其中用户进程只碰了 4.6 MiB；大头是内核 slab + page cache + buffers。

---

## ⑨ RTOS 的 54.92 MiB 系统内存

### 9.1 为什么是 54.92 MiB

启动 stub 显式清零：

```
ldr x5, =0x1_1464EE20   ; 起点
ldr x6, =0x1_17D3A5F0   ; 终点
1: str x4, [x5], #8     ; 全写 0
   cmp x5, x6
   b.cc 1b
```

`0x1_17D3A5F0 − 0x1_1464EE20 = 0x36EB7D0 = 57,587,664 B = 54.92 MiB`（◆ 212 §4.3）。

### 9.2 里面有什么

| 内容 | 说明 |
|---|---|
| TCB 池 | 508 × 0x150 @ `0x4_17D7D2B0`（BSS 末端之后 `0x42CC0`，不在清零区间内） |
| 当前任务数组 | `0x4_17D2A638`（在区间内） |
| 对象控制块 | SEM/DTQ/FLG/MTX/MBX/ALM/MPF/MPL/CYC |
| 任务栈 | 每个任务独立栈 |
| 内核栈 | 每核 |
| 堆 | T-Kernel 的 `TRealMemEnd` 以下 |
| 全局变量 | ready queue、当前任务指针、驱动状态 |

> **边界：** TCB 池（`0x4_17D7D2B0`）在 BSS 末端 `0x4_17D3A5F0` 之后 `0x42CC0`，**不在 54.92 MiB 内**；本报告把它算在「sysmem → compress_pr」的洞里。读运行时状态时，建议把 BSS + TCB 池一起 dump。

### 9.3 怎么观测

- 模拟器：QMP `pmemsave 0x41464EE20 57587664`（◆ 5.5 s 可 dump 4 GiB 窗口；8 GiB 物理需先确认上层映射）；
- 真机：EL3 stub + `0x5C` 分块搬（250–333 KB/s，55 MiB 约 3–4 分钟）；
- 离线：TCB 解析器 + 对象名表反查。

---

## ⑩ 共享内存四区

### 10.1 描述块

`0x4_AC00_0000` 起 9 个值（◆ loader1 写入）：

| 偏移 | 值 | 含义 |
|---:|---:|---|
| +0x00 | 4 | 版本/数量 |
| +0x08 | `0x4_AC10_0000` | buf-addr |
| +0x10 | `0xC0000` | buf-size = 768 KiB |
| +0x18 | `0x4_AC1C_0000` | sync-addr |
| +0x20 | `0x60` | sync-size = 96 B |
| +0x28 | `0x4_C27E_0000` | video-addr |
| +0x30 | `0xB400000` | video-size = 180 MiB |
| +0x38 | `0x4_ACF0_8000` | audio-addr |
| +0x40 | `0x180000` | audio-size = 1.5 MiB |

### 10.2 四区用途

| 区 | 地址 | 大小 | 用途 |
|---|---|---:|---|
| buf | `0x4_AC10_0000` | 768 KiB | IPC 消息/文件数据块 |
| sync | `0x4_AC1C_0000` | 96 B | 同步字/门铃/序号 |
| video | `0x4_C27E_0000` | 180 MiB | 视频帧环（liveview/编码/回放） |
| audio | `0x4_ACF0_8000` | 1.5 MiB | PCM 缓冲 |

### 10.3 video 环能放几帧

| 格式 | 每帧大小 | 180 MiB 可放 |
|---|---:|---:|
| 6K30 12-bit RAW | 37.14 MB | 5.1 帧 |
| 5.8K30 4:2:2 10-bit | 44.13 MB | 4.3 帧 |
| C4K60 4:2:2 10-bit | 22.12 MB | 8.5 帧 |
| 4K60 4:2:0 10-bit | 15.55 MB | 12.1 帧 |
| 1080p60 4:2:0 10-bit | 3.89 MB | 48.6 帧 |
| 1080p180 mode 15 11-bit | 2.68 MB | 70.5 帧 |
| 1080p180 mode 19 11-bit | 4.02 MB | 46.9 帧 |
| 24.5MP 14-bit 静帧 | 43.33 MB | 4.4 帧 |

**读法：**

- 180 MiB 对 6K/5.8K 只能放 4–5 帧，是「浅环」；对 1080p 能放 47–70 帧，是「深环」。
- 这解释了为什么 6K 录制的缓冲深度必须靠编码器/存储及时消费；1080p 可以容忍更大的抖动。
- 拍照时 24.5MP 14-bit 一帧 43 MB，180 MiB 只够 4 帧——连拍缓冲很快耗尽，必须边拍边写。

---

## ⑪ 可回收空间

### 11.1 rootfs 窗口冗余

| 项 | 数值 |
|---|---:|
| rootfs1 窗口 | 32.375 MiB |
| rootfs1 镜像 | 18.34 MiB |
| 冗余 | **14.04 MiB** |
| 工程可回收（只缩 slram1，1 MiB 对齐） | **13.4 MiB** |

**具体改法（◆ 205 §4.4）：**

```
现状：slram1 = 0x4016A0000 + 0x02060000 (33,947,648)
      /memory base 0x403700000 size 0xA000000

改后：slram1 = 0x4016A0000 + 0x01300000 (19,922,944)
      /memory reg = <0x4 0x29A0000 0x0 0xAD60000>
      base 0x4029A0000 size 173.4 MiB（160 + 13.38）
```

- 净增可用 RAM **13.4 MiB（+8.4%）**；
- 前提：这段 DRAM 没有别人在用（静态不能排除）；
- 交付：改 DTB（26 KB）或写 `program`（46.9 MB）；
- 模拟器可 100% 验证（`free` 多 13.4 MiB、`bootup done` 照常）。

### 11.2 内核模块

| 模块 | 大小 | 现状 | 可回收 |
|---|---:|---|---:|
| `cfg80211` | 1,005,744 B | 无条件加载 | 可延后 |
| `mac80211` | 957,984 B | 无条件加载；`wlan.ko` 只依赖 cfg80211 | **可删** |
| **合计** | **1.87 MiB** | — | **1.87 MiB** |

### 11.3 frameio BSS

- 6.65 MB 静态 BSS，RSS 3.6 MB；
- 如果不用 Frame.io，最多可省 6.65 MiB；
- BSS 惰性分配，实际收益 0–6.65 MiB。

### 11.4 总账

| 项 | 实收 |
|---|---:|
| rootfs1 窗口 | 13.4 MiB |
| mac80211 + cfg80211 延后 | 1.87 MiB |
| frameio | 0–6.65 MiB |
| **合计** | **15.3–21.9 MiB** |

---

## ⑫ 内存地图（ASCII）

```
0x4_0000_0000 ┬ 1.5 MiB   程序表/保留
0x4_0018_0000 ├ 309 KiB   U-Boot
0x4_0020_0000 ├ 5.37 MiB  gzip kernel
              │ 11.2 MiB 洞
0x4_0129_0000 ├ 26 KiB    DTB
0x4_012A_0000 ├ 4 MiB     rootfs0 窗口（镜像 3.34）
              │ 0.66 MiB 冗余
0x4_016A_0000 ├ 32.375 MiB rootfs1 窗口（镜像 18.34）
              │ 14.04 MiB 冗余 ★可回收 13.4
0x4_0370_0000 ├██████████ 160 MiB Linux RAM ██████████
0x4_0D70_0000 │ 34.15 MiB 洞
0x4_0F92_6000 ├ 1.65 MiB  RTOS 镜像
              │ 75.51 MiB 洞
0x4_1464_EE20 ├██████████ 54.92 MiB RTOS BSS ██████████
0x4_17D3_A5F0 │ 76.98 MiB 洞
0x4_1CA3_6000 ├██████████ 34.48 MiB compress_pr ██████
0x4_1ECB_2200 │
              │ 2259.30 MiB 洞（最大）
0x4_AC00_0000 ├ 72 B      IPC desc
              │ 1 MiB
0x4_AC10_0000 ├ 768 KiB   IPC buf
0x4_AC1C_0000 ├ 96 B      IPC sync
              │ 13.28 MiB
0x4_ACF0_8000 ├ 1.5 MiB   audio
              │ 343.34 MiB
0x4_C27E_0000 ├██████████ 180 MiB video 环 ██████████
0x4_CDBE_0000 │
              │ ≈805 MiB 洞
0x4_FFFF_FFFF ┴ 低 4 GiB 固件窗口结束
              │
0x5_0000_0000 ├ 上层 4 GiB 物理（未映射/未用？○）
0x5_FFFF_FFFF ┴ 8 GiB 物理结束
```

---

## ⑬ 未决清单

1. **低区 3.5 GiB 洞 + 上层 4 GiB 的具体用途**：ISP/编码工作缓冲？RTOS 堆？上层是否可访问？没有分配表（○）。
2. **54.92 MiB 里的堆/栈边界**：只知总区间，不知每段用途（○）。
3. **video 环的实际管理结构**：读写指针/帧描述符在哪，未定位（○）。
4. **DDR 类型/位宽/频率**：dts 和 bootloader 都没有（○）。
5. **CMA 16 MiB 给谁用**：几乎没动；可能是 USB/MMC 的预留（◇）。
6. **真机内存峰值**：没有 4K60/连拍时的 `/proc/meminfo`（○）。
7. **rootfs 窗口收缩的前提 1**：`0x4029A0000–0x403700000` 是否被 loader1 放了别的东西（○）。
8. **`postboot` / AI 模型的常驻性**：15.9 + 14.7 MiB 是否同时加载（○）。

---

## 附录 A · 地址速查

```
DRAM 基址              0x4_0000_0000
U-Boot                0x4_0018_0000
gzip kernel           0x4_0020_0000
DTB                   0x4_0129_0000
rootfs0               0x4_012A_0000
rootfs1               0x4_016A_0000
Linux RAM             0x4_0370_0000（160 MiB）
RTOS                  0x4_0F92_6000（1.65 MiB）
RTOS BSS              0x4_1464_EE20（54.92 MiB）
compress_pr           0x4_1CA3_6000（34.48 MiB）
IPC desc              0x4_AC00_0000
IPC buf               0x4_AC10_0000（768 KiB）
IPC sync              0x4_AC1C_0000（96 B）
audio                 0x4_ACF0_8000（1.5 MiB）
video                 0x4_C27E_0000（180 MiB，到 0x4_CDBE_0000）
```

## 附录 B · 数据来源

| 来源 | 用途 |
|---|---|
| 136 §1.3 | 物理内存地图、共享内存描述块 |
| 128 | program 表、8 子镜像、load 地址 |
| 209 | Linux meminfo/interrupts/CPU、451 MiB 口径 |
| 212 | 54.92 MiB BSS、39 段地图 |
| 215 | TCB 池、当前任务数组、GIC 227/384 |
| 205 | 13.4 MiB 窗口回收、1.87 MiB 模块回收 |
| 188/184 | video 环帧大小、带宽 |

---

*236-d 完。往下读：[236-e 拍照链路](236-e-拍照链路.md)。*
