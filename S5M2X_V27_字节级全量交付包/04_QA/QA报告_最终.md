# 最终 QA 报告（第三轮补齐后）

> **历史基线说明（2026-12-14）**：本报告反映 2026-12-07/08 的 7,834 行基线；当前 canonical master 为 20,883 行（20,063 基线），且 2026-12-13 已新增 820 行深挖数据。**最新校验见 `QA报告_第118章深挖.md`**；本文件只作历史存档，文中的 7,834 行/729 flow 不再代表现状。

> 基线：`master_rows.csv` **7834 行**（4673 基线 + 3161 第三轮新增）。
> 数据源：`analysis/443-data/00-base/master_rows.csv`；扫描：`90-qa/final2/scan.json`；抽样：`90-qa/final2/sample.csv`。

## 1. 结构

| 检查 | 结果 |
|---|---|
| 18 列表头 | ✅ |
| rid 唯一 | ✅ 7834 / 0 冲突 |
| 17 工作流覆盖 | ✅ 17/17 |
| meaning/evidence/confidence 非空 | ✅ |
| 36-bit 写法 | ✅ 0 违规 |
| 64-bit 内核 VA 未被搬进 PA | ✅ `build_atlas.fix_addr` 已加 36-bit 限定 |
| flow 行分类 | ✅ 729 条（脚本/进程/设备/协议步骤，无字节地址），`tags` 含 `flow` |
| 地址可核行覆盖率 | ✅ **7105 / 7105 = 100%**（flow 行不计入） |

## 2. 基础自动 QA

- `qa_checks.py`：**39 / 39 通过**
- UPD 大小/magic/CRC/58 记录、program 8 子镜像/尾部 FF、app/RTOS 锚点、DTB/U-Boot 字符串、rid 唯一、18 列、证据非空、VA 区间、36-bit 写法

## 3. 修正后抽样（320 条）

| 判定 | 条数 | 说明 |
|---|---:|---|
| HIT | 190 | 地址/偏移/文件命中；带坐标行 190/191 = **99.5%** |
| MIXED | 73 | 主要是 evidence 路径写法/行号后缀 |
| NA | 56 | 流程性行，无可核地址 |
| FAIL | 1 | MED-0842（postboot1 双基址口径争议），已降级为 ○ |

- 硬错误 `postboot1_region` 仅 1 条，已处理。
- 证据路径已做批量归一：`path:line → path 行line`、`path@0x… → path +0x…`、`path:0x… → path 0x…`（665+341 行）。剩余 223 行是报告编号/全角冒号/中文后缀等格式告警，**核心证据文件 0 缺失**。

## 4. P1/P2 修复（已全部落源）

- `build_atlas.fix_addr`：64-bit 内核 VA 不再搬进 PA（42 条）
- CLK-0134 `0x23C→0xA3C`
- SW4-0002 `0x36A00→0x10A00`，VA/PA `0x1_0F936A00`
- VID2-0134 VA/PA `0x1_1F953B80`
- SEN-0028 改 `rtos.bin+0x135860`（`0x1_0FA5B860`）
- 09h 12 条 component → `13_postboot3_r_2.bin`
- 09m 8 条 VA/PA 口径修正
- 09o 252 条 component → `compress_pr_app.bin`；11 条 register 清理
- PMU：PD 顺序表 `0x0DFF0800→0x0DFFF080`；loader1 file/VA `-0x800` 修正
- 最终 QA 追加：CLK-0136/0137、BOOT3-0161/0163 的 loader1 `+0x800` 偏移修正；PMU2-0109 VA/PA 回 `0x082067B8`；IO7-0042/LIN-0222 pa 回 `0x4_AC000008`；STOR-0022 va/pa 回 `0x1_1E8630C8/0x4_1E8630C8`

## 5. 合规

- 密钥前缀命中 **0**
- 32 位十六进制串 **0**
- 序列号 **0**
- S9 细节 **0**（仅合规声明出现字样）
- 非私网 IPv4：仅 `239.255.255.250`（SSDP/DLNA 组播，非公网单播）

## 6. 本轮新增覆盖

| 领域 | 新增行 |
|---|---:|
| WF01/02 启动 | +281 |
| WF07 AF/AE/AWB | +337 +55 |
| WF09 视频 | +135 |
| WF11 音频 | +256 |
| WF12 存储 | +265 |
| WF13 USB/PTP/网络 | +236 +149 |
| WF14/15/17 RTOS/Linux/调试 | +268 +305 |
| WF05/06 传感器/ISP | +275 |
| WF08 拍照/EXIF | +209 |
| WF04 PMIC/PMU | +105 |
| OSD/FDL/image7 | +127 |
| 修改施工索引 | 55 项（PAT） |

## 7. 仍未闭环（○）

- 外置 PMIC 型号/7-bit 地址（负结果：固件中无 I2C 配置路径）
- AVIO Audio 49 个寄存器名↔偏移一一映射；I2S BCLK 分频位
- 视频 MCE/RCM MMIO 基址与写者；逐帧描述符部分字段
- 标准 still JPEG 的 IFD0 动态填充 tag 表（运行态构建，静态不可见）
- 闪烁检测算法本体/阈值
- SVC 4 个服务码差异（R425 91 vs 本次 87）
- sub-Micon 私有协议命令表
- image7 消费者（负结果）
