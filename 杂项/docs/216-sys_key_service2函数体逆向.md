# 216 · `sys_key_service2.c` 函数体逆向：转盘/按键服务与键位掩码表

> 日期：2026-12-02（18:20 起，18:40 恢复续做）
> 对象：Panasonic DC-S5M2X（MC8223X）`compress_pr_app.bin`
> 性质：**纯静态分析**。本轮不碰相机、不按键、不插 USB。
> 证据口径：
> **【直证】** = 本轮直接读到的字节/反汇编/表；**【实机】** = 引用既有报告的真机结果；**【推断】** = 由证据推理。
> 地址口径：`compress_pr_app.bin`（36,160,000 B）**VA = 0x1_1CA36000 + 文件偏移**。
> 例：文件 `0x95A970` → VA `0x11D390970`。

---

## ① 一句话结论

**函数体挖出来了、键位掩码表也挖出来了；但结论与此前的假设相反：`sys_key_service2.c` 不是"服务模式组合键判定"模块，而是"转盘/编码器 + 模式盘（MFA）事件服务"模块。**

三条硬结论：

1. **【直证】`sys_key_service2.c` 在整个 36 MB 镜像里只有一个函数、一个日志点**：
   - 唯一引用点 `0x95AFBC`，日志行号 `0x10A7`，消息 `"MFA Mode Dial Not Support"`；
   - 函数体 = `0x95A970–0x95C5D0`（**VA `0x11D390970–0x11D3925D0`**，7,264 B，1,816 条指令）；
   - 函数体逐条读过：它处理的是**事件类型（`[x0+0x39] & 0x60`）→ 转盘号（`[sys+0x4D34]` = 0–0xB）→ 方向脉冲（`[x0+0x14]` 的成对 bit）→ 计数/上报 → 模式盘位置（`[x0+0x3F]`）**。**全函数没有一处把两个键位 bit 做"同时按下"判定。**

2. **【直证】键位掩码表在 `0x1D34D20`（VA `0x11E76AD20`）**，每项 `{u64 mask; char *name}`：
   - **`KEY_PLAY = 0x20`（bit5）**、**`KEY_AF_AE_LOCK = 0x400`（bit10）**、`KEY_Q_MENU = 0x2000`、`KEY_DISPLAY = 0x40`、`KEY_DELETE = 0x80`、`KEY_SHUTTER_HALF = 0x100`、`KEY_SHUTTER_FULL = 0x200` …
   - 表里**没有 `KEY_AF_ON` 这个名字**；S5II 世代的 AF-ON 实体键在固件内部沿用旧名 `KEY_AF_AE_LOCK`。
   - ⇒ "PLAY + AF-ON"如果按位判，就是 **`0x20 | 0x400 = 0x420`**。这个数在代码里**搜不到作为掩码**（`0x420` 不是合法 AND 立即数；`MOVZ #0x420` 的 9 处全部是日志行号/无关阈值，逐处核过）。

3. **【直证 + 实机】服务模式判定不在这个模块里**：
   - "Not Service Mode" 那条日志属于 **`sys_service2.c`**（`0x96E050`，行号 `0x6660`），判的是全局字节 `*0x1172C7B44`；该字节的"置 1"写入点 `0x96D810` 只被 `evm_mente.c` 里 5 个"模式设置"小函数尾调用，且那 5 个函数的触发源是 **外部 IPC/ICC 报文读取**（`0x32BA910`，目标在 compress_pr 之外），不是按键。
   - 全镜像没有任何 `(keys & 0x420) == 0x420`、也没有 `tst #0x20`+`tst #0x400` 成对判定能追到服务模式路径。
   - ⇒ **【推断·强】"PLAY+AF-ON 开机"的判定要么在副 MCU 固件里，要么走的是启动期 GPIO/门铃（doorbell）路径，而不是 compress_pr 的按键服务模块。**

### 对关键问题的直答

| 问 | 答 |
|---|---|
| ① 读出来的掩码，和 S5M2X 实测的 `Play + AF-ON` 对得上吗？ | **名字和位对得上**：`KEY_PLAY=0x20`、`KEY_AF_AE_LOCK=0x400`，组合 `0x420`；**但"同时按住"的判定代码不在 `sys_key_service2.c`，也不在 compress_pr 的任何"两 bit 联合"分支里**（`0x420` 甚至不是合法 AND 立即数）。所以：**代码能解释"这两个键"，不能解释"这两个键同时按住会进服务模式"**——后者在别处（副 MCU 最可能）。 |

---

## ② 函数定位

### 2.1 先纠一处地址（此前记录的 0x20B9008）

**【直证】** 模块名字符串实际从 **文件 `0x20B9000`（VA `0x11EAEF000`）** 开始：

```
0x20B9000  73 79 73 5f 6b 65 79 5f 73 65 72 76 69 63 65 32   "sys_key_service2"
0x20B9010  2e 63 00 00 00 00 00 00                            ".c\0\0\0\0\0\0"
0x20B9018  4d 46 41 20 4d 6f 64 65 20 44 69 61 6c ...          "MFA Mode Dial Not Support"
```

此前记录写的 `0x20B9008` 是串内 +8 的位置（正好落在 `"service2.c"` 的 `s` 上），不是串首；不影响结论，但标注要更正。

### 2.2 唯一代码引用点

**【直证】** 对全镜像做"字面量池 → 串指针"的完整扫描（`work/svckey/scan2.py`），目标串 `0x11EAEF000` 在整个镜像中**只被加载一次**：

```
0x95AFB4: mov   w3, #0x10A7                 ; 行号 4263
0x95AFB8: adrp  x0, #0x95C000
0x95AFBC: ldr   x2, [x0, #0x630]            ; *0x95C630 = 0x11EAEF000 → "sys_key_service2.c"
0x95AFC0: adrp  x0, #0x95C000
0x95AFC4: ldr   x1, [x0, #0x638]            ; *0x95C638 = 0x11EAEF018 → "MFA Mode Dial Not Support"
0x95AFC8: mov   w0, #0
0x95AFCC: bl    #0x98B450                   ; 日志函数(0, msg, file, line)
```

两个池条目在 `0x95C630/0x95C638` 相邻，正是"文件 + 消息"成对。⇒ **`sys_key_service2.c` 这个文件在本镜像里只有一个日志点**，反推该文件只有一个函数（或只有这一个函数带日志）。这直接否掉了此前记录 的"模块名字符串无字面量池引用"——它其实有，只是报告把串首地址当成了 `0x20B9008` 去查，差了 8 字节。

### 2.3 函数边界

**【直证】** 以 `0x95AFBC` 为锚点向上/向下扫：

- 向上：`0x95A970` 是最近的 `stp x19, x20, [sp, #-0x70]!` 序言，且 `0x95A96C` 之前是一段字面量池/数据（`udf`），⇒ 函数入口 = **`0x95A970`**。
- 向下：`0x95C5C0` 是 `b #0x95C41C`（回跳到函数内公共尾巴），随后 `0x95C5C4/0x95C5C8/0x95C5CC` 是 3 条 `nop`，`0x95C5D0` 开始是字面量池（`0x0000000100000000` 这类非指令数据）⇒ 函数结束 = **`0x95C5D0`**。
- 区间内**没有第二个序言**（`0x95A970–0x95C000` 全扫，只有这一个 `stp ... [sp,#-...]!`）。

| 项 | 值 |
|---|---|
| 文件偏移 | `0x95A970 – 0x95C5D0` |
| VA | `0x11D390970 – 0x11D3925D0` |
| 大小 | `0x1C60` = **7,264 B** |
| 指令数 | **1,816**（`dd.py` 逐条列出，含 nop；文件亦为 1,816 行） |
| 参数 | `x0` = 事件结构指针，`x1` = 上下文指针 |
| 完整反汇编 | `work/svckey/dis_sys_key_service2_full.txt`（1,816 行） |

> 说明：本节把"函数"和"文件"当同一件事，是因为该文件只有一个日志点；若同文件另有不带日志的小函数，从静态上无法与主函数区分，但从 1,816 条指令的规模看，主导逻辑已经全部在 `0x95A970` 内。

> 建议符号名：`sys_key_service2_event_handler`（输入设备事件翻译器）。

---

## ③ 完整反汇编（骨架 + 全量文件）

> 全量 1,816 行在 `work\svckey\dis_sys_key_service2_full.txt`。下面给出**能读懂控制流的全部关键块**，按地址顺序。

### 3.1 入口与"事件类型"分派（`0x95A970–0x95A9FC`）

```asm
0095a970: stp   x19, x20, [sp, #-0x70]!
0095a974: mov   x20, x0                 ; x20 = 事件结构
0095a978: add   x0, sp, #0x58
0095a97c: str   x21, [sp, #0x10]
0095a980: str   x30, [sp, #0x40]
0095a984: mov   x21, x1                 ; x21 = 上下文
0095a988: mov   w1, #-1
0095a98c: bl    #0x62D390               ; 构造/清零局部结构 (sp+0x58)
0095a990: ldrb  w0, [sp, #0x5b]
0095a994: and   w0, w0, #0x3f
0095a998: strb  w0, [sp, #0x5b]
0095a99c: ldrb  w0, [sp, #0x5c]
0095a9a0: and   w0, w0, #0xfffffffe
0095a9a4: strb  w0, [sp, #0x5c]
0095a9a8: mov   x1, #0
0095a9ac: add   x0, sp, #0x58
0095a9b0: bl    #0x62D310               ; 取/比较当前输入状态
0095a9b4: tst   w0, #0xff
0095a9b8: b.ne  #0x95ad30               ; 无变化 → 走公共尾
0095a9bc: ldrb  w0, [x20, #0x39]
0095a9c0: and   w0, w0, #0x60           ; ★ 事件类型 = 高 2 位
0095a9c4: cmp   w0, #0x60
0095a9c8: b.eq  #0x95aee0               ; 0x60 = 按下/长按?
0095a9cc: cmp   w0, #0x20
0095a9d0: b.eq  #0x95af58               ; 0x20 = 短按?
0095a9d4: adrp  x19, #0x95c000           ; 0x00 = 默认分支
0095a9d8: ldr   x0, [x19, #0x608]        ; 全局 *0x10FA663E6（系统状态字节）
0095a9dc: ldrb  w1, [x0]
0095a9e0: cmp   w1, #0x69
0095a9e4: mov   w0, #0x81
0095a9e8: ccmp  w1, w0, #4, ne
0095a9ec: b.ne  #0x95ae80               ; 不是 0x69/0x81 → 退出
0095a9f0: stp   x22, x23, [sp, #0x18]
0095a9f4: stp   x24, x25, [sp, #0x28]
0095a9f8: ldr   w0, [x20, #4]
0095a9fc: tbnz  w0, #0xb, #0x95af1c     ; 标志 bit11
```

### 3.2 转盘/编码器主循环（`0x95AA00–0x95AC40`，12 个转盘号）

```asm
0095aa00: adrp  x22, #0x95c000
0095aa04: ldr   x23, [x22, #0x610]       ; x23 = *0x116092920（系统输入结构）
0095aa08: add   x23, x23, #4, lsl #12
0095aa0c: ldrb  w0, [x23, #0xd34]        ; ★ 转盘号 = [sys+0x4D34]
0095aa10: cbz   w0, #0x95ae64            ; 0 = 无
0095aa14: cmp   w0, #1
0095aa18: b.eq  #0x95b508
0095aa1c: cmp   w0, #4
0095aa20: b.ne  #0x95aa70
0095aa24: ldr   w0, [x20, #0x14]         ; ★ 方向位图
0095aa28: tbnz  w0, #3, #0x95b97c        ; bit3 = 正向
0095aa2c: tbz   w0, #2, #0x95ae70        ; bit2 = 反向（都没有则退出）
0095aa30: ldrsb w0, [x20, #0x43]         ; 脉冲数
0095aa34: bl    #0x11F4
0095aa38: mov   w25, w0
0095aa3c: mov   w23, #0
0095aa40: cbz   w0, #0x95c31c
0095aa44: ldr   x24, [x22, #0x610]
0095aa48: add   x24, x24, #4, lsl #12
0095aa50: ldrh  w0, [x24, #0xd40]        ; ★ 该转盘的步进计数
0095aa54: sub   w0, w0, #1
0095aa58: strh  w0, [x24, #0xd40]
0095aa5c: bl    #0x5FF800                ; 让出/节拍
0095aa60: add   w23, w23, #1
0095aa64: cmp   w25, w23
0095aa68: b.ne  #0x95aa50
...
```
同一模式对转盘号 **4,5,6,7,8,9,0xA,0xB** 各重复一次，方向 bit 成对出现：

| 转盘号 | 方向 bit | 步进计数偏移 |
|---|---|---|
| 4 | bit2 / bit3 | `+0xD40` |
| 5 | bit3 / bit2 | `+0xD42` |
| 6 | bit0 / bit1 | `+0xD44` |
| 7 | bit1 / bit0 | `+0xD46` |
| 8 | bit0x1A / bit0x1B | `+0xD48` |
| 9 | bit0x1B / bit0x1A | `+0xD4A` |
| 0xA | bit0 / bit1 | （走 `0xd34==0xA` 分支） |
| 0xB | bit1 / bit0 | 同上 |

> 每个转盘 = 一对方向 bit + 一个 u16 计数器。这解释了模块名里的 "key"：**转盘在松下体系里也是"键"（rotary key）**。

### 3.3 模式盘（MFA Position）分支与"不支持"日志（`0x95AF74–0x95AFD8`）

```asm
0095af74: ldrb  w0, [x20, #0x3f]         ; 新位置
0095af78: ldrb  w1, [x21, #0x3f]         ; 旧位置
0095af7c: cmp   w1, w0
0095af80: b.eq  #0x95ad30                ; 没变 → 退出
0095af84: cmp   w0, #0x13                ; 0x13 = MODE_DIAL_SCENE
0095af88: b.eq  #0x95bee0
0095af8c: b.hi  #0x95b574
0095af90: cmp   w0, #0xd                 ; 0x0D = MODE_DIAL_MOVIE
0095af94: b.eq  #0x95bebc
0095af98: b.hi  #0x95bc54
0095af9c: cmp   w0, #9                  ; 0x09 = MODE_DIAL_CREATIVE_CONTROL
0095afa0: b.eq  #0x95bea8
0095afa4: cmp   w0, #0xb                 ; 0x0B = MODE_DIAL_P  ★
0095afa8: b.eq  #0x95be94
0095afac: cmp   w0, #3
0095afb0: b.eq  #0x95bef4
0095afb4: mov   w3, #0x10a7             ; ★ 行号 4263
0095afb8: adrp  x0, #0x95c000
0095afbc: ldr   x2, [x0, #0x630]         ; "sys_key_service2.c"
0095afc0: adrp  x0, #0x95c000
0095afc4: ldr   x1, [x0, #0x638]         ; "MFA Mode Dial Not Support"
0095afc8: mov   w0, #0
0095afcc: bl    #0x98B450
0095afd0: ldr   x0, [x19, #0x608]
0095afd4: ldrb  w1, [x0]
0095afd8: b     #0x95ae98
```

**这就是全文件唯一的日志点**：模式盘位置不是 `{3, 9, 0xB, 0xD, 0x13}` 且不在"其他档位公共分支"时，报 `MFA Mode Dial Not Support`。`0xB` 正好是下面 ⑤ 节表里的 **MODE_DIAL_P**。

### 3.4 键位 bit → 事件（`0x95C4A0–0x95C5C0`）

函数尾部是一张 **"单键 bit → 发事件"** 的直线表（正好印证掩码表的 bit 定义）：

```asm
0095c4a0: mov   w0, #0x2000            ; KEY_Q_MENU
0095c4a4: mov   w1, #6
0095c4a8: bl    #0x959830              ; 发键事件(bit, 6)
0095c4ac: b     #0x95ac74
0095c4b0: mov   w0, #0x1000            ; KEY_KURU_PON
...
0095c4c0: mov   w0, #0x800             ; KEY_MOVIE
0095c4d0: mov   w0, #0x400             ; KEY_AF_AE_LOCK
0095c4e0: mov   w0, #0x200             ; KEY_SHUTTER_FULL
0095c4f0: mov   w0, #0x100             ; KEY_SHUTTER_HALF
0095c500: mov   w0, #0x80              ; KEY_DELETE
0095c510: mov   w0, #0x40              ; KEY_DISPLAY
```

⇒ 这些数就是"键位掩码"，与 `0x1D34D20` 表逐项一致。**但注意：这里每个分支只处理一个 bit，全表没有任何"两个 bit 同时"的分支。**

### 3.5 公共尾（`0x95C41C`）

```asm
0095c41c: adrp  x0, #0x95c000
0095c420: ldr   x1, [x0, #0x610]
0095c424: ldr   x0, [x22, #0x648]        ; 0x10F850000
0095c428: add   x0, x0, #0x18, lsl #12   ; +0x18000
0095c42c: ldrh  w3, [x0, #0x888]         ; 读 32 位状态（两半）
0095c430: ldrh  w2, [x0, #0x88a]
0095c434: orr   x2, x3, x2, lsl #16
0095c438: add   x0, x1, #4, lsl #12
0095c43c: str   w2, [x0, #0xd3c]         ; 存回 sys+0xD3C
0095c440: bl    #0x5FF800
0095c444: b     #0x95b30c
```

### 3.6 调用统计（`bl` 目标）

| 次数 | 目标 | 推断用途 |
|---|---|---|
| 101 | `0x959830` | 发键/转盘事件（见 3.4） |
| 22 | `0x5FF800` | 任务让出/节拍 |
| 20 | `0x11F4` | 脉冲数换算 |
| 16 | `0x96C5D0` | 进入 `sys_service2.c` 的状态机（跳转表分发） |
| 12 | `0x959FF0` | 转盘状态更新 |
| 9 | `0x964FE0` | 同上 |
| 1 | `0x98B450` | 日志（"MFA Mode Dial Not Support"） |

**结论性观察：1,816 条指令里没有一处读"两个键是否同时按下"，没有 hold 计时器（没有 500 ms 类常量），也没有任何"服务模式"字样或对 `0x1172C7B44` 的访问。** 这是一个纯输入设备（转盘 + 模式盘）事件翻译器。

---

## ④ 按键掩码与状态机

### 4.1 按键状态的载体（重要新发现）

**【直证】** 系统输入结构里有一份 16 位输入状态，来源与镜像：

```
0x966130: ldr   x1, [x1, #0xDE0]      ; x1 = *0x966DE0 = 0x10F870000（sub-MCU/USIO 输入区）
0x966134: add   x1, x1, #0x1E, lsl #12
0x966138: ldrh  w2, [x1, #0x4C]       ; ★ 读 0x10F871E04C 的 16 位
0x96613c: adrp  x1, #0x966000
0x966140: ldr   x1, [x1, #0xDD8]      ; *0x966DD8 = 0x1172C7B0C
0x966144: strh  w2, [x1]              ; ★ 镜像到全局 0x1172C7B0C
```

**位 0–13 的语义**（与 ⑤ 节掩码表前 14 项逐位一致，这是把"寄存器 word"与"键名表"扣上的关键证据）：

| bit | mask | 键名 |
|---|---|---|
| 0 | 0x0001 | KEY_LEFT |
| 1 | 0x0002 | KEY_RIGHT |
| 2 | 0x0004 | KEY_UP |
| 3 | 0x0008 | KEY_DOWN |
| 4 | 0x0010 | KEY_CENTER |
| 5 | 0x0020 | **KEY_PLAY** |
| 6 | 0x0040 | KEY_DISPLAY |
| 7 | 0x0080 | KEY_DELETE |
| 8 | 0x0100 | KEY_SHUTTER_HALF |
| 9 | 0x0200 | KEY_SHUTTER_FULL |
| 10 | 0x0400 | **KEY_AF_AE_LOCK（= AF-ON）** |
| 11 | 0x0800 | KEY_MOVIE |
| 12 | 0x1000 | KEY_KURU_PON |
| 13 | 0x2000 | KEY_Q_MENU |

### 4.2 优先级编码器 `0x95EC50`（把"按了哪个键"翻成事件码）

```asm
0095ec50: adrp  x0, #0x95e000
0095ec54: ldr   x0, [x0, #0xd10]      ; *0x1172C7B0C
0095ec58: ldrh  w0, [x0]              ; 16 位键位图
0095ec5c: tbnz  w0, #0,  0x95eca4     ; → 4
0095ec60: tbnz  w0, #1,  0x95ec9c     ; → 5
0095ec64: tbnz  w0, #2,  0x95ecb4     ; → 3
0095ec68: tbnz  w0, #3,  0x95ecbc     ; → 1
0095ec6c: tbnz  w0, #6,  0x95ecac     ; → 8
0095ec70: tbnz  w0, #4,  0x95ecc4     ; → 6
0095ec74: tbnz  w0, #5,  0x95ecd4     ; → 7   ★ PLAY
0095ec78: tbnz  w0, #7,  0x95ecdc     ; → 9
0095ec7c: tbnz  w0, #8,  0x95eccc     ; → 0xA
0095ec80: tbnz  w0, #9,  0x95ece4     ; → 0xB
0095ec84: tbnz  w0, #0xa, 0x95ecec    ; → 0xC  ★ AF
0095ec88: tbnz  w0, #0xb, 0x95ecf4    ; → 0xD
0095ec8c: tbnz  w0, #0xc, 0x95ed04    ; → 0xE
0095ec90: tbnz  w0, #0xd, 0x95ecfc    ; → 0xF
0095ec94: mov   w0, #0
0095ec98: b     #0x95ebd0             ; 上报
```

**编码是"按 bit 优先级取一个"**，所以它天生只能表达"某一个键"，**不能表达组合**。这从机制上解释了为什么 `compress_pr` 里找不到组合键判定：

- 要么组合在**副 MCU** 里先被合成成一个"特殊键/状态位"；
- 要么组合判定根本不在 RTOS 应用层。

### 4.3 `sys_key_service2.c` 的状态机（三段式）

```
┌─ 入参: x0 = 事件结构, x1 = 上下文
│
├─ 阶段 1: 类型 = [x0+0x39] & 0x60
│    0x60 → 0x95AEE0 分支
│    0x20 → 0x95AF58 分支
│    0x00 → 主路径（还要过系统状态字节 == 0x69/0x81）
│
├─ 阶段 2: 转盘号 = [sys+0x4D34]（0..0xB）
│    每个号: 方向 bit 对 → 脉冲数 [x0+0x43]/[x0+0x42]/[x0+0x40]
│              → 步进计数 (sys+0xD40..0xD4A) 加减
│              → 0x5FF800 节拍 → 0x959830 上报
│
└─ 阶段 3: 模式盘位置 = [x0+0x3F]（新） vs [x1+0x3F]（旧）
     改变时按 {3, 9, 0xB, 0xD, 0x13} 分派；否则报 "MFA Mode Dial Not Support"
```

### 4.4 时间窗：没有

**【直证】** 1,816 条指令中没有：
- 没有"按住 N ms"的比较（无 500/1000/2000 一类常量与计时器配对）；
- 没有"开机后 N ms 内有效"的窗口判断；
- 没有对 `0x1172C7B44`（服务模式字节）的读写。

⇒ **此前记录 问的"时间窗"在这个模块里不存在。** 若真机上有"按早了/按晚了"的体感，来源只能是副 MCU 的电源时序或另一个模块。

---

## ⑤ 键码枚举（本轮最大收获）

### 5.1 键位掩码表：`0x1D34D20`（VA `0x11E76AD20`）

表结构 **`{u64 mask; char *name}`，16 B/项**，项数与地址如下（前 14 项就是 4.1 的 16 位键位图；后面是第二组设备）：

| 项地址 | mask | 名字 |
|---|---|---|
| 0x1D34D20 | 0x00000004 | KEY_UP |
| 0x1D34D30 | 0x00000008 | KEY_DOWN |
| 0x1D34D40 | 0x00000001 | KEY_LEFT |
| 0x1D34D50 | 0x00000002 | KEY_RIGHT |
| 0x1D34D60 | 0x00000010 | KEY_CENTER |
| **0x1D34D70** | **0x00000020** | **KEY_PLAY** |
| 0x1D34D80 | 0x00000040 | KEY_DISPLAY |
| 0x1D34D90 | 0x00000080 | KEY_DELETE |
| 0x1D34DA0 | 0x00000100 | KEY_SHUTTER_HALF |
| 0x1D34DB0 | 0x00000200 | KEY_SHUTTER_FULL |
| 0x1D34DC0 | 0x00000800 | KEY_MOVIE |
| **0x1D34DD0** | **0x00000400** | **KEY_AF_AE_LOCK** |
| 0x1D34DE0 | 0x00002000 | KEY_Q_MENU |
| 0x1D34DF0 | 0x00004000 | KEY_LCD_EVF |
| 0x1D34E00 | 0x00008000 | KEY_FILM |
| 0x1D34E10 | 0x00010000 | KEY_LPSW |
| 0x1D34E20 | 0x00020000 | KEY_AF_MF |
| 0x1D34E30 | 0x00000000 | KEY_IA（无位） |
| 0x1D34E40 | 0x00080000 | KEY_FUNCTION_1 |
| 0x1D34E50 | 0x00100000 | KEY_FUNCTION_2 |
| 0x1D34E60 | 0x00200000 | KEY_FUNCTION_3 |
| 0x1D34E70 | 0x00400000 | KEY_FUNCTION_4 |
| 0x1D34E80 | 0x80000000 | KEY_FUNCTION_5 |
| 0x1D34E90 | 0x00800000 | KEY_ISO |
| 0x1D34EA0 | 0x01000000 | KEY_WB |
| 0x1D34EB0 | 0x02000000 | KEY_EXPOSE |
| 0x1D34EC0 | 0x00001000 | KEY_KURU_PON |
| 0x1D34ED0 | 0x04000000 | CONTROL_DIAL_LEFT |
| 0x1D34EE0 | 0x08000000 | CONTROL_DIAL_RIGHT |
| 0x1D34EF0 | 0x10000000 | ZOOM_LEVER_WIDE |
| 0x1D34F00 | 0x20000000 | ZOOM_LEVER_TELE |
| 0x1D34F10 | 0x40000000 | KEY_STROBO_POP_UP |

> 第一组（键）到 `0x1D34F10` 结束；`0x1D34F20` 起是**另一组设备**，mask 从 0x1 重新开始（前/后/控制盘、握把盘、功能杆、Wi-Fi、OIS……），**不能与键位组混用**。

**⇒ 关键推论：`PLAY + AF-ON` 若按"键位同时按下"判，掩码就是 `0x20 | 0x400 = 0x420`。**

### 5.2 模式盘表：`0x1D35170` 起（同一张表的后半段）

| 项地址 | 值 | 名字 |
|---|---|---|
| 0x1D35170 | 0x16 | MODE_DIAL_IA |
| **0x1D35180** | **0x0B** | **MODE_DIAL_P** ★ |
| 0x1D35190 | 0x10 | MODE_DIAL_A |
| 0x1D351A0 | 0x11 | MODE_DIAL_S |
| 0x1D351B0 | 0x12 | MODE_DIAL_M |
| 0x1D351C0 | 0x0D | MODE_DIAL_MOVIE |
| 0x1D351D0 | 0x17 | MODE_DIAL_CUSTOM_1 |
| 0x1D351E0 | 0x18 | MODE_DIAL_CUSTOM_2 |
| 0x1D351F0 | 0x1A | MODE_DIAL_CUSTOM_3 |
| 0x1D35200 | 0x1E | MODE_DIAL_PANORAMA |
| 0x1D35210 | 0x13 | MODE_DIAL_SCENE |
| 0x1D35220 | 0x09 | MODE_DIAL_CREATIVE_CONTROL |

**这与 3.3 的 `cmp #0x9/#0xB/#0xD/#0x13` 完全对上**：函数在模式盘切换时，对 CC(9)、P(B)、Movie(D)、Scene(13) 走专门分支。

### 5.3 驱动盘表：`0x1D35230` 起

| 项地址 | 值 | 名字 |
|---|---|---|
| 0x1D35230 | 0x2 | **DRIVE_DIAL_SINGLE** ★ |
| 0x1D35240 | 0x0 | DRIVE_DIAL_BURST |
| 0x1D35250 | 0x5 | DRIVE_DIAL_4K_PHOTO |
| 0x1D35260 | 0x6 | DRIVE_DIAL_POST_FOCUS |
| 0x1D35270 | 0x3 | DRIVE_DIAL_SELF |
| 0x1D35280 | 0x4 | DRIVE_DIAL_INTERVAL |
| 0x1D353F0 | 0x7 | DRIVE_DIAL_BURST2 |

### 5.4 MFA 位置映射表：`0x20BA240`（VA `0x11EAF0240`，11 项）

`sys_service2.c` 的"位置未定义"检查（`0x96CF6C`，日志 `"MFA Position Not Defined"`，`0x96CFA8`）遍历这张表：

```
0x0E→0x00  0x0F→0x01  0x10→0x02  0x11→0x03  0x12→0x04
0x13→0x05  0x14→0x06  0x17→0x07  0x18→0x08  0x15→0x05  0x16→0x06
```

（表项 8 B：`{u32 原始值; u32 位置号}`。）

### 5.5 模式盘 ADC 表（函数池里）

- `0x20B8F88`（VA `0x11EAEEF88`）：`0x02C0,0x02BC,0x02B8,...` 递减 4；
- `0x20B8FB8`（VA `0x11EAEEFB8`）：`0x01C9,0x01C7,0x01CD,...`；
- `0x20B8F60`（VA `0x11EAEEF60`）：`0x03C1,0x03BD,0x03D1,...`。

⇒ 模式盘是**电位器/ADC** 采样，按表映射到 5.2 的枚举值。

### 5.6 关于名字的两点

1. **表里没有 `KEY_AF_ON`**。S5II 世代新增的 AF-ON 实体键，在固件内部沿用 `KEY_AF_AE_LOCK`。这也是为什么 app 里搜不到 "AF-ON" 字符串——键名本来就不叫这个。
2. **`KEY_KURU_PON`**（0x1000）——"くるポン"（旋转电源开关）的遗留名，S5M2X 没有这个实体键，但枚举保留。
3. **没有 `KEY_AF_ON`/`KEY_AFON` 的独立位**；若 AF ON 走的是另一个传输通道（而不是同一 16 位键位图），这套表里就没有对应项。

---

## ⑥ 对照 S5M2X 实机（`关机 → P → 单拍 → PLAY+AF-ON → 开机`）

| 实机步骤 | 代码里的对应物 | 是否对得上 |
|---|---|---|
| PLAY | `KEY_PLAY = 0x20`（0x1D34D70） | ✅ 名字与位都在 |
| AF-ON | `KEY_AF_AE_LOCK = 0x400`（0x1D34DD0） | ✅ 内部同义名 |
| P 档 | `MODE_DIAL_P = 0x0B`（0x1D35180），且 `0x95AFA4` 对 0xB 有专门分支 | ✅ |
| 单拍 | `DRIVE_DIAL_SINGLE = 0x2`（0x1D35230） | ✅ 枚举在 |
| **"同时按住"判定** | **未找到**：无 `0x420` 掩码、无两 bit 联合分支、`0x95EC50` 只能表达单键 | ❌ **缺口** |
| 时间窗 | 未找到 | ❌ 缺口 |

**这解释了此前记录 的"为什么有时候按不出来"吗？** 不能完全解释，但给出了机制边界：如果判定真在 RTOS 应用层，至少会留下一处两 bit 联合的分支；现在一处都没有，说明组合（以及"什么时候算数"）**不在这一层**。最可能的两个落点：

1. **副 MCU（sub-micon）固件**：它掌握电源键、PLAY、快门等 GPIO，最自然由它在上电瞬间锁存"特殊组合"，再通过状态位/事件告诉 RTOS；
2. **启动期 GPIO/门铃路径**：模拟器模型里已经为 `0x101c bit7`（PLAY，低有效）、`0x1030`（快门 GPIO）等做了建模，说明固件启动时确实读这些位；但模型里没有 AF-ON 的位（报告 177 已记），所以这条路在模拟器上无法验证。

> 顺带纠正此前记录：`0xAD3084` 的 `mov w1,#0x2370` **不是事件码，是日志行号**。同一函数里 `0xAD3024` 是 `mov w1,#0x236b`、`0xAD3078` 是 `w3=w19`，紧跟着的格式串是 `"…CE_STAT_PAS_Start_Write: IM_PRO_PAS_P2M_Start ret = %d"`（`ce_stat.c`）。**0x2370 在这里既不是 USB PID，也不是事件码，只是源码第 9072 行。**

---

## ⑦ 未闭环与边界

| # | 缺口 | 影响 | 下一步 |
|---|---|---|---|
| 1 | **"PLAY+AF-ON → 服务模式"的判定点没找到** | 不能从代码直证组合；只能证明它不在 `sys_key_service2.c`，也不在应用层任何"两 bit 联合"分支里 | 副 MCU 固件；或用 S5M2X 模拟器 + 门铃注入做行为验证（需给模型加 AF-ON） |
| 2 | 副 MCU 固件不在 UPD 55 个组件里 | 无法静态验证"组合在副 MCU" | 找维修手册/其他机型包；或用逻辑分析仪抓 S5M2X 上电时的 UART/GPIO |
| 3 | `0x1172C7B44` 的语义未定 | 它被 `sys_service2.c` 当"服务模式前提"检查，但被 5 个"模式设置"函数置 1，读点遍布全镜像 | 结合 `sys_service2.c` 状态机（`0x96C5D0` 跳转表）继续挖 |
| 4 | 本函数与 `0x96C5D0` 状态机的接口未完全展开 | `b 0x96C680` 是 `sys_service2.c` 的公共尾，跨文件耦合 | 单独做 `sys_service2.c` 的跳转表还原 |

### 边界声明

- 本轮**没有**对任何相机做操作；
- 报告不含密钥、序列号；
- 所有"表"都是**逐字节**从 `compress_pr_app.bin` 读出的，偏移已在文中给出，可复现；
- 复现脚本：`work/svckey/scan2.py`（串引用）、`refs.py`（池引用）、`doorbell.py`（门铃）、`find_writers.py`（写点）、`enc.py`（立即数编码）。

---

## 附录 A · 本轮新增/修正的地址速查

```
# compress_pr_app.bin（VA = off + 0x1_1CA36000）
0x20B9000   "sys_key_service2.c"           ← 串首（此前记录的 0x20B9008 是 +8）
0x20B9018   "MFA Mode Dial Not Support"
0x95C630    池 → 0x11EAEF000（sys_key_service2.c）
0x95C638    池 → 0x11EAEF018（MFA Mode Dial Not Support）
0x95AFBC    唯一引用点（ldr x2 = 文件串）
0x95A970–0x95C5D0   sys_key_service2.c 唯一函数（VA 0x11D390970–0x11D3925D0）
0x95AFB4    mov w3,#0x10A7（行号 4263）

# 键位掩码表
0x1D34D20   键组: PLAY=0x20, AF_AE_LOCK=0x400, Q_MENU=0x2000, DISPLAY=0x40 …
0x1D35170   模式盘: P=0x0B, A=0x10, S=0x11, M=0x12, MOVIE=0x0D, SCENE=0x13, CC=0x09 …
0x1D35230   驱动盘: SINGLE=0x2, BURST=0x0, 4K=0x5, POST_FOCUS=0x6, SELF=0x3, INTERVAL=0x4
0x20BA240   MFA 位置映射表（11 项，{原始值,位置号}）

# 按键状态
0x10F871E04C  sub-MCU/USIO 16 位键位图（bit0..13 = 4.1 表）
0x1172C7B0C   镜像（u16）
0x95EC50      优先级编码器（bit → 事件码 4..0xF）

# 服务模式
0x96E050   "Not Service Mode" 检查（sys_service2.c，行 0x6660）
0x1172C7B44  被检查的全局字节
0x96D810   置 1 的写点（参数 = 模式码）
0x96DA20/50/80/B0/E0  5 个模式设置函数（码 1/0x43/0xE/0xD/0x28）
0x5B7xxx   evm_mente.c 的外部报文处理（触发上述 5 个函数）

# 此前记录 修正
0xAD3084   mov w1,#0x2370  ← 是 ce_stat.c 的日志行号，不是 PID，也不是事件码
```

## 附录 B · 本轮产物（`work\svckey\`）

| 文件 | 内容 |
|---|---|
| `dis_sys_key_service2_full.txt` | `0x95A970–0x95C5D0` 全量反汇编（1,816 行） |
| `dis_960000.txt` | `0x960000–0x976000` 宽区反汇编（2.8 MB） |
| `scan2.py` | 字面量池 → 串指针 全镜像扫描（定位唯一引用点） |
| `refs.py` / `sweep_refs.py` | ADRP/ADD/LDR 引用扫描 |
| `find_writers.py` | 全局变量写点扫描 |
| `doorbell.py` | 门铃/GPIO 区访问扫描 |
| `enc.py` | AArch64 逻辑立即数编码器（判定 0x420 不可编码） |

---

*完。*
