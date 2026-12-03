# ddrtrain — 243 报告的中间产物

对应报告：`243-DDR训练与6GiB映射解析.md`

## 输入

- `work\smcentry\bootmon_27_full.bin`
  = `work\upd_tools\out\v27_plain\01_loader1.bin[0x800:0x20000]`
  = 129,024 B，load/entry `0x08200000`
- `work\unpacked\rtos\rtos.bin`（load `0x40F926000`）

## 脚本

| 文件 | 作用 |
|---|---|
| `p1_find_ddr.py` / `p1b_find_ddr.py` | 定位 `ddrphy_*` 字符串与 ADRP+ADD 交叉引用 |
| `p2_dump.py` / `p2b_dump.py` | 区域反汇编（p2b 带 skipdata，推荐） |
| `p3_strings.py` | 全镜像字符串 + u64 常量扫描 |
| `p4_const.py` | 原始 u32 常量搜索 |
| `p5_reglist.py` | 解码 `(u32 addr, u16 val)` 寄存器写序列 |
| `p6_xref.py` | `bl` 调用点 / adrp+add / ldr-literal 数据引用 |
| `p7_jumptable.py` | 解码 `0x0820DC08` 的 16 项 opcode 跳转表 |
| `p8_cmdlist.py` | 训练脚本缓冲解码（结果：镜像里为 0，运行时才读入） |
| `p9c_mmio.py` | 全镜像常量传播 → MMIO 访问表 |
| `p10_scan.py` | 任意二进制里扫 4/8 字节常量 |
| `p11_find_milbeaut.py` | 全固件搜 "MILBEAUT" |
| `p12_rtos_stub.py` | RTOS 页表 stub 反汇编（12 GiB 恒等映射） |
| `p13_phy_tables.py` | PHY 表 dump/对比 |
| `p14_hexdump.py` / `p15_raw.py` | 原始字节 |
| `p16_addrconv.py` / `p17_rtos_dump.py` | RTOS `addrconv` 排查（排除项） |
| `p18_artifacts.py` | 生成下方产物 + 0/F 规律校验 |

## 产物

| 文件 | 内容 |
|---|---|
| `ddr_region_0x08204400_0x08204C90.dis` | DDR 代码 548 条注解反汇编 |
| `opcode_table.json` | 16 个 opcode → 处理函数地址 |
| `mmio.txt` | 352 个 MMIO 字面地址 + 首次访问点（767 次访问） |

## 一键复现

```powershell
cd tools/ddrtrain
python p18_artifacts.py
python p9c_mmio.py > mmio.txt
python p12_rtos_stub.py
```

## 实机 PHY dump（只读，服务模式）

工具：`phy_dump.ps1` / `phy_dump.py`（底层 `work\dumpprep\tools\common.py`，0x9B 半字读）
Python：`.venv\Scripts\python.exe`

### 进服务模式（与 224 报告相同）

1. 相机关机、拔 USB 线；插一张相机格式化过的 SD 卡（卡上不要放 `.upd`/`.bin`）。
2. 模式转盘 **P**，驱动转盘 **单拍（SINGLE）**。
3. 按住 **PLAY + AF-ON** 不放，拨电源 ON → 进服务模式（设置菜单最后一项 `ROM BACKUP`）。
4. 插 USB-C，主机枚举 **`04DA:2370`**、product `DC-S5M2X`。
5. 先验链接：`& .venv\Scripts\python.exe work\ramanual\svc.py status`
   期望 `switch = 0xfc64`、`counter = 0x0`、`stub slot EMPTY`。

### 跑 dump

```powershell
cd tools/ddrtrain
.\phy_dump.ps1 -DryRun                 # 先看计划，不用相机
.\phy_dump.ps1 -Stage probe            # 16 次半字读，验证窗口可读（~10 s）
.\phy_dump.ps1                         # timing 块 142 次读（~30–60 s）
.\phy_dump.ps1 -Stage extra            # 再读 485×2
.\phy_dump.ps1 -All                    # 全量 5724 次读（半字法，慢）
.\phy_dump.ps1 -All -Method block      # 0x5C 1 KiB 块读，快（~12 块）
.\phy_analyze.py .\out                 # 汇总 + 与 ROM 默认表 0x0820DC94 比对
```

> `-Method block` 走 0x5C（1 KiB/块），快但要求该窗口能承受 1 KiB 连续读；
> **先用 `-Stage probe -Method half` 确认半字读能过，再决定用哪种批量法。**

读的地址（全部 32 位可寻址，只读）：

| 块 | 低半 | 高半 | 长度 |
|---|---|---|---|
| timing | `0x010150000` | `0x010950000` | 71 字 |
| extra | `0x01015011C` | `0x01095011C` | 485 字 |
| image | `0x010152000` | `0x010952000` | 2306 字 |

**安全边界**：只用 0x9B 读；不发 0x9C 写；不碰 flash/EEPROM。相机约 4 分钟自动关机，
长 dump 每 ~90 s 点一下触屏。读到异常（0x9B 回包不合法）立即停，不要重试写。

产物：`out/*_low_*.csv` / `*_high_*.csv` / `*_32bit.csv` / `*.u16` / `link.jsonl`。

## 核心结论（详见报告）

1. loader1 只做 **1 份 PHY 寄存器文件**：**0x902 个 32 位寄存器**，16 位总线，低半 `0x10000000+4i` / 高半 `0x10800000+4i`（`w8 ∈ {0,1}` 是低半/高半，不是通道）。
2. loader1 **没有** DRAM 控制器 rank/容量/地址解码编程（352 个 MMIO 地址全表见 `mmio.txt`）。
3. 训练脚本运行时从启动介质读入 `0x0821C000`，解释器在 `0x082047C4`，跳转表 `0x0820DC08`。
4. 训练结果 = `"MILBEAUT" + 0x6C + 2 × 0x1204`，存在 `0x4_80000000`。
5. 6 GiB = 3 × 2 GiB，边界 `0x5_80000000` = 上层 bit31。
6. `0x5_0–0x5_7` 的 0/F 严格等于 `addr[30] XOR addr[29]`（8/8 命中）→ 解码/总线假值。
