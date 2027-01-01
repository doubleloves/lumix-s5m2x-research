# 54 · AE/AF 表与菜单消费者（AE/AWB 统计配置、PD/AF 模式表、MICON ADC）

2026-12-15。范围：`AF-0013`、`AF2-0014`、`AF2-0015`、`AF2-0007`、`AF4-0334`、`AF4-0335`、`AF5-0030`、`AF4-0287` 共 8 条。**结果：未决 7、差异 1（AF4-0287）**。全部离线只读；未改原件、未联网、未接设备/模拟器。

## 一、本轮主要结论

### 1. `0xACDFB0` 的调用者、返回值消费者与语义（AF-0013 / AF2-0014 / AF2-0015）

- **调用者已闭合**：全 app 36 MB 扫描，`BL` 到 file `0xACDFB0`（VA `0x1_1D503FB0`；旧 04-af 表记 `0x1_1D703FB0` 应为笔误）仅 **2 个调用点**：file `0xcda010`、`0xcda654`，均在函数 `0xCD9BD0` 内。`0xCD9BD0` 的唯一调用点是 file `0xcdf40c`（函数 `0xCDF030`）；`0xCDF030` 另有 4 个上层调用点（`0xd93f7c`/`0xdab6fc`/`0xdcf5b4`/`0xddedac`）。
- **返回值消费者只有成功/失败判别**：`0xACDFB0` 返回 0（成功）或 2（任一参数校验/子设置器失败）；`0xcda010` 后用 `cbnz w0` 跳错误日志出口，`0xcda654` 后用 `cbz w0` 回到 `0xcda048` 继续，二者均不把返回值当数值参与 AE 计算。
- **语义（字符串表直证）**：`0xACE680` 起为函数内错误日志用指针表：`../camera_element/stat/src/ce_stat.c`、`%d:%s:CE_STAT_AEAWB_Ctrl: unit_num = %d`、`detect_mode`、`awb_taget`、`window_mode`、`IM_PRO_STAT_AE`、`pwch.burst_mode`、`pwch.write_mask`、`IM_PRO_STAT_PWCH...`、`IM_PRO_PAS_PWCH_Ctrl_Circular`、`IM_PRO_STAT_PWCH_Interrupt_Ctrl`。故 `0xACDFB0` 是 **CE_STAT_AEAWB 统计块控制配置写者**，不是 AE 曝光评估函数。
- **参数结构**：`param[0]`=unit_num（0..3）、`param[1]`=detect_mode（0..6）、`param[2]`=awb_taget（0..2）、`param[3]`=window_mode（0/1）、`+0x10..+0x3b`=22×u16 窗口/统计字段（`0xACE0C4..` 逐项拷贝）。写入 `*(0xACE690)=0x1178B01C0` 的 4×0x38 B unit 状态；随后调用 `0x11DAD2100`、`0x11DAD2460`（2 次）、`0x11DAD2700`、`0x11DAC6B30`、`0x11DAD2820`（file `0x109C100/0x109C460/0x109C700/0x1090B30/0x109C820`）。
- **参数来源（配置对象表）**：`0xCD9BD0` 用 `adrp 0x11D712000; ldr [x26,#0x20]` 取 `[0xCDC020]=0x117B52470` 的配置对象表；按 unit 循环，每项 `0xA0 B`，读取 `+0x20..+0x46` 坐标/窗口 halfword、`+0x7c/+0x7e` 使能、`+0x80` 模式、`+0x98..+0x9e` 等，组装 `sp+0x144` 结构后调用 `0xACDFB0`，继而调用 `0xACE6F0/0xACEBC0/0xACECC0/0xACEE80/0xACEFC0`（对应 `Set_Evaluate_Line_Info`/`Set_Draw_Window` 等统计设置器）。`0x117B52470` 全 app 仅 3 处 qword 引用（`0xCDC020`/`0xCDEF08`/`0xCE0048`），**未静态定位其初始化写者**。
- **iefw 侧边界**：app 内 `0xCE0228`/`0xCE0248` 有 `Isp_common_StatAeAwb` 与 `Isp_common_calcStatAeAwb` 名串，`0xCE0260` 为源码路径 `.../src/pf/iefw/...`；`0xCE0230` 为 `AEAWB setting_enable` 日志，`0xCE0268` 为 `aeawb normal start & g_setting_enable = false`。AE 统计汇总在 iefw 层，但 **多模式测光权重表本体、测光模式枚举（PTP `0x020000B1`）→权重项/曝光组合（快门/ISO/光圈）的绑定**仍未在 app/rootfs/kernel 静态定位。
- **仍未解**：AF-0013、AF2-0014、AF2-0015 维持 **未决**。`0x14F3E30`（52×8 B ISO→增益表）、`0x14F4050..0x14F40F0`（16-bit 分数步表）、`0x14F3DF0/3FE8/40F8`（`ae_main.c/ae_mon.c/ae_rec.c` 源名）均非“模式→权重/曝光组合”评估表。

### 2. AF-0287：MICON ADC[1] 三档 → **差异**（原推断被 R227 反证）

- 原 R226 §6.3 推断：MICON ADC[1] 三值 `0x2e2/0x800/0x96a` 为机身 AF-S/AF-C/MF 三档开关，`0x800` 时 OSD 显示 MF（◇）。
- **R227 §7.1/#5 直接反证**：把 ADC[1] 依次设 `0x800→0x2e2→0x96a→0x800`，四张取景页截图**逐字节相同**、AF 断点全 0 ⇒ ADC[1] 不是 AF-S/AF-C/MF 焦点开关；R226 的“MF 标识消失”更可能是时序巧合。
- 工作区模拟器模型 `work/emus5m2x/s5m2.c:597`：`s5m2_camera_dpad_adc[] = { 0, 0x610, 0x2e2, 0x96a }`；`:715`：`[1] = 0x800, /* Neutral three-position control. */`。即 0x2e2/0x96a 在模型中属方向键 ADC 序列，ADC[1] 默认 0x800 为中性三档控制。
- app 仅见 MICON 功能源名（`0x20B8108`：`sub_micon_ctrl_add.c`、`0x20B8130` `sub_micon_ctrl_main.c`、`0x20B8148` `sub_micon_ctrl_sys_v11.c`、`0x20B8168` `sub_micon_ctrl_util.c`、`0x20B8180` `sub_micon_uart_task.c`）；全 app 无 `MICON` 串、无 ADC 三值→AF 菜单表。三值真实功能仍未定，但“焦点三档开关”结论不成立，改判 **差异**。

### 3. PD 模式表 / AF 菜单字节（AF4-0334 / AF4-0335）

- **AF4-0334 补链**：`0x38A020` 内 `w1=mode-1`，`ldr x2,[0x38A0F8]` → `0x1_1DF36CE0`（file `0x1500CE0`，6×20 B 表）；`ldr w22,[x2,w1,uxtw #2]` 取 u32 流前 6 项 = **`[4,0,0,6,5,4]`**；`0x38A05C`：`str w0,[x19,#0xB8]`（status+0xB8 ← 模式号）。PD 模式 7×20 B 表在 file `0x1500DC0`，首列 0..6。`0x937050` 读 `[0x11D36D518]+0xD3C/0xD40/0xD64`（`0x9370DC/0x9370E0/0x93710C`）。**模式 1..6 与菜单单点/区域/全屏/追踪的逐项绑定仍未静态钉死** ⇒ 未决。
- **AF4-0335 负结果**：app 字符串中 `AF-S`/`AF-C` 0 命中；`AFS`/`AFC` 命中均为 `IO_PRO.STAT.AF[...]` 寄存器字段名或 `UIEventAFCustom*` 源名，**不是菜单三值标签**。119.44 的 TBL[3]/D38/D3C/D40/H1 byte 链保持，但菜单值→字节映射仍未证 ⇒ 未决。

### 4. AF2-0007 与 AF5-0030

- **AF2-0007**：315 显示槽与 779=41×19 内部格独立；`0x385CE0`/`0x38A9A0` 调用复核未新增菜单绑定。新增字段名证据：app `0x222a000` 起为 `IO_PRO.STAT.AF[0].AFMAIN/AFWIN` 窗口统计寄存器名（`AFSLWM`/`AFDATAMAX` 等），属硬件统计命名而非菜单→网格映射 ⇒ 未决。
- **AF5-0030**：119.41–44 边界保持：PD 使能=事件 `0x5E`+模式对象 `+0xBDA`；A0 使 PAS 容量门开；L3=`0x388100` `gate_ent=0`；`0x389390` 入口 `6F0==2`、`706.bit2==0`、`w24==3`；`6FB.bit1` 极性已更正；r5 读数不可用。仍缺 h=1 自开/16:9 覆盖/菜单绑定同帧证据 ⇒ 未决。

## 二、已扫范围（负结果也记录）

| 范围 | 做法 | 结果 |
|---|---|---|
| app `work/compress_pr_app.bin`（36,160,000 B） | 全量 4 B 对齐 BL 扫描；qword 字面量扫描；对 `0xACDFB0`/5 子函数/`0xCD9BD0`/`0xCDF030`/`0x38A020`/`0x937050`/PD 表/字符串表定点反汇编 | 调用者=2 点；`0xACDFB0` 子函数 5 个；`0x117B52470` 3 处引用；PD 表与函数链闭合；菜单/权重/曝光映射未现 |
| app 字符串 | 全量 `MICON`/`AF-S`/`AF-C`/`AFFrameDisplay`/`PDAFFrame`/`AFS`/`AFC`/`ADC` | `MICON`0、`AF-S`0、`AF-C`0、`AFFrameDisplay`0、`PDAFFrame`0；`AFS/AFC` 仅硬件字段/源名；`IO_PRO.STAT.AF` 字段名在 `0x222a000` 起 |
| rootfs0/1 + rtos + kernel（74 文件） | 扫 `CE_STAT_AEAWB_Ctrl`、`Isp_common_StatAeAwb`、`Isp_common_calcStatAeAwb`、`ae_main.c`、`ae_mon.c`、`ae_rec.c`、`ce_stat.c` | **0 命中**（AE/AWB 统计与 iefw 层在 app 内，源路径串 `0xCE0260`） |
| 模拟器模型 `work/emus5m2x/s5m2.c` | 查 `0x2e2/0x96a/0x800`、`Neutral three-position` | `:597` dpad ADC 表、`:715` ADC[1]=0x800 中性三档；支持 AF4-0287 差异 |
| 历史报告/专题 | 226 §6.3、227 §6.2/§7.1、379、351、119.41–44、15_对焦显示、34/42/49/52 | 用于对账与反证；AF4-0287 以 227 实测反证为准 |

未扫/不可静态判定：运行期同帧的 CE 统计输出（bm/sbm/fbc/peak）、测光模式切换、AF 菜单切换、MICON ADC 真值、h=1 与 16:9 取景态、`0x117B52470` 运行期初始化来源；均须运行期/真机只读观测，不在本轮范围。

## 三、证据与复跑

```bash
.venv-mac/bin/python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/54_AE_AF表/scan_54.py
.venv-mac/bin/python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/54_AE_AF表/selfcheck.py
```

`selfcheck.py`：41 项断言 0 FAIL（RID/五列/结果分布、targets 覆盖、`0xACDFB0` 仅 2 调用点与返回消费、字符串表/单元指针/配置对象表、PD 表与 `0x38A020`/`0x937050`、MICON 字符串与模型/报告反证）。

| 文件 | 内容 |
|---|---|
| [rid.csv](rid.csv) | 8 条五列判定（rid/test/result/detail/source），每条含已扫范围 |
| [targets.csv](targets.csv) | 57 个代码/数据/模型/报告定位点（rid/module/offset/topic） |
| [scan_54.py](scan_54.py) | 只读扫描：BL 调用者、字符串表、配置表指针、PD 表编码、MICON/菜单串 |
| [selfcheck.py](selfcheck.py) | 只读自检脚本（41 项断言） |
| README.md | 本文件 |

**边界**：本目录仅新增 `54_AE_AF表/`，原始镜像、443 交付包、既有专题与主表均未改动。静态/历史证据不替代同帧运行行为；真机、模拟器、I2C/镜头 MCU 本轮均未新采。AF4-0287 的“差异”只否定“ADC[1]=AF 焦点三档开关”，三值真实功能仍未定。
