# work/ —— 中间产物（本地集）

> **发布边界**：本目录含固件派生 blob（`.bin/.raw/.plf/.image`）和第三方镜头固件，
> **只留本地，不随报告发布**。发布集 = `docs/` + `visual/` + `tools/` + 根目录三份索引
> + `evidence/` 里的文本读数。

---

## 目录

| 目录 | 来源报告 | 内容 |
|---|---|---|
| `afcompare/` | 238 / 239 | S1R2 V1.6 与 S5M2X V2.7 的参数对照、消费者追踪脚本、eep 补丁样本 |
| `lensmodel/` | 222 | 第一版最小镜头模型（`s5m2_lensmodel.c`）与探针脚本 |
| `lensmodel2/` | 226 | CSIO8 帧/通道/存在性判据实验（`s5m2_lens2.c`、日志、截图） |
| `lensmodel3/` | 227 | IAF 邮箱/TCB/镜头命令表实验（`s5m2_lens3.c`、`cmdcalls.txt`、截图） |
| `emufirst/` | 221 | 过首屏脚本（`setup_ui.py`）、QMP 工具、日志与截图 |
| `sonynikon/` | 并行任务 | **不属于本项目**：另一个代理写入的 Sony/Nikon 对比材料；未纳入索引，发布时忽略 |

## 关键文件

| 文件 | 说明 |
|---|---|
| `afcompare/param_compare.csv` | S1R2 V1.2/V1.3/V1.6 vs S5M2X V2.7 的 13 项参数对照 |
| `afcompare/evidence.csv` | 238/239 的结论-出处-等级台账 |
| `afcompare/patches/18_eep_fix_V27_56A0_65.bin` | **候选 A 的离线样本**：`+0x56A0` 80→65，单字节 diff |
| `afcompare/patches/make_eep_patch.py` | 重新生成上述样本并断言"只有 1 字节不同" |
| `lensmodel3/cmdcalls.txt` | 165 个读命令 API 调用点的 `w0` 常量（130 条命令表） |
| `lensmodel3/tcbmulti.py` / `ev_tcb.txt` | IAFPTSK 的 TCB/邮箱现场 |
| `emufirst/setup_ui.py` | QMP 按键过时区首屏，最后一行输出 `VIEWFINDER OK` |

## 复制时排除了什么

- **固件/厂商二进制**：`s1r2_pr_V16.bin`、`s1r2_v16*/`、`*.plf`、`.zip`、`.image`、`.raw`、
  `*.ppm/*.rgb`（体积大、版权/合规原因）。
- **带凭据的脚本**：`remote.py`、`rsh.py`、`upload.py`、`rs.py`、`up.py`、
  `get209.py`、`host122.py`、`put209.py`、`patch_trace.py`（含 SSH 账号/口令/公网地址）。
- **第三方报告全文**：`pdf1_text.txt` / `pdf2_text.txt`（只在本地 `work/afcompare/` 保留）。

逐文件清单见 `COPY-MANIFEST.csv`；排除规则写在 `tools/import_work.py` 顶部。

## 复现

```powershell
.venv/Scripts/python.exe af-research/tools/import_work.py
```

脚本是幂等的：重复跑只会覆盖同名文件，不会删除本地新增文件。
