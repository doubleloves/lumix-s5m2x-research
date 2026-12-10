# 跟踪 / 重识别 / 运动预测算法与手机端工程选型（task-4）

> 2026-11-29 · 服务于「S5M2X 外挂 AI 对焦增强」报告的算法选型篇。
> **证据分级**：`论`＝论文/官方文档原始数字；`仓`＝代码仓库或工程实现；`估`＝工程推断，未实测，需本机验证。
> MOT17 指标统一取 test 集；标 `*` 的是 StrongSORT 论文复现值，只用于相对排序，不等价于我们的实拍场景。
> 相机侧约束：WiFi `cam.cgi` 已打通，`afmode`/`af_auto_target` 等可写；但「AF 区域坐标能否实时写入」尚未验证（PTP 的 AFArea 组目前只读到枚举）——本文算法假设该通道存在，第十节给出验证优先项。

## 一、需求约束与关键假设

1. 单目标为主（用户框选），要「锁得住、跟得快、丢了立刻回、不来回抽」。本质是**外环目标指挥**，不是替代相机内环 AF 伺服。
2. 手机只能看相机直播（编码+传输+解码），控制走 HTTP `cam.cgi`。两条链路延迟不同且抖动，**闭环必须带预测**；命令频率受 HTTP RTT 限制，按 10–15 Hz 设计（`估`）。
3. 读不到相机真实对焦状态（`LumixGetAFInfo` 未验证），只能开环下达 ROI，并用画面清晰度做代理反馈。
4. 建议 SLA：重锁 p90 < 300 ms；ROI 抖动（中心方向反转）< 1 次/s；清晰度相对峰值 > 90%；丢失 > 2 s 的片段占比 < 5%。

## 二、检测器选型

检测负责「全局重捕获 + 类别/尺寸先验」，是重锁的地基。手机端首选仍是 YOLO 小模型：YOLOv8n 37.3 mAP / 3.2M 参数 / 8.7 GFLOPs，CPU ONNX 80.4 ms（`论`[19]）；YOLO11n 39.5 mAP、参数降到 2.6M / 6.5 GFLOPs，CPU 56.1 ms（`论`[20]）；YOLOv10-N 38.5 AP、2.3M / 6.7 GFLOPs，且 **NMS-free**，T4 TensorRT 1.84 ms（`论`[21]）。三者中 YOLO11n 是「精度/端侧成本」最平衡的默认值；YOLOv10-N 的卖点是省掉 NMS（手机 CPU 上 NMS 常占 2–5 ms，`估`）。

RT-DETR 是另一条线：R18 版 46.5 AP / 217 FPS（T4, TensorRT FP16），R50 版 53.1 AP / 108 FPS，均无需 NMS（`论`[22]）。精度明显高于 YOLO-n，但 Transformer 算子在手机 NPU 上的覆盖与量化支持差，**建议作为升级项而非首发**。DINO（R50 51.3 AP）与开放词表家族（Grounding DINO 零样本 COCO 52.5 AP、YOLO-World 在 LVIS 上 35.4 AP / V100 52 FPS，`论`[23][24][25]）适合「不限定类别」的探索，模型与算力都远超 30 fps 预算，只能当离线教师或升级路径。小目标方面：640 输入下远距离目标容易丢，实用手段是 **ROI 二次检测**（裁上一帧目标区放大到 640 再检）与 SAHI 切片（`论`[26]）；整帧 960/1280 只在「目标小且稳定」时启用。

**表 1 检测器对比（`论`；T4/CPU 数字与手机 NPU 不可直接换算）**

| 模型 | COCO mAP | 参数/FLOPs | 官方速度 | NMS | 手机端判断 |
|---|---|---|---|---|---|
| YOLOv8n | 37.3 | 3.2M / 8.7G | CPU 80.4 ms | 需要 | 成熟，边缘首选之一 |
| YOLO11n | 39.5 | 2.6M / 6.5G | CPU 56.1 ms | 需要 | **最小栈默认** |
| YOLOv10-N | 38.5 | 2.3M / 6.7G | T4 1.84 ms | 无 | 省 NMS，次选 |
| RT-DETR-R18 | 46.5 | — | T4 217 FPS | 无 | 精度高，NPU 适配待验证 |
| RT-DETR-R50 | 53.1 | — | T4 108 FPS | 无 | 升级项，端侧不现实 |
| Grounding DINO | 52.5（零样本） | 大 | GPU 级 | 无 | 开放词表，仅离线 |
| YOLO-World-S | 35.4（LVIS 零样本） | 中 | V100 52 FPS | 无 | 开放词表升级项 |

## 三、多目标跟踪（MOT）vs 单目标跟踪（SOT）

MOT 走「检测→关联」：SORT 用卡尔曼+IoU+匈牙利，143 FPS 但遮挡下 ID 乱跳（MOT17 test HOTA 34.0 / IDF1 39.8 / MOTA 43.1，`论`[1]）；DeepSORT 加 ReID 外观（61.2* / 74.5* / 78.0*，`论`[2]）；ByteTrack 用**两阶段关联**（高分框先关联、低分框补关联），把遮挡目标的低分检测救回来，63.1 / 77.3 / 80.3，30 FPS V100（`论`[3]）；BoT-SORT 再加相机运动补偿（GMC）与 ReID，65.0 / 80.2 / 80.5（`论`[4]）；OC-SORT 用观测中心虚拟轨迹修遮挡期卡尔曼误差，61.7* / 76.2* / 76.0*，CPU 700+ FPS（`论`[5]）；StrongSORT 用 BoT/EMA/NSA-KF 堆到 63.5 / 78.5 / 78.3，++ 版加离线插值 GSI 后 64.4 / 79.5 / 79.6（`论`[6]）——**GSI 是离线后处理，不能用于实时**，选型时要排除。

手机端最划算的是 **ByteTrack 思路**：纯运动关联、极轻、对低分遮挡框友好；OC-SORT 的观测中心补偿几乎零成本，可作遮挡增强；BoT-SORT/StrongSORT 的 GMC+ReID 在 30 fps 下代价偏高，但 **EMA 特征更新**与 **NSA 卡尔曼噪声自适应**两个思想值得抄。

SOT 是另一条线：SiamFC/SiamRPN/DaSiamRPN/SiamRPN++ 类无关、只需用户初始框、延迟低（`论`[7][8][9][10]），天然契合「框选一个物体」的交互；但它们是**局部搜索**，目标出画/长时间遮挡后没有全局重检测，会漂到干扰物上。OSTrack（VOT2020 EAO 0.518，ViT-B 主干）、MixFormer、STARK 把精度推到 SOTA（`论`[11][12][13]），但 ViT 在手机 30 fps 下不现实。手机可用的是 **NanoTrack（2.2 MB，VOT2018 EAO 0.311，M1 CPU >120 FPS，附 ncnn Android demo，`仓`[14]）** 与 LightTrack（7.7 MB，EAO 0.418，`仓`[15]）。

**结论：不要二选一，做混合**——检测（10–15 Hz，全局重捕获）+ MOT 关联（每帧，轻量）保底，SOT/光流做帧间补位与快速运动平滑，ReID 负责「同一物体回来」的身份判定。既避免 SOT 长期漂移，也避免高频检测的电量/延迟代价（`估`）。

**表 2 MOT17 test 对比（HOTA / IDF1 / MOTA，`论`）**

| 方法 | 核心机制 | HOTA | IDF1 | MOTA | 遮挡/丢失重锁表现 | 手机端判断 |
|---|---|---|---|---|---|---|
| SORT [1] | KF+IoU+匈牙利 | 34.0 | 39.8 | 43.1 | 短时遮挡可用，丢失即新 ID | 极轻，不适合独立用 |
| DeepSORT [2] | +ReID 级联 | 61.2* | 74.5* | 78.0* | 中长遮挡靠外观，级联救回 | ReID 开销中 |
| ByteTrack [3] | 两阶段关联 | 63.1 | 77.3 | 80.3 | 低分框挽回遮挡，ID 保持好 | **首选基线** |
| BoT-SORT [4] | +GMC+ReID | 65.0 | 80.2 | 80.5 | 运动+外观双保险，综合最佳 | 重，GMC 可借鉴 |
| OC-SORT [5] | 观测中心补偿 | 61.7* | 76.2* | 76.0* | 非线性/遮挡后恢复强 | **轻量遮挡增强** |
| StrongSORT [6] | BoT/EMA/NSA-KF | 63.5 | 78.5 | 78.3 | ID 稳定但 7.5 FPS | 偏重，思想可抄 |
| StrongSORT++ [6] | +AFLink+GSI | 64.4 | 79.5 | 79.6 | 离线插值补漏 | GSI 离线，不可在线 |

## 四、重识别：丢掉之后「回来立即重锁」

重锁的本质是**在候选池里认出「就是它」**，而不是「最像的目标」。OSNet 是端侧首选：x1.0 仅 2.2M 参数 / 978.9M mult-adds，Market1501 R1 94.8 / mAP 84.9；x0.5 0.6M，93.4 / 82.6；x0.25 仅 0.2M / 82.3M mult-adds，仍有 92.2 / 77.8（`论`[16]）。工程实测里 x0.25 输入 256×128 输出 512 维、模型约 1.4 MB，与 YOLO11n+DeepSORT 全链路在 Android 上可跑（`仓`[44]）。FastReID 是训练/部署工具箱（MobileNetV2/ResNet50 基线，支持 ONNX/TensorRT 导出，`仓`[17]），Torchreid 长于训练评测（`仓`[18]）——建议用 FastReID/Torchreid 训练，OSNet 结构部署。

工程做法（`估`，但每条都有可验证的思想来源）：
1. **目标 gallery**：初始化取 3–5 个高置信模板（不同姿态/光照），之后 EMA 更新（α 0.05–0.1），只在 LOCKED 且检测分高时更新，防漂移污染。
2. **相似度门控**：top1 余弦 > τ_hi（建议 0.6 起调）且 top1−top2 margin > 0.1 才接受；阈值按场景标定，不迷信论文值。
3. **时空门控**：与卡尔曼预测位置距离 < 2–3σ、框尺寸比 0.7–1.4、时间衰减 λ^Δt（λ≈0.98/帧），联合打分再排序。
4. **连续确认**：连续 2–3 帧且运动方向一致才 RELOCK，否则继续 LOST——这是「不抽动」的关键闸门。
5. **不做「最近目标优先」**：遮挡物离得更近时宁可保持 LOST，也不换目标。

**表 3 ReID 候选（Market1501，`论`[16]；部署信息 [17][18][44]）**

| 模型 | 参数 | Mult-Adds | R1 / mAP | 手机端 |
|---|---|---|---|---|
| OSNet x0.25 | 0.2M | 82.3M | 92.2 / 77.8 | **最小栈默认** |
| OSNet x0.5 | 0.6M | 272.9M | 93.4 / 82.6 | 升级项 |
| OSNet x1.0 | 2.2M | 978.9M | 94.8 / 84.9 | 旗舰 NPU 可考虑 |
| FastReID | 中 | 中 | 工具箱 | 训练+导出 |
| Torchreid | — | — | 工具箱 | 训练/评测 |

## 五、运动预测与延迟补偿

短时遮挡用**卡尔曼滤波**足够（CV 模型：位置+速度；CA 模型补加速度），<1 ms，是 ByteTrack/OC-SORT 的标配（`论`[1][5][39]）。非线性或相机自身运动（手持、摇镜）时用 UKF（`论`[40]）或 BoT-SORT 式 GMC 单应性补偿（`论`[4]）；粒子滤波能表达多峰不确定性，但 30 fps 手机端收益/代价不划算，暂不采用（`论`[41]）。轨迹预测（社交力/Transformer）在单目标场景没有明显优势，不作为 MVP。

**延迟补偿是生死点**：目标位置要预测到 `t_now + τ`（τ = 直播编码传输 + 解码 + 推理 + HTTP 控制 RTT，可能 150–400 ms，必须实测）。做法：KF 按 τ 外推；τ 大时对速度限幅、加阻尼，避免目标转向时过冲；置信度低/遮挡时**不放大外推**，只增大重锁搜索半径。预测只用于「AF 前馈 + 门控」，不直接硬切目标（`估`）。

## 六、控制与防抽动：状态机 + 死区/迟滞

核心原则：**外环低带宽、内环高带宽**。相机 AF 是连续伺服，外挂只在目标级给「位置 + 置信度 + 锁定意图」，绝不逐帧改写焦点（厂商的「锁定旋钮」本质也是这个思路，见 task-1 笔记）。防抽动拆四层：(1) 状态机最短驻留；(2) 双阈值迟滞；(3) 死区 + One Euro 滤波（速度自适应低通，`论`[38]）；(4) 命令节流与最小更新间隔。另可参考 libcamera 的 AF 控制器：PDAF/CDAF 切换与丢失处理都靠迟滞避免「nuisance scans」（`仓`[37]）。

**状态机文字版**

```
[每帧] 检测(10–15Hz)/SOT补帧 → 关联 → 状态机 → 预测外推 → 死区+滤波 → 命令节流(10–15Hz) → AF
  SEARCH ──用户框选/自动候选──> CANDIDATE ──连续2帧≥τ_enter──> LOCKED
  LOCKED ──连续N帧低分/被挡──> OCCLUDED ──超max_age──> LOST
  OCCLUDED ──目标恢复且外观一致──> LOCKED
  LOST ──检测候选+ReID通过门控──> REACQUIRE ──连续2帧一致──> RELOCK → LOCKED
  LOST：保持最后位置与 AF 锁定，不重搜、不切目标；遮挡物/相似目标一律拒绝
```

**伪代码（单目标版，`估`）**

```python
S = SEARCH; last = None; gallery = []; miss = 0
while frame := read_live_view():
    t = now()
    roi_pred = kf.predict(to=t + tau_control)          # 延迟补偿外推
    if S in (LOCKED, OCCLUDED, REACQUIRE) and t - t_det > 1/12:
        dets = detector(frame, roi_hint=roi_pred)      # ROI 二次检测可选
        best = associate(dets, roi_pred, kf)           # IoU+中心距+尺寸
        t_det = t
    score = best.conf if best else 0
    app = reid(best.crop) if best else None
    sim, margin = match_gallery(app, gallery) if app else (0, 0)

    # ---- 状态迁移：双阈值迟滞 + 最短驻留 + 连续确认 ----
    if S == SEARCH and best and score >= CONFIRM:
        S, cand_n = CANDIDATE, 1
    elif S == CANDIDATE:
        cand_n = cand_n + 1 if best and same_target(best, last) else 0
        if cand_n >= 2: S, dwell = LOCKED, t
        elif cand_n == 0: S = SEARCH
    elif S == LOCKED:
        miss = miss + 1 if (best is None or score < KEEP_CONS) else 0
        if miss >= N_MISS: S = OCCLUDED
    elif S == OCCLUDED:
        if best and sim >= TAU_HI and margin >= MARGIN: S, miss = LOCKED, 0
        elif t - dwell > MAX_AGE: S = LOST
    elif S == LOST:
        if best and sim >= TAU_HI and margin >= MARGIN and in_gate(best, roi_pred):
            S, re_n = REACQUIRE, 1
    elif S == REACQUIRE:
        re_n = re_n + 1 if (best and sim >= TAU_HI and same_motion(kf, best)) else 0
        if re_n >= 2: S, dwell = LOCKED, t
        elif re_n == 0: S = LOST

    # ---- 输出：死区 + 迟滞 + 节流；LOST 时只保持 ----
    if S in (LOCKED, OCCLUDED, REACQUIRE) and best and focus_ok(frame):
        cx, cy = best.center
        w = clamp(1.4 * best.w, W_MIN, 0.25 * frame.w)   # AF 区域自适应
        if dist((cx, cy), last_cmd) > DEADBAND * frame.w or t - t_cmd > 1/15:
            p = one_euro_filter(cx, cy, t)
            send_af_area(map_to_camera(p, w))            # 归一化坐标映射（待验证）
            last_cmd, t_cmd = p, t
    else:
        hold_af(last_cmd)                                # LOST：保持最后位置+AF锁定
    if S == LOCKED and score > UPDATE_CONF and sim >= TAU_HI:
        gallery.update_ema(app)                          # 只在高置信时更新外观
```

参数起点（需按实拍标定）：`CONFIRM`/`KEEP_CONS` 双阈值 0.45/0.20；`N_MISS`=3–5 帧；`MAX_AGE`=15–30 帧（0.5–1 s，参考 Fuji 的预测保持窗口 0.4–1.3 s，见 task-1 笔记）；死区 1.5% 画幅宽；命令 10–15 Hz；ROI 尺寸 1.4×框、最小 40 px、最大 25% 画幅；LOCKED 最短驻留 300 ms。**丢失时不要触发重新对焦/OneShot，也不要让 AF 区域跳到遮挡物上**——这是厂商「锁定优先」策略的翻版。

## 七、部署、量化与 HarmonyOS NPU

**表 4 部署框架对比（`仓`）**

| 框架 | HarmonyOS 支持 | 加速 | 适合 | 风险 |
|---|---|---|---|---|
| LiteRT/TFLite [30] | 非官方（Android 生态为主） | GPU/NNAPI | 快速原型 | 移植与算子 |
| NCNN [31] | **官方发布 HarmonyOS 预编译库（含 Vulkan）** | NEON/Vulkan | CNN 推理 | 无 NPU 后端 |
| MNN [32] | **有 project/harmony 构建** | CPU/GPU/NPU | YOLO/OSNet | NPU 设备差异需验证 |
| ONNX Runtime [33] | 需 NDK 自编译 | CPU/GPU | 通用模型 | 包体大 |
| MindSpore Lite [34] | 官方端侧框架 | CPU/NPU（经 NNRt） | HarmonyOS 首选 | 模型转换/算子 |
| NNRt / CANN Kit [35][36] | 系统内置 | NPU | 加速后端 | 量化/算子覆盖 |

HarmonyOS 侧统一走 ArkTS/NAPI 调 native 推理库。路线：PyTorch → ONNX →（MNN 或 NCNN）先跑 CPU/Vulkan 版本；NPU 版走 MindSpore Lite + NNRt（用 `HMS_HiAI_GetVersion` 探测 NPU 能力）。量化用 INT8 PTQ（校准集 500–1000 帧、覆盖本项目场景，`论`[29]），per-channel；检测头/DFL 保持 FP16 或 FP32 防掉点；NMS 若保留就放 CPU 小算子（单目标可只取 top-k）；避免动态 shape。**发布前必须验证 NPU 算子覆盖与回退**，否则 30 fps 预算会被 CPU 回退吃掉（`估`）。

## 八、指标与自建评测

MOT 通用指标：MOTA = 1 − (FN+FP+IDSW)/GT，衡量检测/关联综合错误；IDF1 = 2·IDTP/(2·IDTP+IDFP+IDFN)，衡量 ID 保持；HOTA = √(DetA·AssA)，在多个 IoU 阈值上积分，兼顾检测与关联（`论`[27][28]），实现可直接用 TrackEval [27]。但 MOT17 是行人数据集，**只用于选型相对排序，不等于实拍效果**。

本项目更该自建指标：**重锁时间**（目标重现→RELOCK 的帧数/毫秒，p50/p90）、**误锁率**（锁到非目标的比例）、**丢失率**（LOST > 2 s 的片段占比）、**抖动率**（ROI 中心每秒方向反转次数、位置标准差）、**跟焦误差**（ROI 内 Tenengrad/Laplacian 清晰度相对峰值；若能读到 AFInfo 则用对焦距离误差）、**命令频率/端到端延迟**。评测集建议自录 15–20 段：遮挡、出画、相似干扰、快速运动、暗光/低对比、小目标。

## 九、推荐栈与手机端 30 fps 预算

**最小可用栈（MVP，手机实时）**：YOLO11n-INT8@640 检测（10–15 Hz）+ ByteTrack 轻量关联（KF+两阶段，每帧）+ OSNet-x0.25 gallery 重锁 + 迟滞状态机/死区/One Euro + 命令节流 10–15 Hz；部署 MNN 或 NCNN（CPU/Vulkan），NPU 版用 MindSpore Lite+NNRt。相机侧：关掉原生主体追踪，固定 `1area`/小区域模式，由外挂输出目标位置（AF 坐标写入待验证；若不能写坐标，退化为「外挂只做丢失/重锁决策 + 让相机 Tracking 自跟」，见 task-1 结论 5）。

**升级栈**：YOLOv10-S/YOLO11s 或 RT-DETR-R18（NMS-free，取决于 NPU 支持）→ OC-SORT（非线性/遮挡增强）或 BoT-SORT（GMC，手持/摇镜）→ 借鉴 StrongSORT 的 EMA+NSA-KF → OSNet-x0.5/x1.0 或 FastReID → NanoTrack 补帧/OSTrack 蒸馏 → IMM/UKF + 轨迹预测 → YOLO-World/开放词表（任意目标）→ SAHI/ROI 二次检测（小目标）。

**表 5 30 fps 预算（33.3 ms/帧，`估`，以中端 HarmonyOS 手机为基准）**

| 阶段 | 频率 | 预算 | 说明 |
|---|---|---|---|
| 直播解码（硬解） | 30 fps | 2–4 ms | 相机→手机链路延迟单列 |
| 预处理（resize/letterbox） | 30 fps | 1–2 ms | GPU/NEON |
| 检测 YOLO11n-INT8@640 | 10–15 Hz | 8–12 ms（均摊 4–6） | NPU；CPU 会到 30–60 ms |
| 关联 + KF（ByteTrack 式） | 30 fps | < 1 ms | 纯 CPU |
| SOT 补帧（NanoTrack-256） | 30 fps | 3–5 ms | 可选，替代部分检测帧 |
| ReID OSNet-x0.25 | 每 5 帧 / 丢失时每帧 | 1–2 ms（均摊 <1） | NPU/CPU |
| 状态机/死区/滤波/命令 | 30 fps | < 1 ms | 控制逻辑 |
| **合计** | | **13–20 ms** | 留 ≥13 ms 余量给编码抖动与链路 |

若检测每帧都跑（12 ms）+ 其他 5–6 ms ≈ 18 ms，也在 33 ms 内；但 NPU 与 GPU/CPU 要错峰，避免同帧排队。实测顺序：先测解码+控制链路延迟 τ，再用 τ 标定预测外推与命令频率。

## 十、风险与优先验证实验

1. **AF 区域坐标写入通道**（决定架构，最高优先级；报告 11 只确认了模式类设置可写）。
2. 端到端延迟 τ（直播链路 + HTTP RTT）实测，标定预测窗与命令频率。
3. NPU 的 INT8 算子覆盖与实测帧率（YOLO11n / OSNet），确认是否需回退 CPU。
4. 暗光/小目标下的检测退化路径（ROI 二次检测、增益/对比度预增强）。
5. 外挂命令与相机原生 Tracking 的冲突/互斥行为（切换模式时的抖动）。

## 十一、参考链接（访问日期 2026-11-29）

**跟踪**
1. SORT — https://arxiv.org/abs/1602.00763
2. DeepSORT — https://arxiv.org/abs/1703.07402
3. ByteTrack — https://arxiv.org/abs/2110.06864 ; https://github.com/ifzhang/ByteTrack
4. BoT-SORT — https://arxiv.org/abs/2206.14651 ; https://github.com/NirAharon/BoT-SORT
5. OC-SORT — https://arxiv.org/abs/2203.14360 ; https://github.com/noahcao/OC_SORT
6. StrongSORT — https://arxiv.org/abs/2202.13514 ; https://github.com/dyhBUPT/StrongSORT
7. SiamFC — https://arxiv.org/abs/1606.09549
8. SiamRPN (CVPR 2018) — https://openaccess.thecvf.com/content_cvpr_2018/html/Li_High_Performance_Visual_CVPR_2018_paper.html
9. DaSiamRPN — https://arxiv.org/abs/1808.06048
10. SiamRPN++ — https://arxiv.org/abs/1812.11703
11. OSTrack — https://arxiv.org/abs/2203.11991
12. MixFormer — https://arxiv.org/abs/2203.11082
13. STARK — https://arxiv.org/abs/2103.17154
14. NanoTrack — https://github.com/HonglinChu/NanoTrack
15. LightTrack — https://github.com/researchmm/LightTrack
16. OSNet — https://arxiv.org/abs/1905.00953
17. FastReID — https://arxiv.org/abs/2006.02631 ; https://github.com/JDAI-CV/fast-reid
18. Torchreid — https://github.com/KaiyangZhou/deep-person-reid

**检测与评测**
19. YOLOv8 — https://docs.ultralytics.com/models/yolov8/
20. YOLO11 — https://docs.ultralytics.com/models/yolo11/
21. YOLOv10 — https://arxiv.org/abs/2405.14458 ; https://github.com/THU-MIG/yolov10
22. RT-DETR — https://arxiv.org/abs/2304.08069 ; https://github.com/lyuwenyu/RT-DETR
23. DINO — https://arxiv.org/abs/2203.03605
24. Grounding DINO — https://arxiv.org/abs/2303.05499
25. YOLO-World — https://arxiv.org/abs/2401.17270
26. SAHI — https://arxiv.org/abs/2202.06934
27. HOTA — https://arxiv.org/abs/2009.07736 ; TrackEval: https://github.com/JonathonLuiten/TrackEval
28. IDF1 — https://arxiv.org/abs/1609.01775
29. 量化白皮书 — https://arxiv.org/abs/2106.08295

**部署与控制**
30. LiteRT (TFLite) — https://github.com/google-ai-edge/LiteRT
31. NCNN（含 HarmonyOS 预编译库）— https://github.com/Tencent/ncnn ; releases: https://github.com/Tencent/ncnn/releases
32. MNN（project/harmony）— https://github.com/alibaba/MNN
33. ONNX Runtime — https://onnxruntime.ai/
34. MindSpore Lite — https://www.mindspore.cn/lite/docs/zh-CN/master/index.html
35. HarmonyOS NNRt Kit — https://developer.huawei.com/consumer/en/doc/harmonyos-guides/neural-network-runtime-guidelines
36. HarmonyOS CANN Kit / NPU 能力探测 — https://device.harmonyos.com/cn/docs/apiref/harmonyos-guides/cannkit-issupported
37. libcamera RPi AF 控制器（PDAF/CDAF 迟滞）— https://github.com/raspberrypi/libcamera/blob/main/src/ipa/rpi/controller/rpi/af.h
38. One Euro Filter — https://doi.org/10.1145/2207676.2208639
39. Kalman 1960 — https://doi.org/10.1115/1.3662552
40. UKF — https://doi.org/10.1117/12.280797
41. 粒子滤波教程 — https://doi.org/10.1109/78.978374
42. BoxMOT（统一跟踪器库）— https://github.com/mikel-brostrom/boxmot
43. Ultralytics Track/Export 文档 — https://docs.ultralytics.com/modes/track/ ; https://docs.ultralytics.com/modes/export/
44. LiteRT 移动端 YOLO11n+OSNet+DeepSORT 示例 — https://github.com/john-rocky/litert-models
