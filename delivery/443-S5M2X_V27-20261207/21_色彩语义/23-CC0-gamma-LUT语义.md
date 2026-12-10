# 23 · 色彩表语义静态解释（CC0 / gamma / 3D LUT id）

> 域：WF06（ISP 与色彩管线）
> 对象：`fw\S5m2XV27.bin` 解包后的
> `work/compress_pr_app.bin`（36,160,000 B）、`work/unpacked/rtos/rtos.bin`、
> `analysis/comps/18_eep_fix.bin`。
> 性质：**纯静态只读**。未启动/连接 QEMU/模拟器，未接触相机，未上传，未写相机。
> 日期：2026-12-07。
> 配套：`semantics.csv`（本目录）、`work/color_semantics/REPORT.md`。
> 前置结果：`analysis/443-data/21-color-tables/` 与 `work/color_tables/REPORT.md`（下称 R21）。

**地址口径**（R21 §1.1）：app `VA = file + 0x1_1CA36000`，`PA = VA + 0x3_00000000`；
36 位地址一律保留 `0x1_` / `0x4_` 前缀。

---

## 0. 一句话结论

1. **CC0 不是 12 个输入系数，而是「两套 3×3 矩阵 + 两套 3 元偏移」共 24 个 s16**，
   按一个 Q31 权重 `(wA,wB)` 插值后输出 **12 个 s16**（9 矩阵 + 3 偏移），
   再叠加 **eep 逐台校准增量** 写入 R2Y 参数块 `+0x18`（矩阵）与 `+0x10`（偏移）。
   旧 CT-006「+0x02/+0x14/+0x26/+0x2C 各 3 个系数」是**误读**：前两块各是 **9** 个 s16。
2. **77/150/29 是代码硬编码立即数**（`0x1D25A178` 起，写入参数块 `+0x24/+0x25/+0x26`），
   **不是**从 PhotoStyle 记录读取；记录 `+0x32` 另有一份**全 20 个 style 完全相同**的
   BT.601 YCbCr 9×s16 常量（77,150,29 / −43,−85,128 / 128,−107,−21），被整块拷到参数块 `+0x40`。
3. **V-Log 在 photo-style DB 索引里是 7 和 15**：直证 `(style_id & ~8) == 7`
   （`0x1D25A210..0x1D25A21C`），与 LUT 分发表（7/15 → LUT id 7）互相印证。
4. **126 条 gamma 记录分为 4 个值域家族**：Ymax=1023（114 条）、**771（9 条，V-Log 家族）**、
   **1302（2 条，HLG）**、**57787（1 条，16-bit X 0..65535）**。
   95 条描述符 id 0..94 中，**id9..id16 是 8 个「4 记录」gamma 曲线族**，
   **id26 → V-Log 记录 109**，**id45 → HLG 记录 0/1（代码直证 Y[48]==1302）**，**id90 → 16-bit 记录 26**。
5. **3D LUT 是 12 组 × 3 平面，每平面 17³ 个 21-bit 值（一个输出通道）**；
   R2Y selector 用 **style id 直接分发** 到 12 个 LUT id（`0x1D25C7F4` 起），
   **V-Log（style 7/15）→ LUT id7 = file 0x1F30520/0x1F351E4/0x1F39EA8**。
   固件里另有 11 个 LUT 名称串（`L.CLASN/L.MONOD/L.MONOS/L.MONO/CINED2/CINEV2/709LIKE/709/2100HLGFULL/2100L/2100`），
   但 **id→名称的排序没有静态证据**（○）。

证据等级：`◆` 直证（字节/指令/结构），`◇` 强推断，`○` 未验证。

---

## 1. 方法

1. 从 R21 已确认的基址/全局指针槽出发，找**代码装载点**（`adrp+ldr`/`adrp+strh`），
   再反汇编装载点所在函数，逐条读字段偏移与循环边界；
2. 关键数据块全部按结构解析（stride/元素数/值域/单调性/哈希），
   并与 20 个 style 交叉比对（哪些块逐字节相同、哪些逐 style 不同）；
3. 对「id → 记录」类映射，优先找**代码硬编码的 id 常量**（如 HLG 的 id45）或
   **id→分支表**（如 LUT 的 12 路分发），没有就明确标 ○。

所有扫描均为 inline Python（capstone 5.0.7 / numpy 2.5.5），未落盘脚本、未改既有文件。

---

## 2. CC0：数据流与语义（app）

### 2.1 记录布局（file 0x1D13800，20 条 × 0x424）

`file 0x1D13800` 起 20×0x424 = 0x52D0，正好到 `0x1D18AD0`（紧跟 ASCII `cam_dbg.c`）。
全局指针槽 file `0x827AF8`（VA `0x1_1D25DAF8`）= `0x1_1E749800`，是 R2Y selector 的 style DB 基址。

| 偏移 | 类型 | 含义 | 是否逐 style 不同 |
|---|---|---|---|
| `+0x00` | u8 | DP（20 条全 = 0x02） | 否 |
| `+0x02` | **9×s16** | **矩阵 A**（3×3，行和≈0） | **是** |
| `+0x14` | **9×s16** | **矩阵 B**（19 条全 0；V-Log 仅末元素 −8） | 否（除 V-Log） |
| `+0x26` | **3×s16** | **偏移 A** | **是** |
| `+0x2C` | **3×s16** | **偏移 B**（除 V-Log 全 0） | 否（除 V-Log） |
| `+0x32` | 9×s16 | BT.601 YCbCr 常量：77,150,29 / −43,−85,128 / 128,−107,−21 | **否（20 条全同）** |
| `+0x44` | 4×u16 | 6964,3738,1120,1120 | 否 |
| `+0x64` | 4×5 B | `00 00 01 00 02 00 03 00 …` | 否 |
| `+0x78` | 10×u16 | 7,8,9,9,9,9,10,11,0,0 | 否 |
| `+0x8C/+0x164/+0x23C/+0x314` | 4×(12×9 s16) | 12 组 3×3（实测 0/3/9/18 号 style 全为 1024 对角单位阵；用途未定） | 未证 |
| `+0x3EC` | 9×s16 | 0,0,4096,4096,4096,288,1008,23170,23170 | 否 |
| `+0x3F6` | 3×u16 | 288,1008,23170 | 否 |
| `+0x3FE` | u8 | DP2（20 条全 0） | 否 |
| `+0x400` | 9×s16 | CC2 矩阵 A | **是** |
| `+0x412` | 9×s16 | CC2 矩阵 B | **是** |

> **重要**：比较 20 条记录后，逐 style 不同的只有 `+0x02..+0x31`（CC0 24 个 s16）、
> `+0x400/+0x412`（CC2 A/B）和 `+0x00`（DP）；其余块逐字节相同。
> 因此 gamma/曲线选择**不可能**藏在 style 记录的其它字段里（见 §3.4）。

### 2.2 反汇编：CC0 的读取与混合

函数 `0x1D259DF0`（R2Y selector/patch；签名 `x0=ctx, x1=arg1, x2=out`；下文 `x20=out, x19=ctx`）：

```
; 1) 取 style id -> 记录指针
0x1D259F6C  ldrb  w11,[x19,#0x1ce]      ; style id（0..19）
0x1D259F88  and   x0,x11,#0xff
0x1D259F8C  mov   x2,#0x424
0x1D259F90  mul   x0,x0,x2              ; id*0x424
0x1D259F94  add   x9,x0,#2              ; A  = base+off+0x02
0x1D259F98  adrp  x1,0x1d25d000
0x1D259F9C  ldr   x1,[x1,#0xaf8]        ; style base = 0x1_1E749800
0x1D259FA0  add   x9,x9,x1
0x1D259FA4  add   x0,x0,#0x14
0x1D259FA8  add   x5,x0,x1              ; B  = base+off+0x14

; 2) 取混合权重 (w7,w8)，来自 helper 0x1D262E50
0x1D259E24  ldrh  w0,[x0,#0x224]        ; v = ctx+0x224
0x1D259E1C  add   x1,sp,#0x80
0x1D259E14  mov   w3,#0x200             ; hi = 0x200
0x1D259E18  mov   w2,#0x100             ; lo = 0x100
0x1D259E28  bl    0x1D262E50
...
0x1D259FCC  ldp   w7,w8,[sp,#0x80]      ; wA,wB

; 3) 9 个矩阵元素混合：out[i] = (A[i]*wA + B[i]*wB + 2^30) >> 31
0x1D259FC4  add   x12,x20,#0x18         ; out+0x18
0x1D259FD0  add   x3,x12,x1
0x1D259FD8  ldrsh x0,[x9,x1]            ; A[i]
0x1D259FDC  ldrsh x2,[x5,x1]            ; B[i]
0x1D259FE0  mul   x2,x2,x8
0x1D259FE4  madd  x0,x0,x7,x2
0x1D259FE8  add   x0,x0,#0x40000000
0x1D259FEC  asr   x0,x0,#0x1f
0x1D259FF0  strh  w0,[x3],#2
0x1D259FF4  add   x1,x1,#2
0x1D259FF8  cmp   x4,x1                 ; x4=x1_outer+6，内层 3 次
0x1D259FFC  b.ne  0x1D259FD8
0x1D25A000  cmp   x4,#0x12              ; 3 个外层 -> 共 9 个 s16
0x1D25A004  b.ne  0x1D259FD0

; 4) 3 个偏移元素：out+0x10 = (A2[i]*wA + B2[i]*wB + 2^30) >> 31
0x1D25A024  add   x5,x0,#0x26           ; 偏移 A
0x1D25A034  add   x0,x0,#0x2c           ; 偏移 B
0x1D25A048  ldrsh x0,[x5,x1]
0x1D25A04C  ldrsh x2,[x3,x1]
0x1D25A050  mul   x2,x2,x8
0x1D25A054  madd  x0,x0,x7,x2
0x1D25A058  add   x0,x0,#0x40000000
0x1D25A05C  asr   x0,x0,#0x1f
0x1D25A060  strh  w0,[x4,#0x10]         ; out+0x10,+0x12,+0x14
0x1D25A068  cmp   x1,#6
```

**混合权重 helper `0x1D262E50`**（`x0=v, x1=out[2], x2=lo, x3=hi`，`lo/hi` 先 `sxth`）：

- `v <= lo(0x100)` → `(wA,wB) = (0x80000000, 0)`；
- `v >= hi(0x200)` → `(0, 0x80000000)`；
- 否则 `q = round((v-0x100) · 2^31 / 0x100)`，`(wA,wB) = (2^31 − q, q)`；
- 汇编直证：`0x1D262E9C sub w0,w0,w2` / `0x1D262EA4 add x0,x2,x0,lsl#31` /
  `0x1D262EAC udiv` / `0x1D262EB8 sub w0,#0x80000000,w0` / `0x1D262EBC stp w0,w3,[x1]`。

### 2.3 输入 → 系数 → 输出（公式）

```
style_id = ctx[0x1ce]                        ; 0..19
rec      = 0x1_1E749800 + style_id*0x424
v        = ctx[0x224] (u16, 按 s16 处理)      ; 语义未定(◇)，范围 [0x100,0x200]
(wA,wB)  = blend(v; lo=0x100, hi=0x200), wA+wB = 2^31

M[k]  = (rec[+0x02+2k]*wA + rec[+0x14+2k]*wB + 2^30) >> 31 ,  k=0..8
O[j]  = (rec[+0x26+2j]*wA + rec[+0x2c+2j]*wB + 2^30) >> 31 ,  j=0..2

; 可选的逐台校准（ctx[0xa73]==0 && ctx[0x14]==1）
M[k] += eep[+0x1DCA0+2k] (u16) , O[j] += eep[+0x1DCB2+2j] (u16)

out[+0x18+2k] = M[k]   ; 9 个 s16
out[+0x10+2j] = O[j]   ; 3 个 s16
out[+0x16]    = rec[+0x00]   ; DP
```

校准增量来源：`0x1D25A084` 处 `ldr x0,[x21,#0xae8]`，该槽（file `0x827AE8`）=
`0x1_0F870000` = **eep 运行期基址**；再 `+0xC000` 后读 `+0x1CA0..+0x1CB6`，
即 **eep_fix 偏移 0x1DCA0..0x1DCB6**（12 个 u16；静态 eep dump 此段全 0）。

### 2.4 `77 / 150 / 29` 的真相（更正）

`0x1D25A150` 之后在写参数块（x25）：

```
0x1D25A150  mov   w0,#0x400
0x1D25A154  strh  w0,[x23,#0x1c]        ; out+0x2a 等 3 个 1024
...
0x1D25A178  mov   w1,#0x4d              ; 77
0x1D25A17C  strb  w1,[x25,#0x24]
0x1D25A180  mov   w1,#-0x6a             ; 0x96 = 150
0x1D25A184  strb  w1,[x25,#0x25]
0x1D25A188  mov   w1,#0x1d              ; 29
0x1D25A18C  strb  w1,[x25,#0x26]
```

⇒ **77/150/29 是硬编码立即数**（BT.601 亮度行 0.299/0.587/0.114×256），
写进 R2Y 参数块的 **字节** `+0x24/+0x25/+0x26`，与 CC0 数据无关。
`style+0x32` 处的 9×s16（BT.601 YCbCr 三行，20 条 style 全同）另走一条路：
`0x1D25A278..0x1D25A318` 以 3×6 字节循环整块拷到参数块 `+0x40`。
**旧 CT-006 把两者混为一谈**（「CC0 的 12 个 s16 与 CCYC 77/150/29 乘加」不成立）。

### 2.5 V-Log 判定 / 特殊分支（直证）

```
0x1D25A210  ldrb w0,[x19,#0x1ce]
0x1D25A214  and  w0,w0,#0xfffffff7      ; style & ~8
0x1D25A218  and  w0,w0,#0xff
0x1D25A21C  cmp  w0,#7
0x1D25A228  b.eq 0x1D25BD6C             ; V-Log 分支
```

⇒ **style id 7 与 15 都是 V-Log 家族**（`7 & ~8 == 7`，`15 & ~8 == 7`）。
另外 `0x1D259F58` 在进入 CC0 主逻辑前按 `ctx+0xa74` 分流：
`==7 → 0x1D25BF9C`、`==6 → 0x1D25BC2C`（模式 6/7 的语义见 §5 未定项）。

### 2.6 调用链与触发

```
ctx+0xab4 bit22
  -> 0x1D239B8C .. 0x1D239BCC  bl 0x1D260AC0   ; R2Y 参数块组装
      -> 0x1D260B48  bl 0x1D259DF0             ; CC0/CC2 填充（本函数）
```
父函数 `0x1D260AC0` 在 `0x1D260B3C` 把 `ctx+0xa74` 写入参数块 `+0xd8`，
并在 `0x1D260AF4..0x1D260B38` 预置 `+0xc/+0x10/+0x8/+0xa8/+0xaa..+0xbc` 等字段。

> 参数块 `out+0x10/+0x18` 的绝对落点：`0x1D239BB4` 以
> `x2 = GLOBAL + x21 + 0x6898` 计算出指针后传入，故它们是**某个 R2Y 寄存器影子块内的偏移**
> （具体块名未定，◇）。

---

## 3. gamma：126 条记录、95 条描述符与映射

### 3.1 126 条记录（file 0x1D0D1A0，0xD0/条）

全部解析（head u32 + X[49]u16 @+0x0C + Y[49]u16 @+0x6E）：

| 家族 | 条数 | Ymax | 记录索引 / 备注 |
|---|---:|---:|---|
| 普通 | 114 | 1023 | X 0..16383；部分 Y 完全重复（同一 Y 曲线配不同 X 曲线） |
| **V-Log** | **9** | **771** | rec **109..117**（file 0x1D12A30..0x1D130B0），Y 哈希全同 `ca7ef833` |
| **HLG** | **2** | **1302** | rec **0,1**（file 0x1D0D1A0/0x1D0D270） |
| 16-bit | **1** | **57787** | rec **26**（file 0x1D0E6C0，head `0x00101031`，X 0..65535） |

所有 126 条 Y 均单调；X 单调；Y 的 57 种不同值/大量重复说明
「**同一 tone 曲线 + 不同 X 采样**」是常态（描述符里看到的 2/4 指针组合正是这个）。

### 3.2 95 条描述符（file 0x1D0B618，`{u32 id; u32 pad; u64 rec[8]}`）

- id 0..94；237 个记录指针，全部 `(ptr-0x1D0D1A0) % 0xD0 == 0`；
- 指针数分布 1/2/3/4 = 28/28/3/36；
- **id9..id16 恰好都是 4 指针**，构成 8 个「曲线族」：

| id | 记录索引（rec[0..3]） | id | 记录索引 |
|---:|---|---:|---|
| 9 | 98, 97, 104, 103 | 13 | 90, 89, 96, 95 |
| 10 | 119, 118, 125, 124 | 14 | 100, 99, 104, 103 |
| 11 | 81, 80, 87, 86 | 15 | 121, 120, 125, 124 |
| 12 | 65, 64, 71, 70 | 16 | 83, 82, 87, 86 |

- 单指针「默认曲线」：ids 0,6,7,8,24,25,27..34,39..44,69 → **记录 88**（file 0x1D11920）；
- **id26** → rec[0] = **记录 109**（V-Log 记录，file 0x1D12A30）；
- **id45** → rec 1,0（HLG 曲线）：代码 `0x1CEECB40` 硬编码 `desc+0xCB0 = id45.rec[0]`，
  `ldrh [rec+0xCE]`（Y[48]）与 `0x516`（1302）比较 ⇒ **id45 = HLG 曲线族**（◆）；
- **id90** → rec26×2（16-bit 曲线）：`0x1D247D2C` 读 `desc+0x1978 = id90.rec[1]`，
  `add x1,x1,#0xC` 后逐点拷贝 49 X 与 49 Y（◆）。

### 3.3 「哪些 id 被 20 个 style 使用」

| 证据 | 结论 |
|---|---|
| **18 项映射表** file `0x1D0B5D0`（VA `0x1_1E7415D0`）：`9,9,9,18,10,16,18,11,12,13,13,18,18,14,15,16,18,18` | 值域 = 描述符 id **9..16** + **18（invalid）**；由函数 `0x1D3C7790` 以动态 index（0..17）取值后写 `ctx+0xa74`（`0x1D3C937C`） |
| 描述符表只有 id9..16 是「4 记录」 | 与上表值域完全吻合 ⇒ **20 个 PhotoStyle 可用的 gamma 曲线族就是 id 9..16**（◆/◇） |
| style 记录逐字节比对 | 记录里**没有** gamma id 字段（除 CC0/CC2 外全 20 条相同）⇒ 映射不在数据表里 |
| V-Log | 两条独立证据指向「V-Log 用 771 值域记录」：描述符 **id26 → rec109**；而 style DB 里 **7/15 = V-Log**（§2.5）。49-knot V-Log 曲线 = **rec109**（◆ 数据 / ◇ 名称） |
| HLG | **id45**（◆，代码判 Y[48]==1302）；对应记录 **1/0**（Ymax 1302） |
| Std | 候选：**id0 → rec88**（默认曲线，◇）。无字符串把 rec88 绑到「Standard」 |

**未解决的问题**：`0x1D3C7790` 的 18 项 index 是运行时由
`(w0=ldrb[x19+0x10c], w1=ldrb[x19+0x117], u16@[x19+0x1b4], w3=ldrb[x19+0x1f9], x4 结构)`
动态算出的（0x1D3C9364 调用点），**无法仅凭静态把 20 个 style 一一映射到 9..16**。
唯一直接可比对的是 `w28 == 0xb`（11）的特判：若 `w0` 低字节 = PhotoStyle 枚举，
则与 §3.4 名称表的 **VLOG=11** 吻合（◇，强）；但这只是间接证据。

### 3.4 PhotoStyle 名称/枚举表（字符串直证）

file `0x1D33760`（VA `0x1_1E769760`），20 × 16 B `{u32 enum; u32 pad; u64 name_ptr}`；
名称串为 8 字节定长，位于 file `0x1D338A0..0x1D33948`：

| enum | 名称 | enum | 名称 |
|---:|---|---:|---|
| 0 | STD | 14 | FLAT |
| 1 | VIVD | 15 | CNED2 |
| 2 | NAT | 16 | CNEV2 |
| 3 | MONO | 17 | LMONOS |
| 4 | LMONO | 18 | LCLASN |
| 5 | LAND | 30 | LEICAMONO |
| 6 | PORT | 34 | 2100HLGF |
| 9 | 709L | 46 | VLOGL |
| 10 | HLG | 48 | 2100HLG |
| 11 | VLOG | 13 | LMONOD |

消费者 `0x1CFAF89C`：`ldr x20,[table]`、`ldrh w0,[x20]` 按 enum 线性查名、
`ldr x1,[x20,#8]` 取名串指针（20 条循环 `mov w22,#0x14`）。

> 注意：**enum ≠ photo-style DB 索引（0..19）**。enum 最大 48；DB 索引另有一套紧凑编号，
> 7/15 = V-Log 是由 CC0/LUT 两条代码路径直证的。

---

## 4. 3D LUT：12 组 id

### 4.1 数据形态

- 指针表 file **0x827BD0**（VA `0x1_1D25DBD0`），**36 个 u64 = 12 组 × 3 平面**，
  实测 36 个指针互不相同；
- 每平面 `0x4CC4` B = **4913 个 u32 = 17³**，值 0..2097151（=2²¹−1）；
  抽样证明 3 个平面分别是 **R/G/B 输出通道**（灰轴 (8,8,8)→约 2²⁰，纯红 (16,0,0)→R 满、G/B≈0）；
- 12 组内容互异（sha256 均不同）；形态是**细微 look 变换**（灰轴恒等、带小交叉项），
  不是「V-Log→709」这种对数解码 LUT（◇）。

| id | plane0/1/2 file 偏移 | id | plane0/1/2 file 偏移 |
|---:|---|---:|---|
| 0 | 0x1F13880 / 0x1F18544 / 0x1F1D208 | 6 | 0x1EAEC50 / 0x1EB3914 / 0x1EB85D8 |
| 1 | 0x1F21ED0 / 0x1F26B94 / 0x1F2B858 | **7** | **0x1F30520 / 0x1F351E4 / 0x1F39EA8** |
| 2 | 0x1EE8590 / 0x1EED254 / 0x1EF1F18 | 8 | 0x1E91FB0 / 0x1E96C74 / 0x1E9B938 |
| 3 | 0x1F05230 / 0x1F09EF4 / 0x1F0EBB8 | 9 | 0x1ECB8F0 / 0x1ED05B4 / 0x1ED5278 |
| 4 | 0x1EF6BE0 / 0x1EFB8A4 / 0x1F00568 | 10 | 0x1EBD2A0 / 0x1EC1F64 / 0x1EC6C28 |
| 5 | 0x1EA0600 / 0x1EA52C4 / 0x1EA9F88 | 11 | 0x1ED9F40 / 0x1EDEC04 / 0x1EE38C8 |

### 4.2 分发：style id → 12 组 LUT（直证）

函数仍是 `0x1D259DF0`，在 `0x1D25C7F4` 之后：

```
0x1D25C7F4  ldrb w0,[x19,#0x1ce]        ; style id
0x1D25C7F8  cmp  w0,#9 ; b.eq 0x1D25D878  -> LUT id8
0x1D25C800  b.hi 0x1D25C99C
0x1D25C804  cmp  w0,#2 ; b.eq 0x1D25D978  -> LUT id2
0x1D25C80C  b.ls 0x1D25D7A8                -> style 0/1
0x1D25C810  cmp  w0,#4 ; b.eq 0x1D25D944  -> LUT id4
0x1D25C818  b.hs 0x1D25D83C               -> 5..8
0x1D25C81C  (style 3, 落到加载 0xC18/0xC20/0xC28 = LUT id3)
...
0x1D25C828  mov  w0,#3 ; movk w0,#1,lsl#16
0x1D25C82C  str  x1,[x20,#0x68]           ; plane0 指针
0x1D25C838  str  x1,[x20,#0x70]           ; plane1 指针
0x1D25C844  str  x1,[x20,#0x78]           ; plane2 指针
0x1D25C848  str  w0,[x25,#0x30]           ; 0x10000|LUT id
```

各分支的 slot 偏移 ↔ LUT id：
`0xBD0→0, 0xBE8→1, 0xC00→2, 0xC18→3, 0xC30→4, 0xC48→5, 0xC60→6, 0xC78→7, 0xC90→8, 0xCA8→9, 0xCC0→10, 0xCD8→11`
（slot 基址 `0x1_1D25DBD0`，`id = (off-0xBD0)/0x18`；组内 3 平面）。

### 4.3 style → LUT id（◆）

| style | LUT id | style | LUT id | style | LUT id | style | LUT id |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 0 | 0 | 5 | 0（默认） | 10 | 9 | 15 | **7（V-Log）** |
| 1 | 1 | 6 | 0（默认） | 11 | 0（默认） | 16 | 5 |
| 2 | 2 | **7** | **7（V-Log）** | 12 | 10 | 17 | 6 |
| 3 | 3 | 8 | 0（默认） | 13 | 0（默认） | 18 | 0（默认） |
| 4 | 4 | 9 | 8 | 14 | 0（默认） | 19 | 11 |

- 12 个 LUT id 全部被使用；**id0 是默认**（8 个 style id：0,5,6,8,11,13,14,18）；
- **7/15 → id7** 与 CC0 的 `(id&~8)==7` 完全一致；
- 代码把 `0x10000|id` 写入参数块 `+0x30`（bit16 为 flag，低 16 位 = LUT id）。

### 4.4 LUT 名称候选（字符串直证，id 绑定 ○）

file `0x1E8F918..0x1E8F978`（位于 `pq_nand_3dlut.c` / `LUT_3D_SIZE` / `DOMAIN_MIN/MAX`
这一 .cube 解析模块内）有 11 个 LUT 名称串：

```
L.CLASN, L.MONOD, L.MONOS, L.MONO, CINED2, CINEV2, 709LIKE, 709,
2100HLGFULL, 2100L, 2100
```

第 12 个候选是 **VLOG**（PhotoStyle 名称串 file 0x1D33940，enum=11）——
正好凑成 12 个，与「12 组 LUT」数量一致（◇）；但**没有找到 12 项的 {id, name} 表**，
固件里的字符串是内存顺序而非 LUT-id 顺序，因此 **id→名称 的具体排序仍是 ○**。
唯一有直接绑定的是 **id7 = V-Log**（由 style 7/15 分发直证）。

---

## 5. 未定项（明确列出）

1. **`ctx+0x224` 的语义**：CC0 的 Q31 混合因子来源（0x100..0x200）。
   是「强度/对比」还是「色温位置」未定（◇）。若为 0x100 → 纯 A 矩阵；
   ≥0x200 → 纯 B 矩阵（B 全 0 ⇒ 矩阵被清零）——这暗示 0x200 端是「旁路/关闭」语义。
2. **`ctx+0xa74` 的 6/7**：R2Y 在 `ctx+0xa74==7/6` 时分流到 `0x1D25BF9C/0x1D25BC2C`
   （疑似 V-Log/HLG 模式），但该字段同时被 gamma 选择函数写成 9..16 或 0/1/4。
   6/7 的写入点未定位（全 app `str w,[x,#0xa74]` 仅 11 处，无 6/7）。
   ⇒ 「V-Log 模式 7 / HLG 模式 6」是合理推断（◇），不是直证。
3. **PhotoStyle 紧凑索引 ↔ 名称/枚举**：名称表是 enum 顺序，DB 是另一套紧凑顺序；
   未找到转换表。已知锚点只有：索引 7/15 = V-Log；索引 3/16/17/19 使用的 LUT 分组。
4. **20 个 style → gamma id9..16 的一一映射**：动态计算，静态未解（○）。
5. **LUT id→名称排序**：仅有 11 个名称串 + VLOG，数量对上，顺序未证（○）。
6. **style 记录中 12×9 身份矩阵表（+0x8C 等）的用途**：拷贝 12 组 ×5 份到参数块，
   12 与 LUT 组数相同，但是否与 12 个 LUT id 对应未证（○）。
7. **CC0 输出块 `+0x10/+0x18` 的寄存器落点**：只追到「R2Y 影子块 + 0x6898」的偏移，
   具体 LSI 寄存器名未定（◇）。

---

## 6. 更正（相对 R21 / 旧编号报告）

| 项 | 旧说法 | 本次 |
|---|---|---|
| CC0 输入系数 | `+0x02/+0x14/+0x26/+0x2C` 各 3 个 s16（共 12） | **+0x02: 9、+0x14: 9、+0x26: 3、+0x2C: 3（共 24 s16）**；输出才是 12 s16 |
| 77/150/29 来源 | CC0 的 12 个 s16 与 CCYC 77/150/29 乘加 | **77/150/29 是硬编码立即数**，写参数块 `+0x24..+0x26`；与 CC0 无关 |
| V-Log style id | 7/15（R21） | 保持（本次新增直证 `(id&~8)==7` + LUT 分发 7/15→id7） |
| CT-007 18 项映射 | 「可能 style→gamma-set index」 | 实为 **动态 index(0..17) → 描述符 id 9..16 + 18=invalid**，结果写 `ctx+0xa74` |
| CC0 混合 | 未述 | 双系数 Q31 混合 + eep 逐台校准增量（eep+0x1DCA0） |
| 3D LUT id | 仅「12 组」 | **style→LUT id 完整 12 路分发表**（§4.3）+ V-Log id7 直证 |

---

## 7. 复现要点

```powershell
$py = ".venv\Scripts\python.exe"
# CC0 记录布局（style 0）
& $py -c "import struct;b=open(r'work\compress_pr_app.bin','rb').read();print(struct.unpack_from('<9h',b,0x1D13800+2));print(struct.unpack_from('<9h',b,0x1D13800+0x14))"
# 反汇编 R2Y selector
& $py -c "from capstone import *;b=open(r'work\compress_pr_app.bin','rb').read();md=Cs(CS_ARCH_ARM64,CS_MODE_ARM);[print('0x%X %s %s'%(i.address,i.mnemonic,i.op_str)) for i in md.disasm(b[0x823DF0:0x823DF0+0x120],0x11D259DF0)]"
# LUT 指针表
& $py -c "import struct;b=open(r'work\compress_pr_app.bin','rb').read();print([hex(x) for x in struct.unpack_from('<36Q',b,0x827BD0)])"
# 126 条记录 Ymax 直方图
& $py -c "import struct;b=open(r'work\compress_pr_app.bin','rb').read();import collections;print(collections.Counter(max(struct.unpack_from('<49H',b,0x1D0D1A0+i*0xD0+0x6E)) for i in range(126)))"
```

详细反汇编摘录、全部地址与脚本见 `work/color_semantics/REPORT.md`。

---

## 8. 合规

- 无密钥本体、无机身序列号、无公网 IP/口令、无 S9 展开内容。
- 全部产物留在本地；未上传、未发布。
- 未修改 `master_rows.csv`、`work/unpacked/`、`analysis/comps/` 等既有文件。
- **未接触相机，未启动/连接模拟器**（纯静态）。
