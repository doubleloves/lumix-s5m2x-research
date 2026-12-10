# 补表记录（table fill log）

> 任务：把 `001-索尼尼康对焦系统对比.md` 表 B 里所有“未定位”的格子补上，必须有真实代码证据；补不上就明确说。
>
> 日期：2026-12-03
> 执行：af-table-fill（子代理）
> 产物：`001` 表 B 更新、`002-四方对焦原理与优化.md` 新建、本文件。
>
> **合规**：本文件不含密钥、不含固件字节。尼康解密用的 XOR 表中间文件 `key.json` 在解密/提取完成后已删除（与上一轮做法一致）；只保留官方 `.bin` 与模块偏移。

---

## 0. 方法与环境

| 项 | 内容 |
|---|---|
| Python | 3.12，capstone 5.0.7，numpy 2.5.5 |
| 索尼 | `av-cam.bin` 18,276,180 B（A7 III 3.00，fwtool 解包）；**Thumb-2 / ARM 双模式** |
| 尼康 | `Z_6_0380.bin` 34,923,366 B（官方）→ 用 `nikon-fw-key-tool` 从 5 张官方镜像恢复 XOR 表 → 解密 → 提取 `eg1620_038000.bi` 33,502,842 B；**架构 = ARMv7 32 位，ARM + Thumb-2 混合** |
| 松下 | `compress_pr_app.bin` 36,160,000 B；VA = 0x11CA36000 + 文件偏移（用 `af_cont` 0x11CD5BE90、中心裁剪 0x11CD7CC64、DFD 门控 0x11CDBE100 三处交叉验证） |
| 索尼字符串 xref | Thumb `ldr rX,[pc,#imm]` + `add rX,pc` → `target = add_pc + dword`；本次自写扫描器，命中 7377 条字符串引用（AF 相关 315 条） |
| 尼康 xref | Thumb BL/BLX 编码直接解码目标；全模块两段代码区扫描（0x0–0x520000、0x1C30000–0x1D60000） |
| 证据等级 | ★◆ 函数/指令级；★◇ 位置确定、语义强推断；◇ 推断；○ 官方/公开 |

---

## 1. 索尼（缺 3 格）

### 1.1 中心裁剪 → ✅ 补上“等价物”，但不是像素裁剪

**试了什么**

1. 搜字符串：`crop`、`margin`、`ratio`、`roi`、`zone`、`area`、`center`（0x900000 以上 rodata，5297→1363→最终筛出 AF 串 5475 条）。
2. 搜常量：`0x64/100`、`0xC8/200`、`0x3E8/1000`、浮点 1.0/0.5。
3. 从 `SCANLESS` 的 AF 区越界日志 `Select AF Area is out of SCANLESS-RANGE x %d y %d`（0x922D6B）反查 xref：0x819E。
4. 反汇编 0x8120–0x81D0。

**命中**

| 地址 | 证据 |
|---|---|
| **0x8164–0x8192** | `ldrsh.w r1,[r4,#0x30]`（x）→ `cmp` 下限/上限 → `blt/bgt 0x8194`；`ldrsh.w r2,[r4,#0x32]`（y）→ 同样上下界 → `ble 0x8258`（在范围内） |
| **0x819E** | 越界日志引用 0x922D6B |
| 0x922D6B | `Select AF Area is out of SCANLESS-RANGE x %d y %d` |

**结论**：索尼没有 S1R2/S5M2X 那种“中心保留 80% → 钳位 → 裁 ROI”的像素级裁剪；它的等价物是 **SCANLESS 的中心窗口门控**：AF 区 x/y 必须在上下界内，否则禁用 scanless、退回普通扫描。**填表时标“等价物（范围门控，非像素裁剪）”，避免误导。**

**没找到**：真正的 ROI 裁剪函数（把 AF 区往中心收缩、按比例扣边）。如果索尼有，应该在 `ConvertAppToCam_AfArea*` 一带（0x3018D4/0x3018F8/0x30191E 引用 `Invalid ConvertAppToCam_AfAreaMode...`），但本次没有钉到钳位指令。

### 1.2 速度门控 → ✅ 补上 `WorldFastest` 门控

**试了什么**

1. 搜 `speed`、`velocity`、`motion`、`fast`、`slow`、`half`、`WorldFastest`。
2. 对 AF 相关串做 xref：0x922B97/C17/BE9/C17/C42。

**命中**

| 地址 | 证据 |
|---|---|
| **0x258704–0x258764** | 入口：`push {r4-r6,lr}; sub sp,#0x18`；0x258714 写标志；0x25874A `ldrh r5,[r5,#8]`；调 0x1eafd4/0x7305fc/0x738d68/0x258b3c |
| **0x25877C–0x258844** | 模式/镜头门控：0x258794 `ldr r3,[r0,#4]; cmp r3,#1; beq`；0x2587A8 引用 0x922B97 `Not SCANLESS_ONEMOVE`；0x2587D0 引用 0x922BC7 `is_afc`；0x25880E 引用 0x922BE9 `VX9109 or DSC Lens` |
| **0x2588CC–0x258978** | 半速/信号量门控：0x258926 引用 0x922C17 `half speed now`；0x25894C 引用 0x922C42 `not acquired semaphore`；0x25896E `movs r2,#0x11` 走日志 |
| 0x922B97–0x922C42 | 5 条 NG 日志（见上） |

**结论**：索尼有明确的速度门控，但**语义不是“目标速度阈值”**，而是“WorldFastest（单次到位/最快 AF）路径的准入条件”：AF 模式不是 AFC、不是 SCANLESS_ONEMOVE、镜头是 VX9109/DSC、当前半速、拿不到信号量 → 都 NG。**填表时标 ★◆ + 语义说明**，不要与松下 20→5 直接对比。

**顺带收益（写进 002）**：SCANLESS 的 5 条入口条件（AF-A、非动物 AF、非人脸 AF、非 CenterOnlyLens、AF 区在窗口内、镜头许可）全部有日志 + 指令证据；SCANLESS 的数据来自 `csum/cpeak/defocus`，不是 PD 视差。

### 1.3 180 ms 保持谓词 → ❌ 5 类方法仍未定位

**试了什么**

1. 字符串：`hold`、`delay`、`hysteresis`、`timeout`、`timer`、`ms`、`180`、`keep`、`release`（0x900000–0x935000 全 rodata）。
2. 常量：`0xB4`（180）、`0x64`（100）、`0x1F4`（500）、`0x3E8`（1000）在 AF 相关函数附近的 `mov/cmp`。
3. AF 串区 xref（0x922000–0x924000）逐条看引用者。
4. 找 `ldrh`/`ldr` + `cmp` + `cset`/`it` 的计时谓词模式。
5. PhaseAF 状态类（0x924793–0x924923）周边函数。

**结果**

- 唯一带 “hold” 的 AF 串是 **EEPROM 变量名** `uc_ChkInFocusHold`（0x92922B），不是计时谓词；同区还有 `uc_AfFocusingState`/`uc_FocalPlanePhaseDetectionLockState`/`uc_AfFocusArea`（0x905C53）——这些是参数/状态名，不是 `ldrh +0x5DB8; cmp; cset ls` 那种判据。
- 没有找到“读计时器 → 比较 180/100 → 保持/释放”的指令序列。

**结论**：索尼 A7 III 3.00 的 `av-cam.bin` 里**没有钉到** 180 ms 保持谓词。可能它在 ISP/imager 侧、或用帧计数而不是毫秒；**不猜**。表 B 写“经 5 类方法未定位”。

---

## 2. 尼康（缺 6 格）

### 2.1 先解决“能不能反汇编”

**过程**

1. 尝试 capstone ARM/Thumb/AArch64 @0x0：全 0 条有效指令。
2. 看模块头：0x00–0x27 是 0xFF 填充；0x28 起有 `b6 d1 0f 00 a0 f2 20 2f 00 ea ...`；0x38 是 `Ver.03.80.00`；0x4C 起一段像指令的字节。
3. 用 32 位对齐试 ARM：**0xCC 处 `push {r4,lr}; mrc p15,0,r0,c0,c0,5`（读 CPU ID/MPIDR）**，0xFC 起 `mcr p15` 关 cache、`isb`、`bx lr` —— 这是标准 ARM 启动桩。
4. 0x80EEE 处 Thumb-2：`push.w {r4-r8,sb,sl,fp,lr}; sub sp,#0x104` —— 应用代码是 Thumb-2。

**结论（★◆）**：尼康 Z6 3.80 的 `eg` 模块是 **ARMv7-A 32 位、ARM + Thumb-2 混合**，不是 AArch64、不是纯 Thumb。这解决了任务书里“先确认架构”的问题。旧报告说“ARM Cortex”方向对，但没有区分 ARM/Thumb。

### 2.2 表结构修正：不是“AF 标签表”，是 RTOS 任务表

**过程**

1. 打印 0x1F737E0 起字符串：`AF_AREA`、`APP_OBS`、`APPCOMM`、`DISPINFO`、`FIRMWARE`、`WTMAIN`、`LSMAIN`、`NETAMAIN`、`DPSMAIN`、`CAPST`…
2. 算名字间距：`AF_AREA`(0x1F737E0) → `APP_OBS`(0x1F737FC) → `APPCOMM`(0x1F73818) → `DISPINFO`(0x1F73834)，**步长 0x1C = 28 B**。
3. 每条 = 16 B 名字 + 3×u32；表里混有 `POSTSERV`/`FILESRV`/`HDMISRV`/`ARM926Ma` 等系统任务名。
4. 找 `PDAF`/`CONTAF`/`AFLENS`：0x1F741F0 / 0x1F7420C / 0x1F74228（间距同样是 0x1C）。

**结论（★◆）**：这是 **RTOS 任务表**，不是“AF 标签字典”。`PDAF` 与 `CONTAF` 是**两个独立任务**——尼康官方“相位/反差自动交替”发生在**任务调度层**，不是同一函数里的两个分支。这比旧说法强，也更符合官方描述。

### 2.3 PDAF dump 函数

**过程**

1. 从字符串 `A:\PdAf%03d.bin`（0x80FDC）反查所在函数：0x80EEE 有完整 Thumb 序言，0x81C62 是下一个函数序言。
2. 反汇编 0x80EEE–0x81C62：`push.w; sub sp,#0x104; movw r0,#0x293; ... bl 0x1ab754; ...`，0x80FC8 还引用 `A:\Af%03d.bin`。
3. 找调用者：Thumb BL/BLX 全模块扫描（两段代码区）→ **0 条直接 BL/BLX 到 0x80EEE**；32 位字面量 `0x00080EEE/0x00080EFF` 也 0 条。

**结论**：这是 AF/PDAF 原始数据落盘的**调试通路**，通过函数指针/回调/消息注册调用；直接 xref 扩不出去。**不能拿它当“PDAF 主流程”**。

### 2.4 其余 5 格（视差、主状态机、主体检测、镜头驱动、180ms、失败恢复）

**试了什么**

1. 从 dump 函数往外扩调用者（BL/BLX + 字面量）→ 0。
2. 从任务表找引用者：扫 0x1F00000–0x1FF0000 的“代码范围指针”→ 11083 条，绝大多数是数据/压缩表，未找到“任务表项 → 入口函数”的直接指针。
3. 全模块字符串搜：`defocus`/`Defocus`/`3D-tracking`/`focus`/`crop`/`margin` → `defocus` 0、`3D-tracking` 0、`focus` 0、`crop` 4（都是 `[ASTRA] Capture Crop Type` 之类，与 AF 无关）。
4. AF 模式串附近（0x3071D0）反查引用：只到模式枚举/字符串使用点，未到 AF 状态机。
5. 从 `AF_AREA`/`PDAF`/`CONTAF` 任务名猜任务入口（按 28 B 表项字段找 code pointer）→ 表项里 3 个 u32 都不在代码区（值像 0/0x100/0x1A00/0x100000 这类属性/栈大小），**没有入口指针**。
6. 尝试 ARM/Thumb 双模式扫描全模块函数序言，按“调用 AF 字符串”筛 → 只得到 dump 函数与少量调试桩。

**结果**：6 格里 **0 格能给出真实函数地址**。表 B 写“未定位”，并补上已确认的边界（架构、任务表、dump 函数、无直接调用者）。**不拿任务名/标签冒充函数地址。**

**下一步建议（尼康）**

1. 用 Ghidra 建 `eg` 工程，按 ARMv7 + mixed ARM/Thumb 导入；先标 0xCC、0x80EEE、任务表。
2. 从 **任务创建调用** 找入口：任务表项通常由 `task_create(name, entry, ...)` 消费，找读 0x1F737E0 附近名字指针的代码（需要先确定模块加载基址）。
3. 用模拟器/真机跑 AF，抓 PDAF 任务栈回溯；或对 `A:\PdAf*.bin` 的生成时机下断。
4. 优先找 `PDAF` 任务入口，再找它调用的视差函数；`CONTAF` 任务入口可用于验证“交替”。

---

## 3. 松下 S5M2X（缺 1 格：180 ms）

### 3.1 180 ms 保持谓词 → ❌ 否证（不是“没找到”）

**S1R2 的已知证据（报告 238）**：`+0x5DB8` 保持阈值 180；三处 `ldrh +0x1DB8` 判据（`+0x1DB8` 是 `+0x5DB8` 减去结构基址 0x4000 后的有效偏移）；0x11D782380 一带。

**S5M2X 试了什么**

1. 直接按 ARM64 `ldrh wN,[Xm,#0x5DB8]` 编码扫：`imm12=0x2EDC`，`0x79400000|(imm12<<10)` → **0 命中**。
2. 按基址 +0x4000 的有效偏移 `+0x1DB8` 扫：**0 命中**。
3. 扩展到 `ldrsh`/`strh`/`strsh`（半字）、`ldr w`/`ldr x`、`ldrb`/`ldrsb`，偏移 `+0x5DB8`/`+0x1DB8`/`+0xDB8`：**全部 0 命中**。
4. 对照：同样方法扫 `+0x16A0`（中心裁剪 `ldrh w1,[x1,#0x16a0]`）能命中 0x11CD7CC64，证明扫描器/基址映射没问题。
5. eep 侧：报告 238 说 S5M2X `+0x5DB8=100`；没有消费者 → 改值空转。

**结论（★◆ 否证）**：S5M2X **没有** S1R2 那套 180 ms 保持判据。表 B 填“无判据”，不是“未定位”。这条直接影响优化方案：**改 eep 100→180 不会生效**，要补必须插代码（见 002 §9.2 B）。

---

## 4. 补表结果汇总

| 厂商 | 原缺 | 补上 | 否证 | 仍未定位 |
|---|---:|---:|---:|---:|
| 索尼 | 3 | 2（中心裁剪等价物、速度门控） | 0 | 1（180 ms） |
| 尼康 | 6 | 0（但补了架构/任务表/dump 函数边界） | 0 | 6 |
| S5M2X | 1 | 0 | 1（180 ms 无判据） | 0 |

**证据等级分布**：索尼 2 格 ★◆；尼康边界 ★◆、函数地址无；S5M2X 否证 ★◆。

---

## 5. 下一步建议

| 优先级 | 事项 | 说明 |
|---:|---|---|
| 1 | 把 002 §9.1 的四个 eep 参数在模拟器做 A/B | 20→5、80→65；180 先不动（无消费者） |
| 2 | 模拟器验证 002 §9.2 A 的两处补丁 | `0x38A078` NOP、`0x38811C` 无条件建区；先确认 PD 区非空、DFD 不抢镜头 |
| 3 | 索尼 180 ms 换思路 | 用帧计数/ISP 侧计时器线索；或在 `PhaseAF` 状态机里找“状态保持 N 帧”的计数器，而不是毫秒常量 |
| 4 | 尼康任务入口 | Ghidra + 模拟器；先 PDAF 任务，再视差函数；`CONTAF` 用于验证交替 |
| 5 | 索尼中心裁剪的“真 ROI” | 0x3018D4 一带 `ConvertAppToCam_AfArea*` 还没逐指令看；如果存在按比例收缩，才是真正的“中心裁剪” |
| 6 | 索尼速度门控的语义 | 本次只到“WorldFastest 准入条件”；如果要做“目标速度阈值”对比，需要继续找 AFC 预测里的速度门限（可能在 `zpd_mario_afa.cpp` 一带） |

---

## 6. 复现命令（只列方法，不含密钥）

```powershell
# 索尼：字符串 xref + 反汇编
python af-research/work/sonynikon/private/xref2.py      # ldr/add pc 扫描
python af-research/work/sonynikon/private/dis_range.py  # SCANLESS 范围门控
python af-research/work/sonynikon/private/dis_speed2.py # WorldFastest

# 尼康：解密（key.json 用后删除）+ 提取 + 架构验证
cd af-research\work\sonynikon\nikon_tool\nikon-fw-key-tool-main
python extract_key.py --firmware-dir af-research\work\sonynikon --out <本地私有目录>\key.json
python decrypt_firmware.py --key <...>\key.json --firmware af-research/work/sonynikon/Z_6_0380.bin --out <...>\Z_6_0380.dec
python af-research/work/sonynikon/private/nikon_arch2.py   # ARM/Thumb/LE/BE 四模式
python af-research/work/sonynikon/private/nikon_callers2.py # BL/BLX + 字面量调用者

# 松下：180ms 否证扫描
python af-research/work/sonynikon/private/s5_hold4.py
```

---

## 7. 相关文件

- `001-索尼尼康对焦系统对比.md`（表 B 已更新；表 C 证据强度行已更新；§4.3/5.3 已扩写）
- `002-四方对焦原理与优化.md`（新建：原理/优劣/方式/根因/三层优化）
- `af_addresses.md`（地址底稿，未改；本次新地址已写进 001/002）
- `private/`（本次脚本与中间输出；`key.json` 已删除；不发布）
