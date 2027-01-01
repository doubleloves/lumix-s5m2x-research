# NAND RAW READER v6 — 硬件修订报告（loop-fix）

- **日期**：2026-12-26
- **范围**：只处理硬件（PCB/EDA、铺铜、Gerber、BOM/CPL、预览、硬件文档与审计）。**固件与上位机不在本轮验收范围，另行重写。**
- **前序审查**：[NAND RAW READER v6 独立审查（修复前问题清单）](../v6_硬件审查/NAND_RAW_READER_v6_REVIEW_2026-12-26.md)
- **最终事实来源**：[`04_设计源文件与审计_design_audit/v6_final_audit.json`](04_设计源文件与审计_design_audit/v6_final_audit.json)

## 结论

前序审查指出的两处 **`NAND_RE_N` / `NAND_WE_N` 同网闭环**已清除，并以单一 T 点保留 R18/R19 上拉支路的连通；同时补了 L2 GND 回流铺铜、修正了铺铜面积计算、重出了 Gerber/预览、重算了审计与哈希。最终 **client PCB DRC = 0**，顶层/内层各网 cycle rank = 0，铺铜前 build 的 `D012` 由 2 降到 **0**。

已修问题：

| 项目 | 修复前 | 修复后 |
|---|---|---|
| `NAND_RE_N` | 主路 + R19 上拉支路形成闭环（独立闭环 304.57 mil，同网重复铜 813.51 mil） | 删除回环/重复段，上拉支路只在 (1830,1132) T 点接入；cycle rank 0 |
| `NAND_WE_N` | 主路 + R18 上拉支路形成闭环（独立闭环 746.21 mil，同网重复铜 34.14 mil） | 删除回环/重复段，上拉支路只在 (1518,1114) T 点接入；cycle rank 0 |
| `D012`（build） | 2（正好在 (1265,400)/(1265,1400) 两个闭环节点） | **0** |
| 走线 | 121 polylines / 2234 segments / 77 vias；36373 mil | 121 polylines / **2148 segments** / 77 vias；**35012 mil** |
| L15 GND | 报 2756.3 mm² / 94.2%（圆弧采样有 bug，偏高） | **2733.96 mm² / 93.42%**，1 fill，0 信号线 |
| L16 3V3 | 报 2673.4 mm² / 91.4%（同上） | **2653.06 mm² / 90.66%**，1 fill，仅 D3/D5/D6/D7 |
| L2 GND | 无 | **2309.84 mm² / 78.93%**，4 fills，每个含 ≥1 个 GND via |
| 制造文件 | Gerber 带闭环；BOM/CPL 为 TSV，缺 33 行 SMT BOM | Gerber 重出（0 闭环）；BOM/CPL 转真 CSV；新增 33 行 SMT BOM |

> 注：前序审查最初用“未拆分交点、两条路线全长相加”的算法得到 1170.1 / 757.5 mil；把同网交点拆开、合并完全重合铜后，真正的独立闭环是 **304.57 / 746.21 mil**，另有 **813.51 / 34.14 mil** 的重复铜。修复用的判据是后者。

## 改了什么

### 1) 闭环与重复铜

- `NAND_RE_N`：保留 R19 → (1830,1132) 的上拉支路，从 T 点起删掉原 `track[112]` 的回环/重复段；主路 `track[107]` 保持不变。上拉支路仍把 R19 的 10k 上拉接到 NAND_RE_N。
- `NAND_WE_N`：保留 R18 → (1518,1114) 的上拉支路，删掉原 `track[111]` 从 T 点 onward 的回环/重复段；主路 `track[106]` 保持不变。
- 最终 `v6_routed.json` 共 2148 段、121 polylines、77 vias；层分布 L1 99 / L2 18 / L16 4（polyline），段数 L1 464 / L2 1313 / L16 371；总长 35011.5→35012 mil。
- 控制线新长度（mil）：`CLE 1330.36, ALE 1326.97, CE_N 1521.11, WE_N 1479.41, RE_N 2364.51, RYBY_N 1082.26, WP_N 1407.42`。
- **D0–D7 等长不变**：1036.0 / 986.6 / 1035.7 / 1036.0 / 1036.0 / 1036.0 / 1036.0 / 1036.0，max−min = 49.4 mil。
- 最终 EDA 工程、`v6_routed.json` 与底铜 Gerber 的拓扑均复核：各层各网 cycle rank 0；GBL 1313 条 track segment，0 条闭环边。EDA 保存时把 T 点旁的 (1518,1114)–(1554,1114) 共线主路段在 (1530,1114) 分成两段，属于几何等价的分段，不引入环或断路。

### 2) 补 L2 GND 回流铺铜

- L2 旧设计没有 GND 铜皮，其相邻参考面是 L16 3V3（还被 D3/D5/D6/D7 切槽）。本轮在 L2 加了 GND pour：
  - 面积 2309.84 mm²，覆盖 78.93%，4 个 island（2162.74 / 137.79 / 1.06 / 8.25 mm²）。
  - 每个 island 至少包含一个 GND via 中心点（点在多边形检查）；GND fill 总数 5。
- L15 GND 仍为 1 个 fill、0 信号线；L16 3V3 仍为 1 个 fill、仅 4 条数据线。新增 L2 GND 后 client PCB DRC 仍为 0。

### 3) 铺铜面积修正

- 修了 `04_设计源文件与审计_design_audit/scripts/v6_pour_area.py` 中把度当弧度的 bug（`math.radians(ang)/10` → `ang/10`）。
- 重算：L15 GND **2733.96 mm² / 93.42%**；L16 3V3 **2653.06 mm² / 90.66%**；L2 GND **2309.84 mm² / 78.93%**。
- 旧值 94.2% / 91.4% 已作废。`v6_postpour_state.json` 和 `v6_final_audit.json` 已更新。

### 4) 制造 / 文档同步

- 重新从 EDA 导出 `NAND_RAW_READER_v6_Gerber.zip`（15 项；底铜 `Copper Areas: 4`，内层 G1/G2 各 1 个铜区；板框、175 pad、77 via、钻孔未变）。
- 新增 **33 行展开 SMT BOM**：`01_投版制造_manufacturing/NAND_RAW_READER_v6_SMT_BOM.csv`，与 `CPL_smt.csv` 的 33 个位号一一对应。
- `BOM_eda/BOM_utf8/CPL_eda/CPL_utf8/CPL_smt` 从 Tab 分隔转为真逗号 CSV（内容未变；哈希变化）。
- 重出 `03_预览图_preview/pcb.png`、`layers_4up.png`；删除旧计划 `04_.../v6_plan.md`、`03_预览图_preview/v6_plan.png`。
- 重写 README-v6、HANDOFF-v6、01 制造 README、04 v6_notes，统一编号目录路径与修复后数字；父目录同名 README/HANDOFF 同步。
- `v6_final_audit.json` 重建：sha256 清单重新采集，`D012=0`、`revision=2026-12-26 hardware-loop-fix`，并把固件/上位机标为“`not reviewed ... will be rewritten separately`”（不再将旧 host_test/UF2 作为硬件验收依据）。

### 5) 本轮没动 / 仍是建议项

以下前序审查中的“优化建议”未修改，避免在闭环修复外扩大改动面：额外去耦位置/容值、R1–R15 源端距离、R16 上拉 10k→更低阻值、安装孔、复位键/SWD 测试点、U1 pin1 丝印、LED 阴极丝印/DIP 文字等。它们不阻塞硬件正确性，但建议在后续改版或下单时核实。
- U1 合宙核心板 pinout 仍来自用户板/iBOM，未外证。
- JLC CAM 的 BGA 钢网、两份钻孔文件的 via 去重、丝印避让未在本机验证。
- SI 未实测；L2 回流已补但边沿/RYBY 上升沿建议首板示波器确认。
- **固件与上位机不在本轮**：05/06 目录里此前阶段产生的改动保留在工程中，但本轮硬件文档与审计不引用、不验收；固件将另行重写。
- L3 真 NAND 读写尚未实测。

## 复算入口

```bash
cd <workdir>/pcb/NAND_RAW_READER_v6
PYTHONDONTWRITEBYTECODE=1 python3 04_设计源文件与审计_design_audit/scripts/v6_postpour_state.py
PYTHONDONTWRITEBYTECODE=1 python3 04_设计源文件与审计_design_audit/scripts/v6_make_audit.py
```

- DRC 证据：`v6_client_drc.json`（0）、`v6_sch_drc.json`（0/0/0）、`v6_build_final.json`（D012=0）。
- 最终审查/几何/布线：`v6_final_audit.json`、`v6_routed.json`、`v6_geometry.json`。

## 交付完整性

- 根目录（本文件所在）：README-v6、HANDOFF-v6、FIX_REPORT（本文件）、01–06。
- 机械校验清单：`MANIFEST.sha256`（本文件生成后另附）。
- 历史问题清单：[`../v6_硬件审查/NAND_RAW_READER_v6_REVIEW_2026-12-26.md`](../v6_硬件审查/NAND_RAW_READER_v6_REVIEW_2026-12-26.md)（修复前状态，不是当前验收）。
