# round11 · v9.5-conv 上机计划：PD 驱动量输入/输出 + fast-path（60p/30p × 录制/预览 2×2）

> 2026-12-16｜纯离线准备（**未连相机、未运行 `--apply`、未写 NAND**）。
> 探针包：`work/s9port/probe/v95conv/`（`probe_hash=23ceb81f…e9b9d99`；cave 720/872 B；洞 `0x17800..0x17A00`，58 字段；3 站点单批 A）。
> 依据：u159 `pd_value_drive.md`（最重要）、u157 `decompile_deep.md`、u155 `exit_probe_plan.md`、u152 `af_nofocus_60p.md`；上机 SOP 沿用 `exit_probe_plan.md` §3 与 `HANDOVER/真机测试标准流程-SOP.md`。
> 详细站点/字段/字节/审计/边界见 `work/s9port/probe/v95conv/README_v95conv.md`、`NOTES.md`、`SELFTEST_v95conv.txt`。

## 0. 一句话目标

用同一支探针、同一姿势，跑 **60p 臂**（361+T0+A0+SDM18+0x8E+NOP-1+NOP-2，**无 A1**）与 **30p 臂**（361+T0+A0）的 **录制/预览 2×2**，回答：

1. **K=`u16[0x0F875C34]`（W34）** 是 100 还是 ≈577（或其他）？→ 决定"过冲/拉风箱是否 K 放大"；若 >100，下一步就是单变量 `W34=100`（2B）。
2. 调用输入侧的 **`W06` 是否覆盖 `S+B0`**、`S+30=(B0−D0)*10/S+BC`（sdiv）分布、`B0==D0` 比例。
3. **fast-path（`0x383964`）命中率** = `fast_n / main_exit`（`main_exit=IN1_n−OUT1_n`）：能否解释 pg60 的 90% 主出口（u159 H-fastpath）？
4. 输出侧：**`ctx+57C`（目标）vs `S+D0`（位置）差**、`ctx+C`（对照 `|S+3C|*S+C8`）、`ctx+0` 方向、`ctx+6F0`（cam+A24 走 getter 还是 ctx+C）、`S+28` 限位、`S+A8/AC` 焦程、`S+78`（>1 落回/重臂）。
5. 30p 同项对照：W34 桶、W06==B0、S+30、B0==D0、fast-path、ctx+57C/ctx+C/ctx+0/ctx+6F0 是否与 60p 不同。
6. 录制 vs 预览：同一臂内，录制态（cam+D54?）是否改变 W34 / fast-path / 方向 / 限位。

## 1. 探针速览（站点/字节）

- **3 站点单批 A**（4 desc）：`cave` + **IN1** `0x389BD8`（`0x389BDC bl 0x3830A0` 前一条；`0x3830A0` 唯一直接调用点）+ **OUT1** `0x383B44`（提交汇聚，写后）+ **FAST** `0x383968`（fast-path 块内；`0x383338 b.eq 0x383964` 唯一入边）。
  - X1（`0x3830B4`）**合并进 IN1**：离线扫全镜像，`0x3830A0` 唯一 BL `0x389BDC`、无间接/指针引用；`0x389BD8` 采样 = 入口前一刻。
  - 不挂 X7（`0x389414`）：u159 证明其在 BC/D0、W06/B0 刷新之前（旧值）；`S+78/1C/24`、`W04` 改在 IN1 采（"落回旧位置"字段合并）。
- 字节：cave **720 B code/payload**（IN1 388 + OUT1 228 + FAST 104；limit 872，**余 152 B**）；洞 8×64 B（用行0/1=IN1、行2/3=OUT1、行4=FAST；行5–7 余）；58 字段。
- 批 A：NEW=732 B / DESC=64 B / 4 desc；`probe_hash=23ceb81f7273df0fbb3d35a75a57d89b57397b0ab9803f4209bcacebbe9b9d99`。
- 离线验收：build 审计 + Unicorn 16 + read 25 + stage offline 23 + stage_sim 34 = **98 PASS / 0 FAIL**。
- **与 `v95exit` 同 cave `0x2900` 且共用 hook `0x383B44`**：`v95exit` live 一律拒绝；**必须拔电池冷启动**；本包不内嵌 restore。

## 2. 离线核实（先读，决定判读）

1. **IN1 时序**：`0x389BCC`（W06 覆盖 S+B0，非 0 时）→ `0x389BD0 ldr x21,[x19,#0xef8]`=S → `0x389BD8 mov x0,x22` → `0x389BDC bl 0x3830A0`；`D0/BC` 在 `0x3894E0/0x3894D8` 刷新。IN1 采到的是**真正的调用输入**。
2. **`S+30` 用 sdiv 向零截断**：cave 在 IN1 按 `(B0−D0)*10/u16[S+BC]` 现算并计 `in_s30z`；例 `(9986−9989)*10/53→0`、`(20101−21755)*10/50→−330`。
3. **fast-path 条件**：`0x383338 b.eq 0x383964`（`S+30==0 && B0==D0`）；`0x383964` 后 `S+4C++`、`S+49=1`；`cam+D54!=0→0x383794`，D54==0 时 `S+78>1→0x383788→0x383790→0x383794`（w0 已被 D54=0 覆盖），其余经 `0x38398c` 也到主出口 ⇒ **fast-path 命中全部走主出口**，`fast_n ≤ main_exit`。
4. **两个 ret**：`0x3837B8`（主出口）与 `0x383B74`（第二出口，经 `0x383B44`）⇒ `main_exit = IN1_n − OUT1_n`。
5. **字段宽度**：`S+40`=u16、`S+48/49/58/DB`=u8、`S+BC`=u16、`S+30/34/38/3C/50/C8/28/54/4C/78/1C/24/A8/AC/B0/D0`=u32、`ctx+0`=s8、`ctx+560`=u8、`ctx+57C/C/6F0`=u32、`cam+D54`=u8、`W*`=u16。
6. **`ctx+6F0`**：`0x3647ac ldr w4,[ctx+0x6F0]`；`==1` 时走 `0x364814`（`cam+A24=0x7953F0()` getter，非 `ctx+C`）；`!=1` 走 `0x3647B8`（`cam+A24=ctx+C`）。OUT1 采写后 `ctx+6F0`。
7. **`S+28`**：`1` 正常 / `2` 下限 / `3` 上限；`B0>AC` 或 `B0<A8` 时 `0x383CDC/0x383D2C` 会钳位（pg60 参考 `B0=47728>AC=42081`）。

## 3. 上机臂与命令（4 组，各自冷启动）

> 通用红线：**只读；不写 NAND；禁 PLAY+半快门；异常（黑屏/掉线/震动/USB 超时）立即拔电池**。
> 每个 `--apply` 包：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同 boot 内完成。
> **拔电池清 DRAM/写桩/洞**；`v95exit` 与本包同址互斥；**4 组各自拔电池冷启动**（否则 cave/hooks/洞计数混入）。
> 服务模式进入/退出、G1 装桩、各补丁包命令与 `exit_probe_plan.md` §3.1 完全一致；warm 电源周期（不拔电池）沿用其 SOP（清 EL3 写桩、保留 DRAM 探针/计数）。若对 warm 保留有疑问，按 `HANDOVER` SOP 执行并在记录中注明。

### 3.1 通用前置（每组开头都执行）

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（清 DRAM cave/hooks/洞 + EL3 写桩；本包与 v95exit 等同址 0x2900 互斥）
# 1) 进入服务模式 → G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
```

### 3.2 组 A：60p **录制**（主判）

顺序：拔电池冷启动 → 服务模式 → G1 装桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 → NOP-2（**无 A1**）→ 本包单批 A → 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：**录 10 s**（AF-C 不半按 / 目标动 / F1.8）→ 停止 → 电源周期（不拔电池）→ 服务模式 → 读。

```bash
# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 7) NOP-2 @0x38969C
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1

# 8) 本包单批 A（cave+3 站；4 desc；NEW=732 B；cave=720 B）
cd work/s9port/probe/v95conv
$PY stage_v95conv.py --plan-only
$PY stage_v95conv.py --apply --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；cave=pkg；3 站点=pkg；新洞预读全 0。
#   说明：A+B+T0 常 t0_63=0xFFFF ⇒ 需 --allow-baseline-mismatch；正常录制不要加 --allow-stale。

# 9) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p → 录 10 s（AF-C 不半按 / 目标动 / F1.8）→ 停止
# 10) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读
$PY read_v95conv.py --apply --mode 60p --out <workdir>/work/round11/conv_read_60p_rec.json
```

### 3.3 组 B：60p **预览**（与组 A 仅"录制 vs 预览"不同）

重复 **3.1 + 3.2 的 0–8 步**（**重新拔电池冷启动**，重新装 361..NOP-2 + 本包），然后：

```bash
# 9') 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p → 预览 AF-C 10 s（不动快门，目标动 / F1.8）
# 10') 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读
$PY read_v95conv.py --apply --mode 60p --out <workdir>/work/round11/conv_read_60p_prev.json
```

### 3.4 组 C：30p **录制**（正对照）

顺序：**拔电池冷启动 → 服务模式 → G1 装桩 → 361 A/B → T0 → A0（不装 SDM18/NOP/A1）→ 本包单批 A → 电源周期 → 普通模式 FULL 16:9 29.97p：录 10 s → 停止 → 电源周期 → 服务模式 → 读**。

```bash
# 0) 拔电池冷启动；1) 服务模式 → G1 装桩
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B → 3) T0 → 4) A0（同 60p 臂；不装 SDM18/NOP-1/NOP-2/A1）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) 本包单批 A
cd work/s9port/probe/v95conv
$PY stage_v95conv.py --apply --wait-done 60 --allow-baseline-mismatch
# 6) 电源周期（不拔电池）→ 普通模式 FULL 16:9 29.97p → 录 10 s → 停止
# 7) 电源周期 → PLAY+AF-ON 服务模式 → 读
$PY read_v95conv.py --apply --mode 30p --out <workdir>/work/round11/conv_read_30p_rec.json
```

### 3.5 组 D：30p **预览**（与组 C 仅"录制 vs 预览"不同）

重复 **3.4 的 0–5 步**（**重新拔电池冷启动**），然后：

```bash
# 6') 电源周期 → 普通模式 FULL 16:9 29.97p → 预览 AF-C 10 s（不动快门，目标动 / F1.8）
# 7') 电源周期 → PLAY+AF-ON 服务模式 → 读
$PY read_v95conv.py --apply --mode 30p --out <workdir>/work/round11/conv_read_30p_prev.json
```

- 4 组必须**各自冷启动重装**（同 boot 累计会混；新洞预读须全 0）。若时间只够 2 组：优先 **组 A（60p 录制）+ 组 B（60p 预览）**；30p 臂作为对照后补。
- 可选 `--anchors`：额外只读静态 PA 旁证（录制后可能被 idle 改写；仅旁证）。
- 录后回读：NOP-1 `0x4_1CDB3CE8=1f2003d5`、NOP-2 `0x4_1CDBF69C=1f2003d5`、SDM18 `0x4_1EAF99EE=1`；cave `0x4_1CA38900` 起 720 B = 本包；3 站点 hook 字 = IN1 `4ae3f117` / OUT1 `d0fbf117` / FAST `80fcf117`。
- 若需确认 `W34=100` 单变量：**先在本包确认 W34 原值/直方图**；再做 2B 数据补丁 `u16[0x0F875C34]=100`（记录原值，回滚=原值；一次只改一个变量）。

## 4. 判读速查

> 先看 `verdict.conclusion/codes/reasons/warnings/hypotheses/next` 与 `[BAR]`；`cave.installed=false→PROBE_BLIND`；洞全 0→`NO_HOOKS_HIT`；IN1=0 且其它非 0→`ENTRY_NOT_REACHED`。

### 4.1 有效性与对账

- `IN1_n` = `0x3830A0` 入口；`OUT1_n` = 提交；`main_exit = IN1_n − OUT1_n`；`FAST_n` = fast-path 命中。
- 对账：`FAST_n ≤ main_exit`；`FAST_n ≈ in_b0eqd0`（±5%/3）；`桶和 = IN1_n`；`OUT1_n ≤ IN1_n`；`W06==B0 ≤ W06≠0`；`B0==D0 ≤ S+30==0`。异常会出 warning。
- 单看 `out_n/IN1_n`：ex60 曾 100% 提交（`main_exit=0`）；pg60 90% 主出口（`main_exit≈90%`）。本包同一探针可同时拆出 `main_exit` 与 `fast_n`。

### 4.2 W34（K）——第一判据

| 读数 | 代码/结论 | 下一步 |
|---|---|---|
| `w34>100` 主导（101–200 或 >200 桶 ≥50%） | `W34_GT_100`，`K_GT_100_OVERSHOOT_SUSPECT` | H-K 支持；若 last≈577 → `S+38=D0+(577/100)(B0−D0)` 放大 5.77×；**做单变量 `W34=100`（2B）A/B**（见 §5）。 |
| `W34==100` 主导 | `W34_EQ_100` | 排除 K 放大；转 §4.3–4.6：fast-path / 限位 / 目标漂移 / ctx+6F0 / 执行链。 |
| `W34<100` 主导 | `W34_LT_100`，`K_LT_100_UNDERDRIVE` | 不是过冲源（步长被缩小）；看目标漂移/限位/执行链。 |
| 混合（无桶 ≥50%） | `W34_MIXED`，`K_MIXED` | 按 `cam+D54`/`S+1C`/录制态拆；下一包按状态分桶。 |

> 同时看 `W34` last 与直方图：若录制/预览不同（如预览 100、录制 577）→ 录制态改 K；若 30p 与 60p 不同 → 模式相关。

### 4.3 fast-path / 主出口 / 提交

| 读数 | 判读 |
|---|---|
| `fast_n/main_exit ≥ 50%`（`FASTPATH_DOM`） | 主出口主要由 fast-path（`B0==D0`）解释；若同时 `B0==D0` 高、`S+30==0` 高 → 与 u159 H-fastpath（pg60 主出口 90%）一致。看 FAST 的 `S+78`：`>1` 占多数 → 落回/重臂哨兵（`0x383788`）；`0/1` → 近合焦/限位导致 B0≈D0。 |
| `fast_n≈0` 而 `main_exit` 大（`FASTPATH_ABSENT`/`MINOR`） | 主出口不是 fast-path；残差 `main_exit−fast_n` 需下一包补门计数（G1/G2/G3 等）。 |
| `main_exit=0`（`MAIN_EXIT_ZERO`/`COMMIT_HIGH`） | 全部提交（类 ex60）：无早退问题；看输出侧目标/步长/方向/限位/ctx+6F0 与执行链。 |
| `commit_frac` 0.3–0.8（`COMMIT_MIXED`） | 主/提交混合；与 30p、录制/预览对照。 |

### 4.4 输入侧：W06 / B0 / D0 / S+30

- `W06_SUPPLIES_B0`（`w06eq_frac≥50%`）：B0 主要来自 `W06` 覆盖（`0x389BCC`）；`W06_ZERO_DOM`：B0 主要来自 `0x387D80`（`0x3843B0 out+4`）。
- `B0==D0` 比例（`B0_EQ_D0_IN`）与 `S+30==0` 比例（`S30_ZERO_IN`）：`B0==D0 ⇒ S+30=0`；若 `S+30==0` 明显多于 `B0==D0` → 小残差被 sdiv 截断为 0（走 `0x38332C` 近焦支但非 fast-path）。
- `B0>D0`/`B0<D0` 都显著（≥10%）→ 目标方向在 run 内翻转（来回/拉风箱候选）；配合 `ctx+0==1` 占比（20–80% → `DIR_MIXED`）与 `H_STALE_TARGET`。
- `B0` 越出 `[S+A8, S+AC]` → 限位候选（`LIMIT_CLAMP`）；`pg60` 参考 `B0=47728 > AC=42081`。
- `S+78>1`（IN1 last）→ 落回/重臂哨兵；FAST 的 `S+78>1` 计数看 fast-path 中比例。

### 4.5 输出侧：目标/步长/方向/限位/ctx+6F0

- `ctx+57C − S+D0`：目标−位置差；`ctx+57C == S+38` 应成立（`TARGET_EQ_S38`；否则 `S+24≠2` 或非 S1C=0）。
- `ctx+C` vs `|S+3C|*S+C8`：相等 → `CTX_C_UNCAPPED`；不等 → `CTX_C_SCALED`（被 w27/w28 钳位或口径不同；本包未采 w27/w28）。
- `ctx+0`：`+1`→`DIR_POS`，`−1`→`DIR_NEG`（读数为 s8；`0xFF=−1`）；`ctx+0==1` 计数 vs out_n。
- `S+28=2/3` → 限位钳位；`S+54`（上次提交步长）与 `S+3C` 符号可看反复。
- `ctx+6F0=1` → `0x364350` 的 `cam+A24=0x7953F0()` getter（非 `ctx+C`）；`=0` → `cam+A24=ctx+C`。
- `S+40`（g）应 ∈ {30,32,40}；`S+C8`（反推常 60）；`S+50=|S+3C|*S+C8`。

### 4.6 2×2 对照表（建议照抄回填）

| 项 | 60p 录制 (A) | 60p 预览 (B) | 30p 录制 (C) | 30p 预览 (D) |
|---|---|---|---|---|
| IN1_n / OUT1_n / main_exit / FAST_n | | | | |
| W34 last；桶 [≤64/65-99/100/101-200/>200] | | | | |
| W06 last；W06==B0；W06≠0 | | | | |
| B0 / D0 / B−D；S+BC；S+30 现算；S+30==0；B0==D0 | | | | |
| B0>D0 / B0<D0；`cam+D54`；`S+78`；`S+1C/24` | | | | |
| `S+A8/AC`；B0 是否越界；`S+28` | | | | |
| out S+30/34/38/3C/40/48/49/4C/50/54/58/28/C8 | | | | |
| `ctx+57C`；`ctx+57C−D0`；`ctx+C` vs `|S+3C|*C8`；`ctx+0`；`ctx+6F0`；`ctx+560` | | | | |
| FAST `S+78`（>1 次数）；`S+30`；`S+49/S+4C` | | | | |
| conclusion / codes / warnings | | | | |

### 4.7 结论分支速查

| 组合 | 结论/归因 | 下一步 |
|---|---|---|
| `W34>100`（尤其 ≈577） | H-K 过冲（放大 5.77×） | 单变量 `W34=100`（2B）；确认 `S+38→B0`、`S+3C` 缩小、过冲/来回减弱。 |
| `W34=100` + `FASTPATH_DOM` + `B0==D0` 高 | 主出口 = fast-path（近合焦/限位） | 看 `S+78`/`S+28`/B0 是否越界：若 B0≈D0 且 D0≈AC → 限位；若近合焦 → 正常静默。 |
| `W34=100` + `LIMIT_CLAMP`/`S28_LIMIT_HIT` | 限位钳位（可能 bang-bang） | 查 B0 来源（W06/0x3843B0）为何越界；pg60 `B0=47728>AC`；查 `S+DB`/方向门。 |
| `W34=100` + `DIR_MIXED`/B0 翻转 | 目标漂移/旧 payload（H5）+ NOP-2 放大 | 下包采 `P+0xAC/f40`、`0x389860 dup`；检查 W06 来源与 live 槽；对照 30p。 |
| `W34=100` + `CTX6F0_1` | `cam+A24` 走 getter，非 `ctx+C` | 转 `0x364350/0x79E900/lensFocus/CSIO` 执行链与 `cam+A18/A20/A24/A2E`。 |
| `W34=100` + `COMMIT_HIGH` 且方向一致 | 命令每拍提交，但 D0 不跟/慢 | 查 `ctx+C` 步长、速度环、`cam+A24` 换算、CSIO8/镜头执行；`S+C8`/`ctx+6F0`。 |
| 30p 与 60p 的 W34/W06/B0-D0/方向/ctx+6F0 全同 | 差异不在驱动量输入，转节拍/新鲜度/限位 | 结合 u160（30p vs 60p）与 NOP-2 放大链。 |

## 5. 若 `W34>100`：下一步单变量 `W34=100`（本包只读确认，不在本任务执行）

1. 先在本包读数确认 `W34` 原值（last+直方图）与录制/预览是否一致；记录 `u16[0x0F875C34]` 原值。
2. 用既有服务模式 2B 数据写工具把 `u16[0x0F875C34]` 改为 **100**（写后回读=100；**记录原值用于回滚**；一次只改这一个变量，不同时动 NOP-2/geometric/其他）。
3. 同配置同姿势重跑 60p 录制（可加 60p 预览）：对比 `S+38` 是否 ≈ `S+B0`、`S+3C` 是否缩小、`B0>D0/B0<D0` 翻转与 `ctx+0` 是否收敛、过冲/拉风箱是否减弱。
4. 回滚 = 写回原值（2B）/拔电池冷启动；仍遵守不写 NAND、不碰启动区红线。
5. 若 `W34≈100`（`K_EQ_100`）：**不做** W34 补丁；转新鲜度/限位/`ctx+6F0`/镜头执行链（`P+0xAC/f40`、`0x389860`、`0x364350/0x79E900` 下一包）。

## 6. 风险 / 安全（为什么安全）

- **只读探针**：3 处各改 1 条指令（B 到 cave）；cave 在镜像 stock 全 0 区 `0x2900`（断言）；不碰 loader/NAND/L96/启动区；**不写 NAND**。
- cave 只写洞 PA `0x4_1A017800`（实际用 `0x17800..0x17940`）；每 stub 只写洞内字段，`dc civac`+`dsb ish` 覆盖；不写栈/S/cam/ctx/代码；exit 重放 stock 指令再 `B next`。
- 只用 `x9–x17`/`x16`；`sp` 写 0、`flagsets` 0、`site clobber live` 0、`flags_dead` 3/3、`footprint ok`、174 body 指令。
- **无 MMIO 读**；所有读为 DRAM 固定地址或 stock 同源：S（`x21`/`x26`）、cam/ctx（page12 `+0xf00/+0xf20`、page4 `+0xfd8` 字面量）、W*（`0x0F875C06/34/24/04` 固定全局）；无任意指针解引用/无间接调用。
- 回滚=拔电池冷启动（清 DRAM cave/hooks/洞 + EL3 写桩；不改持久存储）。
- **风险/限制**：
  1. cave `0x2900` 与 `v95exit`/`v95postgate`/`v95mini*`/... 互斥；v95exit 还共用 hook `0x383B44`；旧包 live 一律拒绝（必须拔电池冷启动）；本包不内嵌 restore。
  2. 只有 last+计数，无逐拍环：序列只能 4 组对照 + 方向计数；不能单轮画 `D0→目标` 曲线。
  3. 计数非原子 RMW，可能丢少量更新；判读用比例/量级。
  4. `ctx+C` 被 w27/w28 钳位时无法给边界值（未采 w27/w28）；`P+0x6A` 未采（S+34 分母）。
  5. `W06==B0` 在 W06 非 0 时近似恒等（覆盖后必然相等）；`in_w06nz` 是"W06 供给 B0"的拍数。
  6. 30p 对照不预设提交比例；`30P_CONTROL_OK` 只证探针/字段有效。
  7. 行为归因仍需同姿势（AF-C/目标动/F1.8）+ 录制/预览 2×2；本探针给数值/比例，不直接给镜头运动曲线。

## 7. 交付与回填

- 探针包：`work/s9port/probe/v95conv/`（build/read/stage/unicorn/stage_sim/README/NOTES/SELFTEST/samples）。
- 上机后建议回填：
  - `work/round11/conv_read_60p_rec.json`、`conv_read_60p_prev.json`、`conv_read_30p_rec.json`、`conv_read_30p_prev.json`（4 组）；
  - 在 round11 记录：`IN1/OUT1/FAST/main_exit`、`W34` 直方图、`W06==B0`、`S+30==0`、`B0==D0`、`B0>D0/B0<D0`、`ctx+57C−D0`、`ctx+C` vs `|S+3C|*S+C8`、`ctx+0`、`ctx+6F0`、`S+28`/`S+78`/`S+A8/AC`，与 u159 的 H-K/H-fastpath/H-limit/H-stale/H-6F0 对照。
- 离线复跑：
  ```bash
  cd work/s9port/probe/v95conv
  PY=../../../../.venv-mac/bin/python
  $PY build_v95conv.py
  $PY unicorn_test.py
  $PY read_v95conv.py --self-test
  $PY stage_v95conv.py --offline-final
  $PY stage_sim_test.py
  ```

*本文件只写 `work/round11/conv_probe_plan.md`；未改其它已有文件/目录（仅新建 `work/s9port/probe/v95conv/` 与本文件）；未连相机、未运行 stage/apply、未写 NAND。*
