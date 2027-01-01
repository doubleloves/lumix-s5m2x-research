# round11 · u276 · v95sb — stage B invalid 4 条件归因 上机计划 / 判读速查

> 2026-12-17｜u276-sbprobe｜**全程离线**：未连相机、未 `--apply`、未写 NAND。
> 只新建 `work/s9port/probe/v95sb/` 与 `work/round11/sb_probe_plan.md`。
> 地址口径：`file` = app 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。
> 回答：v95cg 之后 —「过了 PBLM 门之后 **stage B 判 s16=0x7FFF（invalid）占 82%**」的 4 个条件各占多少？

---

## 0. 一页纸（先看这 16 条）

1. **一洞、三批 7 站、同批两读（h1−h0）**：`cave 668B / payload 672B`（limit 872，**剩 204B**）；洞 0x17800..0x17A00（**60 字段**）。
2. **不改任何阈值/行为**：全包只读；每站重放 stock 指令再回 next；SBINV 按 `w14` 分叉回 0x37A7C0/0x37A7B0（与原 `cbnz w14` 同义）。
3. **4 条件（全部在 0x37A7AC 可读）**：
   `invalid ⇔ (w14==0 ∧ R>2) ∨ (w11==0) ∨ (w11==1 ∧ R≠0) ∨ (w3==0)`
   `w11`=4 phase 中 `plane0≠0x7FFF` 个数；`w14`=其中 `plane1>0xC7(199)` 个数；`w3`=4×4 邻差组一致计数最大值（选相支 `0x37AA3C` 强制 1）；`R=u8[sp+0x12a+arg10]`（arg10=x20）。
4. **判据地址**：`0x37A7AC cbnz w14,0x37a7c0` → `0x37A7B4 ldrb w1,[x1,x20]`（R）→ `0x37A7B8 cmp w1,#2` → `0x37A7BC b.hi 0x37a7d4`（c1）；
   `0x37A7C0 cmp w11,#1 / b.eq 0x37aba0`；`0x37A7C8 cmp w11,#0; ccmp w3,#0,#4,ne; b.ne 0x37aae4`（valid）；
   `0x37ABA0..0x37ABAC`（`ldrb R; cbz R,0x37a7c8; b 0x37a7d4`）→ c3。
   invalid 写点 `0x37A7D8/0x37A7EC s16=0x7FFF` + `0x37A800/0x37A804 u32=3`。
5. **4 条件 4-bit mask（flags=0 惯例）**：bit0=c1, bit1=`w11==0`, bit2=`w11==1∧R≠0`, bit3=`w3==0`；**mask=0 ⇔ valid**；
   16 桶 `sb_mask_h_0..15`。**重叠口径**=4 条各自独立计（同一条 eval 可命中多 bit）；**互斥口径**按原厂分支优先级
   `p1=c1 → p2=¬c1∧c3 → p3=¬c1∧¬c3∧c2 → p4=¬c1∧¬c3∧¬c2∧c4`，`p1+..+p4=inv`（read 两套都给）。
6. **站（7）**：A 批 `sbinv 0x37A7AC` / `sbinvbr 0x37A7D4` / `sbvalid 0x37AAE4` / `sbu32 0x37AB6C`（+cave）；
   B 批 `sbblk 0x37A3FC` / `scanh 0x3806EC`；C 批 `sbfn 0x379AF4`。
7. **直计验证**：`sb_eval_n`（0x37A7AC 命中=每格评估数）、`sb_inv_n`（0x37A7D4）、`sb_valid_n`（0x37AAE4）。
   硬校验：`eval == inv + valid`；`Σmask[1:] == inv`；`mask[0] == valid`；`Σu32_0..2 == valid`；`u32_3 = inv`，四档和 == eval。
8. **直方图**：`sb_w11_h_0..4`、`sb_w14_h_0..4`、`sb_w3_h_0..4`、`sb_w6_h_0..3`（0 / 1..0x9F / 0xA0..0xC7 / ≥0xC8 = u32 阈对齐）、
   `sb_r_h_0..7`（0,1,2,3,4,5..8,9..16,≥17）；`Σw11/Σw14/Σw3/ΣR`（Σw11 可与 gate 的 `nb7c` 联动看量级）。
9. **u32 三档**：`sbu32` 在 `0x37AB6C cmp w6,#0xC7` 处计 `sb_u32_0/1/2`（>0xC7 / 0x9F<w6≤0xC7 / ≤0x9F）；u32=3 由 `sb_inv_n` 给。
10. **record score 对账（`scanh` @0x3806EC）**：`ldrh w2,[x1,#0x14]`（record+0xC）四桶
    `scanh_le3c` / `scanh_3d_7ffe` / `scanh_7fff` / `scanh_neg`（≥0x8000；**ldrh 无符号 → 负 s16 也算 skip_score**）。
    `skip_n = 3d_7ffe + 7fff + neg`；同窗 `scanh_n` 应 ≈ v95cg `463,774`，`skip_n` ≈ `379,796`，`le3c` ≈ `83,978`。
11. **`skip_score × ? = invalid`**：read 的 `analysis.ratios.invalid_over_cg_skip = sb_inv_n / 379796`（v95cg 参考）；
    `invalid_over_skip = sb_inv_n / skip_n`（同窗）。`scanh_7fff/skip`、`scanh_3d_7ffe/skip`、`scanh_neg/skip` 把 skip 拆开。
12. **入口**：`sbfn_n`（0x379AF4，每次 0x379AE0 调用 1 次）· `sbblk_n`（0x37A3FC block/face 循环）· `sb_eval_n`（格评估）。
    read 给 `eval_per_blk`、`eval_per_fn`、`blk_per_fn`（应 1..2 量级）。
13. **读侧**：`read_v95sb.py --apply --snapshot h0` → 录 → `--apply --h0 h0 --out h1` → `h1−h0`。
    **clean 判据**：h0 存在、无负 delta、`delta.sb_eval_n>0` → `SB_WINDOW_CLEAN`。h0 应为安装后立刻读（预期全 0）。
14. **conclusion**：`PROBE_BLIND` / `NO_HOOKS_HIT` / `SB_WINDOW_DIRTY` / `SB_MASK_RECON_MISMATCH` /
    `SB_VALID_ALL` / `SB_INVALID_DOM_{W14,W11_EQ0,W11_EQ1_RNE0,W3_EQ0}`（互斥 share≥50%）/ `SB_INVALID_SPLIT`。
15. **验收**：build audit（167 insns、sp 0 写、flagsets 14、footprint ok）· Unicorn **52** · read self-test **16** ·
    stage offline **30** · stage_sim **18** = **116 PASS / 0 FAIL**（`SELFTEST_v95sb.txt`）。
16. **互斥/回滚**：同 cave 0x2900 + 同洞 0x17800 与 v95cg/v95nx/v95fp/… 互斥 → **必须拔电池冷启动**；
    stage 门禁拒旧包 live；回滚=拔电池/完全断电；**不写 NAND**。

---

## 1. 站点 / 字段 / 哈希（`build_v95sb.json` 的 `hooks` 为权威）

| key | file | stock | hook_word | entry_va | 批 | 采什么 |
|---|---:|---:|---:|---:|---|---|
| sbinv | `0x37a7ac` | `0x350000ae` | `0x17f22055` | `0x11ca38900` | A | 4 条件归因：mask16 + w11/w14/w3/w6/R 直方图 + Σ + eval_n |
| sbinvbr | `0x37a7d4` | `0x2a0f03e0` | `0x17f220a4` | `0x11ca38a64` | A | invalid 分支直计 `sb_inv_n`（重放 `mov w0,w15`） |
| sbvalid | `0x37aae4` | `0x79400201` | `0x17f21fe9` | `0x11ca38a88` | A | valid 分支直计 `sb_valid_n`（重放 `ldrh w1,[x16]`） |
| sbu32 | `0x37ab6c` | `0x71031cdf` | `0x17f21fd0` | `0x11ca38aac` | A | valid 支 u32 三档；重放 `cmp w6,#0xC7`（NZCV==stock） |
| sbblk | `0x37a3fc` | `0x52800001` | `0x17f221bd` | `0x11ca38af0` | B | block/face 循环入口 `sbblk_n`（重放 `mov w1,#0`） |
| scanh | `0x3806ec` | `0x79402822` | `0x17f2090a` | `0x11ca38b14` | B | record score 四桶 + `scanh_n`（重放 `ldrh w2,[x1,#0x14]`） |
| sbfn | `0x379af4` | `0xaa0103f8` | `0x17f22421` | `0x11ca38b78` | C | 函数入口计数 `sbfn_n`（重放 `mov x24,x1`） |

**哈希**：

| 项 | 值 |
|---|---|
| version / rev | `v9.5-sb` / `v95sb` |
| probe_hash | `004472817755c4d9ccf8cadd73ca944f76ebc2a1f4161fb8921f18f4d1322f03` |
| cave code sha256 | `cc8c796e6de98a73e93238d12d4226f28055734d099cfd05172ea8015b5d516d` |
| cave payload sha256 | `779d97ec19fc696dfa7865dbe7b66625dd654c7ac665485e0c41670d3f65ca52` |
| cave | file `0x2900` / VA `0x1_1CA38900` / PA `0x4_1CA38900`；code 668 B / payload 672 B / pad 4；limit 872 B（0x2C68 止） |
| 批 A | 5 desc（cave+4 站）；NEW 688 B sha `54314553…`；DESC 80 B sha `a87d9645…` |
| 批 B | 2 desc（sbblk/scanh）；NEW 8 B sha `be78a164…`；DESC 32 B sha `af361ac6…` |
| 批 C | 1 desc（sbfn）；NEW 4 B sha `015e9122…`；DESC 16 B sha `f4cc8c87…` |
| 洞 | 0x17800..0x17A00（512 B）；60 字段（0x000..0x0F4）；read_len 512 |
| 站点 | 7 = A 4 + B 2 + C 1（+cave 在 A） |
| 旧包元数据 | PREVS 动态（含 v95cg/v95fp/v95nx/…，≥25 个）+ prev_v93b；**不内嵌 restore** |

**洞布局**：

| 区间 | 字段 |
|---|---|
| 0x000 / 0x004 / 0x008 | `sb_eval_n` / `sb_inv_n` / `sb_valid_n` |
| 0x00C / 0x010 | `sbfn_n` / `sbblk_n` |
| 0x014..0x01C | `sb_u32_0/1/2` |
| 0x020..0x030 | `scanh_n` / `scanh_le3c` / `scanh_3d_7ffe` / `scanh_7fff` / `scanh_neg` |
| 0x034..0x03C | `sb_sum_w11` / `sb_sum_w14` / `sb_sum_w3` |
| 0x040..0x07F | `sb_mask_h_0..15`（4-bit mask；**0=valid**） |
| 0x080..0x093 | `sb_w11_h_0..4` |
| 0x094..0x0A7 | `sb_w14_h_0..4` |
| 0x0A8..0x0BB | `sb_w3_h_0..4` |
| 0x0C0..0x0CF | `sb_w6_h_0..3` |
| 0x0D0..0x0EF | `sb_r_h_0..7` |
| 0x0F0 | `sb_sum_R` |

---

## 2. 上机命令（同批两读：6 项 + g3thr_100 → v95sb A/B/C → 读 h0 → 电源周期 → 60p 录 10 s → 电源周期 → 服务 → 读 h1）

> **⚠ 同 cave 0x2900 + 同洞 0x17800 与 v95cg/v95nx/v95fp/… 互斥 ⇒ 必须拔电池冷启动**。
> 所有 `--apply`：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同一 boot 内完成。
> 前置 6 项 + g3thr_100 与 v95cg 完全相同（同补丁栈）。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E 0→1（PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 7) NOP-2 @0x38969C（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1
# 8) g3thr_100（G3 阈值 150→100；--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/g3thr_100/build_g3thr_100.json --apply --flags 1

cd work/s9port/probe/v95sb
PY=../../../../.venv-mac/bin/python

# 9) sb 批 A（cave + sbinv/sbinvbr/sbvalid/sbu32；5 desc；NEW=688 B）
$PY stage_v95sb.py --plan-only
$PY stage_v95sb.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=5；cave=pkg；A 4 站=pkg；B/C=stock
# 10) sb 批 B（sbblk/scanh；2 desc；NEW=8 B）
$PY stage_v95sb.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#    期望：APPLIED=2；A+B 6 站均 pkg
# 11) sb 批 C（sbfn；1 desc；NEW=4 B）
$PY stage_v95sb.py --apply --batch c --wait-done 60 --allow-baseline-mismatch
#    期望：APPLIED=1；7 站全 pkg；cave=pkg

# 12) ★ 立刻读洞 h0（第一读；不要再录/不要再触发）
$PY read_v95sb.py --apply --mode 60p_rec --snapshot <workdir>/work/round11/sb_read_h0.json
#    看 cave_ok=True；h0 预期全 0（安装期若触发，后面 h1−h0 差分）

# 13) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：不预览；AF-C 不半按、目标动、F1.8；录 10 s → 停止
# 14) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读 h1（差窗）
$PY read_v95sb.py --apply --mode 60p_rec \
  --h0 <workdir>/work/round11/sb_read_h0.json \
  --out <workdir>/work/round11/sb_read_h1.json
```

- `--flags 1`：NOP-1/NOP-2/g3thr_100 用；本包 `_arm_batch` 内部已写 `MB_FLAGS=1`。
- 回读校验：cave PA `0x4_1CA38900` 起 672 B = `cave_v95sb_merged.bin`；7 站 hook 字见 §1。
- A+B+T0 常 `t0_63=0xFFFF` ⇒ 需 `--allow-baseline-mismatch`；正常录制**不要** `--allow-stale`。
- **回滚**：拔电池/完全断电冷启动即清 DRAM cave/hooks/洞；不写 NAND、不持久化；异常立即拔电池。
- 三批顺序（`--batch auto` 会自动 A→B→C；显式逐批更稳，每批等 `--wait-done`）。
  中途失败：**不要**接着装后批（门禁会拒）；补装可用同一 `--batch`（已装站会 skip）；半装混合态 → 拔电池冷启动重来。

---

## 3. 判读速查（30 秒）

### 3.1 先看 `conclusion`

| conclusion | 含义 | 下一步 |
|---|---|---|
| `PROBE_BLIND` | cave 读回 != 本包 → 不可判读 | 重跑 stage；确认 cave 未被旧包覆盖 |
| `NO_HOOKS_HIT` | 洞全 0：没触发 | 查 stage APPLIED、h0 是否全 0、录后是否断电 |
| `SB_WINDOW_DIRTY` | h1−h0 不像干净录制窗（负差或 delta.eval=0） | 看 `analysis.delta`、h0 是否安装后立即读 |
| `SB_MASK_RECON_MISMATCH` | mask 与直计不符（eval≠inv+valid / Σmask≠inv / mask0≠valid） | **先查数据**（读错/桶混/半装）；勿直接信归因 |
| `SB_VALID_ALL` | inv=0 且 valid>0（不太可能） | 看 w11 分布 |
| `SB_INVALID_DOM_<X>` | 互斥主因 X 占 invalid ≥50% | 见 3.2 |
| `SB_INVALID_SPLIT` | 无单一主因（share<50%） | 看 `reasons` 的 mask16 与 p1..p4 |

### 3.2 `SB_INVALID_DOM_<X>` 的 X ↔ 4 条件

| X | 条件 | 物理解读 |
|---|---|---|
| `W14` | `w14==0 ∧ R>2` | 4 个 phase 没过「plane1>199」计数门，且 R>2（w14 门） |
| `W11_EQ0` | `w11==0` | **4 个 phase 的 plane0 全 0x7FFF**（gate 全灭 → 无有效 plane0） |
| `W11_EQ1_RNE0` | `w11==1 ∧ R≠0` | 只有 1 个有效 plane0，且 R≠0 → invalid（w11==1 特殊支） |
| `W3_EQ0` | `w3==0` | 一致计数=0（w11≥2 或 w11==1∧R==0 时的 w3 门） |

> 互斥口径按原厂分支优先级：W14 → W11_EQ1_RNE0 → W11_EQ0 → W3_EQ0。
> 独立口径：`SB_INVALID_DOM_*` 不含独立计数；看 `reasons` 的 `[4COND indep]` / `analysis.c1..c4`。
> 若 `SB_MASK_OVERLAP` 出现：mask16 里有 >1 个 bit 同置的 eval（multi 计数在 `analysis.multi_mask_n`）。

### 3.3 直方图 codes

- `SB_W11_ZERO_DOM` / `SB_W11_POS_DOM`（w11 众数=0 / >0）、`SB_W14_ZERO_DOM/POS_DOM`、`SB_W3_ZERO_DOM/POS_DOM`
- `SB_W6_ZERO_DOM`（w6==0，无被选 phase）、`SB_W6_LE9F_DOM`（w6≤0x9F → u32=2）、
  `SB_W6_MID_DOM`（0xA0..0xC7 → u32=1）、`SB_W6_HI_DOM`（≥0xC8 → u32=0）
- `SB_VALID_PRESENT` / `SB_VALID_ABSENT`；`SB_VALID_RATE_GE50` / `SB_VALID_RATE_1_50` / `SB_VALID_RATE_LT1`
- `SB_SCANH_SKIP_DOM`（skip/scan ≥80%）、`SB_SCANH_7FFF_DOM`（0x7FFF 占 skip ≥50%）
- 对账：`SB_MASK_RECON_OK`、`SB_U32_TIER_OK`、`SB_ENTRY_OK`（以及 `_MISMATCH` 版本）
- 窗口：`SB_WINDOW_CLEAN/DIRTY/NOH0`；`SB_MASK_OVERLAP`；`PROBE_BLIND`；`NO_HOOKS_HIT`

### 3.4 一枪判定树

```
1) conclusion = PROBE_BLIND / NO_HOOKS_HIT → 先修安装；SB_WINDOW_DIRTY → 看 delta。
2) 查 [CHECKS]（reasons 末行）与 analysis.checks：eval==inv+valid? Σmask==inv? mask0==valid?
   Σu32_0..2==valid? 不通 → SB_MASK_RECON_MISMATCH，先别下结论。
3) 看 [4COND excl]：w14 / w11==1&R!=0 / w11==0 / w3==0 的 p1..p4 谁是主因（share）。
   · w11_eq0 主导 → 4 phase plane0 全 0x7FFF：与 v95cg gate（nb7c=127,154）对照；Σw11 vs nb7c。
   · w14 主导     → plane1>199 的 phase 数为 0（w14 门）+ R>2。
   · w11_eq1_rne0 → w11==1 特殊支：R 非 0 即 invalid；看 R hist 的 0 占比。
   · w3_eq0       → 一致计数 0（w11≥2 的少数好格也可能死在这）。
4) 看 [HIST w11/w14/w3] 与 [HIST w6/R]：均值（Σ/ eval）与模式；w6 分档与 u32=[u32_0,u32_1,u32_2] 是否自洽。
5) 看 [ENTRY]：sbfn_n（=0x379AE0 调用）→ sbblk_n → eval；eval/blk 应 ≤779（41×19），eval/fn 量级=blk/fn×eval/blk。
6) 看 [SCANH] 与 [RECON vs v95cg]：
   · scanh_n vs 463,774（v95cg）：同窗应量级同；差太大 → 窗口/状态不同，不可直接乘。
   · skip_n vs 379,796；le3c vs 83,978（v95cg 的 skip_u32+accept）。
   · invalid_over_cg_skip = sb_inv_n/379796 → 这就是「skip_score × ? = invalid」的 ?；
     invalid_over_skip = sb_inv_n/skip_n（同窗）；7fff/skip 与 3d_7ffe/skip 拆 skip 的成分。
```

### 3.5 对账 / warning（read 自动报）

- `eval == inv + valid`；`Σmask[1:] == inv`；`mask[0] == valid`；`Σw11.. == eval`；`Σk·hist[k] == sum_*`；
  `Σu32_0..2 == valid`；`Σu32_0..3 == eval`（u32_3 = sb_inv_n）；`scanh_le3c+skip == scanh_n`；`p1+..+p4 == inv`。
- 若 `h0` 非零：read 会在 warnings 里列 `h0 非零字段: ...`（h0 预期全 0；差分仍按 delta 用）。
- 若 delta 出现负值：`warnings` 列字段 → 先查（h0/h1 读错 / 换 boot / 半装）。
- v95cg 参考（不同窗，量级参考）：`skip_score 379,796 / scan_total 463,774 / accept 0 / pick_null 5,281 /
  code5 1,095 / y1 1,046 / e390 1,205 / w27p 484,480 / nb7c 127,154 / patb 169,333 / v6e 239,660`。
- **量级预判（不写死，由 read 实测）**：若本轮 `sb_eval_n ≈ y1×779 = 1046×779 = 814,834` 且 invalid/eval≈82%，
  则 invalid≈668,000 → `invalid/skip_score ≈ 668000/379796 ≈ 1.76`。**"skip_score × ? = invalid" 的 ? 由
  `ratios.invalid_over_cg_skip`（对 v95cg 的 379,796）与 `ratios.invalid_over_skip`（同窗 scanh skip）实测给出**；
  同时看 `sevenf_over_skip` 与 `scanh_3d_7ffe/skip_n`、`scanh_neg/skip_n` 判断 skip 里是 0x7FFF 还是 valid-but-s16>60 占多。

---

## 4. 验收数字（`SELFTEST_v95sb.txt`）

| 项 | 结果 |
|---|---|
| build + 静态审计 | OK：cave code 668 / payload 672 / pad 4 / limit 872（余 204 B）；A 5 desc NEW 688；B 2 desc NEW 8；C 1 desc NEW 4；**167 insns，sp 写 0，flagsets 14，footprint 全 ok** |
| `unicorn_test.py` | **52 PASS / 0 FAIL**：SBINV 4 条件/mask/直方图/分流；**stock 判据 500 组穷举**；SBU32 NZCV==stock cmp；重放/落点；哨兵寄存器；洞边界；同洞串跑平衡 |
| `read_v95sb.py --self-test` | **16 PASS / 0 FAIL**：layout、derive、互斥/独立、CLEAN、mask 破坏、4 主因、BLIND |
| `stage_v95sb.py --offline-final` | **30 PASS / 0 FAIL**：三批 desc/布局/哈希/门禁/审计/落点/偏移 |
| `stage_sim_test.py` | **18 PASS / 0 FAIL**：假相机三批装/幂等/依赖/旧包/baseline/新洞脏/cave 脏/半装/read+CLEAN+DIRTY |
| **合计** | **116 PASS / 0 FAIL** |

---

## 5. 风险 / 回滚 / 边界 / 不投

- **同址互斥**：cave 0x2900 + 洞 0x17800 与 v95cg/v95nx/v95fp/… 相同 → 必须**拔电池冷启动**；stage 门禁
  会拒绝「旧包 live」「cave 脏值」「半装混合态」「新洞非零（--allow-stale 才可越过）」。
- **回滚**：拔电池/完全断电；不写 NAND；不 --apply 则完全不碰相机。
- **已保证**：只读；无 MMIO；无 bl；SP 不写；clobber 严格限 dead 集；stock 重放（含 NZCV）。
- **边界（诚实）**：
  - 没装 gate 站（w27p/g3p/…）→ gate↔invalid 只能和 **v95cg 上一窗** 数字做量级比较（不同窗）；Σw11 只是间接。
  - 没采 invalid s16 写点直计 / s16 实际值 / w0 / path B；w3 的语义沿用 u232（未逐指令重解 w28 阈值）；R 的物理语义未证。
  - `scanh` 的 record score 只是 0x3806EC 处 u16 的直读（4 桶），不含 u32 滤（`skip_u32` 未重测）。
  - 只跑 60p_rec（同 v95cg）；30p 需另一次上机。
  - 如果 live 直计/恒等对不上，read 报 `SB_MASK_RECON_MISMATCH`，归因结论降级，先修数据。
- **不投**：不改任何阈值/门/表；不把 w11 归因直接当修法；不改 `0x37A7AC–0x37A7D4` 或 u32 LUT；
  不在未读 live 前动 gate 阈值；不碰 S+A4/desc/block；不写 NAND；不乱发 `--allow-stale`。

---

## 6. 文件

```
work/s9port/probe/v95sb/
  build_v95sb.py  read_v95sb.py  stage_v95sb.py  unicorn_test.py  stage_sim_test.py  sess79.py
  cave_v95sb_{code,merged}.bin  payload_*_{a,b,c}.bin  disasm_v95sb.txt
  build_v95sb.json / build_v95sb.log  SELFTEST_v95sb.txt
  README_v95sb.md  NOTES.md  sample_*_{SYNTH_OFFLINE}
```

快速复跑：
```bash
cd work/s9port/probe/v95sb && PY=../../../../.venv-mac/bin/python
$PY build_v95sb.py && $PY unicorn_test.py && $PY read_v95sb.py --self-test \
  && $PY stage_v95sb.py --offline-final && $PY stage_sim_test.py
```
