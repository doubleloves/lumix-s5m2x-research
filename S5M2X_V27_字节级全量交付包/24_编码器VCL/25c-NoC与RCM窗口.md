# C09 第三阶段：RCM 窗口的 NoC 实参

- 日期：2026-12-07
- 对象：`rtos.bin`（VA 0x10F926000）、`work/unpacked/dtb/devicetree.dts`
- 方法：纯静态。字符串交叉引用、u32 地址表解析、DTB 节点读取、capstone 抽样反汇编。未启动/连接 QEMU，未上机。
- 产物：`analysis/443-data/25-encoder/noc_rcm.csv`、本文件、`work/encoder/REPORT3.md`、脚本 `work/encoder/noc_scan{,2}.py`

---

## 1. NoC 的静态证据：DTB 节点 ◆

`devicetree.dts` 第 669–675 行：

```dts
noc@14c0a000 {
    compatible = "socionext,noc-m20v";
    reg = <0x0 0x14c0a000 0x0 0x80
           0x0 0x14c0d000 0x0 0x80
           0x0 0x14c0e000 0x0 0x80>;
    reg-names = "bar02", "bar11", "bar12";
    status = "disabled";
};
```

- 三个 bar：**0x14C0A000 / 0x14C0D000 / 0x14C0E000**，各 0x80 字节。
- `status = "disabled"` ⇒ Linux 不驱动；该 NoC 由 RTOS 独占。
- 另有 `snrtos0..2@0xC851000/0xC852000/0xC853000`（ipcu-device）与 `dsp_ipcu_0/1`、`xm6_ipcu_2/3` 子节点 ⇒ 核间邮箱。

## 2. RTOS 里的 NoC 寄存器地址表 ◆

file **0xAE918–0xAEA80** 是一张纯 u32 地址表（就在 `IM_NoC_*` 名称串之后），节选：

```text
0x14C0A000 0x14C0A004 0x14C0A014 0x14C0A018 0x14C0A01C 0x14C0A020 0x14C0A024
0x14C0C004 0x14C0C008 0x14C0C00C ... 0x14C0C03C      ; 16 个，4 字节步长
0x14C0D000 0x14C0D004 0x14C0D008 0x14C0D00C 0x14C0D010 0x14C0D014
0x14C0E000 0x14C0E004
0x14007080 0x1400F080 0x14013080
0x14023080 0x14027080 0x1402B080 0x1402F080
0x14033080 0x14037080 0x1403B080 0x14043080 ... 0x14073080
```

判定：

- `0x14C0C004..0x14C0C03C` = **16 个连续 bank 寄存器**（4 字节步长）⇒ `get_noc_bank_reg(bridge_id)` 的返回地址族。
- `0x1402x080 / 0x1403x080 / 0x1404x…` 每 **0x4000** 一个 ⇒ **per-bridge address-range 寄存器**。
- 三个 bar 与 DTB 的 `bar02/bar11/bar12` 一一对应。

## 3. IM_NoC_* 参数语义 ◇

名称串 file 0xAE818–0xAE8E8；错误串 0xAE5C0–0xAE7D8。综合命名、错误文本与寄存器表：

| API | 参数 | 语义 | 依据 |
|---|---|---|---|
| `IM_NoC_Open` | 无 | 初始化 NoC 驱动、取信号量 | 错误串 "IM_NoC_Open() Error : Semaphore Get Time Out / Get Error" |
| `IM_NoC_Set_Bank` | x0=`bridge_id`, x1=`bank` | 写该 bridge 的 BANK 寄存器 | 错误串 "bridge_id=%d, can not get BANK reg address"；bank 数组 0x14C0C004+ |
| `IM_NoC_Set_Addr_Range` | x0=`bridge_id`, x1=`addr/base`, x2=`size` | 写该 bridge 的地址范围 | 错误串 "not found address range register"；range 寄存器 0x1402x080 |
| `IM_NoC_Get_Addr_Range` | x0=`bridge_id`, x1/x2=out | 读回 addr/size | 名称对称 |
| `get_noc_bank_reg` | x0=`bridge_id` → 返回寄存器地址 | helper | bank 数组 |
| `IM_NoC_Set_Rate_Limiting` | x0=`bridge_id`, x1=`limit` | 写 BTRL（带宽限流） | 错误串 "can not get BTRL reg address" |
| `IM_NoC_Change_LUTR` | x0=`lutr*` | 改 LUT 重映射 | 错误串 "lutr is NULL" |
| `IM_NoC_Change_P` | x0=`ovrd*` | 改 override | 错误串 "ovrd is NULL" |

> `x1/x2` 的先后顺序是**推断**（Set_Addr_Range 命名 + 范围寄存器成对），未在函数体中逐条验证——因为函数体未定位（见下）。

### 3.1 函数入口：未定位 ○

- `IM_NoC_Open`、`get_noc_bank_reg`、`IM_NoC_Set_Bank`、`IM_NoC_Set_Addr_Range`、`IM_NoC_Set_Rate_Limiting` **名称串的 ADRP+ADD xref 全为 0**。
- 其错误/格式串（如 0xAE648 `%d:%s:I:IM_NoC_Open()...`）xref 也为 0。
- 结论：这些字符串属于**符号/消息目录**，代码按 ID 经日志函数引用，不能由字符串反查函数体。需要在允许动态分析时按服务 ID 断点。

## 4. RCM 窗口候选

### 4.1 直接候选：**无** ○

- postboot3 与 rtos.bin 均无 `0x16xxxxxx` / `0x1Fxxxxxx` 编译期常量（两阶段一致）。
- RCM 的 67 个寄存器名表无 xref。
- 因此 **RCM 基址不是静态常量**。

### 4.2 间接路径：NoC 运行期映射 ◇

RCM 作为 NoC 的一个 slave，其窗口由 `IM_NoC_Set_Addr_Range(bridge_id, addr, size)` 在运行期写入 `0x1402x080/0x1403x080/...` 范围寄存器；bank 由 `IM_NoC_Set_Bank` 写 `0x14C0C004+4*id`。

静态可给出的**寄存器地址**（不是 RCM 基址）：

| 项 | 地址 |
|---|---|
| NoC bar02 | 0x14C0A000（+0x00..0x7C） |
| bank 寄存器数组 | 0x14C0C004 + 4·n，n=0..15 |
| NoC bar11 | 0x14C0D000 |
| NoC bar12 | 0x14C0E000 |
| address-range 寄存器 | 0x1402x080 / 0x1403x080 / 0x1404x080 … 步长 0x4000 |

**要得到 RCM base，必须取 `IM_NoC_Set_Addr_Range` 调用点的 x1 实参**，或运行期读 bank/range 寄存器（本任务禁止）。

## 5. MCE ISR：未定位 ○

- MCEIS0..23 记录只含 **ID 30–53**（0x1E–0x35），无 handler 指针（第二阶段已确证）。
- 尝试：全镜像扫 `movz wN,#0x1E..#0x35` 且 10 条指令内出现 `svc` ⇒ **0 命中**。
- 原因：T-Kernel 用 `ldr x16,=service_code; svc #N` 的调用约定，ID 不在 SVC 邻近立即数里；需要解析系统调用表（file +0x33000 一带）与服务号映射后才能定位 `tk_def_int` 调用者。
- **ISR 入口与其中访问的地址常量：本阶段无 ○。**

## 6. 结论

1. **NoC 参数语义**：`Set_Bank(bridge_id, bank)`、`Set_Addr_Range(bridge_id, addr, size)`、`get_noc_bank_reg(bridge_id)`、`Open()`（无参）。◇
2. **RCM 窗口候选**：**无静态直接候选**；唯一路径是 NoC range 寄存器（0x1402x/3x/4x…080）在运行期被写入的值。◇
3. **MCE ISR**：**无**（ID 30–53 已知，handler 未定位）。○
4. **总体**：编码器寄存器由 **RTOS 经 NoC 运行期映射后写入**；Linux DTS 把 noc 标为 disabled，进一步证明 RTOS 独占。若要落地 base，下一步只能是：反编译 SVC 服务表 → 找 `IM_NoC_Set_Addr_Range` 的调用者 → 取 x1/x2 实参；或经批准后运行期读 NoC 寄存器。

## 7. 复现

```powershell
cd <workdir>
python work/encoder/noc_scan.py     # 名称串定位 + xref
python work/encoder/noc_scan2.py    # 错误串 xref（负结果）
python work/encoder/build_noc_csv.py
# DTB 节点
Select-String -Path work/unpacked/dtb/devicetree.dts -Pattern "noc@14c0a000" -Context 0,8
```
