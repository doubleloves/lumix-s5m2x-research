# 救砖系列｜NAND 读板与离线诊断资料

> **DC-S5M2X（MC8223X）原厂 NAND 原始读板研究档案。** 本根目录只放自研硬件及配套软件资料，不是可直接上机执行的救砖包。当前焦点：**NAND RAW READER v6**，目标器件 Kioxia TC58NVG1S3HBAI6，3.3 V，2Gb SLC NAND，BGA67。

- **[离线下载包](NAND_RAW_READER_v6_救砖系列_20270101.zip)**：与公开根目录等价的92个文件（ZIP约4 MB），用于保存，解压后可浏览本地 Markdown；在线直接看无须下载。

## 先读什么

| 想了解 | 入口 |
|---|---|
| 总体硬件设计、DRC、回流铺铜与已知限制 | [v6 总说明](NAND_RAW_READER_v6/README-v6.md) |
| 工程交接、版本与复现边界 | [v6 交接](NAND_RAW_READER_v6/HANDOFF-v6.md) |
| 修复前后问题清单 | [独立审查](v6_硬件审查/NAND_RAW_READER_v6_REVIEW_2026-12-26.md) · [loop 审查图](v6_硬件审查/NAND_RAW_READER_v6_REVIEW_loops_2026-12-26.png) · [硬件修订报告](NAND_RAW_READER_v6/FIX_REPORT-2026-12-26.md) |
| 原理图、PCB 与 EDA 工程 | [EasyEDA 工程](NAND_RAW_READER_v6/02_EDA工程_project/nand_reader_v6/NAND_RAW_READER_V6.eprj3) · [PCB 源](NAND_RAW_READER_v6/02_EDA工程_project/nand_reader_v6/pcb/PCB1.epcb2) · [原理图](NAND_RAW_READER_v6/02_EDA工程_project/nand_reader_v6/sch/Schematic1/P1.esch2) |
| 下单与采购资料 | [制造说明](NAND_RAW_READER_v6/01_投版制造_manufacturing/README_v6_manufacturing.md) · [Gerber](NAND_RAW_READER_v6/01_投版制造_manufacturing/NAND_RAW_READER_v6_Gerber.zip) · [SMT BOM](NAND_RAW_READER_v6/01_投版制造_manufacturing/NAND_RAW_READER_v6_SMT_BOM.csv) · [采购 BOM](NAND_RAW_READER_v6/01_投版制造_manufacturing/NAND_RAW_READER_v6_ORDER_BOM.csv) · [SMT 坐标](NAND_RAW_READER_v6/01_投版制造_manufacturing/NAND_RAW_READER_v6_CPL_smt.csv) |
| 看清层叠或测量测点 | [四层图](NAND_RAW_READER_v6/03_预览图_preview/layers_4up.png) · [PCB 预览](NAND_RAW_READER_v6/03_预览图_preview/pcb.png) · [离线测点图](NAND_RAW_READER_v6/测点图_v6_离线测量_清晰版.png) |
| 焊接与位号查阅 | [打印说明](v6_焊接打印/先看这里_版本与打印说明.md) · [A4 焊接打印](v6_焊接打印/NAND_RAW_READER_v6_焊接打印_A4.pdf) |
| 固件源码、UF2 与 USB 上位机 | [固件说明](NAND_RAW_READER_v6/05_固件_firmware/README.md) · [上位机](NAND_RAW_READER_v6/06_上位机_pc_tool/README.md) · [二进制协议](NAND_RAW_READER_v6/06_上位机_pc_tool/protocol.md) · [测点图生成脚本](NAND_RAW_READER_v6/测点图_v6_离线测量_清晰版_gen.py) |

## 版本口径（请先核对）

- **硬件最终资料的主依据**是 v6 loop-fix 的 EDA、制造文件、审计和明确修正记录的打印稿。`R16=4.7 kΩ`（C23162，开漏 RY/BY# 上拉）以采购清单及印刷包说明为准；部分旧文本仍写 10 kΩ，不能直接照旧文字订货。C2/C5 为 10 µF、10 V，C1/C3/C4 100 nF。
- **EDA 工程和 PCB 当前文件较旧清单更新**：它们的 SHA-256 与随包的 `v6_final_audit.json` 不完全一致，且制造 ZIP 与最终布线中间脚本并非同一次完整归档。不能宣称 PCB 哈希、全部工程可一键重建均通过。以 [打印包说明](v6_焊接打印/先看这里_版本与打印说明.md)和[审计限制](NAND_RAW_READER_v6/04_设计源文件与审计_design_audit/v6_notes.md)为准：需在 EDA 中审核铜层、重跑 DRC、重新导出验证后才制板。
- 2026-12-26 的硬件交接明确把固件/上位机排除在硬件验收范围之外，旧版警示不能用来否定后来新增的代码或测试记录。本目录带当前 v6 固件与上位机源码、引脚扫描和离线 BOM/CPL 材料；历史 L0/L1、示例读数属于当时版本与台架，不是这次上传时重新做的硬件试验。此次公开仅核实文件结构、离线自检与来源，不声称现机、真 NAND 或完整修复闭环已验收。

## 使用边界

**不要把本系列材料当成当前相机的可执行复位线或维修授权。** 目标机器事故后停止盲刷/组合键/引脚干预；NAND 全片、OOB、映射、ECC 和副本映射须先有可核验读取。新读板原件出厂空白，样本验证不能替代独立完整恢复。更广泛的系统恢复边界见 [恢复专题](../docs/topics/02-recovery.md)。

本目录保留原始设计归属、制造/固件/上位机多个独立问题及失败证据；不接受为“随便写回”的成品套件。作者自己的工程图、原理图、PCB 源、BOM、Gerber、测点、固件源、上位机与审计在此公开；本地其他仅作为私有参考的板卡版本、原始转储、无公开许可的第三方资料不跟目录自动上传。

[工作区首页](../README.md) · [电路项目入口](../docs/PROJECTS.md)
