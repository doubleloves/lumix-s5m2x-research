# C09 视频编码器链静态分析（postboot3 / VCL）

- 日期：2026-12-07
- 对象：`analysis/comps/09_postboot3_r.bin`（8,257,536 B，sha 见 05_program/INFO 邻档；本次未改动）
- 方法：纯静态只读。Python 3.12 + capstone 5.0.7；线性扫描 ADRP/MOVZ/MOVK/BL、qword 指针自洽校验、字符串 regex、反汇编抽样。**未启动/连接 QEMU、未上机、未改任何固件。**
- 产物：`analysis/443-data/25-encoder/vcl.csv`、本文件、`work/encoder/REPORT.md`、脚本 `work/encoder/scan{,2,3,4}.py`

---

## 1. VA 基址结论

**结论：文件偏移 0 → VA `0x11F416000`，即 `VA = 0x11F416000 + file_offset`。◆**

依据（按强度排序）：

1. **LOAD 头**：`09_postboot3_r.bin` 以 `LOAD\0\0\0\0` 开头，后接 6 个 `(u64 value, u64 1)` 记录（file 0x08–0x37）。其中 file `0x28` 的值为 `0x1F416000`，file `0x30` 的值为 `0x1F9F5518`。加 `0x1_00000000` 后分别为 `0x11F416000` 与 `0x11F9F5518`；后者减前者 = `0x5DF518`，恰好是代码段末尾文件偏移，互相自洽。
2. **自指针校验**（沿用并重跑 `analysis/443-data/08f-video/evidence/pb3_base2.py`）：
   - `BASE=0x11F416000`：**1428** 个 qword 指向可打印字符串、**25470** 个落在模块范围内；
   - 次优 `0x11F416038`：1060 / 25469（同一映射的代码起点写法）；
   - `0x121576000`：0 / 10；`0x12221B060`：0 / 2；其余候选全 0。
3. **ADRP 分布**：47,521 条 ADRP 中 42,977 条（90.4%）落在 `[0x11F416000, 0x11FBF6000)`，与报告 414 的 90.4% 一致。

**冲突记录**：报告 336/353 写“加载基址 `0x1_21576000`”。该值确为 LOAD 头第 3 项（file 0x18），但**没有任何字符串指针指向它**（0/10），且以它为基址时 ADRP 命中率为 0。它更可能是运行期 data/BSS 窗口的基址，而不是文件映射文本基址。**本报告以 `0x11F416000` 为准**，并把 `0x121576000` 标为未决（vcl.csv 中 ◇）。

代码布局：

| 项目 | 值 |
|---|---|
| 文件大小 | 0x7E0000 (8,257,536 B) |
| 载荷起点 | file 0x38（首指令 `0xB0F82970` = `adrp x16, ...`） |
| 入口 | VA 0x11F9F5518（file 0x5DF518） |
| 文本末端 | file 0x5DF518 |
| 运行期 data 窗口（未决） | 0x121576000 – 0x12221B060 |

---

## 2. 编码器 MMIO 候选

### 2.1 扫描方法

- **ADRP**：逐字扫描 `(w & 0x9F000000)==0x90000000`，重建 4 KiB 页目标，排除模块自身范围。
- **MOVZ/MOVK**：重建 16/32/48/64 位常量链，筛 `0x01000000–0x1FFFFFFFF` 页对齐值。
- **64/32 位字面量**：qword/dword 精确匹配页对齐外设窗口值。
- 外设窗口定义：`0x00100000–0x1FFFFFFF` 与 `0x1_00000000–0x1_FFFFFFFF`（后者排除模块自身）。

### 2.2 结果

| 候选 | 计数 | 判定 |
|---|---|---|
| `0x16000000`（app 里 x645 的高频窗口） | **ADRP 0，MOVZ/MOVK 0，字面量 0** | 排除 ◆ |
| `0x1F000000` 窗口 | ADRP 0 | 排除 ◇ |
| `0x10F810000` | 51 个 qword 命中 | **不成立** ○：命中位于数据区/指令字节，非 LDR 字面量；仅记录，不引用 |
| `0x11ECAB000` | ADRP 889 | 共享运行区（app/postboot3 共用），非 0x1 外设窗口 ◇ |
| `0x11E7F0000/0x11E7F1000` | ADRP 263 / 650 | 同上；启动代码 `adrp x0,#0x11e7f1000; ldr w20,[x0,#0xcb8]` 为共享全局变量 ◇ |
| `0x121E0F000…0x122044000` 簇 | 合计约 1200 条 ADRP | 落在 LOAD 头 data 窗口内 ⇒ 模块自身 data/BSS，不是 MMIO ◇ |
| `0x1120A7000` | ADRP 22（file 0x35C6CC 起） | 另一组件/共享区，非编码器窗口 ○ |

**结论：postboot3 内不存在编码器 MMIO 基址常量。◆**  
没有 `0x16xxxxxx`、`0x1Fxxxxxx` 之类的 adrp/movz 常量，也没有指向 0x1 段外设页的 LDR 字面量。这与“app 的 12,570 条寄存器 dump 里没有 MCE/RCM/ENC/VCL/JPEG 寄存器名”互相印证：**编码器寄存器不在这两个组件里配置**。

> 备注：app 侧 `0x16000000` 高频（645 次）属于 app 自己的其它外设/共享窗口；postboot3 完全没有继承它，说明它不是 VCL 编码路径。

---

## 3. 寄存器名/单元名表

### 3.1 postboot3 内（负结果）

| 词 | 词边界命中 | 说明 |
|---|---|---|
| `MCE` | **0** | 无 MCE 单元/寄存器名 |
| `RCM` | **0**（raw substring 4，均为无关词内） | 无 RCM 名 |
| `VENC` / `HENC` / `VCE` | **0 / 0 / 0** | 无 |
| `JPEG` | 19 | 只有类型名，如 `JPEG_INFO*)` @file 0x57D6F3；无 `JPEGC` 单元名 |
| `VCL_` | **1855** | 与交办背景一致 |
| `ENC` | 68（词边界） | `_ENC_MEM` @0x5BA985、`VCL_CODEC_WORK_MEM_ENC` 等，均为工作内存/参数类型名 |

**没有找到 `{name_ptr, addr}` 形式的寄存器 dump 名表。◆**  
VCL 的 C++ 符号名是**连续存放的 trace/backtrace 名称池**（file 0x520FB0 起，如
`virtual VCL_ER VclAVInputManager::changeRateInternal(...)`），由 ADRP+ADD 直接引用；
`changeRateInternal` 有 78 处 xref，其余多数符号直接 xref 为 0，说明名称池按索引/整块引用，而不是逐符号指针表。

### 3.2 RTOS 侧（正结果，跨组件证据）

编码器单元名在 **rtos.bin** 里：

| 表 | 位置 | 内容 |
|---|---|---|
| `R_RCM_*` 服务名表 | rtos file **0x18D008** 起，固定 0x34 步长 | `R_RCM_RCM_ON`、`R_RCM_RCM_MODE`、`R_RCM_RCM_DEC_START`、`R_RCM_RCM_SOFTRESET`、`R_RCM_RCM_ABORT`、`R_RCM_RCM_STATUS`、`R_RCM_RCM_IN_SFT`、`R_RCM_RCM_OFFSET`、`R_RCM_RCM_GM_1..4` … |
| `MCEIS0..MCEIS23` | rtos file **0xA58C0–0xA5C58** | 24 个 MCE 中断对象；class=0x41，u1=4096，u2=128 |
| `JPEGC` | rtos descriptor `offset=0x674740` | class=73，u5=67 |

⇒ **RCM/MCE/JPEG 单元由 rtos.bin 拥有**（中断对象 + 服务 API），不在 postboot3。

---

## 4. VCL 模型要点

符号地址（字符串 VA，file = VA − 0x11F416000）：

| 名称 | 字符串 VA | file |
|---|---|---|
| `VclAVInputManager::changeRateInternal` | 0x11F936FB0 | 0x520FB0 |
| `VclAVInputManager::insertIDRInternal` | 0x11F937018 | 0x521018 |
| `VclAVInputManager::changeRateConfigInternal` | 0x11F937050 | 0x521050 |
| `VclAVInputManager::convSplitYCInfoH265` | 0x11F9376D0 | 0x5216D0 |
| `VclAVInputManagerTransmit::createRateController` | 0x11F938AC0 | 0x522AC0 |
| `VclDirector::changeRate` / `changeRateConfig` | 0x11F93C380 / 0x11F93C3D8 | 0x526380 / 0x5263D8 |
| `VclDirector::insertIDR` | 0x11F93D0A8 | 0x5270A8 |
| `VclVideoEncodeManager::SetInitParamEncode` | 0x11F95E4A8 | 0x5484A8 |

已确证函数（沿用 08f-video 证据，file→VA 同映射）：

| 函数 | VA | file |
|---|---|---|
| `VclRingBuffer::ctor` | 0x11F596530 | 0x180530 |
| `VclRingBuffer::setRP` / `setWP` | 0x11F5965B8 / 0x11F5965F0 | 0x180580 / 0x1805F0 |
| ring setup fn | 0x11F58C680 | 0x176680 |
| `StcRingbuffer::getInPtr` | 0x11F9695F0 | 0x5795F0 |
| `StcRingBufferManager::ctor` | 0x11F97C2B0 | 0x5652B0 |
| ustream consumer | 0x11F608970 | 0x1E6970 |

### 4.1 输入管理
`VclAVInputManager` 家族负责：`Open`、`inputVideo`、`createYcMemInfo/addEncodingYCMemInfoItem`、`registe/releaseProtectFlags`、`Callback1st/2ndVSync`、`checkInputFrame`。输入是 `SAvpfYcInfo`（AVPF 帧），由 VSync 回调驱动、按 frame 供应；`getIPosGop`/`getMinEncTime` 提供 GOP 位置与最短编码时间。◇（名称级证据；函数体未逐一反编译）

### 4.2 码率控制
调用链（由虚函数声明与命名推断）：
`VclDirector::changeRate` / `changeRateConfig` → `VclAVInputManager[Rec/Transmit]::changeRateInternal` / `changeRateConfigInternal` → `VclAVInputManagerTransmit::createRateController(const VCL_INIT_PARAM&)`；运行期由 `doRateControl()` 驱动。`changeRateInternal` 名称有 78 处 ADRP+ADD 引用（首处 VA 0x11F428EC4），是 trace/assert 内联点最多的 VCL 符号之一。◇ 具体控制器对象布局未取。

### 4.3 IDR 插入
`VclDirector::insertIDR()` → `VclAVInputManager[Rec/Transmit]::insertIDRInternal()`。这是“请求”层 API；真正让硬件出 IDR 的动作不在此模块（见 §5）。◇

### 4.4 Y/C 信息
`VclAVInputManager::convSplitYCInfoH265(const VCL_VIDEO_ENC_INIT&, const SAvpfYcInfo&, uint32_t, ...)` 与 `convSplitYCInfo` 把 AVPF 的 `SAvpfYcInfo` 转成分割后的 Y/C 平面描述；`isCheckSplitAlign(uint32_t, VCL_COLOR_DEPTH, uint32_t, bool)` 负责对齐检查，对应 4K HEVC Main10 的 10-bit 分块布局。调用者应为 `inputVideo` / `addEncodingYCMemInfoItem` 路径。◇

### 4.5 码流环
`VclRingBuffer`（ctor/setRP/setWP）+ `StcRingbuffer`（getInPtr/getOutPtr/getUsedSize/In/Out）+ `StcRingBufferManager` 构成码流环；`StcCommIfOutNwbUstream::analyzeUstreamHeader` / `analyzeSpsPps` / `searchUstreamPacket` 解析 ustream 包头与 SPS/PPS。**码流以 ustream 包形式经共享环传递，而不是寄存器直写。◆**

---

## 5. 直写 vs IPC

**判定：不是本核 MMIO 直写，而是经 RTOS/共享内存的间接路径（IPC）。◇（负证据强，正向通道未完全定位）**

证据链：

1. postboot3 内 `MCE`/`RCM`/`VENC`/`HENC`/`VCE` **字符串全为 0**（§3.1）。
2. postboot3 内 **0 个** `0x16xxxxxx`/`0x1Fxxxxxx` MMIO 常量（§2.2）。
3. RTOS 拥有 `R_RCM_*` 服务 API 表与 `MCEIS0..23` 中断对象（§3.2）⇒ 编码器/RCM 由 RTOS 侧驱动。
4. BL 目标全部落在模块内或 app 运行时（`0x11CA3A680/6E0/8C0` 等，app base 0x11CA36000），**没有一个 BL 指向外设窗口**。
5. 码流通过 `VclRingBuffer`/`StcRingbuffer` + `NwbUstream` 交换（§4.5），符合“工作内存 + 环 + 消息”的异构编码模型。

⇒ 最可能模型：**app 核上的 VCL 栈把帧/参数写入共享工作内存与 ustream 环，通过 RTOS 服务（`R_RCM_*`）驱动另一核/DSP 的 MCE 硬件**。具体 IPC 原语（邮箱/队列 ID/中断号）尚未在静态数据中定位。◇

---

## 6. 能确认 / 不能确认

### 能确认 ◆
- VA 映射：`VA = 0x11F416000 + file_offset`；载荷 file 0x38；入口 VA 0x11F9F5518；文本止于 file 0x5DF518。
- postboot3 中 `MCE`/`RCM`/`VENC`/`HENC`/`VCE` 名称命中为 0；`VCL_` 1855。
- postboot3 中不存在 0x16xxxxxx/0x1Fxxxxxx 编码器 MMIO 常量。
- VCL 名称池位置（0x520FB0 起）、关键符号字符串地址、RingBuffer/StcRingbuffer 函数地址。
- RTOS 侧存在 `R_RCM_*` API 表（file 0x18D008）与 24 个 `MCEIS` 中断对象（0xA58C0–0xA5C58）。
- 码流经 ustream/共享环传递。

### 不能确认 ○/◇
- `0x121576000` 的真实语义（data/BSS 窗口 vs 第二段基址）；报告 336/353 的“基址 0x1_21576000”与此冲突，需以 LOAD 头语义复核。
- `MCE`/`RCM` 寄存器的**具体 MMIO 基址与偏移**——不在 postboot3，需转 rtos.bin（下一步）。
- `convSplitYCInfoH265`、`createRateController`、`insertIDR` 的**函数体地址**：字符串直接 xref 为 0（名称池整块引用），未做 vtable/索引表还原。
- RTOS→硬件的 IPC 原语与队列 ID。
- `0x10F810000` 的 51 次 qword 命中性质（已判定不成立，但未逐条排除）。

---

## 7. 复现

```powershell
cd <workdir>
python analysis/443-data/08f-video/evidence/pb3_base2.py   # 基址自指针校验
python work/encoder/scan.py    # ADRP + 32/64 位字面量
python work/encoder/scan2.py   # MOVZ/MOVK 链 + 编码器词命中 + VCL 字符串
python work/encoder/scan3.py   # 字符串 xref / 外部 BL
python work/encoder/scan4.py   # 修正版 xref + MCE/RCM 精确计数
```
