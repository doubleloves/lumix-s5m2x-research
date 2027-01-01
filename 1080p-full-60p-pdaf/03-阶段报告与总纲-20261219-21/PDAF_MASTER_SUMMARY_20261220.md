# LUMIX DC-S5M2X · FULL 16:9 60p 真 PDAF · 全量文档总汇

> 汇总：2026-12-20 20:50 ｜ 覆盖 12-14 → 12-20 全部 PDAF 相关文档（`work/round11/` 225 份 offline 报告 + 主文档 + 上机数据）
> **目标：图像区域=FULL · 1920×1080 59.94p · 真 PDAF（合焦 + 满幅 + 追焦）**
> **终态：未达成**。已实证两条部分成功配置（P1/P2）；外部 S9 #19 移植三连败。

---

## 0. 怎么读这份文档

- **正文**：一条贯通的时间线 + 现在「信什么/不信什么」。
- **附录 A**：225 份 `offline_*.md` 索引（文件名 + 标题）。
- **附录 B**：主要上机数据文件（`pdmulti_*.txt` 等）。
- **附录 C**：其它关键文档（`ALL_NODE_MAP`/`MASTER_CHAIN_BIBLE`/`HANDOVER`/`SUMMARY`…）。
- 证据级：**◆** 逐指令/直读/纯算术｜**◇** 强推断｜**○** 未证｜**✗** 已否。
- 约定：`file`=镜像偏移；`VA=file+0x1_1CA36000`；`PA=VA+0x3_00000000`（=file+0x4_1CA36000）。`S=0x1_15C893D8`（status）。
- 详细证据链看对应 `offline_*.md`；本文只做归纳。

---

## 1. 最终状态一屏

### 1.1 已实证可用（真机）

| # | 配置 | 菜单 | 合焦 | 满幅 | 追焦 |
|---|---|---|---|---|---|
| **P1** | **FULL 16:9 原配 + H 三元组**（eSM46→SDM10-A 预览；REC eSM42→SDM18） | **FULL** ✓ | ✓ 半按 300/300、REC 88.3% hold | ✓ | ✗ 场冻 |
| **P2** | **APS-C 菜单 + eSM30→T0[30]=10→SDM10-A（T-D: d1=d2=4,+8A=0）** | **APS-C** ✗ | ✓ | ✓ | ✓（拉风箱） |
| P3 | APS-C 60p stock（SDM13 原样） | APS-C | ✓ 98.1%（0.45 s 收敛） | ✓ | — |
| P4 | 30p FULL stock（SDM1） | FULL | ✓ 92.3% | ✓ | ✓ |

### 1.2 没达成的

- **「FULL 菜单 + 追焦」同时成立** → 无。
- 「state A」= FULL + T0[42]=10 + param 对齐 → **s98=5 41%、满幅、画面虚**（原因未清：hdr 零点 H1 / 支(i) H2）。
- **外部 S9 #19 移植**（S5M2 V3.7 报告）→ 三次上机：花屏+fatal / 花屏+报错 / 花屏+报错。

---

## 2. 里程碑年表（五个阶段）

### 阶段一 · 12-14 ~ 12-15：把问题锚定

- 「协同对焦 = PDAF 先、按光圈门回退 DFD」；**1080p60 无 PDAF 的根因 = h=2 把相位片内加没了**（S9 用 h=1 的 SDM24 有 PDAF）。
- 12-15：`README.md`=「第 0 步 0 变量基线」（真机只读，12-15 10:47）；G1 桩 / G7 361（批 A/B、T0[46]=10）/ E1 探针 v9.3b 系列；服务模式 / 桩 / 上机流程。
- 已有文档：`810-真机PDAF定位总报告`、`813-PDAF上机执行单`、`821/822/823/824-AF-Lab`、`RETRO_443_INDEX_20261215.md`、`README.md`。

### 阶段二 · 12-16 ~ 12-17：可观测化（console / pdmulti / pdstream / pdwrite）

- **console v3（conloop）** 稳定化；**无探针直读**跑通：`pdmulti`（多地址 50 ms 采样→相机侧文件）、`pdstream`（大块读）、`pdwrite`（写 + `sync ic`）。
- 60p 录制 **main=0** 的读数链清楚（accept=0 → skip_u32 18.1% → s78=2/6 → 无 main → 无 CALL → 镜头不动）；但「为什么 main=0」没钉死。
- `HANDOVER_20261217_1845.md`、`offline_synthesis_20261217.md`、`30p_vs_60p.md`、`30p_vs_fp.md`、`af_flow_full.md`、`chain_master_20261216.md` …

### 阶段三 · 12-18：全链 node map；**main 通了，s16 进不了 ±20**

- `ALL_NODE_MAP_20261218.md`（L0–L5 全节点）、`MASTER_CHAIN_BIBLE_20261218.md`（1180 行圣经）。
- **主链全通**（main 97–98% 四次复现）；卡在 **s16（相位残差）到不了 ±20** → F2 不过 → 不收敛。
  - s16 公式：`s16 ≈ 18.56·m·(1024·P̄−S1)/(A·d0·P_A8)`；A·d0≈40、零点 1056（hdr −2）、m=1（block0）/3（block1）直读钉死。
  - 12-18 REC 的 9 个 s16：−49/46/54/−112/179/964/1298/1757… 从没 ≤20。
- **60p REC 是开环**：eSM42→T0[42]=18→SDM18（h2v2，f0c=f28=0）→ PBLM 不产数 → s16 冻结 = 预览最后一次 eSM46/SDM10 的 fill。
- `SUMMARY_20261218_evening_1910.md`；`offline_s6_root_cause_review_20261218.md`、`offline_nodes_*`、`offline_s9_route_restart_audit_20261218.md`（S9 路线审计 No-Go；M1 单身份 id24）…
- 12-19 08:25 `PROBLEM_SOLUTION_SYNTHESIS_20261219.md`：问题定义总纲（P1 供给为根因）。

### 阶段四 · 12-19：**H 三元组 → 合焦突破**；追焦；拉风箱

| 时刻 | 动作 | 结果 |
|---|---|---|
| 08:46 | 重启部署 → **APS-C 60p（SDM13 原样）** | **s98=5 98.1%、0.45 s 收敛**（唯一 fresh 收敛轨迹） |
| — | 30p FULL（SDM1） | 92.3% |
| — | S9 M1（SDM24 全行 22-desc）/ D1 / SDM11←mode2 / SDM14 / D0′ / +0x78 / C1 | fatal / 无效 / 卡 / 花屏 / fatal / 无效 / 断链 |
| — | **E1-B**：eSM30→SDM13 改窗 6084×1138 | 99.59% s98=5、取景满屏；**录制 2/3 黑** |
| ~22:21 | E1-B 同拍 plane0（idx355） | w9=1（5/7 槽）、w3_raw=3 → **支(i) at-focus normal** |
| ~22:24 | T1/T2 全场 | median 378/587 → **「场平」废** |
| ~22:25 | +0xC5 | 32 条全 1 → 44B 门开 |
| ~22:28 | **+8C→0x0100** | +0xC5 全 0、仍 99.59% → **44B 非必要**（回滚） |
| ~22:29 | **T0[30]=10**（eSM30→SDM10-A，原 H=334） | 20 s / 400 拍：s98 4/3/0 → **从未 5** |
| ~22:30 | **H 三元组**（d1=d2=12, +8A=0 → H=94） | **s98=5 立刻，300/300** ✓ |
| ~22:32 | 回 T0[30]=13；切 **FULL 16:9**（eSM46→SDM10-A） | 半按 300/300 ✓ |
| ~22:35 | FULL 16:9 REC（eSM42→SDM18） | **88.3% hold（353/400）**、满幅 ✓；**不追焦** |
| ~22:44 | 追焦根因 | REC eSM42→SDM18 无 fresh PD → **场冻**（s16 是 idx 纯函数） |
| ~23:26 | **T-A′**（H-only 94：+8A=1,d1d2=1） | 阴 |
| ~23:27 | **T-C**（d1d2=12，+8A=1，H=334） | 阴 |
| ~23:28 | **T-D**（d1=d2=4，+8A=0 → H=284） | **阳：s98=5 立刻** |
| ~23:30 | eSM30→SDM10-A T-D 追焦采样 | s98=5 14.75%、**17 轮/60 s**（拉风箱） |
| ~23:34 | **w4=20**（W+5C2C 0x6414→0x6428） | 无效采样（前 44 s 是预览）+ 后测无改善；回滚 |
| ~23:37 | **冻结选格**（hook 0x388524 + 44B cave） | s98=5 95.75%、exits=0 — **锁死不追焦** → 回滚 |
| ~23:39 | 回滚后采样 | s98=5 20.6%、24 exits |

### 阶段五 · 12-20：2×2 / param / 虚 → **S9 #19 移植三连败**

| 时刻 | 动作 | 结果 |
|---|---|---|
| 07:33–35 | w4 A/B（10 vs 20） | 52.6% vs 25.4% → **w4 无益** |
| 07:42 | **T0[42]=10**（H 三元组态） | **fatal**（1 s「请关闭相机」） |
| 08:2x | **C42**：APS-C 菜单 + eSM42 + T0[42]=10 | **alive** → **eSM42 身份无罪** |
| ~09:20 | C42 活态下 **param 对齐**（row66/67/94/95 → 3BC8/3BF0/3DF8/3E20）→ 切 FULL → REC | **不 fatal、s98=5 41.5%、满幅** — **但「画面一直虚」** |
| ~10:00 | hdr | eSM42 Δh=0（1048/1048/1056/1056→零 1024）；eSM30(E1-B) Δh=−2（→1056） |
| 15:56 | 用户发来外部报告（S5M2 V3.7：desc[11]←S9 #19 + 4 时序指针 + hook） | — |
| 16:00–19:40 | 映射、20 条变更单、Unicorn 对拍 | |
| **19:47** | **全套**：SDM18体→`a959e266…`；TG idx62..65→S9 4头+4×888B；hook；T0[42]=18 | **整屏花 + fatal** |
| 20:05 | postmortem：外报 TG 槽号写错（38..41 是 SDM11）；family 同值；无漏件 | |
| **20:13** | **A 枪**：只 SDM18 S9 体 + hook，TG 用回 S5 616/616/2600 | **花屏 + 报错** |
| **20:18** | **B 枪**：triad 形 body（8A=0,d1=d2=12→H=94,7C=0）+ S9 TG/888 | **花屏 + 报错**（中途 s98=5、s4C=5 → 崩） |
| 20:21 | 回滚 → S6 基线（S6 + T-D + T0[30]=10） | |

---

## 3. 原理一页（现在信什么）

```
eSM(list1 行表) → T0[eSM] → SDM id → SDM body
   → PBLM/CE/stage A/B → commit → fill → record(T1/T2) → Y1 → accept → list → pick
   → out×4 → S+78 → state(0x3843B0) → 0x3830A0 → F2 三闸 → S4C 五连 → s98=5 → 停 CALL
   → S74/target → 0x383CDC → ctx+57C → cmd9 → lens → D0
```

- **s16 式**：`s16 ≈ 18.56·m·(1024·P̄ − S1)/(A·d0·P_A8)`；`S1=0x100000−16384·Δh/m`；`P̄=w0/w3`；`m=(recval&0xff)+1`。
  - `A·d0≈40.9`、`P_A8=400`（F4.0）、`hdr Δh`：eSM30=−2；eSM42/46=0。
  - **1 s16 ≈ 2.0–2.6 D0 码**；`|s16|≤20` ⇔ ±39–53 D0。
- **F2 三闸**：`|S30|≤20 ∧ |B0−D0|≤4q ∧ w19≥|S3C|` → 连 5 次 → s98=5。
- **s98=5 = 冻结**：w21=0 停 CALL → S30 不刷新（旧值）。5 的出口：S+10≠0→4；S+78>1→0；S+8C<0→1；P 三值不等→1；d>w2→1；w4<d≤w2 超时；d≤w4 续 5。
- **支(i)**：w9=1（∀ valid plane0 ∈ ref±40）→ `w3:=1, w0=argmin` → 小 s16 可造（|s16|≤49 m1 / ≤146 m3）。
- **H** = `calc_in.valid_height` / `pblm block_num_v=(H+1)>>1`；`+8A` = emb_pdaf / layerA（0：H=rectH//d1；1：H=out1[6]）。
- **eSM 选择** = list1 行（113 行×0x18，`{key,f4,eSM,fps,param}`）→ T0[eSM] → SDM。图像区域只经 key→行→eSM 一条路。
- **fatal**：0x37C → 0x177700(2) → 0x1774E0 → 0x2A1E40(0x3033) → OSD ID117「请关闭相机」。
- **追焦**：靠 fresh PD（场变 → s16 变 → s74 跳 → d 大 → 出 5 → CALL → 收敛）。场冻 = 不追焦。

---

## 4. 已证结论（按主题）

### 4.1 原理/量纲
- s16 式/量纲/零点（1 s16≈2.3 D0、|s16|≤20 窗）；`A·d0=40.92±1.45`（180 死）。
- hdr 只移零点（∂s16/∂Δh=18.59）；eSM30 −2 vs eSM42/46 0。
- 支(i) live（w9=1 5/7 槽、w3_raw=3 → at-focus normal）。
- T1/T2 场宽（median 378/587）→「场平」废。
- s98 FSM / F2 三闸 / S4C 五连 / s98=5 冻结（w21=0）。
- 30p/APS-C 的 s98=5 92.3% / 98.1% 是「冻结占比」，不能当「真收敛」。

### 4.2 形 / H / emb
- **H 三元组**：`d1=d2=12, +8A=0` → H=94（或 T-D：d1=d2=4 → 284）→ SDM10-A 0% → 99% s98=5（eSM30/eSM46 窗）。
- H = valid_height / block_num_v；旧「H 只进容量门」错。
- `+8A` 是支路开关；emb_pdaf = SDM+0x8A；`+8E` = PDAF enable。
- H 改法只在 **+8A=0** 支；S9 #19 的 emb 形是 **+8A=1、H=72、+7C=1**。
- `eSM30/eSM42` per-eSM 属性除 T0 外只差 T1（0x4000000A vs 0x40000005，都→0x1b）。

### 4.3 判据 / 状态机
- 30p 追焦 = 11 次出 5 的环（4 d>w2、4 hold→4、3 超时）；H-triad REC 场冻 0 exits。
- E1-B 99.59% = 冻结（923 拍在 5 + 932 re-arm + 336 d>w4）。
- w4=10 的来源（W+5C2C=20 → B8 折半）；d=|D0−S74|·10/BC。
- 「冻结选格」= 95.75% 但锁死（不能当成功）。

### 4.4 FULL 路 / fatal
- fatal 链（0x37C→…→ID117）；0x37C=S5 状态表 slot 11，S9 同槽 0x3C2。
- T0[42]=10 → fatal；**param 对齐后不 fatal**（C42 / paramfit）。
- param（行 +0x10）：FULL 3B78… vs APS-C 3BC8…（差 byte7）。
- 「图像区域」只影响 eSM 选择（无 crop/几何/显示 消费者）。
- VdOut18/CE18/bigcfg 与 V3.7 同值 → 不是「漏件」。
- S9 #19 移植：外报 TG 槽写错（38..41 是 SDM11，正确是 62..65）→ QEMU PASS 空枪；真机 3 连败。

### 4.5 追焦 / 拉风箱
- 追焦根因 = REC eSM42→SDM18 无 fresh PD → 场冻。
- eSM30→SDM10-A T-D：追焦有反应（17 轮/60 s、s98=5 14.75%）；30p：11 exits/2200。
- 换距时 s98=5 占空：A 臂 52.6%（28 exits）/ 后测 20.6% / full paramfit 41.5%（33 exits）。
- 冰路 b：追焦窗口 d 分布，w4 无益。

---

## 5. 已否 / 已死（不要再投）

| 类 | 项 |
|---|---|
| 参数 | W24/K/w0/w28/hdr/S1/A·d0/S2/×10/w22、S1C/S24、w4 1B |
| 门/阈值 | G3=100、v6gate_skip、u32≤1→2、w11 捷径、range 放宽、W24 20→10 |
| 身份 | T0[42]=10/7/14/24、route A（eSM42→46）、clone18、Option S、eSM63 别名、新 SDM 槽 |
| 供给 | eSM46 份额、D1、D0′、C2、movieCtx eSM=46、SDM18 h1v3 |
| 其他 | +7C、+78、44B/tPdaf、area.size、LHSIZE、C1 bigcfg、41×13、S9 TG 851/869/1882「96MHz域」说、S1M2E mode1/2/13、SDM11 mode2、SDM14 |
| 最后 | **S9 #19 移植（全套 / A / B）** → 花屏 + fatal/报错 |
| 假成功 | E1-B 99.59%、冻结选格 95.75%、场平、支(i) 小 s16 |

---

## 6. 未决

- **「虚」的根**：H1 hdr 零点（Δh 0→−2）/ H2 支(i) → 0 写测「eSM30→SDM10-A T-D 成功态」的 hdr **没做**。
- 梯队未打：**N1b**（行 eSM 42→30 + param）、**eSM58 新身份**、**M1 22-desc + triad**、**N3 SDM18 原地 triad**、**T0[42]=10 + A7**（0x1774EC）。
- 绝对标定（µm/景深）、hdr 写者、D0→距离 等 ○。
- 「空 eSM 槽 / 新 row / 新 SDM」的「新身份」构想。

---

## 7. 文献层（先看哪几份）

1. 本文 + `PHASE_REPORT_20261219_20261220.md`（12-19/20 细账）
2. `AF_PRINCIPLE_FINAL_V3_20261219.md`（原理总纲 V3）← `V2` ← `AF_PRINCIPLE_FINAL_20261219`
3. `ALL_NODE_MAP_20261218.md`（全链节点总图）、`MASTER_CHAIN_BIBLE_20261218.md`（1180 行圣经）
4. `PROBLEM_SOLUTION_SYNTHESIS_20261219.md`（问题定义总纲）
5. `WIN_CONFIG_20261219.md`（H-三元组 FULL 赢配置）、`PATH_FULL_60P_20261220.md`（路径阶梯）
6. `SUMMARY_20261218_evening_1910.md`、`HANDOVER_20261217_1845.md`、`README.md`（12-15 基线）
7. `offline_s9_19_final_changeset_20261220.md` + `offline_s9_19_failure_postmortem_20261220.md`（S9 #19 一役）
8. `offline_h_triad_mechanism_20261219.md`、`offline_tracking_mechanism_why_20261219.md`、`offline_absolute_physical_calibration_20261219.md`

---

## 附录 A · 离线报告索引（`offline_*.md`，按文件名）

共 225 份。

- `offline_0x37c_source_deep_20261220.md` — round11 · offline：0x37C 初源深挖（错误码语义 / 变量 w1 / 注册-现算比较 / S9·S1M2E 对账）
- `offline_30p_s16_20261218.md` — round11 · offline：30p 的 s16 / Δ 直读盘点 与 H_S1 静态 —— 没有 s16 数值；只有「s16 池 687 次调用」+ 一条非 main 的 Δ=35；并附 **S1 基准勘误（0x100000，不是 0x40000）**
- `offline_30p_s16_dfd_20261218.md` — round11 · offline：30p 的 s16（仍 ○，只有一条 ◇ 上界）+ stock 60p 的 DFD/反差回退（独立测量环 · F 门 · 能不能当 60p AF 备选）
- `offline_30p_s16_infer_20261218.md` — round11 · offline：30p 的 s16 分布/收敛强度 —— 从 cg30 旧数据还能反推多少（2026-12-18 复核）
- `offline_443_other_objects_20261218.md` — round11 · 离线 443 对照：D / P / W / cam / ctx 对象字段的「权威语义」
- `offline_443_state_fsm_20261218.md` — round11 · 443/旧报告「AF 状态机 / s98 / state 0..8 / call-drive」权威叙述对照
- `offline_443_status_dict_20261218.md` — round11 · 离线：443 交付包 × S=status（0x1_15C893D8）字段语义对账
- `offline_7fff_writers_review_20261218.md` — round11 · offline：block0 的 0x7FFF/3 写者全举 ＋ 0x37AD28 特殊支触发链 ＋「只能来自 stage B invalid」重评
- `offline_a1_paradox_20261218.md` — round11 · 离线：A1 悖论 —— `0x37F524` 改了什么、e1rec7 为什么仍选 73
- `offline_a1rt_revisit_20261218.md` — round11 · offline：a1rt accept=0 重审 —— `0x381D90` 两趟 pass 的 gate / arg10 来源 / desc10 vs desc8 / 新候选与判据
- `offline_a4_recval_20261217.md` — round11 · 离线：`S+A4` / `recval0` —— 写者、含义、A4=1 的来路、回 0 / 过资格办法
- `offline_absolute_physical_calibration_20261219.md` — round11 · offline：绝对物理标定 —— A / d0 / hdr / w0·w3 / plane0 的公式与数值再钉一遍
- `offline_accept_diff_20261218.md` — round11 · 离线：accept>0 的窗口差分与候选预测因子（成功 vs 失败）
- `offline_af_debug_hooks_20261218.md` — round11 · offline：AF 调试/测试挂钩 —— 隐藏开关、日志、计数、工厂 AF 模式
- `offline_af_debug_modes_ring_20261218.md` — round11 · offline：`rec_mode_ctrl` 的 af* 状态表 + `ctx+0x798` 的 18 槽 PD 调试环
- `offline_af_eval_static2_20261217.md` — round11 · 离线（二）：`0x380FB0` alt 路逐支 / `0x380560` 几何 / `S+1C` 写者 / `0x388100` / `0x3843B0` state0
- `offline_af_principle_dataflow_20261218.md` — round11 · offline：AF 原理 · 数据怎么走 —— 60p PDAF 总纲（含 e1e / e1f 实测）
- `offline_af_state_endpoint_20261217.md` — round11 · 离线：AF 状态机 `0x3843B0` 与「端点扫掠」机制（2026-12-17）
- `offline_afpd2_sdm23_20261218.md` — round11 · 离线：`afpd2 → eSM14 → SDM23`（全幅 60p h=1）入口核查
- `offline_afround_trigger_20261218.md` — round11 · 离线：AF「一轮」怎么起、怎么收、怎么再起 —— 半按 → op-state 0xA → `0x38DD80` → `0x389390(0)`；与 AF-S/AF-C 判定
- `offline_after_apsc_rank_20261219.md` — round11 · offline：APS-C 60p 成功后的路径重排 —— 从「h1v1 能收敛」推到 FULL 16:9
- `offline_afzone_d58_20261217.md` — round11 · u152 的 AF 区/场景、D58=4 复现与覆盖图判读（离线）
- `offline_afzone_main_causes_20261217.md` — round11 · afzone 轮性质、对比归因与「S6/150 下有 main」的复现判据（离线）
- `offline_apsc60_control_20261217.md` — round11 · APS-C 1080p59.94p 真机正对照可行性（离线）
- `offline_apsc60p_sdm13_control_20261218.md` — round11 · offline：APS-C 60p（SDM13，h1v1 原生 PDAF）—— 本机从未测过的「正对照」
- `offline_apsc_success_dissect_20261219.md` — round11 · offline：APS-C 60p 成功解剖 —— SDM13 h1v1 的 60p 为什么能收敛（98% s98=5），FULL 16:9 SDM10-A h1v3 不行
- `offline_area_runtime_bytes_20261219.md` — round11 · area / 运行期指针层的字节级追查 — 4164 从哪来、能改哪个字节
- `offline_area_size_origin_20261219.md` — round11 · 「录制宽 4164」从哪来 —— `area.size[4]` / LHSIZE 的来源与写者
- `offline_block1_dup_20261217.md` — round11 离线分析 · PD_CTX block1 结构 / s78=2「重复候选」/ 下一枪直读设计
- `offline_block1_invalid_mech_20261218.md` — round11 · offline：block1「全 invalid」的判据、概率与「抓 valid」流程
- `offline_block1_source_20261217.md` — round11 · 离线专题：block1 的 462 bit 是谁写的？——来源、block0 空/block1 有数据、41×19 网格与下一枪直读
- `offline_blurry_hypothesis_check_20261220.md` — round11 · offline：「画面一直虚」候选解释 —— hdr 零点 vs 支(i) vs 其它
- `offline_branch_hdr_w16_20261218.md` — round11 · offline：L1 剩余三洞 —— d0 支别判据 / hdr Δ 写者 / w16 的 v0·v2
- `offline_branch_i_forensics_20261219.md` — round11 · offline：支(i) 造零 vs 真零线 —— 现有数据能判吗？最小 live 看什么
- `offline_branch_i_probability_20261219.md` — round11 · offline：支(i) 的概率 / 量级 —— 用已有 v4/element 数据把「○」推到 ◇
- `offline_c1_bigcfg_verify_20261219.md` — round11 · C1 读者链验证 —— bigcfg slot22 的 H_total 4184→6104 真能修「录制右 1/3 黑」吗？
- `offline_c5_gate_2e9c60_20261219.md` — round11 · offline：E1-B 的 `+0xC5` 门静态判定 · `0x2E9C60` 是谁 · 44B 的 h/v 来源
- `offline_calc_pdaf_ext_cfg_s5m2x_20261220.md` — round11 · offline：S5M2X V2.7 `calc_pdaf_ext_cfg` / emb_pdaf / 8 字段清零 / 时序与 888B 载荷
- `offline_calc_pdaf_unicorn_wholefunc_20261220.md` — round11 · offline：`calc_pdaf_ext_cfg` 整函数级 Unicorn 三臂对拍（S5M2X 原版 / +hook / S9 原版）
- `offline_callcommit_review_20261218.md` — round11 · 离线复核：`call=1300 / commit=75` 的 call→commit 漏斗（v95cg 门账 + pdmulti，rt / rt2）
- `offline_callgate_s98_20261218.md` — round11 · 离线：`call` 门 × `s98` 0→2→3 启动 × state 3/4/8（a1rt 07:36）
- `offline_cg60e_flip_20261218.md` — round11 · offline：cg60e「accept 5460 → 0」翻转的天然实验
- `offline_closedloop_60p_20261218.md` — round11 · offline：60p REC 闭环 AF（实时更新 s16）可行性 —— 六问、路径排序、判死边界
- `offline_code_claims_verify_20261219.md` — round11 · offline 红队：8 条关键代码断言的反汇编复核
- `offline_coldhot_status_20261218.md` — round11 · offline：0x37AF10 的 status 结构 / cold-hot 语义 / `code` 来源 / 下一枪判据
- `offline_commit_fill_static2_20261217.md` — round11 · commit→fill 第二轮静态闭合：`0x37C400` 辅助支路 / G 表 / P 字段 / head / init / callback B / 13 格 / Punit
- `offline_convergence_mechanics_20261217.md` — round11 · 离线：`S+4C`「到位」计数、state5/mean 与 60p 收敛力学
- `offline_d1_static_whatif_20261218.md` — round11 · offline：D1 补丁（`0x4E0A04` → `mov w20,#0x2e`）静态推演
- `offline_d_w4_true_lock_20261218.md` — round11 · 离线：`d` / `w4` 与「真锁」—— 把 w4 放大，e1e 的 s98=5 能不能锁住？
- `offline_delta_aiming_lever_20261218.md` — round11 · offline：「δ=anchor−T」瞄准机制 —— T/anchor 谁写、δ 怎么滑、能不能当杠杆
- `offline_desc11_family_v37_vs_v27_20261220.md` — round11 · offline：S5M2 V3.7 vs S5M2X V2.7 ——「desc[11] 全家当」逐表对比
- `offline_dfd_deep_20261218.md` — round11 · offline_dfd_deep：DFD（景深）路离线深挖 — 60p 能不能拿它当 AF 备选
- `offline_e1_sdm13_window_enlarge_20261219.md` — round11 · offline：E1「SDM13 窗口放大」施工单 —— SDM10-A 的 16:9 窗 × SDM13 的 7-wide PD 形（eSM30 路）
- `offline_e1b_byte_ledger_20261219.md` — round11 · E1-B「字节账」：58 B 补丁 × SDM13(E1-B) 192 B × SDM10-A 192 B
- `offline_e1b_convergence_dynamics_20261219.md` — round11 · offline：E1-B 的收敛动力学 —— 16:9 全宽窗 + SDM13 形 @60p 是真闭环
- `offline_e1b_record_width_fix_20261219.md` — round11 · offline：E1-B「录制右 1/3 黑」—— 录制宽度从哪来、怎么修
- `offline_e1b_vs_sdm10a_attribution_20261219.md` — round11 · offline：E1-B（99.6%）vs SDM10-A（0%）——“场为什么平、为什么收敛”的归因
- `offline_e1e_a1_attribution_deep_20261219.md` — round11 · 离线：e1e 的 −14 归因深化（V2 §8 A5）—— zone0 argmin（A1）还是 zone1 mode0 的 last？
- `offline_e1e_first_main_sequence_20261218.md` — round11 · 离线：e1e REC 起点 0.1 s 的「4 次 main」机制 —— 110(−14)→192(−102)→233(−118)→110(−14) 是 δ=anchor−T 滑移下的 pick 换格
- `offline_e1e_frozen_success_audit_20261218.md` — round11 · e1e `s98=5` 冻结成功审计 —— 「s16 冻住 + 起点恰好 −14」成立吗？−14 由什么决定？
- `offline_e_path_20261217.md` — round11 · E 路线（录制走 h1v3）报错 / fatal 的指令级离线复盘
- `offline_element_supply_20261217.md` — round11 · 离线专题：60p「每 Y1 元素供给」的 22× 分解 —— Y1 / w27p / PBLM 元素 / 请求份额
- `offline_esm46_share_lever_20261220.md` — round11 · offline：eSM46 份额杠杆 —— FULL 16:9 REC 里 eSM46（→SDM10-A）只占 7.6–10%：谁定、能不能提高
- `offline_esm46_supply_lever_20261218.md` — round11 · offline：eSM46 的供给份额 / PD 更新率 —— 谁决定？有没有旋钮把它提上去？
- `offline_esm_rows_20261217.md` — round11 · eSM 从哪来、谁决定预览 46 / 录制 42、以及「0.4% vs 7.6–10%」的口径核验（离线）
- `offline_esm_selection_newpath_20261220.md` — round11 · 离线：eSM 是谁决定的？—— FULL 60p→42 的选择链、以及「FULL 60p 合法走 eSM30」的新路
- `offline_f8_pa8_lever_20261218.md` — F8 杠杆（F4→F8 让 s16 ×0.5）成不成立？—— `P_A8` 的源、写者与 0 改验证读法
- `offline_factory_debug_entries_20261218.md` — 离线 · 工厂/调试模式入口盘点：对 AF / 60p PDAF 有什么可用
- `offline_fatal_registration_reentry_20261220.md` — round11 · offline：写 T0[42]=10 之后「重进 mode / 重新注册」能不能避开 fatal？
- `offline_fatal_root_cause_20261220.md` — round11 · offline：「eSM42→SDM≠18 必 fatal」根因 / 检测点 / 能否绕
- `offline_fill_observability_20261218.md` — round11 · a1rt：fill 跑没跑？——离线可判定性 + 最小观测设计
- `offline_formula_inputs_physical_20261218.md` — round11 · offline：s16 公式输入的源码级来路 —— A / d0 / hdr→S1 / P̄(w0,w3)
- `offline_fresh_into_rec_paths_20261219.md` — round11 · offline：把 fresh PD 引进 REC（追焦）—— 全路径盘点 + H 三元组后的新可能性
- `offline_full_vs_apsc_state_diff_20261220.md` — round11 · 「图像区域 FULL vs APS-C」状态差（离线）— 2026-12-20
- `offline_function_af_eval_20261217.md` — round11 · 离线：Y1 评估链逐函数卡片
- `offline_function_commit_fill_20261217.md` — round11 · commit → fill → record 表：逐函数卡片（离线静态）
- `offline_function_lens_tail_20261217.md` — round11 · 离线：镜头尾链逐函数卡片（`0x3830A0` 出口 → cmd → lensFocus → 9B → Q → CSIO）
- `offline_function_preview_pd_20261217.md` — round11 · 离线专题：preview-PD 管线逐函数卡片（eSM46→T0[46]→SDM10→f_entry/PBLM→门→stage B→s16/u32→候选）
- `offline_g3_150_limit_20261217.md` — round11 · G3 回 150 的 60p 上限：v6 终门、valid 坍塌与 afzone / postgate 对照
- `offline_g3_threshold_20261217.md` — round11 · 离线专题（2026-12-17）：G3 阈值（w16 比值门）语义 · G3=100↔u32=2 定量核对 · 最佳取值与 A/B 判据
- `offline_gate0_recording_20261217.md` — round11 · 离线专题：录制中 GATE=0（v95cg 22:36–22:39）、旧 w27p 窗勘误、录制期候选来源
- `offline_gate35_d_w4_patch_20261219.md` — round11 · 离线：「3→5 门加 d≤w4」/「5 内冻结选格」的代码补丁可行性
- `offline_good_cells_accept_deep_20261218.md` — round11 · 离线：e1rec5 的 5 个「accepted good 格」到底有没有资格出 main —— accept 扫描域 / 5 格归属 / pick 真路径
- `offline_h01_forensics_20261218.md` — round11 · offline H01 取证：S30 的 s16 能不能在 T2（R copy）里找到同值格
- `offline_h06_geometry_mapping_20261218.md` — round11 · H06 几何映射：h1v3 1138 行 / 3 band → 76 PBLM stats 行 → 41×19 网格
- `offline_h1v1_full169_design_20261219.md` — round11 · 离线：设计「h1v1 16:9 FULL 60p」SDM —— 把 APS-C SDM13 h1v1 搬到全幅宽
- `offline_h1v3_family_newchain_20261218.md` — round11 · 离线：h1v3 家族横比 + 「新建一条链路」可行性
- `offline_h1v3_pd_calibration_20261218.md` — round11 · offline：h1v3 的 PD 零点/标定 —— SDM1 vs SDM10 逐字段、P̄ 反推、m 与闭环判定
- `offline_h2_face_flag_20261218.md` — round11 · offline：flag0/flag1 来源与可 0 性 · face 门 · ROI 空 · H2 全子案与判据
- `offline_h3_directread_20261218.md` — round11 · H3 取景左半：04da:2380 console 免探针直读裁决（H3-a/b/c/d）＋最小改法＋上机 5 分钟清单
- `offline_h3_fixpath_20261218.md` — round11 · 离线：取景左半（H3）修法路径复核 —— 改什么、怎么改、风险与前置条件
- `offline_h3_m2_siw_20261218.md` — round11 · M2 专案：末级 `strip_info_w`（siw0=3072/3264）是不是「取景左半」的真凶？
- `offline_h3_mechanism_20261218.md` — round11 · offline：H3「最后一次 stage B 全 invalid」的机制清单 ＋ 第二条 0x7FFF 写路（0x37AD28）＋ cg60e 重填分析
- `offline_h3_quant_20261218.md` — round11 · offline：H3「last-write-wins＝最后一整块全 invalid」量级复核 · sbfn_n=0 · nb7c→valid
- `offline_h3_strip1_model_20261218.md` — round11 · 60p 几何直读后的 strip1 模型：OHW 推演、左半解释、strip=2 是否设计、判据
- `offline_h_triad_followups_20261219.md` — round11 · offline：H 三元组之后的判别设计 —— T-A′ / T-C / T-D、旧失败重审、H 假说的解释力
- `offline_h_triad_mechanism_20261219.md` — round11 · offline：H 三元组凭什么有效？——`d1=d2=12, +8A=0 → H=94` 的消费者复查
- `offline_halfpress_conv_why_20261218.md` — round11 · offline：「有 fresh PD 的预览半按」为什么不收敛 —— 用 δ / target / mode 新模型重析 `pdmulti_60p_half`
- `offline_halfpress_cycle_20261218.md` — round11 · 离线：半按一轮 `0→3→4→6→7→0` 的逐段还原与「之后 95 s 为什么不再动」
- `offline_halfpress_loop_dynamics_20261218.md` — round11 · offline：视频预览态半按（eSM46 / B8=0）的「活环」动力学 —— 8 个新 s16、一次过零、一次端点扫掠
- `offline_halfpress_reanalyze_v2_20261219.md` — round11 · offline：重审「半按 eSM46 窗」—— 用 12-19 新知识（s98=5 冻结 / 支(i) / δ / state）重判「形 vs 供给」
- `offline_halfpress_s16_dynamics_20261218.md` — round11 · offline：半按 1.9 s 的 s16 动力学 —— 逐拍复算、收敛判断、下一枪
- `offline_halfpress_state5_20261218.md` — round11 · 离线：半按 → `B8=0` → `0x3843B0` state5/mean；以及「能不能用它把 s16 弄小再录」
- `offline_hdr_delta_mystery_20261220.md` — round11 · offline：hdr 的 Δh 从哪来；为什么 eSM30/10=−2、eSM42/46=0；能不能把 eSM42 的 Δh 改成 −2
- `offline_hdr_semantics_writer_20261219.md` — round11 · offline：hdr（Δh）的语义与写者 —— 跨组件再搜、照片/视频差、对零线判定的影响
- `offline_hidden_60p_modes_20261218.md` — round11 · 离线：隐藏 / 所有 60p RecMode 的 eSM→T0→SDM→h→PD 判定
- `offline_hit_rate_model_20261218.md` — round11 · 离线：「命中率模型」—— 每次 REC 抽到 /S30/≤20 的概率是多少？怎么提高？
- `offline_l2_remaining_unknowns_20261218.md` — round11 · offline：L2 评估/选 的剩余洞 —— 能离线定的逐个关
- `offline_l3_target_w19_semantics_20261218.md` — round11 · L3 执行 剩余语义：`S+4`/`S+74`/`S+B0` · `w19` 精确式 · `S+60` 表
- `offline_ledger_v2_summary_20261219.md` — round11 · 字节账 v2 摘要：unknown-fields 并回（E1-B / SDM13 192 B）
- `offline_leftover_gates_20261217.md` — round11 · 离线：FE5 写者、`D58=7`+`FE5=1` 段、以及 main→lens 的剩余 ○（2026-12-17 晚）
- `offline_lens_chain_20261217.md` — round11 · 离线：`main → 镜头命令 → 镜头动作` 全链（2026-12-17）
- `offline_lens_scale_20261218.md` — round11 · offline：换镜头后（85/1.8 → 20-60 @23.8mm F4）的 lens scale
- `offline_lens_tail_static2_20261217.md` — round11 · 离线 · 镜头尾链静态补充 #2（9B→CSIO 的最后一段 / CSIO 完成 / cmd10 语义 / ctx+57C / 38A670·326D70）
- `offline_lensb0_d58_20261217.md` — round11 · 离线：`lens_info+0xB0` 语义、`D58=4` 的复现条件、`AFZ+8` mode 标定（2026-12-17）
- `offline_list_flag_7a1_20261218.md` — round11 · 离线：`[list+0x7a1]` flag 的写者/条件、`0x37F530`、以及「mode2 + flag1 应得桶30」的裁决
- `offline_m1_pass0_static_20261218.md` — round11 · offline：m=1（pass0/block0）的「s16 ÷3」杠杆 —— 静态可改点、合法性与最少 live 集
- `offline_main1_vs_main2_20261217.md` — round11 · 离线：#1 main(100%) vs #2 main(0) 的差分 —— v95cg rec-only 两次探针的机制候选与可证伪判据
- `offline_mp4_60p_esm46_check_20261219.md` — round11 · offline：MP4 FULL 60p 的 REC 行是不是 eSM46？—— row109 静态核实
- `offline_newpath_beyond_esm_field_20261220.md` — round11 · offline：「新开一条路」的其它入口 —— 除 N1 / N2 / N3 / T0[42]=10 之外
- `offline_next_shot_readplan2_20261218.md` — round11 · offline：下一枪（上机）读表设计 —— 一次 0 改把剩余 live 节点读清
- `offline_nodes_accept_pick_f2_20261218.md` — round11 · offline：AF 消费链后半节点级扒通 —— accept → 61 桶 → pick → out → S78 → S30(s16) → F2 → S4C → s98=5
- `offline_nodes_pd_generation_20261218.md` — round11 · offline：PD 产数链「节点级」扒通 —— SDM10→TG→CE→PBLM→stage A→stage B→DTO→fill→record→block(P)→S14
- `offline_nodes_state_qualify_20261218.md` — round11 · 离线：state 1..8 / s98 资格门 / B8 行态 / D-zone 覆盖 —— 节点级扒通
- `offline_normal_video_flow_20261218.md` — round11 · offline：正常的视频流逻辑 —— 原理图 · stock 60p AF 靠什么 · 断环 · 该修哪
- `offline_ns1_ns2_diff_20261218.md` — round11 · offline：ns1 vs ns2 全量差分 —— 同镜头 · 同配置 · 同一流程，为什么这一枪 T0 block1 nvalid=25、那一枪 0
- `offline_ns1_reconcile_20261218.md` — round11 · offline：ns1（20-60@~24mm F4.0 · S5M2X V2.7 · A1 在机）逐项对账
- `offline_other_exits_s10_p3_20261219.md` — round11 · offline：追焦窗 7/17「other」出口 = S+10 hold→4 还是 P 三值→1？
- `offline_outrecord_select_20261218.md` — round11 · 离线：4 条 out record → out+0x80/S+78 的「选择/合并」规则（逐指令）与 zone0/zone1 归因
- `offline_pass1_force_prediction_20261218.md` — round11 · 预测：`0x3822B4` 强制 b=1（`cset w2,hs` → `mov w2,#1`）的效果 —— 选趟 / 段B / S80 / S14 / S70 全链推演
- `offline_pblock_vs_rcopy_20261218.md` — round11 · offline：S30 读的 P block 与 R copy（T2/b1）的关系 —— P/R 两代错位 + S14 语义 + 下一枪读法
- `offline_pd_quality_20261217.md` — round11 · 离线专题（2026-12-17）：SDM10 h1v3 的 stage-B PD 质量
- `offline_pick_edges_p1_review_20261219.md` — round11 · 离线：pick / 判据边角 + P1 解回顾（AF_PRINCIPLE_FINAL §7「还不懂 4/5」）
- `offline_pickmode_statics_20261218.md` — round11 · 离线：pick 的 `mode` 怎么来的 / A1·A2 语义 / 「桶30 → F2 软到位 → S4C→5 → s98=5 → state5」逐指令核
- `offline_pool_quality_20261218.md` — round11 · offline：ns5「accepted 池」质量 —— 29 个候选、端堆双峰、近零缺席，与好桶的去向
- `offline_preview_af_state_20261218.md` — round11 · 离线：视频预览里的 `sB8=4 / s98=3 / s16=0` 是什么 —— 照片态 AF 的冻结残留
- `offline_preview_main_vs30p_20261217.md` — round11 · 离线定量：60p 预览 main 4.63%（active 34.32%）对 30p golden 61.60% 的差距分解
- `offline_qualify_tail_20261218.md` — round11 · 离线：`0x388f60` qualify 后半段逐量（`cam+D64` / `0x83c110` / `P+0x74`↔`BF` / `B5` / `EC` / `WCA6` / `recval0`）＋ 00:31 归因
- `offline_rearm_bf_20261218.md` — round11 · 离线：re-arm / `BF` / `S+B5` / `S+EC` / `*CD74658` 的完整时序（2026-12-18）
- `offline_rec_s16_shift_20261218.md` — round11 · offline：REC 起 `s16` 0→1757 的来路 —— ns3 逐拍对账、候选排序、可行动作
- `offline_reconcile_20261217.md` — round11 · 离线对账：2026-12-17 console 直读 vs 旧探针读数
- `offline_record_table_20261217.md` — round11 · record 表全解 + #1/#2 差异归因（离线）
- `offline_record_width_remainder_20261219.md` — round11 · offline：「录制 2/3 黑」的 4164 持有者 —— 最后一次离线挖
- `offline_redteam_20261217.md` — round11 · 独立红队复核（2026-12-17）
- `offline_redteam_goal_20261218.md` — round11 · 红队 / 第二双眼睛：60p FULL 16:9「真 PDAF」还有没有别的路
- `offline_redteam_htriad_20261219.md` — round11 · offline 红队复核：H 三元组的「成功」——有没有 confounder / 别的解释？
- `offline_redteam_k1_n1_path_20261220.md` — round11 · 红队复审：K1→N1 不成立；先填 2×2 缺角（C42），要一枪到目标打 N1b
- `offline_request_mix_20261217.md` — round11 · 离线专题：请求的 eSM 谁构造、为什么只有 7.6–10%、C2 复查与可操作杠杆
- `offline_s16_field_physics_20261218.md` — round11 · offline：s16 场 / 零线的物理 —— P̄ 是什么、场宽为什么 ±500、/s16/≤20 为何只占 7.1%
- `offline_s16_field_structure_20261218.md` — round11 · offline：s16 空间场结构 与「好池窗口」的概率 / 条件
- `offline_s16_formula_levers_20261218.md` — round11 · offline：s16 的精确公式与「可调杠杆」—— 有没有办法让 /s16/ ≤ 20？
- `offline_s16_inputs_ad0_hdr_20261218.md` — round11 · offline：s16 公式里还没 live 的输入 —— A·d0 / hdr_a,b / m / P̄ 与「P̄≈2663 vs range 门」的矛盾
- `offline_s16_magnitude_20261217.md` — round11 · offline：s16=440 量级从哪来 —— A/B/C/S1/S2 的写者与语义、逐项放大假设、可调点、T 复核
- `offline_s16_magnitude_why_20261218.md` — round11 · offline：s16 量纲再判 —— w0 是簇内 Σplane0（不是单相）、w3 不是 4× 杠杆；30p「≈6」只是非 main 条件值；量纲无 SDM10 专属分支
- `offline_s16_pick_selection_20261218.md` — round11 · 离线：s16 的 pick 选择链 —— 61 桶 → list → 0x37F4E0 初选 → 0x380170 桶内选 → s16
- `offline_s16_pool_whatif_20261218.md` — round11 · offline：ns1 的 25 候选 s16 池 what-if —— 「完美 pick」能不能收敛？
- `offline_s16_small_conditions_20261218.md` — round11 · offline：s16 小（/s16/≤20）的真实条件 —— anchor−T 重算、bucket↔s16 映射、旧窗盘点
- `offline_s16scale_mechanism_20261218.md` — round11 · offline：s16 /10（0x37AB44 `mov w3,#10`→`#1`）之后到底发生了什么——读点全表、三现象归因、下一枪判据
- `offline_s1c_20261217.md` — round11 · 离线：`S+1C` 写者/语义 · `#1 call=420/commit=0` · D0 归因复核
- `offline_s1m2e_modes_detail_20261218.md` — round11 · S1M2E V1.5 全部 60p 模式逐字段 + 在 S5M2X 上「造」得出来吗（纯离线）
- `offline_s1m2e_whole_path_copy_20261220.md` — round11 · offline：S1M2E 整条 60p 16:9 路径「照抄」到 S5M2X —— mode29 / mode13 全链复刻
- `offline_s30_freeze_reinterpret_20261219.md` — round11 · offline：S30 在 s98=5 冻结 →「E1-B 真闭环」的重述（状态机语义）
- `offline_s30_to_state5_20261218.md` — round11 · 离线：`S+30=s16` → 到位 → `S+4C` → `s98=5` → state5/mean 全链（S30/S34/S3C/S40 语义 · 桶30 预测）
- `offline_s6_root_cause_review_20261218.md` — round11 · offline：**S6 原路线「问题定位总评」** —— 卡在哪、已排什么、还剩什么、下一枪
- `offline_s74_scale_20261217.md` — round11 · offline：v6open 60p 的 `S+74` 超 AC —— `0x37DF60` 公式复核、s16 反推、为何推向上端与可改点
- `offline_s78_code2_reconcile_20261217.md` — round11 · 离线对账：`0x380560` 的 null-pick → code2 路径、cg/sb 对账与口径修正
- `offline_s98_2_w4_retest_20261219.md` — round11 · 离线：s98=2 是什么 / w4=20 重测有效性 / G1 限位
- `offline_s98_pulse_termination_20261218.md` — round11 · 离线：s98=5 的「脉冲」结构与 40 s 的终止（s78 1→6）
- `offline_s98_qualify_20261217.md` — round11 · 离线：`0x388f60` 资格门逐指令核对 + 单点/广域 vs `g3_150` 的 s98 两态归因
- `offline_s9_19_failure_postmortem_20261220.md` — round11 · offline：S9 #19 移植第一次上机失败 postmortem —— 整屏花 +「请关闭相机」到底哪一步/哪个没跟的件
- `offline_s9_19_final_changeset_20261220.md` — round11 · offline：S9 #19 → S5M2X V2.7 最终可执行变更单（对账 · 裁决 · 一枪）
- `offline_s9_19_port_map_s5m2x_20261220.md` — round11 · offline：外部「S5M2 V3.7 S9 #19 移植」→ S5M2X V2.7 逐对象映射与可执行变更单
- `offline_s9_af_flow_detail_20261218.md` — round11 · 离线 · S9 60p AF 数据流逐段细节 —— S9 凭什么过 PBLM 门，S5 能抄哪段
- `offline_s9_m1_dryrun_audit_20261218.md` — offline · S9 M1 22-desc 施工单 **dry-run 审计**（上机前复核）
- `offline_s9_m1_workorder_20261218.md` — offline · S9 SDM24「单身份 id24」M1 最小诊断包 — 逐条施工单
- `offline_s9_route_restart_audit_20261218.md` — offline · S9 路线重启可行性审计（792g 的 S1–S11 × 2026-12-18 现状）
- `offline_s9_s1m2e_flow_copy_20261218.md` — round11 · offline：S9 / S1M2E 的 60p 「数据流」能照搬哪条 —— 逐段对 S5
- `offline_s9_s1m2e_newpath_20261220.md` — round11 · 离线：S9 / S1M2E 的 60p 16:9 PDAF 路径 → S5M2X 还能开哪条新路（12-20 晨）
- `offline_s9_whole_path_copy_20261220.md` — round11 · 离线：S9 60p 16:9 整条路径「照抄」到 S5M2X —— 逐层全表 + 完整清单（含旧 M1 缺项）
- `offline_sdm11_mode2_detail_20261218.md` — round11 · 离线 · SDM11 重写 = S1M2E mode2（2.38:1 h1v1 60p）：字段 / 风险 / patch 单
- `offline_sdm13_shape_mechanism_20261219.md` — round11 · offline：「SDM13 形的机制」—— d1/d2→H=94、tPdaf 85/12、7-wide area 到底怎么改 PD 场
- `offline_sdm18_h1v3_revisit_20261220.md` — round11 · offline：SDM18 原地 h1v3 重审 —— 用 12-19 的 H/+8A 新认知回看 Option S
- `offline_sdm1_60p_t0_46_eq_1_20261218.md` — round11 · 离线：`T0[46]=1` → 60p 走 SDM1（h1v1，30p 原生 7-wide PDAF）可行性再核
- `offline_sdm23_transplant_plan_20261218.md` — round11 · 离线 · SDM23 的 PD 形态 → SDM10(16:9) 移植（新链路 B）施工单 + 两份报告冲突对账
- `offline_sdm_h_audit_20261219.md` — round11 · offline：24 个 SDM 的 H 自洽审计 —— 还有没有别的 H 失配？
- `offline_sensitivity_30p_vs_60p_20261218.md` — round11 · 离线：30p 能过 /s16/≤20、60p 过不了 —— d1/d2、tPdaf、area、三带到底改了什么
- `offline_slot_snapshot_h2f_20261218.md` — round11 · offline：7 槽请求环 / snapshot 副本链 / H2f（fill 读的是不是 PD_CTX[6] 的 slot6？）
- `offline_slot_switch_20261218.md` — round11 · slot 切换 / 16 槽生命周期 / 「25 valid → preview s78=5」缺口（离线）
- `offline_stageb_invalid_20261218.md` — round11 · offline：stage B「invalid 四条件」逐条复核 ＋ a1rt「nb7c 623,556 却 s16 全 0x7FFF」归因
- `offline_state7_st4_20261218.md` — round11 · 离线：`state=7` 怎么进/怎么退 —— `ST+4` 是谁写的、ST 各字段语义、与 F2「到位」的关系
- `offline_state_loop_two_main_20261218.md` — round11 · offline：state0「只跑 2 个 main 就拐进 3/4→7」—— 计数的是 other 帧（阈值 8），不是 2 个 main，也不是补丁改的
- `offline_state_phase_s98_20261217.md` — round11 · 离线：`S+0x98`（s98）状态机语义、两个 `state=0` regime 与 30p 对照
- `offline_state_sweep_d0_20261218.md` — round11 · 离线：a1rt / a1 的 state 3→4→8 扫掠 ↔ D0 轨迹对账（S30/S34/S3C/S40/T/S38）
- `offline_static_residue_cleanup_20261218.md` — round11 · offline：残余模糊节点清理 + 三报告冲突仲裁（2026-12-18 晚）
- `offline_strip_writer_60p_20261218.md` — round11 · 60p (eSM46) `entry+0x138` (strip_num) writer 专项 —— 谁写 2 / 两刀为何无效 / 下一刀
- `offline_synthesis_20261217.md` — 2026-12-17 离线并行分析 · 综合结论（7 个离线子报告）
- `offline_t0_30_to_10_byte_plan_20261219.md` — round11 · offline：`T0[30]=13→10` 的字节级推演（eSM30 → SDM10-A）
- `offline_t0_30_vs_t0_42_why_20261220.md` — round11 · offline：为什么 `T0[30] 13→10` 成功、`T0[42] 18→10` fatal —— 两条 eSM→SDM10-A 的结构差
- `offline_tpdaf_44b_mechanism_20261219.md` — round11 · offline：tPdaf / 44B 门的机制 —— 它怎么定义 PD 采样网格，是不是 SDM13「形」的病根
- `offline_tracking_loop_model_20261219.md` — round11 · offline：w4=10 追焦窗「拉风箱」的定量模型（17 轮 5↔3）与 30p 对照
- `offline_tracking_mechanism_why_20261219.md` — round11 · offline：「不自动追焦」的机制 —— 30p 的追焦链 vs H-triad FULL 16:9 REC 的场
- `offline_true_lock_fixed_candidate_20261218.md` — round11 · 离线：「真锁」的阈值条件 + 「固定候选」这个解法
- `offline_u32_relax_whatif_20261217.md` — round11 · 离线 what-if（2026-12-17）：放宽 `0x380560` u32 中心门 / 改 `0x380FB0` 阈值与 LUT 的收益边界；G3=159 验证；候选补丁排序
- `offline_unknown_fields_a_20261219.md` — round11 · SDM 未定字段（A 块）：`0x48–0x66` 16 个 u16 + `0x3a`/`0x62`/`0x78`/`0x80`/`0x86` 的读者与语义
- `offline_unknown_fields_b_20261219.md` — round11 · SDM B 块未定字段：area 头 / tail / 0x9A·0x9C / 高字节 8B·8D·8F —— 读者与语义
- `offline_usb_storm_20261217.md` — 60p 录制期 USB re-enumeration storm · 离线归因 · 2026-12-17
- `offline_v2_consistency_audit_20261219.md` — round11 · offline：V2 总纲的一致性/算术审计（红队）
- `offline_v6_g3_gap_mechanism_20261218.md` — round11 · v6/G3 的 31×/237× 差距：机理、源头、可调性
- `offline_v6_quality_20261217.md` — round11 · 离线专题：`v6`（PBLM WDATA 2-bit 质量类）语义、60p/30p 差异、终门杠杆与 U1 复核
- `offline_v6_threshold_whatif_20261217.md` — round11 · v6 终门阈值 what-if：4→2 / 4→3 的效果估计、可调点排序与 S74 收敛判据
- `offline_v6_w11_semantics_20261218.md` — round11 · 离线：`v6` 的物理含义 / 60p 的 v6 31×、`w11` 单相门、以及扩池余量
- `offline_v6gate_u1_20261217.md` — round11 · v6gate U1 离线复核 —— NOP 在 site，为什么 nb7c 只有 5.09%？
- `offline_v6open_analysis_20261217.md` — round11 · v6 门开之后：run1 强 main 的机理、run2 无 main 的归因、D0/AC 关系与下一步
- `offline_valid_history_20261218.md` — round11 · offline：全旧窗 stage-B valid 时间序列 —「gates 好但 valid≈0」先例检索 ＋ a1rt 判读
- `offline_vdout18_h1v3_preplan_20261220.md` — round11 · offline：VdOut[18] 的 h1v3 预案 —— 若 S9 #19 移植 P1 过但「半幅/花屏」，下一枪补什么
- `offline_verify_candidate_patches_20261218.md` — round11 · offline：候选单变量补丁「编码 + 语义」验证（一页纸）
- `offline_w16_reconcile_20261217.md` — round11 · 离线对账：w16 五桶 vs cg60e preview 的 39/17,162,477
- `offline_w4_write_plan_20261218.md` — round11 · 离线：`W+5C2C` 20→40（w4 10→20）1 字节补丁 —— 施工单 + 副作用审计
- `offline_why_apsc_field_flat_20261219.md` — round11 · offline：为什么 APS-C 60p 的 s16 场是「平」的，而 FULL 60p 的场是「宽」的？
- `offline_why_not_tune_params_20261218.md` — round11 · offline：为什么不能「改参数让我们用上」—— s16 / 门限 / 池子 / pick 全量可调量逐项判
- `offline_window_variance_20261217.md` — round11 · 60p 窗全量聚合 + 「main>0 vs main=0」判别（离线）
- `offline_working_config_commonality_20261219.md` — round11 · offline：收敛窗的 SDM 共同点 —— 3 个 work 配置 vs SDM10-A 的「必要配方」与下一字段
- `offline_zero_line_aiming_strategy_20261218.md` — round11 · 离线：「零线瞄准」策略 —— 预览读 s16 场 → 把 zone 盖到 /s16/≤20 的格 → REC 让 pick 选它
- `offline_zone_augment_20261218.md` — round11 · 离线：D 重建里的「zone 增补」——`0x386880` 的 count/flag、zone1 从哪来、A1/A2 覆盖与 w24
- `offline_zone_grid_mapping_fix_20261218.md` — round11 · 离线：zone 矩形 → 被扫/被选格点 idx 的映射修正（D45..4C 怎么读 · REC 为什么"对不上"）

## 附录 B · 上机数据文件（`pdmulti_*.txt` 等）

`pdmulti_*.txt` 共 63 个（32 列×50 ms 采样；列定义见各文件 `#f` 行）：

- `pdmulti_30p_full_a.txt`
- `pdmulti_30p_stock.txt`
- `pdmulti_60p_a1.txt`
- `pdmulti_60p_a1rt.txt`
- `pdmulti_60p_af_single.txt`
- `pdmulti_60p_af_wide.txt`
- `pdmulti_60p_cg60e.txt`
- `pdmulti_60p_e1.txt`
- `pdmulti_60p_e1b.txt`
- `pdmulti_60p_e1c.txt`
- `pdmulti_60p_e1d.txt`
- `pdmulti_60p_e1e.txt`
- `pdmulti_60p_e1f.txt`
- `pdmulti_60p_g3_150.txt`
- `pdmulti_60p_goodfill_rec.txt`
- `pdmulti_60p_goodprev_rec.txt`
- `pdmulti_60p_half.txt`
- `pdmulti_60p_incr.txt`
- `pdmulti_60p_np2.txt`
- `pdmulti_60p_ns1.txt`
- `pdmulti_60p_ns2.txt`
- `pdmulti_60p_ns3.txt`
- `pdmulti_60p_ns4.txt`
- `pdmulti_60p_ns6.txt`
- `pdmulti_60p_ns7.txt`
- `pdmulti_60p_ns8.txt`
- `pdmulti_60p_obs5.txt`
- `pdmulti_60p_qualfields.txt`
- `pdmulti_60p_qualfields2.txt`
- `pdmulti_60p_rt.txt`
- `pdmulti_60p_rt2.txt`
- `pdmulti_60p_s16scale.txt`
- `pdmulti_60p_s16scale2.txt`
- `pdmulti_60p_sfields.txt`
- `pdmulti_60p_sfields2.txt`
- `pdmulti_60p_sfields3.txt`
- `pdmulti_60p_sfields4.txt`
- `pdmulti_60p_stack1.txt`
- `pdmulti_60p_stock.txt`
- `pdmulti_60p_u32relax.txt`
- `pdmulti_60p_v6open.txt`
- `pdmulti_60p_v6open2.txt`
- `pdmulti_60p_v6open3.txt`
- `pdmulti_60p_v6open4.txt`
- `pdmulti_60p_w28.txt`
- `pdmulti_apsc60p_a.txt`
- `pdmulti_ashot.txt`
- `pdmulti_bshot.txt`
- `pdmulti_e1b_full_a.txt`
- `pdmulti_freeze.txt`
- `pdmulti_full_htriad_rec.txt`
- `pdmulti_full_paramfit.txt`
- `pdmulti_half_htriad.txt`
- `pdmulti_postrevert.txt`
- `pdmulti_sdm10a_esm30.txt`
- `pdmulti_sdm10a_htriad.txt`
- `pdmulti_ta_prime.txt`
- `pdmulti_tc.txt`
- `pdmulti_track_td.txt`
- `pdmulti_track_w4.txt`
- `pdmulti_track_w4b.txt`
- `pdmulti_w4_armA.txt`
- `pdmulti_w4_armB.txt`

其它 json（场景记录等）：
`d0p_fatal_scene.json` · `e1b_plane0_reads_20261219.json` · `m1_fatal_scene.json` · `sdm11_hang_scene.json` · `sdm14_garble_scene.json`

## 附录 C · 其它关键文档（非 offline）

共 189 份：

- `30p_golden_plan.md` — round11 · u277 · 30p 同口径 golden 一枪 —— v95cg（16 站）跑 30p clean 臂：适用性 / 上机计划 / 预注册判读
- `30p_vs_60p.md` — round11 · 30p 正常 vs 60p 异常：既有真机读数全量对照（u160）
- `30p_vs_fp.md` — round11 · u273 · 30p「正常」golden 对照 v95fp 同批两读 60p 纯录窗
- `443_hist_crosscheck.md` — round11 · u209：443 交付包 × 历史报告 交叉检索（PBLM/plane2、P_cur/P60、score/desc、取景 H3）
- `443_mining_af_pd_evf.md` — round11 · u184：443 交付包「考古 / 对照」— 当前 AF/PD/取景问题
- `6f0_cause_or_effect.md` — round11 · `ctx+0x6F0` 因果方向、全部写者与 `0x34D870`/eSM→T0→SDM 核对（u132）
- `9ec_b8_deep.md` — round11 · u266 — `cam+0x9EC` 是什么 / `mode=2` 与 `0x1500DC0` 行表 / B8 行 1↔4 的离线深挖
- `AF_PRINCIPLE_FINAL_20261219.md` — 对焦原理 · 终版
- `AF_PRINCIPLE_FINAL_V2_20261219.md` — ⚠ 审计勘误（2026-12-19，v2.1）
- `AF_PRINCIPLE_FINAL_V3_20261219.md` — 对焦原理 · 终版总纲 v3（2026-12-19 全天 → 深夜合并口径）
- `ALL_NODE_MAP_20261218.md` — round11 · ALL_NODE_MAP_20261218
- `BACKFILL_11945_NOTE.md` — BACKFILL_11945_NOTE（2026-12-15 18:30 回填记录）
- `BACKFILL_11946_NOTE.md` — BACKFILL_11946_NOTE（2026-12-15 晚间回填记录）
- `BACKFILL_11947_NOTE.md` — BACKFILL_11947_NOTE（2026-12-16 凌晨回填记录）
- `BACKFILL_11948_NOTE.md` — BACKFILL_11948_NOTE（2026-12-16 凌晨 2 回填记录）
- `BACKFILL_11949_NOTE.md` — BACKFILL_11949_NOTE（2026-12-16 上午回填记录）
- `BACKFILL_11950_NOTE.md` — BACKFILL 119.50 NOTE（u208，2026-12-16 18:10 后）
- `BACKFILL_11951_NOTE.md` — BACKFILL 119.51 NOTE（u226，2026-12-16 20:4x）
- `BACKFILL_11952_NOTE.md` — BACKFILL 119.52 NOTE（u229，2026-12-16 20:5x）
- `BACKFILL_11953_NOTE.md` — BACKFILL 119.53 NOTE（u247，2026-12-16 23:5x）
- `BACKFILL_11954_NOTE.md` — BACKFILL 119.54 NOTE（u269，2026-12-17）
- `HANDOVER_20261217_1345.md` — ROUND11 交接 · 2026-12-17 13:45（新会话接手用）
- `HANDOVER_20261217_1845.md` — ROUND11 交接 · 2026-12-17 18:45（新会话接手用）
- `MASTER_CHAIN_BIBLE_20261218.md` — round11 · MASTER_CHAIN_BIBLE_20261218
- `NEXT_PLAN.md` — round11 四代理汇总 + 下一轮方案（2026-12-15 13:2x）
- `NEXT_SHOT_PLAN_20261218.md` — round11 · NEXT_SHOT_PLAN_20261218 — a1rt 之后「下一枪」统一执行单
- `ONCAMERA_PLAN_20261219.md` — 上机计划 · 2026-12-19 夜（E1-B 收尾 + 判别枪）
- `ONCAMPAIGN_20261216.md` — round11 · 2026-12-16 上机总手册（FULL 16:9 59.94p 真 PDAF + 取景满幅）
- `OPEN_QUESTIONS_20261217.md` — 整个链路的未明白清单 · 2026-12-17 20:15
- `PATH_FULL_60P_20261220.md` — PATH — FULL 16:9 60p 真 PDAF 路径（2026-12-20 08:40）
- `PHASE_REPORT_20261219_20261220.md` — 阶段报告 · S5M2X「FULL 16:9 60p 真 PDAF」攻关
- `PROBLEM_SOLUTION_SYNTHESIS_20261219.md` — 问题定义总纲 — 60p FULL 16:9 真 PDAF：卡在哪、怎么解
- `README.md` — round11 · 第 0 步 0 变量基线（真机只读）— 2026-12-15 10:47–10:50
- `RETRO_443_INDEX_20261215.md` — 指针 · round11 复盘（823）
- `SUMMARY_20261218_evening_1910.md` — 2026-12-18 汇总 · 60p 真 PDAF：今天到哪了 / 为什么还没找到原因
- `WIN_CONFIG_20261219.md` — WIN CONFIG · 2026-12-19 22:37 —— FULL 16:9 60p PDAF 首次达成
- `a4_anchors.md` — round11 · u221：`S+A4` 轮换（recval0 0↔4）与 A4=1 死锁；anchors 三同 0x4980 / w22=ctx+0x38
- `acceptance_static.md` — round11 · u211：验收 + 非回归静态预研（F 光圈门 / 静照路径 / 1080 文件 / 30p 正对照 / 验收执行单）
- `af_flow_full.md` — round11 · 60p AF 全流程端到端盘点（u179-flow）
- `af_loop_60p_vs_30p.md` — round11 离线分析：AF 主循环调用链 与 60p vs 30p 差异（u110）
- `af_nofocus_60p.md` — round11 · 60p「不合焦/录像不带追焦」：`0x3830A0` 两出口与驱动链、PD 值语义、30p 对照缺口（u152）
- `af_random_60p.md` — round11 · 60p AF「对焦逻辑不对、合焦/追焦随机」：`out+0x80` 全码表、other 成因、PD 节拍与候选修法（u149）
- `af_state_machine.md` — AF 主状态机 `0x33AC40` 离线分析（round11 / u108-state）
- `afzone_cmd_cov.md` — round11 · u191：AF 区/模式 → `D+0x58`/`B8`/`mode` 映射；cmd1/8 覆盖 vs cmd9；u152 对照
- `b2_reassess.md` — round11 · u236 — B-2 重评估：SDM10 的 PD 形态/参数 → CE/PD 抽取 → raw stats 与门通过
- `baseline30p_state.md` — round11 · 30p「正常」基线对照：30p 的状态/目标/驱动到底长什么样，g3thr_100 后像不像
- `c9_estimate.md` — round11 · u268 · v95c9 录制窗的 Y1/main 估计 · H1 定量 · s16 主路/D 路
- `c9_probe_plan.md` — round11 · v9.5-c9 上机计划与判读速查 —— ctx+560 的 9 被谁清 / 为何 0x364350 没看到
- `c9_result_analyze.md` — round11 · v95c9 结果分析 —— cmd9 首次“全链命中” / 数字对账 / v95drv `cmdh_9=0` 的批窗口裁定
- `cand_target_review.md` — round11 · u216：候选 (24,10,434) 的 record/base、mode2 表 (0x78E830/0x78ED00)、anchors 退化与 19808 判读
- `cg_probe_plan.md` — round11 · u275 · v95cg — 一窗同采「状态 + PBLM 门 + 候选级 + 计数」上机计划 / 判读速查
- `chain_full_v4_20261216.md` — round11 · 全链路 v4 总账：60p（FULL 16:9 59.94p）PDAF + 取景
- `chain_master_20261216.md` — round11 · 全链路总表：FULL 16:9 59.94p（60p）PDAF / 取景攻关（u197-chainmaster）
- `compare30p_accept_v2.md` — round11 · u228：30p 对照预期表（v95pb / v95pd4）＋验收执行单 v2＋试错台账续＋不投清单合并
- `config_audit_20261217.md` — 2026-12-17 配置审计（console 直读路线，今天实际写的/读回的）
- `console_handoff_20261217.md` — USB-C 调试控制台（04da:2380）交接文档 · 2026-12-17
- `conv_probe_plan.md` — round11 · v9.5-conv 上机计划：PD 驱动量输入/输出 + fast-path（60p/30p × 录制/预览 2×2）
- `d38_9ec_resolve.md` — round11 · u267 — `cam+0xD38` / 9EC 收束：D38 是什么、30p 的「B8=1 却 s98=3/CALL」悖论怎么裁
- `d38_bootstrap.md` — round11 离线分析：D38 自举环 / D3C / D40 / byte264 / 0x7a8 / 0x9EC / B92 — u120-d38boot
- `d38_command_chain.md` — round11 离线分析：D38 命令链（`0x936A80` / `0x937050` / 事件源）— u113-d38cmd
- `d56_closure.md` — round11 · u223：`D+0x56` 闭合——w13 的 **pre-clamp** 语义、`0x3864d4` 大区支、`GATE=40` 的硬约束
- `daily_20261217_console_noprobe.md` — 2026-12-17 全天读数汇编 · console 直读（无探针）路线
- `decompile_deep.md` — round11 · u157 离线反编译深挖：eSM 写者、`0x3830A0` 出口全解、`0x364350`/`ctx+0x560`、`0x384020`、u152↔u155 复盘
- `decompile_deep2.md` — round11 · u162 离线深挖 2：`0x389390` 全控制流、`0x376940` 事件循环、eSM 写者复核
- `dispatch_lens_chain.md` — round11 · u263 · dispatch→lens 下发链 + “抽动一次就停”静态候选
- `drive_predict.md` — round11 · u212：pd4 驱动预测 —— `0x3830A0` 期望量、state0→CALL、`S+74` 哨兵 vs `S+B0=19808`、cmd1/8、真 main 时序
- `drop_probe_plan.md` — round11 · v9.5-drop 上机计划：掉点门 D1..D5 + out+0x80 直方图 + S12/S17/S16 + re-arm（60p 两臂 + 30p 可选）
- `dropout_analysis.md` — round11 · u167 离线深挖：`0x388310` 之后掉点路径、C1/C2/C3 逐门复核、eSM 写者线与最小探针
- `drv_probe_plan.md` — round11 · v9.5-drv 上机计划与判读速查 —— CALL 数 / Y1=39 归因 / D0 多拍 / ctx+57C vs S+38 / cmd 码
- `drv_result_analyze.md` — round11 · v95drv 结果分析 — D0 矛盾 / CALL→cmd9 / main 30 归因 / 下一步
- `eep_v6_eep_w16_plan.md` — round11 · eep_v6 / eep_w16 上机计划 —— v6 终门阈值（首选）/ G3 阈值（备选）EEP 单变量
- `elem_stats_deep.md` — round11 · u233 — ELEM 12×u16 逐字段语义、h1v3↔h1v1 对照、v8 双尾与 6 级门通过率
- `entry_gate_y1.md` — round11 · u220：`0x389390` 入口门全流程 —— w20/w21/S+98/S+6D/elapsed 与 Y1=39、CALL 上界
- `evf2_probe_plan.md` — round11 · v9.5-evf2 安全版 A1 运行期 eSM 探针上机计划（6 站点两批；60p 主判 + 30p 正对照）
- `evf_ce_imgpipe.md` — round11 · CE imgpipe / RSZ / IPU 源窗与缩放、LDIV/h-mix、H3 vs H3′ 的最新离线判断（u192）
- `evf_h3_decompile.md` — round11 · 取景左半 H3 vs H3′-out 的反编译裁决：CE imgpipe/RSZ、LDIV 配置链、VIF 显示链与 v95geom3 站点（u200）
- `evf_h3_fix_offline.md` — round11 · 取景 H3 修法离线评估：H3 机制、要改的字段/写者/时机、v95geom3 判据与备选路线（u248）
- `evf_left_half_deep.md` — round11 · 取景左半深挖：3042 归属、请求构造器、显示几何链与修法（u158）
- `evf_lefthalf_fix.md` — round11 · 取景（EVF/LCD）左半精确机制、修复候选与最小验证（u148）
- `evf_probe_plan.md` — round11 · v9.5-evf 上机计划（取景左半 + A1 运行期 eSM / 3042 载体；7 站点两批；60p 主判 + 30p 正对照）
- `evf_upstream_3042.md` — round11 · 3042/3032 上游归属：VdOut/SDM H_win 的真实读者、960×640 的来源、VIF/DISP 裁剪与 H3/H3′（u182）
- `exit_probe_plan.md` — round11 · v9.5-exit 上机计划：早退门 + 提交/下游出口（60p 主判 + 30p 正对照）
- `external_s5m2_1080p_pdaf_s9port_report_20261220.md` — LUMIX DC-S5M2 1080p 相位对焦（S9 #19 模式移植）技术总结与虚拟机测试报告
- `face_switch_review.md` — round11 · u254 — face 选择复核：`arg10` 是「每趟 pass 的 desc 字段」，不是轮级 face；「上轮 face0」读法不成立
- `fastpath_dup_analysis.md` — round11 · u165 离线核验：pg60 90% 主出口 = fast-path？`W04/06/24/34` 共享块、`S+A8/AC` 限位、`W34>100` 过冲、NOP-2 去 dup 是否有害
- `fd_source_geom.md` — round11 · FD 源宽/发布几何静态深挖：`0x102C6E0`/`0x102C4D0`/state `0x1_17CE84B8`/`0x1_17053F10`（u174）
- `final_config_acceptance.md` — round11 · 最终配置与验收：最小可交付集、D1 评估、风险清单、验收矩阵与历史复盘（u161）
- `fix_preresearch.md` — round11 · u213 修法预研：plane2/bit 空 → score=0 的候选修法树（v95pb 上机前）
- `flow_master_v2_20261216.md` — round11 · 流程总梳理 v2：FULL 16:9 59.94p（60p）PDAF + 取景 —— 一步一步
- `flow_master_v3_20261216.md` — round11 · 流程总梳理 v3：FULL 16:9 59.94p（60p）PDAF + 取景 —— 一步一步（并入 20:33 v95pb）
- `fp_probe_plan.md` — round11 · u270 · v95fp 同批两读「纯录制窗」探针 — 上机计划 / 判读速查
- `fp_result_analyze.md` — round11 · u271 — v95fp 结果分析：state 直方图（抽动两下就停）/ D0 环口径修正 / main=4×Y1 与 s16=2
- `g2_probe_plan.md` — round11 · g2 探针上机计划 / 判读速查（v9.5-g2 / v95g2）
- `g3thr_impact_audit.md` — round11 · u251 — g3thr_100 影响面审计：是不是全局的？30p/静照会不会被改？能不能条件化？最终修法形态
- `g3thr_review.md` — round11 · u243 — g3thr_100 复盘：计数对账 / G3 150→100 的效应 / “没有任何对焦动作”的机制
- `gap_review_20261216.md` — round11 · 全盘缺口复盘（u244）— 并入 g3thr_100 轮 + P0-1 行为轮
- `gate_block_deep.md` — round11 · u231 — 6 级门 × v95pb 计数器逐级对账：`nbb8` 到底是什么、h1v3 卡在哪一级、30p 对照与「主路 face」核实
- `gate_loss_semantics.md` — round11 · u278 — PBLM 门 loss 语义：patb 34.95% / v6fail 23.22% / nb7c 26.25% 是什么、"能不能正当救"、30p 与 S9 对照
- `geom2_probe_plan.md` — round11 · v9.5-geom2 上机计划：修正 FD 读点（desc+0x50/+0x54 真 W/H）+ PUB/GW 保留 + Y 右半采样
- `geom3_probe_plan.md` — round11 · v9.5-geom3 上机计划：同拍裁决 H3（源/配置半幅）vs H3′-out（输出侧半幅）
- `geom_probe_plan.md` — round11 · v9.5-geom 上机计划：取景左半几何归属（PUB 发布几何 / FD 源宽 / GW 画布）
- `grid_4119_4113.md` — round11 · u195：41×19 vs 41×13 选区方式审读——与 `0x380560` 无候选/预筛失败的关系
- `h1_flow_and_d40.md` — round11 离线分析：H1 控制流 / idle 矛盾 / D3C / D40 / D38=3 条件复核 / r6-A 覆盖 — u117-h1flow
- `h1v3_final_scope.md` — round11 · h1v3 最终交付口径：PD 数据来源、最终配置候选、验收与历史复盘（u146）
- `h3_shadow_60p.md` — round11 · H3 精确机制：`0x37DE40` 为何 99.2% 命中 `byte0=0`（mini4 60p vs 30p）
- `h5_fix_design.md` — round11 · H5 修复设计：live P_obj 键漂移（`0x37D7F4` / `0x37DCE8` / `0x37DE40`）
- `hb_dup_f40.md` — round11 · H-B 闭环：S16 dup 门 / f40 写者 / P+0xAC 冻结 / 30p 对照 与 单变量修法（u144）
- `hist_443_60p_sweep.md` — round11 · u258 — 443 旧料大范围扫：60p PDAF / S9·S1M2E / 驱动链 / 已试已否
- `hist_keyword_search.md` — round11 · u257 — 历史关键词检索：v95drv 轮的地址/量/命令码/现象在旧文里有没有讲过
- `hist_symptom_search.md` — round11 · 历史症状检索：没有对焦动作 / 镜头不动 / 不合焦 / 不对焦
- `invalid_s16_deep.md` — round11 · u232 — invalid 99.4% → s16=0x7FFF → 0x37DF60 mode2：逐指令机制、两轮对账与「自锁」链核验
- `l3_path_analysis.md` — L3 路径离线分析：pathB、6F0/706/700/CD74658、w24 与 E4 判读（round11）
- `lens_chain_esm.md` — round11 · u175 离线核验：C5 命令下发链（cam+A18.. → lens/CSIO8）、eSM 写者（cam+0x17E4）、30p 表与 30p 活动行
- `main_earlyexit.md` — round11 · u272 · v95fp 干净窗主路早退定位：`0x380FB0` 的「4712 → 2」
- `main_s74_analyze.md` — round11 · u241 — `v6gate_skip` 读数解剖：main=1093（全 code1）从哪来、`S+74=48016` 怎么来、s98 4/5、main↔u32 对账
- `main_score_reconcile.md` — round11 · u206：`main 76.9%` × `score 100% fail` 对账——`0x381D90` 返回流、0.533 门、`x27`/arg6、S78/S74、`1128 / 39 / 40`
- `mini3_plan.md` — mini3（v9.5-mini3 / v95mini3）上机与判读计划
- `mini4_plan.md` — mini4（v9.5-mini4 / v95mini4）上机与判读计划
- `mini5_plan.md` — mini5（v9.5-mini5 / v95mini5）上机与判读计划（H3 同键遮蔽 vs H5 P_obj 键漂移）
- `mini6_plan.md` — mini6（v9.5-mini6 / v95mini6）上机与判读计划（NOP 后 W20A nz=1：H-A / H-B / H-C 最小验证）
- `mode2_u32.md` — round11 · u222：mode2 的 A 轴/表（ctx+0x4A → P+0x8A → 0x78E830/0x78ED00）与 u32 质量门（block+0x628 / 0x37AB94 / 0x37EEF0）
- `mx_probe_plan.md` — round11 · v9.5-mx 上机计划与判读速查 —— S+A4/B4 死锁 / s16·u32 状态 / P_cur 锚点行码
- `nop_w20_timing.md` — round11 · NOP@0x37DCE8 后 W20A 仅 1/995：`0x389390` 内时序核对与 mini5/NOP 对账（u142）
- `nx_probe_plan.md` — round11 · v9.5-nx 上机计划 —— nbb8 中段 4 门分裂 + v6/v8/w16 直方图 + GATE S+A4↔arg10 同拍 + 最小 Y1
- `other5_state8.md` — round11 · u181：`out+0x80=5`（other）与 `state=8` 的来源、因果、30p 对照
- `out_gates_review.md` — round11 · u255 — `out` 门复核：G_A/F_A 越界（Unicorn 实证）、`out` 表达式与范围、code1↔out[0]、main→CALL 逐门
- `p_and_98.md` — round11 离线分析：P（`0x37DE40`）与 98 状态机（`0x389010`）
- `payload_block_chain.md` — round11 · u199：PD payload 写入链、block0/1 与 desc 表、4-phase 平面、T/行码/mode 与 `S+74`
- `payload_producer.md` — round11 · u202：PD payload producer — 0xE2B0 载荷的写入链、plane2、flag/recval 与 60p `recval0=0`
- `pb_probe_plan.md` — round11 · v9.5-pb 上机计划：PBLM producer 门控一枪定门（60p 组 + 30p 组）
- `pblm_gate_static.md` — round11 · u207 — PBLM gate 静态拆解：`0x714820` 的元素门、x4 阈值来源、60p/30p 期望与 S9/S1M2E 对照
- `pcur_s74_sentinel.md` — round11 · u205：`P+0x58=2` / `P60=0` / `S+74=0xFF800000` 哨兵 与 `S+B0=19808` 判读
- `pd2_probe_plan.md` — round11 · v9.5-pd2 上机计划：PD_CTX 冷热/面0 + P+0xB0 + 0x380560 预筛 + state 直方图 + re-arm caller（60p 组 + 30p 组）
- `pd3_probe_plan.md` — round11 · v9.5-pd3 上机计划：一枪定 A/B/C/D（SCORE 细站 + BLK 块表/P_cur + S78×state + 门/状态站；60p 组 + 30p 组）
- `pd44b_acceptance.md` — round11 · 44B / PD 配置家族语义（u184 H06）+ 验收矩阵定稿 + “每一步判据总表”
- `pd4_probe_plan.md` — round11 · v9.5-pd4 上机计划：运行期位表/plane2 扫描一枪定 A/B/C（60p 组 + 30p 组）
- `pd_consume_proof.md` — round11 · PD 消费证明：`0x388100`、`0x388310` 与 30p/60p 判读
- `pd_value_drive.md` — round11 · u159：PD 值语义与 `0x3830A0` 驱动量公式（`S+B0/D0/74/30/3C/50`、NOP-2、eSM=42）
- `pdaf_other_modes.md` — round11 · 其它「PDAF 正常」模式的配置研究：30p FHD / APS-C 1080p60 / 6K60 live vs 我们的 FULL 60p（h1v3 SDM10）
- `pdshape_other5.md` — round11 · u183：`other=5` 的 PD 形态/zone 归因、u152 复核与 B-2 优先级
- `planb_60p.md` — round11 · Plan B：60p 不走 `w24==3` 时的替代入口、0x33D408 生成条件与最小干预
- `plane_38dd88.md` — round11 · `0x38DD88` 平面逐函数分析：`0x38DEF0` 状态机 → `0x38DD80` → `0x389390(0)` → `0x388100`
- `post_s16_chain.md` — round11 · u252 — `s16=1174` 之后到镜头动：`out` 估计、`0x388538→CALL` 逐步条件、上轮对照、下一枪
- `postgate_phase.md` — round11 · 门后相位：`0x388100` ret0 之后 AF 侧数据流、30p/60p 分支、44B 关系与 60p 验收
- `postgate_probe_plan.md` — postgate（v9.5-postgate / v95postgate）上机与判读计划（门后：Q1 0x381D90 / Q2 out+0x80 / Q3 S 字段 / Q4 0x3830A0 / Q5 gate 分支+0x382CF0）
- `pring_60p.md` — round11 · P_ring（`0x37DE40`）与 16 槽 AF 帧环：60p 为什么几乎恒 0（u136）
- `prov_probe_plan.md` — round11 · v9.5-prov 上机计划（来源归属 + 新鲜度；11 站点两批；60p 主判 + 30p 正对照）
- `r6_hook_plan.md` — round11 · r6 探针 hook 清单设计（u113 P0/P1；**不构建**）
- `r6a_hook_audit.md` — v9.4a-r6A hook 破坏性审计（30p / 60p D38=3 路径）
- `r6b_plan.md` — round11 · v9.4a-r6B 上机方案：event 0x11 上游 + 下游入口锚点（一次判死）
- `rate_38_why.md` — round11 · 为什么本轮 `0x3830A0` 只有 38 次（v95conv 60p 两轮）——离线归因、静态判别与上机最小读点
- `read_v95nx_pair_fix.md` — round11 · u249 — v95nx 读侧 `_pair` / `gate.total` / verdict 修正：5 轮重算 + 恒等式闭合
- `reading_reconcile.md` — round11 · u214：7 处读数不一致对账（静态 + JSON + 公式回放）
- `reconcile_443.md` — 对账：443 §119（旧结论） vs 2026-12-15 下午离线（u108/u110/u113/u114/u117/u118）
- `round_diff_audit.md` — round11 · u264 — 四轮同配置差异审计：B8/9EC、S98 相位、场景 s16，还是探针 hook？
- `row109_audit.md` — round11 · row109.eSM 4B 候选（46→42）审计与上机前只读判据（u164）
- `s16_measure.md` — round11 · u245 — s16 测量：来源/位置、0x37DF60 入参、g3thr 轮的 T 候选与「合焦 / 卡住」判据
- `s16_probe_plan.md` — round11 · v9.5-s16 上机计划 —— 0x381160 BL hook 直读 s16 / T / base / mode（单站单批）
- `s1m2e_60p_sweep.md` — round11 · S1M2E / S1M2 / S1R2 / G9M2 / S9 的 60p PDAF 对照扫读（纯离线）
- `s74_probe_plan.md` — round11 · v9.5-s74 上机计划：`S+74` 越界（A–E 分辨）+ S0b 死后读 P_ring（60p afzone/D58=4 + 30p 对照）
- `s74_range_why.md` — round11 · u188：`S+74` 越界与 PD→位置换算（`0x37DF60` / `0x37C400` / 锚点 / 44B·h-v）
- `s98_contradiction.md` — round11 · u253 — v95s16 `s98=0` × 953 次 0x381160 hook 的「矛盾」：读侧核对、第二条入口、结论与下一枪
- `s98_w20_60p.md` — round11 · W20A（`0x389860`）采样语义、98 状态机卡点与 60p w20=0 归因（u134）
- `s9_copy_plan.md` — round11 · u279 — 「S9 60p 照抄」可执行方案：全量配置清单 · S5 现值逐项差 · 门约束 · 第一枪
- `s9_s1m2e_candidate.md` — round11 · u274 — S9 / S1M2E 的「候选判断」对照：**同一套候选阈，瓶颈在 PBLM 入料**
- `sb0_47728_origin.md` — round11 · u173：`S+B0=47728` 的来源、W06 运行期写者与 `0x0F875C00` 块语义
- `sb0_clamp_hold.md` — round11 · u237 — `S+B0` 的写者、clamp 与 hold：`0x38A290`(arm) / `0x388A04` / `0x387F18` / `0x3843B0` / `0x3830A0`
- `sb_probe_plan.md` — round11 · u276 · v95sb — stage B invalid 4 条件归因 上机计划 / 判读速查
- `score_bitrow.md` — round11 · u190：`0x380560` 位表/score 与 `T[row]`/行码/锚点——60p 越界与 main 35% 判读
- `score_zero_root.md` — round11 · u194：`0x380560` score=0 的直接机制、位表读法与 state0=96.5% 对账
- `sdm23_route.md` — round11 · SDM23 原生 h1v3 路线（路 B）离线核对：字段、345 复盘、改 16:9 1080 的最小改动与判据
- `state0_misc.md` — round11 · u196：`state0=96.5%` 停泊机制、`S+A4`/`P+0xB0` 时序、`0x380560` 计数口径、zone/W 与“不合焦”机制图
- `state18_source.md` — round11 · state18 来源与状态机复核（clean r5 口径）
- `state_inputs_30p_vs_60p.md` — round11 · 30p vs 60p 输入差异与 state18 生成/分派路径（u128-stateinput）
- `state_leave_60p.md` — round11 · 60p 里 state 18 为何留不住 / 谁把 state 写成 2·3·4（u131）
- `state_machine_3843b0.md` — round11 · u187：`0x3843B0` 全函数（PD 扫描/镜头驱动状态机）——state 0..8 语义、转移图、60p state=8 / 30p state=0、"抽一下"与"main 不合焦"
- `target_ac_why.md` — round11 · u177：`S+B0=42081(=AC)` 的成因链——PD 目标为何越界/为何这轮被钳到 AC（v95conv 两轮 + 静态复核）
- `target_offline_diff.md` — round11 · u230：30p×60p 目标链输入离线判定、B0 反推与 v95mx 两臂判读树
- `tbl3_d38_gates.md` — round11 离线分析：`0x7DD3B0` 状态机 / `0x937540` 流水线 / CMD=3→D38=3 全门 — u114-tbl3
- `trial_error_ledger.md` — round11 · 试错台账（Trial-Error Ledger）
- `v6_origin.md` — round11 · u235 — `v6`（`u32@4[7:6]`）的出身、2-bit 语义、60p/30p 差、`0x714B6C–7C` 终门与修法排序
- `v6gate_result_analyze.md` — round11 · u240 — v6gate_skip 读数分析：NOP 生效了吗？main 怎么回来的？
- `v6gate_skip_plan.md` — round11 · v6gate_skip 上机计划 —— v6 终门 `b.ls → NOP`（4B 代码补丁，跨电源周期）
- `w06_w34_patches.md` — round11 · 两个单变量补丁包：W06 跳过（4 B 代码）+ W34=100（2 B 数据）——构建/验收/决策树
- `w20_60p_gate.md` — round11 · `0x389390` 的 w20 判定逐门复核与 60p 新卡点候选（u133）
- `why_state18_60p.md` — round11 · 为什么 60p 录制期 state=18 只有 2 次、30p 有 445 次（u129）
- `window_rebuild.md` — round11 · u265 · 窗口重建：四轮 pre_hole / 批时间戳 / “B 后录制窗”关键数字
- `wraw_source.md` — round11 · u224 — W_raw/H_raw 的源与算式、v8 语义、cam+0xCC4，以及「45 是不是 bug」的裁决
- `zone_d_desc.md` — round11 · u219：`D+0x56` / `D+0x45..0x53` / `D+0x58` 拆解——`0x385CE0` 区域重建、zone 数 1 vs 2、arg6 与 u206「失败路清 zone」复核
