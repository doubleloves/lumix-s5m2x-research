# round11 · v6gate_skip 上机计划 —— v6 终门 `b.ls → NOP`（4B 代码补丁，跨电源周期）

> 2026-12-16｜**离线**：未连相机、未 `--apply`、未写 NAND/EEPROM/F 区；只新建 `work/v6gate_skip/`、`work/g3thr_100/`（可选备选）与本文件。
> 交付：`work/v6gate_skip/`（`build_v6gate_skip.json` / `build_v6gate_skip.py` / `verify_v6gate_skip.py` / `readback_v6gate_skip.py` / `README.md` / verify 82 PASS）；
> `work/g3thr_100/`（G3 阈值 150→100 的 8B 代码包，verify 83 PASS，**备选/独立轮**）。
> 地址口径：**file** = `work/compress_pr_app.bin` 偏移；**VA = `0x1_1CA36000` + file**；**PA = VA + `0x3_00000000`**。
> 依据：u231 `gate_block_deep.md` §1.1/§2.1；u235 `v6_origin.md` §3.1；u233 `elem_stats_deep.md`；u232 `invalid_s16_deep.md` §2/§5；u234 `nx_probe_plan.md`；u237 `sb0_clamp_hold.md`；u238 `eep_v6_eep_w16_plan.md`；`work/eep_v6/README.md`；`work/nop_37dce8/`（同型 4B 代码包范本）；`work/s9port/probe/v95nx/{build_v95nx.json,README_v95nx.md,read_v95nx.py}`。

---

## 0. 一页纸（照这个执行）

**为什么换路**：`eep_v6` 写 W 块阈值 `0x5C4F/0x5C55 1→4` 成功（写后 `0104/0104`），但**电源周期后被重载丢失**（录后回读 `0101/0101`，0x5C4F 回 1）→ EEP 阈值路走不通。
**改 4B 代码补丁**（像 NOP-1/NOP-2，**跨电源周期有效**）：

| 项 | 值 |
|---|---|
| 目标 | file `0x714B78` / VA `0x1_1D14AB78` / **PA `0x4_1D14AB78`**（len 4） |
| old → new | **`09020054`**（`b.ls #0x11d14abb8`）→ **`1f2003d5`**（`nop`） |
| 语义 | v6 终门 fail 分支永不跳 → 所有到 `0x714B6C` 的元素 fallthrough `0x714B7C strh w15,[x0,#0x14]`（plane0 = v4 → VALID，**nb7c**） |
| 包 | `work/v6gate_skip/build_v6gate_skip.json`（单批 **A** / 1 desc / 4 B） |
| flags | **`--flags 1`**（代码写：EL3 桩尾 `ic ialluis; dsb; isb`） |
| 窗口 | `0x4_1D14A000`..`0x4_1D14C000` |
| 回滚 | `stage_pkg --apply --revert --flags 1`（写回 `09020054`）或**拔电池冷启动**；**电源周期不是回滚** |

**上机顺序（同一冷启动；接在 NOP-2 之后）**：
```
拔电池冷启动 → G1 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 → NOP-2
  → readback --expect old → **v6gate_skip（--flags 1）** → readback --expect new
  → v95nx 批 A → 批 B
  → 电源周期(不拔电池) → 普通模式 FULL 16:9 59.94p：AF-C 不半按、目标动、F1.8 → 录 10 s → 停
  → 电源周期(不拔电池) → PLAY+AF-ON 服务模式 → read_v95nx --mode 60p_rec
  → 判读（§3）
```

**判据（改后 v95nx 60p；before = `work/round11/eep_v6_nx_read_60p_rec.json`，eep_v6 轮读数实为基线）**：

| # | 量 | before | 期望 after |
|---|---|---|---:|
| 1 | `analysis.gate.total.v6fail`（`verdict.split.v6fail` 0.122 → 0） | 68,866 | **→ 0** |
| 2 | `gate.total.nb7c` | 1,340（0.237% w27p） | **→ ~70,206（= v6e；12.44% w27p）**，量级 ≥10k |
| 3 | `gate.total.npatb` | 17 | **不变 17**（变 = 不是本包效果/行为变） |
| 4 | `gate.total.nbb8` / `check_nbb8` | 562,954 | 494,088 = `w27p−patb−nb7c`（−68,866） |
| 5 | `u32.invalid_frac` | 99.956%（inv 319,249 / n 319,390） | **↓**（`u32h` 有效 141 ↑、`inv_n` ↓） |
| 6 | `y1.s78h` | [0,0,0,0,0,994,0,0] | **main = s78h[0]+s78h[1] > 0** |
| 7 | `y1.s74` | 4286578688 = `0xFF800000` 哨兵 | **非哨兵** |
| 8 | `y1.sb0` / `y1.sd0` | 42081 / 41912 | **S+B0 ≠ S+D0**（差值拉开） |
| 9 | 行为 | — | **行为动**（目标/镜头动作与之前不同） |

> **`verdict.conclusion` 仍会是 `NX_G3_DOM`（且 `V6_NONZERO_MAJOR`/`U32_INVALID_DOM` 可能仍在）**：g3fail 490,987 = 87.0% w27p 没变，v6fail 归零只改 `nbb8` 的构成。**别拿 conclusion/codes 当判据**——看 `split` 与 `nb7c/u32/y1` 的数值。

**两个分支**：
- **nb7c 大、invalid 仍高** → 看 **stage B 的 invalid 条件**：`inv = (w14==0 ∧ R>2) ∨ (w11==0) ∨ (w11==1 ∧ R≠0) ∨ (w3==0)`（u232 §2；`0x37A7AC–0x37A804`）→ §4.3。
- **main 回来但目标不对** → 看 **`S+74 / S+B0 / S+D0`**：`s74` 是否在 `[sa8,sac]=[9822,42081]` 内、`B0` 是否又被 `AC/A8` 钳住、`B0==D0` 是否落 fast-path（不动）→ §4.4。

---

## 1. 背景：eep_v6 怎么失败、为什么 4B 代码补丁绕得开

- **eep_v6 已上机结果**（22:24 写 → 22:32 读；`eepv6_done.log` / `eepv6_after.log` / `eep_v6_nx_read_60p_rec.json`）：
  - 写后回读：`0x4_0F875C4E = 01049664`、`0x4_0F875C54 = 01049664`（`0x5C4F/0x5C55 = 4`，§写成功）。
  - 录后读：`0x4_0F875C4E = 01019664`、`...C54 = 01019664` → **v6 阈值回 1** → 「写成功但电源周期后被重载丢失」→ EEP 阈值路走不通。
  - v95nx 读数仍为 **v6 终门主导型**：`v6e 70,206 / nb7c 1,340 / v6fail 68,866`（`v6` 直方图 [967111,424142,649727,0] → v6==0 只 47.4%）→ **v6 终门大面积 fail 仍成立**，只是不能用 EEP 阈值关它。
- **代码补丁为什么绕得开**：`0x714B78` 是 app text 的 DRAM 副本（PA `0x4_1D14AB78`），与 NOP-1/NOP-2 同性质：**电源周期（不拔电池）DRAM 保留 → 补丁仍在**；拔电池才清 DRAM 从闪存重载。不依赖 EEP W 块是否被重载。与 `eep_v6` 完全不同变量：**不改任何 EEP 字节**。
- **这是诊断性单变量**：把 `v6!=0` 的低置信元素也当 VALID（写 plane0=v4）。不是产品修法；**只改 1 个 4B 字**，`--flags 1`，不同时改 G3 / EEP / 其它门。
- **改后不要重复投 eep_v6**：W 已回 1（confirm 过），同轮只留 `v6gate_skip` 一个变量（G3 阈值包另起一轮，见 §5）。

---

## 2. 包 / 地址 / xref / 同 boot（已离线核）

### 2.1 地址 / 字节

| 项 | 值 |
|---|---|
| file / VA / PA | `0x714B78` / `0x1_1D14AB78` / `0x4_1D14AB78`（dec 17667763064） |
| old | `09020054` = `0x54000209`：`b.ls #0x11d14abb8`（cond=0x9 LS，imm19=0x10 → +0x40） |
| new | `1f2003d5` = `0xD503201F`：`nop`（capstone: mnemonic `nop`, op_str 空, regs_read/write 空, size 4） |
| diff | `patched app` 与 stock **恰 4B**；`patched_app_sha256 = b0341081d78650cb…`；`payload_new_sha256 = 04ca88f2…`（= sha256(nop)） |
| 窗口 | `win0 = win1 = [0x4_1D14A000, 0x4_1D14C000]`（2 页） |
| 包 | `build_v6gate_skip.json`：单批 A，1 desc `v6gate_skip`，len 4，`declared_bytes 4`，`effective_diff 4` |

### 2.2 门语义（capstone 直读，`verify_v6gate_skip.txt` 82 PASS 的一部分）

```
0x714B6C ldrh w7,[x1,#6]      ; w7=v6 (elem+6; 2-bit 0..3)
0x714B70 ldr  w9,[sp,#0x70]   ; w9=sp70=x4[0x0C] (← EEP 0x5C4F/0x5C55=1)
0x714B74 cmp  w9,w7
0x714B78 b.ls 0x714BB8        ; [本包] old → new nop
0x714B7C strh w15,[x0,#0x14]  ; VALID plane0 = w15 = v4（0x714A70 ldrh w15,[x1,#4]，中间无改写）
0x714B84 b 0x714ABC           ; 与 FAIL 汇合
0x714BB8 strh w23,[x0,#0x14]  ; FAIL plane0=0x7FFF（w23; 0x714838 mov w23,#0x7fff）
0x714BC0 b 0x714ABC
```
- NOP 不改寄存器/flags；`cmp` 后 flags 仍在，但 NOP 等价于原 `b.ls` **not-taken** 路径（原路径 flags 本就不被消费前改写）→ 逐指令等价于"无条件走 VALID"。
- `sp70` 即使回 1/被改任何值都不影响（NOP 不读 sp70）→ **比 eep_v6 鲁棒**；`sp70<=v6` 的条件没被删，只是永不成立。

### 2.3 xref 核（全 app 9,040,000 个 4B 对齐字；B/BL/B.cond/CBZ/CBNZ/TBZ/TBNZ 位解码 + capstone）

| 检查 | 结果 |
|---|---|
| 直接分支落到 `0x714B78` | **0**（唯一入口 = 0x714B74 fallthrough） |
| 直接分支落到 `0x714B7C` | `0x714B68`（cbnz，sp6c!=0 死路）+ `0x714C44`（b.hs，sp6c!=0 死路）→ 改后新增 fallthrough |
| 直接分支落到 `0x714BB8` | 4 条：0x714B08(G3)、0x714B30(vA)、0x714B48(vC)、**0x714B78(v6)** → 改后 3 条 |
| 落到 `0x714B6C` | `0x714C20`（t fail 路）唯一 |
| 字面量 8B VA / 8B PA / 低 32 位 | 0 / 0 / 0 |
| ADRP+ADD 精确取地址 | 0（该页 59 个 ADRP 都是函数内数据） |
| 同语义 3 指令序列出现 | 全 app 仅 `0x714B6C` 一处 |
| 同 4B 字 `09020054` 出现 | 284 处（同位移分支），**按地址唯一**，不是按字节特征 |

⇒ 只删「v6 终门→FAIL」一条边；G3/vA/vC 与汇合点 `0x714ABC`、循环计数 `w2/w1` 全部不变。
（S9 同构拷贝 0x73F3E0–0x73F3F0 未改、不在本包射程。）

### 2.4 同 boot 注意（v95nx 紧邻 hook）

- **v95nx hook 站点**（build_v95nx.json）：A = `0x714AE4/0x714B0C/0x714B34/0x714B4C/0x714B64/0x714B6C/0x714C28` + cave `0x4_1CA38900`（872B）；B = `0x714B7C/0x714A70/0x382148/0x389AFC/0x37AB6C/0x37A7D4`；hole `0x4_1A017800`。
- **本包站点 `0x714B78` 不在 hook 表里**；它与 `0x714B6C`（V6E hook）隔 4B、与 `0x714B7C`（NB7C hook）隔 4B。
  - V6E hook 重放 `ldrh w7,[x1,#6]` → 回 `0x714B70` → `ldr w9` → `cmp` → **NOP** → `0x714B7C` NB7C hook（重放 `strh w15,[x0,#0x14]` 计 nb7c）→ 回 `0x714B80`。
  - **所以顺序必须**：v6gate_skip 先 → v95nx A → B（同一 boot；v95nx 会覆盖 0x714B6C/0x714B7C 是正常的）。
- NOP-1 `0x4_1CDB3CE8`、NOP-2 `0x4_1CDBF69C`、SDM18 `0x4_1EAF99EE`、A0、361 的 desc 区间也都不与 `0x4_1D14AB78` 重叠（verify 已核：35 个 desc 区间 0 重叠）。
- **不要**用旧探针（v95mx/v95pb 等）叠同址 hook：它们会覆盖 0x714B6C/0x714B7C，使 v6e/nb7c 计数不可用。只认 v95nx（`probe_hash fea2308f…`）。
- 电源周期不清 DRAM → 补丁与 v95nx cave 都保留（同 NOP 先例）；**拔电池**才清。

---

## 3. 上机步骤（完整命令）

> 前提：已读 v95nx 60p 基线（`eep_v6_nx_read_60p_rec.json` 已有）；**eep_v6 已回滚到 W=1（录后回读 0101，已确认）**。
> 拔电池冷启动 ≥5 s → 进服务模式 → 既有链：**G1 → 361 A/B → T0 → A0 → SDM18 → NOP-1 → NOP-2**（完整命令见 `nx_probe_plan.md` §3 / `eep_v6_eep_w16_plan.md` §0；下只列关键）。
> 不用全跑 `--offline-final`；`stage_pkg.py --offline-final` 对单批包会 FAIL（它要求 ≥2 批）→ 用 `verify_v6gate_skip.py` 的状态机断言。

```bash
cd <workdir> && source work/mac/env.sh && PY=.venv-mac/bin/python

# ---------- 0) 冷启动 + G1 + 既有链（与 nx_probe_plan §3 相同） ----------
#   拔电池 → 上电 → PLAY+AF-ON 服务模式 04DA:2370
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin   # RESULT: PASS
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1
#   每一步: ARMED → 按一次快门/短录 → DONE=0x5A5AA5A5 STATUS=0 APPLIED=n；回读 OK

# ---------- 1) 投前只读回读（必须 state=old） ----------
$PY work/v6gate_skip/readback_v6gate_skip.py --apply --expect old --out work/v6gate_skip/rb_pre.json
#   期望: site PA 0x4_1D14AB78 state = old   ctx_ok = True  (v95nx 未装时)

# ---------- 2) 投 v6gate_skip（--flags 1：代码写） ----------
$PY work/run_802/stage_pkg.py --pkg work/v6gate_skip/build_v6gate_skip.json --apply --flags 1
#   期望: ARMED → 真实快门/短录 → DONE=0x5A5AA5A5 STATUS=0 APPLIED=1 SKIPPED=0 → 回读 v6gate_skip OK
#        写后状态: APPLIED（live=1f2003d5）

# ---------- 3) 写后回读（必做；state=new, ctx_ok=True，此时 v95nx 尚未装） ----------
$PY work/v6gate_skip/readback_v6gate_skip.py --apply --expect new --out work/v6gate_skip/rb_post.json

# ---------- 4) v95nx 批 A → 批 B（同 boot） ----------
cd work/s9port/probe/v95nx && PY=../../../../.venv-mac/bin/python
$PY stage_v95nx.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望 DONE=0x5A5AA5A5 STATUS=0 APPLIED=8；cave=pkg；A 7 站=pkg；B 6 站=stock；新洞预读全 0
$PY stage_v95nx.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望 DONE=0x5A5AA5A5 STATUS=0 APPLIED=6；A 7 + B 6 全 pkg；cave=pkg

# ---------- 5) 电源周期（不拔电池）→ 60p 录制 ----------
#   普通模式 FULL 16:9 59.94p；AF-C 不半按、目标动、F1.8；录 10 s → 停止
#   （与 nx / eep_v6 轮同姿势；不要拔电池，否则补丁/cave 全清）

# ---------- 6) 电源周期（不拔电池）→ 服务模式 → read_v95nx ----------
cd <workdir> && PY=.venv-mac/bin/python
$PY work/s9port/probe/v95nx/read_v95nx.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/v6gate_skip_read_60p_rec.json

# ---------- 7) 可选：录后回读（确认补丁跨电源周期仍在） ----------
$PY work/v6gate_skip/readback_v6gate_skip.py --apply --expect new --out work/v6gate_skip/rb_after.json
```

**写前门禁**：`stage_pkg.run_batch` 会先读 live 4B；**live ∉ {old,new} → `门禁 FAIL` 不写**（所以不会盲写）；live=new → classify=`APPLIED` → `next_tag`=None → 不重复写。**必须 `--flags 1`**：`MB_FLAGS` bit0 → 桩尾 `ic ialluis; dsb sy; isb`（`stub_write_0820c300.dis` 0x820C510–0x820C520）；`--flags 0` 可能仍命中旧 I-cache。
**不要**在 2) 与 4) 之间电源周期（v95nx A 的 cave 尚未装，没问题，但流程上无必要）；**不要**在 2) 后拔电池（补丁会清）。

**期望的 stage 回读**（`stage_pkg` 自动打印）：
```
  stub: STATUS=0x0 APPLIED=1 SKIPPED=0
    回读 v6gate_skip  OK
  写后状态：APPLIED
```

---

## 4. 判读（`v6gate_skip_read_60p_rec.json`；字段路径来自 `read_v95nx.py` 输出）

> `read_v95nx.py` 会打 summary（`[gate f0]/[gate f1]`、`[hist]`、`[GATE]`、`[u32]`、`[Y1]`）和 `verdict`；下面按 JSON 路径给判读。
> 基线 = `work/round11/eep_v6_nx_read_60p_rec.json`（`analysis` 同结构）。

### 4.1 一级判据（bypass 是否生效）—— 先看这 4 个

| 字段 | before | after 期望 | 说明 / 不过怎么判 |
|---|---:|---|---|
| `analysis.gate.total.v6fail` | 68,866 | **0**（≤ ~1% v6e 也可接受） | = `v6e − nb7c` 读数公式；**>0 且大 → NOP 没生效**：查 `rb_post.state=new`? `--flags 1`? v95nx hook 是否装齐（0x714B6C/0x714B7C 是 hook 字）? site 是否被别包覆盖? |
| `analysis.gate.total.nb7c` | 1,340 | **~70,206（= v6e）**，≥10,000 | `nb7c` 站=0x714B7C；`nb7c_frac` 0.237% → **12.44%** |
| `analysis.gate.total.npatb` | 17 | **17**（不变） | path B 在 v6 前；变 → 不是本包效果（或行为反馈），需记 |
| `analysis.gate.total.nbb8` == `check_nbb8` | 562,954 | **494,088** = `w27p−patb−nb7c` | 对账应相等；`w27p` 应仍 ~564,311，`v6e` 应仍 ~70,206 |

**这不是"没生效"**：`verdict.conclusion` 仍 `NX_G3_DOM`（g3fail 490,987 = 87.0% w27p 不变），`V6_NONZERO_MAJOR`（v6 直方图没变）、`U32_INVALID_DOM`（若 invalid 仍 >50%）可能仍在；`NB7C_COMMON` 基线就有（0.237% > 0.1% 阈值），不说明什么。**看 split 数值**。
`gate.shares = {g3fail: 0.870, vafail: 0.0028, vcfail: 0.0027, v6fail: 0.0}`（after 预期；占 w27p）。

### 4.2 下游判据（机制是否推到箭头末端）

| 字段 | before | after 期望 | 读法 |
|---|---:|---|---|
| `analysis.u32.invalid_frac` | 0.99956（319,249/319,390） | **↓**（<99.9% 即方向对；大幅看 stage B） | `u32.hist`=[5,82,54] → 有效 (0/1/2) 计数应 ↑；`inv_n` ↓ ← **s16 非 0x7FFF** 的等价读数 |
| `analysis.u32.hist` | [5,82,54] | `sum(hist)` ↑ | 0=最好 1=次好 2=刚过门；3=invalid（`inv_n`） |
| `analysis.y1.s78h` | [0,0,0,0,0,994,0,0] | **`main_n = s78h[0]+s78h[1] > 0`** | 基线全 other5（994@5）；main 回来 = 有 out 0/1 |
| `analysis.y1.s74` | 4286578688 (`0xFF800000`) | **非哨兵**（合理目标值） | `s74` 哨兵在 `0x388310` 入口无条件写；只有 main (`out+0x80∈{0,1}`) 在 `0x388538` 写回 w28（u237） |
| `analysis.y1.sb0` / `sd0` | 42081 / 41912 | **`sb0 != sd0`**（差值拉开） | `B0`=目标代理、`D0`=参考/当前（`0x3894CC bl 0x37DCB0 → S+D0`）；`B0==D0` → `0x3830A0` fast-path 不动（u237 §3.5） |
| `analysis.y1.sa8` / `sac` | 9822 / 42081 | 参照（锚点/上界） | s74 应落在 `[sa8,sac]`（否则被 clamp 到 A8/AC） |
| `analysis.y1.s98h` | 994@3 | 看变化 | state 桶 |
| 行为 | — | **动** | 录制中目标/镜头动作与之前不同（目视/命令日志） |

**invalid 的定量直觉**（u232 同一算法）：`w11==0` 是 60p invalid 首因；基线 nb7c/w27p=0.24% ⇒ 4 phase 独立 `P(w11=0)≈99%`。after nb7c/w27p=12.44% ⇒ 若 4 phase 独立 → `P(w11=0)≈(1−0.1244)^4≈58.8%`（若按 nelem 口径 3.44% → 86.9%）→ invalid 应能明显往下掉。**最终多少由 stage B 的另三个条件再削**。

### 4.3 分支 A：**nb7c 大、但 invalid 仍高** → 看 stage B 的 invalid 条件

判据（u232 §2.1 逐指令，`0x37A7AC–0x37A804`）：

```
inv ⇔ (w14==0 ∧ R>2) ∨ (w11==0) ∨ (w11==1 ∧ R≠0) ∨ (w3==0)
  w11 = 4 phase 中 plane0≠0x7FFF 的个数（0x37A530–0x37A564）
  w14 = 其中 plane1>0xC7(199) 的个数
  w3  = 4×4 邻差组一致计数最大值（w28 阈；0x37A700–0x37A770）
  R   = u8[sp+0x12a + arg10]（0x37A7B0–0x37A7B8）
```
- 现有 v95nx 只有 **u32 三档 + inv_n**，**没有** w11/w14/w3/R 的分桶 → 这轮若 invalid 仍高，**不能直接分因**。
- 下一步（下一包，不是本轮）：在 `0x37A7AC–0x37A804` 加 4 个分支计数（w11==0 / w11==1∧R≠0 / w14==0∧R>2 / w3==0），或直接采 w11/w14/w3/R 直方图；或看 `0x37AB6C` 的 u32 三档相对变化。
- 也可以先粗判：`u32.hist` valid ↑ 但 `invalid_frac` 仍 ~99% ⇒ **不是 w11==0 主因了**，是被 `w3==0`（4×4 邻差一致）或 `w14==0 ∧ R>2` 挡；`u32` 三档 0/1/2 的分布可看质量（0=最好）。
- **不**因 invalid 高就回滚：bypass 生效（v6fail=0/nb7c=v6e）本身是主结论；invalid 是下一段瓶颈。

### 4.4 分支 B：**main 回来但目标不对** → 看 `S+74 / S+B0 / S+D0`

- `S+74`（`y1.s74`）：**main 目标**。基线 last=other5 → 入口哨兵 `0xFF800000` 留着。after 若 main 出现，`s74` 应是 `w28`（`0x388538 stp w1,w28,[S+0x70]`，`out+0x80∈{0,1}` 的 main 才写）。**若 s74 仍 0xFF800000 而 s78h 有 main → 读的末拍是 other 或 main 写点没到**（看 s78h 分布，别只看 last）。
- `S+B0`（`y1.sb0`）：**目标代理**。写者：`0x388A04`（=main 的 S+74=w28）、`0x387F18`（`0x3843B0 out[0]≠0` 时 ← out+4；u237：若 S+74 是哨兵，均值路会把它换成 `S+AC=42081`）、`0x38A290`（arm：=`cam+0xB94` 镜位）、`0x389BCC`（W06=0 不写）、`0x37DC70`（memcpy）。基线 `sb0=42081=sac` → 是哨兵被换 AC 的典型。
- `S+D0`（`y1.sd0`）：**参考/当前（`0x37DCB0` 写，`0x3894CC` 调用）**。基线 41912。
- `S+B0 == S+D0` ⇒ `0x3830A0` 的 fast-path（`0x38332C–0x383338` → `0x383964`）→ **不动、不发命令**（u237 §3.5/§17）。所以要看 **B0≠D0**；基线已经 42081 vs 41912（差 169）。
- 判"目标不对"：`s74` 是否落在 `[sa8,sac]=[9822,42081]`；是否被钳到 `sac`/`sa8`；`s74` 与 `sac/sa8` 的关系；`B0` 是否仍是 AC（=`sac`）而不是合理目标；`B0−D0` 的符号/大小是否对应"该往哪走"。
- 若 `s74` 合理但镜头没动 → 看 `S+B0` 是否被 0x3843B0 的 mean 路覆盖成 AC、或 `B0==D0` 落 fast-path、或 `S+30` 被 clamp；参照 u237 §12–18（`S+B0/S+D0` 与 fast-path）以及 u232 §6–7（T anchor / mode2）。

---

## 5. 后续（本轮不做；只写方案）

- **G3 阈值 150→100（`work/g3thr_100/` 已备好包，verify 83 PASS / 0 FAIL）**：若 after 仍有 87% g3fail → 另一条单变量轮。
  - f0 `0x37B460`（PA `0x4_1CDB1460`）`01407139` `ldrb w1,[x0,#0xC50]` → `810c8052` `mov w1,#0x64`；
    f1 `0x37B4F4`（PA `0x4_1CDB14F4`）`22587139` `ldrb w2,[x1,#0xC56]` → `820c8052` `mov w2,#0x64`；
    8B / 2 desc / 单批 A / window `0x4_1CDB1000..0x4_1CDB3000` / `--flags 1`；payload sha `bc97583159540953…`、patched `e211c29f0fa2b6d3…`。
  - 两 face 的 `x4[0x10]=sp68`、`x4[0x18]=sp74` 都来自同一个 `ldrb` → 阈值 100；通过需 `w16 > 阈值` → `w16∈[101,149]` 通过，**w16==100 仍 fail**；`w26(0x5C51/57)=100`、`v6(0x5C4F/55)=1`、窗口 sp60/sp64 未改；state==9 路（0x37B47C ldrb 0xC70）未改。
  - 命令：`readback_g3thr_100.py --apply --expect old` → `stage_pkg.py --pkg work/g3thr_100/build_g3thr_100.json --apply --flags 1` → 回读 new；回滚 `--apply --revert --flags 1`。详见 `work/g3thr_100/README.md`。
  - 判据：`g3p` 73,324 → 大幅↑、`g3fail` 490,987 → 大幅↓；`w16` 100–149 桶 742,741（方向；桶合计 817,180≠w27p 564,311 的 warning 仍在，不作精确 what-if）；G3 后还有 vA/vC/delta/t/v6 → `vap/vcp/v6e` 跟着↑、`nb7c` 只涨 v6==0 部分、`v6fail` 也会涨、`npatB` 可能↑；`u32 invalid` 看变化。
  - **不要**和 v6gate_skip 同轮投；应在 v6gate_skip 读数出来、决定要改后另起冷启动（或明确以 v6gate_skip 生效后的新基线为 before 做单变量轮）。
- **stage B invalid 分桶**：u232 §5 建议（w11/w14/w3/R 直方图 + s16 值 + found/score pass）→ 下一版 v95nx 或单独小探针。
- **不投**：`0x5C4F/0x5C55` EEP（已证被重载丢失）；G3 阈值同轮；改 v6 阈值/0x714B74 cmp；改 0x714BB8 其它入边；任何多变量轮。

---

## 6. 风险 / 回滚 / 不投清单

### 6.1 风险
1. **诊断性旁路**：v6!=0 元素也被当 VALID（plane0=v4）→ 可能假 s16/错误推镜；**不是产品修法**。若行为变差/花屏 → 立即回滚。
2. **单点 4B text 改**：xref 见 §2.3：无直接入边/字面量/ADRP+ADD；`0x714BB8` 入边 4→3；汇合点/计数不变；两 face 同一站点（一个语义变量）。S9 同构拷贝未改。
3. **I-cache**：必须 `--flags 1`（`ic ialluis`）；回滚也要 `--flags 1`。
4. **v95nx 紧邻 hook**：0x714B6C（V6E）与 0x714B7C（NB7C）会被 v95nx 覆盖（预期）；站点 0x714B78 不在 hook 表；别用旧探针（会覆盖）。
5. **轮间差异**：before 用 eep_v6 轮读数（w27p 564,311）；与更早 `nx_read_60p_rec.json`（834,118）不同 → after 看 **恒等/相对**（v6fail→0、nb7c≈v6e、npatB 不变），别硬比绝对数。
6. **`conclusion` 仍是 `NX_G3_DOM`**：不是失败；G3 是剩下的 87% 主因。
7. 不写 NAND/EEPROM/F 区；不碰 loader/启动区；不做 ROM BACKUP/保存；禁 PLAY+半快门。

### 6.2 回滚
```bash
cd <workdir> && source work/mac/env.sh && PY=.venv-mac/bin/python
$PY work/run_802/stage_pkg.py --pkg work/v6gate_skip/build_v6gate_skip.json --apply --revert --flags 1
$PY work/v6gate_skip/readback_v6gate_skip.py --apply --expect old
```
- 或**拔电池冷启动**（DRAM 清 → app text 从闪存重载；v95nx cave/hooks 也清）。
- **电源周期不是回滚**（DRAM 保留；补丁仍在）。若相机异常：先拔电池。

### 6.3 不投清单
- 未读 v95nx 基线 / 未 `readback --expect old` / live=other → 不投。
- 不同时投 G3 / EEP / 其它补丁；不在 eep_v6 未回滚的 W 上叠加（现已 0101，OK）。
- 不在 v95nx 未清 cave 的旧包上叠加；不混 v95mx/v95pb 旧探针。
- 不用 `--flags 0`；不用 `--offline-final`（单批包要求 ≥2 批，会 FAIL）；不把电源周期当回滚。
- 不把 `nb7c↑` 直接当"AF 修好"（还要看 invalid/s16/S78/S74/SB0/SD0/行为）。
- 不改 `0x714B74 cmp` 或 `0x714BB8` 其它 3 条入边（G3/vA/vC）。

---

## 7. 结果记录模板（跑完填）

| 项 | 值 |
|---|---|
| session/时间 | |
| rb_pre | state=old ctx_ok=True |
| stage 日志 | DONE=? STATUS=? APPLIED=? |
| rb_post | state=new ctx_ok=? |
| v95nx A/B | APPLIED 8/6? cave_ok? probe_hash? |
| `split` | g3fail=?, vafail=?, vcfail=?, **v6fail=?** |
| `nb7c` / `v6e` / `npatB` / `w27p` | ? / 70206? / 17? / 564311? |
| `u32` | hist=?, invalid=?, invalid_frac=? |
| `y1` | s78h=?, s98h=?, sa8=?, sac=?, s74=?, sb0=?, sd0=?, main_n=? |
| 行为 | |
| 结论 | bypass 生效? invalid? main? 下一步? |
| 回滚 | 已回滚? (rb_after=old?) |

---

## 8. 参考

- `work/v6gate_skip/README.md`（包、xref、命令、读回、风险）
- `work/v6gate_skip/{build_v6gate_skip.json,build_v6gate_skip.py,verify_v6gate_skip.py,verify_v6gate_skip.txt,readback_v6gate_skip.py,plan_v6gate_skip.txt}`
- `work/g3thr_100/README.md`（备选 G3 阈值 150→100 的 8B 包；verify 83 PASS）
- `work/round11/eep_v6_nx_read_60p_rec.json`（before；eep_v6 轮，W 回 1）
- `work/round11/eep_v6_eep_w16_plan.md`（eep_v6 / eep_w16 原计划；eep_v6 已证重载丢失）
- `work/round11/gate_block_deep.md`（u231）、`v6_origin.md`（u235）、`elem_stats_deep.md`（u233）、`invalid_s16_deep.md`（u232）、`nx_probe_plan.md`（u234）、`sb0_clamp_hold.md`（u237）
- `work/s9port/probe/v95nx/{README_v95nx.md,build_v95nx.json,read_v95nx.py,stage_v95nx.py}`
- `work/nop_37dce8/build_nop_37dce8.json` / `work/nop_dup_38969c/build_nop_dup_38969c.json`（4B 代码包范本）
