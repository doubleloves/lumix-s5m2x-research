# round11 · 2026-12-16 上机总手册（FULL 16:9 59.94p 真 PDAF + 取景满幅）

> **用途**：把 2026-12-16 这一轮上机要用的探针、单变量包、命令、判读、红线与回滚收在一份可照做的手册里。
> **编制口径**：全程离线整理（未连相机、未跑 stage/apply、未写 NAND）；只写本文件。命令逐条核对自各包 README / 上机计划；编制期间未交付的包当时标"待 uXXX 交付"，**截至 01:31 已全部到位并回填**；不确定处以对应 README 为准。
> **主要来源**：`analysis/822-上机交接-round11-20261215.md` §1–§11；`analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md` §119.45–§119.47；`work/round11/{exit_probe_plan,conv_probe_plan,evf2_probe_plan,row109_audit,pd_value_drive,evf_left_half_deep,30p_vs_60p,final_config_acceptance,decompile_deep,decompile_deep2,fastpath_dup_analysis,dropout_analysis,sdm23_route,pdaf_other_modes}.md`；`work/s9port/probe/{v95exit,v95conv,v95evf2}/README*`；`work/round11/read_pre_evf.py`；`HANDOVER/真机测试标准流程-SOP.md`；`work/mac/README.md`。
> **本手册状态（2026-12-16 01:2x 初稿；已回填 u168 v95drop、u169 v95geom、u170 w06_skip/w34_100）**：**全部代码/探针/补丁交付物均已就绪**——v95exit / v95conv / **v95drop（README+plan，133 PASS）** / **v95geom（README+plan，112 PASS）** / read_pre_evf / v95evf2、规范 A 补丁、**w06_skip / w34_100（u170）**；待办只剩上机读数回填（§8.1）。

---

## ★ 红线（上机前必须逐条读完；任何一条违反都停）

1. **只写 DRAM**（EL3 写桩 + 受控窗口 `MB_DSTMIN/MAX` 内）；**绝不写 NAND**（`/dev/nvmd0`、`/dev/mtd*`），**绝不写 loader1 / bootmon / program#0 / rtos / compress_pr / 启动区 / UPD / EEPROM**。
2. **回滚 = 拔电池**（或对单变量包写回原值）；**电源周期 ≠ 回滚**：电源周期只清 EL3 桩，DRAM 补丁/探针/洞会保留（v19_start 已证）。
3. **异常（黑屏 / 掉线 / 震动 / USB 2380 / 卡死 / 相机重启）→ 立即拔电池**，不反复重试、不留在服务模式读；恢复后按 §5.2 处理。
4. **禁止 PLAY+半快门**（本机身黑屏陷阱，救援链已判死，`analysis/468`）。
5. **服务模式 = `04DA:2370`**；`2380`（Linux 调试控制台）/ `2382`（FFS/PTP）= 不是服务模式，重进。
6. **只读只用受校验 PA**：`0x4_00000000..0x4_80000000`（脚本窗口 `0x4_00000000..0x4_7FFFFFFF`）；**不读 `0x8xxxxxxx` / `0x9xxxxxxx`**（`0x48` 会打死服务处理器）；**不读 `0x1600xxxx` / `0x1648xxxx` MMIO**（LDIV/AFPB/LRSB/CE_STAT/DISP；v95evf 批 B 事故即无守卫 MMIO/解引用）。
7. **每次新轮 / 换探针必须先拔电池冷启动**；**电源周期会清 EL3 写桩**（switch `0xFC64`），每轮 stage 前必须先重装 G1（`RESULT: PASS`）。
8. **同 boot 只能装一个探针**（同 cave `0x2900` 互斥）；换探针必须拔电池冷启动；`v95exit` 批 A→批 B 是唯一允许的同 boot 两批（同一探针）。
9. **一次只改一个变量**；改前记录原值；写清回滚；不叠加（不同时动 NOP/几何/行/T0）。
10. **触发必须是普通模式拍摄态真实快门 / 短录**；回放/服务界面按快门不产 SMC。
11. **本轮口径**：不装 A1；不动 `T0[42]=18` 与 `T0[46]=10`；不改 SDM23 body；不用 `v95evf`（CARRIER/FRAME）；不盲改状态字/指针。
12. 服务模式约 4 分钟会话窗口；`0x48` 预算按脚本 `--cap48` 控制（旧文档保守口径 420/150；01:13 实测 `read_pre_evf` 1526 次/约 34 s 成功，见 §3.5）；USB 超时要区分"读失败"与"内容不一致"。

### 上机前 60 秒检查清单
- [ ] 相机 USB 枚举 `04DA:2370`；已确认当前 DRAM 状态（或本轮决定拔电池冷启动）。
- [ ] G1 已装桩：`RESULT: PASS`，switch `0xFDB5 0x97FF`（否则先电源周期清 SRAM 再重装）。
- [ ] 本轮不装 A1 / sdm8c / sdm7c / SDM23 body。
- [ ] 探针唯一：本 boot 只装 `v95exit` **或** `v95conv` **或** `v95drop` **或** `v95geom` **或** `v95evf2` 之一；换包前已拔电池。
- [ ] 触发/录制姿势、模式（FULL 16:9 59.94p / 29.97p）、光圈、AF 模式已记录。
- [ ] 输出文件名不覆盖历史读数（建议新名，见 §1.7）。
- [ ] 异常处置已知：黑屏/掉线/震动/USB 2380 → 立即拔电池；回滚 = 拔电池/写回原值。

---

## 0. 一页总览

### 0.1 本轮目标
- **总目标（验收硬条件）**：FULL 16:9 59.94p **真 PDAF**（60p 行为：AF-C 合焦/追焦、录像带追焦、无拉风箱/不合焦）+ **取景满幅**。
- **本轮性质**：定位 + 单变量验证轮，**不是交付轮**。当前验收状态仍为 **NOT ACCEPTED**（数据/消费链大体通；行为 ❌、取景 ❌；AF-S / F1.8 vs F22 / 同堆栈 30p / 静照 / 文件级复核缺）。**行为通过前不宣称"60p 真 PDAF 交付"**。

### 0.2 当前状态（截至 2026-12-16 01:2x；本次整理未连相机复核）
| 项 | 状态 |
|---|---|
| 相机 | 服务模式 `04DA:2370` |
| DRAM 补丁 | **无 A1 的规范 A**：`361(A/B)+T0+A0 + SDM18+0x8E=1 + NOP-1 + NOP-2`（A1 已回滚，C 槽 old `08bef211`） |
| 探针 | **v95exit 已装（批 A+B，cave `0x4_1CA38900`=`f0aefef0`；洞 `0x4_1A017800` 首字 `0x34`=52 有计数）** |
| EL3 写桩 | 已随电源周期清（switch `0xFC64`）→ 本 boot 若要 stage 必须重装 G1 |
| 持久/基线读数 | `T0[46]=10`、`T0[42]=18`、A0 `6064/334/334`、`SDM18 +0x8E=1`、`NOP-1/2=1f2003d5`、`SDM10 7C/8C/8E=0/0/1`（01:13 实读，见 §3.5） |
| 行为（用户直述） | 60p：不合焦、拉风箱、录像不带追焦、取景左半（宽 3042/6084≈50%）；30p 正常；MF 有反应 |
| 历史 exit 读数 | `exit_read_60p.json`（00:10，**带 A1**，计划口径预览+录制）、`exit_read_60p_preview_noA1.json`（00:23，**无 A1，预览轮**）：两者均 `COMMIT_PATH_ACTIVE`（X1=X6=266/432、commit 100%、main_exit=0；X7=3414/4454、cov_n=2906/3792、G1/G2/G3=0）⇒ **60p 纯录 exit 读数缺、30p exit 读数缺** |
| NAND | 零写；回滚=拔电池 |

### 0.3 本轮要回答的 4 个问题 × 探针/包
| # | 问题 | 关键判据读数 | 主用探针/工具 | 状态 | 建议产物 |
|---|---|---|---|---|---|
| **Q1** | **AF 掉点门**：`0x388310` 之后 → `0x3830A0` 的调用率为何 u152 录制轮 99.9%（P5/P7=959/1104）、u155 预览+录 gate→call 9.2%（X1/X7=7.8%）、noA1 预览 11.4%（X1/X7=9.7%）？候选 C1（`D+0x56==0`→`out+0x80=6`）/ C2（w21 前置门 S12 `cam+0xB7C==0`、S17 `[ctx+0x818]&2`）/ C3b（`out+0x80∈2..5` + `state 0/7/8`）；以及 G1/G2/G3/提交/下游 | `v95drop`：out+0x80 直方图（O80）、D1/D2/D3/D4T/D4S/D5 计数、`D+0x56/58`、`cam+0xB7C`、`[ctx+0x818]`、`state`、S12/S17/S16/re-arm；`v95exit`：X1/X6/X12、G1/G2/G3、残差、X7_s78、X8/X9、X6_ctx560/nz560；`v95conv`：IN1/OUT1/FAST 对账 | **`v95drop`（就绪）**；`v95exit`、`v95conv` 就绪 | `drop_read_60p_rec.json`、`drop_read_60p_prevrec.json`、`drop_compare_60p.json`；`exit_read_60p_rec_noA1.json` |
| **Q2** | **AF 目标/过冲/限位/执行链**：`W34=u16[0x0F875C34]` 是 100、80 还是 ≈577（过冲 H-K）？`W06=u16[0x0F875C06]` 是否 ≈47728 覆盖 `S+B0`？fast-path（`0x383964`）命中率能否解释 pg60 90% 主出口？`ctx+57C` vs `S+D0`、`ctx+C`、`ctx+0`、`ctx+6F0`、`S+28/A8/AC/78` | `W34` 五桶直方图；`W06`/`W06==B0`；`B0==D0`；`fast_n/main_exit`；OUT1 的 `S+30/38/3C`、`ctx+57C/C/0/6F0`、`S+28`；IN1 的 `B0>D0/B0<D0`、`S+30` sdiv | **v95conv**（3 站单批；60p 录制/预览 + 30p 录制/预览 2×2） | **就绪**（98 PASS）；**注意 u170 先验**：静态/真机 F 区 `W34=80`、`W06=0` ⇒ 先读 live 再判（P4） | `conv_read_60p_rec.json`、`conv_read_60p_prev.json`、`conv_read_30p_rec.json`、`conv_read_30p_prev.json` |
| **Q3** | **取景几何**：发布几何是 `h/v=1/3, H=3408, W=6064`（跟 SDM10）还是 `2/2, H=3416`（跟 SDM18）？`frame_desc` 源是 3042/3032（H3′）还是 6064（H3）？`snapshot` 是否随 row109？`config_matches_row`？C/D/A/B 构造器各看哪个 eSM？ | publish `h/v/W/H/off`、`config_matches_row`、`snapshot_follows_row109`、drive eSM；**v95geom**：PUB/GW 几何 + FD 源 W/H + caller；C/D/A/B eSM、DISP 42/46、MON 一致性 | **read_pre_evf.py**（0 变量只读，先 P0 再 P3）+ **v95geom**（live PUB/GW/FD）+ `v95evf2`（可选，C/D/A/B+DISP/MON） | **全部就绪** | `pre_evf_20261216_p0.json`、`pre_evf_geometry.json`、`geom_read_60p.json`、`geom_read_30p.json`、`evf2_read_60p.json`（可选） |
| **Q4** | **30p 正对照**：30p 的 eSM→T0→SDM 是 `34→1(SDM1)` 还是 `46→10(SDM10)`？同项 `W34/W06/B0−D0/fast-path/提交率/掉点门` 与 60p 是否不同？ | 30p 臂：`W34/W06/OUT1/FAST`、`X1_esm/X1_t0sdm`、`commit_frac`、`G1/G2/G3`、`D5/CALL/out80`；同姿势 10 s | **v95conv 组 C/D**（W34/W06/fast-path/输出侧，**不采 eSM/T0**）；**v95exit 30p 臂**（唯一直读 eSM/T0）；**v95drop 30p 臂**（README §七：不装 SDM18/NOP；`drop_read_30p.json`） | v95conv/v95exit/v95drop 就绪 | `conv_read_30p_rec.json`、`conv_read_30p_prev.json`、`exit_read_30p.json`、`drop_read_30p.json` |

### 0.4 交付就绪表（编写时点 01:2x；全部交付物已到位）
| 交付物 | 路径 | 状态 |
|---|---|---|
| v95exit 探针 | `work/s9port/probe/v95exit/` + `work/round11/exit_probe_plan.md` | ✅ 就绪（110 PASS） |
| v95conv 探针 | `work/s9port/probe/v95conv/` + `work/round11/conv_probe_plan.md` | ✅ 就绪（98 PASS） |
| read_pre_evf 只读脚本 | `work/round11/read_pre_evf.py`（已修 0x5C 4 字节溢出；DRAM 走 `0x48`；`--cap48 4000`） | ✅ 就绪；01:13 已有真机一轮（`pre_evf_baseline.json`） |
| v95evf2（可选） | `work/s9port/probe/v95evf2/` + `work/round11/evf2_probe_plan.md` | ✅ 就绪（121 PASS，未上机） |
| 规范 A 补丁包 | `work/a12w_sdm10/build_361.json`、`build_t0.json`、`work/a0_area/build_a0_area.json`、`work/sdm18_8e/build_sdm18_8e.json`、`work/nop_37dce8/build_nop_37dce8.json`、`work/nop_dup_38969c/build_nop_dup_38969c.json` | ✅ 就绪 |
| **v95drop** + `drop_probe_plan.md` | `work/s9port/probe/v95drop/`（`README_v95drop.md`/`NOTES.md`/`SELFTEST` 133 PASS/build/stage/read/samples） + `work/round11/drop_probe_plan.md` | ✅ **就绪**（u168；命令/输出名/判读已回填 §2-P2/§3.3） |
| **v95geom** + `geom_probe_plan.md` | `work/s9port/probe/v95geom/`（`README_v95geom.md`/`NOTES.md`/`SELFTEST` 112 PASS/build/stage/read/samples） + `work/round11/geom_probe_plan.md` | ✅ **就绪**（u169；命令/输出名/判读已回填 §2-P3/§3.4） |
| **w06_skip**（4 B 代码）/ **w34_100**（2 B 数据） | `work/w06_skip/`（`README.md`+`build_w06_skip.json`+`verify_w06_skip.py` 40 PASS）；`work/w34_100/`（`README.md`+`build_w34_100.json`+`verify_w34_100.py` 40 PASS） | ✅ 就绪（u170）；**先读 live W06/W34 再决定投不投**（见 P4） |
| u170 汇总决策文档 | `work/round11/w06_w34_patches.md`（两包 README 引用） | ✅ 已落盘（含 live 读取 → 投/不投决策树 §3） |

### 0.5 时间盒与最小闭环建议
- **最小闭环（优先做，约 40–60 min 上机 + 读后判读）**：
  1. `P0`（2 min，当前 2370 即可；01:13 已跑，复跑/重试 T0/T1 块）；
  2. `P1` 组 A（60p 纯录 10 s）+ 组 B（60p 预览 10 s）— 每次冷启动；
  3. `P5` 30p 录制臂（v95conv 组 C；或 v95exit 30p 臂拿 eSM/T0）；
  4. 在任一 60p 录/预览后 warm boot 时顺带做 `P3` 的 `read_pre_evf` 几何读数。
- **有余量再加**：v95conv 30p 预览臂、`v95exit` 60p 纯录臂（补 exit 纯录缺读）、`evf2`、`v95drop`（已就绪）、`v95geom`（已就绪）、`P4` 单变量（仅当判据明确）。
- **每臂必记**：配置、冷启动次数、探针、模式/帧率、录制/预览、光圈、AF 模式/半按、目标运动、时长、读数文件、用户行为观察、异常。

---

## 1. 前置与标准流程

### 1.1 状态转换与术语
| 动作 | 做法 | 清什么 / 保留什么 | 何时用 |
|---|---|---|---|
| **拔电池冷启动** | 关机，拔电池 ≥5 s，重装开机 | 清 DRAM 补丁、探针/洞、EL3 桩、stale 洞 | 新轮、换探针、清脏洞、异常恢复、回滚 |
| **电源周期（不拔电池）** | 电源开关 off→on | 清 EL3 桩（switch→`0xFC64`）；**保留 DRAM 补丁/探针/洞** | 装完补丁/探针后切普通模式录；录完回服务模式读 |
| **服务模式** | 关机 → 按住 **PLAY+AF-ON** 开机 2–3 s 松手 → 插 USB → `04DA:2370` | — | stage / read；约 4 min 窗口 |
| **普通模式** | 电源开关进相机拍摄 UI，设 FULL 16:9 59.94p / 29.97p | — | 录/预览、触发 SMC |
| **G1 装桩** | `install_resume.py --stub work/el3warm/stub_write_0820c300.bin` | 写 SRAM 桩槽 `0x0820C300` + switch `0x0820CC2C`；不动 DRAM/NAND | 每次电源周期/拔电池后、stage 前；须 `RESULT: PASS` |
| **触发** | stage 打印 `ARMED` 后在拍摄态按一次快门 / 短录 2 s | 产生 SMC → EL3 写桩应用补丁 | 每个 `--apply` 包一次；探针批 A/B 各一次 |
| **回读** | stage 脚本自动回读；或下个会话用 read 脚本/只读 `0x48` 回读 | — | 每次触发后；判据见 §1.5 |

> ⚠ **电源周期不等于回滚**：DRAM 补丁/探针/洞会跨电源周期保留（v19_start 证）；全回滚 = 拔电池冷启动，或写回原值。
> ⚠ **触发后不要留在服务模式继续大量 `0x48` 读**（历史上会超时/卡 handler）；stage 脚本自带 DONE/APPLIED 回读属正常流程，读完立即进下一步或电源周期；若回读超时按 §5.2 处理。

### 1.2 标准顺序（canonical A，无 A1）
```
拔电池冷启动（清 DRAM/探针/洞/EL3）
  → 进服务模式 04DA:2370
  → G1 装 EL3 写桩（RESULT: PASS）
  → 361 A（4 desc）→ 361 B（1 desc）→ T0（4 desc）→ A0（3 desc）
  → SDM18+0x8E（1 B）→ NOP-1（4 B，MB_FLAGS=1）→ NOP-2（4 B，MB_FLAGS=1）
  → （可选 P4 单变量包，仅一个变量）
  → 探针批 A（→批 B，同 boot；v95exit 两批；v95conv 单批）
  → 电源周期（不拔电池）
  → 普通模式：FULL 16:9 59.94p（30p 臂则 29.97p）：预览 / 录 10 s
  → 电源周期（不拔电池）
  → 服务模式 → read 脚本
  → （回滚 = 拔电池；或写回原值）
```
- **不装 A1**（本轮口径；`exit_probe_plan.md` / `README_v95exit.md` 步骤 8 的 A1 是历史写法，本轮省略）。
- **不装 sdm8c / sdm10_7c；不动 T0[42]、T0[46]=10、row109**。
- 每包独立 `ARM → 真实快门/短录 → 等 DONE → 核对 APPLIED/回读`，确认后再下一包（可续装：中途 power cycle 后重装 G1 再继续未完成包）。
- 同一 boot 只装一个探针；换探针/新臂 → 拔电池冷启动。

### 1.3 标准命令块（以 v95conv 为例；v95exit 把步骤 8 换成两批，见 §2/§3.1）
```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动；进服务模式 04DA:2370（PLAY+AF-ON 开机）

# 1) G1 装 EL3 写桩（必须输出 RESULT: PASS；switch 应为 0xFDB5 0x97FF）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin

# 2) 361 批 A / 批 B（每次 --apply 会 ARMED，按一次快门/短录 2 s 触发）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E=1（仅 60p 臂）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8（MB_FLAGS=1）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 7) NOP-2 @0x38969C（MB_FLAGS=1）
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1

# 8) 探针（此处 v95conv：单批 A，4 desc；期望 DONE=0x5A5AA5A5 STATUS=0 APPLIED=4）
cd work/s9port/probe/v95conv
$PY stage_v95conv.py --plan-only
$PY stage_v95conv.py --apply --wait-done 60 --allow-baseline-mismatch

# 9) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p → 录 10 s（或预览 10 s）→ 停止
# 10) 电源周期（不拔电池）→ 服务模式 → 读
$PY read_v95conv.py --apply --mode 60p --out <workdir>/work/round11/conv_read_60p_rec.json
```
- `v95exit` 步骤 8 换成：
  ```bash
  cd work/s9port/probe/v95exit
  $PY stage_v95exit.py --plan-only
  $PY stage_v95exit.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
  $PY stage_v95exit.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
  ```
  期望批 A `APPLIED=7`、批 B `APPLIED=4`；两批都 DONE 后再进第 9 步。
- **30p 正对照臂**：同 0–2 步（361 A/B→T0→A0），**不装 SDM18/NOP/A1**；探针批 A（→批 B）；29.97p 预览/录 10 s；`read_*.py --apply --mode 30p --out ...`（详见 §2-P5）。
- **参数要点**：`--allow-baseline-mismatch` 只属于探针 stage 脚本（A+B+T0 无批 D 时 `t0_63` 常为 `0xFFFF`）；`stage_pkg.py` **没有** `--wait-done` / `--allow-baseline-mismatch`，它自己等 DONE 最长 90 s。`--flags 1` 用在 NOP/代码包（`stage_pkg` 默认已是 1，README 显式写出）。
- **正常录制不要加 `--allow-stale`**（仅安装验证/旧计数时用）。`--no-wait-done` 默认不要用；仅当你明确要在触发后立刻电源周期、下一会话再验证时使用，且必须事后回读 `MB_DONE/APPLIED`/洞首字确认。

### 1.4 参数速查（逐脚本 argparse 核对；不确定处以 README 为准）
| 脚本 | 关键参数 | 说明 |
|---|---|---|
| `work/ctl/install_resume.py` | `--stub ...`（`--new-lo` 默认 `0xFDB5`） | 装 G1；必须 `RESULT: PASS`；若提示 `switch not stock` → 先断电清 SRAM |
| `work/run_802/stage_pkg.py` | `--pkg`、`--apply`、`--batch {A,B,...}`、`--flags N`(默认 1)、`--revert`、`--only`、`--no-wait-done`、`--plan`、`--offline-final` | 每次 `--apply` 独立 ARM→等 DONE(90 s)→STATUS/APPLIED→回读；`--revert` 可写回已装批次；**无 `--wait-done`/`--allow-baseline-mismatch`/`--allow-stale`** |
| `work/s9port/probe/v95exit/stage_v95exit.py` | `--plan-only`、`--apply`、`--batch a/b/auto`、`--wait-done N`、`--allow-baseline-mismatch`、`--allow-stale`、`--allow-v93b-broken`、`--no-wait-done`、`--offline-final` | 两批 A/B；正常录制不加 `--allow-stale`；`--allow-v93b-broken` 仅残留 v93b 钩子时用 |
| `work/s9port/probe/v95conv/stage_v95conv.py` | `--plan-only`、`--apply`、`--wait-done N`、`--allow-baseline-mismatch`、`--allow-stale`、`--allow-v93b-broken`、`--no-wait-done`、`--offline-final` | 单批 4 desc；**无 `--batch`** |
| `work/s9port/probe/v95exit/read_v95exit.py` | `--apply`、`--mode {60p,30p}`、`--out`、`--anchors`、`--raw`、`--cave-file`、`--self-test` | `--anchors` 只作旁证（录后可能被 idle 改写）；默认只读洞+cave |
| `work/s9port/probe/v95conv/read_v95conv.py` | `--apply`、`--mode {60p,30p}`、`--out`、`--anchors`、`--raw`、`--cave-file`、`--self-test` | 同上 |
| `work/round11/read_pre_evf.py` | `--out`、`--log`、`--no-log`、`--cap48 N`（默认 4000）、`--self-test`、`--fake {baseline,b0,decoupled}`、`--no-human` | 0 变量只读；**不需探针/G1**；可先 `--self-test`；与任何探针兼容 |
| `work/a1_decouple/preflight_a1.py` | 仅 A1 回读；本轮不用 | 历史 A1 诊断工具 |
| `v95drop` stage/read | `stage_v95drop.py`：`--plan-only`、`--apply`、`--batch a/b/auto`、`--wait-done N`、`--allow-baseline-mismatch`、`--allow-stale`、`--allow-v93b-broken`、`--no-wait-done`；`read_v95drop.py`：`--apply`、`--mode {60p_rec,60p_prev_rec,60p,30p}`、`--out`、`--compare A B`、`--anchors` | 命令/输出名以 `README_v95drop.md` §七为准（已核对） |
| `v95geom` stage/read | `stage_v95geom.py`：`--plan-only`、`--apply`、`--wait-done N`、`--allow-baseline-mismatch`、`--allow-stale`、`--allow-v93b-broken`、`--no-wait-done`（单批，无 `--batch`）；`read_v95geom.py`：`--apply`、`--mode {30p,60p}`、`--out`、`--anchors` | 命令/输出名按 `README_v95geom.md` §5/§6（已核对） |

**常用参数用法（照抄即可；语义以各脚本 argparse/README 为准）**：
- `--allow-baseline-mismatch`：**探针 stage 脚本专属**（`stage_v95exit.py`/`stage_v95conv.py`/`stage_v95evf2.py`）；因 A+B+T0 无批 D 时 `t0_63=0xFFFF`（不是期望的 10），用于越过 361+T0 基线校验；`stage_pkg.py` 没有这个参数。
- `--wait-done 60`：探针 stage 脚本专属；ARM 后最多等 60 s 等快门/短录触发并读 `MB_DONE/STATUS/APPLIED`；`stage_pkg.py` 内部固定等 90 s，不接受 `--wait-done`。
- `--no-wait-done`：`stage_pkg.py` 与探针 stage 脚本都有；ARM 后**不等 DONE 就返回**。**正常流程默认不用**；仅当你要"ARM→触发→立刻电源周期、下一会话再验证"时才用，且必须在下一会话回读 `MB_DONE=0x5A5AA5A5`/`APPLIED`/洞与目标字节，否则不知道是否写入。
- `--flags 1`：`MB_FLAGS bit0=1` → 写桩写完执行 `ic ialluis; dsb; isb`（代码目标必须）；NOP-1/NOP-2/w06_skip 用 `--flags 1`；`w34_100` 是数据目标用 `--flags 0`（用 1 也无害）；`stage_pkg` 默认 1。
- `--revert`：`stage_pkg.py` 写回已装批次的 old 值（同包/同批）；用于单变量回滚（写回原值）；拔电池仍是最彻底回滚。
- `--allow-stale`：仅安装验证/洞已有旧计数时用；**正常录制不加**（新洞预读须全 0）。
- `--anchors`：`read_v95exit/conv` 的额外静态 PA 只读旁证；录后可能被 idle 改写，仅旁证。

### 1.5 每次触发后回读检查表（**必须逐项核对**）
> 判据三件套：`MB_DONE = 0x5A5AA5A5`、`MB_STATUS = 0`、`MB_APPLIED = 本批 desc 数`（`MB_SKIPPED` 应为 0），且脚本逐项 `回读 ... OK`。若用 `--no-wait-done`，必须另会话回读上述三值 + 洞/目标字节确认。

| 步骤 | 期望脚本输出 | 关键 PA 回读 / 不变量 |
|---|---|---|
| G1 装桩 | `slot verify: OK`；`switch now : 0xFDB5 0x97FF`；`RESULT: PASS` | switch `0x0820CC2C`=`0xFDB5 0x97FF`（stock `0xFC64`） |
| 361 批 A | `STATUS=0 APPLIED=4`；4 项回读 OK | `sdm10_body` PA `0x4_1EAF9F60` 192 B=NEW；`map10` `0x4_1EAF0DD2`=03；`tg10_linebase` `0x4_1EAF3B4C`=c8000000；`vdout10` `0x4_1EAF1438` 44 B=NEW |
| 361 批 B | `APPLIED=1` | `T0[46]` PA `0x4_1EAD48C8`=`0a000000`（10）；`T0[42]` `0x4_1EAD48B8`=`12000000`（18） |
| T0 门 | `APPLIED=4` | SDM10 `f0c/o13/f28/o23`=`4/1/4/1`（PA `0x4_1EAFA002/004/010/012` = `0400/0100/0400/0100`） |
| A0 | `APPLIED=3` | SDM10 area：`0x4_1EAFA008`=b017(6064)、`0x4_1EAFA00A`=4e01(334)、`0x4_1EAFA018`=4e01(334) |
| SDM18+0x8E | `APPLIED=1` | `0x4_1EAF99EE=01`（同字 `0x4_1EAF99EC` 读 `01 00 0d 00`）；`SDM10 +0x8E` 仍 `01` |
| NOP-1 | `APPLIED=1` | `0x4_1CDB3CE8=1f2003d5`（stock `60090054`） |
| NOP-2 | `APPLIED=1` | `0x4_1CDBF69C=1f2003d5`（stock `a0150054`） |
| v95conv 批 A | `APPLIED=4`；`cave=pkg`；3 站点 pkg；新洞预读全 0 | cave `0x4_1CA38900` 起 720 B sha `440a1caa…`；hook：IN1 `0x4_1CDBFBD8`=`4ae3f117`、OUT1 `0x4_1CDB9B44`=`d0fbf117`、FAST `0x4_1CDB9968`=`80fcf117` |
| v95exit 批 A | `APPLIED=7`；`cave=pkg`；A 6 站点 pkg；B 4 站点 stock；新洞预读全 0 | cave `0x4_1CA38900` 起 872 B sha `21fb5ad7…`；站点 hook 字见 §3.1（`0x3830B4=13fef117`、`0x3834B4=2ffdf117`、`0x383974=0efcf117`、`0x383A34=eefbf117`、`0x383B44=b7fbf117`、`0x389414=a0e5f117`） |
| v95exit 批 B | `APPLIED=4`；A/B 站点均 pkg；`cave=pkg` | `0x36436C=ef79f217`、`0x79E904=a190e117`、`0x388130=abeaf117`、`0x383B1C=49fcf117` |
| 探针读 | `cave.installed=true`；非 `PROBE_BLIND`/`NO_HOOKS_HIT` | 洞 `0x4_1A017800` 有计数；`read` 的 `verdict`/`analysis` 自洽（见 §1.6） |
| 回读失败 | `MISMATCH`/`DONE 超时`/`stub 失败` | 按 §5.2；**不要**用 `--allow-stale` 绕过；先查触发/桩/状态 |

> 补充：`311`/`361` 批 A 与 B 之间 `T0[46]` 应仍为 7；**T0 包（4 项）必须装在 361 B 之后、A0 之前**。`T0[42]=18` 全程不动；`T0[63]` 常为 `0xFFFF`（A+B+T0 无批 D），所以探针 stage 需 `--allow-baseline-mismatch`（`stage_pkg` 无此门）。

### 1.6 录/预览姿势规范（2×2 对照必须同姿势）
- **60p**：FULL 16:9 **59.94p**；光圈 **F1.8**；**AF-C、不半按**；目标动（近→远/来回，持续 10 s）；预览 = 不动快门 10 s；录 = 按快门录 10 s 后停止。
- **30p**：FULL 16:9 **29.97p**；同光圈/同 AF/同目标运动/10 s；**不装 SDM18/NOP/A1**。
- 每臂把"模式/帧率、录制 or 预览、时长、光圈、AF 模式/半按、AF 区、目标运动、探针/配置、冷启动、读数文件、用户行为观察"写进 `work/round11/` 的当轮记录（建议在读数 JSON 旁加一短注或日志）。
- **口径提醒**：
  - `v95exit` 60p/30p 臂按 README 是 **预览 10 s + 录制 10 s 累计**；
  - `v95conv` 组 A=60p **纯录** 10 s、组 B=60p **纯预览** 10 s、组 C=30p 纯录、组 D=30p 纯预览（各臂独立冷启动）；
  - `v95drop`/`v95geom` 以各自 README/plan 为准（`P2` 计划为 60p 纯录 vs 60p 预览+录，`P3` 为 60p 录/预览）。
- 行为观察项（每臂记录）：合焦/拉风箱/迟钝/录像是否追焦；取景满幅还是左半；有无花屏/报错/震动/掉线；文件分辨率（1920×1080 还是 1920×1072）。

### 1.7 建议输出文件名（避免覆盖历史读数）
| 用途 | 建议文件名 | 说明 |
|---|---|---|
| P0 只读 | `work/round11/pre_evf_20261216_p0.json` + `.log` | 已有 01:13 `pre_evf_baseline.json`/`read_pre_evf.log`，可复跑新名 |
| P1 | `conv_read_60p_rec.json`、`conv_read_60p_prev.json`、`conv_read_30p_rec.json`、`conv_read_30p_prev.json` | conv 计划 §7 命名 |
| P2 | `drop_read_60p_rec.json`、`drop_read_60p_prevrec.json`、`drop_compare_60p.json` | README §七/plan §3 命名；30p 可选 `drop_read_30p.json` |
| P3 | `pre_evf_geometry.json`、`geom_read_60p.json` | geom 命名以 u169 为准 |
| P4 | 按包 README；回滚验证可存 `*_revert.json` | 记录原值 |
| P5 | `exit_read_30p.json`（v95exit）/ `conv_read_30p_*.json`（v95conv） | 用哪个探针就用哪套命名 |
| 可选 evf2 | `evf2_read_60p.json`（30p 对照 `evf2_read_30p.json`） | evf2 计划命名 |

---

## 2. 本轮上机顺序（P0 → P5 + 可选 evf2）

> 顺序原则：**先只读、再只读探针、再行为/几何、最后单变量**。每个探针臂独立冷启动；同 boot 不混探针。
> 若交付物未到位：P2/P3 的探针部分先跳过或延后；**不要用未交付的脚本名/参数**。P3 的 `read_pre_evf` 部分现在就能做。

### P0（只读，当前即可；约 2 min）— `read_pre_evf.py --cap48 4000`
**目的**：确认当前 DRAM 规范 A 基线（row109=46 / T0[42]=18、T0[46]=10 / T1 / SDM10 7C=0、8C=0、8E=1 / SDM18 8E=1 / NOP 不在本脚本视野）；顺带重试 01:13 超时的 T0/T1 块；为 P3 做基线对照。

**命令**：
```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 离线自测（不连相机；FakeCam 五组断言，应 PASS）
$PY work/round11/read_pre_evf.py --self-test

# 真机：相机在服务模式 04DA:2370；只读 DRAM，不需 G1、不需探针
$PY work/round11/read_pre_evf.py --cap48 4000 \
    --out work/round11/pre_evf_20261216_p0.json \
    --log work/round11/read_pre_evf_20261216_p0.log
```
**说明**：`--cap48` 默认已是 4000（脚本头注释"默认 160/块读走 0x5C"是旧文案，以 argparse 为准）；`0x5C` 只支持 32 位地址，DRAM 块读实际走 `0x48`；`--cap48 4000` 为完整一轮留足预算（01:13 实测 n48=1526）。**不要用旧 `--log` 路径覆盖 01:13 日志**（建议新名）。

**01:13 已有真机读数（`pre_evf_baseline.json`，供对照；非本轮新跑）**：
| 项 | 01:13 读数 | 判读 |
|---|---|---|
| row109 / row110 eSM | 46 / 46 | 活动行 46；row110 30p 行 46 |
| T0 标量（`scalars`） | T0[42]=0x12(18)、T0[46]=0x0a(10)、T0[52]=0xffff | 规范 A 基线 ✓（**verdict 里 T0_42/T0_46 显示 null 是块读超时后的脚本展示 bug，不是相机没值**） |
| T1 标量 | T1[42]=0x40000005、T1[46]=0x1000000e | 42=video 类 / 46=live 类 ✓ |
| SDM10 块 | 7C=0、8C=0、8E=1（`H_win=6084,V_win=1138,h=1,v=3,Hact=6064,Vact=1136`） | 361+T0 基线；sdm8c/sdm7c 已回滚 ✓ |
| SDM18 块 | 8E=1（`H_win=3042,V_win=1718,h=2,v=2,Hact=3032,Vact=1708`） | 诊断字节 ✓ |
| publish | `3/3, W=6060, H=4026, off=(4,32), flag=0` | **服务模式 idle 值（eSM0/SDM5 h3v3 族）**，不是 60p 录制/预览 config；**不能据此判 config** |
| drive eSM | snapshot/movieCtx/E78/E48/EA8/sensor 全 0 | idle 未 apply/已清零；正常 |
| eSensorMode | 0/0/0 | idle |
| frame_desc | 4 路值 `0x280000003c0` / `0x1e0000002d0` 等；脚本按指针守卫 skip（`ptr-not-in-0x1_/0x4_-window`） | **u169 NOTES §1.3 已证 `0x1_0FABD318` 4×u64 是通道打包参数（如 `0x1e0000002d0`），不是大 desc 指针**；`read_pre_evf` 的 `frame_desc_source` 可能恒 `unknown`，H3/H3′ 以 v95geom FD 站（消费者 desc+0x20/+0x24）为准；01:13 读数见 `.json` |
| 错误 | 2 次 `USBTimeoutError`：`t0_t1_list1` 块（`0x4_1EAD4800`, 0x400 B）、`t2_t3_t4` 块（`0x4_1EAD7C00`, 0x800 B） | 大块 0x48 读超时；标量/其它块成功；**重跑或读 `scalars`** |

**判读与注意**：
- 只认：`row109_esm=46`、`T0_42=18`、`T0_46=10`、`SDM10 7C/8C/8E=0/0/1`、`SDM18 8E=1`；NOP-1/2 不在 read_pre_evf 视野（需 `stage_pkg`/`0x48` 回读）。
- `T0/T1` 块超时时：看 JSON `scalars.T0_42/T0_46/T1_42/T1_46`，不要被 `verdict.T0_* = null` 误导；可重跑一次（新服务会话）。
- 标量 4 B 读会跨字段：`sdm10_8c` 标量可能显示 `0x10100`（=8C=00,8D=01,8E=01），`sdm18_8e` 标量可能显示 `0xd0001`；**以块解析 `summary.sdm10`/`summary.sdm18` 为准**。
- 本脚本**不写相机、不跑 stage/apply、不碰 MMIO**；与任何探针 live 兼容，可在 P0/装探针前后随时读。

### P1（就绪；主判之一）— `v95conv`：60p 录制 + 60p 预览（2 臂）
**目的**：回答 Q2（W34 是否 100 / ≈577；W06 是否 ≈47728 覆盖 B0；fast-path 命中率；ctx+57C/C/0/6F0；S+28/A8/AC/78），并给 Q1 提供 IN1/OUT1/FAST 对账。
**前置**：每臂独立拔电池冷启动；canonical A（361 A/B→T0→A0→SDM18+0x8E→NOP-1→NOP-2；**无 A1**）→ v95conv 单批 A → 电源周期 → 普通模式。
**命令**（组 A = 60p 纯录 10 s；组 B = 60p 预览 10 s）：
```bash
# —— 组 A：60p 录制（冷启动 → 服务模式 → G1 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 → NOP-2）
# 同 §1.3 步骤 0–7
cd work/s9port/probe/v95conv
$PY stage_v95conv.py --plan-only
$PY stage_v95conv.py --apply --wait-done 60 --allow-baseline-mismatch
# 期望 DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；cave=pkg；3 站点 pkg；新洞预读全 0

# 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p → AF-C 不半按 / 目标动 / F1.8 / 录 10 s → 停止
# 电源周期（不拔电池）→ 服务模式 → 读
$PY read_v95conv.py --apply --mode 60p --out <workdir>/work/round11/conv_read_60p_rec.json

# —— 组 B：60p 预览（重新拔电池冷启动 → 重做 §1.3 0–7 + stage_v95conv）
# 电源周期 → 普通模式 FULL 16:9 59.94p → 预览 AF-C 10 s（不动快门，目标动/F1.8）
# 电源周期 → 服务模式 → 读
$PY read_v95conv.py --apply --mode 60p --out <workdir>/work/round11/conv_read_60p_prev.json
```
**判读入口**：先看 `verdict.conclusion/codes/reasons/warnings/hypotheses/next` 与 `[BAR]`；对账 `out_n/IN1_n`、`main_exit=IN1_n−OUT1_n`、`FAST_n≤main_exit`、桶和=IN1_n、`in_w06eq≤in_w06nz`、`in_b0eqd0≤in_s30z`。
- **第一判据 W34**：`w34_gt100_frac≥0.5`（101–200 或 >200 桶）→ `K_GT_100_OVERSHOOT_SUSPECT`（≈577 → 约 5.77× 放大）；`W34=100` 主导 → 排除 K 放大；`W34<100` → 欠驱动；混合 → 按 D54/S1C/录制态拆。
- **fast-path**：`fast_n/main_exit≥50%` → `FASTPATH_DOM`；`fast_n≈0` 而 `main_exit` 大 → 主出口不是 fast-path（需 P2/下一包补门计数）；`main_exit=0` → 全部提交（类 ex60）。
- **W06/B0**：`w06eq_frac≥50%` → `W06_SUPPLIES_B0`（B0 主要来自 W06 覆盖）；对比 `w06 last` 是否 ≈47728（`0xBA70`，u165 预测）。`B0==D0` 高且 `S+30==0` 高 → fast-path 解释；`B0` 越出 `[S+A8,S+AC]` → `LIMIT_CLAMP`/`S28_LIMIT_HIT`。
- **输出侧**：`ctx+57C−S+D0`；`ctx+57C==S+38`；`ctx+C` vs `|S+3C|*S+C8`；`ctx+0`（s8，`+1`/`0xFF=−1`）；`ctx+6F0`；`S+28=2/3`。
- **常见异常**：`PROBE_BLIND`（cave 不符/旧探针 live/未装）→ 拔电池冷启动重装；`NO_HOOKS_HIT`（未触发/未录）；`ENTRY_NOT_REACHED`（IN1=0 其它非 0）；`30P_CONTROL_UNEXPECTED`（30p 臂安装/姿势/冷启动错）；`TARGET_MISMATCH`（S+24≠2 或非 S1C=0）；`CTX_C_SCALED`（未采 w27/w28，正常 warning）。
- **注意**：IN1 的 `S+30/S+3C/ctx+57C` 是上一拍值；本拍输出看 `out_*` 或 `in_s30calc`；`W06==B0` 在 W06≠0 时近似恒等；无逐拍环（4 组 last+方向计数）；不采 eSM/T0/w27/w28/P+0x6A；计数非原子，看比例/量级；30p 不预设提交比例。

### P2（**就绪**）— `v95drop`：60p 纯录 vs 60p 预览+录（掉点门）
**目的**：回答 Q1（掉点门 D1/D2/D3/D4/D5；C1/C2/C3b/re-arm）与"99.9% vs 9%"是否复现。
**当前状态（编写时点）**：`work/s9port/probe/v95drop/` 已出 `README_v95drop.md`、`NOTES.md`、`SELFTEST_v95drop.txt`（**133 PASS / 0 FAIL**）、build/stage/read/unicorn/stage_sim/samples；`work/round11/drop_probe_plan.md` 已落盘（命令/输出名/判读与 README 一致；下方逐条核对自 README §七 + plan §3）。
**build 事实**：`probe_hash=1db0a032…`；cave code 860 + pad 4 = **864 B**（`0x2900..0x2C60`，余 8 B）；11 站：`Y1 0x389AF0`（route-A 掉落判定点；**不是** `0x389414`）、`D12 0x389DDC`（`0x3841F0` 返回后）、`D3 0x389C5C`（gate ret1→`S+6D!=0`）、`D4T 0x389BA8`（elapsed 超时写 S98=6/S9C=5）、`D4S 0x389E4C`（S98 判定入口）、`D5 0x389E5C`（`S98!=6` 后 `cbnz w21` 前）、`CALL 0x389BD0`、`RB 0x389868`、`O80 0x3825D0`（out+0x80 最终写）、`S16 0x389950`、`ARM 0x387C70`（re-arm）；洞 `0x4_1A017800`（47 字段）。**批 A = 8 desc / NEW 892 B**（cave + `y1/d12/d3/d4t/d4s/d5/call`；预期 `APPLIED=8`）；**批 B = 4 desc / NEW 16 B**（`rb/o80/s16/arm`；预期 `APPLIED=4`）；两批都 DONE 后再录。
**命令（两臂；每臂独立拔电池冷启动）**：
```bash
# 冷启动 → 服务模式 → G1 → 361 A/B→T0→A0→SDM18+0x8E→NOP-1→NOP-2（§1.3 0–7）
cd work/s9port/probe/v95drop
$PY stage_v95drop.py --plan-only
$PY stage_v95drop.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95drop.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
# 电源周期（不拔）→ 普通模式 FULL 16:9 59.94p → 纯录 10 s（AF-C 不半按/目标动/F1.8）→ 停止
# 电源周期（不拔）→ 服务模式 → 读
$PY read_v95drop.py --apply --mode 60p_rec --out <workdir>/work/round11/drop_read_60p_rec.json

# 第二臂：重新拔电池冷启动 → 重做全套 → 预览 AF-C 10 s → 再录 10 s → 停止 → 电源周期 → 服务模式 → 读
$PY read_v95drop.py --apply --mode 60p_prev_rec --out <workdir>/work/round11/drop_read_60p_prevrec.json

# 两臂对比
$PY read_v95drop.py --compare <workdir>/work/round11/drop_read_60p_rec.json \
  <workdir>/work/round11/drop_read_60p_prevrec.json \
  --out <workdir>/work/round11/drop_compare_60p.json
```
（`--mode`：`60p_rec`（默认）/`60p_prev_rec`/`60p`/`30p`；**输出名按 README**：`drop_read_60p_rec.json`、`drop_read_60p_prevrec.json`、`drop_compare_60p.json`；可选 30p 臂：配置 `361+T0+A0`（不装 SDM18/NOP/A1）、`--mode 30p`、`drop_read_30p.json`；30p 不装 NOP-2，**S16 可能命中**。）
**读判（README §六，命令/输出名已对齐）**：
- 有效性：`cave.installed=false`→`PROBE_BLIND`；洞全 0→`NO_HOOKS_HIT`；Y1=CALL=out80=0 且 RB>0→`ROUTE_B_ONLY`；Y1=CALL=out80=0→`ENTRY_NOT_REACHED`。
- 口径：`gate入口=Y1_n`；`call_frac=CALL_n/Y1_n`（对照 u152 `959/960=99.9%`、u155 `266/2906=9.2%`）；`D5_nz:=CALL_n−RB_call`；`call_frac_routea=D5_nz/Y1_n`；`route-B 调用=RB_call`。
- 恒等式（2%/5 计数容差；`Y1_IDENTITY_OK/MISMATCH`）：`Y1_n=D3_n+D4S_s6+D5_zero+D5_nz`；`CALL_n=D5_nz+RB_call`；`out80_total=Y1_n−D3_n`；`Y1_d1≈out80_6`；`Y1_d2cand≈out80_2..5`；`Y1−d1−d2cand≈out80_0+out80_1`；`D5_est:=D5_zero−Y1_d1−D2kill`（可略负→warning/D3_n）。
- **第一决策点 out+0x80**：
  - **main(0/1) 为主**（`main_frac≥0.5`）→ `D5_est_frac≥0.5`→**C2**；`S17kill≥S12kill>0`→`C2_W21_KILLED_S17`；否则 `S12kill>0`→`C2_W21_KILLED_S12`；都 0→`C2_W21_KILLED`（未归因）。
  - **other(2..5) 为主** → `D2kill_frac≥0.4` 或 `D2kill≈out80_2..5`→**C3b**（`C3B_OUT80_OTHER_STATE_BAD`；last state∉1..6 加 `STATE_BAD_LAST`）；否则 `OUT80_OTHER_NO_D2`。
  - **6 为主** → `out80_d56==0 ∧ D1>0`→**C1**（`C1_OUT80_SIX_D56_ZERO`+`D1_DOM`+`ROUTEB_CALL`）；否则 `OUT80_SIX_NOT_C1`。
  - mixed → `MIXED_DROP_GATES`。
- **D3/D4 优先分支**：`D3_frac≥0.5`→`D3_GATE_RET1_DOM`（看 `d3_last_s9c` 1/3/4；`arm_n` 高频加 `REARM_ACTIVE`）；`D4_frac≥0.5`→`D4_S98_STICKY_DOM`（`D4S_s6>D4T_n`→`STICKY_S98`，否则 elapsed 主导）。
- **S12/S17/S13/S16**：S12 杀=`y1_b7c==0 ∧ lens(158,159,153)=(非0,非0,1)`；S17 杀=`y1_ctx818_ok>0 ∧ y1_ctx818_0&2`；S13 看 `y1_s20∈{2,3}` 候选；S16 看 `s16_n`（60p 装 NOP-2 期望 0；>0=NOP-2 未装/30p 臂）。
- **模式 code**：`60p_rec`→`60P_RECORD_OK`（call_frac≥0.8 且 main 主导）/`60P_RECORD_DROP`（≤0.3）/`60P_RECORD_PARTIAL`；`60p_prev_rec`→`60P_PREVIEW_RECORD_DROP`/`OK`/`MID`；`30p`→`30P_CONTROL_OK/UNEXPECTED`；`--compare`→`PREVIEW_RECORD_RESIDUAL`/`BOTH_ARMS_DROP`/`BOTH_ARMS_PASS`/`ARMS_INCONCLUSIVE`。
- 离线样例（**假数据，非真机**）：`60p_rec`：Y1=960→CALL=959（99.9%，out80=MAIN）→`MAIN_OUT80_NO_DROP`+`60P_RECORD_OK`；`60p_prev_rec` C2S17：Y1=2906→CALL=266（9.2%）→`C2_W21_KILLED_S17`+`60P_PREVIEW_RECORD_DROP`；`C3B`：Y1=3000、other=2700、D2kill=2700、state=0→`C3B_OUT80_OTHER_STATE_BAD`；`--compare` 前两者→`PREVIEW_RECORD_RESIDUAL`。
- **单变量（P4c）**：若门=S12/S17，优先行为变量（AF-C/AF-S、半按、目标动/静、F1.8/F22、录制/预览）对照 `cam+0xB7C`/`[ctx+0x818]` 与调用率；不盲改地址；若 u168/u167 给单变量包，按 README。
**注意**：`v95drop` 与 v95exit/v95conv/v95geom/evf2 同 cave `0x2900` 互斥；换包必拔电池；两批都 DONE 后再录；正常录制不加 `--allow-stale`；不读 MMIO；`--anchors` 可选旁证；S12/S17 为 Y1 时刻派生（时序边界见 NOTES §2-3），差大时以 `D5_est` 为主；`O80 0x3825D0` 与 v95postgate 同址（旧包 live 被拒）。

### P3（就绪）— 取景几何：config / 源 / 下游（read_pre_evf + v95geom；可选 evf2）
**目的**：回答 Q3：publish 几何（`1/3, H=3408` vs `2/2, H=3416`）、`config_matches_row`、`snapshot_follows_row109`、`frame_desc_source`（`HALF_3042/3032` = H3′ vs `FULL_6064` = H3）、驱动物 eSM；分叉取景病灶。
**A. read_pre_evf（就绪；P0 之后做 warm-boot 几何读数）**：
1. 在任一 60p 臂（10 s 预览+录，或 P1 组 A/B）**停止后** → 电源周期（不拔电池）→ **尽快**进服务模式 → 跑：
   ```bash
   cd <workdir>
   source work/mac/env.sh
   PY=.venv-mac/bin/python
   $PY work/round11/read_pre_evf.py --cap48 4000 \
       --out work/round11/pre_evf_geometry.json \
       --log work/round11/read_pre_evf_geometry.log
   ```
2. **判读规则**（脚本 `verdict`；详见 §3.5）：
   - `publish`: `1/3 & H=3408` ↔ SDM10（h1v3）；`2/2 & H=3416` ↔ SDM18（h2v2）；`1/3 & H=4026` ↔ SDM23；`3/3 & H=4026, W=6060` = 服务模式 idle（eSM0/SDM5 h3v3，**01:13 已见**，不能当 60p config）。
   - `config_matches_row=true`：publish 与活动行 eSM 经 T0 的预期一致（config 跟活动行）；false → 查显示/config 跟随对象（evf2 DISP/MON）。
   - `snapshot_follows_row109=true`：快照随行（321 预期）；若后续 row109→42 会连带拖 D/文件/PD（u164）。false = 解耦（低概率，需查 movieCtx/E78 谁跟）。
   - `frame_desc_source`：`HALF_3042/3032` = H3′；`FULL_6064` = H3（若缓冲右半空）；**但 u169 NOTES §1.3 证 `0x1_0FABD318` 4×u64 是通道打包参数而非 desc 指针** ⇒ 本项可能恒 `unknown`；**H3/H3′ 的直接判据改用 v95geom 的 FD 站**（消费者 `0x102C6E0` 的实际 desc `+0x20/+0x24`）。
   - `drive_esm`：snapshot/movieCtx/E78/E48/EA8/sensor 是否全 46（或 42/0 混）。
3. **重要 caveat（01:13 实测 + u169）**：服务模式 **idle** 下 publish=3/3 H=4026、drive eSM 全 0（见 §3.5）。`frame_desc` 4 路 skip：按 u169 NOTES §1.3，`0x1_0FABD318` 4×u64 本身是通道打包参数（`0x280000003c0`/`0x1e0000002d0` 正是这类值），**不是 idle 没填**；H3/H3′ 以 v95geom FD 为准。若 60p 预览+录后 warm boot 仍读到 publish 3/3/4026、drive 全 0，说明服务模式进入后配置已被 idle 覆盖 → `read_pre_evf` 无法取录制态 publish；此时改用（a）行为判据（取景满幅/左半、文件 1080/1072）、（b）evf2 live 构造器 eSM/ DISP/MON、（c）v95geom 的 PUB/GW/FD live 站、（d）另立安全 live 读点（LDIV/MMIO 需专门安全站/EL3，**不得用 0x48 直接读 0x1600xxxx**）。
**B. v95geom（就绪；README+plan）**：`work/s9port/probe/v95geom/` 已出 `README_v95geom.md`/`NOTES.md`/SELFTEST（**112 PASS / 0 FAIL**：unicorn 30 + read 23 + stage 离线 24 + stage_sim 35）/samples + `work/round11/geom_probe_plan.md`。build 事实：`probe_hash=5969ecce…`；cave code 844 + pad 4 = **848 B**（余 24 B）；**单批 A = 4 desc / NEW 860 B**（cave + 3 站）；3 hook：`PUB 0x8AEB6C`（`0x8AE9D0` 发布几何写后；采 published `+0..+0x24`、flag `0x17053EFC`、drive eSM、caller LR）、`GW 0x8AE5F0`（`0x8AE420` 收尾；采 flag/drive eSM/off/W/H/h/v/caller LR + h/v 直方图 1/3 vs 2/2）、`FD 0x102C76C`（`0x102C6E0` 读 `desc+0x20` 处；采 4 路 `desc+0x20/+0x24` 源 W/H、desc 指针、per-channel 计数/首末 W/H）；洞 `0x4_1A017800`（63 字段）。
**组 A（60p；优先）= 预览 10 s + 录 10 s（同一轮，累计）**；**组 B（30p 对照）= 361 A/B→T0→A0（不装 SDM18/NOP/A1）→ 预览 10 s + 录 10 s**；两组各自拔电池冷启动。命令/期望见 §3.4（`APPLIED=4`；`geom_read_60p.json`/`geom_read_30p.json`）。若 PUB/GW last 与 hist 跨态歧义，可另做 preview-only/record-only 子臂（额外冷启动）；时间只够 1 组时先组 A。离线样例 verdict：`SDM10_CONFIG_SRC3042`、`SDM18_CONFIG_SRC3042`、`SDM10_CONFIG_SRC6064`、`SDM18_CONFIG_SRC6064`、`*_FD_NONE`、`30P_CONTROL`。
命令（argparse 核对；**以 README/plan 为准**）：
```bash
# 冷启动 → G1 → 361 A/B→T0→A0→SDM18+0x8E→NOP-1→NOP-2（60p 臂；无 A1）
cd work/s9port/probe/v95geom
$PY stage_v95geom.py --plan-only
$PY stage_v95geom.py --apply --wait-done 60 --allow-baseline-mismatch   # README：期望 DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；cave=pkg；3 站点=pkg
# 电源周期 → 普通模式 60p 录/预览 → 电源周期 → 服务模式 → 读
$PY read_v95geom.py --apply --mode 60p --out <workdir>/work/round11/geom_read_60p.json
# 30p 对照另冷启动（361+T0+A0，不装 SDM18/NOP/A1）：--mode 30p --out .../geom_read_30p.json
```
**判读（README §5）**：`SDM10_CONFIG_SRC3042`（PUB 1/3 3408 + FD 3042/1718）→ config 跟 SDM10 h1v3、源 3042 ⇒ H-merge；下一步 B0 或生产者 LDIV/h-mix（先看 GW 是否混用 `GW_HV_MIXED`、caller 是否 `GW_CALLER_GWRITE`）。`SDM18_CONFIG_SRC3042`（2/2 3416 + FD 3042/1718）→ config 已跟 SDM18、源仍 3042 ⇒ 源/显示源窗侧；**B0 不再首选**；查 LDIV/h-mix、VOU 源窗、缓冲右半。`SDM10_CONFIG_SRC6064`（FD 6064/3408）→ config h1v3/源全宽；仍左半 ⇒ 显示窗/裁剪（VOU/DISP/CE）；满幅 ⇒ 左半消失。`SDM18_CONFIG_SRC6064` → config+源均全宽；仍左半 ⇒ 显示窗/VOU/CE 或写侧；看 GW W/H/h/v 与 caller。`CONFIG_*_FD_NONE` → PUB config 已定、FD 未命中（0x102C6E0 未走）；以 PUB+GW 判 config/画布，H3/H3′ 待下包/锚点。**u169 NOTES §1.3**：`0x102C6E0` 消费的 desc 是 `0x102D120` 栈上帧描述符（由 `0x102C4D0` 从 per-channel state 裁出），`+0x20/+0x24` 才是实际源 W/H；`0x1_0FABD318` 4×u64 是通道参数，不是 desc 指针 ⇒ **H3/H3′ 直接看 v95geom FD**，read_pre_evf 的 `frame_desc_source` 仅旁证（可能恒 unknown）。与 read_pre_evf 的 `config_matches_row`/`snapshot_follows_row109` 联读。
**C. 取景分叉（无论用哪支探针，按此判）**：
| 读数组合 | 判读 | 下一步 |
|---|---|---|
| config `1/3 H=3408`、源 `HALF 3042/3032`、仍左半 | config 跟 SDM10 h1v3（消费侧）而源 h2v2 → H-merge；config 侧与源不匹配 | 首选 **B3（生产者/源窗口）** 或有条件 **B0**（仅当 `snapshot_follows_row109=false` 或明确接受失 1080/PD；u164 §5.3） |
| config `2/2 H=3416`、仍左半、源 3042 | 病灶在源/源窗口/下游（H3/H3′），row/T0 不是根因 | **B3/显示路线**；B0 无意义（u164 §5.3 证伪条件） |
| config `2/2 H=3416`、源 3042、取景满幅 | config 与源匹配；B0 类改动生效 | 仍必须判 1080 文件与 PD/AF（u164 §5.3）；不因满幅直接交付 |
| config `1/3` 或 `2/2`、源 `FULL 6064`、仍左半 | 源全宽但显示窗/裁剪/写侧异常（H3 或 VOU/CE） | 看 v95geom GW W/H/h/v 与 caller；查显示窗/VOU/CE/写侧（B3；需安全 live 站/EL3） |
| config `1/3`/`2/2`、源 `FULL 6064`、满幅 | 源全宽 + config 匹配 | 判 1080 文件 + PD/AF；记录为满幅对照 |
| config `3/3 H=4026`、drive 全 0 | 服务模式 idle，非录制态 | 重做 60p 预览+录 → 电源周期 → 尽快进 2370 重读；或改走 evf2/v95geom/行为 |

### P4（条件；单变量；**w06_skip / w34_100 已交付（u170）**）
**原则**：P1/P2/P3 给出明确判据后再做；**一次只改一个变量**；同 boot 可回读/验证，验证后拔电池；改前记录原值；回滚=写回原值/拔电池；不与其他变量叠加（不同时动 NOP/几何/T0/A0/行）。

**先读 live 再决定投不投（u170 README 硬门禁；静态/真机 F 区先验：`W06=0x0000`、`W34=0x0050(80)`）**：
```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python
# 服务模式快读（0x48；前 2 B LE 即 u16；也可看 v95conv IN1 的 w06/w34/in_w06nz/in_w06eq）
$PY work/ctl/lumixctl.py snap --addr 0x4_0F875C06 --len 4   # W06：先验 0000
$PY work/ctl/lumixctl.py snap --addr 0x4_0F875C34 --len 4   # W34：先验 5000 (=80)
```
> 两地址都是 **eep RAM 副本**（VA `0x1_0F870000+off` / PA `0x4_0F870000+off`；非 app 镜像、非 NAND/EEPROM）；写它不改变 app 镜像 sha。

**触发条件与包（按 u170 README；命令逐条核对）**：
| 条件（来自 P1 读数 / live） | 包 / PA / 命令 | 判据 / 回滚 |
|---|---|---|
| **live W06 ≠ 0 且 ≈47728（0xBA70）/ `W06==B0` 高**（u165 预测） | **`work/w06_skip/`**（4 B **代码**；PA **`0x4_1CDBFBC4`**，file `0x389BC4`；old `60000034`=`cbz w0,0x389BD0` → new `03000014`=`b 0x389BD0`；跳过 `0x389BCC` 的 W06→S+B0 覆盖；`--flags 1`）<br>`$PY work/run_802/stage_pkg.py --pkg work/w06_skip/build_w06_skip.json --apply --flags 1`<br>期望 `DONE=0x5A5AA5A5 STATUS=0 APPLIED=1`；回读 PA `0x4_1CDBFBC4`=`03000014` | 投后：`in_w06nz` 仍 >0；**`in_w06eq` 应大降/归零**；若本拍 pathA 成功且 `out[0]!=0`，`S+B0` 应来自 `0x3843B0 out+4`（落 `[S+A8,S+AC]`，约 `[9822,42081]`），不应再是 47728；看 `in_b0eqd0`/`fast_n`/`out_s38`/`ctx+57C`/`S+28` 与行为。判读树：`in_w06eq` 归零 + `S+B0` 入焦程 + 改善 ⇒ W06 覆盖是目标越界/拉风箱主因之一；归零但 `S+B0` 仍越界/47728 ⇒ 转 PD 来源（`0x3843B0/out+4`、`0x384A20`、`0x38A290`）与限位/下游；`in_w06eq` 不降 ⇒ 补丁未生效/别处又写。<br>**若 live W06==0（先验）⇒ 本包 no-op，不投**；记录"47728 只能来自 W06"推断不成立，改查运行期 W06 写者/其它 S+B0 来源。<br>回滚：`$PY work/run_802/stage_pkg.py --pkg work/w06_skip/build_w06_skip.json --apply --revert --flags 1` 或拔电池冷启动。 |
| **live W34 > 100**（如 `0x0241`=577、`W34_GT_100` 主导） | **`work/w34_100/`**（2 B **数据**；PA **`0x4_0F875C34`** = eep RAM `+0x5C34`；default old `5000`=80 → new `6400`=100；**old 必须与 live 一致**）<br>先 `$PY work/w34_100/build_w34_100.py --old <live>` → `$PY work/w34_100/verify_w34_100.py` → `$PY work/run_802/stage_pkg.py --pkg work/w34_100/build_w34_100.json --apply --flags 0`<br>期望 `APPLIED=1`；回读 PA `0x4_0F875C34`=`6400` | 投后：IN1 `w34`/`w34_100` 桶应=100（≈in_n）；in-range 目标 `S+38≈S+B0`；`S+3C` 约为原 1/(live/100)（577→1/5.77）；`ctx+C≈60·abs(S+3C)`（未钳时）；`B0>D0/B0<D0` 翻号与过冲/拉风箱减弱；仍拉风箱 ⇒ 目标/限位/downstream 主因。<br>若回读=100 但 IN1 `w34` 仍 old 或又掉回 ⇒ eep RAM 被其它组件重载（候选 postboot1/3/5）；短窗口内测，或改读点代码补丁；记录"写后值/使用时值/掉回值"。<br>回滚：`$PY work/run_802/stage_pkg.py --pkg work/w34_100/build_w34_100.json --apply --revert --flags 0` 或拔电池冷启动（eep RAM 从 F 区重载=80）。 |
| **live W34 = 80（先验）或 =100** | **不作为过冲修复投**（u170 明确：live=80 时 K=80 单调保守；改 100 只让步长/速率约 +25%，`B0=47728>AC=42081` 仍被钳，不是 5.77×→1×；live=100 已无需改）。默认转目标/限位/downstream。 | 仅当 lead 明确要做"K=100 探索 A/B"才用默认包（`--flags 0`）：预期 `S+38` 从 `0.8res`→`res`、`S+3C` +25%；若行为更差/更抖立即回滚。 |
| **P2 掉点门明确**（C1/C2/C3b） | 对应单变量输入（由 u168 README 指定；优先行为变量，不盲改地址） | 以 u168 交付/README 为准；无包时不做地址级 poke；一次一变量；回滚写回/拔电池 |
| **P3 取景判读明确**（配置/源/下游） | B3（生产者/源窗口；需 live LDIV/MMIO 安全站/EL3，另立项）或显示链；**B0 row109→42 高风险、非首选** | B0：PA `0x4_1EAD64B0` `2E 00 00 00→2A 00 00 00`（4 B 数据；无现成包，须按 build json 格式构建并经 lead 批准）；B3：无现成包。B0 仅当 `snapshot_follows_row109=false` 或明确接受失 1080/h1v3 PD；判据 u164 §5.3；回滚写回 `2E`/拔电池；仍左半→回滚转 B3 |

**u170 交付的额外边界（务必读）**：
- `w06_skip`：改写 `0x389BC4` 后 `0x389BC8/0x389BCC` 不可达；**W06==0 时与 stock 完全等价（no-op）**；W06≠0 时跳过覆盖，但 `S+B0` 是否回到 `out+4` 只在"本拍 pathA 执行且 `out[0]!=0`"时成立（route B/`out[0]==0` 可能保留更早/陈旧值）；W06 可能是正确的外部目标 → 只作单变量 A/B，不作默认修复；异常（屏幕/掉线/镜头异响）立即拔电池。
- `w34_100`：写 eep RAM 副本，不写 NAND/EEPROM；`--flags 0`（数据目标；用 1 也无害）；若 live>100 必须 `--old <live>` 重建，否则 `stage_pkg` 门禁 MIXED 拒绝不写；写后尽快测并双读（回读 + IN1 `w34`）；可能被 app 外组件重载（见上）。
- 两包互斥单变量，**一次只投一个**；与 v95conv 探针不冲突（数据/代码 vs 探针站点），但探针需按 `conv_probe_plan.md` 冷启动/门禁。
- 汇总决策树见 `work/round11/w06_w34_patches.md` §3（先读 live W06/W34 → 投/不投；两包都投时分两轮、各自冷启动、先 W06-skip 后 W34=100）；以 u170 交付为准。
- **不做**：`D1`（不更干净；须与 8E=0 成对，后续单变量 A/B，不在本轮）、`T0[42]` 改动、`T0[46]` 改动、改 SDM23 body、A1、sdm8c/7c、CARRIER/FRAME（见 §6）。
- **数据补丁机制**：`work/t0_46_7/build_t0_46_7.json` 是模板（`descs[{name,pa,len,old_hex,new_hex}]`、`windows`、`batches`）；`stage_pkg.py --pkg ... --apply --batch A` 安装；`--revert` 可写回已装批。
- **B0 警示（u164）**：row109 是活动录制/文件行（4 个消费点；321 五对象全 46、快照随行），**不是"只改预览行"**；若 snapshot 随行，row109→42 会连带把 D/文件/PD 拖到 eSM42/SDM18，大概率失 1080/h1v3 PD。**先读后决定；非首选**。

### P5（就绪；30p 正对照）— 361 A/B→T0→A0，不装 SDM18/NOP/A1
**目的**：回答 Q4（30p 的 eSM→T0→SDM 归属；同项 W34/W06/B0−D0/fast-path/提交/掉点门；行为对照）。
**注意**：
- **30p 臂 = 361 A/B → T0 → A0，不装 SDM18/NOP-1/NOP-2/A1**；每臂独立拔电池冷启动。
- **只有 `v95exit` 的 X1 直采 eSM/T0**（`X1_esm`/`X1_t0sdm`：`34→1(SDM1)` 或 `46→10(SDM10)`）；**`v95conv`/`v95drop`/`v95geom` 均不采 eSM/T0**（v95drop 采 D5/CALL/out80/S12/S17/S16；v95geom 采 PUB/FD/GW）。
- 若走 v95conv 组 C/D（30p 录制/预览）：输出 `conv_read_30p_rec.json`、`conv_read_30p_prev.json`；判 `30P_CONTROL_OK` 及同项数值。
- 若走 v95drop 30p 臂（README §七）：361 A/B→T0→A0（不装 SDM18/NOP）→ 批 A→批 B → 29.97p 预览 10 s + 录 10 s → `read_v95drop.py --apply --mode 30p --out .../drop_read_30p.json`；注意 30p 不装 NOP-2 ⇒ `s16_n` 可 >0；判 `30P_CONTROL_OK`。
- 若走 v95geom 30p 组（plan §3.3）：361 A/B→T0→A0 → 单批 A → 29.97p 预览 10 s + 录 10 s → `read_v95geom.py --apply --mode 30p --out .../geom_read_30p.json`；判 `30P_CONTROL`（预期 h/v=1/1、H=4040、FD 6064/6084，按实际）。
- 若需 `exit_read_30p.json`（补历史缺口）：用 **v95exit 30p 臂**（批 A→批 B→29.97p 预览+录 10 s→读 `--mode 30p --out .../exit_read_30p.json`）；`X1_esm/X1_t0sdm` 一枪定归属；同时得 G1/G2/G3、提交率、cov、X8/X9。
- 期望：30p 行为正常；`X1_esm=34, T0=1`（若走原生 SDM1）或 `46, T0=10`（若 row110/MP4 行命中）；`30P_CONTROL_OK`（exit：`X1>0 & X6>0 & commit_frac≥0.5`）。若 `30P_CONTROL_UNEXPECTED` → 先查安装/姿势/冷启动/是否触发。
- 同姿势要求：AF-C 不半按、目标动、F1.8、10 s；v95exit/v95drop/v95geom 为 30p 预览+录；v95conv 为纯录/纯预览两臂。
- 记录：模式/姿势/配置/时长；对比 60p 的 W34/W06/B0−D0/fast-path/提交率/G1-G2-G3/eSM/T0。
**可选**：APS-C 1080p60 正对照（同 30p 臂配置，相机设 APS-C 1080p59.94p；`read_v95exit.py --mode 60p`，exit plan §3.2）——仅对照，不作交付。

### （可选）evf2 — 仅在 P3 显示配置归属不明时
- 6 站：C `0x84C554`、D `0x84E260`、A `0x4EBEAC`、B `0x4EC1F8`（批 A，5 desc）；DISP `0x89F554`、MON `0x89E358`（批 B，2 desc）；cave 864/872 B；**已删 CARRIER/FRAME**；121 PASS；未上机。
- 用途：回答 C/D/A/B 构造器各看哪个 eSM、DISP 42/46 序列、MON 一致性（`0x89E31C` 比较）。**原设计为"A1 情形"**（`evf2_probe_plan.md` 步骤含 A1）。
- **本轮不装 A1 时的判读**：`A1_*` 类结论（如 `A1_LOST__DISP_46_ONLY`）会按预期出现，**不要据此判 A1 有效/失效**；可看 C/D/A/B 命中计数与各自 eSM、DISP 42/46、MON 一致；若 `C` 仍 46 且 D=46、A/B=42，仍能说明构造器归属。只有在明确把 A1 当诊断载体时（24 B，`work/a1_decouple/build_a1_decouple.json`）才装 A1——不属本轮最小集，建议先不做。
- 命令（按 `evf2_probe_plan.md` §2；如装 A1 在第 8 步加 A1）：
  ```bash
  cd work/s9port/probe/v95evf2
  $PY stage_v95evf2.py --plan-only
  $PY stage_v95evf2.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
  $PY stage_v95evf2.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
  $PY read_v95evf2.py --apply --mode 60p --out <workdir>/work/round11/evf2_read_60p.json
  ```
- 异常回退：批 B 异常 → 立即拔电池 → 重做 361..NOP → **只装批 A** → 录 60p → `read_v95evf2.py --mode 60p`（C/D/A/B 仍可用；DISP/MON 未命中属正常）。
- 30p 对照：另冷启动（361+T0+A0，不装 SDM18/NOP/A1）→ 批 A/B → 29.97p 10 s → `--mode 30p`。

---

## 3. 探针/包一页速查

### 3.1 `v95exit`（早退门 + 提交/下游出口；10 站两批；就绪）
- 包：`work/s9port/probe/v95exit/`；`probe_hash=a1327c61…`；cave 872 B（`0x2900..0x2C68`，868 code + 4 pad，余 0 B）；洞 `0x17800..0x17A00`（8×64 B，73 字段）；批 A 7 desc NEW=896 B，批 B 4 desc NEW=16 B；110 PASS。
- **站点**：批 A：X1 `0x3830B4`、X2 `0x3834B4`（G1 w19）、X3 `0x383974`（G2 cam+D54）、X4 `0x383A34`（G3）、X6 `0x383B44`（提交汇聚/写后 ctx+560）、X7 `0x389414`（0x384020 后源）；批 B：X8 `0x36436C`（0x364350 入口）、X9 `0x79E904`（0x79E900 入口）、X11 `0x388130`（gate+P+0x3188 覆盖图 19×41）、X12 `0x383B1C`（提交块入口）。
- **关键字段/派生**：`X1_n`=入口；`X6_n`=提交；`main_exit=X1_n−X6_n`；`commit_frac=X6_n/X1_n`；`X12≈X6`；`G1=X2_nzero`、`G2=X3_nd54`、`G3=X4_n`、`resid=main_exit−gate_sum`；`X1_esm`/`X1_t0sdm`；`X7_s78/sb0/sd0/sbc/state/fe45`；`X6_ctx560/nz560/ctx57c/ctxC`；`X8_n/camb80/nz560`；`X9_n/a18/a20/a24/a2e/16ae`；`cov_n/total/rows/nz_row_count`。
- **有效性**：`cave.installed=false`→`PROBE_BLIND`；洞全 0→`NO_HOOKS_HIT`；`X1_n=0` 且其它非 0→`ENTRY_NOT_REACHED`；`X12_X6_MISMATCH`（注意：批 B 安装窗口会造成 X12<X6，见下）；`MAIN_EXIT_GATE_G1/G2/G3`、`GATE_UNEXPLAINED`、`COMMIT_PATH_ACTIVE`、`COMMIT_HIGH/COMMIT_LOW`、`CMD_WRITTEN_BUT_364350_NOT_CALLED`、`CMD_NOT_REACHED_364350`、`30P_CONTROL_OK/UNEXPECTED`、`COV_FULL/PARTIAL/EMPTY`。
- **为什么安全**：只改 10 处各 1 条指令（B→cave）；cave 在 stock 零区；只写洞（`dc civac`+`dsb ish`）；只用 x9–x17；无 MMIO 读；不写 S/cam/ctx/栈/代码/NAND；回滚=拔电池。
- **历史读数（判读基准；注意配置/窗口不同不可直接相减）**：
  - `exit_read_60p.json`（00:10，带 A1；计划口径预览+录；姿势未落 JSON）：`X1=266, X6=266, X12=230, commit_frac=1.0, main=0；X7=3414, cov_n=2906, cov=779/779 FULL；G1=0,G2=0,G3=0；X8=9952/nz560=263；X9=231；X1_esm=42/T0=18；S+B0=9986,D0=9989,BC=53,S+3C=−161；ctx57C=9989,ctxC=9660；S1C=0,S24=2；state=0；s78=6` → `COMMIT_PATH_ACTIVE`。
  - `exit_read_60p_preview_noA1.json`（00:23，无 A1，**预览**）：`X1=432, X6=432, X12=380, commit_frac=1.0, main=0；X7=4454, cov_n=3792, COV FULL；G1/G2/G3=0；X8=7724/nz560=395；X9=381；S+B0=20101,D0=21755,BC=50,S+3C=−764；ctx57C=12208,ctxC=45840；S78=6` → 同结论。
  - ⇒ 两轮都 **100% 提交、0 主出口**，u152 录制轮 90.2% 主出口未复现；按 u162/u167，**真正掉点在 `0x388310` 之后**（gate→call：ex60 9.2%、noA1 11.4%，而 postgate 同 run 99.9%）。本轮补 **60p 纯录（无 A1）** 与 **30p**。
- **重要更正/口径**（必须按这个读）：
  1. **G1 不是 FE5 门**：正常路径 w19 恒非 0；G1 条件=`S+0x49==0 ∧ S+0x48=±1 ∧ 越焦程限位 ∧ S+0xDB==1`（u157/u159）。
  2. **G8（`S+78>1`）不是主出口**：`0x38377c` 路径回 `0x383438` 可继续提交（u162/u167）；`X2=266=X1` 与"全提交"自洽。
  3. **X7 在 `0x389414` 是上一拍**：`S+B0/S+D0/S+BC` 在随后才刷新；`S+78=6` 可能是 re-arm 哨兵，不等于 `out+0x80=6`（u157/u159/u167）。
  4. **X12<X6 是批 B 安装窗口**（v19 差 36=洞首字 0x24；v20 差 52=0x34），不是丢计数（u161）。
  5. **X8_n 是事件泵轮询率**（`0x376940` 循环内每轮调 `0x364350`；`ctx+0x560` 每事件清），**不是命令数**；`X8_nz560` 才是入口带命令次数。
  6. **X9 的 `0x79E900` 是 lensFocus 读回打包 handler，不是发命令**；真正下发候选 `0x79E9D0`→CSIO（未追完）。
  7. **eSM 只采 last**（60p 混合 42/0/46，last 未必代表占比）。
  8. **X1-X6 派生 main_exit 假设每入口必返回**；若某次异常不返回，对账 warning 提示。
  9. 计数为累计（批 A/B 安装触发 + 预览 + 录）；非原子 RMW；主判看比例/量级。
  10. **G4/G5/G8 未单挂**；残差大时看 X7_s78/S10，下一包补点。
- **命令**（60p；无 A1）：
  ```bash
  cd work/s9port/probe/v95exit
  $PY stage_v95exit.py --plan-only
  $PY stage_v95exit.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
  $PY stage_v95exit.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
  # 电源周期 → 普通模式 FULL 16:9 59.94p：预览 AF-C 10 s + 录 10 s → 停止
  # 电源周期 → 服务模式
  $PY read_v95exit.py --apply --mode 60p --out <workdir>/work/round11/exit_read_60p_rec_noA1.json
  ```
  30p 臂：361 A/B→T0→A0（不装 SDM18/NOP/A1）→ 批 A→批 B → 预览 10 s+录 10 s → `read_v95exit.py --apply --mode 30p --out .../exit_read_30p.json`。
  `--anchors` 可选（只读静态 PA 旁证，录后可能被 idle 改写）；`--selftest`（`--self-test`）离线可跑。

### 3.2 `v95conv`（PD 驱动量输入/输出 + fast-path；3 站单批；就绪）
- 包：`work/s9port/probe/v95conv/`；`probe_hash=23ceb81f…`；cave 720/872 B（余 152 B）；洞 `0x17800..0x17A00`（58 字段）；单批 4 desc（cave 720 B + 3×4 B），NEW=732 B/DESC=64 B；98 PASS。
- **站点**：IN1 `0x389BD8`（`0x389BDC bl 0x3830A0` 前一条；`0x3830A0` 唯一直接调用点；`IN1_n`=入口 n）；OUT1 `0x383B44`（提交汇聚，写后）；FAST `0x383968`（fast-path 块内，唯一入边 `0x383338 b.eq 0x383964`）。
- **字段（按行）**：
  - IN1（行 0/1）：`w34_le64/65_99/100/101_200/gt200` 五桶；`in_n`；`w06/w34/w24/w04`；`in_w06nz/in_w06eq/in_b0eqd0/in_b0gt/in_b0lt/in_s30z/in_s30calc`；`s_b0/s_d0/s_bc/s_a8/s_ac/s_30/s_3c`；`ctx_57c`；`s_78/s_1c/s_24`；`cam_d54/s_db`。
  - OUT1（行 2/3）：`out_n`；`out_s30/34/38/3c/40/4849/4c/50/54/58`；`out_ctx0`；`out_s28`；`out_ctx560`；`out_ctx57c/ctxC`；`out_sC8`；`out_s30z`；`out_ctx0pos`；`out_ctx6f0`。
  - FAST（行 4）：`fast_n`；`fast_s78/s1c/s24/s30/s4c/s78gt1/s49`。
- **判读树**（`verdict.conclusion/codes/reasons/warnings/hypotheses/next`；先 `[BAR]`）：
  - `W34>100` 主导 → `K_GT_100_OVERSHOOT_SUSPECT`（`W34_GT_100`/`W34_ANY_GT_100`）；≈577 → 5.77×；下一步按 live 重建投 `work/w34_100/`（2 B，`--old <live>`、`--flags 0`，见 P4）；**先验 W34=80 时勿当修复投**。
  - `W34=100` 主导 → `K_EQ_100_*`：`FASTPATH_DOM`（fast-path 解释主出口）、`LIMIT_CLAMP`/`S28_LIMIT_HIT`（限位）、`DIR_MIXED`/`TARGET_DRIFT`（目标漂移/旧 payload）、`CTX6F0_1`（`cam+A24` 走 getter）、`COMMIT_HIGH`（每拍提交但 D0 不跟/慢）。
  - `W34<100` → `K_LT_100_UNDERDRIVE`；混合 → `K_MIXED`。
  - `W06_SUPPLIES_B0`（`w06eq_frac≥50%`）/`W06_ZERO_DOM`；`TARGET_MISMATCH`；`CTX_C_SCALED`；`DIR_POS/NEG/MIXED/ZERO`；`30P_CONTROL_OK/UNEXPECTED`。
  - `h` 状态：`H_K`、`H_W06_B0`、`H_FASTPATH`、`H_LIMIT`、`H_CTX6F0`、`H_STALE_TARGET`。
- **对账**：`IN1_n`=入口；`OUT1_n`=提交；`main_exit=IN1−OUT1`；`FAST_n≤main_exit`；桶和=IN1；`W06==B0 ≤ W06≠0`；`B0==D0 ≤ S+30==0`；`FAST_n≈in_b0eqd0`（±5%/3）→异常出 warning。
- **注意/边界**：IN1 的 `S+30/S+3C/ctx+57C` 是上一拍；OUT1 是本拍；`W06==B0` 近恒等；无逐拍环；不采 eSM/T0/w27/w28/P+0x6A/P+0xAC；不挂 X7；计数非原子；30p 不预设提交比例；与 v95exit 共用 hook `0x383B44`、同 cave → 互斥、必拔电池。
- **命令**：见 §1.3 / P1；`read_v95conv.py --apply --mode 60p|30p --out ...`。

### 3.3 `v95drop`（掉点门探针；**就绪**；README + NOTES + plan）
- 包：`work/s9port/probe/v95drop/`（`README_v95drop.md`/`NOTES.md`/`SELFTEST_v95drop.txt` 133 PASS / `build_v95drop.json`/`stage_v95drop.py`/`read_v95drop.py`/`unicorn_test.py`/`stage_sim_test.py`/samples）。`probe_hash=1db0a032…`；cave code 860 + pad 4 = **864 B**（`0x2900..0x2C60`，余 8 B）；洞 `0x4_1A017800`（47 字段，行 0–5）。
- **11 站**：`Y1 0x389AF0`（route-A 掉落判定点；**不是** `0x389414`）、`D12 0x389DDC`、`D3 0x389C5C`、`D4T 0x389BA8`、`D4S 0x389E4C`、`D5 0x389E5C`、`CALL 0x389BD0`、`RB 0x389868`、`O80 0x3825D0`、`S16 0x389950`、`ARM 0x387C70`。**批 A = 8 desc / NEW 892 B**（cave+7 站；预期 `APPLIED=8`）；**批 B = 4 desc / NEW 16 B**（`rb/o80/s16/arm`；预期 `APPLIED=4`）。
- **关键字段/口径**：`Y1_n`（gate 入口）、`CALL_n`（0x383BDC 到达；`call_frac=CALL_n/Y1_n`，对照 u152 99.9%、u155 9.2%）、`RB_call`、`D5_nz=CALL_n−RB_call`；`D1=y1_d1`（S78=6）、`D2=d12_d2kill`（S78∈2..5∧`0x3841F0` ret=0）、`D3=d3_n`（`S+6D!=0`）、`D4=d4s_s6`（含 `D4T` elapsed）、`D5_est=D5_zero−D1−D2kill`；O80 直方图 main(0/1)/other(2..5)/6/>6 + `D56/58`；Y1 快照 `S0/6D/78/98/9C/A4/D4/20`+`cam+B7C/AA0/14F8`+`[ctx+0x818]`（守卫）+`state`+lens 输入；S12/S17 杀（Y1 时刻派生）；S16（60p 装 NOP-2 期望 0）；ARM re-arm。恒等式：`Y1_n=D3_n+D4S_s6+D5_zero+D5_nz`；`CALL_n=D5_nz+RB_call`；`out80_total=Y1_n−D3_n`；`Y1_d1≈out80_6`；`Y1_d2cand≈out80_2..5`。
- **判读 code**（README §六）：`PROBE_BLIND`/`NO_HOOKS_HIT`/`ROUTE_B_ONLY`/`ENTRY_NOT_REACHED`；`C2_W21_KILLED_{S12,S17,}`（main 主导+D5_est 大）；`C3B_OUT80_OTHER_STATE_BAD`（other 主导+D2kill 大/state∉1..6）；`C1_OUT80_SIX_D56_ZERO`（6 主导+D56=0+D1>0）；`D3_GATE_RET1_DOM`；`D4_S98_STICKY_DOM`/`STICKY_S98`；`MAIN_OUT80_NO_DROP`/`MAIN_OUT80_CALLS_LOW_UNEXPLAINED`/`MIXED_DROP_GATES`；模式 code `60P_RECORD_OK/DROP/PARTIAL`、`60P_PREVIEW_RECORD_DROP/OK/MID`、`30P_CONTROL_OK/UNEXPECTED`；`--compare`：`PREVIEW_RECORD_RESIDUAL`/`BOTH_ARMS_DROP`/`BOTH_ARMS_PASS`/`ARMS_INCONCLUSIVE`。
- **离线样例（假数据）**：`60p_rec` Y1=960→CALL=959（99.9%，main）→`MAIN_OUT80_NO_DROP`；`60p_prev_rec` C2S17 Y1=2906→CALL=266（9.2%）→`C2_W21_KILLED_S17`；`C3B` Y1=3000/other=2700/D2kill=2700/state=0→`C3B_OUT80_OTHER_STATE_BAD`；`--compare` 前两者→`PREVIEW_RECORD_RESIDUAL`。
- **命令/输出（README §七）**：`stage_v95drop.py --plan-only`；`--apply --batch a|b --wait-done 60 --allow-baseline-mismatch`；两臂 `read_v95drop.py --apply --mode 60p_rec|60p_prev_rec --out drop_read_60p_rec.json|drop_read_60p_prevrec.json`；`--compare ... --out drop_compare_60p.json`；30p 可选 `--mode 30p --out drop_read_30p.json`（361+T0+A0，不装 SDM18/NOP/A1）；`--anchors` 可选。详见 §2-P2。
- **注意**：`O80 0x3825D0` 与 v95postgate 同址（旧包 live 被拒）；不调用任何函数（`0x3841F0` 返回在调用点采、`0x7B13A0` 只读固定输入三字节）；唯一间接读 `[ctx+0x818]` 有 `cbz+ubfx#28#8∈{0x11,0x41}` 守卫；无 MMIO/无 NAND；S12/S17 时序边界（Y1 派生）见 NOTES §2-3；`--allow-stale` 仅安装验证。

### 3.4 `v95geom`（取景几何探针；**就绪**；README + NOTES + plan）
- 包：`work/s9port/probe/v95geom/`（`README_v95geom.md`/`NOTES.md`/`SELFTEST_v95geom.txt` 112 PASS / `build_v95geom.json`/`stage_v95geom.py`/`read_v95geom.py`/`unicorn_test.py`/`stage_sim_test.py`/samples）+ `work/round11/geom_probe_plan.md`。
- build 事实：`probe_hash=5969ecce…`；cave code 844 + pad 4 = **848 B**（`0x2900..`，limit 872，余 24 B）；**单批 A = 4 desc / NEW 860 B / DESC 64 B**（cave + 3 站）；**3 站**：`PUB 0x8AEB6C`（file；hook `654fdd17`；`0x8AE9D0` 发布几何写后；published `+0..+0x24`、flag `0x17053EFC`、drive eSM、caller LR）、`FD 0x102C76C`（hook `a858bf17`；`0x102C6E0` 读 `desc+0x20`；4 路 `desc+0x20/+0x24` 源 W/H、desc 指针、per-channel 计数/首末）、`GW 0x8AE5F0`（hook `3d51dd17`；`0x8AE420` 收尾；flag/drive eSM/off/W/H/h/v/caller LR + h/v 直方图 1/3 vs 2/2）；洞 `0x4_1A017800`（63 字段）。
- **u169 NOTES §1.3 关键核实**：`0x1_0FABD318` 4×u64 是**通道打包参数**（如 `0x1e0000002d0`），不是大 desc 指针；`0x102C6E0` 实际消费的 desc 是 `0x102D120` 栈上帧描述符（`0x102C4D0` 从 per-channel state 裁出），`+0x20/+0x24` 才是源 W/H ⇒ **H3/H3′ 直接看 v95geom FD**；read_pre_evf 的 `frame_desc_source` 可能恒 `unknown`（属预期，不是 idle 证据）。
- **判读（README §5）**：`SDM10_CONFIG_SRC3042`（PUB 1/3 6064/3408 + FD 3042/1718 + GW 1/3）→ config 跟 SDM10、源 3042 ⇒ H-merge；下一步 B0 或生产者 LDIV/h-mix；先看 `GW_HV_MIXED`/`GW_CALLER_GWRITE`。`SDM18_CONFIG_SRC3042`（2/2 6064/3416 + FD 3042/1718 + GW 2/2）→ config 跟 SDM18、源仍 3042 ⇒ 源/显示源窗侧；**B0 不再首选**；查 LDIV/h-mix、VOU 源窗、缓冲右半。`SDM10_CONFIG_SRC6064`（FD 6064/3408）→ config h1v3/源全宽；仍左半 ⇒ 显示窗/裁剪；满幅 ⇒ 左半消失。`SDM18_CONFIG_SRC6064`（FD 6064）→ config+源均全宽；仍左半 ⇒ 显示窗/VOU/CE 或写侧；看 GW W/H/h/v 与 caller。`CONFIG_*_FD_NONE` → PUB config 已定、FD 未命中（0x102C6E0 未走）；以 PUB+GW 判 config/画布，H3/H3′ 待下包/锚点。`30P_CONTROL`（1/1 4040 + FD 6064，按实际）；错误态 `PROBE_BLIND`/`NO_HOOKS_HIT`/`ENTRY_NOT_REACHED`（PUB=0 而 FD/GW 非 0）。
- **命令（README §5/§6；输出名已核对）**：
  ```bash
  cd work/s9port/probe/v95geom
  $PY stage_v95geom.py --plan-only
  $PY stage_v95geom.py --apply --wait-done 60 --allow-baseline-mismatch
  # 期望 DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；cave=pkg；3 站点=pkg
  $PY read_v95geom.py --apply --mode 60p --out <workdir>/work/round11/geom_read_60p.json
  # 30p 对照另冷启动（361+T0+A0，不装 SDM18/NOP/A1）：--mode 30p --out .../geom_read_30p.json
  ```
  `--anchors` 可选（只读静态 PA `0x4_17053F10` 等支旁证；idle 可能 0/旧值，不能替代 live 洞）；`--allow-stale` 仅安装验证；`--offline-final`/`stage_sim_test.py` 离线复跑。60p 臂配置 canonical A（无 A1）；30p 臂 `361+T0+A0`。**组 A(60p) / 组 B(30p) 各 = 预览 10 s + 录 10 s（同一轮累计）**；两组各自冷启动；录后回读：cave `0x4_1CA38900` 起 848 B=`cave_v95geom_merged.bin`；hook 字：PUB PA `0x4_1D2E4B6C`=`654fdd17`、GW PA `0x4_1D2E45F0`=`3d51dd17`、FD PA `0x4_1DA6276C`=`a858bf17`；洞 `0x4_1A017800` 起 512 B。

### 3.5 `read_pre_evf.py`（0 变量只读；就绪；u164）
- **读什么**（只读 DRAM，不碰 MMIO；不写；不依赖 probe/G1）：发布几何 `0x4_17053EF8..0x3F4F`；行表 row108..111 `0x4_1EAD6490`、row66/67、list1 头；T0/T1/T2–T6；驱动物 snapshot/movieCtx/E78/E48/EA8/传感器 sDriveInfo/eSensorMode/VdOutInfo；frame_desc 表 `0x4_0FABD318` → 守卫解引用 `ptr+0x20/+0x24`（**u169：该表是通道打包参数，不是 desc 指针 ⇒ 多会 skip；H3/H3′ 以 v95geom FD 为准**）；SDM10/18；显示表；LDIV 的 DRAM 字段（`0x4_0F82xxxx`/`0x4_15D60Axx`/`0x4_160992Bx`，仅旁证）。
- **安全**：只调用 `read48`/`read_bytes`；PA 窗口 `0x4_00000000..0x4_7FFFFFFF`；frame_desc 指针须 high32∈{1,4}、low32∈[0x08000000,0x20000000) 且不在 `[0x16000000,0x17000000)`；不满足/读失败一律 SKIP；不读 `0x1600xxxx/0x1648xxxx`。
- **用法**：见 §2-P0/P3；`--self-test` 离线 FakeCam 五组断言；`--fake baseline|b0|decoupled` 可离线演示；`--cap48 4000`；`--log`/`--no-log`；`--no-human`。
- **关键输出**：`verdict`：`row109_esm`、`row110_esm`、`T0_42/46/52`、`T1_42/46/52`、`drive_esm{snapshot,movieCtx,E78,E48,EA8,sensor_drive}`、`esm_state_current_next_request`、`all_drive_same`、`snapshot_follows_row109`、`movieCtx_follows_row109`、`publish{class,h,v,W,H,offx,offy}`、`expected_from_row`、`config_matches_row`、`frame_desc_source`、`sdm10_7c/8c/8e`、`sdm18_8e`、`warnings`；另有 `scalars`、`summary`、`errors/skipped/n48/cap_hit`。
- **判读**：
  - `config_matches_row`：publish(h/v,H) 是否等于活动行 eSM 经 T0 的预期；`1/3 & H=3408` ↔ SDM10；`2/2 & H=3416` ↔ SDM18；`1/3 & H=4026` ↔ SDM23。
  - `snapshot_follows_row109`：`snapshot+0x94 == row109.eSM`；true=快照随行（B0 会拖 D）；false + snapshot=46/row=42=解耦（少见）。
  - `frame_desc_source`：`HALF_3042/3032`=H3′；`FULL_6064`=H3；`unknown`=指针守卫跳过（**u169 起：该表多为通道打包参数，unknown 属预期；改用 v95geom FD 判 H3/H3′**）。
  - 01:13 真机读数与 caveat 见 §2-P0（**idle publish=3/3 H=4026、drive=0、frame_desc 无效**；`T0/T1` 块超时但 scalars 有值；标量跨字段误读；脚本头注释 stale）。
- **注意**：本脚本只读静态 DRAM；LDIV/CE/显示 MMIO 的录制期 live 值不可得（需专门安全站/EL3）；服务模式 idle 值不能当录制态。

### 3.6 `v95evf2`（可选；A1 情形 C/D/A/B+DISP/MON；就绪）
- 包：`work/s9port/probe/v95evf2/`；6 站（批 A：C `0x84C554`、D `0x84E260`、A `0x4EBEAC`、B `0x4EC1F8` + cave；批 B：DISP `0x89F554`、MON `0x89E358`）；cave 864/872 B；A=5 desc NEW 880 B、B=2 desc NEW 8 B；121 PASS；**删除 CARRIER/FRAME**（无 MMIO/外部数据页 adrp；指针 cbz+高32==1 门）。
- **判读**：`A1_EFFECTIVE__DISP_42_46_ALT/PHASES`、`A1_MOVIECTX_ESM46__…`、`A1_LOST__DISP_46_ONLY`、`A1_MIXED_PTRS__…`、`A1_NOT_OBSERVED__…`、`DISP_42_46_*`、`CTX_PTRS_*`、`MONI_CONSISTENT/MISMATCH/NOT_OBSERVED`、`30P_CONTROL_OK/UNEXPECTED`。**本轮不装 A1 时 `A1_*` 结论降级**（见 §2 可选 evf2）。
- 风险：批 B 若异常（黑屏/掉线/震动/USB 2380）→ 立即拔电池 → 重做 361..NOP → 只装批 A 取 A1 主结论；仍异常则停线复盘（批 A 与 v95evf 批 A 同址却不崩，说明不是 CARRIER/FRAME 则矛盾）。
- 命令见 §2 可选 evf2；`evf2_probe_plan.md` §2。

### 3.7 单变量包速查（规范 A 最小集 + P4 条件 + 诊断/不要用）
**规范 A 最小集（六项；命令见 §1.3；每项一次 ARM→快门/短录）**：
| 包 | 路径 | 写入 | 目的 | APPLIED | 回读关键 |
|---|---|---|---|---|---|
| 361 批 A/B | `work/a12w_sdm10/build_361.json` | SDM10 body 192 B + map/tg/vdout + `T0[46]=10` | h1v3 数据 + 1080 文件几何 + T0 门 | 4 / 1 | `T0[46]=10`；`map10=03`；`vdout10`；`T0[42]=18` |
| T0 门 | `work/a12w_sdm10/build_t0.json` | SDM10 area 4×u16 | 过 pblm_pas 门 | 4 | SDM10 `4/1/4/1` |
| A0 | `work/a0_area/build_a0_area.json` | SDM10 area 3×u16 | 过 PAS 容量门（w26≤4MiB） | 3 | `6064/334/334` |
| SDM18+0x8E | `work/sdm18_8e/build_sdm18_8e.json` | `0x4_1EAF99EE` 00→01 | 60p eSM42 的 6F0=2/state18 状态机开关（诊断量） | 1 | `8E=01` |
| NOP-1 | `work/nop_37dce8/build_nop_37dce8.json` | `0x4_1CDB3CE8` 60090054→1f2003d5 | 去环 AC-only dedup 早退 | 1 | `=1f2003d5` |
| NOP-2 | `work/nop_dup_38969c/build_nop_dup_38969c.json` | `0x4_1CDBF69C` a0150054→1f2003d5 | 去 f40 重复帧清 w20 | 1 | `=1f2003d5` |

**P4 条件单变量（u170 已交付；先读 live W06/W34，先验 `W06=0x0000`、`W34=0x0050=80`）**：
| 包 | 路径 | 写入 / 命令 | 条件 / 回滚 |
|---|---|---|---|
| `w06_skip` | `work/w06_skip/`（README + build + verify 40 PASS） | 4 B 代码；PA `0x4_1CDBFBC4`（file `0x389BC4`）`60000034`→`03000014`（`cbz`→`b 0x389BD0`，跳过 W06→S+B0 覆盖）；`$PY work/run_802/stage_pkg.py --pkg work/w06_skip/build_w06_skip.json --apply --flags 1`；回读=`03000014`；回滚 `--apply --revert --flags 1`/拔电池 | **仅当 live W06≠0（尤其 ≈47728/`W06==B0` 高）才投**；若 live W06=0（先验）本包 no-op，不投；投后看 `in_w06eq`↓、`S+B0∈[A8,AC]`、`fast_n`、行为 |
| `w34_100` | `work/w34_100/`（README + build + verify 40 PASS） | 2 B 数据；PA `0x4_0F875C34`（eep RAM `+0x5C34`）；default `old_hex=5000`（u16 `0x0050`=80）→ `new_hex=6400`（u16 `0x0064`=100）；若 live≠80 先 `build_w34_100.py --old <live>`；`$PY work/run_802/stage_pkg.py --pkg work/w34_100/build_w34_100.json --apply --flags 0`；回读=`6400`；回滚 `--apply --revert --flags 0`/拔电池 | **仅当 live W34>100 才按 live 重建投包**；若 live=80（先验）不作过冲修复（只 +25% 步长，不是 5.77×→1×）；live=100 不投；投后看 `w34=100`、`S+38≈B0`、`S+3C` 缩小、方向/过冲、行为 |
| 掉点门/几何条件 | P2 v95drop / P3 v95geom 已就绪；对应单变量输入以 u168/u169 README/plan 为准 | 不预填；优先行为变量，不盲改地址 |
> 两包互斥单变量，一次只投一个；详见 §2-P4、两包 README 与 `work/round11/w06_w34_patches.md` §3（先读 live → 投/不投；两条都满足时分两轮，建议先 W06-skip 后 W34=100）。

**历史诊断/高风险（本轮不主动用；仅在明确条件/lead 批准下）**：
- `work/t0_46_7/build_t0_46_7.json`（4 B：`0x4_1EAD48C8` 0A→07）：历史诊断"取景满幅+录屏正常、失 h1v3/PD/1080"，**不是修复**。
- `row109→42`（B0，4 B：`0x4_1EAD64B0` 2E→2A）：高风险、非首选（u164）；仅当 `snapshot_follows_row109=false` 或接受失 1080/PD；判据 u164 §5.3；无现成包。
- `work/a1_decouple/build_a1_decouple.json`（24 B）：**已证伪/回滚，不要用**。
- `work/sdm8c/build_sdm8c.json`（+0x8C 0→1）、`work/sdm10_7c/build_sdm10_7c.json`（+0x7C 0→1）：**已试无效/回滚，不要用**。

### 3.8 探针/包互斥表（同 cave `0x2900`：PA `0x4_1CA38900`，洞 `0x4_1A017800`）
| 探针/包 | cave/站点 | 批次 | 互斥对象 | 换包要求 | 备注 |
|---|---|---|---|---|---|
| `v95exit` | cave `0x2900..0x2C68`（872 B）；hooks `0x3830B4/3834B4/383974/383A34/383B44/389414`（A）+ `0x36436C/79E904/388130/383B1C`（B） | A(7)+B(4) | 所有同 cave 0x2900 家族；与 v95conv 共用 `0x383B44` | 拔电池冷启动；A→B 同 boot | 就绪；cave 满 0 余量；批 A 后洞预读须全 0 |
| `v95conv` | cave `0x2900`（720 B）；hooks `0x389BD8/383B44/383968` | 单批 A(4) | 所有同 cave 家族；与 v95exit 共用 `0x383B44` | 拔电池冷启动 | 就绪；余 152 B |
| `v95drop` | 已交付 README/包/plan（cave 864 B、11 hooks、probe_hash 1db0a032…、133 PASS） | A(8 desc/NEW 892 B)+B(4 desc/NEW 16 B)（README/plan：APPLIED=8/4） | 所有同 cave 家族；O80 0x3825D0 与 v95postgate 同址 | 拔电池冷启动；A→B 同 boot | 就绪（README §七 / plan §3） |
| `v95geom` | 已交付 README/包/plan（cave 848 B、3 hooks、probe_hash 5969ecce…、112 PASS） | 单批 A(4 desc/NEW 860 B)（README/plan：APPLIED=4） | 所有同 cave 家族 | 拔电池冷启动 | 就绪（README §5/§6；plan §3） |
| `v95evf2` | cave `0x2900`（864 B）；hooks `0x84C554/84E260/4EBEAC/4EC1F8`（A）+ `0x89F554/89E358`（B） | A(5)+B(2) | 所有同 cave 家族；v93b hooks live 也拒绝 | 拔电池冷启动；A→B 同 boot | 可选；无 CARRIER/FRAME |
| `v95postgate`/`v95prov`/`v95mini*`/`v94*`/`v95evf` | 同 cave 0x2900 家族（历史） | — | 与本轮任一探针互斥 | 拔电池冷启动 | 本轮不用；`v95evf` 事故包禁用 |
| `read_pre_evf.py` | 无 cave（只读 DRAM） | — | 与任何探针兼容 | — | 不需 G1；不写 |
| `v93b1`/`v93b2` | hooks（f_entry/call80b） | — | 与部分探针保守冲突 | 拔电池冷启动可清；`--allow-v93b-broken` 仅残留用 | 本轮不用 |

**规则**：① 任一时刻只有一个 cave-0x2900 探针 live；② 同 boot 只装一个探针（除 v95exit A→B、evf2 A→B、v95drop 若为 A/B 的两批）；③ 换探针必拔电池冷启动；④ stage 脚本会自动拒绝旧 cave live/半装/脏洞；**不要用 `--allow-stale` 绕过正常录制**；⑤ `cave` 首字 `f0aefef0` 是家族标识，**不足以区分包**，用 cave 长度/sha256/站点 hook 字/read 的 `cave.installed` 区分（v95exit 872 B sha `21fb5ad7…`；v95conv 720 B sha `440a1caa…`）。

---

## 4. 合并决策树（先过有效性门，再分支）

### 4.0 读数有效性门（任何判读之前）
1. 探针是否有效：`cave.installed=false` → `PROBE_BLIND`（旧探针/未装/半装）→ 拔电池冷启动重装；洞全 0 → `NO_HOOKS_HIT`（未触发/未录/未装）；`IN1_n/X1_n=0` 且其它非 0 → `ENTRY_NOT_REACHED`（上游未过/触发姿势/配置）。
2. 30p 臂：`30P_CONTROL_UNEXPECTED` → 先查配置（不能装 SDM18/NOP/A1）、姿势、冷启动、是否触发。
3. 口径门：X12<X6 = 批 B 安装窗口；X7 是上一拍（B0/D0/BC/S78）；`S+78=6` 可能是 re-arm 哨兵；X8 是轮询；X9 是读回打包；eSM 只采 last；计数非原子。
4. `read_pre_evf`：先区分 idle（publish 3/3 H=4026、drive=0）与 warm-boot；T0/T1 块超时看 scalars；frame_desc skip 不等于 idle（u169：表为通道参数，H3/H3′ 看 v95geom FD）。
5. 行为/配置/姿势/窗口不同的读数（u152 vs u155 vs ex60）**不可直接相减**；只看同 run 比例、同配置对照、2×2。

### 4.1 AF 掉点门（Q1）
**输入**：`v95drop`（到位后）out+0x80/分支；`v95exit`（X1/X6/X12/G1/G2/G3/X7_s78/X8/X9）；`v95conv`（IN1/OUT1/FAST）。
```
A. 先看 60p 纯录 vs 60p 预览+录 是否复现"99.9% vs 9%"：
   - v95exit: gate→call = X1 / cov_n（或 X1/X7）；commit_frac = X6/X1
   - v95conv: IN1/入口；main_exit=IN1−OUT1；FAST_n/main_exit
   - v95drop: out+0x80 直方图 + 分支计数 + gate 入口→调用
B. 若某臂 gate→call 高（≥85%）、某臂低（~9–11%）：
   - 低的那臂看 out+0x80：
     * main(0/1) 为主 且 S+78 0/1 为主 → 看掉点分支：DD4/DD8/DE4/C5C/BA8 少、E64 落空多 → C2/D5（w21 前置门）
         → 看 S12（cam+0xB7C==0？0x7B13A0？）或 S17（[ctx+0x818]&2？）或 S13；S16 可解释 route-B
     * 2..5 为主 → 看 state=u32[1_15C88FE8] 与 DE4（0x3841F0==0）：state∈{0,7,8} → C3b；查 0x3841F0 状态机
     * 6 为主 → 看 D+0x56==0？→ C1；查 0x385CE0/0x38A4E0 区域构建器 + S+0=1/S16 重复帧
     * C5C/BA8/E4C 大 → 与 sticky S98=6 矛盾 → 查 re-arm（0x387C70/0x38A200）与 elapsed 超时
C. 若两臂 gate→call 都低（或都高）：
   - 都低 → 差异不在"预览/录制"而在探针/时窗/姿势/配置（查 u152 探针/窗口/姿势）；或掉点门是常驻（C2/C3b）
   - 都高 → 掉点不在 0x388310 之后；转 Q2（W34/W06/fast-path/限位/执行链）
D. v95exit 分支（若用它做 Q1）：
   - X6/X1 ≤30%（COMMIT_LOW）且 main 大 → G1/G2/G3/残差（G8 不是主出口；G1=方向限位+DB；G2=cam+D54；G3=S58/S54/S3C 异号）
   - G1/G2/G3 和 << main → GATE_UNEXPLAINED，看 X7_s78/S10（G4/G5/G8 未单挂）
   - X6/X1 ≥80%（COMMIT_HIGH）→ 非早退；看 ctx560/nz560、X8/X9、W34/fast-path
   - X6_nz560<X6_n 多 → 提交里 `0x383BB8 cbz w1` 不写命令；看 X8_nz560/X9
   - X8=0 且 X6_nz560>0 → CMD_WRITTEN_BUT_364350_NOT_CALLED；X8>0 且 nz560=0 → CMD_NOT_REACHED_364350
   - X9>0 只证读回打包被调，不是命令已发镜头（真正下发 0x79E9D0→CSIO 未追完）
E. 若掉点门明确 → P4c 单变量（优先行为变量；包/地址以 u168 为准；不盲 poke）
```
**注意**：历史两轮 exit 都 100% 提交、main=0（u152 90.2% 未复现）；真正掉点在 `0x388310` 之后（gate→call 9.2%/11.4% vs postgate 99.9%）；u152 的 90% 主出口新首选候选 fast-path（Q2 验证）。

### 4.2 AF 目标/过冲/限位/执行链（Q2；主用 v95conv）
```
1. W34 直方图（第一判据）：
   - >100 主导（尤其 ≈577）→ H-K：x28≈(W34/100)(B0−D0)；>200 会发散/全焦程 bang-bang
       → 先看 live W34（先验 80）：若 live>100 → P4a：`work/w34_100/`（按 live `--old` 重建）；A/B 看 S+38→B0、S+3C 缩小、翻转/过冲减弱；若 live=80 → 不作过冲修复（只 +25% 步长），转目标/限位/downstream
   - =100 主导 → 排除 K 放大；转 2–6
   - <100 主导 → 欠驱动；转目标/限位/执行链
   - 混合 → 按 cam+D54/S+1C/录制态拆（下一包分桶）
2. fast-path / 主出口 / 提交：
   - fast_n/main_exit ≥50%（FASTPATH_DOM）→ 主出口=fast-path（B0==D0 近合焦/限位）；看 FAST S+78>1（落回/重臂）与 S+28
   - fast_n≈0 且 main_exit 大 → 残差需门计数（v95exit/P2）
   - main_exit=0 → 全提交；看输出侧/执行链
3. W06 / B0 / D0 / S+30：
   - W06≠0 且 W06==B0 高 → B0 来自 W06 覆盖；若 W06≈47728 且 >S+AC → 目标越界
       → P4b：`work/w06_skip/`（4 B，PA 0x4_1CDBFBC4，`--flags 1`；先看 live W06 先验 0）；A/B 看 `in_w06eq`↓、S+B0 回 [A8,AC] 与行为
   - W06=0（先验）→ B0 来自 0x3843B0 out+4（钳在 [A8,AC]）；w06_skip 为 no-op，不投；若仍见 47728 则查运行期 W06 写者/其它 S+B0 来源
   - B0==D0 高、S+30==0 高 → 近合焦/限位；B0 越界/S+28=2/3 → LIMIT_CLAMP
   - B0>D0 与 B0<D0 都≥10% / 方向翻转 → 目标漂移/旧 payload（H5）+ NOP-2 放大；下包采 P+AC/f40
4. 目标/步长/方向/限位/ctx+6F0（输出侧）：
   - ctx+57C−S+D0：目标−位置差；ctx+57C==S+38；ctx+C vs |S+3C|*S+C8；ctx+0 方向；S+28；S+A8/AC
   - ctx+6F0=1 → 0x364350 的 cam+A24 走 getter（非 ctx+C）→ 转执行链 0x364350/0x79E900/lensFocus/CSIO；注意 0x79E900 只是读回打包
   - COMMIT_HIGH + 方向一致但 D0 不跟/慢 → 查 ctx+C 步长、速度环、cam+A24 换算、镜头执行
5. 跨臂对照：
   - 60p 录制 vs 预览：W34/W06/fast-path/方向/限位/ctx+6F0 是否不同（录制态改 K？）
   - 30p vs 60p：若 W34/W06/B0−D0/方向/ctx+6F0 全同 → 差异不在驱动量输入；转节拍/新鲜度/限位（或 NOP-2 放大链）
6. 行为归因仍需同姿势 2×2 + 行为观察；v95conv 只给数值/比例，不给逐拍镜头运动曲线
```
**注意**：`S+30/S+3C/ctx+57C`（IN1）是上一拍；`S+B0` 是绝对目标（与 D0 同坐标），不是增量；`S+3C` 符号=方向；`ctx+C` 是正速率量；`g∈{30,32,40}` 静态；"X7 的 8% 增益"是伪相关；NOP-2 是"让 AF 能动"的必要补丁，回退会回到 w20≈0，不是修复过冲的首选。

### 4.3 取景几何（Q3；read_pre_evf + v95geom + 可选 evf2）
```
0. 先确认读数时机：60p 预览+录 10 s → 电源周期 → 尽快进服务模式读；idle 读数（publish 3/3 H=4026、drive=0）不可判；H3/H3′ 以 v95geom FD 为准（read_pre_evf 的 frame_desc 表为通道参数，可能恒 unknown）。
1. read_pre_evf：
   - config_matches_row=true？publish 1/3 H=3408（SDM10）还是 2/2 H=3416（SDM18）还是其它？
   - snapshot_follows_row109=true？drive_esm 全 46 还是 42/0 混？
   - frame_desc_source = HALF(3042/3032) 还是 FULL(6064) 还是 unknown？（**unknown 时看 v95geom FD 的 `fd_c*_fw/fh` 源 W/H**）
2. 若 config 归属仍不明（如 config 不跟活动行/多项混合）→ 可选 evf2（C/D/A/B eSM + DISP 42/46 + MON 一致性；无 A1 时忽略 A1_* 结论，看 C/D/A/B/DISP/MON）。
3. 分叉：
   - 左半 + config 1/3(3408) + 源 HALF → H-merge（config 跟 SDM10 h1v3、源 h2v2）→ 首选 B3（生产者/源窗口）；B0 仅在 snapshot_follows=false 或接受失 1080/PD 时
   - 左半 + config 2/2(3416) + 源 3042 → 源/源窗口/下游（H3/H3′）→ B3/显示链；B0 无意义
   - 满幅 + config 2/2 + 源 3042 → config 与源匹配；仍须判 1080 文件 + PD/AF（u164 §5.3），不直接交付
   - 源 FULL 6064 + 缓冲右半空 → H3（写侧/生产者半幅）→ B3（LDIV/CE 活值；需安全 live 站/EL3）
   - config 1/3(3408) + 源 FULL → 记录并转 B3/显示链，勿只改 row/T0
   - idle 形态 → 重做 warm boot；仍 idle → 用行为/evf2/安全 live 站；不直接读 MMIO
4. 显示/画布路线（低优先）：读 display flag=0/显示表 0x1_1EAD8370；历史 0/1→10 无效（442）；A1 已证伪
5. B0 警示：row109 是活动录制/文件行，不是"只改预览行"；若 snapshot 随行，D/1080/PD 一起被拖到 42/SDM18；非首选
```
**注意**：A1 结构性无效（`W=Hact·h=6064`，SDM10 与 SDM18 都 6064）；3042/3032 只是 h2v2 签名，未钉成 SDM18 解引用；H3 优先于 H3′ 但未决；LDIV/MMIO live 值服务模式 idle 不可代表，需专门安全站/EL3。

### 4.4 30p 对照（Q4）
```
1. 先确认 30p 臂配置：361 A/B + T0 + A0；不装 SDM18/NOP/A1；独立冷启动。
2. eSM/T0/SDM 归属：仅 v95exit X1 直读（34→1 SDM1 还是 46→10 SDM10）；v95conv 不采 eSM/T0；drop 看 README。
3. 同项对照（v95conv C/D vs A/B；v95exit 30p vs 60p）：
   - W34 桶：30p 是否 100；W06==B0、B0−D0、S+30、fast_n/main_exit、ctx+57C/C/0/6F0、S+28/A8/AC/78
   - G1/G2/G3、commit_frac、X8/X9、cov；30P_CONTROL_OK
4. 判读：
   - 30p 正常且 60p 异常 → 差异落在模式相关输入（eSM/T0/SDM 几何、PD 帧占比、6F0/state18、录制态门）
   - 30p 同探针也掉点 → 不是 60p 专属；查探针/姿势/窗口；或掉点门常驻
   - 30p 的 W34/W06/方向/ctx+6F0 与 60p 全同 → 差异不在驱动量输入，转节拍/新鲜度/限位
   - 30p 的 eSM/T0 若 46→10 → 30p 也走 SDM10（需重新解释 30p 正常）
```
**注意**：30p 运行期 eSM/T0/SDM 在 round11 历史 JSON 里无直读（○）；静态指向 eSM34→SDM1（h1v1、6084×4070，非 h1v3）；row110（eSM46）是 30p MP4 行，可能被 30p 命中，须实读。`exit_read_30p.json` 目前缺。

### 4.5 什么时候算"过"（进入下一轮/交付的门槛）
- AF 行为：60p 录制/预览 AF-C 合焦/追焦、录像带追焦；无拉风箱；AF-S、F1.8 vs F22、同堆栈 30p、静照、1920×1080 文件复核、≥30 s 录制、2 次独立 boot、事后回读、NAND 零写。
- 取景：满幅（非左半）；文件 1920×1080（不是 1072）；无花屏/报错/震动。
- 当前：数据/消费链大体通（f_entry/PAS/PD_CTX/环/gate/门后 main ✅），行为 ❌、取景 ❌ → **未通过验收**；行为通过前不宣称交付。

---

## 5. 回滚与异常处理

### 5.1 回滚矩阵
| 对象 | 回滚方式 | 备注 |
|---|---|---|
| 探针（v95exit/v95conv/v95drop/v95geom/evf2/…） | **拔电池冷启动**（清 DRAM cave/hooks/洞 + EL3 桩） | 不写 NAND；无旧包 restore；换/退探针唯一干净方式 |
| DRAM 补丁（361/T0/A0/SDM18/NOP-1/2） | 拔电池冷启动；或 `stage_pkg.py --revert` 写回已装批（若支持/状态可识别） | 电源周期**不**回滚（保留 DRAM） |
| 单变量数据/代码包（w34_100/w06_skip 等） | 写回原值（2 B/4 B，记录原值）；或拔电池冷启动 | 同 boot 验后拔电池最干净；`--revert` 若包支持 |
| B0 row109（若批准尝试） | 写回 `2E 00 00 00`（PA `0x4_1EAD64B0`）或拔电池 | 异常/失 1080/PD → 立即回滚 |
| A1（本轮不装） | 若曾装：拔电池；或按 `a1_decouple` 槽写回 | 已证伪，不入最小集 |
| 相机异常 | **立即拔电池 ≥5 s** → 重进 2370 → 只读基线复核 → 从冷启动重建 | 不反复重试、不留在服务模式读 |
| 持久存储 | 全程不写；NAND 零写；EEPROM/UPD 不碰 | 回滚无需恢复持久区 |

### 5.2 异常现象 → 处置
| 现象 | 含义/处置 |
|---|---|
| **黑屏 / 震动 / 掉线 / USB 2380 / 相机重启** | **立即拔电池**；不重试、不在服务模式读；恢复后进 2370，先只读确认 T0[46]/row109/洞，再从冷启动重建；若发生在某探针批 B/新站（如 v95evf 批 B、evf2 批 B），**不要再装同站**，停线复盘 |
| USB 读超时（`USBTimeoutError`） | 等 3–6 s 重试；连续失败拔插 USB / 重进服务模式；区分"读失败"与"读回不一致"；`read_pre_evf` 大块 T0/T1 超时用 scalars/重跑 |
| 触发后服务 handler 卡（0x48 常超时，USB 仍 2370） | 按 822 §3.1：不留在服务模式读；电源周期；下一会话回读洞/补丁证明写入 |
| stage `ARMED` 后 `DONE 超时`（90 s/60 s） | 确认是否在拍摄态真实快门/短录（回放/服务界面不触发）；重新 ARM 再按；仍失败 → 电源周期/冷启动；不要 `--allow-stale` 绕过 |
| `switch not stock; 需要先断电清 SRAM` | 电源周期清 SRAM 后重进服务模式，再装 G1 |
| 洞预读非 0 / `--allow-stale` 提示 | 拔电池冷启动清洞（系统偶尔写洞区；v19 曾见洞首字 0x24/0x34 计数、事故后读到 1）；正常录制不要加 `--allow-stale` |
| 门禁拒绝：旧 cave live / 半装 / baseline mismatch | 旧 cave live → 拔电池；半装 → 冷启动重装；baseline `t0_63=0xFFFF` 属已知 → 探针 stage 加 `--allow-baseline-mismatch`；其他门禁先读输出再决定，不硬闯 |
| `cave.installed=false` / `PROBE_BLIND` | 旧探针/未装/半装；查 stage 回读；拔电池冷启动重装 |
| `NO_HOOKS_HIT` | 洞全 0：未触发/未装/未录；核对 stage DONE、是否普通模式、是否真实录/预览 |
| `ENTRY_NOT_REACHED` / `IN1=0` | 上游未过/姿势/配置问题；勿判探针无效 |
| `X12_X6_MISMATCH` | 先看差值是否=批 B 安装窗口（v19 36=0x24；v20 52=0x34）；不是丢计数 |
| `GATE_UNEXPLAINED` / 残差大 | G4/G5/G8 未单挂；看 X7_s78/S10；注意 G8 语义已更正（不是主出口）；下一包补点 |
| `TARGET_MISMATCH` / `CTX_C_SCALED` | warning：S+24≠2/非 S1C=0 或 w27/w28 钳位未采；不单独当失败 |
| `30P_CONTROL_UNEXPECTED` | 先查 30p 臂配置（不能装 SDM18/NOP/A1）、姿势、冷启动、是否触发 |
| `read_pre_evf`：T0/T1 verdict 为 null | 看 `scalars`（T0_42/T0_46/T1_42/T1_46）；块读超时重跑；标量 4 B 跨字段误读（sdm10_8c=0x10100、sdm18_8e=0xd0001）以块解析为准 |
| `read_pre_evf`：publish 3/3 H=4026 / drive=0 | 服务模式 idle（非 60p warm）；重做 60p 预览+录 → 电源周期 → 尽快读；仍 idle 则改行为/evf2/v95geom/安全 live 站。**frame_desc skip 单独不判 idle**（u169：表为通道参数；H3/H3′ 看 v95geom FD） |
| evf2 不装 A1 出现 `A1_LOST__DISP_46_ONLY` 等 | 预期；只看 C/D/A/B/DISP/MON；不要把 `A1_*` 当 A1 有效性结论 |
| 录制中/后相机报错、花屏、文件 1072 | 立即停；回滚（拔电池/写回原值）；记录；不要继续叠加 |

### 5.3 绝对禁区（地址/区域）
- **NAND / 持久区**：`/dev/nvmd0`、`/dev/mtd*`、NAND 写、UPD/EEPROM（`eep_fix`/policy 字节等）、loader1/bootmon、`program#0`/`rtos`、`compress_pr`、kernel/DTB/rootfs、启动区。
- **SRAM**：只允许 `install_resume.py` 写 EL3 桩槽 `0x0820C300` 与 switch `0x0820CC2C`；不得写其它 SRAM。
- **`0x48` 不得读**：`0x8xxxxxxx` / `0x9xxxxxxx`（会打死服务处理器）；`0x1600xxxx`/`0x1648xxxx` MMIO（LDIV/AFPB/LRSB/CE_STAT/DISP；v95evf 批 B 事故）；未验证低地址（历史 `0xFA3AF94` 误读致重启）。
- **DRAM 之外**：超出 `0x4_00000000..0x4_80000000` 的 PA；非 DRAM 区；任意未守卫指针解引用（frame_desc 必须 cbz/范围守卫/MMIO 窗排除）。
- **写入**：只写受控窗口内 DRAM（EL3 写桩 + MB_DSTMIN/MAX）；不得写 S/cam/ctx/状态字/代码区（除包定义的 DRAM 补丁）；不得直接 poke `cam+0xB7C`、`ctx+0x818`、`D+0x56`、state 等未定义单变量。
- **操作**：PLAY+半快门；无 G1 PASS 就 stage；未拔电池就换探针/混探针；正常录制加 `--allow-stale`；用 `--allow-baseline-mismatch` 掩盖非预期基线；用 `--no-wait-done` 后不验证；同一 boot 叠两个探针；未记录原值就改单变量；改 SDM23 body；CARRIER/FRAME 站。
- **本轮参数禁区**：不改 `T0[42]`、`T0[46]=10`、row109（除 P4 批准 B0）；不装 A1/sdm8c/sdm7c；不碰 D1。

---

## 6. 本轮不做 / 已证无效（照此执行，不重复踩坑）

| 项 | 为什么不做/已证无效（证据） |
|---|---|
| **A1**（24 B，C 三指针→movieCtx） | 已证伪/回滚：C 槽 NEW/D OLD 回读仍左半；结构性 `W=Hact·h=6064`（SDM10 6064×1、SDM18 3032×2），A1 改不了宽度（只改 h/v/H/偏移）；只可作" C 是否被消费"的探针载体（evf2 可选），不入最小集 |
| **sdm8c**（`+0x8C 0→1`，PA `0x4_1EAF9FEC`） | 已试（23:39 读回 01）无改善，00:03 回滚；44B 非 PD 消费链前提；H3 无行为收益 |
| **sdm10_7c**（`+0x7C 0→1`，PA `0x4_1EAF9FDC`） | 已试（23:57 读回 01）无改善，00:03 回滚；B-2 不修取景；`+0x7C`/`+0x8C` 不再重复 |
| **row109→42（B0，4 B）** | 高风险、非首选：u164 证 row109 是活动录制/文件行（4 消费点、321 五对象全 46、快照随行）；B0 会连带 D/文件/PD 到 eSM42/SDM18，大概率失 1080/h1v3 PD；仅当 `snapshot_follows_row109=false` 或明确接受失 1080/PD 才投；先 read_pre_evf+evf2 |
| **D1**（`0x4_1CDAD5A0` `b4 58 ff 97`→`20 00 80 52`） | 不能无条件替代 SDM18+0x8E：只改 `0x3775A0` 第一因子，不管 pathB/producer 侧 +0x8E 读者，把 `0x34D870=1` 扩大到所有 eSM（含 0/SDM5、47/SDM7、50/54 120p）；"更通用不更干净"；须与 8E=0 成对单变量 A/B；本轮不做 |
| **T0[42]**（当前 18） | 保持 18 不动；历史 `T0[42]=10`（eSM42 video 类 + SDM10 h1v3）致命；本轮不改 |
| **T0[46]=7**（4 B 诊断，PA `0x4_1EAD48C8`） | 已实测取景满幅+录屏正常，但**失 h1v3 文件链与 h1v3 PD/1080**；仅诊断/临时回退，不是修复；本轮不做 |
| **A9b 全 7-wide** | 历史真机花屏（811）；不能抄原生几何；T0/A0 是当前唯一"安全"局部补法 |
| **改 SDM23 body**（P6/P6-W/A11-W） | 803 判死：静照半按/全按花屏、拍照不落卡、SMC 触发通道被切断、只能拔电池；且在 16:9 网格（未改 +0x7C）下仍错；路 B 仅 B-2 可执行但不修取景宽度，本轮不做 |
| **345 / T0[46]=23** | 仅 ◇ 行为级（菜单行未确认、触发后掉线无读回、文件 1920×1072 花屏）；1072 不合格（须 1920×1080）；不作回归基线 |
| **CARRIER/FRAME（v95evf 批 B）** | 22:30 震动黑屏重启（USB 2380）；推测 CARRIER 读 MMIO / FRAME 解引用 frame_desc；v95evf2 已删除；**不得加回，不用 v95evf** |
| **A2b / eSM52** | 若 snapshot 随行会把 D 拖 52/SDM18；与 A0 不兼容；风险≥B0；不优先 |
| **显示表 0/1→10 / display flag** | 历史 442 无效；当前显示宽恒 Hact·h；仅诊断，不解决左半 |
| **回退 NOP-2 / 回退 NOP-1** | NOP-2 回退会把 w20 打回 ~0.1%（AF 完全不动）；NOP-1 回退会重新堵 P_ring；两者均在最小集 |
| **sdm10 +0x8C/+0x7C 再加码；44B 盲改** | 已试无效；44B 非 PD 消费链前提；不重复 |
| **A1 当修复 / 叠加 A1** | 已证伪；且宽度杠杆不存在 |
| **live=80 误投 W34=100 当"过冲修复"** | u170 先验：静态/真机 F 区 `W34=80`；live=80 时 K=80 单调保守，改 100 只让步长/速率约 +25%、`B0=47728>AC=42081` 仍被钳，不是 5.77×→1×；只作 K=100 探索 A/B，行为变差立即回滚 |
| **live W06=0 仍投 w06_skip / 把 47728 归因 W06** | u170 先验：静态/真机 F 区 `W06=0`；W06==0 时 w06_skip 与 stock 等价（no-op）；先读 live（v95conv `in_w06nz`/`w06` 或 snap），若 0 则 47728 来源需另查 |
| **未核对参数猜用** | 所有探针/包 README+plan 已到位；仍以各 README/plan 为准；不猜地址/poke；w06_skip/w34_100 严格按 README 的 live 门禁与命令 |

---

## 7. 命令 / 文件 / 地址索引

### 7.1 脚本
- 桩：`work/ctl/install_resume.py`（`--stub work/el3warm/stub_write_0820c300.bin`）
- 包：`work/run_802/stage_pkg.py`（`--pkg ... --apply --batch A|B|...`，`--flags 1`，`--revert`，`--no-wait-done`，`--plan`，`--offline-final`）
- 探针：`work/s9port/probe/v95exit/{stage_v95exit.py,read_v95exit.py}`；`v95conv/{stage_v95conv.py,read_v95conv.py}`；`v95drop/{stage_v95drop.py,read_v95drop.py}`；`v95geom/{stage_v95geom.py,read_v95geom.py}`；`v95evf2/{stage_v95evf2.py,read_v95evf2.py}`
- 只读：`work/round11/read_pre_evf.py`（`--cap48 4000`、`--self-test`、`--fake`）
- A1（不用）：`work/a1_decouple/preflight_a1.py`

### 7.2 上机计划 / SOP
- `work/round11/exit_probe_plan.md`（v95exit）
- `work/round11/conv_probe_plan.md`（v95conv）
- `work/round11/drop_probe_plan.md`（u168；v95drop 上机计划，命令/输出名与 README §七一致）
- `work/round11/geom_probe_plan.md`（u169；v95geom 上机计划，命令/输出名与 README §5/§6 一致）
- `work/round11/evf2_probe_plan.md`（v95evf2；可选）
- `HANDOVER/真机测试标准流程-SOP.md`、`work/mac/README.md`（进服务模式/预算）
- `analysis/822-上机交接-round11-20261215.md`（§1–§11）、`analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md` §119.45–§119.47

### 7.3 补丁包
- `work/a12w_sdm10/build_361.json`、`build_t0.json`
- `work/a0_area/build_a0_area.json`（+`README.md`）
- `work/sdm18_8e/build_sdm18_8e.json`
- `work/nop_37dce8/build_nop_37dce8.json`
- `work/nop_dup_38969c/build_nop_dup_38969c.json`
- `work/t0_46_7/build_t0_46_7.json`（历史诊断，非修复）
- 已交付（u170；先读 live）：`work/w06_skip/`（README/build/verify 40 PASS）、`work/w34_100/`（README/build/verify 40 PASS）；汇总 `work/round11/w06_w34_patches.md`（决策树 §3）
- 不要用：`work/sdm8c/`、`work/sdm10_7c/`、`work/a1_decouple/`

### 7.4 探针包
- `work/s9port/probe/v95exit/`（`README_v95exit.md`/`NOTES.md`/`SELFTEST_v95exit.txt`/`build_v95exit.json`/samples）
- `work/s9port/probe/v95conv/`（`README_v95conv.md`/`NOTES.md`/`SELFTEST_v95conv.txt`/`build_v95conv.json`/samples）
- `work/s9port/probe/v95evf2/`（可选）
- 已交付：`work/s9port/probe/v95drop/`（`README_v95drop.md`/`NOTES.md`/`SELFTEST`/samples）、`work/s9port/probe/v95geom/`（`README_v95geom.md`/`NOTES.md`/`SELFTEST`/samples）
- 历史/禁用：`v95evf`（事故）、`v95postgate`、`v95prov`、`v95mini*`、`v94*`

### 7.5 报告（判读/依据）
- `work/round11/dropout_analysis.md`（u167：`0x388310` 后掉点门、C1/C2/C3b、Y1–Y6）
- `work/round11/fastpath_dup_analysis.md`（u165：fast-path、W04/06/24/34、限位、NOP-2）
- `work/round11/pd_value_drive.md`（u159：S+B0/D0/74/30/3C/50、K/g、NOP-2）
- `work/round11/evf_left_half_deep.md`（u158：3042 归属、H-merge、H3/H3′、修法排序）
- `work/round11/row109_audit.md`（u164：row109 审计、`read_pre_evf` 判据、B0 风险）
- `work/round11/30p_vs_60p.md`（u160：30p/60p 对照、口径）
- `work/round11/final_config_acceptance.md`（u161：最小集、D1、验收）
- `work/round11/w06_w34_patches.md`（u170：W06/W34 live 读取、两包汇总、决策树 §3、判读）
- `work/round11/decompile_deep.md`（u157）、`work/round11/decompile_deep2.md`（u162）
- `work/round11/sdm23_route.md`（u156）、`work/round11/pdaf_other_modes.md`（u154）
- `work/round11/{exit_read_60p.json,exit_read_60p_preview_noA1.json,pre_evf_baseline.json,read_pre_evf.log,postgate_read_60p.json,postgate_read_after_af.json,prov_read_60p.json,r5r60_*.json,mini6_*.json}` 等历史读数
- 上机历史日志：`work/round11/v19_*`、`v20_*`、`sdm7c_*`、`sdm8c_*`、`v10_*`–`v18_*`

### 7.6 关键地址/期望值速查（PA 为 `0x4_…`；file = VA−`0x1_1CA36000` = PA−`0x4_1CA36000`）
| 对象 | PA | 期望/说明 |
|---|---|---|
| T0[42] | `0x4_1EAD48B8` | 18（`0x12`），全程不动 |
| T0[46] | `0x4_1EAD48C8` | 10（`0x0a`），361 B 后；stock 7 |
| SDM10 area f0c/o13/f28/o23 | `0x4_1EAFA002/004/010/012` | 4/1/4/1（T0 后） |
| SDM10 area out1[5]/[6]/out2[6] | `0x4_1EAFA008/00A/018` | 6064/334/334（A0 后） |
| SDM10 +0x7C/+0x8C/+0x8E | `0x4_1EAF9FDC/9FEC/9FEE` | 0/0/1（当前；7C/8C 已回滚） |
| SDM18 +0x8E | `0x4_1EAF99EE` | 1（诊断字节；stock 0） |
| NOP-1 | `0x4_1CDB3CE8` | `1f2003d5`（stock `60090054`） |
| NOP-2 | `0x4_1CDBF69C` | `1f2003d5`（stock `a0150054`） |
| row109.eSM | `0x4_1EAD64B0` | 46（`2E`）；B0 时改 42（`2A`） |
| row110.eSM | `0x4_1EAD64C8` | 46 |
| snapshot eSM | `0x4_11F2BDC4` | 录后 warm boot 预期 46（idle 0） |
| movieCtx eSM | `0x4_15D28F74` | 预期 46/42（视活动行） |
| E78/E48/EA8 eSM | `0x4_15D28E94/E64/EC4` | 同族；idle 0 |
| sensor sDriveInfo eSM | `0x4_16E60234` | 321 第 5 对象 |
| eSensorMode C/N/R | `0x4_16E602C0/C4/C8` | idle 0；录后 46/46/46（321） |
| publish W/H/h/v | `0x4_17053F18/1C/20/24` | W=6064；H=3408(SDM10)/3416(SDM18)/4026；h/v=1/3 或 2/2 |
| publish off | `0x4_17053F10/14` | x/y 偏移 |
| publish flag | `0x4_17053EFC` | flag |
| frame_desc 表 | `0x4_0FABD318` | 4×u64 通道打包参数（u169）；**实际消费者 desc 由 v95geom FD 站读 `desc+0x20/+0x24`** |
| SDM10 / SDM18 基址 | `0x4_1EAF9F60` / `0x4_1EAF9960` | 192 B / 192 B（块） |
| 显示表 | `0x4_1EAD8370` | 16×u32 |
| W34 / W06 | `0x4_0F875C34` / `0x4_0F875C06`（eep RAM 副本 `0x4_0F870000+off`） | u16；先验 80 / 0；只读用 `lumixctl snap` 或 v95conv；写用 `w34_100`/`w06_skip`（DRAM-only） |
| cave / 洞 | `0x4_1CA38900` / `0x4_1A017800` | 探针区；互斥 |
| MB / DONE | `0x08404F00` / `0x08404F0C` | DONE=`0x5A5AA5A5`；STATUS `+0x08`；APPLIED `+0x18`；SKIPPED `+0x1C`；REQ `+0x00`；FLAGS `+0x14` |
| switch | `0x0820CC2C` | stock `0xFC64 0x97FF`；G1 后 `0xFDB5 0x97FF` |
| A1 C 槽 | `0x4_1D282740/748/760` | 当前 old（`08bef211`）；本轮不装 |

---

## 8. 上机读数回填与手册维护

### 8.1 交付与回填状态（编写时点 01:2x；全部代码/探针/补丁交付物已到位）
| 交付物 | 负责 | 到位判据 | 需回填章节 |
|---|---|---|---|
| `v95drop` + `work/round11/drop_probe_plan.md` | u168 | ✅ 已交付（README/NOTES/SELFTEST/samples + plan；133 PASS） | 已回填 §0.4/§1.4/§1.7/§2-P2/§3.3/§3.8/§7/§8 |
| `v95geom` + `work/round11/geom_probe_plan.md` | u169 | ✅ 已交付（README/NOTES/SELFTEST/samples + plan；112 PASS；3 站 PUB/GW/FD；单批 4 desc/860 B） | 已回填 §0.3/§0.4/§1.4/§2-P3/§3.4/§3.8/§4.3/§7/§8 |
| `work/w06_skip/`（4 B）、`work/w34_100/`（2 B）、`w06_w34_patches.md` | u170 | ✅ 已交付（README/build/verify 40 PASS；先读 live 门禁；决策树 §3） | 已回填 §0.4/§2-P4/§3.7/§4.2/§6/§7；上机时按 live 读数核对先验 |
| 30p 臂读数 | 上机 | `exit_read_30p.json` / `conv_read_30p_*.json` | §0.2、§4.4 |
| 60p 纯录 exit 读数 | 上机 | `exit_read_60p_rec_noA1.json` | §0.2、§4.1 |

> **到位确认（01:31）**：`work/round11/{drop_probe_plan,geom_probe_plan,conv_probe_plan,exit_probe_plan,evf2_probe_plan,w06_w34_patches}.md`、`work/w06_skip/README.md`、`work/w34_100/README.md`、`work/s9port/probe/{v95drop,v95geom}/README_*.md` 均已落盘；本手册命令已按 README/plan 对齐。上机时如发现 README/plan 与本手册有差异，**以 README/plan 为准**并在当轮记录中注明。

### 8.2 本手册变更记录
- 2026-12-16 01:2x 初稿（u171）：整合 822 §1–§11、443 §119.45–§119.47、v95exit/v95conv/evf2 计划与 README、read_pre_evf 01:13 真机读数、u165/u167 报告；标注 u168/u169/u170 待交付项。
- 2026-12-16 01:2x 回填 u170：纳入 `w06_skip`（PA 0x4_1CDBFBC4；60000034→03000014）与 `w34_100`（PA 0x4_0F875C34；old 5000→new 6400；先验 W34=80/W06=0；先读 live 门禁）；更新 §0.2/§0.3/§0.4/§2-P4/§3.7/§3.8/§4.2/§6/§7/§8。
- 2026-12-16 01:2x 回填 u168 v95drop：README/NOTES/SELFTEST（133 PASS）落盘；纳入 11 站、cave 864 B、批 A 8 desc/892 B + 批 B 4 desc/16 B、两臂命令/输出名（`drop_read_60p_rec.json`、`drop_read_60p_prevrec.json`、`drop_compare_60p.json`、`drop_read_30p.json`）、判读 code（C2/C3b/C1/D3/D4/route-B/`PREVIEW_RECORD_RESIDUAL`）；更新 §0.3/§0.4/§1.4/§1.7/§2-P2/§3.3/§3.8/§7/§8。`drop_probe_plan.md` 待 u168。
- 2026-12-16 01:2x 回填 `drop_probe_plan.md`：v95drop 完整就绪（README+plan 一致）；命令/输出名/判读与 plan §3/§4 对齐。
- 2026-12-16 01:2x 回填 u169 v95geom 包快照：3 站 PUB/GW/FD、cave 848 B、单批 4 desc/NEW 860 B、`probe_hash=5969ecce…`、SELFTEST 112 PASS（unicorn 30+read 23+stage 24+stage_sim 35）；`README_v95geom.md`/plan 待 u169（NOTES 已落盘）；更新 §0.3/§0.4/§2-P3/§3.4/§3.8/§7/§8。
- 2026-12-16 01:2x 回填 `v95geom` README/NOTES：3 站 PUB `0x8AEB6C`/FD `0x102C76C`/GW `0x8AE5F0`、hook 字、单批 4 desc/860 B、命令/输出名（`geom_read_60p.json`/`geom_read_30p.json`）、判读 code（`SDM10_CONFIG_SRC3042`/`SDM18_CONFIG_SRC3042`/`*_SRC6064`/`30P_CONTROL`）、**u169 NOTES §1.3 关键更正**（`0x1_0FABD318` 4×u64 是通道打包参数，非 desc 指针；H3/H3′ 以 v95geom FD 为准；read_pre_evf `frame_desc_source` 可能恒 unknown）；更新 §0.3/§0.4/§1.4/§1.7/§2-P0/§2-P3/§3.4/§3.5/§3.8/§4.0/§4.3/§5.2/§7/§8。
- 2026-12-16 01:2x 回填 `geom_probe_plan.md`：v95geom 完整就绪（README+plan 一致；组 A 60p=预览+录、组 B 30p 对照，各冷启动）；已并入 §2-P3/§3.4/§3.8/§8。
- **待办**：只剩**上机读数回填**（§8.1 后两行）；所有代码/探针/补丁交付物已到位；未确认的字段/参数不写入。

---

*本手册只写 `work/round11/ONCAMPAIGN_20261216.md`；未连相机、未运行 stage/apply、未写 NAND；未改其它文件/目录。所有上机动作以 `HANDOVER/真机测试标准流程-SOP.md`、各包 README 与 822 红线为准。*
