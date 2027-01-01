# round11 · v9.5-pb 上机计划：PBLM producer 门控一枪定门（60p 组 + 30p 组）

> 2026-12-16｜配套包：`work/s9port/probe/v95pb/`（`README_v95pb.md` / `NOTES.md` / `SELFTEST_v95pb.txt`）。
> 依据：u202 `payload_producer.md`（§2 逐指令、§4.4 EEP 阈值、§6 根因）、v95pd4 读数（`pd4_read_60p_rec.json` = `60P_PD4_A_SOURCE_SPARSE`）。
> 全程只读 DRAM；无 NAND 写；无 MMIO；**异常立即拔电池**；**禁 PLAY+半快门**。

## 0. 一句话目标与 4 个待定项

v95pd4 已把 60p 位表空/plane2 稀定到 `60P_PD4_A_SOURCE_SPARSE`（两块 plane2 均 SPARSE、位表 EMPTY；flag0/1=1、recval0=0/recval1=2、ROI=41×19）。
u202 把根因收到 `0x714820` 的 PBLM 元素循环门控：**plane2 默认 0，只有 `0x714BC8`（路径 A）/ `0x714C28`（路径 B）置 1**。
pb 用 12 站点两批 A/B 在**门控发生处**直接读：

| # | 待定 | 一枪判据（洞字段） |
|---|---|---|
| 1 | **EEP 阈值门不满足**（范围门 `w13<[x1+8]<w14`（**state0 7/25**；state1..6 9/23）、w27、w16 vs 150、`[x1+0xe]/0xa`、`[x1+0xc]/0x10`） | `nvrange==0` / `nw27fail==nvrange` / `nbcond==0 && nbb8>0 && nb7c==0`；配 `x4[0x00..0x20]`（V27 值）+ 元素 `u16` 样本 + `v8max/nvlow` |
| 2 | **`x4[0x24]` 或 delta 门 `(([x1+8]−0xe)&0xFFFF)>4` 不满足**（路径 B 前置；范围门内只拦 v8∈[14,18]，v8≤13 下溢通过） | `npatA==0 && npatB==0 && nbcond==0`：`x4[0x24]==0` → `B_COND_X424_ZERO`；`x4[0x24]!=0 && nb7c>0` → `B_COND_DELTA`（v8 在 14..18 才归此结论） |
| 3 | **W_raw/H_raw 偏差** | `W_raw∉{41,45}` 或 `H_raw!=76`（GUARD 的 `wraw/hraw` 从洞读；W_raw=45 是 u207 的推断、丢边列不算偏差；GEO 的 `geo_a/geo_b/geo_cnt`） |
| 4 | **分支根本没到**（0x714BC8/0x714C28 计数 0） | `npatA+npatB==0`（并看 `nbcond` 与端点）；更上游 `geo_n/gn==0` → NEVER_REACHED / GEO_MISMATCH |

## 1. 探针速览（站点/字节/哈希）

- **版本**：`v9.5-pb` / `v95pb`；**probe_hash** `9e3a183efae1e2fcb1d299bbffb571562b87793c2bda83d4d9b88023ba2a5441`。
- **cave**：`0x2900..0x2C68`（limit 872 B）；code 868 B + pad 4 = **872/872 B**；
  code sha256 `2f2fe92962ec9117d8903143d95ade5b8cc480f97d2ade5c1f12bcecf4bf1e47`；payload sha256 `2a074c4293792391fd2ddf389da62224f6a72898ac3fbc0d5261b341c49641d3`。
- **洞**：`0x17800..0x17A00`（PA `0x4_1A017800`；512 B；**96 字段**）。
- **批 A（8 desc，NEW=900 B，DESC=128 B）**：`cave` + **GEO 0x713B54 / GUARD 0x7149B0 / ELEM 0x714A70 / BE0 0x714BE0 / PATA 0x714BC8 / PATB 0x714C28 / FAIL1 0x714BB8**。
- **批 B（5 desc，NEW=20 B，DESC=80 B）**：**FAIL2 0x714C2C / VALID 0x714B7C / Y1 0x389AF0 / SCORE 0x380CE0 / GATE 0x382148**（依赖批 A cave）。
- **哈希（build JSON 为准）**：
  - A NEW `fb99c02882899bb8045aa20450f6a20793f7d5a2b13a9c21f5587f674095dbd6`；A DESC `1c07544f7061798b92daf19022ab4fbfee7f2a3c88e8c0bf99445c595ac91a96`；
  - B NEW `6927908ed1e76cc82c72aca163a764b478f86b771c5d6ccbad473c7b7be82b8d`；B DESC `ea079dcb5aa54ad4d5eaaffe5f2d56d50ce3028a449b033794660475e1a486a5`。
- **验收**（u218 读侧修订后）：build 审计 OK / Unicorn 45 / read self-test 36 / stage offline 31 / stage_sim 22 = **134 PASS / 0 FAIL**（`SELFTEST_v95pb.txt`）。
- **站点字（LE）**：geo `6bbbe317` / guard `e3b7e317` / elem `d9b7e317` / be0 `adb7e317` / patA `bdb7e317` / patB `afb7e317` / fail1 `d5b7e317` / fail2 `c2b7e317` / valid `f8b7e317` / y1 `25e4f117` / score `c007f217` / gate `b902f217`。
  → 回读：`cave PA 0x4_1CA38900` 起 872 B = `cave_v95pb_merged.bin`；12 站 hook 字见 `README_v95pb.md §二`。

**洞内核心字段（read `fields`）**：
`gn_0/1`、`wraw_0/1`、`hraw_0/1`、`cnt_0/1`；`x4_0_00..x4_0_2c`、`x4_1_00..x4_1_2c`（`x4_X_24` byte0/1/2 = 0x24/0x25/0x26）；`nelem_*`、`nvrange_*`、`nvlow_*`、`v8max_*`、`nw27fail_*`、`nbcond_*`、`npatA_*`、`npatB_*`、`nbb8_*`、`nc2c_*`、`nb7c_*`；`elem_0_00..elem_0_14`、`elem_1_00..elem_1_14`（12×u16）、`x1_0/1`；`cam2f4f`、`camcc4`、`pb0`、`geo_n`、`geo_cnt`、`geo_a`、`geo_b`；`y1_n`、`sa8`、`sac`、`s74`、`sb0`、`sd0`、`sa4`、`sa0`；`score_last`、`thr_last`、`pass`、`fail`、`arg10`；`code0..code7`。

## 2. 离线核实（先读，决定判读）

1. `$PY read_v95pb.py --self-test` 与 `$PY stage_v95pb.py --offline-final`：应各全 PASS（`SELFTEST_v95pb.txt`）。
2. `$PY stage_v95pb.py --plan-only`：确认 批 A 8 desc（NEW 900 B）/ 批 B 5 desc（NEW 20 B）、sites 列表。
3. u207 的静态阈值口径（**V27 EEP 已复核；read 只报数值不硬判，以实测 x4 为准**）：
   - 范围门 `w13 < [x1+8] < w14`：**state0 两 face 7/25**（0x5C4C/4D、0x5C52/53）；state∈1..6 两 face 9/23（0x5C58/59、0x5C5A/B）；
   - w27 `x4[8]`：60p face0 0（recval0=0）、face1 1；30p face0 1；门 `w27 <= [x1+0x12]`；
   - 中间门：`[x1+4]` vs `x4[0x1c]/[0x20]`（**V27 f0 1056/1056、f1 985/1075**；5CCE/D0=1056/0、5CD4/D6=1030/45）；`w16` vs `x4[0x10]=150` 与 **`x4[0x18]=150`**（V27 两支同阈 ⇒ w16>150；旧 0x18=1 作废）；`[x1+0xa]`/`[x1+0xe]`、`[x1+0xc]`/`[x1+0x10]`；`w16 = [x1]*x4[0x14]/[x1+2]`（x4[0x14]=100）；
   - 路径 B 前置：`x4[0x24]`（应 1）、delta 门 `(([x1+8]−0xe)&0xFFFF)>4`（`0x714b4c..0x714b60`）⇒ **范围门内只有 v8∈[14,18] 被拦**（v8≤13 下溢也 >4 → 通过；正确说法 `v8∉[14,18]` 才进 B）；`x4[0x25]`=0（w11）、`x4[0x26]`=0（路径 A）。
4. 判定式（read 自动）：`nvhigh = nelem-nvrange-nvlow`；`w27pass = nvrange-nw27fail`；`npat=npatA+npatB`；
   **`epsum = nbb8+nb7c+npatA+npatB`**（**不含 `nc2c`**：0x714C2C 是 0x714C28 的 fallthrough，`npatB==nc2c` 同事件；旧式再加 `nc2c` = patB 双算 → 有命中时 `resid == −npatB` → 假 `ACCOUNT_GAP`）；`resid = w27pass − epsum`。`x4[0x25]==0` 时 **resid 应为 0**（否则 `ACCOUNT_GAP` = RMW 丢计数/未计端点）。read 另输出 `nc2c_eq_npatB`；`nc2c!=npatB` → warning + `NC2C_NE_PATB`。
   **分裂顺序**：`nelem → nvrange → nw27fail → nbcond → npatB`（§4.2）。
5. **W_raw 从洞读**：`41`（旧口径）/`45`（u207 §5.4 推断，丢边列 0/1/43/44 + 2 列错位）都属已知自洽值 → `W_H_DEVIATION` 只在 `W_raw∉{41,45}` 或 `H_raw!=76` 时触发；read 另给 `WRAW_41/WRAW_45/WRAW_OTHER` 与 45 的丢边列 warning（不算偏差）。

## 3. 上机分组与命令

> **60p 组**：拔电池冷启动 → G1 装 EL3 写桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 @0x37DCE8 → NOP-2 @0x38969C → **pb 批 A → 批 B**。
> **30p 组**：拔电池冷启动 → G1 → 361 A/B → T0 → A0（**不装** SDM18/NOP-1/NOP-2）→ **pb 批 A → 批 B**。
> 每个 `--apply` 包：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同一 boot 内完成；拔电池清 DRAM cave/hooks/洞/写桩。

### 3.1 公共准备（每组各自冷启动）

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（本包与 v95pd4/v95pd3/... 同 cave 0x2900 互斥）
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
cd work/s9port/probe/v95pb
PY=../../../../.venv-mac/bin/python
$PY stage_v95pb.py --plan-only

# 批 A（cave+GEO/GUARD/ELEM/BE0/PATA/PATB/FAIL1；8 desc；NEW=900 B）
$PY stage_v95pb.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=8；cave=pkg；geo/guard/elem/be0/patA/patB/fail1=pkg；
#         fail2/valid/y1/score/gate=stock；新洞预读全 0。
# 批 B（FAIL2/VALID/Y1/SCORE/GATE；5 desc；NEW=20 B；依赖批 A）
$PY stage_v95pb.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=5；12 站点 + cave 均 pkg。
```

- 回读：cave PA `0x4_1CA38900` 起 872 B = `cave_v95pb_merged.bin`；12 站 hook 字见 §1。
- **A+B+T0 常 `t0_63=0xFFFF` ⇒ 需 `--allow-baseline-mismatch`**；正常录制不要 `--allow-stale`（批 A 新洞必须全 0）。
- 与 v95pd4 同址的只有 **Y1 0x389AF0 / SCORE 0x380CE0 / GATE 0x382148**（hook 字不同）；其余 9 站为新址。
- 旧包 live → stage 门禁拒绝（`v95pd4/v95pd3/…/v94a` 17 包）；**必须拔电池冷启动**。

### 3.3 60p 组

```
电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：不预览；AF-C 不半按、目标动、F1.8；录 10 s → 停止
电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读
```

```bash
$PY read_v95pb.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/pb_read_60p_rec.json
# 默认只读洞+cave（约 350 次 0x48）；无 --anchors。
```

### 3.4 30p 组（正对照；单独冷启动）

```
拔电池冷启动 → G1 → 361 A/B → T0 → A0 → 批 A → 批 B → 电源周期
普通模式 FULL 16:9 29.97p：预览 AF-C 10 s + 录 10 s → 停止 → 电源周期 → 服务模式
```

```bash
$PY stage_v95pb.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95pb.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
$PY read_v95pb.py --apply --mode 30p \
  --out <workdir>/work/round11/pb_read_30p.json
```

### 3.5 录后/异常检查

- 每轮读后先看 JSON `cave.installed` 是否 true（false → `PROBE_BLIND`）、`warnings`、`verdict.codes`。
- 装完、录前：若 `read` 出现 `NO_HOOKS_HIT` → 未触发；若 `60P_PB_NEVER_REACHED` + `geo_n=0` → 0x713B54 没到（上游 PBLM）。
- 异常（黑屏/掉线/震动/USB 超时）**立即拔电池**；不重试写桩；一次只改一个变量。

## 4. 判读速查（先看 `verdict.conclusion/codes/reasons/next` 与 `[BAR]/[ELEM]/[BRANCH]`）

### 4.1 先核对探针有效性

1. `cave.installed`=true 且 `verdict.conclusion != PROBE_BLIND`；`cave` 读回=本包。
2. `warnings` 无 `ACCOUNT_GAP`（resid!=0，**epsum 不含 nc2c**）、无 `GEO_COUNT_MISMATCH`、无 `W_H_DEVIATION`（除结论本身是它）、无 `nc2c!=npatB`（同事件应恒等；`NC2C_NE_PATB` 出现即计数丢/时点异常）。
3. `gn` 与 `nelem`：正常 `gn_0+gn_1` ≈ BLK 次数×2（pd4 708 → ~1416）；若 gn>>0 而 nelem=0 → `count==0` 或 `0x714a38 cbz` 短路。
4. `x4` 快照：`x4_0_24` 的 b24/b25/b26 应为 **1/0/0**（face0），`x4_1_*` 同样；V27 值：state0 范围 7/25、x4[0x18]=150、[0x1c]/[0x20]=f0 1056/1056、f1 985/1075；看 §2 的 EEP 映射。
5. `geo_n>0` 时 `geo_cnt == geo_a*geo_b`（否则 `GEO_MISMATCH`，0x714820 不会被调用）。

### 4.2 结论表（read 自动给 `conclusion`；30p 前缀 `30P_`）

**分裂顺序（逐层缩小，不跳步）**：`nelem` →（范围门）`nvrange`（失败去向 `nvlow`/`nvhigh`）→（w27 门）`nw27fail` →（x4[0x24] + delta 门）`nbcond` →（t 内层）`npatB`。`npatB` 命中时 `nc2c` 同值（同事件，不是独立失败数）；`nbcond>0 且 npatB==0` 的没命中去向是 `nbb8/nb7c`（0x714B6C），**不是 `nc2c`**。`x4[0x24]==0` 看 `B_COND_X424_ZERO`；`nbcond==0` 时再用 `nb7c`/`nbb8` 分 `B_COND_DELTA`/`EEP_GATE_MID`。

| conclusion | 触发 | 含义 / 下一步 |
|---|---|---|
| `PROBE_BLIND` | cave 读回≠本包 | 半装/旧包/未装 → 冷启动重装 |
| `NO_HOOKS_HIT` | 洞全 0 | 未装/未触发 → 回读 cave+hook；确认录制前 0x714820 跑过 |
| `60P_PB_NEVER_REACHED` | `geo_n==0 && gn==0`（或 geo_n>0 但 gn==0） | 0x713B54 / 0x714820 未到：查 GEO n、`count==W*H` 门、0x713580 PBLM 两趟/错误码/job→DTQ 链；**不是阈值门问题** |
| `60P_PB_GEO_MISMATCH` | geo_n>0 且 `geo_cnt != geo_a*geo_b` | `0x713B68 count==W*H` 门失败 → 0x714820 不会被调用；查 W/H/count 来源 |
| `60P_PB_W_H_DEVIATION` | face0/1 `W_raw∉{41,45}` 或 `H_raw!=76` | **W_raw 从洞读，不假设 41**：45=u207 §5.4 推断（丢边列 0/1/43/44、2 列错位，不算偏差；`WRAW_45`），41=旧口径（`WRAW_41`）；H=52→13 行；查 PBLM 几何/job 与 T0/A0 S9 折中参数 |
| `60P_PB_RANGE_GATE` | `nelem>0 && nvrange==0` | **范围门全失败**：`nvlow` vs `nvhigh` + `v8max` + elem `u16[4]=[x1+8]` vs `x4[0]/[4]`（**state0 两 face 7/25**；state1..6 9/23；以 x4 实测为准） |
| `60P_PB_W27_GATE` | `nvrange>0 && nw27fail==nvrange` | **w27 门全失败**：`w27 > [x1+0x12]`；看 `x4[8]`（face0 0 / face1 1）与 elem `u16[9]=[x1+0x12]` |
| `60P_PB_B_COND_X424_ZERO` | `npat==0 && nbcond==0 && x4[0x24]==0` | **x4[0x24]==0**（0x37B240 应恒写 1）→ 路径 B 前置门死：查 0x37B240 写 face 记录/时点 |
| `60P_PB_B_COND_DELTA` | `npat==0 && nbcond==0 && x4[0x24]!=0 && nb7c>0` | **delta 门 `(([x1+8]−0xe)&0xFFFF)>4` 未过**：范围门内**只有 v8∈[14,18] 被拦**（v8≤13 下溢也通过 ⇒ 正确说法 `v8∉[14,18]` 才进 path B）；看 elem `u16[4]` 是否落在 14..18；元素走 0x714b64→valid |
| `60P_PB_EEP_GATE_MID` | `npat==0 && nbcond==0 && x4[0x24]!=0 && nb7c==0 && nbb8>0` | **中间 EEP 阈值门**（nbb8 主导）：用 elem 样本 + x4 阈值逐门算（`[x1+4]` vs `0x1c/0x20`（V27 f0 1056/1056、f1 985/1075）；w16 vs `0x10=150` 与 **`0x18=150`**（V27 两支同阈 ⇒ w16>150；旧 0x18=1 作废）；`[x1+0xe]/0xa`；`[x1+0xc]/0x10`） |
| `60P_PB_B_INNER` | `npat==0 && nbcond>0` | 已进 0x714BE0（B 条件过）但 `npatB==0`：**t 内层（v10>t∨vE>t）全失败 → 去向 0x714B6C**，看 `nbb8/nb7c`（`nc2c` 与 npatB 同事件、不是失败数）、elem `[x1],[x1+2],[x1+0xc],[x1+0x10]`、w16 内层阈值 |
| `60P_PB_BRANCH_HIT` | `npatA+npatB>0` | **0x714BC8/0x714C28 有命中**：门不是全死；看命中率 vs nelem、`npatA` vs `npatB`、以及下游 0x379AE0 stage C/ROI/位表（pd4 线） |
| `60P_PB_MIXED` | 未落入上述（nelem==0 等） | 按 `[ELEM]/[BRANCH]/[X4]/[STATE]` 逐项对照本节 |

### 4.3 对账与 warnings 处理

- `ACCOUNT_GAP`（resid != 0）：
  - 先看 `x4[0x25] != 0` → **w11 捷径**（0x714B88 `plane0=w15` 直接有效、跳过全部门）——本包未计 `nb88`，这是已知缺口（read 会另给 w11 warning）；
  - `x4[0x25]==0` 仍 resid≠0 → RMW 丢计数或存在未计端点（排查：`nvrange−nw27fail` vs **`nbb8+nb7c+npatA+npatB`** 差值比例；**`nc2c` 不再计入**）。
  - **先排除旧式双算假警**：`npatB==nc2c` 是同一事件（0x714C28→0x714C2C fallthrough）。旧 `epsum=…+npatB+nc2c` 会在 `npatB>0` 时给出 `resid == −npatB` → 假 `ACCOUNT_GAP`。u218 起 `epsum` 已去 `nc2c`，`ACCOUNT_OK` 判据同步；若还看到 `resid == −npatB`，那是用了旧 read（或旧 JSON），不是 RMW 丢数。
  - `nc2c!=npatB`：同事件应恒等 → 先查计数丢/站点时点异常（`NC2C_NE_PATB` warning），不是独立门。
- `GEO_MISMATCH` → 若 `cnt==0` 或 W/H=0 看 PBLM 两趟是否产出；`geo_a` vs `wraw` 不等时有 warning（`+0x1944` 可能不是 W；`count==a*b` 判断不受影响）。
- `bit2=1 & S+A0!=0`：`0x37BD40` 在 bit2=1 时直接返回 0 → `recval0` 应 0（与 pd4 一致即可）；`bit2=0 & S+A0=0` → desc[0][+4]=0 → recval0=0。
- `S+A4` vs `P_cur+0xB0`：应一致（`S+A4=(P_cur+0xB0!=0)`）；不一致提示 WCA6/时序。
- `y1_n=0`：route-A 帧没走 0x389AF0 → Y1 对账值可能为 0（不一定是问题；pd4 有 39）。
- GATE 总数 vs `pass+fail` 只作提示（不同门/不同调用次，不是硬错）。

### 4.4 60p / 30p 并排对照（回填用）

| 期望 | 60p（pd4 已知） | 30p（正对照预期） |
|---|---|---|
| `arg10` | 1（pd4） | 1（评 block1） |
| `S+A4`/`pb0` | 1 / 0x4（pd4） | 1 / 非 0 |
| `camcc4` | 4 | 0 |
| `recval0` 判因 | 0：bit2=1 或 S+A0=0（pb 直读） | 非 0 ⇒ bit2=0 且 S+A0∈1..9 |
| `x4[8]`/w27 | face0 0、face1 1 | 同（face0 recval0≠0 → w27=1） |
| `npatA/npatB` | **待测** | **待测**（看门是否也稀/是否仍稀） |
| `nbcond`/`nbb8`/`nb7c`（`nc2c`≡`npatB`） | 待测 | 待测 |
| `W_raw`（洞读） | 45（u207 推断）或 41 都可能；45→丢边列 | 同左 |
| `S74` | pd4 sentinel（`0xFF800000`） | 相关轮：IN_RANGE/LOW/HIGH |

## 5. 风险 / 安全（为什么安全）

1. **cave 0x2900 互斥**（v95pd4/v95pd3/…/v94a）：旧包 live 由 stage 门禁拒绝 → **必须拔电池冷启动**；本包不内嵌旧包 restore。
2. **cave 872/872 B（余 0）**：任何加字段需先腾字节；L96 0x2C68 不碰。
3. **只读**：无 MMIO 读；无 NAND 写；只有洞 PA `0x4_1A017800` 被写（+stock 栈重放），由 EL3 写桩写 DRAM。
4. **站点安全**：12 处各 1 条 `B`（cave 在 stock 零区 0x2900 断言）；审计 `sp写 0 / 标志写 0 / site clobber live 0 / flags-dead 12 / footprint ok`；Unicorn 45 项（含动态写检查）；body 无 `bl/blr/br/ret`。
5. **x22** 仅 0x714ae4 之后用（stock 已存 `[sp+0x18]`、各出口恢复）；0x714ae4 之前不用。
6. **异常**：黑屏/掉线/震动/USB 超时 → **立即拔电池**；回滚=拔电池/完全断电冷启动；不写持久存储。
7. **禁 PLAY+半快门**；不刷机、不写 NAND。
8. **30p 组单独冷启动**（不装 SDM18/NOP-1/NOP-2）。

## 6. 边界（诚实声明）

- 全程离线设计/构建；**未 live 读**：x4 值、元素值、W/H、cam 状态、分支计数（全部等上机）。
- x4↔EEP 阈值映射来自 u202 §4.4 + **u207 §3 更正（V27 已复核：5CCE/D0=1056/0、5CD4/D6=1030/45、x4[0x18]=150、state0 7/25）** → read 只报数值+出处。
- 元素样本是**末样本**（1/face，0x18 B）；x1 只存低 32 位；中间门不逐门计数；w11 捷径未计；`x4[0x26]` 路径 A alt 支未单列（看 `npatA` 与 x4 快照）。
- 30p 只作正对照（无预置"OK"阈值）。
- 本包是读数工具；不预设根因；sample 为合成场景（只验判读树）。

## 7. 交付与回填（跑完填）

- 产物：`work/round11/pb_read_60p_rec.json`、`pb_read_30p.json`；stage 输出（`stage_v95pb.py --out ...` 可选）。
- 回填要点（供 u2xx 报告）：
  1) `verdict.conclusion/codes`；2) `gn/nelem/nvrange/nvlow/nvhigh/nw27fail/v8max`；3) `nbcond/npatA/npatB/nbb8/nc2c/nb7c/epsum/resid/nc2c_eq_npatB`；
  4) `x4`（`x4_0_*` 首行 + `b24/b25/b26`）；5) `elem` 12×u16（两 face）+ `x1`；6) `wraw/hraw/cnt` + `geo_*`；7) `cam2f4f(bit2)/camcc4/pb0/sa0/sa4`；8) Y1/SCORE/GATE；9) `warnings`；10) 结论：是 EEP 阈值门 / x4[0x24]&delta / W-H / 分支未到 / BRANCH_HIT（+ 下一步）。

*本文件只写 `work/round11/pb_probe_plan.md`；未改其它已有文件；未连相机、未跑 stage/apply、未写 NAND。*
