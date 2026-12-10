# CANON — S5M2X V2.7 拆解基准事实（所有子代理先读这一页）

> 目的：让 7 个子代理在同一套数字上工作，避免“同一个地址三种写法”。
> 本页只收录**已在本机复核过**的事实；每条都给可复查路径。与旧报告冲突时，以本页 + 最新勘误为准，并在 rows.csv 的 evidence 里注明分歧。

---

## 0. 对象与产物

| 项 | 值 |
|---|---|
| 机型 | LUMIX DC-S5M2X，机型码 `MC8223X` |
| 固件 | `fw\S5m2XV27.bin`（179,207,168 B） |
| 版本 | `0x0274` = 2.7.4；构建戳 `02/10 20:19` |
| 解包基线 | `work\unpacked\`（V2.7 全量，含 kernel/uboot/rtos/dtb/rootfs0/rootfs1/others） |
| 主程序明文 | `work\compress_pr_app.bin`（36,160,000 B） |
| 报告索引 | `analysis\INDEX.md`；方向结论 `analysis\topics\INDEX.md` |

---

## 1. UPD 容器（WF01）

| 字段 | 偏移 | 值（V2.7） |
|---|---|---|
| magic | 0x000 | `55 50 44 00`（`UPD\0`） |
| header size / data align | 0x004 / 0x008 | `0x200` / `0x200` |
| model | 0x00C | `MC8223X`（16 B，NUL 填充） |
| version | 0x01C / 0x01E | `0x0274`（两处相同） |
| format | 0x020 | `0x00010004` |
| build stamp | 0x024 | `02/10 20:19` |
| CRC mode | 0x02C | `3` |
| enc mode | 0x034 | `3`（5 轮 AES-128-CBC） |
| data span | 0x03C | `0x0AAE7A00` |
| CRC32 | 0x040 | 覆盖 `file[0x200:]`，**校验通过** |
| `panasonic\0` | 0x200 | 32 B |
| ECDSA P-256 签名 | 0x220 | 64 B；指纹前缀 `6601f80a9b158e0d` |
| 头副本 | 0x2A0 | `header[0x00:0x40]` 原样 |
| first component offset | 0x2E0 | `0x1600` |
| payload bytes | 0x2E4 | `total span - first offset` |
| record count | 0x2E8 | `58` |
| 记录表 | 0x2EC | 58 × 92 B |

记录 92 B 布局：`+0x00` name(12) / `+0x0C` file_offset(u32，绝对位置需 +0x200) / `+0x10` size / `+0x14` logical / `+0x18` flags(2=明文,3=加密) / `+0x1C` SHA-256(明文,32) / `+0x3C` IV(16)。

**58 条 = 4 空 + 11 明文 + 43 加密。** 关键绝对偏移（file_offset+0x200）：

| 组件 | 绝对偏移 | 大小 | 备注 |
|---|---:|---:|---|
| loader1 | 0x1800 | 131,072 | EL3 boot monitor |
| program | 0x21800 | 46,923,776 | 8 子镜像容器 |
| compress_pr | 0x2CE1800 | 16,777,216 | LZ4 → 36,160,000 |
| postboot1_r | 0x3CE1800 | 6,553,600 | LOAD 容器 |
| postboot3_r | 0x4341800 | 8,257,536 | LOAD 容器 |
| postboot5_r | 0x4B41800 | 1,835,008 | LOAD 容器 |
| eep_fix | 0x6221800 | 131,072 | 校准/策略 |
| osdover | 0x6647A00 | 16,252,928 | FDL 字体 |
| osddata | 0x75C7A00 | 18,612,224 | OSD 数据 |
| lut_data | 0x9407A00 | 2,228,224 | 明文 |
| lut2_data | 0x9627A00 | 8,781,824 | 明文 |
| hm_d_nw_1st…7th | 0xA127A00 起 | 各 1,441,792 | VPMN/NanoDet |

> 完整 58 条见 `00-base/rows.csv` 与 `00-base/components.csv`。**不要在报告里写 IV/密钥本体**；IV 可写前 8 B 作为结构证据。

---

## 2. program 容器（WF01/WF02）

- 总大小 46,923,776 B（`0x2CC0000`），SHA-256 `965f7129…46da`。
- `0x000–0x0FF`：8 × 32 B 子镜像表；`0x100–0x1FF` 全 0；数据从 `0x200` 起。
- 无 magic、无版本、无条目数、无内部 checksum、无内部签名。

| # | 名称 | 文件偏移 | 大小 | 加载 PA | 格式 |
|---:|---|---:|---:|---|---|
| 0 | rtos | 0x200 | 1,726,976 | `0x4_0F926000` | raw ARM64，T-Kernel 1.00.01 |
| 1 | linux_entry | 0x1A5C00 | 0 | `0x4_03700000` | 空占位 |
| 2 | uboot | 0x1A5C00 | 309,248 | `0x4_00180000` | ARM64 U-Boot 2019.07 + 0x30 B 头 + 内嵌 FDT |
| 3 | kernel | 0x1F1400 | 5,625,856 | `0x4_00200000` | gzip → 13,834,248 B Image |
| 4 | devicetree | 0x74EC00 | 26,624 | `0x4_01290000` | FDT v17 |
| 5 | rootfs_slram0 | 0x755400 | 3,497,984 | `0x4_012A0000` | squashfs 4.0 LZO 128K |
| 6 | rootfs_slram1 | 0xAAB400 | 19,226,624 | `0x4_016A0000` | squashfs 4.0 LZO 128K |
| 7 | image7 | 0x1D01400 | 303,104 | 0 | u32 地址/值流，目标未定 |

- 最后镜像结束 `0x1D4B400`；其后至 `0x2CC0000` 全 `0xFF`（16,206,848 B）。
- NAND flash 口径（报告 207 更正）：U-Boot `0x225C00`、kernel `0x271400`、rootfs0 `0x7D5400`。

---

## 3. 地址口径（全项目最容易错的地方）

| 对象 | 公式 | 说明 |
|---|---|---|
| app（compress_pr 解压后） | `VA = file + 0x1_1CA36000`；`PA = VA + 0x3_00000000` | file 指 `work/compress_pr_app.bin` |
| RTOS | `VA = file + 0x1_0F926000`；`PA = VA + 0x3_00000000` | file 指 `rtos.bin` |
| EL3 / loader1 | file `0x800` → PA `0x08200000`；`VA = file + 0x081FF800` | loader1 前 0x800 是头 |
| MMIO | 未注明的 `0x0xxxxxxx` = 32 位物理地址，`VA = PA` | 低 4 GiB |
| 36 位地址 | 必须写 `0x1_...` / `0x4_...` | 禁止截成 32 位 |

**DRAM 窗口（报告 251/253/255）**

| 区间 | 大小 | 性质 |
|---|---:|---|
| `0x4_00000000–0x4_7FFFFFFF` | 2 GiB | NS 世界可读（0x48 / `/dev/exmem` 实测） |
| `0x4_80000000–0x4_FFFFFFFF` | 2 GiB | secure 半区，Linux/0x48 不可达 |
| `0x5_00000000–0x5_7FFFFFFF` | 2 GiB | 有应答但读出 F/0 假值 |
| `0x5_80000000–0x6_00000000` | 2 GiB | 无地址解码 |
| 物理总量 | 8 GiB | 2 × 4 GB LPDDR4X-4266（拆机确认） |

**关键加载地址**：U-Boot `0x4_00180000`；kernel gzip `0x4_00200000` → 解压 `0x4_03700000`；DTB `0x4_01290000`；rootfs0 `0x4_012A0000`；rootfs1 `0x4_016A0000`；RTOS `0x4_0F926000`。
**内核 VA**：`_text = 0xffffff8008080000`（KIMAGE_VADDR `0xffffff8008000000` + TEXT_OFFSET `0x80000`）。

---

## 4. 已确认的硬件/软件骨架

| 项 | 结论 | 证据 |
|---|---|---|
| SoC | Socionext SC2006B / Milbeaut M20V（GoPro GP2 "Karine" 同芯） | 126/136 |
| CPU | 4× Cortex-A53；CPU0–2 跑 SMP T-Kernel，CPU3 跑 Linux | 136/236-d |
| RTOS | T-Kernel 1.00.01；508 TCB / 310 TSK / 198 命名任务；146 条 SVC | 236-b/424 |
| Linux | 4.19.124；Image 13,834,248 B；72,706 符号 | 132/137 |
| 内核模块 | 18 个 `.ko`（含 sdd/nvmd/scullp） | 132/137 |
| rootfs | squashfs 4.0 LZO；两份合计 1,533 inode / 712 文件 / 540 链接 / 550 ELF | 132 |
| 传感器 | IMX410 定制版（PDAF 像素）；24 项 SDM、184 条 TG、181 条 ims | 142/323 |
| ISP | 单一共享管线；B2B→B2R→R2Y→CNR→3DNR/WNR→LTM→CC2→gamma→RSZ→JPEGC | 236-g/353 |
| 编码 | HEVC/AVC/ProRes/RCM；4K60 仅 APS-C；FF 1080p60 无 PDAF（h=2） | 144/188/309 |
| 显示 | LCD 960×640；DISP0/1/2 @ `0x16480000/0x16484000/0x16488000` | 385/386/397 |
| 存储 | NAND 256 MiB；SD UHS-II；exFAT；DFS/ipcufs | 137/179/236-j |
| 升级 | UPD 更新器住在 compress_pr；盲刷 `MC8223X.upd`；ECDSA P-256 | 335/338 |
| 恢复边界 | loader1 / program#0 / compress_pr 坏 = 无通道；program#2–7、postboot、eep 可救 | 335/338 |

---

## 5. 现成工件地图（优先复用，别重复造）

| 路径 | 内容 |
|---|---|
| `work/unpacked/kernel/kallsyms.csv` | 72,706 内核符号（地址+类型+名） |
| `work/unpacked/kernel/DRIVER_INVENTORY.md` | 102 KB，逐驱动/寄存器基址 |
| `work/unpacked/kernel/modules/` | 18 个 `.ko` 及反汇编 |
| `work/unpacked/uboot/uboot.dis` | 3.39 MB 全量反汇编 |
| `work/unpacked/uboot/uboot_env.txt` | 22 条环境变量 |
| `work/unpacked/rtos/rtos.dis` | 13.97 MB 全量反汇编 |
| `work/unpacked/rtos/descriptor_objects.csv` | 498 条描述符/对象 |
| `work/unpacked/dtb/devicetree.dts` | 111 节点设备树 |
| `work/unpacked/rootfs0|1/manifest.csv` | 逐文件清单 |
| `work/regtable/REGS.csv` | 741 行视频链寄存器（DISP/MONI/CE-LVDS） |
| `work/rtos/MEM_MAP.csv` | 189 行 RTOS/DRAM 段表 |
| `work/videopipe/01…05*.md` | 传感器/CE/显示/内存/表清单，共 ~6,500 行 |
| `work/chain/CE_CHAIN.md`、`DISP_CHAIN.md` | CE/DISP 调用链 |
| `work/program_decomp/` | program 子镜像、rootfs 树、dfs/psm/ua 反汇编 |
| `analysis/236-a…k` | 上电/RTOS/Linux/CPU/拍照/视频/色彩/性能/存储 11 分册 |
| `analysis/142/152/155/190/353/378` | 传感器表、色彩差分、eep 系数、V-Log、CNR |
| `analysis/284/285/330/351/379/381` | AF/光圈门/对焦逻辑 |
| `analysis/335/338/249/268` | 盲刷/恢复/升级通道 |

---

## 6. 已知坑（先看，省一轮返工）

1. **控制台乱码**：`Get-Content` 输出中文可能显示成 `鈥?`，但文件本身是 UTF-8。用 `read` 工具或 Python `encoding='utf-8'`；不要据此判断文件编码。
2. **旧报告会被勘误**：194 有勘误头；284/285 更正“协同对焦=DFD 判定”的旧说法；207 更正 flash 地址口径。引用前先看报告头的“勘误/更正”。
3. **同名不同义地址**：`0x97B118` 的 eSensorMode gate ≠ `0x10100E0` 的 CE/LVDS init gate；`0x16000Cxx` 是 CE 面积而非 DISP。
4. **VA/PA 混用**：EL3 里全是 PA；RTOS/app 的 `0x1_...` 要 `+0x3_00000000` 才是 PA。
5. **“能启动 ≠ 功能对”**：模拟器没有真实 sensor/ISP/镜头；静态字节命中不等于行为正确。
6. **S9 内容不展开**：只可引用报告号，不写机型码/按键/测试结论。
7. **不要把 `work/` 当只读**：可以写 `analysis/443-data/`，不要改 `work/unpacked/` 原件；需要派生文件放各自 `evidence/`。

---

## 7. 统一术语

- **eSM**：驱动档位号（0–95），96 项表索引。
- **SDM**：传感器驱动模式结构体（24 × 0xC0），按 slot 排。
- **TG**：时序发生器记录（79×16 B 索引 + 78×40 B 记录 + 24×0x378 B 扩展）。
- **ims**：传感器寄存器序列表（181 条 `{reg,val}`）。
- **CE**：Capture Engine，接 LVDS/SLVS-EC。
- **MONI**：CE→DISP 的监视/取景中间层。
- **VdOut**：视频输出格式表（24×44 B）。
- **DFS**：松下文件系统/直通 IO（44 B DIRECT_IO 魔数）。
- **ICC/IPCU**：RTOS↔Linux 核间通信。
- **postboot1–5**：RTOS 空间的后续加载块（LOAD 容器）。
