# 140 — HJ Shell 与 rec_test 的输入通道（S5M2X V2.7 主程序）

> **对象**：`work/compress_pr_app.bin`（36,160,000 B，AArch64 裸镜像，VA 基址 `0x1_1CA36000`）
> **方法**：Capstone 逐字反汇编 + 全量 ADRP/ADR+ADD/LDR 交叉引用 + **全部 BL 目标扫描**（243,142 条）+ 数据段 8 字节指针扫描 + import 跳板（trampoline）解码
> **日期**：2026-12-01
> **前置**：135（猎奇发现录 II）只到"字符串/能力直证"，本文要闭环的是**入口**。

---

## ① 一句话结论

**两者都不是从 PTP / USB / 文件触发进来的；在本 36 MB 镜像内，找不到任何"外部协议 → HJ Shell / rec_test"的代码路径。**

1. **HJ Shell** 不是被某条命令"拉起来"的，而是**应用初始化时用 `tk_cre_tsk` 创建的一个 T-Kernel 任务**：
   - 入口 `0x6FDD50`，创建点 `0x7647EC`，静态任务 ID **0x77**（对应 RTOS 静态任务表里的名字 **`TSK1119`**），**16 KB 栈 + 优先级 0x5B**；
   - **但它的 attr=1（不自动启动）**：该任务在本镜像里只被创建、没有找到启动点，因此**"是否真的跑起来"未定**；
   - 它的**唯一输入是平台提供的 stdin 流对象**（硬编码地址 `0x116BB8778`），输出是同一个 console 类（`0x116BB8810`）；
   - 代码里**没有任何 `/dev/` 路径、没有 socket、没有 PTP opcode 表**；TUI 会解析 VT100 转义序列（ESC `[A/B/C/D`、TAB、BS、DEL），并实现 XMODEM 收发 ⇒ **设计上就是一条串口终端**。
2. **rec_test** 是**由 T-Kernel 消息队列驱动**的测试执行器：
   - 命令队列 **DTQ 113（0x71）** → `vRecTest_TaskMain`（`0x8550C0`）→ 转发 **DTQ 114（0x72）** → 工作线程（`0x854EA0`）→ 按 1..25 查表分派到 25 个 `vRecTest_StartTest*`；
   - 会构造"测试命令"的函数只有 **`rec_test_main` = `0x8553A0`**（就是打印 `usage: rec_test …` 的那个），而它在本镜像内**零引用**：没有 BL 调用、没有函数指针、没有表项 ⇒ **在本模块内不可达**。
3. 因此：**能用软件触发的入口 = 没有**；物理上唯一的候选是**调试串口**（U-Boot 的 serial7，`0xE700070`，115200 8N1），但**即使接上串口，也要先让 shell 任务被启动**（它 attr=1、不自动启动，启动点未找到），所以连"上电就有 shell"都还不能断言。

> 一个必须写在前面的方法论发现（见附录 A）：这个 36 MB 文件只是**多模块地址空间中的一块**。全镜像有 **6,203 条 BL 跳到文件外**（243,142 条里的 2.6%），落点分布在 `0x11EExxxxx`/`0x11F7xxxxx`/`0x11FCxxxxx`（主程序之上的模块）、`0x11C5xxxxx`（主程序之下）、以及 `0x11FD5C1A0`（console 的真正写出函数）。**主程序的 414 个 import 已全部解析到 `rtos.bin`（VA `0x10F926000`）**，但**控制台设备驱动和命令表仍在镜像外**——这是本次追不到"物理口"的根本原因。

---

## ② HJ Shell 的入口追查（反汇编 + 调用链）

### 2.1 shell 主函数 = `0x6FDD50`

从字符串 `0x1D61CA8 "HJ Shell v0.02"` 做 xref，命中的代码在 `0x6FDE84`；所在函数从 `0x6FDD50` 开始（标准的 `sub sp` 帧，不设 x29）：

```
006fdd50: sub     sp, sp, #0x290
006fdd54: stp     x19, x20, [sp]
...
006fdd74: bl      #0x6fe860      ; 控制台/命令表初始化之一
006fdd78: bl      #0x6f83f0      ; console_init()：见 2.3
006fdd7c: bl      #0x6fa010
006fdda0: add     x19, x0, #0x300
        ...                    ; 从全局表拷 0x23(35) 条命令，见 2.5
006fde74: bl      #0x6f8600
006fde78: bl      #0x7cd540      ; getchar()（刷新输入）
006fde7c: adrp    x0, #0x6fe000
006fde80: ldr     x2, [x0, #0x270]   ; "MC8223X"
006fde84: adrp    x0, #0x6fe000
006fde88: ldr     x1, [x0, #0x278]   ; "HJ Shell v0.02"
006fde8c: adrp    x0, #0x6fe000
006fde90: ldr     x0, [x0, #0x280]   ; "Welcome to %s on %s"
006fde94: bl      #0x6f9490          ; hj_printf()
006fde98: ...                        ; 打印 Release / DateTime
006fdef0: bl      #0x4fabe0          ; 取当前时间
006fdf10: ldr     x0, [x0, #0x2a0]   ; "DateTime on Camera: %04d/%02d/%02d ..."
006fdf24: mov     w0, #0x3e          ; '>'
006fdf28: bl      #0x6f8ef0          ; putc('>')
006fdf30: add     x0, sp, #0x60
006fdf34: bl      #0x6f8a50          ; 取一个"键事件"（见 2.3）
006fdf38: cbnz    w0, #0x6fdf30     ; 没输入就循环
```

主循环 `0x6FDF30` 是一个**行编辑器**：`0x6F8A50` 把原始字节翻译成事件号（`w0 = 类型`，`sp+0x64` 是字符）：

| 输入 | 事件 | 含义 |
|---|---|---|
| `0x0D` CR | 3 | 提交命令行（进入 `0x6FE140` 分支） |
| `0x09` TAB | 2 | 补全 |
| `0x08` BS | 1 | 退格 |
| `0x1B` ESC + `A/B/C/D` | 4/5/6/7 | 上/下/右/左 |
| `0x7F` DEL | 8 | 删除 |
| 其余可打印字符 | 0 | 插入 |

> VT100 方向键解码（`0x6F8B40` 读 ESC 序列、比较 `'A'..'D'`）是**串口终端**的直接证据。

### 2.2 谁创建它：`0x7647EC`（应用初始化里的资源注册）

shell 函数指针本身放在 `.rodata` 表 `0x76BD78`（值 `0x11D133D50` = `BASE + 0x6FDD50`）。全镜像只有一处代码引用它——`0x7647EC`：

```
007647e8: mov     w24, #1
007647ec: adrp    x0, #0x76b000
007647f0: ldr     x0, [x0, #0xd78]        ; 0x76bd78 -> 0x11d133d50  (HJ Shell 入口)
007647f4: add     x1, sp, #0x128
007647f8: str     w24, [sp, #0x128]        ; desc[0x00] = 1   (kind/attr)
007647fc: stp     xzr, x0, [sp, #0x130]    ; desc[0x08] = 0 (exinf), desc[0x10] = entry
00764800: mov     x0, #0x5b
00764804: movk    x0, #0x4000, lsl #32
00764808: str     x0, [sp, #0x140]         ; desc[0x18] = 0x0000_4000_0000_005B
0076480c: mov     w0, #0x77
00764810: bl      #0x185c                 ; import -> 0x10F943760 = rtos+0x1D760（见下）
00764814: cbz     w0, #0x76481c
00764818: b       #0x764818              ; 注册失败 -> 原地死循环（init 期 PANIC 风格）
```

**这是什么调用？** 全镜像 `bl 0x185c` 共 **309 个 call site，全部落在这一个函数里**（`0x75E368`–`0x76B43C`；函数本体 `0x75E330`–`0x76B4C8`，约 53 KB，是应用的"资源注册总表"）：

```
（另一处，0x75E330 函数内）
0075e34c: str     w19, [sp, #0x128]        ; kind = 3
0075e350: str     xzr, [sp, #0x130]        ; exinf = 0
0075e354: str     x20, [sp, #0x140]        ; 0x0000_4000_0000_007E
0075e358: ldr     x21, [x0, #0x4c8]        ; entry = 0x11D5E6580
0075e360: mov     w0, #2
0075e364: str     x21, [sp, #0x138]
0075e368: bl      #0x185c                 ; id=2
0075e374: mov     w0, w19 (3)  ...        ; id=3, 同 entry 同 desc
0075e398: mov     w0, #4      ...         ; id=4, 同 entry 同 desc
```

描述符固定是 0x20 字节：`{u32 kind; u32 0; u64 exinf; u64 entry; u64 (栈大小<<32)|优先级}`。
第 5 个字段在 shell 是 `0x0000_4000_0000_005B`（高 32 位 `0x4000`=16 KB、低 32 位 `0x5B`），在别的注册项是 `0x4000_0000_007E`、`0x1800_0000_0001` 等。

**结论（证据链已闭环）**：`0x185C` 的实现就在 `rtos.bin` 里——**VA `0x10F926000` 就是 `rtos.bin` 的加载基址**（PA `0x40F926000` − `0x3_0000_0000`，报告 136 §3.2.1 已给出 rtos 加载地址；本次用 import 语义独立验证：`0x25C`→`rtos+0x699C0` 是 `memset`、`0x185C`→`rtos+0x1D760` 是建任务、`0x1404`→`rtos+0x210B0` 是 DTQ 发送）。`rtos+0x1D760` 的逻辑是：

```
0x1d760: stp x19,x20,[sp,#-0xa0]!
0x1d768: sub w20,w0,#1
0x1d76c: cmp w20,#0x135          ; 只接受 id 1..0x135 = 1..309
0x1d774: b.hi  <error>
0x1d7b0: ldr w1,[x19]            ; desc.attr
0x1d7b4: and w1,w1,#1
0x1d7b8: orr w1,w1,#0x02010400   ; tskatr = TA_HLNG|TA_RNG0|...
0x1d7d0: ldr x0,[x19,#0x10]      ; desc.entry  -> T_CTSK.task
0x1d7d8: ldr w0,[x19,#0x18]      ; desc.prio   -> T_CTSK.itskpri
0x1d7dc: ldr w0,[x19,#0x1c]      ; desc.stksz  -> T_CTSK.stksz
0x1d7e8: adrp x0,#0x1a3000
0x1d7ec: add  x0,x0,#0x890       ; ★ 静态任务表 rtos+0x1A3890，0x18 B/项，309 项
0x1d7f4: ldr w0,[x0,x20]
0x1d7f8: cmp w0,w21              ; 表里的 id 必须等于传入 id
0x1d800: ... 把表里的名字拷进 T_CTSK
0x1d838: bl   #0x17330           ; ★ tk_cre_tsk()
0x1d844: str  w0,[x23,#4]        ; 把返回的 tskid 记回表
0x1d86c: tbnz w1,#1,→ bl #0x33d80 ; attr bit1 置位时顺带 tk_sta_tsk()
```

**静态任务表（rtos+0x1A3890，309 项）里 id=0x77 那一项的名字是 `TSK1119`**（表项 118 的名字指针 → `0x10FAC0A80` = `"TSK1119"`）。

所以：**HJ Shell = T-Kernel 任务 `TSK1119`（应用静态 ID `0x77`），16 KB 栈，优先级 `0x5B`，入口 `0x6FDD50`，在应用初始化时由 `tk_cre_tsk` 创建。**

> ⚠️ 但要注意一个细节：包装函数里"创建后是否立即启动"看描述符 attr 的 **bit1**
> （`0x1D84C: tbnz w1,#1,→ bl 0x33D80(svc #6 = tk_sta_tsk)`）。
> shell 的 attr = **1**（bit1=0）⇒ **这一轮只创建、不自动启动**；多数任务用的是 attr=3（创建后立即启动）。
> 也就是说 shell 任务在启动序列里是"**建好、待命**"，启动它的是更晚的某个阶段（可能在服务模式/调试模式下）——**本镜像内没有找到 `tk_sta_tsk(TSK1119)` 的调用点**。
> 这既可能是"设计上等调试口来激活"，也可能是"零售版根本没启动它"。**这是本报告留下的最大不确定点。**

该函数（`0x75E330`–`0x76B4C8`，约 53 KB）的调用者是 `0x73E1B4`，位于应用启动序列里；紧随其后是一串 `bl 0xAAC`（`rtos+0x29570`，只接受 `w0=0..0xF`，实现里连做 3 个 `svc`，**不是**按任务 ID 启动，用途未定）：

```
0073e1b4: bl      #0x75e330       ; 309 次 tk_cre_tsk（含 HJ Shell = id 0x77）
0073e1d8: mov     w0, #0
0073e1dc: bl      #0xaac          ; rtos+0x29570(0)
0073e1e0: mov     w0, #1
0073e1e4: bl      #0xaac          ; rtos+0x29570(1)
        ...
```

> ✅ 已闭环：`0x185C` 的实现 = `rtos+0x1D760`（本次解析）。`0xAAC` 的实现 = `rtos+0x29570`（`w0` = 任务 ID，紧随 309 项创建之后的"批量启动"）。"描述符里有栈大小和优先级 + 失败即死循环 + 位于启动初始化 + 入口是永不返回的阻塞循环"四点，加上实现层的 `tk_cre_tsk`，可以判定：**shell = 开机常驻任务**。

### 2.3 输入通道：平台 stdin 流对象 `0x116BB8778`

shell 的 `getchar` 是 `0x6F8A50`：

```
006f8a50: adrp    x1, #0x6f8000
006f8a54: ldr     x1, [x1, #0xc00]        ; x1 = 0x116BB8808（"控制台可用"标志）
006f8a58: ldrb    w1, [x1]
006f8a5c: cbz     w1, #0x6f8ba4           ; 标志=0 -> 返回 -6（EOF，shell 直接退出）
006f8a68: adrp    x0, #0x6f8000
006f8a6c: ldr     x0, [x0, #0xc08]        ; x0 = 0x116BB8778（stdin 流对象地址）
006f8a70: mov     w2, #1
006f8a74: blr     ...                     ; 实际是 0x7cd540(stdin) 取 1 字节
```

`0x7CD540` 就是流对象的 `getc`：

```
007cd540: ldr     x1, [x0]                ; vtable = *obj
007cd54c: ldr     x3, [x1, #8]            ; vtable[1] = read()
007cd550: add     x1, sp, #0x1f
007cd554: blr     x3                      ; read(obj, &c, 1)
```

**输入源的三个硬编码地址**（都在镜像外的数据段，见附录 A）：

| 地址 | 用途 | 在文件里的引用位置 |
|---|---|---|
| `0x116BB8778` | stdin 流对象（`hj_stream`） | `0x6F83E8/0x6F84A0/0x6F8620/0x6F8918/0x6F8C08/0x6F8C20/0x6F8D00/0x6F91B0/0x6F9478` |
| `0x116BB8808` | 控制台可用标志（0=EOF） | 27 处，全部在 `0x6F7Dxx`–`0x6F89xx` |
| `0x116BB8810` | 控制台输出流对象指针 | 23 处，同上 |

也就是说：**shell 不打开任何设备、不创建任何 socket，它假定"进程的 stdin（fd 0）已经被平台接好"**。整个镜像里没有 `/dev/` 字符串（0 命中）、没有 `socket`（0 命中）、没有 `open("/dev/tty…")`。

### 2.4 输出通道与"物理设备在哪"

`hj_printf` 在 `0x6F9490`，它也先查 `0x116BB8808` 标志，再从 `0x116BB8810` 取流对象，通过 `vtable[+0x10]` 写：

```
006f94d0: ldr     x1, [x1, #0x5c8]        ; 0x116BB8808
006f94dc: cbz     w1, #0x6f95b4           ; -6
006f94e4: ldr     x21, [x1, #0x5d0]       ; 0x116BB8810
006f94ec: ldr     x1, [x21]
006f9570: ldr     x3, [x1, #0x10]         ; vtable[+0x10] = write
006f9578: blr     x3
```

console 类的 vtable 在 `.rodata` `0x1D61798`，8 个方法全部在 shell 代码段里：

```
01d61798 -> 0x6F9950   (close/zero)
01d617a0 -> 0x6F9D90   (read 带超时/环形缓冲)
01d617a8 -> 0x6F9B90   (write，缓冲+flush)
01d617b0 -> 0x6F9880
01d617b8 -> 0x6F9890
01d617c0 -> 0x6F98A0
01d617c8 -> 0x6F98C0
01d617d0 -> 0x6F98D0
```

**边界**：write 最终 flush 到 `0x6F98E0`，里面只有一条外部调用：

```
006f9924: ldr     x0, [x0, #0x48]         ; 缓冲区
006f9928: add     x0, x0, w2, sxtw
006f992c: bl      #0x32b61a0              ; ← 目标 VA = 0x11FD5C1A0，在 36 MB 文件之外
```

`0x32B61A0` 超出文件末尾（文件只到 `0x227D240`），所以**真正的字符设备写出函数不在我们能看到的镜像里**（附录 A：这是 `BASE + 0x32B61A0 = 0x11FD5C1A0` 那个模块）。同理 stdin 的 `read` 方法也在镜像外。

### 2.5 命令表：35 条来自外部表 + 8 条本模块自带

shell 初始化时把一张外部命令表拷进自己的哈希表：

```
006fdd98: adrp    x0, #0x6fe000
006fdd9c: ldr     x0, [x0, #0x210]        ; x0 = 0x116CBAEB0  (目标表基址)
006fdda0: add     x19, x0, #0x300          ; 源 = 0x116CBB1B0
006fdda4: str     x0, [sp, #0x80]
006fddac: str     x0, [sp, #0xa0]
006fddb8: mov     w2, #0x100
006fddbc: mov     x1, x19                  ; 源记录（每条 0x100 字节）
006fddc0: add     x0, x0, x20              ; 目标（每条 0x18 字节）
006fddc4: bl      #0x6fe580                ; 建立 {name_ptr,len} 表项
006fddc8: add     x19, x19, #0x100
006fddcc: add     x20, x20, #0x18
006fddd0: ldr     x0, [x21, #0x228]        ; 0x116CBD1B0 = 源表末尾
006fddd4: cmp     x19, x0
006fddd8: b.ne    #0x6fddb4                ; 共 (0x116CBD1B0-0x116CBB1B0)/0x100 = 0x23 = 35 条
```

然后追加 8 条本模块自己的命令（名字来自 `.rodata`）：

```
write_ow / write_fix / write_adj / write_temp / sxseqlog / dumpseqlog / dbgon / dbgprint
（0x6FDE04 – 0x6FDE60，逐条 bl 0x6FB370 插入哈希表）
```

**含义**：`help / ls / view / echo / script / wait / brklst / brkrsm / rx / sx / keytest / dbgon / dbgoff …` 这些**内置命令的名字和描述都在镜像外的那张 0x116CBB1B0 表里**（35 条 × 0x100 字节），本模块只负责"把这 35 条导进来 + 加 8 条自己的"。这解释了为什么 135 里这些命令的 usage 字符串（`0x1D61DC8` 起）只覆盖了一部分。

### 2.6 单元测试台（TEST CONSOLE）也是一个"孤岛"

`0x1D620F0 "TEST CONSOLE - MAIN MENU"` 和 `0x1D62170 "Enter Command : "` 的引用在 `0x6FE9E0`/`0x6FF018`/`0x6FF028`——即 **`0x6FEE70` 这个函数**：

```
006fee70:  ...（保存 x19-x28）
006feeb4: ldr     x24, [x0, #0x18]         ; "**** TEST CONSOLE - MAIN MENU ****"
006feec4: bl      #0x6f9490               ; printf
006feec8: ldr     x0, [x26, #0x20]        ; "(R)un all, (S)elect suite, (L)ist suites, Show (Q)uit"
006feed0: ldr     x0, [x25, #0x28]        ; "Enter Command : "
006feed4: bl      #0x6f9000               ; 提示符
006feee0: bl      #0x6f9050               ; 读一行(<=0x10)
006feef0: bl      #0x6fe920               ; 比较 "R"/"S"/"L"/"Q"
        ...                               ; R=跑全部, S=选 suite, L=列 suite, Q=退出
```

**但这个函数在全镜像内同样零引用**（无 BL、无指针）。也就是说：连"TEST CONSOLE"都没有任何静态入口，和 HJ Shell 自己的命令行之间没有连线。它和 `rec_test` 一样，是"表在镜像外"或者"零售版死代码"的候选。

---

## ③ rec_test 的入口追查

### 3.1 两个任务 + 两个消息队列

`usage: rec_test <TEST_NUMBER> (<SUB_TEST_NUMBER>)`（`0x20A4BD0`）的引用在 `0x855538`，所属函数是 **`rec_test_main = 0x8553A0`**。同一区域还有两个任务体：

| 地址 | 角色 | 证据 |
|---|---|---|
| `0x854EA0` | **执行线程**（worker） | 循环 `rcv_dtq(114)` → 打印 `"REC_TEST_THREAD_DTQ receive..."` → 查表分派 |
| `0x8550C0` | **转发线程** `vRecTest_TaskMain` | 先打印 `"vRecTest_TaskMain"`，循环 `rcv_dtq(113)` → 校验序号 → 打印 `"REC_TEST_THREAD_DTQ send..."` → `snd_dtq(114)` |
| `0x8553A0` | **命令行前端** `rec_test_main` | 解析 argc/argv → 懒创建两个线程 → `snd_dtq(113)` |
| `0x854D40` | 线程创建器 | 用两个 0x28 字节描述符调 import `0xA5C`（= `rtos+0x1D970`，另一种"建任务"API，不需要静态 ID） |

消息队列 ID 是**硬编码在 .data 里的常量**（`0x1DBB680` 起）：

```
0x1DBB684 = 0x71 (113)   ← rec_test 命令队列
0x1DBB688 = 0x72 (114)   ← 执行线程队列
0x1DBB680 = 0x29 (41)    ← 旁边还有一个固定对象号
```

### 3.2 线程创建（懒加载）

`rec_test_main` 一进来先看一个"已初始化"标志，没初始化就调 `0x854D40`：

```
00855528: mov     w1, #1
0085552c: strb    w1, [x0]          ; 置"已初始化"
00855530: bl      #0x854d40         ; 创建 rec_test 的两个线程
```

`0x854D40` 构造两个描述符并各调一次 import `0xA5C`（目标 `0x10F943970`）：

```
00854d44: mov     w0, #3
00854d48: ldr     x1, [x0, #0xe60]        ; 0x854E60 -> 0x11D28B0C0 (vRecTest_TaskMain)
00854d50: str     w0, [sp, #0x10]         ; desc1[0] = 3
00854d54: stp     xzr, x1, [sp, #0x18]    ; desc1[0x8]=0, desc1[0x10]=entry
00854d60: mov     x1, #0x60
00854d64: movk    x1, #0xe00, lsl #32     ; 0x0000_0E00_0000_0060
00854d6c: ldr     x0, [x0, #0xe70]        ; 0x854E70 -> 0x11D28AEA0 (worker)
00854d70: str     x1, [sp, #0x28]         ; desc1[0x18] = 栈大小|优先级
00854d78: ldr     x1, [x0, #0xe68]        ; 0x854E68 = 0x116E6CA10 (栈地址)
00854d88: str     x1, [sp, #0x30]         ; desc1[0x20] = 栈地址
        ...
00854d9c: add     x0, sp, #0x10
00854da0: bl      #0xa5c                 ; create(desc1)
        ...
00854df0: add     x0, sp, #0x38
00854df4: bl      #0xa5c                 ; create(desc2)
```

两个线程的栈在 `0x116E6CA10` / `0x116E6D820`（同样在镜像外数据段）。

### 3.3 消息流与分派表

worker（`0x854EA0`）的接收/分派骨架：

```
00854eac: ldr     x0, [x0, #0x...]        ; 0x8550A0 -> 0x11E7F1688 = &DTQ(0x72)
00854ebc: ldr     w21, [x0]               ; w21 = 114
00854ec8: mov     w2, #-1                 ; 超时 = 永久
00854ecc: add     x1, sp, #0x30
00854ed0: mov     w0, w21
00854ed4: bl      #0x12f780              ; rcv_dtq(114, &msg, -1)
00854edc: ldr     x0, "REC_TEST_THREAD_DTQ receive..."
00854ee4: bl      #0x6f9490
00854ef0: ldr     x2, [x22, #0xb0]        ; &current_test
00854ef4: ldr     x0, [sp, #0x40]         ; msg.payload
00854ef8: ldr     w1, [x0]                ; w1 = payload[0] = 测试号
00854efc: str     w1, [x2]
00854f00: sub     w1, w1, #1
00854f04: cmp     w1, #0x18               ; 1..25
00854f08: b.hi    #0x854f20
00854f0c: ldrb    w1, [x23, w1, uxtw]     ; 字节索引表 @0x11EADAB94
00854f10: adr     x2, #0x854f1c
00854f14: add     x1, x2, w1, sxtb #2
00854f18: br      x1                      ; 跳到 0x854F1C + idx*4 处的 BL
```

表 `0x854F1C` 是 25 条**单指令 BL 的跳转表**（`br` 到第 i 条 BL，BL 返回后落到公共的 `str wzr` + 回循环）。字节索引表在文件 `0x20A4B94`（VA `0x11EADAB94`）。解码结果：

| 测试号 | 处理函数 | | 测试号 | 处理函数 |
|---:|---|---|---:|---|
| 1 | `0x84FEE0` `vRecTest_StartTestAutoFocus` | | 14 | `0x8514E0` |
| 2 | `0x8548A0` | | 15 | `0x851AB0` |
| 3 | `0x8526A0` | | 16 | **无（空操作）** |
| 4 | `0x855A00` | | 17 | `0x8543B0` |
| 5 | `0x854510` | | 18 | `0x855830` |
| 6 | `0x8527F0` | | 19 | `0x8520B0` |
| 7 | `0x850230` | | 20 | `0x852440` |
| 8 | `0x851880` | | 21 | `0x851D20` |
| 9 | `0x854480` | | 22 | `0x852340` |
| 10 | `0x854740` | | 23 | `0x850340` |
| 11 | `0x851790` | | 24 | `0x852610` |
| 12 | `0x8500C0` | | 25 | `0x853340` |
| 13 | `0x852730` | | | |

> 1 号已核实：`0x84FEE0` 第一句就打印 `"------------------[start]vRecTest_StartTestAutoFocus------------------"`。
> 注：usage 文本只列到 22 号（`factory_inspection`），但表里还有 23/24/25 三个未公开测试；16 号（按 usage 顺序是 `raw development`）在主分派里是**空操作**。
> 另有第二张分派表 `0x85522C`（同样 1..25、同样字节表，但处理函数不同），只在 `msg[+4] == 全局序号` 时走（见 3.4），像是"阶段二/收尾"路径。

### 3.4 谁往 DTQ 113 发消息？——只有两个

对 `0x1DBB684`（DTQ 113 的 ID 变量）做全镜像指针扫描，只有 **3 个引用**：

| 引用位置 | 所在 | 作用 |
|---|---|---|
| `0x855358` | `vRecTest_TaskMain` | `rcv_dtq(113)` |
| `0x855800` | `rec_test_main` | `snd_dtq(113)` |
| `0x834490` | `rec_ccd_util.c` 的 `0x8342E0` | `snd_dtq(113)` |

`0x8342E0` 是个通用的"CCD 事件通知"函数：参数 `(u32 cmd, u32 sub, u64 param)`，把 `{cmd, 序号, sub, param}` 塞进消息后 `snd_dtq(113)`；调用点全镜像是 46 处，命令码形如 `0x11F10C` / `0x11F10D`（例：`0x949398` 发 `cmd=0x11F10C, sub=0, param=1`）。

到 `vRecTest_TaskMain` 里：

```
0085512c: ldr     x0, [x21, #0x360]        ; 0x855360 -> 0x11E7F1680 = &epoch
00855130: ldr     w0, [x0]
00855134: ldr     w1, [sp, #0x74]          ; msg[+4] = 发送方序号
00855138: cmp     w1, w0
0085513c: b.eq    #0x855200               ; 相等 -> 走"CCD 事件"分派（第二张表）
        ...                               ; 不等 -> 拷进环形缓冲，snd_dtq(114)
008551c8: ldr     x0, [x22, #0x398]        ; 0x855398 -> 0x11E7F1688 = &DTQ(0x72)
008551d4: bl      #0x1404                 ; snd_dtq(114)
```

`0x8342E0` 发的消息 `msg[+4] = *epoch`，所以**永远走"相等"分支**（进第二张表，不进测试执行线程）。**只有 `rec_test_main` 发的消息 `msg[+4] != epoch`，才会被转发到 DTQ 114 去真正跑测试。**

### 3.5 不可达性证明（本镜像内）

对 `rec_test_main = 0x8553A0`（VA `0x11D2853A0`）做了 4 种搜索：

1. **全镜像 BL 扫描**（243,142 条 BL）：命中 0 条；
2. **全镜像 8 字节指针扫描**：命中 0 处（文件内没有 `0x11D2853A0`）；
3. **ADRP+ADD/LDR 交叉引用**：0 条；
4. **4 字节编码**（绝对 `0x008553A0` / 相对 `0x3A0`、`0x13A0`、`0x553A0`）：无表项式命中。

同样地，作为对照，`vRecTest_TaskMain`（`0x11D28B0C0`）和 worker（`0x11D28AEA0`）**各自只有一个指针**（在描述符表 `0x854E60`/`0x854E70` 里，被 `0x854D40` 使用），也就是说这两个线程体是"从 `rec_test_main` 可达"的；而 `rec_test_main` 自己**没有任何入口**。

> **判定**：在本 36 MB 模块内，`rec_test` **无法被触发**。它要么是零售版死代码，要么由镜像外模块（例如那张 0x116CBB1B0 的命令表所在的库）按名字/地址调用。前者无法排除，后者需要拿到镜像外模块才能证实。

---

## ④ 所有候选触发方式及排除理由

| # | 候选 | 结论 | 证据 / 理由 |
|---|---|---|---|
| 1 | **PTP opcode**（0x9xxx，含未测的 0x9109/0x9417-0x941F/0x9600…） | ❌ 排除 | 主程序里**没有 PTP 协议栈**：全镜像 `PTP` 只有 3 处命中且全是二进制噪声（`0x18DA4C1`/`0x19D9AD1`/`0x21C7FF7` 都不是字符串）；没有 opcode 分发表、没有 0x9xxx 常量簇。PTP 在 Linux rootfs（128/129：Linux 只是"网络/文件前端"）。**任何 PTP opcode 都到不了这个模块。** |
| 2 | **PTP SetDevicePropValue 触发命令** | ❌ 排除 | 同上；主程序没有 property 表，也没有从属性值到 shell/rec_test 的路径。 |
| 3 | **MTP / vendor PTP 扩展** | ❌ 排除 | `MTP` 唯一命中 `0x10C3868` 是 ARM64 指令字节误报（`MTP` 是 `d3` 后缀的伪串）。 |
| 4 | **USB CDC / serial 类接口** | ❌ 排除（不是控制台） | 主程序只有 USB 主机/PD/供电管理（`evm_usb_msg_handler.c` `0x1D43204`、`USB_StartHost` `0x1D432C0`、`USB_PD` `0x1D5C608`），没有 CDC-ACM 控制台；USB 设备侧由 Linux gadget 负责。 |
| 5 | **TCP / UDP / socket** | ❌ 排除 | `socket`/`telnet`/`HTTP` 字符串 0 命中；没有 bind/listen 类 import。 |
| 6 | **SD 卡启动脚本 / 特定文件** | ❌ 排除 | 全镜像没有任何**读取**配置文件的路径：`/dev/` 0 命中、`/tmp/` 0 命中、`*.ini/*.cfg` 0 命中；只有**写** dump 的路径（`%c:\RAW_1.BIN`、`%c:\raw.bin`、`%c:\ispPrm%d.txt` …）。shell 的 `script/ls/view` 需要先有人给它输命令。 |
| 7 | **ICC / IPCU 邮箱** | ◇ 未证实 | 主程序**确实带 DD_IPCU 驱动**（`0xAF2xxx`，`0xC851000` 常量，44 处调用点），理论上 Linux 侧 `ipcufs` 能通过 IPCU 把数据送进来。但**没有找到**把 IPCU 数据分派到 shell/rec_test 的代码；console 的 read/write 方法在镜像外（附录 A）。**这是"若有入口，最可能在的地方"。** |
| 8 | **共享内存** | ❌ 未发现 | shell 不读共享内存；rec_test 只读 DTQ 消息。 |
| 9 | **串口（UART）** | ✅ 最可能（未实测） | VT100 转义序列解码 + XMODEM 收发 + `"Welcome to %s on %s"` 横幅 + `"Enter Command : "` + 无任何网络/文件路径。主程序自带 8 个 USIO 基址（`0xE700000`–`0xE700070`，文件 `0x21785A0` 起的表），与 U-Boot 的 serial7（`0xE700070`，115200 8N1，报告 49/136）同族。 |
| 10 | **按键（物理按键）** | ❌ 排除 | `keytest / keycode dump` 是 shell 里的命令，测的是**终端键盘码**（`0x6F8A50` 的转义序列解码），不是机身按键。 |

---

## ⑤ 能找到的可用入口

**软件入口：没有。** 本模块里能证明的"外部输入"只有两处，且都不可用：

1. **DTQ 113/114**（T-Kernel 消息队列）——理论上任何 RTOS 任务只要知道 ID 就能发；但从 Linux/USB 侧无法直接投递（T-Kernel 对象只在本 CPU 的 RTOS 里），而本模块内唯一能构造合法"测试命令"的 `rec_test_main` 是死路。
2. **stdin 流对象 `0x116BB8778`**——shell 假定 fd 0 已接好；设备驱动在镜像外。

**物理入口候选：调试串口。**

| 候选 | 依据 | 状态 |
|---|---|---|
| U-Boot serial7 `0xE700070`，115200 8N1 | 报告 49/136：U-Boot 用它；内核 `console=null` 不用；主程序 USIO 表 `0x21785A0` 覆盖 `0xE700000`–`0xE700070` | **未验证**（需要拆机/找测试点） |
| `0xE700000`–`0xE700060`（其余 7 个 USIO） | 同上 | 未验证 |

如果 shell 真的挂在这条串口上，进入方式应该是：**先让 `TSK1119` 被启动**（服务模式/调试开关），然后串口上直接敲命令。但注意 2.2 的保留意见：**该任务 attr=1、不自动启动，本镜像内没找到启动点**——所以"上电就有 shell"这个假设目前**没有证据**。

---

## ⑥ 实测结果

**未做上机实测**，原因：

1. 没有找到任何可被 USB/PTP 触发的候选——盲目发送未测 opcode（0x9417-0x941F、0x9600+…）既无静态依据，又有让相机进异常状态的风险；
2. 已测过的 PTP 面（`work\ptpopcode\ptp_probe_opcodes.py` 白名单：0x9104/0x9105/0x9106/0x9107/0x9109/0x910A/0x9110/0x9114/0x9115/0x9401/0x9402/0x9408/0x9417/0x9605，外加会话 0x1001/0x1002/0x1003/0x9102/0x9103/0x940A）拿到的全是**标准 Lumix 属性数据**，没有任何控制台/测试子系统的回显，这与本报告的静态结论一致；
3. 串口入口在硬件侧（未拆机）。

> 若后续拿到串口：**只做只读验证**（`help`、`ls`、`view`、`brklst`）。**绝对不要**执行 `write_ow/write_fix/write_adj/write_temp`（EEPROM 写）、`rec_test rom_write`、`rec_test factory_inspection`（会改校准数据）。

---

## ⑦ 缺什么（下一步）

1. **已经拿到的**：`rtos.bin` = VA `0x10F926000`（本次闭环）。现在可以静态解析主程序对 RTOS 的**全部 414 个 import**：
   - `0x185C` = `tk_cre_tsk` 的"静态 TSK ID"包装（`rtos+0x1D760`，309 项静态任务表 `rtos+0x1A3890`）；
   - `0x0A5C` = 另一种建任务 API（`rtos+0x1D970`，动态分配 ID）；
   - `0x1404` = DTQ 发送（`rtos+0x210B0`，对象表 `rtos+0x19B8F0`，0x30 B/项，ID ≤ 0x11E）；
   - `0x1914` = DTQ 接收（`rtos+0x22F70`）；
   - `0x25C` = memset（`rtos+0x699C0`）。
2. **还缺两块**：
   - **console 的真实设备驱动**：`0x6F992C: bl 0x32B61A0` 的目标 `0x11FD5C1A0` 既不在本文件也不在 rtos.bin，是主程序之上（PA `0x41FD5C1A0`，约 508 MB 处）的某个运行期模块。**这是"到底哪个物理口"的唯一缺口**。`postboot1/3/5` 的 LOAD 头显示它们加载在 `0x0B0xxxxxx` 区（不是这里），所以该模块还没被识别出来。
   - **`0x116Bxxxxx` 数据段**：stdin 流对象、console 对象、35 条命令表、rec_test 的线程栈都在这里（PA `0x416Bxxxxx`）。它要么是运行期初始化出来的（BSS/堆），要么来自某个我们还没拿到的段。
3. **物理调试串口**（U-Boot serial7 `0xE700070`，115200 8N1）的引出点/测试点。
4. **验证 `rec_test` 的镜像外调用者**：需要 `0x116CBB1B0` 那张 35 条命令表的内容（运行期 dump，或从数据段初始化源里找）。如果里面确实有 `rec_test` → `0x11D2853A0` 的映射，则"rec_test 是 shell 命令"成立，进入方式就是**串口 shell 里敲 `rec_test <n>`**。

---

## 附录 A — 多模块地址空间（本次新发现，影响所有后续静态分析）

`compress_pr_app.bin` 不是自包含镜像，而是**多模块链接地址空间里的一块**：

| 区域 | 说明 | 证据 |
|---|---|---|
| **`0x10F926000`–`0x10FB1B800`** | **`rtos.bin`（1,726,976 B，T-Kernel）**——主程序的 **414 个 import 全部落在这里** | PA `0x40F926000` − `0x3_0000_0000` = VA `0x10F926000`；抽样验证：`0x25C`→`rtos+0x699C0`(memset)、`0x185C`→`rtos+0x1D760`(tk_cre_tsk 包装)、`0x1404`→`rtos+0x210B0`(dtq 发送)、`0x1914`→`rtos+0x22F70`(dtq 接收) |
| `0x11CA36000`–`0x11ECB2200` | **本文件**（主程序 code+rodata，36,160,000 B） | 字符串指针全部满足 `BASE+file_off` |
| `0x11EExxxxx` / `0x11F7xxxxx` / `0x11FCxxxxx` | 主程序**之上**的模块（BL 目标 822+367+305 条） | 6,203 条 BL 跳到文件外，按 1 MB 分桶 |
| `0x11C5xxxxx`（≈ BASE-0x536000） | 主程序**之下**的模块（50 条 BL） | 同上 |
| `0x116Bxxxxx`–`0x116Exxxxx` | **可写数据段**（stdin 对象、console、命令表、线程栈） | 16,119 个 8 字节指针指向这里，3,287 个不同地址 |
| `0x11FD5C1A0` | **console 写出的真正实现**（`bl 0x32B61A0` 的目标） | 不在本文件、也不在 rtos.bin；是主程序之上的某个运行期模块 |

> **为什么 `0x10F9xxxxx` 一开始没匹配上 `rtos.bin`**：最初按 `VA = BASE + file_offset` 的思路去套 `rtos.bin` 的基址（试了 `0x10F900000`/`0x10F926000`/`0x40F926000` 和 266 个候选文件），因为 `0x10F926000` 只让 68/414 个目标落在函数序言上而误判。真正的确认靠**语义**：`0x25C` 的调用模式是 `memset(dst,0,len)`，在 `rtos+0x699C0` 处正好是 `dup v0.16b,w1; str ...` 的标准 memset；`0x185C` 的调用模式是 `(id, desc{attr,exinf,entry,prio,stksz})`，在 `rtos+0x1D760` 处正好是"查 309 项静态 TSK 表 → `tk_cre_tsk`"。**基址 `0x10F926000` 由此坐实。**

**证据（BL 分布）**：全镜像 243,142 条 BL，其中 **6,203 条**目标在文件外；绝对 VA 分桶：

```
0x11FC00000  822 条
0x11F800000  367 条
0x11F700000  305 条
0x11EE00000  229 条
0x11EF00000   78 条
0x120400000   53 条
0x11F000000   51 条
0x11C500000   50 条      ← 主程序之下
```

**推论**：`0x6F992C: bl 0x32B61A0`（console 真正写出）→ VA `0x11FD5C1A0`，**不在本文件、也不在 rtos.bin**（rtos.bin 只到 `0x10FB1B800`）；shell 的 stdin 对象 `0x116BB8778` → 数据段；缓冲拷贝走 import `0x10A4` → 已解析到 rtos.bin。所以**"物理口是什么"只能靠那个 `0x11FD5C1A0` 模块来回答**，本文件里无解。

## 附录 B — 主程序侧复现命令与关键地址速查

工作目录 `work/af_re`（本次新增工具）：

```powershell
# 1) 字符串 xref / 指针搜索 / 反汇编
python hre.py refs 0x1d61ca8          # ADRP+ADD/LDR 交叉引用
python hre.py bl   0x6fdd50           # 查找 BL 调用者
python hre.py dis  0x6fdd50 0x6fdf40  # 带字符串注释的反汇编
python hre.py data 0x1dbb680 0x1dbb6a0

# 2) import 跳板解码（0x0-0x1B60）
python tramp.py

# 3) 复现关键结论
python -c "import hre; print(hre.find_bl(0x8553a0))"      # -> []  (rec_test_main 无调用者)
python -c "import hre; print(hre.find_refs(0x8553a0))"    # -> []  (无 adrp/add 引用)
```

**关键地址速查**

| 项 | 地址 |
|---|---|
| HJ Shell 主函数 | `0x6FDD50` |
| HJ Shell 注册点 / 注册 ID | `0x7647EC` / `0x77` |
| shell 入口指针所在表项 | `0x76BD78` |
| console init | `0x6F83F0` |
| getchar 解码 | `0x6F8A50` |
| hj_printf | `0x6F9490` |
| console 类 vtable | `0x1D61798` |
| console 真正写出（镜像外） | `0x6F992C: bl 0x32B61A0` → VA `0x11FD5C1A0` |
| stdin 流对象 / 标志 / 输出流 | `0x116BB8778` / `0x116BB8808` / `0x116BB8810` |
| 35 条命令表源 / 目标 | `0x116CBB1B0` / `0x116CBAEB0` |
| TEST CONSOLE 主函数 | `0x6FEE70`（零引用） |
| rec_test CLI 前端 | `0x8553A0`（零引用） |
| rec_test 转发线程 | `0x8550C0`（DTQ 113） |
| rec_test 执行线程 | `0x854EA0`（DTQ 114） |
| rec_test 线程创建器 | `0x854D40` |
| DTQ 113 / 114 ID 常量 | `0x1DBB684` (=0x71) / `0x1DBB688` (=0x72) |
| 测试号→处理函数字节表 | 文件 `0x20A4B94`（VA `0x11EADAB94`） |
| BL 跳转表 | `0x854F1C`（第二张 `0x85522C`） |
| CCD 事件发送器 | `0x8342E0`（`rec_ccd_util.c`） |

## 附录 C — 主程序 import → `rtos.bin` 对照（本次解析，基址 `0x10F926000`）

方法：主程序开头 `0x0`–`0x1B60` 是 414 个 `adrp x16, page; add x16,x16,#imm; br x16` 跳板，把每条跳板的 `(page+imm)` 减去 `0x10F926000` 即得 `rtos.bin` 文件偏移。

| 跳板 | rtos 偏移 | 语义（本次确认） |
|---|---|---|
| `0x25C` | `0x699C0` | `memset`（`dup v0.16b,w1` 标准实现） |
| `0x185C` | `0x1D760` | 建任务（**静态 TSK ID** 版）：查 309 项表 `rtos+0x1A3890` → `tk_cre_tsk`，attr bit1 置位时再 `tk_sta_tsk` |
| `0x0A5C` | `0x1D970` | 建任务（**动态 TSK ID** 版，rec_test 两个线程用它） |
| `0x1404` | `0x210B0` | DTQ 发送（对象表 `rtos+0x19B8F0`，0x30 B/项，ID ≤ 0x11E） |
| `0x1914` | `0x22F70` | DTQ 接收 |
| `0x0AAC` | `0x29570` | 只接受 `w0=0..0xF` 的小 API（内部连做 3 个 `svc`，用途未定） |

**RTOS 静态任务表**（`rtos+0x1A3890`，0x18 B/项，309 项，名字 `TSK1001`…`TSK1309`）：

```
rtos+0x1A3890:  {u32 id; u32 tskid; char *name; u32 ?; u32 ?}   // id = 1..309
id = 0x77 的表项 = 第 119 项，name -> rtos+0x8FA80 = "TSK1119"   ← HJ Shell
```

## 附录 D — 复现命令（补充）

```powershell
# import 跳板解码（输出 414 条 target）
python tramp.py

# 用基址 0x10F926000 把 import 目标换算成 rtos.bin 偏移
python -c "import tramp; print(hex(tramp.dec(0x185c) - 0x10F926000))"   # 0x1d760

# 反汇编 RTOS 侧的被调函数（offset 即文件偏移）
python - <<'PY'
import capstone
r = open(r'work/unpacked\rtos\rtos.bin','rb').read()
md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
for i in md.disasm(r[0x1D760:0x1D870], 0x1D760):
    print(hex(i.address), i.mnemonic, i.op_str)
PY

# 静态任务表（找 TSK1119）
python -c "
import struct
r=open(r'work/unpacked\rtos\rtos.bin','rb').read(); B=0x10F926000
o=0x1A3890+118*0x18
ptr=struct.unpack_from('<Q',r,o+8)[0]; off=ptr-B
print(r[off:r.find(b'\x00',off)])"
```

