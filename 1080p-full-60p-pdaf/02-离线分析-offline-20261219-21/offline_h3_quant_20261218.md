# round11 · offline：H3「last-write-wins＝最后一整块全 invalid」量级复核 · sbfn_n=0 · nb7c→valid

> 2026-12-18 08:25–08:50｜子代理 `h3-lastwrite-quant`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM/DRAM；**只新建本文件** `work/round11/offline_h3_quant_20261218.md`，未改任何其它文件。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`，capstone 5.0.7）。数据：`sb_console_h1.json` / `sb_console_h0.raw`、`v95nx_corrected/*.json`、`nx60_*_h1.json`、`pdmulti_60p_a1rt.txt`、`pdmulti_60p_rt.txt`、`v95sb/build_v95sb.json`、`v95cg/build_v95cg.json`、`pdctx60_*.raw`、`cg60e_*_h1.json`、`s16_read_60p_rec.json`。
> 地址口径：**file** = 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`block0=PD_CTX[slot]+0xAEAC`、`block1=PD_CTX[slot]+0xC718`；`R` 低字节=recval（**本窗 R=0=face0、R=2=face1**，来自 recval0=0/recval1=2）。
> 证据级：**◆** 逐指令/JSON 直读/纯算术｜**◇** 控制流+读数自洽的强推断｜**○** 缺 live / 未证。
> 引据（只读）：`offline_stageb_invalid_20261218.md`、`offline_coldhot_status_20261218.md`、`offline_accept_diff_20261218.md`、`offline_fill_observability_20261218.md`、`offline_block1_source_20261217.md`、`offline_main1_vs_main2_20261217.md`、`offline_gate0_recording_20261217.md`、`daily_20261217_console_noprobe.md`、`v95sb/{README_v95sb.md,NOTES.md}`、`v95sb/build_v95sb.json`、`v95nx_corrected/summary.json`。

---

## 0. 一页纸（◆/◇/○）

### A. H3 量级（§1；结论先说）

1. **◆ 块/面账**：`sbblk_n=338`；按 R 拆 face——`R=0` 131,651 = **169×779 整**（face0 每块 ROI 满 779）；`R=2` 131,071 = 168×779+199（**face1 少 580 格**；平均 775.6/块）。全窗 262,722 evals = 338×777.28。`Σw11=78,975` → **nb7c 等价 234.2/块**（`Σw11` 就是同窗 plane0 有效 phase 总数，sb 包没装 gate 站）。
2. **◆ 边际矩**：`w11` hist `[203470,43011,13211,2578,452]`，mean=0.300603，Var=0.390332。二项零假设（4 phase iid，p=0.075151）Var=0.278012 → **实测方差是二项的 1.404×，ICC_phase≈0.135**。⇒「4 phase 独立」已被数据自己否掉（有聚簇）。
3. **◆ 若仍按独立格**：`(0.9232)^779 = 9.18e−28`/block（338 块期望 3.1e−25）；按 w11 边际更小：face0 全 w11=0 → `0.7745^779 = 3.4e−87`，face1 全 w11≤1 → `0.9375^779 = 2.6e−22`。⚠ 题面 `0.839` 是“w11==0 占 invalid 的份额”（203470/242543），不是占 eval；占 eval 是 **0.7745**（真值更小）。**在独立假设下 H3 荒谬。**
4. **◆ 但 pooled 边际 + 总数完全不识别 per-block 分布**：满足全部边际（w11 hist、R 面额、总数）的分配里，all-invalid block 数可以取 **0**（例：237 块×60 + 101 块×59）到 **311/338（92%）**（构造：a=n0_≥2=462 → V0=4400、V1=15779，z0=163、z1=148）。per-block valid 方差的非参界只有 **0 ≤ Var(Y_b) ≤ 59.70×(779−59.70)=4.29×10⁴（sd≤207）**——下界 0，没有可用的估计。**要估计 per-block 方差，必须采 per-block 计数**。
5. **◇（模型外推，非事实）** 把测得的 phase 级 ICC 0.135 当作 block 级 ICC 代入 β-binomial（n=779, p=1−invalid）→ 混合 p=.0768 时 **P(全 invalid)=8.8%，期望 ~30/338 块**；ρ=0.047 时 E=1，ρ=0.01 时 E≈1.6e−5。**按 face 拆**（a=n0_≥2∈[0,16241] 未识别 ⇒ V0=3938+a、V1=16241−a）：ρ=.135 下 face0 的 P0∈[0.75%,39%]（E 1.3–66/169），face1 的 P0∈[1.9%,100%]（E 3.3–169）；**a 取满区间两端都远非零**（对 face0 最不利的 a=16241 也有 E≥1.3 块）。
   ⇒ **若聚簇一路扩到 block 级，H3 量级完全合理（两面都不难）；若聚簇只在 cell 内 4 phase 局部，H3 仍 ~10⁻²⁷。现有数据不能区分。**
6. **◇ 结论**：**H3 在“数量级”上不能被边际否掉（“0.9232^779≈0”的独立论据无效，因为独立性已被 w11 过散否掉）；但它也未被边际“支持”到任何定量概率**。裁决只能靠 per-block 计数（§5）。另：a1rt 要“两块都全 invalid”（record T1/T2 全 0x00FF、accept=0）：若两面共享同一 block 级 latent，这≈“这一块死”；若两面独立，概率要相乘（◇ 无数据区分）。
7. **○ 盲点**：a1rt 的 **block1 s16 未读**（`offline_stageb_invalid` §4.2 写“779×2 全 0x7FFF”，§6.2 又说“a1rt 只读了 block0”——口径自相矛盾）。H3 的“两块都 invalid”前提还缺一半；下一枪必须同读 block1。

### B. sbfn_n=0（§2）

8. **◆ 不是 hook 编码/选址问题**：7 个 `hook_word` 解码后全部精确跳到各自 stub VA（含 `sbfn 0x17f22421 @0x379AF4 → 0x11ca38b78`）；SBFN 回跳 `0x379af8` 正确。全镜像扫：进入 `0x379AE0..0x379B20` 的**直接 BL 只有 1 条 = `0x37B02C`（cold 路径）**；0x379AE0/0x379AF4 的 64-bit 指针 0 条、ADRP+ADD 0 条；`0x379AE0→0x379AF4` 是直线 prologue 无分支 ⇒ **每次 0x379AE0 必过 0x379AF4**（装了就会>0）。**“0x379AF4 是别名入口”不成立。**
9. **◆ sbfn=0 的真因 = 15:19 这次 boot 只装了 v95sb 批 A+B，批 C 未装**（`daily_20261217_console_noprobe.md` 第 25 行「sb_console_h0/h1 … 15:19 60p + v95sb A+B」；`offline_block1_source` §2.2「v95sb A+B（C 未装：sbfn_n=0）」；`offline_redteam`：「`SB_ENTRY_MISMATCH` 是批 C 未装的判据假阳性」；13:4x 首次装 C 后相机崩、未读数）。`read_v95sb.py:219` 的 `SB_ENTRY_MISMATCH` 就是这条已知缺口。**不影响 A/B 六站计数可信度。**
10. **◆ 其余计数自洽（16/16 checks true）**：eval=inv+valid；mask 和=eval；u32 三档+inv=eval；w11/w14/w3/w6/R 直方图和=eval；Σw11/Σw14/Σw3/ΣR 与直方图加权和一致；scanh 四桶和=413,982；R 面额 169×779 精确。**6 站读数可照用**。唯一损失：不能做 `eval/fn`、`blk/fn` 入口对账；但 `sbblk_n=338>0` 本身即证 0x379AE0 走过（只有 cold 路径会 BL 它）⇒ **“cold 已发生”不靠 sbfn 也成立**。

### C. nb7c→valid（§3；**含一处对前表的更正**）

11. **◆ 更正（重要）**：`v95nx_corrected` 的 pair-fix 规则是 `fields.nb7c_0 = total(=face0+face1)`、`nb7c_1 = face1` ⇒ face0=total−face1。
    `offline_stageb_invalid` §4.2 表里把 **nb7c_0+nb7c_1** 当 total 用了（=total+face1，≈双计）：**nx60_prev 真值 345,936，不是 669,604**；nx60_goodprev **862,229**（非 1,567,959）；nx60_goodfill **933,396**（非 1,640,184）；g3thr100 **70,414**（非 107,725）；v6gate 2,537（非 4,683）；hc 2,898（非 5,650）；eep 676（非 1,340）；nx 101（非 198）。**该表整列都偏大。**
12. **◆ 订正后 valid/nb7c 才稳定**：正常（G3=150）窗 **0.21–0.29**（加权 **0.233**；g3thr100=0.452 是 G3=100 放宽门的另一配置，不正比）。sb 窗同窗 `20179/Σw11=0.2555`。且 sb 的 `Σw11/779=234.2/块`、valid/块=59.8 → 与 **nx60_prev（236.6/块、58.6）几乎重合** ⇒ **v95sb 是 nx60_prev 同型的一窗，互相验证**。
13. **◆ a1rt 应产 ≈8.8 万**：`nb7c=377,619（行228）/377,791（REC 起点行229）` ×0.233 → **87.8k–87.9k**（正常窗比值范围 0.209–0.289 → **7.9万–10.9万**；密度法 94–96k）。**「~28k」是误把 nb7c 当 eval**（377,619×7.68%=28.4k；sb 里 nb7c/eval=0.3006，应 ×0.2555）——**正确数量级 ~8–10 万**。全文件 623,556 → **~14.5 万**（13–16 万）。
14. **◆ 偏差**：实测 0 vs 期望 7.9–10.9 万 → 缺口 **≥7.9 万格（约 10⁵ 倍）**；按二项模型 p=.0768、eval≈1.14M，P(0)≈10⁻³⁹⁷⁰⁰（≈308σ）。**0 不是“数据差”能解释**（方向同 stageb §4.2，量级是它的 ~3× —— 因为 nb7c 用了订正值）。

### D. H3 的另一种形式 / 旧例 / s16 表读回（§4）

15. **◆ 没有同窗旧例**：只有 v95sb 采过 `sb_valid_n`，而它没有 s16 表读回；旧探针（v95nx / v95pb / v95s16…）有 valid 或 s16，但**从未同窗读回整表**。⇒「`sb_valid_n>0` 且最终表全 0x7FFF」**无旧例可引（○）**。
16. **◆ 仅有的 s16 表直读**：`pdctx60_block0/1.raw`（16:04 快照，96 B=头 0x10+前 40 格）——**block0 前 40 全 0x7FFF；block1 前 40 = 39×0x7FFF + s16[21]=−1109**（不是全 invalid）。`v95s16` 另有 953 个候选 s16 采样（全 face1、无 7fff、|s16|≈11xx）。→ 旧数据只见过 **block0 全 invalid / block1 有 valid 的不对称**，没见过“两块同时全 invalid 而 valid 写计数>0”。
17. **◇ 唯一“valid→后来 invalid”的观察级旧例 = cg60e**：同 boot 同配置，22:36 #1 `accept=5460=13×420`（13 个 filled 格）→ 22:39 #2 `accept=0、skip_score 81,674=100%`，两窗 `w27p=0`（录窗内无 gate）。⇒ 两窗之间 preview 的一次新 fill 把表从 13 个 valid 格变成 0；`offline_main1_vs_main2` 首选解释=同槽被 0x37C400 重新 fill 成全 invalid。**只有 accept 侧、无 sb_valid_n / 表直读** → 是“覆盖”机制的旁证，不是 H3 的直接证据。
18. **◇ sb 窗自身**：`sb_valid_n=20179>0` 且 `scanh_le3c=42,602`（10.3% of 413,982）>0 ⇒ 窗内有 filled record 被 scan 看到（不是全 invalid 表）；但没时序，不能据以判末态。

### E. next（§5）

19. **下一枪（分 3 段差 h0→h1（REC 末=行720）→h2（行2199），不要只取全文件累计）**：
    `0x37AF4C` status[0] 直方图（cold/hot；0 才 cold）｜`0x379AF4` sbfn（**批 C 真装**，或 `0x37B02C` sb_call）｜`0x37A3FC` sbblk + **每块 valid 增量 → `sb_zblk_n`（0-valid 块数）、`sb_tailz`（末尾连续 0-valid 块数）**｜`0x37AB80` S16V / `0x37A7EC` S16I｜`0x37C400` FILL、`0x37C97C` **FILLV**｜可选 `0x37DC58/0x37DCD4/0x37DD24`｜同 boot **读回 block0+block1** 的 779 s16、u32、flags、ROI、两 record 表。
20. **◆ H3 预注册判据**：`cold>0 ∧ sb_eval>0 ∧ sb_valid_n>0 ∧ sb_zblk_n>0 ∧ sb_tailz≥2 ∧ 末表(block0+block1) n_valid=0 ∧ FILLV=0` → **H3 ✓**（最后一张表两块皆全 invalid；早先 valid 被覆盖）。`sb_zblk_n=0`（窗内没有任何 0-valid 块）或 `sb_tailz=0`（末块有 valid）→ **H3 ✗**。`sb_valid_n=0` → H2/H1；`FILLV>0 ∧ accept=0` → 不是 H3（槽/ROI/scan）。

---

## 1. H3 量级：逐项算术

### 1.1 块/面口径（◆，直读 `sb_console_h1.json`）

| 量 | 值 | 说明 |
|---|---:|---|
| sb_eval_n | 262,722 | = sb_inv_n 242,543 + sb_valid_n 20,179 |
| sbblk_n | 338 | `0x37A3FC` face×block 入口；若每 cold 两 face 都开 → **169 次 cold 完成**（16:04 快照 flag0=flag1=1；本窗 flags 未读 ○） |
| eval / sbblk | 777.28 | 见下：338×779=263,302，差 **580** |
| R=0（face0）evals | **131,651** | = **169×779**（整）→ face0 每块 ROI 满 779 |
| R=2（face1）evals | **131,071** | = 168×779 + **199**（少 580；平均 775.6/块） |
| Σw11 | 78,975 | = 全部 eval 的 plane0 有效 phase 数；**nb7c 的同窗等价**（sb 没装 gate 站，◇） |
| nb7c 等价/块 | 234.2 | 78975/(262722/779) |

- `R` 只有 0/2（`sb_r_h=[131651,0,131071,…]`，`ΣR=262,142=2×131,071`）→ 与 `recval0=0 / recval1=2` 一致 ⇒ R 就是 face 号。
- **580 格缺口**（face1 比 169×779 少）尚未解释：可能是 face1 的 ROI 偶有缩小（block1 头 +5..+8 的 W/H 不是恒 41×19），也可能是某条路径绕过 0x37A7AC。**“每块 779 格”只是近似**（平均 777.28）。量级影响 ≤0.44%，但下一枪应带 per-block eval 增量来确认（§5）。
- **可推出的恒等式（◆）**：全部 valid = h≥2 + n0_1（w11≥2 必 valid；w11==1 仅 R=0 才 valid）⇒ `n0_1 = 20,179 − 16,241 = 3,938`。且 `h1 − n0_1 = 43,011−3,938 = 39,073` **逐位等于** c3（w11==1∧R≠0）桶。⇒ **face0 的 w11=1 有效格恰 3,938**（不是假设）；`V0=3938+a`、`V1=16241−a`（a=n0_≥2∈[0,16241] 未识别）⇒ **V0≥3,938（≥19.5% of valid）**。

### 1.2 边际矩 & 独立零假设（◆）

`w11` hist `[203470, 43011, 13211, 2578, 452]`（和 262,722）：

- mean = 78,975/262,722 = **0.300603**；E[w11²]=0.480694；**Var=0.390332**。
- 二项零假设：p=mean/4=**0.075151**，Var_bin=4p(1−p)=**0.278012** → **方差比 1.4040**。
- ICC（4-phase 交换性）：(Var/Var_bin−1)/(4−1)=**0.1347**。
- 独立格近似（P(invalid)=0.9232，整块 779 格）：**9.18e−28/块**，338 块 E=3.1e−25。
- 用 w11 边际：face0 全 w11=0 → `0.77447^779`=**3.42e−87**；face1 全 w11≤1 → `0.93818^779`=**2.58e−22**。
- 题面 `(0.839)^779`：0.839=203,470/242,543 是 **“w11==0 占 invalid”**，不是占 eval；0.839^779=3.7e−60，正确占 eval 的 0.7745^779=3.4e−87。都约等于 0——但**用的 p 应是 0.7745**。
- 另一读法（`w3==0`）：sb 里 w3_h_0=w11_h_0=203,470（逐位相等，见 stageb §0-7）→ 没有额外条件；H3 只剩 w11 一条轴。

### 1.3 边际能不能给 per-block 方差？——不能（只可识别出一个极松的界）

设 `Y_b` = block b 的 valid 数，`μ=E[Y]=20,179/338=59.70`。**只用边际 + 总数**：

1. **非参上界**：`Var(Y_b) ≤ μ(779−μ)=42,943`（sd ≤ 207.2；两点分布：26 块≈满 + 312 块 0 时取到）。**下界 0**（每块 59–60）。→ 界是 `[0, 4.3×10⁴]`，**没有信息量**。
2. **构造两端**（都满足 w11 hist 与 R 面额）：
   - **0 个 all-invalid 块**：237 块×60 + 101 块×59 = 20,179（每块都有 valid）。
   - **311/338 个 all-invalid 块**（92%）：取 a=n0_≥2=462 ⇒ V0=4,400、V1=15,779；z0=163、z1=148；其余 27 块装下全部 20,179 valid（face0: 6 块/4,400；face1: 21 块/15,779，含 580 格 ROI 缩水）。
   ⇒ **仅看 pooled 分布，z（0-valid 块数）可以是 0 到 311 的任何值** —— 不可识别。
3. **w11 方差的界**：由全方差律 `Var(w11)=E[Var(w11|b)]+Var(E[w11|b])` ⇒ `Var(μ_b^w11) ≤ 0.3903`。若假设 `q` 比例的 block 是“全 w11=0 死块”：`μ²q/(1−q) ≤ Var` ⇒ q≤0.812；比计数界 `q ≤ h0/(338×779)=0.773` 还松。**只是“不能排除 77% 块死”的弱上界，不是估计。**
4. **零假设检验做不了**：没有 per-block 计数就没有 block 级方差/ICC 的估计；现有 w11 hist 的过散（1.40×）是**cell 内 4 phase** 尺度，**不能外推**到 block 尺度。**要什么数据**：per-block valid 计数直方图（至少“0-valid 块数”+“块 valid 均值/方差”），见 §5。

### 1.4 若要给“H3 量级”一个数量级：把 ICC 当 block 级（◇，模型外推）

β-binomial 近似（每块 n=779，block 级 latent p，ICC=ρ），p=20,179/262,722=0.0768：

| ρ（block 级） | P(一块全 invalid) | E[#all-invalid/338] |
|---:|---:|---:|
| 0.01 | 4.6e−8 | ~1.6e−5 |
| 0.02 | 2.0e−5 | 0.007 |
| 0.047 | 2.96e−3 | **1.0** |
| 0.05 | 3.89e−3 | 1.3 |
| **0.135（=实测 phase 级 ICC）** | **8.79e−2** | **29.7** |
| 0.18 | 0.156 | 52.8 |

- **按 face 拆**（a=n0_≥2∈[0,16241] 未识别；V0=3938+a、V1=16241−a；β-binomial ρ=.135，n=779）：
  `a=0`：face0 p=.0299 → P0=.390（E=65.9/169）；face1 p=.1239 → P0=.0194（E=3.3）。
  `a=8120`：face0 p=.0916 → P0=.0548（E=9.3）；face1 p=.0620 → P0=.141（E=23.8）。
  `a=16241`：face0 p=.1533 → P0=.00747（E=1.26）；face1 p=0 → P0=1（169）。
  ⇒ **对 face0 最不利的 a=16241，face0 全 invalid 的期望仍有 1.26 块/169**；**在 block 级 ICC=.135 的模型里，无论 a 取何值 H3 都“量级合理”**。若 ρ≈0（只 cell 内聚簇），两端都掉到 ~10⁻²² 以下。
- 若问的是「一个 block 的 **w11 全 0**」（face0 的 all-invalid 形式）：独立 w11 边际 `0.7745^779=3.4e−87`；把 pooled 边际套 β-binomial（ρ=.135, p(w11≥1)=.2255, n=779）→ **P0=7.0e−4**（E=0.12/169 块）——同样从“不可能”变成“~0.1 块量级”，仍完全取决于 block 级 ρ。
- a1rt 还要求 **block0 与 block1 同时全 invalid**（T1/T2 全 0x00FF、accept=0）：上表是“单块”边际；两面若共享同一 block 级 latent → ≈ 单块 P0；若两面独立 → 概率相乘（◇ 无数据）。**现有数据无法在两种聚簇尺度间裁决**。

---

## 2. sbfn_n=0 之谜：不是 hook 问题，是批 C 没装

### 2.1 静态核验（◆）

- **7 个 hook_word 全部解码正确**（capstone，按 site VA 解 `b` 目标）：sbinv `0x17f22055→0x11ca38900`；sbinvbr `…a4→0x11ca38a64`；sbvalid `…e9→0x11ca38a88`；sbu32 `…d0→0x11ca38aac`；sbblk `…bd→0x11ca38af0`；scanh `…09→0x11ca38b14`；**sbfn `0x17f22421→0x11ca38b78`**。SBFN stub 尾：`mov x24,x1` → `b 0x11cdafaf8`（=0x379af8，stock 下一条）✓。
- **唯一入口**：全镜像扫（4B 对齐）进入 `0x379AE0..0x379B20` 的直接分支：**只有 1 条 BL，`0x11cdb102c`→`0x11cdafae0`（file 0x37B02C，cold 路径）**。64-bit 字面量指向该区间：**0 条**；ADRP+ADD 拼出 `0x11cdafae0..b00`：**0 条**。`0x379AE0→0x379AF4` 是 5 条 `stp` 的直线 prologue，**无分支** ⇒ 只要 0x379AE0 被调，必过 0x379AF4。
- ⇒ “0x379AF4 是别名入口 / 漏不进”**不成立**；若装了 C，`sbfn_n` 必 >0。剩下唯一解释：**C 没装**。
- 另：SBFN stub 用 x20/x29 做 scratch（build 的 liveness 判 dead；实质 x29 在全段无寄存器引用＝不是 frame pointer），并重放 `mov x24,x1` → 写 `sbfn_n` 的代码本身自洽（`v95sb` 116 PASS 里的 Unicorn 也验过）。

### 2.2 实情：15:19 的成功窗只装了 A+B（◆ 文献 + 数据）

- `daily_20261217_console_noprobe.md:25`：「`sb_console_h0/h1.*`｜15:19 60p + **v95sb A+B**」；`v95sb README`/`sb_probe_plan` 的装法是 A(5 desc)→B(2)→C(1)。
- `offline_block1_source_20261217.md:112`：「v95sb A+B（**C 未装：sbfn_n=0**）」；`offline_pd_quality_20261217.md:133`「sbfn_n（0x379AF4，**批 C 未装**）0」；`offline_redteam_20261217.md:36/121`：「sbfn=0 的 `SB_ENTRY_MISMATCH` 是批 C 未装的判据假阳性」。
- 时间线：13:4x 首轮装到 C（已 ARM）→ 快门后相机震动/黑屏/重启（`HANDOVER_20261217_1345`），**没读数**；重试按建议**只装 A+B**（15:17→15:19）拿到 `sb_console_h1.json`。⇒ **有数据的这一轮从未装过 C**。
- 所以 `sb_console_h1.json` 的 `sbfn_n=0` 是**必然**，不是“stage B 没跑”的证据；`read_v95sb` 的 `SB_ENTRY_MISMATCH` 这条 code 应忽略（其余 16 项 checks 全 true）。

### 2.3 对其它 v95sb 计数可信度的影响：无（◆）

- 6 个已装站的内部闸门全过：`eval=inv+valid`（262,722=242,543+20,179）；`Σmask=eval`；`u32 0/1/2 + inv = eval`；`w11/w14/w3/w6/R` 直方图和=262,722；`Σw11/14/3/R` 与加权和一致（78,975/771/64,896/262,142）；`scanh` 四桶和=413,982；R 面额 = 169×779 整。→ **计数本身没有缺口**。
- 唯一“后门校验”是 `eval/fn`、`blk/fn` 无值（应为 —）。但 `sbblk_n=338>0` 已直接证明 0x379AE0 被调用（只有 cold 的 `0x37B02C` 能到），**“cold 发生”不需要 sbfn**。
- 另：`sbblk_n=338=2×169` 与 face0 的 `169×779` 互相支持 → B 站（sbblk）也自洽。

---

## 3. nb7c→valid 的定标（含 pair-fix 更正）

### 3.1 先更正：v95nx 的 nb7c 被双计（◆）

`v95nx_corrected/summary.json` 的 pair-fix 规则：`u64 pair: lo=total(face0+face1), hi=face1 -> face0=lo−hi`。即 **`fields.nb7c_0`=total、`nb7c_1`=face1**。
`offline_stageb_invalid` §4.2 的表把 `nb7c_0+nb7c_1` 当 total 用：例如 nx60_prev `345,936+323,668=669,604`（表中值）→ **真 total 是 345,936**（face0 22,268 / face1 323,668）。其余 7 窗同错。**订正后的表**：

| 窗 | nb7c(total, 订正) | evals | blocks(eval/779) | valid | valid% | nb7c/块 | valid/块 | valid/nb7c |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| nx_read_60p | 101 | 311,600 | 400.0 | 10 | 0.003% | 0.25 | 0.03 | 0.099 |
| eep_v6_nx | 676 | 319,390 | 410.0 | 141 | 0.044% | 1.65 | 0.34 | 0.209 |
| nx_read_hc | 2,898 | 730,702 | 938.0 | 727 | 0.099% | 3.09 | 0.78 | 0.251 |
| v6gate_skip | 2,537 | 252,396 | 324.0 | 733 | 0.290% | 7.83 | 2.26 | 0.289 |
| nx60_goodfill | 933,396 | 12,771,648 | 16,395 | 206,211 | 1.615% | 56.93 | 12.58 | 0.221 |
| nx60_goodprev | 862,229 | 6,918,470 | 8,881 | 205,901 | 2.976% | 97.08 | 23.18 | 0.239 |
| **sb_console_h1（Σw11）** | **78,975** | **262,722** | **337.26** | **20,179** | **7.681%** | **234.17** | **59.83** | **0.2555** |
| nx60_prev | 345,936 | 1,138,898 | 1,462 | 85,712 | 7.526% | 236.62 | 58.63 | 0.248 |
| g3thr100（G3=100，另配） | 70,414 | 116,850 | 150.0 | 31,842 | 27.250% | 469.43 | 212.28 | 0.452 |

- 订正后 **nb7c/块 与 valid% 顺滑单调**（0.25→0.003% … 236.6→7.53% → 469→27.25%），**valid/nb7c 稳定在 0.21–0.29**（G3=150 的 7 个窗：加权 **0.2325**；含 sb 0.2334）；唯一离群 g3thr100（G3=100，0.452）。
- **sb 的 Σw11 落了 nx60_prev 的点**：234.2 vs 236.6 nb7c/块；59.8 vs 58.6 valid/块；7.68% vs 7.53% → **v95sb 的计数与 v95nx 的 nb7c→valid 关系自洽**（没有内部矛盾）。这也把“Σw11 当 nb7c 等价”坐实到 ◇→◆边缘。

### 3.2 a1rt 应产多少 valid / 0 valid 的偏差

- a1rt 原始读数（`pdmulti_60p_a1rt.txt` 复算）：行 0 `nb7c=321,163`；行 228 `377,619`；**行 229（REC 起点）`377,791`**；行 721 仍 377,791；行 2199 `623,556`（preview-B 恢复后）。→ 用 **377,619–377,791**（REC 前）。
- **按 valid/nb7c**：×0.2325 → **87.8k（377,619）/ 87.8k（377,791）**；正常窗范围 0.209–0.289 → **78.8k–109.1k**。
- **按密度法**：假定与 sb / nx60_prev 同密度（234.2 或 236.6 nb7c/块）→ blocks=377,791/235≈1,607 → ×59.8≈**96.1k**（nx60_prev 口径 93.6k）。
- **「~28k」口径检查**：28.4k=377,619×**7.68%**。但 7.68% 的分母是 **eval**（262,722），不是 nb7c（Σw11=78,975）；sb 窗 nb7c/eval=0.3006。把 nb7c 当 eval 用会低估 **~3.3×**。**正确 ~8–10 万，不是 28k**（若一定要用 7.68% 口径：×eval ≈ 377,791/0.3006×0.0768 = 96.5k）。
- 全文件 623,556：×0.2325 → **145.0k**（130–159k）。
- **0 valid 的偏差**：期望 7.9–10.9 万（中心 ~8.8 万）vs 实测 **0** → 缺口 ≥7.9 万格（约 **10⁵ 倍**）。若按二项（p=.0768，eval≈1.14M）：`P(0)= (1−.0768)^1.14M ≈ 10^-39700`，约 **308σ**。即使拿 all v95nx 窗里最低的 valid/nb7c（eep .209）也有 78,800。**0 不能由 PD 供给量解释**（与 stageb §4.2 结论同向；数值因 nb7c 订正而 ~3× 更大）。
- 旁证：a1rt 的 `nb7c/g3p=84.9%`，与成功窗 rt 92%、g3thr100 等不差；“差”的是 stage B 的 s16 表（或根本没跑）。

---

## 4. H3 的另一种形式：valid 写过又被 invalid 覆盖——旧例与表读回

### 4.1 有没有「sb_valid_n>0 但最终表全 0x7FFF」的旧例？——**没有已证的（○）**

- **同窗同时有 valid 计数 + s16 表读回**：盘上不存在。`v95sb`（唯一采 `sb_valid_n` 的包）没有读回 s16 表；`v95nx`（有 valid/u32 直方图）也没表读回；`v95pb`/`v95s16` 等有 s16 或 gate，但没有 valid 计数。
- 因此不能引“旧例”来支持或否掉 H3；只能引两条**旁证**：
  1. **`pdctx60`（16:04 快照，唯一 s16 表直读，且只有前 40 格）**：`block0` 前 40 全 `0x7FFF`；`block1` 前 40 = **39×0x7FFF + s16[21]=−1109**。→ 存在 “block0 全 invalid / block1 有 valid” 的不对称旧样（H2 型）；不是“两块全 invalid”。（block0 s16 前 40 全 0x7FFF 是在**该快照**；那轮没采 valid 计数，不能当 H3 例。）
  2. **`v95s16`（`s16_read_60p_rec.json`）**：953 个候选 s16 采样，**全 face1**（`face_hist=[0,953]`）、无 0/负/0x7FFF（`n_s16_zero=0,n_s16_neg=0,n_s16_7fff=0`），|s16|≈11xx → 有效 s16 确实存在（只在 face1 被采到）。没有 valid 计数同窗。
- **`cg60e` 是“valid→后来 invalid”的唯一观察级旧例（◇）**：同 boot、同配置、无设置改动、w27p=0 两窗——#1 22:36 `accept=5460=13×420`（13 个 filled 格，`s16_n=420`，skip_score 93.3%）→ #2 22:39 `accept=0`，`skip_score 81,674=100%`（`s16_n=0`、`pick_null=1684`、`s78=5`）。⇒ 两窗之间 preview 有一次新 `0x37C400 fill`（同槽重填首选）把表从 13 valid 格变成全 0x00FF。**只有 accept 侧证据，无 sb_valid_n、无表直读** → 不能当 H3 直接证，但说明“表可以从有 valid 变全 invalid”在 60p 是发生过的事。
- **sb 窗内部检查（◇）**：`sb_valid_n=20,179>0` 且 `scanh_le3c=42,602`（10.3% of 413,982）、`scanh_7fff=0`、`scanh_neg=0`。若最终表全 invalid，之后 scan 应全 skip；le3c>0 说明窗内确实有 filled record 被看到。**无时序 → 不能判“录前/录后”**。
- **结论**：`sb_valid_n>0 ∧ 最终表全 0x7FFF` 这个组合在旧数据里**没有直接观测**；H3 仍只能靠下一枪的 per-block 计数/末表读回来裁决。

### 4.2 a1rt 的 block1 缺口（必须钉死）

- `offline_stageb_invalid` §4.2 / §0-18 写「实测 **779×2** 全 0x7FFF、u32 全 3、record 全 0x00FF」；但同文 §6.2 又说「**a1rt 只读了 block0**，这是目前最大的盲点」，§7-1 也列 block1 未采。
- 按**最保守的已证事实**：block0 全 0x7FFF（u32 全 3）、record 两表全 0x00FF、accept=0、skip_score 100%。**block1 的 s16/u32 = ○**。
- H3 要成立，**block1 也必须全 invalid**（fill 读两块；若 block1 有 valid，fill 会写 T2 的 score → accept>0）。→ **下一枪必须同读 block1 的 s16（779）+u32+flags+ROI**；这是“一枪裁 H2/H3”的另一个必需项。

---

## 5. next：下一枪加什么、H3 的预注册判据

### 5.1 计数站（按 H3 的判别力排序；cave 预算参考：v95sb 用了 668/872 B，余 204 B；砍 7 gate 门 252 B 的话更宽）

| 优先 | 代号 | 站（file） | 计什么 | 判什么 |
|---:|---|---|---|---|
| P0 | **COLDH** | `0x37AF4C`（`ldr w0,[x19]`） | **status[0] 0..8+other 直方图**（不是只有 cold 计数）；slot hist、last | `st0=0` 才 cold；`st0=0` 全无 → 0x37AF10 没被调（H1b）；非 0 → 是 status code（热=错误支，H1a） |
| P0 | **SBFN** | `0x379AF4`（批 C，**必须在成功窗确认已装**；或 `0x37B02C` sb_call） | `sbfn_n` = 0x379AE0 调用数 | 装后 `sbfn≥1`；`sbfn=0` 只当“未装/没装成”，**不能**当“stage B 没跑”（本轮就是教训） |
| P0 | **SBZ** | `0x37A3FC` 入口（复用 SBBLK stub） | 每次 block 入口：`d = sb_valid_n − prev`；`d==0 → sb_zblk_n++`；`tailz=(d==0?tailz+1:0)`，存 `sb_tailz`；可选按 face（x20=0/1）| **`sb_zblk_n`**=0-valid 块数；**`sb_tailz`**=末尾连续 0-valid 块数（≥2 即最后 cold 的两块都全 invalid，前提 flag 都开）→ **H3 的第一手判据** |
| P0 | **S16V/S16I** | `0x37AB80`（valid s16 写）、`0x37A7EC`（invalid s16 写） | 写次数直计 | 应=`sb_valid_n`/`sb_inv_n`（独立复计）；`valid_wr>0 ∧ 末表全 invalid` → 必有后写覆盖 |
| P0 | **FILL / FILLV** | `0x37C400` 入口；`0x37C97C`（`ldr w3,[x20,#0x21b8]`，唯一入边 `0x37CA0C b.ne`） | fill 次数；**fill 读到的 valid 格数**（累计+可选每次 delta → `fillv_last`） | `FILLV=0` 且 s16 全 invalid → fill 读不到 valid；`FILLV>0 ∧ accept=0` → 槽/ROI/scan（不是 H3） |
| P1 | SNAP/CIN/NOFIND | `0x37DC58` / `0x37DCD4` / `0x37DD24` | snapshot / commit(P≠0) / 16 槽 no-find | 分“没 commit/没 snapshot” vs “填了但全 invalid”；`CIN−NOFIND−FILL=dedup` 闭合 |
| P1 | per-block eval | 同 SBZ 站（`sb_eval_n` 增量） | 每块 eval 数 min/max/直方图 | **确认每块是不是 779**（解释 face1 少 580：ROI 缩小 vs 漏计） |
| P2 | face valid | `0x37AAE4`（读 `x20` 即 arg10，不 clobber） | `sb_valid_f0/f1` | 面分账 → 判 face0/face1 哪边全 invalid（face1 更易全 invalid） |

**分段**：`h0`（装完/预览起）→ `h1`（**REC 末 = 行 720**；a1rt 录窗 gate 冻结 → 这段等价“录前 preview-A 的账”）→ `h2`（行 2199，preview-B 后）。**不要只算全文件累计**：a1rt 在 preview-B 恢复了 gate（nb7c +245,765），全文件 valid 会把“录前那张表”的账冲掉。

### 5.2 H3 预注册判据（if → then）

| # | 观测（h0→h1 的 Δ） | 判定 |
|---:|---|---|
| 1 | `st0≠0`（cold=0）或 `sbfn=0`（已确认装/已回读） | **H1**（没走 cold）→ 不是 H3 |
| 2 | `cold>0 ∧ sb_eval>0 ∧ sb_valid_n=0` | **H2**（stage B 读到的 plane0 全 invalid）→ 不是 H3 |
| 3 | `cold>0 ∧ sb_valid_n>0 ∧ sb_zblk_n=0`（整窗**没有** 0-valid 块） | **H3 ✗**（每块 ≥1 valid → 最后一块不可能全 invalid）→ 查 snapshot/slot/读回 |
| 4 | `cold>0 ∧ sb_valid_n>0 ∧ sb_zblk_n>0 ∧ sb_tailz≥2 ∧ 末表 block0+block1 n_valid=0 ∧ FILLV=0` | **H3 ✓**：最后 cold 的两块全 invalid，早先 valid 被覆盖（last-write-wins 成立） |
| 5 | `sb_tailz=1`（只 1 块 0-valid） | H3 仅对一块成立 → 看 flags（face 使能）/ block1 未读；不能当“整表全 invalid” |
| 6 | `sb_valid_n>0 ∧ sb_tailz=0`（末块有 valid）∧ 末表仍全 0x7FFF | **H3 ✗** → 查 fill 读的 snapshot 是否同一槽/ROI、0x37C400 是否被别的路径改表 |
| 7 | `sb_valid_n>0 ∧ sb_zblk_n>0` 但 `tailz=0` | “全 invalid 块”在窗内存在，但最后一块不是 → H3 机制存在、此窗不发生 |
| 8 | `FILLV>0 ∧ accept=0` | 不是 H3 → 槽/ROI/arg10/scan |
| 9 | `sb_zblk_n>0` 且 `sb_tailz≥2` 但末表有 valid | H3 的“最后写全 invalid”不成立 → 看块顺序/flag |

> 注：`sb_tailz≥2` 以“每 cold 的 block 顺序是 face0→face1”为前提（`0x37A1FC x20=0→1`、0x37A3E8 `x20=1`）；若某 cold 只使能一面（flag=0），`tailz=1` 也可能是“该 cold 的唯一使能面”。所以 `tailz` 要同读 `flags`（或 `sbblk==2×cold`）佐证。
> “末表”= 窗口结束同 boot 的 console/0x48 直读（block0+block1 的 779 s16、u32 hist、flags、ROI、两 record 表 n_le3c/n_00ff）。**不要只读 block0**。

### 5.3 同 boot 只读补采（不改 probe，立刻）

- **block1 s16**：`PD_CTX[slot]+0xC728`（779×i16）→ `n_valid`（≠0x7FFF）——a1rt 当前最大盲点；**block0**：`PD_CTX[slot]+0xAEBC`（同）。
- **u32**：block0 `+0xB4D4`、block1 `+0xCD40`（各 779×4B）；hist 0/1/2/3。
- **flags/recval**：`PD_CTX[slot]+0xADE8..+0xADF4`（flag0/flag1/recval0/1）；**ROI**：block0/1 头 `+5..+8`（col0,row0,W,H）。
- **record 两表**：`R+0x14+16idx` / `R+0x30C4+16idx`（n_le3c、n_00ff）；`R=[S+0xC0]`；`R+0x6168..B`(ROI)、`R+0x61B8`(K)、`R+0x61CC`(anchor)。
- **`S+0xC0` 槽号**、`P+0xAC` vs `*0x1_0FA3B424`（dedup）、`Punit[0]`、`S+A4`。
- 若 a1rt 型轮再做：**在 h1 读一次、h2 读一次**（判断表/槽的时点）。

### 5.4 不要做 / 容易读错

- **不要**再用 `0.9232^779≈0` 去否 H3（独立性已被 w11 过散 1.40× 否掉；且应使用 w11 边际 0.7745 而不是 0.839）。
- **不要**把 `sbblk_n=338` 当“338 次 cold”：它是 **face×block** 入口；=2×169（若两 face 均开）。
- **不要**把 `sbfn_n=0` 当“stage B 没跑”的证据：本轮是**批 C 没装**；`sbblk_n=338` 已证 0x379AE0 走过。
- **不要**继续用旧 nb7c 列（669,604 等 = total+face1 双计）；`valid/nb7c=0.128` 是错的，真 ~0.233。
- **不要**把 `sb_valid_n` 当 `s16 表 valid 格数`：它是**窗口内累计 valid 写次数**（可以远大于 779/块）；表里的 n_valid 要同 boot 读回。
- **不要**只读 block0 就判“表全 0x7FFF”（a1rt block1 仍 ○）。

---

## 6. 复算 / 边界

```
# 数据（.venv-mac/bin/python；JSON 直读 + 纸笔）
sb: eval 262722 inv 242543 valid 20179 sbblk 338; w11 [203470,43011,13211,2578,452]
    Σw11 78975; w14 771; w3 64896; R [131651,0,131071]; ΣR 262142; scanh n 413982 le3c 42602
    R0=131651=169*779; R2=131071=168*779+199; diff 580; eval/338=777.28; Σw11/(eval/779)=234.17
    mean w11=0.300603; E2=0.480694; var=0.390332; p=0.075151; var_bin=0.278012; ratio=1.4040; ICC=0.1347
    iid P0: (1-20179/262722)^779=9.18e-28; 0.77447^779=3.42e-87; 0.93818^779=2.58e-22
    β-binomial(ρ=.1347,p=.0768,n=779): P0=.0879 → E=29.7; ρ(.05)=.00389→1.31; ρ(.047)→1.0
    face split a=n0_>=2 unknown; V0=3938+a, V1=16241-a (a in 0..16241)
    rho=.135: a=0 -> face0 p=.0299 P0=.390 E65.9 | face1 p=.1239 P0=.0194 E3.3
              a=8120 -> face0 p=.0916 P0=.0548 E9.3 | face1 p=.062 P0=.141 E23.8
              a=16241 -> face0 p=.1533 P0=.00747 E1.26 | face1 p=0 P0=1
    n0_1=20179-16241=3938; h1-n0_1=39073 (== c3); V0=3938+a, V1=16241-a
    z_max: a=462 → z0=163,z1=148, total=311/338; 0 端: 237*60+101*59=20179
    Var(Y_b) ≤ μ(779-μ)=59.70*719.30=42,943 (sd 207)
v95nx corrected（total nb7c）: nx 101/eep 676/hc 2898/v6gate 2537/g3thr100 70414/nx60_prev 345936/
    goodprev 862229/goodfill 933396; valid/nb7c .099/.209/.251/.289/.452/.248/.239/.221
    G3=150 加权 valid/nb7c = 499435/2147773 = .23254（含 sb .23335）
a1rt nb7c: row0 321163, row228 377619, row229 377791, row2199 623556
    377791*.2325≈87.8k; 范围 .209-.289 → 78.8k-109.1k; 密度法 93.6-96.1k; 623556*.2325≈145.0k
    ~28k = 377619*.0753（误把 nb7c 当 eval）；sb nb7c/eval=78975/262722=0.3006
    0 valid: 缺口≥7.9万；二项 p=.0768, eval≈1.14M → P0≈10^-39700 (≈308σ)
```
- **边界**：① 没有 per-block valid 计数 → H3 的概率无法由现有数据定（只能给可识别区间/模型外推）。② `Σw11≡nb7c` 是同窗等价（sb 未装 gate）；若 gate 的 plane0 写与 stage B 读有额外损耗，比值略变（但 sb 落在 nx60_prev 的同一 trend 上，支持等价）。③ `R=0/2 ↔ face` 依赖 recval0=0/recval1=2（本窗矩阵如此）。④ face1 少 580 格未解释。⑤ a1rt block1 s16 未读、`779×2` 口径矛盾。⑥ 所有模型（β-binomial、ICC 外推）都是 ◇，不是读数。
- 本文件只写 `work/round11/offline_h3_quant_20261218.md`；未改其它任何文件；未连相机。
