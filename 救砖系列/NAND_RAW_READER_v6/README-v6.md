# NAND RAW READER v6 — 合宙 LuatOS RP2040 载板（硬件 · loop-fix 后最终版）

> 本轮硬件修订说明：[FIX_REPORT-2026-12-26.md](FIX_REPORT-2026-12-26.md)
>
> 日期：2026-12-26（Asia/Shanghai）。**本轮只确认硬件**：固件与上位机另行重写，不在本轮硬件验收范围。
> 本文件位于 `NAND_RAW_READER_v6/`：v6 的 **01–06 编号目录**是唯一交付结构，下列链接均相对本目录。数值以 [`04_设计源文件与审计_design_audit/v6_final_audit.json`](04_设计源文件与审计_design_audit/v6_final_audit.json) 为准。

## 一句话

用 RP2040 载板经 8 位异步并行总线读取 **TC58NVG1S3HBAI6**（2Gb SLC NAND，BGA67，3.3 V）的原始页（含 128 B OOB）。
U1 = **合宙 LuatOS RP2040 核心板**（21.1×51.1 mm，2×20 2.54 mm 邮票孔，Pico 脚序，**手焊**）；U2 = 自备 NAND（BGA67）。

- 板：**54.864 × 53.34 mm**（2160 × 2100 mil），4 层 1.6 mm FR4
- 层序：**L1 Top / L15 GND / L16 3V3 / L2 Bottom**
- 工艺：嘉立创 4 层便宜档（1oz、绿油白字、喷锡；不要阻抗、沉金、树脂塞孔）
- 网表：**36 parts / 175 pads / 115 connected / 39 nets**，netcheck OK

## 修复后结果（硬件）

| 项目 | 结果 |
|---|---|
| **client PCB DRC（铺铜后）** | **0** |
| 原理图 DRC | **0 fatal / 0 error / 0 warn** |
| netcheck | **OK**（39 nets，115 connected，0 unconnected） |
| 铺铜前 build（[`v6_build_final.json`](04_设计源文件与审计_design_audit/v6_build_final.json)） | D001=53（U2 椭圆焊盘假报）、D004=2（GND/3V3 靠内层铺铜连通）、D006=1（未铺铜提示）、**D012=0**、D013=0 |
| 走线 | **121 polylines / 2148 segments / 77 vias**；polyline 层 L1 99 / L2 18 / L16 4；segment 层 L1 464 / L2 1313 / L16 371；总长 **35012 mil** |
| D0–D7（mil） | 1036.0 / 986.6 / 1035.7 / 1036.0 / 1036.0 / 1036.0 / 1036.0 / 1036.0；差 **49.4 mil** |
| 控制线（mil） | CLE 1330.36 · ALE 1326.97 · CE_N 1521.11 · WE_N 1479.41 · RE_N 2364.51 · RYBY_N 1082.26 · WP_N 1407.42 |
| track–track 间距 | <18 mil 仅 **21 对 16.3 mil**，全在顶层 U2 dogbone（NAND-NAND-L1 14、NAND-PWR-L1 7） |
| L15 GND | 1 fill，**2733.96 mm² / 93.42%**，0 信号线 |
| L16 3V3 | 1 fill，**2653.06 mm² / 90.66%**（仅 D3/D5/D6/D7 四条数据线） |
| L2 GND | **2309.84 mm² / 78.93%**，4 fills，每个含 ≥1 个 GND via；GND fill 共 5 个 |
| 手焊间距（铜焊盘边） | U1 右焊盘→R1–R15 左焊盘 **5.84 mm（229.96 mil）**；模块边→R 焊盘 **6.58 mm（259.11 mil）**；阻焊开窗约 5.74 / 6.53 mm |

**间距口径**：3W（6 mil 线 → 18 mil 边距）只约束 **track–track**；不能读成“所有铜间距”。track↔via / pad 等由 5 mil DRC 规则约束（当前 client DRC 0）。顶层 U2 dogbone 16.3 mil 是 0.8 mm 球距、45° 狗骨扇出的几何极限。

**铺铜口径**：面积是修正圆弧采样后的重算结果（旧普查值已作废）。L15 GND 为单一完整面（`keepIsland=false`），L16 3V3 为单面，L2 GND 4 个岛各含 ≥1 个 GND via。

## 本轮修复（loop-fix，2026-12-26）

- **闭环/重复铜修复**：`NAND_RE_N` 与 `NAND_WE_N` 的上拉支路各删除一条闭环/重复段，改为**单一 T 点接入**主路；按交点拆分、合并重合铜后复核，各层各网 cycle rank=0。D0–D7 等长不变。
- 重布线后为 121 polylines / **2148 segments** / 77 vias，总长 **35012 mil**；控制线长度已重算（见上表）。`D012` 原有 2 条闭环节点告警随修复消失，现为 **0**。
- **新增 L2 GND 回流铺铜**：2309.84 mm² / 78.93%，4 fills，每个岛含 ≥1 个 GND via（改善 L2 回流）。
- **修正铺铜面积**：按修正后的圆弧采样重算 L15 / L16 / L2（旧普查值因脚本弧度 bug 偏高，已作废）。
- 重新导出 Gerber；重出 `03_预览图_preview/pcb.png` 与 `layers_4up.png`；SMT BOM 展开为 33 行；EDA 导出的 BOM/CPL 已从 TSV 转为真逗号 CSV（`CPL_smt.csv` 同样转换）。
- 旧计划稿 `v6_plan.md` 与 `03_预览图_preview/v6_plan.png` 已删除，不再作为下单或验收依据。
- **固件 / 上位机：本轮不确认、不验收，另行重写。** 05、06 的现有文档与旧构建不能作为本轮硬件验收依据。

## v6 引脚映射（按原理图 / 网表）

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

- 状态灯：GP16 绿 / GP17 黄 / GP18 红（D1–D3 / R23–R25）。
- 这是 **v6 硬件**的 GPIO 分配；固件重写时以此（和 [`v6_netlist.json`](04_设计源文件与审计_design_audit/v6_netlist.json)）为准。旧 v3/v5 的连续映射不适用于 v6 载板。
- NAND 球位：D0=G3, D1=H3, D2=J3, D3=J4, D4=J5, D5=H6, D6=J6, D7=H7；CLE=C4, ALE=B3, CE#=B5, WE#=B6, RE#=C3, RY/BY#=B7, WP#=B2；3V3=G7/H5；GND=B4/J2/J7。NAND 侧 33 Ω 串阻 R1–R15，RYBY/CE/WE/RE 上拉 10k（R16–R19），CLE/ALE 下拉 10k（R20/R21），WP_N 下拉 10k（R22）。

## 快速使用（硬件）

1. **下单**：看 [`01_投版制造_manufacturing/README_v6_manufacturing.md`](01_投版制造_manufacturing/README_v6_manufacturing.md)。上传 `NAND_RAW_READER_v6_Gerber.zip` + `NAND_RAW_READER_v6_SMT_BOM.csv` + `NAND_RAW_READER_v6_CPL_smt.csv`；采购看 `NAND_RAW_READER_v6_ORDER_BOM.csv`（含手焊件）。U1 手焊，U2 自备，JP1 + 跳线帽手焊。
2. **先看事实来源**：[`v6_final_audit.json`](04_设计源文件与审计_design_audit/v6_final_audit.json)（审计数字与 sha256 清单）、[`v6_postpour_state.json`](04_设计源文件与审计_design_audit/v6_postpour_state.json)（铺铜）、[`v6_notes.md`](04_设计源文件与审计_design_audit/v6_notes.md)（修订记录与限制）。
3. **焊接检查**：U1 2×20 邮票孔按 Pico 脚序、按上面的 v6 引脚表核对；JP1 默认不插跳线帽 = `NAND_WP_N` 下拉 = 写保护，要写入时再插帽。
4. **固件 / 上位机**：另行重写；本轮不提供可验收的固件/上位机步骤，也不要引用 05/06 的旧文档得出结论。L3 真 NAND 读写也尚未实测。

## 文件地图

| 路径 | 内容 |
|---|---|
| [README_v6_manufacturing.md](01_投版制造_manufacturing/README_v6_manufacturing.md) | 下单 / 制造说明（先看） |
| [NAND_RAW_READER_v6_Gerber.zip](01_投版制造_manufacturing/NAND_RAW_READER_v6_Gerber.zip) | 最新 Gerber（4 铜层 + 铺铜） |
| [NAND_RAW_READER_v6_SMT_BOM.csv](01_投版制造_manufacturing/NAND_RAW_READER_v6_SMT_BOM.csv) | 33 行展开 SMT BOM |
| [NAND_RAW_READER_v6_ORDER_BOM.csv](01_投版制造_manufacturing/NAND_RAW_READER_v6_ORDER_BOM.csv) | 采购 BOM（含手焊件） |
| [NAND_RAW_READER_v6_CPL_smt.csv](01_投版制造_manufacturing/NAND_RAW_READER_v6_CPL_smt.csv) | 33 件 SMT 坐标（剔除 U1/U2/JP1） |
| [NAND_RAW_READER_v6_BOM_eda.csv](01_投版制造_manufacturing/NAND_RAW_READER_v6_BOM_eda.csv) · [BOM_utf8](01_投版制造_manufacturing/NAND_RAW_READER_v6_BOM_utf8.csv) · [CPL_eda](01_投版制造_manufacturing/NAND_RAW_READER_v6_CPL_eda.csv) · [CPL_utf8](01_投版制造_manufacturing/NAND_RAW_READER_v6_CPL_utf8.csv) | EDA 导出 BOM / CPL（真逗号 CSV） |
| [NAND_RAW_READER_V6.eprj3](02_EDA工程_project/nand_reader_v6/NAND_RAW_READER_V6.eprj3) | EasyEDA Pro 工程 |
| [PCB1.epcb2](02_EDA工程_project/nand_reader_v6/pcb/PCB1.epcb2) | PCB 最终态（含 L15 GND / L16 3V3 / L2 GND 铺铜） |
| [pcb.png](03_预览图_preview/pcb.png) · [layers_4up.png](03_预览图_preview/layers_4up.png) · [P1_原理图.png](03_预览图_preview/P1_原理图.png) | 预览图 |
| [v6_final_audit.json](04_设计源文件与审计_design_audit/v6_final_audit.json) | 最终审计（事实来源） |
| [v6_notes.md](04_设计源文件与审计_design_audit/v6_notes.md) | 修订记录 / 限制 |
| [v6_postpour_state.json](04_设计源文件与审计_design_audit/v6_postpour_state.json) | 铺铜面积 / 覆盖率 / fills |
| [v6_routed.json](04_设计源文件与审计_design_audit/v6_routed.json) | 最终布线（铺铜前设计态） |
| [v6_build_final.json](04_设计源文件与审计_design_audit/v6_build_final.json) · [v6_client_drc.json](04_设计源文件与审计_design_audit/v6_client_drc.json) · [v6_sch_drc.json](04_设计源文件与审计_design_audit/v6_sch_drc.json) · [v6_netlist.json](04_设计源文件与审计_design_audit/v6_netlist.json) | build / DRC / 网表证据 |
| [v6_geometry.json](04_设计源文件与审计_design_audit/v6_geometry.json) · [v6_design.json](04_设计源文件与审计_design_audit/v6_design.json) · [v6_bga_vias.json](04_设计源文件与审计_design_audit/v6_bga_vias.json) | 设计输入数据 |
| [scripts/](04_设计源文件与审计_design_audit/scripts/) | 审计、铺铜面积、渲染脚本 |
| [05_固件_firmware/](05_固件_firmware/) | 固件（**另行重写，本轮不验收**） |
| [06_上位机_pc_tool/](06_上位机_pc_tool/) | 上位机（**另行重写，本轮不验收**） |

修复前独立审查（保留作问题清单，**不是当前状态**）：[NAND_RAW_READER_v6_REVIEW_2026-12-26.md](../v6_硬件审查/NAND_RAW_READER_v6_REVIEW_2026-12-26.md)。

## 还没做到 / 已知限制

- **L3 真 NAND 读写未实测**（本轮只做硬件确认；固件另行重写之后再验证）。
- **U1 合宙核心板 pinout 来自用户板 / iBOM**，未在包内独立外证；使用前按实物/iBOM 再核 pin1 方向、3V3 供流能力与 USB 外伸。
- 未跑 JLC CAM：BGA 钢网开窗、两个 via 钻孔文件（`Drill_PTH_Through.DRL` / `Drill_PTH_Through_Via.DRL` 都含 77 个 via 孔）是否去重、丝印避让，下单前看 JLC 预览。
- 未给安装孔 / 复位键 / SWD 测试点 / 额外去耦；去耦电容仍在 x≈2050（离 U2 VCC 球约 6.4–8.4 mm），R1–R15 离 U1 约 7.85 mm；R16 仍 10k。SI 未实测（L2 GND 回流已补，但仍需示波器确认边沿/抖动）。
- 没有 ECC 计算/纠错；只准备 raw 原样读写。
- 顶层 U2 dogbone 16.3 mil 仍存在（track–track 21 对）；不等于全铜都满足 3 W。
- 最终 loop-fix 的重路由脚本未随包（[`scripts/v6_router.py`](04_设计源文件与审计_design_audit/scripts/v6_router.py) 是旧版）；可从 [`v6_routed.json`](04_设计源文件与审计_design_audit/v6_routed.json) 复算审计，但不能从 [`v6_geometry.json`](04_设计源文件与审计_design_audit/v6_geometry.json) 一键重生成最终布线。
- LCSC 料号在 BOM 中，未写回 design `parts[].lcsc`。
