# round11 · v9.5-drv 上机计划与判读速查 —— CALL 数 / Y1=39 归因 / D0 多拍 / ctx+57C vs S+38 / cmd 码

> 2026-12-16｜离线设计（**未连相机、未运行 --apply、未写 NAND**）。包：`work/s9port/probe/v95drv/`（v9.5-drv，7 站点两批 A/B，cave 872/872 B）。
> 读完 `v95drv/README_v95drv.md` → `v95drv/NOTES.md` → 本文件。
> 依据：u212 `drive_predict.md` 的"下一步一枪"；u205；u159；u196；u191；`v95pd4`。
> 地址口径：file = app 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、`ctx=0x1_15C0C1E0`。

## 0. 这一枪回答什么

| # | 问题 | 本包对应读数 |
|---|---|---|
| Q1 | `0x389BDC bl 0x3830A0` **到底调用了没有？** | `call_n`（CALL 0x389BE0 返回点计数）vs `y1_n` / `e390_n` |
| Q1b | 若调用了，**这次输出**是 19215/285/17100/19215/17100/+1/9 吗？ | `a38/a3c/a50/a54/a30/a34/a24/a28/a40`、`ctx+57C/C/0/560` |
| Q2 | `S+D0` 在动吗？每拍 ≈285？ | `d0r_0..15`（环 16 拍）、`d0chg`（全轮变化次数）、`a3c` |
| Q3 | `Y1=39` 为什么低？ | `e390_n`（入口计数）、`w20_n`、`w20h_*`/`w21h_*`、`s98h_*`、`s6dh_*`、`state_*`、`e390_lr` |
| Q4 | `ctx+560` 的 cmd 码里有没有 **cmd1/8 旁路**？ | `cmdh_0..11`、`cmd_n`、`cmd57c/cmdc/cmd0` |
| Q5 | 最小 Y1/SCORE/GATE 对账 | `y1_n`、`s78h`、`score_pass/fail`、`sh_*`、`gcode_*` |
| Q6 | 期望的输入量（W34/W24/S+BC/P+6A/S+C8/S+24） | **未采**（本包空间不够）；见 §5 敏感性 |

**与 u212 的期望值（条件期望，以 conv 先验 W34=80/W24=20/S+BC=52/P+6A=58/S+C8=60/S+24=2）**：
`S+38=19215`（不是 19808）、`S+3C=285`、`S+50=17100`、`S+54=285`、`S+30=570`、`S+34=511`、`S+40(g)=12`、`S+24=2`、`S+28=1`、`ctx+57C=19215`、`ctx+C=17100`、`ctx+0=+1`、`ctx+560=9`、`S+48=+1`、`S+49=0`、`S+58=0`、`S+DB=0`、`S+D9/DA=0/0`（若未触限位）→ 期望 `CALL∈[0,30]`、步长 285/拍 → ~62 拍才进 ±5。

## 1. 上机命令

> **⚠ 互斥**：`v95drv` 与 **`v95pb`、`v95g2`、`v95pd4`、`v95pd3`、`v95pd2`、`v95geom*`、`v95mini*`、`v94*`** 等**同 cave 0x2900 + 同洞 0x17800..0x17A00** 互斥；stage 自动拒绝旧包 live（PREVS 28 个）。
> **必须拔电池冷启动**（同 boot 不能先跑过别的同 cave 包）。也绝不能与 `v95pd4` 的 4 站同址混装（Y1/SCORE/GATE 与 pd4 同址）。
> 所有 `--apply`：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同一 boot 内完成。

### 60p 组（既有 6 项 + 本包）

**顺序**：拔电池冷启动 → G1 装 EL3 写桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 @0x37DCE8 → NOP-2 @0x38969C → **本包批 A → 批 B**。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B（两项）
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

# 8) 本包批 A（cave + Y1/E390/W20/CALL；5 desc；NEW=888 B）
cd work/s9port/probe/v95drv
PY=../../../../.venv-mac/bin/python
$PY stage_v95drv.py --plan-only
$PY stage_v95drv.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=5；cave=pkg；Y1/E390/W20/CALL=pkg；CMD/SCORE/GATE=stock；新洞预读全 0
# 9) 本包批 B（CMD+SCORE+GATE；3 desc；NEW=12 B）
$PY stage_v95drv.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=3；A 4 站 + CMD/SCORE/GATE 均 pkg；cave=pkg

# 10) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：不预览；AF-C 不半按、目标动、F1.8；录 10 s → 停止
# 11) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读（只读洞 512 B + cave 872 B，约 350 次 0x48）
$PY read_v95drv.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/drv_read_60p_rec.json
```

### 30p 组（361 A/B → T0 → A0 + 本包；不装 SDM18/NOP-1/NOP-2）

**顺序**：拔电池冷启动 → G1 → 361 A/B → T0 → A0 → **本包批 A → 批 B** → 电源周期 → 29.97p 预览 10 s + 录 10 s → 停止 → 电源周期 → 服务模式 → read。

```bash
# 从 0) 开始，同 60p 的 1)~4)，不执行 5)~7)；然后：
cd work/s9port/probe/v95drv
PY=../../../../.venv-mac/bin/python
$PY stage_v95drv.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95drv.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
# 普通模式 FULL 16:9 29.97p：预览 AF-C 10 s + 录 10 s → 停止 → 电源周期 → 服务模式
$PY read_v95drv.py --apply --mode 30p \
  --out <workdir>/work/round11/drv_read_30p.json
```

**注意**：A+B+T0 常 `t0_63=0xFFFF` ⇒ 需要 `--allow-baseline-mismatch`；正常录制**不要** `--allow-stale`。
**读回校验**：cave PA `0x4_1CA38900` 起 872 B = `cave_v95drv_merged.bin`；7 站点 hook 字：Y1 `0x17f1e384`、E390 `0x17f1e577`、W20 `0x17f1e45c`、CALL `0x17f1e3a7`、CMD `0x17f27a06`、SCORE `0x17f207be`、GATE `0x17f202ba`。
**回滚**：拔电池/完全断电冷启动即清 DRAM cave/hooks/洞；不写 NAND、不持久化。

## 2. 读完后先看什么（30 秒版）

`read_v95drv.py` 的 `verdict.conclusion` + `codes` + `[BAR]`/`[CALL]`/`[D0]`/`[W20]`/`[CMD]`：

1. `conclusion` 是 `PROBE_BLIND` → 未装/装错/被覆盖，勿判读。
2. `NO_HOOKS_HIT` → 没触发（录制/安装）。
3. **`CALL_n`**：`call_n` vs `y1_n` vs `e390_n`。
4. **`d0chg`** 与 `d0_samples`。
5. **`a38` vs `c57c`**（19215 vs 19808）。
6. `s98h` / `s6dh` / `w20h` / `w21h` / `state_hist`。
7. `cmdh`（cmd 码直方图）。

## 3. 判读速查（重点）

### 3.1 `CALL_n`（第一判）

| 观察 | 判读 | 下一步 |
|---|---|---|
| `call_n == 0` | **H1：0x3830A0 没被调用**（Y1=39 内 main 全被门挡） | 看 E390→W20→w20/w21→S98/S6D：`w20h_0` 占优 → w20 门（T[98] 0/1/2/5/6/7/8）；`w21h_0` 占优 → w21 门；`s98h[6]` 占优 → S98=6 粘滞（gate ret 或 elapsed）；`s6dh[1:]` 占优 → gate ret≠0 |
| `0 < call_n < y1_n` | main 拍有一部分过了 CALL 门（w21/S98/S6D 门/route-B） | 看 `w21h`（w21!=0 数应与 call_n 接近）；`s98h[6]`；`w20_n - w20_nz` 上限=route-B |
| `call_n == y1_n` | main 全调用（若 `w20_nz==y1_n`） | 看输出指纹（3.2） |
| `call_n > y1_n` | route-B 也调了（w20==0 但 S+0!=0 且 w21!=0） | 看 `e390_n`、`w20_n`、`s78h`、`state` |
| `e390_n >> y1_n` 且 `w20h_0` 占优 | **Y1 饿死**：入口在跑但 w20 门挡掉（`DRV_Y1_STARVED`） | 看 `s98h`/`s6dh`；若 `w20` 正常但 `y1_n` 低 → route-A 分支问题 |
| `e390_n ≈ y1_n` | 入口本身少（caller 少/录制短） | 看 `e390_lr`（0x1CD72448=0x33C444 main pump / 0x1CDAF7E0=0x3797DC / 0x1CDC3D8C=0x38DD88）；看录制窗口长度 |

### 3.2 输出指纹：`ctx+57C` vs `S+38`

| 观察 | 判读 |
|---|---|
| `a38==19215 ∧ a3c==285 ∧ a50==17100 ∧ c57c==19215` | **H2：调用了且在走**（正常公式；`ctx+57C=S+38`）；看 D0 环 delta≈a3c |
| `a38==19215` 且 **`c57c==19808`** | **H4：ctx+57C 被 cmd1/8 用 `S+4` 覆盖**（`S+4=19808`）；看 `cmdh[1]`/`cmdh[8]` 与 `cmd57c` |
| `c57c` 是旧值/0 或 ≠a38 | 未提交/被清；看 `a1c`（=0 → cmd9 分支）、`c560`、`a24`（2→w23=S+38）、`a28`（1 正常；2/3 限位） |
| `a38 != 19215`（非 0） | **H3：目标/公式异常**（旧目标/假 main/锚点旧）——看 `a4`、`ab0`、`ad0`、`a40`、`a24`、`a28`、`ad8`(D9/DA/DB)、`a6d`/`a98`（是否 gate 失败/粘滞） |
| `a38==0` | 调用了但输出 0（`DRV_CALLED_OUTPUT_ZERO`）——查 a38/a3c/a50/a40 是否被清/跳过 |
| `a28∈{2,3}` 或 `ad8` 的 D9/DA/DB 非 0 | 限位/方向门（G1/G3） |
| `a24!=2` | w23 源变了（0 → w23=S+B0=19808，此时 c57c 等于 19808 不算 H4！） |

> 重要：**先看 `a24`**。`S+24==2` → `ctx+57C=S+38`；`S+24!=2`（如 0）→ `ctx+57C` 可能直接=19808，此时不能判 H4。

### 3.3 `d0` 多拍（在动 / 没动）

- `d0chg == 0` → **S+D0 全轮没动**（`D0_STILL`）：目标旧/没发出去/限位/命令覆盖。
- `d0chg > 0` → 在动（`D0_MOVING`）。看 `d0_samples`：是否单调向 `a4`/`ab0`；`delta` 是否 ≈ `a3c`（285）。
  - `d0_samples` 只有末 16 拍（环）；`d0chg` 全轮。
  - 若 `d0` 在动但 `a38` 不是 19215 → H3/目标错。
  - 若 `d0` 在动且 `a38==19215` → H2（慢；30 拍不够；~62 拍才进 ±5）。
  - 若 `d0chg`>0 但 `d0_samples` 全同 → 停在很早之前（只有最初变过）。
- `a3c` 期望 285；若 `a3c` 不同 → 看 `a40`(g)、`a30/34`、`a24`。

### 3.4 `S+98` / `S+6D` 直方图（Y1=39 归因）

- `s98h`：`s98h[3]/[4]` 是正常（T[98] 给 w21=1）。`s98h[6]` 高 → **S+98=6 粘滞退**（0x389E58）→ 不 CALL；可能来自 gate ret≠0（`s6dh[1:]`）或 elapsed 超时（`w20sa4==1 ∧ S+A4...`）。
- `s6dh`：`s6dh[0]` 占优 → gate ret=0（正常）；`s6dh[1..]` → **gate ret≠0**（0x389C5C 写 S+98=6）→ 不进 CALL。
- `w20h`：`w20h[1]+w20h[2]` = route-A 数；`w20h[0]` 占优 → w20 门挡住（看 S98）。
- `w21h`：`w21h[0]` 占优 → 到 W20 但 w21=0（T[98] 或各门）；`w21h[1]` 占优 → w21 通过。
- `state_hist`：`state_0` 占优（`STATE_GATE_IDLE`，0x3841F0=0）→ state 门不放行；`state_active>0` → 活跃态（1..6）。
- `ELAPSED_SUSPECT` code = `w20sa4==1 ∧ (s98h[6] 或 s6dh≠0)`（提示查 elapsed）。
- `e390_lr`：last 返回地址 → 0x1CD72448 / 0x1CDAF7E0 / 0x1CDC3D8C 哪个；判断是不是 main pump 在调。

### 3.5 `cmd` 码（ctx+560 直方图；cmd1/8 旁路）

- `cmdh[9]` 为主，`cmdh[1]==0 ∧ cmdh[8]==0` → 主路 cmd9（正常）。
- `cmdh[1] > 0` → cmd1 出现（ctx+560=1）；`cmdh[8] > 0` → cmd8。
- `cmdh[1]/[8]` 占优 → **cmd1/8 是主线**（H4 证据）；配 `cmd57c`/`cmdc`/`cmd0` last 与 CALL 的 `c57c/c0`。
- `cmd_n` 大而 `cmdh[9]` 小 → 事件泵空转多；`cmdh[0]` = ctx560==0 的空转数。
- 若 `cmdh[1]>0` 且 `call` 的 `c57c==19808` → 覆盖指纹成立（H4）。
- `c560`（CALL 后）期望 9；若 1/8 见 §3.2。

### 3.6 最小对账

- `y1_n` vs `sum(s78h)` vs `sum(state_hist)` → read warnings 若不等。
- `w20_nz == y1_n`（正常）；`w20_n <= e390_n`。
- `score_pass/score_fail`、`sh_*`；`gcode_*`：code0/1 = main 码，4/5 = 其他。
- `sum(cmdh)==cmd_n`。

## 4. 一枪判定树（先 `conclusion`，再人工复核）

```
if PROBE_BLIND → 未装/装错
if NO_HOOKS_HIT → 没触发
if call_n == 0:
    if e390_n == 0 → 0x389390 没被调（caller 少/录制短；看 e390_lr/录制窗口）
    elif w20h_0 占优 → w20 门（看 s98h/s6dh/w21h 再分）
    elif w21h_0 占优 → w21 门
    elif s98h[6] 占优 → S98=6 粘滞
    else → 看 a6d/a98/state
if call_n > 0:
    if cmdh[1] or cmdh[8] or (a38==19215 and c57c==19808) → H4
    if a38==19215 and a3c==285 and c57c==19215 → H2（看 d0 环是否在走）
    if a38 != 19215:
         if d0chg==0 → 没动（H3/限位/未提交）
         else → 目标/公式异常（H3）
```

## 5. 敏感性与未采量（如读数与期望不符，先看这些）

期望基于 conv 先验：W34=80、W24=20、S+BC=52、P+6A=58、S+C8=60、S+24=2、S+1C=0、S+B8=1、ctx+6F0=2。
- 若 `a24 != 2`：w23 源变（0→w23=S+B0）；`ctx+57C` 解读要变。
- 若 `a38 != 19215` 且 `a4==19808`：可能 W34=100（`S+38=S+B0=19808`）。
- 若 `a3c` 非 285：看 `a40`(g)、`a30/34`、`w19`（未采）。
- 若 ctx+C 非 17100：可能被 w27/w28 钳（未采）。
- 本包**未采**：W34/W24/W06/W04、S+BC、P+6A、S+C8、S+24 已在 CALL 里、w19、w27/w28、ctx+580（槽留未写）、ctx+6F0（槽留未写）、ctx+6EC、S+44/S+D4。下一包再补。

## 6. 风险 / 互斥 / 回滚

1. **同 cave 0x2900 + 同洞 0x17800..0x17A00 互斥**：`v95pb`、`v95g2`、`v95pd4`、`v95pd3`、`v95pd2`、`v95geom*`、`v95mini*`、`v94*` 等旧包 live 一律拒绝 → **必须拔电池冷启动**。stage 的 PREVS=28（含 v95g2/v95pb/v95pd4）。
2. **与 v95pb/v95g2 同 cave+洞**：不能同 boot 混装；若之前跑过它们，拔电池冷启动后再装本包。
3. **与 v95pd4 同址**：Y1 0x389AF0、SCORE 0x380CE0、GATE 0x382148（且 v95pd3/pb 等同址）→ 旧 hook 与 cave 都会被门禁拒。
4. **cave 872/872 B 满**：不改其它字节；回滚=拔电池冷启动。
5. **读量**：`--apply` 读 512 B 洞 + 872 B cave ≈ 350 次 `0x48`；默认无 anchors。服务模式开机常把 S/ctx 清零（pd4 经验），**以洞内录制期读数（运行期写入）为准**。
6. **`call_n` 是"返回点命中"**：若 0x3830A0 永不返回（hang），则 call_n 少计；但有 Y1>0 时通常不会。若怀疑，可看 e390_n/y1_n。
7. **`d0` 环 16 拍 + `d0chg`**：环只看末 16 次入口；`d0chg` 全轮。
8. **未写槽**：`e390_arg`、`cmdarg`、`c6f0`、`c580` 恒 0（预算裁剪）；`e390_lr` 仍写。
9. **安全红线**：无 MMIO；只写洞 PA `0x4_1A017800`；不写栈/S/cam/ctx/代码（仅 E390/CMD exit 重放 stock prologue）；无 bl；只离线构建；未连相机/未写 NAND；异常（黑屏/掉线/震动/USB 超时）**立即拔电池**。

## 7. 验收判据（成功标准）

- 离线：build audit OK + Unicorn 30 + read 19 + stage offline 29 + stage_sim 21 = **99 PASS / 0 FAIL**（`v95drv/SELFTEST_v95drv.txt`）。
- 上机：批 A `DONE=0x5A5AA5A5 STATUS=0 APPLIED=5`；批 B `STATUS=0 APPLIED=3`；读回 cave=本包、7 站 hook=pkg；`read_v95drv.py --apply` 产出 JSON 且 `conclusion` 非 PROBE_BLIND/NO_HOOKS_HIT。
- 首答：`call_n`、`a38/a3c/a50`、`c57c`、`d0chg/d0_samples`、`s98h/s6dh/w20h/w21h`、`cmdh` 六组数齐全。

## 8. 边界

- 本计划是**离线设计**；未连相机、未跑 stage/apply、未写 NAND。
- 期望值为 u212 条件期望，不是本轮实测；公式参数（W34/W24/S+BC/P+6A/C8/w19/w27/w28）本轮未采。
- 判读为工程口径（等值指纹 + 直方图占优）；不预设根因。
