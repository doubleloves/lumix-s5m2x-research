# round11 · ALL_NODE_MAP_20261218

## LUMIX DC-S5M2X (V2.7) · 60p FULL 16:9 PDAF 全链**节点总图**（L0–L5）

> 2026-12-18 晚 · 合成 `all-node-map-compile` · **全程只读离线**（不连相机、未跑 QEMU、未改其它文件；只写本文件）。
> 数据源：8 份 12-18 晚节点报告（`offline_nodes_pd_generation` / `offline_nodes_accept_pick_f2` / `offline_nodes_state_qualify` / `offline_s6_root_cause_review` / `offline_esm46_supply_lever` / `offline_why_not_tune_params` / `offline_s9_route_restart_audit` / `offline_h3_m2_siw`）+ `SUMMARY_20261218_evening_1910` + `MASTER_CHAIN_BIBLE_20261218` + `30p_vs_60p` + 12-18 下午旧报告（`offline_normal_video_flow` / `offline_pool_quality` / `offline_s16_small_conditions` / `offline_s16_field_structure` / `offline_pblock_vs_rcopy` / `offline_closedloop_60p` / `offline_af_debug_modes_ring`）+ `chain_master_20261216` / `chain_full_v4_20261216`。
> 代码基线：`work/compress_pr_app.bin` V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`。
> **地址口径**：**file** = 镜像偏移；**VA** = file + `0x1_1CA36000`；**PA** = VA + `0x3_00000000` = file + `0x4_1CA36000`（≈ 0x4_ 前缀）。
> **对象**：S=`0x1_15C893D8`｜ST=`0x1_15C88FE8`｜ctx=`0x1_15C0C1E0`｜cam=`0x1_172BC3E0`｜D=`0x1_15C89050`｜P=[Punit0]=[`0x1_15C21A70`]｜R=[S+0xC0]｜W=`0x1_0F870000`｜P_cur=`0x1_0FDF8998`｜D0=镜位反馈（S+D0）。
> **证据级 / 状态**：**◆ 已钉**（逐指令 / 逐字节 / 直读 / 纯算术）｜**◇ 强推**（控制流 + 读数自洽）｜**○ 还糊**（缺 live / 未逐条证）。
> **当前 S6 栈**（六窗 `ns3/ns4/ns6/ns7/ns8/half` 都在此栈）：`361 + T0[46]=10 + T0[42]=18 + A0 + SDM18+0x8E=1 + NOP-1/2 + v6 门(x4[0x0C]=4) + G3=150 + A1 pick`。
> **怎么读**：§0 一页总览 → §1 十个硬数字 → §3 Top 10 还糊（挡路排序）→ §2 分层节点表（L0–L5）→ §4 还糊并集（8 份报告去重）→ §5 已排除。查地址直接搜 `0x` 或 `L0-`/`L1-` 编号。

---

## 0. 一页总览（ASCII 链图 + 六窗门账）

```
╔═ L0 请求（谁要 PD / 用哪张 SDM / eSM 混合） ═══════════════════════════════════════════════════╗
   RecMode/usecase 行 (list1 113×0x18 @0x209FA70)
      预览 eSM46 (row109/110)   录制 eSM42 (row66/67, 94/95)   30p eSM34
         │ cam+0x17E4 ← 0x939A10/0x939B20（C 槽=消费副本，不产数）
         │ snapshot eSM+0x94 (0x1_111F2BDC4) ← 0x956820(payload×5) / 0x956850(movieCtx×2)
         │   = 最后写入者赢；无配额/优先级。  [D1 0x4E0A04 / D0′ 冻结快照 = 未试]
         ▼
      T0[eSM]  (0x4_1EAD4810; getter 0x83CCF0):  T0[46]=10   T0[42]=18   T0[34]=1   T0[0]=5
         ▼
      SDM10 h1v3 41×19（预览/46）   SDM18 h2v2（录制/42, f0c=0 → 不产 PD）   SDM1 h1v1（30p）
         │ request → dispatcher 0x89F2A0 → 0x89C0E0 → g_write 0x89B560 → pblm_pas 0x7F1B60 → f_entry 0x89E8DC
╔═ L1 产数（元素→门→平面→s16 → commit → fill → 记录） ══════════════════════════════════════════════╗
   SDM/TG/CE (CE 0xCF0350/0xCF0384) → PD_CTX[7槽×0xE2B8] (DTO=slot+8: plane0/1/2)
      → PBLM job 链（AF 事件泵，不读 request SDM）: 0x37B240 → 0x713580 → 0x714820
      → 6 门: range → w27 → G3 → vA<vE → vC<v10 → delta/t → v6 → plane0=v4 / plane1=w16 / plane2=1
      → stage A 0x379AE0：A/B/C/S1/S2 → stage B 0x37A7AC：s16/u32/bit
      → block(P/DTO)+0x10 s16[779] · +0x628 u32[779] · +0x1254 bit[779]
      → snapshot 0x37DC50 → Punit[8]/[0] → P → commit 0x37DCD0 → 16 槽 R（0x96B8）
      → fill 0x37C400 → T1(R+8)/T2(R+0x30B8)（record: base/score）→ P block s16（F2 实读）
╔═ L2 评估 / 选 ══════════════════════════════════════════════════════════════════════════════════╗
   Y1 0x389390 → s98 FSM 0x389010 → qualify 0x388F60（B4/A4/BF/P+0x74）
      → gate 0x388100（F 门 0x374450 → 覆盖/zone）→ 0x381D90：2 pass × 2 zone = 4 out
      → 0x380FB0 → 0x380560 scan 5×3 → 两滤(score≤60 ≡ valid；u32≤1) → accept 61 桶
      → 0x37FAB0 list（w22=32 / flag）→ 0x37F4E0（mode）→ 0x37F420 argmin|桶−30| / 0x37F530
      → 0x380170 桶内选 → s16 门 → code 0..6 → out×4 选 1 → S78 / S70 / S74
      → S80(pass) + S14(idx) → S30 = ldrsh[P+0xC0+2·(0xC36·S80+S14)]（读 P，不读 R/T2）
      → 0x3830A0：F2 ① abs(S30)≤20 ② abs(B0−D0)≤4q=88 ③ w19≥abs(S3C)
                  → S4C++（×5）→ s98=5 → T[98]行5 → w21=0 → 停 CALL
╔═ L3 执行（CALL → cmd9 → lens → D0/anchor 环） ═══════════════════════════════════════════════════╗
   CALL 0x389BDC → 0x3830A0 → S+1C (0→cmd9) → ctx+57C=w23 clamp[A8,AC] → ctx+560=9
      → 0x364350 → cam+A18.. → 0x79E9D0 → lens → 0x77CC20 → CSIO
   D0 反馈: cam+0xB94 → 0x376F60 → ctx+0x38 → 0x37DCB0 → S+D0 ; ctx+0x38 → R+0x61CC anchor
   T=anchor(δ=0) → fill base → target → D0 → 再测；G1 限位锁（S+DB / ±9 带）→ 早退
╔═ L4 状态 / 行 ══════════════════════════════════════════════════════════════════════════════════╗
   state 0..8（0x3843B0；1..6 活跃）｜B8 行 0..6（0x1500DC0；1=REC, 4=预览, 0=半按, 3=未测）
   s8C（行0=2, 行1=5, 行3=0, 其余 −1）｜A4∈{0,2..9} 白名单｜B4 / BF=0x10+EC / EC
   D+45..4C（zone rect）· D+56（zone 数）· D+58（shape）· D+36E/36F（mode flag）
   P+0x3188 覆盖图（779 B）｜S+10 hold｜S+44→w19｜S+4C｜s98｜T6=4q=88 · T8=20q=440
╔═ L5 显示（H3 线） ══════════════════════════════════════════════════════════════════════════════╗
   pipe0..7 = SEN → SRO×2 → B2B×2 → B2R → MEM×2；LDIV OHW0=3318；B2R siw0=3264；MEM siw0=3072
   → 显示 960（源窗 app 外）；「取景左半」= M1(3318) / M2(3072) / M2′(strip1 缺失) 三选一（○）
```

**一句话卡点（s6-review 裁决）**：消费侧已通（main 97–98%、scan/accept/pick 正常）；**六窗 5146 个可计数 main 拍里 `abs(S30)≤20` = 0 次** → F2 闸① 0/5146 → `S4C≡0` → s98 停在 3 → CALL 不停。**不是 pick、不是闸②/③，是 P block 没有近零格（pool + 代际）+ 唯一 S30=0 的 ns3 preview 是 B8=4/s8C=−1 被 retention 清掉。**
**今日 S6 的闭合门链**：`G0 录制帧不产 PD（eSM42→SDM18 f0c=0, w27p=0）→ G1 P-block 无 ≤20 → G2 abs(S30)≤20 挂 → G6 S4C=0 → s98=3`。下游资格/行/state/3→5 前件/CALL 全开。

### 0.1 六窗门账（s6-review 复算；`usable main`（计入口径）= s78∈{0,1} ∧ S0=1 ∧ B8∈{0,1}；preview B8=4 单列对照）

| 窗 | 段 | eSM | B8 | usable main | min abs(S30) | gate① | gate② | gate③ | ①∧②∧③ | max S4C |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| ns3 | preview | 46 | 4 | 257（对照） | **0** | 257 | 257 | 257 | 257 | 0（B8=4 清） |
| ns3 | REC | 42 | 1 | 323 | 1757 | 0 | 0 | 323 | 0 | 0 |
| ns4 | preview | 46 | 4 | 240（对照） | 23 | 0 | 240 | 240 | 0 | 0 |
| ns4 | REC | 42 | 1 | 366 | −112 | 0 | 7 | 366 | 0 | 0 |
| ns6 | REC | 42 | 1 | 346 | **−49** | 0 | 30 | 346 | 0 | 0 |
| ns7 | REC | 42 | 1 | 1910 | 964 | 0 | 0 | 1910 | 0 | 0 |
| ns8 | REC（活） | 42 | 1 | 2195 | **−60 / +1315** | 0 | 226 | 2193 | 0 | 0 |
| half | 视频预览半按 | 46 | 0 | 6 | −88 | 0 | 0 | 6 | 0 | 0 |
| **合计** | | | | **5146** | | **0** | **263** | **5144** | **0** | **0** |

> 口径：`usable main` 严格 = s78∈{0,1} ∧ S0=1 ∧ B8∈{0,1}；**合计 5146 只含 B8∈{0,1} 行**（323+366+346+1910+2195+6），preview 两行为对照、不计入。gate②=abs(B0−D0)≤4q=88（q=22）；gate③=w19≥abs(S3C)。s78 的 0 和 1 **都算 main**（ns8 2195 main 拍 = s78 0/1）。

### 0.2 S6 栈速查（谁在改什么）

| 组件 | 做什么 | 关键地址 / 值 |
|---|---|---|
| 361 | SDM10 几何/TG10/VdOut10/map10 | SDM10 body `0x20C3F60`；`T0[46]=10`；TG(10,5994) `0x20BDB38`；VdOut[10] `0x20BB438` |
| T0 | 码表：46→10、42→18 | `T0[46]` `0x209E8C8`；`T0[42]` `0x209E8B8`；`T0[0]=5`（stale fallback） |
| A0 | area out1[5]/[6]/out2[6]=6064/334/334 | `0x20C4008/0x20C400A/0x20C4018` |
| SDM18+0x8E | 只是 6F0/state18 准入开关，**不产 PD** | `0x20C39EE` 00→01；`0x34D870`→`0x3775A0`→6F0=2 |
| NOP-1/2 | 去 dedup / 去 dup 复选 | `0x37DCE8` / `0x38969C`（`1f2003d5`） |
| v6 门 | `x4[0x0C]` 1→4（v6≤4 全过） | `0x37B458`/`0x37B4E8`（`81008052`/`82008052`）；ns6 三态 `x4[0x0C]=4` |
| G3=150 | stock 阈值（w16>150） | `x4[0x10]/[0x18]`；EEP 5C50/56 |
| A1 pick | `0x37F524 tbnz w0,#6 → b 0x37F5E0`（default 支无条件 0x37F420） | `0x37F524 e0053037→2f000014`；**不是** a1_decouple 的 C 三元组 |

---

## 1. 已钉死的关键数字（10 条）

1. **s16 主式**：`s16 ≈ 18.5625·m·(1024·P̄ − S1)/(A·d0·P_A8)`；`m=(recval&0xff)+1`（block0=1、block1=3）；`P̄=w0/w3`；`S1=0x100000−16384·(hdr_b−hdr_a)/m`。live：**`A·d0=40.9±1.5`**（不是 180，也几乎不逐格）、`P_A8=P_68=400`（F4.0）、hdr 照片 `[43,41,51,49]`→Δ=−2（**Pzero 1056（m1）/ 1034.67（m3）**）、视频 `[40,40,48,48]`→Δ=0（**1024**）；`abs(s16)≤20 ⇔ abs(P̄−Pzero)≤17.2（m1）/ 5.74（m3）`；range `7<v8<25` ⇒ `P̄∈[449,1567]`。
2. **F2 三闸（唯一到达门）**：`abs(S30)≤W24=20` ∧ `abs(B0−D0)≤2·BC·W24/10=4q=88`（q=22；旧 85mm q=52→208） ∧ `w19≥abs(S3C)`（w19 由 S+44 算；B8=1 REC=8400、preview=0x7fffffff 哨兵）。命中 `S49=1,S4C++`；**`S4C≥S8C=5` → `0x38930C` → `s98=5` → `T[98]` 行5 `(b4,b5,b6)=(0,1,0)` → `w21=0` → 停 CALL**。六窗可计数 main **5146 拍：闸① 0、闸② 263、闸③ 5144、三闸同过 0、S4C≡0**；外加 ns3 preview 257 拍三闸全过但 B8=4 被清。
3. **F2 读的是 P block**：`S30 = ldrsh[P+0xC0 + 2·(0xC36·S80 + S14)]`（`0x383824`）；`S14=u16[S+0x14]=idx`、`S80=u8[S+0x80]=pass`、`S70=word`、`S74=target`；`P=[Punit0]`，**不是** R 的 T2/u1/b1。P/R 可差代（`same_gen`：ns6 photo=true；video/REC false；Punit0≠Punit8 三次）。`S30=s16` 只在 `S0=1`；`S0=0` 时 S30=10·(B0−D0)/BC（不是 s16）。
4. **valid 0.017% 的账（stock-150 四窗 6,928,768 元素）**：w27p 3,090,890（44.61%）→ **G3 后 269,973（3.90% nelem / 8.73% w27p）** → v6e 257,117 → **nb7c 6,212（2.42% v6e, 0.0897% nelem）** → stage-B valid 1,611（0.0233% nelem）→ **u32≤1 1,252（0.0181% nelem）**。60p vs 30p（同口径）：`nb7c/w27p` 0.045% vs 9.96% ≈ **237×**（逐窗；`valid/nelem` 0.017–0.023% vs 3.98% 同数量级）。**G3 与 v6 是两把大刀**；当前 S6 的 `x4[0x0C]=4` → **v6 终门已开**（ns6 三态 valid：450/69/33）。
5. **stage B / 平面**：`w0=Σ簇内 plane0`、`w3=簇大小`（1..4）、`w6=被选相 plane1=w16`（**不是独立量**；`w16=v0*100//v2`）；u32：`w6>199→0、160..199→1、151..159→2、invalid→3`（`0x37AB6C #0xC7`、`0x37ABB0 #0x9F`）；invalid = w11==0 ∨ (w11==1∧R≠0) ∨ (w14==0∧R>2) ∨ w3==0。`w11==0` 83.9% 是 natural（per-phase 7.5%）。`+0x155F` 是 **M2 write-only invalid 标记**，不是 valid 表。
6. **fill / score / bucket**：`base=T[row]+round(K·s16/65536)`；`score=clamp(((base−anchor+31·w0)·s8)>>31,0,60)`。ns5：`K=144179,w0=33`（q=22）、`s8=65075262`、**T=anchor=8960 ⇒ δ=0**；`bucket30 ⇔ s16∈[−14,0]`；`abs(s16)≤20 ⇔ 桶 29–32`（41 个整数）；1 桶≈15 s16（±7.5）。ns1：K=150733、w0=34（q=23）。`T≠anchor` 时 s16≈0 的桶 `b*=31+floor((T−anchor)/w0)`（ns4 preview δ=+55 → bucket30≈s16 11..25）。
7. **eSM / 供给**：**REC eSM=42 100%**（ns3 331/331、ns4 370/370）→ T0[42]=18 → SDM18 `f0c=f28=0` → `pblm_pas 0x7F1BF8` 挂 → **w27p=0**（rec-only 2×8 s）→ **REC s16 只变 1 次后冻结 16–18 s**（ns8 例外：活切 21 次，min 仍 60）。只有 `eSM46→T0[46]=10→SDM10` 产 PD。快照 eSM 是**最后写入者赢**（`0x956820`×5 / `0x956850`×2），无配额；旧 7.6–10% 是 **request 占比**（146.9 req/s、11–14/s），不是帧占比。
8. **行 / state**：REC **B8=1**（S8C=5；9EC=0 时 `0x33D434→0x33D450` 写 `*CD=1` 落 row1）；预览的 **B8=4 是照片 AF 冻结残照**（S8C=−1）；半按 **B8=0**（S8C=2）；**B8=3**（S8C=0）是唯一未测的可计数行；B8∈{4,5,6} 清 S4C/retention 闭。`state 0..8`：0 停泊、1..6 活跃（`0x3841F0`）；3→5 还要 `state∉1..6`、S+10==0、S+6C≠0、S+78≤1、A4∈{0,2..9}、S+8C≥0；`T6=4q=88`、`T8=20q=440`；±9 限位带 → S+DB → G1 早退。
9. **accept/list/pick（ns5 17:55:12 = 175508）**：31 valid → **29 accepted**（u32 砍 2 个：+333/+1108）；桶 `{59:16, 0:9, 10,17,24,35}` → 桶和 `{0:32, 59:56, 35:4, 10/17/24:2}`；**w22=32** → what-if list `{B0,B59}`（B35 被并掉）→ `0x37F420` 选 B59（abs 59−30=29 < 30）→ s16≥541；**oracle 最好 = idx545 (+69, bucket35) 也 3.45×W24** → 改 pick 无解。`0x37F420` 并列取后；`mode3`=桶和最大；`out+0x85=pass`、`out+0x86=zone`。
10. **S6 结果/边界**：六窗 `main` 97–98%、`s98=3`、`S4C≡0`、REC s16 抽签 **1298 / 1757 / −112 / 46 / −49 / 964 / −60**；**0/5146 可计数 main 拍 `abs(S30)≤20`**（最好 ns6 −49、ns8 −60、half 88）；唯一 `S30=0` 的 ns3 preview（257 拍三闸全过）被 B8=4/s8C=−1 清；good 池只在 **photo AF** 态出现（ns6_b：b0 25/303、b1 41/450、min=1、same_gen=true），video 0 → **S6 原路（等/抽签）按窗 0.5–1%，No-Go；只做 0 改 E1/E2/E3 各至多 1 枪。**

---

## 2. 分层节点表（L0–L5）

> 表列：**节点**｜**函数/file（+关键字段）**｜**输入 → 输出**｜**当前值 / 已知**｜**级**｜**怎么关**（已关写 —，还糊指向 §4 的 H 组）。
> 记号：`∧`=与，`∨`=或，`abs()`=绝对值；`S+xx` 是 S 字段，`P+xx` 是 P 对象字段；"file" 全部是 `compress_pr_app.bin` 偏移。

### 2.1 L0 请求（usecase 行 → eSM → T0 → SDM → request/snapshot → ctx）

| # | 节点 | 函数 / file（+字段） | 输入 → 输出 | 当前值 / 已知 | 级 | 怎么关 |
|---|---|---|---|---|---|---|
| **L0-1** | **RecMode 行 → eSM** | `list1` 113×0x18 @ `0x209FA70`；row66/67（MOV 60p：f4=13,eSM=42,fps=60,param 0x1EAD3B78/BA0）；row94/95（MP4 60p：f4=12,eSM=42）；row109/110（MP4 60p/30p：f4=14,eSM=46,param 0x1EAD38F8）；30p 行 eSM=34 | 当前 mode/行 → eSM → sDriveInfo（`cam+0x17C8..17F7`，eSM=`cam+0x17E4`，C 槽） | 预览 eSM46 / REC eSM42 / 30p eSM34；C 槽写者 `0x939A10→0x939B20` ← `0x939C10`（每 msg，源 `[cam+0xC98]`）或 `0x939B70`（当前行）；C 槽=消费副本，**不产数** | ◆ static / ◇ live | 已钉；改 C 槽无效（旧 ex60 反例） |
| **L0-2** | **eSM 混合（请求快照）** | snapshot eSM=`0x1_111F2BDC4`（base `0x1_111F2BD30`）；`0x956820`（payload 0x168B，5 callers：0x4ECA3C/7C, 0x4ECC48, 0x4ECD08, 0x84C7A4）；`0x956850`（movieCtx，2 callers 0x8CA8FC/8CAB3C）；构造器 A 0x4EBDA0/B 0x4EC180/C 0x84C470/D 0x84E1A0 → 都 `req+0x20=0x1_111F2BDA8` | 不同 msg 的 payload / movieCtx → 同一快照 → request 取现 eSM | **最后写入者赢**；无按 eSM 的 branch/配额/优先级；`0x4ECD08` 每条 msg 派发前无条件刷；旧 7.6–10%（684 录制 337/4408）是 request 占比、非帧占比 | ◇ | **H02**：同窗 `0x89F368` request eSM 直方图 + `0x956820` payload 直方图（○ 未采） |
| **L0-3** | **T0/SDM 路由** | `T0`=0x4_1EAD4810（file `0x209E810`）；getter `0x83CCF0`（`T0[drive+0x1C]`）；`T0[46]=10`（`0x209E8C8`）、`T0[42]=18`（`0x209E8B8`）、`T0[34]=1`、`T0[0]=5`；SDM10 body `0x20C3F60`，SDM18 `0x20C3960`，SDM1 | eSM → T0 → SDM id → SDM body（h/v、Hwin/Vwin、tPdaf、area、d1/d2、+8A..8E、f0c/f28） | 46→SDM10 h1v3（41×19）；42→SDM18 h2v2（不产 PD，f0c=f28=0）；34→SDM1 h1v1（30p 正常）；T0[0]=5（stale 兜底=零几何） | ◆ static / ◇ live | 已钉；T0[42]=10/7/14、clone18 历史 fatal（不投） |
| **L0-4** | **SDM10 几何** | file `0x20C3F60`（192 B）；`0x97C6B4`（H_win→TG）、`0x97E190`（VdOut） | — → TG 行数/窗口、CE 几何、tPdaf | h=1,v=3；Hwin 6084 / Vstart 232 / Vwin 1138 / Hact 6064 / Vact 1136 / Vtot 1370 / Htot 6104；area out1[5]/[6]/out2[6]=6064/334/334；d1=d2=1/1；tPdaf `(13,235,2,4,0)`；+8A=1,+8C=0,+8D=1,+8E=1；f0c=f28=4；+7C=0,+46=20 | ◆ static / ◇ CE | 已钉；SDM 几何**不进 s16 式**（只 f0c=4 进 S1）→ **H10（K12）** |
| **L0-5** | **PBLM job 链（AF 事件泵）** | `0x4EC4B0` → `0x93C350` → `0x4A6D90(id2)` → `0x939F40` → `0x93A0E0` → `0x37B240`（x4 builder）→ `0x849740` → `0x8BC0D0` → `0x8A1160` → `0x714670` → `0x715D28` → `0x713580` → `0x714820` | AF 事件 → job → 元素/门 | **每 AF 事件一次（非定时器）**；**不读 request 的 SDM**（只读 desc8/x4）；REC `w27p=0` 是 0 job 还是 job 0 元素 ○ | ◆ 结构 / ○ 计数 | **H02**：入口计数 `0x37B240/0x849740/0x8BC0D0/0x714670/0x713580/0x714820/0x714A70` |
| **L0-6** | **SDM+0x8E → 6F0 / state18 准入** | `0x34D870` = u8[SDM[T0[eSM]]+0x8E] → `0x3775A0` → `ctx+0x6F0`；`0x374BD0` 要 6F0==1；S6 的 SDM18+0x8E=1 令 REC 6F0=2 | SDM+0x8E → 6F0=2 → state18（门/消费能被驱动） | 30p SDM1 +8E=1 → 6F0=2 占 27.1%；clean 60p SDM18 +8E=0 → 0.1%；S6 装 +8E=1 → state18 2015、gate 1755/1755；**不产 PD** | ◆ | 已钉；改回 0 纯回归（不投） |
| **L0-7** | **D1（eSM 常量）/ D0′（冻快照）** | **D1**：file `0x4E0A04` `f4 3f 40 b9`→`d4 05 80 52`（`ldr w20,[sp,#0x3c]`→`mov w20,#0x2e`），PA `0x4_1CF16A04`；**D0′**：`0x956820`/`0x956850` 各改 `ret`（`c0 03 5f d6`）+ 写 `0x4_11F2BDC4`=0x2e；**D0**：只写 `0x4_11F2BDC4`=46（瞬态）；C2：`0x956828/82C`→movieCtx 源（**反向**） | 把 request/snapshot eSM 份额抬向 100% | 全部**未上机**（诊断级）；D1 全格式全局、eSensorMode 仍 42 → 预期「SDM10 参数 × h2v2 源」假产品/左半/1 s 报错；C2 反向（46→0）；R1（rows 42→46）已失败 | ◇ / ○ | **H02 → P0 后**：D0′ 第一，D1 第二（预注册判据） |

### 2.2 L1 产数（SDM10 h1v3 → TG/CE → PBLM → stage A/B → DTO → snapshot → commit → fill → record → block P → S14）

| # | 节点 | 函数 / file（+字段） | 输入 → 输出 | 当前值 / 已知 | 级 | 怎么关 |
|---|---|---|---|---|---|---|
| **L1-1** | **CE/统计 → PD_CTX（含 DTO 平面）** | `0x89C0E0` monitor；`0x8CBDA0` f_entry；`0x89BE60` begin_in；`0xCEEE80` StatPas；CE `0xCF0350/0xCF0384`；完成 `0x37AF10` | sensor h1v3 strips → CE 统计 → `PD_CTX[slot]` block0/1（+4-phase map） | 7 槽×0xE2B8（slot6=`0x1_15C77550`）；block0 `+0xAEAC`、block1 `+0xC718`；`+0x00` recval、`+0x05..08` ROI、`+0x10` s16[779]、`+0x628` u32[779]、`+0x1254` bit[779]、`+0x155F` M2 标记、`+0xDF86` 覆盖图；DTO=slot+8：plane0 `+0x14` / plane1 `+0x1ACC` / plane2 `+0x3584`（block1 `+0x504C/+0x6B04/+0x85BC`）；W/H=41×19；recval0=0 / recval1=2 | ◆ 布局 / ○ CE raw 因果 | **H10（K12）**：同场景 SDM 单字段 A/B，读 x4/元素 hist/g3p/v6e |
| **L1-2** | **PBLM WDATA → elem 12×u16** | `0x713580`（iefw_pblm）；拆包 `0x713D20`(f0) / `0x714298`(f1)；ELEM 站 `0x714A70` | 20B WDATA → `u16[0]=v0, [1]=v2, [2]=v4, [3]=v6, [4]=v8, [5]=vA, [6]=vC, [7]=vE, [8]=v10, [9]=v12, [10]=v14, [11]=v16` | 每 job 3420+3268=6688；`w16=v0*100//v2`；`v8=round(v4/64)`；v12=0..5；v14 129–142；v16 119–127（末样）；v6∈{0,1,2}（3 从不出现） | ◆ 布局 / ○ 语义 | **H04（K3）**：v6×w16×v4/v8×w11/w14 joint hist；**H08（K9）**：v12 hist |
| **L1-3** | **x4 门记录** | `0x37B240`（每次 AF 请求重建）；`job+0x1E0`=`0x1_16CC3FB0`；f0/f1 各 0x28 | EEP `5C4C..5E` + recval0 → x4 | `[0]=7,[4]=25`（range）；`[8]=0/1`（w27 f0/f1）；`[0xC]=1`（stock）→**4（S6 v6 门）**；`[0x10]/[0x18]=150`（G3 两窗）；`[0x14]=100`；`[0x1C]/[0x20]=1056/1056,985/1075`（v4 窗）；`[0x24]=1`（pathB）；`[0x25]=0`（w11 捷径）；`[0x26]=0`（sp6c） | ◆ static / ◇ live | `x4[0x25]` 的 live 未直读（脚本取错偏移）→ H13；G3 已结 |
| **L1-4** | **PBLM 6 门 → plane0/1/2** | `0x714820`；门区 `0x714A70–0x714C4C`；写点 `0x714B7C/0x714B88/0x714C28` | elem + x4 → plane0=v4（valid 时）/0x7FFF、plane1=w16、plane2=pathB | 顺序：**range** 7<v8<25 → **w27** v12≥x4[8] → **G3** w16>150 → **vA<vE** → **vC<v10** → **delta** v8∉[14,18] → **t** 内层 → **v6==0**（w9=x4[0xC]=4）；w11 捷径 x4[0x25]=0。计数站：elem 0x714A70 / w27p 0x714AE4 / g3p 0x714B0C / vap 0x714B34 / vcp 0x714B4C / dfail 0x714B64 / v6e 0x714B6C / nb7c 0x714B7C / nbb8 0x714BB8 / patb 0x714C28 | ◆ 门序/计数 | 已钉；G3/v6 主导 ↓ 见 §1-4；**H04/H05/H08** |
| **L1-5** | **stage A（A/B/C/S1/S2）** | `0x379AE0`；`A 0x379F78`、`B 0x379F6C`、`C 0x379DA4`、`S1 0x379D34`、`S2 0x379D40`；stageA_tmp=`0x1_15C85810`（+0x618 u32/B、+0x1244 u16/A） |  DTO 平面 + desc8 + recval + lensData → A,B,C,S1,S2；A=u16[0x78F6E0(0,col,row)]（23×11）；d0=0.7X+0.3Xc（0x790420）→ B=round(65536/d0)；C=floor(P_A8·65536/10)；S1=0x100000−16384·(hdr_b−hdr_a)/m；S2=m·1,557,136；m=(recval&0xff)+1；hdr_a=DTO+0xAE4C(+0x10·face)、hdr_b=+0xAE54  | live：A·d0=40.9±1.5（38.98–44.56）；P_A8=400；hdr 照片 Δ=−2 / 视频 0；m=1（ns6 S80=0）/ m=3（ns5 S80=1） | ◆ 公式 / ◇ 数值 / ○ live A/d0 逐格 | **H03（K2/K5/K10）**：同拍读 A/B 缓存、4-phase 原始 plane0、hdr、m |
| **L1-6** | **stage B：P̄（w0/w3）→ s16** | `0x37A7AC`；w11/w14 `0x37A530–0x37A574`；w3 `0x37A700–0x37A770`；簇支 `0x37AC38–0x37AC84`；ref 支 `0x37A9E4–0x37AA3C`；s16 `0x37AAE4–0x37AB80`（写 `0x37AB80`） | 4 phase 的 plane0/plane1 → w11,w14,w3,w0,w6 → s16；写 `block+0x10+2·idx` | `w11=#(plane0≠0x7FFF)`；`w14=#(plane0有效 ∧ plane1>199)`；`w3=4×4 邻差≤w28 的最大一致数`；簇支 w0=Σ簇内 plane0、w3=abs(簇)、w6=max(簇内 plane1)；ref 支取最近相、w3:=1；`s16≈18.5625·m·(1024·P̄−S1)/(A·d0·P_A8)`；P̄∈[449,1567]；4 窗 s16 −1972..+1871；w3=0 ⇔ w11=0 | ◆ 结构/公式 / ○ live w0/w3/P̄ | **H03（K5）**：读 4-phase 原值、w3 直方图、P̄（不要只读 s16） |
| **L1-7** | **stage B u32 / stage C bit** | `0x37AB6C–0x37AC34`（u32）；`0x37A25C–0x37A3E4`（stage C） | w6 → `block+0x628+4·idx`；plane2 → `block+0x1254+idx` 4-bit | u32：`w6>199→0；160..199→1；151..159→2；invalid→3`；`u32≤1 ⇔ w6≥160`；bit: plane2≠0；`0x380560` 5×3 popcount 读它；u32 不进 s16；bit 与 u32 不派生；`0x155F` M2 hit（write-only） | ◆ | 已钉；**H04（K4）**：w16 细桶 + w6×u32×w11×R joint；**H07（K8）**：W+5C03/A074 |
| **L1-8** | **snapshot → P → promote → Punit** | `0x37DC50` snapshot；`0x37DCB0` 读镜位；`0x37D5C0` 轮转；`0x376FCC–D4` promote；`0x37DE40` 槽查找 |  PD_CTX slot → P（`Punit[8]` pending）→ `Punit[0]` 当前 P；`P+0xB0`←PD_CTX+0xAEAC（0x30D8）；`P+0x3188`←+0xDF86（0x30B）；`P+0xA8`←u16[+0xDF84]；`P+0xAC`←u32[+8]（src8/dedup）；`P+0x6C`=key；arr2 8 槽×0x3498 `0x1_0FDFBE30`；`P_cur=0x1_0FDF8998`；`Punit[0]`/`[8]` 都只用 2 槽  | live：Punit0≠Punit8（3 次）；P 在 arr2 槽间轮转；same_gen 只在 ns6 照片态 true | ◆ 布局 / ○ promote 时序 | **H01（K1）**：Punit0/8 + same-gen 同拍 |
| **L1-9** | **commit → R（16 槽环）** | `0x37DCD0`；dedup `*0x1_0FA3B424`=P+0xAC；slot 查找 `0x37DE40`；key P+0x6C；head `0x1_15C8898C`；`R0=0x1_0FD61E18`；stride `0x96B8` | P（+ctx+0x38）→ R 槽（`P_obj=R+0x61D0`） | `R+0x61CC`←ctx+0x38（anchor）；`R+0x6168..6B`←P+0x191C+5..8（ROI，仅 block1 一份）；memcpy `R+0x61D0←P`（0x3498）；`R+4=P+0x6C`；`R+byte0=1`；`T1=R+8`、`T2=R+0x30B8`、`u1=R+0x8114`、`b1=R+0x7AFC`、`b0=R+0x6290`、`R+0x616C`=T[19] | ◆ 全链 / ○ live slot | **H01**：同代判据 `memcmp(P+0xC0,R+0x6290)==0 ∧ memcmp(P+0x192C,R+0x7AFC)==0` |
| **L1-10** | **fill（s16→record）** | `0x37C400`；reset `0x37C41C–470`；T `0x37C4BC–510`；K/w0 `0x37C520–5A8`；主循环 `0x37C77C–0x37CA78`；s16 读 `0x37CA04`；base `0x37C97C–B4`；score `0x37C9B8–E8` |  P block s16 + ROI + T + anchor + K/w0 → record（T1 `R+8`、T2 `R+0x30B8`，779×16B）；s16=ldrsh[P+0xC0+2·(0xC36·face+row·41+col)]；0x7FFF→skip；`base=T[row]+round(K·s16/65536)`；`score=clamp(((base−anchor+31·w0)·s8)>>31,0,60)`；record `+0 col,+1 row,+2 idx,+4 base,+8 ret,+0xC score,+0xE score`；score=0x00FF=未 fill；K=144179/w0=33（q=22）、s8=65075262；K=150733/w0=34（q=23）  | live：ns5 T=anchor=8960（δ=0）；ns4 preview δ≈+55；`score` 复算 31/31、81/81 命中 | ◆ 结构/formula / ○ live T/anchor | **H01**（δ 同拍）；**H01**（δ 分布） |
| **L1-11** | **block(P) + S14/S80 → S30** | `0x38894C–0x388958`（S14←S70>>16）；`0x383800–0x383844`（读 S80/S14→S30）；`S14=u16[S+0x14]`、`S80=u8[S+0x80]`、`S70=u16[S+0x70]`、`S74` |  P=[Punit0] 的 block s16 + S80 + S14 → S30、S34；`S70=word=idx<<16｜row<<8｜col`；`S14=idx`、`S80=pass`；`S30=ldrsh[P+0xC0+2·(0xC36·S80+S14)]`；`S34=sdiv(P_A8·S30,P_68)`（400/400→=S30）；S12/S14 只在 S+10==0 刷新  | **S30 读 P block，不是 R 的 T2**；ns5 175136 T2 idx361=0 但 S30=179；ns4 T2 idx389=14 但 S30=−112；main abs(S30)≤20 0/5146 | ◆ 代码 / ◇ 同代错位 | **H01**：同一次 CALL 原子抓 P block + T2 + u1 + S14/S80/S30 |

> **valid 0.017% 的账**（stock-150 四窗，见 §1-4；引用必须带窗口与分母）：`nelem 6,928,768 → w27p 3,090,890 (44.61%) → g3p 269,973 (3.90% nelem / 8.73% w27p) → v6e 257,117 → nb7c 6,212 (2.42% v6e / 0.0897% nelem) → valid 1,611 (0.0233% nelem) → u32≤1 1,252 (0.0181% nelem)`。逐窗 nb7c/nelem 0.0076–0.234%（31× 差）；**别写成「60p 常数」**。G3 后 v6 通过率 60p 2.42% vs 30p 74.86% = **31×**；**G3=100 单独试过**：valid 31,842，但 u32≤1 仅 612（1.92%）、main 757 全 code1、无对焦动作 → 弱固定点（假收敛）。

### 2.3 L2 评估 / 选（Y1 → s98 → 资格门 → list → accept → 61 桶 → pick → out → S78 → S30 → F2 → S4C → s98=5 → w21 → CALL）

| # | 节点 | 函数 / file（+字段） | 输入 → 输出 | 当前值 / 已知 | 级 | 怎么关 |
|---|---|---|---|---|---|---|
| **L2-1** | **Y1 入口 / 行拷贝** | `0x389390`；T[98] 表 `file 0x1148AE8`（9 行×8B，b4=w27,b5=w20,b6=w21）；callers：`0x33C444`（w0=*CD74658=1..6）、`0x3797DC`（w0=5）、`0x38DD88`（w0=0）；e390 站 `0x389AF0` | w0（行号）→ 拷 20B 行 → `S+84/88/8C/90/94`、`S+B8`；同时 `T[98]`、`S+1C`、`S+20`、`S+D0`（`0x37DCB0`）、`S+A4`（`0x38942C`） | T[98]：`[0]=(1,0,0),[1]=(1,0,0),[2]=(0,0,0),[3]=(0,1,1),[4]=(0,1,1),[5]=(0,1,0),[6..8]=(0,0,0)`；w20=T.b5 走 pathA，w21=T.b6 控 CALL；Y1≈60/s；e390→CALL 差=清门 | ◆ | 已钉 |
| **L2-2** | **s98 FSM 0..8** | `0x389010`（`0x3890BC` 写 `S+98`） |  s98 + S6C/S10/state/S78/A4/S8C/S4C/S20/S5C/S60 → 新 s98；`0/1/2`→qualify（0→3，非0→2；B4≠0 补 `S+D4`）；`3`：S6C==0 保持；S10≠0→4；state∈1..6→0；S78>1→（A4==1→0；否则保持3）；**S78≤1→3→5 唯一门 `0x38930C`**；否则 S20==3→7，否则保持 3；`4`：S10==0∧S78≤1→3；S10≠0→0x387C00(B8)/S5C<S60/elapsed；`5`：S10≠0→4；S78≤1→`0x3891FC`；`6` 默认保持；`7`→3 或 8；`8`→3  | 六窗 s98=3（ns8 有 3↔4 91 拍）；s98 从未 5；s98=7/8 无 live | ◆ 全迁移 | 已钉；3→5 门见 L2-14 |
| **L2-3** | **qualify 0x388F60** | `0x388F60`（纯谓词；`0x83C110`）；读 P_obj、B4、A4、cam+D64、BF、P+0x74 |  → 0/1；`P_obj==0→1`；`B4==0→0`；**A4∉{0,2..9}→return B4**；`cam+D64==0 ∧ (0x83C110(cam+0x1778)&0xff)≠0→0`；否则 `BF != P_obj+0x74 → 1`。**白名单=desc10 的 10 行里 block0-primary 的 9 行**（row1 是唯一 block1-primary）；A4=1 是「退成 B4」不是坏数据  | 30p golden A4=1 的 130 拍全在 s98∈{3,4,5}（qualify 没跑）→ 不矛盾；A4=1 只与 s98 0/2 同拍（60p 6 run 13,200 行，0 反例） | ◆ | 已钉；**H11**：A4=1 的 live 原由（WCA6、S+A0、cam+2F4F） |
| **L2-4** | **A4 / A0 / recval0 / desc10** | A4 写 `0x38942C–0x38945C`；S+A0 `0x3898E8`；recval0 `0x37BD40`；`desc10` file `0x1500CF8`（10×0x14：row, recval0, recval1, pass0, pass1）；行表 `0x1500DC0`；w26 表 `0x1500CE0`=`[4,0,0,6,5,4]` |  P_obj+0xB0 / S+A0 / recval → A4、recval0；`W+0x5CA6==0` → `A4=(P_obj+0xB0!=0)`；desc10 `{row0:(0,0,2,0,1), row1:(1,4,2,1,0), row2..9:(2..9,1..8,2,0,1)}`；`recval0=4 ⇔ bit2(cam+0x2F4F)==0 ∧ S+A0==1` → row1（m=5/更坏）；A4=1 对调 pass0/pass1（block1/表2 先）  | live：ns6 三态 recval0=0（S80=0, m=1）；ns5 175508 recval1=2（S80=1, m=3）；A4=0 常态 | ◆ | 已钉；**H11**（A4=1 live） |
| **L2-5** | **B4 / BF / EC / P+0x74** | B4 置 `0x38A274`、清 `0x389AFC`；EC `0x38A2A8`；BF `0x38A2B0`；P+0x74：`0x37D9E0`（arr2 路）/ `0x37DA40`（P_cur 路），均 `bl 0x38A160` 后 `strb` | re-arm / 代际 → B4、EC、BF；P prep 时抄 BF → P+0x74 | `EC=(EC+1)&7`；`BF=0x10+EC`（0x10..0x17）；B4= re-arm 后待资格（=1 则 qualify 先短路）；`BF != P+0x74` 即「代际没追平」；追平有 ~150 ms 天然延迟 | ◆ | 已钉；**H12**：BF/P+0x74/EC 同拍（旧 U10） |
| **L2-6** | **eval 入口 0x388310 → gate 0x388100（F 门 + 覆盖/几何）** | `0x388310` eval 入口（唯一 caller `0x389AD4`）→ `0x388100` gate；F 门 `0x374450`（表 28 项 F1.0–F22×100；W+5C26=800 / 5C7E=1800 / 5C40=1800）；zone D56/58/45..4C；B8；P+3188；cam+AA0；ctx+6FE | D/P/S/cam → ret 0/1 + 子码 `S+9C`（1/2=F 门，3=覆盖全不命中，4=zone 几何坏/空） | 今日 F4.0=400 ≤ 800 → 过；`S+9C=0` 100%（ns3 gate 960/960）；D58=4 → **shape>1 走 `0x38824C` 几何支**，不靠覆盖命中；**不读 SDM/eSM** | ◆ | 已钉；**H11**（U15：shape=15 / B8=6 / AA0=8 的别的分支 live） |
| **L2-7** | **0x381D90：2 pass × 2 zone = 4 out** | `0x381D90`（唯一 caller `0x3883FC`）；`0x381F28` 读 S+88；`0x382378` mode2；尾部 `0x3822C0–0x3825D8`；`0x3825D0` 终写 out+0x80 | S+88.low / D[zone]+0x36e / shape / desc10 / 4 条 out 的 code/word/target/u32 → out×4 → 选 1 | out = `0x388310` 的 `sp+0xA8`；条 = `out + 0x38·pass + 0x1C·zone`（0x1C）：`+4` code、`+8` word、`+0xC` target、`+0x10` u32；尾 `+0x74` thr、`+0x78` D0、`+0x7C` BC、`+0x7E/7F` zone pass 位、`+0x80` 总码、`+0x84` 子码、`+0x85` pass、`+0x86` zone；**mode 是每 (pass,zone) 的局部量 `[sp+0x114]`**（S+88.low≠0 → 看 D[zone]+0x36e：0→mode2、≠0→mode0；S+88.low==0 → 0x93A9C0 路）；`D+0x36e` 恒 0；D+0x36f=1 才 zone1 mode0 | ◆ 规则/布局；60p 终选恒 zone1（tie-break 默认落点） | 已钉；**H13**：`[sp+0x114]` / D+0x36e/f live |
| **L2-8** | **0x380FB0 → 0x380560：scan → 两滤 → accept 61 桶** | `0x380FB0`；`0x380560`；scan `0x3806EC/0x380708`；桶 `0x380714`；`0x3807E4`；`0x380D0C–D34`；`0x380E64/0x381134/0x381980/0x381990/0x381904`；alt 路 `0x3811A4`、第二次 0x380560 `0x3818E8` | R 的 record 表 + block u32/bit/s16 + W → scan 5×3（194 格/Y1）→ 两滤 → 61 桶 + 链节点 arena | 滤1 `record+0xC>0x3C`→skip（**=valid 检查**，valid score 0..60，invalid 0xFF）；滤2 `block+0x628 u32>1`→skip；**61 槽×0x18**（`+0x10` 桶号 0..60、`+0x12` u16 加权和、`+0` 头、`+8` 尾）；链节点 0x18（容量 280，`0x3807E4 cmp #0x117` 仅日志）；**桶号=score**（60→59；bit2=1→15+(score>>1)）；LUT `0x380f90 {4,2,1,0}`（u32 0→4,1→2）；ns5 29 accepted：hist 见 §1-9 | ◆ | 已钉 |
| **L2-9** | **0x37FAB0 桶 → list** | `0x37FAB0`；w22 `0x37FAE4`；合并 `0x37FBCC–0x37FCA4`；保留门 `0x37EDD0`；flag `0x37FE04/0x37FE98`；trim `0x37FCB4–0x37FDB8`；list 尾 `+0x7a0` count、`+0x7a1` flag | 61 桶 → ≤61 entry×0x20 的 list | `w22=16`；arg3≠0→`2·max(16,round(total_w/8))`；bit2=0→`<<1` ⇒ **32**；run 加权和≥w22 且 `0x37EDD0` 留才收尾，否则重开；`0x37EDD0`: 桶和>16→留，否则桶链 record[0]/[1] `abs(Δcol)≤1 ∧ abs(Δrow)≤1`→留；count==0→**全桶 fallback flag=0**，否则 flag=1；ns5 what-if：**list={B0,B59}, count=2, flag=1**；B0 桶和=32 刚好卡线 | ◆ 合并规则 / ○ live list | **H13（AP1/AP2/AP3）**：读 `[SP+0x128+0x7a0/7a1]`、各 entry 桶号/桶和；**trim 的 arg2 两份报告冲突**（见 §4-13） |
| **L2-10** | **0x37F4E0 / 0x37F420 / 0x37F530 / 0x37F5E0：mode 初选 + argmin** | `0x37F4E0–0x37F578`；`0x37F420–0x37F4BC`（`0x37F47C subs #0x1e`）；`0x37F530–0x37F578`；`0x37F57C`（mode3）；`0x37F5E0–0x37F7D4`；`0x37F7BC` |  mode + list → 1 条 entry（rep 桶）；count==0→NULL；**count≤1→entry0**；mode1→首条；mode0→末条；mode3→**桶和最大**；default（2）：`W02[1].bit6 ∨ [list+0x7a1]`→`0x37F420`，否则 `0x37F530`（桶和最大）；`0x37F420`=argmin abs(桶−30)、**并列取后**、不读 s16/桶和；`0x37F5E0` 的「新候选 scan」仅在 W02[1].bit7=1（live 0）→ 不执行  | live：ns5 -> 真实 list 为 B59（abs(59−30)=29<30）→ s16≥541；oracle 最好 69；A1 只在 `count≥2 ∧ mode∉{0,1,3}` 的 default 支有用 | ◆ 规则 | 已钉；**H13**：`[sp+0x114]`、D+0x36f、flag（A1 是否生效 ○） |
| **L2-11** | **0x380170 桶内选 record → s16 门 → code** | `0x380170–0x3803D0`；s16 门 `0x380D0C–D34`；area 门 `0x3810D4/0x381114/0x381124`；dup `0x380E50`；alt `0x3811A4` |  entry（rep 桶链）→ record → code/word/target；桶链遍历；外层 u32 档 0..3；`dist²=(16·(col−refcol))²+(w23·(row−refrow))²`（flag=1 参考中心窗；0→zone 左下）；平局比 base（大者胜；mode1 反序）；seed 快路；shape 5..14/15 边界；**s16 门 thr=50·(recval0+1)**（A0=0→50）；area 门 5×3 sum≥30→code0、≥8→code1、9×5→code3、<8→code4；NULL→code5  | 出码表：0 强 main / 1 弱 main / 2 dup/null-pick / 3 9×5 / 4 low / 5 无候选或 gate / 6 初值；`out+0x80` 0/1=main，2..6=other | ◆ | 已钉；**H14（AP7）**：桶内选择 live；**H14（AP11）** arg6 语义 |
| **L2-12** | **out 选 1 → S78 / S70 / S74 / S7C / S80 / S14** | 合并 `0x3822C0–0x3825D8`；`0x388470→S+78`；`0x38852C→S+7C`；`0x388538→S+70/S+74`；`0x388540→S+80`；`0x38891C→S+0`；`0x38894C–958→S+12/S+14` |  4 out → 1 → S78；选中条 → S70/S74；S80/S14；`S78=out+0x80`；`S70=out_sel+8`=`idx<<16｜row<<8｜col`；`S74=out_sel+0xC`（target，未 clamp）；`S7C=out+0x86`=zone；`S80=out+0x85`=pass；`S80`=desc[3+pass]=arg10；**S12/S14 仅当 S+10==0**；S0=1（main）；`S+C0=R`  | 段 A：每 zone 选趟（低 code 胜；平局 pass1；两趟≤1→启发式）；段 B：zone 间（c0>1 低 code 胜平局 zone1；两趟 main→abs(t0−t1)<5·BC ∧ b0==b1→target 大者胜，否则 b0<b1→zone0）；60p 终选恒 zone1 | ◆ 规则 | 已钉；**H12**：S+10 hold live |
| **L2-13** | **S30 / S34 / S2C** | `0x3837FC`（S0=1 备式）/ `0x3830D8`（S0=0 主式）；`0x383800–0x383844` |  S14/S80 → S30；P_A8/P_68 → S34；S2C=T 或 D0；S0=1：`S30=ldrsh[P+0xC0+2·(0xC36·S80+S14)]`；`S34=sdiv(P_A8·S30,P_68)`；`S2C=T[row]`（`0x37E0D0(R,row)`）；S0=0：S30=sdiv(10·(B0−D0),S+BC)；S34=sdiv(10·(B0−D0),P+0x6A)；S2C=D0  | 六窗可计数 main 拍 S30 0/5146 ≤20；ns3 preview S30=0（B8=4）；ns6_b S30=4 但 S34=−74、b0[430]=−20（非原子） | ◆ 代码 / ◇ 同代 | **H01**：同拍 S30/S34/S14/S80/S0；**H01**：S30=4 原子性 |
| **L2-14** | **F2 三门 → S4C → 3→5 → s98=5 → 停 CALL** | `0x3830A0`（唯一 caller `0x389BDC`）；F2 三门 `0x38359C` / `0x383358–0x383380` / `0x383384`；命中 `0x383418`→`S+49=1,S+4C++`；清零点 `0x383764/0x383788/0x388070/0x38A1B8`；`0x38930C–0x389344`→`0x3890BC`；`0x389BB4 cbz w21` |  S30/B0/D0/S3C/w19 → F2 命中；S4C → s98=5 → w21=0；① `abs(S30)≤W24=20`；② `abs(B0−D0)≤2·BC·W24/10=4q=88`；③ `w19≥abs(S3C)`（w19 from S+44；REC=8400，preview=0x7fffffff，half 0x7fffffff；B8=6 例外）；命中保留：cam+D54==0 ∧ S78≤1 ∧ P88=P8A=P8C ∧ B8∉{4,5,6}；**3→5 唯一门**：S+6C≠0 ∧ S+10==0 ∧ state∉1..6 ∧ S78≤1 ∧ A4∈{0,2..9} ∧ S+8C≥0 ∧ **S+4C≥S+8C** → w20=5 → s98=5；s98=5→T[98] 行5 b6=0→w21=0→不再 `bl 0x3830A0`（pathA `0x388310` 仍每 Y1）  | **闸① 0/5146 是卡点**；S4C≡0；3→5 其余前件今日全开；s98=5 后自动停 CALL | ◆ 公式/门 | **H01/H16**：四门同拍从未出现（0/5146 读数） |

> L2 小结（accept-pick 结论）：消费侧**没有未知机制级黑洞**；最可疑单点是 `0x37FAB0` 的 w22=32 run 合并（把 29 accepted 的 6 桶压成 {B0,B59}，丢 B35/+69），但 oracle=69 也 3.45×W24 —— **改 pick 无解**。ns5 真实 list 为 B59 端（s16≥541，比 oracle 差 472=7.8×）。**根因仍在 pool + 同代**。

### 2.4 L3 执行（CALL → cmd9 → lens → D0 反馈 + D0/T/anchor 环）

| # | 节点 | 函数 / file（+字段） | 输入 → 输出 | 当前值 / 已知 | 级 | 怎么关 |
|---|---|---|---|---|---|---|
| **L3-1** | **CALL 门** | `0x389BDC bl 0x3830A0`（返回 `0x389BE0`=call 站）；前置 `S+0≠0`（0x389870）∧ `w21=T[98].b6≠0`（0x389BB4）；`S+6D==0`、`s98≠6` | s98 / w20 / w21 / S6D → 是否 bl | 今日 s98=3、w20=w21=1、S6D=0 → CALL 每拍（ns3 s98=3 327 拍）；s98=5 后 w21=0 自动停；`S+0==1`（main）走备式 | ◆ | 已钉 |
| **L3-2** | **0x3830A0 内：S38/S40/S3C（步长）** | `0x3830D0`（主/备式）；`0x38355C–98`；`0x3831F4–22C`；`0x3837C4–F8`；`0x383688/6B8` |  S30/S34/B0/T/D0/W34 → S38、S40、S3C；`x28=round(W34·(B0−S+2C)/100)`（W34=80；S+2C=T）；`S38=D0+x28`；g0 由 abs(S34) 查 {1000,500,300,100} 插值（<100→80）；B8=1 时 ×24/60 → g=0.4g0（下限 7）→ `S+40`；`S+3C=round(S+40·x28/100)`（再被 w19 钳）；`S+50=abs(S3C)·S+C8`；`S+48`=sign  | live：ns5 S40=32、S3C=28、S30=46；REC S3C=133（被 w19 钳） | ◆ 公式 | 已钉 |
| **L3-3** | **commit 出口（S+1C）** | `0x383B1C` 按 S+1C：`0x383B30/38/40`（cmd9）；`0x383E00`（cmd10）；`0x383E70`（cmd11）；`0x383BF0`（cmd7） |  S+1C → 写 `ctx+57C/0/C/560`；`S+1C=0`→**cmd9**：ctx+57C=w23、ctx+0=sign、ctx+560=9；1→cmd10（写 S+3C→AFobj+0xe、ctx+560=0xA，不写 57C）；3→cmd11（ctx+57C=w23、ctx+560=0xB）；其它→cmd7；`S+1C` 写者 `0x3893FC`（0/1）与 `0x384020`（W+5C04 bit8..11→0/1/2/3）；S+1C==0 到 0x383B1C 必 commit（中间无别的条件）  | live 60p：S+1C=0 → cmd9；W+5C04=0（今日读数） | ◆ | 已钉 |
| **L3-4** | **w23 clamp / G1 限位锁** | `0x383464`；`0x383CDC`（>AC 钳 AC，S+28=3）；`0x383D2C`（<A8 钳 A8，S+28=2）；`0x3834C8 cbz w19`；`0x382CF0` 写 S+DB |  S49/S48/A8/AC/D0/D9/DA/DB → w23 / 是否早退；clamp 到 `[A8,AC]`；`S+49≠0` 跳过钳位；`w19=S+DB^1` → 0 则早退（不写 ctx+560）；±9 限位带（`abs(D0−AC)≤9`→D9、`abs(D0−A8)≤9`→DA）；S+DB=1 条件：`S+28∈{2,3} ∧ 端点旗`；re-arm `0x38A180` 清 S+28 解锁  | 24mm 端：A8=7418 / AC=13607（span 6189）；旧 85mm：9822/42081。**rt：72 commit 后 S+DB 锁 → 1224 次 call 0 commit → re-arm 后 +1=75；rt2：52→862**（◇静态+轨迹） | ◆ 静态 / ◇ live | 已钉；G1 live（S+DB/S+28/D9/DA）未同拍→H11 补 |
| **L3-5** | **ctx+57C → cmd9 → lens** | `0x364350`（cmd9 分支 `0x3647B8`）→ cam+A18=57C、A20、A24、A2E、16AE → `0x79E9D0` 写 lens（+0x1CC/+0x14/+8/+0x16/+0x1C8）→ `0x783570` → `0x77A430` 9B 帧 → `0x77A4B0` → `0x77CC20` 队列（≤5）→ CSIO `0xAEB760` → 镜头 |  ctx+57C/560 → 镜头命令；`ctx+560=9`；`0x38A670`（cmd9 前）：ctx+560==9 → `0x326D70(ctx+580,ctx+6EC,u8[W+5C28],1,1)` 返回写回 ctx+57C（默认恒等；`ctx+6F0==2` 的二 F 门 + 限幅支才会变）；ctx+57C / ctx+1C / S+74 写者均有记录  | 静态链 ◆；live 未闭环的只剩「ctx+57C/560→lens 读回」 | ◆ 静态 / ○ live 尾 | 已钉；旧 U19/`FE5` 写者 ○（低优先） |
| **L3-6** | **D0 反馈 / anchor / T 环** | `cam+0xB94` → `0x376F60` → `ctx+0x38` → `0x37DCB0` → `S+D0`；`ctx+0x38` → `R+0x61CC`=anchor；fill T[row] → base → target → ctx+57C → lens → D0 |  镜头位置 → D0 / anchor；T=anchor 时闭环；ns5：T=anchor=8960（δ=0）；ns4 preview：δ≈+55；ns1 plateau δ=0；锚点 = commit 时镜位；`S+74` 不 clamp（clamp 只到 w23）；D0 不是 setpoint：`s16` 式里没有 D0  | live：s16 在 D0 走 +4236/−1559 时不动（ns3/ns4 开环）；ns8 活切格 min 60 | ◆ 结构 / ◇ live | **H01**（δ 同拍）；**H01**（δ 分布） |
| **L3-7** | **re-arm / BF / EC 代际** | `0x38A200`（←0x3342F0 / 0x38EFF8）；`0x38A180`；`0x387C70`；`0x38A2A8/2B0`；`0x38A274`；`0x33D408`（9EC→*CD→B8） |  state18 进入 → EC++/BF++/B4=1；re-arm 清 S4C/S49/S58/S28/S54；`EC=(EC+1)&7`；`BF=0x10+EC`；B4=1；`*CD74658==4` 时 `0x3342F0` 跳过 0x38A200（不 re-arm）；re-arm 不写 record  | 00:29 BF 追平 ~150 ms；00:31 A4=1 锁 95 s；B4 1 会挡 s98 | ◆ | 已钉；**H11**：A4=1、CD=4 后果 |
| **L3-8** | **30p 正常闭环（正对照）** | 30p clean = `361+T0+A0`（不装 SDM18/NOP/A1） | — | 30p：`S4C=5` 44 拍 / `s98=5` 28 拍（cg30）；`main` 61.6–77.1%；nb7c 251,479（9.96% w27p）；唯一验证过能正常 AF 的基线 | ◆ 旧读数 | 可用方案 A；**H09**：30p s16 从未直读 |
| **L3-9** | **G1 早退 / commit 计数对账** | `0x3834C8`（w19=0 早退）；`0x383B40`（commit 站） | — | rt：call=1300、commit=75（72 次全 commit→限位带→1224 次 0 commit→re-arm→+1）；rt2：call=914、commit=52（52 全 commit→862 0 commit）；#1 call=420/commit=0 归因未同拍（○）；**call≠commit** | ◇ | 已钉；#1 归因仍 ○（低优先） |

### 2.5 L4 状态 / 行（state 1..8、B8 行 0/1/3/4/5、s8C、A4/B4/BF、D45/D58/zone、覆盖图 P+0x3188）

| # | 节点 | 函数 / file（+字段） | 输入 → 输出 | 当前值 / 已知 | 级 | 怎么关 |
|---|---|---|---|---|---|---|
| **L4-1** | **state 0..8 FSM** | `0x3843B0`（唯一 caller `0x387F04`）；ST=`0x1_15C88FE8`；`0x3841F0=(state−1)<6`；dispatch `0x384520`；`0x384110` 到位；state0 `0x3844EC`；state8 `0x38483C–80`；mean `0x384A14–88` |  S+78、B8、D9/DA、D56/58、ST → ST、out+0/4、S+B0；**0 停泊**（s78≥2 计满 `req+0x30` → 1/3）；**1..6=扫描/目标**（`0x3841F0`）；out+4：1→AC（D9==0）或 A8（D9≠0）、2/3→A8、4→AC、5/6→clamp(mean)、7→失败(−0x800000)、8→保留；1/4 是上端相、2/3 下端相；**state 不写 s98**（只在 1..6 由 s98 FSM 清 0）；zone/种子变 → state=0（`0x384430/0x384708`）  | 60p REC 常态 state=0；half：state 0→3→4→6→7→0；a1rt 有 state8；**state7 卡死 saved=0**（half 26 拍） | ◆ 全分支 | 已钉；**H11**：state7/8 live |
| **L4-2** | **到位谓词 0x384110** | `0x384110` | ST+4、S+D0、A8/AC、D9/DA、K、W24 → 0/1 | `T6=((2·W24)·K+0x8000)>>16 = 4q = 88`；`T8=((K·200)+0x8000)>>16 = 20q = 440`（24mm q=22；旧 85mm 1040）；`abs(D0−ST+4)≤T` → 1；端点/`D9`/`DA` 也判 1 | ◆ 逐指令 | 已钉 |
| **L4-3** | **连续性门（T[row] 连续性）** | `0x3847D0`（1/4 支）/ `0x384CF4`（2/3 支） | ST+0x38(lastP)、R、S+0x70/71、R+0x616C+4row、S+74、ST+0x30/34、D0 → accept/break/new streak | row=`u8[S+0x71]`；`curT=R+0x616C+4row`、`oldT=lastP.T[row]`；state∈{1,4}：`oldT≥curT ∨ oldT≤S+74`→连续；state∈{2,3}：`oldT≤curT`→连续，否则 oldT≥S+74→新 streak；w4 只在 `ST+0x30==state`（steady）算：saved∈{2,3} 要求 D0 回到 ≥entryD0，其余要求 D0≤entryD0 | ◆ 本轮新解；live 的 ST+0x38/lastP 未采 | 已钉；**H11**：live 验 |
| **L4-4** | **B8 行表（7 行×20B）** | file `0x1500DC0`；`0x389390(w0)` 拷 20B：`S+84←+0`、`S+88←+4`、`S+8C←+8`、`S+90←+0xC`、`S+94←+0x10`，写 `S+B8`（`0x389484`）；w26=`0x1500CE0[w0−1]` | w0 → 行 → S+84/88/8C/90/94、B8 | 行0：S8C=**2**, S88=0x01000000；行1：**S8C=5**, S88=0x00000101, S90=1, w26=4；行2：−1；行3：**S8C=0**；行4：S8C=−1, S94=12, S88=0x01000001；行5：S8C=−1, S88=0x01010001；行6：S8C=−1, S94=12, S88=0x00010001；**只有 S8C≥0（行 0/1/3）能计数/到 5**；retention 只允许 B8∉{4,5,6}；行4/5 掩码置 S+BE=1 | ◆ 逐字节 | 已钉 |
| **L4-5** | **B8 行选择链（9EC / *CD / AFM）** | `0x33D408–0x33D494`（state0 handler；进块要 cam+AA0==8 ∧ ctx+6F0==2 ∧ AFM∈{1,2,3,9}）；`0x33D434` 读 `cam+0x9EC`：0→`0x33D450` 写 `*CD=1`（→row1）；≠0→`0x33D494` 写 `*CD=4`（→row4）；AFM=3→3；AFM=9→6；AFM=1→2；`0x33BA7C` 六门→5；另 `0x38DD88`(0)、`0x3797DC`(5)、旁路 `0x38A020`(只写 B8 不拷行) | 9EC / AFM / *CD → B8 行 | `*CD`=`0x1_0FA3AF94`；`9EC`=`cam+0x9EC`（`0x33AC40` 按 cam+D38 重写）；**REC 时 9EC==0 → CD=1 → B8=1**；预览的 4 是照片 AF 冻结残照；**没有「REC 直接写 B8=1」**；全部 32 列窗里 eSM42 的 B8=4 = 0 行（0/9,767） | ◆ | 已钉；**H11（U1）**：9EC/D38/D3C 当拍值 |
| **L4-6** | **D 字段 / zone / 重建** | `0x385CE0`（`0x389564→0x3768D0→0x374C50→0x38A9A0`）；`0x386420`（D+56 唯一写）；`0x386880`（D+36F=1）；`0x386CDC` clone |  AFZ/种子/6F0/行 → D；`D+0x56` zone 数（1..2）；`D+0x58` shape（0..4，15 特判）；`D+0x45..48`/`+0x49..4C` zone rect；`D+0x14..1A`/`+0x1C..22` 种子；`D+0x3C+4z` center `{u8 cx,u8 cy,u16 idx}`；`D+0x36E=0`（`0x385F0C` 清；zone0 永 mode2）；`D+0x36F=1` 四条件（count==1 ∧ w13≠0 ∧ shape∈{0,2,3,4}）→ zone1 mode0；**D58==1** → clone（×2）；D58∈{2,3,4,0} → 增补  | live：D45=(20,9,5,4)（s16scale2）、D45=(15,5,13,6)、D58=4（postgate）；D+0x36E/36F **从未 live 直读** | ◆ 布局/规则 | 已钉；**H13（U4）**：D+0x36E/36F live |
| **L4-7** | **覆盖图 P+0x3188** | 唯一写者 snapshot `0x37DC50`：`PD_CTX+0xDF86→P+0x3188`（0x30B=779 B）；唯一读者 gate `0x388100` 中心格 | 覆盖图 → gate 中心格判定 | 41×19=779 B；idx：`w3=2·col0+w−41, w4=2·row0+h−19; col=20+ceil(w3/2), row=9+ceil(w4/2); idx=row·41+col`（带 ceil 修正）；**shape>1（live D58=4）走 `0x38824C` 几何支，不靠覆盖命中**；`0x388204` 命中→通过；全不命中→`S+9C=3` | ◆ 索引/分支；live P+3188=0x01010101（postgate） | 已钉；**H11（U15）**：别的 shape/B8 分支 live |
| **L4-8** | **S+10 hold / S+44 w19 / S4C / S+6C 等** | `S+10`：写 `0x3888F8`，清 `0x388914/0x387D0C`；`S+44`：写 `0x389860/0x389AC8`，读唯一 `0x383294`；`S+4C`：增 `0x383424/428`，清 `0x383764/0x383788/0x388070/0x38A1B8`；`S+6C`：置 `0x389E60`，清 `0x389874/0x389BB0` |  选中记录/行 flags → hold；行 S+89+F → S44 → w19；F2 命中 → S4C；**S+10=1B hold**（≠0→用旧 S+4、不刷 S12/S14、跳 ctx+580、s98 3→4/5→4）；**S+44 = 时间步预算 w19**（S44==0x7fffffff→w19=∞；否则 `w19=max(1, round(([sp+0x68]·S44/S+C8)/10)·(S+20==3?3:1))`，读点 `0x383294`）；`S+4C`=F2 连击；`S+6C`=本拍 CALL 已发（3 的第一分支要它为 1）  | live：S+10 未采（推断 0）；S44 REC=8400、preview=0x7fffffff、half=0x7fffffff；S4C≡0；S+6C 未采 | ◆ 写/读点 | 已钉；**H12（U2/U3/U13）**：S+10/S+6C/S+20 同拍、[sp+0x68] 来源 |
| **L4-9** | **state7 保持/恢复 · state8 出口** | state7 `0x384568–0x384588`/`0x384858`/`0x384990–0x384A0C`；state8 `0x38483C–0x384980` | B8、saved（ST+0x30）、entryD0（ST+0x34）、s78、D0、clamp(S74) → 0/回 saved/留 | **只有从 state∉{5,6} 进 5 才写 saved**；7：B8∈{1,4}→0；B8∉{1,4}∧saved==0→留7；saved≠0∧s78≥2→计数后按 saved 校验回；8：`B8∈{1,4} ∧ s78≤1 ∧ abs(D0−clamp(S74))≤T8 ∧ ST+0x1e++≥u16[D+0x1c]`→0；否则留 8；**state8 只出现在 s78=5 的 a1rt 窗** | ◆ | 已钉；**H11（U8/U16）**：saved/求值 live |
| **L4-10** | **今天「REC=B8=1 / 预览=B8=4」为什么** | 同 L4-5 | — | **行是相位（9EC/AFM）的果，不是 s16 的因**：REC 起 AF 重新起轮时 9EC==0 → CD=1 → 拷 row1（S8C=5）；预览的 B8=4 是照片态 AF 留下的冻结快照（ns3 预览 0–256 行 32/32 列全等、无新 0x388310）；**B8 不决定 s16 大小**，只决定「留不留住」与阈值 | ◆ 读数+静态 | 已钉；**H16/H11**：B8=4→1 值不值得试 |
| **L4-11** | **「有没有别的行/state 可同拍」** | 行穷举（S8C+retention+hold） | — | **B8=1** 可计数（今天 s16 大）；**B8=0** 可计数（S8C=2）但 half 窗 S4C≡0、min s16=−88、hold 恒 0、state active 拦 3→5；**B8=3**（S8C=0）唯一未测；B8∈{2,4,5,6} 不可计数 | ◇ | **H11（U6/U7）**：B8=3 的 AFM=3 入口；B8=0 的 half 复盘 |

### 2.6 L5 显示（pipe 表 → LDIV → 显示；H3 线，可简）

| # | 节点 | 函数 / file（+字段） | 输入 → 输出 | 当前值 / 已知 | 级 | 怎么关 |
|---|---|---|---|---|---|---|
| **L5-1** | **60p eSM46 的 8 条 pipe** | lead 19:19 读数；pipe 表条 `{type, img_in, +0x28 ctx, +0x52, +0x5A..66, +0x138, +0xE4..+0x123 siw}`；usecase 表 46×8 s16 索引 @0x2E0；dispatcher `0x9C5A10`/`0x9C5DB0`（`uc+0x2c0/+0x2c4` 门） | usecase → pipe idx → 各 stage | 观测 8 条 type=[2,1,1,3,3,4,4,5]（SEN, MEM(zombie), MEM, SRO, SRO, B2B, B2B, B2R）；**无 RSZ、无 IPU**；工作宽 6004（2 条带）；`+0x5A=8/15/16`、`+0x5C=13` 很可能是真实 entry 索引（**pipe 可能 >8 条**）；`siw` 每级重算（见 L5-2） | ◆ 读数 / ◇ 表；pipe 全集未读 | **H18**：读 `uc+0x2c0/+0x2c4` + 46×8 全表 + entry 8..16 |
| **L5-2** | **strip_info_w（siw）/ strip_info_r（sir）** | siw=`entry+0xE4`、sir=`entry+0xA4`（4 槽×16B；`+4 h_pix`、`+6 v_pix`、`+8 h_ofst`、`+0xA v_ofst`、`+0xC addr_ofs`）；ctx 同构 `+0xAC/+0xEC`；SRO copy `0xAA54E4–0xAA5520`；B2B copy `0x9E360C–0x9E362C` + 调整 `0x9E4248–0x9E436C`；B2R 从 SEN ctx 输出计划 `0x9F8F28–0x9F8F94`；MEM copy `0xA5F0DC–0xA5F104`，calc `0xA59800`（`0xA59C80` 起写 ctx+0xEC） | 上游 sir/siw → 本级 siw → 下一级 sir | SEN 6004×1384 → `sir0=3318×1384`（strip1 3178@2826, overlap245）；SRO/B2B `siw0=3318`；B2R `siw0=3264×1128`（来自 SEN ctx 输出计划：`h_pix=u16[ctx0+0x1394+0x28i]>>u16[ctx0+0x1398+0x28i]`）；MEM `siw0=3072×1128`（`3072=3318−246` 半 overlap；预测 `siw1=2932`，`3072+2932=6004`） | ◆ 写者/字段 / ◇ 3072=strip0 份额 | **H18**：读 pipe2 `siw[0..3]` 全 4 槽 + `+0x138`、ctx0 `+0x1334..+0x1424` |
| **L5-3** | **siw 的消费者** | 下一级 det（如 B2B `0x9E3D10–0x9E3D30`、B2R `0x9F8DC8–0x9F8DF0`、SRO `0xAA6854`）；IPU `0xA2F49C–0xA2F4AC`（本链无 IPU）；`get_info kind=5` `0xA60DC0`（58 caller 全在 CE）；日志 | siw → 下一级 / IPU / 日志 | **app 内没有任何地方把 siw 当最终显示宽**；显示面固定 960（D/slot）；PUB 走 SDM（6064）；显示侧取源窗在 app 外；363 处 pipe 表字面量全在 CE 区（0x9C5000–0xCFAA48） | ◆ | 已钉（「siw0=半幅」不是机制） |
| **L5-4** | **H3 左半的三个候选** | — | — | **M1**：LDIV `OHW[0]=3318`（3318/6004→531 px）；**M2**：MEM `siw0=3072`（→491 px）；**M2′**：两条带只显示 strip0（`siw[1]` 缺失/为 0）。旧「h1v3 应然 W=6084、strip=1、siw0≈960」不适用（本链无 RSZ/IPU） | ◇ 推断 / ○ 未证 | **H18**：`siw1≈2932`→M2 死，转「为什么 strip1 没显示」；`siw1=0`→M2′；或量像素边界（491→M2、522→3264、531→M1；两条都亮=960 满幅→M1/M2 都错） |
| **L5-5** | **对照与旁证** | 30p 的 pipe 表/ctx 从未读；T0[46]=7（SDM7 h2v2 满幅）的 pipe 从未读 | — | 30p（h1v1）与 T0=7 的 pipe/siw 都是 ○；不能拿 60p 的 3072/3264 当 30p 期望；T0=7 是最有价值的「满幅对照」 | ○ | **H18**：30p 同表 0 改读；T0[46]=7 一枪（代价：失 h1v3/1080/PD，仅诊断） |

### 2.7 旁路 / 备选路线（不是主链，但都「有关联」）

| 路线 | 现状 / 裁决 | 关键证据 | 下一步 |
|---|---|---|---|
| **S9 id24（单身份）** | **全量 No-Go**；唯一条件 Go = 1 boot 的 M1（0.5–1 人日）；P(M1 图像正常) 15–25%，端到端 5–10% | 消费侧已通不覆盖 S1–S11；13 败有 3 混淆项（旧 P3 body area=SDM23 3:2；单身份从未装配；A9b 在 SDM10 身份下）；4 表满、有现成空位；SDM24 body 16:9 值可搬不可 byte-copy | **H17**：M1 = `T0[42]=24` + `T0[46]=24` + body（361+T0+A0 安全 area）+ VdOut24/TG24/map-preset-ims26/CE case24/4 cap；判 lastSDM=24、CE A=0x02380177、无 fatal/花屏/1920×1080；失败即冻结 |
| **S9-lite** | 备选（1 boot，5 字）：给 id10 加 CE case（w20=0x177/w19=568/w21=25） | 只测 CE 常量对 s16 有无量级影响；不属 S9 重启 | 可选；H17 之后 |
| **T0[42]=10 / 7 / 14、clone18、route A、row eSM** | **已死**（≥9 次 fatal / 左半 / 1 s 报错）；家族不变量 = 「eSM42 的 resolved SDM ≠ stock SDM18」；fatal 置位点 ○ | 604/608/307/593/603… | 不投（H17 里 M1 是唯一未试的「单身份全注册」） |
| **DFD / 反差** | 未证可行；S6 下被 **F 门（F>8）** + **6F0 门（S6=2）** 双关；`DFD_enable 15BE35F7=0`（ns6 三态） | `0x374450`；`0x374BD0` 要 6F0==1；`0x38F144`（`ctx+5==3`）；stock 60p 原厂才是 DFD 观察条件 | **H19**：0 改读使能字节/DFD ring `0x15BECF2C`/`0x33F920` 计数；若醒→转 DFD 线（非 PDAF） |
| **afpd2 → SDM23（3:2 live）** | 只到静态；`rec_mode_ctrl 1 11 1`（仅 QEMU）→ eSM14→T0[14]→SDM23（h1v3 59.94）；**3:2 live usage，不是 16:9 录制解** | `0x209CA70` 优先表；eSM14 行；`psCurrentMode` | 只 QEMU 试；H17 不投 |
| **APS-C 60p（SDM13 h1v1，41×13）** | 正对照：可验「60p h=1 原生可收敛」；**不是 FULL 16:9** | SDM13 h1v1；S9 4113；旧「隐藏 60p 全是 APS-C/PIXEL」 | 可选；非交付 |
| **隐藏 60p / streaming** | 全是 APS-C/PIXEL→SDM13（h=1）；**全幅 60p 无原厂 h=1 行** | 旧排查 | 不投 |
| **30p clean（361+T0+A0）** | **可用方案 A**；唯一验证过正常 AF 的基线；S4C=5 44 拍 / s98=5 28 拍；nb7c 9.96% w27p | cg30；`30p_vs_60p` | 若用户要「能用」→ 切 30p |
| **W24=49–60（粗对焦）** | 阈值放到 49–60 → 覆盖 ns6 −49 / ns5 46,54 / ns8 −60；**假收敛**（死区 0.71%→1.7–2.1% 焦程）；全局（30p/静照同变） | T_min 逐窗：ns6 49、ns5 46/54、ns8 −60→60/85、ns4 112、ns7 964、ns1 1298、ns8 1315、ns3 1757 | 仅当「粗可用」可接受；先 49，单变量；需独立画面验证 |
| **F4→F8（0 字节）** | 若 `P_A8` 随 F：s16 ×0.5（46→23、49→24.5、54→27、60→30）；F>8.0 关 PDAF（W+5C26=800）；**P_A8 是否随 F 未证**（可能=最大光圈常量）；从無上机 | `s16∝1/P_A8`；F 门 800 | **H15**：F4→F5.6→F8 只读 `P_A8/P_68/K/s16` |
| **h1v3 新录制行 / 新 video class** | 大工程；S9 id24 = 唯一有数据供体的方向 | S9 SDM24 值逐字段同 361 几何 | H17 的 M1 是先锋 |
| **全幅 60p 真 PDAF 验收** | **NOT ACCEPTED**；S6 原路 No-Go | 0/5146；窗级 0.5–1% | 只做 0 改 E1/E2/E3 |

---

## 3. Top 10 还糊节点（按「挡不挡路」排序）

> 判「挡不挡路」：**#1–#4 是下一步非做不可 / 直接决定方向**；#5–#8 是便宜的替代杠杆；#9–#10 是另一条线 / 非 AF 主线但用户可见。每项 1 行：问题 / live 还是可静态 / 怎么关。完整并集见 §4（H 组编号）。

| # | 还糊节点（问题） | live / 静态 | 怎么关（读什么 / 判据 / 一枪） |
|---:|---|---|---|
| **1** | **H01 P vs R 同代 + `S30`(P) 与 T2/u1(R) 的关系（H1 vs H2）**：T2 有好格但 S30 大；F2 读 P block，pick 读 R。**这是「池没有」vs「选/代际错」的总闸。** | **live（0 改，必做 = E1）** | 同一次 CALL 原子抓 `P=[Punit0]` 的 `P+0xC0`/`P+0x192C`、`R+0x30B8`(T2)、`R+0x8114`(u1)、`R+0x61B8/C4/C8/CC`、`Punit0/8`、`S14/S80/S70/S30/S0/S78/S10`。`memcmp(P+0xC0,R+0x6290)==0 ∧ memcmp(P+0x192C,R+0x7AFC)==0` 判同代。判：P block 有≤20 未选→修选；P 无→pool/产数。 |
| **2** | **H02 录制帧 PD=0 的根因 + eSM46 份额**：REC eSM42 100%、w27p=0，是「无 job」还是「有 job 0 元素」？当前 request eSM46 份额多少？ | **live（0 改 = P0）** | 同 rec-only 8 s 窗读：`0x89F368` request eSM hist、`0x956820` payload eSM hist + caller LR、`0x956850` 计数；job 链入口计数 `0x37B240/0x849740/0x8BC0D0/0x714670/0x713580/0x714820/0x714A70` + `0x714AE4 w27p` + `0x89E8DC f_entry`。份额<1%→先造 supply；job>0 且 w27p=0→卡 0x714820 内部门；w27p>0→推翻 rec-only=0。之后才 D0′/D1。 |
| **3** | **H03/H04 pool 为什么没有 ≤20（G3×v6 联合 / valid 的 P̄ 场 / 4-phase）**：G3 砍 91.3% w27p、v6 再砍 97.6%；v6 语义未知；G3 后 v6 通过率 60p 2.42% vs 30p 74.86%（31×）；`w0/w3/P̄` 从未直接读。 | **live** | (a) joint hist `v6 × w16 细桶 × v4/v8 × w11/w14 × R/block`（对照 30p 同探针）；(b) 同拍读 A/B 缓存、`w0/w3`、4-phase 原始 plane0、hdr、x4；判 `P̄∈[449,1567]` 且 `s16` 反推自洽；(c) 同场景 SDM 单字段 A/B 测 CE raw（K12）。**先判是「P̄ 场偏」还是「G3/v6 筛掉零线」。** |
| **4** | **H15 F4→F8 是否唯一便宜的杠杆**：`P_A8` 是否随 F 变？F8 下 46/49/54/60 能否降到 ≤20？ | **live（0 字节 = E3，单变量）** | 保持 S6、同场景 F4→F5.6→F8：读 `P_A8/P_68/P_6A/K`、`S30/S34`、gate② 的 q；判 `s16∝1/P_A8`。若 F8 下 `S30` 真 ×0.5 且 `S4C≥1` → S6+F8 条件 Go；若 46→23 仍>20 → 池地板实锤；F>8.0（W+5C26=800）会关 PDAF。 |
| **5** | **H05 stage B 单相门 `w11==1 ∧ R≠0`**：sb 窗 39,073 格（16.1% invalid）是坏相位还是被冤杀？ | **live** | 0 改：在 `0x37A7AC`/`0x37ABA0` 按 block/R 读 w11 直方图 + 这些格的 u32/s16；单变量把 block1 的 `w11==1` 改走 R=0 同路 → 判 valid（上限 ×2.94）、u32/accept/main/code0；若全是坏相位→确认规则正当。 |
| **6** | **H13 list / mode 没同拍**：A1 到底有没有看到 29–32 桶？`w22=32` 是否把 good 桶并掉？`[sp+0x114]` / D+0x36e/36f 是多少？ | **live（0 改）** | `0x3808A4` 后读 `[SP+0x128+0x7a0/7a1]` 与各 entry 桶号/桶和；`0x382144` 前读 `[sp+0x114]`、`D+0x36e/36f`（D=`0x1_15C89050`）；判 ns5 是否真 list={B0,B59}、B35 是否被吞、D+36f=1→zone1 mode0 绕过 A1。 |
| **7** | **H16 保留行错位（c1：B8=4→1）**：唯一三闸全过的是 ns3 preview（B8=4, S8C=−1, S30=0 257 拍）；ns6_b 照片态 `S30=4` 但 `S34=−74`、`b0[430]=−20`（非原子） | **live → 条件单变量** | 0 改同拍验 `S30/S34/S14/S80/S0/B0−D0/w19` 判 `S30=4` 是否同代 s16；若真 → 评估 c1「B8=4→1」（动 `9EC/*CD` 或行）能否把好 s16 带进可计数行；否则不动行（半按 B8=0 已被 state 1..6+hold=0 堵）。 |
| **8** | **H11/H12 状态 / 资格 live 观测**：9EC/D38/D3C、A4=1 原由、S+10 hold、w19/闸③ 实值、D54、B8=3 可达性、state7 saved、CD=4 后果 | **live（0 改）** | 一次同拍最小集：`cam+0x9EC/D38/D3C/D40/0x6F0/AFM/*CD`、`S+10/44/4C/8C/98/78/A4/6C/6D/20/9C/88/89/94`、`ST+0x30/34/38/0x1c/0x1e`、`D+0x1c/36e/36f`、`D+0x45..4C/56/58`、`P+0x3188`、`W02[1]`、`cam+D54`。判「3→5 那拍 S6C=1/S10=0」。 |
| **9** | **H17 S9 路线：单身份 id24 从未装配（M1）**：13 败有 3 个混淆项；fatal 置位点未知；CE/ISP 对 h1v3 16:9 录制接受度 ○ | **live（1 boot = M1，0.5–1 人日）** | 只装 M1：`T0[42] 18→24` + `T0[46] 10→24` + id24 body（361+T0+A0 安全 area）+ VdOut24 + TG24 + map/preset/ims26 + CE case24 + 4 cap（复用 desc slot19/bigcfg）。读 `lastSDM=24`（0x4_0FA66970）、CE A 记录 `0x4_0FA66978` = `0x02380177`、无 fatal/花屏/1920×1080 → 才谈 M2；失败＝冻结。 |
| **10** | **H18 取景左半：M1(3318) / M2(3072) / M2′(strip1 缺失)** | **live（0 改）** | 读 pipe2（PA `0x417875ED8`）siw 块 `+0xE4..+0x123`（PA `0x417875FBC`，64 B 全 4 槽）+ `+0x138`（`0x417876010`）；读 `+0x28` ctx、`ctx0+0x1334..0x1424`（3264 源）；读 usecase `uc+0x2c0/+0x2c4` + 46×8 索引表（pipe 可能 >8 条：`+0x5A=8/15/16`、`+0x5C=13`）。判 `siw1≈2932`→M2 死、转 strip1 显示；`siw1=0`→M2′；或量像素边界（491/522/531 px）一刀判。 |

**紧随其后（不挡主路，但别忘）**：`H09` 30p s16/P̄ 直读（唯一正常数值参照；`S+30/S80/S14` 同拍）；`H19` DFD 醒没醒（0 改读，F>8 + 6F0=1 双关，`DFD_enable=0`）；`H06` 1138 行→76 stats 行→19 格映射；`H07` M2/W+0x5C03/block0 全 7FFF；`H08` w27/v12；`H10` CE raw；`H14` 桶内选择/arg6/BC live；`H16` W24=49–60 五连击 what-if 未模拟 / 参数 what-if 未上机。

---

## 4. 还糊并集（8 份报告去重）

> 源 ID：**K1–K12** = nodes-pd §4 的 12 项；**AP1–AP14** = accept-pick §5 的 14 项（按行序）；**U1–U18** = nodes-state §9；**E1–E3** = s6-review §5；**P0** = esm46 §6.1；**WT §10-n** = why-not-tune §10 的 ○ 1..10；**S9 §9-n** = s9-route §9；**H3 §5.1-n** = h3 §5.1。共 6 类源 → 20 组；**每组「怎么关」只写最短可执行的一枪**。已结的旧条目见 §5。

| 组 | 合并源 ID | 还糊什么（一句话） | live / 静态 | 怎么关（读点 / 判据） |
|---|---|---|---|---|
| **H01** | K1, AP6, E1, S6-H1/H2, S6-δ, WT§10-4 | **P 与 R 是否同代；S30 的 (P,S14,S80) 与 T2/u1/b1(R) 是否同一代；S30=4 是不是同代 s16；H1（新 fill 换表）vs H2（同表但 pick 没走 A1）** | live；0 改 | 同一次 CALL 原子抓：P block（`P+0xC0`/`P+0x192C`）、T2 `R+0x30B8`、u1 `R+0x8114`、T1 `R+8`、anchor/K/w0/s8、Punit0/8、S14/S80/S30/S34/S70/S0/S78/S10；`memcmp(P+0xC0,R+0x6290)==0 ∧ memcmp(P+0x192C,R+0x7AFC)==0` 判同代；不然只判「P ahead of R」。 |
| **H02** | ESM-P0, ESM§7-1..5, ESM§7-7, S6-4.6–6Hz | **eSM46 当前 request 份额；`0x956820` payload / `0x956850` 频率；REC `w27p=0` 是「无 job」还是「有 job 0 元素」；1 req=1 job=1 fill 只是 ◇** | live；0 改 | 同 rec-only 8 s 窗：`0x89F368` eSM hist + `0x956820` payload hist + caller LR；job 入口计数（0x37B240/0x849740/0x8BC0D0/0x714670/0x713580/0x714820/0x714A70）+ `0x714AE4 w27p` + `0x89E8DC f_entry`；判 `eSM46% ≥5% ∧ job>0 ∧ w27p=0` → 门内 0 元素；`份额~0 ∧ job=0` → supply 塌。 |
| **H03** | K2, K5, K10, WT§10-8 | **valid 子集的 `P̄/A/d0/hdr/w0/w3`（逐格）；4-phase 是不是同一格；A/d0 的 simple vs complex 支；P̄ 直接值（plane0）** | live | 同拍读 `A` 缓存（`0x1_15C85810+0x1244+2·idx`）、`B` 缓存（`+0x618+4·idx`）、`P+0xC0/+0x192C` s16、4-phase 原值（`DTO+0x14+2·(180·row+45·b+col+2)`）、hdr、x4、recval；判 `P̄=1024+s16·A·d0/142.56` 全落 [449,1567]、4 相 spread 小且 w3=4 为主。 |
| **H04** | K3, K4, WT-v6open | **v6 的物理含义 / 到门池 v6 通过率 2.42% vs 30p 74.86%（31×）；`w16` 细桶与 `w6×u32×w11×R` joint；hc vs eep 的 u32≤1 差（82.3% vs 61.7%）** | live | joint hist（新桩）：`v6 × w16 细桶 × v4/v8 × w11/w14 × R/block`；w16 细桶 =100/101–119/…/150/151–159/160–199/…；30p 同探针对照；判 v6 是 w16 的函数（否，r≈−0.02）还是独立硬件类。 |
| **H05** | K7 | **stage B 单相门 `w11==1 ∧ R≠0`：sb 窗 39,073 格（16.1% invalid）质量如何** | live | 0 改：`0x37A7AC`/`0x37ABA0` 按 block/R 读 w11 直方图；取这些格的 u32/s16；单变量把 block1 的 `w11==1` 改走 R=0 同路，判 valid×2.94、u32/accept/code0。 |
| **H06** | K6 | **1138 行 / 3 band → 76 个 PBLM stats 行 → 19 个 grid 行的硬件映射** | live | 读 PD_CTX W/H/ROI/覆盖图（779/779）、bit/4-phase 非零在行上的分带；对照 S9 41×13 / APS-C 1080p60（SDM13 h1v1）；判 rows 6/7、12/13 有无系统断层。 |
| **H07** | K8 | **M2 特殊支 / 第二表 `+0x155F` 会不会在 a1rt 型「block0 全 7FFF」轮生效；`W+0x5C03 bit0`、`DTO+0xA074/A07E`、`0x37AE10` 计数** | live | 读 `W+0x5C03`（`0x4_0F875C03`）、`DTO+0xA074/A07E`（45×76 字节图）、`block0+0x155F` 是否全 0、`0x37AE10` 计数；判 `W5C03 bit0=1 ∧ A074≠0 ∧ +155F 有 1` → M2 实证；全 0 → 没写。 |
| **H08** | K9 | **w27 / v12**：f1 需 v12≥1；v12=0 样本多；w27 只放过 f1（pb30 约 7.4% range） | live | 读 v12 直方图（`0x714AD8` 前）；w27 f1 1→0 单变量；判 nb7c/valid ↑ 多少（量小，低优先）。 |
| **H09** | K11, U17 | **30p 的 s16 / m / P̄ 从未直读；30p 的 S+10 / B4 / A4×s98 联合**（30p golden A4=1+main 61.6% 只能靠「已在 3/4/5」解释） | live | 30p 同拍读 `S+30`、`S+80`、`S+14`、block0/1 s16、`P_A8/P_68`、A/B、`S+A4/98/B4/10`；判 30p 主峰 s16 是否 O(10²) 且 F2 命中拍才 ≤20。 |
| **H10** | K12 | **CE raw stats 是否受 SDM 几何影响（8-wide / 3-band / area / +8A / tPdaf）**——「h1v3 天生 v6 差」的根因 | live | 同场景只改 SDM 单字段（+8A、area/d1d2、+7C 已试 no-improve；tPdaf 已被 +8C 关）→ 读 x4 / 元素 hist / g3p / v6e；判任何字段让 v6 通过率 2%→75% 即根因。 |
| **H11** | U1, U6, U7, U8, U9, U10, U11, U12, U14, U15, U16, U18, +G1 | **state/资格 live 大礼包**：9EC/D38/D3C；B8=3 可达/AFM=3 源；B8=0 的 hold/计数；state7 saved；连续性门；S+94；S+89 g 路；cam+D54/ctx+818/W02；A4=1 原由；0x388100 分支；state8 `u16[D+0x1c]`；CD=4 后果；G1 的 S+DB/S+28/D9/DA | live | 一次同拍最小集（见 Top10 #8）：`cam+9EC/D38/D3C/D40/6F0/AFM/*CD`、`S+10/44/4C/8C/98/78/A4/6C/6D/20/9C/88/89/94`、`ST+30/34/38/1c/1e`、`D+1c/36e/36f/45..4C/56/58`、`P+3188`、`W02[1]`、`cam+D54`、`P+88/8A/8C`；判「3→5 那拍 S6C=1/S10=0」等。 |
| **H12** | U2, U3, U13, AP4, AP5 | **`S+10` hold 精确充要式/live；`S+44`→w19 的 `[sp+0x68]` 来源与 8400 语义；`S+6C/S+20/S+9C/S+6D` live；`S+90/94`** | live | 直读 `S+10`（`0x1_15C893E8`，u8）+ `S+12/14 vs S+70`；`S+44`、`S+3C`、`[sp+0x68]`；`0x3832a0`/`0x383384` 前读 w19/w0；`S+6C/6D/20/9C`；判 S10=1 的拍应 s98=4 或 5→4。 |
| **H13** | AP1, AP2, AP3, AP8, AP9, AP10, AP13, AP14, U4, U5 | **list count/flag/rep 桶/桶和；`[sp+0x114]` mode / D+0x36e/36f；trim 的 arg2 冲突；`W02[1]` bit5/6/7；`0x37F5E0` 新候选 scan；`count≤1` 的 entry0 顺序；accept 280 溢出；`0x37EDD0` close-pair** | live | `0x3808A4` 后读 `[SP+0x128+0x7a0/7a1]`、各 entry `+8→+0x10` 桶号/`+0x18` 桶和；`0x382144` 前读 `[sp+0x114]`；`0x380868` 前读 x2/`[sp+0x28d0]` + `S+A8/AC`（**定 trim 冲突**）；读 `W+0x5C02/03`；`0x37EDD0` 返回；`0x3807e4` w19。 |
| **H14** | AP7, AP11, AP12 | **`0x380170` 桶内选 record 的 live 输入；arg6 默认记录语义（D+0x4E 的 u16 idx 被当 col/row）；S+BC、P_A8/P_68/P_6A、q 的 live** | live | 读 `x1=entry`→`[entry+8]` 桶链；center（`D+3c+4z`/`D+5c`）、`w23=u8[S−8]`；读 `D+0x4E`（=center idx）；读 `S+BC`、`P+0xA8/0x68/0x6A`（q 的 ◇ 反推）。 |
| **H15** | E3, WT§10-1 | **F4→F8：`P_A8` 是否随 F、F5.6/F8 实际 s16、F8 能否把 46/49/54/60 压到 ≤20；F 门 800=F8.0 的边界** | live（0 字节） | 保持 S6、同场景 F4→F5.6→F8，读 `P_A8/P_68/P_6A/K/s16`（并读 `S+9C` 确认 F 门过）；判 `s16∝1/P_A8`；F>8.0 关 PDAF。 |
| **H16** | E2, WT§10-2,3,5,7,9,10; S6§3.2 | **W24=49–60 五连击/state 未模拟、未上机；hdr/m/A·d0/S2 从未 live 试；支(i) 是否自然命中；accepted 池有 good 的直接证据 0 次；ns5 46/54 是单拍快照；ns6_b 是 eSM=10 照片行；E2 视频预览半按多轮；B8=4→1（c1）保留行未试** | live / 半静态 | 逐项预注册：E2 半按松→按 ×10–15 轮；W24=49 单变量（先只改 W+0x5C24，看 S4C、独立画面）；F4/F5.6/F8 sweep 同 H15；`[sp+0x98]` 支(i) 判；accepted-good 只在同代 E1 里一并采 u1。 |
| **H17** | S9§9-1..10, M1, S9§6 | **S9 路线：单身份 id24 未装配；fatal 置位点；CE/ISP 对 h1v3 16:9 录制接受；41×13 vs 41×19；bigcfg 25 槽；TG ext 0x378；ims26 vs ims25；w21 消费（25/26）；PAS intent（+0xC98 vs +0xE64）；S1M2E mode29 PD 未实测；13 败重新归因** | live（M1） | 1 boot M1（见 §2.7 与 Top10 #9）；判三态：没装好（回读 desc）/没生效（lastSDM≠24；CE A≠0x02380177）/生效但别处挂（fatal/花屏）/生效且图像 OK。失败→冻结 S9。 |
| **H18** | H3§5.1-1..4, §5.2 | **取景左半：pipe2 `siw[1]` 是否 2932；pipe 表是否 >8 条（+0x5A=8/15/16、+0x5C=13）；ctx0 `+0x1394/+0x1398` 的 3264 源；谁拼两条带/显示取源窗；30p 与 T0[46]=7 对照；像素边界** | live；0 改 | 读 pipe2 `+0xE4..+0x123` 全 4 槽 + `+0x138`、`+0x28` ctx、`+0x1334..+0x1424`；读 `uc+0x2c0/+0x2c4` + 46×8 全表 + entry 8..16；量 491/522/531 px。 |
| **H19** | S6§2.6, WT§6, 30p_s16_dfd | **DFD / 反差是否活**：F 门(F>8)+6F0 门(S6=2) 双关；`DFD_enable 15BE35F7=0`；`0x38F144`（ctx+5==3）；无 live 证据 | live；0 改 | 读 `0x15BE35F7`、DFD ring `0x15BECF2C`、`0x33F920` 计数；要使能需 F>8 且 6F0==1（撤 SDM18+0x8E 或 patch 0x374BD0）；先判「醒没醒」 |
| **H20** | 旧清单（非 8 新报告主表） | **低优先 / 旧 U 项**：G1 的 S+DB/S+28/D9/DA 未同拍；S+1C/W+5C04 live；`#1` call=420/commit=0 归因；lens 尾 `0x77CE40→0xABAAB0`、AFobj+0xc 写者、FE5；retry 3B（`0x1_15C88FD8+6·arg10+3·zone`）；`0x380E5C` dup / `0x381904` code5 细分；`S+58/S+54/S+50` | live | 只在主路 E1/E3 有结果后做；G1 的 S+DB/S+28 与 S+1C/W+5C04 可并入 H11 的同拍最小集 |

**源 ID → 组 对照（确认并集覆盖）**

```
K1→H01；K2→H03；K3→H04；K4→H04；K5→H03；K6→H06；K7→H05；K8→H07；K9→H08；K10→H03；K11→H09；K12→H10
AP1→H13；AP2→H13；AP3→H13；AP4→H12；AP5→H12；AP6→H01；AP7→H14；AP8→H13；AP9→H13；AP10→H13；AP11→H14；AP12→H14；AP13→H13；AP14→H13
U1→H11；U2→H12；U3→H12；U4→H13；U5→H13；U6→H11；U7→H11；U8→H11；U9→H11；U10→H11；U11→H11；U12→H11；U13→H12；U14→H11；U15→H11；U16→H11；U17→H09；U18→H11
E1→H01；E2→H16；E3→H15；P0→H02；WT§10-1→H15；§10-2→H16；§10-3→H16；§10-4→H01；§10-5→H16；§10-6→H14；§10-7→H16；§10-8→H03；§10-9→H16；§10-10→H16
S9§9-1..10→H17；H3§5.1-1..4→H18；DFD→H19；旧低优先→H20
```

---

## 5. 已排除 / 已证伪（不要重投，防重复）

> 只列「会再被想到」的；全部有读数或逐指令依据（详见 8 份新报告）。

**A. 判据/公式类（改=假收敛）**
- 改 F2 阈值 `W24 20→49/54/60/85/112/964/1298/1315/1757`：数字上能「停」，但死区从 0.71%→1.7–62.5% 焦程；**W24 一改三处随动**（闸①、闸② `2·BC·W24/10`、T6）；全局（30p/静照同变）。仅「粗可用」才考虑，且需独立画面。
- 改 `4q/BC`、`K`、`W34`、`w28 32→64`、`hdr/S1` 零点、`m 3→1`、`A·d0`、`S2`、`0x37AB44 ×10→#1`（实测 s16scale2：main 6%、S30 72–164、S4C≡0、state8=299、候选全换）、桶中心 30→31：全部已试/判死。
- `req+0x30` 不是 R，是计数阈值；`S+44` 不是 B8=5 专属（B8≠6 都走 w19 计算）；`S+30=s16` 只在 `S0=1`；`s98 3→5` 只有 `0x38930C` 一条（默认支保持）；`s98=5` 不会自动 state5/mean。
- `mid` 的 `T≠anchor` 时不要按 bucket30 找 s16（用 `b*=31+floor((T−anchor)/w0)`）；`T=anchor` 是 ns5 两代实测（δ=0）。
- 「w18 是 `S+0x80`」「w0=78」（旧 85mm 值）等旧数不要沿用 20-60 24mm 窗：**w0=33、K=144179、s8=65075262、q=22**。

**B. 产数 / 门类**
- `G3=100`（g3thr100）：valid 31,842 但 u32≤1 仅 612（1.92%）、main 757 全 code1、s98=5 752/757、**无对焦动作** → 弱固定点；G3 全局。
- `v6gate_skip`（`0x714B78` NOP）：main 1093/1151 全 code1、S74=48016>AC；nb7c 只 5.09% v6e（应≈100%）→ U1 未决，不投。**且最新 S6 的 x4[0x0C]=4，v6 门已开。**
- `u32≤1→2`（`0x38070C cmp #1→#2`）：只能 code1（tier2 1 分×15<30）；u32relax 轮全 preview 无 verdict；不投。
- `w11 捷径 x4[0x25]=1`、`range 放宽`：破坏 valid 语义，不投。
- `T0[42]=10/7/14`、`clone18 整块`、`route A`、`row eSM=46`、`eSM63 别名`：≥9 次 fatal/左半/1 s 报错；fatal 置位点 ○ 但触发面钉死（eSM42 的 resolved SDM ≠ stock SDM18）。
- `SDM18+0x8E=1` 只是 state18/6F0 开关，**不产 PD**；改回 0 = 纯回归。
- C2（`0x956820` 源→movieCtx）：反向（录制 movieCtx eSM=42 → 46 份额→0）；587 判「12%→42%」是测量假象。
- D 槽（写 `cam+0x17E4=46`）不喂产数（只消费）；eSM 混合无配额/优先级；`0x956820` 是 snapshot 刷新（不是限流）。
- `pblm_pas` 门（`0x7F1B60`）：SDM18 f0c/f28=0 过不了；改它=改 resolved SDM 的 fatal 家族。
- DFD@F1.8：F 门 + 6F0=2 双关；stock 60p 也非 F1.8 DFD；无 live 依据。
- 隐藏 60p / streaming / afpd2→SDM23：无全幅 h1 录制行；afpd2 是 3:2 live usage。

**C. 池 / pick / 行类**
- 改 pick（A1 `0x37F524`、A2、mode、center、w22）：「池里没有 ≤20」是前提；ns5 oracle 最好 69 也 3.45×W24；w22=32 只是把 3.45× 变 7.8×；A1 已试 a1/a1rt accept=0、ns1 s16=1298；`A1` 与旧 `a1_decouple` C 三元组同名不同物。
- 改 `w22` 单变量（非单变量：要同时动 0x37fb30–38 与 0x37edd0）；改 30 中心；mode0/1/3 → 更差（59/0/59）。
- 「accepted 池无 good 是常态」：T2 valid 好窗 4/6（67%）；accepted 口径 0 次直接证据（只有 175508 采 u1）→ 不能这样说。
- 「T2 有好格 ⇒ 会收敛」：P≠R 可差代；F2 读 P block（`S30`），不是 T2。
- 「等 D0=9654」：D0 不是 setpoint；小 s16 出现在 8936/9369/9589/10554/13607/42081 都有；D0 固定→场冻结。
- 「30p s16≈6 / 70× 更好」：30p s16 从未直读（○）。
- 「v6open s16≈17」：是 T≈D0 的假象（真 s16≈+94..+112）；从「有 ≤20」名单删。
- 「anchor−T=661 / A·d0=180 / P̄≈2663」：已废（δ=0；A·d0=40.9±1.5）。
- 「A4=1 是坏值/被白名单排除」：A4=1 只把 qualify 结果退成 B4；60p 的 A4=1 全在 s98 0/2；30p 的 A4=1 全在 3/4/5（qualify 没跑）。
- 「S78=0 = 无 main」：s78 的 0/1 都算 main；ns8 2195 main 拍全 s78=0/1。
- 「4.6–6 Hz 持续更新」「REC 期间 7.6–10% h1v3 帧」：旧 U7 事件/混窗口径；S6 的 REC eSM42 100%、w27p=0、s16 只变 1 次。
- 「半按 B8=0 是万能好行」：half 窗 S4C≡0、min s16=−88、hold=0、state active 拦 3→5。
- 「F2 闸③ = abs(S34)≥abs(S3C)」：错；是 `w19≥abs(S3C)`（w19 由 S+44 算；旧式已作废）。
- 「`req+0x30` 是 R」「`S+44` 只 B8=5 用」「`S+30` 主式是 10·res/BC（main）」「trim 带=(A8,AC)」「flag=0=被 trim」「out+0x85=zone」「mode3=桶和最小」「0x37F420 并列取先」：全部已勘误。
- 「#1 call=420/commit=0 = 没发命令」：call≠commit；rt/rt2 已证 G1 限位锁+re-arm；#1 归因仍 ○。
- 「G3/v6/×10 能停 = 修好」：全是「能停但没合焦」的弱固定点。

---

## 6. 边界 / 口径声明

1. **本文件是合成（不新证据）**：所有 ◆/◇/○ 沿用 8 份新报告 + 旧报告；本轮未上机、未跑 QEMU、未改其它文件。新读/新纠正以 8 份 20261218 晚报告为准（尤其：F2 闸③、req+0x30、w22=32、trim 冲突、A·d0=40.9、hdr 随态、v6 门已开 x4=4、S80 不固定、P≠R 可差代）。
2. **冲突未决（保留）**：`0x37FAB0` trim 的 arg2——accept-pick §2.2a 的栈链指 `&S+A8`（(A8,AC) 带），旧 FLAG 报告说 center struct（空转）。两个报告都标 ◇；**两者结论都到 B59**（ns5），但「trim 是否真裁 B0」未定 → H13（读 x2/`[sp+0x28d0]` + S+A8/AC）即可定。本文不替任何一方下结论。
3. **当前值多取自 ns6（19:02–19:05 三态，单次串口读非原子）**：`S30=4 / S34=−74 / S14=430→b0=−20` 三数不自洽，已按 why-not-tune 标「非原子、不能当 F2 过」。**同代/同拍只能用 E1 原子采**。
4. **「六窗 5146」口径**：`pdmulti_60p_{ns3,ns4,ns6,ns7,ns8,half}.txt` 重算，`s78∈{0,1} ∧ S0=1 ∧ B8∈{0,1}`；ns3/ns4 preview 的 257/240 行 B8=4，仅作对照。**拍级 95% 上界 3/5146≈0.058%；窗级 0/6**。结构重组概率（◇，非独立精确）：**0.5–1%/窗**（0.2–1%），一天 6–8 窗约 2–6% → 等/抽签 No-Go。
5. **未做 / 未读**：未连相机；未跑 stage/apply/QEMU；未写 NAND/EEPROM/DRAM；未新做探针。文中所有「怎么关」都是建议，不是已执行。
6. **只写本文件**：`work/round11/ALL_NODE_MAP_20261218.md`；未改其它任何文件。

*（完）*



