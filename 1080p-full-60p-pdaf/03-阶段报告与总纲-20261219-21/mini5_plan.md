# mini5（v9.5-mini5 / v95mini5）上机与判读计划（H3 同键遮蔽 vs H5 P_obj 键漂移）

> 2026-12-15｜**离线构建完成，未连相机、未安装、未写 NAND**。探针目录 `work/s9port/probe/v95mini5/`；本文是上机命令、判读与风险的单一入口。
> 依据：`h3_shadow_60p.md`（u139，主）、`mini4_read_60p.json`、`mini4_read_30p.json`、`mini4_plan.md`、`pring_60p.md`(u136)、`p_and_98.md`(u109)、`443` §119.24/§119.28/§119.45；探针细节见 `work/s9port/probe/v95mini5/README_v95mini5.md`、`NOTES.md`、`SELFTEST_v95mini5.txt`。

## 0. 一页纸结论

- 目标：60p（**SDM18+0x8E=1**）下 `0x37DE40(P_obj)` 首匹配 `byte0=0` 返 0 的未决二选一：
  - **H3 同键遮蔽**：commit 之后又 push 了同键新槽（`byte0=0`），环里存在**更早的同键有效槽**；`0x37DE40` 首匹配即返 0。
  - **H5 P_obj 键漂移**：`0x37D5C0` 的 `0x37D7F4` 重建了 P_obj 的 arr2 槽 `+0x6C`，AC 不变而键变化 → snapshot/commit/query 的 `key` 与 `snap_key` 不一致。
- 6 站点、单批 7 desc（cave + 6 site）、cave **868 B code / 872 B payload**（limit 872 B，0 余量）、洞 `0x17800..0x17A00`（行 0..5，行 6..7 保留 0）、NEW=896 B、DESC=112 B、probe_hash `c4e94839…29991d`。
- 站点（全在代码页 `0x11CDB3000`）：**M1 `0x37D7F4`**（建槽键写：live P_obj 重建/key_changed/same_as_prev/last_head+slot_idx）、**M2 `0x37D9E0`**（prep 入口，替 `0x37D9F0` 免 BL 重放）、**M3 `0x37DC50`**（快照 + 最近快照记录）、**M4 `0x37DCD0`**（commit：key_eq_snap/pobj_eq_snapdst/att/dedup_skip）、**M5 `0x37DE44`**（查询：key_eq_snap/pobj_eq_snapdst + last）、**M6 `0x37DEB0`**（匹配结果 + **other_valid** 同键多重性扫描）。
- 修 u139 §1.2 的 S3 盲区：**删掉 self 矛盾的 16-key 环/keyring**；改用 M1 的 `same_as_prev/key_changed/live_pobj_rebuild/last_head+slot_idx` + **read 服务模式直读硬件 16 槽环**（`0x4_0FD61E18+i*0x96B8` 的 byte0/+1/+4/+0x61CC，head `0x4_15C8898C`，按硬件 head 索引）→ 直接看同键多槽/哪槽 valid。
- 判读速查：**M6 `other_valid>0` 或环 H3 结构 → H3**；**M1 `key_changed>0` 或 M4/M5 `key_neq_snap` 高且 M6 other_valid=0/环无 H3 → H5**；两者并存 → `H3_H5_MIXED`。
- 离线验收：build OK + Unicorn **35** + read self-test **29** + stage offline **21** + stage_sim **26** = **111 PASS / 0 FAIL**（`SELFTEST_v95mini5.txt`）。
- 未采/待补（r6C）：`0x37DED0` 第二查环、`0x37D5C0`/`0x27F730`、`0x37DDF8`（ok 推导）、Punit[8]/`P+0xA0`。

## 1. 版本 / 哈希 / 字节（v9.5-mini5）

| 项 | 值 |
|---|---|
| version / rev | `v9.5-mini5` / `v95mini5` |
| probe_hash | `c4e948392ef1670ac31c1cc3849b9212ba12c78d73580fcfb687b4ed2429991d` |
| cave code / payload sha256 | `a84a71d51e205f84e7c0da3a87906280a0789621e408701b5e6b4602be2811e8`（868 B）/ `54b1e8b6919676c0610c6ef7ae2ac4b57105291576c11aa8beb8f502d3be3063`（872 B，pad 4） |
| NEW / DESC / EXP_STOCK sha256 | `d03a50d1365cd13434c71a57a2a3d4e4ff039fd9db317d9646a3c5dd64608c23` / `9f848aa56295ead60087f10722d0217d6db2d2bfc5331ca603416e22e0f1c4af` / `3be0bd013cfc78cf0dda965e344c0267240233e56bc3266a903c89684c1c12e6` |
| cave / 洞 | `0x2900..0x2C68`（868 B code / 872 B payload；limit 872 B）；洞 `0x17800..0x17A00`（行 0..5 使用，行 6..7 保留 0） |
| 批次 | 单批 A：7 desc（cave + 6 site）/ NEW=896 B / DESC=112 B |
| 审计 | 205 body 指令；sp 写 0；标志写 0；site clobber live 0；flags-dead 6/6；洞足迹行 0..5 全部 `dc civac`+`dsb ish` |
| Unicorn / read / stage offline / stage_sim | **35 / 29 / 21 / 26** = **111 PASS / 0 FAIL** |

## 2. 6 站点与字段（file → VA=file+0x1_1CA36000 → PA=VA+0x3_00000000）

| # | 站点/file | PA | stock → next | hook word（LE） | 关键字段 | 用途 |
|---|---|---|---|---|---|---|
| **M1** | `0x37D7F4` | `0x4_1CDB37F4` | `str w0,[x21,#0x6c]` → `0x37D7F8` | `0x17f21443`（`4314f217`） | `build_n`；`live_pobj_rebuild_n`（x21==Punit[0]）；`key_changed_n`（live 且 old≠new）；`same_as_prev_n`；last new_key/head/slot_idx | **H5 直接点**；`same_as_prev` 替代旧 keyring；硬件 head 索引 |
| **M2** | `0x37D9E0` | `0x4_1CDB39E0` | `stp x19,x30,[sp,#-0x10]!` → `0x37D9E4` | `0x17f213ec`（`ec13f217`） | `prep_n`；`key_eq_snap_n`；last key,slot | prep→snapshot 键漂移前置；替 `0x37D9F0` 免 BL 重放 |
| **M3** | `0x37DC50` | `0x4_1CDB3C50` | `stp x19,x20,[sp,#-0x20]!` → `0x37DC54` | `0x17f21368`（`6813f217`） | `snap_n`；src8 changes/same/last；**最近快照记录 rec_ac/rec_key/rec_dst/rec_src** | 30p 控制 + snap 键基准 |
| **M4** | `0x37DCD0` | `0x4_1CDB3CD0` | `cbz x0,0x37DE14` → `0x37DCD4` | `0x17f21362`（`6213f217`） | `call/att/dedup_skip`；`key_eq_snap`；`pobj_eq_snapdst`；last P_obj/P+AC/P+6C | commit 键 vs snap_key；`pzero=call−att`、`pass≈ok=att−dedup_skip` 推导 |
| **M5** | `0x37DE44` | `0x4_1CDB3E44` | `mov x5,#0x96b8` → `0x37DE48` | `0x17f2132d`（`2d13f217`） | `n`；`key_eq_snap`；`pobj_eq_snapdst`；last key/P+AC/dedup/cam CC0,CC4,CDD/head/P_obj | 查询键 vs snap_key；`key_neq=n−eq`；lag 由 read 算 |
| **M6** | `0x37DEB0` | `0x4_1CDB3EB0` | `csel x0,x0,xzr,ne` → `0x37DEB4` | `0x17f2133b`（`3b13f217`） | `hit/invalid`；**`other_valid_n`**；last slot/key/head/slot0 | **H3 决定性**：首匹配 invalid 时存在更早同键有效槽；`valid=hit−invalid`、`miss=m5_n−hit` |

- **M1** 用页 2 字面量（`0x11CDAF000+0x370` → Punit 指针 `0x1_15C21A70`，只读）读 `Punit[0]`；`key_changed_n` 只计 live P_obj 重建时的 old≠new（非 live 槽旋转换键属正常）。
- **M6** 仅首匹配 `invalid(w1==0)` 时回扫 16 槽；首匹配槽自身 `byte0=0` 不会计入 other_valid；body 末尾重放 `cmp w1,#0`（audit 校验），exit `csel`。Unicorn 测 head=0 回绕。
- **M4** 双出口：`b 0x37DE14`（P==0→ret 0）/ `b 0x37DCD4`（P!=0）。
- 洞字段 45 个（完整见 `build_v95mini5.json layout`）：行0 M1（7）、行1 M2（4）、行2 M3（8）、行3 M4（8）、行4 M5（11）、行5 M6（7）；行6–7 保留 0。

## 3. 判读树（`read_v95mini5.py`；u139 §7.4 + M6 + 环直读）

先看 `verdict.conclusion/codes/reasons/warnings`；再看 `analysis.m1..m6` 与 `ring`；最后按 `verdict.next` 走。

1. **H3 强证据**：`M6 other_valid_n > 0`（首匹配 invalid 时存在更早同键有效槽）**或** 环直读 `h3_pattern_n > 0`（按硬件 head 回扫，某 key 首匹配 b0=0 且更早同键槽 b0=1）。
   - 判读：`H3_SAME_KEY_SHADOW`（+`INVALID_HIGH`、`OTHER_VALID_PRESENT`、`RING_SAME_KEY_VALID`、`KEY_EQ_SNAP_HIGH`）；H3 supported / H5 contradicted。
   - 下一步：修法方向 ③（`0x37DE40` 跳过 `byte0==0` 继续回扫同键槽；**`0x37DED0` 同改**）或 commit 的 dedup 键含 key/禁止同 AC 内同键重推；先看环 `dup_keys` / `other_valid` 比例确认旧有效槽 payload 年龄（旧槽可能是旧帧）。
2. **H5 强证据**：`M1 key_changed_n > 0` **或** `M4 key_neq_snap_frac ≥ 0.5` **或** `M5 key_neq_snap_frac ≥ 0.5`；`M6 other_valid=0`/环无 H3 结构。
   - 判读：`H5_POBJ_KEY_DRIFT`（+`LIVE_KEY_CHANGED`、`KEY_NEQ_SNAP_HIGH`、`OTHER_VALID_ABSENT`、`RING_NO_SAME_KEY_VALID`）；H5 supported / H3 contradicted。
   - 下一步：修法方向 ②/②'（commit dedup 键含 key / 建槽不覆盖 live P_obj 键 / 快照另存稳定 key）；③ 对 H5 无效。用 M1 live_rebuild/key_changed + M4/M5 key_neq 定量。
3. **两者并存**：`H3_H5_MIXED`（H3 与 H5 均 supported/likely）；先做 ②/②' 再评估 ③；按 `other_valid/live_key_changed` 比例分配。
4. **key_eq 高 + invalid 高 + other_valid=0**：`UNRESOLVED + COMMIT_MISS_NO_OTHER_VALID`；查 commit scan miss/其他门（M4 `pass` vs `snap`、`dedup_skip`；若 `pass>snap` 或 `OK_DERIVED_MISMATCH`，需 r6C 挂 `0x37DDF8`）。
5. **`NO_FAILURE_OBSERVED`**：`valid_high`、无 invalid/H5/H3 证据；30p 正对照应落这里。
6. 其它 → `UNRESOLVED`（打印全部原始计数）。

**重要边界**：
- `pobj_eq_snapdst` 比例低 → `SAME_DST_LOW`：M4/M5 的 `key_eq_snap` 是跨槽比较（P_obj 与最近快照 dst 不是同一 arr2 槽），结论降级为 likely/需结合 M1/M6/环。
- `M1 build_n=0`（`0x37D7F4` 仅 `cam+0xCDC!=0` 路径执行）→ `M1_BUILD_LOW` + warning；此时 H5 仍可由 M4/M5 `key_neq_snap` 判，**不要仅因 M1=0 排除 H5**。
- ok 为推导（`pass=att−dedup_skip`），与 `snap_n` 交叉核对（mini4 两模式 ok=pass=snap）；差异大 → `OK_DERIVED_MISMATCH`，pass 不能当 ok。
- 环 head 与 M5 last_head 不同是采样时刻不同/环已推进，仅提示；`by_key.found=False` 说明查询键已被 >16 push 覆盖，此时以 M6/其他 key 为准。

### 3.1 30p 正对照预期（361+T0+A0，**不装 SDM18**；FULL 16:9 29.97p 10 s，AF-C 不半按 + 目标动/F1.8）
- mini4 30p 实测：`s1_n=563、hit=563、valid=563、invalid=0、miss=0、att=2058、dedup_skip=658(32.0%)、ok=pass=snap=1400、src8 changes=1399`。
- read 预期：`NO_FAILURE_OBSERVED` + `30P_CONTROL_OK` + `KEY_EQ_SNAP_HIGH` + `SAME_DST_HIGH` + `OTHER_VALID_ABSENT`（带环再加 `RING_NO_SAME_KEY_VALID`、`RING_HEAD_EQ_M5`）；H3/H5 均 contradicted。
- `30P_CONTROL_OK` 判据：`n 50..2000`、`hit>0`、`valid≥90% hit`、`invalid≤10% hit`、`miss≤10% n`、`snap>0`、`att>0`、`pass>0`、`|pass−snap|≤max(5,10%)`。
- 不满足 → `30P_CONTROL_UNEXPECTED`：先查录制/安装/姿势，60p 结论降级。

### 3.2 60p（SDM18+0x8E=1）预期
- mini4 60p 参考：`s1_n=994、hit=870、valid=7、invalid=863、miss=124、att=2268、dedup_skip=1732(76.4%)、ok=snap=536、src8 1→537`。
- **H3**：M6 `invalid≈863、other_valid>0`；M4/M5 `key_eq_snap` 高（≈>90%）；M1 live=0；环 `dup_keys` 含查询键且首匹配 b0=0、other_valid 非空 → `H3_SAME_KEY_SHADOW`。
- **H5**：M1 `live_pobj_rebuild_n>0` 且 `key_changed_n>0`；M4/M5 `key_neq_snap` 高；M6 `other_valid=0`；环无同键重复 → `H5_POBJ_KEY_DRIFT`。
- 若 `M1 build_n=0`：看 M4/M5 `key_neq_snap` 与 M6/环；若 `neq_snap` 高且 other_valid=0 → H5；若 `neq_snap` 低且 other_valid>0 → H3；若 key 全等 snap 但 invalid 高且 other_valid=0 → `UNRESOLVED + COMMIT_MISS_NO_OTHER_VALID`（r6C 挂 `0x37DDF8`/`0x37DED0`）。

## 4. 上机命令（60p 主流程；冷启动；单批；不写 NAND；禁 PLAY+半快门；异常拔电池）

> 顺序：**拔电池冷启动 → G1 装桩 → 361 A/B → T0 → A0 → SDM18+0x8E → mini5 单批 → 触发 mini5 → 电源周期（不拔电池）→ 录 60p → 电源周期 → 服务模式 → 读（洞+cave+16 槽环+锚点）**。
> 每个 `--apply` 包：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；361/T0/A0/SDM18/探针写在同一 boot 内完成（拔电池会清 DRAM/写桩，必须重做）。
> mini5 单批 NEW=896 B / 7 desc（> SOP 512 B 建议；mini3 880B/mini4 840B 已验证可行）；小包、一次 ARM→快门、回读校验、读 DONE 再电源周期。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（v95mini4 同址，必须冷启动）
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

# 6) mini5 单批（cave+6site，7 desc；cave=872B；NEW=896B）
cd work/s9port/probe/v95mini5
$PY stage_v95mini5.py --plan-only
$PY stage_v95mini5.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   注：A+B+T0（无 361 批 D）通常 t0_63=0xFFFF ⇒ 必须 --allow-baseline-mismatch；
#       若已装到 t0_63=10 可去掉；--allow-stale 仅安装验证用，正常录制不要加。
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=7；cave=pkg；m1..m6 全 pkg；新洞预读全 0。

# 7) 触发 mini5 后：电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p
#    AF-C 不半按 + 目标动 / F1.8 / 10 s（与 r5/r6B/mini4 同姿势）→ 停止
# 8) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读
$PY read_v95mini5.py --apply --mode 60p --out <workdir>/work/round11/mini5_read_60p.json
```

### 30p 正对照（单独一次冷启动；**不装 SDM18**）
```bash
# 拔电池冷启动 → 1) G1 → 2) 361 A/B → 3) T0 → 4) A0（不做 5 SDM18）
# → 6) mini5 stage/ARM/快门（同 60p）→ 电源周期 → 普通模式 FULL 16:9 29.97p 录 10 s
# → 电源周期 → 服务模式 →
cd work/s9port/probe/v95mini5
$PY read_v95mini5.py --apply --mode 30p --out <workdir>/work/round11/mini5_read_30p.json
```
- 同 boot 先 30p 后 60p（不推荐）：60p 为累计；read 不做自动相减，请各自冷启动或手工相减。
- 环直读失败/超时：read 给 WARN 并按洞判读；可加 `--no-ring` 重试（洞/cave 仍读）。`--raw` 离线复读可用 `--ring-file`。
- 回滚：**拔电池/完全断电冷启动**；不写 NAND/loader1/program#0/compress_pr；无旧包 restore。异常（黑屏/掉线/USB 超时）立即拔电池。

## 5. 风险 / 回滚 / 判读注意

1. **同 cave 0x2900 互斥**：v95mini4/v95mini3/v95mini/r6b/r6a/r5/r4/v94a live 一律拒绝；必须拔电池冷启动。v95mini4 与本包在 `0x37DC50/0x37DCD0/0x37DE44/0x37DEB0` 同址，旧包 live 尤其必须冷启动。
2. **cave 872 B 满额**：code 868 + pad 4 = 872；末字节到 `0x2C67`，不碰 L96 `0x2C68`。后续加站/加字段必须先腾字节。
3. **NEW=896 B / 7 desc**：超 SOP 512 B 建议；按小包、一次 ARM→快门、回读校验、读 DONE 再电源周期。
4. **M1 build_n 可能为 0**：`0x37D7F4` 仅 `cam+0xCDC!=0` 路径执行；若窗口内不活跃，`live_pobj_rebuild/key_changed` 不可用（read 给 `M1_BUILD_LOW`+warning），H5 由 M4/M5 `key_neq_snap` 判；r6C 改挂 `0x37D86C`/`0x37D5C0`。
5. **M6 只首匹配 invalid 回扫**：`other_valid_n` 是 H3 决定计数；首匹配 valid 不触发回扫（H3 不造成 invalid）；环直读给最终态完整槽表/dup/H3 结构，但环已推进，查询键可能已出环。
6. **快照记录非原子**：M4/M5 可能读到跨拍 rec；用 `pobj_eq_snapdst_n` 与 `SAME_DST_LOW` 判断同槽性；跨槽时空 `key_eq_snap` 结论降级。
7. **ok 推导**：`ok≈pass=att−dedup_skip`，与 `snap_n` 交叉核对；`OK_DERIVED_MISMATCH` 时不能把 pass 当 ok（需 r6C 挂 `0x37DDF8`）。
8. **`0x37DED0` 未挂**：第二查环（`0x37DED0–0x37DF44`；callers `0x381A84/0x381C6C`；下游 `0x381A50/0x381C20`）与本包 `0x37DE40` 同 head/ring/byte0 规则；本包结论只覆盖 `0x37DE40` 查询链，修法/后包必须同时处理 `0x37DED0`（r6C）。
9. **未采**：`0x37D5C0`/`0x27F730`、`0x37DDF8`（ok/prev0_nz）、`0x38A068`、Punit[8]、`P+0xA0`、A/B 回调、`0x389390/w20` 门；`0x37D7F4`/`0x37D9E0` 键写/prep 的静态条件见 NOTES §2.3。
10. **非原子 RMW**：丢更新可能造成个位差；判读用比例/量级，勿把个位差当因果。
11. **治理**：本包离线构建未连相机；未运行 `--apply`；真机操作按 SOP + 用户授权。

## 6. 交付与复跑

- 探针：`work/s9port/probe/v95mini5/`（build/stage/read/unicorn/stage_sim/README/NOTES/SELFTEST + 样例洞/环/读数）。
- 本文件：`work/round11/mini5_plan.md`。
- 离线复跑：
```bash
cd work/s9port/probe/v95mini5
../../../../.venv-mac/bin/python build_v95mini5.py
../../../../.venv-mac/bin/python unicorn_test.py
../../../../.venv-mac/bin/python read_v95mini5.py --self-test
../../../../.venv-mac/bin/python stage_v95mini5.py --offline-final
../../../../.venv-mac/bin/python stage_sim_test.py
```
- 验收：**111 PASS / 0 FAIL**（`SELFTEST_v95mini5.txt`：Unicorn 35 + read 29 + stage offline 21 + stage_sim 26）。
