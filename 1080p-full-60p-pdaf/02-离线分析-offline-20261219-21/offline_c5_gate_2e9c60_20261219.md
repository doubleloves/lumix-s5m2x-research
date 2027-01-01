# round11 · offline：E1-B 的 `+0xC5` 门静态判定 · `0x2E9C60` 是谁 · 44B 的 h/v 来源

> 2026-12-19 17:52–18:05｜子代理 `c5-gate-static-and-2e9c60`｜**只读离线**（capstone on `work/compress_pr_app.bin`，sha256 前 16 `75a4946f2b762f0b`）；未连相机、未跑 QEMU/stage、未写 NAND/EEPROM/DRAM；**只写本文件**。
> 口径：**file** = app 镜像偏移；**VA** = file + `0x1_1CA36000`；**PA** = VA + `0x3_00000000` = file + `0x4_1CA36000`（`0x1_…` 为 33-bit VA 简写，`VA−0x11CA36000=file`）。
> 本轮独立复算：`0x8CDEC0` 全函数、`0x936730`、`0x952740`、`0x4FCD40`、`0x2E9A40`（+caller 0x2EF9B0→0x8A41F0→0x8BCBF0→0x8BCAB0）、`0x8A5B80`、`0x8967E4`、`0x896D00/0x896BF0/0x8961F0`、`0xAB6770/0xAB67A0`、`0xA13770` 前段、`0xA1DE20` 尾段。
> 级：**◆** 逐指令/字节直读｜**◇** 强推断｜**○** 未证。

---

## 0. 一页纸（先看这屏）

1. **◆ 60p（mode=0）的 `+0xC5` 公式**：`+0xC5 = (SDM+0x8C)&0xff` 当且仅当 `0x952740()==0` ∧ 子配置 `[W+0x188DA]` bit1=0 ∧ mode 走 `0x8CDF58` 支（w23=0，**不调** `0x4FCD40`）∧ bit11=0 ∧ `0x936730()==0`。`0x4FCD40()` 只对 mode∈{5,6,7,0xF,0x12} 才被调（eep 0x188DE bit7=1 → 那些 mode 全被双清）。
2. **◇ E1-B（SDM13，+8C=1 ⇒ w25=1）：静态能判到「门开（高置信）」，差两个动态 u8。** 配置侧四项（mode=0、eep 0x188DA=0x0018 ⇒ bit1=0/bit11=0、0x4FCD40 不适用、SDM+8C=1）**全过** ⇒ **只要 P1=P2=0 则 `+0xC5=1`**。P1=`u8[lens_info+0x528]`、P2=`cam+0x2F47/0x2F39` 是**动态**（lens/USB 事件写者），**不能纯静态钉死**；同机 12-15 step0 live 读 P1=0、P2=0/0，常规录制预期 0 ⇒ **判 ◇ 门开（≈9/10）**。要转 ◆ 只需 live 读 §2 的 3 个 u8。
3. **◆ SDM10-A（+8C=0 ⇒ w25=0）：`+0xC5 ≡ 0`**，与 P1/P2 无关（`csel` 只能选 0 或 w25=0）⇒ `0x8A5B94` 早退、44B A 路必不发出。eep 0x0018 bit15/13=0 ⇒ 普通路径 `+0xF8` 也 =0。
4. **◆ `0x2E9C60` 不是 44B 消费者，也不受 `+0xC5` 门控**：它在 `0x2E9A40`（`adj_xtk.c`）里，链 `sfw_FrontFactoryInspection_Main (0x8BCAB0) → 0x8BCBF0（状态 0x1d）→ 0x8A41F0 → 0x2EF9B0 → 0x2E9A40`；字符串 `sfw_FrontFactory_StartXtkInspectionMain` / `AllocXtkWorkBuffer` / `adj_xtk.c` ⇒ **产线 XTK 检查**的 8 槽计算。它**直调 getter `0x9782F0`**，绕开 44B 全链（无 record、无 0x8A5B80/0xA1DE20/0xA13770）；**只读 tPdaf 的 Y 与 IV0**（X/IH 不读），算 ~10 行窗。和 44B 只共用同一 SDM 的 tPdaf 字段。
5. **○ 44B 的 h/v（type-2 `+0x30/+0x34`）只能 live 读**：容器数组 base `0x4_17875938`、stride 0x2D0、id≤0x140 是**共享 RAM 的 CE pipe 数组，不在 app 镜像**（0x117875938 < app 基址 0x11CA36000）。读法见 §4。两窗同窗 `6084×1138 v=3`（h=1）⇒ 若 h/v 就是窗的 h/v，则 **(h,v)=(1,3)** ⇒ startH=12；startV：E1-B 84、SDM10-A 232（若 v=1 则 84/236）。**是 ◇ 预期，未 live 读。**
6. **还差**：①live 读 `modeRecord+0xC5` + P1/P2（◇→◆）；②44B 的**触发源**（0x896330 case-1 / kind-1 到达，u95 至今 ○）——**门开 ≠ 44B 已发**；③h/v type-2 live；④44B→PBLM→P̄ 的因果（T-B 未做）。**tPdaf 机制未新增已证因果，仍 3/10 ◇。**

---

## 1. E1-B 的 `+0xC5`：逐条件（mode=0 支）

写者 `0x8CDEC0`（caller 只有 `0x896EB8`；x21=modeRecord+0xC4，w25=(SDM+0x8C)&0xff）：

```
0x8CDEF0  ldrh [W+0x188DA]; tbz #1 → 继续，否则 +0xC4=C5=0 ret     ; bit1=0 ✓ (0x0018)
0x8CDF24  w25 = w4 & 0xff                                          ; w4 = SDM+0x8C
0x8CDF30  bl 0x952740; tst w0,#0xff; b.ne → 0x8CDF80 双清 0        ; P1=0 ✓
0x8CDF3C  w23=mode 分派; w23==0 → 0x8CDF58（不调 0x4FCD40）
0x8CDF58  bl 0x2DFC30 → strb w0,[x21]（+0xC4，非门）; 读 bit11
0x8CE024  ldrh [W+0x188DA]; tbnz #0xb → +0xC5=0                    ; bit11=0 ✓
0x8CE02C  bl 0x936730; tst #0xff; csel w19,wzr,w25,ne; strb +0xC5  ; P2=0 → +0xC5=w25
```

- **`0x952740()` = P1**：`ldr x0,[0x952750]=0x1_172BF620`（lens_info）→ `ldrb [x0+0x528]`。地址 **`0x4_172BFB48`**（u8）。
- **`0x936730()` = P2**：`[0x936760]=0x1_172BC3E0`（cam）+0x2000 → `w0=u8[cam+0x2F47]`、`w1=u8[cam+0x2F39]`；**仅 w0!=0 且 w1∈{0x16,0xA6}** 时返回 w0，否则 0。地址 **`0x4_172BF327`**/`0x4_172BF319`。写者 `0x936090`（拷 8B 到 cam+0x2F38、置 +0x2F47=1；caller 与 "USBMNT" 比较）/清者 `0x936100` ⇒ **USB-mount tag**，常规录制 0。
- **子配置**：`[0x8CE080]=0x1_0F870000`（W，EEP 阴影）+0x18000 → **`0x1_0F8888DA`**，12-15 step0 live 读 **0x0018**（bit3/4=1；**bit1=0、bit11=0**）。`0x4FCD40()` = `[W+0x188DE]` bit7 = `0x0480` → **1**；但 mode=0 支**不调**它（它只在 mode∈{5,6,7,0xF,0x12} 的 0x8CE004 支被调，=1 则双清）。
- **外层 `+0xC4/+0xF4/+0x16C8` 不是门**（◆ 复核 `0x8967E4–0x896800`）：`cbz` 都落到 `0x896800` 照常 `bl 0x8A5B80`/`0x8A5D50`；`+0x16C8==1` 只是先走 `0x896BB0` 的 `0x2dfff0` 预调用后 `b 0x896800`（现在只有 `+0xC5` 真门）。
- **mode**：60p 监控路 `0x89C318 mov w0,#0` → `0x8CB2F0` w26=0 → `0x896D00` 的 w2=0 → `0x8CDEC0` 的 w0=0（两窗同路）⇒ **w23=0 支**。

| 条件 | 来源 | **E1-B SDM13** | **SDM10-A SDM10** | 级 |
|---|---|---|---|---|
| SDM+0x8C → w25 | SDM body | **1**（0x0101） | **0**（0x0100） | ◆ |
| `0x952740` → P1 | u8[0x4_172BFB48] | 0（step0 读；动态，预期 0） | 同 | ◇ |
| bit1 | u16[0x4_0F8888DA]=0x0018 | 0 | 0 | ◆ |
| mode 支 | w23=0 → 0x8CDF58 | 过 | 过 | ◆ |
| bit11 | 0x0018 | 0 | 0 | ◆ |
| `0x936730` → P2 | u8[0x4_172BF327]/[0x4_172BF319] | 0/0 → 0（预期） | 同 | ◇ |
| `0x4FCD40` | [0x188DE] bit7=1 | 不调用 | 不调用 | ◆ |
| **+0xC5** | | **=1 ◇（若 P1=P2=0）** | **≡0 ◆** | |

**判**：**E1-B 门开（◇，不是 ◆）**。SDM 侧/EEP 侧/mode 侧全部静态封口；**唯一不能静态判的是 P1、P2 两个动态 u8**（lens 状态 / USBMNT tag；非 SDM13 字段，E1-B 改 SDM 不改变它们）。同机 step0 live 读 P1=0、P2=0/0 + 常规录制预期 0 ⇒ 高置信 1。**若 live 读 P1 或 P2 非 0 ⇒ +0xC5=0**（此时 0x8CE034 csel 选 0）。**T-B 阴时必须附 `+0xC5` 读数，否则「门没开」与「44B 无效」不可分。**
**SDM10-A**：+8C=0 ⇒ w25=0 ⇒ 无论 P1/P2 如何 `csel` 结果只能 0 ⇒ **+0xC5≡0（◆）**；+0xF8 也为 0（w25=0 时各支只剩 0 或 w25；bit15=0 无强制 1）。
**B 路小注（○ 新细节）**：`0x8CE140` 在 mode=0 且 `0x4FCD40()=1` 时不直接 `+0xF8=w25`，会先 `bl 0x9527F0`：非 0→`+0xF8=0`，=0 才 =w25（0x8CE1B4–E0）。⇒ SDM10-A 仍必 0；**E1-B 的 `+0xF8` 还要看 `0x9527F0()`**（读 `[0x952828]` 对象 +0x2BE，未 live）。本题问 `+0xC5`，不受此影响。

---

## 2. live 读 `modeRecord+0xC5` 的地址（由 x3 来源 / literal 推）

- **modeRecord 数组**：base **PA `0x4_1186FC70`**（literal `[0x897078]`＝`[0x896BD0]`=`0x11186FC70`）、stride **0x1B88**、idx 0..0x43；**视频 live 环 idx 0..0x1F**（`0x896BF0(0)`，counter `0x4_16EA3C28`；0x20..0x43 属 prores/rawdev/tracking）。
- **idx 的来源**：`0x896D00` 的 w0 = `[productRecord+0xC]`（`0x8CB3E0 ldp w1,w0,[x19,#8]`；x19=productRecord）。productRecord = **`0x4_16EA35C8 + slot*0x18`**（`0x8961F0`；counter **`0x4_16EA35C0`**），slot = `(u32[0x4_16EA35C0]−1)&0x1F`；其 `+0xC` 即 `0x896BF0(0)` 的返回（`u32[0x4_16EA3C28]` 旧值，0..0x1F）。
- **读**：`idx = (u32[0x4_16EA3C28]−1) & 0x1F`（或干脆扫 32 个 rec）；`A = 0x4_1186FC70 + idx*0x1B88`；读 **`A+0xC5`（u8）**。确认是 E1-B 记录：`A+0x10=13, +0x14=85, +0x18=2, +0x1C=12, +0x20=0`（SDM10-A：+0x14=235、+0x1C=4）。旁证 `+0xC4/+0xF4/+0xF8/+0x16C8`。
- 其它读数：P1=`u8[0x4_172BFB48]`；P2=`u8[0x4_172BF327]`（w0）+`u8[0x4_172BF319]`（tag）；子配置 `u16[0x4_0F8888DA]`（期望 0x0018）/`u16[0x4_0F8888DE]=0x0480`；SDM+8C 回读 `u8[0x4_1EAFA22C]`（E1-B，期望 1）/`u8[0x4_1EAF9FEC]`（SDM10-A，期望 0）。
- 一次 0x48 只读：32 个 rec 的 `+0xC5` 同值（每帧重建）；优先读 ring 最新。区间 0x1B88×32 = 0x37000 B（分块）。**零写入。**

---

## 3. `0x2E9C60` = 产线 XTK 检查的 tPdaf 读者（不是 44B，不受 +0xC5 门控）

| 项 | 证据 |
|---|---|
| 函数 | `0x2E9A40`（`sub sp,#0xbd0`）；`0x2E9C54 bl 0x84D2D0`（索引 0..7 查 SDM id 表）→ `0x2E9C60 bl 0x9782F0`（4-field getter，写 sp+0x120..0x12c）→ `0x2E9D08 ldr w3,[sp,#0x12c]`（IV0）、`0x2E9D24 ldr w1,[sp,#0x124]`（Y） |
| 调用链 | **`0x8BCAB0` = sfw_FrontFactoryInspection_Main** → `0x8BCBF0`（`[x19+0x124]==0x1D` 分支）→ `0x8A41F0` → `0x2EF9B0` → `0x2E9A40`（caller 处 w19=0..7 循环，8 槽） |
| 字符串 | `0x8A41F0` 引用 `sfw_FrontFactory_AllocXtkWorkBuffer`、`sfw_FrontFactory_StartXtkInspectionMain`；`0x2EF9B0` 日志 `adj_xtk.c`；`0x2EEAD0` 同 `adj_xtk.c` |
| 用途 | 每槽用 **Y、IV0**（只此二；X/IH 的 sp+0x120/0x128 本函数不读）算行起点（`…/IV0… + Y − … − 2`，0x2E9D08–44）→ `w0 .. w0+0xa` ~10 行循环（0x2E9E50）写行表（`[x23]`, stride `[x23+8]`）。**按 SDM 的 tPdaf 网格做产线行采样**。 |
| 与 44B | **无 44B 消费者关系**：不构造 record、不读 modeRecord、不调 `0x8A5B80`/`0xA1DE20`/`0xA13770`。只共用同一 SDM 的 tPdaf 数据。 |
| 受 `+0xC5` 门控？ | **否（◆）**：直调 getter，路径无 `+0xC5` 检查（不经 44B）。SDM10-A 若走此路也用 (235,4)。 |
| 两窗 | 常态录制**不走**（工厂检查状态机 0x1D 未触发）；属 23 项产线检查之 `XTK_ADJ`。 |

**结论**：`0x2E9A40/0x2E9C60` 是 **tPdaf 的第二个读者**，但是 **产线 XTK 检查专用**，**不是 44B 同路、也不被 +0xC5 门控**。可撤销「它可能是另一条被门控的 tPdaf 路径」的疑点；「44B 是 tPdaf 唯一正常消费者」仍成立。

---

## 4. 44B 的 h/v：`0xAB67A0` type-2 的 `+0x30/+0x34`

- `0xA137A0 w0`（id）→ `0xAB6770`（id≤0xF 查 16×u16 表，literal `[0xAB6798]=0x1_178AE008`）→ `0xAB67A0`：`0x1_17875938 + (id&0xffff)*0x2D0`（literal `[0xAB67C8]=0x1_17875938`；上限 0x140）。**共享 RAM 的 CE pipe 容器数组，不在 app 镜像**（0x1_17875938 < app 基址 0x1_1CA36000）⇒ **静态拿不到**。
- `0xA13770` 扫描（0xA137F8–0xA13808）：**type-3 且 `[obj+8]==w1` 命中**（此处 w1=0：`0x8A5B80` 传 w1=2 → `0xA1E0C8 mov w1,#0` → `bl 0xA13770`）；途中每遇 **type-2 记 `h=[obj+0x30], v=[obj+0x34]`**；`w5==0` 才回退 `req+0x24/+0x28`（0xA13900；main source 不是 SDM）。
- **live 读**：先读 `u16[0x4_178AE008 + 2*id]` 得 pid（60p 的 id=0：视频事件 +4=0）；块=`0x4_17875938 + pid*0x2D0`；块内按 0x2D0 步进：`[obj]==3 && [obj+8]==0` 命中，`[obj]==2` 取 `+0x30/+0x34`。或整块 dump `0x4_17875938` 起 0x140×0x2D0=0x5A000（再读 `[0xAB67C8]` 自检）。
- **预期（◇，未 live 读）**：两窗几何同 `6084×1138 v=3`（h=1）。若 type-2 h/v 就是窗的 decimation 因子 ⇒ **(h,v)=(1,3)**：`startH=ceil((13−1)/2)*2=12`；`startV=ceil((85−3)/12)*12=84`（E1-B）、`ceil((235−3)/4)*4=232`（SDM10-A）。若 v=1 ⇒ E1-B 仍 84、SDM10-A 236。**现在没有任何静态 h/v 值，必须 live 读。**

---

## 5. tPdaf 机制这条还差什么（收尾）

1. **live 读门**（最高价值）：§2 的 `A+0xC5`、P1、P2（+ SDM+8C 回读）⇒ 把 E1-B「门开」从 ◇ 变 ◆；SDM10-A 已 ◆=0。
2. **44B 触发源**：`0x896330` 的 kind-1/case-1 生产者在 app 内未找到（u95 ○）。**+0xC5=1 ≠ 44B 已发出**——还要证 `0x8967E4→0x8A5B80` 在 60p 录制中真被调用；未证前 T-B 阴不能判 44B 死。
3. **h/v type-2 live**（§4）——`align_up(X−h, IH)` 的 h/v 现仍全是假设（1/3 是预期）。
4. **因果仍断**：44B→CE area→PD 抽取→PBLM→P̄ 无 app 级指令链；`+0xC5` 开/关的行为差（T-B / P4a）未做；`0x2E9A40` 已判为 factory，不再是未知。
5. **建议一条只读**（2370 同会话、零写入）：`0x4_1186FC70` 的 32 rec `+0xC5`（或 ring 最新：`idx=(u32[0x4_16EA3C28]−1)&0x1F`）、`0x4_172BFB48`、`0x4_172BF327`、`0x4_172BF319`、`0x4_0F8888DA/DE`；再 `0x4_17875938` 容器 0x5A000（可先读 `u16@0x4_178AE008` 定位 pid）。

---

### 附：本轮复核地址（file）
- 门写者：`0x8CDEC0`（`0x8CDF24` w25 / `0x8CDF30` 0x952740 / `0x8CDF54–8CDF58` mode0 支 / `0x8CE024` bit11 / `0x8CE02C–38` 0x936730+strb）、`0x936730`（`[0x936760]+0x2000` → +0xF47/+0xF39）、`0x952740`（`[0x952750]+0x528`）、`0x4FCD40`（literal `0x4FCD58`→`0x1_0F870000` → +0x188DE bit7）。
- step0 live 读数出处：`work/round11/README.md` 关键读数表（2026-12-15：P1=0、P2=0/0、eep 0x188DA=0x0018、0x188DE=0x0480）。
- 子配置指针：`0x8CE080`→`0x1_0F870000`（`0x8CE138` 同值）；`0x8CE330`（B 路用）同值。
- 外门/发送：`0x8967E4`（`+0xC4/+0xF4/+0x16C8` 汇聚 0x896800）、`0x896800/810/824`、`0x8A5B80/8C/94`、`0x8A5C00`（tail 0xA1DE20，w1=2）。
- modeRecord：`0x896D00`（`[0x897078]`+w0*0x1B88；`0x896E84` → 0x8CDEC0）、`0x896BF0/0x8961F0`、`0x896CC0`→`0x4_16EA3C28`、`0x896268/270`→`0x4_16EA35C0/35C8`、`0x896BD0`→`0x11186FC70`。
- 0x2E9A40：`0x2E9C54`(0x84D2D0)、`0x2E9C60`(0x9782F0)、`0x2E9D08/0x2E9D24`（Y/IV0）、`0x2EF9B0`、`0x8A41F0`、`0x8BCBF0`、`0x8BCAB0`。
- h/v：`0xAB6770`（`[0xAB6798]` 表）、`0xAB67A0`（`[0xAB67C8]=0x117875938`）、`0xA137A0`(0xAB6770→0xAB67A0)、`0xA137D4`(`ldp w5,w6,[x0,#0x30]`)、`0xA13900` fallback。
