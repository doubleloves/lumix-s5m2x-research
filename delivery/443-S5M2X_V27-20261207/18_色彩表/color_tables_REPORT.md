# color_tables · 过程报告（S5M2X V2.7 静态色彩表盘点）

> 日期：2026-12-07
> 任务：静态盘点 LUMIX DC-S5M2X V2.7 固件中的 CCM/颜色矩阵、gamma/LUT、RCG/knee、
> V-Log 曲线、AWB/WB 表。
> 性质：**只读静态分析**。未启动/连接 QEMU/模拟器，未接触相机，未上传，未写相机。
> 输出：
> - `analysis/443-data/21-color-tables/tables.csv`（26 行）
> - `analysis/443-data/21-color-tables/section.md`
> - 本文件（过程、反汇编点、复现方法）

---

## 0. 输入与工具

| 输入 | 大小 | 说明 |
|---|---:|---|
| `work/compress_pr_app.bin` | 36,160,000 B | V2.7 `compress_pr` LZ4 解压后的 app（VA 基址 `0x1_1CA36000`） |
| `work/unpacked/rtos/rtos.bin` | 1,726,976 B | program #0 的 RTOS（VA 基址 `0x1_0F926000`） |
| `analysis/comps/18_eep_fix.bin` | 131,072 B | eep_fix 组件（运行期基址 `0x1_0F870000`） |
| `.venv` Python | 3.12.10 | capstone 5.0.7、numpy 2.5.5 |

地址口径（CANON.md §3）：
- app：`VA = file + 0x1_1CA36000`，`PA = VA + 0x3_00000000`；
- RTOS：`VA = file + 0x1_0F926000`，`PA = VA + 0x3_00000000`；
- eep_fix：运行期 `VA = 0x1_0F870000 + off`。

---

## 1. 先划代码区，避免“数据当代码”

第一版扫描直接对整个 app 做 `ADR/ADRP` 解码，得到 306 条指向
`0x1_1E7410xx..0x1E7418xx` 的 `ADR`，看起来像“大表引用”。实际 dump 这些“代码”地址：

```
file 0x1CEAE80: 06 06 06 06 06 10 10 10 10 ...
```

这是数据/字节表，`adr` 是字节碰巧命中编码。为此先做代码区画像：

- 以 256 KB 为块，统计 `stp x29/x30,[sp,#-…]!` 与 `bl` 密度；
- app 的代码区约 `file 0x0–0x117FFFF`；`0x1C00000` 之后是字符串/数据；
- 只接受代码区内的 `ADR/ADRP` 命中；
- 对关键命中再用 capstone 在 ±0x30 反汇编确认（要求连续有效指令）。

这样排除了 `0x1CEAE84`、`0x1C12484`、`0x1C5DB14` 等数据区假命中。

---

## 2. 四类扫描

### 2.1 raw 指令解码（不依赖反汇编器）

在代码区按 ARM64 编码直接识别：

- `ADRP`：`(w & 0x9F000000) == 0x90000000`，`page = (PC & ~0xFFF) + (imm<<12)`；
- `ADR`：`(w & 0x9F000000) == 0x10000000`；
- 后续 8 条内同 base 寄存器的 `ADD/LDR/LDRH/LDRB/LDRSW`，计算绝对目标；
- 只保留目标落在候选表的区间内的命中。

### 2.2 指针常量搜索

对每个候选表地址搜索 8 B / 4 B 小端值：

- 命中位置就是 literal pool 或全局指针槽；
- 再反查“谁 `adrp+ldr` 装载这个槽”，得到消费者函数；
- 这一步找到了 app 代码对 RTOS 表的引用（RTOS 表地址以 `0x1_0FA5xxxx` 的 u64 常量出现）。

### 2.3 结构解析

- gamma 记录按 `0xD0` stride 解析 X[49]@+0x0C、Y[49]@+0x6E；
- 描述符表按 `0x48` stride 解析 `{u32 id; u32 pad; u64 rec[8]}`；
- 检查单调性、值域、行和、对齐、跨版本哈希；
- 所有“长度/项数”都是先有引用点或结构证据，再写进 CSV。

### 2.4 矩阵搜索（找 CCM）

全 app 扫 9×s16 窗口，条件：三行和 ∈ [500,524]、`|coeff| ≤ 1300`。
结果分两类：

- 真命中全部落在 `0x1D13800 + id*0x424 + 0x400/+0x412`（Photo Style CC2）；
- 其余是 ASCII/字符串或 LUT 数据造成的假命中（例如 `0x116A6xx` 的字符 `150,126,...`、
  `0x1CADC82` 的中文/UTF-8 字节）。

---

## 3. 关键发现与反汇编证据

### 3.1 Photo Style → CC0/CC2（CCM）

**数据**：`0x1D13800`，20×`0x424`。CC2 A/B 各 9×s16 位于 `+0x400/+0x412`。
9 种不同矩阵（20 条风格复用）；V-Log ids 7/15 = `540,-39,11 / -20,591,-59 / 32,-306,786`。
行和均为 512（Q9，1.0=512）。

**消费者直证**：R2Y selector `0x1D259DF0`（file `0x823DF0`）：

```
0x1D259F6C  ldrb  w11,[x19,#0x1ce]   ; style id
0x1D259F8C  mov   x2,#0x424
0x1D259F90  mul   x0,x0,x2
0x1D259F98  adrp  x1,0x1d25d000
0x1D259F9C  ldr   x1,[x1,#0xaf8]     ; global slot = 0x1_1E749800
0x1D259FA0  add   x9,x9,x1
0x1D259FD8  ldrsh x0,[x9,x1]         ; +0x02..+0x07 (CC0)
```

全局指针槽 `file 0x827AF8`（VA `0x1_1D25DAF8`）值 = `0x1_1E749800`，与 style base 一致。
CC2 writer `0x1DADE440`（file `0x10A8440`）读 `params[0]=DP`、`9×u16`、`6×u16`，
写 `CC2CTL`/`CC2K`（`+0x2E00..0x2E48`）；调用点 `0x1D25E140`、`0x1D25E308`。

> 说明：CC2 writer 的输入是 `ctx+0x1670` 运行时参数块；静态源是 style 记录 `+0x400/+0x412`
> （由 selector 按 `id*0x424` 取用，见上），CC0 的 12 个 s16 也被 selector 直接读取。

### 3.2 gamma：126 条记录 + 95 条描述符

**记录块**：`0x1D0D1A0..0x1D13800`，正好 126×`0xD0`。
每条：12 B 头 + X[49]u16@+0x0C + Y[49]u16@+0x6E。
实测 16 种头、57 种不同 Y：
- 114 条 X 0..16383 / Y 0..1023；
- 9 条 Y 0..771（V-Log 家族）；
- 2 条 Y 0..1302（HLG）；
- 1 条 X 0..65535 / Y 0..57787（16-bit，头 `31101000`，record idx 26，file `0x1D0E6C0`）。

旧报告写 125 条/56 种，是因为 regex 只认头 `310e0a00`，漏掉了 `31101000` 那条；
按块长 `0x6660/0xD0` 得到 126。

**描述符表**：`0x1D0B618`，95×`0x48`：
`{u32 id; u32 pad; u64 rec[8]}`，id 0..94。
237 个记录指针全部满足 `(ptr-base)%0xD0 == 0`；指针数量分布 1/2/3/4 = 28/28/3/36。
- id26.p0 = `0x1_1E748A30`（V-Log 记录）；
- id45.p0/p1 = `0x1_1E743270` / `0x1_1E7431A0`；
- id90.p4 = `0x1_1E7446C0`（16-bit 记录）。

**代码引用**：
1. `0x4B6B54`：`ldr x0,[0x1CEECC20]`（literal = `0x1_1E741618`），
   然后 `ldr x0,[x0,#0xcb0]`（= id45.p0 = `0x1_1E743270`），
   `ldrh w0,[x0,#0xce]` 读 Y 段；
2. `0x1D247D2C`（file `0x811D2C`）：`ldr x0,[0x1D24A6B8]`（= `0x1_1E741618`），
   `ldr x1,[x0,#0x1978]`（= id90.p4 = `0x1_1E7446C0`），`add x1,x1,#0xC`，
   逐点拷贝 X[0..48]（+0x0C）与 Y[0..48]（+0x6E）；
3. `0x1D2536F0`（gamma setter，file `0x81D6F0`）：
   `add x22,x0,#0x10a` / `add x23,x0,#0x16c`，`mov x2,#0x62; bl memcpy` ×2，
   Y 钳到 `0x3FF`，写 `GMAL/GMYB`；
4. TC builder `0x1D3C71D0`（file `0x9911D0`）消费 49 节点记录，生成 1024 项 TC 表（运行时）。

### 3.3 3D LUT：12 组 × 3 平面 = 36 个指针

**指针表**：`file 0x827BD0`（VA `0x1_1D25DBD0`），36×u64。
指向 36 个平面（每组 3 个），每组平面 stride `0x4CC4`（4913×u32）；
V-Log = id7 = 槽 21/22/23 = `0x1_1E966520/0x1E96B1E4/0x1E96FEA8`
（file `0x1F30520/0x1F351E4/0x1F39EA8`）。
值域实测 max = 2097151 = 2²¹−1。

**代码直证**：`0x1D25C81C..0x1D25D9CC` 共 36 条 `adrp+ldr`，每条恰好装载
`0x1D25DBD0..0x1D25DCE8` 的一个槽。这个“36 条指令对 36 个槽”的对应关系，
比“按长度猜 18 组/12 组”更强。

旧 152 的 `0x827C40` 是错的（156 已勘误为 `0x827BD0`）；本次 36 槽逐个复核。

### 3.4 RCG：真表在 `0x1E8F8A0`，不是 `0x1E2F8A0`（关键更正）

**真表**：file `0x1E8F8A0`（VA `0x1_1E8C58A0`），64 B / 32×u16：

```
0, 966, 1828, 2600, 3298, 3935, 4525, 5086, 5632, 6179, 6746, 7350, 8010,
8743, 9570, 10510, 11585, 12814, 14220, 15823, 17648, 19716, 22051, 24677,
27618, 30899, 34544, 38580, 43032, 47926, 53290, 59151
```

严格单调，末值 59151 —— **与旧报告“32×u16 0..59151”的描述完全吻合**。

**代码直证**：LTM calc `0x1D23B650` 区域：

```
0x1D23BB3C  mov  x2,#0x40
0x1D23BB40  adrp x0,0x1d23c000
0x1D23BB44  ldr  x1,[x0,#0x88]    ; literal file 0x806088 = 0x1_1E8C58A0
0x1D23BB48  add  x0,x19,#0x17e
0x1D23BB4C  bl   memcpy           ; 32×u16 → LTM 参数块 +0x17E
```

**旧地址 `0x1E2F8A0`**：64 B = 16×u32（`1310,1328,1335,1413,...,928`，738..1413），
哈希 `08b9b2114be8c43b`。这个哈希确实来自旧报告，但：
- app 内无任何 u64/u32 指针指向它；
- 没有代码窗口访问它；
- 把它当 32×u16 会得到 `值,0,值,0,...`（高半字全 0），不可能是 0..59151 的单调曲线。

结论：旧报告把 **地址（0x1E2F8A0）** 和 **描述（32×u16 0..59151）** 拼错了；
真表是 `0x1E8F8A0`。`0x1E2F8A0` 更可能是 `0x1E2F800` 处 128×s32
local-contrast 结构的一部分（范围 -3035..2462，无 xref，暂标 ○）。

### 3.5 RTOS knee / ramp / YLOG / MAP

| 表 | file | 大小 | 值域 | app literal / 装载点 |
|---|---|---:|---|---|
| R2Y deknee | `0x135230` | 257 u16 | 0..16383 | `0x1D25E6B8` → `0x1D25DF30` |
| LTM knee | `0x135860` | 257 u16 | 0..3996 | `0x1D23B630` → `0x1D23B4B0/4D4/4F4` |
| 12-bit ramp | `0x135440` | 257 u16 | 0..4095 step16 | `0x1D23B640` → `0x1D23B1B8` |
| 14-bit ramp | `0x135650` | 257 u16 | 0..16383 step64 | `0x1D23B638` → `0x1D23B2D0` |
| YLOG | `0x1362A0` | 512 u32 + 端点（0x804） | 0..68112，端点 68160 | `0x1D23C048` → `0x1D23B8D8` |
| MAP A | `0x136AB0` | 512 u16 | 200..1064 | `0x1D23C040` → `0x1D23B894` |
| MAP B | `0x136EC0` | 512 u16 | 0..1064 | `0x1D23C038` → `0x1D23B888` |

YLOG 有两个副本：`0x135A90` 与 `0x1362A0`，相距 `0x810`，前 `0x810` B 逐字节相同；
两处都被 LTM 代码池引用（`0x1D23C050` 指向副本 B）。
注意：R152 的 `94b05962…` 是对 `0x135A90` 取 **0x840 B** 得到的，长度跨进了副本 A，
不能当单表哈希复用；按 `0x804 B` 的哈希是 `52d542935d2c6e31`。

### 3.6 AWB：27 点曲线 + 27 条描述符（eep）

**描述符表**：file `0x1CB8398`（VA `0x1_1E6EE398`），27×`0x18`：
`{u32 K; u32 mired; u64 ptrA; u64 ptrB}`；K = 1800,2000,...,11500，mired 满足 `1e6/K`。
`ptrA/ptrB` 指向 eep+0x300+4n / +0x302+4n。

**eep 曲线**：`analysis/comps/18_eep_fix.bin +0x300`，27×`{u16 A; u16 B}`，0x6C B；
A 1158..2602，B 799..2294，均单调；运行期 `VA 0x1_0F870300 / PA 0x4_0F870300`
（与任务给 live 地址一致）。

**消费者**：
```
0x1CE6AF20  ...
0x1CE6AF3C  mov  x5,#0x18
0x1CE6AF4C  ldr  x7,[x6,#0xfd0]   ; global 0x1CE6AFD0 = 0x1_1E6EE398
0x1CE6AF50  madd x2,x2,x5,x7      ; entry = idx*0x18 + table
0x1CE6AF54  ldr  x2,[x2,#0x10]    ; ptrB
0x1CE6AF58  ldrh w2,[x2]          ; binary-search key
```
`0x1CE6AFE0` 直接读 `eep+0x302`（首 B 键）和 `eep+0x36A`（末 B 键），
eep 基址 global `0x1CE6B0A8 = 0x1_0F870000`。

**WB 增益**：没有第三张静态 R/B 增益表；`AWB_Gain_GetWbGain`（`0x4406A0`）
由 temp 对做插值/钳位产生 3 个 u16 增益。eep+0x3C0 / +0xC00 的 16×u16 是候选权重/限幅
（R08e §7 有消费者），语义未定（◇/○）。

---

## 4. 负结果（再次列明）

- 独立 s32 CCM：**未找到**；3×3 矩阵只有 Photo Style 的 s16 CC2（和 CC0 的 12×s16 块）。
- 静态 1024/4096 项 u16 gamma LUT：**未找到**；严格扫描 0 命中。1024 项 TC 表是
  TC builder 运行时生成；静态 gamma 是 49 节点记录。
- R2Y YC→RGB 矩阵 `{4096,-4,5743,...}`：**未找到**静态 s16/s32 打包；
  可能是代码立即数/运行期参数块（R152 的值来自外部 live 读）。
- 独立 WB 增益表：**未找到**；只有 eep 27 点 locus + 描述符。
- `0x1E2F8A0`：无代码引用；旧报告的描述属于 `0x1E8F8A0`。
- RTOS 内 AWB 曲线副本：0 命中（符合 eep 运行期副本机制）。

---

## 5. 更正汇总

| 项 | 旧 | 新 |
|---|---|---|
| RCG 地址 | `0x1E2F8A0` | **`0x1E8F8A0`**（32×u16 0..59151，代码 memcpy 0x40 B） |
| 旧 RCG 哈希 | `08b9b211…`（被当成 0..59151 表） | 该哈希只对应 `0x1E2F8A0` 的 16×u32 块；`0x1E8F8A0` = `e7b658fb6f2e88c4` |
| gamma 记录数 | 125 / 56 种 Y | **126 / 57 种 Y** |
| YLOG 哈希 | `94b05962…` | 那是 `0x135A90` 取 0x840 B（跨副本）的哈希；正确 0x804 B = `52d542935d2c6e31` |
| 3D LUT 组数 | 152 写 18 组 | 156 已更正 12 组；本次 36 个指针/36 条装载指令直证 |

---

## 6. 复现方法

所有扫描均用 inline Python（未把脚本落盘到 `work/` 原件）。关键步骤：

### 6.1 raw ADRP/ADD/LDR 扫描（示意）

```python
import numpy as np
b=open(r'work\compress_pr_app.bin','rb').read()
BASE=0x11CA36000; n=0x1180000//4
W=np.frombuffer(b[:n*4],dtype='<u4')
# ADRP: (w&0x9F000000)==0x90000000
# imm = ((w>>5)&0x7FFFF)<<2 | ((w>>29)&3)，再符号扩展到 21 位
# page = (PC & ~0xFFF) + (imm<<12)
# 后续 8 条内同 base 的 ADD/LDR/LDRH 计算绝对目标
```

### 6.2 关键表 dump

```powershell
$py = ".venv\Scripts\python.exe"
& $py -c "import struct;b=open(r'work\compress_pr_app.bin','rb').read();print(struct.unpack_from('<32H',b,0x1E8F8A0))"
& $py -c "import struct;r=open(r'work\unpacked\rtos\rtos.bin','rb').read();print(struct.unpack_from('<8H',r,0x135230))"
```

### 6.3 复算哈希

```powershell
& $py -c "import hashlib;b=open(r'work\compress_pr_app.bin','rb').read();print(hashlib.sha256(b[0x1D12A30:0x1D12B00]).hexdigest()[:16])"
& $py -c "import hashlib;b=open(r'work\compress_pr_app.bin','rb').read();print(hashlib.sha256(b[0x1E8F8A0:0x1E8F8E0]).hexdigest()[:16])"
```

### 6.4 反汇编

```powershell
& $py -c "from capstone import *;b=open(r'work\compress_pr_app.bin','rb').read();md=Cs(CS_ARCH_ARM64,CS_MODE_ARM);[print('0x%X %s %s'%(i.address,i.mnemonic,i.op_str)) for i in md.disasm(b[0x823DF0:0x823DF0+0x120],0x11D259DF0)]"
```

---

## 7. 未决 / 下一步

1. **R2Y YC→RGB 矩阵的静态来源**：继续在 R2Y apply / 寄存器镜像写路径里找立即数或
   eep 参数块；`0x1D25DD60`（R2Y apply）与 `0xE892D0`（寄存器镜像冲刷）是下一站。
2. **CC2 writer 输入块 `ctx+0x1670` 的填充函数**：确认是否是从 style 记录 `+0x400`
   直接 `memcpy`（seelctor 取 style base 已证，差最后一跳）。
3. **RCG `0x1E2F8A0` 的归属**：`0x1E2F800` 的 128×s32 是否是 LTM/local-contrast 参数；
   需要从 `0x16240000` LTM 寄存器写路径反推。
4. **eep+0x3C0 / +0xC00 的语义**：WB 权重/增益/限幅哪一类；需要结合 `0x43947C` /
   `0x4404B8` 的算术（乘/加/移位）判断量纲。
5. **live 只读复核**：按 section.md §8 的地址/长度/哈希取快照，确认静态表在运行期
   映射到同一 PA；只读，不写。

---

## 8. 合规

- 不含密钥本体、机身序列号、公网 IP、SSH 口令/账号。
- 不含 S9 展开内容（仅引用报告号）。
- 全部产物留在本地；未上传、未发布。
- 未修改 `master_rows.csv`、`work/unpacked/`、`analysis/comps/` 等既有文件。
- 未接触相机，未启动/连接模拟器。
