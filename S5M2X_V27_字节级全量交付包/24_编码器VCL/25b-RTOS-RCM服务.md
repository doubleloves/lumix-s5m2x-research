# C09 第二阶段：rtos.bin 的 RCM/MCE 追踪

- 日期：2026-12-07
- 范围：`work/unpacked/rtos/rtos.bin`（1,726,976 B，sha256 `d5560d15…5d843d7`）
- 方法：纯静态。字节切片比对、ADRP/MOVZ/MOVK 扫描、固定步长表解析、capstone 抽样反汇编、字符串定位。未启动/连接 QEMU，未上机。
- 产物：`analysis/443-data/25-encoder/rtos_rcm.csv`、本文件、`work/encoder/REPORT2.md`、脚本 `work/encoder/rtos_{scan,mmio,tables}.py`

---

## 1. 文件→VA 映射 ◆

| 项 | 值 | 依据 |
|---|---|---|
| `rtos.bin` | 1,726,976 B (0x1A5A00) | 文件本身 |
| 来源 | `05_program.bin` **file 0x200** 起、长 0x1A5A00 | **逐字节全等**：`05_program.bin[0x200:0x1A5A00+0x200] == rtos.bin`（match full: True） |
| 加载 PA | **0x40F926000** | `work/unpacked/rtos/README.md`；入口 `mrs x0, mpidr_el1` |
| VA 基址 | **0x10F926000** | `descriptor_objects.csv` 每行 `va − off` 恒等于 0x10F926000（例：JPEG off 0xa463c → va 0x10f9ca63c） |
| 向量表 | VA 0x10F936800 = base+0x10800 | README；`VBAR_EL1` 在 core0 启动时写入 |

⇒ **`VA = 0x10F926000 + file_offset`；PA = VA + 0x3_00000000。** 本阶段所有地址均按此换算。

---

## 2. R_RCM_* 服务表结构

### 2.1 表本身：名称表，不是函数表 ◆

- 位置：file **0x18D008–0x18DD1E**，共 **67 条**，步长 **0x32 (50)** 字节，每条为 NUL 填充的定长名称。
- 第一条 `R_RCM_RCM_ON`，最后一条 `R_RCM_RCM_SRAM_CE`。
- **记录内没有函数指针、没有 ID、没有偏移字段**（67×0x32 全部是名称+0 填充；抽 3 条逐 u32 核对）。
- **代码 xref = 0**：全镜像 ADRP+ADD 扫描对表基址 VA `0x10FAB3008` 命中 0；也没有任何 ADRP 指向页 `0x10FAB3000`。
  ⇒ 该表是**调试/追踪用的寄存器名表**，由通用 dump 工具按索引整块读取，不是服务 dispatch 表。

### 2.2 名称揭示的 RCM 寄存器模型 ◆

67 条名称可分成 8 组，直接给出 RCM 寄存器/字段清单：

| 组 | 名称 | 含义 |
|---|---|---|
| 控制 | `RCM_ON`、`RCM_MODE`、`RCM_SOFTRESET`、`RCM_ABORT`、`RCM_STATUS`、`RCM_IN_SFT` | 启停/软复位/状态 |
| 编解码 | `RCM_DEC_START`、`RCM_DEC_FMT8BIT`、`RCM_ENC_TOTAL_SIZE`、`RCM_DEC_TOTAL_SIZE` | 解码启动、8bit 格式、码流总长 |
| 地址 | `RCM_START_WADDR_L/_H`、`RCM_START_RADDR_L/_H`、`RCM_LINE_OFFSET_L/_H`、`RCM_OFFSET` | 32 位地址按 L/H 两个寄存器写入；行偏移 |
| 窗口 | `RCM_HSTART`、`RCM_HSIZE`、`RCM_VSTART`、`RCM_VSIZE` | 图像窗口 |
| Huffman | `RCM_HUFF_0..16`、`RCM_HUFF_CLIP` | 17 项 Huffman 表 + clip |
| Gamma/量化 | `RCM_GM_1..5`、`RCM_GM_SLOPE_0..5`、`RCM_GM_CLIP` | GM 表/斜率/clip |
| 初值 | `RCM_INIT_VAL_0..3` | 初始化值 |

表尾另有 13 条关键项（54–66）：`AXIW_ERR`、`AXIR_ERR`、`IRQ_STATUS`、`IRQ_RAW`、`IRQ_CLR`、`IRQ_EN`、`CLKCFG_AXI`、`CLKCFG_RCM`、`CLKCFG_RCM_ENC`、`CLKCFG_RCM_DEC`、`SRAM_SLP`、`SRAM_CE`。⇒ RCM 是带独立 **ENC/DEC 时钟门控、IRQ 状态/清除/使能、SRAM 供电控制**的完整编解码引擎，不是纯寄存器堆。

> 这套寄存器形态（START_WADDR/RADDR、LINE_OFFSET、HSTART/HSIZE、HUFF 表、TOTAL_SIZE）是**块编解码引擎**的典型寄存器组，与 JPEG/AVC 编码器的“把一帧交给硬件、轮询/中断取码流”模型一致。

### 2.3 RCM 驱动入口 ○

静态未能定位。原因：
1. 名称表不带指针，无法由表反查入口；
2. 全镜像 5,804 条 ADRP 中没有指向该名称表页的引用；
3. RCM 服务应为 ID 式分派（T-Kernel 风格），ID 表不在名称表内。

需要在后续用“ID 立即数 + 间接跳转表”或运行期 trace 才能定位。**本阶段不给假地址。**

---

## 3. MMIO 基址扫描（rtos.bin）

### 3.1 结果：**没有编译期 0x16/0x1F 编码器基址常量** ◆

| 扫描 | 结果 |
|---|---|
| ADRP 总数 | 5,804 条 / 544 页；模块内 5,065（87.3%），模块外 428 页 |
| `0x16000000–0x17FFFFFF` ADRP | **0** |
| `0x1F000000–0x1FFFFFFF` ADRP | **0** |
| MOVZ/MOVK 构造 `0x16xxxxxx` | **0**（只有 0x2940000/0x3950000/0x6940000/0x7950000 等代码偏移） |
| `0x16640000` qword 命中 9 次 | **假阳性**：全部是 `BL` 指令编码（`0x16640000` 即 `bl` imm），`rtos.dis` 已逐条确认（如 0x40f93d660） |

模块外 ADRP 页 top（均非 0x16 外设窗口，判为其它组件/DSP 地址）：

```
0x117D29000 x81   (file ex 0x1D9BC)
0x111F96000 x31   (0x1721C)
0x111F94000 x27   (0x17298)
0x117D28000 x27   (0x1730C)
0x1150C4000 x14   (0x655CC)
0x11DB04000 x9
0x1EDA38000 x9
```

### 3.2 为什么没有静态基址：NoC 运行期映射 ◆（强线索）

RTOS 内存在完整的 NoC 地址窗口配置 API 字符串：

| 字符串 | file |
|---|---|
| `IM_NoC_Open` | 0xAE650 |
| `IM_NoC_Set_Addr_Range` | 0xAE870 |
| `IM_NoC_Set_Bank` | 0xAE860 |
| `IM_NoC_Set_Rate_Limiting` | 0xAE78E |
| `get_noc_bank_reg` | 0xAE818 |

`IPCU` 子串命中 148 次。README（报告 425）也明确：**RTOS 外设访问通过 IPCU / NoC**，Linux 侧对应 `milbeaut_noc_*` / `sni_ipcu_*`，DTB 有 `snrtos0@0`、`snipcufs_rtos@0`。

⇒ RCM/MCE 的寄存器窗口是**运行期用 `IM_NoC_Set_Addr_Range`/`Set_Bank` 建立**的，因此镜像里不存在 `0x16xxxxxx` 这样的编译期常量。要拿到 base，必须：
1. 反编译 `IM_NoC_Set_Addr_Range` 的调用者，取它传入的 (bank, addr, range) 实参；或
2. 真机/模拟器读 NoC bank 寄存器（本任务禁做）。

---

## 4. MCEIS0..23 中断对象

### 4.1 记录布局 ◆

表：file **0xA58B0–0xA5C48**，24 条 × **0x28** 字节。逐字段：

| 偏移 | 值（MCEIS0） | 含义 |
|---|---|---|
| +0x00 | 0x41 | class（中断类对象） |
| +0x04 | 0x1000 | 常量（4096） |
| +0x08 | 0x80 | 常量（128） |
| +0x0C | 0 | — |
| +0x10 | `"MCEIS0\0\0"` | 名称[8] |
| +0x18 | **0x1E (30)** | **ID/中断号** |
| +0x1C | 0 | — |
| +0x20 | 0 | — |

- ID 递增：MCEIS0=30, MCEIS1=31, … MCEIS23=53（0x1E–0x35）。
- **记录内无处理函数指针**（0x28 字节全部有解释）。
- 表基址 VA `0x10F9CB8B0`，ADRP+ADD xref = 0；无 ADRP 指向页 0x10F9CB000。
  ⇒ 处理函数按 **ID** 在别处注册（`tk_def_int` 一类），记录只是内核对象描述符。

### 4.2 中断处理函数 ○

未能静态定位。需要按“ID 30–53 的立即数 → 注册调用”追；本阶段时间盒内未完成，不编造地址。

---

## 5. 编码器由谁配置

**结论：RTOS 是寄存器写入侧；但 MMIO 窗口是运行期 NoC 映射，不是编译期常量。◇**

证据链：

1. `R_RCM_*` 67 个寄存器名 + `MCEIS0..23` 24 个中断对象**只在 rtos.bin**；postboot3 与 app 内 MCE/RCM 名称均为 0。
2. postboot3 与 rtos.bin **都没有** 0x16/0x1F 编码器 MMIO 常量（两阶段一致）。
3. RTOS 带完整 `IM_NoC_Set_Addr_Range`/`Set_Bank`/`get_noc_bank_reg` API ⇒ 外设窗口运行期建立。
4. postboot3 的 VCL 只做帧/参数/码流环（`VclRingBuffer`、`StcRingbuffer`、`NwbUstream`），不做寄存器写。

⇒ 最可能：**VCL(app 核) → RTOS 服务(R_RCM_*) → NoC 窗口 → RCM/MCE 硬件**；MCE 完成/错误经 MCEIS0..23（ID 30–53）中断回 RTOS。是否存在“RTOS 再 IPC 给 DSP”这一层，静态未见 DSP 侧 RCM 代码，暂标未定 ○。

---

## 6. 能确认 / 不能确认

### 能确认 ◆
- `rtos.bin` = `05_program.bin[0x200:0x1A5A00+0x200]`，逐字节全等；VA 0x10F926000 / PA 0x40F926000。
- R_RCM 名称表 67 条 × 0x32，纯名称、无指针、无 xref。
- RCM 寄存器模型（地址 L/H、LINE_OFFSET、窗口、HUFF、GM、TOTAL_SIZE 等 8 组）。
- MCEIS0..23 = 24 × 0x28 描述符，ID 30–53，无处理函数指针、无 xref。
- rtos.bin 内 0x16/0x1F MMIO 常量 = 0；0x16640000 命中是 BL 编码假阳性。
- NoC 运行期地址窗口 API 存在（5 个字符串 + IPCU 148 次）。

### 不能确认 ○/◇
- RCM 驱动入口函数地址（名称表无指针，未做 ID 分派还原）。
- MCEIS ID 30–53 的实际中断处理函数。
- RCM/MCE MMIO base 的具体数值（需 NoC 调用实参或运行期读，本任务禁做）。
- `rtos_descriptor_tables.csv` 中 `JPEGC offset=0x674740` 超出 rtos.bin 大小（0x1A5A00），其容器基准未明，未采用。
- RTOS 之后是否还有一级到 DSP 的 IPC。

---

## 7. 复现

```powershell
cd <workdir>
python work/encoder/rtos_scan.py     # 基址/xref/记录 dump
python work/encoder/rtos_mmio.py     # ADRP/MOVZ/字面量 MMIO 扫描
python work/encoder/rtos_tables.py   # 表边界 + 平行指针数组搜索
# 切片全等验证
python -c "p=open(r'analysis/comps/05_program.bin','rb').read(); r=open(r'work/unpacked/rtos/rtos.bin','rb').read(); print(p.find(r[:64]), p[0x200:0x200+len(r)]==r)"
```
