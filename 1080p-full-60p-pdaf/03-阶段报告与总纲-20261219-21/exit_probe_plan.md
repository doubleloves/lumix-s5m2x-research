# round11 · v9.5-exit 上机计划：早退门 + 提交/下游出口（60p 主判 + 30p 正对照）

> 2026-12-15｜纯离线准备（未连相机、未运行 `--apply`、未写 NAND）。
> 探针包：`work/s9port/probe/v95exit/`（`probe_hash=a1327c61…`；cave 868/872 B；洞 `0x17800..0x17A00`，73 字段；10 站点两批）。
> 依据：u152 `af_nofocus_60p.md` §6、u154 `pdaf_other_modes.md` §6、u122 `postgate_phase.md`、`evf2_probe_plan.md`/`postgate_probe_plan.md` 的上机 SOP。
> 详细站点/字段/字节/审计/边界见 `work/s9port/probe/v95exit/README_v95exit.md`、`NOTES.md`、`SELFTEST_v95exit.txt`。

## 0. 一句话目标

用同一支探针、同一姿势，分别跑 **60p 臂**（361+T0+A0+SDM18+0x8E+NOP-1/2+A1）与 **30p 臂**（361+T0+A0，不装 SDM18/NOP/A1），回答：

1. 60p 录制 `0x3830A0` 的 90% 主出口是哪道门：G1 `w19==0`、G2 `cam+0xD54!=0`、G3 `S+0x58/S+0x54/S+0x3C`，还是残差（G4/G5/G8）？
2. 提交块 `0x383B1C`/汇聚 `0x383B44` 计数 vs 入口；`ctx+0x560` 实际写了什么命令码（7/9/10/11/0）；`S+0x1C/0x24` 与源 `u16[0x0F875C04]`、`FE5` 在 60p/30p 是否不同？
3. 命令有没有到下游 `0x364350`（入口计数、ctx+0x560）与 lensFocus `0x79E900`（cam+A18/A20/A24/A2E/0x16AE）？
4. 30p 实际 eSM→T0→SDM 归属：`34→1(SDM1)` 还是 `46→10(SDM10)`？60p 的 eSM 是 46/42/0 哪些？
5. `P+0x3188` 覆盖图 19 行占用：60p 是否只有部分行（H2），30p 是否满图？

## 1. 探针速览（站点/字节）

- **10 站点两批**：批 A = cave + X1 `0x3830B4`（入口+eSM/T0+S1C/24 首末）/ X2 `0x3834B4`（G1 w19）/
  X3 `0x383974`（G2 cam+D54）/ X4 `0x383A34`（G3 S54/S3C）/ X6 `0x383B44`（提交汇聚+写后 ctx+560）/ X7 `0x389414`（0x384020 后 S 源+state/FE5）；
  批 B = X8 `0x36436C`（0x364350 入口）/ X9 `0x79E904`（0x79E900 入口）/ X11 `0x388130`（gate+覆盖图逐行）/ X12 `0x383B1C`（提交块入口）。
- 批 A：7 desc，NEW=896 B，DESC=112 B；批 B：4 desc，NEW=16 B，DESC=64 B；总 desc 11。
- cave `0x2900..0x2C68`：868 B code + 4 B pad = **872 B**（limit 872，余 0 B；不碰 L96 `0x2C68`）。
- 离线验收：build OK + Unicorn 30 + read 21 + stage offline 25 + stage_sim 34 = **110 PASS / 0 FAIL**。

## 2. 离线核实（先读，决定判读）

1. **主出口与提交的分界（已逐指令核对）**：`0x3830A0` 只有两个 `ret`；**主出口**全汇 `0x38379C`→`0x3837A0`（`0x3834C8 cbz`、`0x383A38 b`、`0x383AFC`、`0x383B0C` + `0x38397C`/`0x383790` 落空）；
   **第二出口**全经 `0x383B1C`→命令分支→`0x383B44`→`0x383B5C`。⇒ **主出口不走 `0x383B1C`**；X12 计提交入口，X6 计提交汇聚；`main_exit = X1_n - X6_n`。
2. **G1 的 `w19` 不是裸 FE5（重要更正）**：`0x38348C` 读 FE5 到 w19；FE5==0 时 `0x383498 mov w19,w0`（w0=1），FE5≠0 时走 `0x383C14` 后 w19 仍非 0；到 `0x3834C8 cbz w19` 之间无 w19 写 ⇒ 正常路径 w19 非 0、`cbz` 不跳。
   `w19==0` 只可能来自 B8==5 的其它入口（`0x383AC8/0x383AE8/0x383AF4/0x383DCC`）。所以若 60p 90% 主出口，**优先看 G2 / G3 / 残差（G8 S+0x78>1）**，不是 FE5 门。X2 仍如实计 `w19==0`，X7 采 `S+0x78`。
3. **G2**：`0x38397C cbnz w0`，w0=`u8[cam+0xD54]`；X3 在 `0x383974` 直接读同一字节计 `!=0`。
4. **G3**：`0x383A34` 是全部 G3 出口汇聚；条件 = `S+0x58!=0` 或 `S+0x54/S+0x3C` 异号；X4 采 S54/S3C。
5. **提交命令**：S1C 0→cmd9、1→cmd10、3→cmd11、其它→7 或（`0x383BB8 cbz w1` 路径）不写/保持 0；X6 采写后 `ctx+0x560` + `nz560`。
6. **S+1C/24 源**：`0x38940C bl 0x384020` 读 `u16[0x0F875C04]` 重写 S+1C/20/24；X7 在 `0x389414` 采写后值 + state + FE4/FE5。
7. **eSM/T0**：`cam+0x17E4` 是 T0 索引（`0x34D870→0x83EC90→0x83CCF0` 同源）；X1 采 `eSM` 与 `T0[eSM]`（SDM id）。
8. **X7 挂 `0x389414`**（不是 `0x389410 adrp`）：cave 重放 PC 相对 adrp 会算错页（Unicorn 已复现）；现挂点重放 `ldr x0,[x23,#0xf00]` 安全。

## 3. 上机臂与命令

> 通用红线：只读；不写 NAND；禁 PLAY+半快门；异常（黑屏/掉线/震动/USB 超时）立即拔电池；
> 每个 `--apply` 包：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同一 boot 内完成；拔电池清 DRAM/写桩/洞，必须重做。
> 批 A/B 各一次 ARM→快门；**两次都 DONE 后再预览/录**。批 A 的洞预读须全 0（正常录制不加 `--allow-stale`）。

### 3.1 60p 臂（主判）

顺序：**拔电池冷启动 → G1 装桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 → NOP-2 → A1 →（可选 SDM10+0x8C=1）→ 本包批 A → 批 B → 普通模式 60p：预览 AF-C 10 s（不动快门）→ 录 10 s → 电源周期（不拔电池）→ 服务模式 → 读 `--mode 60p`**。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（清 DRAM cave/hooks/洞；本包与 v95postgate 等同址 0x2900 互斥）
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin

# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 7) NOP-2 @0x38969C
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1
# 8) A1（24 B；C 槽→movieCtx 三元组；期望 APPLIED=3）
$PY work/run_802/stage_pkg.py --pkg work/a1_decouple/build_a1_decouple.json --apply
# 可选单变量：SDM10+0x8C=1（v8c 无改善；如要做，先只读 V1 并在备注标出）
# $PY work/run_802/stage_pkg.py --pkg work/sdm8c/build_sdm8c.json --apply --batch A

# 9) 本包批 A（cave+6 站；7 desc；NEW=896 B；cave=872 B）
cd work/s9port/probe/v95exit
$PY stage_v95exit.py --plan-only
$PY stage_v95exit.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=7；cave=pkg；A 6 站点=pkg；B 4 站点=stock；新洞预读全 0。
# 10) 本包批 B（4 站；4 desc；NEW=16 B）
$PY stage_v95exit.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；A/B 站点均 pkg；cave=pkg。
#   说明：A+B+T0 常 t0_63=0xFFFF ⇒ 需 --allow-baseline-mismatch；正常录制不要加 --allow-stale。

# 11) 触发完成：电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p
#     先预览 AF-C 10 s（不动快门）→ 再录 10 s（AF-C 不半按 / 目标动 / F1.8）→ 停止
# 12) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读
$PY read_v95exit.py --apply --mode 60p --out <workdir>/work/round11/exit_read_60p.json
```

> 计数是**预览 10 s + 录制 10 s 累计**（同一洞）。若需与 postgate 60p 纯录制轮（P5=959/P6=865/提交 94=9.8%）对号，注意本包累计口径；主判看比例与门分布。

### 3.2 30p 臂（正对照）

顺序：**拔电池冷启动 → G1 → 361 A/B → T0 → A0（不装 SDM18/NOP/A1）→ 本包批 A → 批 B → 普通模式 30p：预览 10 s + 录 10 s → 电源周期 → 服务模式 → 读 `--mode 30p`**。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python
# 0) 拔电池冷启动
# 1) G1 装桩
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B → 3) T0 → 4) A0（同 60p 臂；不装 SDM18/NOP-1/NOP-2/A1）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) 本包批 A → 批 B
cd work/s9port/probe/v95exit
$PY stage_v95exit.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95exit.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
# 6) 普通模式 FULL 16:9 29.97p：预览 AF-C 10 s + 录 10 s → 停止 → 电源周期（不拔电池）
# 7) PLAY+AF-ON 服务模式 → 读
$PY read_v95exit.py --apply --mode 30p --out <workdir>/work/round11/exit_read_30p.json
```

- 30p/60p 必须**各自冷启动重装**（批 A/B 均需重装；同 boot 累计会混）。
- 30p 臂装了 361+T0+A0（按 lead 指令）；X1 的 `eSM→T0` 会直接告诉我们 30p 是 `34→1(SDM1)` 还是 `46→10(SDM10)`。若需纯 stock 30p 对照，另开一臂（不装 361/T0/A0）。
- **可选 APS-C 1080p60 臂**：同 30p 臂配置（不装 SDM18/NOP/A1），相机设 APS-C 1080p59.94p；预览 10 s + 录 10 s；`read_v95exit.py --apply --mode 60p --out .../exit_read_apsc60p.json`（模式只影响 30p 正对照码）。

### 3.3 录后/异常检查

- 回读：NOP-1 `0x4_1CDB3CE8=1f2003d5`、NOP-2 `0x4_1CDBF69C=1f2003d5`、SDM18 `0x4_1EAF99EE=1`；cave `0x4_1CA38900` 起 868 B = 本包；A1 C 槽（`work/a1_decouple/preflight_a1.py --apply`）。
- 异常处理：**立即拔电池**，不反复重试、不留在服务模式读。回滚=拔电池/完全断电冷启动（清 DRAM cave/hooks/洞 + EL3 写桩）。
- 可选 `read_v95exit.py --apply --mode 60p --anchors ...`：额外只读静态 PA 旁证（录制后可能被 idle 改写，仅旁证）。

## 4. 判读速查（先看 `verdict.conclusion/codes/reasons/warnings/next` 与 `[BAR]`）

### 4.1 先核对探针有效性

- `cave.installed=false` → `PROBE_BLIND`：安装/冷启动不对；勿判读。
- 洞全 0 → `NO_HOOKS_HIT`：未触发/未装；先查批 A/B 是否 DONE、是否进普通模式/录制。
- `X1_n=0` 且其它非 0 → `ENTRY_NOT_REACHED`：`0x3830A0` 未调/上游未过；本包主判不成立，先看 v95postgate 的 gate/0x381D90。
- 对账：`X12_n` 应 ≈ `X6_n`（`X12_X6_MATCH`）；`main_exit = X1_n - X6_n`；`G1+G2+G3` 应 ≈ `main_exit`（±3%；`GATE_EXPLAINED`）；否则看 `X7_s78`（G8）与 B8==5 的 G4/G5（`GATE_UNEXPLAINED`）。

### 4.2 60p 主判（预期与分支）

| 读数 | 判读 | 下一步 |
|---|---|---|
| `X6/X1 ≤30%`（`COMMIT_LOW`），`main_exit≈X1`，`G1/G2/G3` 中一个 ≥50% main，`GATE_EXPLAINED` | 结论 `MAIN_EXIT_GATE_G1/G2/G3`：定位到门 | 看该门是否 60p 专属：对照 30p 的 X2_nzero / X3_nd54 / X4_n、X7 的 S1C/24/FE5/state/s78 |
| `G1≈0`、`G2` 大 | `G2_D54_TAKEOVER`：cam+0xD54（录制/相机状态位）让 90% 早退 | 30p 若也 cam+D54!=0 但提交高 → 查 D54 写者/录制状态；若 30p D54=0 → D54 是 60p 录制态关键 |
| `G2≈0`、`G3` 大 | `G3_S58_S54_S3C_DOM`：S+0x54/S+0x3C 异号（或 S+0x58!=0） | 看 X4 last S54/S3C 符号 + X7 源 S54/S58/S3C；30p 是否也有 |
| 三者和 << main_exit（`GATE_UNEXPLAINED`），X7 `S+0x78>1` | 疑 G8（`0x38377C`→`0x383790`→主出口；未单挂） | 看 X7_s78/S10；下一包补 0x383790/0x383AFC/0x383B0C 计数 |
| `COMMIT_LOW` 但 `X6_nz560 < X6_n` 很多 | 提交里有大量 `0x383BB8 cbz w1` 不写命令 | 结合 S1C 分布（0/1/3/其它）判是哪支；看 X8_nz560 |
| `COMMIT_HIGH`（X6/X1≥80%） | 60p 也高提交：主早退不是问题；查命令码/下游/镜头 | 看 X6 ctx560、X8/X9；与 30p 差异转到几何/更新率 |

### 4.3 提交/命令/下游

- `X6_ctx560`：写后命令码（0/7/9/10/11）；`X6_nz560`：真正写命令次数；`S1C` 映射 0→9/1→10/3→11/其它→7或0；`ctx57C/C` 是目标/步长。
- `X8_n=0` 且 `X6_nz560>0` → `CMD_WRITTEN_BUT_364350_NOT_CALLED`：命令写了，但 0x376940@0x3773D4 没调用 `0x364350`（查事件 w0/cam+CF0/ctx+701）。
- `X8_n>0` 且 `X8_nz560=0` 且 `X6_nz560>0` → `CMD_NOT_REACHED_364350`：入口 ctx+0x560 恒 0（被清/别路消费/时序）。
- `X8_nz560>0` → `CMD_REACHED_364350`：命令到了 0x364350 入口；联动 `X9_n`。
- `X9_n=0` 但 `X8>0`：可能走 `0x79E400`（下一包补）；`X9_n>0` 看 `cam+A18/A20/A24/A2E/16AE` 是否变化。
- `X8_camb80 last=1`：0x364350 可能直接 ret（`0x364374`）；若 nz560 也 0 需先排除此门。

### 4.4 30p 正对照与 eSM/T0

- `30P_CONTROL_OK`：`X1_n>0 & X6_n>0 & commit_frac>=0.5`；否则 `30P_CONTROL_UNEXPECTED`（先查安装/姿势/冷启动/是否未触发）。
- **30p eSM→T0**：
  - `X1_esm=34`、`T0=1`（`ESM_T0_SDM1`）→ 30p 走原生 SDM1（h1v1 7-wide）；与 60p 的 SDM10（h1v3 360 供体）不同 ⇒ 支持 H2（几何/网格）+ H3（44B）候选；也说明 30p 不吃 T0[46]=10。
  - `X1_esm=46`、`T0=10`（`ESM_T0_SDM10`）→ 30p 与 60p 用同一 SDM10 补丁却正常 ⇒ 重点转 60fps 节拍/PD 更新率/录制态门（H1/H5），几何/area 补丁不是首要。
  - 其它：看 `esm_valid`/`T0` 名称；若 eSM≥96 或 T0 哨兵，先查采样/运行态。
- 30p 的 X2/X3/X4（门）与 X6/X12（提交）对照 60p：若 30p `COMMIT_HIGH`、60p `COMMIT_LOW`，且两臂的 `S1C/24/state/FE5` 不同 → 早退门/状态是 60p 差异；若两臂 S 源几乎一样 → 门由录制态/PD 状态（如 cam+D54）触发。

### 4.5 覆盖图（H2）

- `cov_class=FULL`（total≥0.9×779）：覆盖图满；若 60p 仍拉风箱，H2 的"覆盖少行"不成立（仍可能格映射错位/几何不匹配，需 PD_CTX/area 下一包）。
- `cov_class=PARTIAL`：看 `cov_rows[0..18]`、`nz_row_count`、`row_span`、`center13_sum/outer_sum`；若 60p 只有中心/部分行而 30p 满图 → 支持 H2。
- `cov_class=EMPTY`：gate 地图为空/未写；先查上游/采样时机/`P+0x3188` 是否被别路改。
- `cov_n` 是 `0x388130` gate 入口计数（≠ X1 0x3830A0 入口，正常可差 ~2 倍；read 仅在 >3× 时 warning）。

## 5. 风险 / 安全（为什么安全）

- **安全**：
  1. 只改写 app 文本页 10 处各 1 条指令（B 到 cave）；cave 在 stock 零区 `0x2900`（镜像全 0 断言）；不碰 loader/NAND/L96/启动区。
  2. cave 只写洞 PA `0x4_1A017800`（512 B 内）；每个 stub 只写洞内字段，`dc civac`+`dsb ish` 覆盖；不写栈/S/cam/ctx/代码；exit 重放 stock 再 `B next`。
  3. 只用 x9–x17/x16；`sp` 写 0、`flagsets` 0、`site clobber live` 0、`flags-dead` 10/10、footprint ok。
  4. **无 MMIO 读**（不碰 AFPB `0x1600E800`/LDIV/LRSB/CE_STAT）；所有读为 DRAM 固定地址或 stock 同源：S/cam/ctx（page4/5 字面量）、FE4/FE5（`0x15C88FE4/5`）、u16 state（`0x0F875C04`）、T0 表（`0x1EAD4810`，eSM<96 守卫）、P+0x3188（stock 同址 779 B）；无任意指针解引用/无间接调用。
  5. 回滚=拔电池冷启动（清 DRAM cave/hooks/洞；不写持久存储）。
- **风险/限制**：
  1. cave 0x2900 与 v95postgate/v95mini*/... 互斥；旧包 live 一律拒绝（必须拔电池冷启动）；本包不内嵌 restore。
  2. cave 872/872 B（余 0 B）；任何加字段需先腾。
  3. X11 在 gate 热路径加 ~779 次 load；map 并发更新时逐行计数可能撕裂（近似统计）。
  4. 计数非原子 RMW，可能丢少量更新；累计口径含批 A/B 触发 + 预览 + 录制；判读用比例/量级。
  5. G4/G5/G8 未单挂；残差大时先看 X7_s78/S10，再决定下一包补点。
  6. `eSM` 只采 last；60p 混合 eSM 时 last 未必代表占比。
  7. X8=0 时的归因只在 X6 已写命令时成立；X9=0 可能是走 0x79E400。
  8. 行为归因仍需 30p/APS-C 60p 对照 + 同姿势（F1.8/目标动）；本探针只给出口/门/下游/覆盖图读数。

## 6. 交付与回填

- 探针包：`work/s9port/probe/v95exit/`（build/read/stage/unicorn/stage_sim/README/NOTES/SELFTEST/samples）。
- 上机后建议回填：`work/round11/exit_read_60p.json`、`exit_read_30p.json`（可选 `exit_read_apsc60p.json`），并在 round11 记录
  `X1/X6/X12/main_exit/G1/G2/G3/残差`、`ctx560/nz560`、`X8/X9`、`eSM/T0`、`cov_rows`，与 u152/u154 的 H1–H6 对照。
- 离线复跑：
  ```bash
  cd work/s9port/probe/v95exit
  ../../../../.venv-mac/bin/python build_v95exit.py
  ../../../../.venv-mac/bin/python unicorn_test.py
  ../../../../.venv-mac/bin/python read_v95exit.py --self-test
  ../../../../.venv-mac/bin/python stage_v95exit.py --offline-final
  ../../../../.venv-mac/bin/python stage_sim_test.py
  ```

*本文件只写 `work/round11/exit_probe_plan.md`；未改其它已有文件/目录；未连相机、未跑 stage/apply、未写 NAND。*
