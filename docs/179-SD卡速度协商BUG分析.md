# 179 - SD 卡速度协商 BUG 分析（松下 S5M2X / UHS-I「快卡反而慢」）

> # ⚠️ 勘误（2026-12-03）—— 本文 §3.7 的“时钟锁 25 MHz / 档位差 2”可疑点已被 180 证伪
>
> **本文 §3.7 提出一个 C 级高危可疑点：「`access_mode + 2` 导致 SDR50/SDR104 掉进 25 MHz 分支；`Get_Transfer_Clock` 在 CMD6 前跑、切换后不再改频，所以 UHS-I 实际只跑 25 MHz」。报告 180 逐指令复核后证明不成立：调用点先 `-2`、函数内 `+2` 是对称还原；切档成功后还有第二遍初始化重算时钟。**
> 原文保留以便追溯；引用时请以本勘误为准。
>
> ## 一、错在哪
>
> - **“档位差 2”是漏看了一次减法**：`Initialize_Core` 先 `sub` 再调 `Set_Switch_Func`，后者 `+2` 还原；分支映射正确（180 §2.4）。
> - **“切换后不再改频”不成立**：`0xBE5C` 的 `b` 就是第二遍初始化；第二遍按新档位重读 CSD、重算时钟、再 tuning（180 §2.5）。
> - **“实际只跑 25 MHz”只在卡 CSD=0x32 时成立**；SDR104 卡常用 CSD=0x2B，第二遍得到 200 MHz ≈ 100 MB/s 理论 / ~90 MB/s 实测，与公开数据不冲突（180 §2.6）。
>
> ## 二、正确结论
>
> 1. **撤销 §3.7 的 C 级疑点**：时钟没有被锁 25 MHz，`+2` 不是编码错位。
> 2. **“快卡更卡”的主因仍是 §3.6 的整卡重初始化 + 5→0 逐档下探 + tuning 失败钉相位**；这一层不受影响。
> 3. **不要再用“25 MHz 封顶”解释卡顿**；若要谈带宽，先看卡的 CSD.TRAN_SPEED。
>
> ## 三、本文仍然有效的部分
>
> - **`sdd.ko` 反汇编、档位语义、CMD6/CMD19 流程、错误恢复链、用户态 `Ctrl_Common` 入口、补丁建议**仍成立。
> - **§3.7 的“若成立则……”推理作废**，但“必须实机取证”的方法论保留。
> - **附录的地址速查表**仍可用。
>
> ## 四、受影响的其他报告
>
> 180（已证伪）、181（卡顿现象）、292（D8 已记）。**本文自己已标 C 级/未闭环**，所以这不是“硬结论被推翻”，而是“可疑点被排除”。
>
> 详见：报告 180 §2.4–2.6、§④。
>
> ---

> 分析对象：`rootfs0/lib/modules/4.19.124/extra/sdd.ko`（459,896 B，`.symtab` 完整，883 符号 / 603 函数）
> 方法：objdump 线性反汇编（`sdd.dis`，57,165 行）+ ELF 段/符号/重定位还原（脚本见 `work/sdbug/`）
> 地址约定：下文 `0xNNNN` 均为 **sdd.ko `.text` 段内偏移**（可重定位目标文件，无虚拟地址）。数据符号给出 `.bss`/`.data`/`.rodata` 段内偏移，与 `sdd_syms.json` 一一对应。
> 纯静态分析，未接触相机。

---

## ① 一句话结论

**sdd.ko 里"快卡反而慢"的根因不在读速度，而在"一次失败就全卡重初始化"的错误恢复设计：**
**`Sdd_ReadWrite_sub`（0x2DB80）在读写出错时不是降一档时钟，而是调用 0x2D958，走 `MD_SD_Ctrl_Common` → `MD_SD_Init_Card`（0xD370）把整张卡重新上电、重跑 CMD0/CMD8/ACMD41/CMD2/3/7/9/ACMD51/CMD6/CMD19，而 `MD_SD_Init_Card` 又从**最高档 mode 5 (SDR104)** 重新开始、失败才逐档下探（5→4→3→2→1→0）。**

**卡越快 → 支持/声明的 UHS-I 档位越多 → 起点越高、每档失败都要一次完整上电+初始化+tuning → 进回放时的"卡检查"就是这一串重初始化，耗时随卡的档次上升，于是"快卡更卡、慢卡更好用"。**

配套的两个放大器（同一段代码里都有证据）：

- **`MD_SD1_Soft_Phase_Select`（0x8748）在 tuning 失败时不降速，而是把采样相位**强制写死在 0 相位（日志字符串 `UHS-I Mode Tuning Phase Change 4->0`）**，继续在 SDR104/DDR50 时钟上跑** → 时序余量极小 → 间歇性 CRC/超时 → 再次触发上面的重初始化。
- **`pvc_dfs_lock` 全局互斥 + 每通道信号量**（`Sdd_OS_WaitSemaphore`，句柄 +0x58）在整个「上电+初始化」期间持有 → **双卡时两槽的重初始化被串行化**，这就是"低速卡 + 双卡同时插会卡死"。

---

## ② 现象与网上线索汇总（作为对照基准）

| # | 线索 | 出处 | 本文档对应解释 |
|---|---|---|---|
| ① | 按播放键切回放时相机会做 SD 卡性能检查 | 日本博客 fm77av | 不是"测速"，是 `MD_SD_Init_Card` 的**全卡重初始化阶梯**（见 §④） |
| ② | 切换速度 V10 < V90 < V30，同等级也有差异 | 同上 | 由**卡声明的档位数**与**每档是否失败**决定，不由速度等级决定（`sdd.ko` 里根本没有速度等级解析，见 §⑤-H2） |
| ③ | 最慢的卡（三星 20 MB/s）反而不卡 | 小红书 S9 | 慢卡 `gSD1_Available_Mode` 只有低档位 → 阶梯只有 1~2 步 |
| ④ | 双卡比单卡慢 0.5 s，低速卡+双卡会"プチフリ" | Kakaku | 全局锁 + 每通道信号量串行化（§⑤-H4） |
| ⑤ | 闪迪白卡回放秒开，但 4K 长时间录制会自动中断 | 小红书 S5M2 | 录制走 CMD20/VSC 通道（`MD_SD1_Send_CMD20`、`gSD1_CMD20_VSC_StartRec_Trans_Flg`），与回放用的读写路径是两套错误策略（§⑥） |

---

## ③ sdd.ko 的速度协商代码分析

### 3.1 关键数据：`sdd_clock_mode_tbl`（.rodata + 0x00，7 项 × 8 字节）

```
mode 6 → bit 0x40     mode 5 → 0x20     mode 4 → 0x10     mode 3 → 0x08
mode 2 → 0x04         mode 1 → 0x02     mode 0 → 0x01
```
即"档位"就是位图里的第 mode 位。档位语义（按 SD 规范 + 代码内 cap 反推）：

| mode | 语义 | `MD_SD1_Get_Transfer_Clock` 给出的时钟上限 |
|---|---|---|
| 5 | SDR104（**必须 tuning**） | 206,440 kHz（= PLL 0xC99A × 4） |
| 4 | SDR50（可选 tuning） | 100,000 kHz |
| 3 | DDR50 | 50,000 kHz |
| 2 | SDR25 | 25,000 kHz |
| 1 | High Speed 50 MHz | 50,000 kHz |
| 0 | Default Speed 25 MHz | 25,000 kHz |
| 6 | 特殊：被判为 "UHS-II 卡" | — |

> mode 6 的用法很特殊：`MD_SD1_Init_Card` 一进门就 `tbnz w0,#6`（w0 = `gSD1_Available_Mode`）跳去 `MD_SD1U2_Uhs2CardCheck`（0xD4D8）。**bit6 = "允许尝试 UHS-II"**，由用户态配置位决定，不是卡能力位。

### 3.2 档位合法性：`Sdd_GetAccessMode`（无符号，0x4A0）

```
mode 0/1 → 恒返回 1（永远可用）
mode 2 → gSD1_dev_inf[+20]   mode 3 → [+21]   mode 4 → [+22]
mode 5 → [+23]               mode 6 → [+28]（字节对齐跳位）
```
`sdd_devinfo` 里每个档位一个"允许"字节；`SDD_Init`（0x1660）初始化时把 `[+22]=1`、`[+28]=1`（默认只允许 mode 4 与"UHS-II 探测"）。

### 3.3 降档阶梯一：`Sdd_GetNextLowClockMode`（0x510）

```
入参 (dev, cur_mode)
cur=6 → 从 index1 开始；cur=5 → index2；…；cur=1 → index6
for (i = 起点; i <= 6; i++)
    if (Sdd_GetAccessMode(dev, tbl[i].mode)) return tbl[i].mode;   // 返回下一档更低的可用档
return cur;                                                        // 都不行就原样返回
```
**这是"往下走一档"的唯一实现**，配合 `Sdd_GetAccessModePattern`（0x5D0，把"从某档起所有可用档"合成一个位图）。

### 3.4 降档阶梯二：`MD_SD1_Init_Card`（0xD370）—— 每档一次全卡上电

```
D3D0  gSD1_Max_Clk = 0x32668 (206,440 kHz)      ← 主机侧最高时钟
D3E0  gSD1_Operation_Mode = 0
D3E4  mode = 5                                   ← 永远从 SDR104 起
D3EC  if (!(gSD1_Available_Mode & (1<<mode))) → mode--; if (mode != -1) 继续
D480  MD_SD1_BCLK_Control()                      ← ★ 完整电源循环
D48C  gSD1_Access_Mode = mode
D490  MD_SD1_Initialize()
D498  if (ret & 1)  { 打印 "SDIO1 initialize(UHS1).. failed. retry mode=0x%X"
D49C                 mode--; 回到 D404 }          ← 再走一次全卡上电
```

`MD_SD1_BCLK_Control`（0x3148）在做"设时钟"之前先干这些：

```
Media_Custom_SD_Set_Power(0)  → 断电
Media_Custom_Wait_ms(15)      → 等 15 ms（断电泄放）
Media_Custom_SD_Set_Power(1)  → 上电
Media_Custom_Start_Abort_Timer() / Check_Abort_Timer(等待 reg[0x2C] bit1)
MD_SD1_Set_Signal_Low_Output(0)
```
→ **每失败一档 = 断电 15 ms + 上电斜坡（`gSD1_Power_Wait_Time`）+ 400 kHz 慢时钟重跑整条初始化命令流。**

`MD_SD1_Initialize`（0xBE60）→ `Set_Clock_Divide` → `Start_Chg_Clock(400)` → CMD0 ×3 → CMD8 → CMD55 → `MD_SD1_Initialize_Core`。

### 3.5 `MD_SD1_Initialize_Core`（0xB7E0）—— UHS-I 真正的协商点

按反汇编顺序（含失败返回点）：

```
ACMD41 轮询（1500 ms 超时）→ OCR
CMD2(CID) → CMD3(RCA) → CMD7(select)
B9BC  MD_SD1_Check_Cur_Bus_Power()
      != 1 → BBF0: Set_Bus_Power(0)/Set_Bus_Power(1)/Start_Chg_Clock(400)
      == 1 → BBB8: CMD11（切 1.8 V 信号）→ 失败则 Set_Bus_Power(0) + 报错
BA34  ACMD42（卡检测上拉）  BA40/B460: ACMD13（SD Status）
BAC4  CMD9（读 CSD）→ CMD7
BAD4  MD_SD1_Get_Transfer_Clock(&clk)      ← 时钟由 CSD.TRAN_SPEED 推出（见 3.7）
BAE4  MD_SD1_Start_Chg_Clock(clk)
BAFC  if (返回 > 3) → BD98 MD_SD1_Tuning_Execute()   ← mode 4/5 才 tuning
BB2C  CMD16（块长）  BB44 ACMD51（SCR，判 4-bit 支持）→ ACMD6(2) 切 4-bit
BCD0  MD_SD1_Get_Support_Function()（CMD6 读支持功能）
BE38  if (支持位 & 1) → MD_SD1_Set_Switch_Func(gSD1_Access_Mode, gSD1_Driver_Type, …)
      ← ★ UHS-I access mode 切换（CMD6 switch）
```

### 3.6 CMD6 切换的"过严校验"：`MD_SD1_Set_Switch_Func`（0x69D0）+ `MD_SD1_Switch_Function`（0x68B0）

`MD_SD1_Set_Switch_Func` 的四条拒绝路径（字符串偏移已按 `.rodata.str1.8` 换算）：

| 地址 | 条件 | 打印 | 结果 |
|---|---|---|---|
| 0x6B30 | `reg[0x3C]` bit19 == 0（未进 1.8 V 信号） | `… Bus Power is not 1.8V` | 返回 0 |
| 0x6BD8 | `MD_SD1_Get_Cur_Consumption` 返回 0（CMD6 状态里**最大电流**字段为 0） | `… Max Current Consumption Error` | 返回 0 |
| 0x6C38 | `MD_SD1_Switch_Function` 返回 0（**access mode 切换失败**） | `… UHS-I Mode and Current Limit Switch Error` | 返回 0 |
| 0x6C18 | 同上但走"仅电流/驱动能力"分支 | `… Driver Strength Switch Error` | 返回 0 |

`MD_SD1_Switch_Function`（0x68B0）发 **CMD6(arg | 0x80000000)**，然后逐 nibble 校验卡返回的 *Function Selection*（`gSD1_SFS[14..16]` 拼成 24 bit）：

```
for (i = 0; i < 0x18; i += 4) {
    nib = (arg >> i) & 0xF;
    if (nib == 0xF) continue;                 // 0xF = 不改这一组
    if ((0xF << i) & ~ret) == 0) → error 0x50;  // 返回位图里该组 4 位必须全置 1
    if ((((arg ^ ret)) & (0xF << i)) != 0) → error 0x50;   // 返回值必须与请求值完全相等
}
```
→ **任何"卡返回的组值与我请求的不完全一致 / 某组支持位没全置 1"都判失败**。这是典型的 UHS-I 兼容性地雷：不同厂商对未选中的 function group 返回 0 还是原值、对 support 位图的填充方式并不统一。

### 3.7 时钟实际值：`MD_SD1_Get_Transfer_Clock`（0x4118）→ `MD_SD1_Set_Clock_Divide`（0x3D18）

```
t    = (CSD[3] >> 3) & 0xF      // TRAN_SPEED 时间值 1..15（×100 后为 100..800）
unit =  CSD[3] & 0x7            // 0=100kbit 1=1Mbit 2=10Mbit 3=100Mbit
rate = t * {1,10,100,1000}[unit]        // 单位 kHz
cap  = { mode5:206440, mode4:100000, mode1/3:50000, 其它:25000 }[gSD1_Operation_Mode]
clk  = min(rate, cap)
```
```
MD_SD1_Set_Clock_Divide(khz):
    if (khz > gSD1_Max_Clk) khz = gSD1_Max_Clk;
    gSD1_dev_inf[+68] = khz;
    switch (gSD1_Access_Mode) {
      case 5: v = min(khz, 0x32668); Media_Custom_SD_Set_Clock_Uhs2(v >> 2);  // 单位 4 kHz
              if (Media_Custom_SD_Get_Clock_Uhs2()<<2 > v) 调整分频;  break;
      case 4/3/…: …
      default: 400 kHz 起 …
    }
```

> ⚠ **一个高危可疑点（C 级，需实机取证）——两个"互相矛盾"的事实同时成立**
>
> **(i) 档位上限的分支键与档位编码差 2。**
> `MD_SD1_Set_Switch_Func` 在 0x6A68 / 0x6ACC 处执行 `gSD1_Operation_Mode = access_mode + 2`：
>
> | access mode（= CMD6 group1） | 0 default | 1 high speed | 2 SDR12 | 3 SDR25 | 4 SDR50 | 5 SDR104 |
> |---|---|---|---|---|---|---|
> | 写入 `gSD1_Operation_Mode` 的值 | 2 | 3 | 4 | 5 | **6** | **7** |
>
> 而 `MD_SD1_Get_Transfer_Clock` 的分支是 `mode==1 \| 3 → 50000`、`mode==4 → 100000`、`mode==5 → 206440`、**其 它 → 25000**。
> 也就是说：`100000 / 206440` 这两个"高速档上限"实际落在 SDR12/SDR25 上，而**真正需要它们的 SDR50(6)/SDR104(7) 掉进了 `else → 25000` 分支**。
>
> **(ii) 而且 `Get_Transfer_Clock` 在时序上跑在 CMD6 切换之前。**
> `MD_SD1_Initialize_Core` 里 0xBAD4 调 `Get_Transfer_Clock`、0xBAE4 调 `Start_Chg_Clock(clk)`，而 CMD6 切换在 0xBE48（`MD_SD1_Set_Switch_Func`）。切换成功后**没有任何一处再调 `Start_Chg_Clock`**（`Set_Switch_Func` 只写 `reg[0x3C]` 的驱动能力/信号电压位，见 0x6ACC~0x6B18）。
> 即：时钟是在 `Operation_Mode == 0`（`Init_Card` 0xD3E0 刚清零）时算出来的 → cap = 25000 kHz → **UHS-I 切换完成后时钟仍是 ≤25 MHz**。
>
> **(iii) 于是时钟 = `min(CSD.TRAN_SPEED, 25000)`。** 若卡 CSD 的 TRAN_SPEED 停在 `0x32`（极常见），SDR104 实际只跑 **25 MHz ≈ 12.5 MB/s**。
>
> **但这条与"该机型 UHS-I 实测可达 ~90 MB/s"的公开数据相冲突**，所以必须实机取证才能定论。**取证方法（按优先级）**：① 用读卡器 dump 快/慢两张卡的 CSD[3]；② 从 `debug_log` 或加打印读出 `gSD1_dev_inf+0x64`（当前档）与 `+0x68`（实际写入的 kHz）；③ 直接跑一次顺序读到 /dev/sdd0 用 iostat 量实际带宽。三者任一即可证伪或坐实。
>
> （附注：`gSD1_Operation_Mode` 的写入点共 4 处：0xD3E0 `=0`、0x6D58 `=0`、0x6E78 `=w21`（均在 `MD_SD1_Set_High_Speed`）、0x6ACC `=access+2`（`Set_Switch_Func`），另有 UHS-II 路径若干。读取点 20 余处。）

### 3.8 4-bit 总线

有。`ACMD51(SCR)` 判 `SCR bit2`，然后 `ACMD6(2)` 切 4-bit（`MD_SD1_Set_Bus_Witdh4`）；`MD_SD1_Set_Bus_Power` 管 1.8 V/3.3 V。**没有 8-bit**（SD 不支持）。

### 3.9 tuning

- `MD_SD1_Tuning_Execute`（0x85D0）：清结果 → 若 `gSD1_Access_Mode==5` 置 `reg[0x108] |= 0x10000` → 置 `reg[0x3C] |= 0xC0` → **最多 8 次 CMD19**（`MD_SD1_Send_Command19`），每次查 `reg[0x3C]` bit22（tuning 完成位）：
  - bit22 置位 + bit23 置位 → 成功，`gSD1_Tune_Result = reg[0x10C] & 0xFF`（采样点），返回 1
  - 8 次都没完 → `gSD1_dev_inf[+236] |= 1`（错误标志），返回 0 → 上层 `Initialize_Core` 直接失败（`BDA4: b b928`）
- `MD_SD1_Soft_Phase_Select`（0x8748）：只在 mode 4/5 生效；当 `reg[0xE8] & 0x700000`（数据错误位）且 `gSD1_Tune_Result == 0xFF`（tuning 从未成功）时：
  ```
  reg[0x108] = (reg[0x108] & ~0xFF) | 0x101;   // 相位强制 0
  dev_inf[+244] = 1;                            // 只置个标志防重入
  printk("SDIO MD_SD1_Soft_Phase_Select() UHS-I Mode Tuning Phase Change 4->0")
  ```
  **→ 不降时钟、不降档位，只把相位钉死。**

### 3.10 ioctl 面（57 个命令的来源）

- `Sdd_Ioctl_sub`（0x15C8）是 **58 项跳转表**（`.rodata + 0x58`，`cmd = w1 & 0xFFFF`，`cmd > 0x39` 返回 10）：表内 **22 项非空**（0x00→0x858、0x04→0x1548、0x06→0xD38、0x07→0x1468、0x0A→0x830、0x0E→0x800、0x0F→0x13A0、0x11→0x1350、0x24→0x928、0x31→0xB90、0x32→0x12B8、0x34→0x1220、0x35→0x8C0、0x36→0x898、0x37→0x988、0x38→0x7D8、0x39→0x868，0x0B/0x10/0x12 共用 0x860 桩函数），其余 36 项为 NULL → 返回 22。
- 真正的 `SDD_Ioctl`（0x1D28 起，主体在 0x1E60）用 **32 位 `_IOW(0x5D, nr, size)` 幻数**分发，首个比较值是 `0x80045D05`（= `_IOW(0x5D, 5, 4)`）。**所以"57 个 ioctl"是把 `0x5D00..0x5D39` 这一族全算上了，实际实现 22 个。**
- 每个 ioctl 都在 **`Sdd_OS_WaitSemaphore(dev + 0x58)` / `SignalSemaphore`** 之间执行（0x1DD0 / 0x1DFC）→ **所有卡操作串行**。

---

## ④ "进回放性能检查"的追踪 —— 结论：**没有测速代码，只有"重初始化"**

在 `sdd.ko` 全模块 2,197 条字符串、603 个函数里，**不存在任何"测速 / benchmark / 读吞吐测量 / 延迟统计"的实现**：没有计时累加器、没有吞吐计算、没有"选不同读模式"的分支。唯一的"性能相关"全局量是 `gSD1_Max_Clk`（常量 206,440）、`gSD1_Transfer_Clock`（CSD 推出来的时钟）和 `gSD1_Tune_Result`（tuning 采样点）。

能对上"按播放键 → 卡检查 → 卡一下"的代码只有三处，而且都在**首次打开 + 首次读**这条链上：

### 4.1 应用层打开卡（`dfs`，rootfs0/usr/pvc/bin/dfs）

```
"modprobe sdd debug_log_addr=%lld debug_log_size=%d"
"/dev/sdd0"  "/dev/sdd1"  "EXFAT"  "SDM_NVM_Read_Write Error (R)/(W)"
```
→ `modprobe` 加载模块（`SDD_Init` 建 2 个 cdev、建 50 单位周期检测定时器、`Sdd_OS_CreateEventFlag/CreateSemaphore/CreateCyclicHandler`），`open("/dev/sddN")`，读 0 号扇区认 exFAT。

### 4.2 `SDD_Open`（0x1850）→ `Register_Access_Set_CLKSTOP`

打开即动**时钟停止寄存器**（`CLKSTOP`），即开卡瞬间会重新配置时钟域。

### 4.3 第一次读/写就走 §⑤ 的错误恢复路径

`Sdd_ReadWrite_sub`（0x2DB80）是 `/dev/sddN` 的 read/write 公共实现：

```
2DBC0  retry = handle[+44]                       // 重试次数（来自用户态结构体）
2DC40  Sdd_OS_ClearEventFlag(handle+0x78, -1)
2DC5C  Sdd_OS_StartCyclicHandler(handle+0xA8)    // 起 50 单位周期中断处理
2DC64  timeout = (blocks*512 > 0x1E00000) ? 0xD2000 : max(blocks*512*15, 3000)
2DD08  MD_SD_Read / MD_SD_Write / MD_SD_Read_Ex / MD_SD_Write_Ex
2DD10  if (ret == 0) → 等完成；否则 ↓
2DD14  if (retry == 0) goto 2DF28
2DD20  ★ bl 0x2D958        ← 见下，一次"降一档"= 整卡重初始化
2DD28  retry--; 重发本次传输
……
2DE50  事件 bit3 → 停, 返回 13
2DE54  事件 bit0 → 2DEC0 推进指针继续
2DE5C  事件 bit2 → MD_SD_End_Timeout
2DE60  事件 bit1（数据错误）→ MD_SD_Get_Status + MD_SD_Select_Phase（= 重跑 tuning）
2DF28  retry 用尽 → Sdd_OS_StopCyclicHandler → ★ bl 0x2DA70（强制回到 handle[+252] 档）
2DF38  handle[+16]++（上限 0x13 = 19 次）
```

### 4.4 0x2D958 / 0x2DA70 —— "换档 = 整卡重初始化"

两个函数几乎同构（0x2D958 取"下一低档"、0x2DA70 取"指定档"）：

```
MD_SD_Get_Dev_Info(ch, &info)                 // 读当前档 info.mode
mode = Sdd_GetNextLowClockMode(handle, info.mode)     // 0x2D958 版
      （或 handle[+252]）                              // 0x2DA70 版
if (mode == info.mode) return 0;                       // 没得降就算了
pattern = Sdd_GetAccessModePattern(handle, mode)       // 合成新的允许档位位图
info = { pattern, handle[+256], handle[+260], handle[+268], handle[+272] }
MD_SD_Ctrl_Common(ch, &info)                  // 0x188F0 → 写 gSD1_Available_Mode 等（见 4.5）
MD_SD_Init_Card(ch)                           // ★ 0x188B8 → 0xD370：整卡上电 + 全命令流 + tuning
MD_SD_Get_Dev_Info(ch, &info)
MD_SD_Set_Driver_Type(ch, Sdd_GetDriverType(handle, mode))
```

### 4.5 `MD_SD1_Ctrl_Common`（0xD660）—— 用户态直接改"允许档位"

```
gSD1_Available_Mode        = cfg[0]          // ← 档位位图，直接决定 Init_Card 从哪档起
gSD1U2_Interface_Mode      = (cfg[1]==0xFF) ? 1 : cfg[1]
gSD1U2_Speed_Range         = (cfg[2]==0xFF) ? 1 : (u8)cfg[2]
gSD1_Power_Limit           = (u8)cfg[3]
gSD1U2_Power_Limit         = (u8)cfg[4]
gSD1_dev_inf[+16..+31]     = cfg[+24..+39]
```

**⇒ 所谓"进回放时的卡性能检查"实际是：应用层把一张卡的档位位图交给 sdd.ko，sdd.ko 从最高档 mode 5 开始试，失败就整卡上电重来一档一档下探；第一次读又出错就再降一档、再整卡上电。用户看到的"卡一下 2~5 秒"= 若干次 (断电 15 ms + 上电斜坡 + 400 kHz 全命令流 + 8×CMD19 tuning + CMD6 切换) 的累加。**

---

## ⑤ 六个假设的逐条验证

### H1 tuning 失败 → 抗性差 → **成立（强证据，主因之一）**

| 证据 | 位置 |
|---|---|
| tuning 最多 8 次 CMD19，全失败即判整次初始化失败 | 0x85D0（`mov w19,#8` @ 0x861C；8 次后 `dev_inf[+236] |= 1`） |
| tuning 失败**不降时钟**，只把相位钉死为 0 | 0x8748，`reg[0x108] = …\|0x101`；字符串 `.rodata.str1.8+0x8F8` |
| 该字符串只在 mode 4/5 才可能打印 | 0x875C/0x8774 `cmp w0,#4` / `cmp w0,#5` |
| 数据错误时立即重跑 tuning（8×CMD19） | `Sdd_ReadWrite_sub` 事件 bit1 → `MD_SD_Select_Phase`（0x2DE70）→ `MD_SD_Soft_Phase_Select` |

**结论**：SDR104/DDR50 下 tuning 失败或漂移的卡会持续"相位钉 0 + 高时钟"运行，误码 → 重试/tuning/重初始化。**慢卡停在 mode ≤ 3，压根不走 tuning**，所以慢卡反而稳——与现象③完全吻合。

### H2 速度等级检测错误 → **否定（sdd.ko 根本没有速度等级解析）**

- 全模块无 Speed Class / UHS Speed Class / Video Speed Class 的解析代码；唯一与 "VSC" 有关的是 `MD_SD1_Send_CMD20` 与 `gSD1_CMD20_VSC_StartRec_Trans_Flg`（CMD20 用于**录制**时的速度等级声明）。
- 档位选择只看两件事：`CSD[3]` 的 TRAN_SPEED（§3.7）+ CMD6 的功能支持位。
- 所以"V10 < V90 < V30"的排序**不是按等级判断的结果**，而是"每张卡实际声明了哪些档位 + 哪些档位会失败"的副产物。**这一点与博客作者"同等级不同卡也不同"的观察一致。**

### H3 预读/缓存策略 → **在 sdd.ko 层不成立；FS 层未能证实**

- sdd.ko 是**裸扇区字符设备**，`read/write` 直接 `MD_SD_Read_Ex/Write_Ex`，**没有 readahead、没有 page cache、没有 O_DIRECT 分支**。
- 预读/缓存只可能在用户态 `dfs`（`pread/pwrite`）里。`dfs` 有 4,818 个符号、481 KB，本次时间盒内未做全量反编译；**未发现任何"按卡速选不同块大小"的常量表**（strings 里无 buffer/burst/readahead 相关），倾向"不成立"，但标记为**未闭环**。

### H4 双卡仲裁 → **成立（放大器）**

- `pvc_dfs_lock.ko` 只导出 `pvc_dfs_lock/pvc_dfs_unlock` 两个函数，包 `mutex_lock/unlock`；`modules.dep` 里 `extra/sdd.ko: extra/pvc_dfs_lock.ko`。
- sdd.ko 内部每个通道还有自己的信号量与事件标志：`SDD_Ioctl` 全程持 `Sdd_OS_WaitSemaphore(dev+0x58)`；`Sdd_ReadWrite_sub` 全程持事件标志 + 周期定时器。
- `MD_SD_Init_Card`（0x188B8）/`MD_SD_Ctrl_Common`（0x188F0）/`MD_SD_Get_Dev_Info`（0x18B40）/`MD_SD_Set_Driver_Type`（0x18E38）都是 `switch(ch)` → `MD_SD1_*` / `MD_SD2_*` 的同构双份实现（0xD370 vs 0x24430，0x85D0 vs 0x1D028……），**两槽共用同一套时钟/电源回调（`Media_Custom_SD_*`）**。
- ⇒ 双卡时"两槽各自重初始化"被全局锁 + 共用时钟/电源串行化，**总耗时不是 2× 而是 >2×**（每次换档还要保证另一槽时钟不被打断）。这解释了现象④。

### H5 供电/信号完整性 → **成立（快卡的触发点）**

`MD_SD1_Set_Switch_Func` 把三件事都当成**硬失败**（返回 0 → 上层判整次初始化失败 → 降档）：

1. 未进 1.8 V 信号（`reg[0x3C]` bit19 == 0）→ `Bus Power is not 1.8V`
2. CMD6 状态里的最大电流字段为 0 → `Max Current Consumption Error`
3. 驱动能力（drive strength）切换未成功 → `Driver Strength Switch Error`
4. UHS-I access mode / 电流限制切换失败 → `UHS-I Mode and Current Limit Switch Error`

卡越快 → 越依赖 1.8 V 信号 + 大电流限值 + 特定 drive strength（Type A/C/D）→ **越容易在这四关里栽**→ 直接掉档重来。慢卡根本不需要进 UHS-I 这四关（`gSD1_Access_Mode ≤ 1` 时走 `MD_SD1_Set_High_Speed`，见 0xBB84 / 0x6D20），所以稳。

### H6 挂载参数（cluster size / 预读）→ **否定**

- sdd.ko 不认识文件系统，只按 LBA 收发扇区；exFAT 的 cluster size、预读都在 `dfs` / 内核 exfat 侧，**没有任何"按卡不同给不同挂载参数"的代码路径**。
- `dfs` 里与介质相关的只有：`modprobe sdd debug_log_addr=…`、`/dev/sddN`、`EXFAT`、`SDM_NVM_Read_Write`、`eep read/write error [drv info sd]`。

---

## ⑥ 回放路径分析

```
用户按播放键
   ↓
应用层（RTOS/PR 侧 UI + Linux 侧 dfs/psm）
   ↓ dfs: modprobe sdd → open("/dev/sdd0") → SDD_Open(0x1850) → Register_Access_Set_CLKSTOP
   ↓ 读 0 号扇区认 "EXFAT"，读 FAT/目录项（普通 pread/read 循环）
   ↓
sdd.ko: SDD_Read(0x1B38, 74 行) → Sdd_OS_WaitSemaphore → Sdd_ReadWrite_sub(0x2DB80) → SignalSemaphore
   ↓
MD_SD_Read / MD_SD_Read_Ex (0xD730 / 0xDB54) → MD_SD1_Read_Sector → 硬件
```

要点：

- **没有 O_DIRECT、没有大块预读**：每一次 `read()` 就是一个独立的多扇区传输（`blocks<<9` 决定长度，单次上限 0x1E00000/512 = 61,440 块 ≈ 30 MB 才切大超时档）。
- **每次 read/write 都过一次全局信号量**（`dev+0x58`），所以回放时的读是**严格串行**的，无法靠并发掩盖单次抖动。
- **单次读失败 = 整卡重初始化**（§4.3/4.4），这个代价在回放时表现为"画面卡住 2~5 秒"。
- **录制走另一条路**：`MD_SD1_Send_CMD20` + `gSD1_CMD20_VSC_StartRec_Trans_Flg`（VSC = Video Speed Class 起始录制事务），与回放的错误恢复策略不同（录制时对延迟更敏感、对重试更保守）→ 这解释了现象⑤"同一张卡回放快、录制却中断"：两个场景对同一张卡的**协商结果与失败处理不同**。

---

## ⑦ 结论与建议

### 7.1 BUG 定位（按置信度排序）

| 级别 | 问题 | 代码位置 | 后果 |
|---|---|---|---|
| **A（主因）** | 错误恢复 = **整卡重新上电 + 全命令流 + tuning**，而不是降一档时钟 | `Sdd_ReadWrite_sub` 0x2DD20 / 0x2DF30；`MD_SD1_Init_Card` 0xD370；`MD_SD1_BCLK_Control` 0x3148 | 单次误码 → 数百 ms~数秒卡顿；快卡命中概率高 |
| **A（主因）** | 初始化永远从 **mode 5（SDR104）** 起，逐档下探，每档一次完整电源循环 | 0xD3E4 `mov w19,#5`；0xD3FC~0xD410 循环 | 快卡档位多 → 起点高 → 试错次数多 → 更慢 |
| **B** | tuning 失败**不降速**，强行把相位钉 0 继续跑高时钟 | `MD_SD1_Soft_Phase_Select` 0x8748 | 长期工作在时序边缘，误码率升高 → 喂给 A |
| **B** | CMD6 switch 的返回校验过严（要求返回值与请求**逐 nibble 全等**、组支持位全 1） | `MD_SD1_Switch_Function` 0x68B0（0x6978 附近） | 部分"能跑 SDR104"的卡被判失败 → 不必要的降档 |
| **B** | 1.8 V / 最大电流 / drive strength 任一不满足即整次初始化失败 | `MD_SD1_Set_Switch_Func` 0x69D0 | 快卡/新卡兼容性地雷 |
| **C（待验证）** | 时钟 = **min(CSD.TRAN_SPEED, 档位上限)**；且上限分支键 `gSD1_Operation_Mode` 与档位编码**差 2**、`Get_Transfer_Clock` 又跑在 CMD6 切换**之前**、切换后不再改频 | 0x4118 / 0x3D18 / 0xBAD4（顺序）/ 0x6ACC（`access+2`） | 若成立，SDR50/SDR104 实际只跑 ≤25 MHz，且"降档"降的其实是**虚假的档位**（时钟早已封顶） |
| **C** | 全局锁 + 每通道信号量横跨整个重初始化 | 0x1DD0、0x2DC44、`pvc_dfs_lock.ko` | 双卡时长 >2× |

### 7.2 能不能改

| 改法 | 可行性 | 说明 |
|---|---|---|
| **改 `dfs`/应用层下发的档位位图** | **最可行**（用户态，无需动 .ko） | `MD_SD1_Ctrl_Common` 直接吃 `cfg[0] → gSD1_Available_Mode`。把位图限制成 `0x03`（只 mode 0/1）即可**彻底跳过 SDR104/SDR50/tuning/SDR104 重初始化**，代价是峰值带宽降到 ~12–25 MB/s。若只想去掉最脆的 SDR104，用 `0x3F`（去掉 bit5）。 |
| 重编 sdd.ko（去掉"失败即整卡重初始化"，改成"单次传输重试 → 降一档时钟但不重初始化"） | 技术上可行、风险高 | 无源码，需二进制补丁；且模块 `license=Proprietary`、无 `MODULE_SIG`，加载不受阻（报告137）。改动点在 0x2DD20 与 0x2D958 的调用点，用 NOP 掉 `bl` 即可让它"只重试不降档"。**变砖风险自担（见报告175）。** |
| 改 `MD_SD1_Init_Card` 起始档（`mov w19,#5` → `#1`） | 一行补丁 | 0xD3E4 处指令原值 `528000B3`（`mov w19,#5`）改成 `52800033`（`mov w19,#1`）即"起来就是 High Speed，不下探"。注意：按 §3.7 疑点，时钟可能早已封顶在 25 MHz，此补丁只去掉"下探开销"，不提升带宽。 |
| 调 `debug_log_addr` 看日志 | **强烈建议先做这个** | 模块参数 `debug_log_addr`/`debug_log_size`，`Media_Custom_Info_Printer` 会打印 `SDIO1 initialize(UHS1).. failed. retry mode=0x%X` 与 `UHS-I Mode Tuning Phase Change 4->0`。**如果相机 dmesg / debug log 里能看到这两行，本报告的主因就被现场坐实了。** |
| 改 exFAT 挂载参数 / cluster size | 无效 | sdd.ko 不认文件系统；不是本 BUG 的成因 |

### 7.3 用设置规避（不改固件）

1. **单卡使用**：双卡会让两槽的重初始化串行化叠加（H4）。
2. **优先 V30、避开 V60/V90 与"标称 SDR104"的 UHS-I 卡**：V60/V90 卡必然声明高档位、必然进 tuning，正是掉进阶梯概率最高的一类；V30 卡很多只到 SDR50/High Speed，反而稳。这与用户"只能用 V30 的部分卡"的实测完全一致。
3. **改用 UHS-II 卡**：UHS-II 走 `MD_SD1U2_*` 完全不同的路径（`gSD1_Max_Clk = 0xC99A`，`MD_SD1U2_Initialize`），**不经过 UHS-I 的 5→0 降档阶梯**，是这台机器上最稳的快卡方案。
4. **卡上少放小文件 / 减少目录层级**：回放首屏要遍历目录树，每多一次读就多一次撞上错误恢复的机会。
5. **进回放前先等一拍**：第一次进回放会触发完整初始化，之后短时间内不再重来。

### 7.4 让快卡也正常的"根治"方向（若要继续深挖）

1. **先取证**：把 `debug_log_addr` 挂上，抓 `initialize(UHS1).. failed. retry mode=0x%X` 的 mode 序列 —— 一条日志就能确定"到底是哪个档在失败"（SDR104 失败？还是 SDR50 就失败？）。
2. **验证 C 级可疑点**：抓两张卡的 CSD（CMD9 前 16 字节），看 `CSD[3]` 是否 0x32 且与实测带宽成比例。这一步能一票确认 §3.7 的 `min()` 限速。
3. **验证 tuning 假说**：`gSD1_Tune_Result`（.bss+0x4A0）是否长期为 `0xFF` —— 若为 0xFF，说明 tuning 从未成功，相位一直是钉死的 0。
4. **二进制补丁最小试验**：先只改 `MD_SD1_Init_Card` 起始档（0xD3E4）为 mode 1，观察"进回放是否不再卡"；不改错误恢复逻辑，风险最低。
5. **dfs 侧软补丁**：`LD_PRELOAD` 拦截 `open("/dev/sdd0")` 后的 ioctl，把 `MD_SD_Ctrl_Common` 的 `cfg[0]` 改成 `0x03`（需要先确认 dfs 是否动态链接、以及那个 ioctl 的编号；`dfs` 有 `ioctl` 的 PLT 项，可行）。

---

## 附：本次分析的边界（未闭环项，明确说明）

| 项 | 状态 | 原因 / 下一步 |
|---|---|---|
| 用户态"性能检查"到底在哪个二进制 | **未闭环** | `sdd.ko` 内确认无测速代码；`dfs`（481 KB / 4,818 符号）只做了字符串与调用面分析，未全量反编译。下一步：对 `dfs` 的 `ioctl` 调用点做 xref（`dfs_xref.txt` 已有基础）。 |
| `MD_SD1_Get_Transfer_Clock` 的时钟封顶是否真实生效 | **未闭环（C 级）** | §3.7 的三条线索指向"UHS-I 时钟被卡在 25 MHz"，但与公开实测 ~90 MB/s 冲突。必须实机取证（dump CSD / 读 `dev_inf+0x68` / 量带宽）。 |
| 实际发生在哪一档 | **未闭环** | 需要 `debug_log` 里的 `initialize(UHS1).. failed. retry mode=0x%X` 序列。 |
| `MD_SD1_Set_Driver_Strength_Select`（0xC1E8）/ `MD_SD1_Set_Driver_Type`（0xE878）对兼容性的影响 | **部分** | 已确认 drive strength 是 CMD6 的一个 function group，切换失败即整次初始化失败（§3.6）；具体 Type A/C/D 的选择逻辑未逐行读完。 |
| CMD20（VSC）录制路径的具体策略 | **部分** | 已确认存在 `MD_SD1_Send_CMD20` + `gSD1_CMD20_VSC_StartRec_Trans_Flg`，与回放路径分离；未逐行读 `MD_SD1_Send_CMD20`（0xDF1C 附近）。 |

---

## 附：本文引用的关键地址速查

| 符号 | 地址 | 作用 |
|---|---|---|
| `sdd_clock_mode_tbl` | `.rodata+0x00` | 档位 ↔ 位图 |
| `sdd_botch_tbl` | `.rodata+0x38` | {0,1} = 两槽物理通道号 |
| `Sdd_GetAccessMode` | 0x04A0 | 单档是否允许 |
| `Sdd_GetNextLowClockMode` | 0x0510 | 取下一低档 |
| `Sdd_GetAccessModePattern` | 0x05D0 | 档位位图合成 |
| `Sdd_GetDriverType` | 0x0768 | 驱动能力选择 |
| `Sdd_Ioctl_sub` | 0x15C8 | 58 项 ioctl 跳转表（22 项有效） |
| `SDD_Init` | 0x1660 | 建 cdev、50 单位周期检测 |
| `SDD_Open` | 0x1850 | 开卡 + `Register_Access_Set_CLKSTOP` |
| `SDD_Read` / `SDD_Write` | 0x1B38 / 0x1C30 | fops → `Sdd_ReadWrite_sub` |
| `SDD_Ioctl` | 0x1D28（主体 0x1E60） | `_IOW(0x5D,nr,…)` 分发 |
| `MD_SD1_BCLK_Control` | 0x3148 | **电源循环**（断开 15 ms → 上电） |
| `MD_SD1_Set_Clock_Divide` | 0x3D18 | 写时钟发生器（`_Uhs2` 单位 4 kHz） |
| `MD_SD1_Start_Chg_Clock` | 0x4028 | 停钟→改频→等 reg[0x2C] bit1 |
| `MD_SD1_Get_Transfer_Clock` | 0x4118 | CSD.TRAN_SPEED → kHz，按档位封顶 |
| `MD_SD1_Switch_Function` | 0x68B0 | CMD6 + 过严校验 |
| `MD_SD1_Set_Switch_Func` | 0x69D0 | 1.8V/电流/驱动能力 + access mode 切换 |
| `MD_SD1_Set_High_Speed` | 0x6D20 | 非 UHS 卡的 High Speed 切换 |
| `MD_SD1_Tuning_Execute` | 0x85D0 | 8×CMD19，硬件 tuning 位 |
| `MD_SD1_Soft_Phase_Select` | 0x8748 | **tuning 失败 → 相位钉 0** |
| `MD_SD1_Initialize_Core` | 0xB7E0 | UHS-I 完整协商流程 |
| `MD_SD1_Init_Card` | 0xD370 | **5→0 档位阶梯 + 每档电源循环** |
| `MD_SD1_Ctrl_Common` | 0xD660 | `cfg[0] → gSD1_Available_Mode` |
| `MD_SD_Init_Card`/`Ctrl_Common` | 0x188B8 / 0x188F0 | 双通道分派 |
| 降档函数（下一低档） | 0x2D958 | 内部无符号；被 `Sdd_ReadWrite_sub` 调用 |
| 换档函数（指定档） | 0x2DA70 | 内部无符号；重试用尽后调用 |
| `Sdd_ReadWrite_sub` | 0x2DB80 | **read/write + 错误恢复阶梯** |
| `gSD1_Available_Mode` | `.data+0x20` | 允许档位位图（用户态可写） |
| `gSD1_Access_Mode` | `.data+0x1C` | 当前档位 |
| `gSD1_Max_Clk` | `.data+0x14` | 206,440 kHz（UHS-II 路径 51,610） |
| `gSD1_Operation_Mode` | `.bss+0x3F0` | **只有清零一处写**（可疑） |
| `gSD1_Tune_Result` | `.bss+0x4A0` | tuning 采样点；0xFF = 从未成功 |
| `gSD1_dev_inf` | `.bss+0x4C8` | 每通道设备信息 |
| `gSD1_CSD` | `.bss+0x3D8` | CSD 16 字节；`[3]` = TRAN_SPEED |

## 附：本次生成的取证脚本（`work/sdbug/`）

| 文件 | 说明 |
|---|---|
| `elf_dump.py` | ELF 段表 + 符号表提取，导出 `.rodata/.data/.bss/.rodata.str1.8` 原始字节 |
| `dump_rodata.py` | `.rodata` 逐字带符号/重定位注释 dump（`sdd_clock_mode_tbl` 就是这样读出来的） |
| `callgraph.py` | 从 `sdd.dis` 抽函数边界 + 调用/被调用图 → `sdd_callgraph.json` / `sdd_callers.json` |
| `mystrings.py` | 自建 strings（带偏移） |
| `sdd_syms.json` / `syms2.json` | 全量符号表 |
| `sec.rodata.bin` / `sec.data.bin` / `sec.bss.bin` / `sec.rodata.str1.8.bin` | 关键段原始镜像 |
| `psm_strings.txt` / `dfs_strings.txt` | 两个用户态程序的全量字符串（带偏移） |
