# v6 — 合宙 LuatOS RP2040 载板（硬件 · loop-fix 修订记录）

> 2026-12-26（Asia/Shanghai）。**本轮仅硬件确认**：固件与上位机另行重写，不在本轮硬件验收范围。
> 最终事实：[`v6_final_audit.json`](v6_final_audit.json)；铺铜：[`v6_postpour_state.json`](v6_postpour_state.json)；总说明：[`../README-v6.md`](../README-v6.md)。

## 最终结果

- 板 **54.864 × 53.34 mm**（2160 × 2100 mil），4 层 1.6 mm FR4；层序 **L1 Top / L15 GND / L16 3V3 / L2 Bottom**
- U1 = 合宙 LuatOS RP2040 核心板（21.1×51.1 mm，2×20 2.54 mm 邮票孔，Pico 脚序）**手焊**；U2 = TC58NVG1S3HBAI6（BGA67，自备）
- **36 parts / 175 pads / 115 connected / 39 nets** → netcheck OK
- **client PCB DRC = 0**（铺铜后）；**sch DRC 0/0/0**；铺铜前 build：**D001=53**（U2 椭圆焊盘假报）、**D004=2**（GND/3V3 靠内层铺铜连通）、**D006=1**（未铺铜提示）、**D012=0**、D013=0
- 走线：**121 polylines / 2148 segments / 77 vias**；polyline 层 **L1 99 / L2 18 / L16 4**；segment 层 **L1 464 / L2 1313 / L16 371**；总长 **35012 mil**（精确 35011.5）
- D0–D7（mil）：`1036.0, 986.6, 1035.7, 1036.0, 1036.0, 1036.0, 1036.0, 1036.0`，最大差 **49.4 mil**
- 控制线（mil）：CLE **1330.36**、ALE **1326.97**、CE_N **1521.11**、WE_N **1479.41**、RE_N **2364.51**、RYBY_N **1082.26**、WP_N **1407.42**
- **间距**：track–track <18 mil 仅 **21 对 16.3 mil**，全在顶层 U2 dogbone（NAND-NAND-L1 14、NAND-PWR-L1 7）；其余 NAND 走线 ≥18.0 mil。**3W 只约束 track–track**；track↔via/pad 等由 5 mil DRC 规则约束，不是全铜都满足 3 W。
- 铺铜：**L15 GND 2733.96 mm² / 93.42%，1 fill，0 信号线**；**L16 3V3 2653.06 mm² / 90.66%，1 fill，仅 D3/D5/D6/D7**；**L2 GND 2309.84 mm² / 78.93%，4 fills，每个含 ≥1 GND via**；GND fill 共 **5** 个
- 手焊间距（按铜焊盘边）：U1 右焊盘→R1–R15 左焊盘 **5.84 mm（229.96 mil）**；模块边→R 焊盘 **6.58 mm（259.11 mil）**（按阻焊开窗约 5.74 / 6.53 mm）
- 钻孔：0.2032 mm ×77、1.016 mm ×2（PTH）；via 77 个（0.2032 mm）。另见 `Drill_PTH_Through_Via.DRL` 的重复问题（见“限制”）。

## 本轮硬件修复（loop-fix）

### 1) 清除 `NAND_RE_N` / `NAND_WE_N` 上拉支路的闭环与重复铜

- 修复前独立审查发现：两条上拉支路沿主路走一段后再汇合，形成同网闭环/重复铜；当时 `v6_build_final.json` 的 D012 两条告警正好位于两个闭环节点。
- 修复：`NAND_RE_N` 与 `NAND_WE_N` 各**删除一条上拉支路的闭环/重复段**，改为**单一 T 点接入**主路（保留 R18/R19 到 NAND 网的连通）。
- 复核：按交点拆分、合并重合铜后，各层各网 **cycle rank=0**；总长降至 35012 mil，`D012` 归 **0**。
- **D0–D7 长度不变**（上表），仍为 45° 倒角 U 形等长（腿距 24 mil，`C=6mil`），最大差 49.4 mil。
- 控制线长度已按修复后重算（上表）；不再引用修复前含重复铜的旧值。

### 2) 补 L2 GND 回流铺铜

- 层叠的 L2（Bottom）邻接 L16 3V3，原本缺少 GND 回流；本轮在 L2 增加 GND 铺铜：**2309.84 mm² / 78.93%，4 个 island**，每个 island 至少含 1 个 GND via（已做点在多边形检查）。
- L15 GND 仍为 1 个完整 fill（0 信号线）；L16 3V3 仍为 1 个 fill，仅穿 D3/D5/D6/D7 四条数据线。

### 3) 重算铺铜面积（修正圆弧采样 bug）

- `v6_pour_area.py` 原先把已经以度为单位的圆弧角又做了换算，孔洞面积被低估、覆盖率偏高。
- 修正后：L15 **2733.96 mm² / 93.42%**；L16 **2653.06 mm² / 90.66%**；L2 **2309.84 mm² / 78.93%**。旧普查值因该 bug 偏高，已作废，不再引用。
- 面积/覆盖/fill 计数的当前来源：`v6_postpour_state.json`（由 `scripts/v6_postpour_state.py` 生成）。

### 4) 制造文件与文档

- 重新导出 `../01_投版制造_manufacturing/NAND_RAW_READER_v6_Gerber.zip`；`../03_预览图_preview/pcb.png`、`layers_4up.png` 已重出。
- 新增 [`NAND_RAW_READER_v6_SMT_BOM.csv`](../01_投版制造_manufacturing/NAND_RAW_READER_v6_SMT_BOM.csv)（33 行展开 SMT BOM，1 位号/行）；`NAND_RAW_READER_v6_ORDER_BOM.csv` 保留为采购 BOM（含手焊件）。
- EDA 导出的 BOM/CPL（`BOM_eda`、`BOM_utf8`、`CPL_eda`、`CPL_utf8`）及 `CPL_smt.csv` 已从 TSV 转为**真逗号 CSV**；`CPL_smt.csv` 33 件（剔除 U1/U2/JP1）。
- 文档链接与数字统一为 01–06 编号目录与 loop-fix 后数值。旧 `v6_plan.md`（本目录）与 `../03_预览图_preview/v6_plan.png` 已删除。

## 固件 / 上位机：不在本轮范围

**本轮仅确认硬件。** 固件与上位机另行重写，不在本轮硬件验收范围；`../05_固件_firmware/` 与 `../06_上位机_pc_tool/` 的现有文档和旧构建不能作为本轮硬件验收依据。L3 真 NAND 读写也尚未实测。

## 还没做 / 已知限制

- **L3 真 NAND 读写未实测**——待固件重写后做 `id` → `readpage` → `dump --double` → `verify`。
- **U1 合宙核心板 pinout 来自用户板/iBOM**，未在包内独立外证；按实物/iBOM 再核 pin1 方向、3V3 供流能力、USB 外伸。
- **未跑 JLC CAM**：BGA 钢网开窗、via 钻孔文件重复（`Drill_PTH_Through.DRL` 与 `Drill_PTH_Through_Via.DRL` 各含 77 个 via 孔）、丝印避让需在下单时看 JLC 预览。
- 未给**安装孔 / 复位键 / SWD 测试点 / 额外去耦**；去耦电容仍在 x≈2050（离 U2 VCC 约 6.4–8.4 mm），R1–R15 离 U1 约 7.85 mm；R16 仍 10k。
- **SI 未实测**：L2 回流已补，但边沿/串扰/RYBY 上升沿仍需示波器确认。
- **无 ECC**；只准备 raw 原样读写（改明文需重算 BCH8，不在当前范围）。
- 顶层 dogbone 16.3 mil 仍存在（track–track 21 对）；不是全铜都满足 3 W。
- **复现限制**：`scripts/v6_router.py` 仍是旧版（1960 mil）路由脚本，最终 loop-fix 的临时重路由脚本未随包；可从 `v6_routed.json` 复算审计，但不能从 `v6_geometry.json` 一键重生成最终布线。
- LCSC 料号在 BOM 中，未写回 design `parts[].lcsc`。
- 文档修改后 `v6_final_audit.json` 的 `sha256` 清单需重跑 `scripts/v6_make_audit.py` 刷新（由维护者执行）。

## 文件

- [`v6_routed.json`](v6_routed.json) — 最终布线（铺铜前设计态）
- [`v6_postpour_state.json`](v6_postpour_state.json) — 铺铜面积/覆盖/fills
- [`v6_final_audit.json`](v6_final_audit.json) — 最终审计 + sha256 清单
- [`v6_build_final.json`](v6_build_final.json)、[`v6_client_drc.json`](v6_client_drc.json)、[`v6_sch_drc.json`](v6_sch_drc.json)、[`v6_netlist.json`](v6_netlist.json) — build / DRC / 网表
- [`../02_EDA工程_project/nand_reader_v6/`](../02_EDA工程_project/nand_reader_v6/) — EasyEDA Pro 工程（最终态）
- [`../03_预览图_preview/`](../03_预览图_preview/) — 预览图
- [`../01_投版制造_manufacturing/`](../01_投版制造_manufacturing/) — Gerber / BOM / CPL
- `scripts/v6_make_audit.py`、`scripts/v6_postpour_state.py`、`scripts/v6_pour_area.py`、`scripts/v6_render_layers.py` — 重算审计、铺铜面积、四层渲染
