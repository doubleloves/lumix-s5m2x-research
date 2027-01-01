# 2026-12-17 离线并行分析 · 综合结论（7 个离线子报告）

> 输入：offline_{reconcile,e_path,esm_rows,pd_quality,block1_dup,lens_chain,usb_storm}_20261217.md
> 证据级：◆ 直读/算术｜◇ 推断｜○ 待证

## 0. 一句话

**60p 录制「无 main」的头号原因找到了：`g3thr_100`（G3 阈值 150→100）把低档（u32=2）元素放进候选池 → 后续门（u32≤1、0x380FB0 LUT）全拒 → accept=0 → 无候选 → s78=2/5/6。**
它是「今天配置 S6+G3」与「postgate 有 main 100% 的 S6」之间**唯一的配置差**。
**下一步：单变量撤 g3thr_100（G3 回 150）→ 录 60p → 看 s78 是否出 main。**

## 1. 证据链（◆ 读数，跨轮）

| 轮 | 配置 | D58 | out80/main | accept/pick |
|---|---|---|---|---|
| postgate 12-15 21:18 | S6（**无** g3thr_100）| **4**（覆盖全）| **960/960=100%** | — |
| postgate 3 min 后（移 AF 区）| 同上 | 4 | 36.5% | — |
| afzone 12-16 12:12 | S6 | 2 | 35.4% | — |
| cg 12-17 12:57（干净录窗）| S6+**G3** | — | **1046/1046 code2** | **accept=0, pick_nn=0, skip_u32 18.1%** |
| cg 同轮 h0（装完窗）| S6+G3 | — | **109/133=82%** | accept=3241, pick_nn=209 |
| fp 12-17 11:11 | S6+G3 | — | 1178/1178 code5 | — |
| 今天 obs5 录像 | S6+G3 | 2 | **307/312 code2** | — |
| 今天 sfields3 录制 | S6+G3 | 2 | 404/404 code6 | — |
| 今天 30p golden | C30（stock G3=150）| — | **main 61.6%** | **accept 13.8%, pick_nn 839** |
| 今天 obs5 预览 | S6+G3（eSM46）| — | main 4.6%（active 34.3%）| — |

- **「旧 main 30」= drv A 窗**（装 B 批前），录窗其实 code2 1046/1046；不是「录制能出 main」的证据。
- **探针不是因**：cg 同轮 h0 82% main ↔ 录窗 0（同配置/同探针，只换窗口）；fp h0 96.6% → 录窗 0。

## 2. 机制（pd-quality）

- sb（60p 窗）valid 7.68%、invalid 92.3%、w11==0 83.9% —— **是 60p SDM10 窗的数，不是 30p golden**。
- valid 20179 里 **99.70% 是 u32=2（tier2，w6≤0x9F=159）**：u32 三档 [27,34,20118]。
- `0x380560` 中心门要求 **u32≤1**（否则 skip_u32，cg 18.1% vs 30p 0.53%）+ `s16≤0x3C`；
  `0x380560` 5×3 popcount 阈值 4（score>4 才过）。
- `0x380800`… `0x380FB0`：u32 LUT {4,2,1,0} 求和；area=15 → code0≥30、code1≥8；tier2 每格只 1 分，
  全图均值只有 0.077 分/格 → 典型 5×3 窗 1.16 分 ≪8 → **code4**（低分）。
- **G3=100 放进了 w6 100–159 的元素 = tier2**；G3=150 把这些挡在门外 → 30p golden（stock150）accept 13.8%→main 61.6%。
- ⇒ **阈值错位**（G3 100 vs u32 159/199 门）：不是「SDM10 PD 质量差」，而是 **G3 100 放错人**。

## 3. 其它已厘清 / 纠正

- **eSM 占比 0.4% vs 7.6–10% 都对**：0.4% 是 `cam+0x17E4` C 槽 50ms 采样（录 ≥99.7%=42）；7.6–10% 是 **f_entry 请求流**（请求级，非帧级）。不同源。
- **eSM 行表**：eSM46=row109/110(f4=14 MP4)，eSM42=row66/67(13 MOV)+94/95(12 平台)，30p=row68/69(34)。
  行身份 `0x83EA80` = (eSM,f4,fps,flags,param) 24B 整匹配；只改 eSM 不改 f4/param 不匹配。
- **E 路线（T0[42]→10 等）**：最小触发集 = 「eSM42 的 resolved SDM ≠ stock SDM18 就 ≈1s 报错/fatal」；
  **T1 class 不是分水岭**（0x97C220 把 T1[42] 和 T1[46] 都映射为 class 0x1B）；
  **app 内找不到显式比较器**（0x83EA80/fill desc T1 都不读）→ 报错由下游配置消费/事件 monitor 触发（○）。
  0x37C 只是错误码，出 UI 的是 0x3033。**E 路线静态判阴性，不建议重投**。
- **lens 链是通的**：cmd9 消费 111/111（c9）；**旧「cmd9 没被 0x364350 消费」= A/B 批窗口假象**
  （29 CALL 全在 B 批装前）。
  今天**预览半按 main 确实驱动了镜头**：S+38 变 80 次、S+B0 35 值、S+D0 78 值、行程 32206≈99.8% 焦程；
  S+38 = D0 + 0.8·(B0−D0)（W34=80）反解合法。
- **s78=2「重复候选」是结构性的**：0x37F420 argmin → 第二轮同候选 → code2（不是「旧 PD」）：
  「没新 PD」会得到 5/6（候选表空），`s78=2` 反而说明候选表/窗分是活的，只是被评分类门拒。
- **block1 布局**：bit b = plane2[180·row+col+2+45·b]≠0（234/234 相符）；16:04 快照 block1 351/779 非零、
  462/3116 bit；s16[21]=−1109（其余 0x7FFF）；head=recval=2 → |s16| 门限 50·3=150，这一格过不了 main 门。
  （16:04 raw 是截断读：block 96B、s16 40/779、4phase 256/3420。）

## 4. 下一步（一次性单变量实验）

**V1：撤 g3thr_100（写回 0x4_1CDB1460/14F4 旧值 0x39714001/0x39715822，即 G3 150）→ 录 60p → 读 s78/state/s98**
- 预期：`accept>0 → pick_nn>0 → s78 ∈ {0,1}（main）`；skip_u32 从 18% 掉回 ~0.5%。
- 若 main 回来：看 `S+D0/S+38` 是否变（镜头动作）、main 率多少、state/s98。
- 若仍 0：转 **V2 = 恢复 AF 区 D58=4 / 覆盖**（postgate 的条件）；或 V3 一次装齐→电源周期→单次录。
- 若 main 回来但弱：再考虑 G3 中间值 / u32 门限研究。

**注意**：g3thr 是全局阈值（30p/静照也吃）；30p golden 是 stock 150，所以撤回去对 30p 也更对。

## 5. 文件

- `offline_reconcile_20261217.md`（对账 / 4 regime）
- `offline_pd_quality_20261217.md`（G3/u32 阈值错位）
- `offline_e_path_20261217.md`（E 路线报错机制）
- `offline_esm_rows_20261217.md`（eSM 行表）
- `offline_block1_dup_20261217.md`（block1 / s78=2）
- `offline_lens_chain_20261217.md`（main→lens）
- `offline_usb_storm_20261217.md`（USB storm，待）

---

## 6. 红队复核修正（2026-12-17 18:44，offline_redteam_20261217.md）

红队（独立复核 7 份报告）判定：**数值多数 ✓，但「g3thr_100 是根因」的因果叙事没站住**。要点：

- **✗「g3thr_100 是唯一配置差 → 撤它 main 就回来」**：无 G3 的 S6 轮里既有 main=0（nx/eep_v6/hc），也有 main>0（afzone 35.4%、mx 2.3%、pd4 76.9%*、postgate 100%、v6gate 95%*）。
  无 G3 既非 main 充分条件，也非 main=0 的充分解释。G3=100 自己也出过 757 条全 code1 弱 main。
- **✗「30p golden 是 G3=150 的 60p 正对照」**：30p 是 eSM34→SDM1（h1v1 原生）+ 无 SDM18/NOP + fps 不同 → 复合变量。
- **✗「s78=2 = 候选表还活着（非旧 PD）」**：cg 干净窗 accept=0、pick_nn=0、pick_null=5281 却 s78=2 1046；capstone 复看
  `0x380bdc cbz x27,...` / `0x380d08 cbz x27,...` → **null-pick 也能走评分→found→判重→code2**（x20/argmin 同为 0 或 retry 顶 found）。
  ⇒ s78=2 不能当 alive 证据，需同拍 pick_nn/pick_null/retry/候选表 count。
- **△「cg h0 82% = 同条件只换窗口」**：h0 是安装/触发窗（含 accept=3241/pick_nn=209/retry 残留）；h0→h1 之间还有电源周期/姿势变化。
  只能证明「同探针/同 patch 栈下 main 不是被探针绝对禁止」。
- **△「postgate 覆盖全」**：P+0x3188 只读了首 4B=0x01010101；b_cov_n=942/960；不是整张 779 格。
- **✓** 其余核心数值（cg delta、fp、sb 窗口 7.68% 是 60p 录窗、obs5 分布、block1 stats、eSM 7.6–10% 算术、lens 51/86 等）。

### 红队重排的下一步（详见 offline_redteam_20261217.md §7）
- **P0（0 变量）**：配置/同窗证据审计（G3 读回日志、D58/覆盖是否真的对；今天 16:03–17:24 full stack 无 G3 readback）。
- **P1（一枪）**：当前 S6+G3 内 **G3 100→150 单变量**（**证伪型**）：main 回 → G3 因果强；不回 → G3 不是主因。
- **P2**：复现 postgate 阳性条件（G3=150 + D58=4/覆盖）→ 再叠 G3 100（最强因果，成本最高）。
- **P3**：固定 G3，比 D58/覆盖条件。
- **P4**：「一次装齐→电源周期→单次录（无预览无 h0）」vs 今天的分步热装/预览（相位/历史）。
- **P5**：同拍完整 block/pick/accept 读数；30p sb 基线；60p preview v95cg；行为验收（CALL/commit/D0/B0/镜头）。

### 红队对 V1 判据的修正
- 删掉「skip_u32 从 18% 掉回 ~0.5%」（0.5% 是 30p 数，60p G3=150 没测过）；「patb 35%→~0」只作定性。
- 不要用 ≥30% 硬门槛；先看 accept/pick 是否重开；必须同拍 out80/accept/pick。
- 不要盲改阈值/状态字段去凑 D58=4（D58 是 mode+lens 运行态，目前无可复现操作定义）；「恢复覆盖」不是已证修复。

---

## 7. 两份补充报告（2026-12-17 18:54 / 18:59）

### 7.1 `offline_g3_150_limit_20261217.md` — G3=150 下卡在哪（v95nx 4 窗，pair 修正口径）

| 轮 | G3fail %w27p | g3p %w27p | v6fail %g3p | patb %g3p | nb7c %g3p | valid | u32≤1 | main |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| nx | 85.28 | 14.72 | 95.17 | 0.44 | 0.08 | 10 | 40.0% | 0/1545 |
| eep_v6 | 92.66 | 7.34 | 94.13 | 0.04 | 1.63 | 141 | 61.7% | 0/994 |
| hc | 95.47 | 4.53 | 88.24 | 0.04 | 5.35 | 727 | 82.3% | 0/1829 |
| v6gate_skip | 89.59 | 10.41 | 91.62 | 0.27 | 4.92 | 733 | 76.8% | 1093/1151（全 code1）|

- G3=150 **先卡 G3 本身**（85–95% w27p）；**之后最大剩余损失 = v6 终门**（88–95% g3p）；v6e→nb7c 通过率仅 0.086–5.71%（G3=100 的 g3thr 42.2%、cg 53.1%、30p golden 74.9%）。
- **回 150 = 质量回来、数量塌掉**：valid 10/141/727/733（vs g3thr 31,842、sb 20,179）；但 valid 的 u32≤1 占 40–82%（G3=100 只有 1.9%/0.3%）→ u32 墙基本消失。
- stock-150 的 skip_score/skip_u32/accept/pick_nn **全 ○ 未采**（v95nx 无这些站）。
- afzone 35.4% 用 v95drop → 无 gate shares/valid，不能比「卡在哪门」；D58=2 不充分（今天 G3=100+D58=2=0）。
- 回 150 的预期：valid 10²–10³；主导门 v6 终门（88–95% g3p）；**同 AF 区/同姿势最可能 0**（nx/eep/hc）；若 AF 区/覆盖命中 → 2–35%（mx 2.3%、afzone 35.4%）；postgate 100% 水位需 D58=4+覆盖全。
- 建议：先同 AF 区/同姿势 v95cg 单变量 G3 100→150（看 g3fail≈90%、skip_u32≲2%、accept/pick/main）；若 accept>0 但 main=0 → 恢复 u152 AF 区/覆盖；**不叠 v6gate NOP、不试 120/130/140、不写 EEP、不把 30p golden 当 60p-150 对照**。

### 7.2 `offline_s78_code2_reconcile_20261217.md` — s78=2 是 null-pick→code2（红队对）

- 静态路成立：`0x380978` 后 x27=0 → `0x380BDC cbz x27` → `0x380DD0` 用 **arg6 默认记录**照常 5×3 评分
  → `score>4` 或 retry `x26[0]=1 ∧ x26[2]<W5C8A=3` 使 `found=1` → `0x380D08 cbz x27` **跳过 |s16| 门** →
  `0x380D38 bl 0x37F420` → `0x380D44 cmp x20,x0` 相等 → `0x380E50` → **`0x380E5C str w0(=2)`**。
  前置门：`state∉{1,2,3,4}` 且 `W02[0]≥0`（cg state=0 过门）。
- **cg 不可能“有真候选”**：accept（0x3806EC 两滤后进入 0x380714 的唯一候选插入路）＝0 ⇒ 候选表 count=0 ⇒ `0x37F4E0` 返回 x20=0 ⇒ pick_null。
  `code5=1095` 是 found=0 的 null 返回；**found=1 的 null 返回 = 5281−1095 = 4186（79.3%）→ 预计 `0x380E5C` 命中 4186**。
  `s78=2=1046=y1_n` 是每-Y1 聚合；4186≈4×1046（每 Y1 多 face/zone 调 `0x380FB0`）——`code5>Y1` 不是矛盾。
- sb 只能做旁证（◇）：valid 7.68%、u32 tier2 99.70%、w11 均值 0.3006 → 与 cg skip_u32 18.11%/accept=0 同向。
- 口径修正：`record+0xC` 是 0..60 fill **score**（不是 s16 残差）；`skip_score` 不是 5×3 popcount 门（后者在 `0x380CE0/CE4`，thr=4）；`mainret/found/b3/...` 的 0 是**未装站**；`scan_total` 是三项和；h0 的 pick/n1a8 差 12 是“non-null pick 经 code2 返回 NULL”的例证。**不再说「候选表活着」，也不再说「没有新 PD→5/6」。**
- 一枪定案：在 `0x380E50/0x380E5C` 记 `c2_total` 并按 x27==0 拆；`0x380D38` 采候选表 count；`0x380CE4/0x380E00` 记 null score pass/fail；同拍读 retry 4×3B @PA `0x4_15C88FD8`。预期 `c2_x27_null=4186`、`c2_x27_nonnull=0`、cand_count 全 0、`found1_null_total=4186`、`code5=1095`。

---

## 8. 2026-12-17 19:00–19:30 补充（三份）

### 8.1 `offline_afzone_main_causes_20261217.md`
- **afzone 是 60p**（不是 30p 混录）；「多模式混录」= **4 个 AF 区模式（单点/单点+/区域/广域）各约 10 s 的累计窗**。
- **D58=2 只是末拍**（窗内会 2/4 变）→ 「D58=2→35.4%」不是干净单变量。
- main 1274 > 3630/4≈908 → **至少 2 个 AF 区段出 main**（最可能 单点、广域 各 ~70%，单点+/区域 0）。
- afzone 与 nx/eep/hc 字段集互斥（v95drop vs v95nx）→ 无已证单字段判别式；最可能乘数 = AF 区/搜索框/覆盖。
- postgate 100% = S6+G3=150+D58=4；**P5→P6=90.2% 主出口、commit 9.8% → 100% main ≠ 合焦**。g3thr100 757 「死 main」（全 code1、s98=5→w21=0）。
- 上机：S6 + **stock G3=150** + 单 AF 区单臂（单点→广域），每臂记录 D58/D45/S70/S74/B0/D0/S98/state/out80/CALL；**不要 4 区混窗**；判 `out80 main>0 ∧ code0>0 ∧ CALL>0`；若全 code1+s98=5+B0≈D0 → 伪 main。

### 8.2 `offline_state_phase_s98_20261217.md`
- `s98`（S+0x98）单写者 FSM `0x389010`；`0x389390` 每 tick 查 `T[98]`（file 0x1148AE8，9×8 B）取 `(w27,w20,w21)`：
  0/1=(1,0,0) 复位；**2=(0,0,0) 等待资格（主路未放行）**；3/4=(0,1,1) 运行；5=(0,1,0) 锁定；6/7/8=(0,0,0)。
- **2→3**：入口 s98≤2 → `0x389010` → `0x3891ac bl 0x388f60(P_obj,S)` 返回 0 才写 3；条件 `P_obj!=0` 且 [`B4==0` 或 `B4!=0 ∧ A4∈{0,2..9} ∧ (cam+D64==0 ∧ 0x83c110(cam+0x1778)!=0 ∨ S+BF==P_obj+0x74)`]。**s98=2 时 B4=1 自锁**。
- 今天两 regime：ST 都 0、都没调 0x3843b0。**sfields3（s98=2）** 在 `0x389864 cbnz w20` 跳过 pathA → s78 停 6；**obs5 录（s98=3）** pathA 跑出 out80=2 → s78=2，随后 `0x387d80`（ST==0 ∧ B8∈{1,4} ∧ S+78==2）每拍把 ST 清 0。
- **s98=3 不救 main**：obs5 录 s98=3 仍 s78=2、ST=0、main=0。
- 30p golden 能走 3→4/5（S+4C≥8C、S+10 hold）；60p obs5 录 main=0、S+4C=0 → 3→5 不可能。
- P4 相位：**所有 s98=3 录窗之前都有 eSM46/6F0=2 的「热」段**；唯一 s98=2 的 sfields3 录前是 eSM0/6F0=1/s98=0。半按不是必要条件（sfields/incr 无半按也 3）。

### 8.3 `offline_v6gate_u1_20261217.md`
- 静态：NOP 后 `0x714B70→74→78→7C` 是直线，`nbb8` 无其它门 → **若 NOP 生效 nb7c = v6e = 49,815（100%）、v6fail=0**；实测 nb7c=2,537（**5.09%**），缺口 47,278（94.9%）。
- 回读：`0x714B78=1f2003d5` 5 个时点在；hook 在（含录后/电源周期后）；无回写覆盖；I-cache 同 line 论证排除。
- **U1 结论：未决（计数否定 · 机制 ○）** → 「未生效/至少未大面积生效」，不能写「v6 已拆/旁路」（main 1093/1151 不能归因 NOP）。
- 5.09% 正是 stock-150 的 nb7c/v6e 量级（0.09/1.70/5.71/5.09%）→ 与「cmp 仍在起作用」一致。A→B 混窗解释定量勉强（需窗 g3p≥57.8%）。
- 下一步：**T1 复用 v95cg（batch A 同时有 v6e+nb7c）+ 叠 v6gate_skip → nb7c/v6e≥0.90 判生效**；≤0.10 判未生效。另 `v95nx/stage_v95nx.json` 是 23:30:46 g3thr 轮（非 U1 轮）— 引用坑。

---

## 9. 2026-12-17 19:30–19:45 回的三份（补记）

### 9.1 `offline_u32_relax_whatif_20261217.md`
- 墙：cg 窗 `scan 463,774 = skip_score 379,796 (81.89%) + skip_u32 83,978 (18.11%) + accept 0`；sb valid 20,179（u32=2 占 99.70%）、u32≤1 仅 61 格。
- **P1 放宽 u32 中心门**：`0x4_1CDB670C` `1f040071`→`1f080071`（`cmp w0,#1`→`#2`）→ accept 0→**83,978**；sb 模型估计 ~**14 个 code1**（弱 main）/cg 窗；**code0≈0**（tier2 满窗 15 分 <30）。
- **P2 LUT tier2 1→2**：`0x4_1CDB4F94` `0100→0200`（必须与 P1 同投）→ sb P(S≥8) 3.6e-5→2.4%、g3thr 4.5%→62%（→4 分：sb 32.1%、g3thr 94.1%）。
- P3 降 code1 阈值（`0x381120`）→ 只 code4→更弱 code1，不值；P4 改 u32 重分档（0x37ABB0）全局语义，不先投。
- **G3=159 验证**：`w16>159 ⇒ w6≥160 ⇒ u32≤1`（成立，除 `0x37A7A4` w6=0 兜底例外）；但 sb `w6>159` 仅 127 eval（0.048%）→ **159 语义对但 valid 上界 ~127 → 不是疗效**。
- 候选补丁表（地址/字节）都在报告 §5。

### 9.2 `offline_preview_main_vs30p_20261217.md`
- 60p 预览 main 4.63%；**state0 占 87.3% 但 main 仅 0.31%** → 57pp 缺口里 **93.9% 是 state0**；active（state≠0）34.32%，其中 state1..6 30.09%、state8 80%。
- active 与 30p 的差（1.8×）：拆 `1.431(state6 死段)×1.431(state1–5)×0.877(state8)`；**gap 78% 是 code1 弱 main 缺口**（60p code0 率 30.5% vs 30p 32.2% ≈ 1.06×）。
- **eSM46 7.6–10% 解释不了 4.6%**（跨窗巧合）；w27p/Y1 60p cg 463 vs 30p 10,201（22×）可能是供给差。
- 30p 61.6% 不是上界（postgate 100%、g3thr 757、v6gate 95% 都是 60p）。
- G3=150 只是把 patb/u32 墙换成 v6 墙；G3=100 是 cg 窗 u32 墙的直接上游。
- 归因排序：① 有效候选/u32 墙 ② G3=100 阈值错位 ③ post-G3/source 质量 ④ state0 停泊 ⑤ AF 区/覆盖。

### 9.3 `offline_apsc60_control_20261217.md`
- APS-C 1080p59.94p = eSM30 → T0[30]=13 → SDM13（file 0x20C41A0 slot22）：h1v1 4164×2348→4160×2320、**原生 7-wide**、`+8A=0/+8C=1/+8D=1/+8E=1`、tPdaf (13,85,2,12,0)、f0c/f28=4/4、d1=d2=12/12。
- **旧实测：APS-C 60p 从未真机测过**（只有计划）；「APS-C 60p 有 PDAF」是外部+静态 ◇。
- 现行补丁栈不动它（T0[30]=13/SDM13 逐字节不变；唯一写 T0 表的是 T0[46]=10）；但 NOP1/2、g3thr 是全局代码补丁 → APS-C 60p 也吃。
- 对照方案：L1 主判臂 = 30p-golden 配置（361 A/B+T0+A0，不装 SDM18/NOP/g3thr）+ v95cg，同姿势；L0 当前栈直读。判据：阳性 → 60fps 无辜，问题在 SDM10/8-wide/来源；阴性 → 60fps 不能排除。

---

## 10. 2026-12-17 20:00 后四份（深挖）

### 10.1 `offline_element_supply_20261217.md`
- Y1 = `0x389390→0x389AF0` 的 AF 评估事件，事件泵驱动、非帧率锁（30p 40.1/s=1.34 Y1/帧；60p cg 104.6/s=1.75 Y1/帧）。
- `w27p` = 过 range+w27 的 12×u16（24B）PBLM 元素数（两 face）；**每 PBLM job 固定 6,688 元素**（face0 45×76=3420 + face1 43×76=3268）；几何（SDM1 vs SDM10 / h1v1 vs h1v3 / 8-wide / area）**只改元素值、不改计数**。
- **22× = 8.44 (w27p/s) × 2.61 (Y1/s)**；8.44× 里 **请求份额 7.6–10% 解释 10.1–13.1×**（对数缺口 75–83%），余 1.7–2.2× 来自 Y1 频率 1.30× 与每帧请求数 1.2–1.9×；**几何 1.00×**。
- 若 eSM46 份额 →100%：w27p/Y1 4.4–8.6k；nb7c/Y1 0.66–28.9（中位 11–15，仍比 30p 569 低 20–800×）；g3p/Y1 300–1040（≈30p 795）→ **差距换到 v6 终门**（0.086–5.71% vs 74.86%）。G3=100 下 nb7c/Y1 942–1218 但 98.1% tier2、accept 0 不变。
- 供给也非充分（g3thr 364 → main 757 弱；postgate main 960/960）。

### 10.2 `offline_window_variance_20261217.md`
- **纠正跨窗拼账**：valid 20,179 / u32≤1 61 属 **sb 窗**（15:19，v95sb），不属 cg（v95cg 无 u32 站）。「20,179→61→accept 0→main 0」是 sb×cg 拼的，非同窗链。
- **u32≤1 绝对数不是判别式**：g3thr 612（main 757 code1）、v6gate 563（main 1093 code1）、**hc 598（main 0）**、mx 5482（main 2.3%）。
- **没有任何单字段跨全部 60p 窗分开 main>0/=0**；G3=100/150、state0、B8=1、A4=0、D56=2、eSM=42、AA0=5 两边都有。
- 最强可解释量 = **链式状态**：**s98=2 → main=0 无例外**（今天 sfields3 / af_single / af_wide / u32relax 四窗全 0）；s98=3 不充分；`accept/pick_nn` near-cause（cg h0 82% → h1 0）。D58 是乘数；valid/Y1 等 6/6 分离疑过拟合（p≈5%）。
- 19:38–19:48 新窗：g3_150 = R3（ST 0→4→8、s78=5）；af_single/af_wide = s98=2、A4=1 → s78=6（pathA 没跑）；u32relax = 全 mode0 预览无录段（不能判）。
- 波动来源排序：① 录窗候选受理/相位（s98+accept/pick）② AF 区/落点/覆盖 ③ 场景/负载 ④ warm/录前历史 ⑤ G3 ⑥ lens。
- 最大缺口：**没有一窗同时有 valid/u32 + accept/pick + main**（cg 有 accept 无 valid；v95nx 有 valid 无 accept；sb 有 valid 无 main）。

### 10.3 `offline_s98_qualify_20261217.md`
- **`0x388f60` = 纯谓词 qualify(P_obj, S)**（唯一调用 0x3891b0）：`P_obj==0→1；B4==0→0；A4∉{0,2..9}→B4；cam+D64==0 ∧ 0x83c110(cam+0x1778)&0xff!=0→0；否则 BF!=P+0x74?1:0`。**A4 检查先于 cam/BF**（A4=1 时 BF 匹配也救不了，只有 B4==0 才能绕）。
- s98=2 → T[2]=(0,0,0) → w20=0 → 两道 w20 闸落 route-B；B4 唯一清点 `0x389afc` 在 pathA 内 → **s98=2 自锁**。
- **今天 single/wide 的 s98=2 最省事归因 = A4=1 被白名单拒**（6 run 13,200 行：A4=1 3,971 行 s98=3 为 0；A4=0 9,229 行有 2,385 行 s98=3）。**sfields3（A4=0 且 s98=2）是反例**，只剩 P_obj==0 或 B4/BF 支（未采）。
- **A4=0 不充分**（obs5/g3_150 是 A4=0 的 s98=3，入 state18 后 3–4 拍才 2→3 → BF/cam 第二条件动态收敛）；g3_150 虽 s98=3、ST 4→8，s78=5×394 → **仍非 main**。
- 第一枪只读：Punit[0]=0x1_15C21A70、S+B4=0x1_15C8948C、S+BF=0x1_15C89497、S+C4、W+5CA6、cam+D64、[0x1_172BDB80]+0x17、S+A0、P_obj+0x74/+0xB0。

### 10.4 `offline_lensb0_d58_20261217.md`
- **lens_info+0xB0 = 0x1_172BF6D0**（lens_info 0x1_172BF620 +0xB0 = cam+0x32F0）。是运行态码（同 run 会变；也被 vReadFocusShiftData 当 CMD16 参数槽）；**不是光圈/限位/AFM/镜头身份**；**写者 app 内静态未找到**（○ 外源/共享内存）。
- 今天：单点 mode=0 lensB0=0x06→D58=0；广域 mode=1 lensB0=0x1a→D58=2（298 行）→ 后 mode=4→D58=5（1610 行，主值）；D58=7 只在 cam+0x2E24=1 窗内（39/72）。
- **`lens+B0=0x14` 今天只 8 个采样、只在 AF 区切换过渡、从未与 mode=1 同拍 → 0/6600 行满足 `mode==1∧lens==0x14` → D58=4 今天没到过**。
- **D58=4 只是 shape 输出；`0x388100` 只分 shape>1 与 ≤1 → 2/3/4 同走 shape>1 支 → 4 比 2 无额外许可 → 相关非因果**（u152 D58=4 main100% vs after_af 同4 36.5%；D58=2 也 35.4%）。
- 复现：同拍采 `D58/D56/D45/mode/lens+B0/lens+B4/lens+2BC/AFZ+E8/S78/S98/state`；逐臂只换 AF 区（区域/单点+/追踪/全屏 — 今天没测）+ AF-S/MF/主体检测/半按…；判据同拍 `mode==1∧lens+B0==0x14∧D58==4≥2行`。
- mode：0x2000→0 单点；0x2001→1 广域；0x2004→4 广域后续子态（疑追踪/被摄体检测）；0x4000→mask 0 过渡。

---

## 11. 2026-12-17 20:30 三份（v6-quality / a4-recval / request-mix）

### 11.1 `offline_v6_quality_20261217.md` — 新杠杆
- v6 = WDATA `u32@4[7:6]`（2-bit），app 只拆包（4 处 ubfx），无写回；5 窗 7.43M 元素：0/1/2/3=49.63/21.60/28.76/0.00%；v6==0 全元素 ~50% 稳定（场景/阈值无关）。
- 60p：v6==0 与高 w16 强反相关 → 过 G3=150 的池里只剩 0.086–5.71%（30p golden 74.86%）。
- **终门**：`0x714B6C ldrh w7` → `0x714B70 ldr w9,[sp,#0x70]` → `cmp w9,w7` → `0x714B78 b.ls 0x714BB8`（fail）→ `0x714B7C strh w15`（valid）。
  **`sp70` = `x4[0x0C]` ← EEP 0x5C4F/0x5C55 = 1**（`[sp,#0x70]` 唯一写者 0x714A00）。**不是算的阈值**。
- **新杠杆（换值侧）**：
  - **P1（推荐，8B）**：`0x4_1CDB1458` `013c7139→81008052`、`0x4_1CDB14E8` `22547139→82008052`（ldrb→mov #4，x4[0x0C]=4）
  - P1b（4B）：`0x4_1D14AB70` `e97340b9→89008052`（ldr w9→mov w9,#4）
  - P1c：`0x4_1D14AB78` `09020054→01000014`（b 0x714B7C）；或直接写 W `0x4_0F875C4F/55`=4（同 boot）
- 若开：**nb7c = v6e** → nx 116,939 / eep 39,649 / hc 50,714 / v6gate 49,815（×1158/58.6/17.5/19.6）→ valid 8k–14k（现 10–733）→ **stock-150 的 valid 40–82% 是 u32≤1** → 有望 main。
- **建议 G3=150 + 开 v6 门，不叠 g3thr_100**。U1（NOP 未生效）仍未解。

### 11.2 `offline_a4_recval_20261217.md`
- S+A4 唯一写点 `0x38945c`；P_obj==0 → A4 陈旧（不重算）。WCA6=0 → A4=(P_obj+0xB0≠0) ∈{0,1}；recval0∈{0,4}；**recval0=0 可有效**。
- A4 语义：`0x388f6c` qualify；`0x388338` 选 desc 行；**`0x389230`：s98=3 ∧ ST∉1..6 ∧ S78>1 ∧ A4=1 → s98=0**；`0x38930c` 3→5 需 A4∈allow；`0x389a98` main pass1 自持 S+A0；`0x389b24` A4=1∧other∧elapsed>2000→s98=6/S9C=5。
- **白名单 {0}∪{2..9} = desc10 里全部 block0 优先行；唯一被排除的 row1 是唯一 block1 优先行** → 「只许 block0 优先」的刻意策略（A4=1 不是坏，desc0-pass1 与 desc1-pass0 同一份）。
- **A4=1 是录前 other 帧 S+A0 置 1 的锁存**：single 452–453(s78=5,s98=3)→454(A4=1,s98=0)→496(录,s78=6,s98=2,A4=1)；**录窗 s78=6 只是保持 A0=1**。
- A4=1 过资格只有：B4==0 短路（0x389afc 清）或 s98 已∈{3,4,5,7,8}；**别 re-arm**。
- A4→0：需 S+A0=0（ST∈1..6 / s78==2 / main∧S+0x80==1 / re-arm）；**s78==6 保持旧 A0**。
- 30p A4=1×130 全在资格之后（s98 3/4/5）→ 不矛盾。

### 11.3 `offline_request_mix_20261217.md`
- **更正**：A/B/C/D 四个请求构造器全读**同一个共享快照 `snapshot+0x78 = 0x1_111F2BDA8`**（req+0x10/+0x18 = snapshot+0xD8/+0xA8）；「A/B=movieCtx、C/D=snapshot」不成立（movieCtx 只是 0x956850 的拷贝源）。
- 请求 eSM 链：req+0x20 → drive+0x1C(eSM) → dispatcher 0x89F2A0 → 0x83EC90 → T0 → SDM → ctx+0x1B0 → g_write 0x89B73C/40 → 0x89E8DC f_entry；**主链没有按 eSM 的过滤/配额/优先级**。
- **7.6–10% = 共享快照在 dispatch 时刻的 eSM 状态混合**（684 录制30s Δ：eSM42 2069 46.9%、eSM46 337 7.64%、other 2002 45.4%；预览：eSM46 1286 34.8%、eSM42 0；预览 eSM46 绝对率 7.6×）。不是 f4=14 配额；748 的 R 段 eSM46=24.5% → 非普适常数。
- C2/0x956820：「12%→42%」已被 587 判测量假象；**今天装 C2 → snapshot 恒 42 → eSM46→0（反向杠杆）**。
- C 槽写者更可能是 `0x939C10`（源 `[cam+0xC98]`，◇）；`[cam+0xC98]` 未定位。
- 杠杆：无已证安全小杠杆；仅诊断 D0（写 snapshot+0x94=46）、D1（0x4E0A04 f4→46）→ 高概率「SDM10 参数×h2v2 源」假产品；R1b/T0[0]→10 高风险。

---

## 12. 2026-12-17 20:40 **v6 门开 → main 97.5%**（第一次）

- 配置：S6 + **G3=150** + **v6 门开**（`0x4_1CDB1458` `013c7139→81008052`、`0x4_1CDB14E8` `22547139→82008052`，x4[0x0C] 1→4）。
- **run1**（`pdmulti_60p_v6open.txt`，323 录制样本，51.0–67.2 s）：
  - **s78 = 0:281（强 main）/ 1:34 / 6:8 → main 97.5%**；s98 3:237/4:73；**state=0 全程**；A4=0; B4=0; BF=17；D58=1（mode0∧lensB0=0x11）；eSM42；6F0=2。
  - **D0（镜位）26700→42082（AC）**，60.74 s 起卡 42081（饱和）；**s74 19097–44369（141/323 超 AC）**；s74−D0>0 279/323（中位 2288）；sB0==s74。
- **run2**（`pdmulti_60p_v6open2.txt`，352 样本，19.5–37.1 s）：起始 D0=41903（贴着 AC）→ **s78=5:344 / 6:8（main 0）**；s98=3；**state 0→2→6→8**（2 起 20.39、6 起 21.14、8 起 21.84–37.11）；s74 哨兵；sB0=42081。
- 用户：run1「对焦只抽动了一下」；run2 没反应。
- 结论：**v6 门是卡 main 的那道墙**（此前所有 G3=150 轮都 0 main）。但接着暴露新问题：**目标 S74 超 AC + 打端 + 第二次 main 消失**。
- 新派离线：`s74-scale`（s16 量纲/S74 超 AC）、`v6open-analysis`（run1 成功机理 + run2 无 main 归因）。

---

## 13. 2026-12-17 21:00 两份（s74-scale / v6open-analysis）

### 13.1 `offline_s74_scale_20261217.md`
- 修正计数：main-only 315 → **S74>AC=134**；res=S74−D0 正 272/负 43/零 0（中位 2288）。
- 公式：`base=[cand+4]`；`T=[P_obj+0x616C+4row]`；mode1 = `T + trunc(P_A8·s16/(100000·P60))`（**P60==0 返回 T**）；mode2 = `0x78ED00(...)`；**K 只进 base=`T+((K·s16+0x8000)>>16)`**；0x37C400 的 base clamp 只到 ±2³¹（不是 [A8,AC]）。
- **T 不是固定锚**：S74≈D0+Δ（同候选跨 D0 大幅变，res 几乎不变；within-candidate std=144 vs between 2386）。
- **s16 反推**：主候选 429 Δ=2288 → **s16=440**（K=340787）/394（K=380109）；全窗 s16 中位 440，范围约 −1600…+1736。**「60p=30p 的 100 倍」未证**（30p 的 6 只是 pb30 单拍条件算术，S74 哨兵）。
- **为何超 AC**：134 个 >AC 里 128 个发生在 D0 已≥41900（60.74 s 起）；T=AC、Δ 仍 +2288 → S74=44369。**超 AC 是「先被推到端点」的结果**（Δ 恒正 → 逐拍推 D0 到 AC）。
- mean/中位没走：state=0 323/323、**S+4C=0 323/323** → s98 无 5；mean 需 state∈1..6 且 count≥2；固件无跨候选取中位的代码。
- 可改点：v6 阈值 4→2（`0x37B458 81008052→41008052`、`0x37B4E8 82008052→42008052`）等；**纯 clamp/缩 s16 不收敛（Δ 恒正）**；别动 T/anchors/K/state。

### 13.2 `offline_v6open_analysis_20261217.md`
- run1：main 315/323=97.5%、**code0 281=89.2% of main**；code0 来自 valid≈8–14k（外推）×u32 好档（旧 stock-150 u32≤1 40–82%）。
- 旧 v6gate_skip NOP 确实没生效（nb7c 5.09% v6e）→ 1093 main 全 code1；**本轮 x4[0x0C]=4 值侧真开**（v6fail=0、nb7c=v6e）。
- run2：s78=5 是 pathA→0x381D90 的 **code5（候选 NULL）**；**D0/AC 不是原因**（postgate main 100% 时 D0=42080；run1 饱和在 42081 后 128/129 仍 main；同 D0≈41906 的 mx/hc/eep 都 main 0）。**state8 是 s78=5 的果**（FSM 扫掠 2→6→8）。
- 当前剩余瓶颈：① G3=150 仍拒 85–95%；② v6 已跨（待门账实测）；③ **头号未知 = 0x380560 候选/评分在 run2 全 NULL 的稳定性**；④ **下一个硬瓶颈 = S74 量纲/越界**（134/316 > AC，0 个 < A8，S74−D0 正 272/316 中位 2288）；⑤ 收敛未达（S+4C=0，s98 最高 4，从未 5，无 fast-path）；⑥ D58/AF 宽区不再是必要墙（D58=1 也 97.5% main）。
- 不要把「把 D0 挪回中间」当修复；先补同窗门账（nb7c/v6e、valid/u32、skip_*/accept/pick_nn）+ `S+6D`、`S+9C`、`D+0x45..4c`、`P+0x3188`、`S0/S+12/14`、`D9/DA/DB`。

---

## 14. 2026-12-17 21:10–21:30 三份（s16-magnitude / convergence-mechanics / v6-threshold-whatif）

### 14.1 `offline_s16_magnitude_20261217.md`
- A= lensDataProc 23×11 u16 表（`0x78F6E0`）；B=`fcvtzs(65536/d0)`（d0=0.7X+0.3X(22,10)）；C=`P_A8·65536/10`；S1=`0x40000−65536(hdr_b−hdr_a)/(m·r)`（r=SDM f0c=4，m=recval&0xff+1）；S2=`m·0x17C290`。
- 化简：`s16 ≈ 0.1031·m·(u−S1)/(A·d0)`，`u=1024·w0/w3`；**SDM 几何（area/tPdaf/d1/d2/+8A）不进 s16 输入**（只经 plane0 → w0/w3 与 hdr）。
- **s16=440 是硬结论**（315 main 拍 Δ 对 K·s16/65536 残差 46% 精确 0；T−D0∈±2）；**不是全局 ×70**：16 候选 s16 中位 −1553…+1696（未加权中位 31.7）；**是选中的候选 429（57.5%）恰 s16=440**。
- **首选 H_w3（◇）**：S1≈0x40000 按 w0=0x400,w3=4 定标；**w3=1 时 s16≈451**（w3=3/2→50/150）→ w3<4 自带正偏 → 解释 Δ 恒正。可证伪=读 429 的 w3。
- 可调点：`0x37AB44` `43 01 80 52`→`23 00 80 52`（mov w3,#1）→ 全局 s16/10（440→44，Δ 229）；`0x379DA0` C×4；`0x37C984` K/4；**`0x4_0F875C66` w28 32→64/128**（直接打 w3 假设：w3↑、invalid↓）；`0x37E08C` 仅 mode2 有效。

### 14.2 `offline_convergence_mechanics_20261217.md`
- `S+4C` 递增：`0x383964` fast-path 需 `S+30==0 ∧ B0==D0`（精确）；`0x383418` 有 5 前驱，**新发现 `0x383d84` F2 软到位**（|S+30|≤W24=20 → |e|≲104，且 **w19=|S+34| ≥ |S+3c|**）；F3 特殊 mode 需 `ctx+6FE.bit4 ∧ cam+D54`（稳态不可达）。
- run1：310/315 main 的 S+30≈+440 → 不可能 fast-path；**66–68 行进了 F2 段却没 +1** → 说明 |S+3C|>|S+34|（**S+3C/S+34 run1 未采 = 最大缺口**）；其余 ~248 行走常规 → 每次 CALL 清 S+49/S+4C。
- state5/mean：仅 state∈1..6 才累积 mean；run1 state=0 → 永不 state5；s98 3→5 需 S+4C≥S+8C(5)。
- 30p golden：main 247 + other 154 → FSM → state5=27、S4C≥5=44、s98 5:28。
- 收敛数学：`D0_{n+1}=D0_n+round(0.8Δ)` 单调上行；要收敛需 Δ→0 或变号（放宽到位/mean 只造假 s98=5）。
- 更正：`0x388A00` main 支 `S+B0=w28` 在 **B8=1 也走**（旧说仅 B8==6 漏了）→ run1 state0+main 下 B0≈S74 的来源。
- 上机必加：`S+3C`(0x1_15C89414)、`S+34`(0x1_15C8940C)、`S+30`、`S+38`、`S+40`、`S+49`(0x1_15C89421)、`S+4C`、`S+8C`、`S+10`、`S+6C`、`S+D9/DA/DB`、`ctx+6FE`、`cam+D54`。

### 14.3 `offline_v6_threshold_whatif_20261217.md`
- pass ⇔ `v6 < w9`（w9=x4[0x0C]）：1→{0}、2→{0,1}、3→{0,1,2}、≥4 全放；**4→3 是空操作（v6=3 零次）**；可逐 face（0x37B458/0x37B4E8）或值侧 `0x714B70 e97340b9→49008052`（mov w9,#2）。
- 无 v6×w16 联合表 → G3 池的 v6=1/2 占比不能精确：界 `nb7c(T=1) ≤ nb7c(T=2) ≤ v6e`。类中性估计 **T=2 过 v6e 的 42–48%** → nb7c ×19 stock（55,735/16,824/22,632/22,601；合 117,792=45.8% v6e）→ G3 池估 0:2.4% / 1:42–43% / 2:54–56%。
- 下游：T=2 valid ≈3,509–6,530、u32≤1 ≈2,165–5,015；**T=2 不修 run2 型 NULL**；Δ 缩放只延后不归零（D0 到 AC 后任何 Δ>0 都超）。
- 排序：① P0 只读（P_cur 0x58/0x60/0xA8、anchors、K、T、s16、base、S49/S10 + 同窗 nb7c/v6e）；② **v6 4→2**；③ mode2 asr；④ mode1 P60；⑤ K/T/clamp 不投。
- 判据：T=2 → nb7c/v6e 42–48% ∧ Δ 中位 ≤~300、正负平衡 ∧ main>0/code0>0 ∧ D0<42078 ∧ S+4C↑、s98→5。

---

## 15. 2026-12-17 22:57 三份（record-table / main1-vs-main2 / gate0-recording）**重大勘误**

- **旧 w27p/Y1 数字 = preview 的账**（v95nx 9–12min、cg h0→h1 50s 都含 preview）→「60p 录制供给 22×」「请求份额 7.6–10% 解释」「G3 是录制主墙」**全部作废**；旧「10s 窗」实际 14.5–29.6s（e390 反推）。
- **`hc` 是累计窗**（=eep_v6+第二轮）：hc−eep = w27p 632,466 / Y1 835 / g3p 12,786 / nb7c 2,222。
- **录制时 GATE=0 是真的**：录制 C 槽 eSM 42（491/491）→ SDM18（f0c/f28/d1/d2=0）→ 无 product → PBLM 不跑。只有 preview 的 eSM46→SDM10 h1v3 产 PD。cg60e 混合窗拆：preview 85.35s→w27p 17.16M；录 24.55s→w27p 0。
- **两套 record 别混**：候选 record（`R=[S+0xC0]`，`R+8+16·(0x30B·arg10+idx)`：+0 col/+1 row/+2 idx/+4,+8 base/+0xC,+0xE score，**0x00FF=未 fill**；写者 0x37C400 fill ← 0x37DCD0 commit ← 0x377c18；0x37D310 init）；out record（0x388310 sp+0xa8：+4 code/+8 候选 word/+0xC s16→S74）。
- **#1 main ↔ #2 无 main 的差 = record 表 fill 状态**：#1 accept=13/Y1（420×13）、skip_score=181/Y1；#2 skip_score=194/Y1 全 0x00FF、accept 0。13 ≈ preview nb7c 26 ÷2。**state8 是果；D0 非因非必要**；re-arm 不写 record。
- 首选机制：**#1 吃的是 preview 最后一次 fill 残留**；停录后 1.5min preview 里新一次 commit/fill 把表写成全 invalid → #2 全 skip。待证：`[S+0xC0]` 换槽 / 0x37D310 init。
- 异常：**#1 call=420 但 commit=0**（0x383B40 没命中）而 D0 41900→9822 真动了 → 命令走别的出口（S+1C==1 → 0x383E00 cmd10?）。
- what-if：G3=100 + v6 开 + u32 门 1→2 + LUT tier2 1→2 → preview g3p 满 → fill 可做多（未实测）。
- 4 份函数级离线已在跑（commit-fill / preview-pd / af-eval / lens-tail）。

---

## 16. 2026-12-17 23:10–23:20 四份函数级（commit-fill / preview-pd / af-eval / lens-tail）

### 16.1 func-commit-fill
- `0x377c18` **不是入口**（0x376940 事件泵里的 BL 调用点）；commit 的 caller 有：`0x377c18`（事件泵主路）、**`0x38a65c`**（callback B 快照后 promote+commit）、`0x10039d0`（死）。
- 固定 P_cur 的 build 是 `0x37DA40`（caller 0x38a590）；snapshot key=`P+0xAC`（dedup `*0x1_0FA3B424`）；slot 查找 key `P+0x6C`（←cam+0xCC0），head 0x1_15C8898C、16 槽 0x1_0FD61E18 stride 0x96B8。
- **更正：「13 恒定 ⇒ 8s 没 fill」不成立**：snapshot ~40–54/s、`0x37DCD0` pass=snap=403/10s；链不读 eSM/SDM/rate → 录制期 fill 可能仍 ~40/s（每次从同一 s16 表写出同 13 格）。判别= `0x37C400` 计数。
- fill 全逻辑：reset 2×779×16B（R+0xC..616C, base 0xFF800000, score 0x00FF）；ROI 只 block1（row∈[R+0x6169,616B), col∈[R+0x6168,616A), idx=row*41+col）；s16=ldrsh[P+0xC0+2*(face*0xC36+idx)]（face0=P+0xC0, face1=P+0x192C；=R+0x6290/R+0x7AFC）；s16==0x7FFF 跳过；base=T[row]+((K*s16+0x8000)>>16) 饱和写 record+4/+8 和 G=0x1_15C87120[face*0x30B+idx]；score=clamp(((base−R+0x61CC+31*w0)*scale)>>31,0,60)，w0=(u16[W+0x5C20]*q)>>5。
- `S+0xC0` 只在 0x389544/0x38A068 写，=0x37DE40(Punit[0])（要求 [slot+4]==key ∧ byte0≠0）。
- valid 13/0 = fill 时 ROI 内 s16≠0x7FFF 的格数。

### 16.2 func-preview-pd
- 触发：0x939F40（含 0x93A0E0: bl 0x37B240，事件驱动）唯一 caller 0x4A6EA0；0x38A4E0（静照 0x38A5BC）。
- 链：0x37B240→0x849740→0x8BC390→0x8BC0D0→0x714670→0x715CC0/40/C0→0x713580→0x714820→0x8A0F10→0x8CAC00→0x849700→0x37AF10→0x379AE0。
- 新 xref：0x8BC0D0 无 BL xref（0x8BC390 作回调指针入队，literal 0x8BC3B0=0x1_1D2F20D0）；0x37AF10 无 xref（表 0x16E658D8+thunk 0x849700 br）；0x37B02C 是 0x37AF10 里的 BL（0x379AE0 唯一 caller）；0x849740 另有一 caller 0x842D54（0x842920 内）。
- **39/17.16M 与旧 w16 分布不相容**（g3thr 窗 w16>150 10.87% → 预期 g3p ~1.87M；stock-150 4.5–14.7%）→ H-A preview(state0) w16 分布塌到 ≤150；H-B 该窗 x4 阈值/乘数不是 150（读 x4 快照 PA 0x4_16CC3FB0，0x28B f0 / +0x28 f1）→ 判据。
- 30p 对照：g3fail 92.2% 与 60p stock-150 85–95% 同档 → G3 不是分水岭；差在 G3 之后（nb7c/g3p 71.6% vs 0.08–5.35%；v6 pass 74.86% vs 0.086–5.71%）。

### 16.3 func-lens-tail
- `0x3830A0` 按 `S+1C` 分 4 出口：**0→cmd9**（commit 站 0x383B40, ctx+560=9）；**1→cmd10**（0x383E00, ctx+560=0xA, AFobj+0xe=(u16)S+3C；不写 ctx+57C）；**3→cmd11**；其它→cmd7。
- call(0x389BE0)=所有进入；commit 只是 cmd9 写点 → **call=420,commit=0 ≠ 没发命令**。
- H-A 首选：S+1C==1→cmd10（420×avg S+3C≈76≈32078，吻合 AC→A8 行程）。但 10 个录窗 pdmulti 的 S+1C=0 → 张力，需直读 S+1C。
- `0x77CC20`=通用延迟回调队列 push（不是帧队列）；0x783570 帧后 push 0x7AACC0/0x7AF6F0 回调；消费者 0x77CE40（LIFO→blr）；0xABACC4 唯一 caller 0xAEB760=DD_CSIO_Start_Full_Duplex_DMA（**成功=0，0x200001=参数错**）。
- 0x38A670、0x326D70 细节；cmd1/8 生产者 6+1 写点。

### 16.4 func-af-eval
- 入口唯一：0x388310 唯一 BL caller 0x389AD4（pathA w20）；0x389390 三 caller（0x33C444/0x3797DC/0x38DD88，w0→S+B8）。
- #1/#2 差分函数级落点：0x3806F0 cmp w2,#0x3C → 0x3806F4 b.hi 0x3807D0。
- call/commit 完整出口表（S+1C 分派）。
- **「#1 内 D0 41900→9822」只是 console 端点读数（中间夹 ~3.5min preview）→ 不能当 #1 的驱动证据**。
- 0x389098 默认支：s98=6→5、s98=7非0→5；live 的 6 粘滞可来自 0x389C64 每拍写 6。
- 其他：0x380560 61 桶 accept 插入；0x380FB0 code 写点/retry 3B；0x381D90 两趟 arg10/arg11；0x3843B0 0..8 迁移（state8 的 B8∈{1,4} 退出条件）；0x388100 gate 实参 (D,P_obj,S)。

---

## 17. 2026-12-17 23:30–23:50 五份（s1c / w16-reconcile / af-eval-static2 / commit-fill-static2 / lens-tail-static2）

### 17.1 w16-reconcile
- w16 五桶只在 5 个 v95nx 窗（v95cg 无 w16 站）；Σ桶=w27p 精确 5/5；4 个 stock-150 窗 `#w16>150 = g3p + #w16==150` 精确（nx 124,138=122,774+1,364；eep 42,053=41,405+648；hc 55,306=54,191+1,115；v6gate 52,330=51,603+727）；g3thr T=100 也精确。
- 旧桶全程累计但录段 w27p=0 ⇒ 桶全是 preview 元素；**w16>150 = 2.10–14.88%（eep 7.45%）→「preview⇒w16 塌」被否**。
- ⇒ **cg60e 的 0.0002% 是异常**：最可能 (a′) cg60e 那 regime（场景/离焦/AF 活性/时间相位）w16 真塌；(d) x4 未读；17.16M 可信（1 job/帧, p_w27≈.50）。hc 是累计，hc−eep g3p 2.02% → 差 ≥9,240×（不是 5 万）。
- 新 (f)：**「G3=100→g3p≈17M」没依据**：w16=v0*100//v2，v0==v2 恰=100，严格 >100 仍拒。
- 只读：x4 快照 PA 0x4_16CC3FB0；preview-only w16 五桶 (v95nx)；job 计数。

### 17.2 s1c-writers
- S+1C 写点 3 组：`0x3893FC`（w0=0x382FF0(P)，每 0x389390，0/1）；`0x384020`（W04 bit8..11 → 0/1/2/3）；`0x383A58` 清 0。re-arm 不清。**=2/3 只能来自 W5C04 bit10/11**。
- 11 个 pdmulti 24,200 行 S+1C 全 0（sfields 的“垃圾”是尾注错位）。
- #1 call=420/commit=0 离线不能定：S+1C==0 → 必 cmd9 → 只能早退或 S+1C≠0。H-A S+1C==1→cmd10；H-C G1(S+DB==1)/G3(S+58)。30p golden call≠commit 313/264（差 49，○）。
- **idle preview D0 几乎不动**（16,807 行只变 6 次，均首读/±1，state0/main0）→ preview 动 D0 只在 B8=0 半按 or main/state 机 ⇒ **D0 变化更像 #1 的**（与 af-eval 的质疑相反）。
- e390 480−y1 420=60 不是丢 call（w20 gate）。

### 17.3 af-eval-static2
- alt 路 `0x3811A4–0x381A34` 无 out 码写点；产出新候选/新矩形/retry 3B → 回 0x381084。
- #1 的 code0×420 最可能：found==0 → `0x3810D4` 面积门（5×3 sum ≥2·area=30）→ `0x38172C` code0 → `0x381140` → `0x381160`；另一路 found=1→0x380E64 不能排除（found 无计数）。
- `194 = 2 趟×(C0+C1)`，D+0x56=2/D+0x58=1 ⇒ C0+C1=97；`0x3807E4 cmp w19,#0x117` 仅日志、279 是 node 数组末下标。
- 更正：9×5 入口 `b2≤8 或 b3≤8`；code4 也走 9×5。
- `0x388100` 返回 0/1、子码→S+0x9C、coverage map `P+0x3188[idx]`、shape≤1 需 zone0/1 的 b2,b3 全非零。
- `0x3843B0`：#1 state0+main 走 state0-main 路 fail（不写 mean/state3）。

### 17.4 commit-fill-static2
- 辅助支路：P+0x94 恒 0（跨槽平均死）；W+0x5CA8=0 → 不进混合支。P+0x93/95 选 M0/S 两路，base/score 同式；S 多写 G+0x1864、R+0x61C0（零读点）。
- G 表无外部读者（填/清）；re-arm 0x387C70 尾调 0x37D4F0 清 G。P+0x88/8A/8C=焦距（850）。
- head 初值 BSS 0 无重置；no-match 不写 dedup（反复重扫）；同 AC 不会 commit 两次（dedup）。
- 0x37D310 只在 AF 任务启动（0x955EC8→…→0x357B80）；`0x38A620`（callback B）只静照链 → **60p 走 A（0x3796D0）**。
- **nb7c 26→13 无 exact 对应**（accept 是两趟/两 face 之和）→「26÷2」不成立（跨窗）。Punit[0] → arr2 槽（A 路，base 0x1_0FDFBE30 stride 0x3498）。

### 17.5 lens-tail-static2
- **末跳闭环找到了**：`0x77CE40` = lensCommCtl handler 表 `0x1_1E7F2D38` 的 id=2 项；5 处查表 → `0x780E10 → 0x780E34 blr x0` → 0x77CE40；上溯 **RTOS 0x9D 回调 → 0x7BE970 → 0x79F410 → 0x7811A0/0x781460 → 0x780150 → 0x781070 → 0x780E10**。
- Q+0x70 归零=队列抽干（不是 ack）；lens+0x151 写点已列（无 CSIO 完成静态因果）。
- 0x79EB20 只打包（A1E 不是增量）；ctx+57C 写者 ~92/97。
- 仍 ○：0x9D 服务源；0x77CE40 之后 → 0xABAAB0 的跳；AFobj+0xc 写者；FE5。
