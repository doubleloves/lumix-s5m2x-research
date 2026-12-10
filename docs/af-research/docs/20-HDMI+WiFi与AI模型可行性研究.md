# HDMI + Wi-Fi 与 AI 模型可行性研究

> 日期：2026-11-30  
> 目标：在 S5M2X 上走「HDMI 高分辨率画面 + Wi-Fi touch AF + 相机原生 Tracking」路线，研究 AI 模型与工程可行性。  
> 结论先行：**HDMI + Wi-Fi 在官方文档层面可行；硬件上需要 HDMI 采集卡；AI 侧现有 NanoTrack/FastReID 够快，真正瓶颈是 Wi-Fi touch 延迟/可靠性和相机内部 AF，而不是模型速度。**

---

## 1. 官方事实：HDMI 与 Wi-Fi 的关系

S5M2X 官方 HDMI 输出设置说明：

> 当通过 HDMI 连接且 [信息显示] 设为 [ON]，然后尝试与智能手机进行 Wi-Fi 连接或进行连线拍摄时，存在以下限制：
> – 相机录制画面上不显示信息；
> – 输出到外部设备的录制画面上部分信息不显示。

来源：  
https://eww.pavc.panasonic.co.jp/dscoi/DC-S5M2X/html/DC-S5M2X_DVQP2992_eng/0103.html

这说明：

- **HDMI 输出与 Wi-Fi 连接可以同时存在**；
- 限制只是“信息显示”，不是禁止连接；
- 为了干净画面，把 HDMI `Info Display` 设为 OFF。

另一方面，官方「连线拍摄」说明：

> 使用 PC(Tether) 时，Wi-Fi 功能、蓝牙不可用；但 HDMI 输出仍可用。

所以三条路线要分清：

| 组合 | 可行 | 说明 |
|---|---|---|
| USB PC(Tether) + HDMI | ✅ | 官方允许 HDMI 输出；Wi-Fi 关闭 |
| USB PC(Tether) + Wi-Fi | ❌ | Wi-Fi 被禁用 |
| **HDMI + Wi-Fi** | ✅（官方信息显示限制） | 不插 USB Tether；Wi-Fi touch 可用 |

---

## 2. HDMI + Wi-Fi 工程链路

```
S5M2X HDMI 输出
  → HDMI 采集卡（UVC / Thunderbolt）
  → Mac：1080p60 / 4K30 帧
  → AI：NanoTrack + FastReID + 检测器
  → Wi-Fi cam.cgi：touch AF / afmode
  → 相机原生 Tracking/相位/DFD 自己跟
```

### 2.1 相机设置

- 录制模式：**4K30 全画幅** 或 **1080p30 全画幅**（有 PDAF）；要 60p 用 1080p60 APS-C；
- AF：AFC；AF 区域：Tracking；镜头 AF；
- HDMI：
  - Info Display = OFF（干净画面）；
  - 输出分辨率/帧率匹配采集卡；
- Wi-Fi：Remote Shooting & View，电脑连接相机 Wi-Fi 或同一网络；
- 不插 USB Tether（否则 Wi-Fi 关闭）。

### 2.2 采集卡

候选：

- **Elgato Cam Link 4K**：4K30 / 1080p60，USB，UVC，主打低延迟；
- **Blackmagic UltraStudio Recorder 3G**：Thunderbolt 3，1080p60，硬件处理；
- 其他 UVC 采集卡（注意 macOS 兼容、1080p60、UVC 免驱）。

需要实测：

- 1080p60 下端到端延迟；
- 色彩/曝光是否跟随相机；
- 长时间稳定性/发热；
- 是否支持 4K30 输入。

### 2.3 为什么不用 USB UVC

S5IIX 第三方评测明确不支持标准 UVC/UAC；S5M2X 同代不能假设有 UVC。  
所以高分辨率输入现实路径是 **HDMI 采集**，不是 USB webcam。

---

## 3. AI 模型研究

### 3.1 现有 Mac 实测

| 模型 | 耗时 | 用途 |
|---|---|---|
| **NanoTrack** | 2.5–2.9ms（856×480/1280×720） | 主 SOT，类无关，快 |
| MobileCLIP2-S0 | 33–42ms/裁剪 | 语义 ReID |
| **OSNet x0.25 IN** | 5.4ms/裁剪，AUC 0.923 | 快速 ReID |
| YOLO11n CoreML | ~11ms（640） | 检测/找回 |
| CSRT | 10–15ms | 旧基线，遮挡差 |

### 3.2 候选升级

| 模型 | 优势 | 代价 | 建议 |
|---|---|---|---|
| **MixFormerV2-S** | CPU 实时、精度高于轻量 SOT | 需模型转换/测试 | 精度优先的 SOT 升级 |
| **SAMURAI / EfficientTAM** | 零样本、遮挡强、mask 质量高 | Mac 上慢：SAMURAI raw 1.35FPS；EfficientTAM@512 MPS ~15FPS | 只做初始化/丢失重分割 |
| **CoTracker3** | 任意点/遮挡点跟踪 | GPU 建议 | Logo/关键点辅助 |
| **DINOv3 ViT-B/16** | 强语义/密集特征 | CoreML FP16 约 82ms | 只做丢失 ReID |
| **GroundingDINO/OWLv2** | 开放词表 | 太重 | 离线/不做实时 |

### 3.3 建议架构

```
每帧（30Hz）：
  NanoTrack（主跟踪） + 轻量外观门控

5–10Hz：
  YOLO11n 检测（丢失找回/类别先验）

丢失时：
  FastReID(OSNet) 快速校验
  → 歧义才 MobileCLIP
  → EfficientTAM/SAM2 分割（可选，低频）

HDMI 高分辨率：
  检测/分割用 ROI 放大；不必整帧 4K 跑模型
```

关键：**HDMI 提供更高分辨率输入，但模型仍按 640/960 ROI 跑，不要整帧 4K 推理。**

---

## 4. HDMI + Wi-Fi 的 AF 协同

### 4.1 能做

```
HDMI：目标框/跟踪（高分辨率）
Wi-Fi：afmode=aftracking + touch(x,y)
相机：原生 Tracking + 相位/DFD
```

- AI 只在初始化、丢失、偏差大时 tap；
- 相机内部高频跟踪；
- 不需要 USB PTP，不占用 Tether。

### 4.2 不能做

- 读不到 PTP AFInfo/AF 框；
- 读不到相位差；
- Wi-Fi touch 延迟高，不适合 30Hz 连续点流；
- 只能靠 HDMI 画面/相机屏幕判断 AF 状态。

### 4.3 控制策略

```
NATIVE_TRACK：
  初始 tap 一次
  每 0.5–1s 检查 AI 框与“上次 tap 点”的偏差
  偏差 > 阈值 或 目标丢失后重现 → 再 tap
  不做连续点流
```

如果 Wi-Fi touch 只支持 tap、不支持 `touchaf_chg_pos`，这个策略仍然可用。

---

## 5. 可行性判断

### 5.1 技术可行性：高

- 官方文档支持 HDMI + Wi-Fi 并存；
- HDMI 采集卡是成熟产品；
- Wi-Fi touch 协议已在开源 LUMIX 项目/模拟器验证；
- AI 模型速度足够（NanoTrack 2–3ms）；
- 相机原生 Tracking 是内部闭环，正是我们想要的。

### 5.2 主要风险

1. **Wi-Fi touch 真机是否触发 AF**（未验证）；
2. Wi-Fi HTTP 延迟/稳定性；
3. HDMI 采集卡延迟/兼容；
4. 相机电池/发热（Wi-Fi + HDMI + 录制）；
5. 无 AFInfo 反馈，纠偏只能靠画面；
6. 相机菜单/固件对 HDMI+Wi-Fi 的限制细节。

### 5.3 需要的最小硬件

- HDMI 采集卡（1080p60 即可）；
- HDMI 线（Type A）；
- 相机三脚架/固定；
- 可选：假电池/供电。

---

## 6. 实验计划（有采集卡后）

1. 相机 HDMI 接采集卡，Mac 识别 UVC；
2. 相机开 Wi-Fi 遥控，Mac 连相机 Wi-Fi；
3. 确认 HDMI 画面 + Wi-Fi `touch_type` 同时可用；
4. 设置 `afmode=aftracking`；
5. Wi-Fi tap 目标，观察相机屏幕 AF 框；
6. 移动目标，看相机原生 Tracking 是否咬住；
7. AI 只做低频 tap，测合焦/抽动；
8. 对比 USB PTP 路线。

如果没有采集卡：

- 只能继续 USB PTP 路线；
- 或先验证 Wi-Fi touch 本身（USB 不插，用相机屏幕观察）。

---

## 7. 结论

- **HDMI + Wi-Fi 是可行的**，而且是目前最接近索尼“相机自己跟”的架构；
- 它需要 HDMI 采集卡，不是纯软件能完成；
- AI 模型不是瓶颈：NanoTrack + FastReID 已经够快；
- 真正要验证的是 **Wi-Fi touch 是否可靠触发相机 AF/Tracking**，以及采集卡延迟；
- 如果这条路线跑通，外部 AI 就从“高频点流外挂”变成“选目标 + 低频种点 + 相机原生跟踪”。

> 建议下一步：确认是否有 HDMI 采集卡；有则按第 6 节实验，没有则继续 USB PTP 并优先解决“识别后合焦慢”。
