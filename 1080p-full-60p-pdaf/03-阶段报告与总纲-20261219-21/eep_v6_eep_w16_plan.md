# round11 · eep_v6 / eep_w16 上机计划 —— v6 终门阈值（首选）/ G3 阈值（备选）EEP 单变量

> 2026-12-16｜**离线设计**：未连相机、未运行 `--apply`、未写 NAND/EEPROM；只新建 `work/eep_v6/`、`work/eep_w16/`、本文件。
> 交付：`work/eep_v6/`（build / verify / plan / README / readback，**46 PASS**）、`work/eep_w16/`（同，**47 PASS**）。
> 地址口径：`file` = app 镜像偏移；app VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。EEP `W` 块 = 运行期 EEP RAM 副本：VA `0x1_0F870000`+off / PA `0x4_0F870000`+off。
> 依据：u231 `gate_block_deep.md`；u236 `b2_reassess.md`；u233 `elem_stats_deep.md`；u232 `invalid_s16_deep.md`；u234 `nx_probe_plan.md` + `work/s9port/probe/v95nx/README_v95nx.md`；u170 `work/w34_100/README.md`（同型 2B 数据包先例）；`work/round11/fix_preresearch.md` §4.2；`work/round11/ONCAMPAIGN_20261216.md`。

---

## 0. 一页纸（照这个执行）

**顺序（只走一条单变量链）**：
```
拔电池冷启动 → G1 装 EL3 写桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 → NOP-2
  → v95nx 批 A → 批 B                               [Phase 0：只读诊断，不投 EEP]
  → 电源周期 → 60p 录 10 s → 电源周期 → 服务模式 → read_v95nx → nx_read_60p_rec.json
  → 判读（下 §3 决策表）
      ├─ v6fail 主导 / V6_NONZERO_MAJOR+NB7C_RARE → eep_v6（Phase 1）
      ├─ g3fail 主导 且 w16h[1] 大               → eep_w16（Phase 2）
      └─ vc/va 主导、w16h[1] 小、几何/块回指      → 不投 EEP，回 B-2/数据面
```

**两个包（都是 2 B 数据 desc、批 A、`--flags 0`、只写 DRAM EEP 副本；不用改 app 镜像）**：

| 包 | 语义 | 改的字节（u8） | 2B desc PA（偶） | old → new | 改后 gate | `--flags` |
|---|---|---|---|---|---|---|
| **eep_v6**（首选） | v6 终门阈值 | `0x5C4F` f0 / `0x5C55` f1：`1 → 4` | `0x4_0F875C4E` / `0x4_0F875C54` | `0101 → 0104` ×2 | `sp70=4`：`4<=v6(0..3)` 永不成立 → **v6 终门关掉**，到 `0x714B6C` 的元素全走 `0x714B7C` VALID | `0` |
| **eep_w16**（备选） | G3 阈值 | `0x5C50` f0 / `0x5C56` f1：`150→100` | `0x4_0F875C50` / `0x4_0F875C56` | `9664 → 6464` ×2 | `w16>100`（原 150）；两支同时改 | `0` |

> **只改 u8，不改 u16/低字节**：这两个字节的物理地址是 `u16[0x5C4E]/u16[0x5C54]` 的高字节，但代码是 **`ldrb`**；低字节 `0x5C4E/0x5C54` 是独立字段 w27（x4+0x08）。
> 因 `el3warm` 写桩只接受 halfword 偶地址（`write_bytes: if addr&1: raise`），所以写 **0x5C4E/0x5C54 处 2B pair**，只改高字节
> （`0101→0104`）；低字节 1 原样不变（不是第二个变量）。G3 的 pair 更直接：`0x5C50/0x5C56` 本身偶地址，`9664→6464`，高字节 0x5C51/57=100 是 w26 乘数不动。

**每个包的命令（单变量轮内）**：
```bash
cd <workdir> && source work/mac/env.sh && PY=.venv-mac/bin/python

# 投前 live（服务模式 04DA:2370；只读）
$PY work/eep_v6/readback_eep_v6.py  --apply --expect old     # 应 PASS：pair 0101/0101；G3 150/150；v6 1/1
#   （eep_w16 对应 readback_eep_w16.py --apply --expect old → pair 9664/9664）

# 投包
$PY work/run_802/stage_pkg.py --pkg work/eep_v6/build_eep_v6.json --apply --flags 0
#   ARMED → 真实快门/短录 → 期望 DONE=0x5A5AA5A5 STATUS=0 APPLIED=2 SKIPPED=0 → 自动回读两个 desc OK

# 写后立即回读（强烈建议）
$PY work/eep_v6/readback_eep_v6.py --apply --expect new --out work/eep_v6/rb_post.json

# 录后（v95nx 读同会话）再读：确认 W 没被重载 + 可选 x4 快照（PA 0x4_16CC3FB0）
$PY work/eep_v6/readback_eep_v6.py --apply --expect new --out work/eep_v6/rb_after_rec.json

# 回滚（写回 old）：
$PY work/run_802/stage_pkg.py --pkg work/eep_v6/build_eep_v6.json --apply --revert --flags 0
# 或拔电池冷启动（EEP RAM 从 F 区重载）
```

**核心判据（eep_v6 后，v95nx 60p 同格式对比）**：`v6fail = v6e − nb7c → ~0`；**`nb7c` 510 → ≥11,978（×23.5 下界，u231）**、≈`v6e`；`npatB` 不变；`u32.invalid_frac` 从 99.4% ↓；`inv_n`↓/`u32h` 向 0 档；`y1.s74` 不再停在 `-8388608 (0xFF800000)`、`s78h[0]+[1]`（main）↑；`sb0 != sd0`（=T 代理）；**行为动**。
**核心判据（eep_w16 后）**：`g3p`↑、`g3fail`↓；**`g3p ≈ sum(w16h[1:]) − #{w16==100}`**（直方图本身不变）；`nbcond/nb7c`↑；**`npatB` 不涨**（涨=path B invalid）；invalid↓；行为。
**不投**：未读 v95nx 前；`V6_ZERO_MAJOR` / `v6fail` 不主导；`w16h[1]` 小；`vc/va` 主导（无 EEP 旋钮）；`npatB` 已经大；门/块指回几何（转 B-2）。

**同 boot**：**可以**。v95nx = cave/hook/hole（PA `0x4_1CA38900`/app text/`0x4_1A017800`）；EEP = W 副本（PA `0x4_0F875Cxx`）→ 地址/窗口全不重叠，可同 boot 装（推荐：**eep_v6 先、v95nx A/B 后**，全在同一冷启动内；然后一次电源周期→录制→读）。**但**每个“测量相位”必须各自**新冷启动**让 v95nx 洞计数从 0 起（洞不清零；不要在 Phase 0 的旧计数上直接叠 EEP 再读）。
**生效时机**：`0x37B240` **每个 AF 请求**都现读 EEP 组 x4（视频帧任务 `0x93A0E0 bl 0x37B240`；静照 `0x38A5BC`）。写 W 后下一个 `0x37B240` 请求即用新阈值；在飞 x4 仍旧值。写发生在服务模式（无 AF 循环）→ **电源周期进 60p 录制**后第一拍起生效；无需重载代码/重新进服务。
**回滚**：`--revert --flags 0` 写回 old；或**拔电池冷启动**（W 从 F 区重载；也清 cave/hooks/洞/基线）。**电源周期不是回滚**（DRAM 保留；u161 ⑳）。
**红线**：不写 NAND/EEPROM/F 区、不做 ROM BACKUP/保存、不碰 loader/启动区、禁 PLAY+半快门、异常立即拔电池、不叠加第二变量。

---

## 1. 证据级别（先认清什么已证、什么还只是候选）

| 事实 | 级别 | 出处 |
|---|---|---|
| v6 终门：`0x714B6C ldrh v6; 0x714B70 ldr sp70; 0x714B74 cmp; 0x714B78 b.ls fail`；当前 `sp70=1` → 只放行 v6==0 | ◆ 逐指令（本轮 capstone 复核） | u231 §1.1/§2.1；`eep_v6/verify` |
| `sp70 = x4[0x0C]`（`0x7149F8 ldp w27,w1,[x4,#8]` → `0x714A00 str w1,[sp,#0x70]`；函数内唯一写） | ◆ 逐指令 | 本轮 capstone；u231 |
| `x4[0x0C] ← EEP 0x5C4F(f0)/0x5C55(f1) 的 `ldrb`（u8 零扩展）；0x5C4E 低字节是 w27（x4+0x08） | ◆ 逐指令（`0x37B458`/`0x37B4E8`；`0x37B448`） | 本轮 capstone；u231/u233；u170 |
| 静态 `18_eep_fix.bin` 与真机 F dump：0x5C4F=0x5C55=1；0x5C50=0x5C56=150；0x5C51=0x5C57=100 | ◆ 静态字节 | eep_v6/verify |
| 改 1→4 ⇒ 4<=v6 永不成立 ⇒ `nb7c` 从 510 → **≥11,978（×23.5 下界）** | ◇ 计数推导（u231 界） | u231 §3.6；u236 §② |
| 60p `v6==0` 只占 ~2–5%（`p` 区间不交）；`nb7c=510` vs 30p 251,479 | ◆ 旧读数 | u231 §3.1；u233 |
| `v6` 是 2-bit 有序质量/置信度类字段（语义） | ◇ 候选 | u233 §七 |
| G3：`w16 = v0*100//v2`，`w16 > 150` 通过；阈值 0x5C50/0x5C56；`w26=100` 是乘数 | ◆ 逐指令 | 本轮 capstone；u231 §2.1 |
| G3 是 `nbb8` 最大项（≥80–95%） | ◇ 模型/间接（**无拆分直测**） | u231 §3.2；u236 §10 |
| 60p `u32 invalid 99.4%`；invalid→s16=0x7FFF→base=0xFF800000 早退 | ◆ 旧读数+逐指令 | u233；u232 |
| `w16` 直方图 / `v6` 4 桶 / 门拆分 | **尚无 live**（v95nx 待投） | u231/u236 的 open 点 |
| EEP W 副本跨**电源周期**保留（拔电池才从 F 重载）；可被外部重载/缓存/回写 | ◇（u161 ⑳）/ ○ | fix_preresearch §4.2；w34_100 README §6 |

> **写前必须已读 v95nx**（`nx_read_60p_rec.json`）：没有 v6fail 绝对数 / v6 4 桶 / w16 5 桶，任何 EEP 投包都是盲投（u236 §10）。v95nx 读数判读见 `nx_probe_plan.md §4–§5`。

---

## 2. 地址 / 字节复核（capstone；逐条可复跑）

**eep_v6**（`work/eep_v6/build_eep_v6.py` 的 `audit_v6()` / `verify_eep_v6.py`；46 PASS）
- gate：`0x714B6C ldrh w7,[x1,#6]` → `0x714B70 ldr w9,[sp,#0x70]` → `0x714B74 cmp w9,w7` → `0x714B78 b.ls 0x714BB8`（FAIL，`0x714BB8 strh w23,[x0,#0x14]`，w23=0x7FFF）→ fallthrough `0x714B7C strh w15,[x0,#0x14]`（VALID）。
- `sp70 = x4[0x0C]`：`0x7149F8 ldp w27,w1,[x4,#8]`（w1=+0x0C）+ `0x714A00 str w1,[sp,#0x70]`；全函数 `0x714820..0x714C4C` 只有这 1 条写 `[sp,#0x70]`。
- x4 记录：`0x37B458 ldrb w1,[x0,#0xC4F]` → `0x37B45C str w1,[sp,#0xB0]`（f0 记录基址 sp+0xA4 = desc+0x54 → +0x0C）；`0x37B4E8 ldrb w2,[x1,#0xC55]` → `0x37B4F0 str w2,[sp,#0xD8]`（f1 记录基址 sp+0xCC = desc+0x7C → +0x0C）。
- **不是 u16**：`0x37B448 ldrb w0,[x0,#0xC4E]` → `str w0,[sp,#0xAC]` 是 f0 **w27**（x4+0x08）；`0x37B4D8 ldrb w0,[x0,#0xC54]` → `str w0,[sp,#0xD4]` 是 f1 w27。`0x5C4F` 只是恰好为 `u16[0x5C4E]` 的物理高字节，代码是 `ldrb` 零扩展。**改 0x5C4F = 改 pair 的高字节；低字节 0x5C4E 保持 1**。
- **state=5（正常）**：`0x37B394 mov w0,#5` → `0x37B398 str w0,[sp,#0x70]`；`0x37B470..0x37B478 ldr/cmp #9/b.ne 0x37B480` 跳过 `0x37B47C ldrb 0xC70` → **0x5C70 支不用**。
- **`x4[0x18]`(sp74) 不是 0x5C4F**：正常 state 来自 0x5C50（`0x37B460 ldrb 0xC50 → 0x37B464 [sp,#0xB4]`；`0x37B484 [sp,#0xBC]`）；0x5C4F 只进 x4+0x0C。**故改 0x5C4F 只影响 v6 终门**（以及已死的 path A：`0x714B10 cbz x4[0x26]`；x4[0x26]=0 无写者）。
- **x4 快照地址**：`0x7147C8` literal = `0x1_16CC3DD0`（global job0x260）；`0x7148B8 add x4,x19,#0x1E0` → x4 = VA `0x1_16CC3FB0` / **PA `0x4_16CC3FB0`**（2×0x28）。`0x84994C..0x849954 memcpy(job+0x1C0, desc+0x14, 0xA8)` → `0x8BC0D0` → `0x714670` 形成该 global。
- 另有 path A 也读 sp70（`0x714B14..0x714B20`），但前置 `0x714B10 cbz w16(sp6c)`（sp6c=x4[0x26]=0）→ 死。

**eep_w16**（`work/eep_w16/build_eep_w16.py` 的 `audit_w16()` / `verify_eep_w16.py`；47 PASS）
- G3 gate：`0x714A80..0x714A8C` 算 w16；`0x714AE8..0x714AFC` 分支窗（`sp60<=v4<=sp64` → then，否则 else）；
  `0x714B00..0x714B08` else：`ldr w17,[sp,#0x68]; cmp w17,w16; b.hs 0x714BB8`（fail；**通过需 w16>sp68**）；
  `0x714B0C` 为 G3 pass 入口；`0x714BA8..0x714BB0` then：`ldr w17,[sp,#0x74]; cmp w17,w16; b.lo 0x714B0C`（通过需 w16>sp74）。
- 阈值来源：`0x37B460 ldrb 0xC50 → [sp,#0xB4]`（f0 x4+0x10=sp68）；`0x37B484 str w1,[sp,#0xBC]`（f0 x4+0x18=sp74，state=5 时 w1 仍=0x5C50）；
  `0x37B4F4 ldrb 0xC56 → [sp,#0xDC]`（f1 x4+0x10）；`0x37B504 stp w1,w2,[sp,#0xE0]`（f1 w2=0xC56 → x4+0x18=sp74；w1=0xC57=100 → x4+0x14）。
- 未改：w26 `0x5C51/0x5C57=100`（`0x37B468/0x37B4FC`）；v6 `0x5C4F/0x5C55=1`（`0x37B458/0x37B4E8`）。**w16=100 仍 fail**（cmp 是 `>`）。

**x4 快照读法（可选；`readback_*.py` 自动读）**：PA `0x4_16CC3FB0` 起 0x50 B = f0 记录(+0x00) / f1 记录(+0x28)。字段：`+0x00/+0x04` range、`+0x08` w27、`+0x0C` v6 阈值(sp70)、`+0x10` G3 阈值(sp68)、`+0x14` w26、`+0x18` G3 阈值(sp74)、`+0x1C/+0x20` 分支窗、`+0x24/25/26`。
- eep_v6 后期望：f0/f1 `+0x0C==4`；`+0x10==+0x18==150`；`+0x14==100`；`+0x00/+0x04==7/25`（state0）。
- eep_w16 后期望：f0/f1 `+0x10==+0x18==100`；`+0x0C==1`；`+0x14==100`。
- **注意**：这是最后一次 job 副本（global job0x260），可被后续 idle AF 覆盖/清零 → **不是硬判据**；硬判据是 v95nx 计数（eep_v6: `v6fail→0`；eep_w16: `g3p↑`）。

---

## 3. Phase 0 — v95nx 60p 只读（先做；不投任何 EEP）

### 3.0 前置
- 当前一轮从**拔电池冷启动**开始（≥5 s）→ 服务模式（关机；按 PLAY+AF-ON 开机 2–3 s → USB `04DA:2370`）。
- 电源周期会清 EL3 写桩（switch `0xFC64`）→ 每次电源周期后、stage 前**重装 G1**（`RESULT: PASS`）。
- 基线 = 规范 A（**无 A1**）：361 A/B + T0 + A0 + SDM18+0x8E + NOP-1 + NOP-2；**不装** SDM23 body/sdm8c/sdm10_7c/A1。

### 3.1 命令块（60p 组）
```bash
cd <workdir> && source work/mac/env.sh && PY=.venv-mac/bin/python

# 0) 拔电池冷启动 → 服务模式 04DA:2370
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 基线（每包 --apply 会 ARMED → 按一次快门/短录触发 → DONE/APPLIED）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1
# 3) v95nx 批 A → 批 B（同 boot；--allow-baseline-mismatch 因 A+B+T0 的 t0_63 常为 0xFFFF）
cd work/s9port/probe/v95nx && PY=../../../../.venv-mac/bin/python
$PY stage_v95nx.py --plan-only
$PY stage_v95nx.py --apply --batch a --wait-done 60 --allow-baseline-mismatch   # 期望 APPLIED=8
$PY stage_v95nx.py --apply --batch b --wait-done 60 --allow-baseline-mismatch   # 期望 APPLIED=6
# 4) 电源周期（不拔电池）→ 普通模式：FULL 16:9 59.94p，AF-C 不半按、目标动、F1.8，录 10 s → 停止
# 5) 电源周期（不拔电池）→ 服务模式 04DA:2370 → 读
cd <workdir>/work/s9port/probe/v95nx
$PY read_v95nx.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/nx_read_60p_rec.json
```
- **不要**加 `--allow-stale`（正常录制；新洞须全 0）。`--allow-baseline-mismatch` 是 v95nx stage 专属。
- 若 stage 报旧包 live（cave/hole 同址互斥）→ 拔电池冷启动重来。
- 还可在 read 前/后跑 `readback_eep_v6.py --apply --expect old` 确认本轮 EEP 仍是 0101（没被谁改）。

### 3.2 Phase 0 后判读（nx_read_60p_rec.json）
先看 `verdict.codes / conclusion`（u234 已写 `read_v95nx.py` 自动判）与 `warnings`（对账差 ≤3% 可容忍）。

| 观测（60p，face0/1） | 判定 | Phase 1/2 选择 |
|---|---|---|
| `v6fail = v6e − nb7c` 占 `w27pass` ≥50% → `NX_V6_DOM`（read 的 shares 分母 = **w27pass**，不是 nbb8），**或** `V6_NONZERO_MAJOR` + `NB7C_RARE` + `v6fail` 明显（≥30–50% w27pass） | v6 终门是主要闸 | **→ eep_v6（Phase 1）** |
| `NX_G3_DOM`（g3fail ≥80% w27pass），且 `w16h[1]`（100–149）**大**（绝对量或 ≥ `w16h[2:]`） | G3 阈值是主闸 | → **eep_w16（Phase 2）**；若同时 v6fail 也大，先 eep_v6 |
| `NX_VC_DOM`（vcfail ≥50%）或 `NX_VA_DOM` | 字段次序/饱和（无 EEP 旋钮） | **不投 EEP** → 转数据面/几何（u236 的 B-2 讨论） |
| `NX_MIXED`；`g3fail`、`vcfail`、`v6fail` 都不突出 | 混合池 | 看绝对数；只有 v6fail 与 `V6_NONZERO_MAJOR` 同时强才 eep_v6；否则不投、报绝对数 |
| `V6_ZERO_MAJOR`（v6==0 ≥50% 全体） | 60p v6 不是坏 | **不投 eep_v6** |
| `w16h[1]` 小 / `g3fail` 不大 | G3 阈值不是杠杆 | **不投 eep_w16** |
| `npatB` 已大（path B 命中多，plane0=0x7FFF） | t 内层已命中 | EEP 阈值不解决；不投 |
| `g3p` / `w16h` 与 `sum(w16h[2:])` 对不上（>3%） | 对账疑 RMW 丢更新 | 先当噪声；按比例看 |
| `W16_BUCKET_MISMATCH` / 负差 | 计数异常 | 不要硬归因；重读或按 u231 §1.4(D) 噪声处理 |

> **重要**：v95nx 之后 `read_v95nx.py` 的 `codes` 按原阈值 150 判断；eep_v6 不会改变 `w16h`；eep_w16 后 `w16h` 直方图**本身不变**（阈值不改 w16 值），只是 **G3 pass 条件变**——`g3p` 应约等于 `sum(w16h[1:]) − #{w16==100}`，**不要再拿 `sum(w16h[2:])==g3p` 去对账**（会误报）。
> **v95nx 的局限**：不直接采 s16 值（只有 `inv_n` / `u32h`）；不采 T（只有 last `s74/sb0/sd0`）；不采 x4（用 §2 的 PA `0x4_16CC3FB0` 旁证）。判据里的“s16 非 0x7FFF / S+B0≠T”用代理（见 §5）。

---

## 4. Phase 1 — eep_v6 单变量轮（新冷启动；eep_v6 + v95nx 同 boot）

> **前置**：Phase 0 判 `NX_V6_DOM` / `V6_NONZERO_MAJOR+NB7C_RARE`。**本轮只投 eep_v6 一个变量**；不投 eep_w16。
> **必须新冷启动**（不是接着 Phase 0 读后的 boot）：v95nx 洞计数只能靠拔电池清零；否则 post−pre 差分会混入 staging 触发、`--allow-stale` 风险。

```bash
# 1) 拔电池冷启动 ≥5 s → 服务模式 04DA:2370
# 2) G1 + 基线 6 项（同 §3.1 的 1)–2) 逐条；必须全部 DONE/APPLIED）
# 3) 投前 live 回读（应 PASS）
$PY work/eep_v6/readback_eep_v6.py --apply --expect old
#    → EEP 0x4_0F875C48..5C60 = d503d50307190101966407190101966409170917ff7f0000
#      pair 0101/0101；v6 1/1；G3 150/150；w26 100/100

# 4) 投 eep_v6（单变量；数据目标 → --flags 0）
$PY work/run_802/stage_pkg.py --pkg work/eep_v6/build_eep_v6.json --apply --flags 0
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=2 SKIPPED=0；两个 desc 回读 OK（0104/0104）
$PY work/eep_v6/readback_eep_v6.py --apply --expect new --out work/eep_v6/rb_post.json
#    期望：0x5C4F=4、0x5C55=4；0x5C4E/54=1；0x5C50/56=150；0x5C51/57=100；0x5C5E=0

# 5) 同一 boot：v95nx 批 A → 批 B（EEP 已改，之后所有计数都是“post-EEP”）
cd work/s9port/probe/v95nx && PY=../../../../.venv-mac/bin/python
$PY stage_v95nx.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95nx.py --apply --batch b --wait-done 60 --allow-baseline-mismatch

# 6) 电源周期 → 普通模式 FULL 16:9 59.94p（AF-C 不半按、目标动、F1.8）录 10 s → 停止
# 7) 电源周期 → 服务模式 04DA:2370
cd <workdir>
$PY work/eep_v6/readback_eep_v6.py --apply --expect new --out work/eep_v6/rb_after_rec.json
#    （同时打印 x4 快照：PA 0x4_16CC3FB0 → f0/f1 +0x0C 应=4）
$PY work/s9port/probe/v95nx/read_v95nx.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/eep_v6_nx_read_60p_rec.json
```
> 读顺序：先 `readback`（~26 次 0x48）再 `read_v95nx`（~350 次）；总预算 <400，无碍。若服务模式会话超时 → 读取失败先区分 USB/会话（不是内容判据），重进服务模式（电源周期，DRAM 保留）再读。
> 如果本轮需要**先看 EEP 回读、还没录**：不要停在服务模式反复大量读；直接进行第 6 步。

### 4.1 eep_v6 判据（对比 Phase 0 的 60p 读数）
| 观测 | 期望 | 备注 |
|---|---|---|
| `v6fail = v6e − nb7c` | **→ 0**（噪声内，应 <<0.1% w27pass） | 阈值被读进 x4 的直接证据；`v6fail` 是 `v6e − nb7c` |
| `nb7c` | **510 → ≥11,978（×23.5 下界）**；≈`v6e` | u231 计数推导；若 ≈`v6e` ⇒ 终门全开 |
| `v6e` / `npatB` | ≈ 不变（同量级） | v6 门在 path B 之后；`npatB` 涨=异常/别变量 |
| `u32.invalid_frac` | 从 99.4% **↓**（若仍 >50% → `U32_INVALID_DOM` 仍高，看下降幅度） | `inv_n/(sum+inv)` |
| `inv_n` / `u32h` | inv↓；u32h 由 2 档向 0 档移 | s16=0x7FFF 写点减少 |
| `s16 != 0x7FFF` | **v95nx 未采 s16 值** → 用 `inv_n`↓/invalid↓ 作代理；直读需另加站（cave 872/872 无余量） | 不要在报告里冒充直读 |
| `S+74` 非哨兵 | `y1.s74 != -8388608 (0xFF800000)` 且 `s78h[0]+[1]`（main）↑ | v95nx 只采 last；若末拍为 other，s74 合法地=哨兵 → 结合 `s78h` 分布 |
| `S+B0 ≠ T` | **v95nx 未采 T**；用 `sb0 != sd0`（D0≈镜位≈T）作代理；严格 T 要另读 | 只读末值，噪声大 |
| 行为 | 60p AF-C 目标开始动 / 追焦改善 → 机制成立 | 最终判据 |

**分支**：
- `v6fail≈0` + `nb7c≈v6e` + invalid↓：**v6 门有效（机制成立）**。
  - 行为改善 → 记下结果；后续可评估其它门（G3/几何）或结束。
  - 行为不动 → 瓶颈不在 `nb7c→s16`（u232：invalid 的后果是 0xFF800000 早退，不是 T）；看 `s16`/`0x37DF60`/目标链 → 再决定是否 eep_w16（若 g3fail 仍大且 w16h[1] 大）。
- `v6fail` 没降 / `nb7c` 没涨：**先查** ① `readback --expect new`（EEP 写没写进）② x4 快照 `+0x0C` 是否 4 ③ 录后回读是否变回 old（重载）④ 是否同 boot 未新冷启动（计数污染）。查清前不叠加；若确认 EEP 不生效 → 停止 EEP 路线，转代码 patch 或回滚。
- `nb7c`↑ 但 `npatB` 也↑ / 行为变差：**立即 `--revert --flags 0` 或拔电池**。
- `nb7c`↑ 但 invalid 不降 / 行为不动：记录“门有效但下游不改善”；不重复投同包。

---

## 5. Phase 2 — eep_w16 备选单变量轮（仅在 w16 hist 支持时）

> **先决（硬）**：v95nx 60p 的 `w16h[1]` 大（`100–149` 桶；它是 150→100 的 what-if 池），且 `g3fail` 主导（或 eep_v6 之后 g3fail 仍大）。**无 w16 hist 不投**。
> **不叠加**：若刚做完 eep_v6（DRAM 里仍生效）、要投 eep_w16 → 必须先 **拔电池冷启动**（回滚 eep_v6 的同时清 v95nx 计数）；不要在同一 boot 叠两个 EEP 变量（无法归因）。

步骤同 Phase 1，把 eep_v6 换成 eep_w16（新冷启动 → G1 → 基线 → `readback_eep_w16 --expect old` → `stage_pkg ... --apply --flags 0` → `readback --expect new` → v95nx A/B → 电源周期 → 60p 录 10 s → 电源周期 → 服务模式 → `readback_eep_w16 --expect new` + `read_v95nx --mode 60p_rec --out work/round11/eep_w16_nx_read_60p_rec.json`）。

```bash
$PY work/eep_w16/readback_eep_w16.py --apply --expect old
$PY work/run_802/stage_pkg.py --pkg work/eep_w16/build_eep_w16.json --apply --flags 0
$PY work/eep_w16/readback_eep_w16.py --apply --expect new
# ... 录制/读 同 Phase 1，输出 eep_w16_nx_read_60p_rec.json
```

### 5.1 eep_w16 判据（对比 Phase 0 的 60p 读数）
| 观测 | 期望 | 备注 |
|---|---|---|
| `g3p` | **↑**（= w16>100 的计数） | 旧阈值 150 → 新阈值 100 后，`g3p` 应≈`sum(w16h[1:])−#{w16==100}` |
| `g3fail = w27p − g3p` | **↓** | 新过 G3 的池≈`w16h[1]` 里其余门也过的那部分 |
| `w16h` 5 桶 | **直方图不变**（阈值不改 w16 值）；`W16_PASS_BUCKETS_OK` 仍（只查 `sum==w27p`） | **不要拿旧 `sum(w16h[2:])==g3p` 对账**（那是 150 口径） |
| `nbcond`、`nb7c` | ↑（受 vA/vC/delta/t/v6 条件率限制；上界 = `(g3p_old + w16h[1]) × 其余门条件率`） | ◇ 上界，不是预测 |
| **`npatB`** | **不涨**；涨 = 新过 G3 的元素命中 path B → plane0=0x7FFF → invalid | **`npatB` 涨不是成功**；若显著涨 → 回滚 |
| `u32.invalid_frac` / `inv_n` | 随 nb7c 增而↓；若 npatB 涨可能不降 | 一起看 |
| `v6fail` | 不变（v6 阈值未改）；若 eep_v6 未投仍=旧值 | 本轮不关 v6 门 |
| 行为 | 60p 有改善才算 | G3 只是合取门之一 |

**投/不投**：`NX_G3_DOM` 且 `w16h[1]` 大 → 可投；`w16h[1]` 小 → **不投**；`NX_VC_DOM`/`NX_VA_DOM` → 不投（无 EEP 旋钮）；eep_v6 后若 g3fail 仍大且 w16h[1] 大 → 可投（**新冷启动**）。
**“若不行再 eep_w16”**：eep_v6 未达判据（nb7c 不涨/行为不动）→ 先判断是否 G3 仍主导且 `w16h[1]` 大；是 → 走 Phase 2；否 → 退到数据/几何（B-2 等），不投。
**eep_w16 后若 `npatB` 明显↑ / invalid 不降 / 行为变差** → `--revert --flags 0` 或拔电池。

---

## 6. 同 boot 兼容性 / 生效时机 / x4 快照（回答题面三问）

### 6.1 v95nx 与 EEP 包能不能同 boot？→ **可以**（非同层、地址不重叠）
| 对象 | PA 范围 | 备注 |
|---|---|---|
| v95nx cave | `0x4_1CA38900..0x4_1CA38C68`（872 B） | file `0x2900..0x2C68`，app text 零区 |
| v95nx 13 hook 站 | app text（A: `0x4_1D14AAE4/AB0C/AB34/AB4C/AB64/AB6C/AC28`；B: `0x4_1D14AB7C/AA70`、`0x4_1CDB8148`、`0x4_1CDBFAFC`、`0x4_1CDB0B6C`、`0x4_1CDB07D4`） | 每站 4 B，重放 stock + `b cave` |
| v95nx 洞 | `0x4_1A017800..0x4_1A018000` | 122 字段/计数；`read_v95nx` 读 `0x17800..0x17A00` |
| **eep_v6** | `0x4_0F875C4E..0x5C50`、`0x4_0F875C54..0x5C56` | EEP W RAM 副本 page |
| **eep_w16** | `0x4_0F875C50..0x5C58` | 同 page |
| v95nx staging 窗口 | win0 `0x410000000..0x430000000`；win1 `0x41A000000..0x41A018000` | **都不含** `0x40F875xxx`（<0x410000000） |
| EEP 包窗口 | `0x40F875000..0x40F876000` | 只覆盖 EEP page |
- **地址零重叠**；EL3 写桩按每次 `MB_DSTMIN/MAX` 窗口写（每个包自带窗口），顺序调用可写两个区。
- **层不同**：v95nx 是只读探针（重放 stock 指令 + 计数写洞；不改语义）；EEP 是数据变量（W 副本）→ 不是“两个语义变量”。**可同 boot 共存**。
- **推荐同一冷启动内**：eep_v6 先投 → v95nx A/B 后装（所有 v95nx 计数从新洞 0 起、全在 post-EEP 配置下）；然后电源周期 → 60p 录 → 电源周期 → 服务模式读（两读都从 DRAM 来，电源周期保留 cave/hooks/洞/EEP）。
- **不要**在 Phase 0 读后的旧 boot 里直接接着投 eep_v6 再复读 v95nx 洞：洞**不清零**、staging 触发会加数、且 EL3 桩已随读前/后的电源周期清（要重装 G1）。若非要省一轮，只能 `Δ = post − pre` 差分 + `--allow-stale`，不推荐。
- 换 eep_v6 → eep_w16：必须拔电池冷启动（回滚 eep_v6 + 清洞）后再来；或先 `--revert` 再重装 G1，但洞仍旧（更差）。

### 6.2 生效时机（W 块 RAM 副本被读的时机）
- **`0x37B240` 每请求现读 EEP 组 x4**：`0x37B458 ldrb 0x5C4F` / `0x37B460 ldrb 0x5C50` / `0x37B4E8 ldrb 0x5C55` / `0x37B4F4 ldrb 0x5C56` → 写描述符 face record → …… → `x4 = job0x260+0x1E0` → `0x714820` 读 `x4` 判断。
  调用者：视频帧任务 `0x93A0E0 bl 0x37B240`（`0x939F40`）；静照 `0x38A5BC bl 0x37B240`（`0x38A4E0`）。⇒ **不是启动时一次性读数**；每个 AF 请求都重新读。
- **写 W（服务模式）→ 在飞 job/已组 x4 仍旧值；下一次 `0x37B240` 请求（=下一次 60p 录制/AF 循环）用新阈值。**
  因为写发生在服务模式（无 AF 循环），接着按常规 **电源周期 → 普通模式 60p 录 10 s**：从第一拍起就新建 x4，即已生效（无需额外“重进模式”；也无需改代码/重载）。
- **为什么还要看录制后读回**：① 电源周期（不拔电池）是否保留 W 改动（u161 ⑳ 是 DRAM 补丁的口径；W 副本是否被 boot 重载是 ○）——若录后回读变回 0101 → W 被重载，EEP 路线失败；② 是否被缓存/其它核旧值；③ 是否被后台写回 EEPROM（○）。
- **x4 快照**（可选旁证）：PA `0x4_16CC3FB0` 起 0x50 B 的最后 job x4；`readback` 自动读并打印 `f0/f1 +0x0C`（eep_v6 后应=4）/`+0x10,+0x18`（eep_w16 后应=100）。**可能是 stale/0**（idle AF 覆盖）→ 不当硬判据。
  - 硬判据 = v95nx 计数：eep_v6 后 `v6fail→0, nb7c↑`；eep_w16 后 `g3p↑`。若 x4 快照显示旧值而 v95nx 计数已变 → 快照只是 stale，勿据此判死。
  - 若 x4 显示新值而 v95nx 计数没变 → 先怀疑计数（RMW/差分），再看 gate 是否被其它条件先行。
- **回滚生效**：`--revert` 后下一个 `0x37B240` 请求也用回旧值（warm）；但回滚通常配合电源周期/拔电池。

### 6.3 回滚
| 方式 | 做什么 | 清什么 | 用途 |
|---|---|---|---|
| `stage_pkg ... --apply --revert --flags 0` | 写回 old（eep_v6: 0101/0101；eep_w16: 9664/9664） | 只回滚该 EEP 变量（基线/v95nx 保留） | 同 boot 快速回滚；回读确认 |
| **拔电池冷启动** | 断电 ≥5 s 重开 | **清全部 DRAM**（EEP W 从 F 区重载、cave/hooks/洞/基线全清、EL3 桩清） | 彻底回滚/换臂/异常恢复 |
| 电源周期（不拔电池） | 开关 off→on | 只清 EL3 桩；**保留 DRAM（包括 EEP、cave、洞、基线）** | 不是回滚！ |
- 回滚后如需继续测，`--revert` 后要等下一个请求重建 x4（或直接电源周期）；若做了拔电池，则要重装 G1+基线+探针（下一轮从头）。
- 异常（黑屏/掉线/震动/USB 2380/卡死）→ **立即拔电池**，不重试写桩；禁 PLAY+半快门。

---

## 7. 不投清单（每一条都是红线）

1. **未读 v95nx 60p 之前不投**任何 EEP 包（无直方图/门拆分=盲投）。
2. **不同时投 eep_v6 与 eep_w16**；不叠加第三个变量（w34/W06/NOP/几何/SDM23/…）在同一 round。
3. **不改别的 EEP 字段**：`0x5C4E/0x5C54`（w27）、`0x5C51/0x5C57`（w26=100）、`0x5C52..0x5C5B`（range）、`0x5C5E`（w11 捷径）、`0x5C70`（state9）、`0x5CCE..0x5CD6`（G3 窗）。eep_v6 与 eep_w16 各自只改自己 2 个字节（verify 逐字节断言）。
4. **不改代码**（`0x714B6C..`/`0x714B04..`/`0x37B240`/`0x37B458` 等）；本轮只用 EEP 数据单变量。不把 EEP 与代码 patch 混轮。
5. **不写 NAND / EEPROM / F 区 / loader / 启动区**；不做 ROM BACKUP/保存/写回；只走 EL3 写桩写 DRAM W 副本。
6. **不把电源周期当回滚**；回滚=`--revert` 或拔电池。
7. **不在未新冷启动的旧洞上读 post-EEP 计数**（洞不清零）；不用 `--allow-stale` 充当“新读数”。
8. **`V6_ZERO_MAJOR` 不投 eep_v6**；**`w16h[1]` 小 / 无 w16 hist 不投 eep_w16**。
9. **`NX_VC_DOM` / `NX_VA_DOM`（vc/va 主导）不投 EEP**：这些门无 EEP 旋钮；指回几何/数据 → 走 B-2（S2+S3 等）或数据面，别在 EEP 上耗。
10. **`npatB` 已大，或 eep_w16 后 `npatB`↑** → 不投/回滚（path B=plane0 0x7FFF=invalid）。
11. **`nb7c` 不涨而 EEP 回读=new** → 不重复投同包；查 x4/缓存/重载；不叠加下一变量。
12. **`W` 重载被证实（录后回读回 old）** → 停止 EEP 路线；改代码 patch/回滚，不再连投。
13. **不改 `0x5C4F` 的反方向（0→?）**、不投把 v6 阈值改成 0（`0<=v6` 恒真→全 fail）、不投 `0x5C5E=1` 当“修复”、不把 `0x5C70` 当阈值。
14. 只读受校验 DRAM `0x4_00000000..0x4_80000000`；不读 `0x8xxxxxxx`/`0x9xxxxxxx`、不碰 `0x1600xxxx`/`0x1648xxxx` MMIO；不写窗口（`MB_DSTMIN/MAX`）外地址；`0x48` 读按脚本预算，异常立即停。

---

## 8. 失败分支 / 下一步（决策树收尾）

```
Phase 0 判读
├─ v6fail 主导 / V6_NONZERO_MAJOR+NB7C_RARE
│    → Phase 1 eep_v6
│       ├─ v6fail→0, nb7c↑, invalid↓, 行为改善 → 成功（记录；可评估 G3/几何后续）
│       ├─ v6fail→0, nb7c↑, invalid↓, 行为不动 → 机制成立但下游/目标链瓶颈 → 不重复投；
│       │      看 s16/0x37DF60（u232）/目标链；若 g3fail 仍大且 w16h[1] 大 → Phase 2 eep_w16
│       ├─ v6fail→0 但 invalid 不降 → nb7c→s16 桥有问题（转 u232 线；不叠 EEP）
│       └─ v6fail 不降 / nb7c 不涨 → 写未生效/重载/计数异常 → 查回读+x4+重载；确认后停 EEP
├─ NX_G3_DOM 且 w16h[1] 大 → Phase 2 eep_w16
│       ├─ g3p↑, g3fail↓, nbcond/nb7c↑, npatB 不涨, 行为改善 → 成功
│       └─ npatB↑ / invalid 不降 / 行为差 → 回滚；结论“G3 阈值不是可修项”
├─ NX_VC_DOM / NX_VA_DOM / 混合无主项 / w16h[1] 小
│    → 不投 EEP；回 B-2（S2+S3+S5）/几何/数据面（u236 §“若门/块指回几何”）
└─ 对账异常（warnings 大）→ 先复读/重跑；别硬归因
```
- **“若门/块指回几何 → B-2/eep 退”**：若 `vcfail`/`vafail` 主导、w16 分布不随阈值理由成立、或 Phase 1/2 后 `npatB` 涨/无效不降 → 表明是数据/字段次序/几何问题（u233/u236 的 B-2 方向），**停止 EEP**，不要再投。
- **时间盒**：Phase 0（冷启动+基线+v95nx+录制+读）约 12–18 min；判读 2–3 min；Phase 1 约 10–15 min；Phase 2 可选 10–15 min。**建议 25–35 min 内完成 Phase 0 → Phase 1 一次判定**；Phase 2 不抢时间。

---

## 9. 交付物 / 哈希 / 复跑

```
work/eep_v6/    build_eep_v6.py  build_eep_v6.json  verify_eep_v6.py  verify_eep_v6.txt(46 PASS)
                plan_eep_v6.txt  readback_eep_v6.py  README.md
work/eep_w16/   build_eep_w16.py build_eep_w16.json verify_eep_w16.py verify_eep_w16.txt(47 PASS)
                plan_eep_w16.txt readback_eep_w16.py README.md
work/round11/eep_v6_eep_w16_plan.md   （本文件）
```
- eep_v6：`payload_new_sha256=1ce0644551fbb2b7…`；`eep_fix_patched_sha256=3bc362de…`；JSON `e4ef5f34…`。
- eep_w16：`payload_new_sha256=5bf8aa57fc5a6bc5…`；`eep_fix_patched_sha256=c54aa2f7…`；JSON `2b6f4a60…`。
- 复跑（全部离线）：`build_*.py` → `verify_*.py` → `readback_*.py --self-test` → `stage_pkg --plan`（见各 README §7）。
- 本轮未连相机、未 `--apply`、未写 NAND/EEPROM；未改其它已有文件/包。

## 10. 仍为 ○ 的点（上机直接判）
1. live EEP 值是否仍 = 静态/F（0x5C4F/55=1、0x5C50/56=150）→ `readback --expect old`。
2. W 副本是否跨电源周期保留 / 被重载 / 缓存一致 → 录后 `readback`+x4 快照；若回 old → 路线失败。
3. x4 快照地址 `0x4_16CC3FB0` 是否在 60p 后仍有意义（被 idle 覆盖？）→ 只作旁证。
4. v95nx 的 `v6fail` 绝对值 / v6 4 桶 / w16 5 桶 → Phase 0 直读。
5. s16 值、T 值不在 v95nx 字段内 → 用 `inv_n`/`u32h`/`s74`/`sb0/sd0` 代理；严格数值需另加站（cave 无余量）。
6. 行为效果（最终判据）。
