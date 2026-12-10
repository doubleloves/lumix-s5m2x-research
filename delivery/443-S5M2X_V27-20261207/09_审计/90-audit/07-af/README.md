# 90-audit / 07-af — WF07（AF/AE/AWB/镜头）审计

> 任务：task-47（AUD-07 AF/AE/AWB 审计）。只读静态复核，**不改任何源文件**；不写密钥/S9、不上传。

## 产出

| 文件 | 说明 |
|---|---|
| `fixes.csv` | 主交付：46 行修正/标注建议，列 `rid,field,old,new,action,reason,evidence,confidence` |
| `evidence/verify_bin.py` + `verify_bin.out.txt` | EEP 参数、F 值表、ISO 表、AWB 27 点曲线、AF Info schema 的二进制复核 |
| `evidence/verify_dis.py` + `verify_dis.out.txt` | 光圈门 0x374450 全段 capstone、AWB getter/增益、镜头协议、EEP 读点反汇编 |
| `evidence/verify_misc.out.txt` / `verify_scan.out.txt` | IO 映射表、字符串、指针数组、0x434620/0x5C22 读点、R2Y 名表 |
| `evidence/verify_readsites.out.txt` | 全镜像 ldrh/ldrsh 立即数扫描（eep+0x5Cxx / 0x32C 读点清单） |
| `build_fixes.py` | 由上述证据生成 fixes.csv 的脚本（可复跑） |

## 方法

- `rows` 取自 `analysis/443-data/00-base/master_rows.csv` 的 WF07 共 507 行；其中 `work/audit/ambiguous.csv` 的 WF07 歧义行 31 条**全部覆盖**（构建脚本自带 coverage 断言）。
- 二进制：`work/compress_pr_app.bin`（VA=file+0x1_1CA36000）、`work/upd_tools/out/v27_plain/18_eep_fix.bin`（并与 v26 对照）、`work/rmread`/`work/pdaf_verify` 的 5 份 4936 B AF Info 真机 dump、`analysis/comps/11_postboot5_r.bin`。
- 说明：`work/audit/` 里**没有 `same_addr.csv`**（只有 scan.json 的 `same_addr` 数组）；同地址复用请用 `scan.json` 或 `90-audit/x-field/same_addr_groups.txt`。

## 重点复核结论（全部带 file offset）

### 1) 光圈门 0x5C26 / 0x5C40 / 0x5C7E（◆）

- 函数 file `0x374450`（VA `0x1_1CDAA450`）：`lens+0x28`（或 ctx+0x720 路径）光圈编码 +42 → `idx=3*(x>>8)+(x&0xFF)/85` → 28 项 F 表（file `0x14F4DF0`，100…2200，逐项与声称序列相同）。
- 三个 eep 读点 + 两个曝光界（eep 值 V2.6 = V2.7）：
  - `eep+0x5C26 = 800 (F8.0)` @ file `0x3745A8`（默认路径）
  - `eep+0x5C40 = 1800 (F18.0)` @ file `0x37451C`（特殊分支兜底；行内旧写 0x374510 是 adrp 起点 → 已改）
  - `eep+0x5C7E = 1800 (F18.0)` @ file `0x374654`（特殊镜头上路）
  - `eep+0x5C42 = 1835` @ `0x3745C0`；`eep+0x5C46 = 0` @ `0x3745CC`（曝光界）
- 特殊分支**双条件**：`cam+0x14F8==0x101` **且** `cam+0xBA4>0x401F`；0x5C7E 触发条件三选一（见 fixes.csv AF4-0065）。末尾 `cam+0x818 bit4=1` 时强制返回 0（旁路位；bit4=0 才保留门的判定）。
- ⇒ AGENTS.md 的“两条 1800 门限”总结漏了 0x5C40 这条兜底；行级已按三条门限修正。
- `eep+0x5C22`：确有读取（0x38AABC/0x38AAFC 等 5 处），但不在 0x374450 门内，“备用光圈门限”无代码支撑 → 降 ○（AF4-0315）。

### 2) AE ISO 表（◆ 表结构）

- file `0x14F3E30` 起 **52 项 × 8 B = 416 B**：`+0 u16 整数码 / +2 s16 分数码 / +4 u32 ISO`；ISO 50–204800。
- 整数码 ISO≤6400 每档 +6、≥12800 每档 +7；分数码按 1/6 档量化（85/128/171 = 0x55/0x80/0xAB）。
- 重复 ISO 恰好 5 对：12800/25600/51200/102400/204800，同 frac、整数码 +1（51/52、58/59、65/66、72/73、79/80）→ 双增益切换点（◇ 语义）。

### 3) AWB temp[2] 量纲（◆）

- A/B 是内部 2 分量色度坐标，**不是 Kelvin、不是 gain**：B 经 27 点描述符 mired→CCT（0x435240→0x4353A0，端点常量 1800K/11500K）；A 为 locus 正交 tint（0x4356B0 残差 A−k·B，钳 ±0x20000）；增益由 temp 仿射导出（0x435AC0 端点 1712/2112；0x4406A0 3×u16）。
- 27 点描述符表 file `0x1CB8398`（24 B/项：K、mired16.16、eep A/B 指针），mired=round(1e6/K×65536) 27/27 成立；eep 曲线 `0x300` A 1158→2602、B 799→2294。
- 唯一未决：A/B 的原始像素比值公式 ○（已在行内明示）。
- AF-0725：0x439108/0x43B5A8 均直接读 eep+0x32C/0x32E 并原样返回（指针槽 = 0x10F870000）；该对=K5000 项 (2060,2054)，“固定参考”用途仍 ○。

### 4) 镜头协议（◆）

- CSIO8：逻辑通道 12 → 物理端口 8（通道表 VA `0x1_1EC7ECE0`+12×4 = 8）；初始化 file `0x748350` 开通道 12、12.5 Mbaud（0x00BEBC20 = 12,500,000）。
- 读 API `0x7486B0`（cmp #0x2FFF 选 2/4 B 载荷）、分发器 `0x1005370`（cmp #0xC）、传输包装 `0x7F3D50`；ASM 命令名 vReadDefocusData 等在 app `0x1E23F88` 起。
- `24_lens_hist` 组件存在（393216 B，全 0）；AF 镜头能力表仍未定位（AF4-0336 保持 ○）。

### 5) AF Info 4936 B（◆）

- 13 TLV：104 B 头 + 4832 B 载荷 = 4936；5 份真机 dump 逐字节消费 4936/4936。
- 逐条长度：4+1264+350+16+2+2+64+2+2+2+3120+2+2 = 4832。
- AFFace 350 B（头部 e8 03 e8 03…，内部布局 ○）；PDAFFrameNum 实测 **0x2911=10513**（旧行 0x0531=1329 为 R14 旧样本，已不可复现 → 修正 AF4-0305）。

## 未决（保持 ○ / 明确标注）

AF-0013（AE 测光表地址）、AF2-0007（AF 区网格）、AF2-0014、AF2-0017、AF-0776、AF4-0335、AF4-0336、AF-0744（+0x40..+0x74 填块者）、AF4-0315（0x5C22 用途）、AWB2-0063/0064（flicker 阈值/消费链）、AF4-0295（AFFace 载荷）等，详见 fixes.csv 中 `action=annotate|downgrade` 行。

## 合规

- 未修改固件/源文件；未写任何密钥、序列号、S9 细节；未上传。
