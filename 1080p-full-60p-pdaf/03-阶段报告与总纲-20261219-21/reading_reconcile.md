# round11 · u214：7 处读数不一致对账（静态 + JSON + 公式回放）

> 2026-12-16 18:16–18:4x｜**全程离线**：未连相机、未跑 stage/apply、未写 NAND/EEPROM。**只写本文件**。
> 读入：`work/round11/{pd4_read_60p_rec.json, pd2_read_60p_rec.json, s74_read_60p_afzone2.json, drop_read_60p_rec.json, drop_read_60p_afzone.json, drop_read_30p.json}`、`pcur_s74_sentinel.md`(u205)、`payload_block_chain.md`(u199)、`payload_producer.md`(u202)、`score_zero_root.md`(u194)、`grid_4119_4113.md`(u195)、`state0_misc.md`(u196)、`main_score_reconcile.md`(u206，18:20 落盘)、`pblm_gate_static.md`(u207，18:21 落盘)、`pb_probe_plan.md`(u204)、`pd4_probe_plan.md`、`drive_predict.md`(u212)、`flow_master_v2_20261216.md`、`BACKFILL_11950_NOTE.md`、`work/s9port/probe/v95pd4|v95pd2|v95pb/README_*.md`、`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）。
> 地址口径：**file** = app 镜像文件偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、`Punit=0x1_15C21A70`、`D=0x1_15C89050`、`W=0x1_0F870000`、`PD_CTX[slot]=0x1_15C22500+slot*0xE2B8`、`desc 表=0x1_1DF36CF8`。本文地址一律 **file**。
> 证据级：**◆证实**（逐指令/逐字节/读数直读）｜**◇推断**（控制流+读数自洽）｜**○待证**（缺 live 值）。
> ⚠ 本任务书下发时 u206/u207 尚未落盘。**u206 已把“GATE 直方图”的语义改判**（见 §2.1）——读完两文后，第 1 条按 u206 的口径对账，并给独立复核（0x381ea8 / 0x382148 的字节与 [sp+0xd0] 唯一写点）。

---

## 0. 一页纸（7 条结论、是否影响、修正）

| # | 问题 | 结论（证据级） | 一句话原因 | 影响 A/B/C？ | 口径修正（详见 §3） |
|---|---|---|---|---|---|
| 1 | `Y1=39` vs `GATE=40`；`GATE code1=16` vs `S78=1=6` | **无矛盾，范畴错**（◆ 指令 + ◆ 读数） | GATE 桩读 `[sp+0xd0]`=**desc 行指针**→`desc[0]` 直方图（24 desc0/16 desc1 = S+A4 分布），**不是 out 码**（u206；本轮独立复核 `0x381ea8` 唯一写、`0x3883d4` 写 desc 行）；`0x380560` 失败清 D zone 的 W 后，同一 `0x381d90` 后续 zone 在 `0x381f08` 直接跳码5→一般每拍只 1 次 gate 访问 → 40≈39+1。真 out 码直方图 = S78 `[24,6,0,0,1,8,0]` | 无（只撤销“GATE=main 计数”的旧推理） | `code0..7` 改名 `desc0..7`；`GATE=out 码`、`main 30↔GATE 24/16` 作废；`Y1=39 vs GATE=40` 不是差 1 丢拍 |
| 2 | `S+A4=1` / `P_cur+0xB0=4` ⇒ recval0≠0；BLK 却报 `recval0=0/head0=0` | **不矛盾；两时刻**（◆ 链 + ◇ 时序） | `0x37dc60–70` 每次把 block0 `0xaeac..` 0x30d8 拷到 P+0xB0；block0+0 = recval0（`0x379b58` 写）；`0x389438–45c` 的 `S+A4=(Punit[0]+0xB0!=0)`。BLK 站在 **0x37dc50 入口（copy 前）**，其 head0/recval0 是**最后一次**快照（#708）；Y1 的 P_cur 是 **Punit[0]=上一次 promote 的快照**（`0x379708 Punit[8]=arg0`，`0x376fcc–d4 Punit[0]=Punit[8]`）→ 末次 Y1 在 #708 之前（708/39≈18 快照/Y1）。GATE desc 直方图 24/16 独立证 recval0 本轮轮换（0↔4） | **B（块选择）要改口径**：本轮 desc1 出现 16/40 → 主评 block1（arg10=1 ✓）；但 block1 也空（bit1=4/ph2_1=4）→ 仍不是 B。u207 的“60p recval0=0→w27 face0 恒过”只在 desc0 拍成立 | “60p recval0 常量 0”作废；`S+A4` last=1 与 BLK last head0=0 不是矛盾；`BLK last = 本轮` 作废（只是最后 1 次） |
| 3 | `P_cur+0xAC=0x153 ≠ 6`（warning） | **假 warning**（◆ 链） | `P+0xAC ← u32[PD_CTX+8]`=**src8**（`0x37dc9c–a0`）；pd2 的 6 是 13:37 slot6 那轮的值，pd4 slot4 换成 0x153=339。src8 是请求序号/“AC”类字段（`0x37b6a0` 对 `[0x15C87070]` +1；`0x37af10` 与 `[0x15C87074]` 比较） | 无 | 删“src8 期望 6”warning（read 脚本硬编码 `read_v95pd4.py:375–376`）；改成**同轮** BLK 读 `slot+8` 与 `P+0xAC` 对账 |
| 4 | `P_A8=180` vs `S+A8=9822`；`block+0xDF84` 是否=9822 | **两个量；0xDF84=180 不是 9822**（◆ 链） | `0x37dc8c–94`：`P+0xA8 ← u16[slot+0xDF84]`（**目标 P**，x1=x20）；链条 `0x379890–898 → 0x356ac0(F×100=180) → req+0xB2 → 0x37a2b0 → slot+0xDF84`，用于 `0x37e06c–94` 的 `((P_A8·s16)<<16)/1e5`。**S+A8/S+AC 不由 0x37dc50 写**：写者是 `0x389fb0`（`stp w1,w0,[S+0xa8]`，x2=literal `0x389fc0`=`S`），调用点 `0x355624/0x355680`（0x355540 lens 信息刷新 → `0x7989e0/0x7988d0`） | 无（但 G 目标域判读必须只用 S+A8/S+AC） | 撤回“`0x37dc50` 从 lensinfo 拷 S+A8/AC”（`af_flow_full:208` 等）；“`0xdf84`=9822” 撤回→180；`P_A8` 只当 mode1/2 系数 |
| 5 | `BLK0_ONLY` 仅由 `ph2_0` 1.011/扫（相3/行18）得出 | **是误报，应视为 EMPTY**（◆ 读数 + ◇ 机制） | `sig0 := (b0.total_avg>=1.0) or (p0.total_avg>=1.0)`（`read_v95pd4.py:329`）；p0=90/89=1.011 恰过线；其中 89 格全在 **row18 相3**，`bit0` row18=0（只有 row14=1 与 ph2_0 row14=1 对上）⇒ 89 格落在 stage C 只读 41 列之外的**未用槽（列 0/1/43/44）**→ 不是信号。两块 bit/ph2 **band 全 EMPTY** | **A 子码要改**：`A_SOURCE_SPARSE`→实质 `A_PLANE2_EMPTY`（源空）；B/C 均不成立 | `BLK0_ONLY`→`BLK_NEITHER`（EMPTY）；`60P_PD4_A_SOURCE_SPARSE` 结论不成立，应是 A 的“源空/近空” |
| 6 | pd2 `state6=10 / state8=8` 但 `S8=R110=0` | **采样时点 + 下一拍前被清**（◆ 采样点 + ◇ 清路） | Y1(0x389af0) 在**同一次** 0x389390 的 `0x388310→0x387d80` 之后；state 是 u32[0x15c88fe8] 的**当拍点值**。state6 若活到下一拍必到 R110（`0x384520→0x3845e8→…→0x38488c/0x384880→0x384884`）；state8 可走 **state4→8 sentinel 支**（u196）不需 R110；`B8∉{1,4}` 时 state8 也不进 S8。⇒ 这 18 个样本在下次 dispatch 前已被清：re-arm 213(20.5%)、`0x387dd0→0x3841b0`、`0x384474` zone 复位（`0x384430` D56 / `0x384708` zone 字段）三选一；或窗口尾段无下一拍 | 无（pd4 state 全 0/39；A/B/C 不涉） | 不作“探针失效/未装”读（ARM1/ARM2=210/3 同批命中）；不因 state6/8 改状态机；需计数 `0x384474/0x3841b0/0x387dd0` |
| 7 | pd2 `S74=3485` vs `S+A8=9822`；`S+B0` 合法域 | **u195“域内”错，3485 低于 A8**（◇强）；**目标合法域=[A8,AC] 闭区间**（◆ 指令） | pd2 未采 S+A8/AC（fields 无 `sa8/sac`）；13:15 s74 与 pd4 都读 9822/42081 → 3485<9822 越下界；`0x37df60` **不钳位**（base<A8 或 >AC 原样返回 base；mode1/2 也可出界），`0x3843b0` 才 clamp 到 [A8,AC]（`0x3846c4–dc`），`0x3830a0` 再用 S+AC/S+A8 限位（`0x383cdc/0x383d2c`）；A8/AC 是闭区间端点（13:15 B0=9822=A8；conv B0=42081=AC 都是**合法钳位端点**）；`0x388a04` 先写未钳 S+74 → clamp 失败时 B0 可越界（u152 47728） | 无直接 A/B/C；对 G（目标域）**支持“端点化/越界”谱系** | u195“3485 域内”撤回；判 `S+B0∈[A8,AC]` 必须看是否经 clamp（`0x387f18`）；不要用“B0 在域内”当“已对焦” |

---

## 1. 读数基线（本报告对账用）

**pd4（`pd4_read_60p_rec.json`，17:52:04，v9.5-pd4，60p 广域+动目标+录 10 s）**

| 量 | 值 |
|---|---|
| Y1（0x389af0 命中） | 39；`s78 hist` = `[24,6,0,0,1,8,0]`（0:24、1:6、4:1、5:8；main 30、other 9）；`s78`(last)=5；state=`[39,0,0,0,0,0,0,0,0]` |
| GATE（0x382148 命中） | 40；`code0..7`=`[24,16,0,0,0,0,0,0]` —— **实为 desc[0] 直方图**（见 §2.1） |
| SCORE | total 1128 / pass 0 / fail 1128；hist `[1126,2]`；last 0，thr 4；fallback 51；arg10=1；cand `0x01DE0B1B`→(27,11,478) |
| BLK（0x37dc50 入口） | n=708，slot=4（0x15C5AFE0）、flag0/1=1、recval0=0、head0=0、recval1=2、head1=2；ROI0=ROI1=(0,0,41,19) |
| P（BLK 读 x1；**copy 前**=上一快照） | mode=2、P60=0.0、anchors=0x4980×3、P_A8=180、P_B0=4、P_AC=0x153(339) |
| S（Y1 读） | A4=1；A8=9822、AC=42081；S74=0xFF800000（入口哨兵）；B0=19808；D0=16842；S12=2584、S14=434→S70=0x01B20A18→(24,10,434) |
| 扫描 | nscans=89；bit0=1（row14）、bit1=4（row5=3,row11=1）；ph2_0=90（row18=89,row14=1；相3=90）、ph2_1=4；band 全 EMPTY |
| warnings | `P_cur+0xAC=0x153 != 6（src8 期望 6）`（仅此 1 条） |

**pd2（`pd2_read_60p_rec.json`，13:37:55）**：Y1=1037、state=`[1001,0,0,6,12,0,10,0,8]`；S+A4 hist `[1037,0]`；S74=3485、S70=0x12E070F(15,7,302)、S78=1；SNAP n=941（status1/head0/src8=6/recv1/recval0/41×19）；cold 941/941；score 4024 fail/23 pass；S8=0、R110=0、ARM1=210/ARM2=3；D56=2/D58=2；**无 sa8/sac/sb0/sd0 字段**（未采）。
**13:15 s74（`s74_read_60p_afzone2.json`）**：sa8=9822、sac=42081、sb0=9822、sd0=10637、s74=0xFF800000。

---

## 2. 逐条对账

### 2.1 第 1 条：`Y1=39` vs `GATE=40`；`GATE code1=16` vs `S78=1=6`

**判读：不是不一致，是“GATE 站读的不是 out 码”这个前提错（u206 更正，本文复核 ◆）。**

**(a) GATE 直方图 = `desc[0]` 直方图（u206；本轮复核）**

1. GATE 桩（cave+0x330 / VA `0x1_1CA38C30`，`disasm_v95pd4.txt +0x338..+0x354`）：
   `ldr x9,[sp,#0xd0]; cbz x9,…; ldr w9,[x9]; cmp w9,#7; b.hi …; hist[w9]++`。
   ——它取的是 `[sp+0xd0]` 指向的 **u32**，不是 out 码。
2. `[sp+0xd0]` 在 `0x381d90` 全函数**唯一写点 `0x381ea8`**（`str x24,[sp,#0xd0]`），此时 `x24 = [x1] = args[0]`（`0x381dc0 ldr x24,[x1]`）；`args[0]` 在 `0x3883cc–3d4` 被设成 `0x1DF36CF8 + 0x14*S+A4` = **desc 行指针**（`[sp+0x70]`）。`0x382148` 的 `ldr x0,[sp,#0xd0]; ldr w0,[x0]` 就是原程序的 `desc[0]` 判定（`0x382150 sub w1,w0,#2` 等）。
3. desc 表（file `0x1500CF8`，10×0x14）第 0 列 = 0,1,2,…,9 —— **`desc[0] == S+A4`**（desc0 行→0，desc1 行→1）。⇒ GATE `[24,16]` = **gate 访问时 24 次 desc0（S+A4=0）、16 次 desc1（S+A4=1）**，与 out 码 0/1 无关。
4. ⇒ 旧句「GATE 24/16 全是 main、0:24=code0、1:16=code1」「`GATE code1=16` vs `Y1 S78=1=6` 只有 6」**整条作废**：比较的两边不是同一量。**out 码直方图只有 S78 直方图** `[24,6,0,0,1,8,0]` → 0:24、1:6、4:1、5:8（main 30 = 0/1，other 9 = 4/5）。

**(b) 为什么 GATE 是 40 而不是 `2趟×D56 zone×Y1`**

- `0x381d90` 的调用者唯一：`0x3883fc`（在 `0x388310` 内）；`0x388310` 的调用者唯一：`0x389ad4`（在 `0x389390` 内）。Y1=`0x389af0` 就在其后 → **`N(0x381d90) ≤ Y1=39`**。
- `0x381d90` 逐 (趟,zone) 调 `0x380fb0`（`0x382144`），但**上一 (趟,zone) 的 score 失败会清零 D 的 zone 字节**：`x26 = D+0x45+4z`（`0x381f04 + 0x38200c–10 + 0x382120 mov x2,x19`）→ `0x380e3c strb wzr,[x26]; 0x380e40 strb wzr,[x26,#2]`（b0、W 清零；另有 `0x380e74`/`0x380eac–b0` 同清 W）。下一轮循环开头 `0x381f08 ldrb w0,[x19,#0x47]`（W）→ `cbz w0,0x3821e0` → **写 record code=5 并跳过 0x380fb0**（0x3821e0–f8 → 0x3821a4），也就到不了 `0x382148`（GATE）。
- ⇒ **每拍通常只有第一个被求值的 zone 到 GATE** → gate 访问数 ≈ N（≈Y1=39）。实测 40 → **40 = 39 + 1**：多出的 1 次可由某拍第二 (趟,zone) 也到达 gate（例如该拍 W 未被清零的分支/首拍边界）解释，**不足证伪**；也不必假设“丢了一拍 Y1”。
- 若 `0x388100` gate 早退（`0x388394` 写 S78=5、不调 0x381d90）记作 e，则 `N=Y1−e`；由 out 码 main30+code4 1 必过 `0x381d90` ⇒ **N≥31、e≤8**。GATE=40≈N 更支持 **e≈0（39 个 Y1 都调了 0x381d90；8 个 code5 来自 0x381d90 的 NULL/9×5 路径）**（◇；u206 §5.2）。
- 附注：`0x382c38` 是 `0x380fb0` 的另一调用点（在 0x385ce0 的 D 构建里，arg10=arg11=1），但它**不经过 0x382148**，不计入 GATE（u206 已提）。因此 40 只含 `0x381d90` 侧的调用。

**影响判读？** 无 A/B/C 影响。撤销的是“GATE=main 计数/自洽”的旧推理；`main 30/other 9` 来自 S78 直方图本身，不受影响（u206：main 来自 0.533 u32 门，是“弱 main”）。GATE `[24,16]` 反而是 **S+A4 轮换**的直接证据 → 见第 2 条。

**修正**
- JSON 字段/verdict codes：`fields.code0..7` → `desc0..7`；`GATE_CODE0/GATE_CODE1` 改 `GATE_DESC0/1`；`GATE_CODES_OK` 含义=desc 索引都在 0..9。
- 文档：u205 §0-14「GATE code0/1=24/16 … out 码 … ↔ main=30 自洽」→ 删除；`pd4_probe_plan §4.2` 的 “GATE 码 4/5”相关读法 → 删除；改挂 `0x3825d0`（`out+0x80` 写点）或 `0x388400`（读 out+0x80）。

**需补读**：`0x381d90` 入口计数、`0x380fb0` 入口计数、`0x381f0c`（W==0 跳过）计数、`0x3820e8` zone 迭代计数、`D+0x56`/`D+0x45..4C`（本轮未采）；out 码直方图改挂 `0x3825d0` 或 `0x388400`。

---

### 2.2 第 2 条：`S+A4=1` 与 `P_cur+0xB0=4` ⇒ recval0≠0；BLK 为什么报 `flag0=1/recval0=0/head0=0`

**判读：不是矛盾；两条读数来自不同时刻（BLK 是最后一个快照，Y1 的 P_cur 是当时 promote 进来的快照）。且 BLK 的 P 字段是 copy 前读的。**

**（a）链（◆，逐指令）**

1. `0x37dc50(x0=PD_CTX slot, x1=P)`：
   - `0x37dc60–70` `memcpy(P+0xB0 ← slot+0xAEAC, 0x30d8)` = **block0（+block1）整块** → `P+0xB0` 就是 block0+0。
   - `block0+0` 的写者 `0x379b58`：`block(iter)+0 = u32[payload+0xade4+8*iter] = recval(iter)`（仅 `flag!=0` 时；`flag0=1` 本轮成立）→ **P+0xB0 = recval0**。
   - `0x37dc8c–94` `P+0xA8 ← u16[slot+0xDF84]`；`0x37dc9c–a0` `P+0xAC ← u32[slot+8]`（见第 3/4 条）。
2. `S+A4` 的写者（`0x389390` 开头）：`0x389438 ldr w1,[x22,#0xB0]`（`x22 = Punit[0]`：`0x3893e0/3e8`，literal `0x389ef0=0x1_15C21A70`）；`WCA6=0`（静态 eep=0）→ `0x38993c cset w1,ne` → `0x38945c str w1,[x0,#0xA4]`。
   ⇒ **`S+A4 = (Punit[0]+0xB0 != 0) = 该快照的 block0 recval0 != 0`**。
3. `Punit[0]` 的来路：冷完成回调 `0x3796e4` 里 `0x3796f4 bl 0x37dc50`（x1=arg0=P 槽）→ `0x379708 str x19,[Punit，#8]`（literal `0x379720`）→ 事件泵 `0x376fcc–d4: ldr x2,[Punit]; ldr x1,[x2,#8]; str x1,[x2]` 即 **`Punit[0]=Punit[8]`**。
   ⇒ P_cur(=x22=Punit[0]) 与 0x37dc50 的目标是**同一族对象**（arr2 P 槽）；不是“两个不同对象”。

**（b）为什么 BLK last 仍是 0**

- **BLK 桩装在 0x37dc50 的入口**（替换 `stp x19,x20,[sp,#-0x20]!`，先存洞再 replay）→ 它读的 `head0=slot+0xAEAC`、`recval0=slot+0xADEC` 是**这次 copy 之前**的值；它读到的 `P` 字段（mode/P60/anchors/P_A8）也是**上一次快照**留下的。
- BLK 的 n=708 是**本轮全部冷快照**；它只保存 **last**（单值，非直方图）：#708 时 `recval0=0 → head0=0`。
- Y1 的 `S+A4`/`P_B0=4` 是**末次 Y1（第 39 次）时**的 Punit[0]：它是当时被 promote 的最新快照的重复（block0+0=4）。`BLK n=708` vs `Y1=39` → **平均约 18 次快照 / 1 次 Y1**；末次 Y1 很可能在 #708 之前 → 二者不是同一时刻。
- 若 #708 的快照就是末次 Y1 时的 Punit[0]，则 head0=0⇒S+A4=0，与读数冲突；所以只能**前者（时序差）**。这是对“同一时刻”假设的直接反证。
- 旁证：GATE desc[0] 直方图 **24/16**（§2.1）→ 40 次 gate 访问中 16 次 desc1 ⇒ **S+A4 本轮在 0/1 间轮换**（非恒定）；`S+A4` 只存 last=1。故 **recval0 在 pd4 中并非恒 0**：至少有一个快照 recval0=4（`P_cur+0xB0`）。
- 对照 13:37 pd2：`S+A4 hist [1037,0]`、SNAP recval0=0 → 那轮确为 0（同机制，不同轮）。

**（c）对判读的影响**

- **desc/块选择**：pd4 的 `arg10=1` 与 `S+A4 last=1` 自洽 → 本轮 **desc1 被使用**（趟0: arg10=1,arg11=1 → block1；趟1: arg10=0,arg11=1 → block0|block1；见 u199 §3.2）。**不能把 pd4 当 desc0/block0 轮**（pd2 是 desc0）。但 bit1 仅 4 格、ph2_1 仅 4 格 → block1 也空 → 仍不构成 B（块选择）结论。
- **u207 的 60p gate 可行域**：u207 §5.2 把 “60p recval0=0 ⇒ w27 face0=0 恒过” 当常量。pd4 16/40 是 desc1 ⇒ 这些拍 `recval0≠0` ⇒ `w27 face0` 改用 `EEP[0x5C4E]`（`ldrb` = 1，`0x37B434–0x37B44C`；同 face1）→ **face0 也需 `v12≥1`**。u207 的“60p 可行域”（把 face0 w27 当恒过）只适用于 desc0 拍；**60p 有两套 gate（recval0 0 / ≠0），需重算通过率**。这是本轮新发现对 u207 的直接修正。
- **不得**因“S+A4=1 与 BLK head0=0 冲突”去重读或回退；也不得把 `BLK last` 当“本轮全程”。

**需补读**：Y1 站加采 `Punit[0]`、`Punit[8]` 指针；`S+A4` 直方图（GATE desc[0] 已给 24/16，可复用）；BLK 站加采 `slot+8(src8)` 与 `recval0/head0` **直方图**（不只 last）；同拍采 `S+0x80`（desc block）、`S+0x7C`；`0x389af0` 时读 `P_cur+0xB0` 与 `slot+0xADEC` 对照。

**修正**：
- “60p `recval0=0` 恒定” → **pd4 为 0↔4 轮换（16/40 desc1）**；
- “BLK last = 本轮/同拍” → **BLK last = 最后一次 0x37dc50（入口 copy 前），不同于末次 Y1 的 P_cur**；
- `S+A4` “全轮 0/常量” → **24 desc0 + 16 desc1**。

---

### 2.3 第 3 条：`P_cur+0xAC=0x153 ≠ 6`（warning）

**判读：warning 的“期望 6”是上一轮硬编码，不是不变量；0x153 是本轮 src8 的合法值，不说明 P_cur 旧。**

- `P+0xAC` 的写点只有 `0x37dc9c–a0`：`ldr w0,[x19,#8]; str w0,[x20,#0xac]` → **u32[PD_CTX slot+8] = src8**（payload 首 u32）。
- src8 的来路（u202）：`0x714820@0x714850–854` 读 `u32[job+0x1a0]` → DTO+0 → `0x37af10` 冷路径 memcpy → `PD_CTX+8`；该值由 `0x37b240@0x37b340–35c` 从 `[0x15c87070]` 写入请求（`0x37b344 ldr x0,[x0,#0x608]`→literal `0x37b608=0x1_15C87070`）；`[0x15c87070]` 在 `0x37b6a0@0x37b6ac–b8` 每次注册请求 `+1`（`ldr w2,[x3]; add w2,w2,#1; str w2,[x3]`）。`0x37af10@0x37b050–58` 会拿 `src8` 与 `[0x15c87074]` 比较（相等→0x37b1e0 清 QH bit2）。
- 故 **src8 是“请求序号/AC 类 token”**，跨轮变化：pd2（13:37，slot6）snap_src8=6；pd4（17:52，slot4）P+0xAC=0x153=339。
- warning 出处是 read 脚本写死：`read_v95pd4.py:375–376`：`if p_ac not in (0,0xFF800000) and blk_n and p_ac != 6: warnings.append("… src8 期望 6")` → 把 pd2 的 6 当常量。
- **是否说明 P_cur 旧？** 不能。`P+0xAC` 与 `P+0xB0=4`、`P+0xA8=180`、anchors 都是**同一 P 快照**的一组字段；`0x153` 只是该快照的 src8。但它也**不能反证**“P_cur 是最新”——因为本轮 BLK 没采 `slot+8`，无同轮对账。
- **○ 遗留**：src8 的推进律本身对有疑问——若每请求一次 +1，`708` 次快照后应 ≈708，但 P+0xAC=339；pd2 941 次后 snap_src8=6；而旧 prov 轮 ~2500 样本 1→2473（近 1:1）。**三者不一致**，说明有重置/另写/取值时点不明。不能拿 339 反推 P_cur 的“年龄”。
- **影响**：无 A/B/C；纯 warning 噪声。

**修正**：删 `read_v95pd4.py` 的 `p_ac != 6` 警告（或降为 info）；改为同轮 BLK 读 `PD_CTX[slot]+8` 与 `P+0xAC` 比对；文档“src8 期望 6”不要再用。

**需补读**：BLK 快照加 `slot+8`（同轮）；`[0x15c87070]`/`[0x15c87074]` 与 `PD_CTX+8` 是否相等；src8 推进曲线（每快照 1：1 还是按 AC）。

---

### 2.4 第 4 条：`P_A8=180` vs `S+A8=9822`、`block+0xDF84` 是否=9822

**判读：两个完全不同的量。0x37dc50 只写 P+0xA8/u16[slot+0xDF84]=180（F1.8×100）；S+A8/S+AC 是另一写者（0x389fb0）写的焦程界。u199 的“0xDF84=9822”是把 P 的 +A8 当成 S 的 +A8 → 撤回。**

**（a）`P+0xA8=180` 链（◆）**
- `0x37dc8c add x0,x19,#0xc,lsl#12; 0x37dc90 ldrh w0,[x0,#0x1f84]; 0x37dc94 strh w0,[x20,#0xa8]` → **`P+0xA8 ← u16[slot+0xDF84]`**（x19=slot，x20=x1=P）。
- 写 `slot+0xDF84` 的 `0x37a2b0`（`0x37a2b4 strh w1,[x0,#0x1f7c]`，x28=slot+8）← `[sp+0xf8]` 的 u16 ← `req+0xB2`。
- `req+0xB2` 的写者 `0x379890–898`：`ldrsh w0,[x21,#0x604]; … ldrh w0,[x21,#0x604]; bl 0x356ac0; strh w0,[x19,#0xb2]`；`0x356ac0` 是 28 项 F×100 表（F1.0–F22）×100 → **F1.8 → 180**（u205 §0-5）。
- 使用：mode2 在 `0x37e06c–94`：`ldrh w2,[x20,#0x278]`(=P_A8)；`smull x2,w2,w21; lsl #0x10; magic /100000; add w1,w4,w2` → **`((P_A8·s16)<<16)/100000` = PD 项系数**；mode1 同（u205）。
- ⇒ `P_A8=180` = **F1.8×100 的 PD 系数**，不是焦程界。**`slot+0xDF84`（在上一次快照时）=180，不是 9822**。
  （注：BLK 桩在 0x37dc50 入口、copy 前读 P+0xA8 → 严格说这 180 是**上一快照**写下的；`slot+0xDF84` 当前值未单独读，但同一链）。

**（b）`S+A8=9822` / `S+AC=42081` 的真正写者（◆ 本轮新定位）**
- 写点 `0x389fb0`：`adrp x2,#0x389000; ldr x2,[x2,#0xfc0]; stp w1,w0,[x2,#0xa8]; ret`。literal `0x389fc0 = 0x115c893d8` = **S** → `S+A8=w1, S+AC=w0`。
- 调用：`0x355624`、`0x355680`（`b 0x389fb0`，tail branch）；所在 `0x355540` 是 lens 信息刷新（逐项调 `0x798860/0x798d80/0x799250/0x799270/0x799310/0x7993c0/0x7989e0/0x7988d0` 等）。w1 来自 w21（`ldr w21,[x0,#0x20]`）或 `0x7989e0` 返回值；w0 来自 `[x0,#0x24]` 或 `0x7989e0()`/`0x7988d0()` → **lens 侧的焦点限位值**（`0x7989e0` 读 u16 表 `[x0,w19]`）。
- 该 setter 的其它调用点：`0x1008330/0x1008350`（其它模块）；`0x370000–0x38c000` 区（AF/状态机全段）非栈 `+0xA8/+0xAC` 写扫描中**只有 `0x389fb0` 是这套 S 写法**（另一处是 `0x37dc94/0x37dca0` 写 P）。
- 读侧：`0x37df60` 早期退出比较 `x2[0]`=S+A8、`x2[4]`=S+AC（`0x37df78 ldr w5,[x2,#4]; cmp w5,w4; b.lt → 返回 base; 0x37df84 ldr w2,[x2]; cmp w2,w4; b.gt → 返回 base`）；`0x3843b0` clamp 用 `x2[0]`/`x2[4]`（`0x3846c4–dc`）；x2 指向的这对界 = 调用方 args 的 `&S+0xA8`（u177 已定位；调用点 `0x387e6c add x2,x0,#0xa8; str x2,[sp,#0x40]`，x0=S：`0x387e1c ldr x0,[x19,#0xfb0]`）；`0x3830a0` 用 `[x26,#0xac]`/`[x26,#0xa8]`（x26=S，`0x383cdc`/`0x383d2c`）做限位。
- ⇒ **“`0x37dc50` 从 lensinfo 拷 S+A8/S+AC”是误读**：`0x37dc50` 的 x1 是 **P**，不是 S。证据：`0x37dc50` 只有两个调用点 `0x3796f4`（视频冷回调）/`0x37976c`（静照冷回调）：`0x3796e4` 的 `x19=x0`，`0x3796ec mov x1,x0`，`0x3796f0 mov x0,x2`（payload），`0x3796f4 bl` → 写的是 `x20=x1=arg0=回调 data`（arr2 P 槽，`0x3465c0`/pring_60p），**不是 S**；且 S 的 base `0x115c893d8` 与 P 槽不同。
  → 需回填 `af_flow_full.md:208`、`fastpath_dup_analysis.md:17/234/380`、`payload_block_chain.md:46`、`h3_shadow_60p.md` 的“S+A8←0x37DC50”句（只改口径，不改数值：9822/42081 仍对）。

**影响**：A/B/C 无。G 目标域请一律用 S+A8/S+AC（第 7 条）；`P_A8` 只进 `((P_A8·s16)<<16)/1e5` 的 PD 项（复算 992 用）。u188/u199 “P_A8=S+A8 同值”推论已由 u205 撤回，本报告撤回其**源头**（0xDF84=9822 假设）。

**需补读**：同拍读 `P+0xA8`、`u16[slot+0xDF84]`、`S+A8` 三者；在 `0x389fb0` 读 w1/w0 与调用者；读 `u16[lensobj+0x604]`/`0x356ac0` 输出确认 180（F 值）；同轮读 `slot+0xDF84` 是否恒 180。

---

### 2.5 第 5 条：`BLK0_ONLY` 是否误报；对 `A_SOURCE_SPARSE` 的影响

**判读：是阈值误报 → 应视为 EMPTY；`60P_PD4_A_SOURCE_SPARSE` 这个子码不成立，实质是“两块都空”（A_PLANE2_EMPTY 类）。**

**（a）规则与数字（◆ 读数 + 代码）**
- `read_v95pd4.py:329`：`sig0 = (b0.total_avg >= 1.0) or (p0.total_avg >= 1.0)`；`sig1` 同（b1/p1）。`BLK0_ONLY` 在 `sig0 and not sig1` 时加入（`:518`）。
- 本轮：bit0=1（avg 0.011）、bit1=4（0.045）；**ph2_0=90（avg 90/89=1.011）**；ph2_1=4（0.045）。→ 只有 `p0.total_avg=1.011` 恰好 ≥1.0 → `sig0=True`，`sig1=False` → `BLK0_ONLY`。
- 这 90 格：`ph2row_18=89`、`ph2row_14=1`；`ph2ph=[0,0,0,90]` → **全在 row18 / 相3**（外加 row14 的 1 格）。
- **关键反证**：`bit0` 只有 row14=1（**row18=0**）。stage C 若在 ROI 内读到 `plane2!=0`（col 0..40，index=`180*row + col + 2 + 45*b`）就会置 bit。**89 个 row18 命中没有变成 bit0** ⇒ 它们落在 stage C **不读的列**（每相 45 槽的 0/1/43/44 未用槽，或 ROI 外）→ 是 **未用槽/边界残留，不是 PD 信号**。row14 那 1 格两边都对上（bit0 row14=1 ↔ ph2_0 row14=1）→ 正常。
- 与 u207 §5.4 一致：row18 命中不进 bit0 ⇒ 提示 `W_raw=45`（写 45 列时 col 0/1/43/44 被 stage C 丢弃），不是“位表/重建错”。
- ⇒ `ph2_0` 的 `1.011/扫` = **每个 scan 恒 1 个未用槽的残值**（89/89 个 scan）；`level` 之所以是 SPARSE 只是 0.03%（1.011/3420）低于 10% 阈值；`band_level=EMPTY`、`rows_nonzero=1`。

**（b）对结论的影响（读脚本 `:536–545`）**
- 现阶段结论 `60P_PD4_A_SOURCE_SPARSE` 的成立条件：`both_ph2_sparse and both_bit_sparse` —— 在 `not sig0 and not sig1` 不满足时才走到这支。若把 ph2_0 残值降为 EMPTY（sig0=False）→ 走到 **`60P_PD4_A_PLANE2_EMPTY`**。
- **A 的大类不变**（源侧空/未供到两块），但子码/措辞要改：不是 “SPARSE（有信号但稀）”，而是 **“源空/近空”**（A_PLANE2_EMPTY）。**B、C 都不成立**：没有一块 DENSE；ROI 合法且覆盖 band；bit/ph2 band 全 EMPTY。
- 若有人拿 `BLK0_ONLY` 说“block0 有信号、block1 空 → 块选择 B” → **错**；修 `BLK0_ONLY` 后连“block0 有信号”也不成立。
- 不影响 u206 的 `main 30 = 弱 main（u32 0.533 门）` 结论；也不影响 u205 的 S74/S+B0 判读。
- 与 `ph2_0` 的 `rows_nonzero=1` 的语义也一致：只有 1 行（row18）≥0.5/扫；band（3..12）里 0。

**修正**
- `verdict.codes`：删 `BLK0_ONLY`；改 `BLK_NEITHER`（或加 `BLK0_ROW18_UNUSED_COL`）。
- `conclusion`：`60P_PD4_A_SOURCE_SPARSE` → `60P_PD4_A_PLANE2_EMPTY`（或写“A_SOURCE_EMPTY (原 A_SOURCE_SPARSE 为阈值边界误报)”）。
- read 规则建议：`sig` 加 `band_level` 约束或把 `>=1.0` 改为 `rows_nonzero >=2 / band_avg >=0.5` 之类（防 1 个残值翻转整结论）。

**需补读**：`ph2_0` row18 的 **列**（相3 的 col 0..44 逐 u16，确认落在 0/1/43/44）；`bit0` row18 应为全 0；同看 plane0/1（本轮未扫）；30p 对照。

---

### 2.6 第 6 条：pd2 `state6=10 / state8=8` 但 `S8/R110=0/0`

**判读：不是探针坏；是“Y1 采样点值 + 下一拍前被清（或窗口尾）”。state8 另有 sentinel 支不需 R110。**

**（a）先排除“没装/没生效”（◆）**
- 同一批 B 的 `ARM1=210 / ARM2=3`（re-arm caller 命中）非 0；cave 读回一致 ⇒ B 批 12 desc 都装上了。
- `state` 直方图读的是 `u32[0x1_15C88FE8]`（Y1 站；`build_v95pd2.py:1154` 断言 literal `0x384210 == 0x1_15C88FE8`）。
- 时序：`0x389ad4 bl 0x388310` → `0x389ad8 bl 0x387d80`（内含 `0x3843b0` 调用）→ `0x389af0` Y1 读 state。**Y1 的 state 是 0x387d80 返回后的当拍点值**（不是入口值）。

**（b）代码约束（u196；本轮复核路径）**
- state6 若活到下一次 dispatch：`0x3844d0 cbz w2`(B8∈{1,4})→`0x3844d4 cmp #8/#7`→`0x3844e8 cbnz w1 → 0x384520`→`0x384524 cmp w0≤5`→`0x3845e8`→…→`0x38487c bl 0x384110`→`0x384880 bl`→**`0x384884`(R110)**。→ **R110=0 ⇒ 这 10 个 state6 样本之后没有任何一次 0x3843b0 在 state6 下被调用。**
- state8：`0x3844d4 cmp #8 → 0x38483c → 0x384840 (S8)`（只要 B8∈{1,4}）；若 B8∉{1,4} → `0x384568→0x384520`：`(state−1)<6` 对 8 不成立 → 失败、state 留 8、**不命中 S8**（u196 §2.4-2）。
- **sentinel 支（可达，u196）**：state1→2、state3→4 的新入态路径**不写 state+4**（保持 0x384ce0 的 -0x800000）；state4 遇 `S+D9!=0` → `0x384678 ldr w0,[state+4]; cmn w0,#0x800,lsl#12; b.eq 0x38488c` → 直接 `state=8`（`0x3848a4`），**不经 0x384110**。
- ⇒ `state8=8` 与 R110=0 **完全相容**（sentinel 支 + 之后 B8∉{1,4}／被清）。
- `state6=10` 需要“下一拍前被清”：候选清路三条（本轮均未计，○）：① **re-arm 213**（`0x38a148` 210 + `0x38a19c` 3 → `0x387c70` → `0x3841b0` 清 state=0；213/1037=20.5%）；② `0x387d80` 旁路门（`S+6D≠0`/`WCA6≠0`/`B8∈{5,6}`/`state∉1..6∧S78==2`）→ `0x387dd0` → `0x3841b0`；③ **`0x3843b0` 入口 zone 复位 `0x384474`**：`0x384430 ldrb w1,[x19,#0x56]`(D56) vs `w2=[state+0xa]`；相等再逐项比 zone 字段（`0x384708–0x38474c` ldrh 对 D+0x14.. / state+0xc..）→ 任何不等 `0x38443c → 0x384474 str wzr,[state]`。
- **最可能（◇）**：**“下一拍前被清”**。依据：state4 样本 12 个 > state3 的 6 个，说明 state 可以跨 Y1 持续几拍；若 state6 也这样持续，就必到 R110（应为 0）。所以这 10 个 state6 只能在被下一次 `0x3843b0` 处理之前被清（re-arm 213 / zone 复位 0x384474 / gate 清路之一）。**在“下一拍前被清”的三条里，`0x384474`（动目标场景 zone/ D56 变化）与 re-arm 213 都是候选；本轮没有计数器能分。**
- 次候选：**采样时机**——若 state6/8 样本集中在录制尾段（直方图无时间序），其后无下一 route-A 就无需清；但这解释不了 state4 的跨拍持续（除非整个 episode 都在尾部）。标 ○。
- 不是 "0x384474 必然常发"：pd2 D56=2 且 last D zone 未变样；需计数才能判。

**影响**：无 A/B/C；不影响 pd4（pd4 state 全 0，39/39）。**不要**因为 S8/R110=0 去重装或强置 state；不要改状态机。

**修正**：把“S8/R110=0 与 state6/8 无法解释/探针失效”降为“**当拍点值 + 下一拍前被清**（◇）”；需补 `0x384474`/`0x3841b0`/`0x387dd0` 计数与 state 时间序列（0x3843b0 入口 state 直方图）、`S+B8`。

---

### 2.7 第 7 条：pd2 `S74=3485` vs `S+A8=9822`；`S+B0` 的合法范围；目标合法域

**判读：pd2 未采 S+A8/AC 这一点正确；u195“3485 域内”站不住；按 13:15/conv/pd4 的 A8=9822/AC=42081，3485 低于 A8（越下界）。目标合法域 = [A8,AC]（闭区间）；S+B0 可在 clamp 前/失败时越界。**

**（a）pd2 没采 S+A8/AC（◆ JSON）**
- `pd2_read_60p_rec.json.fields` **无 `sa8/sac/sb0/sd0`**；只有 `s74=3485`、`s78=1`、`s70=0x12E070F`、`sa4` hist、`s10_17` 等（`sa4_0/1` 是 S+A4 的直方图，不是 A8）。
- 13:15 s74 轮：`sa8=9822, sac=42081, sb0=9822(=A8), sd0=10637`；pd4：`sa8=9822, sac=42081`。三轮同镜头 → 假定 pd2 同值（◇强；`S+A8/S+AC` 是 lens 限位值，是否随焦段变未直证）。
- ⇒ **3485 < 9822**：低于下界约 6337（−64.5%）。**u195 的“域内”= 当时无 A8 读数下的假设，撤回**（u196 已标 ○；本轮用 pd4 补证）。
- 3485 确实在“数值域 0..AC”内，但**不在焦程合法域 [A8,AC]**。

**（b）3485 是怎么来的（不钳位，故可越界）**
- `S+74` 的唯一写点 `0x388538 stp w1,w28,[S+0x70]`（main 路），`w28 = out+0xc = 0x37df60 的返回`。
- `0x37df60` 不 clamp：`0x37df78 w5=[x2,#4](S+AC); cmp w5,w4; b.lt 0x37dfd4 → 返回 w4(base)`；`0x37df84 w2=[x2](S+A8); cmp w2,w4; b.gt → 返回 base`（base=`[candidate+4]`）。**base<A8 或 >AC → 原样返回 base**。mode1/mode2 输出也不钳位。⇒ 3485 可能是 base（candidate+4）、或公式结果落 <A8。
- 只有下游 `0x3843b0` 才 clamp（见 (c)）；状态机不成功或未进 → S+B0 保留 `0x388a04` 的未钳 `S+74`。

**（c）目标合法域 / 三种 clamp（◆ 指令）**
- **`0x3843b0` clamp**：`0x3846c4 ldr x2,[sp,#0x80]`（指向调用方 args 的 `&S+A8`：`0x387e6c add x2,x0,#0xa8` → `[sp+0x40]`，`0x387e1c x0=S`；u177 已定位）；`0x3846c8 ldr w0,[x2]`=A8；`0x3846cc cmp w1,w0; b.le …`；`0x3846d4 ldr w0,[x2,#4]`=AC；`0x3846dc csel w0,w0,w1,le` → `out+4 = clamp(mean(S+74), A8, AC)`；成功 `out[0]=1` → `0x387f18 str w0,[S+0xB0]`（同时 ctx+0x90/94/580）。**A8/AC 为闭区间端点**。
- **`0x3830a0` 限位**：方向 +1 且 `w23 > S+AC` → `0x383cdc–cf4: w0=[x26,#0xac]; w23=w0; S+28=3; S+DB^1; cam+0xDDC|=1`；方向 −1 且 `w23 < S+A8` → `0x383d2c–d3c: w0=[x26,#0xa8]; w23=w0; S+28=2; …`。⇒ 驱动层的 target 也被压到 **`[A8, AC]`**。
- **`0x37df60` 早退比较**：`base` 与 `S+A8`/`S+AC` 比较（见 b）。
- ⇒ **目标合法域 = `[S+A8, S+AC] = [9822, 42081]`（闭区间）**；**9822=A8 与 42081=AC 都是合法边界**（不是越界）。`19808∈[9822,42081]` ✓。

**（d）`S+B0` 的合法范围**
- 写者（u177/pd_value_drive）：
  - `0x388a04`：`S+B0 = w28 = S+74`（**未钳**，main 路 `0x388538` 写出的原值）→ 先写；
  - `0x387f18`：`S+B0 = out+4 = clamp(mean(S+74),A8,AC)`（仅 `0x3843b0` 成功时）→ 覆盖；
  - `0x389bcc`（W06≠0 时覆盖）、`0x38a290`、`0x37dc70` 等。
- ⇒ **clamp 成功后 S+B0∈[A8,AC]（含端点）；clamp 失败/跳过时 S+B0=未钳 S+74，可越界**。实例：conv `S+B0=42081=AC`（clamp 到上端，合法端点）；13:15 `S+B0=9822=A8`（clamp 到下端，合法端点）；pd4 19808（域内中段）；u152 pg60 `S+B0=47728>AC`（clamp 未成功 → 未钳值）。
- **不要**把“S+B0 在域内”当“对焦正常”或“目标正确”：pd4 在域内但 u206 证明是弱 main（score 0/pass 0/bit band 空），且有 u212 的 H-A/H-B（是否驱动/步长）等未决。pd2 的 3485 越下界 + 13:15 的 B0=9822=A8 + u152 的 47728>AC 一起构成“目标端点化/越界”谱系。

**影响**：无 A/B/C；对 G（目标域）判读：**用 S+A8/S+AC（[9822,42081]）**；`P_A8=180` 不是界（第 4 条）；3485 越下界，支持 u196 “先看 A8/AC”；不要把 S74<S+A8 当作“换算公式错”（不钳位，可能是 base 或公式落界外）。
**需补读**：同拍读 `S+A8/S+AC/S+74/S+B0/S+D0`（pd2 缺 A8/AC）；`cand+4`（base）与 `P+0x8A/rowOff/s16`（判 3485 是 base 还是公式输出）；`S+28/S+DB/S+D9/DA`（限位 flag）。

---

## 3. 读数修正表（哪些数字口径要改）

| 旧口径（出处） | 改为 | 依据 |
|---|---|---|
| `GATE code0..7 = [24,16,…]` 是 **out+0x80 码直方图**（v95pd4 README、u205 §0-14、pd4 JSON 字段名） | **`desc[0]` 直方图**：24 desc0（S+A4=0）/16 desc1（S+A4=1）；`code0..7` 改名 `desc0..7`；`GATE_CODE0/1`→`GATE_DESC0/1` | GATE 桩 `ldr x9,[sp,#0xd0]; ldr w9,[x9]`；`[sp+0xd0]` 唯一写 `0x381ea8`=`args[0]`=desc 行；`0x3883d4` 设 `desc=0x1DF36CF8+0x14*S+A4`（u206；本文复核） |
| `GATE 40 = 0x380fb0 有候选的调用数` | **`0x382148` 执行次数 = gate 访问数**（≈N=0x381d90 调用数；40=39+1） | 0x380560 fail 清 W（`0x380e3c/40`）；`0x381f08` W==0→0x3821e0 跳 0x380fb0；`0x381d90` 唯一 caller `0x3883fc`；`0x388310` 唯一 caller `0x389ad4` |
| `main 30 (76.9%) ↔ GATE code0/1=24/16 自洽` | **作废**；out 码 hist 仅来自 S78 直方图 `[24,6,0,0,1,8,0]`（0:24、1:6、4:1、5:8） | 同上 |
| `S+A4` 全轮常量 0（pd2 是，pd4 沿用） | **pd4 轮换**：gate 访问 24 desc0 / 16 desc1；last=1 | GATE desc hist；`S+A4=(P+0xB0!=0)` |
| `60p recval0=0`（u205/u199 的 60p 口径；u207 §5.2 的 w27 face0 恒过仍按此；u206 已改口“非常量”） | **pd4 recval0 0↔4 轮换**：末次 Y1 的 P_cur 是 recval0=4（P+0xB0=4, S+A4=1）；BLK last（#708）recval0=0 只是最后一次快照 | `0x37dc60–70`；`0x379b58`；`0x389438–45c`；GATE 24/16；BLK n=708 vs Y1=39 |
| `BLK last = 本轮同拍` | **BLK last = 最后一次 0x37dc50（入口, copy 前）**；Y1 的 P_cur 是当时 Punit[0]=上一次 promote 的快照；两者相差若干快照（708/39≈18） | 桩在 0x37dc50 入口；`0x379708`→`0x376fcc–d4` promote |
| `P_cur+0xAC 期望 6`（read 脚本 warning） | **删**；src8 随轮变化（pd2=6, pd4=0x153=339）；用**同轮** `slot+8` 对比 | `0x37dc9c–a0`；`0x37b340–35c`/`0x37b6a0`；`read_v95pd4.py:375–376` |
| `S+A8=u16[lensinfo+0xDF84]`、`S+AC=u32[lensinfo+8]`，由 `0x37dc50` 拷（af_flow_full:208、fastpath_dup_analysis:17/234/380 等） | **误读**：这 4 个字段写的是 **P**+0xA8/+0xAC（x1=P）；**S+A8/S+AC 写者=`0x389fb0`**（literal `S`，调用 0x355624/0x355680 ← 0x355540 lens 信息刷新 ← 0x7989e0/0x7988d0） | `0x37dc8c–94`（strh [x20,#0xa8]）；`0x37dc50` 两 caller 的 x1=arg0（P 槽）；`0x389fb0` `stp w1,w0,[x2,#0xa8]`，literal 0x389fc0=S |
| `block+0xDF84 = 9822`（u199 表 / u188 推断） | **=180**（F1.8×100，PD 项系数）；`P_A8=180`；与 S+A8=9822 无关 | `0x37a2b0` 写 slot+0xDF84←req+0xB2←`0x356ac0(u16[obj+0x604])`；`0x37e06c–94` |
| `BLK0_ONLY`（block0 有信号） | **EMPTY**：ph2_0=90 中 89 在 row18 相3，bit0 row18=0 → 未用列/边界残留；`BLK_NEITHER` | `read_v95pd4.py:329/518`；`ph2row_18=89`、`ph2ph_3=90`、`bit0 row14=1`；stage C 列 0..40 |
| `60P_PD4_A_SOURCE_SPARSE` | **实质 `A_PLANE2_EMPTY`（A：源空/近空）**；不算 B/C | 同上 |
| pd2 `S74=3485 域内`（u195） | **越下界**（3485<9822）；不钳位→可能为 base 或公式结果；下游 clamp 到 A8 | pd2 无 sa8/sac；13:15/pd4 均 9822/42081；`0x37df78–8c`、`0x3846c4–dc` |
| `S+B0` 合法域= [A8,AC]（隐含） | **clamp 成功后 ∈[A8,AC]（含端点）**；clamp 前 `0x388a04` 可写未钳 S+74；clamp 失败可越界（pg60 47728）；`AC`/`A8` 是合法端点（conv AC；13:15 A8） | `0x3846c4–dc`；`0x387f18`；`0x388a04`；`0x383cdc/0x383d2c` |
| u207 “60p（state0）w27 face0=0 恒过” | 仅 desc0 拍；**desc1 拍（16/40）recval0≠0 → w27 face0=EEP[0x5C4E]=1**（同 face1，需 v12≥1） | `0x37b434–4c`；GATE desc 16/19；u207 §3 |
| `state6/8 与 S8/R110=0` 未解/疑探针 | **当拍点值 + 下一拍前被清（◇）**；state8 可走 sentinel 支；不是探针/装包问题 | `0x389ad4→0x389ad8→0x389af0`；`0x384884` 路径；u196；ARM1/2=210/3 |

---

## 4. 对 A/B/C 结论的影响

pd4 原 verdict：`60P_PD4_A_SOURCE_SPARSE`（codes 含 `BLK0_ONLY`、`GATE_CODES_OK` 等）。

| 判读项 | 修正后 | 说明 |
|---|---|---|
| **A（源空/稀疏）** | **仍为 A，但子码应改 `A_PLANE2_EMPTY`（源空/近空）** | BLK0_ONLY 是阈值边界误报（§2.5）；两块 bit/ph2 band 全 EMPTY；只余 row14 的 1 个合法 ph2/bit 与 row5/11 的 4 个 ph2_1/bit1 小点 |
| **B（块选择）** | **不成立** | 本轮 S+A4=1 有 16/40 gate、arg10=1（desc1）→ 主评 block1；但 block1 空（bit1=4/ph2_1=4）。块选不是原因；不能拿 BLK0_ONLY 当 block0 有信号 |
| **C（ROI/行带/窗口）** | **不成立** | ROI0=ROI1=(0,0,41,19) 合法、覆盖 band；band bit/ph2 全 EMPTY；row18 是未用槽残留（不是行错位） |
| **main 30/39** | **弱 main（u206）：0.533 `u32` 门出的，不是 score 过门/相位有效** | pass=0、score hist [1126,2]、bit band 0；与 GATE 无关 |
| **目标域（G）** | pd4 S+B0=19808 域内；**pd2 S74=3485 越下界**（<A8），支持“端点化/目标越界”谱系 | 用 S+A8/S+AC 判；P_A8=180 不当界 |
| **状态机（H）** | pd4 state 全 0/39；pd2 的 state6/8 是瞬时点值，非探针坏 | 不改变 A/B/C |

**一句话**：7 条修正**没有一条**把 pd4 从 A 改成 B 或 C；A 的方向不变，但**“SOURCE_SPARSE”应改成“源空（A_PLANE2_EMPTY）”**；块选择（B）反而因 S+A4 轮换而需注意 desc1 的使用（但 block1 也空）；目标域判读改用 S+A8/AC。

---

## 5. 不投清单（这些修正对应的“不要做”）

- ❌ 不要再用 `GATE code0/1=24/16` 当 out 码/main 数；不要拿 GATE=40 与 Y1=39 差 1 去补探针/改 hook；要 out 码请挂 `0x3825d0` 或 `0x388400`。
- ❌ 不要因 `S+A4=1` 与 BLK `head0=0` “矛盾”而重读/回退、“把 recval0 当常量 0”；不要因 `0x153!=6` 重读 P_cur/清 P。
- ❌ 不要改 `0x37dc50` 的 `P+0xA8` copy；不要把 `P_A8=180` 与 `S+A8=9822` 对齐（不改 `0x356ac0` 门、不改 `0x37df60` mode2 公式、不改 anchors）。
- ❌ 不要用 `P_A8` 当“焦程界”写 clamp 判读；改读点/文档即可。`0x389fb0` 的 S+A8/AC 写者不动。
- ❌ 不要因 `BLK0_ONLY` 去改 `S+A4`/desc/块选择（B）；不要只改 block0 路径；不要按 `ph2_0=90` 调 `0x380560`/W5C80..8C/0x3810D4/0x381904。
- ❌ 不要因 `S8/R110=0` 要重装/改 state 机/强置 state；不要把 state6/8 当“自锁已证实”。
- ❌ 不要因 `S74=3485` 改 `0x37df60` 早退/加 clamp/改 `0x3843b0` clamp/改 `S+A8`；不要写 `S+74` 强置。
- ❌ 不要因 `S+B0` 域内判“已对焦”；不要按 `S+B0=19808` 直接改 W34/W24/W06/`0x388a04`。
- ❌ 不写 NAND/EEPROM；不在未补读前 apply 新 byte patch；不碰 SDM10/44B/41×13/state 强置（沿用 u194/u199 不投清单）。

---

## 6. 需补读（按优先级；都只读）

| 优先级 | 读点 | 判据 |
|---|---|---|
| P0 | 换 GATE 钩子：`0x3825d0`（`out+0x80` 写前）/`0x388400`；加 `0x381d90` 入口、`0x380fb0` 入口、`0x381f0c`（W==0 跳过）、`0x3820e8`（zone 迭代）计数；`D+0x56`、`D+0x45..4C` | 验 40≈N+1；验每拍只有 1 zone 求值（D56=1?）；out 码直方图应 = S78 hist [24,6,0,0,1,8,0] |
| P0 | Y1 站加 `Punit[0]`、`Punit[8]` 指针；`P_cur+0xAC/+0xB0`；`S+A4` hist；BLK 站 `slot+8`（src8）+ `recval0/head0` 直方图 | 验 S+A4=1 ⇔ Punit[0]+0xB0=4；验同轮 src8=P+0xAC；验 recval0 0↔4 轮换 |
| P0 | `ph2_0` row18 相3 的列 0..44（u16 逐格）；bit0 row18 | 确认 89 格落在未用列 0/1/43/44（验证 BLK0_ONLY 误报）；同看 plane0/1 |
| P1 | `0x389fb0` 入口（w1/w0）+ 调用者 `0x355624/0x355680`；`u16[lensobj+0x604]`/`0x356ac0` 输出 | 确认 S+A8/AC 写者与 9822/42081 来源；确认 P_A8=180=F×100 |
| P1 | state：`0x384474`、`0x3841b0`、`0x387dd0` 计数；`0x3846a0`（state6）、`0x3848a4`（state8）写计数；`0x3843b0` 入口 state 直方图；`S+B8`；state 逐拍序列 | 区分 state6/8 是被清还是尾段；定 re-arm(213)/zone reset/gate 哪条清路 |
| P1 | 同拍 `S+A8/AC/S74/S+B0/S+D0` + `cand+4`(base) + `P+0x8A`/rowOff/s16（末 main） | 定 3485 是 base 还是公式；验 992；验 A8 是否同轮仍 9822 |
| P2 | 30p 同包 v95pd4（未跑） | 对照 S+A4/recval0、gate desc 分布、BLK0_ONLY 是否复现 |

---

## 7. 复跑 / 离线复核（只读；本轮未上机）

```bash
cd <workdir>
.venv-mac/bin/python - <<'EOF'
import json, struct
p = json.load(open('work/round11/pd4_read_60p_rec.json')); f = p['fields']
# 1) out 码 == S78 直方图；GATE = desc 直方图（不是 out 码）
print('s78', [f['s78_%d'%i] for i in range(7)], 'sum', sum(f['s78_%d'%i] for i in range(7)))
print('GATE', [f['code%d'%i] for i in range(8)], 'sum', sum(f['code%d'%i] for i in range(8)))
# 2) BLK last / P 字段 / S+A4
print('blk', f['blk_n'], hex(f['slot_low']), f['flag0'], f['recval0'], f['head0'], f['flag1'], f['recval1'], f['head1'])
print('P', f['p_mode'], f['p_a8'], f['p_b0'], hex(f['p_ac']), hex(f['anch7c']), f['p60'])
print('S', f['sa4'], f['sa8'], f['sac'], f['s74'], f['sb0'], f['sd0'])
# 3) BLK0_ONLY 的边界：ph2_0 total_avg 1.011; bit0 row14=1; row18=89
s = p['analysis']['scan']
print('ph2_0 avg', s['ph2_0']['total_avg'], 'rows18', s['ph2_0']['rows_sum'][18], 'row14', s['ph2_0']['rows_sum'][14],
      'phases', s['ph2_0']['phases_sum'], 'bit0 row14', s['bit0']['rows_sum'][14], 'bit0 row18', s['bit0']['rows_sum'][18])
# 4) 静态：GATE 桩读 [sp+0xd0]（desc 指针），唯一写 0x381ea8；0x389fb0 写 S+A8/AC
img = open('work/compress_pr_app.bin','rb').read()
for off in (0x37b608, 0x389fc0, 0x389ef0, 0x389ef8):
    print(hex(off), hex(struct.unpack_from('<Q', img, off)[0]))
EOF
# capstone: 0x382148 原指令 / 0x381ea8 / 0x37dc8c..a0 / 0x389fb0 / 0x37df78..8c / 0x3846c4..dc
```

**逐字节/逐指令已核**（本轮）：`0x381ea8`（唯一 `[sp,#0xd0]` 写，x24=desc）；`0x382148`（`ldr x0,[sp,#0xd0]; ldr w0,[x0]`）；`0x3883cc–3d4`（desc=`0x1DF36CF8+0x14*S+A4`）；`0x37dc60–70`、`0x37dc8c–a0`；`0x37a2b0`；`0x37e06c–94`；`0x389fb0/0x389fc0`、`0x355624/0x355680`；`0x37df78–8c`；`0x3846c4–dc`；`0x383cdc/0x383d2c`；`0x380e3c/40`、`0x381f08–14`；`0x389438/0x38993c/0x38945c`；`0x379708/0x376fcc–d4`；`0x389ad4/0x389ad8/0x389af0`；`0x384884`、`0x384840`；GATE 桩（`disasm_v95pd4.txt +0x338..+0x354`）。

---

## 8. 边界与诚实声明

- **本轮未连相机**；全部依赖 17:52 JSON 与静态镜像（`work/compress_pr_app.bin` sha256 前 16 `75a4946f2b762f0b`）。所引 live 值均为既有 JSON 字段。
- u206/u207 在 18:20–18:21 落盘；本报告已按其口径更正第 1 条（GATE=desc）。若后续文档再变，以本报告 §3 修正表为对账指针。
- **最不确定的两处**：① `src8` 推进律（708 快照 ↔ 0x153=339 与 pd2 941↔6 不自洽；未解，○）；② state6/8 的具体清路（3 条候选无计数，○）。
- `S+A8/S+AC` 由 `0x389fb0` 写的结论是“写点+调用者”的静态定位（◆），但**未 live 验证** 9822/42081 确实经此入口写入（○）。
- `BLK0_ONLY` 的“未用列”结论依赖 stage C 的列范围=0..40、槽=45 的既有静态（u195/u199/u206）；89 格的具体列号未读（○，但 bit0 row18=0 是其必要条件）。
- `0x37DF60` 是否返回 3485、是否 base 早退 = 未读 `cand+4`/s16（○）；“3485 越下界”依赖 pd2 与 13:15/conv/pd4 同镜头同 A8 的假设（◇强）。
- 本文件**只写** `work/round11/reading_reconcile.md`；未改其它文档/脚本/镜像；未连相机、未 apply 任何补丁。
