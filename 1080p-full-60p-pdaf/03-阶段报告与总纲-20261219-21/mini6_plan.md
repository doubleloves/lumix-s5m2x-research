# mini6（v9.5-mini6 / v95mini6）上机与判读计划（NOP 后 W20A nz=1：H-A / H-B / H-C 最小验证）

> 2026-12-15｜**离线构建完成，未连相机、未安装、未写 NAND**。探针目录 `work/s9port/probe/v95mini6/`；本文是上机命令、判读与风险的单一入口。
> 依据：`nop_w20_timing.md`（u142，主）、`h5_fix_design.md`（u141）、`mini5_read_60p_clean.json` / `mini5_read_60p_nop.json`、`r5r60_sdm18.json` / `r5r60_sdm18_nop.json`、`h3_shadow_60p.md`(u139)、`s98_w20_60p.md`(u134)、`w20_60p_gate.md`(u133)；探针细节见 `work/s9port/probe/v95mini6/README_v95mini6.md`、`NOTES.md`、`SELFTEST_v95mini6.txt`。

## 0. 一页纸结论

- 目标：真机 `SDM18+0x8E=1 + NOP@0x37DCE8 + r5` 60p 一段得到 `W20A total=995 nz=1`、`GATE ent=1`、`S98=2`，而 mini5 同配置 `0x37DE40 valid=880`。本包用 6 站一次分死：
  - **H-C**：NOP 未在取指路径生效（V3 ≈ att−dedup_skip、V4 hit≈0、V1 P_ring 仍多数 0）；
  - **H-A**（首选）：NOP 生效、`P_ring` 多数非零，但 **S98 落到 2 自锁**（`T[2].b5=0`；V6 `0x388F60` ret1 主导）；
  - **H-B**（次选）：NOP 生效、`P_ring` 多数非零，但 **`0x389B18` 把 f40 锁到 P+0xAC**，`0x389684 dup` 门持续清 w20（V5 f40 写 >0 + V2 dup 高）；
  - **正常**：V2 S98 3/4/5 多、w20 nz 高 → `W20_PASSES`。
- 6 站点、单批 7 desc（cave + 6 site）、cave **868 B code / 872 B payload**（limit 872 B，0 余量）、洞 `0x17800..0x17A00`（全 8 行，71 字段）、NEW=896 B、DESC=112 B、probe_hash `ddd90e17…9caebe`。
- 站点：**V1 `0x389678`**（P_ring 门计数）、**V2 `0x389860`**（W20A-ext：S98 直方图/pzero_ring/dup/6fb1/w20/w21/首末）、**V3 `0x37DCEC`**（NOP 后 commit 体执行计数，NOP 正对照）、**V4 `0x37DEB0`**（hit/invalid + caller 分桶 0x38953C vs 0x38A064）、**V5 `0x389B18`**（f40 写次数/D4/首末）、**V6 `0x3891B4`**（`0x388F60` ret0/ret1/reto + last 输入）。
- **一处笔误更正**：u142 任务里“`0x37DD78`（f40 写）”不成立——`0x37DD78` 是 **dedup 写**（commit 成功）；f40 写是 **`0x389B18`**（本包 V5）。本包 V3 选 `0x37DCEC`，`0x37DD78/0x37DDF8` 成功提交计数留待下一包（见 NOTES §2.3）。
- 离线验收：build OK + Unicorn **29** + read self-test **22** + stage offline **21** + stage_sim **28** = **100 PASS / 0 FAIL**（`SELFTEST_v95mini6.txt`）。
- 未采/下一包：`0x37DCD0`/`0x37DD78`/`0x37DDF8`（att/dedup_skip/成功提交直计）、`0x37D7F4` 键漂移、`0x37DC50` 快照、`0x389908` D4 写序列、`cam+0x706`/`S20`/`P+0x74` 联合门、哨兵路 `0x389AC0`。

## 1. 版本 / 哈希 / 字节（v9.5-mini6）

| 项 | 值 |
|---|---|
| version / rev | `v9.5-mini6` / `v95mini6` |
| probe_hash | `ddd90e17c77889055df0da7d4c65bf31715f7ddd3c482db9d71581d26c9caebe` |
| cave code / payload sha256 | `ba3f97463800d402f4c5d4adccd6287d6b4b1a84fb4f2d813864ed78a000fe51`（868 B）/ `a674535c6fa35ddb9154afef57f9b61bc37e795c990734f638d9e72b53902337`（872 B，pad 4） |
| NEW / DESC / EXP_STOCK sha256 | `41a61653d9ce1eda3278c32adc1e943238a09edc332be440056efaa78a0b873d` / `a37a896a4bf3f0dc39a05f745d8f9335d53118f7157173511af56222c8686f1c` / `354cbfa93ee82c65bc1c6f2f873d69c51b0c3e6ed9ae4cd1da1c163ea03938bb` |
| cave / 洞 | `0x2900..0x2C68`（868 B code / 872 B payload；limit 872 B）；洞 `0x17800..0x17A00`（全 8 行；71 字段） |
| 批次 | 单批 A：7 desc（cave + 6 site）/ NEW=896 B / DESC=112 B |
| 审计 | 205 body 指令；sp 写 0；标志写 0；site clobber live 0；flags-dead 6/6；洞足迹 8 行全部 `dc civac`+`dsb ish` |
| Unicorn / read / stage offline / stage_sim | **29 / 22 / 21 / 28** = **100 PASS / 0 FAIL** |

## 2. 6 站点与字段（file → VA=file+0x1_1CA36000 → PA=VA+0x3_00000000）

| # | 站点/file | PA | stock → next | hook word（LE） | 关键字段 | 用途 |
|---|---|---|---|---|---|---|
| **V1** | `0x389678` | `0x4_1CDBF678` | `cmp x0,#0` → `0x38967C` | `0x17f1e4a2`（`a2e4f117`） | `v1_n`、`v1_pzero_n`、`v1_last_pring` | **P_ring 是否多数非零**（`nonzero=v1_n−pzero`）；重放 cmp 保 `csel` 语义 |
| **V2** | `0x389860` | `0x4_1CDBF860` | `str w0,[x1,#0x44]` → `0x389864` | `0x17f1e437`（`37e4f117`） | `v2_n`、`w20_nz`、`w21_nz`、`pzero_ring_n`、`6fb1_n`、`dup_n`、**S98 直方图 0..8+>8**、首末（S98/P_ring/dup/f40/P+AC/6FB/w20/w21/Pobj）、`last_6fb_raw/d4/b8` | **H-A/H-B 判据**：S98 2 为主→H-A；dup 高→H-B |
| **V3** | `0x37DCEC` | `0x4_1CDB3CEC` | `stp x19,x20,[sp,#-0x30]!` → `0x37DCF0` | `0x17f21363`（`6313f217`） | `v3_n`、`last_ac`、`last_key`、`last_pobj`、`last_head`、`last_dedup`、`v3_per_v2` | **NOP 正对照**：NOP 生效 `V3≈att`（≈2×W20A）；未生效 `≈att−dedup_skip`（≈0.4×W20A） |
| **V4** | `0x37DEB0` | `0x4_1CDB3EB0` | `csel x0,x0,xzr,ne` → `0x37DEB4` | `0x17f21303`（`0313f217`） | `hit_n`、`invalid_n`、`hit/inv_lr540_n`、`hit/inv_lr068_n`、`last_lr/key/slot/head/slot0` | `valid=hit−invalid`；**caller 区分** `0x38953C`（ret `0x1CDBF540`） vs `0x38A064`（ret `0x1CDC0068`） |
| **V5** | `0x389B18` | `0x4_1CDBFB18` | `str w1,[x0]` → `0x389B1C` | `0x17f1e41c`（`1ce4f117`） | `f40w_n`、`d4nz_n`、`first_f40`、`last_f40`、`last_d4`、`last_pobj` | **H-B 直接点**：pathA 收尾写 f40 次数 + 首值 + D4 |
| **V6** | `0x3891B4` | `0x4_1CDBF1B4` | `tst w0,#0xff` → `0x3891B8` | `0x17f1e68a`（`8ae6f117`） | `n`、`ret0_n`、`ret1_n`、`reto_n`、last ret/B4/A4/BF/D64/83C110/S98 | **H-A 直接点**：`0x388F60` ret1 主导 → S98 锁 2；last 输入判阻塞路径 |

- 洞字段 71 个（完整见 `build_v95mini6.json layout`）：行0 V1；行1 V4；行2 V3；行3 V5；行4 V6；行5 V2 计数；行6 V2 直方图+首；行7 V2 末。
- V4 caller 常量是**返回地址**：`0x1CDBF540`（0x38953C+4，即 `0x389390` 内）、`0x1CDC0068`（0x38A064+4，即 `0x38A020` 内）；u142 写的 LR 0x38953C/0x38A064 为调用点。`hit_lr_other=hit−两桶`。
- V2 首/末 S98=2 不能代表 bulk=2（u133 教训）——必须看 S98 直方图。

## 3. 判读树（`read_v95mini6.py`；u142 §Q4）

先看 `verdict.conclusion/codes/reasons/warnings/hypotheses`，再看 `analysis.v1..v6`；最后按 `verdict.next` 走。

1. **先判 NOP 是否执行（V3 + V4 双正对照）**
   - `NOP_EXECUTES`：`V3 n ≳ V2 n`（参考 ~2×）**或** `V4 hit ≥ 0.3×V2 n`（参考 880/995≈0.88）。
   - `NOP_NOT_EXECUTES`：`V3 n ≤ 0.8×V2 n` **且** `V4 hit < 0.05×V2 n`（参考 clean 403/995、7/875）。
   - **H-C**：`NOP_NOT_EXECUTES`（且 V1 P_ring 多数 0）→ `H_C_NOP_NOT_FETCHED`。查 NOP 写桩 flags=1/ic ialluis、读回 `0x41CDB3CE8=1f2003d5`、boot/代码页别名；下一包补 `0x37DCD0` att/dedup_skip 对账。
2. **再看 V1（P_ring）+ V4 caller**
   - `P_RING_NONZERO_HIGH`（`nonzero_frac≥0.5`）→ NOP 已把 P_ring 修好；`P_RING_ZERO_HIGH`（pzero≥0.8）→ P_ring 仍为 0（H-C 或结果未送到 `0x389544`）。
   - 若 `V4 hit` 高但 `V1 nonzero < 0.5×hit` → 非零结果多数未落到 `0x389678` 的 `status+0xC0`：看 **V4 caller**（`CALLER_38A064_DOM` 表示主要来自 `0x38A020` pathB；或 `0xC0` 被覆盖）。
3. **Normal**：`V2 w20_nz_frac ≥ 0.5` → `W20_PASSES`（S98 3/4/5 应占多）。
4. **NOP 生效且 w20≈0 → H-A vs H-B**
   - **H-A**（`H_A_S98_LOCKED_2`）：`S98=2 ≥ 50%` + `dup < 30%` + `V6 ret1 ≥ ret0`。看 V6 last 输入：`A4==1`（阻塞）/ `D64==0 && C110==0 && BF!=P+0x74` / `D64!=0 && BF!=P+0x74`（`0x388F60` 极性见 u134 §2.3）。
   - **H-B**（`H_B_F40_DUP_LOCK`）：`dup ≥ 30%` + `V5 f40w_n > 0`；看 `first_f40/last_f40` 是否 = `P+0xAC`、`P_AC` 是否冻结。
   - 并存 → `UNRESOLVED + H_A_H_B_MIXED`；均不满足 → `W20_ZERO_UNCLEAR`（按 6fb1/pzero_ring/S98==7/w21/哨兵路排序）。
5. **30p 正对照**（361+T0+A0，**不装 SDM18/NOP**；FULL 16:9 29.97p 10 s，AF-C 不半按 + 目标动/F1.8）
   - 预期：`W20_PASSES` + `30P_CONTROL_OK`（w20 nz≥50%、S98 3/4/5≥30%、V1 非零≥50%、NOP 生效）；`V6 ret0` 可占多（允许 98 进 3），与 60p 的 `ret1` 主导对比。
   - 不满足 → `30P_CONTROL_UNEXPECTED`：先查录制/安装/姿势，60p 结论降级。

### 3.1 参考读数（用于对号）
- mini5 clean 60p（SDM18，**无 NOP**）：`m4 att=2132 / dedup_skip=1729 / pass=403`；`m6 hit=766 invalid=759 valid=7 miss=109`；`m5 n=875`。
- mini5 clean→NOP 增量（v8 同 boot 追加 NOP）：`hit+880 / valid+880 / invalid+0 / miss+116 / m5 n+996 / snap+597`。
- r5 pre-NOP vs NOP（v9 独立 boot）：`W20A 934/0` vs `995/1`；`gate 0` vs `1`；`c440=934/995`；W20A 首/末均 `S98=2, w20=0`。
- mini3 60p（SDM18 无 NOP）：`S98=3` 1128 拍但 `P_ring=0` 1141/1148；`dup=0`、`6FB.bit1=0`、`D4=0`；`0x388F60` 在 98≤2 窗口 ret1=34 / ret0=3。
- 本包若 NOP 生效且为 H-A：预期 `V1 nonzero≈V4 hit≈880/995`、`V2 S98=2 占多`、`dup≈0`、`V5 f40w=1`、`V6 ret1≫ret0`。
- 本包若 H-B：预期 `V1 nonzero≈880`、`dup 高`、`V5 f40w>0`、`S98 3/4/5 可能高`、`P_AC 冻结`。
- 本包若 H-C：预期 `V3≈380–600`（<V2 n）、`V4 hit≈个位数`、`V1 pzero≈99%`、`V5 f40w=0`、`V6 ret1 高`（S98 仍在 2）。

## 4. 上机命令（60p 主流程；冷启动；单批；不写 NAND；禁 PLAY+半快门；异常拔电池）

> 顺序：**拔电池冷启动 → G1 装桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP（`--flags 1`）→ mini6 单批 → 触发 mini6 → 电源周期（不拔电池）→ 录 60p → 电源周期 → 服务模式 → 读（洞+cave+16 槽环+锚点）**。
> 每个 `--apply` 包：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；361/T0/A0/SDM18/NOP/探针写在同一 boot 内完成（拔电池会清 DRAM/写桩，必须重做）。
> mini6 单批 NEW=896 B / 7 desc；小包、一次 ARM→快门、回读校验、读 DONE 再电源周期。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（v95mini5 同址 0x37DEB0，必须冷启动）
# 1) G1 装 EL3 写桩（RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin

# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E 0→1（1 desc/1 B；PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP@0x37DCE8（PA 0x4_1CDB3CE8；60090054→1f2003d5；--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1

# 7) mini6 单批（cave+6site，7 desc；cave=872B；NEW=896B）
cd work/s9port/probe/v95mini6
$PY stage_v95mini6.py --plan-only
$PY stage_v95mini6.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   说明：A+B+T0（无 361 批 D）通常 t0_63=0xFFFF ⇒ 必须 --allow-baseline-mismatch；
#         --allow-stale 仅安装验证用，正常录制不要加。
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=7；cave=pkg；v1..v6 全 pkg；新洞预读全 0。

# 8) 触发 mini6 后：电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p
#    AF-C 不半按 + 目标动 / F1.8 / 10 s（与 r5/mini5 同姿势）→ 停止
# 9) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读（洞 + cave + 16 槽环 + 锚点）
$PY read_v95mini6.py --apply --mode 60p --out <workdir>/work/round11/mini6_read_60p.json
```

**装 NOP 后 / 录后建议顺带读回**：`PA 0x4_1CDB3CE8` 应为 `1f2003d5`、`PA 0x4_1EAF99EE` 应为 1（r5/mini5 已验证写桩读回；若同 boot 内被清/换 boot，先查再判 H-C）。

**30p 正对照（单独冷启动；不装 SDM18 与 NOP）**：
```bash
# 拔电池冷启动 → G1 → 361 A/B → T0 → A0 →（不装 SDM18/NOP）→ mini6 stage/ARM/快门
# → 电源周期 → 普通模式 FULL 16:9 29.97p 录 10 s → 电源周期 → 服务模式 →
cd work/s9port/probe/v95mini6
$PY read_v95mini6.py --apply --mode 30p --out <workdir>/work/round11/mini6_read_30p.json
```
- 同 boot 先 30p 后 60p（不推荐）：60p 为累计；read 不做自动相减，请各自冷启动或手工相减。
- 环直读失败/超时：read 给 WARN 并按洞判读；可加 `--no-ring` 重试。`--raw` 离线复读可用 `--ring-file`。
- 回滚：**拔电池/完全断电冷启动**；不写 NAND/loader1/program#0/compress_pr；无旧包 restore。异常（黑屏/掉线/USB 超时）立即拔电池。

## 5. 风险 / 回滚 / 判读注意

1. **同 cave 0x2900 互斥**：v95mini5/v95mini4/v95mini3/v95mini/r6b/r6a/r5/r4/v94a live 一律拒绝；必须拔电池冷启动。v95mini5 与本包在 `0x37DEB0` 同址，旧包 live 尤其必须冷启动。
2. **cave 872 B 满额**：code 868 + pad 4 = 872；末字节到 `0x2C67`，不碰 L96 `0x2C68`。后续加站/加字段必须先腾字节。
3. **NEW=896 B / 7 desc**：按小包、一次 ARM→快门、回读校验、读 DONE 再电源周期。
4. **NOP 正对照为比值而非直接 att**：V3/V2 与 V4 hit/V2 双正对照；若矛盾，read 给 warning，需下一包挂 `0x37DCD0`/`0x37DD78`。阈值按 mini5 clean/NOP 形态（V3/V2≈0.4 vs ≈2.1；V4 hit/V2≈0.01 vs ≈0.88）。
5. **V4 caller 常量**：`0x1CDBF540`（0x38953C 返回）/ `0x1CDC0068`（0x38A064 返回）；`hit_lr_other` 应≈0。若 hit 高但 V1 非零低，优先看 caller 是否 `0x38A064` 为主（0x38A020 pathB 写 `status+0xC0`）。
6. **V2 首末不代表 bulk**：必须看 S98 直方图（`v2_s98_h2` vs `h3/h4/h5`）；首末 S98=2 时 read 给 warning。
7. **V5 只有 f40 写时刻的 D4**：不是 `0x389908` 逐拍 D4 序列；若需 D4 序列/联合门，下一包补。
8. **V6 未采 last P_obj**：`P_obj==0` 阻塞需借 V2/V3 旁证；ret1 但 last 输入显示“应允许”时 read 给不一致提示，需查并发/快照。
9. **环/锚点读数在录制后**：环已推进、`status+0xC0` 可能被 idle 改写；仅作旁证，主判据以洞内在录计数为准。
10. **非原子 RMW**：丢更新可能造成个位差；判读用比例/量级，勿把个位差当因果。
11. **治理**：本包离线构建未连相机；未运行 `--apply`；真机操作按 SOP + 用户授权。

## 6. 交付与复跑

- 探针：`work/s9port/probe/v95mini6/`（build/stage/read/unicorn/stage_sim/README/NOTES/SELFTEST + 样例洞/环/读数）。
- 本文件：`work/round11/mini6_plan.md`。
- 离线复跑：
```bash
cd work/s9port/probe/v95mini6
../../../../.venv-mac/bin/python build_v95mini6.py
../../../../.venv-mac/bin/python unicorn_test.py
../../../../.venv-mac/bin/python read_v95mini6.py --self-test
../../../../.venv-mac/bin/python stage_v95mini6.py --offline-final
../../../../.venv-mac/bin/python stage_sim_test.py
```
- 验收：**100 PASS / 0 FAIL**（`SELFTEST_v95mini6.txt`：Unicorn 29 + read 22 + stage offline 21 + stage_sim 28；+ build OK）。
