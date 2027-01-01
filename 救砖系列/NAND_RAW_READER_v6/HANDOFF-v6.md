# HANDOFF — NAND RAW READER v6 硬件交接

> 日期：2026-12-26（Asia/Shanghai）
> 当前状态：**硬件 loop-fix 修订完成**（闭环修复 + 补 L2 GND 铺铜 + 重算铺铜面积 + 重出 Gerber / 预览 / BOM）。
> **本轮范围：仅硬件。** 固件与上位机另行重写，不在本轮硬件验收范围。
> 本文件位于 `NAND_RAW_READER_v6/`；v6 交付根是 01–06 编号目录，所有相对链接都从本目录出发。事实以 [`04_设计源文件与审计_design_audit/v6_final_audit.json`](04_设计源文件与审计_design_audit/v6_final_audit.json) 为准。

## 1. 项目一句话

用 **RP2040 载板**（GPIO 模拟 8 位异步并行 NAND 时序）把 **TC58NVG1S3HBAI6**（2Gb SLC NAND，BGA67，3.3 V）的原始页（含 128 B OOB）经 USB‑CDC 交给 PC。
U1 = **合宙 LuatOS RP2040 核心板**（21.1×51.1 mm，2×20 2.54 mm 邮票孔，Pico 脚序，**手焊**）；U2 = 自备 NAND。

## 2. 版本与范围

| 版本 | 说明 | 状态 |
|---|---|---|
| v1 / v3 | 早期板（v3 为 RP2040‑Zero 模块） | 已交付，父目录保留 |
| v4 | 合宙载板，旧布线 6 mil 太密 | 被 v6 取代 |
| v5 / v5c | 裸 RP2040 4 层板（50.8×35.6 mm） | 已交付，父目录保留 |
| **v6** | **合宙 LuatOS RP2040 载板，4 层 54.864×53.34 mm** | **当前硬件交付** |

**本轮只确认硬件**：板框/层叠、网表、布线拓扑、DRC、铺铜、制造文件与 BOM/CPL。**固件与上位机另行重写，不在此轮验收；05/06 现有文档与旧构建不能当作本轮依据。**

## 3. v6 硬件关键数字

- 板：**54.864 × 53.34 mm**（2160 × 2100 mil），4 层 1.6 mm FR4；层序 **L1 Top / L15 GND / L16 3V3 / L2 Bottom**
- 网表：**36 parts / 175 pads / 115 connected / 39 nets**；netcheck OK
- 原理图 DRC：**0 fatal / 0 error / 0 warn**；**client PCB DRC（铺铜后）= 0**
- 铺铜前 build（`v6_build_final.json`）：**D001=53**（U2 椭圆焊盘假报）、**D004=2**（GND/3V3 靠内层铺铜连通）、**D006=1**（未铺铜提示）、**D012=0**、D013=0
- 走线：**121 polylines / 2148 segments / 77 vias**；polyline 层 L1 99 / L2 18 / L16 4；segment 层 L1 464 / L2 1313 / L16 371；总长 **35012 mil**
- D0–D7（mil）：1036.0 / 986.6 / 1035.7 / 1036.0 / 1036.0 / 1036.0 / 1036.0 / 1036.0，最大差 **49.4 mil**
- 控制线（mil）：CLE 1330.36 / ALE 1326.97 / CE_N 1521.11 / WE_N 1479.41 / RE_N 2364.51 / RYBY_N 1082.26 / WP_N 1407.42
- track–track 间距：<18 mil 只有顶层 **21 对 16.3 mil**（U2 dogbone；NAND-NAND-L1 14、NAND-PWR-L1 7）；其余 NAND 走线 ≥18.0 mil
- 铺铜：**L15 GND 2733.96 mm² / 93.42%（1 fill，0 信号线）**；**L16 3V3 2653.06 mm² / 90.66%（1 fill，仅 D3/D5/D6/D7）**；**L2 GND 2309.84 mm² / 78.93%（4 fills，每个含 ≥1 GND via）**；GND fill 共 5 个
- 手焊间距（铜焊盘边）：U1 右焊盘→R1–R15 左焊盘 **5.84 mm（229.96 mil）**；模块边→R 焊盘 **6.58 mm（259.11 mil）**；阻焊开窗约 5.74 / 6.53 mm

> 3W（6 mil 线 → 18 mil 边距）只是 **track–track** 口径，不是所有铜间距；track↔via/pad 由 5 mil DRC 规则约束。顶层 dogbone 16.3 mil 是 0.8 mm 球距扇出的几何极限，不能当作 3W 达标。
> 铺铜面积已按修正后的圆弧采样重算；旧面积值已作废。L15 单一完整面（`keepIsland=false`），L16 单面，L2 GND 4 岛都接 GND via。

## 4. 本轮 loop-fix 改了什么

1. **闭环修复**：`NAND_RE_N` 与 `NAND_WE_N` 的上拉支路各删除一条闭环/重复段，改为**单一 T 点接入**主路；交点拆分 + 合并重合铜后复核 cycle rank=0。D0–D7 等长不变。
2. **重算长度**：总长 35012 mil；控制线长度已更新（上表）。`D012` 原来 2 条闭环节点告警随修复消失，现为 **0**。
3. **补 L2 GND 回流铺铜**：2309.84 mm² / 78.93%，4 个 island，每个含 ≥1 GND via。
4. **重算铺铜**：L15 93.42% / L16 90.66%；修复圆弧采样 bug 后重新生成了 `v6_postpour_state.json`。
5. **制造输出重出**：新 Gerber；`03_预览图_preview/pcb.png`、`layers_4up.png` 重出；新增 33 行展开 SMT BOM；EDA 导出的 BOM/CPL 从 TSV 转真逗号 CSV（含 `CPL_smt.csv`）；`ORDER_BOM.csv` 保留为采购/含手焊件 BOM。
6. **旧计划稿清理**：`v6_plan.md` 与 `03_预览图_preview/v6_plan.png` 已删除（其中数值/层叠是旧的，不可再用）。
7. 文档：`README-v6.md`、`HANDOFF-v6.md`、`01_投版制造_manufacturing/README_v6_manufacturing.md`、`04_设计源文件与审计_design_audit/v6_notes.md` 已统一为 01–06 编号目录与 loop-fix 数字；05/06 文档待固件重写时再更新，本轮不引用。

## 5. v6 硬件引脚（以原理图/网表为准）

| GPIO | 信号 | GPIO | 信号 |
|---|---|---|---|
| GP0 | WP_CTL | GP8 | CE# |
| GP1 | ALE | GP9 | D4 |
| GP2 | RE# | GP10 | WE# |
| GP3 | D0 | GP11 | D5 |
| GP4 | D1 | GP12 | D6 |
| GP5 | D2 | GP13 | RY/BY# |
| GP6 | CLE | GP14 | D7 |
| GP7 | D3 | | |

- 状态灯：GP16 绿 / GP17 黄 / GP18 红。旧 v3/v5 的连续映射不适用于 v6 载板。
- NAND 球位：D0–D7 = G3/H3/J3/J4/J5/H6/J6/H7；CLE=C4、ALE=B3、CE#=B5、WE#=B6、RE#=C3、RY/BY#=B7、WP#=B2；3V3=G7/H5；GND=B4/J2/J7。

## 6. 文件去哪里找

| 文档/文件 | 说明 |
|---|---|
| [README-v6.md](README-v6.md) | 完整硬件说明、结果表、文件地图、限制 |
| [01_投版制造_manufacturing/README_v6_manufacturing.md](01_投版制造_manufacturing/README_v6_manufacturing.md) | 下单参数、谁贴谁手焊、BOM/CPL 用法 |
| [04_设计源文件与审计_design_audit/v6_notes.md](04_设计源文件与审计_design_audit/v6_notes.md) | 修订记录 / 结果 / 已修问题 / 限制 |
| [04_设计源文件与审计_design_audit/v6_final_audit.json](04_设计源文件与审计_design_audit/v6_final_audit.json) | 最终审计 + sha256 清单（唯一数字来源） |
| [04_设计源文件与审计_design_audit/v6_postpour_state.json](04_设计源文件与审计_design_audit/v6_postpour_state.json) | 铺铜面积/覆盖/fills 摘要 |
| [04_设计源文件与审计_design_audit/v6_routed.json](04_设计源文件与审计_design_audit/v6_routed.json) | 最终布线（铺铜前设计态） |
| [04_设计源文件与审计_design_audit/scripts/](04_设计源文件与审计_design_audit/scripts/) | 审计、铺铜面积、渲染脚本 |
| [01_投版制造_manufacturing/](01_投版制造_manufacturing/) | Gerber、SMT BOM、ORDER BOM、CPL、下单说明 |
| [02_EDA工程_project/nand_reader_v6/](02_EDA工程_project/nand_reader_v6/) | EasyEDA Pro 工程：[NAND_RAW_READER_V6.eprj3](02_EDA工程_project/nand_reader_v6/NAND_RAW_READER_V6.eprj3)、[pcb/PCB1.epcb2](02_EDA工程_project/nand_reader_v6/pcb/PCB1.epcb2) |
| [03_预览图_preview/](03_预览图_preview/) | `pcb.png`、`layers_4up.png`、`P1_原理图.png` |
| [05_固件_firmware/](05_固件_firmware/) · [06_上位机_pc_tool/](06_上位机_pc_tool/) | **固件 / 上位机另行重写，本轮不验收**（现有文档不代表本轮口径） |

修复前独立审查（问题清单，**不是当前状态**）：[NAND_RAW_READER_v6_REVIEW_2026-12-26.md](../v6_硬件审查/NAND_RAW_READER_v6_REVIEW_2026-12-26.md)。

## 7. 仍缺 / 需注意（交接必读）

- **L3 真 NAND 读写未实测**；本轮仅硬件确认。固件重写后再做 `id` → `readpage` → `dump --double` → `verify` 的真机验证。
- **U1 合宙核心板 pinout 来自用户板/iBOM，未在包内独立外证**；按实物/iBOM 再核 pin1 方向、3V3 供流能力、USB 外伸。
- **未跑 JLC CAM**：BGA 钢网开窗、两个 via 钻孔文件（`Drill_PTH_Through.DRL` 与 `Drill_PTH_Through_Via.DRL` 各含 77 个 via 孔）是否去重、丝印避让，下单前以 JLC 预览为准。
- 未给**安装孔 / 复位键 / SWD 测试点 / 额外去耦**；去耦电容仍在 x≈2050（离 U2 VCC 约 6.4–8.4 mm），R1–R15 离 U1 约 7.85 mm，R16 仍 10k。
- **SI 未实测**：已加 L2 GND 回流铺铜，但边沿、串扰、RYBY 上升沿仍需示波器确认。
- **没有 ECC**；当前只准备 raw 原样读写。
- **顶层 dogbone 16.3 mil** 仍在（21 对 track–track）；不是全铜 3W。
- **复现限制**：`04_设计源文件与审计_design_audit/scripts/v6_router.py` 仍是旧版路由脚本，最终 loop-fix 的临时重路由脚本未随包；可从 `04_设计源文件与审计_design_audit/v6_routed.json` 复算审计，但不能从 `04_设计源文件与审计_design_audit/v6_geometry.json` 一键重生成最终布线。
- LCSC 料号在 BOM 中，未写回 design `parts[].lcsc`。
- 文档改动后，`04_设计源文件与审计_design_audit/v6_final_audit.json` 的 `sha256` 清单需重跑 `04_设计源文件与审计_design_audit/scripts/v6_make_audit.py` 刷新（由维护者执行）。

## 8. 复算 / 核对入口

```bash
# 在 NAND_RAW_READER_v6/ 下
python3 04_设计源文件与审计_design_audit/scripts/v6_make_audit.py
```

- 重跑会用 `v6_routed.json`、`v6_build_final.json`、`v6_postpour_state.json` 等重算审计字段和 sha256。
- 铺铜面积脚本：`04_设计源文件与审计_design_audit/scripts/v6_pour_area.py`、`04_设计源文件与审计_design_audit/scripts/v6_postpour_state.py`；四层图：`04_设计源文件与审计_design_audit/scripts/v6_render_layers.py`。
- 覆盖图：`03_预览图_preview/layers_4up.png`；主预览：`03_预览图_preview/pcb.png`。
