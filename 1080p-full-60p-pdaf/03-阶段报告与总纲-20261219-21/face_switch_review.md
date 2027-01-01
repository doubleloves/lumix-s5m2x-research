# round11 · u254 — face 选择复核：`arg10` 是「每趟 pass 的 desc 字段」，不是轮级 face；「上轮 face0」读法不成立

> 2026-12-17 00:3x–00:5x｜**全程离线**：未连相机、未跑 stage/apply、未写 NAND/EEPROM/F 区。
> **只写本文件** `work/round11/face_switch_review.md`；未改任何其它文档/JSON/探针。
> 输入：`work/round11/s16_read_60p_rec.json`（00:12，v95s16）、`g3thr100_read_60p_rec.json`（23:33，v95nx）、`s16_measure.md`(u245)、`post_s16_chain.md`(u252)、`a4_anchors.md`(u221)、`main_s74_analyze.md`(u241)、`g3thr_review.md`(u243)、`gate_block_deep.md`(u231)、`invalid_s16_deep.md`(u232)、`compare30p_accept_v2.md`；`work/s9port/probe/v95nx/{build_v95nx.py,read_v95nx.py}`；`work/s9port/probe/v95s16/{build_v95s16.py,README_v95s16.md}`。
> 代码：`work/compress_pr_app.bin`（V2.7，sha256 前 16 `75a4946f2b762f0b`），capstone 直读（本轮重新反汇编 `0x381d90–0x382c40` / `0x380560–0x381a00` / `0x379ae0–0x37ac60` / `0x37c400–0x37ca28` / `0x37df60–0x37e0b0`）。
> 地址口径：**file** = 镜像文件偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、`P_cur=0x1_0FDF8998`、`R=P_obj=P_cur−0x61D0=0x1_0FDF27C8`（本轮 JSON：`0x10FDDC570`）、`block0=R+0x6280`、`block1=block0+0x186C`。
> 证据级：**◆ 证实**（逐指令/逐字节/JSON 直读或纯算术）｜**◇ 推断**（控制流＋读数自洽）｜**○ 待证**（缺 live 值）。
> **本文 `arg10` 一律指 0x380FB0 的 arg10**（u245 口径，`0x381140 ldr w3,[sp,#0x170]` → `0x381160` 的 `x3`）；**不是** 0x380560 的 arg10（那个是 OR partner，见 §1.4）。

---

## 0. 一页纸（先看这 18 条）

### 最重要的 4 个更正（都来自逐指令复核）

1. **◆ `arg10` 是「每趟 pass 各一个」的 desc 字段，不是轮级常量。** 0x381D90 的 pass 循环（`w20=0,1`）每趟都从 `[sp+0xb0]` 读 `desc10[S+A4][+0xC]`（pass0）/ `desc10[S+A4][+0x10]`（pass1），写 `[sp+0xf0]` → `[sp+0x10]` → 0x380FB0 的 **arg10**（`0x380fdc ldr w2,[sp,#0x170]`）→ `0x381140 ldr w3,[sp,#0x170]` → `0x381160 bl 0x37df60` 的 x3。**同一拍里 pass0 和 pass1 的 arg10 本来就不同**（desc0 下 0→1）。
2. **◆ 每个 `0x381D90` 调用里两趟都必跑**（D56>0）。`0x381ec0 cbz w2` → `0x3821c4`：`[sp+0xb0]+=4`；`0x3821d0 cbnz x20,#0x382230`；x20=0 时 `0x3821d8 mov x20,#1; 0x3821dc b 0x381eb0` 回到 pass 头；第二趟后 x20=1 → 退出到 `0x382230`。GATE n=3028 = **2 趟 × 2 zone × 757 Y1** 与此精确吻合（u231/u223：D56=2）。
3. **◆ v95nx 的 GATE 桩 `gate_a10h`/`gate_a11h` 不是 arg10/arg11**。它在 `0x382148` 读 `[sp+0xd0]`（desc 行指针）的 `[+0xC]` 与 `[+0x10]`（`build_v95nx.py:307–345 ASM['GATE']` 逐句）。两趟共用同一个 desc 行 → 这个直方图对 pass0/pass1 是**同一张**。⇒ **`a10h[0]=3028` 只证 `desc[+0xC]=0`（=S+A4=0），不能证「上轮 arg10=0 → face0」**。上轮每个被调用的 arg10 分布 = **未测（○）**。
4. **◆ 本轮 `face_hist=[0,953]`（v95s16，0x381160 入口读 x3）才是真 arg10**。它说 953 个「被接受、走到 0x37DF60 的候选」全是 face1。在 A4=0（desc0）下这只能是 **pass1**（pass0 没被接受）；若 A4=1 则相反（pass0=face1）。⇒ **「两轮 face 换了」的首选解释不是 `S+A4` 或 desc 行变了，而是「被接受的那一趟是 pass1」**（或者 s16 轮 A4 确实=1，未证）。

### 逐题短答

5. **Q1 — face 怎么选**：`arg10` = 当前 pass 的 desc 字段（`desc[A4][+0xC]` pass0 / `desc[A4][+0x10]` pass1）。desc10 逐行（本轮 `struct.unpack` 直读 file `0x1500CF8`）：row0 `(0,0,2,0,1)`、row1 `(1,4,2,1,0)`、row2..9 `(i,i−1,2,0,1)` ⇒ **只有 row1 把两块对调**（desc0: 0→1；desc1: 1→0；A4≥2: 0→1）。A4 由 `S+A4=(P_cur+0xB0≠0)` 每拍重算（u221，`0x389438–45c`），`P_cur+0xB0=recval0=desc10[S+A0][+4] ∈{0,4}`（`0x37BD40` → `0x37DC50` → `0x38945c`）→ **A4 是状态量、逐拍可变**（实测：g3thr 0/3028 全 0；pd4 GATE 24 desc0 / 16 desc1；pd2 全 0）。**不是随机/交替，是由「上一拍帧类型 + S+A0 + 快照 promote」决定的可复算量；但只看配置预测不了**（含跨拍/跨 boot 状态）。
6. **Q1 — 两轮 face 0→1 的直接原因**：**(a)** g3thr 轮 A4=0 全程（sa4h[0]=3028，◆），所以 pass0=face0、pass1=face1；**(b)** s16 轮 A4 未测（○）；**(c)** 两轮 `arg10=1` 的命中分别来自「哪一趟被接受」——s16 轮 953/953 来自 face1 那一趟。**没有证据表明 S+A4 从 0 变成 1**（s16 轮无 sa4 站）；也没有证据表明 g3thr 轮所有 arg10 都是 0（a10h 是误读）。
7. **Q2 — per-face s16 表会不会一个全 0**：**不会"结构性只写一个 face"**。stage B 有 face 循环：`0x37a1fc mov x20,x22`（x22=0）→ `0x37a258 cbz x20,0x37a3e8` → `0x37a3e8 mov x20,#1` 再跑一遍；每趟 `[sp+0xd8] += 0x186c`（`0x37a24c–0x37a254`）；**每个 face 由自己的 flag 使能**（`[sp+0xd0]` 先指 DTO+0xADE0=flag0、`0x37a244 add x0,x0,#8` 后指 flag1；`0x37a3f8 cbz w22` 跳过 flag==0 的块）。写点 0x37AB80 同一个、地址显式带 `face*0xC36`（`0x37a4dc mul x1,x0,x1`，x1=0xC36 → `[sp+0x88]`；`0x37ab70 ldr x3,[sp,#0x88]`）。**invalid 写 0x7FFF（0x37A7EC）不是 0**；只有「从没写过」才是旧值/初值 0。上轮 per-face 计数两 face 都活着（见 §2.2），不支持 face0 全 0。
8. **Q3 — 上轮 s16≈0 的其它解释**：**(i) 0x7FFF 被排除**：若 s16=0x7FFF，base 写 `0xFF800000`（`0x37c73c mov w9,#-0x800000`；`0x37ca04 ldrsh w17,[x3,#0xc0]; cmp w17,w16(0x7fff); b.ne; 0x37ca18 str w9`），0x37DF60 range 检查 (`0x37df7c–8c`) 失败 → `0x37dfd4 mov w0,w4; ret` → **S74 会是 0xFF800000 而不是 10553** ⇒ 上轮 s16 是**合法的 0/±1 量级的小值**。**(ii) 候选格不同（row/idx 未读）**：本轮本身 row13=951 / row7=2，且 2 个样本落 128–255 桶；`S+0x12=0x0914`（上一 non-hold main 候选 col20/row9）≠ 本轮候选 row13/col12 ⇒ **候选格在轮内也会变**。**(iii) face0/face1 是两张表**（不同格）。**(iv) 合法零**（u−S1 真零，不是 invalid）。**(v) 状态差**：上轮 s98=5（3→5 自锁）vs 本轮 s98=0/4C=0（reset churn）—— 可能影响选格/选趟（○）。
9. **Q4 — face1 的 s16 是不是无效 PD / 错收**：**不是**。block0/block1 是 8-wide 源的两个 4-phase 半块（u231），gate 与 stage B 都对称处理；g3thr 修正后 **face1 的 `nb7c` 37,311 > face0 33,103**（15.22% vs 12.91% of nelem）→ face1 不比 face0 差。s16=1174 的读地址与 face 一致：`R+0x6290+2*(1·0xC36+545)=R+0x7F3E`（= block1+0x10+0x442）；`n_s16_7fff=0` → 953 个采样全是**有效（非 invalid）**。**不是「错收另一 face 的值」**，u16 有效性成立。
10. **「无对焦动作」**：不是 face1/s16 有效性问题。s16 轮快照 `s98=0,s4c=0,s30=0,s4=0xFF800000,sb0=sd0=10553` → reset/re-arm 态（u252）；主断点仍在 `w20/w21/S98` 状态层（CALL 未到）。s16=1174 是「有值、但没走到驱动」。
11. **下一枪（§6）**：要把「A4 / 哪一趟被接受」钉死，**必须改 GATE 桩读真 arg10**：在 `0x382148` 读 `[sp,#0x10]`（=本趟 arg10，调用后仍在栈上）与 `[sp,#0x18]`（=desc[+0xC]），而不是读 desc 的 `[+0xC]/[+0x10]`；再加 `S+A4` 直方图（`0x388338` 处）。v95s16 的 face_hist 可并到同包。v95drv 的 `w20sa4` 只是 last，不够。
12. **0x48 可直接补的两格（零新 cave）**：`R+0x66D2`（face0 idx545）与 `R+0x7F3E`（face1 idx545）各 2 B（`s16[h]`，h=0/1）；`R+0x65F4`/`R+0x7E60` 是 idx434 的旧例。看 face0 同 idx 是不是 ≈0（区分「face0 表全 0」vs「两 face 都有数」）。另：读 `PD_CTX` 的 `flag0/flag1`（`+0xADE8/+0xADF0`）、`recval0/1`（`+0xADEC/+0xADF4`）判两 face 有没有被 stage B 覆盖。

### 读数备查（◆ JSON 直读）

13. **g3thr 轮（v95nx）**：`Y1=757`、`s78h=[0,757,…]`（main 全 code1）、`s98h=[0,0,0,5,0,752,0,0]`（3:5 / 5:752）、`GATE n=3028=4×757`、`sa4h[0]=3028`（A4=0）、`a10h[0]=3028`、`a11h[1]=3028`、`S74=10553=B0`、`D0=10554`。
14. **g3thr 轮 per-face（u243 修正口径，◆）**：nelem f0 256,500 / f1 245,100；**nb7c f0 33,103 / f1 37,311**；patb 34,745 / 24,061；v6e 73,820 / 93,110；w27p 132,995 / 142,305；g3p 132,988 / 142,085；vap 119,777 / 128,577；vcp 108,565 / 117,171；dfail 34,922 / 49,675。
15. **s16 轮（v95s16）**：`n_s16=953`；`face_hist=[0,953]`；`row_hist`: row13=951、row7=2；`hist_abs[11]=951`（1024–2047）、`[8]=2`（128–255）；`n_s16_zero=0,neg=0,7fff=0`；`last_s16=1174`；`last_idx=545`（col12,row13,`last_word=0x02210d0c`）；`last_face=1`、`mode=2`、`inrange=953/953`、`n_early=0`；`T=10553`（三锚全 10553）；`K=347341`、`PA8=180`、`base=16775`。**v95s16 无 Y1 站 → 953 是否 = Y1 未证（○）**。
16. 复算：`10553 + ((347341*1174+0x8000)>>16) = 10553+6222 = 16775` ✓（`last_base`）；`w2=(180*1174<<16)//100000=138490`；`13*41+12=545` ✓。
17. **两轮对照**：s16 未读（g3thr）vs 1174；per-call face 未测（g3thr）vs 全 face1；A4 全 0（g3thr）vs 未测；s98 5 主导 vs 快照 0；4C≥5 vs 0；T 未读 vs 10553；row 未读 vs 13。
18. **不投**（摘要，§7）：不投「改 desc/S+A4/S+A0/recval 让 face0」「跳过 face1」「按 face 判无效」「改 stage-B 只写一块」「改 T/K/0x37DF60 阈值」；不拿 `gate_a10h` 当 arg10；未直读 A4 前不许把「face 换脸」当已证根因。

---

## 1. Q1 — face 选择链：逐指令

### 1.1 `desc10`（file `0x1500CF8`，10×0x14）逐行直读（◆）

| row `S+A4` | +0 | +4 | +8 | **+0xC** (pass0→arg10) | **+0x10** (pass1→arg10) |
|---:|---:|---:|---:|---:|---:|
| 0 | 0 | 0 | 2 | **0** | **1** |
| 1 | 1 | 4 | 2 | **1** | **0** |
| 2 | 2 | 1 | 2 | 0 | 1 |
| 3 | 3 | 2 | 2 | 0 | 1 |
| 4 | 4 | 3 | 2 | 0 | 1 |
| 5 | 5 | 4 | 2 | 0 | 1 |
| 6 | 6 | 5 | 2 | 0 | 1 |
| 7 | 7 | 6 | 2 | 0 | 1 |
| 8 | 8 | 7 | 2 | 0 | 1 |
| 9 | 9 | 8 | 2 | 0 | 1 |

（本轮 `.venv-mac/bin/python struct.unpack_from('<5I')` 直读；与 u221 表一致。**只有 row1（A4=1）把 `+0xC/+0x10` 对调**。）

### 1.2 从 desc 字段到 0x380FB0 的 arg10（◆）

`0x381D90` 的帧 `sub sp,#0x120`：

```
0x381e64  ldr w0,[x24,#0xc]          ; 0x000f40b9   desc[+0xC]（固定值）
0x381e68  str w0,[sp,#0xdc]          ; 0xe0df00b9
0x381e9c  add x1,x24,#0xc            ; 0x01330091   [sp+0xb0] = desc+0xC（pass 字段指针）
0x381ea0  mov x20,#0                 ; pass=0
0x381ea4  str x1,[sp,#0xb0]
0x381eb0  sxtw x1,w20
0x381eb4  ldr x3,[sp,#0xb0]          ; 0xe35b40f9
0x381eb8  ldr w3,[x3]                ; 0x630040b9   ← 本趟字段：desc[+0xC]（p0）/ desc[+0x10]（p1）
0x381ebc  str w3,[sp,#0xf0]          ; 0xe3f300b9
...
0x382104  ldr w0,[sp,#0xdc]          ; 0xe0df40b9   desc[+0xC]（固定；给 arg11 / OR partner）
0x38210c  str w0,[sp,#0x18]          ; 0xe01b00b9   → 0x380FB0 的 arg11
0x382124  ldr w0,[sp,#0xf0]          ; 0xe0f340b9   ← 本趟字段
0x382128  str w0,[sp,#0x10]          ; 0xe01300b9   → 0x380FB0 的 arg10
0x382144  bl 0x380fb0
```

0x380FB0（帧 `sub sp,#0x160`）：
```
0x380fdc  ldr w2,[sp,#0x170]         ; 0xe27341b9   = arg10（0x160+0x10）
0x380fe8  mov x0,#0x186c             ; 0x800d83d2
0x380fec  madd x0,x2,x0,x8           ; 0x4020009b   block_f = x8 + 0x186c*arg10 ... +0x6280(0x380ff0)
0x381044  ldr w0,[sp,#0x180]         ; arg12
0x38104c  ldr w0,[sp,#0x178]         ; arg11 → 0x380560 arg10（partner）
0x381054  ldr w0,[sp,#0x170]         ; arg10 → 0x380560 arg9（face）
0x381140  ldr w3,[sp,#0x170]         ; 0xe37341b9   ← arg10 原样进 x3
0x381160  bl 0x37df60                ; 0x80f3ff97   x0=P_obj, x1=candidate, x2=&S+A8, x3=arg10=face
```
（与 u245 §3.1「x3=arg10=face」一致；本轮补的是**arg10 本身随 pass 变**。）

### 1.3 pass 循环：两趟都跑（◆）

```
0x381ec0  cbz w2,#0x3821c4            ; w2=[x26+0x56]=D56（zone 数；=0 则整段跳过）
...（zones 循环 w26 = 0..D56-1，每 zone 一次 0x382144 bl 0x380fb0、0x382148 GATE）...
0x3821a4  add w8,w26,#1
0x3821ac  ldrb w0,[x20,#0x56]; cmp w0,w26; b.hi 0x381f00   ; 下一 zone
0x3821c4  ldr x1,[sp,#0xb0]           ; 0xe15b40f9
0x3821c8  add x1,x1,#4                ; 0x21100091   ← pass 字段 +4：+0xC → +0x10
0x3821cc  str x1,[sp,#0xb0]
0x3821d0  cbnz x20,#0x382230           ; 0x140300b5   x20=1（第 2 趟完）→ 退出
0x3821d4  mov w2,w0
0x3821d8  mov x20,#1                  ; 0x340080d2   pass=1
0x3821dc  b 0x381eb0                  ; 0x35ffff17   ← 回到 pass 头
```

⇒ 每次 0x381D90：**pass0（`desc[+0xC]`，arg11=desc[+0xC]）→ pass1（`desc[+0x10]`，arg11=desc[+0xC]）**；每个 pass 里跑 D56 个 zone。
GATE 计数 `4×Y1` = 2 pass × 2 zone（D56=2）与 `0x382148` 每次 `bl` 后命中一次吻合（u231/u223/u243 的 GATE=4×Y1 已多轮观测）。

### 1.4 「partner」是什么（arg11；u199 的 OR）

0x380FB0 把 arg11(=desc[+0xC]=**固定的主块号**) 传成 0x380560 的 arg10（`[sp+0x28e0]`），把 arg10(本趟 face) 传成 0x380560 的 arg9（`[sp+0x28d8]`）：

```
0x38058c  ldr w0,[sp,#0x28d8]         ; 0xe0db68b9   = arg9 = face
0x3808b8  ldr w8,[sp,#0x28e0]         ; 0xe8e368b9   = arg10 = partner(desc[+0xC])
0x3808d4  ldr w0,[sp,#0x28d8]
0x3808d8  ldr w1,[sp,#0x28e0]
0x3808dc  cmp w0,w1                   ; 0x1f00016b
0x3808e0  csel x27,x8,xzr,ne          ; 0x1b119f9a   partner 指针只在 face≠partner 时非 0
```

- **desc0（A4=0）**：pass0 face0=partner0 → **无 partner**（只 block0）；pass1 face1≠partner0 → **有 partner block0**（u199：趟1 = block1 | block0）。
- **desc1（A4=1）**：pass0 face1=partner1 → 无 partner；pass1 face0≠partner1 → **block0 | block1**。
- 也就是说：**两趟里只有 pass1 带 OR，且 partner 永远是 desc[+0xC] 那个块**。OR 是否真把 partner 的位并进 popcount/score（u199 说「OR 两块」）本轮未逐指令复核到读点（○，引 u199）；但「partner 指针只给 pass1」这一层是 ◆。

### 1.5 为什么 `gate_a10h` 不能当 arg10（◆）

`build_v95nx.py` `ASM['GATE']`（307–345 行）在 `0x382148`（`ldr x0,[sp,#0xd0]`，即 desc 行指针）之后：

```
ldr w10,[x0]      → gate_sa4h  (desc[0]=S+A4 行号)
ldr w10,[x0,#0xc] → gate_a10h  (desc[+0xC])
ldr w10,[x0,#0x10]→ gate_a11h  (desc[+0x10])
```

- **a10h/a11h 与「本趟 arg10/arg11」无关**：它是同一 desc 行的固定字段，pass0、pass1 两次 GATE 读到一模一样的值（desc0: 0、1）。
- 实测 g3thr：`a10h[0]=3028`、`a11h[1]=3028` ⇔ 3028 个 GATE 全是 desc0（A4=0）——**这只能说明 A4=0**。
- 因此 **u243/u252 的「sa4h[0]=3028 → arg10=0 → face0」这一步不成立**；u231 §4.1 的「arg10=arg11=desc[+0xC]」只对 **pass0** 成立。
- 真要测「本轮每趟的 arg10」：**在 0x382148 桩里读 `[sp,#0x10]`**（0x382128 写入，`bl 0x380fb0` 之后该栈槽未被改）→ 就是该趟 arg10；`[sp,#0x18]` 就是 arg11（=desc[+0xC]）。**这是下一枪的零风险修法**（§6）。

### 1.6 「A4 / recval0 0↔4 轮换」机制（u221 结论，引用；不重证）

- `S+A4` 每拍入口由 `P_cur+0xB0` 重算：`0x389438 ldr w1,[x22,#0xb0]` … `0x38945c str w1,[x0,#0xa4]`（u221 §1.3）。
- `P_cur+0xB0` = `0x37DC50` 从 `PD_CTX+0xAEAC`（block0）拷来的 `recval0`（`0x30D8` 拷贝；block0+0）。
- `recval0 = desc10[S+A0][+4] ∈ {0,4}`（WCA6=0 下；`0x37BD40` 的 bit2 门；`0x389F70` 取 `desc10[S+A0][+4]`）。
- `S+A0`（唯一写点 `0x3898e8`）= 0/1 规则：`S+A0=1 ⇔ state 不活跃 ∧ [other(S78>1,≠2) ∨ (main ∧ A4=1 ∧ 选中 pass=1)]`；re-arm `0x387c70` 清 0（u221 §1.1.2）。
- ⇒ A4 是**状态量**：g3thr 全 0（S78 全 main，无 other 播种）可解释；pd4 `60/40`（有 other）；pd2 全 0。**A4 可以逐拍翻，也可以整轮不动**；不是 RNG。

### 1.7 「可预测吗」的直接回答

| 问题 | 答 | 级 |
|---|---|---|
| 同一拍两趟的 arg10 是否确定？ | 是：`desc[A4][+0xC]`→pass0，`desc[A4][+0x10]`→pass1 | ◆ |
| A4 是否可预测？ | 由上一拍帧类型/S+A0/快照 promote 决定（u221）；**不能从配置推，只能同拍读** | ◇ |
| 两轮 face 0→1 是随机/交替？ | 否；代码里没有 RNG/轮换计数器。是「A4 状态 + 哪趟被接受」的组合 | ◆（无 RNG 源）/◇（组合） |
| 有没有「每轮换一次 face」的机制？ | 没找到。A4 只由 `P_cur+0xB0` 每拍重算 | ◆（反证） |

---

## 2. Q2 — per-face s16 表：stage B 两个 face 都写吗

### 2.1 face 循环 + flag 门（◆）

`0x379AE0` 的 stage B block 循环（`0x37a3fc…`）外层是 **face 循环 x20=0→1**：

```
0x37a1e4  mov x22,#0                 ; 0x160080d2
0x37a1fc  mov x20,x22                ; 0xf40316aa   face=0
0x37a23c  mov x19,#0x186c            ; 0x930d83d2   block 步长
0x37a244  add x0,x0,#8               ; 0x37a244-248：flag 指针 +8（flag0 → flag1）
0x37a24c  ldr x0,[sp,#0xd8]          ; 0xe06f40f9   block 指针 += 0x186c
0x37a254  str x0,[sp,#0xd8]          ; 0xe06f00f9
0x37a258  cbz x20,#0x37a3e8          ; 0x940c00b4   if face==0 → 去设 face=1 再跑
0x37a3e8  mov x20,#1                 ; 0x340080d2
0x37a3f8  cbz w22,#0x37a23c          ; 0x36f2ff34   if flag==0 → 跳过这一块（不写 s16）
```
- `[sp+0xd0]` 初值 = `arg2+0xADE0`（`0x379b3c mov x19,#0xade0; 0x379b40 add x0,x2,x19; 0x379b48 str x0,[sp,#0xe8]` → `0x37a210–14`），即 **DTO 的 flag0**；`0x37a244 +8` → flag1（DTO+0xADE8）。`flag==0` 的块被 `0x37a3f8 cbz w22` 跳过（写头/ROI、stage B、位表重建都以 flag!=0 为使能，u231/u243）。
- 每个 face 的 s16 表基 = `block_f + 0x10`；写点同一处：`0x37a4d8 mov w0,w20`（face）→ `0x37a4dc mul x1,x0,#0xc36`（`0x37a4c8 mov x1,#0xc36`）→ `[sp+0x88]`；`0x37ab70 ldr x3,[sp,#0x88]` → `0x37ab74 add x3,x3,x1(idx)` → `0x37ab78 add x3,x3,x26(0x5758)` → `0x37ab80 strh w0,[x3,#4]`。
- **invalid 写的是 0x7FFF**：`0x37a7d8 mov w3,#0x7fff` → `0x37a7ec strh w3,[x1,#4]`（`s16=0x7FFF` 唯一显式写点，u232/u245）。**不是 0**；只有「从没被 stage B 写过」的格才保留初值（冷启 0）。
- 结论：**不存在「stage B 只给某一个 face 写 s16」的静态结构**。两个 face 都写；除非该 face 的 flag==0（本轮两轮都没读 flag，○）。u231 实测 pd4 `flag0/flag1=1/1`（BLK 快照），常态两 face 都开。

### 2.2 上轮两个 face 的「有效」是否一边倒（◆ 修正后读数）

u243 修正口径（lo=total、hi=face1 → face0=lo−hi；`w27p` 是真 per-face u32）：

| 量 | total | face0 | face1 | 备注 |
|---|---:|---:|---:|---|
| nelem | 501,600 | 256,500 | 245,100 | 元素数 |
| w27p | 275,300 | 132,995 | 142,305 | |
| **nb7c**（valid plane0） | **70,414** | **33,103** | **37,311** | **f1 > f0** |
| nb7c / nelem | 14.04% | **12.91%** | **15.22%** | |
| nb7c / w27p | 25.58% | 24.89% | 26.22% | |
| patb | 58,806 | 34,745 | 24,061 | |
| v6e | 166,930 | 73,820 | 93,110 | |
| g3p | 275,073 | 132,988 | 142,085 | |
| vap / vcp | 248,354 / 225,736 | 119,777 / 108,565 | 128,577 / 117,171 | |
| dfail | 84,597 | 34,922 | 49,675 | |

⇒ **face1 的 nb7c（有效 plane0）比 face0 还多**；「face1 是副 face/镜像、无效」没有读数支持。
⇒ 但 `nb7c` 是 gate 站的计数（`0x714B7C`），不是 stage B 的 s16 采样；「两 face 的 s16 表内容」仍需直读（§6）。

### 2.3 「face0 表全 0」假设的评估

- 若是「stage B 没跑 face0」→ 需要 `flag0==0` 且持续 → 无任何 live 证据（pd4 是 1/1）；且 face0 的 `nb7c` 33,103（gate 出 valid plane0）说明 face0 的 plane0 有值、被 stage B 读到。
- 若是「stage B 跑了但值算出来是 0」→ 对 779 格全 0 需要 u−S1 全零，无依据；且 invalid 会是 0x7FFF。
- ⇒ **「face0 s16 表全 0」不成立（◇）**；能保留的只有「上轮候选落在 face0 某个 s16≈0 的格」（合法零），或「另 face 不同格」（见 §3）。

---

## 3. Q3 — 上轮 `s16≈0` 的其他解释

### 3.1 先把「0x7FFF invalid」排除（◆）

- 若 s16=0x7FFF：base 写 **0xFF800000**。逐指令：`0x37c73c mov w9,#-0x800000`（`0x09f0bf52`）→ `0x37ca04 ldrsh w17,[x3,#0xc0]` → `0x37ca08 cmp w17,w16`（w16=0x7FFF，`0x37c970 mov w16,#0x7fff`）→ 相等则 `0x37ca18 str w9,[x3,x0,lsl #2]`（写 base）。
- 0x37DF60 收到 base(**w4=[x1+4]=0xFF800000**) 后 range 判定：`0x37df78 ldr w5,[x2,#4]`(AC) / `0x37df7c cmp w5,w4; b.lt 0x37dfd4` 或 `0x37df88 cmp w2,w4(A8); b.gt 0x37dfd4` → `0x37dfd4 mov w0,w4; ret`。
- ⇒ 若上轮 s16=0x7FFF，**S74 应为 0xFF800000**，与实测 `S74=10553` 矛盾。
- ⇒ **上轮 s16 是一个合法的小值**（「≈0」成立；`|s16|≤1` 时 base=T、对应 S74≈T）。**不是 invalid / 不是 0x7FFF**。

### 3.2 候选格不同（本轮已见候选会变；◆/◇）

- 本轮：`row_hist` row13=951、row7=2（两个 row），`hist_abs` 桶11=951、桶8=2（128–255 的另 2 个值）⇒ **s16 随格/row 变化是实测的**（不是常数）。
- 本轮 `S+0x12=0x0914`（`s10=0x09140000` 高 16 位；u252：上一 non-hold main 从 `S+0x70` 抄的低 16 位）→ byte0=0x14 col=20、byte1=0x09 row=9。**≠ 本轮主候选 row13/col12** ⇒ 候选 row 在轮内也会变（至少在拍间会变）。
- 上轮（v95nx）**没读 row / idx / S+70**（v95nx 无相应站）→ 上轮候选格 = **未读（○）**。「落在另一个 s16≈0 的格」完全可能，且本轮已见「同 round 两 row、两种值」。

### 3.3 候选面不同（face0 vs face1 两张表；◇）

- `s16[face][idx]` 是 per-face 表（§2）；同一 idx 在两个 face 上本来就是两格数。
- 上轮 face 分布未测（§1.5）；本轮接受面=face1。
- 但 §2.3 已说明 face0 表不是「全 0」；若上轮是 face0，则 s16≈0 也只能是该格恰为 ≈0（合法零）。

### 3.4 合法零（u−S1 真零；u245 公式；◇）

`s16 = sxth( ( ( (w0<<16 + (w3>>1&0x7f))/w3 >>6 ) − S1 ) ·S2>>16 ·B>>16 ·10 / t1 )`（u245 §2.2）。分子 `u−S1=0` 或很小 → trunc 到 0，是**合法值**（不是 invalid）。s16=0 → `base=T`、`w2=(P_A8*0)<<16/100000=0` → `out=G_A(F_A(T))≈T` → S74=10553 ✓（与实测逐位合）。

### 3.5 状态差（s98=5 自锁 vs s98=0/4C=0 reset churn；◇）

- g3thr：`s98h` 3:5、5:752（99.3% 的 5）→ 上一轮走到「5→w21=0 关 CALL」的稳定锁。
- s16 轮：快照 `s98=0, s4c=0, s30=0, s4=0xFF800000, sb0=sd0=10553, s10=0x09140000` → reset/re-arm 态（u252 §3.5 的「2 拍一循环」）。
- 状态会不会影响「选哪一趟/哪个候选」→ 本轮**未追**（○）；但它一定影响 `S74` 是否被 main 写、写多少（g3thr 是 main 全 1 写的 10553；s16 轮 S78 hist 未读）。

### 3.6 上轮 s16≈0 的「解释排序」（不作已证）

| 排序 | 解释 | 依据 | 级 |
|---|---|---|---|
| 1 | 候选格不同（row/idx 未读；本轮已见跨 row 变值） | §3.2 | ◇ |
| 2 | 合法零（u−S1 真零） | §3.4 | ◇ |
| 3 | 面不同（两张表） | §3.3 | ◇（不靠"face0 全 0"） |
| 4 | 状态/选格不同（s98 5 vs 0） | §3.5 | ○ |
| — | 「face0 表全 0」 | §2.3 **不支持** | 低 |
| — | 「0x7FFF invalid」 | §3.1 **排除** | 排除 |

---

## 4. Q4 — face1 的 s16 是不是「有效 PD」；1174 是不是错收

### 4.1 face1 不是副 face / 镜像（◆）

- `block0/block1 = 8-wide 的两个 4-phase 半块`（u231 §4.1(a)：`x12=0x281C·f`；block1 基 = block0+0x186c）；gate（`0x714820` 的 f=0→1 循环）与 stage B（§2.1）**结构对称**。
- 上轮 per-face：f1 `nb7c` 37,311 **>** f0 33,103（§2.2）→ face1 有效 plane0 更多。
- 因此「face1 的块是副 face/镜像 → u16 无效」**不成立**。

### 4.2 s16=1174 的地址/面自洽（◆）

- `s16 = *(s16*)(R + 0x6290 + 2·(face·0xC36 + idx))`；`idx=u16[candidate+2]=545`，`face=x3=arg10=1`（`face_hist=[0,953]`、`last_face=1`）。
- 地址 = `R + 0x6290 + 2*(0xC36+545)` = `R + 0x7F3E` = `block1+0x10+0x442` = VA `0x1_0FDE44AE`（PA `0x4_0FDE44AE`）。
- `0x37E030–0x37E04C` 用同一个 w3（face）算表址（`mov w0,w3; mul x0,x0,#0xc36; add x0,x0,w5,uxth; add x0,x20,x0,lsl#1; ldrsh w21,[x0,#0x290]`）→ **记录时的 face 与读表用的 face 是同一个 x3**，不是错收别的 face。
- `n_s16_7fff=0`（953/953）、`n_early=0`、`n_inrange=953`、`n_mode2=953` ⇒ 953 个采样**全是有效、域内、走 mode2**。
- 复算：`10553 + ((347341·1174+0x8000)>>16)=16775=last_base` ✓。

### 4.3 「无对焦动作」不归因于 face1（◇）

s16 轮快照：`s98=0, s4c=0, s30=0, s4=0xFF800000, s10=0x09140000(byte0=0 不 hold), sb0=sd0=10553, s78=6(入口哨兵)`；u252 已把主断点放在 **w20/w21/S98 状态层**（`S98=0→w20=0→不进 0x388310/CALL`；或 reset churn 把 S+B0 覆回 10553）。**s16=1174 已真实存在（→base 16775）**；要的是「一次 main + w21=1」。face1 站得住。

---

## 5. 两轮对照（一张表）与「face 0→1」的判定

| 量 | g3thr 轮（23:33，v95nx） | s16 轮（00:12，v95s16） | 级 |
|---|---|---|---|
| A4（S+A4） | **0 全程**（sa4h[0]=3028） | **未测** | ◆ / ○ |
| desc 行 | desc0 → pass0 字段 0，pass1 字段 1 | 未测（若同 desc0：0/1） | ◆ / ○ |
| 每次调用的 face 序列 | 推导：p0=face0 → p1=face1 | 推导：若 A4=0 同左 | ◇ |
| 被接受候选的 face（x3） | **未测** | **face1 953/953** | ○ / ◆ |
| s16 | 未测 → 由 S74=10553 推 ≈0（合法） | 1174（951/953 落 1024–2047；2 落 128–255） | ◇ / ◆ |
| row/idx | 未读 | row13=951、row7=2；idx545 (col12,row13) | ○ / ◆ |
| T | 未读（≈10553/10554） | 10553（三锚同） | — / ◆ |
| S74 | 10553（=B0；D0=10554） | 快照哨兵；base 推 16775 | ◆ / ◇ |
| S98 | 3:5、5:752 | 快照 0（hist 未测） | ◆ / ○ |
| S4C | ≥5 | 0 | ◇ / ◆ |
| S78 | 0:757（全 main code1） | 快照 6（hist 未测） | ◆ / ○ |

**判定（◇）**：

1. **两轮「同配置」下都发生了 face0→face1 的切换**这件事**没有被任何一次读数直接证明**——g3thr 的 face0 来自 `a10h` 误读（§1.5）；s16 的 face1 是真读数但只是「被接受候选」的面。
2. s16 轮「全 face1」的**最自然解释**：A4=0（与 g3thr 同）时 **pass1 是 OR 趟（block1|block0）**，比 pass0（只有 block0）更容易过门 → 被接受的 953 个都来自 pass1 → face1。**若是这样，g3thr 轮被接受的候选很可能也在 pass1/face1**，则「face 换了」根本不成立；两轮的 s16 差应归因于**候选格/状态**。
3. 次自然解释：s16 轮 A4=1（desc1）→ pass0 就是 face1；但 g3thr 轮 A4=0 且 s78 全 main 1（无 other 播种）→ A4 全 0 是自洽的。若 s16 轮多了 other 帧，A4 可翻到 1。**s16 轮没有 sa4 站，无法裁**。
4. 所以「同配置两轮 face 不同」目前**只能写成「被接受候选的面不同」**，不能写成「S+A4/desc 行变了」；也不能写成「每次随机/交替」。

---

## 6. 下一枪读什么（判读表）

### 6.1 改 GATE 桩读「真 arg10」（零新增 cave，只改字段/偏移）

在 `0x382148` 的 GATE 桩里，**把 `desc[+0xC]/[+0x10]` 换成 `[sp,#0x10]` / `[sp,#0x18]`**：

| 槽 | 值 | 说明（◆ 逐指令） |
|---|---|---|
| `[sp,#0x10]` | **本趟 arg10**（0x382128 写入） | = desc[A4][+0xC]（p0）/desc[A4][+0x10]（p1）→ 就是 face |
| `[sp,#0x18]` | arg11 = desc[+0xC] | 固定主块 |
| `desc[0]`（旧 sa4h） | S+A4 行号 | 保留，仍判 A4 |

判读：
- **`arg10_h` 是否一半 0 一半 1**（且 `desc[0]` 全 0）→ A4=0，pass0=face0 / pass1=face1（证实 §1.3）。
- **`arg10_h` 全 1**（且 desc[0] 全 1）→ A4=1，pass0=face1；说明 s16 轮 face1 也可能来自 pass0。
- `arg10_h[0]≈arg10_h[1]≈n/2` ⇒ 两趟都到了 GATE（不筛候选）；**要判「哪趟被接受」，还是得配 `0x381160` 的 face_hist（v95s16 已有）**。
- 也可同时采 `S+A4` 直方图（`0x388338 ldr w22,[S+0xA4]` 一带）→ 一次拿「A4 逐拍分布」，不再猜。

### 6.2 同轮零新 cave 的 0x48 直读（判 per-face 表 + flag）

| 地址（VA） | 宽度 | 读什么 | 判读 |
|---|---:|---|---|
| `R+0x66D2`（PA `0x4_0FDE2C42`） | 2 B | **face0 idx545 的 s16** | ≈0？vs 1174 |
| `R+0x7F3E`（PA `0x4_0FDE44AE`） | 2 B | **face1 idx545 的 s16**（本轮 1174 的落点） | 应 =1174（复核） |
| `R+0x65F4` / `R+0x7E60` | 2 B | idx434 的 f0/f1（旧例，u245） | 对照 |
| `PD_CTX+0xADE8` / `+0xADF0` | 1–4 B | flag0 / flag1 | 是否 1/1（两 face 都被 stage B 写） |
| `PD_CTX+0xADEC` / `+0xADF4` | 4 B | recval0 / recval1 | recval0=4? ↔ A4 |
| `PD_CTX` 哪个 slot | — | 需 slot=4（pd4 同）或现 slot | 先看 `R+0x61CC`/ctx38 等 |

> `R` 本轮 = `0x10FDDC570`（`fields` 的 `sC0`=0x10fddc570）。若同 boot 已 power cycle，`R` 会变 → 以新一轮 `sC0` 为准；0x48 读成功与否另说（预算 ~200/次）。

### 6.3 若要一枪把「face 与无动作」连起来（v95drv 补丁）

- v95drv（7 站，未上机）**不含 face，且 `w20sa4` 只是 last** → 不能回答本问题。若要用它，**加 `S+A4` hist / `[sp+0x10]` 的 GATE 字段**（同 §6.1）。
- 或者「v95s16 + GATE 真 arg10」同包：`0x381160` 的 `face_hist` 已有；再加 `[sp+0x10]`→`arg10h`、`S+A4` hist、A4/face 交叉 → 一次回答「A4=0 时 face1 是否=pass1、pass1 被接受 953 次」。

### 6.4 不要先做

- **不要**为了「让 face 回来」改 `desc10` / `S+A4` / `S+A0` / `recval` / `0x37BD40`（u221 已列不投；会同时改块选/覆写/位表）。
- **不要**改 stage B 只写一个 face，或跳过 face1（无证据说 face1 无效；nb7c f1>f0）。
- **不要**把 `gate_a10h` 当 arg10 继续引；也不要再拿「上轮 face0」当已知。
- **不要**因为「face 换脸」去改 `0x37DF60` 的 T/K/PA8/阈值、`0x37C400` 的 base 公式、`0x381160` 的接受门。

---

## 7. 不投清单（face 专题）

1. ❌ 按「上轮 face0 / 本轮 face1」把问题定性为「face 换了」→ 该读数不成立（§1.5）。**先改 GATE 桩读真 arg10**。
2. ❌ 改 `desc10`（`0x1500CF8`）的 row0/row1 字段、`S+A4`、`S+A0`、`S+0x80`/`pass`、`0x389F70`、`0x3898E8`、`0x389438–45c`、`recval0/1`（u221 不投同项；副作用覆盖块选/行表/recval）。
3. ❌ poke `S+A4=0/1` / `S+A0=0` 当「解锁」或「换 face」。
4. ❌ 改 stage B 的 face 循环（`0x37a1fc`/`0x37a3e8`/`0x37a24c`）、`0x37a3f8` 的 flag 门、`0x37a4dc` 的 face*0xC36、`0x37AB80`/`0x37A7EC` 写点。
5. ❌ 把 face1 当「副 face/镜像」跳过（`nb7c f1=37,311 > f0=33,103`；block0/1 是 8-wide 两半）。
6. ❌ 改 `0x37DF60` 的 range/mode2/T/K/PA8、`0x37C97C–0x37C9B4` base、`0x37C400` T 段、`0x381100–0x381130` 的 30/8/0.533 门。
7. ❌ 拿「上轮 s16≈0」当已证 0 之外的东西：它是**合法小值**（0x7FFF 排除，§3.1）；也不要拿它当精确 0。
8. ❌ 不做任何真机写 / NAND / EEPROM / stage 操作（本报告只离线）。
9. ❌ 不改 `v95nx` 读数文件去「改口径」；只在下一版探针（或改 read 文档）里写明 a10h/a11h 的语义。

---

## 8. 待证清单（按优先级）

| # | 待证 | 怎么证 | 现在为何不能定 |
|---:|---|---|---|
| 1 | s16 轮的 `S+A4`（0/1） | GATE 桩读 `[sp,#0x10]`（§6.1）或 `S+A4` hist | v95s16 未采 S+A4；sa4 只在 v95nx 有 |
| 2 | 每趟 arg10（face）分布 | 同上 | a10h 是 desc[+0xC]，非 arg10 |
| 3 | 哪趟被接受（pass0 vs pass1） | GATE 真 arg10 + `0x381160` face hist 交叉；或 0x381D90 内 pass 计数 | v95s16 只有 face；不知 A4 |
| 4 | 上轮候选格（row/idx） | v95nx2 加 S+70/row 或 s16 站 | 未采 |
| 5 | 两 face 的 s16 表内容（尤其 idx545 的 f0） | 0x48 读 `R+0x66D2` / `R+0x7F3E` | 未读 |
| 6 | 两轮 flag0/flag1、recval0/1 | 0x48 读 PD_CTX（slot）；或客端读 DTO | 两轮均未采（仅 pd4 1/1） |
| 7 | pass1 的 OR 是否真进 score（u199 的 OR 两块的读点） | 0x3808e0 后 x27 的去向（0x380170 内） | 只追到 csel 指针；未进 0x380170 逐指令 |
| 8 | s16 轮 S78/Y1 分布（是否全 main） | 下一轮 v95nx/s16 加 Y1 hist | 未采（953 是否=Y1 未证） |
| 9 | 候选格 row 为什么从 row9（S+0x12）变 row13（last） | 逐拍 candidate 记录 / 选格逻辑 | 只看到两个时点 |
| 10 | `t1=0 → sdiv 0` 伪零 | 0x37AAE4 站（u245 §4.5，未装） | v95s16 未含该站；合法零 vs 伪零未分 |
| 11 | 「全 face1」是否因 pass1 的 OR 更容易过门（或 pass1 后写覆盖 best） | v95nx2 的 arg10 hist + `0x381160` face hist 交叉；追 0x380170 内 x27 的 OR 读点 | 只追到 `0x3808e0 csel` 的 partner 指针；OR 是否进 score → ○ |

---

## 9. 证据索引（本轮用到的地址/指令/读数）

### 9.1 指令（file 偏移，bytes 为 LE）

| file | bytes | 指令 | 用途 |
|---:|---|---|---|
| 0x381e64 | 000f40b9 | `ldr w0,[x24,#0xc]` | desc[+0xC] → [sp+0xdc] |
| 0x381e9c | 01330091 | `add x1,x24,#0xc` | pass 字段指针 |
| 0x381eb4 | e35b40f9 | `ldr x3,[sp,#0xb0]` | 取本趟字段 |
| 0x381eb8 | 630040b9 | `ldr w3,[x3]` | desc[+0xC]/[+0x10] |
| 0x381ebc | e3f300b9 | `str w3,[sp,#0xf0]` | 本趟字段暂存 |
| 0x382124 | e0f340b9 | `ldr w0,[sp,#0xf0]` | → arg10 |
| 0x382128 | e01300b9 | `str w0,[sp,#0x10]` | 0x380FB0 arg10 槽 |
| 0x382104 | e0df40b9 | `ldr w0,[sp,#0xdc]` | desc[+0xC] 固定 |
| 0x38210c | e01b00b9 | `str w0,[sp,#0x18]` | 0x380FB0 arg11 槽 |
| 0x3821c8 | 21100091 | `add x1,x1,#4` | pass 字段 +4 |
| 0x3821d0 | 140300b5 | `cbnz x20,#0x382230` | 两趟后退出 |
| 0x3821d8 | 340080d2 | `mov x20,#1` | pass=1 |
| 0x3821dc | 35ffff17 | `b #0x381eb0` | 回 pass 头 |
| 0x381140 | e37341b9 | `ldr w3,[sp,#0x170]` | arg10 → x3 |
| 0x381160 | 80f3ff97 | `bl #0x37df60` | s16 站 |
| 0x380fdc | e27341b9 | `ldr w2,[sp,#0x170]` | arg10（arg9 of 0x380560） |
| 0x380fe8/fec | 800d83d2 / 4020009b | `mov x0,#0x186c; madd x0,x2,x0,x8` | block_f |
| 0x3808dc/e0 | 1f00016b / 1b119f9a | `cmp w0,w1; csel x27,x8,xzr,ne` | partner 仅 pass1 |
| 0x37a1fc | f40316aa | `mov x20,x22` | face=0 |
| 0x37a258 | 940c00b4 | `cbz x20,#0x37a3e8` | 去 face=1 |
| 0x37a3e8 | 340080d2 | `mov x20,#1` | face=1 |
| 0x37a3f8 | 36f2ff34 | `cbz w22,#0x37a23c` | flag==0 跳过 |
| 0x37a4dc | 017c019b | `mul x1,x0,x1` | face*0xC36 |
| 0x37ab80 | 60080079 | `strh w0,[x3,#4]` | s16 valid 写点 |
| 0x37a7d8 | e3ff8f52 | `mov w3,#0x7fff` | invalid 哨兵 |
| 0x37a7ec | 23080079 | `strh w3,[x1,#4]` | s16 invalid 写点 |
| 0x37c73c | 09f0bf52 | `mov w9,#-0x800000` | base 哨兵 0xFF800000 |
| 0x37ca04 | 7180c179 | `ldrsh w17,[x3,#0xc0]` | 读 s16 |
| 0x37ca18 | 697820b8 | `str w9,[x3,x0,lsl #2]` | s16==0x7FFF → base=0xFF800000 |
| 0x37df68 | 240440b9 | `ldr w4,[x1,#4]` | base |
| 0x37dfd4 | e003042a | `mov w0,w4` | 早退 return base |
| 0x37e04c | 1520c579 | `ldrsh w21,[x0,#0x290]` | mode2 读 s16（x0=block_f+0x6000+2idx；`0x37e030–0x37e04c` 全段 u245） |

### 9.2 读数（JSON）/ 复算

- `s16_read_60p_rec.json`：`n_s16=953`、`face_hist=[0,953]`、`row_hist[13]=951,row_hist[7]=2`、`hist_abs[11]=951,hist_abs[8]=2`、`last_s16=1174`、`last_idx=545`、`last_face=1`、`last_word=0x02210d0c`、`T=[10553]*19`、`K=347341`、`PA8=180`、`last_base=16775`、`n_early=0`、`n_mode2=953`、`n_s16_7fff=0`、`sC0=0x10fddc570`、`s4c=0,s98=0,s78=6,s30=0,s4=0xFF800000,s10=0x09140000`。
- `g3thr100_read_60p_rec.json`：`gate_sa4h[0]=3028`、`gate_a10h[0]=3028`、`gate_a11h[1]=3028`、`y1_n=757`、`s78h[1]=757`、`s98h[5]=752,s98h[3]=5`、`s74=sb0=10553,sd0=10554`；per-face 修正见 §2.2（`*_1`=face1、`*_0`=total、w27p 例外）。
- 复算：`10553+((347341*1174+0x8000)>>16)=16775`；`w2=138490`；`13*41+12=545`；`R+0x6290+2*(0xC36+545)=R+0x7F3E=0x1_0FDE44AE`（PA `0x4_0FDE44AE`）；`R+0x66D2=0x1_0FDE2C42`（face0 idx545）。

### 9.3 引用的前文（未重证，标注来源）

- u221：`S+A4=(P_cur+0xB0≠0)`、`recval0 0↔4`、`S+A0` 规则、`0x389438–45c`、`0x3898E8`、`0x389F70`、`0x37BD40`、`0x37DC50`、desc10 表。
- u231：block↔face、GATE=desc 行号、D56=2 / GATE=4×Y1、`0x379AE0` 三遍、`0x714820` 对称 f=0/1。
- u232/u245：s16 位置/写点/读点/公式、`0x37AB80`/`0x37A7EC`、`t1`、`idx`、base=T+((K·s16+0x8000)>>16)、0x7FFF→0xFF800000。
- u243：g3thr 修正口径（lo=total、hi=face1；w27p 例外）。
- u252：s16=1174→base=16775、reset/re-arm 快照、w20/w21 断点、v95drv 字段。
- u199（经 compare30p §536）：`0x381D90` 外层 2 趟 × D56 zone；趟0 单主块、趟1 `block(desc+0x10) OR block(desc+0xC)`。
