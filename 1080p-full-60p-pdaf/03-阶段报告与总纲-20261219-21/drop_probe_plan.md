# round11 · v9.5-drop 上机计划：掉点门 D1..D5 + out+0x80 直方图 + S12/S17/S16 + re-arm（60p 两臂 + 30p 可选）

> 2026-12-16｜**纯离线准备**：只读 `work/compress_pr_app.bin`（V2.7）、`work/round11/*.md|json`；**未连相机、未安装、未运行 `--apply`、未写 NAND**。
> 探针包：`work/s9port/probe/v95drop/`（README_v95drop.md / NOTES.md / SELFTEST_v95drop.txt）；本文件只写上机计划与判读速查。
> 依据：u167 `dropout_analysis.md`（最重要）、u162 `decompile_deep2.md`、u155 `exit_probe_plan.md`、u163 `conv_probe_plan.md`、u152 `af_nofocus_60p.md`、u160 `30p_vs_60p.md`。

## 0. 一句话目标

u167 把「gate 入口 → `0x3830A0`」掉点从 u152 的 **99.9%（959/960）** 变成 u155 的 **9.2%（266/2906；ex60-noA1 11.4%）**，
并归因到 5 类掉点门（D1..D5）与三个候选（C2 S12/S17、C3b out+0x80 other∧state∉1..6、C1 out+0x80=6∧D+0x56=0）。
**最大未控变量 = 预览/录制（时窗/姿势/残留状态）**。本包用**同一套 11 站探针**，做两臂：
- **臂 1：60p 纯录 10 s**（同 u152 口径，无预览、无 A1）；
- **臂 2：60p 预览 10 s + 录 10 s**（同 u155 口径，无 A1）；
- 可选 **30p 正对照**（预览+录 10 s）。

读数直接回答：**out+0x80 是 main(0/1) 还是 other(2..5)/6？** → **C2（D5 w21 被杀，S12 vs S17）** vs **C3b（D2 杀）** vs **C1（D1）**；
同时 confirm D3（gate ret1）/D4（elapsed/粘滞 S98=6）/re-arm（0x387C70）是否参与。

## 1. 探针速览（站点/字节/哈希）

- **11 站（两批 A/B）**：
  - 批 A（cave + 7 站）：**Y1 `0x389AF0`**（route-A 判定点快照 + S78 三桶 + S12/S17 杀计数）、**D12 `0x389DDC`**（D2 杀）、
    **D3 `0x389C5C`**（gate ret1）、**D4T `0x389BA8`**（elapsed）、**D4S `0x389E4C`**（S98==6）、**D5 `0x389E5C`**（w21==0）、**CALL `0x389BD0`**（到达 0x389BDC + S78/98/6D 快照）。
  - 批 B（4 站）：**RB `0x389868`**（route-B 计数 + route-B 调用）、**O80 `0x3825D0`**（out+0x80 0..6 直方图 + >6 + D56/58）、**S16 `0x389950`**、**ARM `0x387C70`**（re-arm）。
- **cave**：`0x2900..0x2C68`（limit 872 B）；**code 860 B + pad 4 = payload 864 B**（余 8 B；不碰 L96 `0x2C68`）。
- **洞**：`0x17800..0x17A00`（8×64 B；用行 0–5；47 字段）。
- **哈希（build_v95drop.json）**：
  - `probe_hash` = `1db0a03277b1cc15f96e8ee0505d05490047ec0c8e1080e2d5a858065321787c`
  - cave code / payload = `50c9919cd2e25225b4e0c54d7e5eead29cf92e3fd6f72b5acce83e5e499f27d0`（860 B）/ `bb5c327a46a52f6bc004d436d0724dc66b347373c8915f35cc2f3c14f87947c0`（864 B）
  - 批 A NEW / DESC = `1078cdf28efc0da6032ca187b24dd83d150003840d4b5be1212d023337f03248`（892 B）/ `3d328e000d38e6f08ad3e03116a90486ffd84e1c2f1a28aa02cdb06b0d6ab15a`（128 B）
  - 批 B NEW / DESC = `fd6b4073c00febcf06f4738eccb2b31408f96bf3dc8f3ee6ce122397e1d5cf5c`（16 B）/ `29e50e16ed3db866251134beab7851f4a82b2237057abee8cb64f37fce18e190`（64 B）
- **站点字节 / hook 字**：见 `v95drop/README_v95drop.md §二` 与 `build_v95drop.json hooks`（11 个；本轮已用 capstone + 全镜像分支入边扫描逐条核实）。
- **离线验收**：build 审计 + Unicorn 41 + read 24 + stage offline 29 + stage_sim 39 = **133 PASS / 0 FAIL**（`SELFTEST_v95drop.txt`）。

## 2. 离线核实（先读，决定判读）

1. **五类掉点精确条件（u167 §1.2；本轮逐指令复核一致）**：
   - **D1**：`S+0x78==6`（`0x389AF0→0x389AF8 b.eq 0x389DD4`）→ `w21=0`；S78 来自 `out+0x80=6`（gate ret0）或 gate ret1 写 5（非 6）。
   - **D2**：`S+0x78∈2..5 ∧ 0x3841F0()==0`（`0x389B04 b.hi 0x389DD8`；`0x389DDC` 采 ret；ret0→`0x389DE4` 清 w21&S54）。
   - **D3**：`S+0x6D!=0`（gate ret1，`0x388384` 写；`0x389C5C` 写 S98=6 自锁）。
   - **D4**：`S+0x98==6`（`0x389E4C→0x389E58 b.eq`；含 `0x389BA8` elapsed 超时写 6/5）；粘滞态（`0x389010` 复跑证实）。
   - **D5**：`w21==0`（`0x389E64 cbnz w21` 落空）；前置门 S12/S13/S17（S12/S17 只杀 w21；S10/S11/S15/S16 杀 w20 → route B）。
2. **恒等式（本包对账）**：
   - `Y1_n = D3_n + D4S_s6 + D5_zero + (CALL_n − RB_call)`；
   - `out80_total = Y1_n − D3_n = D4S_s6 + D5_zero + D5_nz`（gate ret0 必进 `0x381D90` → `0x3825D0`）；
   - `CALL_n = D5_nz + RB_call`；`D5_est := D5_zero − D1 − D2kill`；
   - `Y1_d1 ≈ out80_6`；`Y1_d2cand ≈ out80_2..5`；`Y1−d1−d2cand ≈ out80_0+out80_1`。
3. **S12/S17**：`S12` 杀 = `cam+0xB7C==0 ∧ (lens+158!=0 ∧ +159!=0 ∧ +153==1)`（0x7B13A0 不调用，采输入）；
   `S17` 杀 = `[ctx+0x818]` byte0 bit1（指针先 `cbz` + `ubfx#28#8∈{0x11,0x41}` 守卫，仅读 2 字节）。
   两者计数在 Y1 内同拍派生（route-A 样本）；**时序边界**：Y1（0x389AF0）晚于 S12（0x38962C）/S17（0x3896A4），
   中间经 0x388310/0x387D80/0x37E340；用 `D5_est` 与 `S12kill+S17kill` 对账。若 `D5_est` 大而 S12/S17=0，看 `S+0x20∈{2,3}`（S13 候选）。
4. **S16 与 NOP-2**：u155/v95exit 的 60p 前置含 **NOP-2 @0x38969C**（把 `b.eq 0x389950` 改 NOP）⇒ **60p 两臂 `s16_n` 期望 0**；
   `s16_n>0` = NOP-2 未装/30p 臂。
5. **gate 分支**：`gate入口=Y1_n`；`ret1=D3_n`；`ret0=Y1_n−D3_n`；empty/skip 未单计（C1 用 out80=6∧D56=0；skip 用 cam+AA0）；out80_total 应=ret0。
6. **route B**：`RB_n`（w20==0 命中）、`RB_call`（S0!=0∧w21!=0）；route-B 不经过 gate/out+0x80；`call_frac=CALL/Y1` 与 u155 的 266/2906 同口径（含 route-B 调用），`call_frac_routea=D5_nz/Y1` 为纯 gate→call。

## 3. 上机臂与命令

> **前置补丁序列（按 lead 指令；60p 两臂相同，无 A1）**：
> 拔电池冷启动 → G1 装 EL3 写桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 @0x37DCE8 → NOP-2 @0x38969C →
> 本包批 A → 批 B → 触发 → 电源周期（不拔电池）→ 服务模式 → read。
> **30p 可选臂**：拔电池冷启动 → G1 → 361 A/B → T0 → A0（**不装** SDM18/NOP-1/NOP-2）→ 本包批 A → 批 B → 触发 → 电源周期 → 服务模式 → read。
> **同一次 boot** 内完成：G1 → 前置 → 批 A（ARM→快门）→ 批 B（ARM→快门）→ 预览/录制；拔电池会清 DRAM cave/hooks/洞/写桩，必须重做。
> **不要**在正常录制时加 `--allow-stale`；A+B+T0 常 `t0_63=0xFFFF`，需 `--allow-baseline-mismatch`。
> 本包与 v95exit/v95conv/v95postgate/v95mini*/v94*/v95geom 同 cave 0x2900 互斥（O80 0x3825D0 与 v95postgate 同址）。

### 3.1 公共准备（每个 60p 臂/30p 臂各自冷启动）

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（清 DRAM cave/hooks/洞；本包与 v95exit/v95conv/v95postgate/.../v95geom 同址互斥）
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# --- 以下仅 60p 臂（无 A1）---
# 5) SDM18+0x8E 0→1（PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8（PA 0x4_1CDB3CE8；--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 7) NOP-2 @0x38969C（PA 0x4_1CDBF69C；--flags 1）——禁用 S16 重复帧支
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1
```

### 3.2 安装本包（A/B 两批；每臂重装）

```bash
cd <workdir>/work/s9port/probe/v95drop
PY=../../../../.venv-mac/bin/python
$PY stage_v95drop.py --plan-only
# 批 A（cave+7 站；8 desc；NEW=892 B；cave=864 B payload）
$PY stage_v95drop.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=8；cave=pkg；A 7 站点=pkg；B 4 站点=stock；新洞预读全 0。
# 批 B（4 站；4 desc；NEW=16 B）
$PY stage_v95drop.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；A/B 站点均 pkg；cave=pkg。
# 回读核对：cave PA 0x4_1CA38900 起 864 B = cave_v95drop_merged.bin；11 站点 hook 字见 README §二。
# 前置回读：NOP-1 0x4_1CDB3CE8=1f2003d5；NOP-2 0x4_1CDBF69C=1f2003d5；SDM18 0x4_1EAF99EE=1。
```

### 3.3 臂 1：60p 纯录 10 s（同 u152 口径）

1. 批 A/B 均 DONE 后：**电源周期（不拔电池）** → 普通模式 FULL 16:9 59.94p。
2. **不预览**；AF-C 不半按、目标动、F1.8；**录 10 s** → 停止。
3. **电源周期（不拔电池）** → PLAY+AF-ON 服务模式 → 读：
```bash
$PY read_v95drop.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/drop_read_60p_rec.json
```

### 3.4 臂 2：60p 预览 10 s + 录 10 s（同 u155 口径）

1. **重新拔电池冷启动** → 重做 3.1（G1→361 A/B→T0→A0→SDM18→NOP-1→NOP-2）→ 3.2（批 A/B）。
2. 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：**先预览 AF-C 10 s（不动快门）→ 再录 10 s（同姿势）** → 停止。
3. 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读：
```bash
$PY read_v95drop.py --apply --mode 60p_prev_rec \
  --out <workdir>/work/round11/drop_read_60p_prevrec.json
```

### 3.5 两臂对比（判 PREVIEW_RECORD_RESIDUAL）

```bash
$PY read_v95drop.py --compare \
  <workdir>/work/round11/drop_read_60p_rec.json \
  <workdir>/work/round11/drop_read_60p_prevrec.json \
  --out <workdir>/work/round11/drop_compare_60p.json
```
- **A 高通过（≥80%）& B 掉（≤30%）** → `PREVIEW_RECORD_RESIDUAL`（差异来自预览阶段残留/录制状态）；
- **都掉** → `BOTH_ARMS_DROP`（非预览专属；查 u152 探针/时窗/pose 或共同状态）；
- **都通** → `BOTH_ARMS_PASS`（未复现 u155；核对 u155 配置/探针版本/A1 等）；
- 中间 → `ARMS_INCONCLUSIVE`（重复/拆段）。

### 3.6 30p 可选正对照（单独冷启动；不装 SDM18/NOP-1/NOP-2；无 A1）

```bash
# 拔电池冷启动 → G1 → 361 A/B → T0 → A0 → 本包批 A → 批 B → 触发 → 电源周期
# 普通模式 FULL 16:9 29.97p：预览 AF-C 10 s + 录 10 s → 停止 → 电源周期 → 服务模式
cd <workdir>/work/s9port/probe/v95drop
$PY stage_v95drop.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95drop.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
$PY read_v95drop.py --apply --mode 30p \
  --out <workdir>/work/round11/drop_read_30p.json
```
- 30p 臂无 NOP-2 ⇒ `s16_n` 可能 >0（预期）；30p 判据以 `30P_CONTROL_OK` 仅证探针/字段有效，不预设通过率。

### 3.7 录后/异常检查

- 回读：cave `0x4_1CA38900` 起 864 B = `cave_v95drop_merged.bin`；11 站点 hook 字；NOP-1/NOP-2/SDM18 回读值；
- 读 `verdict.codes` 含 `Y1_IDENTITY_OK`（或 `CONSISTENT`）说明洞/站点口径自洽；若 `Y1_IDENTITY_MISMATCH` 先看 warnings（RMW/触发/半装）；
- 异常（黑屏/掉线/震动/USB 超时/写桩 STATUS≠0）**立即拔电池**，不要继续录制或反复 ARM；
- 回滚 = 拔电池/完全断电冷启动（清 DRAM cave/hooks/洞 + EL3 写桩）；本包不写 NAND、不改持久存储。

## 4. 判读速查（先看 `verdict.conclusion/codes/reasons/hypotheses/next` 与 `[BAR]`）

### 4.1 先核对探针有效性

- `cave.installed=false` → `PROBE_BLIND`（未装/旧包/被覆盖；勿判读）；
- 洞全 0 → `NO_HOOKS_HIT`；`Y1=CALL=out80=0` 且 `RB>0` → `ROUTE_B_ONLY`；`Y1=CALL=out80=0` → `ENTRY_NOT_REACHED`；
- `Y1_IDENTITY_OK`/`CONSISTENT` 期望出现；`Y1_IDENTITY_MISMATCH` 先看 warnings（RMW 容差 2%/5 计数）。
- 参考对号：u152 `call_frac=959/960=99.9%`；u155 `266/2906=9.2%`；ex60-noA1 `432/3792=11.4%`。

### 4.2 第一决策点：out+0x80（`[O80 0x3825D0]`）

| 观测 | 含义 | 下一步 |
|---|---|---|
| **main(0/1) 为主**（`OUT80_MAIN_DOM`） | gate ret0 的结果码多为 0/1 → S78 多为 0/1 → D1/D2 不是主因；掉点只可能在 D5（w21 被前置门杀）或 D3/D4 | 看 `D5_est`（`w21==0` 且非 D1/D2）与 `D3_n`/`D4S_s6`；若 `D5_est` 大 → **C2**；看 `S12kill`/`S17kill` 归因 |
| **other(2..5) 为主**（`OUT80_OTHER_DOM`） | out+0x80 多为 2..5 → S78 多为 2..5 → D2 候选 | 看 `D2kill`：`D2kill≈out80_2..5` 且 state∉1..6 → **C3b**（`C3B_SUPPORTED`）；若 D2kill 小（state 1..6）→ `OUT80_OTHER_NO_D2` |
| **6 为主**（`OUT80_SIX_DOM`） | out+0x80=6 → S78=6 → D1 | 看 `out80_d56`：`D56==0` 且 `D1>0` → **C1**（`C1_SUPPORTED`）；D56≠0 → `OUT80_SIX_NOT_C1`（zone 码保留 6 旁路） |
| **mixed**（`OUT80_MIXED`） | 混合 | 看 D1..D5 比例与两臂差异；可能分段/状态切换 |

### 4.3 掉点类与结论

| 观测 | conclusion / codes | 判读与下一步 |
|---|---|---|
| `D3_frac≥0.5`（`D3_GATE_RET1_DOM`） | `D3_DOM`；`d3_last_s9c`=1/3/4；`arm_n`>0 加 `REARM_ACTIVE` | gate ret1 主导（S+6D≠0 → S98=6 自锁）。查 gate 0x388100 失败原因（S+9C=3/4/1；D+56/58、cam+AA0/B8、0x374450）；re-arm 高则拆段。与 u155 高 `cov_n` 矛盾 ⇒ 不应主导（除非频繁 re-arm）。 |
| `D4_frac≥0.5`（`D4_S98_STICKY_DOM`） | `D4_DOM`；`D4S_s6>D4T_n` → `STICKY_S98`；`arm_n`>0 加 `REARM_ACTIVE` | S98=6 主导：elapsed 少 → 粘滞（0x389010 写回 6）查 re-arm/外部写 S98；elapsed 多 → 看 S+A4、ctx+6EC−S+D4、u16[0F875C2A] 阈值。与 cov_n 高矛盾 ⇒ 不应常驻。 |
| main 为主 + `D5_est≥10 ∧ D5_est/(Y1−D5_nz)≥0.5` | `C2_W21_KILLED_S17`/`_S12`/`C2_W21_KILLED`；`D5_DOM`+`D5_C2`+`C2_S17`/`C2_S12`+`OUT80_MAIN_DOM`+`CALL_RATE_LOW` | **C2 成立**：w21 被前置门杀、w20 保留（gate 照进、cov 高、call 稀疏）。`S17kill≥S12kill>0` → S17（`[ctx+0x818]&2`）；`S12kill>0` → S12（cam+B7C==0∧0x7B13A0 ret=1）；都 0 → 查 S13（`Y1_s20∈{2,3}`）/T/口径。下一步：两臂对比 b7c/lens/ctx818/state；S17 → 追 flag 对象写者；S12 → 行为变量（MF/AF-C/半按/镜头驱动）或只读对照。 |
| other 为主 + `D2kill` 大 | `C3B_OUT80_OTHER_STATE_BAD`；`C3B_SUPPORTED`+`D2_DOM`+`OUT80_OTHER_DOM`；state last∉1..6 加 `STATE_BAD_LAST` | **C3b 成立**：out+0x80 2..5 为主 ∧ 0x3841F0()==0（state∉1..6）→ D2 清 w21。下一步查 state 为何停 0/7/8：0x387D80 门（S+B8/0x6D/[ctx+0x818] byte1&2）、0x3843B0 状态机、re-arm；并解释两臂 out+0x80 从 main→other。 |
| 6 为主 + `D56==0` + `D1>0` | `C1_OUT80_SIX_D56_ZERO`；`C1_SUPPORTED`+`D1_DOM`+`OUT80_SIX_DOM`（+`ROUTEB_CALL`） | **C1 成立**：D+0x56==0 → out+0x80=6 → S78=6 → D1。下一步确认区域构建器 0x385CE0/0x38A4E0 未跑（D56 无清 0 写者 ⇒ 疑 boot/整块拷贝）；route-B 调用（S0!=0∧S16）可解释少数调用。 |
| 主/out80 不匹配 | `MAIN_OUT80_CALLS_LOW_UNEXPLAINED` / `MAIN_OUT80_NO_DROP` / `OUT80_OTHER_NO_D2` / `OUT80_SIX_NOT_C1` / `MIXED_DROP_GATES` | 按 reasons/warnings 与 D 类拆解；先排除站点/RMW/守卫/触发问题，再决定下一包。 |

### 4.4 两臂对比（`drop_compare_60p.json`）

- `PREVIEW_RECORD_RESIDUAL`：纯录高通过、预览+录掉 → **差异锁定在预览阶段残留状态/录制状态**；逐项对比两臂：
  `Y1_s98`、`Y1_state`、`Y1_b7c`、`Y1_ctx818_0/1`、`Y1_d56/58`、`Y1_lens`、`S12kill`/`S17kill`、`out80` 分布、`D1..D5`、`arm_n`、`rb_n/rb_call`。
  - 若 B 的 out80 仍 main 且 S12/S17 杀高 → C2；若 B 的 out80 转 other 且 D2kill 大 → C3b；若转 6 且 D56=0 → C1。
- `BOTH_ARMS_DROP`：两臂都掉 → 非预览残留专属；核对 u152 的 pose/时窗/探针差异或共同状态（D/state/w21 门）。
- `BOTH_ARMS_PASS`：未复现 u155 → 核对 u155 配置（A1/SDM18/NOP/A1、预览时长、AF 姿势、固件/探针版本）。
- `ARMS_INCONCLUSIVE`：比例中间 → 重复或按状态/分段拆读（下一包加相位/分段）。

### 4.5 覆盖图（本包 vs u167 §6 最小探针）

| u167 §6 | 本包 | 说明 |
|---|---|---|
| Y1 入口快照（扩 X7） | **Y1 `0x389AF0`**（route-A 判定点） | S78/S6D/S98/S9C/SA4/SD4/S20/S0、cam+B7C/AA0/14F8、`[ctx+0x818]` 字节（守卫）、state、D56/58、lens 输入；**未挂 0x389414**（改由 Y1 本拍值；route-B 另计） |
| Y2 掉点分支计数 | **D12/D3/D4T/D4S/D5** + **CALL/RB** | D1 由 Y1_d1；D2 由 D12_d2kill；D3/D4T/D4S/D5 各计；`CALL`=到达 0x389BDC；`RB`=route-B |
| Y3 out+0x80 直方图 + gate 分支 | **O80 0x3825D0** + 派生 gate | 0..6 直方图 + >6 + D56/58；gate 入口=Y1_n、ret1=D3_n、ret0=Y1−D3、empty/skip 间接判（未单挂 0x3882E4/0x3882D0） |
| Y4 S12/S17/S16 | Y1 派生 s12kill/s17kill + **S16 0x389950** | S12/S17 在 Y1 同拍派生（时序边界见 §2-3）；S13 由 `Y1_s20`；S16 单计 |
| Y5 D+56/58 | Y1 与 O80 两处 | `D+0x56/58` last；O80 处在 out80 落盘时采 |
| Y6 re-arm/state | **ARM 0x387C70** + Y1_state + D12 ret | re-arm 计数；state 直方图未做（只 last；D12 返回点给出 D2 杀时的 ret 语义） |

## 5. 风险 / 安全（为什么安全）

1. **无 NAND 写、无持久化**：只读 DRAM；只写洞 PA `0x4_1A017800..0x4_1A017A00`；stage 只写 SRAM 缓冲+MB、由 EL3 写桩写 DRAM；回滚=拔电池冷启动。
2. **cave 互斥**：与 v95exit/v95conv/v95postgate/v95mini*/v94*/v95geom 同址 `0x2900`；任一旧包 live 一律拒绝（stage 门禁）；**必须拔电池冷启动**；
   O80 `0x3825D0` 与 v95postgate 同址（旧包 live 亦会被拒）。
3. **无 MMIO、无裸指针解引用**：不碰 AFPB `0x1600E800`/LDIV/LRSB/CE_STAT；唯一间接读 `[ctx+0x818]` 带 `cbz + ubfx#28#8∈{0x11,0x41}` 守卫、只读 2 字节；其余为 stock 同源或固定静态对象。
4. **不调用函数**：stub body 无 `bl/blr/br/ret`；`0x3841F0` 只采调用点返回 w0；`0x7B13A0` 只读固定输入对象 3 字节（不执行函数）。
5. **不破坏现场**：退出重放 stock 指令后 `B next`；只用 x9–x17/x16；不写 SP（ARM 仅重放 stock 压栈）；flags-dead 11/11；site clobber live 0；洞足迹逐行 `dc civac`+`dsb ish`。
6. **计数非原子/RMW**：`ldr/add/str` 可能少量丢更新；判读用比例/量级；恒等式容差 2%/5 计数。
7. **安装触发计数**：批 A/B 安装各需一次 ARM→快门；可能带入少量计数；每臂先冷启动再尽快完成 A/B；read 的恒等式/warnings 可识别异常。
8. **S12/S17 时序边界**：Y1 派生非门时刻；以 `D5_est` 为主、S12/S17 作归因；若 `D5_est` 与 `S12kill+S17kill` 差 >10%，下一包在 0x389630/0x3896A8 单挂计数。
9. **异常处置**：黑屏/掉线/震动/USB 超时/STATUS≠0 → 立即拔电池，勿继续；禁 PLAY+半快门；本机无软件救援（见 AGENTS.md 红线）。
10. **30p 臂**：不装 SDM18/NOP-1/NOP-2（S16 可能命中）；`30P_CONTROL_OK` 仅证探针/字段有效，不预设通过率；每臂各自冷启动。

## 6. 交付与回填

- 探针包：`work/s9port/probe/v95drop/`（build/stage/read/unicorn/stage_sim/cave/payload/disasm/samples/README/NOTES/SELFTEST）。
- 本计划：`work/round11/drop_probe_plan.md`。
- 上机读数建议落盘：`work/round11/drop_read_60p_rec.json`、`drop_read_60p_prevrec.json`、`drop_compare_60p.json`（30p：`drop_read_30p.json`）。
- 回填：把两臂 `verdict.conclusion/codes`、`[BAR]`、`Y1` 快照、`out80` 分桶、`D1..D5`、`S12/S17/S16/ARM`、`ids` 对账、warnings 写入 round11 报告；若 `PREVIEW_RECORD_RESIDUAL`，按 §4.4 逐项对照后单变量下一包（S17 flag 写者 / S12 行为变量 / out80 other 的 AF 目标与离焦 / C1 构建器）。
- 不改 v95exit/v95conv/v95drop 之外的包；不写 NAND；不连相机（本轮离线）。

*本文件只写 `work/round11/drop_probe_plan.md`；探针包只写 `work/s9port/probe/v95drop/`；未改其它已有文件/目录；未连相机、未跑 stage/apply、未写 NAND。*
