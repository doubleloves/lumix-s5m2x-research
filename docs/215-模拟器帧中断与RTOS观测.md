# 215 · 给 S5M2X 模拟器加"帧起始中断"，并真正看到 RTOS

> 报告 215 / 2026-12-02
> 对象：LUMIX DC-S5M2X V2.7 的 QEMU 模拟器（209：`~/s5m2-emulator`，QEMU 9.2.4，机器模型 `s5m2`）
> 组件：`~/emus5m2x/x27/`（rtos / kernel / dtb / rootfs）+ `06_compress_pr.v27x.bin`
> 手段：**只改模拟器**（机器模型 + 启动脚本），不碰真机、不写 flash、不改固件
> 产物：`work\emuirq\`（补丁、脚本、64 MiB 内存 dump、TCB 表）
> 口径：◆ 实测 / ◇ 推断 / ○ 未验证

---

## ① 一句话结论

**帧起始中断加上了，而且是真送达的：INTID 187、60 Hz、边沿触发、路由到 CPU1；
RTOS 的 SEN 中断链（`0x11DABA230 → 0x11DAB8F40`）实测 **54.9 次/秒**，
CPU1 的 idle 循环也被同样频率唤醒（54.8 次/秒），对照组（同一启动、去掉帧中断）是 **0 次/3 秒**。**

但"RTOS 跑起来"只到 **中断/空闲任务** 这一层：

1. **三核在跑，但不是业务任务**：三核当前任务都是各自的 idle 任务
   `TSK1002 / TSK2003 / TSK4004`（entry `0x11D5E6580`，优先级 125），
   99% 的 PC 采样落在 `0x11D5E6598`（WFI 之后的 idle 循环）。
2. **AF 状态机没跑**：`0x33F920`（DFD 每帧服务）、`0x374450`（DFD 可用性）、
   `0x38DEF0`（AF 执行器）、`0x939F40`（帧循环）、以及唯一的 AF 任务 `IAFPTSK`
   的入口，**全部 0 命中/3 秒**。
3. **卡点不在调度器，在"相机没进入实时取景"**：模拟器启动后停在
   *"Please set the time zone"* 首屏（截图 `ctrl.png`），没有进取景模式；
   加上没有镜头握手/ISP 数据，AF 链路的门根本没打开。

顺带把 TCB 结构读出来了：**508 个 TCB 槽（0x150 步长），310 个 `TSK####`
与静态名表（除哨兵 `TSK0000` 外的 310 个）集合完全一致，另外 198 个是命名硬件流水线任务**
（`IPCUS`×24、`IPCUR`×24、`SEN_*`、`SRO*`、`B2B*`、`IPU*`、`LTM*`、`TDNR*`、
`VIFPV*`、`IAFPTSK`…）。"60 个任务"这个旧口径可以彻底退役了。

### 1.1 对四个"特别要回答"的直接回答

| 问题 | 回答 |
|---|---|
| **帧中断加上了吗？** | **加上了。** INTID 187、60 Hz、边沿触发、路由 CPU1；首脉冲日志 `enabled=1 group=1 prio=80 route=0`；累计 8040 个脉冲。 |
| **RTOS 三核 PC 有变化吗？** | **PC 采样看不出（仍 99% 在 idle 循环 `0x11D5E6598`），但断点证明每帧都醒一次**：idle 循环 54.8/s、SEN wrapper 54.9/s；同一配置去掉帧中断是 **0/s**。业务任务的 PC 没有因此出现。 |
| **`tcb_table.csv` 解析出了什么？** | **508 个 TCB 槽**（0x150 步长，PA `0x4_17D7D2B0`）；**310 个 `TSK####` 与静态名表集合完全一致**（名表多一个哨兵 `TSK0000`）；**198 个命名流水线任务**；当前三核是 idle 任务 `TSK1002/2003/4004`；`IAFPTSK` 存在但从未运行。详见 `tcb_table_frame2.csv`。 |
| **能不能看到 AF 状态机在跑？** | **不能。** `0x33F920` / `0x374450` / `0x38DEF0` / `0x939F40` / `IAFPTSK` 入口全部 **0 命中/3 s**。 |
| **没跑起来卡在哪？** | 卡在**相机没进入实时取景**：屏幕停在 *"Please set the time zone"*（`ctrl.png`），没有镜头握手/ISP 数据；帧中断只到 SEN/CE ISR，没有打开 AF 业务链的门。**不是调度器卡住。** |

---

## ② 模拟器现状（本轮实测）

### 2.1 机器模型里已经有什么

| 类别 | 已建模 | 备注 |
|---|---|---|
| CPU | 4×Cortex-A53 | CPU0=Linux（affinity 3），CPU1–3=RTOS（affinity 0/1/2） |
| 中断 | GICv3（distributor + 4 个 redistributor） | `num-irq=416`；T-Kernel 走 Group 1 |
| 串口 | 8×USIO UART | UART1 → 控制台；UART7 可选 |
| 存储 | NAND（只读）、SD×2 | NAND 命令立即完成 |
| 影像外设 | SENTOP / 8 个 sensor bank / CSIO8 / RSZ / TDNR / LTM / B2B / B2R / R2Y / IPU / JPEG / DISP / GPU GC355 | 部分只在 `S5M2_ISP_EXPERIMENTAL` 下创建 |
| 其它 | I2C×3、ADC、IPCU 门铃、shared_commem、reload timers | |

RTOS 启动方式：`S5M2_RTOS_DELAY_MS=4000`，4 秒后 CPU1–3 从
`0x4_0F926000` 进入 RTOS，跑完清 BSS/握手后到 T-Kernel 入口 `0x4_0F938020`。

### 2.2 本轮启动的实测状态

用 `probe.py` 起机，等到 Linux 打出 `PSM:… bootup done`（约 39 s），然后：

- **GICD 内部状态**（机器模型内部位图，不是 MMIO 读）：
  - `GICD_CTLR = 0x00000053` → `DS=1` + `ARE=1` + `EnableGrp0=1` + `EnableGrp1NS=1`
  - 启动后 **227 / 384 个 SPI 处于使能状态**（是 bootloader 预配还是 RTOS 自己配的，
    本轮没有区分；模型注释只说过 PPI 在真机上由 bootloader 预配，SPI 未定论）
  - 使能位图（13 个 32-bit bank，从 INTID 32 开始）：
    ```
    [ 32] f807fc3c   [ 64] 47e01807   [ 96] 87fff868
    [128] ffafff00   [160] fff7feff   [192] 21e0ffff
    [224] 46a40081   [256] ffe501f9   [288] fffffe7f
    [320] ca65ffff   [352] e00403c4   [384] 110e0a3f
    ```
- **中断名表**（`0x4_0F9CE000`，0x28 B/项）本轮确认 **168 项、INTID 159–329**：
  `IPCU0_5 … MWSD2`。关键项：`SEN=187`、`SENPRC=188`、`SRO0=189`、`B2B0=193`、
  `NOC=181`、`IPCU2_1=171`、`CIPCU0=298`、`MWEMMC=326`。

### 2.3 RTOS 在等什么

- 启动后没有真实 sensor 出帧、没有 ISP 完成事件、没有镜头串行握手。
- 三核最终都落到 **per-CPU idle 任务**（见 §⑤），在 `0x11D5E6598` 的
  `wfi` 循环里等中断。
- 也就是说：**不是"RTOS 不干活"，是"没有任何业务事件让它干"**。
  这正是报告 212 §6.3 的判断，本轮把它从"推断"变成了"有 TCB/PC/断点证据"。

### 2.4 一个必须先说清楚的坑：GICD 的 MMIO 读恒为 0

- QMP `pmemsave 0x0D000000` 和 HMP `xp /32wx 0x0D000000` 读出来 **全 0**；
- 但机器模型内部打印 `gic->gicd_ctlr = 0x53`、`enabled` 位图非 0、中断实际能送达。
- 说明这个 build 的 **GICD MMIO 读路径**（monitor / CPU 地址空间）有问题，
  不能作为"GIC 没配置"的证据。本报告所有 GIC 状态都来自 **模型内部位图转储**
  （`S5M2_GIC_DUMP_MS`）。
- ○ 待查：是 monitor 读路径不走 device MMIO，还是 GICv3 的 `attrs.secure`
  在这个机器上被置成了别的值。

---

## ③ 帧起始中断的实现

### 3.1 设计

真机上 ISP/sensor 每帧（≈60 Hz）给 RTOS 一个中断，帧循环任务被唤醒。
模拟器没有这个事件，所以加一个 **QEMU 虚拟定时器**：

```
每 16.667 ms：
  1) 把目标 INTID 配成 Group 1 / 使能 / 边沿触发 / 优先级 0x80 / 路由 CPU1
  2) 向 GIC 的对应 SPI 输入打一个窄脉冲（qemu_irq_pulse）
  3) 计数 +1，重新 arm 定时器
```

### 3.2 代码位置与开关

文件：`~/s5m2-emulator/emulator/qemu/s5m2.c`（209）
新增：

| 函数 | 作用 |
|---|---|
| `s5m2_frame_gic_prepare()` | 配 GIC：group/enable/edge/priority/route |
| `s5m2_frame_irq_cb()` | 定时器回调：每帧一个脉冲 |
| `s5m2_gic_dump_cb()` | 打印 GIC 内部 `en/pend/act/grp/lvl` 位图 |
| `s5m2_spi_quiet_cb()` | 实验用：只保留白名单 SPI，其余全摘掉 |

环境变量：

| 变量 | 默认 | 说明 |
|---|---|---|
| `S5M2_FRAME_IRQ` | 无 | INTID（**不是 SPI 编号**）；187=SEN |
| `S5M2_FRAME_HZ` | 60 | 频率 |
| `S5M2_FRAME_DELAY_MS` | 45000 | 第一次脉冲前的延时 |
| `S5M2_FRAME_VERBOSE` | 无 | 每秒打印一次累计次数 |
| `S5M2_GIC_DUMP_MS` | 8000 | 首次转储时间 |
| `S5M2_GIC_DUMP_EVERY_MS` | 0 | 周期转储 |
| `S5M2_GIC_DISABLE` | 无 | 静默指定 INTID（逗号分隔） |
| `S5M2_SPI_QUIET_MS` | 无 | 到点后摘掉除白名单外的所有 SPI |
| `S5M2_SPI_KEEP` | 无 | 白名单 INTID（逗号分隔） |

`run.sh` 加了一个开关：`S5M2_DISABLE_SENSOR_SYNC=1` 时不导出
`S5M2_SENSOR_SYNC`（模型自带的 SGVHD→INTID 181 的 60 Hz 事件），
避免和本实验的帧中断混在一起。

### 3.3 两个 QEMU 内部的坑（这是本轮最费时间的部分）

**坑 1：`qemu_irq_pulse()` 的高电平宽度是 0。**
`qemu_irq_pulse()` 就是 `set_irq(1); set_irq(0);` 两次同步调用。
对 **电平触发** 的 SPI，GIC 只在 `level==1` 期间把 pending 算作有效；
脉冲一落，pending 就没了，中断直接丢失（GICD 里 `pend=0`，CPU 永远收不到）。
⇒ **必须把目标 SPI 设成边沿触发**（`GICD_ICFGR` / `gicv3_gicd_edge_trigger_set()`），
0→1 边沿把 pending 锁存住。

**坑 2：直接改 `gic->gicd_irouter[]` 不会更新路由缓存。**
QEMU 的 `gicv3_update_noirqset()` 用的是 `gic->gicd_irouter_target[]`；
这个数组只在 **写 GICD_IROUTER 寄存器** 时更新。只改 `gicd_irouter[]`，
缓存还是 NULL，`gicv3_update()` 会"中断保持 pending、但不转发给任何 CPU"。
⇒ 本实现显式把 `gicd_irouter_target[intid]` 指到 QEMU CPU1 的
`GICv3CPUState`（affinity 0），或者走 IROUTER 的 MMIO 写路径。

### 3.4 怎么起、怎么回滚

```bash
# 209 上
cd ~/s5m2-emulator

# 起一个"只留帧中断"的实验
env S5M2_DISABLE_SENSOR_SYNC=1 \
    S5M2_SPI_QUIET_MS=40000 S5M2_SPI_KEEP=187 \
    S5M2_FRAME_IRQ=187 S5M2_FRAME_HZ=60 \
    S5M2_FRAME_DELAY_MS=45000 S5M2_FRAME_VERBOSE=1 \
  python3 ~/emuirq/probe.py --tag frame2 --samples 120 --interval 0.25 --after 1 \
    --gdb-port 12395 --keep \
    --dump 0x41464EE20:0x4000000:sysmem_frame2.bin
```

回滚：

```bash
cd ~/s5m2-emulator/emulator
cp qemu/s5m2.c.pre-emuirq qemu/s5m2.c
cp run.sh.pre-emuirq run.sh
S5M2_BUILD_JOBS=8 ./build.sh
```

补丁产物：`work\emuirq\s5m2-frame-irq.patch`（242 行）、
`run-sensor-sync.patch`（13 行）。

---

## ④ 验证结果（RTOS 到底有没有被唤醒）

### 4.1 脉冲确实在发

QEMU 日志（`frame2-qemu.log`）：

```
s5m2: 帧起始中断 INTID 187 @ 60 Hz，45000 ms 后开始
s5m2: SPI 静默将在 40000 ms 后执行（保留 1 个）
s5m2: SPI 静默：移除 383 个 INTID，保留 1 个
s5m2: 帧中断 187 首个脉冲：GICD_CTLR=00000053 enabled=1 group=1 prio=80 route=0
s5m2: 帧中断 187 已发 60 次
...
s5m2: 帧中断 187 已发 8040 次
```

- 首脉冲时 GIC 侧确认：`enabled=1, group=1, prio=80, route=0`。
- 每秒 +60 次，累计 8040 次（≈134 s）。

### 4.2 关键：用"步进断点"测真实频率

**测量陷阱**：QEMU 的 gdbstub 对裸 RSP 客户端不会自动跨过软件断点。
直接 `continue` 会反复停在同一条指令上，得到 **~786 次/秒** 的假频率。
必须按 `z0 → s → Z0 → c` 的顺序"拆-单步-重装-继续"。

步进计数结果（每次 3.0 s）：

| 地址 | 含义 | 命中 | 折算 |
|---|---|---:|---:|
| `0x11DABA230` | INTID 187（SEN）的 per-IRQ wrapper | 165 | **54.9 /s** |
| `0x11DAB8F40` | CE 公共 ISR（wrapper 调它） | 165 | **54.9 /s** |
| `0x11D5E659C` | CPU idle 循环（WFI 之后） | 165 | **54.8 /s** |

**对照组**（同一启动配置、`SPI_QUIET` 保留 187、但 **不设** `S5M2_FRAME_IRQ`）：

| 地址 | 命中 |
|---|---:|
| `0x11D5E659C`（idle 循环） | **0 / 3.0 s** |
| `0x11DABA230`（SEN wrapper） | **0 / 3.0 s** |

⇒ 因果链成立：**帧中断 → SEN wrapper → CE ISR → CPU 从 WFI 醒来**，
每次一帧、约 55 次/秒（60 Hz 扣掉测量开销）。

### 4.3 PC 采样为什么"看不出变化"

用 QMP `info registers` 对 4 核采样（`frame2.json`，120 轮 × 0.25 s）：

| 核 | 采样到的 PC | 占比 |
|---|---|---|
| CPU0（Linux） | `0xffffff8008117090` | 100% |
| CPU1（RTOS aff0） | `0x11d5e6598` | 98/99 |
| CPU2（RTOS aff1） | `0x11d5e6598` | 99/99 |
| CPU3（RTOS aff2） | `0x11d5e6598` | 99/99 |

原因：ISR 很短（CE ISR 只读几个寄存器、清状态、返回），
PC 采样命中 ISR 的概率极低；**PC 采样适合看"长时间在跑什么"，
不适合看"每秒 60 次的短中断"**。这也是为什么必须用断点计数。
⇒ 对"RTOS 三核 PC 有变化吗"的诚实回答：
**肉眼 PC 分布没变（仍 99% idle），但断点计数证明每帧都被唤醒一次；
业务任务的 PC 没有因此出现。**

### 4.4 AF 状态机：0 命中

同样用步进断点，3 秒：

| 地址 | 对应 | 命中 |
|---|---|---:|
| `0x11CD75920` | `0x33F920` DFD 每帧服务（报告 185/212 口径） | **0** |
| `0x11CDAA450` | `0x374450` DFD 可用性判定 | **0** |
| `0x11CDC3EF0` | `0x38DEF0` AF 执行器 | **0** |
| `0x11D36FF40` | `0x939F40` 帧循环 | **0** |
| `0x11DA79620` | `IAFPTSK`（唯一的 AF 命名任务）入口 | **0** |

（这些地址在 x27 运行时镜像里都验证过是合法函数序言；但
"x27 的 `0x33F920` 与 V3.7 的 `0x33F920` 是同一个函数"这一点是
按报告 185/212 的地址口径引用的，未做符号级复核——◇。）

### 4.5 一个重要的修正：早期"247/259 风暴"数字不可信

本轮最初用裸 RSP 断点在 IRQ 入口 `0x10F95B13C` 采样，得到：
- INTID 181、247、259 各出现过；
- 每个都是 ~800 次/秒。

后来发现这是 **断点重入假象**（见 §4.2）：第一次停在中段后，
后续 `continue` 反复停在同一条指令，INTID 是第一次的真实值，频率是假的。
**"RTOS 被 800 Hz 中断淹没"这个结论不成立。**
真实情况是：启动期确实有 181/247/259 等中断（至少各一次），
但速率未量化；`SPI_QUIET` 之后是真正的 0 中断（对照组 0 命中）。
⇒ 报告 209 说的"RTOS 三核 idle"在现象上没错，但原因要写成
"在跑 per-CPU idle 任务、等业务事件"，不是"卡在中断风暴里"。

---

## ⑤ RTOS 观测结果

### 5.1 TCB 池在哪、长什么样

从 64 MiB 系统内存 dump（PA `0x4_1464EE20` 起，`sysmem_frame2.bin`）
解析出 TCB 池：

```
TCB 池 VA  0x1_17D7D2B0   PA 0x4_17D7D2B0
槽数       508
步长       0x150
```

字段（实测偏移，◇ 待 T-Kernel 源码核对）：

| 偏移 | 内容 | 例 |
|---|---|---|
| `+0x00` | 链表 next / 自指（空闲/哨兵） | `0x117D7D400` |
| `+0x10` | 任务 ID = `0x1000000 \| id` | `0x1000083` |
| `+0x28` | 任务入口 PC | `0x11D5E6580`（idle） |
| `+0x38` | 栈属性/大小 | `0x0001010000004000` |
| `+0x40` | 优先级（低字节） | `0x7D`=125（idle） |
| `+0x98` | 栈大小（idle=0） | |
| `+0x120` | SP | |
| `+0x140` | 任务名 `char[8]` | `TSK1002` |

### 5.2 508 个槽、310 个 TSK、198 个命名任务

`tcb_table_frame2.csv` 统计：

| 项 | 数量 |
|---|---:|
| TCB 槽 | **508** |
| 名字+入口都有效 | **508** |
| `TSK####` | **310** ← 与报告 212 的静态 TSK 名表 **集合完全一致**（名表另有 `TSK0000` 哨兵，未进 TCB 池） |
| 命名硬件/流水线任务 | **198** |
| 任务 ID 范围 | 3 … 510 |
| 优先级范围 | 0 … 125 |

198 个命名任务的分布（节选）：

```
IPCUS 24   IPCUR 24   PERTI 9   PERPW 7   PERSP 6   PERUS 5   PERUR 5
CNOFLM 4   CNOFLI 4   IPUM 4    IPUI 4    ISPBS 4   GPUU 3
R2Y 2      TDNRI 2    TDNRM 2   IDLE 2    VIFPVL 2  VIFPVE 2  VIFPVT 2  VIFPVY 2
ISPFS 2    ISPFAM 2   ISPFAS 2  ISPBM 2   GPUS 2
AUD_IN/AUD_OUT/UART_RX/SEN_M/SEN_TOP/SEN_VD/SEN_HD/SRO*/B2B*/B2R*/
LTM*/HDR*/RSZ*/JPEG/IMTOPM/KEY/VIF_*/ISP*/SCOJTSK/IAFPTSK/IAOPTSK
```

关键任务：

| 名字 | 槽 | 入口 | 优先级 |
|---|---:|---|---:|
| `TSK1002` | 128 | `0x11D5E6580`（idle 循环） | 125 |
| `TSK2003` | 129 | `0x11D5E6580` | 125 |
| `TSK4004` | 130 | `0x11D5E6580` | 125 |
| `TSK1022` | 148 | `0x11D138E80` | 5 |
| `VIFPVE0` | 468 | `0x11DA6BA30` | 12 |
| `IAFPTSK` | 500 | `0x11DA79620` | 52 |
| `SEN_M` | 3 | `0x11D4C9C20` | 23 |
| `SEN_TOP/VD/HD` | 4–6 | `0x11D4C9E70/…090/…360` | 12 |

> **对"60 个任务"的最终回答**：不是 60。**508 个 TCB 槽、310 个静态 TSK、
> 198 个命名任务**。报告 212 §4.5 的"1572 个静态登记名 / 310 个 TSK"是对的；
> 本轮进一步看到 **310 个 TSK 在 TCB 池里全部实体化**。

### 5.3 当前任务与调度

当前任务数组：PA `0x4_17D2A638`，按 **MPIDR affinity** 索引（不是 QEMU CPU 编号）：

| affinity | QEMU CPU | 当前任务 | 入口 |
|---:|---:|---|---|
| 0 | CPU1 | `TSK1002` | `0x11D5E6580`（idle） |
| 1 | CPU2 | `TSK2003` | `0x11D5E6580`（idle） |
| 2 | CPU3 | `TSK4004` | `0x11D5E6580`（idle） |
| 3 | CPU0（Linux） | 0 | — |

**清掉其它 SPI、只留帧中断之后**，三核都只剩 idle 任务 ⇒ ready queue 为空，
每帧 187 把 CPU1 从 WFI 唤醒一次，ISR 返回后继续 idle。
这解释了 PC 采样为什么 99% 是 `0x11D5E6598`。

**清掉之前**（`clean.json`，同一启动但没静默 SPI），当前任务曾经是：

| affinity | 当前任务 | 入口 | 优先级 |
|---:|---|---|---:|
| 0 | `TSK1022` | `0x11D138E80` | 5 |
| 1 | `VIFPVE0` | `0x11DA6BA30` | 12 |
| 2 | `TSK4004` | `0x11D5E6580`（idle） | 125 |

⇒ 启动期确实有业务任务在跑（TSK1022 / VIFPVE0），
但它们不是被 187 驱动的；187 只唤醒 idle 任务。
◇ 推断：TSK1022/VIFPVE0 的唤醒源是 RSOSD/RSMSK 等其它 SPI 或启动期事件。

### 5.4 中断分发链（为什么 187 能精确落到 SEN handler）

从运行时内存 dump 反推出来的三层结构：

```
IRQ 入口 0x10F95B100
  mrs x16, ICC_IAR1_EL1
  ldr x17, [0x40F95B1A0] = 0x1_17D2ED70   ; max intid = 0x1C0
  ldr x30, [0x1_17D2CA98 + intid*8]      ; 第一层：per-INTID 向量表
  br  x30
```

| 层 | PA | 内容 |
|---|---|---|
| 第一层向量表 | `0x4_17D2CA98` | 448 项 × 8 B；默认 handler `0x10F95A190`；只有 1 号和 259 号是专用入口 |
| 默认 handler | `0x10F95A190` | 递增 per-CPU IRQ 计数，跳 `0x1_0F9E6760` 指向的 C 分发器 `0x1_0F95A1CC` |
| 第二层设备表 | `0x4_17D2A850` | 448 项 × 8 B；每个 INTID 的 CE wrapper |
| per-INTID stub | `0x11D5EC280 + (intid-3)*0xF0` | 保存上下文，调 `0x11D606380(intid, desc)`，再跳 per-INTID 转发器 |
| 187 的转发器 | `0x11DABA230` | `mov w0,#0; b 0x11DAB8F40` → CE ISR |
| CE ISR | `0x11DAB8F40` | 读 CE 状态/使能，清状态，回调已注册的 device handler |

这解释了为什么"抬 187"不是随便抬：它确实有完整的处理链，
而不是落到默认 handler 上打日志。

### 5.5 模型自己会抬哪些 INTID（对照用）

| 模块 | INTID |
|---|---:|
| UART0–7 | 305–312（RX/TX） |
| LCD/DISP | 141 |
| GPU | 151 |
| sensor SGVHD（模型自带 60 Hz） | **181（NOC）** |
| RSZ | 171 |
| TDNR | 206 / 207 |
| CSIO8 | 345 / 354 |
| ADC | 394 |
| JPEG | 152 |
| I2C | 268–270 |
| NAND | 231 |

> 模型作者把 sensor V-sync 抬到了 **181（NOC）**，而不是 **187（SEN）**。
> 本轮实测 187 才是"有完整 SEN/CE 处理链"的那个中断。
> 这可能是旧 TDNR 回放实验的权宜选择，也可能是把 NOC 当成了 sensor 的聚合中断——
> ○ 未定论，但对"帧起始该抬哪个"这个问题，**187 是更可信的答案**。

### 5.6 AF 状态机：目前看不到在跑

- 唯一的 AF 命名任务 `IAFPTSK`（槽 500，优先级 52）**没有运行**（0 命中/3 s）。
- 四个关键 AF/帧循环函数全部 0 命中（§4.4）。
- 屏幕停在 *"Please set the time zone"*（`ctrl.png`），
  相机**没有进入实时取景**；没有镜头握手（报告 185 的结论）。
- ⇒ AF 不跑的原因不是"调度器没切过去"，而是 **业务模式/硬件事件没到位**：
  帧中断只到 SEN/CE ISR，FPGA/ISP/AF 上层没有收到它需要的"帧完成 + 镜头状态"。

---

## ⑥ 未完成与边界

### 6.1 未完成

| # | 事项 | 为什么没做 |
|---|---|---|
| 1 | 逐个 INTID 扫（181/189/193/…）看哪个能触发 AF | 每次要重新起机 + 步进断点，时间不够；187 已证明"能送达" |
| 2 | 让相机进入实时取景后再测 AF | 首屏的 "Set" 按钮不吃键盘/左键事件；需要先逆 UI 输入路径或改机器模型加触摸 |
| 3 | 读 ready queue / 信号量计数 | TCB 只解析了当前任务和名字；队列头/信号量对象还没定位 |
| 4 | 55 MiB 全量 TCB 解析器成品 | 已有 `parse_tcb_array.py` + CSV；还没做成通用命令行工具 |
| 5 | GICD MMIO 读恒 0 的原因 | 需要单独查 QEMU monitor 读路径 / `attrs.secure` |
| 6 | 真机对照 | 本任务明确只做模拟器 |

### 6.2 边界（诚实清单）

- ◆ **实测**：帧中断 60 Hz 脉冲计数、首脉冲 GIC 状态、步进断点 54.9/s、
  对照组 0/s、508 个 TCB 槽、310 个 TSK、当前任务表、UI 首屏截图。
- ◇ **推断**：TCB 字段偏移（`+0x10/+0x28/+0x40/+0x120/+0x140`）是按内存形态反推的，
  未与 T-Kernel 源码逐字段核对；`IAFPTSK` 与 AF 上层的关系也是按名字推断。
- ○ **未验证**：181/189/193 作为帧起始源；进入取景模式后 AF 是否会跑；
  ready queue 的实际结构；真机上 187 的语义。
- **没有碰真机**：没有写 flash、没有改固件、没有做任何破坏性操作；
  所有改动都在 209 的模拟器源码/启动脚本里，且有 `.pre-emuirq` 备份。

### 6.3 下一步（按投入产出比）

1. **让相机过首屏**：给机器模型加触摸/确认键映射，或直接改 UI 状态；
   过了 "Please set the time zone" 才能进入取景，AF 才有机会跑。
2. **在取景模式下重跑本报告的四组 AF 断点**：
   预期 `0x33F920`/`0x939F40` 会出现 ~20–60/s 的命中。
3. **扫帧起始源**：187 / 189（SRO0）/ 193（B2B0）/ 181（NOC）各起一次，
   看哪个能让 `TSK1022`/`VIFPVE0` 重新变成当前任务。
4. **把 TCB 解析器做成正式工具**：输入 64 MiB dump，输出任务名/入口/优先级/SP/状态；
   用对象名表反查 `TSK####`。

---

## 附录 A · 产物（`work\emuirq`）

| 文件 | 内容 |
|---|---|
| `s5m2-frame-irq.patch` | 机器模型补丁（242 行） |
| `run-sensor-sync.patch` | 启动脚本补丁（13 行） |
| `s5m2_remote.c` | 打完补丁的完整源码 |
| `probe.py` | 起机 + QMP 采样 + dump |
| `bpstep.py` | 正确的步进断点计数器（z0→s→Z0） |
| `pcnow.py` | 4 核 PC 采样 |
| `trace_irq.py` / `trace_irq2.py` | IRQ 入口采样（注意：裸 RSP 计数会偏大） |
| `sysmem_frame2.bin` | 64 MiB 系统内存 dump（带帧中断） |
| `sysmem_clean.bin` | 64 MiB 系统内存 dump（对照） |
| `tcb_table_frame2.csv` | 508 个 TCB 的完整表 |
| `tcb_table.csv` | 对照启动的 TCB 表 |
| `frame2.json` / `clean.json` / `ab.json` | QMP 采样原始数据 |
| `frame2-qemu.log` / `frame187-qemu.log` | QEMU 日志（含 GIC 位图与帧计数） |
| `ctrl.png` | 首屏截图（"Please set the time zone"） |

## 附录 B · 关键地址速查

```
RTOS 镜像          PA 0x4_0F926000
compress_pr        PA 0x4_1CA36000（运行时 36,160,000 B）
TCB 池             PA 0x4_17D7D2B0（508 × 0x150）
当前任务数组       PA 0x4_17D2A638（按 affinity 0..3）
IRQ 向量表         PA 0x4_17D2CA98（448 × 8）
设备 handler 表    PA 0x4_17D2A850（448 × 8）
IRQ 计数           PA 0x4_17D2EA98（per-CPU，默认 handler 用）
中断名表           PA 0x4_0F9CE000（168 × 0x28，INTID 159..329）
IRQ 入口           0x10F95B100（mrs ICC_IAR1_EL1 @ 0x10F95B138）
SEN wrapper        0x11DABA230
CE ISR             0x11DAB8F40
idle 任务入口      0x11D5E6580（WFI 循环在 0x11D5E6588..0x11D5E65A0）
AF 断点            0x11CD75920 / 0x11CDAA450 / 0x11CDC3EF0 / 0x11D36FF40
IAFPTSK 入口       0x11DA79620
```

## 附录 C · 对既有报告的修正

| # | 旧口径 | 本轮 |
|---|---|---|
| 1 | 212 §4.5 "998 条 × 0x28" 中断枚举表 | 本轮在 `0x4_0F9CE000` 只确认 **168 条**（INTID 159–329，0x9F–0x149）；0x28 步长到 0x38C0 就结束了，后面是别的数据。"998"未能复现 |
| 2 | 209/212 "RTOS 三核 idle" | 现象对，但更准确：三核在跑 **per-CPU idle 任务**（TSK1002/2003/4004，entry `0x11D5E6580`）；清 SPI 前 aff0/1 曾跑 TSK1022/VIFPVE0 |
| 3 | "60 个 TSK" | **508 个 TCB 槽 / 310 个 TSK / 198 个命名任务** |
| 4 | 181 是 sensor 帧中断（模型现状） | 187（SEN）才有完整的 SEN→CE ISR 处理链，且实测 60 Hz 可送达；181 是 NOC，语义不同 |
| 5 | 裸 RSP 断点计数 ~800/s 的"风暴" | 是断点重入假象；真实频率用 z0→s→Z0 步进测得 **54.9/s** |

---

*报告 215 完。模拟器改动均可回滚：`s5m2.c.pre-emuirq` / `run.sh.pre-emuirq` + 重新 build。*
