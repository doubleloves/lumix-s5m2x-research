# 444 版本差分图谱 QA

> 对象：`analysis/444-S5M2X_V21-V27_版本差分*`；数据源：`analysis/444-data/10a–10g`。
> 生成时间：2026-12-07；全程离线，未上机、未上传。

## 1. 数据

| 检查 | 结果 |
|---|---|
| 行数 | **1334** |
| 类别 | 7（组件 / app / kernel / rootfs / eep / 数据资产 / 语义） |
| rid 唯一 | ✅ 1334 / 0 冲突 |
| 18 列 | ✅ |
| 工作流 | WF01–WF17 全覆盖（按行分布） |
| ◆ / ◇ / ○ | **1261 / 8 / 65** |
| 地址可核行 | **1029 / 1029 = 100%**（305 条聚合/流程行标 `flow`） |

## 2. 各目录

| 目录 | 行数 | 说明 |
|---|---:|---|
| 10a-container | 221 | 7 版 UPD 头、58 组件×7、8 子镜像×7、6 组相邻差 |
| 10b-app | 278 | 7 版 app 提取/raw diff/对齐 diff/表区/字符串 |
| 10c-kernel | 290 | kernel/UBoot/DTB/image7 逐对比 |
| 10d-rootfs | 178 | 14 份 squashfs 解树、文件级 diff |
| 10e-eep | 121 | eep_fix/adj/ow/act/exp 逐字节 |
| 10f-data | 138 | LUT/grid/NPU/OSD/music/DSP |
| 10g-semantic | 108 | 逐版语义 + 补丁可移植性 |

## 3. 产物

- `444-S5M2X_V21-V27_版本差分图谱.html`（877 KB，JS 语法校验通过）
- `444-S5M2X_V21-V27_版本差分总表.xlsx`（9 工作表：总览/全部/7 类）
- `444-S5M2X_V21-V27_版本差分报告.md`（254 KB，7 章 + 附录）
- `analysis/444-data/versiondiff_rows.csv`（1334 行聚合表）

## 4. 关键结论

- **V2.4 是结构断点**：app 从 program#0 拆入 compress_pr；program 97.5→46.9 MB；新增 grid_data。
- **U-Boot/DTB/image7**：V2.1–V2.7 七版可直移（U-Boot 仅 7–12 B 日期串；DTB/image7 0 差异）。
- **kernel**：V2.4.6=V2.5.2=V2.6.1 整份相同；V2.3 唯一大差（4.7 KB，builder 名导致布局位移）；其余 90–272 B。
- **eep**：V2.2–V2.7 偏移一致；V2.1 用 +0x200 坐标系；V2.4 唯一改 AF 门限。
- **rootfs**：V2.4.6=V2.5.2=V2.6.1 两份 squashfs 逐字节相同；V2.7 全量重建（90/408 仅 build-id）。
- **app**：raw 差 47–86%，对齐后 60.3%（V2.6→V2.7）；10 类静态资产 + 125 gamma + 12 组 3D LUT 共 787,704 B 七版逐字节相同。

## 5. 限制

- 10b 的 V2.1–V2.3 app 从 `program#0+0x170B4` 提取（V2.4 才拆出 compress_pr），链接基址 `0x1_0F93D0B4` 与 V2.4+ 不同。
- 对齐相同率只度量逐字节相同，不等价于语义相同。
- 10a/10f 的聚合行（组件 SHA/size、版本计数）无单字节地址，按 `flow` 处理。
