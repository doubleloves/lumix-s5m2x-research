# round11 · 离线专题：block1 的 462 bit 是谁写的？——来源、block0 空/block1 有数据、41×19 网格与下一枪直读

> 2026-12-17 · **全程只读离线**：未连相机、未 stage/apply、未改任何别的文件（只写本文件）。
> 证据级：**◆** 逐指令/逐字节/读数直算 ｜ **◇** 控制流+读数自洽的推断 ｜ **○** 待证（缺同拍 live 值）
> 地址口径：`file`=app 镜像偏移；`VA=file+0x1_1CA36000`；`PA=VA+0x3_00000000`（下文 PA 都写 `0x4_…`）。
> `PD_CTX[6]`=VA `0x1_15C77550`/PA `0x4_15C77550`；`S=0x1_15C893D8`；`W=0x1_0F870000`；`cam=0x1_172BC3E0`；`PD_CTX[6]+0xC718`=block1=PA `0x4_15C83C68`。
> 输入：`work/round11/{pdctx60_*.raw, sb_console_h1.json, cg_read_h1.json, offline_block1_dup_20261217.md, offline_pd_quality_20261217.md, offline_reconcile_20261217.md, offline_esm_rows_20261217.md, payload_block_chain.md, payload_producer.md, score_bitrow.md, sb_probe_plan.md, daily_20261217_console_noprobe.md, pdmulti_60p_incr.txt, pdmulti_60p_sfields.txt}`；`analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md` §119.50.4 / §119.51.4 / §119.52.4 / §119.54；`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）。

---

## 0. 一页纸（先看这里）

> **一句话**：16:04 快照里 block1 的 462 bit / 351 格 / s16[21]=−1109 是 **eSM46→T0[46]=10→SDM10 (h1v3)** 的 PBLM 产物（经 `0x379AE0` 重建）；block0 空**不是**“没被选中”，而是 producer 给的 face0 那 4-phase 半全 invalid；15:19 sb 窗与 16:04 快照**不是同一轮**（且快照很可能是预览期而不是录窗帧）；h1v3 8-wide 与 41×19 网格**没有失配证据**；录制窗里**确实有 PD 进来**（sb 窗 338 个 block 重建 ≈169 次冷完成），卡的是 s16/u32 质量与门。

| # | 问题 | 回答（◆/◇/○） |
|---:|---|---|
| Q1 | block1 是谁写的？来自哪个 eSM/SDM？ | **◆ 写入链**：`0x8BC0D0→0x713580→0x714820`（PBLM 任务，DTO 的 plane0/1/2 两块 f=0/f=1 都写）→ `0x37AF10` 冷路径 `memcpy 0xE2B0` → `0x379AE0` stage B（s16/u32）+ stage C（bit←plane2）→ `PD_CTX[6]+0xC718`。**◆ 来源**：只有 `eSM46→T0[46]=10→SDM10` h1v3 过得了 `pblm_pas`（SDM18 在 `0x7F1BF8` f0c=0 / `0x7F1C00` +0xA4=0 就 return；旧 prov：PB 入口 SDM10=897=8.3%、**SDM18=0**）。⇒ 录制/预览窗里**确有 eSM46 h1v3 的 PD 载荷在进**，不是“无 PD”。 |
| Q1b | 16:04 快照是“录窗帧”吗？ | **◇ 不是**：16:03 `pdmulti_60p_incr`（110.405 s）的最后 **71.7 s（1434/2200 拍）是 mode0 预览（eSM46）**；快照在 trace 结束（16:03:50）后 12 s（16:04:02–03）。最可能是**预览期**的 eSM46→SDM10 结果。○ 无同拍 mode 直读。 |
| Q2 | 15:19 sb 窗 与 16:04 快照是同一轮吗？ | **◆ 不是**。sb=15:17:30–15:19:03 的 clean 10 s 60p 录窗（独立 boot；EL3 服务模式链装 S6+G3 + v95sb A+B）；16:04=另一 boot、console `pdwrite` 分步装栈后的 idle 快照（无探针）。**不能把 7.68% 与 45.1% 直接相乘/对号**；但数量级自洽（§2.3）。 |
| Q2b | 那录制时有没有 PD 进？ | **◆ 有**：sb 窗 10 s 内 `sbblk_n=338`（stage-B block 循环）→ 若两 flag=1（16:04 就是：flag0=flag1=1）≈ **169 次 `0x379AE0` 冷完成** → 每次要一个 PBLM 载荷（`0x37AF10` 冷路径）⇒ 录窗里 eSM46→SDM10 的 PBLM 产数在跑。旧 prov pb 的 `0x714820` 454 次/10 s（45/s）同量级（另一轮）。 |
| Q3 | block0 为什么空、block1 为什么有数据？ | **◆ 不是“选错块没评到”**：`S+A4=0 → desc0` → 趟0 `arg10=arg11=0`（block0）；**趟1 `arg10=1, arg11=0`（block1\|block0，8-bit OR，必跑）**。两 `flag=1`、`head0=0/head1=2`、两块 `+A/+C=626/449` 都同 ⇒ **两块都被 0x379AE0 重建过**。block0 空是因为 **producer 给 face0 的内容全 invalid**：plane2 全 0→bit0=0；plane0 全 0x7FFF→s16 全 0x7FFF；u32 应=3。**○** 为何 face0 这半全丢（8-wide 两半归属？face0 的 PBLM 元素 W_raw=45 vs face1=43 全不过门？）→ 下一枪读 plane0/1 + W_raw。 |
| Q4 | h1v3 8-wide 与 41×19 网格匹配吗？ | **◆ block1 这一半没有失配证据**：s16[21]=**row0,col21**（idx=21）；bit 351 格/462 位、逐 phase [118,106,121,117] 均衡、**19 行全有值**（8–26 格/行）、41 列全有；bit↔plane2 逐相位 **234/234** 全等；H=19 实填（非 13 行）；W_raw=45/43→W=41 中心窗（u224）自洽。唯一“8-wide 异常”是 **block0 那半全空**（§4）。 |
| Q5 | 下一枪直读读什么、判据？ | 见 §5：同 boot、同拍 pdmulti 记 s78/mode/S+A4 → mmap 读 **block0+block1 各 0x186C**（含 u32[779]、s16[779]、bit、第二表）+ **plane0/1/2 六张全 0x1AB8** + flags/S/state/W/desc/zone/retry；判据 **K1–K7**。 |

**本轮相对三篇 `offline_*` 的新增/修正**（避免误读）：① 16:04 快照落在 incr trace 结束后的 **preview 段**（◇）→ 不能当“录窗帧”；② sb 窗 338 block 重建 → **169 次冷完成**（◆ 计数）→ 录窗确有 PBLM 产数；③ block0/1 不对称与旧轮 **face1 主导**一致（v95pb `nb7c` f0=55/f1=455；`face_hist=[0,953]` 全是 face1）→ 不是 16:04 独有；④ 复算细节：idx21 的 **mask=0** 但 5×3 窗分=9；4phase1 的 45 个 1 里 **2 个在带边列（idx 133/136）**、43 个映到有效格；row0 前 40 格窗分>4 复算为 **25** 格（前报 23，差 2；不影响结论）。

---

## 1. block1 的数据来源（逐链）

### 1.1 写入链（◆）

```
0x8BC0D0（PBLM job 提交：memset DTO 0xE2B0、组 job、0x714670 发 RTOS DTQ）
  └→ 0x713580（iefw_pblm 任务）跑 PBLM 硬件 → 0x714820(job, 结果数组 puVar18+0x21800, DTO)
       f=0: 结果数组 +0x21800 → DTO plane0 +0x14 / plane1 +0x1ACC / plane2 +0x3584
       f=1: 结果数组 +0x358A0 → DTO 同三面 +0x5038
       同时写 DTO+0xADE0(flag0)/+0xADE4(recval0)/+0xADE8(flag1)/+0xADEC(recval1)
  └→ 0x37AF10 完成回调（status==0 冷路径）
       memcpy(PD_CTX[slot]+8 ← DTO, 0xE2B0)
       → 0x379AE0：stage B（读 plane0/1 + 中间图 → s16[779] @block+0x10、u32[779] @block+0x628）
                   stage C（读 plane2 → bit[779] @block+0x1254）
       → s16 delta（req+0xC4 加到 s16!=0x7FFF 的格）→ status=1 → 0x37DC50 快照 → 公共尾再整拷 block1
```

- `0x714820` 的 f 循环在 `stp x19,x20` 之后 `x10=0` 起（`0x7148c4`），`x3 += 0x5038`、`x4 += 0x28`、`x8 += 8`（`0x714960–0x71496c`），所以 **block0←face0、block1←face1** 是 producer 的同一 job 内两张结果数组。
- `0x37AF10` 热路径（status!=0）**不重建**：只 `status+0x100`、回调、把 `payload+0xC710` 整拷到 block1（`0x37AFB8–0x37AFDC`）。16:04 的 block1 有 head=2（=recval1，`0x379B58` 写）→ 它来自**冷路径重建**，不是热路径拷贝（◇ 强）。
- 快照与这条链逐项对得上（◆）：`flag0=flag1=1`（flags.raw）；`recval0=0→head0=0`、`recval1=2→head1=2`；W/H=41×19 ← raw ROI 45/76（`W=min(45,41)`、`H=76>>2`）；两块 `+A/+C=626/449` 相同（stage A 两块都算过）；block0 bit0=0 / 4phase0 前 256 全 0 / s16[0:40] 全 0x7FFF；block1 bit1=351 格/462 位、s16[21]=−1109。
- **写入者结论**：block1 的 s16/u32/bit 字段 = `0x379AE0` 写的；其输入 payload = `0x714820` 写的；参数/flag/recval 来自 `0x37B240` 组 job / desc 8 槽表。**不是**某个外部未解包组件直接写 PD_CTX。

### 1.2 来自哪个 eSM/SDM（◆ 静态链 + ◇ 运行）

**唯一能进 PBLM 的 SDM 是 SDM10（h1v3）**：

- `pblm_pas 0x7F1B60` 的门（◆ 逐指令）：`0x7F1BB4 +0x8E==0`→return；`0x7F1BF8 f0c==0`→return；`0x7F1C00 +0xA4==0`→return；`0x7F1C08 f28==0`→return；`0x7F1C10 +0xB2==0`→return。
- **SDM18（eSM42）**：+8E 被补丁成 1 也过不了——`f0c=+0xA2=0`、`out1[3]=+0xA4=0` ⇒ 在 `0x7F1BF8` / `0x7F1C00` 断，无 plan/f_entry，**不产 PD**（◆ 门指令）。
- **SDM10（eSM46）**：361+T0+A0 后 `+8A=1/+8D=1/+8E=1`、`f0c=4/f28=4/out1[3]=out2[3]=1/out1[5]/[6]=6064/334` ⇒ 过门产 PD。
- 旧 prov（12-15/16 轮，S6）：PB 入口 **SDM10=897（8.3%）/ SDM18=0**；FE：eSM=46、SDM10=883/2521（35.0%）；`H1V3_ONLY_FRESH`。
- 行号：`eSM46→T0[46]=10`；`eSM42→T0[42]=18`（eSM42 在 C 槽 `cam+0x17E4` 是“消费/状态机侧”，**不是**产数 request 的 eSM 口径）。
- ⇒ **block1 的 462 bit 来源 = eSM46→T0[46]=10→SDM10 (h1v3) 的 PBLM job 的 f=1（face1）结果**。旧“录制窗 eSM46 占 7.6–10%”是 **f_entry request 流占比**（U7/680/682/684），不是“帧占比”，更不能用今天 `cam+0x17E4` 50 ms 采样的 42（99.7%）去否定它（两份口径，`offline_esm_rows`）。

**关于“是录制还是预览的 eSM46”**：静态口径下无论 preview 还是 record，只要走 PBLM 都是 eSM46→SDM10（eSM42/SDM18 产不出 PD）。**所以来源结论不依赖“16:04 是不是预览”**；见 §1.3。

### 1.3 16:04 快照的时点：很可能是预览期（◇）——别当“录窗帧”

`pdmulti_60p_incr.txt`（16:03:50 写完；2200 拍 × 50 ms = **110.405 s**）：

| 段 | 拍号 | 时长 | mode | eSM（C 槽） |
|---|---:|---:|---|---|
| 1 | 0–382 | 19.15 s | 0 预览 | 46 |
| 2 | 383–765 | 19.15 s | 2 录制 | 42（381/383） |
| 3 | 766–2199 | **71.7 s** | 0 预览 | 46 |

- 16:04:02–03 的 9 个 raw 在 trace 结束（16:03:50）后 **12 s** 采得；上表最后 71.7 s 是预览（eSM46，mode0）。**若这 12 s 没切模式（没有记录）**，快照就是**预览期的 eSM46→SDM10 结果**，不是 16:03 录窗（19.2 s）帧。
- **○**：16:04 没同拍读 `mode(0x4_15C20BD0)`/`s78`/`eSM`；不能 100% 坐实。下轮同拍补齐。
- 对结论的影响：Q1 的来源判断不受影响（都是 eSM46→SDM10）；但**不能拿 16:04 的 45.1% bit 去代表“录窗”的 stage-B 样态**（录窗样态看 15:19 sb 窗的 valid 7.68%/w11==0 83.9%）。
- 旁证：`src8=PD_CTX+8=0x3F1B=16155`（payload 首 u32；`[0x15C87070]` 每次注册请求 +1，`0x37B6A0`）——与 110 s 长会话（又有预览又有录制）的请求计数同量级；13:37 时它=6、17:52 时=339（`reading_reconcile`）。○ 无精确推进律。

### 1.4 “录窗里到底有没有 PD 进”——sb 窗给出独立、可算的答案（◆ 计数 → ◇ 换算）

15:19 `sb_console_h1.json`（clean 10 s 60p 录窗，S6+G3，v95sb A+B；`h0_present=false`）：

- `sb_eval_n=262722`（stage-B 逐格 eval 总数）；`sbblk_n=338`（stage-B **block 循环入口**命中）；`262722/338 = 777.28` eval/block。
- `0x379AE0` 的 stage-B 循环**每块一次**（flag0/flag1 各开一次；16:04 两 flag=1，`payload_producer` 亦证两块 flag 恒 1）⇒ 338 块 ÷ 2 = **≈169 次 `0x379AE0` 重建**。
- 每次重建只在 `0x37AF10` **冷路径**发生（要 PBLM 载荷）；⇒ **该 10 s 录窗内 ≈169 次 PBLM 冷完成**（平均 16.9 次/s）。旧 prov pb 的 `0x714820` 454 次/10 s（45/s）同量级（另一轮，不同配置/窗口）。
- ⇒ **录制时 PD 数据确实在进**（eSM46→SDM10 h1v3 的请求流），不是“eSM42/SDM18 无 PD ⇒ 完全没数据”。问题在 **stage B 的 valid/u32 质量**（`valid 7.68%`、99.7% u32=2）与下游门，而非“没产数”。
- 注意口径：169 是**当窗观测**，不是“每帧”；不能拿 sb 窗的 338 去推帧率/占比（sb 窗实际录了几秒也未逐秒记录；按 plan 是 10 s）。

---

## 2. 15:19 sb 窗 与 16:04 快照：不是同一轮

### 2.1 时间线（今天，全部本地 mtime/文件内字段）

| 时间 | 事件 | 产物 |
|---|---|---|
| 15:17:30 | sb h0（安装后第一读） | `sb_console_h0.raw`（512 B 全 0；`h0_present=false`） |
| 15:17:30–15:19:03 | **60p 录 10 s**（独立 boot：拔电池→EL3 写桩→361 A/B+T0+A0+SDM18+8E+NOP1+NOP2+g3thr100→v95sb A+B） | `sb_console_h1.json`（`mode="60p_rec"`） |
| 15:19:03 | sb h1（读后） | `sb_console_h1.raw` |
| 15:22:18–52 | **30p golden** + v95cg（C30 配置） | `cg30_console_h0/h1.*` |
| 15:47:44 | `pdmulti_60p_np2.txt` | — |
| 16:03:50 | `pdmulti_60p_incr` 结束（110.4 s：预 19.2→**录 19.2**→预 71.7） | `pdmulti_60p_incr.txt` |
| **16:04:02–03** | **PD_CTX[6] 9 个 raw**（本轮对象） | `pdctx60_*.raw` |
| 16:07:19 | `pdmulti_60p_sfields` 结束（另一个 110 s：预→录 383 拍→预） | `pdmulti_60p_sfields.txt` |
| 16:54/16:56/17:04/17:24 | sfields2/3/4、obs5 | — |

### 2.2 逐项对照（为什么不能合）

| 项 | **sb 窗（15:19）** | **16:04 快照** |
|---|---|---|
| 时间 | 15:17:30–15:19:03（录 10 s 的**独立 boot**） | 16:04:02–03（16:03:50 之后 12 s；同一 console boot） |
| 装法 | EL3 服务模式：361 A/B+T0+A0+SDM18+8E+NOP1+NOP2+g3thr100 + **v95sb A+B**（C 未装：`sbfn_n=0`） | console `pdwrite` 分步装“完整栈”（361→录→T0→录→A0→录→+SDM18/NOP1/NOP2/g3thr→录）；**无探针** |
| 测法 | 全窗累计 **stage-B 4 条件计数器**（262722 eval / 338 块） | 单点 **PD_CTX[6] 截断快照**（s16 40/779、plane2 256/3420、无 u32） |
| 当时模式 | 60p 录 10 s（plan 记录） | **◇ 最可能 mode0 预览、eSM46**（trace 末尾 71.7 s） |
| 同拍有 s78/eSM/S+A4/zone? | 无（sb 探针不含）；h0=0 无法差 | 无 |
| 关键数 | valid 20179/262722=**7.68%**；w11==0 203470=**83.89%** of invalid；valid 的 u32=[27,34,20118]（99.7%=2） | block1 bit **351/779=45.1%**、462 bit；s16 前 40 格 **1/40=2.5%** 真值（−1109）；head1=2；block0 全空 |

⇒ **不同轮、不同 boot、不同装法、不同探针、不同采样单位**；中间还隔了 30p golden 与多轮。**不能把 sb 的 7.68% 与 16:04 的 45.1% 直接相乘**（一个算 plane0 的 w11/valid，一个算 plane2 的 bit；且不是同一轮）。

### 2.3 还能做的：数量级自洽（不算“同一轮”的证据）

- sb 窗：`Σw11=78975`，mean=0.3006 ⇒ 单 phase 的 plane0 非 0x7FFF 概率 ≈ **7.52%** ⇒ 任意 ≥1 phase 的格 22.55%；valid（w11≥2 或 w11=1∧R=0）7.68%。
- 16:04 block1：plane2 非零 = **462/3116=14.8%/phase**、任意 ≥1 bit 的格 **45.1%**；s16 真值 1/40=2.5%。
- 两个数**不自相矛盾**：① 0x714820 的 plane2 在 **pathB** 与 **v6fail** 两支会置 1 而**同时写 plane0=0x7FFF**（`0x714BC4/0x714C28/0x714C2C`；`offline_pd_quality` §3.2）——plane2 密度 > plane0 密度是**应然**（此处 2×）；② s16 真值 1/40 vs 7.68%：n=40、p=0.0768 时 P(X≤1)=0.18 → 不意外（样本小）。
- ⇒ 两轮可以“同型”，但**不能对号**（见 §0 修正；等下一枪同拍）。

---

## 3. block0 为什么空，block1 为什么有数据？

### 3.1 先钉“块选择”（◆ 指令 + ◆ 读数）

- **`S+A4`**：写者 `0x38942C–0x38945C`：`WCA6=u16[W+0x5CA6]`；WCA6==0 时 **`S+A4=(P_cur+0xB0 != 0)`**；`P_cur+0xB0` 是 `0x37DC50` 从 block0+0 拷来的 `recval0`（head0）。静态 eep WCA6=0；今天各轮直读 `S+A4=0`（cg/fp/obs5/sfields 全 0）。
- **16:04**：`flags.raw` u32[0..7]=`[1,0,1,2, 0,15,4,1]` ⇒ `flag0=1, recval0=0, flag1=1, recval1=2`；block0 head=0、block1 head=2。⇒ **`S+A4=0`**（○ WCA6 未同拍读，但静态=0、各轮 S+A4=0 一致）。
- **desc 表 0x1_1DF36CF8**（10×0x14 静态 rodata）：desc0=`[+0]=0,[+4]=0,[+8]=2,[+0xC]=0,[+0x10]=1`；desc1=`[+0xC]=1,[+0x10]=0`。`S+A4` 选 desc0。
- **0x381D90 的 2 趟**（◆ 逐指令）：趟0 `arg10=arg11=desc[+0xC]`；趟1 `arg10=desc[+0x10]`、`arg11=desc[+0xC]`。⇒ **desc0：趟0=(0,0)=block0 单块；趟1=(1,0)=block1|block0（8-bit OR）**。
- `0x380560` 在 arg10≠arg11 时确实 OR：`0x3808b8–0x3808e0` 令 `x22=block(arg11)`；score 循环 `ldrb x19+0x1304+idx`（block(arg10)+0x1254+idx） OR `x22+0x1254+idx`（`0x380C88–0x380CA4`）。
- 旧轮 **`face_hist=[0,953]`**（v95s16，A4=0）：953 个被接受候选**全是 arg10=1，即 pass1**（`0x381160` 入口 x3；443 §119.54.4 / §119.54.7）。⇒ 在 `S+A4=0/desc0` 下**被选中的正是 OR 那趟（含 block1）**。**block1 不是“没被选上”。**

### 3.2 block0 空 = 内容全 invalid（◆ 快照），不是“没重建”

- 两块都**被重建**的证据：`flag0=1`（0x379B4C 条件：flag!=0 才写头/ROI）；`head0=0`（=recval0 写的，0x379B58）；block0 头 `W=41/H=19/+A=626/+C=449` 与 block1 一模一样（stage A 两块都算过）；`s16` 是 **0x7FFF**（stage B 的 invalid 写点 `0x37A7EC`）而不是 0 或旧值。
- block0 的“空”= 全 invalid：`bit0` 全 0（779/779）；`4phase0` 前 256 u16 全 0；`s16[0:40]` **40×0x7FFF**。⇒ **stage C 逐 phase 读 plane2 的 4 个位置全 0（`0x37A390`→`0x37A3C4`）**、stage B 的 4 条件 invalid 全盖（plane0 全 0x7FFF⇒w11=0）。
- ⇒ **producer 的 face0 那张 PBLM 结果数组（`puVar18+0x21800`）没有元素过门**：`0x714820` 默认把 `plane2=0`、`plane0=0x7FFF`（`0x714A9C–0x714AB8` / `0x714C2C`），plane2=1 只在两个分支（A: x4[0x26]!=0 基本死；B: x4[0x24]!=0 且 `[x1+8]` 范围、w16 与 x4 阈值比较）——face0 全部落到“不满足→plane0=0x7FFF”。**这是数据面结果，不是块选择/未重建。**
- **recval0=0 只会让 face0 更宽松**：`0x37BD40` → `x4[8]=w27 = recval0!=0 ? EEP+0x5C4E(1) : 0`；w27=0 使 `0x714AD8` 的 `w27 > [x1+0x12]` 门**永不失败**（`payload_producer`）。⇒ 0/1 两半的差**不是** recval0 阈值造成的。
- “块选择”也不是原因：趟1 一定 OR block1；见 3.1。

### 3.3 为什么“face0 空 / face1 有”？（○，候选排序）

- **不是 16:04 独有**：旧轮 v95pb（60p，S6）`nb7c`（plane0 有效写）**f0=55 / f1=455**（face1 占 85%）；v6gate 轮 `v6e` 的 69%、`nb7c` 的 85% 在 face1（443 §119.53.5）；`face_hist` 全 face1。⇒ **两块本来就不对称**，block1 主导是常态。
- producer 的 f0/f1 **参数就不一样**（v95pb 读数，另一轮）：`W_raw f0=45 / f1=43`（H_raw 76/76；cnt 3420/3268=43×76）；x4 f0 `[8]=0`（w27=0）、f1 `[8]=1`（w27=1）、`[0x1c]/[0x20]=1056/1056` vs `985/1075`。⇒ 两半的宽度/阈值/结果数都不同。
- **◇ 两个候选**：① 8-wide 的 8 phase 被分到 f0/f1 两个结果数组，**face1 那一组（后 4 phase）在 60p 更容易过门/有效**（旧轮也是一样）；② face0 的 W_raw=45（45 列满带宽）→ 边列 0/1/43/44 被消费端 `+2` 窗丢掉（W=41），可能让 face0 看似更稀（但 U224 已证 45→41 是设计，不是“错位”；30p 也 45/43 → 非 60p 特有）。
- **○ 定死要读**：face0 的 plane0 是“全 0x7FFF（没进）还是部分有效（w11>0 但不满足 ≥2 phase）”；face0 的 plane1/2 计数；W_raw/参数（需 v95pb 或同效 probeless 读法）。下一枪（§5）就是为这个。

### 3.4 为什么 block0 空不直接导致“无 main”？

- 趟0（block0 单块）：candidate 窗口分全 0、s16 全 0x7FFF ⇒ 无候选/不过门（但**仍可能**从 retry 等路进）。
- 趟1（block1|block0=block1）：按 16:04 bit1 重算 **659/779 个中心 5×3 窗分 >4**（阈值 4；`0x37EE50`，`W5C86=64`）⇒ **score 面不空**。⇒ 空 block0 不是“score 挂掉”的原因。
- 真正卡住 main 的是 **`|s16|` 门**：block1 `head=2` → 阈值 `W5C8C·(2+1)=50·3=150`（`0x3808F0–0x380930`、`0x380D2C–0x380D34`）；已知唯一真 s16 = **−1109 ≥ 150** → `thr>|s16|` 不成立 → 走 `0x380D38` 判重 → `0x37F420` 返回同项→ **code2**（`0x380E50` 写 2）。其余 0x7FFF（invalid）abs=32767 同样不过。
- （○ 16:04 没读 u32/S78/zone；`code2` 是“若该轮 s78=2 且选到 idx21/同类候选”的推断，见 `offline_block1_dup` §4。）

---

## 4. h1v3 8-wide 与 41×19 网格是否匹配

### 4.1 s16[21]=−1109 在哪个格

- 索引 `idx = row*41 + col` ⇒ **idx21 = row 0, col 21**（最上一行、中间偏右）。
- 该格 **bit mask = 0x00**（4 phase 全 0）；**但 5×3 窗（rows 0–1 × cols 19–23）的 phase 位计数=9 > 4**（窗内：row0 cols19..23 = `01 01 00 09 00`；row1 = `01 00 00 05 0c`）。即：**“窗分过 + 该格无 plane2 bit + 该格 s16 真值 −1109”** 的组合。
- `|−1109| = 1109 ≥ 150 = 50·(head1+1)` ⇒ 如果 idx21 被选为中心 → 过 score、不过 `|s16|` → 走判重 → code2 同型（◇）。
- **但**：`0x380560` 的候选扫描是**按 D 的 zone 矩形**（`0x380690` 起 `w20×w24` 的循环，起点 `(col0, row0)` 来自 `D+0x45+4z`）；13:37 的 zone0=(9,4,13,7)、zone1=(14,7,13,5) → **row0 不在任何 zone 内**。若 16:04 的 zone 相同，**idx21 根本扫不到**（○ 16:04 没读 D+0x45）。⇒ 不能用 idx21 解释该轮 s78=2；它只证“数据里确实有这种 ‘score 过、|s16| 不过’ 的格”。

### 4.2 bit pattern 的形态（◆）

block1 `bit1`（779 格，`u8` 4-bit phase 掩码）：

- **351/779 格非零（45.1%）**；**462/3116 phase bit**；逐 phase = **[118,106,121,117]**（均衡）；单 bit 格 256、多 bit 95；mask 直方图 0:428,1:72,2:56,3:13,4:65,5:11,6:12,7:5,8:63,9:12,10:12,11:2,12:20,13:2,14:5,15:1。
- 逐行（popcount）：`[32,25,37,33,22,14,20,16,23,25,22,22,21,8,39,30,21,30,22]`；逐行非零格数：`[21,20,23,20,17,13,18,13,21,21,18,15,18,8,26,24,17,21,17]`。
- **19 行全部有值**（最少的 row13 也有 8 格/8 bit；row14 26 格/39 bit）——**不是 41×13**（若 13 行，row13–18 应为空）。
- 列方向：41 列全有值（3–16 格/列，最大在 col12=16），无“每 4 列空 1”的相位步长错位痕迹；逐 phase 图形态相似（无单 phase 独大）。
- **bit↔plane2 逐相位 234/234 全等**：row0 全 41 格×4 phase=164；row1 已覆盖部分（b0 全 41 + b1 前 29）=70。✓
- `4phase1` 前 256 u16 的 45 个 1：**43 个映到有效格（row0 32 + row1 11）**，另 **2 个落在带边列（idx 133、136 → phase 带列 c=+41 / c=−1，即带列 43 / 1）**——正好在消费端 41 列中心窗（`+2` 读带列 2..42）之外，是 45 列满带宽（W_raw=45）的边列。⇒ 与 u224“45=带全宽、41=带内中心有效宽、`+2` 正确”自洽（◇→强）。
- 结论：**block1 这一半的 grid/index/phase-stride 与 41×19 完全对得上**；“8-wide vs 41×19 几何失配”在 block1 半没有证据（○ 缺 h1v1 同轮对照，但不影响）。唯一未解是 **block0 那半（4 个 phase）全空**——那是“半缺失”，不是“格错位”。

### 4.3 网格匹配的边界

- 16:04 是**单点截断**：s16 只有 40/779、plane2 只有 256/3420 → 只能证明“前 40 格、前 256 u16 的索引是对的”，全图 779/3420 待下一枪补。
- plane0/1 未读 ⇒ 16:04 没法重算 w11/w14/w3（或 w6/R）去与 sb 窗的直方图对号。
- `W_raw` 45/43、`W_eff` 校验来自 **v95pb 另一轮**（20:33，S6，非 16:04）；30p 也同 45/43 → 不是 60p 特有（u224）。
- 16:04 无 `D+0x45` zone、无 `S+A4`/`S+70/S+74` 同拍 → 只能说“数据形态兼容 41×19”，不能说该轮“一定按 41×19 评分”。

---

## 5. 下一枪直读设计（不埋点；同 boot、同拍）

### 5.1 原则

- **只读 `/dev/exmem` mmap**（`pdstream`/新 `pdblock`；`/dev/mem` 读不到 `0x4_…`）；**不写任何 PA**、不装探针/cave、不动阈值。
- **必须“同拍”**：用 `pdmulti`（50 ms）同时采 `s78 / mode / eSM / S+A4 / state / 6F0 / S98 / S70 / S74 / S+B0 / S+D0`，在 `s78=2` 的**录窗**（以及 `s78∈{0,1}` 的预览窗各一次）触发 `pdblock` 读；读前后各看一次 `src8`/`status`，不变才算同拍一致。
- **读全**（别再截断）：block0/1 各 `0x186C`；plane0/1/2 六张各 `0x1AB8`。现在 `pdstream` 上限 512 u32（=2048 B）：block 1563 u32 → 4 段/块；六张 plane 1710 u32/张 → 4 段/张（24 段）；建议干脆写一个只读 `pdblock <pa> <len>`（单次 mmap，一次读 0x186C，非探针）。

### 5.2 读单（PA = VA+`0x3_`；VA 均在 `0x1_…`）

**A. 主数据（必读）**

| # | 内容 | PA（`0x4_…`） | 长度 | 备注 |
|---:|---|---|---:|---|
| A1 | **block0 整块** | `0x4_15C823FC` | `0x186C` | 头 + s16[779] + u32[779] + bit + 第二表 |
| A2 | **block1 整块** | `0x4_15C83C68` | `0x186C` | 同上 |
| A3 | flags/recval (+邻域) | `0x4_15C82338` | 0x20 | u32[0]=flag0, [1]=recval0, [2]=flag1, [3]=recval1 |
| A4 | slot 头/status/src8 | `0x4_15C77550` | 0x40 | +0 status；+8 src8(请求号)；+0x10/14 45/76 |
| A5 | S+0x70..S+0xD4 | `0x4_15C89448` | 0x64 | S78/S70/S74/S98/9C/A0/A4/A8/AC/B0/…/D0 |
| A6 | state | `0x4_15C88FE8` | 4 | |
| A7 | eSM / mode / 6F0 / state_cam | `0x4_172BDBC4` / `0x4_15C20BD0` / `0x4_15C0C8D0` / `0x4_15BE5CA1` | 4/1/4/1 | 判“录/预” |
| A8 | W 阈值 | `0x4_0F875C80` | 0x10 | 5C80..5C8E：5/3/64/64/1/3/50/2 |
| A8b | **WCA6** | `0x4_0F875CA6` | 2 | S+A4 来源选择（应=0） |
| A9 | desc[0..1] | `0x4_1DF36CF8` | 0x28 | `+0xC/+0x10` 主/次块 |
| A10 | **六张平面** | plane0_0 `0x4_15C7756C`；plane1_0 `0x4_15C79024`；plane2_0 `0x4_15C7AADC`；plane0_1 `0x4_15C7C5A4`；plane1_1 `0x4_15C7E05C`；plane2_1 `0x4_15C7FB14` | 各 `0x1AB8` (3420 u16) | **plane2 全 3420 必读**；plane0 全 3420（算 w11）必读；plane1 建议（w6/u32 归因） |
| A11 | retry 4×3B | `0x4_15C88FD8` | 16 | `+6·arg10+3·zone`；[0]=valid,[1],[2] |
| A12 | D zone / shape | `0x4_15C89050` | 0x60 | D+0x45+4z 矩形；D+0x56=zone 数；D+0x58 shape |
| A13 | 当前 P / 环槽 | `0x4_15C21A70`（Punit[0] 指针=视频当前 P）；`P_cur=0x4_0FDF8998`（arr3 槽）；`R=*(u64*)(S+0xC0)` | 8 | P+0x58 mode、+0x60 P60、+0xA8 P_A8、+0xAC src8、+0xB0 block0 head；`R+0x61D0=P_obj`、`R+0x6280=block0(=P+0xB0)`、`R+0x7AEC=block1` |
| A14 | 计数 | `0x4_15C87070` / `0x4_15C87074` | 8 | 请求号/比较；与 src8 对账 |
| A15 | 第二张表（可选） | block0 `+0x155F` = `0x4_15C8395B`；block1 `0x4_15C851C7` | 779 | 400+ 未定名；这次一起读 |
| A16 | cover / A8 源 | `0x4_15C854D4`（A8 u16）/ `0x4_15C854D6`（cover 0x30B） | 2 + 779 | 覆盖图 |

**B. 次选（同帧顺带）**：`S+0x38`、`S+0x1C/0x24`、`D+0x56/58` 已含；`ctx+0x818` 指针；`W+0x5C9E…`；`P+0x58/0x60`。

### 5.3 判据（先写死，读回直接判）

> 前提：一次 **录窗 s78=2** 的同拍完整读数（block0/1 + 六平面 + flags/S/state/zone）。

| 判据 | 看什么（读回后的计算） | 若… ⇒ 结论 |
|---|---|---|
| **K1 来源/新鲜** | `flags`=1,1；`head0=0,head1=2`；`src8` 两次读递增；block1 的 bit/s16 在两次读间变化 | 变化 ⇒ 冷完成在连续发生 → 有 PBLM 产数（静态链→eSM46/SDM10）。两次读**完全一样**且 src8 不动 ⇒ 陈旧/预览残留。○ 直读读不到“writer id”；要同拍 eSM/SDM 归属须旧的 f_entry/prov 探针（或读 0x89F368 类站点）。 |
| **K2 块选择** | `S+A4`（直读）；`desc[S+A4][+0xC]/[+0x10]`；`S+A0`；`WCA6`；`head0/head1` | `S+A4=0`+desc0 ⇒ 趟0=block0、趟1=block1\|block0；**不算选择错**。若 `S+A4=1`（desc1）⇒ 趟0=block1、趟1=block0\|block1，仍合评。`S+A4` 与 `(P+0xB0!=0)` 应一致（WCA6=0）。 |
| **K3 s16 门（核心）** | 全 779：`n_real=#{s16≠0x7FFF}`、`n_lt=#{\|s16\|<50·(head+1)}`（block1 thr=150；block0 thr=50）、`n_ge`；再与 5×3 窗分 `p` 交叉：`A=#{p>4 ∧ s16真 ∧ \|s16\|<thr}`、`B=#{p>4 ∧ (s16 invalid ∨ \|s16\|≥thr)}` | **A=0 ∧ B>0 ∧ s78=2 ⇒ 闭环**：score 过、`\|s16\|` 不过 → `0x380D38` → `0x37F420` → code2。**A>0 而 s78=2** ⇒ 这些格不在被选中心（读 D+0x45 zone 把 A 裁进框再看）/不在 arg10 块 / 被 center 门（u32>1）筛掉 → 转 K4。 |
| **K4 u32（center 门）** | 两块 `u32[779]` 直方图 0/1/2/3；`n_u32_le1`；`bad_equiv=#{(s16==0x7FFF) XOR (u32==3)}`；交叉 `p>4 ∧ u32≤1` | `bad_equiv≈0`（应）；**`n_u32_le1==0` 而 s78=2** ⇒ 与“center 必须 u32≤1（0x380708）”矛盾 → 查候选是否走 `0x382C38`/retry，或读错块/读错表；`n_u32_le1>0` ⇒ 与 sb 窗 `valid 99.7% u32=2` 对照：若同样 99.7%=2 → 跨轮同型。 |
| **K5 平面/w11** | plane0 全表：每格 w11=4 phase 中 `plane0≠0x7FFF` 数 → 直方图（与 sb 窗 `[203470,43011,13211,2578,452]` 比）；plane2：`bit==OR(plane2)` 误差数；逐 phase/行/列；`4phase` 密度 | w11==0≈77%、valid≈7.68% ⇒ 与 sb 窗同型；差很多 ⇒ 16:04/下一枪不是同一 regime。`bit≠OR(plane2)` 大 ⇒ 读错位/读错块。 |
| **K6 block0/block1 不对称** | block0：plane0 是否全 0x7FFF（w11=0）；plane2 是否全 0；s16/u32 是否全 invalid/3；block1 同上；`W_raw`（需 v95pb 或同效读数） | block0 全 invalid + block1 有值 ⇒ “face0 半全丢”。⇒ 读 plane0/1 判它是“没进（plane0 全 sentinel）”还是“进了但不合格（w11=1）”。若 plane0 全 sentinel → 查 producer f0 门（W_raw=45/x4）。 |
| **K7 预览 vs 录窗** | 同法读一次 60p 预览（eSM46）与一次录窗（eSM42） | 若预览 block1 形貌 = 16:04（bit 45%、s16 ~1/40）而录窗不同 ⇒ 16:04 快照=预览（◇→◆）；若录窗同形 ⇒ 16:04 也可能是录窗样态。 |

### 5.4 预期读数（“如果假设对，应看到什么”）

- 录窗 s78=2、S+A4=0：`flags=[1,0,1,2]`；`head0=0/head1=2`；`S+A4=0`；desc0=`+C=0/+10=1`；`W5C80..8E=5/3/64/64/1/3/50/2`；`WCA6=0`。
- block0：bit0=0、s16 全 0x7FFF、u32 全 3、w11=0；block1：bit1 ≈ 300–500 格 / 400–600 bit、w11 直方图 ≈ sb 窗、s16 真值占比≈7.7%（约 40–70/779）、**n_lt≈0**（|s16|<150 的极少）、u32 以 2 为主（~99.7%）、`bad_equiv≈0`。
- 交叉：`p>4` 中心数≈659；`A≈0`、`B>0` ⇒ 走 code2；`u32≤1` 格数很少（sb 窗 61/262722=0.023%）⇒ 若 `n_u32_le1=0` 则要解释“为什么还能 code2”（retry/其它路）。

### 5.5 边界/不做

- **只读**；不写 PA、不 stage、不装 cave、不改阈值/表；异常即退出。
- 直读**不能**回答“这个 payload 是哪个 eSM/SDM 的”与“f_entry 出现率”——那要回旧的 f_entry/prov 探针（`0x89F368`/`0x89B740`/`0x89B560` 等）或新的只读站。
- 直读能**一枪**回答：u32 是否杀 center、s16 是否全 invalid、block0 是否真的全 invalid、bit↔plane2 全表、w11 是否同型、以及 block1 是否是 pass1 的 OR 来源。

---

## 6. 引用

- 快照/pdctx raw：`work/round11/pdctx60_{head,flags,block0,block1,bit0,bit1,4phase0,4phase1,cover}.raw`（md5 见 `offline_block1_dup_20261217.md` §1.1）；本报告复算：block1 bit 351 格/462 bit、phase [118,106,121,117]、row popcount/非零格、idx21 mask=0/win=9、4phase1 45 个 1=43 有效+2 padding、n_pass=659。
- 15:19 sb：`work/round11/sb_console_h1.json`（`mode=60p_rec`；`sb_eval_n=262722`；`sb_inv_n=242543`；`sb_valid_n=20179`；`sbblk_n=338`；`sb_u32_0/1/2=27/34/20118`；`w11[0..4]=[203470,43011,13211,2578,452]`；`w6=[243264,19331,74,53]`；`sb_sum_w11=78975`；`sbfn_n=0`）；`sb_console_h0.raw`（512 B 全 0）；`sb_probe_plan.md` §2（独立 boot、60p 录 10 s、v95sb A+B）。
- 16:03/16:07 trace：`pdmulti_60p_incr.txt`（2200 拍、110.405 s；mode0 1817 / mode2 383；eSM46 1819 / eSM42 381；mode2 拍 383–765）；`pdmulti_60p_sfields.txt`（同类 110 s 窗：mode2 383、s78=2 378 拍 / s78=6 1822 拍、S98=3/2、S+A4=0 全程）。
- 时间线/读数：`daily_20261217_console_noprobe.md` §1、§2.7；`offline_block1_dup_20261217.md`；`offline_pd_quality_20261217.md`；`offline_reconcile_20261217.md`；`offline_esm_rows_20261217.md` §1.5–1.8。
- 写链/语义：`payload_block_chain.md` §1–§4（payload 布局、block0/1 8-wide 两半、0x381D90 两趟、desc 表、stage B/C）；`payload_producer.md` §1–§2、§4（0x714820 写 DTO、plane2 两分支、recval0/w27）；`score_bitrow.md` §1（bit 语义、0x380560 过滤/阈值、s16 门）。
- 443：`analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md` §119.50.4（block 布局/两趟/OR/0x37AF10/0x37DF60）；§119.51.4（v95pb W_raw=45/43、nb7c 55/455、x4 值）；§119.52.4（W/H 闭包：45=带全宽、41=中心有效宽、W_eff 自洽；30p 同 45/43）；§119.53.5（face1 占 v6e 69%/nb7c 85%）；§119.54.4/§119.54.7（face_hist=[0,953] 全 pass1）。
- 代码：`work/compress_pr_app.bin`；本轮复核的指令：`0x714820`（f 循环 `0x7148c4/0x714960–96c`、plane 写 `0x714a98/0x714aa0/0x714ab8/0x714c28/0x714c2c`）、`0x37AF10`（冷 `0x37aff0–0x37b02c`、热 `0x37af68`、block1 拷 `0x37afb8–0x37afdc`）、`0x379B4C–0x379B5C`（flag/head）、`0x37A290–0x37A3C4`（stage C bit）、`0x37A7EC/0x37A804`（invalid s16/u32=3）、`0x380560`（`0x3806ec/0x380708` 两中心门、`0x380c88–0x380ca4` OR）、`0x380D2C–0x380D34`（|s16| 门）、`0x380D3C–0x380D68`（0x37F420 判重 → code2）、`0x3808F0–0x380930`（thr=W5C8C*(head+1)）、`0x380690–0x380840`（候选按 zone 矩形扫描）。
