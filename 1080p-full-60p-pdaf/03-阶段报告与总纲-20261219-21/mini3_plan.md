# mini3（v9.5-mini3 / v95mini3）上机与判读计划

> 2026-12-15｜**离线构建完成，未连相机、未安装、未写 NAND**。探针目录 `work/s9port/probe/v95mini3/`；本文是上机命令、判读与风险的单一入口。
> 依据：`s98_w20_60p.md`(u134，主)、`w20_60p_gate.md`(u133)、`6f0_cause_or_effect.md`(u132)；探针细节见 `work/s9port/probe/v95mini3/README_v95mini3.md`、`NOTES.md`、`SELFTEST_v95mini3.txt`。

## 0. 一页纸结论

- 目标：60p（**SDM18+0x8E=1**，361+T0+A0）下 W20A `w20=0` 是 **H-A（98 从未进 3：`0x388F60` 返非 0）** 还是 **H-B（98 进过 3，但被 P_ring / 6FB.bit1 / D4 / dup / 98==7&S20==3 持续清零）**。
- 6 站点、单批 7 desc（cave + 6 site）、cave **856 B**（≤872，余 16 B）、洞 `0x17800..0x17A00` 写 `0x000..0x1CF`；NEW=880 B、DESC=112 B。
- 离线验收：Unicorn 36 + read 26 + stage offline 21 + stage_sim 22 = **105 PASS / 0 FAIL**。
- 0x388F60 极性（已按 u134 写对）：允许 98→3 的充要条件
  `P!=0 && [ B4==0 || (B4!=0 && A4∈{0,2..9} && ((D64==0 && 83C110(cam+0x1778)&0xff!=0) || BF==P+0x74)) ]`；
  **自动允许支只在 `D64==0 && 83C110!=0`，此时不看 BF**；`D64!=0` 或 `83C110==0` 才需要 `BF==P+0x74`。
- 60p 预期（当前真机：`0x389390` w0=1≈1449、W20A≈1449、w20_nz=0、gate=0）：
  - 若 W20A S98 直方图全 2 且 `w20_nz=0` → **H-A**；`s1b4` 预期 `ret1 >> ret0`（≈2× s390_n）；看 last 的 `P_obj/A4/D64/83C110/BF vs P+0x74` 与 `0x38A200` LR 分桶（`0x38EFFC`=6F0=2 源）。
  - 若 W20A S98∈{3,4,5}（或 7）>0 且 `w20_nz=0` → **H-B**；看 `pzero_ring_n`/`6fb1_n`/`d4nz_n`/`dup_n`/`min(s98_h7,s20_3_n)` 谁是 top killer。
  - 若 `w20_nz>0` → w20 已通；下一包挂 gate/`0x388100`/`0x381D90`。
- 30p 正对照（361+T0+A0，不装 SDM18；FULL 29.97p 10 s）：预期 `s390_n≈445`、`w20_nz≈440`、W20A S98 3/4/5 占多数、`s1b4 ret0>0`、`s0c0 h3` 主导；应判 `W20_PASSES_30P + 30P_CONTROL_OK`。

## 1. 版本/哈希/字节（v9.5-mini3）

| 项 | 值 |
|---|---|
| version / rev | `v9.5-mini3` / `v95mini3` |
| probe_hash | `389f6713e600f0c4719a9ae6ad2159933f59edcb9a1f7702aee495ee01a0e6fc` |
| cave code / payload sha256 | `1383da57b93662d615782cac12d13260dfd813b932156914333218ceecd5e237`（code 856 B = payload 856 B） |
| NEW / DESC / EXP_STOCK sha256 | `32170cf929b8365778ac6cf6a80825cbab8f83c8f47608a3ea3135cc27516c9e` / `fcec98c868cb17c50079604670e84e64abd10a8cc784a45ce6e4faca343951c0` / `48915553491ce1a2c796d7277d0a3d9c4555e9bd2e160bfac6e03ee38fc280d6` |
| cave / 洞 | `0x2900..0x2C58`（856 B；limit 872 B）；洞 `0x17800..0x17A00`（写 `0x000..0x1CF`，`0x1D0..0x1FF` 保留 0） |
| 批次 | 单批 A：7 desc（cave + 6 site）/ NEW 880 B / DESC 112 B |
| 审计 | 202 body 指令；sp 写 0；标志写 0；site clobber live 0；flags-dead 6/6；洞足迹 8 行全 `dc civac`+`dsb ish` |

## 2. 6 站点与字段（file → VA=file+0x1_1CA36000 → PA=VA+0x3_00000000）

| # | 站点/file | PA | stock → next | hook word（LE） | 字段（洞偏移） | 用途 |
|---|---|---|---|---|---|---|
| 1 | `0x389390` | `0x4_1CDBF390` | `stp x19,x20,[sp,#-0xb0]!` → `0x389394` | `0x17f1e55c`（`5ce5f117`） | `s390_s98_h0..h8,ho`(0x000..0x024)、`w0_h0/h1/h5/ho`(0x028..0x034)、`last_s20`(0x038)、`last_status`(0x040 u64) | 入口 S98/w0 直方图、S20、status 指针 |
| 2 | `0x3891B4` | `0x4_1CDBF1B4` | `tst w0,#0xff` → `0x3891B8` | `0x17f1e5f1`（`f1e5f117`） | `n`(0x060)、`ret0/ret1/reto`(0x064..0x06C)、`last_d64`(0x070)、`last_b4/a4/bf/c110`(0x074..0x077)、`last_pobj`(0x078 u64) | `0x388F60` 返回分布 + 输入 |
| 3 | `0x389860` | `0x4_1CDBF860` | `str w0,[x1,#0x44]` → `0x389864` | `0x17f1e467`（`67e4f117`） | `n`(0x0A4)、`w20_nz/w21_nz`(0x0A8/0x0AC)、`s20_3`(0x0B0)、`pzero_ring`(0x0B4)、`6fb1`(0x0B8)、`d4nz`(0x0BC)、`dup`(0x0C0)、`bfeq`(0x0C4)、`s98_h0..h8,ho`(0x0C8..0x0EC)、first(0x100..0x113)、last(0x114..0x12F) | W20A-ext：S98 直方图、杀门计数、首末 |
| 4 | `0x38A200` | `0x4_1CDC0200` | `stp x19,x20,[sp,#-0x20]!` → `0x38A204` | `0x17f1e25e`（`5ee2f117`） | `n`(0x140)、`lr_3342f4_n`(0x144)、`lr_38effc_n`(0x148)、`last_s98`(0x14C)、`last_pobj`(0x150 u64) | rearm 计数 + LR 分桶（其它=n−lr1−lr2） |
| 5 | `0x3890C0` | `0x4_1CDBF0C0` | `str w20,[x0,#0x98]` → `0x3890C4` | `0x17f1e6cc`（`cce6f117`） | `s0c0_h0..h6,ho`(0x180..0x19C) | 新 98 写值直方图（n=8 桶和） |
| 6 | `0x389678` | `0x4_1CDBF678` | `cmp x0,#0` → `0x38967C` | `0x17f1e56a`（`6ae5f117`） | `n`(0x1C0)、`pzero_n`(0x1C4)、`last_pring`(0x1C8 u64) | P_ring==0 门命中计数 |

- 站3 first=`{P_ring,P_obj,w20,w21,S98,S20}`；last=`{w20,w21,S98,S20,P+0x74,C110,D64,P_ring,P_obj}`。
- 未采（明确限制）：CA6/A0/P+0xB0/B5/6F0/AA0/D9C/rate；W20A 的 D64/C110 仅 last（站2 有返回分布+last 输入）；A4 仅 last 低字节；站1 无 cam 指针；站4 无 BF/B4/B5；站6 无 f40/P+0xAC。读 `README_v95mini3.md` §三/§六。

## 3. 判读树（read_v95mini3.py）

0. `PROBE_BLIND`（cave≠本包）/ `NO_HOOKS_HIT`（全 0）/ `CAVE_UNREAD`（--raw 未带 cave）先处理；再看 warnings。
1. **W20A `w20_nz>0`** → `W20_PASSES_30P|60P`；H_A/H_B 均 contradicted；下一包挂 gate/`0x388100`/`0x381D90`。
2. **H-B：W20A S98∈{3,4,5} 或 S98==7 >0 且 `w20_nz=0`** → `H_B_98_3_BUT_W20_ZERO`；读 `codes` 的 top killer：
   - `P_RING_ZERO`（`pzero_ring_n` / 站6 `s678_pzero_n`）→ P commit/`0x37DE40` 链（不可 poke）；
   - `SIXFB_KILL`（`sixfb1_n`）→ `0x34F690`/`0x7BB9E0`；
   - `D4_KILL`（`d4nz_n`）→ 仅当 `w27!=0`（AA0==8&&D9C==0&&rate>30；本包未采，需只读确认）；
   - `DUP_KILL`（`dup_n`）→ P+0xAC==f40（P 冻结）；
   - `S20_3_98_7_KILL`（`s98_h7` 与 `s20_3_n` 都高）→ `0x3895E0`/`0x384020`。
3. **H-A：W20A S98 全 2（`s98_3to5=0`、`s98_h7=0`）且 `w20_nz=0`** → `H_A_98_NOT_3`；`s1b4 ret1>>ret0` 应主导；按 last 输入给原因：
   - `F60_BLOCK_PZERO`（P_obj=0，0x388F60 直接返 1）；
   - `F60_BLOCK_A4`（A4==1 或 >9；允许集 {0,2..9}）；
   - `F60_BLOCK_BF_C110`（D64==0 且 83C110==0 且 BF≠P+0x74）；
   - `F60_BLOCK_BF_D64`（D64!=0 且 BF≠P+0x74）；
   - `F60_REASON_UNCLEAR`/`F60_INPUTS_INCONSISTENT`（若 D64==0&&83C110!=0 本应自动允许，查并发/快照/A4/P_obj）。
4. **rearm**：`a200_n`、`rearm_per_call`、`REARM_38EFFC`（0x38EFF8/6F0==2 源）/`REARM_3342F4`/`REARM_OTHER`/`REARM_HIGH`；与 H-A BF 失配联合看（SDM18 补丁使 6F0=2 增多，若该路径活跃会反复 BF+1、98 清 0）。
5. **新 98 写值**：H-A 预期 `S98_WRITE_2_DOM`；H-B 预期 `S98_WRITE_3_DOM`（或 4/5）；若 W20A 全 2 但 `s0c0 h3/4/5>0`，read 提示 FSM#2/pathB 在 W20A 之后写。

### 3.1 30p 正对照预期（可选；建议单独冷启动，不装 SDM18）
- `s390_n ≈ 445`（100..1500）、`w0=1` 主导、S98_in 以 3/4/5 为主。
- W20A `n≈445`、`w20_nz≈440`（≥50% n）、S98 3/4/5 ≥30% n → `W20_PASSES_30P + 30P_CONTROL_OK`。
- `s1b4`：`ret0_n>0`（30p 入口 98 多数 3/4/5，`0x388F60` 调用少，不要求 s1b4_n 与 s390_n 同量级）。
- `s0c0`：h3 主导（新 98 写 3）；`s678 pzero_n` 低；`a200` 作 rearm 对照。
- 不满足 → `30P_CONTROL_UNEXPECTED`（记录 n/比例/ret0/s0c0 h3），60p 结论降级。

### 3.2 60p（SDM18 补丁）预期
- 当前状态：`s390_n≈1449`、W20A `n≈1449`、`w20_nz=0`、`0x388100 gate=0`。
- H-A：S98 直方图全 2；`s1b4_n≈2×s390_n≈2900`、`ret1` 主导；原因看 `P_obj/A4/D64/83C110/BF vs P+0x74`；rearm 看 LR 桶（`0x38EFFC` vs `0x3342F4`）。
- H-B：S98 3/4/5>0 且 w20=0；看 P_ring/6FB/D4/dup/98==7&S20==3 计数。
- w20_nz>0：w20 已通；下一步另包挂 gate/消费。

## 4. 上机命令（60p 主流程；冷启动；单批；不写 NAND；禁 PLAY+半快门；异常拔电池）

> 顺序：**拔电池冷启动 → G1 装桩 → 361 A/B → T0 → A0 → SDM18+0x8E → mini3 单批 → 触发 min3 → 电源周期（不拔电池）→ 录 60p → 电源周期 → 服务模式 → 读**。
> 每个 `--apply` 包：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；361/T0/A0/SDM18/探针写在同一 boot 内完成（拔电池会清 DRAM/写桩，必须重做）。
> min3 的触发：`stage_v95mini3 --apply --batch a --wait-done 60` 等 `DONE=0x5A5AA5A5 STATUS=0 APPLIED=7` 并回读 cave/6 站点=pkg；随后**电源周期（不拔电池）**进普通模式录制。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动
# 1) G1 装 EL3 写桩（RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin

# 2) 361 A/B（批 A=4 desc；批 B=t0_46；每批 ARM→快门/短录→DONE/APPLIED）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门（4 desc；T0[46]=10、T0[42]=18）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0（SDM10 area 3×u16）
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E 0→1（1 desc/1 B；PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A

# 6) mini3 单批（7 desc / NEW=880B / cave=856B）
cd work/s9port/probe/v95mini3
$PY stage_v95mini3.py --plan-only
$PY stage_v95mini3.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   说明：A+B+T0（无 361 批 D）通常 t0_63=0xFFFF ⇒ 必须 --allow-baseline-mismatch；
#         若已装到 t0_63=10 可去掉；--allow-stale 仅安装验证用，正常录制不要加。
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=7；cave=pkg；6 站点全 pkg。

# 7) 触发 min3 后：电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p
#    AF-C 不半按 + 目标动 / F1.8 / 10 s（r5/r6B 同姿势）→ 停止
# 8) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读
$PY read_v95mini3.py --apply --mode 60p --out <workdir>/work/round11/mini3_read_60p.json
```

### 30p 正对照（可选）
```bash
# 拔电池冷启动 → G1 → 361 A/B → T0 → A0（不装 SDM18）
# → mini3 stage/ARM/快门（同 60p 第 6 步）→ 电源周期 → 普通模式 FULL 16:9 29.97p 录 10 s
# → 电源周期 → 服务模式 →
cd work/s9port/probe/v95mini3
$PY read_v95mini3.py --apply --mode 30p --out <workdir>/work/round11/mini3_read_30p.json
```
- 同 boot 先 30p 后 60p（不推荐）：60p 为累计；read 不做自动相减，请各自冷启动或手工相减。
- 回滚：拔电池/完全断电冷启动；不写 NAND/loader1/program#0/compress_pr；异常（黑屏/掉线/USB 超时）立即拔电池。

## 5. 风险 / 回滚 / 判读注意

1. **同 cave 0x2900 互斥**：v95mini/r6b/r6a/r5/r4/v94a live 一律拒绝（不恢复）；必须拔电池冷启动。旧洞非零默认拒绝（`--allow-stale` 仅安装验证）。
2. **NEW=880 B / 7 desc**：> SOP 512 B 建议，但 r6B 已实测 892 B/8 desc 可行；小包、一次 ARM→快门、回读校验、读 DONE 再电源周期。
3. **cave 856 B > 600 B**：6 站 + 必需直方图/计数的取舍；见 README §三 裁剪清单（AA0/D9C/rate、CA6/A0/P_B0、W20A D64/C110 逐次计数等未采）。
4. **D4 门**：`D4_KILL` 仅在 w27!=0 时成立；本包未采 AA0/D9C/rate；若报 D4_KILL 先服务模式只读 `0x4_172BCE80/0x4_172BD17C/0x4_15C209A6`，不要直接 poke D9C/rate。
5. **非原子 RMW**：丢更新 warning；判读用相对量级/分布，勿把个位差当因果。
6. **A4=1 上游未采**：CA6/A0/P+0xB0 需下一包或服务模式只读；不要直接写 B drive_info。
7. **单变量 poke 顺序（仅当 mini3 坐实后）**：P2 `status+0xB4←0`（绕过 0x388F60 全部子条件）或 P1 `status+0x98←3`（区分 98 卡 vs 持续杀门）；BF←P+0x74/P4 D64 需条件；均先读原值、写后回读、异常拔电池；不写 NAND。
8. **授权/治理**：本包离线构建未连相机；真机操作按 SOP + 用户授权；不运行 `--apply` 于本次离线交付。

## 6. 交付与复跑

- 探针：`work/s9port/probe/v95mini3/`（build/stage/read/unicorn/stage_sim/README/NOTES/SELFTEST + samples）。
- 本文件：`work/round11/mini3_plan.md`。
- 离线复跑：
```bash
cd work/s9port/probe/v95mini3
../../../../.venv-mac/bin/python build_v95mini3.py
../../../../.venv-mac/bin/python unicorn_test.py
../../../../.venv-mac/bin/python read_v95mini3.py --self-test
../../../../.venv-mac/bin/python stage_v95mini3.py --offline-final
../../../../.venv-mac/bin/python stage_sim_test.py
```
- 验收：**105 PASS / 0 FAIL**（`SELFTEST_v95mini3.txt`）。
