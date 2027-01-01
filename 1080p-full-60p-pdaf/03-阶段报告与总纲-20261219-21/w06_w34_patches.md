# round11 · 两个单变量补丁包：W06 跳过（4 B 代码）+ W34=100（2 B 数据）——构建/验收/决策树

> 2026-12-16｜**纯离线**：只读 `work/compress_pr_app.bin`（V2.7，sha256 `75a4946f2b762f0b…`）、`work/upd_tools/out/v27_plain/18_eep_fix.bin`、`work/eeprom_sd/S5M2XF.bin`、`work/round11/*.md|json`、`analysis/443`/`448`；**未连相机、未运行 `--apply`、未写 NAND/EEPROM**；**只新建** `work/w06_skip/`、`work/w34_100/` 与本文件。
> 地址口径：**file** = app 镜像偏移；app VA = file + `0x1_1CA36000`；app PA = VA + `0x3_00000000`；eep_fix 运行期 RAM 副本 VA `0x1_0F870000` / PA `0x4_0F870000`（443 §0.3、§14）。
> 证据等级：**◆** 逐字节/逐指令/直读｜**◇** 控制流+读数自洽｜**○** 待上机（live 值/行为）。
> 依据：u165 `fastpath_dup_analysis.md`、u159 `pd_value_drive.md`、u163 `work/s9port/probe/v95conv/README_v95conv.md` + `work/round11/conv_probe_plan.md`、u161 `final_config_acceptance.md`、443 §119.47、448 §2.2。

---

## 0. 一页纸结论（先看 8 条）

1. **两包已建好、离线验收通过**：
   - **W06 跳过**（`work/w06_skip/`）：4 B 代码，file `0x389BC4` / PA `0x4_1CDBFBC4`，old word `0x34000060`（LE `60000034`，`cbz w0,#0x11cdbfbd0`）→ new word `0x14000003`（LE `03000014`，`b #0x11cdbfbd0`）。`--flags 1`。`verify` 40 PASS / 0 FAIL；`stage_pkg --plan` rc=0。
   - **W34=100**（`work/w34_100/`）：2 B 数据，**PA `0x4_0F875C34`**（eep RAM 副本 +0x5C34；VA `0x1_0F875C34`），默认 old `0x0050`(80) → new `0x0064`(100)；old 可按 live 用 `--old` 重建。`--flags 0`（数据目标）。`verify` 40 PASS / 0 FAIL；`stage_pkg --plan` rc=0。
2. **W34 的 PA 已证（◆）**：`0x383174 adrp x24` → `0x38355c ldr [x24,#0xfe8]`（literal file `0x383fe8`=`0x1_0F870000`）→ `add +0x4000` → `0x383564 ldrh [x0,#0x1c34]` = VA `0x1_0F875C34`；443 §0.3/§14 给 `eep_fix PA=0x4_0F870000+off`；448 真机在 `0x4_0F875C26` 读到 `0x0708` = 真机 F 区 dump `0x5C26`（静态是 `0x0320`）⇒ 映射与“运行期副本”双重旁证。**live 值/是否被重载仍是 ○**。
3. **新证据（可能改写决策树）**：`eep+0x5C06`（W06）与 `eep+0x5C34`（W34）在**静态 eep_fix 与 2026-12-07 真机 F 区 dump 中分别是 `0x0000` 和 `0x0050`(80)**（两者只差 5 B，均不含 W06/W34；`F_diff.csv`）。
   - 若 60p 期 live 值也如此：**W06=0 ⇒ W06 覆盖本来就不发生（本包 no-op）**；u165 的「47728 只能来自 W06」需改由运行期写入者/其它来源解释。
   - **W34=80（K=80<100）⇒ K>100 过冲假设不成立**；此时投 W34=100 只把步长/速率放大 ~1.25×，**不是过冲修复**。
4. **所以“上机前先读”不是可选步骤，而是决定性步骤**（v95conv IN1 的 `w06/in_w06nz/w34/w34_*`；或服务模式 `snap` 直读 PA）。**live 读数优先于静态/F 区先验**：F 区是持久值，但 W06/W34 位于共享 eep 块，可能存在运行期写者（app 内 0 写点；`0x1_0F870000` 基址也在 `07_postboot1_r`/`09_postboot3_r`/`11_postboot5_r` 出现）。
5. **决策树（速查；详版 §3）**：
   - **live W06≈47728（0xBA70；`in_w06nz>0`）** → 投 **W06-skip**（4 B 代码，`--flags 1`）；每次只此一个变量。
   - **live W34>100（如 0x0241=577）** → 按 live `--old` 重建后投 **W34=100**（2 B 数据，`--flags 0`）。
   - **live W34=80（预期）或 =100** → **不投 W34=100**（80 时投它只是 +25% 增益；100 时已达标）。
   - **live W06=0（预期）** → **不投 W06-skip**（no-op）；47728 若仍出现，重开 47728 来源调查。
   - **W06≠47728 且 W34≈80/100** → 两包都不投；转其它候选（掉点门 C2/C3b、目标漂移/旧 payload、限位/执行链、fast-path/G3、下游）。
   - 若两条都满足（W06≈47728 且 W34>100）：**分两轮、各自冷启动、一次只改一个**；建议先 W06-skip（直接检验目标来源），读判后再 W34=100（或明确只做其中一条）。
6. **期望/判读要点**：
   - W06-skip：投后 IN1 `in_w06eq`（W06==S+B0）应归零；若本拍 pathA 成功，`S+B0` 回到 `out+4∈[A8,AC]`（不再 47728）；若仍 47728/陈旧 ⇒ 别处写回/route B 无 pathA/PD 结果本身问题。行为改善与否是最终判据。
   - W34=100：投后 IN1 `w34` 应=100；in-range 目标 `S+38≈S+B0`、`S+3C`（K=577→100 时）约缩为 1/5.77；若过冲消失 ⇒ K 是放大器；若仍拉风箱 ⇒ 目标/限位/下游。若 live=80 且投了，只预期 `S+38` 0.8res→res、`S+3C` +25%，不是过冲修复。
7. **风险/回滚（两包共同）**：只写 DRAM（app text 或 eep RAM 副本），**不主动写 NAND/EEPROM、不碰 loader/启动区**；`--flags 1` 仅用于代码包（`ic ialluis; dsb; isb`）。回滚 = `--apply --revert`（写回 old）或**拔电池冷启动**（全清；eep RAM 副本从 F 区重载）；**电源周期通常保留 DRAM 补丁，不能当全回滚**（u161 ⑳）。异常（黑屏/掉线/镜头异响/fatal）立即拔电池。W06-skip 风险：若 W06 是正确外部目标，跳过会让 S+B0 陈旧；W34 风险：eep RAM 副本可能被外部重载/缓存（用 IN1 `w34` 与回读判）；live=80 时误投可能更抖；**eep 副本理论上可能被后台保存回写 EEPROM（○；不做 ROM BACKUP/保存/写回，上机前后 `snap` 核对，如实证回写立即停用）**。
8. **未上机项（○）**：live W06/W34、W06/W34 的运行期写者、W34 RAM 写入是否被重载/缓存、两包行为效果。离线验收只证明「地址/字节/分支/窗口/门禁/哈希/plan」正确，不证明运行期有效。

---

## 1. 两包总表（地址/字节/哈希/plan）

| 项 | 包 A：W06 跳过 | 包 B：W34=100 |
|---|---|---|
| 目录 | `work/w06_skip/` | `work/w34_100/` |
| 变量 | 代码：`0x389BC4` 分支 | 数据：`u16[0x0F875C34]` |
| file | `0x389BC4` | `null`（不在 app 镜像） |
| VA | `0x1_1CDBFBC4` | `0x1_0F875C34`（eep_fix 副本 +0x5C34） |
| PA | `0x4_1CDBFBC4` | `0x4_0F875C34` |
| len | 4 B | 2 B |
| old → new（word / bytes） | `0x34000060`→`0x14000003`；`60000034`→`03000014` | 默认 `0x0050`(80)→`0x0064`(100)；`5000`→`6400`（old 可按 live 用 `--old` 重建） |
| 指令/语义 | `cbz w0,0x389BD0` → `b 0x389BD0`：跳过 W06→S+B0 覆盖 | K: 80→100（`x28=(K/100)res`） |
| 依据 | u165 §1.6/§6 候选 1；u159 §2.1；443 §119.47.3 | u165 §3.4/§6 候选 2；u159 §2.5；u163/v95conv；443 §0.3/§14；448 §2.2 |
| 窗口 | `0x4_1CDBF000..0x4_1CDBFC00` | `0x4_0F875000..0x4_0F876000` |
| flags | `1`（代码目标） | `0`（数据目标；`1` 亦无害） |
| `payload_new_sha256` | `0c5df3325736b97538d9c4bb5463d4304568b5938685d64eea9c1d383cf91c26` | `4658d6abbbaf7748c172ed5a3e003cdb8997648f88724834e41f75e54520e142` |
| `patched_app_sha256` | `4013cf1d1d54cbe243a94b7752d0529310ad90bd9c392b9e805fea823c9e633a` | `75a4946f…b333`（app 未变） |
| 额外哈希 | `build_w06_skip.json` sha256 `0e4f28da27415676fe4909f74d81cb5f53147be28f95f5a6952cfd18991e62d6` | `eep_fix_patched_sha256` `7e0d5a2b…c6f386`；`build_w34_100.json` sha256 `fe3376a1889dc465bf022b150b0e3a83daecbf69c7d80e0f31aeb0c986892179` |
| 离线验收 | `verify_w06_skip.py` 40 PASS / 0 FAIL | `verify_w34_100.py` 40 PASS / 0 FAIL |
| `stage_pkg --plan` | rc=0；`批 A：1 desc / 4 B`；win `0x41CDBF000..0x41CDBFC00`；payload sha `0c5df332…` / patched app `4013cf1d…` | rc=0；`批 A：1 desc / 2 B`；win `0x40F875000..0x40F876000`；payload sha `4658d6ab…` / patched app `75a4946f…` |
| 读点/上下文复核 | `0x389BC0 ldrh` 解析到 VA `0x1_0F875C06`/PA `0x4_0F875C06`；`0x389BCC str w0,[S,#0xb0]`；`0x389BDC bl 0x3830A0`（唯一 BL）；无其它分支进入 `0x389BC8..0x389BD0` | `0x38355c ldr [x24,#0xfe8]` + `0x383560 add` + `0x383564 ldrh` → VA `0x1_0F875C34`/PA `0x4_0F875C34`；`0x38356c tbnz` 负支 `0x383a60` 共用同一 x20 |

> 两个 `--plan` 的完整输出见 `work/w06_skip/plan_w06_skip.txt`、`work/w34_100/plan_w34_100.txt`（README 也抄录）。

---

## 2. 上机前只读一步：live W06 / W34（决策输入）

**优先：v95conv 探针 IN1（`0x389BD8`，`0x389BDC bl 0x3830A0` 前一条）**——一次读数同时给出：`in_w06nz`（W06≠0 次数）、`w06`/`w34`/`w24`/`w04` last、`w34_*` 五桶（`≤64/65–99/100/101–200/>200`）、`in_w06eq`（W06==S+B0）、`in_b0eqd0`/`b0gt/b0lt`、`in_s30calc`、`s_b0/s_d0/s_a8/s_ac`、`out_*`（S+38/S+3C/ctx+57C/C/0/6F0/S+28）、`fast_n` 等。按 `work/round11/conv_probe_plan.md` 跑 60p 录制（及 60p 预览/30p 对照）。`read_v95conv.py --apply` 输出 JSON；看 `verdict.conclusion/codes`、`[BAR]`。

**快速直读（服务模式；可选，作为交叉验证）**：
```bash
cd <workdir> && source work/mac/env.sh && PY=.venv-mac/bin/python
# W06 = u16[PA 0x4_0F875C06]（前 2B LE）；W34 = u16[PA 0x4_0F875C34]（前 2B LE）
$PY work/ctl/lumixctl.py snap --addr 0x4_0F875C06 --len 4    # 例 "0000...." → W06=0x0000
$PY work/ctl/lumixctl.py snap --addr 0x4_0F875C34 --len 4    # 例 "5000...." → W34=0x0050=80
```
> PA 映射依据 443 §0.3/§14 + 448 真机 `0x4_0F875C26=0x0708`；`snap` 为 0x48 物理读（不写）。若服务模式预算紧，优先用 v95conv（已在目标点采样，且含 `in_w06nz`/桶）。

**先验（静态 eep_fix + 2026-12-07 真机 F 区 dump）**：
- `W06=0x0000`（静态 & 真机 F 区一致）→ 预期 `in_w06nz=0`、W06 不参与 S+B0。
- `W34=0x0050`=80（静态 & 真机 F 区一致）→ 预期 `w34=80`、`w34_65_99` 桶主；K=80。
- **dump 日期 2026-12-07；此后 F 区是否改动未核（○），以 live 读为准**。
- 但 **live 可能被运行期写者改变**（共享 eep 块；app 内 0 写点；`0x1_0F870000` 在 postboot1/3/5 亦有引用）——以 IN1 live 为准，若 live 与先验冲突，记录并调查写者/模式差异（录制 vs 预览、60p vs 30p）。

---

## 3. 决策树（先读 → 再决定投/不投）

```text
[0] 先只读：v95conv IN1（60p 录制优先）+ 可选 snap 0x4_0F875C06/34
    │   记：w06, in_w06nz, in_w06eq, w34, w34_* 桶, in_n, out_s3c/ctx+c, S+38/ctx+57C, S+B0/D0/A8/AC
    ├─ live W06 ≈ 47728 (0xBA70) 且 in_w06nz>0
    │     → 候选 A：W06-skip（4B 代码，--flags 1）→ 单独一轮 A/B → 读判（§4）
    │       若同时 live W34>100 → 先 A 后 B（两轮、各自冷启动、一次一个变量）
    ├─ live W34 > 100（如 0x0241=577；桶 101-200/>200）
    │     → 候选 B：按 live `build_w34_100.py --old <live>` 重建 → W34=100（2B 数据，--flags 0）→ 单独一轮 A/B（§5）
    │       若同时 live W06≈47728 → 按上条先 A 后 B（或只投一条）
    ├─ live W06 == 0（或 ≠47728）且 live W34 == 80（预期；或 ==100）
    │     → 两包都不投（W06-skip=no-op；W34=100 在 K=80 下只 +25% 步长，不是过冲修复）
    │       · 若 47728 仍出现：重开 47728 来源（运行期 W06 写者 / 0x38A290 / 其它 S+B0 写者 / P5 站时序）
    │       · 转其它候选：掉点门 C2/C3b、目标漂移/旧 payload（P+0xAC/f40）、限位/焦程、fast-path/G3、ctx+6F0/下游执行链
    └─ live W06 ≠ 47728 且 live W34 ≈ 100（任务书原分支）
          → 都不投；转其它候选（同上）
```

**补充判据（来自 u165 已证结构，用于读判）**：
- 若 `fast_n / (IN1−OUT1)` 高 + `in_b0eqd0` 高 → fast-path 主导（B0==D0，目标=当前/限位），不是 W06/W34 单独能解释；看 `S+28`/`S+A8/AC` 是否限位、`S+78`。
- 若 `S+28=2/3` 长期、`ctx+57C` 被钳到 AC/A8、`D0≈AC` → 限位主导；先查目标为何越界（W06/PD/旧值），而不是先改 K。
- 若 `w34` 桶 `=100` 且 `ctx+6F0=1` → `cam+A24` 走 getter 而非 `ctx+C`，转下游执行链。
- 若 `B0` 方向翻号/大幅跳、`P+0xAC` 冻结或旧 payload → 目标漂移/NOP-2 放大，查新鲜度（H5）/`P+0x6C` key-dup；不先动 W06/W34。

---

## 4. 包 A：W06 跳过（4 B 代码）摘要

### 4.1 地址/字节/capstone（◆ 逐字节）
| 项 | 值 |
|---|---|
| site | file `0x389BC4` / VA `0x1_1CDBFBC4` / **PA `0x4_1CDBFBC4`** |
| old | word `0x34000060` / bytes `60 00 00 34` = `cbz w0, #0x11cdbfbd0`（taken → file `0x389BD0`；fall-through `0x389BC8`） |
| new | word `0x14000003` / bytes `03 00 00 14` = `b #0x11cdbfbd0`（target file `0x389BD0`；fall-through 不执行） |
| 上下文 | `0x389BB8 ldr x0,[x25,#0xf08]` → `0x389BBC add x0,#4,lsl#12` → **`0x389BC0 ldrh w0,[x0,#0x1c06]`** → `0x389BC4 cbz` → `0x389BC8 ldr x1,[S]` → **`0x389BCC str w0,[x1,#0xb0]`**（S+B0=W06）→ `0x389BD0 ldr x21,[S]` → `0x389BD4 mov x1,x21` → `0x389BD8 mov x0,x22` → **`0x389BDC bl 0x3830A0`** |
| 地址解析 | x25 page `0x11cdbf000` → literal file `0x389f08` = `0x1_0F870000` → W06 VA `0x1_0F875C06` / PA `0x4_0F875C06` |
| 唯一性 | 全 app `BL 0x3830A0` 仅 `0x389BDC`；无 B/BL/CBZ/CBNZ 进入 `0x389BC8..0x389BD0` ⇒ 补丁后 `0x389BC8/0x389BCC` 不可达 |
| 窗口 | `0x4_1CDBF000..0x4_1CDBFC00`（覆盖 site+4） |
| flags | `--flags 1`：stub 写完 `ic ialluis; dsb; isb`（`work/el3warm/README.md` §3） |

### 4.2 期望/判读
- **投前必须**：`in_w06nz>0` 且 `w06≈47728`（若 W06=0 → no-op，不投）。
- **投后 60p 录制（同探针/同姿势）**：
  - `in_w06eq`（W06==S+B0）应大幅下降/归零；
  - `s_b0`：若本拍 pathA 跑且 `out[0]!=0`，应为 `out+4`（钳在 `[S+A8,S+AC]≈[9822,42081]`），不再 47728；若本拍 route B/未走 pathA/`out[0]==0`，S+B0 可能保留旧值/事件值 → 要结合 `in_s30calc`/`s_b0`/`out_*` 区分；
  - `out_s38/out_ctx57c/out_s28`：目标/步长/限位是否离开越界/钳位；
  - 行为：60p 录制是否不再拉风箱/合焦改善（同姿势 A/B；一次只此一个变量）。
- **判读树**：
  1. `in_w06eq→0` + `S+B0∈[A8,AC]` + 行为改善/不越界 ⇒ W06 覆盖是目标越界主因（支持 u165 候选 1）。
  2. `in_w06eq→0` 但 `S+B0` 仍越界/陈旧/47728 再现 ⇒ 另有 S+B0 来源/PD out+4 本身问题/route B 陈旧（转 PD 来源/写者/事件路径）。
  3. `in_w06eq` 不降/补丁未生效 ⇒ 查写桩/flags/回读、或 W06 在别处又被写入。
  4. `S+B0` 变了但行为不变 ⇒ 目标不是主要矛盾；转 W34/G3/fast-path/限位/下游。

### 4.3 风险/回滚/命令
- 风险：W06 可能是**正确外部目标**（来自其它组件/核）；跳过会让 S+B0 陈旧/错误（尤其 route B 或无 pathA 拍）。静态/F 区 W06=0 提示它更可能是运行期字段：**先读 live + 看 `in_w06eq`/写者**；只作单变量 A/B，不作默认修复。
- 回滚：`--apply --revert --flags 1` 写回 `60000034`；或拔电池冷启动（全清；基线需重建）；电源周期不当全回滚。NAND 零写。
- 命令：
  ```bash
  $PY work/run_802/stage_pkg.py --pkg work/w06_skip/build_w06_skip.json --apply --flags 1
  ```

---

## 5. 包 B：W34=100（2 B 数据）摘要

### 5.1 地址映射/可写性（◆ 映射；○ live/重载）
| 项 | 值 |
|---|---|
| W34 读点 | `0x383174 adrp x24,#0x11cdb9000` → `0x38355c ldr x0,[x24,#0xfe8]`（literal file `0x383fe8`=`0x1_0F870000`）→ `0x383560 add x0,x0,#4,lsl#12` → **`0x383564 ldrh w0,[x0,#0x1c34]`**（VA `0x1_0F875C34`）→ `0x383568 smull x20,w0,w20` |
| VA / PA | VA `0x1_0F875C34` / **PA `0x4_0F875C34`**（`0x4_0F870000 + 0x5C34`） |
| 映射证据 | 443 §0.3（`eep_fix VA=0x1_0F870000+off / PA=0x4_0F870000+off`）、§14（eep_fix 即 F 区）；448 真机 `0x4_0F875C26=0x0708` = 真机 F 区 `0x5C26`（静态 `0x0320`）；app 指令链直读 literal `0x1_0F870000` |
| 静态/真机 F 区值 | `0x5C34`：静态 `0x0050`(80) / 真机 F 区 `0x0050`(80)；`0x5C06`：两者 `0x0000` |
| 写者 | app 内 0 写点（u165）；外部候选：`07_postboot1_r`/`09_postboot3_r`/`11_postboot5_r` 有 `0x1_0F870000` 字面量（○ 是否写 `+0x5C34`） |
| 可写性 | DRAM eep RAM 副本；EL3 写桩窗口 `0x4_0F875000..0x4_0F876000`，`dc civac`+回读；**是否被另一核缓存/周期性重载 ○**（用 IN1 `w34` 与回读双判） |

### 5.2 期望/判读
- **投前**：先读 live W34；**只有 live>100（如 0x0241=577）才按 live 重建并投**。live=80（先验）或 100 → 不投（见 §3）。
- **K 的数学**（正支模拟）：`x28=(K/100)res`；K=80→`res=+5648` 时 x28≈4519；K=100→5648；K=577→≈32589。`S+38=D0+x28`，`S+3C=x28·g/100`（g∈30/32/40）；理想跟随 `e_{n+1}=(1−K/100)e_n`。
- **投后 60p 录制（同探针/同姿势）**：
  - IN1 `w34` 应=100、`w34_100` 桶≈in_n；若仍=old ⇒ 写入未生效/被重载/缓存（§5C）。
  - in-range 目标：`S+38→S+B0`（K=100 时 x28=res）；K=577→100 时 `S+3C`/`ctx+C` 缩为约 1/5.77；K=80→100 时约 +25%。
  - `B0>AC`（如 pg60 47728）：任何 K 下 `S+38` 都被钳到 42081；K 只改 `S+3C` 速度 ⇒ 若 live=577 且行为改善，说明 K 放大步长/限位振荡；若 live=80 仍改 100，不预期改善。
  - 行为：过冲/拉风箱消失/减弱 ⇒ K 是放大器（H-K 支持）；仍拉风箱 ⇒ 目标（W06/PD/限位）或下游是主因。
- **若 W34 被外部覆盖/重载（C 段）**：写后回读 PA=100 但 IN1 `w34` 仍=old，或 PA 读回又变 old ⇒ 共享块被重写；短窗口读/确认重载时机；频繁重写则本数据包不可行 → 改读点（代码强制）或跳过本候选。

### 5.3 风险/回滚/命令
- 风险：**live=80 时误投**（只 +25% 步长，不是过冲修复，可能更抖）；RAM 副本被重载/缓存；app 外写者；不主动写 NAND/EEPROM（数据仅 DRAM）；**eep RAM 副本按 443 §0.3 注为“写的是 EEPROM”，理论上可能被后台保存回写——不做服务模式 ROM BACKUP/保存/写回，上机前后 `snap` 核对；如实证回写立即停用（○）**。
- 回滚：`--apply --revert --flags 0` 写回 old；或拔电池冷启动（eep RAM 副本从 F 区重载=80）；电源周期不当全回滚；**不做服务模式 ROM BACKUP/写回**。
- 命令：
  ```bash
  # live != 80 时按 live 重建（示例 0x0241）
  $PY work/w34_100/build_w34_100.py --old 0x0241
  $PY work/w34_100/verify_w34_100.py
  $PY work/run_802/stage_pkg.py --pkg work/w34_100/build_w34_100.json --apply --flags 0
  ```

---

## 6. 上机顺序 / 安全 / 回滚（两包通用）

**顺序（每轮各自冷启动；一次只改一个功能变量）**：
1. 拔电池冷启动 → 服务模式 `04DA:2370` → G1 装 EL3 写桩（`RESULT: PASS`）。
2. 装 round11 最小基线（`361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 → NOP-2`；命令见 `conv_probe_plan.md` §3.2）。
3. **只读轮**：装 `v95conv`（按 `conv_probe_plan.md`；冷启动/门禁）→ 60p 录制（同姿势；AF-C/目标动/F1.8）→ 读 IN1 `w06/in_w06nz/w34/w34_*` 等。按 §3 决策树决定是否投 A/B。
4. **A/B 轮（仅当决策树命中）**：冷启动 → 基线 →（可同 boot 装 v95conv 作观测；探针是只读）→ 投 **一个**包：
   - W06-skip：`stage_pkg.py --pkg work/w06_skip/build_w06_skip.json --apply --flags 1` → 触发（快门/短录）→ 读 `DONE=0x5A5AA5A5 STATUS=0 APPLIED=1`、回读 OK → 60p 录制 → 读 IN1/行为对比。
   - W34=100：先按 live 重建（若非 80）→ `stage_pkg.py --pkg work/w34_100/build_w34_100.json --apply --flags 0` → 触发/回读 → 60p 录制 → 读 IN1/行为对比。
5. 若两包都需试：**分开两轮**（各自拔电池冷启动/重建基线/重读 pre-value），不要同 boot 叠投；每轮结束后回滚或冷启动清场。

**安全**：
- 只写 DRAM（W06=app text 4 B；W34=eep RAM 副本 2 B）；`stage_pkg` 写前门禁 live∈{old,new}、写后逐字节回读；**不写 NAND**（`/dev/nvmd0` 不碰）、不写 loader/启动区/program#0/compress_pr；不做 ROM BACKUP→EEPROM 写回。
- 不运行 `--apply` 以外的裸写；不跑 PLAY+半快门；异常（黑屏/掉线/震动/镜头异响/fatal/录像报错）立即拔电池。
- **回滚**：`--apply --revert`（写回 old）或拔电池冷启动；电源周期（不拔电池）通常保留 DRAM 补丁（u161 ⑳），不能当全回滚；基线也需重建。**W06 的 `--flags 1` 必须带**；W34 数据用 `--flags 0`（`1` 亦无害）。
- 与旧探针/包：W06 site `0x389BC4` 与 v95conv IN1 `0x389BD8` 不冲突；W34 数据与探针无冲突；但 `v95conv` 与 `v95exit` 等旧 cave 同址互斥（按其 README：旧包 live 一律拒绝、必须拔电池冷启动）。

---

## 7. 对 u165 结论的再评估（新证据带来的修正）

| u165 结论 | 本包复核/新证据 | 状态 |
|---|---|---|
| 60p 目标 `S+B0=47728` **只能**来自 `W06=u16[0x0F875C06]=47728`；PD 路径被绕过 | 静态/2026-12-07 真机 F 区 `0x5C06=0x0000`；app 内无写者 ⇒ 若 live W06=0，该推断**不成立**；若 live W06=47728，则必有运行期写者（postboot1/3/5 候选）或其它未定位 S+B0 来源 | **条件性**（live W06 决定）；先读 live |
| 候选 1：`0x389BC4 cbz w0,0x389BD0` → `b 0x389BD0`（old `0x34000060`→new `0x14000003`） | ◆ 逐字节/分支目标/上下文/BL/分支入口复核通过；`b` 目标=file `0x389BD0`；old/new 目标一致；无其它入口进 `0x389BCC` | **编码与语义已证**；行为/必要性 ○（live W06=0 时 no-op） |
| 候选 2：`W34=u16[0x0F875C34]`；写者可能在别组件/核/运行期 | ◆ 映射到 eep RAM 副本 PA `0x4_0F875C34`；静态/真机 F 区值均=80（K=80）；运行期写者/重载 ○；app 外 `0x1_0F870000` 引用在 postboot1/3/5 | **PA/值已证**；K>100 假设在 live=80 时不成立；live=577 待读 |
| `W34>100` 是过冲首选候选（K≈577） | 静态/F 区 W34=80 ⇒ 若 live=80，K>100 假设被 F 区证据削弱；只有 live>100 才成立 | 降级为「需 live>100 读数支持」 |
| 跳过 W06 后 `S+B0` 回到 `out+4`（PD 结果） | 仅当本拍 pathA 执行且 `out[0]!=0` 成立；route B/无 pathA 时 S+B0 可能保留旧值/事件值（`0x38A290`） | **需加条件**；判读见 §4.2 |
| NOP-2 放大/目标+限位解释 | 仍成立；两包都不投时优先转目标漂移/限位/掉点门 C2/C3b/fast-path/G3/下游 | 维持 |

**若 live 读数与 F 区先验一致（W06=0、W34=80）**：本任务的两包都**不投**；下一步应优先：
1. 解释 `P5 S+B0=47728` 的来源：查运行期 W06 写者（postboot1/3/5，`0x1_0F870000` 引用）、`0x38A290` 事件路径、`0x387F18` 的 out+4 是否在隐藏支未钳位、以及 P5 采样事件与 P7 的时序；可用 v95conv IN1 `in_w06nz/s_b0/out_s38` 同拍序列分辨。
2. 若 fast-path 主导（`fast_n≈main_exit`、`in_b0eqd0` 高）：查 `S+28`/`S+A8/AC` 限位、`S+78`、`S+54/S+58`（G3）与 `S+20`；`0x389BD0` 站同时采 `S+0/S+20/S+28/S+54/S+58/S+DB`（u165 §2.2）。
3. 掉点门 C2/C3b：按 u162 的 Y2/Y3/Y4a/Y4b（`0x389AF0` S+78/S+6D/S+98、`0x38962C`、`0x3824F4` D+0x56）与 2×2（60p/30p × 录制/预览）判。
4. 限位/执行链：`D0≈AC`、`S+28=2/3`、`ctx+6F0=1`（`cam+A24` getter）与 `0x364350/0x79E9D0/CSIO` 下游（u157/u159/u161）。
5. 若 live W06=0 但 `S+B0=47728` 无法归因，重复 u165 的 S+B0 写者扫描（全镜像 + 间接指针/表），并考虑 P5 的 `47728` 是否为 `S+74`（原始区值）被误当 `S+B0`（u159：pg60 `S+74` 也=47728；两字段同值但写点不同）——需同拍同时采 `S+B0` 与 `S+74` 判别。

---

## 8. 证据索引 / 复跑 / 产物

**产物**：
- `work/w06_skip/`：`build_w06_skip.py`、`build_w06_skip.json`、`verify_w06_skip.py`、`verify_w06_skip.txt`、`plan_w06_skip.txt`、`README.md`
- `work/w34_100/`：`build_w34_100.py`、`build_w34_100.json`、`verify_w34_100.py`、`verify_w34_100.txt`、`plan_w34_100.txt`、`README.md`
- 本文件：`work/round11/w06_w34_patches.md`

**复跑**：
```bash
cd <workdir>
PY=.venv-mac/bin/python
# 离线构建+验收+plan
$PY work/w06_skip/build_w06_skip.py && $PY work/w06_skip/verify_w06_skip.py
$PY work/w34_100/build_w34_100.py && $PY work/w34_100/verify_w34_100.py
$PY work/run_802/stage_pkg.py --pkg work/w06_skip/build_w06_skip.json --plan
$PY work/run_802/stage_pkg.py --pkg work/w34_100/build_w34_100.json --plan
# 若 live W34 != 80：按 live 重建（示例 0x0241）
$PY work/w34_100/build_w34_100.py --old 0x0241 && $PY work/w34_100/verify_w34_100.py
```

**关键证据位置**：
- u165 `work/round11/fastpath_dup_analysis.md` §1.6/§2/§3.4/§6；u159 `work/round11/pd_value_drive.md` §2；u163 `work/s9port/probe/v95conv/README_v95conv.md` + `work/round11/conv_probe_plan.md`。
- 443 `analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md` §0.3（地址口径）、§14（eep_fix=F 区）、§119.47.3（PD 驱动链）。
- 448 `analysis/448-全系统只读方案.md` §2.2（`0x4_0F875C26` 真机读）。
- 静态 eep_fix：`work/upd_tools/out/v27_plain/18_eep_fix.bin`（sha256 `43a58802…`）；真机 F 区：`work/eeprom_sd/S5M2XF.bin`（sha256 `11da0a59…`，2026-12-07）+ `work/eeprom_sd/F_diff.csv`。

---

## 9. 边界与未决

1. **未上机**：live W06/W34、两包写入/回读/行为、W34 RAM 副本是否被重载/缓存、W06 运行期写者，均 ○。
2. **W06=0 先验的边界**：F 区是持久值；W06 运行期可能被外部组件写入（app 内 0 写点；postboot1/3/5 有 eep 基址引用）。**只有 v95conv IN1 的 `in_w06nz/w06` 能判**；`snap 0x4_0F875C06` 在服务模式（非 AF 运行期）读到的 0 不能排除录制期被写。
3. **W34 RAM 副本可写性**：映射与 PA 已证，但对运行中 app 的实际可见性/是否被重载需上机回读 + IN1 双判；若被频繁重写，需改读点（代码强制），不在本包范围。
4. **W34=100 的“old”值**：默认 0x0050 按静态/真机 F 区；**若 live 不同，必须 `--old` 重建**（stage_pkg 门禁会拒绝不匹配的 old，不会误写）。重建后 `old_hex`/`eep_fix_patched_sha256`/JSON 哈希变化，`new_hex=6400`/`payload_new_sha256` 不变。
5. **行为归因仍需同姿势/同配置/2×2/探针**：W06-skip/W34=100 的判读依赖 v95conv 同拍字段与行为对照；单轮 last 读数不能定因（u160/u161 的教训）。
6. **与 u165 的 P5 数据口径**：`P5` 是 `0x3830B4` 入口 last；`P7` 是 `0x3894EC`；两者非同时刻。若 `S+74=47728` 与 `S+B0=47728` 同值，需同拍同时采 `S+B0`/`S+74` 以排除“把 S+74 当 B0”的读错（u159 已指出 pg60 两者巧合相等）。

*本文件只写 `work/round11/w06_w34_patches.md`；新建 `work/w06_skip/`、`work/w34_100/`；未改其它已有文件/包/文档；全程离线：未连相机、未运行 `--apply`、未写 NAND/EEPROM。*
