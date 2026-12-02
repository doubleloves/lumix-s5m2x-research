# 225 — U-Boot 补丁的独立验证（最小 QEMU 模型）

> 日期：2026-12-02
> 对象：S5M2X V2.7 `program` 子镜像 #2，U-Boot 2019.07-svn284200（309,248 B）
> 方法：自制 QEMU 9.2.4 机器 `uboot-s5m2`，只跑真实 U-Boot 二进制；SD 卡为 MBR + FAT16 镜像
> 结论等级：**模型内实测**（未连接相机、未写 flash）
> 产物：`work\ubverify\`；模型源码 `uboot.c`、修正镜像、全部日志与校验和

---

## ① 一句话结论

**能做，而且已经做出来了：真实 U-Boot 可以在一个只建模了 RAM / GICv3 / UART / SDHCI
的最小 QEMU 机器里独立跑到 `=>` 提示符，SD 卡识别、分区表、FAT 读文件、`unzip`、
`booti` 全链路都能跑。**

但用它验证补丁时发现了一个**会直接让 SD 启动失效的问题**：

* `uboot_sd.bin` 的 FDT 部分是对的——插卡后 U-Boot 从“完全看不到 MMC”变成
  `mmc@19820000: 0, mmc@19824000: 1`；
* 但它的 409 B SD 优先脚本把 `KERNEL.BIN` / `DTB.BI` 加载到 **0x400200000 /
  0x401290000**。这两个地址在 U-Boot 自己知道的 DRAM（0x4_03700000..0x4_0D700000，
  160 MiB）之外，`fatload` 被 LMB 直接拒绝：

  ```
  ** Reading file would overwrite reserved memory **
  ```

* 因此补丁的 SD 分支**必然失败**；之后脚本回落到 `unzip 0x400200000; booti ...`
  的 NAND 预载路径。只要 boot ROM 预载的 kernel/DTB 是好的，系统仍能启动——
  **不是变砖，而是“补丁看起来加上了，实际 SD 启动完全没生效”**。
* 把 SD 分支的加载地址改到 U-Boot RAM 内（0x404000000 / 0x40C000000）后，
  模型内实测可完整走到：

  ```
  59 bytes read in 21 ms
  Uncompressed size: 4096 = 0x1000
  3072 bytes read in 18 ms
  Starting kernel ...
  ```

这就是本次验证最有价值的结论：**原补丁是“安全但无效”，修正版才是真正可用的 SD 启动补丁。**

---

## ② U-Boot 的入口与加载条件

### 2.1 镜像头（0x30 B 自定义头，不是 64 B）

`uboot.bin` 文件 309,248 B（0x4B800），开头不是 ELF，而是 0x30 字节自定义头。
来源：`program` 子镜像 #2，偏移 0x1A5C00。本文 `0x4_00180000` 与 `0x400180000`
是同一地址的两种写法（`0x4_03700000` 等同理）。

| 偏移 | 值 | 含义 |
|---:|---|---|
| `0x00` | `0A 00 00 14` | `b 0x28`，跳过头部 |
| `0x08` | `0x00000004_00180000` | **load_addr = 0x4_00180000** |
| `0x10` | `0x4AC00` | payload_size = 306,176 B（U-Boot 本体） |
| `0x18` | `0x4AC00` | 内嵌 FDT 的偏移 |
| `0x20` | `0x51208` | 含 BSS 的内存占用 |
| `0x28` | `b 0x130` | 跳到第二段早期代码 |
| `0x130` | `b 0x2c` | 再跳回真正的 reset 路径 |

文件布局：

```
0x00000..0x4ABFF   U-Boot 本体（306,176 B）
0x4AC00..0x4B7FF   内嵌 FDT（3,072 B，totalsize 0xA97，补零）
0x4B800            文件尾
```

SHA-256（原版）：
`db60b0cc65e40d79e3926f10e3e892356395029b20baf74f0f6d2be438a66c30`

### 2.2 入口代码在做什么

反汇编 + 实跑（capstone，基址 0x4_00180000）：

1. `0x00`：`b 0x28` → `0x28`：`b 0x130` → `0x130`：`b 0x2c`；
2. `0x2c`：
   * `adr x0, 0x4_00180800`（异常向量表 VBAR 地址）；
   * `mrs x1, CurrentEL`；
   * EL3 路径：写 `VBAR_EL3`、`SCR_EL3 |= 0xf`、`CPTR_EL3 = 0`、
     `CNTFRQ_EL0 = 0x016E3600`（24,000,000）；
   * EL2 路径：写 `VBAR_EL2`、`CPTR_EL2 = 0x33ff`；
   * EL1 路径：写 `VBAR_EL1`、`CPACR_EL1 = 0x300000`；
3. `0x88`：
   * `bl 0x400180094`（MIDR/errata 检查）；
   * `bl 0x4001800d0`（加载 0x0D000000 / 0x0D080000 两个 GIC 基址并调用）；
   * `bl 0x400181770`（`_main`）。
4. `_main`（0x400181770）：
   * `ldr x0, [0x4001817d8]` → 常量 **0x4_00180000**；
   * `and sp, x0, #~0xf` → **初始 SP = 0x4_00180000**（向下生长）；
   * `bl 0x40018b8c0`（board_init_f_alloc_reserve）→ gd 指针 → `x18 = gd`；
   * `bl 0x40018b8cc`（board_init_f_init_reserve）；
   * `bl 0x40018df70`（board_init_f）；
   * 之后重定位、清 BSS：常量显示 BSS 范围 **0x4_001CAC00..0x4_001D1208**
     （正好从内嵌 FDT 起点 0x4AC00 开始；U-Boot 会先把 FDT 搬到高地址，
     `bdinfo` 显示 `fdt_blob = 0x4_0D29A338`，所以不能再把 FDT 区当只读）。

**结论：它不是先初始化串口，也不做 DDR 训练。** 它先建立异常向量/EL 状态，
然后 `_main` 设栈、建 gd、board_init_f；DDR 大小是从内嵌 FDT 的 `/memory`
节点读的（5.8 把该节点改成 215 MiB 后 `DRAM:` 也跟着变成 215 MiB，直接证明）；
串口/console 是在 board_init_f/board_init_r 阶段由 DM/FDT 初始化之后才输出的。

### 2.3 运行期内存布局（bdinfo 实测）

在 U-Boot 提示符执行 `bdinfo`：

```
DRAM bank   = 0x0000000000000000
-> start    = 0x0000000403700000
-> size     = 0x000000000a000000        (160 MiB)
TLB addr    = 0x000000040d6f0000
relocaddr   = 0x000000040d69e000
reloc off   = 0x000000000d51e000
irq_sp      = 0x000000040d29a320
sp start    = 0x000000040d29a320
Early malloc usage: 2d8 / 400
fdt_blob    = 0x000000040d29a338
baudrate    = 115200 bps
```

关键点：

* U-Boot 的 `bi_dram[0]` 只有 **160 MiB @ 0x4_03700000**，这是它内嵌 FDT 的
  `/memory@4,03700000` 节点决定的；低 55 MiB（0x4_00000000..0x4_03700000）
  **不在 U-Boot 的 DRAM bank 里**——这是后面 LMB 拒绝 0x400200000 的根因。
* 重定位地址 0x4_0D69E000，栈/FDT 在 0x4_0D29A3xx，TLB 在 0x4_0D6F0000；
  因此 U-Boot 运行期可安全使用的加载区大约在 0x4_03700000..0x4_0D200000。
* 低 55 MiB 仍然是物理 RAM（至少可读；能否当普通 RAM 见 5.8/5.10）：U-Boot 自己从
  0x4_00180000 启动、初始栈就在 0x4_00180000 向下，boot ROM 的预载数据也在这一带
  （0x400200000 / 0x401290000）。只是 U-Boot **不把它算进 `bi_dram`**。

### 2.4 外设与启动参数

| 项目 | 值 | 说明 |
|---|---|---|
| 加载/入口地址 | `0x4_00180000` | 镜像头 + 实跑 PC 一致 |
| 初始 SP | `0x4_00180000` | 代码常量，不需要外部设置 |
| 控制 FDT | 镜像内 `0x4AC00`，重定位后 `0x4_0D29A338` | **不需要外部 DTB**；入口 `0x2c` 会把 x0 覆盖为 VBAR，实测不传 DTB 也能用内嵌 FDT |
| EL 要求 | EL3/EL2/EL1 都有分支；本模型实测在 **EL3** 下跑通（`info registers`：`PSTATE=600003cd -ZC- EL3h`） | EL3 路径写 CNTFRQ=24 MHz；EL2/EL1 路径不写 |
| GIC | `0x0D000000`（dist）、`0x0D080000`（redist） | 早期代码加载这两个基址；U-Boot 控制台是轮询的，不依赖中断 |
| 串口 | `0x0E700070`（serial7），115200 8N1 | FDT `stdout-path = "serial7:115200n8"` |
| UART 组 | 8 个 USIO，`0x0E700000 + n*0x10` | 只有 serial7 `status=okay` |
| MMC | `0x19820000` / `0x19824000`（SDHCI） | 原版 FDT 两个节点都 `disabled` |
| 定时器 | ARM 通用定时器（`CNTPCT`） | 代码在 `0x180bb8` 读 `CNTFRQ_EL0`、`0x180bc0` 读 `CNTPCT_EL0` |
| NAND | `0x19800000`（Cadence 风格） | **U-Boot 在本路径不访问它**；实测 `-d unimp` 日志 0 次 |

### 2.5 对报告 213 地址的更正

任务描述里提到“bootrom 0x08100000、EL3 0x08200000、RTOS 0x40200000、
Linux 0x50080000、RootFS 0x45400000、DTB 0x50000000”，并推测 U-Boot
“可能在 0x08200000 附近”。

**U-Boot 不在 0x08200000。** 镜像头明确写 `load_addr = 0x4_00180000`，
实跑 PC、`bdinfo` 的 `reloc off`、`fdt_blob` 全部对得上。报告 213 的那组
地址是另一套地址空间/启动组件的地址，不能拿来加载 U-Boot。

### 2.6 让 U-Boot 单独跑起来的最小条件

1. RAM 至少覆盖 `0x4_00000000..0x4_0D700000`（低 55 MiB + 160 MiB 主 DRAM）；
   本模型用 2 GiB 平坦 RAM。
2. 入口 PC = `0x4_00180000`；初始 SP 由代码设为同一地址，需要下方有可写 RAM。
3. `0x0E700070` 上有一个能返回 TDRE 的 USIO UART；否则 U-Boot 会在
   `while (!(SSR & TDRE))` 里死等。
4. `0x0D000000/0x0D080000` 上最好有 GICv3；不是控制台必需，但早期代码会碰。
5. SDHCI：要验证 SD 启动，必须有 `0x19820000/0x19824000` 的标准 SDHCI 响应；
   只验证 NAND 预载路径时可以不建模。
6. 不需要外部 DTB、不需要 boot ROM、不需要 NAND 控制器、不需要 DDR 初始化。
   （要测“NAND 预载路径”时，用两个 `-device loader` 模拟 boot ROM 的预载即可。）

---

## ③ 最小 QEMU 模型的设计

### 3.1 机器

* QEMU 9.2.4，机器名 **`uboot-s5m2`**，源码 `work\ubverify\uboot.c`
  （约 20.6 KB；安装到 `hw/arm/uboot.c`，在 `hw/arm/meson.build` 追加
  `arm_ss.add(files('uboot.c'))`）。
* 默认 1 个 Cortex-A53（max 4），默认 2 GiB RAM，`no_sdcard=true`（手工建卡槽）。
* 不传 `-kernel`；用 `-device loader,file=...,addr=0x400180000,force-raw=on,cpu-num=0`
  加载裸二进制并把复位后的 PC 设到入口。这样 QEMU 不会生成/传递 DTB，
  U-Boot 会使用镜像内嵌 FDT——与实机 boot ROM 的行为一致（且实测 x0 本来就被覆盖）。

### 3.2 设备与地址

| 地址 | 模型 | 说明 |
|---|---|---|
| `0x4_00000000` + 2 GiB | 平坦 RAM | 覆盖低 55 MiB + U-Boot 的 160 MiB DRAM；`-m 2G` |
| `0x0D000000` | GICv3 distributor | 416 IRQ，1 CPU，`has-security-extensions=false` |
| `0x0D080000` | GICv3 redistributor | 对应 CPU0 |
| `0x0E700000 + n*0x10` | 8 × USIO UART | 寄存器布局取自 Linux `milbeaut_usio.c`：SMR/SCR/ESCR/SSR/DR/BGR/FCR/FBYTE；TX 永远 ready；console = index 7 |
| `0x19820000` / `0x19824000` | 2 × QEMU `generic-sdhci` | `sd-spec-version=3`、`uhs=UHS_I`；`base+0x200` 的 32-bit mode 寄存器 |
| `0x18000000` | 64 KiB SRAM | SDHCI 的 32-bit DMA 窗口别名 |
| `0x80000000` | → RAM 的 DMA 别名 | SDHCI DMA 的 32-bit 外设窗口 |
| 其它低 4 GiB | unknown MMIO logger | 读返回 0、写忽略，限 400 条 `-d unimp` 日志 |

SD 卡槽沿用 `s5m2.c` 的 `TYPE_SYSBUS_SDHCI` + `TYPE_SD_CARD` + DMA 别名方案；
本模型为了测试“无卡”场景，两个控制器始终存在，没有 `-drive` 的槽就是空卡。

### 3.3 与现有 `s5m2.c` 的复用

复用/改写自 `work\emus5m2x\s5m2.c`：

* USIO UART 的寄存器语义、console 输出路径；
* GICv3 的 `object_initialize_child` + redistributor 映射 + CPU IRQ 连线；
* SDHCI 的 DMA 别名布局（0x18000000 SRAM、0x80000000→RAM）；
* unknown MMIO 的“吸收 + 记录”思路。

**没有**复用 s5m2.c 的 RTOS/Linux 组件加载、NAND 命令引擎、IPCU、GPU、sensor、
display 等；本机器只服务 U-Boot。

### 3.4 构建与运行

构建步骤见 `work\ubverify\README.md`，核心：

```bash
QEMU_SRC=/path/to/qemu-9.2.4
cp uboot.c "$QEMU_SRC/hw/arm/uboot.c"
grep -q "uboot.c" "$QEMU_SRC/hw/arm/meson.build" || \
  echo "arm_ss.add(files('uboot.c'))" >> "$QEMU_SRC/hw/arm/meson.build"
mkdir build && cd build
"$QEMU_SRC/configure" --target-list=aarch64-softmmu \
  --enable-fdt=system --enable-pixman \
  --disable-cocoa --disable-docs --disable-tools --disable-guest-agent \
  --disable-werror --disable-user --disable-download
ninja -j"$(nproc)" qemu-system-aarch64
```

运行：

```bash
gunzip -k sdcard.img.gz
./qemu-system-aarch64 -M uboot-s5m2 -m 2G -display none \
  -serial file:uart.log \
  -drive if=sd,index=0,file=sdcard.img,format=raw \
  -device loader,file=uboot_sd_fixed.bin,addr=0x400180000,force-raw=on,cpu-num=0
```

无卡测试去掉 `-drive if=sd,...`；模拟 boot ROM 预载追加：

```bash
-device loader,file=kernel.gz,addr=0x400200000,force-raw=on \
-device loader,file=dtb_pre.bin,addr=0x401290000,force-raw=on
```

### 3.5 没有建模的部分 / 边界

| 未建模 | 为什么可以 | 对结论的影响 |
|---|---|---|
| NAND 控制器 | U-Boot 本路径不访问 0x19800000；kernel/DTB 由 boot ROM 预载 | 不能证明“NAND 坏时 U-Boot 的行为”，但 bootcmd 根本不读 NAND |
| NAND 上的 program/kernel | 同上 | 预载用 `-device loader` 模拟 |
| IPCU / GPU / sensor / display | 与 U-Boot 启动无关 | 不影响 |
| 真实 SD 卡时序/电压/UHS | QEMU `generic-sdhci` 只做寄存器级模型 | 不能证明真实卡兼容性；但能证明 U-Boot 的 SDHCI/FAT 代码路径 |
| 真实 UART 波特率 | 模型只保证 TDRE 和字节输出 | 不影响命令/加载验证 |
| DDR 训练/clock/reset/pinmux | U-Boot 不做；boot ROM 做 | 不影响 U-Boot 层结论 |
| EL3 固件/PSCI | 本模型复位进 EL3，U-Boot 直接走 EL3 分支；不需要 PSCI 起 CPU0 | 真机若在 EL2/EL1，U-Boot 也有对应分支；不影响 bootcmd/LMB |

---

## ④ 分阶段实现

### 4.1 阶段表

| 阶段 | 目标 | 实测结果 | 证据 |
|---|---|---|---|
| 1 | U-Boot 能启动、能打印 | `U-Boot 2019.07-svn284200...`、`Model: Socionext pvc04v MC8223X`、`DRAM: 160 MiB`、`In/Out/Err: serial@e700070` | `logs/orig_session.out` |
| 2 | 能进命令行 | `=>` 提示符；`bdinfo` / `printenv` / `mmc list` 都能执行 | `logs/orig_session.out` |
| 3 | SD 卡能识别 | 补丁 FDT 后 `MMC: mmc@19820000: 0, mmc@19824000: 1`；`mmc info` 显示 128 MiB、SD 3.0、4-bit、50 MHz；`mmc part` 显示分区 1 | `logs/mmcinfo.out` |
| 4 | 能 fatload 出 KERNEL.BIN | 59 B / 3,072 B 均成功；FAT16 + MBR 分区表由 U-Boot 自己的 FAT 驱动读出 | `logs/C_fixed_sd.uart`、`logs/B_manual.out` |
| 5 | 能 `unzip` + `booti` | `Uncompressed size: 4096`；`Starting kernel ...`（跳进 fake ARM64 Image） | `logs/C_fixed_sd.uart` |

### 4.2 关键日志

**启动 + 内存布局**（原版，`logs/orig_session.out`）：

```
U-Boot 2019.07-svn284200 (Jan 22 2026 - 11:41:49 +0900)

Model: Socionext pvc04v MC8223X
DRAM:  160 MiB
MMC:
In:    serial@e700070
Out:   serial@e700070
Err:   serial@e700070
Net:   Net Initialization Skipped
No ethernet found.
Error: Bad gzipped data
Bad Linux ARM64 Image magic!
=> bdinfo
...
-> start    = 0x0000000403700000
-> size     = 0x000000000a000000
relocaddr   = 0x000000040d69e000
irq_sp      = 0x000000040d29a320
fdt_blob    = 0x000000040d29a338
```

**异常级别**（QEMU monitor `info registers`，`logs/el_registers.txt`）：

```
PSTATE=600003cd -ZC- EL3h
PC=000000040d6bc0fc  SP=000000040d29a0a0  X18=000000040d29bdd8
```

说明模型里 U-Boot 走的是 EL3 分支（所以 `0x2c` 处的 `SCR_EL3`/`CNTFRQ`
设置确实执行了）；`X18` 是 gd，PC/SP 都在重定位后的高地址。

**SD 卡识别**（补丁 FDT，`logs/mmcinfo.out`）：

```
MMC:   mmc@19820000: 0, mmc@19824000: 1
...
=> mmc info
Device: mmc@19820000
Manufacturer ID: aa
OEM: 5859
Name: QEMU!
Bus Speed: 50000000
Mode: SD High Speed (50MHz)
Rd Block Len: 512
SD version 3.0
High Capacity: No
Capacity: 128 MiB
Bus Width: 4-bit
=> mmc part
Partition Map for MMC device 0  --   Partition Type: DOS
Part  Start Sector  Num Sectors  UUID          Type
  1   2048          260096       00000000-01   06 Boot
```

**完整 SD 启动**（修正版，`logs/C_fixed_sd.uart`）：

```
switch to partitions #0, OK
mmc0 is current device
59 bytes read in 21 ms (2 KiB/s)
Uncompressed size: 4096 = 0x1000
3072 bytes read in 18 ms (166 KiB/s)
## Flattened Device Tree blob at 40c000000
   Booting using the fdt blob at 0x40c000000
   Loading Device Tree to 000000040d295000, end 000000040d298a96 ... OK

Starting kernel ...
```

### 4.3 实现过程中踩的坑

1. **GIC 首次 realize 段错误**：QEMU 9.2 的 GICv3 realize 会遍历 CPU 对象；
   机器 init 必须先 `object_new(machine->cpu_type)` + `qdev_realize` 建 CPU0，
   再建 GIC。否则 `gicv3_set_gicv3state(cpu=NULL)` 直接 SIGSEGV。
2. **SD 镜像必须是 2 的幂大小**：QEMU SD 卡模型拒绝 65 MiB（“Invalid SD card size”），
   改成 128 MiB 后正常。
3. **UART 回车重复**：U-Boot 自己发 `\r\n`，模型最初又在 `\n` 前补 `\r`，日志出现
   `\r\r\n`；加 `last` 字节跟踪后干净了。
4. **不需要 `-kernel`/`-dtb`**：用 `-device loader` 直接加载裸二进制；QEMU 不走
   `arm_load_kernel`，也就不会生成/传 DT，U-Boot 用内嵌 FDT。实测 `Model` 字符串和
   mmc 节点都来自内嵌 FDT。

---

## ⑤ 补丁验证结果

### 5.1 验证对象与差异

| 镜像 | 与原版差异 | FDT mmc | bootcmd |
|---|---:|---|---|
| `uboot.bin` | 0 | `disabled` / `disabled` | `unzip 0x400200000 0x403700000; booti 0x403700000 - 0x401290000` |
| `uboot_sd.bin` | 1,993 B | `okay` / `okay` | 409 B SD 优先脚本（加载到 0x400200000 / 0x401290000） |
| `uboot_sd_console.bin` | 1,995 B | `okay` / `okay` | 同 `uboot_sd.bin` + 代码级 `bootdelay=3` |
| `uboot_recovery.bin` | 17 B | `okay` / `okay` | 原版 bootcmd；把 env 文本 `bootdelay=-2` 改成 `02` |
| `uboot_sd_fixed.bin` | 1,989 B | `okay` / `okay` | 409 B，加载地址改到 0x404000000 / 0x40C000000 |
| `uboot_sd_mem.bin` | — | `okay` / `okay` | 原 409 B 脚本 + `/memory` 扩到 215 MiB |
| `uboot_sd_console_fixed.bin` | — | `okay` / `okay` | 修正脚本 + 代码级 `bootdelay=3`（推荐候选） |

### 5.2 FDT 部分：正确

* 原版 + 插卡：`MMC:` 空，`mmc list` → `No MMC device available`。
  说明原版 FDT 把 `mmc@19820000` / `mmc@19824000` 都标成 `disabled`，
  即使 QEMU 有 SDHCI/SD 卡，U-Boot 也不会绑定。
* 补丁版 + 插卡：`MMC: mmc@19820000: 0, mmc@19824000: 1`，
  `mmc info` / `mmc part` / `fatload` 全部工作。
* 结论：**FDT 的 `disabled → okay` 是必要且有效的。**

### 5.3 运行期 env 只有 `bootcmd`

`printenv`（补丁版，`logs/B_manual.out`）：

```
bootcmd=if mmc dev 0; then fatload mmc 0:1 0x400200000 KERNEL.BIN && ...
fdtcontroladdr=40d29a338
stderr=serial@e700070
stdin=serial@e700070
stdout=serial@e700070

Environment size: 500/8188 bytes
```

原版也一样（`logs/orig_session.out`，Environment size: 162/8188）：

```
bootcmd=unzip 0x400200000 0x403700000; booti 0x403700000 - 0x401290000
fdtcontroladdr=40d29a338
stderr=serial@e700070
stdin=serial@e700070
stdout=serial@e700070
```

也就是说，编译期那 32 条 env 里只有 `bootcmd` 被导入；`bootdelay`、`baudrate`、
`legacyboot`、`distro_bootcmd`、`boot_targets` 等全部是**死文本**。

原因（U-Boot 2019.07 `lib/hashtable.c`，`himport_r`）：

* `bootcmd` 的值在编译期字符串末尾自带一个显式 `\0`，`default_environment`
  里于是出现 **双 NUL**；
* `himport_r` 解析完值后 `++dp` 指到第二个 NUL，`do { ... } while ((dp < end) && *dp)`
  条件为假，导入循环终止；
* 后面的 `bootdelay=...` 等从未进入哈希表。

因此：

* **任何“改 `legacyboot` / `distro_bootcmd` / `bootdelay` 文本”的补丁都不会生效。**
* 要加 SD 优先逻辑，必须直接把脚本写进 `bootcmd`（就像 `uboot_sd.bin` 做的）。
* `uboot_recovery.bin` 把 `bootdelay=-2` 文本改成 `02` 是无效的；实测 `printenv bootdelay`
  返回 `## Error: "bootdelay" not defined`，也没有 “Hit any key” 窗口。
  真正能开窗口的是 `uboot_sd_console.bin` 对 `0xDABC` 代码的 `mov w2,#-2 → movz w2,#3`
  补丁（见 5.7）。

### 5.4 致命问题：`fatload` 到 0x400200000 被 LMB 拒绝

补丁版插卡，bootcmd 自动执行时（`logs/B_manual.out`）：

```
switch to partitions #0, OK
mmc0 is current device
** Reading file would overwrite reserved memory **
Card did not respond to voltage select!
Error: Bad gzipped data
Bad Linux ARM64 Image magic!
```

根因链（全部可在 U-Boot 2019.07 源码里核对）：

1. `fatload` → `fs_read()` → `_fs_read(..., do_lmb_check=1)`；
2. `fs/fs.c:471`：`lmb_init_and_reserve(&lmb, gd->bd, (void *)gd->fdt_blob);`
3. `lib/lmb.c:111` 起：`lmb_init_and_reserve()` 把 `bd->bi_dram[i]` 加进 LMB
   memory 区。实测 `bi_dram[0] = {start: 0x4_03700000, size: 0xA000000}`；
4. `fs/fs.c:474`：`lmb_alloc_addr(&lmb, addr, read_len)` 要求 `addr..addr+len`
   落在某个 memory 区内；
5. 0x400200000 不在 0x4_03700000..0x4_0D700000 内 → `lmb_alloc_addr()` 返回 0；
6. `fs/fs.c:477` 打印
   `** Reading file would overwrite reserved memory **` 并返回 `-ENOSPC`。

所以：

* **`fatload mmc 0:1 0x400200000` 100% 失败，与 SD 卡无关；**
* `fatload` 到 0x403700000 / 0x404000000 / 0x40C000000 都成功（在 160 MiB 内）；
* `unzip 0x400200000` 本身不经过 LMB（实测成功，见 5.5 的 E 案），
  所以“预载区”仍然可以读——但不能再用 `fatload` 往里写。

> 前提：运行期 FDT 就是镜像内嵌 FDT。实测 `Model`/`DRAM`/mmc 节点都来自它，
> 且入口 `0x2c` 会把 x0 覆盖为 VBAR；若真机 boot ROM 在跳转前改写 FDT 的
> memory 节点，结论需要重验——目前没有这种证据。

### 5.5 原补丁的实际行为矩阵

| 案 | 镜像 | 插卡 | 预载 | 结果 |
|---|---|---|---|---|
| A | `uboot.bin` | 是 | 否 | MMC 完全不可见；`mmc list` → No MMC device |
| B | `uboot_sd.bin` | 是 | 否 | MMC 可见；SD 分支在 `fatload 0x400200000` 处失败；回退也失败；回到 `=>` |
| C | `uboot_sd_fixed.bin` | 是 | 否 | 完整 SD 启动：59 B → unzip 4096 → DTB 3072 → `Starting kernel ...` |
| D | `uboot_sd_fixed.bin` | 否 | 否 | 两次 `Card did not respond`；回退 `unzip` 失败；回到 `=>`，不死机 |
| E | `uboot_sd_fixed.bin` | 否 | 是 | 两次 `Card did not respond`；回退 NAND 预载 → `unzip` 成功 → `Starting kernel ...` |
| F | `uboot_sd.bin` | 是 | 是 | SD 分支 LMB 失败；回退 NAND 预载成功 → `Starting kernel ...`（**安全但 SD 无效**） |
| G | `uboot_recovery.bin` | 是 | 否 | 启动失败到 `=>`；MMC 可见；可手工 `fatload/unzip/booti` 从 SD 恢复 |
| H | `uboot_sd_console.bin` | 是 | 否 | 3 s 倒计时窗口；之后 SD 分支仍在 LMB 失败；回退失败；回到 `=>` |

C/E/F/G/H 的日志分别在 `logs/C_fixed_sd.uart`、`logs/E_fixed_nosd_pre.uart`、
`logs/F_ship_sd_pre.uart`、`logs/G_rec_sd.uart`、`logs/H_console_sd.uart`。

**原补丁的定性：**

* 不是“变砖补丁”：SD 分支失败后，`&&` 链短路，`if` 结束，脚本继续执行
  `unzip 0x400200000; booti ...`，也就是原来的 NAND 预载路径；
* 只要 boot ROM 预载的 kernel/DTB 正常，系统仍会启动（F 案）；
* 但 **SD 启动完全没有发生**——补丁的目标没有达成。

### 5.6 修正版：`uboot_sd_fixed.bin`

只改 SD 分支的加载地址：

```
if mmc dev 0; then
  fatload mmc 0:1 0x404000000 KERNEL.BIN &&
  unzip 0x404000000 0x403700000 &&
  fatload mmc 0:1 0x40C000000 DTB.BI &&
  booti 0x403700000 - 0x40C000000;
fi;
if mmc dev 1; then
  fatload mmc 1:1 0x404000000 KERNEL.BIN &&
  unzip 0x404000000 0x403700000 &&
  fatload mmc 1:1 0x40C000000 DTB.BI &&
  booti 0x403700000 - 0x40C000000;
fi;
unzip 0x400200000 0x403700000; booti 0x403700000 - 0x401290000
```

* `bootcmd` 值仍是 **409 B**（含 `bootcmd=` 与结尾 NUL），脚本正文 400 B；
* 0x404000000 在 U-Boot 的 `bi_dram` 内，且位于重定位区/栈以下，安全；
* 0x40C000000 同样在 `bi_dram` 内，离 0x4_0D29A320 的栈还有约 18.6 MiB；
* 保留 `unzip 0x400200000; booti ... 0x401290000` 作为 NAND 预载回退，
  不改变原有启动路径。

实测（`logs/C_fixed_sd.uart`）：

```
59 bytes read in 21 ms (2 KiB/s)
Uncompressed size: 4096 = 0x1000
3072 bytes read in 18 ms (166 KiB/s)
## Flattened Device Tree blob at 40c000000
   Booting using the fdt blob at 0x40c000000
   Loading Device Tree to 000000040d295000, end 000000040d298a96 ... OK

Starting kernel ...
```

无卡 + 预载（`logs/E_fixed_nosd_pre.uart`）：回退成功，同样到 `Starting kernel ...`。
无卡 + 无预载（`logs/D_fixed_nosd.uart`）：报错后回到 `=>`，不死机。

**推荐候选**：`uboot_sd_console_fixed.bin`（修正脚本 + 代码级 `bootdelay=3`）。

* 不按键：3 s 后自动 SD 启动（`logs/cf_auto.uart`）；
* 按键：停在 `=>`，可手工 `mmc list` / `fatload`（`logs/pty.out`，用 pty 在 0.55 s 注入 `x`，
  倒计时显示 `3 2 0` 后被提前终止，直接出现 `=>`）；
* 无卡 + 预载：回退成功（`logs/CF_nosd_pre.uart`）；
* 无卡 + 无预载：回退失败回 `=>`（`logs/CF_nosd_nopre.uart`）。

### 5.7 另外两个候选镜像的评估

**`uboot_recovery.bin`（bugfix/candidates）**

* 实际只改 17 B：FDT 两个 `disabled→okay` + `bootdelay=-2` 文本改为 `bootdelay=02`；
* `bootdelay` 文本在双 NUL 之后，不会被 `himport_r` 导入；实测无 “Hit any key” 窗口，
  `printenv bootdelay` 报未定义；
* 它的真实价值：**正常启动失败、U-Boot 掉到 `=>` 之后**，因为 MMC 已使能，
  可以手工从 SD 卡 `fatload → unzip → booti` 恢复（`logs/rec_manual.out` 实测成功，
  最终 `Starting kernel ...`）；
* 如果正常启动成功（NAND 预载有效），它没有窗口，不会给你提示符。

**`uboot_sd_console.bin`**

* FDT mmc okay + 原 409 B（有 LMB 缺陷）脚本 + 代码级 `bootdelay=3`；
* `Hit any key to stop autoboot: 3 2 1 0` 窗口实测存在（`logs/H_console_sd.uart`）；
* 但 SD 分支仍有 5.4 的 LMB 问题，所以它只解决“能停下来”，不解决“能从 SD 启动”。

### 5.8 备选修法：扩 U-Boot `/memory` 节点（`uboot_sd_mem.bin`）

把内嵌 FDT 的 `/memory@4,03700000`：

```
reg = <0x4 0x03700000 0x0 0x0a000000>   (160 MiB @ 0x4_03700000)
```

改成：

```
reg = <0x4 0x00000000 0x0 0x0d700000>   (215 MiB @ 0x4_00000000)
```

U-Boot 就会把低 55 MiB 也算进 `bi_dram`，原来的 0x400200000 / 0x401290000
脚本无需改地址即可工作（实测 `DRAM: 215 MiB`，完整走到 `Starting kernel ...`，
`logs/mem.uart`）。

**但不推荐直接上真机**：`booti` 在传入的内核 DTB 含 `/memory` 节点时会调用
`arch_fixup_fdt()`（`arch/arm/lib/bootm-fdt.c:34`），
它把 `bd->bi_dram` 通过 `fdt_fixup_memory_banks()` 写回**传给 Linux 的 DTB**。
也就是说，扩 U-Boot 的 memory 节点会顺带告诉 Linux “你有 215 MiB”，
这可能与真实固件的 160 MiB carveout/保留内存冲突。除非在真机上确认低 55 MiB
可以作为普通 RAM 使用，否则优先用 5.6 的“脚本改加载地址”方案——它不动 U-Boot 的内存图。

### 5.9 结论与建议

1. **原 `uboot_sd.bin` 不可用于 SD 启动验证**：FDT 部分有效，但 409 B 脚本的加载地址
   在 U-Boot 的 LMB 之外，SD 分支必失败；它是“安全回退”而不是“SD 启动”。
2. **修正版 `uboot_sd_fixed.bin` / `uboot_sd_console_fixed.bin` 在模型内验证通过**：
   完整 `fatload → unzip → booti → Starting kernel`，无卡回退也验证过。
3. **真机写入风险没有消失**：本模型只证明 U-Boot 代码/FDT/env/FAT 路径的行为，
   不证明 46.9 MB `program` 写入的原子性、更新器行为、断电恢复。没有恢复通道之前，
   仍然不能把“模型验证过”当成“可以刷”。
4. **不要再改 `legacyboot` / `bootdelay` 文本**：它们不是运行期 env；要加逻辑就直接写
   `bootcmd`，要开串口窗口就改 `0xDABC` 代码（`uboot_sd_console*.bin` 的做法）。
5. **优先候选**：`uboot_sd_console_fixed.bin`（3 s 窗口 + 修正 SD 脚本 + 原 NAND 回退）。
   如果不需要窗口，用 `uboot_sd_fixed.bin`。

### 5.10 这个模型能证明什么、不能证明什么

**能证明（代码级、硬件无关）：**

* U-Boot 的入口/重定位/DRAM 大小来自内嵌 FDT；
* FDT `mmc status` 决定 U-Boot 是否绑定 SDHCI；
* `bootcmd` 的 hush 语法、`if/&&/;` 行为、变量展开；
* `fatload` 的 LMB 检查、FAT16/MBR 读取、`unzip`、`booti` 的调用顺序；
* 运行期 env 只有 `bootcmd`；
* 补丁脚本在 SD 有卡/无卡/NAND 预载三种情况下的分支。

**不能证明：**

* 真实 SD 卡的电气/时序/UHS/热插拔行为；
* 真实 NAND 控制器、boot ROM 预载时序、DDR 训练、clock/reset/pinmux；
* 真实串口电平/波特率/按键窗口（模型只验证 U-Boot 的倒计时逻辑和 UART 字节流）；
* 46.9 MB `program` 的写入/校验/断电恢复；
* 低 55 MiB 在真机上是否可作为普通 RAM（这决定 5.8 方案是否安全）。

---

## ⑥ 如果做不成：备选方案

**这次做成了**，所以 A–D 都没有被采用；但记录评估结果，便于以后复用：

| 备选 | 能验证什么 | 为什么这次不用 |
|---|---|---|
| A. U-Boot sandbox（`CONFIG_SANDBOX`） | 只能验证 hush 脚本语法/命令存在性 | 不是我们的二进制；没有真实 RAM 图，**不会发现 LMB 地址问题** |
| B. 静态 hush 解析器手工 trace | 能验证 `if/&&/;` 语法和分支 | 不会发现 `fatload` 的 LMB 检查，也不会发现 FDT mmc 是否绑定 |
| C. 上游 `test/py` | 需要重新编译 U-Boot；测的是上游代码 | 不是 309,248 B 的出厂二进制 |
| D. QEMU `virt` + `-kernel` 直接加载 | 能看 U-Boot 前几条指令 | UART/GIC/SDHCI 地址全错，U-Boot 会卡在串口初始化/异常 |

真正做成的关键条件：

1. 精确映射 U-Boot 自己的地址：RAM 0x4_00000000 起、GIC 0xD000000/0xD080000、
   UART 0xE700070、SDHCI 0x19820000/0x19824000；
2. 让 U-Boot 用**内嵌 FDT**（不传 QEMU 生成的 DTB）；
3. 给一个 2 的幂大小的 MBR+FAT16 SD 镜像；
4. 不需要 NAND、不需要 boot ROM、不需要外部 DTB。

如果以后要在别的机器上复现：直接拿 `work\ubverify\uboot.c` 和 QEMU 9.2.4，
按 README 构建即可；`sdcard.img.gz` 解压后就是测试卡。

**真机下一步（不在本报告范围内）：**

* 先对 `uboot_sd_console_fixed.bin` 做独立的字节级复核（FDT、bootcmd、0xDABC 三处）；
* 明确 `program` 46.9 MB 的写入/校验/断电行为，以及更新器在 U-Boot 坏掉时是否还能起；
* 在没有恢复通道之前，仍然不要写唯一机身。

---

## 附录 A：关键源码证据

U-Boot 2019.07（与出厂二进制同版本）源码：

* `fs/fs.c:471`：`lmb_init_and_reserve(&lmb, gd->bd, (void *)gd->fdt_blob);`
* `fs/fs.c:474`：`if (lmb_alloc_addr(&lmb, addr, read_len) == addr) return 0;`
* `fs/fs.c:477`：`printf("** Reading file would overwrite reserved memory **\n");`
* `lib/lmb.c:111`：`lmb_init_and_reserve()` 把 `bd->bi_dram[i].start/size` 加进 memory 区；
* `lib/lmb.c:358`：`lmb_alloc_addr()` 先 `lmb_overlaps_region(&lmb->memory, base, size)`；
* `lib/hashtable.c:870-938`：`himport_r()` 的 `do { ... } while ((dp < end) && *dp)`，
  双 NUL 导致导入提前结束；
* `arch/arm/lib/bootm-fdt.c:34-55`：`arch_fixup_fdt()` 把 `bd->bi_dram` 写入内核 DTB
  （这是 5.8 方案的风险来源）。

源码片段副本：`work\ubverify\src-evidence\`
（`fs_fs.c`、`lib_lmb.c`、`bootm-fdt.c`、`hashtable.c`）。

## 附录 B：产物清单

```
work\ubverify\
  uboot.c                         QEMU 机器模型（20,658 B）
  uboot.bin                       原版 U-Boot（校验 db60...）
  uboot_sd.bin                    原 SD 优先补丁（有 LMB 缺陷）
  uboot_sd_console.bin            原补丁 + 3 s 窗口（仍有 LMB 缺陷）
  uboot_recovery.bin              恢复候选（bootdelay 文本改动无效）
  uboot_sd_fixed.bin              修正版（SD 启动可用）
  uboot_sd_console_fixed.bin      修正版 + 3 s 窗口（推荐）
  uboot_sd_mem.bin                memory 节点扩展版（可用但有 Linux 内存图风险）
  uboot_fdt.dtb                   从镜像抽出的 FDT
  sdcard.img.gz                   128 MiB MBR+FAT16 测试卡
  kernel.gz / dtb_pre.bin         NAND 预载模拟文件
  mkfat.py / mkpreload.py         生成测试介质
  make_fixed.py / make_console_fixed.py / patch_mem.py
  cmp_candidates.py / check_el.py
  run_uboot.sh / run_matrix.sh / interact*.sh / pty_console.py
  mmcinfo.sh / orig_session.sh / test_*.sh
  README.md                       构建/运行/测试矩阵
  SHA256SUMS                      校验和
  logs\                           全部 UART/QEMU 日志
  src-evidence\                   U-Boot 源码片段
```

## 附录 C：复现最小命令

```bash
# 1) 构建（详见 README.md）
# 2) 解压测试卡
gunzip -k sdcard.img.gz

# 3) 原版：应看到 MMC 空
./qemu-system-aarch64 -M uboot-s5m2 -m 2G -display none \
  -serial file:orig.uart \
  -drive if=sd,index=0,file=sdcard.img,format=raw \
  -device loader,file=uboot.bin,addr=0x400180000,force-raw=on,cpu-num=0

# 4) 原补丁：应看到 "Reading file would overwrite reserved memory"
./qemu-system-aarch64 -M uboot-s5m2 -m 2G -display none \
  -serial file:sd_broken.uart \
  -drive if=sd,index=0,file=sdcard.img,format=raw \
  -device loader,file=uboot_sd.bin,addr=0x400180000,force-raw=on,cpu-num=0

# 5) 修正版：应看到 Starting kernel ...
./qemu-system-aarch64 -M uboot-s5m2 -m 2G -display none \
  -serial file:sd_fixed.uart \
  -drive if=sd,index=0,file=sdcard.img,format=raw \
  -device loader,file=uboot_sd_fixed.bin,addr=0x400180000,force-raw=on,cpu-num=0
```

---

**一句话收尾：** 模型证明了 U-Boot 能单独跑、SD/FAT 栈能用、FDT 补丁有效；
也证明了原 SD 补丁的加载地址错误是“代码级必现”的——修正地址后，SD 启动在模型内成立。
但“模型内成立”不等于“可以刷唯一机身”，真机的写入/恢复风险仍需单独解决。
