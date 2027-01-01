# round11 · v9.5-pd3 上机计划：一枪定 A/B/C/D（SCORE 细站 + BLK 块表/P_cur + S78×state + 门/状态站；60p 组 + 30p 组）

> 2026-12-16｜**纯离线准备**：只读 `work/compress_pr_app.bin`（V2.7）、`work/round11/*.md|json`、`v95pd2` 包；
> **未连相机、未安装、未运行 `--apply`、未写 NAND**。
> 探针包：`work/s9port/probe/v95pd3/`（`README_v95pd3.md` / `NOTES.md` / `SELFTEST_v95pd3.txt`）；本文件只写上机计划与判读速查。
> 依据：u194 `score_zero_root.md`、u195 `grid_4119_4113.md`、u196 `state0_misc.md`、u197 `chain_master_20261216.md`、`pd2_read_60p_rec.json`（13:37）、`pd2_probe_plan.md`、`v95pd2/*`。

## 0. 一句话目标与 4 个待定项

以同一探针包在 60p（广域+动目标+录 10 s）与 30p 正对照各一次冷启动、两次 ARM→快门内完成，直接读：

- **A/B（块选择/位表）**：block0 vs block1 的 **flag/recval/头/ROI/W/H**（BLK 站，逐冷快照）+
  `read --anchors` 的 **位表 `u8[779]` 非零/逐行/bit popcount + 4-phase 行×相非零 + 5×3 窗 score/s53/s16**；
  `S+A4=0→desc0→block0`、30p `S+A4=1→desc1→block1`；判 "位表空/稀疏/ROI 错位/块选错/4-phase 布局"。
- **C（目标链）**：`P_cur` mode(`+0x58`)/P60(`+0x60`)/锚点 `7C/80/84`/`P_A8`（BLK）+ **修正的 `P+0xB0/+0xAC`**（Y1）；
  `S+A8/AC → S+74=3485` 是否越下界；`S+B0/S+D0/S+A4/S0/S12/S14`；行码/`s16` 由 P_cur anchors、`T[row]` 边界见 §6。
- **D（门/状态）**：`0x380FB0` 返回码 0/1/4/5/3/2 直方图（GATE）；`0x387DD0` 六门分桶（STGATE）；
  `0x387F04` 调用数（= y1_n − gates）与成功/末态（STCALL）；`0x3848A4` 写 state=8 旧态直方图（ST8W）；
  `0x384474` zone reset 计数/旧态（ZRST）。解释 `state0=96.5%` 与 `state6=10/state8=8` 但 pd2 `R110=0/S8=0`。
- **SCORE 细站**：score/thr 比较 + 直方图（0..4,5+）+ pass/fail + 候选格 word + `arg10` + `fallback(x27==0)` 计数；
  保留 `found/NULL` 代理（GATE code5 + fallback；pd2 NULL=2064/4073）。

## 1. 探针速览（站点/字节/哈希）

- **8 站两批**：
  - 批 A（cave+3 站；4 desc，NEW=884 B，DESC=64 B）：**Y1 `0x389AF0`** / **SCORE `0x380CE0`** / **BLK `0x37DC50`**。
  - 批 B（5 站；5 desc，NEW=20 B，DESC=80 B）：**GATE `0x382148`** / **STGATE `0x387DD0`** / **STCALL `0x387F08`** / **ST8W `0x3848A4`** / **ZRST `0x384474`**。
- **cave**：`0x2900..0x2C68`（limit 872 B）；**868 B code + 4 B pad = 872 B payload**（文件尾正好 `0x2C68`，不碰 L96）。
- **洞**：`0x17800..0x17A00`（8×64 B；96 字段）。
- **哈希（`build_v95pd3.json`）**：
  - `probe_hash` = `e078c0e46b457f1477e63c5924b909ae9010961dd9eb187d888ed47bab686f4b`
  - cave code = `8201507b2f068de484e07df83106956fc71c1d09768a6752c91608db4c8de8e4`（868 B）
  - cave payload = `b49ba79acf8efba333eeff1888bacd6f09c35a4343f71737b9e00a83e77c9e9b`（872 B）
  - 批 A NEW / DESC / EXP = `0918e17c…934d`（884 B）/ `f01b5eef…c652`（64 B）/ `5e53ea38…4fe2`（884 B）
  - 批 B NEW / DESC / EXP = `485ed30f…d76c`（20 B）/ `6f7930d2…8cdb5`（80 B）/ `380375cc…1fe8`（20 B）
- **离线验收**：build 审计 OK + Unicorn **22** + read self-test **17** + stage offline **29** + stage_sim **22** = **90 PASS / 0 FAIL**（`SELFTEST_v95pd3.txt`）。
- **站点字节/hook 字**：见 `v95pd3/README_v95pd3.md §二` 与 `build_v95pd3.json hooks`（8 站点逐指令 + 固定字面量断言）。
- **STGATE 说明**：退出重放 `BL 0x3841B0`（`CAFB0002`）；六门为独占首个命中（执行顺序一致）。

## 2. 离线核实（先读，决定判读）

1. **Y1 `0x389AF0`（`x28=S, x22=P_cur`）**：
   - `S+78=out+0x80`（`0x388470`）；Y1 在 `0x388310` 与 `0x387D80` 之后，`S+78` 为本拍最终码（0/1 main；2..5 other；6 无结果）。
   - `S+A4` 写点 `0x38945C`（route-A 开头）；`WCA6=0` 时 = `P_cur+0xB0!=0`，并作 `0x1_1DF36CF8` desc 索引；`desc[+0xC]`→`arg10`。
   - `P_cur+0xAC`=src8（期望 6）→ `P+0xAC`；`P_cur+0xB0`=block0+0=head（期望 0 in 13:37）；**不再读 `R+0xB0`**。
   - `S+0x10..17`：`S+0x12`=`S70` 低 u16、`S+0x14`=高 u16；`S70=(col15,row7,idx302)` in 13:37。
2. **SCORE `0x380CE0`**：`w0=score`、`w13=thr`；`x27`/`x26`；`[sp+0x120]` 候选 word；`[sp+0x28d8]=arg10`；`arg11==arg10` 静态（`0x381D90` 两参数同取 desc[+0xC]；`0x382C38` 固定 1）。
   - `pass/fail` 对应 `cmp; b.ls`；`hist[0..4,5+]`；`fb_zero/nz` 对应 `x27==0`。
3. **BLK `0x37DC50`**：`x0=PD_CTX 槽`（`slot_low` 反推 idx）；`x1=P_cur`；flags/recvals/heads/ROI/H；P_cur mode/P60/锚点/P_A8。
   - `flag!=0`→重建；`head=recval`；`ROI` 合法 `col0+W<=41 ∧ row0+H<=19`；`W/H=41×19`（13:37）vs 41×13（S9）。
4. **GATE `0x382148`**：`0x382144 bl 0x380FB0` 返回后读 `out[0]`；码 0=2×area、1=0.533×area、4=0.533 失败、5=NULL/9×5 未过、3=9×5 通过、2/其它；每拍 2 face×2 zone≈4 次；不含 `0x382C38`。
5. **STGATE `0x387DD0`**：六门汇入；`B8∈{5,6}` / `S6D≠0` / `W03.bit1` / `WCA6≠0` / `state∉1..6∧mode∈{4,5,6}` / `state∉1..6∧B8∈{1,4}∧S78==2`；`0x387DD0` 只可能由六门之一到达；`gate_total=Σb1..b6`。
6. **STCALL `0x387F08`**：`0x387F04` 返回后 `out[0]`；成功次数 + 末态 state；调用数 = `y1_n - gate_total`（全镜像 B/BL 扫描：`0x387D80` 仅由 `0x389AD8` 调用、`0x3843B0` 仅由 `0x387F04` 调用；偏离 read warning）。
7. **ST8W `0x3848A4` / ZRST `0x384474`**：写 state=8 旧态直方图（6=R110 路；4/2=sentinel）；zone reset 计数/旧态（旧态 6/8→被清样本，解释 pd2 R110/S8=0）。
8. **anchors（`--anchors`）**：PD_CTX 7 槽头 + 选中槽 flag/recval/ROI/W/H + 位表 `u8[779]` 非零/逐行/bit + 4-phase 行×相（默认 3..12）+ 5×3 窗（zone 中心）score/s53/s16；P_cur mode/P60/锚点/行码/位表全表；S/D/W/AFmode。若服务模式经电源周期复位 PD_CTX/P_cur，以洞内值为准。

## 3. 上机分组与命令

> **60p 组前置补丁序列（按 lead 指令；无 A1）**：
> 拔电池冷启动 → G1 装 EL3 写桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 @0x37DCE8 → NOP-2 @0x38969C → 本包批 A → 批 B。
> **30p 组**：拔电池冷启动 → G1 → 361 A/B → T0 → A0（**不装** SDM18/NOP-1/NOP-2）→ 本包批 A → 批 B。
> 每组各自冷启动；同一 boot 内完成：G1 → 前置 → 批 A（ARM→快门）→ 批 B（ARM→快门）→ 录制；拔电池会清 DRAM cave/hooks/洞/写桩。
> **不要**在正常录制时加 `--allow-stale`；A+B+T0 常 `t0_63=0xFFFF`，需 `--allow-baseline-mismatch`。
> 本包与 v95pd2/v95drop/v95exit/v95conv/v95postgate/v95mini*/v94*/v95geom 同 cave 0x2900 互斥；**Y1 0x389AF0 与 v95pd2/v95drop 同址、SCORE 0x380CE0 与 v95pd2 同址、BLK 0x37DC50 与 v95pd2/mini4/mini5/v94a 同址**；旧包 live 由 stage 门禁拒绝（需冷启动）。

### 3.1 公共准备（每组各自冷启动）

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
cd <workdir>/work/s9port/probe/v95pd3
PY=../../../../.venv-mac/bin/python
$PY stage_v95pd3.py --plan-only
# 批 A（cave+Y1/SCORE/BLK；4 desc；NEW=884 B；cave=872 B payload）
$PY stage_v95pd3.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；cave=pkg；A 3 站点=pkg；B 5 站点=stock；新洞预读全 0。
# 批 B（5 站；5 desc；NEW=20 B；依赖批 A cave/站点已装）
$PY stage_v95pd3.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=5；A/B 站点均 pkg；cave=pkg。
# 回读核对：cave PA 0x4_1CA38900 起 872 B = cave_v95pd3_merged.bin；8 站点 hook 字见 README §二。
# 前置回读：NOP-1 0x4_1CDB3CE8=1f2003d5；NOP-2 0x4_1CDBF69C=1f2003d5；SDM18 0x4_1EAF99EE=1。
```

### 3.3 60p 组

1. 批 A/B 均 DONE 后：**电源周期（不拔电池）** → 普通模式 FULL 16:9 59.94p。
2. **不预览**；AF-C 不半按、目标动、F1.8；**录 10 s** → 停止（与 v95drop 60p 同口径）。
3. **电源周期（不拔电池）** → PLAY+AF-ON 服务模式 → 读：
```bash
$PY read_v95pd3.py --apply --mode 60p_rec --anchors \
  --out <workdir>/work/round11/pd3_read_60p_rec.json
# 若 anchors 太慢：--skip-phase（跳过 4-phase）或 --phase-rows 4:11；洞内字段始终有效且为录制期权威。
# 若已知服务模式 PD_CTX/P_cur 复位，可只读洞（不加 --anchors）先判 A/B 门/状态/C；位表内容需同 boot 紧接录制后读。
```

### 3.4 30p 组（正对照；单独冷启动）

1. 拔电池冷启动 → 重做 3.1（仅 361 A/B→T0→A0，**不装** SDM18/NOP-1/NOP-2）→ 3.2（批 A/B）。
2. 电源周期（不拔电池）→ 普通模式 FULL 16:9 29.97p：预览 AF-C 10 s + 录 10 s → 停止（与 v95drop 30p 同口径）。
3. 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读：
```bash
$PY read_v95pd3.py --apply --mode 30p --anchors \
  --out <workdir>/work/round11/pd3_read_30p.json
```

### 3.5 录后/异常检查

- 两组读数落盘后先看 `verdict.conclusion/codes/reasons` 与 `[BAR]`；`CAVE_UNREAD` 提示未读 cave。
- 回读：cave `0x4_1CA38900` 起 872 B = `cave_v95pd3_merged.bin`；8 站点 hook 字；NOP/SDM18 回读值。
- 对账：`sum(s78_hist)` / `sum(cross)` ≈ `y1_n`；`gate_total + sm_calls ≈ y1_n`；`s78 main/other` 与 `state_hist`；`code_tot` 与 Y1 的 ~4×（GATE 不含 0x382C38）；`P_AC≈6`；`P_B0` vs `S+A4`；`head=recval`（flag!=0）。
- 异常（黑屏/掉线/震动/USB 超时/写桩 STATUS≠0）**立即拔电池**，勿继续；回滚=拔电池/完全断电冷启动。

## 4. 判读速查（先看 `verdict.conclusion/codes/reasons/next` 与 `[BAR]`）

### 4.1 先核对探针有效性

- `PROBE_BLIND`：cave 读回 != 本包（未装/旧包/被覆盖）→ 勿判读，先确认 stage A/B 均 DONE 与冷启动。
- `NO_HOOKS_HIT`：洞全 0（8 站均未命中）→ 核对补丁序列/触发/模式；`NO_HOOKS_HIT` 不应在已录制组出现。
- warnings：S78/cross 合计≠y1_n（RMW/安装前样本）；`gate+sm`≠y1_n（0x387D80 其它 caller 或丢计数）；`P_AC≠6`；`P_B0 vs S+A4` 不一致（WCA6/re-arm 时序）；`code5 > fb0+pass`（NULL 非 fallback 来源）。
- 边界：`GATE` 不含 `0x382C38` block1 caller；`sm_calls=y1_n-gate_total` 为推导；`ST8W` 旧态直方图可能含批安装前样本；`ST8W` 旧态 >8 跳过；`ZRST` 旧态仅 last。

### 4.2 A/B 判读树（位表/块选择/ROI）

先看 `BLK`（`flag0/1`,`recval0/1`,`head0/1`,`ROI0/1`,`W/H`）、`SCORE.arg10`、`--anchors`（`slot.bit0/bit1` 的 `nz/rows/bits`、`ph4`、`wins`、`P_cur.bit0/1`）。`arg10=0`→评分 block0；`arg10=1`→block1（主 caller `0x381D90` 取 desc[+0xC]；`0x382C38` 固定 1）。`S+A4=0`（60p 13:37）→desc0→block0；30p `S+A4=1`→desc1→block1。

| 观测（anchors + BLK/SCORE） | 判读 | 下一步 |
|---|---|---|
| `bit0.nz≈0` 且 `ph4.b0.nz≈0`（4-phase 源 ROI 内也空） | **4-phase 源空/未供到 block0**（产数/块选/相位打包） | 查 payload `+0x358C` 生产者/块选择；不要先调 score 阈值 |
| `bit0.nz≈0` 但 `ph4.b0.nz>0`（源有值） | **0x379AE0 重建/索引/ROI 错位**（映射或 ROI 不覆盖） | 查 `roi0`/`col0,row0,W,H`、180/45/+2 布局、`0x37A3FC` ROI 调整 |
| `bit0` 稀疏（少数行/区）且 `ph4.b0` 也稀疏 | **源稀疏**（h1v3 稀疏帧/行；4.6–6 Hz） | 查产数/行供给/8-wide 相位；看 `ph4` 行×相分布 |
| `bit0` 密集但 `wins` 窗 score=0 | **候选窗/zone 错位**（cand/zone 与位表行坐标不一致） | 看 `cand_last`、D zone、`S0/S12/14` 起点、`(0x37EE50)` ROI 夹取 |
| block0 空/稀而 block1 密（`bit1.nz` 高、`head1!=0`、`flag1=1`） | **块选择/不对称**（60p `S+A4=0`→block0；30p/0x382C38→block1） | 对照 30p anchors；评估 60p 走 block1 的诊断单变量（只诊断/不改产品） |
| `ROI` 越界（`col0+W>41∨row0+H>19`）或 origin 非 0 | **ROI 原点/宽高错位**（41×19 vs 41×13/偏移） | 查 payload raw W/H/O、`0x37A3FC` 调整、`0x37B790/BBE0` 映射 |
| `bit0` 密、窗 `score` 正常但 `GATE.code5` 仍高 / `fb_zero` 高 | 不是位表空；看候选过滤/门/二次窗 | 看 `wins.s53`（0.533/2×area）、`s16_abs_lt50`、`0x381904` 9×5 条件、`D[zone].b2/b3==0` |

- **块选择**：`arg10` last + `ARG_BLOCK0/1`；`S+A4` last；`P_B0` vs `sa4_expected`（WCA6=0 时应一致；WCA6 读 anchors）。
- **41×13 次因**：若 `roi.X.h=13` 或 raw `H` 52..55，且 bit 有效带与候选窗（行 3..12）不相交才升级；当前 13:37 `W/H=41×19` ⇒ 行 13..18 不参与候选窗（u195）。
- **`head0=0/recval0=0`**：有效零值（flag0=1 重建已跑）；使 `S+A4=0`→block0、`|s16|` 阈值 50；不是“无效/失败”。

### 4.3 C 判读树（`S74=3485` 越界 + P_cur + A–E）

先看 Y1：`sa8/sac/s74`、`s74_state`（`IN/LOW/HIGH/sentinel`）、`sb0/sd0`、`sa4/s0/s12/s14`、`p_b0/p_ac`；BLK：`p_mode/p60/anch7c/anch80/anch84/p_a8`；anchors：`P_cur` 同字段 + 行码 + 位表。

| 观测 | 判读 | 下一步 |
|---|---|---|
| `s74 < sa8`（如 3485 < 9822）→ `S74_LOW` | **低于下界**（域外下侧）；状态机中点/端点会钳到 A8 | 看 `sb0/sd0`、`S+D9/DA`（未采）；结合 mode/P60/锚点判 A–E |
| `s74 > sac` → `S74_HIGH` | 高于上界（类似 u152 47728>AC=42081） | 看 `base` 外域早退 / mode1 / T 外推 |
| `sa8<=s74<=sac` → `S74_IN_RANGE` | 域内；若仍“不合焦”查 `S+B0/D0`、`S+10` hold、驱动链（u197） | 单变量 A/B（D58/AF 区/30p） |
| `p_mode∉{1,2}` 或 `P60=0` → `P60_ZERO` / 非 `P_MODE_12` | **B 型**（`0x37DF60` 早退返回 base，不做 mode1/mode2 校正） | 查 `P+0x58` 写者 `0x78E7F0`、`P+0x60` 初始化/来源 |
| `p_mode=1` 且 P60≠0 | mode1：`T[row]+trunc(P_A8·s16/100000/P60)`；用 anchors 行码/s16、P_A8、P60 复算 | 若复算<A8 或外域→D 型（s16/P_A8/P60）；若域内但 S74 不符→A/C |
| `anchors`/行码 域外外推（`T[row]` 由行码在 7C/80/84 间映射；域外线性外推不钳） | **C 型**（T/锚点/行码外推） | 查 `rowcode` 生成 `0x37C090`（`E=P+0x78+1`、fps/`-50`）、锚点更新 `0x37D5C0/0x37D60C/0x37D798/0x37D910` |
| `p_mode=2` | **E 型**（mode2 `0x78E830` 行偏移+定点+`0x78ED00`） | 查 `P+0x8A/T[row]`、mode2_cache `R+0x9668+4row` |
| `base` 外域早退但 `P60/mode` 正常 | **A 型**（base 由 commit 预计算 `T[row]+((K·s16+0x8000)>>16)`；外域直接返回 base，不再用 mode1） | 用 anchors s16/T/行码复算 base/mode1；K=`R+0x61B8`（T 不可读时需下一包） |
| `P_cur+0xB0=0` 但 `S+A4=1` 或反之 | WCA6/re-arm 时序（`P_B0_NE_SA4`） | 看 STGATE b4（WCA6）与 re-arm；以 S+A4 选块为准（0x38945C 写后 0x388310 读） |

- **`P_cur` 偏移**：`+0x58` mode、`+0x60` P60、`+0x7C/80/84` 锚点、`+0xA8` P_A8、`+0xAC` src8、`+0xB0` block0 head；`P_cur=0x1_0FDF8998` 固定；洞内 `p_b0/p_ac` 来自 Y1 `x22`（录制期权威）。
- **`S+74=3485` 专项**：若 `S+A8=9822`（anchors 或 Y1），3485 为域外下侧；若 `S+A8<s74` 才“域内”。Y1 `sa8/sac/s74` 同拍。
- **`S+B0/S+D0`**：末拍 main（`S78=1`）时若 `S+B0` 仍非 `S+74` 或 `D0` 未收敛，查 `0x388A04`/`0x387F18` 写者、驱动链（u197 环 8/9）；本包只读不驱动。
- **T[row]**：本包洞内未采（需 R+0x616C；服务模式 `S+0xC0=0`）；行码/s16 可在 P_cur anchors 读；若需 T，下一包在 Y1 读 `R+0x6168..0x61B8`。

### 4.4 D 判读树（门/状态/0x380FB0）

| 观测 | 判读 | 下一步 |
|---|---|---|
| `gate_total = Σgate_b1..6` 接近 `y1_n`（`GATES_HIT` 且 `ST_BYPASS`） | **旁路门主导**：每拍被某门清 state=0 并跳过状态机；`state0` 高 | 看 `gates` 哪一桶主导：b1 B8∈{5,6}、b2 S6D、b3 W03.bit1（13:37 W03=0→b3=0）、b4 WCA6、b5 mode∈{4,5,6}、b6 B8∈{1,4}∧S78==2；对照 `B8/mode/S6D/WCA6`（anchors） |
| `gate_total` 低、`sm_calls≈y1_n`、`stcall_succ/sm_calls` 低 | 状态机在跑但未成功（`out[0]=0`） | 看 `st8_hist`、`state_hist`、`ZRST`、`S74/S+B0/S+D0`；查 0→1/3→2/4→6/8 卡点 |
| `st8_hist[6]>0`（`STATE8_FROM6`） | 有 **state6→R110→8** 路径（旧态 6）；pd2 `R110=0` 说明该入口在旧轮未命中，**本轮若 from6>0 则 R110 已发生**（与 pd2 差异需解释：安装/时序/冷启动） | 对照 `stcall_state`、`R110` 旧基线与 `ZRST` |
| `st8_hist[4]>0` 或 `[2]>0`（`STATE8_FROM_OTHER`） | **state4/2→sentinel→8** 路径（`0x384678-88`），不经 R110；解释 `R110=0` 而 `state8>0` | 看 `0x384C58` 是否写 `state+4`（未采）；下一包可加 |
| `zr_n` 高、`zr_old∈{6,8}` | **zone/描述符变化复位**清掉 state6/8 样本 ⇒ 下拍不进 0x38487C/0x384840，解释 `R110/S8=0` | 看 D+0x56/zone 是否每拍变化（anchors/下一包） |
| `gate_total` 高 vs `zr_n` 低：都指向“旁路/复位”而非 main 停泊 | 结合 `s78_hist`：main 帧（S78 0/1）本来不启动状态机（`0x3844EC`）→ `state0` 是 main 停泊 | 若 `main_frac` 高（如 >80%）且 gates 低，则 state0 主要来自 main 停泊 + re-arm（未采）；不需要强置 state |
| `GATE.codes`: code0/1 高、code5 低 | 0.533/2×area 门通过 → main 占优；score popcount 失败≠码5 | 对照 SCORE fail 与 `s78_hist` main/other |
| `GATE.codes`: code5 高（`code5≈fb_zero` 或更高） | 主搜索 NULL/9×5 未过 → other 码5；查候选过滤/二次窗 | 看 `fb_zero/fb_nz`、`arg10`（block1 caller 不含在 GATE）、anchors 位表/窗 |
| `code4` 高 | found=0 且 5×3 u32 表 s53<8 → 码4 | 看 anchors `wins.s53`、`s16_abs_lt50`、`|s16|` 阈值 50 |
| `code2` 高（去重） | 候选中与已有结果重复（`0x37F420`） | 看候选分布/`S70` 重复；下一包可加候选 hist |

- **`state_hist`**：`main_state[0..8]` + `other_state[0..8]`；`state0 = main_state[0]+other_state[0]`；`state8 = main_state[8]+other_state[8]`；`state_active=Σ1..6`。
- **`out+0x80`**：零额外成本由 `s78_hist` + `cross` 给出（Y1 `S+0x78` 即 `out+0x80`）；GATE 码直方图是 per-(face,zone) 调用级，不等同于帧级 S78。
- **`0x380FB0` 0.533/2×area**：GATE 仅给返回码分布；窗口内 u32 表**具体分数**由 anchors `wins.s53`（zone 中心窗）给出（阈值 8/30，area=15）。
- **`0x3841B0` 调用总数**：`gate_total`（每门一次）+ re-arm 调用（未采，pd2=213）+ 其它；`0x38487C`/`0x38483C` 入口未挂，用 ST8W 旧态 + ZRST 旧态推断。

### 4.5 30p 组（正对照）

- `30P_CONTROL_OK`：探针有效（Y1>0 且 SCORE/BLK/GATE 有命中）。
- 预期：`arg10=1`（→block1；`ARG_BLOCK1`）、`P_cur` 有值、`P+0xB0` 非 0（`S+A4=1`，若 `WCA6=0`）、`S74` 域内、`state` 多数 0、`S78` main 为主；与 60p 逐项对照（A/B/C/D 表）。
- 30p 的 `--anchors`：`slot` 选 `idx_cur`（若 30p 用其它槽，`--slot` 指定）；对照 `bit1` 是否比 60p `bit0` 密、`flag1/head1`、`ROI1`。

## 5. 风险 / 安全（为什么安全）

1. **无 NAND 写、无持久化**：只读 DRAM；只写洞 PA `0x4_1A017800`；stage 只写 SRAM 缓冲+MB、由 EL3 写桩写 DRAM；回滚=拔电池冷启动。
2. **cave 互斥**：与 v95pd2/v95drop/v95exit/v95conv/v95postgate/v95mini*/v94*/v95geom 同址 `0x2900`；任一旧包 live 一律拒绝；必须拔电池冷启动；本包不内嵌 restore。
3. **无 MMIO、无裸指针**：不碰 AFPB/LDIV/LRSB/CE_STAT；间接读仅 Y1 `x22`（P_cur）、BLK `x0`（PD_CTX 槽）/`x1`（P_cur），均 `cbz`；其余固定静态页（洞/W/state/AFZ）或 stock 同源对象。
4. **不调用函数**：body 无 `bl/blr/br/ret`；STGATE 的 `BL 0x3841B0` 是 stock 指令退出重放；STCALL/GATE/SCORE 只采寄存器/返回点。
5. **不破坏现场**：退出重放 stock 后 `B next`；只用 x9–x17/x16；不写 SP（除 BLK 重放 stock 压栈；STGATE BL 由 stock 语义写 x30，返回 exit+4→B next，x30 在 next 由 `[sp+0x10]` 恢复）；flags-dead 8/8；site clobber live 0；洞足迹逐行 `dc civac`+`dsb ish`。
6. **cave 872/872 B（余 4 B）**：任何后续加站需先腾字节；L96 `0x2C68` 不碰。
7. **STGATE 退出为 BL 重放**：Unicorn 验证；改 cave 布局须同步 `REPLAY_BL`/`exit_check`。
8. **计数非原子/RMW**：`ldr/add/str` 可能少量丢更新；判读用比例/量级；对账容差 2%/5 计数。
9. **安装触发计数**：批 A/B 安装各需一次 ARM→快门；可能带入少量计数；每组冷启动后尽快完成 A/B；read 的 `bar`/warnings 可识别异常。
10. **E00/ARM 不再使用**：本包无重编码 cbz/B 长跳；仅 STGATE 一个重放 BL。
11. **异常处置**：黑屏/掉线/震动/USB 超时/STATUS≠0 → 立即拔电池，勿继续；禁 PLAY+半快门；本机无软件救援（见 AGENTS.md 红线）。
12. **30p 组**：不装 SDM18/NOP-1/NOP-2；`30P_CONTROL_OK` 仅证探针/字段有效，不预设通过率；每组各自冷启动。
13. **anchors 风险**：`--anchors` 仅服务模式 `0x48` 只读；读量约 2.5–3 千次（`--skip-phase` 可减）；若相机已在电源周期后重初始化 PD_CTX/P_cur，anchors 可能为 0/与洞内不一致 → 以洞内录制期值为准，不改写任何内存。

## 6. 边界（诚实声明）

- **NULL 站未挂**：`0x38106C` 直读 NULL/nz 计数不在本包（cave 余 4 B）；用 GATE `code5` + SCORE `fb_zero/fb_nz` + `fail` 代理；pd2 基线 NULL=2064/4073≈50.7%。若需精确 NULL，下一包腾字节加站。
- **位表/4-phase 未在 cave 扫描**：由 `read --anchors` 全表只读（PD_CTX 当前槽 + P_cur）；若服务模式 PD_CTX/P_cur 被重初始化，则本轮只能由 BLK/SCORE/GATE 判块选择/ROI/门，位表内容需同 boot 紧接录制后读（本包未做）。
- **`0x387F04` 调用数** = `y1_n - gate_total`（全镜像 B/BL 扫描：`0x387D80` 仅 `0x389AD8` 调用、`0x3843B0` 仅 `0x387F04` 调用；RMW 丢计数由 read warning）；未单设调用计数站。
- **state 写点**：仅挂 `0x3848A4`（→8 旧态直方图）与 `0x384474`（zone reset 计数/旧态）；`0x38487C/0x384840`、`0x3846A0`、`0x384980`、`0x384CDC`、`0x384E34`、`0x384E90`、`0x384A88`、`0x384AAC`、`0x384A0C`、`0x38485C` 未挂。
- **`0x382C38` block1 caller** 未单计（GATE 不含；SCORE 只有 arg10 last）；`arg11` 未存（静态 ==arg10）。
- **T[row]** 未采（需 `R+0x616C`；服务模式 `S+0xC0=0`）；行码/s16 可在 P_cur anchors 读；`S70/S12/S14` 在洞内。
- **`0x380FB0` 0.533 门具体分数**：GATE 只给返回码分布；`s53` 仅 anchors 的 zone 中心 5×3 窗（候选窗可能不同）；`|s16|` 阈值 50 仅窗统计。
- **30p 槽位**：anchors 默认取 `idx_cur`；若 30p 写到其它槽，用 `--slot N` 或读 `pdctx_slots` 7 槽头。
- 本包是**读数工具**；不预设根因。`sample_*` 是**合成场景**，仅验证判读树；`read --self-test` 17/17 项 + `stage_sim` 覆盖 60p/30p/无效/门/状态/锚点冒烟。

## 7. 交付与回填

- 探针包：`work/s9port/probe/v95pd3/`（build/stage/read/unicorn/stage_sim/cave/payload/disasm/samples/README/NOTES/SELFTEST）。
- 本计划：`work/round11/pd3_probe_plan.md`。
- 上机读数建议落盘：`work/round11/pd3_read_60p_rec.json`、`pd3_read_30p.json`（anchors 在 JSON `analysis.anchors`）。
- 回填：把两组 `verdict.conclusion/codes`、`[BAR]`、`[Y1]/[SCORE]/[BLK]/[P_cur]/[GATE]`、anchors（bit0/1 nz/rows/bits、ph4、wins、P_cur）与 warnings 写入 round11 报告；按 §4.2–4.4 分支决定下一包/行为变量。
- 不改 v95pd2/v95drop/... 之外的包；不写 NAND；不连相机（本轮离线）。

*本文件只写 `work/round11/pd3_probe_plan.md`；探针包只写 `work/s9port/probe/v95pd3/`；未改其它已有文件/目录；未连相机、未跑 stage/apply、未写 NAND。*
