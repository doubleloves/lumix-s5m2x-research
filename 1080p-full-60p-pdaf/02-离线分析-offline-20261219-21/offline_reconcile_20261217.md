# round11 · 离线对账：2026-12-17 console 直读 vs 旧探针读数

> 2026-12-17｜**全程只读离线**：未连相机、未跑 stage/apply、未写 NAND/EEPROM/F 区；**只写本文件** `work/round11/offline_reconcile_20261217.md`。
> 输入：`work/round11/*.json`（见 §6）、`postgate_read_60p.json`、`drv_read_60p_rec.json`、`cg_read_h0/h1.json`、`drop_read_60p_rec.json`、`drop_read_30p.json`、`drop_read_60p_afzone.json`、`fp_read_h0/h1.json`、`cg30_console_h0/h1.json`、`nx/eep_v6_nx/hc/v6gate_skip/g3thr100/s16/mx/pd2/pd4/pb/exit/conv` 读数、`pdmulti_60p_{sfields,sfields2,sfields3,sfields4,obs5}.txt`；文档 `30p_vs_60p.md`、`30p_vs_fp.md`、`h1v3_final_scope.md`、`chain_master_20261216.md`、`final_config_acceptance.md`、`other5_state8.md`、`round_diff_audit.md`、`window_rebuild.md`、`main_earlyexit.md`、`g3thr_impact_audit.md`、`afzone_cmd_cov.md`、`daily_20261217_console_noprobe.md`、`HANDOVER_20261217_1345.md`。
> 地址口径：**S**=`0x1_15C893D8`、**D**=`0x1_15C89050`、**ctx**=`0x1_15C0C1E0`、**cam**=`0x1_172BC3E0`、**ST(state)**=`0x1_15C88FE8`、**PD_CTX[6]**=`0x1_15C77550`；file = `work/compress_pr_app.bin` 偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。
> 证据级：**◆ 直读/算术**｜**◇ 推断（控制流+读数自洽，强）**｜**○ 待证**。
> 配置代号：**S6** = 361 A/B + T0 + A0 + SDM18+0x8E + NOP-1 + NOP-2（“六项”）｜**S6+G3** = S6 + g3thr_100｜**C30** = 361 A/B + T0 + A0（30p clean，不装 SDM18/NOP/G3）｜**S6+A1** = S6 + A1。
> 姿势代号：**录** = 60p FULL 16:9 59.94p，不预览、AF-C 不半按、目标动、F1.8、10 s；**预** = 普通模式预览；**h0** = 装完 A/B 后立刻读（安装/触发窗，**不是录制窗**）。

---

## 0. 一页纸结论（先看这里）

1. **◆ 今天 60p 录制 main=0 不是“退步”，也不是“拔掉探针”造成的；它就是 S6+G3 这个栈自 12-16 23:33 以来的常态。** 同配置（S6+G3）干净录窗：`cg_read_h1` **1046/1046 = code2**、`fp_read_h1` **1178/1178 = code5**、`drv` B 窗 **1046 全 code2**；今天 obs5 录制窗 **307/312 = code2**、sfields 16:07 **378/383 = code2**。该栈唯一一次“有 main”是 23:33 首轮 **757 全 code1 + s98=5 锁**（弱 main/固定点）；之后凡采到 out80 的录窗（drv-B/fp/cg/今天）都是 0。今天和它们是同一簇。
2. **◆ 旧 `postgate` 的 main 100%（960/960）是另一个 regime，不是“同一条件换个探针”。** 它 = **S6（无 g3thr_100）** + **D58=4**（且覆盖图 `P+0x3188=0x01010101` 全命中、`S+B0=47728 > S+D0=42080`）；同配置 3 分钟后移动 AF 区（`postgate_read_after_af`，仍 D58=4）就掉到 **36.5%**。⇒ 100% 是“配置+AF区/覆盖”的高水位，不是配置常量。
3. **◆ 旧 `drv` 的 “main 30” 是 A 窗（装 B 批之前）计数，不是 10 s 录制窗。** `v95drv` 的 `s78=[30,0,1046,...]`；`gate=4184=4×1046`（6 轮精确经验律）⇒ **B 批之后 Y1=1046 全 code2、CALL=0**；30 main / code0 / B8=4 / CALL 29 都在 A 窗（◇强，u264/u265）。**不能拿 30 当“录制能出 main”的证据。**
4. **◆ 旧 `cg` 的 “main 0” 才是与今天同口径的干净录窗**：1046/1046 code2，**accept=0、pick_nn=0**、skip_score 81.9%、pick_null 5281、code5 1095、CALL=0。**直接因 = `0x380560` 无候选（stage B 无 valid 格）→ 码 2/5/6**，不是阈值/state 把 main 砍了。
5. **◆ 最强“反探针”证据在同一个 JSON 里**：`cg` 同轮 **h0**（装完 A/B 立即读，配置/探针/cave 完全相同）**Y1=133，s78 main=109（106 code0+3 code1）=82.0%，accept=3241、pick_nn=209**；h1−h0 录窗 **accept=0、pick_nn=0、main=0/1046**。`fp` 同轮 h0 **main 28/29=96.6%**（22 code0+6 code1，state0 100%、CALL=27）→ 录窗 **0/1178**。⇒ **同一配置、同一探针，只换“窗口/状态”，main 82–97% ↔ 0**。探针不是因（◇强）；也说明 **main 不要求 state∈1..6 / CALL**（h0/pd4 就是 state0 下 main）。
6. **◆ 半按不是因**：`sfields4`（今天，录制中多次半按）state 动了（1:18/2:24/3:13/4:8/6:14/8:14，活跃 77/472=16.3%），s78 仍只有 `2:339 / 6:80 / 5:53`，**main=0**。预览段 half-press → state 动 → main 有 34.3%（state≠0 时），但整窗只有 4.6%。⇒ **半按只能让 state 动/让已存在的候选被消费；候选 NULL 时半按也救不出 main。**
7. **◇ 今天与 postgate 的配置差 = 只有 `g3thr_100`**（两边都是 S6：SDM18+8E/NOP-1/NOP-2 都在；A1 两边都没有；postgate 多一个只读探针，今天无探针）。**条件差 = AF 区/覆盖**（postgate D58=4 / 覆盖全；今天 D58=2；drop D58=1→main 0；afzone D58=2→35.4%）。
8. **◇ g3thr_100 怎么把 main 弄没**：G3 150→100 后门槛几乎全过（cg `g3fail=0.37%`），放进来的低档元素在 v6/pathB 被丢：`patb 34.95% / v6fail 23.22% / nb7c 26.25%`，**accept=0** → 无候选 → main 0。对照 **30p golden（stock 150，同 v95cg）**：`g3fail 92.2%` 但 `accept 13.8% / pick_nn 839 / main 61.6%`。⇒ 不是“过门多就好”；**G3=100 放进来的是低质池，反而把有效候选挤成 0**（◇强）。
9. **◆ “eSM46 占比从旧 7.6–10% 掉到 0.4%”不是同一量。** 旧 7.6–10% 是 U7/678/680 的**帧/产数链**（h1v3=SDM10，eSM46，来自 f_entry）；今天 `cam+0x17E4`（消费侧 C drive_info）录窗=**42**（311/312），预览=**46**（1856/1856）。`30p_vs_60p` 已明说 42 来自 `cam+0x17E4`、46 来自 `f_entry`，**不同源**；两者不能相减当“暴跌”。**preview main 4.6% 的消费 eSM=46（SDM10 行）+ state 活跃；录窗是 eSM42/SDM18——不是同一路**（旧 U7 的预览 h1v3 源帧 34.8% 是另一个口径）。
10. **◇ “读数窗口/口径”至少解释了 4 个假差异**：① `drv` main 30 = A 窗；② `drop` 表面 main 0 但 Y1=868 里含前窗 31 拍（◇ 20 拍 main），真正的 out80 窗 837/837 全 code5；③ `cg` h0 main 82% vs 录窗 0；④ `S+0x78` 会被 re-arm 写成 6（不等于 out+0x80=6；“s78=6”是 no-main 的充分观测但不是 out80 直读）。另：今天 50 ms/20 Hz 采样（404 拍≈20.2 s），旧探针是每事件累计（960–1545/10 s）——**占比可比、绝对数不可比**。
11. **◇ 今天这个 regime 对号 = 旧 `cg` 干净窗 / `drv` B 窗（R2 重复候选）；加上 `sfields3` 的 R4（code6/s98=2，同一 no-main 簇的未起动初相）。** 不是 postgate（R1 main），不是 drop/fp（R3 code5+state8），不是 30p。**“对应旧轮哪个 regime” = cg 的 1046/1046 code2 + accept=0；不是 30 也不是 100。**
12. **◇ 要让 60p 录制出 main 的最小条件假设**：**同一 10 s 录窗内 `accept>0 ∧ pick_nn>0`（stage B ≥1 valid）且候选落区覆盖命中（D45 zone b2/b3≠0；D58∈{2,4}）→ out80∈{0,1}**。配置上最省的一刀 = **撤 g3thr_100（G3 回 150）+ 恢复 u152 的 AF 区（D58=4、覆盖全）**；若只想改一个变量，先撤 `g3thr_100`（用 v95cg，同 AF 区、同姿势，单变量一轮）。**判据**见 §4.2。
13. **○ 仍未证的**：g3thr_100 是不是“必要且充分”（没有同一 AF 区的 150 vs 100 A/B）；“分步热装+多次短录 / 预览残留” vs 旧“一次装齐→电源周期→单次 10 s 录”的影响（今天 16:03 之前多次短录，旧轮没有）；今天 D58=2 的覆盖图未直读；50 ms 采样会漏掉 <50 ms 的瞬时 main；探针的时序开销不能 100% 排除（但剂量-效应证据反对）。

---

## 1. 先钉口径：三张“对不上”的账

### 1.1 三个数字的真相（旧轮 main 100% / 30 / 0）

| 表面读数 | 文件 | 真实口径 | 判定 |
|---|---|---|---|
| **main 100%**（out80 main01=960/960） | `postgate_read_60p.json`（12-15 21:18） | S6（**无 g3thr_100**）、60p 录 10 s；D58=4、B8=1、S98=3、S+B0=47728、S+D0=42080、S+4=S+B0、P+3188=0x01010101；P5=959→P6=865（90.2% 主出口）→commit 94（9.8%） | **真·录窗 main**；同配置 3 min 后 `after_af`=1441/3948（36.5%）。**不是常量** |
| **main 30**（s78=[30,0,1046]） | `drv_read_60p_rec.json`（12-17 01:03） | Y1=1076 是 **A 窗 30 + B 窗 1046**；`gate=4184=4×1046` ⇒ B 后 Y1=1046 **全 code2**、CALL=0；30 main/code0/B8=4/CALL29 全在 A 窗 | **A/B 批窗口混计**（◇强）；**录窗 main=0** |
| **main 0**（1046/1046 code2） | `cg_read_h1.json`（12-17 12:57） | h1−h0 干净录窗；accept=0、pick_nn=0、skip_score 81.9%、pick_null=5281、code5=1095、CALL=0；state0=1046、B8=1、S98=3、s8c=5、s4c=0、sa4=0。**同轮 h0**：Y1=133、main 109/133=82.0%、accept=3241、pick_nn=209 | **真·录窗 main 0**；与今天同型 |
| **main 0**（1178/1178 code5） | `fp_read_h1.json`（12-17 11:11） | h1−h0；state8=843/1178=71.6%、state0=192、state1..6=143=CALL=commit；s98=3、B8=1、sa4=0、s4c=0；main_n=4712 是 `0x382144` **调用数**，不是 main 码 | R3（code5+state8）；**同轮 h0 main 28/29** |
| **main 0**（out80 837/837 code5） | `drop_read_60p_rec.json`（12-16 11:17） | S6；D58=1、B8 未采、S0=0、A4=0、S98=3、state 末=8、CALL=95（含前窗）；**Y1=868 含前窗 31 拍（◇其中 20 main）**；录窗 out80 837 全 5 | R3；**能出 main 的配置**（前窗 20 main）；D58=1 → 候选 NULL |
| **今天 main 0**（s78=6 404/404；obs5 2:307/312） | `daily_20261217_console_noprobe.md` + `pdmulti_60p_sfields3/obs5` | 无探针、S6+G3；sfields3：s98=2、B0=0x6745、D0≈B0（\|Δ\|≤5）、state0、B8=1；obs5 录窗：s98=3、D58=2、s78=2 307/312、state0、B8=1、eSM42；预览 eSM46→main 4.6%（state≠0 34.3%） | 与 **cg** 同簇；不是 postgate/drop |

> 三个数的关系：**100% 是“无 G3 + D58=4 + 覆盖全”的 postgate；30 是 drv A 窗（不是录窗）；0 是 cg/fp/drv-B 的录窗（S6+G3 下的常态）。今天落在“0”这一档，且与 cg 的字段签名一致。**

### 1.2 旧轮关键读数对照表（按时间；全部 JSON 直读）

> 口径：`out80/s78` 给出 **main / other / 6** 三类；`state` 给 0..8 直方图（没采写 `—`）；`CALL` 为 `0x389BE0` 计数；`结果` 为 JSON `verdict.conclusion`（缩写）。**“探针”列：写包名 = 有探针（只读），`无` = 无探针（今天表）；“半按”列：不半按=AF-C 不半按，“—”=未记录。**

| # | 轮次（文件） | 日期时间 | 配置 | 探针 | 姿势/半按 | D58 | B8 | S0 | S+A4 | S98 | state 直方图 | out80 / s78 分布 | CALL | 结果 |
|---:|---|---|---|---|---|---:|---:|---:|---:|---|---|---|---:|---|
| 1 | **pg60** `postgate_read_60p` | 12-15 21:18 | **S6** | v95postgate | 60p 录10s / 不半按 | **4** | **1** | — | — | 3 | — | **main 960/960=100%** | —（P5 959→P6 865，commit 94） | PD_CONSUMED |
| 2 | pgAF `postgate_read_after_af` | 12-15 21:21 | S6 | 同 boot 累计 | 录后 + 3 min 普通 AF 测试 | 4 | 1 | — | — | 3 | — | main 1441/3948=36.5% | — | PD_CONSUMED |
| 3 | ex60 `exit_read_60p` | 12-16 00:10 | S6+**A1** | v95exit | 预+录累计（口径○） | — | — | — | — | — | 末 0 | main_exit=0；commit 266/266=100%；x1_esm=42、T0=18 | — | COMMIT_PATH_ACTIVE |
| 4 | ex60-noA1 `exit_read_60p_preview_noA1` | 12-16 00:23 | S6 | v95exit | 预览 | — | — | — | — | — | 末 0 | main_exit=0；commit 432/432；x1_esm=42 | — | COMMIT_PATH_ACTIVE |
| 5 | conv `conv_read_60p_rec` | 12-16 07:38 | S6 | v95conv | 60p 录 | — | — | — | — | — | — | out_n=38；末 s78=5；main 0 | 38（100% commit） | K_LT_100_UNDERDRIVE |
| 6 | **drop60** `drop_read_60p_rec` | 12-16 11:17 | **S6** | v95drop | 60p 录10s / 不半按 | **1** | 未采（推1） | **0** | **0** | 3 | 末=8（直方图未采） | **5:837/837=100%**；main 0（Y1 868 前窗 31） | **95** | C3B_OUT80_OTHER_STATE_BAD |
| 7 | **drop30** `drop_read_30p` | 12-16 11:30 | **C30** | v95drop | 30p 预+录 | **1** | 未采（30p直读=1） | **1** | **1** | 3 | 末=0（直方图未采） | **main 415/538=77.1%**（0:310,1:105,4:23,5:100） | **288** | C2_W21_KILLED |
| 8 | **afzone** `drop_read_60p_afzone` | 12-16 12:12 | **S6** | v95drop | 60p 换AF区/多模式混录 | **2** | 未采 | **0** | **0** | 3 | 末=8 | **main 1274/3599=35.4%**；4:685,5:1635；2:5 | **1351** | C3B_OUT80_OTHER_STATE_BAD |
| 9 | pd2 `pd2_read_60p_rec` | 12-16 13:37 | S6 | v95pd2 | 60p 录（广域+动目标） | **2** | — | **1** | — | — | **[1001,0,0,6,12,0,10,0,8]** | out80 未采；末拍 main=1；s78 last=1 | — | 60P_PD2_SCORE_GATE |
| 10 | pd4 `pd4_read_60p_rec` | 12-16 17:52 | S6 | v95pd4 | 60p 录（60p 标签待核） | — | — | — | **1** | — | **[39,0,…]** | s78 main **30/39=76.9%**（0:24,1:6,4:1,5:8） | — | 60P_PD4_A_SOURCE_SPARSE |
| 11 | pb `pb_read_60p_rec` | 12-16 20:33 | S6 | v95pb | 60p 录 | — | — | — | 0 | — | — | out80 未采；score fail 主导 | — | 60P_PB_W_H_DEVIATION |
| 12 | mx `mx_read_60p_rec` | 12-16 21:09 | S6 | v95mx | 60p 录 | — | — | — | 0 | 3:1396 | — | main 32/1397=2.3%；5:1362(97.5%) | — | MX_ENTRY_COLLAPSE |
| 13 | nx `nx_read_60p_rec` | 12-16 22:16 | S6 | v95nx | 60p 录 | — | — | — | — | 3:1545 | — | **5:1545/1545=100%** | — | NX_MIXED |
| 14 | eep_v6 `eep_v6_nx_read_60p_rec` | 12-16 22:32 | S6（EEP 写已被电源周期回滚=基线） | v95nx | 60p 录 | — | — | — | — | 3:994 | — | **5:994/994=100%** | — | NX_G3_DOM |
| 15 | hc `nx_read_60p_highcontrast` | 12-16 22:47 | S6 | v95nx | 60p 录（高对比） | — | — | — | — | 3:1829 | — | 4:39；**5:1790/1829=97.9%** | — | NX_G3_DOM |
| 16 | v6gs `v6gate_skip_read_60p_rec` | 12-16 23:00 | S6 + v6gate NOP | v95nx | 60p 录 | — | — | — | — | 3:1122,4:26,5:3 | — | **main 1093/1151=95.0% 全 code1**；4:58 | — | NX_G3_DOM |
| 17 | **g3t100** `g3thr100_read_60p_rec` | 12-16 23:33 | **S6+G3** | v95nx | 60p 录 | — | 未采（反推≠4） | — | — | **5:752, 3:5** | — | **main 757/757=100% 全 code1** | 推 0（s98=5→w21=0） | NX_V6_DOM |
| 18 | s16 `s16_read_60p_rec` | 12-17 00:12 | S6+G3 | v95s16 | 60p 录 | — | 1（s8c=5 反推） | — | — | 末 0 | — | 快照 s78=6；S74 哨兵；sb0=sd0=10553 | — | S16_NONZERO_MAJOR |
| 19 | **drv** `drv_read_60p_rec` | 12-17 01:03 | **S6+G3** | v95drv | 60p 录 | 未采 | **4**（A 窗 CALL 快照） | — | 0 | 3:1195,2:10（n=1205，E390 口径） | **all 0（1076）** | s78 **[30,0,1046]**；A 窗 main30（code0）；**B 窗 1046 全 code2** | **29（A）/ 0（B）** | DRV_TARGET_OLD_H3 |
| 20 | c9 `c9_read_60p_rec` | 12-17 01:47 | S6+G3 | v95c9 | 60p 录 | — | — | — | — | — | — | out80 未采；ctx+560=9 生命周期 | **79** | C9_SEEN_AT_3773D4 |
| 21 | **fp** `fp_read_h1` | 12-17 11:11 | **S6+G3** | v95fp | 60p 录10s / 不半按 | — | **1** | — | **0** | 3:1178 | **[192,37,38,16,11,0,41,0,843]** | **5:1178/1178=100%** | **143**（commit=143） | FP_PATH_MIXED |
| 21b | fp h0 `fp_read_h0` | （装完读到） | S6+G3 | v95fp | 安装/触发窗 | — | — | — | — | 3:28,5:1 | all 0（29） | **main 28/29=96.6%**（22 code0, 6 code1） | 27 | （h0，不属录窗） |
| 22 | **cg** `cg_read_h1` | 12-17 12:57 | **S6+G3** | v95cg | 60p 录10s / 不半按 | 未采 | **1** | — | **0** | **3:1046** | **all 0（1046）** | **2:1046/1046=100%** | **0**（commit 0） | CG_CAND_NULL_CODE5 |
| 22b | cg h0 `cg_read_h0` | （装完读到） | S6+G3 | v95cg | 安装/触发窗 | 未采 | 1 | — | — | 3:128,5:5 | [110,0,0,0,6,8,0,9] | **main 109/133=82.0%**（106 code0+3 code1）；accept=3241, pick_nn=209 | 0 | （h0） |
| 23 | **cg30** `cg30_console_h1` | 12-17 15:22 | **C30** | v95cg | 30p 录10s / 不半按 | 未采 | **1** | — | 0:271,1:130 | 3:281,4:92,5:28 | **[317,13,9,18,14,27,0,3,0]** | **main 247/401=61.6%**（0:129,1:118,3:1,4:25,5:128） | **313**（commit 264） | CG_GATE_DOM |

**表注（◆/◇）**
- **B8 的来源不同**：cg/fp 的 `sb8` 是 Y1 站直采的 `S+B8` 直方图（1 全）；drv 的 `aB8=4` 只来自 A 窗最后一次 CALL 快照（不是全轮直方图）；drop/afzone 的 `b7c` 是 `cam+0xB7C`，**不是 S+B8**（drop `cam+B7C=1`、afzone `cam+B7C=1`），**不能当 B8**。pd2/pd4/pb/nx 等未直采 B8（—）。
- **D58 只在部分轮采到**：pg60/pgAF=4；drop60/drop30=1；afzone=2；pd2=2；今天录窗=2。cg/drv/fp/nx 等未采 D58（—），不要拿别的轮填。
- **state 只在 cg/fp/cg30/pd2/pd4/drv 直采**；drop/afzone 只有末拍 `y1_state=8`；其余未采（—）。
- **g3thr100 的 main 757 是“弱 main”**：`s78h=[0,757,0,0,0,0,0]` 全 **code1**（0.533×area 门），0 个 code0；s98=5 752/757 → w21=0 → CALL=0。v6gate_skip 的 95% main 也全 code1。**“main 计数回来了”≠“强 main/合焦”。**
- **v6gate_skip 的 NOP 生效性 U1 未决**（v6gate_result_analyze：gate 计数没动）；且 hc 轮 nb7c≈2,898 也没 main。**不能把 main 1093 归给 NOP**。
- **pd4 是录窗里 state0=39/39 且 main 30/39 的例子**（但也“60p 标签待核 u211”；A4=1→desc1→block1；score pass=0/fail=1128；0.533 门→code0/1）。→ **main 产出不要求 state∈1..6/CALL。**
- **ex60/c9/cg 的 `main_exit=0`**：ex60 是 100% commit；c9 只算 cmd9 生命周期。与 main 码不是同一口径。

### 1.3 今天（console 直读，无探针）读数表

> `pdmulti` = 50 ms 采样、`count=2200`、非探针累计；`mode` 为 `0x1_15C20BD0` 读值（0=预览、2=录制、4=过渡/停）；`eSM`=`cam+0x17E4`；`B8`=`S+0xB8`；`S+A4`=`S+0xA4`；`state`=`u32[0x1_15C88FE8]`。**404 拍 ≈ 20.2 s，不是 404 帧。**

| 段（文件） | 配置 | 探针 | 姿势 | n | D58 | D56 | B8 | 8C | S+A4 | S98 | state | s78 / out80 | eSM | 其他 |
|---|---|---:|---|---:|---:|---:|---|---:|---:|---|---|---|---|---|
| **sfields3** 16:56（不半按录） | S6+G3 | 无 | 60p 录 | 404 | 未采（同会话=2） | 未采（同会话=2） | **1:402** | **5:402** | 0:404 | **2:402** | **0:404** | **6:404=100%** | 42:398 | 6F0=2:398；S70/S74 哨兵；**B0=0x6745（402/404）；D0=0x6743–0x674a，253/402=0x6745，\|Δ\|≤5**；S38=0 |
| sfields 16:07（完整栈录） | S6+G3 | 无 | 60p 录 | 383 | — | — | — | — | 0:383 | 3:378 | — | **2:378（98.7%）**、6:5 | 42:381 | 6F0=2；S70/S74 哨兵；S38=0；B0=0x5b90 |
| **sfields4** 17:04（录中多次半按） | S6+G3 | 无 | 60p 录 + 半按 | 472 | **2:472** | **2:472** | 1:361 / 0:111 | 5:361 / 2:111 | 0:472 | 3:334 / 2:11 / 0:127 | [381,18,24,13,8,0,14,0,14] | **2:339 / 6:80 / 5:53**；main 0 | 42:470 | 活跃 1..6=77/472；state8=14 |
| **obs5 录** 17:24 | S6+G3 | 无 | 60p 录 | 312 | **2:259 / 7:53** | 2:312 | **1:312** | 5:312 | 0:312 | 3:308 / 2:4 | **0:312** | **2:307 / 6:5**；main 0 | 42:311 | B0≈D0=0x8a37/0x8a39；S38=16240；s24=2 |
| **obs5 预** 17:24 | S6+G3 | 无 | 60p 预览 | 1856 | **2:1856** | 2:1856 | 1:1441 / 0:415 | 5:1441 / 2:415 | 0:1824 / 1:32 | 2:1450 / 3:163 / 0:243 | [1620,16,111,0,9,15,65,0,20] | **6:1452 / 5:181 / 2:136 / 0:62 / 1:24 / 4:1** → **main 86=4.6%**（state≠0 时 81/236=**34.3%**） | **46:1856** | state active 236；main 时 S70/S74 有值 |
| obs5 过渡 | S6+G3 | 无 | mode=4 | 32 | 2:32 | 2:32 | 1:32 | 5:32 | 0:32 | 2:32 | 0:32 | 6:32 | 0:32 | 6F0=1 |
| sfields2 16:54（数据栈 only） | 361+T0+A0（无 SDM18/NOP/G3） | 无 | 60p 录 | 494 | — | — | **0:494** | **0:494** | 0:494 | **0:494** | 0:494 | **6:494** | 42:489 | 6F0=**1**:494；B0=D0=0；S38=0 |

**今天的关键数字（◆，来自 `daily_20261217_console_noprobe.md` §2 + 本表复算）**：
- 录（不半按）sfields3：s78=6 **404/404**、state=0、6F0=2、eSM=42、s98=2、B8=1、8C=5。
- 录中多次半按 sfields4：state 动（1/2/3/4/6/8），s78 只有 2:339 / 6:80 / 5:53 → **无 main**。
- 预览 obs5：eSM=46、state 动、s78 main 总 4.6%、state≠0 时 34.3%。
- 30p golden（`cg30_console_h1`，C30 + v95cg）：**main 61.6%**；Y1 401 / e390 475 / call 313 / commit 264 / s16 687；w27p 4,090,622；g3fail 92.2%（stock 150）；patb 0.01%；nb7c 5.58%；SCAN skip_score 85.7% / skip_u32 0.5% / **accept 13.8%（19,751）**；pick_nn 839 / pick_null 908 / code5 908。
- **今天“录不半按”不是单一形态**：sfields3=100% code6（R4），sfields 16:07 与 obs5 录=98%+ code2（R2）。**共同点只有“无 main”。**

---

## 2. 为什么旧轮有 main 100% / 30 / 0，今天录制 main 0

### 2.1 配置：今天 vs postgate 的差别只有 `g3thr_100`（◆）

| 项 | postgate（100%） | 今天（0%） | 是否差异 |
|---|---|---|---|
| 361 A/B、T0、A0 | 有 | 有 | 同 |
| SDM18+0x8E | 有 | 有 | 同 |
| NOP-1 @0x37DCE8、NOP-2 @0x38969C | 有 | 有 | 同 |
| **g3thr_100**（G3 150→100） | **无** | **有** | **不同（唯一代码 diff）** |
| A1 | 无 | 无 | 同 |
| 探针 | v95postgate（只读） | 无 | 不同（见 §2.5） |
| 姿势 | 60p 录 10 s，不半按 | 60p 录，不半按 | 同（累计口径/分步热装见 §2.4） |

**g3thr_100 是全局的**（`g3thr_impact_audit` ◆）：同一 `0x37B240` x4 构造器写 f0/f1 两个 G3 阈值；30p/静照也吃。它把 **`w16>100` 的低档元素**放进 PBLM 门。60p 实测后果（同一 v95nx 包）：
- 改前 stock 150（nx 22:16 / eep_v6 22:32 / hc 22:47 / v6gate_skip 23:00）：`g3fail 85.3–95.5% w27p`，`nb7c 0.01–0.51% w27p`，main 0（code5 主导；v6gate_skip 例外见下）。
- 改后 100（g3thr100 23:33）：`g3fail 0.08%`，`nb7c 25.58%`，`patb 21.36%`，`v6fail 35.06%`；**main 757 全 code1（弱）**、`u32 valid 27.3%`、`s98=5 99.3%` → `w21=0` → CALL=0（锁定）。
- cg 干净窗（S6+G3, v95cg）：`g3fail 0.37% / patb 34.95% / v6fail 23.22% / nb7c 26.25%` → **accept=0、pick_nn=0** → main 0。
- 30p golden（C30, stock 150, v95cg）：`g3fail 92.2% / patb 0.01% / v6fail 1.87% / nb7c 5.58%` → **accept 13.8%、pick_nn 839、main 61.6%**。通过率口径：**cg 的 g3p/w27p=99.63%（482,701/484,480），30p golden 只有 7.79%（318,719/4,090,622）**；G3=100 的“通过率”高了 12.8×，但 accept/main 反而 0。

**◇结论**：G3=100 并没有“多出好候选”，而是**把低档池（w16 100–149）放进来 → 在 v6/pathB 被丢/变成弱候选 → stage B accept 归零**；同时把 s98 推到 5 锁死。**这是今天与 postgate 之间唯一可指认的配置因**（但 A/B 单变量尚未做，见 §4.2）。

### 2.2 条件：AF 区/覆盖 shape（D58）与候选落区（◆/◇）

- **D58 是 AF 区 shape 的输出**（`0x385CE0`，`afzone_cmd_cov` ◆）：D58=4 ⇔ `(mode=1, lens_info+0xB0=0x14)`；D58=2 ⇔ `(mode=1, lens_info+0xB0∉{0x12,0x14})`；D58=1 ⇔ `(mode=0, lens_info+0xB0=0x11)`。**D58 不是纯菜单枚举，也混了 lens 状态**（○ 未直采 mode/lens）。
- 观测：**D58=4 → postgate 100%（覆盖全，P+3188=0x01010101）**；同配置 3 min 后移动 AF 区（仍 D58=4）→ **36.5%**（覆盖变差 P+3188=0）；**D58=2 → afzone 35.4%**（部分覆盖）；**D58=1 → drop 0%（code5 100%）**；**30p D58=1 → 77.1%**（同为 shape1，但 30p SDM1 每帧有候选 → 说明 D58 不是唯一）。
- 今天 D58=2（与 afzone 同）但 main 0 —— 与 afzone 的差别是 **g3thr_100**（afzone 是 S6，无 G3）。⇒ **“D58=2 + 无 G3”有 35%；“D58=2 + G3=100”是 0%**（◇，跨轮但同探针/同姿势）。**AF 区/覆盖是乘数，不是开关。**
- `other5_state8` 的 4 层解释（◆ 写者 + ◇ 归因）：码 5 来自 ①`D[zone].b2==0 ∨ b3==0`（区标志，直接写 5）；②`0x380560` 返回 NULL 且二次 9×5 窗未救回（`0x381904`）→ 保留 5。drop 的 837 全 5 且 D3=0 ⇒ 来自 ②（无候选）。`0x381D90` 码 2/4/5/6 的写点各不相同（`0x380E5C` / `0x381990` / `0x381904` / `0x381E4C` 入口），**不能用“其他码”概括**。

### 2.3 状态相位：同一配置，轮间/窗间摆（◆ 读数 + ◇ 因）

同配置 S6+G3，不同轮的“相位指纹”：
| 轮 | out80 | state | s98 | B8 | S74/B0/D0 | CALL | 备注 |
|---|---|---|---|---|---|---|---|
| g3thr100（23:33） | main 757 全 code1 | — | **5:752** | 推≠4 | 10553/10553/10554 | 推 0 | s98=5 锁；B0≈D0 固定点 |
| fp（11:11） | code5 1178 | **8:843（71.6%）** | 3 | 1 | B0=40233,D0=40014（h1） | 143 | other5→state8 自锁 |
| cg（12:57） | code2 1046 | **0:1046** | 3 | 1 | — | 0 | D2 杀 w21 |
| 今天 sfields3 | code6 404 | 0:404 | **2** | 1 | B0=0x6745、D0≈B0（\|Δ\|≤5） | — | 未起动/R4 |
| 今天 obs5 录 | code2 307 | 0:312 | 3 | 1 | B0≈D0=0x8a37 | — | R2 |

- **B8=1 vs 4**：`B8=4 ⇔ cam+0x9EC≠0`（◆ 静态，`round_diff_audit`）；B8=4 行 `S+8C=−1` ⇒ `S98` 永远到不了 5（停在 3，才有 CALL）→ drv A 窗 main30 全 code0/CALL29 即此；B8=1 行 `S+8C=5` ⇒ `S+4C` 满 5 后进 s98=5 → w21=0，g3thr100 的 757 main 锁死。**B8 是每拍 E390 参数覆写（`0x389484`），不是配置固定值。**
- **state8 自锁**：`S78=5 ∧ state=8` → `0x38483c` 直接返回不进入计数/复位（`other5_state8` ◆）；所以 fp/drop 的 state8 与 code5 相互维持。**今天 sfields3 是 state0+s98=2，不是 state8 锁**；obs5 也是 state0。**⇒ 今天不是“state8 锁死”，而是“候选 NULL 后无事可做”。**
- **同一配置下 g3thr100 757 main ↔ cg 0 main ↔ fp code5 ↔ today code2/6**，探针剂量差 2000×、结果不跟剂量走（`round_diff_audit` §0、`main_earlyexit` §0.7）→ **◇强：轮间“状态+输入”而不是“阈值参数”**。

### 2.4 读数窗口/口径（◆ 多例，最容易被误读成“差异”）

1. **A/B 批窗口**：`drv` 的 main30 = A 窗；B 窗 1046 code2/CALL0（`window_rebuild` ◇强）。`cmdh9=0` 不是 bug。
2. **前窗**：`drop` Y1=868 含前窗 31 拍；out80 录窗 837 全 5；◇ 前窗 20 main 不能算录窗（`other5_state8` §0-1）。
3. **h0 安装/触发窗**：`cg` h0 main 109/133=82.0%（accept 3241/pick_nn 209）vs h1 录窗 0/1046；`fp` h0 main 28/29=96.6% vs 录窗 0/1178。**同配置同探针，只换窗口**。→ main 是否出现由“窗口里的候选状态”决定。
4. **S+0x78 ≠ out+0x80（逐拍恒等）**：`S+0x78` 有 4 个写者（out80、入口哨兵、re-arm 写 6、ret1），`exit` 的 `x7_s78=6` 是上一拍/re-arm 哨兵（`30p_vs_60p` §1.2-14）；今天 sfields3 的 `s78=6` 可能是 out80=6 或 re-arm 覆写，**未同拍读 out+0x80**；但“无 main”结论不变。**不要把 s78=6 一律叫“out80=6”**。
5. **eSM46 占比**：旧 7.6–10% 是 U7/678/680 的帧/产数链；今天 0.4% 是 `cam+0x17E4` 50ms 轮询；两者不同源（`30p_vs_60p` §1.1/§1.2）。**ex60/ex60-noA1 的 X1 也直读 cam+17E4=42**（与今天录窗同）。**prov 的 f_entry eSM46 35.0%** 才是产数链口径。**不是“eSM46 暴跌”，是口径混用。**
6. **采样率**：今天 20 Hz（50 ms）；旧探针是 per-event 计数（cg 1046 Y1/10 s ≈ 105/s，fp 1178/10 s，drv 1076）。**绝对数不可比（404 拍≠404 帧）**；占比可比。50 ms 采样也可能漏掉 <50 ms 的 main 瞬时（○，不能 100% 排除）；但 S78 是持久字段，404/404 全 6 已足够说“这个窗没有可观测 main”。
7. **main_n=4712 是调用数不是 main 码**（fp）：真 main 码=0；别把 4×Y1 当 main 帧数（`main_earlyexit`）。

### 2.5 探针：证据反对（◇强，○不能 100% 排除时序）

- 同一 `v95nx` 包连续 5 轮（22:16–23:33）只差场景/状态：s98=3 四轮、s98=5 一轮；同一 config S6+G3 的 g3thr100 757 main vs cg 0 main vs fp 0 main vs today 0。**结果不跟探针量走**（hook 命中 953 → 2.03×10^6 差 2000×，`round_diff_audit`）。
- `drv` 的 7 站约 1.6×10^4 次/10 s 只读；`fp` 12 站约 1.0×10^4 次；仍 main 0；**今天完全无探针，main 0**。30p golden（有 v95cg 探针）main 61.6%。
- 6 个同配置 S6+G3 轮（g3thr100/s16/drv/c9/fp/cg）里，**每一轮的 cave/hook 都是重放 stock + 只写洞**，无一处 flags/clobber 改条件（`round_diff_audit` §3）。
- **○ 唯一保留**：hook 的 `dc civac + dsb ish` 时序开销可能拖慢每帧 → 相位/轮间差异；但无法解释 g3thr100 轮 757 main 与 cg 0 main 的差异（剂量与结果反向/不相关）；且今天无探针也是 0。
- **⇒ 探针不是“旧轮有 main、今天没有”的原因。**

### 2.6 已排除 / 不该再当主因的

| 候选 | 结论 | 证据 |
|---|---|---|
| 半按/AF 触发 | **排除**（不是充分条件） | sfields4：录中多次半按→state 动 1..6/8、s78 仍 2/6/5、main 0；预览 half-press→main 34.3% 只因已有候选 |
| AF 区完全无关 | **不成立**：AF 区/覆盖是乘数 | D58 4→100%、2→35%、1→0%；after_af 同 D58=4 移区后 36.5% |
| “eSM46 暴跌” | **口径混用** | 见 §2.4-5；旧 7.6–10% 是产数链；今天 `cam+17E4` 消费侧 42 |
| 探针 | **排除（◇强）** | §2.5 |
| A1 | **无关** | postgate（100%）与今天（0%）都无 A1；A1 只在 ex60 轮 |
| NOP-1/2 / SDM18+8E | **不是差异**（两边都有） | 配置表 §2.1 |
| g3thr_100 | **最可能的配置因（◇强，单变量 A/B ○）** | §2.1、§5 |
| “drv 的 30 main” | **窗口假象** | §1.1、§2.4-1 |
| “drop main 0” | 录窗 0，但前窗 ◇20 main | §1.1、§2.4-2 |
| “state 必须活跃/CALL” | **不成立**：main 产出不要求 | pd4 state0 100% main 30/39；cg h0 main 109/133 state0 110/133、CALL=0 |
| 场景/目标（动/静、对比度） | **未单变量；不能排除** | 同配置轮间翻（hc 高对比仍 0；postgate→after_af 仅移 AF 区就 100→36.5%）；场景与覆盖/候选混在一起 |
| 是否连续录/分步热装 | **未控（○，H5）** | 今天=分步装+多次短录；旧轮=一次装齐→电源周期→单次 10 s 录；cg h0（刚装完触发）main 82% vs 录窗 0 → 相位/窗口效应确实存在，但不能直接归到“连续录” |

---

## 3. 观测到的 4 种 regime 及判别字段

> **先读 `out+0x80`（或 Y1 站 `S+0x78`），再读 state/S98/B8/s70-s74/CALL/accept**。下面 4 种是**输出码级**的互斥 regime；`s98=5` 的弱 main 锁（R0）单列为 R1 的退化亚态，避免与“真正强 main”混淆。

### 3.1 Regime 判别表

| Regime | out80/S78 终码 | 代表读数（占比） | state | S98 | B8 | D58/覆盖 | 其它硬指纹 | 物理含义（◆/◇） |
|---|---|---|---|---|---|---|---|---|
| **R1 main** | **0/1**（0=强、1=弱） | pg60 **100%**；afzone 35.4%；cg30 61.6%；obs5 预览 4.6%（state≠0 34.3%）；pd4 76.9% | 1..6 **或 0**（pd4 0:39；cg h0 0:110/133） | 3（有 4/5 混合=30p） | 1 | **4**（postgate）或 **2**（afzone）；覆盖命中（P+3188≠0；D45 b2/b3≠0） | **accept>0 ∧ pick_nn>0**；S70/S74 非哨兵；`S+B0≠S+D0`（postgate +5648）；CALL>0（30p 313, afzone 1351） | `0x380560` 返回非 NULL → 0x381D90 评分过门 → main 码 |
| **R2 code2（重复候选）** | **2** | cg **1046/1046=100%**；drv B 窗 1046/1046；sfields 16:07 378/383=98.7%；obs5 录 307/312=98.4% | **0**（100%） | **3** | **1**（cg/fp）或 **4**（drv A） | 未采（cg）；今天=2；覆盖未证 | s8c=5；s4c=0；sa4=0；S70/S74 哨兵；**CALL=0**；**accept=0、pick_nn=0**、skip_score 81.9%、pick_null 5281 | `0x37F420` 返回同指针 → `0x380E5C` 写 2 → other → `state=0` 被 D2 杀 w21 → 不 CALL |
| **R3 code5 + state8** | **5** | drop **837/837=100%**；fp **1178/1178=100%**；nx/eep 100%；hc 97.9%；conv | **8**（fp 843/1178=71.6%；drop 末=8）；state0 余 | **3** | **1** | **1**（drop）；覆盖不命中 | S74 哨兵；CALL 12%（fp 143/1178、drop 95/868≈10.9% 含前窗）；commit=call；state∈1..6 拍=call=143 | `0x380560` 无候选（或区 b2/b3=0）→ `0x381904` 写 5 → state8 自锁（S78=5 ∧ state8）；CALL 仅来自 other 状态机 |
| **R4 code6（无结果/空转）** | **6** | 今天 sfields3 **404/404=100%**；obs5 录开头 5/312；obs5 过渡 32/32 | **0** | **2** | **1** | 2（今天） | **B0=0x6745、D0≈B0（253/402 相等，\|Δ\|≤5）**；S38=0；S70/S74 哨兵；6F0=2；eSM42；S+A4=0 | 未起动/被 re-arm 清回 6 的空转初相；D56 在 sfields3 未采（同会话 sfields4/obs5 D56=2；若同，不是 D56=0 强制 6 那条） |
| **R0 弱 main 锁（R1 亚态）** | **1 only** | g3thr100 **757/757**；v6gate_skip 1093/1151=95% | 未采/推非4 | **5:752/757（99.3%）**（v6gate：3 主导） | 未采（推≠4） | — | S74=B0=10553、D0=10554（−1）；**CALL=0**；无 code0；u32 valid 27.3%（g3thr） | 0.533×area 弱 main → S74→B0≈D0 → S98=5 → w21=0 锁死（“固定点”，不等于合焦） |

### 3.2 怎么一眼判（判别顺序）

1. **先看 out80/S78**：0/1→R1（若全 1 且 s98=5、CALL0→R0）；2→R2；5→R3；6→R4。
2. **R1 判别**：`accept>0 ∧ pick_nn>0` + `S70/S74` 非哨兵 + `S+B0≠S+D0`；再看 `code0/code1` 比例（code0 强 main；code1 弱 main→查是否 g3thr100）。
3. **R2 判别**：`state=0 100%` + `S98=3` + `S70/S74` 哨兵 + `CALL=0` + `s8c=5/s4c=0/sa4=0`；**去查 accept/pick_nn（应为 0）**。
4. **R3 判别**：`S78=5` + `state8`（或末拍 8）+ D58=1 + `CALL>0` 但 main≈0 + commit=call；**不要看 CALL>0 就以为有 main**。
5. **R4 判别**：`S78=6` + `S98=2` + `B0≈D0`（\|Δ\|≤5，253/402 相等） + `S38=0` + state0 + `6F0=2`/eSM42；**是 R2 同簇的未起动相**（先有 R4 再进 R2/R3）。
6. **判别不要用的**：`CALL>0`（R3 也有）、`state∈1..6`（R1/R2/H0 可 state0）、`eSM46 占比`（口径混）、`B8`（轮内会变）、`D58`（AF区+lens 混合）、`main_n`（fp 的是调用数）。

### 3.3 今天这个 regime 对号

- **今天 obs5 录 / sfields 16:07 = R2**：`state=0`、`S98=3`、`B8=1`、`D58=2`、s78=2（98.4%）、`CALL=0`、`S70/S74` 哨兵 → **与 cg（1046/1046 code2，accept=0/pick_nn=0/CALL=0）同签名**；与 drv B 窗（1046 code2/CALL0）同。
- **今天 sfields3（不半按）= R4**：`S78=6`、`S98=2`、`B0≈D0`（\|Δ\|≤5）、`S38=0`、state0 → **同一 no-main 簇的未起动初相**；不是独立新病。进入 R2 只需 AF 状态机跑起来（s98 2→3、S38 0→16240）；sfields4（半按）就是 R2+R3+R4 混合（2:339/6:80/5:53）。
- **今天的预览 = eSM46/SDM10 的 R1 弱态**（main 4.6%，state≠0 34.3%）——与录窗 eSM42/SDM18 不是同一路；不要拿预览 main 反推录窗应该 main。
- **不是** postgate 的 R1（D58=4/覆盖全/无G3），**不是** drop/fp 的 R3（D58=1/state8），**不是** 30p golden。
- **一句话**：**今天 = 旧 `cg` 干净窗的 R2（+ 同簇 R4 初相）。旧 `drv` 的 30 是 A 窗；旧 `postgate` 的 100 是 R1 的另一配置/条件。**

---

## 4. 让 60p 录制出 main 的“最小条件”假设 + 可验证判据

### 4.1 假设（按优先级；每条都可证伪）

**H1（候选准入，最小/最硬）**：同一 10 s 录窗内 **`accept>0 ∧ pick_nn>0`（stage B ≥1 个 valid 格，`0x380560` 返回非 NULL）且候选落在当前 AF 区覆盖内（`D45 zone b2/b3≠0`，`D58∈{2,4}`）→ `out+0x80∈{0,1}`**。
- 依据：cg 同轮 h0 `accept=3241/pick_nn=209` → main 109/133=82.0%；h1 录窗 `accept=0/pick_nn=0` → main 0/1046（◆，同配置同探针）。fp h0 main 28/29（state0 100%、CALL=27）→ 录窗 0/1178。30p golden `accept=19751/pick_nn=839` → main 61.6%。pd4 state0 100% 仍 main 30/39（→ main 不要求 CALL/state）。
- **若成立**：任一让 `accept>0` 的改动都会出 main（哪怕 code1 弱 main）；`accept=0` 时任何“阈值/state/半按”都不会出 main。
- **可证伪判据**：同窗 `accept>0 ∧ pick_nn>0` 却 main=0 → 查 `0x381990` code4（score<0.533×area）或 `found/0x381080`（主路 s16 未 fill）；若 `accept=0` 且 `skip_score>80%` → 卡在 stage B/s16（D 路 vs 主路），不是评分门。

**H2（配置最小刀：撤 g3thr_100）**：**撤 g3thr_100（G3 回 stock 150）**，把 `w16` 100–149 的低档元素挡回去；预期 60p 录窗从 `g3fail 0.37% / patb 34.95% / accept 0` 回到 stock 150 的 `g3fail ~90% / patb ~0%`，`accept>0` 从而 main>0。
- 依据：唯一配置 diff（§2.1）；30p golden stock150 的 `accept 13.8%/main 61.6%` vs cg G3=100 的 `accept 0/main 0`；g3thr100 轮 main 757 全 code1 + s98=5 锁（“弱 main/固定点”，非真合焦）。
- **可证伪判据**：同 AF 区/同姿势/同 v95cg：**A 臂 stock150** vs **B 臂 G3=100**。A 臂 `accept>0 ∧ main>0` 且 B 臂 `accept=0/main=0` → 证；A 臂仍 `accept=0` → g3thr 不是主因，转 H3。

**H3（条件乘数：恢复 u152 的 AF 区/覆盖）**：**恢复 postgate 的 D58=4 + 覆盖全**（`P+0x3188=0x01010101`、`D45 b0=15`、`S+B0−S+D0=+5648`）→ main 回。
- 依据：postgate D58=4/覆盖全 100%；同 D58=4 移区后 36.5%；afzone D58=2 部分覆盖 35.4%；drop D58=1 0%；30p D58=1 77.1%（说明还需 30p 每帧 SDM1 的候选源）。
- 判据：同 config 下，D58=4 + `P+0x3188` 覆盖全 → main>0；D58=1 → main 0（code5）；D58=2 → 0–35% 看覆盖。
- **与 H2 的关系**：今天 D58=2（非 postgate 的 4），所以“撤 G3”未必够；两项各是独立乘数，建议先 H2 单变量（同 AF 区），再 H3 单变量（同 G3 状态）。

**H4（源帧占比：h1v3 7.6–10% → 提高）**：60p 录窗的 h1v3 源帧（eSM46→T0[46]=10→SDM10，f_entry 口径）只有 **7.6–10%**（≈4.6–6 Hz），preview 34.8%、30p 每帧 SDM1；若把源帧占比提上去（或让 fill/PD 走 eSM46 行），候选/accept/main 按比例↑。
- 依据：h1v3_final_scope（PD 产品来自 eSM46/SDM10，eSM42/SDM18 h2v2 无 PD）；30p 每帧 SDM1→main 61.6%；预览 34.8%→main 4.6%（state≠0 34.3%）。
- 判据：`f_entry` 的 eSM46/SDM10 占比 ↑ 与 `accept/pick_nn` ↑ 同向；若占比不变而 accept 变 → 不是源帧量（查 stage B 4 条件 invalid）。

**H5（今天特有、未控；○）**：今天采用**分步热装 + 每步短录**（361→录→T0→录→A0→录→+SDM18/NOP1/2/G3→录），旧轮是“一枪装齐→电源周期→单次 10 s 录”。多次短录/预览残留/热 icache flush 可能让状态机停在 R4/R2 相位（s98=2/3、state0）；旧轮 h0 也证明“刚装完触发窗”有 main。
- 判据：**同配置（S6+G3）做“一次装齐→电源周期→单次 10 s 录（不预览不半按）”**，看 main 是否 >0；或对同一 boot 的“录前预览/多次短录”做 A/B。
- 注意：此项与 H2 可同一轮做（先单变量 H2，别叠加）。

### 4.2 最小验证表（一次一条变量；判据先写）

| # | 变量（单变量） | 固定 | 成功判据（◆） | 失败/反证 |
|---:|---|---|---|---|
| V1 | **撤 g3thr_100**（S6+G3 → S6，G3=150） | 今天同一 AF 区（D58=2）、60p 录 10 s、v95cg（或 console 直读同字段） | **`accept>0` ∧ `pick_nn>0` ∧ out80 main≥1**（目标 ≥30%）；`g3fail≈90%`（stock 150）；`patb` 从 35% 掉到 ~0 | `accept=0` 仍 → 不是 G3，转 V2/H3；若只有 code1 弱 main → 查 `u32 valid`/`s98=5` |
| V2 | **恢复 u152 AF 区**（D58=4 + 覆盖全） | S6（无 G3），60p 录 10 s，v95cg | D58=4、`P+3188=0x01010101`、main ≥30%（对照 postgate 100%） | 仍 0 → 无候选/源帧（H4）或 H5 |
| V3 | **一次装齐→电源周期→单次 10 s 录**（不分步热装/不预览） | 今天 S6+G3、D58=2 | main>0 → H5 成立（分步/残留是条件） | 仍 0 → H5 排除 |
| V4 | **同 boot 读前/后窗**（h0 vs 录窗） | S6+G3，v95cg | h0 `accept=3241/pick_nn=209`、main 82%（复现 cg）；录窗 0 | 若 h0 也 0 → 候选源问题比窗口更根本 |
| V5 | **只加半按/只改 state**（已试） | S6+G3 | **已在 sfields4 证伪**：state 动但 main 0 | 不再投 |

**目标判据（出 main 之后先看这三项，不要看 CALL 就当成功）**：
- `S78∈{0,1}`、`S70/S74` 非哨兵、`S+B0≠S+D0`（postgate +5648；**B0≈D0（\|Δ\|很小，<10）是空转**）；
- **`code0`（强 main）计数 >0**（只有 code1 = 弱 main；g3thr100 的 757 全 code1 是反例）；
- `accept>0`、`pick_nn>0`、`u32 valid`（stage B）>0；
- 若要“合焦”：还需 state∈1..6 → CALL>0 → commit、D0 单调、残差 |B0−D0| 进入门限且不是 state8 自锁（R3 的 CALL>0 是假象）。

---

## 5. 仍未知 / 不要过度解读（○）

1. **g3thr_100 的因果强度**：没有“同 AF 区/同场景、150 vs 100”的 A/B；跨轮证据只到 ◇强。30p golden 是 C30+stock150（没有 30p+G3 的对照），不能直接当 60p 的 A/B。
2. **AF 区/覆盖的直读**：今天没采 `D45 b2/b3`、`P+0x3188`、`mode`、`lens+B0/2BC`、`S+A4`（只采到 A4=0）；D58=2 只说明 `(mode=1, lens+B0∉{0x12,0x14})`，**“D58=2 就等价 afzone”不成立**（afzone 也是 D58=2 但覆盖只部分）。
3. **B8 在今天的值**：sfields3/sfields4/obs5 均为 B8=1（直读）；但 drv A 窗 B8=4、g3thr100 轮反推≠4。B8 是每拍变量，今天没有 B8 直方图与 9EC 直读（只有 6F0=2）。
4. **state=0 的“不 CALL”**：今天录窗 state0 持续；但 state0 下 main 也能出（pd4/cg h0）。**不要用“state0 → 没有 main”**；state0 只解释“不消费/CALL=0”。
5. **50 ms 采样**：会漏 <50 ms 的瞬时 main / D58=7 小段；若需定论，应用 v95cg/console 逐事件/短间隔采样，或同拍读 `out+0x80` 与 `S+0x78`。
6. **“分步热装/多次短录/预览残留”** 的影响未控（H5）；今天 16:03 之前多次短录、预览段 eSM46 活跃，可能改变进入录窗时的状态机相位（s98/state/B8）。另：**16:07 `sfields` 轮的 g3thr_100 是否已装入没有逐条 log**（本表按 daily/lead 的 A 配置=S6+G3 归并）；若当时未装 G3 而仍 code2 无 main，反而加强“相位/输入”一说。
7. **eSM46 占比**：旧 7.6–10% 的原始测量站/分母未在本轮重算（U7/678/680）；只能说“不同源/不同口径”，不能断言产数链份额没变。
8. **drop 前窗 20 main / drv A 窗 30 main** 是 ◇（由 gate=4×Y1、Y1 分桶推）；要变 ◆ 需 h0/h1 分窗读数（下一轮 v95cg 已自带 h0）——**today's console 无 h0**，这是今天读数的一个方法学弱点。
9. **不要**把“g3thr100 的 757 main”/“v6gate_skip 的 1093 main”当“main 回来了且正常”：前者全 code1 + s98=5 锁 + CALL0；后者 NOP 生效性 U1 未决、hc 同 valid 不 main。**main 计数必须和 code0/code1、s98/state、CALL/commit、B0−D0 一起读。**

---

## 6. 数据来源 / 复算（可重跑）

- **今天**：`daily_20261217_console_noprobe.md`（§2.3–2.6）、`pdmulti_60p_sfields3.txt`（16:56 录，404 拍）、`pdmulti_60p_sfields4.txt`（17:04 录+半按，472 拍）、`pdmulti_60p_obs5.txt`（17:24 预 1856 + 录 312）、`pdmulti_60p_sfields.txt`（16:07，383 拍）、`pdmulti_60p_sfields2.txt`（16:54 数据栈 only，494 拍）。
- **旧 JSON（本表用到）**：`postgate_read_60p.json`、`postgate_read_after_af.json`、`exit_read_60p.json`、`exit_read_60p_preview_noA1.json`、`conv_read_60p_rec.json`、`drop_read_60p_rec.json`、`drop_read_30p.json`、`drop_read_60p_afzone.json`、`pd2_read_60p_rec.json`、`pd4_read_60p_rec.json`、`pb_read_60p_rec.json`、`mx_read_60p_rec.json`、`nx_read_60p_rec.json`、`eep_v6_nx_read_60p_rec.json`、`nx_read_60p_highcontrast.json`、`v6gate_skip_read_60p_rec.json`、`g3thr100_read_60p_rec.json`、`s16_read_60p_rec.json`、`drv_read_60p_rec.json`、`c9_read_60p_rec.json`、`fp_read_h0/h1.json`、`cg_read_h0/h1.json`、`cg30_console_h0/h1.json`。
- **关键复算公式**（`cg` 干净窗 = h1−h0；`y1_n`=Σs78h；`main`=out80_0+out80_1 或 s78h_0+s78h_1）：
  - cg：`1046/1046=100% code2`；`accept=0`（delta），`pick_nn=0`，`skip_score 379796/463774=81.9%`，`skip_u32 18.1%`。
  - cg h0：main `(106+3)/133=82.0%`；accept 3241、pick_nn 209。
  - fp：main 码 0；`state8 843/1178=71.6%`；`state1..6=143=CALL=commit`；`main_n=4712=4×1178`（调用）。
  - cg30：main `(129+118)/401=61.6%`；`accept 19751/143130=13.8%`；`g3fail (4090622−318719)/4090622=92.2%`。
  - postgate：`out80 main01 960/960`；P5 959、P6 865、commit 94（后两来自 `30p_vs_60p`/`decompile_deep2`）。
  - drop：out80 `5:837/837`；Y1 868（含前窗 31）；CALL 95。
  - drv：`s78=[30,0,1046,0,0,0,0]`；`gate=4184=4×1046` → B 窗 Y1=1046 全 code2、CALL0（◇强）。
  - today sfields3：`6:404/404`；`s98=2:402`；`B8=1:402`；`B0=0x6745`、`D0≈B0（253/402 相等，|Δ|≤5）`；`state0=404`。
  - today obs5 录：`2:307/6:5`；`s98 3:308/2:4`；`B8=1:312`；`D58 2:259/7:53`；`state0:312`。
- **文档依据**：`30p_vs_60p.md`（旧轮/口径/commit/90.2%）、`30p_vs_fp.md`（fp/30p 对照/state8/口径）、`h1v3_final_scope.md`（eSM42 vs 46、h1v3 7.6–10%）、`other5_state8.md`（code5/state8、drop 前窗 31）、`round_diff_audit.md`（B8/9EC、四轮同配置、探针排除）、`window_rebuild.md`（drv A/B 窗）、`main_earlyexit.md`（fp 4712→2、s16=D 路）、`g3thr_impact_audit.md`（G3 全局/影响）、`afzone_cmd_cov.md`（D58 反推/四 regime 原话）、`HANDOVER_20261217_1345.md`（A/B 窗混计/当前状态）。

> **一句话总账**：**旧 `postgate` 的 100% = S6（无 g3thr_100）+ D58=4/覆盖全的 R1；旧 `drv` 的 30 = A 窗计数、录窗实为 0；旧 `cg` 的 0 = 录窗真 0（accept=0）。今天无探针、S6+G3 的 main 0 = cg 的 R2（+ 同簇 R4），不是配置退步/不是探针；最可能的第一因是 g3thr_100 把候选池拉低（accept=0），第二因是 AF 区/覆盖（D58=2 而非 4）。下一枪：同 AF 区单变量撤 g3thr_100，用 v95cg 读 `accept/pick_nn/main(code0/code1)/state/s98`。**
