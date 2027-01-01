# 230 — EL3 读 flash 失败根因分析

> 日期：2026-12-03
> 范围：**纯离线**。对象 = `bootmon_27_full.bin`（S5M2X FW 2.7 EL3 monitor，129,024 B，加载地址 `0x08200000`）；
> 交叉证据 = 外部同 SoC 的 `08400000-08410000.bin` 64 KiB SRAM dump、GH6 已验证 EL3 read-proof（2026-11-30）、
> S5IIX FW 2.7 stage-1/2a/2b stub、以及本机 `work/dumpprep/out/` 里实际生成过的 116 B / 156 B stub 二进制。
>
> 结论强度：栈深度、向量入口、派发器参数、MMU 指令缺失 = **逐条指令确认（◆）**；
> 两个 stub 的缺陷 = **二进制逐条反汇编确认（◆）**；
> 4 s / 11 s 与 flush 循环的对应 = **算术吻合（◆ 量级）**，具体是"循环跑完"还是"中途 watchdog/复位"需要真机再验一次（○）。

---

## ① 一句话结论

**不是栈，不是 MMU，也不是"EL3 的 SP 无效"。**

崩溃来自 read-proof stub 自己，两个独立且都致命的缺陷：

1. **SMC 被吞掉**：116 B stub（报告 223 版）对所有 SMC 直接 `ret`——**每一次** SD DMA 建窗都被跳过；
   156 B stub（报告 224 默认版）只吞**触发它的那次 magic SMC**，其余会透传。
   `0x0820CC2C` 原本是 `bl 0x0820BDBC`（PSCI/SiP 派发器），stub 把这次 SMC 消费掉之后**没有回到派发器**。
   于是 sdd.ko 的 SiP `0x8200C001`（写 `0x140FC0D0`，SD DMA 地址窗）**没有执行**；
   被吞掉的那次 SD DMA 用的是旧地址窗 → 存储栈在几秒内出错/超时 → core 3 上的 USB 跟着断。

2. **156 B stub 的 cache flush 范围算错**：它在调用读函数后恢复了 **SMC 的 x1/x2**（SiP 的入参
   `x1=0x140FC0D0`、`x2=0x80000000`），然后把它们当成"缓冲区/长度"来 flush：

   ```
   0820C4D8  lsl  x11, x1, #9        ; 0x140FC0D0 << 9 = 0x281F81A000
   0820C4DC  mov  x10, x2            ; 0x80000000
   0820C4E0  add  x11, x10, x11      ; end = 0x289F81A000
   0820C4E4  dc   civac, x10         ; 从 0x80000000 开始
   ...
   0820C4F0  b.lo 0x820C4E4
   ```

   循环次数 = `0x281F81A000 / 64 = 2,692,613,760` 次。
   在 1.0–1.2 GHz、每次 2–4 周期下 = **4.5–10.8 秒** —— 正好覆盖实测的 **4 s / 11 s**。
   （如果 `0x80000000` 的 `dc civac` 触发 EL3 abort，则更直接：向量 `+0x200` → `0x08204C94` →
   `0x08204CAC b .` 原地死循环，永不返回。）

上面两条都是**逐条反汇编确认的代码缺陷（◆）**，且与实测现象逐项吻合：
"吞 SMC" → SD 地址窗不更新 → 存储栈在几秒内出错；
"flush 用 SiP 入参" → 2.69e9 次循环 → 4–11 s 卡死。
**NAND 控制器本身在正常拍照时是否可用**是第二层风险（见 ④.3/⑦.E），
要用 ⑥.4 的"上下文版 → 1 扇区 → 8 扇区"顺序单独排除；但它解释不了"计数器 stub 正常、读 stub 崩"这个差异，
因为计数器 stub 根本不碰这些代码路径。

**"EL3 SP 无效"是误判**：同步异常入口 `0x0820CC00` 在跳到 `0x0820CC2C` 之前，自己已经用 SP 做了
**8 次 `stp [sp,#-0x10]!`（共 0x80 B）**。如果 SP 无效，第一条 SMC 就会死在 `0x0820CC00`，
计数器 stub 根本不可能跑 68 次。SP 是好的；**SP 唯一会致命的情况是 stub 改了它却不恢复**（见 ⑤）。

---

## ② 栈深度计算

### 2.1 入口时的 SP 是有效值（先破"SP 无效"）

`0x0820C800` 是 `VBAR_EL3`，`+0x400` = `0x0820CC00`（低 EL·AArch64·同步异常）。入口前 12 条指令：

```
0820CC00  f27bbfa9  stp  x18, x30, [sp, #-0x10]!
0820CC04  f047bfa9  stp  x16, x17, [sp, #-0x10]!
0820CC08  ee3fbfa9  stp  x14, x15, [sp, #-0x10]!
0820CC0C  ec37bfa9  stp  x12, x13, [sp, #-0x10]!
0820CC10  ea2fbfa9  stp  x10, x11, [sp, #-0x10]!
0820CC14  e827bfa9  stp  x8,  x9,  [sp, #-0x10]!
0820CC18  e61fbfa9  stp  x6,  x7,  [sp, #-0x10]!
0820CC1C  e417bfa9  stp  x4,  x5,  [sp, #-0x10]!
0820CC20  ff4403d5  msr  daifclr, #4
0820CC24  a30038d5  mrs  x3, mpidr_el1
0820CC28  63044092  and  x3, x3, #3
0820CC2C  64fcff97  bl   #0x820bdbc        ← 被改成 bl 0x0820C480
```

- 这 8 条 `stp` 已经写了 `0x80` 字节。**能走到 `0x0820CC2C`，就证明 SP_EL3 是可读写的。**
- 每核 SP 在 boot 时从 `0x082002A0` 的字面量装入（`0x08200144–0x08200164`）：

  | 核 | 字面量地址 | SP_EL3 |
  |---:|---|---:|
  | 0 | `0x082002A0` | `0x0840D190` |
  | 1 | `0x082002A8` | `0x0840D590` |
  | 2 | `0x082002B0` | `0x0840D990` |
  | 3 | `0x082002B8` | `0x0840E190` |

- 拍照 SMC 来自 core 3（Linux/sdd.ko），所以**入口 SP = `0x0840E190`**，钩子处 SP = `0x0840E110`。
- `0x0840E190` 在 64 KiB loader SRAM（`0x08400000–0x08410000`）内，是有效可写内存。
  外部 64 KiB dump 里 `0x0840CFDD–0x0840D190`（core 0 栈下方 435 B）是全零，
  `0x0840D190` 以上是 boot 期残留的 staging 数据（不是活栈）。

### 2.2 逐函数栈帧

沿 `0x820A978` 往下，prologue 的 `stp/str [sp,#-N]!` 与 `sub sp,sp,#N` 逐条求和：

| 函数 | 帧 | 关键指令 |
|---|---:|---|
| `0x0820A978` 读包装 | `0x20` | `0820A978 stp x19,x20,[sp,#-0x20]!` + `stp x21,x30,[sp,#0x10]` |
| `0x0820B1F4` 解锁 | `0x00` | 纯 `str`，无栈 |
| `0x0820B20C` 上锁 | `0x00` | 纯 `str`，无栈 |
| `0x08209B44` 传输 | `0x70` | `08209B44 stp x19,x20,[sp,#-0x70]!` |
| `0x0820B158` "cache 操作" | `0x00` | **`mov w0,#0; ret`（空函数）** |
| `0x082078CC` FTL 换算 | `0x00` | 纯算术，无栈 |
| `0x0820AF04` 坏块表查询 | `0x10` | `str x30,[sp,#-0x10]!` |
| `0x082087D4` 页读 | `0x60` | `stp x19,x20,[sp,#-0x60]!` |
| `0x082086A8` 扇区读 | `0x40` | `stp x19,x20,[sp,#-0x40]!` |
| `0x082085F0` 页读（单页） | `0x30` | `stp x19,x20,[sp,#-0x30]!` |
| `0x08207CE4` 低层页读 | `0x70` | `stp x19,x20,[sp,#-0x70]!` |
| `0x08207C04` 状态等待 | `0x40` | `stp x19,x20,[sp,#-0x40]!` |
| `0x08206B84` ops[3] | `0x10` | `str x30,[sp,#-0x10]!` |
| `0x08206894` 组命令 | `0x30` | `str x30,[sp,#-0x30]!` |
| `0x08207358` 写命令描述符 | `0x20` | `stp x19,x30,[sp,#-0x20]!` |
| `0x08206DA8` 提交/轮询 | `0x40` | `stp x19,x20,[sp,#-0x40]!` |
| `0x08207558` 超时判定 | `0x30` | `stp x19,x20,[sp,#-0x30]!` |
| `0x082074D8` 读计时器 | `0x20` | `stp x19,x30,[sp,#-0x20]!` |
| `0x0820C0B8` 计时器换算 | `0x20` | `str x30,[sp,#-0x20]!` |
| `0x082099E4` ECC/坏块修正 | `0x70` | `stp x19,x20,[sp,#-0x70]!` |
| `0x082098C4` ECC 读重试 | `0x70` | `stp x19,x20,[sp,#-0x70]!` |
| `0x08208020` ECC 分析 | `0x50` | `stp x19,x20,[sp,#-0x50]!` |
| `0x08207F3C` 重读 | `0x60` | `stp x19,x20,[sp,#-0x60]!` |

### 2.3 最坏路径（逐帧相加）

工具（`work/smcentry/depth2.py`）递归下降 + 手工补上 ops 表间接调用后，最深一条是：

```
0x0820A978 (+0x20)
 └ 0x08209B44 (+0x70)
    └ 0x082099E4 (+0x70)
       └ 0x082098C4 (+0x70)
          └ 0x082086A8 (+0x40)
             └ 0x082085F0 (+0x30)
                └ 0x08207CE4 (+0x70)
                   └ 0x08207C04 (+0x40)
                      └ 0x0820B0F4 (+0x10)      ; 间接 [0x0840C0B0]
                         └ 0x08206CF0 (+0x30)
                            └ 0x08207474 (+0x10)
                               └ 0x08206DA8 (+0x40)
                                  └ 0x08207528 (+0x20)
                                     └ 0x082074D8 (+0x20)
                                        └ 0x0820C0B8 (+0x20)
                                           └ 0x0820C02C (0)
```

手工求和 = **`0x380`（896 B）**。再加上：

- 向量入口的 `0x80`；
- 读 stub 自己的 10 对 `stp` = `0xA0`（正确 stub 的设计，见 ⑥）；

合计 **`0x80 + 0xA0 + 0x380 = 0x4A0`（1184 B）**。

> 自动工具报 `0x330 + 0x80 = 0x3B0`，因为它对尾调用/间接调用不累加调用者帧；`0x4A0` 是保守上界。

### 2.4 结论：栈不是原因

| SP 设置 | 向下可用空间 | 最坏需求 `0x4A0` | 结果 |
|---|---:|---:|---|
| 不设（core 3 原生 `0x0840E190`） | 到 `0x0840D990`（core 2 栈顶）= `0x800` | `0x4A0` | **够** |
| `0x0840BF00` | `0xF00` | `0x4A0` | **够，3.2 倍余量** |
| `0x08404E00` | `0x100` | `0x4A0` | **不够**，会压到 `0x08404A00` 附近 |
| `0x08404000`（理论） | `0` | — | 立即压穿 |

**`0xF00` 空间不可能溢出。** 所以"设了更大的 SP 反而崩得更快"**不是栈容量问题**。
另外，即使 `0x08404E00` 的 0x100 不够，压下去的是 `0x08404000–0x08404C00` 的 u16 表
（不是 `0x08403FB8` 的驱动状态；驱动状态还低 0xE48 B），也不至于"因为空间小所以更安全/更大反而更危险"。
这两次实验的差异只能从 **SP 是否恢复**、**flush 循环**、**SD 超时**去解释，不能从栈容量解释。

---

## ③ `0x08209B44` 的反汇编分析

### 3.1 函数本身（B 计划"传输"）

```
08209B44  stp  x19, x20, [sp, #-0x70]!     ; 帧 0x70
...
08209B60  lsl  w23, w1, #9                 ; count * 512
08209B6C  adrp x22, #0x840c000             ; 几何表基址
08209B74  bl   0x820b158                   ; ★ 空函数（S5M2X 上不是 cache 操作）
08209B80  bl   0x82078cc                   ; FTL: sector -> page/block/offset
08209B8C  cbz  w1, 0x8209C60               ; 从页内偏移 0 开始
...
08209BB0  bl   0x820af04                   ; 坏块表 -> 物理页号
08209BF0  bl   0x82087d4                   ; ★ 页读
08209C00  bl   0x82099e4                   ; ★ ECC/坏块修正
08209C4C  bl   0x820b158                   ; 再次空函数
08209C5C  ret
```

它是"扇区 → 页 → 读 → ECC → 下一段"的循环，**没有栈以外的大对象**，`sp+0x5C..0x6C` 只是 16 B 的小结构。

### 3.2 真正的硬件路径

`0x82087D4`（页读）→ `0x82085F0`/`0x82086A8`（按扇区拼页）→ `0x8207CE4`（低层页读）：

```
08207CE4  stp  x19, x20, [sp, #-0x70]!
...
08207D7C  adrp x0, #0x840c000
08207D80  ldr  x4, [x0, #0x88]        ; ops[3] = 0x0820B038
08207D94  blr  x4                     ; -> 0x820B038 -> 0x8206B84
08207D9C  add  x0, sp, #0x6c
08207DA0  bl   0x8207c04              ; 状态等待/重试
```

`0x8206B84` → `0x8206894`（把 0x30 B 命令结构建在栈上）→ `0x8207358`：

```
08207358  stp  x19, x30, [sp, #-0x20]!
082073B4  ldr  w1, [x1, #0x10]        ; x1 = 0x084001A8 的交接块
082073D8  orr  w1, w1, w3
082073DC  str  w1, [x0, #4]           ; 命令字
082073E4  ldr  w1, [sp, #0x1c]
082073E8  str  w1, [x0, #8]           ; 长度
0820741C  str  w0, [x2, #0xfe4]       ; ★ 写 0x08403FE4（命令描述符）
08207420  bl   0x8206da8              ; 提交并轮询
```

`0x8206DA8` 把描述符拷到 **NAND 控制器 `0x19800000`** 并轮询：

```
08206DD0  ldr  w0, [x22, #0x120]      ; 0x19800120: 状态
08206DDC  and  w0, w0, #0xff
08206DE0  cmp  w0, #1                  ; 1 = busy
08206DE4  b.ne 0x8206E60               ; 不是 1 -> 完成，返回 0
08206DF4  bl   0x8207558                ; 超时判定（w0=0x1388=5000 ms）
08206DF8  cbnz w0, 0x8206DD0            ; 未超时继续轮询
08206DFC  mov  w0, #-7                  ; 超时
```

**关键数字：`0x8207558` 的超时参数是 `0x1388` = 5000 ms。**
一页命令如果控制器一直报 busy，就烧 5 s；4 KiB = 8 扇区 = 2 页 → **约 10 s**。
这是"4 s / 11 s"的另一个候选解释（见 ⑤.3 的对比）。

### 3.3 驱动内部状态（外部 64 KiB dump 实证）

外部 `08400000-08410000.bin`（fw-2.7，SHA-256 `5936831d…`）里，运行时结构是完整的：

| 地址 | 内容 | 含义 |
|---|---|---|
| `0x08403FB8` | `0x00000001` | 驱动已初始化 |
| `0x08403FC4–0x08403FE0` | 非零 | 几何/配置（页大小、扇区数等） |
| `0x08403FE4–0x08404000` | 非零 | 命令描述符区 |
| `0x0840C03C` | `0x0609FFFF, 0x0003060A, …` | NAND 几何表（`+0xC/+0x10/+0x14/+0x18/+0x1C/+0x20/+0x24` 被读包装/FTL 使用） |
| `0x0840C068` | `0x80, 0x0820AFF0, 0x0820B008, …` | **ops 表**（10 个函数指针，全部指向 `0x0820xxxx`） |
| `0x0840C148` | `0x18004200` | 控制器内部数据缓冲/描述符地址 |
| `0x0840C180` | `0x0D140000` | 计时器基址 |

FTL 是线性的：**flash offset = sector × 512**（几何 256 扇区/块、4 扇区/页、64 页/块）。
所以 `sector=0x400` = flash `0x80000`；`sector=0` = flash `0x0`。

---

## ④ MMU / 硬件访问检查

### 4.1 读路径里没有一条 MMU 指令

对 `0x08206800–0x0820C0FF`（读路径全部函数，含 `0x0820C0B8` 计时器）逐条扫描
`mrs/msr/at/tlbi/dc/ic/sys`：只有计时器函数的 3 条 **DAIF** 操作
（`0x0820C02C mrs x3,daif`、`0x0820C030 msr daifset,#2`、`0x0820C05C msr daif,x3`），
**没有任何 MMU 相关（AT/TLBI/SCTLR/TTBR/TCR/DC/IC）指令**。boot 头也确认了：

```
082000A0  mrs  x0, sctlr_el3
082000A4  and  x0, x0, #0xffffffffffffefff   ; clear I (bit12)
082000A8  and  x0, x0, #0xfffffffffffffffb   ; clear C (bit2)
082000AC  and  x0, x0, #0xfffffffffffffffd   ; clear A (bit1)
082000B0  and  x0, x0, #0xfffffffffffffffe   ; clear M (bit0)
082000B4  msr  sctlr_el3, x0
...
082000C8  mrs  x0, sctlr_el3
082000CC  orr  x0, x0, #0x1000               ; I-cache ON
082000D0  msr  sctlr_el3, x0
```

⇒ **SCTLR_EL3: M=0, C=0, A=0, I=1。MMU 关、D-cache 关、I-cache 开。**
所以所有地址都是物理地址；`0x0820A978`/`0x08209B44` 本来就是给这个环境写的，不存在"需要 MMU 转换的地址"。

### 4.2 MMIO 清单

| 地址 | 谁访问 | 用途 |
|---|---|---|
| `0x19800000` | `0x8206D2C`、`0x8206DA8`、`0x8206EE4`、`0x8206F68`… | NAND 控制器（命令/状态/DMA/ECC） |
| `0x1BA00000` | `0x8207694`、`0x820777C`、`0x8207794`、`0x82077B8` | reset ctrl（NAND 复位/时钟门） |
| `0xD1500000` | `0x820B1F4` / `0x820B20C`（偏移 `+0x20A4`） | misc_top，受保护寄存器的 write-enable key（`0xA000000`/`0xF000000`） |
| `0x0D140000` | 经 `[0x0840C180]` | 计时器（`0x820C02C` 读计数，用于 5 s 超时） |

`0x820B1F4` 不是"互斥锁"：

```
0820B1F4  adrp x0, #0xd150000
0820B1F8  add  x0, x0, #0
0820B1FC  mov  w1, #0xa000000
0820B200  str  w1, [x0, #0x20a4]
0820B204  mov  w0, #0
0820B208  ret
```

它**永远返回 0**，既不读、也不判；`0x820B20C` 只是把 `0xF000000` 写回同一个寄存器。
`0x08207738` 的序列（`0xF000000` → 写 `+0x2000` → `0xA000000`）证明这是**受保护寄存器的解锁/上锁**，
不是跨核互斥。所以"并发"不在这一层被挡住。

### 4.3 需要哪些前置条件

`0x820A978` 能跑通，至少要：

1. `0x08403FB8 == 1`（驱动已 init；外部 dump 里是 1）；
2. `0x0840C03C` 几何表非零（外部 dump 里非零）；
3. `0x0840C068` ops 表指针有效（外部 dump 里全部指向 `0x0820xxxx`）；
4. NAND 控制器的 clock/reset 是开着的（`0x1BA00000`/`0xD1500000` 的初始化是 boot 期做的）；
5. 控制器在命令期间能给出 `0x19800120 & 0xff != 1` 的完成状态。

前三条在运行时都成立（外部 dump 就是运行时读的）。第 4/5 条在**正常拍照、RTOS 正在跑**时**没有证据保证**——
GH6 的 read-proof 是在 **service mode、RTOS 挂起**时成功的，不是正常拍照时。

### 4.4 结论

- **MMU 不是问题**：没有 MMU 指令，全部物理地址，EL3 的 M=0 与这条路径无关。
- **硬件访问是问题的一半**：路径确实要碰 NAND 控制器；如果控制器不在可响应状态，会走 5 s 超时，
  表现为"卡几秒然后 USB 断"，而不是"立刻 data abort"。
- **但这次 4 s/11 s 的更精确解释是 stub 自己的 flush 循环**（见 ⑤.3），不是控制器超时。

---

## ⑤ 为什么 `SP=0x0840BF00` 反而崩得更快

### 5.1 `0x0840BF00` 附近是什么

外部 64 KiB dump 里：

```
0840BE80  00 00 ... 00                    ; 0x0840BE80–0x0840BEA2 全零
0840BEA3  86 01 86 39 87                  ; 5 个字节的 boot 残留
0840BEA8  ff ff ff ...                    ; 一直到 0x0840C03B 全是 0xFF
0840C000  ff ff ... ff                    ; 0x0840C000–0x0840C03B 全 0xFF
0840C03C  09 06 0a 06 03 00 ...           ; 几何表从这里开始
```

- `0x0840BF00` 落在 **0xFF 区**，整个 monitor 里**没有任何代码引用 `0x0840Bxxx`**
  （`sram_refs27.txt`：`0x08405100–0x0840BD00` = zero + unreferenced）。
- 所以 `0xF00` 的栈向下写到 `0x0840B000`，**不会撞到任何活数据**。
- 这也反证：`SP=0x0840BF00` 崩得更快**不可能**是"撞到了别的东西"。

### 5.2 SP 唯一能致命的两种机制

**(a) 改了 SP 不恢复 → 向量尾部从新 SP 弹栈。**

`0x0820CC30–0x0820CC4C` 的 8 条 `ldp` 是"从当前 SP"恢复 `x4–x18 + x30` 的：

```
0820CC30  e417c1a8  ldp  x4,  x5,  [sp], #0x10
...
0820CC4C  f27bc1a8  ldp  x18, x30, [sp], #0x10
0820CC50  e0039fd6  eret
```

如果 stub 把 SP 设成 `0x0840BF00` 后**没有恢复**就 `ret` 回 `0x0820CC30`，
这 8 条 `ldp` 会从 `0x0840BF00` 读——那里是 `0xFFFF...`：

- `x4–x18 = 0xFFFFFFFFFFFFFFFF`；
- **`x30 = 0xFFFFFFFFFFFFFFFF`**（SMC 调用者的返回地址/帧指针）；
- `eret` 本身用的是 `ELR_EL3`，所以能返回 Linux，但 Linux 一执行 `ret` 就跳到 `0xFFFF...` → **core 3 立刻死**。

这可以解释"改了 SP 后崩得更快"，但**与栈大小无关**——只要不恢复，`0x08404E00` 也一样。
（如果 stub 恢复了 SP，这条就不成立，见 5.3。）

**(b) SP 改到和缓冲区/描述符重叠。**

`0x08404E00` 的 `0x100` 空间，最坏需求 `0x4A0`，会压到 `0x08404000–0x08404C00` 的 u16 表；
`0x0840BF00` 的 `0xF00` 不会压到任何东西。所以 (b) 只解释 `0x08404E00` 那次，**解释不了 0x0840BF00**。

### 5.3 4 s / 11 s 的真正来源：156 B stub 的 flush 循环

把 `work/dumpprep/out/stub_oneshot_flash0.bin`（156 B，报告 224 默认版，SHA-256 `a3701e25…`）逐条反汇编：

```
0820C480  D289FE09  mov   x9, #0x4ff0
0820C484  F2A10809  movk  x9, #0x840, lsl #16      ; x9 = 0x08404FF0
0820C488  B940012A  ldr   w10, [x9]
0820C48C  528B4B4B  mov   w11, #0x5a5a
0820C490  72B4B4AB  movk  w11, #0xa5a5, lsl #16
0820C494  6B0B015F  cmp   w10, w11
0820C498  54000361  b.ne  #0x820c504                ; 非 magic -> 透传（正确）
0820C49C  B900013F  str   wzr, [x9]                ; 清 magic
0820C4A0  A9BF03FE  stp   x30, x0, [sp, #-0x10]!
0820C4A4  A9BF0BE1  stp   x1, x2, [sp, #-0x10]!    ; ★ 保存 SMC 的 x1/x2
0820C4A8  D2800000  mov   x0, #0
0820C4AC  D2800101  mov   x1, #8
0820C4B0  D28A0002  mov   x2, #0x5000
0820C4B4  F2A10802  movk  x2, #0x840, lsl #16      ; x2 = 0x08405000
0820C4B8  F2C00002  movk  x2, #0, lsl #32
0820C4BC  D2952F09  mov   x9, #0xa978
0820C4C0  F2A10409  movk  x9, #0x820, lsl #16      ; x9 = 0x0820A978
0820C4C4  D63F0120  blr   x9
0820C4C8  A8C10BE1  ldp   x1, x2, [sp], #0x10      ; ★ 恢复 SMC 的 x1/x2
0820C4CC  D289FE8D  mov   x13, #0x4ff4
0820C4D0  F2A1080D  movk  x13, #0x840, lsl #16
0820C4D4  B90001A0  str   w0, [x13]                ; status
0820C4D8  D377D82B  lsl   x11, x1, #9              ; ★ x1 = 0x140FC0D0
0820C4DC  AA0203EA  mov   x10, x2                  ; ★ x2 = 0x80000000
0820C4E0  8B0B014B  add   x11, x10, x11
0820C4E4  D50B7E2A  dc    civac, x10               ; ★ flush 循环
0820C4E8  9101014A  add   x10, x10, #0x40
0820C4EC  EB0B015F  cmp   x10, x11
0820C4F0  54FFFFA3  b.lo  #0x820c4e4
0820C4F4  D5033F9F  dsb   sy
0820C4F8  F94007E0  ldr   x0, [sp, #8]
0820C4FC  F84107FE  ldr   x30, [sp], #0x10
0820C500  D65F03C0  ret                            ; ★ 回向量，不派发
```

**这不是"缓冲区 flush"，这是把 SMC 的 SiP 入参当成了缓冲区。**

sdd.ko 的 SiP 固定是（报告 228 实测）：

```
x0 = 0x8200C001
x1 = 0x140FC0D0      ; 指向 NoC 地址窗寄存器
x2 = 0x80000000 | 0  ; 写入值
x4 = 0xFFFFFFFC0     ; 掩码
```

于是：

| 量 | 值 |
|---|---:|
| `x1 << 9` | `0x281F81A000` |
| `end = x2 + (x1<<9)` | `0x289F81A000` |
| 循环字节跨度 | `0x281F81A000` ≈ 172 GB |
| 循环次数（/64） | **2,692,613,760** |
| 1.0 GHz / 2 cyc | **5.39 s** |
| 1.0 GHz / 4 cyc | **10.77 s** |
| 1.2 GHz / 2 cyc | **4.49 s** |
| 1.2 GHz / 4 cyc | **8.98 s** |

**实测 4 s 和 11 s 正好落在这个区间。** 这比"栈溢出"和"5 s NAND 超时"都更能同时解释 4 s 和 11 s 两个值。

> 如果实测用的是 116 B 版（它的 flush 只有 `0x1000`），那 4 s/11 s 就只能是 SD 超时或 NAND 的 2×5 s 超时；
> 但 116 B 的"吞所有 SMC"仍然是确定的致命点。**两个版本无论哪个，都不是栈的问题。**

而且这还叠加两个后果：

- 这 4–11 s 里 core 3 在 EL3、`DAIF` 里 I/F 是屏蔽的 → **USB 主机等不到响应 → 直接断**；
- flush 结束后 `ret` 回 `0x0820CC30`，**这次 SiP 被吞掉**，`0x140FC0D0` 的地址窗没更新 → SD 写入接着出错。

> 如果 `0x80000000` 的 `dc civac` 触发外部 abort，那就更直接：
> 向量 `+0x200` → `0x0820CA00 mov x0,#0x15; bl 0x08204C94` → `0x08204CAC b .` **原地死循环，永不返回**。
> `0x08204C94` 只做 `mrs esr_el3/far_el3` 然后 `b .`，没有任何恢复。

### 5.4 `0x08404E00` 那次为什么 11 s

- `0x100` 空间不够（需求 `0x4A0`），会压到 `0x08404000–0x08404C00` 的 u16 表；
- 但真正让它 11 s 的仍是 156 B stub 的 flush 循环（如果用的是这个版本）；
- 压表本身不会让 5 s 超时变成 11 s，**11 s 是 2.69e9 次循环在较低频率/较多周期的结果**。

⇒ **"SP 越大越危险"是错觉。** 两次的差异来自：(1) SP 是否恢复；(2) 156 B stub 的 flush 循环；
(3) SD/看门狗时序。**与 0xF00 是否够用无关。**

---

## ⑥ 正确的 stub 设计

### 6.1 七条硬规则

1. **不改 SP 的净位置**：只做配对的 `stp [sp,#-0x10]!` / `ldp [sp],#0x10`，进出平衡；绝不 `mov sp, #...`。
2. **保存/恢复 x0–x18 + x30**：向量入口只保存 x4–x18+x30；`x0/x1/x2/x4` 是派发器的入参，必须由 stub 自己保护。
   （`x3` 已被向量改成 `MPIDR&3`，但仍建议一并保存/恢复。）
3. **读完必须 `b 0x0820BDBC`**，不能 `ret` 回 `0x0820CC30`；否则这次 SiP/PSCI 被吞。
4. **flush 用立即数常量**（`0x08405000`、`0x1000`），**绝不能用 x1/x2**；调用后 x2 是 caller-saved，不可信。
5. **缓冲区 ≤ `0x0840C000`**：`0x08405000 + 0x7000 = 0x0840C000`；再往上是 `0x0840C03C` 几何表和 EL3 栈。
6. **一次性 gate**：magic `0x08404FF0`，status `0x08404FF4`；读到 magic 才干活，干完把 magic 写回，后续 SMC 全部透传。
7. **不碰 `0x08404000–0x08404C00`**（那是非零的 u16 表/boot 残留），也不要用 `0x0840BF00` 当栈。

### 6.2 汇编（224 B，`0x0820C480–0x0820C55F`）

```asm
        // 0x0820C480: 保存 SMC 上下文（x0..x18 + x30），SP 只做配对增减
        stp x0,  x1,  [sp, #-0x10]!
        stp x2,  x3,  [sp, #-0x10]!
        stp x4,  x5,  [sp, #-0x10]!
        stp x6,  x7,  [sp, #-0x10]!
        stp x8,  x9,  [sp, #-0x10]!
        stp x10, x11, [sp, #-0x10]!
        stp x12, x13, [sp, #-0x10]!
        stp x14, x15, [sp, #-0x10]!
        stp x16, x17, [sp, #-0x10]!
        stp x18, x30, [sp, #-0x10]!

        // 一次性 gate: magic == 0xA5A55A5A ?
        movz x9, #0x4ff0
        movk x9, #0x0840, lsl #16
        ldr  w10, [x9]
        movz w11, #0x5a5a
        movk w11, #0xa5a5, lsl #16
        cmp  w10, w11
        b.ne done
        str  wzr, [x9]                  // 清 magic

        // 读: sector=0x400 (flash 0x80000), count=8 (4 KiB), buf=0x08405000
        movz w0, #0x0400
        movz w1, #8
        movz x2, #0x5000
        movk x2, #0x0840, lsl #16
        movz x9, #0xa978
        movk x9, #0x0820, lsl #16
        blr  x9

        // 发布 status
        movz x9, #0x4ff4
        movk x9, #0x0840, lsl #16
        str  w0, [x9]

        // 写回 magic（一次性）
        movz x9, #0x4ff0
        movk x9, #0x0840, lsl #16
        movz w10, #0x5a5a
        movk w10, #0xa5a5, lsl #16
        str  w10, [x9]

        // 先 flush magic/status 所在行
        movz x9, #0x4ff0
        movk x9, #0x0840, lsl #16
        dc   civac, x9

        // flush 缓冲区：x9=0x08405000, 0x1000 字节，步长 64
        movz x9, #0x5000
        movk x9, #0x0840, lsl #16
        add  x10, x9, #0x1000
flush:
        dc   civac, x9
        add  x9, x9, #0x40
        cmp  x9, x10
        b.lo flush
        dsb  sy

done:
        // 恢复 SMC 上下文（严格 LIFO）
        ldp x18, x30, [sp], #0x10
        ldp x16, x17, [sp], #0x10
        ldp x14, x15, [sp], #0x10
        ldp x12, x13, [sp], #0x10
        ldp x10, x11, [sp], #0x10
        ldp x8,  x9,  [sp], #0x10
        ldp x6,  x7,  [sp], #0x10
        ldp x4,  x5,  [sp], #0x10
        ldp x2,  x3,  [sp], #0x10
        ldp x0,  x1,  [sp], #0x10
        b   0x0820BDBC                  // 尾调用派发器
```

### 6.3 二进制 / 开关 / 半字表

已生成（`work/smcentry/stub_read_safe.py`）：

| 版本 | 文件 | 大小 | SHA-256 |
|---|---|---:|---|
| flash `0x80000`（sector `0x400`） | `stub_read_safe_flash80000.bin` | 224 B | `7f6d400da69c0764ac118212d77b0b1307ee7f34c4ff7c957006d9d665499c5d` |
| flash `0x0`（sector 0） | `stub_read_safe_flash0.bin` | 224 B | `73449e6552c3da2628c8497a72497d40fa5279a64b2fbd15f018edc1618f063c` |

**开关**：`0x0820CC2C` 低半字 `0xFC64 → 0xFE15`，高半字 `0x97FF` 不动
（= `bl 0x0820C480`）。

**magic/status**：`0x08404FF0 = 0xA5A55A5A`（arm），`0x08404FF4 = w0`（读结果）。
**缓冲**：`0x08405000–0x08406000`（4 KiB）。

sector `0x400` 版的 224 B = 112 个半字（低字节在前）：

```
07E0 A9BF 0FE2 A9BF 17E4 A9BF 1FE6 A9BF 27E8 A9BF 2FEA A9BF 37EC A9BF 3FEE A9BF
47F0 A9BF 7BF2 A9BF FE09 D289 0809 F2A1 012A B940 4B4B 528B B4AB 72B4 015F 6B0B
03A1 5400 013F B900 8000 5280 0101 5280 0002 D28A 0802 F2A1 0002 F2C0 2F09 D295
0409 F2A1 0120 D63F FE89 D289 0809 F2A1 0120 B900 FE09 D289 0809 F2A1 4B4A 528B
B4AA 72B4 012A B900 FE09 D289 0809 F2A1 7E29 D50B 0009 D28A 0809 F2A1 052A 9140
7E29 D50B 0129 9101 013F EB0A FFA3 54FF 3F9F D503 7BF2 A8C1 47F0 A8C1 3FEE A8C1
37EC A8C1 2FEA A8C1 27E8 A8C1 1FE6 A8C1 17E4 A8C1 0FE2 A8C1 07E0 A8C1 FE18 17FF
```

反汇编核对（关键行）：

```
0820C480  A9BF07E0  stp  x0, x1, [sp, #-0x10]!
...
0820C4A4  A9BF7BF2  stp  x18, x30, [sp, #-0x10]!
0820C4C0  540003A1  b.ne #0x820c534          ; 非 magic -> done
0820C4C8  52808000  mov  w0, #0x400
0820C4CC  52800101  mov  w1, #8
0820C4D0  D28A0002  mov  x2, #0x5000
0820C4D4  F2A10802  movk x2, #0x840, lsl #16
0820C4E4  D63F0120  blr  x9                 ; 0x0820A978
0820C4F0  B9000120  str  w0, [x9]           ; 0x08404FF4
0820C510  D50B7E29  dc   civac, x9          ; flush magic/status 行
0820C51C  9140052A  add  x10, x9, #1, lsl #12 ; 0x08406000
0820C520  D50B7E29  dc   civac, x9          ; flush 0x08405000..0x08406000
0820C530  D5033F9F  dsb  sy
0820C534  A8C17BF2  ldp  x18, x30, [sp], #0x10
...
0820C558  A8C107E0  ldp  x0, x1, [sp], #0x10
0820C55C  17FFFE18  b    #0x820bdbc         ; ★ 回派发器
```

### 6.4 验证顺序（等真机允许时，按"最小暴露"排序）

1. **上下文 stub（不读 NAND）**：把 ⑥ 的 `movz x9, #0xa978` 改成 `movz x9, #0xb158`
   （`0x0820B158` 是 `mov w0,#0; ret` 的空函数），其它不变。
   跑一张照片：SD 正常、USB 不断、status 有值 ⇒ 保存/恢复/派发路径正确。
2. **读 1 扇区**：`count=1` 到 `0x08405000`，比对 flash `0x80000` 的前 512 B
   （报告 224 的 golden：`program[0:0x200]`，不是 loader1）。
3. **读 8 扇区（4 KiB）**：比对 `0x80000–0x81000`（`program[0:0x1000]`，SHA-256 `2738ff41…`）。
4. 再上 28 KiB/56 扇区（`0x08405000–0x0840C000`），配 ack mailbox（报告 224 的 burst 形态）。

每一步都先看 `status`（`0x08404FF4`）。常见返回码：
- `0` = 成功；
- `-1` = "锁"失败（实际不可能，`0x820B1F4` 永远返回 0）；
- `-2` = 越界（几何/扇区错）；
- `-3` / `-4` = 页映射/坏块表失败（`0x820AF04` 返回 `0xFFFF` 时走 `-4`）；
- `-5` = 驱动未初始化（`0x08403FB8=0`）；
- `-7` = NAND 5 s 超时（控制器不响应）；
- `0xFFFFFFFF`（未写）= stub 没跑到/中途挂了。

### 6.5 注意事项

- **I-cache**：`SCTLR_EL3.I=1`。0x9C 写入 0x0820C480 后，EL3 可能仍执行旧行。
  改 stub 内容后，**要么断电重进，要么让写路径执行 `ic ivau`/`ic iallu`**；只回读半字不能证明指令已更新。
- **D-cache**：EL3 `C=0`，写入直达 SRAM；但读回方（RTOS/Linux）可能有旧 cache line。
  缓冲区首次使用、或每次换段时，用 stub 的 `dc civac` + `dsb` 兜底；`0x5C` 读回前最好也让 RTOS 侧 invalidate。
- **一次只读一小段**：每次 SiP 建窗只给一次 SMC 的时隙；读 4 KiB 是安全的，28 KiB 会明显拉长 SD 建窗延迟。
- **不要在 `0x08404000–0x08404C00` 放任何东西**（u16 表/boot 残留），也不要用 `0x0840Bxxx` 当栈。

---

## ⑦ 如果走不通：备选方案

按"从最省事到最彻底"排序：

### A. 在 service mode / RTOS 挂起时跑同一个 stub（首选）

GH6 的 read-proof 就是在 **service mode、RTOS suspended** 下成功的（`READPROOF.md`：`RC=0`、2048/2048 字节精确）。
S5M2X 如果有 service mode 入口（报告 214 讨论过非目标机型的组合键，但本机不一定有），
同一个 stub 在 RTOS 不抢 NAND 控制器时成功率最高。
**前提**：先确认 service mode 能到、且 USB 还能读 SRAM。

### B. 换触发点：避开 SD DMA 建窗

现在 hook 的是 sdd.ko 每次 SD DMA 前的 SiP。读 NAND 就夹在"SD 要建窗"的关键路径上，
一旦读慢就直接拖死 SD。可换：
- **录像停止**的 ~60 次 SMC（报告 228 实测）：停止时 SD 写已结束，时序宽松；
- **空闲时的 PSCI CPU_SUSPEND**（如果 RTOS 真的有）：不碰 SD 路径；
- 但注意：PSCI 的 x1/x2 与 SiP 不同，stub 必须只按 magic 触发，其余全部透传。

### C. 用 monitor 自己的 USB storage 读路径

`0x08205E08` 是 monitor 的 USB mass-storage "读扇区"处理，内部直接调 `0x820A978`：

```
08205EB4  bl 0x820a978
```

如果相机存在"USB download / 服务模式"且该路径可达，主机可以直接按扇区读 flash，
**完全不需要 EL3 stub、不需要碰 SD 路径**。外部同 SoC 的 `storage-sectors-0-3_from_0840c990.bin`
说明这条路径在他们的机器上曾经可用。这是最干净的备选。

### D. 放弃 EL3 读 flash，改走固件更新/EEPROM 通道

- `0x9B/0x5C` 的读窗口只覆盖 SRAM/部分 MMIO；flash 内容不在其中。
- UPD 包本身是明文（报告 224 已有 `upd_tool.py`），如果目标只是"拿到某版本的 flash 内容"，
  直接解包 UPD 比 EL3 读快得多。
- 如果目标是"读本机 eep_fix/序列号/校准数据"，那必须走 NAND；此时只能回到 A/B。

### E. 如果确认 NAND 控制器在正常拍照时不可用

那就明确写："**正常拍照时 EL3 不能碰 NAND**"。理由：
- 控制器/时钟可能被 RTOS/电源管理持有；
- 5 s 超时会拖死 core 3；
- GH6 的成功前提是 RTOS suspended，不是正常拍照。
这条路走不通就不要再在拍照 SMC 上试；改 A/C。

---

## 附录 A：116 B / 156 B stub 的逐条缺陷

### A.1 116 B（报告 223 版，SHA-256 `250aeb8b66987678e5a01adb5e4f60cadde66f61a73caade4fb586ad520d5908`）

反汇编：

```
0820C480  ... magic 检查 ...
0820C498  540002C1  b.ne #0x820c4f0     ; ★ 非 magic -> ret（吞掉所有 SMC）
0820C49C  B900013F  str  wzr, [x9]      ; 清 magic
0820C4A0  A9BF03FE  stp  x30, x0, [sp, #-0x10]!   ; 只保存 x30/x0
0820C4A4  D2800000  mov  x0, #0
0820C4A8  D2800101  mov  x1, #8
0820C4AC  D28A0002  mov  x2, #0x5000
0820C4B0  F2A10802  movk x2, #0x840, lsl #16
0820C4B4  D2952F09  mov  x9, #0xa978
0820C4B8  F2A10409  movk x9, #0x820, lsl #16
0820C4BC  D63F0120  blr  x9
0820C4C0  D289FE8D  mov  x13, #0x4ff4
0820C4C4  F2A1080D  movk x13, #0x840, lsl #16
0820C4C8  B90001A0  str  w0, [x13]
0820C4CC  AA0203EA  mov  x10, x2        ; ★ x2 已被读函数破坏
0820C4D0  9140054B  add  x11, x10, #1, lsl #12
0820C4D4  D50B7E2A  dc   civac, x10     ; 错误范围，但通常只 0x1000
0820C4D8  9101014A  add  x10, x10, #0x40
0820C4DC  EB0B015F  cmp  x10, x11
0820C4E0  54FFFFA3  b.lo #0x820c4d4
0820C4E4  D5033F9F  dsb  sy
0820C4E8  F94007E0  ldr  x0, [sp, #8]
0820C4EC  F84107FE  ldr  x30, [sp], #0x10
0820C4F0  D65F03C0  ret                 ; ★ 回向量，不派发
```

缺陷：
1. 非 magic → `ret`：**所有** SMC（SiP、PSCI、其它）全部被吞。
2. magic → 读完也 `ret`：触发的那次 SiP 也被吞。
3. flush 用 `x2`（caller-saved，已不是缓冲区）→ 范围错。
4. 只保存 x0/x30，x1/x2/x4 不保护（虽然它根本不派发，但一旦改成派发就会踩雷）。

### A.2 156 B（报告 224 默认版，SHA-256 `a3701e25528e9282255c13378d40b9e313fa12e2dd86b4bf003ef08f6cec0d0f`）

缺陷：
1. 非 magic 会透传（`0x0820C504`：`mov x9,#0xbdbc; movk x9,#0x820; blr x9` → 调 `0x0820BDBC`）——这一点是对的。
2. **magic 路径**读完 `ret`，触发的那次 SiP 被吞。
3. **flush 范围 = SMC 的 x1/x2** → `0x80000000` 开始、`2.69e9` 次 `dc civac`（4.5–10.8 s），
   或第一次 `dc civac` 就 EL3 abort（`0x08204CAC b .`）。
4. 只保存 x30/x0 + x1/x2，**x4（SiP 掩码）没有保护**；如果改成"读完 `b 派发器`"，
   `x4` 会是读函数留下的垃圾，SiP 的按位写会用错掩码。

### A.3 结论

| stub | 非 magic | magic | flush | 派发器 | 致命点 |
|---|---|---|---|---|---|
| 116 B | `ret`（吞） | `ret`（吞） | `x2` 被破坏 | 从不 | 所有 SMC 被吞；SiP 全不执行 |
| 156 B | `blr 0x0820BDBC`（对） | `ret`（吞） | **x1/x2 = SiP 入参** | magic 路径不派发 | 2.69e9 次 flush（4–11 s）+ 触发 SiP 被吞 |

---

## 附录 B：证据与复现命令

### B.1 本文用到的证据文件

| 文件 | 用途 |
|---|---|
| `work/smcentry/bootmon_27_full.bin` | 129,024 B，S5M2X FW 2.7 EL3 monitor（`0x08200000`） |
| `work/smcentry/bootmon_27_full.dis` | 全量线性反汇编（capstone 5.0.7） |
| `work/smcentry/entry_0x0820CC00.txt` | 向量入口 21 条指令 |
| `work/smcentry/dispatcher_0x0820BDBC.txt` | PSCI/SiP 派发器 |
| 外部同机型研究仓的 64 KiB SRAM 运行态 dump（本地只读） | 几何表 / ops 表 / 驱动状态 / 栈 |
| 外部同机型研究仓的 read-proof 记录（本地只读） | GH6 EL3 NAND read 已成功的证据与前提（service mode / RTOS suspended） |
| 外部同机型研究仓的 200 B stub 模板（本地只读） | 保存 x0–x18+x30、`b DISP` |
| 外部同机型研究仓的 S5IIX 计数器 stub（本地只读） | 只碰 x16/x17、`b 0x0820BDBC` |
| `work/dumpprep/out/stub_readproof_116.bin` | 实际生成过的 116 B 版本 |
| `work/dumpprep/out/stub_oneshot_flash0.bin` | 实际生成过的 156 B 版本 |
| `work/smcentry/depth2.py` | 递归下降栈深分析 |
| `work/smcentry/stub_read_safe.py` | 正确 stub 的生成/反汇编 |

### B.2 复现

```powershell
# 栈深
python work\smcentry\depth2.py

# 反汇编旧 stub，确认缺陷
python work\smcentry\stub_read_safe.py disasm work\dumpprep\out\stub_readproof_116.bin
python work\smcentry\stub_read_safe.py disasm work\dumpprep\out\stub_oneshot_flash0.bin

# 生成正确 stub（两个版本）
python work\smcentry\stub_read_safe.py build --sector 0     --count 8 --out work\smcentry\stub_read_safe_flash0.bin
python work\smcentry\stub_read_safe.py build --sector 0x400 --count 8 --out work\smcentry\stub_read_safe_flash80000.bin
```

### B.3 一句话给下一次真机测试

> 先用 ⑥ 的 stub 跑**上下文版**（把 `blr 0x820A978` 换成 `blr 0x820B158`），
> 确认"保存/恢复 + `b 0x0820BDBC`"不会崩、SD 正常；
> 再跑 1 扇区，看 `0x08404FF4` 是不是 0、`0x08405000` 是不是 `loader1[0:0x200]`；
> 再跑 8 扇区。**不要再用 116 B/156 B 这两个旧 stub 做"读 flash"实验。**
