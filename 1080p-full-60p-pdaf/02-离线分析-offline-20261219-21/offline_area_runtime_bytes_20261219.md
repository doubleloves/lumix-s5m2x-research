# round11 · area / 运行期指针层的字节级追查 — 4164 从哪来、能改哪个字节

> 2026-12-19 21:19–21:4x｜子代理 `area-runtime-bytes`｜**只读离线**（未连相机、未跑 QEMU/Unicorn、未写任何字节）；**只写本文件**。
> 对象：`work/compress_pr_app.bin` V2.7（sha256 前 16 `75a4946f2b762f0b`，36,160,000 B；capstone 5.0.7）。RTOS 只查了 `work/emuhandshake/x27/rtos_x27.bin` 的字面量（0 命中）。
> 口径同 c1：**file** = app 镜像文件偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`（`0x4_…`）。数据地址写 VA / PA。
> 级：**◆** 直读/逐指令｜**◇** 强推断｜**○** 未证｜**✗** 已否。前序：`offline_area_size_origin_20261219`（area/读链）、`offline_c1_bigcfg_verify_20261219`（bigcfg 断链）、`evf_ce_imgpipe`、`evf_h3_decompile`、`fd_source_geom`、`chain_master_20261216`。

---

## 0. 一页纸（先看这屏）

**0.1 ◆ `0x4_172C8CC0` 是什么**：**CE 模块自己的「运行期请求头」**——SDM 40B desc 的 5 个 qword 副本（0x28 B）＋ plan body 0x4C B，共 **0x7C B**（`0x172C8CC0..0x172C8D3C`）。**不是跨核 shared memory**（"shared A" 只是上一轮给它的叫法，没有共享内存/跨核证据）；它嵌在 CE 全局上下文里（同上下文 `0x172C8C18..0x172C8D78` 都被 literal 直址寻址，全在 0x97a9f0–0x97e000 的 CE 代码里）。**写者 = `0x97cf90`**（plan landing；2 个 caller：`0x978070`、`0x97de80`）；0x172C8CC0 区域只见这一个写者（另有 `0x97db00` copy-out 读，§2）。

**0.2 ◆ `desc+0x20` 的最终来源已闭环到静态字面量**（新增，补上 `offline_area_size_origin` §3 缺的一环）：

```
0x4ead40 (plan 提交入口, w0=kind 0..6, x1=mode record)
  ├─ 0x4ea780 / 0x4ea610  (builder; x19 = plan 缓冲区 = 调用者 sp+0xf8; 把 desc 5×qword 拷到 plan+0x80..0xa0)
  │    ├─ 0x83ec90 → 0x83ccf0            取 SDM id
  │    ├─ 0x978230 → 0x982930            在 0x1EAFA320 的 24 项表 {u32 id,u32 pad,u64 rec} 中按 id 查
  │    │        id=13 → rec = 0x1EAFA1A0 (= SDM13 body, file 0x20C41A0)
  │    └─ [rec+8] = 0x1EAFA820           ← 24-desc 表 #22 (file 0x20C4820)
  │          +0x20 = 0x1EAF3120          ← area（静态常量）
  └─ 0x978000 → 0x97cf90 (x20 = x6 = plan)
        ├─ 0x97d074..0x97d080:  plan+0x80→CE+0 / plan+0x88→CE+8 / plan+0x90→CE+0x10 / plan+0x98→CE+0x18 / plan+0xa0→CE+0x20
        └─ 0x97d084..0x97d08c:  memcpy(0x172C8CF0, plan+0x30, 0x4c)
```

⇒ **area 指针就是 24 个 desc 里 #22 那条的 `0x1EAF3120` 字面量**（不是 plan 现算、不是 per-mode 新窗）；24 desc 的 `+0x20` 全是同一个常量。**这回答了题面 Q1**：不是另一处共享内存，也不是 plan 新填；是静态 SDM desc 原样带过来的。

**0.3 ○ `area.size[4]` 的运行期写者：本轮仍没找到**（新加扫的 8 种面全负，§3 表）。唯一能写 LHSIZE 的仍是 `0x1087950 ← 0x10931a0 ← 0xac1570 ← 0x10103a4 ← 0x10100e0`；`0x16000C58` 全镜像字面量只有 1 处 = 寄存器名字典，不是写者。
⇒ **live 三连读是判决性的**：`area.size = 0x0010` → area 这条 hypothesis **整条 ✗**（别写 area/LHSIZE）；`= 0x1044` → 真凶成立，写者在静态不可达面。

**0.4 ◆ 新发现「还活着的读面」**：静态 class 首字 = 1 ⇒ type=1，`0x10100e0`（type0 LVDS init）静态不可达（c1 已说）；但 **type=1 `0x1010ff0` 也经 expander `0x100d7d0` 读 area**（调用点 `0x10114bc/0x10114f0/0x1011a9c/0x1011ad0`；type3 的 `0x1012bdc/0x101308c` 同）⇒ **area 不只喂 LHSIZE**（也流进 type1 的窗块 out+0x18/+0x1a）——**别只盯 `0x16000C58`**。

**0.5 字节级候选（先读后写；先 A 后 B）** —— 详见 §5：

| 方案 | 地址（PA） | 旧 → 新（LE） | 长度 | 生效 |
|---|---|---:|---|---|
| **A 首选** | `0x4_1EAF3138` | `44 10`×4 → `c4 17`×4（4164→**6084**） | 8 B | 改完须**重跑一次 CE init**（切走/切回 APS-C 1080p59.94，或冷启）`0x10100e0` 才读进 LHSIZE |
| **B 补刀** | MMIO `0x16000C58 + ch*0x200` | `44 10 00 00`→`c4 17 00 00` | 4×4 B | 立刻生效；但**下一次 0x10100e0 会再被 area 覆写**（故只在 A 之后作验证/兜底，不单独先用） |
| 次选 | 若 live 读到 old=4160（`40 10`） | → `b0 17`（**6064**=Hact） | | 4164=Hwin ⇒ 取 **6084**（`c4 17`） |

两条都是纯数据面、**不经过 gate**（validator 只看 enable∈{0,1}、size/pos 域；6084%4=0 通过其 `tst x2,#3`），**不该 fatal**；最大风险只是「不生效 / 被下一次 init 覆写」。

**0.6 打分**：`id→rec→desc→plan→CE头` 链 **◆ 9/10**；`CE 头+0x20 == 0x1EAF3120` ◆ 10/10；`live area.size=4164` **○ 未读**；`写者` ○ 0/10（没找到）；**A 若 live 成立 → 6.5/10**；B 单独用 **4/10**；C1 bigcfg 仍 1.5（勿投）。

---

## 1. 新链（◆，逐指令）：SDM id → rec → desc → plan → CE 头

### 1.1 关键一跳：`0x982930` 的 24 项 id→record 表

```
0x982930  adrp x5,#0x982000 ; ldr x3,[x5,#0x990]   ; x3 = 0x1EAFA320（literal @0x982990）
0x982938  mov w2,#0
0x982940  add w2,w2,#1 ; add x3,x3,#0x10 ; cmp w2,#0x18 ; b.eq 0x982974   ; 24 项 / stride 0x10
0x982950  ldr w4,[x3] ; cmp w4,w0 ; b.ne 0x982940
0x98295c  ldr x0,[x5,#0x990] ; add x2,x0,w2,sxtw #4 ; ldr x2,[x2,#8] ; str x2,[x1] ; ret
0x982974  （未命中）ldr x2,[x0,#0x988] (=0x1EAF94E0) ; mov w0,#1 ; str x2,[x1] ; ret
```

- 表 `0x1EAFA320`（file `0x20C4320`）共 24 项，`{u32 id; u32 pad; u64 rec}`；**id 0..0x17 且表内 id==索引**。表尾 `0x1EAFA4A0`，紧接 24-desc 表 `0x1EAFA4B0`。
- 取值举例：id 0→0x1EAF9120，…，**id 13（0xd）→0x1EAFA1A0（SDM13 body，file 0x20C41A0）**，…，id 4→0x1EAF94E0（注：id≠desc 索引；id 4→desc5、id13→desc22）。
- `0x978230` 只是 `b 0x982930` 的 thunk；`0x84d510` 也走 `0x978230`（先 `w0 = table_1EAD8370[w0]`）。

### 1.2 谁把 desc 拷进 plan：`0x4ea780` / `0x4ea610`

```
0x4ea780  …  x19 = x4 (plan 缓冲区)                      ; 0x4ea7a0 mov x19,x4
0x4ea7b8  bl 0x83ecb0 (x0=mode obj, x1=sp+0x50)          ; row 参数
0x4ea7c4  bl 0x83ec90 (x0=mode obj, x1=sp+0x48)          ; 0x83ec90: bl 0x83ccf0 → w0=SDM id ; b 0x978230
                                                          ; 0x83ccf0: w1=[x0+0x1c]; w0=table_1EAD4810[w1]  (mode obj → id)
0x4ea7d8  ldr x0,[sp,#0x48]                              ; rec ptr
0x4ea7dc  ldr x0,[x0,#8]                                 ; ★ desc ptr
0x4ea7e0..0x4ea804: ldr x2,[x0]→str x2,[x19,#0x80] ; +8→+0x88 ; +0x10→+0x90 ; +0x18→+0x98 ; +0x20→+0xa0
```

`0x4ea610`（type 0..5 的几条）同构：`0x4ea680 ldr x0,[sp,#0x48]; 0x4ea684 ldr x0,[x0,#8]; …; 0x4ea6a8 ldr x0,[x0,#0x20]; 0x4ea6ac str x0,[x19,#0xa0]`。
⇒ **`plan+0x80..0xa0` = 原样拷来的 40B desc**（class, 0, bigcfg, 0x1EAF3140, area）；**随后 builder 把这 5 qword 的第二个（+0x88）改写成 gate 3/4**（`0x4ea848` / `0x4ea6d4`），所以 CE 头的 +0x08 不是 desc 的 0 而是 gate（331 实测 3）。其余 4 个 qword（含 +0xa0 area）原封不动。

### 1.3 提交路径：`0x4ead40` → `0x978000` → `0x97cf90`

- `0x4ead40`（w0=0..6 kind 分派）→ `0x4ea780`（6 个 call 点：0x4eadf0/0x4eaf44/0x4eb024/0x4eb178/0x4eb264/0x4eb424）/ `0x4ea610`（5 个：0x4eae74/0x4eafb4/0x4eb32c/0x4eb378/0x4eb4a0）→ 在 caller 栈上建 plan（例：type6 支 `0x4eae14 add x6, sp, #0xf8`，同型 0x4eaf64/0x4eafd4/0x4eb044）→ `bl 0x978000`。
- `0x978000`（wrapper）：`x24=x6`(plan)；`x2=0x40; x0=sp+0x80; bl 0x10a4` 拷 0x40B 记录；`mov x6,x24; …; bl 0x97cf90`（`0x978070`）。
- `0x4ead40` 有 **20 个 BL caller**（0x4e4f10, 0x4e527c, 0x4e54d4, 0x4e5624, 0x4e5c98, 0x4e5d90, 0x4e5dfc, 0x4e5f74, 0x4e66d4, 0x4e68dc, 0x4e6bb4, 0x4e7fe8, 0x4e9120, 0x4e9184, 0x4e9284, 0x4e9370, 0x4e9a04, 0x4e9a80, 0x4e9b88, 0x4e9bd8）。
- **另一路（消息）**：`0x97de80` 是 `0x97de20` 消息循环里的 `bl 0x97cf90`：`0x12f780` recv → `x19=[sp+0x70]` → `x1=sp+0x20`（拷 `x19+4`, 0x40B）→ **`x6=[x19+0x58]`** → bl。⇒ 运行期还有一条从消息结构 `+0x58` 取 plan 的入口（谁发这条消息 = ○）。

### 1.4 SDM13 的一整套常量（校对用）

| 项 | file | VA | 值 |
|---|---:|---|---|
| id→rec 表项 | 0x20C4320+13*0x10 | `0x1EAFA3F0` | id=13 → rec `0x1EAFA1A0` |
| SDM13 body | 0x20C41A0 | `0x1EAFA1A0` | +8 = `0x1EAFA820`；+0x14 Hwin（stock 0x1044，E1-B 后 0x17c4） |
| desc #22 | 0x20C4820 | `0x1EAFA820` | [0]=0x1EAFBDD0；+8=0；+0x10=0x10FA6F2D0；+0x18=0x1EAF3140；**+0x20=0x1EAF3120** |
| area | 0x20BD120 | `0x1EAF3120` | §2 |

---

## 2. `0x4_172C8CC0` 的字节表（◆）

**0x7C B = `0x172C8CC0..0x172C8D3C`**。`0x97cf90` 仅一处填充（不是两次 memcpy 全块：一次逐字段 str，一次 memcpy 0x4c）。

| off | 长 | 内容（SDM13） | 来自 | 写指令（file） |
|---|---:|---|---|---|
| +0x00 | 8 | class 指针 → **0x1EAFBDD0** | plan+0x80 = desc+0x00 | `0x97d074 str x4,[x0]`（x4=[x20+0x80]） |
| +0x08 | 4 | **gate**（旧 331 live 实测 = 3） | plan+0x88 (w3) — **不是 desc+8**：builder 在 `0x4ea848`（0x4ea780）/`0x4ea6d4`（0x4ea610）`str w0,[x19,#0x88]` 覆盖成 3/4 | `0x97d078 str w3,[x0,#8]` — **只 str w：+0x0c 的 4B 未写**（留旧） |
| +0x10 | 8 | bigcfg → **0x10FA6F2D0** | plan+0x90 | `0x97d07c stp x28,x26,[x0,#0x10]` |
| +0x18 | 8 | win block → **0x1EAF3140** | plan+0x98 | 同上 |
| **+0x20** | 8 | **area → 0x1EAF3120** | plan+0xa0 | `0x97d080 str x19,[x0,#0x20]` |
| +0x28 | 8 | CE state（**非 plan**） | — | **不在 0x97cf90 的两次 copy 里**（literal 直址 0x172C8CE8/0x172C8CEC…） |
| +0x30 | 0x4c | plan body | plan+0x30..0x7b | `0x97d084 ldr x0,[#0x548]=0x172C8CF0; 0x97d08c bl 0x10a4` |
| +0x7c | — | 下一个 CE 字段 = `0x172C8D3C` | — | 同上下文（literal 0x1172C8D3C..） |

- 上下文范围（literal 直址出现）：`0x172C8C18 .. 0x172C8D78`，至少 0x160B；`0x172C8CC0` 是其中偏移 **+0xA8** 的请求头。
- **写者 = `0x97cf90` 唯一**。它开头有 gate 早退：`0x97cfa0–0x97cfb0：ldrh w0,[G+0xa6a]; tbnz w0,#2 → 0x97d1ec`（bit2 置位则整个 plan landing 不走）。
- 另注意：`0x97d020` 先把静态 `planB=0x1_0FA66BB8` 的 0x98 B 拷到 sp+0xd8（模板），再在之后填 → 所以这个请求头里仍含 plan 字段结构（+0x30..0x7b）。
- **读者（CE apply）**：`0x97d7dc ldr x0,[0x97d8e8]=0x172C8CC0` → 拷 5 qword（+0..+0x27）到栈 desc，`0x97d808..0x97d814` 从 `0x172C8CF0` 拷 0x4c 到 sp+0x74 → `str wzr,[sp,#0x50]`（desc+8 gate 清 0）→ `bl 0x1013a90` → validator `0x1011d70` → `0x100d070` → `0x1013950` dispatcher。
  - ⇒ **CE 头只被"复制+消费"**：`desc+0x20` 的值到 `0x10100e0`/expander 期间从未被改写。
  - 另有一个 **copy-out getter `0x97db00`**：`ldr x1,[0x97db50]=0x172C8CC0` → 拷 0x28 B 到 [x0]；`ldr x1,[0x97db58]=0x172C8CF0` → 拷 0x4c 到 x3。**是读，不是写**。

---

## 3. `area` 结构与「写者搜了哪些面」（新负结果）

### 3.1 结构（静态模板，file 0x20BD120）

```
PA 0x4_1EAF3120 +0x00  u32 enable[4] = 00 00 00 00 ×4
PA 0x4_1EAF3130 +0x10  u16 pos[4]    = 00 00 ×4
PA 0x4_1EAF3138 +0x18  u16 size[4]   = 10 00 10 00 10 00 10 00   (0x0010×4)
```
- 读点（全部只读）：`0x101036c/0x1010390`（LVDS init；`0x10100e0`）、`0x100d7d0`（`0x100d828..0x100d860`：enable→out+0xd、pos→out+0x18、size→out+0x1a）、`0x100d8d0`、validator `0x1011fc8`（enable 0/1）、`0x1012098`（type0 支：size≥4、size%4=0、pos≤0x3000 等）。
- 0x1010000–0x1013b00 内所有 **`ldr xN,[xM,#0x20]`（Rn≠SP）只有 5 个**：`0x1010358`（desc 5-qword 拷贝：`ldr x1,[x0,#0x20]; str x1,[x26,#0x20]`——只是把 desc+0x20 复制到栈 desc）、`0x101036c`、`0x1010390`（`0x10100e0` 里读 area）、`0x1011fc8`、`0x1012098`（validator 读 area）—— **没有任何一个 store 到 area**。其余 5 个命中是 `ldr x30,[sp,#0x20]`（sp）假阳性，已滤。

### 3.2 本轮加扫（8 面，全负）

| # | 面 | 做法 | 结果 |
|---|---|---|---|
| 1 | ADRP 到 area 页 | 全镜像 315,006 条 adrp；`0x11EAF0000..0x11EB10000` 目标 | **0**（连邻近页都没有） |
| 2 | 8B 字面量 | `0x11EAF3000..0x11EAF3400` 全 word 扫描 | 只有 `0x11EAF3110`（2×，`tg_sub_task.c` 字符串）、`0x11EAF3120`（24× desc+0x20）、`0x11EAF3140`（24× desc+0x18）+ 后继记录（0x20C4888 起）；**没有 `+0x10/+0x18` 的指针形态** |
| 3 | 32-bit 低地址形态 | 4B `0x1EAF3120/3138/3130/3140` | 24/0/0/24 —— 同 #2；无 DMA 描述符 |
| 4 | `ldr [x,#0x20]` 后写回 | 9,987 个 ldr 位点；70 条窗口内 **任何 str/stp/stur** 经该寄存器或其 add/mov 派生；并把 `[x,#0x20]` 非 sp 限定在 CE 段 | 517 个候选 **无一是 area 形状**（全是 0x18/0x40-stride 数组指针）；CE 段（0x970000–0x1100000）无命中 |
| 5 | `strh #0x10` + `strh #0x18` 成对循环 | 全镜像 214 簇 | 唯一 CE 段簇 = `0x100dd8c..0x100de7c`（expander 的 out，**源是 area**，不是 area 本体） |
| 6 | 立即数 4164/6084/4160/6064/6104/4184 | movz/movk（hw=0..3）+ add/sub imm | 4164：6 处全无关（2× `mov x0,#0x1044; bl memcpy` = **长度** 0x1044；2× 日志参数 `bl 0x29d9d0`；2× 无关结构 `strh [x19,#0xbda]`/`bl 0x2a1e40`）。**6084 movz = 0**；4160/6064 = 0；4184/6104 是别处 |
| 7 | memcpy 到 area | `bl 0x10a4` 在 ldr[#0x20] 后 50 条内 | 162 命中，**CE 段 0** |
| 8 | RTOS / 4B 高 | `rtos_x27.bin` 里 `0x11EAF3120`/`0x1172C8CC0` 64/32-bit | **0** |

**新的负结论（可当"没漏"的界）**：`0x16000C58` 全镜像 literal 只有 1 处 `0xF144E8` —— 那是**寄存器名字典**（`{u32 addr, pad, char* name}` 的表项：0x16000C58 → `0x11EC2E000` 名字串），不是写者。
调用图也复核过：`0x10931a0` 唯一 BL=0xac16bc（在 0xac1570 内）；`0xac1570` 唯一 BL=0x10103a4；`0x10100e0` 唯一 BL=0x1013a64（dispatcher type0 支）。⇒ **LHSIZE 只有 `0x1087950` 这一条写路**（`bfxil #0,#0xe` → `str w3,[x0,#0x58]`）。

### 3.3 旧 live 记录（旁证，非本轮）

331/346 的服务模式实测：`A+0x08 gate=3`（未走 init）时 **area 模板读回 = pos 0 / size 16**；那是服务模式（管线不跑）的值，**不能**当运行期。运行期 area 值 = ○（本轮无 live）。

---

## 4. 可能漏面（为什么写者仍 0 命中）

1. **指针经函数参数传走再写**：我的窗口只覆盖"同函数内 ldr[#0x20]→store"；若 `mov x1,<area>; bl setter` 且 setter 的另一函数去写，则漏。`0x100d7d0` 就是这种形态的**读**（x0=desc）；若有 `setter(desc)` 类似存在，静态没认出来。
2. **跨核/RTOS/DMA**：RTOS 里 `0x11EAF3120` 64/32-bit 全 0；app 里 32-bit 形态只有那 24 个 64-bit 字面量的低 4B（没有额外引用）⇒ 无直接地址；但不能排除 DMA/另一核通过**先取 desc 指针再算**的方式（那样会有 `desc+0x20` 读，已扫 → 没有 CE 段 store）。○
3. **一次 16B/32B 块写**：已补扫 stp/stur（517 vs 505），无新 CE 候选。
4. **`area` 从没被写**：若真如此 ⇒ LHSIZE=16（而不是 4164）；这与「录到 4164 宽」的数值前提矛盾 → 要么前提是别处（imgpipe/strip/LDIV），要么 LHSIZE 另有一条我们没找到的写路（上面 #4 只证明"没有直接写"）。**所以 live 必须读**。
5. **本轮的 `area` 还是不是"运行期那块"**：`desc+0x20 = 0x1EAF3120` 是静态常量且没被改（◆）；但 `0x172C8CC0+0x20` live 可能本来就是 `0x1EAF3120`（`0x97cf90` 每次从 plan 拿 desc 又是静态的）⇒ **live 读 `0x172C8CC0+0x20` 只是确认 CE 头没被歪**，不是未知面。

**建议 live 读数序（全只读，0 写）**：
1. `0x4_172C8CC0 +0x20` → 期望 `0x1_1EAF3120`；顺带 `+0x00/+0x10/+0x18`（应 0x1EAFBDD0 / 0x10FA6F2D0 / 0x1EAF3140）。
2. `0x4_1EAF3120`（0x20 B）：`enable[4]`（u32）、`pos[4]`（u16）、`size[4]`（u16）。**这一票定生死**。
3. MMIO `0x16000C54 / 0x16000C58` + ch*0x200（ch0..3）—— LHSADD / LHSIZE（MMIO 不加 `0x4_`）。
4. `0x4_1EAFA1A0+0x14`（SDM13 Hwin，应 0x17c4）＋ `0x4_1EAFA820`（desc#22 sanity）。
5. （旁证）`0x4_1EAF3140` 的 +0x60 enable[4]（static=1）与 expander out（若拿得到）。

---

## 5. 字节级候选：A / B 怎么选、改后怎么判

**先决条件（三读全过才动手）**：`0x4_172C8CC0+0x20==0x1_1EAF3120` 且 `0x4_1EAF3120+0x18` 4×u16 = **`44 10`×4**（4164）且 enable 有非 0。

| live `area.size`（4×u16） | 判 | 动作 |
|---|---|---|
| `44 10`×4 = 0x1044 | **area 真凶** | 走 A（→6084）；重 init 后回读 LHSIZE |
| `c4 17`×4 = 0x17c4 | 已跟新 Hwin | 不动 area；查 LHSIZE 是否也 6084，若否转 B |
| `40 10`×4 = 0x1040 | 跟 Hact | A 的新值用 **`b0 17`×4（6064）** |
| `10 00`×4 = 0x0010 | 静态模板（没被写） | **A/B 全废；别写**，转 imgpipe/LDIV（c1 §3.3 的 4–7 面） |

### A（首选，数据面，最小）

| 项 | 值 |
|---|---|
| 地址 PA | **`0x4_1EAF3138`**（file `0x20BD138`） |
| 长度 | 8 B = 4×u16 |
| 旧 | live = `44 10 44 10 44 10 44 10`（0x1044×4） |
| 新 | **`c4 17`×4**（0x17C4×4 = **6084**；live 若读 0x1040 → `b0 17`×4 = 6064） |
| 依据 | 4164 = stock SDM13 `Hwin`；stock `size=4164=Hwin` ⇒ 新值跟 **Hwin 6084**。6064=Hact 是次选（只有 old=4160 才用） |
| 生效 | `0x1087950` 只在 LVDS init 时被调；**改后必须重跑 CE init**（切走再切回 APS-C 1080p59.94 或冷启）才重写 LHSIZE。如果 4164 是**每次 init 被写者重填** → 改完回读还是 4164（那就转 C） |
| 回滚 | 写回 `44 10`×4（8 B） |
| 预期 | LHSIZE（MMIO）`0x16000C58` 4 ch = `c4 17 00 00`；LHSADD `0x16000C54` 仍 `14 00 00 00`（20，别动） |

### B（补刀 / 直接写寄存器）

| 项 | 值 |
|---|---|
| 地址 | **MMIO `0x16000C58 + ch*0x200`** = `0x16000C58 / 0x16000E58 / 0x16001058 / 0x16001258`（MMIO 口径**不加 `0x4_`**；由 `0x1087964 str w3,[x0,#0x58]` 写，x0=0x16000C00+ch*0x200） |
| 长度 | 4×u32（每 ch 一个 32-bit 寄存器，`str w3,[x0,#0x58]`；14-bit 有效） |
| 旧 → 新 | `44 10 00 00` → `c4 17 00 00`（LHSIZE=6084）；`LHSADD 0x16000C54` 保持 20 |
| 何时用 | **只在 A 之后**：A 重跑 init 却读回旧值，说明写者每次填 4164 → B 可验证「把 LHSIZE 强改 6084，画面/录制右 1/3 是否恢复」 |
| 风险 | ① 下一次 `0x10100e0` 若再跑会**覆盖回 area.size**；② 在流运行中改 MMIO 宽度可能撕裂当前帧 → 最好在 CE init 之后、出流之前（或模式切换窗口）写；③ 纯数据面，validator 不读 LHSIZE ⇒ 不会 fatal；④ 14-bit 截断：6084<0x4000 ✓ |
| 回滚 | 写回 `44 10 00 00`（4 ch） |

**为什么 A 比 B 好**：A 是读链的**真正输入**（`0x1087950` 只认 area.size），且同时会进 type1 expander 的 out+0x1a；B 只是往终端的 4 个影子寄存器硬塞，下一次 init 即被冲掉。**推荐：A → 重 init → 回读 LHSIZE → 若没变再 B。**

**若 live 读出 `area.size == 0x0010`（16，模板）** ⇒ **不要写 A/B**：area→LHSIZE 这一链不成立（或许 0x10100e0 根本没被调：static class type=1）；转去读 type1 的 expander 输出 / imgpipe `strip_info_r.h_pix` / LDIV `OHW[0]`（c1 §3.3 的 4–7 号面）。

---

## 6. 结论 / 打分（一句话）

- **◆ Q1 已闭环**：`0x172C8CC0` = CE「desc 5×qword + plan 0x4c」运行期请求头（0x7c B），唯一写者 `0x97cf90`；`desc+0x20` 来自 **id 13→rec 0x1EAFA1A0→[+8]=desc#22 0x1EAFA820→+0x20=0x1EAF3120**（静态字面量），**不是 shared A、不是 plan 现算**。
- **○ Q2 未解**：area.size 的运行期写者仍 0 命中（8 种新扫面全负）；`LHSIZE` 唯一写路仍是 `0x10100e0→0xac1570→0x10931a0→0x1087950`。
- **○ Q3**：跨核/RTOS/DMA 无 literal 痕迹；漏面集中在「指针经函数参数传走」。
- **Q4**：先 A（`0x4_1EAF3138` 4×u16 `44 10`×4 → `c4 17`×4，重 init）后 B（LHSIZE 4×u32）；若 live area.size=16 → 全废，别写。
- **打分**：链 ◆ 9/10；`area 指针=desc+0x20` ◆ 10/10；live area.size=4164 ○；写者 ○；A 条件成立 6.5/10；B 4/10；C1 1.5（勿投）。
