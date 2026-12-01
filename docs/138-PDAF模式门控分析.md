# 138 · S5M2X「1080p60 为什么没有 PDAF」模式门控分析

> 目标：回答用户的尖锐质疑——**"1080p 分辨率比 6K 低得多，读出应该更轻松，凭什么说有传感器读出限制？"**
> 方法：① 相机在线实测（USB PTP，2026-12-01 18:35）；② 对 `compress_pr_app.bin`（36,160,000 B，VA 基址 `0x1_1CA36000`）做针对性反汇编；③ 与 R14/R131/R133 的历史结论交叉核对。
> 证据等级：**★实测**（本次 PTP 实测）／**◆静态确证**（反汇编直接读出，带地址）／**◇推断**（由代码结构/常量推断）／**○未验证**。
> 本次只做**只读**操作：读 AF Info、触发 AF、读设置组；**没有改任何相机设置，没有写 RAM**。

---

## ① 一句话结论

**PDAF 在 1080p50/60 全画幅下"没有"，不是因为 1080p 数据量大，而是因为这一档用到的传感器读出模式（sensor drive mode）本身不输出可用于测距的相位像素。**

- 传感器不是"按输出分辨率"读出的：它只有固定的若干种**读出模式**（本机查到映射表 96 项、有效读出模式编号 1–23 共 **约 23 种**，见 ③A），录制模式（RecMode）只是去**选**其中一种（`eSensorDriveMode`，◆）。
- 全画幅 50/60p 这一档的读出采用**行分割 + 水平像素混合（ldiv / hmix）**，PDAF 的左右半像素要么被跳过、要么在片内被相加，**相位信号在出传感器之前就已经不存在**（◇，机制由 ③A 的代码结构支撑）。
- 因此 ISP 侧的两个软件开关——`macro_config.sro.sdc_pdaf_enable`（begin_in+0xB64）和 `output_data.pas[i].output_enable`（输出描述符 +0xE64）——在这一档被置 0（◆ 字段与代码位置，◇ 取值来源）。AF 收不到 PD 统计，超时枚举 `TOUT_E_NOPASCB` 生效，回退 DFD/反差（◆）。
- **能不能打开：不能。** 软件位可以改（0x9C RAM 写），但上游没有 PD 数据，打开了也只是把"没有数据"变成"有错误数据"。真正的"解锁"需要传感器存在一档"60fps 且 1:1 读 PD 对"的读出模式——这不在应用软件层。

**一句话给用户**：决定 PDAF 的不是"输出 1080p 还是 6K"，而是"这一档传感器是 1:1 读像素，还是把相邻像素加在一起读"。1080p60 用的是后者，所以相位差在传感器里就被"加没了"。

---

## ② 事实：各模式下的 PDAF 状态

### 2.1 结论表

> **方法局限（必读）**：S5M2X 的录制质量只能在机身模式盘/菜单里改，USB PTP 没有可用的写入口（`0x9408 [0x06000010]` 只返回能力表，`0x9415` 写录制质量未验证）。因此下表**不是本机逐模式实测**，而是"说明书/社区实测 + ③ 的代码结构"交叉得出的。

| 录制模式 | PDAF | 依据 | 等级 |
|---|---|---|---|
| 6K / 5.9K / C4K / 4K / 3.3K，≤30p | **有** | 说明书 + 社区实测（4K/6K 全都有） | ★外部 |
| 4K 50/60p（APS-C 裁切） | **有** | 社区实测 + 官方规格 | ★外部 |
| FHD（1080p）≤30p 全画幅 | **有** | 社区实测 | ★外部 |
| **FHD 50/60p 全画幅** | **无（只有 DFD/反差）** | 说明书 + 多国用户实测 | ★外部 |
| FHD 50/60p APS-C 裁切 | **有** | 社区实测（"切 APS-C 就恢复"） | ★外部 |
| FHD 100/120p（全画幅/APS-C） | **无** | 社区实测 | ★外部 |
| FHD 150/180p | 无 AF（固定焦点） | 社区 | ○ |
| 照片（静止） | 推定**有** | 本次实测（但 PD 帧号是锁存值，不能作证）；PDAF 由照片模式设计保证 | ○ |

> 外部依据：DPReview 论坛两帖、B 站 V3.2 固件 1080P/4K 对焦对比、小红书/什么值得买转载的说明书截图。
> 关键旁证：**APS-C 1080p60 仍然有 PDAF**。如果是"1080p 数据量太大/带宽不够"，APS-C 1080p60 与全画幅 1080p60 的**输出数据量完全一样**，无法解释差异；只有"读出模式（是否像素相加/跳行）"能解释。

### 2.2 本机实测（★）

环境：DC-S5M2X，USB PTP（VID 04DA / PID 2382），liveview 已启动；工具 `analysis/camera_af_probe.py` + `work/af_re\af_measure.py`。

```
idle    AFStatus=0xFFFF  AFType=0  PDAF=0  ContrastAFFrameNum=5391  PDAFFrameNum=10515
oneshot AFStatus=0xFFFE → 0x0000（约 0.4 s 合焦）→ 0xFFFF
        整个过程中 AFType / PDAF / ContrastAFFrameNum / PDAFFrameNum 全部不变
```

**这推翻了旧报告的一条关键推理**：
> R133 §3.5 / R14 曾用"PDAFFrame(3120 B) 空闲态全 0"推断"该模式没有 PDAF"。

本次实测表明：`PDAF` / `PDAFFrameNum` / `ContrastAFFrameNum` 这几个 tag **在 AF 实际运行（AFStatus 0xFFFE→0x0000）时也不更新**——它们是**锁存的帧号/状态快照**，不是实时计数器。
所以"读到 0"**不能**证明"没有 PDAF"；同理"读到非 0"也**不能**证明"有 PDAF"。
**结论：PTP 的 AF Info 不能用来判定"某模式是否有 PDAF"，必须换判据**（见 ⑥ 的验证方案）。

### 2.3 可用/不可用的判据

| 判据 | 可用性 | 说明 |
|---|---|---|
| `PDAFFrame`(3120 B) 是否全 0 | ❌ 不可用 | 空闲/锁存态本来就可能全 0 |
| `PDAF`(2 B) 标志 | ❌ 不可用 | 本次 AF 成功合焦全程为 0 |
| `AFType`(2 B) | ❌ 未解 | 本次全程为 0，语义未确认 |
| UI 上"对焦方式"提示 / 说明书 | ✅ 可用 | 官方口径 |
| 行为差异（拉风箱/对焦速度/低光） | ✅ 可用 | 主观但稳定 |
| 服务模式读 `eSensorDriveMode` / `sdc_pdaf_enable` | ✅ 最硬 | 需服务模式，本次未做 |

---

## ③ 门控发生在哪一层：A / B / C / D 逐个验证

### A. 传感器读出层 —— **根因所在**（◆ 结构 / ◇ 机制）

**A1. 传感器只有固定若干种"读出模式"，录制模式是去选它**（◆）

| 项 | 地址 / 证据 |
|---|---|
| 读出模式表（**96 项** u32）| 文件偏移 `0x209E810`，取值 `5,23,5,1,65535,65535,4,5,6,65535,1,1,1,1,23,...`（96 项，有效值 1–23，`65535`=无效） |
| 取"传感器读出模式"的函数 | `0x83CCF0`：`w1 = [rec_data+0x1C]` → `return table[w1]` |
| RecMode→驱动信息 的包装 | `0x83EC90` / `0x83ECB0`（`GetSensorDriveMode` + `GetExactSensorFps` + 时钟设置 `0x978200/0x978210/...`） |
| 调试串（证明符号语义） | `0x1D2CBB0` `"eRECMODEDATA_DRVINFO_GetSensorDriveMode(&sDriveInfo) = %d"`、`0x1D2CBF0` `"sDriveInfo.eSensorMode = %d"`、`0x1D2CB18` `"...GetSensorFps(&sDriveInfo) = %d"` |
| 每个 RecMode 的布尔特性表 | `0x83C090/0x83C0D0/0x83C0F0/0x83C110/0x83C130/0x83C160/0x83C180/0x83C1A0/0x83C1F0`：读 `[rec+0x28]` 指向的 0x20 B 结构里的 `+0x15/+0x16/+0x17/+0x18/+0x19/+0x1B/+0x1C/+0x1D/+0x1E/+0x1F` 字节 —— **每个录制模式带一组能力标志**（◇ 其中某一位就是"相位是否可用"，未逐位确认） |

**A2. 读出是"分条 + 行分割 + 水平混合"结构**（◆ 字段存在 / ◇ 语义）

`begin_in->macro_config.sen` 的字段（偏移由 `0xD1DD00–0xD20Dxx` 的 diff-dump 逐字段确认）：

| 字段 | 偏移 | 含义 |
|---|---|---|
| `sen.ldiv_input_point` | 0xB38 | 行分割（line division）输入点 |
| `sen.ldiv_hmix_mode` | 0xB39 | **行分割 + 水平混合模式** |
| `sen.strip_num` | 0xB3A | 读出分条数 |
| `sen.vkiz_enable` / `hkiz_enable` | 0xB3C / 0xB3D | 垂直/水平 KIZ（缺陷/削边）使能 |
| `sen.sdc_enable[3]` | 0xB3E..0xB40 | SDC 通道使能 |
| `sen.fshd_enable[3]` | 0xB41..0xB43 | |
| `sen.sen_clock_frequency` | 0xB48 | 传感器时钟 |

> 这组字段说明：该 ISP 的传感器输入端明确支持**"行分割读出 + 水平像素混合"**这一档读出方式——这正是高帧率下"少读行、混像素"的实现位置。

**A3. PD 像素的间隔参数与 `ldiv/hmix` 强耦合**（◆）

`ce_imgpipe_sro_sdc_pdaf_iq_set_area`（源码 `../camera_element/imgpipe/custom/src/ce_imgpipe_custom.c`，代码 `0xA138xx–0xA140xx`）里，PD 像素的 `IntervalH / IntervalV` 在下列条件下被判定为参数错误：

| 条件 | 报错串 |
|---|---|
| `lrsb` 或 **`ldivhmix`** 开启，且 `IntervalH` 不合法 | `0x20E8760` `"parameter error(lrsb/ldivhmix on). (tPdafPixel.IntervalH = %d)"`，代码 `0xA13E68` |
| `lrsb` 开启，且 `IntervalV[0]` 不合法 | `0x20E87B0` `"parameter error(lrsb on). (tPdafPixel.IntervalV[0/%d] = %d)"`，代码 `0xA13C6C/0xA13CD8/0xA13E30` |
| `lrsb on / not even intervalv` | `0x20E8850` |

> 含义：**PD 像素阵列的取样间隔直接由"这一档有没有 ldiv/hmix、ldiv_input_point 在哪"决定**。这不是"输出分辨率"的函数，而是"读出模式"的函数。

**A4. PD 区域还被"ldiv 输出区"硬性裁剪**（◆）

```
0xCEFAF4 / 0xCEFC28:  "pdaf_area.y(%d) < ldiv_out_area.y(%d)"   （串 0x2193E98）
```
`isp_common_CalcPasInOverlapAndOutArea` 要求 PD 区域必须落在 `ldiv_out_area` 内。**行分割模式下，只有部分输出区能承载 PD**——再次说明 PD 与读出模式绑定。

**A5. 为什么"1080p 更轻松"的直觉在这里不成立**（◇ 物理）

- 全画幅全像素读出 6016×4016 ≈ 24.2 Mpix；30 fps 时像素率 ≈ **725 Mpix/s**，这已经接近该类 BSI 全画幅传感器的读出上限（◇）。
- 要 50/60 fps，**不是"把输出降到 1080p"就行**——传感器仍要扫过同样的感光面。可行做法只有两种：
  1. **行数减半 + 水平相加**（2×2 混合）→ 3008×2008 @60 ≈ **362 Mpix/s**（比 6K30 还低一半）；
  2. 纯跳行（行数减半、列不变）→ 6016×2008 @60 ≈ **725 Mpix/s**，与 6K30 同量级。
- 厂商选择的是 (1)（混合读出）：成本更低、噪声更好、卷帘更小。**代价就是 PDAF 的 L/R 半像素被加成一个普通像素 → 相位差恒为 0。**
- APS-C 1080p60 不必做水平混合：APS-C 裁切宽度约 4000 px，直接 1:1 读出 4000×2250 @60 ≈ **540 Mpix/s**（≤ 上限），ISP 再缩到 1920×1080 → **PDAF 保留**。这正好解释"切 APS-C 就恢复 PDAF"。

> 这一节是**唯一没有拿到"传感器寄存器级直接证据"的一环**（◇）。理由：IMX410 的寄存器序列不在 Linux 内核（`kallsyms`/`kernel.strings` 无 `imx410`），也不在 RTOS（`rtos.strings` 无 `pdaf`），由 `compress_pr` 通过自带的 `DD_I2C`（`0x2169A50` 起）直接下发；本次没有定位到该寄存器表。**验证方案见 ⑥。**

### B. ISP / 图像管线配置层 —— **软件门控，但由 A 决定**（◆）

**B1. `sdc_pdaf_enable`（PDAF 读出使能）**

| 项 | 值 |
|---|---|
| 结构位置 | `begin_in->macro_config.sro.sdc_pdaf_enable`，**begin_in + 0xB64** |
| 相邻字段 | `sro.sdc_addr_enable`=0xB63、`sro.pzsft_b1`=0xB65、`sro.pzsft_b2`=0xB66、`sro.csg0`=0xB6D、`sro.csg1`=0xB6E |
| 证据 | diff-dump 代码 `0xD1DEA8..0xD1DED8`（`ldrb w1,[x0,#0xb63]` / `[#0xb64]` 与上一帧比较并打印变更）；串 `0x1D246B0`、`0x2199AD0` |
| 语义 | SRO（传感器读出）模块的 **SDC-PDAF 通路使能位**；关掉后 ISP 不配置 PD 像素取样，也不产出 PD 统计 |
| 相关错误 | `0x20F7BC8/0x20F7C48` `"SDC PDAF error ( strip:%d/%d cor_s:%d offset:%d target:%d )"`、`0x20F7DA0` `"SDC PDAF pattern length error!! (pat_w=%d)"` |

**B2. `output_data.pas[i].output_enable`（相位统计输出使能）**（下列偏移以 dump 中的结构基址为准：`pas[]` 基址 = `[sp+0x60]+0xE64`，其余 `output_enable` = `[x27+…]`；两者指向同一"输出数据描述符"，具体成员基址未进一步归一）

calc_in 的 dump 函数（`0x4D7580–0x4D76F0`）逐字段打印输出使能，偏移如下：

| 输出 | calc_in 偏移 | 证据 |
|---|---|---|
| `peak.output_enable` | +0xC2 | `0x4D7584 ldrb w1,[x27,#0xc2]` |
| `cdaf.output_enable` | +0xC3 | `0x4D75AC` |
| **`pas[i].output_enable`** | **+0xE64，stride 0xC，共 4 路**（0xE64/0xE70/0xE7C/0xE88） | `0x4D75D4 add x26,x1,#0xe64`；`0x4D7628 add x19,x19,#0xc`；`cmp w25,#4` |
| `dfd_zm.output_enable` | +0xF4 | `0x4D7660` |
| `dfd_me_zm.output_enable` | +0xFC | `0x4D7684` |
| `trk_me_zm` / `trk_color_zm` | +0x104 / +0x10C | `0x4D76AC` / `0x4D76D4` |

> **PAS = Phase AF Statistics**，就是 PDAF 统计块；4 路对应最多 4 个 PDAF 区域。它的 `output_enable` 决定 ISP 是否为该区域产出 PD 数据。字符串 `write_pas_in->pas_info[pas_idx].format/address_lsi/lineoffset_byte/size_pix`（`0x1D20058`…）是它的 DMA 描述符。

**B3. PAS 块本身的使能与"传感器分条数"绑定**（◆）

- `Isp_common_StatPas` / `isp_common_SetPasSpt` / `isp_common_CalcPasInOverlapAndOutArea`，源码 `.../iefw/isp/src/iefw_isp_common_stat_pas.c`（串 `0x21947F8`）。
- 调试串 `0xCF20C0` `"enable_pas_2nd_out: true, senStripNum: %d"`、`0xCF20F0` `"PAS setting_enable %d"`。
- 状态枚举里有 **`TOUT_E_NOPASCB`（`0xCF1FD0`）= "等不到 PAS 回调"** —— 这正是"该模式不产 PD 数据"在 ISP 侧的显式表示。

**B4. 传感器侧的 PD 像素配置**（◆）

- `CE_STAT_PAS_TOP_Ctrl`（`0xAD0D90–0xAD0FBC`），字段 `pastop_ctrl->pd_pixel`（串 `0x21713E0`）、`mode`、`pgain_mode`；同模块还有 `"Invalid pd_type"`（`0x217A490`，注意：`dd_pmu.c` 里也有同名 `pd_type`，指电源域，**不要混淆**）。
- `pd_pixel` 是"本模式 PD 像素个数/格式"，由上游读出模式给出；为 0 时 PAS 无输入。

### C. AF 算法层（compress_pr 的 AF 模块）—— **不是门控**（◆）

- AF 不"挑"用哪种方法：它**订阅** ISP 的统计结果。
  - PD：`isp_common_StatPasCb`（串 `0x21A2C88`，代码 `0xD548xx–0xD54Bxx`）用位图 `[+0x89C..+0x8B8]` vs `[+0x8BC..+0x8D8]` 判断"本帧 PD 数据是否收齐"，收齐后信号量 `0x20000` 唤醒 AF。
  - 反差/DFD：`mon_cdaf_info->is_data_enabled`、`dfd_zm`、`dfd_me_zm`。
- AF 里确实读帧率，但只在 >30/>120 fps 时走特殊分支（◇ 具体语义未完全确认，倾向时序/预测，不是"用不用 PD"的开关）：
  - `0x376B6C bl GetSensorFps; cmp w0,#0x1E`（>30）
  - `0x376BBC bl GetSensorFps; cmp w0,#0x78`（>120）
- 未找到"分辨率/录制模式 → 用 PDAF 还是 CDAF"的查表。AF 的降级是**被动**的：没有 PD 数据 → `TOUT_E_NOPASCB` → 走 DFD/CDAF。

> 这很重要：**想在 AF 层"打开 PDAF"是找不到开关的**，因为开关根本不在这里。

### D. 带宽预算层 —— **未发现"运行时带宽计算决定 PDAF"**（◆/◇）

- 全字节符串里没有"bandwidth / 带宽预算 → 关 PDAF"的逻辑；`system_bps`（`0x1E889A8`）是**录制码流**参数，与传感器读出无关。
- 时钟表（`0x4FD4F0` 起）逐项打印 `IMGP00CLK / IMGSRCCLK / SENCLK / SROCLK0/1 / B2BCLK0/1 / **PASCLK** / PBLMCLK / …`，取值为**运行时寄存器读回**（`bl 0x18E4` 等小函数 → `ldr w0,[reg]`），说明**时钟门控是按模式配置的**（◇ 某些模式下 PASCLK 可能被关）。
- 但从数量级看：1080p60 的**输出**数据量远小于 6K30，若约束是"数据量"，1080p60 应当最轻松。**事实相反 → 约束不是"输出数据量"，而是"能跑 60fps 的读出模式只有混合模式"**。所以 D 不是原因，A 才是。

---

## ④ 代码证据汇总（地址 + 反汇编 + 字符串）

### 4.1 关键地址表

| # | 对象 | 地址 | 说明 |
|---|---|---|---|
| 1 | `sdc_pdaf_enable` 偏移确认 | 代码 `0xD1DEA8–0xD1DED8` | `ldrb w1,[x0,#0xb63]` / `ldrb w0,[x19,#0xb64]` + `cmp` + 打印 |
| 2 | 同结构其它字段 | `0xD1DD34`(sen.sdc_enable)、`0xD1DD8C`(sen.fshd_enable)、`0xD1DF38`(sro.fshd_enable)、`0xD20994`(sro.csg0)、`0xD22CAC`(sro.sdc_addr_enable) | 用于定位 `sdc_pdaf_enable=0xB64` |
| 3 | 管线输出使能 dump | `0x4D7580–0x4D76F0` | peak/cdaf/**pas[4]**/dfd_zm/dfd_me_zm/trk_* |
| 4 | PAS 区域合法性 | `0xCEFAF4`、`0xCEFC28` | `pdaf_area.y < ldiv_out_area.y` |
| 5 | PD 像素间隔 × ldiv/hmix | `0xA13C1C`、`0xA13C60`、`0xA13CC0`、`0xA13E1C–0xA13E78` | `"parameter error(lrsb/ldivhmix on)..."` |
| 6 | PD 统计回调 | `0xD54800–0xD54B00`（`isp_common_StatPasCb`） | 位图比对 + 信号量唤醒 |
| 7 | PAS 设置/状态机 | `0xCF04xx–0xCF16xx`（`Isp_common_StatPas`/`isp_common_SetPasSpt`） | `"PAS setting_enable %d"`、`TOUT_E_NOPASCB` |
| 8 | 传感器读出模式表 | `0x209E810`（96×u32） | 取值 1..23，外加 65535=无效 |
| 9 | 取读出模式 | `0x83CCF0` | `return tbl[[rec+0x1C]]` |
| 10 | RecMode 布尔特性 | `0x83C090`…`0x83C1F0` | 读 `[[rec+0x28]+0x15..0x1F]` 的每模式标志 |
| 11 | 像素混合信息 | `0xD0B62C`（`Isp_common_getPixelMixInfo`，串 `0x21987A0`） | 读每路 mix 模式 `[+0xB14..+0xB28]`、`[+0xB34]/[+0xB38]`，输出 `{enable,a,b}` |
| 12 | PD 像素配置 | `0xAD0D90–0xAD0FBC`（`CE_STAT_PAS_TOP_Ctrl`） | `pastop_ctrl->pd_pixel` |
| 13 | AF 里的帧率读取 | `0x376B6C`、`0x376BBC`、`0x376EE0` | 仅 30/120 阈值分支 |

### 4.2 代表性反汇编

**（a）`sdc_pdaf_enable` 在 begin_in+0xB64（`0xD1DED0` 附近）**
```
00d1decc: ldrb    w1, [x0, #0xb64]      ; prev->...sdc_pdaf_enable
00d1ded0: ldrb    w0, [x19, #0xb64]     ; new ->...sdc_pdaf_enable
00d1ded4: cmp     w1, w0
00d1ded8: b.eq    #0xd20a4c
...
00d20a24: ldrb    w5, [x19, #0xb64]
00d20a2c: ldr     x4, [x0, #0x8e0]      ; "macro_config.sro.sdc_pdaf_enable"
00d20a48: blr     x6                    ; printf("iefw:%*s%-*s :%d", ...)
```
→ 证明：**这是一个每帧可变的配置字节，由上层按模式填写**（不是传感器返回的只读状态）。

**（b）PAS 输出使能（`0x4D75D4`）**
```
004d75ac: ldrb    w1, [x27, #0xc3]      ; cdaf.output_enable
004d75d4: add     x26, x1, #0xe64       ; &pas[0]
004d75d8: mov     x19, x26
004d7628: add     x19, x19, #0xc        ; stride = 12
004d7638: cmp     w25, #4               ; 4 路 PAS
```
→ `output_data.pas[i].output_enable` 是**软件按模式置位**的。

**（c）PD 区域必须在 ldiv_out_area 内（`0xCEFAF4`）**
```
00cefaec: ... ldr w3, [x0, #0x108]      ; "pdaf_area.y(%d) < ldiv_out_area.y(%d)"
00cefb0c: bl  #0x1134                   ; 错误上报
```
→ 行分割读出模式下 PD 可用区域被"行分割输出区"裁剪。

**（d）读出模式到驱动信息的映射（`0x83CCF0`）**
```
0083ccf0: mov  w1, #0
0083ccf4: cbz  x0, #0x83ccfc
0083ccf8: ldr  w1, [x0, #0x1c]          ; rec_mode_data->drive_index
0083ccfc: adrp x0, #0x83c000
0083cd00: ldr  x0, [x0, #0xd10]         ; -> 0x209E810 (96-entry table)
0083cd04: ldr  w0, [x0, w1, uxtw #2]
0083cd08: ret
```

### 4.3 字符串证据

| 串地址 | 内容 | 意义 |
|---|---|---|
| `0x1D246B0` | `begin_in->macro_config.sro.sdc_pdaf_enable:` | 字段名 |
| `0x2199AD0` | `macro_config.sro.sdc_pdaf_enable` | 同上（差分打印用） |
| `0x21713E0` | `CE_STAT_PAS_TOP_Ctrl: pastop_ctrl->pd_pixel = %d` | 每模式 PD 像素配置 |
| `0x20E8760` | `parameter error(lrsb/ldivhmix on). (tPdafPixel.IntervalH = %d)` | **hmix 与 PD 间隔耦合** |
| `0x20E8850` | `parameter error(lrsb on / not even intervalv)...` | 行跳过与 PD 垂直间隔耦合 |
| `0x2193E98` | `pdaf_area.y(%d) < ldiv_out_area.y(%d)` | PD 区域受行分割区裁剪 |
| `0xCF20F0` | `PAS setting_enable %d` | PAS 总开关 |
| `0xCF1FD0` | `TOUT_E_NOPASCB` | "等不到 PD 回调" |
| `0x20F7BC8` | `SDC PDAF error ( strip:%d/%d ... )` | SDC-PDAF 通路错误 |
| `0x1D2CBB0` | `eRECMODEDATA_DRVINFO_GetSensorDriveMode(&sDriveInfo) = %d` | 录制模式→读出模式 |
| `0x1D2CBF0` | `sDriveInfo.eSensorMode = %d` | 同上 |

---

## ⑤ 能不能改、怎么改、风险

| 方案 | 可行性 | 做法 | 结果 / 风险 |
|---|---|---|---|
| **① 改 ISP 使能位**（`sdc_pdaf_enable` / `pas.output_enable`） | 技术上可写（0x9C 服务模式 RAM 写） | 把 begin_in+0xB64 或 输出描述符+0xE64.. 置 1 | **无收益**：传感器该档根本不输出 PD 对，ISP 拿到的是普通像素 → PD 值≈0/噪声，AF 可能误判、`SDC PDAF error` 刷屏、最坏 ISP 挂起。**不建议** |
| **② 改 0x9422 配置导入** | ❌ | — | 只影响用户设置/菜单项，改不了读出模式（与 R97/R131 结论一致） |
| **③ 改传感器读出模式表**（`0x209E810` / `rec+0x1C`） | ❌ 逻辑上不可行 | 让 FHD60 走 4K 的读出模式 | 传感器寄存器序列、时钟、SLVS 通道、行/场同步全部不匹配 → 黑屏/花屏/死机；且即使跑起来，60fps 下行数也未必支持 |
| **④ 改传感器寄存器（I2C）** | ❌ 几乎不可行 | 找 IMX410 的 60fps PD 读出模式寄存器 | 该传感器没有公开的"60fps + 1:1 PD"模式；寄存器表未在固件中定位（内核/RTOS 都没有，由 `compress_pr` 自带 `DD_I2C` 下发）；改错直接黑屏 |
| **⑤ 换模式（唯一现实解）** | ✅ | 用 4K/6K，或 **APS-C 裁切下的 FHD≤60p**，或 FHD≤30p 全画幅 | 立即可用，PDAF 保留 |

**结论：这是"传感器读出模式"级限制，不是"应用软件忘了开"的开关。** 能改的软件位改了也没数据；真正要改的是传感器驱动 + 传感器固件，属于不可行范围。

---

## ⑥ 如果改不了，真正的硬件约束是什么

1. **PDAF 需要"像素对"以 1:1 的方式被读出来。**
   IMX410 这类掩膜式 PDAF：一对相邻像素，一个左半遮光、一个右半遮光；只有分别读出，ISP 才能算出相位差。
2. **全画幅 50/60p 的读出模式会把像素"合并"。**
   为了在 36×24 mm 上跑 60 fps，读出被设计成"少读行 + 水平混合（ldiv/hmix）"，PD 对的左右半像素被相加 → 相位差恒 0。
3. **所以约束不是"输出分辨率"，而是"这一档读出模式是否做像素相加"。**
   - 全画幅 FHD30：全宽读出 → ISP 缩放 → PD 对完好 → 有 PDAF。
   - 全画幅 FHD60：混合读出 → PD 对消失 → 无 PDAF。
   - APS-C FHD60：1:1 裁切读出 → PD 对完好 → 有 PDAF。
   - 4K/6K：全宽或裁切 1:1 → 有 PDAF。
4. **为什么不做"6016×2008@60 纯跳行"（列不变、行减半）？**
   理论上像素率与 6K30 相同，但会带来：水平/垂直解像不匹配、摩尔纹、卷帘与噪声变差；厂商选了 2×2 混合这一档（◇ 设计取舍，非本次代码可证）。

> 这就是对用户质疑的正面回答：**"1080p 更轻松"说的是输出端；传感器端并不按输出分辨率工作，它只有几档固定的读出模式。1080p60 恰好落在"混合读出"那一档，PDAF 在物理层就被加没了，不是软件小气。**

---

## ⑦ 对用户疑问的最终回答

> **"按道理 1080P 不是全像素读取啊，为什么会有传感器读出限制？"**

您这句话的前半句其实正好说中了要害——**1080p 本来就不是全像素读取**。但"不是全像素读取"意味着"要做降采样"，而降采样有两种完全不同的做法：

| 做法 | 数据量 | PDAF |
|---|---|---|
| 全宽读出 6016 行 → ISP 缩放 | 大 | ✅ 保留（PD 对 1:1 到达 ISP） |
| 片内**像素相加/跳行**（ldiv+hmix）后读出 | 小 | ❌ 消失（PD 对在片内被合并/跳过） |

1080p60 全画幅走的是第二种。所以：
- **限制不在"1080p 输出"这一端，而在"60fps 这一档只能用混合读出"这一端。**
- 同样是 1080p60，APS-C 裁切就能 1:1 读出（宽度小、像素率低），所以 **APS-C 1080p60 有 PDAF，全画幅 1080p60 没有** —— 这一条实测事实是"混合读出"理论最直接的旁证（如果是带宽/分辨率问题，两者应该一样）。
- 因此"读出限制"这个说法虽然方向对，但**表述不准确**：准确说法是"**该档读出模式不输出相位像素**"，而不是"数据太多读不出来"。

**能不能打开？**
- 软件层没有"忘了开"的开关；ISP 的 `sdc_pdaf_enable` / `pas.output_enable` 是**结果**不是**原因**。
- 强行置位只会让 AF 拿到无效相位数据（更糟）。
- 现实做法：**避开全画幅 FHD>30p**；要 60p 追焦就用 **APS-C FHD60** 或 **4K60 APS-C**。

---

## ⑧ 本次未完成 / 下一步验证（按价值排序）

| # | 事项 | 怎么做 | 价值 |
|---|---|---|---|
| 1 | **本机逐模式复测**（本次没做成，因为要转机身模式盘，PTP 无法切录制质量） | 相机在 movie 档，依次切 FHD30 FF / FHD60 FF / FHD60 APS-C / 4K30 FF，每个模式跑 `camera_af_probe.py` + 一次 AF-C；**判据不能只看 PDAF tag**，要看 `AFType` 与 PD 帧号是否随 AF 变化 | ★★★ 直接证实/证伪模式表 |
| 2 | 服务模式读 `sdc_pdaf_enable` / `eSensorDriveMode` 实时值 | 0x9C RAM 读；先按 ④-3 的字段结构在 DRAM 里搜 `0xB64` 邻域特征 | ★★★ 拿到"逐模式真值" |
| 3 | 定位 IMX410 寄存器表 | 在 `compress_pr` 里找 `DD_I2C` 调用的目标（0x2169A50 起）→ 回溯调用者 → 找 `(reg,val)` 序列表 | ★★ 证明"60p 模式没有 PD 读出位" |
| 4 | 确认 `AFType` 语义 | 找 AF Info 打包函数里写 `0x01000015` 的位置 | ★★ 换一个更可靠的 PTP 判据 |
| 5 | 确认 `sDriveInfo.eSensorMode` 枚举 | 用 `0x209E810` 的 24 个值 + 各模式 fps/size 反推 | ★ 文档完整性 |

---

## 附录 A：本次实测命令

```powershell
# 读 AF Info（PDAF/PDAFFrameNum/AFType）
python analysis/camera_af_probe.py --seconds 8 --interval 1.0

# 触发 AF 并逐帧采样（本次新增）
python work/af_re\af_measure.py

# 读设置组（0x9402 / 0x9408）
python work/ptpopcode\ptp_dump_settings.py
```

## 附录 B：本次新增的反汇编工具（均在 `work/af_re\`）

| 工具 | 用途 |
|---|---|
| `dd.py` | 逐字反汇编 + 字符串注解（比 `adump.py` 抗数据段） |
| `scanstore.py` | 按立即数偏移扫 `str/strb/ldr` 访问（定位结构字段） |
| `blscan.py` | 找所有 `bl` 到指定地址的调用点（追调用链） |
| `findrecmode.py` / `findtempl.py` | RecMode 结构/模板的启发式扫描（本次未收敛） |
| `af_measure.py` | AF Info 逐帧采样（AFType/PDAF/帧号） |

---

### 证据等级速查
| 等级 | 含义 |
|---|---|
| ★ | 本次或历史 PTP 实测 |
| ◆ | 反汇编直接读出（地址/常量/指令序列） |
| ◇ | 由代码结构或物理量级推断，未动态验证 |
| ○ | 未验证 |





