# 282 · compress_pr 变砖的恢复方案

> 日期：2026-12-03
> 对象：Panasonic DC-S5M2X（机型码 **MC8223X**），V2.7（内部版本 `0x0274`）
> 性质：**恢复可行性判定 + 前置条件设计**。回答“compress_pr 写坏之后到底能不能救、怎么救”，不是“怎么改”。
> 方法：对 `bootmon_27_full.bin`（loader1，129,024 B）和 `rtos_from_program.bin`（1,726,976 B）做 AArch64 逐指令反汇编；对 `06_compress_pr.bin`（16,777,216 B）做容器结构解析；复核 224/236-a/237/240/242/249/254/265/268/277/278 的结论。
> 证据等级：**◆ 直接证据**（字节/指令/真机 0x48 读数）｜**◇ 强推断**（多源自洽，未上真机）｜**○ 未验证**（设计/外部单源）。
> 合规：不含 AES 密钥、不含服务器凭据、不含序列号。涉及 S9 的 h1 动机只写一句，标 🔴，不上传。

---

## ① 一句话结论

**按当前掌握的手段：compress_pr 写坏之后，软件救不回来。**

| 问题 | 答案 | 证据 |
|---|---|---|
| 容器/头部写坏，还能开机吗？ | 不能。RTOS 在 LZ4 校验点 `b .` 自旋；服务模式/更新器/USB 全部起不来 | ◆ 指令 + 177 模拟器 |
| 有没有用户可达的“恢复模式”？ | 没有。U-Boot 无按键窗口、无 nand/dfu；服务模式依赖完整启动；ROM BACKUP 只导 eep | ◆ 177/210/240 |
| 原厂 `.upd` 能救吗？ | **不能救 compress_pr**。紧急通道的 handler 就在 compress_pr 里；它坏了，通道也不存在 | ◆ 249 |
| 硬件编程器能救吗？ | **能，但有前提**：必须在**改动之前**用编程器读出完整物理 raw dump（含 OOB/FTL），并验证过回写 | ◇ 223/236-j |
| 只靠软件做完整备份，行吗？ | 不行。逻辑固件和 eep 能备份，**物理 NAND + FTL 不能** | ◆ 210/223 + 本报告 |
| 改 compress_pr 现在可接受吗？ | **在唯一机身上不可接受**。这是一次没有兜底的赌注 | 结论 |

**一句话给用户：**
> **“compress_pr 的补丁语义可以在模拟器里验到很高置信度（首屏 + 内存回读），但把它写进 NAND 的那一次动作没有软件回滚。除非先拆机读出完整 NAND raw dump（或已经装好经验证的 loader1 救援桩），否则不要动。”**

---

## ② loader1 与 compress_pr 的关系（含一处重要更正）

### 2.1 先更正：loader1 **确实**加载 compress_pr

报告 236-a / 268 曾写“loader1 只读 `program` 的 8 个子镜像，compress_pr 由 RTOS 在启动后期加载”。**这句话不完整。**

对 `bootmon_27_full.bin` 的 `main`（`0x082020A8`）逐指令复核后，实际顺序是：

```
loader1 main
  → 读 program 表（device 0, offset 0, 4 sectors）
  → 搬 program 的 8 个子镜像到 DRAM
  → ★ 读 compress_pr 的 2 KiB 头（sector 0x16600）
  → ★ 把 [头+0]/[头+4] 写进描述符 0x4_00080100
  → ★ 读 compress_pr 的压缩载荷到 0x4_2D0E0000
  → 启动 RTOS / U-Boot
```

关键指令（`work/cprrecovery/dis_loader1_cpr.txt`）：

```asm
08202220  mov  x20, #0x100
08202224  movk x20, #8, lsl #16
08202228  movk x20, #4, lsl #32      ; x20 = 0x4_00080100（描述符）
0820222c  strb w0, [x20, #8]         ; [desc+8] = “已装好”标志
08202230  cbnz w0, 0x0820228c       ; 非 0 → 跳过加载
08202234  mov  x19, #0x2d0e0000
08202238  movk x19, #4, lsl #32      ; x19 = 0x4_2D0E0000（暂存区）
08202248  mov  w0, #0x6600
0820224c  movk w0, #1, lsl #16       ; offset = 0x1_6600 扇区
08202250  bl   0x08205E08            ; 读 4 扇区（2 KiB 头）
08202260  ldr  w0, [x19]             ; 头[0] = 解压后长度
08202264  str  w0, [x20]             ; desc[0]
08202270  ldr  w1, [x19, #4]         ; 头[4] = 压缩长度
08202274  str  w1, [x20, #4]         ; desc[4]
08202278  add  w1, w1, #0x1ff
0820227c  lsr  w1, w1, #9            ; 扇区数 = (packed+511)>>9
08202280  bl   0x08205E08            ; 读载荷到 0x4_2D0E0000
08202288  b    .                     ; ★ 读失败 → 原地死循环
0820228c  ...                        ; 继续启动 RTOS/U-Boot
```

`0x08205E08` 的签名（`dis_loader1_nandread.txt`）：

```
w0 = 分区内扇区偏移
w1 = 扇区数
x2 = 目标缓冲
w3 = 设备/分区号（0..3）
```

它先查分区表（分区大小/基址），做 `offset < size`、`count <= size`、`offset+count <= size` 三重边界检查，再调 `0x0820A978`（NAND 读）。

### 2.2 偏移与分区

| 项 | 值 | 说明 |
|---|---:|---|
| loader1 的“设备 0”基址 | `0x80000` | 证据：offset 0 读出的就是 program 头 |
| `program` 大小 | 46,923,776 B = `0x2CC0000` = 358 blocks | 8 个子镜像 |
| compress_pr 绝对偏移 | `0x2D40000` | `0x80000 + 0x2CC0000` |
| loader1 里的相对扇区 | `0x16600` | `0x16600 × 512 = 0x2CC0000` |
| compress_pr 大小 | 16,777,216 B = `0x1000000` = 128 blocks | block 362–489 |
| 头长度 | 2 KiB | 载荷从 `+0x800` 开始 |

> 注意口径：236-j 的 `0x48` 分区表写“分区 0 从 `0x100` 扇区（`0x20000`）起”；那是 `0x48`/FTL 视角的逻辑分区，和 loader1 内部“设备 0 基址 `0x80000`”不是同一层。本报告只依赖 loader1 的读数和 `0x2D40000` 这个绝对偏移——后者同时被 278 的“起始块 362”和 236-j 的“compress_pr flash 0x2D40000”独立佐证。
>
> 这也解释了 278 的“`06_compress_pr` 起始块 362”：它**紧跟 program**，不是独立文件系统里的文件。

### 2.3 容器结构（◆ 字节）

`06_compress_pr.bin`（16,777,216 B）不是纯 LZ4 流，而是：

```
+0x0000  2 KiB 头
         [0] u32 = 36,160,000 (0x0227C200)  解压后长度
         [4] u32 = 14,783,531 (0x00E1942B)  压缩长度
         [8..]  0（V2.7 实测）
+0x0800  LZ4 raw block（14,783,531 B）
+...     0xFF 填充到 16 MiB（1,991,637 B）
```

实测：

```
file_size              = 16777216 (0x1000000)
header[0] unpacked     = 36160000 (0x227C200)
header[4] packed       = 14783531 (0xE1942B)
payload starts at      = 0x800
payload ends at        = 0xE19C2B
padding (0xFF) bytes   = 1991637
first 16 bytes @0x800  = ff 71 bf 3b 03 d5 20 00 39 d5 03 08 08 12 63 7c
```

### 2.4 谁做完整性检查？

**loader1 只检查“读没读成功”，不检查内容。**
- 它不看 magic、不看版本、不算 hash/CRC/签名；
- 它只把 `[0]/[4]` 抄进描述符，按 `[4]` 算扇区数；
- 读失败（越界/ECC/超时）→ `b .`（`0x08202288`）；
- 内容坏但读成功 → 它照常启动 RTOS/U-Boot。

**RTOS 只检查“LZ4 合法 + 解出长度等于头[0]”。**
`rtos_from_program.bin` 的原生 loader（VA `0x10F958060`，`dis_rtos_loader.txt`）：

```asm
10F958064  mov  x19, #0x100
10F958068  movk x19, #8, lsl #16
10F95806C  movk x19, #4, lsl #32      ; x19 = 0x4_00080100
10F958070  ldrb w0, [x19, #8]
10F958074  cbnz w0, 0x10F958094       ; 已装好 → 直接返回
10F958078  mov  w1, #0x7dffffff
10F95807C  ldr  w2, [x19, #4]         ; packed
10F958080  mov  w0, w2
10F958084  sub  x0, x0, #1
10F958088  cmp  x0, x1
10F95808C  b.ls 0x10F95809C
10F958090  b    .                     ; ★ packed=0 或 >0x7DFFFFFF → 死循环
10F95809C  mov  w3, #0x2380000        ; cap
10F9580A0  mov  x1, #0x6000
10F9580A4  movk x1, #0x1ca3, lsl #16
10F9580A8  movk x1, #1, lsl #32       ; dst = 0x1_1CA36000
10F9580AC  mov  x0, #0x2d0e0000
10F9580B0  movk x0, #1, lsl #32       ; src = 0x1_2D0E0000
10F9580B4  bl   0x10F9580E0           ; LZ4_decompress_safe
10F9580B8  cmp  w0, #0
10F9580BC  b.le 0x10F9580D0           ; ★ 解压失败 → 死循环
10F9580C0  ldr  w1, [x19]             ; 头[0] = 解压后长度
10F9580C4  cmp  x1, w0, sxtw
10F9580C8  b.eq 0x10F9580D4
10F9580CC  b    .                     ; ★ 长度不等 → 死循环
10F9580D0  b    .                     ; ★ 解压失败 → 死循环
10F9580D4  bl   0x10F9373D4           ; 继续
```

调用点：`0x10F938440`（RTOS 启动初始化）`bl 0x10F958060`，只在启动时调用一次。

**结论：**
- **没有 hash/CRC/签名/回退/A-B 副本**；只有“尺寸合法性 + LZ4 输出长度”两道门。
- 任何一道门失败都是 `b .`，不是“跳过应用继续启动”。
- 这也解释了 175/177 的模拟器实测：坏 LZ4 → RTOS 静默自旋。

### 2.5 compress_pr 在 NAND 的哪里

| 项 | 值 |
|---|---|
| 绝对 flash 偏移 | `0x2D40000`（45.25 MiB） |
| 物理块号 | 362 起，128 个 128 KiB 块 |
| 逻辑大小 | 16,777,216 B |
| 2 KiB 头 | `0x2D40000–0x2D407FF` |
| LZ4 载荷 | `0x2D40800` 起 14,783,531 B |
| 0xFF 填充 | 载荷之后到 `0x3D40000` |
| UPD 组件号 | `06_compress_pr` |

---

## ③ compress_pr 损坏后会发生什么

分三种情况，**后果完全不同**。

### 情况 A：头部/尺寸坏，或 NAND 读失败

**loader1 会先死，U-Boot/Linux 根本不启动。**

- 头[4] = 0 → 读扇区数 0 → `0x08205E08` 的 `cbz w21` 走错误码 3 → loader1 `b .`；
- 头[4] 太大 → `offset+count > 分区大小` → 错误码 3 → `b .`；
- NAND ECC/坏块/超时 → `0x0820A978` 返回非 0 → `b .`（`0x08202288`）。

> 注意区分：如果只是**头[0]（解压后长度）错**、头[4] 合法，loader1 不会死；它会正常读完并启动 RTOS，由 RTOS 的长度校验点 `b .`（归入情况 B）。**头[4]/边界/读失败**才是 loader1 先死。

结果：**黑屏、无 U-Boot、无 Linux、无 USB、无服务模式**。这是比“应用挂死”更硬的砖。

### 情况 B：载荷坏但头部尺寸合法（最常见的“半写/重压错”）

**loader1 能读完，U-Boot 和 Linux 会启动，但 RTOS 在解压点自旋。**

- loader1：读头/载荷都成功 → 继续 `0x0820228C`，释放 RTOS + U-Boot；
- RTOS：LZ4 解压返回 ≤0，或输出长度 ≠ 头[0] → `b .`（`0x10F9580CC/0D0`）；
- U-Boot（CPU3）：照常 `unzip + booti`，Linux 内核能起来；
- Linux 用户态：启动脚本等 RTOS 的 `bootup done`，在 `icsm driver version 1.3.0` 之后卡死；`psm/picm/frameio/updater` 一个都不起。

结果：**黑屏/无 UI、无更新器、无 04DA:2370 服务模式、无 ROM BACKUP**。177 在 S5M2X 全组件模拟器里逐条实测过这个形态；真机是同一套 RTOS/Linux，标 ◆/◇。

### 情况 C：容器合法，只是补丁语义错

**不是砖。** 相机能开机、UI 和更新器都在，最坏是某个功能坏（例如 h1 不生效/黑屏录制）。这种情况可以用官方 `.upd` 或原组件回滚。

> h1 补丁（277）属于情况 C 的目标：它改的是 SDM14 结构体、eSM 表、TG 记录和 2 条指令，只要 LZ4 重压正确、长度头正确，应用能启动。**真正的风险不是“补丁语义”，而是“写进去的那一次 16 MiB”。**

### 3.1 一张表

| 损坏形态 | loader1 | U-Boot/Linux | RTOS/应用 | USB/服务模式 | 软件恢复 |
|---|---|---|---|---|---|
| 头[4]/边界/读失败 | ❌ `b .` | ❌ | ❌ | ❌ | ❌ |
| 头[0] 错、头[4] 合法 | ✅ | ✅（Linux 用户态卡死） | ❌ `b .` | ❌ | ❌ |
| 载荷坏、头合法 | ✅ | ✅（Linux 用户态卡死） | ❌ `b .` | ❌ | ❌ |
| 合法 LZ4、语义错 | ✅ | ✅ | ✅ | ✅ | ✅ 可用 `.upd` 回滚 |
| 半写 + FTL 映射坏 | 可能 ❌ | 可能 ❌ | ❌ | ❌ | ❌ |

### 3.2 为什么“底层还活着”也救不了

- **U-Boot 没有交互窗口**：`bootdelay=-2`，`bootcmd` 固定 `unzip + booti`，没有 `nand/mtd/dfu/fastboot`；FDT 里两个 mmc 节点是 `disabled`（177/268）。
- **Linux 没有 NAND**：DTB 的 `nand-controller@19800000` 是 `disabled`；rootfs 来自 loader1 预载到 DRAM 的 `slram`，不是 NAND；Linux 用户态还被 RTOS 握手卡死（177/210/236-j）。
- **UART 出厂关闭**：`ttyUSI1`（`0xE700070`）在官方 DTB 里是 `disabled`；要打开它，得改 `program` 里的 DTB（又是一次 46.9 MB 写入），或者从 U-Boot 注入 FDT。即使拿到 root，Linux 侧也没有 NAND 驱动/写工具（177）。
- **服务模式不是独立入口**：210 明确“服务模式 = 正常启动 + 多一个 USB 个性 + 一个服务菜单”，相机是全功能的；RTOS 挂死 → psm 不起 → 没有 04DA:2370。
- **ROM BACKUP 只覆盖 5 个 eep 区**，不含 compress_pr/program/loader1。

---

## ④ 四条候选恢复路径的可行性

### 路径 A：loader1 打 284 B 桩 + SD.DAT（外部研究）

**做什么：** 在 `0x08200000` 改 1 条指令（`b 0x08216000`），在尾部零区放 284 B 桩；组合键命中时切栈到 `0x08410000`，调 Mask ROM 的 `0xE190(2)`/`0xE190(3)`，从 SD 读 `SD.DAT` 到 `0x08200000` 并跳 `0xE320`；两槽都没有则回退正常开机。

**它能救什么：** 如果桩已经预装、且 ROM 的 SD 路径能跑，它是**唯一能救 NAND 全坏（loader1 仍可读）的软件路线**；救生艇可从 SD 拉起干净 RTOS/`compress_pr`，再用官方包刷回。

**现在为什么不能执行：**

| 缺口 | 说明 |
|---|---|
| Mask Boot ROM dump | 没有 ROM dump；`0xE190` 的入参/返回/是否验签/是否 AArch64 全部未知 |
| 284 B 桩代码 | 只有外部描述，没有字节/源码 |
| SD.DAT 加载地址/长度 | 外部说加载到 `0x08200000`，正好覆盖 loader1/桩；桩是否自搬运未说明 |
| 签名结论 | 外部说 raw/无签名；HYPOXIC 说 SC2006/GP2 要 ECDSA-P256 + eFuse Key0 签名，冲突未解 |
| loader1 是否验签 | 改过的 loader1 可能被 Boot ROM 直接拒绝；这是比 SD.DAT 签名更前置的 Gate |
| 写 loader1 的通道 | 要么用 `.upd`（未在 QEMU 验证），要么用编程器；前者本身有风险 |
| QEMU 模型/真机 | 本地没有 ROM 模型；没有第二台机身 |

**判决：○ 唯一有希望的软件救生艇，但不是现在能执行的方案。** 在拿到 ROM dump、桩代码、签名结论之前，不要写 loader1。

### 路径 B：硬件 NAND 编程器

**做什么：** 拆机，认出 NAND 芯片，读出完整物理 raw（数据 + OOB + 坏块 + FTL 映射），保存；需要时回写。

**为什么它是当前唯一真恢复：**

- loader1/program/compress_pr 都在 NAND 上；编程器不依赖任何软件通道。
- 只要有一份**同机、完整、含 OOB/FTL** 的 raw dump，写坏后可以整片回写。
- 223 §7.4 明确：编程器恢复的前提是“物理 raw dump”，不是逻辑组件；FTL 映射表在 OOB/保留块里，dump 不完整可能写回去也不启动。

**现在的硬缺口：**

| 项 | 状态 |
|---|---|
| NAND 型号/封装 | **未知**。几何是 2048×128 KiB、2 KiB 页 + 64 B OOB、2000 逻辑 + 48 备用；可能是 TSOP48 或 BGA，未拆机确认 |
| 编程器 | RT809H / XGecu T56 / 对应适配器；TSOP48 夹子或 BGA 座 |
| 拆焊 | BGA 需要返修台/植球；TSOP 相对简单但焊盘易掉 |
| 完整 raw dump | **没有**。这是最关键的一项；必须在改动前做 |
| 同机/同型 | 逐机校准（`kizu_data`、`eep_*`、序列号、坏点图）不同；不要直接写另一台的完整 dump |
| 风险 | 拆机失保、静电、焊盘脱落、BGA 短路；这些是不可逆的硬件风险 |

**判决：◇ 唯一能救 compress_pr 的现实路线，但前提是“先读后改”。** 如果先写坏再买编程器，没有同机 raw dump，仍然很难重建。

### 路径 C：服务模式只读

**能力边界（210/240）：**

| 命令 | 能力 | 限制 |
|---|---|---|
| `0x9B` | 读半字 | 32 位地址；SRAM/MMIO |
| `0x9C` | 写半字 | 32 位地址；**只写 SRAM/MMIO，易失**；拔电即恢复 |
| `0x5C` | 1 KiB 块读 | 32 位地址；250–333 KB/s |
| `0x48` | 64 位物理地址读，4 B/帧 | 能读 DRAM `0x4_00000000–0x4_7FFFFFFF`；240–1246 B/s，极慢，会话约 460 B 就断 |
| ROM BACKUP | 导出 5 个 eep 区 | 没有 compress_pr/program/loader1 |
| NAND 读写 | **没有** | NAND 不映射在 CPU 地址空间；服务模式没有 flash 命令 |

**关键：服务模式不能救 compress_pr。**
- 它没有写 NAND 的命令；
- 它依赖完整启动（Linux + psm + USB gadget），compress_pr 坏 → 没有 2370；
- 即使能进，`0x9C` 只写 SRAM/MMIO，改不到 `0x4_1CA36000` 的 app，也改不到 NAND 数据；
- `0x9C` 理论上能碰 `0x19800000` 的 NAND 控制器寄存器，但没有 FTL/ECC/擦写序列，属于“砖级手搓”，不作为恢复方案（210 §5.4）。

**判决：◆ 只读/易失 RAM 通道；不是恢复通道。**

### 路径 D：ROM BACKUP

- 相机菜单里的功能，导出 5 个区域为 TXT：K/X/F/A/U。
- 实际文件：`31_kizu_data` 512 KiB、`40_xtk` 64 KiB、`18_eep_fix` 128 KiB、`17_eep_adj` 128 KiB、`15/16_eep_ow` 128 KiB。
- **只有 eep 类，没有 compress_pr/program/loader1。**
- 而且只覆盖 K/X/F/A/U 这 5 个区；`eep_act`、`eep_exp`、`history`、`vkizu` 等不在 ROM BACKUP 里，完整 raw dump 才能覆盖。
- 可以救“eep 写坏”，不能救“应用/引导写坏”。

**判决：◆ 只能保校准/策略，不能保代码。**

### 补充 1：原厂 `.upd` 紧急通道

- 存在，handler 在 compress_pr 里：VA `0x11D3BE710`（文件偏移 `0x988710`），调用点在 RTOS 启动任务 `0x11D1750AC`。
- 触发：SD 卡 + 驱动拨盘第 6 档（`0xCC2`）+ Playback + Half-Shutter（❌ 249 勘误：原写 AF-ON + Playback 是误读；0x78/0x7C 非门控判据，详见 293） + GPIO `0x89 == 1`。
- 扫描 `a:\MC8223Xe.upd` → `a:\MC8223X.upd` → `b:\...`；版本门槛清零；执行器可写 loader1/program/compress_pr/eep 等分区。
- **但它自己就在 compress_pr 里。** compress_pr 坏 → 应用不启动 → 通道不存在。
- 它已确证的用途是“救 Linux/rootfs/program 砖”（在 RTOS 还能跑的前提下）；不是“救 compress_pr/loader1 砖”。
- 249 §8.3 的边界表：`compress_pr` 已坏到起不来 → **不能**；`loader1` 坏 → **不能**。
- QEMU 里 guest 文件读回调没有真正写缓冲区（268/266），所以“自制包能否被接受”仍未动态验证。

**判决：◇ 能救 program/Linux，不能救 compress_pr；而且它依赖 compress_pr 活着。**

### 补充 2：U-Boot 的 SD 启动（路径 A，268 的“路径 A”）

- 改 `program` 里的 309,248 B U-Boot，打开 mmc、改 bootcmd，从 SD 读 kernel/DTB。
- 它救的是 **U-Boot-only 砖**、kernel/DTB 坏；**救不了 compress_pr**：
  - compress_pr 头部坏 → loader1 在 U-Boot 之前就 `b .`；
  - compress_pr 载荷坏 → U-Boot 能跑，但 RTOS app 仍然死，没有 UI/更新器。
- 而且写 U-Boot 是写整个 `program` 46.9 MB，覆盖 RTOS 头；断电一样会砖。

**判决：◆ 与 compress_pr 恢复无关；不要拿它当兜底。**

### 四条路径对比

| 路径 | 能救 compress_pr？ | 现在可执行？ | 关键前提 | 风险 |
|---|---|---|---|---|
| A. loader1 桩 + SD.DAT | ✅（声称） | ❌ | ROM dump + 桩 + 签名结论 + 写 loader1 + 第二台 | 🔴 |
| B. 硬件编程器 | ✅ | ⚠️ 需拆机 | 认芯片 + 完整 raw dump + 回写验证 | 硬件不可逆 |
| C. 服务模式只读 | ❌ | ✅ 只读 | 无 | 🟢/🟡 |
| D. ROM BACKUP | ❌（只 eep） | ✅ | 无 | 🟢 |
| `.upd` 紧急通道 | ❌ | ⚠️ | app 还能跑 | 🟠 |
| U-Boot SD | ❌ | ❌ | 写 program、第二台 | 🟠/🔴 |

---

## ⑤ 能不能做完整备份（关键）

### 5.1 先把“完整备份”拆成三种

| 类型 | 内容 | 现在能否做 | 用途 |
|---|---|---|---|
| **A. 逻辑固件备份** | loader1/program/compress_pr/eep 组件（官方 UPD 解包） | ✅ 能 | 重建组件、比对版本 |
| **B. 器件/校准备份** | 5 个 eep 区（K/X/F/A/U） | ✅ 能（ROM BACKUP） | 恢复校准/policy |
| **C. 物理 NAND raw dump** | 数据 + OOB + 坏块 + FTL 映射（276,824,064 B 含 OOB） | ❌ **不能**（软件无路径） | 编程器整片回写 |

**对“救砖”而言，关键的是 C，不是 A/B。**
- A 是“官方包里本来就有”的东西；
- B 是“相机自己能导”的校准；
- C 是“这台机器 NAND 上实际长什么样”，只有编程器能读。

### 5.2 逐项现状

| 资产 | 现在有没有 | 怎么来的 | 证据 |
|---|---|---|---|
| loader1 131,072 B | ✅ 有 | 官方 UPD `01_loader1.bin`；payload `bootmon_27_full.bin` 129,024 B | ◆ |
| loader1 的 2 KiB 头 | ✅ 有 | 237：SRAM `0x0840C990`，`0x5C` 可读 | ◆ |
| program 46,923,776 B | ✅ 有 | 官方 UPD `05_program.bin` | ◆ |
| compress_pr 16,777,216 B | ✅ 有 | 官方 UPD `06_compress_pr.bin` | ◆ |
| compress_pr 的**在机载荷** | ⚠️ 可读，未完整 dump | DRAM `0x4_2D0E0000`（见 5.3） | ◆ 四点匹配 |
| eep 5 区 | ✅ 有 | ROM BACKUP 导出的 K/X/F/A/U | ◆ |
| 完整物理 NAND + OOB + FTL | ❌ **没有** | 只能拆机/编程器 | ◇ |
| NAND 型号/封装 | ❌ 未知 | 拆机认芯片 | ○ |

### 5.3 新发现：compress_pr 的压缩载荷**在 DRAM 里有副本**

265 在 `0x4_2D0E0000` 采到的 4 个 32 位字，和 `06_compress_pr.bin` 的载荷（`+0x800`）**逐字相同**：

| 偏移 | DRAM（0x48 实测） | 容器载荷 | 结果 |
|---:|---|---|---|
| +0x000 | `3BBF71FF` | `3BBF71FF` | ✅ |
| +0x004 | `0020D503` | `0020D503` | ✅ |
| +0x040 | `30241100` | `30241100` | ✅ |
| +0x1000 | `121B0070` | `121B0070` | ✅ |

四个独立 32 位字全中（概率约 2⁻¹²⁸），不是巧合。**这说明 loader1 把 14,783,531 B 的 LZ4 载荷放在 `0x4_2D0E0000`，而且在这个采样时刻仍然在。**

这带来一个**组件级备份**路径：

```
0x48 先读 4 B 确认 0x4_2D0E0000 == ff 71 bf 3b
  → 若是，用 EL3 memcpy stub 把 DRAM 载荷分批抄到 SRAM 0x08405000
  → 主机用 0x5C 读 SRAM（250–333 KB/s）
  → 约 14.78 MB，约 1,256 次 SMC（每次 11.7 KB）
  → 按 63 SMC/张照片 ≈ 20 张照片
```

- 这条路径**只读、不写 flash**，最坏是 EL3 fault/挂 core 3，拔电池可恢复。
- 但它是 **○ 未验证**：EL3 memcpy stub 还没在 S5M2X 上跑过（254 的 Stage 0/1 未跑）；SMC 触发/分批/回读都要实测。
- 它备份的是**压缩载荷**，不是 2 KiB 头；头可以从官方 UPD 重建（V2.7 头是 2 KiB，`[0]/[4]` 已知，其余为 0）。
- 它**不能替代 C**：没有 OOB/FTL/坏块信息，不能直接给编程器整片回写。

### 5.4 为什么不能用 `0x48` 直接 dump 14.78 MB

- `0x48` 一次固定 4 B，6 个 USB 操作/帧；实测 240–1246 B/s；每会话约 460 B 就被预算截断（240/242）。
- 14.78 MB ÷ 500 B/s ≈ **8–17 小时**，还要反复重进服务模式；不现实。
- `0x5C` 是 1 KiB/帧、250–333 KB/s，但它只有 32 位地址，够不到 `0x4_2D0E0000`。
- 除非 224 的“32 位 DRAM 别名”探针命中（静态预判 85% 不中）；命中则 `0x5C` 可直接读，约 1 分钟。

### 5.5 结论

> **“完整备份”现在做不到。**
> 能备份的是“逻辑固件 + eep + compress_pr 载荷”；**不能备份的是“物理 NAND + OOB + FTL”**。
> 而对编程器恢复来说，后者才是原料。
> 所以：**在拆机读出完整 raw dump 之前，改 compress_pr 就是一次没有兜底的赌注。**

---

## ⑥ EL3 stub 读 NAND 的可行性（重新评估）

### 6.1 237 的结论回顾

224 B stub（`0x0820C480`）读 4 KiB flash 的结果：`RC=0`，但缓冲全零。237 把根因压成两条：

1. **status 写得太早**：stub 在 `0x0820C4F0` 就写 `w0`，之后还有 27 条指令、派发器、8 条 `ldp`、`eret`；`status=0` 不能证明读成功。
2. **NAND 控制器归 RTOS 所有**：EL3 这份开机期初始化的驱动实例与运行态不一致；控制器“不是 busy”就被当成“传输完成”，ECC 对没搬过的缓冲也会通过 → `rc=0`、`buf` 原样；控制器一忙就等 **7.05 亿次轮询**（5000 ms 名义值因 32 位乘法溢出变成 `705,032,704`），core 3 卡在 EL3（IRQ/FIQ 屏蔽），相机关不了机。

还有一条**可零成本排除**的候选：`dc civac` 刷 `0x08405000–0x08406000`，EL3 是 `M=0,C=0`，这两条 cache 维护没有收益，但一旦总线不支持就 external abort → `0x08204C94` → `b .`。

### 6.2 “读少一点”能不能救？

**部分正确，但不足以单独成立。**

| 读少能解决 | 读少不能解决 |
|---|---|
| 4 KiB 会同时走 bounce（第 1 页）+ 直写 DMA（第 2 页），两页行为不一致；1 页只走 bounce，行为单一 | 705M 次轮询的超时没有变：只要控制器状态不对，1 页也要等分钟级 |
| 数据量小，传输时间短 | 控制器所有权/初始化状态没变；跨世界没有仲裁 |
| 不会触发直写 DMA 的目标地址问题 | 读少仍然会覆写 RTOS 共享的 NAND 命令描述符 `0x084001A8/0x084001C8` |

**真正的结论：**
- 237 的候选 A（控制器争用）**不是“读 4 KiB 太多”造成的**，是“EL3 驱动实例已失效 + RTOS 占着控制器”。读 1 页不会让控制器回到 EL3 的控制下。
- 读 1 页确实能排除“双路径”变量，是值得做的**一次**实验；但它不是“读少就有救”的充分条件。
- 只有 237 §5 的 Stage 0（canary，不碰 NAND）+ Stage 1（1 页、无 cache 操作、先写遥测）**都通过**，才能说“1 页可读”。目前**没有上机跑过**。

### 6.3 如果 1 页能读，全片 dump 现实吗？

- 256 MiB / 2 KiB = 131,072 页；
- 每 SMC 可搬 ~11.7 KB（约 6 页）到 SRAM；63 SMC/张照片 → ~0.74 MB/张；
- 131,072 页 × 2 KiB = 256 MiB → 按 63 SMC/张、每次 11.7 KB 估算，约 **350 张照片**的 SMC 量；如果每次能搬更多（burst），会少一些；
- 另外每次读都要担心 RTOS 同时在用 NAND（录像/回放/写卡），一旦撞上就是分钟级卡死或 RTOS I/O 损坏；
- 这还没算 FTL 逻辑扇区到物理页的映射——`0x0820A978` 读的是逻辑扇区，不是物理页；要 dump “含 OOB 的物理 raw”，还得走更低层的 op 表，工作量和风险都更大。

**判决：即使 1 页实验通过，EL3 NAND read 也只是“能读逻辑扇区”的窄路，不是可靠的整片备份方案。**

### 6.4 更值得做的 EL3 用法：读 DRAM，不读 NAND

254 的 EL3 memcpy stub 走的是 **DRAM 安全/非安全区**，不碰 NAND 控制器：
- 没有控制器争用；
- 没有 705M 轮询；
- 没有 FTL/ECC；
- 只读，最坏挂 core 3，拔电池恢复。

把源地址设成 `0x4_2D0E0000`（compress_pr 载荷），就能做 5.3 的组件级备份。**这比“EL3 读 NAND”安全一个数量级，也更可能先跑通。**

> 注意：254 的 stub 默认带“只允许 `≥0x4_80000000` 安全区”的范围检查；要读 `0x4_2D0E0000`（NS 区）必须先改掉这个检查。EL3 本来就能读 NS 内存，改检查不改变安全性，但要把“允许的源地址白名单”写死，避免误读空洞。

### 6.5 monitor 的 USB-storage 读扇区路径

237 §5.C 提到 `0x08205E08`（USB mass-storage “读扇区”）内部直接 `bl 0x0820A978`，且是 monitor 自己初始化过控制器的完整路径。**但：**
- 240 已证明服务模式 `0x48` 的 handler 在 Linux USB gadget 侧，不在 EL3 monitor；monitor 里没有 USB 设备栈、没有 `cmp #0x9B/#0x48`；
- 没有证据表明零售 S5M2X 暴露“USB 读扇区”命令；
- 外部同 SoC 的 `storage-sectors-0-3` 产物是 `main()` 版本在真机上成功的，不是用户可调的命令。

**判决：○ 不能当作恢复通道。**

---

## ⑦ 分级方案（零风险 → 不可逆）

| 级别 | 动作 | 写什么 | 失败后果 | 可恢复性 | 建议 |
|---|---|---|---|---|---|
| 🟢 零风险 | `0x48` 读已知 DRAM；`0x5C` 读 SRAM；ROM BACKUP；离线 UPD 解包/比对 | 无 | 会话 wedge/重进 | ✅ 断电重来 | 先做 |
| 🟢 零风险 | `0x48` 探 `0x4_2D0E0000` 前 4 B，确认 compress_pr 载荷在不在 | 无 | 同上 | ✅ | 备份前必做 |
| 🟡 低风险 | EL3 memcpy stub 读 DRAM → SRAM（组件级 dump） | 只写 SRAM | 挂 core 3/拔电 | ✅ 断电重来 | 值得做，但需 Stage 0 |
| 🟡 低风险 | 易失 RAM 补丁（模拟器/真机 SRAM） | SRAM/DRAM | 挂死/重启 | ✅ 断电即恢复 | 研究用 |
| 🟡 低-中 | 改 `eep_fix+0x1801A` policy 位 | 128 KiB eep | policy 错/装不了包 | ✅ ROM BACKUP 可回 | 有备份再做 |
| 🟠 中 | 通过 `.upd` 写 `program`（46.9 MB） | program | 覆盖 RTOS 头；断电/半写 → 无 RTOS/无更新器 | ⚠️ 只在 app 还能跑时可用 `.upd` 回滚；断电则无 | 第二台 + E4 |
| 🟠 中 | 写 U-Boot 子镜像（仍写整个 program） | program | 同上 | ⚠️ 同上 | 第二台 |
| 🔴 高 | **写 compress_pr（16 MiB）** | compress_pr | 容器/头坏 → 无 UI/无更新器/无服务模式 | ❌ 软件无；只能编程器 | **唯一机身不做** |
| 🔴 高 | 写 loader1（131 KiB） | loader1 | 连 boot monitor 都没 | ❌ 只能编程器 | 不做 |
| ⚫ 不可逆 | 改 Mask Boot ROM | — | 不可能/无入口 | ❌ | 不做 |

> **注意：`program` 的写入也不是“只写 309 KB”。** U-Boot 在 program 的 `0x1A5C00`，但更新器按整个 46,923,776 B 记录写；写坏开头的 RTOS/头表，loader1 起不来 RTOS，`.upd` 通道也不会存在。278 的 46.9 MB 风险同样适用于“只改 U-Boot”。

### 7.1 推荐的“先读后改”顺序

```
1. 0x48 探 0x4_2D0E0000 前 4 B（零风险）→ 确认载荷在
2. 0x5C 读 0x0840C990 的 2 KiB（零风险）→ loader1 头
3. 0x48 读 0x4_00080100 的 12 B（零风险）→ unpacked/packed/flag
4. ROM BACKUP 导出 K/X/F/A/U（零风险）
5. 离线解包官方 V2.7 UPD，核对 06_compress_pr 与在机载荷
6. 如果要做组件级 dump：EL3 memcpy stub + 0x5C（低风险，需 Stage 0）
7. 如果要写 compress_pr：先拆机读完整物理 raw dump + 编程器回写演练
8. 以上都过，才谈“写 16 MiB”
```

---

## ⑧ 结论：改 compress_pr 的前置条件

### 8.1 四个问题的直接回答

**A. compress_pr 变砖到底能不能恢复？**

- **软件：不能。** 没有用户可达的恢复模式；`.upd` 通道在 compress_pr 里；服务模式依赖完整启动；ROM BACKUP 只导 eep。
- **硬件：能，但前提是“先读后改”。** 用 NAND 编程器读出完整物理 raw dump（含 OOB/FTL），并验证过回写，才能把“写坏”变成可恢复。
- **例外：** 如果 loader1 里已经预装了经验证的 284 B 救援桩 + SD.DAT，并且 ROM 的 SD 路径不验签/能被绕过，才有软件救生艇。**这套东西目前不存在。**

**B. 如果能，怎么恢复？**

- **编程器路线（唯一现实）：**
  1. 拆机认 NAND 芯片（型号/封装）；
  2. 读出完整 raw（数据 + OOB + 坏块 + FTL）；
  3. 至少保存两份，校验 loader1 头、program 表、compress_pr 头；
  4. 写坏后，整片回写同一份 raw；
  5. 开机验证 loader1→RTOS/U-Boot→Linux→UI；
  6. 如果换过芯片/写过别的 dump，重新做逐机校准（eep/kizu/坏点图）。
- **loader1 救援桩路线（未来）：** 桩 → ROM SD 模式 → `SD.DAT` 救生艇 → 干净 RTOS/compress_pr → 官方 `.upd` 刷回。需要 ROM dump、桩代码、签名结论、写 loader1 的通道、第二台机身；**现在不可执行**。
- **返厂：** 松下服务中心可重刷/换主板；成本和时间不可控，但是现实兜底。

**C. 如果不能，有什么前置条件要先满足？**

1. **完整物理 NAND raw dump + 验证过的编程器回写**（最高优先级）；
2. 或者**经验证的 loader1 救援桩 + SD.DAT**（次优先；它依赖“写 loader1 的通道”——编程器，或尚未验证的 `.upd`）；
3. 第二台机身（用于 E4/写坏实验/对照）；
4. 官方 V2.7 UPD（回滚原料）；
5. eep 5 区备份（ROM BACKUP）；
6. UPS/AC 耦合器（写入期间绝不断电）；
7. QEMU 验证（LZ4 重压、长度头、首屏、h1 行为）；
8. 部分包（只写 compress_pr，不写 loader1/program），把范围压到最小；**但“相机接受只含 compress_pr 的部分包”尚未在真机/QEMU 证实**；
9. 接受“最坏情况 = 这台相机报废/返厂”的书面决策。

**D. 在满足前置条件之前，改 compress_pr 是不是不可接受的？**

**是。**
- 在唯一机身上，写坏 compress_pr 的恢复概率 ≈ 0（没有编程器 raw dump 的前提下）；
- h1 是一个功能实验，不值得用一台整机去赌；
- 模拟器可以把“补丁语义”验到很高置信度，但**模拟器不能验证 NAND 写入/断电/FTL**；这两件事必须分开看。

### 8.2 一句话决策树

```
有完整物理 raw dump + 编程器回写验证？
├─ 有 → 可以承担一次“有界风险”的 compress_pr 写入；
│        仍然：第二台 + UPS + 官方 UPD + 部分包 + QEMU 验证
└─ 没有
   ├─ 有经验证的 loader1 救援桩 + SD.DAT？
   │  ├─ 有 → 可以先装桩，再谈写 compress_pr（桩本身也要写 loader1，仍有风险）
   │  └─ 没有 → ★ 不要写 compress_pr
   └─ 只有唯一机身 → 只做只读/易失 RAM 补丁/模拟器
```

---

## ⑨ 未确认的部分

| # | 问题 | 现状 | 怎么补 |
|---:|---|---|---|
| 1 | NAND 芯片型号/封装（TSOP48/BGA/eMMC） | ○ 未知；几何是 2 KiB 页 + 64 B OOB | 拆机认丝印/拍主板 |
| 2 | EL3 1 页 NAND 读是否成功 | ○ 未上机；237 的 Stage 1 没跑 | canary → 1 页，一次会话 |
| 3 | EL3 memcpy 从 `0x4_2D0E0000` dump 14.78 MB | ○ 未上机；stub 未在 S5M2X 跑 | Stage 0 → Stage 1 → 分批 |
| 4 | `0x4_2D0E0000` 载荷是否每次 boot 都在 | ◆ 四点匹配一次；长期是否被 SMU 覆盖未知 | 多点 `0x48` 探针 + 立即 dump |
| 5 | `.upd` 是否验 ECDSA、部分包能否装 | ○ QEMU 未跑通；静态未发现验签 | 改字节包 + QEMU 写页日志 |
| 6 | 服务模式在“部分启动”时是否枚举 | ◇ 证据指向“不枚举”（psm 不起） | 第二台故意坏 compress_pr 实测 |
| 7 | loader1 的 `[desc+8]` 跳过标志能否利用 | ○ 只知道 `0x8201550` 的返回值写到 `[desc+8]` | 反汇编 `0x8201550` + 真机 warm reset 实验 |
| 8 | Boot ROM 是否验 loader1 | ○ 未 dump；GP2 同芯高概率验 | ROM dump / eFuse / 第二台 |
| 9 | `SD.DAT` 是否要签名 | ○ 外部两说冲突 | ROM dump + 第二台 raw SD.DAT 实验 |
| 10 | U-Boot CLI + 自定义 Linux 能否写 NAND | ○ 理论路径；需 UART、mmc、NAND 驱动/FTL | 不推荐；工作量大 |
| 11 | FTL 断电原子性 | ○ 厂商私有；QEMU 不模拟 | 编程器 raw dump 对比 |
| 12 | 真机 crash 行为是否与模拟器一致 | ◇ 模拟器是同一套 RTOS/Linux | 第二台实测 |
| 13 | 松下工厂/服务软件是否有 NAND 读写命令 | ○ 未知；用户侧服务模式没有 | 问维修点/看工厂工具 |

---

## 附录 A · 关键地址/函数速查

| 地址 | 用途 | 证据 |
|---|---|---|
| `0x082020A8` | loader1 `main` | ◆ 反汇编 |
| `0x08202220–0x0820228C` | loader1 加载 compress_pr | ◆ 本报告 |
| `0x08202288` | loader1 读失败 `b .` | ◆ |
| `0x08205E08` | 启动介质读包装（offset,count,buf,dev） | ◆ |
| `0x0820A978` | NAND 读（sector,count,buf） | ◆ 224/237 |
| `0x10F958060` | RTOS LZ4 loader | ◆ 本报告 |
| `0x10F9580CC/0D0` | RTOS 失败 `b .` | ◆ |
| `0x10F9580E0` | LZ4_decompress_safe | ◆ |
| `0x10F938440` | RTOS 启动初始化调用 loader | ◆ |
| `0x4_00080100` | 描述符：[0]=unpacked，[4]=packed，[8]=flag | ◆ |
| `0x4_2D0E0000` | compress_pr 载荷暂存（VA `0x1_2D0E0000`） | ◆ |
| `0x4_1CA36000` | 解压后 app（VA `0x1_1CA36000`） | ◆ |
| `0x11D3BE710` | `.upd` 紧急通道 handler（compress_pr 内） | ◆ 249 |
| `0x11D1750AC` | handler 调用点（RTOS 启动任务） | ◆ 249 |
| `0x0840C990` | loader1 2 KiB 头（SRAM，`0x5C` 可读） | ◆ 237 |
| `0x08405000` | EL3 stub 的 SRAM 缓冲 | ◆ 237/254 |
| `0x0820C480/0x0820C600` | EL3 stub 候选地址 | ◆ 237/254 |
| `0x0820CC2C` | SMC 派发 switch（`0x97FFFE15`） | ◆ 228/237 |

## 附录 B · 产物

```
work/cprrecovery/
  dis_loader1_cpr.txt        loader1 加载 compress_pr 的逐指令
  dis_loader1_nandread.txt   loader1 启动介质读包装
  dis_rtos_loader.txt        RTOS LZ4 loader
  container_header.txt       06_compress_pr 容器结构
  dram_staging_match.txt     DRAM 0x4_2D0E0000 与容器载荷四点匹配
  build_evidence.py          以上产物的生成脚本
  scan_rtos_loader.py        RTOS 常量/加载器扫描（探索用）
  scan_literals.py           RTOS 字面量扫描（探索用）
  parse_program_hdr.py       program 表解析
  dis_loader1_main.py        loader1 main 反汇编
  dis_helpers2.py            loader1 helper 反汇编
  README.md                  产物说明
```

---

*282 完。答案：**软件救不了；硬件编程器能救，但必须在改动前拿到完整物理 raw dump。** 在那之前，compress_pr 的 16 MiB 写入不是“有风险”，是“没有第二次机会”。*
