# 778b · area / ims / sensor-readout per-id 表闭环（S5 SDM24 · S9 id24 · S1M2E mode29）

> 2026-12-13 ｜ 子代理 `close-area-ims` ｜ **纯离线只读，不连相机、不改包/镜像/NAND、零写入**。
> 输入：S5M2X V2.7 `work/compress_pr_app.bin`（36,160,000 B，sha 前 16 `75a4946f2b762f0b`，base `0x1_1CA36000`）、
> S9 V2.1 `work/s9unpack/compress_pr.app.bin`（`d0f3c58b…`，base `0x1_1C336000`）、S1M2E V1.5 `work/s1m2e_base/decrypted/S1M2E/_views/app.bin`（`f740fec0…`，base `0x1_1D3D6000`）。
> 口径 `file = VA − base`、`PA = VA + 0x3_00000000`；SDM body 指 192 B（S5/S9）/200 B（E）的"传感器读出模式"结构。等级 **◆ 指令/字节直读｜◇ 强推断｜○ 未闭环｜✗ 已证伪**。
> 依据 774b（残余面=ims/area/sensor readout）、772a/772d（CE/ims/差分）、738a（443 原始数据）、703/733a/736b/745c（body 布局与 P6）、678/685（g_write/layerA 消费者）、766/767/768/769（A4/A5 真机结果）、771（E ims）。

## 〇、结论（9 条）

1. **◆ 三族 per-id 表全部定位并解码**：①**sensor readout** = resolver 表（id→SDM body）＋ body 内几何/时序字段；②**area** = body `+0x8E..+0xBF` 的按-id 特殊块（desc 的 `areaPtr` **不是** per-id，见 §五）；③**ims** = `map[id]→handler→preset→ims desc→ims 表体(MDSEL)`。
2. **◆ S9 id24 与 S1M2E mode29 的 area 块 25×u16 逐值相同**（`[1,13,235,2,4,0,6064,1138,0,15,8,4,1,0,6064,72,0,13,8,4,1,0,6064,72,0]`，双源）；**P3/A5 用的是 S5 id23 的 3:2 模板**（`[1,13,37,…,6055,1333,…]`，25 项中 18 项不同）⇒ 消费者 `f0c/f28` = **4/4**，而非 S9/E/P6 的 **8/13**。
3. **◆ A5 body（S9 几何 + S5 布局）与 S9/E 逐字段翻译后，除 area 块外只剩 2 个 u16 不同**：`+0x46` crop1（A5=20 / S9=0）与 `+0x7C`（A5=0 / S9=1）；19 项几何/类别字段（Hwin/Hstart/Vstart/Vwin/Htot/Hstart2/Vstart2/h/v/h2/v2/Htot2/Vtot/row_off/Hact/Vact/crop0/class/stride）**全部已对齐**。
4. **◆ ims per-id 三链全解**：S5 P3/A4 `map[24]=0x2A`→preset26→ims26（MDSEL4/186）；A4-ims25 `map[24]=0x03`→preset25→ims25（MDSEL47/181）；S9 `map[24]=0x03`→preset26→ims26；E mode29→preset29→E 原生含 ims25/ims26 两表。**A4 与 A4-ims25 真机双向都 fatal（767/765）⇒ ims 不是（唯一）闸门**。
5. **◆ 勘误**：**S1M2E 含 ims26/MDSEL4 族**——file `0x1F0CE50` 与 S9 `0x1DB2700` **0/744 字节差**（sha `47569fd6`），另有 `0x1F0B3D0` = S5 ims25（`b60ac8cb`，0/724）。⇒ 772d §三/§八-C1 “E 无 MDSEL4 族”**不成立**，其“ims26 跨代非必需”推论应撤回（勿改 767 的排除结论：767 是“换 ims 仍 fatal”，不受影响）。
6. **◆ desc `+0x18` timingPtr / `+0x20` areaPtr 不是 per-id**：S5 全 24 id 同指 `0x11EAF3140/0x11EAF3120`，S9 全 25 id 同指 `0x11E3EB6A0/0x11E3EB680`，E 全 30 mode 同指 `0x11F6182E0/0x11F6182C0`，且三机内容逐字节相同（area=0x60 B 模板，其中 `+0x18` 起 4×u16=0x10；timing=0/0xFF 模板，大小未证）⇒ **无法也无需按 id 补**。
7. **◇ P3/A4/A5 仍缺的 per-id 面按可疑度**：**area 块（◆ 有字面消费者）＞ `+0x7C`（4 B，○ consumer）＞ crop1 值选择（2 B，○）**。774b 说 B-full 残余面是“ims/area/sensor readout”，本轮把其中 **area 一项钉到精确 50 B + 消费者**；ims 已被 A4 双向排除，sensor-readout 几何已被 A5 对齐、TG 已被 A1 排除。
8. **◆ 三处都可纯数据补**（50 B + 4 B + 2 B，落 A5 零洞 body，DRAM 易失），但**正确值集有 2 个候选**（S9 原样 / S5 7×u16 重排，均未真机证）；`+0x7C` 语义为逐-id 0/1 标志、consumer ○。
9. **边界**：不连相机、未跑 QEMU/Unicorn；所有“是否 fatal”是判据不是已证；未改包/镜像/NAND。

## 一、三族 per-id 表定义与定位（◆ 直读）

| 族 | per-id 语义 | S5 | S9 | S1M2E | 消费者 |
|---|---|---|---|---|---|
| **sensor readout** | id→SDM body（几何/读出窗口），body 内 `Hwin@+0x14(S5)/+0x10(S9,E)` 起 | resolver `0x982930`，cap `0x982948`=`cmp #0x18`(24)，未命中→id4；body 表 `0x20C4320`（25×16） | resolver `0x995F28` cap `#0x19`(25)；body 表 `0x20BF2D8` | `resolver 表 0x2251518`（31×16，cap 30）；mode29 body `0x2251068` | `0x83EC90→0x982930`、CE per-mode `0x97B350`、`0x8AE420`、`0x4DFAA0` |
| **area** | body `+0x8E..+0xBF` 按-id 特殊块（25×u16；S9/E 为 3×8-u16，S5 为 3×7-u16+尾，○ 逐记录语义） | 24 id 各自一份；唯一 h1v3 行 id23=`0x20C3420+0x8E` | id24=`0x20BEE58+0x8E` | mode29=`0x2251068+0x94`（E 布局 +6） | **`0x1D3B99B0`**（`g_write 0x89B560` 调 thunk）：`memcpy(out1,SDM+0x9E,0xE)`、`memcpy(out2,SDM+0xAC,0xE)`；`f0c=u16[+0xA2]`、`f28=u16[+0xB0]`→layerA `0x7F26F0/0x7F2960` |
| **ims** | `map[id]`(1B)→handler→preset→preset 表→preset handler→ims desc→ims 表体（首对 `(1,MDSEL)`） | map `0x20BADC8`(24 B)，handler `0x97A49C`，preset 表 `0x1DB73C0`(26×s16) | map `0x20B31E0`(25 B)，handler `0x98CC5C`，preset 表 `0x1DB05D0`(27×s16) | map `0x223FD18`(30 B)，handler `0xA350EC`，preset→ims ○ | ims 任务 `0x73DB60`（组帧/串行下发）；CE per-mode 记录写 preset |

> A5 包（=A4-ims25 + body 5 字段）全部资产在零洞：body `0x1BA8`、desc `0x1C68`、TG `0x1C90`、VdOut `0x1CB8`、map `0x2104`、ims desc `0x2120`、ims body `0x2130`、preset `0x2418`、literal `0x2450`、handler `0x3000`；VA=file+`0x1_1CA36000`，PA=VA+`0x4_00000000`。

## 二、sensor readout per-id 逐字段（◆；S5=A5 body）

| 字段 | S5 off | A5 值 | S9 off/值 | E off/值 | 结论 |
|---|---|---:|---|---|---|
| Hwin | +0x14 | 6084 | +0x10/6084 | +0x10/6084 | 对齐 |
| Hstart | +0x16 | 20 | +0x12/20 | +0x12/20 | 对齐 |
| Vstart | +0x18 | 232 | +0x14/232 | +0x14/232 | 对齐 |
| Vwin | +0x1A | 1138 | +0x16/1138 | +0x16/1138 | 对齐 |
| Htot | +0x1E | 6104 | +0x1A/6104 | +0x1A/6104 | 对齐 |
| Hstart2 | +0x20 | 224 | +0x1C/224 | +0x1C/224 | 对齐 |
| Vstart2 | +0x22 | 8 | +0x1E/8 | +0x1E/8 | 对齐 |
| h / v | +0x24/+0x26 | 1 / 3 | +0x20/+0x22=1/3 | +0x20/+0x22=1/3 | 对齐 |
| h2 / v2 | +0x28/+0x2A | 1 / 2 | +0x24/+0x26=1/2 | 同 | 对齐 |
| Htot2 / Vtot | +0x34/+0x36 | 6104 / 1370 | +0x30/+0x32 | 同 | 对齐 |
| row_off | +0x3C | 234 | +0x38/234 | +0x38/234 | 对齐 |
| Hact / Vact | +0x3E/+0x40 | 6064 / 1136 | +0x3A/+0x3C | +0x3A/+0x3C | 对齐 |
| H_act_half | +0x42 | 3078 | —（S5 专用） | — | S5 模板，保留 |
| crop0 | +0x44 | 12 | +0x3E/12 | +0x3E/12 | 对齐 |
| **crop1** | **+0x46** | **20**（A5 取 P6 值） | +0x40/**0** | +0x40/**0** | **差 1 项**，○ 二选一 |
| +0x50/+0x5C | +0x50/+0x5C | 519 / 519 | +0x4C/+0x58=519 | 同 | 对齐 |
| +0x62 / +0x66 | +0x62/+0x66 | 2 / 0（A5 已修） | +0x62/+0x66=2/0 | 同 | 对齐 |
| hookH/hookV | +0x68/+0x70 | S5 指针（`0x1D3B7EB0/0x1D3B8340`） | S9 指针 | E 指针 | S5 模板，保留 |
| **+0x7C** | **+0x7C** | **0** | +0x7C/**1** | +0x84/**1** | **差 1 项**，○ 逐-id 0/1 标志 |
| +0x82 Vtot2 | +0x82 | 1370 | +0x82/1370 | 无对应 | 对齐 |
| class / stride | +0x84/+0x88 | 12 / 3072 | +0x84/+0x88=12/3072 | +0x88/+0x8C | 对齐 |
| senStrip / +0x8C | +0x8A/+0x8C | 1 / 0x100（A5 已修） | +0x8A/+0x8C=1/0x100 | +0x90/+0x92=1/0x100 | 对齐 |
| PD en | +0x8E | 1 | +0x8E/1 | +0x94/1 | 对齐 |
| **area 块** | +0x90..+0xBF | **S5 3:2 模板** | S9 16:9 值 | 同 S9 | **见 §三** |

> 另：S5 逐-id `+0x7C` 实测并非“全 0”：`{2,3,5,11..22}=1`、`{0,1,4,6..10,23}=0`；S9 id24=1、E mode29(+0x84)=1 ⇒ 它是 **逐-id 标志位**，语义 ○（733a 的“16:9 标志”仅命名，本轮不背书）。resolver cap/sentinel：S5 P3 改 `0x982948` `#0x18→#0x19` 并把 sentinel `0x20C44A8` 指向新 body（◆ C1）；S9/E 原生 cap 25/30。

## 三、area per-id 块逐值（◆；S5 A5 vs S9 id24 = E mode29）

| idx | +off(S5) | A5（S5 id23 3:2 模板） | S9 id24 / E mode29（16:9） | 差 |
|---:|---:|---:|---:|:--:|
| 0 | +0x8E | 1 | 1 | |
| 1 | +0x90 | 13 | 13 | |
| 2 | +0x92 | **37** | **235** | ✗ |
| 3 | +0x94 | 2 | 2 | |
| 4 | +0x96 | 4 | 4 | |
| 5 | +0x98 | 0 | 0 | |
| 6 | +0x9A | **0** | **6064** | ✗ |
| 7 | +0x9C | **0** | **1138** | ✗ |
| 8 | +0x9E | **15** | **0** | ✗ |
| 9 | +0xA0 | **37** | **15** | ✗ |
| 10 | +0xA2 (f0c) | **4** | **8** | ✗ |
| 11 | +0xA4 | 4 | 4 | |
| 12 | +0xA6 | **0** | **1** | ✗ |
| 13 | +0xA8 | **6055** | **0** | ✗ |
| 14 | +0xAA | **1333** | **6064** | ✗ |
| 15 | +0xAC | **13** | **72** | ✗ |
| 16 | +0xAE | **37** | **0** | ✗ |
| 17 | +0xB0 (f28) | **4** | **13** | ✗ |
| 18 | +0xB2 | 4 | 8 | ✗ |
| 19 | +0xB4 | 0 | 4 | ✗ |
| 20 | +0xB6 | **6055** | **1** | ✗ |
| 21 | +0xB8 | **1333** | **0** | ✗ |
| 22 | +0xBA | **1** | **6064** | ✗ |
| 23 | +0xBC | 0 | 72 | ✗ |
| 24 | +0xBE | 0 | 0 | |

- **◆ 消费者链**：`g_write 0x89B560`（`ldr x25=[ctx+0x1B0]`=当前 SDM）→ `bl 0x1D3AE300`(thunk)→`0x1D3B99B0`：`memcpy(out1, SDM+0x9E, 0xE)`、`memcpy(out2, SDM+0xAC, 0xE)`；随后 `f0c=u16[SDM+0xA2]`（=out1[4]）、`f28=u16[SDM+0xB0]`（=out2[4]），进 `layerA = plan+8/((f40+1)*f0c)`（`0x7F26F0`）。⇒ **area 块不是“装饰数据”，有直接消费路径**（678/685 已解，本轮复读一致）。
- **◇ 结构**：S9/E = 1 + 3×8-u16（`+0x8E` 为 PD/PAS 前缀，`+0x90` 起 3 记录）；S5 = 3×7-u16 + 尾（703 §五 R1/772d §四）。⇒ 逐值直接搬只对 S5 的 `+0x9E..+0xB9`（消费者实际读的 28 B）有意义；`+0x90..+0x9D`（S5 记录头）语义 ○。
- **◆ 当前 A5 现场值**（file `0x1C36..0x1C67`）：`0100 0d00 2500 0200 0400 0000 0000 0f00 2500 0400 0400 0000 a717 3505 0d00 2500 0400 0400 0000 a717 3505 0100 0000 0000`。
- **◆ donor 现场值**（S9 body file `0x20BEE58+0x8E`，共 50 B）：`0100 0d00 eb00 0200 0400 0000 b017 7204 0000 0f00 0800 0400 0100 0000 b017 4800 0000 0d00 0800 0400 0100 0000 b017 4800 0000`。

## 四、ims per-id 链（◆；逐链全解）

| 环节 | S5 stock / P3-A4 | P3-A4-ims25 | S9 id24 | S1M2E mode29 |
|---|---|---|---|---|
| map 表 / id 字节 | `0x20BADC8`（24 B）；P3 零洞 `0x2104`+25 B，`map[24]`@`0x211C` = **0x2A** | 同表，`map[24]`=**0x03** | `0x20B31E0`（25 B），`map[24]`=`0x03` | `0x223FD18`（30 B），`map[29]`=`0x20` |
| handler（byte×4） | 零洞 `0x3000`+`0x2A*4`=`0x30A8`：`mov w0,#0x1A`(26) | stock `0x97A4A8`：`mov w0,#0x19`(25) | `0x98CC5C+0x03*4`=`0x98CC68`：`mov w0,#0x1A`(26) | `0xA350EC+0x20*4`=`0xA3516C`：`mov w0,#0x1D`(29) |
| preset | **26** | **25** | **26** | **29** |
| preset 表 | 零洞 `0x2418`（27×s16；`[23]=[24]=35`、`[25]=146`、`[26]=23`） | 同表（`[25]=146`→真实块） | `0x1DB05D0`（27×s16；`[26]=190`） | ○（30 项表未钉住） |
| preset handler | `0x73CD64` 12 字新桩（A4） | `0x73CF50`（stock preset25 块） | `0x73CD08+190*4`=`0x764264` | ○（随 presets 表） |
| ims desc | 零洞 `0x2120` `{186,0,0x1_1CA38130}` | `0x1DB9D80` `{181,0,0x1_1E7EE060}` | `0x1DB34D8` `{186,0,0x1_1E0E8700}` | ○（E desc 表 `0x1F0DC00` 20 项） |
| ims 表体 | 零洞 `0x2130` 744 B（S9 `0x1DB2700` 直搬） | `0x1DB8060` 724 B | `0x1DB2700` 744 B | `0x1F0CE50`（=S9 ims26）/`0x1F0B3D0`（=S5 ims25） |
| 首对 / MDSEL / 条数 | `(1,4)` / 4 / 186（sha `47569fd6`） | `(1,47)` / 47 / 181（sha `b60ac8cb`） | `(1,4)` / 4 / 186 | 两表均在，选择 ○ |

- **◆ 真机结论**：A4（ims26）**仍 fatal**（765）、A4-ims25（ims25）**仍 fatal**（767）⇒ **ims 单变量不改变 fatal**。故 ims 链本身没有“缺表/缺 desc”的硬缺口；残余只是“哪套 MDSEL 寄存器集才是 S5 的 16:9 标定”（53 行量级差异，见 `work/s9port/ims_diff/ims_diff.csv`，○，非本轮可静态裁决）。
- **◆ E 双表**：E 同时含 ims25/ims26 两份**逐字节同表**（0/724、0/744）⇒ 可作为“ims26 是两代共有资产”的第二源；但 E 的 preset29→ims 绑定仍 ○（未找到 preset 表/分发代码，与 772a §〇-10 同）。
- **◆ S5 id→preset 全表**（本条供回归）：`[0,1,4,6,8,9,13,19,20,15,2,2,5,5,7,9,9,9,19,20,20,20,20,25]`（id→preset；id23→25，与 703/361 一致）；S9 id24→26。

## 五、desc 表：`areaPtr/timingPtr` 不是 per-id（◆ 负结论）

| 项 | S5 | S9 | S1M2E |
|---|---|---|---|
| `desc+0x18` timingPtr | 全 24 id = `0x11EAF3140` | 全 25 id = `0x11E3EB6A0` | 全 30 mode = `0x11F6182E0` |
| `desc+0x20` areaPtr | 全 24 id = `0x11EAF3120` | 全 25 id = `0x11E3EB680` | 全 30 mode = `0x11F6182C0` |
| 表内容 | area=0x60 B 模板（`+0x18` 起 4×u16=0x10）、timing=0/0xFF 模板 | **前 0x60 B 与 S5 逐字节相同** | **前 0x60 B 与 S5 逐字节相同** |

⇒ **desc 的 area/timing 是机型级共享模板，不是按-id 表**；P3/A4/A5 直接用 S5 的值（`0x11EAF3120/0x11EAF3140`）是正确的，**不存在“缺 per-id area 表”**。per-id 的 area 只在 §三的 body 块。bigcfg 虽 per-id（`desc+0x10`），但 P3 用 slot4（`0x10FA69570`，与 slot19 逐字节同、H_total 6104）已闭合（736h/736b）。

## 六、P3/A4/A5 仍缺的 per-id 字段 + 精确落点（A5 零洞体基 file `0x1BA8` / VA `0x1_1CA37BA8` / PA `0x4_1CA37BA8`）

| # | 字段 | file | VA | PA | 字节 | 现状 → 候选 | 消费者 | 能否补 |
|---|---|---|---|---|---:|---|---|---|
| **F1** | **area 块** `+0x8E..+0xBF` | **`0x1C36`** | `0x1_1CA37C36` | `0x4_1CA37C36` | **50** | S5 id23 3:2 模板 → S9 id24/E mode29 25×u16（§三 donor 值/字节）| **◆ `0x1D3B99B0`**（`SDM+0x9E/+0xAC` memcpy，f0c/f28）→ `0x89B560`/layerA `0x7F26F0` | **能**（纯数据；两候选） |
| F1a | 其中消费者读点 | `0x1C46` / `0x1C54` | `0x1_1CA37C46` / `…C54` | `0x4_1CA37C46` / `…C54` | 14+14 | `+0x9E..+0xAB` / `+0xAC..+0xB9` | 同上 | 能（最小 28 B） |
| F1b | f0c / f28 | `0x1C4A` / `0x1C58` | `0x1_1CA37C4A` / `…C58` | `0x4_1CA37C4A` / `…C58` | 2+2 | `0400`/`0400` → `0800`/`0d00`（=8/13） | ◇ layerA 除数 | 能（判据点） |
| **F2** | **`+0x7C` 逐-id 标志** | **`0x1C24`** | `0x1_1CA37C24` | `0x4_1CA37C24` | **4** | `00000000` → `01000000` | **○**（未钉住；733a 曾名“16:9 标志”） | **能**（4 B） |
| **F3** | **crop1 `+0x46`** | **`0x1BEE`** | `0x1_1CA37BEE` | `0x4_1CA37BEE` | **2** | A5=`1400`(20) → `0000`(S9/E) | ○（crop 非法/CE `0x9DF58C` 候选） | **能**（2 B） |

- **◆ 已排除、不再作为残余**：①TG24 原生 `851/869/1882`（A1 真机仍 fatal，762/763）；②CE case24→default（A4 仍 fatal，765）；③ims26→ims25（A4-ims25 仍 fatal，767）；④body 五字段（A5 仍 fatal，769）。⇒ 774b 的“ims / sensor readout”两项在本族已由 A4/A5 覆盖，**只剩 area 块与 `+0x7C` 未单变量**。
- **◇ 值集两候选（F1）**：(a) **S9/E 原样 25×u16**（A1/P6 谱系；f0c/f28=8/13，与 S5 原生 h1v3 SDM10 canonical 同值 8/0x0D）；(b) **S5 7×u16 重排**（703 候选 sha `8d3554cf…`，f0c/f28=4/4）。两者都未真机证；P6（=a 谱系）**尚未上机**（744/746 仍列“首测”；772d §〇-12 的“已交付”读作离线包交付，不含真机）。
- **◇ B-full 映射**：774b 的 B-full（608 B，clone18 家族）残余面同样是这三族；其 per-id 面 = id18 的 body 布局/area 块/ims 表（map18→preset19）。本轮方法（同三族、同消费者）可直接复用到 B-full，但需按 id18 的 S9 对应体重取 donor（本轮未展开，○）。

## 七、判据与失败分支（单变量、DRAM 易失、每轮只改一项）

1. **测试顺序**：`A5+F1`（50 B area 块，先取 S9 原样候选）→ 仍 fatal 则 `A5+F2`（4 B）→ 仍 fatal 则 `A5+F3`（crop1=0）。三者与 A5 同址，**同一 boot 只装一种**。
2. **三分判据**（每条都要能区分“没触发/触发没生效/生效被清”）：
   - **F1**：断点/只读 `0x89B560` 现场 `SDM+0xA2/+0xB0` 与 out1/out2 ⇒ 回读=8/13 表示 **生效**；仍 4/4 表示 **没生效**（映射/去向错）。同时 10 s REC 看 fatal/ID117 + 取景/录制花屏。**fatal 消失且不花屏 ⇒ area 块是残余根因**；fatal 消失仍花屏/位置变化 ⇒ 闸门过、数据面仍差；仍 fatal ⇒ area 不是（唯一）闸门。
   - **F2**：4 B 回读；fatal 形变/消失 ⇒ 该标志在链上；不变 ⇒ 非闸门（consumer ○，只作排除）。
   - **F3**：2 B 回读；仅当 F1/F2 都不动 fatal 时才做（A5 已用 P6 值 20，故 F3 是“P6 值 vs S9 值”的二选一判决）。
3. **失败分支**：F1+F2+F3 仍 fatal ⇒ 本族 per-id 表（area/ims/sensor readout）**全部收束为非闸门**，按 769/777 顺序转 **A8 class `T1[46]`（file `0x209EA48`，A8 包已建未上机）→ CE NG/返回码 21 处（770 CEBP）→ IEFW `0xBD8C30`**；并接受 app-only 边界（P6 图像无 PD / P1 裁切）。
4. **只读见证点（不上机即可复核）**：`0x1D3B99B0` 的两次 memcpy、`0x89B560` 的 f0c/f28、`0x7F26F0` layerA；`0x982930` resolver 的 w0/返回 body；`0x97B350` CE 记录 `{w21,w20,w19}`；`0x1DB2700`/`0x1DB8060` ims 表首对。全部离线可复算（见 §八）。

## 八、复现（纯离线只读）与边界

```python
import struct,hashlib
S5=open('work/compress_pr_app.bin','rb').read(); S9=open('work/s9unpack/compress_pr.app.bin','rb').read()
b5=bytearray(open('work/s9port/sdm24_pkg/sdm192_id10.bin','rb').read())  # A5 零洞体（P3 基体）
for o,v in [(0x46,0x14),(0x62,2),(0x66,0),(0x8A,1),(0x8C,0x100)]: struct.pack_into('<H',b5,o,v)
b9=S9[0x20BEE58:0x20BEE58+192]                                            # S9 id24 体
f0=lambda b: (struct.unpack_from('<H',b,0xA2)[0], struct.unpack_from('<H',b,0xB0)[0])
print(f0(b5), f0(b9))                                                     # (4,4) vs (8,13)
print(struct.unpack_from('<I',b5,0x7C)[0], struct.unpack_from('<I',b9,0x7C)[0])  # 0 vs 1
assert hashlib.sha256(S9[0x1DB2700:0x1DB2700+744]).hexdigest()[:8]=='47569fd6'
assert hashlib.sha256(S5[0x1DB8060:0x1DB8060+724]).hexdigest()[:8]=='b60ac8cb'
```

- **边界**：本报告全部为离线字节/指令直读与算术；**未连相机、未跑 QEMU/Unicorn、未改包/镜像/NAND/UPD**；`area 块记录逐字段语义`、`+0x7C 语义`、`crop1 消费者`、`E preset29→ims` 均 ○；所有“是否 fatal/是否接受”是判据不是已证。
- **关系**：774b 的“ims/area/sensor readout 未逐条解码”由本文补 area（◆ 50 B+消费者）与 sensor readout（◆ 19 项字段）；ims 由 §四 补全并更正 772d 的 E-MDSEL4 句；A4/A5 的失败下一步据此收敛为 **F1→F2→F3**。

*778b 完。纯本地离线只读；不连相机、不改包/NAND；不提前判死。*
