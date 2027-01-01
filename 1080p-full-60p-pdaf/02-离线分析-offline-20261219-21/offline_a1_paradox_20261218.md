# round11 · 离线：A1 悖论 —— `0x37F524` 改了什么、e1rec7 为什么仍选 73

> 2026-12-19 08:09–08:20｜子代理 `a1-paradox`｜**全程只读离线**：未连相机、未跑 QEMU、未改任何数据；**只写本文件** `work/round11/offline_a1_paradox_20261218.md`。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`），capstone 5.0.7 **本轮逐指令复读**：`0x37F4E0–0x37F800`、`0x37F420–0x37F4C0`、`0x37FAB0–0x380040`、`0x381D90–0x381E60`、`0x381F00–0x381F70`、`0x382060–0x382240`、`0x382378`、`0x380880–0x380960`。
> 数据：`work/round11/e1_e1rec7_232211.json` + `e1_e1rec7_232211_{T2,u1,Pb1}.raw`（23:22:12 快照）。
> 口径：**file**=镜像偏移；VA=file+`0x1_1CA36000`；PA=VA+`0x3_00000000`。`S=0x1_15C893D8`、`D=0x1_15C89050`、`W=0x1_0F870000`、`W02[1]=u8@0x1_0F875C03`。
> 证据级：**◆** 逐指令/逐字节/纯算术/直读｜**◇** 控制流 + 读数自洽｜**○** 缺 live。

---

## 0. 一页纸（先看这一屏）

1. **◆ A1 的语义**：`0x37F524: e0053037` = `tbnz w0, #6, 0x37F5E0`（测 `W02[1]` 的 bit6，=1 则跳 0x37F5E0）；A1 改成 `2f000014` = `b 0x37F5E0`（无条件）。**它只在 `0x37F4E0` 的 default mode 支里**（`count≥2 ∧ mode∉{0,1,3}`），效果是「跳过 bit6 / `[list+0x7a1]` 两个门，直接去 `0x37F5E0`（`bl 0x37F420` → argmin |rep桶−30|）」。语义与旧文一致，**没有新发现的分支语义**；新的是**生效域**。
2. **◆ 生效域（逐指令）**：`0x37F4E0` 先判 `count≤1 → entry0`；再判 `mode==1 → entry0`；**`mode==0 → 0x37F508 cbz w0,0x37F5C4 → last entry（桶号最大）`**；`mode==3 → 桶和最大`；只有剩下（=2）才走到 `0x37F514..0x37F52C` 读 `W02[1].bit6 / list+0x7a1` → 0x37F5E0 或 max-sum。**mode 0/1/3 与 count≤1 一律看不到 A1 站点。**
3. **◆ e1rec7 的漏门就在这儿：JSON 里 `D36f=1`**（`ns7_e1_hot.py` 的 sc 读过 `0x415C893BF`；此前几份报告只引了 D56/D58，没用这个字段）。`0x381F38` 逐 zone 读 `D+0x36e+zone`：非 0 ⇒ `[sp+0x114]=0`（**mode0**），0 ⇒ mode2。→ **zone1 是 mode0**，`0x37F4E0` 在 0x37F508 就取 last，**根本执行不到 0x37F524**。**若胜出的 record 是 zone1**（◇，见 §3），A1 在它上面根本没上路径；A1 在位、字节读回也对。
4. **◇ e1rec7 的 list 重建**（按顶边 13×7 窗、如 (21,0,13,7) 的 accepted）：B21=2、B26=2、**B30=8（32:score30、33:score30）**、**B31=8（73:score31、74:score31）**；`34:score30,u32=2` 被 accept 门（u32≤1）剔掉。`w22=32` → 30/31 属同一 run，和 16<32 → 合并 count=0 → `0x37FE98 flag=0` → **fallback＝全部非空桶（升序 21,26,30,31；count=4）** → last=B31 → 0x380170 桶内选 **73** → S14=73、S30=25。✔ 与观测一致（同窗 (20,0,13,7) 也一致；(22,0,…) 会多 B59=6 → 会选 59，被观测排除）。
5. **◆ 反事实**：若这条 record 的 mode 是 2，A1 会把 fallback list 送 `0x37F420`：|21−30|=9、|26−30|=4、**|30−30|=0**、|31−30|=1 → **B30 → 32/33（s16 16/12）→ 闸① 过**。所以「A1 生效就会选 32/33」这句对，**前提是 mode2**。
6. **◆「平局 B30=8 = B31=8」是真的**（accepted 加权和；LUT {4,2,1,0}），但它只和 `0x37F530`（max-sum，严格 `>`，从末条往前 → 平局取大 index）的 csel 有关；**e1rec7 的 mode0 路根本不比和**，所以「平局取大桶 → 73」不是本次的机制（只是同结果）。`flag=0` 也与「A1 被绕过」无关：`flag=0` 只出现在 **merge count==0 → fallback**（0x37FE98），而 mode0 在 0x37F508 早退、根本没读 flag（`0x37F528`）。
7. **结论**：e1rec7 完全由「**A1 在位 + D36f=1 → zone1 mode0 → last entry = B31 → 73**」解释。**A1 没有失效、没有被撤、也不必假设「A1 是 23:22→23:26 才装」**（那条时间线是拿 e1rec7 当「无 A1 实锤」反推出来的，撤回）。旧模型漏的是 **per-(pass,zone) 的 mode 门**：把一个 mode0 record 的 `last entry` 当成了 default 支的 max-sum 行为。
8. **修正范围**：『A1 必需』只对「胜出 record 的 mode==2」成立。D56=2 ∧ D36f=1 的常态下，zone1 是 mode0、A1 对它无效；out-record 选择树在 both-main 时本来就默认偏 zone1 → **A1 单打经常白打，必须 A2（`0x380898 → mov w0,#2`，把 4 条 mode 全按 2）先上，或保证胜者=zone0**。`outrecord_select §5`「A1 单打无用、A2 打头」反而被本轮回证。**e1e 的 −14 数值事实不变**（idx110 的 P-block 原值），但「−14 是 A1 argmin 的功劳」从 ◇ 降为 **○**：e1e 的 D36f/D45/list 都没采，不能再用它当 A1 生效的成例。
9. **缺的 live（0 改即可）**：同拍 `D+0x36f`/`D+0x36e`（0x1_15C893BF/BE）、`S+0x7C`（zone，0x1_15C89454）或 `out+0x85/86`、`[sp+0x114]`（每 record 的 mode）、`[list+0x7a0/7a1]` 与 list 各 entry 的 rep 桶号。**先读 D36f，再谈 A1。**

---

## 1. A1 逐指令：它在哪、改前改后各走哪

`0x37F4E0` 是 pick 的「初选」函数（`x0=mode, x1=list, x2=center window, x3=?, x4=0x380170-flag 指针`；`0x3808A0` 调用，`w0` 来自 `[sp+0x28e8]`）。`0x37F5E0` 起仍是同一函数的尾段（共用 `0x37F56C` 的收尾/返回）。`0x37F420` 是独立的 argmin 叶子函数。

```
; ---- 0x37F4E0 入口与 mode 树（原厂；本轮逐指令） ----
37f4e8  strb wzr,[x4]            ; 清 0x380170 的 flag（[sp+0x11f]，≠ list+0x7a1）
37f4ec  ldrb w5,[x1,#0x7a0]      ; list count
37f4f0  cbz  w5,0x37f7dc          ; count==0 → x28=0 → 返回 NULL
37f4f8  cmp  w5,#1
37f4fc  b.ls 0x37f56c             ; count<=1 → entry0（不看 mode/flag）
37f500  cmp  w0,#1
37f504  b.eq 0x37f56c             ; mode==1 → entry0
37f508  cbz  w0,0x37f5c4          ; mode==0 → LAST（★ e1rec7 走这里）
37f50c  cmp  w0,#3
37f510  b.eq 0x37f57c             ; mode==3 → 桶和最大循环
37f514  adrp x0,#0x37f000
37f518  ldr  x0,[x0,#0xa98]       ; ctx
37f51c  ldr  x0,[x0,#0x818]       ; → 0x1_0F875C02 (W+0x5C02)
37f520  ldrb w0,[x0,#1]           ; W02[1] = W+0x5C03
37f524  tbnz w0,#6,0x37f5e0       ; [原厂] bit6=1 → 0x37F5E0   ← A1 改这一条
37f528  ldrb w0,[x1,#0x7a1]       ; list flag
37f52c  cbnz w0,0x37f5e0          ; flag!=0 → 0x37F5E0
37f530  ...                       ; max-sum：0x37F548–0x37F568 从末条往前，严格 > 才换
                                  ;   → sum 大者；平局保留先遇到的（=大 index）
37f56c  mov x0,x28; ...; ret
37f57c  ...                       ; mode==3 的桶和最大循环（0x37F590–0x37F5B0，同样严格 >）
37f5c4  sub w5,w5,#1; sbfiz x5,w5,#5,#0x20; add x28,x1,x5; mov x0,x28; ...; ret
                                  ; ↑ last entry = list[count-1]（桶号最大）
37f5e0  stp x22,x23,[sp,#0x18]; mov x23,x3; mov x22,x2; mov x20,x1; mov x0,x1
37f5f8  bl 0x37f420               ; argmin |rep桶−30|（x28=x0）
37f5fc  mov x28,x0
37f600  cbz x22,0x37f7d4          ; 无 center window → 返回 x28（live bit7=0）
37f604  ldrb w0,[x22,#2]; cbz w0,0x37f7d4
37f60c  ldrb w0,[x22,#3]; cbz w0,0x37f7d4
...                               ; bit7=1 时才会有的「新候选扫」：命中 x28=x26(last) 且 *flag=1
37f7d4  ...; b 0x37f56c           ; 返回 x28
37f7dc  mov x28,#0; b 0x37f56c     ; count==0 → NULL
```

- **原指令是 `TBNZ`（test bit and branch if nonzero）**：读 `W02[1].bit6`，为 1 跳 `0x37F5E0`。A1=`2f000014` 编码校验：`0x37F5E0−0x37F524=0xBC`，`0xBC>>2=0x2F`，`0x1400002F` → LE `2f000014` ✓；`b 0x37F5E0` 与 `tbnz` 原目标相同，**A1 只是把「条件跳」改成「无条件跳」**。
- **A1 的效果**：default 支里 `W02[1].bit6` 与 `[list+0x7a1]` 两个「是否走 argmin」的门被短路——这两者以后不再决定 e1rec7 的选桶（但只在 mode2 ∧ count≥2 的 record 上）。
- **0x37F5E0 做了什么**：`bl 0x37F420` 是对 list **entry 的 rep 桶号**取 `|bucket−30|` 最小（`0x37F478 ldrb w1,[x0,#0x10]`、`0x37F47C subs w1,w1,#0x1e`、`cneg`、`csel ...,gt` → 严格更小才换；**平局取后条**，扫描是正向）。然后若 `x22` 的 center window 两维非 0（`W02[1].bit7=1` 才有）才做「新候选扫」，hit 时 `x28=list 末条` 且 `*flag=1` 覆盖 argmin。**live W02[1]=0,0（13:37 直读）→ bit7=0 → 0x37F5E0 直接返回 argmin 结果，没有覆盖。**
- **A1 不改变**：mode、count、list、flag（`list+0x7a1` 的写者是 0x37FE04/0x37FE98，与 A1 无关）、`0x380170` 的桶内选择。

---

## 2. `0x37F4E0` 的 mode 选择树 + mode 从哪来

### 2.1 mode 的来路（per-(pass,zone)，不是全局）

```
0x381F34  add  x2,x20,x23        ; x20=D, x23=sxtw(w26)=zone（0/1）；w26 循环上限 = D+0x56
0x381F38  ldrb w2,[x2,#0x36e]    ; D+0x36e+zone
0x381F3C  cbz  w2,0x382378       ; ==0 → mode2
0x381F40  ldr  w4,[x20,#0x58]    ; shape（0x381F40 后继续别的初始化）
0x381F44  str  wzr,[sp,#0x114]   ; 非0 → mode0
...
0x382378  mov  w0,#2
0x38237C  str  w0,[sp,#0x114]    ; ==0 → mode2
（整个 0x381D90 内只有这两处写 [sp+0x114]）
0x382090  ldr  w5,[sp,#0x114]    ; 读回 → 0x382110 str w5,[sp,#0x20]（栈参）→ 0x380FB0
0x380898  ldr  w0,[sp,#0x28e8]   ; 0x380FB0 里又是同一个 mode
0x3808a0  bl   0x37f4e0          ; w0=w0 → mode；x1=list(x19)
0x380954  ldr  w0,[sp,#0x28e8]   ; 同一 mode 第二次读 → 只给 0x380170 的 w24（仅 mode==1 改平局方向）
```

- **D+0x36e（zone0）恒 0 → zone0 恒 mode2**；**D+0x36f（zone1）≠0 → mode0、=0 → mode2**。e1rec7 的 JSON（`ns7_e1_hot.py` sc：`D36f` = `0x415C893BF`）**`D36f=1`** → **zone1 mode0**。
- **别把 JSON 的 `"mode": 2` 当 pick mode**：那是 `0x415C20BD0` 的 AFM 全局 mode 字节（ns7_e1_hot.py 的 `"mode"` 项），与 `[sp+0x114]` 无关。
- **W02[1]（0x1_0F875C03）**：`ctx+0x818→0x1_0F875C02` 的 byte1；EEP 参数区、app 内无 store。13:37 直读 `W02[0..1]=0,0` ⇒ bit2=0（桶=score、w22 加倍）、bit6=0、bit7=0、bit4=0。
- **flag = list+0x7a1**：`0x37FE04 ←1`（trim 后 count>0 的收尾）；`0x37FE98 ←0` **只在 `0x37FE94 cbnz w7` 不成立（合并后 count==0）那一处**。⇒ **flag=0 ⇔ 合并后 count==0 ⇒ 走 0x37FE9C–0x37FEDC 的「全部非空桶 fallback」**；flag=1 时 count≥1。**flag=0 不是「A1 没生效」的证据**（它只决定 default 支走 0x37F530；e1rec7 是 mode0，没读它）。

### 2.2 `0x37F4E0` 全表

| 条件（按判断顺序） | 走向 | 选中 |
|---|---|---|
| `count==0` | `0x37F4F0 cbz → 0x37F7DC` | NULL（→ 0x380978 pick_null/code5） |
| `count==1`（任何 mode） | `0x37F4F8 b.ls → 0x37F56C` | entry0 |
| `mode==1` | `0x37F500 → 0x37F56C` | entry0 |
| **`mode==0`** | **`0x37F508 cbz → 0x37F5C4`** | **last entry（list 末条；升序 → 桶号最大）** |
| `mode==3` | `0x37F50C → 0x37F57C` | 桶和最大（严格 >，平局大 index） |
| `mode==2`（及 4..；default） | `0x37F514..0x37F52C` | 原厂：`bit6∨flag` → 0x37F5E0(argmin)；否则 0x37F530(max-sum)。**A1 后：无条件 0x37F5E0** |
| `0x37F5E0` 之后 | `bl 0x37F420` → argmin；`bit7=1` 且有 center window 才做新候选扫 | live bit7=0 → 直接返回 argmin |

**⇒ A1 的完整前提清单**：① 进入 0x37F4E0 且 `count≥2`（否则 0x37F4FC 早退）；② **`mode∉{0,1,3}`（实际只可能是 2）**（mode0→last、mode1→entry0、mode3→桶和最大，都在 0x37F508/0x37F510 早退）；③ 之后才轮到 0x37F524 —— A1 把 ③ 里的 `bit6∨flag` 门短路。**任何一条不满足，A1 都不生效。**

---

## 3. e1rec7 的数值复算（◆ 算术；窗口为 ◇）

`e1_e1rec7_232211.json`：`S80=1, S14=73, S30=25, S70=4784416(=0x490120 → idx73, row1, col32), S78=1, S4C=0, S98=3, D56=2, D58=2, D36f=1, anchor=9724, K=150733, w0=34, D0=9675, same_gen=true`。

**桶号（T2 的 score 直读，权威）**：`32→score30, 33→score30, 34→score30(u32=2), 73→score31, 74→score31`。
`T[0]=T[1]=9675`（`T2.base−round(K·s16/65536)`：9712−37、9733−58 都=9675）⇒ δ=anchor−T=49，`score=floor((Δ+9675−9724+31·34)·63161284/2^31)` 逐格得 30/30/31/31，与 T2 score 一致。

**加权桶和（只计 u32≤1，LUT {0→4,1→2}；`0x380708 cmp #1; b.hi skip` 把 34 的 u32=2 剔掉）**（按顶边 13×7 窗 (21,0,13,7)）：

| 桶 | accepted 节点 | 和 |
|---|---|---:|
| B21 | 31 (s16=−121,u=1) | 2 |
| B26 | 72 (s16=−41,u=1) | 2 |
| **B30** | **32 (16,u=0)、33 (12,u=0)** | **8** |
| **B31** | **73 (25,u=0)、74 (29,u=0)** | **8** |

**list 合并（`0x37FAB0`，w22=32）**：`0x37FAE4 w22=16`；arg3=0（A4=0 常态）→ 跳过 total_w 支；`0x37FB30–38` `W02[1].bit2=0` → `w22<<=1` = **32**（即使 arg3≠0：total_w=20 → 2·max(16,round(20/8))=32，同值）。扫描：B21 单桶和 2<32 → 丢；B26 同理 → 丢；**B30+B31 相邻 run 和 8+8=16<32 → 丢**；→ **合并 count=0** → `0x37FE94 cbnz w7` 不取 → **`0x37FE98 flag=0`** → 0x37FE9C–0x37FEDC **fallback：每个非空桶各成一条 entry（+0/+8/+0x10 都指桶自身，sum=桶和）** → list = [B21, B26, B30, B31]（升序；count=4；flag=0）。**这一步在 trim 之前就跳到 0x37FE94，A8/AC trim 不执行。**
（窗口为 ◇：e1rec7 的 D45 没采。用同法枚举，`(20,0,13,7)` 给 {21:2,26:2,30:4,31:4}、`(21,0,13,7)` 给上表；两者 fallback 的 last 都是 B31 → 73 ✓。`(22,0,13,7)` 多出 B59=6 → fallback last=B59 → 会选 59 → 与观测不符 ⇒ 窗口 col0≤21。）

**两条 mode 的结局（对照）**：

| mode | 路径 | 选中桶 | 0x380170 桶内 | S14/S30 | 闸① |
|---|---|---|---|---|---|
| **0（zone1，D36f=1）** | 0x37F508 → 0x37F5C4 last | **B31** | 73（或74）→ 73 | **73 / 25** | 挂（S4C=0，S98=3）✔ 观测 |
| 2（zone0） | default → **A1** → 0x37F5E0 → 0x37F420 argmin | **B30**（d=0） | 32 或 33 | 32/16 或 33/12 | **过**（d=1 的 B31 会被 argmin 甩掉） |

⇒ **S14=73 反推（在 list 含 B30、count≥2 的前提下）：winning record 的 pick 是 mode0 ⇒ 来自 zone1**（A1 在位时 zone0 mode2 → B30 → 32/33，出不了 73）。**JSON 没有 out+0x85/86（zone/pass）也没有 S+0x7C，所以「胜者是 zone1」是 ◇ 反推**；与 out-record 选择树在 both-main 时默认偏 zone1（0x382984 / 0x382908）相容。
**不能完全排除的其它早退（同为「A1 没上路径」，不改变结论）**：① 该 zone 的 list `count==1` → 0x37F4FC 直接 entry0（若那条 entry 恰是 B31 → 73）；② 若 w22 不是 32 而是 16（bit2=1）之类，30/31 会并成一条、rep=B31（`>` 严格、平局保留 31），mode2 的 argmin 也到不了 B30（本窗 w22=32 → 走 fallback，不走这条路）。要区分只需同拍读 `S+0x7C`（zone）/`out+0x85/86` 与 `[sp+0x114]`（4 条 record 的 mode）——这三样 e1rec7 都没采。**无论哪条，「A1 已执行却选了 73」都不成立。**
⇒ 旧文「e1rec7 = flag=0 → 0x37F530 max-sum 平局 → 大桶 B31 → 73」**结论碰巧对，机制不对**：它把 `mode0 → last` 的结果当成了 `max-sum` 的结果。**max-sum 与 mode0 都会得到 73，所以 e1rec7 的结果根本不能区分「A1 在不在」。**

---

## 4. 对前面结论的影响（修正表）

| 旧结论（出处） | 本轮判定 |
|---|---|
| `hit_rate_model`「◇ A1 时间线：e1rec7 23:22 还是 max-sum；e1e 23:26 已是 A1；A1 在 23:22→23:26 之间装」 | **撤回**。e1rec7 与 A1 在位相容；无时间线证据。A1 的 S6 部署（22:52，读回 `2f000014` ✓）不变。 |
| `hit_rate_model` / `zero_line §4.2`「A1 必需；e1rec7 是 live 反例」 | **限定**：A1 只在「胜出 record 的 mode==2」时必需。D56=2∧D36f=1 时 zone1=mode0，A1 对它无效。「A1 必需」不能无条件说。 |
| `zero_line §4.2`「无 A1 就掉 max-sum；e1rec7 实锤」 | **撤回机制**：e1rec7 是 mode0 last，不是 max-sum；flag=0 只是 merge count=0 的 fallback 标志，没被读。 |
| `outrecord_select §5`「A1 对 zone1(mode0) 无效；A1 单打不能解决 zone1 大 s16，必须 A2 打头」 | **成立且被加强**（它已写 mode 门，后来的报告没接上）。 |
| `zero_line`「A1 在 + δ≈0 → argmin → 桶30」/ `hit_rate`「P(pick good\|A1=1)~0.8–1，e1e 1/1」 | **加前提**：还须 winning record 是 mode2（zone0 或 D36f=0）。D36f=1 时 zone1 的 pick=last，A1 不参与。 |
| `e1e_first_main_sequence`「A1 在 ⇒ 取 abs(bucket−30) 最小；四拍 bucket 30/30/32/31 正是 argmin 行为」 | **数值/序列保留，机制标 ◇→○**：e1e 的 D36f、D45、list 都没采。若 e1e 的胜者也是 zone1/mode0，则「argmin」解释不成立。**不能再用 e1e 作为 A1 生效的成例**。 |
| 「e1e 的 −14 是 A1 的功劳」 | **降级为 ○**。−14 本身是 `S30=ldrsh(P_block+0xC0+2·(0xC36·S80+S14))` 在 idx110 的**直读格值**（事实不变）；「为什么选中 110」的 δ 滑移 + argmin 解释在 mode2 下自洽，但 e1e 的 D36f 未采 → 待验。**若 e1e 的 D36f=1 且胜者 zone1**：要让它选到桶30，需要 list 的 last（最高桶）恰为 30；在 133 拍 δ=−203 时 −14 的 bucket=36——除非该桶被合并/裁掉，否则 mode0-last 会选 ≥36 的桶。这需要 e1e 的 list（未采）才能裁。**目前只能说：−14 不依赖 A1 而存在；「A1 使 e1e 成功」不再是已证。** |
| `good_cells_accept_deep`「e1rec7 是 live 直接证明 max-sum（flag=0）不是 argmin」 | **撤回**：e1rec7 的 73 是 mode0 last；不能证明 flag/bit6 或 A1 状态。 |
| `zero_line` §1 桶映射、δ 算术、A1 编码、argmin「对 list rep 桶号」等 | **保留**（本轮复算一致）。 |

---

## 5. 「pick 模型哪里有洞」与下一步判据

**洞（本轮补）**：
- 洞 1：**忘了把 per-(pass,zone) 的 `[sp+0x114]` mode 代进 pick 结论**。`0x37F4E0` 的 mode0/1/3 三条都是 A1 前就早退的路；「A1 必需」的全部反例推理都跳过这一步。
- 洞 2：把「list 的桶号」当成了「accepted 的桶」。实际是 `0x37FAB0` 的 run-merge（w22=32）→ count=0 时是 **fallback all buckets**（flag=0）；若 merge 非空则 entry 的 rep 桶号可能不是你要的桶（如 run 30+31 在 w22=16 时 rep=B31：因为 `>` 严格、平局保留先见到的 31；但本窗 w22=32 下直接 fallback，不经过 rep）。
- 洞 3：`flag=0` 的语义搞反了（它不是「A1 没走到」；是 `count==0` fallback 的标志；default 支里才读它，mode0 不读）。
- 洞 4（潜在，非本例）：即使 mode2，argmin 是**对 list entry 的 rep 桶号**；若 merge 把 30/31 并成 rep=31 的单条，A1 也到不了 30。本窗 w22=32 → 直接 fallback（不存在 rep），所以本例不是这个。

**下一步（0 改，只读；比任何补丁都值）**：
1. 同拍读 **`D+0x36f`（0x1_15C893BF）与 `D+0x36e`**、`S+0x7C`（zone）或 `out+0x85/86`（pass/zone）、`[sp+0x114]`（4 条 record 的 mode 各是什么）。
2. 同拍读 `[list+0x7a0/7a1]`、list 各 entry 的 rep 桶号（`entry+8 → rep+0x10`）与桶和（`entry+0x18`）。
3. 若仍想验证「A1 是否起过作用」：**先看胜者是不是 zone0（mode2）**；只对 mode2 的 record 谈 argmin。要拉 zone1 进 argmin，只能用 **A2**（`0x380898: e0eb68b9 → 40008052`，`ldr w0,[sp,#0x28e8]`→`mov w0,#2`）把 4 条 record 的 mode 都强制 2；A1+A2 后 0x37F524 才在 zone1 上执行。
4. 若要补 e1e 的 −14 因果：同拍 `D36f` + `D45..4C`（zone rect）+ list；否则「−14 靠 A1」维持 ○。

---

## 6. 自检

- 只新建本文件；未改其它文件；未连相机、未跑 QEMU/stage/apply。
- 反汇编核实（本轮）：`0x37F508/0x37F510/0x37F524/0x37F528/0x37F52c/0x37F5c4/0x37F5e0/0x37f420`（`0x37F47C–0x37F490` 的 subs/cneg/csel 严格 `<` 换、平局取后）；`0x381F34–0x381F44`、`0x382378–0x38237C`、`0x382090`、`0x382110`、`0x380898`、`0x3808a0`；`0x37FB30–0x37FB38`（w22）、`0x37FE04/0x37FE94/0x37FE98`（flag）、`0x37FE9C–0x37FEDC`（fallback）、`0x37FCAC`（count≤1 跳 trim）。
- 算术复算：`T[0]=T[1]=9675`（9712−round(150733·16/65536)、9733−round(150733·25/65536)）；δ=49；score 30/30/31/31；加权和 B30=8、B31=8（34 u32=2 被剔）；w22=32；merge→count=0；fallback list=[21,26,30,31]；argmin→B30；last→B31→73→S30=25。
- 未裁/未采（○）：e1rec7 D45..4C（窗口是反推 ◇）、out+0x85/86 与 S+0x7C、list count/flag/桶号、`[sp+0x114]`、e1e 的 D36f/D45/P-block dump、W02[1] 在 23:22 同拍（用 13:37 直读 + EEP-static 推断）。
