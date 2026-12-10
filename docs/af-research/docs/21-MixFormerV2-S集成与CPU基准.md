# MixFormerV2-S 集成与 CPU 基准

> 日期：2026-11-30  
> 目标：按用户要求，把 MixFormerV2-S 作为精度优先的可选跟踪器接入 Mac 主链路。

## 1. 模型来源

- 官方代码：https://github.com/MCG-NJU/MixFormerV2
- 论文：NeurIPS 2023，arXiv 2305.15896
- 权重：`mixformerv2_small.pth.tar`（66 MB）
- 官方权重镜像：NJU Box / Google Drive（README 提供）
- 已落地到：
  - `dist/lumix_mac/analysis/third_party/MixFormerV2/`
  - `dist/lumix_mac/analysis/out/mixformer/mixformerv2_small.pth.tar`

## 2. CPU 适配

官方代码写死 `.cuda()`，Mac 无 CUDA。包装层做了：

- `torch.Tensor.cuda = no-op`；
- `torch.nn.Module.cuda = no-op`；
- `torch.load(weights_only=False)`（可信官方权重）；
- CPU 推理；
- 输入/输出保持 `cv2.Tracker` 风格：`init(img, box)` / `update(img)`。

配置：

- `mixformer2_vit_online`
- `224_depth4_mlp1_score`
- search_area_scale=4.55
- online_size=1
- update_interval=1000（当前关闭在线模板更新以测速度；真机可调）

## 3. 基准结果（Mac CPU，舞蹈视频 856×480）

| 项目 | 结果 |
|---|---|
| 模型加载+构建 | 约 72 ms |
| 初始化 | 3.8 ms |
| 跟踪平均 | 23.1 ms |
| p95 | 24.6 ms |
| 等效 FPS | 约 43 |

对比 NanoTrack：

| 跟踪器 | 单帧 | 备注 |
|---|---|---|
| NanoTrack | 2.5–2.9 ms | 快、稳定，默认 |
| MixFormerV2-S | 23–27 ms | 精度优先，CPU 可用 |

## 4. 主程序接入

新增：

- `mixformer_tracker.py`：模型封装；
- `mac_web_select_af.py` 增加可选后端：

```bash
LUMIX_TRACKER=mixformer python mac_web_select_af.py --port 8765
```

默认：

```bash
python mac_web_select_af.py --port 8765   # NanoTrack
```

行为：

- `LUMIX_TRACKER=mixformer` 时通用物体优先 MixFormer；
- 初始化失败自动回退 NanoTrack/CSRT；
- 颜色路径仍走颜色跟踪；
- 保留模板/外观门控/ReID 重锁。

## 5. 已验证

- 导入主程序；
- `_new_tracker` 返回 `_MixFormerAdapter`；
- 舞蹈视频 5 帧连续跟踪，约 22–25 ms/帧；
- 语法/导入无错误。

## 6. 风险/未验证

- 在这段舞蹈视频上，MixFormerV2-S 个别帧框会覆盖两名舞者，精度表现不一定优于 NanoTrack；
- 需要真实相机/更多序列测试；
- 23ms/帧 + 检测/ReID 可能超过 30fps 预算；
- torch/timm 依赖较重；
- 暂未做 CoreML/ONNX 加速。

## 7. 建议

- 默认继续用 **NanoTrack**（2–3ms，稳定）；
- 需要更高精度时用 `LUMIX_TRACKER=mixformer` 对比；
- 相机回连后用同一目标、同一运动分别跑 NanoTrack/MixFormer，比较：
  - 框抖动；
  - 换目标次数；
  - 遮挡重锁；
  - AF 合焦时间；
- 如果 MixFormer 真机明显更稳，再考虑设为默认；否则保留可选。
