# 212 · 怎么"看到"RTOS 里面 —— 观测手段评估与最小可行方案

> ## ⚠️ 重要更正（2026-12-03）
>
> 本报告的以下结论已被后续研究推翻/修正：
>
> - ❌ 原结论："服务模式读不到 RTOS 内存（32 位地址）"
> - ✅ 正确表述："0x48 支持 64 位地址读，已实测读出 0x4_0F9E6B90 的钥匙（指纹 1948cf9f9517602f）。★ 但一次只 4 字节，需要会话限制。"
>
> 详见 [报告 240](240-0x48协议语义解析.md)。
>
> **原文保留，以便追溯。**


> 报告 212 / 2026-12-02 / **纯静态分析 + 既有实测数据复核；本轮没有碰相机**
> 对象：LUMIX DC-S5M2X（MC8223X）V2.7，4×A53（core0–2 = T-Kernel 1.00.01 SMP，core3 = Linux 4.19.124）
> 前置：136（固件逐部分）、185（模拟器能力极限）、194（协同对焦）、206（攻击面）、209（负载）、210（服务模式）
> 产物：`work/rtosobs/`（`addr.py` 地址换算工具、`objname_registry.csv` 对象名表、
> `rtos_map.csv` 39 段物理内存地图、`notes.md` 证据笔记、`mkobjname.py` 提取器）
> 口径：**◆ 静态确证 / ◇ 估算 / ○ 未验证**

---

## ① 一句话结论

**能看，但"从 Linux 里看"这条路几乎不存在；真正能看的是两条：模拟器（看一切、零风险）和真机上的"服务模式 + EL3 stub"（能看 RTOS 内存，已在同型号上被外部实证）。**

四句话拆开：

1. **Linux 侧没有任何 RTOS 观测入口。** 没有 `/proc` 项、没有 debugfs 节点、没有设备节点；
   Linux 甚至不知道另外 3 个核存在（`nr_cpu=1`，`/proc/stat` 只有 `cpu0`）。
   用户感觉"能看到的东西很少"是**架构决定的**，不是没配好。
2. **服务模式（`0x9B`/`0x9C`/`0x5C`）读不到 RTOS 内存，一个字节都不行。**
   命令帧的地址字段是 **32 位**，而 DRAM 在 `0x4_0000_0000`（16 GiB），RTOS 镜像在 `0x4_0F926000`。
   服务模式只能碰 on-chip SRAM（`0x08200000`/`0x08400000`）和 32 位 MMIO（IPCU、GIC、UART…）。
   ⇒ **"用 `0x9B` 慢慢扫 RTOS 的 .data 段"这个方案不成立**，不是慢，是够不着。
3. **真机上看 RTOS 内存的唯一实用路线是 EL3 stub 中转**：`0x9C` 写一小段 stub 进 EL3 SRAM →
   改 `0x0820CC2C` 的 `BL` 低半字 → 任何一次 SMC 都会跑它 → stub 把 DRAM 搬到 loader SRAM
   （`0x08400000`，64 KiB）→ `0x5C` 以 **250–333 KB/s** 读回。外部同型号同 FW 已用这条链 dump 过
   1.7 MB RTOS 并从中取到密钥。
4. **一个能省掉 90% 工作量的静态发现**：RTOS 的运行时状态**全部集中在**一段地址确定、
   大小 **54.92 MiB** 的内核系统内存里 —— **PA `0x4_1464EE20` – `0x4_17D3A5F0`**
   （由 `rtos.bin` 启动 stub 的清零循环给出，见 §④）。
   不用扫 4 GiB，只要搬这 55 MiB，所有任务的 TCB、所有信号量/队列控制块、每个任务的栈、
   和全部全局变量就都在里面了。按 `0x5C` 的速度，**55 MiB 只要 3–4 分钟纯传输**，
   加触发开销约 **10–25 分钟**。

**顺带纠正一个被反复引用的前提**：「60 个 TSK / 103 SEM / 62 DTQ / 38 FLG / 31 MTX / 12 MBX / 9 ALM」
**不是对象数，是一张 8 字节/槽的名字表被 40 字节步长抽样后的计数**。
真实的静态登记名是 **1572 个**（TSK 310 / SEM 438 / DTQ 274 / FLG 194 / MTX 149 / MPF 89 / MBX 49 / ALM 38 / MPL 21 / CYC 10）。
证据在 §④.5 和 `rtosobs/notes.md`。**"这台相机跑 60 个任务"这句话不应再当事实用。**

---

## ② Linux 现在能看到什么 / 看不到什么

### 2.1 能看到（◆ 实测 + ◆ 静态）

| # | 入口 | 内容 | 需要什么 |
|---|---|---|---|
| 1 | `/proc/stat`、`/proc/loadavg` | 只有 `cpu0`；空闲 0.48% 单核（实测） | 任何用户 |
| 2 | `/proc/meminfo` | MemTotal 131.5 MiB / 用 66 / 空闲 65.7（实测） | 任何用户 |
| 3 | `/proc/interrupts` | **只有 5 个中断源**：IRQ4 `iccdrv`、IRQ7 `arch_timer`、IRQ10/11 `ttyUSI0`、IRQ12/13 `ttyUSI1`；IPI0–8 全 0 | 任何用户 |
| 4 | `/proc/<pid>/*` | 14–16 个常驻进程、48 任务/60 线程、各自 RSS/CPU | 任何用户 |
| 5 | ipcufs 挂载点 | **RTOS 侧文件服务**以文件系统形式出现（媒体、参数、目录） | 已挂载即可读 |
| 6 | 共享内存 4 区 | `video` 180 MiB 帧环、`audio` 1.5 MiB、`ipc buf` 768 KiB、`sync` 96 B | 内核驱动/`psm` |
| 7 | `/sys/kernel/debug/tracing/events/ipcufs/*` | kallsyms 里有 `perf_trace_ipcufs_transfer_enter/exit`、`readpage`、`readpages`、`write_end`、`direct_io`、`iget` 六个 **tracepoint**；`CONFIG_FTRACE=y`、`CONFIG_TRACEPOINTS=y`、`CONFIG_DEBUG_FS=y` 全在 ⇒ 可看**每一次 RTOS 文件传输的时间与大小** | **root** |
| 8 | `dynamic_debug`（`CONFIG_DYNAMIC_DEBUG=y`） | 打开 `sdd`/`nvmd`/`ipcufs`/`iefw*` 的调试打印 | **root** |
| 9 | `kprobes`（`CONFIG_KPROBES=y`） | 挂到 `ipcufs_*`/`sdd`/`nvmd` 上读参数 | **root** |
| 10 | `/dev/exmem`（`crw-r--r-- 1,12`）、`/dev/mem`（`STRICT_DEVMEM` off） | **任意物理地址 mmap**，含 36 位窗口 ⇒ 整个 RTOS 内存可读 | **root / CAP_SYS_RAWIO** |
| 11 | `/dev/scullp0`（**0666**，启动即由 `netstart`→`modprobe scullp` 加载） | ioctl 102/103 = `ioremap(任意 PA)` + `memcpy(内核 VA)` ⇒ **任意物理读/写，不要 root** | **只要有一个本地进程** |
| 12 | GIC 寄存器（`0x0D000000`） | 通过 `/dev/mem` 读 `GICD_ISENABLER`/`ISPENDR` ⇒ **RTOS 侧那些 Linux 从未 `request_irq` 的 SPI：谁使能、谁正在挂起**（Linux 的 `/proc/interrupts` 永远不显示这些） | **root** |
| 13 | IPCU 邮箱（`0x0C851000`/`0x0C852000`/`0x0C853000`，各 4 KiB） | 门铃/状态寄存器 ⇒ RTOS↔Linux 控制面消息的时间点 | **root** |

### 2.2 看不到（◆ 结构性，不是配置问题）

| # | 看不到 | 为什么 |
|---|---|---|
| 1 | RTOS 的**任务/对象/调度/优先级** | T-Kernel 没有任何对 Linux 暴露的接口；它的对象表在 RTOS 私有内存里 |
| 2 | RTOS 的 **3 个核** | `nr_cpu=1`；DTB 里 `cpu@0/1/2` 全是 `disabled`；Linux 的 `smp` 代码存在但没有第二个核可管 |
| 3 | RTOS 的**中断** | GIC 是共享的，但 `/proc/interrupts` 只列 Linux 自己 `request_irq` 的；RTOS 的 IRQ 在 Linux 眼里"没被申请" |
| 4 | RTOS 的 **DRAM** | 内核只映射自己的 160 MiB 窗口 + IPC 几块；用户态没有任何入口 |
| 5 | **ISP / sensor / 镜头 / AF 的寄存器** | DTB 里这些节点全部 `status="disabled"`（CNN/VIP/XM6/DSP-IPCU 一样） |
| 6 | **RTOS 的打印/日志** | UART7 在零售 DTB 里 disabled；RTOS 有自己的 stdout 流对象，只往 UART 走 |
| 7 | **AF 状态机、每帧决策、ISP 负载** | 全在 RTOS 的任务里，结论只能从"外部行为"（PTP 上报、画面、日志缺失）反推 |

### 2.3 一句话

**Linux 能看到的只是 RTOS 的"外分泌"：文件、帧、门铃、共享内存。**
**RTOS 的"内分泌"（任务状态、调度、队列、栈、AF 状态机）在 36 位物理地址里，Linux 一个字节也拿不到**
（除非先有 root，或者先有一个能吃 `scullp0` 的本地进程）。

---

## ③ 五种手段的评估表

| # | 手段 | 能看什么 | 能看到 RTOS 内存吗 | 速度 | 风险 | 需要什么 |
|---|---|---|---|---|---|---|
| **A** | **服务模式裸读**<br>`0x9B` 读半字 / `0x9C` 写半字 / `0x5C` 读 1 KiB | EL3 boot monitor、loader SRAM、32 位 MMIO（IPCU/GIC/UART/SD/USB）、**能写 EL3 代码区** | ❌ **不能**（地址字段 32 位，DRAM 在 `0x4_xxxxxxxx`） | `0x9B` **≈570 B/s**；`0x5C` **250–333 KB/s** | ★ 极低（只读；写只写 SRAM，拔电即恢复；最坏 wedge→断电重进） | 物理按键进服务模式（`04DA:2370`）+ USB |
| **B** | **服务模式 → EL3 stub（单次中转）** | 任意 32 位以上的物理内存：RTOS 镜像、compress_pr、**55 MiB 内核系统内存**、共享内存 | ✅ **能**（DRAM → loader SRAM → `0x5C`） | 每次 SMC 搬 **48 KiB**；1.7 MB = 36 轮，55 MiB = 1172 轮 | ★★ 中低（写 SRAM + 改 1 个半字；写回即恢复；错则挂死→拔电；**不写 flash**） | A + 一个 stub 投送工具（外部已有同类，我们要自己写） |
| **C** | **EL3 stub 游标/流式** | 同上，但可连续 | ✅ 能，且**近似连续**（每次 SMC 自动前进一块） | 上限 = `0x5C` **250 KB/s**；55 MiB ≈ 3.7 min 纯传输 | ★★ 中（stub 高频运行，需重入保护/透传非目标 SMC，否则 Linux 的 PSCI 会受影响） | B + 更复杂的 stub（序号/游标/自旋锁） |
| **D** | **`/dev/scullp0`（Linux 侧读）** | 任意 PA 读/写，**不要 root**；单次 4 MiB 缓冲 | ✅ 能，且**最舒服**（能在相机内部循环采样、写文件、跑脚本） | 内存拷贝级（MB/s 级，取决于 ioremap 的映射属性） | ★ 低（读是旁路；写要小心） | **一个能在相机上跑的本地进程** ← 这才是真门槛 |
| **E** | **模拟器（209）** | **一切**：4 核寄存器/PC/SP、全 4 GiB 内存、断点计数、读写观察点、单步/改 PC、执行流日志、逐像素截图 | ✅ 能（pmemsave 4 GiB / 5.5 s） | 4 GiB dump **5.5 s**；断点计数 ~实时；`-d` 日志很慢 | **零**（跑在自己的主机上，坏了重启） | 209 上的 `~/s5m2-emulator` + `~/emus5m2x/x27` |

> **排序直觉**：E（看一切但没硬件事件）→ A（零风险但只看得到 SRAM/MMIO）→ B/C（真机看内存）→ D（最好用但门槛在"拿到进程"）。

### 3.1 手段 A 的速度数学（回答"理论上多快"）

**协议代价**：一次 `0x9B` 读 = 1 个 16 B 命令帧 OUT + 2 次 bulk IN（1 B 类型 + 16 B 回复），
每次 bulk 前后各有一次 vendor `prepare` 控制传输 ⇒ **约 6 次 USB 事务换 2 字节**。
`0x5C` 一次读 1 KiB 也是约 6 次事务，但载荷是 1030 B × 2。

**从实测反推单次事务开销**：报告 210 实测 `0x5C` 是"1 KiB / 3–4 ms" ⇒ 单次事务 ≈ **0.5–0.67 ms**。
于是：

| 操作 | 每次事务数 | 每单位耗时 | 吞吐 | 1.7 MB 镜像 | 34.5 MB 应用 | 55 MiB 系统内存 | 4 GiB 全 DRAM |
|---|---|---:|---:|---:|---:|---:|---:|
| `0x9B` 读半字（2 B） | ~6 | 3–4 ms | **≈570 B/s** | **≈50 min** | ≈17.6 h | ≈28 h | **≈87 天** |
| `0x5C` 读 1 KiB | ~6 | 3–4 ms | **250–333 KB/s** | **5–7 s** | 1.8–2.4 min | **2.8–3.7 min** | 3–5 h |

**三个直接结论**：

1. **`0x9B` 只能做"点查询"**——读一个 switch 半字、一个 counter、一个状态位。任何"扫一段"
   的想法都会撞上 87 天这个数字。`svc.py status` 之所以扫 stub 槽（448 个半字）要好几秒，就是这个原因。
2. **`0x5C` 是唯一能"搬块"的服务模式命令**，250 KB/s 对 1.7 MB / 55 MiB 完全够用。
3. **但两者都够不到 DRAM**（§2.2 #4）。所以 A 只能观测 **SRAM + MMIO**，
   这恰恰是下面 §3.2 里"零风险真机观测"的唯一立足点。

### 3.2 手段 A 能做的"零风险真机观测"（被低估的一块）

虽然读不到 RTOS 内存，**32 位 MMIO 是 RTOS 的外部行为窗口**，而且完全只读、完全可恢复：

| 观测点 | 地址 | 能看到什么 | 采样能力 |
|---|---|---|---|
| IPCU 三个单元 | `0x0C851000` / `0x0C852000` / `0x0C853000`（各 4 KiB） | RTOS↔Linux 门铃、通道状态、消息寄存器 | 12 KiB 扫一遍 = 12 次 `0x5C` ≈ 50 ms ⇒ **≈20 Hz** |
| GIC distributor | `0x0D000000`（64 KiB）+ `0x0D080000` | `ISENABLER`/`ISPENDR`/`ISACTIVER` ⇒ **RTOS 侧中断（Linux 从未申请的 SPI）的使能图与活动** | 只读 4 KiB 关键区 ≈ 16 ms ⇒ **≈60 Hz** |
| 镜头释放输入 | `0x0DFFB000` | RTOS 一直在轮询的那一位（模拟器模型里已确认） | 单次点查询 |
| boot 控制 | `0x14010000` | 启动状态/看门狗 | 点查询 |
| UART7 | `0x0E700000`（数据口 `0x0E700070`） | 真机没引出，但寄存器状态可读（TX 是否在动） | 点查询 |

**做法不需要知道寄存器语义——差分就够**：把 4 KiB 块连续读 200 次（约 3 s），
逐字节做差分，凡是"在动"的偏移就自己浮出来了；再让相机做一个动作（半按快门 / 开菜单 / 切模式），
看哪些偏移的**变化时间点**与动作对齐。
这就是"不碰 RTOS 内存、只看它伸出来的手"的观测法，**风险 = 只读 = 零**。

### 3.3 手段 B/C 的能力边界（EL3 stub 到底能干什么）

| 问题 | 答案 | 依据 |
|---|---|---|
| 能读任意物理地址吗 | ✅ 能。EL3 是 `SCTLR_EL3.M=0`、MMU off ⇒ load/store 是**平坦物理地址、非缓存** | 报告 206 §4.3；外部 stage 2a/2b/2c 实证 |
| 能读内核数据结构吗 | ✅ 能——**它就是普通内存**。55 MiB 系统内存、TCB、队列、栈都能搬 | 本报告 §④ |
| 能改吗 | ✅ 能，但有**两个硬约束**：① 写完要 `dc civac`（数据）/ `ic ialluis`（代码），否则 RTOS 核的 cache 里还是旧值；② 改错会立刻让 RTOS 崩（`b .` 静默挂死，报告 177 的失败形态） | ◇ 推断 + 报告 210 §7 的补丁实践 |
| 能调 RTOS 的函数吗 | ❌ 基本不能。RTOS 是 EL1 + MMU on + 锁/上下文；从 EL3 直接 `BL` 到 EL1 代码会踩空页表 | ◇ |
| 能直接写 flash 吗 | ❌ 不能。boot monitor 只有 NAND 读栈有高层包装；PROGRAM/ERASE 只有裸 op 指针、没有调用者 | 报告 210 §5.4 |
| 能长时间跑吗 | ⚠️ 只能"每次 SMC 跑一小段"。要长跑必须自己做：游标 + 序号 + SRAM 自旋锁 + 非目标 SMC **透传**给原 dispatcher（否则 Linux 的 PSCI `CPU_ON`/`SYSTEM_RESET` 会被劫持） | ◇ 设计约束 |
| 会误触发吗 | ⚠️ 会。`0x0820CC2C` 是 `vec_lowEL_a64_sync` 里的 `BL`，**任何核的任何 SMC 都会经过它**（不只拍照）。这既是"免费触发器"（不需要按快门），也是风险（stub 必须可重入/幂等） | ◆ 静态（206 §4.3 + 210 附录 B） |
| 怎么恢复 | 把 `0x0820CC2C` 写回 `0xFC64`，stub 槽的 SRAM 内容随断电消失。**全程不写 flash** | 报告 210 §2 |
| 中转缓冲多大 | loader SRAM `0x08400000–0x0840FFFF` = **64 KiB**；扣掉 stub 自己的栈，实用 **48 KiB/轮** | ◆ 静态（`svc.py` 的窗口） |

**两种 stub 形态（都要写，但差别不大）**：

```
B（单次）  ：stub = "把 PA X 的 48 KiB 搬到 0x08405000，然后返回"
             每次要外部改 X（= 一次 0x9C 写 = 0.7 s），一轮 ≈ 1 s
C（游标）  ：stub = "把 [cursor] 的 48 KiB 搬到 SRAM，cursor += 48K"
             cursor 存在 SRAM（0x084024D0 那个 counter 旁边）
             外部只要反复 0x5C 读，看到序号变了就取走 —— 不需要按快门
```

### 3.4 手段 D 的门槛：`scullp0` 怎么才能用上

`scullp0` 本身非常理想：**0666 + 开机自动加载 + 任意 PA 读写 + 单次 4 MiB**，而且读是纯旁路（不惊动 RTOS）。
**它不是入口，是放大器**——缺的是"在相机上跑一个进程"。现成的四条路都不通：

| 候选入口 | 状态 | 卡在哪 |
|---|---|---|
| `ptpip` 15740 Init 溢出（唯一 pre-auth 内存破坏） | 一阶段已定位（`buf=0x41a620` 无上界），**二阶段未实现** | 要伪造 `SSL*`/会话数组，几周级工程 |
| USB-SSD exFAT（CVE-2023-4273 等价） | DoS 确定，RCE 受 canary 限制 | 未闭环（报告 112/118/125） |
| `nwa_execute_shell` / `dfs` NVM 通道 | 有 `system()/popen()` 能力 | **root-only unix socket** ⇒ post-root，不是入口 |
| `cam.fcgi` / `rtsp` 的 `popen` | 命令注入**已被证伪** | 死代码 |
| 借用一个已有进程 | ❌ 不成立。14 个进程都是封闭二进制，没有任何"给它喂脚本"的接口 | — |

⇒ **结论：手段 D 现在只能规划、不能执行。** 但它是唯一能做成"长期在线观测器"的形态，
值不值得，取决于你真要观测多久（见 §⑦）。

### 3.5 一个未验证的新想法（◇，放在这里备查）

**不执行任何代码，用 `0x9C` 直接驱动 DMA 把 DRAM 搬到 SRAM。**
`0x9C` 能写任意 32 位地址 ⇒ 只要能写 DMA 通道的寄存器（源/目的/长度/启动），
就能让 DMA 引擎替我们做 DRAM→SRAM 的搬运，然后再 `0x5C` 读 SRAM。
**优点**：完全不需要改 EL3 的 `BL`、不需要执行任何代码、挂死风险更低。
**缺点**：RTOS 里有 `HDMAC_0-4`/`XDMAC_0-2`/`IDMAC`/`RDMA_0-2`（字符串已确认），
挑错通道 = 直接踩坏 RTOS 的内存；而且要先逆出某个通道的寄存器序列。
**判定**：不作为首选，但它是唯一"零代码执行"的 DRAM 读法，值得在模拟器里先试（模拟器有对应模型就能验证寄存器序列）。

---

## ④ RTOS 的关键数据结构在哪

### 4.1 地址口径（三行，必须背下来）

```
RTOS    VA 0x1_xxxxxxxx  →  PA = VA + 0x3_00000000
rtos.bin      文件偏移 o  →  PA = 0x4_0F926000 + o     (VA = 0x1_0F926000 + o)
compress_pr   文件偏移 o  →  PA = 0x4_1CA36000 + o     (VA = 0x1_1CA36000 + o)
```

**这两条口径被三个独立地址交叉验证过（◆）**：

| 交叉验证 | 本口径算出 | 既有报告 | 一致 |
|---|---|---|---|
| 密钥在镜像 `+0xC0B90` | PA `0x4_0F9E6B90` | 206 引用的外部结论 `0x4_0F9E6B90` | ✅ |
| DFD 关断补丁 `compress_pr +0x374450` | PA `0x4_1CDAA450` | 210 §7.2 的 `F` 补丁 `0x41CDAA450` | ✅ |
| DFD 门控字 VA `0x1_15BECF2C` | 落在 §4.3 的 55 MiB 系统内存内 | 185 §6 说它是 RTOS 侧全局状态字 | ✅ |

工具：`python work/rtosobs/addr.py <地址>` / `--va` / `--off` / `--app`。

### 4.2 物理内存地图（◆ 静态确证；完整 39 段见 `rtosobs/rtos_map.csv`）

```
0x00000000  低地址 SRAM / 复位跳板            ← 0x9B/0x5C 可达
0x08200000  EL3 boot monitor（84,144 B）      ← 0x9C 可写，0x9B/0x5C 可读
0x0820C480  EL3 stub 槽（VBAR_EL3-0x380）     ← 放 stub 的零 padding
0x0820C800  VBAR_EL3；+0x400 = vec_lowEL_a64_sync
0x0820CC2C  SMC 派发 BL 的低半字（原始 0xFC64）★ 开关
0x08400000  loader SRAM 64 KiB                ← stub 的中转缓冲
0x0840FFF0  boot 握手字（0xbeefcafe）
0x0C851000  IPCU 0/1/2（各 4 KiB）            ← RTOS↔Linux 门铃（32 位可读）
0x0D000000  GICD（64 KiB）+ 0x0D080000 GICC   ← RTOS 中断状态
0x0DFFB000  镜头释放输入（RTOS 轮询点）
0x0E700000  UART7（零售 DTB disabled）
0x14010000  boot-ctrl
─ 以上 32 位可寻址（服务模式能读）─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─
0x400180000 U-Boot / 0x400200000 gzip 内核 / 0x401290000 DTB
0x403700000 Linux RAM 窗口 160 MiB
0x40F926000 ★RTOS 镜像 rtos.bin（1,726,976 B = 1.65 MiB）
0x40F936800   EL1 向量表（镜像 +0x10800）
0x40F938020   T-Kernel 入口（镜像 +0x12020）
0x40F9CE000   外设/中断枚举表（0x28 B/项：SEN/SRO/B2B/B2R/R2Y/IPCU…）
0x40F9D66C0   T-Kernel 配置项名（TSysPrNum / TMaxTskId / TRealMemEnd / TSVCLimit …）
0x40F9E6B90   密钥区（镜像 +0xC0B90）★ 内容不入报告
0x40FABDF48   ★对象名表（1730 槽 × 8 B / 1572 个唯一真名）
0x40FBD0000   MMU 页表（启动 stub 自建）
0x41464EE20  ██ ★RTOS 内核系统内存（= .bss）起点     ██ ← 全部运行时状态在这里
0x417D3A5F0  ██ 终点：54.92 MiB ████████████████████
0x41CA36000  compress_pr 应用（36,160,000 B = 34.48 MiB）
0x4AC000000  IPC 描述块 / 0x4AC100000 buf 768 KiB / 0x4AC1C0000 sync 96 B
0x4ACF08000  audio 1.5 MiB
0x4C27E0000  video 帧环 180 MiB
```

### 4.3 ★核心发现：RTOS 的运行时状态全在一段 54.92 MiB 里

`rtos.bin` 的启动 stub（`rtos.dis` 0x40F926050–0x40F9260A8）是这么写的：

```
ldr  x6, =0x1_14660000      ; core0 启动栈顶（VA）
add  x6, x6, #0x3_00000000  ; → PA 0x4_14660000
mov  sp, x6
...
ldr  x4, =0                  ; 0
ldr  x5, =0x1_1464EE20       ; 起点
ldr  x6, =0x1_17D3A5F0       ; 终点
1: str  x4, [x5], #8         ; 全写 0
   cmp  x5, x6
   b.cc 1b
```

⇒ **`PA 0x4_1464EE20` – `0x4_17D3A5F0`（57,587,664 B = 54.92 MiB）是 RTOS 的 `.bss` / 内核系统内存**，
被启动 stub 显式清零。T-Kernel 的 kernel stack、对象控制块（TCB/SEMCB/DTQCB/FLGCB/MTXCB/MBXCB/ALMCB/…）、
任务栈、堆、全部全局变量（ready queue、当前任务指针、`TRealMemEnd` 附近的各种表）**都在这一块里**。

**这是本报告最有工程价值的一条**：
- 要"看到 RTOS 的内部情况"，**不需要扫 4 GiB**，只需要这 55 MiB；
- 55 MiB 用 `0x5C` 传输 = **2.8–3.7 分钟**；用 48 KiB 游标 stub = **1172 轮**；
- 交叉验证：报告 185 的 DFD 门控字 `VA 0x1_15BECF2C` 正好落在里面（+0x159E10C）。

**里面哪里有 TCB？** 静态给不出（对象是运行期从这块内存里分配的，不是静态数组）。
但**给得出定位方法**（这是模拟器那一轮要做的正事）：

| 要找 | 判据 | 怎么用 |
|---|---|---|
| TCB 数组/链表 | 一批 qword **互相指向**这块 55 MiB 内部（`objlnk` 的 next/prev） | 找出"指向 sysmem 内部的指针簇"，簇心就是对象表 |
| 任务保存的 PC | qword 落在 **compress_pr 的 VA 窗口** `0x1_1CA36000–0x1_1ECB2200` 或 RTOS 镜像窗口 `0x1_0F926000–0x1_0FACBA00` | 这些是上下文里的 `ELR`/返回地址 ⇒ 反查"哪个任务跑到哪" |
| 任务栈 | qword 指向 sysmem 内部、且那一带的"栈味"很重（一串返回地址） | 结合 SP 字段确认 TCB |
| 对象 ID/类型 | 8 字节名字（`TSK2212` 这类）若被拷进 CB，就能直接对上 §4.4 的名字表 | 名字表 ↔ CB 交叉 |
| ready queue / 当前任务 | 一小片连续 qword 全部指向 TCB 区，且随调度变化 | 采样两次做差分 |

**按价值排序，进这 55 MiB 先找这五样**（T-Kernel 1.00.01 的公开源码结构，◇ 待 dump 验证）：

| 序 | 目标 | 特征 | 找到后能回答什么 |
|---|---|---|---|
| 1 | **当前任务指针 `ctxtsk`**（+ `newctxtsk`/`nexttsk`） | 单个 qword，指向 TCB 区内部，**两次采样几乎总会变** | 现在哪个核在跑哪个任务 |
| 2 | **ready queue**（按优先级分档的 TCB 指针数组） | 一串 qword 全指向 TCB 区、长度为优先级档数、内容随调度变 | 谁就绪、优先级分布、有没有饥饿 |
| 3 | **TCB 本人**（`objlnk`(next/prev) 开头 + `tskstat`/`tskpri`/`stk`/`name` 等） | 同一区块内等间距结构，头两个 qword 互相指 | 每任务状态/优先级/SP/栈范围 |
| 4 | **保存的上下文**（TCB 里的 `x19–x30`/`ELR`/`SP`） | 其中 `ELR` 落在 `compress_pr` VA 窗口或 RTOS 镜像窗口 | **每个任务卡在哪一行代码** |
| 5 | **各任务栈** | 另一片区域、内容是"返回地址串" | 调用链（谁调了谁） |

> 注意：**T-Kernel 是"库式"内核、没有 syscall 门**（报告 136 §3.2.3），
> 任务切换是函数调用；所以上面的指针不是"内核栈里的调度器帧"，而是**普通全局变量**
> —— 这对观测是好事：**它们在 55 MiB 里是稳定地址，不会随调度漂移**。


### 4.4 镜像里的静态表（**可以按 PA 直接读，不需要中转**）

| 表 | 镜像偏移 | PA | 规模 | 用途 |
|---|---|---|---|---|
| EL1 向量表 | `0x10800` | `0x40F936800` | 2 KiB | 运行期会被填上真实 handler；读它就知道 RTOS 的异常入口 |
| 外设/中断枚举表 | `0xA8000` | `0x40F9CE000` | 0x28 B/项，含 `SEN/SRO0-1/B2B0-1/B2R/R2Y/IPCU0_0..7/HDMAC…` | **RTOS 的"中断/设备名册"**（998 条） |
| T-Kernel 配置项名 | `0xB06C0` | `0x40F9D66C0` | ~123 条字符串 | `TMaxTskId/TMaxSemId/TRealMemEnd/TSVCLimit/TSmpcallIpiIrq/…` |
| **对象名表** | `0x197F48` | **`0x40FABDF48`** | 1730 槽 × 8 B = 13,840 B | **1572 个对象名**（§4.5） |
| 指针表 | `0x197D80` | `0x40FABDD80` | 8 B/项 | 指向镜像内代码（`0x1_0F95xxxx`），疑似分发表 |

> `rtos/README.md` 里"全镜像没有任何绝对指针"这句话**是错的**：0x197D80 起就是一张绝对指针表，
> 启动 stub 的 0x1C8/0x1D0/0x218 也都是 64 位绝对地址。这条更正对后续静态分析很重要
> （有了绝对指针，就能从数据反推代码入口）。

### 4.5 对象名表 + 「60 个任务」的更正

`0x197F48` 起是 1730 个 8 字节名字槽（`<TYPE><3~4 位十进制>`，NUL 补齐；空槽写本类型占位名 `<TYPE>0000`）：

| 类型 | 唯一真名 |
|---|---:|
| TSK | **310** |
| SEM | **438** |
| DTQ | **274** |
| FLG | 194 |
| MTX | 149 |
| MPF | 89 |
| MBX | 49 |
| ALM | 38 |
| MPL | 21 |
| CYC | 10 |
| 合计 | **1572** |

**「60/103/62/38/31/12/9」是怎么来的**：`rtos_descriptor_tables.csv` 是按 **0x28（40）字节步长**
扫全镜像的（40 = 8×5 ⇒ 在这张 8 B/槽的表上**每 5 槽才看 1 槽**）。三条证据：

1. **比值**：公布的 60/103/62/38/31/12/9 与表里的 310/438/274/194/149/49/38 之比全部落在 **1/4.1–1/5.1**；
2. **残差**：把槽号按 mod 5 分类，其中一类恰好给出 `TSK=60, ALM=9, CYC=2`，与公布值逐项相同；
3. **铁证**：CSV 里那些"u0..u9 参数"就是相邻槽的 ASCII —— `843797332 = 0x324B5354 = "TSK2"`、
   `810370387 = 0x304D4553 = "SEM0"`、`827413572 = 0x31515444 = "DTQ1"`。

⇒ 那 345 条"T-Kernel 对象"是**同一张名字表被抽样后的结果**，不是对象清单。
**运行时到底有多少个活对象，只能读 §4.3 那块内存才知道。**
（完整名单：`work/rtosobs/objname_registry.csv`，可 `addr.py --find TSK1119` 反查地址。）

### 4.6 想回答的 5 个问题 → 要读什么 → 怎么读

| 问题 | 要读 | 手段 | 成本 |
|---|---|---|---|
| ① AF 状态机实际怎么跑（DFD/PDAF 每帧决策） | `0x374450`（DFD 可用性，PA `0x41CDAA450`）、`0x388100`、`0x33F920`（每帧服务，PA `0x41CD75920`）、`0x38DEF0`（AF 执行器，PA `0x41CDC3EF0`）、门控字 `PA 0x415BECF2C` | 模拟器断点计数/单步（**最快**）；真机只能靠 stub 高频搬 → 不现实，改为"采样两次差分" | 模拟器：小时级；真机：不推荐 |
| ② ISP 每块处理时间 | 枚举表 `0x40F9CE000`（332 条 ISP/AV 块）+ 各块中断 | 模拟器：无 ISP 模型；真机：GIC 差分轮询（60 Hz）能看"哪个中断在动" | 真机零风险，精度受采样率限制 |
| ③ 到底有多少任务、谁在跑、跑多久 | §4.3 的 TCB 区 + 每任务栈 | 模拟器：4 核 PC 采样/断点（209 已做过 40 轮） | 模拟器：分钟级；真机：需 55 MiB dump |
| ④ 渲染管线（UI 怎么画） | `compress_pr` 的 galcore/OpenVG（无符号，靠字符串定位）+ DISP 寄存器 | 模拟器：GC355 已建模，`--camera-ui` 能出 960×640 | 截图逐像素对比（185 已建方法） |
| ⑤ 内存布局（栈/堆/共享） | §4.2 整张地图 + 55 MiB 里的指针簇 | 静态（本报告）+ 一次 55 MiB dump | 10–25 分钟 |

---

## ⑤ 最小可行观测方案（可立刻做）

### 5.1 六步，按"风险从 0 到中"排

| 步 | 做什么 | 风险 | 上机次数 | 时间 | 产出 |
|---|---|---|---|---|---|
| **M0** | **离线固化地址口径**（本报告 + `rtosobs/`） | 0 | 0 | 已完成 | 地址工具、内存地图、对象名表 |
| **M1** | **服务模式只读探针**：`status` → 三个窗口 `blk` → **IPCU/GIC 差分轮询** | 0（只读 MMIO） | 1 | 30 min | "RTOS 在动"的证据：门铃/中断的时间线 |
| **M2** | **EL3 read-proof**：stub 把 `0x4_0F926000` 的 4 KiB 搬到 `0x08405000`，`0x5C` 读回，与本地 `rtos.bin[0:0x1000]` 比 | 低（写 SRAM + 改 1 半字，写回即恢复） | 1 | 1–2 h（含写 stub 工具） | **证明"这台机器能读 RTOS 内存"** + 证明"我们的镜像与该机一致" |
| **M3** | **1.7 MB 全镜像 dump**（36 轮） | 低 | 1 | 20–40 min | 逐字节比对：哪些地方和 `rtos.bin` 不同 ⇒ **静态分析能不能直接当运行期事实** |
| **M4** | **55 MiB 系统内存 dump**（游标 stub，1172 轮） | 中低 | 1–2 | 10–25 min 传输 + 离线解析 | **全部 TCB/队列/栈/全局** ⇒ 真正"看到 RTOS" |
| **M5** | 长期在线观测（`scullp0`） | 低 | — | 需先有进程 | 观测器（目前**不可做**，见 §3.4） |

**M1 的具体命令**（`svc.py` 已实测可用）：

```powershell
# 0) 进服务模式（P 档 + 单拍 + 按住 PLAY+AF-ON 开机），确认 04DA:2370
python work/ramanual/svc.py status
#    期望：switch=0xfc64 OFF/original、counter=0x0、stub slot EMPTY

# 1) 三个"已知安全"的只读窗口
python .../svc.py blk 0x00000000 1024 low.bin         # 复位跳板
python .../svc.py blk 0x08200000 0x14000 bootmon.bin  # EL3 boot monitor（可离线逆 SMC 派发）
python .../svc.py blk 0x08400000 0x10000 loader.bin   # loader SRAM（信箱/握手字）

# 2) 差分轮询：RTOS 的外部行为窗口（只读 MMIO）
python .../svc.py blk 0x0C851000 0x1000 ipcu0_1.bin   # 每隔 ~50 ms 再读一次
python .../svc.py blk 0x0D000000 0x1000 gicd_1.bin    # GICD ISENABLER/ISPENDR 段
#    离线 diff 连续采样 → 找出"在动"的偏移，再和相机动作对齐
```

**注意事项（报告 210 的实测教训）**：
- 读**未映射**地址（如 `0x00100000` 死洞）会让 handler 直接掉线 ⇒ **只读已知映射区**，`svc.py` 的 allowlist 就是干这个的；
- 读得太快会失步（"wedge"，只能断电重进）⇒ **分块、放慢、每块新进程、可断点续传**；
- 服务模式约 **4 分钟**自动关机，每 ~90 s 点一下触屏续命。

**M2 的 stub 骨架（示意，不是成品代码）**：

```asm
; 目标：把 PA 0x4_0F926000 的 4 KiB 复制到 0x08405000，然后返回
stub:
    mov  x9,  #0x0F926000          ; 低 32 位
    movk x9,  #0x4, lsl #32        ; x9 = 0x4_0F926000
    mov  x10, #0x08405000
    mov  x11, #0x200               ; 4 KiB / 8 B = 512 次
1:  ldr  x12, [x9], #8
    str  x12, [x10], #8
    subs x11, x11, #1
    b.ne 1b
    dsb  sy
    ; 用 SRAM 里的 counter++ 表示"我跑过了"
    ; 返回：保留原 BL 的返回值语义，或直接返回 0
```

投送：`0x9C` 把 stub 写进 `0x0820C480`（约 200 个半字 ≈ 0.7 s）→ 把 `0x0820CC2C` 从 `0xFC64` 改成
目标地址的低半字 → 触发一次 SMC（拍照）→ `0x5C` 读 `0x08405000` → **把 `0xFC64` 写回**。
**全流程不写 flash；拔电池 100% 恢复。**

### 5.2 判据（怎么算成功）

| 步 | 成功判据 | 失败意味着 |
|---|---|---|
| M1 | `0x5C` 能稳定读出 IPCU/GIC 块；连续两次采样有差异（说明 RTOS 在动） | 地址没映射 / handler 太脆 → 缩小窗口、放慢 |
| M2 | `0x08405000` 的 4 KiB 与本地 `rtos.bin[0:0x1000]` **逐字节相同** | stub 没跑 / 地址算错 / 镜像版本不同（三者都可区分：看 counter 有没有涨） |
| M3 | 1.7 MB 全等 ⇒ 静态分析可信；局部不等 ⇒ 定位出"运行期补丁/版本差异" | — |
| M4 | 在 55 MiB 里能找出 **≥ 数十个** 符合 TCB 特征的簇，且指向 compress_pr VA 窗口的 qword 数量与任务数同量级 | 指针判据要重做，回模拟器校准 |

### 5.3 为什么不先做 M4

M4 是"真正看到 RTOS"，但**解析器还没写**。在拿到 55 MiB 二进制以后，
如果没有"TCB 长什么样"的先验，只能靠猜。**先在模拟器里把结构读懂（§⑥），再上真机搬数据**——
这就是为什么推荐顺序是 E → A → B → C。

---

## ⑥ 模拟器能做到什么（重点）

### 6.1 它是什么

| 项 | 值 |
|---|---|
| 位置 | 209（`yp@…`），`~/s5m2-emulator`（QEMU **9.2.4** + 自制机器模型 `s5m2.c`）、`~/emus5m2x/x27`（S5M2X 六组件）、`~/emumax`（工具与证据） |
| 建模 | 4×Cortex-A53（**CPU0 = Linux，CPU1–3 = RTOS**，与真机的 0–2/3 相反）、GC355（`S5M2_GPU_VG=gc355`）、NAND（**只读**）、SD、部分 I2C、UART7 可选 |
| 稳定性 | 7/7 稳定起到首屏 + `PSM:… bootup done`；`uid=0` root shell 在 `ttyUSI1`（需 `S5M2_UART_EXTRA=7` + 改 DTB） |
| 已验证能力 | 运行时内存补丁（`devmem3` 任意 PA 读写）、执行证明（断点计数 84→0）、全 DRAM 搜 VPMN 0 命中、`policy` 位翻转、截图逐像素比对（报告 185） |

### 6.2 观测能力清单（这是它最强的地方）

| 能力 | 怎么做 | 已经用过吗 |
|---|---|---|
| **读全 4 GiB 内存** | QMP `pmemsave`：**4.04 GB / 5.5 s** | ✅ 185（证明 7 个 NBG 模型不在内存里） |
| **按块读/写内存** | QMP `memsave`/`pmemsave`；guest 内 `/usr/pvc/bin/devmem3 <pa> w [val]`（8 B/次，自带回读） | ✅ 185（三套补丁全命中） |
| **读任意核的寄存器/PC** | QMP `human-monitor-command {"command-line":"info registers"}`（209 用 40 轮 × 4 核做 PC 采样） | ✅ 209 |
| **断点 + 执行计数** | gdbstub `Z0`（**`Z1` 硬件断点在本 build 是空操作，别用**） | ✅ 185（84→0 / 105→0） |
| **读写观察点** | gdbstub `Z3`/`Z4` | ✅ 177 |
| **单步 / 改 PC / 改寄存器** | gdbstub `s` / `P` / `pc` 写入 | ◇ 未用，但接口在 |
| **执行流日志** | `-d in_asm` / `-d exec` + `-dfilter 0x1_0F9xxxxx`（标准 QEMU 功能；本项目的自制 build 未实测过吞吐） | ○ 未用 |
| **确定性指令计数** | `-icount shift=N,sleep=off`（配合 `-d exec` 或 TCG plugin 可做每 PC 计数/覆盖率） | ○ 未用（QEMU 9.2 自带 `contrib/plugins/libinsn.so`） |
| **按键 + 截图 + 逐像素比** | QMP `input-send-event` / `screendump ppm` | ✅ 185（`ImageChops.difference().getbbox()==None`） |
| **改机器模型（补硬件）** | 改 `qemu/s5m2.c`（`S5M2_BUILD_JOBS=8 build.sh` 增量编译） | ✅ 185（`S5M2_LENS_LOCKED/GPIO/GPIO_PA/TRACE`、`S5M2_I2C_TRACE`） |

**具体 recipe（照抄可用）**：

```bash
# 起机（带 gdb + QMP）—— 见报告 185 附录 / 209 附录 A
export S5M2_UART_EXTRA=7 S5M2_RTOS_ANY=1 S5M2_TIMEOUT=0
setsid ./emulator/run.sh --kernel ~/emus5m2x/x27/kernel_x27.img --camera-ui --display none \
  --args "rdinit=/sbin/finit root=/dev/mtdblock0 ... console=ttyUSI0,115200n8 mem=160M rootdelay=30" \
  --dtb ~/emus5m2x/fin/dtb_uart1.dtb --rootfs1 … --rootfs2 … \
  --rtos ~/emus5m2x/x27/rtos_x27.bin --nand-raw ~/emus5m2x/nand/s5m2x-pristine.raw \
  --rtos-payload ~/emus5m2x/06_compress_pr.v27x.bin \
  --qemu-args "-gdb tcp::1234 -qmp unix:/tmp/qmp.sock,server,nowait -serial tcp:127.0.0.1:7021,server=on,wait=off"

# gdb：看 4 个核在干什么
gdb -q -ex 'target remote :1234' -ex 'info threads' -ex 'thread apply all p/x $pc'

# 读 55 MiB 系统内存（一次 dump，离线解析）
#   QMP: {"execute":"qmp_capabilities"} → {"execute":"pmemsave","arguments":
#         {"val":0x41464EE20,"size":57587664,"filename":"/tmp/sysmem.bin"}}

# 断点计数（示例：DFD 每帧服务 0x33F920 → VA 0x1_1CD75920）
python3 bp.py --bp 11cd75920 --z0 --ack --secs 4
```

### 6.3 模拟器的**关键缺口**（必须说清楚）

| 缺口 | 后果 | 补法（成本递增） |
|---|---|---|
| **没有 sensor / ISP / 编码模型** | RTOS 的成像相关任务**根本不跑**：209 实测三个 RTOS 核 **idle/自旋**，没有任何业务任务 | ① 在机器模型里加一个**定时器驱动的"帧起始中断"**（每 16.7 ms 抬一次），让帧循环任务跑起来——**这是让模拟器真正有用起来的最小改动，约 50 行**；② 假 ISP（不推荐，185 §5.2） |
| 没有镜头串行协议 | AF/DFD 不可达（185：给了释放位会弹 "lens is not attached properly" 然后停在那） | 假镜头：CSIO8 `0x0DE00000` 的 RX 侧回一帧镜头 ID（185 已定位候选端点） |
| NAND 只读 | 不能测更新/写 flash | 不需要（本任务不做） |
| 无 cache 一致性模型 | **模拟器里"写内存立刻生效"，真机不一定**（RTOS 核的 D-cache 可能有旧行） | 真机上必须 `dc civac`/`ic ialluis`；**别把模拟器的成功当真实机成功** |
| TCG 时序 ≠ 真机时序 | 不能用模拟器测"真实 CPU 占用率" | 只能测"相对忙碌/调用次数"，不能测 us 级耗时 |
| 无 USB device 控制器 | 不能从外部主机走 PTP/USB | 协议层可在 guest 内用 socket 做（`ptpip` 是 Linux 进程） |

### 6.4 所以模拟器在这件事上的定位

> **模拟器不是"替代真机"，而是"先把数据结构读懂、把解析器写好、把判据验证好"的地方。**
> 现在缺的那 50 行"帧起始中断"是**投入产出比最高的一步**：加上它，RTOS 的帧循环/ISP 任务才会跑，
> 调度器才有东西可看，§4.3 那 55 MiB 里的 TCB 才会"活"起来。

---

## ⑦ 推荐顺序

```
第 1 步（现在，0 风险，1–2 天）
  模拟器：加"帧起始中断"→ 起机 → QMP dump 55 MiB → gdb 找 TCB/ready queue → 写离线解析器
  产出：TCB 结构定义 + 解析脚本 + "任务在跑"的截图/计数
        ↓
第 2 步（真机，0 风险，30 分钟）
  服务模式只读：status + 三窗口 blk + IPCU/GIC 差分轮询
  产出：RTOS 外部行为时间线（证明"能看到它在动"）
        ↓
第 3 步（真机，低风险，1 次上机）
  EL3 read-proof：4 KiB 搬运 + 与 rtos.bin 逐字节比
  产出：通路成立（这一步是整个真机方案的地基）
        ↓
第 4 步（真机，低风险，1 次上机）
  1.7 MB 全镜像 dump + 比对
  产出：静态分析可信度 / 版本差异
        ↓
第 5 步（真机，中低风险）
  55 MiB 系统内存 dump（1172 轮，10–25 分钟）→ 用第 1 步的解析器读出全部 TCB/队列/栈
  产出：**真正"看到 RTOS"**
        ↓
第 6 步（可选，高前置）
  Linux 侧 scullp0 观测器 —— 只有需要"长期在线观测"时才值得做
```

**明确不要做的**：

| 不要 | 为什么 |
|---|---|
| 用 `0x9B` 扫一段内存 | 570 B/s：1.7 MB 要 50 分钟，55 MiB 要 28 小时，4 GiB 要 87 天 |
| 以为"服务模式能读 RTOS 内存" | 地址只有 32 位，够不到 `0x4_xxxxxxxx` |
| 在还没做 T3 备份时**写** DRAM | 读最坏是挂死；写错 RTOS 代码会 `b .` 静默挂死（报告 177 的失败形态） |
| 改完 `0x0820CC2C` 不写回 | stub 会一直挂着，任何 SMC 都走它；写完立刻回读确认 `0xFC64` |
| 把"60 个任务"当事实 | 那是抽样假象（§4.5）；真实数量要靠 §4.3 那块内存数 |
| 把模拟器的观测结果直接当"真机 CPU 占用" | TCG 时序不是真机时序；无 cache 模型 |

---

## 附录 A · 地址速查

```
── 服务模式可达（32 位）─────────────────────────────
0x00000000            复位跳板
0x08200000–0x082148B0 EL3 boot monitor（0x9C 可写）
0x0820C480–0x0820C800 EL3 stub 槽
0x0820C800            VBAR_EL3（SMC 向量 = +0x400）
0x0820CC2C            SMC 派发 BL 低半字（原始 0xFC64 ★开关）
0x08400000–0x0840FFFF loader SRAM 64 KiB（stub 中转）
0x084024D0            counter
0x0840FFF0            boot 握手字 0xbeefcafe
0x0C851000/52000/53000 IPCU 0/1/2（各 4 KiB）
0x0D000000            GICD 64 KiB；0x0D080000 GICC
0x0D150000            misc（boot image offset @0x0D154024）
0x0DFFB000            镜头释放输入
0x0E700000            UART7（数据口 0x0E700070）
0x14010000            boot-ctrl
0x19830000 SD / 0x19880000 USB3
── DRAM（36 位，服务模式够不到）────────────────────
0x400180000 U-Boot | 0x400200000 gzip 内核 | 0x401290000 DTB
0x403700000 Linux RAM 160 MiB
0x40F926000 ★RTOS 镜像（1,726,976 B）
0x40F936800   EL1 向量表（+0x10800）
0x40F938020   T-Kernel 入口（+0x12020）
0x40F9CE000   外设/中断枚举表（0x28 B/项）
0x40F9D66C0   T-Kernel 配置项名
0x40F9E6B90   密钥区（+0xC0B90）★ 内容不入报告
0x40FABDF48   ★对象名表（1730 × 8 B / 1572 名）
0x40FBD0000   MMU 页表
0x41464EE20–0x417D3A5F0  ★★RTOS 内核系统内存 54.92 MiB（全部运行时状态）
0x41CA36000   compress_pr（36,160,000 B）
0x4AC000000  IPC 描述块 | 0x4AC100000 buf 768 KiB | 0x4AC1C0000 sync 96 B
0x4ACF08000  audio 1.5 MiB | 0x4C27E0000 video 180 MiB
```

## 附录 B · 命令速查

```powershell
# 地址换算 / 这是哪一块 / 对象名反查
$py = "C:\Users\<user>\.dsh/dsh-runtimes/dsh-primary-runtime/dependencies/python/python.exe"
& $py work/rtosobs/addr.py 0x40F926000
& $py work/rtosobs/addr.py --va 0x10F926000
& $py work/rtosobs/addr.py --off 0x197F48
& $py work/rtosobs/addr.py --app 0x374450
& $py work/rtosobs/addr.py --find TSK1119
& $py work/rtosobs/addr.py --names

# 服务模式（已实测可用；详见报告 210）
python work/ramanual/svc.py status
python work/ramanual/svc.py read 0x0820CC2C
python work/ramanual/svc.py blk 0x08200000 0x14000 bootmon.bin
python work/ramanual/svc.py blk 0x08400000 0x10000 loader.bin
python work/ramanual/svc.py blk 0x0C851000 0x1000 ipcu0.bin

# 模拟器（209 上）
python3 gs.py 7020 -c 'id'                     # guest root shell
python3 bp.py --bp 11cd75920 --z0 --secs 4     # 断点计数
python3 qk.py /tmp/qmp.sock x.json             # pmemsave / 截图 / 按键
```

## 附录 C · 对既有报告的修正

| # | 位置 | 原文 | 修正 |
|---|---|---|---|
| 1 | 136 §3.3.1、209 §4.2、任务书 | 「60 个 TSK / 103 SEM / 62 DTQ / 38 FLG / 31 MTX / 12 MBX / 9 ALM / 24 TM」 | **是 40 B 步长抽样假象**；静态登记名共 **1572** 个（TSK 310 / SEM 438 / DTQ 274 / FLG 194 / MTX 149 / MPF 89 / MBX 49 / ALM 38 / MPL 21 / CYC 10）。活对象数必须运行期数（§4.5） |
| 2 | 210 §2.5、任务书方案 A | 「用服务模式 `0x9B` 慢慢扫一段（比如 RTOS 的 .data 段）」 | **不成立**：地址字段 32 位，DRAM 在 `0x4_0000_0000`。`0x9B`/`0x5C` 一个字节都读不到 RTOS 内存（§3.1/§2.2） |
| 3 | `unpacked/rtos/README.md`「关键结论」 | 「没有任何『镜像内绝对指针』（u32/u64 扫描均为 0）」 | **错**：`0x197D80` 起是一张 8 B/项绝对指针表（指向 `0x1_0F95xxxx`）；启动 stub 的 `0x1C8/0x1D0/0x218` 也是 64 位绝对地址。这条更正让"从数据表反推代码入口"变得可行 |
| 4 | 210 §4.4 / 任务书 | 「4 GB 要读多久」 | 4 GiB 用 `0x5C` = 3–5 h（但**够不到**）；用 `0x9B` = 87 天。真正的目标是 55 MiB，2.8–3.7 min（§3.1） |
| 5 | 209 §4.2 | 「RTOS 三核在模拟器稳态 idle」 | 现象正确，**原因需要补充**：机器模型没有 sensor/ISP/编码，帧循环任务没有事件可等 ⇒ 不是"RTOS 什么都没干"，是"模拟器不会让它干"（§6.3） |

## 附录 D · 本报告的边界（诚实清单）

- ◆ **静态确证**：地址口径、55 MiB 系统内存区间、对象名表与 1572 个名字、39 段内存地图、
  「60 个任务」是抽样假象、服务模式够不到 DRAM、Linux 侧 tracepoint/设备节点清单。
- ◆ **引用既有实测**：`0x5C` 250 KB/s、`0x9B/0x9C/0x5C` 可用、模拟器各能力、`EXMEM` 任意 PA 读写。
- ◇ **推断**：单次 USB 事务 0.5–0.67 ms（由 `0x5C` 实测反推）；EL3 写 DRAM 需要 cache 维护；
  游标 stub 的轮数/耗时；IPCU/GIC 差分轮询能看出多少信息。
- ○ **未验证**：EL3 stub 在本机上的实际行为（要上机）；DMA 直搬（§3.5）；
  模拟器 `-d in_asm/exec`、`-icount`、TCG plugin 在本 build 上的可用性。
- **没做**：没有接触任何相机；没有写任何 flash；没有改 `rtos.bin` 或 `compress_pr`。

---

*报告 212 完。工具与数据：`work/rtosobs/`。*