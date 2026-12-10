# 开源固件 / 开源自动对焦实现调研（task-2）

> 目的：为「AI 增强 LUMIX S5M2X 原生对焦」收集可复用的状态机、对焦搜索、防震荡/迟滞与丢失重搜策略。调查日期 2026-11-29。
> 证据分级：**【代码】**已读源码或官方仓库确认；**【文档】**官方文档/规范写明但未逐行核；**【宣传】**仅二手报道或营销描述，不作结论依据。全文 18 个链接，直接核过 6 处源码/许可证；LUMIX 固件内部 AF 行为、`LumixGetAFInfo` 字段**未验证**。

## 一、结论先行

- **没有可直接移植到 LUMIX 的开源 AF 算法**：ML、CHDK 只驱动镜头或触发原生 AF；Nikon Hacker、Apertus、OpenMV 无 AF 实现。
- **唯一完整可读的 AF 内核是 libcamera RPi IPA 的 `Af`**（BSD-2，可商用），它把「PDAF 闭环 + CDAF 扫描 + 场景变化重搜」写成参数化状态机，近乎现成骨架。
- 我们的短板是**缺镜头位置闭环**而非缺检测：S5M2X 的 PTP 只有 AF 模式/区域枚举与触发（见第五节），本轮能借的是**契约、防抖参数、失败分级、评分搜索**，不是镜头控制。
- 许可证：可抄代码的只有 libcamera RPi IPA（BSD-2）与 CameraX 示例（Apache-2.0）；GPL 系（ML/CHDK/Apertus/Ekos/ViSP/OpenFlexure）只借思路；N.I.N.A./HocusFocus（MPL-2.0）文件级复用须保留声明。

## 二、项目总表

| 项目 | 链接 | 许可证 | 语言 | AF 相关内容（证据级别） | 可复用点 |
|---|---|---|---|---|---|
| Magic Lantern | [magiclantern.fm](https://www.magiclantern.fm/) | GPLv3 | C、Lua | `src/lens.c`：`lens_focus(steps, step, wait, extra_delay)`、`lens_focus_start/stop` 把「走步+等待+稳定」封进驱动；峰值/陷阱/跟焦/堆栈【代码，无 AF 算法】 | 马达驱动 API 自带延迟/稳定参数；用对焦确认当事件 |
| CHDK | [chdk.fandom.com](https://chdk.fandom.com/wiki/CHDK) | GPLv2 | C、Lua | `set_mf(1)`+`set_focus(n)`/`get_focus()`/`set_aflock()`；Lua 脚本实现包围、陷阱对焦【代码，脚本层】 | 脚本层可拼状态机；但步数/距离语义跨机型不一 |
| Nikon Hacker | [nikonhacker.com](https://nikonhacker.com/) | 未统一（补丁/工具） | 汇编、二进制补丁 | 只做 Clean HDMI、码率、去录制时限、NEF 压缩等，**无 AF**【二手/无实现】 | 无 |
| Apertus AXIOM Beta | [axiom-firmware](https://github.com/apertus-open-source-cinema/axiom-firmware) | GPL-3.0 | VHDL、C/Lua | README 结构（software/peripherals/boot）未见 AF 模块【文档，未逐文件搜】 | 开源相机整机架构参考，无 AF |
| OpenMV | [openmv/openmv](https://github.com/openmv/openmv) | MIT | C、MicroPython | 仅 `csi.IOCTL_TRIGGER_AUTO_FOCUS` 触发传感器内置 AF，无算法【代码】 | ROI/blob 原语；「触发式 AF」可做成一行 API |
| libcamera RPi `rpi.af` | [af.cpp](https://github.com/raspberrypi/libcamera/blob/main/src/ipa/rpi/controller/rpi/af.cpp) | BSD-2-Clause | C++ | 混合 PDAF/CDAF，7 态扫描机 + 4 态上报；参数化防抖、丢焦重搜、ROI 加权【代码，逐行读过】 | 见第三节，可整段移植 |
| Ekos（KStars） | [ekos/focus](https://github.com/KDE/kstars/tree/master/kstars/ekos/focus) | GPL-2.0+ | C++、Qt | `FocusAlgorithmInterface`：Linear/Polynomial/Iterative/Adaptive；HFR/FWHM 评分、backlash、outlierRejection、focusTolerance、失败原因码【代码】 | 搜索参数、停止条件、失败诊断字段 |
| N.I.N.A. + HocusFocus | [nina](https://github.com/isbeorn/nina)、[hocus-focus](https://github.com/ghilios/hocus-focus) | MPL-2.0 | C# | 星点 HFR + 双曲线/趋势线拟合；HFR 上升、温度/滤镜变化触发重对焦；à trous 小波星点检测【代码+文档】 | 「评分-拟合-阈值-重触发」闭环与触发条件表 |
| INDI / ASCOM 对焦器 | [INDI](https://github.com/indilib/indi)、[IFocuserV3](https://ascom-standards.org/library/html/T_ASCOM_Common_DeviceInterfaces_IFocuserV3.htm) | LGPL-2.1 / 规范公开 | C++、C# | 绝对/相对移动 + `IsMoving` + 回差 + `TempComp`；`ABS_FOCUS_POSITION`/`MoveAbsFocuser`【代码+文档】 | 对焦器「命令-状态」契约，可直接照抄成 PTP 封装 |
| Micro-Manager | [Autofocus manual](https://micro-manager.org/Autofocus_manual) | BSD + LGPL | C++、Java | OughtaFocus 用 Brent 一维最大化（SearchRange/Tolerance/CropFactor/Maximize）；JAF 粗→精两级 + 阈值停止【文档】 | 容差停止、粗精两级、评价函数可切换 |
| OpenFlexure | [microscope-server](https://gitlab.com/openflexure/openflexure-microscope-server) | GPL-3.0 | Python | sharpness 扫栈→找峰→单峰校验→峰后补采→失败重试【代码片段】 | 单峰校验防误锁；失败重试 |
| IBVS / ViSP | [Chaumette06a](https://rainbow-doc.irisa.fr/publi/publi/Chaumette06a-eng.html)、[ViSP](https://github.com/lagadic/visp) | 论文免费 / GPL-2.0 | C++ | IBVS：`v = -λL⁺e` 使图像误差指数收敛；ViSP `vpServo`（λ、交互矩阵）、`vpKalmanFilter`（匀速模型）【代码+理论】 | 目标速度预测；1 自由度对焦不要用 MPC |
| OpenCV | [videoio flags](https://docs.opencv.org/4.x/d4/d15/group__videoio__flags__base.html) | Apache-2.0 | C++、Python | 无 AF 算法；`CAP_PROP_AUTOFOCUS`/`CAP_PROP_FOCUS` 只是透传 V4L2/UVC；清晰度评价要自己写【文档】 | `cv::KalmanFilter`；Laplacian/Tenengrad 当置信度 |
| AOSP Camera2 / CameraX | [AF_MODE](https://developer.android.com/reference/android/hardware/camera2/CaptureRequest#CONTROL_AF_MODE)、[FocusMeteringAction](https://developer.android.com/reference/androidx/camera/core/FocusMeteringAction) | Apache-2.0 | Java/Kotlin、C++ | `AF_MODE/AF_TRIGGER/AF_STATE`（PASSIVE_SCAN→FOCUSED_LOCKED 等）、AF_REGIONS 权重、场景变化标志、CameraX auto-cancel/focus 双 5 s 超时【代码+文档】 | 包装 PTP 的**语义标准**，状态机可照抄 |

## 三、libcamera RPi AF：可直接照抄的骨架

文件 `src/ipa/rpi/controller/rpi/af.{h,cpp}`，类 `Af : public AfAlgorithm`（没有独立 `ContrastAf` 类，CDAF 是 `Af` 内的扫描分支），输入三路统计：`pdaf.regions`（相位/置信）、`focusRegions`（CDAF 对比度）、`awbRegions`（RGB，做 IR 检测）。

- **状态机**：内部 `ScanState{Idle,Trigger,Pdaf,Coarse1,Coarse2,Fine,Settle}`；对外 `AfState{Idle,Scanning,Focused,Failed}` 与 `AfPauseState{Running,Pausing,Paused}`。切换集中在 `doAF()`，易读易改。
- **参数即策略**：`stepCoarse=1.0/stepFine=0.25`（屈光度）、`contrastRatio=0.75`、`maxSlew=2.0 D/帧`、`pdafFrames=20`、`dropoutFrames=6`、`stepFrames=4`、`confEpsilon=8/confThresh=16/confClip=512`、`skipFrames=5`、`retriggerRatio=0.75`、`retriggerDelay=10 帧`；另有 `ranges` 与 PWL `map`（屈光度→马达）。
- **防抽动**：CAF 下 `phase *= conf/(conf+confEpsilon)`，相位小于 `pdafSquelch=0.125` 再按二次方压到 0（软死区）；触发式收尾按 `stepCount/stepFrames` 线性降速；每帧 `maxSlew` 限幅；CAF 要连续 3 帧相位同号才动；开机/切模式 `skipFrames` 静默；IR 灯（AWB 三通道 4:5 判据）把 PDAF 置信置 0。
- **丢失重搜**：置信连续低 `dropoutFrames=6` 帧→触发模式立刻转 CDAF；CAF 模式先等「场景变化」（对比度/AWB 比值超 0.75 且稳定 10 帧）再扫。CDAF 依次 Coarse1→(反向)Coarse2→Fine→Settle；`findPeak()` 抛物线插值取峰并钳位；`earlyTerminationByPhase()` 允许 PDAF 恢复时提前终止扫描（插值参数限 -2.5…3.0）。Settle 时要求 `prevContrast≥0.75×max` 且 `min≤0.75×max` 才报 `Focused`，否则 `Failed`，即「锁定确认」。
- **ROI**：最多 10 个 AF 窗口，按面积权重摊到统计网格；无窗口默认中央 1/2 宽 × 1/3 高。
- **时序**：PDAF 在 `prepare()` 就有，CDAF 统计要到 `process()` 才有，故扫描步间多等一帧（`stepFrames`）；源码注释直言这是「赌 PDAF 可用」；两条反馈通路延迟不同，须分开处理。

## 四、其他项目里值得拿走的策略

- **天文对焦**最成熟的是「评分-拟合-阈值」：Ekos 的 `FocusAlgorithmInterface` 把 `maxTravel/initialStepSize/maxIterations/focusTolerance/backlash/outlierRejection` 做成参数，`doneReason` 记录失败原因；N.I.N.A./HocusFocus 用星点 HFR + 双曲线/趋势线拟合，触发条件为 HFR 上升、温度、换滤镜、超时。INDI/ASCOM 的绝对位置 + `IsMoving` + 回差是契约范本。**批判**：开环、秒级节奏，无实时重锁；容差、回差、单峰校验可搬。
- **显微镜**：OughtaFocus 用 Brent 一维最大化，参数仅 SearchRange/Tolerance/CropFactor/评价函数；JAF 粗→精两级，清晰度低于峰值×(1-Threshold) 即停；OpenFlexure 扫栈后校验「只有一个转折点」，不够峰再补采。**批判**：慢而稳，只适合静态场景。
- **机器人视觉伺服**：IBVS 的 `v=-λL⁺e` 用图像误差直接生成速度、保证指数收敛；ViSP 的 `vpServo`/`vpKalmanFilter` 可参考。但 1 自由度对焦延迟在相机/ISP 而非执行器，**MPC 过度设计**，限幅 PI + 前馈 + 死区即可。
- **相机固件**：ML 把 `wait/extra_delay` 写进镜头驱动、用「陷阱对焦」等对焦确认事件，说明「驱动+稳定时间」应内聚成原语；CHDK 的 `set_focus` 跨机型语义不一（社区呼吁 `set_lens_position`），说明抽象成「位置」比「步数」更可移植。

## 五、对我们系统的硬约束（来自本仓库 08/13 号报告）

- 固件加密，AF 算法与帧率表读不到也改不了；PTP 侧只有 `0x02000070` AFArea（AFMode/AFArea/QuickAF）、`0x03000020..25 RecCtrlAFAE`（只执行）、`0x9405 LumixCtrlRecAFAE`、`0x9401 LumixGetAFInfo`（能力未知）；菜单有 `focusmode/afmode/af_auto_target/bracket_focus`；**没有绝对焦点位置，也没有 PDAF/反差标志**。
- 因此我们做不了「镜头位置伺服」，只能做「AF 区域/触发/锁定的调度 + 视觉评分与预测」。libcamera 的镜头环用不上，但其状态机、防抖、重搜、ROI 加权可整体搬到 host。天文/显微镜的绝对搜索仅在 PTP 能读焦点位置/步进（待 `LumixGetAFInfo` 实测）时成立。

## 六、可直接借用/借鉴到我们系统的 5 条设计

1. **照抄 Camera2 契约做双层状态机**（可直接实现）：`HostAfState{Idle,Arming,Triggering,Waiting,Locked,Tracking,Reacquire,Failed,Paused}`；执行层照 libcamera `ScanState`，上报层照 `AfState`，暂停语义照 `AfPauseState`。PTP 侧：设 AF 区域 → `0x9405/RecCtrlAFAE` 触发 → 轮询 `LumixGetAFInfo` 或等 N 帧 → Locked；对外只报四态，便于归因。
2. **防抽动「四件套」**（借鉴参数，需实机标定）：软死区（相位/框移动小于阈值直接不动）+ 置信缩放（`conf/(conf+ε)`）+ 频率限幅（最小重触发间隔、`retriggerDelay≈10` 帧稳定才允许）+ 方向确认（连续 3 帧同向）。映射：锁定后禁止重复 trigger；AI 框位移 <5% 不重设区域；同一目标两次触发至少间隔 0.5–1 s（待测 PTP 延迟后定）。
3. **分级丢失重锁 + 原因码**（借鉴，可直接实现）：检测丢失/低置信连续 M 帧 → ①原区域补一次 AF OneShot；②升区域（`1area`→`oval/fullarea` 或开 `aftracking`/`af_auto_target`）；③退回上次成功配置；每级设超时与退避，失败写原因码（仿 Ekos `AutofocusFailReason`/`doneReason`），避免「丢焦→连续拉风箱」。
4. **评分与搜索节奏**（部分可借）：不要自造爬山。用可观测代理分（Laplacian/Tenengrad 方差等）算置信度，只在失败时启动搜索；若未来能控焦点位置，按 libcamera 的 coarse→反向 coarse→fine→settle 节奏，停止条件用 Ekos `focusTolerance`/`backlash` 与 OughtaFocus 容差，单峰校验仿 OpenFlexure。
5. **预测只用于调度，不直驱镜头**（借鉴，代码自写）：对目标框中心/尺度做 `cv::KalmanFilter`（或 α-β 滤波），预测「何时会出焦/何时进入 AF 区域」，只用于**提前触发 AF 或决定保持锁定**；控制律用限幅 PI + 前馈 + 死区，明确不用 MPC（1 自由度、延迟主导、无模型）。ViSP 的 `vpKalmanFilter` 与 IBVS 思路可参考，但不必引入 GPL 依赖。
