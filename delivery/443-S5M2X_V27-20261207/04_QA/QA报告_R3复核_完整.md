# 443 数据集第三轮独立复核 QA 报告（R3-H）

> 复核人：`r3-qa`（独立子代理，未参与 00–08 各领域行生成）
> 任务：`task-16`（R3-H 独立交叉复核）
> 复核对象：`analysis/443-data/00-base/master_rows.csv`、各领域 `rows.csv`、`work/` 下本地工件
> 交付物目录：`analysis/443-data/90-qa/r3/`（本报告 + sample.csv + r3rows.csv + fixes.csv + fixes_full.csv + fullscan.json + qa_r3.py）
> 合规：只读本地工件；未写密钥、未涉及敏感机型细节、未上传。

---

## 0. 一句话结论

**master 级数据在抽样与全量自动检查下基本干净（抽样 120 行 HIT 98 / NA 22 / 矛盾 0；930 条寄存器行 100% 可在本地语料命中），但“源 rows.csv”与“规范化 master”之间仍有 3700+ 处地址数值不一致（R2 双前缀等），一旦从源 CSV 重建 master 会回归；另有 2 条 master 遗留 VA 错误（SW-0376 / SW3-0010）与 3 条 08b 地址不一致（CLK-0141/0142/0146）需要回填。**

---

## 1. 复核基线（重要）

| 层 | 行数 | 说明 |
|---|---:|---|
| `00-base..07-sw` 七个领域目录（4009 行基线） | 4009 | 第一、二轮产物；本轮“每领域 15 条”抽样只从这个基线取 |
| `08a-pmic` | 102 | R3 新增 |
| `08b-clock` | 163 | R3 新增（rid 已由 HW-* 改为 CLK-*） |
| `08c-audio` | 70 | R3 新增 |
| `08d-usb` | 100 | R3 新增（rid 已由 IO-* 改为 IO6-*） |
| `08e-awb` | 62 | R3 新增 |
| `08f-video` | 70 | R3 新增（rid 已由 MED3-* 改为 VID-*） |
| `08g-exif` | 97 | R3 新增 |
| **当前 master_rows.csv** | **4673** | 4009 + 664（R3 七目录）；报告完成时点 |

- 抽样统计基线 = **4009 行（00–07）**；R3 的 664 行单独全量复核，不混入“每领域 15 条”的抽样分母。
- 置信度分布（master 4673）：`◆` 3928 / `◇` 548 / `○` 197。
- 带任一可核坐标（file_offset / VA / PA / 非空 register）的行：**4319 / 4673 = 92.4%**。

---

## 2. 方法

### 2.1 抽样（每领域 15 条，共 120 条）

- 从 master_rows.csv 中按“该 rid 的源目录”分领域，每领域用固定种子 `443+i` 随机抽 15 行（8 领域 × 15 = 120）。
- 逐条回查：
  1. `file_offset` 是否在对应本地文件范围内、窗口是否非零；
  2. `va/pa` 是否满足 CANON 公式（app：`VA=file+0x1_1CA36000`、`PA=VA+0x3_00000000`；RTOS：`VA=file+0x1_0F926000`）；
  3. `register` 十六进制地址是否在 DTB / REGS.csv / GPL 源 / DRIVER_INVENTORY / MEM_MAP / 反汇编 / app 内 0x1xxxxxxx 字面量中命中；
  4. 结构性字段（SDM/VdOut/UPD/loader1 env/program table/NAND logical）按对应本地 CSV/TOC 对值；
  5. `evidence` 中 `work/…`、`analysis/…` 路径与 `R\d+` 报告号是否本地可解析；
  6. 同一 rid 的源 rows.csv 与 master 是否有数值漂移（记录在 sample.csv 的 `source_diff_vs_master`）。

### 2.2 R3 新增行（664 条）

- 08a–08g 七目录 rows.csv 出现后，**全量 664 行逐条**用同一验证器复核（重点 ◆ 行），统计按目录给出；不抽样。
- 额外做 rid 冲突检查：R3 与 00–07 的 rid 交集，以及 R3 内部重复。

### 2.3 全量自动扫描（4673 行）

- rid 唯一性、18 列完整性、workflow/lane/layer/confidence 枚举。
- 36-bit 地址写法、file_offset 越界、VA/PA 公式、PA 误填 file_offset。
- 全库寄存器地址本地命中率。
- evidence 路径/报告号可解析率。
- 源 rows.csv 与 master 数值漂移统计。
- 覆盖缺口：每 workflow 行数/地址行数、每领域行数。

### 2.4 本地复核语料

| 类别 | 工件 |
|---|---|
| UPD 明文 | `fw/S5m2XV27.bin`（179,207,168 B；头 0x200、58×92 B TOC） |
| 解包组件 | `work/upd_tools/out/v27_plain/`（59 个：loader1/program/postboot*/eep_fix/…） |
| app | `work/compress_pr_app.bin`（36,160,000 B） |
| RTOS | `work/unpacked/rtos/rtos.bin`（1,726,976 B） |
| kernel / U-Boot / DTB | `work/unpacked/kernel/Image`、`uboot/uboot.bin`、`dtb/devicetree.dts` |
| 表/寄存器 | `work/regtable/REGS.csv`（741 行）、`work/rtos/MEM_MAP.csv`（189 行）、`work/machinemap/*.csv` |
| 符号 | `work/unpacked/kernel/kallsyms.csv`（72,706） |
| 描述符 | `work/unpacked/rtos/descriptor_objects.csv`（998） |
| 反汇编 | `work/unpacked/rtos/rtos.dis`、`uboot/uboot.dis` |
| GPL 源 | `work/oss/panasonic/linux-4.19.124/drivers/**`（112,190 个十六进制常量） |
| rootfs | `work/unpacked/rootfs0|1/manifest.csv` |
| app 字面量 | 对 app 全量 4 B 对齐扫描得到的 0x1xxxxxxx 字面量集合（165,651 个） |

### 2.5 判定口径

- **HIT**：至少 1 条坐标/值核对命中，且无矛盾；
- **MIXED**：至少 1 条命中 + 至少 1 条矛盾；
- **FAIL**：只发现矛盾；
- **NA**：该行没有任何可自动核对的坐标/结构锚点（多为语义行、报告引用行）。
- “可核坐标行命中率”= HIT / 有坐标的行；“NA”不计入分母。

---

## 3. 抽样结果（120 行）

### 3.1 总表

| 领域 | 抽样 | HIT | NA | MIXED | FAIL |
|---|---:|---:|---:|---:|---:|
| 00-base | 15 | 15 | 0 | 0 | 0 |
| 01-container-boot | 15 | 11 | 4 | 0 | 0 |
| 02-hw | 15 | 15 | 0 | 0 | 0 |
| 03-sensor-isp | 15 | 14 | 1 | 0 | 0 |
| 04-af | 15 | 10 | 5 | 0 | 0 |
| 05-media | 15 | 15 | 0 | 0 | 0 |
| 06-io | 15 | 3 | 12 | 0 | 0 |
| 07-sw | 15 | 15 | 0 | 0 | 0 |
| **合计** | **120** | **98** | **22** | **0** | **0** |

- **可核坐标行命中率：98/98 = 100%**（22 条 NA 均是无坐标行，见 §3.4）。
- 抽样中未发现新的地址/偏移矛盾；R2 遗留的源 CSV 数值问题由全量漂移扫描单独统计（§4.5）。

### 3.2 抽样命中的核对类型（按行计，可多类）

| 核对锚点 | 命中行数 |
|---|---:|
| evidence 工件可解析 | 74 |
| `file_offset` 在文件内且非零 | 52 |
| app/RTOS VA 公式 | 41 |
| app/RTOS PA 公式 | 41 |
| register 十六进制地址本地命中 | 21 |
| SDM 字段（sdm_compare.csv） | 14 |
| VA→file 反查 | 9 |
| descriptor_objects 对象 | 9 |
| UPD TOC 记录（abs/size/logical/flags） | 8 |
| U-Boot env 变量 | 7 |
| UPD 头部 file_offset | 5 |
| VdOut 字段（vdout_compare.csv） | 5 |
| UPD 头部值 | 4 |
| program 子镜像表 | 3 |
| rootfs manifest 文件 | 3 |
| app 指令→MMIO（REGS code_write_off） | 3 |
| register 名文本命中 | 2 |
| NAND logical ↔ UPD TOC | 1 |

### 3.3 抽样中的“疑似矛盾”清零过程（工具自检）

抽样初版曾报 2 条 MIXED，复核后均为**验证器自身口径问题**，不是数据错误：

1. `MED2-0475`（`VdOut[9]+08`）：`work/machinemap/vdout_compare.csv` 同时含 S5 与另一机型两种 model，验证器初版按 idx 建字典时被后者行覆盖，误报 `0x0`；改为只取 `model==S5` 后行值 `0x1` 与 S5 表一致 → HIT。**同类问题也适用于 sdm_compare / movie_lists / movie_60p / tg_compare，验证器已统一过滤 model=S5。**
2. `MED5-0007`（register=`AUDIO_IC_LHPF_REGISTER`）：这是“字符串锚点标签”，不是数据字节；初版按“文件内字节必须出现该标签”判 FAIL，实际该行 file_offset 的 64 B 窗口非零且 VA/PA 均符合公式。改为“大写标签→文本语料/证据语料命中，否则 NA”后 → HIT。

### 3.4 NA 行构成（22/120）

- 06-io 12 条：USB 标准/命令名/端口号/文件系统概念行，无本地地址锚点（CMD0/CMD8/EP1/udp/67,68 等）。
- 01-container-boot 4 条：PMIC 型号未定（○）、UPD 更新器概念行、SD 盲刷包名行等。
- 04-af 5 条：AF 模式（AFS/AFC/MF）与镜头协议语义行。
- 03-sensor-isp 1 条：`ISP R2Y` 组件行的 `file_offset` 实为寄存器地址（`0x16302480`），当前 schema 下无法归入 file/VA/PA（口径类问题，见 §6-C10）。
- 其余 0 条。

---

## 4. 全量扫描结果（4673 行）

### 4.1 完整性

| 检查 | 结果 | 说明 |
|---|---|---|
| 总行数 | ✅ | 4673（4009 基线 + 664 R3） |
| rid 唯一 | ✅ | 重复 0（含 R3 与旧数据交集） |
| workflow 合法 | ✅ | 17/17，非法 0 |
| lane 合法 | ✅ | 非法 0 |
| confidence 合法 | ✅ | 非法 0 |
| meaning/evidence 非空 | ✅ | 空 0 |
| 18 列顺序 | ✅ | 各目录 rows.csv 一致 |

### 4.2 地址口径

| 检查 | 结果 | 说明 |
|---|---|---|
| 36-bit 地址写法 | ✅ | master 内 0 条缺少下划线的 36-bit 值（规范化已生效） |
| app/RTOS VA/PA 公式（master） | ✅ | master 内 app/RTOS 行公式不一致 0 条（fix_addr 已按 file_offset 重算） |
| `file_offset` 填 PA（master） | ✅ | 0 条（build_atlas fix_addr 已清空 12 条） |
| `file_offset` 填 PA（源 CSV） | ⚠️ | **12 条**：HW-1035/1036/1037/1038/1040/1041、MED-0016/0017/0028、SW-0354/0356/0357 |
| master 遗留 VA 错误 | ⚠️ | **2 条**：SW-0376、SW3-0010（`0x1_11D553A0` 落在 MEM_MAP `hole_B`，应为 `0x11D28B3A0`） |

### 4.3 寄存器本地命中率

| 指标 | 数值 |
|---|---:|
| master 中 register 含 ≥6 位十六进制地址的行 | 930 |
| 在 DTB / REGS.csv / GPL / DRIVER_INVENTORY / MEM_MAP / dis / app 字面量中命中 | 930 |
| 命中率 | **100%** |

> 命中口径：先查精确地址，再查 4 KiB/64 KiB/1 MiB 对齐基址；app 侧补了“0x1xxxxxxx 字面量集合”，可覆盖 R2Y/DISP 等由 `adrp+add` 构造的地址（例如 `0x16300048` 命中 app 字面量）。该检查证明“地址在本地有锚点”，**不等于**寄存器语义已验证。

### 4.4 evidence 可解析性

| 指标 | 数值 |
|---|---:|
| master 中无法解析的 evidence 路径/报告号引用 | 47 处 |
| 主要来源 | 08d-usb 的短名/外链式引用（`analysis/08-PTP…`）；08c/08f 的证据带行号或 `x…` 后缀写法；个别 `analysis/236-a` 这类“短报告号” |

### 4.5 源 rows.csv 与 master 的数值漂移

| 项目 | 数量 |
|---|---:|
| 数值不一致 va | **2011** |
| 数值不一致 pa | **1698** |
| 数值不一致 file_offset | **12** |
| 数值不一致 component | **1** |
| 仅格式不一致（下划线） va / pa | 297 / 316 |
| 仅 master 有（R3 664 行） | 664 |

根因（与生成器源码核对）：

1. `gen_extra_rows.py` 的 `app_va/app_pa`：`"0x1_%X" % (off+0x11CA36000)` → **双前缀**，多出 `0x10_00000000`（VA）/`0x40_00000000`（PA）；影响 SEN2 168 行、SW2 998 行、MED2 的 VA 行等。
2. `gen_gap_rows.py` 的 `app_pa`：`"0x4_%X" % (off+0x4CA36000)` → PA 多 `0x300000000`；影响 AF3 26 行等。
3. `add_more_rows.py` 中手写的 `va="0x1_11D…"` 系列（MED3/AF2/IO2/SW3/SEN3/BOOT2）同属双前缀错误。
4. `build_atlas.py::fix_addr()` 在生成 master 时按 file_offset 重算、清 PA、修格式，因此 **master 是干净的，源 CSV 是脏的**；一旦有人绕过 build_atlas 直接合并源 CSV，会立刻回归 2011/1698 条错误。

---

## 5. R3 新增行复核（664 行）

### 5.1 分目录统计

| 目录 | 行数 | ◆ | HIT | MIXED | NA | FAIL | ◆ 占比 |
|---|---:|---:|---:|---:|---:|---:|---:|
| 08a-pmic | 102 | 90 | 101 | 1 | 0 | 0 | 88% |
| 08b-clock | 163 | 135 | 157 | 5 | 1 | 0 | 83% |
| 08c-audio | 70 | 62 | 65 | 5 | 0 | 0 | 89% |
| 08d-usb | 100 | 96 | 77 | 21 | 1 | 1 | 96% |
| 08e-awb | 62 | 37 | 58 | 0 | 4 | 0 | 60% |
| 08f-video | 70 | 58 | 44 | 4 | 22 | 0 | 83% |
| 08g-exif | 97 | 80 | 54 | 0 | 43 | 0 | 82% |
| **合计** | **664** | **568** | **556** | **36** | **71** | **1** | **86%** |

- 可核坐标行命中率：**(556)/(556+36+1) = 93.8%**（NA 71 条为无坐标/仅文字行）。
- **R3 真实坐标矛盾仅 4 条**（全部在 08b，见 §5.2）；其余 32 条 MIXED 与 1 条 FAIL 都是 evidence 引用/路径问题（§5.3）。

### 5.2 R3 需要修的坐标问题（P1）

| rid | 字段 | 现值 | 按 file_offset 期望 | 差 |
|---|---|---|---|---:|
| CLK-0141 | va / pa | `0x1_0F956EF0` / `0x4_0F956EF0` | `0x10F957EF0` / `0x40F957EF0` | 0x1000 |
| CLK-0142 | va / pa | `0x1_0F956F50` / `0x4_0F956F50` | `0x10F957F50` / `0x40F957F50` | 0x1000 |
| CLK-0146 | va / pa | `0x1_0F9D1478` / `0x4_0F9D1478` | `0x10F9D4478` / `0x40F9D4478` | 0x3000 |
| CLK-0134 | file_offset | `0x23C`（loader1 窗口全零） | 待回查（可能指向 0x0820… 的 header/零区） | — |

> 前三条的 VA 与 PA 仍互差 `0x3_00000000`，但与 file_offset 不差配；两种修法二选一（改 VA/PA 或改 file_offset），需 08b 作者按反汇编地址确认。CLK-0134 建议补一句“该窗口为 loader1 头部零区”的说明，否则 ◆ 可信度与字节证据不匹配。

### 5.3 R3 的 MIXED / FAIL 构成（非坐标错误）

| 目录 | 条数 | 原因 |
|---|---:|---|
| 08d-usb | 21 | evidence 引用“短名/外链路径/带行号”不可解析，例如 `analysis/08-PTP…`、`analysis/exploit`、`analysis/work/exploit/…`；另有 IO6-0032 的组件目录路径本地不存在 |
| 08c-audio | 5 | evidence 写成 `08c-audio/evidence/key string dump` 等“含空格描述”的路径 |
| 08f-video | 4 | evidence 路径拼接错误：`rtos_descriptor_tables.csv=file`、`strings.txtx5795F0–0` |
| 08a-pmic | 1 | evidence 用短报告名 `analysis/236-a`（本地文件名为 `236-a-上电时序.md`） |
| 08d-usb | 1 (FAIL) | `IO6-0060` 证据 `dist/…/object_list.json` 不属于 `work/`、`analysis/` 体系，本机不存在 |

### 5.4 R3 本轮已解决的历史问题（复核确认）

| 问题 | 处理 | 复核结果 |
|---|---|---|
| 08d-usb rid `IO-0001..IO-0100` 与 06-io 撞 29 个 | 已改为 `IO6-*` | ✅ 全库 0 冲突 |
| 08f-video rid `MED3-0001..0070` 与 05-media 撞 21 个 | 已改为 `VID-*` | ✅ 全库 0 冲突 |
| 08b-clock rid `HW-0001..0163` 与 02-hw 撞 163 个 | 已改为 `CLK-*` | ✅ 全库 0 冲突 |
| 08d-usb 15 行 file_offset 填 VA（`0x401b30` 等） | 已按 ELF PT_LOAD 改为 file offset | ✅ 抽样该批全部 HIT |
| 08a `va == pa`（VA 列填 PA）3 行 | 已修 | ✅ 08a 101/102 HIT |
| legacy `eep_fix` VA 基址 `0x10FA38000` → `0x1_0F870000` | master 重建时已修 | ✅ master `master_eep_va_bad` 为空 |

---

## 6. 矛盾清单（按严重度，Top）

| # | 现象 | 影响 | 状态 |
|---|---|---|---|
| C1 | 源 rows.csv 的 R2 双前缀：2011 条 va、1698 条 pa 与 master 不一致（SEN2 168 / SW2 998 / MED 系列 / AF3 PA 等） | 从源 CSV 重建 master 会回归 | **待回填源 CSV（P2）**；master 当前干净 |
| C2 | `gen_gap_rows.py` app_pa 多加 `0x300000000`（AF3 等 26 行） | 源 CSV PA 全错 | 待回填（P2） |
| C3 | `add_more_rows.py` 手写 `0x1_11D…` 系列（约 80 行） | 源 CSV VA 双前缀 | 待回填（P2） |
| C4 | SW-0376 / SW3-0010：`0x1_11D553A0` 落在 MEM_MAP `hole_B`；`rec_test_main=0x8553A0` → 应为 `0x11D28B3A0` | 2 条 master VA 错 | **P1 修复建议已写** |
| C5 | CLK-0141/0142/0146：VA/PA 与 file_offset 差 0x1000/0x3000 | 3 条 08b 坐标错 | **P1 修复建议已写** |
| C6 | 旧 `eep_fix` 行 VA 基址（`0x10FA38000`） | 3 行（SEN-0033、AF-0004/0005） | master 已修正；源 CSV 仍待回填（P2） |
| C7 | 12 行 `file_offset` 填 PA（HW-1035… / MED-0016… / SW-0354…） | file_offset 口径错 | master 已清空；源 CSV 待回填（P2） |
| C8 | 08d-usb 15 行 file_offset 填 VA | 已改 | ✅ 已解决 |
| C9 | 08d/08f/08b rid 冲突（29/21/163） | 已改 `IO6/VID/CLK` | ✅ 已解决（但新前缀不在 schema 表，见 C10） |
| C10 | schema 偏差：layer 出现 `user` 84、`fs` 5、`hw` 6（合法枚举外）；rid 前缀出现 `CLK/IO6/VID` | 生成器/下游按枚举过滤会丢行 | 建议扩 schema 或改映射（P2/P3） |
| C11 | 03-sensor 源 CSV 中 `SEN-0001..0009` 等 VA 偏差（master 已按公式修正） | 源 CSV 与 master 不一致 | 已含在 C1 统计内（P2） |
| C12 | 05-media `MED2-0475` 一度被判 VdOut 矛盾 | 实为验证器混用两种机型行 | ✅ 工具已修；数据无误 |

---

## 7. Top 缺口

### 7.1 每领域行数未达原任务书下限（4009 基线）

| 目录 | 现有行数 | 原任务下限 | 缺口 |
|---|---:|---:|---:|
| 01-container-boot | 93 | ≥220 | **-127** |
| 03-sensor-isp | 296 | ≥300 | -4 |
| 04-af | 58 | ≥200 | **-142** |
| 06-io | 74 | ≥220 | **-146** |
| 02-hw / 05-media / 07-sw / 00-base | 1212 / 743 / 1435 / 98 | ≥300/300/300/— | 达标 |

### 7.2 每 workflow 地址覆盖（master 4673 行）

| WF | 行数 | 有坐标 | 覆盖率 | 备注 |
|---|---:|---:|---:|---|
| WF01 | 98 | 84 | 86% | — |
| WF02 | 84 | 52 | 62% | 部分启动阶段为语义行 |
| WF03 | 194 | 191 | 98% | — |
| WF04 | 529 | 492 | 93% | — |
| WF05 | 654 | 650 | 99% | — |
| WF06 | 31 | 21 | 68% | 薄 |
| WF07 | 120 | 87 | 73% | 模式/镜头语义行多 |
| WF08 | 126 | 108 | 86% | — |
| WF09 | 454 | 427 | 94% | — |
| WF10 | 622 | 621 | 100% | — |
| WF11 | 130 | 114 | 88% | — |
| WF12 | 32 | 6 | **19%** | NAND/SD 分区语义行多 |
| WF13 | 142 | 104 | 73% | PTP 数据集字段多 |
| WF14 | 1357 | 1356 | 100% | — |
| WF15 | 60 | **0** | **0%** | init/进程行无地址 |
| WF16 | 22 | **0** | **0%** | 升级/恢复矩阵无地址 |
| WF17 | 18 | 6 | 33% | 薄（18 行） |

### 7.3 无可核坐标行（344 条 = 7.4%）

| 领域 | 条数 |
|---|---:|
| 06-io | 64 |
| 07-sw | 73 |
| 01-container-boot | 53 |
| 02-hw | 40 |
| 05-media | 40 |
| 04-af | 33 |
| 08f-video | 22 |
| 03-sensor-isp | 14 |
| 08d-usb | 12 |
| 08e-awb | 6 |
| 00-base | 5 |
| 08g-exif | 5 |

> 这些行不一定错（有些是恢复矩阵、协议语义、网络端口），但 **◆ 行若无坐标则无法独立复核**，建议逐行“补坐标或降级为 ◇/○”。

### 7.4 其它缺口

1. **evidence 不可解析 47 处**：集中在 08d/08c/08f/08a 的引用写法（短名、带行号、`x…` 后缀、外链）。不是坐标错误，但会削弱“可复核性”。
2. **08f-video 缺 `graph_r3.json`**：其余 08 目录均有 `graph_r3.json + section_r3.md`；08f 只有 rows/section。
3. **源 CSV 漂移 3721 行**：见 C1；若不回填，master 每次重建都靠 `fix_addr` 兜底。
4. **寄存器语义未验证**：930/930 地址命中只说明“本地有锚点”，寄存器 bit 语义仍需真机/模拟器或既有报告闭环。
5. **06-io / 01-container-boot 地址覆盖极低**（22/74、39/93）：这两个领域最需要补地址级行。

---

## 8. fixes.csv 说明

- `fixes.csv`：**精简版（20 行）**，按“规则/号段”聚合，含 `priority/domain/field/count/samples/range/old/new/reason/evidence`。
  - P1（5 行）：SW-0376、SW3-0010（rec_test VA）+ 08b `CLK-0141/0142/0146`（VA/PA 与 file_offset 差 0x1000/0x3000）。
  - P2（12 行）：按领域/字段聚合的源 CSV 漂移回填规则（VA/PA 重算、PA 误填 file_offset 清空、layer 枚举映射）。
  - P3（3 行）：344 条无可核坐标行、47 处 evidence 不可解析、R3 新 rid 前缀不在 schema 表。
- `fixes_full.csv`：**逐行版（4162 行）**，为 `qa_r3.py` 生成的原始行级建议（含每条 rid 的旧值/新值），供需要精确回填时使用。
- 回填顺序建议：先 P1（5 行）→ 再 P2 源 CSV（避免重建回归）→ 最后 P3（缺口/格式）。

---

## 9. 复核局限

1. 全部为**静态**核对：只证明“地址/偏移/值能在本地工件中对上”，不证明运行时语义；寄存器 bit、时序、DMA 行为仍需动态验证。
2. 寄存器命中含“基址对齐 + app 字面量”等容错规则，属于“本地锚点”级证据，不宜直接当 `◆` 语义证据使用。
3. R3 的 evidence 引用大量为作者自述路径，本报告只能判断“路径是否存在/能否解析”，不能判断引用内容是否支持该行结论。
4. 未涉及密钥本体、敏感机型内容、公网/序列号；未上传任何文件。
5. 抽样为固定种子随机 15/领域；如需更高置信度可扩到 30/领域，但当前 120 条已覆盖 8 领域的所有主要坐标类型。

---

## 10. 结论

1. **数据完整性/地址口径（master 4673）**：通过。rid 唯一、17 workflow 全覆盖、36-bit 写法统一；930 条寄存器行 100% 有本地锚点。
2. **抽样复核（4009 基线，120 条）**：可核坐标行 98/98 命中，0 矛盾；22 条无坐标行已列为缺口。
3. **R3 新增（664 条）**：93.8% 可核坐标行命中；仅 4 条真实坐标问题（08b 3 条 + CLK-0134 说明缺失），其余为 evidence 写法问题。
4. **最大风险不是 master，而是源 CSV**：2011 条 va + 1698 条 pa 与 master 不一致；必须回填源 CSV 或固化“master 为唯一权威、禁止绕过 build_atlas 合并”的流程。
5. 建议在合并最终报告前：
   - 修 P1 5 行（rec_test 2 + 08b 3）；
   - 跑一遍 P2 源 CSV 回填（按 fixes.csv 规则）；
   - 把 344 条无坐标 ◆ 行逐条“补坐标或降级”；
   - 让 08f 补 `graph_r3.json`；
   - 统一新 rid 前缀（CLK/IO6/VID）与 schema 的兼容方式。

---

*本报告由 `r3-qa` 独立生成；脚本 `90-qa/r3/qa_r3.py` 可重跑（只读数据，输出到 `90-qa/r3/`）。*
