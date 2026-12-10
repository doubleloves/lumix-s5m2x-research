# afcompare —— S1R2 vs S5M2X 对焦机制对比产物

主报告：
- `analysis\238-S1R2与S5M2X对焦机制对比.md`
- `analysis\239-S1R2明文包复核与参数消费者.md`（S1R2 密钥到位后的逐指令复核；**含对 238 的 5/86 更正**）

## 一句话结论

S1R2 是 **PDAF 主、DFD 回退 + 6 败 3 胜滞回**；S5M2X 是 **DFD 主、PDAF 连 PD 区都不建**。两台都没有同帧融合。S5M2X 固件里有 S1R2 的全部 AF 模块名和同一套 eep 参数块；**20/80/100 仍是旧调校，但 5/86 平滑与 ROI 过滤已经在 S5M2X 里**（5/86 在 `+0xAD72/74`；ROI 参数 `+0x5596/97/85`），`af_cont` 历史更新则是 289 条简化版（S1R2 706 条），仲裁方向相反。

## 文件

| 文件 | 内容 |
|---|---|
| `pdf1_text.txt` | S1R2 全景报告 13 页全文（pypdf 抽取） |
| `pdf2_text.txt` | S1R2 DFD/PDAF 协作报告 12 页全文 |
| `extract_pdf.py` | PDF 抽取脚本（系统 Python + pypdf） |
| `scan_fw.py` | S5M2X 固件模块名/常量扫描 |
| `scan2.py` | 字符串邻域 + eep 参数读取 |
| `cmp_eep.py` | S5M2X vs S5M2 eep 参数对照 |
| `param_compare.csv` | S1R2 / S5M2X eep 参数逐项对照 |
| `evidence.csv` | 关键结论、出处、证据等级 |
| `s1r2_v16/` | S1R2 V1.6 首次解包尝试；加密组件失败，只剩明文组件 |
| `s1r2_v16_full/` | S1R2 V1.6 完整解包（密钥到位后，58 组件） |
| `s1r2_pr_V16.bin` | S1R2 V1.6 主程序（37,857,360 B，SHA-256 与 PDF 一致） |
| `s1r2_tools.py` | S1R2 VA/反汇编/字面量工具 |
| `trace_s1r2_eep.py` | S1R2 eep 参数消费者追踪 |
| `scan_ldr_imm.py` | 原始 LDRH/LDRSH 立即数扫描（S1R2 / S5M2X） |
| `diff_funcs.py` | 归一化函数级 diff（`af_cont`） |
| `patches/18_eep_fix_V27_56A0_65.bin` | 离线 eep 样本：`+0x56A0 80→65`，单字节；**不刷真机** |
| `patches/README.md` | 补丁说明/风险/复现 |

## 关键数字

S5M2X V2.7 `18_eep_fix.bin`：

```
+0x5D90  u16[8] = 18,24,48,72,96,192,384,384   ← 与 S1R2 V1.6 逐值相同
+0x5DAE/5DB0/5DB2 = 20,20,20                  ← S1R2 V1.3 = 5,5,5（且 S1R2 有 ×1/2/4 倍率块）
+0x56A0  = 80                                 ← S1R2 V1.3 = 65
+0x5DB8  = 100                                ← S1R2 V1.3 = 180
+0xAD72/74 = 5,86                             ← 5/86 平滑已在（S1R2 对应 +0xAD70/72）
+0x5C7E/5C42/5C46 = 1800/1835/0               ← 与 S1R2 曝光三阈值相同
+0xAC90  = 0                                  ← PDAF 能力 0=动态查镜头
+0x596E  = 2432                               ← 电子连拍分流阈值
```

读取点（239 §⑥）：

```
S1R2  +0x5DAE 0x11D71C6EC   +0x56A0 0x11D73CA44   +0xAD70/72 0x11DBE30AC/A8
S5M2X +0x5DAE 0x11CD5D000   +0x56A0 0x11CD7CC64   +0xAD72/74 0x11D1AE268/264
```

## 复现

```powershell
# PDF 全文（任意 Python 3 + pypdf）
python work/afcompare/extract_pdf.py

# 固件扫描（系统 Python 即可）
python work/afcompare/scan_fw.py
python work/afcompare/scan2.py
python work/afcompare/cmp_eep.py

# Capstone 扫描（项目 venv）
.venv/Scripts/python.exe work/afcompare/scan_ldr_imm.py
.venv/Scripts/python.exe work/afcompare/trace_s1r2_eep.py
.venv/Scripts/python.exe work/afcompare/diff_funcs.py
```

## 边界

- 纯离线，未连接相机。
- S1R2 V1.6 主程序已解出：`pr_S1R2_V16.bin` 37,857,360 B，SHA-256 `9193b854…` 与 PDF 一致；`18_eep_fix.bin` SHA-256 `51eca181…` 也一致。
- 解包产物含固件组件，**只留本地，不上传**；密钥只在 `analysis/keys/KEY_DC-S1R2.txt`，不进报告。
- S1R2 的 22 状态表、6 败 3 胜、10 门控、eep 数值、参数消费者已逐指令/逐字节复核；详见 239。
- S5M2X 的 ROI 过滤/180ms 保持判据仍未完全确认；下一步见 239 §⑪。
