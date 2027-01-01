# GPU VG 命令流静态生产者深挖（53_GPU命令流）

> 对象：LUMIX DC-S5M2X（MC8223X）V2.7，`work/compress_pr_app.bin`（36,160,000 B，VA = 0x1_1CA36000 + file，PA = VA + 0x3_00000000）、`work/unpacked/rtos/rtos.bin`、`work/unpacked/others/postboot1/5`、`work/unpacked/rootfs0/1`、本地模拟器模型 `work/emus5m2x/s5m2.c`。
> 范围：`analysis/443-S5M2X_V27_交付包/37_参数复核20261215/全量逐项复核.csv` 中 `前缀=GPUDE` 且 `总体结论=未决` 的 11 条：`GPUDE-0036..0046`（GPUDE-0060 已为限定，不属本任务）。
> 方法：仅离线只读静态分析（Python + Capstone 5.0.7；未联网、未改原件、未启动或连接模拟器/QEMU、未碰相机或设备）。
> 结果：**11 条全部保留未决（未决 11 / 限定 0）**。本轮把 `0xB2D8B0` 的 7 个调用点追到 VG 提交层、统一了命令描述符布局、定位并排除了两个“看似 opcode 表”的 VG 分派/初始化表，且完成全 app/OpenVG 库区/资产面的负向扫描；仍未取得真实 VG 命令流样本或 GC355/galcore VG 手册/源码，无法证明 4-bit opcode 与 0–9 语义。

## 1. 结论摘要

| RID | 测试 | 结果 | 本轮新增证据 | 仍缺 |
|---|---|---|---|---|
| GPUDE-0036 | VG 4-bit opcode 来源 | 未决 | `0xB2D8B0` 全部 7 个 BL 调用点追到提交层；命令描述符 `+0x10=地址`、`+0x20=计数`；`[obj+0x38]` 为配置位（源 MMIO 0x1C bit28）选 0x500/0x504 或 0x654/0x658；`0xB166A0` 的 10 项表 `0x217FB30` 是资源/队列表分派而非 VG opcode 表；`0x217FA60` 为 13 项 VG 初始化表；OpenVG 库区无 LOAD_STATE 式立即数/静态命令流 | 真实 VG 命令缓冲样本；GC355/galcore VG 手册/源码 |
| GPUDE-0037 | VG END=0x0/event id | 未决 | 命令描述符布局与提交链直证；29 槽事件结构、ISR 读 `+0x10`(idx9) 仍为既有证据 | END 头样本、event id↔槽位对照 |
| GPUDE-0038 | VG SEMAPHORE=0x1 | 未决 | `0x217FB30` 索引 1=`0xB166A0`（递归命令表分派），非 SEMAPHORE | 真实命令流/手册 |
| GPUDE-0039 | VG STALL=0x2 | 未决 | 索引 2=`0xB16D10`（对象+4 引用计数+1），非 STALL；`PAR_STALL_ST` 仅调试状态名 | 真实命令流/手册 |
| GPUDE-0040 | VG LOAD_STATE=0x3 | 未决 | 提交计数单位仍直证（`0xB23D30` `(size+7)>>3`；`0xB2D8B0` 两分支）；索引 3=`0xB16C90`（引用计数−1），非 LOAD_STATE；全 app 无 LOAD_STATE 式立即数/静态流 | 真实命令流样本；GC355/galcore VG 源码/手册 |
| GPUDE-0041 | VG DATA=0x4 | 未决 | 索引 4=`0xB16D90`（调 `0xB34160`），非 DATA | 真实命令流/手册 |
| GPUDE-0042 | VG LINK=0x5 | 未决 | 索引 5=`0xB16B50`（4 B 分配/映射相关），非 LINK；`PAR_LINK_ST` 仅状态名 | 真实命令流/手册 |
| GPUDE-0043 | VG CALL=0x6 | 未决 | 索引 6=`0xB16AC0`（调 `0xB383B0/0xB38B40`），非 CALL | 真实命令流/手册 |
| GPUDE-0044 | VG RETURN=0x7 | 未决 | 索引 7=`0xB16A70`（调 `0xB38B40`），非 RETURN | 真实命令流/手册 |
| GPUDE-0045 | VG NOP=0x8 | 未决 | 索引 8=`0xB16750`（调 `0xB33660` 队列提交辅助），非 NOP | 真实命令流/手册 |
| GPUDE-0046 | VG RESTART=0x9 | 未决 | 索引 9=`0xB16A00`（调 `0xB10450/0xB33800`），非 RESTART | 真实命令流/手册 |

## 2. 本轮新增证据

### 2.1 `0xB2D8B0` 的 7 个调用点与缓冲区/命令头来源（◆ 指令直证）

全 app 扫描直接 `BL 0xB2D8B0` 恰为 7 处，均为 BL（无 B 尾跳转）：`0xB167C0`、`0xB16800`、`0xB16840`、`0xB16880`、`0xB169A4`、`0xB18640`、`0xB18C2C`。按函数归并后形成三类生产者：

1. **四个小包装**：`0xB167A0`、`0xB167E0`、`0xB16820`、`0xB16860`：
   - 入参 `x0`=上下文（`[x0+0x10]` 为 VG 对象），`x1`=命令节点；
   - `x3=[x1]`（命令描述符）；`str 回调, [x1,#8]`，回调依次为 `0xB17630/0xB16EC0/0xB17700/0xB16720`（由字面量 `0xB167D8/0xB16818/0xB16858/0xB16898` 装入）；
   - 取 `w1=[x3+0x10]`（命令缓冲地址）、`w2=[x3+0x20]`（计数），`x0=[x0+0x10]`，调用 `0xB2D8B0`；
   - 返回 `w0<0 ? 0x12 : w0`（`cmp w0,#0; mov w1,#0x12; csel w0,w0,w1,lt`）；`0x12` 在 `0xB168A0` 中作为重试/挂起状态处理。
2. **队列分派循环** `0xB168A0`：遍历 `[ctx+0x6a0]` 起始、步长 0x10 的待处理节点，`blr` 调用 `[node+8]` 回调，返回 0x12 视为重试；到 `0xB169A4` 时取 `[node+8]→[desc]`，再取 `desc+0x10/+0x20` 直接调 `0xB2D8B0`。
3. **两个作业/提交函数** `0xB184A0`（`0xB18640`）与 `0xB18660`（`0xB18C2C`）：二者均在队首/批处理路径经节点取命令描述符：
   - `0xB18640` 前：`x4=[ctx+0x6a0]; x0=[x4+8]; x0=[x0]; w1=[x0+0x10]; w2=[x0+0x20]; x0=[ctx+0x18]; bl 0xB2D8B0`；
   - `0xB18C2C` 前：`x5` 为当前节点；`x0=[x5+8]; x0=[x0]; w1=[x0+0x10]; w2=[x0+0x20]; x0=[x19+0x18]; bl 0xB2D8B0`。

**统一布局**：提交层消费的“命令描述符”固定以 `+0x10` 存命令缓冲地址、`+0x20` 存计数；`0xB2D8B0` 不解析缓冲内容，只把 addr/count 写入 GPU 寄存器。命令缓冲本体由更上层在运行期构造并填入描述符——本轮未能在静态代码中定位其填充点（见 §2.4）。

### 2.2 `[obj+0x38]` 是配置能力位，不是随机运行态（◇/◆ 指令直证）

`0xB2D380–0xB2D620` 的 VG 对象初始化：先经 GPU idx=9 读 MMIO `0x18/0x1C/0x20/0x24/0x28/0x2C/0x30/0x34/0x74/0xA8/0xE8` 等寄存器，写对象字段；其中 `0xB2D560–0xB2D588`：
```
ldp  w2, w3, [x1, #0x2c]     ; w2=obj+0x2c(源 MMIO 0x1C), w3=obj+0x30(源 MMIO 0x20)
ubfx x0, x2, #0x1c, #1       ; bit28
ubfx x4, x3, #0xd, #1
dup  v0.2s, w0
mov  v0.s[1], w4
ubfx x3, x3, #0x12, #1
and  w2, w2, #1
str  d0, [x1, #0x38]         ; +0x38=bit28, +0x3c=(w3>>13)&1
stp  w3, w2, [x1, #0x40]
mov  w0, #-1
str  w0, [x1, #0x48]
```
`0xB2D5EC/0xB2D608` 另读 `0x20/0x24`（CHIP_MODEL/REV，idx9）。因此 `0xB2D8B0` 的 `[obj+0x38]` 选路（0x500/0x504 vs 0x654/0x658）由硬件配置位决定；两分支均指令直证，但本机运行取值仍需动态证据。

### 2.3 容易误判为“VG opcode 表”的两张表（本轮明确排除）

- **`0xB166A0` 分派器 + `0x217FB30`（10 项函数指针数组）**：`0xB166A0` 从条目首 u32 取值查表并 `blr`。10 个处理函数为 `0xB164C0, 0xB166A0, 0xB16D10, 0xB16C90, 0xB16D90, 0xB16B50, 0xB16AC0, 0xB16A70, 0xB16750, 0xB16A00`。逐个核对函数体：索引 0 为链表拼拆；1 为递归分派；2=`0xB16D10` 对对象 +4 引用计数 +1；3=`0xB16C90` 引用计数 −1；4 调 `0xB34160`；5 为 4 B 分配/映射流程；6/7 调 `0xB383B0/0xB38B40`；8 调 `0xB33660`；9 调 `0xB10450/0xB33800`。**这是资源/队列/内存管理命令表，不是 VG 4-bit 硬件 opcode 表**；其索引 0–9 与 VG opcode 0–9 的数值重合只是巧合，不能作为 opcode 证据。
- **`0x217FA60`（13 项 `key(u32)+fn`）**：由 `0xB17xxx` 初始化代码经字面量 `0xB18068` 引用，按键值（1、5、8×10、0）写入上下文槽位（步长 0xa8）；是 VG 上下文初始化/回调登记表，同样无 4-bit 头信息。

### 2.4 负向扫描：命令头构造与静态命令流（◆ 负结果）

- 全 app 与 **OpenVG 库区 `0xB50000–0xBA0000`**（含 46 个 `vg*` API 名称与实现）扫描：**无 LOAD_STATE 式立即数**（高 4 位=3、reg 字偏移 0xA00–0xE01 对应 MMIO 0x2800–0x3804、count 1–0x40），也无 `0x20000000/0x50000000/0x60000000/0x70000000/0x80000000/0x90000000` 立即数；只有 `0xB9AA10/0xB9AB24` 的 `mov w2,#0x10000000`（处于 VG 状态初始化/参数构建，不在命令写缓冲路径，且无 0x3/0x8/0x9 等配套）。
- 严格静态 VG 命令流扫描（8 B 对齐、至少 3 条命令、LOAD_STATE 的 reg 限定 VG 窗口、须以合法 END 结束）：**0 个候选**。唯一边界性巧合命中 `0x207b2b0` 位于高熵压缩/加密数据区（无 END、上下文为随机字节），不构成命令流。
- 固件字符串只有 galcore 调试状态名 `PAR_END_ST/PAR_LINK_ST/PAR_STALL_ST` 等，**无** `PAR_LOAD_STATE/PAR_SEMAPHORE/PAR_CALL/PAR_RETURN/PAR_NOP/PAR_RESTART`，也无 `GC355` 字样。

### 2.5 GPU 固件/微码/资产检查（◆ 负结果）

- `work/unpacked/rootfs0`、`rootfs1` 全量 strings：无 `galcore/Vivante/GC355/OpenVG`（rootfs 中 `iefw_cpu_gctestdrv.ko` 是 Global Critical Section Test Driver，与 GPU 无关）。
- `work/unpacked/others`、`image7`、`uboot`、`kernel`、`dtb`：未见 GPU 微码/固件文件；`rtos.bin` 仅有 GC355 能力记录（`0x14C72C=0x355/0x1215`、`0x14C7E0=0x1e2c7cc8/0x24207f/0x10104`，多处副本）。
- `postboot1` 含 `gmw_openvg_util.c`、`Photo %d - OpenVG error %d`；`postboot5` 含 `OpenVG GMW Debug`。它们是 OpenVG API 使用方（GMW 图层/照片），不是 VG 命令流生产者或 GPU 固件。
- 结论：本机 VG 命令流由压缩进 app 的 OpenVG 1.1/galcore 6.2.4 用户态运行期生成，未发现独立 GPU 固件镜像或微码资产。

## 3. 为什么 11 条仍保留未决

- 4-bit opcode（bits31:28）、0–9 语义、END event id、LOAD_STATE 的 count/reg 位段：**仍无真实 VG 命令缓冲样本**；唯一完整定义在实验模拟器 `work/emus5m2x/s5m2.c:3300`（`S5M2_GPU_VG=gc355` 开启）。
- 本轮虽把 `0xB2D8B0` 的调用者、命令描述符布局、回调与两张 VG 表查清，并排除 `0x217FB30`/`0x217FA60` 作为 opcode 表的可能，但命令缓冲本体构造点（谁写 `desc+0x10` 指向的字节）仍未静态定位；即使定位，若构造器采用运行期查表/状态增量，也仍需真实缓冲才能验证 4-bit 编码。
- 本地 GPL etnaviv 仅定义 5-bit FE 格式（`bits31:27`，`LOAD_STATE=0x01/END=0x02/DRAW_2D=0x04`），不能外推为 GC355 VG 的 4-bit 格式。
- 解锁条件不变：①抓到提交到 `0x500/0x504` 或 `0x654/0x658` 的真实 VG 命令缓冲并逐 8 B 解码；②取得 GC355/galcore VG 命令流与寄存器手册/源码。

## 4. 产物与复现

- [rid.csv](rid.csv)：11 条 GPUDE 未决的五列复核结论（`rid,test,result,detail,source`），全部 `未决`。
- [targets.csv](targets.csv)：本轮使用的 app/模拟器/RTOS/postboot 锚点。
- [review.py](review.py)：离线只读复算与自检脚本。

运行：

```sh
.venv-mac/bin/python -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/53_GPU命令流/review.py
```

脚本断言：主表 11 条未决集合；rid.csv 五列与全覆盖；`0xB2D8B0` 恰 7 个 BL 调用者与分支指令；4 个包装的回调字面量/描述符字段/返回 0x12；`0xB168A0/0xB184A0/0xB18660` 的 node→desc 取址链；`[obj+0x38]` 配置位初始化；`0x217FB30` 10 项表与引用计数语义；`0x217FA60` 13 项 key/fn 表；VG 库区 LOAD_STATE 式立即数为 0、严格静态命令流候选为 0；无 VG opcode 名称串/GC355 串；postboot OpenVG 使用方与 rootfs 无 GPU 固件；RTOS GC355 记录与模拟器模型。

## 5. 边界与合规

- 仅静态只读：未运行模拟器/QEMU、未连接相机、未修改任何原件、未联网、未上传；本目录为唯一写入范围（`rid.csv`、`targets.csv`、`README.md`、`review.py`）。
- 限制：`0xB184A0/0xB18660` 及 4 个包装未找到直接 BL/qword/ADRP+ADD 静态引用（应为运行期函数表/回调调度）；命令描述符的生产者与缓冲区写入点未定位；`[obj+0x38]` 的实际运行值未静态确定。
- 未写入密钥、序列号、公网 IP 或凭据。
