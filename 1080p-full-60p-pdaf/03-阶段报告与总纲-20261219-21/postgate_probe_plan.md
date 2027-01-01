# postgate（v9.5-postgate / v95postgate）上机与判读计划（门后：Q1 0x381D90 / Q2 out+0x80 / Q3 S 字段 / Q4 0x3830A0 / Q5 gate 分支+0x382CF0）

> 2026-12-15｜**离线构建完成，未连相机、未安装、未运行 --apply、未写 NAND**。探针目录 `work/s9port/probe/v95postgate/`；本文是上机命令、判读与风险的单一入口。
> 依据：`postgate_phase.md`（u122，主，§1/§5/§6.2/§6.4）、`r5r60_sdm18_nop_dup.json`（最新真机：`W20A nz=1755/2015`、`GATE ent=ext=ret0=1755`、`ret1=0`、state18=2015/3221、c440=2015）、`mini6_plan.md`/`README_v95mini6.md`（上机 SOP/判读格式）；探针细节见 `work/s9port/probe/v95postgate/README_v95postgate.md`、`NOTES.md`、`SELFTEST_v95postgate.txt`。

## 0. 一页纸结论

- **目标**：在 `SDM18+0x8E=1 + NOP-1@0x37DCE8 + NOP-2@0x38969C` 的 60p 配置下，验证门（`0x388100 ret0=1755`）之后：
  1. **Q1** `0x381D90` 是否被调（P3 n）且 ≈ gate ret0（P2 n / r5 1755）；
  2. **Q2** `out+0x80` 结果码分布：`{0,1}` 主结果路 / `6` 无结果 / 其他；
  3. **Q3** `0x388310` 出口 `S+0x70/74/78/7C/80/B0/9C/6E`、`S+4/12/14`、`ctx+8A/90/94/580/58E/598`、`cam+DDC`（`S+0x70` col<41,row<19,高16=`0x030b`；`S+0x74≠0xFF800000`；`S+0x78∈{0,1}`）；
  4. **Q4** `0x3830A0` 主消费者是否被调（P5 n>0）及其出口字段（P6：`S+0x24/28/2C/30/34/38/3C/40/48/49/4C/50`）；
  5. **Q5** gate 分支（`D+0x56/+0x58/+0x45..`、真 `cam+0xAA0`、`S+0xB8`、`ctx+0x6FE`、`P+0x3188`）；`0x388164/0x3882D0/0x3882E4` 分支计数；`0x387550` 计数（mode1 期望 0）；`0x382CF0` 输出（`0x3894EC` 的 `S+D0/A8/AC/B0/28/D9/DA/DB`）。
- **11 站点 / 两批 A+B**：批 A = `cave` + 7 主站（`0x3884A4` / `0x388130` / `0x381DA8` / `0x3825D0` / `0x3830B4` / `0x3837B0` / `0x3894EC`）；批 B = 4 分支站（`0x388164` / `0x3882D0` / `0x3882E4` / `0x387598`）。**总 desc = 12**；批 A NEW=892 B / 8 desc；批 B NEW=16 B / 4 desc。
- **cave 864 B code / 864 B payload**（limit 872 B，余 8 B；`0x2900..0x2C60`，不碰 L96 `0x2C68`）；洞 `0x17800..0x17A00`（8×64 B；79 字段）。**与 v95mini6/v95mini5/…/v94a 同 cave 0x2900 互斥 ⇒ 必须拔电池冷启动**。
- **取舍**：①`0x388160` 改挂其未跳转落点 `0x388164`（等价计覆盖图进入；避免重定位 `cbz`）；②码3/码4（`0x38828C`/`0x388274`）未挂——r5 `ext=ent=ret0=1755, ret1=0` 已排除，用分支和残差核对；③`0x387598` count-only。
- **离线验收**：build OK + Unicorn **33** + read **19** + stage offline **25** + stage_sim **33** = **110 PASS / 0 FAIL**（`SELFTEST_v95postgate.txt`）。
- **当前期望（60p）**：`P2≈P3≈P4≈1755`；`P4 out+0x80 main01` 占多 → `S+0x70/74/78` 有效 → `P5>0`、`P6>0` 且 `S+0x30/34/3C/40/50` 有值；`0x387550=0`；若 `cam+0xAA0==8` 则 `skip` 主导、`cov/empty≈0`。**30p 正对照**：`P2≈P3≈P4≈544`、`P5>0`、`S+0x70/74` 非哨兵、`S+0x78∈{0,1}`、`read` 输出 `PD_CONSUMED + 30P_CONTROL_OK`。

## 1. 版本 / 哈希 / 字节（v9.5-postgate）

| 项 | 值 |
|---|---|
| version / rev | `v9.5-postgate` / `v95postgate` |
| probe_hash | `d77d02fff4b451b3fad1546d6e06772e3806db0b5679302f954b3257e79781c6` |
| cave code / payload sha256 | `43622b6f6d790113c7f08b7dc5b7c5edcada8276af8dd233b5fe9d4bdfdc1bd9`（864 B）/ 同（864 B，pad 0） |
| 批 A NEW / DESC / EXP sha256 | `f89a19ad1bb64d1d799831b2a195e1206cf14d6efe2bf6fedf4d5e35d11a4e8a`（892 B）/ `03feeebc3a6f42d638f06d0f157699c404ab3aaefbd53ad8ca2bffdcf96366b1`（128 B）/ `7ae2d18f2b8fb3aeda4b5884f90def34d109efa26f3b4af1dae70dc6948185b3` |
| 批 B NEW / DESC / EXP sha256 | `7e509a6aab50309ff158964b9c77e92cf526fa9a724cfa0fc9d1eac9ac55583f`（16 B）/ `4fbed85a315c86780f16db44321183ededd25743403b7b0870d38d812ee6cdb2`（64 B）/ `f946cd345129f76687ac459ebcbabc0f6db5025086e20d87afb4780ed6121f31` |
| cave / 洞 | `0x2900..0x2C60`（864 B；limit 872 B，余 8 B；不碰 `0x2C68` 起 L96）；洞 `0x17800..0x17A00`（8×64 B；79 字段） |
| 批次 | 批 A：8 desc（cave+7 site）/ NEW=892 B / DESC=128 B；批 B：4 desc（4 site，无 cave）/ NEW=16 B / DESC=64 B；总 12 desc |
| 审计 | 194 body 指令；sp 写 0；标志写 0；site clobber live 0；flags-dead 11/11；洞足迹 8 行全部 `dc civac`+`dsb ish` |
| 离线验收 | Unicorn 33 + read 19 + stage offline 25 + stage_sim 33 = **110 PASS / 0 FAIL** |

## 2. 11 站点与关键字段（file → VA=file+`0x1_1CA36000` → PA=VA+`0x3_00000000`）

| # | 站点/file | PA | stock → next | hook word（LE） | 批次 | 采什么 / 用途 |
|---|---|---|---|---|---|---|
| P1 | `0x3884A4` | `0x4_1CDBE4A4` | `ldr x24,[sp,#0x28]` → `0x3884A8` | `0x17f1e917`（`17e9f117`） | A | 0x388310 出口 last pack：`S+4/6E/70/74/78/7C/80/9C/B0`、`S+12/14`、`ctx+8A/90/94/580/58E/598`、`cam+DDC` |
| P2 | `0x388130` | `0x4_1CDBE130` | `ldrb w8,[x20,#0x56]` → `0x388134` | `0x17f1ea1b`（`1beaf117`） | A | gate 入口采样：`D+56/58/45..`、真 `cam+AA0`、`S+B8/88/94/9C`、`ctx+6FE`、`P+3188` |
| P3 | `0x381DA8` | `0x4_1CDB7DA8` | `mov x27,x1` → `0x381DAC` | `0x17f2031d`（`1d03f217`） | A | 0x381D90 入口 count + slot 非空 + last slot/P（Q1） |
| P4 | `0x3825D0` | `0x4_1CDB85D0` | `str w3,[x28,#0x80]` → `0x3825D4` | `0x17f20123`（`2301f217`） | A | 0x381D90 出口：`out+0x80` 直方图 main01/six/other + `out+84/86/74/78/7C/7E/7F/0/4`（Q2） |
| P5 | `0x3830B4` | `0x4_1CDB90B4` | `mov x21,x0` → `0x3830B8` | `0x17f1fe8b`（`8bfef117`） | A | 0x3830A0 入口 count + last P/`S98/B0/D0/BC/6D`（Q4） |
| P6 | `0x3837B0` | `0x4_1CDB97B0` | `ldr x30,[sp,#0x50]` → `0x3837B4` | `0x17f1fce0`（`e0fcf117`） | A | 0x3830A0 主出口：`S+24/28/2C/30/34/38/3C/40/48/49/4C/50`（Q4） |
| P7 | `0x3894EC` | `0x4_1CDBF4EC` | `add x1,sp,#0x68` → `0x3894F0` | `0x17f1e5a6`（`a6e5f117`） | A | 0x382CF0 返回：`S+D0/A8/AC/B0/28/D9/DA/DB`（Q5） |
| B1 | `0x388164` | `0x4_1CDBE164` | `mov x0,#0x3188` → `0x388168` | `0x17f1ea9b`（`9beaf117`） | B | 覆盖图进入（`0x388160 cbz w8` 未跳转落点；`w8!=0` 才到）count |
| B2 | `0x3882D0` | `0x4_1CDBE2D0` | `cmp w1,#1` → `0x3882D4` | `0x17f1ea49`（`49eaf117`） | B | 录制/mode6/shape 特殊跳过覆盖图分支 count（exit 重放 cmp 保 NZCV） |
| B3 | `0x3882E4` | `0x4_1CDBE2E4` | `mov w0,#0` → `0x3882E8` | `0x17f1ea4d`（`4deaf117`） | B | count==0 空过分支 count |
| B4 | `0x387598` | `0x4_1CDBD598` | `ldr w4,[x7,#0x58]` → `0x38759C` | `0x17f1eda9`（`a9edf117`） | B | 0x387550 入口 count（mode1 期望 0） |

- 洞布局（8 行 ×64 B；79 字段）见 `README_v95postgate.md §三` 或 `build_v95postgate.json layout`。
- 判读关键：P2 n（gate 入口，本地参考）/ P3 n（0x381D90 入口）/ P4 n（出口）/ P4 `out80_main01`、`six`、`other` / P1 last pack / P5 n / P6 n 与字段 / P7 D9/DA/DB / 分支 cov/skip/empty + r550。

## 3. 上机命令（冷启动；两批；每批一次 ARM→快门；不写 NAND；禁 PLAY+半快门；异常拔电池）

> **顺序总览（60p 主流程）**：拔电池冷启动 → G1 装 EL3 写桩 → 361 A/B → T0 → A0 → **SDM18+0x8E** → **NOP-1@0x37DCE8（`--flags 1`）** → **NOP-2@0x38969C（`--flags 1`）** → **本包批 A** → **本包批 B** → 触发完成 → 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p 录 10 s → 电源周期 → 服务模式 → 读（洞+cave）。
> 每个 `--apply` 包：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同一 boot 内完成；拔电池会清 DRAM/写桩/洞，必须重做。
> 批 A/B 各一次 ARM→快门；**两次都 DONE 后再录**。批 B 前洞可能已有批 A 触发产生的少量计数（read 为累计；主判据看量级/比例）；严格干净要求按 SOP 处理（见 §5 风险 9）。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（清 DRAM cave/hooks/洞；与 v95mini6 等旧包同址 0x2900 互斥，必须冷启动）
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin

# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E 0→1（1 desc/1B；PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8（PA 0x4_1CDB3CE8；60090054→1f2003d5；--flags 1 → ic ialluis）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 7) NOP-2 @0x38969C（PA 0x4_1CDBF69C；a0150054→1f2003d5；--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1

# 8) 本包批 A（cave+7 主站；8 desc；NEW=892B；cave=864B）
cd work/s9port/probe/v95postgate
$PY stage_v95postgate.py --plan-only
$PY stage_v95postgate.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=8；cave=pkg；A 7 站点=pkg；B 4 站点=stock；新洞预读全 0。
# 9) 本包批 B（4 分支站；4 desc；NEW=16B；依赖批 A cave/站点已装）
$PY stage_v95postgate.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=4；A/B 站点均 pkg；cave=pkg。
#   说明：A+B+T0（无 361 批 D）常 t0_63=0xFFFF ⇒ 需 --allow-baseline-mismatch；
#         批 A 若新洞非零默认拒绝；--allow-stale 仅安装验证用，正常录制不要加。

# 10) 触发完成：电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p
#     AF-C 不半按 + 目标动 / F1.8 / 10 s（与 r5/mini6 同姿势）→ 停止
# 11) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读（洞 + cave；默认不读静态锚点）
$PY read_v95postgate.py --apply --mode 60p --out <workdir>/work/round11/postgate_read_60p.json
```

- **装 NOP/录后建议顺带读回**：NOP-1 `0x4_1CDB3CE8=1f2003d5`、NOP-2 `0x4_1CDBF69C=1f2003d5`、SDM18 `0x4_1EAF99EE=1`；本包 cave `0x4_1CA38900` 起 864 B = 本包；站点 hook 字见 §2。
- **可选锚点**：`read_v95postgate.py --apply --mode 60p --anchors ...` 额外只读 `S/D/ctx/cam` 固定 PA 作旁证；默认不读（主判据全在洞内）。
- **30p 正对照（单独冷启动；不装 SDM18/NOP-1/NOP-2；其余 361 A/B+T0+A0 同）**：
```bash
# 拔电池冷启动 → G1 → 361 A/B → T0 → A0 → 本包批 A → 批 B → 触发 → 电源周期 → 普通模式 FULL 16:9 29.97p 录 10 s → 电源周期 → 服务模式
cd work/s9port/probe/v95postgate
$PY stage_v95postgate.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95postgate.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
$PY read_v95postgate.py --apply --mode 30p --out <workdir>/work/round11/postgate_read_30p.json
```
- 同 boot 先 30p 后 60p 为累计读数；30p/60p 建议各自冷启动重装（批 A/B 均重装）。回滚：**拔电池/完全断电冷启动**；不写 NAND/loader1/program#0/compress_pr；无旧包 restore；异常立即拔电池。

## 4. 判读树（`read_v95postgate.py`；u122 §5/§6.4）

先看 `verdict.conclusion / codes / reasons / warnings / hypotheses / next`，再看 `analysis.p1..p7 / branches / bar`；`--mode 60p` 主判，`--mode 30p` 正对照。

1. **探针有效性**：`cave.installed=false` → `PROBE_BLIND`；洞全 0 → `NO_HOOKS_HIT`；`P2 n=0` → `GATE_NOT_REACHED`（门后无对象，先查上游/r5）；`P3=0` 而 `P2>0` → `POSTGATE_NOT_CALLED`。
2. **Q1**：`P3 n>0` → `Q1_381D90_CALLED`；`P3≈P2 (±3%)` 且 `P4≈P3` → `Q1_381D90_COUNT_MATCH`（60p 对号 r5 `1755`；30p 对号 `544`）。
3. **Q2**：`P4 out80 main01/six/other`；`main01_frac≥0.5` → `Q2_OUT80_MAIN01_DOM`；`six_frac≥0.5` → `Q2_OUT80_SIX_DOM`；`other>0` → `Q2_OUT80_OTHER_SEEN`；同时看 `out84/85/86/74/78/7C/0/4`。
4. **Q3**：`S+0x70 valid`（col<41,row<19,高16=0x030b，非 0x030B1329 哨兵）、`S+0x74≠0xFF800000`、`S+0x78∈{0,1}`、`S+0x7C<D+0x56`、`S+4/S+B0≠0`、`ctx` 有更新、`cam+DDC`；`Q3_PD_RESULT_VALID` 需要 `out80 main01>0` 且末次出口字段有效。
5. **Q4**：`P5 n>0` → `Q4_3830A0_CALLED`；`P6 n>0` 且出口字段非 0 → `Q4_EXIT_FIELDS_PRESENT`。`P5=0` 时查：`S+0x98` 是否∈{3,4}（`w21=T[98].b6`；r5 W20A 采样 S98=2）、`out+0x80/S+0x78=6`（w21 清 0）、`S+0x6D`、录/非录分支（`S+B8==6`/`cam+0xAA0==8`/`0x3841F0`）。
6. **Q5**：分支 `cov/skip/empty` 主导（`cam+0xAA0==8` 预期 `skip` 主导；`B8=1` 且 cam≠8 预期 `cov/empty`）；`Q5_BRANCH_SUM_OK`；`r550=0` → `Q5_R550_ZERO`（mode1 期望；P2 `S+0x88=0x101`/`S+0x94=-1` 应跳过）；P2 真 `cam+0xAA0`/`D+56/58/45`；P7 `S+D9/DA/DB`。
7. **结论**：`PD_CONSUMED`（Q1 匹配 + main01>0 + S70/74/78 有效 + P5/P6>0 且出口字段有值）；`PD_RESULT_NO_CONSUMER`（结果有效但 0x3830A0 未调）；`POSTGATE_RESULT_NONE`（out+0x80 无 0/1）；`POSTGATE_PARTIAL`；`POSTGATE_NOT_CALLED`；`GATE_NOT_REACHED`；`UNRESOLVED`。
8. **30p 正对照**：期望 `P2≈P3≈P4≈544`、`P5>0`、`S+0x70/74` 非哨兵、`S+0x78∈{0,1}`、`0x387550=0`；read 输出 `PD_CONSUMED + 30P_CONTROL_OK`；不满足 → `30P_CONTROL_UNEXPECTED`，60p 结论降级。
9. **“AF 真用了 PD 相位”**：门后证据链 = `PD_CONSUMED + Q3_PD_RESULT_VALID + Q4_EXIT_FIELDS_PRESENT + Q5_R550_ZERO + Q5_BRANCH_SUM_OK + 0x382CF0 D9/DA/DB 有效`；**最终还需行为侧**：F1.8 正/收光圈负对照（`S+0x9C=2`、`ret1>0`）、AF-C 追焦/镜头实际移动、30p 正对照、60p 文件/取景非回归（u122 §5 D1–D5）。

### 4.1 参考读数（对号）
- r5 60p（SDM18+NOP1+NOP2，最新）：`W20A nz=1755/2015`、`gate ent=ext=ret0=1755`、`ret1=0`、`state18=2015/3221`、`c440=2015`。
- 30p（r4/u122）：`gate ent=ext=ret0=544`、`W20A nz=544`、`S390 ent=553`、`state18=530` 级。
- 本包期望（60p）：`P2≈P3≈P4≈1755`；若 `P2≈P3≈P4` 但 `six` 主导 → 查 `0x381D90` 输入/格数据/槽；若 `main01` 多但 `P5=0` → 查 `S+98/w21/S+78`；若 `P5>0, P6>0` 且字段有值 → 主消费者消费成立。

## 5. 风险 / 回滚 / 判读注意

1. **cave 0x2900 互斥**：v95mini6/v95mini5/v95mini4/v95mini3/v95mini/r6b/r6a/r5/r4/v94a live 一律拒绝；必须拔电池冷启动。批 A/B 共用同 cave（同 boot 先 A 后 B；批 B 需批 A 已装）。
2. **cave 864/872 B（余 8 B）**：后续加字段/加站需先腾字节。
3. **B1 是 0x388164 而非 0x388160**：计覆盖图进入（`w8!=0`）；`w8==0` 空过由 B3 计；语义覆盖 0x388160 两结果。
4. **码3/码4 未挂**：依赖 r5 `ext=ent, ret1=0`；若本轮上游变化导致 ret1>0，分支和残差会增大并给 `Q5_BRANCH_SUM_MISMATCH` warning，下一包补 0x38828C/0x388274。
5. **P6 只覆盖主 epilogue 0x3837B0**：冷出口 0x383B6C 不计；`P5_n-P6_n` 可看冷出口量。
6. **last 值 vs bulk**：P1/P2/P5/P6 last 为末次采样；bulk 看 P4 直方图与计数。末次落在 6/错误路时 P1 哨兵但 main01>0 → `POSTGATE_PARTIAL`/warning，不误判 `PD_CONSUMED`。
7. **P2 `D+0x56/+0x58` raw 块**：自 `D+0x54` 起 8 B；read 按字节2/字+4 拆；`D+0x54/55` 不影响。
8. **非原子 RMW / 累计**：`ldr/add/str` 计数高频可能丢个位；批 A 触发/前置短录可能带入少量累计；`--allow-stale` 会混入旧洞；判读用比例/量级。
9. **干净同一次录制**：批 A 装完有一次 ARM→快门触发；批 B 装完再一次；若要求批 A 计数不含触发时刻，按 SOP 在批 B 安装后先记录/或冷启动后仅装 B 不可能（B 依赖 A cave），因此接受“触发时刻+A/B 后录制”的累计；主判据看 `≈1755` 与比例，必要时人工核对触发拍数。
10. **P7 是 gate 前**：`0x382CF0` 由 `0x3894E8`（gate 之前）调用；P7 n 是 0x389390 早期调用数，不是 gate ret0；`S+D9/DA/DB` 是 gate 前状态机输出，DB 由 0x3830A0 消费。
11. **30p/60p 对照**：30p 必须单独冷启动且不装 SDM18/NOP；不满足 `30P_CONTROL_OK` 先查录制/安装/姿势，60p 结论降级。
12. **治理**：离线构建；未连相机、未运行 `--apply`、未写 NAND；真机操作按 SOP + 用户授权；异常（黑屏/掉线/USB 超时）立即拔电池。

## 6. 交付与复跑

- 探针：`work/s9port/probe/v95postgate/`（build/stage/read/unicorn/stage_sim/README/NOTES/SELFTEST + 样例洞/读数）。
- 本文件：`work/round11/postgate_probe_plan.md`。
- 离线复跑：
```bash
cd work/s9port/probe/v95postgate
../../../../.venv-mac/bin/python build_v95postgate.py
../../../../.venv-mac/bin/python unicorn_test.py
../../../../.venv-mac/bin/python read_v95postgate.py --self-test
../../../../.venv-mac/bin/python stage_v95postgate.py --offline-final
../../../../.venv-mac/bin/python stage_sim_test.py
```
- 验收：**110 PASS / 0 FAIL**（`SELFTEST_v95postgate.txt`：Unicorn 33 + read 19 + stage offline 25 + stage_sim 33；+ build OK）。

*本文件只写 `work/round11/postgate_probe_plan.md`；未改其它已有文件/目录（仅新建 `work/s9port/probe/v95postgate/` 与本文）。*
