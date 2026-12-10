# Mac/手机 NPU 与目标识别/追焦算法研究

> 目标：让 AI 目标识别、重识别、跟踪更快；但相机 AF 机械延迟 200–300ms 仍是硬下限。

## 1. Mac 上能不能用 NPU？

**能，但必须走 Apple 的 Core ML / Vision 框架**：

- Mac M1 有 16 核 Apple Neural Engine（ANE）；
- Vision/Core ML 会自动把模型调度到 ANE/GPU/CPU；
- 不能从 OpenCV/NumPy 直接调用 ANE；需要 PyObjC/Swift/CoreML。

本机已安装 PyObjC（Vision/Quartz/CoreML）并实测：

| 能力 | API | 实测耗时（M1） | 用途 |
|---|---|---|---|
| 图像外观特征（768维） | `VNGenerateImageFeaturePrintRequest` | **~4.5ms/张** | ReID、目标重现匹配 |
| 注意力显著性候选框 | `VNGenerateAttentionBasedSaliencyImageRequest` | ~20ms | 丢失后候选区域 |
| 物体显著性候选框 | `VNGenerateObjectnessBasedSaliencyImageRequest` | ~99ms 首次 | 候选框（粗） |
| 物体识别（COCO类） | `VNRecognizeObjectsRequest` | ~2.1s 首次 | 不适合实时；可丢失后低频用 |
| 人脸/人体检测 | `VNDetectFaceRectanglesRequest` / `VNDetectHumanRectanglesRequest` | 快 | 人脸/人物优先 |
| 目标跟踪 | `VNTrackObjectRequest` | ~24ms/帧 | 实测合成序列会漂移，需验证 |

## 2. 实测特征相似度（重要）

用 640×360 画面里的目标块做 ReID：

- 同一目标（位移/缩放 0.8–1.3x）：余弦相似度 **0.73–1.0**
- 背景块：**0.61–0.69**

→ Apple 的 feature print 是**场景/外观级**，对背景也给出较高相似度，**单靠它阈值不够**；必须：
- 框紧目标；
- 结合颜色直方图/ORB/位置运动/多帧确认；
- 或换专门的**目标 ReID 模型**（OSNet/CLIP-ReID）转 Core ML。

## 3. 更强的目标识别/重锁算法

```
用户框选目标
  → 初始化外观模型：颜色直方图 + ORB + Vision feature print + 多模板
丢失
  → 候选生成：
      1) 多尺度模板匹配
      2) 目标颜色分割（绿/红/白等高饱和目标）
      3) Vision 显著性/物体候选
      4) 预测位置附近滑窗
  → 候选校验：
      feature print 余弦 + 颜色直方图 + ORB 匹配 + 尺寸/长宽比 + 运动预测
  → 连续 2–3 帧确认 → 重锁
  → 失败保持 LOST，不切到最近物体
```

其中：
- **颜色分割**对"绿色物体"这种目标最快、最稳；
- **ORB** 对纹理目标（盒子、屏幕、物体边缘）稳；
- **feature print** 用 NPU 做二次外观校验；
- 后续换 **OSNet/CLIP-ReID**（Core ML）做通用物体 ReID。

## 4. 追焦/合焦速度怎么提升

| 环节 | 延迟 | 优化 |
|---|---|---|
| AI 检测/跟踪 | 5–20ms | NPU、ROI 检测、隔帧检测 |
| AF 点命令链路 | ~36ms | 单请求在途、10Hz 节流 |
| 相机 AF 机械 | **200–300ms** | 无法大幅降低；只能预测/减少触发次数 |
| OneShot busy | 0–200ms | 0x2002 自动重试、1.5s 间隔 |
| 丢失重锁 | 0.3–2s | 颜色/ORB/特征多帧确认 |

**AI 再快也快不过相机 AF 机械**；重点是：
1. 目标选对、跟住；
2. AF 点提前量/触发时机；
3. 丢失后快速重锁，而不是反复空触发。

## 5. 手机 NPU

- **iPhone**：Core ML/Vision 同一套 API；可把 ReID/检测模型转 `.mlpackage` 走 ANE；
- **Android**：NNAPI/QNN/TFLite GPU delegate；
- **HarmonyOS**：HiAI/NNRT + MindSpore Lite；后续移植；
- 手机算力足够跑轻量 YOLO/OSNet，但相机 AF 延迟仍由相机决定。

## 6. 下一步（离线可做）

1. 把 feature print + 颜色分割 + ORB 集成到 Web 框选 UI（已部分完成）；
2. 用保存的图像/合成遮挡序列测 **重锁率/误锁率/耗时**；
3. 下载/转换 **OSNet x0.25** 或 **YOLO11n** 到 Core ML，测 ANE 推理；
4. 相机回连后，用真实遮挡/重现测重锁，再调阈值；
5. 不再指望 NPU 降低相机 AF 机械延迟。

