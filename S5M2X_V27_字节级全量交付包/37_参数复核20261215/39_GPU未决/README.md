# GPUDE 12 条未决复核（39_GPU未决）

> 对象：LUMIX DC-S5M2X（MC8223X）V2.7，`work/compress_pr_app.bin`（36,160,000 B，`VA = 0x1_1CA36000 + file`）、`work/unpacked/rtos/rtos.bin`（1,726,976 B）、`work/emus5m2x/s5m2.c`、本地 GPL etnaviv。
> 范围：`analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv` 中 `前缀=GPUDE` 且 `总体结论=未决` 的 12 条：`GPUDE-0036..0046`、`GPUDE-0060`。
> 方法：仅离线只读静态分析（Python + Capstone 5.0.7 + 原文件字节/指令/字符串核对）。**未联网、未改原件、未启动或连接模拟器/QEMU、未碰相机或设备。**
> 结果：**限定 1 条（GPUDE-0060），未决 11 条（GPUDE-0036..0046）。** 所有未决项均已把缺口收敛到“真实 VG 命令流 / GC355-galcore VG 手册或源码”。

## 1. 结论摘要

| RID | 测试 | 结果 | 本轮新增证据 | 仍缺 |
|---|---|---|---|---|
| GPUDE-0036 | VG 4-bit opcode 来源 | 未决 | 固件 VG 提交函数 `0xB2D8B0` 直证 `0x500/0x504` 与 `0x654/0x658` 双路径；模拟器 GC355 身份/特性与 RTOS 能力表 `0x14C72C..` 一致 | 4-bit 头本身的固件样本/命令流；实际走哪条分支 |
| GPUDE-0037 | VG END=0x0/event id | 未决 | 固件 29 槽事件结构（`0xB21570`，循环 `0x1D`、stride `0x30`、callback `+0x10`）与 ISR 读 `+0x10`（idx 9） | END 头、event id↔槽位对照 |
| GPUDE-0038 | VG SEMAPHORE=0x1 | 未决 | VG 命令流提交路径存在且为固件直证 | 流内 opcode 样本/文档 |
| GPUDE-0039 | VG STALL=0x2 | 未决 | `PAR_STALL_ST` 仅状态名表项，不证 opcode | 流内 opcode 样本/文档 |
| GPUDE-0040 | VG LOAD_STATE=0x3 | 未决 | 0xB23D30 直证 FE 计数 `(size+7)>>3`；0xB2D8B0 的 0x500/0x504 分支写原始 count | 0x3、bits27:16 count、bits11:0 reg 的命令头样本 |
| GPUDE-0041 | VG DATA=0x4 | 未决 | VG 提交路径直证；状态名表无 `PAR_DATA*` | 命令流/手册 |
| GPUDE-0042 | VG LINK=0x5 | 未决 | `PAR_LINK_ST` 仅状态名表项 | 命令流/手册 |
| GPUDE-0043 | VG CALL=0x6 | 未决 | VG 提交路径直证；状态名表无 `PAR_CALL*` | 命令流/手册 |
| GPUDE-0044 | VG RETURN=0x7 | 未决 | VG 提交路径直证；状态名表无 `PAR_RETURN*` | 命令流/手册 |
| GPUDE-0045 | VG NOP=0x8 | 未决 | VG 提交路径直证；状态名表无 `PAR_NOP*` | 命令流/手册 |
| GPUDE-0046 | VG RESTART=0x9 | 未决 | VG 提交路径直证；状态名表无 `PAR_RESTART*` | 命令流/手册 |
| GPUDE-0060 | VG 状态寄存器映射 | 限定 | 提交机制直证（0x500/0x504 或 0x654/0x658）；524 处 GPU MMIO helper BL 的 `w2` 直接立即数无 `0x2800-0x3804` | 16 个偏移/名称本身（仅模拟器/公开命名）；真实 LOAD_STATE 写序列或手册 |

## 2. 关键新增证据

### 2.1 固件确实存在两套提交寄存器，且 VG 路径可选 0x500/0x504（重要更正）

此前 96-gpu-de、24-GPU2D、32_未决WF06 均记录“固件提交路径明确用 `0x654/0x658`，模拟器 `0x500/0x504` 为模型自设、固件不用”。本轮全 app 扫描 GPU MMIO helper 调用（`bl 0xB32540/0xB32600` 共 524 处，另 3 处尾跳转）后，在 **`0xB2D8B0`–`0xB2D944`** 找到 VG 提交函数，直接反驳上述“0x500/0x504 不用”的口径：

```
0xB2D8B0  stp x19,x20,[sp,#-0x20]!      ; x0=VG 对象, w1=addr, w2=size/count
0xB2D8C4  mov w2,#0x14 ; w1=9           ; INTR_ENBL，GPU idx=9
0xB2D8CC  ldr w3,[x0,#0x48] ; bl 0xB32600
0xB2D8E0  ldr w1,[x19,#0x38]
0xB2D8E8  cbz w1, 0xB2D924              ; [obj+0x38]==0 -> FE 路径
0xB2D8EC  mov w2,#0x500 ; 0xB2D8F4 bl 0xB32600   ; VG_FE_ADDR  <- addr
0xB2D8FC  mov w3,w20 ; w2=0x504 ; 0xB2D90C bl 0xB32600 ; VG_FE_COUNT <- raw count
0xB2D924  mov w2,#0x654 ; 0xB2D92C bl 0xB32600   ; 否则 FE_COMMAND_ADDRESS
0xB2D934  and w3,w20,#0xffff ; orr w3,w3,#0x10000
0xB2D93C  mov w2,#0x658 ; b 0xB2D904             ; FE_COMMAND_CONTROL
```

- 调用者：`0xB167C0`、`0xB16800`、`0xB16840`、`0xB16880`、`0xB169A4`、`0xB18640`、`0xB18C2C`。
- 该函数固定 `w1=9`；110-gpu-isr 已证 VG 的 ISR 读路径 `0xB2DF40` 同样用 `w1=9` 读 `+0x10`，且 `0xB2E820` 事件入队也在同一对象簇中。
- 模拟器 `s5m2.c:378-379` 将 `0x500/0x504` 命名为 `S5M2_GPU_VG_FE_ADDR/COUNT`，`0xB2D8F4/0xB2D90C` 与该命名一致；模拟器 `s5m2.c:3441` 只在写 `0x504` 时触发 VG 解析器，对应固件的 0x500/0x504 分支。
- **边界**：`[obj+0x38]` 的实际运行值未静态确定，本机运行时究竟走 `0x500/0x504` 还是 `0x654/0x658` 仍需动态证据；但两条分支都已由固件指令直证，不能再把 `0x500/0x504` 当成纯模拟器臆造。

### 2.2 通用 FE 提交函数 `0xB23D30` 复核

- `0xB23D30` 先写 `+0x14=0xFFFFFFFF`（INTR_ENBL），再写 `+0x654=param_2`（命令缓冲地址），随后 `+0x658` 或 `+0x3A4`：
  - `+0x98==0` → control=`((size+7)>>3 & 0xffff) | 0x10000`；否则 `| 0x210000`。
  - `+0x8c==0` → 写 `0x658`；`+0x8c==1` → 写 `0x3A4`（安全模式）；其它值不写控制寄存器。
  - 之后 `[obj+0x228] += 1`、`[obj+0x22C] = param_2`。
- 调用者：`0xB14944`、`0xB2A000`、`0xB2ABFC`。
- 同形写点：`0xB248F0/0xB24964`（bit29 恢复路径）、`0xB2B4F0/0xB2B608`、`0xB2D92C/0xB2D90C`（即 2.1 的 VG fallback）。
- 与 etnaviv `state.xml.h:116-122` 的 `VIVS_FE_COMMAND_ADDRESS=0x654`、`VIVS_FE_COMMAND_CONTROL=0x658`、`ENABLE=0x10000`、`PREFETCH` 低 16 位吻合。

### 2.3 模拟器 VG 模型的实据与边界

- `work/emus5m2x/s5m2.c:3300`：`opcode = header >> 28`；`switch` 分支覆盖 0–9；0x500/0x504 触发 `s5m2_gpu_vg_execute`；状态表 `s5m2.c:382-397`。
- 模拟器的 GC355 profile（`s5m2.c:3411-3420`、`5633-5652`，由 `S5M2_GPU_VG=gc355` 开启）中的身份/特性并非凭空：RTOS 能力表 `rtos.bin@0x14C72C` 起为 `{0x355, 0x1215, ...}`，`0x14C7E0..` 为 `{0x1e2c7cc8, 0x0024207f, 0x00010104}`；`0x157EA4..` 与 `0x16CF4C..` 还有同构副本。
- 但“4-bit opcode（bits31:28）”与“0–9 语义”本身仍只存在模拟器解析器；固件中没有找到构造/解析这些命令头的立即数或静态命令数组。模拟器 GC355 profile 是实验开关（`S5M2_GPU_VG=gc355`），不能当作硬件直证。

### 2.4 VG 状态寄存器与 `PAR_*` 字符串

- 524 处 GPU MMIO helper BL 调用的 `w2` 直接立即数覆盖了 0x00–0x7EC 等大量偏移，**没有 0x2800–0x3804**；这与“这些 VG 状态偏移不经直接 MMIO helper，而由命令流写入”一致，也支持 `0xB2D8B0` 的 VG 命令提交机制。
- 但 `0x2800..0x3804` 的 16 个偏移/名称仍仅来自模拟器 `s5m2.c:382-397` 与“公开 GC355 命名”；本地 GPL etnaviv 无 VG 寄存器头文件；固件内未找到 `VG_CONTROL`/`VG_EVENT` 等名称或逐条偏移表。
- `0x2181600–0x21818E0` 的 `PRE_STACK/CMD_STACK/PAR_*` 字符串来自 galcore 状态名表：有 `PAR_END_ST`、`PAR_LINK_ST`、`PAR_STALL_ST`，**没有** `PAR_LOAD_STATE`/`PAR_DATA`/`PAR_CALL`/`PAR_RETURN`/`PAR_NOP`/`PAR_RESTART` 对应名。它们不能证明 0–9 的 opcode 表，更不能证明 4-bit 编码。
- 固件 `0xB21570` 的 29 槽事件结构已复核：循环上界 `cmp w2,#0x1d`、stride `0x30`、槽 callback 在 `+0x10`；`0xB2DF40` 用 `w1=9` 读 `+0x10`，`0xB2E820` 清 bit0 后入队。该结构只证明事件分派与状态读取，不证明 `END` 的 opcode 或 event id 位段。

### 2.5 0x654/0x658 的生产者与消费者

- **生产者（固件写侧，直证）**：
  - 通用 FE：`0xB23D30`（调用者 `0xB14944`、`0xB2A000`、`0xB2ABFC`）写 `0x14`、`0x654`、`0x658`/`0x3A4`，并登记事件（`0xB32D00`）。
  - VG 路径：`0xB2D8B0`（调用者 `0xB167C0/0xB16800/0xB16840/0xB16880/0xB169A4/0xB18640/0xB18C2C`）在 `[obj+0x38]==0` 时写 `0x654/0x658`，否则写 `0x500/0x504`。
  - 其它写点：`0xB2B4F0/0xB2B608`；bit29 恢复路径 `0xB248F0/0xB24964`（该路径同时从 `+0x664` 读回命令地址再重投，见 110-gpu-isr §3.2；`0xB246F0` 本身静态无引用）。
- **消费者**：
  - 硬件侧：GPU FE 从 `0x654`/`0x500` 取命令缓冲地址、按 `0x658`/`0x504` 启动并消费命令单元；固件不解析命令缓冲字节，因此静态无法从软件侧验证 opcode/状态映射。
  - 固件侧可观测消费者：事件/中断路径——INTID 151 → `0xBBED40` → `0x10CCE90` → `0xB1BAB0` → `0xB2E820` 读 `+0x10`（INTR_ACKNOWLEDGE，idx 9），清 bit0 后入队；`0xB21570` 按 29 槽分派事件。该路径证明事件位由 29 槽消费，但不证明命令头低 5 位与槽号一一对应。

## 3. 为什么 11 条 opcode 项仍是未决

- 4-bit VG 命令格式、0–9 的语义、LOAD_STATE 的 count/reg 位段：**无固件命令流样本**。
- 本地唯一可用的公共规范是 GPL etnaviv，它定义的是 5-bit FE 格式（bits31:27；`LOAD_STATE=0x01`、`END=0x02`、`DRAW_2D=0x04` 等），**不能直接外推到 VG 4-bit**。
- 模拟器模型自洽且提交路径有固件依据，但模型本身是实验性 GC355 profile，不能作为硬件规格。
- 因此除 `GPUDE-0060` 的提交机制与“不在 MMIO helper 偏移表”可标为限定外，opcode/映射本体保留未决。解锁条件：①抓到提交到 `0x500/0x504` 或 `0x654/0x658` 的真实 VG 命令缓冲并逐 8 B 解码；②取得 GC355/galcore VG 命令流与寄存器手册/源码。

## 4. 产物与复现

- [rid.csv](rid.csv)：12 条 RID 的复核结论（五列：`rid,test,result,detail,source`）。
- [targets.csv](targets.csv)：本轮使用的固件/RTOS/模拟器锚点。
- [review.py](review.py)：离线只读复算与自检脚本。

运行：

```sh
.venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/39_GPU未决/review.py
```

脚本检查：主表 12 条未决集合一致、CSV 五列与结果枚举、`0xB2D8B0`/`0xB23D30` 关键指令、524 处 helper 偏移中无 0x2800-0x3804、RTOS GC355 能力表、模拟器 opcode/状态表/0x500-0x504 路径、etnaviv 5-bit 定义、`PAR_*` 字符串及 29 槽事件循环。

## 5. 边界与合规

- 仅静态只读：未运行模拟器/QEMU、未连接相机、未修改任何原件、未联网、未上传。
- 本目录是本任务唯一写入范围（`rid.csv`、`targets.csv`、`README.md`、`review.py`）。
- 未写入密钥、序列号、公网 IP 或凭据。
