# round11 · v9.5-geom 上机计划：取景左半几何归属（PUB 发布几何 / FD 源宽 / GW 画布）

> 2026-12-16｜纯离线准备（**未连相机、未运行 `--apply`、未写 NAND**）。
> 探针包：`work/s9port/probe/v95geom/`（`probe_hash=5969ecce…e0b4`；cave **844/848 B** ≤872 B；洞 `0x17800..0x17A00`，**63 字段**；3 站点单批 A）。
> 依据：u158 `evf_left_half_deep.md`（最重要）、u164 `row109_audit.md`+`read_pre_evf.py`、u156 `sdm23_route.md`、u146 `h1v3_final_scope.md`、u155 `exit_probe_plan.md`、u163 `conv_probe_plan.md`、u157 `decompile_deep.md`、u159 `pd_value_drive.md`、443 §119.47。
> 上机 SOP 沿用 `exit_probe_plan.md` §3 与 `HANDOVER/真机测试标准流程-SOP.md`；详细站点/字段/审计/边界见 `work/s9port/probe/v95geom/README_v95geom.md`、`NOTES.md`、`SELFTEST_v95geom.txt`。

## 0. 一句话目标

服务模式 idle 读不到（`read_pre_evf.py` 实测 snapshot/movieCtx/drive eSM、publish、frame_desc 全 0/不可读）→ **必须 live 探针**。用同一支探针、同一姿势跑 **60p 组**（361+T0+A0+SDM18+0x8E+NOP-1+NOP-2，**无 A1**）与 **30p 组**（361 A/B→T0→A0，不装 SDM18/NOP/A1），回答：

1. **PUB**：独立发布入口 `0x956970→0x8AE9D0` 写到 `0x1_17053F10` 的 **h/v/W/H** 跟 **SDM10**（h/v=1/3、H=3408、W=6064）还是 **SDM18**（h/v=2/2、H=3416、W=6064）？flag/drive eSM/caller（`0x375194` vs `0x977858`）是什么？
2. **FD**：frame 消费者 `0x102C6E0` 读的 `desc+0x20/+0x24`（源 W/H）是 **3042/1718（或 3032/1708）** 还是 **6064/3408**？0..3 通道计数/首末如何？（H3 源侧 vs H3′ 下游）
3. **GW**：显示画布 `0x8AE420` 的 **flag、W/H/h/v、caller** 是什么？同一轮里 h/v 是否混用（1/3 vs 2/2）？末次调用者是否 g_write（`0x89B648`）？
4. **组合结论**（见 §4.4）：`SDM10_CONFIG_SRC3042` / `SDM18_CONFIG_SRC3042` / `SDM10_CONFIG_SRC6064` / `SDM18_CONFIG_SRC6064` / `*_FD_NONE` 等 → 决定下一步是 **B0（row109→42）**、**生产者/LDIV**、还是 **显示窗/VOU/CE**。
5. **30p 对照**：预期 h/v=1/1、H=4040、FD 6084/6064（或按实际）；判断 60p 异常是否模式相关。

## 1. 探针速览（站点/字节/哈希/验收）

- **3 站点单批 A**（4 desc）：`cave` + **PUB** `0x8AEB6C`（0x8AE9D0 ret 前；`ldp x21,x22,[sp,#0x10]`）+ **FD** `0x102C76C`（0x102C6E0 读 `[x19,#0x20]` 处）+ **GW** `0x8AE5F0`（0x8AE420 唯一收尾；`ldp x21,x22,[sp,#0x10]`）。
- 字节：cave **844 B code / 848 B payload**（limit 872，**余 24 B**）；洞 `0x17800..0x17A00`（8×64 B；PUB 行0-1、FD 行2-3、GW 行4；63 字段）；批 A NEW=**860 B** / DESC=**64 B**。
- 哈希：`probe_hash=5969ecce13c2805084659d120cf04d2653363d659f7c6a92249808bcc175e0b4`；`cave_sha256=55a89350…8ffcc`；`new_sha256 A=3627c929…80d4`；`desc_sha256 A=c2c4253a…d79b`；`exp_sha256 A=619e70dd…f4f9`。
- 离线验收：build 审计 + Unicorn **30** + read self-test **23** + stage offline **24** + stage_sim **35** = **112 PASS / 0 FAIL**。
- **同 cave 互斥**：本包 cave `0x2900` 与 `v95conv`（720B）、`v95drop`（并发新包，864B，同洞）、`v95exit`、`v95postgate`、`v95mini*`、`v94r*`、`v94a` 同址/同洞；**任一旧包/并发包 live 一律拒绝，必须拔电池冷启动**；本包不内嵌 restore。

| 站 | file | VA | stock | hook 字（LE） | next | cave 入口 |
|---|---|---|---|---|---|---|
| PUB | `0x8AEB6C` | `0x1_1D2E4B6C` | `ldp x21,x22,[sp,#0x10]`（`f55b41a9`） | `0x17DD4F65`（`654fdd17`） | `0x8AEB70` | `0x1_1CA38900` |
| FD | `0x102C76C` | `0x1_1DA6276C` | `ldr w3,[x19,#0x20]`（`632240b9`） | `0x17BF58A8`（`a858bf17`） | `0x102C770` | `0x1_1CA38A0C` |
| GW | `0x8AE5F0` | `0x1_1D2E45F0` | `ldp x21,x22,[sp,#0x10]`（`f55b41a9`） | `0x17DD513D`（`3d51dd17`） | `0x8AE5F4` | `0x1_1CA38AE4` |

## 2. 离线核实（先读，决定判读）

1. **PUB `0x8AEB6C`**：`0x8AE9D0` 唯一 ret `0x8AEB7C`（PROLOGUE `stp x19,x20,[sp,#-0x160]!`）；发布基址 literal `0x8AEB98=0x1_17053F10`（x19）；`0x8AEB04` W、`0x8AEB08` h/v、`0x8AEB1C` H、`0x8AEB30/34` 偏移、`0x8AEB3C..68`（mode≠0x1002）叠加 `0x886E60` 修正；flag `0x8AEA40 strb w22,[0x1_17053EFC]`；`0x956970` 在 `0x956A6C b 0x8AE9D0` 尾调用，caller = `0x375194`/`0x977858`（返回地址 `0x375198`/`0x97785C`，存于 `0x8AE9D0` 的 `[sp+0x38]`）。
   - 实测字段：`0x1_17053F10` +0x00 偏移 x、+0x04 偏移 y、+0x08 W、+0x0C H、+0x10 h、+0x14 v、+0x18..+0x24 另一结构副本（`0x1_17053F28` 起）。
   - 判读：`1/3, W=6064, H=3408` → 跟 **SDM10**；`2/2, W=6064, H=3416` → 跟 **SDM18**；`1/3, H=4026` → SDM23；`1/1, H=4040` → 30p/SDM10 类。
2. **FD `0x102C76C`**：`0x102C6E0` 唯一 BL 调用者 `0x102D350`（`0x102D120` 内；`w0=channel`）；`0x102C704 mov x19,x1`（desc）、`0x102C708 mov w22,w0`（channel）；`0x102C76C ldr w3,[x19,#0x20]`（W）、`0x102C784 ldr w2,[x19,#0x24]`（H）；`0x102C770` 起以 W/H 算 plane 地址。stub 采 `+0x20/+0x24` 后重放 `ldr w3,[x19,#0x20]`。
   - **desc 语义 caveat（u169 核实）**：`0x102C6E0` 的 desc（x19）是 `0x102D120` 栈上 0x80B 描述符（`0x102C4D0` 由 per-channel state `0x1_1CE047B8` 裁剪/拷出），非直接表项；表 `0x1_0FABD318`（getter `0x1023CA0`/setter `0x1024960`）存 4×u64 通道参数，`0x102D120` 经 `0x10249E0` 取用。**本包采的是消费者实际使用的 desc W/H**，对 H3/H3′ 直接有效：W/H=3042/1718（或 3032/1708）⇒ H3 源 3042；=6064/3408 ⇒ H3′ 全宽源。`--anchors` 另读表 4 qword 旁证。
3. **GW `0x8AE5F0`**：`0x8AE420` 唯一 ret `0x8AE600`；`0x8AE410` 写 flag 结构（`+0` flag、`+0x10` drive_info）；`0x8AE480/494` 写 W/H 到 `[x19+0x14/+0x18]`；`0x8AE49C/4A4` h/v；`0x8AE4B4/4BC` 偏移；`0x8AE434` 存 x30 到 `[sp+0x30]`。调用者 = `0x89B644`(g_write) / `0x8AD008` / `0x8B3558`（返回地址 `0x89B648`/`0x8AD00C`/`0x8B355C`）。
   - 采：flag、flag=1 时 drive eSM、geom offx/offy/W/H/h/v、caller LR、h/v 直方图（1/3、2/2、其它）、flag1/flag0 计数。
4. **守卫/安全**：所有间接读前 `cbz` + 高32∈{1,4} + 低窗（stack 0x08..0x7F / drive 0x08..0x2F / pub 0x170xxxxx）；无 MMIO；不写 S/cam/ctx/栈/代码/NAND；cave 只写洞；每行 `dc civac`+`dsb ish`；`sp_writes=0`、`flagsets=0`、`site clobber live=0`、`flags-dead=3/3`、`touched==cleaned`。
5. **旧包 gate**：stage 会识别 `v95conv/v95exit/v95postgate/v95mini6/.../v94a`（13 个）并拒绝；`v95drop`（并发新包，同 cave/洞）未嵌入 prev，若其 live 会按未知 cave 拒绝；均需拔电池冷启动。

## 3. 上机臂与命令（2 组，各自拔电池冷启动）

> 通用红线：**只读探针；不写 NAND；禁 PLAY+半快门；异常（黑屏/掉线/震动/USB 超时）立即拔电池**。
> 每个 `--apply` 包：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同 boot 内完成。
> **拔电池清 DRAM/写桩/洞**；`v95conv` / `v95drop` / `v95exit` 与 `v95geom` 同址互斥；**2 组各自拔电池冷启动**（否则 cave/hooks/洞计数混入）；不要与 `v95conv`/`v95drop` 同轮混装。
> 服务模式进入/退出、G1 装桩、各补丁包命令与 `exit_probe_plan.md` §3.1 完全一致；warm 电源周期（不拔电池）沿用其 SOP（清 EL3 写桩、保留 DRAM 探针/计数）。

### 3.1 通用前置（每组开头都执行）

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（清 DRAM cave/hooks/洞 + EL3 写桩；v95geom 与 v95conv/v95drop/v95exit 等同址互斥）
# 1) 进入服务模式 → G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
```

### 3.2 组 A：60p（主判；配置=361+T0+A0+SDM18+0x8E+NOP-1+NOP-2，**无 A1**）

顺序：拔电池冷启动 → 服务模式 → G1 装桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 → NOP-2（**无 A1**）→ 本包单批 A → 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：**预览 10 s（AF-C 不半按 / 目标动 / F1.8）→ 录 10 s（AF-C 不半按 / 目标动 / F1.8）→ 停止** → 电源周期（不拔电池）→ 服务模式 → 读。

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

# 8) 本包单批 A（cave+3 站；4 desc；NEW=860 B；cave=848 B）
cd work/s9port/probe/v95geom
$PY stage_v95geom.py --plan-only
$PY stage_v95geom.py --apply --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；cave=pkg；3 站点=pkg；新洞预读全 0。
#   说明：A+B+T0 常 t0_63=0xFFFF ⇒ 需 --allow-baseline-mismatch；正常取景/录制不要加 --allow-stale。

# 9) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p
#    → 预览 10 s（AF-C 不半按 / 目标动 / F1.8）→ 录 10 s（AF-C 不半按 / 目标动 / F1.8）→ 停止
# 10) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读
$PY read_v95geom.py --apply --mode 60p --out <workdir>/work/round11/geom_read_60p.json
# 可选（仅旁证；idle 可能 0/旧值）：加 --anchors
```

> 说明：60p 组同时覆盖预览与录制；若 PUB/GW 的 last 与 hist 出现跨态歧义，可另做 60p-preview-only / 60p-record-only 两个子臂（各自额外拔电池冷启动重装），但**先做本 2 组**。PUB/GW 的 `gw_caller_lr`、`gw_hv13_n/hv22_n`、`fd_cnt0..3` 与 `pub_caller_lr` 可帮助分离。

### 3.3 组 B：30p 对照（361 A/B→T0→A0；不装 SDM18/NOP/A1）

顺序：**拔电池冷启动 → 服务模式 → G1 装桩 → 361 A/B → T0 → A0（不装 SDM18/NOP/A1）→ 本包单批 A → 电源周期 → 普通模式 FULL 16:9 29.97p：预览 10 s → 录 10 s → 停止 → 电源周期 → 服务模式 → 读**。

```bash
# 0) 拔电池冷启动；1) 服务模式 → G1 装桩
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B → 3) T0 → 4) A0（同 60p 臂；不装 SDM18/NOP-1/NOP-2/A1）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) 本包单批 A
cd work/s9port/probe/v95geom
$PY stage_v95geom.py --apply --wait-done 60 --allow-baseline-mismatch
# 6) 电源周期（不拔电池）→ 普通模式 FULL 16:9 29.97p → 预览 10 s → 录 10 s → 停止
# 7) 电源周期 → PLAY+AF-ON 服务模式 → 读
$PY read_v95geom.py --apply --mode 30p --out <workdir>/work/round11/geom_read_30p.json
```

- 2 组必须**各自拔电池冷启动重装**（同 boot 累计会混；新洞预读须全 0）。时间只够 1 组时优先 **组 A（60p）**；30p 对照后补。
- 录后回读：cave `0x4_1CA38900` 起 848 B = 本包（`cave_v95geom_merged.bin`）；3 站点 hook 字：PUB `0x4_1D2E4B6C=0x17DD4F65`、GW `0x4_1D2E45F0=0x17DD513D`、FD `0x4_1DA6276C=0x17BF58A8`；洞 `0x4_1A017800` 起 512 B。`read_v95geom.py` 会读 cave 并判 `PROBE_BLIND`。
- 若需确认 `read_pre_evf` 在 idle 的 0 值，可同会话加 `--anchors` 对照（anchor 只作旁证，不能替代 live 洞）。

## 4. 判读速查

> 先看 `conclusion` / `codes` / `reasons` / `warnings` / `hypotheses` / `next` 与 `[BAR]` 行；`cave.installed=false→PROBE_BLIND`；洞全 0→`NO_HOOKS_HIT`；PUB=0 而 FD/GW>0→`ENTRY_NOT_REACHED`；`guard_bad>0` 看 warnings。

### 4.1 有效性与对账

- `PUB n` = `0x8AE9D0` 收尾命中；`GW n` = `0x8AE420` 收尾命中；`FD n` = `0x102C76C` 命中（`sum_ch ≈ fd_n`；差 = channel>3/非原子）。
- PUB/GW 均命中的话，比较末次几何：`PUB_GW_AGREE`（h/v/W/H 全等）或 `PUB_GW_DIFF`（warning 会列两者）。
- GW 直方图：`gw_hv13_n + gw_hv22_n + gw_hvother_n ≈ gw_n − gw_guard_bad`；`gw_flag1_n + gw_flag0_n ∈ [gw_n−gw_guard_bad, gw_n]`（drive 守卫失败仍计 flag、不计 hv）。
- 计数非原子，判读用比例/量级；单次 `PUB` 只有 last+计数（无直方图），`GW` 有 h/v 直方图，`FD` 有 per-channel 计数+首末。
- **外设/锚点**：`--anchors` 的 `pub_*`、`row109_esm`、`t0_42/46/52`、表 4 qword、snapshot/movieCtx eSM 只作旁证（idle 可能 0/旧值）。

### 4.2 PUB：config 跟谁（第一判据）

| PUB 读数（`0x1_17053F10`） | codes | 判读 |
|---|---|---|
| h/v=`1/3`、W=6064、H=3408（+ `pub_flag` 任意、`pub_esm` 看 46/42） | `PUB_HV_13_SDM10` + `PUB_H_3408` + `PUB_W_6064` | 发布 config 跟 **SDM10（h1v3）**；`pub_esm=46` 支持 snapshot/row109 路。 |
| h/v=`2/2`、W=6064、H=3416 | `PUB_HV_22_SDM18` + `PUB_H_3416` | 发布 config 跟 **SDM18（h2v2）**；`pub_esm=42` 支持 movieCtx 路。 |
| h/v=`1/3`、H=4026 | `PUB_OTHER`（H=4026 未单列 code） | SDM23 类（345 诊断态）；若真出现按 u156 读文件/颜色/PD。 |
| h/v=`1/1`、H=4040 | `PUB_H_4040` + `PUB_HV_11_RAW` | 30p/SDM10 类（30p 组预期）。 |
| 其它 | `PUB_OTHER` | 核对 T0/row/T0[42/46]/SDM10 基线；看 `pub_mode`、`pub_sec*`、`pub_off_*`。 |

- `pub_flag`：`0x956970` 在 `0x956A4C` 把 `w3=w22`（=0x956988 返回）传给 0x8AE9D0；`0x8AEA40` 写 `0x17053EFC`。flag=1/0 的含义需结合 `0x956970` 调用者上下文（`0x375194`/`0x977858`）；本包记录 `PUB_FLAG1/0` 与 `pub_argflag`。
- `pub_caller_lr`：`0x375198`（`0x375194` BL 0x956970）→ `PUB_CALLER_375194`；`0x97785C` → `PUB_CALLER_977858`；其它 → `PUB_CALLER_OTHER`。
- `pub_esm`：46（snapshot/row109 族）→ `PUB_ESM_46`；42（movieCtx 族）→ `PUB_ESM_42`；其它 → `PUB_ESM_OTHER`。若 0 且 `pub_drive_bad>0`，看 warnings。

### 4.3 FD：源宽（H3 vs H3′）与 GW 画布

| FD 读数（`desc+0x20/+0x24`） | codes | 判读 |
|---|---|---|
| 任一通道末次 W=3042（或 3032）、H=1718（或 1708） | `FD_W3042_SRC` + `FD_W3042_EXACT`/`FD_W3032_HACT` + `FD_H1718`/`FD_H1708` | **H3 源侧 3042**：消费者拿到的源就是半幅（h2v2 行/源窗）；即使 config 为 6064 也会左半。 |
| 所有命中通道 W=6064、H=3408（或 3416/4040） | `FD_W6064_FULL` + `FD_H3408`/`FD_H3416` | **H3′ 全宽源**：源描述符 6064；若仍左半，病灶在显示窗/VOU/CE 或缓存写侧（或 config 侧）。 |
| 通道间 W/H 不同（`wvals`/`hvals` 多个值） | `FD_W_MIXED` + `FD_MIXED_CH` | 不同 channel 描述符不同（可能多路/多平面）；看每通道首末与 `fd_last_ch`/`fd_last_desc`。 |
| 无命中（`fd_n=0`） | `FD_NONE` | `0x102C6E0` 在 60p 主流程未走；以 PUB+GW 判 config/画布；H3/H3′ 改由锚点/下包。 |

- 若 `fd_bad>0` 或 `sum_ch != fd_n`：看 warnings（channel>3/守卫失败/非原子）；`fd_last_desc_lo/hi` 应构成高32∈{1,4} 的栈地址（`fd_last_desc_ok`）。
- **GW 画布**：`GW_HV_13`（h1v3）/`GW_HV_22`（h2v2）/`GW_HV_MIXED`（两者都有）/`GW_HV_OTHER`；`gw_flag1_n`/`gw_flag0_n`；`gw_caller_lr` → `GW_CALLER_GWRITE`（0x89B648）或 `GW_CALLER_OTHER`（0x8AD00C/0x8B355C）。
  - `GW_HV_MIXED` ⇒ 同轮 A/D 请求交替写不同画布；结合 `gw_hv13_n`/`gw_hv22_n` 比例与 PUB/GW 是否 agree 判断谁主导。
  - `GW_CALLER_GWRITE` ⇒ 末次显示画布来自 g_write（monitor→g_write→0x8AE420）；`GW_CALLER_OTHER` ⇒ 末次来自 0x8AD008/0x8B3558（读码/capture 类），需查调用频次（本包只存末次）。

### 4.4 结论树（60p 主判）

| 组合 | conclusion | 含义/下一步 |
|---|---|---|
| PUB SDM10（1/3,3408）+ FD 3042 | `SDM10_CONFIG_SRC3042` | config 跟 SDM10、源 3042 ⇒ H-merge/源侧不匹配。**下一步：u158 B0（row109.eSM 46→42，4B，PA `0x4_1EAD64B0`）或生产者 LDIV/h-mix**；先看 GW 是否 `GW_HV_MIXED`/`GW_CALLER_GWRITE`；若 GW 也 1/3，显示窗只是被 3042 源填不满。 |
| PUB SDM18（2/2,3416）+ FD 3042 | `SDM18_CONFIG_SRC3042` | config 已跟 SDM18（h2v2）、源仍 3042 ⇒ 源/生产者/源窗侧；**B0 不再是首选**。下一步：查 LDIV/h-mix（`begin_in+0xB34`、`begin_res+0x08/09`、CE pipe `+0x2CC/+0x430`）/VOU 源窗/缓冲右半。 |
| PUB SDM10 + FD 6064 | `SDM10_CONFIG_SRC6064` | config h1v3、源全宽 ⇒ 若取景仍左半，转显示窗/裁剪（源全宽被 3042 窗裁）；看 GW W/H、VOU/DISP 源窗、CE 裁剪；若取景满，左半已消失。 |
| PUB SDM18 + FD 6064 | `SDM18_CONFIG_SRC6064` | config+源全宽 ⇒ 若仍左半，病灶在显示窗/VOU/CE 或缓存写侧；看 GW W/H/h/v 与 caller。 |
| PUB 命中 + FD=0 | `CONFIG_*_FD_NONE` | PUB 已判 config；FD consumer 未走；H3/H3′ 需锚点或下包（VIF 设置 `0x1039990`/其它 consumer）。 |
| 30p | `30P_CONTROL` + `30P_HV_11_H4040`（若 1/1,4040）+ `30P_FD_6064`/`30P_FD_3042`/`30P_FD_NONE` + `30P_CONTROL_OK` | 正对照；记录实际值，与 60p 同项对照。 |
| 全 0 / cave 不符 / PUB=0 | `NO_HOOKS_HIT` / `PROBE_BLIND` / `ENTRY_NOT_REACHED` | 查安装、触发、模式、cave 回读；`PROBE_BLIND` 先重装/冷启动。 |

### 4.5 60p / 30p 对照表（回填）

| 项 | 60p 组 | 30p 组 |
|---|---|---|
| PUB n / mode / argflag / flag / esm / caller / guard_bad / drive_bad | | |
| PUB 0x17053F10：offx/offy/W/H/h/v；sec0..3 | | |
| FD n / bad / sum_ch / ch0..3 n | | |
| FD ch0..3 首末 W/H；last_desc；last_W/H | | |
| GW n / guard_bad / flag / esm / offx/offy/W/H/h/v / caller | | |
| GW hist：flag1/flag0；hv(1/3, 2/2, other)；PUB/GW agree | | |
| conclusion / codes / warnings | | |
| 行为（取景满/左半、文件分辨率、AF/PD、录 10 s 是否报错） | | |

### 4.6 结果出来后（决策建议，不在本任务执行）

- `SDM10_CONFIG_SRC3042`：优先 **B0（row109.eSM 46→42，4B）**（u158：当前 SDM18 原厂 h2v2，B0 把活动行解析到 eSM42→T0[42]=18→SDM18 h2v2；先读 `0x4_11F2BDC4`/`0x4_15D28F74` 确认 snapshot/movieCtx eSM）；备选生产者探针（LDIV/h-mix）。
- `SDM18_CONFIG_SRC3042` / `CONFIG_SDM18_FD_NONE`：转生产者/LDIV + VOU 源窗；B0 非首选。
- `*_SRC6064`：转显示窗/VOU/CE 裁剪与缓存写侧；同时检查 GW 画布 W/H 与调用者。
- FD=0：下一包在 VIF 设置 `0x1039990`/getter `0x1023CA0` 处加读点，或读 `0x102D120` 的 per-channel state `0x1_1CE047B8` 源 W/H。

## 5. 回读/证据/验收对账（上机时逐项打勾）

1. 安装前：`stage_v95geom.py --plan-only` 输出 4 desc、cave 848、NEW 860；`--apply` 后 `DONE=0x5A5AA5A5 STATUS=0 APPLIED=4`；`cave=pkg`、3 站=`pkg`；新洞预读全 0。
2. 回读：cave `0x4_1CA38900` 848 B 与 `cave_v95geom_merged.bin` 一致；hook 字正确；洞 `0x4_1A017800` 512 B。
3. `read_v95geom.py` 输出：`cave.installed=true`；`pub_n>0`、`gw_n>0`（60p 预期；除非该轮未走）；`fd_n` 记实际；`guard_bad=0`（若非 0 看 warnings；若大面积 guard 失败说明窗/cave 问题，先别下结论）。
4. 行为证据：取景是否左半（以 u158 判据：宽 3042/3032 vs 6064/6084）；录 10 s 文件分辨率/是否报错；AF/PD 现象；与 PUB/FD/GW 数值同表记录。
5. 若 `PUB_GW_DIFF`：分别记录 PUB 与 GW 的 `caller_lr`（PUB 0x375198/0x97785C；GW 0x89B648/0x8AD00C/0x8B355C）与 `gw_hv13_n/hv22_n`，判断是否“发布路径跟 SDM10、画布路径跟 SDM18”或相反。

## 6. 风险 / 安全（为什么安全）

- **只读探针**：3 处各改 1 条指令（B 到 cave）；cave 在镜像 stock 全 0 区 `0x2900`（断言）；不碰 loader/NAND/L96/启动区；**不写 NAND**。
- cave 只写洞 PA `0x4_1A017800`（实际用行0-4 = `0x17800..0x1793F`）；每 stub 只写洞内字段，`dc civac`+`dsb ish` 覆盖；不写栈/S/cam/ctx/代码；exit 重放 stock 指令再 `B next`。
- 只用 x9–x17；`sp` 写 0、`flagsets` 0、`site clobber live` 0、`flags_dead` 3/3、`footprint ok`、205 body 指令。
- **无 MMIO 读**；所有读为 DRAM 固定地址/栈/寄存器：published `0x1_17053F10`（经 x19 字面量守卫）、drive_info（x21/[x22+0x10] 守卫）、desc（x19 守卫）、stack（x19/x22/[sp+…]）。无任意指针解引用/无间接调用。
- 回滚=拔电池冷启动（清 DRAM cave/hooks/洞 + EL3 写桩；不改持久存储）。
- **风险/限制**：
  1. cave `0x2900` 与 `v95conv`/`v95drop`/`v95exit`/`v95postgate`/`v95mini*`/`v94r*`/`v94a` 互斥；`v95drop` 是 01:23 并发新包（同 cave/洞），本包未嵌入其 prev；任一 live 一律拒绝（未知 cave 也拒绝）⇒ **必须拔电池冷启动**；本包不内嵌 restore。
  2. `PUB` 只有 last+计数，无 h/v 直方图；`GW` 有 h/v 直方图但 caller 仅末次；`FD` 只采 0x102C6E0 一个 consumer。若 60p 主流程不走该 consumer，FD 判读需靠锚点/下包。
  3. **FD desc 语义**：采的是 0x102D120 栈上 0x80B 描述符（消费者实际使用）的 +0x20/+0x24，不是表 `0x1_0FABD318` 的裸 qword；若需证明表→state→desc 的数值传递，下包在 0x102D1e4/0x102C4D0 或 0x1039990 加读点。
  4. 计数非原子 RMW，可能丢少量更新；判读用比例/量级。
  5. 60p 组同时预览+录制；若 PUB last 与 GW hist 跨态歧义，再做 preview-only/record-only 子臂。
  6. 行为归因需同姿势（AF-C/目标动/F1.8、FULL 16:9 59.94p/29.97p）+ 截图/文件；本探针给几何数值与调用者，不直接给“左半是否复现”的行为结论。
  7. `--anchors` 在服务模式 idle 可能 0/旧值（u164 实测）；只作旁证。

## 7. 交付与回填

- 探针包：`work/s9port/probe/v95geom/`（build/read/stage/unicorn/stage_sim/README/NOTES/SELFTEST/samples）。
- 上机后建议回填：
  - `work/round11/geom_read_60p.json`、`geom_read_30p.json`（2 组）；
  - 在 round11 记录：`PUB n/mode/flag/esm/caller/off/W/H/h/v/sec`；`FD n/bad/ch0..3 首末/last_desc`；`GW n/flag/esm/caller/off/W/H/h/v/hv 直方图/flag1/flag0`；`samples` 与 `conclusion/codes/warnings`；行为（取景/文件/AF/PD）。
  - 对照 u158 §5 判读树与 §0 结论；回填 `TODO.md`/`NEXT_PLAN` 时注明 `probe_hash` 与基线（361+T0+A0+SDM18+0x8E+NOP-1+NOP-2，无 A1）。
- 离线复跑：
  ```bash
  cd work/s9port/probe/v95geom
  PY=../../../../.venv-mac/bin/python
  $PY build_v95geom.py
  $PY unicorn_test.py
  $PY read_v95geom.py --self-test
  $PY stage_v95geom.py --offline-final
  $PY stage_sim_test.py
  ```

*本文件只写 `work/round11/geom_probe_plan.md`；未改其它已有文件/目录（仅新建 `work/s9port/probe/v95geom/` 与本文件）；未连相机、未运行 stage/apply、未写 NAND。*
