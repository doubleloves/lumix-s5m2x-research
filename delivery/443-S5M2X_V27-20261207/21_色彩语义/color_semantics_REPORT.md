# color_semantics · 过程报告（CC0 / gamma / 3D LUT id 静态语义）

> 日期：2026-12-07
> 任务：静态解释 LUMIX DC-S5M2X V2.7 中
> ① CC0 12/24×s16 的 WB/矩阵语义；② 126 条 gamma 记录与 95 条描述符 / PhotoStyle 的对应；
> ③ 12 组 3D LUT 的 id0..11 用途。
> 性质：**只读静态分析**。未启动/连接 QEMU/模拟器，未接触相机，未上传，未写相机。
> 输出：
> - `analysis/443-data/23-color-semantics/semantics.csv`
> - `analysis/443-data/23-color-semantics/section.md`
> - 本文件（方法、反汇编摘录、复现命令）
> 前置：`analysis/443-data/21-color-tables/`（tables.csv / section.md）与
> `work/color_tables/REPORT.md`。

---

## 0. 输入与工具

| 输入 | 大小 | 说明 |
|---|---:|---|
| `work/compress_pr_app.bin` | 36,160,000 B | V2.7 `compress_pr` 解包 app（VA 基址 `0x1_1CA36000`） |
| `work/unpacked/rtos/rtos.bin` | 1,726,976 B | program #0 RTOS（VA 基址 `0x1_0F926000`） |
| `analysis/comps/18_eep_fix.bin` | 131,072 B | eep_fix（运行期 `0x1_0F870000`） |
| `.venv` Python | 3.12.10 | capstone 5.0.7、numpy 2.5.5 |

地址口径（CANON §3，同 R21）：
`app: VA = file + 0x1_1CA36000, PA = VA + 0x3_00000000`；
RTOS：`VA = file + 0x1_0F926000`；eep：`VA = 0x1_0F870000 + off`。
下文 36 位地址保留 `0x1_` 前缀（如 `0x1_1E749800`），反汇编器输出可能写成 `0x11E749800`。

**只读声明**：所有操作 = 打开本地 dump 字节 + 读文件 + 反汇编；没有任何设备 I/O。

---

## 1. 方法

1. **从 R21 的锚点出发找装载点**：拿到表基址/全局指针槽后，在代码区用
   `adrp+ldr`/`adrp+ldrh` 反查「谁读它」，再反汇编装载点所在函数；
2. **按结构解析数据**：stride / 元素类型 / 值域 / 单调性 / 哈希 / 跨 style 逐字节比对；
3. **区分「数据表」与「代码选择」**：对 id 映射优先找代码里的常量 id 或分支表；
   找不到映射表就明确标 ○，不拿「数量像」当结论；
4. 关键指令逐条核对（capstone 输出 + 原始 word），关键字节用 `struct` 复核。

---

## 2. CC0：反汇编与数据

### 2.1 记录布局（file 0x1D13800，20 × 0x424）

实际 dump（style 0，file 0x1D13800 前 0x40 字节）：

```
02 00 EA FF D8 FF F8 FF C4 FF 00 00 34 00 EC FF 00 00
04 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00 00 00 00 00 00 FE FF 28 00 00 00 00 00 00 00 00 00
00 00 4D 00 96 00 1D 00 D5 FF AB FF 80 00 80 00
```

解出：

- `+0x00` u8 = 2（DP）
- `+0x02` 9×s16 = **(−22,−40,−8, −60,0,52, −20,0,4)** ← 矩阵 A（9 个！）
- `+0x14` 9×s16 = 全 0 ← 矩阵 B（V-Log 除外，见下）
- `+0x26` 3×s16 = (0,−2,40) ← 偏移 A
- `+0x2C` 3×s16 = (0,0,0) ← 偏移 B
- `+0x32` 7 个 s16 = 77,150,29,−43,−85,128,128（再往后 +0x40/+0x42 = −107,−21）
  → 与下一块拼起来正好是 BT.601 的 9 元素 YCbCr 矩阵

V-Log style 7（file 0x1D154FC）同法解出矩阵 B 仅末元素 −8、偏移 A=(0,0,−8)、偏移 B=(0,0,−16)；
style 15 与 style 7 逐字节相同。

**20 条记录逐块比对**（脚本见 §6.1）：只有 `+0x00`、`+0x02..+0x31`、`+0x400/+0x412`
逐 style 不同；`+0x32/+0x44/+0x64/+0x78/+0x8C/+0x164/+0x23C/+0x314/+0x3EC/+0x3F6`
全部 20 条逐字节相同（`+0x8C` 等表在抽查的 0/3/9/18 号 style 都是 1024 单位阵）。

### 2.2 R2Y selector `0x1D259DF0`（CC0 段）

```
0x1D259F6C  ldrb  w11,[x19,#0x1ce]      ; style id
0x1D259F70  mov   w0,#1
0x1D259F74  strb  w0,[x20,#0xe]
...
0x1D259F88  and   x0,x11,#0xff
0x1D259F8C  mov   x2,#0x424
0x1D259F90  mul   x0,x0,x2
0x1D259F94  add   x9,x0,#2              ; A base
0x1D259F98  adrp  x1,#0x1d25d000
0x1D259F9C  ldr   x1,[x1,#0xaf8]        ; style base 0x1_1E749800
0x1D259FA0  add   x9,x9,x1
0x1D259FA4  add   x0,x0,#0x14           ; B base
0x1D259FA8  add   x5,x0,x1
0x1D259FAC  sxtw  x0,w11
0x1D259FB0  mul   x0,x0,x2
0x1D259FB4  ldrb  w0,[x1,x0]            ; rec+0x00 DP
0x1D259FB8  add   x23,x20,#0xe
0x1D259FBC  strb  w0,[x23,#8]           ; param+0x16
0x1D259FC0  mov   x1,#0
0x1D259FC4  add   x12,x20,#0x18
0x1D259FC8  mov   x10,#0x40000000
0x1D259FCC  ldp   w7,w8,[sp,#0x80]      ; wA,wB
0x1D259FD0  add   x3,x12,x1
0x1D259FD4  add   x4,x1,#6
0x1D259FD8  ldrsh x0,[x9,x1]            ; A[i]
0x1D259FDC  ldrsh x2,[x5,x1]            ; B[i]
0x1D259FE0  mul   x2,x2,x8
0x1D259FE4  madd  x0,x0,x7,x2
0x1D259FE8  add   x0,x0,x10
0x1D259FEC  asr   x0,x0,#0x1f
0x1D259FF0  strh  w0,[x3],#2
0x1D259FF4  add   x1,x1,#2
0x1D259FF8  cmp   x4,x1
0x1D259FFC  b.ne  #0x1D259FD8
0x1D25A000  cmp   x4,#0x12
0x1D25A004  b.ne  #0x1D259FD0
0x1D25A008  ...
```

循环边界核算：`x4 = x1_outer + 6`，内层以 2 递增直到 `x1 == x4`（3 次），
外层 `x4` 依次为 6/12/18 → **3×3 = 9 个 s16** 从 `+0x02` 读、9 个从 `+0x14` 读。
`strh` 目标 `x12 = x20+0x18` → 输出 **out+0x18..+0x28**。

偏移段（3 个 s16）：

```
0x1D25A024  add   x5,x0,#0x26           ; 偏移 A
0x1D25A034  add   x0,x0,#0x2c           ; 偏移 B
0x1D25A040  mov   x9,#0x40000000
0x1D25A044  add   x4,x20,x1
0x1D25A048  ldrsh x0,[x5,x1]
0x1D25A04C  ldrsh x2,[x3,x1]
0x1D25A050  mul   x2,x2,x8
0x1D25A054  madd  x0,x0,x7,x2
0x1D25A058  add   x0,x0,x9
0x1D25A05C  asr   x0,x0,#0x1f
0x1D25A060  strh  w0,[x4,#0x10]         ; out+0x10/0x12/0x14
0x1D25A068  cmp   x1,#6
```

### 2.3 混合权重 helper `0x1D262E50`

调用点：`0x1D259E24 ldrh w0,[x0,#0x224]`；`x1=sp+0x80`；`w2=0x100`；`w3=0x200`；`bl 0x1D262E50`。

```
0x1D262E50  sxth  w0,w0
0x1D262E54  sxth  w2,w2
0x1D262E58  sxth  w3,w3
0x1D262E5C  cmp   w0,w2
0x1D262E60  b.le  0x1D262E90            ; v<=lo -> (0x80000000,0)
0x1D262E64  cmp   w0,w3
0x1D262E68  b.ge  0x1D262E84            ; v>=hi -> (0,0x80000000)
0x1D262E6C  subs  w3,w3,w2
0x1D262E70  b.ne  0x1D262E9C
...
0x1D262E9C  sub   w0,w0,w2              ; v-lo
0x1D262EA0  lsr   w2,w3,#1              ; (hi-lo)/2
0x1D262EA4  add   x0,x2,x0,lsl #31
0x1D262EAC  udiv  x0,x0,x3              ; q = round((v-lo)*2^31/(hi-lo))
0x1D262EB0  mov   w3,w0
0x1D262EB8  sub   w0,#0x80000000,w0     ; 2^31-q
0x1D262EBC  stp   w0,w3,[x1]            ; (wA,wB)
```

⇒ `wA+wB = 2^31`；`ctx+0x224 ∈ [0x100,0x200]` 时线性插值 A↔B；`≤0x100` 纯 A；`≥0x200` 纯 B。

### 2.4 逐台校准增量（eep）

```
0x1D25A070  ldrb  w0,[x19,#0xa73]
0x1D25A074  cbnz  w0,0x1D25A150         ; 非 0 跳过
0x1D25A078  ldrb  w0,[x19,#0x14]
0x1D25A07C  cmp   w0,#1
0x1D25A080  b.ne  0x1D25A150
0x1D25A084  ldr   x0,[x21,#0xae8]       ; slot file 0x827AE8 = 0x1_0F870000 (eep)
0x1D25A088  add   x0,x0,#0xc,lsl #12    ; eep+0xC000
0x1D25A08C  ldrh  w1,[x23,#0xa]
0x1D25A090  ldrh  w2,[x0,#0x1ca0]       ; eep+0x1DCA0
0x1D25A094  add   w1,w1,w2
0x1D25A098  strh  w1,[x23,#0xa]         ; out+0x18
... 共 9 个矩阵元素（0x1CA0..0x1CB0）+ 3 个偏移（0x1CB2..0x1CB6）
```

静态 `analysis/comps/18_eep_fix.bin +0x1DCA0`（12 个 u16）全 0。

### 2.5 `77/150/29`（硬编码，更正 CT-006）

```
0x1D25A150  mov   w0,#0x400
0x1D25A154  strh  w0,[x23,#0x1c]
0x1D25A158  strh  wzr,[x23,#0x28]
0x1D25A15C  strh  wzr,[x23,#0x22]
0x1D25A160  strh  w0,[x23,#0x1e]
0x1D25A178  mov   w1,#0x4d              ; 77
0x1D25A17C  strb  w1,[x25,#0x24]
0x1D25A180  mov   w1,#-0x6a             ; 0x96 = 150
0x1D25A184  strb  w1,[x25,#0x25]
0x1D25A188  mov   w1,#0x1d              ; 29
0x1D25A18C  strb  w1,[x25,#0x26]
```

77/150/29 = BT.601 亮度行 ×256（0.299/0.587/0.114），是**立即数**，写进 R2Y 参数块的**字节**。
PhotoStyle 记录 `+0x32` 的 9×s16 是另一份（Y/Cb/Cr 三行）常量，由
`0x1D25A278..0x1D25A318` 拷到参数块 `+0x40`，与 CC0 混合逻辑无关。

### 2.6 V-Log 判定

```
0x1D25A210  ldrb  w0,[x19,#0x1ce]
0x1D25A214  and   w0,w0,#0xfffffff7
0x1D25A218  and   w0,w0,#0xff
0x1D25A21C  cmp   w0,#7
0x1D25A220  ...
0x1D25A228  b.eq  #0x1D25BD6C
```

⇒ style id ∈ {7,15} 为 V-Log 家族（`15 & ~8 = 7`）。

### 2.7 调用链

```
0x1D239AF4  ldr  w0,[x19,#0xab4]
0x1D239B00  tbnz w0,#0x16,0x1D239B8C
0x1D239BC8  mov  x0,x19
0x1D239BCC  bl   0x1D260AC0              ; R2Y 参数块组装
0x1D260B3C  ldr  w2,[x0,#0xa74]
0x1D260B40  str  w2,[x19,#0xd8]
0x1D260B44  mov  x2,x21
0x1D260B48  bl   0x1D259DF0              ; CC0/CC2 填充
```

### 2.8 输出块落点

`0x1D239BB4`：`mov x4,#0x6898; add x2,x21,x4; add x2,x1,x2; ldr x1,[0x1D239FE0]`，
再 `bl 0x1D260AC0(x0=ctx, x1=?, x2=块指针)`。
⇒ `out+0x10/+0x18` 是**某个 R2Y 影子块内的偏移**（具体块名未定，◇）。
同一函数里 `x25+0x30` 存 `0x10000|LUT id`、`x25+0x28/+0x24..` 等为 LUT/YC 参数。

---

## 3. gamma：数据与消费者

### 3.1 126 条记录解析结果

```
file 0x1D0D1A0, stride 0xD0 = 12B head + X[49]u16 @+0x0C + Y[49]u16 @+0x6E
X0 = 0 (全部) ; X48 = 16383 (125 条) / 65535 (rec26)
Ymax 直方图：1023×114, 771×9, 1302×2, 57787×1
Y 全部单调；共 57 种不同 Y
```

- **V-Log 家族**：rec109..117（file 0x1D12A30..0x1D130B0），Y 哈希全同 `ca7ef833`，
  Ymax=771。rec109 = 已知 V-Log 曲线 0x1D12A30。
- **HLG**：rec0/rec1（file 0x1D0D1A0/0x1D0D270），Ymax=1302。
- **16-bit**：rec26（file 0x1D0E6C0），head `0x00101031`，X 0..65535、Y 0..57787。

### 3.2 描述符表（file 0x1D0B618，0x48/条）

`{u32 id; u32 pad; u64 rec[8]}`；id 0..94；237 个指针全 0xD0 对齐。
字面量槽：file `0x4B6C20`、`0x4B6FD8`、`0x8146B8` 均为 `0x1_1E741618`。

代码消费者（adrp+ldr 直证）：

| 装载点 | 用途 |
|---|---|
| `0x1CEECB54/58` + `0x1CEECB60/64` | `ldr [base,#0xCB0]` = id45.rec[0]；`ldrh [rec+0xCE]` = Y[48]；`cmp #0x516`(1302) → **HLG 判定** |
| `0x1CEECC44/48` | 函数 `0x1CEECC30`：`id<=0x5E` → `id*0x48` 表项 → `memcpy 0x48` 到 out；随后按 rec[1..7] 做「缺省值回退」并把 X/Y 指针写进 out+0x8..+0x40 |
| `0x1D247D2C/30` | `ldr [base,#0x1978]` = id90.rec[1]（16-bit 记录）；`add x1,#0xC` 后逐点拷 49 X / 49 Y |

`0x1CEECC30` 的反汇编要点：

```
0x1CEECC3C  cmp  w0,#0x5e               ; id<=94
0x1CEECC48  ldr  x21,[x1,#0xfd8]        ; descriptor base 0x1_1E741618
0x1CEECC50  mov  x2,#0x48
0x1CEECC54  mul  x1,x1,x2
0x1CEECC58  add  x2,x21,x1
0x1CEECC5C  ldr  w1,[x21,x1]
0x1CEECC60  cmp  w1,w0
0x1CEECC70  mov  x2,#0x48
0x1CEECC7C  ...  bl 0x11ca370a4         ; memcpy(entry,0x48)
0x1CEECC98  ldr  x0,[x21,#0x10]         ; rec[1]
0x1CEECCA0  ldr  x0,[x21,#0x18]         ; rec[2]
...
```

### 3.3 18 项 gamma-set 映射（file 0x1D0B5D0）

```
9,9,9,18,10,16,18,11,12,13,13,18,18,14,15,16,18,18
```

消费者函数 `0x1D3C7790`：

```
0x1D3C7924  adrp x1,#0x11d3c7000
0x1D3C7928  ldr  x1,[x1,#0xa78]         ; 0x1_1E7415D0
0x1D3C792C  ldr  w20,[x1,x0,lsl #2]     ; id = map[index]
0x1D3C7930  cmp  w20,#0x12
0x1D3C793C  cset w0,ne                  ; trace
0x1D3C7944  mov  w0,w20                 ; return id
```

调用点 `0x1D3C9364` 传参：`w0=ldrb[x19+0x10c]`、`w1=ldrb[x19+0x117]`、
`x2=x19+0x1b4`、`w3=ldrb[x19+0x1f9]`、`x4=x27`；结果 `0x1D3C937C str w0,[x28,#0xa74]`。
函数内部按 18 种 index 计算：特判 `w28==0xb` 等（`w28=w0&0xff`）。
⇒ map 值 9..16 = R21 里那 8 个「4 记录」描述符；18 = invalid。
**这证明 20 个 PhotoStyle 可用的 gamma 曲线族就是 id 9..16**；
但 index 是运行时由多个 flag 算出，无法静态一一对应到 20 个 style（○）。

### 3.4 PhotoStyle 名称/枚举表（file 0x1D33760）

20 × 16 B `{u32 enum; u32 pad; u64 name_ptr}`；名称串 8 B 定长于 file 0x1D338A0 起。
消费者 `0x1CFAF870`：`ldr x20,[0x1CFAFAA0]`（表）、循环 `mov w22,#0x14`、
`ldrh w0,[x20]` 比对 enum、`ldr x1,[x20,#8]` 输出名称。

枚举值：0 STD,1 VIVD,2 NAT,3 MONO,4 LMONO,5 LAND,6 PORT,9 709L,10 HLG,11 VLOG,
13 LMONOD,14 FLAT,15 CNED2,16 CNEV2,17 LMONOS,18 LCLASN,30 LEICAMONO,34 2100HLGF,
46 VLOGL,48 2100HLG。

> **enum ≠ DB 索引**。这是本次最容易混淆的一点：DB 索引 0..19 是紧凑编号
> （其中 7/15 = V-Log，由 CC0/LUT 两条代码路径直证），而名称表的 enum 是相机内部的
> PhotoStyle 编号（VLOG=11、VLOGL=46）。两者之间的转换表未找到（○）。

---

## 4. 3D LUT：36 指针与 12 路分发

### 4.1 指针表（file 0x827BD0）

```
0x827BD0: 36 × u64（12 组 × 3 平面），全部互不相同
id0 0x1F13880/0x1F18544/0x1F1D208   id1 0x1F21ED0/0x1F26B94/0x1F2B858
id2 0x1EE8590/0x1EED254/0x1EF1F18   id3 0x1F05230/0x1F09EF4/0x1F0EBB8
id4 0x1EF6BE0/0x1EFB8A4/0x1F00568   id5 0x1EA0600/0x1EA52C4/0x1EA9F88
id6 0x1EAEC50/0x1EB3914/0x1EB85D8   id7 0x1F30520/0x1F351E4/0x1F39EA8  ← V-Log
id8 0x1E91FB0/0x1E96C74/0x1E9B938   id9 0x1ECB8F0/0x1ED05B4/0x1ED5278
id10 0x1EBD2A0/0x1EC1F64/0x1EC6C28  id11 0x1ED9F40/0x1EDEC04/0x1EE38C8
```

平面 = 17³ = 4913 u32，值 0..2097151（2²¹−1）；抽样证明三平面 = R/G/B 输出通道；
12 组 sha256 互异；形态为**细微 look 变换**（灰轴恒等、小交叉项），非对数解码 LUT。

### 4.2 分发（0x1D25C7F4）

```
0x1D25C7F4  ldrb  w0,[x19,#0x1ce]       ; style id
0x1D25C7F8  cmp   w0,#9 ; b.eq 0x1D25D878     -> LUT id8
0x1D25C800  b.hi  0x1D25C99C
0x1D25C804  cmp   w0,#2 ; b.eq 0x1D25D978     -> LUT id2
0x1D25C80C  b.ls  0x1D25D7A8                  -> style 0/1
0x1D25C810  cmp   w0,#4 ; b.eq 0x1D25D944     -> LUT id4
0x1D25C818  b.hs  0x1D25D83C                  -> 5..8
0x1D25C81C  (style 3) ldr [0xC18]/[0xC20]/[0xC28]  -> LUT id3
0x1D25C824  mov   w0,#3
0x1D25C828  movk  w0,#1,lsl #16         ; 0x10003
0x1D25C82C  str   x1,[x20,#0x68]
0x1D25C838  str   x1,[x20,#0x70]
0x1D25C844  str   x1,[x20,#0x78]
0x1D25C848  str   w0,[x25,#0x30]        ; 0x10000|LUT id
```

分支槽位：`0xBD0→id0(默认), 0xBE8→id1, 0xC00→id2, 0xC18→id3, 0xC30→id4,
0xC48→id5, 0xC60→id6, 0xC78→id7, 0xC90→id8, 0xCA8→id9, 0xCC0→id10, 0xCD8→id11`。
style→id 见 `section.md §4.3`；**7/15→id7** 与 CC0 的 `(id&~8)==7` 一致。

### 4.3 LUT 名称串（file 0x1E8F918..0x1E8F978）

```
L.CLASN | L.MONOD | L.MONOS | L.MONO | CINED2 | CINEV2 | 709LIKE |
709 | 2100HLGFULL | 2100L | 2100
```

位于 `pq_nand_3dlut.c` / `LUT_3D_SIZE` / `DOMAIN_MIN/MAX`（.cube 解析）模块内。
数量 11，加上 PhotoStyle 名称串 **VLOG**（file 0x1D33940）正好 12（◇）。
**无 12 项 {id,name} 绑定表**，因此 id→名称排序为 ○；仅 id7=V-Log 有直证。

---

## 5. 未决项（与 section.md §5 对应）

1. `ctx+0x224`（CC0 混合因子）语义未定：0x100→纯 A，0x200→纯 B(B=0)；
2. `ctx+0xa74` 的 6/7 写入点未定位；V-Log/HLG 模式命名属 ◇；
3. PhotoStyle enum（名称表）↔ DB 紧凑索引 的转换表未找到；
4. 20 style → gamma id9..16 的一一映射未解（动态计算）；
5. LUT id→名称排序未证；
6. style 记录中 4×(12×9) 单位阵表的用途未定；
7. CC0 输出影子块的具体寄存器名未定。

---

## 6. 复现

### 6.1 关键一次性检查

```powershell
$py = ".venv\Scripts\python.exe"

# (a) CC0 布局：style 0 的 24 个 s16
& $py -c "import struct;b=open(r'work\compress_pr_app.bin','rb').read();r=0x1D13800;print(struct.unpack_from('<9h',b,r+2));print(struct.unpack_from('<9h',b,r+0x14));print(struct.unpack_from('<3h',b,r+0x26));print(struct.unpack_from('<3h',b,r+0x2c))"

# (b) 20 条 style 逐块比对（打印 +0x32 等）
& $py -c "import struct;b=open(r'work\compress_pr_app.bin','rb').read();S=0x1D13800;ST=0x424;[print(i,struct.unpack_from('<9h',b,S+i*ST+0x32),struct.unpack_from('<4H',b,S+i*ST+0x44)) for i in range(20)]"

# (c) R2Y selector 反汇编（CC0 段）
& $py -c "from capstone import *;b=open(r'work\compress_pr_app.bin','rb').read();md=Cs(CS_ARCH_ARM64,CS_MODE_ARM);[print('0x%X %s %s'%(i.address,i.mnemonic,i.op_str)) for i in md.disasm(b[0x823DF0:0x823DF0+0x280],0x11D259DF0)]"

# (d) 混合权重 helper
& $py -c "from capstone import *;b=open(r'work\compress_pr_app.bin','rb').read();md=Cs(CS_ARCH_ARM64,CS_MODE_ARM);[print('0x%X %s %s'%(i.address,i.mnemonic,i.op_str)) for i in md.disasm(b[0x82CE50:0x82CEC0],0x11D262E50)]"

# (e) LUT 指针表
& $py -c "import struct;b=open(r'work\compress_pr_app.bin','rb').read();print([hex(x) for x in struct.unpack_from('<36Q',b,0x827BD0)])"

# (f) LUT 分发（style->id）
& $py -c "from capstone import *;b=open(r'work\compress_pr_app.bin','rb').read();md=Cs(CS_ARCH_ARM64,CS_MODE_ARM);[print('0x%X %s %s'%(i.address,i.mnemonic,i.op_str)) for i in md.disasm(b[0x82D7A0:0x82DA00],0x11D25D7A0)]"

# (g) 126 条 gamma 记录 Ymax 直方图
& $py -c "import struct,collections;b=open(r'work\compress_pr_app.bin','rb').read();print(collections.Counter(max(struct.unpack_from('<49H',b,0x1D0D1A0+i*0xD0+0x6E)) for i in range(126)))"

# (h) 18 项 gamma-set 映射
& $py -c "import struct;b=open(r'work\compress_pr_app.bin','rb').read();print(struct.unpack_from('<18I',b,0x1D0B5D0))"

# (i) PhotoStyle 名称/枚举表
& $py -c "import struct;b=open(r'work\compress_pr_app.bin','rb').read();S=0x1D33760;CB=0x11CA36000;[print(struct.unpack_from('<I',b,S+i*16)[0], b[struct.unpack_from('<Q',b,S+i*16+8)[0]-CB:][:12].split(b'\x00')[0]) for i in range(20)]"
```

### 6.2 方法论注意

- 反汇编起始 VA 必须 `0x1_1CA36000 + file`；把 file 直接当 VA（或少写一个 `1_`）
  会得到 `off` 为负、解码为空的假象。本次踩过一次，已在 §2.3 用原始 word 复核。
- `LDRH/LDRSH` 的 imm12 是**半字缩放**（imm12×2）；`LDR` 是 imm12×8。
  直接按字节比 imm12 会漏掉/多算（本次两次扫描失败的原因）。
- 地址口径中的 `0x1_` 前缀是 36 位地址高 4 bit，不是分隔符；写 CSV 时保留。

---

## 7. 更正汇总（本轮新增）

| 项 | 旧 | 新（本轮） |
|---|---|---|
| CC0 输入系数个数 | 12 个 s16（4×3） | **24 个 s16（9+9+3+3）**；输出 12 个 s16 |
| 77/150/29 | CC0 12 系数 × CCYC 乘加 | **硬编码立即数**，写参数块 +0x24..+0x26；与 CC0 无关 |
| CC0 混合 | 未述 | **双系数 Q31 混合**（ctx+0x224→(2³¹−q,q)）+ eep 逐台校准 |
| V-Log style id | 7/15 | 7/15（新增 `(id&~8)==7` 与 LUT 分发直证） |
| CT-007 映射 | 「可能 style→gamma index」 | 动态 index(0..17)→**描述符 id 9..16**（+18 invalid），写 ctx+0xa74 |
| 3D LUT id | 12 组 | **style→LUT id 完整分发表**；V-Log=id7；11 个名称串+1 候选 |

---

## 8. 合规

- 无密钥本体、无机身序列号、无公网 IP/口令、无 S9 展开内容。
- 全部产物留在本地；未上传、未发布。
- 未修改 `master_rows.csv`、`work/unpacked/`、`analysis/comps/` 等既有文件；
  仅新增本任务约定的 3 个产物。
- **未接触相机，未启动/连接模拟器**（纯静态，只读 dump）。
