# 04-isp · WF06/WF08 深挖交付（S5M2X V2.7）

> 任务 `task-4`。纯离线只读：只读本机既有工件，**未连相机、未启动 QEMU、未访问网络、未写 NAND/包/镜像**；
> 只写本目录（`analysis/443-deep-data/04-isp/`），未改 `analysis/443-S5M2X_V27_交付包/`、`analysis/443-data/`、INDEX/TODO。

## 一、产物清单

| 文件 | 说明 |
|---|---|
| `section.md` | 正文：ISP 块图、B2B 966 覆盖/未覆盖、R2Y 27 组与 MC/GM 实际内容、色彩表（CC0/CC2/RCG）、CNR/3DNR/WNR/YSPR + V-Log 四处换套、LTM 曲线 RAM、WF08 拍照链（RW2/JPEG/CameraIFD/MakerNote/EXIF 模板/缩略图/DNG）、旧包 ○ 升级台账、14 条勘误复核、未决清单、复现 |
| `rows.csv` | **103 行 × 18 列**（schema 见 `443-S5M2X_V27_交付包/05_数据/schema.md`）；置信度 **◆87 / ◇15 / ○1**（◆ 84.5%） |
| `relations.csv` | **32 条**“谁写→谁读→何时”，列固定 `rid,subject,writer,reader,condition,evidence,confidence`；覆盖 B2B/B2R/LTM/TDNR/R2Y/CNR 的 setter→block→consumer 与拍照写文件关系 |
| `graph.json` | WF06（14 节点）/ WF08（10 节点）两张工作流图，节点 rows 关联 rid |
| `evidence/` | 6 个复现脚本 + 生成的 CSV/反汇编/txt + `SHA256SUMS.txt`（34 个工件） |
| `qa.py` | 49 项自检（列/rid/枚举/◆ 比例/地址格式/证据存在/relations/graph/section/evidence/SHA） |
| `README.md` | 本文件 |

## 二、关键数字

- **ISP 块**：B2B `0x16200000`+unit·0x8000（966 reg/38 子块）、B2R `0x16220000`+pipe·0x1000（176）、LTM `0x16240000`+pipe·0x2000（217）、TDNR `0x162C0000`（154）、R2Y `0x16300000`+pipe·0x80000（1439/pipe，27 组）、CNR `0x16400000`（2124）、RSZ `0x16420000`（2035）；LTM 表 RAM `0x16A40000`、R2Y TDL `0x16B00000`。
- **B2B 966 覆盖**：静态写者 **270/966（28.0%）**、静态位域 **147/966（15.2%）**（119 COVER 权威口径）；124 模拟器动态写 281 偏移/283 位段（◇ 引用既有工件）。**未覆盖清单 697 条** → `evidence/b2b_uncovered.txt` + `b2b_uncovered_by_sub.csv`。
- **MC/GM 实际内容**：MC 4 张 12×9 静态表 **68/68 全单位阵**（0x400=1.0 Q10）⇒ 非平凡 MC 系数在静态/eep 不存在；GM gamma 126 条记录直读（V-Log rec109 Ymax=771、HLG rec0 Ymax=1302、SDR rec90=1023、16bit rec26=57787）。
- **V-Log 换套量化**：CNR 普通 k=2 vs V-Log k=128（H 向 ×64）；V-Log 主记录 7 条参数逐字节同且阈值顶满 10-bit；style7 与 style15 的 CC0/CC2 逐值相同。
- **13 版 eep_fix 冻结**：CNR/3DNR/WNR/YSPR/SRO **13/13 唯一哈希=1**；仅 R2Y 表区（4 哈希）与 LTM 页（3 哈希）变过。
- **WF08 文件闭环**：RW2 `IIU\0`@0 + IFD0@0x18 + CameraIFD@0x6D2(count 89)；内嵌预览=IFD0 `0x002E`（file 0x1800，466,711 B JPEG）与 `0x0127`（file 0x73800，4,191,744 B）；CameraIFD 与 app 写出器 `tag/type/count 89/89` 全同；JPEG MakerNote@0x5CA 29,268 B/197 条、IFD1 缩略图 160×120/5,421 B；postboot1 EXIF 模板 0x315DA0/0x249E B（IFD0 10/Exif 9/IFD1 8，缩略图 160×120）。
- **旧包 ○ 升级台账**：WF06/WF08 共 308 个 ○ → **静态升级 149（◆8/◇141）**，**159 仍 ○ 且逐条写明缺哪一项**（`evidence/wf06_wf08_open_upgrades.csv`）。

## 三、复现

```bash
cd <workspace>
python3 analysis/443-deep-data/04-isp/evidence/ev_isp_blocks.py
python3 analysis/443-deep-data/04-isp/evidence/ev_addr_formula.py
python3 analysis/443-deep-data/04-isp/evidence/ev_color_tables.py
python3 analysis/443-deep-data/04-isp/evidence/ev_eep_nr.py
python3 analysis/443-deep-data/04-isp/evidence/ev_photo_files.py
python3 analysis/443-deep-data/04-isp/evidence/ev_open_upgrade.py
python3 analysis/443-deep-data/04-isp/gen_deliverables.py
python3 analysis/443-deep-data/04-isp/qa.py    # 期望 49 PASS / 0 FAIL
```

输入（只读）：`work/compress_pr_app.bin`、`analysis/comps/{18_eep_fix,07_postboot1_r}.bin`、
`work/upd_tools/out/v*_plain/*_eep_fix.bin`（13 版）、`work/photos/{P1074777.RW2,P1074903.JPG}`、
`analysis/443-data/{25-isp-registers,64-r2y-regs,84-b2b-bits,103-b2b-masks,119-b2b-mask2,124-b2b-live-masks,92-cif-tags,09n-exif}`。

## 四、边界

1. 本目录所有结论分 **◆ 直证 / ◇ 强推断（含引用既有工件未复跑）/ ○ 未闭环**；引用他域工件（如 124 动态位段、97 GPU、106 跨机型）均标 ◇ 并注明“引用未复验”。
2. **未做动态**：未跑模拟器/未连相机，因此 B2B RTOS 写序、live 位域、运行期 DRAM 矩阵、RW2 预览 tag 写出代码、标准 JPEG IFD0 动态写者均为 ○。
3. **未改共享文件**：`443-S5M2X_V27_交付包/`、`443-data/`、master_rows 均未改动；升级台账是“对照建议”，不直接回写旧包。
4. 合规：无密钥/序列号/公网 IP/口令；未上传。
