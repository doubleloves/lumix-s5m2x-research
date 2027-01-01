# round11 · a1rt：fill 跑没跑？——离线可判定性 + 最小观测设计

> 2026-12-18｜子代理 `fill-observability`｜**全程只读离线**：未连相机、未跑 stage/apply、未写 NAND/EEPROM/DRAM。
> 只读：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）、`work/round11/pdmulti_60p_a1rt.txt`、`work/round11/pdmulti_60p_rt.txt` 及 round11 既有离线报告；**只新建本文件**，未改其它任何文件。
> 口径：**file** = 镜像文件偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、`R=[S+0xC0]`、环基 `0x1_0FD61E18`、stride `0x96B8`。
> 证据级：**◆** 逐指令/直读/算术｜**◇** 控制流+读数自洽｜**○** 缺 live 值。

---

## 0. 一页纸（先看这 16 条）

1. **◆ 先校准：`a1rt` 的 32 列和 `rt` 不是同一套地址。** `a1rt` 的 `commit` 列 = `0x41a017948` = **`0x383B40`**（`ctx+560=9`，AF drive 的 cmd9 计数，= v95cg 的 commit 站），**不是 `0x37DCD0`**。`a1rt` **没有** fill / `0x37DCD0` / `0x37DC50` snapshot / push / head / `P+0xAC` / dedup 任何计数（§1.1）。
2. **◆ a1rt 录窗 = 行 229–720（约 24.55 s）**：`e390` 0→1475（60/s）、`call` 0→134、`commit`(drive) 0→134、`skip_score` 0→256,580（=scan 全部）、`skip_u32=0`、`accept=0`、`pick_null=code5=5,219`、`pick_nn=0`、`s16` 站=0。⇒ 每个 out-record 的 `0x380560` 都「194 格全 skip_score → pick NULL → `0x381904` code5」。
3. **◆ 录窗里 `call == commit == 134`（全在行 247–399），`S+1C` 全 0** ⇒ 134 次都到 `0x383B1C` 发 cmd9。这是 **AF drive 相位**，与 fill 无关（`0x37DCD0` 的 caller 只有事件泵 `0x377C18` 与 callback B `0x38A65C`；`e390`→`call`→`commit` 这条链上没有任何 fill）。
4. **◆ 录窗内 PBLM 门完全冻结**：`w27p/g3p/v6e/patb/nb7c` 在行 229–720 **增量 0**（`nb7c` 停在 377,791）。题面的 `nb7c=623,556` 是**全捕获末值**（row 2199，来自 720 之后 74 s preview，Δ=+245,765）。⇒ **「gates 好」不是录窗内事实**。成功窗 `rt` 同样冻结：`w27p` 1,512,872 / `nb7c` 111,919 在行 241→740 不动——rt 的 accept 也是「gates 冻结、吃 preview 留下的 s16」拿到的。
5. **○ 「录窗内 fill 跑没跑」从 a1rt 现有数据判不了**：没有 fill 计数，也没有 `0x37DCD0` 的 call/dedup/pass；`e390/call/commit` 都推不出它（snapshot 是 PD 回调事件驱动，不读 e390）。
6. **◆ 但「fill 至少跑过一次（这个 boot 里）」可从现有读数推出**：录后 `S+0xC0 = slot4`（`0x1_0FD878F8`，非 0）是 `0x37DE40` 的返回；`0x37DE40` 只在「key 命中且 `byte0[slot]≠0`」才返回槽指针，否则返回 0（`0x37DEA8–B0 csel ne`）。而 `byte0=1` 的唯一写点是 `0x37DDF8`，位于 `0x37DDC0 bl 0x37C400` **之后**（同一 commit 内）。⇒ **该 boot 至少一次成功 commit ⇒ fill 至少执行 1 次**。⇒ 「fill 从没跑」在本 boot 不成立。
   - 前提：这个 `S+0xC0` 是录后同 boot 的原值（不是服务模式复位后的 0）。
   - 它只说「这个 boot / 这个槽」，**不说「录窗内」**：录后还有 74 s preview，也可能在之后 commit 出 slot4。
7. **◆ 该 slot4 的 record 两张表全 `0x00FF` + 录后 block0 s16 全 `0x7FFF` / u32 全 3** ⇒ 最近一次对这个槽的 fill，ROI 内 s16 全 `0x7FFF`（stage B invalid）⇒ 那次 fill 写了 0 个 valid 格。**「fill 跑过但白跑」这个组合自洽**。
8. **○ 两种解释在所有已采字段上同像，不能分**：
   - **A（录窗内 fill=0）**：229 之前已 fill 出全 0xFF，录窗内 snapshot/dedup/commit 链停，record 冻在 0xFF；
   - **B（录窗内 fill 持续跑）**：fill 仍按 ~40–54/s（mini5 60p 量级）在跑，但每次读到的 s16 全 0x7FFF ⇒ 每次 reset 回 0xFF ⇒ 结果一样。
   - 两者都：`skip_score=100%`、`accept=0`、`record 全 0xFF`、`s16 全 0x7FFF`、`S+0xC0=slot4`。**只有 fill 计数能分**。
9. **◆ 静态排除「scan 的 record base 不是 S+0xC0 那个 R」**（本题第 3 点）：同一次调用内 `S+0xC0 → 0x381d90 → 0x380fb0 → 0x380560 x25` 逐字相同；`0x3806EC 的 x1 = x25 + 16·(0x30b·arg10+idx)`，`[x1,#0x14]` = record+0xC。**不是别的槽、也不是别的块**（arg10 0/1 只切同一 R 的 face0/face1 表）。逐条见 §2.3。
10. **◇ 「slot 换到空槽致读空」在录窗内已被数据否掉**：若 `0x37DE40` 返回 0，`0x3820dc cbz x8` 会跳过 `0x380fb0` → `0x380560` 不调 → skip_score 不涨；而录窗 `skip_score` 每 Y1 约 194–200 格（`e390` 60/s，每 50 ms 行 ≈527 格）⇒ 每 Y1 的 4 次 scan 都跑到了（S+0xC0 非 0）。但 a1rt **没采 `S+0xC0` hist**，所以「同一时刻 slot 是不是 4」仍是 ○；后验 slot4 不能外推全程。
11. **下一枪最小 4 站**（§3）：`fill_cnt@0x37C400`、`commit_in@0x37DCD4`、`nofind@0x37DD24`、`fill_valid@0x37C97C`（≈144 B）。其中 **fill 计数** 直接分 A/B；`fill_valid` 判「stage B 全 invalid」还是「槽/地址错」；`commit_in − fill − nofind = dedup` 不必单独装站。
12. **判据一句话**：录窗 δ`fill`=0 → 录窗没 fill（0xFF 是上次 fill 的遗产）；δ`fill`>0 且 δ`fill_valid`=0 → fill 在跑但 stage B 全 invalid（S2）；δ`fill`>0 且 δ`fill_valid`>0 而 accept=0 → 槽/地址/arg10/ROI 错。
13. **只读补采（不改 probe，同 boot）**：`byte[R]`、`R+0x61B8`(K)、`R+0x616C`(T[19])、`R+0x61CC`(anchor)、`R+0x6168..B`(ROI)、两张 record 的 `n_le3c`、两张 s16 的 `n_valid`、u32 hist、`head`（`0x1_15C8898C`）、`Punit[0]` / `P+0x6C` / `P+0xAC` / `*0x1_0FA3B424`。
14. **只读判据**：`byte[R]=1`（与 `S+0xC0=slot4` 一致）已证 commit+fill 跑过；`R+0x61B8`(K) / T / anchor **非 0** 是 fill/commit 写过的旁证（`0x37D310` init 只写 record，不写这些）；`ROI=(0,0,41,19)` 时「全 0xFF」才是 s16 全 invalid 的直接对应，否则 0xFF 可能只是 ROI 外。
15. **○ 未决**：录窗内 snapshot 率（mini5 的 40–54/s 不能外推）；a1rt 的 ROI / S+0xC0 hist / head / AC / dedup 都没采；`0x37D310` re-init 未计（它会清 16 槽 byte0 → 与 `S+0xC0=slot4` 矛盾 ⇒ 先验极低）。
16. **别混两个 s16**：`s16` 列（`0x381160 bl 0x37DF60`）= out-record `pick_nn` 后到候选的计数，=0 是 accept=0 的**后果**，**不是 s16 表**。s16 表在 `R+0x6290`(block0) / `R+0x7AFC`(block1)（`R=[S+0xC0]`）。

---

## 1. a1rt 的账（复算）

### 1.1 列映射（32 列；`#f` 的 index = token−1）

`pdmulti_60p_a1rt.txt` 的列序与 `rt` **不同**（同一地址在不同 index：rt 的 `skip_score` 在 #f 8，a1rt 在 #f 4）。按地址对齐：

| #f | 地址 | 字段 | a1rt 末值 | 备注 |
|---:|---|---|---:|---|
| 0 | 41a017900 | w27p | 21,943,800 | 7 门之一（`0x714AE4`） |
| 1 | 41a017904 | g3p | 734,648 | `0x714B0C` |
| 2 | 41a017914 | v6e | 623,556 | `0x714B6C` |
| 3 | 41a01791c | nb7c | 623,556 | `0x714B7C` |
| 4 | 41a017888 | skip_score | 256,580 | `0x3806F4` 分支 |
| 5 | 41a01788c | skip_u32 | 0 | `0x380710` 分支 |
| 6 | 41a017890 | accept | 0 | `0x380714` |
| 7 | 41a0178c0 | pick_nn | 0 | `0x380978` x0≠0 |
| 8 | 41a0178c4 | pick_null | 5,219 | `0x380978` x0==0 |
| 9 | 41a0178c8 | code5 | 5,219 | `0x381904` |
| 10 | 41a0178d4 | n1a8_nn（推测） | 0 | v95cg 同构 pair：0x0D4=nn |
| 11 | 41a0178d8 | n1a8_null（推测） | 5,219 | 0x0D8=null；=pick_null ⇒ 全走此支 |
| 12 | 41a017940 | **e390** | 1,475 | `0x389390` 入口（60/s） |
| 13 | 41a017944 | call | 134 | `0x389BE0`（=0x3830A0 入口） |
| 14 | 41a017948 | **commit（drive！）** | 134 | `0x383B40` `ctx+560=9`，**不是 0x37DCD0** |
| 15 | 41a01794c | s16 站 | 0 | `0x381160 bl 0x37DF60`（**不是 s16 表**，见 §0-16） |
| 16 | 415c88fe8 | state | 0（末） | `0x1_15C88FE8` |
| 17 | 415c89450 | s78 | 6（末） | S+0x78 |
| 18 | 415c89470 | s98 | 2（末） | S+0x98 |
| 19 | 415c8944c | s74 | 0xFF800000 | S+0x74（哨兵；录窗全程） |
| 20 | 415c894a8 | D0 | 0x2738 | S+0xD0 |
| 21 | 415c89408 | S+0x30 | 0xFFFFFF33 | 同 callcommit 的 `S+30`（|S30|>20→常规驱动） |
| 22 | 415c8940c | S+0x34 | 0xFFFFFF33 | |
| 23 | 415c89414 | S+0x3C | 0xFFFFFF40 | 步长 |
| 24 | 415c89418 | S+0x40 | 0x16 | g |
| 25 | 415c89424 | S+0x4C | 0 | 全程 0（没进 F2） |
| 26 | 415c89448 | S+0x70 | 0x030B1329 | 哨兵（全程） |
| 27 | 415c89488 | S+0xB0 | 0x265E | B0 |
| 28 | 415c8947c | S+0xA4 | 0 | |
| 29 | 415c8948c | S+0xB4 | 1（末） | |
| 30 | 415c20bd0 | AFobj+0 | 0（末） | |
| 31 | 415c893f4 | **S+0x1C** | **0（全程）** | ⇒ 134 次 call 全到 `0x383B1C` 发 cmd9（无 10/11/7） |

> `a1rt` **没有** `S+0xC0` 列（`0x415c89498` 不在 32 列里）⇒ slot4 是另一次直读，不可能有逐 50 ms 的 slot 序列（§2.2）。

### 1.2 三段账（row 228 / 229 / 719 / 720 / 2199）

| 量 | 228（preview 末） | 229（录窗起） | 719（录窗末） | 720 | 2199（捕获末） |
|---|---:|---:|---:|---:|---:|
| w27p | 10,919,225 | 10,922,186 | 10,922,186 | 10,922,186 | 21,943,800 |
| g3p | 444,868 | 445,083 | 445,083 | 445,083 | 734,648 |
| nb7c | 377,619 | 377,791 | 377,791 | 377,791 | 623,556 |
| e390 | 0 | 1 | 1474 | 1475 | 1475 |
| call | 0 | 0 | 134 | 134 | 134 |
| commit(drive) | 0 | 0 | 134 | 134 | 134 |
| skip_score | 0 | 0 | 256,580 | 256,580 | 256,580 |
| pick_null/code5 | 0 | 0 | 5,219 | 5,219 | 5,219 |
| accept | 0 | 0 | 0 | 0 | 0 |
| state | 0 | 0 | 8 | 0 | 0 |
| s78 | 6 | 6 | 5 | 6 | 6 |
| s98 | 0 | 2 | 3 | 2 | 2 |

- 段长：preview 0–228 = 11.45 s；**录窗 229–720 = 24.55 s**；之后 720–2199 = 73.95 s（preview 回来，w27p/nb7c 又涨）。
- `state` 轨迹：0×（0–246）→1(247)→0(255)→3(271)→4(286)→8(300)→0(347)→2(385)→8(400)→0(720)。
- `call/commit` 的 134 次全在 247–399（约 7.6 s）：247–254 从 2 涨到 20；271–300 从 20 涨到 96；300–384 停在 96；385–399 从 96 涨到 134。`S+1C` 恒 0。
- 比例（若 Y1≈0.87×e390）：scan/e390 = 256,580/1,475 = **174.0**；pick_null/e390 = 5,219/1,475 = **3.54**（≈4 个 out-record/Y1）；若 4 个 out-record/Y1 ⇒ Y1≈1,305 ⇒ scan/Y1≈196.6（≈194）。和 rt 同构（rt：scan total 266,746 / call 1,300 = 205.2）。
- **录窗内 4 个 out-record/Y1 全 skip_score、全 pick_null**：`0x380560` 的 accept 插入一次都没发生 ⇒ 每次 scan 都因为 `record+0xC > 0x3C` 走 `0x3807d0`。

### 1.3 「gates 好」的勘误 + rt 对照（重要）

```
a1rt:  w27p 在行 229/230 … 719 完全不动（增量 0，只有 229 那一拍的 +2,961 与 720 的 +0）
       nb7c 377,791 固定 491 拍；623,556 是 2199 的值（来自 720 之后的 preview）
rt:    w27p 1,512,872 / nb7c 111,919 在行 241→740 完全不动；741 才 +5,011 / +558
       rt 录窗 accept=29,770（成功）——它吃的是 preview 留下的 s16 内容，不是录窗内 gate 产出
```

⇒ **「gates 好（nb7c 623,556）」不能当 a1rt 录窗的论据**：录窗内 PBLM 门一次没跑（与 `offline_gate0_recording_20261217.md` 的「rec-only w27p=0」一致）。rt 的成功也是在 gates 冻结的录窗里拿到的——所以 a1rt vs rt 的差别不在「gate 好/坏」，而在 **preview 留下的 s16 内容**（以及/或录窗内 fill 是否在跑）。

### 1.4 为什么 e390/call 推不出 fill

- `e390`（`0x389390`）做的：`0x38953c bl 0x37DE40` → `0x389544 str S+0xC0`；`0x389ad4 bl 0x388310`（Y1 eval → scan）。**它只读 record（query），不写 record**。
- `0x37DCD0`（commit）的 caller 只有 `0x377C18`（`0x376940` 事件泵内 `bl`）与 `0x38A65C`（callback B 尾 `b`）。二者都**不在 e390 的调用链上**；e390 只在 `0x376940` 的同一调用里被 `0x33AC40` 状态机调（两件事并列，没有「e390 涨 ⇒ commit 涨」的蕴含）。
- `call` = `0x389BE0`（`0x3830A0` 入口），`commit` = `0x383B40`（cmd9）——它们是 AF drive 的计数，与 `0x37DCD0` 完全无关。
- `0x37DCD0` 的 pass 次数 = `0x37C400` fill 次数（fill 唯一 caller `0x37DDC0`，在 pass 内无条件 bl）⇒ **想知道 fill 跑没跑，直接数 0x37C400 入口即可**。

---

## 2. 「fill 跑没跑」的推断链

### 2.1 能推出：fill ≥ 1（这个 boot）

```
录后 S+0xC0 = 0x1_0FD878F8 = ring + 4*0x96B8 (slot 4)
  → 0x37DE40 的返回值非 0
  → 0x37DEA8 ldrb w1,[slot]; 0x37DEAC cmp w1,#0; 0x37DEB0 csel x0,x0,xzr,ne
  ⇒ byte0[slot4] ≠ 0
  → byte0=1 的唯一写点：0x37DDF8 strb w0,[x20]（w0=1），在 0x37DDA0 之后、
    0x37DDC0 bl 0x37C400 之后（同一 commit 的顺序块；中间没有分支）
  ⇒ 至少一次 commit 成功 ⇒ 0x37C400 fill 至少执行 1 次。
```

**限定**：(i) 这个 `S+0xC0` 须是同一 boot 的原始读数（服务模式复位后 S 会清 0）；(ii) 它是「该 boot / 该 slot」的，**不是「录窗内」**；(iii) 若只信 `0x37D310` 的初始值，byte0 全是 0 → S+0xC0 必为 0，与 slot4 矛盾 ⇒ **「从未 commit」被现有读数直接否掉**。

### 2.2 不能推出：录窗内 fill 跑没跑

两个世界在 a1rt 的全部已采列上同像：

| | A：录窗内 fill=0 | B：录窗内 fill 持续 |
|---|---|---|
| 录窗前 record | 已被 preview 的一次 fill 写成全 0xFF | 同上或首次 |
| 录窗内 `0x37DCD0` | 不 pass（dedup 全跳 / snapshot 停 / nofind） | pass ~40–54/s |
| fill 每次读的 s16 | 不读 | 全 0x7FFF（ROI 内） |
| `skip_score` | 100% | 100% |
| `accept`/`pick_null` | 0 / 5,219 | 0 / 5,219 |
| record 后验 | 全 0x00FF | 全 0x00FF |
| 录后 s16 / u32 | 全 0x7FFF / 3 | 全 0x7FFF / 3 |
| `S+0xC0` | slot4（preview 或更早 commit） | slot4 |

**区分只有 fill 计数（+ commit 三分支）**：

- 若 A：δ`fill`=0；δ`commit_in` 要么 0（snapshot 链停）要么 >0 全 dedup/nofind。
- 若 B：δ`fill`>0；若 δ`fill_valid`=0 → **stage B 全 invalid**（不是 fill 缺席，也不是槽错）。

> 补充：`0x37D310` re-init（全表清 byte0）若发生在录窗，`S+0xC0` 会变 0（0x37DE40 返 0）→ 那一拍的 scan 就不该发生；而 skip_score 连续 491 拍涨 ⇒ re-init 低先验（不能 100% 排除，它若 re-init 后立刻被 commit 恢复则看不出）。

### 2.3 静态确认：scan 的 record base == S+0xC0（同一 R，同一次调用）

先看常量：**file `0x388ec0` 的 qword = `0x1_15C893D8` = S**（本轮直读）。主路（`0x389390`，e390=1475 在跑）在 `0x389ad4 bl 0x388310`。

| # | file | 指令 | 含义 |
|---:|---|---|---|
| 1 | 0x388320 | `ldr x21,[x19,#0xec0]` | 页 `0x388000` → **x21 = S** |
| 2 | 0x3883f8 | `ldr x0,[x21,#0xc0]` | **x0 = S+0xC0 = R** |
| 3 | 0x3883fc | `bl 0x381d90` | arg0 = R |
| 4 | 0x381dcc | `str x0,[sp,#0xc8]` | 存 R |
| 5 | 0x38209c | `ldr x8,[sp,#0xc8]` | x8 = R |
| 6 | 0x3820dc | `cbz x8,...` | R==0 就跳过（不调 0x380fb0） |
| 7 | 0x3820e0/0e4 | `ldrb w0,[x8]; cbz w0` | byte0[R]==0 也跳过 |
| 8 | 0x382140 / 0x382144 | `mov x0,x8; bl 0x380fb0` | arg0 = R |
| 9 | 0x380fb8 / 0x380fc0 | `mov x8,x0; str x0,[sp,#0xd8]` | 存 R |
| 10 | 0x381064 / 0x381068 | `ldr x0,[sp,#0xd8]; bl 0x380560` | arg0 = R |
| 11 | 0x38057c | **`mov x25,x0`** | **x25 = R** |
| 12 | 0x38058c / 0x380590 | `ldr w0,[sp,#0x28d8]` → arg10 | 栈参 arg10（0=face0 / 1=face1） |
| 13 | 0x380594–0x38059c | `x0=0x30b0; madd x0,x1,x0,x25; add x0,x0,#8` → `[sp,#0xb8]` | 表基 = R+8+0x30b0·arg10 |
| 14 | 0x38063c–0x380658 | `mov x0,#0x30b; …; mul x0,x1,x0; str x0,[sp,#0x80]` | 行跨距 = 0x30b 格 |
| 15 | 0x3806e0–0x3806e8 | `ldr x1,[sp,#0x80]; add x1,x1,x0; add x1,x25,x1,lsl #4` | **x1 = R + 16·(0x30b·arg10+idx)** |
| 16 | 0x3806ec | `ldrh w2,[x1,#0x14]` | **record+0xC = score** |

- `x25` 正是 `0x380560` 的 arg0 = `[S+0xC0]`（0x3883f8 那次读的 R，同一 `0x388310` 调用内）。
- `S+0xC0` 的写点只有 `0x389544`（`0x389390` 内，`0x38953c bl 0x37DE40` 之后）与 `0x38A068`（`0x38A020` 内）。`0x388310` 内不写 `S+0xC0`；`0x388310` 的唯一 caller `0x389ad4` 就在 `0x389390` 内、在 `0x389544` 之后 ⇒ 0x3883f8 读到的就是同一次查询（同一次 `0x37DE40(Punit[0])`）刚写的值。**没有「S+0xC0 是 A 槽，scan 用 B 槽」的静态缝隙。**
- arg10 来自 `0x381d90` 的 desc（`desc[+0xC]`=0 / `desc[+0x10]`=1，slot_switch §4.2）：pass0 = face0（+0）、pass1 = face1（+0x30b0）。**同一 R** 的两张表，不是另一块。
- 另一条 `0x380fb0` 入口 `0x382c38`（`0x382b20`）属 `0x385ce0 → 0x382b20`（caller `0x386ed8`；`0x385ce0` ← `0x38a580/0x38a9bc` 的 callback B/静照支），x0 来自 `0x385ce0` 的 arg0（`[sp+0x60]`），本录窗不是它（e390 主路在跑，scan 的 4×/Y1 与 `0x381d90` 的 2pass×2zone 一致）。
- ⇒ **第 3 点「record 基址不一致」排除**。剩下的只可能是：(a) 换槽（无 hist，但见 §0-10 已被 skip_score 连续否掉「空槽」）；(b) ROI / arg10 / 记录偏移；(c) fill 与 scan 的**时间差**（读到的表是后来被重写的）；(d) 「没有 fill」本身。

---

## 3. 最小观测设计（下一枪）

### 3.1 计数站：真·最小 4 站（≈144 B，换掉 4 个 gate 站即可）

> 依据：v95cg cave 872 B 已满（`work/s9port/probe/v95cg/NOTES.md` §1：7 个 gate 站 252 B）。**a1rt 已证 7 个 gate 计数在录窗内冻结** ⇒ 下一枪可以整组砍掉 7 门（252 B）换 fill 站。单计数站同 v95cg 的 e390/call/commit 站 ≈ 36 B。

| 代号 | 站（file） | 精确位置 / 装法 | 计什么 | 约 B |
|---|---|---|---|---:|
| **FILL** | `0x37C400` | 入口 `stp x19,x20,[sp,#-0x110]!` → `b cave`；stub：`cnt++`；重放 `stp`；`b 0x37C404`。（或挂 0x37C41C `mov w1,#0xff00ff`，重放后 `b 0x37C420`） | **fill 调用次数**（= commit pass） | 36 |
| **CIN** | `0x37DCD4` | 在 `0x37DCD0 cbz x0` 之后（P≠0 才计）；`adrp x7,#0x37d000` → `b cave`；重放 adrp；`b 0x37DCD8` | **commit(0x37DCD0) 入口（P≠0）** | 36 |
| **NOFIND** | `0x37DD24` | `ldr x22,[sp,#0x18]`（16 槽 no-match 的汇合点；入边只有 `0x37DD20` fallthrough 与 `0x37DD3C b.eq`）；重放 `ldr`；`b 0x37DD28` | **扫 16 槽找不到 key** | 36 |
| **FILLV** | `0x37C97C` | `ldr w3,[x20,#0x21b8]`；**唯一入边 = `0x37CA0C b.ne`**（s16≠0x7FFF 的 valid 分支）；重放 `ldr`；`b 0x37C980` | **fill 读到的 valid 格数**（每次 fill 的 ROI 内 s16≠0x7FFF 的格数；累计 = fill 写的 record 数） | 36 |

**闭合**（◆ 逐指令）：`CIN = dedup + NOFIND + FILL`（`0x37DCD0` 对 P≠0 的出口只有三处：`0x37DCE8 b.eq→0x37DE14`；`0x37DD24`（no-match）；成功 → fill）。⇒ **dedup 不用单独装站**：`dedup = CIN − NOFIND − FILL`。
`fill_valid` 不需要再读 record 表：每 fill 的 valid 数累计 ≈ `n_le3c`（fill 写的 score 必 ∈[0,0x3C]）。

**可选加 2 站（推荐，若能再砍 2 门或 n1a8 48 B）**：

| 代号 | 地址 | 计什么 | 为什么 |
|---|---|---|---|
| **SNAP** | `0x37DC58`（`0x37DC50` 的 `mov x19,x0`；入口 `stp` 之后） | snapshot 次数 | 分「snapshot 没跑」vs「snapshot 有但 AC 没变/没找到」 |
| **S16V** | `0x37AB80`（`strh w0,[x3,#4]`，stage B valid s16 写点） | stage B 写 valid s16 的次数 | 独立于 fill 看 stage B 是否在产 valid（对照 0x37A7EC invalid 写点） |

**可不装**：`dedup` 站（用闭合算）、`push/head`（若有余量装 0x37D918 / `head` hist 更好，判换槽）、`0x37D310 init`。
**预算样例**：FILL+CIN+NOFIND+FILLV = 144 B；再 +SNAP+S16V = 220 B ≤ 252 B（砍 7 门）。挂 0x37C400 的 `stp` 重放 / 各种寄存器 clobber 需按 v95cg 的 build audit（只允许 x9–x17/x22，写前做 Unicorn / NZCV 校验）。

### 3.2 预期量级（a1rt 同款 24.55 s 录窗）

| 量 | a1rt 实读（录窗） | 若 snapshot 率同 mini5 60p（40–54/s） | 备注 |
|---|---:|---:|---|
| e390 / Y1 | 1,475 / ≈1,300 ◇ | — | 60/s |
| call / drive-commit | 134 / 134 | — | 前 7.6 s 的 drive 相位 |
| **δFILL** | ? | **≈980–1,330** | 40–54/s × 24.55 s（不能外推，仅量级） |
| **δCIN**（0x37DCD0 入口） | ? | **≈5,200** | mini5: 2,132/10 s = 213/s |
| **δdedup** = CIN−NOFIND−FILL | ? | ≈4,000–4,200 | mini5 dedup 81.1% |
| **δFILLV** | ? | 0（若 stage B 全 invalid）/ 每次 fill ≥1 | 若 >0 而 accept=0 ⇒ 槽/地址错 |
| δSNAP（可选） | ? | ≈980–1,300 | mini5 403–536/10 s |
| δS16V（可选） | ? | 0 或 >0 | 录窗 gate 冻结 ⇒ 倾向 0 |

### 3.3 预注册判据（录窗 h0→h1 的 Δ）

| # | 观测（Δ = h1−h0，录窗内） | 判定 / 下一步 |
|---:|---|---|
| 1 | δFILL = 0，δCIN = 0（δSNAP=0） | **snapshot/commit 链没跑**（事件断）→ 查 0x37DC50→0x3796F4/0x37976C 上游、0x3465C0/0x93A278 |
| 2 | δFILL = 0，δCIN > 0，delta_dedup ≈ δCIN | **有 commit 调用但全 AC-dedup**（P+0xAC 没变）→ 「无新 AC」旧读法 S1a |
| 3 | δFILL = 0，δCIN > 0，delta_dedup ≪ δCIN，δNOFIND ≈ δCIN−dedup | **有新 AC 但 16 槽按 key 找不到** → 查 P+0x6C / head / push / H5 |
| 4 | **δFILL > 0，δFILLV = 0** | **fill 在跑，每次读到的 s16 全 0x7FFF（ROI 全 invalid）→ S2：stage B 全 invalid**；根因回 stage B 输入 / PBLM 门（w11/w14/w3/…） |
| 5 | **δFILL > 0，δFILLV > 0，accept = 0** | **fill 写了 valid record 但 scan 没接受 → 槽/地址/arg10/ROI 错**（先查 S+0xC0 hist、arg10、ROI、record 偏移） |
| 6 | δFILL > 0，δFILLV > 0，accept > 0 | 正常（rt 型） |
| 7 | δS16V > 0 但 δFILL = 0 | stage B 产了 valid s16，但 fill 缺席 → commit 链断（不是 stage B 的问题） |
| 8 | δFILL > 0，δFILLV > 0，accept=0，且 S+0xC0 hist 显示换槽 | 换槽 / 读点不一致 → 查 0x389544 与 0x3883f8 之间、head |
| 9 | δFILL > 0，但 δCIN−δNOFIND−δFILL ≠ 0 | 计数站/分支账不自洽 → 先修站（或 `0x37DCD0` 又有新 caller/路径） |

**一句话（题面要求的三分）**：
- `fill=0` ⇒ **录窗内从没 fill**（0xFF 是上一次 fill 的遗产；不是「没 fill」这个 boot）。
- `fill>0` 且 `fillvalid=0` ⇒ **fill 在跑、stage B 全 invalid**。
- `fill>0` 且 `fillvalid>0` ⇒ **槽/地址/arg10/ROI 错**（fill 有料，scan 看不到）。

### 3.4 只读 / 零改 probe 的补采（同 boot，立刻可做；不能判「录窗内」）

`R = [S+0xC0] = 0x1_15C89498`（读数应为 `0x1_0FD878F8`）。逐项：

| 读什么 | 地址 | 期望 / 判据 |
|---|---|---|
| `byte[R]` | R+0 | **必须 =1**（否则 S+0xC0=slot4 不成立/已变）→ 证 commit、fill 跑过 |
| `u32[R+4]` key | R+4 | 应 = `P+0x6C`（P=`Punit[0]`，`0x1_15C21A70`→`[P]`） |
| `K` | R+0x61B8 | **fill 写**；前窗值 340,787 (`0x53333`, P_A8=180/6a=58/68=200)。非 0 ⇒ fill 跑过 |
| `T[0..18]` | R+0x616C+4r | **fill 写**（ROI 行）；非 0 ⇒ fill 跑过 |
| `w0` / `scale` / `w4` | R+0x61C4 / 0x61C8 / 0x61BC | fill 写（w4 应 0x10000） |
| `anchor` | R+0x61CC | **commit 写** = 当时 `u32[ctx+0x38]`（≈该拍 D0）；非 0 ⇒ commit 跑过 |
| `ROI` | R+0x6168..616B | 读 `(col0,row0,W,H)`；若 =(0,0,41,19) ⇒ 全表（全 0xFF 才等价 s16 全 invalid） |
| `record` hist ×2 | R+0x14+16·idx / R+0x30C4+16·idx | `n_le3c`（应 0）、`n_00ff`（应 779）、其它 |
| `s16` ×2 | R+0x6290+2·idx / R+0x7AFC+2·idx | `n_valid`（≠0x7FFF）应 0；u32 hist（`R+0x68A8` / `R+0x8114`）应全 3 |
| `head` / `cur` / `next` | `0x1_15C8898C` / 8D / 8E | 看环位置；只能与录前比 |
| `Punit[0]`、`Punit[8]` | `0x1_15C21A70` / +8 | 指向哪个 P（arr2 槽 or 固定 P_cur） |
| `P+0xAC` vs `*0x1_0FA3B424` | — | 相等 ⇒ dedup 处于「已 commit 过」；不等 ⇒ 有 pending 新 AC |
| `Punit[0]`→`P+0x6C` | — | 与 `[R+4]` 比；看 key 是否 drift |

> ⚠ 这些都是「现在」的状态：**不能**回答「录窗内 fill 有没有跑」，只能回答「这个 boot 里 fill/commit 有没有写过、最后一次 fill 的 s16 是不是全 invalid」。真正的「录窗内」只能靠 §3.1 的计数。
> 特别：`R+0x61B8`(K)/`T`/`anchor` 都不是 `0x37D310` 的 init 写点（init 只写 record 的 +0..+2、+4/+8、+0xC/+0xE，然后整槽 memcpy 0..15）⇒ 它们非 0 是「fill/commit 写过」的旁证（slot0 的初值若为 0 则更强）。

### 3.5 下一枪最小采集清单（照抄即可）

1. **一包 4 站**（§3.1）：`FILL@0x37C400`、`CIN@0x37DCD4`、`NOFIND@0x37DD24`、`FILLV@0x37C97C`（+ 有余量再 `SNAP@0x37DC58`、`S16V@0x37AB80`）。砍掉 v95cg 的 7 门站（录窗冻结，已无用）腾 252 B。
2. **同窗 h0/h1**：录前读一次全部计数、录后（停录后立刻）读一次；算 Δ。**h0/h1 必须在同一 boot**。
3. **同窗字段**（a1rt 已有列照旧，另加）：`S+0xC0` 槽号（在 `0x389544` 后采，或 Y1 拍读 `S+0xC0`）、`head`(`0x1_15C8898C`)、`P+0xAC` vs `*0x1_0FA3B424`、`P+0x6C`、`Punit[0]`、`ROI`（R+0x6168..B）。
4. **读一次 record 表**（两 face）的 `n_le3c`；或直接用 `FILLV` 的累计判（等价）。
5. **不要**：把 a1rt 的 `commit` 列（0x383B40/drive）当 `0x37DCD0`；不要把 `s16` 列（0x381160）当 s16 表；不要拿全捕获末值的 `nb7c=623,556` 当录窗 gate 证据。
6. 判读：按 §3.3 表；主判据三句在 §3.3 末尾。若 `FILL>0` 且 `FILLV=0` → 转 stage B 输入（w11/w14/w3 等）或 PBLM（eSM46/gate）——此时「fill 缺席」假设关闭，S2 成立。
7. 备选（不改 probe）：只读 §3.4，可直接判「fill 是否至少写过」（K/T/anchor 非 0、`byte[R]=1`）；但不能判录窗内。

---

## 4. 复算（只读，可重跑）

```python
# .venv-mac/bin/python；只读 work/round11/pdmulti_60p_a1rt.txt / compress_pr_app.bin
lines = open('work/round11/pdmulti_60p_a1rt.txt').read().splitlines()
data = [l.split() for l in lines if not l.startswith('#')]   # 33 token：ts + 32 cols；col i = token[i+1]
V = lambda i, c: int(data[i][c+1], 16)
# 录窗边界
for i in (228, 229, 719, 720, 2199):
    print(i, 'w27p', V(i,0), 'nb7c', V(i,3), 'e390', V(i,12), 'call', V(i,13),
          'commit(drive)', V(i,14), 'skip', V(i,4), 'accept', V(i,6),
          'pick_null', V(i,8), 'code5', V(i,9), 'state', V(i,16), 's78', V(i,17), 's98', V(i,18))
# 录窗内 gate 是否冻结
for c in (0,1,2,3):
    print('col', c, 'changes in 229..720 =', sum(V(i,c)!=V(i-1,c) for i in range(229,721)))
```

**硬数复算（本轮）**：
- `skip_score` 0→256,580；`skip_u32=0`；`accept=0`；`pick_null=code5=5,219`；`pick_nn=0`；`s16` 站=0；`e390=1,475`；`call=commit=134`；`S+1C=0` 全程。
- `nb7c`：228=377,619 → 229=377,791 → 719=377,791 → 2199=623,556（录窗 Δ=0；后段 Δ=+245,765）。
- `w27p`：228=10,919,225 → 229=10,922,186 → 719 同 → 2199=21,943,800（录窗 Δ=0）。
- `rt` 对照：w27p 241=1,512,872 → 740 同；nb7c 241=111,919 → 740 同（741 才 +5,011/+558）。
- 地址链：0x388ec0 qword=`0x1_15C893D8`（S）；0x3883f8→0x3883fc→0x381dcc→0x38209c→0x382140→0x382144→0x380fb8→0x381064→0x381068→0x38057c（x25=x0=R）→0x3806ec（`ldrh [x1,#0x14]`）。
- `0x37C97C` 唯一入边 = `0x37CA0C b.ne`（B.cond imm19 需 `>>5 & 0x7FFFF` 解；本轮扫过：无其它入边）。
- `0x37DCD0` 的 caller：`0x377C18`、`0x38A65C`（+ 孤立 `0x10039D0`）；`0x37C400` 的 caller：只有 `0x37DDC0`。
- `0x37DC50`（snapshot）caller：`0x3796F4`、`0x37976C`（本轮重扫；无第三个）。

**引用（只读）**：`offline_function_commit_fill_20261217.md`（§2.2–2.6/§7）、`offline_commit_fill_static2_20261217.md`（0x37C400 分支）、`offline_record_table_20261217.md`、`offline_slot_switch_20261218.md`（§1.1/§5）、`offline_callcommit_review_20261218.md`（§3/§4）、`invalid_s16_deep.md`（0x37A7EC/0x37AB80）、`offline_s30_to_state5_20261218.md`（S+30/34/3C/40 语义）、`work/s9port/probe/v95cg/NOTES.md`（16 站与 872 B）、`pdmulti_60p_rt.txt`。

> 备注：题面提到的 `offline_stageb_invalid_20261218.md` 不存在；对应内容本轮用了 `invalid_s16_deep.md`（`0x37A7EC` invalid → s16=0x7FFF / u32=3；`0x37AB80` valid 写点）。
