# round11 · offline：tPdaf / 44B 门的机制 —— 它怎么定义 PD 采样网格，是不是 SDM13「形」的病根

> 2026-12-19 17:40–18:00｜子代理 `tpdaf-44b-downstream`｜**只读离线**：未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM；**只写本文件**。
> 读：`offline_sdm13_shape_mechanism_20261219.md`、`offline_e1b_vs_sdm10a_attribution_20261219.md`、`offline_e1_sdm13_window_enlarge_20261219.md`、`offline_sdm23_transplant_plan_20261218.md`、`offline_h1v3_family_newchain_20261218.md`、`offline_s16_field_physics_20261218.md`、`30p_vs_60p.md`、`pd44b_acceptance.md`、`443-S5M2X_V27_交付包`（§119.34/36）；**另对 `work/compress_pr_app.bin`（V2.7，sha256 前 16 `75a4946f2b762f0b`）做独立 capstone 逐指令复核**。
> 口径：**file** = app 镜像偏移；**VA** = file + `0x1_1CA36000`；**PA** = VA + `0x3_00000000`。级：**◆** 逐指令/直读/纯算术｜**◇** 强推断｜**○** 未证｜**✗** 已证伪。评分是编者主观。
> 本轮新算术（python 现算）：SDM10-A body 重建 sha16 `e4f644338eed1bc5`（361 body + T0 4×u16 + A0 3×u16）；T-B 目标 body sha16 `28aee01681bff0e2`。

---

## 0. 一页纸（先看这屏）

1. **◆ 真门是 `modeRecord+0xC5`，不是 `SDM+0x8C`。** `0x8A5B80` 是 A 路发送器（`0x896810` 调，x3=modeRecord+0xC4）：`0x8A5B8C ldrb w0,[x3,#1]`（=**+0xC5**）→ `0x8A5B94 cbz w0,#0x8A5CFC` 早退。`+0xC5` 由 **`0x8CDEC0@0x8CE038`** 算：`w25=(SDM+0x8C)&0xff`（`0x896E84 ldrb [sp,0xba]`，+0x8C 从 SDM body 传入）；**`+0xC5 = w25` 当且仅当 `0x936730()==0` 且子配置 bit11==0**；其前还有 `0x952740()!=0→双清 0`、子配置 **bit1=1→双清 0**、`0x4FCD40()!=0` / mode 落 `0x8CDF80` 支→双清 0。⇒ **`+8C=1` 只是「候选值=1」，不是门已开**。
2. **◆ B 路（`0x8A5D50`）并非与 +8C 无关。** `0x896EEC ldrb w1,[x8,#0x15]` 把 **+0xC5** 当实参传给 `0x8CE140`；`0x8CE140` 普通路径 `strb w25(=w1&0xff),[x19]` → **+0xF8 = +0xC5**（0x8CE1E0）。例外：子配置 **bit15→强制 +0xF8=1**（0x8CE2C4）、**bit13→强制 0**（0x8CE2E0）、mode 0xA 特例（0x8CE2EC）。⇒ 旧句「B 路只看 +0xF8、与 +8C 无关」要改成「**+0xF8 由 +0xC5 派生**」；SDM10-A `+8C=0 ⇒ +0xC5=0 ⇒ +0xF8=0`（普通子配置下），仅 bit15 强制 1 的旁路未 live 读（○）。
3. **◆ SDM10-A 的 44B **有构造**，但**没发出**——「tPdaf 死」是「无消费者」，不是「记录不存在」。** `0x896D00` 每次 mode/area 记录重建都无条件做：5/4 字段 getter（`0x896E60→0x9782E0`、`0x896E70→0x9782F0`）写栈上模板 `sp+0xC0`；`0x8CDEC0` 再把模板搬入 **modeRecord+0xC8 的 44 B**（并清零前 16 B）、把门字节写 +0xC4/+0xC5；`0x8CE140` 再把第二份搬入 **modeRecord+0xFC 的 44 B**（门 +0xF8）。**SDM10-A (`+8C=0`) 的记录里 tPdaf 已经在，只是 `0x8A5B94` 不把它交给 `0xA1DE20`/`0xA13770`。** 没有找到「绕开 0x896D00 的 fallback tPdaf 源」。
4. **◆ 44B 的字段（A 路，请求 = modeRecord+0xC8，44 B；偏移按请求算）**：`+0x00..0x0F`=0（**被 0x8CDEC0 清零**，0xA13770 因此走默认分支）；`+0x10`=**tPdaf.X**、`+0x14`=**tPdaf.Y**、`+0x18`=**IntervalH**、`+0x1C`=**IntervalV[0]**、`+0x20`=**IntervalV[1]**（五者来自 SDM `+0x90..+0x98`）；`+0x24`/`+0x28`= **h/v fallback**（`0x896E90–0x896EB0` 用调用者给的两个矩形相减算的，**不是 SDM**）。h/v 的**主源**是 `0xAB67A0` 容器数组里的 **type-2 对象 `+0x30/+0x34`**（`0xA137D4`）；只有它为 0 才在 `0xA13900→0xA13C94` 退回 `req+0x24/+0x28`（**SDM 连 fallback 都不是**）。
5. **◆ 消费者 0xA13770 = CE ImgPipe SRO/PCTC 的「PD area（ROI+pattern）」配置器，不是 45×76 统计网格。** 先 `0xA1DE20` 校验：`req+0xC bit0==0`（0xA1DE38）、`1≤req+0x18≤0x40`（0xA1DEB0–BC，**本轮复现，36_ 是对的**）、`0<IV0≤0x203F`、`IV1≤0x203F`、`IV1==0 或 IV1==IV0`（0xA1DFF8–0xA1E000）。`0xA13770` 读 `req+0x10..+0x20`，扫 0xAB67A0 容器（type-3 且 `[obj+8]==w1` 为命中；type-2 取 h/v、`[obj+0x28]+0x2CC/+0x430`=lrsb/ldivhmix）→ 把起点**向上对齐**：`startH=align_up(X−h, IntervalH)`、`startV=align_up(Y−v, IntervalV0)`（`0xA1394C–A139A0`，udiv/madd）→ 往该对象 `+0x28` 子块写 **4×9 个 u16 阵列（+0x5C2/+0x5E6/+0x60A/+0x62E，其中第四组用另值）、64 列 mask（+0x652）、+0x6D2 起一串控制量**，并重复一份到 `+0x1D0` 偏移（两块）。
6. **◆ tPdaf 语义（字段名有字符串实据）**：`tPdafPixel.tStartPoint.X / .Y / IntervalH / IntervalV[0]/[1]`，在 SDM body **`+0x90..+0x98`**（u16×5，per-mode 表，不是模式运行时算的）。**X/Y = PD 采样网格起点（像素/行坐标）；IntervalH = 水平间隔(2)；IntervalV0 = 垂直行间隔(12 或 4)；IV1=0 表示不用第二间隔（非 0 时必须 ==IV0）**。它经 SDM→getter→44B→`0xA13770` 写进 CE/SRO/SDC 的共享 RAM 配置对象（**不是 app 直接写 SEN/PD 寄存器；是 CE imgpipe 的 SW 配置块**），由 CE 硬件做 PD 像素抽取/area 配置。**app 内没有任何一条指令把 X/Y/IV0 接到 45×76 job、41×19 block、`180·row+45·phase+col+2` 索引；那三样全是写死的字面量。**
7. **◇ 两套网格差多少（取 h=1、v∈{1,3}，实际 h/v 待 live 读 ○）**：E1-B `(13,85,2,12,0)` ⇒ `startH≈12`，`startV≈84`，**行步长 12** → `84+12k, k=0..87` ≈ **88 行**；SDM10-A `(13,235,2,4,0)` ⇒ `startV≈232/236`，**行步长 4** → 约 **226 行**。⇒ **起点下移 ~148–152 行、行密度 3×**；且 **7-wide 原生族 `H=rectH//d1` 恰= `rectH//IV0`**（SDM13 1136//12=94、APS-C 2320//12=193、SDM1 4040//12=336、SDM23 1336//4=334），**E1-B 的 H=94 与 IV0=12 是同一张网格的两种写法**；SDM10-A 的 H=334 既不等于 1136//4=284、也不等于 1136//1（且 d1=1≠IV0=4）⇒ 这是「**A0 折中值**」的又一算术旁证（◇；8-wide 的 S9 SDM24 H=72 不走此式，该等式只对 7-wide 原生族）。
8. **◇ 因果判定：tPdaf/44B 是「机制上唯一直接写 PD area/pattern 的字段组」，但还不是 SDM13「形」的病根。** ① 44B 即使「带对 tPdaf」还要求 `+0xC5=1`（mode/`0x952740`/`0x936730`/bit11/bit1/`0x4FCD40` 全过）；**E1-B 只知 `+8C=1`，`+0xC5` 从未 live 读** ⇒「正确 tPdaf + 门开」目前只能降级为「正确 tPdaf + 门候选(+8C=1)」。② 44B 只到 CE 配置对象，无 app→PBLM→P̄ 指令链。③「场更平/更宽」本身**没有 T2 全场证据**（S30 是 s98=5 锁内冻结）。④ 另有一条 getter 读数点 `0x2E9C60`（0x2E9A40 内，8 次循环 w19=0..7；用 Y/IV0 参与算术）**不是 44B 链**，语义未追尽（○）——不能再说「tPdaf 只有一个读者」。**判：H1 tPdaf/44B = 3/10 ◇**（机制成立、身份未证；比旧 3.5 略降，因为「门开」多了条件且 E1-B 未验证）。
9. **下一步不变**：0 写 **R1 T2 全场 + element 直方图** → **T-A（H-only）** → **T-B（tPdaf+44B-only，见 §6）**。若 T-B 阴 ⇒ H1 死；若阳 ⇒ 采样网格坐实，再拆 X/Y/IH/IV0。**T-B 阴必须附「+0xC5 是否真=1」的判别**，否则「门没开」与「tPdaf 无效」不可分。

---

## 1. 确认门：`0x8A5B94` 与 `+8C` 到底怎么用

### 1.1 发 44B 的调用点（◆ 逐指令）

`0x8967E4–0x896830`（`0x896D00` 之外的另一函数；x21=modeRecord 基）：

```
0x8967E4  ldrb w0,[x21,#0xc4]  ; cbz -> 0x896800      （不是门，只是 0x2dfff0 的插入条件）
0x8967EC  ldrb w0,[x21,#0xf4]  ; cbz -> 0x896800
0x8967F4  ldr  w0,[x21,#0x16c8]; cmp #1; beq 0x896BB0;（同上）
0x896800  add  x3,x21,#0xc4
0x896804  ldrb w2,[x20,#0xe8]   ; w2 = 去重开关
0x896808  ldrh w0,[x20,#4]      ; w0 = area/event id
0x89680C  ldr  w1,[x20,#8]      ; w1 = key/type
0x896810  bl   0x8A5B80         ; ← A 路
0x896814  add  x3,x21,#0xf8
...       bl   0x8A5D50         ; ← B 路
```
⇒ `+0xC4/+0xF4/+0x16C8` **都不跳过** A/B 调用（与 `pd44b_acceptance` §2.5 一致）。

### 1.2 A 路 `0x8A5B80` 的早退/门（◆）

```
0x8A5B80  cbz x3 -> 0x8A5D08 ret          ; ① record 指针 NULL
0x8A5B8C  ldrb w0,[x3,#1]                 ; ② +0xC5（注意：不是 +0x8C）
0x8A5B94  cbz w0 -> 0x8A5CFC ret          ;    ==0 ⇒ 直接返回（不写 GOT+0xD40、不调 0xA1DE20）
0x8A5BA4  cmp w1,#2; b.ls 0x8A5D0C         ; ③ w1≤2 用表 [0x1_1EAE0678]={0,1,2}（等价恒等）
...
0x8A5BC4..0x8A5CF0  若 w2!=0：与上次请求（GOT+0xD40）逐 u32 比；
                    相等 ⇒ ret（**去重早退**）；不等 ⇒ memcpy 覆盖快照
0x8A5C00  b 0xA1DE20                      ; 真正提交（tail）
```
⇒ **`0x8A5B94` 早退条件 = `modeRecord+0xC5==0`**；另有 x3/NULL 与「w2!=0 且请求=旧值」两个早退。

### 1.3 `+0xC5` 的写者：`0x8CDEC0`（从 `0x896EB8` 调，args：w0=mode/area idx、w1=…、w2=…、x3=模板、**w4=SDM+0x8C**、x5=modeRecord+0xC4）（◆）

| 顺序 | 指令（file） | 条件 → 结果 |
|---|---|---|
| a | `0x8CDF14` `ldrb w25,[w4]`（w24=w4&0xff）；`0x8CDF24 and w25,w4,#0xff` | **w25 = (SDM+0x8C)&0xff**（唯一的 +8C 用途） |
| b | `0x8CDEF0 ldrh w1,[x22,#0x8da]; tbz w1,#1 →` 继续；`0x8CDEF8/FC` | 子配置 **bit1=1 → +0xC4=0,+0xC5=0，ret** |
| c | `0x8CDF30 bl 0x952740; tst w0,#0xff; b.ne 0x8CDF80` | 非 0 → 双清 0（`0x8CDF80/84`） |
| d | mode 分派 `0x8CDF3C–0x8CE078` | `0x8CDF80` 支（mode 1,4,9..0xD,0x11,0x13,0x14,0x17..；mode 0x12 且 0x4FCD40()!=0）→ **双清 0**；`0x8CE054` 支（mode 2,8,0x10,0x16）→ **只清 +0xC4**（+0xC5 仍可走）；`0x8CE004` 支（mode 5,6,7,0xF,0x12）先 `0x4FCD40()`，非 0→双清；`0x8CE010` 支（mode 3,0xE,0x15）→ +0xC4=1 |
| e | `0x8CE024 ldrh w0,[x0,#0x8da]; tbnz w0,#0xb → 0x8CDF6C` | 子配置 **bit11=1 → +0xC5=0**（此时 w19=0） |
| f | `0x8CE02C bl 0x936730; tst w0,#0xff; csel w19,wzr,w25,ne; 0x8CE038 strb w19,[x21,#1]` | **`+0xC5 = 0x936730()!=0 ? 0 : w25(=+8C)`** |

`0x936730`（◆）：`w0=[obj+0x2F47]，w1=[obj+0x2F39]`；仅当 `w0!=0 且 w1∈{0x16,0xA6}` 才返回 `w0`，否则 0（`0x936730–0x936758`）。
⇒ **+8C 低字节的完整语义：它是 `+0xC5` 的候选值 w25**；要 `+0xC5=1` 必须 `+8C=1` **且** 子配置 bit1=0、bit11=0、`0x952740()==0`、`0x936730()==0`、mode 分支不落双清、且（某些 mode）`0x4FCD40()==0`。

### 1.4 B 路 +0xF8 与 +8C 的关系（◆ 新复核，修旧口径）

`0x896EEC ldrb w1,[x8,#0x15]`（x8=x19+0xb0 → **+0xC5**）→ `0x896F00 bl 0x8CE140` 的 w1。`0x8CE140` 入口 `and w25,w1,#0xff`：
- `0x8CE1FE` 普通：`0x8CE1E0 strb w25,[x19]` → **+0xF8 = 原 +0xC5**；
- `0x8CE1F4 tbnz w1,#0xf,0x8CE2C4` → 子配置 bit15=1：`mov w1,#1; strb w1,[x19]` → **+0xF8 强制 1**；
- `0x8CE1F8 tbnz w1,#0xd,0x8CE2E0` → 子配置 bit13=1：`strb wzr,[x19]` → **+0xF8 强制 0**；
- `0x8CE2EC`（mode 0xA 特例）另有分支。
⇒ 在「bit15=0、bit13=0、4FCD40()==0」的普通态，**B 门 +0xF8 就是 +0xC5 的副本**。SDM10-A `+8C=0 → +0xC5=0`，**B 也应是 0**（subcfg bit15/13 未 live 读 → 这是唯一 ○ 缝）。

### 1.5 结论：SDM10-A 的 44B 「没构造」还是「没发出」？（◆）

- **构造了**：`0x896D00` 是 mode/area record 的构造器（record 数组 stride 0x1b88，`w0`=记录下标 0..0x43；真正送 `0x8CDEC0` 的 mode 是它的第三参 `w2`——视频 60p 路 `0x89C318 mov w0,#0` 经 `0x8CB2E0→0x8CB2F0` 存成 `w26` 再作 `w2` 传入 ⇒ `0x8CDEC0` 的 mode=0）。它无条件调用 tPdaf getter、无条件填 44B 模板、无条件把模板（连同门字节）写进 modeRecord。
- **没发出**：`+0xC5=0` ⇒ `0x8A5B94` 直接 return ⇒ **`0xA1DE20`/`0xA13770` 不被调用**（0xA13770 的调用点都在 `0xA1DE20` 内：`0xA1E0D0 bl`（w1==2 时）与 `0xA1E020` 尾 `b`）。
- **没有 fallback 44B 源**：tPdaf getter 的调用点只有 `0x896E60/0x896E70`（0x896D00）和 `0x2E9C60`（0x2E9A40，非 44B 链）；44B 请求的 `+0x24/+0x28` 只是 **h/v** fallback（且主源是 type-2 容器对象，SDM 连 fallback 都不是）。若 `+0xC5=0`，这些值都停在 modeRecord 里，没有第二个消费者。

---

## 2. 44B 记录内容（0x896D00 构造 → 0x8CDEC0 搬运）

### 2.1 构造（◆ 逐指令）

`0x896D00(w0=record 下标, w1, w2=mode, x3=区域A, x4=…, x5=区域B, x6=…, x7=…, 栈参…)`：
- `0x896E40` `x0=[x21,#8]; x1=sp+0xb8; bl 0x9782C0` → `0x983630` 复制 **SDM+0x8A..0x8E 五字节**到 `sp+0xb8`（故 `sp+0xba`=**+0x8C**）。
- `0x896E50` `x1=sp+0xc0; w2=[x21]; w0=w2; bl 0x9782E0` → `0x9837E0` 把 **SDM+0x90..0x98 五个 u16** 写成 **5×u32**：`sp+0xc0..0xd3` = X,Y,IH,IV0,IV1。
- `0x896E64` `x1=sp+0xd4; ...; bl 0x9782F0` → `0x9838D0` 把 **SDM+0x90..0x96 四个 u16** 写成 4×u32：`sp+0xd4..0xe3` = X,Y,IH,IV0（**第二份**，供 B 路）。
- `0x896E90–0x896EB0`：`sp+0xe4 = [x22] − [x23]`、`sp+0xe8 = [x22+4] − [x23+4]` → **`sp+0xe4/e8` = h/v fallback**（x22/x23 是调用者给的两个几何结构；语义未完全定 ○，不是 SDM 值）。
- 随后 `0x896EB8 bl 0x8CDEC0(w0=w20,w1=w25,w2=…,x3=sp+0xc0,w4=sp+0xba,x5=x19+0xC4)`。
- `0x896EBC..0x896F18` 还调 `0x8CE090`（写 +0xF4）与 `0x8CE140`（写 +0xF8 及第二份 44B）。

### 2.2 `0x8CDEC0` 的搬运映射（◆）

x21=modeRecord+0xC4；先 `stp wzr,wzr,[x21,#4]`、`[x21,#0xc]` → **x21+4..+0x13（即请求 +0x00..+0x0F）清零**；再逐 u32 从模板取：

| 请求偏移（=modeRecord +0xC8 起） | 源 | 值（E1-B / SDM10-A） | 字段 |
|---:|---|---:|---|
| +0x00..+0x0F | 清零 | 0 | （0xA13770 见 req+8/req+0xC 为 0 走默认支） |
| **+0x10** | `sp+0xc0`（tPdaf[0]） | 13 / 13 | **tStartPoint.X** |
| **+0x14** | `sp+0xc4`（tPdaf[1]） | **85 / 235** | **tStartPoint.Y** |
| **+0x18** | `sp+0xc8`（tPdaf[2]） | 2 / 2 | **IntervalH** |
| **+0x1C** | `sp+0xcc`（tPdaf[3]） | **12 / 4** | **IntervalV[0]** |
| **+0x20** | `sp+0xd0`（tPdaf[4]） | 0 / 0 | **IntervalV[1]** |
| **+0x24** | `sp+0xe4` | 调用者几何：`x22[0]−x23[0]` | **h fallback** |
| **+0x28** | `sp+0xe8` | `x22[4]−x23[4]` | **v fallback** |

（x21+0 = **+0xC4**：A 路标志；x21+1 = **+0xC5**：A 路门。`0x8CE140` 的 B 记录从 **+0xFC** 起 44 B，门 = **+0xF8**，布局不同：`+0x04/0x08` 起为窗口几何，`+0x14..+0x20` 取自模板第二份 tPdaf(X,Y,IH,IV0)，`+0x24/+0x28` 取 fallback h/v，`+0x2C` 取子配置 `+0xBF2`——只作对照，B 路消费者是 `0xA1E1F0`，不是 `0xA13770`。）

---

## 3. 消费者 `0xA13770`：tPdaf 怎样变成 PD area/pattern 配置

### 3.1 入口校验 `0xA1DE20`（◆ 逐指令；`0x8A5C00` tail 来这里）

`x2`=44B 请求。逐项：
- `0xA1DE38 ldr w0,[x2,#0xc]; tbz #0` → **req+0xC bit0 必须=0**（否则返回 3）。
- `0xA1DEB0 ldr w0,[x2,#0x18]; cmp #0x40; ccmp w0,#0,#4,le; b.ne 0xA1DEFC` → **0 < req+0x18 ≤ 0x40**（超出→返回 1）。**本轮复现：36_ 的 `+0x18≤0x40` 是硬门**（上轮「未复现」的注记可以改回）。
- `0xA1DF00..0xA1DF0C` → **0 < req+0x1C(IV0) ≤ 0x203F**（IV0==0 也落错误支）。
- `0xA1DF74..0xA1DF7C` → **req+0x20(IV1) ≤ 0x203F**。
- `0xA1DFF8..0xA1E000` → **IV1==0 或 IV1==IV0**（否则 error）。
- `0xA1E004 cmp w1,#2; beq 0xA1E0C8` → w1==2 时 `w1=0`，再 `bl 0xA13770`（否则 tail b）。

⇒ SDM13 的 `(13,85,2,12,0)` 全过（IH=2 特例、IV0=12 整除、IV1=0）；SDM10-A 的 `(13,235,2,4,0)` 也过（它只是因为门关而到不了）。这里也不看 `+8C`。

### 3.2 `0xA13770` 做了什么（◆）

`0xA13770(w0=id, w1=key, x2=req)`（`0xA13794–9C`）：
```
w24,w23 = ldp [req+0x10]   ; tStartPoint.X, tStartPoint.Y
w22,w21 = ldp [req+0x18]   ; IntervalH, IntervalV[0]
w20     =      [req+0x20]   ; IntervalV[1]
bl 0xAB6770 → bl 0xAB67A0   ; id→容器数组对象：base 0x1_17875938 + (id&0xffff)*0x2D0
```
- **扫对象**（0x2D0 步长）：`type==3 且 [obj+8]==w1` ⇒ 命中（该 area 的 PD 描述对象）；`type==2` ⇒ **h=w5=[obj+0x30]，v=w6=[obj+0x34]**，并读 `[obj+0x28]+0x2CC`（w11=lrsb）与 `+0x430`（w2=ldivhmix）。type 0x16/0x17 ⇒ 失败（ret 7）。
- **约束**：`IH==2 或 IH%4==0`（0xA1382C–38）；另有 lrsb/ldivhmix 子配置门（`w11=[obj+0x28]+0x2CC`、`w2=[obj+0x28]+0x430`，0xA13818–48 / 0xA13E1C 错误支）；IV1 若≠0 必须==IV0（0xA1380C–14）。
- **h/v 主源 vs fallback**：`0xA13900 cbz w5 → 0xA13C94 ldp w5,w6,[x19,#0x24]` ⇒ **h/v 来自 type-2 对象 `+0x30/+0x34`；为 0 才退回 req+0x24/+0x28**（不是 SDM）。
- **对齐**（0xA1394C–0xA139A0）：`w24 = X − h`、`w9 = Y − v`；`udiv`/`madd` 把 `w24` 向上取整到 `IntervalH` 倍数、`w9` 向上取整到 `IntervalV0` 倍数（`startH'=ceil((X−h)/IH)·IH`，`startV'=ceil((Y−v)/IV0)·IV0`；还有 `w1`/边界分支 0xA13D54/0xA13C80 等特例）。
- **输出**（0xA13A98 起，x3=x19=[obj+0x28]，重复两块，步长 0x1D0）：
  - `+0x5C2/+0x5E6/+0x60A` 三组各 **9×u16**（同一个 w6）；`+0x62E` 第四组 9×u16（w10）；`+0x520+8i` 清零；
  - `+0x652` 起 **64 字节列 mask**（0xA13AE8–0xA13B08 的 x0=0..0x3F 循环；0xA13B68 再写 0x692..0x6D2）；
  - `+0x5B0+i` 9 字节（w12）、`+0x6D2/+0x6D4/+0x6D8/+0x6DC/+0x6E0` 等控制量（0xA13B10–20）。
- **性质**：字符串 `tCorArea.tSize.Width/Height`、`tPdafPixel.tStartPoint.X/Y`、`IntervalH`、`IntervalV[0]/[1]`、`parameter error(lrsb/ldivhmix on)`、`CE_ImgPipe_SRO_PCTC_IQ_Set_CtCorCoef` 都在附近 → 这是 **CE ImgPipe SRO/PCTC 的 PD area 参数块**（共享 RAM 对象，由 CE/SRO/SDC 消费的硬件配置），**不是** `45×76` job（`0x713580`）、`41×19` block（`0x379AE0`）、phase 索引 `180·row+45·phase+col+2` 的任何输入。

---

## 4. tPdaf 语义 × 两套网格的差（算术，◇）

### 4.1 字段是什么（◆ 名字；◇ 单位解释）

| 字段 | SDM 偏移 | SDM13(E1-B) | SDM10-A | 解释 |
|---|---:|---:|---:|---|
| `tStartPoint.X` | +0x90 | 13 | 13 | 起点列（像素） |
| `tStartPoint.Y` | +0x92 | **85** | **235** | **起点行**（1:1 图像行坐标） |
| `IntervalH` | +0x94 | 2 | 2 | 水平采样间隔（列；0xA1DE20 要求 0<IH≤0x40） |
| `IntervalV[0]` | +0x96 | **12** | **4** | **垂直行间隔（行/PD 行周期）** |
| `IntervalV[1]` | +0x98 | 0 | 0 | 第二间隔（0=不用；非 0 必须==IV0） |

- 与 7-wide area 的同源（◆）：SDM13 `out2[0]=13=X`、`out1[1]=out2[1]=85=Y`、`out1[2]=out2[2]=4=2·IH`、`out1[3]=out2[3]=12=IV0`；SDM10-A 的 `out1[1]=15`、d1=1 与自己的 Y=235、IV0=4 不合（**唯一破例**）。
- **来源**：SDM body `+0x90..+0x98` per-mode 表 → `0x9837E0`（5 字段）/`0x9838D0`（4 字段）→ getter `0x9782E0/0x9782F0` → `0x896D00` 44B 模板 → `0x8CDEC0` → 请求 → `0xA13770`。**不是 SEN 寄存器；是 CE imgpipe 的 SW 配置块**（0xA13770 只写共享 RAM 对象，不直接写 MMIO）。另 `0x9837E0` 在子配置位下会把 5 字段缓存在 `[…+0x18000+0xBC0..]`（影子/调试读数，○）。
- 「不是网格/窗口映射」的旧结论只在 *45×76/41×19/phase 索引* 意义上成立 — **作为 CE PD area 的起点/间隔，它确实是采样网格定义**，这正是本轮的细化。

### 4.2 对齐后的网格（◇；h/v 主源未 live 读，示例取 h=1、v=1 或 3）

| | E1-B SDM13 (13,85,2,12,0) | SDM10-A (13,235,2,4,0) |
|---|---:|---:|
| `startH=ceil((13−h)/2)·2`（h=1） | 12 | 12 |
| `startV=ceil((85−v)/12)·12` | **84**（v=1→84；v=3→82→84） | — |
| `startV=ceil((235−v)/4)·4` | — | **236**（v=1）或 **232**（v=3） |
| 行步长 | **12** | **4** |
| 行数（到 1136 窗） | `84+12k→k=0..87` ≈ **88 行** | `232/236+4k` ≈ **226/227 行** |
| 原族 `H=rectH//d1` | 1136//12 = **94** ✓ | A0 人工 334 ✗（1136//4=284；d1=1） |
| area 同源 | X/Y/2IH/IV0 逐项合 ✓ | out1[1]=15、d1=1 不合 ✗ |

**读法**：SDM10-A 与 E1-B 不是「同一个网格换个名字」，而是**完全不同的采样行集**（起点差 ~148–152 行，步长 3×）。SDM13 的 `H=94` 与 `IV0=12` 是同一张 7-wide 网格的两种写法（`d1==IV0` 的原生族：SDM1 336/12、APS-C 193/12、SDM23 334/4）；SDM10-A 破坏了这个等式（d1=1、IV0=4、H=334）——这是「**A0 折中值**」的又一旁证（◇；8-wide 的 S9 SDM24 H=72 不走此式）。

### 4.3 它**不能**解释什么（◇/◆）

- 改不了 45×76（`0x713580` job 的 W_raw/H_raw、`block+8=76>>2=19`、`block+7=min(45,41)`）、改不了 4-phase 索引（`180·row+45·phase+col+2`）、改不了 `idx=41·row+col`、也改不了 `w28=32` 一致簇；这些全为写死字面量/固定结构。
- 44B 与 PBLM 之间**没有** app 级调用链（`0x8A5B80→0xA1DE20→0xA13770` 的输出块不在 `0x713580`/`0x379AE0`/`0x37AC3C` 的输入里）。所以「tPdaf → P̄ 场」只能经 **CE/SRO 硬件的 PD 像素抽取**，→ **element 池/valid 分布**，再→ P̄；这只是 ◇ 路线。
- **「场更平/更宽」还没有 T2 全场证据**（S30 是 s98=5 锁内的冻结值）；即使要解释，也只能说「换了一组采样行 → 可用 element 分布/覆盖变」，不能把「场平」当已证结果。

---

## 5. 因果链判定（回答题面 4）

```
SDM13 body (+0x90..98) 13/85/2/12/0
   │ 0x9837E0/0x9838D0 getter (0x896E60/0x896E70)
   ▼
0x896D00 栈模板 sp+0xC0 ──0x8CDEC0──► modeRecord+0xC8 44B (X,Y,IH,IV0,IV1,h/v fallback)
   │ 门 +0xC5 = (SDM+0x8C) & (0x936730()==0) & bit11==0 ...（0x8CE038）
   │   SDM10-A: +8C=0 ⇒ +0xC5=0 ⇒ 0x8A5B94 ret（不发送）
   │   E1-B: +8C=1 ⇒ +0xC5=? 未 live 读（还可能被 0x952740/0x936730/bit11/mode/4FCD40 挡）
   ▼
0xA1DE20 校验 (+0xC bit0=0; 0x18∈[1,0x40]; IV0/IV1≤0x203F; IV1==0||IV0)
   ▼
0xA13770: startH=align_up(X−h, IH), startV=align_up(Y−v, IV0); h/v 主源 0xAB67A0 type-2
   ▼
CE ImgPipe SRO/PCTC PD area 块（9×4 u16 + 64B mask + 控制量；重复 2 块；共享 RAM）
   ▼  ◇ 仅硬件路径
CE 抽出的 PD element → PBLM 45×76 → 41×19 → 一致簇 → s16 → P̄
   (45×76/41×19/索引 180·row+45·phase+col+2 无 tPdaf 输入)
```
**裁决**：⑴ **门机制已经钉死到指令级**；SDM10-A 的 44B 是「已构造、未发送」，不是「没构造/走了 fallback」。⑵ **tPdaf 确实是 CE PD area 的起点/间隔定义**（对齐公式 + pattern mask），机制真实。⑶ **但把「SDM13 形」的病根判给 tPdaf/44B 仍只有 3/10 ◇**：`+0xC5` 从未在 E1-B live 读（「门开」未证）；无 app→P̄ 链；「场平」未测；另有一个未追尽的 getter 读者 `0x2E9A40`（用 Y/IV0，非 44B）。

> 若想证伪/证实：T-B 阳 ⇒ 44B 的 sampling-grid 路线坐实；T-B 阴且 `+0xC5` 确认=1 ⇒ H1 死；T-B 阴但 `+0xC5` 仍 0 ⇒ **不可判**（只能先补门/走 `+8C`+门条件，或改做 E1-B 上 P4a/P4b 反证）。

---

## 6. T-B 施工单（SDM10-A 底座；若回相机）

**基线**：SDM10-A = 361 body + T0(4 u16: 0xA2=4,0xA4=1,0xB0=4,0xB2=1) + A0(3 u16: 0xA8=6064,0xAA=334,0xB8=334)；**body sha16 `e4f644338eed1bc5`**；`+8A=1`、`d1=d2=1`、`H=out1[6]/out2[6]=334`、`tPdaf=(13,235,2,4,0)`、`+8C u16=0x0100`。**保持 H=334、+8A=1、d1=d2=1、7-wide/8-wide area 全部不动。**

### 6.1 写点（SDM10 body file `0x20C3F60`，PA `0x4_1EAF9F60`；3 项 = 1B + 2×u16 = 5 B）

| # | PA | file | 字段 | old → new | old bytes → new bytes |
|---:|---|---|---|---|---|
| 1 | **`0x4_1EAF9FEC`** | `0x20C3FEC` | `+0x8C` 低字节（u16 @+0x8C：0x0100→0x0101） | `0x00→0x01`（+0x8D 留 `0x01`，+0x8E 留 `0x01`） | `00` → `01` |
| 2 | **`0x4_1EAF9FF2`** | `0x20C3FF2` | `tPdaf.Y`（u16） | `235→85`（0x00EB→0x0055） | `eb 00` → `55 00` |
| 3 | **`0x4_1EAF9FF6`** | `0x20C3FF6` | `tPdaf.IntervalV[0]`（u16） | `4→12`（0x0004→0x000C） | `04 00` → `0c 00` |

**新 body sha16 = `28aee01681bff0e2`**（= SDM10-A body 改这 3 项后 192B；用于回读校验）。**别改**：`+8A`(PA `0x4_1EAF9FEA` 保持 `01`)、`d1/d2`(`0x4_1EAFA004`/`0x4_1EAFA012` 保持 `01 00`)、`out1[6]`(`0x4_1EAFA00A` = 334)、`out2[6]`(`0x4_1EAFA018` = 334)、`+90/+94/+98` (X=13, IH=2, IV1=0)、area 14 字段。

### 6.2 回读 + 判据（同 boot 先读回，再行为）

1. **回读三处**：`0x4_1EAF9FEC` 读 `u16=0x0101`、`0x4_1EAF9FF2` 读 `u16=85`、`0x4_1EAF9FF6` 读 `u16=12`；`+8A=1`、`out1[6]/out2[6]=334` 未变；body sha16=`28aee01681bff0e2`（若按 192 B 读回）。读回不对 → 停、回滚。
2. **门判据（关键，不能省）**：`+8C=1` 不等于 44B 已发。若可读，读 `modeRecord+0xC5`（或 `0xA1DE20`/`0xA13770` 是否被调）：
   - `+0xC5==0` ⇒ **T-B 未真正执行**（可能被 mode / `0x952740` / `0x936730` / bit11 / bit1 / `0x4FCD40` 挡；先查 C1–C10，或回到 `pd44b_acceptance §2.5` 的条件表）。此时任何「无改善」**都不能判 tPdaf 死**。
   - `+0xC5==1`（`+0xF8` 普通路径也应=1）⇒ 44B 已发，可判。
3. **行为判据（同 16:9 全宽窗 6084×1138 v=3，eSM46 预览/S6 栈，与 SDM10-A 基线 0% / E1-B 99.6% 同拍法）**：
   - 主：s98=5 占比（SDM10-A 0% → 若显著上升 = 阳）；
   - 辅：T2 41×19 的 s16/valid 全场（median/width）、element 直方图（w11/v6/G3/v8、nb7c/nelem）、`P̄` 分布 —— 「场变平/变宽」必须由 T2 回答；
   - 另验 H 不变（`w26=0x14E000`, plan 1516×334）。
4. **阴/阳**：`+0xC5==1` 且 s98 仍 ~0 ⇒ **H1 死**（tPdaf/44B 不足），下一步 T-A/P1 拆 H 三元组；s98 升 ⇒ **采样网格坐实**，再 2×2 拆 X/Y、IH、IV0（一次一个）。
5. **回滚**：写回 `0x4_1EAF9FEC` `01→00`、`0x4_1EAF9FF2` `55 00→eb 00`、`0x4_1EAF9FF6` `0c 00→04 00`（body sha16 回 `e4f644338eed1bc5`）；异常（花屏/fatal）→ 立即回滚/拔电池。**只做这一枪，不叠 area/T0/8A/7C。**

### 6.3 若 E1-B（SDM13 形）仍在机上：反向反证更便宜（可选，**非** T-B）

- `+8C` PA `0x4_1EAFA22C`：`01→00`（u16 0x0101→0x0100，仅关 44B 候选）；
- `tY` PA `0x4_1EAFA232`：`55 00→eb 00`（85→235）；
- `IV0` PA `0x4_1EAFA236`：`0c 00→04 00`（12→4）。
若 E1-B 99.6% 掉 ⇒ 该字段组必要（大线索）；若不掉 ⇒ 44B/tPdaf 不是必要因。**别在 E1-B 上把 `+8C` 和 tPdaf 拆开各投一次**（先做 P4a 关 8C 单变量）。

---

## 7. 结论 + 打分 + 边界

| 命题 | 级 | 分 |
|---|---|---:|
| A 路真门=`+0xC5`；0x8A5B94 早退；+0xC5=+8C∧其他条件（0x8CDEC0） | ◆ | 10/10 |
| B 路 +0xF8 普通路径=+0xC5（bit15 强制 1 / bit13 强制 0 特例） | ◆（bit 未 live 读） | 8.5/10 |
| SDM10-A 44B：已构造、未发送；无 fallback 44B 源 | ◆ | 9.5/10 |
| 44B 字段表（X/Y/IH/IV0/IV1 + h/v fallback）与 0xA13770 对齐/9×4/64B mask | ◆ | 9/10 |
| tPdaf 是 CE PD area 的起点/间隔（非 45×76/41×19/phase 索引） | ◆（机制）/◇（单位解释） | 8.5/10 |
| tPdaf/44B = SDM13「形」的病根（H1） | ◇ | **3/10**（旧 3.5→3：门未 live 读；E1-B 前提要降级） |
| tPdaf/44B 能解释「场更平/更宽」 | ○ | ≤1.5/10（T2 未测，场平本身未证） |

1. **◆ 门已确认**：`+8C` 只提供 `+0xC5` 的候选 w25；**SDM10-A +8C=0 ⇒ +0xC5=0 ⇒ 0x8A5B94 早退**（A 路确定；B 路普通路径 +0xF8=+0xC5 也 0）。**44B 记录已构造（tPdaf 已在 modeRecord+0xC8 里），只是没发出**；不是「没构造」，也不是走了 fallback 源（h/v 主源是 0xAB67A0 type-2 对象，SDM 的 tPdaf 并非 h/v）。
2. **◆ 44B 内容/消费者**：字段= tPdaf 5 元 + 调用者 h/v fallback；`0xA13770` 是 CE ImgPipe SRO/PCTC 的 PD-area 配置器（向上对齐到 IH/IV0 → 4×9 阵列 + 64 列 mask + 控制量，两块），**不是 45×76/41×19 的统计网格**。
3. **◇ 因果链**：SDM13 `(13,85,2,12,0)` → 起点约 (12,84)、行步长 12（~88 行）；SDM10-A `(13,235,2,4,0)` → 起点约 232/236、步长 4（~226 行）⇒ **网格不同（起点↓~150 行、密度 ×3）**，与 7-wide `H=rectH//IV0` 自洽；SDM10-A 的 H=334 与 IV0=4/d1=1 都不自洽（A0 折中）。但 44B 只能经 CE 硬件 → element 池 → P̄；**app 内无 X/Y→P̄ 指令链**；E1-B 的 `+0xC5` 从未 live 读；「场平」无 T2。⇒ **不是已证的病根**，只是唯一「直接改 PD area/pattern」的候选（3/10）。
4. **下一步**：R1 T2 全场 → T-A（H-only）→ T-B（本文 §6，**带回 `+0xC5` 判据**）。别在未读 `+0xC5` 时把 T-B 阴写成「44B 不是因」。
5. **边界（○）**：本报告是静态逐指令+算式；未 live 读 `modeRecord+0xC5/+0xF8`、子配置 bit1/11/13/15、type-2 对象 h/v、`0x2E9A40` 的语义、`0xA13770` 输出块的实际硬件消费者；未跑 QEMU、未连相机、未写任何其它文件。评分主观。

---

### 附：复核地址（file）
- 发送：`0x8967E4`（入口条件）、`0x896800/810/824`（A/B 调用）、`0x8A5B80/8C/94/CFC`、`0x8A5D50/5C/64/ECC`；
- 门写者：`0x8CDEC0`（`0x8CDF24 w25=+8C`、`0x8CDF30 0x952740`、`0x8CDF68 bit11`、`0x8CE02C 0x936730`、`0x8CE038 strb +0xC5`、`0x8CE054` 支）、`0x936730`；
- 构造：`0x896D00`、`0x896E40/60/64/70/84/90/B8/EC/F0/FC`、`0x9837E0`（5 字段）、`0x9838D0`（4 字段）、`0x9782C0/E0/F0`；
- 搬运：`0x8CDEC0`（清 `x21+4..0x13`；copy `+0x14..+0x2C`）、`0x8CE140`（`0x8CE1E0` 普通、`0x8CE2C4/2E0` bit15/13）、`0x8CE090`；
- 消费者：`0xA1DE20`（`0xA1DE38` / `0xA1DEB0` / `0xA1DF00` / `0xA1DF74` / `0xA1DFF8` / `0xA1E0D0`→`0xA13770`）、`0xA13770`（`0xA13794–9C` 字段、`0xA137D4` h/v、`0xA13818–38` 约束、`0xA13900` fallback、`0xA1394C–A0` 对齐、`0xA13A98–B24` 4×9+64B mask）、`0xA1E1F0`（B 路 consumer）、`0x2E9A40/0x2E9C60`（另一个 tPdaf getter 调用者，○）。
- SDM10-A：body file `0x20C3F60` / PA `0x4_1EAF9F60`；T-B 3 项 PA 见 §6.1。E1-B(SDM13)：file `0x20C41A0` / PA `0x4_1EAFA1A0`；`+8C`/tY/IV0 分别 `0x4_1EAFA22C/232/236`。
