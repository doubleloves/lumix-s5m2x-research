# mini4（v9.5-mini4 / v95mini4）上机与判读计划

> 2026-12-15｜**离线构建完成，未连相机、未安装、未写 NAND**。探针目录 `work/s9port/probe/v95mini4/`；本文是上机命令、判读与风险的单一入口。
> 依据：`pring_60p.md`(u136，主)、`mini3_read_60p.json`、`s98_w20_60p.md`(u134)、`w20_60p_gate.md`(u133)、`6f0_cause_or_effect.md`(u132)；探针细节见 `work/s9port/probe/v95mini4/README_v95mini4.md`、`NOTES.md`、`SELFTEST_v95mini4.txt`。

## 0. 一页纸结论

- 目标：60p（**SDM18+0x8E=1**，361+T0+A0）下 `0x37DE40(P_obj)` 几乎恒 0（mini3：`P_ring==0` 1138/1145，`S98=3` 1128 次自锁）是：
  - **H1 去重卡死**（`PD_CTX+8` 冻结 → `P+0xAC` 恒等于 `dedup`，首次 commit 后全跳过）；
  - **H2 push 停摆**（`cam+0xCDD==0` 或 `0x27F730` 非 0 → `0x37D5C0` 不 advance/push，环没写）；
  - **H3 同键遮蔽**（commit 成功但 `0x37DE40` 首匹配落 `byte0=0` 的同键新槽，直接返 0）；
  - **H4 键不匹配/回调滞后**（push 正常、commit 失败 `ok=0`、S2 miss 高：键未入环或 >16 push 覆盖）。
- 6 站点、单批 7 desc（cave + 6 site）、cave **816 B**（≤872，余 56 B）、洞 `0x17800..0x17A00` 写 `0x000..0x1AF`；NEW=840 B、DESC=112 B、probe_hash `b7d87aed…2b0f`。
- 站点（全部在代码页 `0x11CDB3000`）：S1 `0x37DE44`、S2 `0x37DEB0`、S3 `0x37D86C`、S4 `0x37DCD0`（cbz；覆盖 `0x37DCD4` 语义）、S5 `0x37DDF8`、S6 `0x37DC50`。
- 离线验收：Unicorn 32 + read 22 + stage offline 21 + stage_sim 23 = **98 PASS / 0 FAIL**（`SELFTEST_v95mini4.txt`）。
- 顺手订正 v95mini3 A200 LR 常量（`0x1_1CD6A2F4`/`0x1_1CDC4FFC`；备份 `v95mini3/bak_u137/`，mini3 重跑 105 PASS）。

## 1. 版本/哈希/字节（v9.5-mini4）

| 项 | 值 |
|---|---|
| version / rev | `v9.5-mini4` / `v95mini4` |
| probe_hash | `b7d87aedf83d3e1d4f0afb85fca11f947eedbc8f94673d99955053f4f3072b0f` |
| cave code / payload sha256 | `84e2deeb3d9212ce97995f88ee7473c2b5720c98b5cc073e5ab65add96e05fd5`（816 B = 816 B，pad 0） |
| NEW / DESC / EXP_STOCK sha256 | `309861969bd4b28240a7c1e78a53a930902c28bf93c8bceb4256453539629de0` / `bf8ba9072f48f10bfcf5662c264f1647f1bc50bae46d15b9f47b15599e8220c5` / `f22521056b8725269718d421bf0ba67d328f416645707cfbc9f2c97ae9ce2180` |
| cave / 洞 | `0x2900..0x2C30`（816 B；limit 872 B）；洞 `0x17800..0x17A00`（写 `0x000..0x1AF`，`0x1B0..0x1FF` 保留 0） |
| 批次 | 单批 A：7 desc（cave + 6 site）/ NEW 840 B / DESC 112 B |
| 审计 | 192 body 指令；sp 写 0；标志写 0；site clobber live 0；flags-dead 6/6；洞 7 行全 `dc civac`+`dsb ish` |

## 2. 6 站点与字段（file → VA=file+0x1_1CA36000 → PA=VA+0x3_00000000）

| # | 站点/file | PA | stock → next | hook word（LE） | 关键字段 | 用途 |
|---|---|---|---|---|---|---|
| 1 | `0x37DE44` | `0x4_1CDB3E44` | `mov x5,#0x96b8` → `0x37DE48` | `0x17f212af`（`af12f217`） | n / dedup_eq_n / cdd_nz_n；last P_obj,key,P+0xAC,P+0xA0,dedup,head,cam CDD,CDC,CC0,CC4,flag2 | 查环入口；看 A0/CDD/flag2；key 与 S3 对齐 |
| 2 | `0x37DEB0` | `0x4_1CDB3EB0` | `csel x0,x0,xzr,ne` → `0x37DEB4 ret` | `0x17f212bf`（`bf12f217`） | hit / valid / invalid；last slot,key,slot4,slot0,head；**miss=S1_n−hit** | 键在环/有效/无效；miss 高=键不在环 |
| 3 | `0x37D86C` | `0x4_1CDB386C` | `stp x27,x28,[sp,#0x40]` → `0x37D870` | `0x17f2146b`（`6b14f217`） | push_n；**最近 16 pushed key 环**；last key,head_before,cdd,cur,cc0,cc4 | push 是否停摆；最近 16 键覆盖 16 槽环 |
| 4 | `0x37DCD0`（cbz） | `0x4_1CDB3CD0` | `cbz x0,0x37DE14` → `0x37DCD4` | `0x17f21377`（`7713f217`） | call / pzero / att / dedup_skip / a0nz；last P_obj,P+0xAC,P+0x6C,dedup,head | commit 入口；dedup 跳过率、P==0、A0 |
| 5 | `0x37DDF8` | `0x4_1CDB3DF8` | `strb w0,[x20]` → `0x37DDFC` | `0x17f21355`（`5513f217`） | ok_n / prev0_nz；last slot,key,P+0xAC,head,prev0 | commit 成功数；覆盖已有效槽次数 |
| 6 | `0x37DC50` | `0x4_1CDB3C50` | `stp x19,x20,[sp,#-0x20]!` → `0x37DC54` | `0x17f213d8`（`d813f217`） | snap_n；src+8 changes/inc/same；first/last src+8；last src,dst,dst_key | `PD_CTX+8` 推进/冻结（H1 关键） |

- **S2 标志**：`csel` 消费 `0x37DEAC` 的 `cmp w1,#0`；stub body 末尾重放 `cmp w1,#0`（audit 校验）。**S4**：挂 `0x37DCD0` 以采 `P==0`；exit `b 0x37DE14`（P==0→ret 0）/ `b 0x37DCD4`（P!=0 继续），等价重放 stock `cbz`。
- 72 个洞字段明细见 `work/s9port/probe/v95mini4/README_v95mini4.md` §二或 `build_v95mini4.json layout`。

## 3. 判读树（`read_v95mini4.py`）

0. `PROBE_BLIND` / `NO_HOOKS_HIT` / `CAVE_UNREAD` 先处理；再看 `warnings`（RMW/逻辑异常/key 环不一致/P_obj 不在 arr2 等）。
1. **`H2_PUSH_STOPPED`**：`push_n < 10% s1_n`（或皆 0）。
   - `CDD_ZERO`（`cdd_nz ≤5% n` 且 `cam_cdd=0`）→ **H2 环没写**（`0x37D684/0x37D79C` CDD 门）。查 `cam+0xCDD` 外部写者；对照 30p。
   - `CDD_HIGH_PUSH_LOW`（CDD 非 0 但 push≈0）→ **H2 likely，0x27F730 门**（`0x37D718` 清 fsync；本包未采 0x27F730）。下包挂 `0x37D5C0` 入口/`0x27F730` 返回点。
2. **`H1_DEDUP_STUCK`**：`dedup_skip_n ≥ 90% att_n` **且** `S6 src+8 冻结`（`snap_n≥2, changes_n=0`）。
   - 期望：`PUSH_OK + DEDUP_SKIP_HIGH + SRC8_FROZEN`；`ok_n` 仅早期个位数。下一步查 `0x37AF10` 冷/热路径与 `0x849740` 完成侧为何 60p `PD_CTX+8` 不推进（30p 对照应 `SRC8_ADVANCING`）。
   - 若 dedup_skip 高但 src8 未冻结 → `UNRESOLVED`（查快照率/并发/不同 PD_CTX 覆盖）。
3. **`H4_KEY_MISMATCH_OR_LAG`**：push 正常、`att>0`、`dedup_skip<50% att`、`ok_n==0`、`miss_high`（`hit ≤20% s1_n`）。
   - S1 key 在最近 16 pushed key 中 → `H4_LAG_OR_COVERAGE`：键曾入环但查询时被 >16 push 覆盖/时序错位（回调滞后或 P_obj 槽重建）。
   - 不在最近 16 → `H4_KEY_MISMATCH`：arr2/P_obj 槽键与环键不同源/被重建（对比 S1 key、S3 last key、S1 cam+CC0、S3 last cc0）。
   - 若 `ok_n>0` 且 `miss_high` → 同 H4（`RING_VALID_BUT_QUERY_MISS`）。
4. **`H3_SAME_KEY_SHADOW`**：push 正常、`ok_n>0`、`invalid_n ≥50% hit_n`。
   - 期望：`PUSH_OK + OK_HIGH + INVALID_HIGH`（+`REPEAT_KEY` 若最近 16 键有重复）。查 S3 重复键、S2 last invalid slot、S4/S5 key 序列（push 是否快于 `cam+0xCC0` 递增）。
5. **`NO_FAILURE_OBSERVED`**：push 正常、`valid_n ≥50% hit_n`、`ok_n>0`、非 dedup_high → 30p 正对照应落这里；若 60p 落这里则 P_ring≈0 不在本包 6 站覆盖的环链（查 `0x38A068` 第二写点/并发）。
6. 其它 → `UNRESOLVED`（打印全部原始计数）。

### 3.1 30p 正对照预期（361+T0+A0，**不装 SDM18**；FULL 16:9 29.97p 10 s）
- `s1_n` ≈ 445（100..1500，同 mini3 s390）；**`push_n` ≈ s1_n（`PUSH_OK`）**；`s4.att_n` ≈ s1_n；**`s5.ok_n > 0`**（预计 ~98% att；mini3 30p `w20_nz=523/530` ⇒ P_ring 非 0 为主）；`s2.hit_n` 高、`valid_n>0`；**`s6.src8_changes_n > 0`（`SRC8_ADVANCING`）**；`s4.dedup_skip` 低；`s1.cam+CDD` 多为 1。
- 应输出 **`NO_FAILURE_OBSERVED + 30P_CONTROL_OK + PUSH_OK + CDD_NZ + SRC8_ADVANCING + VALID_HIGH`**，H1..H4 全 `contradicted`。
- 若不满足 → `30P_CONTROL_UNEXPECTED`（记录 n/比例与原始读数），60p 结论降级。

### 3.2 60p（SDM18+0x8E=1）预期
- 当前状态（mini3）：`0x389390` n≈1148、`P_ring==0` 1138/1145 ⇒ 本包应看到 `s1_n` 同量级（600..3000），`s2.hit_n` 很低（miss 高）。
- **H1**：`push_n≈s1_n`；`dedup_skip_n≈att_n`（≈s1_n）；`S6 src8_frozen=True`（changes=0，first=last）；`ok_n` 个位数（对应 mini3 首拍有效 7 次）；S2 hit 个位数、valid/invalid 混合（E4 旧 60p hit=2/valid=1、末次 slot0=0）。
- **H2**：`push_n≈0` 且 `s1.cdd_nz_n≈0`/`cam_cdd=0`/`flag2=0`；`s4.att_n=0` 或极低。
- **H3**：`push_n≈s1_n`、`ok_n` 高、`invalid_n` 高（≥50% hit）、S3 最近 16 key 有重复（`REPEAT_KEY`）、`prev0_nz_n` 可能高。
- **H4**：`push_n≈s1_n`、`ok_n=0`、`hit_n≈0`、`dedup_skip` 低；按 S1 key 是否在最近 16 分 `H4_KEY_MISMATCH` / `H4_LAG_OR_COVERAGE`。

## 4. 上机命令（60p 主流程；冷启动；单批；不写 NAND；禁 PLAY+半快门；异常拔电池）

> 顺序：**拔电池冷启动 → G1 装桩 → 361 A/B → T0 → A0 → SDM18+0x8E → mini4 单批 → 触发 min4 → 电源周期（不拔电池）→ 录 60p → 电源周期 → 服务模式 → 读**。
> 每个 `--apply` 包：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；361/T0/A0/SDM18/探针写在同一 boot 内完成（拔电池会清 DRAM/写桩，必须重做）。
> min4 触发：`stage_v95mini4 --apply --batch a --wait-done 60` 等 `DONE=0x5A5AA5A5 STATUS=0 APPLIED=7` 且回读 cave/6 站点=pkg；随后**电源周期（不拔电池）**进普通模式录制。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动
# 1) G1 装 EL3 写桩（RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin

# 2) 361 A/B（批 A=4 desc；批 B=t0_46；每批 ARM→快门/短录→DONE/APPLIED）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门（4 desc；T0[46]=10、T0[42]=18）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0（SDM10 area 3×u16）
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E 0→1（1 desc/1 B；PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A

# 6) mini4 单批（7 desc / NEW=840B / cave=816B）
cd work/s9port/probe/v95mini4
$PY stage_v95mini4.py --plan-only
$PY stage_v95mini4.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   说明：A+B+T0（无 361 批 D）通常 t0_63=0xFFFF ⇒ 必须 --allow-baseline-mismatch；
#         若已装到 t0_63=10 可去掉；--allow-stale 仅安装验证用，正常录制不要加。
#   期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=7；cave=pkg；s1..s6 全 pkg。

# 7) 触发 min4 后：电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p
#    AF-C 不半按 + 目标动 / F1.8 / 10 s（与 r5/r6B 同姿势）→ 停止
# 8) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读
$PY read_v95mini4.py --apply --mode 60p --out <workdir>/work/round11/mini4_read_60p.json
```

### 30p 正对照（建议单独一次冷启动；不装 SDM18）
```bash
# 拔电池冷启动 → G1 → 361 A/B → T0 → A0（不装 SDM18）
# → mini4 stage/ARM/快门（同 60p 第 6 步）→ 电源周期 → 普通模式 FULL 16:9 29.97p 录 10 s
# → 电源周期 → 服务模式 →
cd work/s9port/probe/v95mini4
$PY read_v95mini4.py --apply --mode 30p --out <workdir>/work/round11/mini4_read_30p.json
```
- 同 boot 先 30p 后 60p（不推荐）：60p 为累计；read 不做自动相减，请各自冷启动或手工相减。
- 回滚：拔电池/完全断电冷启动；不写 NAND/loader1/program#0/compress_pr；异常（黑屏/掉线/USB 超时）立即拔电池。

## 5. 风险 / 回滚 / 判读注意

1. **同 cave 0x2900 互斥**：v95mini3/v95mini/r6b/r6a/r5/r4/v94a live 一律拒绝；必须拔电池冷启动。v94a（E4）hooks 含 `0x37DC50`、`0x37DEB0`（与本包 S2/S6 同址）⇒ 旧包 live 尤其要冷启动。
2. **NEW=840 B / 7 desc**：> SOP 512 B 建议，但 mini3 已实测 880 B/7 desc 可行；小包、一次 ARM→快门、回读校验、读 DONE 再电源周期。
3. **cave 816 B > 600 B**：6 站 + 16 key 环 + 关键 last/计数；取舍见 README §三/NOTES §3（`0x27F730`、`0x38A068`、`P+0x74` 未采）。
4. **S4 挂 `0x37DCD0`**：为采 P==0；exit 用 `b 0x37DE14`/`b 0x37DCD4`（cbz PC 相对超出 ±1MB）；`0x37DCD4` stock `adrp x7` 未改；Unicorn 双出口已验证。
5. **H2 的 0x27F730 分支未采**：`push_n≈0` 且 `cam+0xCDD` 非 0 → `CDD_HIGH_PUSH_LOW`，只能判 H2 likely；下包挂 `0x37D5C0` 入口/`0x27F730` 返回点。**不要 poke `cam+0xCDD`**（多读者）。
6. **H1 的 dedup 字不要 poke**：`0x1_0FA3B424` 在低地址共享 DRAM，历史上曾因 PA 写错致重启；mini4 回来前不做 poke；若必须验证，先读原值、严格核对 PA/对齐、写后回读。
7. **非原子 RMW**：丢更新 warning；判读用相对量级/分布，勿把个位差当因果。
8. **本包不测**：0x389390/w20 门、`0x388100`/gate/`0x381D90`、`0x38A068` 第二写点、`0x37D9E0` prep、A/B 回调冷/热路径、`0x27F730`；P_ring 若恢复非 0 下一包看 gate/消费。
9. **治理**：本包离线构建未连相机；真机操作按 SOP + 用户授权；本次未运行 `--apply`。

## 6. 交付与复跑

- 探针：`work/s9port/probe/v95mini4/`（build/stage/read/unicorn/stage_sim/README/NOTES/SELFTEST + samples）。
- 本文件：`work/round11/mini4_plan.md`。
- 顺手修：`work/s9port/probe/v95mini3/` A200 LR 常量（备份 `bak_u137/`；NOTES 记 §6；重跑 105 PASS）。
- 离线复跑：
```bash
cd work/s9port/probe/v95mini4
../../../../.venv-mac/bin/python build_v95mini4.py
../../../../.venv-mac/bin/python unicorn_test.py
../../../../.venv-mac/bin/python read_v95mini4.py --self-test
../../../../.venv-mac/bin/python stage_v95mini4.py --offline-final
../../../../.venv-mac/bin/python stage_sim_test.py
```
- 验收：**98 PASS / 0 FAIL**（`SELFTEST_v95mini4.txt`）。
