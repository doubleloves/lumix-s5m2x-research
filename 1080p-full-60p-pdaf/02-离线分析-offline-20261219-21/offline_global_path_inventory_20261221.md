# 全局候选路径盘点（离线）— 2026-12-21 00:55–01:20

> 只读离线：读 `work/round11/` 全量（225 份 offline + 主文档 + 上机数据 + 00:53–01:02 新报告（huaping/reboot））；未连相机、未写任何其它文件。
> 扫法：6 份主纲（`PATH_FULL_60P` / `PDAF_MASTER_SUMMARY` / `PDAF_TEST_PROCESS_CONCLUSIONS` / `PHASE_REPORT` / `WIN_CONFIG` / `AF_PRINCIPLE_FINAL_V3`）＋全部 offline 的 未试/未打/未验/待试/候选/下一枪/备选/不投/X/10/可行 命中行＋全部 `20261219`/`20261220`/`20261221` 新件（含 `offline_huaping_cause_20261221` 00:58）。
> 目标：**S5M2X「图像区域=FULL · 1920×1080 59.94p · 真 PDAF（合焦+满幅+追焦）」**。**未达成**。
> 口径：**◆** 直读/逐指令/实测 ｜ **◇** 强推断 ｜ **○** 未试/未证 ｜ **✗** 已否。
> **状态截至 00:56–01:07**：S9 #19 **v2 全量**已打（00:48–49）→ 切 FULL 60p 正常、**按 REC 才花屏+报错**；随后 **v2 去 hooks** → 切 60p 即 **震动+黑屏+重启**（未到 REC）→ 相机重启、DRAM 清空回 stock；**K1 正在准备/开打**（00:56）；**N3 从未按过 REC**；K1/eSM58/T0[42]=10+A7/N1b 同光圈复测/第二消费者 NOP **均未打**（lead 00:56 确认）。此前「已试」以 `HANDOVER_20261221_0007.md` + 00:56 口述为准。

---

## 0. 一页纸

- **两条半成功仍在手**：**P1**=FULL 16:9 + H 三元组（eSM46→SDM10-A 预览；REC eSM42→SDM18）→ 合焦 88.3% hold + 满幅，**场冻不追焦**；**P2**=APS-C 菜单 + eSM30→T0[30]=10→SDM10-A T-D → 合焦+满幅+**追焦**（s98=5 14.75%、17 轮/60 s），**菜单错**。原厂正对照：APS-C 60p SDM13 98.1%；30p FULL SDM1 92.3%。
- **state A**（FULL + eSM42→SDM10-A + param 对齐 → s98=5 41%）**已判死**：画面虚、无拉风箱、是**支(i) 假象**；H1「hdr 零点」也已被 0 写测死（eSM30 同样 Δh=0）。**不是未试，别再回锅**。
- **S9 #19 这条线已两代皆败**：v1 三枪（全/A/B）→花屏+fatal/报错；v2 全量 →花屏+报错；v2 去 hooks →震动黑屏重启。00:58 的 `offline_huaping_cause` 另给了一条「v2 全量 + 补 id18 h2v2 三件套（VdOut18 44 B / bigcfg slot11 / map18）」的下一枪（未试，见 U4）。
- **全局盘点的结论**：把「还没试/没验」去重后仍有 **约 24 条**；其中**真正值 1 个 boot 的只有 4 条**：①**同光圈 N1b 复测**、②**K1（在打）**、③**area 第二消费者 NOP**、④**v2+id18 三件套**（最新）。**N3（写了没按 REC）是必须清零的未验账，但成功率仅 5–10%**。其余是诊断/低先验长尾（eSM58、T0[42]=13、T0[42]=10+A7、new row/new SDM、T1[42]、M1+T-D、S1M2E mode13、C5、SDM23 afpd2…）。
- **没发现「被遗忘的第三条成功路」**：除 FULL 行 eSM→30、T0[42]→SDM10-A、SDM18 原地换形、S9 #19 外，所有别的入口都止于「身份/几何/门限」之一，且都已有静态或实测判据。**最可能的成功仍来自 eSM30/SDM10-A 成功态，而不是新身份。**

---

## 1. ○ 未试候选（重点，按价值排序）

> 「未试」= round11 全检索无 live 记录（或 lead 00:56 明确说没打）；**写了一半没验的**（N3）与**有污染未复测**（N1b）也算在这一列。
> 本列同时收：**被打分低/判「不投」但从没真打过**的（eSM52 U11、new row U12、new SDM 槽 U13、T1[42] U14、S1M2E mode13 U16、C5 U17、SDM23 B-2 U19、h1v1 SDM18 U20…）；**不是所有被写的「不投」都执行过**。

### 1A 值得一个 boot 的（Top 4）

| # | 候选 | 来源 | 改什么 / 怎么打 | 判据 | 现在有效？ |
|---|---|---|---|---|---|
| **U1** | **同光圈 N1b 复测** | `HANDOVER_20261221_0007 §5.2/§7`；`offline_s30_huge_cause` §0.5；`offline_p2_n1b_reconcile_2` §5 | **先 0 写**回读 T0[30]=10 / lastSDM=10 / CE A / 4 行 eSM+param（p2_n1b §2.3）；再重放 N1b：FULL 4 行 **eSM 42→30 + 4×param→APS-C 行**（`0x4_1EAD60B0→3BC8`、`60C8→3BF0`、`6350→3DF8`、`6368→3E20`），T0[30]=10、SDM10-A T-D+H，**镜头固定 F4.0**（P2 同光圈） | 原 N1b：s98=5 **0/600**、s30 中位 221、|s30|≤20 7.3%；但 `S34/S30=8/7`→**P_68≈350=F3.5**，P2 是 F4.0 → 污染。复测看 s98=5、s30 是否回落 | **是**（最高，1 boot，最接近 P2） |
| **U2** | **K1 · 1-word 强制 key=0x100** | `offline_newpath_beyond_esm_field_20261220` §1#2；`offline_redteam_k1_n1_path` §2.0 | PA `0x4_1D271144`：`2a1703f4`→`52802014`（`mov w20,w23`→`mov w20,#0x100`）；回读→FULL 60p REC | 写后 REC 前读 `0x4_172BDBC4` 应=30（**未生效不算死**）；eSM=30→lastSDM=10→无 fatal→满幅→换距 | **是**（00:56 正在准备/开打，结果未出） |
| **U3** | **area 第二消费者 NOP** | `offline_area_second_consumer_2_20261220` §3.3/§4 N1 | **先 0 写**读 `x19` 是否=area 对象、FULL/APS-C 四元 `+0x84/88/e0/ec`；然后 `0x8b2738` `34000064`→`d503201f`（`cbz w4`→NOP，强制走 APS-C 几何）；或 `0x8b2730` `ldrb`→`mov w4,#1` | 同 boot 录 10 s：s30 回落到 P2 量级（中位个位、|s30|≤20 30–40%、s98=5 重现）→ 成立；不回落则逐点 NOP 其余 15 处 | **是**（1 word，唯一没试的 area 物理） |
| **U4** | **v2 全量 + id18 h2v2 三件套（53 B）** | `offline_huaping_cause_20261221` §0.8（00:58 新出） | v2 全量态上补：**VdOut18 44 B**@PA`0x4_1EAF1598`→sha16 `870fd6ee…`；**bigcfg slot11 4×u16**@PA`0x4_0FA6B9CA/9EA/A0A/A2A` `0x0BEC→0x17D8`（8 B）；**map18**@`0x4_1EAF0DDA` `0x1A→0x03` | 花屏消失？仍报错？该报告排根因：bigcfg H_total 3052→6104 40%、VdOut18 30%、S9 TG/emb 20%；**若雪消→根因=id18 配套失配**。⚠ 01:02 `offline_reboot_cause` 提醒：**VdOut18 只是一条候选，不能只看它**（REC 时 S9 几何/ROI 与 S5 的 eSM42 时序不一致也可能花）；先恢复 hooks，再谈补 | **是**（最新；先严格单变量则只 VdOut18，再看 bigcfg） |

### 1B 写了没验 / 记录有污染（也是未闭环）

| # | 候选 | 来源 | 状态 | 判据 / 备注 | 现在有效？ |
|---|---|---|---|---|---|
| **U5** | **N3 · SDM18 原地 triad** | `offline_sdm18_h1v3_revisit_20261220` §0；`HANDOVER §5.2`；`PATH_FULL_60P` Step 4 | **22:18 写了，从未按 REC**（lead 00:56 确认）→ 必须重打后验 | SDM18 body←SDM10-A triad 192 B（保留 SDM18 三指针）＋**VdOut18 44 B**＋map18；TG18 回 stock 616/616/2600（=TG10）。判：无 fatal / lastSDM=18 / 满幅 / s98=5 / 换距 | **◇ 低（5–10%）**。旧 fatal 家族；但 H 修正后从未 clean 试过 |
| **U6** | **M1 22-desc + T-D 三元组** | `offline_s9_whole_path_copy_20261220` §4；`offline_s9_s1m2e_newpath_20261220` §N2 | 记录冲突：HANDOVER 记「22:10 M1→fatal；22:11 M1+param→半幅报错」；`s9_whole_path_copy` 说**带 T-D（d1=d2=4→H=284）的 M1 未试**（旧 M1 H=334 被污染） | 若旧 M1 确未带 triad，则「旧 22 desc 包 + 3×u16`0x4_1CA37C32/4C/5A`」仍是未闭环诊断；否则已死 | **◇ 待对账**（5–10%） |
| **U7** | **v2 六部分单变量拆分** | `offline_s9_19_v2_port_map_s5m2x_20261220`；`HANDOVER §3.3`；`offline_reboot_cause_20261221` §0（01:02） | 只打过「全量」与「全量去两个 hooks」；**①desc11 192B、②4 头+4×888、③SPI 186 表、④caveA 清 10 寄存器、⑤ROI/caveCr、⑥calc hook 8 字段清零**——从未逐件/小组 A/B | 全量→切 60p 正常、REC 才花屏+OSD117；去 hooks→切 60p 即震动黑屏重启（SP805 watchdog；去 hooks 把 S9 的 10 个 reg 留传感器里/reg3 旧值→异常）。**先恢复 hooks（v2 全量），要隔离先只上 caveCr 再 caveA；无 hooks 别再切 60p** | **○ 止损诊断，低** |

### 1C 其余未试（低先验 / 诊断 / 老卷宗没跟进的）

| # | 候选 | 来源 | 改什么 / 备注 | 现在有效？ |
|---|---|---|---|---|
| U8 | **T0[42]=10 + A7** | `offline_fatal_root_cause_20261220` §3.1 | `0x4_1EAD48B8` 18→10（4 B）+ `0x4_1CBAD4EC` `89020054→14000014`（`b.ls`→`b` 跳 severity≥2 fatal 体）。**先 T0[42]=10 单变量；fatal 后同 boot 加 A7** | 1/10（只是验证「fatal 是通知不是 NG」）；若状态 A 已虚，A7 不修虚 |
| U9 | **T0[42]=13**（+param 对齐） | `offline_after_apsc_rank_20261219` §E2；`offline_fatal_root_cause` §3.4 | `0x4_1EAD48B8` 18→13（eSM42→SDM13 h1v1 原生）。**全库无 live 记录**；~10–20% 不 fatal；若活=「FULL 菜单 + APS-C 视野」，**非真 FULL** | 仅诊断（1 word） |
| U10 | **eSM58 新身份** | `PATH_FULL_60P` Step 2；`offline_newpath_beyond_esm_field` §1#5 | T0[58]=10、T1[58]=0x4000000A、T3=5994、T4=60、T6=(1,3)、jt byte[58]=7，4 行 eSM→58（32 空槽）；**eSM63 同构已败**（挂死/花屏/fatal） | 10–15%（低） |
| U11 | **eSM52 同构别名** | `offline_newpath_beyond_esm_field` §1#5 | 同 U10 换成 52；**未上机**（eSM63 先例已败） | 5%（低） |
| U12 | **new row（插入<66 / relocate）** | `offline_newpath_beyond_esm_field` §1#4 | list1 无空槽、113 key 全异；查表首命中→必须插 index<66 或覆写早行；需 2.7 KB scratch+改 ptr/count | ≈N1b 同效、绕不开 route A；**不投** |
| U13 | **new SDM 槽** | `offline_newpath_beyond_esm_field` §1#6；`offline_s1m2e_whole_path_copy` §12 | 空 SDM id={0,2,3,8,9,14,17,21}；要 body 192 B+VdOut 44 B+TG+CE+ims/map 全套复制 | 5–10%；多 5 个未知数；不优先 |
| U14 | **T1[42] 改 class** | `offline_redteam_k1_n1_path` §1.1；`evf_lefthalf_fix` M1 旧案 | `0x4_1EAD4A38` `0x40000005`→`0x1000000E`（或 T1[30] 0x4000000A）；**全库无 live 记录**。C42 已证 eSM42 身份不致命→价值大降 | 仅诊断，低 |
| U15 | **T1[46] class 归一** | `offline_s9_whole_path_copy` L0c / A-opt | `0x4_1EAD4A48` `0x1000000E`→`0x40000005`；`0x97C220` 两边都→0x1b，非分水岭 | 可选未验，低 |
| U16 | **S1M2E mode13**（h1v3 孪生） | `offline_s9_s1m2e_newpath_20261220` §3d；`offline_s1m2e_modes_detail` §4 | ~10 body+12 area+3 VdOut+TG flags；Vtot 1460；只作几何 B 对照，无机制增益 | 2–5%，不优先 |
| U17 | **C5 · movieCtx+0x94=46** | `offline_esm46_share_lever_20261220` §C5；`offline_fresh_into_rec_paths` C5 | PA `0x4_15D28F74` 1×u32=46（1 拍后 snapshot 刷 46）；预期同 D0′ fatal | 5–10%，排最后 |
| U18 | **SDM23 live 入口 afpd2→eSM14→SDM23** | `offline_afpd2_sdm23_20261218` §0/§3 | usage 11 / eSM14→SDM23（全幅 60p **h1v3、3:2 6064×4026** live 读出）；**无任何 RecMode 行**；predicate 属 sh* 静止画侧，live-only，不入录制 | 未试（0 写/ QEMU 可判）；**不是 16:9 录制解** |
| U19 | **SDM23 B-2 PD 形态→SDM10** | `offline_sdm23_transplant_plan_20261218` §0#8–11 | 25-u16 混搭；**不修宽度**，只作「H2 形态错配」证伪；S2(d1d2→4)→S3(+8A→0) 阶梯 | 未试，低（5.5/10） |
| U20 | **h1v1 16:9 SDM18 形** | `offline_h1v1_full169_design_20261219` | 真 h1v1 16:9 需要 Vwin≈3436（SDM14 空槽 A 案）；**12-19 已试 SDM14 h1v1 16:9 → 花屏**；**SDM18 原地 h1v1 16:9 从未设计/未试**（只有 h1v3 N3）。「Vwin 1138+h1v1」=6064×1136=5.34:1，算术不成立 | ○ 未试但无施工单；低 |
| U21 | **0x8cb95c NOP**（area 第二消费者备选） | `offline_area_second_consumer_2` §4 N2 | `52800500`→NOP：让 FULL 的 `[x19+0x10]` 由 0x28 写成 0（与 APS-C 同）；须先 N0 读到该字段 | 低（先 U3） |
| U22 | **老卷宗未跟进（组）** | `offline_nodes_pd_generation` §2.2；`offline_redteam_goal_20261218`；`offline_m1_pass0_static`；`offline_f8_pa8_lever`；`offline_pass1_force_prediction`；`offline_gate35_d_w4_patch` 备选 | ① stage B **w11==1∧R≠0** 放宽（39,073 格/16.1%）；② **w27 f1 1→0**；③ `0x3822B4` 强制 b=1；④ pass0 **m=1** 的 s16÷3；⑤ **F8 杠杆**（P_A8，最多 2×，单独到不了 20）；⑥ **固定候选小闭环**（同格连续 state0）；⑦ **改 AF ROI / D45 区**；⑧ **30p 先对焦再切 60p**；⑨ **CDAF 0x325E90**（非真相位）；⑩ H=72/95 边界（T-D 已成，过时） | 均未试、多为旧基线、先验很低；**不动** |
| U23 | **T0[42]=10 → 切 APS-C → 切回 FULL → REC**（reentry 变体） | `offline_fatal_registration_reentry_20261220` §0/§4 | 写 T0[42]=10 → **不按 REC** → 切图像区域/帧率 → 切回 → REC；**全库无 live 记录**。报告静态判「空转」：T0 实时读、无 snapshot | 5–10%（低） |
| U24 | **R1b：rows66/67 整行克隆 row109**（f4 13→14、eSM 42→46、param→1EAD38F8） | `offline_esm46_share_lever` §R1b；`offline_request_mix` R1b | 未试；「把 fill 行变 MP4 文件行/两行同时活」高险 | 不投，低 |

> 另：`T0[42]=1`、`T0[46]=1`、`T0[42]=24` 等已被旧账判负/不投；`T0[42]=13` 是唯一没打过、还有一点诊断价值的 T0[42] 值。

---

## 2. Master 表（全部候选：已试 / 已否 / 部分成功）

> 「现在还有效吗」：**是**=未试可打；**◇**=未闭环/仅诊断；**✗**=已否；**基线**=可作成功态或对照。来源均为 `work/round11/` 文件。

| 候选 | 来源(文件§) | 是否已试 | 结果 | 一句话依据 | 现在还有效吗 |
|---|---|---|---|---|---|
| **P1** FULL 16:9 + H 三元组（eSM46→SDM10-A 预览；REC eSM42→SDM18） | `WIN_CONFIG_20261219`；`HANDOVER` §5.1 | 是 | 合焦 300/300、REC 88.3% hold、满幅；**不追焦** | REC eSM42→SDM18 场冻（s16=idx 纯函数） | 基线（差追焦） |
| **P2** APS-C 菜单 + eSM30→T0[30]=10→SDM10-A T-D | `WIN_CONFIG`；`pdmulti_track_td` | 是 | 合焦+满幅+**追焦** 14.75%、17轮/60s | 菜单 APS-C（非目标）；拉风箱 | 基线/对照 |
| 原厂 APS-C 60p SDM13 | `PHASE_REPORT` 2.1 | 是 | s98=5 **98.1%**、0.45 s 真收敛 | 60p 原生 PDAF 正对照 | 正对照 |
| **图像区域=PIXEL 60p** | `offline_apsc60p_sdm13_control`；`offline_full_vs_apsc_state_diff` §1.2 | **否**（无专门 live 记录） | — | 映射 eSM66–69→T0[30]=13→SDM13（同 APS-C 60p h1v1）；裁切档、非 FULL；`0x83a37c` cfg[9]=1→0x200 | ○ 仅正对照，非成功路 |
| 原厂 30p FULL SDM1 | `PHASE_REPORT` 2.1 | 是 | 92.3% s98=5 | 另一栈，非同一数据面 | 正对照 |
| H 三元组机制（+8A=0/d1d2=12→H94；T-D d1d2=4→H284） | `WIN_CONFIG`；`offline_h_triad_mechanism` | 是 | 300/300；判别组 T-A′/T-C 阴、T-D 阳 | `+8A` 是开关，H 是 valid_height | 已固化 |
| **state A**（FULL+eSM42→SDM10-A+param 对齐） | `HANDOVER` §5.2；`pdmulti_full_paramfit` | 是 | s98=5 **41.1%**、满幅、**虚/无拉风箱** | 支(i) 假象；H1 已死 | ✗ 假成功 |
| **H1 hdr 零点** | `offline_hdr_delta_mystery`；`HANDOVER` §5.2 | 是（0写） | eSM30 也是 Δh=0；H1 死 | 0 写实测 | ✗ |
| **C42**（APS-C + eSM42 + T0[42]=10） | `offline_redteam_k1_n1_path` §3；`PHASE_REPORT` | 是 | **alive**（s98=5） | eSM42 身份无罪 | 已否（诊断结论） |
| T0[42]=10 单变量 | `HANDOVER` §5.2；`PHASE_REPORT` | 是 | **fatal**（1 s ID117，07:42 再验） | 旧 fatal 家族 | ✗ |
| T0[42]=10 + H 三元组（未 param） | `HANDOVER`；`PHASE_REPORT` | 是 | fatal | 同上 | ✗ |
| T0[42]=7 / 14 / 24 | `trial_error_ledger` A-09；`PHASE_REPORT` | 是 | fatal / 报错 / 花屏（24=S9 M1） | 旧 604/608/307 等 | ✗ |
| T0[42]=13 | `offline_after_apsc_rank` E2 | **否** | — | 无 live 记录；只作诊断 | ◇（U9） |
| route A（rows 42→46） | `trial_error_ledger` A-10 | 是 | 取景左半+1 s 报错 | 改行死 | ✗ |
| clone18 / Option S（SDM18→h1v3） | `offline_sdm18_h1v3_revisit` §0 | 是 | 左半+报错/fatal（H=334/6064 错） | H 污染，但 id18 fatal 家族 ≥9 次 | ✗（N3 是 clean 重试，U5） |
| **N3** SDM18 原地 triad + VdOut18 | `offline_sdm18_h1v3_revisit` §0；`HANDOVER` §5.2 | **写，未 REC** | 22:18 写完→未验 | 写了没按 REC（lead 00:56 确认） | ◇ U5（5–10%） |
| **N1b**（FULL 4行 eSM→30+4×param） | `HANDOVER` §5.2；`pdmulti_n1b`/`n1b2` | 是（有污染） | s98=5 **0/600**、s30 中位 221；但 **F3.5 vs P2 F4.0** | 光圈污染；同光圈复测未做 | ◇ U1（最高） |
| **K1**（0x83b144 1-word） | `offline_newpath_beyond_esm_field` §1#2；`redteam` §2 | **否**（00:56 在打） | — | 强制 key=0x100→row76（=APS-C 成功行） | ○ U2（在打） |
| eSM58 / eSM52 新身份 | `PATH_FULL_60P` Step2；`newpath` §1#5 | 否 | — | eSM63 同构已败；eSM52 未上机 | ○ U10/U11 |
| eSM63 别名 | `trial_error_ledger`；`PHASE_REPORT` | 是 | 挂死/花屏/1 s 报错/fatal | 同构失败先例 | ✗ |
| new row / relocate | `newpath` §1#4 | 否 | — | list1 首命中、无空槽；=N1b 同效 | ○ 低（U12） |
| new SDM 槽（8 空 id） | `newpath` §1#6 | 否 | — | 全套复制，无先例 | ○ 低（U13） |
| **area 第二消费者**（16 处 `ldrb #0x117` / 0x8b2730） | `offline_area_second_consumer_2` §3 | **否**（0 写也没做） | — | 除 key→eSM 外的 AF 几何分流；1-word NOP | ○ U3（10–20%） |
| **T0[42]=10 + A7** | `offline_fatal_root_cause` §3.1 | 否 | — | A7 12-13 就建好、从未在该家族试 | ○ U8（1/10） |
| **v2 全量**（S9 #19 六部分） | `offline_s9_19_v2_port_map`；`HANDOVER` §3 | 是（00:48–49） | **花屏+报错** | 6 部分全上仍雪 | ✗（当前死） |
| **v2 去 hooks** | lead 00:56；`offline_reboot_cause`（01:02） | 是（00:50） | **震动+黑屏+重启**（未到 REC） | SP805 watchdog；去 hooks 留下 S9 10 reg/reg3 旧值→实时路径挂 | ✗（暂停） |
| **v2 + id18 三件套** | `offline_huaping_cause_20261221` §0.8 | **否** | — | VdOut18 44B+bigcfg slot11+map18 | ○ U4（最新） |
| v1 全套 / A枪 / B枪（S9 #19） | `offline_s9_19_failure_postmortem`；`PHASE_REPORT` | 是 | 全：花屏+fatal；A/B：花屏报错 | 外报 TG 槽写错+缺 SPI/ROI/hook，v2 已补仍败 | ✗ |
| M1 22-desc（S9 整条） | `HANDOVER` §5.2 | 是 | fatal；+param→半幅+报错 | H=334 的旧 M1；带 T-D 是否试过有记录冲突 | ◇ U6 |
| SDM11←mode2 | `PHASE_REPORT` 2.1 | 是 | lastSDM=11，REC 卡住 | h1v1 2.38:1 | ✗ |
| SDM14 h1v1 16:9（T0[46]=14） | `PHASE_REPORT` 2.1；`offline_h1v1_full169_design` | 是 | **花屏** | 455 线速/T0[46] 只预览 | ✗ |
| S1M2E mode1 / mode2 | `PHASE_REPORT`；`s1m2e_modes_detail` | 是 | 带宽 −62% / 卡 | — | ✗ |
| S1M2E mode13 | `offline_s9_s1m2e_newpath` §3d | **否** | — | 孪生，只作几何 B | ○ U16 |
| T0[46]=23（SDM23 3:2） | `trial_error_ledger` A-03 | 是 | 满屏洋红、文件 1920×1072 | 3:2 窗口不配 FHD60 | ✗ |
| SDM23 body 改 16:9 | `trial_error_ledger` A-04 | 是 | 静照花屏、不落卡/SMC 断 | 改 body 先失回滚/触发 | ✗ |
| SDM23 afpd2 live | `offline_afpd2_sdm23` | **否** | — | live-only 3:2，无 RecMode 行 | ○ U18 |
| SDM23 B-2 PD 形态→SDM10 | `offline_sdm23_transplant_plan` | 否 | — | 不修宽度，只诊断 | ○ U19 |
| 44B / tPdaf | `PHASE_REPORT` §3.2 | 是 | +8C→0x100 → 仍 99.59% | 非必要 | ✗ |
| +7C / +78 | `PHASE_REPORT` §3.2 | 是 | 无效果 | — | ✗ |
| w4 1B（20→40 / 10→20） | `offline_s98_2_w4_retest` | 是 | 52.6% vs 25.4%，无益 | — | ✗ |
| 冻结选格（hook 0x388524+cave） | `PHASE_REPORT` §2.2 | 是 | 95.75% 但 0 exits、锁死不追焦 | — | ✗ |
| eSM46 份额 / D1 / D0′ / C2 | `offline_esm46_share_lever` | 是 | 无效/fatal/反向 | — | ✗ |
| C1 bigcfg H_total 4184→6104 | `PHASE_REPORT` §3.2 | 是 | 断链→死 | — | ✗ |
| area.size / LHSIZE | `PHASE_REPORT` §3.2 | 是 | 不是 4164 持有者 | — | ✗ |
| 41×13 网格 / S9 PBLM / TG 96MHz | `PHASE_REPORT` §3.2 | 是 | 搬不了 / 更严 / 旧说错 | — | ✗ |
| w11/v6/G3=100/u32 relax/W24/range | 多份（`nodes_pd_generation`、`u32relax`） | 是 | 弱 main/无改善 | S6 已含 v6 门 | ✗ |
| T0[46]=1 / T0[42]=1 | `offline_s9_s1m2e_newpath` §3b | 否（判不投） | — | 时序/带宽已否 | ✗ 不投 |
| 30p→60p 切 / 照片AF→视频 | `offline_redteam_goal_20261218` §1#8 | 照片→视频试过（ns3–5，状态带不过去）；30p→60p 未试 | — | 只借镜位，非 PDAF | ○ 低 |
| CDAF 0x325E90 / DFD | `offline_redteam_goal_20261218` §1#12 | 未仪表 | — | 非真 PDAF | 不作目标 |
| T1[42] / T1[46] class | see U14/U15 | 否 | — | 诊断级 | ○ 低 |
| S1M2E 的 CE per-mode / VdOut尾2u32 / 8-wide area | `offline_s1m2e_whole_path_copy` | 否 | — | 三件 E 独有，但无可搬机制 | ○ 低 |

---

## 3. 点名回答（lead 的 9 个「印象里可能有遗漏」）

| # | 问题 | 直答 |
|---|---|---|
| 1 | eSM58 新身份 / 新 SDM 槽 / T1[42] 改 / 新 row 到底试过没有 | **全部没试**（00:56 lead 确认 eSM58；其余全库无 live 记录）。相邻先例：**eSM63 别名已败**；**eSM52 未上机**；new row / new SDM 槽只有静态评估，未打。eSM58 ~10–15%；new row=new row 同 N1b、无增益；new SDM 槽 5–10%；T1[42] 仅诊断（C42 已证 eSM42 身份不致命）。 |
| 2 | 「图像区域=PIXEL」有没有人看/试 | **没有一枪专门测过**。静态：PIXEL 60p → **eSM66–69→T0=13→SDM13**（与 APS-C 60p 同一个 h1v1 原生 SDM13；`0x83a37c` csel：cfg[9]=1→0x200）。它是**裁切档**（非 FULL），且仅换 eSM 身份；**不是成功路**，最多当「SDM13 60p 原生」的另一个正对照。菜单/属性值 `0x06000015`/0x1001 有记录。 |
| 3 | T0[42]=13 + param 对齐（旧 fatal 是没对齐 param 的旧账？） | **T0[42]=13 无 live 记录**（ledger 只记 10/7/14/24；13 只是 E2 未打诊断）。旧 fatal 不能说全是 param：**param 对齐后确实不 fatal（state A，s98=5 41%）**，但**画面虚**（支(i) 假象）→ 对齐 param 只解决 fatal，不解决「虚」。13 若活只能得 SDM13（APS-C 视野），**非真 FULL**；10–20% 不 fatal、只自诊。 |
| 4 | K1（0x83b144 1-word）/ key 交换试了没 | **K1 没打**（00:56 正在准备）；「key 交换」（row.key 0→0x100）**没有单独试过**——但 key 全镜像只有 `0x83B180` 行扫描一个读者、不进 24 B 行身份 → **单改 key 无用**；K1 是「改公共落点的 w20=#0x100」全局干预（等价于 key 强制选中 row76），才算路线。 |
| 5 | SDM23（3:2 6064×4026 全幅 60p PDAF）路线有没有变体没试 | **已试**：T0[46]=23（345：洋红/1072）、SDM23 body 改 16:9（花屏/不落卡）。**未试变体**：① **afpd2=usage11→eSM14→SDM23** live 入口（无 RecMode 行、live-only；3:2；U18）；② **B-2 PD 形态→SDM10**（只诊断、不修宽；U19）；③ **SDM23 的 6084×1352 3:2 能否只作 live 60p h1 PDAF 读数**（同 afpd2）。**没有「16:9 SDM23」**（SDM23 是 3:2；16:9 是 SDM10-A）。 |
| 6 | 「h1v1 16:9」的 SDM18 形（不经 S9 #19） | **真 h1v1 16:9 = Vwin≈3436**（V=Hact×h；v=1 时 H=Vact）。已试的是 **SDM14 空槽 A 案 → 花屏**（12-19）；**把 SDM18 原地改 h1v1 16:9 从未设计/未试**（只有 h1v3 的 N3）。注意「Vwin 1138 + h1v1」=6064×1136=**5.34:1**，不是 16:9。此形还撞 eSM42 行/身份；低。 |
| 7 | v2 分拆 / 单变量有没有人做过 | **没有**。只打「v2 全量」（花屏+报错）与「去 hooks」（震动+黑屏+重启）；**六个部分/两个 detour 单独 A/B 从未做**。现在做只能作「止损诊断」，不首投。 |
| 8 | 同光圈 N1b 复测 / area 第二消费者 NOP / T0[42]=10+A7 | **三个都没做**。N1b 有 F3.5 vs F4.0 污染 → U1；area NOP 是 U3（先 0 写读 x19）；T0[42]=10+A7 是 U8（1/10，只验证「通知闸」）。 |
| 9 | 还有别的散落想法没跟进 | 已逐条收进 U8–U24：M1+T-D（U6）、T0[42]=13（U9）、eSM58/52（U10/11）、new row/new SDM（U12/13）、T1[42]/T1[46]（U14/15）、S1M2E mode13（U16）、C5（U17）、SDM23 afpd2/B-2（U18/19）、h1v1 SDM18（U20）、0x8cb95c NOP（U21）、stage-B w11/w27f1/pass1/m=1/F8/固定候选/ROI/30p→60p/CDAF（U22）、T0[42]=10 reentry 变体（U23）、R1b row109 整行克隆（U24）。 |

---

## 4. 我认为最可能通向成功的 3 条（以及为什么）

1. **U1 · 同光圈 N1b 复测**（20–30%）— 最接近成功态 P2：N1b 后 FULL 60p 4 行与 APS-C 成功行**只差 key（无读者）和图像区域状态**；此前 0/600 的已知异常是**光圈（F3.5 vs P2 F4.0）污染**，另有两个未直证的底座（T0[30]/lastSDM/CE A，先 0 写回读）。若同 F4.0 复现 P2 的 s98=5/换距，那就只差一条「图像区域第二消费者」可拆。**它把「N1b 死」这个最大负结果重新变成问号**。
2. **U2 · K1 1 word**（20–30%；正在打）— 把公共选择落点 `0x83b144` 改成 `mov w20,#0x100`，**FULL 菜单直接命中 APS-C 成功行 row76**（f4=13/eSM30/param 3BC8 全同），不需要 8 处行写。它的坏处是全局副作用（预览 46→30、其它 usage 也 row76），**死了不能归因**；但「活=直接成功」，且只有 1 word。**K1 写后必须先读 eSM=30，确认生效。**
3. **U3 · area 第二消费者 NOP**（10–20%）— 若 N1b/K1 的失败不是光圈，而是「FULL 的 AF 几何上限不同」（`0x8b2730`: FULL 用 `+0x84/88`、APS-C 用 `+0xe0/ec`，直接按 area 字节分流 16 处），这是**唯一还没碰的 area 物理解释**——1 word NOP 即可让 FULL 走 APS-C 几何。**先 0 写读 x19/FULL-APS-C 四元**，否则别盲写。

> **另加一个必清零项**：**U5 N3**（SDM18 triad + VdOut18 写了没按 REC）。它是**唯一「已付钱没看结果」**的直通 FULL 牌；但旧 fatal 家族使其仅 5–10%。若你肯花 1 boot 做直接成功，N3 排在第 4；若已有 K1 结果，再定。
> **U4（v2+id18 三件套）**是最新报告给的下一枪；它的目标是「先从花屏回到不花屏」，**端到端仍是未知**，排在「消花屏」而不是「成功」优先级。

**「为什么不把 U4/N3 放前三」**：U4 必须走已被判「花屏+报错」的 v2 全量态，先解决雪再谈 PD，路径长；N3 撞 eSM42/SDM18 fatal 家族且 H 只是「必要不充分」。U1–U3 都是**1–8 word、同 boot 可回滚、直接对准已成功态**的枪。

---

## 5. 结论 / 边界（诚实）

- **当前目标未达成**；**没有发现能绕开「eSM30→SDM10-A 成功态」的第三条路**。所有「新身份/新 SDM/新 row」都无成功先例，且大多可被「N1b/K1 若活」覆盖。
- **最大的两个未解**仍是：① **FULL 与 APS-C 的真实剩余差**（key 已死；剩 area 状态/它的 16 处直读）；② **N1b 0% 是否只是光圈**。U1/U3 就是这两个的判决枪；U2 是绕过它们的直达枪。
- **已死不可回锅**：T0[42]=10/7/14/24（无 param）、route A、clone18/Option S（旧 H 错）、state A（虚/支(i)）、H1 hdr、44B/7C/78、w4/冻结选格、eSM46 份额/D1/D0′/C2、S1M2E mode1/2、SDM11/SDM14 h1v1、T0[46]=23、SDM23 body、C1 bigcfg、area.size/LHSIZE、41×13/PBLM/TG96MHz、v1 三枪、v2 全量、v2 去 hooks、M1、N1b(F3.5)。
- **边界（○）**：本报告全为**离线**（只读文件/日志/既有 live 记录）；K1 结果截至 01:07 未出；`offline_huaping_cause` 的 bigcfg 读链自认未闭合（○）；`offline_reboot_cause`（01:02 填完）判定：复位最可能为 **SP805 看门狗**（去 hooks 后 S9 专有 10 reg 留在传感器里/reg3 旧值→实时路径挂→复位），先恢复 hooks 才能再谈隔离。**01:04 新起的 4 个 offline 子件**（`offline_n1b_aperture_verify` / `offline_huaping_53b_verify` / `offline_s9_remaining_layers` / `offline_fatal_detect_point_3`）写时均为骨架，未纳入本报告结论。若 K1 活，本表 Top 只作参考；若 K1 死，U1 与 U3 是接下来最高价值的两个单变量。
- **一句话**：**别再加新身份/新 SDM 了；把 N1b 的光圈问号、area 的第二消费者、K1 的 1-word 这三个判决做完，再决定是「FULL 可达」还是「收口 P2」。**
