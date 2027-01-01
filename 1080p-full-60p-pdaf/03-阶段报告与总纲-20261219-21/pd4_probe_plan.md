# round11 · v9.5-pd4 上机计划：运行期位表/plane2 扫描一枪定 A/B/C（60p 组 + 30p 组）

> 2026-12-16｜**纯离线准备**：只读 `work/compress_pr_app.bin`（V2.7）、`work/round11/*.md|json`、`v95pd3` 包；
> **未连相机、未安装、未运行 `--apply`、未写 NAND**。
> 探针包：`work/s9port/probe/v95pd4/`（`README_v95pd4.md` / `NOTES.md` / `SELFTEST_v95pd4.txt`）；本文件只写上机计划与判读速查。
> 依据：u199 `payload_block_chain.md`、u194 `score_zero_root.md`、u195 `grid_4119_4113.md`、u196 `state0_misc.md`、`chain_master_20261216.md`、`pd3_probe_plan.md`、`pd2_read_60p_rec.json`（13:37）、v95pd3 读数。

## 0. 一句话目标与 3 个待定项

同一探针包在 60p（广域+动目标+录 10 s）与 30p 正对照各一次冷启动、两次 ARM→快门内完成，**在运行期**读位表/plane2 内容（不依赖服务模式 anchors——实测开机后 `PD_CTX[6]`/`P_cur`/`S` 被清零）：

- **A（plane2/位表空/稀疏）**：block0/1 位表 `u8[779]` 的 19 行非零（行平均）+ plane2 `19×180 u16` 的 19 行与 4 相非零（行/相平均）；`flag0/1`、`recval0/1`、`ROI`、`head`。
- **B（block 选择）**：block0 vs block1 的位表/plane2 密度对比 + `arg10`（0=block0 / 1=block1）+ `S+A4` / `P_cur+0xB0` / `recval0`（60p 预期 `S+A4=0→desc0→趟0 block0；趟1 block1|block0`；30p `S+A4=1→block1`）。
- **C（ROI/窗错位）**：ROI `col0,row0,W,H` 是否合法/覆盖候选行带 `3..12`、列带 `7..28`；位表/plane2 有值但不在候选行带；或行带内位表/plane2 有值但 score 仍 fail（cand/窗/0.533 门/`|s16|`）。
- 附：SCORE 最小集（score/thr/pass/fail/hist/候选/arg10/fallback）、GATE 码直方图、Y1（S+A8/AC/S74/B0/D0/A4/S78、S78×state）、`P_cur` mode/P60/锚点/P_A8。

> **为什么这样能定**：pd3 已证 `cold=941/941`、`flag0=1`、`W/H=41×19`、`fail=4024/4047=99.4%`、`pass=23`、`last=0/thr=4`、`arg10=0`；但缺“位表/plane2 内容”。pd4 在每次冷快照入口 `0x37DC50`（`0x379AE0` 之后）直接扫槽内位表与 plane2，样本累计后求平均 → 直接回答“两块空/稀”还是“一块空另一块密”还是“有值但不在候选行/窗”。

## 1. 探针速览（站点/字节/哈希）

- **4 站两批**：
  - 批 A（cave+3 站；4 desc，NEW=884 B，DESC=64 B）：**Y1 `0x389AF0`** / **SCORE `0x380CE0`** / **BLK `0x37DC50`**（含运行期 bit/plane2 扫描）。
  - 批 B（1 站；1 desc，NEW=4 B，DESC=16 B）：**GATE `0x382148`**。
- **cave**：`0x2900..0x2C68`（limit 872 B）；**872 B code + 0 pad = 872 B payload**（文件尾正好 `0x2C68`，不碰 L96）。
- **洞**：`0x17800..0x17A00`（8×64 B；**123 字段**；`0x1FC..0x1FF` 保留）。
- **扫描**：BLK 入口每 8 次扫 1 次（`blk_n & 7 == 1`）、`nscans` cap=256（覆盖首 ~2048 次 BLK ≈ 21.8 s @94/s）；累加和低16=block0 / 高16=block1；plane2 另给 4 相 u32。
- **哈希（`build_v95pd4.json`）**：
  - `probe_hash` = `37be9500ed3ebf72941771edf8883014607f02f6deb646be3975555ccee72958`
  - cave code = `db39fe98cc1dd6044e434099af0019b6954afe84a0eebfb659048d01270da63d`（872 B）
  - cave payload = `db39fe98cc1dd6044e434099af0019b6954afe84a0eebfb659048d01270da63d`（872 B，pad 0）
  - 批 A NEW / DESC / EXP = `5f0af698…9649`（884 B）/ `f01b5eef…c652`（64 B）/ `5e53ea38…4fe2`（884 B）
  - 批 B NEW / DESC / EXP = `7a2932f4…347f`（4 B）/ `0003a4ba…090e`（16 B）/ `0a57a20c…62f0`（4 B）
- **离线验收**：build 审计 OK + Unicorn **25** + read self-test **24** + stage offline **32** + stage_sim **23** = **104 PASS / 0 FAIL**（`SELFTEST_v95pd4.txt`）。
- **站点字节/hook 字**：见 `v95pd4/README_v95pd4.md §二` 与 `build_v95pd4.json hooks`。
- **耗时（预计最坏）**：1 次扫描 ≈ 35.7k–44.1k 指令（空→全非零）/ 14.9 KB DRAM 读；941 次/10 s → 118 次扫描 ≈ 4.2–5.2M 指令（≈0.04%–0.05% 单核 @1 GHz）≈ 1.8 MB；cap 256 ≈ 9.1–11.3M 指令 / 3.9 MB；单次附加 ~36–44 µs（保守 50–200 µs）每 8 次调用一次。

## 2. 离线核实（先读，决定判读）

1. **BLK 扫描口径（`0x37DC50` 入口，`x0=PD_CTX 槽`）**：
   - bit0=`slot+0xC100`、bit1=`slot+0xD96C`（`u8[779]`=19×41，`row*41+col`）；plane2 block0=`slot+0x358C`、block1=`slot+0x85C4`（19×180 u16，`idx=180*row+col+2+45*b`）。
   - 扫描在 `0x379AE0` 重建之后；`flag=0` 的块位表是 payload 原值（不重建）。
   - `bitrow_r` 低16=block0 / 高16=block1；`ph2row_r` 同；`ph2ph_0..3`=block0 相0..3、`4..7`=block1；每相 45 列（含 4 个未用槽；消费端读 `45b+2..45b+42`）。
2. **判读阈值（工程口径；以 `[SCAN]` 精确数字为准）**：
   - `EMPTY` = 每扫描平均 <0.5 格；`SPARSE` = 密度 <10%（bit 779→<77.9；plane2 3420→<342）；`DENSE` ≥10%。
   - 候选行带 `3..12`（zone 行 4..11 ± window 1；u195/pd2）；band：`EMPTY`<0.5、`LOW`<5%、`OK`≥5%。
   - 列带 `7..28`（zone 列 9..26 ± window 2）仅用于 ROI 覆盖提示（warning/`roiX_covers_band`）；cave 无列边际。
3. **SCORE/GATE/Y1**：同 pd3。`arg10`=末次评估的主块（`[sp+0x28d8]`；desc `+0xC`，`0x382C38` 固定 1）；`score` 失败≠码5（见 u194）；GATE 码 0/1/4/5/3/2。
4. **服务模式 anchors**：`--anchors` 可选；已知开机后 `PD_CTX/P_cur/S` 常被清零 → anchors 可能全 0；**不要据此判 A**；洞内运行期扫描为权威。默认 `read --apply` 不读 anchors（约 350 次 `0x48`）。

## 3. 上机分组与命令

> **60p 组前置补丁序列（按 lead 指令；无 A1）**：
> 拔电池冷启动 → G1 装 EL3 写桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 @0x37DCE8 → NOP-2 @0x38969C → **本包批 A → 批 B**。
> **30p 组**：拔电池冷启动 → G1 → 361 A/B → T0 → A0（**不装** SDM18/NOP-1/NOP-2）→ **本包批 A → 批 B**。
> 每组各自冷启动；同一 boot 内完成：G1 → 前置 → 批 A（ARM→快门）→ 批 B（ARM→快门）→ 电源周期 → 录制 → 电源周期 → 服务模式读。
> **不要**在正常录制时加 `--allow-stale`；A+B+T0 常 `t0_63=0xFFFF`，需 `--allow-baseline-mismatch`。
> 本包与 v95pd3/v95pd2/v95drop/v95exit/v95conv/v95postgate/v95mini*/v94*/v95geom* 同 cave 0x2900 互斥；**4 站点与 v95pd3 同址**（Y1 hook 字也相同 `0x17f1e384`；stage 以 cave+其它 3 站判别旧包）；旧包 live 由 stage 门禁拒绝（需冷启动）。

### 3.1 公共准备（每组各自冷启动）

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（本包与 v95pd3/v95pd2/... 同 cave 0x2900 互斥）
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# --- 以下仅 60p 组 ---
# 5) SDM18+0x8E 0→1（PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 7) NOP-2 @0x38969C（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1
```

### 3.2 安装本包（A/B 两批；每组重装）

```bash
cd <workdir>/work/s9port/probe/v95pd4
PY=../../../../.venv-mac/bin/python
$PY stage_v95pd4.py --plan-only
# 批 A（cave+Y1/SCORE/BLK；4 desc；NEW=884 B；cave=872 B payload）
$PY stage_v95pd4.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；cave=pkg；Y1/SCORE/BLK=pkg；GATE=stock；新洞预读全 0。
# 批 B（GATE；1 desc；NEW=4 B；依赖批 A）
$PY stage_v95pd4.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=1；A 3 站点 + GATE 均 pkg；cave=pkg。
# 回读核对：cave PA 0x4_1CA38900 起 872 B = cave_v95pd4_merged.bin；4 站点 hook 字见 README §二。
# 前置回读：NOP-1 0x4_1CDB3CE8=1f2003d5；NOP-2 0x4_1CDBF69C=1f2003d5；SDM18 0x4_1EAF99EE=1。
```

### 3.3 60p 组

1. 批 A/B 均 DONE 后：**电源周期（不拔电池）** → 普通模式 FULL 16:9 59.94p。
2. **不预览**；AF-C 不半按、目标动、F1.8；**录 10 s** → 停止（与 v95drop/pd3 60p 同口径）。
3. **电源周期（不拔电池）** → PLAY+AF-ON 服务模式 → 读（默认只读洞+cave；不加 `--anchors`）：
```bash
$PY read_v95pd4.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/pd4_read_60p_rec.json
# 可选交叉核对（服务模式常被清零，往往全 0；慢）：加 --anchors --skip-phase
# 若需确认扫描覆盖：看 JSON analysis.scan.nscans / expected_nscans 与 verdict codes SCAN_CAP/SCAN_NONE。
```

### 3.4 30p 组（正对照；单独冷启动）

1. 拔电池冷启动 → 重做 3.1（仅 361 A/B→T0→A0，**不装** SDM18/NOP-1/NOP-2）→ 3.2（批 A/B）。
2. 电源周期（不拔电池）→ 普通模式 FULL 16:9 29.97p：预览 AF-C 10 s + 录 10 s → 停止（与 v95drop/pd3 30p 同口径）。
3. 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读：
```bash
$PY read_v95pd4.py --apply --mode 30p \
  --out <workdir>/work/round11/pd4_read_30p.json
```

### 3.5 录后/异常检查

- 两组读数落盘后先看 `verdict.conclusion/codes/reasons/next`、`[BAR]` 与 `[SCAN]`。
- 回读：cave `0x4_1CA38900` 起 872 B = `cave_v95pd4_merged.bin`；4 站点 hook 字；NOP/SDM18 回读值。
- 对账：`nscans` 与 `min(256,(blk_n-1)//8+1)`；`sum(ph2_0 rows_sum)==sum(ph2_0 phases_sum)`（两块都要相等）；`S78 hist`/`cross`≈`y1_n`；`P_AC`≈6；`head=recval`；ROI 合法。
- 异常（黑屏/掉线/震动/USB 超时/写桩 STATUS≠0）**立即拔电池**，勿继续；回滚=拔电池/完全断电冷启动。

## 4. 判读速查（先看 `verdict.conclusion/codes/reasons/next` 与 `[BAR]/[SCAN]`）

### 4.1 先核对探针有效性

- `PROBE_BLIND`：cave 读回 != 本包（未装/旧包/被覆盖）→ 勿判读，先确认 stage A/B 均 DONE 与冷启动。
- `NO_HOOKS_HIT`：洞全 0（4 站均未命中）。
- `SCAN_NONE`：`blk_n>0` 但 `nscans=0`（首拍 `x0=0` 或未命中节拍）→ 位表/plane2 无样本；重跑。
- `SCAN_CAP`：`nscans=256`（后续未再扫；样本只覆盖前 ~2048 次 BLK）；结合 `blk_n` 判断录制窗口是否在覆盖内。
- warnings：`S78`/`cross` 合计≠`y1_n`；`nscans` 与 `blk_n` 推定不符；plane2 行合计≠相合计（RMW）；`P_AC≠6`；`P_B0 vs S+A4`；`code5 > fb0+pass`；ROI 未覆盖候选带。
- 边界：`nscans` 是扫描次数（每 8 次 BLK 1 次）；`[SCAN]` 数值是**平均/扫描**（`累加和 / nscans`）；候选行带固定 `3..12`；plane2 相=45 列（含 4 未用槽）；bit 非零字节非 popcount。

### 4.2 A/B/C 判读树（核心）

read 自动给 `conclusion`（下表左列）；人工按 `[SCAN]` 复核。`bit0/bit1`、`ph2_0/ph2_1` 的 `total_avg`、`band_avg`、`rows_avg`、`phases_avg` 都在 `[SCAN]` 与 JSON `analysis.scan`。

| conclusion（read 规则） | `[SCAN]` 观测（人工复核） | 判读 | 下一步 |
|---|---|---|---|
| `60P_PD4_A_PLANE2_EMPTY` | 两块 `bit total_avg`<1 且 `ph2 total_avg`<1（全空/近空） | **A：源空/未供到两块**（producer/载荷） | 走产数/完成侧载荷线；不要先调 score 阈值或改 `S+A4` |
| `60P_PD4_A_SOURCE_SPARSE` | 两块 `ph2 total_avg`<342 且 `bit total_avg`<78（均 <10%）；看 `ph2 phases_avg` 是否只聚某相 | **A：源/plane2 稀疏**（或 h1v3 8-wide 相/行打包不匹配） | 看 ph2 行/相分布（是否只在行 13..18 / 只某相）；走 producer/请求侧；不动 `0x380560`/`W5C80..8C` |
| `60P_PD4_A_BIT_REBUILD` | plane2 候选行带 OK（`ph2_X band_level=OK`）但位表行带均不 OK（两块 bit 稀） | **A→重建/ROI/布局**（stage C 没把 plane2 变成 bit；或 ROI/flag/180-45 相步错） | 查 `flag0/1`、`block+5..+8`、`0x379AE0` stage C、`0x37A3FC` ROI 调整；不是 score 阈值 |
| `60P_PD4_B_BLOCK_SELECT` | 仅一块 DENSE（bit 或 ph2 ≥10%），另一块空/稀；`arg10` 评的是**空/稀**那块 | **B：块选择/不对称**（`S+A4`/`P_cur+0xB0`/`recval0`/`flag`/desc 驱动） | 对照 `S+A4`、`P_cur+0xB0`、`recval0/flag`、`arg10`；注意 60p 趟1 会评 `block1\|block0`（8 bit），若趟1 仍 fail 回到 A/C；对照 30p |
| `60P_PD4_C_ROI_MISMATCH` | `ROI0` 或 `ROI1` 越界（`col0+W>41` 或 `row0+H>19` 或 W/H=0） | **C：ROI 越界/宽高错** | 读 `block+5..+8` 与 payload raw ROI；查 `0x37A3FC` ROI 调整/`0x379AE0` 写入；不要先动位表/阈值 |
| `60P_PD4_C_ROW_MISMATCH` | bit 有值（`bit total_avg`>0.5）但评分块 band 不 OK（行 3..12 稀/空）；常见非零在行 13..18 或 0..2 → `BITx_OUTSIDE_BAND` | **C：位表/plane2 有值但不在候选行带**（行偏移/宽高/zone 错位；41×19 vs 41×13） | 对照 `ROI`、`S70` 候选行（`s12/s14`）、zone rect（`--anchors` 读 D+0x45.. 或读 `S+0x12/14`）；查 `0x37EE50` 夹取/`0x381D90` zone |
| `60P_PD4_C_WINDOW` | 评分块 band 内 bit 或 ph2 OK（≥5%）而 score fail | **C：窗/cand/zone/0.533 门/`\|s16\|`** | 看 `cand=(col,row)` 与 zone/ROI、GATE 码、SCORE hist、`arg10`；查 `0x37EE50` 窗/ROI 夹取、`0x3810D4` 0.533 门、`0x380D0C` `\|s16\|` 门 |
| `60P_PD4_MIXED` | 未落入上述（含 `nscans=0`） | 混合/样本不足 | 按 `[SCAN]/[BLK]/[SCORE]/[GATE]` 与 §4.3 逐项拆；先确认 `nscans`/warning |

**关键单看（人工复核要点）**：
- **A 的精确形态**：`bit0/bit1` 行平均（19 行；关注行 3..12 vs 其余）与 `ph2` 行/相平均。若 `ph2` 行 3..12 有值而 `bit` 行 3..12 全 0 → 重建/ROI/相步（`A_BIT_REBUILD`）；若 `ph2` 与 `bit` 都稀疏 → 源稀疏（`A_SOURCE_SPARSE`）；若都空 → `A_PLANE2_EMPTY`。
- **B 的精确形态**：`bit1 DENSE` 而 `bit0 EMPTY/SPARSE`（或反之）+ `arg10` 评空块；注意 60p `S+A4=0` → 趟0 评 block0、趟1 评 `block1|block0`；若 block1 密而趟1 仍 fail，则下一层看 30p 与候选窗（C）。
- **C 的精确形态**：
  - ROI 越界/原点非 0/W/H 异常（`roi0/roi1` + `h0/h1`）；合法但不覆盖行 3..12/列 7..28 → warning + `roiX_covers_band=False`；
  - bit/plane2 有值但只在行 13..18（41×19 下排不参与 zone 行 4..11 候选窗）→ `C_ROW_MISMATCH`/`BITx_OUTSIDE_BAND`；对照 u195（41×13 次因：若 `H=13` 或 raw H=52..55 且有效带与候选窗不相交）；
  - 行带内密但 score fail → `C_WINDOW`（重点看 `cand_last` 是否落在 zone/ROI 内、GATE 码 4/5 与 SCORE hist）。
- **`S+A4` / `P+0xB0` / `recval0`**：`S+A4=(P_cur+0xB0!=0)`（WCA6=0 时）；`P_cur+0xB0`=block0 head=`recval0`；60p 预期 `recval0=0`（有效零值）→ `S+A4=0`→desc0；若 `recval1≠0` 而 `recval0=0` 且 block1 密 → B 的典型（先别改 `S+A4`，先看 30p 与趟1）。
- **30p 正对照**：预期 `arg10=1`（评 block1）、`S+A4=1`、`P_cur+0xB0` 非 0、`bit1/ph2_1` 较密且 band OK；与 60p 并排对照（A/B/C 哪个在 30p 不出现）。
- **`--anchors`**：仅当服务模式未清零时有参考价值；若 anchors 全 0 而洞内有值 → 正常（以洞为准）。若两者都有，可对 `bit rows`/`ph2`/`ROI` 交叉核对。

### 4.3 对账与 warnings 处理

| warning | 含义 / 处理 |
|---|---|
| `nscans=0` / `SCAN_NONE` | 首拍 `x0=0` 或未命中节拍；重跑或查 `blk_n`；此时不能判 A/B/C |
| `nscans != expected` | `expected=min(256,(blk_n-1)//8+1)`；可能 `x0==0` 跳过或 RMW 丢计数；量级判读，必要时重装/重录 |
| plane2 行合计≠相合计 | 扫描累加丢更新（非原子 RMW）；差 1–3 可忽略，差大重录；不影响行/相趋势 |
| `BITx_OUTSIDE_BAND` | bit 有值但不在行 3..12 → C 行错位/ROI 宽高；结合 ROI/zone |
| `ROI 未覆盖候选带` | ROI 合法但不覆盖行 3..12/列 7..28 → C 候选窗/ROI 错位 |
| `code5 > fb0+pass` | NULL 可来自非 fallback early 路径（pd2 已见）；不是扫描错误 |
| `P_B0_NE_SA4` | WCA6 或 re-arm 时序；以 `S+A4` 选块为准；必要时 `--anchors` 看 WCA6 |

### 4.4 60p/30p 对照与回填

- 回填字段：`verdict.conclusion/codes`、`[BAR]`、`[SCAN]`（bit0/1 total/band/rows；ph2_0/1 total/band/rows/phases；nscans）、`[BLK]`（flag/recval/ROI/head/P_cur）、`[SCORE]`（hist/pass/fail/arg10/cand/fb）、`[Y1]`、`[GATE]`、warnings。
- 判定顺序建议：①有效性（PROBE_BLIND/NO_HOOKS_HIT/SCAN_NONE/SCAN_CAP）→ ②ROI（C_ROI）→ ③A 源空/稀疏 vs bit 重建 → ④B 块选择（对照 arg10/S+A4/recval/30p）→ ⑤C 行带/窗（结合 cand/zone/GATE/SCORE）→ ⑥行为/产数单变量。
- **不投清单（沿用 u194/u199）**：未读清 A/B/C 前不改 `W5C80..8C`/`0x380CE4`/`0x3810D4`/`0x381904`；不盲改 `S+A4`/`recval`/`head`/desc 选块（仅诊断单变量）；不重投 SDM10/44B/41×13/state 强置；不写 NAND/loader1。

## 5. 风险 / 安全（为什么安全）

1. **无 NAND 写、无持久化**：只读 DRAM；只写洞 PA `0x4_1A017800`；stage 只写 SRAM 缓冲+MB、由 EL3 写桩写 DRAM；回滚=拔电池冷启动。
2. **cave 互斥**：与 v95pd3/v95pd2/v95drop/v95exit/v95conv/v95postgate/v95mini*/v94*/v95geom* 同址 `0x2900`；任一旧包 live 一律拒绝；本包不内嵌 restore；**必须拔电池冷启动**。
3. **无 MMIO、无裸指针**：扫描只读槽内固定字段（bit/plane2）；间接读仅 BLK `x0`（PD_CTX 槽）/`x1`（P_cur）、Y1 `x22`（P_cur），均 `cbz`；其余静态页（state）或 stock 同源对象。
4. **不调用函数**：body 无 `bl/blr/br/ret`；只有 Y1/SCORE/BLK/GATE 的 stock 重放退出。
5. **不破坏现场**：退出重放 stock 后 `B next`；只用 x9–x17/x16；不写 SP（除 BLK 重放 stock 压栈）；flags-dead 4/4；site clobber live 0；洞足迹逐行 `dc civac`+`dsb ish`。
6. **cave 872/872 B（余 0 B）**：后续加字段/加站需先腾字节；L96 `0x2C68` 不碰。
7. **扫描循环已验证**：capstone 审计（索引 store/洞足迹/寄存器/标志/分支边界）+ Unicorn 执行真实 cave 码（节拍/累加/打包/cap/守卫/行相自洽）。
8. **计数非原子/RMW**：`ldr/add/str` 可能少量丢更新；判读用比例/量级；read 对账 warning。
9. **安装触发计数**：批 A/B 安装各需一次 ARM→快门；可能带入 0–2 次 BLK/扫描样本；`nscans`/`blk_n` 可识别。
10. **异常处置**：黑屏/掉线/震动/USB 超时/STATUS≠0 → 立即拔电池，勿继续；禁 PLAY+半快门；本机无软件救援（见 AGENTS.md 红线）。
11. **30p 组**：不装 SDM18/NOP-1/NOP-2；`30P_CONTROL_OK` 仅证探针/字段有效；每组各自冷启动。
12. **anchors 风险**：`--anchors` 仅服务模式 `0x48` 只读；默认不读；若相机已重初始化 PD_CTX/P_cur，anchors 可能为 0/与洞内不一致 → 以洞内运行期值为准，不改写任何内存。

## 6. 边界（诚实声明）

- **扫描口径**：bit 只统计非零字节（非 popcount）；plane2 为 45 列/相（含每相 4 个未用槽）的行/相边际，**无 row×col 交叉与窗内复算**；cave 不直接给 `(15,7)` 5×3 窗 popcount（可用 `--anchors` 若服务模式存活，或下一包）。
- **扫描窗口**：每 8 次 BLK 扫 1 次、cap 256 → 覆盖首 ~2048 次 BLK（≈21.8 s @94/s）；更早/更晚样本不覆盖；`SCAN_CAP` 可见。
- **扫描时点**：仅 `0x37DC50` 冷快照入口（冷完成）；热完成不重建/不触发；安装触发可能带入少量样本。
- **D 线**：STGATE/STCALL/ST8W/ZRST/NULL 未挂（pd3 已有）；`0x387DD0` 门分桶与 state 归因请结合 pd3。
- **`WCA6`/D/zone**：未在洞内；`--anchors` 可读（若存活）；判 `S+A4` 门来源时注意。
- **阈值**：`EMPTY/SPARSE/DENSE` 与 `BAND_EMPTY/LOW/OK` 是工程判读阈值（10%/5%/0.5），非固件语义；最终以 `[SCAN]` 精确数字 + 行/相分布判读。
- 本包是**读数工具**；不预设根因。`sample_*` 是**合成场景**，仅验证判读树；`read --self-test` 24 项 + `stage_sim` 覆盖 60p A/B、30p、无效/门/锚点冒烟。

## 7. 交付与回填

- 探针包：`work/s9port/probe/v95pd4/`（build/stage/read/unicorn/stage_sim/cave/payload/disasm/samples/README/NOTES/SELFTEST）。
- 本计划：`work/round11/pd4_probe_plan.md`。
- 上机读数建议落盘：`work/round11/pd4_read_60p_rec.json`、`pd4_read_30p.json`。
- 回填：把两组 `verdict.conclusion/codes`、`[SCAN]`（bit0/1、ph2_0/1、nscans）、`[BAR]`、`[BLK]/[SCORE]/[Y1]/[GATE]` 与 warnings 写入 round11 报告；按 §4.2 分支决定下一包/行为变量。
- 不改 v95pd3/v95pd2/v95drop/... 之外的包；不写 NAND；不连相机（本轮离线）。

*本文件只写 `work/round11/pd4_probe_plan.md`；探针包只写 `work/s9port/probe/v95pd4/`；未改其它已有文件/目录；未连相机、未跑 stage/apply、未写 NAND。*
