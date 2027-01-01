# 50 · AVIO 音频未决深挖（AUDMAP/AAC/CODEC/CPLL/MED4/MISC，10 条）

> **2026-12-24 实拍更正**：Codec 实拍丝印为 **CS47L35**（[照片](../../14_视频音频/evidence/CS47L35_board_20261224.jpg)）；按 CS47L35 手册，本机 `0x101=0x444` → SYSCLK **98.304 MHz**，`MCLK1=12.288 MHz`，`0x100[1:0]=2` → SYSCLK 自动分频。下文 `9.216 MHz` / CS47L90 / `CLK_32K_SRC=2` 未决均是更正前快照，以报告 §112 顶部更正与 §122/[18 号音频说明](../../14_视频音频/18-Codec实拍与音频能力边界-20261224.md)为准。

> **2026-12-16 复核更新**　旧公共页与通道页坐标错位。AUCC 首路 `0x0E201014`，公共页 +0x14 为 AULBE。47 项映射、两条任务和音乐路径见 [音频](../56_逐项复算/audio/README.md) 与 [音乐](../56_逐项复算/sound/README.md)。 以下为旧轮记录，数字与判断按当时观测范围保留。

> 对象：LUMIX DC-S5M2X（MC8223X）V2.7 离线包与既有复核产物；日期 2026-12-15。
> 范围：`全量逐项复核.csv` / `44_媒体前端未决` / `35_未决媒体固件` 中保留的 10 条：
> `AUDMAP-0070`、`AUDMAP-0072`、`MISC-0103`、`AAC-0048`、`AAC-0056`、`CODEC-0216`、`CPLL-0025`、`CPLL-0027`、`CPLL-0030`、`MED4-0002`。
> 性质：**离线静态只读**。未联网、未接触真机/模拟器、未改动任何原件；只新增本目录四件（`rid.csv`、`targets.csv`、`README.md`、`复算.py`）。

## 1. 结果总览

| RID | 测试 | 结果 | 一句话 |
|---|---|---|---|
| AUDMAP-0070 | AVIO 名→MMIO 偏移映射 | **限定** | 32 组通道寄存器名→通道偏移 R 已锁定（0x0E200000+n*0x1000+R）；约 10 个全局/公共名仍待映射到主控窗 |
| AUDMAP-0072 | music 组件 NAND 读取/解码 | 未决 | 25_music.bin 为 3.4 MB 原始样点型数据；sound.raw 串/指针槽已定位，但与 music 及 NAND reader 的链路未证 |
| MISC-0103 | music 资源 NAND 读取定位 | 未决 | 同 AUDMAP-0072；未找到 NAND/page 句柄或 music 槽读取调用 |
| AAC-0048 | BCLK 主从/分频真机判据 | 未决 | Codec 静态自洽；AVIO 时钟字段定位到每通道 AUCC（0x0E200014+ch*0x1000）的 bit31/bit30 等，缺录音/放音态实读 |
| AAC-0056 | AUD_IN 与 AVIO DMA 握手 | 未决 | 补到 RTOS AUD_IN/AUD_OUT 任务记录与名称串表；仍缺任务体→AVIO DMA 中断/邮箱/门限及 INTID 绑定 |
| CODEC-0216 | Codec CLK_32K_SRC=2 源枚举 | 未决 | 本地驱动只有字段定义；Arizona 枚举为寄存器 0/1/2=MCLK1/MCLK2/NONE，Madera SRC=2 仍无手册/回读证据 |
| CPLL-0025 | MCLK1 物理来源候选（AVIO AUMCLKO） | 未决 | MCLK1=9.216 MHz（◇）；AUCC 定位更精确；AVIO AUMCLKO vs 板级 XO 未定 |
| CPLL-0027 | PLL_AUDIO 频率静态定位 | 未决 | CCU clk 无 audio 项；RTOS/app 未定位 PLL_AUDIO 频率表/常量 |
| CPLL-0030 | AVIO DIVMCK/DIVMCKO 实值与 PLL_AUDIO 清单 | 未决 | AUCC=通道 R 0x14 及 AUCKOE/DIVE 位域确定；DIV* 精确 bit 区间与实读仍缺 |
| MED4-0002 | ADC 采样率/位深描述 | 未决 | ADC 独立可配寄存器/路径未定位 |

**合计：限定 1 / 未决 9。** 结果列只判本次 `test` 所列子命题；“限定”表示主映射已建立但边界内仍有缺口，不等于运行期验证。

## 2. 本轮新证据

### 2.1 AVIO 47 名→通道偏移：AUDMAP-0070 取得实质进展

**(a) 0x3DA030 是按寄存器号分发的调试读值函数**

- 函数首 `cmp x0,#0x90`（0x3DA034），经 `0x153740C` 的 s16 跳表跳到各 case；`0x3DA048` 为越界/无效 case 的报错路径。
- 有效 case 共 **32 个**（索引 `0x00,0x04,…,0x90` 中 32 项）；每个 case 从 GOT `0x3DABC8` 取影子对象指针 **0x115CB7AA8** 为基址，把 `base + 0x24 + case + ch*0x84`（ch=0..6，7 通道）传给该寄存器专属打印函数。
- 32 个 case 的打印函数/名称槽/指针偏移已逐项匹配（见 §2.2 表与 `复算.py` 输出）。

**(b) 0x3DBE20 给出影子字段 → 通道 MMIO 的实际对应**

- `0x3DBE20` 在 8 通道（`0x0E200000 + n*0x1000`，n=0..7，步进指令 `add x0,x0,#0x84` 与上界 `cmp w1,#8,lsl#12` 已复核）读取通道寄存器 `chbase+R`，写入与调试影子对象同布局的缓冲区：公共块 `+0x00..+0x20`，通道块从 `x0=base+0x24`、stride 0x84。
- 由此得到 `x0_off = 4*i → R` 的非线性映射：前 9 字 `0x00..0x20 ↔ R 0x00..0x20`；之后 `0x24→R 0x28`、`0x28→0x2C`、`0x2C→0x30`、`0x30→0x34`、`0x34→R 0x40`、…、`0x58→R 0x94`、`0x5C→R 0x6C`、…、`0x80→R 0x90`。
- 调试 case 的 `ptr_start` 对应 `x0_off = ptr_start - 0x24`，从而把 **32 个寄存器名** 锁到通道偏移 R（下表）。

### 2.2 AVIO 通道寄存器名→偏移（32 组；◇ 静态布局推理）

| case | 影子 ptr | 打印函数 | 通道 R | 名称（长名/短码） |
|---|---|---|---|---|
| 0x00 | 0x24 | 0x3D45D0 | **0x00** | AudioInputDataLRch（AUIDLR） |
| 0x04 | 0x28 | 0x3D4720 | **0x04** | AudioOutputDataLRch（AUODLR） |
| 0x08 | 0x2C | 0x3D4870 | **0x08** | AudioControl（AUCR）+ Out/InFormat（AUOF/AUIF）+ EnableFlag |
| 0x0C | 0x30 | 0x3D4EB0 | **0x0C** | AudioModeRegister（AUMD） |
| 0x10 | 0x34 | 0x3D5290 | **0x10** | AudioStatusRegister（AUST） |
| 0x14 | 0x38 | 0x3D56C0 | **0x14** | **AudioClockControl（AUCC）**：AUCKOE、DIVE、AULR/DIVLR、AUMCLKO/DIVMCK、DIVMCKO、DIVCK |
| 0x18 | 0x3C | 0x3D5CB0 | **0x18** | AudioDataProcess（AUDP）+ AUIDS/AUODS |
| 0x1C | 0x40 | 0x3D8800 | **0x1C** | AudioInputFifoStatus（AUIFST） |
| 0x20 | 0x44 | 0x3D8890 | **0x20** | AudioOutputFifoStatus（AUOFST） |
| 0x28 | 0x48 | 0x3D8920 | **0x28** | AudioInputDataLch（AUIDL） |
| 0x2C | 0x4C | 0x3D89B0 | **0x2C** | AudioInputDataRch（AUIDR） |
| 0x30 | 0x50 | 0x3D8A40 | **0x30** | AudioOutputDataLch（AUODL） |
| 0x34 | 0x54 | 0x3D8AD0 | **0x34** | AudioOutputDataRch（AUODR） |
| 0x40 | 0x58 | 0x3D8B60 | **0x40** | AudioDMA2chControl（AUDMA2CTL） |
| 0x44 | 0x5C | 0x3D8BF0 | **0x44** | DMATransInSampleCount（AUDMISAMPLE，47 名表外） |
| 0x48 | 0x60 | 0x3D8C80 | **0x48** | DMATransOutSampleCount（AUDMOSAMPLE，47 名表外） |
| 0x54 | 0x64 | 0x3D6080 | **0x54** | AudioInputPeakHoldControl（AUIPHC） |
| 0x58 | 0x68 | 0x3D6230 | **0x58** | AudioInputPeakHoldRegisterLch（AUIPHL） |
| 0x5C | 0x6C | 0x3D6340 | **0x5C** | AudioInputPeakHoldRegisterRch（AUIPHR） |
| 0x60 | 0x70 | 0x3D6450 | **0x60** | AudioOutputPeakHoldControl（AUOPHC） |
| 0x64 | 0x74 | 0x3D6600 | **0x64** | AudioOutputPeakHoldRegisterLch（AUOPHL） |
| 0x68 | 0x78 | 0x3D6710 | **0x68** | AudioOutputPeakHoldRegisterRch（AUOPHR） |
| 0x6C | 0x80 | 0x3D6820 | **0x6C** | AudioInputChannelSelect（AUICHSEL） |
| 0x70 | 0x84 | 0x3D6E10 | **0x70** | AudioOutputChannelSelect（AUOCHSEL） |
| 0x74 | 0x88 | 0x3D8D10 | **0x74** | AudioInputFadeTarget（AUIFDTGT） |
| 0x78 | 0x8C | 0x3D8D80 | **0x78** | AudioInputFadeStep（AUIFDSTP） |
| 0x7C | 0x90 | 0x3D8DF0 | **0x7C** | AudioOutputFadeTarget（AUOFDTGT） |
| 0x80 | 0x94 | 0x3D8E80 | **0x80** | AudioOutputFadeStep（AUOFDSTP） |
| 0x84 | 0x98 | 0x3D7520 | **0x84** | AudioInputFadeControl（AUIFDCTL） |
| 0x88 | 0x9C | 0x3D76E0 | **0x88** | AudioOutputFadeControl（AUOFDCTL） |
| 0x8C | 0xA0 | 0x3D8F10 | **0x8C** | AudioFadeControl（AUFDCTL） |
| 0x90 | 0xA4 | 0x3D8FA0 | **0x90** | AudioOutputDelayControl（AUODCTL） |

> 通道 n 的实际地址 = `0x0E200000 + n*0x1000 + R`（n=0..7）。例：AUCC ch0=0x0E200014、ch1=0x0E201014。
> 表内另有 1 个通道字段 `x0_off 0x58 ↔ R 0x94` 在 0x3DBE20 中存在，但 0x3DA030 跳表无对应 case（未暴露调试读值）。

**AUDMAP-0070 保留边界（为何只判“限定”）**：
- 47 名中，通道寄存器/字段名已按上表锁定 32 组；但 `AudioInputCommonFadeControl/Step/Target`、`AudioInputAllChannelSelect`、`AudioOutputAllChannelSelect`、`AudioVDSyncControl`、`AudioResetControl`、`AudioI/OEnable`、`AudioLoopbackEnable`、`AudioSelect` 等约 10 个全局/公共名尚未一一对应到主控窗 `0x0E200100+`（`0x3D7840`/`0x99D7A0` 只给出窗口读/写路径，未把名字绑定到偏移）。
- 本映射是影子布局+写者的静态推理（◇），未在运行期逐条回读 0x0E200000–0x0E2070A4 核对。

### 2.3 AUCC 字段（AAC-0048 / CPLL-0025/0030）

- `0x3D56C0` 读每个通道的 AUCC 32-bit 字：
  - `ldrb [x1,#3]; ubfx #7,#1` → **bit31 = AudioClockOutEnable（AUCKOE，0=Slave/1=Master）**；
  - `ldrb [x1,#3]; ubfx #6,#1` → **bit30 = ClockDividingEnable（DIVE）**；
  - 其余位域在同一 AUCC 内，打印函数引用名称槽 `AULR_OutClockDividingRatio/DIVLR`、`AUMCLKO_OutClockDividingRatio/DIVMCK`、`AUMCLK_Output_DivideBy2/DIVMCKO`、`AUCLKO_OutClockDividingRatio/DIVCK`，并用 1-div..32-div、48-div/64-div 比率串分支；**精确 bit 区间尚未逐位转录**，列入缺口。
- `page_0E200000.bin`（1024 B，仅覆盖 0x0E200000–0x0E2003FF）为未启动态：`+0x14=0`（AUCC ch0 为 0）、`+0x100=1、+0x108=1、+0x110=8、+0x114=0xFFF8、+0x128=0x7FFF`。因此既有以主控窗读数推断 DIVMCK/DIVMCKO 的做法不足，录音/放音态应补读 `0x0E200014+ch*0x1000`（及 `0x0E200100–0x250`、Codec `0x500/0x540/0x102`）。
- Codec 侧静态不变：0x500/0x540=0xD/0xF、0x102=3/4、0x507/0x508=0x1820 自洽；FLL1 N=8/THETA=0/FRAC=1 → Fout=8×MCLK1，结合 0x101=0x444 得 MCLK1=9.216 MHz（◇）。AVIO AUMCLKO 与板级 XO 二选一仍缺实读。

### 2.4 CODEC-0216（CLK_32K_SRC=2）

- `0x100=0x42`：`CLK_32K_ENA=bit6=1`、`CLK_32K_SRC[1:0]=2`。
- 本地树证据：`madera/registers.h:1339-1345` 只有 2-bit 字段、无枚举；`madera-core.c:37/545` 写 `MADERA_32KZ_MCLK2=1`（SRC=1，配 ENA）；`include/dt-bindings/mfd/arizona.h:80-82` 为 `MCLK1=1 / MCLK2=2 / NONE=3`，`arizona-core.c:1348-1365` 写寄存器时减 1 ⇒ 寄存器值 `0=MCLK1 / 1=MCLK2 / 2=NONE`。
- Madera 与 Arizona 是否同构无源码证明；且 app 写 SRC=2 同时置 ENA=1，与 Arizona 的 NONE 语义冲突，不能直接套用。**保留未决**；缺口 = CS47L90 数据手册 Clock_32k_1 字段表或运行期 `0x100/0x0` 回读。

### 2.5 AAC-0056（RTOS AUD_IN/AUD_OUT 记录）

- 在完整的 `work/upd_tools/out/v27_plain/05_program.bin`（46,923,776 B）中定位任务记录：
  - **AUD_IN @ 0xA9D40**：id=3、pri=0x1B(27)、stack=0x3000、`+0x28=0x1_1D3E58A0`、`+0x10=0x1_0F9D2F00`；下一记录 **AUD_OUT @ 0xA9DA8**：id=4、pri=0x38(56)、stack=0x8000、`+0x28=0x1_1D4F30E0`。
  - 名称串表 **0xAD0E0–0xAD4F0**（130 条，含 `INTR`、`TKerPrNum`、`AUD_IN`@0xAD0F8、`AUD_OUT`@0xAD100、`UART_RX`…）；`0xAB6E8`/`0xAB750` 有记录分别引用 AUD_IN/AUD_OUT 名称指针。
- **审计注记**：既有 `44_媒体前端未决` 目标偏移 0xA9AF0 在本 `05_program.bin` 中并非 AUD_IN 串（该处为 CIPCU20 记录），应是不同提取文件/基址的偏移；本目录统一以 `05_program.bin` 实测偏移为准。
- 仍未定位 AUD_IN 任务体→AVIO DMA 中断/邮箱/门限的静态绑定，也未把名称表条目与 INTID 对应；保留未决。

### 2.6 music（AUDMAP-0072 / MISC-0103）

- `25_music.bin`：3,538,944 B，SHA-256 前 16 位 `5dcc34ae10f9d7be`，熵 6.426；头 64 B 全 0x80，最高频值 0/0x80/0x7F，无 RIFF/WAVE/ID3/OggS/fLaC/FORM/0xFFFB 头 ⇒ 倾向原始 8-bit PCM/波表类样点数据（◇），不是标准音频容器，也不含可执行代码。
- app 串族：`audio_slideshow.c`/`aud_MusicStop()`（0x153D760/0x153D778）、`audio_soundplay.c`（0x153D960）、`audio_soundplay_data.c`（0x153DB08）、`audio_soundplay_get_data(id,freq,adr,size)`、`\sound.raw`（0x153DB68）、`mount error 1`（0x153DB78）、`open/read_finish err` 等（0x153D748–0x153DC40）。
- 指针槽：`0x3EC028 → \sound.raw`、`0x3EC030 → mount error 1`（已复核 qword）；**但未在 0x100000–0x1800000 线性扫描中找到指向该槽的直接 adrp+ldr/add 代码引用**，调用链/函数边界未定，也未证其与 25_music.bin 的对应。
- 未发现 NAND/page 句柄或 music 槽读取调用；NAND music 读取/解码者仍是缺口。保留未决。

### 2.7 MED4-0002 / CPLL-0027

- MED4-0002：仅 Codec/AIF 0x102/0x500/0x540 受采样率档位驱动；ADC 独立可配寄存器/路径未定位，缺数据手册/录音态回读。
- CPLL-0027：CCU clk 驱动（`clk-milbeaut*.c`）无 audio/AVIO 时钟项；`05_program.bin`/app 中也未定位 PLL_AUDIO 频率常量或初始化表；9.216 MHz 仍可用多组 PLL_AUDIO/DIV 组合解释。

## 3. 缺口与下一轮（只读）

1. **AUDMAP-0070**：把 CommonFade/AllChannelSelect/VDSync/Reset/IOEnable/Loopback/Select 约 10 名绑定到 `0x0E200100–0x0E200250`（可对 0x3D7840 的 85 字读序与 0x99D7A0 的写点做数据流/运行期页对照）。
2. **AAC-0048/CPLL-0025/0030**：录音/放音态只读 `0x0E200014+ch*0x1000`（AUCC）与 `0x0E200100–0x250`，回读 Codec `0x100/0x101/0x171–0x17A/0x500/0x540/0x102`；补 AUCC DIVMCK/DIVMCKO/DIVCK/DIVLR 的精确 bit 区间。
3. **CODEC-0216**：CS47L90 数据手册 Clock_32k_1 字段表或运行期 `0x100/0x0` 回读。
4. **AAC-0056**：定位 AUD_IN 任务体（由任务记录 `+0x10`/`+0x28` 指针链）与 AVIO DMA 中断/邮箱/门限；把 0xAD0E0 名称表与 INTID/中断源表关联。
5. **AUDMAP-0072/MISC-0103**：解析 `\sound.raw` 指针槽 0x3EC028 的引用（换基址/非 adrp 形态/指针表），确认 25_music.bin 的装载者与 NAND/page 读取路径。

## 4. 复现与产物

- `复算.py`：离线自检（只读）。运行：
  ```bash
  python3 analysis/443-S5M2X_V27_交付包/37_参数复核20261215/50_AVIO音频未决/复算.py
  ```
  复算 65 项断言：AVIO 跳表 32 case/打印函数/名称槽/R 映射、AUCC bit31/bit30 编码与字段名槽、page 读数、madera/arizona 定义、25_music 统计与 sound.raw 指针槽、RTOS AUD_IN/AUD_OUT 记录/名称表、交付物列与覆盖。
- `rid.csv`（五列，10 条）、`targets.csv`（52 条代码/数据/页定位）、`README.md`、`复算.py`。
- 只读声明：未修改任何原件，未联网，未接触真机/模拟器；输入均来自仓库既有 `work/compress_pr_app.bin`、`work/upd_tools/out/v27_plain/{05_program,25_music}.bin`、`work/realread/20261207/page_0E200000.bin`、`work/oss/panasonic/linux-4.19.124/` 与 `analysis/443-data/`。
