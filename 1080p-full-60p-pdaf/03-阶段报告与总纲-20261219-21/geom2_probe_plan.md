# round11 · v9.5-geom2 上机计划：修正 FD 读点（desc+0x50/+0x54 真 W/H）+ PUB/GW 保留 + Y 右半采样

> 2026-12-16｜纯离线准备（**未连相机、未运行 `--apply`、未写 NAND**）。
> 探针包：`work/s9port/probe/v95geom2/`（`probe_hash=6fd2f6ed…dfe1`；cave **864/864 B** ≤872 B；洞 `0x17800..0x17A00`，**78 字段**；3 站单批 A）。
> 依据：u174 `fd_source_geom.md`（最重要）、u158 `evf_left_half_deep.md`、u169/v95geom、u164 `row109_audit.md`、u156 `sdm23_route.md`、442/443/417、`geom_probe_plan.md`。
> 上机 SOP 沿用 `exit_probe_plan.md` §3 与 `HANDOVER/真机测试标准流程-SOP.md`；站点/字段/审计/边界见 `work/s9port/probe/v95geom2/{README_v95geom2.md,NOTES.md,SELFTEST_v95geom2.txt}`。

## 0. 一句话目标

v95geom 的 FD 站读错了 `desc+0x20/+0x24`（Y/C 行 stride，不是源 W/H）。本包只改 FD 站数据字段（PUB/GW 字段与判读原样保留），用同一支探针、同一姿势跑 **60p 组**（361+T0+A0+SDM18+0x8E+NOP-1+NOP-2，**无 A1**）与可选 **30p 组**（361 A/B→T0→A0），回答：

1. **PUB**（同 v95geom）：`0x1_17053F10` 的 h/v/W/H 属哪套 SDM（SDM10 `1/3,6064,3408` / SDM18 `2/2,6064,3416` / SDM7 `2/2,6064,4024` / SDM23 `1/3,6064,4026` / SDM5 idle `3/3,6060,4026` / 30p `1/1,6064,4040`）；`pub_caller_lr` 区分 0x375194（模式更新）vs 0x977858（输出查询）。
2. **FD**（**修正**）：`0x102C6E0` desc 的 `+0x50/+0x54` 真实 W/H 是 **960×640/540（显示链缩放画布）**、**4K 4096×2160**、还是 **3042/3032/6064（VIF 层半幅/全宽）**？`+0x20/+0x24` 是否恒为 stride（0x600/0x4000，旁证）？`+0x40/+0x44`、`+0x60/+0x64`、rect、`+0x4C`、Y/C base、desc 指针、ch0..3 首末如何？
3. **Y 右半采样**（bonus）：`Ybase+strideY/2`、`+0x200`、`+0x100` 三点是填充/0（0/0xffffffff/0x33…）还是非填充非零？是否被守卫跳过（`fd_y_bad`）？
4. **GW**（同 v95geom）：`0x8AE420` 画布 flag/W/H/h/v/caller；同轮是否混用 1/3、2/2、flag0 显示表 1/1；末次 caller 是否 g_write（0x89B648）。
5. **组合结论**（§4.4）：`SDM10_CONFIG_DISP960` / `SDM18_CONFIG_DISP960` / `SDM10_CONFIG_FD_SRC3042` / `SDM18_CONFIG_FD_SRC3042` / `*_FD_SRC6064` / `*_FD_4K` / `*_FD_NONE` / `CONFIG_SDM5_IDLE` → 明确 3042 在哪一层、下一步是 B0/上游生产者/显示窗。

## 1. 探针速览（站点/字节/哈希/验收）

- **3 站点单批 A**（4 desc）：`cave` + **FD** `0x102C76C`（stock `ldr w3,[x19,#0x20]`；cave off 0，行2-4）+ **PUB** `0x8AEB6C`（stock `ldp x21,x22,[sp,#0x10]`；off 0x140，行0-1）+ **GW** `0x8AE5F0`（stock `ldp x21,x22,[sp,#0x10]`；off 0x218，行5）。
- 字节：cave **864 B code / 864 B payload**（limit 872，**余 8 B**）；批 A NEW=**876 B** / DESC=**64 B**；洞 `0x17800..0x17A00`（8×64 B；**78 字段**）。
- 哈希：`probe_hash=6fd2f6ed28a5da8c5aa35a1b6d6664d9fe73bc46b336847d82acec196ae6dfe1`；`cave_sha256=04cdf964…94006`；`new_sha256 A=46efe28b…dd53`；`desc_sha256 A=60c09ac2…9060`；`exp_sha256 A=97177812…fa491`。
- 离线验收：build 审计 + Unicorn **37** + read self-test **26** + stage offline **26** + stage_sim **38** = **127 PASS / 0 FAIL**。
- **同 cave/同站点互斥**：本包 cave `0x2900` 与 **`v95geom`（同 3 站/同洞，最危险）**、`v95drop`、`v95conv`、`v95exit`、`v95postgate`、`v95mini*`、`v94r*`、`v94a` 同址；**任一旧包 live 一律拒绝，必须拔电池冷启动**；本包不内嵌 restore。

| 站 | file | VA | stock | hook 字（LE） | next | cave 入口 |
|---|---|---|---|---|---|---|
| FD | `0x102C76C` | `0x1_1DA6276C` | `ldr w3,[x19,#0x20]`（`632240b9`） | `0x17BF5865`（`6558bf17`） | `0x102C770` | `0x1_1CA38900` |
| PUB | `0x8AEB6C` | `0x1_1D2E4B6C` | `ldp x21,x22,[sp,#0x10]`（`f55b41a9`） | `0x17DD4FB5`（`b54fdd17`） | `0x8AEB70` | `0x1_1CA38A40` |
| GW | `0x8AE5F0` | `0x1_1D2E45F0` | `ldp x21,x22,[sp,#0x10]`（`f55b41a9`） | `0x17DD514A`（`4a51dd17`） | `0x8AE5F4` | `0x1_1CA38B18` |

## 2. 离线核实（先读，决定判读）

1. **FD 为什么改**：u174 三重证明 `0x102C76C` 读的 `desc+0x20/+0x24` 是 Y/C 行 stride（真机 `0x600/0x600`、`0x102CDA0` 64B 对齐校验、地址=base+行×stride）。真实 W/H 在 `0x102C838 ldp w3,w2,[x19,#0x50]`；`+0x40/+0x44`、`+0x60/+0x64`、`+0x58..+0x67` 是其它尺寸/矩形字段；`0x102C4D0` 只裁 `+0x50/+0x54/+0x60/+0x64`，不碰 `+0x20/+0x24`。
2. **本包 FD 采点**：仍在 `0x102C76C`（x19=desc、w22=ch、全字段可达；重放 stock 后回 `0x102C770`），采 `+0x50/+0x54`、`+0x20/+0x24`（stride 旁证）、`+0x40/+0x44`、`+0x60/+0x64`、`+0x58..+0x67`、`+0x4C`、`+0x10/+0x18` Y/C base、desc 指针、ch；ch0..3 计数 + 首末 `+0x50/+0x54`；Y 右半 3 点采样（`Ybase+strideY/2`、`+0x200`、`+0x100`）。
3. **Y 采样守卫**：strideY/2 < 0x8000 且采样地址 `>>24 ∈ [0x440,0x45F]`（PA `0x4_40000000..0x4_5FFFFFFF`）；否则跳过并 `fd_y_bad++`；无 MMIO/无写。
4. **PUB/GW**：同 v95geom（`0x8AEB6C`/`0x8AE5F0`；字段/判读/caller/eSM/直方图不变；GW 洞偏移 +0x40）。PUB 新增 SDM7/SDM23/SDM5/30p 判读；GW 明确 flag0 显示表 1/1 与混用正常。
5. **审计**：无 MMIO、无裸指针；所有间接读前 `cbz`+高32∈{1,4}+低窗；Y 采样另加 stride/地址窗；只写洞 `0x17800..0x1793F`（行0-5）与 cave 864/872 B；不写栈/S/cam/ctx/代码/NAND；每行 `dc civac`+`dsb ish`；`sp_writes=0`、`flagsets=0`、`site clobber live=0`、`flags_dead=3/3`、`footprint=True`。

## 3. 上机臂与命令（2 组，各自拔电池冷启动）

> 通用红线：**只读探针；不写 NAND；禁 PLAY+半快门；异常（黑屏/掉线/震动/USB 超时）立即拔电池**。
> 每组：服务模式 → G1 装 EL3 写桩（`RESULT: PASS`）→ 补丁序列 → 本包单批 A（ARM→快门）→ 电源周期（不拔电池）→ 取景/录制 → 电源周期 → 服务模式读。
> **`v95geom` 与 `v95geom2` 同 cave/同 3 站/同洞**：若机身刚跑过 v95geom，**必须先拔电池冷启动**再装本包；`v95drop`/`v95conv`/`v95exit` 等旧包同理。
> 服务模式进入/退出、G1 装桩、补丁包命令与 `exit_probe_plan.md` §3.1 一致；warm 电源周期（不拔电池）沿用其 SOP。

### 3.1 通用前置

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（清 DRAM cave/hooks/洞 + EL3 写桩；尤其 v95geom 同址）
# 1) 进入服务模式 → G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
```

### 3.2 组 A：60p（主判；补丁序列同 v95geom：361+T0+A0+SDM18+0x8E+NOP-1+NOP-2，**无 A1**）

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

# 8) 本包单批 A（cave+3 站；4 desc；NEW=876 B；cave=864 B；FD/PUB/GW 顺序）
cd work/s9port/probe/v95geom2
$PY stage_v95geom2.py --plan-only
$PY stage_v95geom2.py --apply --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；cave=pkg；3 站点=pkg；新洞预读全 0。
#   说明：A+B+T0 常 t0_63=0xFFFF ⇒ 需 --allow-baseline-mismatch；正常取景/录制不要加 --allow-stale。

# 9) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p
#    → 预览 10 s（AF-C 不半按 / 目标动 / F1.8）→ 录 10 s（AF-C 不半按 / 目标动 / F1.8）→ 停止
# 10) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读
$PY read_v95geom2.py --apply --mode 60p --out <workdir>/work/round11/geom2_read_60p.json
# 可选（仅旁证；idle 可能 0/旧值）：加 --anchors
```

> 60p 组同时覆盖预览与录制；若 FD 首末出现 960×540→960×640（或反之），记录首末与 `fd_last_ch`；若 PUB 末次为 `3/3 6060×4026`（SDM5 idle），看 warnings 并按 §4.4 确认是否 warm boot 被 idle 覆盖。若需分离 preview/record 可另做子臂（各自冷启动重装）。

### 3.3 组 B：30p 对照（可选；361 A/B→T0→A0；不装 SDM18/NOP/A1）

顺序：**拔电池冷启动 → 服务模式 → G1 装桩 → 361 A/B → T0 → A0 → 本包单批 A → 电源周期 → 普通模式 FULL 16:9 29.97p：预览 10 s → 录 10 s → 停止 → 电源周期 → 服务模式 → 读**。

```bash
# 0) 拔电池冷启动；1) 服务模式 → G1 装桩
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B → 3) T0 → 4) A0（同 60p 臂；不装 SDM18/NOP-1/NOP-2/A1）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) 本包单批 A
cd work/s9port/probe/v95geom2
$PY stage_v95geom2.py --apply --wait-done 60 --allow-baseline-mismatch
# 6) 电源周期（不拔电池）→ 普通模式 FULL 16:9 29.97p → 预览 10 s → 录 10 s → 停止
# 7) 电源周期 → PLAY+AF-ON 服务模式 → 读
$PY read_v95geom2.py --apply --mode 30p --out <workdir>/work/round11/geom2_read_30p.json
```

- 2 组必须**各自拔电池冷启动重装**；时间只够 1 组时优先 **组 A（60p）**。
- 回读：cave `0x4_1CA38900` 起 864 B = `cave_v95geom2_merged.bin`；hook 字：FD `0x4_1DA6276C=0x17BF5865`、PUB `0x4_1D2E4B6C=0x17DD4FB5`、GW `0x4_1D2E45F0=0x17DD514A`；洞 `0x4_1A017800` 起 512 B。`read_v95geom2.py` 会读 cave 并判 `PROBE_BLIND`。
- 注意：**不要与 v95geom 的读脚本混用**；本包 layout 78 字段、GW 偏移 +0x40、FD 语义已改。

## 4. 判读速查

> 先看 `conclusion` / `codes` / `reasons` / `warnings` / `hypotheses` / `next` 与 `[BAR]` 行；`cave.installed=false→PROBE_BLIND`；洞全 0→`NO_HOOKS_HIT`；PUB=0 而 FD/GW>0→`ENTRY_NOT_REACHED`；`guard_bad>0` 看 warnings。

### 4.1 有效性与对账

- `PUB n`=0x8AE9D0 收尾命中；`GW n`=0x8AE420 收尾命中；`FD n`=0x102C76C 命中（`sum_ch≈fd_n`；差=ch>3/守卫失败/非原子）。
- FD：`fd_last_W/H` 是 **desc+0x50/+0x54**；`fd_last_strideY/C` 是 **desc+0x20/+0x24**（不是 W/H）；`fd_last_W40/H44`、`fd_last_4C`、`fd_last_rect_*`、`fd_last_ybase/cbase`、desc 指针；`fd_cnt0..3` 与 `fd_c{i}_fw/fh/lw/lh` 首末；`fd_y_r0/r1/r2`、`fd_y_bad`。
- GW 直方图：`gw_hv13_n + gw_hv22_n + gw_hvother_n == gw_n - gw_guard_bad`；`gw_flag1_n + gw_flag0_n ∈ [gw_n-gw_guard_bad, gw_n]`；`gw_hvother_n` 含 flag0 显示表 1/1。
- 计数非原子，判读用比例/量级；PUB 只有 last+计数；GW 有 h/v 直方图+末几何；FD 有 per-channel 计数/首末+末全字段。

### 4.2 PUB：config 跟谁（第一判据）

| PUB 读数（`0x1_17053F10`） | codes | 判读 |
|---|---|---|
| h/v=`1/3`、W=6064、H=3408 | `PUB_HV_13_SDM10`+`PUB_H_3408`+`PUB_W_6064` | SDM10（h1v3）；`pub_esm=46` 支持 snapshot/row109 路 |
| h/v=`2/2`、W=6064、H=3416 | `PUB_HV_22_SDM18`+`PUB_H_3416` | SDM18（h2v2）；`pub_esm=42` 支持 movieCtx 路 |
| h/v=`2/2`、W=6064、H=4024 | `PUB_HV_22_SDM7`+`PUB_H_4024` | SDM7（T0[46]=7 诊断态） |
| h/v=`1/3`、W=6064、H=4026 | `PUB_HV_13_SDM23`+`PUB_H_4026` | SDM23（345 类） |
| h/v=`3/3`、W=6060、H=4026 | `PUB_HV_33_SDM5`+`PUB_W_6060`+`PUB_H_4026` | **SDM5 idle 服务态**（不能判 60p） |
| h/v=`1/1`、W=6064、H=4040 | `PUB_HV_11_30P`+`PUB_H_4040` | 30p 正对照（60p 组出现会告警） |
| 其它 | `PUB_OTHER` | 核对 T0/SDM 基线 |

- `pub_caller_lr`：`0x375198`→`PUB_CALLER_375194`（模式更新）；`0x97785C`→`PUB_CALLER_977858`（查询）；其它 `PUB_CALLER_OTHER`。
- `pub_flag`→`PUB_FLAG1/0`；`pub_esm`→`PUB_ESM_46/42/OTHER`。

### 4.3 FD：VIF/DISP 真实 W/H（H3 vs H3′）与 Y 采样

| FD 读数（`fd_last_W/H` 及首末/全字段） | codes | 判读 |
|---|---|---|
| 所有观测对 ∈ {960×640, 960×540}，stride 0x600 | `FD_DISP_960x640/540`、`FD_DISP_960`、`FD_STRIDE_0x600` | **显示链 960 级缩放画布**；VIF/DISP 层无 3042/6064；3042 若仍存在→上游生产者/源窗/缓冲（H3 or H3′ 非显示层）→ 看 Y 采样 + 下包上游站 |
| 任一 W/H 字段出现 3042/3032/1718/1708 | `FD_SRC_3042` | **VIF 层源窗半宽（H3′ 具体化）**；与静态预测 960 不符→先核守卫/ch/裁剪/cave，再查该通道 0x404F80 输入 |
| 出现 6064/6084 | `FD_SRC_6064` | **VIF 层全宽源**；若仍左半→显示窗/VOU/CE 裁剪或 GW 画布；若取景满→左半可能消失 |
| 仅 4096×2160（stride 0x4000） | `FD_DISP_4K`、`FD_STRIDE_0x4000` | 4K 通道描述符；LCD 预览可能另一通道（看 `fd_cnt0..3`/`fd_last_ch`） |
| 960 与 4K 并存 | `FD_DISP_4K` + `FD_DISP_960x640/540` | 多通道（LCD/4K wrapper）；按通道区分 |
| 无命中（`fd_n=0`） | `FD_NONE` | `0x102C6E0` 该轮未走；以 PUB+GW 判 config；H3/H3′ 需下包（0x102CDA0 D/上游站） |

- **Y 右半采样**：`fd_y_r0/r1/r2` 对应 `Ybase+strideY/2`、`+0x200`、`+0x100`（`Ybase=desc+0x10`、`strideY=desc+0x20`）。全为 0/`0xffffffff`/`0x33…` 填充 → `FD_Y_RIGHT_FILL`（`H_YBUF_RIGHT_FILL=partial`，与生产侧半幅 H3 一致但 3 点不足以定论）；出现非填充非零 → `FD_Y_RIGHT_IMAGE`（`H_YBUF_RIGHT_FILL=contradicted`，可能全宽缓冲/图像）；`fd_y_bad>0` → `FD_Y_GUARD_SKIP`，采样不可用。**不要仅凭 3 点断言 H3/H3′**。
- `fd_last_strideY/C` 应为 `0x600/0x600`（960 画布）或 `0x4000`（4K）；其它→`FD_STRIDE_OTHER` 告警。
- `fd_last_4C` 预期 0；`+0x40/+0x44` 是 FHSIZE 族，`+0x50/+0x54` 真实 W/H，`+0x58..0x67` rect；裁剪后 `+0x50/+0x54` 与 `+0x60/+0x64` 可能不同（正常）。

### 4.4 结论树（60p 主判）

| 组合 | conclusion（示例） | 含义/下一步 |
|---|---|---|
| PUB SDM10 + FD 960×640/540 + GW 1/3/2/2 混用 | `SDM10_CONFIG_DISP960` | **config h1v3，VIF/DISP=960 级**；3042 不在 VIF/DISP 层。若仍左半：上游生产者/源窗（H3）或非 app 显示层（H3′）未决；看 Y 采样（填充→偏 H3；图像→查源窗/裁剪）；下包 VIFPV x19/CE/MONI/LDIV。B0（row109.eSM 46→42）仍是 config 路线候选。 |
| PUB SDM18 + FD 960×640/540 | `SDM18_CONFIG_DISP960` | **config h2v2，VIF/DISP=960 级**；config 已匹配，B0 非首选；转源/生产者/源窗/缓冲与显示裁剪。 |
| PUB SDM10/18 + FD 3042/3032 | `SDM10_CONFIG_FD_SRC3042` / `SDM18_CONFIG_FD_SRC3042` | **VIF 层源窗半宽（H3′）**；与静态 960 不符→先核守卫/ch/裁剪/cave；成立则 H3′ 在 VIF/DISP 坐实。 |
| PUB SDM10/18 + FD 6064/6084 | `*_CONFIG_FD_SRC6064` | **VIF 层全宽源**；仍左半→显示窗/VOU/CE 或 GW 画布；若满→左半可能消失。 |
| PUB + FD 仅 4K | `*_CONFIG_FD_4K` | 4K 通道；LCD 预览可能另一通道；看通道计数。 |
| PUB + FD=0 | `*_CONFIG_FD_NONE` | consumer 未走；以 PUB/GW 判 config/画布；H3/H3′ 下包。 |
| PUB 3/3 6060×4026 | `CONFIG_SDM5_IDLE` | idle 服务态，不能判 60p；确认 60p 间 PUB 是否被 idle 覆盖/读在 idle；重读/冷启动。 |
| 30p 组 | `30P_CONTROL` + `30P_HV_11_H4040` + `30P_FD_DISP960` | 正对照；记录实际 FD/ PUB/GW 与 60p 对照。 |
| 全 0 / cave 不符 / PUB=0 | `NO_HOOKS_HIT` / `PROBE_BLIND` / `ENTRY_NOT_REACHED` | 查安装/触发/冷启动；`ENTRY_NOT_REACHED` 用 FD/GW 判读并查 0x375194/0x977858 条件。 |

- GW 画布：`GW_HV_13`/`GW_HV_22`/`GW_HV_OTHER_COUNT`/`GW_HV_MIXED`/`GW_HV_11_LAST`；`gw_flag1_n/flag0_n`；`GW_CALLER_GWRITE`（末 0x89B648）或 `GW_CALLER_OTHER`（0x8AD00C/0x8B355C）。
  - **1/1 多来自 flag=0 显示表（SDM0/1，H=4040）**；`GW_HV_MIXED` 正常，不是异常；用 `gw_hv13_n`/`gw_hv22_n`/`gw_hvother_n` + flag 计数 + caller 解释；不要强求 `PUB_GW_AGREE`。
- **已删除旧码**：`FD_W3042_SRC/FD_W3042_EXACT/FD_W3032_HACT/FD_H1718/FD_H1708/FD_W6064_FULL`、`SDM10_CONFIG_SRC3042/.../SDM18_CONFIG_SRC6064`、`30P_FD_6064/3042`。若见这些码一定是 v95geom 旧读脚本/旧 JSON，不要用于本包。

### 4.5 60p / 30p 对照表（回填）

| 项 | 60p 组 | 30p 组 |
|---|---|---|
| PUB n / mode / argflag / flag / esm / caller / guard_bad / drive_bad | | |
| PUB 0x17053F10：offx/offy/W/H/h/v；sec0..3 | | |
| FD n / bad / sum_ch / ch0..3 n；kind；warnings | | |
| FD last：W/H(+50/54)、strideY/C(+20/24)、W40/H44、4C、rect、desc 指针、ybase/cbase | | |
| FD 首末：ch0..3 first/last W/H；Y 采样 r0/r1/r2、y_bad | | |
| GW n / guard_bad / flag / esm / offx/offy/W/H/h/v / caller | | |
| GW hist：flag1/flag0；hv(1/3,2/2,other)；PUB/GW agree | | |
| conclusion / codes / warnings / hypotheses | | |
| 行为（取景满/左半、文件分辨率、AF/PD、录 10 s 是否报错） | | |

### 4.6 结果出来后（决策建议，不在本任务执行）

- `SDM10_CONFIG_DISP960`：config h1v3、VIF/DISP 960 级。若仍左半 → H3/H3′ 上游未决；**B0（row109.eSM 46→42，4B）**仍可作 config 路线；同时下包在 `0x102CDA0` 入口 / VIFPV x19 上游 / CE/MONI / LDIV h-mix 加读点；Y 右半若填充/0 偏 H3，若非填充图像查源窗/裁剪。
- `SDM18_CONFIG_DISP960`：config h2v2 已匹配，B0 非首选；转源/生产者/源窗/缓冲；Y 采样 + 上游读点。
- `*_FD_SRC3042`：VIF 层源窗半宽（H3′）异常出现；先核守卫/通道/裁剪/cave，再查该通道 `0x404F80` x19 来源与上游 VIFPV/CE/MONI。
- `*_FD_SRC6064`：VIF 层全宽源；查显示窗/VOU/CE 裁剪与 GW 画布；若取景满则左半可能已消失（看行为）。
- `*_FD_4K`：确认是否 4K wrapper 通道；按 `fd_cnt0..3`/`fd_last_ch` 区分；LCD 预览通道需看是否另有 960 通道。
- `*_FD_NONE`：下包优先在 `0x102CDA0` 入口读 D 全字段（u174 建议）或 VIFPV 上游站；PUB/GW 仍判 config。
- `CONFIG_SDM5_IDLE`：不能判 60p；确认 warm boot/idle 覆盖，重读或冷启动后重装（组 A 需在预览/录制中读）。

## 5. 回读/证据/验收对账（上机时逐项打勾）

1. 安装前：`stage_v95geom2.py --plan-only` 输出 4 desc、cave 864、NEW 876；`--apply` 后 `DONE=0x5A5AA5A5 STATUS=0 APPLIED=4`；`cave=pkg`、3 站=`pkg`；新洞预读全 0。
2. 回读：cave `0x4_1CA38900` 864 B 与 `cave_v95geom2_merged.bin` 一致；hook 字：FD `0x4_1DA6276C=0x17BF5865`、PUB `0x4_1D2E4B6C=0x17DD4FB5`、GW `0x4_1D2E45F0=0x17DD514A`；洞 `0x4_1A017800` 512 B。
3. `read_v95geom2.py` 输出：`cave.installed=true`；`pub_n>0`、`gw_n>0`（60p 预期）；`fd_n` 记实际；`guard_bad=0`（非 0 看 warnings；大面积 guard 失败先别下结论）；`fd_y_bad`、`fd_last_strideY/C`、`fd_last_W/H` 与预测核对。
4. 行为证据：取景是否左半（宽 3042/3032 vs 6064/6084）、录 10 s 文件分辨率/是否报错、AF/PD 现象；与 PUB/FD/GW 数值同表记录。
5. 若 `PUB_GW_DIFF`：分别记录 PUB 与 GW 的 caller 与 hist，判断是否“PUB 跟 SDM10、画布跟 SDM18/1/1”等；不要求相等。
6. 若 `CONFIG_SDM5_IDLE`：先确认读的时刻/是否 warm boot 被 idle 覆盖，再决定是否 unload 重读。

## 6. 风险 / 安全（为什么安全）

- **只读探针**：3 处各改 1 条指令（B 到 cave）；cave 在镜像 stock 全 0 区 `0x2900`（断言）；不碰 loader/NAND/L96/启动区；**不写 NAND**。
- cave 只写洞 PA `0x4_1A017800`（实际用行0-5 = `0x17800..0x1793F`）；每 stub 只写洞内字段，`dc civac`+`dsb ish` 覆盖；不写栈/S/cam/ctx/代码；exit 重放 stock 指令再 `B next`。
- 只用 x9–x17；`sp` 写 0、`flagsets` 0、`site clobber live` 0、`flags_dead` 3/3、`footprint ok`；210 body 指令。
- **无 MMIO 读**；所有读为 DRAM/栈/寄存器：published `0x17053F10`（经 x19 字面量守卫）、drive_info（x21/[x22+0x10] 守卫）、desc（x19 守卫）、stack。FD Y 采样是唯一的额外解引用：仅当 strideY/2<0x8000 且采样地址 `>>24∈[0x440,0x45F]`（PA `0x4_40000000..0x4_5FFFFFFF`）时读 3 个 4B；`fd_y_bad` 记录跳过次数。无任意指针解引用/无间接调用。
- 回滚=拔电池冷启动（清 DRAM cave/hooks/洞 + EL3 写桩；不改持久存储）。
- **风险/限制**：
  1. **与 v95geom 同 cave/同 3 站/同洞**，且 `v95drop`/`v95conv`/`v95exit`/`v95postgate`/`v95mini*`/`v94r*`/`v94a` 同址；任一 live 一律拒绝（15 个 PREVS + 未知 cave 拒绝）⇒ **必须拔电池冷启动**；本包不内嵌 restore。
  2. FD 只采 0x102C6E0 一个 consumer；若 60p `fd_n=0`，FD 层无数据；PUB/GW 仍可判 config/画布；H3/H3′ 需下包 `0x102CDA0` D/上游站。
  3. Y 右半仅 3 点、只采 Y、在 display apply 时刻；`fd_y_bad>0` 时采样不可用；不可仅凭 3 点断言 H3/H3′。
  4. **cave 满**：864/872 B；未加 `0x102CDA0` D 全字段 / `0x102D500` 写者计数 / 独立上游站（Next）。
  5. 计数非原子 RMW；判读用比例/量级。PUB 是模式/查询快照；GW 是逐请求/显示表；`PUB_GW_DIFF` 正常。
  6. 60p 组同时预览+录制；若 PUB last 与 GW hist 跨态歧义，可另做 preview-only/record-only 子臂（各自冷启动重装）。
  7. 行为归因需同姿势（AF-C/目标动/F1.8、FULL 16:9 59.94p/29.97p）+ 截图/文件；本探针给几何数值/Y 采样与调用者，不直接给“左半是否复现”的行为结论。
  8. `--anchors` 在服务模式 idle 可能 0/旧值（u164 实测）；只作旁证。

## 7. 交付与回填

- 探针包：`work/s9port/probe/v95geom2/`（build/read/stage/unicorn/stage_sim/README/NOTES/SELFTEST/samples）。
- 上机后建议回填：
  - `work/round11/geom2_read_60p.json`、`geom2_read_30p.json`（2 组）；
  - 在 round11 记录：`PUB n/mode/flag/esm/caller/off/W/H/h/v/sec`；`FD n/bad/kind/首末/stride/W40/H44/4C/rect/desc/ybase/cbase/Y 采样`；`GW n/flag/esm/caller/off/W/H/h/v/hist`；`conclusion/codes/warnings/hypotheses`；行为（取景/文件/AF/PD）。
  - 对照 u174 §7.3 判读表与 `fd_source_geom.md`；回填 `TODO.md`/`NEXT_PLAN` 时注明 `probe_hash` 与基线（361+T0+A0+SDM18+0x8E+NOP-1+NOP-2，无 A1）；**不要沿用 v95geom 的 FD_W3042_SRC 等旧码**。
- 离线复跑：
  ```bash
  cd work/s9port/probe/v95geom2
  PY=../../../../.venv-mac/bin/python
  $PY build_v95geom2.py
  $PY unicorn_test.py
  $PY read_v95geom2.py --self-test
  $PY stage_v95geom2.py --offline-final
  $PY stage_sim_test.py
  ```

*本文件只写 `work/round11/geom2_probe_plan.md`；未改其它已有文件/目录（仅新建 `work/s9port/probe/v95geom2/` 与本文件）；未连相机、未运行 stage/apply、未写 NAND。*
