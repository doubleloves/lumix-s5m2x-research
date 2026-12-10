# 尼康 Z6 3.80 AF 深挖 — 证据与复现

> 配套报告：`af-research\docs\004-尼康对焦运作逻辑.md`
> 本目录所有地址为 eg 模块文件偏移；VA = `0x10000000 + 偏移`。

## 1. 输入

| 文件 | 大小 | 说明 |
|---|---:|---|
| `../sonynikon/private/Z_6_0380.dec` | 34,923,366 | 解密完整镜像 |
| `../sonynikon/private/Z6_eg.bin` | 33,502,842 | eg 模块（dec 偏移 0x8E0B4） |

## 2. 关键复现命令

```powershell
# 2.1 确认基址 0x10000000：统计落在 [0x10000000,0x12000000) 的 u32
python scan2.py          # 输出 total runtime ptrs 202506

# 2.2 任务清单导出
python tablecsv.py       # 输出 task_table.csv（277 条）

# 2.3 任务清单“无引用”证明
python decscan.py        # 全 dec 扫描 0x11F72724 等 → 0 命中

# 2.4 T-Kernel SVC 桩枚举
python stubs.py          # svc#9 桩 35 个
python stubs6.py         # svc#6 桩 57 个，含 TFN 字面量

# 2.5 tk_cre_tsk 调用者（ARM BL + Thumb BL）
python callers_cre.py    # 唯一调用点 0x1AA44

# 2.6 AF dump 链路反汇编
python savedis.py        # dis_80E46.txt / dis_80DF4.txt
```

## 3. 已验证事实（地址级）

| 事实 | 地址/值 | 验证方式 |
|---|---|---|
| VA 基址 | 0x10000000 | 202,506 个指针 + 抽验 0x10038BB8/0x100F2F10 |
| T-Kernel 版本 | `SMP T-Kernel Version 1.00.01` @0x32F65 | 字符串 |
| TFN_CRE_TSK | 0x80010100 @桩 0x15FFC（字面量 0x1601C） | 桩模式+字面量 |
| cre_tsk 唯一调用点 | 0x1AA44（函数 0x1A9C4，ARM） | BL 扫描 |
| T_CTSK 栈布局 | [sp]=exinf,[sp+4]=1,[sp+8]=task,[sp+0xc]=6,[sp+0x10]=0x200 | 反汇编 |
| 任务清单 | 0x1F72724–0x1F74570，28 B/条，277 条 | 结构解析 |
| PDAF/CONTAF/AFLENS/AFSVC | 0x1F741F0 / 0x1F7420C / 0x1F74228 / 0x1F741D4 | 清单 |
| 清单无代码引用 | 全 dec：0 命中 | decscan.py |
| AF dump 调度器 | 0x80E46，读配置 0x296/0x29D | ADR→0x80FC8/0x80FDC 校验 |
| AF/PDAF 文件名 | `A:\Af%03d.bin` @0x80FC8 / `A:\PdAf%03d.bin` @0x80FDC | ADR 计算 |
| PDAF 数据块指针 | `[AF对象+0x12C]`（0x80EC2） | 反汇编 |
| 文件写入后端 | open 0x25DC8A / write 0x25DBF8 / close 0x25DB7C | 调用链 |
| AF 模式串 | 0x3071D0（8 B/条：AF-S/AF-C/AF-A/AF-F） | hexdump |
| AF 模式分派 | 0x8101E–0x8102C，`ldrb r7,[ctx+0x130]` | 反汇编 |
| 命名队列 | AfSvQue@0x821C8、AfLensQue@0xF2F10、AeSvQue@0x726D8 | 字符串 |
| AF 镜头限位错误 | 0x504644 / 0x504658 / 0x50444C | 字符串 |

## 4. 未确认（明确记录）

- PDAF/CONTAF/AFLENS 的运行入口：eg 内无创建、无清单引用 → 在 ex1620。
- PD 像素来源、SAD/视差、defocus 换算：未定位。
- 相位/反差交替判据：未定位（候选字段 ctx+0x130 / +0x140）。
- 3D 追踪：eg 内无 eye/face/subject 字符串。

## 5. Ghidra 脚本

`DecompileAt.java`：按 `TMode` 建函数并输出伪 C。用法见报告 §2.3。

## 6. 环境限制

<emulator-host>（同一台）有 Java 21 / 24 核 / 62 GB，但 Ghidra 12.2 的 570 MB 包因代理限流只拼到 546 MB，zip 不完整，本次未能运行 Ghidra。
