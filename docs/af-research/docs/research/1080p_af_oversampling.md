# 1080p 反差 AF / 超采样 / 视频追焦 / 固件路线（调研笔记）

> 结论先行：
> 1. S5M2X 的 **1080p 全画幅 50/60/100/120p 没有 PDAF**，只剩 DFD/反差；**1080p 全画幅 ≤30p 有 PDAF**；**APS-C 1080p ≤60p 有 PDAF**。
> 2. 1080p **全画幅 25/30p 很可能是超采样**；1080p 全画幅 50/60p 以及 100/120p **不是超采样**（line-skip/binning）。想要"超采样 1080p60"，机内做不到；用 **4K/6K 拍完再降采样**，或 **APS-C 1080p60**（有超采样+PDAF，但 1.5x 裁切）。
> 3. 固件侧：S5M2 没有公开自定义固件；LumX 项目已从软件转向硬件飞线，风险高；S5M2X 官方固件也没有补 1080p60 PDAF。**外部 PTP/AI 控制是更现实、低风险的增强路线。**

## 1. 1080p AF 与超采样真相表

数据来源：DPReview 用户实测汇总、Optyczne.pl 的 S5 II 视频测试（传感器读出时间/超采样判断）、Panasonic 官方规格、中文论坛 S9 对比。

| 模式 | 传感器读出时间 | 是否超采样 | PDAF |
|---|---|---|---|
| FHD 全画幅 24/25/30p | 20.4ms | **很可能是** | **有** |
| FHD 全画幅 50/60p | 9.8ms | **否**（line-skip/binning） | **无（DFD/反差）** |
| FHD 全画幅 100/120p | 5.1ms | 否 | **无** |
| FHD APS-C 24/25/50/60p | 13.0–13.1ms | **是** | **有（直到 60p）** |
| FHD APS-C 100/120p | 5.0ms | 否 | **无** |
| FHD Pixel:Pixel（1:1，3.12x crop） | 6.2–6.3ms | 否（1:1 裁切） | 待实测 |
| 4K/6K 全部模式 | 13–22ms | 4K 全画幅 25/30p 等为是 | **有** |

关键引用：
- DPReview 讨论："all 4K/6K modes use PDAF. In 1080p FF above 30p you lose PDAF (50p, 60p, 100p, 120p) — APS-C crop PDAF up until 60p; 100/120p remains contrast only."
  https://www.dpreview.com/forums/threads/s5ii-pdaf-in-video-support.4766182/
- Optyczne.pl：FHD 全画幅 25p 很可能是 oversampled；50p 画质变差；100/150p 更差；APS-C 25/50p 是 oversampled；并给出读出时间表。
  https://www.optyczne.pl/70.4-Inne_testy-Panasonic_Lumix_S5_II_-_test_trybu_filmowego_Jako%c5%9b%c4%87_obrazu.html
- Panasonic S5M2X 规格（FHD 120p/60p 等；AF 类型 Phase Detection + Contrast）：
  https://www.panasonic.com/uk/consumer/cameras-camcorders/lumix-mirrorless-cameras/lumix-s-full-frame-cameras/dc-s5m2x.specs.html

## 2. "超采样 1080p" 能做到什么程度

| 目标 | 可行方案 | 代价 |
|---|---|---|
| 1080p **30p 全画幅**、超采样+PDAF | 机内 FHD 25/30p 全画幅（已验证画质最好） | 只有 24/25/30p |
| 1080p **60p**、超采样+PDAF | **机内 FHD 60p APS-C**（1.5x 裁切）；或 4K60 APS-C 拍后降采样 | 裁切；4K60 全画幅本身也是 APS-C |
| 1080p **60p 全画幅**、超采样 | **机内做不到**；用 6K/5.9K/4K30 全画幅拍后降采样只能 30p；4K60 是 APS-C | 无全画幅 60p 超采样 |
| 1080p **120p**、超采样 | **机内做不到**；4K60 APS-C 拍后做 50% 慢放，不是真 120p | 慢动作/裁切 |
| 最佳 1080p 画质（非实时） | **6K/5.9K 30p 全画幅 → 后期降采样 1080p**；或 4K30 全画幅 → 1080p | 存储/后期 |
| 外录 1080p | HDMI 4K 输出 → 外录/硬件降采样到 1080p | 需要采集卡/录机 |

**注意：**
- "Live Cropping"（5.9K→4K/FHD）是**裁切**不是超采样；
- 1080p 全画幅 50/60p、100/120p 画质下降（读出时间骤降到 5–10ms）与 line-skip/binning 一致；
- S9 的 1080p60 对焦比 S5II 好（有说法是 S9 的 PDAF 点/固件不同），但 **S5II 不太可能靠固件补 1080p60 PDAF**——中文论坛转述"定制时就没埋"。
  https://forum.xitek.com/thread-1989583-1-1.html

## 3. 视频追焦的可选方案（按优先级）

1. **改拍摄模式（最有效）**
   - 需要 1080p60：用 **APS-C 1080p60**（超采样 + PDAF，1.5x crop）；
   - 需要全画幅 1080p：尽量用 **≤30p**（超采样 + PDAF）；
   - 需要高画质 60p：4K60 APS-C 拍后降 1080p；
   - 需要 120p：接受反差 AF，或用 4K60 拍后慢放。
2. **外部 AI 指点 + PTP 控制（我们已打通）**
   - 适用于相机原生主体识别不靠谱/自定义目标；
   - 1080p 反差模式仍可指点，但 AF 机械/DFD 速度受限；用 1-Area/小 AF 框 + 连续点更新 + 合焦确认，减少抽动。
3. **HDMI 高分辨率 AI 输入（推荐升级）**
   - Flow USB 直播只有 640×432；HDMI 输出 1080p/4K 给采集卡，AI 检测/跟踪精度大幅提高；
   - PTP 仍走 USB 控制 AF 点；AI 计算在 Mac/手机；
   - 需要 HDMI 采集卡（Elgato/Blackmagic）和低延迟管线。
4. **相机原生 AF 设置优化**
   - AF 灵敏度 / AF 区域切换灵敏度 / 运动物体预测；
   - 1-Area / 1-Area+ / Pinpoint；Focus Limiter；AF-ON；
   - 高帧率 >60p 时 Tracking/自动识别会被禁用（官方规格注），需要外部 AI 接管"选谁"。
5. **固件/破解（不推荐作为主线）**
   - 见下节；风险高、不可控。

## 4. 固件 / 破解 / 侧载现状

### 4.1 LumX 项目（松下固件逆向）

- 初代 S5：通过较弱的 **LAMX-SYNC** 协议解锁过 200Mbps 片门全开等隐藏格式；
- 二代 S5M2/S1R2：不再支持 LAMX-SYNC，改走官方 **LAMX-LAB** 蓝牙链路；
- 软件层现状：UPD 容器分析完成，但多数组件缺少完整 RAM 转储无法解出明文；**配置写入只能控制固件原有参数**，新视频格式限制很死；
- 下一步是拆机飞线读 eMMC/SPI Flash，风险高（短路/锁芯片），只适合研究，不适合生产。
- 来源：https://kongchang.com/articles/song-xia-xiang-ji-gu-jian-ni-xiang-ruan-jian-ceng-shou-zu-zhuan-xiang-ying-jian

**对我们**：S5M2X 固件签名/加密，侧载/自定义固件路线短期不可行；**外部 PTP/AI 控制是低风险、可交付的增强方式**。

### 4.2 官方固件有没有可能补 1080p PDAF？

- S5II 固件 3.2 / S5IIX 2.2 主要增加飞机/火车识别等，没有 1080p60 PDAF 的官方说明；
- S9 的 1080p60 表现更好，但 S5II 架构/读出模式不同，社区判断 S5II 不会补；
- 可以持续关注固件发布说明，但不能作为方案前提。

### 4.3 侧载

- 松下相机没有开放 App 运行环境；固件更新包有签名校验；
- 不能像手机一样侧载增加功能；
- 可行的"外挂功能"都在外部设备（Mac/手机/录机）上，通过 PTP/USB/HDMI/蓝牙控制。

## 5. PTP 深挖发现（可继续挖的相机基础功能）

从 LUMIX Tether 的 `libLmxptpif.dylib` 反汇编出：

| 功能 | 属性/接口 |
|---|---|
| AF 模式 | `0x02000071` |
| AF 区域 | `0x02000072` |
| Quick AF | `0x02000073` |
| AF Area Custom | `0x02000074` |
| AF 框组 | `0x020001D0` |
| OnePoint Face Size | `0x020001D8`（Tether 有 Set_OnePoint_Face_Size） |
| CMulti / Pinpoint / Tracking / Small AF 框 | AF Frame 组内对应属性 |
| SetRecInfo | `0x9403` + 厂商自定义数据结构（不是简单标准属性写） |

**潜在优化**：
- 写 `0x020001D8` 缩小 OnePoint 面部框，提升小目标/人脸对焦精度；
- 写 `0x02000073/74` 调整 QuickAF/AF Area Custom；
- 读 AFInfo 的 `PDAF`/`PDAFFrame` 标签判断当前模式是否 PDAF，做自适应策略；
- 继续逆向 Tether 的 `RecInfo` 属性，实现在 PTP 里切换 Image Area/Rec Quality（自动化测试不同 1080p 模式）。

## 6. 下一步实验清单（相机充电回来后）

1. **模式对照**：FHD30 FF / FHD60 FF / FHD60 APS-C / 4K30 FF / 4K60 APS-C，逐个读 `PDAF`/`PDAFFrame` 标签 + 测 AI 指点合焦时间/抽动；
2. **AF 属性写**：0x02000073/74、0x020001D8，验证 AF 框尺寸/行为变化；
3. **1080p60 反差优化**：1-Area/小框 + 连续点更新 + OneShot vs AF-C，测合焦/丢失/抽动；
4. **超采样对比**：6K30/4K30/4K60APS-C/FHD30/FHD60/FHD120 短片，后期降 1080p 比细节/噪声；
5. **HDMI 采集方案**：调研低延迟采集卡，把 AI 输入从 640×432 提升到 1080p/4K；
6. **固件监控**：关注 S5M2X 新固件说明；不进行硬件飞线破解。
