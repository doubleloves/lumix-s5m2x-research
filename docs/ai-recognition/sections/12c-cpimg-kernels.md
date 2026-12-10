# 12c — Sony AF DSP kernel 的真实位置 / 容器 / 加载路径

> 证据等级：**◆** = 本次逐字节复算、可重复；**◇** = 由 ◆ 数据推断；**○** = 假说/语义未定。
> 只读本地固件，未改任何输入；本文不含密钥/序列号/公网 IP。
> 复算脚本：`drafts/12c/probe_12c.py`、`parse_cpimg.py`、`map_af_kernels.py`、`scan_all_names.py`、`ext2_extract_12c.py`。
> 机器可读证据：`drafts/12c/evidence_12c.json`、`drafts/12c/scan_hits.json`；
> 数据表：`data/cpimg_entries.csv`（668 行）、`data/af_kernel_map.csv`（112 行）。

---

## 0. TL;DR（先给结论）

| # | 结论 | 等级 |
|---|---|---|
| 1 | **AF 跟踪 kernel 的二进制本体不在本包**：6 个 AF 核心名只在“名字表”里出现，nflasha3/8/15 的根文件系统、CPAPP、AV-CAM、CPIMG、SABIN_IDT_CAM 中都没有对应 payload。 | ◆ |
| 2 | **AF1 的 112×32 B 名字块 + 8×64 B 路径块，与 nflasha5 里 SABIN loader 的配置块逐字节相同**（sha256 分别 `c56d2d92…` / `5dc46f11…`）。AF1 是“目录 + 搜索路径”的备份/地区 bank，不是模块容器。 | ◆ |
| 3 | **CPIMG.DAT 是 CP 图形数据库**（`CPIR` v1）：668 条 20 B 记录，668/668 条按 2 B/像素 + 16 B 行对齐闭合（636 条 rows=h、32 条 rows=h+1），无名字、无指令流、无 AF 条目。 | ◆ |
| 4 | **SABIN/IDT_CAM.BIN 是 SABIN DSP 任务 bundle**：167,312 B，7 个任务头（魔数 `3D 00 ?? B0 42 34`），总头 body=0x28C80；文件名/路径/调用方都指向 IDT（人脸/眼检测）相机侧程序，**未见 AF 跟踪证据**。 | ◆/◇ |
| 5 | **nflasha5 是 warm-boot DDR 快照**：里面能直接看到 34 个“已加载”的 SA 模块镜像（含音频/JPEG/AED/BED/FDN/PDN/UDRT/SMOD/DTCF），但**一个 AF 核心模块也没有**；根分区 `/usr/sabin` 只有 38 个文件，其中 5 个是 `sa_*` 容器，展开后恰好 65 个 task 头，与 nflasha15 内 65 个 task 头一一对应，没有“账外”DSP 任务。 | ◆ |
| 6 | **加载模型是两级的**：Linux 侧 SABIN loader 按 8 条路径解析 112 个名字；CPAPP（ARM32）与 AV-CAM（AArch64）都内嵌 SA 程序加载器（`SetSaMMUPageEntry` → `SaProgStartDmac` → `SaStartUp`），并打开 `/usr/sabin/*`。AF 名可以被解析，但**本包没有可解析的文件**。 | ◆/◇ |

**一句话**：AF 的“名字、目录、搜索路径”全在；AF 的“DSP 代码”一个字节都不在本包。
真要做 AF 算法逆向，本包能给的是 **CPAPP 里的 ARM32 IDT/TRK 实现**（`idt_bt_comp`、`idt_seg_*`、`[BT]`/`[SEG]`/`[SMOD]` 参数）和 **IDT 数据字典**（`/usr/sabin/*.bin`），不是那几个 `sa_bayes_tracker.bin`。

---

## 1. 输入、口径与边界

| 项 | 内容 | 等级 |
|---|---|---|
| 全包清点 | `462-data/00-base/tar_members/` 下 **185 个文件** 全扫（名字 + 魔数 + task 头） | ◆ |
| 根文件系统 | nflasha15 = ext2，1,121 文件；`/sabin` 39 个目录项 = 1 目录 + **38 文件** | ◆ |
| AV-CAM 分区 | nflasha3 = FAT12：`/AV-CAM.BIN`、`/SABIN/IDT_CAM.BIN`（167,312 B）等 8 文件 | ◆ |
| CP 分区 | nflasha8 = FAT12：`CPAPP-B.BIN`、`CPIMG.DAT`、`LOADER~1.BIN`、`DGU.BIN`… 10 文件 | ◆ |
| 启动快照 | nflasha5 = `WBI4` 容器；内含 Linux 4.9.337-scel 内核串、DTB、用户态 ELF/页缓存与已加载 DSP 模块（详见 §4.3） | ◆/◇ |
| 未在包内 | nflasha2（Setting）、nflasha6（Jiritsu）、nflasha18（LensData）等分区**不在**本 UPD 包中；不能据此包否定这些分区里另有 AF 文件 | ◆ |

> 说明：Sony 这台机器的 “AF1” 是**地区/语言后缀**，不是 AutoFocus（11c 已用 32 个同型 bank 证明）。本节的 “AF 名” 专指 `sa_bayes_tracker.bin` 这类模块名。

---

## 2. CPIMG.DAT：`CPIR` v1 图形数据库（不是 kernel 容器）

### 2.1 头字段（◆）

文件：`02-partitions/evidence/cp_custom_CPIMG.DAT`，1,739,136 B（0x1A8980），sha256 `3b1ecf5b…b8071b098`。

| off | 字段 | 值 | 解释 | 等级 |
|---|---|---|---|---|
| 0x00 | magic | `CPIR` | 容器魔数 | ◆ |
| 0x04 | version | **1** | 版本 1（<br>CPAPP 里有 `database file version %d.%d` 的打印） | ◆/◇ |
| 0x08 | total size | 0x1A8980 = 1,739,136 | 与文件长**精确相等** | ◆ |
| 0x0C | header size | 0x1C = **28** | 记录表从 0x1C 开始 | ◆ |
| 0x10 | record size | 0x14 = **20** | 每条 20 B | ◆ |
| 0x14 | record count | 0x29C = **668** | 668 条 | ◆ |
| 0x18 | trailer size | 0x14 = **20** | 文件尾恰有 20 B 全零 | ◆/◇ |

> **对既有口径的纠正**：`section.md`/PT-2380~2407 把 0x10/0x14/0x18/0x1C 当作“4 个 u32 索引记录”。本轮复算：0x0C=头长 28，0x10=记录长 20，0x14=**记录数 668**，0x18=尾部 20，记录表从 **0x1C** 起；0x18/0x1C 的“0x14/0x1E00”只是头部最后两个字段，不是两条记录。

### 2.2 记录布局（◆）

固定 20 B，小端：

```
+0  u32  data_size     位图字节数
+4  u16  width
+6  u16  height
+8  u32  flags         实测只有 0 / 3
+12 u16  x
+14 u16  y
+16 u16  dx
+18 u16  dy
```

- 记录表：`0x1C .. 0x344C`（668×20 = 13,360 B），数据池紧接：`0x344C`。
- 数据池：`0x344C .. 0x1A896C`，**Σdata_size = 1,725,728**；`0x344C + 1,725,728 = 0x1A896C`；再加 20 B 尾 = 0x1A8980 = EOF。**逐字节闭合**（◆）。
- **668/668 条**满足 `data_size == align16(width×2) × rows`：其中 **636 条 rows = height**，**32 条 rows = height+1**（这 32 条的 height 全是奇数：41/31/37/27，疑把 inclusive 底坐标写成 height，○）；⇒ 2 B/像素、行按 16 B 对齐的位图（◆）。
- flags 分布：**608 条 = 0**（x/y/dx/dy 全 0），**60 条 = 3**（x/y/dx/dy 非 0，疑似裁剪/放置矩形，○）。
- 最大位图：302×212，128,896 B（第 1 条，数据 @0x524C）。
- 全文件熵 **1.827 bits/B**（位图特征；对比：CPAPP ARM32 代码 ~6+，IDT_CAM 6.58）。

### 2.3 谁读它 / 它是什么（◆）

CPAPP-B.BIN（ARM32，CP 侧 GUI/OSD）在 0x3CF424 处有一组格式字符串，正好是 CPIR 解析器的报错/版本打印：

```
0x3CF424  "CPIR\0\0\0\0[%s]illegal database file(%09llx)"
0x3CF450  "[%s]database file version %d.%d"
0x3CF470  "[%s]create bitmap err %d(ID:%d)"
0x3CF490  "[%s]cannot conv addr(%09llx)"
0x3CF550  "[%s]bmp %d %p"
```

同一区域还有 `cpbmp::Initialize()`、`Bitmap Width Pixel Alignment`、`Bitmap Byte Per Pixel`、`cp/FrameBufferManager/fbm_resource_manager.cpp`、`FbManager SetFrameBuffer*`。

⇒ **CPIMG.DAT 是 CP（OSD/显示）侧的位图数据库**；CPAPP 里确有同一套 `CPIR` 解析/建 bitmap/FrameBuffer 代码（◆ 字符串），但 CPAPP 内未直接出现 `CPIMG.DAT` 文件名，故“打开者/打开方式”仍为 ○。**它不是可执行容器，也没有任何名字字段**。

### 2.4 必答：entry 数 / 名字 / 偏移 / size / arch / AF 相关

| 问 | 答 | 等级 |
|---|---|---|
| 有多少 entry | **668** 条（记录表 0x1C–0x344C） | ◆ |
| 每个 entry 的名字 | **格式本身没有名字字段**；CSV 的 `name` 列是合成 id `img_0000…img_0667`（仅用于引用，不是固件里的真名） | ◆ |
| 偏移 / size | 每条 `data_offset`、`data_size` 已逐条列入 `data/cpimg_entries.csv`（并对齐到数据池） | ◆ |
| arch | **无**（纯位图；全文件无 ARM/Thumb/AArch64 指令指纹、无 `aa0a1391`、无 `3D 00 ?? B0 42 34`） | ◆ |
| 哪些是 AF/跟踪相关 | **0 条**。全文没有 `sa_`、`af`、`track`、`bayes` 等模块名；没有代码段，谈不上 AF 参数/入口 | ◆ |
| 容器类型 | CPIR v1 位图数据库；不是 SA/SP kernel 容器 | ◆ |

> 结论：**“AF DSP kernel 藏在 CPIMG.DAT”这一假设被证伪**。CPIMG 是 OSD 图标/位图库。

---

## 3. `SABIN/IDT_CAM.BIN`：7 个 SABIN DSP 任务的 bundle

### 3.1 身份（◆）

| 项 | 值 |
|---|---|
| 路径 | `nflasha3` FAT12 `/SABIN/IDT_CAM.BIN`（同时是 `02-partitions/evidence/cp_custom_SABIN_IDT_CAM.BIN`） |
| 大小 / sha256 | **167,312 B** / `8c16cc02…40caaef3` |
| 熵 | **6.582 bits/B**（无长 ASCII 串；`[\x20-\x7e]{6,}` 仅 303 处，且都是短字节巧合） |
| 指令指纹 | ARM `bx lr`/`push {…,lr}` 0；Thumb `bx lr` 0；AArch64 `ret` 0；capstone AArch64 首条即非法 ⇒ **不是 ARM/Thumb/AArch64** |
| 容器 | 7 个任务头，魔数 **`3D 00 ?? B0 42 34`**，任务头偏移 `0x0 / 0x980 / 0xE00 / 0x2300 / 0x4300 / 0x5680 / 0x6F00` |

### 3.2 任务头字段（◆ 观测值）

总头（0x0）：

| off | u32 | 说明（◇） |
|---|---|---|
| 0x00 | 0xB03B003D | magic：u16 0x003D + u16 0xB03B（target/ISA 号） |
| 0x04 | 0x001F3442 | `0x3442`="B4" 段 + count/flags 0x1F |
| 0x08 | 0x40100006 | 高半 0x4010（flags/地址段） |
| 0x0C | 0x00000950 | size #1 |
| 0x10 | 0x000002C0 | size #2 |
| 0x14 | 0x00000950 | size #3 |
| 0x18 | **0x00028D90** | **总长 = 文件长 167,312** |
| 0x1C | **0x00028C80** | **body = 总长 − 0x110**（头 0x110） |
| 0x20..0x30 | 0x218 / 0xA0 / 0x7800 / 0xD6D / 0x2B8 / 0x2B7 / 0x2B8 / 0x2B7 | 常量/尺寸对 |
| 0x40 | 0x2000 0x4000 0x6000 0x8800 | 4 个段尺寸候选 |
| 0x50 | 0x0 0x48000 0x48200 0x48100 0x48160 0x49D00 0x3FF80000 0x4825C 0x1F 0x481C0 0x48C08 | 载入地址候选（0x48000–0x49D00 段，DSP 地址空间） |

- `0x110 + 0x28C80 = 0x28D90` 精确闭合 ⇒ 外层头 0x110 B、body 0x28C80 B（◆）。
- 6 个子任务头（0x980…0x6F00）字段同构：`+0x08 = 0x4010_0106/0406/0506/0606/0706/0806`（任务号在低字节族），`+0x0C/+0x10` 各带一组尺寸（0x410/0x1C0、0x14D0/0x1C0、0x1FF0/0x1C0、0x1320/0x1C0、0x1860/0x1C0、0x12F0/0x1C0）⇒ 每任务 0x198 B 量级头 + body（◇）。
- 子任务头附近有 **0x198**（= 408）常量与 **0x20** 常量，疑为头长/对齐（○）。

### 3.3 它和 AF 的关系

- ◇ **按名字/路径/调用方证据，它不是 AF 跟踪 kernel**：没有名字表、没有 `sa_` 串、没有 `bayes/target/linear_phase` 字样；它是单文件、7 任务的 DSP 程序 bundle，位于 AV-CAM 分区的 `/SABIN/` 下。
- ◇ **它是 AF 的上游“被摄体检测”通道**：文件名 `IDT_CAM` = Image Detection / CAMera；CPAPP 的 `IDT_DDL_MINNA`（`fdn_front_dict` / `pdn_dic` / `aed_dic` / `bed_dic` 等）就是人脸/人体检测 DDL，AF 的“人脸/眼部优先”依赖它的输出。
- ○ 它**不产生镜头驱动量**，也不含 AF 搜索/跟踪状态机（这是由“检测 vs 跟踪”的分层推断，不是逐字节证明）。
- ◇ 存放位置：AV-CAM 分区（nflasha3）的 `/SABIN/IDT_CAM.BIN`；AF1 的 Windows 风格备份清单里也出现 `\sabin\idt_cam.bin`（`0110…AF1.bin` 0x156518–0x156AB8 的 9 条清单之一），说明它属于“/sabin 目录需要备份的文件”。

---

## 4. 全盘搜索：AF kernel 到底在不在本包

### 4.1 搜索口径（◆）

1. **精确文件名**：13 个 AF/被摄体相关名，在 185 个文件里逐字节搜（`drafts/12c/scan_all_names.py`）。
2. **SA 模块魔数** `AA 0A 13 91`：全包计数。
3. **SABIN task 魔数** `3D 00 ?? B0 42 34`：全包计数，用来找“没有外层名字的裸 DSP 任务”。
4. **已加载模块**：解析 nflasha5 中所有 `AA 0A 13 91` 头（34 个），对比名字。
5. **根文件系统**：nflasha15 `/sabin` 38 个文件全解包（`ext2_extract_12c.py`），逐文件验魔数/展开 SP 容器。

### 4.2 名字命中（◆）

**只有两类文件命中**：

| 文件类 | 命中 | 位置 |
|---|---|---|
| 32 个 `0110_backup__SYSIPSX-DSLR__LS*_*.bin` 地区 bank（CH89100/CH89101/CX89100/CX89101 × 16 后缀 = 32） | 13 个名字全部命中 | 名字表统一在 **0x65CEC–0x66AEC**（112×32 B） |
| `0700_part_image__dev__nflasha5` | 13 个名字全部命中 | **0x7017C0–0x7025C0**（同一张 112×32 B 表） |

**没有命中**：nflasha15（根文件系统）、nflasha3（AV-CAM）、nflasha8（CP）、CPAPP-B.BIN、AV-CAM.BIN、CPIMG.DAT、SABIN_IDT_CAM.BIN、INITRD/VMLINUX、以及其余任何 tar 成员。

### 4.3 魔数与“账外任务”核对（◆）

| 镜像 | `AA 0A 13 91`（SA 模块） | `3D 00 ?? B0 42 34`（task 头） | 说明 |
|---|---|---|---|
| nflasha15 | **30** | **65** | 30 个模块全在 5 个 `sa_*` 文件里；65 个 task 头也全部由这 5 个文件展开（55+1+7+1+1） |
| nflasha3 | 1 | 8 | 1 个 = AV-CAM 内嵌 `SA_Z_STA`；8 个 = 该 1 个 + IDT_CAM 的 7 个 |
| nflasha8 | 1 | 1 | CPAPP 内嵌 `SA_Z_STA` |
| nflasha5 | **34** | **73** | 已加载/缓存的模块镜像（见 §4.4） |
| CPAPP | 1 | 1 | `SA_Z_STA` @ file 0xA09200（CPAPP VA 0xB11200） |
| AV-CAM | 1 | 1 | `SA_Z_STA` @ file 0x2FC300 |
| IDT_CAM | 0 | 7 | 7 任务 bundle |
| CPIMG | 0 | 0 | 纯位图 |

**关键闭合**：nflasha15 的 65 个 task 头 = 5 个 `sa_*` 文件内的 65 个 task 头；也就是说**根文件系统里没有任何“不属于这 5 个文件”的 DSP 任务镜像**。若某个 AF kernel 以 SABIN task 形式存在于 /usr，必然会产生第 66 个 task 头——没有。

### 4.4 nflasha5 里已加载的 34 个 SA 模块镜像（◆）

> 34 = **26 个唯一模块 + 8 份页缓存副本**（SA_FILL / SA_ROT90 / SA_TEST1 / SA_ZPHD2 / SA_FRC2 / DEFDET 各有 2 份）。下表合并同 id 的副本。

| module id | 内部名（16 B 域前 8 字符） | 载入副本 file offset | 文件来源 |
|---|---|---|---|
| 0xE101 | PR_LPCMD | 0x6BD500 | sa_sabin_mp_zima_post |
| 0x4600 | SA_ZUP__ | 0x8C9800 | sa_sabin_cp_cam_post |
| 0x4000 | SA_FDN__ | 0x16EEF00 | sa_sabin_cp_cam_post |
| 0xDC01 | MN_SAZNR | 0x173A300 | sa_zoom_nr / cp_zima_post |
| 0x4400 | SA_BED__ | 0x1792E00 | sa_sabin_cp_cam_post |
| 0x0600 | SA_FILL_ | 0x18B4500 | cp/mp_cam_post |
| 0x0700 | SA_ROT90 | 0x18B6500 | cp/mp_cam_post |
| 0x6000 | SA_TEST1 | 0x2617100 | cp/mp_cam_post |
| 0x1F00 | SA_ZPHD2 | 0x2AFD200、0x370F200 | sa_sabin_cp_cam_post |
| 0x3100 | SA_DTCF_ | 0x35DAA00 | sa_sabin_cp_cam_post |
| 0x1900 | SA_SMOD_ | 0x3AA9800 | sa_sabin_cp_cam_post |
| 0x1500 | SA_FRC2_ | 0x3FEB400 | cp/mp_cam_post |
| 0x0200 | DEFDET__ | 0x4663600、0x70D6600 | sa_sabin_cp_cam_post |
| 0xD101 | ZM_AACE_ | 0x4A04300 | sa_sabin_mp_zima_post |
| 0x4500 | SA_SHA25 / SA_NV12 | 0x4A45F00 / 0x4A79A00 | mp_cam_post |
| 0x1200 | SA_PCMCC | 0x4AAA800 | mp_cam_post |
| 0x4300 | SA_AED2_ | 0x4C6B100 | sa_sabin_cp_cam_post |
| 0xD701 | ZM_AACD_ | 0x4EAD200 | sa_sabin_mp_zima_post |
| 0x4200 | SA_PDN__ | 0x5026300 | sa_sabin_cp_cam_post |
| 0x3E00 | SA_AED__ | 0x5104600 | sa_sabin_cp_cam_post |
| 0x4100 | SA_DNB__ | 0x525AC00 | sa_sabin_cp_cam_post |
| 0xDD01 | ZM_A3E__ | 0x54E3100 | sa_sabin_mp_zima_post |
| 0x3F00 | SA_UDRT_ | 0x54E7C00 | sa_sabin_cp_cam_post |
| 0xE001 | PR_LPCME | 0x6097100 | sa_sabin_mp_zima_post |
| 0x3B00 | SA_STPL_ | 0xC0D0100 | sa_sabin_cp_cam_post |

- **没有** `SA_LINPH` / `SA_BAYES` / `SA_TGTAREA` / `SA_DMAF` / `SA_DFDET` / `SA_SEG` / `SA_ZHITOMI` 之类。（◆）
- 其中 2 个 offset（0xAFD200/0x370F200）疑似同一模块的两份页缓存副本；不影响结论。

### 4.5 必答：6 个 AF 核心名逐条

| AF1 idx | 名字 | AF1 偏移 | nflasha5 目录偏移 | `/usr/sabin` | payload | 结论 |
|---|---|---|---|---|---|---|
| 10 | `sa_linear_phase.bin` | 0x65E2C | 0x701900 | 无 | 无 | **不在本包** |
| 32 | `sa_dm_af_dirdet.bin` | 0x660EC | 0x701BC0 | 无 | 无 | **不在本包** |
| 35 | `sa_bayes_tracker_edge.bin` | 0x6614C | 0x701C20 | 无 | 无 | **不在本包** |
| 52 | `sa_dm_af_movie.bin` | 0x6636C | 0x701E40 | 无 | 无 | **不在本包** |
| 60 | `sa_bayes_tracker.bin` | 0x6646C | 0x701F40 | 无 | 无 | **不在本包** |
| 72 | `sa_target_area_tracker.bin` | 0x665EC | 0x7020C0 | 无 | 无 | **不在本包** |

补充：与 AF 相关但非核心的 7 个：

| idx | 名字 | 状态 | 说明 |
|---|---|---|---|
| 25 | `sa_dfdet.bin` | 名字-only | 疑“defocus detection”，与 AF 相关但未加载、无文件（○） |
| 31 | `sa_seg.bin` | 名字-only | 分割；CPAPP 有 `idt_seg_*`/`[SEG]` 回调，但 DSP 模块不在（◆） |
| 47 | `sa_sftfcs.bin` | 名字-only | 无 |
| 48 | `sa_smod.bin` | **功能在** | 无独立文件；`SA_SMOD`（id 0x1900）在 `sa_sabin_cp_cam_post.bin` 内，nflasha5 已加载 @0x3AA9800 |
| 49 | `sa_star.bin` | 名字-only | 无 |
| 55 | `sa_zhitomi.bin` | 名字-only | “hitomi”=瞳孔/眼，疑眼部检测；无 payload（○） |
| 71 | `sa_dtcf.bin` | **功能在** | 无独立文件；`SA_DTCF`（id 0x3100）在 `sa_sabin_cp_cam_post.bin` 内，nflasha5 已加载 @0x35DAA00 |

---

## 5. AF1 112 个名字 ↔ CPIMG / SABIN / rootfs 的对应关系

### 5.1 名字表身份（◆）

- AF1：112 条 × 32 B @0x65CEC，sha256 **`c56d2d92535306ad7308c9d360446acfed649746734f58fc80d75eb0575793e1`**。
- nflasha5：112 条 × 32 B @0x7017C0，sha256 **完全相同**；逐条、同序（112/112 全等）。
- AF1 8×64 B 路径表 @0x66FB0，sha256 **`5dc46f11726fea0abadfb5579a132cc2a322ca7586678f85db7d52604361d1b3`**；
  nflasha5 同表 @0x7015C0，**逐字节相同**（512 B 全等）。
- 名字表唯一性：112 条中 **110 个唯一**，`sa_integenc.bin` 出现 2 次（idx 6、13）。

⇒ AF1 = 一份“**SABIN 模块目录 + 8 条搜索路径**”的地区/备份副本；它的目录块就是 Linux 侧 loader 的目录块。**它不是模块容器，不含 payload**（11c §3 的三条反证仍成立，本节再补一条：目录块与运行时 loader 数据逐字节相同）。

### 5.2 112 名在文件系统中的落点（◆）

| 类别 | 数量 | 明细 |
|---|---|---|
| 有独立文件（`/usr/sabin`） | **5** | `sa_zoom_nr.bin`(104,448)、`sa_sabin_mp_cam_post.bin`(53,504)、`sa_sabin_mp_zima_post.bin`(1,660,416)、`sa_sabin_cp_cam_post.bin`(1,952,512)、`sa_sabin_cp_zima_post.bin`(104,704) |
| 无独立文件、但功能在 bundle 内 | 2（本报告口径） | `sa_smod.bin`→`SA_SMOD`、`sa_dtcf.bin`→`SA_DTCF`（都在 cp_cam_post 内） |
| 只有名字 | **105** | 其余全部 |
| 在 CPIMG 内 | **0** | CPIMG 无名字、无条目映射 |
| 在 `SABIN_IDT_CAM.BIN` 内 | **0** | 该文件无名字表；是 7 任务 bundle |

> 注：`/usr/sabin` 另有 33 个不在 112 名表里的文件（AED/BED/FDN/PDN/UDRT 字典、`dcv_psf_table_*`、`spica_cetus_*`、`star_kernel_param` 等）。它们与 112 名表是**两套命名体系**：前者是“数据/字典”，后者是“可加载模块名”。

**映射结论**：AF1 名 → CPIMG entry：**不存在**（CPIMG 无名字字段、无索引关联）；AF1 名 → `SABIN_IDT_CAM.BIN`：**0 条**（该文件无名字表）；AF1 名 → rootfs：**5 条有独立文件 + 2 条功能在 bundle 内 + 105 条只有名字**。

### 5.3 逐名映射

见 `data/af_kernel_map.csv`（112 行，列：`af1_idx, af1_name_offset, name, category, catalog_idx, catalog_offset, usr_sabin_present, usr_sabin_size, loaded_in_nflasha5, loaded_module, exists, real_location, verdict, evidence`）。

---

## 6. 加载路径：谁把 kernel 放进去、放到哪

### 6.1 装载链：名字解析（Linux）+ 程序 DMA/MMU（CPAPP/AV-CAM）

**(A) Linux 侧 SABIN loader（AArch64 用户态）**

- 证据：nflasha5（warm-boot DDR 快照）在 **0x7015C0** 有 8×64 B 路径表、**0x7017C0** 有 112×32 B 名字表；两表的 sha256 与 AF1 备份块完全相同（§5.1）。
- 路径顺序（= 解析顺序）：

```
0 /usr/sabin/
1 /system/sabin/
2 /system/lensbin_lensproperty/
3 /usr/
4 /usr/share/startbinary/
5 /usr/share/dspbin-mag/
6 /setting/
7 /usr/sabin/          (重复)
```

- 语义（◇）：loader 按名字表逐项在上述目录中查找并加载；`/usr/share/dspbin-mag/` 是专门的 “dspbin” 目录（本包 rootfs 里不存在该目录）。
- **这个 loader 不在 nflasha15 rootfs 里**：nflasha15 全盘搜 `usr/sabin` = **0 命中**（它只有 `/sabin` 目录名，不存 `/usr/sabin/` 字符串）；该目录块只存在于 nflasha5 → 它是 **warm-boot 侧用户态**的组件（◆）。
- 该 loader 的宿主文件/进程名未在本轮定位（○）：目录块前后是用户态页缓存（`/usr/lib/lib*.so`、`.shstrtab`、`0x7FA9…` 用户 VA），最多只能说“AArch64 Linux 用户态”。**没有**在 CPAPP（ARM32）里找到这张 8 路径表（CPAPP 只有 33 条显式 `/usr/sabin/…` 文件路径，没有 `/system/sabin/` / `dspbin-mag`）。

**(B) SA program loader（CPAPP / AV-CAM 内嵌，◆）**

- **两个大固件都带同一套 SA 加载器符号**（字符串级证据，函数名即为日志/断言标签）：

| 符号 | CPAPP-B.BIN (ARM32) | AV-CAM.BIN (AArch64) | 语义（◇） |
|---|---|---|---|
| `SetSaMMUPageEntry` | 0x18CD80、0x403A34 | 0x43FB48 | 把物理页映射进 **SA MMU** |
| `SaDumpParamSub` | 0x4043D8 | 0x43FB5A | 参数 dump |
| `SaProgStartDmac` | 0x404B0C | 0x43FB9F | **DMA 启动 SA 程序** |
| `SaStartUp` | 0x404F94 | 0x43FBAF | SA 启动 |
| `RsdStartUp` | 0x405100 | 0x43FBB9 | RSD 启动 |
| `MakeZimaStartUp` | 0x405AF0 | 0x43FBD6 | 构造 ZIMA 启动参数 |

- CPAPP 与 AV-CAM 都出现 `/usr/sabin/sa_sabin_cp_cam_post.bin`（CPAPP 0x40478C；AV-CAM 0x43FB7B）⇒ **“读文件 → 设 SA MMU → DMA 启动程序”** 是实际加载链。（◆ 字符串；◇ 调用顺序）
- CPAPP 另有 `dgi_idt_sa_init`、`dgi_idt_sa_conv_phys64_to_mmu`、`ddl_saSetBandWidth`、`ddl_saCalcStart()`、`ddl_saCalcCancel:%d`，以及 `[IDT_DDL_MINNA] work_buffer_ddr_ : 0x%016llx` / `work_buffer_esram_ : 0x%016llx`。
- 计算回收侧：`idt_bt_comp`、`idt_seg_comp`、`idt_smod_comp`、`idt_pmv_comp`、`idt_cf_comp`、`idt_face_*`。
- CPAPP 内嵌 **`SA_Z_STA` / `ZIMA_STA`** 启动任务（file 0xA09200，魔数 `AA 0A 13 91`，task 头 @0xA09300）⇒ 至少“SA 引擎启动模块”是随 CPAPP 一起进来的。

**(C) 结论：两级加载 = 名字解析（Linux）+ 程序 DMA/MMU（CPAPP/AV-CAM）**（◆/◇）

- 名字解析：8 条路径 + 112 名表（§6.1A），负责“按名找到文件”。
- 程序加载：`SetSaMMUPageEntry` 建映射 → `SaProgStartDmac` DMA 搬程序 → `SaStartUp` / `MakeZimaStartUp` 启动（§6.1B）。
- 这两级都**没有** AF 核心模块可加载（本包无文件）。

### 6.2 放到哪（内存/地址）

- 加载器先 `SetSaMMUPageEntry` 把 payload 的物理页映射进 **SA MMU**，再 `SaProgStartDmac` 用 DMA 把程序搬进 SA 侧存储（◆ 符号证据；◇ 顺序）。
- SABIN task 头里有 **载入地址族常量**：IDT_CAM 0x0 头 `0x48000 / 0x48200 / 0x48100 / 0x48160 / 0x49D00`；6 个子任务头 `0x4010_0106…0806`（◇ 地址/段号）。
- `sa_sabin_cp_cam_post.bin` 的 SP 容器描述符（file 0x800 起）出现 **`0x03382200` / `0x033F4000` 形式的 DDR 地址**（◇ 载入目的地址，和 CPAPP 的 `work_buffer_ddr_` 日志一致）。
- CPAPP 日志明确区分 `work_buffer_ddr_` 与 `work_buffer_esram_` ⇒ 工作缓冲跨 **DDR + ESRAM**（◆ 字符串，◇ 具体分区）。
- 结论（◇）：SA kernel 本体进 **DSP 的 IRAM/ESRAM**，工作区/大表进 **DDR carveout（0x03xxxxxx 段）**；不是 Linux 进程地址空间。

### 6.3 AF kernel 的加载者是谁

- 按目录解析规则，AF 名应由 **(A) Linux SABIN loader** 在 8 条路径中查找并下发；**(B) CPAPP/AV-CAM** 只显式打开各自清单里的 IDT/SA 文件。
- 但本包中 8 条路径下都没有这 6 个文件（nflasha15 `/sabin` 只有 5 个 `sa_*`；`/system`、`/usr/share/dspbin-mag`、`/setting` 在 nflasha15 里不存在/未提供）⇒ **AF kernel 在本包内不可加载**。
- 可能来源（○，本包无法证实）：nflasha2 Setting / nflasha6 Jiritsu / nflasha18 LensData 等未包含分区，或设备出厂时写入的 `/system/sabin`、`/usr/share/dspbin-mag`。

---

## 7. 可挖性评估（若拿到 AF payload）

### 7.1 架构

| 检验 | 结果 | 等级 |
|---|---|---|
| ARM32 `bx lr` (`1E FF 2F E1`) | SA 模块/IDT_CAM 中 **0** | ◆ |
| Thumb `bx lr` (`70 47`) | IDT_CAM 0；1.95 MB 的 cp_cam_post 仅 24 个、zoom 仅 1 个（纯字节巧合，无函数结构） | ◆ |
| AArch64 `ret` (`C0 03 5F D6`) | 0 | ◆ |
| capstone AArch64 | 首条即非法（`udf`/停止） | ◆ |
| 16-bit 码流统计 | SA 模块与 IDT_CAM 共享高字节分布（0x00/0xFF/0x1B/0x90/0x15/0x1E），且都有大量 64 B 零填充 | ◆/◇ |
| 结论 | **Sony 自研 SABIN DSP 的 16-bit 指令流**（不是 CEVA、不是 ARM、不是公开 ISA）；精确 ISA 未定 | ○/◇ |

### 7.2 压缩/加密

- 无 gzip（`1F 8B 08`）、zlib、LZ4、squashfs、ELF 头；**码密集区熵 6.28–6.58**（cp_cam_post 6.452、mp_cam_post 6.279、IDT_CAM 6.582），部分 bundle 因大量零填充整体熵只有 2.86–3.77（mp_zima_post 2.855、cp_zima_post 3.771、zoom 3.768）；IDT_CAM 有 2,095 段 ≥64 B 的零填充 ⇒ **按明文代码+数据看待**（◆ 无已知压缩魔数；◇ 未加密）。
- 模块/任务头里的 size 字段与文件长精确闭合（IDT_CAM `0x28D90` = 167,312 = 文件长；zoom 任务头 @0x100，总长字段 `0x196F0`，`0x100 + 0x196F0 = 0x197F0`，距 EOF 仅 16 B）⇒ 可直接按 size 切分（◆）。

### 7.3 入口

- 外层 SA 头：`AA 0A 13 91`，+0x04 ver=7，+0x06 0x50/0x80，+0x08 module id，+0x14/+0x44 两个 16 B 名字域；**task 头相对模块起点实测 +0x100（zoom、cp_cam 子模块）或 +0x200（mp_cam 子模块）**。
- task 头：`3D 00 ?? B0 42 34`，含总长/body 长/段尺寸/载入地址族。
- 入口偏移：**尚未闭合**（○）。下一步用 loader 的 task-header parser 反推字段；或对 IDT_CAM 的 7 个任务逐个按 header size 切分后做线性反汇编。

### 7.4 建议的下一步（按性价比）

1. **先别再找 AF payload**：本包已闭合“不在”。要拿 payload，只能从设备 `/system/sabin`、`/usr/share/dspbin-mag` 只读导出，或找含 nflasha2/6/18 的完整 UPD。
2. **AF 的 TRK 框架/参数先打 CPAPP**：`idt_bt_comp` / `idt_seg_process_start` / `idt_smod_comp` 是 ARM32 Thumb-2，配套 `[BT]`/`[SEG]`/`[SMOD]` 参数日志（bayes_map_level、gaussian_map_level、af_rect_thres、lost_phase_flag、conf_change_rate…）。注意：`*_comp` 更像**计算完成回调**（`ddl_saCalcStart` 是下发），真正重计算若在 SA 引擎，则仍需缺失的 DSP 内核；先把“ARM 侧状态机 + 参数”挖出来，能确定哪些量是 DSP 返回、哪些是 CPU 算的。
3. **先反 `SaProgStartDmac` / `SetSaMMUPageEntry`**：这两个函数（CPAPP 0x404B0C/0x403A34，AV-CAM 0x43FB9F/0x43FB48 附近的字符串交叉引用）就是 task header 的 parser/loader；从它们的入参可推出 `0x218/0x198/0x7800/0xD6D/0x2B8` 字段语义与入口。比盲拆 DSP 码便宜得多。
4. **IDT 数据字典**：`/usr/sabin/{aed,bed,fdn,pdn,udrt}_dic*.bin` 已解包（38 文件），是 AED/BED/FDN/PDN/UDRT 内核的权重/阈值；配合 `sa_sabin_*_post.bin` 的 30 个子模块可做“检测→跟踪”数据流复原。
5. **若拿到 AF payload**：按 `AA0A1391` 外层头 + `3D00??B04234` task 头切分；先用 `strings`/熵/零填充定界，再找 SABIN ISA 工具链（Sony CE Linux 14.0.1.0 同期）；没有工具链时只能做“数据流/常量表”级分析。

---

## 8. 未决（按价值排序）

| # | 未决 | 现状 | 下一步 |
|---|---|---|---|
| 1 | Linux SABIN loader 的宿主文件/进程名 | 只知是 AArch64 用户态，目录块在 nflasha5 0x7015C0 | 在该页缓存附近找 soname/`DT_NEEDED`；或在 nflasha15 找引用该目录块的 ELF |
| 2 | AF 名在实机上的真实路径 | 8 条路径中 `/system/sabin`、`/usr/share/dspbin-mag` 本包不存在 | 实机只读 `ls`；或完整分区包 |
| 3 | `SABIN_IDT_CAM.BIN` 7 任务的具体分工 | 6 小 1 大，字段同构 | 按 task header 切分 + 与 CPAPP IDT_DDL 调用点对齐 |
| 4 | SA task 头字段（0x218/0x198/0x7800/0xD6D/0x2B8…）语义 | 仅统计闭合 | 找 loader parser 代码（Linux 或 CPAPP）反推 |
| 5 | `sa_dfdet` / `sa_zhitomi` / `sa_sftfcs` / `sa_star` 的 AF 相关性 | 仅名字（○） | 若拿到 payload，看常量/接口；否则保持 ○ |
| 6 | CPIMG flags=3 的 x/y/dx/dy 语义 | 60 条非零，疑似裁剪/放置矩形 | 与 CPAPP cpbmp 的 Draw 调用点对齐 |
| 7 | CPIMG 32 条 `rows=h+1` 记录 | 已解释：`size=align16(w×2)×(h+1)`，32 条的 h 均为奇数（疑 inclusive y 坐标） | 低优先；如做绘制器可验证 |

---

## 9. 复算清单

```
drafts/12c/
  probe_12c.py           # 全量证据 → drafts/12c/evidence_12c.json
  parse_cpimg.py         # CPIMG → data/cpimg_entries.csv (668 行)
  map_af_kernels.py      # AF1/112 名 → data/af_kernel_map.csv (112 行)
  scan_all_names.py      # 185 文件全扫 → drafts/12c/scan_hits.json
  ext2_extract_12c.py    # nflasha15 /sabin 38 文件 → work/12c/
  evidence_12c.json      # 本报告引用的全部数字/哈希
  scan_hits.json         # 名字/魔数命中清单
```

运行：

```
.venv/Scripts/python.exe drafts/12c/probe_12c.py
.venv/Scripts/python.exe drafts/12c/ext2_extract_12c.py
.venv/Scripts/python.exe drafts/12c/parse_cpimg.py
.venv/Scripts/python.exe drafts/12c/map_af_kernels.py
.venv/Scripts/python.exe drafts/12c/scan_all_names.py
```

**未改动任何固件/相机文件；只在 `analysis\AI识别全景\` 下写入。**
