# round11 · 离线：accept>0 的窗口差分与候选预测因子（成功 vs 失败）

> 2026-12-18｜子代理 `accept-diff-analysis`｜**全程只读离线**（未连相机、未跑 stage/apply、未写 NAND/EEPROM）。
> **只新建本文件** `work/round11/offline_accept_diff_20261218.md`，未改其它文件。
> 代码：`work/compress_pr_app.bin`（V2.7，capstone 5.0.7，本轮重读 `0x37C400` fill / `0x380560` scan / `0x37F4E0` pick / `0x37F420` / `0x381A50` 等）；数据：`work/round11/pdmulti_60p_*.txt`（11 个窗；每行 1 时间戳 token + 32 列，`#f` 是 token1..token32）。
> 地址口径：**file** 偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、`W=0x1_0F870000`、`ctx=0x1_15C0C1E0`、`cam=0x1_172BC3E0`、`ST=0x1_15C88FE8`。
> 证据级：**◆** 逐指令/读数/纯算术｜**◇** 控制流+读数自洽｜**○** 未采/未证。
> 行号：本文 **0-based 数据行**（与 `offline_callcommit_review` 一致：rt 第 242–740 行 = 499 拍）。所有"窗口"= 该轮 REC 段。
> ⚠ 列偏移：`#f` 的 32 列是 **token1..token32**；token0 是未列出的时间戳。按字段名读时 `token = 列号+1`。本轮已按此重算（例：a1rt `0x41a0178d4/8d8` = 新加的 `n1a8_nn` / `n1a8_null`，不是 e390）。

---

## 0. 一页纸（先看这 24 条）

### 0.1 先把 accept 的判据和口径钉死（◆）

1. **accept 只看"fill 有没有给这个格写过 score"**：`0x3806EC ldrh w2,[x1,#0x14]` → `0x3806F0 cmp w2,#0x3c` → `0x3806F4 b.hi 0x3807D0`（skip_score）。这个 u16 就是 fill `0x37C400` 在 `0x37C9E4 strh w0,[x3,#0x14]` 写的 score（clamp 到 0..60）；fill 的初值在 `0x37C440–44`：`stp 0xFF800000,0xFF800000` + `str 0xFF00FF` → score 槽初值 **0x00FF = 255 > 60 → skip**。fill 仅当 `s16 != 0x7FFF` 才走到 0x37C97C 写 score（`0x37CA04 ldrsh` + `0x37CA08 cmp 0x7FFF` + `0x37CA0C b.ne`；等于 0x7FFF 则 `0x37CA18` 写 `0xFF800000` 到另一个数组、**不写 score**；SIMD 段 `0x37C838 cmeq` 同构）。⇒ **accept>0 ⇔ 最近一次 fill 在扫描中心里至少写出 1 个有效 s16（≠0x7FFF）**。这不是 pick/trim/list 的问题，也不是 `s16` 数值大小的问题。
2. **accept=0 ⇒ 桶空 ⇒ 后面全是果**：`total_w=0` → `0x37FAB0` 的 list count（`[list+0x7A0]`）=0 → `0x37F4E0` 在 **0x37F4F0 `cbz w5`→0x37F7DC（x28=0）→ret 0** 立刻返回 → `0x380170` 不跑 → `pick_null`（`0x3811A8` 支）→ `0x381904` **code5**（s78=5）。a1rt：pick_null=code5=**5219**，n1a8_null=5219，n1a8_nn=0，s16 计数=0，pick_nn=0，skip_u32=0 —— 全部是"空 record"。
3. **accept 的分子/分母（3 个窗，◆ 算术）**：扫描是每条 out-record 走一遍 zone（2 pass × 2 zone / call），每条约 **49–51 格**（`scan / (pick_nn+pick_null)`：rt 50.9、rt2 48.5、a1rt 49.2）。**accept 率 = accept/scan**：rt **11.16%**（29770/266746）、rt2 **3.09%**（5484/177316）、a1rt **0%**（0/256580）。`scan/e390` 三窗同量级（177.4 / 168.2 / 174.0）⇒ **扫描几何没有大改**，a1rt 是"格都有效不了"。

### 0.2 差分给出的 4 个硬结论（◆）

4. **accept/Y1 在整个 REC 窗是常数**（rt **22.9**、rt2 **6.0**；分 50 拍段：rt 22.0/22.0/23.3/29.8/22.0/22.0/22.0/22.0/22.0/22.0，rt2 恒 6.0）——**从第一拍起就是这个数**（rt 第 242 行 accept=22、pick_nn=2、4 条 out-record 命中 2 条，而 REC 内首次 commit 才发生在同一拍）。⇒ 有效格集合是 **REC 开始前** 的 s16 表状态，REC 内的 fill/commit/call 不改变它。**预测因子必须去 REC 前的状态里找，REC 内的量（e390/call/commit/D0/state）全是果**。
5. **rt2 的 REC 前 240 行（12.2 s）就是 rt 末尾的冻结快照**（s70=0x1d80b15、s74=0xb2b6、D0=42078、B0=45750、sBF=19、sEC=3 与 rt 第 740 行逐项相同），期间 `e390=0`（没做任何评估）。rt2 的 REC 一开（第 244 行）accept 就 =12→恒 6.0 —— 说明**停录 12 s 后 s16 表里仍有 valid 格**，而且**换了一次候选/fill 之后 accept 从 22.9 变成 6.0**。⇒ 这张表是"当前"的（随预览期 fill 更替），不是开机一次写死的。
6. **a1rt 的 accept=0 从第一个 Y1 起就是 0**（第 233 行 e390=11、pick_null=8、skip=376、accept=0；此时 commit=0）。**REC 开始前 a1rt 的 `e390=0`**（到第 228 行，229 才首次 e390=1；没有任何 0x389390 评估）；rt 的 REC 前也到第 238 行才 e390=1。**"录前有没有发生 s98=3 的 pathA 评估"不能区分成功/失败：两边 pre-REC 的 s98 都是 0**（rt 0–239 全 0；a1rt 0–228 全 0）。rt2 的 pre-REC s98=3 是 rt 的冻结残留，不是评估。
7. **门账（仅 rt/rt2/a1rt 3 窗采了 gates；REC 内全部冻结）**——绝对累计量不但不能预测，方向还相反：

| 量（REC 起点=冻结值） | rt（成功） | rt2（成功） | a1rt（失败） |
|---|---:|---:|---:|
| w27p | 1,512,872 | 1,920,298 | **10,922,186**（7.2× rt） |
| g3p | 123,671 | 80,929 | 445,083 |
| v6e | 111,919 | 75,313 | 377,791 |
| nb7c | 111,919 | 75,313 | 377,791 |
| g3p/w27p | 8.17% | 4.22% | 4.07% |
| v6e/g3p | 90.5% | 93.1% | **84.9%** |
| nb7c/v6e | 100% | 100% | 100% |
| 窗内 12 s Δw27p | 1,509,562 | 1,917,572 | 1,589,995 |
| 窗内 Δg3p | 123,345 | 80,899 | 66,901 |
| 窗内 Δv6e | 111,626 | 75,286 | 56,628 |
| 窗内 Δv6e/Δg3p | 90.5% | 93.1% | 84.6% |
| file 首行 w27p | 3,310 | 2,726 | **9,332,191** |
| 到 REC 的 preview（file 内） | 12.1 s | 12.2 s | 11.65 s |
| preview 估计（w27p 自 ~0 起） | 12.1 s | 12.2 s | **~68+12 ≈ 80 s** |
| accept / scan / e390 / call / commit | 29770 / 266746 / 1504 / 1300 / 75 | 5484 / 177316 / 1054 / 914 / 52 | **0** / 256580 / 1475 / 134 / 134 |
| s78 | 1:484 0:3 6:9 5:3（main 97.6%） | 1:344 6:4（98.9%） | 5:476 6:11（0%） |
| state | 0×499 | 0×348 | 8:367 0:68 1:8 2:15 3:15 4:14 |

- `nb7c==v6e` 三窗严格相等（v6 终门 100% 过 ⇒ 这些轮的 v6 门是开的，与 `offline_v6_quality` 的"终门真开 ⇒ nb7c'=v6e"一致）。**PBLM 的 plane0 供给（nb7c）三窗都很大，不支持"供给为 0"**。
- **"gate 累计量 / preview 时长"都不单调**：a1rt 的 w27p 最大、preview 最长，accept=0；rt 12 s、w28 ~13 s、s16scale2 10 s、v6open ~50 s 都成功。g3p/w27p、w27p 绝对量、preview 时长都不是判据。
- **只有 v6e/g3p 一个比值是"a1rt 最低"**（84.9% vs 90.5/93.1%；窗内 Δ 84.6% vs 90.5/93.1%）——差 6 pp，只能当 **◇ 弱候选**（场景量），不是稳定预测因子。

### 0.3 11 个窗的公共列差分：没有一个 pre-REC 列能分开（◆/◇）

8. **跨全部 11 窗公共可比较的只有 11 列**：`state, s78, s98, s74, B0, D0, s70, sA4, sB4, s4C, AFmode`。差分见 §2。**这 11 列里没有任何一列能预测 accept>0**：
   - `AFmode=2` 全窗（a1rt 487/487，rt 498/499）→ ✗；`s4C=0` 全窗 → ✗；`sA4=0` 全窗（含全部失败窗）→ ✗；`sB4` 方向不定（rt 0:498/1:1、v6open 0:317/1:6、a1 0:457/1:4、s16scale 0 全程、a1rt 0 全程）→ ✗；`s98` 成功窗 3 为主、失败窗也 3 为主 → ✗。
   - `D0 初值`：rt=10552 = a1rt=10552（同一初值，一个成功一个失败）→ ✗；成功窗 D0 起点还覆盖 0/26272/34192/35145/42081，失败窗 10552/33974/34492/10963，**重叠** → ✗。
   - `s74/s70`（有值=main）与 `state`（0=成功、扫掠 1..8=失败）都是**果**，不是因。
   - `sB4=1` 只在 s16scale（B4=257 计入低字节=1）与 goodfill（A4=1/B4=1 资格门挡）是失败主因，与 accept 无关（goodfill 根本没进 pick）。
9. **按组独有列（见 §1.2）也没找到 pre-REC 判据**：
   - `S30`（=s16，仅 a1rt 在 gate 三窗里有）：a1rt 的 S30 主值 **-205（321 拍）**、**170（85 拍）**、**1486（17 拍）**；成功 w28 的 S30=**570**；s16scale2 的 main 拍 S30∈{72..164}；失败的 s16scale 却是 **168**、qualfields **-52**、a1 **172** → 与成功值重叠，**✗**。
   - `D45/D49`（zone 矩形，w28/s16scale2/s16scale/a1/qualfields 有，rt/rt2/a1rt 没有）：w28=s16scale2=s16scale=qualfields 都是 `D45=0x04050914`（20,9,5,4）+ `D49=0x070B0711`（17,7,11,7）；a1 是 `0x03060813`（19,8,6,3）+ `0x070A0611`（17,6,10,7）。**a1rt 没采 → 不能对比**（○）。
   - `S38/S34/S3C/S40/S49/SB8/S8C/S24/S1C/W04`：在 a1rt 里有 S34/S3C/S40/S1C（S1C=0 全 487）；在 w28/s16scale2 也有；**没能分开**。
   - `eSM`：成功 v6open 录窗 42:321/46:2；失败 goodprev 42:460/46:2 → ✗。
   - `D58`：v6open（成功）D58=1:315/5:5/7:3；goodprev（失败）D58=1:462 → ✗。`D56=2` 两窗同 → ✗。`lensB0=17` 两窗同 → ✗。
   - `S6C`：goodprev=1:396/0:66；goodfill=0:751；v6open 没采 → 不能比。
   - `ctx6F0`：v6open=2 全 323；goodprev 没采。
   - `sBF/sEC`：只是轮转计数（=前一轮 BF+1/EC+1），跨窗无信息（rt 18/2，rt2 21/5，w28 20/4，a1rt 没采，a1 18/2…）。
   - `S+B8`：w28/v6open/s16scale/qualfields/a1 = 1（s16scale2 501/502=1）→ ✗。

### 0.4 关键正/反例 rt1 vs a1rt（◆）

10. **A1 不能解释 accept=0 —— 静态三重排除**（详见 §3）：
    - BL 全镜像扫：`0x37F4E0` 只有 **2 个调用点**：`0x3808A0`（在 `0x380560` 的 scan 之后）与 `0x381B54`（在 `0x381A50` 的"第二环 shadow-slot"选候选链，callers `0x4BBF20/0x4BCA34/0x4BCAAC/0x4BCB14/0x4BCB9C/0x4BCC6C/0x4BCCF0`）。`0x37F420` 只被 `0x37F5F8`（0x37F4E0 内）与 `0x380D3C`（0x380560 的 code2 复选）调；`0x37FAB0` 只被 `0x38088C/0x381B38` 调；`0x380170` 只被 `0x380974/0x381BB0` 调。**都没有 fill (`0x37C400`) / stage B (`0x37Axxx`) / commit 路径**。
    - 反查引用：`0x37F524` 无 B/条件分支落入；`0x37F4E0 / 0x37F420 / 0x37F524 / 0x37FAB0 / 0x380170` 无 ADRP+ADD/LDR 字面量、无 32/64-bit 指针表项（全镜像 0 命中）⇒ **没有函数指针表/间接入口**。
    - **a1rt 主路里 0x37F524 根本没执行**：accept=0 → total_w=0 → list count=0 → `0x37F4F0 cbz w5 → 0x37F7DC (x28=0) → ret 0`，**早于** `0x37F500` 起的分派与 `0x37F524` 的 A1 站。a1rt 全窗 accept 累积值=0，故主路一次都没到 A1。
    - 唯一残留：`0x381A50` 那条 shadow 链也调 0x37F4E0（不经 0x380560、不增 accept），它 **可能** 在 preview 执行到 0x37F524（未计数，○）——但那条链同样只是"从 shadow 槽的桶里选候选"，不写 s16/record/fill，**动不了第一个 Y1 之前的 s16 表**。在 a1rt 的**第一个 Y1（e390=11，accept=0）之前，本 boot 没跑过任何 0x389390 评估**（e390=0）⇒ 不可能由 A1 造成起点。
    - **结论**：A1 是"果后选候选"的开关，**A1 ⇒ accept=0 的因果路径静态不成立**；rt1 vs a1rt 的差必须在"跑轮时状态"里找（preview 长度/场景/w27p 累计/v6e 比…）。
11. **rt1 与 a1rt 的可比性**：同 S6+v6、AFmode=2、sA4=0、s4C=0、S+1C=0、sB4=0 全同；差在 (a) A1 补丁（上述已排除）、(b) a1rt 的 w27p 起点 9.33M（preview 约 80 s）vs rt 12 s、(c) v6e/g3p 84.9% vs 90.5%、(d) D0 起点同为 10552（**相同**）、(e) a1rt 首个 Y1 之后状态机 0→1→2→3→4→8 扫掠（**是 accept=0 的果**）。
12. **a1rt 的 D0 轨迹（◆ 读数）= accept=0 的完整果链**：10552（row 233，state0 s78=5）→ 41904（row 301）→ B0 换边 9822 → 10040（row 402）→ 从此 state8/s78=5 锁死（D0 10040±10 抖）。分段：state1 8 拍（D0 10553→34501）、state3 15 拍（40565→10538）、state4 14 拍（11376→40980）、state8 47 拍→41905、state0 38 拍（~41904）、state2 15 拍（41905→10913）、**state8 320 拍（10040）**。**state 扫掠与 D0 往返是"没有 main"的自动搜索，不是 accept=0 的因**（与 s16scale/s16scale2 同型：`offline_s16scale_mechanism` §3.3）。

### 0.5 accept>0 的候选预测因子（按证据强弱）

| # | 候选因子 | 证据 | 判 |
|---|---|---|---|
| F1 | **REC 前那张 s16 表的"扫描中心 valid 格数"**（=accept 的分子） | ◆ 静态必要（§0.1）；accept/Y1 窗内恒定的读数（§0.2-4）；rt2 ≥12 s 冻结后仍 accept>0（§0.2-5） | **◆ 必要（未直采，先验最高）** |
| F2 | **stage B 的 invalid 原因构成（w11==0 / w3==0 / w14==0∧R>2 / w11==1∧R≠0）** | 静态全表；本轮未采 | ○ 必读（F1 的机制本体） |
| F3 | **v6e/g3p 通过率**（84.9 vs 90.5/93.1），或等价"到门池 v6==0 份额" | 3 窗单调但只 6 pp；a1rt 的 Δ 也是 84.6% | ◇ 弱 |
| F4 | **preview 时长 / w27p 累计**（a1rt ~80 s / 10.9M，rt 12 s / 1.5M） | a1rt 最长失败；但 v6open ~50 s 成功、w28 ~13 s 成功 → 不单调 | ✗ 弱/否 |
| F5 | **g3p/w27p 比**（8.17/4.22/4.21） | 无单调 | ✗ |
| F6 | **s98 pre-REC**（0 vs 0）、`AFmode`、`s4C`、`S+1C`、`sA4`、`sB4` | 全窗相同/混合 | ✗ |
| F7 | **D0 初值 / B0 初值** | rt 与 a1rt 同为 10552；成功/失败重叠 | ✗ |
| F8 | **D45/D49 zone 矩形**（仅 w28/s16scale2/s16scale/a1/qualfields 有；a1rt 没采） | w28/s16scale2/s16scale/qualfields 同；a1 不同 | ○（a1rt 缺采） |
| F9 | **A1 补丁** | §3 三重静态排除 + 首个 Y1 之前 0 评估 | **✗（否）** |
| F10 | **state 序列 / s70 / s74 / D0 轨迹 / calls / commit** | 全是 accept=0 的果 | ✗（反因果） |

### 0.6 下一枪（按优先级；先只读，后单变量）

13. **第一枪（0 改，加列）**：在同一 32 列上加 6 个"直接称量 F1/F2"的计数（都只读，站都在已知函数里）：
    - `0x37C400` fill 入口计数（a1rt 有没有跑 fill）＋ `0x37A4xx` stage B 入口计数；
    - stage B invalid 原因分桶：`0x37A7D8`（invalid 写 0x7FFF 的总数）与四个条件各一列：`w11==0` / `w3==0` / `(w14==0∧R>2)` / `(w11==1∧R≠0)`（判据逐指令见 `invalid_s16_deep` §0-5）；
    - **s16 valid 格数**（fill 末尾按 face 数 `s16!=0x7FFF` 的格数）与 **每条 out-record 的 49–51 个扫描中心（每 call 4 条 ≈194–205）里 valid 的个数**（可直接和 accept 对账）；
    - 扫描几何：`S+A4`、`S+A0`、`S+B8`、`D45/D49`（把 w28 组的那几列搬过来；a1rt 现在没采）；
    - **`D0` 初值那一拍先打一拍 snapshot**（识别"reset vs 连续"）。
    - **判读树**：invalid 里 w3==0 占多数 → 走 w28；w11==0 占多数 → 看 nb7c/plane0 供给（本轮 nb7c=v6e 很大，先验低）；w14 门 → 看 G3 阈值；s16 valid 格>0 但 194 中心 0 valid → 几何/中心问题；fill 入口=0 → fill 链断（commit/call 不喂 fill）。
14. **第二枪（单变量 A/B，0 改代码）**：**同配置去掉 A1**、保持"长 preview（≥70 s）→ 录"复现 a1rt 的时序。若 **accept>0 回来** → A1 有罪（与 §3 静态冲突，必须重看 0x381A50 shadow 链）；若 **仍 accept=0** → A1 无罪，锁定为 preview/run 状态（此时 a1rt 的 accept=0 与 A1 无关，rt1 的"正例"只是短 preview）。
15. **若第一枪指向 w3==0（首选单变量，"稳定 accept>0"的正手）**：把 **`W+0x5C66` w28: 32→64**（`0x4_0F875C66` 0x0020→0x0040；`0x37A700–0x37A770` 的 `cmp w5,w28` 门）。01:38 已有一轮成功窗（`pdmulti_60p_w28.txt` main 406/407=99.8%，S30=570，s70=0x2280d13）→ **w28 抬 w3（4 组邻差≤w28 的最大计数）→ 更少 w3==0 invalid → s16 valid 密度↑ → accept↑**。预测：改后 `skip_score/scan` 应明显下降、accept/Y1 从 0 变成 >0（先例 rt=22.9、rt2=6.0）。
    - ⚠ 副作用（已见）：w28=64 会把选中候选换到 idx552（s16=570、Δ 仍大、D0 顶 AC）——它只解"accept>0"，不解收敛；别把 w28=64 当收敛解。
    - 备选单变量（若第一枪指向 w14/G3）：`G3 150→100`（老 cg/30p golden 的配置）→ v6==0 通过率 2.4%→42–53%（`offline_v6_quality`），但本轮 v6 终门已开（nb7c=v6e），先验低。
    - **不要先动**：A1/A2（已排除上游）、s16/10（`0x37AB44`，已证只把 score 从不饱和→更碎）、`0x3806F0` 的 0x3C 门（score 本来就 ≤60，放宽无意义）。
16. **若第一枪显示"valid 有但 0 中心"** → 改扫描中心（D45/zone/shape），不是改 s16 源。
17. **若第一枪显示"fill 没跑"** → 查 `0x37DCD0` ← `0x377C18`（事件泵）链；commit=134 说明 drive 侧在转，fill 侧未必。

### 0.7 边界（○）

- 三个 gate 窗（rt/rt2/a1rt）**没采** `D45/D49/S+A4/S+A0/S+B8/S+1C` 里的大部分；w28/s16scale2 组**没采** gates/e390/call/commit/accept。**"accept 预测因子"的横向对比只能落在 11 个公共列上**（§1.3/§2），其余都是**组内对比**，不能横着说。
- 未直采：`w11/w3/w14/R` 分布、`s16 valid 格数`、`fill 入口计数`、`S+0x58/0x54/0x20/0x30`、`S+DB/28/49/48` — 本轮**都不能声称**。
- `0x381A50` shadow 链在 a1rt/preview 是否执行、是否到 0x37F524：**○**（无计数，见 §3.4）。
- `accept/Y1` 恒定的读数**只覆盖 rt/rt2**（§0.2-4）；a1rt 恒 0 则全窗覆盖。
- `preview 约 80 s` 是 w27p 线性外推（137k/s），不是直接计时；lead 的"~78 s"可作交叉参照。
- 本轮**没有**任何结论依赖真机/模拟器的新读数；全部来自既有 pdmulti 与 `compress_pr_app.bin`。

---

## 1. 窗口清单、列可用性、口径

### 1.1 11 个窗（本轮分析用；行 = 0-based，含端点）

| 窗 | 结论 | 文件 | 行 | n | main(s78 0/1) | 关键读数 |
|---|---|---|---:|---:|---:|---|
| rt | **成功** | `pdmulti_60p_rt.txt` | 242–740 | 499 | 487 (97.6%) | accept 29770；accept/Y1 22.9；state0×499 |
| rt2 | **成功** | `pdmulti_60p_rt2.txt` | 244–591 | 348 | 344 (98.9%) | accept 5484；accept/Y1 6.0；state0×348 |
| w28 | **成功** | `pdmulti_60p_w28.txt` | 260–666 | 407 | 406 (99.8%) | w28=64；S30=570；s70=0x2280d13 恒 |
| v6open | **成功** | `pdmulti_60p_v6open.txt` | 1016–1338 | 323 | 315 (97.5%) | s70 17 种；state0 |
| s16scale2 | **成功(6%)** | `pdmulti_60p_s16scale2.txt` | 192–693 | 502 | 30 (6.0%) | s16/10；state8 299；code5 446 |
| a1rt | **失败** | `pdmulti_60p_a1rt.txt` | 233–719 | 487 | **0** | **accept 0**；code5=n1a8_null=5219；state8 367 |
| s16scale | 失败 | `pdmulti_60p_s16scale.txt` | 202–628 | 427 | 0 | B4=1 1576/2200 → 资格门挡（`offline_s16scale_mechanism` §0.1-3）；**不是 accept 问题** |
| qualfields | 失败 | `pdmulti_60p_qualfields.txt` | 400–927 | 528 | 0 | state8 484；D0 10607；S30=-52 |
| goodprev_rec | 失败 | `pdmulti_60p_goodprev_rec.txt` | 70–531 | 462 | 0 | state8 401；D0 10963；B0 10916 |
| goodfill_rec | 失败 | `pdmulti_60p_goodfill_rec.txt` | 289–1039 | 751 | 0（全 s78=6） | A4=1/B4=1 → 资格门（`offline_qualify_tail` §1.3） |
| a1 | 失败 | `pdmulti_60p_a1.txt` | 12–472 | 461 | 0 | A1-only；state8 416；D0 41902；S30=172 |

> w28 的 260–666 是我选的"录窗"（406/407）；全文件 s78=1 共 662 行（前 256 行是 s98=4 的旧段）。不影响差分。

### 1.2 列布局（`#f` 32 列按组；token = 列号+1）

- **G-A（rt/rt2）**：w27p, g3p, vap, vcp, v6e, patb, nb7c, scan_n, skip_score, skip_u32, accept, pick_nn, pick_null, code5, e390, call, commit, **s16c**(0x41a01794c), state, s78, s98, sA4, sB4, sBF, sA0, sEC, AFmode, D0, B0, s70, s74, s4C。
- **G-B（a1rt）**：w27p, g3p, v6e, nb7c, skip_score, skip_u32, accept, pick_nn, pick_null, code5, **n1a8_nn**(0x41a0178d4), **n1a8_null**(0x41a0178d8), e390, call, commit, s16c, state, s78, s98, s74, D0, **S30, S34, S3C, S40**, s4C, s70, B0, sA4, sB4, AFmode, **S1C**。→ 比 G-A 少 `vap/vcp/patb/scan_n/sBF/sA0/sEC`，多 `n1a8_*/S30/S34/S3C/S40/S1C`。**a1rt 没采 S+A4/A0/B8/D45/D49**。
- **G-C（w28/s16scale2/s16scale/a1）**：state, s78, s98, s74, B0, D0, **S38**, s70, sA4, sB4, sBF, sA0, sEC, AFmode, **eSM**, s4C, **S3C, S34, S30, S40, S49, SB8, S8C, S24, S1C**, **W04**, T046, **W5C66**, **D45, D49**, **SA8, SAC**。
- **G-D（v6open）**：state, SB8, S8C, s4C, sA4, D0, SA8, SAC, s78, s70, s74, B0, s98, **S1C, S24, eSM, ctx6F0, AFmode, state_cam, S38, D56, D58, camAA0, camD9C, rate, D4, ctx6F8, x20990, lensB0, xbf204**, sB4, sBF。
- **G-E（goodprev_rec/goodfill_rec）**：同 G-D 但把 `S1C/S24/ctx6F0/state_cam/camAA0/camD9C/rate/D4/ctx6F8/xbf204` 换成 **S3C,S34,S30,S40,S49,S6C,S9C,SD9,SDA,SDB**。
- **G-F（qualfields）**：state, sA4, sA0, sB4, **S8D**, sEC, sBF, s78, s98, s70, s74, B0, D0, S38, SB8, S8C, s4C, AFmode, eSM, **Pptr, Pptr4, P074, P0B0, camD64, W5CA6, D45, D49**, S3C, S34, S30, S40, S49。

### 1.3 可比较性（谁能和谁比）

- **11 窗全公共（唯一可横向差分）**：`state, s78, s98, s74, B0, D0, s70, sA4, sB4, s4C, AFmode`。
- **只有 3 个 gate 窗（rt/rt2/a1rt）有**：`w27p, g3p, v6e, nb7c, skip_score, skip_u32, accept, pick_nn, pick_null, code5, e390, call, commit, s16c`；（`vap/vcp/patb/scan_n/sBF/sA0/sEC` 只有 rt/rt2 有；`n1a8_*/S30/S34/S3C/S40/S1C` 只有 a1rt 有）。
- **只有 G-C 族有**：`S30/S34/S3C/S40/S49/SB8/S8C/S24/S1C/W04/W5C66/D45/D49/SA8/SAC/eSM`（a1rt 也有 S30/S34/S3C/S40/S1C）。
- **只有 G-D/G-E 有**：`D56/D58/eSM/ctx6F0/lensB0/S6C/S9C/SD9/SDA/SDB`。
- ⇒ **gates ↔ accept 的差分只能在 rt/rt2/a1rt 三窗做**；`S30` 的横向比较只能 a1rt↔w28/s16scale2/s16scale/a1。**不要把 w28 组的 S30 与 rt 的 accept 直接放在一张表里说因果**。

---

## 2. 成功 vs 失败差分表（公共 11 列）

| 窗 | 类别 | n | s78（main 码 0/1） | main% | s98（主） | state（主） | sA4 | sB4 | s4C | AFmode | s70/s74 | D0 起→止 | B0 起→止 |
|---|---|---:|---|---:|---|---|---|---|---|---|---|---|---|
| rt | 成 | 499 | 1:484,0:3,6:9,5:3 | 97.6 | 3:497 | 0:499 | 0 | 0:498,1:1 | 0 | 2:498,0:1 | 有值（10 种） | 10552→42078 | 14200→45750 |
| rt2 | 成 | 348 | 1:344,6:4 | 98.9 | 3:338,4:10 | 0:348 | 0 | 0 | 0 | 2:348 | 有值（0x15e0816） | 42081→9825 | 33015→1341 |
| w28 | 成 | 407 | 1:406,6:1 | 99.8 | 3:407 | 0:407 | 0 | 0 | 0 | 2:407 | 0x2280d13 恒 | 35145→42080 | 38362→45044 |
| v6open | 成 | 323 | 0:281,1:34,6:8 | 97.5 | 3:237,4:73 | 0:323 | 0 | 0:317,1:6 | 0 | 2:323 | 有值（17 种） | 34192→42081 | 26272→42081 |
| s16scale2 | 成* | 502 | 0:23,1:7,3:5,5:446,6:21 | 6.0 | 3:409,0:91 | 8:299,0:100… | 0 | 0:497,1:5 | 0 | 2:502 | 有值（8 种） | 0→41906 | 10552→41906 |
| **a1rt** | **败** | 487 | 5:476,6:11 | **0** | 3:441,0:46 | 8:367,0:68,1:8,2:15,3:15,4:14 | 0 | 0 | 0 | 2:487 | **恒哨兵** | 10552→**10040** | 10552→9822 |
| s16scale | 败 | 427 | 5:424,6:3 | 0 | 3:414,0:13 | 8:399,4:14,0:14 | 0 | 0 | 0 | 2:427 | 恒哨兵 | 10552→41906 | 10552→42081 |
| qualfields | 败 | 528 | 5:522,6:6 | 0 | 3:502,0:26 | 8:484,0:14,4:15,6:15 | 0 | 0 | 0 | 2:528 | 恒哨兵 | 10552→10608 | 10552 恒 |
| goodprev_rec | 败 | 462 | 5:451,6:11 | 0 | 3:420,0:38 | 8:401,0:19,3:13,4:14,6:15 | 0 | 0:457,257:5 | 0 | 2:462 | 恒哨兵 | 33974→10963 | 33882→10916 |
| goodfill_rec | 败 | 751 | 6:751 | 0 | 2:749,0:2 | 0:751 | 0:2,**1:749** | **1:751** | 0 | 2:751 | 恒哨兵 | 10963 恒 | 10963 恒 |
| a1 | 败 | 461 | 5:453,6:8 | 0 | 3:432,0:25 | 8:416,0:17,3:14,4:14 | 0 | 0:457,1:4 | 0 | 2:461 | 恒哨兵 | 34492→41902 | 34491→42081 |

**读表**：成功窗的共同点是 main 码 0/1 + state0（或 s16scale2 的 6% 例外）；失败窗的共同点是 s78=5/6 + state 扫掠或资格门。**这 11 列没有一列在"进 pick 之前"就把两类分开**：`s70/s74/state/D0(终)/B0(终)`是结果；`s98/sA4/sB4/s4C/AFmode/D0 初`在两类里重叠。

### 2.1 组内差分（只有部分窗采，不能横比；只列能找到的）

| 列 | 成功窗 | 失败窗 | 判 |
|---|---|---|---|
| `S30`=s16（G-B/G-C；a1rt 有） | w28 **570**；s16scale2 main 72–164 | a1rt **-205**(321)/**170**(85)/1486(17)；s16scale **168**；qualfields -52；a1 **172** | 重叠 → ✗ |
| `S40`（g） | w28 12；s16scale2 32/25/8 | a1rt 22(321)/25(85)/8(52)；a1 25；s16scale 25 | ✗ |
| `D45/D49`（zone） | w28/s16scale2 = 0x04050914 / 0x070B0711 | s16scale/qualfields 同；a1 = 0x03060813 / 0x070A0611 | a1rt 未采 → ○ |
| `S38` | w28 44453；v6open 43912；s16scale2 40283 | a1rt 未采；qualfields 10607；a1 41902 | 组间不可比 |
| `S24`（w28/s16scale2/s16scale/a1） | w28 2；s16scale2 2:484,0:18 | s16scale 2:413,0:14；a1 2:444,0:17 | ✗ |
| `S8C` | w28 5；v6open 5 | s16scale 5；qualfields 5；a1 5 | ✗ |
| `SB8` | w28 1；v6open 1 | s16scale 1；qualfields 1；a1 1 | ✗ |
| `S49` | 0（w28/s16scale2/s16scale/qualfields/a1） | 0 | ✗ |
| `S1C`/`W04` | w28/s16scale2=0；v6open=0 | a1rt 0；s16scale 0；a1 0 | ✗ |
| `eSM` | v6open 42:321 | goodprev 42:460 | ✗ |
| `D58` | v6open 1:315 | goodprev 1:462 | ✗ |
| `D56` | v6open 2 | goodprev 2 | ✗ |
| `lensB0` | v6open 17 | goodprev 17 | ✗ |
| `S6C` | —（v6open 未采） | goodprev 1:396,0:66；goodfill 0:751 | 不可比 |
| `n1a8_nn`/`n1a8_null` | —（只有 a1rt 有） | a1rt **0** / 5219（=pick_null=code5） | 说明 a1rt 的 NULL 全走 `0x3811A8`→`0x381A0C` 支 |

---

## 3. A1 静态 xref（题目 3 的正面回答）

> 题面：A1 = `0x37F524` `e0053037`（`tbnz w0,#6,0x37F5E0`）→ `2f000014`（`b 0x37F5E0`），改的是 `0x37F4E0` 的 **default 支**（mode∉{0,1,3}、`ctx+0x818[1].bit6==0`、`[list+0x7a1]==0` 时走 `0x37F420` 的 argmin-30）。

### 3.1 谁调 0x37F4E0（全镜像 BL 扫 + 引用扫，◆）

| 目标 | 调用点 | 所在 | 性质 |
|---|---|---|---|
| `0x37F4E0` | `0x3808A0` | `0x380560` scan 之后（0x380848 扫完 → 0x38088C `0x37FAB0` → 0x3808A0 `0x37F4E0`） | **主 pick 链**（accept 之后） |
| `0x37F4E0` | `0x381B54` | `0x381A50`（第二环 shadow-slot 选候选；callers `0x4BBF20,0x4BCA34,0x4BCAAC,0x4BCB14,0x4BCB9C,0x4BCC6C,0x4BCCF0`；入口 `0x381A84 bl 0x37DED0` 查 shadow 环） | **alt pick 链（不经 0x380560/不增 accept）** |
| `0x37F420` | `0x37F5F8`, `0x380D3C` | 前者在 0x37F4E0 内（default/bit6 支）；后者在 0x380560 的 code2 复选 | pick 侧 |
| `0x37FAB0` | `0x38088C`, `0x381B38` | 同一对 pick 链（建 list） | pick 侧 |
| `0x380170` | `0x380974`, `0x381BB0` | 同一对 pick 链（桶内选） | pick 侧 |
| `0x37C400`（fill） | **只 1 个**（`0x37DDC0`，函数中段；由 `0x37DCD0`（←`0x377C18` 事件泵 / `0x38a65c`）→ 0x37DDB8 进入） | fill | **不调 0x37F4E0** |
| stage B / PD 段（`0x37Axxx–0x37Bxxx`；`0x37B240` 入点的 BL 只 2 个：`0x38a5bc`, `0x93a0e0`） | 只 2 个 | stage B | **不调 0x37F4E0** |

- 引用扫：`0x37F4E0 / 0x37F420 / 0x37F524` 的 **32/64-bit 字面量 0 命中**；**ADRP+ADD（4 条内）0 命中**；**无 B/条件分支落到 0x37F524**（全镜像 4B 步扫）⇒ 没有函数指针表 / 间接跳转入口 / 其它调用者。
- ⇒ **`0x37F524` 只能经 `0x37F4E0` 到，而 `0x37F4E0` 只在两条 pick 链里被调**（`0x380560` 主路、`0x381A50` shadow 路）；**没有任何 fill/stage B/commit 读它**。

### 3.2 0x37F4E0 的前两条指令：accept=0 时根本走不到 A1 站（◆）

```
0x37F4E8  strb wzr,[x4]           ; [x4]=0
0x37F4EC  ldrb w5,[x1,#0x7a0]     ; w5 = list count
0x37F4F0  cbz  w5,0x37F7DC        ; count==0 -> x28=0 -> 0x37F56C mov x0,x28; ret  (0x37F7DC: mov x28,#0; b 0x37F56C)
0x37F4F8  cmp  w5,#1
0x37F4FC  b.ls 0x37F56C           ; count==1 也早退
0x37F500  cmp  w0,#1 ...          ; mode 1/0/3 分派
0x37F514  adrp x0; ldr ...ctx+818 ; bit6
0x37F524  tbnz w0,#6,0x37F5E0     ; ★ A1 站（原 e0053037 -> 2f000014）
0x37F528  ldrb w0,[x1,#0x7a1]     ; list flag 0x7a1
0x37F52C  cbnz w0,0x37F5E0
0x37F530  ... argmax-sum 循环
```
- **accept=0 → `total_w=0` → buckets 空 → `0x37FAB0` 的 list count (`[list+0x7a0]`)=0 → `0x37F4F0` 直接到 0x37F7DC 返回 0**，`0x37F514–0x37F524` 一条都不执行。a1rt 全窗 accept 累积恒 0 ⇒ **主路里 A1 站一次没到**。
- 唯一能到 0x37F524 的是 `0x381A50` 的 shadow 链（它自己在 0x381B24–0x381B54 建 list 并直接调 0x37FAB0/0x37F4E0/0x380170；**不经 0x380560，不增 accept**）。该链在 a1rt/preview 是否执行 **○**（没计数）——即便执行，它也只是"从 shadow 槽的桶里挑候选"，**不写 s16 表/fill/record**，动不了第一个 Y1 的 accept。

### 3.3 结论

1. **A1 的地址 0x37F524 只被 pick 调用链走到**（主 pick `0x3808A0` + shadow pick `0x381B54`）；**没有被 stage B / fill 用到**（无 BL/B/字面量/指针表引用）。
2. **A1 不可能造成 accept=0**：accept 在 (0x380560 的) scan 阶段算，A1 在其后的 0x37F4E0 里；且 `accept=0 ⇒ list count=0 ⇒ 0x37F4E0 早退`，A1 站不执行；且 a1rt 第一个 Y1 之前本 boot 没有 e390 评估（e390=0）⇒ 不存在"A1 之前改过什么"。
3. **a1rt 的 accept=0 必须另找原因**（F1/F2：preview 期的 s16 valid 表 / stage B invalid；或 F3 v6e/g3p 那 6 pp）。A1 的嫌疑只在"shadow 链"这条 ○ 上，且与"第一个 Y1 之前"无关。
4. 因此 **rt1 vs a1rt 的对照 = 同 S6+v6、同 AFmode/sA4/s4C/S1C/sB4 全同、同 D0 初 10552 的两个样本**，差在 **preview 长度（12 s vs ~80 s）、w27p 累计（1.5M vs 10.9M）、v6e/g3p（90.5% vs 84.9%）** 以及 A1 补丁（已排除因果）。⇒ 下一枪必须做"去 A1"的 A/B（§0.6-14）才能把这几个变量钉死。

### 3.4 ○ 未决（A1）

- `0x381A50` shadow 链在 preview 是否执行、是否走到 0x37F524（无计数）。
- `0x381A50` 的返回值被 `0x4BBFxx` 怎么消费（是否可能回写 s74/B0 → 驱动 → 镜位）——本轮未逐指令追。
- 不能声称"a1rt 全程 0x37F524 从未执行"（只能说"主 pick 路里没执行"）。

---

## 4. accept 的静态链（本次重核的指令）

```
0x388310 eval  → 0x381D90（2 pass × 2 zone = 4 out-record）→ 0x380FB0（每条 out-record 的评分器）
   → 0x381068  bl 0x380560（x25 = block 对象 = [sp+0xd8] = 0x380FB0 的 arg0）
   0x380560 内（每 out-record 一次）：
     for 扫描中心（49–51 格）:
        idx = row*41 + col
        x1 = x25 + (0x30b*arg10 + idx)<<4   ; arg10 = block 0/1
        0x3806EC  ldrh w2,[x1,#0x14]         ; = fill 写的 score（初值 0x00FF）
        0x3806F0  cmp  w2,#0x3c
        0x3806F4  b.hi 0x3807D0              ; 跳过（计 skip_score）
        u32 = [block+0x628+4*idx] > 1 → skip_u32++
        LUT(u32) → bucket(score) 的桶和 += w
     → 0x37FAB0 建 list（count=[list+0x7a0]）
     → 0x37F4E0 初选（accept=0 ⇒ count=0 ⇒ 直接返 0）
     → 0x380170 桶内选（非空才走）
     → 0x381140/0x381160 → s16 计数/pick_nn/s74
   → 0x381904 code5（NULL）/ 0x381A0C…
fill 0x37C400（由 0x37DCD0 ← 0x377C18 事件泵 ── 不是 commit 直连）：
   init 0x37C440–44: 每条 record [0]=[4]=0xFF800000，[+8]=0xFF00FF  → score 槽 = 0x00FF=255
   0x37CA04 ldrsh s16; cmp #0x7FFF; b.ne 0x37C97C   ; s16==0x7FFF → 0x37CA10 写别的数组、不写 score
   0x37C9B8–0x37C9E8 base/anchor → score clamp 0..60 → strh [x3,#0x14]（=0x00FF 那个槽）
```
- ⇒ **`scan = skip_score + skip_u32 + accept`**（实测三窗逐项闭合：rt 236478+498+29770=266746；rt2 170918+914+5484=177316；a1rt 256580+0+0=256580）；`accept=0` = 全部格都停在 0x00FF（s16=0x7FFF）。本轮 3 个 gate 窗：`pick_nn+pick_null ≈ 4×call`，`scan/(pick+null) ≈ 49–51`，`accept/(pick+null)` = rt 11.2%、rt2 3.1%、a1rt 0%。这些数与"每条 out-record 的 49–51 个扫描中心里 valid s16 的占比"一致。

---

## 5. 复算清单（可重跑）

```
# 数据（.venv-mac/bin/python；行 0-based，含端点）
rt  242–740: accept 29770  scan 266746  e390 1504  call 1300  commit 75  pick_nn 2598  pick_null 2640  s16c 2598
rt2 244–591: accept 5484   scan 177316  e390 1054  call 914   commit 52  pick_nn 914   pick_null 2742  s16c 914
a1rt 233–719: accept 0     scan 256580  e390 1475  call 134   commit 134 pick_nn 0     pick_null 5219  code5 5219 n1a8_null 5219 n1a8_nn 0 s16c 0 skip_u32 0
   a1rt s78: 5:476 6:11 ; state: 0:68 1:8 2:15 3:15 4:14 8:367 ; s98: 0:46 3:441 ; D0 10552→41904→10040
   a1rt S30: -205(321) 170(85) 1486(17) 0(14) ; S34 -205/153/1329 ; S3C -192/178/485 ; S40 22/25/8
rt  s78: 0:3 1:484 5:3 6:9 ; state 0:499 ; s98 3:497 0:1 4:1 ; sBF 18:497 19:2 ; sEC 2:497 3:2
rt2 s78: 1:344 6:4 ; state 0:348 ; sBF 21:348 ; sEC 5:348 ; pre-REC = rt 末态（s70 0x1d80b15 s74 0xb2b6 D0 42078 B0 45750 sBF 19 sEC 3）
gates@REC: rt  w27p 1512872 g3p 123671 v6e 111919 nb7c 111919
           rt2 w27p 1920298 g3p 80929  v6e 75313  nb7c 75313
           a1rt w27p 10922186 g3p 445083 v6e 377791 nb7c 377791   (窗内 Δ: 1589995/66901/56628)
   v6e/g3p: 90.5% / 93.1% / 84.9%  (Δ 90.5% / 93.1% / 84.6%)
   g3p/w27p: 8.17% / 4.22% / 4.07%
# 静态（capstone）
0x3806EC ldrh w2,[x1,#0x14] ; 0x3806F0 cmp #0x3c ; 0x3806F4 b.hi 0x3807D0
0x37C9E4 strh w0,[x3,#0x14]  ; 0x37C440–44 init: 0xFF800000×2 + 0xFF00FF (=0x00FF score 初值)
0x37F4EC ldrb w5,[x1,#0x7a0] ; 0x37F4F0 cbz w5,0x37F7DC ; 0x37F7DC mov x28,#0 ; 0x37F56C mov x0,x28 ; 0x37F578 ret
0x37F524 tbnz w0,#6,0x37F5E0  ← A1 站（只在 0x37F500/0x37F514 之后）
BL→0x37F4E0: 0x3808A0, 0x381B54   BL→0x37F420: 0x37F5F8, 0x380D3C   BL→0x37FAB0: 0x38088C, 0x381B38   BL→0x380170: 0x380974, 0x381BB0
BL→0x37C400: 0x37DDC0   BL→0x37B240(stage B): 0x38a5bc, 0x93a0e0   BL→0x381A50: 0x4BBF20,0x4BCA34,0x4BCAAC,0x4BCB14,0x4BCB9C,0x4BCC6C,0x4BCCF0
# 引用：0x37F4E0/0x37F420/0x37F524 无 32/64-bit 字面量、无 ADRP+ADD、无 B 落入 0x37F524
```

**一句话交付**：accept>0 只看一件事——**REC 开始前那张 s16 表在 49–51 个扫描中心里有没有 ≥1 个 valid（≠0x7FFF）**（accept/Y1 窗内恒定：rt 22.9 / rt2 6.0 / a1rt 0；accept/scan 11.2% / 3.1% / 0%，scan/e390 三窗同量级）。11 个窗的公共 11 列（state/s78/s98/s74/B0/D0/s70/sA4/sB4/s4C/AFmode）**没有一个是 pre-REC 预测因子**；gates 的绝对量还反向（a1rt 最大却 0），只有 **v6e/g3p（84.9% vs 90.5/93.1%）** 与 **preview 时长（~80 s vs 12 s）** 是弱候选。**A1 三重静态排除**（0x37F4E0 只在 0x3808A0/0x381B54 两条 pick 链；无 fill/stageB 引用；accept=0 ⇒ list count=0 ⇒ 0x37F4F0 早退，0x37F524 主路未执行；首个 Y1 之前本 boot 0 评估）。下一枪：先只读加 stage-B invalid 分桶 + s16 valid 格数 + fill 入口计数（判 F2），同时做"去 A1、保持长 preview"的 A/B；若指向 w3==0，就改 **`W+0x5C66` w28 32→64** 这一单变量（01:38 已有成功先例）。
