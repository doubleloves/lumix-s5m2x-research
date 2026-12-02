# 180 - SD 卡速度协商 BUG 深入分析（承接 179：时钟映射 / 用户态检查 / 取证方法）

> 分析对象：`rootfs0/lib/modules/4.19.124/extra/sdd.ko`（459,896 B，883 符号，`.symtab` 完整）
> 反汇编：`work\unpacked\kernel\modules\sdd.dis`（objdump 线性反汇编，57,165 行）
> 用户态：`root0/usr/pvc/bin/dfs`（481,832 B）+ `dfs.dis`（4.8 MB）
> 方法：纯静态分析（objdump + ELF 重定位/符号表 + 跨二进制字符串 xref），**未接触相机**
> 地址约定：`0xNNNN` 均为 **sdd.ko `.text` 段内偏移**；数据符号为 `.bss/.data/.rodata` 段内偏移
> 产物：`work\sdbug2\`（`clock_decode.py`、`patch_info_printer.py`、`patch_retry_log.py`、`find_str_xref.py`、`evidence.md`）

---

## ① 一句话结论

**报告 179 的 C 级高危疑点【不成立】。`access_mode + 2` 不是编码错位，而是"调用点先减 2、被调函数再加 2"的对称变换；UHS-I 切换成功后还有一趟"第二遍初始化"会按新档位重算时钟，不存在"切换后不再改频"。**

- `MD_SD1_Set_Switch_Func` 的入参不是原始档位，而是 **档位 − 2**（`MD_SD1_Initialize_Core` 0xBD10 `sub w19,w21,#2`，0xBE40 `mov w0,w19`）。函数内 0x6A68 `add w22,w20,#2` 正好还原，最终 `gSD1_Operation_Mode = 档位`（0~5）。
- 时钟上限分支（0x4118）与内部档位完全自洽：
  `mode 1/3 → 50 MHz`（High Speed / SDR25）、`mode 4 → 100 MHz`（SDR50）、`mode 5 → 206.44 MHz`（SDR104）、`mode 0/2 → 25 MHz`（Default / SDR12）。
  **没有任何"需要 100M/206M 的档位掉进 else"**。
- 切换成功后 `0xBE58 → 0xBB9C → 0xBA68 → 0xBAD4` 会带着新档位**重跑 CMD7/CMD13/CMD9/CMD7，再算一次传输时钟**（0xBAE4），随后才在 0xBAFC 判 `op_mode > 3` 进入 tuning。这就是设计上的"两遍初始化"。
- 实际时钟 = `min(CSD.TRAN_SPEED, 档位上限)`。UHS-I SDR104 卡常用 CSD[3]=`0x2B`（200 MHz），第二遍得到 **200 MHz ≈ 100 MB/s 理论 / ~90 MB/s 实测**，与公开数据**不冲突**；`0x0B→100 MHz`、`0x5A→50 MHz`、`0x32→25 MHz` 只是卡自己声明的上限。179 的"SDR104 实际只跑 25 MHz"只在卡 CSD=0x32 时成立。
- 179 的档位表把 **mode 3 当成 DDR50**，也是错的：mode 3 = SDR25（对卡 CMD6 传的 access mode 是 1=High Speed/SDR25）。**DDR50（access mode 4）根本不在这条 5→0 阶梯里**（mode 6 被 UHS-II 探测占用，0xD3A0 `tbnz w0,#6`），所以"DDR50 掉进 else"的场景不存在；DDR50 卡会退回 SDR50/SDR25。

**但 BUG 本身仍然严重，且 179 的严重度排序需要改：**

| 级别 | 结论 | 依据 |
|---|---|---|
| **A（维持）** | 一次传输失败 = 整卡断电 15 ms + 上电 + 400 kHz 全命令流 + 重新 CMD6 + tuning | 0x2DD20、0x2D958、0xD370、0x3148 |
| **A（维持）** | 初始化永远从 mode 5（SDR104）起，逐档下探，每档一次完整电源循环 | 0xD3E4 `mov w19,#5`、0xD480、0xD49C |
| **B（新增，重要）** | **重试阶梯不重置 `gSD1_Operation_Mode`**：0xD3E0 的清零在循环**外**，切换后失败（典型是 tuning 失败）后，下一档重试的第一遍就会用上一档的高时钟并在 200 MHz 上做 tuning → 再次失败。阶梯可能连续空转多次全卡上电 | 0xD3E0 位置、0x6ACC、0xBE60~0xC1E8 无 op_mode 写入、0x3148 无 op_mode 写入 |
| **B（维持）** | tuning 失败不降速，只把相位钉 0 继续跑高时钟 | 0x8748、0x87E4（`reg[0x108]=(…&~0xFF)|0x101`） |
| **~~C（撤销）~~** | ~~时钟被锁 25 MHz / 档位上限差 2~~ | **不成立**（见 §②） |
| **C（新，文档级）** | 所有 `Media_Custom_Info_Printer` / `Err_Printer` 都是**空桩**（`ret`），179 建议的"调 debug_log_addr 看 retry mode 日志"**永远看不到**；debug_log 实际是 uint32 计数器数组，全模块只有 1 个调用点 | 0x17850/0x17858、0x17F80/0x18058、0xC198 |

---

## ② 方向 1：时钟映射的真相

### 2.1 SD 规范的 access mode 编码（先钉死这张表）

CMD6 function group 1（Access Mode / Bus Speed Mode）编码，SD 物理层规范与 SDHCI UHS Mode Select 一致：

| access mode 值 | 含义 | 时钟 |
|---|---|---|
| 0 | Default Speed（1.8 V 下即 SDR12） | 25 MHz |
| 1 | High Speed（1.8 V 下即 SDR25） | 50 MHz |
| 2 | SDR50 | 100 MHz |
| 3 | SDR104 | 208 MHz |
| 4 | DDR50 | 50 MHz（双沿） |

依据：
- SD 规范 4.3.10 "Switch Function Command"、Table 4-11 的 Access Mode 组（[SD Physical Layer Simplified Spec v9.00](https://www.sdcard.org/cms/wp-content/themes/sdcard-org/dl.php?f=Part1_Physical_Layer_Simplified_Specification_Ver9.00.pdf)）；
- `sdmmc-protocol` 0.5.4 的 CMD6 帮助函数明确写着 "0 = default/SDR12, 1 = high-speed/SDR25, 2 = SDR50, 3 = SDR104, 4 = DDR50"（[docs.rs](https://docs.rs/sdmmc-protocol/0.5.4/sdmmc_protocol/cmd/fn.cmd6_sd_access_mode.html)）；
- `sdmmc-core` 的 Rust 枚举逐项给出 `Sdr25 = 0x1, Sdr50 = 0x2, Sdr104 = 0x3`（[docs.rs 源码](https://docs.rs/sdmmc-core/0.5.0/src/sdmmc_core/command/class/class10/cmd6/arg/access_mode.rs.html)）；
- Linux 邮件列表亦指出 UHS-I 的 SDR50/SDR104/DDR50 是 "function group 1 bits 2–4"（[lore.kernel.org](https://lore.kernel.org/all/agg8f-Q_RnVI9Gyl@nxa18884-linux.ap.freescale.net/T/#u)）。

> 179 用的 "0=SDR12,1=SDR25,2=SDR50,3=SDR104,4=DDR50" 其实就是这张表；它错在把 **内部档位** 当成了 access mode。

### 2.2 内部档位表（sdd_clock_mode_tbl）与语义

`.rodata+0x00`，7 项 × 8 字节，bit0..bit6 对应 mode 0..6。结合全模块反汇编，语义应为：

| 内部 mode | 语义 | 179 的说法 | 证据 |
|---|---|---|---|
| 0 | Default 25 MHz | 同 | `Get_Transfer_Clock` else→25M；`Set_High_Speed` 不参与 |
| 1 | High Speed 50 MHz | 同 | 0xBB84 `mov w0,#1` → 0x6D20 `Set_High_Speed` → 0x6E78 `op_mode=w21=1` |
| 2 | SDR12 25 MHz | 同 | 0xBD1C 循环 `w21<=1` 才跳过；mode2 → 支持位 0 → CMD6 arg 0 |
| 3 | **SDR25 50 MHz** | **DDR50（错）** | 支持位 = mode−2 = 1（SDR25）；CMD6 arg = 1（High Speed/SDR25）；0x42C8 cap 50M |
| 4 | SDR50 100 MHz | 同 | 支持位 2；CMD6 arg 2；cap 100M；`Set_Clock_Divide` 走 Uhs2÷2 |
| 5 | SDR104 206.44 MHz | 同 | 支持位 3；CMD6 arg 3；cap 206,440；`Set_Clock_Divide` 走 Uhs2÷4 |
| 6 | **UHS-II 探测**（不是 DDR50） | "特殊 UHS-II" | 0xD3A0 `tbnz w0,#6` → `MD_SD1U2_Uhs2CardCheck` |

**⇒ DDR50 不在这条 UHS-I 阶梯里**。`Initialize_Core` 的循环从 mode 5 往下只检查 mode 5/4/3/2 的支持位（= CMD6 状态里的 bit3/2/1/0），永远不会走到 mode 6；因此"DDR50 卡被当 25 MHz"不成立——DDR50 卡会直接按 SDR50/SDR25 协商（性能等价于 50 MB/s 或 25 MB/s，不是 12.5 MB/s 的 25 MHz SDR）。

### 2.3 `MD_SD1_Get_Transfer_Clock`（0x4118）完整逻辑

反汇编逐条还原（地址为 `.text` 偏移）：

```
0x4118  x1 = &gSD1_CSD[3]                  ; .bss+0x3B0+43 = .bss+0x3DB（gSD1_CSD=0x3D8）
0x4120  b   = byte[x1]
0x4124  t   = (b >> 3) & 0xF                ; TRAN_SPEED time value
0x4128  if (t == 0) return 0                ; 0x4170: *clk 不写，返回 0（上层判失败）
0x412C  r   = time_tbl[t]                   ; 0x4128~0x4168 / 0x4238 / 0x42E0 / 0x4328 / 0x4368 / 0x4370
0x41A4  u   = b & 0x7                       ; unit
0x41A4  switch (u) {
          case 0: rate = r * 1;      goto 0x4298
          case 1: rate = r * 10;     goto 0x4264
          case 2: rate = r * 100;    goto 0x4290
          case 3: rate = r * 1000;   goto 0x41CC（先看 mode==1/3 直接给 50M）
        }
```

`time_tbl`（0x4128~0x4374）反汇编值：`t=1..15 → 100,120,130,150,200,250,300,350,400,450,500,550,600,700,800`（单位 0.1 MHz）。

档位封顶（键 = `gSD1_Operation_Mode`，`.bss+0x3F0`）：

| 分支地址 | 条件 | 写入 `*clk` |
|---|---|---|
| 0x42C8 | mode == 1 或 3 | 50,000（`0xC350`） |
| 0x4300 | mode == 4 | 100,000（`0x186A0`） |
| 0x4340 | mode == 5 | 206,440（`0x32668`） |
| 0x4218 / 0x4330 | 其它（0/2/6/7…） | 25,000（`0x61A8`） |

正常路径（0x4224）是 `if (rate <= cap) *clk = rate; else *clk = cap; return 1;`。

**关键点：这里的 mode 是内部档位 0~5，不是 access mode。** 0x41CC/0x41F4 读的是 `[base+64] = .bss+0x3F0`，符号表里就是 `gSD1_Operation_Mode`（value=1008=0x3F0）。

### 2.4 `MD_SD1_Set_Switch_Func`（0x69D0）与 `+2` 的真相

函数签名（由调用点和内部用法还原）：`Set_Switch_Func(u8 uhs_mode, u8 driver_type, u8 power_limit)`。

四个拒绝点（任一失败 → 返回 0 → 上层判整次初始化失败）：

| 地址 | 条件 | 字符串（`.rodata.str1.8`） |
|---|---|---|
| 0x6A04 | `reg[0x3C]` bit19 == 0（未进 1.8 V） | `+0x6E0` Bus Power is not 1.8V |
| 0x6A40 | `Get_Cur_Consumption` 返回 0（CMD6 最大电流字段为 0） | `+0x718` Max Current Consumption Error |
| 0x6AB8/0x6C18 | `Switch_Function` 返回 0 | `+0x758` UHS-I Mode and Current Limit Switch Error / `+0x798` Driver Strength Switch Error |
| 0x6C38 | 同上，另一分支 | 同上 |

核心写档位：

```
0x6A68  w22 = w20 + 2                  ; w20 = 入参 uhs_mode
0x6A74  if (w22 == gSD1_Operation_Mode) { … 相同则直接返回 0 … }
0x6AB0  MD_SD1_Switch_Function(arg)     ; CMD6
0x6ACC  strb w22, [x21,#64]            ; ★ gSD1_Operation_Mode = uhs_mode + 2
0x6AD0  reg[0x3C] 的 drive strength/信号电压位按 uhs_mode 改
```

调用点（`MD_SD1_Initialize_Core`，0xB7E0）—— **先减 2**：

```
0xBD0C  w21 = gSD1_Access_Mode             ; 当前档位 0~5（Init_Card 0xD48C 写入）
0xBD10  w19 = w21 - 2
0xBD1C  if (w21 <= 1) return 0             ; 非 UHS（Default/High Speed）走 Set_High_Speed，不走这里
0xBD24  if (!(gSD1_Available_Mode & (1<<w21))) → 下一档
0xBE30  if (!(support_bitmap & (1<<w19)))  → 下一档
0xBE3C  w1 = gSD1_Driver_Type
0xBE40  w0 = w19
0xBE44  w2 = gSD1_Power_Limit
0xBE48  bl MD_SD1_Set_Switch_Func         ; 入参 = 档位 - 2
```

于是内部档位 = `w19 + 2` = `gSD1_Access_Mode`：

| 当前档位 | 入参 | `+2` 后 op_mode | 时钟上限 |
|---|---|---|---|
| 5（SDR104） | 3 | 5 | 206,440 |
| 4（SDR50） | 2 | 4 | 100,000 |
| 3（SDR25） | 1 | 3 | 50,000 |
| 2（SDR12） | 0 | 2 | 25,000 |
| 1（High Speed） | 不走此函数 | 1（0x6E78） | 50,000 |
| 0（Default） | 不走 | 0（0xD3E0） | 25,000 |

**⇒ 179 的"C 级疑点"是把 `w20` 当成了原始档位，漏看了 0xBD10 的 `sub w19,w21,#2`。`+2` 是对称还原，不是编码错位。**

### 2.5 "切换后不再改频"不成立：第二遍初始化（决定性证据）

`MD_SD1_Initialize_Core` 在 CMD6 切换成功后的控制流：

```
0xBE48  bl MD_SD1_Set_Switch_Func
0xBE50  cmp w0,#1
0xBE54  b.ne 0xBD34                 ; 失败 → 降一档再试
0xBE58  ldp x26,x27,[x29,#72]
0xBE5C  b 0xBB9C                    ; ★ 成功 → 第二遍
0xBB9C  mov w20,#1
0xBBA0  b 0xBA68                    ; ★ 回到"读 CSD 之后"
0xBA68  CMD7（重新选卡）
0xBAA8  ACMD13 轮询（卡状态）
0xBAB8  CMD9（重读 CSD，填 gSD1_CSD）
0xBAC4  CMD7
0xBAD4  bl MD_SD1_Get_Transfer_Clock ; ★ 此时 op_mode 已是新档位！
0xBAE0  ldr w0,[x29,#112]
0xBAE4  bl MD_SD1_Start_Chg_Clock    ; ★ 按新档位真正设频
0xBAFC  cmp op_mode,#3
0xBB00  b.hi 0xBD98                  ; op_mode 4/5 → tuning（此时才是高时钟）
0xBD98  bl MD_SD1_Tuning_Execute
0xBB2C  CMD16（块长）
0xBB44  ACMD51（SCR）
0xBD44  ACMD6(2) 切 4-bit
0xBB5C  cmp w20,#1
0xBB60  b.eq 0xB92C                  ; 第二遍结束 → 返回成功
```

所以时序是：

```
第一遍（op_mode=0）: 400 kHz → Get_Transfer_Clock(min(CSD,25M)) → CMD6 切 UHS
第二遍（op_mode=新档）: 重读 CSD → Get_Transfer_Clock(min(CSD,档位上限)) → 真正设频 → tuning
```

179 只看到 0xBAD4 在第一遍、0xBE48 在 CMD6，就断言"切换后不再改频"；实际上 0xBE5C 的 `b 0xBB9C` 就是为第二遍准备的。第一遍的 25 MHz 只用于 CMD6/SCR 等低速命令阶段，**不是最终工作时钟**。

### 2.6 `MD_SD1_Set_Clock_Divide`（0x3D18）—— 旁证

```
0x3D4C  clk = min(arg, gSD1_Max_Clk)       ; gSD1_Max_Clk 0xD3D0 = 0x32668 = 206,440
0x3D80  gSD1_dev_inf[+68] = clk            ; 记录"实际请求 kHz"
0x3D84  if (clk <= 400) → Media_Custom_SD_Set_Clock(400)   ; 初始化低速档
0x3D88  else switch (gSD1_Operation_Mode) {
0x3DAC    case 5: Set_Clock_Uhs2(clk>>2); 回读 Get_Clock_Uhs2()<<2   ; 单位 4 kHz
0x3F30    case 4: Set_Clock_Uhs2(clk>>1); 回读 Get_Clock_Uhs2()<<1   ; 单位 2 kHz
0x3EE8    case 1/3: Media_Custom_SD_Set_Clock(min(clk,50000))
0x3F18    default: Media_Custom_SD_Set_Clock(min(clk,25000)*2)
```

mode 4/5 走的是 **UHS2 时钟发生器**（分频 ÷2 / ÷4），而不是普通 SD 时钟——这是"高档位确实有独立高频通路"的硬件证据。若时钟真的被锁 25 MHz，`Set_Clock_Divide` 的 mode 4/5 分支就永远不可达，属于死代码；厂商不会保留这种死分支。

### 2.7 实际时钟 = min(CSD.TRAN_SPEED, 档位上限)

用 `work\sdbug2\clock_decode.py` 按 0x4118 的算法复算（`python clock_decode.py`）：

| CSD[3] | t | u | 声明速率 | mode 5（SDR104） | mode 4（SDR50） |
|---|---|---|---|---|---|
| 0x32 | 6 | 2 | 25 MHz | 25.000 MHz（12.5 MB/s） | 25.000 MHz |
| 0x5A | 11 | 2 | 50 MHz | 50.000 MHz（25 MB/s） | 50.000 MHz |
| 0x0B | 1 | 3 | 100 MHz | 100.000 MHz（50 MB/s） | 100.000 MHz |
| **0x2B** | 5 | 3 | **200 MHz** | **200.000 MHz（100 MB/s）** | 100.000 MHz |
| 0x33 | 6 | 3 | 250 MHz | 206.440 MHz（封顶） | 100.000 MHz |

mmc-utils 的 `lsmmc` 对 SDHC/SDXC 接受的 TRAN_SPEED 正是 `0x32 / 0x5A / 0x0B / 0x2B`（见 [lsmmc.c](https://sources.debian.org/src/mmc-utils/0+git20220624.d7b343fd-1/lsmmc.c)）。**SDR104 卡用 0x2B 是常见做法**：第二遍得到 200 MHz，4-bit 理论 100 MB/s，实际 ~90 MB/s——与公开实测吻合。

**⇒ 179 §3.7(iii) 的 "时钟 = min(CSD, 25000)" 只在"第一遍 + 卡 CSD=0x32"这个组合下成立，不是最终状态。** 真正会"快卡变慢"的，是卡厂把 CSD 写成 0x32/0x5A 的个别型号，而不是驱动的普遍行为。

### 2.8 哪些模式真的被限到 25 MHz？

| 档位 | 是否被限 25M | 说明 |
|---|---|---|
| mode 0 Default | ✅ 应该 | 规范就是 25 MHz |
| mode 2 SDR12 | ✅ 应该 | 规范就是 25 MHz |
| mode 1 High Speed | ❌ | 50 MHz（0x42C8） |
| mode 3 SDR25 | ❌ | 50 MHz（0x42C8） |
| mode 4 SDR50 | ❌ | 100 MHz（0x4300，再受 CSD 限制） |
| mode 5 SDR104 | ❌ | 206,440（0x4340，再受 CSD 限制） |
| DDR50 | 不参与 | 阶梯不选 DDR50；DDR50 卡退回 SDR50/SDR25 |

**结论：SDR50/SDR104 没有掉进 else。** 179 的 C 级疑点应撤销。

### 2.9 新发现（B 级）：重试阶梯不重置 `gSD1_Operation_Mode`

`MD_SD1_Init_Card`（0xD370）的结构：

```
0xD3D0  gSD1_Max_Clk = 0x32668
0xD3E0  gSD1_Operation_Mode = 0        ; ★ 只在循环外清一次
0xD3E4  mode = 5
0xD3EC  if (!(Available_Mode & (1<<mode))) { mode--; if (mode != -1) goto 0xD3EC; }
0xD480  MD_SD1_BCLK_Control()          ; 断电 15 ms + 上电 + 400 kHz
0xD48C  gSD1_Access_Mode = mode
0xD490  MD_SD1_Initialize()
0xD498  if (ret & 1) {                 ; 失败
0xD49C      mode--;                    ; ★ 回到 0xD404，不经过 0xD3E0
0xD4A8      Info_Printer("… retry mode=0x%X", mode)
            goto 0xD404
        }
```

而 `gSD1_Operation_Mode` 的写入点全模块只有 4 处（符号表 + 反汇编交叉验证）：

| 地址 | 写入 | 场景 |
|---|---|---|
| 0xD3E0 | 0 | Init_Card 入口，**循环外** |
| 0x6D58 | 0 | `Set_High_Speed` 入口 |
| 0x6E78 | w21 | `Set_High_Speed` 成功（=1） |
| 0x6ACC | uhs_mode+2 | `Set_Switch_Func` 成功（=2..5） |

`MD_SD1_Initialize`（0xBE60~0xC1E8）和 `MD_SD1_BCLK_Control`（0x3148）**都没有**写 op_mode。

**后果（静态推断）**：
- 若失败发生在 `Set_Switch_Func` 之前（CMD0/CMD8/ACMD41/CMD2/CMD3/CMD7/CMD9 等），op_mode 仍是 0，下一档重试正常；
- 若失败发生在切换之后（**最常见的是 SDR104 tuning 失败**），op_mode 已经是 5。下一档（mode 4）进门时：`Initialize` 先把时钟设 400 kHz 跑命令，到 0xBAD4 时 `Get_Transfer_Clock` 看到 op_mode=5 → 直接算 200 MHz；0xBAE4 设频；0xBAFC 判 `>3` → **在 200 MHz 上对一张刚上电、还处于 Default Speed 的卡做 CMD19 tuning** → 必然失败 → 再降一档，再次全卡上电。
- 结果是 5→4→3→2 的"逐档下探"在 tuning 失败场景下**可能连续空转**，每次都是一次完整电源循环 + 400 kHz 命令流。这比 179 描述的"每档试一次"更糟，也更能解释"快卡越试越慢"。

**置信度**：中高（纯静态、无实机）。要坐实只需在相机上看到 retry 次数 > 档位数，或按 §④ 打点观察 `counter[mode]` 的分布。若成立，这是一个**独立于时钟的 A/B 级放大器**，修法也很小：把 0xD3E0 的清零移到循环体内（或每档 `BCLK_Control` 前清一次）。

> 注：运行时降档路径（`Sdd_ReadWrite_sub` → 0x2D958 → `MD_SD_Init_Card`）是**重新从函数入口**进入，0xD3E0 会执行，所以那条路径没有这个问题；问题只在 `Init_Card` 内部的 retry 循环。

---

## ③ 方向 2：用户态到底有没有"性能检查"

### 3.1 结论：**没有**

`dfs`（481,832 B，ELF64 aarch64，动态链接）的静态证据：

1. **PLT 导入表里没有任何计时函数**：没有 `clock_gettime`、`gettimeofday`、`time`、`times`、`clock`；只有 `sleep/usleep/nanosleep`（延时）和 `select`（多路复用）。
2. **全量字符串里没有速度/性能相关词**：`speed / Speed / bench / Bench / perf / Perf / Mbps / MB/s` 全部为 0 命中；与 SD 相关的字符串只有 4 条：
   - `modprobe sdd debug_log_addr=%lld debug_log_size=%d`
   - `/dev/sdd0`、`/dev/sdd1`
   - `EXFAT`
3. **没有吞吐计算/计时累加器**：`dfs` 对 SD 的操作就是 `open("/dev/sddN")` → `ioctl(0x5Dxx)` → `pread/pwrite`，循环里没有时间戳差值、没有字节数/耗时除法。

### 3.2 `dfs` 实际对 SD 做了什么

| 动作 | 地址/字符串 | 说明 |
|---|---|---|
| 一次性 `system("modprobe sdd debug_log_addr=%lld debug_log_size=%d")` | 0x40FC18~0x40FC40；格式串 `0x46E4C0`；参数来自 `0x487A00/0x487A08` | 载入 sdd.ko，并把一个**物理地址+大小**传给模块（见 §④） |
| GPIO 电源控制 | `/sys/class/gpio/export`、`/sys/class/gpio/gpio%d/value` | 用户态可以给 SD 卡断电/上电 |
| `power cycle time set error (%d)` | 0x410160（`printf`），字符串 `0x46E508` | 设置"电源循环时间"失败时的报错；这是**延时参数**，不是测速 |
| `open("/dev/sdd0")` | `0x46E4F8`，引用点 0x40FE74 | 打开裸扇区字符设备（major 80，不是块设备） |
| `ioctl` 0x5D05 / 0x5D06 / 0x5D07 / 0x5D08 / 0x5D09 / 0x5D0A / 0x5D0B / 0x5D0C / 0x5D0D / 0x5D0E / 0x5D0F / 0x5D10 / 0x5D11 / 0x5D12 / 0x5D14 / 0x5D15 | 0x40FEBC~0x4106A4，共 51 处 `bl ioctl@plt` | 与 sdd.ko 的 `SDD_Ioctl`（0x1E60）32 位 `_IOW(0x5D,nr,…)` 分发对应 |
| `ioctl(0x5D06, &{0x3F,…})` | 0x4105CC `mov x5,#0x3f`、0x4105DC `str x5,[x2,#-8]!`、0x4105E0 `bl ioctl` | 8 字节结构首 qword = 0x3F，**很可能就是"允许档位位图"**（bit0~5 = mode0~5，不含 bit6/UHS-II）。这是**配置**，不是测量 |
| `pread/pwrite` | PLT `0x401a00/0x4019a0` | exFAT 数据读写 |

### 3.3 对"按播放键做性能检查"的解释

- `dfs` 里**没有**"读一块 → 计时 → 算 MB/s → 按结果切模式"的代码。
- 用户看到的"卡检查/卡一下"= `open`/首次读触发 sdd.ko 的 `MD_SD_Init_Card` 全卡初始化阶梯（§②），外加 `dfs` 的 GPIO 电源循环/`power cycle time` 延时。
- 179 的结论（不是测速，是重初始化）**在用户态这一侧也成立**；H3（预读/缓存）在 `dfs` 里同样没有证据。

---

## ④ 方向 3：把"取证"做成可操作的方法

### 4.1 `debug_log_addr` 到底怎么用

模块参数（`.modinfo` 里的 `parmtype` 已确认）：

| 参数 | 变量地址 | 类型 | 默认 |
|---|---|---|---|
| `debug_log_addr` | `.bss+0x3A8`（符号 `debug_log_addr`，value=936） | ullong | 0 |
| `debug_log_size` | `.bss+0x3A0`（符号 `debug_log_size`，value=928） | uint | 0 |

`init_module`（0x0~0xB8）在注册 cdev 之后：

```
0x8C  x0 = [.bss+0x3A8]   ; debug_log_addr
0x94  w1 = [.bss+0x3A0]   ; debug_log_size
0x98  bl sdd_debug_log_init
```

`sdd_debug_log_init`（0x17F80）：

```
if (addr == 0 || size == 0) return;              ; 0x17F80~0x17F88
p = __ioremap(addr, size, prot);                 ; 0x17FE0，prot 0x6800000000070F07 / …0707
g_debug_log_addr      = p;                       ; .bss+0x580（符号 value=1408）
g_debug_log_size      = size;                    ; .bss+0x588（value=1416）
g_debug_log_array_max = size >> 2;               ; .bss+0x58C（value=1420）
```

`sdd_debug_log_entry`（0x18058）：

```
if (index < g_debug_log_array_max)
    ((u32 *)g_debug_log_addr)[index]++;          ; 0x18060~0x1807C
```

**⇒ debug_log 不是文本日志，而是一块"uint32 计数器数组"**，`size/4` 个槽。驱动通过 `sdd_debug_log_entry(index)` 给某个槽 +1。

全模块对 `sdd_debug_log_entry` 的调用**只有 1 处**：

```
0xC198  mov w0,#0
0xC19C  bl sdd_debug_log_entry
```

上下文是 `MD_SD1_Initialize` 里 CMD55 返回 != 1 的分支（0xC18C `cmp w0,#1` → 否则 0xC194 `mov w0,#0; bl sdd_debug_log_entry`）。**也就是说，即使把 debug_log_addr 配好，这块内存也只会记录"CMD55 失败了多少次"（counter[0]），看不到档位、看不到 retry mode、看不到 tuning 结果。**

### 4.2 两条关键字符串的真实去向

| 字符串 | `.rodata.str1.8` 偏移 | 引用点 | 最终调用 |
|---|---|---|---|
| `SDIO1 initialize(UHS1).. failed. retry mode=0x%X` | **+0xE48** | 0xD3CC / 0xD3DC | 0xD4A8 `bl Media_Custom_Info_Printer` |
| `SDIO MD_SD1_Soft_Phase_Select() UHS-I Mode Tuning Phase Change 4->0` | **+0x8F8** | 0x87CC / 0x87D4 | 0x87EC `bl Media_Custom_Info_Printer` |

而：

```
0x17850 <Media_Custom_Err_Printer>:  ret ; nop
0x17858 <Media_Custom_Info_Printer>: ret ; nop      ; ★ 空桩，只有一条 ret
```

**⇒ 这两条（以及全部 SDIO 错误/信息）字符串在本固件里是死代码，永远不会输出到 dmesg/串口/debug_log。** 179 §7.2 "调 debug_log_addr 看日志" 的取证建议**不成立**；`debug_log_addr` 只能给出 §4.1 的计数器。这也解释了为什么网上/实机从来看不到这些日志。

### 4.3 可操作的取证方法（按可行性排序）

#### 方法 A（零改动，先做）：用"卡型/档位"做对照实验

不改机、不拆机，只用不同卡：

| 实验 | 预期（若主因是"重初始化"） | 预期（若主因是"时钟被限"） |
|---|---|---|
| 同一张 SDR104 卡（CSD 0x2B）：大文件顺序读，量稳定态带宽 | 停顿后能到 ~90 MB/s；卡顿是**离散的 1~5 s 停顿** | 稳定态也只有 ~12.5/25 MB/s，且**没有离散停顿** |
| 同一张卡换成 CSD 0x32 的慢卡 | 停顿次数少（档位少/不触发 SDR104） | 带宽本来就低，但**不应有长停顿** |
| 双卡 vs 单卡 | 双卡停顿明显变长（全局锁串行化） | 双卡只影响并发，不影响单次带宽 |

判据：**"停顿"是重初始化的指纹；"持续低带宽"才是时钟问题。** 按 §②，后者在本驱动里只可能由卡自己的 CSD 造成，与档位选择无关。

#### 方法 B（推荐给逆向/固件侧）：把空桩改成 debug_log 计数器入口

`sdd.ko` 的 `Media_Custom_Info_Printer` 桩只有 8 字节（`ret; nop`），后面紧跟 `Media_Custom_Conv_Address`（0x17860）。可以把它替换成：

```
0x17858:  mov w0, w1          ; 0x2a0103e0  → e0 03 01 2a
0x1785c:  b   sdd_debug_log_entry (0x18058)
          ; delta = 0x18058 - 0x1785c = 0x7FC, imm26 = 0x1FF
          ; 0x140001FF → ff 01 00 14
```

文件偏移（实测 `.text` 文件偏移 = 0x68）：`0x68 + 0x17858 = 0x178C0`。原始字节 `c0 03 5f d6 1f 20 03 d5`，替换为 `e0 03 01 2a ff 01 00 14`。

效果：**每一次 Info_Printer 调用都会执行 `counter[w1]++`**。对 0xD4A8 的 retry 打印，`w1` 正是"下一档 mode"（0xD4A0 `mov w1,w20`），于是：

- mode 5 失败 → `counter[4]++`
- mode 4 失败 → `counter[3]++`
- mode 3 失败 → `counter[2]++`
- mode 2 失败 → `counter[1]++`

配合 `debug_log_addr/size`（dfs 已传，或手工 `modprobe sdd debug_log_addr=<phys> debug_log_size=<size>`），读回这块物理内存即可看到**每个档位失败了多少次**——这正好回答"到底卡在哪一档"和"重试阶梯空转了几次"。

现成脚本：`work\sdbug2\patch_info_printer.py`（dry-run 已验证；`--apply out.ko` 生成补丁副本）。它**不需要改重定位表**：B 是 PC 相对指令，模块加载基址变化不影响段内偏移；`mov w0,w1` 也不需要重定位。

> 代价与风险：只影响打印路径（本来什么都不做），不改数据传输逻辑；但改的是相机 rootfs 里的 .ko，需要能写回固件/模块分区，且必须确认内核不做模块签名校验（137 报告已确认 `license=Proprietary`、无 `MODULE_SIG`）。变砖风险自担。

#### 方法 C（更精确但更麻烦）：重定位级打点

若不想全局劫持 Info_Printer，可只改 0xD4A8 这一个调用点。但 `sdd.ko` 是可重定位目标文件，`.text` 里的 BL 立即数是 0，加载时由 `.rela.text` 填充：

- 0xD4A8 的指令在文件偏移 `0x68+0xD4A8 = 0xD510`，当前字节 `00 00 00 94`（BL 占位）；
- 对应的重定位项在 `.rela.text` 文件偏移 **0x48140**（第 1975 项），`r_offset=0xD4A8`，`r_info` 的符号是 `Media_Custom_Info_Printer`（sym idx 501），类型 283（`R_AARCH64_CALL26`）。

若只把符号换成 `sdd_debug_log_entry`（sym idx 569，value 0x18058），加载后 BL 目标会变成 0x18058——**但该调用点把 mode 放在 `w1`、把格式串放在 `x0`**，而 `sdd_debug_log_entry` 要的是 `w0`，会拿格式串指针当地址，越界不计数。**所以方法 C 必须同时在 0xD4A0 把 `mov w0,w20` 改成 `mov w0,w1`（或在 0xD4A4 加一条 `mov w0,w1`，需要找空隙）**，否则无效。这就是为什么推荐方法 B（桩内 `mov w0,w1`）。

`patch_retry_log.py` 已实现重定位分析（dry-run 输出上述信息），可作为进一步打补丁的基础。

#### 方法 D：在相机上直接跑命令？

- `/dev/sdd0` 是 **字符设备**（`register_chrdev_region(0x5000000, 2)`，major 80），权限 0666（报告 139）；但它是**数据面**（read/write/prefetch 扇区），不是调试接口。`ioctl` 面只有 179 §3.10 的 22 个命令，没有"读寄存器/读 op_mode"的调试命令。
- `dfs` 的通信面是 `/tmp/unix_sockstream_dfs_th`、`/tmp/unix_sockstream_nwa`、`/tmp/unix_sockstream_dfslib` 三个 Unix socket（字符串 0x…），协议是私有二进制；没有 shell/命令执行入口。
- 结论：**不拆机、不改固件的情况下，没有可靠的"看内部状态"通道**；能做的只有方法 A 的带宽/停顿观测。

#### 方法 E：如果要更彻底

- 编译一个匹配内核（4.19.124 aarch64，milbeaut）的小 `.ko`，用 `kallsyms_lookup_name` 读 `gSD1_Access_Mode`、`gSD1_Operation_Mode`、`gSD1_dev_inf+0x64/+0x68`、`gSD1_Tune_Result`，通过 `/proc` 或 netlink 暴露；需要目标机内核头/工具链，成本高。
- 或按方法 B 打点后，用 `/dev/mem`（若 `CONFIG_STRICT_DEVMEM` 关闭）读回计数器。

### 4.4 怎么判断"主因是重初始化"还是"主因是时钟被限"

| 观测 | 重初始化（A） | 时钟被限（C，已撤销但仍可排除） |
|---|---|---|
| 稳定态顺序读带宽 | 达到该卡档位应有值（0x2B→~90 MB/s） | 恒定在 12.5/25 MB/s |
| 卡顿形态 | 离散 1~5 s 停顿，出现在 open/首次读/出错后 | 无长停顿，全程慢 |
| retry 计数（方法 B） | `counter[4..1]` 有非零值 | 全 0 |
| `gSD1_dev_inf+0x68`（实际请求 kHz） | 高档位时为 200,000/100,000 | 恒 25,000 |
| 换 CSD=0x32 的卡 | 停顿减少 | 带宽不变（本来就 25 MHz） |

按目前的静态证据：**A 是主因，C 不存在**；新增的 B（op_mode 不重置）会放大 A。

---

## ⑤ 更新后的结论与建议

### 5.1 对 179 的修正

| 179 的结论 | 180 的修正 | 证据 |
|---|---|---|
| C 级：`access_mode+2` 导致 SDR50/SDR104 掉进 else→25M | **撤销**：调用点先 `-2`（0xBD10），函数内 `+2`（0x6A68）还原；分支映射正确 | 0xBD04~0xBE48；0x4118 全反汇编 |
| C 级：`Get_Transfer_Clock` 在 CMD6 前、切换后不再改频 | **撤销**：0xBE5C → 0xBB9C → 0xBA68 → 0xBAD4 第二遍重算 | 0xBE58~0xBE5C、0xBB9C、0xBA68、0xBAD4 |
| C 级：UHS-I 时钟 = min(CSD,25M) | **修正**：最终 = min(CSD, 档位上限)；0x2B 卡 → 200 MHz（~90 MB/s），0x0B→100M，0x5A→50M，0x32→25M | §2.7 表 |
| 档位表 mode 3 = DDR50 | **修正**：mode 3 = SDR25；DDR50 不在阶梯里（mode 6 是 UHS-II） | 0xBD1C/0xBE30 支持位；0xD3A0 |
| 7.2 "调 debug_log_addr 看 retry 日志" | **撤销**：Info/Err Printer 是空桩；debug_log 是计数器数组，只有 1 个调用点（CMD55 失败） | 0x17850/0x17858；0x17F80/0x18058；0xC198 |
| 7.3 "0x3F 去掉 bit5" | **修正**：0x3F = bit0~5（含 SDR104）；要去掉 SDR104 应用 **0x1F**；且 dfs 现在传的就是 0x3F | dfs 0x4105CC/0x4105DC；0xD3EC `1<<mode` |
| 主因：重初始化风暴 | **维持 A 级**，并新增 B 级"重试阶梯不重置 op_mode" | 0xD3E0 在循环外；0xBE60~0xC1E8 无 op_mode 写 |

### 5.2 建议（按优先级）

1. **不要再追"时钟被锁 25M"**——这条已证伪。要追就追"重初始化次数"和"哪一档失败"。
2. **先做方法 A 的对照实验**（换 0x2B / 0x32 卡、单卡/双卡、量稳定态带宽与停顿），用"离散停顿 vs 持续低带宽"一票区分 A 与 C。
3. **若要实机坐实"哪一档失败"**：用 §4.3 方法 B 的 8 字节补丁 + debug_log 计数器；这是目前成本最低、信息量最大的打点（counter[4..1] 直接给出每档失败次数）。
4. **若要做最小行为补丁**（逆向验证用）：
   - 先只验证"重试阶梯空转"：把 0xD3E0 的 `strb wzr,[op_mode]` 复制到 0xD480 之前（需要找 4 字节空隙/改跳转），或在 `MD_SD1_BCLK_Control` 入口清 op_mode；观察 retry 次数是否下降。
   - 再考虑 179 提的"去掉失败即整卡重初始化"（0x2DD20 的 `bl 0x2D958` NOP 掉），风险更高，建议最后做。
5. **用户态规避**（不改 .ko，改 dfs 下发的位图）：若 0x3F 确认为档位位图，把它改成 0x1F（去掉 SDR104）或 0x0F（只到 SDR25），可让驱动不再尝试最高档，从而**跳过最容易失败的 tuning**。代价：0x1F 仍保留 SDR50（100 MHz/50 MB/s）；0x0F 则封顶 50 MHz/25 MB/s。这与 179 的"0x3F 去掉 bit5"方向相反，注意别改错。
6. **不建议**再基于"CSD.TRAN_SPEED 被 min 到 25M"做任何补丁——除非实测发现某张卡 CSD=0x32；那是卡的问题，不是驱动的普遍 bug。

### 5.3 未闭环项（明确说明）

| 项 | 状态 | 下一步 |
|---|---|---|
| 重试阶梯是否真的因 op_mode 未重置而空转 | **静态推断（中高置信）** | 方法 B 打点看 counter[4..1] 分布；或实机看 retry 次数 |
| dfs 0x5D06 传的 0x3F 是否就是档位位图 | **高概率但未逐行确认** | 读 `SDD_Ioctl` 内部 cmd 0xD 的 handler（0x1D28 分发 → 0x2288 拷贝 8 字节 → 内部 cmd 13）与 `MD_SD_Ctrl_Common`（0xD660）的 cfg[0] 用法 |
| debug_log 物理地址在相机上的实际值 | **未知** | 来自 dfs 的 `0x487A00/0x487A08`，可能由 EEPROM/配置决定；需动态调试或读 dfs 的初始化代码 |
| tuning 失败后 `gSD1_Tune_Result` 是否长期 0xFF | **未测** | 方法 B 或方法 E |
| 实际相机上 sdd.ko 是否与 rootfs 里这份完全一致 | **假定一致** | 报告 137 已比对 BuildID；若相机 OTA 过需重新确认 |

---

## 附 A：关键地址速查（本次新增/修正）

| 符号 | 地址 | 作用 |
|---|---|---|
| `MD_SD1_Get_Transfer_Clock` | 0x4118 | CSD→kHz，按 `gSD1_Operation_Mode` 封顶 |
| `MD_SD1_Set_Clock_Divide` | 0x3D18 | 写时钟发生器；mode4/5 走 Uhs2 ÷2/÷4 |
| `MD_SD1_Start_Chg_Clock` | 0x4028 | 停钟→设分频→等稳定 |
| `MD_SD1_Set_Switch_Func` | 0x69D0 | +2 写 op_mode；1.8V/电流/驱动能力/CMD6 |
| `MD_SD1_Switch_Function` | 0x68B0 | CMD6(arg\|0x80000000) + 逐 nibble 校验 |
| `MD_SD1_Set_High_Speed` | 0x6D20 | 非 UHS：op_mode=1（50 MHz） |
| `MD_SD1_Tuning_Execute` | 0x85D0 | 8×CMD19；mode5 置 Uhs2 相关位 |
| `MD_SD1_Soft_Phase_Select` | 0x8748 | mode4/5 且 tune=0xFF → 相位钉 0 |
| `MD_SD1_Initialize_Core` | 0xB7E0 | 第一遍 UHS 协商；0xBD10 减 2；0xBE48 切换；0xBE5C 第二遍 |
| `MD_SD1_Init_Card` | 0xD370 | 5→0 阶梯；0xD3E0 清 op_mode（循环外） |
| `Media_Custom_Info_Printer` | 0x17858 | **空桩 `ret`** |
| `Media_Custom_Err_Printer` | 0x17850 | **空桩 `ret`** |
| `sdd_debug_log_init` | 0x17F80 | ioremap 物理 buffer，size/4 个计数器 |
| `sdd_debug_log_entry` | 0x18058 | `counter[index]++` |
| `debug_log_addr` | `.bss+0x3A8` | 模块参数（ullong） |
| `debug_log_size` | `.bss+0x3A0` | 模块参数（uint） |
| `g_debug_log_addr` | `.bss+0x580` | ioremap 后的指针 |
| `g_debug_log_array_max` | `.bss+0x58C` | size/4 |
| retry 字符串 | `.rodata.str1.8+0xE48` | `SDIO1 initialize(UHS1).. failed. retry mode=0x%X` |
| tuning 字符串 | `.rodata.str1.8+0x8F8` | `… UHS-I Mode Tuning Phase Change 4->0` |

## 附 B：本次产物（`work\sdbug2\`）

| 文件 | 说明 |
|---|---|
| `clock_decode.py` | 按 0x4118 算法复算 CSD→时钟，输出 §2.7 表 |
| `patch_info_printer.py` | 把 0x17858 空桩改成 `mov w0,w1; b sdd_debug_log_entry` 的打点脚本（dry-run 已验证） |
| `patch_retry_log.py` | 0xD4A8 调用点的重定位级分析（r_offset/r_info/sym idx；说明为何不能只改 BL） |
| `find_str_xref.py` | ELF 字符串 vaddr + objdump adrp/add xref 定位工具 |
| `evidence.md` | 本文关键反汇编摘录与复算记录 |
| `evidence_sdd_disasm.txt` | 0x4118 / 0x3D18 / 0x69D0 / 0xB7E0 / 0xD370 / debug_log / printer 桩的 objdump 原文（682 行） |

## 附 C：本次分析边界

- 全部为静态分析，未在相机上执行任何命令，未改任何固件。
- `sdd.ko` 与相机实机模块的一致性沿用 137 报告的 BuildID 比对结论；若相机升级过需重新确认。
- "重试阶梯空转"是静态推断，置信度中高但未实测；方法 B 可在不动机器逻辑的前提下给出直接证据。
- dfs 的 0x5D06/0x3F 语义按 `MD_SD_Ctrl_Common` 的 cfg[0] 用法推断，未逐行追到内部 handler；若需 100% 确认，需继续读 `SDD_Ioctl` 内部 cmd 0xD 分支。
