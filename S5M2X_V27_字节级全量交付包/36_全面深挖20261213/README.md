# 443 全面深挖增补（2026-12-13）

> 本目录是 2026-12-13 对 443 包的全面深挖增补，**20,063 行基线保留；canonical master 已合并为 20,883 行；不改 1–117 章**。
> **2026-12-14**：七域正文已并入 `03_报告/S5M2X_V27_字节级寄存器级全拆解.md` 第 118 章（§118.10）；本目录保留为原始证据/机器可读数据。
> 只做离线静态/既有工件分析；未连接相机、未跑 QEMU/Unicorn、未改固件、未写 NAND。
> **2026-12-15**：PD/PDAF **消费侧**（f_entry→product→End→StatPas→CE→PD→AF）增补为主体报告第 119 章（补 §118 C09 缺口；含真机探针 v9.0/v9.1 实测）；同日全量参数复核与反编译并入 `../37_参数复核20261215/`（第 120 章）。

## 一句话

旧包不是“不能再挖”，而是“停在读出一侧 + 写者/读者没有成为一等字段”。本次按 17 条工作流拆成 7 个域，补原始字节、调用链、写者-读者、证据等级与纠错；新增行独立存放，旧数据可追溯。

> 01/05/06 的部分原始 rid 与旧 master 冲突（78/29/117，共 224 条），交付版统一重编号为 `DEEP-01-*` / `DEEP-05-*` / `DEEP-06-*`；映射见 `../05_数据/rid_remap.csv`。

## 目录

| 目录 | 工作流 | 内容 |
|---|---|---|
| `00_跨域审计/` | 全 WF | 旧包文件/数据/证据/合规审计、源数据索引、纠错表 |
| `01_启动升级恢复/` | WF01/WF02/WF16 | UPD→program→loader1→RTOS/app→U-Boot→Linux；更新器/NAND/恢复 |
| `02_核心系统/` | WF03/WF04/WF14 | 内存映射、PMU/CCU/IRQ、T-Kernel/任务/SVC/ICC |
| `03_传感器AF/` | WF05/WF07 | SDM/TG/VdOut/ims、PD 生产者、AFPB/STAT.AF、AF 门 |
| `04_ISP拍照/` | WF06/WF08 | B2B/B2R/LTM/TDNR/R2Y/CNR、拍照/EXIF/RW2 |
| `05_视频显示音频/` | WF09/WF10/WF11 | 模式→编码、DISP、OSD、AVIO/Codec |
| `06_存储IO/` | WF12/WF13 | SD/DFS/NAND、USB/PTP、WiFi/HTTP |
| `07_Linux调试/` | WF15/WF17 | init/守护进程/ICC、服务模式/EL3/UART |

## 数据

- `../05_数据/master_rows.csv`：**20,883 行** canonical（20,063 基线 + 820 深挖）；基线在 `master_rows_20261207_baseline.csv`；
- `../05_数据/deep_rows.csv`：**820** 行，18 列与旧 schema 兼容；
- `../05_数据/relations.csv`：**228** 条 writer→reader 关系；
- `../05_数据/relation_remap.csv`：04/07 的 58 条关系锚点重映射（只改锚点，不改语义）；
- `../05_数据/deep_rows_v2.csv`：24 列，附 `evidence_kind/writer/reader/condition/lifecycle/verify`；
- `../05_数据/component_manifest.csv`：58 个 UPD 组件逐条 SHA 复核；
- `../05_数据/443data_file_index.csv`：1,159 个源文件全索引（129.7 MB 原始证据不复制进包）；
- `../05_数据/corrections.csv`、`unused_evidence.csv`、`post443_evidence_map.csv`：纠错与证据归并。

## 怎么读

1. 先读 `00_跨域审计/package_audit.md`：旧包到底缺什么；
2. 再按工作流读七域 `section.md`；
3. 查机器可读事实用 `05_数据/deep_rows*.csv`；
4. 查“谁写谁读”用 `relations.csv`；
5. 查旧包错误用 `corrections.csv`；canonical master 已合并，20,063 行基线在 `05_数据/master_rows_20261207_baseline.csv`。

## 边界

- 深层运行期（PD 产品/CE 实际写/PAS DMA/AFPB/STAT.AF）仍缺真机只读观测，已在各域标 ○；
- 本目录不是发布包；外发前按 `00_跨域审计/compliance_local_only.md` 脱敏；
- 任何补丁/上机动作另按 `HANDOVER/PRE-CHANGE-CHECKLIST.md` 与真机 SOP。
