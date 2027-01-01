# round11 · v9.5-prov 上机计划（来源归属 + 新鲜度；11 站点两批；60p 主判 + 30p 正对照）

> 2026-12-15｜探针包：`work/s9port/probe/v95prov/`（README/NOTES/SELFTEST 均已备）。
> 纯离线构建完成（未连相机、未安装、未运行 `--apply`、未写 NAND）。本计划只给上机步骤/判读/风险；
> 真机操作按 SOP + 用户授权，异常立即拔电池。

## 0. 目标与当前配置

- **目标**：补 u146 `h1v3_final_scope.md` §3/§5.2 的两个缺口：
  - **A 来源归属**：当前 A 配置下，PD 产品是否**只**由 h1v3 帧（eSM46→T0[46]=10→SDM10）产出；eSM42→SDM18 帧
    （即使 `SDM18+0x8E=1`）是否在 `pblm_pas` f0c/f28 门失败（log 0xAF）、无 `f_entry`。
  - **B 新鲜度**：`0x37DC50` snapshot（PD_CTX+8→P+0xAC）是否推进；`0x37DE44/0x37DEAC` query 是否命中已提交 key/新 AC；
    w20=1（pathA `0x389AD0`）消费的 P+0xAC 是否推进，还是重复旧 payload。
- **真机当前配置（下一轮）**：拔电池冷启动 → G1 桩 → 361 A/B → T0 → A0 → **SDM18+0x8E**（`work/sdm18_8e/build_sdm18_8e.json`）
  → **NOP-1**（`work/nop_37dce8/build_nop_37dce8.json`，`--flags 1`）→ **NOP-2**（`work/nop_dup_38969c/build_nop_dup_38969c.json`，`--flags 1`）
  → 本包批 A → 批 B → 录 60p → 读。
- **探针**：11 站点两批（A=cave+6 归属站；B=5 新鲜度站）；cave **872/872 B**；洞 `0x17800..0x17A00`（58 字段）；
  probe_hash=`7f3f8afed30cc692fe467d3c33e40749af5124ff3a7180e721fc1369f5894e02`；
  cave sha=`bb58c2333cb947548f85b547c46574c809d235f16de08a1c89befe9a390d3a54`。
- **参考读数**（同配置前序，非本探针）：r5/r5r60 `W20A nz=1755/2015`、`gate ent=ext=ret0=1755`、`state18=2015`；
  mini6+NOP2 `P+0xAC 266→349`、`dup=2480/2500`、`W20A nz=1232/2500`；u146：h1v3 占比 ~7.6–10%、E4 f_entry=611/410 pass。

## 1. 站点 / 字段 / 字节 / 哈希速查

| 站点 | file / PA | stock → next（LE） | hook LE | 批次 | 判读用途 |
|---|---|---|---|---|---|
| PB | `0x7f1bb4` / `0x4_1D227BB4` | `ldrb w0,[sp,#0xa7]` `e09f4239` → `0x7f1bb8` | `5343e017` | A | pblm_pas 入口：SDM10/SDM18/other 分类、last SDM、SDM 块（+8A..8E、f0c、o13、f28、o23、o26） |
| PB7 | `0x7f1c2c` / `0x4_1D227C2C` | `ldr x1,[x0,#0x2f0]` `017841f9` → `0x7f1c30` | `4e43e017` | A | log 0xB7（门值均非 0 但失配）计数 + last SDM |
| PBA | `0x7f1c44` / `0x4_1D227C44` | `ldr x1,[x0,#0x2f0]` `017841f9` → `0x7f1c48` | `5243e017` | A | log 0xAF（f0c/o13/f28/o23 有 0）计数 + last SDM + 块 A0/B0（SDM18→f0c=f28=0） |
| PBP | `0x7f1c54` / `0x4_1D227C54` | `stp x22,x23,[sp,#0x18]` `f6df01a9` → `0x7f1c58` | `5c43e017` | A | f0c/f28/out1[3]/out2[3] 门通过计数 + last SDM（期望 SDM10） |
| GW | `0x89b740` / `0x4_1D2D1740` | `mov x0,x25` `e00319aa` → `0x89b744` | `ab9cdd17` | A | g_write：SDM 分类、eSM（`[x19+0xc8]+0x1c`）、块 88/A0、modeobj |
| FE | `0x89e8d8` / `0x4_1D2D48D8` | `add x0,sp,#0x930` `e0c32491` → `0x89e8dc` | `6090dd17` | A | f_entry 调用准备：SDM 分类、eSM、last SDM、modeobj |
| SN | `0x37dc50` / `0x4_1CDB3C50` | `stp x19,x20,[sp,#-0x20]!` `f353bea9` → `0x37dc54` | `9a13f217` | B | snapshot：src8 首/末/changes、dst_ac_changes、src/dst 指针 |
| BD | `0x37d7f4` / `0x4_1CDB37F4` | `str w0,[x21,#0x6c]` `a06e00b9` → `0x37d7f8` | `cb14f217` | B | build key：key 首/末/changes、last P、P+0xAC |
| QR | `0x37de44` / `0x4_1CDB3E44` | `mov x5,#0x96b8` `05d792d2` → `0x37de48` | `4d13f217` | B | query：P key 首/末/changes |
| QH | `0x37deac` / `0x4_1CDB3EAC` | `cmp w1,#0` `3f000071` → `0x37deb0` | `4613f217` | B | query key 命中/valid、slot key、slot AC（`slot+0x627C`） |
| PA | `0x389ad0` / `0x4_1CDBFAD0` | `mov x0,x22` `e00316aa` → `0x389ad4` | `50e4f117` | B | pathA/W20A（w20=1）：P+0xAC 首/末/changes、key_last、last P |

- **洞布局**：`0x17800` 行0 PB；`0x17840` 行1 分支；`0x17880` 行2 GW；`0x178c0` 行3 FE；`0x17900` 行4 SN；`0x17940` 行5 BD；`0x17980` 行6 QR+QH；`0x179c0` 行7 PA。
  完整 58 字段见 `work/s9port/probe/v95prov/build_v95prov.json layout`。
- **批哈希**：
  - 批 A：7 desc（cave+6site）/ NEW=896B `1dc15d2d1a91626dc0fa2592bcae9c27a3bc4f1d6769a37a7bc59a9794d471b0` / DESC=112B `7564b708794b2954aa63c8f6292f365763da62cceb88b711ffc2fa6811027d36`；
  - 批 B：5 desc / NEW=20B `2133dfa924d660ada3e7972c6dc33c1a50fbe9bf4d22d24b1deec8a8801d1b26` / DESC=80B `d06d171a1feb9af42a84d7173b976dba645e08bbfd48dc92ec854ab006008baf`。
- **cave**：`0x2900..0x2C68`（872/872 B，余 0 B；不碰 L96 `0x2C68..0x2E18`）。与 `v95postgate`/`v95mini6`/…/`v94a` 同址互斥，**必须拔电池冷启动**；
  **v93b1/v93b2 hook live 也拒绝**（PB7/FE 与 v93b hook 相邻，残留会双触发）。

## 2. 上机命令（完整序列）

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（清 DRAM cave/hooks/洞；同址 0x2900 旧包 + v93b hook 必须已清）
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin

# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E 0→1（PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8（PA 0x4_1CDB3CE8；60090054→1f2003d5；--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 7) NOP-2 @0x38969C（PA 0x4_1CDBF69C；a0150054→1f2003d5；--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1

# 8) 本包批 A（cave+6 归属站；7 desc；NEW=896B）
cd work/s9port/probe/v95prov
$PY stage_v95prov.py --plan-only
$PY stage_v95prov.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=7；cave=pkg；A 6 站点=pkg；B 5 站点=stock；新洞预读全 0。
# 9) 本包批 B（5 新鲜度站；5 desc；NEW=20B）
$PY stage_v95prov.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=5；A/B 站点均 pkg；cave=pkg。

# 10) 触发完成：电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p；AF-C 不半按 + 目标动 / F1.8 / 10 s → 停止
# 11) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读（洞+cave）
$PY read_v95prov.py --apply --mode 60p --out <workdir>/work/round11/prov_read_60p.json
```

- 说明：`--allow-baseline-mismatch` 因 A+B+T0（无 361 批 D）常 `t0_63=0xFFFF`；批 A 新洞非零默认拒绝，**正常录制不要加 `--allow-stale`**。
- 录后回读建议：NOP-1 `0x4_1CDB3CE8=1f2003d5`、NOP-2 `0x4_1CDBF69C=1f2003d5`、SDM18 `0x4_1EAF99EE=1`；cave `0x4_1CA38900` 起 872B sha `bb58c233…`。

## 3. 判读速查

先看 `read_v95prov.py` 输出的 `conclusion / prov / fresh / codes / reasons / warnings / next`，再看 `analysis`。完整规则见 README §6。

### 3.1 60p 主判

| 输出 | 含义 | 下一步 |
|---|---|---|
| `H1V3_ONLY_FRESH` | 归属 h1v3-only（FE 仅 SDM10、eSM46；PBP pass=SDM10；PBA AF=SDM18 且 f0c=f28=0）；新鲜（SN src8 changes>0、PA AC changes>0、Q key_eq≥0.8 & valid>0） | 进行为/非回归（F1.8 vs F22、AF-C、30p 对照、录制/取景） |
| `H1V3_ONLY_STALE` | 归属 h1v3-only，但 SN 冻结/PA AC 冻结/query key_eq 低 | 查 `0x37DC50` 冷路径/PD_CTX+8 推进/P+0xAC 冻结（mini6 H-B 同型）；不要靠再加 NOP |
| `H2_MIXED_FRESH` / `H2_MIXED_STALE` | `FE_HAS_SDM18` 或 PBP pass last=SDM18（SDM18+0x8E 混入产数） | 按 u146 §2.5 改 D1（`0x3775A0` 4B 状态机开关，SDM18 stock），重跑本探针 |
| `UNKNOWN_PROV_*` | 命中不足/不自洽（pass>0 但 FE=0、last SDM 非预期、分类和>n） | 看 warnings；核对 FE 站点/eSM/modeobj/是否冷启动重装 |
| `NO_PRODUCER_HIT` | PB/GW/FE 全 0 | 查上游/录制姿势/安装/冷启动；先跑 postgate 探针确认 state18/gate |
| `PROBE_BLIND` / `NO_HOOKS_HIT` | cave 未装/旧包；洞全 0 | 核对 stage 回读与冷启动 |

**归属期望（60p 当前 A）**：
- `PB` 入口：SDM18 占多（eSM42/eSM0 帧）、SDM10 约 7.6–10%（eSM46 h1v3）、other 若干；`PBA AF` 大量（SDM18 f0c=f28=0）；
  `PBP pass` 少量且 last SDM=**SDM10**；`PB7` 约 0（mismatch 罕见，若 >0 看 last SDM/告警）；
- `GW`：SDM10/SDM18 混合；`FE`：**仅 SDM10**、eSM=46（或 0），`fe_n_sdm18==0`；
- 期望 `H1V3_ONLY`。**若 `fe_n_sdm18>0` 或 PBP pass last=SDM18 ⇒ `H2_MIXED`（转 D1）。**

**新鲜度期望（60p 当前 A）**：
- `SN`：`snap_n>0`、`src8 changes>0`（PD_CTX+8 推进）、`dst_ac_changes>0`；
- `QR/QH`：`q_n>0`、`key_eq≥0.8`、`valid>0`、`slot AC` 追新（`qh_last_slot_ac` 与 `pa_ac_last`/`snap_src8_last` 对照）；
- `PA`：`pa_n≈1755`（r5 W20A nz 量级）、`pa_ac_changes>0`；若 `pa_ac_changes` 很小且 `ac_same_frac≈100%` ⇒ `PA_AC_FROZEN`（STALE）；
- `BD`：`key` 大幅推进（`bld_key_changes` 高）但 `P+AC` 不动 ⇒ key 新、AC 旧（h2/旧 payload 指向 STALE）；
- 注意：`PA` 在 0x388310 调用前采样；`S+0x78=6` 等门后结果由 v95postgate 覆盖；本包只判归属/新鲜度。

### 3.2 30p 正对照（单独冷启动；**不装 SDM18/NOP-1/NOP-2**；其余 361 A/B+T0+A0 同）

```bash
# 拔电池冷启动 → G1 → 361 A/B → T0 → A0 → 本包批 A → 批 B → 触发 → 电源周期 →
# 普通模式 FULL 16:9 29.97p 录 10 s → 电源周期 → 服务模式
cd work/s9port/probe/v95prov
$PY stage_v95prov.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95prov.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
$PY read_v95prov.py --apply --mode 30p --out <workdir>/work/round11/prov_read_30p.json
```

- 预期：30p FULL 29.97p = eSM34→SDM1（本探针归 `other`）；SDM1 有 PD 参数/+0x8E=1 ⇒ 过 pblm 门、产 f_entry；
  `PB n>0`、`PBA AF=0`、`PBP pass>0`（last SDM=other）、`FE n>0` 且 `fe_n_sdm10≈0/fe_n_sdm18≈0`（other 为主）、`GW n>0`；
  `SN ac_changes>0`、`PA n>0` 且 `pa_ac_changes>0`（r4：P+AC 359→1312）、`key_eq` 高；期望输出 `PD_30P_CONTROL_OK`。
- 若输出 `PD_30P_CONTROL_UNEXPECTED`：先查录制/姿势/安装/冷启动；60p 结论降级。
- 同 boot 先 30p 后 60p 为累计读数；30p/60p 建议各自冷启动重装（批 A/B 均需重装）。

## 4. 风险 / 回滚

1. **cave 0x2900 互斥 + v93b 相邻**：v95postgate/v95mini6/…/v94a live 一律拒绝；v93b1/v93b2 hook live 也拒绝；必须拔电池冷启动。
2. **cave 872/872 B（余 0 B）**：不可再加字段/站点而不腾字节；改后必须重跑 build+4 套离线验收。
3. **相邻站点（PB7/PBA/FE）**：已离线核唯一可达；若上游补丁改动分支结构需重核。
4. **eSM 推导假设**：`u32[[x19+0xc8]+0x1c]` 与 0x83CCF0 同源；运行期看 `gw_esm/fe_esm` 是否 0/34/42/46、`modeobj` 是否合理；
   非预期值先查对象类型（read 告警）。
5. **非原子 RMW/累计计数**：判读看比例/量级；批 A/B 安装触发可能带入少量计数；勿把个位差当因果。
6. **回滚**：拔电池/完全断电冷启动（清 DRAM cave/hooks/洞 + EL3 写桩）；不写 NAND；无旧包 restore。
   异常（黑屏/掉线/USB 超时）立即拔电池；不要留在服务模式读。

## 5. 交付与离线验收

- 包：`work/s9port/probe/v95prov/`（`build_v95prov.py/json/log`、`disasm_v95prov.txt`、cave/payload bin、`stage_v95prov.py`、`read_v95prov.py`、`unicorn_test.py`、`stage_sim_test.py`、`README_v95prov.md`、`NOTES.md`、`SELFTEST_v95prov.txt`）。
- 离线验收：build OK（audit 196 指令 / sp 写 0 / 标志写 0 / clobber live 0 / flags-dead 11/11 / footprint OK）
  + Unicorn 30 + read 17 + stage 25 + stage_sim 33 = **105 PASS / 0 FAIL**。
- 复跑：`cd work/s9port/probe/v95prov && .venv-mac/bin/python build_v95prov.py && ...`（见 README §九）。
