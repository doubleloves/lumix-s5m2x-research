# 05_数据 · 2026-12-13 深挖增补数据说明

> 本目录的 `master_rows.csv` 已合并为 **20,883 行**（20,063 基线 + 820 深挖）；`master_rows_20261207_baseline.csv` 保留原 20,063 行。`schema.md` 不变。

| 文件 | 行/规模 | 用途 |
|---|---:|---|
| `deep_rows.csv` | 820 行 × 18 列 | 与旧 schema 完全兼容的新增事实；`rid` 全局唯一、不与旧 master 冲突 |
| `deep_rows_v2.csv` | 820 行 × 24 列 | 前 18 列同上，后 6 列 `evidence_kind/writer/reader/condition/lifecycle/verify` |
| `relations.csv` | 228 条 | 写者→读者→条件；`rid` 均可在 `deep_rows.csv` 找到（04/07 的合成 REL 编号已按证据/主题锚定，映射见 `relation_remap.csv`） |
| `relation_remap.csv` | 58 条 | 04/07 关系锚点重映射表（只改锚点，不改 subject/writer/reader） |
| `rid_remap.csv` | 224 条 | 01/05/06 原始 rid 与旧 master 冲突的交付版重编号映射（78/29/117） |
| `corrections.csv` | C01–C26（含 C02b，27 条） | 旧包错误/陈旧表述/口径裁决 |
| `unused_evidence.csv` | U01–U12 | 443 内已有但旧分析未消化的证据 |
| `post443_evidence_map.csv` | 10 组 | 443 之后哪些报告改变了 443 的结论/补了缺口 |
| `component_manifest.csv` | 58 行 | UPD 58 组件逐条 SHA-256 复核（58/58 一致） |
| `443data_file_index.csv` | 1,159 行 | `443-data/` 全文件索引（路径/大小/SHA），129.7 MB 原始证据不复制进包 |
| `source_duplicate_rows.csv` | 9 行 | 源 `rows.csv` 中 FDLG-0001..0009 的重复 rid |
| `package_inventory.csv` | 245 行 | **增补前**交付包 245 文件快照（审计基线） |
| `writer_reader_gap.csv` | 17 行 | 旧包按 WF 的写者/读者覆盖率 |
| `schema_diagnostics.csv` | 10 行 | 旧 master 的 lane/layer/flow/写者读者等结构问题 |
| `schema_v2.md` | — | 24 列扩展规范与关系表合同 |

## 读法

1. 想按旧工具处理：只读 `deep_rows.csv`（18 列）；
2. 想追“谁写→谁读→何时”：`deep_rows_v2.csv` + `relations.csv`；
3. 想核旧包错误：`corrections.csv`；需要旧基线时用 `master_rows_20261207_baseline.csv`；
4. 想核原始证据是否在包外：`443data_file_index.csv`；
5. 想看旧包结构问题：`schema_diagnostics.csv`、`writer_reader_gap.csv`。

## 口径

- canonical `master_rows.csv` = 20,063 baseline + 820 深挖 = 20,883 行；旧基线单独保留；`deep_rows.csv` 保留为增补子集，便于回滚/对照。
- 04/07 关系表原本使用 `REL-xxxx` 合成编号；本次为满足外键，按证据中的真实 rid / 主题词面 / 域首行锚定到真实 `deep_rows.rid`，映射公开在 `relation_remap.csv`。
- `deep_rows_v2` 的 `writer/reader` 由 `relations.csv` 按 rid 聚合；没有关系的行写 `○`，不把未知写成已知。
