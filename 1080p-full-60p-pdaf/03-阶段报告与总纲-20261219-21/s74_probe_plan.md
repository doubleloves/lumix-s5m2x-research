# round11 · v9.5-s74 上机计划：`S+74` 越界（A–E 分辨）+ S0b 死后读 P_ring（60p afzone/D58=4 + 30p 对照）

> 2026-12-16｜**纯离线准备**：只读 `work/compress_pr_app.bin`（V2.7）、`work/round11/*.md|json`；**未连相机、未安装、未运行 `--apply`、未写 NAND**。
> 探针包：`work/s9port/probe/v95s74/`（`README_v95s74.md` / `NOTES.md` / `SELFTEST_v95s74.txt`）；
> S0b 只读脚本：`work/round11/read_pring.py`；本文件只写上机计划与判读速查。
> 依据：u188 `s74_range_why.md`（最重要）、u187 `state_machine_3843b0.md`、u177 `target_ac_why.md`、`af_flow_full.md`、
> u152 `af_nofocus_60p.md`、`drop_read_60p_afzone.json`、`drop_read_30p.json`、`drop_probe_plan.md`。

## 0. 一句话目标（直接回答 u188 的 S0）

1. **main（S+78≤1）恢复时 `S+74` 是否仍越界（>S+AC=42081）？** → `main_hi/main_n`（逐帧计数）+ last 快照 `s74`。
2. **越界时 `S+74 == candidate+4(base)` 吗？** → `main_hi_b/main_hi`（逐帧计数）+ `c_eqb_out/c_n`（逐候选计数）+ 复算。
3. **A–E 哪条？** → S0 复算（T/base/mode1）+ CAND 计数 + `read_pring.py` 死后全环槽：`A=base 外域早退` / `B=mode∉{1,2}` / `C=T 外推` / `D=PD 项大` / `E=mode2`。
4. **60p 与 30p 同场景差在哪？** → 对比行码 `P+0xC`、锚点 7C/80/84、`T[row]`、`P_60/P_A8/P_68/P_6A/s16`、mode、`S+74/B0/D0`。
5. 60p 的 **AF 区/shape**（D58=2 与 D58=4/1）是否改变上述量（同探针三臂）。

## 1. 探针速览（站点/字节/哈希）

- **2 站 / 单批 A（3 desc）**：
  - **S0 `0x389BD8`**（route-A `0x3830A0` 入口前；`x21=S,x22=P`）：S+74/S+4/S+70/S+B0/S+D0/S+D8..DB/S+B8/S+78/S+80/S+A4/S+A8/S+AC/S+10；
    `main_hi`（main 且 S+74>AC）/`main_hi_b`（且==base0/1）/`other_hi`；state 直方图 0..8；S78 直方图 0..6；
    环槽（守卫）：`p_mode/p60/p_a8/rowcode/T[row]/s16(f0,f1)/rec0_base/rec1_base/K/a7c/a80/a84/p8a`。
  - **CAND `0x381164`**（`0x37DF60` 返回后）：`c_ret/c_base/c_rec0/c_mode`；`c_eqb`（w0==base）/`c_eqb_out`（==base 且 base 出域）/`c_gtac`（w0>AC 且≠base）/`c_m1/c_m2`。
- **cave**：`0x2900..0x2C68`（limit 872 B）；**code 848 B + pad 0 = payload 848 B**（余 24 B；不碰 L96 `0x2C68`）。
- **洞**：`0x17800..0x17A00`（8×64 B；行 0–3=S0，行 5=CAND；57 字段）。
- **哈希**：
  - `probe_hash` = `6d9e4d15c8ccac6f346fd292ffa14662039fb5df57fd1e748d887bf55ca942fa`
  - cave code/payload = `537784ce8db711b9d71c573b60d5c9daf53931ba27834d99b73cd61c4ed12ef8`（848 B）
  - 批 A NEW（856 B）= `ea9e3f185f9394f9f68a7138d10b8f33781e8cc82fcb519717148ed3026a3e60`
  - 批 A DESC（48 B）= `279c554cde007d0f7d2783deac50617c65a58be268f6791a60a9ae4c04d7e884`
  - 批 A EXP_STOCK（856 B）= `c96f5b2b805fdea933d0f0ba8401f5f247a563ad9310bf83d3589398f0a48667`
  - 站点：S0 `0x389BD8` hook=`0x17f1e34a`（LE `4ae3f117`）；CAND `0x381164` hook=`0x17f20685`（LE `8506f217`）。
- **互斥**：与 v95pd2/v95drop/v95exit/v95conv/v95postgate/v95geom*/v95mini*/r6*/r5/r4/v94a 同 cave 0x2900 互斥（旧包 live 一律拒绝）；
  **S0 与 v95conv IN1 同址**；必须拔电池冷启动。
- **离线验收**：`SELFTEST_v95s74.txt`（build+Unicorn 22+read 16+stage 25+stage_sim 16 = 79 PASS；`read_pring --self-test` 15 PASS）。
- **S0b**：`work/round11/read_pring.py`（服务模式只读；约 75 次 0x48；`S+0xC0→P_ring` 守卫；复算 T/base/mode1；A–E 判读；FakeCam 自测 15 PASS）。

## 2. 复算与 A–E 判读树（read 两个脚本同口径）

**公式（u188；本次逐指令再核）**：
```
T[row] = rc<=0xFFFF ? a84 + ((rc*(a80-a84)+0x8000)>>16)
                     : a80 + (((rc-0x10000)*(a7c-a80)+0x8000)>>16)      # 有符号 asr，无 clamp
base   = T[row] + ((K*s16 + 0x8000)>>16)                                  # K=ring+0x61B8
mode1  = T[row] + trunc(P_A8*s16 / 100000.0 / P_60)                       # P_60==0 → 返回 base
```
其中 `s16 = s16[ring+0x6290+2*(face*0xc36+idx)]`，`P_A8 = u16[ring+0x6278]`，`P_60 = double[ring+0x6230]`，`K = u32[ring+0x61B8]`，`rc = u32[ring+0x61DC+4row]`，`T = u32[ring+0x616C+4row]`，锚点 `a7c/a80/a84 = ring+0x624C/50/54`，`idx/row = (S+70>>16)/(S+70>>8)`。

**判读树（先看 `S+74` 是否 == base / == mode1，再看 mode/T）**：

| 观察 | 判定 | 下一步 |
|---|---|---|
| `S+74` 在 `[A8,AC]`、`main_hi=0`（main 帧） | **IN_RANGE**（`60P_S74_IN_RANGE`/`30P_S74_IN_RANGE`） | 目标换算正常；若仍不合焦/慢 → 候选/评分/state/re-arm（S1/S2）；不再追量纲 |
| `S+74 == rec0/1_base` 且 `base∉[A8,AC]`；`mode∈{1,2}` | **A**（`60P_S74_A_BASE_EARLY`） | 根因：`Trow>AC`/T 复算不符/`rowcode>0x1FFFF`/锚点出域 → `A_BASE_T_EXTRAP`（C 型根因）；否则 `base_exp>AC` → `A_BASE_K_TERM`（K·s16 把 base 推过域；查 K vs P_60 两套系数） |
| `mode∉{1,2}`（或 `W02 bit3=1`、`mode1 ∧ P_60==0`）且返回 base | **B**（`60P_S74_B_MODE`） | 查 `P_obj+0x58` 的 `0x78E7F0` 写者 / `P_60` 更新 / `W02` 来源（read_pring 已读 W02/W03） |
| 公式路径（`S+74==mode1 f0/f1`），`Trow>AC` / T 复算不符 / `rowcode>0x1FFFF` / 锚点出域 | **C**（`60P_S74_C_T_EXTRAP`） | 对比 60p vs 30p 的 `P+0xC[0..18]` 行码与 `P+0x7C/80/84` 锚点（`0x37C090` 的 fps 16683 vs 33367 µs 项） |
| 公式路径，`Trow∈[A8,AC]`，但 `mode1>AC`（或 base 的 K·s16 项大） | **D**（`60P_S74_D_PD_TERM`） | 查 `P_60/P_A8/s16`（`s16` 大小/符号、`P_A8=9822`、`P_60` 是否 mode1 值）；对照 30p 同场景；核 `K` 与 `P_60` 一致性 |
| `mode==2`（CAND `c_m2` 占比高 / last `p_mode=2`） | **E**（`60P_S74_E_MODE2`） | `0x78E830(P+0x8A,T)+0x78ED00` 表插值；读 `mode2_cache(+0x9668+4row)`、`P+0x8A` 与 `0x78ED00` 输入/输出/表 |
| 计数与快照互相矛盾 / 无精确匹配 | **MIXED** | 先看 warnings（T mismatch、p_ok<main_n、base 复算不符、锚点异常、W02 gate），用 read_pring 复核全环槽 |

**CAND 计数佐证**：
- `c_eqb_out` 高 → 候选级 A（base 外域早退）普遍；`c_eqb_out/c_n` 与 S0 `main_hi_b/main_hi` 应同量级（若差异大：CAND 含 other 帧或 last call≠选中帧）。
- `c_gtac>0` 且 `c_eqb_out≈0` → 公式路径越界（C/D/E）；`c_gtac/c_neb` 给比例。
- `c_m1/c_m2/c_mo` → mode 分布；`c_eqb>0` 但 `c_eqb_out=0` → base 在域内却返回 base（gate①/W02、P_60=0、或 mode1 巧合）。

## 3. 上机分组与命令

> **原则**：① 每组/每臂**各自冷启动**（cave/洞同址；同 boot 计数会累积；若同一 boot 连续换臂，必须在 read 时注明分界且不能把累计当单臂）；
> ② 60p 组补丁序列同 pd2（361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 @0x37DCE8 → NOP-2 @0x38969C；无 A1）；
> ③ 30p 组只 361 A/B → T0 → A0（不装 SDM18/NOP-1/NOP-2）；④ 本包仅**一次** `--apply`（3 desc）；⑤ 禁 PLAY+半快门；异常拔电池。

### 3.1 60p 组（补丁序列同 pd2；AF 区三臂）

**臂 1：afzone `D58=2`（复现 u181/drop afzone：main 35.4%）** — 推荐首跑。
**臂 2：`D58=4`（复现 u152 pg60：main 100%、S+74=47728 越界）**。
**臂 3（可选）：`D58=1` 纯录 10 s（同 pd2 60p 纯录：main 0%、码5 100%）**。
> AF 区/模式操作沿用 drop/afzone 轮：普通模式 FULL 16:9 59.94p，按运行时 AF 区设置切到目标 shape（`D+0x58` 由 AF 区/模式决定；上机前在菜单里确认当前 AF 区模式，记录 `D58` 读数；read `--anchors` 会回读 `D+0x56/0x58` 确认）。
> 每臂：录制（预览 AF-C 10 s + 录 10 s 或纯录 10 s；AF-C 不半按 / 目标动 / F1.8，同既有轮次口径）→ 停止 → 电源周期（不拔电池）→ 服务模式读 + S0b。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# --- 冷启动（拔电池）---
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
# 8) 本包批 A（cave+S0+CAND；3 desc；NEW=856 B）
cd work/s9port/probe/v95s74
$PY stage_v95s74.py --plan-only
$PY stage_v95s74.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=3 SKIPPED=0；cave=pkg；s0/cand 均 pkg；新洞预读全 0。
# 9) 录制（按臂 1/2/3；A+B+T0 常 t0_63=0xFFFF ⇒ 必须 --allow-baseline-mismatch）
# 10) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读探针洞：
$PY read_v95s74.py --apply --mode 60p_afzone2 --anchors \
  --out <workdir>/work/round11/s74_read_60p_afzone2.json
# 11) 同 boot 紧接 S0b（服务模式，不占 cave；约 75 次 0x48）：
$PY <workdir>/work/round11/read_pring.py --mode 60p_afzone2 \
  --out <workdir>/work/round11/pring_read_60p_afzone2.json
```

- **臂 2/3 需重新拔电池冷启动**，重复 1→8→9→10→11，`--mode` 分别换 `60p_afzone4` / `60p_rec`，输出另存 `s74_read_60p_afzone4.json` / `s74_read_60p_rec.json`。
- 若希望节省冷启动：同一 boot 可在臂 1 的 10→11 后再录制臂 2（洞计数累积）——**不推荐**（main_hi/main_n 混臂）；如做，必须在 read 里用分界/差值并明确标注。

### 3.2 30p 组（同场景、同 AF 区；正对照）

```bash
# 拔电池冷启动 → G1 → 361 A/B → T0 → A0（不装 SDM18/NOP-1/NOP-2）→ 本包批 A
cd work/s9port/probe/v95s74
$PY stage_v95s74.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
# 普通模式 FULL 16:9 29.97p，同场景/同 AF 区（D58=2）：预览 AF-C 10 s + 录 10 s → 停止 → 电源周期 → 服务模式
$PY read_v95s74.py --apply --mode 30p --anchors \
  --out <workdir>/work/round11/s74_read_30p.json
$PY <workdir>/work/round11/read_pring.py --mode 30p \
  --out <workdir>/work/round11/pring_read_30p.json
```

### 3.3 回读核对
- cave PA `0x4_1CA38900` 起 848 B = `cave_v95s74_merged.bin`；S0 hook `0x389BD8`=`0x17f1e34a`；CAND hook `0x381164`=`0x17f20685`；
  前置 NOP-1/NOP-2=`1f2003d5`、SDM18 `0x4_1EAF99EE=1`。
- 离线复查（无相机）：
  ```bash
  cd work/s9port/probe/v95s74
  PY=../../../../.venv-mac/bin/python
  $PY read_v95s74.py --raw sample_raw_60p_A_OFFLINE.bin --mode 60p_afzone2 --cave-file cave_v95s74_merged.bin
  $PY read_v95s74.py --raw sample_raw_30p_IN_OFFLINE.bin --mode 30p --cave-file cave_v95s74_merged.bin
  $PY ../../../round11/read_pring.py --self-test
  ```

## 4. 读数表（回填；每臂一行）

| 臂 | 配置/AF 区 | D58 | S0 帧（main/other） | main_hi | main_hi_b | S+74 last | S70(col,row,idx) | S+B0 | S+D0 | S+78 | state 5/6/8 | mode | T[row] | T 复算 | 行码 | 锚点 7C/80/84 | P60 | P_A8 | s16 f0/f1 | rec base0/1 | CAND n/eqb/out/gtac/m1/m2 | 结论/cause |
|---|---|---|---:|---:|---:|---|---:|---:|---:|---:|---|---:|---:|---|---|---|---:|---:|---|---:|---:|---|---|
| 60p afzone2 | 361+T0+A0+SDM18+NOP1/2；D58=2 | 2 | | | | | | | | | | | | | | | | | | | | |
| 60p afzone4 | 同；D58=4 | 4 | | | | | | | | | | | | | | | | | | | | |
| 60p rec | 同；D58=1 纯录 | 1 | | | | | | | | | | | | | | | | | | | | |
| 30p afzone2 | 361+T0+A0；D58=2 | 2 | | | | | | | | | | | | | | | | | | | | |

S0b 对照表（`read_pring` JSON）：`T[19]`、`rowcode[19]`、`K`、`R+0x61CC`、`P_obj mode/P60/P68/P6A/锚点/8A`、`rec face0/1`、`mode2_cache`、`W02/W03`、`D56/D58`、`recompute.T_match/base_exp/mode1`、`verdict.conclusion/cause`。

## 5. 判读步骤（拿到读数后按顺序）

1. **先看有效性**：`cave.installed`（`PROBE_BLIND`）、`any_hit`（`NO_HOOKS_HIT`）、`p_ok` vs `main_n`（环槽覆盖率）、`state` 合计 vs `S78` 合计。
2. **直接回答主问题**：
   - 60p 各臂：`main_hi/main_n`（main 拍越界比例）与 `main_hi_b/main_hi`（越界且==base 比例）；
   - 30p：`main_hi` 是否 0；last `S+74` 是否在 [A8,AC]；
   - 若 60p `main_hi=0` 且 30p 也 `main_hi=0` → 目标换算正常；`47728/AC` 是旧 main 结果 + other 保留/state8 自锁的累积 → 主攻 `0x380560`/AF 区/shape/state（S1/S2）。
3. **A–E**：用 `cause` + `recompute` + `cand`：
   - `A_BASE_K_TERM`：K·s16 把 base 推过 AC；对照 60p/30p 的 `K=(R<<16+5)/10`、`P_68/6A`、`P_A8`、`s16`、`R=...`；核 `P_60` 是否与 `K` 两套系数不一致（u188 §1.5）。
   - `A_BASE_T_EXTRAP` / `C_T_EXTRAP`：对比 60p/30p 的 `rowcode[0..18]`、锚点 `a7c/a80/a84`、`T[row]`；重点 `0x37C090` 的 fps 16683 vs 33367 µs 项与锚点是否陈旧/超 AC。
   - `D_PD_TERM`：`T` 域内但 PD 项大；看 `s16` 大小/符号、`P_A8`、`P_60`（是否 1.0/未更新）、`P+0x68/6A`；对照 30p。
   - `E_MODE2`：`P+0x8A`、`mode2_cache`、`0x78ED00` 表。
   - `B_MODE` / `W02_GATE`：`P+0x58` 写者、`P_60`、`W02/W03`。
4. **30p 对照**：若 30p `IN_RANGE` 而 60p `HI` → 60p 特异（行码/锚点/PD payload/mode）；若 30p 也 `HI` → 共享换算或场景真在上端（需换场景/距离再判）。
5. **AF 区/shape 臂对比**：`D58=2` vs `D58=4` vs `D58=1` 的 `S+74`/`T[row]`/`rowcode`/`s16`/`main_hi`：若 `S+74` 随 AF 区/形状大幅变化 → 候选行/ROI 选择是主因；若 `main_hi` 仍高且 `S+74` 与 AF 区无关 → 换算/锚点/系数。
6. **本包不做**：不改 `0x37DF60` 钳位/早退、不改 `0x388A04`、不改 `S+A8/AC`、不投 SDM B-2/44B（在 S0/S0b 读数前）；下一步若需行为 A/B，按 u188 §5 优先级（S1→S2→S3 诊断 A/B→S4/S5）。

## 6. 下一步排序（根据本轮结果）

| 结果 | 优先下一步 | 说明 |
|---|---|---|
| `60P_S74_A_BASE_EARLY` + `A_BASE_K_TERM` | 只读对比 60p/30p 的 K、P_68/6A、P_60、s16、R；必要时 S3「绕过 base 越界早退」诊断 A/B（仅当 mode1 本可算对） | 先证 K vs P_60 两套系数是否失配 |
| `60P_S74_A_BASE_EARLY` + `A_BASE_T_EXTRAP` / `C_T_EXTRAP` | 读 `0x37C090` 输入（GetSensorFps/0x3576D0/0x36FC00）与 `P+0xC[0..18]` 行码；对比 60p vs 30p 锚点 7C/80/84 时间状态 | 行码/fps/锚点陈旧 |
| `60P_S74_D_PD_TERM` | 查 `s16` 大小/符号、`P_60` 更新、`P_A8=9822`、PD_CTX 面0/冷热（v95pd2 同轮可做） | 量纲/系数或 payload |
| `60P_S74_E_MODE2` | 反汇编/读 `0x78E830/0x78ED00` 表 + `P+0x8A` + `mode2_cache` | 表义未展开 |
| `60P_S74_B_MODE` / `W02_GATE` | 查 `0x78E7F0` 写者、`P_60`、W02/W03 来源 | 模式门 |
| `60P_S74_IN_RANGE` | 转 S1/S2：`0x380560` 评分/候选、AF 区/shape、state/re-arm；量纲降级 | main 可恢复则非换算 |
| `main_hi` 高但 `p_ok` 低 | 先查 S0 采样覆盖（main 帧是否到 0x389BD8；与 v95conv IN1 同口径） | 读 warning |

## 7. 安全 / 回滚 / 边界

- 全程**只读 DRAM**；无 MMIO；**不写 NAND**；离线不 `--apply`；上机只写洞 `PA 0x4_1A017800`、只写 SRAM 缓冲 + MB、由 EL3 写桩写 DRAM cave/站点；
  异常（黑屏/掉线/震动/USB 超时）**立即拔电池**。
- 回滚：拔电池/完全断电冷启动（清 DRAM cave/hooks/洞 + EL3 写桩）；本包不内嵌旧包 restore；不写持久存储。
- 本包同 cave 0x2900 与 v95pd2/v95drop/... 互斥；S0 与 v95conv IN1 同址；**必须拔电池冷启动**；旧包 live 由 stage 拒绝。
- 本计划只读/只写离线产物；`sample_*` 为合成场景；`read_pring.py` 未真机验证（FakeCam 15 PASS），首次上机先看 `guard_ok/in_ring_base_range` 与 `n48`。
- 与既有报告的关系：u188 是公式/分支依据；u177 的「base+表项+修正」公式已被 u188 更正为 `T[row]+corr`，base 只做早退/fallback；本包按 u188 口径复算。
