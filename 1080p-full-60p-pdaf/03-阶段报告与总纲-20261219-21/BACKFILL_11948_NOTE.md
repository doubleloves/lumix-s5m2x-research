# BACKFILL_11948_NOTE（2026-12-16 凌晨 2 回填记录）

> 离线回填（未连相机、未跑 stage/apply、未写 NAND）。只改 2 个目标文件 + 本短注。回填范围 2026-12-16 00:45–01:30；输入 u162–u167 与 u170/u171 已落盘报告、u163 v95conv、u164 `read_pre_evf.py`、真机只读 `pre_evf_baseline.json`（01:13:32 +08）；**u168 `v95drop` 已于 01:26 落盘（`README_v95drop.md`/`NOTES.md`/`SELFTEST_v95drop.txt`/`drop_probe_plan.md`；133 PASS/0 FAIL）**；**u169 `v95geom` 已落盘（01:28–01:29：README/NOTES/SELFTEST 112 PASS/0 FAIL、`geom_probe_plan.md`、build/cave/3 组离线样例；2 组 60p/30p）**。

## 1. 改动文件与行数

| 文件 | 追加位置 | 追加内容 | 行数变化 |
|---|---|---|---|
| `analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md` | 文件末尾（§119.47 之后） | `## 119.48 2026-12-16 补正之三十六：fast-path/掉点门/W06·W34/取景几何与上机手册（v95conv/v95drop/v95geom）`（8 小节 + 引子/尾注；L53693–L54003） | 53691 → **54003**（+312；含 1 空行） |
| `analysis/822-上机交接-round11-20261215.md` | 文件末尾（§11 之后） | `## §12 凌晨复盘 2 与上机手册（00:45–01:30）`（12.1–12.5；L386–L456） | 382 → **456**（+74；含 `\n---\n` 分隔） |

- 已用备份 `/tmp/u172/443.bak`、`/tmp/u172/822.bak` 校验：443 前 53691 行 sha256 `c03ccdcc…93217f4`、822 前 382 行 sha256 `68ca5663…a801da` 与追加前逐字节一致；原内容未删改。
- 另只新建本文件 `work/round11/BACKFILL_11948_NOTE.md`；未改其它文件。`read_pre_evf.py`（01:12 修改）为 u164 交付物、`pre_evf_baseline.json`/`read_pre_evf.log`（01:13）为真机读数、`ONCAMPAIGN_20261216.md`（u171）、`w06_w34_patches.md`（u170）、`work/w06_skip/`、`work/w34_100/`、`work/s9port/probe/v95drop/`、`work/round11/drop_probe_plan.md`、`work/s9port/probe/v95geom/` 为 u168–u171 交付物，非本回填新增。

## 2. 结构与条目数

- **443 §119.48**：8 个小节（119.48.1–119.48.8；L53700/53786/53849/53862/53897/53938/53978/53992）、**99 条 bullet**、87 行表格（含表头/分隔）。
  - 119.48.1（u165）：fast-path 结构与主出口全集、P5 反证、pg60/pgAF/ex60/noA1 对账、`B0=47728` 只来自 W06、`S+A8/AC` 焦程上下限、`g` 来源、W34 分级与模拟、W04/06/24/34 与同块字段、`S+B0` 写者、`ctx+90/94/580`、G3/G1/fast-path 排序、NOP-2/key-dup、30p 对照、最强解释、单变量 A/B。
  - 119.48.2（u167）：口径再修正（13% vs gate→call）、D1–D5 表、S10–S17 前置门、`S+98=6` 粘滞、S13 排除、C1 降级（D+0x56 写者/无清 0、D 构建器链）、`S+78=6` 两源、G8 更正、C2（S12/S17）、C3b（0x3841F0/state 机）、elapsed 超时、eSM 写者线（0x10A3CCC 非 cam）、两轮差异、C2≈C3b>C1、最小探针。
  - 119.48.3（u162 定稿+u167 修订）：0x389390 边界/表/对象/返回、唯一调用点 `0x389BDC`、0x376940 事件泵、3 callers、`0x37DE40` ring query、写点/BL 摘要、eSM 写者线、更正/确认。
  - 119.48.4（u164 + 01:13 真机）：row109 身份/4 消费点/321 五对象/B0 高连带/预期 2/2 H=3416；`read_pre_evf.py` 0x5C 32 位溢出修复（`frame5c` 4 B→OverflowError→0x48；`--cap48` 默认 4000）；01:13 真机读数表（行/T0/T1 标量、SDM10/18、drive eSM=0、publish、frame_desc、LDIV、2 次块读超时）；"服务模式 idle 读不到运行期状态"结论；当前真机状态。
  - 119.48.5（u163/u168/u169/u170/u171）：v95conv 3 站/58 字段/98 PASS/4 臂；**v95drop 已落盘**（11 站/两批 A+B/860+4=864 B/47 字段/133 PASS/两臂命令与判读/离线样例）；v95geom 已落盘（README/NOTES/SELFTEST+`geom_probe_plan.md` 112 PASS/0 FAIL；3 站 PUB/FD/GW/63 字段/3 组样例/2 组）；u170 W06-skip/W34=100 两包（地址/old/new/40 PASS/条件/flags/回滚）+ 静态/F 区先验 + 决策树 + 对 u165 再评估；u171 手册内容。
  - 119.48.6：**更正表 33 行**（1–33；含 §119.47.7 未列或需修订项；`S+B0−S+D0` 残差、fast-path、焦程、G8、D+0x56、S98 粘滞、eSM 写者、X7、48%、0x79E900、cam+D54、W 块写者、row109 高连带、idle 读不到运行期、0x5C 32 位、0x364350、30p out+0x80、W06/W34 先验等）。
  - 119.48.7：上机顺序 P0–P5（u171 §2）+ 最小闭环 + 上机后判读/单变量条件 + 验收门槛/红线。
  - 119.48.8：新增/更新文件索引（u168/u169/u170/u171 均已落盘）。
- **822 §12**：5 个小节（12.1–12.5）、**22 行更正表**（12.2）、**11 行里程碑**（12.1；u168/u169 分行）、**5 行 P0–P5**（12.4）、7 条 bullet（12.3/12.5）。
  - 12.1 里程碑（fast-path/焦程/W06/W34/NOP-2/掉点门/0x389390/row109+真机/v95conv/u168/u169/u170/u171）；12.2 更正清单；12.3 当前真机状态；12.4 上机顺序 P0–P5；12.5 回滚与红线。

## 3. 关键读数与定稿（详见 443 §119.48）

- **u165**：fast-path 结构 `0x383324/0x38332C–38/0x383964`（`S+30==0∧B0==D0`），块内所有分支→`0x383794/0x38379C→主出口`；主出口=`fast-path(含G2)+G1+G3(+B8==5)`。pg60 P5=959/P6=865（90.2%）/提交 94（9.8%）；P5 last `B0=47728/D0=42080/BC=52`→`S+30=+1086`；P7（n=1104）last `B0=D0=42080/S+AC=42081/S+28=0/D9=1/DA=0/DB=0`（pre-call）。`S+A8=9822`（`u16[lensinfo+0xDF84]`）、`S+AC=42081`（`u32[lensinfo+8]`）；`0x37DC50` 复制。`W34` 分级（80/100/120/150/200/300/577 例）；`W04/06/24/34` app 0 写点；`0x357CB0/58` 登记 `ctx+0x810/818`；`S+B0` 写者 4 处；`0x38A290` 写镜头位置；P1 `ctx+90/94/580=47728` 来自 `w28=S+4`。NOP-2 保留；key-dup 前提 live 槽未采。
- **u167**：u152 13%=P7−P2=144（未进 gate）；postgate gate 后 959/960=99.9%；u155 X7−cov_n=508（14.9%）；gate→call 99.9% vs 9.2%/11.4%。D1–D5；`S98=6` 粘滞（`0x389010`）；S13 排除（u155 u16=0→S+20∈{0,1}）；`D+0x56` 唯一写者 `0x386420`（≥1）、无清 0；D 构建器 `0x385CE0←0x38A580←0x38A4E0←0x8A0B80`；G8 更正（`0x38377c b.ls`；`S+78>1` 经 `0x383438` 可提交）；S12（`cam+0xB7C==0` 才杀）/S17（`[ctx+0x818]&2`）；`0x3841F0()=(state−1)<6`；`0x10A3CCC`→`0x1_16300000+(mode<<19)` 非 cam；`cam+0x17E4` 无静态写者；C2≈C3b>C1。
- **u162**：`0x389390–0x389EDC`（724 指令/181 块，唯一 ret `0x389934`，返回 `0x12`/`4`）；`0x389BDC` 唯一 `bl 0x3830A0`；路 A/B；`0x376940` 循环事件泵（16 回边；唯一 caller `0x93A000`，`0x939F40`←`0x4A6EA0`；无定时器）；3 callers；`0x37DE40`=ring query；u133 S12/S16 更正。
- **u164/真机 01:13**：`read_pre_evf.py` 01:12 修 `frame5c` 32 位溢出（`common.py` `addr.to_bytes(4)`；`blk()` 捕获 `OverflowError`→`0x48` 分块）；`--cap48` 默认 4000；01:13 `n48=1526/4000`、`errors=2`（`t0_t1_list1` `0x4_1EAD4800`、`t2_t3_t4` `0x4_1EAD7C00` 块读超时；超时前 0x48 已读 199 次≈历史会话预算，○）；row109/110=46、row66/67=42、row108=68、row111=48；T0[42]=18/T0[46]=10/T0[52]=0xffff、T1[42]=0x40000005/T1[46]=0x1000000e/T1[52]=0xffff（标量，块表空）；T5/T6 值；SDM10 7C/8C/8E=0/0/1（6084/1138/h1v3/Hact6064/Vact1136）；SDM18 7C/8C/8E=1/1/1（3042/1718/h2v2/Hact3032/Vact1708）；drive eSM 全 0、eSensorMode 0/0/0、VdOutInfo (0,60,0,param `0x1_1EAD37E0`)；publish flag=0/off=(4,32)/**W=6060/H=4026/h=3/v=3**/copy=[0,0,2000,1336]/out=[14,36,2000,1336]；frame_desc 4 指针 skip；display table；LDIV b34=0/b38=0/b64=2/b65=0/shadow=2/c_b64=0。结论：服务模式 idle 读不到运行期状态；`snapshot_follows_row109=false` 是 0≠46 的 idle 产物；取景几何须 live/warm read。
- **u163**：v95conv 3 站（IN1 `0x389BD8`/OUT1 `0x383B44`/FAST `0x383968`）、cave 720/872 B、58 字段、`probe_hash=23ceb81f…`、98 PASS；样例：60p fast-path→`K_EQ_100_FASTPATH_DOM`（IN1=100/OUT1=10/FAST=90/main=90）；过冲（W34=577）→`K_GT_100_OVERSHOOT_SUSPECT`（ctx57C=12208,D0=21755,diff=−9547,ctxC=45840=764×60）；30p→`K_EQ_100_COMMIT_DOM`+`30P_CONTROL_OK`。
- **u168（已落盘）**：`work/s9port/probe/v95drop/`+`work/round11/drop_probe_plan.md`（01:26）；**133 PASS/0 FAIL**（build+Unicorn 41+read 24+stage 29+stage_sim 39）；`probe_hash=1db0a03277b1cc15f96e8ee0505d05490047ec0c8e1080e2d5a858065321787c`；cave **860 code+4 pad=864 B**（limit 872，余 8 B）；**11 站/两批 A+B**（A=cave+7：Y1 `0x389AF0`/D12 `0x389DDC`/D3 `0x389C5C`/D4T `0x389BA8`/D4S `0x389E4C`/D5 `0x389E5C`/CALL `0x389BD0`；B=4：RB `0x389868`/O80 `0x3825D0`/S16 `0x389950`/ARM `0x387C70`）；A NEW=892 B/8 desc、B NEW=16 B/4 desc；洞 `0x17800..0x17A00`；47 字段；193 body 指令/审计通过。判读：`call_frac=CALL/Y1`、`out+0x80` 直方图第一决策点、D1–D5、S12/S17、`--compare`→`PREVIEW_RECORD_RESIDUAL`；离线样例：REC_OK→`MAIN_OUT80_NO_DROP`+`60P_RECORD_OK`、PREVREC_C2S17→`C2_W21_KILLED_S17`+`60P_PREVIEW_RECORD_DROP`、PREVREC_C3B→`C3B_OUT80_OTHER_STATE_BAD`、compare→`PREVIEW_RECORD_RESIDUAL`。
- **u169（已落盘）**：`work/s9port/probe/v95geom/`+`work/round11/geom_probe_plan.md`（01:29）：`README_v95geom.md`/`NOTES.md`/`SELFTEST_v95geom.txt`（**112 PASS/0 FAIL**：Unicorn 30+read 23+stage 24+stage_sim 35）、`build_v95geom.{py,json,log}`（`probe_hash=5969ecce13c2805084659d120cf04d2653363d659f7c6a92249808bcc175e0b4`；cave 844 code+4 pad=**848 B**；3 站 `PUB 0x8AEB6C`/`FD 0x102C76C`/`GW 0x8AE5F0`；批 A 4 desc NEW=860 B；**63 字段**）；2 组（60p 无 A1 预览10 s+录10 s→`read_v95geom.py --apply --mode 60p --out geom_read_60p.json`；30p→`--mode 30p --out geom_read_30p.json`）；判 `SDM10/18_CONFIG_SRC3042/6064`、`PUB`/`FD`/`GW`、`30P_CONTROL_OK`；3 组离线样例。
- **u170**：`work/w06_skip/`（W06-skip 4 B @PA `0x4_1CDBFBC4`，`0x34000060→0x14000003`，`--flags 1`；40 PASS；build JSON sha `0e4f28da…`）；`work/w34_100/`（W34=100 2 B @PA `0x4_0F875C34`，默认 `0x0050→0x0064`，`--flags 0`；40 PASS）；`w06_w34_patches.md`（01:23；§3 决策树/§7 对 u165 再评估/§9 边界）；静态 `18_eep_fix.bin` 与真机 `S5M2XF.bin` **W34=0x0050=80、W06=0x0000**，`0x5C26` 静态 0x0320 vs 真机 0x0708（448 PA `0x4_0F875C26`=0x0708）。
- **u171**：`ONCAMPAIGN_20261216.md`（01:21，783 行）：红线/60 秒检查/标准顺序/P0–P5/决策树/验收门槛/回滚/异常/禁区/不做/索引/待交付；P0 `read_pre_evf --cap48 4000`；P1 v95conv 60p 录制+预览；P2 v95drop（u168 已于 01:26 落盘，按 `drop_probe_plan.md`/`README_v95drop.md` 执行）；P3 warm read_pre_evf + v95geom（u169 已落盘，组 A 60p→`geom_read_60p.json`；组 B 30p→`geom_read_30p.json`）+ 可选 evf2；P4 条件单变量（W34=100 / W06-skip / 行为变量 / B0 非首选）；P5 30p 正对照（361 A/B→T0→A0；v95conv C/D；v95exit 30p 取 eSM/T0）。

## 4. 回填时发现并处理的矛盾/不一致

1. **u165 的 W06=47728 / W34≈577 候选 vs u170 静态/F 区先验（重要）**：u165 据 `out+4∈[9822,42081]` 推 `P5 B0=47728` 只能来自 `W06=0xBA70`，并把 `W34>100` 列过冲首选；u170 直读静态 `18_eep_fix.bin` 与 2026-12-07 真机 F 区 `S5M2XF.bin`：**W34=0x0050（80，K<100）、W06=0x0000**。若 60p 期 live 也如此，W06-skip 为 no-op、W34=100 只 +25% 步长不是过冲修复，47728 须另找来源（运行期 W06 写者/`0x38A290`/`out+4` 隐藏支/P5-P7 时序/`S+74=47728` 误读）。回填按"条件性/待 live"写，并在 §119.48.5/6/7 与 822 §12 标明**必须先读 live W06/W34**（v95conv IN1 或 `lumixctl snap`；注意服务模式 idle snap=0 不能排除录制期被写）。
2. **`0x3843B0` 末址**：u165 记 `0x385198`（多 ret、out+4 写点 3 处），u167 记 `0x3851D8`（单 prologue/多出口冷块）。回填在 §119.48.2/3 与更正表 §119.48.6#30 两处并列并标 ○；不影响结论。
3. **u164 `row109_audit.md` §5.1 / `read_pre_evf.py` 头注释的"cap48 默认 160、块读走 0x5C"** 与 01:12 修改后的实际代码不符：`frame5c` 地址字段 4 B（32 位），0x4_ DRAM PA 会 `OverflowError`；`blk()` 已改为捕获后走 `0x48` 分块；argparse `--cap48` 默认 4000；01:13 实测 n48=1526。回填按实际代码/运行写，并标为过期文案。
4. **01:13 T0/T1 超时 vs 值并存**：JSON `errors` 的 2 次 `USBTimeoutError` 是块读 `t0_t1_list1`（`0x4_1EAD4800`）与 `t2_t3_t4`（`0x4_1EAD7C00`）；T0/T1 标量（`T0[42]=18/T0[46]=10/T1[42]=0x40000005/T1[46]=0x1000000e`）是 0x48 单读成功；`verdict.T0_*=null` 是块空后的展示 bug。回填同时列出，并在 §119.48.4 表/§119.48.6#27、822 §12.2 说明。
5. **01:13 publish W=6060/H=4026/h=3/v=3 vs 公式 W=Hact·h=6064 / 预期 1/3 H=3408 或 2/2 H=3416**：u171 判为服务模式 idle（eSM0/SDM5 h3v3 族），不是 60p config；`W=6060` 与 6064 的字段/口径差标 ○（不改结论）。`config_matches_row=false` 本次因 T0 块空（expected T0=None）不可判。
6. **P5/P7/P1 与 `S+74`**：P5（`0x3830B4`，n=959）last `B0=47728/D0=42080/BC=52`；P7（`0x3894EC`，n=1104）last `B0=D0=42080` 是 pre-call；P1（`0x3884A4`）末拍 `S+4=S+74=S+B0=47728`。u170 §7 指出 pg60 `S+74` 也=47728，须同拍同时采 `S+B0` 与 `S+74` 排除"把 S+74 当 B0"的读错。回填在 §119.48.1/5/6 与 822 写明。
7. **pgAF 累计 vs 增量口径**：P6=866/1771=48.9%、提交 905/1771=51.1% 为累计；增量 P6 +1、提交 +811/812=99.9%。两者不矛盾（不同分母）；pgAF 是否 30p 未证。回填同列并标"可能 30p"。
8. **u171 手册的交付状态滞后（已按 01:29 实况更新）**：01:21 初稿把 `v95drop`/`v95geom`/`w06_skip`/`w34_100` 标"待交付"；01:23 u170 两包+`w06_w34_patches.md` 落盘；01:26 u168 `v95drop`+`drop_probe_plan.md` 落盘（README/SELFTEST/NOTES 齐全）；u169 `v95geom` 01:28–01:29 README/NOTES/SELFTEST（112 PASS/0 FAIL）+`geom_probe_plan.md`+3 组样例全部落盘。回填在 822 §12.1/§12.3 与 443 §119.48.5/6 按实况写（u168/u169 均已落盘）。
9. **u170 `work/w06_skip/README.md` §0-7 的 `build_w06_skip.json` sha `8142c30e…`** 与当前文件/w06_w34_patches §1 的 `0e4f28da…` 不一致（README 写于重建前）；回填索引采用实际值 `0e4f28da…`（未影响地址/字节/验收）。
10. **`0x389390`/`0x376940`/`48%` 等 u162 结论**：§119.47.4/5/7 已写；本节只列定稿值、更正与 u167 修订，避免重复；u165 对 `0x3843B0` 多 ret/末址修正与 u167 的 D 构建器/state 写者补齐均已并入。
11. **`0x0F875C00` 块写者**：u165 全镜像 0 写点 ≠ 永远为 0；u170 的 F 区 W06=0/W34=80 只是静态/持久先验，不能替代 live；回填标"写者 ○、先读 live"。
12. **块读超时原因**：01:13 首次块读超时前 0x48 已读 199 次（≈历史 ~190–200/会话预算，○）；脚本无 fd 重开（u168 `sess79.py` 有 fd 重开设计）；回填只记现象与量级，不断言因果。

## 5. 边界

- 未改 823/824/825/819/820/815 等其它文档；未改 443 §119.45–§119.47 与 822 §9–§11 原文（仅文件末尾追加）；未改 u168/u169/u170/u171 交付物。
- u168 `v95drop` 已落盘（01:26；133 PASS/0 FAIL）；**u169 `v95geom` 已落盘（01:29；README/NOTES/SELFTEST+`geom_probe_plan.md`；112 PASS/0 FAIL）**；其命令/字段/判读以 README/plan 为准；未上机。
- 行为观察（60p 不合焦/拉风箱/录像不带追焦、30p 正常、MF 有反应）来自用户直述（未仪器化）；345 满屏/1072 等历史行为级 ◇ 维持。
- 未上机项：W06/W34 的 live 值（静态/F 区先验 W06=0/W34=80）、W06-skip/W34=100 行为、v95conv/v95drop/v95geom/v95exit-30p 读数、warm-boot read_pre_evf 几何、`exit_read_30p.json`、60p 纯录 exit、`frame_desc` 源宽、LDIV/MMIO 录制期 live、eSM 写者、`H3/H3′`、`cam+D54`/`[ctx+0x818]` 运行期值均 ○。
- 当前真机状态（2370、无 A1 规范 A+v95exit、洞 `0x34`=52 有计数、EL3 桩已清）依据 u171 §0.2 与 v19/v20/01:13 读数；本次离线回填未连相机复核；NAND 零写。
- 回填期间时间戳：`pre_evf_baseline.json` generated_at `2026-12-15T17:13:32+00:00` = 2026-12-16 01:13:32 +08；u170 `w06_w34_patches.md` 01:23；u171 `ONCAMPAIGN_20261216.md` 01:21；u168 `README_v95drop.md`/`drop_probe_plan.md` 01:26；u169 README/NOTES/SELFTEST 01:28、`geom_probe_plan.md` 01:29。
