# round11 · v9.5-pd2 上机计划：PD_CTX 冷热/面0 + P+0xB0 + 0x380560 预筛 + state 直方图 + re-arm caller（60p 组 + 30p 组）

> 2026-12-16｜**纯离线准备**：只读 `work/compress_pr_app.bin`（V2.7）、`work/round11/*.md|json`、443 交付包；
> **未连相机、未安装、未运行 `--apply`、未写 NAND**。
> 探针包：`work/s9port/probe/v95pd2/`（`README_v95pd2.md` / `NOTES.md` / `SELFTEST_v95pd2.txt`）；本文件只写上机计划与判读速查。
> 依据：u181 `other5_state8.md`、u183 `pdshape_other5.md`、u184 `443_mining_af_pd_evf.md`（H01/H02/H04/H05/H09/H12）、
> `drop_read_60p_rec.json`（11:17）、`drop_read_30p.json`（11:30）、443 `37_/01_PD`、`37_/02_传感器`、`10_反编译/伪代码/app/{0x37AF10,0x379AE0,0x37DC50}.c`。

## 0. 一句话目标

60p 录制段 `out+0x80=5` 837/837（100%）、`state=8`、`S+A4=0`、`P+0xB0=0`、CALL 7.6–9.1%，30p 为 main 77.1%、`state=0`、`S+A4=1`。
u184 给出两个新的可证伪上游假设：
1. **H01/H02 冷/热**：`0x37AF10` 冷路径（`status[0]==0`）写面0/覆盖图并触发 `0x37DC50`（`PD_CTX+0xAEAC→P+0xB0`）；热路径只写面1、`PD_CTX[0]=0x100|code`、不调 `0x37DC50`。60p 可能只有热完成/面0记录无效 ⇒ `P+0xB0=0` ⇒ `S+A4=0` ⇒ `0x380560` 无有效格 ⇒ 码5 ⇒ state=8 自锁。
2. **H04/H05 预筛**：`0x380560` 自身有 5×3 窗口 popcount `score` 与 `0.25×hw·hh` 阈值（W5C80=5/82=3/84=64/86=64）；`score≤阈值` 走 `0x380E00` 失败；W5C88=1/W5C8A=3 重试门；`0.533×面积` 是 `0x380FB0` 的码4门，不是本预筛。
本包用**同探针**一次 boot 的 60p 纯录 10 s 与 30p 正对照，直接读：
- `0x37AF10` 冷/热（incoming status 直方图）+ `PD_CTX[idx]` 旧 status/旧面0头 + `0x37DC50` 冷快照（n、源 status/面0头/src8/记录有效/记录值/W-H）；
- 逐拍 `S+A4` 直方图 + `P+0xB0`/`P+0xAC`（Y1）；
- `0x380560` score/阈值 last + 通过/失败 + NULL 主搜索 + E00 失败入口 + E94 重试门 + W5C80..5C8E live；
- state 直方图 0..8、`0x38483C` S78>1 自锁支、`0x384110` 返回、re-arm caller-1/2 分桶、D 描述符/S/W02/W03；
- 修复 `ctx+818` 守卫 bug：直读 W02/W03；P 指针守卫 `cbz + 高32∈{1,4}`。

## 1. 探针速览（站点/字节/哈希）

- **11 站（两批 A/B）**：
  - 批 A（cave + 7 站）：**Y1 `0x389AF0`**（帧快照）、**CNT `0x37AF4C`**（0x37AF10 冷/热）、**SNAP `0x37DC50`**（冷快照）、
    **SCORE `0x380CE0`**（score vs 阈值 + W 值）、**NULL `0x38106C`**（0x380560 主搜索返回）、**E00 `0x380E00`**（失败入口）、**E94 `0x380E94`**（W5C88 重试门）。
  - 批 B（4 站）：**S8 `0x384840`**（state=8 S78>1 自锁）、**R110 `0x384884`**（0x384110 返回）、**ARM1 `0x38A148`**（caller-1，尾跳）、**ARM2 `0x38A19C`**（caller-2，BL）。
- **cave**：`0x2900..0x2C68`（limit 872 B）；**code 864 B = payload 864 B**（余 8 B；不碰 L96 `0x2C68`）。
- **洞**：`0x17800..0x17A00`（8×64 B；用行 0–5；**63 字段**）。
- **哈希（build_v95pd2.json）**：
  - `probe_hash` = `cfcb3c864c487ae2e04ac435436e6ec90d8f8bab9b51ac2064dcb86480761936`
  - cave code/payload = `9df2ca2f638e3f35bb1669f8a79d7dbe59d25fa252caa56537d4b9cf0ef76f64`（864 B）
  - 批 A NEW / DESC = `f5a451318788033ff77a020a553439782207f6b75f1dd18e17fc1886fbd73ca0`（892 B）/ `9be7fc072d91af09c034bef0fe0bb1eb16d4c9f448fb39f76b31be4dbf9315f6`（128 B）
  - 批 B NEW / DESC = `6ff0756341c6463a400d227eda25f755f9c921d277fc8978c76bcdac5f34d143`（16 B）/ `bbe3359c11c9967fc0b4ff200c441f172c6e8c9f60607868fb456f1a661c54f6`（64 B）
- **离线验收**：build 审计 OK + Unicorn **29** + read self-test **15** + stage offline **29** + stage_sim **37** = **110 PASS / 0 FAIL**（`SELFTEST_v95pd2.txt`）。
- **站点字节/hook 字**：见 `v95pd2/README_v95pd2.md §二` 与 `build_v95pd2.json hooks`（11 个，逐指令 + 静态字面量断言核对）。

## 2. 离线核实（先读，决定判读）

1. **0x37AF10 冷/热（◆ 逐指令 + 伪代码）**：
   - `0x37AF34 ldrh w6,[sp,#0x54]`（idx=u16[header]）；`0x37AF48 umull x20,w6,w20`（x20=idx*0xE2B8）；`0x37AF4C ldr w0,[x19]`（incoming status）；`0x37AF50 cbz w0,#0x37aff0`。
   - `w0==0`（冷）：`0x37AFF0..` memcpy `0xE2B0` 到 `PD_CTX[idx]+8`；调 `0x379AE0`；尾部 `PD_CTX[idx][0]=[sp+0x58]`；回调冷支 `0x3796E4` 调 `0x37DC50(src=PD_CTX 槽,dst=P 槽)`。
   - `w0!=0`（热）：`0x37AF68 add w0,w0,#0x100; str w0,[PD_CTX+idx*0xE2B8]`（`PD_CTX[idx][0]=0x100|code`）；只更新面1（尾 memcpy `0x186c` 到 `+0xC718`）；不调 `0x37DC50`。
   - 面0记录：`0x379AE0(param_3=PD_CTX[idx]+8)` 读记录 `PD_CTX+0xADE8`（有效字节）/`+0xADEC`（值）；有效时写面0头 `PD_CTX+0xAEAC` = 记录值；`+0xAEB3/+0xAEB4`=W/H（≤41/19）；`0x37DC50` 把 `+0xAEAC` 起 0x30D8 拷到 `P+0xB0`、`+0xDF86` 起 0x30B 拷到 `P+0x3188`、`+8`→`P+0xAC`、`+0xDF84`→`P+0xA8`。
2. **0x380560 score/阈值（◆ 逐指令）**：
   - `W5C80=5`/`W5C82=3` 经 `0x37EE50` 得子窗 hw/hh（`[sp+0x126]/[sp+0x127]`）；阈值 `w13=(W5C86<<6)·(4·hw·hh)+0x8000>>16 = 0.25·hw·hh`（W5C86=64；x26 空时 W5C84=64 回退）；
   - score `w0`=窗口内对 `x19+0x1000+idx+0x304` 与 `x22+0x1000+idx+0x254` 字节 popcount 累加；`0x380CE0 cmp w0,w13`；`b.ls 0x380E00` 为 **score≤阈值失败**；
   - 失败：`0x380E00 cbz x26,0x3809b8`；`x26!=0` → `0x380E04 ldrb w0,[x26]`；`x26[0]!=0` → `0x380CFC`；`x26[0]==0` → `0x380E74` 重试计数 `x26[1]++`，与 `W5C88=1` 比较（`0x380E94/98`）；`x26[2]++` 与 `W5C8A=3` 比较（`0x380E2C`）。
   - 主搜索 `0x381068 bl 0x380560` → `0x38106C str x0,[sp,#0xb8]`；NULL → 二次窗 `0x3818E8` → `0x381084 [sp+0x155]` → 若仍 NULL → `0x381904` 码5；非 NULL → `0x381140`/`0x381114` 按 2×面积 / 0.533×面积 判 0/1/4。
3. **Y1 `0x389AF0`**：`x28=S`；route-A 判定点；`S+A4` 在 0x38942C 写（WCA6=0 时 `=(P+0xB0!=0)`）；`P_ring=u64[S+0xC0]`（0x389674 已读，Y1 时已写）；`D+0x45..0x4C` zone rect、`D+0x56` zone 数、`D+0x58` shape；`S+0x12/0x14`、`S+0x70/74/78`。
4. **state/S8/R110/ARM**：`state=u32[0x15C88FE8]`；`0x38483C ldr w0,[x21,#0xc]`（x21=req[0]=S+0x6C→S+0x78）；`0x384840 cmp w0,#1`；S78>1→0x384848 自锁；≤1→0x384910 计数复位。`0x384880 bl 0x384110` → `0x384884 tst w0,#0xff`；非0→0x38488C→0x3848A4 写 8。`0x387C70` 仅两个 caller：`0x38A148`（B，0x38A130 内 S+B5==0 尾跳）、`0x38A19C`（BL，0x38A180 内 S+B5==0）。
5. **ctx+0x818 修复**：`0x357B58` 写 `ctx+0x818=0x1_0F875C02`（W+2）；旧守卫 `ubfx#28#8∈{0x11,0x41}` 误拒 0x10。本包不 deref ctx+0x818，Y1 直读静态 W 页 `0x1_0F875C02/03`（W02/W03）。
6. **边界/对账**：CNT 采 incoming status 直方图 + 旧 status/旧面0头；SNAP 采冷快照后值。NULL 只计主搜索；E00 计失败入口（含空窗/两搜索）；E94 计 W5C88 门。`E00_n` 与 `score_fail` 对账；`snap_n` 与 `cold` 对账；`S+A4` 与 `p_ok`/`pb0` 对账。

## 3. 上机分组与命令

> **60p 组前置补丁序列（按 lead 指令；无 A1）**：
> 拔电池冷启动 → G1 装 EL3 写桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 @0x37DCE8 → NOP-2 @0x38969C → 本包批 A → 批 B。
> **30p 组**：拔电池冷启动 → G1 → 361 A/B → T0 → A0（**不装** SDM18/NOP-1/NOP-2）→ 本包批 A → 批 B。
> 每组各自冷启动；同一 boot 内完成：G1 → 前置 → 批 A（ARM→快门）→ 批 B（ARM→快门）→ 录制；拔电池会清 DRAM cave/hooks/洞/写桩。
> **不要**在正常录制时加 `--allow-stale`；A+B+T0 常 `t0_63=0xFFFF`，需 `--allow-baseline-mismatch`。
> 本包与 v95drop/v95exit/v95conv/v95postgate/v95mini*/v94*/v95geom 同 cave 0x2900 互斥；**Y1 0x389AF0 与 v95drop 同址同 hook 字**，**SNAP 0x37DC50 与 v95mini4/mini5/v94a 同址**；旧包 live 由 stage 门禁拒绝（需冷启动）。

### 3.1 公共准备（每组各自冷启动）

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动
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
cd <workdir>/work/s9port/probe/v95pd2
PY=../../../../.venv-mac/bin/python
$PY stage_v95pd2.py --plan-only
# 批 A（cave+7 站；8 desc；NEW=892 B；cave=864 B payload）
$PY stage_v95pd2.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=8；cave=pkg；A 7 站点=pkg；B 4 站点=stock；新洞预读全 0。
# 批 B（4 站；4 desc；NEW=16 B；依赖批 A cave/站点已装）
$PY stage_v95pd2.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；A/B 站点均 pkg；cave=pkg。
# 回读核对：cave PA 0x4_1CA38900 起 864 B = cave_v95pd2_merged.bin；11 站点 hook 字见 README §二。
# 前置回读：NOP-1 0x4_1CDB3CE8=1f2003d5；NOP-2 0x4_1CDBF69C=1f2003d5；SDM18 0x4_1EAF99EE=1。
```

### 3.3 60p 组

1. 批 A/B 均 DONE 后：**电源周期（不拔电池）** → 普通模式 FULL 16:9 59.94p。
2. **不预览**；AF-C 不半按、目标动、F1.8；**录 10 s** → 停止（与 v95drop 60p 同口径）。
3. **电源周期（不拔电池）** → PLAY+AF-ON 服务模式 → 读：
```bash
$PY read_v95pd2.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/pd2_read_60p_rec.json
# 可选 --anchors：额外只读 PD_CTX 7 槽 status/current idx 槽面0 字段/W5C80..5C8C/state/S+A4/S78/D56/D58
```

### 3.4 30p 组（正对照；单独冷启动）

1. 拔电池冷启动 → 重做 3.1（仅 361 A/B→T0→A0，**不装** SDM18/NOP-1/NOP-2）→ 3.2（批 A/B）。
2. 电源周期（不拔电池）→ 普通模式 FULL 16:9 29.97p：预览 AF-C 10 s + 录 10 s → 停止（与 v95drop 30p 同口径）。
3. 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读：
```bash
$PY read_v95pd2.py --apply --mode 30p --anchors \
  --out <workdir>/work/round11/pd2_read_30p.json
```

### 3.5 录后/异常检查

- 两组读数落盘后先看 `verdict.conclusion/codes/reasons` 与 `[BAR]`；`CAVE_UNREAD` 提示未读 cave。
- 回读：cave `0x4_1CA38900` 起 864 B = `cave_v95pd2_merged.bin`；11 站点 hook 字；NOP/SDM18 回读值。
- 对账：`Y1 state 直方图合计 ≈ y1_n`；`S+A4[0]+S+A4[1] ≈ y1_n`；`E00_n ≈ score_fail + 空窗`；`snap_n` vs `cold`；`E00 vs SCORE_fail`。
- 异常（黑屏/掉线/震动/USB 超时/写桩 STATUS≠0）**立即拔电池**，勿继续；回滚=拔电池/完全断电冷启动。

## 4. 判读速查（先看 `verdict.conclusion/codes/reasons/next` 与 `[BAR]`）

### 4.1 先核对探针有效性

- `PROBE_BLIND`：cave 读回 != 本包（未装/旧包/被覆盖）→ 勿判读，先确认 stage A/B 均 DONE 与冷启动。
- `NO_HOOKS_HIT`：洞全 0（11 站均未命中）→ 核对补丁序列/触发/30p 配置。
- `PD_CTX_NO_CALL`：`0x37AF10` 无命中 → 0x37AF10 由外部完成侧调用；查 h1v3/PBLM 是否还产数、外部调用链是否变。
- 对账 warning：`state 直方图合计 != y1_n`、`S+A4 合计 != y1_n`、`E00 vs SCORE_fail`、`W live 不符`、`冷完成>0 但 snap=0`、`面0头≠记录值` —— 先排除 RMW/时序/口径，再判读比例。
- 边界：`R110` 只采 state=6 分支的 `0x384110` 返回（0x384884；state=5 分支 0x384A90 未挂）；`NULL` 只计主搜索（第二搜索 0x3818E8 未单计）；`S+A4` 直方图按 WCA6=0 等价 `P+0xB0!=0`（WCA6 未采）。

### 4.2 60p 组判读树

| 观测 | conclusion / codes | 判读与下一步 |
|---|---|---|
| **PD_CTX 无冷完成/面0缺失**：`cold=0`（或 `calls=0`）且 hot>0 / `snap_n=0` / `recv=0` / `S+A4=0` | `60P_PD2_PD_CTX_DEAD`（`PD_CTX_HOT_DOM`/`SNAP_NONE`/`FACE0_REC_ZERO`/`PB0_ZERO`） | **H01/H02 成立**：60p 只有热完成（`PD_CTX[0]=0x100|code`）或冷完成不触发 0x37DC50 → 面0头=0 → P+0xB0=0 → S+A4=0 → 0x380560 无有效格 → 码5 → state=8 自锁。下一步查 PBLM/DTO/CE→PD_CTX 冷路径（外部完成侧为何只热/无冷、h1v3 帧率与回调、0x3796E4/0x379730 是否走冷支）；**不要先调 AF 门/阈值**。30p 正对照可反证。 |
| **冷完成/快照/面0/P+0xB0 成立，但 `0x380560` 预筛失败为主**：`cold>0`、`snap_n>0`、`recv!=0`、`S+A4` 多为1，但 `SCORE_FAIL_DOM`/`NULL_DOM` | `60P_PD2_SCORE_GATE`（`PD_CTX_COLD_DOM`/`FACE0_REC_OK`/`PB0_NZ`/`SCORE_FAIL_DOM`/`NULL_DOM`） | **H04/H05 成立**：PD 数据到了 P 槽，但 5×3 窗口 popcount `score≤0.25×hw·hh` 或格过滤全落空 → 主搜索 NULL → 码5。查 PD 位表（`x19+0x1304`/`x22+0x1254`）、zone rect（D+0x45..）、W5C80/82/84/86、41×19 网格对齐；看 `score_last/thr_last`（score≈0 → 位表空/zone 不覆盖；score 接近阈值 → 阈值/窗口）。 |
| **冷完成+面0+P+0xB0+score 通过均正常** | `60P_PD2_OK`（`SCORE_PASS_DOM`/`PB0_NZ`） | 若码5仍 100%：查 `0x388100` gate/D+0x58/AF 区/`0x381D90` 码选择；若已恢复 main：记录与 u152 差异变量（AF 区/D58 等）。 |
| **混合** | `60P_PD2_MIXED` | 看 PD_CTX 冷/热比例、snap/cold、S+A4 比例、score 通过率、NULL、state 直方图逐项归因 |
| `state=8` + `S8(S78>1)>0` | `STATE8_SELF_LOCK` | 验证 u181 自锁：state=8 处理见 S78>1 → 0x384848 清计数失败、state 保持 8；R110 非0 是 0x3848A4 写 8 的直接前因（state=6 且 0x384110()!=0） |
| re-arm | `ARM_CALLERS`；`arm1_n/arm2_n` | 与 v95drop `arm_n=209/212` 对号；caller-1（0x38A130 路径）/caller-2（0x38A180 路径）分桶；两 caller 穷尽则 total=arm1+arm2 |

### 4.3 30p 组（正对照）

- `30P_CONTROL_OK`：探针有效（Y1>0 且 SNAP/PD_CTX 有命中，或 SCORE 有命中）。
- 预期（◇/历史读数）：`S+A4` 直方图多数=1（`P+0xB0≠0`）、`state=0` 为主、`S0=1`、`S70` 有值；`D+0x58` 两臂可能同为 1；`re-arm` 与 60p 同量级（≈21/s）。
- **逐项对照表（60p vs 30p）**：

| 项 | 60p 预期/待判 | 30p 预期/待判 | 判读 |
|---|---|---|---|
| `PD_CTX` cold/hot | 待判（H01：可能 cold=0/hot 主导） | 待判（预期 cold>0） | 30p cold>0 而 60p cold=0 → 冷路径是 60p 特异 |
| `SNAP n/head/recv` | 待判（H01：可能 0 或 recv=0） | 待判（预期 >0 且 head=recval≠0） | 30p 面0有效而 60p 无效 → 面0/快照是 60p 特异 |
| `S+A4[0,1]` / `P+0xB0` | 待判（历史末拍 0） | 待判（历史末拍 1） | 与 SNAP 互相印证 |
| `SCORE fail/pass`、`score_last/thr_last` | 待判（H04：可能 fail 主导） | 待判（预期 pass 多） | 若 30p 也 fail 主导 → 共享预筛/zone；若仅 60p → 60p PD 内容/几何 |
| `NULL zero/nz` | 待判（历史 837/837 码5） | 待判 | 与 SCORE/E00 对账 |
| `state 直方图` | 待判（历史末拍 8） | 待判（历史末拍 0） | 活跃 1..6 比例；state8+S8 自锁 |
| `S8/R110/ARM` | 待判 | 待判 | 30p 也有一小段 state=8? 看直方图 |
| `D+0x56/58`、`D+0x45..` | 待判（历史 2/1） | 待判（历史 2/1） | 确认两臂 AF 区/shape 是否相同 |
| `W02/W03` | 待判（直读） | 待判（直读） | 核对 S17/W03 门；旧探针 ctx818 bug 已绕开 |

### 4.4 下一步分支（读数后）

1. 若 **60p `PD_CTX_HOT_DOM`/`SNAP_NONE`/`FACE0_REC_ZERO`** 且 30p cold/snap 正常 ⇒ 根因在 **产数/冷路径**：查外部完成侧（PBLM/CE→PD_CTX 冷完成、h1v3 帧供给、`0x37AF10` 调用者/status 码来源、`0x3796E4` 冷支）；不再从 AF 门/阈值下手。
2. 若 **60p cold/snap/面0/P+0xB0 正常但 `SCORE_FAIL_DOM`** ⇒ 根因在 **`0x380560` 预筛/PD 位表/zone 对齐**：下一包采 `0x380C58` 窗口内位表（`x19+0x1304`/`x22+0x1254`）与 `score` 直方图/首末、zone rect 变化；核对 W5C80..5C86 与 41×19/8-wide 网格。
3. 若 **30p 与 60p 同为 SCORE_FAIL_DOM** ⇒ 预筛失败不是 60p 特异；查共享的 zone/位表/W 阈值/格映射；结合 `D+0x58`、AF 区、`S0`。
4. 若 **60p PD_CTX/score 均正常但码5 仍 100%** ⇒ 回到 `0x388100` gate/AF 区/`0x381D90`（u181/u183 路径），并复核 D+0x45..、S0、S+12/14、S70。
5. **不投**：W06-skip/W34=100/0x388A04 NOP/T0[42]/row109→42/D2 旁路/强制 state/S+70 修/cam+B7C/S0/SA4 poke/41×19 全局补丁/显示表/`0x38824C` 误套 shape=1；不先改阈值/PD 形态（等本包读数）。

## 5. 风险 / 安全（为什么安全）

1. **无 NAND 写、无持久化**：只读 DRAM；只写洞 PA `0x4_1A017800..0x4_1A017A00`；stage 只写 SRAM 缓冲+MB、由 EL3 写桩写 DRAM；回滚=拔电池冷启动。
2. **cave 互斥**：与 v95drop/v95exit/v95conv/v95postgate/v95mini*/v94*/v95geom 同址 `0x2900`；任一旧包 live 一律拒绝；**Y1 0x389AF0 与 v95drop 同址同 hook 字**、**SNAP 0x37DC50 与 v95mini4/mini5/v94a 同址**（旧包判定由 cave 状态区分）；必须拔电池冷启动。
3. **无 MMIO、无裸指针**：不碰 AFPB/LDIV/LRSB/CE_STAT；间接读仅 Y1 `[S+0xC0]`（`cbz + 高32∈{1,4}`，只读 `P+0xB0/+0xAC`）与 SNAP `x0`（`cbz`）；其余为固定静态页（洞/W/state/D-S/PD_CTX）或 stock 同源对象。
4. **不调用函数**：stub body 无 `bl/blr/br/ret`；`0x380560/0x384110` 只采返回点 w0；ARM2 的 `BL 0x387C70` 是 stock 指令退出重放（返回 cave exit+4 → B next）；ARM1 的 `B 0x387C70` 是 stock 尾跳重放。
5. **不破坏现场**：退出重放 stock 后 `B next`；只用 x9–x17/x16；不写 SP（除 SNAP/ARM2 重放 stock 压栈/调用）；flags-dead 11/11；site clobber live 0；洞足迹逐行 `dc civac`+`dsb ish`。
6. **计数非原子/RMW**：`ldr/add/str` 可能少量丢更新；判读用比例/量级；对账容差 2%/5 计数。
7. **安装触发计数**：批 A/B 安装各需一次 ARM→快门；可能带入少量计数；每组冷启动后尽快完成 A/B；read 的 `bar`/warnings 可识别异常。
8. **E00/ARM 分支重编码**：已用 Unicorn 验证目标/返回；改 cave 布局须同步 `exit_check`/`EXTRA_BRANCHES`/`REPLAY_BL`。
9. **异常处置**：黑屏/掉线/震动/USB 超时/STATUS≠0 → 立即拔电池，勿继续；禁 PLAY+半快门；本机无软件救援（见 AGENTS.md 红线）。
10. **30p 组**：不装 SDM18/NOP-1/NOP-2；`30P_CONTROL_OK` 仅证探针/字段有效，不预设通过率；每组各自冷启动。

## 6. 交付与回填

- 探针包：`work/s9port/probe/v95pd2/`（build/stage/read/unicorn/stage_sim/cave/payload/disasm/samples/README/NOTES/SELFTEST）。
- 本计划：`work/round11/pd2_probe_plan.md`。
- 上机读数建议落盘：`work/round11/pd2_read_60p_rec.json`、`pd2_read_30p.json`（可选 `--anchors` 旁证在 JSON `analysis.anchors`）。
- 回填：把两组 `verdict.conclusion/codes`、`[BAR]`、PD_CTX cold/hot、SNAP 面0 字段、S+A4/P+0xB0、score/阈值/NULL/E00/E94、state 直方图、S8/R110/ARM caller、D/S/W 与 warnings 写入 round11 报告；按 §4.4 分支决定下一包/行为变量。
- 不改 v95drop/v95exit/… 之外的包；不写 NAND；不连相机（本轮离线）。

*本文件只写 `work/round11/pd2_probe_plan.md`；探针包只写 `work/s9port/probe/v95pd2/`；未改其它已有文件/目录；未连相机、未跑 stage/apply、未写 NAND。*
