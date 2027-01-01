# round11 · slot 切换 / 16 槽生命周期 / 「25 valid → preview s78=5」缺口（离线）

> 2026-12-18｜子代理 `slot-switch-static`｜**全程只读离线**：未连相机、未跑 stage/apply、未写 NAND。
> 只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）与 round11 的 6 份离线报告、`pdmulti_60p_goodprev_rec.txt`、`pdmulti_60p_goodfill_rec.txt`、`nx60_goodprev_rec_h1.json`、`nx60_goodfill_rec_h1.json`。**只写本文件**。
> 地址口径：**file** = 镜像偏移；VA=file+`0x1_1CA36000`；PA=VA+`0x3_00000000`。`S=0x1_15C893D8`、`Punit[0]=0x1_15C21A70`、环基 `0x1_0FD61E18`、stride `0x96B8`。
> 证据级：**◆ 证实**（逐指令 / 直接读数）｜**◇ 推断**（控制流+读数自洽）｜**○ 待证**（缺 live 值）。
> 00:31:45 的 slot4 直读内容（25 valid 的前 16 条）来自 lead 提供的读数；本文件只能对代码与已存 JSON/日志下结论。

---

## 0. 一页纸（先看这 16 条）

1. **◆ `0x37DE40` 是「按 key 回扫 16 槽 → 首匹配有效就返回该槽」**：从 `head=byte[0x1_15C8898C]` 起，按 `head, head−1, …, head−15 (mod 16)` 扫；比 `u32[slot+4] == u32[P+0x6C]`；命中后看 `byte[slot]`：`!=0` 返回 `slot`，`==0` **直接返回 0（不继续扫更老的槽）**。P==0 / 16 槽无 key → 0。
2. **◆ `byte0` 不是 `0x1_15C8898D`**。`byte0` 在**每个槽的 `+0`**（`R_i+0`）；`0x1_15C8898D` 是全局 `cur`（arr2 的 8 槽轮转索引），`0x1_15C8898E` 是 `next`。两者是两套独立的环：**record 16 槽环** vs **arr2 8 槽 P 快照环**。
3. **◆ 换槽的是 push，不是 commit**。`0x37D5C0`（arr2 路）在 `0x37D900–0x37D918` 做 `head=(head+1)&0xF`，在 `0x37D930/0x37D934` 写 `byte0=0, [slot+4]=key`；`0x37DA40`（固定 P_cur 路）在 `0x37DB94–0x37DBEC/0x37DBD4` 同型。**`0x37DCD0` commit 全函数不写 head**，只按 key 找回槽、fill、把该槽 `byte0` 置 1（`0x37DDF8`）。**不存在「commit 一次就换一个槽」的计数关系。**
4. **◆ `head` 只有两处写，都是 push 的 `(head+1)&0xF`**（`0x37D918`、`0x37DBEC`）；找不到清零点（`0x37D310` 不复位 head）→ 初值=加载期 BSS 0，此后只增不清。`head` ∈ 0..15。
5. **◆ slot 数只由 `head`/key 决定，不由「commit 次数」决定**。`S+0xC0` 的两个写点 `0x389544` / `0x38A068` 都是 `0x37DE40(Punit[0])` 的返回值缓存（`0x38953C`/`0x38A064`），每次调用重算。`0x3883F8` 读它进 `0x381D90`。
6. **◆ `4→9` 的严格含义**：`(9−4)=5 ≡ Δhead (mod 16)`；若返回的是最新槽（key 不重时就是 head），即 head 从 4 走到 9 的同余类，**可能是 5、21、37… 次 push**。不是「5 次 commit 用掉 5 个槽」。preview 14.46 s 有 **Y1=1203**、GATE=4812=4×1203；仅这段就有 1203 次 Y1 eval；把 slot4 当成「00:31 前一直不变、且是 00:31:53 之后 eval 用的表」没有依据（◊/○，见 §2.7）。
7. **◆ `0x37D310`**（唯一 caller `0x357B80`∈`0x357A10` AF 上下文初始化）全 16 槽：`byte0=0, byte1=i, key=−1`；779×2 张 record 全 `+4/+8=0xFF800000, +0xC/+0xE=0x00FF`；slot0→1..15 memcpy。**不写 head/cur/next**。
8. **◆ record 两张表紧邻**：表1基址 `R+8`（`779×16=0x30B0`，到 `R+0x30B7`）；**表2基址 `R+0x30B8`**，到 `R+0x6167`；再后是 ROI 4B（`R+0x6168..616B`）、T[19]（`R+0x616C`）、K（`R+0x61B8`）、anchor（`R+0x61CC`）、P_obj（`R+0x61D0`）。
9. **◆ fill 的 reset 从 `R+0xC` 开始**，**不是** `R+8`：两段各 779 次、每次 16B 写 `+4/+8=0xFF800000, +0xC/+0xE=0x00FF`（`0x37C440–0x37C470`）：第一段 `R+0xC..R+0x30B7`（表1 的 `+4..+0xF`），第二段 `R+0x30BC..R+0x6167`（表2 的 `+4..+0xF`）。`col/row/idx`（record `+0..+3`）不复位；ROI 不复位。
10. **◆ 「score≤0x3C」不是质量门，是 fill 标志**：fill 写出的 score 必被 clamp 到 `0..60`（`0x37C9D0..0x37C9DC`）；未 fill 才是 `0x00FF`。所以 25 个 valid 全部 `score≤60` 是定义使然；`0x3806F4 b.hi` 只区分 fill/未 fill。**25 valid 不可能因 score 门被拒。**
11. **◆ `0x381D90` 的 arg 映射（更正 GATE 口径）**：GATE 站 `0x382148` 的 `a10/a11` 是 **`desc[+0xC]` / `desc[+0x10]`**，不是实际传给 `0x380FB0` 的参数。实际调用：**pass0 = (arg10=desc[+0xC], arg11=desc[+0xC])**；**pass1 = (arg10=desc[+0x10], arg11=desc[+0xC])**。本窗 GATE 的 `gate_a10h=desc[+0xC]=0`、`gate_a11h=desc[+0x10]=1` ⇒ **pass0=(0,0)、pass1=(1,0)**。
12. **◆ 两趟读哪张表**：`arg10` 决定 `block(arg10)` 和 `record` 表基（`R+8+0x30B0·arg10`）⇒ pass0 读 **表1/block0**，pass1 读 **表2/block1**；`arg11` 只做 5×3 位表 OR 的搭档（`0x3808d8–0x3808e0`：`arg10!=arg11` 才取 block(arg11)）→ pass0 无额外 OR，pass1 把 **block0 的位表 OR 进 block1**。两趟各自扫两个 zone 矩形（每 Y1 共 4 次 `0x380560`）。
13. **◆ 00:31 的 25 valid 只在表1（`arg10=0`）**；表2 未读（○）。所以它只可能进 **pass0 的 2 次调用**；s78=5 还要求 pass1 的 2 次也全无候选。
14. **◆ GATE 4812=4×1203 证明 `0x388100` 门全过、0x381D90 每条 Y1 都跑了 4 次 0x380FB0**。因此 **s78=5 不是 gate-fail(0x388394) 的 5**；它来自 `out+0x80=5`（`0x3825D0`→`0x388470` 写 S+0x78）。按 #1/#2 的对照，最直接是 `0x380560` 全返回 NULL（0x381904 code5）◇。
15. **◇ 缺口归因（当前证据下的排序）**：(A) **25 valid 都在 zone 外 → accept=0 → 0x380560 NULL → s78=5**（历史 60p 实测的 zone 全在画面中部，16 个已知 valid 全落两翼，0/16 命中；D58=2/4 的轮有 D45，D58=1 的轮也未采 D45）；(B) **那 25 valid 只是 00:31:45 一个瞬间**（fill/head 高速轮转，S+0xC0 每次重算；00:33 的 slot9 已是全 0x00FF，说明 fill 内容确实会变）；(C) **若 zone 真盖住了 valid，则被 u32>1 门挡住**（`0x380708/0x380710`；本窗 u32 三档写数 `[42681,107410,56120]` → 72.8% 的 valid 写是 u32≤1，全被 25 个点同时撞上的先验很低）；(D) accept 后 pick 为 NULL（需计数，先验低）。
16. **下一枪最小集**：`S+0xC0` 槽号 hist（+`head`、`slot`、`byte0`、key）；`0x37C400` fill 计数 / `0x37D5C0` push 计数；`0x3806F4`(skip_score)/`0x380710`(skip_u32)/`0x380714`(accept) 按 `arg10` 分桶 + `0x3825D0` out80 hist；**同拍 `D+0x45..4C`/D56/D58**；**25 个 idx 的 `u32=R+0x68A8+4·idx` 与 s16=`R+0x6290+2·idx`**；**表2 的 779×score 直方图**（`R+0x30C4+16·idx`）。判据见 §5。

---

## 1. `0x37DE40` 逐指令

### 1.1 反汇编（file 0x37DE40–0x37DEBC，共 31 条；`◆`）

```text
37de40: cbz   x0, 37deb8             ; P==0 -> return 0
37de44: mov   x5, #0x96b8            ; stride
37de48: ldr   w7, [x0, #0x6c]        ; key = P+0x6C
37de4c: adrp  x0, #0x37d000
37de50: ldr   x0, [x0, #0xec0]       ; &head  (0x37dec0 literal = 0x1_15C8898C)
37de54: ldrb  w1, [x0]               ; w1 = head
37de58: sub   w6, w1, #0x10          ; stop = head-0x10 (signed)
37de5c: mov   w2, w1                 ; w2 = head
37de60: adrp  x0, #0x37d000
37de64: ldr   x0, [x0, #0xec8]       ; x0 = ring base (0x1_0FD61E18)
37de68: cmp   w1, w6
37de6c: b.gt  37de8c                ; head > head-16 -> enter loop
37de70: b     37deb8                 ; else return 0
37de74: sub   w2, w2, #1             ; w2 = previous index
37de78: cmp   w2, w6
37de7c: b.eq  37deb8                 ; w2 == head-16 -> 16 槽扫完，return 0
37de80: add   w1, w2, #0x10          ; wrap: w1 = w2+16
37de84: cmp   w2, #0
37de88: csel  w1, w1, w2, lt         ; if w2<0 use w2+16 else w2
37de8c: sxtw  x3, w1
37de90: madd  x3, x3, x5, x0         ; x3 = ring + slot*0x96B8
37de94: ldr   w4, [x3, #4]           ; u32 [slot+4] = key
37de98: cmp   w7, w4
37de9c: b.ne  37de74                 ; key mismatch -> next older slot
37dea0: smull x1, w1, w5
37dea4: add   x0, x1, x0             ; x0 = slot pointer
37dea8: ldrb  w1, [x3]               ; w1 = byte[slot]  (byte0 / valid)
37deac: cmp   w1, #0
37deb0: csel  x0, x0, xzr, ne         ; byte0!=0 -> slot; byte0==0 -> NULL
37deb4: ret
37deb8: mov   x0, #0
37debc: ret
```

### 1.2 返回条件 summarize（`◆`）

| 情形 | 返回 |
|---|---|
| `P==0` | 0 |
| 16 槽（head..head−15 mod16）都无 `[slot+4]==P+0x6C` | 0（`0x37de7c` 路径，**不写任何内存**） |
| 首个 key 命中的槽 `byte0 != 0` | `slot = ring + s*0x96B8` |
| 首个 key 命中的槽 `byte0 == 0` | **0；不会继续找更老的同 key 有效槽**（`0x37deac..0x37deb0` 直接 csel 后 ret） |

- **扫描起点**是 `head` 本身，**方向**是递减（`head, head−1, …, head−15`），**一圈 16 个槽**；**比较**是 `u32`，键 `P+0x6C`（由 `0x37D5C0` 从 `cam+0xCC0` 写、`0x37DCD0` 复制）对 `[slot+4]`；**不看 byte1、不看 record、不看区域/face**。`◆`
- **「首个命中」优先于「有效」**：key 重复时，最新（head 方向上最近）的那格即使 `byte0=0`，也会遮蔽更老的同 key 有效槽。`offline_synthesis_20261217.md` §16–17 的 M6 `other_valid` 已测过这种结构；本窗 GATE=4×Y1 说明实际没有大面积返回 0。`◆/◇`
- **0x37DED0 是同一算法的第二份**（入口 `w0=key`，无 P；`0x37DED0–0x37DF44`；`ldrb [x3]; cmp 0; csel ne` 完全相同）；调用点在 alt 路 `0x381A84/0x381C6C`，**不写 `S+0xC0`**。`◆`（有 xref 报告）
- **`S+0xC0` 的唯一来源仍是 0x37DE40**：`0x38953C`→`0x389544`、`0x38A064`→`0x38A068`；`0x3883F8` 读进 `0x381D90` 的 x0。`◆`

### 1.3 为什么 00:31:45 是 slot4、00:33 后是 slot9

**静态可控的是**：返回哪个槽 = 当前的 `head` 与 `P+0x6C`（以及各槽 key/byte0）的函数；**没有任何「当前槽」全局变量**，唯一的候选是 `S+0xC0` 这个每次 lookup 重算的缓存。

- 00:31:45 时 `0x37DE40(Punit[0])` 返回了 `0x1_0FD878F8 = 基址+4·0x96B8` ⇒ `slot=4`（`S+0xC0`=它）。**这是那一刻的值**（◆ 读数 / ◆ 地址算术）。
- 00:33 后 `[S+0xC0]`= `0x1_0FDB6A90 = 基址+9·0x96B8` ⇒ `slot=9`（读数）。
- 两个时刻之间的 Δslot = **5**。若两时刻的返回槽都是当时 head 所指的最新槽（key 不重复时的常态），则 `head(t2) − head(t1) ≡ 5 (mod 16)`。**Δhead 可以是 5、21、37…**；要定死需要 head 计数或 push 计数（未采，○）。
- 为何不能是「5 次 commit 用掉 5 个槽」：`0x37DCD0` 根本不写 head（§2.4 全函数）；换槽的唯一来源是两个 push（§2.3）。本窗 preview 14.46 s 已有 1203 个 Y1、4812 次 0x380FB0、1203 次 `0x389390` 路径；一个 slot 要「被 5 次 commit 用掉」等价于 0.1 s 级只有 5 次 push，与已见 40–50/s snapshot、mini5 `build_n=2903/10s`、`snap_n=403/10s` 的速率量级不符（不同窗，◇）。
- 若 key 重复或 `P+0x6C` 改变，返回槽还可能不是 head，而是 head 后方某个同 key 槽。**所以 slot4→9 只证明「lookup 的匹配结果变了」，不能反推 commit 次数**。`◇`
- 00:33 读到 slot9 的表全 `0x00FF`（779）且 `0x37DE40` 能返回它（`byte0!=0`）⇒ **slot9 是 commit 过的槽**，其最近一次 fill 没有任何格写成 score（s16 全 0x7FFF / 或该 fill 后全被 reset）。这同时说明 **0x37D310 全表 init 不能被单独用来解释「slot9 有效但全 0xFF」**：init 会把 16 槽 byte0 全清 0，`0x37DE40` 只会返回 0；要再成为槽 9 必须重新 push+commit（旧 S3 备选，先验更低）。`◇`

---

## 2. slot 的生命周期

### 2.1 槽内布局（`◆`，本轮复核）

| 偏移 | 内容 | 说明 |
|---|---|---|
| `+0` | u8 `byte0` valid | 1=commit 过；0=push 预留/init |
| `+1` | u8 槽号 i | `0x37D310` 写（copy 后 `0x37D42C strb w19,[x0,#1]`） |
| `+2,+3` | 保留 | — |
| `+4` | u32 `key` | `=P+0x6C`（init −1；push 写；commit 重写） |
| `+8` | 表1：779×16B | 到 `+0x30B7`；候选 record：`+0 col,+1 row,+2 u16 idx,+4 s32 base,+8 base 副本,+0xC/u16 score,+0xE/u16 score 副本` |
| `+0x30B8` | 表2：779×16B | 到 `+0x6167`；同上（**表2基址=表1+0x30B0**） |
| `+0x6168..616B` | ROI 4B | `col0,row0,W,H`（来自 `P+0x1921..1924`，即 block1 头）；本窗 `00 00 29 13` = (0,0,41,19) 全表 |
| `+0x616C` | 19×u32 T[19] | fill 写 |
| `+0x61B8` | u32 K | fill 写 |
| `+0x61CC` | u32 anchor | commit 写 `ctx+0x38`；本窗 `0x2AD3`=D0 |
| `+0x61D0` | 0x3498 P_obj | commit memcpy |
| `+0x9668` | 0x4C rowOff | commit memset 0，`+0x9668..0x96B3`；`+0x96B4..0x96B7` 填充 |

### 2.2 写者 / 读点（`◆`）

| 对象 | 写者（指令） | 读点 |
|---|---|---|
| `byte0` | `0x37D310` init→0（`0x37D340/344`）；`0x37D5C0` push→0（`0x37D930`）；`0x37DA40` push→0（`0x37DBCC`）；`0x37DCD0` commit→1（`0x37DDF8`） | `0x37DEA8`（lookup）、`0x37DED0` 的 `0x37DF30`、`0x37DCD0` 不读 byte0 |
| `byte1`（slot+1） | `0x37D310` 拷贝循环 `0x37D42C` 每槽写 i（注意 `0x37D3C0` `strb w21,[record+1]` 写的是每格 row，不是这个） | 未见判据（仅诊断） |
| `key +4` | `0x37D310` init→−1（`0x37D348`）；`0x37D5C0` push（`0x37D934`）；`0x37DA40` push（`0x37DBD4`）；`0x37DCD0` `0x37DDD0`（=`P+0x6C`） | `0x37DE98`、`0x37DCD0` 的 `0x37DD58` |
| `head` | 仅 push：`0x37D918`（0x37D5C0）、`0x37DBEC`（0x37DA40） | `0x37DE54`、`0x37DCD0` 0x37DD04、`0x37D310` 不读、`0x37C400` 读（`0x37D2D8` literal，用于活跃槽列表）等 |
| `cur`/`next` | `0x37D5C0`（初始 `0x37d5f4/0x37d600`；轮转 `0x37d694/0x37d6a0/0x37d6b4`） | `0x37D9E0`、`0x37DA40`、`0x37D5C0` |
| record / base / score | `0x37D310` init、`0x37C400` fill（唯一写者）；**其他无写者** | `0x3806EC`（score）、`0x381150`（word）、`0x37DF60`（base）；`0x37DF60` 等 |

- 全镜像对 `0x1_15C8898D/8E` 的指针字面量只见 4 处（8D：`0x37d980`、`0x37da28`、`0x37dc10`；8E：`0x37d988`）；写 cur/next 的指令只在 `0x37D5C0` → **cur/next 是 arr2 的 8 槽旋转，不是 record 的 16 槽**。`◆`
- `0x37D5C0` 的 cur/next 轮转：`0x37d684 ldrb w0,[cam+0xCDD]; cbz → 0x37d6b8`，非 0 时 `0x37d694 ldrb w0,[next]; 0x37d6a0 strb w0,[cur]; 0x37d6a4 add w0,#1; ... 0x37d6b4 strb w0,[next]` ⇒ `cur←old next; next←(old next+1)&7`。初始分支（`byte[0x15C87079]==0`）把 `cur=next=0`。`◆`

### 2.3 push（换槽发生的唯一地方）

**arr2 路 `0x37D5C0`（caller `0x376FE4`，事件泵）**，`◆`：

```text
37d8f8: ldr x1,=head            ; 0x37d9c0 -> 0x1_15C8898C
37d900: ldrb w0,[x1]            ; old head
37d904: add w0,w0,#1 ; and w0,w0,#0xff
37d90c: cmp w0,#0xf ; b.hi 37d948 ; (0xf 以上 -> w0=0)
37d918: strb w0,[x1]            ; head = new slot
37d91c: ...
37d924: x2 = ring + head*0x96b8
37d930: strb wzr,[x1,x0]        ; slot+0 (byte0) = 0
37d934: str w3,[x2,#4]          ; slot+4 = key (arr2[next]+0x6c)
```

**固定 P_cur 路 `0x37DA40`（caller `0x38A590`，B 路/静照）**：`0x37DB94–0x37DBEC` 同型（`0x37DB98` head literal、`0x37DBCC` byte0=0、`0x37DBD4` key）。`◆`

- 两条 push 都写 `byte0=0`（不提交）并占用新的 head 槽；**push 不 reset record**。因此 push 后槽里可能还是上一圈同 slot 的旧 record，直到 commit/fill 覆盖。
- push 是否每事件都发生受 `cam+0xCDD/CDC`、`0x27F730` 等门控（`0x37D5C0`/`0x37DA40` 内分支）；本窗没有 push 计数（○）。mini5 的 `m1_build_n=2903/10s`（0x37D7F4 key 写，落在 push 前的建槽支）是量级旁证，非本窗读数。

### 2.4 commit `0x37DCD0`（caller `0x377C18` 主路、`0x38A65C` tail；`◆`）

```text
37dcdc: w6=[P+0xAC] ; w1=*0x1_0FA3B424
37dce4: cmp w6,w1 ; b.eq 37de14      ; dedup: 同 AC 直接 return
37dd04: w2=head
37dd08..37dd5c: 同 0x37DE40 的 head→backwards 16 槽扫描，[slot+4]==[P+0x6C]
              !! 不检查 byte0（同 key 的未 commit 槽也会被选中）
如果未命中: 37dd24 ret             ; 不写 dedup、不写槽（下次继续重试）
命中:
37dd78: *0x1_0FA3B424 = P+0xAC      ; 写 dedup（注意：在 fill 之前）
37dd80: 把 P+0x191C+5..8 -> R+0x6168..616B  (ROI)
37dd84..37ddb4: anchor = [ctx+0x38] -> R+0x61CC
37ddc0: bl 0x37C400                 ; reset + fill（读 P、R）
37ddd0: [slot+4] = P+0x6C           ; (本来 push 已写)
37ddd8: memcpy(R+0x61D0, P, 0x3498) ; P_obj
37ddf0: memset(R+0x9668,0,0x4C)
37ddf8: strb w0=1,[slot+0]          ; byte0=1（最后一步）
```

- **commit 不写 head、不写 cur/next**；它选中的槽是「按 key 从 head 回扫的首个槽」——通常就是 push 刚写 head 的那个新槽（key 相同）。**不能从 commit 次数推槽号变化**。`◆`
- dedup 的键是 **AC（P+0xAC）**，和 push key（P+0x6C）不是同一个：AC 相同 → 不进 fill；AC 不同但 key 相同 → 仍会回扫到同一 key 槽重 fill。`◆`
- 命中后 `*0x1_0FA3B424=AC` 早于 fill：若 fill 到一半异常，dedup 已写，下次同 AC 会跳过（静态事实，不影响本问）。

### 2.5 init `0x37D310`（`◆`）

- slot0 头：`0x37D340 strb wzr,[slot0]`、`0x37D344 strb wzr,[slot0+1]`、`0x37D348 str w0=-1,[slot0+4]`。
- 全表（对 face 0/1 两个 `w27` 循环）：`0x37D3bc col`、`0x37D3c0 row`、`0x37D3c4 idx`、`0x37D3c8/cc/d0 strh 0xff → +0xC/+0xE`、`0x37D3d8 stp w26,w26 → +4/+8`（w26=0xFF800000）。
- 16 槽拷贝：`0x37D428 bl 0x10a4(memcpy)`（每个 `0x96B8`），`0x37D42c strb w19,[x0+1]`（写 byte1=i）；原来 slot0 的 byte0=0/key=-1 被复制到所有槽。
- 之后 `0x37D45c..` memset arr2 8×0x3498，`0x37D474 str w22=-1` 写 arr2[i]+0x6C；`0x37D498 memset P_cur`，`0x37D49C str -1,[P_cur+0x6C]`。**不写 head/cur/next**。
- 调用：唯一 `0x357B80`（在 `0x357A10`，AF 上下文初始化；再上 `0x4ACDC8`）；不是每 Y1/每事件。`0x37D310` 是否在本窗触发无计数（○）。

### 2.6 `head` / `cur` / `next` 三者关系（`◆` 静态）

- `head`（`0x1_15C8898C`）：**16 槽 record 环的写头**；`(head+1)&0xF` 在 push；lookup/commit 从它回扫。
- `cur`（`0x1_15C8898D`）/`next`（`0x1_15C8898E`）：**arr2 的 8 槽 P 快照环的当前/下一个索引**（`next=(next+1)&7`）。`0x37D5C0` 把 `arr2[next]+0x6C=key` 写好，之后 push 到 record ring；`0x37D9E0` 取 `arr2[cur]`（prep 的 data）；`0x37DA40` 里也读 cur 的 `arr2[cur]+0x8a` 等。
- **`0x1_15C8898D` 不是 byte0**；`byte0` 是每个槽自身的 `[R_i+0]`。

### 2.7 「5 次 commit 用掉 5 个槽」——判否

| 说法 | 判定 | 依据 |
|---|---|---|
| 每次 commit 换一个槽 | **✗（◆ 静态）** | commit 无 head 写；换槽只在 `0x37D5C0`/`0x37DA40` 的 push；commit 只选 key 槽、fill、置 byte0 |
| slot4→9 ⇔ 5 次 commit | **✗（◇）** | Δslot=5 只给 Δhead≡5(mod16)，可 5+16k；preview 14.46s 已有 Y1=1203、GATE=4812，0.1s 级 5 次 push 与 40–50/s snapshot / mini5 build 2903/10s 的量级不符 |
| 「00:31 前一直是 slot4」 | **○ 无法由静态支持** | `S+0xC0` 每次 `0x389390`（`0x38953C`→`0x389544`）或 `0x38A020`（`0x38A068`）都重算；00:31:45 只是其中一个采样点。`s98=3` 时 T[98].w27=0，若 cam+0x2E24==0 则走 lookup 支（`0x389528` 门）；本窗 D58=1 不是 D58=7，所以大概率是（◇；未计数） |
| 5 次 slot 用完 = 换槽原因 | **✗** | 16 槽轮转由 head 推进；同一 slot 可被多次 fill；旧槽不影响新槽 |

**结论**：`slot4` → `slot9` 是 **`head` 推进（push）** 的模 16 结果；不是「5 次 commit 消耗 5 个槽」。在 00:31:45→00:33 的观测间隔里，slot 号已经历过大量（可能整圈多圈）轮转；**slot4 的 25-valid 表只是一次瞬时采样，不能当作后面 s78=5 窗口的同一张表**（除非另有 fill/head 数据证明其持久，当前没有，○）。

---

## 3. record 两表 / reset / score 语义（顺带确认 lead 的问题）

- **表1**：`base1 = R+8`，779 条×16B = `0x30B0`，末字节 `R+0x30B7`。
- **表2**：`base2 = R+0x30B8 = base1 + 0x30B0`，同样 779×16 = `0x30B0`，末字节 `R+0x6167`。
  - 每条：`+0 col (u8)`、`+1 row (u8)`、`+2 idx (u16)`、`+4 base (s32)`、`+8 base copy (s32)`、`+0xC score (u16)`、`+0xE score copy (u16)`。
  - 坐标：`idx = row*41 + col`；表1/表2共用 idx 坐标。
  - 表1 的 `score` 地址 = `R+0x14+16·idx`；表2 = `R+0x30C4+16·idx`。
  - 表1 的 `base` = `R+0xC+16·idx`；表2 = `R+0x30BC+16·idx`。
  - 表1 的 word/col/row/idx = `R+8+16·idx`；表2 = `R+0x30B8+16·idx`。
- **fill reset（`0x37C41C–0x37C470`）**：
  - 第一段：`x0=R+0xC` 起，每次 `stp w2,w2,[x0]`（w2=0xFF800000→`+4,+8`）、`str w1,[x0,#8]`（w1=0x00FF00FF→`+0xC/+0xE` 两个 u16=0x00FF），`x0+=0x10`，直到 `x3=R+0x30BC`；**起点是 `R+0xC`，即表1 的 `+4`，不是 `R+8`**。
  - 第二段：`x0=R+0x30BC` 直到 `R+0x616C`；同 16B 写法；= 表2 的 `+4` 起。
  - 合计：`R+0xC .. R+0x6167`，共 2×779×16B 的 `+4..+0xF` 部分；**`col/row/idx` `+0..+3` 及 ROI/T/K/anchor 未动**。
  - `0x37D310` 做的初值是全 0x30B8 stride 的表（含 `+0..+3` 的 col/row/idx），而 `0x37C400` reset 只动 `+4..+0xF`（初值 `0xFF800000/0x00FF`）。`◆`
- **score 公式**（`0x37C9B8–0x37C9E4`）：`w0 = base − [R+0x61CC] + w24`；`w0 = (w0 * s8) >> 31`；`clamp(w0,0,60)` 后写 `+0xC/+0xE`。`w24`/`s8` 是 fill 内定点量。`◆`
  - 本窗 anchor=`0x2AD3`=D0。16 个已知 valid 的 base 与 score 完全符合：`base==anchor`（406/416/447/611/652）→score 30；`base>anchor` 单调升到 60；`base<anchor` 降到 0；Δ=668→39、1632→51、488→37、−1288→14、−1728→9，斜率≈0.013/单位（未饱和段）。
  - 因此 **score 只是「base=D0 的对称距离」**，不是质量分；**fill 出来的 score 必在 0..60 → 必过 `0x3806F0/0x3806F4`**。`skip_score` 高 = 该格当前 s16 为 0x7FFF（fill 跳过）/ 或表未 fill，不是「分数低」。`◆`

---

## 4. `25 valid → preview s78=5`：把缺口拆开

### 4.1 读数（lead 00:31:45 直读 + goodfill 采样）`◆`

- 00:31:45：`R=[S+0xC0]=0x1_0FD878F8`（slot4）；`R+0x6168..6B = 00 00 29 13` → (col0,row0,W,H)=(0,0,41,19) 全表 ROI；`R+0x61CC=0x2AD3=10963=D0`；**表1 25 个 valid**（= 25 个 score≤0x3C 的格；其中 9 个未打印）。表2 未读。
- 16 条已知（`base` 与 `score`；Δ=base−0x2AD3）：

| idx | row | col | base | Δ | score |
|---:|---:|---:|---:|---:|---:|
| 242 | 5 | 37 | 14154 | +3191 | 60 |
| 324 | 7 | 37 | 13359 | +2396 | 60 |
| 365 | 8 | 37 | 12595 | +1632 | 51 |
| 375 | 9 | 6 | 11631 | +668 | 39 |
| 406 | 9 | 37 | 10963 | 0 | 30 |
| 414 | 10 | 4 | 9235 | −1728 | 9 |
| 416 | 10 | 6 | 10963 | 0 | 30 |
| 447 | 10 | 37 | 10963 | 0 | 30 |
| 488 | 11 | 37 | 14249 | +3286 | 60 |
| 529 | 12 | 37 | 13682 | +2719 | 60 |
| 570 | 13 | 37 | 11451 | +488 | 37 |
| 579 | 14 | 5 | 7523 | −3440 | 0 |
| 611 | 14 | 37 | 10963 | 0 | 30 |
| 622 | 15 | 7 | 14291 | +3328 | 60 |
| 652 | 15 | 37 | 10963 | 0 | 30 |
| 661 | 16 | 5 | 9675 | −1288 | 14 |

- 已知 16 条的 score 统计：`60×5`（242,324,488,529,622；恰为全部 60）、`30×5`（406,416,447,611,652）、`0×1`（579）、`51,39,9,37,14` 各 1。总数 25 的直方图 `30×12, 60×5, 0×2, 51,39,9,37…` ⇒ 未打印的 9 个里至少 **7 个 score=30、1 个 score=0**（余下 1–2 个低分；○/◇）。**全部 25 个 score 都 ≤60**；`score` 门不可能拒任何一格。
- 空间：**col37（row 5,7–15，共 10 点）+ col4–7（row9–16，6 点）** 两个簇；全部 16 点都在两翼，**没一个落在历史中部 zone**（§4.3）。
- 00:31:53–00:32:07（goodfill 前 289 个 50ms 样本=14.45 s）：`s78=5`（1203 Y1 全 5）、`s98=3`、A4=0、B4=0、**`S+B0=S+D0=0x2AD3`**、`S+74=0xFF800000`（哨兵）、`S+70=0x030B1329`（默认）→ **没有 main、没有 target**。
- 00:32:07 起录：`B4=1`、`A4=1`、`s98=0→2`、`s78=6`；录段没有 Y1/GATE（`y1_n` 1203 全部在 preview；`s98h_3=1203`）。
- 00:33 后：`[S+0xC0]` 变为 slot9 `0x1_0FDB6A90`；表1 的 779 个 score 全 `0x00FF`。

### 4.2 从 s78=5 能确定到哪一步

1. **◆ GATE=4812=4×1203 ⇒ 0x388100 门在 1203 个 Y1 上全过**（否则 `0x388394` 写 5 并直接 ret，0x381D90 不会被调、GATE 站 0 次）。`s78=5` 不是 gate 拒，而是 `out+0x80=5`（`0x3825D0` → `0x388400` → `0x388470` 写 `S+0x78`）。
2. **◆ 4 次/Y1 的构成**：`0x381D90` 外层 pass=0/1（`0x381eb0`），内层 zone（`D+0x56=2`）→ 2×2=4 次 `bl 0x380FB0`（`0x382144`）。`GATE 0x382148` 是 `0x380FB0` 返回后的探针；GATE 读出 a10/a11 只是 desc 的字段（见 §4.4），不改变 4 次/Y1 的事实。
3. **◇ s78=5 的最直接含义**：4 次 `0x380560`（两种表×两 zone）都返回 NULL（`0x381904` code5，`0x3825D0` 写 out+0x80=5）；`S+0xC0=0` 的情况会使 0x381D90 跳过 `0x380FB0`（`0x3820dc cbz x8`），不会给出 5；既然 4812 次调用存在，**R≠0**。**注意**：「4 条 out record 全 5」是 ◇；严格说我们只知道被选中的 out 码=5（`0x3825D0` 的选择块 `0x382230–0x3825d0` 未逐条解）。
4. **◆ 对 25 valid 还差的步骤**：25 个格要通过 **`0x3806EC` score 门（已全过）**，再通过 **`0x380708 u32 ≤ 1` 门**，才会到 `0x380714` accept。随后才由 0x37F4E0/pick 决定是否返回候选。**因此「25 valid 都在 zone 内」并不自动意味着 accept；还有 u32 门**。
5. **◆ 表1/表2 的归属**：25 valid 是表1（arg10=0）；它只能进 pass0 的两次 `0x380560`（zone0、zone1）。pass1 读表2（未读，○）。要 `s78=5`，pass0 和 pass1 都必须无候选。**只凭表1 只能解释一半**。
6. **◆ 00:33 表1 全 0x00FF**：一个 fill 若 s16 全 0x7FFF，则 reset 后全部留 0x00FF；slot9 能返回（byte0!=0）说明它 commit 过。**这至少说明到 00:33 时，表1 已不再是 25 valid 状态**；fill 内容确实会从 25 valid 变为全空（至少在那次读了之后变过）。

### 4.3 zone 覆盖：**D45 没采，194 也不一定属于本窗**

#### (1) 已知的历史 zone（但都不是本窗）

| 来源轮 | D58 | zone0 (b0,b1,b2,b3) | zone1 | C0+C1（每 pass 格数） | scan/Y1 | 16 已知 valid 命中 |
|---|---:|---|---|---:|---:|---:|
| pd2 12-16 13:37 | 2 | (9,4,13,7) | (14,7,13,5) | 91+65=156 | 312 | **0/16** |
| postgate 12-15 21:18 | 4 | (15,5,13,6) | (20,7,5,2) | 78+10=88 | 176 | **0/16** |
| after_af | 4 | (17,5,13,6) | (20,7,5,2) | 78+10=88 | 176 | **0/16** |
| **00:31 / goodfill** | **1** | **未采 ○** | **未采 ○** | ? | ?（v95nx 无 scan 站） | ? |

- `0x380560` 的 geometry（`0x3805dc–0x380634`、`0x380690–0x3806ac`）`◆`：
  - `b2≤13 → cstep=1`；14–20 → `cstep=2`；>20 → `cstep=3`；`ncol = (b2 + cstep−1)/cstep`。
  - `b3≤9 → rstep=1`；>9 → `rstep=2`；`nrow = (b3 + rstep−1)/rstep`。
  - 扫的格：`row=b1+rstep·i`（i=0..nrow−1），`col=b0+cstep·j`（j=0..ncol−1），`idx=row·41+col`。
  - 一次 Y1 = 2 pass ×（zone0+zone1） ⇒ **scan/Y1 = 2·(C0+C1)**。
- **本窗 D56=2、D58=1、AFZ+8=0x4001、lens+B0=0x11**（lead 追加）；D45 未读，且 **D58=1 的历史轮（drop 11:17）也没采 D45** → 无法从 D58/旧轮反推本窗 zone。`○`
- **历史 zone 全部在画面中部**（b0 9–20、右界 b0+b2 22–30，rows 4–11），而 16 个已知 valid 在 **col37** 与 **col4–7** 两翼 ⇒ 若本窗 zone 仍属这一类，**覆盖=0/16，且覆盖=0 直接解释 s78=5**（无须再引入 u32/时序）。这是当前最省事的解释 ◇（注意这几轮历史 zone 的 D58=2/4，本窗 D58=1，不能证明 zone 相同）。
- **「194 格/Y1」的出处**：`scan_total=81480=420×194` 是 **22:36 cg60e（#1）** 的读数（其 D45 也没采）；本次 `v95nx` 没有 scan/accept 站，**本窗 scan 总数 ○**。194 不能自动搬到 00:31。`◆`
  - 若硬把 194 当作本窗约束：`C0+C1=97`。我枚举了全部 `(b0,b1,b2,b3)` 的合法矩形对（含 step 公式；`◆` 由代码公式，`◇` 枚举；**上界**，未施加 AF 区限制），**任何总格数=97 的 zone 对最多覆盖 16 个已知 valid 中的 15 个**；例：`(37,7,1,9)` 覆盖 col37 rows7–15 的 9 点（漏 242）+ `(4,9,11,8)` 覆盖左簇 6 点 = 15/16。**所以「194 ⇒ 不覆盖」不成立**；194 与「几乎全覆盖」在几何上相容。
  - 反过来，若本窗 zone 还是 (9,4,13,7)+(14,7,13,5) 这类，算出来 scan/Y1=312 而不是 194 ⇒ **194 与历史中部 zone 不能同时为真**。两者必有一个不适用于 00:31。
  - **结论**：覆盖与否，只能靠下一枪读 `D+0x45..4C` 后按上面的公式算；当前只能给「若 zone 同历史 → 0 覆盖」的 ◇ 假设，以及「若 194 成立 → 最多 15/16、可能高度覆盖」的反向提醒。`○`

#### (2) 若假定 194 且 zone 覆盖了部分 valid，u32 门的先验

- `0x380708–0x380710`：`u32[block(arg10)+0x628+4·idx] ≤1`，否则 `skip_u32`；`u32=2/3` 都拒。`◆`
- goodfill 窗 `u32h=[42681,107410,56120]`（w6 档：>0xC7→u32=0；0xA0..0xC7→u32=1；≤0x9F→u32=2）。在正常 valid 写里 **u32≤1 占 72.8%**（`inv_n=12,565,437` 是 invalid 写）。若 25 个 valid 是随机 valid 格，被 u32 全拒的先验约 `0.272^25`（≈1e−14）；即使只覆盖 3 格也仅 2%。**所以「盖住了但全被 u32 挡」先验低，除非这些 s16 高分格的 w6 分布特别偏。** 必须直读 `R+0x68A8+4·idx` 才能定。`◇/○`
- 若覆盖为 0，则 u32 不需要看（0 accepted 由覆盖直接解释）。

#### (3) 「25 valid 只是瞬间」的证据强弱

- **支持**：`S+0xC0` 每次 lookup 重算（§2）；push/head 轮转远快于 14 s 窗（历史 `build_n=2903/10s`、`snap_n=403/10s`）；00:33 同 slot 读到的表已全 0x00FF（内容确实变过）。
- **反对/不确定**：若 s16 数据在这 14.46 s 里几乎不变且 anchor=D0 恒定，则每次 fill 都会同一 25 格（若覆盖则全 accept，与 s78=5 矛盾；若覆盖 0 则 s78=5）。也就是说 **「瞬间」只在新的 s16 快照里 valid 图案发生变化时才成立；若所有 refill 都产生同一 25 格，则覆盖/ u32 才是解释**。本窗没有 fill 计数、没有逐 Y1 的 n_le3c → ○。
- **判决用观测**：下一枪在每次 Y1（或按时间）记录 `n_le3c`（或 accept/skip_u32）以及 `slot/head`。若 `n_le3c≈25` 持续但 `accept=0` ⇒ 不是瞬间，去判覆盖/u32；若 `n_le3c` 多数为 0、偶尔 25 ⇒ 瞬间；若 `n_le3c` 以其它值（不是 25）为主 ⇒ 25 只是异常一次。

### 4.4 GATE 的 a10/a11 与实际 arg10/arg11（必须澄清）

- GATE 站 `0x382148` 的 stub（`disasm_v95nx.txt`）读的是 `[desc+0]=desc[0]`、`[desc+0xC]`、`[desc+0x10]`；README 也写明 `gate_a10h=desc[+0xC]`、`gate_a11h=desc[+0x10]`。`◆`
- 实际 `0x381D90` 调用 `0x380FB0` 的栈参（callee `0x380FB0` sub `0x160` 后读 `[sp+0x170]=arg10`、`[sp+0x178]=arg11`；caller 在 `0x382128` 写 `[sp+0x10]=[sp+0xf0]`、在 `0x38210c` 写 `[sp+0x18]=[sp+0xdc]`；`[sp+0xdc]` 来自 `0x381e64 ldr w0,[desc+0xC]`；`[sp+0xf0]` 来自 `[sp+0xb0]`，`0x381e9c` 初始 `desc+0xC`、`0x3821c4` 每 pass +4）：
  - **pass0: arg10=desc[+0xC]=0，arg11=desc[+0xC]=0**
  - **pass1: arg10=desc[+0x10]=1，arg11=desc[+0xC]=0**
- 也就是说 GATE 的 `a11=[0,4812,0,0]`（=desc[+0x10]=1）**不是**实际 arg11；实际 arg11 两趟都=0。GATE 的 «arg10=0,arg11=1» 应读作 **desc[+0xC]=0、desc[+0x10]=1**，是 **pass0 arg10=0 / pass1 arg10=1** 的 desc 依据。
- 实际效果：
  - pass0：`block(arg10)=block0`（候选表1、u32 block0、s16 block0）；`arg10==arg11` → 5×3 位表只读 block0。
  - pass1：`block(arg10)=block1`（候选表2、u32 block1、s16 block1）；`arg10!=arg11` → `0x3808d8–0x3808e0` 取 block0 为 x27；5×3 popcount 时 `0x380c94` 把 block(arg11)=block0 的位表 OR 进来（与 block1 的位表做 OR）。阈值 `w13` 仍由 block1 的 `w4·...` 决定。
  - **arg10 对应的是 block 与 record 表（表1↔block0、表2↔block1）**；fill 正是第1张表从 `P+0xC0`(block0)、第2张表从 `P+0x192C`(block1) 取 s16 写表（对照 §3 与 `offline_synthesis_20261217.md` §16.1），所以两者自洽。
- 两趟各自走**同两个 zone 矩形**（x2 = `D+0x45+4z`，`0x382120 mov x2,x19`），故「arg10 两趟覆盖哪些」的答案是：**几何上是同一对 zone；差别是 pass0 扫表1/block0，pass1 扫表2/block1（和 block0 的位表 OR）**，不是把 zone 切成两半。`◆`

---

## 5. 下一枪：最小读数与判据

> 说明：`v95nx` 本轮**没有** scan/skip/accept/pick/out80 站，也**没有** D45（D56=2/D58=1 只有 lead 报值，JSON/日志里没有该字段），也没有 head、fill/push 计数。所以下一步必须至少补这些；不必再补 S78 已证明的 gate。

### 5.1 必读字段（同一个 Y1 窗内、尽量同拍）

| # | 读什么 | 地址/方式 | 直接回答 |
|---|---|---|---|
| A | **`S+0xC0` 槽号 hist**（0..15 + 0） | Y1/每次 `0x37DE40` 返回后 `x0`；`slot=(R−0x1_0FD61E18)/0x96B8` | 是否每次 Y1 换槽；`slot4` 是否只出现一瞬 |
| B | **`head`、`cur`、`next`** | u8 `0x1_15C8898C/8D/8E`（Y1 同拍 last/hist） | `slot` 是否= head；head 推进速率 |
| C | **`byte0`/`key`** | `byte[R]`、`u32[R+4]`（R 的 last）；`P+0x6C`（`Punit[0]`） | 槽是否已 commit、key 是否一致；首匹配 invalid 与否 |
| D | **fill/push/commit 计数** | `0x37C400` 入口；`0x37D5C0` push 入口/`0x37D934`；`0x37DCD0` 入口/`0x37DDF8`；`0x37DE40` 入口/返回 | 25 valid 后到下一 Y1 是否已经重 fill；换槽频率 |
| E | **record score hist**（表1+表2） | `R+0x14+16·idx`、`R+0x30C4+16·idx` 各 779×u16；至少 `n_le3c`/`n_ff`/其它 | 表1 是否还=25；表2 有几个 valid；`n_le3c` 随时间是否变化 |
| F | **u32 表 & s16 表（对应 25 idx）** | `u32=R+0x68A8+4·idx`（block0）、`R+0x8114+4·idx`（block1）；`s16=R+0x6290+2·idx`、`R+0x7AFC+2·idx` | `0x380708` 的 u32 门是否挡；fill 的来源 |
| G | **scan/两个中心门/accept 分桶（按 arg10）** | `0x3806F4` skip_score、`0x380710` skip_u32、`0x380714` accept；再 `pick_nn/pick_null`（`0x37F4E0` / `0x380B30`）；`0x3825D0` out80 hist | accept=0 到底是被 score（不会）还是 u32 挡；有多少 accept→pick NULL |
| H | **zone 几何** | `D+0x45..0x4C` 8B、`D+0x56`、`D+0x58`、`D+0x3C..`、`P+0x3188` 首/覆盖、`AFZ+8`、`lens+B0` | 直接算 coverage（公式 §4.3），结束 D45 未采的空白 |
| I | **时间戳/序号** | 在 fill/push/Y1 计数旁加 1 个单调 tick（或 cnt） | 分清「同一瞬间」与「跨 14s 累积」 |

### 5.2 预注册判据（一枪分）

| 观测组合 | 判定 |
|---|---|
| `coverage=0`（按 D45 算，16/16 不在） | **覆盖不足 ⇒ s78=5**；不需要 u32（若 D45 是历史中部型，这条立即成立）。«25 valid 在表内但不在被扫格» |
| `coverage>0` 且 `accept=0` 且 `skip_u32>0` 覆盖到其中至少 1 格；读该格 `u32∈{2,3}` | **u32≤1 门挡**（`0x380708`）；若 `u32≤1` 而 skip_u32=0 则不是 u32，查其它门 |
| `accept>0`，`pick_nn=0`（或 out80 仍 5） | **accept 后 pick/计分问题**（查 `0x37F4E0/pick` 和 `0x380FB0` 分支），不是覆盖 |
| `n_le3c` 逐 Y1：大多数 0，偶尔 25；或每次 Y1 `R`/head 都变而 `n_le3c` 多数为 0 | **25 valid 是瞬间**（slot4 读数不等于后续 eval 用的表）→ 用「瞬态」解释；`slot4` 只是单点采样 |
| `n_le3c≈25` 持续多 Y1 且 `accept=0`、`coverage>0`、`u32` 覆盖格有≤1 | 矛盾 → 查 `x2` 是否真=D45（`0x381068` 的 x2）、`shape`/`w03` 分支、或 `0x380560` 的 `x4` mask 门（`0x3807f4–0x380804`） |
| `S+0xC0` 出现 0 的 Y1 很多 | 查 `0x37DE40` 的「首匹配 byte0=0」分支；0 会跳过 0x380FB0（不会给 s78=5，但会改 s78=6） |
| `0x37D310` 入口计数 >0 | S3 全表 re-init；但其后需 16 槽重新 push+commit 才能再有 byte0!=0（看 §2.7） |

### 5.3 最小直接读数（不改行为、优先）

1. **先读 D45/D56/D58**（同窗；最好和 Y1 同拍一次，或服务模式同 boot）。有它就能用 §4.3 公式把 16 个（和已知 25 个中能恢复的）idx 算 coverage：**若 0 → 归因闭合**。
2. 若 D45 命中 ≥1 个 valid 格：**读这些格的 `u32=R+0x68A8+4·idx`**（+s16 `R+0x6290+2·idx`），看是否 >1。
3. 保留 `S+0xC0`（slot）、`head`、`0x37C400` 入口、`0x37D5C0` push 的 last/计数；它们能把「瞬间」和「持续」分开。
4. 若要判 pass1：读 **表2 score** hist（`R+0x30C4+16·idx`，779 个 u16）与 `R+0x8114+4·idx` 的 u32；当前第二张表完全空白（○）。

---

## 6. 复算 / 证据（只读可复跑）

```python
# .venv-mac/bin/python —— 只读 work/compress_pr_app.bin
from capstone import *
b = open('work/compress_pr_app.bin','rb').read()
md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
def d(a,n): 
    for i in md.disasm(b[a:a+n*4],a): print(f'{i.address:08x}: {i.mnemonic:8s} {i.op_str}')

# 1) lookup 0x37DE40: 0x37de54 ldrb head; 0x37de74..0x37de9c 回扫;
#    0x37dea8 ldrb [slot]; 0x37deac cmp 0; 0x37deb0 csel ne -> slot/0
d(0x37de40, 0x20)
# 2) push: 0x37d900..0x37d918 (head=(head+1)&0xf); 0x37d930/34 (byte0=0,key)
#    固定支: 0x37db94..0x37dbec, 0x37dbcc/d4
d(0x37d8f8, 0x18); d(0x37db94, 0x18)
# 3) commit: 0x37dcdc..e8 dedup; 0x37dd04..5c 同型回扫; 0x37dd78 dedup;
#    0x37ddc0 bl 0x37c400; 0x37ddf8 byte0=1; 全函数无 head 写
d(0x37dcd0, 0x50)
# 4) fill reset: 0x37c420..0x37c470 (start R+0xC; 两段到 R+0x616C)
d(0x37c41c, 0x18)
# 5) score clamp: 0x37c9b8..0x37c9e8
d(0x37c9b8, 0x14)
# 6) 0x381D90 pass/arg: 0x381e64 desc+0xC; 0x381e9c desc+0xC; 0x381eb0..0x381ec0;
#    0x3821c4 +4; 0x382100..0x382148 传参; 0x3820dc cbz R
d(0x381e5c, 0x18); d(0x381ea0, 0x14); d(0x3821c0, 0x10); d(0x3820f0, 0x5c)
# 7) arg11 只作位表 OR: 0x3808b8..0x3808e0; 0x380c88..0x380ca4
d(0x3808b8, 0x14); d(0x380c88, 0x10)
```

**算术复算（◆）**

- `0x1_0FD61E18 + 4·0x96B8 = 0x1_0FD878F8`；`+9·0x96B8 = 0x1_0FDB6A90`。
- 表1：`R+8`，779·16=`0x30B0` → 末 `R+0x30B7`；表2起 `R+0x30B8`，末 `R+0x6167`；ROI `R+0x6168`；因此 `2·0x30B0=0x6160`，`8+0x6160=0x6168` ✓。
- reset：`(0x30BC−0xC)/0x10=779`，`(0x616C−0x30BC)/0x10=779`；起点 `R+0xC`=表1 record+4 ✓。
- goodfill 预览：`1203/14.45 s=83.2 Y1/s`；`GATE 4812=4×1203`；`y1_n=1203=s78h_5`、`s98h_3=1203`。
- 25 valid 已知 16 条：`score` 与 `base−0x2AD3` 单调（见 §4.1 表）；`base=0x2AD3`×5 → score=30×5 ✓；`60` 恰 5 个 ✓（与「60×5」吻合）。
- 194 约束：历史 zone `(9,4,13,7)+(14,7,13,5)`→`91+65=156`/pass → **312/Y1≠194**；`194 ⇔ C0+C1=97`。枚举 97 对中 **最大覆盖 15/16**（例 `(37,7,1,9)+(4,9,11,8)`）；**无一对覆盖 16/16**。
- goodfill `u32h=[42681,107410,56120]`；pass 数 `(42681+107410)/206211 = 72.8%`。

### 附：关键地址速查（本轮新增/核对）

```
S+0xC0 (R)          0x1_15C89498 (u64)
Punit[0]            0x1_15C21A70 ; Punit[8] 0x1_15C21A78
head/cur/next       0x1_15C8898C / 8D / 8E
ring base           0x1_0FD61E18 ; stride 0x96B8 ; 16 槽
dedup AC            0x1_0FA3B424
R+0x6168 ROI        4B (col0,row0,W,H)
R+0x61CC anchor     =D0 (ctx+0x38)
R+0x61D0 P_obj      0x3498
表1 score           R+0x14+16*idx  ; base R+0xC+16*idx ; word R+8+16*idx
表2 score           R+0x30C4+16*idx; base R+0x30BC+16*idx; word R+0x30B8+16*idx
block0 s16 / u32    R+0x6290+2*idx / R+0x68A8+4*idx
block1 s16 / u32    R+0x7AFC+2*idx / R+0x8114+4*idx
```

---

## 7. 仍未决（○）

1. **D45/D56/D58 在 00:31 的值**（尤其 D45）没有采 → coverage 只能在 §4.3 的三条假设之间判；下一枪必须读。
2. **本窗 scan/Y1 与 accept/pick/out80** 未采（v95nx 没有这些站）；194/Y1 是从 22:36 cg60e 借来的，不能当本窗事实。
3. **表2（arg10=1）完全未读**：它的 779×score、s16、u32 都未知；即使表1 的 25 valid 有解释，pass1 也可能另有原因。
4. **本窗 head/push/fill/0x37D310 计数**全无 → 「slot4 是瞬时还是持续」以及「4→9 = 5+16k 的 k」都未定。
5. **25 valid 中剩下 9 个 idx**未打印（只知总数 25；从直方图推至少 7 个 score=30、1 个 score=0，○）。
6. **`0x3825D0` 的 out+0x80 选择/覆盖选择块**未逐条解；「s78=5 ⇒ 4 条 out record 全 5」目前是 ◇，不是 ◆（但 4 次 0x380560 NULL 是它的直接来源）。
7. **`S+0xC0` 的 Y1 级重算路径**：`0x389390` 在 `s98=3` 是走 `0x38952c–0x389544` 的 lookup 支（T[3].w27=0），但有 `cam+0x2E24` 门（`0x389528`，`cam=0x1_172BC3E0`，读 `0x1_172BF204`）；本窗 D58=1 非 D58=7 ⇒ 大概率门开（◇），实际 1203 次 lookup 未计数（○）。
8. **`0x37D310` 是否在本窗 00:31–00:33 之间跑过**没有计数；静态只是「唯一 caller 是 AF ctx init / 先验低」，但 00:33 的 slot9 有效表 ⇒ 即使跑过也随后重新 commit 过（§2.7）。
