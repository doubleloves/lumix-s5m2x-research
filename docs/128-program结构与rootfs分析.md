# 128 — S5M2X `program` 结构与 rootfs 分析

> 日期：2026-12-01
> 范围：纯离线（Windows + Debian 13 工具机 192.168.5.209），不接触相机、不写 flash
> 输入：`analysis/comps\05_program.bin`（V2.7，46,923,776 B，SHA-256 `965f7129233513fbc3f9086c0cb6c70c86826e98c8ff455000dc7682957d46da`）
> 关联：[127 AES 密钥收编与组件重建](127-AES密钥收编与组件重建.md)、125 相机拒绝挂载根因分析（未公开）、88 S5-camcgi 处理栈逆向（未公开）、53 网络服务面与 BLE（未公开）、108 DIRECT_IO 后门（未公开）、112 DIRECT_IO 触发 PoC（未公开）
> 产物：`work/program_decomp\`（子镜像、两份 rootfs、清单、反汇编、关键文件副本）

---

## ① 一句话结论

**`program` 是一个“512 B 表头 + 8 个子镜像”的裸 NAND 分区镜像：RTOS（T-Kernel 1.00.01）、U-Boot 2019.07、Linux 4.19.124 Image（gzip）、DTB、两份 squashfs 4.0 LZO rootfs、一个未识别的寄存器表 image7；内部没有任何签名/校验，只有外层 UPD 的 SHA-256 + ECDSA。**
两份 rootfs 共 **1,533 个 inode / 712 个普通文件 / 540 个符号链接**，全部 root:root、**无 SUID/SGID**；用户态是“Debian/Yocto arm64 + Panasonic `/usr/pvc` 私有件”的组合。
最值得注意的三点：
1. **`dfs` 不是相机挂载外部 SSD 的“扇区服务器”**。它是给 `ua`（USB gadget mass-storage）用的**块设备扇区服务**（DFSLib 命令 `0x53/0x54/0x55/0x56/0x57`），同时负责 USB-SSD 的识别/格式化；相机自己的挂载是 `psm → libnfs → mount(2) → 内核 exfat`。
2. **`dfs` 里确实有 44 字节 DIRECT_IO 魔数的“官方实现”**：`SDM_NVM_Read_Write` 把 `@@@@%016lx####%016lx$$$$` 写到已打开的块设备偏移上。这证明该魔数是**松下自己的服务/工厂协议**，不是我们发明的漏洞利用格式；`dfs` 自身因此具备物理内存读写原语（是否通过 DFSLib/NWA 暴露给其他进程，见 ⑥ 的未决点）。
3. **当前 DTB 下 `/dev/ttyUSI1` 很可能不存在**：`finit` 的 UART root shell + `finit_module` 模块加载器是一条**潜伏**调试通道，不是默认打开的远程后门；`/etc/shadow` 的 root 空密码也因 PAM `common-auth` 缺失而没有可直接利用的 login 路径。仍需上机确认 U-Boot 是否对 DTB 做 fixup。

**对 125 的结论不构成翻案**：125 已用控制变量证明，相机把 LBA 35,840 前 44 B 换成 DIRECT_IO 魔数后，正好覆盖 exFAT 根目录的 `0x81` 分配位图项，`load_alloc_bitmap()` 返回 `FFS_FORMATERR`，所以 UI 要求格式化。`dfs` 只解释了这个魔数“从哪来”，不改变挂载失败的字节级根因。

---

## ② `program` 的完整内部结构

### 2.1 头部格式（0x000–0x1FF）

`program` 前 512 B 是一个**极简子镜像表**，不是 UPD/FIT/U-Boot 头：

```
00000000  00 60 92 0f 04 00 00 00  00 60 92 0f 04 00 00 00   .`.......`......
00000010  01 00 00 00  2d 0d 00 00  ff 05 00 00  2f 07 00 00   ....-......./...
00000020  00 00 70 03 04 00 00 00  00 00 00 00 00 00 00 00   ..p.............
...
000000E0  00 00 00 00 00 00 00 00  00 00 00 00 00 00 00 00   (entry #7)
00000100  00 00 ...（全 0，到 0x1FF）
00000200  第一个子镜像（RTOS）开始
```

每个表项 **32 B，小端**：

```c
struct program_image_entry {
    uint64_t load_addr;      // +0x00  加载物理地址
    uint64_t entry;          // +0x08  入口（只有 RTOS 非 0）
    uint32_t start_sector;   // +0x10  文件内起始扇区（512 B）
    uint32_t sector_count;   // +0x14  扇区数
    uint32_t alt_start;      // +0x18  对 #2–#7 等于 start_sector
    uint32_t alt_count;      // +0x1C  对 #2–#7 等于 sector_count
};
```

**没有**：magic、version、entry_count、checksum、signature、压缩标志、名字。表项数只能靠“全 0 表项”终止；本镜像用了 8 项，第 9 项（0x100）起全 0。

> `alt_start/alt_count` 是唯一没有完全定性的字段：#2–#7 与 `start/count` 逐字节相同；只有 #0（RTOS）不同（V2.7 `1535/1839`，V2.6 `1559/1836`）。它更像“同一镜像的第二段描述符/分段点”，而不是备份副本——因为 `alt_start` 落在 #0 自己的范围内。loader1 的具体用法尚未反汇编确认，本报告按“第二段/保留字段”标注，不据此下结论。

### 2.2 8 个子镜像（V2.7）

| # | 名字（推断） | 偏移 | 大小 (B) | 扇区 | load | entry | 识别依据 |
|---:|---|---:|---:|---:|---|---|---|
| 0 | **rtos** | `0x00000200` | 1,726,976 | 3,373 | `0x40F926000` | `0x40F926000` | 裸 ARM64；字符串 `SMP T-Kernel Version 1.00.01` |
| 1 | **linux_entry** | `0x001A5C00` | **0** | 0 | `0x403700000` | `0x0` | 空占位；load 恰为 DTB memory 节点基址 |
| 2 | **uboot** | `0x001A5C00` | 309,248 | 604 | `0x400180000` | `0x0` | `U-Boot 2019.07-svn284200`；+0x4AC00 内嵌 FDT |
| 3 | **kernel** | `0x001F1400` | 5,625,856 | 10,988 | `0x400200000` | `0x0` | gzip，解压后 13,834,248 B arm64 `Image` |
| 4 | **devicetree** | `0x0074EC00` | 26,624 | 52 | `0x401290000` | `0x0` | FDT magic `d00dfeed`，totalsize `0x6718` |
| 5 | **rootfs_slram0** | `0x00755400` | 3,497,984 | 6,832 | `0x4012A0000` | `0x0` | squashfs 4.0 `hsqs`，LZO |
| 6 | **rootfs_slram1** | `0x00AAB400` | 19,226,624 | 37,552 | `0x4016A0000` | `0x0` | squashfs 4.0 `hsqs`，LZO |
| 7 | **image7** | `0x01D01400` | 303,104 | 592 | `0x0` | `0x0` | 无 magic；u32 地址/值表 |

（完整机器可读表：`work\program_decomp\artifacts\tables\program_table.csv`）

### 2.3 对齐、填充与尾部

逐项验证，**8 个子镜像首尾相接、无任何间隙**：

```
#0 0x200      .. 0x1A5C00
#1 空，起点=终点 0x1A5C00
#2 0x1A5C00   .. 0x1F1400
#3 0x1F1400   .. 0x74EC00
#4 0x74EC00   .. 0x755400
#5 0x755400   .. 0xAAB400
#6 0xAAB400   .. 0x1D01400
#7 0x1D01400  .. 0x1D4B400
```

- 全部按 **512 B 扇区**对齐；
- 镜像之间 **0 字节 gap**；
- 最后镜像结束 `0x1D4B400`，文件实际大小 `0x2CC0000`，尾部 **16,206,848 B（0xF74C00）全 `0xFF`**，即 NAND 擦除态填充。`program` 的逻辑内容只到 30,721,024 B，后面是分区剩余空间。
- 头部第二半 `0x100–0x1FF` 也是全 0，没有第二份表/备份表。

### 2.4 签名与校验

| 层级 | 有无校验 | 证据 |
|---|---|---|
| `program` 文件头/表 | **无** | 无 magic/CRC/hash 字段；0x100–0x1FF 全 0 |
| 每个子镜像 | **无** | 只有 load/entry/偏移/长度；U-Boot 头里的 `0x51208` 与 CRC32/adler32/累加和均不匹配 |
| UPD TOC | **有** | 每个组件记录明文 SHA-256；V2.7 58/58 通过（127） |
| UPD 外层 | **有** | ECDSA P-256；正常更新路径仍被它拦住（127 §5.2） |

结论：**`program` 内部没有可被 loader 验证的完整性字段**。启动侧不校验、升级侧才校验；这和 127 §5.2 的“stage1→stage2 无 hash/签名”一致。

### 2.5 版本对比（V2.1 / V2.6 / V2.7）

| 项 | V2.1 | V2.6 | V2.7 |
|---|---:|---:|---:|
| `program` 大小 | 97,517,568 | 46,923,776 | 46,923,776 |
| #0 RTOS 大小 | **62,297,088** | 1,737,728 | 1,726,976 |
| #5 slram0 | 3,481,600 | 3,485,696 | 3,497,984 |
| #6 slram1 | 19,193,856 | 19,226,624 | 19,226,624 |
| #7 image7 | 303,104 | 303,104 | 303,104 |
| #7 SHA-256 | `3a589041…` | `3a589041…` | `3a589041…` |

- V2.1 的 #0 之所以 62 MB，是因为应用（后来的 `compress_pr`）还在 RTOS 镜像里；V2.6 起拆成独立 `compress_pr`，RTOS 缩回 1.7 MB。这与 127 §4.2 的结论一致。
- #7 image7 三版本**逐字节相同**，是版本无关的静态表。

---

## ③ 每个子镜像的解出结果

### 3.1 #0 RTOS：SMP T-Kernel 1.00.01

| 项 | 值 |
|---|---|
| 偏移 / 大小 | `0x200` / 1,726,976 B |
| SHA-256 | `d5560d157761dd322b341dc41fae26e665b4c1d46fe3f81077273eb2f5d843d7` |
| 格式 | 裸 ARM64 代码，无容器头；首指令 `mrs x0, CurrentEL`（`a0 00 38 d5`） |
| load / entry | `0x40F926000` / `0x40F926000` |
| 版本字符串 | `SMP T-Kernel Version 1.00.01`（文件偏移 `0xB0F49`） |
| SDK / 构建 | `V03L00 2021/3/10`（`0xAD308`）；`Feb 10 2026`（`0xAD348`） |

**识别方法**：无 magic；按 ARM64 反汇编 + 字符串“SMP T-Kernel Version 1.00.01”确认是 TRON T-Kernel，不是 ThreadX。T-Kernel 是双核/多核 RTOS，S5M2X 的实时控制（USB、存储、传感器时序）跑在这里。

产物：`work\program_decomp\sub\00_rtos.bin`（1,726,976 B）。

### 3.2 #1 linux_entry：空占位

| 项 | 值 |
|---|---|
| 偏移 / 大小 | `0x1A5C00` / **0 B** |
| load | `0x403700000` |
| SHA-256 | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855`（空串） |

`0x403700000` 正好是 DTB `memory@4,03700000` 的基址（见 3.4）。因此 #1 很可能是“Linux 入口/第二 DRAM 区”的保留项，当前为空；loader1 不应把它当真实镜像 DMA。

### 3.3 #2 U-Boot 2019.07

| 项 | 值 |
|---|---|
| 偏移 / 大小 | `0x1A5C00` / 309,248 B |
| SHA-256 | `db60b0cc65e40d79e3926f10e3e892356395029b20baf74f0f6d2be438a66c30` |
| load | `0x400180000` |
| 版本 | `U-Boot 2019.07-svn284200 (Jan 22 2026 - 11:41:49 +0900)` |
| 编译器 | `aarch64-linux-gnu-gcc (Linaro GCC 7.5-2019.12) 7.5.0` |

**头部（0x00–0x2F，非标准 U-Boot image header）**：

```
+0x00: 0a 00 00 14   b   #0x28
+0x04: 1f 20 03 d5   nop
+0x08: 00 00 18 00 04 00 00 00   u64 0x400180000   (load)
+0x10: 00 ac 04 00 00 00 00 00   u64 0x4AC00       (size)
+0x18: 00 ac 04 00 00 00 00 00   u64 0x4AC00       (size, duplicate)
+0x20: 08 12 05 00 00 00 00 00   u64 0x51208       (未识别字段)
+0x28: 42 00 00 14   b   #0x130
+0x2C: a0 3e 00 10   adr x0, #0x800
+0x30: d5 38 42 41   mrs x1, CurrentEL
```

- 0x30–0x4ABFF 是 U-Boot 代码；
- 0x4AC00 起是**内嵌 FDT**（`d00dfeed`，totalsize `0xA97`），是 U-Boot 自己的控制 FDT（compatible `socionext,pvc04v-MC8223X-1ST-ref` / `socionext,milbeaut-sc2006b`）；
- 0x4B695 之后到 0x4B7FF 为 0；组件总长 0x4B800。
- `0x51208` 与本组件的 CRC32/adler32/累加和均不匹配，暂标“未识别字段”，不影响加载。

产物：`sub\02_uboot.bin`（309,248 B）、`sub\uboot_embedded.dtb`（2,711 B）。

### 3.4 #3 kernel：Linux 4.19.124（gzip → arm64 Image）

| 项 | 值 |
|---|---|
| 偏移 / 大小 | `0x1F1400` / 5,625,856 B（gzip） |
| gzip SHA-256 | `d3bba1ce60b6fed1c6b3a2a0641804ff2d91e2fc0b3f0549a7afaf932f459d0d` |
| 解压后 | 13,834,248 B，SHA-256 `671b7dcf63fb1f462ad7be6c618c83978ad1541b6ba09be7be550dd51c7d7f52` |
| 格式 | gzip，原文件名 `Image`；arm64 Image magic `ARMd` |
| Image header | `text_offset=0x80000`，`image_size=0xDD5000`，`flags=0xA`，`res5=0` |
| Linux 版本 | `Linux version 4.19.124 (v10.tange.yuki@v10linux005) (gcc version 7.5.0 (Linaro GCC 7.5-2019.12)) #1 SMP Thu Jan 22 11:40:11 JST 2026` |
| 内核配置 | `IKCFG_ST` 在 Image 偏移 `0x6FA008`；解出 111,532 B 的 `.config`（`sub\kernel.config`） |

产物：`sub\03_kernel.bin`（gzip）、`sub\03_kernel.uncompressed.bin`（Image）、`sub\kernel.config`。

### 3.5 #4 devicetree：FDT v17

| 项 | 值 |
|---|---|
| 偏移 / 大小 | `0x74EC00` / 26,624 B |
| SHA-256 | `d7d5db723a62833f3335158bde8651d579be50b54cd7ba3604a549d909803410` |
| FDT | magic `d00dfeed`，totalsize `0x6718`，version 17，last_comp 16 |
| model | `Socionext pvc04v MC8223X` |
| compatible | `socionext,pvc04v-MC8223X-2ND`, `socionext,sc2006` |

**关键 `chosen`（`devicetree.dts:1134-1136`）**：

```
bootargs = "rdinit=/sbin/finit root=/dev/mtdblock0 \
            slram=slram0,0x4012A0000,+0x00400000,slram1,0x4016A0000,+0x02060000 \
            rootwait nr_cpu=1 nokaslr loglevel=0 console=null";
stdout-path = "serial1:115200n8";
```

这一行把整个 rootfs 布局解释清楚了：
- `slram0` = `0x4012A0000` 起 **4 MiB** → `/dev/mtdblock0` → 根 `/`；
- `slram1` = `0x4016A0000` 起 **0x2060000 = 32.375 MiB** → `/dev/mtdblock1` → `/mnt/rfs2`；
- `rootwait nr_cpu=1 nokaslr loglevel=0 console=null`：单核、无 KASLR、内核日志关闭、无串口 console。

**UART 细节（重要）**：
- `serial0 = /soc/usio_uart@e700010`（`status="okay"`，`index=<0>`）→ Linux 只注册 `ttyUSI0`；
- `serial1 = /soc/usio_uart@e700070`（`status="disabled"`，且没有 `index` 属性）→ **不会**注册 `ttyUSI1`；
- 驱动 `drivers/tty/serial/milbeaut_usio.c` 在 probe 时必须读 `index`，否则报 `Missing index`；只有 e700010 有 `index=0`。
- U-Boot 的内嵌 FDT 虽然把 e700070 设为 `okay`，但 compatible 是 `socionext,milbeaut-uart`（U-Boot 自己的控制 FDT），Linux 树里没有匹配该 compatible 的驱动。

⇒ **按 #4 内核 DTB，`/dev/ttyUSI1` 不应存在**。这直接影响 ④/⑤ 中对 `finit` 调试通道的定性（潜伏，不是默认激活）。

产物：`sub\04_devicetree.bin`、`sub\devicetree.dts`、`sub\uboot_embedded.dts`。

### 3.6 #5/#6 rootfs：两个 squashfs 4.0

| 项 | slram0（`/`） | slram1（`/mnt/rfs2`） |
|---|---|---|
| 偏移 | `0x755400` | `0xAAB400` |
| 大小 | 3,497,984 B | 19,226,624 B |
| SHA-256 | `e4823a3eabd0862383a83e3ecfbd95873a42b1a0a78b7c203e3c0d21376fd55b` | `9ef31ad1b3b27b0bbb03ba0757b039ecf03b13f124dfb02a0af32fd112fae2e9` |
| squashfs | 4.0，LZO（id=3） | 4.0，LZO（id=3） |
| 块大小 | 128 KiB（block_log 17） | 128 KiB（block_log 17） |
| inode / fragment / id | 985 / 28 / 4 | 548 / 93 / 2 |
| flags | `0xC1`（uncompressed inodes + duplicates + exportable） | 同左 |
| bytes_used | 3,494,565 | 19,226,570 |
| 创建时间（UTC） | 2026-01-22 02:49:38 | 2026-01-22 02:49:46 |

**识别/解包方法**：
- 起始 4 B = `hsqs`（`0x73717368`），标准 squashfs 4.0 超级块；
- 系统自带的 squashfs-tools 不识别这个 LZO 变体时，用 Debian 13 的 `squashfs-tools 4.6.1`（`unsquashfs`）可正常解开；
- 两份镜像都按 4 KiB 对齐：`bytes_used` 后分别补 3,419 / 54 B。
- 解包产物：`work\program_decomp\root0\`（/）、`work\program_decomp\rootfs_rfs2\`（/mnt/rfs2）。

> 注：超级块 `root_inode` 字段是 `0x80081985` / `0x40040924`，不是常见的 `0x20/0x40` 形式；`unsquashfs 4.6.1` 仍能正确解出整棵树。该字段的具体编码（是否为松下工具的自定义值）未进一步定论，不影响文件级分析。

### 3.7 #7 image7：寄存器地址/值表（未识别目标）

| 项 | 值 |
|---|---|
| 偏移 / 大小 | `0x1D01400` / 303,104 B |
| SHA-256 | `3a589041a7fab3843480b431bcd568aa1851416a8ca6b20204a0aa70e4fe858d` |
| 格式 | 无已知 magic；熵 4.3–5.0；`0x0–0xFFFF` 与 `0x10000` 之后结构不同，后者可按 **8 B 条目（u32 addr, u32 value）** 解读 |
| 统计 | 29,695 个 8 B 条目中 **26,280 个“地址”落在 `0x40000–0x7FFFF`**；典型：`0x00051F39=0x140`、`0x00051F3A=0x9000`、`0x00051F3B=0x7D0F` |
| 版本 | V2.1/V2.6/V2.7 均逐字节相同 |
| load | `0x0`（loader 不应搬运） |

**判断**：它不是可执行镜像，也不是压缩流/文件系统，而是一张**寄存器初始化/校准表**（地址集中在 `0x0005xxxx` 附近）。目标外设（DDR PHY / ISP / DSP？）没有在本次中定论；需把它与 DTB/U-Boot 里的寄存器基址做交叉匹配。`load=0` 说明它可能是给 loader/RTOS 特殊消费的数据，或已被废弃的静态表。

产物：`sub\07_image7.bin`。

---

## ④ rootfs 的完整分析

### 4.1 两级的实际布局

```
NAND / program 子镜像              DRAM（由 loader1 DMA）           Linux 视角
─────────────────────────────────────────────────────────────────────────────
#5 rootfs_slram0 (squashfs)  →  0x4012A0000, 4 MiB      →  /dev/mtdblock0  →  /
#6 rootfs_slram1 (squashfs)  →  0x4016A0000, 32.375 MiB →  /dev/mtdblock1  →  /mnt/rfs2
```

- 内核命令行 `root=/dev/mtdblock0` + `slram=...`，所以 `/` 就是 slram0 的 squashfs；
- `/etc/init.d/netstart`（由 nwa 调用）执行：
  ```sh
  mkdir /mnt/rfs2
  mount -t squashfs -n -r /dev/mtdblock1 /mnt/rfs2
  ```
- root0 里大量符号链接指向 `/mnt/rfs2/...`，把“小根盘 + 大用户盘”拼成一个完整 userland：
  - root0：`/bin/bash`、内核模块、`/etc`、`/sbin/finit`、`/usr/pvc/bin/dfs`、`/usr/pvc/bin/nwa`、`/etc/www/cam.fcgi`；
  - root1：`psm`、`ptpip`、`rtsp`、`usbd`、`ua`、`link`、`dlna`、`hostapd`、`wpa_supplicant`、`lighttpd`、大部分 `.so`、Wi-Fi/BT 固件与模块。

### 4.2 规模统计

| 项 | root0（`/`） | root1（`/mnt/rfs2`） | 合计 |
|---|---:|---:|---:|
| squashfs inode | 985 | 548 | 1,533 |
| 目录 | 88 | 74 | 162 |
| 普通文件 | 238 | 474 | 712 |
| 符号链接 | 540 | 0 | 540 |
| 普通文件字节 | 7,698,157 | 47,039,091 | 54,737,248 |
| 设备节点 / FIFO / socket | 0 / 0 / 0 | 0 / 0 / 0 | 0 |
| SUID / SGID | 0 | 0 | **0** |
| 所有者 | 全部 root:root | 全部 root:root | — |
| world-writable 普通文件 | 0 | 0 | 0 |

> 540 个符号链接几乎都在 root0，主要是 `/bin/*`、`/sbin/*`、`/usr/lib/*` 指向 `/mnt/rfs2` 的同名文件。这是“小根盘只放启动必需件、大用户盘放 /mnt/rfs2”的典型做法。

### 4.3 目录树（标注版）

```
/  (slram0, squashfs 4.0 LZO, 3.33 MiB, 985 inodes)
├── bin/             bash 721KB；busybox.nosuid → /mnt/rfs2；coreutils/grep/...
├── dev/             空目录（devtmpfs 挂载点）
├── etc/
│   ├── init.d/      rcS、rc.local、S02-mount、S03-modules、S10-ifup、
│   │                netstart、mediastart、usbdevstart、usbgadget、
│   │                lighttpd、make_cert_root、make_cert_server、...
│   ├── passwd       20 个用户；root:x:0:0:root:/home/root:/bin/sh
│   ├── shadow       root 密码字段为空（`root::20445:...`）
│   ├── group        44 组
│   ├── inittab      只有 `fini::sysinit:/sbin/finit`
│   ├── fstab        tmpfs /tmp、devpts、/dev/shm、/dev/bus、/run
│   ├── hostapd.conf 1885 行；`interface=uap0`、`ssid=AP_SC2006`、`hw_mode=g`、
│   │                `channel=1`、`auth_algs=3`，未配置 WPA/WPA2
│   ├── wpa_supplicant.conf  `key_mgmt=NONE`（模板；运行时由 EEPROM 覆盖）
│   ├── lighttpd.conf        80/tcp，docroot `/etc/www/`，`/cam.cgi` FastCGI
│   ├── lighttpd_ssl.conf    443/tcp，`/tmp/server.pem`，TLS1.2+
│   ├── lighttpd_json_ssl.conf 443/tcp，`/auth`、`/media/*` 等 JSON 端点
│   ├── www/cam.fcgi         18,640 B，FastCGI → PSM
│   ├── menuxml/MC8223X_allmenu.xml  455 KB，UI 菜单/多语言
│   ├── pam.d/       login、other、su；缺 common-auth/common-account 等
│   └── ssl/         openssl.cnf；私钥目录为空/运行时生成
├── lib/
│   ├── glibc 2.27（libc/ld/libpthread/libm/...）
│   ├── libpam、libkmod、libmount、libblkid、libudev
│   ├── modules/4.19.124/extra/
│   │   ├── sdd.ko            459,896 B  SD 卡底层驱动（SD1/SD2）
│   │   ├── pvc_dfs_lock.ko     5,000 B  DFS 与 sdd 的互斥锁
│   │   ├── nvmd.ko           137,048 B
│   │   ├── usb_mem.ko          7,328 B  FunctionFS 内存
│   │   ├── iefwcpuiccdrv.ko / iefwcpuicsmdrv.ko
│   │   └── pvc_eepromdrv.ko / pvc_pci_power.ko
│   └── modules/4.19.124/kernel/crypto/echainiv.ko
├── sbin/            finit（10,408 B 自定义 init）、init.sysvinit、agetty
├── usr/
│   ├── pvc/bin/     dfs（481,832 B）、nwa（18,912 B）
│   ├── pvc/lib/     libpvc.so、libnetutil.so、libpvc_eeprom.so、libiefwcpu.so
│   ├── pvc/etc/     tmpfs 挂载点（运行时）
│   └── bin/ usr/sbin/ 大量指向 /mnt/rfs2 的符号链接
├── www/pages/index.html   `<h1>It works!</h1>`
└── mnt/rfs2/        slram1 的挂载点（netstart 挂载）
```

```
/mnt/rfs2  (slram1, squashfs 4.0 LZO, 18.34 MiB, 548 inodes)
├── bin/             busybox.nosuid 562KB、busybox.suid 52KB、tar、coreutils
├── lib/
│   ├── glibc 2.27、libusb、libsysfs、libncurses、libfdisk
│   ├── firmware/    ar3k（BT）、bdwlan30/otp30/qwlan30/utf30（QCA Wi-Fi）
│   │                wlan_org/regulatory.db、qcom_cfg.ini_ACS_*
│   └── modules/4.19.124/
│       ├── extra/   wlan.ko 7.2MB、xhdmac_drv_linux.ko、pvc_pci_power_wifi.ko、
│       │            iefw_cpu_gctestdrv.ko
│       └── kernel/  usb（dwc3/gadget/host/mon/serial）、mmc、net（mac80211/
│                    cfg80211/nfs/l2tp）、fs（nfs/lockd）、crypto、video、
│                    drivers/pvc/buffer/scullp、drivers/char/uha
├── sbin/            dhclient、ifconfig、iwconfig、fdisk、route、mount.fuse
├── usr/pvc/bin/     psm 692KB、ptpip 43KB、usbd 44KB、ua 39KB、ua_p2 62KB、
│                    uha、link、rtsp、rtp、rtmp、dlna、nws、picm、lvdp、
│                    hostapd、hostapd_cli、wpa_supplicant、wpa_cli、bt*、
│                    frameio、myftm、devmem2/devmem3、CpuTest、...
├── usr/pvc/lib/     libDFSLib.so、libnfs.so、libpcurl.so、libparson.so、
│                    libipsearch.so、librtmp.so
├── usr/lib/         libcrypto/ssl 1.0.2、libcurl、libfcgi、libxml2、libpcre、
│                    lighttpd/mod_*.so、xtables
├── usr/sbin/        lighttpd、dhcpd、iw、usbmuxd、mtd-utils、ubi-utils、
│                    i2c-tools、flash_*、rngd、setpci
└── usr/bin/         openssl、strace、curl、iperf、usbutils、libimobiledevice、
                     bzip2、less、od/head 等
```

完整逐条清单：
- `artifacts\tables\rootfs_tree_root0.txt`（866 行，含权限/大小/链接）
- `artifacts\tables\rootfs_tree_root1.txt`（548 行）
- `artifacts\tables\rootfs_manifest_root0.csv` / `rootfs_manifest_root1.csv`（含 SHA-256）

### 4.3.1 内核模块与 `/proc`

- root0：**9 个常规 `.ko`**（`extra/` 8 个：`sdd.ko`、`pvc_dfs_lock.ko`、`nvmd.ko`、`usb_mem.ko`、`iefwcpuiccdrv.ko`、`iefwcpuicsmdrv.ko`、`pvc_eepromdrv.ko`、`pvc_pci_power.ko`；外加 `kernel/crypto/echainiv.ko`），另有 7 个指向 `/mnt/rfs2` 的 `.ko` 符号链接。
- root1：**63 个常规 `.ko`**，主要是：
  - USB：`dwc3.ko`、`dwc3-milbeaut.ko`、`xhci-plat-hcd.ko`、`libcomposite.ko`、`usb_f_mass_storage.ko`、`usb_f_fs.ko`、`usb_f_mtp.ko`、`usb_f_acm.ko`、`u_serial.ko`、`g_pvc_mass_storage.ko`、`g_pvc_mass_storage_p2.ko`、`usbmon.ko`、`usbserial.ko`；
  - 存储：`sdhci-milbeaut.ko`、`scullp.ko`、`uhadev.ko`、`milbeaut_hdmac.ko`、`milbeaut-xdmac.ko`；
  - 网络：`wlan.ko`（7.2 MB）、`cfg80211.ko`、`mac80211.ko`、`nfs.ko`、`lockd.ko`、`sunrpc.ko`、`l2tp_*.ko`、`rndis_host.ko`、`ipheth.ko`；
  - 其他：`vivid.ko`、`v4l2-tpg.ko`、`videobuf2-dma-contig.ko`、`gcm.ko`、`ghash-generic.ko`、`gf128mul.ko`、`cfb*.ko`、`font.ko`。
- `/proc` 使用：启动脚本/二进制里出现 `/proc/mounts`、`/proc/modules`、`/proc/filesystems`、`/proc/config.gz`（`CONFIG_IKCONFIG_PROC=y`）；`ps`/`lsmod`/`mount`/`ifconfig` 等 busybox/coreutils 工具都依赖 `/proc`。没有发现 `/proc/kcore`（`CONFIG_PROC_KCORE` 未设）。

### 4.4 关键程序

| 程序 | 大小 | 架构/链接 | 作用（证据） |
|---|---:|---|---|
| `finit`（root0） | 10,408 | ARM64 ET_EXEC，glibc | 自定义 init：挂 proc/sys/devpts/tmpfs，`exec /etc/init.d/rc.local`；含 **`/dev/ttyUSI1` root shell + `finit_module`** 代码路径 |
| `dfs`（root0） | 481,832 | ARM64，libnetutil/libpvc/libpvc_eeprom | **块设备扇区服务 + USB-SSD 识别/格式化 + NVM 物理内存通道**；三 socket：`_nwa`、`_dfs_th`、`_dfslib` |
| `nwa`（root0） | 18,912 | ARM64 | 网络/媒体事件服务：执行 `/etc/init.d/netstart`、`usbdevstart`、`mediastart`、`usbhostinit` 等；含 `nwa_execute_shell` |
| `psm`（root1） | 692,328 | ARM64，libnetutil/libpvc/libnfs/libcurl/expat/parson | 主应用/后台：HTTP CGI 后端、PTP/IP、RTSP、DLNA、固件流、媒体传输、电源/网络事件 |
| `ptpip`（root1） | 43,832 | ARM64，libssl/libcrypto | PTP/IP 服务器；`/tmp/server.pem` TLS1.2；`/tmp/unix_sockstream_ptpip` |
| `rtsp`（root1） | 60,352 | ARM64 | RTSP 服务器；OPTIONS/DESCRIBE/SETUP/PLAY/PAUSE/TEARDOWN；Basic/Digest |
| `cam.fcgi`（root0） | 18,640 | ARM64，libfcgi | HTTP `/cam.cgi` FastCGI → `/tmp/unix_sockstream_psm_cgi`；`X-LIGHTTPD-send-file` |
| `usbd`（root1） | 44,096 | ARM64 | USB gadget 管理：configfs、`/tmp/usbgadget.conf`、调用 `/etc/init.d/usbgadget` |
| `ua`（root1） | 39,288 | ARM64，`libDFSLib.so` | USB mass-storage SCSI 命令处理；`DFSLib_DeviceSectorRead/Write/GetGeoInfo` |
| `sdd.ko` | 459,896 | ARM64 内核模块 | Panasonic SD 卡底层驱动（SD1/SD2），导出 `/dev/sdd0/1`；调用 `pvc_dfs_lock/unlock` |
| `pvc_dfs_lock.ko` | 5,000 | ARM64 内核模块 | 只导出 `pvc_dfs_lock`/`pvc_dfs_unlock`（mutex） |
| `libDFSLib.so` | 10,144 | ARM64 | DFS 客户端库：`DFSLib_Init/DeviceOpen/DeviceClose/DeviceSectorRead/DeviceSectorWrite/DeviceGetGeoInfo` |

**`/usr/pvc/bin` 全量**（任务点名的目录）：

- root0（实际普通文件）：`dfs`、`nwa`；其余同名项都是指向 `/mnt/rfs2/usr/pvc/bin/` 的符号链接。
- root1（36 个程序 + 2 个数据文件）：
  `bt`、`btapp`、`btconfig`、`Btdiag`、`btproperty`、`CpuTest`、`CpuTestIF`、`devmem3`、`devmem3_ioctl`、`dlna`、`frameio`、`hostapd`、`hostapd_cli`、`ipdiagDup`、`link`、`linuxutil`、`lvdp`、`myftm`、`myMsleep`、`mySleep`、`myTouch`、`net`、`nws`、`picm`、`psm`、`ptpip`、`rtmp`、`rtp`、`rtsp`、`ua`、`ua_p2`、`uha`、`usbd`、`wpa_cli`、`wpa_supplicant`、`xhdmac_drv_test`；
  外加 `ICC_Test_Config.sh`、`frameio_root_certs.cer`。
  其中 `net` 是 11 个子进程的 launcher（`picm/link/psm/lvdp/nws/bt/rtmp/rtp/rtsp/linuxutil/frameio`），`cam.fcgi` 不在 `/usr/pvc/bin`，而在 root0 的 `/etc/www/cam.fcgi`。

**关键件 SHA-256**（用于跨版本/跨机器比对）：

| 文件 | 大小 | SHA-256 |
|---|---:|---|
| `sbin/finit` | 10,408 | `645e2bfc8658000a886e1ae347ef1881c9a19ae0ecb779b00c8f96b9132c7e1b` |
| `usr/pvc/bin/dfs` | 481,832 | `f9ec1e166c092111bbab7e36a375f2246ab95f6de60be54b8140fc8889ca4693` |
| `usr/pvc/bin/nwa` | 18,912 | `a7f4b6d81f11777096c981a905b40de4bfa95c5fba4a056020e157ddb900a5b7` |
| `etc/www/cam.fcgi` | 18,640 | `be7d9d66228d2be505c11f680b60e303937ceeba57f73b1ce7403e7e667879c8` |
| `usr/pvc/bin/psm` | 692,328 | `e15f5e6ca868104929f57fc8ddd4883a64ff6c5649fc16b9197d22c868b6530a` |
| `usr/pvc/bin/ptpip` | 43,832 | `f51ba4209b38b464426048f29159a8bc02e111244242886cd7ba2634fcd564fc` |
| `usr/pvc/bin/rtsp` | 60,352 | `fe61fbd5fc42180d54dfde26f038afa90cc405f64c088ded540499aea0536445` |
| `usr/pvc/bin/usbd` | 44,096 | `50ddca5bee574aca0b19f72f1a9b8fd070b049e440ba76c6141d8313618d72d9` |
| `usr/pvc/bin/ua` | 39,288 | `78dea6de43446c4e4ae9ef9cbd9ec39f7f186ffcb19ee97e0801a5ace44bf8be` |
| `usr/pvc/lib/libDFSLib.so` | 10,144 | `cc6d115b62c058db902b2531dcb22bb08d4749c69c17d97ca3ef76abfb1adf73` |
| `lib/modules/4.19.124/extra/sdd.ko` | 459,896 | `ac8ed5fe3862b98f96a9884776cbeecb3c75a33b9354f7f178a23d5922f03fe8` |
| `lib/modules/4.19.124/extra/pvc_dfs_lock.ko` | 5,000 | `bc5886155530bf9214baa50ed8f9954828d2472aaa06f22f54c347d33827a48f` |

### 4.5 启动链与实际服务编排

```
SoC mask ROM
  → loader1 (128 KB, load/entry 0x08200000)
      → 读 program 表 → DMA #0 RTOS → #2 U-Boot → #3 kernel → #4 DTB
      → #5 slram0 / #6 slram1 → #7 image7（load=0）
  → U-Boot 2019.07
      → booti：Linux 4.19.124 + DTB（#4 或 U-Boot 另一份 FDT，待确认）
  → Linux：root=/dev/mtdblock0（rdinit=/sbin/finit 只在有 initramfs 时生效；本机 root 是 squashfs，实际走 /sbin/init）
  → /sbin/init（sysvinit）→ /etc/inittab: `fini::sysinit:/sbin/finit`
  → finit：
       mount proc/sys/devpts/tmpfs/run/mnt/var
       fork → /dev/ttyUSI1 + setsid + TIOCSCTTY + execl("/bin/sh")   ← 潜伏调试 shell
       parent → 读 /dev/ttyUSI1 的“模块路径行” → finit_module(fd)     ← 潜伏模块加载
       exec /etc/init.d/rc.local
  → rc.local：S02-mount → S03-modules → S10-ifup
  → S10-ifup：/usr/pvc/bin/nwa &
  → nwa：
       /etc/init.d/netstart   → mount /dev/mtdblock1 /mnt/rfs2
                              → /usr/pvc/bin/net &
       /etc/init.d/usbdevstart→ usbd &
       /etc/init.d/mediastart → modprobe pvc_dfs_lock; dfs &
       /etc/init.d/usbhostinit→ uha &
  → net：fork 11 个子进程
       picm, link, psm, lvdp, nws, bt, rtmp, rtp, rtsp, linuxutil, frameio
  → psm：按事件启动 lighttpd / ptpip / dlna / rtsp / rtp ...
```

**关键点**：
- `lighttpd` 不是由 `rc.local` 直接启动，而是 psm 在网络事件里执行 `/etc/init.d/lighttpd`；
- `ptpip` 不是常驻：psm 里 `fork()+execl("/usr/pvc/bin/ptpip", ...)`，按 Tether/有线 LAN 事件启停；
- `rtsp` 是 `net` 的固定 11 子进程之一，但只在实际流媒体会话时监听/工作；
- `dfs` 是 `mediastart` 启动，先加载 `pvc_dfs_lock`，再后台跑。

### 4.6 配置与凭据

#### 4.6.1 账号

`/etc/passwd`：
```
root:x:0:0:root:/home/root:/bin/sh
...
dhcp:x:999:999::/var/run/dhcp:/bin/false
messagebus:x:998:997::/var/lib/dbus:/bin/false
```
`/etc/shadow`：
```
root::20445:0:99999:7:::
daemon:*:20445:0:99999:7:::
...
```
- **root 密码字段为空**（`root::`）；
- 但 `/etc/pam.d/login` include 的 `common-auth` / `common-account` / `common-password` / `common-session` **在镜像里不存在**（`/etc/pam.d/` 只有 login、other、su），因此 `login`/`su` 很可能直接失败，空密码不一定能走 login；
- `/etc/inittab` 只启动 `finit`，没有 getty；
- 所以“空密码”是**严重配置错误 + 潜在风险**，但不是默认打开的登录入口。真正危险的是 `finit` 的直接 `/bin/sh` 路径（见 4.7）。

#### 4.6.2 网络

- `hostapd.conf`：`interface=uap0`、`ssid=AP_SC2006`、`hw_mode=g`、`channel=1`、`auth_algs=3`，**没有 `wpa=`/`wpa_passphrase=`** ⇒ 静态配置是开放 AP。运行时可能由 EEPROM/服务模式改写；不能仅凭此断言出货状态就是开放。
- `wpa_supplicant.conf`：`key_mgmt=NONE`（开放），也是模板；实际 STA 配置由 EEPROM/`/usr/pvc/etc` 覆盖。
- `udhcpd.conf`：`192.168.2.10–20`，`interface uap0`，网关/DNS `192.168.2.1`。
- `/etc/network/interfaces`：`lo`、`eth0/eth1` DHCP、`wlan0` DHCP、`usb0` 静态 `192.168.7.2/24`。
- `/etc/sysctl.conf`：IPv6 关闭、大 TCP/UDP 缓冲、`vm.overcommit_memory=1`。

#### 4.6.3 HTTP / TLS

- `lighttpd.conf`：`server.document-root = "/etc/www/"`，`server.port` 注释 ⇒ **80/tcp**；`/cam.cgi` → FastCGI `/etc/www/cam.fcgi`；`allow-x-send-file = "enable"`；`server.username/groupname` 注释 ⇒ **以 root 运行**。
- `lighttpd_ssl.conf`：`$SERVER["socket"] == ":443"`，`ssl.pemfile = "/tmp/server.pem"`，禁用 TLS1.0/1.1/SSLv2/3，只允许 TLS1.2+ 与一组 AEAD 套件。
- `lighttpd_json_ssl.conf`：443/tcp；`/auth` 与 `/media/gallery/*` 等端点也走 cam.fcgi；同样 `allow-x-send-file`。
- `/tmp/server.pem` 由 psm 调 `/etc/init.d/make_cert_root` + `make_cert_server` 在启动时生成（自签），不是固化私钥。

#### 4.6.4 硬编码密钥/证书

- rootfs 中**没有** `BEGIN PRIVATE KEY`/`BEGIN RSA PRIVATE KEY` 形式的私钥；
- `frameio_root_certs.cer` 是 Amazon Root CA 1 的**公钥证书**（PEM，1672 B），不是私钥；
- `hostapd.conf`/`wpa_supplicant.conf` 没有预置 PSK；
- 没有发现 `admin:password` 之类的明文默认口令；
- psm 会打印解密后的 Wi-Fi 密码：`PSM:%08u [Password] enc-pass: %s, dec-pass: %s, len:%d`（字符串，见 `strs\psm.strings`）——**日志泄露风险**，但 console=null、日志落点需运行时确认。

### 4.7 调试接口与 SUID

| 项 | 结果 |
|---|---|
| telnetd / dropbear / sshd / gdbserver | **未发现**（全 rootfs 字符串/二进制扫描） |
| busybox applet | 只有 `telnet` **客户端**，无 telnetd |
| SUID/SGID | **0 个**（`unsquashfs -ll` 逐条 + 解包后 `find -perm /6000` 均为空） |
| world-writable 文件 | 0 |
| 设备节点 | 0（运行时 devtmpfs 创建） |
| `/dev/mem` / `/dev/kmem` | 内核 `CONFIG_DEVMEM=y`，`CONFIG_STRICT_DEVMEM` 未设；root 可直接读写物理内存（`devmem2/3` 在 root1） |
| kgdb | `CONFIG_KGDB=y`、`CONFIG_KGDB_SERIAL_CONSOLE=y`；当前 cmdline 无 `kgdboc`，但可由 root 运行时启用 |
| sysrq | `CONFIG_MAGIC_SYSRQ=y`，默认 enable=1 |
| `/proc/config.gz` | `CONFIG_IKCONFIG_PROC=y`（root 可读完整内核配置） |
| `finit` UART root shell | **代码存在**；按当前 #4 DTB `ttyUSI1` 不注册 ⇒ 潜伏 |
| `finit` UART 模块加载 | **代码存在**；同上 ⇒ 潜伏；`CONFIG_MODULE_SIG` 未设，若 UART 可用则任意 `.ko` 可加载 |

### 4.8 内核配置（安全相关）

从解出的 `sub\kernel.config`（111,532 B）：

| 选项 | 值 | 含义 |
|---|---|---|
| `CONFIG_STRICT_DEVMEM` | **未设** | `/dev/mem` 不受限 |
| `CONFIG_DEVMEM` | `y` | 有 `/dev/mem` |
| `CONFIG_PROC_KCORE` | 未设 | 无 `/proc/kcore` |
| `CONFIG_KALLSYMS` / `_ALL` | `y` / `y` | 符号全在 |
| `CONFIG_IKCONFIG_PROC` | `y` | `/proc/config.gz` 可读 |
| `CONFIG_DEBUG_INFO` | `y` | 内核带调试信息 |
| `CONFIG_KGDB` / `KGDB_SERIAL_CONSOLE` | `y` / `y` | 可调试 |
| `CONFIG_MAGIC_SYSRQ` | `y` | SysRq 可用（默认 1） |
| `CONFIG_RANDOMIZE_BASE` | **未设** | 无 KASLR（cmdline 的 `nokaslr` 是冗余） |
| `CONFIG_MODULE_SIG` / `_FORCE` | **未设** | 模块无签名要求 |
| `CONFIG_HARDENED_USERCOPY` | **未设** | 无 usercopy 加固 |
| `CONFIG_SLAB_FREELIST_RANDOM` / `_HARDENED` | **未设** | SLAB 无随机化/加固 |
| `CONFIG_BPF_SYSCALL` / `BPF_JIT` | 未设 | 无 eBPF |
| `CONFIG_USER_NS` | `y` | 用户命名空间可用 |
| `CONFIG_KEXEC` | 未设 | 无 kexec |
| `CONFIG_PREEMPT` | 未设（`PREEMPT_NONE`） | 无抢占 |
| `CONFIG_ARM64_VA_BITS` | `39` | 512 GB VA |
| `CONFIG_STRICT_KERNEL_RWX` / `MODULE_RWX` | `y` / `y` | 代码段只读 |
| `CONFIG_DEVPORT` | `y` | `/dev/port` |
| `CONFIG_MTD_SLRAM` | `y` | 内存 slram 块设备 |
| `CONFIG_EXFAT_FS` / `VFAT_FS` | `y` / `y` | 内核 exFAT/VFAT |
| `CONFIG_USB_STORAGE` / `USB_UAS` / `BLK_DEV_SD` | `y` / `y` / `y` | USB 大容量存储 + UAS |
| `CONFIG_USB_GADGET` / `CONFIGFS` / `F_MASS_STORAGE` | `y` / `m` / `m` | USB gadget mass storage |
| `CONFIG_SQUASHFS` / `SQUASHFS_LZO` | `y` / `y` | rootfs |
| `CONFIG_UBIFS_FS` | `y` | UBI/UBIFS |
| `CONFIG_FUSE_FS` / `OVERLAY_FS` | 未设 / 未设 | — |

**一句话**：这是**为调试/开发保留了大量后门**的 4.19 内核；一旦拿到任意 root 代码执行（或物理 UART），提权到内核是“零成本”。但它本身不提供远程入口。

### 4.9 服务端口与 socket

| 端口/套接字 | 服务 | 证据 |
|---|---|---|
| **80/tcp** | lighttpd HTTP，`/cam.cgi` | `lighttpd.conf`（`server.port` 注释=默认 80） |
| **443/tcp** | lighttpd HTTPS，`/auth`、`/media/gallery/*` 等 | `lighttpd_ssl.conf` / `lighttpd_json_ssl.conf` |
| **15740/tcp** | PTP/IP（LUMIX Tether） | `ptpip` 二进制；报告 88 的 S5 直证 `bind(:15740)`；标准 PTP/IP 端口 |
| **554/tcp** | RTSP | `rtsp` 二进制；官方默认 554（报告 53） |
| **1900/udp** | SSDP/DLNA 发现 | `dlna` 二进制；报告 53 |
| **50001 / 60606** | LUMIX 应用 HTTP/发现 | 报告 53 官方保留端口表 |
| **10669 / 10670** | 未知（固件保留） | 报告 53 官方保留端口表 |
| 动态 UDP | liveview JPEG 流 | `psm` 的 `startstream`/`Ptpip` 路径 |
| `/tmp/unix_sockstream_psm_cgi` | cam.fcgi → psm | `cam.fcgi` 字符串 |
| `/tmp/unix_sockstream_psm_fugu`、`_psm_inside`、`_psm_ustream` | psm 内部 IPC | `psm` 字符串 |
| `/tmp/unix_sockstream_nwa` | dfs/nwa → psm | `dfs`/`nwa` 字符串 |
| `/tmp/unix_sockstream_dfs_th`、`_dfslib` | dfs 线程/客户端 | `dfs`/`libDFSLib.so` |
| `/tmp/unix_sockstream_ptpip` | psm/ptpip | `ptpip` 字符串 |
| `/tmp/cam.fcgi.socket` | lighttpd FastCGI | lighttpd 配置 |
| `/tmp/server.pem`、`/tmp/camcgi1.lock`、`/tmp/camcgi2.lock` | TLS/并发锁 | cam.fcgi 字符串 |

**没有** telnet/ssh/ftp 监听；对外主入口是 80/443 + 15740 + 554。

---

## ⑤ 发现的攻击面

> 只列 rootfs 能直接证明的；利用可行性/是否已修按下表“证据/状态”区分。

| # | 面 | 证据 | 影响 | 状态 |
|---:|---|---|---|---|
| 1 | **`finit` UART root shell** | `finit` 0x400B3C–0x400B94：`open("/dev/ttyUSI1")`、`dup2` 到 0/1/2、`setsid`、`TIOCSCTTY`、`execl("/bin/sh")` | 物理 UART 即 root shell | **潜伏**：当前 #4 DTB 只注册 `ttyUSI0`，`ttyUSI1` 无节点；需上机确认 U-Boot fixup/另一份 DTB |
| 2 | **`finit` UART 模块加载** | `finit` 0x400FE4–0x401008：读 `/dev/ttyUSI1` 的行，`open(path)`，`syscall(273=finit_module, fd, "", 0)` | 任意未签名 `.ko` → 内核代码执行 | **潜伏**，同上；`CONFIG_MODULE_SIG` 未设 |
| 3 | **root 空密码** | `/etc/shadow`: `root::20445:...` | 任何能起 login/getty 的路径可无密码 root | **潜在**；`/etc/pam.d` 缺 `common-auth`，`inittab` 无 getty，默认不可直接用 |
| 4 | **内核调试后门** | `CONFIG_DEVMEM=y`+`STRICT_DEVMEM` 未设、`KALLSYMS_ALL`、`DEBUG_INFO`、`KGDB`、`MAGIC_SYSRQ`、无 KASLR、无模块签名、无 usercopy/SLAB 加固 | 任意 root 代码执行 → 读写内核/物理内存；`/dev/mem` 直接可用 | **已确认（配置级）** |
| 5 | **HTTP `cam.cgi` 作为 root** | lighttpd 无 `server.username`；cam.fcgi root；端点 `/firmware/send*`、`/media/image`、`/media/transfer/*`、`/remote/*` | 若 auth 绕过/路径穿越 → root RCE/任意文件读写/固件写入 | **待验证**；cam.fcgi 本身无 `system/popen`，但 `X-LIGHTTPD-send-file` 是路径穿越候选 |
| 6 | **PTP/IP 15740 pre-auth 解析** | `ptpip` 43,832 B；报告 88 对同源 S5 给出 Init Command Request 长度未检查、`ctx->buf` 约 220 B 的越界 | pre-auth 单包内存破坏 | **S5 已证；S5M2X 需按同一偏移核对** |
| 7 | **RTSP 554 解析/鉴权** | `rtsp` 60 KB；Basic/Digest；`popen("echo -n %s | openssl md5")`、`popen("echo \"%s\" | openssl enc -d -base64")` | 解析 bug/命令注入 | **命令注入未成立**：Basic 值被限制为 Base64 字母表（`0x408EC8` 循环只允许 alnum/`+`/`/`/`=`）；Digest 有反斜杠转义。解析内存安全仍未审计 |
| 8 | **USB gadget / SCSI（PC 侧）** | `ua` 实现 READ/WRITE/INQUIRY/READ CAPACITY 等；`ua` 字符串 `Lock or Not Authentication -> NO CARD`、`Write Protect ON`；`g_pvc_mass_storage` 自定义 gadget | 恶意 PC 可通过 SCSI 命令探测/触发 ua 的解析缺陷；认证/锁定门可被绕过？ | **待验证**；`ua` 只经 `DFSLib` 读写扇区，不直接解析文件系统 |
| 9 | **`dfs` 物理内存通道** | `SDM_NVM_Read_Write` 0x4170F0：`valloc` + `sprintf("@@@@%016lx####%016lx$$$$")` + `pwrite/pread(fd, offset)`；fd 来自 `SDM_USBSSD_Open`（`/dev/sda`/`sdb`） | 通过 USB HCD DIRECT_IO 后门读写任意物理地址；root-only unix socket | **已确认代码路径**；需 root 才能连 `/tmp/unix_sockstream_dfslib` |
| 10 | **`nwa_execute_shell`** | `nwa` 字符串/`system`/`popen`；从 `/tmp/unix_sockstream_nwa` 收命令 | 若 psm/本地客户端可控命令字符串 → root 命令执行 | **root-only**；输入来自 psm 内部，远程可达性未证 |
| 11 | **psm 打印解密密码** | `PSM:%08u [Password] enc-pass: %s, dec-pass: %s, len:%d` | 日志泄露 Wi-Fi 密码 | **潜在**；console=null，落点需运行时确认 |
| 12 | **开放 AP 模板** | `hostapd.conf`：`ssid=AP_SC2006`、无 WPA；`wpa_supplicant.conf`：`key_mgmt=NONE` | 若运行时未覆盖 → 附近任何人可入网，直达 80/443/15740 | **静态配置级**；实际以 EEPROM/服务模式为准 |
| 13 | **无内部签名** | `program` 子镜像无 hash/签名；loader1 不验（127 §5.2） | 若能写 NAND，改 rootfs/加后门会被 loader 接受 | **写入是门槛**：flash 写不可逆、无恢复模式；正常 UPD 仍被 ECDSA 拦（policy=1 例外见报告 63） |

### 5.1 对“改 rootfs 装后门”的判断

- **技术上可行**：rootfs 是普通 squashfs 4.0 LZO，`unsquashfs`/`mksquashfs` 可无痛重建；`program` 内部无签名，loader1 不校验（127 §5.2）。把 `/etc/init.d/rc.local` 改成先起 `telnetd`/`dropbear`/自定义反向 shell，或加一个 SUID shell，都能在启动时生效。
- **门槛不在签名，在写入**：
  - 正常升级路径仍有外层 UPD ECDSA（出厂 policy=0）；本机 policy=1 是报告 63 的受控例外；
  - 服务模式只有易失 RAM 写（0x9C），不写 flash；
  - NAND 写不可逆、无用户可达恢复模式（127 §5.2/⑥）；
  - 所以“改 rootfs 后门”是**有写原语才成立**的路径，不能仅凭 rootfs 可改就宣称可持久化。
- **如果已有 root（UART/漏洞）**：不需要改 rootfs，`/dev/mem` + 未签名模块已经足够；rootfs 后门只是“重启后仍在”的持久化手段。

---

## ⑥ 对 dfs / 相机挂载问题的答案

### 6.1 `dfs` 到底是什么

`dfs` 是 root0 里的 481,832 B ARM64 程序，`mediastart` 启动：

```sh
modprobe pvc_dfs_lock
cd /usr/pvc/bin
./dfs&
```

它同时做三件事：

**A. 块设备扇区服务器（给 `ua` 用）**

- `dfs` 通过 `/tmp/unix_sockstream_nwa` 连接 nwa；监听 `/tmp/unix_sockstream_dfs_th`、`/tmp/unix_sockstream_dfslib`；
- `libDFSLib.so` 导出 `DFSLib_DeviceOpen/Close/SectorRead/SectorWrite/GetGeoInfo`；
- 反汇编 `libDFSLib.so` 可见请求命令字：
  - `0x53` = DeviceOpen（`DFSLib_DeviceOpen`，0x1258）
  - `0x54` = DeviceClose（0x1320）
  - `0x55` = SectorRead（0x13E8）
  - `0x56` = SectorWrite（0x14B8）
  - `0x57` = GetGeoInfo（0x1588）
- `ua`（USB gadget mass-storage 的 SCSI 处理程序）**只**依赖 `libDFSLib.so`：`ua` 的 NEEDED 里有 `libDFSLib.so`，导入 `DFSLib_DeviceOpen/Close/SectorRead/SectorWrite/GetGeoInfo`，把 PC 的 SCSI READ/WRITE 翻译成 DFS 扇区请求。
- `sdd.ko`（Panasonic SD 底层驱动）在读写路径调用 `pvc_dfs_lock/unlock`；`dfs` 通过 sdd 的块设备/ioctl 访问，锁用于串行化底层 SD 访问（模块本身只导出 mutex 符号，没有字符设备接口）。

**B. USB-SSD 识别/格式化（给相机自己的 USB-SSD 功能用）**

- `SDM_USBSSD_Open`（0x417860）依次尝试 `/dev/sda`、`/dev/sdb`（失败后 sleep 重试）；
- 读 `/sys/bus/usb/devices/1-1/idVendor`、`idProduct`（0x416E70，失败再试 `2-1`）；
- 跑 `blockdev -q --flushbufs %s`、`fdisk -l %s`，解析分区/块大小；
- 低格路径（0x4174F0）**硬编码只接受 Samsung**：
  - `idVendor == 0x04E8`（`cmp w1,#0x4e8` @0x417540）；
  - `idProduct - 0x61FB` 再 `& ~0x2 == 0` ⇒ **PID = 0x61FB 或 0x61FD**（0x417610）；
  - 通过后调用 `SDM_USBSSD_SGIO_T7s_physicalformat_01_SES0` / `_03`（Samsung T7 系列 SGIO 厂商低格命令）。
- 这强烈提示“官方 USB-SSD 支持”的硬件基准是 **Samsung T7 / T7 Shield / 同族（04E8:61FB/61FD）**。非 Samsung 盘不会走这条低格路径；是否也影响“识别/允许录制”需上机确认。

**C. NVM / 物理内存通道（DIRECT_IO 魔数的官方实现）**

`SDM_NVM_Read_Write`（0x4170F0）反汇编：

- 要求 `size` 是页大小整数倍；`valloc(size)` 分配页对齐缓冲；
- 用 `sprintf` 在栈上构造 **44 B 魔数**：
  ```
  @@@@ + %016lx(addr) + #### + %016lx(size) + $$$$
  ```
  对应字符串 `0x46E988`/`0x46E990`/`0x46E998`/`0x46E9A0`，代码在 0x417144–0x4171D4；
- 把 44 B 结构拷到页首：`[+0]="@@@@"`、`[+4..+19]=addr hex`、`[+20]="####"`、`[+24..+39]=size hex`、`[+40]="$$$$"`；
- `pwrite(fd, buf, size, offset)`（写）或 `pread(fd, buf, size, offset)`（读）；`fd` 来自 `SDM_USBSSD_Open` 打开的 **USB SSD** 块设备（`/dev/sda` 或 `/dev/sdb`，不是 SD 卡的 `/dev/sdd0`）；
- 调用者（0x4172F8）在跨窗口时拆分传输；错误字符串为 `## SDM_NVM_Read_Write Error (R/W)`。
- `.rodata` 0x46E840 处还有一张函数指针表：`0x417B08 / 0x417AE0 / 0x416F98 / 0x4173B0 / 0x417450 / 0x4174F0`——其中 `0x4173B0`/`0x417450` 正是 NVM read/write 包装，`0x4174F0` 是 NVM ioctl/low-level format 分发。这说明 NVM 读写是按“设备 ops”注册的接口，而不是散落的死代码；具体由谁注册/调用仍需定位。

**这正是 108/112 里描述的 `ST_PHYS_DATA` 44 字节布局**：`mark_1[4] + addr[16] + mark_2[4] + size[16] + mark_3[4]`。松下自己的用户态程序在构造它，说明：

- DIRECT_IO 不是“意外漏洞”，而是**有意的工程/工厂接口**；
- 相机把“外部块设备”当成物理内存 DMA 的载体：写一个魔数扇区到 USB SSD → 按 108/112 的 HCD 代码，`usb_hcd_map_urb_for_dma()` 把这次 URB 的 DMA 重定向到 `addr`；
- 因此 `dfs` **自身**有一个任意物理内存读写原语；但“其他进程能否通过 `/tmp/unix_sockstream_dfslib` 传入 addr/size”还没有闭环——需要继续核对 0x4173B0/0x417450 两个 NVM 包装函数的注册点/调用者。默认 socket 由 root 创建（mode 0755），普通进程没有 connect 所需的写权限。

### 6.2 为什么它不是“相机拒绝挂载的关键”

**相机自己挂载外部 SSD 的路径**：

```
psm（事件/媒体管理）
  → libnfs.so 的 NFS_mount(...)
      → mount(2)（glibc mount@plt）
          → 内核 exfat（CONFIG_EXFAT_FS=y）
              → ffsMountVol() / exfat_mount() / load_alloc_bitmap()
```

- `libnfs.so` 确实导入 `mount`/`umount`/`statfs64`，psm 导入 `NFS_mount`/`NFS_umount`；
- `dfs` **没有** `mount` 导入，也没有看到 exFAT 超级块/目录遍历的挂载器代码（它的 FAT12/16/32/EXFAT 字符串出现在**格式化器**路径，用于写引导扇区）；因此 `dfs` 不是“挂载门”。它最多在挂载前后做“设备识别/格式化/容量上报”，真正的文件系统判定在内核 exfat。

**125 已经定位到字节**：
- 我们的 ESP32 固件在 LBA 35,840（根目录首扇区）前 44 B 写入 `@@@@...$$$$`；
- 这 44 B 覆盖了根目录 `+0` 的 `0x83` 卷标项和 **`+32` 的 `0x81` Allocation Bitmap 项**；
- `load_alloc_bitmap()` 找不到 `0x81` → `FFS_FORMATERR` → UI 要求格式化；
- 控制变量：只破坏 `+0..+31`（卷标）不影响挂载；只破坏 `+32..+43`（位图项）必失败；所以根因是 `0x81` 被改，不是 MBR/PartitionOffset/VolumeSerial/checksum/簇大小。

**`dfs` 与 125 的关系**：
- 125 的魔数是我们的 ESP32 写进去的；`dfs` 的 `SDM_NVM_Read_Write` 只是证明**同一种 44 B 布局在松下固件里真实存在**；
- 换句话说：**魔数不是“相机要求格式化”的原因本身；“魔数覆盖了 0x81 位图项”才是**。把魔数从镜像里去掉（125 的 `armed=false`）后，exFAT 结构恢复，内核应能挂载。
- 如果去掉魔数后相机仍然拒绝，下一层嫌疑才是：
  1. `dfs` 的 Samsung VID/PID 白名单（04E8:61FB/61FD）与 T7 低格路径（这是“设备门”，不一定是“挂载门”）；
  2. 分区表/分区偏移/容量是否符合相机预期（125 已排除大部分，但未覆盖“必须单分区/必须 MBR 或无 MBR”的所有组合）；
  3. psm 的 `usb_ssd` 状态/认证（`ua` 的 `Lock or Not Authentication -> NO CARD`）；
  4. 内核 exfat 对 256 KiB 簇/32 GiB 几何的边界行为（125 已在 Linux 验证通过）。

### 6.3 对“dfs 是 USB-SSD 扇区服务器”的修正

- **是**：`dfs` 是 `ua` 的块设备扇区服务器（`DFSLib` `0x55/0x56`），负责把 SD 卡/USB SSD 的扇区提供给 USB gadget，让 PC 把相机当读卡器/SSD；
- **不是**：相机自己挂载 SSD 时不会走 `dfs` 的扇区服务；相机用的是内核 `usb-storage`/`uas` + `exfat`；
- **但**：`dfs` 的 USB-SSD 识别/白名单/T7 低格逻辑会影响“相机是否把这块盘当成官方支持的 USB-SSD”，这可能是在 exFAT 修复后仍然拒绝的下一个原因。

---

## ⑦ 下一步建议

1. **上机确认 `/dev/ttyUSI1` 是否存在**（最高优先，低成本）：
   - 通过 UART0（`ttyUSI0`，e700010，115200）或服务模式读 `/dev`、`dmesg`、`/proc/cmdline`；
   - 若 `ttyUSI1` 不存在，`finit` 的 root shell/模块加载是死代码；若存在，立刻按“物理 root + 未签名模块”定级。
2. **确认 U-Boot 到底把哪份 DTB 传给 Linux**：
   - #4 DTB（e700070 disabled）还是 U-Boot 内嵌 FDT（e700070 okay 但 compatible 不同）；
   - 若是后者，检查 U-Boot 是否给 e700070 加 `index=1`；这决定 ⑤-1/2 是否激活。
3. **验证 `dfs` 的 Samsung 白名单是否是第二道设备门**：
   - 用 125 已修好的 `armed=false` 镜像，分别测试 VID/PID = 04E8:61FB、04E8:61FD、其他；
   - 若只有 Samsung ID 能进 USB-SSD 录制/格式化，则“模拟盘被拒”至少有两层：exFAT 位图（125）+ VID/PID 白名单（dfs）。
4. **审计 `dfs` 的 DFSLib 服务**：
   - socket 权限（`/tmp/unix_sockstream_dfslib` 的 mode/umask）；
   - `DFSLib_DeviceOpen(index)` 的 index→设备映射；能否让任意 root 进程指定 `/dev/sda`/`sdb` 并做 `SDM_NVM_Read_Write`；
   - `SDM_NVM_Read_Write` 的 addr/size 是否只来自内部常量，还是可由 DFS 客户端传入。若是后者，这是“root 进程 → 任意物理内存”的现成原语。
5. **PTP/IP 15740 与 RTSP 554 的解析安全**：
   - 按报告 88 的 S5 偏移核对 S5M2X `ptpip`（Init Command Request 长度/`ctx->buf` 0x29414 附近）；
   - 对 `rtsp` 的 `parse_interleave`/`parse_request_line` 做有界 fuzz（只读、授权环境）。
6. **HTTP 路径穿越/鉴权审计**：
   - `cam.fcgi` 的 `X-LIGHTTPD-send-file: %s`：路径是否可由 `/media/image`、`/media/gallery/thumbnail` 的 query 控制；
   - `/firmware/send-prepare`、`/firmware/send` 的写入目标/长度校验；
   - `/auth`、`HTTP_X_SESSION_ID`、`HTTP_AUTHORIZATION` 的 token 校验顺序。
7. **V2.6 → V2.7 rootfs 文件级差分**：
   - 本次只解了 V2.7；V2.6 的 `program` 在 `analysis\127-work\plain\v26\05_program.bin`；
   - 用同一 `unsquashfs` 解 V2.6 的 #5/#6，做 inode/路径/SHA 差分，能直接看出 2.7 改了哪些服务/脚本（127 说两份 squashfs 88–98% 字节不同，但文件级变化未列）。
8. **image7 目标定位**：
   - 把 `0x0005xxxx` 地址与 DTB 中 `reg` 基址、U-Boot/RTOS 的寄存器定义交叉；若确认是 DDR PHY/ISP 初始化表，可补上 `program` 最后一块拼图。

---

## 附录 A：产物与证据索引

### A.1 目录

```
work/program_decomp\
├── sub\                         8 个子镜像 + kernel Image/config + DTS + U-Boot FDT
│   ├── 00_rtos.bin
│   ├── 02_uboot.bin
│   ├── 03_kernel.bin / 03_kernel.uncompressed.bin
│   ├── 04_devicetree.bin / devicetree.dts
│   ├── 05_rootfs_slram0.bin
│   ├── 06_rootfs_slram1.bin
│   ├── 07_image7.bin
│   ├── kernel.config
│   └── uboot_embedded.dtb/dts
├── root0\                       slram0 解包（/）
├── rootfs_rfs2\                 slram1 解包（/mnt/rfs2）
├── artifacts\
│   ├── root0\etc\               配置文件/脚本/cam.fcgi
│   ├── root0\bin\               dfs、nwa
│   ├── root1\pvc_bin\           psm、ptpip、usbd、ua、rtsp...
│   ├── modules\                 sdd.ko、pvc_dfs_lock.ko、usb_mem.ko...
│   ├── tables\                  program_table.csv、squashfs_superblock.md、
│   │                            rootfs_tree_*.txt、rootfs_manifest_*.csv
│   ├── disasm\                  finit/dfs/libDFSLib/ua/rtsp 反汇编 + xref
│   └── config\                  kernel.config、devicetree.dts
├── root0.tree.tsv / root1.tree.tsv
├── root0.sha256 / root1.sha256
├── dfs.dis / finit.dis / libdfs.dis / ua.dis / rtsp.dis
└── parse_program.py / make_tables.py / sshx.py ...
```

### A.2 关键证据（文件 + 偏移/行）

| 结论 | 证据 |
|---|---|
| program 表格式 | `analysis\comps\05_program.bin` 0x0–0xFF；`artifacts\tables\program_table.csv` |
| 无内部签名 | `program_container.md`；U-Boot 头 0x20 与 CRC/adler 不匹配 |
| squashfs 参数 | `05/06` 镜像 0x0 超级块；`squashfs_superblock.md` |
| 启动布局 | `sub\devicetree.dts:1134-1136`（bootargs） |
| UART 只有 ttyUSI0 | `devicetree.dts` 的 `usio_uart@e700010/070`；`drivers/tty/serial/milbeaut_usio.c` probe 需 `index` |
| finit root shell | `finit.dis` 0x400B3C–0x400B94；`strings` `/dev/ttyUSI1`、`/bin/sh` |
| finit 模块加载 | `finit.dis` 0x400FE4–0x401008；`syscall 273`；内核 `__NR_finit_module=273` |
| root 空密码 | `root0\etc\shadow` 第 1 行 `root::20445:...` |
| PAM 缺 common-auth | `root0\etc\pam.d\` 只有 login/other/su |
| 无 SUID | `unsquashfs -ll` 过滤 `-..s`；解包后 `find -perm /6000` |
| 内核调试配置 | `sub\kernel.config` 的 `CONFIG_*` |
| dfs NVM 魔数 | `dfs.dis` 0x4170F0–0x4172E0；字符串 `0x46E988/990/998/9A0` |
| dfs Samsung 白名单 | `dfs.dis` 0x417540（`0x4E8`）、0x417610（PID 0x61FB/0x61FD） |
| DFSLib 扇区协议 | `libdfs.dis` 0x1258/0x1320/0x13E8/0x14B8/0x1588；命令 `0x53–0x57` |
| ua 使用 DFSLib | `ua.dis` 0x40395C/0x403A60/0x403B00/0x403BB4；`readelf -d` NEEDED `libDFSLib.so` |
| sdd.ko 与 DFS 锁 | `sdd.ko` 符号 `pvc_dfs_lock/unlock`；`pvc_dfs_lock.ko` 导出同名 |
| psm 端点/密码日志 | `strs\psm.strings`；`/auth`、`/media/*`、`/firmware/*`、`[Password] enc-pass/dec-pass` |
| lighttpd root/80/443 | `root0\etc\lighttpd*.conf`；`server.username` 注释；`:443` |
| RTSP Basic 校验 | `rtsp.dis` 0x408EC8 循环：只允许 alnum/`+`/`/`/`=` |
| 无 telnetd/sshd | 全 rootfs 字符串/二进制扫描；busybox 只有 `telnet` 客户端 |
| 125 根因 | 报告 125 §4.9；本报告 §6.2 |

---

## 附录 B：复现命令

```powershell
# 1) 解析 program 表并拆子镜像
python work/program_decomp\parse_program.py

# 2) 在 Linux 工具机解 squashfs
#    （Debian 13 的 unsquashfs 4.6.1，LZO 支持）
ssh <user>@192.168.5.209
cd /home/<user>/prog
~/sqfs/usr/bin/unsquashfs -d root0 -no-progress slram0.sqfs
~/sqfs/usr/bin/unsquashfs -d root1 -no-progress slram1.sqfs

# 3) 生成表/清单
python work/program_decomp\make_tables.py

# 4) 反汇编
~/a64/usr/bin/aarch64-linux-gnu-objdump -d root0/usr/pvc/bin/dfs > /tmp/dfs.dis
~/a64/usr/bin/aarch64-linux-gnu-objdump -d root0/sbin/finit > /tmp/finit.dis
~/a64/usr/bin/aarch64-linux-gnu-objdump -d root1/usr/pvc/lib/libDFSLib.so > /tmp/libdfs.dis
```

---

> **限制与未完成项**
> - loader1 对 `alt_start/alt_count` 的使用未反汇编确认；本报告只给原始字段。
> - image7 的目标外设未定位（只确认“地址/值表”形态）。
> - `ttyUSI1` 是否在运行时被 U-Boot fixup 激活未上机验证；空密码是否可经 PAM 利用未在 arm64 上实测。
> - PTP/IP overflow 与 HTTP 路径穿越是“同源报告 + 代码面”结论，未在 S5M2X 实机复现；按项目约束不做未授权利用。
> - V2.6/V2.7 rootfs 文件级差分未做（只做了子镜像级差分，见 127）。
