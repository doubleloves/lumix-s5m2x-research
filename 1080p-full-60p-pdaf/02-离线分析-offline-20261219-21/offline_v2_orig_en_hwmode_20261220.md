# v2 映射补洞：orig_en 取位 与 hw_mode=19 独立复核（2026-12-20）

> 只读离线；未连相机 / 未跑 QEMU / 未改任何镜像；只写本文件。
> 基线：S5M2X V2.7 `work/v11v27/apps/v27_app.bin`（base `0x1_1CA36000`）；S5M2 V3.7 `work/emus5m2x/app_v37.bin`（base `0x11CA36000`）；S9 V2.1 `work/s9unpack/compress_pr.app.bin`（base `0x11C336000`）。
> 记号：**◆** 本轮直读/复算；**◇** 强推（沿用既有报告或语义命名）；**○** 未证；**✗** 已否。v27 地址 `0x1_1D…` 省略高位下划线即 `0x11D…`（同一地址）。

## 0. 结论速览

| # | 结论 | 标 |
|---|---|---|
| 1 | **`orig_en` 就是 ROI 请求结构 `+0x4` 的 u32 是否非 0**；S9 的 select 是 `0x12 + (u32[x0+4] != 0)`，门是 `u32[x0+8] == 0x1a`（S9 hw_mode 26） | **◆** |
| 2 | S9 该 select 在 `0x11CA9A8C4..0x11CA9A8D0`（`cmp w4,#0; cset w4,ne; add w4,w4,#0x12; strh w4,[x1,#2]`）；**v37/v27 对应 handler 没有这个分支**，只无条件 `strh [x0+4]` | **◆** |
| 3 | ROI 请求结构实际是 **5×u32 = 20 B**（`[sp+0x5c..0x6c]`，不是 v2 映射稿写的 “6×u32 / 24 B”）。布局：`+0=0, +4=orig_en, +8=hw_mode, +0xc=0, +0x10=ROI起点(u16), +0x12=ROI半高(u16)` | **◆** |
| 4 | **SDM18 → hw_mode 19 → `0x1E7EFDC0` 本轮在 v27 代码内闭合**：SDM id 18 经查表返回 19（`w21`），写入 ROI 请求 `+8`；`ims_set_mode` 的 idx19 → 槽 `0x1D1731C8` → **0x1E7EFDC0（count=181, ptr=0x1E7EEBC0）** | **◆**（hw_mode↔descriptor）／**◇**（desc[11] ↔ SDM18，沿用既有） |
| 5 | `cmp w0,#0x19; b.ls` 是 **hw_mode∈[0,25] 的越界守卫**，不是“等于 19”的枚举；26 项 s16 跳表在 `0x1E7ED3C0`（槽 `0x1D173160` 存指针）；`>25` 置 `cur_hw_mode=0xFFFF` | **◆** |
| 6 | S9 hw_mode 26 只由 **SDM24** 查表得到（唯一）；v27 hw_mode 19 由 **SDM7 与 SDM18** 都得到（表项 7、18 → 同一 `mov w0,#0x13`）。但 `tg_ims_ctrl` 的 SDM switch 不处理 SDM7，**这条调用路径上 19 实际只来自 SDM18**（如别处也用 req+8==19 调该 handler 需注意） | **◆** |
| 7 | 可选第 3 项：S9 描述符数组 idx 9..23 中，除 idx20（hw26 186 项）外 **10 个清理 reg 的值全部逐项等于 v2 的恢复值**；idx19（140 项）更以这 10 对 `(reg,val)` 原样开头 | **◆** |
| 8 | 谁直接调用 `ims_set_mode`：app 内 **无 `bl`、无 8 B 字面量指针** → 间接调用，本轮未追到首个 caller（不阻塞） | **○** |

## 1. orig_en：S9 的 select 已定位（◆）

S9 `ims_set_roi` handler = `0x11CA9A810`（唯一调用点 `0x11CCC3B40` 直接 `bl` 到此）。关键片段（逐字反汇编）：

```
11CA9A840  ldr   w4, [x0, #8]          ; 040840b9   w4 = request[+8]
11CA9A844  cmp   w4, #0x1a             ; 9f680071
11CA9A848  ldr   w4, [x0, #4]          ; 040440b9   w4 = request[+4]  (orig_en)
11CA9A84C  b.eq  11CA9A8C4             ; c0030054   若 [+8]==26 → select
11CA9A850  strh  w4, [x1, #2]          ; 24040079   一般模式：原样写 [+4]
...
11CA9A8C4  cmp   w4, #0                ; 9f000071   ← 只有 [+8]==0x1a 才来
11CA9A8C8  cset  w4, ne                ; e4079f1a   w4 = (orig_en != 0)
11CA9A8CC  add   w4, w4, #0x12         ; 84480011   w4 = 0x12 / 0x13
11CA9A8D0  strh  w4, [x1, #2]          ; 24040079
11CA9A8D4  b     11CA9A854             ; e0ffff17   继续写 ROI 窗口/提交
```

- `x1`（写缓冲）来自 `ldr x1,[x3,#0x8f0]` = 字面量 `0x11CA9A8F0` → **`0x10FA5C8D0`**（S9；`0x11CA9A8F8` → handler 缓存 `0x10FA5CBA0`）。`strh [x1,#2]` 就是 v2 所说的 “reg 0x0003 的值”；**“0x0003” 这个 reg 编号沿用 v2，本轮未能在静态文件内再独立读出该 RAM 缓冲的头部 2 B（◇）**，但 `0x13/0x12` 的 select 指令本身是 **◆**。
- 条件字段 `+8` 是什么：`tg_ims_ctrl` 把 `w21` 存进请求 `+8`（S9 `0x11CCC3AF0` 调前 `stp w21,wzr,[x0,#8]`、`0x11CCC3B58` 调后恢复；v27 对应 `0x1D3B1430`、`0x1D3B1498`）。下文 §2 证 `w21` 就是按 SDM id 查出的 **hw_mode**。S9 里 `hw_mode 26` 仅 SDM24 → 与 `0x1a` 完全对上。
- **结论**：`orig_en = u32[x0+0x4] != 0`；在 hw_mode==19 时 `val = 0x12 + (u32[x0+4] != 0)`。
- **实际常用取值**：此 `tg_ims_ctrl` 路径在调 handler 前刚把模板 `d0=0x0000000100000000` 存回 `[x0]`，故 `u32[x0+4]` 实测恒 =1 → 正常走 `0x13`。`0x12` 只在外部把 `[x0+4]` 改成 0 的负向测试里出现（v2 Unicorn 的 orig_en=0 分支）；不要把它当真实路径常态。

### v37 / v27：同一 handler 没有 select（◆）

- v37：入口 `0x11D15EBF0` 为 `b 0x11D15F3E0`；handler `0x11D15F3E0` 在 `0x11D15F41C..F420` 只是
  `ldr w2,[x19,#4]; strh w2,[x1,#2]`（`[x19,#0x10]/[#0x12]` 写 ROI 窗口，之后 `bl 0x11D15EF30` 提交）。
- v27：入口 `0x11D171CA0` 为 `b 0x11D172490`；handler `0x11D172490` 的 `0x11D1724CC..4D0` 同样是 `ldr w2,[x19,#4]; strh w2,[x1,#2]`，之后 `bl 0x1D171FE0` 提交（payload `0x10FA557A8`，cache `0x10FA55A50`）。
- 两者 **都没有** `cmp [x0+8],#0x1a`，也 **没有** `cset/add #0x12`：这个 0x13/0x12 select 是 S9 专属（只在 S9 的 hw_mode26 路径存在）。⇒ v2 说“1:1 复刻 S9 逻辑”成立；但 v27 的 `cmp #0x19` 是另一码事（见 §2），不能当它的门。

### ROI 请求结构布局 / 缓存（◆；对 v2 稿 “6×u32” 的更正）

v27 调用点 `0x1D3B1458..0x1D3B1480`（v37 `0x11D3A2A38..0x11D3A2A60`；S9 `0x11CCC3B18..0x11CCC3B40`）：

```
x0 = *(u64*)0x1D3B1610                  ; = 0x10FA66978  (v37: *0x11D3A2BF0 = 0x10FA661C8; S9: *0x11CCC3D28 = 0x10FA6D8E8)
[sp+0x5c]=[x0+0x00]  [sp+0x60]=[x0+0x04]  [sp+0x64]=[x0+0x08]
ldp w1,w0,[x0,#0xc]; stp w1,w0,[sp,#0x68]  ; 共 5 个 u32 → 0x5c,0x60,0x64,0x68,0x6c，20 B
add x0,sp,#0x5c ; bl ims_set_roi
```

| 偏移 | 类型 | 本轮实测（v27/SDM18 路径） | 含义 |
|---|---|---|---|
| `+0x00` | u32 | 0 | 模板 `d0 = 0x1_00000000` 的低字 |
| **`+0x04`** | u32 | **1** | **orig_en**（`0x12 + (≠0)` 的输入） |
| **`+0x08`** | u32 | **19**（`w21`） | **hw_mode**（S9 对应 26=`0x1a`） |
| `+0x0c` | u32 | 0 | — |
| `+0x10` | u16 | `0x16d→0x177` | ROI 起点 `w20`（4 B 补丁处） |
| `+0x12` | u16 | `0x238` (=568) | `w19 = [sdmentry+0x40]>>1` |

- 模板：`ldr d0,[0x1D3B1620]` = `0x1_00000000`，`str d0,[x0]` ⇒ `+0=0,+4=1`；`stp w21,wzr,[x0,#8]` ⇒ `+8=w21`；`strh w20,[x0,#0x10]; strh w19,[x0,#0x12]`。**在这条 `tg_ims_ctrl` 路径上 orig_en 恒为 1**（模板值），不是可调设置；v2 Unicorn 的 “orig_en=0/1” 应是把 `[x0+4]` 改成 0 做的负向测试。
- **“6×u32 拷到 [sp+0x5c..0x74]” ✗**：实为 5×u32（20 B，到 `0x6c`；最后 u32 内是 `+0x10/+0x12` 两个 u16）。v2 的 24 B 说法多算 1 个 word，不影响取位。
- 两个易混缓存：**请求源** `0x10FA66978`（v37 `0x10FA661C8`，S9 `0x10FA6D8E8`，即 `*(u64*)0x1D3B1610`）；**handler 回写缓存** `0x10FA55A50`（v37 `0x10FA552B0`，S9 `0x10FA5CBA0`）。v2 提的 “0x10FA552B0 缓存” 是后者。caveC 只要**读** `[x0+4]`、不改 x0，两个缓存都不受污染。

### 给 caveC 的精确写法（在此 hook 点：`0x1_1D3B1480`，x0=`sp+0x5c`）

```asm
ldr  w8, [x0, #8]          ; hw_mode
cmp  w8, #0x13              ; ==19 ?
b.ne .pass
ldr  w8, [x0, #4]          ; orig_en (u32)
cmp  w8, #0
cset w8, ne
add  w8, w8, #0x12          ; 0x13 if orig_en!=0 else 0x12
;   → 用 w8 做 S9 同款 payload[+2] 的 0x0003 值（配合同一 payload 的 +0x10/+0x12 ROI 窗口）
.pass:
; ... 原文调用原 ims_set_roi（x0 不动）
```

> 注意：**不能改 x0+4**（v2 的 `req[+4] 未被污染` 判据就是它）；`+0x8` 的 19 只在 SDM18 这条 tg_ims_ctrl 路径可靠（见 §2 的 SDM7 例外）。

## 2. hw_mode=19 独立复核（◆ 已能闭合到 SPI 描述符）

### 2.1 数据流：SDM18 → lookup → 19 → req+8 → ims_set_roi

`tg_ims_ctrl`（v27 `0x1D3B1350`，`x19`=ctx；`w0=ldr [x19,#0x14]` 是 SDM id）：

- `0x1D3B138C: ldr w0,[x19,#0x14]` → switch 的 **case 0x12 (18)** 在 `0x1D3B1538..0x1D3B155C`：`w20=0x16d`、`w19=[sdmentry+0x40]>>1`，再 `b 0x1D3B1408`。
- `w21` 在 `0x1D3B1394: ldr w21,[sp,#0x3c]`，来自前面的 `0x1D3B1368: bl 0x1D3B0470`（`w0=[x19,#0x14]=SDM id`）。
- `0x1D3B0470` 的 24-byte 表（`[0x1D3B0540]` → **`0x1EAF0DC8`**；`ldrb w0,[x2,w0]; adr+add → br`）逐 id 返回 w0：
  - **entry 18 的表字节 = 0x1a → `0x1D3B0504: mov w0,#0x13`（19）**；entry 7 也 → 同址（19）。
  - （v37 对等：`0x11D3A1A50`、表 `0x11EAD1158`，字节逐项相同：entry 18/7 → 0x13。）
  - S9 对等：`0x11CCC2C30`、表 `0x11E3E91E0`，**entry 24 = 0x03 → `0x11CCC2C68: mov w0,#0x1a`（26，唯一）**；其它 entry 无 0x1a。⇒ S9 的 `cmp [+8],#0x1a` 正好只命中 SDM24（S9 的 “#19”）。
  - 结论：`w21` = **hw_mode**；v27 对 SDM18 给 19，S9 对 SDM24 给 26。**SDM18↔19 与 SDM24↔26 结构镜像**（◆）。
- `0x1D3B1428..0x1D3B1430`：`ldrh/strh w20..` 写 `+0x10/+0x12`；`str d0` 写模板（+4=1）；**`stp w21,wzr,[x0,#8]`** 写 hw_mode；随即 `add x0,sp,#0x5c; bl 0x1D171CA0`（`0x1D3B1480`，即 §1 的 ims_set_roi）。
- ⚠ **19 不是 SDM18 独有**：lookup entry 7 也返回 19（`0x1D3B0504`）。只是本 `tg_ims_ctrl` 的 SDM switch **没有 case 7**（只处理 0xb,0xc,0xd,0xe,0xf,0x10,0x11,0x12,0x13,0x15,0x16）。若别处另有 `req+8==19` 的 ROI 调用，洞会同样触发——建议 caveC 若想更稳可再加一层“SDM18”判据（但现 hook 点只有 req；req+8==19 即 v2 的方案）。

### 2.2 `ims_set_mode` 入口 与 26 项跳表（位置、边界、全部目标）

v27 `ims_set_mode` = **`0x1D172BD0`**。x0 参数结构（本轮读到）：
- `[x0]`=u32 **new hw_mode**（`0x1D172C00: ldr w3,[x0]; 0x1D172C04: str w3,[x2]`，`x2=[0x1D173130]` ⇒ **当前 hw_mode = `*(u32*)*[0x1D173130]`**）；
- `[x0+4]`=u8 **sync/queue 路由**（0→0x1D171FE0 队列；非 0→0x1D172A20 同步；三个前置写路径同）；
- `[x0+5]`=u8 计数器增量门（`cbnz` 跳过计数）；
- x1=flush 参数，尾段 `0x1D172D08: mov x0,x20; bl 0x1D172B00`（=v37 `0x11D15FC5C`）。

**是越界守卫，不是枚举**：
```
1D172C80: ldr  w0,[x19]        ; hw_mode
1D172C84: cmp  w0,#0x19        ; ≤25 ?
1D172C88: b.ls 1D172CF0        ; 是 → 跳表
1D172C8C: ... w21=2; [*0x1D173130]=0xFFFF  ; >25 → 非法
1D172CF0: ldr x1,[0x1D173160]  ; → 0x1E7ED3C0（26×s16，既有报告称 preset 52B）
1D172CF8: ldrh w0,[x1,w0,uxtw#1]
1D172CFC: adr  x1,0x1D172D08
1D172D00: add  x0,x1,w0,sxth#2
1D172D04: br   x0
```
跳表地址/内容（已解码）：`[0x1D173160]=0x1E7ED3C0`；26×int16 offsets、基准 `0x1D172D08`：

| idx | off | target | idx | off | target | idx | off | target |
|---:|---:|---|---:|---:|---|---:|---:|---|
| 0 | 0x8b | 0x1D172F34 | 9 | 0xba | 0x1D172FF0 | 18 | 0x3d | 0x1D172DFC |
| 1 | 0x84 | 0x1D172F18 | 10 | 0x77 | 0x1D172EE4 | **19** | **0x36** | **0x1D172DE0** |
| 2 | 0x7d | 0x1D172EFC | 11 | 0xa6 | 0x1D172FA0 | 20 | 0x2f | 0x1D172DC4 |
| 3 | 0xa0 | 0x1D172F88 | 12 | 0x63 | 0x1D172E94 | 21 | 0x29 | 0x1D172DAC |
| 4 | 0x99 | 0x1D172F6C | 13 | 0x5c | 0x1D172E78 | 22 | 0x23 | 0x1D172D94 |
| 5 | 0x70 | 0x1D172EC8 | 14 | 0x56 | 0x1D172E60 | 23 | 0x1d | 0x1D172D7C |
| 6 | 0x69 | 0x1D172EAC | 15 | 0x49 | 0x1D172E2C | 24 | 0x17 | 0x1D172D64 |
| 7 | 0xb3 | 0x1D172FD4 | 16 | 0x43 | 0x1D172E14 | 25 | 0x92 | 0x1D172F50 |
| 8 | 0xac | 0x1D172FB8 | 17 | 0x50 | 0x1D172E48 | | | |

### 2.3 **idx 19 → `0x1E7EFDC0`**（本轮新增的 ◆ 一锤）

`0x1D172DE0`（sync 路径，`[x19+4]!=0`）/ `0x1D1730AC`（queue 路径，`[x19+4]==0`）都做：

```
ldr x0, [0x1D1731C8]     ; = 0x1E7EFDC0
bl  0x1D172A20           ; sync (或 0x1D171FE0 queue)
orr w21, w21, w0
```

`[0x1D1731C8] = 0x1E7EFDC0`，其内容 = **`{u32 count=181 (0xb5), u32 pad=0, u64 ptr=0x1E7EEBC0}`** —— 正是外报 Part 3 说的 “hw_mode=19 的 SPI 描述符 `{181 项, …}`”。**之前只有外报证据，现在 v27 自己的 `ims_set_mode` 跳表 idx19→槽 0x1D1731C8→0x1E7EFDC0 直接对上（◆）**。

**仍未独立证的一环（◇ 沿用）**：`SDM18 = desc[11]` 的 body/40 B desc 映射（`SDM 表 file 0x20C4320` id18 → body `0x1EAF9960`；body 数组 index11 = desc[11]；既有报告已复算）。本轮只证实 “SDM18 → hw_mode19 → SPI 描述符 0x1E7EFDC0”。
**eSM42** 侧：`T0[42] = 18`（直接读 v27 file `0x209E8B8`，`VA 0x1EAD48B8`，◆）；“eSM42→T0[42]→SDM18” 的运行时关联沿用既有 `30p_vs_60p` 报告（◇）。⇒ 若 eSM42 行活跃，即 eSM42 → SDM18 → hw_mode19 → 0x1E7EFDC0（整链）。
**caller**：v27 app 全文无 `bl 0x1D172BD0`、无该地址的 8B 字面量（扫了全部 `bl` 编码 + qword），说明是间接调用/指针表；本轮没追到首个 caller，也不影响上面数据流（○，不阻塞）。

## 3. 可选：S9 清理 reg 恢复值复核（◆）

S9 有与 v27 同构的 32 项 SPI 描述符数组：**file `0x1DB3398`（VA `0x11E0E9398`）**（32×(u32 count,u32 pad,u64 ptr)），`idx 20`→count **186**、ptr `0x11E0E8700`（=file `0x1DB2700`，与既有映射报告的 hw26 186 项完全对上）；`idx 19`→count 140、ptr `0x11E0E84D0`（file `0x1DB24D0`，开头 40 B 就是 10 对清理值）。
对 `idx 9..23` 全部 15 张表查 10 个 reg（`0x12,0x26,0x2a,0x3c,0x4b,0x4c,0x4e,0x4f,0x50,0xb8`）：

| 组 | 10 个值 |
|---|---|
| **idx 9..18、19、21、22、23**（14 张） | **`00 02 02 00 d6 00 d6 00 34 03`**（全部一致，= v2 恢复值） |
| **idx 20（hw26, 186 项）** | `33 07 00 01 f6 01 f6 01 2c 15`（= v2 的进入值） |

→ v2 的 10 项恢复值不是猜的：S9 的 9..23 群里除 hw26 那 1 张外，14 张逐项一致；idx19 一条 140 项表更直接以这 10 对开头。**○→◆**（对 “S9 同组默认值” 的取值）。仍未独立验的是 S5 全模式 0 重叠（沿用映射报告全表扫）。

## 4. 一页结论 / 给 caveC

- **caveC 读 `u32 [x0+0x4]`**（x0 = `sp+0x5c`；hook 在 `0x1_1D3B1480` 进入时）。`sel = 0x12 + (u32[x0+4] != 0)`，即 `ok=0x13 : no=0x12`；与 S9 `0x11CA9A8C4..D0` 同式。门：S9 `[x0+8]==0x1a`；v27 对应 `[x0+8]==0x13`（19）。不要改 x0，尤其 `+4`。
- `[x0+8]` 的值在 SDM18 的 `tg_ims_ctrl` 路径上由 `0x1D3B0470`（SDM lookup）→19 提供；`[x0+0x10]`=ROI起点（已被 4B 补丁改 0x177）、`[x0+0x12]`=0x238。`[x0+0]`、`[x0+0xc]` 为 0。
- `hw_mode=19↔0x1E7EFDC0` 已 **◆**（`ims_set_mode` idx19 → 槽 `0x1D1731C8`）。`desc[11]↔SDM18` 仍是 **◇**（沿用既有 body/desc map）。exact `SDM18→w21=19` 是 **◆**；注意 v27 lookup 里 SDM7 也返回 19，但本路径不处理 SDM7。
- `cmp w0,#0x19` = “0..25 合法”的边界守卫（26 项），**不是** 19 枚举；`>25` → cur_hw_mode=0xFFFF。跳表 `0x1E7ED3C0`，idx19 → `0x1D172DE0`。
- 更正：ROI 请求是 **5×u32 (20 B)**，不是 6×u32 (24 B)。字段 `+4` 即 orig_en；`+8` 是 hw_mode。

## 5. 复现（只读）

```python
# VA→file: v27 base 0x1_1CA36000 / v37 0x11CA36000 / S9 0x11C336000
# 关键读数
S9 0x11ca9a840..8d4   : ldr w4,[x0,#8]; cmp #0x1a; ldr w4,[x0,#4]; b.eq; cset/add 0x12; strh [x1,#2]
v37 0x11d15f41c..420  : ldr w2,[x19,#4]; strh w2,[x1,#2]   # 无 select
v27 0x11d1724cc..4d0  : ldr w2,[x19,#4]; strh w2,[x1,#2]   # 无 select
v27 0x11d3b1428..1480 : 5×u32 copy to sp+0x5c; add x0,sp,#0x5c; bl 0x1d171ca0
v27 0x11d3b0470 : SDM id lookup；表 [0x11d3b0540]=0x11eaf0dc8；entry18→0x1d3b0504(mov w0,#0x13)
v27 0x11d172c84 : cmp w0,#0x19 → 0x11d172cf0; [0x11d173160]=0x11e7ed3c0; idx19→0x11d172de0
v27 0x11d1731c8 ,0x11e7efdc0 ,0x11e7eebc0 : 0x1e7efdc0={181,0x1e7eebc0}
S9 file 0x1db3398 (VA 0x11e0e9398) idx20 : count186 ptr 0x11e0e8700;  idx9..23 10-reg 值见 §3
```
（数据文件：v27 `work/v11v27/apps/v27_app.bin`；v37 `work/emus5m2x/app_v37.bin`；S9 `work/s9unpack/compress_pr.app.bin`）
