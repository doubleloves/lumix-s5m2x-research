# round11 · u277 · 30p 同口径 golden 一枪 —— v95cg（16 站）跑 30p clean 臂：适用性 / 上机计划 / 预注册判读

> 2026-12-17｜u277-30p-golden-plan｜**全程离线**：未连相机、未 `--apply`、未写 NAND/EEPROM；**只写本文件** `work/round11/30p_golden_plan.md`。
> 只读：`work/round11/{cg_probe_plan.md, cg_read_h0.json, cg_read_h1.json, baseline30p_state.md, 30p_vs_fp.md, pb_read_30p.json, drop_read_30p.json, r4_read_30p.json, eep_v6_nx_read_60p_rec.json, v6gate_skip_read_60p_rec.json, v95nx_corrected/, ONCAMPAIGN_20261216.md, g3thr_impact_audit.md, pblm_gate_static.md}`、`work/s9port/probe/v95cg/{README_v95cg.md, NOTES.md, build_v95cg.json, read_v95cg.py, stage_v95cg.py}`、`work/run_802/stage_pkg.py`、`work/ctl/install_resume.py`。
> 地址口径：**file** = `work/compress_pr_app.bin`（V2.7，36,160,000 B）偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。
> **60p cg 窗** = `cg_read_h1.json.analysis.delta`（h1−h0，干净）；**30p golden** = 本计划跑完后的 `cg30_read_h1.json.analysis.delta`（待产出）。
> 证据级：◆ 直读/算术｜◇ 推断｜○ 待证（本轮 golden 待填）。

---

## 0. 一页纸（先看这 20 条）

1. **适用：v95cg 16 站原样可用于 30p，探针代码 / 地址 / 字段 / 判读阈值一律不用改。** 30p 与 60p 是同一份 app（V2.7）同一批代码路径；差别在补丁栈 / 几何，不在探针。
2. **30p 臂补丁组 = `361 A/B → T0 → A0`**。**严禁装 `SDM18+0x8E`、`NOP-1`、`NOP-2`、`g3thr_100`**（旧的 30p clean 正对照配置；u251：g3thr 是**全局**阈值，30p 也会从 150 变 100）。30p 的 G3 阈值是 **stock 150**（pb30 x4：`[0x10]=[0x18]=150`）。
3. **30p 到过 6 个 `0x714Bxx` 门站**（同一函数、同一路径）：30p v95pb 在同一 app 上量到 `w27pass=2,525,076`、`npatB(@0x714C28)=475`、`nb7c(@0x714B7C)=251,479`，guard `0x7149B0`=978、elem `0x714A70`=6.32M → `0x714AE4..0x714C28` 全部在这两个端点之间；**不是 60p 专属路径**。
4. **30p 的 s78 码值**：`s78 = S+0x78 = out+0x80 结果码`（0/1=main，2/3/4/5=other，6=无结果，无 7）。30p 先验（drop30 `out80`）：`[310,105,0,0,23,100,0]` → **main 77.1%（code0 310 / code1 105）、code4 23、code5 100**；**不会有大量 code2**（60p cg 窗是 100% code2）。`s78_h` 是**原始桶**（不是 `+1&7` 掩码）。
5. **30p 的 `g3p` 语义 = 过了 stock 150 阈的个数**（不是 100）；`g3fail = w27p − g3p`。**不要**拿 60p cg 窗（g3thr100，g3p/w27p=99.63%）的 g3fail=0.37% 当 30p「常态」。
6. **两段流程、一次拔电池**：①拔电池冷启动 → 2370 → G1 → 361 A(4) → 361 B(1) → T0(4) → A0(3) → **电源周期**；②2370 → **重装 G1** → v95cg A(8) → B(5) → C(4) → **读 h0** → **电源周期** → 30p FULL 16:9 **29.97p，不预览、AF-C 不半按、广域、目标动、F1.8、录 10 s** → 停止 → 电源周期 → 2370 → **读 h1（--h0）**。**中途不再拔电池**。
7. **每次 power cycle 都清 EL3 写桩** → 第二段开始必须重装 G1（`RESULT: PASS`）；battery removal 会清**全部** DRAM patch/probe/hole（也清 361/T0/A0）。
8. **必须 `--allow-baseline-mismatch`**：30p clean 的 361+T0 baseline 与 60p cg 相同——仅 `t0_63=0xFFFF`（期望 10）一项失配，其它 6 项须全匹配。**绝不要 `--allow-stale`**（新洞必须全 0）；**不要 `--allow-v93b-broken`**。
9. **`--mode 30p` 只改 JSON 的 `mode` 标签**（`read_v95cg.py:615` choices），不改任何判读阈值/公式；h0 / h1 都用 `30p`。**不要与 60p 的 `cg_read_h0/h1.json` 混**（那是 60p cg 窗的差）。
10. **h0 必须立刻读、h1 用 `--h0` 做差**；h0 会带安装窗计数（60p cg 的 h0：y1=133、accept=3241、pick_nn=209、w27p=305,356），**不能用 h1 绝对值**。`e390_delta>0 ∧ y1/e390∈[0.70,1.02] ∧ 无负差` 才标 `CG_WINDOW_CLEAN`。
11. **⚠ clean 阈值是 60p 标定的**：30p 先验 e390≈y1（r4 `s390_ent_n=553` vs gate 544；drop30 Y1=569）→ 30p 的 `y1/e390` 可能接近 1，甚至略 >1.02。若**只因**比值略超 1.02 被 read 标 `CG_WINDOW_DIRTY`（无负差、e390>0），人工看 raw 后再判，不要直接丢窗。
12. **60p cg 窗权威数**（`cg_read_h1.analysis.delta`）：y1=1046, e390=1205, y1/e390=0.868；w27p=484,480 → g3fail 0.37% / vafail 8.43% / vcfail 6.78% / v6fail 23.22% / patb 34.95% / nb7c 26.25%；scan_total=463,774 → skip_score 81.9% / skip_u32 18.1% / accept 0；pick_null 5281 / code5 1095；s16=call=commit=0；state0 100%、s98=3 100%、s78=2 100%、sa4=0 100%。
13. **30p 先验（pb30/drop30，非同窗、20 s 含预览）**：pb30 w27p 2,525,076、patb 475 (0.019% w27p)、nb7c 251,479 (9.96% w27p)、nbb8 87.44%、resid 2.58%；drop30 Y1 569、CALL 288 (50.6%)、main 415 (77.1%)、other 123、D2 108、re-arm 212；r4 `s390_ent_n=553`。
14. **30p golden 的头号目的 = 填 30p 从未测过的四块**：① `g3p/vap/vcp/v6e`（7 门 loss 目前只有 60p 侧的数据）；② `scan/pick/code5/n1a8`（候选级）；③ state/s98/s78/sa4 直方图；④ e390/call/commit/s16 计数。
15. **已可预判（先验，待 golden 证实）**：60p cg 的 **patb 份额 34.95% w27p 比 30p 先验 0.019% 高 ~1.86×10³ 倍**；**nb7c 份额 26.25% vs 9.96% = 2.64×**；但 nb7c 绝对速率 pb30 12.6k/s 与 60p cg 12.7k/s ≈ 1.01×（20 s vs 10 s 窗）——**「入料少」只在份额口径成立，绝对值不一定少**（必须用 golden 同窗确认）。
16. **要区分两个比较口径**：60p cg 窗是「六项 + g3thr100」；30p golden 是「361+T0+A0（stock 150）」。**G3 阈值、SDM18/NOP 都不同** → 比下游门要看 `X/g3p`（过 G3 之后），不要只看 `X/w27p`（会被 G3 份额压扁）。60p stock-150 参照（六项）：`eep_v6_nx` g3fail 92.66% / v6fail 6.91% / patb 0.003% / nb7c 0.120%；`v6gate_skip` g3fail 89.59% / v6fail 9.54% / patb 0.028% / nb7c 0.512%（该轮 NOP 判未生效，仍作 stock-150 参照）。
17. **`read_v95cg` 的 conclusion 是给 60p 候选空窗写的**：30p golden 若 `accept>0 ∧ pick_nn>0 ∧ g3fail≥40%` → conclusion 会报 `CG_GATE_DOM`（**正常 30p 也可能有**；且其 next 文案写死「本栈 g3thr=100」是错的）。**别拿 conclusion 当判据**；看 `[GATE shares]` / `[SCAN]` / `[CAND]` / `[CNT]` 数字。
18. **未装字段恒 0（21 个）**：`dfail, scan_n, u32h_*, rech_*, mainret_*, n10d8_*, found0/1, b3_0/1, code0/1/4`。`dfail=0` 不是「没有 delta 失败」，是**没装**；`scan_n=0` 不是「没扫到」，用 `scan_total=skip_score+skip_u32+accept`。`drop30.s16_n=0` 是 `0x389950` 另一站，**不是** `0x381160` 的 s16 池。
19. **产物另起名，绝不覆盖 60p 证据**：`cg30_stage_{a,b,c}.json`、`cg30_read_h0.json`、`cg30_read_h1.json`、`cg30_*.log`。stage_v95cg 默认 `--out` 是 `v95cg/stage_v95cg.json`（现存 60p 的）→ **务必显式 `--out`**。
20. **会不会给方向**：会——它能直接判「60p cg 窗里为 0 的 accept/s16/call/commit、100% 的 s78=2/state0，在 30p 是否也如此」，并把 7 门 loss 从「只有 60p 一半」补成「30p 同口径全量」。但**不能**给因果，不能把「30p vs 60p」与「361+T0+A0 vs 六项+g3thr100」拆开（要拆需另做 30p+g3thr_100 单变量），也不能解释门内原因（无 w16/v6/v8/u32 hist）。

---

## 1. Q1 — v95cg 在 30p 下是否适用（结论：适用，16/16 站原样，不改包）

### 1.1 结论与依据

- 16 站的地址都取自同一份 app V2.7 的 `file` 偏移；探针没有按模式分支的代码。30p / 60p 的差别在参数与补丁栈（eSM/SDM 几何、G3 阈值等），**不在 `0x714820` 门、`0x389AF0` Y1、`0x389390`、`0x3830A0` 这些函数本身**。
- 30p 已到过这些站点的直接证据（全部来自 30p v95pb，同一 app、同址）：
  - `y1 0x389AF0`：pb30 y1_n=301、drop30 y1_n=569（**同址**）；
  - PBLM 门：pb30 `guard 0x7149B0` n=978 → `elem 0x714A70` nelem=6,319,848 → `w27pass=2,525,076` → `npatB 0x714C28=475` → `valid/nb7c 0x714B7C=251,479`。**`0x714B7C` / `0x714C28` 就是 v95cg 的 nb7c / patb 站（同 file 偏移）**，30p 两者都 >0；`w27p/g3p/vap/vcp/v6e` 都在这条链的两个端点之间（w27pass→...→nb7c/patb），因此也必然被 30p 走到（◇ + 同址直接计数）。
- 30p 到过候选级/计数站的旁证：drop30 有 `out+0x80` 分码 `[310,105,0,0,23,100,0]`（main 415/538）→ `0x380FB0→0x380560→0x3806EC` 候选路径在 30p 跑过；r4 30p `s390_ent_n=553`（`0x389390` 入口，同站）；drop30 `call_n=288`（`0x389BD0` 块，`0x389BE0` 是 `0x389BDC bl 0x3830A0` 的返回点，同一块）；30p CALL=288 ⇒ `0x3830A0` 进入 ⇒ commit 站被走到（计数未测○）；30p main=415 ⇒ `0x381160` 的 s16 池应有调用（未测○，下界 ◇≥415/20 s 窗）。
- **30p 的 `e390` 从未直接测过**（本轮第一次）；r4 的 `s390_ent_n=553` 是 `0x389390` 入口的近似同义站，可作量级先验（◇）。

### 1.2 16 站逐站：30p 到过没有 / 用什么证据 / 30p 期望

| key | file | 30p 到过？（证据） | 30p golden 期望 / 备注 |
|---|---:|---|---|
| y1 | `0x389AF0` | ◆ pb30 301 / drop30 569（同址） | 得到 30p 首份 `st`/`s98`/`s78`/`sa4` 直方图（全部从未测过） |
| w27p | `0x714AE4` | ◇ 同链：30p w27pass=2,525,076>0 | 过 w27 门入口；32-bit 总量（30p 量级 10^6，安全） |
| g3p | `0x714B0C` | ◇ 同链；30p 经 vA/vC→nb7c ⇒ 必过 G3 | **stock 150**（pb30 x4 `[0x10]=[0x18]=150`）；**不是 100** |
| vap | `0x714B34` | ◇ 同链 | 过 `vA<vE` |
| vcp | `0x714B4C` | ◇ 同链 | 过 `vC<v10`（此后的 `vcp = patb + v6e` 恒等式可验） |
| v6e | `0x714B6C` | ◇ 同链 | `v6fail = v6e − nb7c`（v95cg 口径，无 dfail 也成立） |
| nb7c | `0x714B7C` | **◆** 30p v95pb valid=251,479（**同址 0x714B7C**） | 30p 首份 7 门 NB7C 数；先验 9.96% w27p |
| patb | `0x714C28` | **◆** 30p v95pb npatB=475（**同址 0x714C28**） | 先验 0.019% w27p（60p cg=34.95%！） |
| scan | `0x3806EC` | ◇ 30p out80 main 415/other 123 ⇒ 0x380560 路径跑过 | **30p 首次**：skip_score / skip_u32 / accept 三桶 |
| pick | `0x380978` | ◇ 同上（0x380170 返回） | 30p 首次：pick_nn / pick_null |
| code5 | `0x381904` | ◇ 30p out80 code5=100 ⇒ code5 叶被走过 | 30p 首次计数；预期 >0 |
| n1a8 | `0x3811A8` | ◇ code5 入口之一（W03.bit3=0 支） | 首次；看 `n1a8_null == pick_null` 是否成立（60p cg 成立） |
| e390 | `0x389390` | ◆ r4 `s390_ent_n=553`（30p 10s 录） | 30p 首次真 e390；决定 `y1/e390` 标定 |
| call | `0x389BE0` | ◆ drop30 call_n=288（同块 0x389BD0） | 30p 先验 call/y1=50.6% |
| commit | `0x383B40` | ◇ 30p CALL 288 ⇒ 0x3830A0 进入；计数○ | 30p 首次；对比 call（fp 窗 call=commit=143；cg 窗 0） |
| s16 | `0x381160` | ◇ 30p main 415 ⇒ 下界 ≥415（20s 窗）→ 预期 >0；计数○ | **30p 首次**；60p cg 窗=0，是关键对照 |

> 说明：`◇ 同链` = 同函数、同址、必经。30p 的 v95pb 在 gate 内直计了 `geo / guard / elem / be0 / patA / patB / fail1 / fail2 / valid(=nb7c) / score / gate / y1`；r4 有 `s390_ent_n`（= e390 入口）；drop30 有 `call`（0x389BD0 块）。缺的站（`g3p/vap/vcp/v6e/scan/pick/code5/n1a8/commit/s16/` 真 e390）正是本轮 golden 要填的。

### 1.3 要改 / 不要改（清单）

**不改（v95cg 原包直接用）**：cave `0x2900`（872 B）、洞 `0x17800..0x17A00`（512 B、105 字段）、16 站 hook 字、三批 desc（A 8 / B 5 / C 4）、layout、read 阈值/公式、`probe_hash 44e821ab…`、stage 门禁。
**只改调用侧**：
- `read_v95cg.py --mode 30p`（h0、h1 都用；只改 label，见 §1.4）；
- v95cg stage 加 `--allow-baseline-mismatch`（仅 `t0_63` 一项失配，见 §2.5）；
- stage 加 `--out` 新路径（默认会覆盖 60p 的 `v95cg/stage_v95cg.json`，绝不能覆盖）；
- h0/h1/产物用新文件名 `cg30_*`（不覆盖 `cg_read_h0/h1.json`）。
**不要装**：`SDM18+0x8E`（60p 状态机开关）、`NOP-1 @0x37DCE8`、`NOP-2 @0x38969C`、`g3thr_100`（**全局** G3 阈值 150→100，30p 同样吃，u251 §1；会毁掉「30p normal = stock 150」）。
**不要加**：`--allow-stale`、`--allow-v93b-broken`（冷启动后不需要）；不要装 A1 / sdm8c / sdm10_7c。

### 1.4 读侧注意：`--mode 30p` 与 30p 阈值/码值

- `read_v95cg.py` 里 `--mode` 只出现在 argparse choices / `decode(...mode=...)` / 输出 JSON 的 `mode` 字段与打印标题；**没有任何阈值随 mode 变**（`CLEAN_LO/CLEAN_HI=0.70/1.02` 也是全局常量）。
- **G3 阈值**：30p 不装 g3thr_100 → `x4[0x10]=x4[0x18]=150`（pb30 x4 实测 f0/f1 都是 150；`x4[0x24]=1`、`[0x25]=0`、`[0x26]=0` → 无 w11 捷径、路径 A 死、只剩路径 B，与 pblm_gate_static 一致）。`g3p` = `w16>150` 通过数。**不要把 60p cg 的「g3thr=100」写进 30p 判读**。
- **state 依赖的范围门**：`state==0` 时范围门 `7<v8<25`；`state∈1..6` 时 `9<v8<23`（pblm_gate_static §0-4）。v95cg 的 7 门是全窗体合计（不分 state）→ 30p golden 的 gate shares 是「30p state 混合口径」；看 state 直方图才知 active 占比。
- **s78 码值**（`S+0x78` = `out+0x80` 结果码，`s78_h` 是原始桶）：`0/1`=main；`2/3/4/5`=other（2=`0x380560@0x6E5C` 的 `x20==x0` 支，4=低评分/0.533 门，5=无候选/区无效，3=`0x380e5c` 附近）；`6`=无结果（初始化/`D+0x56==0`）；无 7。**30p 先验 drop30 = main 77.1%（code0 310 / code1 105）、code4 23、code5 100；60p cg = code2 1046（100%）。** 若 30p golden 的 `s78_h` 里 2 很大 → 与先验相反，先查窗口/补丁。
- **Y1 直方图掩码**：`s8c_h` 的桶号 = `(S+8C + 1) & 7`（**桶 6 = 值 5**）；`s4c_h`/`s78_h`/`sa4_h` 是原值 `&7`；`st_h` 是 `state & 15`。`sum(s78_h) == y1_n` 必须成立（read 会 warning）。
- **未装字段恒 0（21 个）**：`scan_n, u32h_0..3, rech_0..3, mainret_nn/null, n10d8_nn/null, found0/1, b3_0/1, code0/1/4, dfail`。**恒 0 不等于「没发生」**；`scan_total` 用三桶和，`dfail` 这轮没有。
- **read 的 `next` 文案不适用 30p**：`CG_GATE_DOM` 且 dom=g3fail 时它写「本栈 g3thr=100」——30p 是 stock 150，**别照抄文案**。`CG_GATE_DOM` 本身也不是「病」的判据。

---

## 2. Q2 — 上机步骤（两段；一次拔电池；照 v95fp/v95cg 成熟流程）

### 2.1 两段总览

```
┌─ 第一段：30p clean 补丁栈（DRAM-only；跨电源周期保留） ─────────────────────────
│ 拔电池冷启动(≥5s) → PLAY+AF-ON 开机 2–3s → USB → 04DA:2370
│ → G1 EL3 写桩 (install_resume, RESULT: PASS)
│ → 361 A (4) → 361 B (1) → T0 (4) → A0 (3)
│ → 电源周期（不拔电池）
├─ 第二段：v95cg 三批 + 两读（同一次 boot，除了 h0 后一次电源周期） ────────────
│ → 重进 2370（PLAY+AF-ON）→ 重装 G1（电源周期清了 EL3 桩；RESULT: PASS）
│ → v95cg A (8) → B (5) → C (4)          ← 每批 ARM 后按一次快门/短录 2s → 等 DONE
│ → ★ 立刻 read h0（--snapshot；不要录/不要触发）
│ → 电源周期（不拔电池）
│ → 普通模式：FULL 16:9 29.97p；不预览；AF-C 不半按；广域；目标动；F1.8；录 10 s → 停
│ → 电源周期（不拔电池）
│ → PLAY+AF-ON → 2370 → read h1（--h0 cg30_read_h0.json --out cg30_read_h1.json）
└─ 回滚 = 拔电池（整个实验只此一次拔电池；中途不再拔） ───────────────────────
```

### 2.2 前置条件 / 禁止项（上机前逐条打勾）

- [ ] 上一轮 60p cg 的 probe/patch 状态**无论还在不在** → 第一步永远是**关机拔电池 ≥5 s**（清 DRAM cave 0x2900 / 洞 0x17800 / 补丁 / EL3 桩）。**不拔电池就 stage 会看到 `cave=pkg`/16 站 pkg → 打印「已全部安装，无需再装」→ 实际读到 60p cg 旧计数**（最大的坑，见 §4-1）。
- [ ] 确认服务模式枚举为 `04DA:2370`（`2380/2382` 不是服务模式，重进）。
- [ ] 确认没有把 60p 的 `g3thr_100` / SDM18+0x8E / NOP-1/2 带入（拔电池后它们全清；不要重装）。
- [ ] 确认只装**一个**探针：本 boot 只装 v95cg（与 v95fp/v95nx/v95c9/… 同 cave 0x2900 互斥）。
- [ ] 确认录制设置：**FULL 16:9 29.97p**（不是 60p，不是 4:3），**不预览**，AF-C、广域、目标动、F1.8、录 10 s（与 60p cg 窗同姿势，只换帧率）。
- [ ] 确认预算：干净跑 ~20–35 min（含 1 次拔电池 + 3 次电源周期 + 7 次 stage ARM/触发：361 A/B→T0→A0 共 4 次 + v95cg A/B/C 共 3 次；G1 另装 2 次）；留 45 min，遇异常立即拔电池。

### 2.3 第一段：30p clean 补丁栈 —— 逐条命令 / 期望

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动；PLAY+AF-ON 2–3 s → 插 USB → 04DA:2370

# 1) G1 EL3 写桩（必须 RESULT: PASS；switch 0xFDB5 0x97FF）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
#    期望：slot verify OK / switch now 0xFDB5 0x97FF / RESULT: PASS
#    每步 ARM 后按一次快门 / 短录 2 s 触发；stage_pkg 内部等 DONE 最长 90 s

# 2) 361 批 A / 批 B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A

# 5) 电源周期（不拔电池；DRAM 补丁保留，EL3 桩清）
```

| 步 | 期望 `APPLIED` | 关键回读 / 判据 |
|---|---:|---|
| G1 | — | `RESULT: PASS`，switch `0xFDB5 0x97FF`（stock `0xFC64`） |
| 361 批 A | **4** | `STATUS=0x0`、`SKIPPED=0`；脚本逐字节回读 OK：`0x4_1EAF9F60` 192B、`0x4_1EAF0DD2`=03、`0x4_1EAF3B4C`=c8000000、`0x4_1EAF1438` 44B |
| 361 批 B | **1** | `T0[46]=10`（`0x4_1EAD48C8`=`0a000000`）、`T0[42]=18` |
| T0 | **4** | SDM10 `f0c/o13/f28/o23 = 4/1/4/1`（`0x4_1EAFA002/004/010/012`） |
| A0 | **3** | SDM10 area `0x4_1EAFA008`=6064、`0x4_1EAFA00A`=334、`0x4_1EAFA018`=334 |

> 说明：`stage_pkg.py` **没有** `--wait-done`/`--allow-baseline-mismatch`/`--allow-stale`；它自己等 DONE 90 s。`--flags` 默认 1（写代码目标需要）。
> **绝不在 361/T0/A0 之后加装** SDM18+0x8E / NOP-1 / NOP-2 / g3thr_100（§2.2）。

### 2.4 第二段：v95cg A/B/C + h0 → 30p 录 10 s → h1 —— 逐条命令 / 期望

```bash
# 6) 电源周期之后：PLAY+AF-ON 2–3 s → USB → 04DA:2370
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 7) 重装 G1（电源周期已清 EL3 桩；必须再次 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin

cd work/s9port/probe/v95cg
PY=../../../../.venv-mac/bin/python

# 8) 三批（逐批 --wait-done 60；每批 ARM 后按一次快门/短录 2 s；--out 另起名，别覆盖 60p）
$PY stage_v95cg.py --plan-only
$PY stage_v95cg.py --apply --batch a --wait-done 60 --allow-baseline-mismatch \
    --out <workdir>/work/round11/cg30_stage_a.json
$PY stage_v95cg.py --apply --batch b --wait-done 60 --allow-baseline-mismatch \
    --out <workdir>/work/round11/cg30_stage_b.json
$PY stage_v95cg.py --apply --batch c --wait-done 60 --allow-baseline-mismatch \
    --out <workdir>/work/round11/cg30_stage_c.json

# 9) ★ 立刻读 h0（第一读；不要再录、不要再触发）
$PY read_v95cg.py --apply --mode 30p \
    --snapshot <workdir>/work/round11/cg30_read_h0.json

# 10) 电源周期（不拔电池）→ 普通模式 FULL 16:9 29.97p：
#     不预览；AF-C 不半按；广域；目标动；F1.8；录 10 s → 停止

# 11) 电源周期（不拔电池）→ PLAY+AF-ON → 2370 → 读 h1（--h0 做差）
$PY read_v95cg.py --apply --mode 30p \
    --h0 <workdir>/work/round11/cg30_read_h0.json \
    --out <workdir>/work/round11/cg30_read_h1.json
```

| 步 | 期望 `APPLIED` | 其它必须看到 |
|---|---:|---|
| 重装 G1 | — | `RESULT: PASS`；switch `0xFDB5 0x97FF` |
| v95cg 批 A | **8** | `DONE=0x5A5AA5A5`、`STATUS=0`、`SKIPPED=0`；`cave=pkg`；A 的 7 站=pkg；B/C=stock；**新洞预读全 0**；读取 `baseline`：仅 `t0_63=0xFFFF` 失配、其余 6 项须匹配（见 §2.5） |
| v95cg 批 B | **5** | `DONE`/`STATUS=0`；A+B 共 12 站 pkg；批 B 前新洞非零属正常（同会话批 A 已计数） |
| v95cg 批 C | **4** | `DONE`/`STATUS=0`；16 站全 pkg；`cave=pkg`；读后新洞已读（`hole`） |
| 读 h0 | — | `cave_ok=true`；`raw_sha256` 记下；y1_n/e390_n 会带安装窗计数（非 0 正常，后面做差） |
| 读 h1 | — | `cave_ok=true`；`h0_present=true`；`clean_ok`（或按 §4-7 人工判）；`warnings` 记下 |

#### 2.4.1 触发 / 等待细节

- `--wait-done 60`：脚本打印 `ARM: ARMED` 后，**按一次快门 / 短录 2 s** 触发 EL3 写桩；脚本轮询 `MB_DONE=0x5A5AA5A5`，随后读 `MB_STATUS=0 / MB_APPLIED=N / MB_SKIPPED=0`。
- 看到 `DONE 未触发`：**不要跳到下一批**；可原地重跑同一批（若 live 未变）。
- 看到 `STATUS != 0`、`APPLIED != 期望`、回读 `NEW/EXP/DESC` 有 FAIL：**立即停**，不要继续装后批。
- 三批装完 → **马上读 h0**（不要先电源周期再读、更不要先录）。读 h0 后 → 电源周期 → 录制 → 电源周期 → 读 h1。
- **电源周期/重启不会清 DRAM**（补丁/probe/洞都在）；只有**拔电池**清。**若中途拔电池，前功尽弃**（从 §2.3 重来，重新装 361/T0/A0 + v95cg）。

### 2.5 期望 baseline（`stage_v95cg` 的 baseline 行）

30p clean 臂 = 361 A/B + T0 + A0；与 60p cg 的 baseline 应**完全相同**：

| key | 期望 | 说明 |
|---|---:|---|
| `t0_42` | 18 | 361 留 stock T0[42] |
| `t0_46` | 10 | 361 T0[46]=10 |
| `t0_63` | **0xFFFF (65535)** | 期望值写 10；A+B+T0 变体常为 0xFFFF → **唯一的失配项**，靠 `--allow-baseline-mismatch` 越过 |
| `sdm10_f0c` | 4 | T0 |
| `sdm10_o13` | 1 | T0 |
| `sdm10_f28` | 4 | T0 |
| `sdm10_o23` | 1 | T0 |

- 看到 `baseline: MISMATCH` **且 `bad` 只有 `t0_63`** → 正常，继续（带 `--allow-baseline-mismatch`）。
- 若**还有别的字段** mismatch → **不要继续**：361/T0 没装好或串了 60p 配置（如 g3thr100）；查 stage_a 的 baseline 打印；必要时拔电池重来。

### 2.6 失败 / 异常处置（按 SOP）

| 情况 | 处置 |
|---|---|
| `stage_v95cg` 门禁报「旧包 live」/「cave 未知混合态」/「半装混合态」 | **拔电池冷启动**，从 §2.3 重来（不内嵌旧包恢复） |
| 批 A 后 `cave`/某站不是 pkg | 停；**拔电池**重来（别接着装 B） |
| 批间掉线 / 服务模式时限 | 电源周期 → 2370 → 重装 G1 → 对**未装批**续装；若出现半装 → 拔电池重来 |
| `DONE 未触发` | 重跑同一批；确认按了快门/短录；仍不行 → 拔电池 |
| 读 `cave_ok=false` / `PROBE_BLIND` | 探针没装成；拔电池重来 |
| 读 h1 `warnings` 有负差 / `CG_WINDOW_DIRTY` | 窗口无效（可能 h0/h1 跨 boot 或 h0 读错）；**不要判读**；预算够就重做一轮（从拔电池） |
| 相机黑屏 / 掉线 / 卡死 / 重启 | **立即拔电池**；不重试写桩；按 SOP 恢复 |

- **时间**：干净路径 20–35 min；最坏 45 min + 一次重来。
- **回滚**：拔电池（清 DRAM，无 NAND 写、无持久化）。

### 2.7 产物命名（**不要覆盖 60p 证据**）

| 文件 | 说明 |
|---|---|
| `work/round11/cg30_stage_a.json` / `_b` / `_c` | 三批 stage 结果（`--out` 显式给；**不要用默认** `v95cg/stage_v95cg.json`） |
| `work/round11/cg30_read_h0.json` | 装完三批立刻读的 h0 快照（`--snapshot`） |
| `work/round11/cg30_read_h1.json` | 录 30p 10 s 后的 h1（`--h0` 差窗） |
| `work/round11/cg30_*.log` | 操作台日志（可选，`tee` 存；建议） |

> 现状不可动：`work/round11/cg_read_h0.json`、`cg_read_h1.json`（60p cg 窗）；`work/s9port/probe/v95cg/stage_v95cg.json`（60p stage 记录）；`work/s9port/probe/v95cg/*` 代码。

---

## 3. Q3 — 判读：30p golden vs 60p cg 窗（含「60p 是 30p 的几倍/几成」）

### 3.1 先看：窗口有效性 / 自洽（30 秒）

1. `cave_ok == true`、`verdict` 无 `PROBE_BLIND`；`h0_present == true`。
2. `analysis.delta` 无负值；`e390_n>0`、`y1_n>0`；`y1/e390∈[0.70,1.02]` → `clean_ok=true`（**注意 §4-7 的 30p 标定提示**）。
3. `sum(s78_h) == y1_n`；`sum(s98_h)== y1_n`、`sum(st_h)==y1_n` 等（read 有 warning 就记下）。
4. 门恒等：`g3fail+vafail+vcfail+v6fail+patb+nb7c == w27p`（差 > max(8, 2% w27p) 会 warning）；`vcp−v6e == patb`。
5. `n1a8_null == pick_null`（60p cg 是 5281=5281；若 30p 不等 → bit3=1 支/路径分叉）；`code5 <= pick_null`；`commit <= call`。
6. `verdict.conclusion` 只当标签看（30p 正常可能报 `CG_GATE_DOM`；见 §0-17）。

### 3.2 60p cg 窗：权威数（`cg_read_h1.json.analysis.delta`，◆）

| 量 | 值 | 派生 |
|---|---:|---|
| y1_n | 1046 | |
| e390_n | 1205 | y1/e390 = 0.868 |
| w27p | 484,480 | /e390 = 402.1 |
| g3p | 482,701 | g3p/w27p = **99.63%** |
| vap | 441,857 | |
| vcp | 408,993 | vcp/w27p = 84.42% |
| v6e | 239,660 | v6e/w27p = 49.47% |
| patb | 169,333 | patb/w27p = 34.95% |
| nb7c | 127,154 | nb7c/w27p = 26.25%；nb7c/v6e = 53.06%；nb7c/vcp = 31.09% |
| **loss** | g3fail 1,779 (0.37%) · vafail 40,844 (8.43%) · vcfail 32,864 (6.78%) · v6fail 112,506 (23.22%) · patb 169,333 (34.95%) · nb7c 127,154 (26.25%) | 6 项和 = w27p，diff 0；cross(vcp−v6e−patb)=0 |
| **post-G3（/g3p）** | vafail 8.46% · vcfail 6.81% · v6fail 23.31% · patb 35.08% · nb7c 26.34% | 下游门与 G3 阈值无关的可比口径 |
| scan_total | 463,774 | /e390=384.9；/y1=443.4 |
| skip_score | 379,796 | **81.89%** scan |
| skip_u32 | 83,978 | **18.11%** scan |
| accept | **0** | 0.00% |
| pick_nn / pick_null | 0 / 5281 | pick_null/(nn+null)=100% |
| code5 | 1,095 | code5/pick_null=20.73% |
| n1a8_nn / n1a8_null | 0 / 5281 | n1a8_null/pick_null=100% |
| e390 / call / commit / s16 | 1205 / 0 / 0 / 0 | call/y1=0；s16/e390=0 |
| hist（delta） | `s98=[0,0,0,1046,0,0,0,0]`（全 3）；`sb8=[0,1046,0,…]`（全 1）；`s8c` 桶 6（= 值 5）；`s4c` 桶 0（全 0）；`s78=[0,0,1046,0,…]`（全 2）；`sa4` 桶 0（全 0）；`st=[1046,0,…]`（全 0） | state0 100%、s98=3 100%、s78=2 100%、sa4=0 100% |

> h0（安装窗，不是基线的绝对值）：y1=133、e390=0、scan_total=6384、accept=3241、pick_nn=209、pick_null=57、code5=40、w27p=305,356、s78=[106,3,14,0,4,6,0,0]、state `[110,0,0,0,6,8,0,9,…]` → **必须做差**。

### 3.3 30p 先验（pb30 / drop30；**不同窗**：20 s、含预览 10 s + 录 10 s，仅量级锚）

| 量 | 30p 先验 | 来源 / 备注 |
|---|---:|---|
| y1_n | 301（pb30）/ 569（drop30） | 同 0x389AF0 |
| e390_n | ~553（r4 `s390_ent_n`，10 s 录） | 30p 从未真测 e390 |
| w27p | 2,525,076 | pb30（20 s 窗） |
| patb | 475 → **0.019% w27p** | pb30 |
| nb7c | 251,479 → **9.96% w27p** / 3.98% nelem | pb30 |
| nbcond | 72,151 → 2.857% w27p | pb30 |
| nbb8 | 2,208,005 → 87.44% w27p | pb30；与 w27p−patb−nb7c 差 **resid 65,117 (2.58%)** |
| nw27fail | 98,062（nvrange 2,623,138；nelem 6,319,848） | pb30；nvrange/nelem 41.51% |
| g3p / vap / vcp / v6e | **从未测（○）** | 本轮要填 |
| scan / pick / code5 / n1a8 | **从未测（○）** | 本轮要填 |
| CALL | 288 → 50.6% y1（drop30） | drop30（0x389BD0 块，同义） |
| out80 / s78 | `[310,105,0,0,23,100,0]` → main 415 (77.1%)、other 123 (22.9%)、code4 23、code5 100 | drop30 |
| D2 / re-arm | 108 (19.0%) / 212 (37.3%) | drop30 |
| s98 末 / state 末 / sa4 末 / s78 末 | 3 / 0 / 1 / 1 | drop30 末拍；无直方图 |
| B8 | 1（r4/r5/r6b 直读 `*CD74658=1`） | 预测 `sb8=1`、`s8c` 桶 6（值 5） |
| s16 池（0x381160） | **从未测（○）**；下界 ≥415（20 s 窗，由 main 415 反推 ◇） | **注意：drop30 的 `s16_n=0` 是 0x389950，不是此池** |

> 本轮是 **10 s 纯录**（无预览）；绝对计数预计约为 pb30 20 s（含预览）窗的 ~1/2 量级——**仅作预算/量级用，判读一律用份额**（§3.4 口径）。

### 3.4 对比表（填 `cg30_read_h1.json` 后照此算）

**口径约定**（写死，免得事后挪）：
- 份额：`X/w27p`（read 的 `gate_shares`）、`X/g3p`（**过 G3 之后**，跨 G3 阈值可比）、`X/vcp`、`X/scan_total`、`X/y1`。
- 「60p÷30p」= 同一份额的 `60p值 / 30p值`；>1 表示 60p 份额更高；同时写「30p 是 60p 的几成 = 1/比值」。
- **绝对计数只在同为 10 s 录窗时有意义**（但 60p 帧率 ~2×）；主判据是份额，不是绝对数。

| 指标 | 60p cg 窗（已知） | 30p golden（待填） | 30p 先验锚（非同窗） | 60p÷30p（待填算式） |
|---|---:|---:|---:|---|
| y1_n | 1046 | TBD | 301 / 569 | — |
| e390_n | 1205 | TBD | ~553（r4） | — |
| y1/e390 | 0.868 | TBD | — | — |
| w27p | 484,480 | TBD | 2,525,076（20s） | — |
| w27p/e390 | 402.1 | TBD | — | — |
| g3pass = g3p/w27p | **99.63%** | TBD | — | — |
| g3fail % w27p | 0.37% | TBD | （≤90%；待填） | — |
| vafail % w27p | 8.43% | TBD | （待填） | — |
| vcfail % w27p | 6.78% | TBD | （待填） | — |
| v6fail % w27p | 23.22% | TBD | （待填） | — |
| patb % w27p | **34.95%** | TBD | **0.019%** | **≈1.86×10³×**（先验口径） |
| nb7c % w27p | **26.25%** | TBD | **9.96%** | **≈2.64×**（先验口径） |
| vafail % g3p | 8.46% | TBD | — | — |
| vcfail % g3p | 6.81% | TBD | — | — |
| v6fail % g3p | 23.31% | TBD | — | — |
| patb % g3p | 35.08% | TBD | — | — |
| nb7c % g3p | 26.34% | TBD | — | — |
| nb7c / v6e | 53.06% | TBD | — | — |
| v6fail / v6e | 46.94% | TBD | — | — |
| patb / vcp | 41.40% | TBD | — | — |
| nb7c / vcp | 31.09% | TBD | — | — |
| scan_total | 463,774 | TBD | — | — |
| scan_total / e390 | 384.9 | TBD | — | — |
| skip_score / scan | **81.89%** | TBD | — | — |
| skip_u32 / scan | **18.11%** | TBD | — | — |
| accept（count） / % | **0** / 0% | TBD | — | — |
| pick_nn / pick_null | 0 / 5281 | TBD | — | — |
| code5 | 1095 | TBD | drop30 out80 code5=100 | — |
| code5 / pick_null | 20.73% | TBD | — | — |
| n1a8_null == pick_null? | 是（5281=5281） | TBD | — | — |
| s16_n | **0** | TBD | 未测；◇≥415（20s 窗） | — |
| s16_n / e390 | 0 | TBD | — | — |
| call_n | **0** | TBD | 288（drop30） | — |
| call / y1 | 0% | TBD | 50.6%（drop30） | — |
| commit_n | **0** | TBD | 未测 | — |
| commit / call | — | TBD | — | — |
| state0 share | 100% | TBD | 末拍 0（无直方图） | — |
| state8 share | 0% | TBD | 未测（fp 窗 71.6%） | — |
| s98=3 share | 100% | TBD | 末拍 3 | — |
| s78 main (=0/1) share | **0%**（全 code2） | TBD | **77.1%**（drop30） | — |
| s78=2 share | 100% | TBD | 0（drop30） | — |
| sa4=1 share | 0% | TBD | 末拍 1（drop30/pb30） | — |
| s4c=0 share | 100% | TBD | 未测 | — |
| s8c 桶 6（=值 5） share | 100% | TBD | 预测（B8=1） | — |

**预填的「先验比值」**（pb30/drop30 ≠ 同窗，只作量级先验；等 golden 改写）：

| 比法 | 60p cg | 30p 先验 | 60p÷30p |
|---|---:|---:|---:|
| patb 份额（/w27p） | 34.95% | 0.019% | **~1.86×10³×** |
| nb7c 份额（/w27p） | 26.25% | 9.96% | **~2.64×** |
| nb7c 绝对速率（/s） | 12,715/s（10s） | 12,574/s（20s pb30） | **~1.01×** |
| w27p 绝对速率（/s） | 48,448/s | 126,254/s | **~0.38×**（60p 是 3.8 成） |
| patb 绝对速率（/s） | 16,933/s | 23.75/s | **~713×** |
| call/y1 | 0% | 50.6% | **0×** |
| s78 main share | 0% | 77.1% | **0×** |

### 3.5 该和谁比：60p cg 窗 vs 60p「六项、G3=150」两轮（**很重要**）

30p golden 是 stock 150 + 只 361/T0/A0；60p cg 窗是六项 + g3thr100。**要拆「G3 阈值」与「下游门」**（「六项」= 361 A/B→T0→A0→SDM18+0x8E→NOP-1→NOP-2；与 30p 的 361/T0/A0 差 SDM18/NOP 三项）：

| 指标（% w27p） | 60p cg 窗（六项+g3thr100） | **60p 六项 G3=150 · eep_v6_nx** | **60p 六项 G3=150 · v6gate_skip**¹ | 30p 先验 |
|---|---:|---:|---:|---:|
| g3fail | 0.37 | **92.66** | **89.59** | TBD（预期大） |
| vafail | 8.43 | 0.158 | 0.163 | TBD |
| vcfail | 6.78 | 0.151 | 0.169 | TBD |
| v6fail | 23.22 | 6.91 | 9.54 | TBD |
| patb | 34.95 | 0.0027 | 0.028 | 0.019（pb30） |
| nb7c | 26.25 | 0.120 | 0.512 | 9.96（pb30） |
| *post-G3: v6fail/g3p* | 23.31 | 94.13 | 91.63 | TBD |
| *post-G3: nb7c/g3p* | 26.34 | 1.63 | 4.92 | TBD |

¹ `v6gate_skip` 轮的 v6gate NOP 被 u240 判「未生效/未决矛盾」（v6fail 仍 9.54%），故当 **stock-150 参照**用，不当「v6 已 NOP」用。
`eep_v6_nx` = 六项、G3=150 的基线轮（eep_v6 写没跨电源周期保留，实为基线）。
**读法**：先看 30p `g3pass` 份额；若 <30% 则 30p 下游份额要用 `/g3p` 才和 60p cg 的 `/g3p` 对标。30p golden 的 `g3fail` 主要和上面两个 89.6–92.7% 比，**不要**和 cg 的 0.37% 比（那是 g3thr100 的效果）。

### 3.6 判读树（读 h1 后按此走）

```
0) cave_ok / clean_ok / 无负差 / 恒等式 → 不过就停（§3.1）。
1) [Y1] 状态：
   · s78 main(0/1) 是否回到多数（先验 77.1%）→ 30p「有 main 结果」的直接判据；
     - 若 30p 也几乎全 2/other → 60p cg 的 s78=2 不特殊，别把它当 60p 病。
   · s98 是否 3 主导；s4c 有没有 5 累计；sa4 是否出现 1（先验末拍 1）；
   · state0 是否众数 / state8 多少 → 30p 是否本就 state8 高（这决定「60p fp 的 71.6%」是不是病）。
2) [GATE]：
   · 算 g3pass = g3p/w27p；g3fail 份额 vs 60p stock-150 的 89.6–92.7%；
   · 算 post-G3 五项（/g3p）：vafail / vcfail / v6fail / patb / nb7c；
     60p cg 参考：8.46 / 6.81 / 23.31 / 35.08 / 26.34；
   · 重点看 patb（60p cg 34.95% w27p vs pb30 0.019%）与 nb7c（26.25% vs 9.96%）：
     若 30p golden 的 patb 仍 ~0.02% w27p → 60p cg 的 patb 放大约 3 个数量级（同口径坐实）；
   · 恒等式 diff：若像 pb30 有 ~2.6% 残差 → 记 warning，不硬凑。
3) [SCAN]：
   · skip_score / skip_u32 / accept 的三分比；60p cg = 81.89 / 18.11 / 0。
   · 若 30p accept>0 且 skip_score 明显 <81.9% → 60p cg 的 accept=0 是 60p 特有；
   · 若 30p 也 skip_score≈82%、accept≈0 → 「候选空在 SCAN 级」不是 60p 特有（要改读法）。
4) [CAND]：
   · pick_nn>0 / pick_null；code5；n1a8_null==pick_null？（60p cg 全等）
   · 30p 先验 main 77.1% ⇒ 预期 pick_nn>0；若 30p 也 pick_null 满 → 候选级本身有问题。
5) [CNT]：
   · call/y1：30p 先验 50.6%；60p cg 0。
   · commit/call：60p fp=143/143；cg=0/0；30p 首次。
   · s16_n：60p cg 0；30p 首次；预期 >0（◇）。
```

### 3.7 预注册判据（P1–P7；写成可证伪，事后不挪）

- **P1（窗）**：h1−h0 无负差，`e390_delta>0`；`y1/e390∈[0.70,1.02]`（若只差在 >1.02 且无负差 → 记「标定外/人工可判」）。
- **P2（30p 候选链正常）**：`accept>0`；`pick_nn>0`；`s16_n>0`；`call_n>0`；`s78 main share ≥50%`（先验 77.1%）。若 P2 成立 → 60p cg 的 accept=0/s16=0/call=0/s78=2 是 60p 窗特有。
- **P3（门恒等）**：六段和 == w27p（差 ≤ max(8,2%)）；`vcp−v6e == patb`；`n1a8_null==pick_null`；`code5≤pick_null`。
- **P4（门先验）**：`patb/w27p ≤0.1%`（先验 0.019%）；`nb7c/w27p ∈ [5,15]%`（先验 9.96%）；`v6e≥nb7c`；`g3fail` 是最大单项（≥40% w27p，预期 50–90%）。若不符 → 先查窗口/是否 30p 29.97p/是否装了 g3thr100/是否同场景，再谈「30p 与先验矛盾」。
- **P5（状态）**：state0 是众数（drop30 末拍 0 + main 77%）；若 state8 ≥ 70% → 说明「30p 也 state8 高」，「state8=60p 病」叙事要改。
- **P6（相位）**：s98=3 主导；sa4 出现 1（先验末拍 1）；s4c 可能 0（若出现大量 5 → 30p 也进 5 锁）。
- **P7（计数）**：call/y1∈[30,70]%（先验 50.6%）；commit/call 合理（若 call>0 而 commit=0 → 写 ctx 的 commit 没发生，查 commit 站）；s16_n>0。

---

## 4. Q4 — 30p 用 v95cg 的坑（逐条，按严重度）

1. **⚠ 不拔电池 → 最坏：stage 静默「已安装」并读 60p 旧洞。** 同 cave 0x2900 + 同洞 0x17800：60p cg 刚用同一个 v95cg 包；若 DRAM 还在，`stage_v95cg` 的 live 判定会得到 `cave=pkg` 且 A/B/C 全 pkg → 打印「已全部安装，无需再装」→ 你接着 read 到的就是 60p cg 的洞。**开始前必须拔电池 ≥5 s**（并且确认 60p 的六项补丁、g3thr 也全清）。
2. **⚠ 电源周期 ≠ 回滚**：只清 EL3 桩（switch→0xFC64），**DRAM 补丁/probe/洞都保留**。所以：①第一段后**必须重装 G1** 才能装 v95cg；②第二段后**不要**拔电池（会清 probe/patch，前功尽弃）；③想回滚才拔电池。
3. **⚠ 别装 g3thr_100（全局！）**：u251 已证它把 `x4` 构造器里 f0/f1 两个 G3 阈值都从 150→100（30p 同样吃）。30p clean 就是 stock 150；装了 = 测的是「30p+g3thr100」不是「30p normal」。**同时不要装 SDM18+0x8E / NOP-1 / NOP-2**（60p 臂补丁；30p clean 从不装）。误装 → 拔电池重来。
4. **⚠ `--allow-baseline-mismatch` 要加，但只接受 `t0_63=0xFFFF` 一项失配**：若还有 `t0_42/t0_46/sdm10_*` 失配 → 不要继续（可能 361/T0 没装好或串了 60p 配置）。**不加 `--allow-stale`**（新洞必须全 0；有脏洞 → 拔电池，不是加 flag）；不要 `--allow-v93b-broken`。
5. **⚠ 别用默认 `--out`**：`stage_v95cg.py` 默认把结果写到 `work/s9port/probe/v95cg/stage_v95cg.json`（现存 60p 的）→ 会覆盖 60p 证据。**必须显式 `--out work/round11/cg30_stage_{a,b,c}.json`**；`read --out` / `--snapshot` 用 `cg30_*`，别覆盖 `cg_read_h0/h1.json`。
6. **⚠ `--mode 30p` 只是标签，不是模式切换**：不改阈值、不改字段、不改 clean 判据。h0/h1 都用 `--mode 30p`；不要与 60p 的 h0/h1 文件混（probe_hash 同，但洞值不同）。
7. **⚠ `y1/e390` clean 判据是 60p 标定**（0.70–1.02）：30p 先验 `e390≈y1`（r4 `s390_ent_n=553`；drop30 y1=569）→ 30p 可能 ~0.9–1.1；若只因略超 1.02 报 `CG_WINDOW_DIRTY`（且无负差、e390>0）→ 记录 raw 后人工判，别直接放弃；反之若真有负差/ e390=0 → 窗脏。
8. **⚠ h0 会带安装窗计数**（60p cg h0：y1=133、e390=0、accept=3241、pick_nn=209、w27p=305,356、state 也有值）。**一切判读用 delta**；h0 读后不要录/触发；h1 一定传 `--h0`。`h0` 里 `s78` 等 hist 也是非 0 → 不要看绝对值。
9. **⚠ 未装字段恒 0 = 「没装」不是「没发生」**：`scan_n, u32h_0..3, rech_0..3, mainret_*, n10d8_*, found0/1, b3_0/1, code0/1/4, dfail`。特别是：`dfail=0` 不代表 delta 门没失败；`scan_n=0` 不代表没扫（用 `scan_total=skip_score+skip_u32+accept`）。
10. **⚠ 别把 `drop30.s16_n=0` 当 0x381160 的 s16**：drop 的 s16 站是 `0x389950`（重复帧支）；v95cg 的 s16 是 `0x381160`（`bl 0x37DF60`），30p 从未测过。30p 先验只是「◇ 下界 ≥415/20s」。
11. **⚠ 直方图掩码**：`s8c` 桶号 = `(S+8C+1)&7` → **桶 6 = 值 5**（60p cg 的 `s8c_h_6=1046`）；`s4c/s78/sa4` 原值 `&7`；`st` `&15`。`s78` 是 `out+0x80` 结果码（0/1 main，2–5 other，6 无结果），**不是 main 比例**；60p cg 的 100% 是 code **2**。
12. **⚠ `read_v95cg` 的 conclusion/next 文案为 60p 而写**：30p 正常 → `accept>0` 时 conclusion 会落到 `CG_GATE_DOM`（若 g3fail≥40%）；它会说「本栈 g3thr=100」，**30p 是 150**。`conclusion`、`next` 只当提示，判据看 shares/数字。
13. **⚠ 状态依赖的范围门**：state0 → `7<v8<25`；state1..6 → `9<v8<23`（9/23）。全窗体 gate counts 不按 state 分桶 → 30p golden 若 state hist 混合，`w27p` 的构成是混合口径（`g3p` 等也一样）。先说清楚，别拿 60p cg（state0 100%）的 share 逐位等同。
14. **⚠ `--wait-done 60` 的触发**：ARM 后必须按一次快门/短录 2 s；超时不要跳批；若 live 半装 → 拔电池。**同一 boot 只装一个探针**（与 v95fp/v95nx/v95c9/… 同址互斥）；三批 A→B→C 顺序不能跳（stage 门禁拒绝 B/C 先行）。
15. **⚠ 录制姿势必须与 60p cg 窗同口径**：不预览、AF-C 不半按、广域、目标动、F1.8、录 10 s、29.97p FULL 16:9。若沿用 30p 旧姿势「预览 10 s + 录 10 s」→ 与 60p cg 窗（纯录 10 s）不可比。题头「29.97p」不是 30.00 或 59.94。
16. **⚠ 跨轮绝对数不可直比**：30p pb30/drop30 是 20 s 含预览；本轮 10 s 纯录；帧率也不同（60p ~2×）。**比份额/g3p 分母，不比绝对计数**（除非同窗同秒数）。nelem 轮间差异本来就大（0.5–6.3M）。
17. **⚠ 读数后先看 warnings**：`gate 恒等偏差`、`cross vcp−v6e−patb`、`n1a8_null != pick_null`、`commit > call`、`sum(s78_h)!=y1_n`。30p pb30 有 `resid 2.58%` + `nc2c!=npatB`；v95cg 没有 nc2c 站 → 只有 gate 恒等（若 30p 仍有 ~2.6% 残差，照实记，别硬凑）。

---

## 5. Q5 — 30p golden 能回答什么、不能回答什么、会不会给方向

### 5.1 能回答（一枪填 4 块空白 + 3 个 yes/no）

1. **30p 的「同口径」全量基线**（与 60p cg 同一包、同一 read、同一差窗、同样 10 s 纯录）：`g3p/vap/vcp/v6e` 7 门 loss 划分（30p 从未测）；`scan` skip 比 + `accept`；`pick/code5/n1a8`；`state/s98/sb8/s8c/s4c/s78/sa4` 直方图；`e390/call/commit/s16`。以后每个 60p 轮都可以拿它当锚。
2. **「60p cg 窗里的 0 / 100% / 极低」是否 30p 也这样**：
   - 60p cg：`accept=0`、`pick_nn=0`、`n1a8_nn=0`、`s16=0`、`call=0`、`commit=0`、`s78=2 100%`、`state0 100%`、`g3fail=0.37%`。
   - 30p golden 若给 `accept>0 / pick_nn>0 / s16>0 / call>0 / s78 main` → 这些是 60p 窗特有；
   - 若 30p 也 0 → 那要重新定义「正常 30p」的判据（目前先验说 30p main 77.1%、CALL 50.6% → 更可能前者）。
3. **「60p 的入料差多少」**：同 10 s 窗比 `nb7c` 绝对值 + share；比 `skip_score`/`skip_u32`/`accept` 三分比。先验说 60p 的 **share** 高 2.6×（nb7c）、patb 高 ~1.86×10³×，但**绝对速率** nb7c≈1.01×—— gold 定案。
4. **「哪道门在 60p 被放大」**：把 7 门 loss 同口径铺开（用 `/g3p` 消掉 G3 阈值差）：patb、v6fail、nb7c、vafail、vcfail 谁在 60p 更突出。
5. **候选链是否闭合**：`accept → pick_nn → code5 → n1a8` 在 30p 正常窗是否顺序自洽；`n1a8_null==pick_null` 是否成立（W03.bit3=0 支像 60p）。
6. **状态机正常态**：30p 的 state 分布/state8 占比（一直没有数字）；`s98` 是否 3、有没有 5；`sa4` 是否 1 → 直接判「60p fp 的 state8 71.6%、s78=5 100%」是否属正常范围。
7. **`s16` / `commit` 首次落地**：60p cg 两个都是 0；30p golden 若 s16>0、commit≈call → 就能说「60p cg 窗在 s16 之前就断了」。

### 5.2 不能回答

1. **因果**：单窗观察、无干预、无随机化；只能给「60p cg 窗 vs 30p clean 窗」的差异，不能证明哪个差异「导致」60p 不合焦。
2. **「30p 帧率 vs 60p 帧率」的净效应**：30p golden 是「361+T0+A0（stock 150）」，60p cg 是「六项 + g3thr100」；G3 阈值、SDM18+0x8E、NOP-1/2 全不同。别把「30p vs 60p」写成因果。**要拆 G3 阈值**：另做 30p+g3thr_100 单变量；**要拆 SDM18/NOP**：本轮没做。
3. **门内原因**：无 `w16` 5 桶、`v6` 4 桶、`v8` 17 桶、`u32` 4 档 hist、`record+0xC` hist → 只能知道「哪个门 loss 份额大」，不能知道「v6 为什么 nonzero / w16 为什么不够 / u32 为什么 invalid」。无 `dfail`、无 `W03.bit3` 直采、无 `mainret/n10d8/found`、无 candidate table count。
4. **时序/行为**：无 D0 环、无 S74/B0/D0/S38/S3C/S30、无 state 转移计数、无每帧序列、无行为测量 → 不能解释「抽两下就停」、不能判「合焦质量」；「30p 正常」仍只是口述 + 一次窗。
5. **重复性**：一轮、一个窗；没有 N 次重复 → 不能给「常态范围」；只能说「这一轮同口径 golden」。
6. **eSM/T0/SDM 几何与模式**：没读 `exit`/eSM/SDM；不能把差异归因「SDM1 h1v1 vs SDM10/18」。
7. **`s16` 值的分布/有效性**：只有次数，没有 s16 值本身（`0x7FFF` 还是有效值）→ 不能判「s16 链是否只是 call 了但值无效」。
8. **不能当 30p 已验收**：行为还是用户口述；没有视频/对焦质量测量。

### 5.3 会不会给方向？——会，方向预判（等数据）

- **最可能的落点**：30p golden 会显示 30p 的 `accept>0`、`pick_nn>0`、`s16>0`、`s78∈{0,1}` main 为主、`call>0`；而 60p cg 窗这些全是 0/other。⇒ **方向 = 60p 的「候选产出/入料」侧**（PBLM 门：pathB 35%、v6fail 23%、nb7c 26%；或 SCAN 前的 s16/record 质量），**不是** state 机或 CALL 门本身。
- **若 30p 的 7 门 loss 形状与 60p 六项 G3=150 轮（89.6–92.7% g3fail）相同** → 「G3 阈 150 对 30p 也是大杀器」；那么 60p cg 的 g3fail 0.37% 只是 g3thr100 的直接效果，**不能当 60p 病灶**。真正 60p 特有要去看 **post-G3** 的 v6fail/patb/nb7c 以及 `scan` 的 skip_score。
- **若 30p 的 `accept>0` 但 `skip_score` 也 ~80%** → 「skip_score 高」不是 60p 特有，不能拿它当病灶；要看 `accept` 和 pick 等下游。
- **若 30p 的 `patb` 真 ~0.02% w27p 而 60p cg 34.95%** → 同口径坐实「60p 的 pathB 命中率被放大 3 个数量级」→ 下一枪往 pathB/delta（0x714Bxx 的 t 内层/V8）挖。
- **若 30p 的 `s16` 也是 0** → 「s16=0」不具区分力，得改读法（30p 正常也 0 → 不是 60p 病灶）。
- **若 30p 的 state8 也高** → 「state8=病」叙事要改；「正常 30p」也可能 state8 高。
- 这枪**不会**直接给出「修哪个字节」；它给的是「同口径差异表 + 哪几项 60p 异常」，然后才把下一枪定到 `pathB/v6fail/w16/u32` 或 `s16/record+0xC`。

---

## 6. 证据来源 / 复算 / 未定

### 6.1 证据来源（本轮只读）

- 60p cg 窗：`work/round11/cg_read_h1.json`（`analysis.delta`）、`cg_read_h0.json`；`cg_probe_plan.md`；`work/s9port/probe/v95cg/{build_v95cg.json, README_v95cg.md, NOTES.md, read_v95cg.py, stage_v95cg.py}`。
- 30p 先验：`work/round11/{pb_read_30p.json, drop_read_30p.json, r4_read_30p.json, r5read_30p_clean.json, r6b_read_30p.json}`；`baseline30p_state.md`（u246）；`30p_vs_fp.md`（u273）。
- 60p 同阈参照：`work/round11/v95nx_corrected/{eep_v6_nx_read_60p_rec_corrected.json, v6gate_skip_read_60p_rec_corrected.json, g3thr100_read_60p_rec_corrected.json}`（u249 修正：`*_0`=total/`*_1`=face1，`w27p` per-face）。
- 流程/安全：`work/round11/ONCAMPAIGN_20261216.md` §1.1–1.5；`work/round11/pb_probe_plan.md` §3.4；`work/round11/g3thr_impact_audit.md`（u251）；`work/round11/pblm_gate_static.md`（u207）。

### 6.2 复算（读后可直接粘）

```python
import json
c = json.load(open('work/round11/cg_read_h1.json'))['analysis']       # 60p cg 窗
g = json.load(open('work/round11/cg30_read_h1.json'))['analysis']     # 30p golden（待产出）

def brief(a, tag):
    G, P = a['gate'], a['gate_parts']; w = G['w27p']
    print(tag, 'y1', a['y1_n'], 'e390', a['e390_n'], 'y1/e390', a['ratios']['y1_over_e390'])
    print('  gate %w27p:', {k: round(100*v/w, 3) for k, v in P.items()})
    print('  g3pass %:', round(100*G['g3p']/w, 2), ' post-G3:',
          {k: round(100*P[k]/G['g3p'], 2) for k in ('vafail','vcfail','v6fail','patb','nb7c')})
    print('  scan total', a['scan_total'], 'skip_score%', round(100*a['skip_score']/a['scan_total'], 2),
          'skip_u32%', round(100*a['skip_u32']/a['scan_total'], 2), 'accept', a['accept'])
    print('  pick_nn', a['pick_nn'], 'pick_null', a['pick_null'], 'code5', a['code5'],
          's16', a['s16_n'], 'call', a['call_n'], 'commit', a['commit_n'])
    print('  st', a['hist']['st'], 's98', a['hist']['s98'], 's78', a['hist']['s78'], 'sa4', a['hist']['sa4'])
brief(c, '60p_cg')
brief(g, '30p_golden')
```

### 6.3 未定 / 待本轮填

- 30p `g3p/vap/vcp/v6e`（7 门只差这四个）→ 决定 30p 的 `g3fail` / `vafail` / `vcfail` / `v6fail`，以及 `post-G3` 的 patb/nb7c 是否可和 60p cg 比。
- 30p `scan_total/skip_score/skip_u32/accept` → 「60p 的 82% skip_score + accept=0」是不是 30p 也有。
- 30p `e390_n`、`call_n`、`commit_n`、`s16_n` → 第一次有 30p 的值。
- 30p `state/s98/sb8/s8c/s4c/sa4/s78` 直方图 → `state8`、`s98=5` 是否正常态。
- 30p `s78` 直方图 → main 是否 77% 量级。

*（本文件只写 `work/round11/30p_golden_plan.md`；未连相机、未 `--apply`、未写 NAND/EEPROM；未改其它文档/代码/数据。）*
