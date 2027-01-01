# 35 · 未决媒体固件深挖（WF09/WF11/WF02/WF12）

> 对象：LUMIX DC-S5M2X（MC8223X）V2.7 离线包与既有复核产物；日期 2026-12-15。
> 范围：`全量逐项复核.csv` 中 `总体结论=='未决'` 且工作流为 WF09 11、WF11 13、WF02 3、WF12 1，共 **28 条**。
> 性质：**离线静态只读**。未联网、未接触真机/模拟器、未改动任何原件；未展开安全/调试或验签绕过操作。新增物仅本目录四件。

## 1. 结果总览

| 工作流 | 未决条数 | 吻合 | 差异 | 限定 | 保留未决 |
|---|---:|---:|---:|---:|---:|
| WF09 | 11 | 0 | 0 | 1 | 10 |
| WF11 | 13 | 0 | 0 | 4 | 9 |
| WF02 | 3 | 0 | 1 | 1 | 1 |
| WF12 | 1 | 0 | 0 | 0 | 1 |
| **合计** | **28** | **0** | **1** | **6** | **21** |

- **差异（1）**：`AWB2-0054`——pb1 跳板应按运行映射基址 p4 解码，原行按 p2 得出的 0x1_111B… 窗口不成立。
- **限定（6）**：`MCEISR-0040`、`MCEISR-0041`、`MF4-0043`、`AAC-0033`、`MED4-0009`、`MED-0117`——补到了机制/函数链/边界，但核心动态值或全量映射仍缺证据。
- **保留未决（21）**：`BOOT-0009/0010`、`VCL2-0066`、`VCLVT-0037/0067–0072`（7 条）、`AAC-0048/0056`、`AUDMAP-0070/0072`、`CODEC-0216`、`CPLL-0025/0027/0030`、`MED4-0002`、`MISC-0103`、`MISC-0119`。每条在 `rid.csv` 写明验证条件。

五列 `rid.csv` 为最终判定（`rid,test,result,detail,source`）；`targets.csv` 为代码/数据/字符串定位（66 行，`-` 表示目标不在离线包内）；复算与自检脚本为 `recalc.py`。

## 2. 主要补证与更正

### 2.1 AWB2-0054：导入跳板基址纠正（差异）

`07_postboot1_r.bin` LOAD 头：p2=`0x120F96000`，p4=`0x11EDB6000`。运行映射基址是 **p4**（与 pb3 的 p4=`0x11F416000` 即 VA 基址、`12_字形` FDLG-0001 的 pb1 基址 `0x11EDB6000` 一致），不是行内假设的 p2。以 p4 解码 0x3C 起 **43×16 B** 跳板（`adrp x16; add x16; br x16; udf`），目标为 **`0x10F943C10–0x10F993A68`**，与 R178 `work/staticfinish/postboot_stubs.csv` 07 的 43 个值 **43/43 全同**；原行以 p2 解码出的 `0x1_111B39xxx–0x1_111B7xxxx` 恰好多减 `p2-p4=0x21E0000`。

### 2.2 MCEISR-0040/0041：双层 IRQ 表与静态描述符表（限定）

- 更正“rtos.bin 无写表/无初始化引用”：`0x117D2CA98` 是一级分发器表；rtos `0x10F97FFD0`（file `0x59FD0`）安装 `0x117D2CA98[INTID]=0x10F95A190` 与 `0x117D2A850[INTID]=desc->handler`；`0x10F9859B0` 清零 `0x2000 B=1024×8`；`0x10F985870` 单槽安装 `0x10F95ADF0`。真实设备 ISR 存于 BSS 二级表 `0x117D2A850`。
- 静态有 **448 项×0x38B** INTID 描述符表（rtos file `0x1866F0`，VA `0x10FAAC6F0`）：330 项 `+0x04=0` 为安装候选、118 项跳过；INTID 32–37、42–50 为有效项（handler 落 app `0xBB7DB0..0xBB8E90` 通用 wrapper，回调落 app `0x10CC830..0x10CC930`），INTID 30–31、38–41、51–53 被跳过（`+0x04=1`）。这些项未命名，无法绑定 MCE/RCM；且 MCEIS0..22 的 `+0x18=30..52` 与 53 条对象表同步，是 1 基 IM 对象号，不是 GIC INTID。
- 结论：MCE/RCM 真实 handler 仍不可静态坐实；验证条件为运行期只读 `0x117D2A850[30..53]` 与 `0x117D2CA98[30..53]`，或断 `0x10F95A1D4`。

### 2.3 MF4-0043：f4=14=MP4 主判成立、备择被反证（限定）

重解 18 容器共 **516 行**（f4 分布 13/14/15/12 为 190/134/68/30，其余直播域 80 行）：row109/row110 共用参数块 `0x209D8F8`，fps 分别为 60/30；row109（f4=14）有运行时 `P1074915.MP4` 与 RCP `0x44` 绑定，支持主判 **f4=14=MP4**，反驳“f4=14=ProRes”备择。`f4=15=ProRes` 仅静态产品边界（◇），`f4=12` 仅 FHD-only（○），3.3K/SDM12 的 f4=14 行为平台共享扩展。故主判/备择可定，但 row110、f4=15、3.3K 行的文件绑定仍缺运行时采样，全 18 容器唯一映射未完全闭合。

### 2.4 AAC-0033 / MED4-0009：PTS 链补到 calcEndPts（限定）

- `SetEndPts` 入口 file `0x147A20`（VA `0x11F55DA20`，trace 串 file `0x5246C8`）：取 `uint64_t&` 8 B，经虚槽 `+0x70` 转发，无本地 PTS 生成算术。
- 直接 BL 调用点：`0x166190`、`0x16BEB8`（后者在 `VclDirectorEncMov::doStop` file `0x16BD90` 内）。`doStop` 以 x20 调 `0x16BCD0`（`VclDirectorEncMov::calcEndPts`）得 endPts，再以 `&endPts` 调 `SetEndPts`；`calcEndPts` 依赖 `[this+0x190]`、字段 `+0x1f0/+0x1f4`，经 helper `0x159920/0x159CB0` 以 **90 kHz** 常数 `0x5A` 做时间换算。`onStop(uint64_t)` 为 `VclDirectorEncMov` vtable slot64（file `0x5A6408`=`0x11F582010`）；`onChangeStop` 传 `[this+0x2a8]`。
- 因而“VCL 只接收/下发 PTS，endPts 由 calcEndPts 从输入 uint64 按 90 kHz 计算”有静态依据；但输入 uint64 最终来自 AVIO/AVD DMA 还是上层帧计时仍未闭合。MED4-0009 的 `AudioVDSyncControl` 仍仅名称串（app `0x1538BB0`），同步时钟源与寄存器偏移未证。

### 2.5 MED-0117：PCM 环声明链闭合、消费者仍动态（限定）

- `0x4_ACF08000`/`0x180000` 由 loader1 在 VA `0x08200494–0x082004F4` 以 `mov/movk` 立即数构造并写入 IPC 描述块 `0x4_AC000038/+0x40`（file `0xC94` 起；loader1 VA=file+`0x081FF800`）；DTB `shared_commem` 的 `audio-addr/audio-size` 指向该 `+0x38/+0x40`。Linux `shared_mem.c` 仅支持 BUFFER/SYNC，不消费 AUDIO。
- 对 v27_plain 全部组件 + app + program 子镜像做 8 B 字面量 `0x4ACF08000` 扫描为 **0 命中**；仅 `26_osdover.bin` 有 1 处未对齐 u32 `0xACF08000` 孤立数据（非代码/非媒体消费者）。app/rtos/pb3 亦无对齐字面量。故“经运行期描述符/指针传递”成立；读写者仍需运行期读 IPC 描述块或 AUD_IN/AUD_OUT 消费追踪。

## 3. 保留未决项的缺口与验证条件

| 组 | RID | 现有边界 | 验证条件 |
|---|---|---|---|
| BootROM/PMIC | BOOT-0009/0010 | 离线包无 BootROM/板级实体；“无外置 PMIC I2C”仅静态负结果 | BootROM/信任链只读资料或板级上电观测；不展开安全/绕过操作 |
| VCL AudioEncodeManager | VCL2-0066、VCLVT-0037 | 5 条签名均非 virtual，109 扫描无虚析构/vptr 写点，倾向非多态；但方法体多未定位，NO_VTABLE 仍为负结论 | 找对象构造/工厂/虚调用现场或带符号 map/他机型交叉 |
| VCL AVInputManager 六法 | VCLVT-0067–0072 | 签名串与 27 槽 vtable 已定位（slot16–19=*Internal，其余 hook），六法均不在表内且无代码 xref；可能为非虚/静态回调 | 找 ADRP+ADD/函数指针表/数据回调注入；GetManageInfo 可追 +0x5e8/+0x6e8/+0x704 访问者 |
| BCLK/AVIO | AAC-0048、AAC-0056、AUDMAP-0070 | Codec 0x500/0x540=0xD/0xF、0x102=3/4、64fs 自洽；AUCKOE/DIVMCK/AVIO 名→偏移/中断握手未读 | 录音态只读 AVIO 0x0E200100–0x1FF + Codec 0x500/540/102；反汇编 AUD_IN 任务体 |
| music | AUDMAP-0072、MISC-0103 | app 仅 audio_slideshow/soundplay 串族与 `\\sound.raw`；music 3.4 MB 无静态 NAND 读取者 | 定位候选子系统或 RTOS 资源加载任务并追踪 music 槽读 |
| Codec/PLL | CODEC-0216、CPLL-0025/0027/0030 | FLL1 N=8/THETA=0/REFCLK=MCLK1 与 0x101=0x444 复算；本地 madera 驱动写 MCLK2=1、arizona 枚举寄存器值 0=MCLK1/1=MCLK2/2=NONE，但 Madera SRC=2 完整语义未定；PLL_AUDIO 频率/AVIO 分频实值未读 | CS47L90 手册 CLOCK_32K_1 字段表；录音态读 0x0E200100–0x1D0 + Codec 0x101/0x171–0x17A/0x0；BOM/MCLK1 测量 |
| ADC/同步 | MED4-0002 | 采样率/位深由设置决定；ADC 独立寄存器未定位 | Codec ADC 通路手册或录音态回读 |
| grid_data | MISC-0119 | V24–27 与 S5M2 V34–37 均 2,359,296 B 全零（SHA 96a12dee…）；仅 app 更新器名表 `0x1E2D080`；无消费者 | 非零实机 dump 或 NAND 槽消费者/生成步骤 |

## 4. 复跑与自检

```sh
python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/35_未决媒体固件/recalc.py
```

脚本先按主表复算 28 条清单（WF09 11/WF11 13/WF02 3/WF12 1）与五列结构，再对 pb1 跳板、rtos IRQ/MCEIS 表、app 516 行模式表、VCL 签名/vtable、SetEndPts/calcEndPts 链、loader1 PCM 环描述符、Codec/PLL 原始写序、grid_data 全零与组件扫描逐项复算，最后校验 targets/README。任何断言失败即非零退出，并把结果写入 `自检.txt`。

边界：所有“运行期/真机”判据均来自既有记录或本轮静态推导，未新做设备/模拟器实验；负结论按“扫描范围”限定，不宣称绝对不存在。仅新增本目录；其余原件与既有专题保持只读。
