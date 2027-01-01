# round11 · v9.5-s16 上机计划 —— 0x381160 BL hook 直读 s16 / T / base / mode（单站单批）

> 2026-12-16｜**离线设计**：未连相机、未运行 `--apply`、未写 NAND；只新建 `work/s9port/probe/v95s16/` 与本文件。
> 依据：u245 `work/round11/s16_measure.md`（s16 表/公式/0x381160 入参/T 两段式/可选字段）；u232/u216/u230/u241。
> 详细：`work/s9port/probe/v95s16/README_v95s16.md` / `NOTES.md` / `SELFTEST_v95s16.txt`。
> **离线验收全 PASS**：build 审计 PASS・Unicorn **31**・read self-test **28**・stage offline **26**・stage_sim **21** = **106 PASS / 0 FAIL**。

---

## 1. 一枪回答什么（按优先级）

| # | 问题（u245 的 open 点） | 本包读数 | 判据 |
|---|---|---|---|
| 1 | **s16 真值**（g3thr_100 轮最后/全体候选） | `n_s16`、`last_s16`、`n_s16_zero/neg/7fff`、`hist_abs[16]`、`row_hist[19]`、`face_hist[2]` | `zero_frac≥0.5`→`S16_ZERO_MAJOR`；`p7fff_frac≥0.5`→`S16_7FFF_MAJOR`；否则 `S16_NONZERO_MAJOR`；`hist_abs` 看 `|s16|` 宽度 |
| 2 | **T vs S74** | `last_T`（直读）、`anchors p7c/p80/p84 + rowcode[19]` → `T[19]`、`T_info.tset/calc/match`、`s74`、`delta`、`min_abs_delta` | `T_ROW_MATCH`（last_T==calc）；`S74_NEAR_T`（min|Δ|≤2）、`S74_EQ_T`、`S74_FAR_T` |
| 3 | **inrange / mode2 / early** | `n_early/n_mode2/n_mode1/n_othermode/n_inrange/n_ctx818/last_branch`、`last_inrange`、`last_base/A8/AC` | `MODE2_MAJOR`+`INRANGE_MAJOR`+`n_early=0` → u245 预期（base∈[A8,AC]、p58=2）；`EARLY_MAJOR`/`n_ctx818>0` → 早退 |
| 4 | **anchors 是否还是 v95mx 旧值** | `anchors(p7c,p80,p84)`、`ctx38`、`camB94`、`sd0`、`r61cc`、`p68/p6a`、`K`、`PA8` | `ANCHORS_FRESH`（锚≈D0）vs `ANCHORS_STALE`；`ANCHORS_EQ_MX`（==41906/41907/41906 → 旧锚） |
| 5 | 旁证 | `S+4C/S+8C/S+30/S+98/S+78/S+74/S+B0/S+D0/S+4/S+10`、`S+0xC0`(R)、`S+0x70`(candidate word)、`last_word` | `WORD_MATCH_S70`；`S+4C/S+8C` 看 S98=5 来路 |

**边界（写结论时必须带）**：本包**只有 S16 站**，**不采** `t1/w0/w3/A/B/C/S1/S2` ⇒ 能定 **s16 值（0 vs 0x7FFF vs 其它）**，**不能**区分 `s16=0` 的「u−S1 真零」与「`t1=0 → sdiv 0` 伪零」（u245 §2.2/§4.5 可选第二站 0x37AAE4 未做，cave 856/872 无余量）。

---

## 2. 站点 / 字段 / 哈希（权威 = `v95s16/build_v95s16.json`）

**单站 1 个（单批 A，2 desc：cave + 1 site；本包没有批 B）**
- `0x381160` stock `0x97fff380` `bl 0x37df60` → **hook `0x97f205e8` `bl 0x11ca38900`**（cave entry）；cave 尾 `b 0x1_1CDB3F60`（tail 0x37DF60，x30=0x381164 保留）。
- 入参：`x0=P_obj(=R)`、`x1=candidate`、`x2=&S+A8`、`x3=face(arg10)`。

**cave / 洞 / 哈希**
- `cave 0x2900..0x2C58`（`0x1_1CA38900`），code **856 B** = payload **856 B**（pad 0；limit 872，余 16 B）；`sha256 = e2460fbbb4c507993f995a52f5352d99bec80e4539879da692803de7edc07836`（code=payload）。
- 洞 `read_span=[0x17800,0x17A00]`（512B；**105 字段**，用到 0x144）；`last_s16@0x00C`、`last_T@0x014`、`hist_abs_0@0x03C`、`row_hist_0@0x05C`、`p7c@0x088`、`rowcode_0@0x094`、`sC0@0x0F8`、`s70@0x100`、`s74@0x118`、`last_branch@0x140`、`n_inrange@0x144`。
- `probe_hash = d72b8ee2453cf956155d8ce9abf7c4313d4e08ece0c9538ca235eee29ecf99d9`
- 批 A：NEW **860 B**（`6d1256a6…1f96ca56`）/ DESC **32 B**（`3ee85b16…49f1417d`）/ exp `35d93ad8…3a9aa18`；**APPLIED 期望 2**。
- **PREVS=22**（含 v95nx / v95mx / v95pb / v95drv / v95pd4 / … / v94a）；`overlaps_prev={}`（**0x381160 是新站**）⇒ 互斥来自同 cave 0x2900 + 同洞 0x17800；**旧包 live 一律拒绝，必须拔电池冷启动**。
- 安全：无 MMIO（adrp 只 洞页 `0x1_1A017000` / ctx `0x1_15C0C000` / cam `0x1_172BC000`）；无栈写；不写 S/cam/ctx/P；间接读守卫（x0/x1/x2 高32∈1..4、idx<0xC36、face<2）；store 只写洞；`dc civac` 8 行 + `dsb ish`；不重放 stock（BL 站 → tail 原目标）。

**洞字段分组**（read 的 `layout` 权威）：见 `README_v95s16.md §三`。要点：
`n_s16` / `last_word,last_idx,last_row,last_face,last_s16,last_mode,last_inrange,last_base,last_T,last_A8,last_AC,last_PA8,last_K` /
`n_early,n_mode2,n_s16_zero,n_s16_neg,n_s16_7fff` / `hist_abs_0..15` / `row_hist_0..18` / `face_hist_0..1` /
`p7c,p80,p84` / `rowcode_0..18` / `p8a,p68,p6a,r61cc,ctx38,camB94,ctx818` / `sC0,s70,s4c,s8c,s30,s98,s78,s74,sb0,sd0,s4,s10` /
`n_mode1,n_ctx818,n_othermode,n_guard_fail,n_row_oob,last_branch,n_inrange`。

---

## 3. 上机命令（60p：六项 + g3thr_100 + 本包批 A → 录 10 s → 读；30p 组同理）

> **本包单批 A**：`--apply --batch a`，期望 `DONE=0x5A5AA5A5 STATUS=0 APPLIED=2`；cave=pkg，sitesA=`{s16:pkg}`。**没有批 B 命令**。
> **60p 组**：拔电池冷启动 → G1 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 → NOP-2 → **g3thr_100** → 本包批 A。
> **30p 组**：单独拔电池冷启动 → G1 → 361 A/B → T0 → A0 → **g3thr_100** → 本包批 A（按旧例 **不装 SDM18/NOP-1/NOP-2**）。
> 每次 `--apply`：服务模式 ARM → 按一次快门/短录 → 等 DONE/APPLIED；同一 boot；之后**电源周期（不拔电池）** → 录制 → **电源周期** → 服务模式读；**拔电池 = 回滚**。禁 PLAY+半快门；异常立即拔电池。
> 正常录制**不要** `--allow-stale`。`--allow-baseline-mismatch` 仅因 A+T0 变体 `t0_63=0xFFFF`。

```bash
cd <workdir> && source work/mac/env.sh && PY=.venv-mac/bin/python

# ===== 60p 组：六项 =====
# 0) 拔电池冷启动 → PLAY+AF-ON 服务模式 04DA:2370
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E 0→1（仅 60p）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 6b) NOP-2 @0x38969C（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1
# 7) g3thr_100（G3 阈值 150→100；与 23:33 的 g3thr 轮同）
$PY work/g3thr_100/readback_g3thr_100.py --apply --expect old
$PY work/run_802/stage_pkg.py --pkg work/g3thr_100/build_g3thr_100.json --apply --flags 1
$PY work/g3thr_100/readback_g3thr_100.py --apply --expect new --out work/g3thr_100/rb_post.json

# ===== 本包：批 A（单批；cave + 0x381160） =====
cd work/s9port/probe/v95s16 && PY=../../../../.venv-mac/bin/python
$PY stage_v95s16.py --plan-only                          # 只打印，不连接
$PY stage_v95s16.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=2；cave=pkg；sitesA={s16:pkg}；预读洞全 0
#   回读：cave PA 0x4_1CA38900 起 856B == cave_v95s16_merged.bin；
#         site PA 0x4_1CDB7160 == e8 05 f2 97（hook 0x97f205e8）
#   若报旧包 live/半装/洞脏 → 拔电池冷启动重来（本包与 v95nx/v95mx/... 同 cave+洞互斥）

# 8) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：不预览；AF-C 不半按、目标动、F1.8；录 10 s → 停止
# 9) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读（~342 次 0x48）
$PY read_v95s16.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/s16_read_60p_rec.json

# ===== 30p 组（单独冷启动；不装 SDM18/NOP-1/NOP-2；361 A/B+T0+A0+g3thr_100 同） =====
# 拔电池冷启动 → G1 → 361 A/B → T0 → A0 → g3thr_100 → 本包批 A → 电源周期
# 普通模式 FULL 16:9 29.97p：预览 AF-C 10 s + 录 10 s → 停止 → 电源周期 → 服务模式
$PY stage_v95s16.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY read_v95s16.py --apply --mode 30p \
  --out <workdir>/work/round11/s16_read_30p.json

# 离线复读（无相机）
$PY read_v95s16.py --raw sample_raw_60p_S16_ZERO_SYNTH_OFFLINE.bin --mode 60p_rec \
  --cave-file cave_v95s16_merged.bin
```

**触发/预算**：每包一次 ARM→快门/短录；同 boot 装完 → 电源周期 → 录 10 s → 电源周期 → 读（0x48 ~342 次：洞 128 + cave 214；`sess79.CamBox(limit=150)` 自动 fd 重开）。读取前先 `cave_ok=True`（sha 对）再判读。
**失败回滚**：拔电池（清 DRAM cave/hook/洞）；未写 NAND/EEPROM。

---

## 4. 判读速查（read 自动出 `verdict.conclusion/codes/reasons`）

> 期望值按 23:33 g3thr_100 轮：main=757、`S74=10553`、`S+D0=10554`、`S+A8/AC=9822/42081`、`S+A4=0⇒arg10=0⇒face0`、`u32 invalid 72.75%`、`p58=2`、`P_A8=180`、`K=340787`、mx anchors=41906/41907/41906、mx rowcode=[0,67441,…,93249,0]（T=`41906/41907`）。

### 4.0 有效性门（先过）
- `verdict.conclusion` ∈ {`PROBE_BLIND`,`NO_HOOKS_HIT`,`GUARD_FAIL_ONLY`} → 先别判读：看 `cave_ok`、`n_guard_fail`、stage 的 DONE/APPLIED、是否触发过。
- `analysis.n_s16` 应 ≈ **757**（0x381160 命中数 = 0x37DF60 调用数；与 g3thr 轮 main 数对账）。

### 4.1 s16（第 1 问）
看 `analysis.s16 = {zero, neg, p7fff, pos, nonzero, zero_frac, ...}`、`hist_abs[16]`、`last_s16`。
- `S16_ZERO_MAJOR`（`zero_frac≥0.5`）：`s16=0` 为主 → 数值层「s16≈0」成立。
  - 若 `zero≈n_s16` 且 `hist_abs=[n,0,…]` → **全部候选 s16=0**（不是 0x7FFF）。
  - ⚠ **不能**据此叫「真零误差」：`t1=0→sdiv 0` 也是 0（本包未采 t1/A/C）。
- `S16_7FFF_MAJOR` / `S16_7FFF_PRESENT`：invalid 候选（0x37A7EC 写 0x7FFF），不是零误差。
- `S16_NONZERO_MAJOR`：看 `hist_abs` 宽度与 `last_s16`：`|s16|` 多为 1..30 → 非零/近焦抖动；`hist_abs` 宽 → 大 s16。
- 参考：u245 的「`S74=10553` ∧ anchors≈10553..10555 ⇒ s16≈0」是**反推**；本包 `last_s16`/`hist_abs` 是**直读**，两者冲突时以直读为准。

### 4.2 T vs S74（第 2 问）
`analysis.T_info = {tset, last_row, last_T, calc, match}`；`analysis.anchors`；`analysis.s74`、`delta=s74−last_T`、`min_abs_delta`。
**T 两段式**（u245 §4.2）：`rc≤0xFFFF: T=p84+((rc·(p80−p84)+0x8000)>>16)`；`rc>0xFFFF: T=p80+(((rc−0x10000)·(p7c−p80)+0x8000)>>16)`。
- `T_ROW_MATCH`：`last_T == T[last_row]`（live 对账；若不是 → 表/row 搞错或读时竞争者，看 warning）。
- `S74_NEAR_T`（`min|Δ|≤2`）→ T≈S74；`S74_EQ_T`（Δ=0）更硬；`S74_FAR_T` → 看 `anchors`。
- 例：anchors=`10553/10554/10553` → Tset={10553,10554}；S74=10553 → Δ=−1（`last_row=10→T=10554`）→ `S74_NEAR_T` ✓；`last_s16` 可再做 `base=T+((K·s16+0x8000)>>16)` 复算。
- 旧锚：anchors=`41906/41907/41906` → T=41906/41907 → Δ≈−31354 → `S74_FAR_T` + `ANCHORS_EQ_MX` → 「s16≈0 不成立」；此时 `last_s16` 应≈ −6000 附近（若直读 s16=0 而 T=41907 → 矛盾，要查表/代码）。

### 4.3 anchors 是否跟到镜位（第 4 问）
`analysis.anchors_fresh`（三锚与 `sd0` 差≤2）、`anchors_eq_mx`、`ctx38/camB94`、`r61cc`、`p68/p6a`、`K`、`PA8`。
- `ANCHORS_FRESH` + 无 `ANCHORS_EQ_MX` → anchors 已更新（应 ≈10553..10555，D0=10554）→ T≈10554、S74=10553 一致。
- `ANCHORS_EQ_MX`（41906/41907/41906）→ **anchors 还是 v95mx 旧值**（未随镜位更新）→ T 旧 → 不能用 T 推 s16≈0。
- 与 v95mx 对照：mx `K=340787`、`P_A8=180`、`p58=2`、`r61cc=41907`、`ctx38=camB94=41906`。本包同字段同位列，可直接对。

### 4.4 inrange / mode2 / early（第 3 问）
`analysis.branch`：`n_early, n_mode2, n_mode1, n_othermode, n_inrange, n_ctx818, last_branch`。
- 期望：`n_mode2≈n_s16`（757）、`n_early=0`、`n_ctx818=0`、`last_branch=2`（mode2）、`n_inrange≈n_s16`。→ base 在 [A8,AC] 内，走 0x37E030 mode2。
- `EARLY_MAJOR`：看 `n_ctx818`（>0 ⇒ 0x37DF74 `tbnz` 早退）与 `last_base/A8/AC`（越界）。早退 → `S74=base`（不是 mode2 外推）。
- `n_mode1>0` 或 `n_othermode>0`：p58≠2 → 非本轮假设（`last_mode` 直接看）。
- 对账：`n_early+n_mode2+n_mode1+n_othermode == n_s16`（read 自动 warning）。

### 4.5 同拍 / 旁证
- `WORD_MATCH_S70`：`S+0x70 == last_word`；`word.last_word` 解 col/row/idx；`last_idx/last_row` 对账。
  若 `WORD_MISMATCH_S70`：S+70 已更新（或不是同拍）→ 只用 `last_*` 直读；仍看 `word.idx/row/col`。
- `analysis.K=340787`、`PA8=180`、`p58=2`、`p68=200`、`p6a=58`、`p8a=850`、`ctx818=0`、`R=0x1_0FDF27C8`（高32∈{1,4}）。
- `analysis.sfields`：`s4c/s8c/s30/s98/s78/s74/sb0/sd0/s4/s10`（S98=5 来路、`S+30` 等）。
- 三问收口：`s16`（直读） × `T`（anchors/rowcode+last_T） × `inrange/mode2`。

### 4.6 一句话结论模板
- **支持「s16≈0 固定点」**：`S16_ZERO_MAJOR` ∧ `T_ROW_MATCH` ∧ `S74_NEAR_T` ∧ `MODE2_MAJOR` ∧ `ANCHORS_FRESH` ∧ `n_early=0`。
- **推翻「s16≈0」**：`S16_NONZERO_MAJOR` 或 `S16_7FFF_MAJOR`；或 `ANCHORS_EQ_MX`+`S74_FAR_T`（10553 来自旧锚/外推）。
- **仍不能叫「合焦」**：本包不采 `t1`/CALL/`S+4C` 来路/D0 时序/图像 → u245 §5.3 的 6 组判据还差 2/4/5/6；只回答「s16 直读值、T、分支」。

---

## 5. 风险 / 注意（上机前必读）

1. **互斥**：v95s16 与 v95nx / v95mx / v95pb / v95drv / v95pd4 / … / v94a 同 cave 0x2900 + 同洞 0x17800 → **必须拔电池冷启动**后再装（stage 会拒绝旧包 live；半装/洞脏也会拒）。
2. **`--allow-stale` 只用于安装验证**：正常录制洞预读须全 0；带上旧计数 read 不可当次。`--allow-baseline-mismatch` 只因 A+T0 的 `t0_63` 常 0xFFFF。
3. **单批 A 没有 B**：`APPLIED=2` 才对；若只装 desc0 或 desc1 → 半装 → 拔电池重来。
4. **读数时机**：装完 → 电源周期（不拔电池）→ 录 10 s → 电源周期 → 服务模式读；**拔电池会清 DRAM（cave/洞）**。
5. **`s74` 是 hook 时（0x37DF60 调用前）快照**，不一定等于上一轮 y1 站的 S74；稳态应一致。若差 1 拍，以 `last_T`/`last_s16` 判。
6. **cave 余 16 B**：没有 t1 第二站；「0 是真零还是 t1=0 伪零」不可分（写结论要带这句）。
7. **`n_s16` 口径**：只数 0x381160（0x37DF60 唯一 caller）；不是 nelem/候选格数；与 757(main) 对账，不是 116850。
8. **read 前先看 `cave_ok`**：false → `PROBE_BLIND` 勿判读。
9. **不**改门限/表/公式/写点；不写 NAND；无 MMIO；异常拔电池。
10. 计时：一轮 60p 约 10–15 min（六项+g3thr+本包+录+读），30p 另约 8–12 min。

---

## 6. 本包产物（`work/s9port/probe/v95s16/`）

`build_v95s16.py/.json/.log`・`cave_v95s16_code.bin`(856B)・`cave_v95s16_merged.bin`(856B)・`payload_{new,desc,exp_stock}_a.bin`・`disasm_v95s16.txt`・`unicorn_test.py`・`read_v95s16.py`・`stage_v95s16.py`・`stage_sim_test.py`・`SELFTEST_v95s16.txt`・`README_v95s16.md`・`NOTES.md`・`sample_{raw,read}_*_OFFLINE`（4 个合成样例）・`sess79.py`。
离线复跑：`build_v95s16.py` → `unicorn_test.py` → `read_v95s16.py --self-test` → `stage_v95s16.py --offline-final` → `stage_sim_test.py`（全 PASS，`SELFTEST_v95s16.txt`）。
