# round11 · 离线：#1 main(100%) vs #2 main(0) 的差分 —— v95cg rec-only 两次探针的机制候选与可证伪判据

> 2026-12-17 22:4x–23:0x｜子代理 `main1-vs-main2`｜**全程只读离线**：未连相机、未 stage/apply、未写 NAND/EEPROM/DRAM；**只写本文件** `work/round11/offline_main1_vs_main2_20261217.md`。
> 输入（只读）：`work/round11/cg60e_rec_only_h1.json`（#1，22:36:39–47）、`cg60e_rec_only2_h1.json`（#2，22:38:5x–22:39:12）、`cg60e_console_h1.json`/`cg60e_console_h0.json`（22:33 读，含 `delta`）、`pdmulti_60p_{v6open,v6open2,v6open3,v6open4,cg60e}.txt`（及 15 个 60p pdmulti 窗做对照）、`offline_v6open_analysis_20261217.md`、`offline_s74_scale_20261217.md`、`offline_synthesis_20261217.md`、`offline_af_state_endpoint_20261217.md`、`offline_state_phase_s98_20261217.md`、`offline_s16_magnitude_20261217.md`、`offline_pd_quality_20261217.md`、`offline_s78_code2_reconcile_20261217.md`、`s9_s1m2e_candidate.md`、`cand_target_review.md`、`sb0_clamp_hold.md`、`work/s9port/probe/v95cg/{README_v95cg,NOTES}.md`、并行子报告 `offline_record_table_20261217.md` / `offline_gate0_recording_20261217.md`（22:57 落盘，与本文独立、结论一致）、`work/compress_pr_app.bin`（V2.7，sha256 前 16 `75a4946f2b762f0b`；capstone 逐条复核了 `0x37C400/0x380560/0x3806EC/0x383B40/0x383E00/0x37D310`）。
> 地址口径：**file** = app 镜像偏移（本文写 0x3806EC 等均 file）；VA=file+`0x1_1CA36000`；PA=VA+`0x3_00000000`。`S=0x1_15C893D8`、`ST=0x1_15C88FE8`、`R=[S+0xC0]`。
> 证据级：**◆ 直读/逐指令/纯算术**｜**◇ 控制流+读数自洽**｜**○ 待证/缺 live**。
> 口径提醒：v95cg 的 16 站**不含 D0 / B0 / S74 / BF / B4 / S0 / P_ring**；这些量只来自 22:38:10 的一次 console 读或 pdmulti 50 ms 快照；v95cg 也只有**窗内总量**（无逐 Y1 时间序列）。凡下面写「#1/#2 窗内」而没有对应站的，一律 ○。

---

## 0. 一页纸结论（先看这 16 条）

### 0.1 差分一句话

1. **◆ 差分全在「stage-B 的 s16 有效表」这一层，且只此一层**：两窗的 Y1/e390、scan 中心数/Y1（**194**）、pick 调用数/Y1（**4**）、s98=3、sb8=1、s8c=5、s4c=0、sa4=0、GATE 全 0 都**逐项相同**。唯一变的是 SCAN 的三桶：
   - **#1**：`scan=81,480=194×420`，`skip_score=76,020=181×420`（93.3%），`skip_u32=0`，**`accept=5,460=13×420`（6.7%）**。
   - **#2**：`scan=81,674=194×421`，**`skip_score=81,674=194×421`（100.0%）**，`skip_u32=0`，`accept=0`。

2. **◆ `skip_score` 不是「分数不够」，是「s16 invalid / 未 fill」的同一个东西**。`0x3806EC ldrh w2,[x1,#0x14]` 读的是 record+0xC（`0x37D310` 初始化 `0x00FF`）；`0x37C400` 的 fill 对 **`s16==0x7FFF` 的格直接跳过**（`0x37CA04 ldrsh; cmp #0x7fff; b.ne`），写过之后又被 clamp 到 ≤0x3C（`0x37C9D0 cmp #0x3c; csel ... w7=0x3c`），而门是 `cmp #0x3c; b.hi`（0x3c 不算 hi）⇒ **只要 fill 过就一定过门；能 >0x3c 的只有未 fill 的 0x00FF**。
   ⇒ **#2 的 `skip_score 100%` ≡ 194×421 个候选中心全部 `s16=0x7FFF`（invalid）或未 fill**；不是 score 阈值、不是 u32（u32 门在 score 门之后，`skip_u32=0` 说明 #2 根本没走到 u32 门）。

3. **◆ 两窗 GATE 七项全 0**（`w27p=0, g3p=0, vap=0, vcp=0, v6e=0, patb=0, nb7c=0`）。`w27p` 是「过 w27 的元素入口」；=0 说明 **rec-only 8 s 内没有 1 个 PBLM 元素走到 G3 及以后**。⇒ #1 的 5,460 个 accept 不可能是窗口内新 PBLM 产出的，只能是**窗口外（preview）留下的存量**。
   再结合 `accept=13×Y1`、`skip_score=181×Y1`、`pick=4×Y1`、`pick_nn=1×Y1` **全部恰好整除** ⇒ **#1 的 13 个有效格在整个 8 s 内是同一批、冻结不变**（◇：像素级时间序列未采，不能逐拍证「每拍都 13」，但整除形态 + 无新 gate 活动支持「冻结」）。**#1 的 main = 回放 preview 冻结下来的候选表。**

4. **◆ 下游链 #1 完全跑通、#2 全断在同一级**：
   - #1：`accept 13/Y1 → pick_nn 420（1/Y1）→ n1a8_nn 420 → s78=0（code0）×420 → s16 420（1/Y1，bl 0x37DF60）→ call 420（1/Y1）→ D0 41,900→9,822`。
   - #2：`accept 0 → pick_null 1,684（4/Y1）→ code5 1,684 → s78=5×421 → s16=0, call=0, commit=0`。
   - `e390=480/481`（**= 60 fps × 8 s = 480 的帧计数**；`y1/e390=0.875/0.8753`）不变 → **入口/帧节拍/扫描次数都没变**，变的是「扫到的中心里有没有 valid s16」。

5. **◇ 「为什么 #1 的表有 13 个 valid、#2 没有」的头号候选 = record 表是「最近一次 fill（commit）的 s16 快照」；#1 吃的是开录前旧快照（13 个 filled），#2 之前 ~1.5 min preview 里又跑了一次 PBLM 门与 commit/fill，新快照全 invalid（s16=0x7FFF→不 fill→0x00FF）→ skip_score 100%**。
   - 关键静态（本轮 capstone + 并行 `offline_record_table_20261217.md` 复核）：候选 record **只有两处写者** —— `0x37D310`（AF 上下文初始化；唯一 caller `0x357b80`；**不是**每 Y1/re-arm 跑）与 `0x37C400`（**fill**；唯一 caller `0x37DCD0` commit ← `0x377c18`，只在「新 snapshot key commit」时跑，`P_cur+0xAC` 相同则 dedup）。**fill 每次先把 779×2 条 record 全部 reset 为 0x00FF/0xFF800000，再只对 s16≠0x7FFF 的格写 score** ⇒ **record 表 = 最近一次 fill 的 s16 快照**；**没有 per-Y1 / 每次 re-arm 的 record 清零**。
   - 22:38:10 的读数是 `state0, s78=6, s98=2, D0=9822, B0=9822, B4=1, BF=21`。这与 `0x38A200` 的 **reset packet** 逐项吻合：`s98=0→2`、`s78=6`、`0x3843B0 state=0`、`B4=1`、`BF++`、`S+B0=cam+B94=D0`（`0x38A290`）——**但 re-arm 不写 record 表**，所以「reset 清表」这条不成立。
   - 同型 packet 在别的停录后**直接采到过**：cg60e 停录后（row 1032 起：`state0 s78=6 s98=2 B4=1 BF=18 D0=B0=41900`）、v6open4 停录后（`BF=23, B0=D0=9996`）；说明这是常规收尾，不是 #1 独有。
   - #1 停录（22:36:47）→ 22:38:10 之间 BF 从 18→21（+3）、`B4 0→1`、`s98 3→2`、`state 8?→0`、`B0=D0=9822`；**#2 的 s98=3 / s78=5 / state8 则是在这之后重新走出来的**。
   - 可判别的三条子机制（先验排序，来自 `offline_record_table` §0-12）：**(a) 同槽被 `0x37C400` 重新 fill 成全 invalid**（新 snapshot key commit 发生在 22:36:47→#2 的 preview 里）；**(b) `[S+0xC0]` 换到另一个从未 fill 的环槽**（16 槽初值 0xFF，`S+0xC0` 未采 ○）；**(c) `0x37D310` 全表 re-init**（唯一 caller 是 AF 上下文初始化，无用户动作，先验低）。**看 `[S+0xC0]` + record score 直方图 + `0x37C400` fill 计数即可三分**（§6 E3）。

6. **◇ D0 不是候选链的输入，且「D0 在 AC 端」被证明既非充分也非必要**。
   - 静态：`0x380560` 的所有 `#0xd0` 全是栈偏移，不收 `S+D0`；`0x381D90` 里 D0 只在**候选已经确定（zone 码≤1）之后**、经 `0x381DD0→[sp+0xf4]→0x382708` 做「候选与当前镜位的距离」比较（`0x38227C` 只写 out+0x78，无后续读者）——**D0 不可能把「有候选」变成 NULL**。
   - 数据：**v6open4（22:26）就从 D0=41,907（AC 端）起步，main=0**；cg60e 从 9,994 一路扫到 41,900，main=0；cg60e 停录后 41,900 处的 58 s preview 也是 s78=6；20:40 的 main 97.5% 录窗起点反而在 **D0=26,272（下段；前一 preview 拍 34,192）**。⇒「#1 前 D0 在 AC 端」不能解释 #1 main。
   - 唯一还站得住的 D0 角色是**间接**：镜位/焦点状态影响 PD 信号是否 valid（○，未证）。
   - **注意**：**不能把 22:38:10 的 D0=9822 当作 #2 的 D0**。那是窗口前快照；#2 的 421 个 Y1 全是 state8、0 个 state0 ⇒ 扫掠（state0→4→8，或→2→8）很可能在 22:38:10→#2 之间就发生了（cg60e 从 A8 起步是 state4→8 扫到 AC）。#2 期间 `call=0` ⇒ 若期间没有别的驱动路径，D0 可能仍停 9822（○，无逐拍读数）。**「#2 的 D0=9822（A8）」只能写成 ○，不能当事实用。**

7. **◆ state 8 是「果」不是「因」**（题面问的 0→8）：
   - 时序：22:38:10 还是 state0；#2 的 421 个 Y1 全部 state8。`0x3843B0` 只在 **out 码已定（s78）之后**跑：state0 遇 `s78≥2`（other）→ 起一轮扫掠 → `1/3 → 2/4 → 6 → 8`。cg60e 是 `0→4→8`（起于 A8、扫到 AC），v6open4 是 `0→2→8`（起于 AC、扫到 A8）。
   - 静态：`0x3843B0` 不参与 `0x380560` 的候选/评分，也不写 s16/record；它只决定输出目标 `S+B0`。
   - 自锁：state8 只有在 `B8∈{1,4}` 且 **main** 且 `|D0−clamp(S74)|≤T8` 连续 `R` 帧才能退 0。`s78=5` 时永远退不了 → **它放大/锁死了 #2，但不是 accept=0 的因**。
   - #1 的 state0 同样是**果**：`state0 + main` 走 `0x3844EC→…→fail` 保持 0（不扫掠、B0 保留 S74 直驱）；不是「因为 state0 所以 main」。

8. **◆ B4 / BF 也不解释**：`B4` 只是 `0x388f60` 的 s98 资格 latch（B4==0 直通；B4!=0 时看 A4/BF/cam 支），`BF` 只是 `0x38A2B0` 的 mod-8 代数（`0x10+((S+C4+1)&7)`）；两窗 `s98` 都是 3（100%）→ 资格门都放行过。**没有任何静态路径从 B4/BF 到 0x380560 或 record+0xC**。#1/#2 窗内 B4/BF 未采（○）；`BF=21` 是 #1 停后 reset 的值。

9. **◆ 「上次 main 残留 / S0」也不是充分条件**：#1 已经产生 420 个 main（S+12/14 有 last-main、S0 可能=1），#2 仍然 0。S0=1 只是让 `0x381D90` 用 `S+12/S+14`（上一 main 的 col/row）当 **zone 起点**，不改变某个中心的 s16 validity ⇒ 非充分（◇；#2 的 S0 未采）。
   其他已排除：**G3/v6 门阈值**（两窗 w27p=0，门根本没被走到，且同配置）、**u32 门**（#1 skip_u32=0；#2 没到这一门）、**score 阈值**（见第 2 条，fill 过就必过）、**画幅/zone 几何**（scan/Y1=194 两窗完全相同）。

### 0.2 机制候选排序（答案）

| 排名 | 候选机制 | 能否解释 `accept 5460→0` | 能否解释 `state 0→8` | 证据级 |
|---|---|---|---|---|
| **1** | **H1 record 表=最近一次 fill 的 s16 快照；#1 用开录前旧快照（13 个 filled）；#1 停后 ~1.5 min preview 内新一次 PBLM/commit/fill 把它改写为全 invalid** | ✓ 直接（13 个冻结 valid 格 → 0；只需 1 次新 fill） | ✓ 但为旁果（s78=5→扫掠） | ◇ 强 |
| **2** | **H2 D0/焦点位置**（AC→A8 或端别改变实际 PD 有效性/焦点） | △ 仅间接，且 AC 端反例 2 个 | ✗ | ○ 未证 |
| **3** | **H5 窗内有一轮新 PBLM 但全部死在 w27 之前**（`nelem>0, w27p=0`）→ 覆盖 valid→invalid | ✓ 可解释（但无 nelem 读数） | ✓ 旁果 | ○ 未测 |
| **4** | **H3 state8** | ✗（时序在 s78 之后；结构上不进候选链） | —（它是被解释项） | ◆ 果 |
| **5** | **H4 B4/BF 代际 / s98 资格** | ✗（两窗 s98 都 3） | ✗ | ◆ 排除 |
| **6** | **H6 上次 main 残留 / S0** | ✗（#2 就在 #1 之后） | ✗ | ◆ 非充分 |
| **7** | **G3/v6/u32/score 阈值/几何** | ✗（w27p=0；skip_u32=0；fill 语义） | — | ◆ 排除 |

### 0.3 与历史 main 的统一规律（◇）

10. **在所有 60p `pdmulti` 窗（15 个）里，录窗 main>0 只出现过一次：20:40 `v6open` run1**。而它恰好是**唯一**一个「录前 eSM46 preview 出现过 main」的 v6 门开窗（preview `main 34/1017`，集中在最后 ~1.6 s：state3/A4=1/B8=0）。其余 v6 门开窗（v6open2 20:45、v6open4 22:26、cg60e 22:31）录前 preview `main=0` → 录窗 `main=0`。
    ⇒ **「录窗 main」的经验必要条件（在本数据内）≈ 录前 preview 已经处在 main / 已留下有效候选表**。这是 #1 唯一不反例的「历史条件」。
    - **preview main 不充分**：obs5（pre-main 86/458）与 sfields4（13/106）录窗仍 main=0 —— 但那是另一栈（G3=100/半按/`code2` 主导），不能与 v6 门开窗混比。
    - **「preview 长」不充分**：cg60e 录前约 4.5 min preview（gap 188 s + 窗口内 85 s），main 0。
    - **「录过就 0」不成立**：#1 前面 cg60e 刚录过 24.5 s，仍 main。
    - **「D0=AC」不成立**（v6open4/cg60e 反例）；**「state0」不成立**（所有窗起始都是 state0）；**「刚 main 过就够」不成立**（#2）。
    - 端别：**#1 的 main 必须选到 s16<0 的候选**（T≈D0，Δ=K·s16<0 → 向 A8 驱，D0 41,900→9,822）；20:40 run1 选中的 429 是 **s16=+440**（Δ=+2288 → 向 AC 驱，D0→42,081）。**同一套「冻结候选」机制，s16 符号不同→端别不同** ◇。0x381D90 选哪个候选（row/col）没采（○）。

### 0.4 下一枪（最省的一刀，详见 §6）

11. **E1（0 改、最便宜）**：同配置 → 看 pdmulti 到 preview **出现 s78 main（含 state3/A4=1/B8=0）** → 立刻录 8 s → v95cg h1。
    - 若 `accept>0 ∧ pick_nn>0 ∧ s78 main>0` → #1 可复现（之后只需回答「preview 为何能 main」）；
    - 若 `accept=0 ∧ skip_score 100%` → 「4.5 min preview」本身不充分，#1 是一次性/另有隐变量。
12. **E2（必做，补最大缺口）**：用 **pdmulti（50 ms）从 preview 一直采到停录后再录**，同窗采 `D0/B0/S74/BF/B4/s78/s98/state/s8c/s4c`；覆盖 22:33–22:39 的 4.5 min gap。看：preview 有没有 main？state 0→8 在什么时刻？D0 怎么走？BF 在哪一拍跳？
13. **E3（探针加站，下一包）**：`record+0xC` 直方图（0..60 / 0xFF00）、s16 invalid 计数（`0x37A7D4`）、`0x37C400` fill 入口/跳过计数、`0x37D310`/`0x38A200` re-arm 计数、以及 PBLM funnel 的 **`nelem / nvrange / w27fail`**（v95cg 没有 w27 之前的三站）。判 H1 vs H5。
14. **E4（D0 单变量）**：在同一个 reset 后状态下，只把 D0 从 A8 搬到 AC（或反向）再做 rec-only 8 s → 看 accept/skip_score 是否随端别翻。若两端都 0 → H2 弱。
15. **E5（state8 验证）**：在 s78=5/skip_score=100% 的状态下，用一次不改变候选表的 re-arm（停/起）把 state 清到 0，再录 → accept 仍应=0（证 state 非因）。若 state0 时 accept 变 >0 → state 参与（则 H3 升级）。

### 0.5 不能声称（边界）

16. ○ **不能**把 `22:38:10 的 D0=9822` 说成「#2 的 D0」；○ **不能**说「#1 每拍都恰好 13 个 accept」（只有总量整除）；○ **不能**断言 `accept 的 13 格 = 哪 13 格 / 哪一行 / 哪一 zone`（没采）；○ **不能**说「#1 的 13 个 valid 来自哪一段 preview」（gap 未采）；○ **不能**把 v95cg 的 `w27p=0` 说成「没有 PBLM job」（可能是全死在 w27 之前）；○ **不能**说 `#2 的 u32 也是坏的`（没走到 u32 门）；○ **不能**把 `call=420, commit=0` 解释成「没发命令」——`0x383B40` 只是 **cmd9** 写点（`0x383E00` 的 cmd10 分派不过这里），#1 的 `S+1C/cmd` 未采（○ 见 §3.6）；○ **不能**说「re-arm 把 record 表清了」——record 表只有 `0x37D310`（AF ctx init）与 `0x37C400`（commit fill）两处写者（并行 `offline_record_table` 复核），re-arm 不写 record。

---

## 1. 数据、口径与两个关键语义

### 1.1 文件 & 时间锚点

| 文件 | 内容 | 关键 |
|---|---|---|
| `cg60e_rec_only_h1.json` | #1 `mode=60p_rec`，v95cg h1 | `y1=420`，raw sha `ccf25e0f…`，probe `44e821ab…`，cave `e86e431f…`，cave_ok=true |
| `cg60e_rec_only2_h1.json` | #2 `mode=60p_rec`，v95cg h1 | `y1=421`，raw sha `5cc8c2a3…`，同 probe/cave |
| `cg60e_console_h1.json` / `_h0.json` | cg60e 混合窗的 v95cg h0→h1（h1 读 22:33:02） | **窗口是 22:30→22:33:02（~3 min，含 ~100 s preview）**，不是 rec 那 24.5 s；`delta` 已扣 h0（w27p 3,123） |
| `pdmulti_60p_v6open3.txt` | 22:22:52–22:24:42（110 s） | **全零**：eSM0/state0/s78=6/s98=0/D0=0/B4=0/BF=0（2200/2200） |
| `pdmulti_60p_v6open4.txt` | 22:26:08–22:27:58（110 s） | rec 段 226–785（560 行≈28 s） |
| `pdmulti_60p_cg60e.txt` | 22:31:06–22:32:56（110 s） | rec 段 541–1031（491 行≈24.5 s） |
| `pdmulti_60p_v6open{,2}.txt` | 20:40 / 20:45（110 s） | 历史 main 对照 |

**boot 时刻**：22:36:39 时 uptime=1025 s ⇒ 起机 ≈ **22:19:34**；题面写 22:21（差 <2 min）。下文按题面/窗口时间列出，不依赖绝对 boot。

### 1.2 v95cg 16 站语义（用得到的）

| 站 | file | 判读 |
|---|---|---|
| Y1 | `0x389AF0` | 每 Y1 事件 1 次（x28=S）；`y1_n` |
| e390 | `0x389390` | 主事件入口计数 |
| w27p/g3p/vap/vcp/v6e/nb7c/patb | `0x714AE4/…/0x714C28` | PBLM 7 门；**门 loss 恒等式** `w27p=g3fail+vafail+vcfail+v6fail+patb+nb7c` |
| **SCAN** | `0x3806EC` | 复合站：`record+0xC>0x3c`→skip_score；`u32>1`→skip_u32；都过→accept。`scan_total=三桶和` |
| PICK | `0x380978` | `0x380170` 返回 null/non-null |
| CODE5 / N1A8 | `0x381904` / `0x3811A8` | code5 叶 / W03.bit3=0 支的 null/non-null |
| e390/call/commit/s16 | `0x389390 / 0x389BE0 / 0x383B40 / 0x381160` | call= `0x389BDC bl 0x3830A0` 的返回点；commit= **cmd9 写点** `strb 9,[ctx+0x560]`；s16= `bl 0x37DF60` 的目标计算 |

**未装（○）**：D0、B0、S74、BF、B4、B0、S0、S+12/14、P_ring(S+0xC0)、S+1C、S+98 逐拍、state 逐拍、`record+0xC` 直方图、u32 4 档、`nelem/nvrange/w27fail`。

### 1.3 `skip_score` 的精确语义（纠正题面用词：不是「score 门槛」）

```
0x3806EC  ldrh w2,[x1,#0x14]      ; record+0xC（u16）= fill score；未 fill = 0x00FF
0x3806F0  cmp  w2,#0x3c
0x3806F4  b.hi 0x3807d0           ; ← skip_score 桶
0x380708  ldr  w0,[x0,#0x8a8]     ; block+0x628[cell] u32
0x38070C  cmp  w0,#1
0x380710  b.hi 0x3807d0           ; ← skip_u32 桶
0x380714  ...                     ; ← accept 桶
```
`0x37C400` 的 fill 循环（capstone 复核）：
- `0x37CA04 ldrsh w17,[x3,#0xc0]; 0x37CA08 cmp w17,0x7fff; 0x37CA0C b.ne 0x37C97C` → **s16==0x7FFF 的格整格跳过**，不写 +0xC。
- 写值：`0x37C9D0 cmp w0,#0x3c; 0x37C9D4 csel w0,w0,w7,le`（w7=0x3c）→ **填过的值恒 ≤0x3c**；门是 unsigned `b.hi`（>0x3c），**0x3c 本身过门**。
- `0x37D310`（record init）写 `record+0xC/+0xE = 0x00FF`，`+4/+8 = 0xFF800000`（另一 init 也在 `0x37C41C` 写 `0xFF00FF`）。
⇒ `skip_score` = **该候选中心 s16 无效（0x7FFF）/ 未 fill**；`accept` = **s16 valid 且 u32≤1**。
**候选 record 表的写者/时机（◆ 静态，并行 `offline_record_table` 复核）**：只有 `0x37D310`（AF 上下文初始化，唯一 caller `0x357b80`，**不**是每 Y1/re-arm）与 `0x37C400`（**fill**，唯一 caller `0x37DCD0 ← 0x377c18`，**只在「新 snapshot key commit」时**，`P_cur+0xAC` 相同则 dedup）。fill 先 779×2 条 record 全 reset 成 0x00FF/0xFF800000，再只对 s16≠0x7FFF 的格写 score ⇒ **record 表 = 最近一次 fill 的 s16 快照**；**没有 per-Y1 / re-arm 的 record 清零**。
（来源：`s9_s1m2e_candidate.md` §2.4 / `offline_pd_quality_20261217.md` §3.3 / `offline_record_table_20261217.md` §2–3；本轮 capstone 复核了 `0x3806EC..0x380714` 与 `0x37C9B8..0x37C9E8`。）
**所以题面的「#2 一个都过不了 score 门」应改写成「#2 的 194×421 个候选中心全部 s16 invalid / 未 fill」。**

---

## 2. 全部可观测量的差分表（#1 vs #2）

### 2.1 窗内（v95cg h1 直读，◆）

| 量 | #1（22:36:39–47） | #2（22:38:5x–22:39:12） | Δ / 判读 |
|---|---:|---:|---|
| `y1_n` | 420 | 421 | +1；率同量级（#1 ≈52.5/s） |
| `s78` hist | **0:420** | **5:421** | **main 100% → main 0** |
| `state` hist | **0:420** | **8:421** | **0 → 8**（只有这一档变） |
| `s98` hist | 3:420 | 3:421 | **不变**（都 3） |
| `s98` mode | [3] | [3] | 同上 |
| `sb8` hist | 1:420 | 1:421 | **不变**（B8=1） |
| `s8c` hist | 5:420（桶 6） | 5:421（桶 6） | **不变**（S+8C=5） |
| `s4c` hist | 0:420 | 0:421 | **不变**（0） |
| `sa4` hist | 0:420 | 0:421 | **不变**（A4=0） |
| GATE 7 项 | **全 0** | **全 0** | **不变**（w27p=g3p=vap=vcp=v6e=patb=nb7c=0） |
| `scan_total` | 81,480 | 81,674 | +194（=1×Y1） |
| `skip_score` | 76,020（93.3%） | **81,674（100.0%）** | **+5,654** |
| `skip_u32` | 0 | 0 | 都不为 0 的桶（#2 没走到） |
| **`accept`** | **5,460（6.7%）** | **0** | **唯一的实质差** |
| `pick_nn` | 420 | 0 | 1/Y1 → 0 |
| `pick_null` | 1,260 | 1,684 | 3/Y1 → 4/Y1 |
| `code5` | 1,260 | 1,684 | 同上 |
| `n1a8_nn` | 420 | 0 | 1/Y1 → 0 |
| `n1a8_null` | 1,260 | 1,684 | 3/Y1 → 4/Y1 |
| `mainret_nn/null` | 0/0 | 0/0 | 都没装/没命中 |
| `e390_n` | 480 | 481 | +1 |
| `call_n` | **420** | **0** | 1/Y1 → 0 |
| `commit_n` | **0** | **0** | 两窗都 0（≠「没动作」，见 §3.6） |
| `s16_n` | **420** | **0** | 1/Y1 → 0 |
| `y1/e390` | 0.8750 | 0.8753 | ≈同 |
| `e390 − y1` | 60 | 60 | 同（e390=帧数=60fps×8s；Y1=52.5/s） |
| `call/y1` | 1.000 | 0 | |
| `s16/y1` | 1.000 | 0 | |
| `accept/scan` | 0.0667 | 0 | |
| `skip_score/scan` | 0.933 | 1.000 | |

### 2.2 逐 Y1 归一化（◆ 算术；恰好整除是重要形态）

| 每 Y1 | #1 | #2 |
|---|---:|---:|
| Y1 | 1 | 1 |
| scan 中心 | **194** | **194** |
| skip_score | **181** | **194** |
| accept | **13** | **0** |
| pick 调用 | **4** | **4** |
| pick_nn | **1** | **0** |
| pick_null | **3** | **4** |
| code5 | **3** | **4** |
| s16 | **1** | **0** |
| call | **1** | **0** |
| commit | **0** | **0** |
| e390 | 1.1429 | 1.1425 |

> `#1` 的 13/181/4/1/3/1/1 全部 ×420 整除；`#2` 的 194/4/4 全部 ×421 整除。⇒ 两窗都是「**逐 Y1 同一套固定计数**」的形态：**同 194 个中心、同 4 次 pick**；缺的只是 13 个 valid 中心。**#1 的 13 个 valid 格在 8 s 内是冻结的。**

### 2.3 窗口外/窗间（console 与 pdmulti，◆/○）

| 量 | #1 前 | #1 后 / 22:38:10 | 说明 |
|---|---:|---:|---|
| `D0` | 41,900（AC 端；cg60e 末） | **9,822（=A8）** | #1 期间 `41,900→9,822`（Δ=−32,078，AC→A8）— **#1 的候选 s16 必为负**（◇） |
| `B0` | 42,081（cg60e 末，state8 端点） | **9,822（=D0）** | 22:38:10 `B0=D0=9822` 是 reset 后的 `0x38A290` 写 |
| `B4` | 0（cg60e rec 中）/ 1（停录后） | **1** | reset packet 写 1 |
| `BF` | 17（cg60e rec）/ 18（停录后） | **21** | 18→21（+3）跨 gap；`BF` 是 mod-8 代数 |
| `state` | 8（cg60e rec 末） | **0** | reset 清 0 |
| `s78` | 5 | **6** | reset 写 6 |
| `s98` | 3 | **2** | reset 0→2 |
| `D0/B0/B4/BF` 于 **#1 窗内** | — | — | **未采（○）**；#2 窗内也未采（○） |
| `D0` 于 **#2 期间** | — | — | **未采（○）**；不能把 22:38:10 的 9822 当 #2 的 D0 |

**22:38:10 读数 = `0x38A200` reset packet**（`s98=0→2`、`s78=6`、`state=0`、`B4=1`、`BF++`、`S+B0=cam+B94=D0`）——与 `offline_s98_qualify_20261217.md` §2.1/sb0_clamp_hold 的写集逐项一致（◆ 读数 + 指令）。**22:33–22:36:39 的 preview gap 未采**（○ 最大缺口）。

---

## 3. 机制候选：逐条评估 + 可证伪判据

### 3.1 H1（首选，◇强）：**record 表=最近一次 fill 的 s16 快照；#1 吃旧快照（13 个 filled），#2 前新一次 commit/fill 把它改写为全 invalid**

**主张**
- rec-only 窗（eSM42/SDM18）**不产新的 PD 供给**：两窗 `w27p=0`；而 cg60e 的 console h1（h0 ~22:30→h1 22:33、含 ~100 s preview）`w27p=17,162,477`、g3fail 100%、g3p=39、nb7c=26 —— 门活动主要来自 preview 段；`offline_preview_main_vs30p_20261217.md` 已证「eSM46→T0[46]=10→SDM10 才产 PD；eSM42→T0[42]=18→SDM18 的 f0c/f28=0 不产 PD」。
- **候选 record 表 = 最近一次 commit/fill 的 s16 快照**（§1.3）。#1 的 `13/Y1` 冻结 ⇒ 这 420 拍 record 表没变过（fill/commit 均未发生）。⇒ **#1 吃的是开录前最后一次成功 fill 的旧快照**；#2 的 0 个 valid ⇒ **#2 时最近一次 fill 的快照全是 s16=0x7FFF（或未 fill）**。
- **何时变的**：#1 停录（22:36:47）→ #2（22:38:5x）之间有 ~1.5–2 min（22:38:10 的 console 读也在此间）。解释只需：**这期间 preview 又出过 PBLM 元素并发生了一次「新 snapshot key commit → `0x37C400` fill」**，新 s16 快照全 invalid → 779×2 条 record 全 reset 成 0x00FF → skip_score 100%。**re-arm 本身不写 record 表**（re-arm 只写 s98/s78/state/B4/BF/B0）。
- 同型 reset packet 在 cg60e 停录后（BF 17→18，state0，s78=6，s98=2，B4=1，B0=D0=41900）与 v6open4 停录后（BF 22→23）**直接采到**。⇒ 这是收尾常规动作；#1↔#2 之间几乎肯定发生过（BF 18→21）。
- 三条子机制（`offline_record_table` §0-12 先验排序）：**(a) 同槽被 `0x37C400` 重新 fill 成全 invalid（首选）**；**(b) `[S+0xC0]` 换到另一个从未 fill 的环槽**（16 槽初值 0xFF）；**(c) `0x37D310` 全表 re-init**（唯一 caller 是 AF 上下文初始化，无用户动作，先验低）。

**支持**
- #1/#2 `w27p=0` 相同；`accept 13×Y1` 恒等（冻结表）；#1 的 s78=0 全 420（无 transition，第一拍就 main）。
- v6open run1 是 pdmulti 数据里**唯一**「录前 preview 有 main → 录窗 main>0」的 v6 门开窗（preview 34/1017 → rec 315/321）。
- #1 之后的大 gap 里 `state 0/s78 6/s98 2/B4 1/BF 21/D0 9822`（reset）；#2 的 s98=3/s78=5/state8 是 reset 后重走出来的。
- cg60e 的 preview（G3=150）`g3p=39 / nb7c=26`：**数值巧合**（○）`26÷2=13=accept/Y1` —— 若 26 个 plane0-valid 元素落在 13 格、每格 2 phase，正好给出 #1 的 13 个 filled 格；但 `offline_gate0_recording` 也提醒「26 个 nb7c 未必足以结成 5460 个 filled 格」，故 #1 的旧快照**也可能更早**（如 30p golden 15:22 或更早 G3=100 窗）→ **○**，需查 fill 的 snapshot key / 环槽。
- 若 #1 停录后**立刻再录（不走 preview、无新 commit/fill）** → 表没变，预期仍 `accept=13/Y1`（待验）。

**反证/弱点**
- 无法排除「#2 前那次 preview/commit 在 A8 端产出的 stage-B 就是全 invalid（H2/场景）」，也无法排除「新 PBLM 在 w27 前全灭覆盖了 valid 表（H5）」——这三者都落在「record 表变成全 0xFF」这个同一可观测结果里。**H1 解释「为什么差异一定是 record 表状态」，不唯一解释「表为何变 invalid」。**
- 「26 nb7c → 13 filled 格」的算术巧合是 ○；若旧快照其实来自更早的窗（更早的 G3=100/30p），那「#1 前 preview 有 main」这条也要降级。

**可证伪判据**
- **F1a（关键，反着写）**：在 main 窗结束后「**立刻停→再录（不经过 preview，无新 commit/fill）**」→ 若 record 表未被改，预期**仍 `accept>0`**。若反而 `accept=0/skip_score 100%` ⇒ 不是「新 fill 改写」，而是「停录/换槽/`0x37D310`」等其它清表路径。
- **F1b**：preview 出现 main 后**不重启**直接录 → 预期 `accept>0, main>0`。若仍 0 ⇒「preview main→有效表」不充分。
- **F1c**：`record+0xC` 直方图（下一包装）：#2 窗内全部落 `0xFF00` 桶、`0..60` 桶=0；#1 窗内应有 `13×420` 个 0..60。
- **F1d**：`0x37C400` fill 计数 + `0x37DCD0` commit 计数 + `0x37D310` 计数：
  - #1 窗内 `fill=0`（冻结）；#1 停→#2 之间 `fill≥1`（新 snapshot）→ **(a) 同槽新 fill**；
  - 若 `fill` 计数没变而 `[S+0xC0]` 变了 → **(b) 换槽**；
  - 若 `0x37D310` 计数在 gap 里 +1 → **(c) 全表 re-init**。
- **F1e**：`0x37C400` 里的「s16==0x7FFF 跳过数」在 gap 那次 fill 中应 ≈194×`fill` 数；#2 窗内 `record+0xC` 全 0x00FF。

### 3.2 H2（次选，○）：**D0/焦点位置（AC↔A8）改变实际 PD 有效性**

**主张**：#1 在 AC 端（41,900）→ 对焦处于远端点、场景清楚 → PD valid；#1 把 D0 驱到 A8（9,822，近端点）→ 失焦/场景糊 → stage-B 全 invalid → #2 0。或者：AC 端的 preview 能产 valid，A8 端不能。

**支持**：端别确实与「#1 后 D0=9822」相关；PD 质量依赖离焦（物理上合理）。
**反证（强）**
- **v6open4（22:26）从 D0=41,907（AC）起步，main=0**（且它录前 11 s preview 也在 AC，D0≈41,907）。
- **cg60e** 自 9,994 扫到 41,900（AC）后，stop 后 58 s preview 在 AC 仍 s78=6；再长 gap 也无 main 直到 #1。
- **20:40 v6open run1** 从 D0=26,272（下段；前一 preview 拍 34,192）main 97.5% → D0 才推到 42,081。
⇒「AC 端」非充分、非必要。**D0 的静态路径也不存在**（`0x380560` 无 D0 入参；`0x381D90` 只在候选已定后比较 D0）。
**可证伪判据**
- **F2a**：在**同一 reset 后状态、同一张 s16 表**下，只把 D0 用 MF 挪到 AC（或 A8）再 rec-only 8 s：
  - 若 accept/skip_score 随端别翻 → 支持 H2（但需同时看 s16 是否真变）；
  - 若两端都 0（或都>0）→ H2 弱/否。
- **F2b**：D0 在 #2 期间到底多少？必须逐拍采（pdmulti 加 D0）——现在连 #2 的端别都未知（○）。

### 3.3 H5（○，H1 的子型）：**窗内有一轮新 PBLM，但全部死在 w27 之前 → 覆盖 valid 为 invalid**

**主张**：`w27p=0` 不等于「没跑 PBLM」。v95cg **没有** `nelem/nvrange/w27fail` 站；若 #2 窗内 `nelem>0`、`nvrange/w27fail` 大、`w27p=0`，则一轮失败求值把 plane0→0x7FFF，stage-B 全 invalid → skip_score 100%。
**支持**：#2 的 421 个 Y1 全 state8、0 state0 → 说明窗口开始前/开头已有事件；若 gap 期间或窗内跑了失败 PBLM，可解释「表被换血」。
**反证**：cg60e 的 h1（含 preview）w27p=17M，说明 preview 有大流量；#2 窗的 8 s 内 w27p=0 —— 若 preview 到 #2 之前还开着，应有 w27p>0。**这反过来支持「#2 前 preview 已停/PBLM 停」，而非「跑了但全灭」**（除非全灭于 w27 之前）。
**可证伪判据**
- **F3a**：下一包/同窗加 `nelem`、`nvrange`、`w27fail`（或 v95nx 的 w16 桶）：
  - `nelem=0` → H5 否（窗内无 PBLM ⇒ H1 的无供给）；
  - `nelem>0 ∧ w27p=0` → H5 成立/需看 nvrange 归因（范围门？G3？）。
- **F3b**：若 `w27p` 在 #2 也 >0 而 `g3p` 极小 → 说明 PBLM 在跑但 G3/v6 全灭（与 cg60e 同型）→ 之前「无供给」的图景要改。

### 3.4 H3（◆ 果，不是因）：**state 8**

**机制**：`0x3843B0` 是被 `0x388310`（在 `0x381D90` 出 out 码之后）调用的扫描状态机；`state0 + s78≥2` 起步；`state1/2/4` 输出端点（AC/A8）、`state6→8` 收束保持；`state8` 只在 main + B8∈{1,4} + 位置稳定时退 0。
**证据**
- 时序：#1 全程 state0（s78=0）；cg60e 0→4→8（s78=5）；v6open4 0→2→8（s78=5）；#2 全 8。**state 的变与 s78 变严格同向**。
- 静态：state 不进 `0x380560`/`0x37C400`；只写 `S+B0`（输出目标）。
- #1 的 state0 是 main 的果，不是因（state0+main 的 `0x3844EC` 分支 fail 后保持 0）。
- #2 的 421 个 Y1 全 state8、0 个 state0 → 更可能说「state0→8 在 22:38:10→#2 窗口之间就完成了」；不管何时，它都由 s78=5 触发。
**可证伪判据**
- **F4a**：同一 s78=5、同一 D0/同一表，把 state 清回 0 后再看 accept：应仍=0（state 非因）。若 state0 时 accept>0 → state 参与（要重审）。
- **F4b**：若未来出现「state8 但 s78=0/1 → 能退 0」自然样本：说明 state8 非硬锁（B8∈{1,4} 的理论）；本轮未出现。

### 3.5 H4（◆ 排除）：**B4 / BF 代际、s98 资格、上次 main 残留、S0**

| 候选 | 为什么不解释 #1 vs #2 |
|---|---|
| **B4** | s98 资格 latch；B4==0 直接过。两窗 s98 均 3（100%）；cg60e 里 B4 1→0 后仍 s78=5；v6open4 也是。**无路径到 0x380560**。 |
| **BF** | `0x10+((S+C4+1)&7)` 的 mod-8 代数，只被 `0x388f60`/`P+0x74` 读；#1 后=21 是 reset 写。两窗 BF 未采（○），但没有静态路径到 record+0xC。 |
| **s98=2/3** | 两窗都 3；s98 只决定 w20/w21 是否跑 pathA。 |
| **上次 main 残留 S+12/14 / S0** | #1 已产生 420 main → 若「last-main 就够」，#2 也该 main；实测 0。S0 只改 `0x381D90` 的 zone 起点，不改 validity。（#2 的 S0/S+12/14 未采 ○，但「#1 之后必有」已可反证其充分性。） |
| **G3/v6 阈值** | 两窗 w27p=0（门根本没被走到）；且同配置（S6+G3=150+v6 门开）同 boot。 |
| **u32 门** | #1 skip_u32=0；#2 未到 u32（score 先踢）。不能说 #2 的 u32 也坏。 |
| **score 阈值** | 见 §1.3：fill 过的值恒 ≤0x3c，永远过门；skip_score=未 fill。 |
| **zone 几何/扫描数** | `scan/Y1=194` 两窗完全相同 → 几何/步长没变。 |

### 3.6 一个必须记下的异常：**`call=420` 但 `commit=0`**

- `call` = `0x389BE0`（`0x389BDC bl 0x3830A0` 的**返回点**）；`commit` = `0x383B40` 的 `strb 9,[ctx+0x560]`（**cmd9 写点**）。**call 跨过 0x383B40 不代表 hit 0x383B40。**
- `0x383B1C ldr w0,[x26,#0x1c]; cbnz w0,#0x383B78; cmp w0,#1; b.eq 0x383E00` → 若 `S+1C==1`，走 `0x383E00` 写 **cmd10**（`ctx+0x560=0xA`），**不经过 0x383B40**；若 `S+1C==0` 才写 cmd9。
- 30p golden：`call 313 / commit 264`（84%）；cg60e：`38/38`（100%）；**#1：420/0（0%）**。
- #1 期间 D0 41,900→9,822（题面/console）说明**驱动真的发生了** → 要么 #1 的 `S+1C≠0`（走 cmd10/11；`0x383E00/0x383E70` 都会写 `ctx+0x560` 但 0x383B40 不命中），要么 `commit` 站有盲区。**#1 的 S+1C / cmd 码没采（○）**，这是「行为 vs 计数」唯一不齐的一条，别忽略；下一枪应把 `S+1C`、`ctx+560`（cmd 码）加进站。
- 另一种读法：若 #1 的 420 次 call 全是 `0x3837A0` 主出口早退（30p pg60 的 90.2% 那种），则「D0 移动」就不是这 420 次 call 造成的 → **那就必须重问「D0 41,900→9,822 是谁驱动的」**。两种读法都指向同一必读项：`S+1C`、`ctx+560`、`ctx+57C`、`S+38/3C`、`D0`。

---

## 4. 时间线重建（同一 boot；◆ 为读数，◇ 为推断，○ 为未采）

```
时刻(本地)     事件                      关键读数
──────────────────────────────────────────────────────────────────────────────
~22:19:34      起机                       (22:36:39 uptime=1025s → 反推；题面记 22:21)
22:22:52–24:42 v6open3 空窗 110 s         eSM0 ×2200, state0, s78=6, s98=0, D0=0, B4=0, BF=0
                                          —— 全零；无 AF 活动（110 s，共 86 s gap 到下一窗）
22:26:08–27:58 v6open4（110 s；eSM46 0–225 / eSM42 226–785 / eSM46 786–2199）
   pre 226 行  eSM46                       D0=41,907 (AC), s78=6, s98=2, B4=1, BF=20, state0
   rec 560 行（28 s）                       state 0:18 → 2:15 → 8:527；s78 5:553 / 6:7；
                                          s98 3:543（+2:4/0:13）；D0 41,907→9,995（min 9,987）；
                                          B4 1→0；BF 20→22；call/s16 未测（该轮无 v95cg）
   post                                     BF 23, state0, s78=6, s98=2, B4=1, B0=D0=9,996
── gap 188 s（22:27:58→22:31:06，preview，D0=9,996 附近）──
22:31:06–32:56 cg60e（110 s；eSM46 0–540 / eSM42 541–1031 / eSM46 1032–2199）
   pre 541 行  eSM46（27 s）               D0=9,996 (A8), s78=6, s98=2, B4=1, BF=23, state0
   rec 491 行（24.5 s）                    state 0:17 → 4:14 → 8:460；s78 5:482 / 6:9；
                                          s98 3:476（+0:13/2:2）；D0 9,994→41,900（max 41,913）；
                                          B4 1→0；BF 23→17
   post 1168 行（58 s）                    state0, s78=6, s98=2, B4=1, BF=18, B0=D0=41,900
   cg60e console h1（h0~22:30 → 22:33:02，~3 min，含 ~100 s preview 段）
       y1=1,283  e390=1,476  call=38  commit=38  s16=0  accept=0  pick_null=5,132  code5=5,132
       w27p=17,162,477（delta）  g3fail=17,162,438（100% w27p）  g3p=39  v6e=26  nb7c=26  patb=11
       → 17M 的 w27p 主要在 preview 段；这段的 rec 只有 24.5 s，未单独分窗（○）
── gap 223 s（22:32:56→22:36:39；+窗内 85 s ≈ 题面「preview ~4.5 min」）──
22:36:39–36:47 #1 rec-only（8 s）          Y1=420 (52.5/s), s78=0×420, state0, s98=3,
                                          s8c=5, s4c=0, sa4=0, s8c/b8 同；GATE 全0；
                                          scan 81,480(194/Y1): skip 76,020(181/Y1) / skip_u32 0 /
                                          accept 5,460(13/Y1); pick_nn 420, null 1,260;
                                          code5 1,260; e390 480; s16 420; call 420; commit 0
                                          D0 41,900 → 9,822（AC→A8，Δ=−32,078）
   停录
22:38:10      console 读                   state0, s78=6, s98=2, D0=9,822, B0=9,822,
                                          B4=1, BF=21   ← 0x38A200 reset packet
── gap ~40 s+（22:38:10→22:38:5x，未采 ○；s98 2→3、s78=5、state0→8 大概在此发生）──
22:38:5x–39:12 #2 rec-only（8 s）          Y1=421, s78=5×421, state8, s98=3, s8c=5, s4c=0, sa4=0,
                                          GATE 全0; scan 81,674(194/Y1): skip 81,674(100%) /
                                          skip_u32 0 / accept 0; pick_null 1,684(4/Y1);
                                          code5 1,684; e390 481; s16 0; call 0; commit 0
                                          D0 全程未采 ○（22:38:10 的 9,822 只是窗口前快照）
```

**时间线上的两个易错点**
1. **cg60e console h1 不是 rec 窗的计数**：h0 raw mtime 22:30 → h1 22:33:02；h1 的 `y1=1283`（24.5 s×52.4/s）、`state 4:38/8:1208` 的形态像 rec 段，但 `w27p=17.16M` 只能由 preview 段解释（rec 段无 gate 命中）。**引用 `17.16M / g3fail 100% / v6e=26 / nb7c=26` 时必须说是「含 preview 的累计」**，不能拿它当「rec 24.5 s 的 gate 账」；并行 `offline_gate0_recording_20261217.md` 进一步指出：**所有旧 60p 窗的 w27p 都是含 preview 的混窗**（旧轮从拔电池起从未清零），「w27p/Y1=463」的录制供给含义要勘误。
2. **22:38:10 的 state0/D0=9822 是 #1 之后、#2 之前**；#2 的 421 个 Y1 全 state8、0 个 state0 ⇒ **state0→8（扫掠）发生在 gap 或 #2 窗口开头**。所以不能拿 9822 当作 #2 期间的 D0，也不能说「#2 一开始是 state0 后来变 8」（v95cg 只有总量，看不到时间）。
3. **re-arm 不写 record 表**（`offline_record_table` 复核：record 表只有 `0x37D310` AF-ctx-init 与 `0x37C400` commit-fill 两处写者）。所以「22:38:10 的 s98=2/B4=1/BF=21 的 reset」**不能**直接解释 skip_score 100%；能解释的是 gap 里的**再一次 commit/fill**（新 s16 快照全 invalid）或**换槽**。

---

## 5. 与更早 main 对比 → 有没有统一规律？

### 5.1 60p pdmulti 窗（15 个；下表列 10 行，其余合并）的「录前 preview main / 录窗 main」交叉表（◆ 直读）

| 窗（时间） | 配置/备注 | 录前 eSM46 preview（最后一段） | 录窗 main | 录窗 state | 录窗 D0 |
|---|---|---:|---:|---|---|
| **v6open**（20:40） | **G3=150 + v6 门开** | **34/1017**（state3 33+1；A4=1/B8=0；最后 ~1.6 s；preview 末拍 D0=34,192） | **315/321**（97.5%，按 323 含 2 边界拍） | 0:321 | 26,272→42,081 |
| v6open2（20:45） | 同上（run2） | 0/389 | 0/350 | 0:17→2:15→6:14→8:304 | 42,081→10,181→41,898 |
| v6open4（22:26） | 同上（reboot 后） | 0/226 | 0/560 | 0:18→2:15→8:527 | 41,907→9,995 |
| cg60e（22:31） | 同上 | 0/541 | 0/491 | 0:17→4:14→8:460 | 9,994→41,900 |
| **#1（22:36）** | 同上 | **未采（○）** | **420/420** | 0:420 | 41,900→9,822 |
| **#2（22:38）** | 同上 | **未采（○）** | **0/421** | 8:421 | 未采（○） |
| obs5 录（17:24） | G3=100 栈 | **86/458**（半按 B8=0/A4=1） | 0/311 | 0:311 | 35,383 平 |
| sfields4（17:04） | G3=100 栈，录+半按 | **13/106** | 0/470 | 混 1..8 | 25,651→26,304 |
| g3_150（19:38） | 无 v6 门 | 0/50 | 0/400 | 0:17→4:14→8:369 | 10,552→41,906 |
| af_single / af_wide / sfields3 / sfields / sfields2（其余：u32relax 无 eSM42 录段；incr 旧格式无 s78） | 各异（半按/空窗等） | 0（af_wide 1/254） | 0 | 多为 0 | — |

**读法**
- **录窗 main>0 只在 v6 门开 + 录前 preview 出过 main 的 v6open run1。** 其余 14 窗 no preview-main（或 preview-main 属另栈且录窗 code2 主导）→ 录窗 main=0。
- **preview main 不是充分条件**：obs5/sfields4 有 preview main 而录窗 0 —— 但它们是**另一栈**（G3=100、`code2` 主导、半按 B8=0），与 v6 门开/G3=150 窗不能直接混；更准确地说「**在 v6 门开窗内**，preview main 是录窗 main 的唯一见过的前兆」。
- `#1/#2` 的 preview 没采 ⇒ 「#1 前 preview 有 main」是 **◇ 推断**（且解释了 420/420 无 transition 就 main、13 个 valid 格冻结）。**下一枪必须用 pdmulti 覆盖 gap 来确证**。

### 5.2 旧假设逐条判死（针对 #1 main 的条件）

| 候选条件 | 判定 | 依据 |
|---|---|---|
| 「#1 之前 preview 了 4.5 min」 | **不充分** | cg60e 录前 ≈4.5 min preview（188 s gap + 85 s 窗内）→ main 0；v6open4 录前也有 86 s gap+11 s → 0 |
| 「#1 前 D0 在 AC 端」 | **不充分、非必要** | v6open4 自 41,907 起步 0；cg60e 到 41,900 仍 0；20:40 main 自 26,272（下段）起步 |
| 「#1 前 state=0」 | **不充分** | 所有窗起始 state0；cg60e/v6open4 也都是 0 起步后扫到 8。state 只是 s78 的果 |
| 「上次 main 的残留（S0/last main）」 | **不充分** | #2 紧跟 #1（有 420 次 main）仍 0 |
| 「录过就 0」 | **否** | #1 紧接 cg60e 录后仍 main |
| 「preview main → 录 main」 | **◇ 唯一不反例**（限 v6 门开窗）；不充分于其它栈 | v6open run1：pre 34 → rec 315/321；obs5/sfields4 另栈反例 |
| 「有效 s16 表存量（最近一次 fill 的快照）」 | **◇ 主因**（与上同义的可观测本体） | accept=13×Y1 冻结；w27p=0 两窗；#1 停后 preview 再 commit/fill → 全 invalid |

### 5.3 端别（D0 方向）与 s16 符号

- T≈D0（`offline_s74_scale`/`offline_s16_magnitude` 已证）⇒ `S74 = T + K·s16/65536`，方向由 **s16 符号**定。
- **v6open run1**：选中候选 429，`s16=+440` → Δ=+2,288 → 一路推到 **AC（42,081）**。
- **#1**：D0 从 41,900 被推到 9,822 ⇒ 选中候选 **s16<0**（Δ<0）→ 一路推到 **A8**。
- ⇒ 「同一个冻结候选机制，**不同 s16 符号 → 不同端别**」◇。0x381D90 选到哪一格没采（○）。
- 顺带：state8 的端点输出不总等于起点对面（v6open2 起点 AC → 先扫到 10,181 再回 41,903；v6open4 起点 AC → 8 在 9,995；cg60e 起点 A8 → 8 在 41,900）→ **state8 端别不是单一规则**；#2 的 D0 端别不能由「起点 9822」外推（○）。

---

## 6. 下一枪：最小实验设计与判据

> 原则（按 AGENTS 五道门）：一次只改一个变量；先建观测再动手；**不要先改 0x3c/u32 LUT/G3/v6/阈值/state 机**（本轮已证这些不是 #1→#2 的差分）。**最小第一枪仍是「读」，不是「改」。**

### E1（先做，0 改）——复现 #1 的「preview → rec」配方

- **做法**：同配置（S6+G3=150+v6 门开，同 boot）；让相机 preview 足够久（目标：preview 的 s78 出现 main，并停在 s98=3/state0）；不碰任何菜单；立刻 rec-only 8 s → v95cg h1。
- **必须同时记**：preview 最后 30 s 的 s78/s98/state（可用 pdmulti）；rec 前 D0/B0/B4/BF（console 一次）；若可用，做 `pdmulti` 连续覆盖 preview→rec。
- **判据**：
  - 支持「preview 残留」：`accept>0 ∧ pick_nn>0 ∧ s78∈{0,1}`；`skip_score` 下降、`s16/call>0`。
  - 若 `accept=0 ∧ skip_score=100%` → **「4.5 min preview」本身不充分**；#1 是一次性/或依赖未测条件（转 E2/E3）。
  - 若 **preview 没有 main** 但 rec 有 main → 「preview main」这条前置不成立，要转 E4（D0）或 H5。

### E2（必做，补最大缺口）—— `pdmulti` 连续采 preview→#1→停→#2

- **做法**：用现有 `pdmulti`（50 ms，字段：state/s78/s98/D0/B0/S74/B4/BF/A4/s8c/s4c/s8c）+ 加 `S+1C`/`ctx+560`；从 preview 一直采到 `#1` 录完、停、到 `#2` 录完（≥5 min）。**不要只录 8 s 窗**（现在 gap 是黑箱）。
- **要回答**：
  1. #1 前 preview 的 s78 是否 main？何时开始？D0 在哪？（**是否是 preview D0 从 41,900 被拉到别处**）
  2. #1 结束后 state 0/s78=6/s98=2/B4=1/BF=21 的精确拍点；BF 是否只在停/起时 +1；是否还有别的 re-arm。
  3. state 0→8 的精确时刻（gap 里还是 #2 开头）；D0 在 #2 期间到底走没走（`call` 是否 0 一致）。
  4. #2 前是否有 preview（s98 2→3 何时；s78 何时→5）；#2 开始前 `B4/BF` 值。
- **判据**：若看到「#1 前 preview main、D0 在 AC；之后 reset、D0（或端别）变、state→8、s78=5」→ H1+H2 的取舍看 D0 何时变；若看到 gap 里 preview 曾出现 main 然后又被 reset 清掉 → H1 强。

### E3（下一包探针加站）——把「表/供给」的中间量钉死

cave 872 B 已满（v95cg 16 站）→ 下一包可**删掉用不上的站**（如 g3p/vap/vcp/v6e/patb/nb7c 的 7 门在 rec-only 全 0，可精简）换这些：

| 新站 | 位置 | 预期（H1） |
|---|---|---|
| `record+0xC` 直方图 | `0x3806EC` 读到的 u16（桶：0..60 各 / 0xFF00） | #1: 13×Y1 个 ≤60；#2: 全 0xFF00 |
| s16==0x7FFF 的格计数（invalid 支） | `0x37A7D4/0x37A7EC` 或 `0x37CA08` | #2: ≈194×Y1；#1: 181×Y1 |
| `0x37C400` fill 入口 / `s16==0x7FFF` skip 数 | `0x37C400`/`0x37CA0C` | 同上 |
| `0x37D310`（record init）计数 | `0x357B80` 后 | #1 后每 reset 一次；#2 窗内 0 |
| `0x38A200`（re-arm）/ `0x387C70` 计数 | `0x38A274`/`0x387CB8` | 每次起/停各 +1 |
| **PBLM funnel：`nelem` / `nvrange` / `w27fail`** | `0x714A70` 等（v95pb 同站） | 判 H1（nelem=0）vs H5（nelem>0,w27p=0） |
| `S+1C`、`ctx+560`、`ctx+57C`、`ctx+C` | 同窗 | 解 `call=420/commit=0` 的 cmd9 vs cmd10 |
| `S+0xC0`（P_ring）、`S+0`、`S+12/S+14`、`P+0x74`、`S+A4` | 同窗 | 判槽/起点/last-main |

### E4（单变量）——D0/端别

- 在**同一 reset 后状态**（或同一 preview 刚结束）下，用 MF/手动把 D0 挪到另一端（AC↔A8），其余不动 → rec-only 8 s → 看 `accept/skip_score/main`。
- 判据：两端结果不同 → H2 有戏（同时须看 s16 是否变——若 s16 不变而 accept 变 → D0 有别的通路，要重审静态）；两端都 0 → H2 弱。
- 注意：**不要用改代码把 D0 写死**；用 MF/镜位操作即可（只读观测，不改固件）。

### E5（单变量）——state8 是否放大器

- 在 s78=5/skip_score=100% 的情况下，用一次**不改候选表**的 re-arm（停/起、AF 事件）把 state 清到 0，再录 → 预期 `accept` 仍 0。
- 判据：state0 时 accept 仍 0 → 证 state 非因；若 state0 时 accept>0 → state 参与（H3 升级，需重审）。

### 6.1 「下一枪最小读数清单」（每窗都采）

- **v95cg 必读**：`y1, e390, w27p…nb7c, scan_total, skip_score, skip_u32, accept, pick_nn, pick_null, code5, n1a8_nn, n1a8_null, s16, call, commit, s78 hist, state hist, s98 hist, s8c/sb8/s4c/sa4`。
- **必加（现缺）**：`D0, B0, S74, BF, B4, S0, S+12/14, P_ring, S+1C, ctx+560/57C, A4 值(非仅 hist)`；`nelem/nvrange/w27fail`；`record+0xC` hist；`0x37D310/0x38A200` 计数。
- **时序**：用 50 ms `pdmulti` 覆盖 **preview→rec→停→再 preview→再 rec** 全段（≥5 min），不要只留 rec 窗。
- **每窗写明**：preview 时长、D0 起点/终点、BF/B4 起终、state 转变时刻、cmd 码分布。

### 6.2 一页判据速查

| 观测 | 结论 |
|---|---|
| #1 型（accept>0, 13/Y1, s78=0 全窗, state0, GATE 0）复现 | preview 残留表存在；H1 支持 |
| rec 前 preview main（s78≤1）+ rec accept>0 | 「preview main → rec main」成立（v6 门开窗内） |
| rec 前 preview 无 main + rec main>0 | 「preview main 前兆」否；转 H2/H5 |
| #2 型（skip_score 100%, accept 0） | s16 全 invalid/未 fill；**不是 score 阈值、不是 u32** |
| `nelem=0`（#2） | 无供给（H1 的「没有新 PBLM」部分） |
| `nelem>0 ∧ w27p=0`（#2） | H5：新 PBLM 全死在 w27 之前 |
| `D0` 两端都 0 | H2 弱 |
| state0 时 accept 仍 0（s78=5） | state 非因（确认） |

---

## 7. 读过的文件 / 关键依据（便于回溯）

- 本次直读：`cg60e_rec_only_h1.json`、`cg60e_rec_only2_h1.json`、`cg60e_console_h1.json`、`cg60e_console_h0.json`、`pdmulti_60p_{v6open,v6open2,v6open3,v6open4,cg60e}.txt`（并脚本复核 15 个 60p pdmulti 窗的 preview/rec main 交叉表）。
- 语义/静态：`offline_pd_quality_20261217.md`（§3.3 中心门、0x380560/0x380FB0）；`s9_s1m2e_candidate.md` §2.4（record+0xC fill 语义、0xFF00 未 fill、0x7FFF skip）；`offline_s16_magnitude_20261217.md`（s16 公式、T≈D0、s16=440）；`offline_s74_scale_20261217.md`（S74 公式/端别）；`offline_af_state_endpoint_20261217.md`（state 0..8 表、state8 自锁）；`offline_state_phase_s98_20261217.md`（s98/资格/re-arm）；`offline_v6open_analysis_20261217.md`（run1/run2、D0 非因）；`offline_s78_code2_reconcile_20261217.md`（skip_score 定义、0x37C400/0x37D310）；`sb0_clamp_hold.md`（0x38A200 reset packet、0x383B30/B40）；`offline_preview_main_vs30p_20261217.md`（eSM46→SDM10 才产 PD）。
- 并行子报告（22:57 落盘，独立复核，结论与本报告一致/互补）：`offline_record_table_20261217.md`（候选 record vs out record 两套、0x37D310/0x37C400 写者与时机、三子机制 (a)/(b)/(c)、26 nb7c→13 filled 的 ○ 巧合）；`offline_gate0_recording_20261217.md`（GATE=0 的机制：eSM42→SDM18 f0c=0 不产 PD；旧窗 w27p 是 preview 混窗；「w27p/Y1 463」勘误）。
- 探针：`work/s9port/probe/v95cg/{README_v95cg.md,NOTES.md}`、`build_v95cg.json`（16 站 hooks）、`disasm_v95cg.txt`。
- 代码复核（capstone，V2.7 app `75a4946f2b762f0b`）：`0x380560` 入口、`0x3806EC–0x380714`（SCAN 门）、`0x37C9B0–0x37CA10`（fill/clamp）、`0x37D310–0x37D4B8`（record init）、`0x383B1C–0x383B44` 与 `0x383E00–0x383E20`（cmd9 vs cmd10）。

**边界声明**：本报告未连相机、未改任何阈值/固件/文件（除本文件）；所有「候选机制」为 ◇/○，不是已证因果；下一枪前请按 §6 先建观测（E1/E2/E3），不要先改 0x3c / u32 LUT / G3 / v6 / state 机 / D0。
