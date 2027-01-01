# round11 离线分析 · PD_CTX block1 结构 / s78=2「重复候选」/ 下一枪直读设计

> 2026-12-17 · **全程离线**（未连相机、未 stage/apply、未写任何其它文件）
> 代码：`work/compress_pr_app.bin`（36,160,000 B，sha256 前 16 `75a4946f2b762f0b`），capstone 5.0.7 直读
> 地址口径：**file** = app 镜像文件偏移；**VA = file + `0x1_1CA36000`**；**PA = VA + `0x3_00000000`**（即 `0x4_…`）。
> `PD_CTX[6] = 0x1_15C77550`（PA `0x4_15C77550`）；`S=0x1_15C893D8`；`D=0x1_15C89050`；`state=0x1_15C88FE8`；`W=0x1_0F870000`；`P_cur=0x1_0FDF8998`；`cam=0x1_172BC3E0`；`desc10=0x1_1DF36CF8`。
> 证据级：**◆ 证实**（逐指令/逐字节/纯算术）｜**◇ 推断**（控制流＋读数自洽）｜**○ 待证**（缺 live 值）

---

## 0. 一页纸（先看这 16 条）

1. **◆ 今天的 9 个 raw 都在**（`work/round11/pdctx60_*.raw`，mtime 16:04），但**全部是截断读，不是整块**：
   `block0/1.raw` = 96 B（头 0x10 + 前 40 个 s16）；`bit0/1.raw` = 800 B（779 B 位表 + 21 B 探进第二张表）；
   `4phase0/1.raw` = 512 B（= **256 个 u16，仅 3420 个 u16 的 7.5%**：row0 全部 + row1 前 76 格）；`head.raw`=128 B；`flags.raw`=32 B；`cover.raw`=32 B。
   **未找到生成它们的脚本/命令**（round11 与 /tmp 无引用）；下面所有"起点"都是**按内容 + 布局表反推**的（但逐项对得上，见 §1）。
2. **◆ block1 非空、block0 空**：block1 `head=recval=2`、`W/H=41×19`、`ROI=(0,0)`；`bit1` = **351/779 格非零、462/3116 位**（phase0..3 = 118/106/121/117）；`s16[0:40]` 39 个 `0x7FFF` + **1 个 `s16[21]=−1109`**。block0：`head=0`、`bit0` 全 0、`4phase0` 前 256 个 u16 全 0、`s16[0:40]` 全 `0x7FFF`。
3. **◆ 4phase1 与 bit1 逐格全等**：`4phase1.raw`（`+0x85C4` 起 256 u16 = block1 的 **plane2** 前 256 项）里为 1 的 u16 与 `bit1` 的 row0（164 个有效槽）+ row1（已覆盖的 70 个有效槽）**234/234 全等** ⇒ **u8 bit 表 = 4-phase valid mask，bit b = `plane2[180·row+col+2+45·b] ≠ 0`**。`45/256` 只是前 256 个 u16 的抽样，**不能**当成全图密度（全图看 bit1：351/779 格 = 45.1%）。
4. **◆ |s16| 门限**：`W5C8C·(block+0 + 1)`（`0x3808F0` 读 W5C8C=50；`0x380924 madd`）。block1 `head=2` ⇒ **150**；block0 `head=0` ⇒ **50**。`|−1109| = 1109 ≥ 150`（超 7.4×）⇒ 这一格**过不了 main 门**。
5. **◆ 用 bit1 反算「同一评分窗」不空**：按 `0x37EE50` 的 5×3 窗（`W5C80/82=5/3`、`W5C86=64 → 阈值 4`、夹 ROI）对全 779 格算 `Σpopcount(mask)`：**block1 659/779 格 score>4；block0 0/779**。⇒ 60p 录制 s78=2 **不是"score 过不了"**（至少这个 16:04 样态不是）。
6. **◆ s16 唯一真值的窗分**：`idx=21` 的 5×3 窗 score=**9**（>4 过门），`s16=−1109`（≥150 不过）。头 40 格里窗分 >4 的共 23 格，其中 22 格 `s16=0x7FFF`（invalid 哨兵），只有 idx21 是真 s16。**"窗分过 + |s16| 不过" 与 code2 的产生条件完全同型**（◇ 是否被选为候选中心；只有 40/779 个 s16 已知）。
7. **◆ `0x37F420` 不是"|s16−30| 最小"（旧说法要改）**：它扫**候选表**（`sp+0x128`，61 项×0x20，计数在 `+0x7A0`），每项取 `[entry+8]` → 桶，读 **桶+0x10 的 u8**（0..60，`0x3805C0–0x3805D8` 初始化时写 i），选 `|值−0x1E|` 最小的**表项指针**（`0x37F478 ldrb/subs/cneg/cmp/csel`）。**读的不是 s16**；语义上是"列表序号最靠中间（≈30/61）的桶"。
8. **◆ x20 = 本轮当前候选表项指针，不是跨帧"上次接受"**：`0x3808A4 mov x20,x0`（来自 `0x37F4E0` 的初选/仲裁）；唯一一处改选是 `0x380D68 mov x20,x0`（来自 `0x37F420` 的返回）；x20 是 callee-saved 寄存器（`0x380568 stp x19,x20,[sp,#0x20]`，函数返回即丢——**没有跨帧存储**）。"上次接受"是旧措辞，建议改"本轮当前在评的候选表项"。
9. **◆ code2 判据（逐指令）**：`0x380D3C bl 0x37F420` → `0x380D44 cmp x20,x0; 0x380D48 b.eq 0x380E50` → `0x380E50 mov w0,#2; 0x380E54 mov x24,#0; 0x380E58/5C str w0,[out]` → 返回 NULL。**只有走到 0x380D38** 才判重；走到这里的前提是 **score>thr（或 retry 记录把 found 顶起来）+ `|s16| ≥ 50·(head+1)`**（`0x380D0C–0x380D34`）。
10. **◆ 循环只有"一次改选"的机会**：非重复 → `0x380D68 x20=x0` → `b 0x380948` 再评；**下一圈 `0x37F420` 对同一候选表是确定性的，返回同一个 argmin**（x20 已是 argmin）→ `cmp ==` → **第二圈必 code2**。所以"重复候选"更准确是"**复选回同项/选候选无进展**"，不是"和上一帧的候选重复"。
11. **◇ 为什么 60p 录制"总是" code2**：`0x37F4E0` 的默认支（`w0∉{0,1,3}`）在 `[list+0x7a1]≠0`（`0x37FAB0` 合并到候选就置 1，`0x37FE04`）时**自己就调 `0x37F420`**（`0x37F5F8`）→ **x20 初值已是 argmin** → 第一次 `0x380D3C` 就相等 → **立刻 code2**；若初选不是 argmin，也最多改选一次、第二圈必 code2。**"总是"不是概率问题，是这条确定性死循环的结构**。
12. **◆「没有新 PD」的行为要分开看**：**候选表真空**（无候选/全被 u32>1 筛掉）→ `0x37F4E0` 计 0 返回 NULL → `0x380560` 在 `0x3809D0` 处 `cbz x1,0x380B30` 直接返回 NULL（`found` 仍 0）→ `0x380FB0@0x3810D4` → `0x381904` **码 5**（9×5 二次窗过则 3）。**码 2 只可能在"有候选、门过（score>thr，或 retry 记录把 found 顶起来）、残差不过"时出现** ⇒ 60p 录制的 s78=2 **不能**读成"没有 PD/没有数据"；恰恰说明候选表/窗分是活的（旧数据也算数，只要还在块里）。
13. **◇ 16:04 这一轮的画像**：`head1=2` 把阈值抬到 150；bit/窗分很密（659 格过）；唯一真 s16=−1109 远在门外 ⇒ 与"记录成 s78=2"自洽。**对比 17:52 pd4 轮**（bit1 仅 4 个 1、SCORE pass=0）——**块内容轮间差异极大**（◇），不能把 16:04 的"密"外推到 17:52 的"空"。
14. **○ 不能从 raw 直接推出 s78=2**：9 个 raw 里**没有同拍 S+78/S+70/S+A4/state**，也没有 `u32[779]`（能判断候选是否被 u32>1 筛掉）；`s16` 只读 40/779、`plane2` 只读 256/3420；**4phase 的 `+0x358C/+0x85C4` 是每块的 plane2（4-phase 源）**，与 block 内 s16/u32/bit 是两套存储。本轮 raw 是 16:04（16:03 分步装完整栈录制轮之后），不是 17:24 obs5 那轮，**不能与 obs5 直方图逐帧对号**。
15. **○ 一处新发现（layout 收尾）**：block 尾 `+0x155F..+0x186A` 还有**第二张 u8[779] 表**（`0x37AD28` 处 `memset(x28+0xC403,0,0x30B)`，其中 `x28=slot+8 ⇒ slot+0xC40B = block0+0x155F`）；只在 W 配置 bit0 的特殊支（`0x37A294–0x37A2A4`）里逐格 `strb w21`（`w21` 由 W+0x1C64..0x1C6A 插值），同支还写 `s16=0x7FFF/u32=3`（`0x37AE10/0x37AE24`）。**443 未给它定名（○）**；今天 raw 的 800 B 只覆盖它开头 21 B（全 0）。下一枪应一起读。
16. **下一枪（直读、不埋点）**：同 boot、录中 04da:2380，一次 mmap 读 **block0+block1 全 0x186C×2**（1563 u32 each；`pdstream` 现上限 512 words → 4 段/块或把 cap 提到 1563）＋ **flags 32B** ＋ **S+0x70..0xD4**（S78/S70/S74/S98/S9C/SA0/SA4/SA8/SAC/SB0/SD0）＋ **state/eSM/camAA0/D56/D58** ＋ **W+0x5C80..5C8F** ＋ **retry 4×3B @0x15C88FD8** ＋ **desc[0..1]**（`S+A0`/`S+A4` 索引）＋ **P_cur+0xB0/+0xA8/+0xAC/+0x58/+0x60**。**核心判据**：`n_pass(=5×3窗>4)`、`n_pass ∧ |s16|<thr`、`n_pass ∧ |s16|≥thr`、`u32` 直方图、`s16==0x7FFF ⇔ u32==3`、`bit == OR(plane2)`。若 **n_pass∧|s16|≥thr > 0 且 n_pass∧|s16|<thr = 0** ⇒ "score 过、残差门不过 → dup → 码 2"闭环。

---

## 1. 今天 raw 文件盘点（先看内容，不假设）

### 1.1 文件在不在 / 多大 / md5

```
work/round11/pdctx60_block0.raw     96 B   cea318d3dfe66fd833b62ec74c3fd62a
work/round11/pdctx60_block1.raw     96 B   2a3a28ec9ad6f4a92bc2ae282baf4dd2
work/round11/pdctx60_bit0.raw      800 B   6b431bf2da7c9312b3e5c21e67f6591b
work/round11/pdctx60_bit1.raw      800 B   a6cd8c66d0574ce5ef8bbcd48ee74e06
work/round11/pdctx60_4phase0.raw   512 B   bf619eac0cdf3f68d496ea9344137e8b
work/round11/pdctx60_4phase1.raw   512 B   3952dbbf6e6df616004061653bbf3dd6
work/round11/pdctx60_flags.raw      32 B   9e97287c92389e84aebc2c763bc0b160
work/round11/pdctx60_cover.raw      32 B   cb6540bfe0f54a35e1c31451c4696159
work/round11/pdctx60_head.raw      128 B   5eaffd391dedf1e6cfd5ab607f07cacc
```

- 全是 **16:04** 的 mtime；紧邻 16:03 的 `pdmulti_60p_incr.txt`（"分步装完整栈 60p"轮）与 16:07 的 `pdmulti_60p_sfields.txt`。
- `grep -r pdctx60` 在 `work/round11` 与 `/tmp` 的脚本/日志里**无命中**（只有 daily 汇总里一句话）；生成命令没有留档。⇒ 下表的"读哪"是从**内容反推**的（但与 443 §119.50.4 的布局、以及 bit↔plane2 的逐格关系完全对上，可信度 ◆/◇）。

### 1.2 反推的起点 / 覆盖范围

| raw | 反推起点（slot 相对） | 覆盖 | 内容要点 |
|---|---|---|---|
| `head.raw` (128 B) | `+0x000`（slot 头）→ 到 `+0x080` | status(+0) + payload 头 + plane0_0 开头 | `+0=1`(status)；`+8=16155 (0x3F1B)`；`+0x10/+0x12=45/76`、`+0x14/+0x16=45/76`、`+0x18/+0x1A=0/0`；`+0x1C` 起 `0x7FFF`（= block0 的 plane0_0 起点，前 50 u16 全 0x7FFF） |
| `flags.raw` (32 B) | `+0xADE8` | flag0,recval0,flag1,recval1 + 4 u32 | `u32 = [1, 0, 1, 2, 0, 15, 4, 1]` ⇒ **flag0=1 recval0=0 flag1=1 recval1=2**（与已知一致）；后 4 个 u32 = 0,15,4,1 语义○ |
| `block0.raw` (96 B) | `+0xAEAC` → +0x60 | 头 0x10 + s16[0:40] | `head=0`；`+5=0 +6=0 +7=41 +8=19`；`+0xA=626(0x272)` `+0xC=449(0x1C1)`；s16[0:40] 全 `0x7FFF` |
| `block1.raw` (96 B) | `+0xC718` → +0x60 | 头 0x10 + s16[0:40] | `head=2`；同几何 `41×19`,`col0=row0=0`,`+0xA=626,+0xC=449`；**s16[21]=−1109**（`0x3A..0x3B=ab fb`），其余 39 个 `0x7FFF` |
| `bit0.raw` (800 B) | `+0xC100` → +0x320 | 位表 779 B + 21 B 第二表 | 全 0（800/800） |
| `bit1.raw` (800 B) | `+0xD96C` → +0x320 | 位表 779 B + 21 B 第二表 | 779 B 中有 **351 B 非零、共 462 个 bit**；后 21 B（第二表的开头）全 0 |
| `4phase0.raw` (512 B) | `+0x358C` → +0x200 | plane2_0 的 u16[0:256] | 全 0（256/256） |
| `4phase1.raw` (512 B) | `+0x85C4` → +0x200 | plane2_1 的 u16[0:256] | 45/256 个 1（其余 0；没有 0x7FFF） |
| `cover.raw` (32 B) | `+0xDF86`（或 `+0xDF84`？见下） | 覆盖图前 32 B | `b4 00 01 01 …`（31/32 非零）。若起点是 `+0xDF86`，则 `cover[0]=0xB4=180`；若实际读到 `+0xDF84`，则头 2 B 恰是 A8 源=180、后面 30 B 的 1 是覆盖图。**归属○** |

- `cover.raw` 的疑点：`+0xDF84` 是 A8 源（u16），`+0xDF86` 是覆盖图；`b4 00`=180 与 17:52 的 `P_A8=180` 数值一样，两种起点都说得通。下一枪按 `+0xDF84` 连读 0x30F B 一起看即可。
- `head.raw` 的 `+0x14/+0x16 = 45/76` 与 `+0x10/+0x12 = 45/76` 重复一对：**45/76 = W_raw/H_raw**（`0x379B8C–0x379BAC` 从 payload+0xC 取 W/H，`W=min(45,41)=41`、`H=76>>2=19`；`0x379B60/78` 从 payload+0x10/0x12 取 col0/row0=0）。⇒ slot 头里就是 `W_raw/H_raw=45/76` 与 `ROI=(0,0,41,19)`。`+8=16155` 含义未证（旧轮读过 6）○。

### 1.3 raw 的自洽性校验（做过的）

- `bit1` 与 `4phase1`：把 `4phase1` 当 `plane2_1[0:256]`、按 `idx=180·row+col+2+45·b` 展开成 4-phase mask，与 `bit1[row*41+col]` 比较：**row0 164/164 相等、row1 前 70/70 相等**（其余为 padding 槽）→ 位表语义与布局对齐 ◆。
- `block1.head=2` 与 `flags.recval1=2` 一致；`block0.head=0` 与 `recval0=0` 一致 ◆。
- `block0/1` 的 `W/H/col0/row0` 与 payload 的 `45/76/0/0` 按 0x379B60–0x379BAC 公式互推一致 ◆。
- `W5C80..8C` 本 raw 没读；从 17:52 `pd4_aux` 的 live 值取：`5,3,64,64,1,3,50,2`（W+0x5C80..5C8E）——**下一枪必须同拍再读一次**（防轮间变）。

---

## 2. block 结构：精确布局与读法

### 2.1 绝对地址表（PD_CTX[6]，2026-12-17 口径）

`PD_CTX[6]` VA `0x1_15C77550` / PA **`0x4_15C77550`**；`slot+0 = status`，`slot+8` 起是 0xE2B0 payload（`0x37AF10` 冷路径 `memcpy(slot+8 ← DTO,0xE2B0)`；热路径 `memcpy(slot+0xC718 ← payload+0xC710,0x186C)`）。

| 对象 | offset | VA | PA |
|---|---:|---|---|
| slot 头 status | +0x000 | `0x1_15C77550` | **`0x4_15C77550`** |
| slot+8 (payload 首) | +0x008 | `0x1_15C77558` | `0x4_15C77558` |
| raw ROI0（W,H,col,row） | +0x014 | `0x1_15C77564` | `0x4_15C77564` |
| plane0_0 | +0x01C | `0x1_15C7756C` | `0x4_15C7756C` |
| plane1_0 | +0x1AD4 | `0x1_15C79024` | `0x4_15C79024` |
| plane2_0（4phase0） | +0x358C | `0x1_15C7AADC` | **`0x4_15C7AADC`** |
| plane0_1 | +0x5054 | `0x1_15C7C5A4` | `0x4_15C7C5A4` |
| plane1_1 | +0x6B0C | `0x1_15C7E05C` | `0x4_15C7E05C` |
| plane2_1（4phase1） | +0x85C4 | `0x1_15C7FB14` | **`0x4_15C7FB14`** |
| flag0 / recval0 / flag1 / recval1 | +0xADE8 / …EC / …F0 / …F4 | `0x1_15C82338` … | `0x4_15C82338` … |
| **block0** | +0xAEAC | `0x1_15C823FC` | **`0x4_15C823FC`** |
| **block1** | +0xC718 | `0x1_15C83C68` | **`0x4_15C83C68`** |
| bit0 = block0+0x1254 | +0xC100 | `0x1_15C83650` | `0x4_15C83650` |
| bit1 = block1+0x1254 | +0xD96C | `0x1_15C84EBC` | `0x4_15C84EBC` |
| A8 源（u16） | +0xDF84 | `0x1_15C854D4` | `0x4_15C854D4` |
| 覆盖图（779 B） | +0xDF86 | `0x1_15C854D6` | `0x4_15C854D6` |

子数组（绝对 PA，便于下一枪）：
- block0：base `0x4_15C823FC`；s16 `0x4_15C8240C`；u32 `0x4_15C82A24`；bit `0x4_15C83650`；第二表 `0x4_15C8395B`。
- block1：base `0x4_15C83C68`；s16 `0x4_15C83C78`；u32 `0x4_15C84290`；bit `0x4_15C84EBC`；第二表 `0x4_15C851C7`。

### 2.2 block 字节偏移表（每块 `0x186C = 6252 B`）

**总式**：`0x10 头 + 0x616 s16 + 2 pad + 0xC2C u32 + 0x30B bit + 0x30B 第二表 + 2 pad = 0x186C`。`block0 = slot+0xAEAC`，`block1 = slot+0xC718`（差 `0x186C`）。

| off | size | 类型 | 字段 | 语义 / 证据 |
|---:|---:|---|---|---|
| `+0x000` | 4 | u32 | **head（=recval）** | `0x379B58 str w3,[x7]`，`w3 = flag 槽 +4`（`slot+0xADEC/+0xADF4`）；block1=2、block0=0。**不是独立 tag**。 |
| `+0x004` | 4 | u32 | — | 本次 raw=0（语义○） |
| `+0x005` | 1 | u8 | **col0** | `max(u16[slot+0x18]−2,0)`（`0x379B60–0x379B74`）；raw=0 |
| `+0x006` | 1 | u8 | **row0** | `u16[slot+0x1A] >> 2`（`0x379B78–0x379B88`）；raw=0 |
| `+0x007` | 1 | u8 | **W** | `min(u16[slot+0x14], 41)`（`0x379B8C–0x379B98`）；raw=41（W_raw=45） |
| `+0x008` | 1 | u8 | **H** | `u16[slot+0x16] < 0x4D ? (u16>>2) : 19`（`0x379B9C–0x379BAC`；本轮 76→19，两支同值）；raw=19（H_raw=76） |
| `+0x009` | 1 | u8 | — | raw=0（○） |
| `+0x00A` | 2 | u16 | 饱和/比例量 | `0x379C10 strh w2`：`(1 − x)·10000/2` 型；raw=**626** |
| `+0x00C` | 2 | u16 | 饱和/比例量 | `0x379C38 strh w2`：同型；raw=**449** |
| `+0x00E` | 2 | u16 | — | raw=0（○）；之后即 s16 |
| `+0x010` | **1558** | **s16[779]** | 逐格有符号残差/离焦量 | 索引 `idx = row*41 + col`（row 0..18，col 0..40）；valid 写点 `0x37AB80`，invalid 写点 **`0x37A7EC`（`0x7FFF`）**；`0x37DF60` 的 mode1=`T[row]+trunc(P_A8·s16/(100000·P_60))` / mode2 查表；`0x380D0C–0x380D34` 的 `|s16|` 门。**`0x7FFF` = stage-B invalid 哨兵** |
| `+0x626` | 2 | pad | — | 对齐 4 |
| `+0x628` | **3116** | **u32[779]** | stage-B 质量/状态码，**0/1/2/3** | `0x37EEF0` 读 `[x1 + idx*4 + 0x628]` → LUT `0x37EF90 = {4,2,1,0}`（**u32=0 最好**）；`0x37A804` 写 **3**=invalid；u32 由 stage B 的 `w6` 阈值分档（`>0xC7→0`、`0x9F<w6≤0xC7→1`、`≤0x9F→2`、invalid→3）；**与 bit 表独立**（u222）。`0x380560` 的候选早筛 `0x380708`/`0x38070C` 读 `[x0+0x8a8]` 要求 ≤1（旧笔记 `main_earlyexit` 的「u32[block 侧 +0x8a8]」口径；是否与 `+0x628` 同一表未逐字节对基址，○——但语义都是 u32 0/1 才做候选中心） |
| `+0x1254` | **779** | **u8[779]** | **4-phase valid mask（bit0..3）** | `0x37A2EC memset(…,0,0x30B)`（`x20=block+0x1254`）；`0x37A348–0x37A3C4` 逐格：4 条 phase line 的 u16 非零 → `OR 1<<b` → `strb`（`0x37A3C4`）。**bit b = `plane2[180·row+col+2+45·b] != 0`**（raw 逐格实锤）。`0x380560` 评分时对每格 popcount（arg10|arg11 OR → 8 bit） |
| `+0x155F` | **779** | **u8[779]** | **第二张表（未定名）** | `0x37AD28` `memset(x28+0xC403,0,0x30B)`（x28=slot+8 → slot+0xC40B=block0+0x155F）；只在 W 配置 bit0 特殊支（`0x37A294–0x37A2A4 tbnz bit0`）里 `0x37AE28 strb w21`（`w21` 由 W+0x1C64..1C6A 插值）；同支同时写 `s16=0x7FFF` 与 `u32=3`（`0x37AE10/0x37AE24`）。**443 未定名 ○** |
| `+0x186A` | 2 | pad | — | 到 `+0x186C` 结束 |

> 备注：`W` 在 5×3 窗里是 `hw=min(W5C80=5, block[7])`、`hh=min(W5C82=3, block[8])`（`0x37EE58–0x37EE84`），本轮 41×19 ⇒ 满 5×3。
> `plane0/1/2` 不在 block 里：block0 的 3 张在 slot `+0x1C/+0x1AD4/+0x358C`；block1 的 3 张在 `+0x5054/+0x6B0C/+0x85C4`（来自 `flow_master_v2` DTO 偏移换算：block0 plane2 DTO+0x3584→slot+0x358C 等）。**每张 0x1AB8 = 19×180 u16**，`addr = base + 2·(180·row + col + 2 + 45·b)`。今天读到的 `4phase1` = block1 的 **plane2** 前 256 项。

### 2.3 读法（PA → 数值 → 统计）

- 一律 **PA = `0x4_15C77550` + slot offset**（不是 `0x3_…`）；读 `/dev/exmem` 走 `devmem3`/`pdstream`（`/dev/mem` 读不到 `0x4_…` 区，见 console 交接 §3.1）。
- 单帧整块：`block1 PA 0x4_15C83C68`，读 **0x186C = 6252 B = 1563 个 u32**（block0 同理 `0x4_15C823FC`）。
  - 现有 `pdstream` 单次 `n_words` 上限 512（2048 B）→ 需 4 段；**建议直接把 `pdstream` 的 cap 放到 1563（只改宿主读工具，不是探针）**，或新写一个只读 mmap reader。`pdmulti` 只有 32 个字段，装不下 2337 个格，不合适。
- 解码（小端）：
  ```python
  import struct
  H,L = 0x15C83C68, 0x186C          # block1 PA(低32), len
  s16 = struct.unpack_from('<779h', buf, 0x10)
  u32 = struct.unpack_from('<779I', buf, 0x628)
  mask= buf[0x1254:0x1254+779]
  bit2= buf[0x155F:0x155F+779]     # 第二表（未定名）
  ```
- 统计口径（下一枪的统一口径）：
  - `n_bit = sum(m != 0 for m in mask)`；`n_bits = Σ bit_count(m)`；逐位 `[Σ(m>>b)&1 for b in 0..3]`；逐行 `[Σ bit_count(mask[r*41:(r+1)*41]) for r in 0..18]`；mask 直方图 0..15。
  - `hist_u32 = Counter(u32)`（0/1/2/3）；`n_u32_le1`（可作候选中心的格数）；`bad_equiv = count((s16==0x7FFF) != (u32==3))`（应≈0；两者同步写）。
  - `thr_s16 = W5C8C*(head+1)`；`n_s16_real = count(s16!=0x7FFF)`；`n_s16_lt = count(abs(s16)<thr_s16)`。
  - 窗分：对每格 (r,c) 取 `[r−1..r+1]×[c−2..c+2]` 夹 ROI，`score = Σ bit_count(mask[idx] | mask_arg11[idx])`；`thr = ((W5C86<<6)*(4*hw*hh)+0x8000)>>16`（=4）；`n_pass = count(score>thr)`；交叉 `n_pass_and_lt` / `n_pass_and_ge`。
  - 一致性：`count(mask[n] != OR_b(plane2[180r+c+2+45b]!=0))` 应 0；`head == recval`。

---

## 3. 从 today raw 能读到的（以及推不出的）

### 3.1 raw 逐项

**block1（`+0xC718`）**
- `head=2` → `thr_s16 = 50*(2+1)=150`；`col0=row0=0`，`W=41,H=19`；`+0xA=626`，`+0xC=449`。
- `s16[0:40]`：**39×`0x7FFF`，`s16[21]=−1109`（`0xfbab`）**；`|−1109|=1109`，**≥150**（7.39×）。
- `bit1`：**351/779 格非零（45.1%）**，**462/3116 bit**；逐 phase = **[118,106,121,117]**；逐行 = `[32,25,37,33,22,14,20,16,23,25,22,22,21,8,39,30,21,30,22]`（和=462）；mask 直方图：`0:428, 1:72, 4:65, 8:63, 2:56, 12:20, 3:13, 9:12, 10:12, 6:12, 5:11, 7:5, 14:5, 13:2, 11:2, 15:1`（单 bit 格 256、多 bit 格 95）。
- `4phase1`（plane2_1 前 256 u16）：45 个 1；**45 = row0 的 32 + row1 的 13**（bit1 row0=32/row1=25，已覆盖部分 13）。与 bit1 全等。
- 窗分反算（用 bit1、夹 ROI、5×3、thr=4）：**659/779 格 >4**；`idx21` 窗分 **9**（>4）。
  - ⚠ 这是对全部 779 个中心位置穷举的结果；真实评分只评候选表里的 ≤61 个中心/块（`0x3805B8` 的 61 桶上限），不能把 659 当 `n_pass` 的必有值；它只证明"bit/score 面并不缺"。
- 头 40 格里窗分 >4 的 23 格：只有 `idx21` 是真 s16（其余 22 格 `0x7FFF`，按"invalid→s16=0x7FFF∧u32=3"则它们会被 u32>1 筛掉）。

**block0（`+0xAEAC`）**
- `head=0`（thr_s16=50）、几何同 41×19；`s16[0:40]` 全 `0x7FFF`；`bit0` 全 0；`4phase0` 前 256 u16 全 0；窗分 0/779。
- ⇒ 就这个样态：**block0 空，block1 有 462 bit**。按 §119.50.4 的「趟0 单块 / 趟1 OR 两块」：若 `S+A4=0`（desc0→block0），趟1 的 `arg10=desc[+0x10]=1, arg11=desc[+0xC]=0` ⇒ **OR(block1, block0) = block1 的 462 bit**，仍有 659 格 score>4。所以即便 main 走 block0，OR 后评分也不缺。

**flags / head / cover**
- flags：`flag0=1 recval0=0 flag1=1 recval1=2`（+ `0,15,4,1` 未知）。
- head：status=1；`slot+8=16155`；`45/76`（W_raw/H_raw）在 `+0x10/+0x14` 两处；`+0x1C` 起 0x7fff（=plane0_0 开头）。
- cover：`b4 00` + 30×`01`（31/32 非零）；起点/TBD。

### 3.2 可以下的结论（◆/◇）

- ◆ **这一轮（16:04 快照）的 PD 输入不是"空"**：block1 位表 45% 格、462 phase bit；按同口径窗分 659/779 过门。所以如果该轮 s78=2，**不是"没有 PD/没有分数"**，更像是**过了 score 后卡 |s16| 门**（唯一真值 −1109 是反例，39 个 0x7FFF 是 invalid）。
- ◇ **与 code2 机制自洽**：`idx21`（唯一真 s16）窗分 9 过 score、|s16| 1109 远过 150 ⇒ 该候选走 `0x380D38` 判重。若它是被选中的中心，`0x37F420` 必返回同一项或改选后下一圈回同项 → **code2**。
- ◇ **头 40 格中"能过 |s16| 门"的格为 0**（真 s16 只有 −1109；其余 0x7FFF invalid，且按 invalid⇒u32=3、候选早筛 u32>1 会被跳过）。如果全 779 格是同型（s16 大/invalid 多），那 main 就几乎为 0 —— 与 obs5 录制 `s78=2:307,6:5 (main 0)` 同向。
- ○ **不能直接证 s78=2**：raw 无同拍 S+78/S+70/S+74/S+A4/state/u32；40/779 s16、256/3420 plane2；也不知道这份快照是 16:03 录中还是录后/预览。**必须下一枪补齐**。
- ◇ **轮间差异**：17:52 pd4 轮 `bit1 total_sum=4`（几乎空）、`SCORE pass=0`；16:04 这轮 bit1 462 bit、659 格 score pass —— 两轮块内容差一个量级。不要用一轮的"密/空"给 60p 下普遍结论。

### 3.3 现有数字里可能的坑

- **`45/256` 不是 plane2 密度**：它只是前 256 个 u16（row0 全部 + row1 前 76 格；基 3420 u16 的 7.5%）。全图密度只能用 bit1（351/779 cells，462/3116 phase bits）。
- **`head=2` 不是"tag=2"**：`+0` 是 recval/head（`0x379B58` 从 flag 槽 +4 写），同时决定 s16 门限（head+1 倍）。旧笔记里叫"tag"容易误解。
- **`s16=0x7FFF` 是 invalid**，不是 32767 的物理残差。`u32==3` 与之同步写；若下一枪发现 `(s16==0x7FFF) XOR (u32==3)` 数量大 → 可能是第二张表/特殊支（`0x37AD58` 那支也会同时写 0x7FFF+3）或读错位。
- **`block1` 的 4phase 只在 `+0x85C4`**，不在 block 内；别把 `0x85C4` 当 block1 字段。
- `block+0x628` 的 u32 与 `+0x1254` 的 bit **互不派生**（u222）；`bit` 空也能 u32 过门（弱 main），`bit` 密也可能 s16=0x7FFF/u32=3（假 main）。

---

## 4. s78=2「重复候选」机制（指令级）

### 4.1 涉及的数据结构（`0x380560` 栈上）

- `0x380560` 入口：`sub sp,sp,#0x28d0`；传参在 `[sp+0x28d8..]`。
- **61 个桶**：`sp+0x8d0` 起 `61×0x18 B`；初始化 `0x3805B8–0x3805D8`：每桶 `+0x10 = i`（u8，0..60）、`+0x12 = 0`（u16 计数）、`+0/+8 = 自指针`（空链）。桶按扫描/接受顺序占用（`w19` 自增，`0x3807C4 sxtw x19,w9`）。
- **候选表（list）**：`sp+0x128` 起 `61×0x20 B`，计数在 `sp+0x128+0x7A0 = sp+0x8C8`（`[x+0x7a0]`），另有 `[x+0x7a1]` 标志（`0x37FE04`，有候选置 1）。
  - entry 字段（`0x37FAB0` 填）：`+0x00/+0x08/+0x10` = 桶/链指针，`+0x18` = u16 分数/计数。
- 表由 `0x38088C bl 0x37FAB0` 从 61 桶**合并/去重**生成；随后：
  - `0x3808A0 bl 0x37F4E0`（初选/仲裁）→ **`0x3808A4 mov x20,x0`**（本轮的"当前候选表项"）。
  - 每轮 `0x380948 bl 0x380170`（用 x20 的链找具体候选记录 x27）→ 评分。
  - 评分：`0x380C00–0x380CE4` 5×3 窗 popcount（读 `block(arg10)+0x1254+row*41+col`；`arg10==arg11` 单块，否则 OR）。
  - `0x380CE0 cmp w0,w13; 0x380CE4 b.ls 0x380E00` → **score≤thr 失败**；`>` 过。
  - 过门 → `0x380CFC` 置 `found=1`（`[sp+0x2900]`/`[sp+0x155]`）→ `0x380D08 cbz x27,0x380D38`：
    - 有候选记录：算 `s16` → `0x380D20 ldrsh` → `abs` → `0x380D2C w1=W5C8C*(head+1)` → `0x380D30 cmp w1,w0; 0x380D34 b.gt 0x380E64`。
    - **若 thr > |s16| → `0x380E64`: out=0、x24=x27 返回 main。**
    - **否则落到 `0x380D38`：判重。**
  - 判重（**就是 code2 这条**）：
    ```
    0x380D38  ldr  x0,[sp,#0x98]      ; = sp+0x128 候选表基
    0x380D3C  bl   0x37F420           ; 扫候选表 → 返回 entry 指针
    0x380D44  cmp  x20,x0
    0x380D48  b.eq 0x380E50           ; 相等 → code2
    0x380D4C..0x380D64  写 retry 状态字节
    0x380D68  mov  x20,x0             ; 否则 x20←新条目，回到循环
    0x380D6C  b    0x380948
    ...
    0x380E50  mov  w0,#2
    0x380E54  mov  x24,#0             ; 返回 NULL
    0x380E58  ldr  x1,[sp,#0x28f8]    ; = out 码指针
    0x380E5C  str  w0,[x1]            ; out[0]=2
    0x380E60  b    0x3809C4           ; 走公共尾 → NULL
    ```
  - 之后：`0x380FB0` 在 `0x381084` 看 `found(sp+0x155)`：=1 → 0x3810AC 看 `[sp+0xb8]`（0x380560 返回）为 NULL → `cbz → 0x3810C4 ret`（没走 main 写回）；out 码 2 经 `0x3825D0` → `0x388470 str → S+78=2`；`S+78>1` 的 other 帧不写 `S+70/74/7C/80/4/B0`、`state∉1..6` 时 `D2` 杀 `w21` → 不 CALL。
  - 另有一条**"retry 记录"**把 `found` 顶起来的路：`x26` 是 3 B 记录（`0x15C88FD8+6·arg10+3·zone`；`[0]=valid,[1],[2]=计数`；W5C88=1、W5C8A=3）。
    - score 过但 `x26[0]==0` → `0x380E74`：`x26[1]++`，`W5C88≤x26[1]` → `0x380F44` 置 `x26[0]=1` 再 `goto 0x380CFC`（found=1）。W5C88=1 ⇒ **第一次 score 过（记录尚未转正）就把 `x26[1]` 加到 1 → 转正**。
    - score 不过且 `x26[0]==1` → `0x380E0C`：`x26[2]++`，若 `W5C8A(=3) > x26[2]` → `0x380E34 b.hi 0x380CFC`（found=1）→ 照样走 |s16| 门→判重。
    - 所以 **found=1 不一定等于 score 过**；`found` 也可能来自 retry 记录（下一枪要读这 4 条 3 B 记录）。

### 4.2 `0x37F420` 到底做什么（逐指令）

```
37F420: stp x19,x20,[sp,#-0x40]!
37F42C: ldrb w1,[x0,#0x7a0]        ; 候选表计数
37F430: cbz  w1,0x37F4C0           ; 0 → return NULL
37F440: w20 = 0x7fffffff (best); x22=0 (best entry)
37F458: loop i=1..count:
37F464:   ldr x0,[x19,#8]           ; entry+8 → 桶
37F468:   cmp x0,#0; cset w0,ne; bl 0x98b440   ; 日志/空检查
37F474:   ldr x0,[x19,#8]
37F478:   ldrb w1,[x0,#0x10]         ; 桶+0x10（0..60）
37F47C:   subs w1,w1,#0x1e           ; v−30
37F480:   cneg w1,w1,mi               ; |v−30|
37F484:   cmp w1,w20
37F488:   csel w0,w1,w20,le           ; best = min
37F48C:   mov w20,w0
37F490:   csel x22,x22,x19,gt          ; best entry = x19 (when improved)
37F494:   add x19,x19,#0x20            ; next entry
37F498:   ... loop
37F4AC:   mov x0,x22; ret
```
- 返回的是 **entry 指针**（`sp+0x128 + i*0x20`），不是 s16、不是 bool。
- 读的 `[entry+8]` 是桶指针（`0x37FAB0` 在 0x37FBE4/0x37FC18/0x37FE54/0x37FF6C 等写 entry+0/+8/+0x10=桶）；`桶+0x10` 是 `0x3805C0–0x3805D8` 写下的 **序号 i（0..60）**，全函数没有别的写者（`grep strb` 仅 0x3805C0 一处给 +0x10）。
- ⇒ **旧描述「选 |s16−0x1e| 最小者」应改为「选桶号（0..60）离 30 最近的候选表项」**。它不读 s16/u32；是对**候选列表**的确定性选择（`○` 它是否就是设计上的"位置分箱/中心偏置"，从指令只能看到序号；不要在当前证据下叫它"s16 中心"）。
- `0x37F4E0` 的初选规则（供对照）：`w0` 参数（来自 0x3808A0 的 `[sp+0x28e8]`）：
  - `w0==1` → 返回 entry0（`0x37F56C`）；
  - `w0==0` → 返回最后一个 entry（`0x37F5C4–0x37F5DC`）；
  - `w0==3` → 选 `u16[entry+0x18]` 最小的 entry（`0x37F57C–0x37F5C0`）；
  - 其它 → 若全局 config bit6 或 `[list+0x7a1]≠0` → **调 `0x37F420`（`0x37F5F8`）** 返回（→ 初选就是 argmin！）；否则选 `u16[entry+0x18]` 最大的（`0x37F530–0x37F568`）。
- **`x20` 的语义**：`0x3808A4` 取 `0x37F4E0` 的返回（初选）；`0x380D68` 仅在"非重复"时改为 `0x37F420` 的结果。没有跨帧保存（x20 是 callee-saved 寄存器；入口 `0x380568` 存 [sp+0x20]，返回 `0x380B34` 恢复）。→ **"本轮当前候选表项指针"**；旧说"初选/上次接受"里的"上次接受"应删。

### 4.3 为什么 60p 录制中"总是" code2

1. **只看 0x380560 内部，code2 是确定性终局**：`0x37F420` 是候选表的纯函数。若初选 x20 不是 argmin → 第 1 次 `0x380D3C` 返回别的 → `x20←它`，回 `0x380948`；再走一遍时 `0x37F420` 返回同一个 argmin → `cmp` 相等 → code2。若初选已是 argmin（`0x37F4E0` 默认支调 0x37F420 的情况），**第一次比较就相等 → 立刻 code2**。最多两次评分循环。→ "重复"是**本轮选候选没有更优可换**，不是"和上一帧候选相同"。
2. **60p 录制为什么会把"这轮只有 code2"跑满**：结合 §3 的 16:04 raw：
   - bit 表密（462 bit / 351 格 = 45.1% 格有 ≥1 phase）→ 5×3 窗分 659/779 格 >4 → **score 门大面积通过**，`found=1`；
   - s16 唯一真值为 −1109（≥150）；其余 39/40 是 0x7FFF（invalid，会被 u32>1 早筛，或 if 当候选则 |s16|=32767≥150 同样不过）。
   - ⇒ 走到 `0x380D38` 的概率高，而 `0x380D38` 的出口被 `0x37F420` 的确定性锁死为 code2。
   - 另有 `retry` 路（W5C88=1/W5C8A=3）能在 score 不过时也把 `found` 顶起来（`0x380F44`/`0x380E34`），同样汇入 s16 门→判重；所以即使某拍 score 没过，记录里仍是 code2（需下一枪读 retry 记录分辨）。
3. **"没有新 PD"分两种**：
   - **候选表真空**（0 候选：u32 全 >1 / s16 全 0x7FFF / 无有效 phase）：`0x37F4E0` 见 `[x+0x7a0]==0` → `0x37F7DC`/`0x37F4C0` 返回 0 → x20=0 → `0x380170` 入口 `cbz x1 → 0x38028C 返回0` → `0x3809D0 ldr x1,[sp,#0xe8]; cbz → 0x380B30` 返回 NULL（x24=0）→ `0x380FB0@0x3810D4`（found=0）→ `x0=NULL` → `0x381904` **out=5**（若 9×5 二次窗过 → 3）。**不是 code2。**
   - **只是没有"新"PD（旧块还在，或块被上一帧/预览残留填着）**：候选表仍非空、score 仍过、s16 仍旧值（大/invalid）→ 照样走 code2。⇒ **60p 录制的 s78=2 与"没有新 PD"并不矛盾，但它要求"块里还有候选/位表"（旧数据也算）**；若某拍 block 真的被清空（如冷路径 flag=0）才会变 5/6。
4. **"s78=2 为什么没有 main"**：main 的唯一入口是 `0x380E64`（`thr > |s16|` → out=0, x24=x27）；本样态唯一真 s16 是 −1109 ≥ 150 ⇒ 该门不过。code2 被 `0x380FB0` 在 `0x381084`（found 非 0）后、`x0=NULL` 处 `0x3810AC–0x3810C4` 直接 return，**不写 out[0]=0/1、不走 `0x381140` 的 main 回写**。→ main=0 → 无 `S+70/74` → state?（obs5：state 全 0）→ `S+78=2` 的 other → D2 (`state∉1..6`) 杀 `w21` → 不 CALL。这就是"没有 main → 无镜头命令"的闭环。

---

## 5. 下一枪：直读（不埋点）观测设计 —— 看「评分输入」长什么样

### 5.1 目标（先定判据，再上机）

同一 **60p FULL 16:9 59.94p 录制**（完整栈；`eSM=42`、`s78=2` 为主）中，在 **同 boot、录中** 用 04da:2380 控制台的 `/dev/exmem` 直读（devmem3/pdstream；**不装任何探针、不改任何代码/表/阈值**）取**一帧完整的评分输入**：

1. `block0`、`block1` 的 **整块 0x186C**（要 `u32[779]`、完整 `s16[779]`、`bit[779]`、第二表）；
2. 同拍/邻近的 `S` 状态（`S+78`、`S+A4`、`S+A8/AC`、`S+B0/D0`、`S+70/74`、`S+98/9C`、`S+A0`）、`state`、`eSM`、`D56/D58`；
3. 阈值 `W+0x5C80..5C8F`、`desc[0..1]`、retry 4 条记录、`P_cur+0xB0/+0xA8/+0xAC/+0x58/+0x60`。

**核心问题**：s78=2 的那一帧，到底是 (i) `u32` 把候选筛空了；(ii) score 过但 `|s16|` 门不过；(iii) score 不过靠 retry 记录顶 found=1；(iv) `0x37F420` 重选同一项。用直读的完整表 + 窗分反算，把这些分开。

### 5.2 要读的地址 / 长度（PA = VA + 0x3_00000000）

**A. 主输入（必读）**

| # | 内容 | PA | 长度 | 说明 |
|---:|---|---|---:|---|
| A1 | `block0` 整块 | `0x4_15C823FC` | `0x186C` (6252 B) | 含头/s16/u32/bit/第二表 |
| A2 | `block1` 整块 | `0x4_15C83C68` | `0x186C` | 同上 |
| A3 | flags/recval + 邻域 | `0x4_15C82338` | 32 B | `u32[0..7]`（flag0,recval0,flag1,recval1,…） |
| A4 | slot 头（status/W_raw/ROI） | `0x4_15C77550` | 0x40 B | status, +8, W/H_raw, col0,row0 |
| A5 | `S+0x70..S+0xD4` | `0x4_15C89448` | 0x64 B | S78/S70/S74/S98/S9C/SA0/SA4/SA8/SAC/SB0/…/SD0 一次读全 |
| A6 | state | `0x4_15C88FE8` | 4 B | u32 state 0..8 |
| A7 | eSM / camAA0 / D56 / D58 | `0x4_172BDBC4` / `0x4_172BCE80` / `0x4_15C890A6` / `0x4_15C890A8` | 4 / 2 / 1 / 1 B | eSM=42(0x2a) 录；camAA0=5；D56=2；D58=2 |
| A8 | W 阈值块 | `0x4_0F875C80` | 16 B | W5C80=5、82=3、84=64、86=64、88=1、8A=3、8C=50、8E=2 |
| A9 | retry 记录（4×3B） | `0x4_15C88FD8` | 16 B | `+6·arg10+3·zone` → 0,3,6,9；`[0]=valid,[1],[2]` |
| A10 | `desc[0..1]` | `0x4_1DF36CF8` | 0x28 B | 10×0x14：`+4, +8=2, +0xC(主块), +0x10(次块)`；确认 `arg10/arg11` |
| A11 | `P_cur` 关键字段 | `0x4_0FDF89F0`(+58,+60) / `0x4_0FDF8A40`(+A8) / `0x4_0FDF8A48`(+B0) | 各 8/4 B | `mode`, `P60`, `P_A8`, `P_cur+B0`（判 `S+A4` 一致性） |

**B. 可选对照（同帧；便宜就带）**

| # | 内容 | PA | 长度 | 说明 |
|---:|---|---|---:|---|
| B1 | `plane2_1` 全 | `0x4_15C7FB14` | `0x1AB8` (6840 B) | 验证 `bit == OR(plane2)` 全表 |
| B2 | `plane2_0` 全 | `0x4_15C7AADC` | `0x1AB8` | 同上 |
| B3 | cover 全 | `0x4_15C854D6` | 0x30B | 覆盖图（779 B） |
| B4 | A8 源 | `0x4_15C854D4` | 2 B | u16 |
| B5 | `D+0x40..0x60` | `0x4_15C89090` | 0x20 B | D56/D58；zone 记录如需要 |
| B6 | `7C/80/84`、`S+3C/40` 等 | `P_cur+0x7C..` / `S+0x38..` | — | 可选（本问题不必） |

**读法**：`pdstream`（现上限 512 u32 = 2048 B）→ block 的 1563 u32 要 4 段/块；**建议把 `pdstream.c` 的 `n>512` 上限放开到 1563 并把输出缓冲调大（>16 KB），或写个 `pdblock` 一次 mmap 读 0x186C**（只读工具，不算探针；不要改固件）。`devmem3` 单字循环也可做小字段（A3–A11），但整块要用 mmap 读。
**时机**：录中 3–5 s 内读一次（或连读 3 次 200 ms 间隔，取 `s78=2` 的那些样本）；**同 boot**（电源周期后 PD_CTX=0 就白读）；读前/读后各用 `pdmulti` 打一行 S78/eSM/state（确认读的是录制帧，不是 idle/预览）。
**安全**：只读 `/dev/exmem` mmap；不写 PA；不动 NAND/loader1/program#0/EEPROM/F 区；console 不稳就靠 conloop v3 自愈。

### 5.3 统计与判据（写成一页脚本，输出直接给 verdict）

```
u32 h[4] = Counter(u32)
n_bit = Σ(mask!=0); n_bits=Σpopcount(mask); phase[4]=Σ(mask>>b)&1
thr_s16 = W5C8C*(head+1)        # block1: 150; block0: 50
n_real = count(s16!=0x7FFF); n_lt = count(|s16|<thr_s16)
bad_equiv = count((s16==0x7FFF) != (u32==3))
for each center (r,c):
   sc = Σ_{r-1..r+1,c-2..c+2 ∩ ROI} popcount(mask[idx_{arg10}|mask_{arg11})  # 单块时 OR 另一个
   thr = ((W5C86<<6)*4*hw*hh+0x8000)>>16  # 5×3, W5C86=64 → 4
n_pass = count(sc>thr)
n_pass_lt = count(sc>thr and |s16|<thr_s16)
n_pass_ge = count(sc>thr and |s16|>=thr_s16)
```

| 判据 | 若观察结果… | 结论 |
|---|---|---|
| **K1 数据源** | `n_bit0+n_bit1`≈0 且 `s78=2` | 不可能（无候选必 `0x381904` 码5/3）；先查读数时点/块选择/是否读了 `PD_CTX[6]` 而是别的 slot |
| **K2 候选** | `u32<=1` 的格数 `n_u32_le1` == 0 | 候选表会被早筛清空 → 应码5；若仍 2 ⇒ 候选早筛不是按 `block+0x628`（或走的是另一块/`0x382C38`）→ 需复核 |
| **K3 分数门** | `n_pass == 0` 但 s78=2 | 看 retry：`0x15C88FD8` 4 条记录是否有 `[0]=1`（W5C88=1/W5C8A=3 会把 found 顶起来）；若无 → score 口径/读块错 |
| **K4 残差门** | **`n_pass_ge > 0` 且 `n_pass_lt == 0`** | **闭环**：score 过、|s16| 不过 → `0x380D38` → 0x37F420 同项 → **码2** |
| **K4′** | `n_pass_lt > 0` 且 s78=2 | s16 门不是唯一；查是不是 `0x380E64` 的 `thr > |s16|` 用的块/索引不同、或 x20 不在这些 pass 格里（`0x37F420` 选了别的桶） |
| **K5 一致性** | `bit != OR(plane2)` 或 `bad_equiv` 大 | 布局/读错/走的是 `0x37AD58` 的特殊支（同时写 7FFF+3） |
| **K6 块选择** | `S+A4` 与 `P_cur+0xB0` 不等 或 `desc` 的 `+0xC/+0x10` 与 `arg10/arg11` 对不上 | 先修 `S+A4`/desc 读法（`S+A4` 是字节；`S+A4 = (P_cur+0xB0≠0)`） |
| **K7 记录** | 上述都通过、s78=2 | 按"K4 闭环"写结论；并记 `retry` 记录值、`W5C88/8A`、`head` |

**额外对照**（同一把尺）：
- **预览**（`eSM=46`，`s78∈{0,1,5,6}` 混合）：同读 block0/1 + S；若预览有 `n_pass_lt > 0`（s16 小）而录制 `n_pass_lt=0` → "录制 s16 残差大/坏"是录制特有。
- **30p golden**（可选）：同量测的正对照。
- **`s78=2` vs `s78=0/1` 的差**：若只在 s16 分布（而不是 bit/u32）上分开 ⇒ 病因锁定在 s16 产生端（stage B / plane0-1 / W 阈值），不在 `0x380560` 窗分。

### 5.4 预期读数（“如果假设对，应看到什么”）

- 录制 `s78=2` 帧：`S+78=0x00000002`、`S+70=0x030B1329`、`S+74=0xFF800000`（哨兵）；`state=0`；`eSM=42`；`head1=2 head0=0`；`bit1` 非零（16:04 样态 462 bit）；`n_pass`≫0；**`n_pass_ge>0`、`n_pass_lt≈0`**；`n_u32_le1>0`；`(s16==0x7FFF)≡(u32==3)` 成立；`bit==OR(plane2)` 成立。
- 若 `S+A4=1`（desc1→block1）or 0（趟1 OR）都行；`arg10=desc[S+A4][+0xC]`、`arg11=desc[S+A4][+0x10]` 要与 `S+A4` 对上。
- 预览 `s78=0/1` 帧：`S+70/74` 非哨兵（有效格），`n_pass_lt>0` 至少一个；`S+A8/AC` 在合法域。
- **如果 block1 比 block0 密而 `S+A4=0`**：说明 OR 趟（趟1）在起作用；不影响 K4。

### 5.5 最小一枪 / 预算

- 最少：A1+A2（12.5 KB）+ A3–A11（约 0.5 KB）≈ 13 KB 直读；一次读+解析 1 个人分钟。若 `pdstream` 改成 1563 words，就是 2 次调用（block0/1）+ 若干小字段。
- 建议在 10 s 录制中取 **2–3 个时点**（每个时点 `pdblock` 一次 + `S/state` 一次），复现性用 2 次 boot 或 2 次录制。
- **不改**：不写任何内存/表；不装探针/cave；不动阈值 W5C80..8C；不做任何 patch。只读指标。

---

## 6. 引用

**代码（`work/compress_pr_app.bin`，file 偏移；capstone 复核）**
- `0x37F420` 判重选表（`stp x19,x20`; `ldrb w1,[x0,#0x10]` 在 `0x37F478`；`0x37F478–0x37F490`）。
- `0x37F4E0` 初选：`0x37F4E0–0x37F578`（w0=1/0/3）；`0x37F5E0–0x37F5FC`（默认支 → `bl 0x37F420 @0x37F5F8`）；`0x37F530–0x37F568`（max u16）。
- `0x37FAB0` 候选表构建：`0x37FAD8–0x37FE20`；`0x37FE04 strb 1,[x26,#0x7a1]`；`0x37FE54 str x27,[x0,#0x10]`。
- `0x380560`：`0x3805B8–0x3805D8`（61 桶初始化）；`0x380690–0x380840`（候选扫描/过滤）；`0x38088C bl 0x37FAB0`；`0x3808A0 bl 0x37F4E0; 0x3808A4 mov x20,x0`；`0x3808F0–0x380930`（W5C8C*head+1）；`0x380948 bl 0x380170`；`0x380C00–0x380CE4`（5×3 窗 score）；`0x380CFC`（found=1）；`0x380D0C–0x380D34`（|s16| 门）；`0x380D3C bl 0x37F420; 0x380D44 cmp x20,x0; 0x380D48 b.eq 0x380E50`；`0x380D68 mov x20,x0`；`0x380E50–0x380E60`（out=2）；`0x380CE8–0x380E98`/`0x380F44`（retry）；`0x380CE0/0x380CE4`（score>thr）。
- `0x380FB0`：`0x381068 bl 0x380560`；`0x381084–0x3810C4`（found / NULL 返回）；`0x3810D4`（u32 门）；`0x381904 mov w0,#5`；`0x381990 mov w0,#4`；`0x381980 mov w0,#3`。
- `0x37EEF0`（u32 LUT 累加，`ldr w3,[x3,#0x628]` @`0x37EF50`；LUT `0x37EF90` = `{4,2,1,0}`）；`0x37EE50`（5×3 窗几何/阈值）。
- `0x379AE0`：`0x379B4C–0x379C38`（flag/head/几何/饱和量写入）；`0x379C10/0x379C38`（+0xA/+0xC）；`0x37A2EC`（`memset(block+0x1254,0,0x30B)`）；`0x37A348–0x37A3C4`（bit 表 `strb`，`0x37A3C4`）；`0x37A7EC`（s16=0x7FFF）；`0x37A804`（u32=3）；`0x37AB80`（s16 valid 写）；`0x37AD28`（`memset(x28+0xC403,0,0x30B)`=第二表）；`0x37AE10/0x37AE24/0x37AE28`（第二表/7FFF/3）。
- `0x37AF10`：冷 `memcpy(slot+8←DTO,0xE2B0)` `0x37B014`；热 `memcpy(slot+0xC718←payload+0xC710,0x186C)` `0x37AFBC–0x37AFDC`；`0x37AF4C–0x37AF6C` status+0x100。
- `0x37DC50`/`0x37DCD0`：快照/commit（`P_cur` 与环槽）；`0x37DF60`（s16→目标）；`0x381160`（T 计算入口）。

**报告/笔记**
- `analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md`
  - §119.50.4（L54433–54446）：PD_CTX 地址 / block 布局、`+0x10/+0x628/+0x1254`、`0x380560` vs `0x380FB0`、`0x381D90` 两趟 OR、`0x37AF10` 冷热、`0x37C400`、`0x37DF60`、`S+A4`。
  - §119.50.5（L54448–54453）：41×19 排除。
  - §119.50.6（L54455–54471）：pd4 读数（`60P_PD4_A_SOURCE_SPARSE`、bit/ph2、`S+A4=1`、GATE/SCORE）、`P_cur`/`S+A8/AC`。
  - §119.50.7（L54471–54478）：payload 生产者 / flag/recval 公式 / plane2 两分支；`u32` LUT 与 `{0,1,2,3}` 在 `u222` 段落（L54628）。
  - §119.50.4 的 L54427（code2 旧定义）+ §119.54.6 的 L55387（同）；`state∉1..6 ∧ B8∈{1,4} ∧ S+78==2 → 0x387F50→0x387DD0`。
  - L52300（0x37AF10 冷热 memcpy）、L54422（13:55 PD_CTX 读全 0 → 开机清零）。
- `work/round11/drv_result_analyze.md` L19 / L224–238 / L367–369（code2 旧分析；本报告修正其 `0x37F420` = `|s16−30|` 说法）。
- `work/round11/af_random_60p.md` L81、L295（code2 表、评分函数清单）。
- `work/round11/other5_state8.md` L45；`pdshape_other5.md` L54/L74；`score_zero_root.md` L53（code2 写点/条件旧记）。
- `work/round11/daily_20261217_console_noprobe.md` L45–56（16:04 raw 汇总、obs5 直方图）、L107（未明 D）。
- `work/round11/pd4_read_60p_rec.json`、`work/round11/pd4_aux_read_service.json`（17:52 轮：`W_5C40_5CA0` 96B、`desc60_idx4`=1/0/1/2/…、`SA0`、`Pcur_B0`）。`W+0x5C80..5C8E = 5,3,64,64,1,3,50,2`。
- `work/round11/chain_master_20261216.md` L46（PD_CTX/快照/位表）、L93（块布局/读取）、L391（地址表）、L399（retry 记录 3B）；`flow_master_v2_20261216.md` L265（DTO/plane 偏移 → slot+0x358C/0x85C4、`0x1AB8`、180/45/+2 索引）、L279；`grid_4119_4113.md` L145–147（4-phase 地址/索引推导）。
- `work/s9port/probe/v95sb/read_v95sb.py` L5–16（w11/w14/w3/w6/R 定义：w11=4 phase 中 `plane0≠0x7FFF` 个数；w14=其中 plane1>0xC7 个数；w3=4×4 邻差一致最大计数；R=`u8[sp+0x12a+arg10]`；4 条件 invalid）；`work/round11/sb_probe_plan.md` L15–21（同）。
- `work/dbgacm/console/console.py`（devmem/watch/probe）；`console_handoff_20261217.md` §3.1（`/dev/mem` 读不到 0x4_…；`/dev/exmem` 走 devmem3）；`work/dbgacm/pdwatch/pdstream.c`（mmap /dev/exmem 连续 u32，`n_words 1..512`）；`pdmulti.c`（`MAXF 32`）。
- `work/round11/flow_master_v2_20261216.md` L28 / L207（"plane0/1/2 各 19×180 u16；block0+0x358C / block1+0x85C4 是 plane2"）。

**raw（本报告直接读）**：`work/round11/pdctx60_{head,flags,block0,block1,bit0,bit1,4phase0,4phase1,cover}.raw`（md5 见 §1.1）。
