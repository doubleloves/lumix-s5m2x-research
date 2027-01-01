# 269 · stubby 移植到 SC2006B / Milbeaut M20V（GP2）可行性

> 日期：2026-12-03
> 对象：Panasonic DC-S5M2X（MC8223X）／Socionext SC2006B / Milbeaut M20V
> 材料：`local-research/milbeaut\stubby\stubby-1.60.1-main\`（hypoxic 镜像，SC2000/GP1 版）；
> 　　　GP2 官方 DTS（`research\milbeaut\gp2\`）；松下 4.19.124 内核源码（`work\oss\panasonic\`）；
> 　　　松下 U-Boot 2019.07 源码（`work\ub_src\u-boot\`）；本地报告 101/126/136/137/147/170/181/207/218/262
> 产物：`local-work/stubby\`（构建脚本、三个可编译镜像、补丁）
> 证据等级：**◆ 直接证据**（源码/字节/构建）／**◇ 强推断**（多源交叉，未上真机）／**○ 未验证**
> 总报告：`<workspace>\analysis\268-SD启动与救砖总报告.md`

---

## ① 一句话结论

**stubby 能编译，不能在 S5M2X 上直接启动；差的不是两个基址，而是“AArch64 + DDR 初始化 + ROM 入口/签名”三件事。**

- ◆ 我用 `arm-none-eabi-gcc 13.3.1` 把原版 SC2000 配置和一份新的 SC2006B 配置都编出来了（18 KB 级），
  并补上了 M20V 的 SDHCI 胶水代码；两者都通过链接、零重定位。
- ◆ 但 SC2006B 的 DRAM 在 **`0x4_00000000`（16 GiB）**，而 stubby 是 **32 位 ARMv7**。
  低 4 GiB 被 SRAM/MMIO 占满（报告 224/243），`0x4F000000`（bss）、`0x6F000000`（栈）、
  `0x40008000`（内核）、`0x42800000`（DTB）**没有一个是真 DRAM**。
  所以“把 `SDRAM_BASE` 从 0x40000000 改成 0x4_00000000”在 32 位代码里根本表达不出来。
- ◆ loader1 是 **AArch64**（入口 `mov x0,xzr…`，报告 262）；ROM 本身没有 dump，但它要跳 EL3 的
  AArch64 代码，大概率也是 AArch64（◇）。32 位 stubby 要么被 ROM 以 AArch32 方式进入
  （未知，且没有 ROM dump），要么需要一段 AArch64 跳板；
  即使进去了，也够不到高 DRAM，更无法用 32 位 ADMA 描述符把内核搬到高 DRAM。
- ◇ **P0 判定（详见 ⑫）**：GoPro GP2 要求签名 SD.DAT（HYPOXIC 原文，eFuse Key0）；
  SC2000/GP1 已证不需要；**S5M2X 大概率不需要**——它的 loader1 是 2 KiB 明文头 + 明文 AArch64，
  没有 `GPRO` 签名块，却能启动。但 S5M2X 未真机证明（○），仍需第二台机身做 raw 镜像实验。
- ◆ **P1 QEMU 实测（详见 ⑬）**：在 `-M s5m2` 的 0x19820000 上，
  `HOST_VERSION=0x2402`、`CAPABILITIES=0x057834B4`、`CLOCK 0x7F03→0x7F07`、
  CMD0/8/41/2/3/9/7/16/17 全部成功，CMD17 读到 MBR（`55AA`、分区 type `0x0C`）。
  胶水（0x100–0x2FF）QEMU 未建模，是剩余风险。
- **可以复用的部分**：SDHCI 寄存器层（标准 SDHCI 3.0/4.0）、USIO UART、VFAT/EXT2、文件加载流程、
  DTB 修改逻辑。**不能复用的部分**：32 位指针/启动 ABI、DDR 训练、ROM 入口与容器/签名。

### 1.1 完成度量化

| 层 | 状态 | 说明 |
|---|---|---|
| 源码编译 | ✅ 已完成 | SC2000 两版 + SC2006B AArch32 版，均 0 error |
| SDHCI 驱动 | 🟡 75% | 寄存器层 QEMU 通过；已补 32-bit 读写 + JCTUHS201 胶水；胶水/真机未测 |
| UART | 🟢 95% | 同一 USIO IP，改基址/通道/BRG 即可；pinmux 待确认 |
| VFAT/EXT2 | 🟢 90% | 原样可用；要求 MBR，不是 ROM 的 superfloppy 规则 |
| 启动 ABI | 🔴 0% | 现在是 ARM32 `r0=0,r1=0xFFFFFFFF,r2=dtb`；arm64 是 `x0=dtb` |
| 地址空间 | 🔴 0% | 32 位够不到 `0x4_00000000` |
| DDR 初始化 | 🔴 0% | SC2000 配置完全没有 DDR init；M20V 训练在 loader1 里（AArch64） |
| ROM 入口/签名 | 🟡 50% | P0：GoPro 要签名；S5M2X 大概率不要（◇）；无 ROM dump |

**结论：这是一次“AArch64 重写 + DDR 训练移植 + Boot ROM 逆向”的工程，不是一次 base-address 移植。**

---

## ② stubby 的完整启动流程

### 2.1 构建与链接：位置无关，入口偏移 0

`src/Makefile` 的关键选项（◆ 源码）：

```make
CC_OPTS := -fPIC -Os -mno-single-pic-base -marm -mthumb \
           -march=armv7ve -mcpu=cortex-a7 -mfloat-abi=soft ...
LD ... -T stubby.lds -nostdlib -o stubby.elf ...
OBJCOPY --gap-fill=0xff -O binary stubby.elf stubby.bin
```

`src/stubby.lds`：

```ld
. = 0x0;
stubby_start = .;
.text : { *(.initialtext) ... *(.got.plt) *(.got) ... *(.text) *(.rodata) *(.data*) }
stubby_end = .;
. = __STUBBY_DDR_VARS__;      /* 由 Makefile sed 成 CONFIG_SYS_SDRAM_BASE+OFFSET_STUBBY_DDR_VARS */
__bss_start = .; .bss (NOLOAD) : { ... }
.sdram (NOLOAD) : { *(.sdram_data) }
.stack : { ... STACK_AREA_SVC_CPU0 ... }
```

- 镜像**链接在 0**，但编译成 `-fPIC`，GOT 放在 `.text` 里，函数用 PC 相对方式取 GOT。
  我用 `readelf -r` 验证了生成的 ELF：**没有任何重定位**（`There are no relocations in this file`）。
  ⇒ 只要从镜像偏移 0 进入，**可以加载到任意 32 位地址**执行（0x3FFE0000、0x08200000 都行）。
- 但 `.bss`/`.sdram`/`.stack` 是 **NOLOAD 的绝对地址**：SC2000 配置下在 `0x4F000000`
  （bss 约 0x31660 B、sdram_data 0x300C B、stack 0x2214 B），启动代码绝对寻址。
  ⇒ “位置无关”只对代码成立，**数据段仍要求 0x4F000000 处有可写内存**。
- 二进制只到 `stubby_end`（.text 结束），所以 18 KB 左右；bss/stack 不占文件。

### 2.2 入口与低层初始化

`src/boot.S`：

- `reset` 在偏移 0（◆），先是一张 ARM 异常向量表：`b code`、`b undef_abort`、`b code`、`b pref_abort`、`b data_abort`。
- `code:`（无 `CONFIG_MULTI_CORE_LINUX` 时直接）→ `b lowlevel_init`。
- 如果定义了 `CONFIG_MULTI_CORE_LINUX`（`config-sc2000.h` 才有，`config-sc2000-sddat.h` 没有），
  才会做：关 MMU/D-cache/I-cache、TLB/BPI/ICache 失效、设 per-CPU 栈、清 GIC、放secondary core、
  写 `TRAPOLINE_ADDRESS` 的 unboot flag、把 `start_wait` 拷到 DDR、非 0 核去 wait。
- `STUBBY_DDR_VARS = CONFIG_SYS_SDRAM_BASE + OFFSET_STUBBY_DDR_VARS`（boot.S 末尾）。

`src/lowlevel_init.S`（◆）：

```asm
lowlevel_init:
    ldr r0, =0x02FAF080          ; 50 MHz
    mcr p15, 0, r0, c14, c0, 0   ; CNTFRQ
    ; 清 __bss_start..__bss_end（绝对地址 0x4F000000 起）
    bl serial_init
    ldr sp, =CONFIG_SYS_SDRAM_BASE + OFFSET_DDR_STACK   ; 0x6F000000
    bl boot_sequence
    bl jump_to_linux
```

⇒ 对 `config-sc2000-sddat.h` 这条路径：**不清 MMU/cache、不碰 GIC、不区分核**，
默认“上一级已经把 DDR、串口、MMU/cache 状态准备好，且只放了 core0”。
这正好解释它为什么能在 NAND 启动链里工作：loader1/M0 已经做完这些。
把它直接搬到 SD.DAT（ROM 刚上电）就会在清 bss 时碰 0x4F000000。

### 2.3 `boot_sequence()`：源、分区、文件系统

`src/boot-sequence.c`（◆）：

```c
void boot_sequence(void) {
    print_stubby_info();                    // 版本、CPU ID、安全状态、菜单提示
    while (boot_source < BS_COUNT) {        // BS_SD → BS_EMMC → BS_MEM
        if (!select_boot_source(boot_source)) {
            for (part = 0; ; part++) {
                r = try_boot_source(boot_source, part, check);
                if (r == 2) break;          // 无效分区 → 换下一个源
                if (!r) { puts(" Booting\n"); return; }
            }
        }
        boot_source++;
    }
    puts("boot failed\r\n\r\n");
    while (1);                              // 死循环，不回退
}
```

- `select_boot_source(BS_SD)` → `f_sdh30_init(0)`（初始化 SDHCI + 卡）；
- `partition_read_table()` 先读 **LBA0** 到 `table[1024]`；
- `try_boot_source()` 对每个分区：`parse_partition(part)` →
  `fat_check()` 或 `ext2fs_mount()` → `load_from_filesystem()`。
- `parse_partition` 要求 LBA0 的 `0x1FE/0x1FF == 55 AA`，再读 `0x1BE + 0x10*part` 的分区项；
  分区类型 0 / 长度 0 视为无效。
- **注意：stubby 自己要 MBR。** README 说的“ROM 不认分区表”是 **ROM** 的限制，
  不是 stubby 的；stubby 的 `partition_read_table()` 没有 superfloppy 分支。
- `fat_check()` → `do_fat_read_at()`：从分区起始扇区读 BPB，靠 `FAT12/16/32` 的 `fs_type`
  字符串识别；`bread()` 自动加 `partition_offset_blocks`。
  ⇒ 卡必须是 **MBR + 一个 FAT16/32 分区**（stubby 不支持 exFAT，也不支持 GPT）。
- `CONFIG_FOLLOW_PARTITION_BOOT_FLAG`：只要任意分区有 bootable 标志（0x80），
  没有该标志的分区会被跳过（返回 3）。所以卡上最好把目标分区标为 active。

### 2.4 文件加载顺序与 chain-boot

`src/load_image.c`（◆）：

```c
load_ads_kernel = (void *)(CONFIG_SYS_SDRAM_BASE + OFFSET_KERNEL);   // 0x40008000
load_ads_dtb    = (void *)(CONFIG_SYS_SDRAM_BASE + OFFSET_DTB);      // 0x42800000
load_ads_initramfs = (void *)(CONFIG_SYS_SDRAM_BASE + CONFIG_INITRAMFS_OFFSET); // 0x43000000

klen = _filesystem_read(rootfstype, bootloader_path, load_ads_kernel, MAX_BOOTLOADER_SIZE);
if (klen > 0) run_bootloader = 1;
else {
    klen = read(kernel_path, load_ads_kernel, OFFSET_DTB - OFFSET_KERNEL);
    dtblen = read(dtb_path, load_ads_dtb, MAX_DTB_SIZE);
    initramfslen = read(initramfs_path, load_ads_initramfs, MAX_INITRAMFS_SIZE); // 可选
    dtb_config_len = read(dtb_config_path, dtb_config, ...);                     // 可选
}
```

- **先试 `/boot/u-boot.bin`**（`CONFIG_FILEPATH_BOOTLOADER`），最大 **1 MiB**；
  读到就 `run_bootloader=1`，跳过 kernel/dtb/initramfs/dtb.cfg，直接返回 0。
- 没有 u-boot.bin 才读 `/boot/Image-nolpae`（可解压内核或 zImage 改名）、
  `/boot/mlb01-evb-sd.dtb`、`/boot/initramfs`、`/boot/dtb.cfg`。
- 内核最大 `OFFSET_DTB - OFFSET_KERNEL` = 0x2800000 - 0x8000 = **39.5 MiB**；
  DTB 最大 50 KiB；initramfs 最大 128 MiB。
- `CONFIG_RSA_SIGNATURE` 未定义（SC2000 sddat 配置里被注释掉），所以**不校验、不加载 .sig**。
- `update_dtb()` 会改 `/chosen/bootargs`、memory、initrd-start/end；
  `process_dtb_config()` 解析 `dtb.cfg` 的 `+=`/`=`/`< >`/`[ ]`。

### 2.5 `jump_to_linux()`：ARM32 启动 ABI

```c
void jump_to_linux(void) {
    void (*kernel_entry)(int zero, int arch, uint params) = load_ads_kernel;
    *(volatile u32 *)0x1D010000 = 1;             // 时间戳
    kernel_entry(0, 0xFFFFFFFF, (u32)load_ads_dtb);
}
```

⇒ **r0 = 0，r1 = 0xFFFFFFFF（表示用 DTB，不是 ATAGS），r2 = DTB 物理地址**。
这是 ARM32 Linux 的 boot protocol。chain-boot U-Boot 时也用同一入口（r2 指向
`load_ads_dtb`，但此时 DTB 没加载，内容是垃圾；U-Boot 一般忽略 r2）。

### 2.6 启动时内存布局（SC2000 配置）

| 区域 | 地址 | 大小/说明 |
|---|---:|---|
| stubby 代码/只读数据 | `0x00000000`（加载基址可变） | 约 18–36 KB |
| `__bss_start` | `0x4F000000` | SC2000：`0x0f000000 + 0x40000000` |
| `.sdram_data`（load_ads_*、dtb_config） | `0x4F031660` 起 | NOLOAD |
| 栈区（SVC/IRQ/FIQ/UND/ABT/IDLE） | `0x4F03466C` 起 | 约 0x2214 B |
| 实际运行栈 `sp` | `0x6F000000` | `SDRAM_BASE + 0x2f000000` |
| 内核加载 | `0x40008000` | `SDRAM_BASE + 0x8000` |
| DTB | `0x42800000` | `SDRAM_BASE + 0x02800000` |
| initramfs | `0x43000000` | `SDRAM_BASE + 0x03000000` |
| 页表（可选） | `0x58000000` | `SDRAM_BASE + 0x18000000`（M8M/多核路径用） |

### 2.7 运行环境（MMU/cache/栈/核）

| 项 | `config-sc2000-sddat.h` 的行为 | 含义 |
|---|---|---|
| MMU | **不关**（关 MMU 的代码在 `CONFIG_MULTI_CORE_LINUX` 里） | 假定上一级已关或已建好 identity map |
| D-cache/I-cache | **不主动失效/关闭** | 假定上一级状态可用；DMA 前后用 `flush_cache()` |
| 栈 | `sp = 0x6F000000`（DDR） | DDR 必须已初始化 |
| bss | 绝对地址 0x4F000000 | DDR 必须已初始化 |
| 核 | 只处理 core0（无 MPIDR 分支） | 假定 ROM 只释放 core0 |
| 异常向量 | 偏移 0 的向量表 | ROM 跳 0 即可用 |
| 时间戳 | `*(u32*)0x1D010000 = 1` | SC2000 的 timestamp 寄存器；M20V 地址不同 |

### 2.8 A–G 速查

| 问题 | 答案 |
|---|---|
| A. 从哪里开始执行 | 镜像偏移 0 的 `reset`；链接地址 0，但 PIC，可加载到任意 32 位地址 |
| B. 怎么判断 boot source | `boot_sequence()` 固定顺序：SD → eMMC → mem；没有“读 strap/寄存器判断” |
| C. 怎么初始化 SDHCI | `f_sdh30_init(0)` 读 0xFE 版本 → `add_sdhci()`（MLB01 胶水 + 标准 SDHCI 复位/时钟/上电）→ `mmc_init()` 发 CMD0/CMD8/ACMD41/CMD2/CMD3/CMD9/CMD7… |
| D. 怎么解析 VFAT/EXT2 | 先读 LBA0 分区表，再读分区 BPB；`fat_check()`/`ext2fs_mount()`；`bread()` 加分区偏移 |
| E. 怎么 chain-boot U-Boot | 先读 `/boot/u-boot.bin` 到 0x40008000（≤1 MiB），返回后 `jump_to_linux()` 以 ARM32 ABI 跳转 |
| F. 内存布局 | 见 2.6；bss/stack 在 0x4F000000/0x6F000000，内核 0x40008000，DTB 0x42800000 |
| G. .par 是什么 | 见 ③；是 stock SD.DAT（NAND 刷写器）的输入，stubby 完全不读 |

---

## ③ `SD\boot.par` / `nand.par` / `pardata.par` / `SDRAM.PAR` 是什么

### 3.1 实测内容

四个文件都是 **CRLF 文本、每行一个 0x 十六进制数**（◆ 字节）：

| 文件 | 大小 | 首行/关键值 | 作用 |
|---|---:|---|---|
| `boot.par` | 184 B | `0x00010001`, `0x3FFE0300`, `0x3FFE0300`, `0x00000800`, …, `P24`,`P25` | 启动镜像描述：入口/加载地址 0x3FFE0300、大小 0x800、CPU/参数标志、两个板级参数 |
| `nand.par` | 286 B | `0x08000000`, `0x01020a03`, `0x0b020203`, …, `P37`,`P41` | NAND 控制器/几何/ECC/时序参数（页大小、块大小、ECC 位数、坏块策略等） |
| `pardata.par` | 715 B | `0x0000000A`, `0x00080000`, `0x50000000`, `0xA0000000`, `0x41000000`, … | 分区/加载表：把哪些区间搬到哪些地址（0x50000000、0xA0000000、0x41000000 等） |
| `SDRAM.PAR` | 1529 B | `0x00001FFF`, `0x0006FFFF`, `0x005C0311`, … | DDR3 控制器寄存器序列（SC2000 板级 DDR 初始化） |

`SD-GP1\` 与 `SD-ES3\` 的对比（◆ 哈希）：

| 文件 | SD | SD-ES3 | SD-GP1 |
|---|---|---|---|
| `SD.DAT` | 35,392 B / `3BF2FB6D…` | 35,872 B / `7F7A2369…` | **35,872 B / `7F7A2369…`（与 ES3 完全相同）** |
| `boot.par` | `1D3CB752…` | 同 SD | `5872B63E…`（大小 0x10800、P46/P45） |
| `SDRAM.PAR` | `776FDC77…` | `EF58F70D…` | `C8273320…` |

⇒ GP1 直接复用 ES3 的 SD.DAT 二进制，只换了板级 `boot.par`/`SDRAM.PAR`。
这也说明 **SD.DAT 是“与板级参数解耦”的通用刷写器**，DDR/NAND 参数在 .par 里。

### 3.2 结论：它们不是 stubby 的配置

- ◆ 在 stubby 全部源码里 grep `.par`/`PAR`/`SDRAM.PAR`/`NAND.PAR`：**零命中**（除了 `parse_partition` 这种同名函数）。
- ◆ stock `SD\SD.DAT` 里有这些字符串：
  `BOOT.PAR`、`SDRAM.PAR`、`NAND.PAR`、`PARDATA.PAR`、`DEVICE.PAR`、`SECURE.PAR`、`DATA.BIN`、
  `FAT12/16/32`、`MILBEAUT`（在偏移 0x9f0、0xa00、0x5a44、0x5dd8 附近）。
- ⇒ **stock SD.DAT 是一个自带 FAT 驱动 + NAND 刷写器的独立程序**：它从 SD 卡读
  `*.PAR` 和 `DATA.BIN`，按参数初始化 DDR/NAND，把 DATA.BIN 写进 NAND。
  它不是 stubby，也不加载 Linux。

### 3.3 `DATA.BIN` / `MILBEAUT` 容器

`Get_data_bin.sh`（◆）：

```
DATA.BIN = addHeader(type=3, param=0, RS_MILBCM0.bin, 2048 对齐)
         + addHeader(type=4, param=0, stubby.bin,    16 对齐)

header = "MILBEAUT" | u8 type | u8 0 | u8 param | u8 0 | u32 length(LE)
```

- `RS_MILBCM0.bin`（61,740 B）是 M0/引导监视器，链接在 0x3FFE0000（◆ 其字面量全是 0x3FFE…）；
- `stubby.bin` 是 NAND 启动用的 stubby 变体；
- `DATA.BIN` 由 SD 刷写器写进 NAND，之后由 NAND 启动链加载到 0x41000000（`nand.par` 的 `dram_load_addr`）。

⇒ 对 GP2 的 SD.DAT 路径，**这套 .par/DATA.BIN 体系没有直接用处**；
但如果 GP2 的 SD.DAT 也是“签名 MILBEAUT 容器”，容器格式和这套头有关系（见 ⑧）。

---

## ④ SC2000A vs SC2006B 差异清单

| # | 项 | SC2000A（stubby 目标） | SC2006B / M20V（S5M2X） | 影响 |
|---:|---|---|---|---|
| 1 | CPU | Cortex-A7（ARMv7-A，32 位） | 4× Cortex-A53（ARMv8-A，可 AArch64/AArch32） | ◆ 指令集/异常级/启动态都要重做 |
| 2 | stubby 编译目标 | `-march=armv7ve -mcpu=cortex-a7 -mthumb` | 需 `aarch64-none-elf` 或 AArch32 但 A53 调优 | AArch32 可编，但见 #5 |
| 3 | DRAM 基址 | `0x40000000`（1 GiB 窗口） | **`0x4_00000000`（16 GiB）**，非安全 4 GiB + 安全 4 GiB | ◆ 32 位指针够不到 |
| 4 | 低 4 GiB | 主要是 DRAM | SRAM（0x08200000/0x08400000）+ MMIO（0x0C000000–0x4B3FFFFF） | ◆ 报告 224/243 |
| 5 | SRAM | SD.DAT 链接 `0x3FFE0000`；`SRAM_BASE 0x01000000` | loader1 `0x08200000`（129,024 B）、loader SRAM `0x08400000` | 加载基址/入口约定不同 |
| 6 | SDHCI（卡槽） | `0x1B010000`（SDH30，UHS-I） | `0x19820000`（SD1）/`0x19824000`（SD2），UHS-II 4.0 控制器；另有 `0x19830000` SD0 3.0 | 寄存器兼容，胶水不同 |
| 7 | SDHCI 访问宽度 | 16/32 位均可（SDH30） | **只允许 32 位和 8 位**；16 位要 32 位 RMW | ◆ U-Boot/内核驱动都这么写 |
| 8 | SDHCI 胶水 | Fujitsu SDH30 + SC2000 板级 GPIO | JCTUHS201：CR_SET/CDR_SET/SOFT_RESET/BCLKSEL/CS_PORT/AHB_CONFIG/ESD_CONTROL | ◆ 内核 `sdhci-milbeaut.c` |
| 9 | UART | USIO `0x1E700000+0x10`（ch1），~100 MHz | USIO `0x0E700000+0x70`（ch7），**200 MHz** | ◆ 同 IP，改基址/BRG |
| 10 | UART pinmux | EPCR `0x1D022200`（PE4/5） | M20V pinmux 不在 EPCR；loader1 已配好 | 需确认 ROM 路径是否已 mux |
| 11 | 时钟 | CNTFRQ 50 MHz；UART ~100 MHz | CNTFRQ 25 MHz（U-Boot DTS arm-timer 25 MHz）；UART 200 MHz | `US_SPIN_FACTOR`/BRG 要重算 |
| 12 | 启动 ABI | ARM32：r0=0, r1=0xFFFFFFFF, r2=dtb | arm64 Image：x0=dtb，2 MiB 对齐，MMU/cache off | ◆ 完全不同 |
| 13 | 启动介质 | SD 卡 FAT16/32（MBR）或 NAND DATA.BIN | 零售 MDR=NAND（◇）；SD.DAT 路径要 MDR 模式 2/3/4 | ○ 零售机引脚锁死 |
| 14 | 安全 | 无强制签名（stubby 默认 No security） | GP2：ECDSA-P256 + eFuse Key0；SD.DAT 需签名（外部） | ◇ 报告 101 |
| 15 | DDR 初始化 | SC2000 配置不做（依赖上一级/SDRAM.PAR） | loader1 做 1215 个 retention CSR 的 PHY 训练（AArch64） | ◆ 报告 243/256 |
| 16 | 代码规模 | 18 KB（无 crypto） | 还要加 AArch64 启动、DDR、签名校验 | 128 KiB SRAM 仍够 |

---

## ⑤ SDHCI IP 是否兼容（从内核驱动找证据）

### 5.1 先厘清：M20V 有 **三个** SDHCI，不是一个

GP2 官方内核 DTS（`research\milbeaut\gp2\arch_arm64_boot_dts_socionext_milbeaut-m20v.dtsi`，◆）：

| 节点 | 地址 | compatible | 说明 |
|---|---:|---|---|
| `sd0: mmc0@19830000` | `0x19830000` | `socionext,milbeaut-m20v-sdhci-3.0` | SDHCI 3.0，4-bit；松下 DTS 里唯一 `okay` 的 mmc 节点 |
| `sd1: mmc1@19820000` | `0x19820000` + UHS-II `0x19828200/0x19828000` | `socionext,milbeaut-m20v-sdhci-4.0` | **卡槽 1**，UHS-II 4.0 |
| `sd2: mmc2@19824000` | `0x19824000` + UHS-II `0x1982c200/0x1982c000` | `socionext,milbeaut-m20v-sdhci-4.0` | **卡槽 2**，UHS-II 4.0 |

松下 S5M2X 的 Linux DTB（`work\kernel137\devicetree.dts`，◆）：

```
mmc0@19830000  compatible = "socionext,milbeaut-m20v-sdhci-3.0"  status = okay
emmc@19810000  compatible = "socionext,mlb01-emmc-5.0"           status = disabled
```

报告 137/181/207/218（◆/◇ 反汇编 + sdd.ko 证据）：

- **生产路径的两个卡槽是 `0x19820000`（md_sd1）和 `0x19824000`（md_sd2）**，
  由 RTOS 的 `sdd.ko` 直接 ioremap；UHS-II 段是 `0x19828000`/`0x1982C000`。
- **`0x19830000` 是 Linux 的 `mmc0`，在 S5M2X 上推断为 QCA9377 SDIO Wi-Fi 的宿主**，
  不是用户 SD 卡槽（报告 137 §990；报告 126 也持此说）。
- 本地 QEMU 机器模型也只实现 `0x19820000/0x19824000` 两个 SDHCI（IRQ 189/194 接 RTOS GIC），
  没有 `0x19830000`（报告 170）。

⇒ **对“Boot ROM 从 SD 卡读 SD.DAT”这件事，要用的是卡槽控制器 `0x19820000`（槽1）**；
`0x19830000` 是 Wi-Fi SDIO，方向上就不对。
任务材料里“`mmc@19820000` 槽 0 / `mmc@19824000` 槽 1”对应 GP2 DTS 的 sd1/sd2（物理槽 1/2）；
外部研究“Mode 2 初始化 0x19820000”也一致。

**这也回答了 lead 的“0x19820000 vs 0x19830000”问题：两个都存在，但不是同一用途。**
stubby 的 `config-sc2006b-a32.h` 用 **0x19820000**。

### 5.2 内核驱动证据（最强）

`work\oss\panasonic\linux-4.19.124\drivers\mmc\host\sdhci-milbeaut.c`（38,424 B，◆ 源码）：

```c
/* Vendor specific registers (0x100 - 0x2ff) */
#define MLB_BCLKSEL		0x1E0
#define MLB_CS_PORT_CONTROL	0x1E4
#define MLB_SOFT_RESET		0x200
#define MLB_WP_CD_LED_SET	0x210
#define MLB_CR_SET		0x220
#define MLB_CDR_SET		0x230
...

static const struct of_device_id mlb_dt_ids[] = {
    { .compatible = "socionext,milbeaut-m10v-sdhci-3.0", ... },
    { .compatible = "socionext,milbeaut-m20v-sdhci-3.0", ... },
    { .compatible = "socionext,milbeaut-m20v-sdhci-4.0", ... },
    { .compatible = "socionext,milbeaut-karine-sdhci-3.0", ... },   // GP2 "Karine"
    ...
};
```

关键代码（◆）：

```c
/* 只允许 32-bit / 8-bit 访问：16-bit 读写用 32-bit RMW */
inline u16 sdhci_mil_read_w(struct sdhci_host *host, int reg) {
    if (reg == SDHCI_TRANSFER_MODE) return priv->transfer_data;
    data = readl(host->ioaddr + (reg & ~3));
    return (u16)(data >> (8 * (reg & 2)));
}
inline void sdhci_mil_write_w(struct sdhci_host *host, u16 val, int reg) {
    if (reg == SDHCI_TRANSFER_MODE) { priv->transfer_data = val; return; }
    if (reg == SDHCI_COMMAND) { data = priv->transfer_data; priv->transfer_data = 0; }
    else data = readl(host->ioaddr + (reg & ~3));
    ...
    writel(data, host->ioaddr + (reg & ~3));   // TRANSFER_MODE+COMMAND 合成一次 32-bit 写
}
```

- `sdhci_milbeaut_bridge_init()` 写 `CR_SET`（TOCLKUNIT/TOCLKFREQ/BCLKFREQ）、`CDR_SET=3`、`WP_CD_LED=LED_INV`；
- `sdhci_milbeaut_vendor_init()` 写 `IO_CONTROL2`（CRES_O_DN/MSEL_O_1_8）、
  `AHB_CONFIG = SIN | INCR_16 | INCR_8 | INCR_4`、`ESD_CONTROL |= CMD_DAT_DELAY`；
- `s30_reset()` 在 `RESET_ALL` 后重写 `BCLKSEL/CS_PORT`；
- quirks：`NO_ENDATTR_IN_NOPDESC | INVERTED_WRITE_PROTECT | CLOCK_BEFORE_RESET |
  CAP_CLOCK_BASE_BROKEN | DELAY_AFTER_POWER`，quirks2 里还有 `PRESET_VALUE_BROKEN`、
  `BROKEN_SDR50_TUNING` 等。

⇒ 这是**标准 SDHCI 3.0/4.0 寄存器 + JCTUHS201 胶水**，不是私有 IP。
stubby 的 `sdhci.c` 是标准 SDHCI 驱动，寄存器层可以直接用；**差的是胶水和访问宽度**。

### 5.3 U-Boot 驱动证据

`work\ub_src\u-boot\drivers\mmc\milbeaut-sdhci.c`（7,535 B，◆）：

- 同样的 `write_w/read_w` 32-bit RMW（第 88–137 行）；
- `milbeaut_sdhci_prepare()`：`sd4clk=200 MHz` → `CR_SET`，`SOFT_RESET` 拉低再拉高，`io_init()`；
- `milbeaut_sdhci_init()`：`io_init()`、`AHB_CONFIG = SIN_EN|INCR_SEL 7`、`ESD_CONTROL = CMD_DAT_DELAY`；
- compatible 只有 `socionext,milbeaut-sdhci`，地址来自 DTS。

U-Boot 的 DTS 只有 `mmc@19820000/19824000`（都 disabled），也侧面证明它面向的是**卡槽**，
不是 0x19830000 的 SD0。

◆ 我又直接扫了 program 里的 U-Boot 二进制（309,248 B，`work\sdboot\uboot.bin` / `work\flashpath\uboot_v27.bin`）：
`0x19820000` 与 `0x19824000` 在 FDT 中各出现 **1 次（大端）**，`0x19830000` **0 次**。
这从二进制层再次确认：U-Boot 只知道两个卡槽控制器，不知道 0x19830000。

### 5.4 stubby 的 F_SDH30 路径差什么

| 项 | stubby `sdhci.c` 现状 | M20V 需要 | 我做的改动 |
|---|---|---|---|
| 16-bit 读 | 直接 `readw()` | 32-bit RMW | `sdhci_m20v_readw()` + 宏替换 |
| 16-bit 写 | 直接 `writew()` | 32-bit RMW，TRANSFER_MODE 锁存到 COMMAND | `sdhci_m20v_writew()` |
| `SDHCI_QUIRK_REG32_RW` | **只定义，从未使用**（◆ grep 全源码只命中 sdhci.h:240） | 必须真的实现 | 同上 |
| 胶水复位 | MLB01 路径写 0x200（SC2000） | CR_SET 必须在复位保持时写，再释放 RSTX | `sdhci_m20v_prepare()` |
| 时钟/能力 | `max_clk=175 MHz`，SC2000 下 `clock>32 MHz` 截到 32 MHz | SD4CLK=200 MHz → BCLK=50 MHz；cap 从寄存器读 | `max_clk=50 MHz`，CR_SET 用 200 MHz 算 |
| AHB/ESD | 无 | `AHB_CONFIG=0x0F`，`ESD_CONTROL|=BIT(9)` | `sdhci_m20v_prepare()` |
| CS/CMD/DAT | 无 | `BCLKSEL.REGSEL` 包住 `CS_PORT=0x000F0101` | `sdhci_m20v_io_init()` |
| RESET_ALL 后 | 无 | 胶水被清，要重做 `io_init` | `sdhci_init()` 里加 |
| 4.0/UHS-II | 无 | `sd40_macro` 时 `BCLKSEL/CS_PORT` 在 reset 后重写；UHS2 段另算 | 已做 CS_PORT；UHS2 未做 |

### 5.5 结论

- **寄存器层兼容**：SDHCI 3.0 标准寄存器 + 0x100–0x2FF 胶水；stubby 的 `sdhci.c` 可以复用。
- **不是“只改基址”**：16-bit RMW、胶水初始化、时钟/能力、4.0 复位路径都要补。
  我已补到“能编译、逻辑与 U-Boot/内核驱动一致”的程度；**未上机**。
- **基址选 `0x19820000`**（卡槽 1）。`0x19830000` 是 SD0/3.0，S5M2X 上是 Wi-Fi SDIO。
- 卡槽是 SDHCI **4.0** 控制器；只跑普通 SD（非 UHS-II）时，用它的 `uhs1` 窗口
  （0x19820000 起 0x4000）即可，UHS-II 段（0x19828000）不用碰。

---

## ⑥ UART 是否兼容

### 6.1 同一个 USIO IP

stubby `src/serial-usio.c`（◆）：

```c
writew(0x363, CONFIG_SYS_USIO + 0x06);  // BRG
writew(0,     CONFIG_SYS_USIO + 0x0C);  // FCR
writeb(0,     CONFIG_SYS_USIO + 0x00);  // SMR
writeb(0,     CONFIG_SYS_USIO + 0x02);  // ESCR
writeb(0x80,  CONFIG_SYS_USIO + 0x03);  // SSR
writeb(3,     CONFIG_SYS_USIO + 0x01);  // SCR
writeb(1,     CONFIG_SYS_USIO + 0x00);  // SMR: SOE=1
```

U-Boot `serial_milbeaut.c`（◆）的结构体：

```c
struct milbeaut_serial {
    u8 smr; u8 scr; u8 escr; u8 status;
    u16 rx; u16 rate; u32 __rsv0; u16 fcr; u16 fbyte;
} __packed;
```

⇒ 偏移完全一致：SMR 0、SCR 1、ESCR 2、SSR 3、TDR/RBR 4、BRG 6、FCR 0x0C。
**是同一个 USIO。**

### 6.2 差异只有基址/通道/时钟

| 项 | SC2000 | SC2006B |
|---|---|---|
| 基址 | `0x1E700000 + ch*0x10` | `0x0E700000 + ch*0x10` |
| 通道 | ch1 (`0x1E700010`) | **ch7 (`0x0E700070`)** |
| UART 时钟 | ~100 MHz（BRG 0x363 = 867） | **200 MHz**（U-Boot `milbeaut-sc2006b` = 150/200 MHz 表里是 200 MHz） |
| BRG | `0x363` | `200000000/115200 - 1 = 1735 = 0x6C7` |
| pinmux | EPCR `0x1D022200`，PE4/5 | M20V 的 pinmux 不在 EPCR；U-Boot 驱动完全不做 pinmux |

⇒ 改动量：`CONFIG_SYS_USIO_CH 7`、`CONFIG_SYS_USIO 0x0E700070`、`CONFIG_SYS_USIO_BRG 0x6C7`，
并跳过 SC2000 的 EPCR 分支。已做，编译通过。
**风险**：如果 ROM 的 SD.DAT 路径没有预先 mux UART7，stubby 的串口不会出字；
需要找到 M20V 的 pinmux 寄存器（可能在 `misctop@d150000` 或 pinctrl），或依赖 ROM/loader1 已配置。

---

## ⑦ ARMv7 vs ARMv8 的问题

### 7.1 A53 能不能跑 AArch32？

- Cortex-A53 支持 AArch64 和 AArch32；AArch32 可在 EL0/EL1 运行（EL2/EL3 取决于实现/配置）。
  stubby 的 ARMv7 代码（`-march=armv7ve`）**指令层**在 A53 的 AArch32 状态下可以执行。
- 但“能不能跑”不等于“会被怎样进入”。SC2006B 的 ROM/loader1 是 AArch64：
  loader1 入口 `mov x0,xzr / mov x1,xzr …`（◆ 报告 262），说明 NAND 路径是 AArch64 EL3。
  SD.DAT 路径由 Mask ROM 进入，**进入时的 Exception Level / 执行态没有任何本地证据**。

### 7.2 地址空间是硬墙

- ◆ DRAM 基址 `0x4_00000000`（报告 243；GP2 DTS memory@4,03700000；U-Boot `bi_dram` 从 0x4_03700000 起）。
- ◆ 低 4 GiB 是 SRAM/MMIO：`0x08200000` boot monitor、`0x08400000` loader SRAM、
  `0x0C000000–0x4B3FFFFF` MMIO（报告 224/243）。
- stubby 的 32 位绝对地址：
  - bss `0x4F000000` → 低 4 GiB 内，**不是 DRAM**；
  - 栈 `0x6F000000` → 同上；
  - 内核 `0x40008000`、DTB `0x42800000` → 同上。
- 即使把 `CONFIG_SYS_SDRAM_BASE` 改成 `0x4_00000000`，C 代码里的 `void *`/`u32` 仍是 32 位，
  `0x4_00000000` 会被截成 0；`ldr r0,=0x400000000` 在 ARM 里也放不下。
- SDHCI 的 ADMA 描述符在 stubby 里是 32 位 `addr`（`sdhci.c` 的 `struct adma_descriptor`），
  也只能描述 32 位物理地址；M20V 的 ADMA64 没实现。
- ⇒ **AArch32 stubby 无法把内核/DTB 放进真 DRAM，也无法跳转到那里执行。**

### 7.3 三条可能路径

| 路径 | 做法 | 可行性 | 工作量 |
|---|---|---|---|
| A. AArch64 重写 | 新 boot.S（EL3/EL1→EL2/EL1）、64 位指针、arm64 Image ABI、MMU/cache、PSCI | 技术上正确；仍需 DDR init + 签名 | 2–4 人周（不含 DDR） |
| B. AArch64 跳板 + AArch32 stubby | ROM 先跑 AArch64 shim，设 `SCR_EL3.RW`、`SPSR`、`ELR` 掉到 AArch32；再用 LPAE 把高 DRAM 映射到低 VA；SDHCI 用 ADMA64/显式 64 位地址 | 需 ROM 以 AArch64 进入且允许掉 AArch32；LPAE/ADMA64 改造大 | 3–6 人周，且依赖 ROM 行为 |
| C. 纯 AArch32 | 期望 ROM 以 AArch32 进入，且提供一个低地址 DRAM 别名 | **无证据**；QEMU/报告都显示低 4 GiB 无 DRAM | 不可行（除非 ROM 真的做了 alias） |

### 7.4 启动 ABI 也不同

| 项 | stubby 现在（ARM32） | arm64 Linux |
|---|---|---|
| 参数 | `r0=0, r1=0xFFFFFFFF, r2=dtb` | `x0=dtb PA`，`x1..x3=0` |
| 内核格式 | 未压缩 `Image` 或 zImage | 未压缩 `Image`，**2 MiB 对齐** |
| MMU/cache | 不保证关 | 必须关（MMU off, D-cache off, I-cache可开） |
| 异常级 | EL1（或 non-secure） | EL2（或 EL1，视配置） |
| 设备树 | r2 指向 DTB | x0 指向 DTB |

⇒ 即使把地址问题解决，`jump_to_linux()` 也要重写成 arm64 版本。

### 7.5 结论

**ARMv7→ARMv8 不是“换个编译器”的问题，是“换一套启动模型 + 地址模型”的问题。**
AArch32 版本可以保留作为“驱动/文件系统参考实现”，但不能作为 S5M2X 的 SD.DAT。

---

## ⑧ Mask Boot ROM 调 SD.DAT 的约定

### 8.1 实测 stock SC2000 SD.DAT（重要：它不是 stubby）

◆ 字节事实：

| 项 | 值 |
|---|---|
| 大小 | `SD\SD.DAT` 35,392 B；`SD-ES3\SD.DAT` 35,872 B |
| 链接基址 | **`0x3FFE0000`**（60 个 0x3FFExxxx 字面量；0 个 0xFFE0xxxx） |
| 开头 | `00 48 00 47` = `ldr r0,[pc,#0]; bx r0`，取 `[0x3FFE0004]=0x3FFE0409` → 跳 `0x3FFE0408` |
| 0x3FFE0400 | 有效 Thumb 代码：`cmp r0,#0; beq 0x40a; movs r0,#4; bl …` |
| 字符串 | `BOOT.PAR`/`SDRAM.PAR`/`NAND.PAR`/`PARDATA.PAR`/`DEVICE.PAR`/`SECURE.PAR`/`DATA.BIN`/`FAT12/16/32`/`MILBEAUT` |
| 结论 | **NAND 刷写器**，不是 stubby，不加载 Linux |

- 入口有两种解释（◇）：
  1. ROM 跳到 **base+0x400**（0x3FFE0400）——与报告 262 的 GP1 “0xFFE00400” 说法同形；
  2. ROM 跳到 base+0，由 trampoline 跳 0x3FFE0408——但 0x408 落在一条 4 字节 BL 的中间，
     看起来像链接/入口差 8 字节的遗留问题。
- 无论哪种，**SD.DAT 是 raw 镜像，没有容器头/签名**（SC2000/GP1 这一代）。

### 8.2 ROM 怎么找文件、怎么加载

- README（◆）：
  - M8M：“SD card WITH A VFAT FILESYSTEM DIRECTLY ON THE DEVICE. The ROM does NOT understand partition tables.”
  - SC2000：“Copy all file at SD directory to SD card which was formatted by FAT32 or FAT16.”
- 外部分析（任务材料，○）：
  - SD.DAT 最大 128 KiB，加载到 SRAM `0x08200000`，无签名、无容器头；
  - Mode 2 = SD 槽1（初始化 `0x19820000`），Mode 3 = 槽2，Mode 4 = USB；
  - 入口 `0xE190(2)`，初始化 `0x2040`，读 FAT32 `0xD308/0xD89C`，跳转 `0xE320`。
- 本地能确认的（◆）：loader1 的 load/entry = `0x08200000`，AArch64；loader1 不读 SD；
  零售 MDR=NAND（报告 262）。
- **ROM 到底认 MBR 还是 superfloppy，本地没有 ROM dump，无法定论。**
  M8M 的 README 明说 superfloppy；SC2000 的 README 只说 FAT16/32。
  而 stubby 自己要 MBR（见 2.3），所以“给 stubby 用的卡”和“给 ROM 找 SD.DAT 的卡”
  可能是两种布局，不能混为一谈。

### 8.3 GP2 的两种冲突说法

| 说法 | 来源 | 内容 | 置信度 |
|---|---|---|---|
| raw、无签名、128 KiB、0x08200000 | 任务材料（外部研究） | 可直接放自制 SD.DAT | ○ 未给原始出处 |
| 必须签名 | HYPOXIC（报告 101 §2.2 引用） | “the bootROM now requires a signed SD.DAT or USB supplied image to run EL3 security level code. Therefore, a third party recovery tool may not be possible…” | ◇ 外部一手研究 |
| 签名容器头 | 报告 101 §2.2 | `MILBEAUT` 容器，0x200 数据起点，ECDSA-P256，eFuse Key0；0xC4 签名类型 2 | ◇ 外部资料 |

- 如果 GP2 真的要求签名：**未签名 SD.DAT 在 ROM 验签阶段就被拒绝，根本不会跳到我们的代码**。
  这与“AArch32/AArch64”无关，是前置门槛。
- 如果是 raw：还要确认 ROM 的进入态（AArch64?）、加载基址（0x08200000?）、入口偏移（0? 0x400?）。
- ◆ 本地反证：官方 UPD 里没有 SD.DAT/BOOT.PAR/DATA.BIN（报告 262）；
  loader1 没有 SD 代码；零售 MDR=NAND。⇒ 在零售机上，SD 路径**至少不是默认路径**。

### 8.4 stubby 对卡的要求（与 ROM 独立）

- MBR（LBA0 的 0x55AA + 分区项）；
- 一个 FAT16/32 分区（不支持 exFAT/GPT）；
- `/boot/u-boot.bin` 或 `/boot/Image-nolpae` + `/boot/*.dtb`（+ 可选 initramfs/dtb.cfg）；
- 分区最好标 active（`CONFIG_FOLLOW_PARTITION_BOOT_FLAG`）。

### 8.5 结论

- SC2000/GP1 的 SD.DAT 约定是“raw、FAT、SRAM 0x3FFE0000、入口 +0x400”，**已被字节证实**。
- GP2 的约定**没有本地 ROM dump**；外部证据指向“签名 MILBEAUT 容器 + 0x08200000 + 128 KiB”。
- 自制 SD.DAT 能否被零售 S5M2X 执行，**目前不能证明**；按签名说法则是“不能”。

---

## ⑨ 移植方案（逐项改动）

### Phase 0：构建复现（已完成）

- 用 `work\stubby\build.py` 复刻 `src/Makefile`（Windows 无 make/sed）。
- 结果：
  - `config-sc2000-sddat.h` → 18,464 B；
  - `config-sc2000.h` → 19,128 B；
  - `config-sc2006b-a32.h` → 18,448 B。
- 三个 ELF 都 **0 relocation**，证明 PIC 成立。

### Phase 1：SDHCI 胶水（已完成到“可编译”）

改动文件：`src/sdhci.h`、`src/sdhci.c`（补丁在 `work\stubby\patches\`）。

1. `struct sdhci_host` 增加 `transfer_data` 锁存；
2. `sdhci_m20v_readw/writew()`：32-bit RMW，TRANSFER_MODE 锁存，COMMAND 时合并写出；
3. `sdhci_m20v_prepare()`：
   - `SOFT_RESET=0` 保持复位；
   - `CR_SET = TOCLKUNIT | (200/16)<<16 | (200/4)<<8`；
   - `CDR_SET=3`、`WP_CD_LED=LED_INV`；
   - `SOFT_RESET=RSTX` 释放，`udelay(50)`；
   - `BCLKSEL.REGSEL=1` → `CS_PORT=0x000F0101` → `REGSEL=0`；
   - `AHB_CONFIG = SIN|INCR_SEL=7`；`ESD_CONTROL |= BIT(9)`；
4. `add_sdhci()` 在读 caps 前调用 `sdhci_m20v_prepare()`；
5. `sdhci_init()` 在 `RESET_ALL` 后重做 `io_init()`；
6. `max_clk=50 MHz`（`SD4CLK 200 MHz / 4`）。

**待办**：
- 卡槽是 4.0 控制器，`sd40_macro` 时 reset 后的 `BCLKSEL/CS_PORT` 已补；
  UHS-II 段（0x19828000）未做，普通 SD 不需要；
- 卡检测/写保护极性（`WP_CD_LED` 的 CD_INV/WP_INV）、供电（`CR_SET2`/`PV_SET5`）未做；
- 需要上机/仿真验证 CR_SET 的 BCLKFREQ 是按 200 MHz 还是按 50 MHz 算
  （U-Boot 用 200/4=50，内核 4.0 路径用 rate/1e6，二者不一致，需实测）。

### Phase 2：UART（已完成到“可编译”）

1. `CONFIG_SYS_USIO_CH 7`、`CONFIG_SYS_USIO 0x0E700070`；
2. `CONFIG_SYS_USIO_BRG 0x6C7`（200 MHz）；
3. 跳过 SC2000 的 EPCR pinmux（`#ifdef CONFIG_MLB01` 分支不定义即可）。

**待办**：确认 ROM 路径是否已 mux UART7；否则要找 M20V pinmux。

### Phase 3：AArch64 化（真正的工作量）
* 工具链缺口（◆ 本轮核查）：本地 `local-tools/armgcc` 只有 `arm-none-eabi` 13.3.1，
  它能编 ARMv7-A/AArch32（已实测），但**不能编 AArch64**；本机也没有 `aarch64-none-elf-gcc`
  或 `aarch64-linux-gnu-gcc`。Phase 3 第一步是装 Arm GNU Toolchain 的 aarch64-none-elf 版。


1. 新 `boot64.S`：
   - 入口偏移 0，设置异常向量；
   - 判断当前 EL（EL3/EL2/EL1），配置 `SCR_EL3`/`HCR_EL2`/`SPSR`/`ELR`；
   - 关 MMU/D-cache，设 SP，清 bss（64 位绝对地址）；
   - 建立 1:1 页表（至少覆盖 DRAM + MMIO + SRAM），开 MMU；
   - 跳到 C。
2. 类型改造：`void *`/`u32`/`unsigned long` 中承担地址的部分改成 `uintptr_t`/`u64`；
   `load_ads_*`、`bread`、ADMA 描述符、DTB 操作都要 64 位。
3. 启动 ABI：`x0 = dtb PA`，`Image` 2 MiB 对齐，MMU/D-cache off。
4. SDHCI：ADMA64 描述符（8 字节 attr + 8 字节 addr），或先禁用 DMA 用 PIO（慢但简单）。
5. UART/VFAT/EXT2/DTB 逻辑可原样保留（只改地址类型）。

### Phase 4：DDR 初始化（最大风险）

- SC2000 配置**没有** DDR init；M20V 的 DDR PHY 训练在 loader1 里（AArch64，1215 个 retention CSR，报告 243/256）。
- 选项：
  a. 把 loader1 的训练代码/表移植进 SD.DAT（工作量大，需精确到 PHY 时序）；
  b. 依赖 Mask ROM 在 SD.DAT 路径前初始化 DRAM（**无证据**；SC2000 的刷写器是自己用 SDRAM.PAR 初始化的）；
  c. 不做独立 SD.DAT，改为“在 loader1 里打桩，DDR 已初始化后再回调 SD 路径”（即方案 A，
     但这就不是“Mask ROM 直接调 SD.DAT”了）。
- 结论：**没有 DDR init，独立 SD.DAT 连 bss 都清不了。**

### Phase 5：ROM 入口/容器/签名

- 确认 ROM 的 SD.DAT 入口：0x08200000？偏移 0 还是 +0x400？AArch64 还是 AArch32？
- 确认容器：raw 还是 `MILBEAUT` + ECDSA-P256？
- 若签名：没有厂商私钥 → **不可部署**；只能走 loader1 打桩/漏洞路径。
- 若 raw：按 8.1 的入口约定做 AArch64 镜像，可能可行。

### Phase 6：验证

- QEMU（见 ⑪）→ 真机只读/第二台机身 → 最后才考虑写。

### 工作量/风险

| 项 | 估计 | 风险 |
|---|---|---|
| AArch32 编译/驱动（已完成） | 1 天 | 低 |
| AArch64 重写 + SDHCI/UART | 1–2 人周 | 中 |
| DDR 训练移植 | 数周–数月 | **高** |
| ROM 入口/签名 | 不可控 | **极高**（无 key 则 0%） |
| 整体“能启动 Linux” | — | 低概率 |

---

## ⑩ 编译验证

### 10.1 工具链与命令

```
local-tools/armgcc\bin\arm-none-eabi-gcc.exe 13.3.1 20240614
python local-work/stubby\build.py configs/config-sc2000-sddat.h
python local-work/stubby\build.py configs/config-sc2000.h
python local-work/stubby\build.py configs/config-sc2006b-a32.h
```

编译选项复刻 `src/Makefile`：`-fPIC -Os -mno-single-pic-base -marm -mthumb -march=armv7ve
-mcpu=cortex-a7 -mfloat-abi=soft -nostdinc -nostdlib`，仅去掉了 GCC 13 已删除的
`-mno-apcs-float`（`error: unrecognized command-line option`）。

### 10.2 结果

| 配置 | 产物 | 大小 | SHA-256 |
|---|---|---:|---|
| `config-sc2000-sddat.h` | `build-sc2000-sddat\stubby-sc2000-sddat.bin` | 18,464 B | `32152C6A1EE37405…` |
| `config-sc2000.h` | `build-sc2000\stubby-sc2000.bin` | 19,128 B | `67C656213D84DC19…` |
| `config-sc2006b-a32.h` | `build-sc2006b-a32\stubby-sc2006b-a32.bin` | 18,448 B | `A08F446FD19F2580…` |

- 三者都通过 `ld`/`objcopy`，`readelf -r` 显示 **无重定位**。
- SC2006B 版本包含 `stubby-sc2006b-a32 build-test` 构建串、`boot/u-boot.bin` 等字符串；
  SDHCI 胶水代码被编入（`sdhci_m20v_*`）。

### 10.3 为什么不能复现 `SD\SD.DAT`

- ◆ `SD\SD.DAT` 是 **NAND 刷写器**（见 8.1），不是 stubby。
- 用 stubby 源码编出来的任何配置都不会等于它；README 也从未说 SD.DAT 是 stubby。
- README 只说“可以把 `stubby.bin` 当 SD.DAT 用”（M8M ROM 刷写模式），
  以及“SD writer 的 SD.DAT + .par + DATA.BIN”是另一套工具。
- 因此“先验证编译产物与 SD\SD.DAT 一致”这个验收点**本身不成立**；
  正确的验收点是：能编出 18–36 KB、入口 0、可加载到 0x08200000 的 PIC 镜像（已达成）。

### 10.4 产物

```
local-work/stubby\
  build.py                      构建驱动（替代 make/sed）
  configs\config-sc2006b-a32.h  新配置
  src\sdhci.c / sdhci.h          M20V 胶水补丁
  src\serial-usio.c              BRG 可配置
  patches\*.diff                 相对原版的 diff
  build-sc2000-sddat\            原版 SC2000 SD 配置产物
  build-sc2000\                  原版 SC2000 多核配置产物
  build-sc2006b-a32\             SC2006B AArch32 编译演示
```

---

## ⑪ QEMU 验证路径

### 11.1 现有模型能做什么

- 本机 `work\emus5m2x\s5m2.c`（以及 `emufinish`/`emuhandshake`/`emumax` 等分支）里：
  ```c
  static const hwaddr base[] = { 0x19820000, 0x19824000 };
  ```
  ⇒ 模型只实现 **卡槽 1/2** 的 SDHCI，IRQ 189/194 接 RTOS GIC；没有 0x19830000。
- 模型只在 `-drive if=sd` 时创建 SDHCI；Linux DTB 的 `mmc0@19830000` 与模型不匹配，
  所以 Linux 侧看不到 mmcblk（报告 170）。
- 模型是 AArch64 机器（s5m2），CPU 默认从 EL3/AArch64 开始；没有“raw AArch32 payload”入口。

### 11.2 三种验证路径

**A. 驱动级单元测试（最快，推荐先做）**

在 `qemu-system-arm -M virt` 或自写的最小机器上，把 `sdhci.c` + `f_sdh30_sdhci.c` 编成
AArch32 bare-metal，配一个合成 SDHCI（标准寄存器 + 0x100–0x2FF 胶水），
用一张 MBR+FAT32 的镜像验证：
- 16-bit RMW 读写是否正确；
- CR_SET/CS_PORT 初始化是否按序；
- CMD0/CMD8/ACMD41/CMD2/CMD3/CMD9/CMD7/CMD17 是否能读到文件。

**B. 在 s5m2 模型上跑 AArch64 版 stubby（Phase 3 后）**

- `-M s5m2`，`-device loader,file=stubby64.bin,addr=0x08200000`，
  `-device loader,addr=0x08200000,cpu-num=0`（或改模型加 `-boot` 入口）；
- 提供 `-drive if=sd,file=card.img,format=raw`；
- 模型已有 0x19820000 SDHCI，需要补 JCTUHS201 胶水寄存器（0x1E0/0x1E4/0x200/0x210/0x220/0x230）
  和 CR_SET 对 caps 的影响；
- 串口用 0xE700070。
- 判据：串口出 build stamp → 打印 “SD p1: VFAT” → 读 `/boot/...` → 跳到 `payload`。

**C. 在 s5m2 模型上跑 AArch32 版（验证 ROM 入口假设）**

- 需要模型支持“CPU 以 AArch32/EL3 或 EL1 进入 0x08200000”；
- 或者在 AArch64 侧加一个 20 行的 shim：设 `SCR_EL3.RW=0`、`SPSR_EL3=EL1h`、
  `ELR_EL3=entry`、`eret`，再跳 AArch32；
- 这同时验证“低地址 alias / 高 DRAM 访问”是否可行。
- 若模型没有 0x4_00000000 DRAM，可在模型里加 memory backend，观察 stubby 在
  `0x4F000000` 清 bss 时是否 fault——这会直接证明 7.2 的结论。

### 11.3 建议顺序

1. 先用 A（1–2 天）验证 SDHCI 驱动逻辑；
2. 再用 C（2–3 天）验证“AArch32 进入 + 地址墙”；
3. 决定是否投入 B/Phase 3–4。

---

## 附录 A：证据索引

| 结论 | 证据 |
|---|---|
| stubby 入口 0、PIC、无重定位 | `src/boot.S`、`src/stubby.lds`、`src/Makefile`、`readelf -r`（◆ 本轮） |
| bss/stack 绝对地址 0x4F000000/0x6F000000 | `lowlevel_init.S`、`stubby.map`（◆） |
| 先 chain-boot `/boot/u-boot.bin` | `load_image.c:104`（◆） |
| ARM32 启动 ABI | `boot-sequence.c:336-353`（◆） |
| stubby 要 MBR | `part_dos.c:11-18,34`、`fat.c:604-660`（◆） |
| SD.DAT 是 NAND 刷写器 | `SD\SD.DAT` 字符串 + 0x3FFE 字面量（◆ 本轮） |
| M20V 三个 SDHCI 地址 | GP2 `milbeaut-m20v.dtsi:641-700`（◆） |
| 卡槽是 0x19820000/0x19824000 | 报告 137/181/207/218、sdd.ko 反汇编（◆/◇） |
| 0x19830000 是 Wi-Fi SDIO | 报告 126/137（◇） |
| SDHCI 只允许 32/8 位访问 | 内核 `sdhci-milbeaut.c:457-527`、U-Boot `milbeaut-sdhci.c:88-137`（◆） |
| JCTUHS201 胶水 | 内核 `sdhci-milbeaut.c:28-77,538-608`（◆） |
| USIO 同 IP | `serial-usio.c`、U-Boot `serial_milbeaut.c`（◆） |
| DRAM 0x4_00000000 | 报告 243、GP2 DTS memory、U-Boot bi_dram（◆） |
| loader1 AArch64/0x08200000 | 报告 262、`bootmon_27_full.bin`（◆） |
| GP2 SD.DAT 签名说法 | 报告 101 §2.2（HYPOXIC 引用，◇） |
| GP1 复用 ES3 SD.DAT | `SD-ES3`/`SD-GP1` 哈希（◆ 本轮） |

## 附录 B：原版关键文件清单

```
src\boot.S              入口/异常向量/多核/栈
src\lowlevel_init.S     CNTFRQ、bss、串口、sp、boot_sequence
src\boot-sequence.c     源选择、分区、挂载、跳转
src\load_image.c        u-boot.bin / kernel / dtb / initramfs / dtb.cfg
src\sdhci.c             标准 SDHCI + SC2000 MLB01 胶水 + ADMA
src\f_sdh30_sdhci.c     读 0xFE 版本 → add_sdhci
src\mmc.c               CMD0/8/41/2/3/9/7/17/18、CSD/SCR
src\fat.c / ext2.c      VFAT/EXT2
src\part_dos.c          MBR 解析
src\dtb.c / dtb-cfg.c   FDT 修改
src\serial-usio.c       USIO UART
src\boot.S              STUBBY_DDR_VARS
```

---

**一句话给决策者：**

> stubby 的“驱动/文件系统”可以复用，且已经编出 18 KB 的 SC2006B 版本；
> 但 S5M2X 的 DRAM 在 32 位地址空间之外、ROM 是 AArch64、GP2 还可能要求签名。
> **在拿到 ROM dump / 确认进入态 / 拿到签名能力之前，不要把“改两个基址”当成可执行方案。**


---

## ⑫ P0：SD.DAT 签名冲突的判定（2026-12-03 18:30 补）

### 12.1 结论

| 平台 | 是否要求签名 SD.DAT | 证据等级 |
|---|---|---|
| SC2000 / GP1 | **不要求**（已实测 raw SD.DAT） | ◆ |
| GoPro GP2（HERO11/12/13） | **要求**（GoPro 自己的 eFuse/Key0 策略） | ◇ 一手外部研究 |
| Panasonic S5M2X（SC2006B） | **大概率不要求**，但未真机证明 | ◇ / ○ |
| 284 B 桩报告 | **不能证明**“上电 SD.DAT 路径不验签” | ○ |

**冲突的解释：不是 ROM 代码自相矛盾，而是“eFuse/客户安全策略”不同。**
GoPro 把 Key0 烧进 OTP，并让 BootROM 校验 EL3 bootstrap；松下 S5M2X 的 loader1
是**明文 AArch64 + 2 KiB 简单头**，没有 GPRO 签名块，却能在零售机上启动。
这强烈说明：**GPRO 那套 Key0 验签在 S5M2X 上没有被启用**（◇）。
但“NAND 路径不验签”不等于“SD.DAT 路径一定不验签”——ROM 可能对可移动介质单独设门，
所以最终判定是 **“大概率不验签，未证实”**。

### 12.2 一手证据（GP2 / GoPro）

本地 `local-research/milbeaut\blog_gp2.txt`（HYPOXIC 的 GP2 研究页原文）：

> "New to the GP2, are signed firmware updates. The bootstrap up to the Linux & RTOS
> operating systems are signed. Interesting to note is the bootstrap (EL3 supervisor
> code) uses a different key than the rest of the firmware. This key, along with the
> signature type, is programmed in OTP e-fuses."

> "The SHA256 hash and signature is validated before programming the various partitions.
> **The bootstrap code is the only code whose signature is verified before running.**"

> "Unfortunately, the **bootROM now requires a signed SD.DAT or USB supplied image to
> run EL3 security level code**. Therefore, a third party recovery tool may not be
> possible if the camera is bricked."

- 这是 **GoPro GP2** 的明确说法（◆ 原文；◇ 对 GoPro 行为的推断）。
- 同一页的签名头格式：`'GPRO'` magic + ECDSA r/s + SHA256 + pubkey + post vector，
  数据从 **0x200** 开始；SHA256 从 0xB4 起算。
- 关键限定词是 **“to run EL3 security level code”**：签名门控针对的是 **EL3 代码**；
  如果 ROM 的 SD 路径把 payload 放在非 EL3（如 AArch32 EL1）执行，理论上可能绕过——
  但 GoPro 的 SD.DAT 就是 EL3 代码，所以对它而言签名是硬门槛。

### 12.3 我们的 S5M2X 反证（本地字节）

◆ `01_loader1.bin`（131,072 B，官方 UPD 解出的 loader1）头 0x00–0x1F：

```
01 00 00 00   version = 1
00 00 20 08   load    = 0x08200000
00 00 20 08   entry   = 0x08200000
00 f8 01 00   size    = 0x0001F800 (129,024)
00 08 00 00   hdr size= 0x00000800 (2,048)
00 00 00 00 ... 其余全 0
```

- 头里**没有** `GPRO` magic、没有 ECDSA r/s、没有 SHA256、没有公钥、没有 0x200 数据偏移。
- payload 从 +0x800 开始，是**明文 AArch64**（第一条 `mov x0, xzr`，报告 262）——
  不是 GPRO 加密/签名载荷。
- ◆ 对 U-Boot（309,248 B）、`program`（46,923,776 B）、`compress_pr`（16,777,216 B）、
  `rtos.bin`（1,726,976 B）逐字节搜 `GPRO`：**全部 0 命中**。
  `program` 里只有一处 `MILBEAUT` 字符串（偏移 17,384,118），是代码/字符串，不是容器头。
- 推论（◇）：如果 S5M2X 的 ROM 强制校验 EL3 bootstrap 的 GPRO 签名，
  这份 loader1 **不可能启动**；它能启动，说明该校验至少没有以 GPRO 形式启用。
  因此 **GPRO Key0 策略在 S5M2X 上大概率是关闭的**。

### 12.4 “284 B 桩”为什么不能否定签名

任务材料里的“284 B 桩”是**在 loader1 内打桩，按键时回调 Mask Boot ROM 的 SD 例程
（0xE190(2)→0xE190(3)）**，不是让 ROM 在上电时自己扫描 SD.DAT。两者的区别：

- 上电 SD 路径：ROM 先决定启动介质，再决定是否验签，然后才加载/跳转；
- loader1 打桩：loader1 已经在 EL3 运行（它自己就没被 GPRO 验签），
  再调用 ROM 的 SD/FAT 子函数。**这绕过了上电时的验签门，不是证明门不存在。**

另外，本地外部研究（S5/MC801 的 `s5_delivery_review`、`BOOT_FLOW.md`）把
“SD.DAT 恢复模式绕过验签”列为**后续待验证的首选路线**，并明确写：
“SD.DAT、Stubby、GoPro/CoreSight 不能直接证明 S5 可进入相同启动或调试路径。
调试可访问性、目标构建与验签配置均未由本包验证。”
⇒ 它本身也没有把“unsigned SD.DAT 能启动”做成实证。

### 12.5 最终判定与验证路径

1. **GoPro GP2：必须签名**（◇，HYPOXIC 原文）。未签名自制 SD.DAT 不会被执行。
2. **SC2000/GP1：不需要**（◆，stubby 源码 + stock SD.DAT raw）。
3. **S5M2X：大概率不需要**（◇，loader1 无 GPRO 头 + 明文 EL3 启动）；
   但 **未真机证明**（○）。
4. 要把它从 ◇ 变成 ◆，最小实验是：
   - 第二台机身；
   - SD 卡 MBR+FAT，根目录放一个**只打印 UART、不写 flash** 的 raw SD.DAT
     （AArch64 或 AArch32 均可，先验证 ROM 是否跳到 0x08200000）；
   - 上电看 UART。若出字 → ROM 接受 unsigned raw；若完全无输出 → 要么验签，
     要么入口/执行态不对，再分。
5. 如果 S5M2X 真的验签：没有厂商私钥 → **独立 SD.DAT 路线不可部署**，
   只能回到 loader1 打桩/漏洞路径。

> 一句话：**签名冲突的答案不是“谁对谁错”，而是“GoPro 烧了 Key0、松下大概率没烧”。**
> 在 S5M2X 上做独立 SD.DAT 之前，必须先用第二台机身做一次“raw 镜像是否被执行”的实验。

---

## ⑬ P1：QEMU SDHCI 驱动级验证（2026-12-03 18:30 补）

### 13.1 环境

- 209：`~/s5m2-emulator`，commit `eeb9469`；QEMU 9.2.4，机器 `-M s5m2`。
- 模型：`emulator/qemu/s5m2.c`，SDHCI `base[]={0x19820000,0x19824000}`，
  但**只映射 0x19820000–0x198200FF（标准 SDHCI 寄存器）**，
  外加 `0x19820200` 的 `sd1-mode` 32 位寄存器；
  **0x19820100–0x198201FF 的 JCTUHS201 胶水没有被建模**。
- 测试程序：AArch64 bare-metal（`work/stubby/sdtest.c` + `start.S`），
  加载到 `0x403880000`，UART7 `0xE700070` 输出；
  卡镜像：`work/stubby/mkfat32.py` 生成的 64 MiB MBR+FAT32（分区 LBA 2048、type 0x0C）。
- 运行命令：

```
qemu-system-aarch64 -M s5m2 -m 256M -nographic -monitor none -serial none \
  -device loader,file=sdtest.bin,addr=0x403880000,force-raw=on \
  -device loader,addr=0x403880000,cpu-num=0 \
  -drive if=sd,index=0,file=card.img,format=raw
```

### 13.2 实测结果（◆ QEMU）

| 项 | 读到/结果 | 说明 |
|---|---|---|
| `HOST_VERSION` 0xFE | **0x00002402** | spec=2（SDHCI 3.0），vendor=0x24 |
| `CAPABILITIES` 0x40 | **0x057834B4** | 含 3.3V/HS/4-bit/ADMA2 等 |
| `CAPABILITIES_1` 0x44 | 0x00000000 | 模型未实现 |
| `PRESENT_STATE` 0x24 | **0x01FF0000** | 卡在位/稳定 |
| `CLOCK_CONTROL` 0x2C | **0x7F03 → 0x7F07** | INT_EN+STABLE → +CARD_EN |
| CMD0 | OK | — |
| CMD8 | **OK，resp=0x000001AA** | SD v2 |
| ACMD41 | **OK，OCR=0x80FFFF00** | busy/ready 位按 QEMU 语义 |
| CMD2 | OK，CID0=0xBEEF0062 | QEMU 假 CID |
| CMD3 | OK，RCA=0x3E02 | — |
| CMD9 | OK，CSD0=0xFF926000 | — |
| CMD7 / CMD16 | OK | — |
| CMD17（LBA0，512 B，PIO） | **OK** | 读到 MBR：`fa 33 c0 …` |
| MBR 签名 | **55AA YES** | — |
| 分区 0 | **type=0x0C，LBA=2048** | FAT32 LBA |

⇒ **SDHCI 的标准寄存器层、命令协议、单块 PIO 读在 0x19820000 上是通的。**

### 13.3 本次验证**没有**覆盖的东西（重要）

1. **JCTUHS201 胶水（0x100–0x2FF）**：QEMU 只映射 0x100 字节，`0x100–0x1FF` 未建模。
   `CR_SET/CDR_SET/SOFT_RESET/BCLKSEL/CS_PORT/AHB_CONFIG/ESD_CONTROL` 的写入在模型上
   会落到未分配区域；本次测试没有访问它们。
2. **32-bit-only 访问限制**：QEMU 的 generic-sdhci 接受 16-bit 写；真实 M20V 只允许
   32-bit/8-bit，且 TRANSFER_MODE+COMMAND 需要一次 32-bit 写。测试为了适配 QEMU
   用了 16-bit 写；stubby 的 `sdhci_m20v_writew()` 才是真实硬件需要的实现。
3. **4.0/UHS-II 控制器**：QEMU 用 `sd-spec-version=3` 的 generic-sdhci，没有 UHS-II 段；
   卡槽 0x19820000 在真实硬件上是 4.0 控制器，但普通 SD 只用其 `uhs1` 窗口。
4. **FAT32 根目录**：MBR 读取已通；FAT 引导扇区/根目录遍历本轮未跑完（UART 输出节流导致超时），建议在真实驱动上补测
   （QEMU 的 PIO FIFO 在连续读时行为与真实控制器不同）。

### 13.4 结论

- **寄存器层兼容性：◆ 已由 QEMU 证明**（HOST_VERSION/CAPS/CLOCK/CMD0-17/MBR；FAT 根目录未跑完）。
- **胶水层兼容性：○ 未证明**（QEMU 未建模 JCTUHS201）。
- **32-bit RMW：◆ 代码已实现，但只在模型上以 16-bit 等价路径验证**；
  真实硬件需要上机/更真实的模型。
- 下一步最有价值的是：给 QEMU 的 `s5m2.c` 加 0x100–0x2FF 胶水寄存器 +
  32-bit-only 访问限制，然后把 stubby 的 `sdhci.c` 原样编进去跑；
  这比继续在 generic-sdhci 上调 PIO 更能暴露真实问题。
