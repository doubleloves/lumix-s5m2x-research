# 2026-12-18 汇总 · 60p 真 PDAF：今天到哪了 / 为什么还没找到原因

> 19:10｜60p FULL 16:9 59.94p 真 PDAF **仍 NOT ACCEPTED**。
> 机理主体已清楚；**「为什么 s16 进不了 ≤20」的原因没有找到**。此文件 = 今天（12-18）下午到晚上的上机 + 离线总账。

---

## 0. 一句话

**主链全通（main 97–98% 四次复现），卡在 s16（相位残差）到不了 ±20 → F2 不过 → 不收敛。**
`s16≈18.56·m·(1024·P̄−S1)/(A·d0·P_A8)`；A·d0≈40、零点 1056（hdr Δ=−2）、m=1(block0)/3(block1) 都直读钉死了。
s16 是每次 fill 的抽签：**−49 / 46 / 54 / −112 / 179 / 964 / 1298 / 1757 …**（今天 REC 的 9 个值），从没进过 ±20。

---

## 1. 今天上机（12-18）

| 轮 | 时间 | 配置/状态 | 结果 |
|---|---|---|---|
| rt1 / rt2 | 01:29 / 01:32 | 85mm F1.8，S6+v6 门 | main 97% / 98%，s16 440 / … |
| w28 | 01:38 | w28=64 | main 98.5%，s16 570 |
| a1 | 07:31 | +A1 | accept=0（s16 池空）|
| a1rt | 07:36 | +A1+v95cg | accept=0；block0 全 0x7FFF（后证：block0 空是正常）|
| **ns1** | 12:29 | 20-60 @23.8mm F4.0，S6+v6+A1 | **main 98.4%，s16=1298** |
| **ns2** | 12:53 | 同 | **accept=0**（block1 也 0 valid）→ M1 |
| **half** | 13:43 | 照片态半按 | s16 604→321→296→**−88**→316→…（min 88）；state 0→3→4→6→7→0 一轮；之后 94 s 冻 |
| **ns3** | 17:15 | 照片 AF→切视频（冻结态 s98=3/sB8=4/s16=0）→REC | **s16=1757**，main 98.4% |
| **ns4** | 17:44 | 同上（冻结 s16=23）| **s16=−112**，main 98.4% |
| **ns5** | 17:55 | 同上（冻结 s16=46）| **s16=46**，main 97.3% |
| **ns6** | 19:04 | 照片 AF 活跃 → 切视频 → REC | **s16=−49**，main 98.3% |
| **ns7** | 19:06 | 同上 | **s16=964**，main 98.3% |
| **ns8** | 19:08 | 同上 | **s78=0（无 main）**，s16 −60/1315 抖，s98 3↔4 |
| ns6 的 0 改读（照片 AF 态）| 19:02 | — | **P block b1 450 valid；min\|s16\|=1；41 格 ≤20**；A·d0=40.24；hdr=[43,41,51,49]；same_gen=true；ring count 289 |
| ns6 的 0 改读（视频）| 19:03 | — | P 29/69 valid，min 36，0 格 ≤20；same_gen=false |
| ns6 的 0 改读（REC 后）| 19:05 | — | P 23/33 valid，min 10，1 格 ≤20；A·d0=42.29；ring=0 |

**s16 的 REC 值（今天）**：1298 → 1757 → −112 → 46 → −49 → 964 → −60。**从没 ≤20**；最近的三次（46/−49/54）已在 20 的 2.5× 附近。

---

## 2. 已钉死的事实（◆）

### 2.1 原理
- 正常 = **伺服环**：s16 残差 → B0 目标 → 步长 → 驱动 → **再测** → F2 收敛 → S4C≥5 → s98=5 → 停 CALL。
- **F2**：`|S30|≤20 ∧ |B0−D0|≤4q ∧ w19≥|S3C|`（4q≈88，q=22）。**改阈值=假收敛**。
- **stock 60p 无 PDAF**（eSM42→SDM18 h2v2；靠 DFD/反差回退）；30p 有（SDM1 h1v1）。
- **S6 只通消费侧**：361 令 eSM46(预览)→T0[46]=10→SDM10 h1v3（唯一 PD 源）；`SDM18+0x8E=1` 只是 state18/6F0 开关。
- **60p REC 开环**：eSM42→SDM18 f0c=0→PBLM 不产数→s16 冻结；所有让 eSM42 产 PD 的改法（T0[42]=10/7/14…）**全 fatal**。
- 隐藏 60p 全是 APS-C/PIXEL→SDM13（h=1）；**全幅 60p 无 PD 是设计**；`afpd2→eSM14→SDM23` 是 3:2 的 live 入口（不是 16:9 录制解）。

### 2.2 公式与常数（今天直读钉死）
```
u  = (((w0<<16)+(w3>>1))/w3)>>6          # ≈1024·P̄
s16 ≈ 18.5625·m·(1024·P̄−S1)/(A·d0·P_A8)
S1 = 0x100000 − 16384·(hdr_b−hdr_a)/m
m  = (recval&0xff)+1   → block0: m=1；block1: m=3
C  = floor(P_A8·65536/10) ；P_A8=400 (F4.0)
```
- **A·d0 = 40.24 / 39.96 / 42.29**（3 次直读；A 缓存 512，B 833939 → 512·65536/833939）→ **不是旧算例的 180**。
- **hdr = 43,41,51,49（Δ=−2）** → **零点 = 1056**（= x4[14] 的 1056）。
- **x4[0x25]=0** → range 门生效（v4 窗 480–1567）。
- **bucket 30 ⇔ s16∈[−14,0]**（w0=33）；`|s16|≤20` ⇔ P̄ ∈ [1038,1074]（±18）→ 极窄（< 1 个 v8 量子 64）。
- **S30 = ldrsh[P+0xC0 + 2·(0xC36·S80 + S14)]**（P=[Punit0]；S14=高16(S70)；S80 pass）。
- **P ≠ R copy**：T2/u1/b1 是 R copy；S30 读 P block。同代判据 `memcmp(P+0xC0,R+0x6290)==0 ∧ memcmp(P+0x192C,R+0x7AFC)==0`（ns6 照片态 same_gen=true；视频后 false）。
- **ring**：`ctx+0x798` count、`ctx+0x790`→`0x1_15D1E1A8`，18 槽×0x1B0，`rec(s)=buf+0xEE+s·0x1B0`（per-eval：anchor/block0 s16≤91格/block1 s16/idx/seq）。ns6 时 count 289，REC 后归 0。
- 30p s16 仍无直读（只有 ◇ 上界：cg30 有 44 拍 S4C=5 / 28 拍 s98=5）。
- 60p valid 池比 30p 稀 **237×**（nb7c 0.045% vs 9.96%）。

### 2.3 今天的口径更正（踩过的坑）
1. block0 全 0x7FFF 是**正常**（有料的是 block1）。
2. S+0=0 时 S30 是主式残差 `10(B0−D0)/BC` 不是 s16；真 s16 只在 S0=1。
3. 「preview s16=0」是**照片 AF 冻结残留**（257 拍 frozen，无新 main）——不是视频预览在跑 AF。
4. 「anchor−T=661」是**两代快照拼起来的** → 真 T==anchor（δ=0）→ bucket30 仍 ⇔ s16∈[−14,0]。
5. **「T2 有好格而 S30 大」不能判 H1/H2** —— S30 读 P、T2 是 R copy。
6. **A·d0=180 / P̄≈2663 作废** → A·d0≈40、P̄≈1012（s16=−49 时）、零点 1056。
7. 「v6open s16≈17」也是 anchor≠T 的假象。
8. 「30p s16≈6」不成立。

---

## 3. 未决 / 为什么还没找到原因

### 3.1 卡点表述
**四门没同拍全过**：
| 门 | 要求 | 现状 |
|---|---|---|
| ① pool | accepted 池有 `|s16|≤20` 的格（bucket 30/31）| 有时有：175136 T2 10/81 好格；多数没有（175508 min 69）。**但 accepted 口径下从未见 good** |
| ② T/anchor/D0 | T≈anchor；`|B0−D0|≤88` | 175136 差 D0（670）；ns6 s16=−49 时 D0≈7433 等 |
| ③ retention | B8∈{0,1}, s8C≥0, s78≤1 | ns3 preview 有 s16=0 但 B8=4（S8C=−1 → 3→5 永闭）|
| ④ w19≥|S3C| | 多数满足 | — |

### 3.2 为什么「原因」还没找到（诚实清单）
- **H1 vs H2 仍未判**：二者都要求 **同代**（P==R copy）的 T2/list/mode 样本；ns5 的 u1 抓到了（accepted 29，无 ≤20 格），但那次 T2 与 S30 不同代；ns6 的 same_gen=true 的读数只有 P block（无 u1/T2 同瞬）。
- **pool 为什么没 ≤20**：h1v3 的 PD 池 237× 稀 + 场陡（相邻列 s16 跳 1778–2546）→ 零交叉落列间 → 「好格」是偶发的岛（A 区 r7–12×c19–23 等）。**究竟是门（G3/v6/u32）太严、还是 h1v3 位相质量天然差**，没有定论。
- **s16 的抖动是随机的还是可预测的**：9 个 REC 值跨度 46–1757，看不出与 D0/T/anchor/池大小的确定关系。
- **30p 的 s16 没直读**（它到底多少？— ○）。
- **DFD 路**（唯一不靠 PD 的测距环）从未 live 验：被 F 门（F>8）+ 6F0 门（S6 把 6F0 变 2）双关。
- **afpd2/SDM23** 只到静态（3:2，live usage；QEMU 未试）。

### 3.3 已排除（别再试）
- 改 F2 阈值 / W24 / BC / K / ×10 旋钮 / w28。
- 改 hdr/S1 零点、m、A·d0（全局，会连好的也改）。
- T0[42]→SDM10/h1v3 家族（fatal）。
- 「让 eSM42 产 PD」（全 fatal）。
- 隐藏 60p / streaming（无全幅 h=1）。
- 「改 pick 就能解决」（accepted 池没近 0 格）。
- 「等 D0 到 9654 就好」（好格不是 D0 的功劳）。
- 「30p 是 70× 更好」（不成立）。

---

## 4. 明天/下一步（按可行性）

1. **0 改、同代读**：把 ns6 的 same_gen 判据 + T2/u1 + Pblock + `S14/S80` 在同瞬抓齐（`ns6` 脚本已能读 P/A/B/ring；加 T2/u1 即可）。→ 判 H1/H2。
2. **30p s16 直读**（v95s16 的 30p 臂，已建未跑）→ 30p 的 s16 到底多少。
3. **DFD 路 0 改读**（`0x1_15BE35F7`、`0x33F954` 等）→ 若 DFD 在 60p 是活的 → 「60p 有 AF（非 PDAF）」备选；再考虑单变量。
4. **afpd2（SDM23）**：QEMU 试 `eRequestQue[11]=1` 看 eSM→14/SDM→23 是否可跑。
5. 继续盲试 REC 等 s16 偶发 ≤20（今天三枪 46/−49/54，离得不远）——「抽签」。
6. 终极：造 **全幅 60p h1v3 录制链**（S9 SDM24 式）——最大工程。

---

## 5. 今天新增的离线报告（12-18 下午-晚，共 25 份）

`offline_normal_video_flow_20261218.md`（原理）｜`offline_closedloop_60p_20261218.md`｜`offline_factory_debug_entries_20261218.md`｜`offline_pool_quality_20261218.md`｜`offline_s16_small_conditions_20261218.md`｜`offline_s16_formula_levers_20261218.md`｜`offline_af_debug_hooks_20261218.md`｜`offline_hidden_60p_modes_20261218.md`｜`offline_af_debug_modes_ring_20261218.md`｜`offline_s16_inputs_ad0_hdr_20261218.md`｜`offline_30p_s16_dfd_20261218.md`｜`offline_pblock_vs_rcopy_20261218.md`｜`offline_afpd2_sdm23_20261218.md`｜`offline_s16_field_structure_20261218.md`｜`offline_h1v3_pd_calibration_20261218.md`｜`offline_rec_s16_shift_20261218.md`｜`offline_preview_af_state_20261218.md`｜`offline_halfpress_cycle_20261218.md`｜`offline_halfpress_s16_dynamics_20261218.md`｜`offline_afround_trigger_20261218.md`｜`offline_state7_st4_20261218.md`｜`offline_h3_directread_20261218.md`｜`offline_h3_fixpath_20261218.md`｜`offline_s16_pool_whatif_20261218.md`｜`offline_ns1_ns2_diff_20261218.md`｜`offline_ns1_reconcile_20261218.md`｜`offline_lens_scale_20261218.md`｜`offline_a1rt_revisit_20261218.md`｜`offline_block1_invalid_mech_20261218.md`｜`offline_halfpress_state5_20261218.md`｜`offline_valid_history_20261218.md`｜`offline_cg60e_flip_20261218.md`｜`offline_7fff_writers_review_20261218.md`

新数据：`pdmulti_60p_ns3/ns4/ns5/ns6/ns7/ns8.txt`、`ns5_rec_*.json/raw`、`ns6_a/b/c/d_*.json/raw`、
`ns3_watch_t2.py`、`ns5_catch_rec_t2.py`、`ns6_zerochange_read.py`。
