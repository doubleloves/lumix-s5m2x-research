# AUD-09/04 — WF09 视频 + WF04 PMU/时钟 审计（暂停快照）

> 任务：task-48（tree-e0a4c592ab90b5c0）。状态：**in_progress（用户 2026-12-07 中午要求暂停）**。
> 范围：`work/audit/ambiguous.csv` 中 WF09（16 条）+ WF04（17 条）共 33 条歧义/未定行，逐条复核；
> 交叉核对 `dup_reg.csv` 的 PMU/PD/RCP 同名组；对照 05-media / 02-hw / 08a / 08b / 08f / 09g / 09j 行与 445 报告。
> 只读静态分析；未改源文件；不写密钥/S9；不上传。

## 产物

| 文件 | 内容 |
|---|---|
| `fixes.csv` | **44 行**（fix 22 / annotate 18 / keep 4；新置信度 ◆25 / ◇12 / ○7），列=`rid,field,old,new,action,reason,evidence,confidence` |
| `evidence/verify_video.py` / `.out.txt` | RCP 全表计数、A1/B0/C20-C23 分布、码率算式反汇编、loader1 环描述块、postboot3 VclRingBuffer |
| `evidence/verify_video2.py` / `.out.txt` | StcRingPointer/StcRingbuffer 函数体与字段、ustream 12 B 头、0x1E6970 消费者 |
| `evidence/verify_pmu.py` / `.out.txt` | loader1 PD/strap/环 desc、DD_PMU、PMUCRSC、CLKSTOP2、I2C 表、UART 表、RTC、PD 名表、DTB/kallsyms 负结果 |
| `evidence/rcm_probe.py` / `.out.txt` | app 67 条 `RCM_RCM_*` 名表与 `0x1728_44xx` 读取点 |

**注：`work/audit/same_addr.csv` 在本机不存在（已全盘搜索）；本审计以 `dup_reg.csv` + 自行同址扫描替代。** 需 lead 确认是否漏发或由 x-field 代理生成中。

## 复核通过的关键修正（高优先）

1. **VID-0035 码率算式**（◆）：`×1e8、÷100` 错。实为 `C15×96,000,000(0x5B8D800)` → `umull(ctx+0x125C)` → `>>2` → `umulh(0x28F5C28F5C28F5C3)` → `>>2`（合计 **÷400**）；`ctx+0x121C=min(C11,t)`、`ctx+0x11E8=rate×B2/C11`。块内偏移 C11=0x4c、C15=0x5c、B2=0x18。
2. **VID2-0050**（◇→修正）：C20/C21 非零 **62 档**（58 HEVC + 4 AVC 4K60/50 150M），不是“76 档 HEVC”。
3. **VID2-0022/0023**（◆）：B0 是**段索引**（A/B/C/D=0/1/2/3，各段 100%），不是“按名字族 100% 对应”；AVC 同时出现在 B0=0(23 档) 与 B0=2(46 档)。
4. **PMU2-0154**（◆）：loader1 电源段原写 file 0x26AC/VA 0x08201EAC，实为 **file 0x1EAC / VA 0x082016AC**（`loader1_a64_full.dis` 地址比真实大 0x800）。同源错误还出现在 08a/09j 正文。
5. **PMU2-0094/0026/0090**（◆）：PD 顺序表写的是 **0x0DFF0800**，09j 三处 `0x0DFFF080` 为笔误（loader1 file 0x1F8C 构造 0xf080+0xdff）。
6. **VID-0055/0056/VID2-0096/0097**（◆）：loader1 环描述块真实 VA/PA = **0x08200CCC / 0x08200CD8**（原 `0x082004xx` 为 .dis 地址）。
7. **PMU2-0019**（◆）：超时循环 0x64×0x2710 已直证；但 0x1_1CA377EC 的时间单位无证据，“µs ≈1 s”降为明确 ○。
8. **CLK-0163**（◇）：8 个 CLK_IS_CRITICAL 门控中 7 个已 RUN，仅 tmr64clk STOP→RUN，不是“重开 8 个”。
9. **CLK-0143**（◇）：bfi[15:14]=0b10 直证；“函数上下文=存储/卡初始化”无证据，已删。
10. **PMU2-0141/0124**（◆）：I2C_3=0x0DFF7000 是 0xDFF 系统控制块 MMIO 页；UART 逻辑→物理映射表为 **9 项恒等 00..08**。

## 未决（保留 ○，已写缺的观测）

- **MCE/RCM MMIO 基址与写者**（VID-0049 / VID-0053 / VID2-0094）：app 的 RCM dump 读的是 **RTOS BSS 快照 0x4_172844xx（DRAM 共享窗，非 MMIO）**；下一步=追快照写入者或 MCEIS u5 路由字的运行时读取。
- **video 环“环头/槽表”**（VID-0070）：base/size（PA 0x4_C27E0000 / 0xB400000）与 12 B ustream 头已定；槽表为运行期结构，需模拟器/真机 live 读 VclRingBuffer 对象。
- **StcRingBufferManager 实现体**（VID-0066 / VID2-0117）：仅签名符号；实现体未定位。
- **外置 PMIC 型号/7-bit 地址**（PMU2-0156 / HW2-0171）：五项负结果复核 0 命中；需真机板号或 Micon UART 抓包。

## 下一步（恢复后）

1. 追 RCM 快照写入者：在 RTOS 中找对 `0x4_1728_44xx` 的写循环（当前只证 app 读）。
2. 用模拟器（离线）读 VclRingBuffer WP/RP 与槽头，补 VID-0070 的运行期布局。
3. 按 lead 的 `same_addr.csv` 补齐同址冲突核对（若该文件后来生成）。
4. 将本目录 fixes.csv 交给 lead 回填时，注意 09j 正文的三处 `0x0DFFF080` 与 08a/09j 正文的 loader1 `+0x800` 地址口径（行内数据多已正确，正文需同步勘误）。

## 合规

无密钥/IV、无机身序列号、无公网 IP/口令、无 S9 细节；全部产物留在本地，未上传；未修改 `work/unpacked/` 与其它代理目录。
