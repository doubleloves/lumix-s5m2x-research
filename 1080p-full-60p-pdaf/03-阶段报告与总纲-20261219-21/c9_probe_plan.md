# round11 · v9.5-c9 上机计划与判读速查 —— ctx+560 的 9 被谁清 / 为何 0x364350 没看到

> 2026-12-17｜离线设计（**未连相机、未运行 --apply、未写 NAND**）。包：`work/s9port/probe/v95c9/`（v9.5-c9，11 站点两批 A/B；cave 640/872 B）。
> 读完 `v95c9/README_v95c9.md` → `v95c9/NOTES.md` → 本文件。
> 依据：u256 `drv_result_analyze.md`（§3.3 / §6.2）、u257 `hist_keyword_search.md`（§0.4 / §2.1 / §3.1）、`drv_read_60p_rec.json`、`exit_probe_plan.md:153`（`CMD_NOT_REACHED_364350`）。
> 地址口径：file = app 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`ctx=0x1_15C0C1E0`、`ctx+560=0x1_15C0C740`。

## 0. 这一枪回答什么

**已知（v95drv 轮，不是本包）**：`call_n=29`，`0x389BE0` 快照 `ctx+560=9`（写点 `0x383B40`、`ctx+57C=S+38=27352`）；
唯一消费者 `0x364350` 入口 3102 次，直方图 `cmdh=[3095,0,0,6,0,0,2,0,0,0,0,0]`（**9:0**）。
旧决策表：`X8_n>0 ∧ X8_nz560=0 ∧ X6_nz560>0 → CMD_NOT_REACHED_364350`（被清/别路消费/时序）。
旧文四个清点：`0x376984`（0x376940 入口清）/ `0x3645c8`（cam+B80==1）/ `0x364784`（AFobj+0xe==0 或 cmd5 支）/ `0x33ddb8`（另一状态机）；
并明确 "循环提前结束 → 下一次 0x376940 入口 `0x376984` 清掉"。

| # | 问题 | 本包对应读数 |
|---|---|---|
| Q1 | 9 在 `0x376984` 清前还在吗？（= 跨过 0x376940 调用末尾？） | **`en_h_9`**（0x376984 清前直方图）；`exit_n` vs `en_n` |
| Q2 | `0x3773d4` 调 `0x364350` 之前 560 是 9 吗？ | **`pre_h_9`**（0x3773d4 前直方图）+ `pre_last560`/`pre_ev_last` |
| Q3 | 若 Q2 是 9：0x364350 内 `0x364388` 读到了吗？dispatch 了吗？ | `rd_h_9`（0x364388）、`disp_h_9`（0x364434） |
| Q4 | 若不是 9：三个其它清点谁在清前看到 9？ | `c5c8_h_9` / `c784_h_9` / `c33d_h_9`（+`c33d_ptr`） |
| Q5 | 写 9 之后 0x376940 是否**直接返回**（未再到 0x3773d4）？ | `exit_wr_n`（EXIT 时 pending=1）、`after_wr_pre_n`（PRE 时 pending=1）、`pending` |
| Q6 | 写点/CALL/入口规模同轮对账 | `wr9_n`（对账=29）、`wr9_w1`（应 9）、`wr9_ptr`（应 ctx low32）、`call_n`、`e390_n` |

**v95drv 同轮基数（对照）**：`e390_n=1235`、`y1_n=1076`、`w20_n=1205`、`call_n=29`、`cmd_n=3102`、
`a38=27352 / a3c=−14 / a50=840 / a40=80 / a24=2 / a28=1 / a4=aB0=27348 / aD0=27370 / aB8=4 / a98=3 / a1c=0 / c0=−1 / c57c=27352 / cc=840 / c560=9`。

**预期判读（先验，不是结论）**：
1. **`C9_CLEARED_AT_376984` + `C9_AFTER_CALL_LOOP_END`** = 最可能：`en_h9=29`、`exit_wr_n=29`、`after_wr_pre_n=0`、`pre_h9=0` → 写 9 后 0x376940 走一条直接返回路径（候选：B8=4 的 `0x389BF0→0x389D64→0x389C04→0x389884` 第二趟；未再到 0x3773d4）→ 9 活到下一次入口被 `0x376984` 清掉。
2. `C9_CLEARED_AT_3645C8` / `C9_CLEARED_AT_364784` / `C9_CLEARED_AT_33DDB8` → 被另一个清点清掉（看 `c33d_ptr` 是否 = ctx）。
3. `C9_SEEN_AT_3773D4` → 0x364350 调用前确实是 9（与 v95drv cmdh_9=0 冲突 → 读点/时刻要重审）：看 `rd_h_9`/`disp_h_9` 分级定位。
4. `C9_NEVER_WRITTEN` → `wr9_n=0`（和 v95drv call=29 矛盾，先对账 `call_n`）。

## 1. 上机命令（6 项 + g3thr_100 + 本包 A/B → 60p 录 10 s → 读）

> **⚠ 互斥**：本包与 **`v95drv`、`v95pb`、`v95g2`、`v95pd4`、`v95pd3`、`v95pd2`、`v95geom*`、`v95mini*`、`v94*`** 等**同 cave 0x2900 + 同洞 0x17800..0x17A00** 互斥；
> **`v95drv` 在 `0x389390`(E390) 与 `0x389be0`(CALL) 与本包同址** → stage 自动拒绝旧包 live（PREVS=32）⇒ **必须拔电池冷启动**。
> 所有 `--apply`：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同一 boot 内完成。

**60p 顺序**：拔电池冷启动 → G1 装 EL3 写桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 @0x37DCE8 → NOP-2 @0x38969C → **g3thr_100** → **本包批 A → 批 B** → 电源周期 → 普通模式 FULL 16:9 59.94p 录 10 s → 电源周期 → 服务模式读。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（必需：同 cave/洞互斥）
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
# 8) g3thr_100（G3 阈值 150→100；--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/g3thr_100/build_g3thr_100.json --apply --flags 1

# 9) 本包批 A（cave + EN/PRE/RD/DISP/WR9/E390；7 desc；NEW=664 B）
cd work/s9port/probe/v95c9
PY=../../../../.venv-mac/bin/python
$PY stage_v95c9.py --plan-only
$PY stage_v95c9.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=7；cave=pkg；EN/PRE/RD/DISP/WR9/E390=pkg；B 5 站=stock；新洞预读全 0
# 10) 本包批 B（C5C8/C784/C33D/CALL/EXIT；5 desc；NEW=20 B）
$PY stage_v95c9.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=5；A 6 站 + B 5 站均 pkg；cave=pkg

# 11) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：不预览；AF-C 不半按、目标动、F1.8；录 10 s → 停止
# 12) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读（只读洞 512 B + cave 640 B，约 296 次 0x48（512+640 B ÷4 + 8））
$PY read_v95c9.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/c9_read_60p_rec.json
```

- **`--flags 1`**：NOP-1、NOP-2、g3thr_100 用 `--flags 1`（既有 60p 配置）。本包 `stage_v95c9.py` 的 `_arm_batch` 内部已写 `MB_FLAGS=1`（等价；无需另加命令行开关）。
- **`--allow-baseline-mismatch`**：A+B+T0 常 `t0_63=0xFFFF` ⇒ 必需；正常录制**不要** `--allow-stale`。
- **读回校验**：cave PA `0x4_1CA38900` 起 640 B = `cave_v95c9_merged.bin`。
  11 站点 hook 字：EN `0x17f22fdf`、PRE `0x17f22d59`、RD `0x17f27982`、DISP `0x17f27964`、WR9 `0x17f1fbae`、
  E390 `0x17f1e5b1`、C5C8 `0x17f2792c`、C784 `0x17f278ca`、C33D `0x17f3134a`、CALL `0x17f1e3ce`、EXIT `0x17f22ffe`。
- **回滚**：拔电池/完全断电冷启动即清 DRAM cave/hooks/洞；不写 NAND、不持久化。

## 2. 读完后先看什么（30 秒版）

`read_v95c9.py` 的 `verdict.conclusion` + `codes` + 10 行 `[EN]/[PRE]/[RD]/[DISP]/[C5C8]/[C784]/[C33D]/[WR9]/[CALL/EXIT]`：

1. `PROBE_BLIND` → 未装/装错/被覆盖，勿判读；`NO_HOOKS_HIT` → 没触发。
2. **`pre_h_9`**（0x3773d4 前 560=9 的次数）：>0 → 0x364350 本该看到 9（继续看 RD/DISP）；==0 → 9 在 0x364350 被调之前就没了。
3. **`en_h_9`**（0x376984 清前 560=9 的次数）：>0 → 9 跨过 0x376940 调用末尾，被下一次入口清。
4. **`exit_wr_n` vs `wr9_n`** + **`after_wr_pre_n`**：`exit_wr_n≈wr9_n`、`after_wr_pre_n=0` → 写 9 后 0x376940 直接返回（没再到 0x3773d4）。
5. 三个清点的 **`*_h_9`**：谁是 9 的带走者；`c33d_ptr == 0x1_15C0C1E0` → C33D 就是同一 ctx。
6. 对账：`wr9_n` / `call_n` / `e390_n` / `exit_n` vs `sum(en_h)` / `sum(pre_h)`。

## 3. 判读速查（重点）

### 3.1 第一判：`pre_h_9`

| 观察 | 判读 | 下一步 |
|---|---|---|
| `pre_h_9 > 0` | **0x364350 调用前 560==9**（`C9_SEEN_AT_3773D4`） | 若同时 `rd_h_9==0` → `C9_DROPPED_BEFORE_364388`（0x364350 内 0x364388 之前被清/改：查 c5c8/c784/c33d）；若 `rd_h_9>0 ∧ disp_h_9==0` → `C9_DROPPED_BEFORE_DISPATCH`；若 `disp_h_9>0` → 已进 dispatch，看 cmd9 分支/6F0/下游 |
| `pre_h_9 == 0` | 9 在 0x364350 被调之前就没了 → 看 `en_h_9` / 三个清点 / exit | 见 3.2 |
| `pre_n == 0`（而 en_n>0） | 0x364350 **没被调**（0x3773d4 没执行）→ 事件泵根本没到消费者 | 看 exit_n / exit_wr_n / 事件 w0 |

### 3.2 第二判：`en_h_9` / 清点 h9 / exit_wr_n

| 观察 | 判读 | 说明 |
|---|---|---|
| `en_h_9 > 0`（且 pre_h9==0） | **`C9_CLEARED_AT_376984`** | 0x376984 清前=9 → 上一调用把 9 留在 ctx+560 直到下一次 0x376940 入口。配 `exit_wr_n≈wr9_n` → 上次调用在 9 写后没再到 0x3773d4 |
| `c5c8_h_9 > 0` | `C9_CLEARED_AT_3645C8` | 0x364374 `cam+B80==1` 支（0x3645c8 清）；看 cam+B80 为何为 1 / 该支何时进 |
| `c784_h_9 > 0` | `C9_CLEARED_AT_364784` | 0x3646d0 的 `[AFobj+0xe]==0` 或 0x3648a0 的 cmd5&AA0==8 支 |
| `c33d_h_9 > 0` | `C9_CLEARED_AT_33DDB8` | 0x33dxxx 另一状态机；看 `c33d_ptr_is_ctx`（==0x1_15C0C1E0 才是同一 ctx） |
| `exit_wr_n > 0` | **`C9_AFTER_CALL_LOOP_END`** | 写 9 后 0x376940 直接返回（pending 到 epilogue 仍=1）→ 未再到 0x3773d4；候选=B8=4 的 `0x389BF0→0x389D64` 第二趟（`0x389BF0 ldr w0,[S+B8]; sub w1,w0,#4; cmp w1,#1; b.ls 0x389D64`） |
| `after_wr_pre_n > 0` 而 `pre_h_9==0` | `C9_PENDING_AT_PRE` | 写 9 后同调用到过 0x3773d4、但那时 560 不是 9 → 中间被清/改（看清点 hist / 其它 writer） |
| `wr9_n == 0` | `C9_NEVER_WRITTEN` | 0x383b40 没执行 → 对账 `call_n` / `e390_n`（和 v95drv 29/1235 比） |
| `wr9_n != call_n` | `C9_WR9_MISMATCH` | 对账异常（读 warning）；先查是否同轮状态不同 |
| `wr9_pre_h_9 > 0` | `C9_WR9_PRE9` | 写 9 之前 560 已是 9（上一个 9 没清）→ 看谁该清而没清 |
| 所有 hist 的 9 都=0、`wr9_n>0` | `C9_NO_TRACE_9` | 无任何点看到 9（含清前）：读点/时序/其它 writer 覆盖；看 `c33d_ptr`/`wr9_ptr`/warnings |

### 3.3 对账表

| 恒等（正常） | 说明 |
|---|---|
| `exit_n == sum(en_h)` | 每次 0x376940 入口有且仅有一次返回（唯一 epilogue 0x376b44） |
| `wr9_n == call_n` | 每次 `0x3830A0` 调用路径都到 0x383B40（v95drv: 29=29） |
| `sum(wr9_pre_h) == wr9_n` | 写点直方图与计数一致 |
| `wr9_w1 == 9` | 0x383B40 的 w1 来自 `0x383B3C mov w1,#9` |
| `wr9_ptr == 0x15C0C1E0` | 写点 x0=ctx low32（`0x383B28 ldr x0,[x0,#0xfd8]`） |
| `after_wr_pre_n <= wr9_n`；`exit_wr_n <= wr9_n` | 顺序计数上界 |
| `pre_n ≈ call_n` | 0x3773d4 是 0x364350 唯一 BL caller → pre_n = 0x364350 调用数 |
| `pre_n ≈ sum(pre_h)`、`rd_n ≈ pre_n`（若 0x364374 未走） | 0x364350 入口 → 0x364388（除 cam+B80==1 的 c5c8 支） |

### 3.4 辅助证据

- `pre_ev_last`：0x3773d4 处 w0 事件字节（`0x3773d0 ldrb w0,[x0]`，x0=`[x22,#0x388]`）；旧决策表提示 "查事件 w0"。
- `pre_last560`：最后一次 PRE 时 560 值（= hist 对应 last；可看是否刚被 0 覆盖）。
- `c33d_ptr`：0x33ddb8 的 x0（u64）。0=没触发；==0x1_15C0C1E0 → 同 ctx；其它 → 另一对象（其 h9 不代表 ctx+560）。
- `c5c8_h` / `c784_h` 的非 9 值可看此轮其它 code 分布（对照 v95drv cmdh 3:6/6:2）。
- 若想确认 `0x376940` 调用是否 1:1 到 `0x3773d4`：`pre_n` vs `en_n`；不等 → 有事件不调 0x364350（正常分支）。

## 4. 一枪判定树（先 `conclusion`，再人工复核）

```
if PROBE_BLIND → 未装/装错
if NO_HOOKS_HIT → 没触发
if pre_h_9 > 0:
    C9_SEEN_AT_3773D4
    → if rd_h_9 == 0: C9_DROPPED_BEFORE_364388
    → elif disp_h_9 == 0: C9_DROPPED_BEFORE_DISPATCH
    → else: 已 dispatch（查 cmd9 分支/6F0/下游）
elif wr9_n == 0: C9_NEVER_WRITTEN
elif en_h_9 > 0: C9_CLEARED_AT_376984  (看 exit_wr_n)
elif c5c8_h_9 > 0: C9_CLEARED_AT_3645C8
elif c784_h_9 > 0: C9_CLEARED_AT_364784
elif c33d_h_9 > 0: C9_CLEARED_AT_33DDB8
elif exit_wr_n > 0: C9_AFTER_CALL_LOOP_END
elif after_wr_pre_n > 0: C9_PENDING_AT_PRE
else: C9_MIXED
```

## 5. 敏感性与未采量

- 本轮 **未采**：S 快照（a38…）、D0 环、Y1/W20/S98/S6D、SCORE/GATE、cmd 码直方图、`ctx+6F0`、`cam+A18/A20/A24/A2E`、`0x79E9D0/0x77A430/0x77CC20`。这些 v95drv 已有；本包只回答 560 生命周期。
- 若本轮状态与 v95drv 不同（B8、S98 等变了）：`call_n`/`e390_n` 可能不再 29/1235；`wr9_n vs call_n` 对账即可查，不要拿 29 当铁律。
- `wr9_n` 只看 0x383b40 这一次写 9；`0x383B3C..0x383B40` 是 `S+1C==0` 支。若本轮 S+1C 变了（cmd10/11），`wr9_n` 可能 < call_n → 看 `C9_WR9_MISMATCH` warning（按 `wr9_w1` 可区分）。
- `pre_h`/`rd_h` 的 9 只在 0..11 桶（≥11 归 11；9 桶独立，不受影响）。
- 直方图 u16（10 s 窗口 << 65535）。
- `pending` 只被 EN/PRE/WR9 改；若一次 0x376940 内多次 WR9（不可能：0x383b40 只有 1 个入口且 0x3830A0 每调用一次）→ 无碍。
- **未采/未证**：`0x33ddb8` 的 x0 是否 ctx 静态未知（动态 `c33d_ptr` 判）；`0x364424` 等中间路径未逐条采；`0x389D64` 支的第二次 0x389884 循环未直接计（只有 exit_wr_n 间接证）。
- **下一步（若得到 C9_CLEARED_AT_376984）**：查 0x376940 内 CALL 返回后的路径（B8=4 → 0x389BF0→0x389D64→0x389C04→0x389884 第二趟）；需要在 **0x389BE4 返回后 / 0x389C04 / 0x389884** 加路径站或看 0x389D64 分支计数。**不要**先改公式/阈值。

## 6. 风险 / 互斥 / 回滚

1. **同 cave 0x2900 + 同洞 0x17800..0x17A00 互斥**：`v95drv`、`v95pb`、`v95g2`、`v95pd4`、`v95pd3`、`v95pd2`、`v95geom*`、`v95mini*`、`v94*`…旧包 live 一律拒绝 → **必须拔电池冷启动**。
2. **同址**：E390 0x389390 与 v94/v94r4/v94r6b/v95mini3/v95mx/v95drv 同址；CALL 0x389be0 与 v95drv 同址 → stage 用 hook 字+cave 联合分类；dirty/半装态 rejected。
3. **cave 640/872 B**（未用满）；不改其它字节；回滚=拔电池冷启动。
4. **读量**：`--apply` 读 512 B 洞 + 640 B cave ≈ 296 次 `0x48`；默认无 anchors。
5. **服务模式开机常把 S/ctx 清零（pd4 经验）**：以洞内录制期读数为准（本包全在洞）。
6. **事件驱动**：0x376940 由 `0x93A000` 调用（`0x939F40`，事件；非定时器）；录制窗口/事件量会变 → `e390_n`/`en_n` 只作同轮量级参考。
7. **`pending` 语义**：EN 清 0 / WR9 置 1 / PRE 清 0。`exit_wr_n>0` 与 `en_h9>0` 常同时出现（同一件事的两面）；`pre_h9>0` 时 `exit_wr_n` 可因"这次写后被 PRE 看到"而=0（PRE 清 pending）——按 conclusion 优先级读。
8. **安全红线**：无 MMIO；只写洞 PA `0x4_1A017800`；不写栈/S/cam/ctx/代码（只重放 stock 指令；PRE 重放 stock BL 0x364350）；只离线构建；未连相机/未写 NAND；异常（黑屏/掉线/震动/USB 超时）**立即拔电池**。

## 7. 验收判据（成功标准）

- 离线：build 审计 OK + Unicorn **29** + read **20** + stage offline **30** + stage_sim **26** = **105 PASS / 0 FAIL**（`v95c9/SELFTEST_v95c9.txt`）。
- 上机：批 A `DONE=0x5A5AA5A5 STATUS=0 APPLIED=7`；批 B `STATUS=0 APPLIED=5`；读回 cave=本包、11 站 hook=pkg；`read_v95c9.py --apply` 产出 JSON 且 `conclusion` 非 PROBE_BLIND/NO_HOOKS_HIT。
- 首答 6 组数齐全：`en_h`（含 h9）、`pre_h`（含 h9）、`wr9_n/wr9_w1/wr9_pre_h9`、`exit_wr_n/after_wr_pre_n`、三个清点 h9、`call_n/e390_n/exit_n`。

## 8. 边界

- 本计划是**离线设计**；未连相机、未跑 stage/apply、未写 NAND。
- 判读为工程口径（直方图/计数）；不预设根因。
- 本包不改行为；只读 + 洞计数；`sample_*` 合成仅验证判读树。
