# 452 · 持久化「插 SD 从 SD 起，不插从 NAND 起」施工方案

> 日期：2026-12-07
> 对象：Panasonic DC-S5M2X（MC8223X）V2.7
> 性质：**遍历全库后的只读方案设计**。本次没有连接相机、没有写 NAND、没有刷任何 `.upd`。
> 依据报告：63 / 225 / 262b / 268 / 278 / 291 / 295 / 329 / 335 / 338 / 341 / 350 / 440 / 443 / 444 / 447 / 449 / 411；
> `topics/boot-firmware/docs/01-启动链与可恢复边界.md` / `02-UPD格式与验签.md` / `03-SD启动与盲刷路线.md`；
> `work/upd_tools/README.md`、`work/sdbootmaster/第二台机身操作单.md`、`HANDOVER/PRE-CHANGE-CHECKLIST.md`。
> 修订：2026-12-07 追加 **§⑤ 盲刷完整教程**（触发 / policy / 打包 / 刷写 / 回滚），原 §⑤~§⑩ 顺延为 §⑥~§⑪。
> 证据等级：◆ 直接证据（字节/指令/QEMU/真机读回）｜◇ 强推断｜○ 未验证。
> 合规：不含密钥、签名字节、序列号；S9 只引用结论；**本方案不上传公开仓库**（涉及验签旁路路径）。

---

## ⓪ 先说清楚：这个方案能做和不能做什么

用户的字面目标是：**持久化**的「插 SD 卡 → 从 SD 启动系统（卡上有系统时）；不插 → 从 NAND 启动」。

### ✅ 能做到的（本方案）

把 **U-Boot（`program` #2）** 改一次并写进 NAND，从此每次冷启动：

```
插卡且卡上有 KERNEL.BIN + DTB.BI  →  Linux 内核/DTB 从 SD 启动
无卡 / 卡上没系统 / 读失败          →  原样走 NAND 预载路径（开机不受影响）
```

这是**真持久化**：改动落在 NAND，掉电、拔电池、换卡都不丢。

### ❌ 做不到的（必须说清，别误判交付物）

**换不了相机本身的「系统」**。相机 UI、ISP、对焦、录像、菜单都在 `compress_pr`（36 MB，跑在 core0–2）；
U-Boot 是 core3 上、由 `compress_pr` 用 `CPU_ON(3)` 拉起来的，**太晚了**，换不了 `compress_pr`（295 §⑤）。

- 本方案换的是 **Linux 那一半**（kernel + DTB），rootfs/RTOS/compress_pr 仍在 NAND。
- 若要「整机从 SD 跑」，只有改 loader1 一条路，而 loader1 是**单向门**（写坏无软件恢复）。
  在没拿到 ROM dump / 编程器 / 第二台机身之前，**不做**。

> 如果用户的「系统」= Linux 系统（能跑自己的内核/模块，之后从 SD 加载 patch），本方案正好；
> 如果「系统」= 相机固件整体，本方案只能算第一步，后面还需改 loader1，另立方案。

---

## ① 历史结论清单（按铁律第 0/1 步，三组关键词全库遍历后）

| 症状/地址/函数名 | 历史结论 | 已证伪? | 与本例异同 |
|---|---|---|---|
| SD 启动全路径 | 295：零售机「NAND 一字节不改 + 全系统 SD」做不到；BootROM 锁 Mode 7，loader1 在 NAND 且不读 SD | 否，仍成立 | 本例**接受写 NAND**，所以落在 U-Boot 路线 |
| `program` #2 U-Boot | `program+0x1A5C00`，309,248 B（604×512），NAND logical `0x225C00`，load `0x4_00180000`（443/444/225） | 否 | 唯一要改的 NAND 区域 |
| `bootcmd` 原厂 | `unzip 0x400200000 0x403700000; booti 0x403700000 - 0x401290000`，71 B 含 NUL（262b/444） | 否 | 要替换成 SD 优先脚本 |
| `bootdelay=-2` / `distro_bootcmd` / `boot_targets=mmc0 mmc1` | 225 §5.3：`himport_r` 双 NUL 提前终止，**只有 `bootcmd` 是运行期 env**，其余是死文本 | 否 | **不要去改 bootdelay 文本**；逻辑只能写进 `bootcmd`，或改 `0xDABC` 代码开 3 s 窗口 |
| FDT 两个 mmc 节点 | 镜像内 FDT `0x4B314` / `0x4B390`，`disabled\0` → `okay\0`（实际各 8 B diff）；只改这个不够，必须同时改 `bootcmd`（225 §5.2 / 262b §3.1） | 否 | 两处都要改 |
| `fatload` 地址 | 225 §5.4：**`0x400200000` 在 `bi_dram` 外，LMB 必然拒绝**（`** Reading file would overwrite reserved memory **`）。正确地址 `0x404000000` / `0x40C000000` | 否 | 这是"补丁加上了却没生效"的头号坑，必须避 |
| min2 补丁 | 264 B diff（16 B FDT + 248 B env），双槽 `for d in 0 1` + NAND 回退，QEMU 已到 `Starting kernel`（262b/268/278） | 否 | 逻辑骨架直接用它 |
| 扩展 `/memory` 到 215 MiB | 225 §5.8 可用但 `arch_fixup_fdt()` 会把 215 MiB 写进 Linux DTB，可能撞 carveout | 被降级，不推荐 | **不改**，用改加载地址方案 |
| SD 时钟门 | `0xD1500A0`(CLKSTOP1) / `0xD150000`(CLKSEL1)；开=`2<<N`；loader1/U-Boot 都不写；QEMU 把 `0xD150000` 当 doorbell RAM，**QEMU 通过≠真机开时钟**（291 §2.7 / 338 §1.2） | 「必须补丁」被降级为「保险」 | 生产包带 `gate_clk`（455 B），先读门再定 |
| 门默认状态读取 | 291/338 建议 `0x48` 读 `0xD1500A0`；**350 实测低地址 MMIO 用 `0x48` 会 Pipe error** | 291 的建议被 350 修正 | 门状态改由 U-Boot `md.l` 打印或 DRAM 缓存读，不要硬读 MMIO |
| 持久化通道 M 路 | 338：`policy=1`（`eep_fix+0x1801A`）时盲刷与菜单更新共用引擎、共用验签函数，验签函数里 policy==1 跳过 ECDSA；但要走 CRC32 + 逐组件 SHA-256 + 版本门 | 否（真机未动态验证） | 唯一可落地的持久写入方式；**菜单更新优先于盲刷**（350 §5） |
| 子范围 `program` 记录 | 77 证明 `logical` 字段被信任；338 已构建 309 KB 子范围包；**引擎是否接受子范围 `size` 未验证** | ○ 未验证 | 先跑 S0'（1,536 B lens_hist）再谈 309 KB |
| 边界块共享 | U-Boot 起点 `0x1A5C00` 与 RTOS 尾同块（相对块13/绝对17），终点 `0x1F1400` 与 kernel 头同块（相对15/绝对19） | 否 | 写完成可救；**断电在边界块可能硬砖** |
| 恢复边界 | loader1 / program#0(rtos) / compress_pr / program 头坏 = 无软件恢复；program #2~#7 / postboot / eep = 官方盲刷能救（335/338） | 否 | 本例只写 #2，**在可救范围内** |
| 回滚 | 官方 V2.7 全包改名 `MC8223X.upd` 盲刷可回；policy 0/1 都能刷回（338 §5.1.5） | 否 | 每次刷前必须备好 |
| `MC8223Xe.upd`（mode=3） | 338：引擎 `0x7D151C` `mode==3 → 0x80000064`，大概率被拒；即使被拒也不要制造这个变量 | 「危险」被改写为「静态会被拒」 | **绝对不用** |
| Z 路（DRAM + warm boot） | 297/303/331：补丁只在 DRAM、几小时窗口、拔电池恢复；350 补充：`load_uboot` 有 marker 跳过，真正开关是 `[0xD154044] bit3`；M 路冷启动必然成立 | 部分修正 | Z 只做**验证**，不做交付 |
| 服务模式 `0x4A` | 440：真机 P0/P1/P2/P3 全 PASS，4 B / 36 位 PA 直接写 DRAM，比 EL3 桩稳 | 否，真机已验 | Z 路验证可改用 `0x4A`，省掉 EL3 安装 |
| booti 入口 | 447/446/443：`0x4_0368_0000`（Panasonic GPL U-Boot `force_reloc=false` + `text_offset=0x80000`），旧记 `0x4_0378_0000` 已勘误 | 旧值已证伪 | 只影响日志判读，不动 bootcmd 文本 |
| `uboot_sd_fixed.bin` 哈希 | `e47a2c3f…`，与原版差 1,989 B，全在 env/FDT 三区段，意外 diff 0（262b） | 否 | 本次复核本地哈希一致 |
| 方法学 | 411：地址五列（file/VA/PA/基址）、三态判据（没触发/触发没生效/生效被清）、一次性状态、没现象≠没生效 | 否 | 写观测表时逐条对照 |

---

## ② 运行机制模型（谁写 → 写哪 → 何时 → 谁读 → 何时）

```
冷启动
  └─ BootROM @Mode7：读 NAND block0 → loader1 → 0x08200000
       └─ loader1：DDR 训练 → 读 program 表 + compress_pr → 预载五件套到 DRAM
            ├─ 预载 U-Boot 到 0x4_00180000（原样从 program #2 来）
            └─ 启动 RTOS(core0-2)
                 └─ RTOS LZ4 解压 compress_pr → 0x4_1CA36000 并运行
                      └─ compress_pr 读 program 表 → CPU_ON(3, U-Boot entry, DTB)
                           └─ U-Boot(core3) 执行 bootcmd   ★本方案改这里
                                ├─ mw.l 开 SD 时钟门
                                ├─ for d in 0 1: mmc dev d
                                │    └─ fatload KERNEL.BIN → unzip → fatload DTB.BI → booti
                                │         （成功就进 Linux，不再往下走）
                                └─ 回退：unzip 0x400200000 → booti ... 0x401290000
                                     （loader1 预载的原厂 kernel/DTB）
```

| 值 | 谁写 | 写哪 | 何时 | 谁读 | 何时 |
|---|---|---|---|---|---|
| U-Boot 镜像 | loader1（从 NAND program #2） | `0x4_00180000` | 每次冷启动，早于 RTOS | compress_pr → CPU_ON(3) | RTOS 起来后 |
| `bootcmd` | U-Boot 编译期 default_environment（在镜像 `0x35058`） | 镜像内 | 构建时 | `himport_r` → `main_loop` | U-Boot autoboot |
| mmc 节点 status | 镜像内嵌 FDT `0x4B314/0x4B390` | 同上 | 构建时 | U-Boot DM `lists_bind_fdt` | `mmc dev` 之前 |
| SD 时钟门 | `mw.l`（bootcmd 内）或生产级 board_init RMW | `0xD1500A0` / `0xD150000` | `mmc dev` **之前** | SDHCI 控制器 | 命令发送时 |
| 时钟门默认值 | BootROM/复位（推断） | 同上 | 上电 | — | U-Boot 首次读 |
| SD 上的 KERNEL.BIN/DTB.BI | 用户/我们 | MBR+FAT32 卡根目录 | 随时 | `fatload mmc d:1` | U-Boot autoboot |
| NAND 回退 kernel/DTB | loader1 预载 | `0x400200000` / `0x401290000` | 每次冷启动 | `unzip` / `booti` | SD 分支失败后 |

**关键推论：U-Boot 每次冷启动都从 NAND program #2 重新加载**（350：冷启动必须启动 Linux，U-Boot 必然重跑）。
所以写一次 `program #2` = 持久生效，这正是用户要的形式。

---

## ③ 候选与排序（按铁律第 3 步，本轮只推荐一个）

| 候选 | 依据 | 证据等级 | 持久? | 本轮执行? |
|---|---|---|---|---|
| **M：写 program #2（policy=1 + 子范围/整包）** | 225/262b/291/335/338/350 | ◆QEMU + ◇真机通道 | ✅ | ★ **推荐（唯一持久方案）** |
| Z：`0x4A` 写 DRAM U-Boot + warm boot | 295/329/331/350/440 | ◆ 工具真机已验 | ❌ 几小时 | 作为**前置验证**，不作为交付 |
| B：BootROM Mode 2/3 + SD.DAT | 295/299/338 | ○ 签名/strap 未决 | ✅ | ❌ 改板不可逆 + 无私钥 |
| C：改 loader1 实现全系统 SD | 295/329/338 | ◆ loader1 fail-stop | ✅ | ❌ 单向门，需编程器/第二台 |
| U：改 eep policy（不写 U-Boot） | 77/338 | ◆ | ✅ | ❌ 没有启动逻辑，不解决问题 |

---

## ④ 具体改动单（全部落纸后才允许动手）

### 4.1 目标 U-Boot 变体

**`work/sdboot/uboot_sd_fixed_gate_clk.bin`**
- SHA-256 `9caa913211989dbee99505540beadcb9f54faf28203123656e5ec441ba5518ff`（本地复核一致）
- 309,248 B，与原版差异只在 FDT 两处 + env 块
- 相对 `uboot_sd_fixed.bin`（`e47a2c3f…`）多了两条 `mw.l`，bootcmd 455 B；291 QEMU 双槽 + 无卡回退均到 `Starting kernel`

> 为什么不用 264 B 的 min2：min2 的 bootcmd 276 B，NUL 正好卡在旧 env 边界，再加 44 B 的 `mw.l` 会溢出破坏 `himport_r` 链。gate_clk 用 fixed 的已清 1.6 KB dead env 布局，空间足够（291 §4.1）。

### 4.2 bootcmd 全文（**单行**，实际二进制里不能换行）

```text
bootcmd=mw.l 0xd1500a0 0xaaaaa; mw.l 0xd150000 0x8181; for d in 0 1; do if mmc dev $d; then fatload mmc $d:1 0x404000000 KERNEL.BIN && unzip 0x404000000 0x403700000 && fatload mmc $d:1 0x40C000000 DTB.BI && booti 0x403700000 - 0x40C000000; fi; done; unzip 0x400200000 0x403700000; booti 0x403700000 - 0x401290000
```

语义逐段：
1. `mw.l 0xd1500a0 0xaaaaa` — 开 0/2/4/6/8/10/12/14/16/18 十个 SD 时钟门（每门 2 bit，`2<<N`；**不要写成 `0x55`**，那是 stop 位）。
2. `mw.l 0xd150000 0x8181` — 两槽 CLKSEL。
3. `for d in 0 1` — 双槽循环，真机 mmc 编号反了也能起（291 §4.2）。
4. 每个槽：`fatload` 成功才 `unzip` + 载 DTB + `booti`；`&&` 短路 ⇒ **卡上没 KERNEL.BIN 就自动跳到下一个槽**。
5. 两槽都失败 → 原厂 `unzip 0x400200000; booti ... 0x401290000`，即 NAND 路径。

### 4.3 字节级改动点

| 文件 | 偏移 | 原值 | 新值 | 依据 |
|---|---|---|---|---|
| U-Boot | `0x4B314..0x4B31C` | `disabled\0…` | `okay\0` + NUL（8 B diff） | 262b §2.2 |
| U-Boot | `0x4B390..0x4B398` | `disabled\0…` | `okay\0` + NUL（8 B diff） | 262b §2.2 |
| U-Boot | `0x35058..` | 71 B 原 bootcmd | 455 B gate_clk bootcmd | 291 §4.1 / 262b §2.3 |
| U-Boot | 新 bootcmd 之后 ~1.6 KB | 旧 dead env | 全 `00` | 262b §2.4（必须，否则被 `himport_r` 当新变量） |
| NAND | logical `0x225C00`，309,248 B | 原厂 U-Boot | 上述变体 | 443/444 |

### 4.4 写入方式（M 路）— 摘要

**前提 `eep_fix+0x1801A = 1`（policy=1）。投送优先级（350 §5）：**
1. **菜单更新**（相机能正常开机）：`policy=1` + `.upd` 放 SD 根目录（MBR+FAT32、8.3 大写）→ 版本显示→更新。**不用拨盘组合键，最可控。**
2. **盲刷**（砖机/无人值守）：根目录 `MC8223X.upd`（mode=2），靠物理组合键触发。

**卡与包：**
- 更新卡：MBR + FAT32，根目录、8.3 大写。
- 现成子范围包：`work/sdbootreview/partial_uboot_gate_clk.upd`（310,272 B，SHA `3d7edf22…`），
  `logical=0x225C00`、`size=309,248`；`upd_tool.py check` 全绿，但**从未真机刷过**。
- 退路（子范围被拒时）：`work/sdbootmaster`/`work/sdboot` 的全量 `program` 包 46,924,800 B
  （`partial_program_ubootsd_gateclk_signed.upd`，SHA `104448049d…`，测试密钥自签；真机不认测试签名，
  **需按本机 `work/upd_tools/upd_tool.py --key-file` 重打包**）。

> **policy 怎么改、包怎么打、卡怎么放、盲刷组合键怎么按、刷完怎么验、失败怎么回——完整教程见 §⑤。**
> 这一步不做对，后面所有改动单都是纸面文章。

### 4.5 救援/系统卡配方（**和上面的更新卡是两张卡，不要混**）

| 项 | 要求 |
|---|---|
| 分区表 | **MBR**（不要 GPT） |
| 文件系统 | **FAT32**（≤32 GB 也可 FAT16），**不要 exFAT**（相机格式化的卡不行） |
| 分区 1 | 从 1 MiB 开始，占满 |
| 文件名 | 根目录、`KERNEL.BIN`、`DTB.BI`，**8.3 大写** |
| `KERNEL.BIN` | 官方 gzip 内核 5,625,856 B，SHA-256 `d3bba1ce…`（291 §4.3） |
| `DTB.BI` | 官方 DTB 26,624 B，SHA-256 `d7d5db72…`（291 §4.3） |
| 容量 | ≥8 GB，建议 32 GB；簇 32 KB |

---

## ⑤ 盲刷完整教程（从 policy 到落盘）

> 大白话：盲刷是相机**自带**的功能——开机时在 UI 出来之前，顺手去 SD 卡根目录找一份约定名字的升级包；
> 找到了就自己刷，找不到就当没这事。它不是我们写进去的后门，也不需要拆机。
> 本节把散落在 335/338/341/350/63 和 `work/upd_tools/README.md` 里的操作收拢成一份可直接照做的教程。

### 5.1 它是什么、能救什么

**代码位置与调用链**（compress_pr 内部，file 偏移 / VA = `0x1_1CA36000 + off`）：

```
compress_pr 启动任务 0x73E110
  └─ 0x73F0AC  bl 0x988710         ← 盲刷查找函数（唯一调用点）
       ├─ 0x7CE430() 填机型串 MC8223X
       ├─ 0x5032D0(0) 探卡槽 a:（失败才探 b:）
       ├─ file_exists("a:\MC8223Xe.upd") → 有则 mode=3（🔴 红线）
       ├─ file_exists("a:\MC8223X.upd")  → 有则 mode=2（正常）
       └─ 0x988800 bl 0x7D12C0     ← 更新引擎（与菜单更新同一个）
```

- **文件名**：`MC8223X.upd`（mode=2）；`MC8223Xe.upd`（mode=3，工厂工程包，**绝不创建**）。
- **检查顺序**：先查 `e` 变体，再查普通包；**槽 1 优先，槽 1 有卡但没文件就不查槽 2**。
- **两个引擎调用者**：菜单 `0x68DD60` / 盲刷 `0x988800`，都调 `0x7D12C0`；
  验签函数在 callee `0x7CE640`，`policy==1` 时 `0x7CEB14` 跳过 ECDSA（338 §5.1.2）。
  **但 CRC32、逐组件 SHA-256、版本门、marker 仍然全部要过。**

**能救 / 不能救（335 §⑤）：**

| 写坏的东西 | 能否用盲刷救 | 原因 |
|---|---|---|
| loader1 / bootmon | ❌ | 它是引导链第 1 级，坏则什么都起不来 |
| program #0 `rtos.bin` | ❌ | RTOS 起不来，compress_pr 无从执行 |
| compress_pr 自身 | ❌ | **通道就是它自己的代码** |
| program 头/尺寸坏到 loader1 解析失败 | ❌ | loader1 `b .` 自旋 |
| **program #2~#7**（U-Boot/kernel/DTB/rootfs/image7） | ✅ | 本方案写的是 #2，**在可救范围内** |
| postboot1~5 / eep 资源类 | ✅ | 整包重刷即可；但 `eep_adj/eep_act` 是每机校准，别带 |

> 一句话边界：**loader1 → program#0(rtos) → compress_pr 这三级完好，下游一切能救；三级坏任何一级，无软件恢复。**

### 5.2 五个触发条件（照着做，别猜）

| # | 条件 | 代码判据 | 物理动作 | 把握 |
|---:|---|---|---|---|
| 1 | 电源开关 ON | `(flag==0 \|\| status==3) && prop(0x89)==1` | 正常开机自动满足（0x89 = 电源开关位，低有效取反） | ◆ |
| 2 | 至少一张 SD 卡在位 | 条件 3：两槽都无卡才否决 | 插**一张**卡，槽 1 优先 | ◆ |
| 3 | 驱动模式拨盘第 6 档 | `dial==3`，ADC ch12 ≈ `0xCC2` | **拨到自拍定时器（Self Timer，时钟图标）** | ◇ 90% |
| 4 | 某个三档开关在低端 | `ADC(ch1) ≤ 0x4D9` | 首选**聚焦模式拨杆**的 AFS 或 MF 一端（中间 AFC 不满足） | ○ 推断 |
| 5 | 开机时按住 PLAY | `status(0x43)==0` | **按住回放键再开机** | ◆ |

**🔴 三处历史矛盾，按这里的最新结论做：**

1. **不是「AF-ON + Playback」。** 旧操作单（第二台机身操作单 §4）写"按住 AF-ON + Playback"，
   341 §3.2 已澄清：那是把「**AF 模式拨杆**」误读成「AF-ON 按钮」。实际是**三档拨杆某一端 + PLAY**。
2. **不要「0x48 读低地址 MMIO」。** 341 早期写用 `0x48` 读 `0x0D15101C`；350 真机实测**会 Pipe error**。
   条件 4 读的是 **DRAM 里的 ADC 快照** `0x4_172BA5E0`，不是 MMIO。PLAY/卡/电源位改用 `0x9B` 或 U-Boot `md` 打印。
3. **红灯 6 闪 ≠ 成功。** 无 `.upd` 时 `file_exists` 失败 → `0x988818` **静默退出、不点灯、不写 NAND**；
   6 闪是「有文件但引擎返回 <0」的失败路径（`0x9888D4`）。

**另一个红线：不要用 Single（单拍）档 + 按住 PLAY。**
`0x771D30` 在 `dial==2 && ADC(0x11)≤0x4D9 && PLAY` 时会**往 eep+0x15C26 写 2**（持久配置）。
拨盘停在 SELF（第 6 档）时该分支不成立，安全。

### 5.3 零风险触发演练（卡上不放任何 `.upd`）

先证明"组合键真的能触发"，再放包。这一步不写任何 flash。

**步骤 0 — 红线检查（每次开机前）**
- 🔴 卡根目录**不能有任何 `.upd`**（含改名官方包、空文件、假文件）。
- 🔴 不要用 Single 档 + PLAY；不要按其他键；只插一张卡。
- 🟡 满电电池，不用 USB 供电；卡里照片先备份；测试中不要拔卡/断电。

**步骤 1 — 准备卡（PC）**
FAT32 格式化（MBR，**不要 exFAT**），根目录只留一个空 `TEST` 文件夹或一张照片：
```powershell
Get-ChildItem X:\ -Force | Format-Table Name,Length
Get-ChildItem X:\ -Force -Filter *.upd     # 必须无输出
```

**步骤 2 — 读值校准（把"猜"变成"知道"）**
用 `0x48`（4 B / 36 位 PA，440 已真机验证）读 DRAM 快照，**不要读低地址 MMIO**：

| # | 地址 | 宽度 | 含义 | 触发时应为 |
|---:|---|---|---|---|
| R4 | `0x4_172BA5E0 + 0x02` | u16 | ADC ch1（三档开关） | AFS/MF 一端 ≤ `0x4D9` |
| R5 | `0x4_172BA5E0 + 0x18` | u16 | ADC ch12（驱动拨盘） | 自拍档 `0xCC2` ± `0xDF` |
| R6 | `0x4_16D028CE` / `0x4_16D028D0` | u16/u8 | status / flag | 正常开机 flag=0 |

动作：依次拨动聚焦拨杆 AFS/AFC/MF，看 R4 是否跟着变（变的就是它，记下 ≤0x4D9 的那一端）；
驱动拨盘拨到自拍档读 R5，应回 `0xCC2`。若三种候选都不动，说明 ADC ch1 另有所属，换别的三档开关试。

**步骤 3 — 触发**
1. 关机，确认屏幕全黑；
2. SD 卡插**槽 1**；
3. 驱动拨盘拨到**自拍定时器**；
4. 聚焦拨杆拨到步骤 2 测出的低端（AFS 或 MF）；
5. **按住 PLAY 不放**；
6. 另一只手把电源开关拨到 ON；
7. 继续按住 PLAY 约 3–5 秒，屏幕亮了再松；
8. 记录：从开关到第一屏的时间、卡灯是否在开机早期闪、是否正常进 UI、有无更新字样。

**步骤 4 — 对照（control）**
同一张卡、同一电量，只改组合：拨盘回 Single、**不按 PLAY**、拨杆放 AFC，测 3 次。
（Single 但不按 PLAY 不会命中 eep 写分支。）

**步骤 5 — 判据**

| 观察 | 结论 |
|---|---|
| 组合开机比对照**慢 0.2–2 s** + 卡灯早期闪一下 + 正常进 UI | ✅ 盲刷被触发（且因无文件静默返回） |
| 两次时间无差别（<150 ms） | ❌ 至少一条不满足 → 用 R4/R5/R6 逐条定位 |
| 出现红灯 6 闪或更新界面 | 🔴 红线被破坏（卡上有 `.upd`）→ 保持供电到结束，事后查根目录 |

时间建议用手机 240 fps 慢动作拍"电源开关 + 屏幕/卡灯"数帧，每组合至少 3 次取中位数。

### 5.4 设置 policy=1（真机已验证，63）

> 这是让自定义 `.upd` 被接受的前提：验签函数 `0x7CE640` 在 `policy==1` 时跳过 ECDSA。

1. **进服务模式**：PLAY + AF-ON，P 档单拍开机 → USB `04DA:2370`。
2. **导出**：MENU → 设置 → 最后一页 → `ROM BACKUP` → `DSC→SD`。
   根目录生成 5 个 TXT：`S5M2XU/A/F/K/X.TXT`（F 区 131,072 B；**总量 960 KiB**，不是旧记录里的 896 KB）。
3. **改一个字符**：备份 `S5M2XF.TXT`，找到 `Hc00` 行，把**第 14 个值（`Ld`）**从 `0000` 改成 `0001`。
   格式是纯文本 hex dump：字节偏移 = `H 行号 × 32 + 字序号 × 2`。**文件里没有 CRC 字段**。
4. **写回**：卡插回 → `ROM BACKUP` → `SDALL→DSC(ID CHECK)`（或 FORCE）→ 提示成功 → 正常关机 → 重启。
5. **复验**：再进服务模式导出一次，`S5M2XF.TXT` 的 `Hc00` 第 14 个值应为 `0001`。63 实测关机重启后保持。

**生命周期注意**：整包装完，官方 `eep_fix` 会把 policy 复位 0；**只带 `program` 的包大概率保持 1**（338 §3.11）。
policy=1 是持久状态，不是一次性开关。

### 5.5 离线打一个自签 `.upd`（不碰相机）

工具：`D:\lumix\work\upd_tools\`（`upd_tool.py` / `lumix_aes5.py` / `gzip_img.py` / `lz4_pr.py`）。

```powershell
$py  = "D:\lumix\.venv\Scripts\python.exe"
$T   = "D:\lumix\work\upd_tools\upd_tool.py"
$KEY = "D:\lumix\analysis\keys\KEY_DC-S5M2X.txt"   # 只在本地运行时读，不打印、不写进输出
$V27 = "D:\lumix\S5m2XV27\S5m2XV27.bin"

# 1) 看包 / 全量校验 / 拆成明文
& $py $T check   $V27 --key-file $KEY
& $py $T unpack  $V27 "D:\lumix\work\upd_tools\out\v27_plain"

# 2) 只替换 program #2 的 U-Boot（子范围包的记录已由 work/sdbootreview 构建好）
#    logical = 0x225C00, size = 0x4B800 (309,248 B), flags = 3

# 3) 重打包（版本号抬一位，四处副本自动一致）并复核
& $py $T repack $V27 "<明文目录>" "<输出.upd>" --version 0x0275 --key-file $KEY
& $py $T check  "<输出.upd>" --key-file $KEY
```

**必须满足的五个条件（缺一不可）：**
1. marker `'panasonic'` 不动；
2. 版本四处副本 `0x1C / 0x1E / 0x2BC / 0x2BE` **一致且大于机身版本**（只改外层两处会报"未找到固件更新文件"）；
3. `CRC32@0x40 = CRC32(fw[0x200:])`，必须重算；
4. **逐组件 SHA-256 仍会校验**，必须算对（工具已算）；
5. 组件 size 必须是 `0x200` 整数倍，零长度记录（`boot`/`loader2`/`loader3`/`storage`）按 index 处理，别按 `file_offset` 索引。

ECDSA 沿用原包 64 字节（没私钥也不需要，policy=1 跳过）。

**现成包（已备好，未真机刷过）：**
`work/sdbootreview/partial_uboot_gate_clk.upd`（310,272 B，SHA `3d7edf22…`）；
S0' 探针 `partial_lens_hist_512.upd`（SHA `24dac60c…`）；
S1a `partial_uboot_identity.upd`；S1b `partial_uboot_min2.upd`（SHA `5a9cb3ec…`）。

### 5.6 真正刷写：菜单优先，盲刷兜底

**A. 菜单更新（相机能正常开机时，最可控）**
service mode / 普通模式 → 设置 → 版本显示 → 确认更新。卡为 MBR+FAT32，根目录一个 `.upd`。
**不用拨盘组合键。** 63 已实测 policy=1 下装未签名包成功。

**B. 盲刷（砖机 / 无人值守）**

1. 把目标包改名为 **`MC8223X.upd`**，放 SD 卡根目录（**只能有一个** `.upd`；绝不放 `MC8223Xe.upd`）。
2. 卡插槽 1；驱动拨盘拨到**自拍定时器**；聚焦拨杆拨到 5.3 测出的低端。
3. **按住 PLAY**，另一只手开电源；继续按住 3–5 秒后松。
4. **等待 30–60 秒，不断电、不拔卡、不按键**（盲刷在 UI 之前同步执行）。
5. 重启，按 §⑥ 的判据验收。

> 盲刷的 `min version` 被清零（`0x9887D8`），所以版本门不会拦；但如果卡上同时有 `e` 文件，
> 会先命中 mode=3，引擎在 `0x7D151C` 直接拒绝，**且可能碰每机校准**——这是最硬的红线。

### 5.7 刷后验收与症状处理

| 症状 | 最可能原因 | 处理 |
|---|---|---|
| 开机无任何反应、完全静默 | 五条件有一条没满足（多半是聚焦档位或拨盘方向） | 用 R4/R5 读值定位；**不要盲试 Single+PLAY** |
| 红灯 6 闪 | 有 `.upd` 被识别，但引擎返回 <0（CRC/SHA/版本/签名之一错） | 断电、拔卡、查包哈希与卡根目录；**保持供电**直到流程结束更安全 |
| 出现更新进度后卡住 | 有 `.upd` 被识别并进入引擎 | 保持供电；半写比不写更糟 |
| 黑屏 / 无 UI 但指示灯正常 | U-Boot 坏，RTOS/compress_pr 仍在 ⇒ **可救** | 官方 V2.7 全包改名 `MC8223X.upd` 盲刷回 |
| 完全无反应且读值全对 | loader1 / rtos / compress_pr 受损 | 编程器 / 第二台，软件无解 |
| 插卡后 `Card did not respond` | SD 时钟门 / 卡格式 / 供电 | 查门状态（U-Boot `md.l`，别用 `0x48` 读 MMIO）、换卡 |
| `Bad gzipped data` | `KERNEL.BIN` 不是官方 gzip | 用 `program[0x1F1400]` 的 gzip 原文 |
| `Invalid partition 1` | 卡没有 MBR | 重建 MBR + FAT32 |
| 掉到 `=>` 提示符 | bootcmd 语法 / 包哈希错 | 拔卡回 NAND；核对包哈希 |

### 5.8 回滚与红线

**回滚优先级：**
1. **官方 V2.7 全包**改名 `MC8223X.upd`，用同样的物理组合键盲刷回；policy 0/1 都能刷（338 §5.1.5）。
2. `partial_uboot_identity.upd`（只写 program，内容原厂）——若子范围已被 S1a 证明可用。
3. 编程器整片回写 / 第二台（仅边界块断电场景）。

**每次刷写前的硬红线：**
- 满电电池 + UPS；官方 V2.7 全包在手；`program`/`loader1`/`compress_pr` 哈希备份；
- 卡根目录**只有一个**目标 `.upd`，绝不放 `MC8223Xe.upd`；
- 不用 Single 档 + PLAY；不插两张卡；不用 USB 供电；刷写中不拔卡不断电；
- 第一台真机先走 S0' → S1a，不直接刷 309 KB U-Boot。

### 5.9 本节出处

| 内容 | 报告 / 文件 |
|---|---|
| 盲刷代码位置、调用链、边界表、红灯 6 闪 | 335 §2–§⑤ |
| 五条件、prop 语义、零风险演练步骤、判据 | 341 §②–§⑦ |
| 条件 4 的 DRAM 快照地址、MMIO 不可读 | 350 §② |
| policy 旁路、子范围包、S0'/S1a/S1b/S2 阶梯、恢复矩阵 | 338 §5.1 / §7.3 |
| policy 改法真机流程（ROM BACKUP / Hc00 / 960 KiB 勘误） | 63 §2（含顶部勘误） |
| `.upd` 打包命令、五个硬条件 | `work/upd_tools/README.md` |
| 第二台机身操作单（注意 AF-ON 表述已过时） | `work/sdbootmaster/第二台机身操作单.md` |

---

## ⑥ 观测与判据（铁律第 4 步：先建观测，区分三态）

| 阶段 | 读回地址/动作 | 期望值 | 能区分什么 |
|---|---|---|---|
| P0 刷前基线 | 导出 F 区读 `eep_fix+0x1801A` | 0（原厂）/ 1（已改） | 刷前状态 |
| P0 刷前基线 | `0x225C00` 起 309,248 B 哈希 | 与 `uboot.bin` 一致 | 确认写的是哪一份 |
| P0 门状态 | U-Boot `md.l 0xd1500a0 1` / `md.l 0xd150000 1`（经 UART），**不要 `0x48` 读 MMIO**（350） | bit0/2/4/6 stop=0 ⇒ 默认开；=1 ⇒ gate_clk 必须 | 没触发/门问题分离 |
| Z1 验证 | `0x4A` 写 U-Boot 镜像到 `0x4_001CB700` 区 + loader patch；`0x4_2241EA04` canary | 读回一致（440 已验工具） | 写入是否生效 |
| Z1 验证 | U-Boot magic `0x400a00000/4/8` | `0、4` 置 1 = SD 分支成功；`0`、`8` = 回退 NAND；全 0 = U-Boot 没跑 | 生效 / 回退 / 没触发三态 |
| Z1 失败 | `[0xD154044] bit3` | 置位则不发 `CPU_ON(3)`；NOP 该跳再试（350） | 区分「U-Boot 不重跑」和「SD 读不到」 |
| S0' | `partial_lens_hist_512.upd` 装完，相机正常开机、lens_hist 只变 512 B | 正常 | **子范围记录被接受?** |
| S1a | `partial_uboot_identity.upd` 装完，U-Boot 哈希未变、相机正常 | 正常 | 309 KB 子范围 `program` 可写 |
| S1b/S2 | `partial_uboot_min2.upd` / `partial_uboot_gate_clk.upd` 装完 | 见下面验收 | SD 分支真生效 |
| 持久化验收 ① | **不插卡**连续启动 10 次 | 每次正常进 UI，与刷前一致 | NAND 回退路径完好 |
| 持久化验收 ② | 插系统卡启动 | UART 见 `59 bytes` → `Uncompressed size: 13834248` → DTB → `Starting kernel`；无 UART 看是否进自定义内核 | SD 分支生效 |
| 持久化验收 ③ | 插**空 FAT32 卡**（无 KERNEL.BIN）启动 | 自动回退 NAND，正常进 UI | 「卡上有系统才从 SD 起」判据 |
| 持久化验收 ④ | 拔卡再启动 / 插拔 10 次 | 每次正确选路，无挂死、无黑屏 | 稳定性 |
| 持久化验收 ⑤ | 进系统后拍照/回放 | SD 卡仍可当存储用 | 没把 SD 栈搞坏 |

> **不要把「没看到现象」写成「没生效」**（411 表3第6条）。必须同时看 magic / canary / UART 三态。

---

## ⑦ 回滚（铁律第 5 步）

| 场景 | 回滚动作 | 成功率 |
|---|---|---|
| Z 路任何失败 | **拔电池**（冷启动），NAND 未动 | 100% |
| M 路写完成、U-Boot 坏但三级完好 | 官方 V2.7 全包改名 `MC8223X.upd` 盲刷；policy 0/1 都能刷回 | 高（338） |
| M 路断电伤到块 17/19（RTOS 尾 / kernel 头） | 编程器整片回写 / 第二台机身 + 同机 raw dump | 唯一兜底 |
| 写了 `loader1` / `compress_pr` / `program #0` / program 头 | **禁止**，本方案不涉及 | — |

**刷前必做：** 满电电池 + UPS；官方 V2.7 全包在手；`program` / `loader1` / `compress_pr` 的哈希备份；
**第二台机身或编程器**（针对边界块最坏情况）。

---

## ⑧ 分阶段施工图（按可行性排序，任一步失败就停）

### P0 — 零风险，修验证工具（1–2 天）
1. 修 QEMU 的 UPD guest 文件读回调（266/278 的 bug：回调不写缓冲区 ⇒ 10 组 0 页）。
2. 动态验证四件事：`policy=1` 自定义包是否过验签；`partial_uboot_identity.upd` 是否写到 `0x225C00`；
   mode=3 是否返回 `0x80000064`；边界块 17/19 的 RTOS 尾/kernel 头是否保留。
3. 在 `s5m2.c` 的 doorbell 写里记录 `0xD1500A0` stop 位，SDHCI 发命令前检查，复现「门不开 = 读不到卡」（291 P0）。
   → **产物就绪、零真机风险，这是最该先做的。**
4. 顺带用 §5.3 的"无 `.upd` 零风险演练"把盲刷五条件的物理动作先走一遍（读值校准 → 组合键 → 对照）。

### P1 — 低风险，Z 路真机验证（15 分钟，可反复）
- 用 **服务模式 `0x4A`**（440 真机已验）替代 EL3 桩写 DRAM：`0x4A` 写 U-Boot 镜像 canary + loader patch；
- warm boot 后读 magic `0x400a00000/4/8`；失败先看 `[0xD154044] bit3`；
- 若 `Card did not respond`，确认是门还是卡格式（门用 `md.l` 打印，别用 `0x48` 读 MMIO）；
- **失败就拔电池，NAND 一个字节没动。**

### P2 — 第二台机身，M 路阶梯（有第二台才做）

前置：按 **§5.4** 设好 `policy=1` 并复验；按 **§5.5** 打包并 `check`；按 **§5.6** 选菜单更新或盲刷。

1. **S0'**：`policy=1` + `partial_lens_hist_512.upd`（1,536 B）走菜单更新 → 验子范围接受性。
2. **S1a**：`partial_uboot_identity.upd`（310,272 B，原厂 U-Boot 内容）→ 验 309 KB 子范围可写。
3. **S1b**：`partial_uboot_min2.upd` → 验 SD 分支逻辑。
4. **S2**：`partial_uboot_gate_clk.upd` → 最终持久化。
5. 每一步后按 §⑥ 验收；任一步失败立即停，用 §5.8 / §⑦ 回退。

### P3 — 唯一机身
**只在 P0/P1/P2 全部通过后做**，且按 S0' → S1a → S1b → S2 同样顺序，不跳步。
没有第二台/编程器时，**建议停在 P1**（用 SD 卡 + 自定义 kernel 做实验，U-Boot 补丁每次 warm 重投）。

---

## ⑨ 风险与未确认项

| # | 未确认 | 影响 | 等级 | 怎么确认 |
|---:|---|---|---|---|
| 1 | 子范围 `program` 记录是否被引擎接受 | M 路能否只写 309 KB | ○ | P0 QEMU / P2 S0' |
| 2 | 子范围写入是否块级 RMW；断电是否伤 #0/头 | 砖风险 | ○ | P0 NAND 前后对比；P2 + 编程器 |
| 3 | `policy=1` + 盲刷自定义包真机是否过；policy=0 是否也可能过 | 签名门范围 | ○ | P0 做 policy=0 对照 |
| 4 | `0xD1500A0` 复位默认值 / 间接写路径 | 决定 gate_clk 是否必须 | ○ | U-Boot `md.l` 打印（**不用 0x48 读 MMIO**） |
| 5 | 真机 U-Boot 读卡是否成功、`Starting kernel` 后是否真进 UI | 交付物是否成立 | ○ | P1 / P2 验收 ② |
| 6 | 盲刷触发 `prop(0x89)==1` 物理含义、拨盘档 3 物理位置 | 盲刷可达性 | ○ | 350 的 `0x48 @0x4_172BA5E0` 4 B 探针；或走菜单更新绕开 |
| 7 | `eep_fix+0x1801A` 是否会被「只带 program」的包复位 | 刷完能否继续自定义 | ○ | 装 `partial_uboot_identity` 后导出 F 区 |
| 8 | `mw.l` 与 RTOS 同时写 `0xD1500A0` 的竞争 | 偶发时钟异常 | ○ | 真机 10 次循环；生产版改 board_init RMW |
| 9 | `booti` 入口 `0x4_0368_0000` 的勘误是否影响 SD 分支 | 日志判读 | ◆ 已勘误 | 447/446；不改 bootcmd 文本 |
| 10 | QEMU `s5m2.c` 把 `0xD150000` 当 doorbell RAM | QEMU 不能证明门已开 | ◆ | P0 的 closed-gate 模型 |

**明确不做：**
- 不写 `loader1` / `compress_pr` / `program #0` / program 头；
- 不用 `MC8223Xe.upd`；
- 不在没做 S0' 的情况下直接刷 309 KB U-Boot；
- 不把「写完成可救」当成「断电也可救」；
- 不改 `/memory` 节点扩到 215 MiB；
- 不改 `bootdelay` / `distro_bootcmd` 文本（死文本，无效）。

---

## ⑩ 现成产物清单（本次遍历核对过哈希）

| 文件 | SHA-256 前段 | 用途 |
|---|---|---|
| `work/sdboot/uboot.bin` | `db60b0cc…` | 原厂基线 |
| `work/sdboot/uboot_sd_fixed.bin` | `e47a2c3f…` | SD 优先 + NAND 回退（无门补丁） |
| `work/sdboot/uboot_sd_fixed_gate_clk.bin` | `9caa9132…` | **本方案推荐变体** |
| `work/sdbootreview/partial_lens_hist_512.upd` | `24dac60c…` | S0' 子范围探针 |
| `work/sdbootreview/partial_uboot_identity.upd` | — | S1a |
| `work/sdbootreview/partial_uboot_min2.upd` | `5a9cb3ec…` | S1b |
| `work/sdbootreview/partial_uboot_gate_clk.upd` | `3d7edf22…` | S2 |
| `work/sdbootmaster/第二台机身操作单.md` | — | P2 操作单（AF-ON 表述已过时，以 §5.2 为准） |
| `work/sdbootreview/README.md` | — | 子范围包说明/哈希/风险 |
| `work/sdbootsafe/preflight_checklist.md` | — | Z 路预检 |
| `work/opc/probe4a.py` | — | `0x4A` 写工具（真机已验） |
| `work/ubverify/uboot.c` | — | U-Boot 独立 QEMU 模型 |
| `work/bfrigger/check_sd.ps1` + `regs.csv` | — | §5.3 零风险演练：卡检查 + 寄存器速查 |
| `work/blindflash/blindflash_s5m2x_disasm.txt` | — | 盲刷调用链/边界的指令级证据 |
| `work/upd_tools/upd_tool.py` | — | §5.5 离线打包与 check |
| `work/rom_backup/S5M2XF_policy1.TXT` | — | §5.4 policy=1 的改好样本 |

---

## ⑪ 一句话收尾

**唯一持久且可控的落点是 `program #2` 的 U-Boot；写一次，之后就自然形成「有系统卡从 SD 起、没卡回 NAND」。**
它的写入通道（M 路）和回退边界（program #2~#7 可盲刷救）都已有证据，**完整盲刷教程见 §⑤**；
**卡在「子范围接受性 / 边界块断电 / 真机 SD 读卡」三个未知上**，所以顺序必须是
**P0 修 QEMU + 零风险演练 → P1 用 `0x4A` 零 NAND 验证 → P2 第二台阶梯刷 → P3 唯一机身**。
不改 loader1、不碰 `MC8223Xe.upd`、不用唯一机身首刷、不用 Single+PLAY。

*452 完。本次只做了全库遍历与方案设计，未连接相机、未写任何 flash/DRAM。*
