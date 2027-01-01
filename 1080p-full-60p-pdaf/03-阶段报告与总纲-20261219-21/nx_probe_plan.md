# round11 · v9.5-nx 上机计划 —— nbb8 中段 4 门分裂 + v6/v8/w16 直方图 + GATE S+A4↔arg10 同拍 + 最小 Y1

> 2026-12-16｜**离线设计**：未连相机、未运行 `--apply`、未写 NAND。只新建 `work/s9port/probe/v95nx/` 与本文件。
> 依据：u231 `gate_block_deep.md`（4 门分裂、nb7c 493×）、u233 `elem_stats_deep.md`（v6/v8/w16、v8=round(v4/64)、S+A4↔arg10 矛盾）、u207、u224。
> 地址口径：file = 镜像偏移；VA=file+`0x1_1CA36000`；PA=VA+`0x3_00000000`。探针细节见 `work/s9port/probe/v95nx/README_v95nx.md`。
> **本包全部离线验收 PASS**：build 审计（0 sp 写 / 0 标志写 / 218 insns / footprint ok）・Unicorn 34・read self-test 31・stage offline 32・stage_sim 21 = **118 PASS / 0 FAIL**（`SELFTEST_v95nx.txt`）。

---

## 1. 一枪要回答什么（按优先级）

| # | 问题（u231/u233 的 open 点） | 本包读数 | 判据 |
|---|---|---|---|
| 1 | **nbb8 的 5 个来源谁占大头？**（u231 说"主体是比较门块，主嫌 G3"，但只是 ◇ 界） | 8 个 per-face 计数：`w27p g3p vap vcp dfail v6e patb nb7c`；逐段差 → `g3fail / vafail / vcfail / nbcond / tfail / v6fail / nbb8` | `g3fail≥80%`→`NX_G3_DOM`；`vcfail≥50%`→`NX_VC_DOM`；`v6fail≥50%`→`NX_V6_DOM`；否则 `NX_MIXED` |
| 2 | **v6 是 60p 的因吗？**（493× nb7c 差；u233 猜 60p v6≠0 普遍） | `v6h[0..3]`（×2 face，nelem 全体）+ `v6fail/v6e` + `nb7c/w27p` | `V6_NONZERO_MAJOR` + `NB7C_RARE` → 支持；`V6_ZERO_MAJOR` → 不支持 |
| 2b | **w16 150→100 能放多少？**（u233 说无分布不可算） | `w16h[0..4]`（**全体 w27pass**：<100 / 100–149 / 150–199 / 200–299 / ≥300）；`sum(2..4)==g3p` | bucket1（100–149）体量 + 其余门条件率 → what-if 上界 |
| 2c | **v8 双尾/range/delta 复核** | `v8h[0..16]`（v8>>1 桶）；归并 low≤7 / inrange8..24 / delta14–18 / high≥25 | 与 u231 的 38.55%/41.51% 对照 |
| 3 | **plane0 真几乎全 invalid？**（u231 的衔接假设） | `u32h[0..2]` + `inv_n`（s16=0x7FFF 写点）→ `u32.invalid_frac` | `U32_INVALID_DOM`（>50%）；与 nb7c 塌一致 |
| 4 | **S+A4 ↔ arg10 同拍**（解 u233 #5 的 sa4/arg10 时序矛盾） | GATE 同拍：`gate_sa4h[0..15]`（desc[0]=S+A4）+ `gate_a10h[0..3]` + `gate_a11h[0..3]` + last(row,a10,a11) | `a10h[1]==sa4h[1]` → `SA4_A10_MATCH`（desc 表 row1→a10=1）；反之为 MISMATCH |
| 5 | **最小 Y1**（state 对照） | `s78h[0..7]`、`s98h[0..7]`、`sa8,sac,s74,sb0,sd0` last | 与 v95mx 60p（1255 帧）对比；S78 main = s78h[0]+s78h[1] |
| 6 | **v6 语义**（静态） | README §七：位域 / 4 提取点 / 2 消费者 / 阈值顺序比较；候选 A（质量类别）/B（相位低位）… | v6 桶形态裁决（见 §6 决策树） |

---

## 2. 站点 / 字段（权威 = `v95nx/build_v95nx.json`；字节表 = README §二）

13 站点两批（**必须先 A 后 B，同一次 boot**）：

**批 A（cave + 7；NEW=900B；DESC=128B；applied 期望 8）**
`w27p 0x714AE4`（w27pass + w16 5 桶）、`g3p 0x714B0C`、`vap 0x714B34`、`vcp 0x714B4C`、`dfail 0x714B64`、`v6e 0x714B6C`、`patb 0x714C28`
**批 B（6；NEW=24B；DESC=96B；applied 期望 6）**
`nb7c 0x714B7C`、`elem 0x714A70`（v6 4 桶/v8 17 桶/last 12×u16）、`gate 0x382148`（sa4↔a10/a11）、`y1 0x389AFC`、`u32s 0x37AB6C`、`inv 0x37A7D4`

**cave / 洞 / 哈希**
- `cave 0x2900..0x2C68`，**code 872B / payload 872B（pad 0，limit 872 用满）**；`code_sha256=payload_sha256=80c45d468ce955c4e46540b255bb110052d2f18ce4aeebf0da54425a0c9e0d82`
- 洞 `read_span=[0x17800,0x17A00]`（**read_span，不用 read_range**），122 字段到 0x1FF；`w27p` 在 `0xF8/0xFC`、`w16tmp 0xF0`、v6h 0x048、v8h 0x068、w16h 0x140、last 0x100/0x120、GATE 0x16C、u32h 0x1B8、inv 0x1C4、Y1 0x1CC。
- `probe_hash = fea2308f057836cec6eaa8a916855de43623186239bcf374386832d6af24e612`
- **PREVS=21**（v95mx 的 20 + prev_v95mx）；`overlaps_prev`：**v95pb 4 站**（`0x382148 0x714a70 0x714b7c 0x714c28`）、**v95mx 3 站**（`0x37a7d4 0x37ab6c 0x389afc`）、v95pd3/pd4/drv 的 `0x382148` ⇒ **必须拔电池冷启动**；旧包 live 一律拒绝。

**每个站点都是"重放 stock + b next"**：除 GATE（stock `ldr x0,[sp,#0xd0]` 在入口重放）与 W27P（stock `str x22,[sp,#0x18]` 在入口重放）外，stock 在 exit 重放。无 MMIO / 无 bl / 无 sp 写 / 无标志写（U32S 单独重放 `cmp w6,#0xc7` 保 flags，Unicorn 已验）。

---

## 3. 上机命令（60p 组 6 项 + 本包；30p 组；不写 NAND；禁 PLAY+半快门；异常拔电池）

> **60p 组**：拔电池冷启动 → **G1 装 EL3 写桩** → **361 A/B** → **T0** → **A0** → **SDM18+0x8E** → **NOP-1 @0x37DCE8** → **NOP-2 @0x38969C** → **本包批 A → 批 B**。
> **30p 组**：拔电池冷启动 → G1 → 361 A/B → T0 → A0（**不装** SDM18/NOP-1/NOP-2）→ **本包批 A → 批 B**。
> 每个 `--apply`：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同一 boot 完成；**电源周期（不拔电池）**后录制；服务模式读；**拔电池=回滚**。

```bash
cd <workdir> && source work/mac/env.sh && PY=.venv-mac/bin/python

# ===== 60p 组 6 项 =====
# 0) 拔电池冷启动
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E 0→1（PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 6b) NOP-2 @0x38969C（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1

# ===== 本包：批 A → 批 B（60p 组与 30p 组相同；先各拔电池冷启动+前 6 项） =====
cd work/s9port/probe/v95nx && PY=../../../../.venv-mac/bin/python
$PY stage_v95nx.py --plan-only                      # 只打印，不连接
$PY stage_v95nx.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=8；cave=pkg；A 7 站=pkg；B 6 站=stock；新洞预读全 0
$PY stage_v95nx.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=6；A 7 + B 6 全 pkg；cave=pkg
# 回读：cave PA 0x4_1CA38900 起 872B = cave_v95nx_merged.bin；13 hook 字见 build_v95nx.json
# A+B+T0 常 t0_63=0xFFFF ⇒ 需 --allow-baseline-mismatch；正常录制不要 --allow-stale

# 10) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：不预览；AF-C 不半按、目标动、F1.8；录 10 s → 停止
# 11) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读（~350 次 0x48）
$PY read_v95nx.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/nx_read_60p_rec.json

# ===== 30p 组（单独冷启动；不装 SDM18/NOP-1/NOP-2；361 A/B+T0+A0 同） =====
# 拔电池冷启动 → G1 → 361 A/B → T0 → A0 → 批 A → 批 B → 电源周期
# 普通模式 FULL 16:9 29.97p：预览 AF-C 10 s + 录 10 s → 停止 → 电源周期 → 服务模式
$PY stage_v95nx.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95nx.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
$PY read_v95nx.py --apply --mode 30p \
  --out <workdir>/work/round11/nx_read_30p.json

# 离线复读（无相机）
$PY read_v95nx.py --raw sample_raw_60p_NX_G3DOM_SYNTH_OFFLINE.bin --mode 60p_rec --cave-file cave_v95nx_merged.bin
$PY read_v95nx.py --raw sample_raw_30p_NX_MIXED_SYNTH_OFFLINE.bin --mode 30p --cave-file cave_v95nx_merged.bin
```

**上机注意**：A+B 必须同一 boot（B 依赖 A 的 cave 在 DRAM）。服务模式读之前先**电源周期（不拔电池）**保住 cave/hook；拔电池会清 DRAM。
若 stage 报 `旧包 live` → 拔电池冷启动重来（本包与 v95pb/v95mx 等大量同址同洞，不可叠加）。

---

## 4. 判读速查（`read_v95nx.py` 直接给 `verdict.conclusion/codes/reasons`）

### 4.1 nbb8 五等分（核心）

```
g3fail = w27p − g3p      # G3 失败 = w16 未过阈(BOTH 支同 150)
vafail = g3p − vap       # vA ≥ vE
vcfail = vap − vcp       # vC ≥ v10
nbcond = vcp − dfail     # delta 通过（=进 0x714BE0）
tfail  = v6e − dfail     # t 内层未中（→0x714B6C）
v6fail = v6e − nb7c      # 到 v6 终门但 v6≠0
nbb8   = g3fail + vafail + vcfail + v6fail  ==  w27p − patb − nb7c  （read 会 warning 对账）
```
- 自动结论 `conclusion`：`NX_G3_DOM` / `NX_VC_DOM` / `NX_VA_DOM` / `NX_V6_DOM` / `NX_MIXED`。
- **要写进结论的**：`g3fail/vafail/vcfail/v6fail` 的**绝对数 + 占 w27pass 百分比**；`nbcond`、`npatB`、`nb7c`、`deltafail`、`tfail`。
- 若 `NX_G3_DOM`：u231 的 G3 主嫌从 ◇ 转 ◆ → 下一步看 w16 桶（§4.2）；
  若 `NX_VC_DOM`：u233 的 vC<v10 方向/饱和问题（无 EEP，转数据面）；
  若 `NX_V6_DOM`：v6 终门是主因（但注意 v6fail 的分母是门后样本）。
- 残差：`nbb8 − (w27p−patb−nb7c)` 应≈0；>1% warning（计数 RMW 丢更新）。

### 4.2 w16 5 桶（**全体 w27pass**）

`w16h = [<100, 100–149, 150–199, 200–299, ≥300]`（`hist.w16.total`）。
- 对账：**`sum(w16h[2:]) == g3p`**（G3 通过者 = w16>150 者）→ read 的 `W16_PASS_BUCKETS_OK`。
- **150→100 what-if 上界**：`w16h[1]`（100–149）是"若阈值降到 100 会新过 G3 的池"；`w16h[0]`（<100）降 100 也够不到。
  若降到 100 则新 G3 通过池 ≈ `g3p + w16h[1]`；再乘「其余 4 门条件通过率」（从 `nbcond/g3p`、`nb7c/…` 算）给 nbcond/nb7c 的上界（◇，条件率可能变）。
- 若 `w16h[1]` 远大于 `w16h[2]` → 150→100 值得一枪；若 `w16h[1]` 很小 → 阈值不是杠杆。
- 提醒：w16 桶的口径是 **w27pass**（不是全 nelem）——正好是 G3 的适用全体。

### 4.3 v6 4 桶 + nb7c

`hist.v6.total=[n0,n1,n2,n3]`（**全部 nelem**）。
- `V6_NONZERO_MAJOR`（n0<50%）/ `V6_ZERO_MAJOR`；`NB7C_RARE`（nb7c/w27p<0.1%）/ `NB7C_COMMON`。
- **支持 u233 假说**：60p `V6_NONZERO_MAJOR` + `NB7C_RARE` + `v6fail` 大，30p `V6_ZERO_MAJOR` + `NB7C_COMMON` → 60p plane0 塌是 v6 终门所致。
- **反证**：60p 也 `V6_ZERO_MAJOR` → v6 不是主因 → 看 `v6fail/v6e` 与 4 门拆分。
- 注意口径：v6 桶是 nelem（含 range/w27 失败者）；v6 终门是门后样本 → 若 hist 里 v6=0 很少但 `v6fail` 也小，说明到门者 v6 恰好都是 0。
- **不要**把 v6 桶当"60p v6 门失败率"（分母不同）。

### 4.4 v8 17 桶

`hist.v8.total`（v8>>1，i=0..16）+ `total_low/total_inrange/total_delta/total_high`（=0..3 / 4..12 / 7..9 / 13..16 之和）。
- 对账：`low+inrange+high == v6合计 == nelem`；`inrange ≈ w27pass`（差≈w27fail，未计）。
  历史对照：60p range=38.55%（f0 43.57/f1 33.30%）、30p 41.51%（42.88/40.07）。
- delta 带（14–18）应≈ `(vcp−dfail)` 的上游（w27pass 内 14–18 的人全被 delta 挡，同时进 dfail）。

### 4.5 GATE（S+A4 ↔ arg10 同拍）

- `gate_sa4h[0..15]` = desc[0]（=S+A4，行号）直方图；`gate_a10h[0..3]`=desc[+0xC]；`gate_a11h[0..3]`=desc[+0x10]；`last=(gate_lrow,gate_la10,gate_la11)` 同拍三元组。
- 静态 desc 表（u231/u233）：row0→a10=0,a11=1；row1→a10=1,a11=0；row2..9→a10=0。
- **判据**：`a10h[1] == sa4h[1]` → `SA4_A10_MATCH`（同拍一致）；否则 `SA4_A10_MISMATCH` + warning。
- 读法：
  * `SA4_A10_MATCH` + sa4h row0/row1 都有 → 同拍 arg10 确实由 desc 行给出（u231 的主路判断成立）；
    60p 若 sa4h 主要 row0 → 主路 block0（与 GATE 旧读数 [5020,0,…] 对照）；30p 若 row1 多 → 与该轮 sa4 读数对照。
  * 若 `a10h[1] ≠ sa4h[1]` → 同拍不同源/desc 表非 row1→1 → `last arg10=1` 可能来自 0x382C38 支（u233）。
  * `sa4_high>0`（row≥10）→ desc 表越界，warning。
- 注意：GATE 0x382148 的 live 频率 = u231 的 GATE（5020/1204 量级）；`sum(sa4h)` 应=sum(a10h)=sum(a11h)。

### 4.6 u32 / invalid / Y1

- `u32.hist=[h0(>0xC7), h1(0x9F<w6≤0xC7), h2(≤0x9F)]`，`inv_n`（0x37A7D4，s16=0x7FFF 写点）；`invalid_frac=inv_n/(sum+inv)`。
  60p 参考（v95mx）：**99.4% invalid**；`U32_INVALID_DOM` 若 >50%。
- Y1：`y1.n=sum(s78h)`（`y1_n` 字段恒 0，未挂）；`s78h[0..7]`；`s98h`；`sa8,sac,s74,sb0,sd0`；`main_n=s78h[0]+s78h[1]`。
  对照 v95mx 60p：Y1=1255 帧、S78 main 32/1397 (2.3%)；看本轮是否同型。
- read 会给 warnings（合计不等 / 负差 / 对账差>1%）；**先当计数丢更新/口径，别硬解释**。

### 4.7 合成样例（离线，不是 live）

- `sample_raw_60p_NX_G3DOM_SYNTH_OFFLINE.bin` → `NX_G3_DOM, V6_NONZERO_MAJOR, NB7C_RARE, U32_INVALID_DOM, SA4_A10_MATCH, W16_PASS_BUCKETS_OK`
- `sample_raw_30p_NX_MIXED_SYNTH_OFFLINE.bin` → `NX_MIXED, V6_ZERO_MAJOR, NB7C_COMMON, …`

---

## 5. 判读决策树（读完 `nx_read_60p_rec.json` / `nx_read_30p.json` 按此走）

```
① nbb8 五等分：
   g3fail 占 ≥80% ? ── 是 → G3 实锤（u231 ◇→◆）→ 看 w16 桶：
         w16h[1](100–149) 大 ? → 150→100 的 what-if 上界高 → 下一枪改 0x5C50/56 单字节（150→100）
         w16h[1] 小 ?        → G3 阈值不是主杠杆 → 看 vC/其他
   vcfail 占大头 ? ── 是 → vC<v10 方向/饱和（无 EEP）→ 转数据面（u233 的"错位/饱和"）
   v6fail 占大头 ? ── 是 → v6 终门（改 0x5C4F/55 1→4 的诊断）
   都不占 ? → NX_MIXED → 逐项看绝对数；nbb8 是混合池（u231 结论）
② v6 4 桶：V6_NONZERO_MAJOR ? + NB7C_RARE ? → 支持 u233「60p v6 坏 → plane0 塌」；否则 v6 不是主因
③ u32 invalid（>50%?）与 nb7c 是否同向塌：u32h_3/inv_n 高 + nb7c 低 → 一致
④ GATE：a10h[1]==sa4h[1] ? → 同拍一致（u231 主路）；否则看 last/arg10 来源（0x382C38）
⑤ w16 桶 sum(2..4)==g3p ? / v8 归并 == nelem ? / nbb8 对账 ≈0 ? → 先验对账再归因
⑥ 30p 对照：同读 nx_read_30p.json，比较 g3fail% / v6 桶 / nb7c / u32 invalid
```

**预期（◇，仅参考；不是结论）**：若 u231/u233 的推断成立，60p 会看到 `g3fail` 占 nbb8 大头、
`v6!=0` 占多数、`nb7c/w27p` 比 30p 低 2–3 个数量级、u32 invalid 高、GATE 以 row0 为主且 a10 匹配。
**若不符 → 以数据为准**（这正是本包的目的）。

---

## 6. v6 语义结论（静态；`README_v95nx.md §七` 全文）

- **位域**：raw 20B 记录的 word1（=u64@0 bit[63:32]）＝ `[31:20]=0 | [19:8]=v4(12b) | [7:6]=v6(2b) | [5:0]=v8(6b)`；
  v6 与 v4/v8 **同字**，由 `0x713D38 / 0x713E34 / 0x7142B0 / 0x7143A0` 4 处 `ubfx #0x26,#2` 拆出（全镜像 skipdata 扫 9.04M 指令仅此 4 处）。
  → **没有别的消费者重新解 raw 的 bit[39:38]**；v6 只被 ELEM 拆包一次。
- **消费者 2 处**：① path A `0x714B14–0x714B20`（`sp70 <= v6`；path A 因 sp6c=x4[0x26]=0 死）；
  ② **v6 终门 `0x714B6C–0x714B78`**（`sp70 <= v6` → 0x714BB8 plane0=0x7FFF；否则 0x714B7C plane0=v4）。
  两处都拿同一 **`sp70 = x4[0x0C]`**（EEP `0x5C4F` f0 / `0x5C55` f1 = **1**）做**有序比较**：当前只放行 v6==0。
- **不进下游**：v6 不写入 plane0/1/2，stage B 不读 → 仅 PBLM 级过滤标签。
- **候选语义**：A. 2-bit **有序质量/置信度等级**（0=最优，EEP 阈值 1 只放行 0）——**最像**（有序比较 + 与 w16/range 同排 EEP 阈值 + 数据相关）；
  B. 相位/子相位低位（同 word1）——试了 v4>>8/9/10&3、v8>>1/2/3&3 等常见式 vs 实测 `[2,0,0,0]` **无一 4/4 吻合**，n=4 不能排除；
  C. 8-wide 半区/相位组——样本 v6=2（>1）+ 结构性应 4 相位均匀 → 不像；
  D. 计数类（异常数/峰数−1）——无正证据。
- **裁决路径**：v95nx 的 `v6h[0..3]` + `v6fail/v6e`：若 60p 呈 `V6_NONZERO_MAJOR` 且 v6fail 大 → A/D 更可信；
  若 60p 的 v6 平铺 0..3（非 0 集中）→ B/C 更像；若 60p 也 `V6_ZERO_MAJOR` → v6 不是主因。

---

## 7. 风险 / 限制

1. **同 cave/洞互斥**：与 v95mx/v95pb/v95drv/v95g2/v95pd4/… 同 cave 0x2900 + 同洞 0x17800；**4 站与 v95pb 同址、3 站与 v95mx 同址** ⇒ 拔电池冷启动；旧 live 由 stage 拒绝（PREVS=21，无 restore）。
2. **cave 872/872 满**（pad 0）；任何加站/字段须先腾；`0x2C68` 起 L96 不碰。
3. **直方图 RMW 非原子**：u32/u16 均 ldr/add/str + dc；高采样率可能少量丢更新 → 用比例/量级；`nbb8` 对账差>1% 要疑丢更新。
4. **口径别混**：w16 桶 = w27pass 全体；v6/v8 桶 = 全部 nelem；last = 每 face 最后一个元素（不是典型样本）；Y1 = 每帧进入 0x389AFC 次数（S78!=6 后）。
5. **w27fail 未计**（由 v8 inrange − w27pass 估）；**Y1 命中数不单计**（用 sum(s78h)）；**u16 桶**（sa4h/s78h/s98h）>65535 回卷（正常录长安全）。
6. **`gate_sa4h` 16 桶**：row≥10 → warn；`gate_a10h/a11h` 4 桶（arg10/11>3 会回卷；desc 表目前只 0/1）。
7. **Y1 `y1_n` 恒 0**（未挂）→ 用 sum；**GATE cbz**：`[sp+0xd0]==0` 时整站跳过。
8. **W27P 的 x22 被改**（先重放 stock 后当桶索引；`[sp+0x18]` 保留原值，0x714AEC 立刻重写 w22）——Unicorn 验证过语义；不要据此判 x22。
9. **无 live 数据**：本计划所有"预期"都是设计/离线合成；**不得把合成样例当 60p 证据**。读数前不要改 EEP/代码。
10. 上机异常（屏幕停/无响应）→ **拔电池**（=回滚）；**禁 PLAY+半快门**；不写 NAND。

---

## 8. 交付 & 复跑

```
work/s9port/probe/v95nx/   （README_v95nx.md / NOTES.md / SELFTEST_v95nx.txt / build / read / stage / tests / cave+payload / samples）
work/round11/nx_probe_plan.md  （本文件）
```
```bash
cd work/s9port/probe/v95nx
PY=../../../../.venv-mac/bin/python
$PY build_v95nx.py; $PY unicorn_test.py; $PY read_v95nx.py --self-test
$PY stage_v95nx.py --offline-final; $PY stage_sim_test.py
# 期望：build OK（code 872 payload 872 pad 0, probe_hash fea2308f…）；34 / 31 / 32 / 21 PASS
```
*只新建 `work/s9port/probe/v95nx/` 与 `work/round11/nx_probe_plan.md`；未改其它已有文件；未连相机、未运行 --apply、未写 NAND。*
