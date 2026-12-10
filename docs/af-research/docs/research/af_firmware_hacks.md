# 破解/开源固件里的 AF 与追焦：能给 S5M2X 外挂方案什么启发

> 调研日期 2026-11-29。结论先行：**目前没有任何公开的 Sony/Canon/Nikon 追焦算法源码可抄**；Arcane Lantern 的 Sony AF 逆向还在进行中，Magic Lantern/CHDK 只有对焦驱动/陷阱对焦，没有主体跟踪算法。真正可复用的是"跟踪区/可靠性、AF 区域控制、对焦确认反馈"这些**行为契约**，以及"外部控制相机 AF"这条路线本身。

## 1. Arcane Lantern（Sony 破解固件）

| 项目 | 事实 |
|---|---|
| 性质 | 开源社区项目，扩展 Sony Alpha/FX 功能；GPL-3.0 仓库 |
| 已公开成果 | A7 IV 全画幅 Open Gate（3840×2560，5.7K 5760×3840）；多机型测试工具 |
| AF 目标 | 解除 Sony 对**第三方镜头 AF-C 15fps** 的限制 |
| AF 逆向状态 | 官方 README 明确"正在积极逆向镜头自动对焦算法"；**尚无公开 AF 算法/跟踪源码**，只有测试/补丁工具 |
| 方法线索 | 从镜头协议/AF 行为信号入手，用模拟器采集镜头在特定信号下的行为；属于**协议/固件行为逆向**，不是现成跟踪算法 |

**对我们的意义**：
- S5M2X 固件加密+签名，不能走"改固件"路线；但我们已经通过 USB PTP 拿到 **AF 点控制 + AF 触发 + AF 状态**，这等于在**外部**完成了"解除限制"的等效路径。
- Arcane Lantern 的方法论（采集协议行为、模拟信号、找限制点）可以借鉴到"继续挖 PTP/AF 协议"上，而不是等固件源码。

## 2. Canon：Magic Lantern / CHDK

| 项目 | 许可证 | AF 相关能力 | 是否有追焦算法 |
|---|---|---|---|
| Magic Lantern | GPLv3 | `lens_focus(steps, step, wait, extra_delay)`、`lens_focus_start/stop`；陷阱对焦（Trap Focus）、跟焦、对焦包围、峰值；论坛有 `PROP_LV_LENS` 对焦马达位置逆向讨论 | **没有**主体识别/跟踪；只驱动镜头/用 Canon 对焦确认 |
| CHDK | GPLv2 | `set_mf`/`set_focus`/`get_focus`、`set_aflock`、Lua 对焦包围/陷阱 | **没有**；脚本层可拼状态机 |

**可借鉴**：
- 对焦原语应把"走步 + 等待 + 稳定"封装在一起（ML 的 `lens_focus` 参数）；
- 用"对焦确认"事件/状态作为锁定条件（我们已有 `AFStatus=0x0000`）；
- 陷阱对焦/对焦包围的"目标区域 + 触发条件"思想，可用于我们的"框选目标 → 条件触发"逻辑。

## 3. Nikon Hacker

- 主要做码率/HDMI/录制时限/NEF 压缩等补丁，**没有公开 AF/追焦实现**；参考价值低。
- 结论：不要指望从 Nikon 开源补丁里抄跟踪算法。

## 4. Sony 专利里的"跟踪"概念（可借鉴，非代码）

- **US8433097B2**（Subject tracking device/method）：设定"跟踪区"（tracking zone），在区内做主体跟踪，并处理跟踪可靠性/区域更新。
- **US20240267618A1**（Subject tracking state/AF region setting）：检测主体 → 跟踪 → 根据跟踪状态设置/更新 AF 区域，包含"跟踪状态判断"和"AF 区域设置"步骤。

**可借鉴的设计语义**：
1. **跟踪区（ROI）**：不是全画面追，而是在主体附近维护一个 ROI，降低误锁/算力；
2. **跟踪可靠性**：跟踪分数/置信度低时不要强行切 AF 点，而是扩大 ROI/等待；
3. **AF 区域随跟踪状态更新**：检测/跟踪/AF 三者的状态机分开，不要用检测框直接逐帧驱动 AF；
4. **锁定优先于最近目标**：目标丢失时保持，不切到最近物体（我们已实现 Clear + 保持）。

## 5. 对 S5M2X 外挂方案的落地结论

| 目标 | 现实做法 |
|---|---|
| 加强"选谁" | 自己的检测器/ReID（YOLO/OSNet），不依赖相机原生主体识别 |
| 加强"跟得住" | 自己的跟踪器（ByteTrack/光流/模板）+ 预测；通过 `0x9416` 持续更新 AF 点 |
| 加强"合焦确认" | `0x9401` AFStatus/PD/AF 框反馈；OneShot + 合焦确认 |
| 加强"丢失重锁" | 外观/位置/运动门控 + 状态机；丢失时 Clear、保持最后位置 |
| 不能做的 | 改镜头马达速度、改固件 AF 算法、把 1080p>30p 的反差 AF 变回 PDAF |

**下一步（Mac 无人值守）**：
1. 用 `AFAreaParam` 不同模式测试"人脸附近能否绕过原生 Face AF、接受 AI 指点"；
2. 用非人脸目标做"AI 跟踪 → 连续 AF 点更新 → 周期 OneShot"闭环；
3. 实现预测/丢失重锁/防抽动状态机并长时间跑测；
4. 把上述行为固化成可复用 `FlowPtp` + 状态机模块（Mac 版），鸿蒙移植后续再做。

## 6. 参考链接

- Arcane Lantern GitHub：https://github.com/ArcaneLantern
- SonyAlphaRumors（Arcane Lantern AF 15fps 目标）：https://www.sonyalpharumors.com/arcane-lantern-aims-to-extend-open-gate-on-all-sony-alpha-and-fx-camera-and-to-remove-the-15fps-limit-on-third-party-lenses/
- 日文报道（AF 算法逆向进行中）：https://mirrorless-camera.info/rumor/sony-rumor/59212.html
- Magic Lantern：https://www.magiclantern.fm/ ；AF 论坛讨论：https://www.magiclantern.fm/forum/index.php?topic=23346.0
- CHDK：https://chdk.fandom.com/wiki/CHDK
- Nikon Hacker：https://nikonhacker.com/
- Sony 专利 US8433097B2：https://patents.google.com/patent/US8433097B2/en
- Sony 专利 US20240267618A1：https://patents.google.com/patent/US20240267618A1/en
