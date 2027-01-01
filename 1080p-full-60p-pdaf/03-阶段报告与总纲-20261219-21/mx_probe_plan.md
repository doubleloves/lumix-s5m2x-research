# round11 · v9.5-mx 上机计划与判读速查 —— S+A4/B4 死锁 / s16·u32 状态 / P_cur 锚点行码

> 2026-12-16｜探针目录 `work/s9port/probe/v95mx/`（README/NOTES/SELFTEST 同目录）。
> 纯离线构建：只读 `work/compress_pr_app.bin`（V2.7，sha256 `75a4946f…b333`）；**未连相机、未运行 --apply、未写 NAND**。
> 本文件只写 `work/round11/mx_probe_plan.md`；只新建 `v95mx/`，未改其它已有目录/文件。
> 依据：u221 `a4_anchors.md`、u222 `mode2_u32.md`、u215 `drv_probe_plan.md`、u220 `entry_gate_y1.md`、u217 `g2_probe_plan.md`、`pd4_read_60p_rec.json`。

## 0. 一页纸：这一枪回答什么

u221/u222 之后，"下一小包必采字段"收敛为三组 **全都要在录制期（不是服务模式）取** 的数：

| # | 问题 | 本包读数 | 一枪怎么定 |
|---|---|---|---|
| A | **`S+A4` 轮换 & A4=1 死锁**：E390 是入口塌还是 w20 门？A4=1 时 B4/S98 是什么分布？`0x388F60` 返回什么？清 B4/re-arm 各几次？ | `e390_n`；A4 站 `a4h[16]`/`s98h[8]`/`b4h[2]`；`f60_ret0/1`；`y1_n`(=b4clear)；`arm_n`；`bf/d64/bit2/a0/s80/pB0` last；Y1 的 `y1_a4h/y1_s78h/y1_s98h` + S last | §4.1–4.3：E390 vs Y1（入口塌 vs w20 门）→ A4=1/B4=1/S98=2/ret1 的占比与"锁"条件；看 `0x3891C0`=ret1、`0x389AFC`=y1_n、`0x38A200`=arm_n |
| B | **s16/u32 状态**：u32 0/1/2/3 各多少？s16=0x7FFF 有几格？`0x3810D4` 入口/NULL？`0x380FB0`/`0x381134` 几次？ | `u32h[0..2]`（0x37AB6C 的 w6 分档）；`u32h_3`（0x37A7D4 invalid = s16=0x7FFF 写点）；`d4_ok/d4_null`；`fb0_n`；`g1_n` | §4.4：invalid>0 → path B 副作用；`d4_null` → NULL 支；对 g2 的 out/`ge2area`/`u32_n` |
| C | **P_cur 锚点/行码 → mode2 19808 复算**：`P+0x78`? 三锚点同值? 行码 19 行有值吗? K/rowOff 对得上? | `p78,p7c,p80,p84`；`rowcode[0..18]`；`p8a,p68,p6a,pA8,pAC,pB0`；`k61b8`(K)+`k_match`；`r61cc`；`r9690`；`ctx38`、`camB94`；`p58/p60/p74/p88` | §4.5：`P+0xC` 行码 + T 公式 + K 公式；三同 → T 全行同值（信息量 0，不是算术错）；与 `ctx38`/`r61cc`/`R+0x9690` 对照 |

**明确不采/砍掉**（cave 872 B 用满，如实）：Y1×state 交叉、Y1 的 S+0x80 直方图、0x381100 u32 窗和（g2 有）、
`0x380D20` 候选 s16 读点、`R+0x65F4/0x7E60` s16 数值、`ctx+57C`、`0x83C110` getter 链。
**s16==0x7FFF 计数**用其唯一写点 `0x37A7D4` invalid 分支（= `u32h_3`）代替。
**Y1 与 0x389AFC 合站**：`y1_n` = 0x389AFC 命中 = 0x389AF0 命中且 S78≠6 的帧（pd4 的 S78=6 计数为 0；本轮若出现 S78=6 帧会少计，见 §5）。
**`0x3891C0` 命中 = `f60_ret1`**（0x388F60 唯一 caller 0x3891B0，ret≠0 必落 0x3891C0）；**0x388F60 入口 = ret0+ret1**。
**`0x3898E8`/`0x388540` 未单站**：改在 0x389460 采 `a0_last`/`s80_last`。

## 1. 包内容与站点（`build_v95mx.json hooks` 权威）

- cave `0x2900..0x2C68` = **872/872 B**（code 872，pad 0；stub：E390 0x000 / A4 0x024 / F60R 0x1A8 / Y1 0x1D4 / ARM 0x26C /
  D4 0x290 / U32S 0x2C4 / INV 0x2FC / FB0 0x320 / G1 0x344）；洞 `0x17800..0x17A00`（**118 字段**，u16 直方图 16/8/2 桶）。
- **批 A（6 desc；NEW=892 B；DESC=96 B）**：cave + E390 `0x389390` + A4 `0x389460` + F60R `0x3891B4` + Y1 `0x389AFC` + ARM `0x38A200`。
- **批 B（5 desc；NEW=20 B；DESC=80 B）**：D4 `0x3810D4` + U32S `0x37AB6C` + INV `0x37A7D4` + FB0 `0x380FB0` + G1 `0x381134`；依赖批 A cave。

| key | site file | stock → next | hook word (LE) | 采什么 / 关键点 |
|---|---|---|---|---|
| e390 | `0x389390` | `stp x19,x20,[sp,#-0xb0]!` → `0x389394` | `0x17f1e55c` (`5ce5f117`) | E390 入口计数 |
| a4 | `0x389460` | `ldr x0,[x19,#0xef8]` → `0x389464` | `0x17f1e531` (`31e5f117`) | 0x38945C 之后（x0=S, x22=P_cur）：A4 16 桶 / S98 8 桶 / B4 2 桶；raw P+0x58..0x97、P+0xA8..0xB3；P+0xC[19]；BF/bit2/D64/ctx38/camB94/K/r61cc/r9690/s80/a0 last |
| f60r | `0x3891b4` | `tst w0,#0xff` → `0x3891b8` | `0x17f1e63d` (`3de6f117`) | 0x388F60 返回点（唯一 caller 0x3891B0）：w0==0→ret0，!=0→ret1（=0x3891C0 命中） |
| y1 | `0x389afc` | `strb wzr,[x28,#0xb4]` → `0x389b00` | `0x17f1e3f6` (`f6e3f117`) | 0x389AF0 之后（S78!=6；x28=S, w0=S78）：y1_n=b4clear_n；Y1 的 A4/S78/S98 直方图；S+A8/AC/S74/S78/B0/D0/A4 last |
| arm | `0x38a200` | `stp x19,x20,[sp,#-0x20]!` → `0x38a204` | `0x17f1e25b` (`5be2f117`) | 0x38A200（re-arm/BF++）入口计数 |
| d4 | `0x3810d4` | `ldr x0,[sp,#0xb8]` → `0x3810d8` | `0x17f206af` (`af06f217`) | [sp+0xb8]!=0→d4_ok；==0→d4_null（→0x381904 NULL→码5） |
| u32s | `0x37ab6c` | `cmp w6,#0xc7` → `0x37ab70` | `0x17f22016` (`1620f217`) | u32 状态 0/1/2 直方图（w6>0xC7→0；0x9F<w6≤0xC7→1；≤0x9F→2） |
| inv | `0x37a7d4` | `mov w0,w15` → `0x37a7d8` | `0x17f2210a` (`0a21f217`) | 0x37A7D4 invalid 计数 → u32h_3（同点写 s16=0x7FFF,u32=3） |
| fb0 | `0x380fb0` | `sub sp,sp,#0x160` → `0x380fb4` | `0x17f2071c` (`1c07f217`) | 0x380FB0 入口计数 |
| g1 | `0x381134` | `mov w0,#1` → `0x381138` | `0x17f206c4` (`c406f217`) | 0x381134 code1 门命中计数 |

**回读校验**：cave PA `0x4_1CA38900` 起 872 B == `cave_v95mx_merged.bin`（sha256 `9a70c9cf…c0e8`）；10 站点 hook 字见上表；
`probe_hash = bf7faeb3…f7f8`；批 A/B 的 NEW/DESC sha 见 `README_v95mx.md §一`。
**审计**：198 body insn / sp 写 0 / 标志写 0 / clobber live 0 / flags-dead 10/10 / footprint True；离线验收 **111 PASS / 0 FAIL**。

## 2. 上机命令（两组各自冷启动；不写 NAND；禁 PLAY+半快门；异常拔电池）

> **⚠ 互斥**：`v95mx` 与 **v95g2 / v95pd4 / v95drv / v95pb / v95pd3 / v95pd2 / v95geom* / v95mini* / v94*** 同 cave 0x2900 + 同洞 0x17800..0x17A00
> 互斥；stage 自动拒绝旧包 live（**PREVS 20**）。**必须拔电池冷启动**（同 boot 不能先跑过别的同 cave 包）。
> `e390 0x389390` 还和 v95drv/v94r4/r6b/… 旧 E390 同址；`f60r 0x3891B4`、`arm 0x38A200` 和 v95mini3/v95mini6 同址。
> 所有 `--apply`：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同一 boot 内完成；跑完电源周期再录。

### 60p 组（既有 6 项 + 本包）

**顺序**：拔电池冷启动 → G1 装 EL3 写桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 @0x37DCE8 → NOP-2 @0x38969C → **本包批 A → 批 B** → 电源周期 → 普通模式 FULL 16:9 59.94p 录 10 s → 电源周期 → 服务模式 → read。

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
# 3) T0 门
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E 0→1（PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 7) NOP-2 @0x38969C（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1

# 8) 本包批 A（cave + E390/A4/F60R/Y1/ARM；6 desc；NEW=892 B）
cd work/s9port/probe/v95mx
PY=../../../../.venv-mac/bin/python
$PY stage_v95mx.py --plan-only
$PY stage_v95mx.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=6；cave=pkg；A 5 站点=pkg；B 5 站点=stock；新洞预读全 0。
# 9) 本包批 B（D4/U32S/INV/FB0/G1；5 desc；NEW=20 B；依赖批 A）
$PY stage_v95mx.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=5；A+B 10 站点均 pkg；cave=pkg。

# 10) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：不预览；AF-C 不半按、目标动、F1.8；录 10 s → 停止
# 11) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读（洞 512 B + cave 872 B，约 350 次 0x48）
$PY read_v95mx.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/mx_read_60p_rec.json
```

### 30p 组（361 A/B → T0 → A0 + 本包；不装 SDM18/NOP-1/NOP-2）

**顺序**：拔电池冷启动 → G1 → 361 A/B → T0 → A0 → **本包批 A → 批 B** → 电源周期 → 29.97p 预览 10 s + 录 10 s → 停止 → 电源周期 → 服务模式 → read。

```bash
# 从 0) 开始，同 60p 的 1)~4)，不执行 5)~7)；然后：
cd work/s9port/probe/v95mx
PY=../../../../.venv-mac/bin/python
$PY stage_v95mx.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95mx.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
# 普通模式 FULL 16:9 29.97p：预览 AF-C 10 s + 录 10 s → 停止 → 电源周期 → 服务模式
$PY read_v95mx.py --apply --mode 30p \
  --out <workdir>/work/round11/mx_read_30p.json
```

**注意**：A+B+T0 常 `t0_63=0xFFFF` ⇒ 需要 `--allow-baseline-mismatch`；正常录制**不要** `--allow-stale`。
**回滚**：拔电池/完全断电冷启动即清 DRAM cave/hooks/洞；不写 NAND、不持久化。

## 3. 读完后先看什么（30 秒版）

`read_v95mx.py` 的 `verdict.conclusion` + `codes` + `reasons` + 各 `[...]` 行（`[A4]`/`[F60]`/`[Y1]`/`[U32]`/`[P]`）：

1. `PROBE_BLIND` → cave 读回≠本包（未装/装错/被覆盖），勿判读；`NO_HOOKS_HIT` → 没触发。
2. **`e390_n` vs `y1_n`**（第一判）：入口塌（≈）还是 w20 门（≫）。
3. **`a4h` / `b4h` / `s98h` / `f60_ret0,ret1`**（A4 锁的四个占比与回返）。
4. **`u32h[0..3]`**（3=invalid=s16 0x7FFF）、`d4_ok/d4_null`、`fb0_n`、`g1_n`。
5. **`p78`/`p7c,80,84`/`rowcode`/`K`/`r9690`/`ctx38`/`camB94`**（mode2 复算材料）与 `warnings`（K 不符 / 行码全 0 / 三同一律会提示）。

`conclusion` 机器判定（read 自动给；**以 reasons 人工复核为准**）：

| conclusion | 触发（read 规则） | 含义 / 下一步 |
|---|---|---|
| `PROBE_BLIND` / `NO_HOOKS_HIT` | cave/洞 | 勿判读 |
| `MX_ENTRY_COLLAPSE` | `e390_n ≤ 2×y1_n` | 入口塌（E390 少）→ 查 caller/state18/return4；不是 A4 锁（配 v95drv e390_lr/state） |
| `MX_A4_LOCK_SUPPORTED` | `A4=1≥50% ∧ B4=1≥50% ∧ S98=2≥50% ∧ ret1>ret0`（且非入口塌） | 支持「A4=1∧B4≠0∧S98≤2 锁」+ 偶发 A4=0 窗口放行 Y1（§4.2） |
| `MX_A4_SHIFT_NO_LOCK` | `A4=1≥50%` 但 `B4=1<50%` 或 `ret1≤ret0` | 锁不成立；w20=0 另有原因（s98h[6] 粘滞 / S10/S11/S15；对照 v95drv 的 s6dh/w21h） |
| `MX_A4_0_DOM` | `A4=0≥50%` | 像 pd2；不是 A4 锁（看入口/B4/其他门） |
| `MX_MIXED` | 以上都不落 | 按 `[A4]/[F60]/[Y1]/[U32]/[P]` 逐项 |

## 4. 判读速查（重点；数字均为 u221/u222 的推导/旧读数，供对照）

### 4.1 第一步：E390 vs Y1（入口塌 vs w20 门）

- `e390_n` = `0x389390` 入口数（3 caller：0x33C444 / 0x3797DC / 0x38DD88）；`y1_n` = `0x389AFC` 命中 ≈ Y1（`0x389AF0`）非 S78=6 帧数。
- pd4：`Y1=39`（10 s）；旧 drop60 E390≈997、afzone 4083、30p 576 量级。
- **`e390_n ≲ 3×y1_n`**（如 ~40）→ 入口塌：E390 少，走 caller/state18/return4；**A4 锁解释不了 Y1 低**。
- **`e390_n ≫ y1_n`**（如 ~1000 vs 39，w20 通过 ~4%）→ w20 门；转 4.2。
- 旁证：`arm_n`（0x38A200，旧轮 re-arm≈210/10s）；`f60_n = f60_ret0+f60_ret1`（=0x388F60 调用数）。
  理论：`E390 = Y1 + route-B`；`route-B` 中大部分若为锁 = `#{A4=1 ∧ B4=1 ∧ S98∈{0,1,2}}`（+ 其他 w20 门）。

### 4.2 第二步：A4=1/B4/S98/ret（定"锁"）

- `a4h`（`&15`；正常只有 0/1；桶 2..15 非零 → WCA6≠0 或越界，read 有 warning）、`b4h[0..1]`、`s98h[0..7]`：
  这三组是 **0x389460（A4 刚写）** 时刻的 per-entry 直方图；`s98h` 是**入口携带**的 S98（=0x389010 读 w2 后 `cmp w2,#2` 用的那个）。
- `f60_ret0/ret1`：0x388F60 返回 0/≠0；`ret1` = 0x3891C0 命中数；`f60_n=ret0+ret1` = 入口数（唯一 caller）。
  0x388F60 只在 S98≤2 时被调（0x3890E4 `cmp w2,#2; b.ls 0x3891AC`）。**A4=1∧B4≠0 → 恒返 B4≠0 → ret1**。
- **锁的成立判据**（u221 §1.4）：`A4=1`（非法 A4）∧ `B4≠0` ∧ `S98∈{0,1,2}` → 0x388F60 返 B4 → 0x3891C0 `w20=2` → S98=2 → w20=0。
  - `MX_A4_LOCK_SUPPORTED`：`a4h[1]` 占多数（e.g. ≥50%；pd4 GATE desc1=16/40=40% 只是**幸存者**条件分布）
    ∧ `b4h[1]` 占多数 ∧ `s98h[2]` 占多数 ∧ `f60_ret1 > f60_ret0`。
  - 量级自洽（u221 §1.5.3）：若 E390≈1000 且 re-arm≈210/10s → 每 re-arm 约 4.6 个 entry 被挡；若 E390≈40 → 入口塌。
  - `A4=1` 多数但 `B4=0` 多数 → 锁不成立：B4 已被 route-A 清（`0x389AFC` 每次 Y1 后清）→ w20=0 另有原因（s98h[6]/s6d/w21/w27…看 v95drv）。
  - `A4=0` 多数 → 像 pd2；看 `0x388F60` 的 BF/D64 第二道门：`d64_last`、`bf_last vs p74`（§4.3）。
- **B4 清 & re-arm**：`y1_n` = `0x389AFC` 命中 = 任何 S78≠6 的 route-A 帧（main/other 都清 B4）；`arm_n` = `0x38A200` 次数；
  两者对比旧轮 39 vs 210。若 `y1_n` 高但 `arm_n` 低 → re-arm 频率/时机。`0x38A200` 内 `0x38A274 B4=1`、`0x38A2B0 BF=0x10+((S+0xEC+1)&7)`。
- **A4 vs Y1**：`y1_a4h` 是 Y1（0x389AFC）帧的 A4 分布，和全 entry 的 `a4h` 并排：
  - 若 `y1_a4_1/y1_n` ≈ `a4h[1]/a4_n` → A4=1 与过 w20 无关（不是锁）——但注意 0x389AFC 是 **w20=1 之后**（幸存者）;
  - 若 Y1 内 A4=1 明显少于全体 → 符合"锁 + A4=0 窗口放行"；
  - pd4 已知：GATE desc1=16/40（条件于 w20=1）；u221 说 ≥15–16 个 Y1 帧 A4=1 → **A4=1 并非必死锁**（B4=0 或 98≥3 时能过）。
  - 读的 `Y1_A4_1_NZ` / `Y1_A4_BOTH` 只是提示；用 `y1_a4h` 自己算比例。
- **A0/s80/B0/bit2**（因果链）：`a4h[1]` 来自 `P_cur+0xB0=recval0`；`recval0 = bit2==0 ? desc10[S+A0][+4] : 0`；
  S+A0 的 0/1 来自 other 帧或 main+pass1。本包：`a0_last`（0x389460 时当前 S+A0，=上一拍 0x3898E8 写后的值）、
  `s80_last`（同拍 `S+0x80=desc10[S+A4][3+pass]`）、`p_b0`（recval0 快照）、`bit2_last`（cam+0x2F4F）。
  自洽：`a0_last==1 ∧ bit2_last==0 ⇒ recval0=4 ⇒ p_b0==4 ⇒ A4=1`；`a4h[1]>0` 时应多为该链；`p_b0==0` 却 A4=1 少见。
  `bit2_last==1` → recval0 强制 0 → A4=0（u221：bit2 app 只清不置，外部/RTOS）。
- **D64/BF**（A4=0 合法时的第二道门）：`0x388F60`：若 `cam+D64!=0` 且 `0x83C110==0` → 返 0；否则 `BF==P+0x74` 才返 0。
  本包 `d64_last`、`bf_last`、`p74`（raw P；read 的 `analysis.p.p74`）。`bf_last==p74` → 可过；不等 → 需 `d64_last==0`（此时不查 BF）。
  **`0x83C110` 未采**（若 d64_last!=0 且 bf!=p74，第二道门结论受限；见 §5）。

### 4.3 `0x3891C0` / `0x389AFC` / `0x38A200` 对账

- `f60_ret1` 应 == `0x3891C0` 命中（同一路径）；`f60_ret0 + f60_ret1` == `0x388F60` 入口。
- `y1_n` == `0x389AFC` 命中（同时是 b4clear 次数）。**它不含 S78=6 帧**。
- `arm_n` == `0x38A200` 调用数（caller 0x3342F0 / 0x38EFF8）；旧轮 209–213/10s 可对照。
- 由 (A4=1 & B4=1 & S98≤2) 的理论锁：`e390_n − y1_n` 应大致 = 被锁 entry + 其他 w20 门；
  `ret1 − (#A4=1 的 Y1 帧?)` 量级自检（不可逐拍对齐，只能量级）。

### 4.4 第三步：s16/u32 状态（u222）

- `u32h[0..2]`：在 `0x37AB6C` 对 `w6`（被选 phase 的 plane1）分类：**`w6>0xC7→0`；`0x9F<w6≤0xC7→1`；`≤0x9F→2`**；
  `u32h_3` = `0x37A7D4` invalid 分支次数（**同一分支写 `s16=0x7FFF` + `u32=3`**）。LUT={4,2,1,0}：**u32=0 最好**。
- `u32h_3>0` → **U32_INVALID_NZ / S16_7FFF_NZ**：path B(plane2=1 → 4 相 plane0=0x7FFF) → invalid → s16=0x7FFF、u32=3；
  会让 `0x37DF60` 的 base 巨大越界 → 早退（u222 #16/#17）。这与「bit 密但 s16=0x7FFF」的假 main 副作用一致。
- `d4_ok/d4_null`（0x3810D4，found==0 支）：`d4_null` = `[sp+0xb8]==0` → `0x381904` → out=5（NULL）；
  `d4_ok` 进入 `0x3810E8 → 0x37EE50 → 0x37EEF0` 5×3 窗和。`d4_n=d4_ok+d4_null`。
- `fb0_n`=0x380FB0 入口（主搜索 0x382144 + 9×5 次搜索 0x382C38 合计）；`g1_n`=0x381134（`0.533×area` → out=1）命中。
  对账：`g1_n ≤ d4_n ≤ fb0_n`（read 会 warning 若反常）。g2 的 `u32_n`/`ge2area` 是 0x381100 的窗和次数，**本包不同源，不能直接相等**。
- 与 g2/out 对账：`u32h_0+u32h_1` 是能进 0x380560 候选前提（u32≤1 才不被 0x380708 滤掉）；若二者占比低而 out code0/1 多 → 矛盾。
- 若 `u32h` 很小（如 <100）而 `fb0_n` 很大 → 0x37AB6C 站触发条件/口径异常（read `U32H_EMPTY`）。

### 4.5 第四步：P_cur 锚点/行码 → mode2（u221 §2/u222 A）

- **`p78`** = `P+0x78` = `[0x15C87088]` = `E−1`（行码分母）。`p78==0` → E=1；`0x37D704 P+0x7C=P+0x80`；`p78>0` → 外推计数（`P+0x7C = P+0x80 + (w22−P+0x80)·(P+0x78+1)`）。
- **三锚点** `p7c/p80/p84`：`p84`=build 时 `ctx+0x38`，`p80`=push 时，`p7c`=插值/上上。`0x4980×3`（pd4）= 「三同」→ **T 对全 19 行同值 0x4980**
  （信息量 0，不是算术错）。若 `p78==0` 或窗口内 `ctx+0x38` 未动 → 属设计内退化。
  判「病态」要：`ctx38`/`r61cc`（commit 时 ctx+0x38）与 `p7c/80/84` 的时间线对比；`p78==0`；`rowcode` 是否非 0。
- **行码 `rowcode[0..18]`**（`P+0xC+4i`，u32）：`T[i]` 两段式（u221 §2.3.1）：
  ```
  rc = rowcode[i]
  if rc <= 0xFFFF: T[i] = a84 + ((rc*(a80-a84) + 0x8000) >> 16)
  else:            T[i] = a80 + (((rc-0x10000)*(a7c-a80) + 0x8000) >> 16)   ; a84=p84,a80=p80,a7c=p7c
  ```
  三锚同值 → 任意 rc 都同值。`rowcode_nz==0` → 行码未写（read warning）；`rowcode[10]` 看候选 row10 是否被覆盖。
- **K**：`k61b8` = `((Rc<<16)+5)/10`，`Rc=(P_A8*P_6A + P_68/2)/P_68`（u222 §2.3）；read 用 P_A8/P_6A/P_68 复算 `k_expect` 并给 `K_MATCH/K_MISMATCH`。
  pd4 假设 P_68=180（F1.8×100）、P_6A=58 → Rc=58、K=380109（0x5CCCD）。`K_MISMATCH` → P_6A/P_68 语义或写点有别（不要盲改）。
- **rowOff**：`r9690` = `R+0x9690`（row10 缓存；0 才重算 `0x78E830(P+0x8A,T[10])`）；`p8a` = P+0x8A（A 轴；pd4 期望 850 = 85mm×10？）；
  `pAC`（期望 6）；`pA8`（=S+A8 源；期望 180=F1.8×100）。
- **时间线**：`ctx38`（当前 ctx+0x38）、`camB94`（其源）、`r61cc`（commit 时）——
  `r61cc==ctx38` 同源；若 `r61cc ≈ D0=16842` 而锚点 0x4980 → commit 时镜位已变（锚点旧支持）；若都 =0x4980 → 窗口内未动。
- **19808 复算**：`w2=((P_A8*s16)<<16)/100000`（=117.9648·s16）；`S+74=0x78ED00(P+0x8A, rowOff + w2)`；`base=T+((K*s16+0x8000)>>16)`。
  **本包未采 s16 数值**（u222 要的 `R+0x65F4/0x7E60`、P_cur s16 表）：能核 `T`/行码/`K`/`rowOff`/A 轴；s16 用 `--anchors` 或下一包/服务模式补（服模常被清零）。
  pd4 的 19808 与 T=0x4980、s16=171 自洽点见 u222 §2.3；**不能用 31% 焦程当"对焦正确"**。
- **读的 warnings 解读**：`三锚点同值` 只是提示（需 p78/ctx 时间线）；`K 复算不符`、`行码全 0`、`A4 桶>1 非零`、`Y1 hist 合计≠y1_n` 都是要看的硬信号。

## 5. 敏感性 / 未采量（如读数与期望不符，先看这些）

1. **e390_n 与 a4_n 不等**：0x389390 内有分支可跳过 0x38945C（如 `0x389428 cbz x22`、WCA6 分支）；a4_site_n=sum(a4h) 可能 < e390_n。
   （read 只在 a4_site_n>e390_n 时 warning；a4_n<e390_n 可量化"没到 A4 站的比例"。）
2. **s98h 是入口携带的 S98**，不是 0x389010 调用后的新值；`0x389010` 每次 entry 被调 2 次（0x389888 / 0x38997C）→
   `f60_n` 与 `sum(s98h[0..2])` 不要求相等（两次调用之间 S98 可能变）。用 `f60_ret*` 作为 0x388F60 的权威计数。
3. **Y1 少计 S78=6**：`y1_n` 与 `y1_s78h[6]=0` 由合站所致；若怀疑，看 `e390_n − y1_n` 是否异常大；或补一枪 0x389AF0。
4. **u32h 的 n**：只在 0x37AB6C 这条路径计（不含 invalid→u32h_3）；Σu32h 不是 g2 的 u32_n（u32_n 是 0x381100 命中）。
   不能拿 Σu32h 与 g2 的 u32_n/ge2area 强行对账；只做相对分布与 invalid 对照。
5. **s16 数值**：未采；只靠 u32h_3（=s16 0x7FFF 写点）。要 171/其它 s16 → `--anchors`/下一包。
6. **`0x3810D4` 的 `[sp+0xb8]`** 是 0x380FB0 栈帧变量（block 指针语义，u206/222）；null 判定按 void 的 `cbz x0,0x381904` 口径。
7. **D4/U32S 只覆盖 0x380FB0 这条路径**（found==0 支）；found=1 支走 score pass/重试/|s16| 门，g2 的 f0/f1/ra/rb/s16 负责。
8. **`0x381134` 仅 code1 门**；code0（2×area）走 0x38172C，本包不数（看 g2 的 ge2area 与 out code0）。
9. **cave 满 872B**：任何加字段都要先腾字节；u16 直方图回卷（&15/&7/&1）与 >65535 溢出边界见 README §六。
10. **`0x389AFC` 站点在 w20=1 之后**（Y1 之后）：`y1_a4h` 是条件分布（幸存者），不能当全体 A4 分布——全体看 A4 站 `a4h`。

## 6. 风险 / 互斥 / 回滚

1. **同 cave 0x2900 + 同洞 0x17800 互斥**（v95g2/v95pd4/v95drv/v95pb/v95pd3/…/v94a，PREVS=20）⇒ **必须拔电池冷启动**；
   stage 批 A 默认校验"新洞全 0"（`--allow-stale` 只用于旧计数；正常录制不要用）。
2. **同址**：e390 `0x389390` 与 v95drv/v94r4/v94r6b/v94a 旧 E390 同址；f60r `0x3891b4` 与 v95mini3/v95mini6 同址；arm 0x38a200 与 v95mini3 同址。
   同 cave 互斥已覆盖；**绝不可与其它同址包混装**。
3. **cave 872/872 B（满）**；`0x2C68` 起 L96 不碰；无余量。
4. **只写洞**（PA 0x4_1A017800）/ SRAM 缓冲 / MB，由 EL3 写桩写 DRAM；不写栈/S/cam/ctx/代码；无 MMIO；不写 NAND；不写 EEPROM。
5. **flags**：F60R 的 exit 重放 `tst w0,#0xff`（0x3891BC b.eq），U32S 的 exit 重放 `cmp w6,#0xC7`（0x37AB94 b.ls）——**不能改**；
   其余站点到首个 flag setter 前无 flag reader（audit 10/10）。改站前必跑 `build_v95mx.py` + `stage_v95mx.py --offline-final`。
6. **异常处置**：黑屏/掉线/震动/USB 超时 → **立即拔电池**；回滚=拔电池/完全断电冷启动（不持久化，不内嵌旧包 restore）。
7. **不得**：改 S+A4/A0/desc/0x388F60 合法集/0x38A200/BF/98、poke B4、改 0x37AB6C/0x37A7D4/0x381100 门值、
   改 `0x37C400` T 映射/锚点/0x37D5C0、改 `0x37DF60`/`0x78E830`/`0x78ED00`；本包只读（u221/u222 不投清单）。
8. **上机前**：确认 G1 RESULT: PASS；stage 返回 `DONE=0x5A5AA5A5 STATUS=0 APPLIED=N`；回读 cave=merged sha、10 hook 字、
   新洞预读全 0；录完先电源周期再服务模式（服务模式会清 PD_CTX 等；本包数据在洞内，不依赖服模锚点）。

## 7. 验收判据（离线已完成；见 `SELFTEST_v95mx.txt`）

- build 审计：198 body insn / sp 0 / flagsets 0 / clobber live 0 / flags-dead 10/10 / footprint True；cave 872 B（=limit）pad 0。
- Unicorn 31 + read self-test 28 + stage offline 31 + stage_sim 21 = **111 PASS / 0 FAIL**。
- hash：probe `bf7faeb3…f7f8`；cave/payload `9a70c9cf…c0e8`；批 A NEW `3c215e28…4ce0`、DESC `99752ece…7116`；
  批 B NEW `fad60aac…e001`、DESC `0a0f504b…752c`。

## 8. 边界（诚实声明）

- 全程离线：未连相机、未运行 `--apply`、未写 NAND。只新建 `work/s9port/probe/v95mx/` 与 `work/round11/mx_probe_plan.md`。
- 站点语义来自 u221/u222 + 本包 capstone 逐指令核实（stock/next 字、字面量、xref、LUT）；见 `v95mx/NOTES.md §2`。
- `sample_*` 为合成场景（仅验证判读树/字段解析），不是真机读数。阈值（50% 等）是工程判读阈值，非固件语义。
- 未采/被砍：见 §0 末尾；`s16` 数值、`0x83C110`、`ctx+57C`、Y1×state 交叉、`0x381100` 窗和（g2 有）。
