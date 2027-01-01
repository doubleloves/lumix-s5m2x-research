# round11 · v9.5-geom3 上机计划：同拍裁决 H3（源/配置半幅）vs H3′-out（输出侧半幅）

> 2026-12-16｜纯离线准备（**未连相机、未运行 `--apply`、未写 NAND**）。
> 探针包：`work/s9port/probe/v95geom3/`（`probe_hash=697e80ff…e836`；cave **864/864 B** ≤872 B；洞 `0x17800..0x17A00`，**64 字段**；4 站**两批 A/B**）。
> 依据：u200 `evf_h3_decompile.md`（最重要）、u192 `evf_ce_imgpipe.md`、u182 `evf_upstream_3042.md`、u174 `fd_source_geom.md`、`geom2_probe_plan.md`、`chain_master_20261216.md`。
> 上机 SOP 沿用 `exit_probe_plan.md` §3 与 `HANDOVER/真机测试标准流程-SOP.md`；站点/字段/审计/边界见 `work/s9port/probe/v95geom3/{README_v95geom3.md,NOTES.md,SELFTEST_v95geom3.txt}`。

## 0. 一句话目标

v95geom2 已证 VIF/DISP **post-clamp** 是 960 级；本包在**同一拍**读 CE 链与 LDIV 影子，直接回答：

1. **G3-1 RSZ / usecase**：当前 RSZ pipe 的 `img_in.W/H`、`strip_info_r.h_pix[0]`、`strip_info_w.h_pix[0]`、`global_out`、`strip_num`、format 与 usecase state/8 个 pipe 索引——源/输出到底是 **6084 全宽**还是 **3042 半幅**？`strip_num` 是 1 还是 2？
2. **G3-2 SEN / LDIV 影子**：SEN entry `img_in.W/H`、`strip_info_r.h_pix[0]`、`strip_num`；ctx `in_frame`、format、LRSB、h-mix；**LDIV `ctx+0x3F8`：IHW / OHW[0] / OVW + OH[0..4]/OHW[1..2] + ch1..3 IHW/OVW**。定位 **OVW 指纹**：`1370`=h1v3、`2418`=h1v1、`2052`=SDM7 h2、`1744`=SDM18、`1376`=h3v3；判断影子是否跟随 h1v3。
3. **G3-3 pre-clamp D / Y-C**：`0x102CDA0` 入口 D 的 W/H/stride/rect/base 是 960 还是 3042/6064？Y row0/1/2 与 C row0 的右半是填充还是图像？
4. **G3-4 slot**：`0x903680` 的源窗 W/H 是否恒 960×640、stride/base/偏移/起点？
5. **组合结论**：`H3_SRC_HALF` / `H3_LDIV_STALE` / `H3OUT_SRC_FULL_OUT_HALF` / `H3_FULL_AT_RSZ_YC_FILL` / `H3_FULL_AT_RSZ_YC_IMAGE` 等 → 决定下一步是修配置/上游（R1）还是输出侧（R2）。

## 1. 探针速览（站点/字节/哈希/验收）

- **4 站两批**：
  - **批 A**（3 desc）：`cave` + **RSZ** `0xA7400C`（stock `ldr w5,[x19,#8]`；cave `+0x000`，行0-1）+ **SEN** `0xA846A4`（stock `str wzr,[sp,#0xb4]`；cave `+0x0E4`，行2-3）。NEW=**872 B** / DESC=48 B。
  - **批 B**（2 desc）：**D** `0x102CDA0`（stock `cmp w0,#3`；cave `+0x1C8`，行4-5）+ **SLOT** `0x903680`（stock `stp x19,x20,[sp,#-0x120]!`；cave `+0x2F4`，行6）。NEW=**8 B** / DESC=32 B。
  - **批 B 依赖批 A**（cave 与 RSZ/SEN 已装），stage 门禁强制；两批各一次 ARM→快门。
- 字节：cave **864 B code / 864 B payload**（limit 872，余 8 B）；洞 `0x17800..0x17A00`（8×64 B；**64 字段**；行7 余）。
- 哈希：`probe_hash=697e80ff9310eb8737c502fde16939b24ed865d89dadb80802a5e80f7afee836`；`cave_sha256=352554f7…0ef5eb`；`new_sha256 A=160f3c9d…a035`、`B=69ea4c3c…ba46`；`desc_sha256 A=ec528001…53a1`、`B=4ccbf090…1c16`。
- 离线验收：build 审计 + Unicorn **37** + read self-test **29** + stage offline **25** + stage_sim **30** = **121 PASS / 0 FAIL**。
- **同 cave/同洞互斥**：与 `v95geom2`（最近同址包之一）、`v95geom`、`v95pd4`、`v95pd3`、`v95pd2`、`v95s74`、`v95prov`、`v95evf2`、`v95evf`、`v95postgate`、`v95drop`、`v95conv`、`v95exit`、`v95mini*`、`v94r*`、`v94a`、`v94b`、`v94b2` 同址（25 个 PREVS）；**任一旧包 live 一律拒绝，必须拔电池冷启动**；本包不内嵌 restore。

| 站 | file | VA | stock | hook 字（LE） | next | cave 入口 | 批 | 行 |
|---|---|---|---|---|---|---|---|---|
| RSZ（G3-1） | `0xA7400C` | `0x1_1D4AA00C` | `ldr w5,[x19,#8]`（`650a40b9`） | `0x17D63A3D`（`3d3ad617`） | `0xA74010` | `0x1_1CA38900` | A | 0-1 |
| SEN（G3-2） | `0xA846A4` | `0x1_1D4BA6A4` | `str wzr,[sp,#0xb4]`（`ffb700b9`） | `0x17D5F8D0`（`d0f8d517`） | `0xA846A8` | `0x1_1CA389E4` | A | 2-3 |
| D（G3-3） | `0x102CDA0` | `0x1_1DA62DA0` | `cmp w0,#3`（`1f0c0071`） | `0x17BF574A`（`4a57bf17`） | `0x102CDA4` | `0x1_1CA38AC8` | B | 4-5 |
| SLOT（G3-4） | `0x903680` | `0x1_1D339680` | `stp x19,x20,[sp,#-0x120]!`（`f353aea9`） | `0x17DBFD5D`（`5dfddb17`） | `0x903684` | `0x1_1CA38BF4` | B | 6 |

> **P（`0x404F80`，x0=P）未单独立站**：u200 §3.1 证 P→D 是 1:1（`D+0x50/54=D+0x60/64=P+0x28/2c`、`D+0x10/18=P+8/10`、`D+0x20/24=P+18/1c`、`D+0x58/5c=P+20/24`），`0x102CDA0` 入口 D 即 pre-clamp 且为 P 超集；P 的几何由 D 站完全还原。详见 `NOTES.md` §2。

## 2. 离线核实（先读，决定判读）

1. **RSZ `0xA7400C`**：`0xA73FD8` x24=pipe 索引（sxtw w22←w0）；`0xA73FE8` x19=pipe 表+idx*0x2D0；`0xA73FFC` x4=usecase 表基址（`[0xA75FB0]=0x1_172E5FE0`）；`0xA74000` usecase_num；`0xA74008` x0=uc entry；`0xA7400C` stock 重放回 `0xA74010`。全链无 SDM 查表；`global_out` 来自下游 MEM `ctx+0xD84` 表（u200 §1.3）。
2. **SEN `0xA846A4`**：`0xA84690` x21=pipe 索引；`0xA8469C` x23=entry；`0xA846A0` x22=ctx；`0xA846A4` stock=清 `[sp+0xb4]`（重放）。LDIV 影子：`0xA84914` 拷 `ctx+0x3F8` 4×0x78；`0xA84FBC` IHW←ctx+0x406；`0xA84FD0` OVW←entry+0x3c；`0xA84F3C` OHW[0]←strip_info_r.h_pix[0]（strip_num>1）；`0xA85994` OHW[0]←img_in.W（strip_num≤1）；`0xA85028/0xA85080 bl 0x10944D0`（→`0x1089280` 写 LDIV）。
3. **D `0x102CDA0` 入口**：`0x102CDE8` x20=D（x2）；`0x102CE60/6C` 对 D+0x20/+0x24 做 64B 对齐校验；`0x404F80` 由 P（x19）1:1 建 D 后 `0x4050A8 bl 0x102CDA0`；`0x102C4D0` 裁剪在 `0x102D20C` 之后 ⇒ D 入口是 **pre-clamp**。
4. **slot `0x903680` 入口**：`0x90369C` slot=x2；`0x9036E4/6E8/71C` 读 `slot+0x40/44、+0x48/4c、+0x50/54`；`0x903AD0` 写 P+0x28/2c；`0x903AFC bl 0x430DA0`；无 SDM ⇒ 源窗恒 960。
5. **Y/C 守卫**：W∈[0x40,0x1000]、stride∈[0x40,0x7FFF]、Y/C base 高32=4 且顶字节∈[0x40,0x5E] ⇒ 最大偏移 0x10FFA 仍在 PA `0x4_40000000..0x4_5FFFFFFF`；否则跳过并 `d_yc_ok=0`；无 MMIO。
6. **审计**：无 MMIO；无栈写（SLOT 重放 stp 的 SP 变化为 stock 语义）；只用 x9–x17；`sp_writes=0`、`flagsets=0`、`site clobber live=0`、`flags_dead=4/4`、`footprint=True`；208 body 指令。

## 3. 上机臂与命令（2 组，各自拔电池冷启动；每组两批 A→B）

> 通用红线：**只读探针；不写 NAND；禁 PLAY+半快门；异常（黑屏/掉线/震动/USB 超时）立即拔电池**。
> 每组：拔电池冷启动 → 服务模式 → G1 装 EL3 写桩（`RESULT: PASS`）→ 补丁序列 → **本包批 A** → **本包批 B** → 电源周期（不拔电池）→ 普通模式 → 预览 10 s → 录 10 s → 停止 → 电源周期 → 服务模式读。
> **必须拔电池冷启动**：本包与 `v95geom2` 等 25 个旧包同 cave `0x2900`/同洞；任一旧包 live 一律拒绝（不内嵌恢复）。
> 服务模式进入/退出、G1 装桩、补丁包命令与 `exit_probe_plan.md` §3.1 一致；warm 电源周期（不拔电池）沿用其 SOP。

### 3.1 通用前置

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（清 DRAM cave/hooks/洞 + EL3 写桩；尤其 v95geom2 同址）
# 1) 进入服务模式 → G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
```

### 3.2 组 A：60p（主判；补丁序列同 v95geom2：361+T0+A0+SDM18+0x8E+NOP-1+NOP-2，**无 A1**）

顺序：拔电池冷启动 → 服务模式 → G1 装桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 → NOP-2（**无 A1**）→ **本包批 A** → **本包批 B** → 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：**预览 10 s（AF-C 不半按 / 目标动 / F1.8）→ 录 10 s（AF-C 不半按 / 目标动 / F1.8）→ 停止** → 电源周期（不拔电池）→ 服务模式 → 读。

```bash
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

# 8) 本包两批（先 A 后 B；每次 ARM→快门；批 A 装 cave+RSZ+SEN，批 B 装 D+SLOT）
cd work/s9port/probe/v95geom3
$PY stage_v95geom3.py --plan-only
$PY stage_v95geom3.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=3；cave=pkg；RSZ/SEN=pkg；新洞预读全 0。
$PY stage_v95geom3.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=2；D/SLOT=pkg；批 A 仍 pkg。
#   说明：A+B+T0 常 t0_63=0xFFFF ⇒ 需 --allow-baseline-mismatch；正常取景/录制不要加 --allow-stale。

# 9) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p
#    → 预览 10 s（AF-C 不半按 / 目标动 / F1.8）→ 录 10 s（AF-C 不半按 / 目标动 / F1.8）→ 停止
# 10) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读
$PY read_v95geom3.py --apply --mode 60p --out <workdir>/work/round11/geom3_read_60p.json
# 可选（仅旁证；idle 可能 0/旧值）：加 --anchors
```

> 60p 组同时覆盖预览与录制：若 RSZ/SEN 的 `n` 低/为 0 而 D/slot 有数 → `ENTRY_NOT_REACHED`（CE set_config 在 arm 前已跑完）；见 §6。
> 若需分离 preview/record 或 CE 时机，可另做子臂（各自冷启动重装；在进入普通模式/流建立前完成 A/B）。

### 3.3 组 B：30p 对照（可选；361 A/B→T0→A0；不装 SDM18/NOP/A1）

顺序：**拔电池冷启动 → 服务模式 → G1 装桩 → 361 A/B → T0 → A0 → 本包批 A → 本包批 B → 电源周期 → 普通模式 FULL 16:9 29.97p：预览 10 s → 录 10 s → 停止 → 电源周期 → 服务模式 → 读**。

```bash
# 0) 拔电池冷启动；1) 服务模式 → G1 装桩
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B → 3) T0 → 4) A0（同 60p 臂；不装 SDM18/NOP-1/NOP-2/A1）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) 本包批 A → 批 B
cd work/s9port/probe/v95geom3
$PY stage_v95geom3.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95geom3.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
# 6) 电源周期（不拔电池）→ 普通模式 FULL 16:9 29.97p → 预览 10 s → 录 10 s → 停止
# 7) 电源周期 → PLAY+AF-ON 服务模式 → 读
$PY read_v95geom3.py --apply --mode 30p --out <workdir>/work/round11/geom3_read_30p.json
```

- 2 组必须**各自拔电池冷启动重装**；时间只够 1 组时优先 **组 A（60p）**。
- 回读：cave `0x4_1CA38900` 起 864 B = `cave_v95geom3_merged.bin`；hook 字：RSZ `0x4_1D4AA00C=0x17D63A3D`、SEN `0x4_1D4BA6A4=0x17D5F8D0`、D `0x4_1DA62DA0=0x17BF574A`、SLOT `0x4_1D339680=0x17DBFD5D`；洞 `0x4_1A017800` 起 512 B。`read_v95geom3.py` 会读 cave 并判 `PROBE_BLIND`。
- 注意：**不要与 v95geom2/旧读脚本混用**；本包 layout 64 字段、无 PUB/GW/FD 字段；RSZ/SEN/D/SLOT 语义见 README。

## 4. 判读速查

> 先看 `conclusion` / `codes` / `reasons` / `warnings` / `hypotheses` / `next` 与 `[G3-*]` 行。
> 有效性：`cave.installed=false→PROBE_BLIND`；洞全 0→`NO_HOOKS_HIT`；CE 站未命中而 D/slot 有数→`ENTRY_NOT_REACHED`；`rsz_uc_ptr=0`/`sen_ctx_ptr=0`/`d_*` 全 0/`slot_*` 全 0 → 守卫失败（`*_GUARD_SKIP`）。

### 4.1 有效性/对账

- `rsz_n`=0xA7400C 命中（含守卫失败）；`rsz_uc_ptr` 非 0 表示**至少一次**守卫通过（字段为最近一次通过快照；末次失败不清旧值）；`rsz_uc_st_id01` 低 32=usecase state，高 32 含 pipe_idx0/1；`rsz_uc_id25`=idx2..5，`rsz_uc_id67`=idx6..7。
- `rsz_uc_ptr` 低 32 应=`0x172E5FE0 + usecase_num*0x2E0`（`uc_ptr_match`）；`rsz_pipe_idx` 应在 8 个索引中（`uc_pipe_match`）。
- `sen_ctx_ptr` 非 0 表示至少一次守卫通过（快照语义同上）；`sen_c0_08/20/18`、`sen_c1..3_0e` 为 LDIV 影子字段；`sen_lrsb==1` 为 off（正常），`sen_hmix!=0` 为 h-mix on（旁证，与 LDIV 分记）。
- `d_n`/`slot_n` 是命中数；`d_yc_ok=1` 才看 Y/C 样本；`d_ybase`/`d_cbase` 高32=4 顶字节 0x40..0x5E 才应通过。
- 计数非原子 RMW；`*_n` 含守卫失败、无独立 bad 计数；字段为最近一次守卫通过快照；判读用比例/量级/末次有效值。

### 4.2 OVW 模式指纹（u200 §2.4，第一判据之一）

| LDIV OVW（`ctx+0x3F8+0x10`，ch0） | IHW / OHW[0] 典型 | codes | 判读 |
|---|---|---|---|
| **1370**（232+1138） | 6088–6092 / 6084 | `OVW_1370`+`LDIV_H1V3` | **361 SDM10 h1v3 目标**；LDIV 已跟随 |
| **2418**（2388+30） | 6088 / 6084 | `OVW_2418`+`LDIV_H1V1` | **h1v1（SDM11 类）**竖窗/模式错配，不是 361 h1v3 |
| **2052**（2026+26） | 3050 / 3004 | `OVW_2052`+`LDIV_H2_SDM7` | h2 SDM7 类（T0[46]=7 诊断态） |
| **1744**（1718+26） | 3050 / 3004 | `OVW_1744`+`LDIV_SDM18` | h2 SDM18 类 |
| **1376**（1352+24） | 2032 / 2028 | `OVW_1376`+`LDIV_H3` | h3v3（SDM5 idle / h3 族） |
| 其它/混合 | 不一致 | `OVW_OTHER`/`LDIV_MIXED` | 半新半旧；看 IHW/OHW[0]/OVW 与 RSZ strip 对账 |

### 4.3 结论树（60p 主判；同拍 RSZ + SEN/LDIV + D/Y/C + slot）

| 观测组合 | conclusion | 含义 / 下一步 |
|---|---|---|
| RSZ `img_W`/`sir_h0`≈3042 或 `strip=2`+`sir` 半；LDIV `IHW≈3050`/`OHW0≈3004`/`OVW≈2052`（或 1744） | `H3_SRC_HALF` | **H3（源/配置半幅）**：查 `entry+0x38/0x138`/`ctx+0x3F8` 写者（CE 外请求层 `0x9C5xxx`）；R1 修配置/上游使 img_in→6084、strip→1、LDIV 同步 |
| 源 6084、strip=1、`sir≈6084`、LDIV h1v3（6088/1370/6084），但 `siw_h0≈480/3042` 或 `global_out` 半幅 | `H3OUT_SRC_FULL_OUT_HALF` | **H3′-out（输出侧半幅）**：查 MEM `ctx+0xD84`/RSZ `rsz_out`/`strip_info_w` 写者；R2 改输出侧（低风险） |
| 源与 strip 全宽、`siw/go≈960`，但 LDIV 仍 h2（3050/2052/3004） | `H3_LDIV_STALE` | **H3 变体**：LDIV 未跟随 h1v3；查 `ctx+0x3F8` 0x1E0 块构造者 |
| 全宽 h1v3 + Y 右半填充/0 | `H3_FULL_AT_RSZ_YC_FILL` | CE 配置全宽、缓冲右半空；偏 H3 数据半幅或显示链；核 Y 基址/stride/采样时刻（display apply）与 `--anchors` |
| 全宽 h1v3 + Y 右半有图 | `H3_FULL_AT_RSZ_YC_IMAGE` | CE 配置与缓冲均全宽 ⇒ CE 链上 H3/H3′-out 不成立；查显示面/VOU/MONI 或行为是否仍左半 |
| `OVW≈2418` | `LDIV_H1V1_OVW_2418` | h1v1 指纹/竖窗错配；查 SDM10 手改/窗口/影子来源 |
| `OVW≈1376` + h3 IHW/OHW0 | `LDIV_H3V3_MISMATCH` | h3v3 影子（2032/2028/1376） |
| RSZ 未命中、SEN 全宽 + LDIV h1v3 + Y 填/图 | `H3_FULL_AT_SEN_YC_FILL` / `_IMAGE` | 用 SEN+LDIV+D 判；RSZ 钩子未命中（arm 时机） |
| CE 未命中、仅 D/slot | `ENTRY_NOT_REACHED` / `D_ONLY_CE_MISS` | CE set_config 在本次窗口未执行；重装在流建立前 |
| D `W/H=3042/6064` | `D_PRECLAMP_3042`/`D_PRECLAMP_6084` | pre-clamp builder 输入异常（先核守卫/通道/cave） |
| 30p 组 D+slot=960 | `30P_CONTROL` | 30p 正对照；记录 RSZ/SEN/LDIV/D 与 60p 对照 |
| 全 0 / cave 不符 | `NO_HOOKS_HIT` / `PROBE_BLIND` | 查安装/触发/冷启动 |

- **Y/C 采样**：`d_yc_ok=1` 时 `d_y2/d_y5/d_y6`（Y 右半）与 `d_c2`（C 右端）全为填充（0/`0xffffffff`/`0x33…`）→ `Y_RIGHT_FILL`/`YBUF_RIGHT_FILL`；出现非填充非零 → `Y_RIGHT_IMAGE`/`YBUF_RIGHT_IMAGE`；`d_yc_ok=0` → `D_YC_SKIP`（样本无效，D 字段仍有效）。**不单独用 Y/C 断言 H3/H3′-out**。
- **H3 vs H3′-out 判据三件套**（同拍）：`entry+0x38 img_in.W`、`entry+0xA8 strip_info_r.h_pix[0]`、`entry+0xE8 strip_info_w.h_pix[0]` + `entry+0x94 global_out` + LDIV `OHW[0]`。H3：源/`strip_info_r`/LDIV 半；H3′-out：源 6084 但 `strip_info_w`/`global_out` 半。
- **不要沿用旧码**：`FD_W3042_SRC/FD_W6064_FULL/FD_H1718/FD_H1708`（v95geom 旧 FD 结论）与 PUB/GW 字段不在本包；本包没有 PUB/GW/FD 读数。

### 4.4 60p / 30p 对照表（回填）

| 项 | 60p 组 | 30p 组 |
|---|---|---|
| RSZ n / pipe_idx / guard_ok / uc_ptr / uc_state / uc_idx / uc_ptr_match / uc_pipe_match | | |
| RSZ img_in x/y/W/H；strip_num/target；sir0 (h0/v0/ofst0/h1)；siw0；go；fmt；head type/CID；flags；link0 usecase/upstream | | |
| SEN n / pipe_idx / guard_ok / ctx_ptr / in_frame W/H/stride / fmt / lrsb / hmix / ctx_cnt / usecase | | |
| SEN img_in W/H；sir0；strip_num/target | | |
| LDIV IHW / OVW / OHW[0] / OH[0..4] / OHW[1..2] / fp / profile / ch1..3 IHW,OVW | | |
| D n / ch / guard_ok / yc_ok / W×H / stride / rect / ybase/cbase | | |
| Y 7 点 + C 2 点；Yright/Cright fill/image | | |
| SLOT n / idx / guard_ok / W×H / stride / off / start | | |
| conclusion / codes / warnings / hypotheses / next | | |
| 行为（取景满/左半、文件分辨率、AF/PD、录 10 s 是否报错） | | |

### 4.5 结果出来后（决策建议，不在本任务执行）

- **`H3_SRC_HALF`**：H3 坐实（源/配置半幅）；离线追 `entry+0x30..3f`/`entry+0x138`/`ctx+0x3F8` 写者（重点 CE 外请求层 `0x9C5xxx`），评估 R1（配置/上游单变量）；退回 h2v2（`T0[46]=7`）只作行为对照，不作修复。
- **`H3OUT_SRC_FULL_OUT_HALF`**：H3′-out 坐实；追 MEM `ctx+0xD84` 5×16B 表 / `rsz_out` / `strip_info_w` 写者，评估 R2（输出侧低风险修法，保留 h1v3/PD/1080）。
- **`H3_LDIV_STALE`**：源/RSZ 已全宽但 LDIV 影子旧；先只读确认 `ctx+0x3F8` 构造者/写者，再评估只读回滚的影子字段（4B 仅候选，须先证源数据全宽）。
- **`H3_FULL_AT_RSZ_YC_FILL`**：核 Y 基址/stride 与采样时刻；若确为填充→H3 数据半幅或显示面只写半幅；结合 `--anchors`/重采样/行为。
- **`H3_FULL_AT_RSZ_YC_IMAGE`**：CE 链上 H3/H3′-out 不成立；转显示面/VOU/MONI 或行为侧确认左半是否仍复现。
- **`LDIV_H1V1_OVW_2418`**：查 SDM10 手改/窗口/影子来源（竖窗错配），属配置链，先修配置。
- **`ENTRY_NOT_REACHED`**：CE 钩子未命中；重装并在流建立前（或 preview/record 切换时）触发；先核对 `0xa7400c`/`0xa846a4` 调用条件。
- 不投清单（沿用 u182/u192/u200）：显示表 `0x1_1EAD8370`、VdOut、descB、`0x1_0FABD318`、PUB/GW、直接写 LDIV MMIO、h-mix 开关、row109.eSM、41×19/41×13 PD 网格。`T0[46]=7` 仅诊断。

## 5. 回读/证据/验收对账（上机时逐项打勾）

1. 安装前：`stage_v95geom3.py --plan-only` 输出批 A 3 desc（cave 864 + 2×4）、NEW 872、DESC 48；批 B 2 desc、NEW 8、DESC 32；`--apply --batch a` 后 `DONE=0x5A5AA5A5 STATUS=0 APPLIED=3`，`--batch b` 后 `APPLIED=2`；cave 与 4 站均 `pkg`；新洞预读全 0。
2. 回读：cave `0x4_1CA38900` 864 B 与 `cave_v95geom3_merged.bin` 一致；hook 字：RSZ `0x4_1D4AA00C=0x17D63A3D`、SEN `0x4_1D4BA6A4=0x17D5F8D0`、D `0x4_1DA62DA0=0x17BF574A`、SLOT `0x4_1D339680=0x17DBFD5D`；洞 `0x4_1A017800` 512 B。
3. `read_v95geom3.py` 输出：`cave.installed=true`；`rsz_n>0`、`sen_n>0`（60p 预期；若为 0 看 `ENTRY_NOT_REACHED`）；`d_n>0`、`slot_n>0`；`rsz_uc_ptr/sen_ctx_ptr/d_*/slot_*` 非 0 表明守卫通过；`d_yc_ok` 说明 Y/C 样本是否有效。
4. 数值同表记录：RSZ（img_in/strip/sir/siw/go/fmt/head/link）；SEN（img_in/sir/strip/inframe/fmt/lrsb/hmix）；LDIV（IHW/OVW/OHW0/OH1/OH4/OHW1..2/ch1..3/fp/profile）；D（W/H/stride/rect/base + Y/C 点）；SLOT（W/H/stride/off/start）；`conclusion/codes/warnings/hypotheses/next`。
5. 行为证据：取景是否左半（宽 3042/3032 vs 6064/6084）、录 10 s 文件分辨率/是否报错、AF/PD 现象；与读数同表记录。
6. 若 `PUB`（anchors）或行为与洞读数矛盾：先核 arm 时机/守卫/是否 warm boot 被 idle 覆盖；不要用静态锚点替代 live 洞。

## 6. 风险 / 安全（为什么安全）

- **只读探针**：4 处各改 1 条指令（B 到 cave）；cave 在镜像 stock 全 0 区 `0x2900`（断言）；不碰 loader/NAND/L96/启动区；**不写 NAND**。
- cave 只写洞 PA `0x4_1A017800`（行0-6）；每 stub 只写洞内字段，`dc civac`+`dsb ish` 覆盖；不写栈/S/cam/ctx/代码；exit 重放 stock 指令再 `B next`（SEN 重放栈清零、SLOT 重放 stp 改 SP 均为 stock 原语义）。
- 只用 x9–x17；`sp_writes=0`、`flagsets=0`、`site clobber live=0`、`flags_dead=4/4`、`footprint ok`；208 body 指令。
- **无 MMIO 读**；LDIV 只读 DRAM 影子 `ctx+0x3F8`；间接读守卫：RSZ entry/usecase、SEN entry 带高32∈{1,4}+低窗；SEN ctx、D、SLOT 带 `cbz`+高32∈{1,4}；Y/C 仅当 W/stride/顶字节窗通过后读 PA `0x4_40000000..0x4_5FFFFFFF`。
- 回滚=拔电池冷启动（清 DRAM cave/hooks/洞 + EL3 写桩；不改持久存储）。
- **风险/限制**：
  1. **与 25 个旧包同 cave/同洞**（最近 `v95geom2`/`v95pd4`）⇒ 任一 live 一律拒绝；**必须拔电池冷启动**；本包不内嵌 restore。
  2. **CE 钩子命中时机**：`0xA7400C`/`0xA846A4` 在模式建立/请求配置时执行；若在流建立后才 arm，可能 `rsz_n=sen_n=0`（`ENTRY_NOT_REACHED`）；计划要求服务模式装好后 warm power cycle 进普通模式，确保流建立时已挂载。若仍 0，需重装/切模式触发。
  3. **P 站未单独立**：由 D 站还原；P 原始 flags（+0x00/04/30..3a）未采。
  4. **cave 满**：864/872 B；未采 RSZ `global_in/downstream`、MEM `ctx+0xD84` 表、RSZ per-unit 表、`MEM ctx+0x688`、h-mix `begin_in+0xB34`、MMIO LDIV、ch0 OHW3..7/PMD/LRMD、ch1..3 OH/OHW；列入下一版。
  5. **Y/C 采样**：7+2 点、display apply 时刻；`d_yc_ok=0` 时不可用；`0xC_9F…` 窗口不读；不可单独定 H3/H3′-out。
  6. 计数非原子 RMW；判读用比例/量级/末次快照。
  7. 60p 组同时预览+录制；若 RSZ/SEN 快照跨态，记录首末/n；可另做 preview-only/record-only 子臂（各自冷启动重装）。
  8. 行为归因需同姿势（AF-C/目标动/F1.8、FULL 16:9 59.94p/29.97p）+ 截图/文件；本探针给几何/LDIV/Y-C 数值与调用路径，不直接给"左半是否复现"的行为结论。
  9. `--anchors` 在服务模式 idle 可能 0/旧值；只作旁证（usecase 表遍历亦为 idle 快照）。

## 7. 离线验收与复跑

```bash
cd work/s9port/probe/v95geom3
PY=../../../../.venv-mac/bin/python
$PY build_v95geom3.py
$PY unicorn_test.py                 # 37 PASS
$PY read_v95geom3.py --self-test    # 29 PASS
$PY read_v95geom3.py --gen-samples
$PY stage_v95geom3.py --offline-final  # 25 PASS
$PY stage_sim_test.py               # 30 PASS
```

- 合计：build 审计 + **121 PASS / 0 FAIL**（`SELFTEST_v95geom3.txt`）。
- 产物：`work/s9port/probe/v95geom3/`（build/read/stage/unicorn/stage_sim/README/NOTES/SELFTEST/samples）与本文件。

## 8. 交付与回填

- 探针包：`work/s9port/probe/v95geom3/`；上机计划：`work/round11/geom3_probe_plan.md`。
- 上机后建议回填：`work/round11/geom3_read_60p.json`、`geom3_read_30p.json`；在 round11 记录 RSZ/SEN/LDIV/D/SLOT 数值表、OVW 指纹、Y/C 采样、`conclusion/codes/warnings/hypotheses`、行为（取景/文件/AF/PD）；回填 `TODO.md`/`NEXT_PLAN` 时注明 `probe_hash` 与基线（361+T0+A0+SDM18+0x8E+NOP-1+NOP-2，无 A1）。
- **不要沿用 v95geom2 的 FD/PUB/GW 字段或 v95geom 的旧 FD 结论**；本包读数与判读见 `README_v95geom3.md` §5。

*本文件只写 `work/round11/geom3_probe_plan.md`；未改其它已有文件/目录（仅新建 `work/s9port/probe/v95geom3/` 与本文件）；未连相机、未运行 stage/apply、未写 NAND。*
