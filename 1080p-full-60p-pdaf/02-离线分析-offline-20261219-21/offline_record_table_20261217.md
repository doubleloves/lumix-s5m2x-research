# round11 · record 表全解 + #1/#2 差异归因（离线）

> 2026-12-17｜子代理 `record-table`｜**全程只读离线**：未连相机、未跑 stage/apply、未写 NAND。
> 只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）、`work/s9port/probe/v95cg/{NOTES.md,README_v95cg.md,build_v95cg.json}`、`work/round11/{cg60e_console_h0.json,cg60e_console_h1.json,cg60e_rec_only_h1.json,cg60e_rec_only2_h1.json,pdmulti_60p_cg60e.txt,cand_target_review.md,invalid_s16_deep.md,offline_v6open_analysis_20261217.md,chain_master_20261216.md}` 等。**只写本文件**。
> 地址口径：**file** = 镜像偏移；VA=file+`0x1_1CA36000`；PA=VA+`0x3_00000000`。`S=0x1_15C893D8`、`P_cur=0x1_0FDF8998`、环槽 `R=[S+0xC0]`、环基 `0x1_0FD61E18`、stride `0x96B8`。
> 证据级：**◆ 证实**（逐指令/JSON 直读）｜**◇ 推断**（控制流+读数自洽）｜**○ 待证**（缺 live 值）。
> 本轮新增（只用 capstone 读码）：两条链逐指令复核——`0x380560`→候选 record 的 score 读点、`0x381D90/0x380FB0`→out record（栈）的 s16 写点——**两套 record 的切分**；`0x37D310`/`0x37C400` 写者/初值/何时运行；`0x37DCD0` commit→fill 的 dedup。

---

## 0. 一页纸（先看这 16 条）

1. **◆ 0x3806EC 读的 `record+0xC` 不是 s16，是 fill score（u16）**。候选 16B record：`+0` col、`+1` row、`+2` idx(u16)、`+4` base(s32)、`+8` base 副本(s32)、`+0xC/+0xE` score(u16×2)。`0x3806EC ldrh w2,[x1,#0x14]`（x1=R+16·(0x30B·arg10+idx)）；写点 `0x37C9E4/E8 strh w0,[x3,#0x14/#0x16]`（x3=R+16·…）。
2. **◆ s16 是另一个字段**：int16，在 `block+0x10` = `P_cur+0xC0` = `R+0x6290`（face1 `+0x186C`）；`record+4/+8` 是 `base = T[row] + ((K·s16+0x8000)>>16)`（s32，饱和 ±2^31），不是 s16 本身。
3. **◆ 0x381160 的返回也不写候选 `record+0xC`**：`0x38116C str w0,[x1,#8]` 的 x1=`[sp+0x190]`=**out record+4**（0x388310 栈上 `out=sp+0xa8` 的 4 条 out record 之一，每条 0x1C）。它写的是 **out record+0xC**（=S+74，0x37DF60 的目标结果）；`0x381150 ldr w0,[x1]` 读的是**候选 record+0** 的 word 并写到 out+8（=S+70）。**「record+0xC=s16」是把两套 record 混为一谈。**
4. **◆ 两套 record 对照**：候选 record＝扫描/评分用、16B、常驻环槽 R；out record＝每 Y1 在 0x388310 栈上重建、4 条×0x1C：`+4 code / +8 候选 word / +0xC target / +0x10 u32`。out 的 `+0xC` 初值 `0xFF800000` 是 **32-bit target 哨兵**；候选 `record+0xC` 初值是 **0x00FF=255**（不是 0x7FFF、不是 0）。
5. **◆ 候选 record 只有两处写者**：**0x37D310**（AF 上下文初始化：全 16 槽，score=0xFF、base=0xFF800000；caller 0x357b80∈0x357a10）与 **0x37C400**（fill；唯一 caller 0x37DCD0 commit ← 0x377c18）。fill 每次先把 779×2 条全部 reset 为 0xFF/0xFF800000，再对 **block ROI 行** 且 **s16≠0x7FFF** 的格算 base+score 写入；**s16==0x7FFF → 不写 → 留 0xFF**。**没有任何 per-Y1 / re-arm 的 record 清零**（除这两处外未找到第三写者）。
6. **◆ 过滤等价**：`0x3806F0 cmp #0x3c / 0x3806F4 b.hi`（u16 无符号）=「该格在最近一次 fill 没被写」=「fill 时 s16==0x7FFF（或不在 ROI）」。**不是 s16 门、不存在“负数被当大数”**：s16 的 invalid 判定是 signed `ldrsh …; cmp #0x7fff`（0x37CA04–0C），负 s16 合法；score 一旦写过必被 clamp 到 0..60，所以 score 门只区分 fill / 未 fill。
7. **◆ #1 的账**：`scan 81480 = 420×194`、`accept 5460 = 420×13`、`skip_score 76020 = 420×181`、`skip_u32=0`；`pick_nn=420=1/Y1`、`pick_null=1260=3/Y1`；`s16_n=420=1/Y1`；`call=420`；`s78=0×420`（main/code0）；`e390=480`。
8. **◆ #2 的账**：`scan 81674 = 421×194`、`skip_score=81674=421×194`、`accept=0`；`pick_null=1684=4/Y1`、`code5=1684`；`s16_n=0`、`call=0`、`s78=5×421`；`e390=481`。
9. **◆ 由 7/8**：两轮扫描几何相同（194/Y1）；**变的是“这 194 个中心里有几个 `record+0xC` 被 fill 过”：13 → 0**。且 #1 的 13/Y1 在 420 拍里**完全恒定** ⇒ 这 420 拍里 record 表没有变过（若中途 refill，计数不会恰好 420×13），与同窗 `GATE=0` 自洽。
10. **◆ 排除项**：`skip_u32=0`（两轮都未走到 u32 门，不是 u32 墙）；**D0 不是原因**（#1 内 D0 从 ~41900 被驱到 9822 时 accept 仍 13/Y1；静态上 D0 不进候选扫描，只在候选产生后比距离；进 fill 的 score anchor 也只改 0..60 内的分值，不改变 fill 与否）；**state0→8 不是上游**（state8 是 s78=5→FSM 扫掠的果，v6open 已证；#1 是 state0+main）。
11. **◇ 最可能归因**：#1 吃的是 **开录前最近一次 fill**（preview 段 22:33–22:36:39 的 PBLM 门输出；console 窗 22:31–22:32 已见 `w27p=17,162,477→nb7c=26`）；录中 `GATE=0`，表冻结 → 每 Y1 同样 13 accept。停录后 1.5 分钟 preview 里 PBLM 门又跑，新的 snapshot/fill（或新槽）把 record 表写成全 invalid（s16=0x7FFF→0xFF）→ #2 全 skip_score。**变的是“候选 record 表的最近一次 fill 结果”（或当前环槽），不是 D0/state/u32。**
12. **◇ 三条可判别的子机制（先验排序）**：(a) 同槽被 0x37C400 重新 fill 成全 invalid；(b) `[S+0xC0]` 换到另一个从未 fill 的环槽（16 槽初值 0xFF）；(c) 0x37D310 全表 re-init（唯一 caller 0x357b80∈AF 上下文初始化；无用户动作，先验低）。**看 `[S+0xC0]` 与 record score 直方图即可三分。**
13. **◇ 数值巧合（○未证）**：console 窗 `nb7c=26`；`26÷2=13=accept/Y1`。若 26 个 plane0-valid 元素落在 13 格、每格 2 phase 有效，正好给出 13 个 s16≠0x7FFF 的格 —— 与「#1 的 13 个 filled record 来自 preview 门输出」一致。**不据此定论。**
14. **○ 未证/边界**：没有 live `S+0xC0`、没有 record/s16 直读、没有 0x37C400 调用计数；所以“1.5 分钟里 fill 发生了 / 是哪个 preview 帧给的 13”是控制流+读数自洽（◇），下一枪直读才能钉死。
15. **◆ 口径更正**：旧文 `0x37C41C w1=0xff00ff → record+0xC 低 u16 = 0xFF00` 应为 **0x00FF**（w1=0x00FF00FF，LE 字节 `FF 00 FF 00` → 两个 u16 都 =0x00FF=255；`0x37D310` 也写 `strh w0=0xff,[x19+0xc]`）。**record 表从不出现 0x7FFF**；0x7FFF 只在 s16 表（0x37A7EC 写 / 0x37CA08 判）。
16. **◆ 0x380540 不是函数**：是 4 个 qword 字面量（`0x1_1DF36C58 / 0x1_1DF36C00 / 0x1_15C0C1E0(ctx) / 0`，0x380540..0x38055F），**0x380560 才是函数起点**；没有“0x380540 初始化”。

---

## 1. 两套 “record” 必须分开（这是本轮核心）

| 项 | **候选 record**（0x380560 扫描/评分用） | **out record**（0x381D90/0x380FB0 的结果表） |
|---|---|---|
| 位置 | 环槽内：`R+8 + 16·(0x30B·arg10+idx)`；`R=[S+0xC0]` | `0x388310` 栈：`out=sp+0xa8`；4 条×0x1C：`out + 0x38·pass + 0x1C·zone` |
| 大小/条数 | 16B × 779 × 2 face | 0x1C × 4（2 趟×2 zone） |
| `+0` | u8 col (+1 row, +2 u16 idx) → word `col|row<<8|idx<<16` | `+4` u32 code（0..6；init 6） |
| s16/base | `+4` s32 base，`+8` s32 base 副本 | `+8` = 候选 record+0 word（0x381154）→ S+70 |
| 结果/分 | `+0xC/+0xE` u16 **score**（0..60；未 fill=0x00FF） | `+0xC` s32 **target**（0x37DF60 返回；init 0xFF800000）→ S+74；`+0x10` u32（0x381190 写；init 3；源=block+0x1254 处 u32，消费者未追） |
| 初值 | base 0xFF800000；score 0x00FF | +4=6、+8=0x030B1329、+0xC=0xFF800000、+0x10=3、+0x80=6 |
| 写者 | 0x37D310（init）；0x37C400（fill） | 0x381D90 的 init + 0x381D90/0x380FB0 |
| 读者 | 0x3806EC（score）、0x381150（+0 word）、0x37DF60（+4 base）；u32 gate 读 block 表 | 0x3884f0 起 main：`S+70=out+R+8`、`S+74=out+R+0xC`（0x388524–538）；0x3825D0 写 out+0x80 |

**证据链（逐指令）**

- out 指针：`0x3883b0 add x2,sp,#0xa8` → `0x3883fc bl 0x381d90`；`0x381d90` 把 `x28=out`；`0x3820a4-0x3820a8 umaddl x2,w2=0x1c,w26(zone),pass*0x38+4; add x2,x25(out),x2` → **x2=out record+4**；`0x382114 str x2,[sp,#0x30]` → 作为第 7 个栈参给 `0x380fb0`（`0x382144 bl 0x380fb0`）；在 `0x380fb0` 的帧里 `[sp+0x190]` = 该栈参（`0x381034 ldr x0,[sp,#0x190]`）。⇒ `[sp+0x190]=out record+4`。
- `0x381140`: `x1=[sp+0xb8]`（0x380560 返回的候选指针 = 候选 record 基址）；`x2=[sp+0x190]`；`0x381150 ldr w0,[x1]` = 候选 **record+0** → `0x381154 str w0,[x2,#4]` = out record+8（=S+70）。
- `0x381160 bl 0x37DF60` → `0x38116c str w0,[x1,#8]`（x1=[sp+0x190]=out+4）→ **out record+0xC**；`0x381170 ldrh w1,[x1,#6]`（=out+0xA=0x30B）+ `0x381190 str w0,[x1,#0xc]` → out record+0x10 = `*(u32*)(block(arg10)+0x1254)`（0x6890/0x18/0x61b 地址算术：R+4·(0x61B·arg10+0x30B)+0x68A8 = block+0x1254）。
- 消费：`0x3884f0`: `x1=sp+0xb0(=out+8)`、`x3=sp+0xb4(=out+0xC)`；`0x388524 ldr w1,[x1,x0]`、`0x388528 ldr w28,[x3,x0]`；`0x388538 stp w1,w28,[S+0x70]`（`x0`=0x38·pass+0x1C·zone，来自 out+0x85/+0x86）→ **S+70=out+8，S+74=out+0xC**。
- 所以 **「0x381160 返回 → record+0xC」** 是对 out record 成立的；但 **0x3806EC 读的 `record+0xC` 是候选 record**，两者地址/对象不同。

---

## 2. 地址公式（落绝对地址）

```
S            = 0x1_15C893D8
S+0xC0       = 0x1_15C89498   ; u64 指针 R（0x38953c-544: bl 0x37de40 → str x0,[S+0xC0]）
R            = [S+0xC0] = 0x1_0FD61E18 + slot*0x96B8,  slot=0..15
               slot = (R - 0x1_0FD61E18) / 0x96B8     ; 例：R=0x1_0FDDC570 → slot 13

候选 record，face f∈{0,1}：
   base_f = R + 8 + f*0x30B0            ; f0=R+8, f1=R+0x30B8
   rec(f,idx) = base_f + 16*idx         ; idx = row*41 + col (0..778)
   score_f(idx) = *(u16*)(R + 0x14 + f*0x30B0 + 16*idx)
   base_f(idx)  = *(s32*)(R + 0x0C + f*0x30B0 + 16*idx)   (与 +0x10 处同值：record+8)
   word_f(idx)  = *(u32*)(R + 0x08 + f*0x30B0 + 16*idx)   ; col/row/idx

环槽内其它（配合读）：
   R+0x616C  T[19]        R+0x61B8 K          R+0x61CC anchor(=ctx+0x38 @commit)
   R+0x61D0  P_obj(0x3498) → block0=R+0x6280, block1=R+0x7AEC
   block0: s16=R+0x6290+2*idx, u32=R+0x68A8+4*idx
   block1: s16=R+0x7AFC+2*idx, u32=R+0x8114+4*idx
   R+0x9668  rowOff 缓存（4B/row）
```

**推导（◆）**
- 0x380560 入口：`x25=arg0`；`0x38059c add x0,x0,#8`（x0=x25+0x30b0·arg10）→ [sp+0xb8]；`0x3806e0–e8 x1=x25+16·(0x30B·arg10+idx)`；`0x3806ec ldrh w2,[x1,#0x14]` → 与 `x25+8+16k+0xC` 同一地址。
- `0x38064c add x2,x25,#6,lsl#12` → [sp+0xa8]=x25+0x6000；`0x3806f8–708 x0=[sp+0xa8]+(0x61b·arg10+idx)*4+0x8a8` = **x25+0x68a8+0x186C·arg10** = `block(arg10)+0x628`。
- 0x381d90 的 arg0 来自 `0x3883f8 ldr x0,[x21,#0xc0]`（x21=S）→ `[S+0xC0]=R`；`0x381d90` 原样转给 `0x380fb0` → `0x380560` 的 x0。⇒ **x25=R**（不是 PD_CTX[6]：`PD_CTX[6]=0x1_15C77550` 的 block0 `0x15C823FC` 是 **source 块**；环槽里的是它的副本 `R+0x6280`，别混淆）。
- face 与 arg10：fill 的 `w28=0/1` → record 表偏移 `w28*0x30B0`、s16 偏移 `w28*0xC36`（0x37C7C8/0x37C7C0）⇒ **block0=face0、block1=face1**；`arg10` 是描述符选的块号（`S+A4=0→block0`，本窗两轮都 `S+A4=0`）。

---

## 3. 写者 / 初值 / 什么时候被清

### 3.1 候选 record 字段与初值（◆）

| off | size | 字段 | 写者 | 初值 |
|---|---|---|---|---|
| +0 | u8 | col | 0x37D310 | idx 循环写 |
| +1 | u8 | row | 0x37D310 | 同上 |
| +2 | u16 | idx=row*41+col | 0x37D310 | 同上 |
| +3 | u8 | （未写，填充/保留） | — | — |
| +4 | s32 | base = T[row]+((K·s16+0x8000)>>16) | 0x37C400 | 0xFF800000 |
| +8 | s32 | base 副本（同值） | 0x37C400 | 0xFF800000 |
| +0xC | u16 | **score** | 0x37C400 | **0x00FF** |
| +0xE | u16 | score 副本 | 0x37C400 | **0x00FF** |

- 0x37C400 的 reset 循环 `0x37C440–0x37C470`：`x0=x21+0xC`；`stp w2,w2,[x0]`（w2=-0x800000）→ record+4/+8；`str w1,[x0,#8]`（w1=0x00ff00ff）→ record+0xC/+0xE 两个 u16 都=0x00FF。两段各 0x30B0 B（x21+0xC..+0x30BC、+0x30BC..+0x616C）。
- 0x37D310 的初始化（`0x37D3c8–0x37d3d8`）：`strh #0xff,[x19,#0xc]`、`strh #0xff,[x19,#0xe]`、`stp w26,w26,[x19,#4]`（w26=0xFF800000）。
- **0x37D310 的调用**：`0x357b80 bl 0x37d310`（在 AF 上下文初始化 0x357a10 内；0x357a10 的 BL 只有 0x4acdc8 一处）。0x37D310 会把 slot0 的整张 record（含 score=0xFF）`memcpy` 到其余 15 槽（0x37D404–0x37d43c），并把 16×0x96B8 环、8×0x3498 的 arr2 清掉。**没有别的调用点** ⇒ 它不是“每 Y1/每次 re-arm”跑的。
- 无第三写者（在 0x37D310 / 0x37C400 之外未找到写 record+0xC 的指令；按 0x37D310/0x37C400 的指针流逐条核）。

### 3.2 0x37C400 (fill) 做什么、何时跑（◆）

- 入口：`x22=arg0=P_cur`、`x21=arg1=R`（唯一 caller `0x37ddc0 bl 0x37c400`，参数 `x0=P`、`x1=R`；`0x37ddb8 add x1,x22,x19` 后 x19 已是匹配槽偏移，即 `R`）。
- 先 reset 全表（§3.1），再算 `K=Rc…`（`0x37C520–0x37C560`）、`T[19]`（读行码 P_cur+0xC+4i、锚点 P+0x7C/0x80/0x84）、`K`、`R+0x61B8`、anchor `R+0x61CC` 等。
- 逐 face f=0,1（w28），逐行 r ∈ block ROI 行范围（`0x37C47c ldrb [R+0x6169]`, `+0x616b`；`0x37C7d0` 起行循环），逐格 idx：
  - `0x37CA04 ldrsh w17,[P_cur+0xC0+2·(f·0xC36+idx)]`；
  - `=== 0x7FFF`（`cmp w17,w16`，w16=0x7fff）→ **跳过**（0x37CA0C b.ne → 走 0x37C97C；相等则留 init）；
  - `≠0x7FFF` → 算 `w17 = T[row] + ((K·s16 + 0x8000)>>16)`（0x37C97C–0x37C998，饱和 ±2^31）；写 `+4/+8`（0x37C9A8→+0x10、0x37C9B0→+0xC；与 C 结构对照是 record+8/record+4）；再算 score。
  - score：`0x37C9B8–0x37C9E8`：`w = (base − [R+0x61CC] + w24)`，`(w*s8)>>31`，clamp `0..0x3C`，写 `record+0xC/+0xE`。⇒ **写过就一定是 0..60**（`csel ≤0x3c→w7=0x3c`，`csel ≥0→wzr`），所以 `>0x3C` 只会是未 fill 的 0x00FF。
- 何时调用：`0x37DCD0` **commit**（`0x37DCD0` 唯一 caller `0x377c18`，在事件泵 0x376940 的 switch 里）。事件泵流程（◆）：`0x376fe4 bl 0x37d5c0`（建 P）→ `0x376ff0 ldr x0,[0x1_15C21A70]`（Punit[0]=P_cur）→ `0x376ff8 ldr x1,[x0,#0xA0]` → `cbz x1,0x377c10`（**P_cur+0xA0==0**）→ `0x377c18 bl 0x37dcd0`（x0=P_cur）。入口 `0x37DCE0–0x37DCE8`：`w6=[P_cur+0xAC]` 与全局 `*0x1_0FA3B424` 相等 → **直接 return（dedup）**；不等才查/建环槽（按 key `[P+0x6C]` 找 16 槽，0x37DE40），copy ROI、`bl 0x37C400`、`memcpy(P_cur→R+0x61D0,0x3498)`、`byte[slot]=1`（0x37DDF8）。⇒ **fill 是“新快照 key commit”触发，不是每 Y1、不是每帧**。
- 推论：**record 表的内容 = 最近一次 commit/fill 时的 s16 快照**；若之后没有新 commit，它保持不变（哪怕 block/s16 后来变了）。

### 3.3 “清成 0x7FFF”到底发生在哪

- **record 表不会写 0x7FFF**。
- `0x7FFF` 是 **s16** 的 invalid 哨兵：`0x37A7EC strh w3,[x1,#4]`（w3=0x7FFF，stage B invalid 支 0x37A7D4；同时 `u32=3` 写 block+0x628）；valid 支 `0x37AB80 strh w0,[x3,#4]`。读写点：`block+0x10` = `P_cur+0xC0` = `R+0x6290`。
- stage B invalid 判据（invalid_s16_deep §2.1 已逐条）：`inv = (w14==0 ∧ R>2) ∨ (w11==0) ∨ (w11==1 ∧ R≠0) ∨ (w3==0)`；`w11` = 4 phase 中 plane0≠0x7FFF 的个数。60p 正常时 `w11==0` 占绝大多数 → s16=0x7FFF **是常态**；**能出现 13 个 s16≠0x7FFF 的格是“稀有事件”**（与 `nb7c=26 / w27p=17.16M` 的量级一致）。
- 因此 `skip_score=100%` 不是“表被清成 0x7FFF”，而是 **“该 record 的 score 仍=0x00FF（从未 fill / 上一次 fill 时 s16 全 invalid）”**。

---

## 4. #1 accept 5460 vs #2 skip_score 100%：归因

### 4.1 账（◆，直接由两个 JSON 字段算出）

| 量 | #1（22:36，8 s） | #2（22:39，8 s） | 每 Y1 |
|---|---:|---:|---:|
| y1_n | 420 | 421 | 1 |
| e390_n | 480 | 481 | — |
| scan_total | 81480 | 81674 | **194** |
| skip_score | 76020 (93.3%) | 81674 (100%) | 181 / 194 |
| skip_u32 | 0 | 0 | 0 |
| accept | **5460 (6.7%)** | **0** | **13 / 0** |
| pick_nn / pick_null | 420 / 1260 | 0 / 1684 | 1/3 ; 0/4 |
| code5 | 1260 | 1684 | 3 ; 4 |
| n1a8_nn / n1a8_null | 420 / 1260 | 0 / 1684 | 1/3 ; 0/4 |
| s16_n (0x381160 调用数，非 s16 值) | 420 | 0 | 1 ; 0 |
| call_n (0x389be0) | 420 | 0 | 1 ; 0 |
| commit_n (0x383b40) | 0 | 0 | — |
| s78 主桶 | **0×420**（main/code0） | **5×421**（code5） | — |
| state 主桶 | 0×420 | 8×421 | — |
| s98 / sb8 / s8c / s4c / sa4 | 3 / 1 / 6（S+8C=5） / 0 / 0 | 同左 | — |
| GATE w27p/g3p/vap/vcp/v6e/patb/nb7c | 全 0 | 全 0 | — |

- `accept=13×420`、`skip_score=181×420` 恰好整除 → **每 Y1 的 194 个中心里恰好 13 个 filled**，整个 8 s 窗口没变过。
- `pick` 总数 = `pick_nn+pick_null` = 1680 = 4×420（#2 1684=4×421）⇒ **每个 Y1 4 次 0x380560 调用**（4 个 out record 评测）。#1 只有 1 个 call 选到候选（pick_nn=1/Y1）→ 走 `0x381140→0x381160`（s16_n=1/Y1）→ code0 main。
- #2 4 个 call 全 NULL（pick_null=4/Y1）→ `0x3810D8 cbz → 0x381904 code5`（`0x3811A8→0x381A0C→0x381904` 的另一支也 NULL）→ out+0x80=5 → S+78=5 → state8（果）。

### 4.2 静态排除的“候选变量”

| 候选“变了的量” | 判 | 依据 |
|---|---|---|
| **record 表**（score/fill 状态） | **◆ 是它（直接原因）** | accept=0 要求 194 个中心的 `record+0xC` 全 >0x3C；初值/未 fill 恰为 0x00FF ⇒ record 表在 #2 是“未 fill”态。**要变，必须有 0x37C400 fill 或 0x37D310 init、或换槽**。 |
| D0（41900→9822） | **◆ 不是** | #1 内 accept 恒 13/Y1 而 D0 全程移动；静态：D0 不进 0x380560/0x380708；只在候选产生后比 nearer（0x382708）、及 fill 的 score anchor（R+0x61CC=ctx+0x38，只改 0..60 分值不改变 fill 与否）。 |
| u32 状态（block+0x628） | **◆ 不是** | `skip_u32=0` 两轮；`>1` 门从未触发。 |
| state 0→8 | **◇ 果不是因** | state8 是 `s78=5` 的 FSM 扫掠结果（v6open run2 已证：state 2→6→8 在 s78=5 之后）；#1 主体是 state0+main；state 不写 record 表。 |
| s78（0→5） | **果** | out+0x80 由 0x3825D0 写；s78=5 是 4 个 out record 全 code5 的结果。 |
| scan 几何 / zone | **◆ 不是** | 两轮 194/Y1 一致；D58/D56 同；S+A4=0 同（block0）。 |
| `skip_u32` 背后的 block u32 | ○ 未直读，但 skip_u32=0 已把它排除在“过滤”之外 | 若 u32 全 bad 也会先被 skip_score 截住（score 门在前）。 |

**结论（◆）**：**唯一与 accept 0↔5460 直接对应的是候选 record 的 score 值（即最近一次 fill 的 s16 有效格数）：#1 有 13 个 filled、#2 为 0。** 其余量要么静态无通路（D0）、要么是果（state/s78）、要么没被走到（u32）。

### 4.3 1.5 分钟里“什么变了”的候选解释（◇）

**主解释 S1（先验最高）：表是 preview 段 fill 的残留，录中冻结；停录 1.5 min preview 的新 fill 把它写成全 invalid。**

- 事实（◆）：两次 rec 窗内 `GATE 7 站=0` ⇒ 录窗内没有 PBLM 门产出（而 22:31–22:32 的 preview 窗有 `w27p=17,162,477 → nb7c=26`，证明 preview 时会跑 0x714820 门）。
- 事实（◆）：#1 的 13/Y1 全程恒定 ⇒ 8 s 内没有发生会改变表内容的 fill。
- 事实（◆）：#2 的 194/Y1 全 skip_score ⇒ 表是“全未 fill”。
- 推论（◇）：#1 的 13 个 filled = 开录前最近一次 preview 输出的 s16（由 PBLM 门的 26 个 nb7c → stage B 产出）→ 录前某次 commit 的 fill 写入；#2 之前 1.5 min 的 preview 又跑了门、又 commit/fill 了一次，新 s16 全 invalid（或没及格）→ 全 0x00FF → skip_score 100%。
- 数字旁证（○）：`26 nb7c ÷ 2 = 13 = accept/Y1`（若 13 格×2 phase）。
- 另一条辅助：`e390=480 而 y1=420`（差 60，两轮同）；y1 率从 preview 的 11.7/s → 录中 52.5/s（4.5×）——录中 AF 环跑得快、且没有门调用（全 0）——也支持“录窗内没有新 PD 供料”。

**备选 S2：环槽换了（◇）**
- `[S+0xC0]` 由 0x37DE40 按 key 找 16 槽之一；若 #2 换了另一槽，而该槽 record 表仍是 0x37D310 init（score 全 0xFF）→ 全 skip_score。
- 判别：读 `S+0xC0`（见 §5）。若同槽 → S1；若不同槽 → S2。两轮 S+A4=0（block0）相同，arg10 没变。

**备选 S3：0x37D310 全表 re-init（◇ 低）**
- 唯一 caller 0x357b80（AF 上下文初始化 0x357a10）。若停录/再开会重新走 AF context init，则 16 槽全部回 0xFF。用户说“无别的操作”，且 #1 也是刚开录，先验低。判别：若 S+0xC0 不变、又没看到 0x37C400 的 fill 计数变化，但 score 全 0xFF ⇒ 指向它。

**不能是**：只改 s16 表而不动 record 表——那样 `record+0xC` 还留着 #1 的 13 个 ≤60，accept 不可能掉成 0。所以 **变更必须落在 record 表内容（fill/init）或当前槽指针上**。

### 4.4 与 #1 “main 100%” 的关系（◆/◇）

- main 的条件：4 个 out record 里至少 1 个 code≤1（#1 是 code0，`0x38172c str wzr` 来自 5×3 窗 u32 LUT 和 ≥2·area），这只在 `0x380560` 返回非 NULL 后才可能。
- #1：1/Y1 个 `0x380560` 调用 pick 到候选（pick_nn=420）→ `0x381140→0x381160`（s16_n=420）→ 出 out record code0 → s78=0；其余 3 个调用 pick_null → code5（code5=1260）。**不是“上一次 main 喂的 s16”**：0x37DF60 的返回只写 out record+0xC（→S+74），**不写候选 record+0xC**；最底层 s16 来自 stage B（block+0x10）→ P_cur+0xC0 → fill 写 score。上一次 main 只影响 D0/B0 等下游状态。
- 所以候选供给的“上游”是 **preview 的 PBLM 门→stage B→s16→fill→record** 这条；不是 main 回环。

---

## 5. 下一次该读的字段 / 判据（最小一枪）

> 记：`S+0xC0` 只有 **探针内（Y1 点之后）** 可读；服务模式 S 已复位（旧证 S+0xC0=0）。

### 5.1 探针内（同窗、必须）

| # | 读什么 | 地址/方式 | 判据（if → then） |
|---|---|---|---|
| A | **`S+0xC0`**（u64） | Y1 站 `0x389AF0` 同拍读 `S+0xC0`（或每窗头/尾各一次） | `R` 两轮不同 ⇒ **S2 换槽**；相同 ⇒ S1/S3。`slot=(R-0x1_0FD61E18)/0x96B8` |
| B | **候选 record score 直方图**（block0=arg10=0） | 读 `R+0x14+16·idx` 779 个 u16：`n_le3c / n_ff / n_other`；再读 block1 表 | #1 期望 `n_le3c≈13`（=accept/Y1；若>13 说明部分 filled 未被扫到）；#2 期望 `n_le3c=0`。**若 #2 仍>0 而 accept=0 ⇒ 读点/块号错（查 arg10、S+A4）** |
| C | 同拍 **s16 直方图**（block0+0x10 = `R+0x6290`，779 个 int16） | `n_non7fff` vs `n_7fff` | #1 `n_non7fff≥13`；#2=0 ⇒ stage B invalid（上游）。若 #1 s16 非7fff=0 但 record n_le3c=13 ⇒ 两表不同步/offset 错，要复核 |
| D | **fill 计数** | 在 `0x37C400` 入口（或 0x37DDC0 `bl` 处）加计数；同时记 `[P_cur+0xAC]` 与 `*0x1_0FA3B424` 是否相等 | 录窗内 `fill_cnt=0`、dedup key 相等 ⇒ 表确为冻结（S1）；`fill_cnt>0` 且 s16 全 invalid ⇒ 录中 refill 把表写坏；若 `0x37C400` 从未被调 → 初值 0xFF 来源=0x37D310/换槽 |
| E | **selected word `S+0x70` 直方图**（0x1_15C89448） | 每 Y1 读 u32，看是哪些 (col,row,idx) | #1 若每次同一个/同一小簇（13 个）word ⇒ 固定候选集（表冻结的强证）；若每次变 ⇒ 另有来源 |
| F | block u32 直方图（可选） | block0+0x628 779×u32 | 预期都是 0/1 之外的档位未被走到；`skip_u32=0` 已说明无贡献 |
| G | 现有门账 + **0x37A3FC (stage B) 入口计数** | 装 `0x37A3FC`/0x379AE0 入口计数 | 录中 stage B 是否还在跑；与 `GATE=0` 对读 |

### 5.2 服务模式（同 boot、录后立刻；先有 A 的 R，再 0x48 读）

- 读 `R+8 .. R+0x6168`（2×779×16B）→ 与 B 相同的 histogram；读 `R+0x6290` s16 表、`R+0x68A8` u32 表（同 boot 若 S 未复位）。
- 若服务模式读得到：直接看 **R 是否 #1/#2 同一个 slot**（`sC0` 已由探针在窗内读）。
- 读 `R+0x61CC`（anchor=ctx+0x38 at commit）、`R+0x61B8`（K）、`R+0x616C`（T[19]）以复核 base/score。

### 5.3 预注册判据（一次读回就能分）

1. `R` 同 + `n_le3c` 13→0 + `fill_cnt` 在空闲期+1 ⇒ **S1（preview fill 覆写）**。
2. `R` 不同（slot 变了）⇒ **S2（换槽）**。
3. `R` 同 + `n_le3c` 13→0 + `fill_cnt` 没变 ⇒ **S3（0x37D310 init）或未知写者** → 再查 0x357b80 调用。
4. #1 `n_le3c≠13`（比如 20）⇒ `accept` 只统计被扫到的中心（13 个是在 scan 区域内的）；要按 zone 面积核对。
5. #2 `n_le3c>0` ⇒ 与 skip_score=100% 矛盾 → 先查 `arg10`（S+A4）与 record 表偏移公式（可能读的是另一 face）。
6. 若 `n_le3c` 对但 `n_non7fff`(#2)>0 ⇒ fill 没跑 / s16 不是同一个块 → 查 commit dedup key。

### 5.4 判读小抄

- `record+0xC` 直读：**0x00FF=未 fill**（0x37D310 init 或 fill 跳过）；**0..60=filled**；**0x7FFF 永不出现**（若见 0x7FFF ⇒ 读到了 s16 表，地址错）。
- `skip_score` 高 = 表没 fill 过/上次 fill 全 invalid；`skip_u32` 高 = 表 fill 过但 block u32>1（本两轮没有）。
- `accept=13/Y1` + `GATE=0` ⇒ 表是旧 fill；不要再去 D0/u32/state 找原因。

---

## 6. 证据 / 复算（只读可复跑）

```python
# .venv-mac/bin/python —— 只读 work/compress_pr_app.bin
from capstone import *
b = open('work/compress_pr_app.bin','rb').read()
md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
def dis(a,n=8):
    for i in md.disasm(b[a:a+n*4], a): print(hex(i.address), i.mnemonic, i.op_str)

# (1) 0x3806EC 读 score：x1 = R + 16*(0x30B*arg10+idx); [x1+0x14]
# 0x3806e0 ldr x1,[sp,#0x80]; add x1,x1,x0; add x1,x25,x1,lsl#4; ldrh w2,[x1,#0x14]
# (2) fill 写 score：0x37c9e4 strh w0,[x3,#0x14]; 0x37c9e8 strh w0,[x3,#0x16]
# (3) fill reset：0x37c440 stp w2,w2,[x0] (w2=-0x800000); 0x37c444 str w1,[x0,#8] (w1=0x00ff00ff)
# (4) init 写 score=0xff：0x37d3c8 mov w0,#0xff; 0x37d3cc strh w0,[x19,#0xc]; 0x37d3d0 strh w0,[x19,#0xe]
# (5) 0x38116c 写的是 out record+0xc：0x38116c str w0,[x1,#8]（x1=[sp+0x190]=out+4）
# (6) 0x388538 stp w1,w28,[S+0x70]（S+74=out+0xc=target）
# (7) 0x37c400 唯一 caller 0x37ddc0; 0x37dcd0 唯一 caller 0x377c18; 0x37d310 唯一 caller 0x357b80
```

复算（直接读两个 JSON）：
```
#1: scan 81480 = 420*194; skip 76020=420*181; accept 5460=420*13; pick 420+1260=1680=420*4
#2: scan 81674 = 421*194; skip 81674=421*194; accept 0;              pick 0+1684=1684=421*4
# 每 Y1：194 中心；#1 filled=13；#2 filled=0
# 26 (console h1 nb7c) / 2 = 13 (○)
```

### 附：console 窗（22:31–22:32，preview）关键读数（◆ JSON）
`cg60e_console_h1`：`y1=1283, e390=1476, call=38, commit=38, s16=0`；`scan 248902=1283*194`、`skip_score 248902`、`accept 0`、`pick_null 5132=1283*4`、`code5 5132`；`gate(w27p/g3p/vap/vcp/v6e/patb/nb7c) = (17162477, 39, 39, 37, 26, 11, 26)`（h1−h0）。→ preview 有门产出（w27p 17M、nb7c 26）但**当时 accept 仍 0**；说明那 26 个 nb7c 要么未结成有效 s16、要么还没发生 fill。→ 下一枪的 fill 计数可以验这一点。

---

## 7. 仍然 ○ 的

1. 没有 live `[S+0xC0]`，不知道 #1/#2 是否同槽；没有 record/s16 直读；没有 0x37C400 调用计数 → S1/S2/S3 未分。
2. `nb7c=26` 与 `accept/Y1=13` 的 exact 对应（per-cell 2 phase）○。
3. 录窗内 `GATE=0` 的原因（录时 PBLM 门不跑 vs 其它线程路径）○——不影响“表冻结”推论。
4. `[S+A4]=0` 两轮一致 ⇒ arg10=block0；但 0x380560 的 arg10 是否还有别的来源/是否两 face 都扫过 ○（4 个 0x380560 调用各对应哪个 face/zone，未直采）。
5. score 公式里 `w24/s8`（0x37C564–0x37C5A4 的 u16 配置与定点 scale）的物理含义未解；只确认结果被 clamp 0..60，不影响“filled vs unfilled”。
