# round11 · 离线：4 条 out record → out+0x80/S+78 的「选择/合并」规则（逐指令）与 zone0/zone1 归因

> 2026-12-18 02:50–03:10｜子代理 `outrecord-select`｜**全程只读离线**：未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM；**只写本文件** `work/round11/offline_outrecord_select_20261218.md`。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`），capstone 5.0.7 直读。
> 口径：**file** = 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、`D=0x1_15C89050`（D 每 Y1 由 0x385CE0 重建）、`P_obj=0x1_0FDF8998`、`R=[S+0xC0]`、`ctx=0x1_15C0C1E0`、`W=0x1_0F870000`。
> 数据：`pdmulti_60p_{v6open,s16scale2,w28,rt,rt2}.txt`（32 列）；`postgate_read_60p.json` / `postgate_read_after_af.json`（唯一含 out+0x7E/0x7F/0x85/0x86/out+4 的 live 采样）；`offline_pickmode_statics_20261218.md`、`offline_s16_pick_selection_20261218.md`、`offline_s16scale_mechanism_20261218.md`、`offline_function_af_eval_20261217.md`（F1/F7）、`offline_af_eval_static2_20261217.md`（§6）、`af_random_60p.md`、`postgate_phase.md`。
> 证据级：**◆** 逐指令/逐字节/纯算术/直读｜**◇** 控制流 + 读数自洽｜**○** 缺 live。

---

## 0. 一页纸（先看这 14 条）

1. **◆ 4 条 out record 的布局**：`out + 0x38·pass + 0x1C·zone`（pass∈{0,1}，zone∈{0,1}；`0x3820B4` 等），每条 0x1C B：**`+4` = code**、**`+8` = 候选 word（idx<<16 | row<<8 | col）**、**`+0xC` = target（= S+74，s74）**、`+0x10` = block+0x1254 word；初始 `code=6 / word=0x030B1329 / target=0xFF800000 / u32=3`（`0x381DF0–0x381E4C`）。**out+0x80 初值 6**（`0x381E4C`）。
2. **◆「4 条 → 1 条」的合并/选择 100% 在 `0x381D90` 的尾部 `0x382230–0x3825B8` 做**；**唯一的终写是 `0x3825D0 str w3,[x28,#0x80]`**（同时 `0x3825C0` 写 out+0x86、`0x3825C4` 写 out+0x85、`0x3825CC` 写 out+0x84）。`0x388310` / `0x3884F0` / `0x388470` **不做选择**（见 3）。
3. **◆ 更正口径**（题面「out+0x85 = 选中 zone 的位」易误读）：**`out+0x86` = 选中 zone（0/1）；`out+0x85` = 该 zone 的 pass 位 `out+0x7E[zone]`，即选中的「趟」索引（0/1）**。`0x3825C0 strb w4,[out+0x86]`（w4=zone，`0x382758` 里 w4=1）；`0x3825C4 ldrb w0,[out+x0+0x7E]`（x0=zone，`0x3825B8 add x0,x28,x0`）→ out+0x85；`0x3884F0` 的 index = **`0x38·out+0x85 + 0x1C·out+0x86` = 0x38·pass + 0x1C·zone**（`0x3884F0–0x388508`）。**postgate live `out85=1 / out86=0` = pass1 / zone0**，与 `out+4=5`（pass0 zone0 未选中）自洽。⇒ out+0x85 是「选中 zone 的那一位（over/under 位）」= 选中趟。
4. **◆ 选择规则是两段、且不是「取最好 code」**（记号：段 A 的 `c0/c1` = 该 zone 的 pass0/pass1 code；段 B 的 `c0/c1` = zone0/zone1 各自「选中的那一趟」的 code）：
   - **段 A（每 zone 选趟）**：`out+0x7E`（zone0）/`out+0x7F`（zone1）在 `0x3822A0–0x3822BC`（正常支）与 `0x3826E0–0x38273C`（两趟都 ≤1 支）现算。**c0>1 → b=(c0≥c1)**（低 code 胜、平局取 pass1）；**c0≤1<c1 → b=0**（pass0）；**两趟都 ≤1 → 不比较 0/1**，改按 word/target/D0 的启发式（§2）。
   - **段 B（zone 之间）**：`0x382504–0x382544` 取 `c0=c[b0][0]`、`c1=c[b1][1]`；`0x382748` 起：**c0>1 → 低 code 胜、平局→zone1**（`0x382750–0x382758`）；**c0≤1<c1 → zone0**（`0x3828C4`）；**c0、c1 都 ≤1（都 main）→ 完全不比 0/1，改 tie-break**（§3）：
     - `|t0−t1| < 5·(out+0x7C) ∧ b0==b1` → **target 大者胜**（`t0≥t1 → zone0`，否则 zone1）；
     - 否则 → **`b0 < b1 → zone0`，其余 → zone1**。
   - **⇒ "都 main 时默认就是 zone1"**：若 target 差大（60p 常态 ~2300）或 b0==b1，zone0 只有在 `b0<b1` 时才赢。**「code 0 比 code 1 好」在这条支里不可见**。
5. **◆ 不是最大 popcount / 不是第一个非主 / 不是 zone0 优先**：`0x382230–0x3825D0` 内**没有读** popcount / block+0x1254 / score / accept —— 这些早在 `0x380FB0`/`0x380560` 里折成了 `out record+4` 的 code；选择树只读 `out+4..+0x64` 的 code/word/target、`out+0x74/0x76/0x78(仅 shape2 预门)/0x7C/0x7E/0x7F` 与 D/S/P/ctx 少数字节（`out+0x77` 只写不读）。
6. **◆ 为什么是 zone1（60p 的归因，◇ 到 live 值）**：`zone1` 是 `mode=0` → `0x37F4E0` 取**最后一条 = 桶号最大** → `s16` 大（v6open 440；s16scale2 72–164，score 35–41）；`zone0` 是 `mode=2` → `0x37F420` 取 |桶−30| 最小。**zone1 的 code 由 S+78≤1 知是 main（0/1）；zone0 是否 main 都导向 zone1**：c0≤1 → 走 4 的 tie-break（**不比 0/1**），c0>1 → `c0≥c1 → zone1`。`t1−t0≈2288`（v6open）远大于 `5·BC≈260` → 走「b0<b1? zone0 : zone1」。**观察到的都是 zone1 → 反推 b0≥b1（最可能 b0=b1=1，即两 zone 的趟都选 pass1；postgate D58=4 的 out7e=out7f=1 同形）**。s16scale2 的 30 个 main 里 27/30 有 Δ≥252（仍走远支），另 3 个 Δ=120/127/235 走「近支」也因 `t1>t0` 落到 zone1。
7. **◇ 大 s16 反过来（在「list 有 30 附近桶」的前提下）支持 `D+0x36f=1`（zone1 走增补 → mode=0）**：若 D+0x36f 也是 0（zone1 mode=2），两 zone 都会选 bucket30 附近 → s16 小；实际 s16=440/72–164 ⇒ D+0x36f=1。**保留替代解释**（pickmode 已列）：D+0x36f 可能=0，两个 zone 都 mode2 但 `0x37F420` 的 argmin 因 list 无 30 附近 entry（被 (A8,AC) 带裁掉/只有高桶）而落到高桶 → 也会是大 s16。**要定案必须同拍读 D+0x36e/0x36f 或 [list+0x7a1]/list 桶号（○）**；本报告以下按题面前提（zone1 mode0）展开。
8. **○ zone0 的 code 无法用现有 32 列数据定**：`out+4/0x20/0x3C/0x58` 与 `out+7E/7F/85/86` 在 v6open/s16scale2/w28/rt 都没采到（**唯一 live 是 postgate D58=4 的末样本**：out4=5、out7e=1、out7f=1、out85=1、out86=0、out84=0）。从选择树只能给**互斥两种**：① zone0 code=0/1（则它是被 tie-break 掉的；若 v6open 的 s78=1 正是 c0=0、c1=1 → zone1 仍赢 → **s78=1 不能反推 zone1 code 更好**，只能说明"选中记录 code=1"）；② zone0 code>1（则它按低 code 规则名正言顺输给 zone1）。**要定案必须下一枪直接读 4 条 record**（§7）。
9. **◇ A2（`0x380898 → mov w0,#2`，强制 mode=2）生效后：4 条 out record 会同时变成 mode2 → 默认支 →（需 bit6 或 list flag）→ `0x37F420` → 桶 30 → `s16≈−15` → `|s16|<50` → code0（若 pick 成功）**。这时两 zone 都 main，tie-break 仍在，但**选谁都小了**：两 zone target 接近 → 进「近支」`t0≥t1 ? zone0 : zone1`（多半 zone0）→ 结果 s16 小。**所以 A2 后仍可能是 zone1，但 zone1 的 s16 也变小 —— 这正是我们想要的**。
10. **◇ A1（`0x37F524` 改 `b 0x37F5E0`）对 zone1(mode0) 无效**（mode0 在 `0x37F508` 就早退，根本到不了 0x37F524）；对 zone0(mode2) 也只是「把默认支从 max-sum 改到 0x37F420」。**bit6=0（W02[1].bit6 live 0）→ 原路进 0x37F420 与否只看 `[list+0x7a1]`（live 未采，倾 =1）**：flag=1 → A1 对 zone0 也无增量；flag=0 → A1 是唯一杠杆。**A1 单打不能解决 zone1 的大 s16；必须 A2 打头**。
11. **◆ 补丁建议（首选）**：`0x380898: e0eb68b9 → 40008052`（A2，`mov w0,#2`）；**配套 A1** `0x37F524: e0053037 → 2f000014`（`b 0x37f5e0`）只是为了「若 list flag=0 也能保证进 0x37F420」，不是主因。**不要改 `0x380954`**（第二次读的 mode 只做 0x380170 的 base 平局方向 `w24==1`；A2 后它仍读原 mode，对桶 30 选择无害）。
12. **◇ 次选（最小 1 条指令，仅在 live 证实 zone0 record 已是 main 时）**：在 both-main 的远支把 zone0 强制出来：**`0x382984` 的 `cmp w7,w8`（`ff00086b`）改成 `b 0x3825b8`（`0dffff17`）**（或把 `0x382988` 的 `b.lo` 改成无条件 `b 0x3825b8` = `0cffff17`）。效果：`out+0x86=0`、`out+0x85=b0`、`out+0x80=c0`（若 c0=0）→ 直接取 zone0（mode2，bucket30，s16≈−15）。**前提未证（○）：若 zone0 的 record 是 code5（pick NULL，s16scale2 式）则无效**；且它只改远支，近支仍按 `t0≥t1`。
13. **◆ 判据**（读什么看 4 条 record）：在 `0x388400`（`bl 0x381D90` 返回处）用 `out = sp+0xA8` 采 0x88 B：**code=+4/+0x20/+0x3C/+0x58；word=+8/+0x24/+0x40/+0x5C；target=+0xC/+0x28/+0x44/+0x60；u32=+0x10/+0x2C/+0x48/+0x64；阈值=+0x74/+0x7C(+0x78=D0)；趟位=+0x7E/+0x7F；终码=+0x80；子码=+0x84；pass=+0x85；zone=+0x86**。s16：`idx=word>>16` → `ldrsh [R+0x6290+2·(0xC36·arg10+idx)]`（arg10=desc[0xC](pass0)/desc[0x10](pass1)，A4=0 时 0/1）。也可以只采 `0x3825D0` 处 `w3/w4/x0`、或直接看 `S+7C`(zone)/`S+30`(main 时 = 选中 s16)。
14. **◆ 未采但需要的 4 个判定量**：`[list+0x7a1]`（0x3808A0 前 x1=list）→ 定 A2 是否够；`0x37F7BC` / `*param5` → 定 0x37F420 后有无「新候选覆盖成最大桶」；`0x380D44==x20`（code2）/`0x381904`（code5）→ 定 pick 是否 NULL；`D+0x36e/0x36f`（同拍）→ 定 mode 向量。判读树见 §7.2。

---

## 1. 4 条 out record 的布局与「谁写谁读」（◆）

`out` 在 `0x388310` 栈上 `sp+0xA8`，0x88 B；`0x381D90(x0=R, x1=&req, x2=out)` 是唯一生成者（`0x3883FC` 的唯一 BL 目标）。

| out 偏移 | 内容 | 写点 | 谁读 |
|---|---|---|---|
| `0x00/0x1C/0x38/0x54` | 4 条 record 基址（`0x38·pass + 0x1C·zone`） | 初始化 `0x381DF0–0x381E4C` | 0x3825xx / 0x3884F0 |
| `+4` | **code**（0..6） | `0x380FB0`（0x381134/0x38172C/0x381904/0x381980/0x381990）；`0x3821F4`=5；初 6 | `0x3822A0`、`0x382504` |
| `+8` | 候选 word = `idx<<16 | row<<8 | col` | `0x381150`（成功尾） | `0x382704`、`0x388524` |
| `+0xC` | target（s74） | `0x38116C`（`0x37DF60` 返回） | `0x3828D8`、`0x388528` |
| `+0x10` | block+0x1254 word | `0x381190` | —（不进选择） |
| `out+0x74` | u16 阈值 H = `(1+u32[P_obj+0x186C·arg11+0xB0])·u16[P_obj+0x8E]·u16[S+BC]`（live 2340/2295 = **45·BC**） | `0x382258` | `0x382730`（pass 位） |
| `out+0x76` | w19（60p=0）+ 状态（跑两趟间） | `0x382270` | `0x382598`、`0x382818` |
| `out+0x77` | w1（子码） | `0x382328/0x3824EC` | — |
| `out+0x78` | = S+D0（[sp+0xf4]） | `0x382280` | `0x3829B4`（仅 shape2 预门） |
| `out+0x7C` | u16 = S+BC（live 52/51） | `0x382288` | `0x3828CC`（5×BC 带） |
| `out+0x7E/0x7F` | zone0/zone1 的**趟位** b | `0x3822BC`、`0x382370` | `0x382504`、`0x3828E8`、`0x3825C4` |
| **`out+0x80`** | **最终 code** | **`0x3825D0`**（`w3`） | `0x388400`→`0x388470`→S+78 |
| `out+0x84` | 子码 w1 | `0x3825CC` | `0x388460/0x388464`→S+6E |
| `out+0x85` | **选中趟 = `out+0x7E[zone]`** | `0x3825C4/0x3825C8` | `0x3884F8`（×0x38 的 pass） |
| `out+0x86` | **选中 zone**（0/1） | `0x3825C0`（w4） | `0x3884F0`（×0x1C 的 zone）、`0x38852C`→S+7C |

**4 个消费者分工（逐条）**

```
0x3883FC  bl 0x381D90                    ; 生成 4 条 record + 选 1 条 → out+0x80/84/85/86
0x388400  ldr w0,[sp,#0x128]             ; = out+0x80
0x388404  cmp w0,#1; 0x388408 b.ls 0x3884F0   ; main(0/1) 支
0x38840C  cmp w0,#6; 0x388410 b.eq 0x388B2C   ; 无结果支
0x388414..                              ; 其它 2..5：only 写 S+78
0x388468  ldr w1,[sp,#0x128]             ; out+0x80
0x388470  str w1,[x0,#0x78]              ; S+78 = out+0x80  （所有码都走）
```
```
; 0x3884F0 main 支：只是「按已选 (pass,zone) 反查 record」，不是选择器
0x3884F0  ldrb w0,[sp,#0x12E]            ; = out+0x86 = zone
0x3884F8  ldrb w3,[sp,#0x12D]            ; = out+0x85 = pass
0x3884FC  mov x1,#0x38; 0x388500 mul x1,w3,x1
0x388504  mov x4,#0x1C; 0x388508 madd x0,w0,x4,x1   ; index = 0x38*pass + 0x1C*zone
0x38850C  add x1,sp,#0xb0                ; &out+8
0x38851C  add x3,sp,#0xb4                ; &out+0xC
0x388524  ldr w1,[x1,x0]                 ; out+8+index  = word
0x388528  ldr w28,[x3,x0]                ; out+0xC+index = target
0x38852C  strb w2,[x21,#0x7c]            ; S+7C = zone
0x388538  stp w1,w28,[x21,#0x70]         ; S+70=word, S+74=target
0x388540  str w1,[x21,#0x80]             ; S+80 = desc[A4][3+pass]（x22=x24+4*(5*A4+pass)）
```
⇒ **`0x3884F0` 不参与 4 选 1；`0x388470` 只是落 S+78；`0x388310` 只是调用+分派；`0x3825D0` 是唯一的「out+0x80=选中的 code」写点**。
>`0x388310` 用 `out+0x80≤1` 判 main（`0x388404–0x408`）；`0x388468/0x470` 对所有码都写 `S+78=out+0x80`。`0x38852C/538/540` 只在 main 支跑（other 不写 S+70/74/7C/80）。
> **「x20」澄清**：若指 `0x37F4E0` 返回的 list entry `x20` —— **它不进本选择树**（只用于 `0x380170` 桶内挑 record 与 `0x380560` 的 code2 复选）；若指 `out+0x20` —— 它是 **pass0/zone1 的 record 基址**（code 在 out+0x24），4 条之一（§7 的 `c01`）。

---

## 2. 段 A：每 zone 的趟位 `out+0x7E/0x7F`（逐指令，◆）

进入两趟循环后的选择段。**记号**：本节 `c0/c1` = 同一 zone 的 pass0/pass1 code；§3/§0 段 B 的 `c0/c1` = zone0/zone1「选中趟」的 code（即 `c[p][z]`）。设 `x1 = out + 4 + 0x1C·zone`（zone0→out+4；zone1→out+0x20），`c0=[x1]`（pass0 code）、`c1=[x1+0x38]`（pass1 code）、`word0=[x1+8]`、`word1=[x1+0x40]`、`t0=[x1+0xC]`、`t1=[x1+0x44]`、`D0=[sp+0xf4]=S+D0`、`H=u16[out+0x74]`、`w5`=S+88 入口支状态（60p `S+88=0x101 → w5=2`，`0x38226C`）。

```
0x3822A0  ldr w2,[x1]         ; c0 (pass0)
0x3822A4  ldr w4,[x1,#0x38]   ; c1 (pass1)
0x3822A8  cmp w2,#1; 0x3822AC b.ls 0x3826E0   ; c0<=1 -> 特例
0x3822B0  cmp w2,w4; 0x3822B4 cset w2,hs       ; b = (c0 >= c1)
0x3822B8  add x4,x28,x0; 0x3822BC strb w2,[x4,#0x7E]   ; out+0x7E+zone = b
```
**c0>1 → b=(c0≥c1)**：即「低 code 胜、平局取 pass1」，b 就是 pass 索引。
**c0≤1（0x3826E0）**：
```
0x3826E0  mov w2,#0                ; 默认 b=0
0x3826E4  cmp w4,#1; 0x3826E8 b.hi 0x3822B8    ; c1>1 -> b=0（pass0）
0x3826EC  x4=[sp+0xe8]=P_obj; w6=[P_obj+0xB0]; w4=[P_obj+0x191C]; cmp; b.eq -> b=0
0x382700  cmp w5,#1
0x382704  ldp w2,w7,[x1,#8]      ; w2=word0, w7=t0
0x382708  w6=[sp+0xf4]=D0
0x38270C  w4=word0-D0; w2=word1-D0; w6=t1
0x38271C  b.ne 0x382914          ; 60p: w5=2 -> 这路
0x382720  cmp w4,w2; b.le 0x38291C   ; （w5==1 支，60p 不走）
0x382728  cmp w2,#0; cneg; w4=H; cmp; cset w2,gt   ; b = (|word1-D0| > H)
0x38291C  cmp w7,w6; cset w2,hi  ; b = (t0 > t1)
0x382914  cmp w4,w2; b.lt 0x382728   ; 60p: word0<word1 -> b=(|word1-D0|>H)
...
```
**60p（w5=2）的「两趟都 ≤1」支（◆）**：
- `word0 < word1` → `b = (|word1 − D0| > H)`；
- 否则 → `b = (t0 > t1)`。
（另有早期 `P_obj[0xB0]==P_obj[0x191C]` 直接 b=0；live 未读 ○。）
**所以 out+0x7E/7F 不是简单「pass0 是否更好」**：两趟都 main 时它变成 word/target/D0/H 的启发式；在 v6open 下 word=idx<<16 量级 ≫ D0/H，几乎总是 |word1−D0|>H 成立 → 若 word0<word1 则 b=1。**这也解释了为什么两个 zone 的 b 常同为 1**（◇）。

---

## 3. 段 B：zone 之间 4 选 1（逐指令，◆；正常路径）

**入口分派**（`0x3822C8–0x3822F8`，◆）：
```
0x3822C8  ldrb w0,[D+0x56]           ; zone 数（live 2）
0x3822CC  cmp w0,#1; 0x3822D0 b.ls 0x3822DC
0x3822D4  ldrb w1,[D+0x36F]; cbnz -> 0x3825F4   ; zone1 增补 flag
0x3825F4  bl 0x93A9C0; cmp w0,#4; ldrb w0,[D+0x56]; b.ne 0x3822E8 : b 0x3822DC
0x3822DC  adrp x19; ldr x1,[x19,#0xb00]; str wzr,[x1,#4]  ; 清 0x15C88FC0+4
0x3822E8  cmp w0,#1; b.ls 0x3824D8
0x3822F0  ldrb w0,[D+0x58]           ; shape
          1 -> 0x382590 ; 2 -> 0x3827A0 ; 10/12/13 -> 0x382314 ; 其它 -> 0x382490
```
**shape=1（v6open D58=1；live 2 里 2192/2200）**：
```
0x382590  ldrb w0,[x20,#4] (=S+0x88); cbz -> 0x3824D8
0x382598  ldrb w20,[out+0x76]; 0x38259C w1=0; cbnz -> 0x382794
0x3825A4  w2=2 -> 0x3824E4           ; out+0=2（状态码 w2）, out+0x76=0, out+0x77=0
0x3824F4  ldrb w0,[D+0x56]; cmp #1; b.eq 0x382340 ; b.ls 0x3825AC ; else 0x382504
```
**0x382504（zone 选择核心）**：
```
0x382504  ldrb w7,[x28,#0x7E]         ; b0
0x382508  mov w6,#0x38
0x38250C  umaddl x6,w7,w6,x28          ; x6=out+0x38*b0（zone0 胜出趟的记录基址）
0x382510  ldrb w5,[x28,#0x7F]; 0x382514 mov x8,x5 ; b1
0x382518  mov x11,#0x38; 0x38251C madd x5,x5,x11,x28 ; x5=out+0x38*b1
0x382520  ldr w12,[x5,#0x20]          ; c1 = [zone1 rec +4]
0x382524  ldr w3,[x6,#4]              ; c0 = [zone0 rec +4]
0x382528  cbnz w2, 0x382740           ; shape1: w2=2 -> 0x382740
0x382740  cmp w2,#1; b.eq 0x382778     ; 只有 w2==1 的支走这
0x382748  cmp w3,#1; b.ls 0x3828BC     ; c0<=1 ->「都 main」树
0x382750  cmp w3,w12; b.lo 0x382788    ; c0<c1 -> zone0（0x382788: x0=0,w4=0 -> 0x3825B8）
0x382758  mov w3,w12; mov x0,#1; mov w4,w0; b 0x3825B8 ; 否则 zone1
```
**`0x3828BC`（c0≤1）**：
```
0x3828BC  x0=0; w4=0
0x3828C4  cmp w12,#1; b.hi 0x3825B8    ; c1>1 -> zone0
0x3828CC  w13=u16[out+0x7C] (BC); w15=5*w13   ; 5*BC
0x3828D4  w5=[x5+0x28] (=t1); w6=[x6+0xC] (=t0)
0x3828DC  w14=|t0-t1|
0x3828E4  cmp w14,w15; 0x3828E8 ccmp w7,w8,#4,lt ; 0x3828EC b.ne 0x382984
0x3828F0  cmp w2,#4 -> ...; #5 -> ...; #3 -> ...；否则（w2=0/2）：
0x382908  cmp w6,w5; b.ge 0x382788      ; t0>=t1 -> zone0
0x382910  b 0x382758                    ; else zone1
0x382984  cmp w7,w8; b.lo 0x3825B8      ; b0<b1 -> zone0
0x38298C  b 0x382758                    ; else zone1
0x382788  x0=0; w4=0; b 0x3825B8        ; 选 zone0（out+0x85=out+0x7E）
0x382758  w3=w12; x0=1; w4=1; b 0x3825B8 ; 选 zone1（out+0x85=out+0x7F）
```
**尾写（◆）**：
```
0x3825B8  add x0,x28,x0                 ; x0=0/1（zone）
0x3825BC  x2=[sp+0xF8] (&out+0x80)
0x3825C0  strb w4,[x2,#6]               ; out+0x86=zone（0/1）
0x3825C4  ldrb w0,[x0,#0x7E]            ; out+0x7E+zone = b[zone] = pass
0x3825C8  strb w0,[x2,#5]               ; out+0x85=pass
0x3825CC  strb w1,[x2,#4]               ; out+0x84=子码 w1（shape1 路 =0）
0x3825D0  str w3,[x28,#0x80]            ; out+0x80=选中 code
```
**整理成表（shape=1、D+0x56=2、S+88.low=1 的 60p 常态）**：

| 条件 | 选中 | out+0x80 | out+0x85 | out+0x86 |
|---|---|---|---|---|
| c0>1 且 c0<c1 | zone0 的趟 b0 | c0 | b0 | 0 |
| c0>1 且 c0≥c1 | zone1 的趟 b1 | c1 | b1 | 1 |
| c0≤1 且 c1>1 | zone0 的趟 b0 | c0 | b0 | 0 |
| c0≤1,c1≤1, `|t0−t1|<5·BC` 且 b0==b1 | `t0≥t1`→zone0，否则 zone1 | 对应 c | 对应 b | 对应 |
| c0≤1,c1≤1, 其它 | `b0<b1`→zone0，否则 zone1 | 对应 c | 对应 b | 对应 |

**shape 变体的影响（◇）**：
- **shape=2**（0x3827A0）：`S+88.low==0`→0x3828A4；否则读 `D+0x36f`：`==0`→0x3824D8；`==1`→读 `W02[1]`：bit4=1→0x3827C4；bit4=0→`0x93A9C0()`：`==4`→0x3824D8，`!=4`→0x3827C4。0x3827C4–0x382A9C 是 ±5·BC 带 + `0x15C88FC0` 迟滞计数（用 `S+0xE0` 调整 counter）→ 不满足则置 w2=0 后仍落到 `0x382504`；**满足时置 w2=2/w1** 也落到 `0x382504`。**两 zone 都 ≤1 时最终仍走 `0x3828BC→0x3828F0` 同一棵树**（w2=0 与 2 在该处行为相同：都不等 3/4/5 → 比 t0/t1）。
- **shape=4**（postgate D58=4）：0x382490 若 `[ctx+0x810]&8==0`（或 shape==8）→ 0x382598（同 shape1）；否则 `sub w0,#5; cmp #9; b.hi` → 0x3827A8（shape2 路）。
- 其余（5/7/10/12/13 等）：0x382490 / 0x382314 走另一套 w2 值；**60p 的 v6open/s16scale2 主窗不涉及**（v6open 有 5×5/7×3 个瞬态样本）。

---

## 4. 为什么最终是 zone1（mode0 → 大 s16）而不是 zone0（mode2 → s16≈−15）

### 4.1 推理链（◇，逐环有指令/数据）

1. **zone1 是 `mode=0`**（◇ 前提，来自 pickmode：zone0 的 D+0x36e 恒 0→mode2；zone1 若 D+0x36f=1→mode0）→ 该 zone 的每一趟 `0x37F4E0` 走 `0x37F5C4`「最后一条 list entry」= 桶号最大 = 分数最高。v6open 观测 `S+70=0x1AD0A13`（idx 429, row10 col19）181 拍、Δ=s74−D0 中位 2288 → **s16≈440**（score 60、桶 59 饱和）；s16scale2 的 30 main 拍 s16=72–164（score 35–41，桶 35–41 顶端）也同样是「最大桶」。
2. **zone0 是 `mode=2`** → `0x37F4F8/508` 之后走默认支；若 `[list+0x7a1]!=0` → `0x37F420` 取 `|桶号−30|` 最小 → 桶 30 → score 30 → **s16∈[−15,0)**（未缩放）/ `s16≈−1.5`（/10 后）。它在 v6open 里**从未成为最后结果**（S+70 的 349 个 main 拍里没有 `s16≈−15` 的候选簇：按 S+70 分组后 Δ 不聚在 [−78,0)，唯一接近的 0x1D60B13 有 1 拍 Δ=−50，但同候选其余 96–372，属该候选 s16 自身 fill 变化）。
3. **zone1 的 code 是 main（S+78≤1）**；**zone0 不论是 main 还是 >1，都导向 zone1**：c0≤1（都 main）→ 命中 §3 的 `0x3828BC` 支，**它不比较 c0=0 与 c1=1 的大小**，只做 tie-break；c0>1 → `0x382750` 的 `c0<c1` 为假（c1≤1）→ 直接 0x382758 选 zone1。**所以不需要「zone0 也是 main」这个前提，zone1 也赢**。
4. **t 的差很大**：zone0 的 target `t0≈T−78`（bucket30，s16≈−15），zone1 的 `t1≈T+2288`（v6open；s16scale2 均值 +566）→ **`|t0−t1|≈2300 ≫ 5·BC≈260`**（v6open），**走 `0x382984`: `b0<b1? zone0 : zone1`**。s16scale2 的 30 main 里 **27/30** Δ≥252（远支）；另 3 拍 Δ=120/127/235 走「近支」`t0≥t1? zone0 : zone1`，因 `t1>t0` 仍 → zone1。
5. **观察到的终选恒为 zone1 → 反推 `b0≥b1`**（v6open）。最可能是 `b0=b1=1`：两 zone 的 pass0/pass1 都 main 且 §2 的启发式给出 b=1（word0<word1 时几乎必 |word1−D0|>H；或 t0>t1 时 b=1）。**postgate D58=4 的 live `out7e=out7f=1`** 佐证「b0=b1=1」是这类窗口的常态（◇）。
6. **⇒ 不是「zone1 的 code 更好」**：即使 zone1 的 code=1、zone0 的 code=0（更强的 main），选择树在这个支里也不会因为 0<1 改选 zone0；**它照样走 tie-break**。`s78=1` 只说明「选中 record 的 code=1」（= zone1 的 0.533 面积门走到 0x381134），**不说明 zone0 的 code 是什么**。
7. **大 s16 反过来（在「list 有 30 附近桶」的前提下）支持 `D+0x36f=1`**：如果 zone1 的增补 flag=0（→ mode=2），两 zone 都会选 bucket30 → 不会出现 s16=440/72–164。实际出现 ⇒ D+0x36f=1（zone1 走增补 → mode=0），与 pickmode §1.5 的「zone0 恒 2、zone1 常 0」互洽。**替代解释仍在**：D+0x36f=0（两 zone 都 mode2）+ list 无 30 附近桶（裁掉/只有高桶）→ `0x37F420` 也会挑到高桶 → 同样大 s16。⇒ 要钉死需 live 读 D+0x36e/0x36f 与 list 桶号（○）。

### 4.2 zone0 的 code 是什么？（题面问题，○）

- **v6open / s16scale2 / w28 / rt 的 32 列都没有 out+4/0x20/0x3C/0x58，也没有 out+7E/7F/85/86 → 定不了 zone0 的 code**（○）。
- 从选择树只能给**互斥的两种**：
  - **a) zone0 code ∈{0,1}（main）**：则它是被 tie-break 淘汰的（若 c0=0、c1=1 → zone1 仍赢 → 正是「s78=1 反推不了 zone1 code 好」的形态）；若 zone0 code=0 via abs(s16) 门，其 candidate 应满足 `|s16|<50`、`block(arg10)+0=0 → thr=50`（main A0=0）。
  - **b) zone0 code >1**（如 code5：pick NULL，0x381904）→ 则它是按「c1≤1<c0 → zone1」正当地输的。
- 倾向（◇，不外推为结论）：
  - 未缩放（v6open/rt/w28）的 main 率 97–98% 且 s16=440 → 至少 zone1 常 main；`pick_null=2640`、`pick_nn=2598`（rt）⇒ 约 44% 的 record 在 pick 里 NULL（code5）→ **zone0 很可能常是 code5/4，而不是 code0**。因此「zone0 是 main、只是被 tie-break 黑了」**不能当已证**。
  - s16scale2 更糟：`s78=5` 446/502（88.8%，code5），说明 /10 后两边 pick 都容易 NULL；zone0 的 mode2 pick 也未必成功。
- **要定案只能直读**（§7）：`out+4 / out+0x20 / out+0x3C / out+0x58`（4 code）+ `out+7E/7F`（b）+ `out+85/86`（最终 pass/zone）+ `out+8/+0x24/+0x40/+0x5C`（word→idx）→ 按 §3 的表复算，看分支是否与观测一致。

### 4.3 反例/边界：postgate 的 live（D58=4）
`postgate_read_60p.json`：`p4_out4=5`（c00=5）、`out7e=1`、`out7f=1`、`out85=1`、`out86=0`、`out84=0`、`out80=main01 960/960`。
- 解读（◇）：zone0 的 pass0=5（>1）→ b0=(5≥c10)=1 → **c10=pass1 zone0 是 main（0/1）** → `w3=c10≤1`；`out86=0` = 选中 zone0/pass1。
- 这条证明：**选择树确实能选 zone0**（不是恒 zone1）——走的是 `c0≤1` 支（c1 可能 >1 → `0x3828C4`；或两 zone main 且 `|Δt|<260 ∧ t0≥t1` → `0x382908`）。同时证明 **out+0x85=pass（=1）、out+0x86=zone（=0）**、**`out+4` 是不一定被选中的 record**。

---

## 5. A2 / A1 之后（题面问题 3）

| 项 | 结论 | 依据 |
|---|---|---|
| A2 作用点 | `0x380898 ldr w0,[sp,#0x28e8]` → `mov w0,#2`（`e0eb68b9→40008052`）。`[sp+0x28e8]` 就是 `0x381D90` 的 `[sp+0x114]`（mode）；0x380560 只把这个参数给 0x37F4E0 当 w0（`0x380898`）与 0x380170 的 w24（`0x380954`，只影响 base 平局方向 mode==1）。**`0x380FB0` 里 [sp+0x180] 只被 0x381044/0x3818C4 原样转给 0x380560，另无用途**（逐指令核过）。 | ◆ |
| A2 后 4 条 record 的 code | 每 `(pass,zone)` 的 `0x37F4E0` 变 mode=2 → `0x37F4F8/508` 不早退 → 读 `W02[1].bit6`（live=0）→ 读 `[list+0x7a1]` → **flag=1 时进 0x37F420** → `|桶−30|` 最小 → 桶 30 → score 30 → `s16≈−15` → `|s16|<50`（thr=50·(block+0+1)，main recval0=0）→ **code0（0x380E64）**；若 found=0 → 面积门 code0/code1 仍可能。**4 条理应都变 main/0**（前提：pick 成功 + bucket30 存在）。 | ◇ |
| A2 后还选谁 | **选谁都不怕**：两 zone 的 t 都变小且接近 → `|t0−t1|<260` 进「近支」`t0≥t1 ? zone0 : zone1`（相等/相差不多 → 多半 zone0）→ **s16 小**。若 b0≠b1 则仍 `b0<b1?zone0:zone1`，同样是小的那个。**「最终选择规则仍是 zone1」的担心不必有：即使仍 zone1，它 mode2 后 s16 也小**。 | ◇ |
| A2 的失败面 | ① `list+0x7a1=0`（live ○，倾 1）→ 默认支落 max-sum（桶和大）→ 又变回大桶 → 必须 A1 兜底；② `0x37F5FC–0x37F7BC` 的「新候选扫描」若命中 → `x28=x26`（最后一条 = 最大桶）把 0x37F420 的结果改坏 → 需读 `*param5`/计数 0x37F7BC；③ `0x380170` 在桶 30 里挑不出 record → 返回 NULL → code5（s16scale2 的 88.8% code5 就是「去饱和→顶桶换人→pick NULL」的先例）；④ list 里没有桶 30 → argmin 会取最近的桶（不保证 |s16|<50）。 | ◇/○ |
| A1 单独 | **zone1 mode0 在 0x37F500–0x37F510 已 return**（mode0→0x37F5C4），到不了 0x37F524 → **A1 对 zone1 完全无效**。zone0 mode2 本就默认支：bit6=0 → 进 0x37F420 与否只看 `[list+0x7a1]`；flag=1 则 A1 无增量；flag=0 时 A1 才管用。**⇒ A1 单打无用，必须 A2 打头**。 | ◆ |

**「A1 对 zone0 已经生效了吗？」** —— 若 `[list+0x7a1]=1`，是（zone0 的默认支本来就走 0x37F420）；若 =0，不然（原路走 max-sum，要 A1 才改）。**live 未采 → ○**。若 zone0 已走 0x37F420 且 code0（小 s16），那么它「输了」纯属 §3 的 tie-break；这正是「次选」补丁 `0x382984` 的前提（§6）。

---

## 6. 补丁建议（为了让最终 S+78=code0/1 且 s16 小）

**首选（打根因，不依赖 zone0 当时的 code）**：

| # | file | 原字节 → 新字节 | 作用 | 备注 |
|---|---|---|---|---|
| **A2** | `0x380898` | `e0eb68b9` → `40008052` | `ldr w0,[sp,#0x28e8]` → `mov w0,#2`：**所有 4 个 (pass,zone) 调 0x37F4E0 都按 mode=2** | 单变量；只改 0x37F4E0 的 mode；0x380954 第二次读原 mode 仅影响 0x380170 的 base 平局方向（mode==1 才反），**不影响桶 30**，可不改 |
| **A1**（配） | `0x37F524` | `e0053037` → `2f000014` | `tbnz w0,#6,0x37f5e0` → `b 0x37f5e0`：默认支**无条件**进 0x37F420 | 只在 `[list+0x7a1]=0`（○，倾 1）才必需；对 mode0 的 zone1 无效，但 A2 后 zone1 已是 mode2，故一起上最稳 |

- **不要**先动 `0x37F47C`（中心 30→31，s16 0..15 仍可能 >AC）、`0x380768`（bit2 half-bucket，三处联动）、`0x37AB44`（/10，已证会把 score 去饱和→pick NULL→main 掉到 6%）。`0x380954` 不必改。
- 预期：4 条 record code→0、`s16≈−15`、`out+0x80=0`→`S+78=0`（strong main）、`S+30≈−15`、`S+34≈−13`；F2 三闸（`|S30|≤20 ∧ |B0−D0|≤208 ∧ |S34|≥|S3C|`）第 1 拍可能卡 S3C，棘轮后第 2 拍起过 → `S+4C++`→5→`s98=5`。
- 判失败：若 out+0x80 仍 >1 → 读 `[list+0x7a1]`/`0x37F7BC`/`0x380D44`/`0x381904` 分清「flag=0 / 新候选覆盖 / pick NULL / 无桶30」。

**次选（1 条指令，仅在 live 证明 zone0 的 record 本身是 main 时）**：

| # | file | 原 → 新 | 作用 |
|---|---|---|---|
| **Z0** | `0x382984` | `ff00086b`（`cmp w7,w8`）→ `0dffff17`（`b 0x3825b8`） | both-main 远支里**强制选 zone0**（其趟 b0）→ 立刻拿到 zone0 的 bucket30/s16≈−15（若 zone0 code 是 0） |
| 备选 | `0x382988` | `83e1ff54`（`b.lo 0x3825b8`）→ `0cffff17`（`b 0x3825b8`） | 同上；只把条件跳变无条件 |

- 适用条件：live 读到 **`c0≤1`（zone0 是 main）且其 s16≈−15**；否则（zone0 code=5）无效，还是要 A2。
- 它不动 mode；A2 也没改的话 zone1 仍大 s16，但不会再被选中。风险：`|t0−t1|<260` 的近支仍按 `t0≥t1`（若近支发生且 t0<t1 仍 zone1）；A2 后近支通常 `t0≈t1` → `t0≥t1` → zone0，二者方向一致。

---

## 7. 判据：读什么、期望什么

### 7.1 必读（同一 Y1，main 拍）

**A. 4 条 out record（关键；栈上，探针挂在 `0x388400` 刚返回处，`out=sp+0xA8`；或 `0x3825D0` 处 `x28=out`）**：

| 逻辑 | 偏移（相对 out） | 含义 |
|---|---|---|
| `c00` / `c01` / `c10` / `c11` | `+4` / `+0x20` / `+0x3C` / `+0x58` | 4 条 code（pass0z0/pass0z1/pass1z0/pass1z1） |
| `w00` / `w01` / `w10` / `w11` | `+8` / `+0x24` / `+0x40` / `+0x5C` | 候选 word（`idx=>>16`, `row=(>>8)&0xff`, `col=&0xff`） |
| `t00` / `t01` / `t10` / `t11` | `+0xC` / `+0x28` / `+0x44` / `+0x60` | target（s74）；未选中/失败=0xFF800000 |
| `u32×4` | `+0x10` / `+0x2C` / `+0x48` / `+0x64` | block+0x1254 word（非必须） |
| 公共 | `+0x74`(H)、`+0x76`、`+0x7C`(=S+BC)、`+0x7E`(b0)、`+0x7F`(b1)、**`+0x80`(终码)**、`+0x84`、**`+0x85`(pass)**、**`+0x86`(zone)** | |

**B. s16（不直接存于 out）**：`arg10 = desc[0xC]`（pass0）/`desc[0x10]`（pass1）；`idx=word>>16`；
`s16 = (int16) *(R+0x6290 + 2*(0xC36*arg10 + idx))`（= 0x380D20 的 `ldrsh [..+0xC0]` 公式，R=[S+0xC0]）；**若 main，`S+30`(=0x4_15C89408)=选中 record 的 s16**（本报告沿用 s16scale 已证的 S+30=s16）。
**C. 其它同拍**：`S+78`、`S+70/74`、`S+7C`(0x3_15C89454，=zone)、`S+80`、`S+7C`；`D+0x56/0x58`、`D+0x36e/0x36f`、`S+0x88`；`[list+0x7a0]`/`[list+0x7a1]`（0x3808A0 前 x1=list）；`ctx+0x818[1]` bit6；`S+30/34/3C/40/49/4C/24`；`state`、`s98`。
**D. 计数**：`0x37F7BC`（新候选覆盖）、`0x37F5E0`（进 0x37F420）、`0x380D44`（code2）、`0x381904`（code5）、`0x380E64`（abs 门 code0）、`0x3828C4`（c0≤1<c1）、`0x382908`（近支 zone0）、`0x382984`（远支）、`0x382758`（zone1）、`0x382788`（zone0）。

### 7.2 判读树

| 观察 | 结论 / 下一步 |
|---|---|
| `out+0x86=1`、`out+0x85` 0/1、`c0≤1,c1≤1`、`|t0−t1|≥5·BC`、`b0≥b1` | **§3 规则被 live 证实**；zone1 是 tie-break 默认选出来的，不是「code 最好」 |
| `out+0x86=1` 且 **c0=0、c1=1**、`b0≥b1` | **s78=1 也能是 zone1（c1=1）赢过 zone0 的 c0=0** → 直接反驳「取最好 code」 |
| `out+0x86=1` 且 `c0>1`（如 5） | 走的是「低 code」支（c1≤1<c0）→ zone0 并不是 main；A2（或 Z0 无效） |
| `out+0x86=0`、`out+0x85=b0`、`out+0x80=c0` | 命中的是（a）c0≤1<c1 或（b）近支 `t0≥t1` 或（c）远支 `b0<b1` → 看 c/t/b 区分 |
| `out+0x7E=0, out+0x7F=1`（b0<b1）| 远支下应选 **zone0**；若仍 zone1 → 你的规则理解/采样点不对（重查 §2 的 b）|
| `[list+0x7a1]=1` | A2 后 0x37F4E0 默认支会进 0x37F420 → **A2 单独够**；若=0 → 默认支落 max-sum → 要 **A1** |
| `[list+0x7a1]=0` 且 `bit6=0` | 当前 zone0(mode2) 走的也不是 0x37F420 → 之前「zone0 是 bucket30」只是假设，必须先补 A1（或 live 读 list 桶号）；A1 单打仍不能救 zone1 |
| A2 后 `out+0x80=0`、4 条 c=0、`s16` 全 ≈−15 | 成功；看 `S+30/S+34/S+3C/S+4C/s98/state` 是否走 F2→S+4C=5→s98=5 |
| A2 后仍 `out+0x80≥2` 且 `0x381904` 涨 | **pick NULL（code5）**：桶30 的桶内 tier/距离选不到（不是选择器的问题）→ 读 `tier`/`0x380D44`/`0x380170` 返回 |
| A2 后 `out+0x80` 有 main 但 `s16` 仍大 | 没进 0x37F420（`[list+0x7a1]=0`/`0x37F7BC` 新候选命中/无桶30 → argmin 落到别的桶）→ 读 list 首/末桶号与 0x37F7BC |
| Z0 补丁后 `out+0x86=0`、`out+0x80=c0`、`s16` 小 | 次选成立（zone0 的 bucket30 是真货） |
| Z0 补丁后 `out+0x80` 没变/`out+0x86` 仍 1 | 你以为的「both-main 远支」没走到（看 c0/c1/t 差/b0/b1），或走了 `c0>1` 支 |

---

## 8. 边界（○）与对旧文的修正

- **○ 未采**：v6open/s16scale2/w28/rt 的 4 条 record code/word/target、`out+0x7E/7F/85/86/84`、`out+0x74/7C/78`；`[list+0x7a1]`；`0x37F7BC`/`*param5`；`D+0x36e/0x36f` 同拍；`0x93A9C0()` 的 live 值（shape 分派与 D+0x36f 路会用到）；`W02[1]` bit4（shape2 预门）；`P_obj[0xB0]` vs `P_obj[0x191C]`；`W+0x5C20`/`q`。
- **○ `D+0x58` 对 s16scale2 未知**：v6open 是 1（2192/2200），cg60e/drop30 是 1，今天 01:xx 是 2，postgate 是 4。**若 s16scale2 是 2/4，进场多走 0x3827A0 / 0x382490 的预门，但 both-main 最终并入 `0x3828BC` 同一棵树**（§3）→ 结论不变。
- **◆ 修正题面**：`out+0x85` 不是「zone 号」而是**选中趟（=out+0x7E[zone]）**；`out+0x86` 才是 zone。`0x3884F0` 用 `0x38·out85 + 0x1C·out86`。
- **○ 修正 `af_random_60p.md` §1.2.1 的「out+0x7E=out+0x7F=1 → 所以是 face1 zone0」**：out+0x7E/7F 是「该 zone 选 pass 的位」（over/under），**不是 face（pass）选择**；0x3884F0 的 pass 来自 **out+0x85**（=out+0x7E[zone]），zone 来自 **out+0x86**。postgate 的 out7e=out7f=1 与 out85=1/out86=0 正说明：位=1 → 该 zone 选 pass1；zone 是独立的 out86。（同一份报告里 §1.2.1 这句的结论「选到 out+0x40→pass0 zone0」应改为「选到 pass1 zone0 = out+0x38」；它的 `S+0x70` 取值来源也要相应改成 out+0x38+8。）
- **○ 新候选扫描（0x37F5FC–0x37F7BC）**：是 A1/A2 生效后的**最大旁路**（命中→ `x28=x26`=最后一条=最大桶）；live 未知，下一枪必须计 `0x37F7BC` 或读 `*param5`。
- **○ shape=2 预门（0x3827C4–0x382A9C）** 未逐步全解（与 `0x15C88FC0` 迟滞计数、`S+0xE0` 有关）；但已确认 both-main 时并入 0x3828BC 树。
- **○ `out+0x76/0x77` 物理语义**未命名（已知 60p out+0x76=0；`out+0x77`=w1=0；`out+0x84`=w1 也是 0）；`0x382314`（shape 10/12/13 → w2=5）与 `0x382490` 的其它分支只略读。
- **○ shape∉{1,2,4} 的瞬态**（v6open 的 5×5/7×3 样本）未纳入结论；不影响 60p 主窗。
- **无其他文件改动**；未连相机；未执行任何 patch（A1/A2/Z0 都只是静态编码校验）。

---

## 9. 复算 / 地址清单（可复跑）

```
# 只读 work/compress_pr_app.bin（capstone 5.0.7）
# 选择树（0x381D90 尾部）:
#   0x382230-0x382258  out+0x74 = (1+u32[P+0x186C*arg11+0xB0])*u16[P+0x8E]*u16[S+BC]
#   0x38225c-0x3822bc  每 zone pass 位（正常支，c0>1: b=(c0>=c1)）
#   0x3826e0-0x38273c  每 zone pass 位（c0<=1 支；0x3826e0/0x382700/0x382704/0x38270c/0x382718/0x382728/0x38291c）
#   0x3822c8-0x3822f8  dispatch：D+0x56 / D+0x36f / 0x93A9C0 / D+0x58
#   0x382314(w2=5) 0x382490(其它) 0x382590(shape1) 0x3827a0(shape2)
#   0x3824d8-0x3824f0  E: out+0=w2, out+0x76=w20, out+0x77=w1
#   0x382504-0x382544  载 c0=[x6+4] c1=[x5+0x20]; 0x382740-0x382758 c0>1 支
#   0x3828bc-0x382910  c0<=1 支 (0x3828cc w13=out+0x7c; 0x3828d0 w15=5*w13; 0x3828e4 cmp; 0x3828e8 ccmp)
#   0x382984-0x38298c  远支 b0<b1 -> zone0 : zone1
#   0x382788/0x382758  zone0/zone1 epilogue 入口
#   0x3825b8-0x3825d0  out+86/85/84/80 终写
# 0x388310: 0x3883fc bl 0x381d90 ; 0x388400 ldr [sp+0x128] ; 0x388404 cmp#1 b.ls 0x3884f0 ; 0x388468/0x470 S+78
# 0x3884F0: 0x3884f0 ldrb [sp,0x12e](zone) ; 0x3884f8 ldrb [sp,0x12d](pass) ; 0x3884fc/500 0x38*pass ; 0x388504/508 +0x1c*zone
#           0x388524/528 ldr out+8/out+0xC ; 0x38852c S+7C=zone ; 0x388538 S+70/74 ; 0x388540 S+80=desc[3+pass]
# 0x3825c0/c4/c8/cc/d0 : out+86/out+85/out+84/out+80 ; 0x3825b8 x0=zone ; 0x3825c4 out[0x7e+zone]
# 0x380898 A2 站点 ; 0x380954 第二次读 mode ; 0x37f524 A1 站点 ; 0x37f528 [list+0x7a1]; 0x37f5e0 -> 0x37f420
# 0x382984/0x382988 Z0 站点
# 数据复算:
#   v6open main=349 (s78 0:314,1:35); s16≈440 候选 429 → Δ中位 2288；S+70 组见上
#   s16scale2 main=30 (s78 0:23,1:7); Δ=120..853 (mean 565.87); Δ≥252: 27/30; s16 S30={72,111,121,126,140,164}
#   postgate: p4_out4=5,p4_out7e=1,p4_out7f=1,p4_out85=1,p4_out86=0,p4_out84=0,p4_out74=2340(=45*52),p4_out7c=52
#   after_af: 同 7e/7f/85/86，out74=2295(=45*51)
# 编码校验: 0x380898 e0eb68b9 -> 40008052 (mov w0,#2) ; 0x37f524 e0053037 -> 2f000014 (b 0x37f5e0)
#           0x382984 ff00086b -> 0dffff17 (b 0x3825b8) ; 0x382988 83e1ff54 -> 0cffff17 (b 0x3825b8)
```

**一句话交付**：4 条 out record 的「合并」不是 0x3884F0/0x388470/0x388310 做的，而是 0x381D90 的 `0x3822C0–0x3825B8` 选择树 → `0x3825D0` 写 out+0x80（选中 code）、`out+0x85`=选中趟（=out+0x7E[zone]）、`out+0x86`=选中 zone；规则不是「取最好 code」——每 zone 先按 out+0x7E/7F 选趟（低 code 胜、平局→pass1；两趟都 main 时改按 word/target/D0 启发式），zone 间 **c0>1 才比 code**，**两 zone 都 main（≤1）时只按 `|t0−t1|<5·BC ∧ b0==b1 → target 大者胜 / 否则 b0<b1→zone0 : zone1`**，默认落到 zone1；60p 里 zone1(mode0→最大桶→s16=440) 正是这样被「默认」选中的，不是它 code 更好。A2 强制 mode=2 后 4 条都走桶30→s16≈−15→code0，选谁都小，这是首选；`out+0x85`（趟）与 `out+0x86`（zone）的 live 读数 + 4 条 record 的 code/word/target 是唯一能把 zone0 code 定案的判据。
