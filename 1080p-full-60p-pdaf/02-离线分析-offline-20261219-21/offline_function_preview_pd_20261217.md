# round11 · 离线专题：preview-PD 管线逐函数卡片（eSM46→T0[46]→SDM10→f_entry/PBLM→门→stage B→s16/u32→候选）

> 2026-12-17｜子代理 `func-preview-pd`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM；只新建本文件。
> 只读输入：`work/round11/` 下 `offline_{gate0_recording, v6_quality, g3_threshold, g3_150_limit, pd_quality, esm_rows, synthesis, s16_magnitude, block1_source, element_supply, request_mix}_20261217.md`、`invalid_s16_deep.md`、`grid_4119_4113.md`、`gate_loss_semantics.md`、`af_flow_full.md`、`b2_reassess.md`、`v6gate_skip_plan.md`、`v6gate_result_analyze.md`、`pblm_gate_static.md`、`gate_block_deep.md`、`payload_producer.md`、`wraw_source.md`、`chain_master_20261216.md`；`work/s9port/probe/v95cg/NOTES.md`、`build_v95cg.py`；`work/s9port/probe/v95nx/build_v95nx.py`；`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`；本轮用 capstone 5.0.7 重新逐指令复核了 0x37B240 / 0x37AF10 / 0x379AE0 / 0x713580 / 0x714670 / 0x714820 / 0x37B5xx–0x37B5E8 门段 / 0x8A1140–0x8A1194 / 0x8BC0D0 / 0x8BC390 / 0x8BC310 / 0x901130 / 0x9008F0）与 `work/round11/{cg60e_console_h0/h1.json, cg60e_rec_only_h1.json, cg_read_h1.json, cg30_console_h1.json, g3thr100_read_60p_rec.json, nx_read_60p_rec.json, eep_v6_nx_read_60p_rec.json, v6gate_skip_read_60p_rec.json, nx_read_60p_highcontrast.json}`。
> 地址口径：未注明者 = `work/compress_pr_app.bin` 的 **file 偏移**；`VA = file + 0x1_1CA36000`；`PA = VA + 0x3_00000000`（`0x4_…`）。`S=0x1_15C893D8`，`PD_CTX[slot]=0x1_15C22500+slot*0xE2B8`，`slot6=0x1_15C77550`，`job0x260=0x1_16CC3DD0`，`DTO=0x1_17180180+idx*0xE2B0`，`W=0x1_0F870000`（EEP 阈值在 `W+0x5Cxx`）。
> 证据级：**◆** 本轮逐指令/逐字节/JSON 直读/纯算术｜**◇** 强推断（控制流+读数自洽，未单点）｜**○** 待证 / 读数缺。

---

## 0. 一页纸（先看这 24 条）

### A. 链与频率

1. **◆ 链（本轮逐指令复核，含 xref）**：
   `0x4EC4B0(事件分发) → 0x93C350 → 0x4A6D90(id=2) → 0x939F40 → 0x93A0E0: bl 0x37B240`（视频 AF 事件；静照 `0x8A0900 → 0x8A0B80: bl 0x38A4E0 → 0x38A5BC: bl 0x37B240`）
   → `0x37B240` 组 0xDC desc → `0x37B59C: bl 0x849740` → `0x8499A0: bl 0x8BC390` → **回调入队**（`0x8BC390` 把 `0x8BC0D0` 作函数指针，literal `0x8BC3B0`）→ `0x8BC0D0(job)` → `0x8BC288: bl 0x8A1160` → `0x8A1194: b 0x714670`（DTQ 0x9B/0xDE/0x10F）→ `0x715CC0/0x715D40/0x715DC0`（3 个 iefw_pblm 任务）→ `0x715D28/0x715DA8/0x715E28: bl 0x713580` → `0x714444: bl 0x714820`（**唯一**）→ 回调 `0x8A0F10` → `0x8CAC00` → `0x849700` thunk → `0x37AF10` → `0x37B02C: bl 0x379AE0`（**唯一**）→ stage B/C → `0x37DC50` 快照 → `0x37DCD0` commit → `0x37C400` fill → `0x380560` scan → 候选。
2. **◆ 触发是事件驱动、不是定时器**：`0x939F40` 唯一 caller `0x4A6EA0`（在 5 槽事件调度器 `0x4A6D90` 的 id=2 槽）；`0x4A6D90` ← `0x93CBEC`（`0x93C350`）← `0x4EC6FC/0x4ECCDC`（`0x4EC4B0` 事件分发器；handler 表 file `0x76BBD8` 间接调用）；`0x376940` 内无定时器。`0x939F40` 有 3 个早退（`0x939F68` `cam+0xCF0==0`；`0x939F74` `0x952BC0()!=0`→0x93A2CC；`0x939F80` `0x7B0C40()!=0`→0x93A1BC）；没早退才走到 `0x93A0E0`。
3. **◆ 频率是「每 AF 事件一次 → 每 job 6688 元素」**：`0x37B240` 的 BL 只有 2 个（`0x93A0E0`、`0x38A5BC`），没有别的静态入口。cg60e preview 85.35 s：`w27p 17,162,477`；`17,162,477/6688 = 2566` 个 job 当量；若 state0 的 range 门通过率≈50%（`7<v8<25` 比 `9<v8<23` 宽，实测 60p 混合约 38.5%），则 ≈**5120 job / 85.35 s ≈ 60 job/s ≈ 1 job/预览帧**（◇，可由 job 计数直验）。录制窗（eSM42→SDM18，f0c=f28=0 过不了 `pblm_pas`/layerA）**w27p=0**（两次 8 s rec-only 直接读数 ◆）。
4. **◆ 0x37B240 的 BL 只有一个非 AF 事件来源**：`0x849740` 的 BL caller 除 `0x37B59C`（在 0x37B240 内）外还有 **`0x842D54`**（在 `0x842920` 内，caller `0x84371C`/`0x846254`）。这条第二请求源不在旧 AF 账里，**身份 ○**（§2.1-A4）。`0x8BC0D0` **无任何 BL/B xref**：它是 `0x8BC390` 交给队列的**回调**（`0x8BC390` 的 caller 唯一 = `0x849740@0x8499A0`）。

### B. 门与「17M→39」

5. **◆ 门执行序（不是地址序）**：`w11 捷径` → **range**（`7<v8<25`，state0；state1..6 为 9<v23）→ **w27**（`v12 >= w27`）→ **G3**（`w16 > T`）→ **vA<vE** → **vC<v10** → 分叉：`pathB_en ∧ ((v8−14)&0xffff)>4` → **t**（`v10>t ∨ vE>t` → pathB→plane2=1/plane0=0x7FFF；否则 v6）／delta 不过 → v6 → **v6 终门**（`v6 < x4[0x0C]`）→ **nb7c**（plane0=v4，唯一 VALID 出口）。路径实测 `patb` 在 0x714C28（地址在 v6 之后）但**逻辑上在 v6 之前分走**。
6. **◆ 4 个 stock-150 60p 窗**（v95nx，u240 修正口径）：`g3p/w27p = 14.72 / 7.34 / 4.53 / 10.41%`；`g3fail = 85.28 / 92.66 / 95.47 / 89.59%`；`v6fail/g3p = 95.17 / 94.13 / 88.24 / 91.62%`；`nb7c/g3p = 0.08 / 1.63 / 5.35 / 4.92%`；`patb/g3p = 0.44 / 0.04 / 0.04 / 0.27%`。
7. **◆ 30p golden（cg30，stock 150）**：`w27p 4,090,622 → g3p 318,719（7.79%，g3fail 92.21%）→ vap 312,723 → vcp 305,238 → v6e 304,737 → nb7c 228,123（nb7c/g3p=71.57%）`；`v6fail 76,614（v6 通过率 74.86%）`；`patb 501（0.16%）`。**所以「30p 92.2% fail」与 60p stock-150 的 85–95% fail 是同一量级，G3 不是 30p-vs-60p 的分水岭**；差在 **G3 之后**（nb7c/g3p 71.6% vs 0.08–5.35%；v6 通过率 74.86% vs 0.086–5.71%；60p 的 patb 相对大得多/视窗）。
8. **◆ cg60e preview 85 s 的完整门账**：`w27p 17,162,477 → g3p 39 → vap 39 → vcp 37 → v6e 26 → patb 11 → nb7c 26`（v6 门开：x4[0x0C]=4 ⇒ v6fail=0；闭环 39=0+2+11+26 ✓）。**99.99977% 的损失在 G3 一道门**（17,162,438/17,162,477）；vA 0 失、vC 2 失、delta/t 11 去 pathB、v6 0 失。
9. **◆★ 本轮发现的硬缺口：39/17,162,477 = 2.27e-6，与既有 60p w16 直方图不相容**。唯一可用的 60p w16 五桶（g3thr100，G3=100 窗，275,300 个 w27p）是 `[<100:0, 100–149:245,385(89.13%), 150–199:15,674, 200–299:9,147, ≥300:5,094]` ⇒ `w16>150` 占 **10.87%**，g3thr 的 `w16==100` 仅 227 个 ⇒ 若 cg60e preview 的 w16 分布与它同形，T=150 的 g3p 应有 **~1.87M**，实测 **39**（差 ~4.8 万倍）；而且 4 个 stock-150 60p 窗的 g3p/w27p 是 4.5–14.7%。**结论：不能用「G3=150 + 既有 w16 分布」解释 17M→39**。两种待判解释：**(a) preview(state0/无半按) 的 w16 分布本身就塌缩在 ≤150**（长时静置预览，PD/对比度信号弱 → v0≈v2 → w16≈100；4 个 v95nx 窗的 w27p 可能来自 active AF 段）；**(b) 该窗 x4 的 G3 阈值/乘数不是 150/100**（该轮没采 x4 快照；`x4[0x10]/[0x18]` / `x4[0x14]` 未直读）。判据见 §7.3。**这是「为什么 17M 只过 39」当前唯一未闭环的一环，必须先补 w16 五桶/x4 快照**。
10. **◆ w27 门本身几乎无损失**：`w27 = (recval≠0) ? EEP[0x5C4E/0x5C54]=1 : 0`；f0 本轮 `recval0=0` ⇒ w27=0 恒过；f1 w27=1 只拒 `v12==0`。**range 门 `7<v8<25` 才是 w27p 前的真门**（v95cg 没有 range 前计数，w27p 是「range+w27 之后」；旧 v95pb 60p range 过 38.55%）。所以 17M 是「约 34M 元素 × ~50% range」的结果（与 60 job/s×85.35 s×6688×0.50=17.05M 精确吻合，◇）。
11. **◆ v6 门是什么**：`v6` = PBLM WDATA 20 B 记录 `u32@4[7:6]`（elem u16[3]，`x1+6`），2-bit；全元素 `v6==0/1/2/3 = 49.63/21.60/28.76/0%`（7.43M 元素，5 窗稳定）；`v6=3` 从未出现。门：`x4[0x0C] = EEP 0x5C4F/0x5C55 = 1`，`cmp w9,w7; b.ls` ⇒ **只有 v6==0 过**；v6 门开（x4[0x0C]=4）则 0..3 全过。**60p 与 30p 的差主要在这里**：全元素 v6==0 都 ≈50%，但「过了 G3 的池」里 v6==0 的份额 60p stock 只有 0.086–5.71%，30p 是 74.86% ⇒ 高 w16 池与 v6==0 强负相关（◇，缺 w16×v6 2D）。
12. **◆ G3 阈值来源**：`w16 = (v0*100)//v2`（`v0=u16[x1]`，`v2=u16[x1+2]`，`w26=x4[0x14]=EEP 0x5C51/0x5C57=100`，`v2==0→0xFFFF`；`0x714A78–0x714A98`）。`T` 来自 EEP `0x5C50`(f0)/`0x5C56`(f1)=150，经 `0x37B460/0x37B4F4 ldrb` → `x4[0x10]/[0x18]`；**通过严格 `w16 > T`**（`0x714B04`/`0x714BAC` 的 `cmp; b.hs`）。`g3thr_100` 把这两条 `ldrb` 换成 `mov #100`（8 B）。`v4` 窗（`x4[0x1C]/[0x20]`=EEP `0x5CCE/D0` f0 1056/1056、`0x5CD4/D6` f1 985/1075）**只选走 `x4[0x18]` 还是 `x4[0x10]` 支**，两支同 150 ⇒ 等价。
13. **◆ 30p/60p 的阈值/几何逐项相同**（x4：7/25、150、100、150、1056/1056、1、0、0；W_raw 45/43、H_raw 76、每 job 6688）；v8 分布同形。**差异只在元素值/联合分布**（w16×v6；patb；sd 的 `w16→v6` 相关性）——最可能的源头是 **h1v3 读出（SDM10 8-wide/3-stripe，Vwin 1138）vs h1v1（SDM1 7-wide，Vwin 4070）** 对 PBLM 输入的影响（◇，非单变量）。**不要在报告里写「几何/阈值导致 30p 更好」**——静态上不是。

### C. stage B / 质量统计

14. **◆ stage B 判据（0x37A7AC–0x37A804）**：`w11`=4 phase 中 `plane0≠0x7FFF` 的个数；`w14`=其中 `plane1>0xC7(199)` 的个数；`w3`=4×4 邻差组一致计数最大值；`R=u8[sp+0x12a+arg10]`。
    `invalid ⇔ (w14==0 ∧ R>2) ∨ (w11==0) ∨ (w11==1 ∧ R≠0) ∨ (w3==0)`。
    invalid → `0x37A7EC strh 0x7FFF`（s16）+ `0x37A804 str u32=3`；valid → `0x37AB80 s16` + `0x37AB6C` 起 u32 三档。
15. **◆ valid 的 u32 三档（同一量 w6）**：`w6>0xC7(199)→0`（最好，LUT 4）；`0x9F<w6≤0xC7→1`（LUT 2）；`w6≤0x9F(159)→2`（LUT 1）；invalid→3（LUT 0）。**159/199 是硬编码立即数（`0x37AB6C cmp w6,#0xc7`、`0x37ABB0 cmp w6,#0x9f`），不是 EEP/表**；它们与 G3=150 的关系只有「150<w16≤159 的残带仍落 tier2」。0x37AF6C 表格值本身只有 `0x37EEF0` LUT `{4,2,1,0}` 与 `0x380560` 的 `u32≤1` 中心门（`0x38070C cmp w0,#1`）在消费。
16. **◆ w6 = 选相后的 plane1**：两条选相支：(i) `0x37A9E4–0x37AA3C`「最接近参考 `[sp+0x140+4·arg10]` 的 plane0」支（跳过 `plane0==0x7FFF` 的 phase；`w6`=该 phase 的 plane1，`w0`=该 plane0）；(ii) `0x37A700–0x37A7A0` 4×4 邻差组掩码 → `0x37AC3C–0x37AC84` 支（mask 位非 0 的 phase 中 `w6=max(plane1)`、`w0=Σ plane0`）。哪一支在 60p/cg60e 占多少未计（○）。`w6` 与 G3 的 `w16` 同一量纲（都是 plane1），但 **w6 不是 w16**（可能是别的 phase 的 plane1）。
17. **◆ 质量统计的取舍**：`w16` 是**每 phase 的比值**（G3 判的是 plane1=w16），`w6` 是**选相后的那个 phase 的 plane1**（u32 分档）；`s16` 又只用 `w0`（所选 plane0）而不直接进 `w6`（`s16` 公式见 §5.2，`0x37AAE4–0x37AB80`）。**valid 多 ≠ 候选多**：sb 60p 窗 valid 20,179 里 u32=2 占 99.70%（u32≤1 仅 61）；g3thr 窗 valid 31,842 里 u32=2 占 98.08%（612）；stock-150 的 valid 只有 10–733 条但 u32≤1 占 40–82%。**G3=100 是「数量多、质量 tier2」；150 是「质量好、数量塌」**。
18. **◆ cg60e preview 的 stage B 数没采**（v95cg 无 sb/u32 站）：只知道 nb7c=26（`plane0=v4` 写点）；26 个元素落到 stage B 后 valid/u32 是多少 **○**。旧 gate0 报告里的「26÷2=13 格 → accept=13/Y1」是 ◇（且来自 22:33→22:36 之后的另一次 fill，时点 ○）。
19. **◆ block 布局**（block0=PD_CTX[slot]+0xAEAC，block1=+0xC718，stride 0x186C；快照 P+0xB0=block0、P+0x191C=block1；`0x30D8=2×0x186C`）：`+0x00 u32 recval`；`+0x00..0x0F` 头（`+0x05 col0`、`+0x06 row0`、`+0x07 W`、`+0x08 H`）；`+0x10 s16[779]`（i16，0x616 B，invalid=0x7FFF）；`+0x628 u32[779]`（0xC2C B，3=invalid）；`+0x1254 u8[779]` 4-bit phase-valid 位表（0x30B B；bit b=phase b 非零）；`0x155F..0x186C` 余 0x30D B「第二表」未识别（○）。`4phase0=PD_CTX+0x358C`、`4phase1=+0x85C4`（行步 180×u16，phase 步 45，+2 列偏置）；`cover=+0xDF86`(0x30B)；`A8源=+0xDF84`。
20. **◆ s16=0x7FFF 的下游**：`0x37CA04 ldrsh w17,[x3,#0xc0]…cmp #0x7fff; b.ne` → 哨兵格 base（candidate+4）= **0xFF800000**，`0x37DF60` 直接返回 0xFF800000（不是 T，不是 AC）→ `0x388A04` 不更新 S+74；**S+74 保持入口哨兵 0xFF800000**。valid 且 s16=0 → base=T≈锚点（不动）；valid 且 s16≠0 → base=T+((K·s16+0x8000)>>16) 才驱动。

### D. 下一枪（最便宜的 5 个只读增量）

21. **只读①**：同窗 60p **纯 preview（state0、不半按）** 跑一次 **v95nx**（有 w16 五桶 + v6 四桶）或给 v95cg 加 w16 五桶 → 直接回答「preview 的 w16>150 是 ~10% 还是 ~0.0002%」。
22. **只读②**：读 **x4 快照** `PA 0x4_16CC3FB0`（job0x260+0x1E0，0x50 B，两 face；即 `0x7148B8 add x4,x19,#0x1e0` 的基址）→ 验 `[0]=7,[4]=25,[8]=w27,[0xC]=v6thr,[0x10]=150,[0x14]=100,[0x18]=150,[0x1C]=1056,[0x20]=1056,[0x24]=1,[0x25]=0,[0x26]=0`。
23. **只读③**：加 **job 级入口计数**（0x37B240 / 0x849740 / 0x8BC0D0 / 0x714670 / 0x713580 / 0x714820 / 0x714A70 ELEM；都在 v95cg 的洞外/需新包）→ 区分「无 job」vs「有 job 0 元素」；同时用 `w27p/6688` 与 job 数对账（验证 1 job/帧、range 通过率）。
24. **只读④**：加 **range/w27 前计数**（0x714AA8 入口、0x714AE0 w27-fail、0x714B64 delta-pass 入口、0x714BE0 t 入口、0x714C20 b.ls→v6、0x714C24 pathB）→ 把 17M 的「range 通过、w27 通过、delta/t 分流」补齐；加 **0x714B6C→0x714BB8 v6fail** 直计（现 v6fail 是差额）。
25. **只读⑤**：读 `PD_CTX[6]` 的 flag0/flag1（`0x1_15C82338/40`）、s16[779]（`0x1_15C8240C`，1558 B）、u32[779]（`0x1_15C82A24`，3116 B）、S+A4、S+78/98/state → 看 26 个 nb7c 是否真的落了 s16-valid、u32 什么档；再加一次 **30p + w16/v6 直方图**（补 30p 从未测的 w16/v6 分布）。

---

## 1. 管线数据流图（◆ 静态；file 地址）

```
[事件分发 0x4EC4B0] ← 0x76BBD8 表
  └─ 0x93C350 → 0x4A6D90 (5 槽调度器, id=2 槽) → 0x939F40 (AF 帧任务)
        └─ 0x93A0E0: bl 0x37B240                ← 每次 AF 事件（非定时器；有 3 早退）
[静照] 0x8A0900 → 0x8A0B80: bl 0x38A4E0 → 0x38A5B8 bl 0x379800, 0x38A5BC bl 0x37B240
                                          │
                                          ▼
0x37B240  x4 构造器 / 0xDC desc 发布器（无参；读全局 ring idx）
   ├─ ring: 0x15C21EF8 + idx*0xDC（idx = [0x15C8706D] u8）
   ├─ desc8: 0x836AE0(idx) → 0x1_16E5B2A8 + (idx&7)*0x2C0  → +0x16C flag0 / +0x170 recval0 / +0x174 flag1 / +0x178 recval1
   ├─ EEP W(0x1_0F870000)+0x5C4C..0x5C5E → x4 f0 @sp+0xA4 / f1 @sp+0xCC（各 0x28 B）
   ├─ 0x37B59C: bl 0x849740(desc=sp+0x50)   ── 第二条 caller: 0x842D54 在 0x842920 内（○）
   ▼
0x849740  提交器（多重早退门）
   ├─ W+0x18808 & 0xf == 1 → ret；[0x956890] / 0x8BC370 忙检；desc.id/状态检
   ├─ 0x8BC310 分配 job(0x268) → 0x8BC310 job+0x1b8=[0x10FA648D0]
   ├─ memcpy(job+0x1c0, desc+0x14, 0xa8)  !!! x4 就在这里（job+0x1c0+0x40 = job+0x200 → job0x260+0x1e0）
   ├─ 0x8A1010() → idx(0..4); 外层表 0x16E658D8+idx*16 = {desc, 0x37AF10}
   ├─ job+0x194=idx; job+0x198=外层表项; job+0x1a0=0x849700; job+0x1b0=0x1D27F720
   └─ 0x8499A0: bl 0x8BC390(job)
   ▼
0x8BC390  mov x2,x0; x1 = literal 0x8BC3B0 = 0x1_1D2F20D0 (=0x8BC0D0); x0=[0x8BC3B8] → b 0x901130 → 0x9008F0(入队)
   ⇒ 队列回调（间接） 0x8BC0D0(job)   【无静态 BL/B xref】
   ▼
0x8BC0D0(job)
   ├─ job+0x194 = idx ∈ 0..4（>4 ret）→ DTO=0x17180180+idx*0xE2B0；slot_rec=0x16EA6710+idx*0x50
   ├─ memset(DTO,0,0xE2B0) 0x8BC158–78；memset(slot_rec,0,0x50)
   ├─ 组 job0x260 @sp+0x50：job+0x10..→+0x8..., job+0x90..→+0x88.., job+0x118..→+0x110..,
   │                        job+0x138..→+0x130..(0x5C), job+0x1c0..→+0x1a0..(0xA8=x4/flag/recval/ROI)
   │   +0（=0x8A1050()，由 W+0x18C6 低2位查表得 0/1/2）; +4=job[0]
   ├─ slot_rec: +0=job+4, +8=xVar3(0x1D336410), +0x40=job+0x198, +0x48=job+0x1a0
   ├─ 0x8A1140(slot_rec, cb): cb={slot_rec, 0x1D2D6F10}
   ├─ 0x8A1160(&job0x260, DTO, &cb) → 锁(0x8D3D60/70) → b 0x714670
   └─ 0x901DE0(job+0x1b8, job); 0x8CACD0; 0x9004C0
   ▼
0x714670(param1=&job0x260, param2=DTO, param3=&cb)
   ├─ job0x260 → 0x16CC3DD0；{slot_rec,cb} → 0x16CC3DC0；jobctx → 0x16CC4050
   ├─ 按 job0x260[0] (u32) ∈ {0,1,2} 选 DTQ 0x9B / 0xDE / 0x10F（其它 0x59）
   └─ 返回 0 / 2（参数空） / 4（DTQ 失败）
   ▼
［3 个 iefw_pblm 任务］0x715CC0 / 0x715D40 / 0x715DC0（各自循环收 DTQ；msg[2]=jobctx）
   └─ 0x715D28 / 0x715DA8 / 0x715E28: bl 0x713580(x0=&msg_on_stack)
   ▼
0x713580(x0=&msg)   PBLM 任务
   ├─ x0=[x0+0x10]=jobctx；x28=job0x260；x19=DTO；x20=cb
   ├─ job+0x188 = P（1→特殊支 0x713698；2/4→正常支）；job+0x1ac = mode 5（→F=0x40）
   ├─ job+0x16c/170/174/178 = flag0/recval0/flag1/recval1
   ├─ job+0x1a8..0x1e0: S/…/B/C/D/E/F/G（W/H 算式；§3.2）
   ├─ 跑 PBLM HW 两趟（0x10C3B50 / 0x10C3C30 ...）
   ├─ GEO: 0x713B40 0x10C4070() → [x2+0x1940]=count；0x713B58/5C W/H → 0x713B68 cmp count,W*H
   ├─ 20B WDATA → 24B elem: 0x713D20(f0) / 0x714298(f1)  (v0/v2/v4/v6/v8/vA/vC/vE/v10/v12…)
   ├─ DTO 头：0x713E98 / 0x714404
   ├─ 0x713ADC bl 0x714C50（辅助/收尾）
   ├─ 0x714444 bl 0x714820(job0x260, workbuf+0x21800, DTO)   【唯一 caller】
   └─ 回调 [x20]: 0x8A0F10 → 0x8CAC00 → 0x849700(ldr x2,[x0,#8]; ldr x1,[x1,#8]; ldr x0,[x0]; br x2) → 0x37AF10
   ▼
0x37AF10(param1=desc 0xDC, param2=status)
   ├─ 热 [x19]!=0: PD_CTX[slot][0] = status+0x100; 不调 0x379AE0; 公共尾
   ├─ 冷 [x19]==0: memcpy(PD_CTX[slot]+8, [x19+8]=DTO, 0xE2B0)
   │                0x37B02C: bl 0x379AE0(x0=desc+0xB2, x1=desc+0xBC, x2=PD_CTX[slot]+8)   【唯一】
   │                QH/bit2 检；[sp+0x118] s16 delta 加到 ROI；PD_CTX[slot][0]=[sp+0x58]
   ├─ 公共尾: 回调 A/B（0x37DC50 快照等）; memcpy(PD_CTX[slot]+0xC718, DTO+0xC710, 0x186C)
   ▼
0x379AE0(param_1,param_2,block=PD_CTX[slot]+8)
   ├─ (1) 0x379B4C: 对 f=0,1 且 flag≠0 → block+0=recval; +5=col0,+6=row0,+7=W,+8=H
   ├─ (2) stage B 0x37A3FC..: 逐格 4-phase → 选相(w6,w0) → 4 条件 invalid
   │       invalid 0x37A7EC s16=0x7FFF / 0x37A804 u32=3
   │       valid   0x37AB80 s16=w0     / 0x37AB6C u32 三档
   ├─ (3) stage C 0x37A2EC: memset(block+0x1254,0,0x30B); 0x37A318..0x37A3C4 由 4-phase 建 4-bit 位表
   └─ 返回 void
   ▼
0x37DC50 快照: P+0xB0←PD_CTX+0xAEAC (0x30D8), P+0x3188←cover(0x30B), P+0xA8←+0xDF84, P+0xAC←+8
0x37DCD0 commit: slot+0x61D0←P (0x3498)   ← BL 0x377C18; B 0x38A65C/0x10039D0
0x37C400 fill: 0x37DDC0 调；先 reset 779×2 (score=0x00FF,base=0xFF800000)，再按 ROI & s16≠0x7FFF 写 score 0..60
   ▼
0x380560 scan (x2 zone): record+0xC≤0x3C (0x3806EC) → block+0x628 u32≤1 (0x380708) → 5×3 popcount>4 → accept
0x380FB0: 0x381068 调 0x380560（主搜）/ 0x3818E8（9×5 次搜）→ 0x37EEF0 LUT {4,2,1,0} 求和 → code0≥30 / code1≥8 / code4
0x381D90: 逐 face×zone → out+0x80 = s78 (0/1 main; 2 重复; 3; 4 低分; 5 NULL; 6 无结果)
```

---

## 2. 逐函数卡片

> 卡片顺序 = 调用链顺序。每卡：**地址 / 角色 / 全部 caller（xref）/ 主要 callee / 入参 / 读写字段 / 关键分支+地址 / 返回 / 证据**。
> 「全部 caller」= 全镜像 BL/B 扫描结果（`(w>>26)==0x25` 的 BL、`0x05` 的 B），再补回调/间接（已注明）。

### 2.1 A 段：触发、请求、提交

#### A1. `0x939F40`（含调用点 `0x93A0E0`）——视频 AF 帧任务主体
- **地址/角色**：`0x939F40` 是函数起点（`stp x19,x20,[sp,#-0xb0]!`）；`0x93A0E0` 是函数内**第一条 `bl 0x37B240`** 的调用点（不是函数入口）。
- **全部 caller（xref）**：`0x4A6EA0`（BL，在 `0x4A6D90` 的 5 槽事件调度器 id=2 槽内）；无 B 入边。
- **上游**：`0x4A6D90` ← `0x93CBEC`（在 `0x93C350`）← `0x4EC6FC/0x4ECCDC`（`0x4EC4B0` 事件分发器，事件 id≤3 或 =4）；`0x4EC4B0` 由 file `0x76BBD8` 的 handler 表间接调用。**事件驱动、无内部定时器**。
- **入参**：`x0`（=0x939F40 的 param，被存 x20）；`x1`（x19）。本函数不直接读它们于 0x37B240 调用。
- **早退（0x939F40–0x939F84）**：`0x939F64 ldrb [cam+0xCF0]`→0 跳；`0x939F6C bl 0x952BC0; tst #0xff; b.ne 0x93A2CC`；`0x939F78 bl 0x7B0C40; 0x939F80 cbnz w0,0x93A1BC`。早退则不走 0x93A0E0。
- **关键调用**：`0x93A0E0 bl 0x37B240`（**每事件**）；`0x93A000 bl 0x376940`（事件泵）；`0x93A0E4 bl 0x496050` 等。
- **返回**：void（`0x93A1B8 ret`）。
- **证据**：◆ 静态（BL 扫描）+ 旧 u162/u179 链。

#### A2. `0x38A4E0`（含调用点 `0x38A5BC`）——静照 AF 链
- **地址/角色**：`0x38A4E0` 函数起点；`0x38A5B8 bl 0x379800`（注册回调 B 0x379730）、`0x38A5BC bl 0x37B240`（发 PD 请求）、`0x38A580 bl 0x385CE0`。
- **全部 caller**：`0x8A0B80`（BL）；`0x8A0B80` 在 `0x8A0900 → …` 静照链内。
- **关键分支**：`0x38A65C b 0x37DCD0`（NOP-1 站点；静照必过）；`0x38A620`（commit/fill）。静照 `P+0x92!=0` → `0x38A020(5)` → `0x388100`（只 gate，不调 0x381D90）⇒ **静照不经过 0x380560/0x37DF60**（旧 acceptance_static）。
- **返回**：void。
- **证据**：◆ 静态；静照不在 60p 预览主线。

#### A3. `0x37B240` —— x4 门记录构造器 / 0xDC desc 发布器（无参）
- **地址/角色**：函数起点；`void`。**唯一把 EEP 阈值变成 x4 的地方**。
- **全部 caller（xref）**：`0x93A0E0`（BL，视频 0x939F40）、`0x38A5BC`（BL，静照 0x38A4E0）。**只有 2 个**。
- **主要 callee**：`0x37B2FC 0x836AE0`（desc8）、`0x37B340 0x37B5xx`（EEP 读）、`0x37B418/0x37B4AC 0x3841F0`（`(state−1)<6`，选 range 支）、`0x37B59C bl 0x849740`（提交）、`0x37B27C/284 0x790DD0/0x790DF0`（非 1/2 状态的 else 支）。
- **入参/全局**：无参。读 `[0x37B5F0]=0x1_15C21E80`（状态：1→全路径；2→清 0 后走 else；其它→else 支）；`[0x37B5F8]=0x1_15C8706D`（ring 当前 idx u8）；`[0x37B600]=0x1_15C21EF8`（7 槽 req ring，stride 0xDC）；`[0x37B608]=0x1_15C87070`；
  `[0x37B610]=cam=0x1_172BC3E0`；`[0x37B620]=W=0x1_0F870000`；`[0x37B628]=0x1_1CDB0F10`（=VA 0x1_1CDB0F10 = file 0x37AF10 回调地址，写 desc+0xC8）。
- **关键流程（file 地址）**：
  - `0x37B2AC` 取 `[0x15C8706D]` → `x23 = 0x15C21EF8 + idx*0xDC`；`0x37B2D8 ldp w26,w21,[slot+0xC8]`；`0x37B2E0`：`slot+0xD0==0 && slot+0xC!=0` 时 `0x37B2F0 bl 0x340A70`（`(w21−w1)&7`，w1 来源 ○）→ w25；否则 w25=w21。
  - `0x37B2F8 bl 0x836AE0(w21)` → x22（desc8 指针）；`0x37B2D4` 等取 slot 字段；`0x37B32C–0x37B334 memcpy(sp+0x64, [x21+8], 0xA8)` → desc 的 0xA8 块（=ring+8..0xAF）。
  - 组 desc 头：`sp+0x50` 起；`0x37B340-5C` `[0x15C87070]`→`sp+0x64`（=desc+0x14 第 1 字）。
  - **x4 f0 @ sp+0xA4 / f1 @ sp+0xCC**（各 0x28）：
    - `+0x00` range lo，`+0x04` range hi ← `0x5C4C/4D`（state0 7/25）或 `0x5C58/59`（state1..6 9/23），选支在 `0x37B418 bl 0x3841F0; tst; b.eq 0x37B5E0`；f1 用 `0x5C5A/5B`。
    - `+0x08` **w27** ← `desc+0x170 != 0 ? EEP[0x5C4E] : 0`（`0x37B438–44C`）；f1 `0x5C54`。
    - `+0x0C` **v6 阈值** ← `0x5C4F`(f0) / `0x5C55`(f1) = **1**。
    - `+0x10` **G3 阈值 else 支** ← `0x5C50`(f0)/`0x5C56`(f1)=**150**；`+0x18` **then 支**（同 150；state==9 时 0x5C70=25750，**死支** `[sp+0x70]` 恒 5）。
    - `+0x14` **w26 乘数** ← `0x5C51`(f0)/`0x5C57`(f1)=**100**。
    - `+0x1C/+0x20` **v4 窗** ← EEP `0x5CCE/D0` 的差/和（f0 1056/1056）与 `0x5CD4/D6`（f1 985/1075）；`0x37B48C–4A0`/`0x37B508–518`。
    - `+0x24` pathB enable **硬写 1**（`0x37B4A4 mov w0,#1; 0x37B4A8 strb w0,[sp,#0xC8]` / f1 `0x37B51C/520`）。
    - `+0x25` w11 捷径 = `(u16[W+0x1C5E]!=0)`（`0x37B524`→cset；`strb w1,[sp,#0xF1]`/`[sp,#0xC9]`）→ live EEP 0x5C5E=0 ⇒ **0**。
    - `+0x26` pathA enable = `0x37B500 strb wzr,[sp,#0xF4]`（f1；f0 = 0）→ **0，且全镜像无写者 → path A 死**。
  - `0x37B58C–598`: `sp+0x110 = {x23, 0x1_1CDB0F10}`（desc+0xC0/C8）；`add x0,sp,#0x50; bl 0x849740`。
  - 收尾：`0x37B5A0` 读 `[0x37B5F0]` → `str wzr`（状态复位）。
- **返回**：void；`0x37B5A0` 之后回落 `0x37B268` 的 else 支（`0x836890` 等）。
- **读写**：W+0x5C4C..0x5C5E、0x5CCE..0x5CD6；desc8 +0x16C/170/174/178；ring 0x15C21EF8。
- **证据**：◆ 逐指令（本轮复核）；`w1 来源`/`w25 语义` ○。

#### A4. `0x849740` —— 提交器（desc → job，分配 idx，挂 0x8BC0D0 回调）
- **地址/角色**：函数起点（`adrp x1,#0x849000; ldrh [..+0x18808] & 0xf` 早退）。
- **全部 caller（xref）**：`0x37B59C`（在 0x37B240 内）、**`0x842D54`**（在 `0x842920` 内；`0x842920` 的 caller = `0x84371C`、`0x846254`）。第二 caller 的身份 **○**（未见于旧 AF 账）。
- **主要 callee**：`0x849768 0x956890`、`0x849770 0x8BC370`（忙标记）、`0x8497A4/7CC 0x836AE0`、`0x849850 0x8BC310`（分配 job）、`0x849958 0x8A1010`（取 idx 0..4）、`0x8499A0 0x8BC390`。
- **入参**：`x0 = desc（0xDC，来自 0x37B240 的 sp+0x50）`。
- **关键分支**：`0x849740–0x849758`：`W+0x18808 & 0xf == 1` → **ret**（早退）；`0x849774` `0x8BC370() & 0xff != 0` → 0x849818；`0x84977C–788` `[desc+8]==−1` 的支；`0x8497A4` `0x836AE0(desc+8)`→+0x120.. 的一系列状态门（0x120/0x121/0x122/0x123 字节）。
- **写入**：job（`0x849850` 的 `[sp+0x28]`）：`+0x194 = idx`；`+0x198 = 外层表项 0x16E658D8+idx*16`；`+0x1a0 = 0x849700`；`+0x1b0 = 0x1D27F720`；`job+0x1c0 ← desc+0x14 (0xA8)`；`job+0x138 ← x21+0x134 (0x5C)`；`job+0x110..←x21/x0 的 0x210..`；`job+0x90..`. **外层表** `0x16E658D8+idx*16 = {desc, 0x37AF10}`（`0x849958-978`）。
- **返回**：void。
- **证据**：◆ 逐指令 + payload_producer 复核。

#### A5. `0x8BC390` —— job → 队列回调（一行胶水）
- **caller**：`0x8499A0`（唯一）。**callee**：`b 0x901130`（→`0x9008F0` 入队）。
- **行为**：`x2=job`；`x1 = [0x8BC3B0] = 0x1_1D2F20D0 = 0x8BC0D0`（**函数指针**）；`x0 = [0x8BC3B8] → 0x1_1726E7D0`（队列对象）；`b 0x901130(x0, x1=cb, x2=arg)`。
- **意义**：**这就是 0x8BC0D0 没有 BL xref 的原因**：它由队列回调**间接**调用；`0x901130` 把 `{cb,arg}` 存到栈上→`0x9008F0` 把 4 个 qword 拷进队列节点（`0x9008F0+0x50`）→ 之后由队列消费侧 `blr`。
- **证据**：◆（literal 0x8BC3B0 已核）；队列消费侧的 `blr` 位置未逐条追（○）。

#### A6. `0x8BC0D0` —— PBLM job 组装（DTO 清零、slot_rec、job0x260、发 0x714670）
- **caller**：**无 BL/B xref**；由 A5 的队列回调（间接）调用。**唯一静态的“入口登记”** = `0x8BC3B0` literal。
- **callee**：`0x8A0FD0/0x8A0FF0`（锁）、`0x900410`、`0x8A11A0(idx)`（slot_rec）、`0x8A11C0`、`0x714800`、`0x8A1050`（job 类型）、`0x8A1140`、`0x8A1160`（→0x714670）、`0x8CACD0`、`0x9004C0`、`0x8CAC00`。
- **入参**：`x0 = job`（0x268；`+0x194=idx`）。
- **关键分支**：`0x8BC0E0–0x8BC0FC`：`w22=[job+0x194]`；`cmp #4; b.ls` → 继续；`>4` → ret。`0x8BC144–0x8BC178`：`idx`→DTO 基址 `0x17180180+idx*0xE2B0`，`memset 0`（**整个 0xE2B0 DTO**）；`slot_rec=0x16EA6710+idx*0x50`（`0x8A11A0`）memset 0x50。
- **写**：DTO（清 0 后 PBLM 填）；slot_rec `+0=job+4`、`+8=xVar3`、`+0x40=job+0x198`、`+0x48=job+0x1a0`；job0x260（sp+0x50，0x260）：
  - `+0x8` ← job+0x10…（0x20B）、`+0x88` ← job+0x90…、`+0x110` ← job+0x118…、`+0x108` ← job+0x110（8B）、`+0x130` ← job+0x138（0x5C）、`+0x1a0` ← job+0x1c0（0xA8）。
  - `+0` = `0x8A1050()`（读 `W+0x18C6 & 3` → 查表 → 0/1/2；3→1）；`+4` = `job[0]`；`+0x1e0` 起 = job+0x1c0+0x40 = **x4（f0 @ +0x1e0，f1 @ +0x208）**。
  - `0x8BC274–288`：`0x8A1140(slot_rec,&cb)` → cb = `{slot_rec, 0x1D2D6F10}`；`0x8A1160(job0x260, DTO, &cb)` → `b 0x714670`。
- **返回**：void。
- **证据**：◆ 逐指令；payload_producer §1.2。

#### A7. `0x714670` —— DTQ 发送（job0x260→0x16CC3DD0；按 type 选 DTQ id）
- **全部 caller**：`0x8A1194` 的 `b 0x714670`（**唯一**；0x8A1160 的尾跳；0x8A1160 唯一 caller = `0x8BC288`）。无其它 BL/B。
- **入参**：`x0 = &job0x260`（栈）、`x1 = DTO`、`x2 = &cb`。
- **行为（0x714670–0x7147BC）**：
  - `0x714670-680`: `x1/x2/x0` 任一为 0 → 0x71473C（log 0x2E，返回 2）。
  - `0x7146AC bl 0x10A4`：`memcpy(0x16CC3DD0, job0x260, 0x260)`（[0x7147C8] literal）。
  - `0x7146BC–D8`: `0x16CC3DC0 = *param3`（slot_rec），`+8 = param3[1]`（cb），`0x16CC3DD8 = 0`；`0x16CC3DE0.. = {job0x260 ptr, DTO, cb}`（jobctx 0x16CC4050）。
  - `0x7146E0–6F4`: 另两全局对象（0x16CC…）初始化。
  - `0x7146F8`: `w0=*param_1`（=job0x260[0]=0x8A1050() 类型）→ `1`→0x7147A4；`0`→0x714788；`2`→0x714710；其它→0x714760（log 0x59，返回 4）。
  - 三条支各自 `bl 0x1404`（取 DTQ 目标/就绪）→ 失败 log；成功 → `0x714728` 返回 0。
  - **DTQ id 0x9B/0xDE/0x10F**（docs：payload_producer/443）：`req[0]=0/1/2` 对应三种 iefw_pblm 任务（TID 302/382/436）。
- **返回**：`0`（成功）/`2`（参数空）/`4`（类型/DTQ 失败）。
- **证据**：◆ 逐指令；DTQ 数值来自 443 报告（◇ 静态读字面量）。

#### A8. `0x715CC0 / 0x715D40 / 0x715DC0` —— 3 个 iefw_pblm 任务
- **caller**：RTOS 任务入口（调度器启动，无 BL xref；被 RTOS 线程启动）。
- **行为**：无限循环：`bl 0x5ac`（收消息）→ 拷 4 个 qword（msg[0..3]）到栈；`ldr w0,[x1]`（msg[1]）非 0 → log 0x4C 并继续；否则 `add x0,sp,#0x30; bl 0x713580`。
- **0x713580 的 caller（全部）**：`0x715D28`、`0x715DA8`、`0x715E28`（3 个 BL，分别在这 3 个任务体内）。
- **证据**：◆ 逐指令。

#### A9. `0x713580` —— PBLM 任务主体（HW 两趟 + GEO + 拆包 + 调 0x714820）
- **caller**：`0x715D28/0x715DA8/0x715E28`（3）。**callee**：`0x10C3B50/0x10C3C30/0x10C4190/0x10C4070`（PBLM HW）、`0x10C3D20/0x10C3DC0/0x7C8C00/0x7C8B10`、`0x714C50`、`0x714820`（唯一）、`0x714810`、`0x98B440`（log）。
- **入参**：`x0 = &msg`（栈；`[x0+0x10]=jobctx`）→ `x28=job0x260`、`x19=DTO`、`x20=cb`。
- **读 job 字段**：`+0x188`=P（`1`→0x713698 特殊支；`2/4`→正常支）；`+0x1ac`=mode 5（→F=0x40）；`+0x16c/170/174/178`=flag0/recval0/flag1/recval1；`+0x1a8..+0x1e0`=S/A/B/C/D/E/F/G + recval 派生（W/H 算式，§3.2）；`+0x10..0x60`=movieCtx 快照（A0/H0/A1/H1）；`+0x1c/0x20/0x5c/0x60`。**不读 SDM area/d1/d2/tPdaf**。
- **GEO 门**：`0x713B40 bl 0x10C4070` → `[x2+0x1940]=count`；`0x713B58 ldrh [x2+0x1946]`(H)、`0x713B5C ldrh [x2+0x1944]`(W)；`0x713B60 mul; 0x713B68 cmp w0,w1,uxth; b.eq 0x713CBC` → **count == W*H**；否则 `0x713B70` log + 回调 status（error）→ 不调 0x714820。
- **拆包**：`0x713D20–0x713E90`（f0）、`0x714298–0x714404`（f1）：20 B WDATA 记录 → 24 B elem（12×u16）；一次吃两条（0x28 步长）写两个 elem（0x30 步长）。
- **DTO 头**：`0x713E98–0x713EC0` 写 `DTO+0xAE90..0xA0`；`0x714404–0x71442C` 写 `+0xAE92/96/9A/9E/A1`。
- **调 0x714820**：`0x714430 x2=x19(DTO); 0x714434 x0=[sp,#0x60](workbuf); 0x714438-43C x1=workbuf+0x21800; 0x714440 x0=x28(job); 0x714444 bl 0x714820`。`0x714448 w21=ret`；非 0 → error 支；0 → `0x714474 bl 0x714810`。
- **返回**：void（错误 status 由回调带出）。
- **证据**：◆ 逐指令；字段语义见 §3。

#### A9b. `0x714820` —— **元素级门函数**（每 job 一次；face 循环 × 元素循环；§4 是它的门）
- **地址/角色**：函数起点 `stp x19,x20,[sp,#-0x80]!`；**每 job 调 1 次**，内部 `x10=0→1` 两个 face、每 face 循环 `count`（W_raw×H_raw）个 24B elem。**w27p / 7 门 / plane0/1/2 的唯一写者**。
- **全部 caller（xref）**：`0x714444`（**唯一** BL；0x713580 正常支：`0x714430 x2=x19(DTO)`；`0x714434 x0=[sp,#0x60]`（workbuf）；`0x714438–43C x1=workbuf+0x21800`；`0x714440 x0=x28(job)`；`0x714444 bl 0x714820`）。
- **入参**：`x0=job0x260`（x19）；`x1=elem 区基址 = workbuf+0x21800`（x21）；`x2=DTO`（x20）。局部：`x4 = job+0x1e0+0x28·f`（x4 门记录）；`x5 = x21+0x28140+8f`（`[x5]=count`、`+4=W_raw`、`+6=H_raw`）；`x8=DTO+0xADE0`（flag0/1 数组，每 8B）；`x3=DTO+4+0x5038·f`（face header 写点）。
- **读**：`DTO+0xADE0+8f` flag（`0x714958`）；`count/W/H`；`x4[0..0x26]`（`0x7149F0–0x714A30`）；`job+0x1a0`（src8）、`+0x168/+0x170`（flag/recval）、`+0x178`、`+0x130..0x148`、`+0x14c`、`+0x110..0x12c`、`+0x248..0x258`（DTO 头）。
- **写 DTO**：`+0`=src8（`0x714850-54`）；`+0x1acc+2idx` plane1（`0x714A98`，f1 +0x5038）；`+0x3584+2idx` plane2=0（`0x714AA0`）；`+0x14+2idx` plane0（`0x714B7C/0x714B88/0x714AB8/0x714BB8/0x714BC4/0x714C2C`）；`+0x3584` plane2=1（`0x714BC8/0x714C28`）；`DTO+4+0x5038f` face header（recval、45、76、W、H、col0/row0）；`+0xADE0/+0xADE8`、`+0xAE0C`、`+0xAE38`、`+0xAE4C..`、`+0xAE70`（0x714864–0x714954）。
- **关键分支（地址）**：`0x714958 ldrb w0,[x8]; cbnz → 0x71499C`（flag==0 → 下一 face）；`0x7149A8 cmp count,#0xD5C; b.hi 0x714BD8`（超上限 → **返回 3**）；`0x714A34 ldrh [x5]; cbz → 0x714BA0`（count==0）；元素循环 `0x714A58–0x714C48`：`0x714A70` 取 v4，`0x714A78–0x714A98` 算 w16→plane1，`0x714AA4 cbnz w11`（捷径→0x714B88；live 0），`0x714AA8–0x714AE0` range/w27，`0x714AE4` w27p，`0x714AE8–0x714B08` G3，`0x714B24–0x714B30` vA，`0x714B34–0x714B48` vC，`0x714B4C–0x714B60` delta，`0x714B6C–0x714B78` v6，`0x714B7C` VALID，`0x714C24–0x714C2C` pathB。
- **返回**：`w0=0`（正常，含两个 face 都 flag==0 的情况）；`w0=3`（count>0xD5C，`0x714BD8`）。`0x714448 mov w21,w0` 后非 0 → error 支，0 → `0x714474 bl 0x714810`。
- **证据**：◆ 逐指令（本轮复核）。
- **注**：`0x714A70`（ELEM 站，v95nx 的 `nelem`）= 元素循环首条读（`ldrh w15,[x1,#4]` 前）。`0x714A58` 是循环头（下标计算）。`0x714820` 的整个门/阈值见 §4；字段见 §2.2。

#### A10. `0x714C50` —— 辅助/收尾（§简述）
- **caller**：`0x713ADC`（唯一 BL）。**入参**：job、workbuf、0x16CC3C80、DTO、cb。
- **作用**：写 `DTO+0xA074`（`0x714D10–14 strb wzr`）等头字段；与 0x714820 相邻；**不含元素门/计数**。**证据**：旧 payload_producer ◆。

#### A11. 完成回调链：`0x8A0F10 → 0x8CAC00 → 0x849700 → 0x37AF10`
- **0x8A0F10**：无 BL/B xref；由 `0x713580` 的 `blr`（`0x713B94/0x713BF8/0x71379C` 的 `ldp x0,x2,[x20]; blr x2`）间接调用。`0x8A0F10(x0=slot_rec, x1=status)`：`status+4` 非 0 丢弃；`status[0]==0` 时把 DTO 写全局 `0x16EA66F0/EC`；`0x8A0F90` 调 `0x8CAC00(slot_rec+0x40, {0,status})`。
- **0x8CAC00**：`if x0 && [x0+8]: x0=[x0]; blr [x0+8]`（取外层表项的 +8 = 0x37AF10）。
- **0x849700**（thunk）：`ldr x2,[x0,#8]; ldr x1,[x1,#8]; ldr x0,[x0]; br x2`。
- **0x37AF10**：**无 BL/B xref**（经 0x849700 的 `br` 间接）；唯一注册 = `0x849740` 把 `0x37AF10` 写进外层表项 `0x16E658D8+idx*16+8`（`0x84977C` 的 desc+0xC8 来自 `0x37B594 stp x23,x0,[sp+0x110]`，x0=[0x37B628]=0x1_1CDB0F10=VA(0x37AF10)）。**这是「0x37AF10 无 xref」的原因**。

#### A12. `0x37AF10` —— 完成回调入口（冷/热、DTO→PD_CTX、调 0x379AE0、s16 delta、快照/公共尾）
- **caller**：无 BL/B xref；经 A11 的 `br`（thunk 0x849700）。**callee**：`0x10A4`(memcpy)、`0x379AE0`（**唯一 caller `0x37B02C`**）、`0x2E80A0`、`0x98B440`/`0x98B460`（log）、`0x37DC50`（经回调 A/B）。
- **入参**：`x0=0xDC desc`（`stp` 拷到 sp+0x54）；`x1=status`（`[x1]=seq/flag?`, `[x1+8]=DTO`）。
- **关键分支**：
  - `0x37AF34 ldrh w6,[sp,#0x54]` → `slot (0..6)`；`0x37AF3C b.hi 0x37B190`（>6：log 0x4B3）。
  - `0x37AF4C ldr w0,[x19]` → **热**（≠0）：`0x37AF68 w0+=0x100; str [PD_CTX+slot*0xE2B8]`；`sp+0x40=status`；跳公共尾。**不调 0x379AE0、不调 0x37DC50**。
  - **冷**（==0，`0x37AFF0`）：`0x37AFFC–0x37B014 memcpy(PD_CTX+slot*0xE2B8+8, [x19+8]=DTO, 0xE2B0)`；`0x37B018-2C`：`x2=PD_CTX[slot]+8`；`x0=desc+0xB2`(sp+0x106)；`x1=desc+0xBC`(sp+0x110)；`0x37B02C bl 0x379AE0`。
  - 之后 `0x37B030–0x37B07C`（QH/bit2：读 `W+0x2F4F` bit2、比较 `[PD_CTX+8]` 与 `[0x1_…0x210]`、计数器 0x3C 后清 bit2）；`0x37B088` `ldrsh w9,[sp,#0x118]`（s16 delta，来自 desc+0xBC 附近）：非 0 → `0x37B0E0–0x37B184` 把 delta 加到 **s16 表 ROI 行**（`strh` 读/加/写，跳过 0x7FFF）；`0x37B1CC str [PD_CTX+slot*0xE2B8] = [sp+0x58]`（status code）。
  - **公共尾** `0x37AF84–0x37AFDC`：`0x37AF8C strb w6,[0x37B230]`；`0x37AF94–0x37AFB4` 遍历回调表（`x3=[0x37B238]`；`x2=[x3+slot*16+8]`，非 0 → `blr`，参数 `x0=[x3+slot*16]`、`x1=&sp+0x40`）——**0x37DC50 快照就是这条**；`0x37AFB8–0x37AFDC memcpy(PD_CTX+slot*0xE2B8+0xC718, DTO+0xC710, 0x186C)`。
- **写**：`PD_CTX[slot]+8` 整个 0xE2B0；`PD_CTX[slot][0]`（冷 = `[sp+0x58]`；热=status|0x100）；`PD_CTX[slot]+0xC718`（block1 区，公共尾）；s16 表（delta）。
- **返回**：void。
- **证据**：◆ 逐指令；QH 段语义 ◇。

#### A13. `0x379AE0` —— stage B/C 主函数（block 头、4-phase→s16/u32、位表）
- **caller**：`0x37B02C`（唯一 BL；在 0x37AF10 冷路径）。**callee**：`0x25C`（memset）、`0x37A3FC` 内循环、`0x37A7AC`（eval）、`0x37A7D4` 等 label、`0x37A2EC`…（均在函数内，非 BL）。
- **入参**：`x0=desc+0xB2`；`x1=desc+0xBC`；`x2=PD_CTX[slot]+8`（**block 基址**；0x379B00–04 得 `x7 = x2+0xAEA4 = PD_CTX+0xAEAC = block0`）。
- **三阶段**：
  1. **block 头/ROI**（0x379B4C–0x379BAC）：`flag=payload[+0xADE0+8f]`；`flag≠0` → `block+0=u32[flag+4]`（recval0/1）；读 payload+0xC 起 4×u16 → `block+5=col0=max(0,raw−2)`、`+6=row0=raw>>2`、`+7=W=min(raw,41)`、`+8=H=(raw<77)? raw>>2 : 19`。`flag==0` → 跳过该 face。
  2. **stage B**（`0x37A3FC` 循环入口，`sbblk_n`）：逐格（779 格）→ 4-phase 选择 + 4 条件 → `0x37A7EC` 写 s16=0x7FFF / `0x37A804` u32=3；valid → `0x37AB80` 写 s16 / `0x37AB6C` 写 u32 三档（**详见 §5**）。
  3. **stage C**（`0x37A2EC`–`0x37A3E4`）：`0x37A2EC memset(block+0x1254,0,0x30B)`；`0x37A318–0x37A3C4` 按 `block+5..8` 的 ROI 逐格，对 `b=0..3` 读 4-phase u16 → 非 0 置 `1<<b` → `strb [block+0x1254+idx]`。
- **返回**：void。
- **证据**：◆ 逐指令（本轮复核）；4-phase 地址公式 ◇（旧 u199）。

#### A14. 下游（只列链路，不再展开）
| 函数 | caller（全部） | 作用 / 关键点 |
|---|---|---|
| `0x37DC50` | `0x3796F4`、`0x37976C`（回调 A/B） | 快照：`P+0xB0←PD_CTX+0xAEAC (0x30D8)`、`P+0x3188←+0xDF86 (0x30B)`、`P+0xA8←+0xDF84`、`P+0xAC←+8` |
| `0x37DCD0` | BL `0x377C18`；B `0x38A65C`、`0x10039D0` | commit：`slot+0x61D0←P (0x3498)`；调 `0x37DDE0→0x37C400` |
| `0x37C400` | `0x37DDC0`（在 0x37DCD0 内） | fill：先 reset 779×2（score=0x00FF, base=0xFF800000），再对 ROI 且 s16≠0x7FFF 的格写 score 0..60 |
| `0x380560` | `0x381068`、`0x3818E8`（都在 0x380FB0 内） | 候选中心：`0x3806EC record+0xC≤0x3C`、`0x380708 u32≤1`（`block+0x628`）、5×3 popcount≥5、`|s16|` 门 |
| `0x380FB0` | `0x382144`（主路，2 face×2 zone）、`0x382C38`（block1 支） | `0x381068` 主搜/`0x3818E8` 9×5 次搜；`0x37EEF0` LUT `{4,2,1,0}` 求和；`≥2×area→code0`、`≥0.533×area→code1`、否则 code4 |
| `0x381D90` | `0x3883FC` | 逐 face/zone 调 0x380FB0；`out+0x80→S+78` = 0/1 main、2 重复、3、4 低分、5 NULL、6 无结果 |
| `0x37DF60` | `0x381160` | `s16→位置`：`candidate+4=base`；s16=0x7FFF → base=0xFF800000（`0x37CA04–18`）→ 早退返回 0xFF800000 |

---

### 2.2 B 段：x4 门记录的逐字段（`job0x260+0x1E0+0x28*f`，f=0/1）

| x4 偏移 | 语义 | 来源（0x37B240 指令 / EEP） | V27 值 | 在 0x714820 的读点 |
|---:|---|---|---|---|
| +0x00 | range lo | `0x37B45C…` `0x5C4C`(f0)/`0x5C5A`(f1)（state0）；`0x5C58/5C5A` state1..6 | 7（state0） / 9 | `0x714AEC`→`sp60` |
| +0x04 | range hi | `0x5C4D`(f0)/`0x5C5B`(f1)；state1..6 `0x5C59/5C5B` | 25 / 23 | `0x714AF4`→`sp64` |
| +0x08 | **w27** | recval≠0 ? `0x5C4E`(f0)/`0x5C54`(f1) : 0 | f0 0；f1 1 | `w27` 寄存器（`0x714AD8–E0`） |
| +0x0C | **v6 阈值** | `0x5C4F`(f0)/`0x5C55`(f1) | 1（v6 门开时=4） | `0x714A00`→`sp70`；`0x714B70` |
| +0x10 | **G3 阈值**（else 支） | `0x5C50`(f0)/`0x5C56`(f1) | 150（g3thr_100→100） | `0x714A04`→`sp68`；`0x714B00` |
| +0x14 | **w26 乘数** | `0x5C51`(f0)/`0x5C57`(f1) | 100 | `0x714A84`（`mul w16`） |
| +0x18 | **G3 阈值**（then 支） | `0x5C50`(f0)/`0x5C56`(f1) | 150 | `0x714A0C`→`sp74`；`0x714BA8` |
| +0x1C | v4 窗 lo | (0x5CCE−0x5CD0)(f0)/(0x5CD4−0x5CD6)(f1) | 1056 / 985 | `0x714A14`→`sp60` |
| +0x20 | v4 窗 hi | (0x5CCE+0x5CD0)(f0)/(0x5CD4+0x5CD6)(f1) | 1056 / 1075 | `0x714A1C`→`sp64` |
| +0x24 | pathB enable | **硬写 1** | 1 | `0x714A24`→`sp78`；`0x714B54` |
| +0x25 | **w11 捷径** | `u16[W+0x1C5E]!=0` → 1 | 0 | `0x7149F0`→`w11`；`0x714AA4` |
| +0x26 | pathA enable | 无写者（0） | 0 | `0x714A2C`→`sp6c`；`0x714B10`、`0x714B64`、`0x714BE4` |

> 注：x4 在 `0x714820` 内由 `0x7148B8 add x4,x19,#0x1e0` 得 f0；`0x7149E4` 附近每次 f 后 `x4 += 0x28`。

---

## 3. 元素 / job / x4 结构

### 3.1 job0x260（0x1_16CC3DD0）字段
| 偏移 | 含义 | 来源 / 证据 |
|---:|---|---|
| +0x000 | job 类型（0/1/2） | `0x8A1050()`（W+0x18C6 低 2 位查表）；0x714670 选 DTQ；◆/◇ |
| +0x004 | job[0] 字节 | `0x8BC0D0`（`ldrb w0,[x19]`→sp+0x54）◆ |
| +0x010..0x060 | movieCtx 快照（A0/H0/A1/H1 等） | job+0x10..（0x2F 字节）→ job0x260+0x8；`0x714820` 读 `job+0x1c/20/5c/60` 等 ◆ |
| +0x16C/170/174/178 | **flag0/recval0/flag1/recval1** | `0x849740` memcpy(desc+0x14→job+0x1c0,0xA8) → `0x8BC0D0` → job0x260+0x1a0..；`0x714864` 把 +0x168/+0x170 写 DTO+0xADE0/+0xADE8（**注意 x4 里也有 +0x08/… 是不同记录**）◆ |
| +0x188 | **P**（`0x7136C4`）| snapshot+0x190（不在 0x168 memcpy 内，写者未定位）；取 2/4（1→特殊支）◇ |
| +0x1A8 | S（G 的 +1 位）| `0x37B38C` cset；来自 `0x5C48/4A=981 ≤ s16[ring+0xB4]` |
| +0x1AC | **mode=5** | `0x37B394 mov w0,#5; 0x37B398 str [sp+0x70]`；→ F=0x40 |
| +0x1B0 | B0 = 0x20/(recval0+1)=32 | `0x37B3B8–3D0` |
| +0x1B4 | S（G base 开关）| 同 cset |
| +0x1B8 | C0=4 | `0x37B3F4` |
| +0x1C0 | D0=1 | `0x37B40C`（0xC0040401 byte0） |
| +0x1C1 | E0=4 | `0x37B414` |
| +0x1C4 | S | cset |
| +0x1C8 | **F1=0x40**（mode 5 → switch） | `0x37B398`；`0x714538` |
| +0x1CC | B1=0x20/(recval1+1)=10 | `0x37B3C8–3CC` |
| +0x1D0 | S（f1 G base）| cset |
| +0x1D4 | C1=4 | `0x37B3F4` 区 |
| +0x1DC | D1=1 | 0xC0040401 byte0 |
| +0x1DD | E1=4 | 0x04 |
| +0x1E0..0x207 | **x4 face0**（0x28）| 见 §2.2 |
| +0x208..0x22F | **x4 face1**（0x28）| 同上 |
| +0x1B8 | （0x8BC0D0）`job+0x1b8` = `[0x10FA648D0]` | 进 `0x901DE0(*(job+0x1b8),job)` |
> `job`（0x268）本身在 0x849740 填：+0x194 idx、+0x198 外层表项、+0x1a0 0x849700、+0x1b0 0x1D27F720、+0x1c0 desc (0xA8)、+0x138 (0x5C)、+0x110/0x90…。
> **0x714820 读 job 的字段摘要**：`+0x1a0`（src8→DTO+0）、`+0x168/+0x170`（→DTO+0xADE0/+0xADE8）、`+0x178`（→DTO+0xAE38）、`+0x130..0x148`（DTO 头）、`+0x14c`（0x1C→DTO+0xAE0C）、`+0x110..0x12c`（0x20→DTO+0xAE4C）、`+0x248..0x258`（0x18→DTO+0xAE70）、`+0x1e0+0x28f`（x4）。
> **0x713580 读 job 的字段**：`+0x188` P、`+0x1ac` mode、`+0x16c..` flag/recval、`+0x1a8..0x1e0` 常量、`+0x1c/20/5c/60`（A0/H0/A1/H1）、`+0x5c` 等；**无 SDM area/d1/d2**。

### 3.2 几个常量 / 派生
- `W = D·odd(⌊(A+B−F)/B⌋ / D)`，`H = E·odd(⌊(P·Hf+C−G)/C⌋ / E)`（`0x71383C–0x714014`）；`odd(x)=x|x奇? x:x−1`。实测 f0 W=45/H=76，f1 W=43/H=76。`count=W*H`（3420 / 3268）→ 每 job 6688 元素。
- `x21 = workbuf+0x21800`（elem 区；elem 指针 `x1 = x21 + f*0x140A0 + i*0x18`）；`count/W/H` 在 `x21+0x28140+8f`（`[x5]`/`[x5+4]`/`[x5+6]`）。
- 每 job 元素数 = `count0 + count1 = 3420 + 3268 = 6688`（45×76 + 43×76）。`elem` 12×u16：`[0]=v0,[1]=v2,[2]=v4,[3]=v6,[4]=v8,[5]=vA,[6]=vC,[7]=vE,[8]=v10,[9]=v12,[10]=v14,[11]=v16`（`0x713D20–0x713D88` 拆包，f1 同构 `0x714298`）。

### 3.3 门记录 x4 与 job 的对应（重要，防混）
- `desc` 的 0xA8 块 = `desc+0x14`；`0x849740` 把它放 `job+0x1c0`；`0x8BC0D0` 把它放 `job0x260+0x1a0`。**x4 = job0x260+0x1E0 = desc+0x54**（f0）/ `+0x208`=desc+0x7C（f1）。
- **不要**把 `x4[0x08]`（w27）和 `job0x260+0x170`（recval0）搞混：w27 是 recval≠0 时取 EEP 0x5C4E=1。

---

## 4. 门：判据、字段、阈值来源、计数站（0x714820，逐指令）

执行序（live：`x4[0x25]=0` 无 w11 捷径、`x4[0x26]=0` pathA 死、`x4[0x24]=1` pathB 开）：

```
每元素 (x1 = 24B elem；x0 = 写 plane0 地址 = DTO+2*idx + f*0x5038 + 0x14; x7 = x0+0x2000)
  w15=[x1+4]=v4 ; w16 = v0*100//v2（v2==0→0xFFFF）→ plane1=w16 (0x714A98); plane2=0 (0x714AA0)
  if w11: plane0=v4 并 continue (0x714B88，不计 nb7c)
  [range]  x4[0] < v8 < x4[4]                       ;0x714AA8–0x714AB4  pass→0x714AD8，fail→0x714AB8
  [w27]    v12 >= x4[8]                              ;0x714AD8–0x714AE0  fail→0x714AB8
      ★ 计数站 w27p = 0x714AE4 (stock str x22,[sp,#0x18])  ← 过了 range+w27 才到这
  [G3]     w16 > x4[0x10]  (else 支) / > x4[0x18] (then 支)  ;0x714AE8–0x714B08 / 0x714BA8–0x714BB0
      ★ 计数站 g3p = 0x714B0C (ldr w16,[sp,#0x6c])  ← G3 过（两支都汇到 0x714B0C）
      fail → 0x714BB8 (nbb8); (pathA 早门 0x714B14–20 在 x4[0x26]!=0 时，死)
  [vA]     vA < vE                                    ;0x714B24–0x714B30  fail→0x714BB8
      ★ 计数站 vap = 0x714B34 (ldrh w17,[x1,#0x10])   ← vA 过
  [vC]     vC < v10                                   ;0x714B34–0x714B48  fail→0x714BB8
      ★ 计数站 vcp = 0x714B4C (sub w9,w9,#0xe)        ← vC 过（=delta 段入口）
  [delta]  if x4[0x24]!=0 && ((v8−14)&0xffff)>4 → 0x714BE0 (t 支)
           else → 0x714B64 → (pathA off) → 0x714B6C
      ★ 计数站 v6e = 0x714B6C (ldrh w7,[x1,#6])       ← 到 v6 终门的到达数
  [t]      t = v2 + trunc(9*(v0−v2)/10) & 0xffff      ;0x714BE0–0x714C20
           if v10>t || vE>t → pathB: plane2=1 (0x714C28=patb), plane0=0x7FFF (0x714C2C) → 继续
           else → 0x714B6C (v6 终门)
  [v6]     v6 < x4[0x0C]                              ;0x714B6C–0x714B78
           fail → 0x714BB8 ; pass → 0x714B7C
      ★ 计数站 nb7c = 0x714B7C (strh w15,[x0,#0x14])  ← 唯一 VALID 出口 (plane0=v4)
      ★ 计数站 patb = 0x714C28 (strh w9,[x7,#0x1584]) ← pathB 命中 (plane2=1, plane0=0x7FFF)
  nbb8 = 0x714BB8 (strh w23,[x0,#0x14])：g3fail ∪ vafail ∪ vcfail ∪ v6fail 的公共 sink
```
- **互斥闭合（live）**：`w27p = g3fail + vafail + vcfail + patb + v6fail + nb7c`；`g3fail=w27p−g3p`；`vafail=g3p−vap`；`vcfail=vap−vcp`；`patb=vcp−v6e`；`v6fail=v6e−nb7c`；`nbb8 = g3fail+vafail+vcfail+v6fail`（当 npatA=0）。（cg60e：17,162,477 = 17,162,438 + 0 + 2 + 11 + 0 + 26 ✓；cg：484,480 = 1,779+40,844+32,864+169,333+112,506+127,154 ✓）
- **阈值来源速查**：

| 门 | 判据 | 字段 | 阈值来源（EEP→x4） | 地址（file） |
|---|---|---|---|---|
| range | `x4[0] < v8 < x4[4]` | v8=u16 elem[4] (+8) | `0x5C4C/4D`=7/25(state0)；`0x5C58/59`=9/23(state1..6)；f1 `0x5C52/53`、`0x5C5A/5B` | 0x714AA8–0x714AB4 |
| w27 | `v12 >= x4[8]` | v12=u16 elem[9] (+0x12) | recval≠0 ? `0x5C4E/54`=1 : 0 | 0x714AD8–0x714AE0 |
| G3 | `w16 > x4[0x10]` 或 `x4[0x18]`（v4 窗选支） | w16=(v0*100)//v2 | `0x5C50/56`=150（g3thr_100→100）；w26=`0x5C51/57`=100 | 0x714AE8–0x714B08 / 0x714BA8–0x714BB0 |
| vA | `vA < vE` | vA=[+0xa], vE=[+0xe] | 无阈值（纯比较） | 0x714B24–0x714B30 |
| vC | `vC < v10` | vC=[+0xc], v10=[+0x10] | 无阈值（纯比较） | 0x714B34–0x714B48 |
| delta | `x4[0x24]!=0 && ((v8−14)&0xffff)>4` | v8 | x4[0x24]=1 硬写 | 0x714B4C–0x714B60 |
| t | `v10>t \|\| vE>t` → pathB（`t=v2+trunc(9(v0−v2)/10)&0xffff`） | v0,v2,v10,vE | 无阈值（硬编码 0x66666667、×9、asr #0x22） | 0x714BE0–0x714C20 |
| v6 | `v6 < x4[0x0C]` | v6=u16 elem[3] (+6) | `0x5C4F/55`=1（v6 门开时=4）；`0x5C4F` 另有 3 非 gate xref | 0x714B6C–0x714B78 |

- **站地址 / stock 指令（v95cg 语义）**：`0x714AE4 str x22,[sp,#0x18]`=w27p；`0x714B0C ldr w16,[sp,#0x6c]`=g3p；`0x714B34 ldrh w17,[x1,#0x10]`=vap；`0x714B4C sub w9,w9,#0xe`=vcp；`0x714B6C ldrh w7,[x1,#6]`=v6e；`0x714B7C strh w15,[x0,#0x14]`=nb7c；`0x714C28 strh w9,[x7,#0x1584]`=patb。v95cg 的 7 门是 32-bit 总量桶（无 pair）；v95nx 是 64-bit pair（低=两 face 合计，高=face1，u240 修正）。
- **注意**：`0x714BC8` 也会写 plane2=1（pathA 命中，`0x714B14–20` / `0x714C38–44`），但 pathA 死（x4[0x26]=0）→ **不计 patb**（patb 站只在 0x714C28）。`0x714B88` 的 w11 捷径也写 plane0=v4 但不计 nb7c（w11=0）。

---

## 5. stage B 细节（0x379AE0，`0x37A3FC` 循环）

### 5.1 valid 四条件（0x37A7AC–0x37A7D4，逐指令复核）
记 `w11 = #{b: plane0[phase b] != 0x7FFF}`（0..4，0x37A700–0x37A76C 的 4×4 掩码组对 4 个 phase 计）、`w14 = #{b: plane1[phase b] > 0xC7}`、`w3 = 4×4 邻差组一致计数最大值`、`R = u8[sp+0x12a+arg10]`（`arg10` = desc 的 block 选择）。
```
invalid ⇔ (w14==0 ∧ R>2) ∨ (w11==0) ∨ (w11==1 ∧ R≠0) ∨ (w3==0)
```
地址链：`0x37A7AC cbnz w14 → 0x37A7C0`；`0x37A7B4 ldrb R; cmp #2; b.hi 0x37A7D4`；`0x37A7C4 b.eq 0x37ABA0`（w11==1）；`0x37A7C8 cmp w11,#0; ccmp w3,#0,#4,ne; b.ne 0x37AAE4`（valid 路）；`0x37A7D4 → 0x37A7D8 mov w3,#0x7fff; 0x37A7EC strh [s16]`；`0x37A800 mov w1,#3; 0x37A804 str [block+0x628+4idx]`。
**注意判据里没有 plane2、没有 w6、没有“plane1==0”**；plane2 只经 pathB 把 plane0 改成 0x7FFF 间接影响。
- 本轮 60p sb 窗（v95sb，15:19）实测：`w11==0` 占 83.9% invalid；valid 20,179 / 262,722 = 7.68%。**那是 60p（不是 30p）**；30p valid 分布 ○。
- invalid 99.4% 的直接来源是 `w11==0`（4 phase 的 plane0 全 0x7FFF），即 PBLM 门只放极少量 VALID（nb7c）。

### 5.2 s16（valid 时；0x37AAE4–0x37AB80）
```
t1 = ((sext16(A)·128)·C + 0x8000) >> 16
u  = (((w0<<16) + ((w3>>1)&0x7F)) / (w3&0xFF)) >> 6
u  = (u − S1) ; u = (u·S2 + 0x8000)>>16 ; u = (u·B + 0x8000)>>16 ; u *= 10
s16 = sxth( trunc(u / t1) )                 ; 0x37AB64 sxth → 0x37AB80 strh [s16]
```
`w0` = 所选 plane0（不是 v4？— 在 valid 支 w0 是所选 phase 的 plane0，0x37AA24/0x37AC60）；`w3`=4×4 邻差组一致计数；`A=u16[0x1_15C85810+…]`、`B=u32`（stage A 暂存）；`C=[sp+0xc0]`；`S1=[sp+0x148+4f]`、`S2=[sp+0x150+4f]`。`w6` 不进 s16。s16 写 `block+0x10+2·idx`（0x37AB80 `strh w0,[x3,#4]`，x3=x21+(x1+0x5758)*2）。
`s16=0x7FFF` 的**唯一显式写入** = `0x37A7EC`（invalid）。**不是数值**，是哨兵（`0x37CA04` base 构造器里 `cmp #0x7FFF` → base=0xFF800000）。

### 5.3 u32 三档（valid 支；0x37AB6C–0x37AC34）
```
w6 > 0xC7 (199)            → u32=0   (0x37AB98 str wzr,[x0,#0xc])
0x9F < w6 <= 0xC7          → u32=1   (0x37ABB8 mov w1,#1)
w6 <= 0x9F (159)           → u32=2   (0x37AC2C mov w1,#2)
invalid                     → u32=3   (0x37A804 mov w1,#3)
```
写 `block+0x628+4·idx`（0x37AB90 `add x0,x21,x0,lsl#2`；x0 = block offset + x27=0x2d30*4 +0xc → block+0x628）。**LUT** `0x37EF90 = {4,2,1,0}`（u32=0→4、1→2、2→1、3→0）；**159/199 是硬编码 cmp immediate，不是 EEP/表**（`0x37AB6C cmp w6,#0xc7`、`0x37ABB0 cmp w6,#0x9f`）。
`0x380560` 中心门 `u32≤1`（`0x38070C cmp w0,#1`）；`0x380FB0` 0.533/2×area 门用 LUT 和（`area=15` → code0≥30、code1≥8、否则 code4）。

### 5.4 block 布局（block0=PD_CTX[slot]+0xAEAC；block1=+0xC718；stride 0x186C；0x30D8=2×0x186C）
| 偏移 | 大小 | 内容 | 写者 / 读点 |
|---:|---:|---|---|
| +0x00 | u32 | recval（0/2…） | 0x379B58 ← payload+0xADE4+8f；0x37DC50→P+0xB0 首字 |
| +0x05 | u8 | col0 | 0x379B60–74（payload+0x10 的 ROI） |
| +0x06 | u8 | row0 | 0x379B78–88 |
| +0x07 | u8 | W (≤41) | 0x379B8C–98 |
| +0x08 | u8 | H (≤19) | 0x379B9C–AC |
| +0x10 | i16[779] | **s16**（0x616 B） | valid 0x37AB80；invalid 0x37A7EC；dt 0x37B160（delta） |
| +0x628 | u32[779] | **u32**（0xC2C） | valid 0x37AB6C–; invalid 0x37A804；`0x380560` 读 `0x380708` |
| +0x1254 | u8[779] | **4-bit phase-valid 位表**（0x30B） | stage C 0x37A2EC/0x37A3C4；`0x380560` score 读 |
| +0x155F.. | 0x30D | 「第二表」**○ 未识别** | — |
| （4phase0） | — | `PD_CTX+0x358C`（u16；行步 180、phase 步 45、+2 列偏置） | stage B/C 读 |
| （4phase1） | — | `PD_CTX+0x85C4` | 同上 |
| （cover） | 0x30B | `PD_CTX+0xDF86` → `P+0x3188` | 0x37DC50 快照 |
| （A8 源） | u16 | `PD_CTX+0xDF84` → `P+0xA8` | 同上 |

`0x37CA04–18`：`s16==0x7FFF` → base（candidate+4）= **0xFF800000**（`w9=0xFF800000`/SIMD `mvni`）→ `0x37DF60` 早退返回 0xFF800000（不是 T/AC）。

### 5.5 stage B/C 关键 label / 指令地址速查（**不是函数入口**）

| 地址 | 性质 | 含义（stock 指令） |
|---:|---|---|
| `0x37B02C` | **BL 指令** | `0x379AE0` 的**唯一** caller（在 0x37AF10 冷路径）。「0x37B02C 唯一 caller」指的是这条 BL，不是函数。 |
| `0x37A3FC` | label（循环头） | stage B 逐块入口（`sbblk_n` = 0x37A3FC，v95sb 计 block 循环） |
| `0x37A7AC` | label | stage B 逐格评估（`sb_eval_n`；`w11/w14/w3/R` 判据起点） |
| `0x37A7D4` | label | 判定 invalid 的公共入口（`0x37A7D8 mov w3,#0x7fff`） |
| `0x37A7EC` | `strh` | **invalid 写 s16=0x7FFF**（`strh w3,[x1,#4]`） |
| `0x37A804` | `str` | **invalid 写 u32=3**（`str w1,[x0,#0xc]`，block+0x628+4idx） |
| `0x37AAE4` | label | valid 支 s16 计算入口（s16 公式见 §5.2） |
| `0x37AB6C` | `cmp` | **u32 三档分支**：`cmp w6,#0xc7; b.ls 0x37ABB0`（>199→0；否则继续） |
| `0x37AB80` | `strh` | **valid 写 s16**（`strh w0,[x3,#4]`） |
| `0x37AB94/0x37AB98` | branch/`str` | u32=0（`b.ls` 未取 → `str wzr,[x0,#0xc]`） |
| `0x37ABB0/0x37ABB8` | `cmp`/`str` | `cmp w6,#0x9f; b.ls 0x37AC2C`；否则 u32=1 |
| `0x37AC2C` | `mov`/`str` | u32=2（`w1=#2; str [x0,#0xc]`） |
| `0x37A2EC` | `mov`+`bl 0x25C` | stage C：`memset(block+0x1254, 0, 0x30B)` |
| `0x37A318–0x37A3C4` | 循环体 | stage C：按 ROI 读 4-phase，非 0 → `1<<b` → `strb [block+0x1254+idx]`（0x37A3C4） |
| `0x37A9E4–0x37AA3C` | 循环 | 选相支 (i)：`min |plane0−ref|`（ref=`[sp+0x140+4·arg10]`），跳过 `plane0==0x7FFF`；w6=该 phase plane1，w0=该 plane0 |
| `0x37AC3C–0x37AC84` | 循环 | 选相支 (ii)：在 mask 位非 0 的 phase 中 `w6=max(plane1)`、`w0=Σ plane0` |
| `0x37B0E0–0x37B184` | 循环 | 0x37AF10 冷路径的 **s16 delta** 加到 s16 表 ROI 行（读/加/写 `strh`，0x37B154/164） |

---

## 6. 质量统计各量的口径

- **`w16 = v0*100//v2`**（`0x714A70–0x714A98`）：`v0=u16[x1]`、`v2=u16[x1+2]`（同一 WDATA 记录的上/低 16 位），`w26=x4[0x14]=EEP 0x5C51/57=100`；`v2==0 → 0xFFFF`；`& 0xffff`。**每 phase 一个 w16，存 plane1**（`0x714A98 strh w16,[x0,#0x1ACC]`，face0 DTO+0x1acc / face1 +0x5038）。G3 门比的是 **plane1=w16** 而不是 w6。
- **`w6`**：stage B 从 4 phase 选出的那个 phase 的 **plane1**（两条选相支见 §2.1/§0-16）；同样量纲 = w16 值域，但**不保证等于 w16**（可能来自另一个 phase）。u32 三档 & `w14` 用 w6/plane1 的 159/199。
- **`u32` 三档阈值 159/199 的由来**：硬编码立即数（`cmp w6,#0x9f` / `#0xc7`）；与 G3=150 的错位在于 `150<w16≤159` 这一残带（EEP 150→100 时新增 `100<w16≤150` 全落 tier2）。G3=100 时 valid 里 u32=2 占 98.08%（g3thr）/99.70%（sb）；stock-150 时 valid 仅 10–733 但 u32≤1 占 40–82%。
- **`w27p`** = 过 range+w27 的元素数（两 face，含 w11 捷径元素吗？**不含**：`0x714AA4 cbnz w11→0x714B88` 在 w27p 站之前；w11=0 时不受影响）。v95cg 是 32-bit 总量；v95nx 是 per-face（`w27p_0+w27p_1`）。
- **`nelem`**（v95nx ELEM 站 0x714A70）= 元素迭代数（含两个 face）= 6688×job 当量。`w27p/nelem` = range+w27 通过率（60p stock 窗 0.46–0.62；cg60e 若按 60 job/s 反推 ~0.50）。
- **`g3p/g3fail`**：过 G3 的到达数/失败数（`g3fail = w27p−g3p`；`w16==150` 也 fail，严格大于）。

---

## 7. 为什么 w27p 17,162,477 只过 39（以及 30p 对照）

### 7.1 gate 层的直答（◆）
`w27p 17,162,477 → g3fail 17,162,438（99.99977%）→ g3p 39`。**其中 99.9998% 的 loss 在 G3 一道门**。下游只剩 39 → 39（vA）→ 37（vC 失 2）→ v6e 26（delta/t：11 走 pathB、26 到 v6）→ nb7c 26（v6 门开，v6fail=0）。**所以「w27p 17M 只过 39」在门账上就是「G3 几乎全拒」**：w27 门（w27≤v12）live 只有 1（f1）/0（f0），几乎无损失；range 门通过量由 w27p 本身承载（未单测）；v6/pathB 是下游十位级的事，**不是 39 的成因**。

### 7.2 但 G3 的 39 与既有 w16 直方图不相容（◆★，本轮最大发现）
- 现有唯一 60p w16 五桶来自 **g3thr100 窗（G3=100）**：`w27p 275,300`；`w16<100:0`、`100–149:245,385（89.13%）`、`150–199:15,674`、`200–299:9,147`、`≥300:5,094` ⇒ **`w16>150` 占 10.87%**。g3thr 的 `g3fail=227`（全是 w16==100）反证了阈值严格性。
- 若把同一 w16 分布套到 cg60e preview：预期 g3p ≈ 0.1087×17.16M ≈ **1.87M**；实测 **39**。差距 ~4.8 万倍。
- 4 个 stock-150 60p 窗（nx/eep_v6/hc/v6gate_skip）的 `g3p/w27p = 14.72/7.34/4.53/10.41%`，也与 39 的 2.3e-6 不相容。
- **⇒ 不能写成「G3 阈值 150 + 该 60p w16 分布导致 39」。** 必须解释为下面之一（均未证）：
  - **H-A（最可能，◇）**：**cg60e preview 是 state0 / 未半按的长时静置预览**，其 w16 分布与 4 个 v95nx 窗/ g3thr 窗的「w27p 段」不同：PD 信号弱 → v0≈v2 → `w16≈100`（≤150）→ 几乎不过 G3。4 个 v95nx 窗的 w27p 可能来自 active AF（半按/搜索）段；cg60e 是 85 s 连续 preview，state=0 全程（`cg60e_console_h1` 的 state 直方图 / `pdmulti` 段证实 eSM46 段 state=0、s98≈2）。若成立，则「**G3 在 state0 静置预览下几乎全拒**」是真实行为，不是探针问题。
  - **H-B（○）**：该轮 **x4 的 G3 阈值/乘数不是 150/100**（该轮没有 x4 快照；`0x37B240` 的 EEP 读/分支是否在 preview 状态走了不同值未直读）。→ 读 `PA 0x4_16CC3FB0` 的 x4 可直接证伪/证实（`[0x10]/[0x18]/[0x14]`）。
  - **H-C（○，低）**：w27p 计数口径问题（本轮 17M 是否被别的东西污染/溢出）：`17,162,477` 与 `60 job/s×85.35 s×6688×0.50=17.05M` 量级吻合（◇），且 w27p 的 32-bit 计数与 Y1/e390/scan 的自洽未见异常；要排除需 job 计数 + 重读一次。
- **H-A 的量级自洽**（◇）：`17,162,477/6688=2566` job 当量；若 range pass ~0.50 → ~5120 job / 85.35 s ≈ 60 job/s ≈ 1 job/帧；与 60p preview 帧率吻合。w27p 不是虚高，**虚的只能是「w16>150 的比例」**。
- **30p 的 92.2% fail 不构成反差**：30p golden（stock 150）`g3p/w27p=7.79%`，60p stock-150 是 4.5–14.7%（同一档）；**G3 不是 30p 的优势**。30p 的优势在 G3 之后：`nb7c/g3p=71.57%`（60p 0.08–5.35%）、`v6 通过率 74.86%`（60p 0.086–5.71%）、`patb/g3p=0.16%`（60p 0.04–0.44% 但 G3=100 时 60p 达 35%）。所以「30p 好」的机制是 **w16 过门后的池子里 v6==0 / 选相质量 远好于 60p**（高 w16 池与 v6==0 的负相关在 60p 更极端）；不是几何/阈值（逐项同值），最可能来自 h1v3 8-wide/3-stripe 读出对 PBLM 元素值的影响（◇）。

### 7.3 可证伪判据（下一枪）
| 假设 | 读什么 | 支持 | 证伪 |
|---|---|---|---|
| H-A（preview w16 塌缩） | 纯 preview（state0、不半按、60p eSM46）10 s + w16 五桶（v95nx 式）；同窗读 state | `w16>150` 占比 ≤1e-4（≈39/17M 量级）；w16 主峰 ~100；state0 占绝对多数 | `w16>150` ≈10% ⇒ H-A 不成立 → 转 H-B |
| H-B（x4 不是 150/100） | `PA 0x4_16CC3FB0`（x4 f0，0x28 B）/ +0x208（f1）；或同窗读 `x4[0x10]/[0x18]/[0x14]/[0x1C]/[0x20]` | x4[0x10]≠150 或 x4[0x14]≠100（如 state0 走 x4[0x18] 支不同值/乘数） | x4 与 V27 值逐项一致 ⇒ H-B 不成立 |
| H-C（w27p 计数） | 0x37B240/0x849740/0x8BC0D0/0x714670/0x713580/0x714820 入口计数；同窗 ELEM(0x714A70) 或 nelem；w27p 再读一次 | job≈w27p/6688/0.5；w27p 重复读一致 | 计数对不上/不稳定 ⇒ 读数问题 |
| G3 之后是否还卡（30p） | 30p + w16 五桶/v6 四桶（v95nx 式），同探针 v95cg/v95nx | 30p 的 `P(v6=0｜w16>150)` ≈75% vs 60p ≤6% | 若 30p 也低 ⇒ 差异不在 v6 |

---

## 8. 下一枪要读 / 加计数（按性价比排序）

**A. 只读（0 变量；服务模式 0x48 读）**
1. **x4 快照**：`PA 0x4_16CC3FB0`（f0，0x28 B）+ `0x4_16CC3FD8`（f1）→ 逐项 `x4[0x10]/[0x18]/[0x14]/[0x24/25/26]`。**（最高优先；一枪解释 39）**
2. **同窗读 26 个 nb7c 的落点**：`PD_CTX[6]` = `0x4_15C77550`；flag0 `0x4_15C82338`、flag1 `0x4_15C82340`；s16 `0x4_15C8240C` (1558 B)；u32 `0x4_15C82A24` (3116 B)；block0 头 `0x4_15C823FC`(0x10)；block1 `0x4_15C83C68`；`S+A4`=0x4_15C8947C、`S+78`/`S+98`/state；→ 核 26 个 nb7c→几个 s16≠0x7FFF 格、u32 档。
3. **`S+0xC0` ring 当前槽 / `P_cur`**（`P_cur=0x1_0FDF8998`，`P+0xB0`、`P+0xAC`、`P+0xA8`、`P+0x3188`）→ 上次 fill 的 13 格是否在。
4. 同 boot 读 **`0x1_15C85810`** 的 stage A 区（A/B 值）、`[sp…]` 非可读→跳过。

**B. 加计数站（新包/洞；与 v95cg 冲突需冷启动）**
5. `0x714AE8` 前 **range 入口** 计数（或 `0x714AA8` 命中）→ 得 range 通过率；`0x714AE0` w27-fail 计数 → w27 真实损失；`0x714B64` delta→v6 入口（v95nx 的 dfail 站）、`0x714BE0` t 入口、`0x714C20` t→v6、`0x714C24` pathB → 把 `v6e` 拆开。
6. `0x714BB8` 的 **v6fail 直计**（现在 v6fail 是 `v6e−nb7c` 的差额，不是直计）。
7. **job 入口计数**：`0x37B240`（入口）、`0x849740`（入口）、`0x8BC0D0`（入口）、`0x714670`（入口）、`0x713580`（入口）、`0x714820`（入口）、`0x714A70`（ELEM；=nelem）、`0x714820` 返回 3（count>0xD5C）计数 → 区分「无 job / 有 job 0 元素 / count 门」。
8. **G3 后 w16 五桶 + v6 四桶**（v95nx 已具备；直接跑纯 preview 轮即可）；并加 `w16>150 ∧ v6==0` 的 2D。
9. **state 采样**（gate 时 `state` 或 `s98`；`0x1_15C88FE8`/`S+0x98`）→ 验 H-A（state0 ↔ w16 低）。
10. **`0x37B240` 的 caller 计数**：`0x93A0E0`（视频）/`0x38A5BC`（静照）/`0x842D54`（第二源）→ 定位第二来源身份。

**C. 30p 对照（补空白）**
11. **30p + v95nx**（w16 五桶/v6 四桶/nelem/valid/u32）；**30p + v95sb**（w11/w14/w3/R/u32 hist）；同探针、同姿势。
12. **APS-C 1080p60（SDM13 h1v1 7-wide 原生）** + v95nx（阳性对照；从未测；若 v6 通过率≈30p → h1v1/h1v3 是差源）。

**D. 不要做**
- 不要再用「G3=100 修法」/叠 v6 门 NOP / 改 EEP / 改 SDM 字段；
- 不要在 39 的口径没弄清前，把 17M→39 归因于「G3=150 阈值错」；
- 不要把 30p golden 的 92.2% fail 当「30p 也差」—— 它跟 60p stock 同档，差在 G3 之后。

---

## 9. 未决（○）与证据等级

1. **39 vs w16 直方图**（§7.2）—— **最重要**；H-A/H-B/H-C 三选一未定。
2. **cg60e preview 的 stage B 数**（valid/u32/w11/w14/w3/R）未采；26 nb7c 的后续未知。
3. **w16 的 state0 vs active 分布** 未采；w16×v6 2D 无。
4. **30p 的 valid/u32/w16/v6** 全未测（v95cg 无 sb；v95nx 没跑 30p）。
5. **「第二 caller 0x842D54 的身份」**：0x842920 的功能/上游（0x84371C/0x846254）未定；是否走的同一 PBLM job 路径 ○。
6. **0x8BC0D0 的队列消费/回调 `blr` 位置**未逐条追（只证了 0x8BC390 的登记）；`0x37AF10` 的无 xref 已由 0x16E658D8 表解释。
7. **x4[0x18] 支/state==9 的 0x5C70 死支**：`[sp+0x70]` 恒 5 已核；未直读 x4 快照。
8. **w27 的 `[x1+0x12]` 的语义（v12）**：只看作被比较的 u16；无字段名。
9. **0x380FB0 的二次窗/0x381D90 的 2 face×2 zone 缩放**（0.086–5.71% 是 `v6e` 的通过率，不是 0x380FB0 的 pass）未在本轮重算。
10. **`0x379AE0` 的 stage A**（A/B 的生成）与 4-phase 表公式只在旧 u199/u233 里；本轮只复核读点（`0x15C85810`、`0x37A3FC`）。
11. **「26÷2=13 格→accept=13/Y1」**是 ◇，fill 时点 ○（gate0 §4.4）。
12. **证据级**：门/函数/地址/阈值/字段 = ◆（capstone 复核）；频率 ≈60 job/s 与 range ~50% = ◇；39 的解释 = ○；30p 差异归因 h1v3 = ◇。

---

## 10. 引据（本轮核对的关键文件）

- 静态：`work/compress_pr_app.bin`（V2.7）capstone：`0x37B240–0x37B5E8`、`0x37AF10–0x37B240`、`0x379AE0–0x37AF10`、`0x713580–0x714670`、`0x714670–0x7147C0`、`0x714820–0x714C50`、`0x8A1140–0x8A1198`、`0x8BC0D0–0x8BC2C0`、`0x849740–0x8499D8`、`0x939F40–0x93A1B8`、`0x901130/0x9008F0`。
- 读数：`cg60e_console_h0/h1.json`（w27p 17,165,600 h1；delta 17,162,477→g3p 39→vap39→vcp37→v6e26→patb11→nb7c26）；`cg60e_rec_only_h1.json`（w27p=0）；`cg_read_h1.json`（cg G3=100）；`cg30_console_h1.json`（30p golden）；`g3thr100/nx/eep_v6/hc/v6gate_skip` v95nx JSON（w16 五桶、v6 四桶、valid/u32）。
- 文档：`offline_gate0_recording_20261217.md`（§0/§2/§3/§4/§5/§6）、`offline_v6_quality_20261217.md`（v6 定义/门/✓）、`offline_g3_threshold_20261217.md`（G3/阈值/ w16 桶）、`offline_g3_150_limit_20261217.md`（4 stock-150 windows）、`offline_pd_quality_20261217.md`（stage B/stage C/u32 门）、`offline_s16_magnitude_20261217.md`（s16 公式）、`invalid_s16_deep.md`（invalid/s16 哨兵）、`grid_4119_4113.md`（41×19/13、W/H）、`gate_loss_semantics.md`（门 loss 语义/闭合）、`af_flow_full.md`（AF 全链）、`b2_reassess.md`（SDM 字段/chain）、`pblm_gate_static.md`、`gate_block_deep.md`、`payload_producer.md`、`wraw_source.md`、`chain_master_20261216.md`、`work/s9port/probe/v95cg/{NOTES.md,build_v95cg.py}`、`v95nx/build_v95nx.py`、`v6gate_result_analyze.md`（u240 pair 口径）。
- 备注：u240 pair 口径复核（v95nx）：64-bit 计数器 `ldr x22; add x22,x22,x10,lsl#32; add x22,#1` ⇒ **低 32 位=两 face 合计、高 32 位=仅 face1**；`w27p_0/1` 是真 face0/face1；v95cg 的 7 门是 32-bit 总量桶。`analysis.gate.total` 的旧“双计”数勿用。

---

*本文件只写 `work/round11/offline_function_preview_pd_20261217.md`；未改其它文件；未连相机。*
