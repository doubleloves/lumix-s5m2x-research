# round11 · offline：残余模糊节点清理 + 三报告冲突仲裁（2026-12-18 晚）

> 2026-12-18 20:05–20:45｜子代理 `static-residue-cleanup`｜**全程只读离线**：未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM。
> **只写本文件** `work/round11/offline_static_residue_cleanup_20261218.md`；未改其它文件（临时反汇编脚本只在 `/tmp/srcres/`）。
> 代码 `work/compress_pr_app.bin`（36,160,000 B，sha256 首 16 **`75a4946f2b762f0b`**，capstone 5.0.7 逐指令）。
> 证据级：**◆** 逐指令/逐字节/纯算术/定点枚举｜**◇** 控制流 + 读数自洽｜**○** 缺 live 或未证。
> 读的对象/口径沿用 `offline_nodes_accept_pick_f2`、`offline_nodes_state_qualify`、`offline_nodes_pd_generation`：`S=0x1_15C893D8`、`D=0x1_15C89050`、`W=0x1_0F870000`、`W02[1]=u8@0x1_0F875C03`、`R=[S+0xC0]`、`P=[Punit0]=0x1_15C21A70`、`ctx=0x1_15C0C1E0`、`cam=0x1_172BC3E0`；**file**=镜像偏移，VA=file+`0x1_1CA36000`，PA=VA+`0x3_00000000`。

---

## 0. 一页纸（先看这一屏）

### 0.1 三条仲裁（A）

- **A1 ◆ `0x37FAB0` 的 arg2 = `&S+0xA8`（(A8,AC) 两 u32）**，**不是** center struct。`nodes-accept-pick-f2` 对；旧 FLAG 报告（`offline_list_flag_7a1 §3.1`）及 `MASTER_CHAIN_BIBLE §0.3-8/§2.4` 的「trim=center、空转、作废」**要撤回**。
  完整链：`0x3883E0 add x0,x21,#0xa8; str x0,[sp,#0x88]`（req=sp+0x70，req+0x18=&S+A8）→ `0x381DA8 x27=req` → `0x382094 ldr x4,[x27,#0x18]` → `0x382108 str x4,[sp,#8]` → `0x380FB0 0x38105C ldr x0,[sp,#0x168]; 0x381060 str x0,[sp]` → `0x380560 0x380868 ldr x2,[sp,#0x28d0]` → `0x37FAB0 x24=x2` → `0x37FCB4 ldp w0,w2,[x24]` 读的就是 **S+A8 / S+AC**。FLAG 错在把 0x381FB0 算出的 `x4=D+0x3c+4z` 当成 0x382108 存的值；**0x382094 把 x4 重载成 [req+0x18]**。center struct 另走 `x7=sp+0x11a` 给 0x380560（不是 trim）。
  **两口径 ns5 都 → B59**（定点）：A8/AC 口径（旧窗 A8=9822, AC=42081, anchor=8960, w0=33, s8=65075262）→ L=56、H=60 → 裁掉 B0 → count=1 → `0x37F4F8 cmp w5,#1; b.ls` 直接返 entry0=B59；center 口径 → L=H=60 → trim 空转 → count=2、flag=1 → `0x37F420`：|0−30|=30、|59−30|=29 → B59。**结论同、路径不同**；A8/AC 是 live 值（旧窗值非本窗），本窗若不同，trim 也可能不动/裁别的桶。
- **A2 ◆ δ 表确认**（定点、非名义除法）：`w0=33,K=144179,s8=(2^31+16)//33=65075262`；`δ=anchor−T`：
  | δ | bucket30 的 s16 | b*（s16=0 的桶） |
  |---:|---|---:|
  | 0 (ns5) | **−14..0** | **30** |
  | +55 (ns4 preview) | **11..25** | **29** |
  | −661 (假想) | **−315..−301** | **51** |
  | +536 | **229..243** | **14** |
  旧「+55→22..55」错（那是把 `δ·65536/K` 当作区间而非偏移；正确桶30区间=11..25，实测 s16=23 命中）。通用式见 §1.2：**名义** `b*=31+floor((T−anchor)/w0)`；**代码精确** `b*=floor((31w0+T−anchor)·s8/2^31)`（clamp），在 `(T−anchor)` 是 w0 整数倍时比名义式 **小 1**（ns5 δ=0 → 30 不是 31）。bucket30 ⇔ `Δ=base−T ∈ [δ−w0+1, δ]`；换 s16：`lo=ceil(((δ−w0+1)·65536−32768)/K)`、`hi=floor((δ·65536+32767)/K)`。δ 与 ±20 相交区间 **δ∈[−44,+76]**；bucket30 全落在 ±20 内 **δ∈[−13,+45]**。
- **A3 ◆ 权威 s16 = `ldrsh block`**（`0x37CA04` 填表读 / `0x383824` S30 读），**不是** `base−anchor`。fill 侧：`base=T[row]+((K·s16+0x8000)>>16)`（0x37C97C–98）；`score=clamp(((base−anchor+31w0)·s8)>>31,0,60)`（0x37C9B8–E8）。**从 base 反推**：`s16=round((base−T)·65536/K)`；连续误差 ±0.5·65536/K=**±0.227**，取整后最坏 **±1**（K>65536，可枚举成唯一/相邻）。**从 score/桶反推**：`s16≈((q−30.5)·w0+0.5−δ)·65536/K`，**中位误差 ≤ w0/2·65536/K = ±7.5**（w0=33）；用 `base−anchor` 当 s16 料会多付 `δ·65536/K` 的偏置（δ=+55 → **+25.0** s16）。桶 0/59 是 clamp 饱和（开区间）；同桶 s16 不唯一、0x380170 不看 s16。

### 0.2 B 的硬结论（都已定，◆）

- **`0x380170` 同桶选**：tier 0..3（u32 档，低档优先）→ 同档内 `dist²=(16·Δcol)²+(w23·Δrow)²` 最小 → 平局比 `record+4` base（大者胜；**mode==1 时小者胜**）→ **shape∈5..14 或 15 且初始选中的 record 在 rect 边上**时，改为在整桶里只挑「边界 record」，取 `|base−anchor|` 最小（平局取更负 signed diff）；最多 4 tier，全空才返 0。参考点不是 (col0,row0)：**flag=0 → center struct (sp+0x11a = D+0x3c+4z)**；flag=1 → center window 中点（0x380474）。seed 快路（0x3803F0）只在 `tier==centerTier ∧ W02[1].bit2==0 ∧ centerRecord.score∈{bucket,bucket+1}`，且距离本来就是 0，**无独立语义差**。
- **`[sp+0x11f]` 谜团解**：它就是 0x380170 的「flag」指针，**唯一置 1 = 0x37F7B8**（0x37F5E0 新候选扫命中时，经 x4 参数写入）；清 0 = 0x37F4E8（0x37F4E0 入口 `strb wzr,[x4]`）与 0x380D40。所以 flag=1 恰是「bit7=1 新候选扫命中」的延续，不是野指针/未知初始化。
- **`0x37EDD0`**：`u16[p8+0x12]>0x10 → 1`；否则桶 node 链两两比 `record.col/row`，存在 `|Δcol|≤1 ∧ |Δrow|≤1` → 1；否则 0（**1=留、0=丢**）。**两个调用点 0x37FE38 / 0x37FE74**；`W02[1].bit5=1` 时两点都直接跳过它（0x37FE30/0x37FE6C `tbnz #5`）。bit5 的 live 值仍要读。
- **list 的 count/flag 写者**：count 在合并收尾 0x37FE58 / 0x37FE88、trim 收尾 0x37FDFC、fallback 段 0x37FE9C–0x37FEDC 写 `[list+0x7A0]`；flag 只有两处写者 **0x37FE04←1**、**0x37FE98←0**（后者只在 0x37FE94 `cbnz w7` 不取即 count==0 时执行）→ **flag=0 ⇔ 合并后 count==0（走全桶 fallback）**；flag=1 时 count≥1。trim 空转/裁完 count≤1 仍 flag=1。**count==0** 只可能发生在 0x37FE94 那一点；fallback 后 count 变「非空桶数」。
- **`W02[1]` bits**：bit2 → 关 w22×2（0x37FB34）且关 seed 快路（0x3803F4）；bit5 → 跳 0x37EDD0；bit6 → 默认支强制走 0x37F5E0（0x37F524）；bit7 → 开 center window 尺寸（0x381F5C `tbz #7 → 0x382228` 写 0）并因此开关 0x37F5E0 的新候选扫。
- **arg6 = null-pick 默认记录**：`0x380560` 的 x6 = **`D+0x4E+4z` 的 4B 记录 `{u8 col,u8 row,u16 idx}`**（builder 0x386238–0x386254 同时写 `D+0x3c+4z` 的 center）。`D+0x4E` 是 **`col|row<<8` 的 center word**，`D+0x50` 才是 u16 idx；旧说「D+0x4E 的 u16 idx 被当 (col,row)」不对。0x380DD0 把它拷到 sp+0x120/122 后当作「中心 record」喂 0x37EE50 做 5×3 u32 面积门（found=0 的 code0/1/4 路）。
- **`S+10` hold**：写点三处：`0x3888F8 strb w1`（候选）、`0x388914 strb wzr`（另一路 0x38890C–0x38892C：同时置 S+0=1、`bl 0x326d00`）、`0x387D0C strb wzr`（reset 函数 0x387D00，caller 0x388080 / 0x38979C）。候选式 `w1` 见 §2.4；**不是**简单 seen。
- **`w19`（闸③ 左端）**：`B8==6` → 走 0x3836C0 专支；否则 `S+44==0x7FFFFFFF → 0x7FFFFFFF`；否则 `w19=(([sp+0x68]·S+44)/S+C8)/10`（无符号 udiv，再 `umull 0xCCCCCCCD>>35` 即 floor/10），`S+20==3` ×3，`w19=max(w19,1)`。`[sp+0x68]=0x353BA0()&0xffff`（cam+0xAA0==1 时返回 1；否则 0x350FC0 读/算 u16）。闸③ 是 `cmp w19,|S+3C|`。
- **`S+88/S+89/S+90/S+94` 全部来自 B8 行表**（file `0x1500DC0`，7 行 ×20B；[0x389F18]→行表，0x38947C–9C 拷）：S+84=[+0]、S+88=[+4] u32（低字节=S+88、次字节=S+89）、S+8C=[+8]、S+90=[+C]、S+94=[+10]。**B8=1(row1) → S+84=1, S+88=0x00000101（byte0=1,byte1=1）, S+8C=5, S+90=1, S+94=−1**。`S+89=1` 只在 row1；用在 0x3832E8：`cbnz → 0x3834FC`（0x7954C0→w27；w27==0 回 0x3832F0 的 0x7953F0 路；w28 用 0x795520）；S+89=0 行用 0x7953F0。**S+90/S+94 不是独立 live**：B8=1 ⇒ S+90=1、S+94=−1（0x389CBC `b.lt` 直接跳过 elapsed 比较）。
- **BC**：`0x387FE0` 返回 `floor((P_A8·P_6A + P_68/2)/P_68)`（0x387FE4–FFC），`0x3894D8 strh w0,[S+0xBC]`。q=22 时 BC=22 → 闸②=2·BC·W24/10=4q=88。
- **`0x37F5E0` vs `0x37F530`**：0x37F530 = 纯「entry.sum 最大」（并列取大 index，不读桶号/s16）；0x37F5E0 = 先 `bl 0x37F420`（|桶−30| 最小、并列取后）→ 若 `x22`（center window）`+2/+3` 两维非 0（bit7=1 才有）则从最后一条往前扫「window 内且 score 与相邻格（右/下/对角/左/上；按 col/row 边界分支）之一相等」的 record，命中则 **`x28=x26`（= last entry 0x37F7BC）且 *flag=1**，否则保持 argmin 结果。**mode 的最终读法**：0x381D90 的 per-(pass,zone) 栈上 `[sp+0x114]` → 0x382090 读出 → 0x3820A8 传给 0x380FB0 → 0x380FB0 存 → 0x380560 `[sp+0x28E8]` → 0x380898 给 0x37F4E0 作 w0；0x380954 再读给 0x380170 作 w24（只影响 mode==1 平局）；**没有全局 mode**。live 最省：读 `D+0x36F`（0x1_15C893BF）与 `D+0x58`；zone0 恒 mode2，zone1：D+0x36F=0→mode2、≠0→mode0。

### 0.3 只能 live 的最小集（C1）

| 要判什么 | 读哪里（0 改） |
|---|---|
| list count / flag / 各 entry 桶号+桶和 | 0x380560 帧、**0x3808A4**（`bl 0x37F4E0` 返回后）：`count=[sp+0x8C8]`、`flag=[sp+0x8C9]`；`entry[i]=sp+0x128+0x20i`；`rep=*(entry+8)`，`桶号=u8[rep+0x10]`，`桶和=u16[entry+0x18]`。或 0x3808A0 前 `x1=sp+0x128`。 |
| mode / D 向量 | 0x382090 前在 0x381D90 帧读 `[sp+0x114]`（按 pass/zone 循环）；或 `D+0x36F`、`D+0x58`、`D+0x36E`（应恒 0）。 |
| W02[1] bits | `u8@0x1_0F875C03`：bit2/5/6/7（另 bit3/4 也有人用）。 |
| trim 是否真裁 | `S+A8=0x1_15C89480`、`S+AC=0x1_15C89484`、`anchor=R+0x61CC`、`s8=R+0x61C8`；代入 §1.1 的 L/H。 |
| `S+10` 是否 1 | `u8@0x1_15C893E8`；配 `S+60=0x1_15C89438`、`S+E8=0x1_15C894C0`、`cam+0x2EA0=0x1_172BF280`、x20 对象（0x388310 的 x0；state 报告记作 P+0x88/8A/8C）的三个 u16；以及 S+12/14 vs S+70。 |
| `w19` | `S+44=0x1_15C8941C`、`S+C8=0x1_15C894A0`、`S+20=0x1_15C893F8`、`S+3C=0x1_15C89414`；`[sp+0x68]` 在 0x3830CC 读（=0x353BA0()&0xffff）。 |
| BC / P 字段 | `S+BC=0x1_15C89494`（u16）；`P_A8/P_68/P_6A` 读 `P` 对应 +0xA8/+0x68/+0x6A，核 `BC=(P_A8·P_6A+P_68/2)/P_68`。 |
| P vs T2 同代 | `memcmp(P+0xC0,R+0x6290)==0 ∧ memcmp(P+0x192C,R+0x7AFC)==0`；同拍 `S+14/S+80/S+30`、`P+0xC0+2*(0xC36*S80+S14)`。 |
| 行/资格/状态 | `S+98=…9470`、`S+4C=…9424`、`S+8C=…9464`、`S+78=…9450`、`S+A4`、`S+B4`、`S+BF`、`S+E8`；`cam+0x9EC=0x1_172BCDDC`、`cam+D38=…D118`、`D3C=…D11C`、`D40=…D120`、`cam+AA0=…CE80`、`cam+D54=…D134`。 |
| `AFM` / `*CD` / 9EC | `AFM=0x1_15C20BD0`；`*CD74658`（0x1_0FA3AF94）；cam+9EC 见上（U1/U6）。 |

### 0.4 新发现的静态可改点（单变量、DRAM-only、4B 回滚；C2）

| # | file: 原→新 | 语义 / 预期 | 条件/判据 |
|---|---|---|---|
| **N1** | `0x37FACC: f8 03 02 aa` → `f8 03 1f aa`（`mov x24,x2` → `mov x24,xzr`） | **关 trim**：0x37FCA8 `cbz x24 → 0x37FE94` → 不走 (A8,AC) 裁桶，flag=1、count 原样；之后照常走 mode/0x37F420。**新**，因为之前误以为 trim 空转。 | 先 live 读 S+A8/AC；若 L 很高（如 >30）且 pre-trim list 含 30 邻 rep，这一枪才有对象。ns5（L=56、list {B0,B59}）预期仍 B59，无差。 |
| **N2** | `0x37EDD8: 48 03 00 54` → `1a 00 00 14`（`b.hi 0x37EE40` → `b 0x37EE40`；0x37EE40 是 `mov w0,#1; ret`） | **单点强制 0x37EDD0 通过**（等价 bit5=1 但只改 1 处，两个调用点共用）；让「run 和≥32 但 rep 桶和≤16、无 close-pair」的段不再被丢。 | 先 live 读 list：若有被丢的 29–32 邻 rep（尤其分散在 29..32 各 8–12 的 run）。ns5 无对象（被丢的 10/17/24/35 是 run 和自身 <32，轮不到 0x37EDD0）。 |
| **N3** | `0x37FB38: 16 00 96 1a` → `1f 20 03 d5`（nop `csel w22,w0,w22,eq`） | **w22=32→16**（arg3=0 时；不再 ×2）。单独变量即可（旧文说「要和 0x37EDD0 两个变量」不准确：单条 nop 已到 16）。 | 只有 arg3=0（live: A4<10）成立；w22=16 → 和 16–31 的单桶 run 也可成 entry；仍受 0x37EDD0。 |
| N4 | `0x3802CC: 61 17 00 51` → `5e 00 00 14`（`sub w1,w27,#5` → `b 0x380444`） | 关 shape 5..15 的「边界重选」（0x380170 直接返 tier 内最优）。 | **当前 live shape(D58)=4 不走这里 → 今天无效，不投**；仅存档。 |

> 三条 N1–N3 都不改 s16/阈值，只改「哪些桶/哪些 record 进入 pick」；**它们都不能救「池里没有 ≤20」**（ns5 accepted min=69）。先 0 改读数再决定。
> **不要**：W24/BC/中心30（δ 未测）/s8C/强置 S4C；A1 已打、A2 语义已明，均非 ns5 解。

---

## 1. A 仲裁（逐指令/算术）

### 1.1 A1：0x37FAB0 arg2 的完整链与 ns5 两口径

**（a）链（全部 file 地址）**

| 步 | 指令 | 说明 |
|---|---|---|
| 0x3883D8–E4 | `add x0,x21,#0x84; str x0,[sp,#0x78]`；`add x0,x21,#0xa8; str x0,[sp,#0x88]` | req 基址=sp+0x70：req+8=&S+84、**req+0x18=&S+A8**（x21=S） |
| 0x381DA8 | `mov x27,x1` | 0x381D90 的 req=x1=sp+0x70 |
| 0x382094 | `ldr x4,[x27,#0x18]` | x4 = **&S+0xA8**（重载；此前 0x381FB0 的 x4 已作废） |
| 0x382108 | `str x4,[sp,#8]` | 0x380FB0 的 stack 参数 #1 |
| 0x380FB0 0x38105C–60 | `ldr x0,[sp,#0x168]; str x0,[sp]` | 该 arg → 0x380560 的 stack arg0 |
| 0x380560 0x380868 | `ldr x2,[sp,#0x28d0]` | 0x380560 帧=0x28d0，[sp+0x28d0] 即入口 sp+0=刚存的 &S+A8 |
| 0x38088C → 0x37FAB0 | `bl 0x37fAB0`（x2） | 0x37FACC `mov x24,x2` → 0x37FCB4 `ldp w0,w2,[x24]` = **S+A8 / S+AC** |

**反证 FLAG 的链错在哪**：FLAG §3.1 用 `0x381FB0 add x4,x2,x1`（=D+0x3c+4z）一直推到 0x382108。但 0x381FB0 之后 0x382094 明确 `ldr x4,[x27,#0x18]`，把 x4 重载为 &S+A8；0x382108 存的是重载后的 x4。`D+0x3c+4z`（center struct）实际只经 `x3` 给 0x380170（sp+0x11a），**不进 0x37FAB0**。FLAG 的 Unicorn「centerWord→L=H=60→空转」是拿错操作数跑出来的，撤回。

**（b）ns5 两口径（anchor=8960, w0=33, s8=65075262；A8=9822、AC=42081 为旧窗值 ○ 本窗未采）**

- `L=30+clamp((((A8−anchor)·s8)+0x40000000)>>31,−30,30)`：`(9822−8960)=862 → 30+26=56`；`H`：`42081−8960=33121 → clamp 30 → 60`。
- trim 扫桶号：L=56、H=60 → 只留桶号∈[56,60] 的 entry → 丢 B0，count 2→1（flag=1）→ 0x37F4E0 的 `0x37F4F8 cmp w5,#1; b.ls` → **entry0 = B59**（不看 mode/flag）。
- 若按 center 口径（`w0=0x01B00A16=28,314,134`，cx=22,cy=10,idx=432 的例子；w2=[x24+4]=zone1 center 同量级）：`clamp → 30` → L=60、H=60；0x37FD34 找不到桶号≥60 的 entry → trim 空转；count=2、flag=1 → 0x37F4E0 default（mode2）→ `0x37F5E0` → `0x37F420`：|0−30|=30、|59−30|=29 → **B59**（next `0x380170` 在 B59 桶链里选）。
- **都要 B59**。但注意：此前据「trim 空转」写的「count=2 确定性」只在错误口径下成立；**真口径下 ns5 的 count 可能是 1**（取决于 live A8/AC）。这正是 N1 的由来。另：即使 trim 后 count=1、flag=1，0x37F4E0 先判 count≤1 → 与 flag 无关。

**（c）live 判据（一行）**：在 0x3808A4 同拍读 `S+A8/AC`、`R+0x61CC`、`R+0x61C8` 与 `[sp+0x8C8] count/[sp+0x8C9] flag`；或 0x382108 前读 x4（应等于 0x1_15C89480）。

### 1.2 A2：δ 的桶界（定点枚举 + 闭式）

**代码式**（0x37C97C–0x37C9E8）：
```
Δ = base − T[row] = ((K·s16 + 0x8000) >> 16)          # 算术右移，round
q = clamp( ((Δ − δ + 31·w0) · s8) >> 31 , 0, 60 )     # δ = anchor − T
bucket = (q == 60 ? 59 : q)                            # 0..59
K=R+0x61B8, w0=R+0x61C4, s8=R+0x61C8, anchor=R+0x61CC, T=R+0x616C+4row
```
`w0=33`：`s8=(2^31+16)//33=65075262`，`33·s8=2^31−2`。因此 `ceil(b·2^31/s8)=33b+1`、`ceil((b+1)·2^31/s8)−1=33(b+1)`（b≥1）：
```
score=b (1..58)  ⇔  Δ − δ + 31·w0 ∈ [33b+1, 33b+33]
                 ⇔  Δ ∈ [δ+(b−31)w0+1, δ+(b−30)w0]
bucket 30 ⇔ Δ ∈ [δ−w0+1, δ] = [δ−32, δ]
```
`s16` 闭式（`Δ` 是 round）：
```
lo(b) = ceil( ((δ+(b−31)w0+1)·65536 − 32768) / K )
hi(b) = floor( ((δ+(b−30)w0)·65536 + 32767) / K )      # b=1..58
b=30: lo=ceil(((δ−32)·65536−32768)/K), hi=floor((δ·65536+32767)/K)
```
b=0（score clamp 0）与 b=59（score 59/60）是开区间，不能套上式。

**b*（s16=0 的桶）**：
```
精确: b* = clamp( floor( (31·w0 − δ) · s8 / 2^31 ), 0, 60 )   (→ 60 记 59)
名义: b* = 31 + floor((T−anchor)/w0)   = 31 + floor(−δ/w0)
```
w0=33 时：**δ 不是 33 的倍数 → 名义式=精确值**；**δ 是 33 的倍数（含 0）→ 精确值比名义小 1**（s8 略小于 2^31/w0）。所以 δ=0 的 b* 是 **30**（不是 31），实测 s16=0→score30 印证；+55→29、−661→51、+536→14 名义与精确一致。
（`31w0+T−anchor = 31·33−δ`；用 `floor((31w0+T−anchor)·s8/2^31)` 最稳。）

**δ 与合格区间**：定点枚举/闭式验过：bucket30∩[−20,20]≠∅ ⇔ **δ∈[−44,+76]**；bucket30⊆[−20,20] ⇔ **δ∈[−13,+45]**。δ=+55 的 bucket30=**11..25**（实测 s16=23 在 25 内 ✓）；旧 22..55 错。

**一桶的 s16 宽**：`w0·65536/K = 33·65536/144179 ≈ 15.0`；即桶号只给 ±7.5 s16 的分辨率。`|s16|≤20` 的 41 个整数落在桶 29..32（w0=33,δ=0：29 有 6 个、30 有 15、31 有 15、32 有 5）。w0=34 时（ns1/24mm：K=150733）30=[−14,−1]、31=[0,14]（**w0、K 随 q 变，不要跨窗套**；同一 w0 换 K 边界也会动）。

### 1.3 A3：s16 的两套口径与反推误差

- **权威**：`s16 = (int16) *(P_block + 0xC0 + 2·(0xC36·pass + idx))`。fill 入口 0x37CA04（`ldrsh w17,[x3,#0xc0]`）与消费 0x383824（S30）读同一张 **P**（`P=[Punit0]`）block 表；`S80=pass`、`S14=idx`。**不是 R/T2**（可差一代）。
- fill：`base = T[row] + ((K·s16 + 0x8000)>>16)`；`T[row]=u32[R+0x616C+4row]`。**所以 `base−T` 才是 s16 的量化像；`base−anchor = (base−T) − δ`。**
- **由 base 反推**：`s16 = round((base−T)·65536/K)`。base 取整误差 ±0.5/1 个 base 单位 → `±0.5·65536/K=±0.227` s16；`K>65536` 时用区间 `lo=ceil(((b)·65536−32768)/K), hi=floor((b·65536+32767)/K)`（b=base−T）可得唯一/相邻，**最坏 ±1**。
- **由 score 反推**：score=q（1..58）⇔ `base−anchor ∈ [(q−31)w0+1, (q−30)w0]`（w0=33）→ `s16 ≈ ((q−30.5)w0 + 0.5 − δ)·65536/K`，**±w0/2·65536/K = ±7.5 s16**；桶 59（score 59/60）与桶 0（clamp）更宽。
- **常见错**：把 `(base−anchor)` 当 s16 → 偏 `δ·65536/K`（δ=+55 → +25.0 s16）；δ=0 时两式才一致。**跨代**（R/T2 的 base/score 是旧代，P block 的 s16 是新代）误差无界，必须同代 memcmp。**s16=0x7FFF 是 invalid 哨兵，不是值。**

---

## 2. B 逐项结论

### 2.1 `offline_nodes_accept_pick_f2` §5 的 14 项

| # | 项 | 结论 | 级别 |
|---:|---|---|---|
| 1 | list count/flag/entry rep 桶号/桶和 | 语义与读法已定（§0.3 行1）；live 值未采 → **只能 live**：0x3808A4 `[sp+0x8C8/8C9]` + `entry[i]` | ◇/live |
| 2 | `[sp+0x114]` / D+0x36e/36f mode | 静态：D+0x36E≡0（zone0 恒 mode2）；D+0x36F=1 仅在 augment（0x386878，count==1∧w13≠0∧shape∈{0,2,3,4}）→ zone1 mode0；D58=1 clone→两者0→都 mode2。最终读者 `[sp+0x114]`。D+0x36F/D58 live | ◆条件/live |
| 3 | arg2 是 &S+A8 还是 center | **仲裁 = &S+A8 (A8,AC)**；FLAG 错 | ◆ |
| 4 | S+44/[sp+0x68]/[sp+0x7c]/S+20 | w19 式已定（§2.5）；[sp+0x7c] 不是 w19（0x3830C0 置 0、0x383310 仅 B8==5 置 0x7FFFFFFF）。**live**：S+44、S+C8、S+20、`[sp+0x68]` | ◆式/live |
| 5 | S+10 live / S+6C / S+90/94 | S+10 式见 §2.4；S+90/S+94=行表(B8)：B8=1→1/−1；S+6C 写点 0x389E60←1、0x389C70←1、0x389874←0、0x389BB0←0。`S+10/S+6C` 值 live | ◇/live |
| 6 | P block s16 同代 vs R/T2 | **只能 live**：同拍 memcmp(P+0xC0,R+0x6290)、memcmp(P+0x192C,R+0x7AFC) + S14/S80/S30 | ○/live |
| 7 | `0x380170` 桶内选 | **已解** §0.2 / §2.6 | ◆ |
| 8 | `0x37EDD0` / bit5 | 语义/两调用点/bit5 跳过已解；**bit5 与 close-pair 频度只能 live**（W02[1] bit5） | ◆语义/live |
| 9 | W02[1] bit6/bit7 | bit6→0x37F5E0；bit7→center window 尺寸（0x381F5C）。**值 live**：u8@0x1_0F875C03 | ◆语义/live |
| 10 | 0x37F5E0 新候选扫 | 条件/覆盖语义已解（§2.7）；**bit7 live**（0x1_0F875C03 bit7）。此前 13:37=0 需在 60p 新窗复核 | ◆条件/live |
| 11 | arg6 默认记录 | **已解**：D+0x4E+4z=`{col,row,idx}` center record（D+0x4E=col\|row<<8，D+0x50=idx）；非「idx 当 col/row」 | ◆ |
| 12 | S+BC / P_A8/P_68/P_6A / q | BC 式已验（§0.2）；**live**：S+BC 与 P 字段 | ◆式/live |
| 13 | count≤1 的 entry0 与 flag/mode 先后 | **已解**：0x37F4F8 `cmp w5,#1; b.ls 0x37F56C` 先于 mode/flag → entry0 | ◆ |
| 14 | acc 是否溢出 280 | 容量 280＝(0x28d0−0xe88)/0x18；0x3807E4 `cmp w19,#0x117` 只 cset 给日志，不拦。**全 41×19 shape4 上限正好 2×(ceil41/3)×(ceil19/2)=280**；本窗 live C0+C1=97 → 194<280。**live 读 w19@0x3807E4** | ◆结构/live |

### 2.2 `offline_nodes_state_qualify` §9 U1–U18

| ID | 结论 |
|---|---|
| U1 9EC/D38/D3C/D40 | **只能 live**：cam+0x9EC/D38/D3C/D40、ctx+0x6F0、AFM、*CD74658（地址见 §0.3）。 |
| U2 S+10 精确式/live | **式已追到指令级（§2.4）；live 值未采**（S+10、S+60、旧 S+10、cam+0x2EA0、S+E8、x20 的 +0x88/8A/8C 三 u16）。 |
| U3 S+44/w19/[sp+0x68] | **式已定（§2.5）**；`[sp+0x68]=0x353BA0()&0xffff`（cam+0xAA0==1→1；否则 0x350FC0）。8400=336×10000/400 与 S+44 写法一致。**live**：S+44、S+C8、S+20、[sp+0x68]；[sp+0x7c] 与 w19 无关。 |
| U4 D+0x36E/36F | **静态**：0x36E 恒 0；0x36F=1 仅 augment；D58=1→都 0；**live** 读 D+0x36F、D+0x58（预期 D58=4→0x36F=1，待证）。 |
| U5 `[list+0x7a1]` | **只能 live**（§0.3 行1）。 |
| U6 B8=3 / AFM=3 | 静态：B8=3 行 S8C=0、retention 允许；入口 AFM=3→0x33D464 写 CD=3。**是否 60p 出现只能 live**（AFM=0x1_15C20BD0、*CD74658）。 |
| U7 B8=0 hold/count | 半静态：row0 S+88.low=0 → 0x387C00(0)=0；**但 0x388860 `csel w0,w0,w27,ne` 还有 w27 回退**（w27∈{0,1}，来自 0x38880C/0x388CAC 两条路），**所以「row0 hold 恒 0」不能当 ◆，降为 ◇/live**。S4C≡0 等仍是 live。 |
| U8 state7 saved / req+0x30 | 静态公式已给（state 报告 §0-3）；**live**：ST+0x30/34、D+0x1c、S+89、[0x387FD8]+0x24D。 |
| U9 0x3847D0/0x384CF4 live | **只能 live**：ST+0x38、S+0x70/71、R+0x616C+4row、ST+0x30/34/20/24/28。 |
| U10 S+94 elapsed | **静态定**：行表给；B8=1→S+94=−1 → 0x389CBC `b.lt 0x389DCC` 直接跳过 elapsed 比较（→B8 分派）。无需单独 live。 |
| U11 S+89 g 路 | **静态定**：B8=1→S+89=1→0x3834FC（0x7954C0→w27，0x795520→w28）；其余行→0x7953F0。getter 返回值 live。 |
| U12 cam+D54、W02 bits | **只能 live**。 |
| U13 S+6C/S+20/S+9C/S+6D | 写者/语义静态；**值 live**。 |
| U14 A4=1 原由 | **只能 live**：S+A4/A0、P_obj+0xB0、cam+0x2F4F bit2、W+0x5CA6。 |
| U15 0x388100 分支命中 | **只能 live**（S+9C、D56/58、cam+AA0、P+3188）。 |
| U16 state8 门 | 式静态（T8=20q、u16[D+0x1C]）；**live**：ST+0x1E、D0/S74、B8、s78。 |
| U17 30p 联合 | **只能 live**（30p 窗 A4/B4/S10/S98）。 |
| U18 B8=4→0x38A200 | 静态路径已知（CD=4 不 re-arm）；**live**：*CD、BF、EC、P+0x74、S+B4。 |

### 2.3 `offline_nodes_pd_generation` K1–K12

| ID | 结论 |
|---|---|
| K1 T2/u1/b1 vs P block 同代 | **只能 live**（§0.3 memcmp 行）；静态只能证「P 与 R 是两份不同存储」。 |
| K2 valid 子集 P̄/A/d0/hdr/w0/w3 | **只能 live**（A 缓存 `0x1_15C85810+0x1244+2idx`、B `+0x618+4idx`、hdr `0x1_15C2D354+0xE2B8*s`、x4 `0x1_16CC3FB0`、s16、S80、recval）；公式在报告 §2。 |
| K3 v6 物理含义 | **只能 live/硬件**（joint hist）；静态不命名。 |
| K4 u32 细桶 + w6×u32×w11×R | **只能 live**（新桩）。 |
| K5 4 phase 一致性 | **只能 live**（DTO 四相原值）。 |
| K6 1138→76→19 映射 | **只能 live/硬件**；现有行分布无断裂（◇）。 |
| K7 `w11==1∧R≠0` 质量 | **只能 live**。 |
| K8 M2 支 / +0x155F | 静态：M2 仅 block0 写 `+0x155F`、read-only→无消费者；**是否生效 live**（W+0x5C03 bit0、DTO+0xA074/0xA07E、block0+0x155F）。 |
| K9 w27/v12 | **只能 live**（v12 hist / w27 f1 1→0 单变量试验）。 |
| K10 A/d0 支别 | 静态分支在（lens class/0x87&0x70）；**live**：lens+0x2AC、lens_info+0x87、+0x398、u32[0x1_16D2EFF0]。 |
| K11 30p s16/m/P̄ | **只能 live**（同拍 S30/S80/S14/block0/1/P_A8/P_68/A/B）。 |
| K12 CE raw stats 受 SDM 几何 | **只能 live**（SDM 单字段 A/B + x4/elem hist）。 |

### 2.4 `S+10` hold：写者/候选式（新追）

**写点**：`0x3888F8 strb w1,[S+0x10]`（正常候选）；`0x388914 strb wzr,[S+0x10]`（另一路 `0x38890C–0x38892C`：同时 `str w1,[S+0]` 置 S+0=1、`bl 0x326d00`）；`0x387D0C strb wzr,[x19+0x10]`（reset 函数 `0x387D00`：连清 S+0/S+4/S+0x10/S+0x16/S+0x18；caller `0x388080`（S+98==0）与 `0x38979C`（s98=5 支））。

**候选式（0x38884C–0x3888FC）**：
```
cand = 0x387C00(S+B8) & 0xff          # B8∈{1,4,6} 且 ((u16[0x15C20988+8]&0xffff0fff)−4)≤1 且 cam+0x2E74==3 →1
if cand == 0: cand = w27               # w27∈{0,1}：0x38880C（旧 S+10≠0）/0x388CAC（旧 S+10==0）两路的回退旗标
w1 = (S+0x88 low != 0) ? S+0x88 low : cand
if x20 != NULL: 要求 u16[x20+0x88] == u16[x20+0x8A] == u16[x20+0x8C]，否则 w1=0  # 0x388870–0x388884 / 0x388DD8–E4（x20=0x388310 的 x0；state 报告记作 P 三值）
if S+0x60 == 0 && B8 == 5: w1 = 0                                        # 0x38888C–0x388898
# 0x3888AC: if old S+10 != 0 → 跳过状态迁移门；else:
#   旧状态 = u32[S+0xE8]；新状态 = u32[cam+0x2EA0]
#   if (old,new) ∈ 下面的 pair 集 → w1=0（0x388E00）
S+0xE8 = 新状态；S+0x10 = w1
```
**迁移门 pair（◆，0x3888B4–0x388EA8 逐支）**：`2→1；3→{1,2,4}；4→1；6→{5,7}；7→5；9→{8,10}；10→8；11→{12,13}；14→15；16→17；18→19`（其他不压）。注：只有 old S+10==0 时做这个检查。

**读侧后果（不变）**：0x388938 `cbnz` → 0x388BD8 用旧 S+4、**不写 S+12/14**（0x38894C/954 只在 S+10==0）；0x3834B4 跳 `ctx+0x580=w23`；s98 FSM 3→4、5→4 看 S+10。
**live 必读**：S+10、S+E8、cam+0x2EA0、S+60、x20 的 +0x88/8A/8C、w27（或复算两路条件）。
**对 U7 的更正**：row0 的 S+88.low=0 只让 `0x387C00(0)=0`；随后 `0x388860 csel w0,w0,w27,ne` 会回退 w27（可能=1）。state_qualify §7「row0 hold 恒 0」**降级 ◇/live**。

### 2.5 `w19` 精确式（逐指令核对）

```
w19:  (B8==6) → 0x3836C0 专支（0x379650 判定；w19=[x21+0x6A]*0x2D 等，见 0x3836C0）
      else:
        x = u32[S+0x44]
        if x == 0x7FFFFFFF: w19 = 0x7FFFFFFF                         # 0x383294–9C → 0x383848
        else:
          t  = (u32[sp+0x68] * x) /u u32[S+0xC8]                     # udiv 0x3832B0
          t  = (t * 0xCCCCCCCD) >> 35                                # umull+lsr #0x23 = /10
          w19 = (S+0x20 == 3) ? 3*t : t                               # 0x3832C4–CC
          w19 = max(w19, 1)                                           # csinc 0x3832D0–D4
```
`[sp+0x68] = 0x353BA0() & 0xffff`（0x3830C4–CC）：0x353BA0 读 cam+0xAA0==1 → 返回 1；否则尾调 0x350FC0（读 u16 缓存 `*[0x351040]`；==0xFFFF 时用 0x794E40 算出并缓存）。
闸③：0x383384 `cmp w19,|S+3C|`（`w0=|S+3C|` 在 0x38334C–54），`b.ge 0x383D50` 命中；不过则 `0x38338C` 用 w6·w19 限步写 S+3C。
`B8==6` 专支（0x3836C0）不走上表；本窗 B8=1 不走。**live**：本窗 S+44=8400（=336×10000/400；S+89=1 路 0x389A3C）、S+C8=60、S+20、[sp+0x68]（需 0x3830CC 断点）。旧「|S34|≥|S3C|」仍错。

### 2.6 `0x380170` 同桶多条怎么选（◆）

输入：`x0=&R+0x61CC`(anchor)、`x1=entry`、`x2=rect(col0,row0,w,h)` 指针、`x3=center struct {u8 cx,u8 cy,u16 idx}`（=sp+0x11a）、`x4=center window {u8 cx,u8 cy,u8 w,u8 h}`（=sp+0x110）、`x5=block`、`x6=T1 record 表基址`、`x7=shape`；栈 `[+0]=w23=u8[S−8]`、`[+8]=mode(w24)`、`[+0x10]=&[sp+0x11f]`(flag)。

1. `x19=[entry+8]`（rep 桶）；`x22=cx,x21=cy,x4=u16[idx]`；`x7=x6+16*idx`（center record）；`w5=block+0x628+4*idx`（center tier）。**flag=1** → 0x380474：取 `x4=center window` 中点 `cx'=[x4]+([x4+2]>>1), cy'=[x4+1]+([x4+3]>>1)`，`idx'=cy'*41+cx'`，再回 0x3801C8（参考=该中点）。
2. `for tier=0..3`：若 `w5==tier` 先走 seed 快路（0x3803F0：bit2==0 且 center record 的 score==rep桶号 或 +1 → 直接取 center record；否则扫链）；否则遍历桶链（`x3=[x19]; x3=[x3]`，节点 `+0x10`=record；命中 `u32 tier==tier`）：
   `dist² = (16·(rec.col−refcol))² + (w23·(rec.row−refrow))²`（0x380230–0x38024C；w23=u8[S−8]；flag=0 参考=§1 的 center；flag=1=window 中点）。
   取 **最小 dist²**；`dist==best` 平局：`base=rec+4` **大者胜**；**mode==1 时小者胜**（0x3802A4）；`dist==0` 立即定（0x38042C）。
3. 一旦本 tier 选出 x0≠0：
   - shape∈5..14 或 15：若 x0 在 rect 边上（col∈{col0,col0+w−1} 或 row∈{block+6, row0+h−1}，0x3802D8–0x380330）→ 到 0x380334：**在整桶节点链（跨 tier）里只保留边界 record，取 `|rec.base − anchor|` 最小**（平局取 signed diff 更负者）；否则返回 x0。
   - 否则返回 x0。
4. 4 个 tier 都没 record → 返回 0（caller → null-pick → D+0x4E 默认 record）。

**tie/优先级汇总**：tier 低档 > 高档；同 tier dist² 小 > 大；平局 base 大（mode1 反转）；边界路径 abs(base−anchor) 小（平局更负）。**不看 s16**；s16 门在回到 0x380560 之后。
**对 MASTER §2.4 的更正**：flag=0 的参考不是 zone 左下 (col0,row0)，而是 center struct（x3=sp+0x11a=D+0x3c+4z 的夹紧副本）；x25=rect 只用于边界比较。flag=1 参考=center window 中点。

### 2.7 0x37F5E0（新候选扫）逐条件 / 与 0x37F530 的差别

- 0x37F530：`entry.sum` 最大；并列取大 index（从后往前扫，严格 > 才换）；只读 entry+0x18。**不读桶号/s16、不走 0x37F420 之后**。
- 0x37F5E0：`bl 0x37F420` 得 x28（argmin |rep桶−30|，并列取后）。然后 `x22`（center window，sp+0x110）非 0 且 `[x22+2]/[x22+3]` 两维非 0 时（=bit7=1 时 0x381F70 才从表写 dims，否则 0x382228 写 0）：从 `last entry` 往前扫（`x26=entry[count−1]`，0x37F628）每个桶链的 record：col∈[x22[0], x22[0]+w−1] 且 row∈[x22[1], x22[1]+h−1]、且 **score（record+0xC）与相邻格（右 idx+1 / 下 idx+41 / 对角等；按 col==0 / row==0 边界分支比较，0x37F760–0x37F8F8）之一的 score 相等** → 命中：`strb 1,[x4]`(→[sp+0x11f])、`x28=x26`（**last entry**，不是该 record 所在 entry）；回 0x37F56C。未命中 → 保持 0x37F420 的结果。
- **所以**：0x37F530 = 「最大桶和」；0x37F5E0 = 「argmin|b−30| + 可选新候选扫（命中就改 last + flag=1 → 0x380170 走 window 中点）」。mode 的最终读法见 §0.2；`D+0x36e/36f` 只是 mode 上游。

### 2.8 list 的「桶号/和」是哪个对象（live 读点，补 accept §5-1）

- 0x380560 的 list = **`sp+0x128`**（`0x38067C str x2,[sp,0x98]`）；长度 0x7A8。
- `+0x7A0=count` → **`[sp+0x8C8]`**；`+0x7A1=flag` → **`[sp+0x8C9]`**（0x380A8C/0x3809D8 直接读，印证）。
- `entry[i] = sp+0x128 + 0x20*i`；`+0x8`=代表桶指针 p8；`p8+0x10`=u8 桶号（0x37F420/0x37F478 用 `ldrb`）；`entry+0x18`=u16 桶和（0x37F548）；`entry+0/0x10`=p0/p10 桶指针。
- 最省：**0x3808A4**（`bl 0x37F4E0` 返回后；此时 **x0=选中 entry**，下一条 `mov x20,x0` 之后才是 x20）读 `[sp+0x8C8]/[sp+0x8C9]`；`[x0+8]→[+0x10]` 桶号、`[x0+0x18]` 桶和；遍历 `sp+0x128+0x20i`。0x3808A0 前 `x1=sp+0x128`、w0=mode。
- 注意此时 SP 仍是 0x380560 的 SP（0x380560 未返回）；x0 选中 entry 的桶号也可在 0x3808A4 后按上述 `[entry+8]->+0x10` 取。

---

## 3. C：结论

### 3.1 真的只能 live（按「一次同拍读完」分组）

1. **pick 现场（最高信息量）**：0x3808A4 → `[sp+0x8C8]count`、`[sp+0x8C9]flag`、`entry[i]@sp+0x128+0x20i`（rep 桶号/和）、x20/桶号；0x380898 前的 `[sp+0x28E8]`=mode；0x3808A0 前 `x1=list`。
2. **trim 现场**：0x382108 前 `x4`（应=`0x1_15C89480`）、`S+A8/AC`、`R+0x61CC`、`R+0x61C8`；算 L/H（§1.1）。
3. **W02[1] 位**：`u8@0x1_0F875C03`（bit2/3/4/5/6/7）；`dot D+0x36E(…93BE)=0`、`D+0x36F(…93BF)`、`D+0x58=D58`。
4. **hold/w19/BC 三组**：`S+10=…93E8`、`S+E8=…94C0`、`cam+0x2EA0=0x1_172BF280`、`S+60=…9438`、`record+0x88/8A/8C`；`S+44=…941C`、`S+C8=…94A0`、`S+20=…93F8`、`[sp+0x68]@0x3830CC`、`S+3C=…9414`；`S+BC=…9494`、`P_A8/P_68/P_6A`。
5. **同代**：`P` block（`P+0xC0`/`P+0x192C`）vs `R`（`R+0x6290`/`R+0x7AFC`）memcmp；`S+14=…93EC`、`S+80=…9458`、`S+30=…9408`。
6. **行/资格 FSM**：B8、9EC/D38/D3C/D40、AFM、*CD、A4/B4/BF/EC、S+78/4C/8C/98/6C/6D/20/9C、ST+0x30/34/38/1E。地址见 §0.3 与 state 报告 §9。
7. **管线/池**（K 组）：P̄/A/d0/hdr/w0/w3 + x4 + v6/v4/v8/v11/v12 + 30p 联合；只能 live 桩。

### 3.2 新发现的静态可改点（4B、单变量、DRAM-only、原字节可直接回滚）

| # | 站点(file 原字节) | 新字节 | 改什么 | 期望 / 适用窗口 | 不适用（今天 ns5） |
|---|---|---|---|---|---|
| **N1** | `0x37FACC: f80302aa` | `f8031faa` (`mov x24,xzr`) | 0x37FAB0 关 trim | 若 live L 高（如 S+A8>anchor+~40）裁掉 29–32 邻 rep，则 list 保留 pre-trim 全桶 → 0x37F420 有机会选近 30 | ns5（L=56、list{B0,B59}）→ argmin 仍 B59；先 live 读 A8/AC+list |
| **N2** | `0x37EDD8: 48030054` | `1a000014` (`b 0x37EE40`) | 0x37EDD0 恒 1 | 解锁「run 和≥32，但 rep 桶和≤16 无 close-pair」的段（等于是给 bit5 一个单点开关） | ns5 无对象（10/17/24/35 自身 run 和<32，轮不到此门）；先 live list |
| **N3** | `0x37FB38: 1600961a` | `1f2003d5` (nop) | w22 32→16（arg3=0 时） | 让 16≤单桶和<32 的 run 也成 entry；仍受 0x37EDD0 | ns5 的 10/17/24/35 和=2/2/2/4<16，无对象 |
| N4 | `0x3802CC: 61170051` | `5e000014` (`b 0x380444`) | 关 shape5..15 边界重选 | 只 shape∈5..15；当前 D58=4 不经过 → **今天不投** | — |

- 推荐顺序：**先 0 改同拍读 list + S+A8/AC + W02[1] + mode** → 若 trim/0x37EDD0 确有对象再上 N1/N2（一次一个；4B 写前读回、失败写回原 4B）。N3 先看桶和分布（是否有 16–31 的 run）。
- 这些都不动 `s16`、W24、BC、S+8C、S+4C；不解决「accepted 池没有 ≤20」。没有发现能静态直接把 s16 降到 ≤20 的单变量。
- 原有候选复核：A2 只改 0x380898（0x37F4E0 的 mode）有效域仍仅 `mode∉{0,1,3} ∧ count≥2`；若 ns5 真被 trim 成 count=1 → **A2/A1 都无对象**（0x37F4F8 先返 entry0）。A1 已打；u32 门 `cmp w0,#2` 仍只对别的窗。

### 3.3 对旧文的更正清单（只在本文件声明；不改其它报告）

1. **MASTER_CHAIN_BIBLE §0.3-8 / §2.4「trim=(center)、空转」** 作废 → arg2=&S+A8（(A8,AC) 生效口径）；FLAG §3.1 的 Unicorn 结论作废（原因=把 0x382108 的 x4 当 0x381FB0 的 x4，实际 0x382094 重载）。
2. **MASTER §2.4 的「0x380170 flag=0 → 参考=zone 左下(col0,row0)」** 错 → flag=0 参考=center struct (sp+0x11a)；flag=1 参考=center window 中点。
3. **accept §2.1/§5-11「D+0x4E 的 u16 idx 被当 (col,row)」** 错 → `D+0x4E=center word {col,row}`，`D+0x50=u16 idx`，4B 记录整体是 center record。
4. **state_qualify §7「row0 hold 恒 0」** 降级 → 0x387C00(0)=0 之后还有 w27 回退（§2.4）；需 live。
5. **B8=1 的 S+90=1 / S+94=−1 不是独立 live**（行表决定）；row 表在 `0x1500DC0`，[0x389F18] 指向它。
6. 0x37F420 的「并列取后」、0x37F530「并列取大 index」等仍按 FLAG/accept 口径（复验一致）。

---

## 4. 复核/复算（纯只读，Python 3；不需要相机）

```python
K,w0 = 144179, 33
s8 = (2**31 + w0//2)//w0         # 65075262
def score(s16, delta, T=8960):
    base = T + ((K*s16 + 0x8000) >> 16)
    q = ((base - (T+delta) + 31*w0) * s8) >> 31
    return max(0, min(60, q))
def rng(delta):
    xs=[s for s in range(-1000,1000) if score(s,delta)==30]
    return min(xs), max(xs)
# 验：rng(0)==(-14,0); rng(55)==(11,25); rng(-661)==(-315,-301); rng(536)==(229,243)
# b*: 精确 = floor((31*w0 - delta)*s8 / 2**31)
# 闭式 s16: lo=ceil(((delta-w0+1)*65536-32768)/K); hi=(delta*65536+32767)//K
# s8 反推:  (K*s16+0x8000)>>16 == delta_base ；K>65536 → 逐 base 反查唯一/相邻
# trim: L=30+clamp(((A8-anchor)*s8+0x40000000)>>31,-30,30)  (H 同 AC)
```

**复核的指令锚（file）**：A1 0x3883E0/0x381DA8/0x382094/0x382108/0x38105C/0x380868/0x37FACC/0x37FCB4；A2 0x37C97C–0x37C9E8（base/score）、0x37C560–0x37C5A4（K/w0/s8）、0x37C740/0x37C530（X8/X24）；A3 0x37CA04（ldrsh）、0x383824（S30）；0x380170 全函数 0x380170–0x380470；0x37EDD0–0x37EE4C + 0x37FE24–0x37FE90（bit5）；0x37F4E0–0x37F5E0 + 0x37F7B8；0x37F530–0x37F5C0；0x38884C–0x388EAC（S+10）、0x387C00–0x387D40；0x3830A0–0x3833B0（w19）、0x3836C0（B8=6）；0x387FE0–0x388000（BC）、0x3894D8（写 BC）；0x38947C–0x38949C（行表）。

**自检**：本文件为唯一新建/修改的仓库文件；`work/compress_pr_app.bin` 仅只读；未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM。
