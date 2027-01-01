# 663 · P-A'2a Unicorn 原型 + P-A'2b 设计（2026-12-13）

> **未安装、未验证；纯离线，未连相机、未写设备、未生成安装包/desc/stage。**
> 产物 `work/s9port/probe/pa2a_sim/`（2a 原型/证据/测试 + 2b 仅设计）。
>
> ## 勘误（v2，2026-12-13）
> **原位图语义作废**：eSM 不是位图，而是 **drive+0x1C 的 u32 值**（如 22/26/42/46）。
> 原实现读 64-bit 后 `tst bits{22,26,42,46}` 会漏掉 42/46（值 >31 且非位），与原语义不符。
> v2 改为：`w10=[drive+0x1C]`，`cmp w10,#22/26/42/46` 级联，命中置 `request[0]=1`；不读高32。
> 新 cave 76B，sha256 `03483377b9585dc1fb2fe5f67e56eddd61dbbf9690afaeee27d8a17662993382`；
> 原 68B sha `6d8ed247…` 作废。

## 一、证据（0x840300 契约 / x0/x28 / 0x89F2A0 入口）

| 地址 | 字/字节 | 含义 |
|---|---|---|
| 0x8402F0 | 0xA9BB53F3 | 函数入口 stp x19,x20,[sp,#-0x50]! |
| 0x8402F8 | 0xAA0003F4 | mov x20,x0 ⇒ **x0=arg0=request** |
| 0x8402FC | 0xAA0103F6 | mov x22,x1（arg1） |
| **0x840300** | **0x94017BE8**（LE e87b0194） | **bl 0x89F2A0**（hook 点） |
| 0x840304 | 0xAA0003F3 | mov x19,x0（dispatcher 返回值） |
| 0x840308 | 0x39400280 | ldrb w0,[x20] ⇒ [request] 是首字节 flag |
| 0x84034C | 0x91020282 | add x2,x20,#0x80（request+0x80） |
| 0x89F2A0 | 0xD282F210 | dispatcher 入口 mov x16,#0x1790；sub sp,sp,x16 |
| 0x89F2BC | 0xAA0003FC | **mov x28,x0 ⇒ dispatcher 内 x28=request** |
| 0x89F354/0x89F360 | 0xF9401380 | ldr x0,[x28,#0x20] ⇒ request+0x20=drive_info |
| 0x83CCF0 | 0xB9400422 | helper ldr w1,[x0,#0x1c] ⇒ drive_info+0x1C 为 eSM 相关字 |
| 0x89F2C0-0x89F2C8 | — | x2=0x1638/w1=0/x0=sp+0x158 做 memset，不消费调用者 x1/x2 |

结论：**hook 点 x0=request；dispatcher 内 x28=request（同一对象）；0x89F2A0 入口契约=x0=request
（→x28），memset 前不消费 x1/x2；尾跳须保留 x0=request（x1/x2 按调用约定保留）。**
eSM：dispatcher 把 [request+0x20] 作为 drive_info 传给 0x83ECB0，下游 helper `ldr w1,[x0,#0x1c]`
证明 drive+0x1C 是 eSM 相关 **u32 值**，与 v2 equality 语义一致；不再按 64-bit 位图处理。

## 二、2a cave（测试用，无安装地址）

源 `cave_2a.s`，二进制 `cave_2a.bin`（**v2：76B，sha256 `03483377b9585dc1…`**），反汇编
`cave_2a.disasm.txt`。逻辑（v2）：
`x0=request` → `cbz x0`；`x9=[x0+0x20]`（cbz）；`w10=[x9+0x1C]`（**eSM u32 值**）；
`cmp w10,#22/26/42/46` 级联（b.eq）；命中 `mov w12,#1; strb w12,[x0]`（request[0]=1）；否则不动；
末尾 `movz/movk x16=0x1_1D2D52A0`、`br x16`（尾跳 dispatcher）。**不读 drive+0x20 高32。**x0/x1/x2 不动；scratch x9/x10/x13/x14/x16（x16=IP0，dispatcher
首条覆盖）。**未指定实际安装 cave 地址；无 desc/stage/安装包。**

## 三、Unicorn 原型结果

mock request=0x40000000、drive=0x40001000，**eSM 值 0..63 全扫**：仅 i∈{22,26,42,46} 置
request[0]=1，其余保持哨兵 0x77；写面仅命中时写 req[0] 1B；**mock [drive+0x20] 填垃圾值验证高32
不参与**；读面仅 request+0x20 与 drive+0x1C；尾跳 PC=0x1_1D2D52A0；x0/x1/x2 保全（x16=target）；
x0=null / [x0+0x20]=null 不 deref 不崩；无越界 fault。**6 项 PASS/0 FAIL**。

## 四、2b 设计（仅伪代码，不实现）

hook file **0x89F824**（原 `b71d0094`，word 0x94001DB7 = `bl 0x8A6F00`；位于 dispatcher
0x89F2A0 内 ⇒ x28=request，x24/x19 为 dispatcher 现场）。原流程：
`0x89F820 ldr x0,[x19,#0x418]` → `0x89F824 bl 0x8A6F00` → `0x89F828 ldr x1,[x24,#0x450]` →
`0x89F82C strb w0,[x1]`（**EEP/PAS 标志写**）→ `0x89F830 ldrb w0,[sp,#0x188]`（ctx+0x30）→
`0x89F834 cbz w0, 0x1D2D5D00`（skip）→ run `0x89F838 mov w0,#1; strb w0,[sp,#0x18a]`。
2b cave（字节级伪代码）：
```
// 入口 0x89F824（x28=request）
// ① 复刻 PAS 查询：原 bl 0x8A6F00（file 0x8A6F00 / VA 0x1_1D2DCF00）
//    需保存/恢复 x30；调用后 w0=结果
// ② 复刻 EEP/PAS 写：
//    ldr x1,[x24,#0x450]     ; 0x89F828
//    strb w0,[x1]            ; 0x89F82C（必须逐字节等价）
// ③ 谓词（v2）：x28=request → [x28+0x20]=drive → w10=[drive+0x1C]（eSM u32 值）
//    cmp w10,#22/26/42/46 级联
//    b.eq run
//    b skip
// run:  b 0x1D2D5838          ; 0x89F838 mov w0,#1; strb [sp,#0x18a]=1
// skip: b 0x1D2D5D00          ; 0x89FD00
```
关键分支：**eSM 命中 → 0x1D2D5838（run）**，否则 **0x1D2D5D00（skip）**；不落回
0x89F82C/0x830/0x834（0x828/0x82C 已在 cave 复刻）。2b **未实现**。
**风险**：① 从 cave 调 0x8A6F00 需正确 ABI/栈/LR、x19–x28 dispatcher 现场保全；② EEP/PAS 写
[x24+0x450] 是业务副作用，必须字节等价、且查询失败/异常路径要与原逻辑一致；③ 用 eSM **u32 值**替代
ctx+0x30 谓词属语义变更（需 2a/V-D 先验证 eSM 语义）；④ 分支距离受实际 cave 位置限制
（b 仅 ±128MB；0x8A6F00 与 run/skip 均需核对）；⑤ 无条件跳过 ctx30 分支可能影响全模式；
⑥ ring 初始化/后续 EEP 状态依赖未知。**禁止在 V-D/2a 只读确认前安装。**

## 五、限制

仅静态反汇编 + Unicorn 原型；未安装、未验证、未生成安装包；eSM 按 **u32 值 equality**（v2 勘误，
与 helper 静态读 w1 一致）；2b 未实现；未做真机只读；本目录不含可安装产物。
