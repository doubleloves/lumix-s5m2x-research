# NAND_RAW_READER v6 — 制造 / 下单说明（硬件 · loop-fix 后）

板：**54.864 × 53.34 mm**（2160 × 2100 mil），**4 层** 1.6 mm FR4，1oz 铜，绿油白字，喷锡（HASL）。
层序：**L1 Top / L15 GND / L16 3V3 / L2 Bottom**。

> **本轮只确认硬件**；固件与上位机另行重写，不在此轮验收范围。数字以 [`../04_设计源文件与审计_design_audit/v6_final_audit.json`](../04_设计源文件与审计_design_audit/v6_final_audit.json) 为准。旧计划稿（`v6_plan.md` / `v6_plan.png`）已删除。

## 文件

| 文件 | 用途 |
|---|---|
| [`NAND_RAW_READER_v6_Gerber.zip`](NAND_RAW_READER_v6_Gerber.zip) | **最新 Gerber**（4 铜层 + 铺铜、阻焊、丝印、钢网、板框、钻孔） |
| [`NAND_RAW_READER_v6_SMT_BOM.csv`](NAND_RAW_READER_v6_SMT_BOM.csv) | **33 行展开 SMT BOM**（每行 1 位号：Designator / Value / Footprint / LCSC / MPN / Qty / Note），JLC 贴片用 |
| [`NAND_RAW_READER_v6_ORDER_BOM.csv`](NAND_RAW_READER_v6_ORDER_BOM.csv) | **采购 BOM**（LCSC 料号 / MPN / 位号；保留，含手焊件 U1/U2/JP1） |
| [`NAND_RAW_READER_v6_BOM_eda.csv`](NAND_RAW_READER_v6_BOM_eda.csv) · [`..._BOM_utf8.csv`](NAND_RAW_READER_v6_BOM_utf8.csv) | EDA 导出 BOM（按 Comment 分组，36 件）；已转真逗号 CSV |
| [`NAND_RAW_READER_v6_CPL_eda.csv`](NAND_RAW_READER_v6_CPL_eda.csv) · [`..._CPL_utf8.csv`](NAND_RAW_READER_v6_CPL_utf8.csv) | EDA 完整坐标文件（36 位号）；已转真逗号 CSV |
| [`NAND_RAW_READER_v6_CPL_smt.csv`](NAND_RAW_READER_v6_CPL_smt.csv) | **SMT 用坐标 33 件**（已剔除 U1 / U2 / JP1）；已转真逗号 CSV |

> **CSV 格式**：早期 EDA 导出实际是 Tab 分隔，本版 BOM/CPL（含 `CPL_smt.csv`）均已转为**真逗号 CSV**；`ORDER_BOM.csv` 原本就是逗号 CSV。不要上传旧的 TSV 副本。
> 新增的 `NAND_RAW_READER_v6_SMT_BOM.csv` 与 `CPL_smt.csv` 位号一一对应（33 件），可以直接配套使用。

## 嘉立创下单参数（便宜档）

- 4 层 / 1.6 mm / FR4 / 1oz / 绿油白字 / 喷锡（HASL）
- 最小线宽线距 0.127 mm（本板最小 0.1524 mm = 6 mil）
- 过孔 0.2 mm 孔 / 0.4 mm 盘（4 层标准档可做）
- **不要**阻抗控制、不要沉金、不要树脂塞孔
- 板子 < 100×100 mm → 5 片打样；SMT 选 **33 个位号**（用 `NAND_RAW_READER_v6_SMT_BOM.csv` + `NAND_RAW_READER_v6_CPL_smt.csv`）
- 拼板：不需要

## 谁贴、谁手焊

| 位号 | 数量 | 处理 |
|---|---:|---|
| R1–R25, C1–C5, D1–D3 | 33 | **SMT**（`NAND_RAW_READER_v6_SMT_BOM.csv` + `NAND_RAW_READER_v6_CPL_smt.csv`） |
| U1 合宙 LuatOS RP2040 核心板 | 1 | **手焊**（2×20 2.54 mm 邮票孔脚位，不列 SMT BOM） |
| U2 TC58NVG1S3HBAI6 BGA67 | 1 | **自备**（用户已有；BGA 焊盘在顶层，钢网有开窗） |
| JP1 + 跳线帽 | 1+1 | **手焊**：C53055672 2.54 mm 1×2 排针 + C132447 跳线帽 |

- **JP1 默认不插跳线帽 = `NAND_WP_N` 下拉 = 写保护（只读）**；要写入时插上帽。
- U1 是 2×20 2.54 mm 邮票孔核心板，脚序按 Pico；**v6 引脚见下表**，旧 v3/v5 的连续映射不适用于本板。
- 去耦电容：C1/C3/C4=100 nF（50 V X7R），C2/C5=10 µF（**10 V X5R 基础库 C19702**）；串阻 R1–R15=33 Ω；**R16=4.7 kΩ（C23162，RY/BY# 开漏上拉）**；R17–R22=10 kΩ；R23–R25=470 Ω。
- **极性与禁代提醒**：SMT 3D 预览务必核对 `D1–D3`（LED0603）阴极标记朝右（靠板边 GND 焊盘）；`U2` 仅限 3.3 V `TC58NVG1S3HBAI6`，严禁使用 1.8 V `TC58NYG...`；SMT 下单确认工厂自动屏蔽未贴装件 `U1`/`U2` 钢网开窗。

## v6 引脚映射（硬件网表；固件重写也以它为准）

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

- 状态灯：GP16 绿 / GP17 黄 / GP18 红；LED 串阻 470 Ω。
- NAND 球位：D0–D7 = G3/H3/J3/J4/J5/H6/J6/H7；CLE=C4、ALE=B3、CE#=B5、WE#=B6、RE#=C3、RY/BY#=B7、WP#=B2；3V3=G7/H5；GND=B4/J2/J7。
- WP 链路：U1.GP0 → R15 33 Ω → WP_SW → JP1 → NAND_WP_N；R22 10 kΩ 下拉。默认无帽=写保护。

## 关键规则（已跑 DRC；铺铜后 client DRC 0）

- NAND 走线：6 mil 线，`CLEAR=18 mil`（track–track 口径）。
  与 NAND 相关的 <18 mil 只剩 **21 对 16.3 mil**，全是顶层 U2 dogbone 短桩（NAND-NAND-L1 14、NAND-PWR-L1 7）；其余 NAND 长走线 ≥18.0 mil。**3W 只是 track–track 口径，不是所有铜间距**（track↔via/pad 按 5 mil DRC）。
- 顶层 BGA 狗骨短桩（0.8 mm 球距）**16.3 mil（2.7W）**——扇出区球距所限。
- D0–D7 采用 **45° 倒角 U 形等长**（`C=6 mil`，腿距 24 mil）：**986.6–1036.0 mil**，最大差 **49.4 mil ≤ 50 mil**；全板折线无 90° 直角/锐角。
- 走线 **121 polylines / 2148 segments / 77 vias**；polyline 层 L1 99 / L2 18 / L16 4；segment 层 L1 464 / L2 1313 / L16 371；总长 **35012 mil**。
- 控制线（mil）：CLE 1330.36 / ALE 1326.97 / CE_N 1521.11 / WE_N 1479.41 / RE_N 2364.51 / RYBY_N 1082.26 / WP_N 1407.42。
- **GND 平面（L15）**：**2733.96 mm²（93.42% 板面积），1 fill，0 信号线**；
  **3V3 平面（L16）**：**2653.06 mm²（90.66%），1 fill（仅 D3/D5/D6/D7 四条数据线）**；
  **L2 GND 回流**：**2309.84 mm²（78.93%），4 fills，每个含 ≥1 GND via**；GND fill 共 5 个。
- **手焊间距（按铜焊盘边）**：U1 右焊盘到 R1–R15 左焊盘 **5.84 mm（229.96 mil）**；U1 模块边到 R1–R15 左焊盘 **6.58 mm（259.11 mil）**。按阻焊开窗约 5.74 / 6.53 mm（口径不同，勿混用）。
- 钻孔：已移除重复的 `Drill_PTH_Through_Via.DRL`，仅保留单一合并钻孔文件 `Drill_PTH_Through.DRL`（PTH 共 79 孔：0.2032 mm ×77 + 1.016 mm ×2）。
- 供电与丝印：`U1.36 (3V3)` 顶层引线已加宽至 20 mil（0.508 mm）；`R16–R19` 丝印已移入板框内，`D1–D3` 阴极丝印线已移离焊盘（0 越界、0 压焊盘）。
- 铺铜后 **client PCB DRC 0**；**sch DRC 0/0/0**；**netcheck OK**。
  （`v6_build_final.json` 是铺铜前跑的：53 条 U2 椭圆假报 + D004=2 GND/3V3 靠内层铺铜 + D006=1 无铺铜 + D012=0 闭环节点已修 + D013=0。）

## 制造边界 / 未做

- 未跑 JLC CAM（钢网开窗、via 钻孔文件去重、丝印避让以 JLC 预览为准）。
- 未给安装孔 / 复位键 / SWD 测试点 / 额外去耦；去耦电容仍在 x≈2050（离 U2 VCC 约 6.4–8.4 mm）；R1–R15 离 U1 约 7.85 mm，R16 仍 10k。
- SI 未实测；L3 真 NAND 读写未实测（固件另行重写）。
- U1 合宙模块 pinout 来自用户板/iBOM，未独立外证；焊接前按实物/iBOM 再核 pin1 方向与 3V3 电流。
- LCSC 料号在 BOM 中，未写回 design `parts[].lcsc`。

## 校验

- 最终审计（数字 + 文件 sha256 清单）：[`../04_设计源文件与审计_design_audit/v6_final_audit.json`](../04_设计源文件与审计_design_audit/v6_final_audit.json)
- 铺铜摘要：[`../04_设计源文件与审计_design_audit/v6_postpour_state.json`](../04_设计源文件与审计_design_audit/v6_postpour_state.json)
- 修订记录：[`../04_设计源文件与审计_design_audit/v6_notes.md`](../04_设计源文件与审计_design_audit/v6_notes.md)
