# 手机厂商 AF / 追焦 / 主体锁定调研

> 为"鸿蒙手机框选目标 → 端侧 AI 跟踪 → 外挂驱动 LUMIX S5M2X 原生 AF"找可抄的工程做法。调研日期 2026-11-29；引用编号见文末，证据分级见 §3。

## 0. 结论先行

手机厂追焦 = **主体检测 + 单目标跟踪 + 外观重识别（ReID）+ 对焦决策状态机** 四件事：手机只决定"选谁、在哪"，合焦执行仍交给 PDAF/双像素与 ISP/NPU。最值得借鉴的不是模型结构，而是 **锁定语义、丢失重锁时间窗、防抽动迟滞、预测提前量**。

## 1. 逐家要点

### Apple（Cinematic mode / 主体跟踪）
硬件：iPhone 11 起广角宣称"100% Focus Pixels"，第三方分析认为等价于双像素 PDAF[1]，Pro 机型另有 LiDAR 辅助测距。算法：Cinematic mode 用双摄视差图 + ML 检测人物/宠物，按 group ID（脸/头/躯干）跨帧关联，输出"base 自动决策 + 用户 weak/strong 决策"的脚本[2][3]。交互：黄实线=strong 锁定、黄虚线=weak、白框=仅检测；点灰框切焦、再点锁定、长按固定焦平面[4][5]。API 有 `setCinematicVideoTrackingFocus(detectedObjectID/point)`、`setCinematicVideoFixedFocus`，`focusMode` 取 none/weak/strong[6][7]。丢失：strong"保持到该检测轨迹结束"，结束后回落 base 自动决策[2]。可借鉴：决策分层 + 分组 ID + "像跟焦员一样提前开始移焦"（WWDC23 原话）[2]。（Photonic Engine 属成像管线，见 §3。）

### Google Pixel
硬件：多区域 LDAF 激光对焦 + Dual/Quad PD + 光谱与闪烁传感器 + OIS[8]，Tensor TPU 跑端侧 ML。算法：Pixel 3 起用 ML 从双像素视差估深度（人像虚化）[9]；Motion Mode 端侧识别主体与运动区域，主体保清晰、背景加动态模糊[10][11]。锁定：以点按对焦 + AF/AE 锁定为主，缺少公开的持续主体锁定文档。可借鉴：Android Camera2 的 AF 语义可当协议参考——`CONTROL_AF_REGIONS` 用归一化坐标（-1000~1000）表达加权区域、`CONTROL_AF_MODE_CONTINUOUS_VIDEO` 表达视频连续 AF[12]，是"手机框→相机 AF 区域"映射的现成规范。

### Samsung
硬件：ISOCELL GN2/GNK 的 Dual Pixel Pro，每像素两光电二极管、上下+左右四向相位差，运动物体也能快速合焦[13]。算法/锁定：相机设置里的 Tracking auto-focus 跟踪选中主体，主体或相机移动都保持对焦，官方手册还列出"主体过大/过小"等失效条件[14]；Director's View 录制中选主体持续跟踪、可切镜头[15][16]。丢失：跟丢后回落默认 AF（推断）。2026 年 My FanCam 用端侧三步 AI 分析记忆每人位置与外观特征，多人并行、可秒级切主角[17]。可借鉴：外观记忆与多目标并行；把失效条件写进文档。

### 华为
硬件：P40 系列 1/1.28" RYYB 50MP + 全像素八核对焦，主打暗光快速对焦，配 XD Fusion[18]。算法：AI 跟拍在录像中锁定目标后自动变焦让目标保持画面中心，支持人/猫/狗、同屏最多 3 个候选，点选锁定、显示追踪框、可切主体[19]；人眼追焦（nova7 起，媒体）把对焦点锁在眼球[20]。丢失：手机端未公开；系统级"鸿蒙智能追焦"（HarmonyOS 6/7）由手机实时识别人脸、控制大疆/影石云台平滑旋转，覆盖多拍摄模式[21]。可借鉴：**识别在手机、执行在外设**与本项目同构；品类白名单（人/猫/狗、≤3）控性能与成功率。

### 小米（CyberFocus 万物追焦）
硬件：小米 12 系列起用 CyberFocus，配双像素类传感器与 NPU[22]。算法：官方称把 CyberDog 主人追踪系统移植到手机，含高精度人体/宠物检测、人体 ReID、物体特征自学习、锁定对象自动判定、出镜召回五项，覆盖人眼/人脸/人体/运动追焦，海外名 Xiaomi ProFocus[22][23][24]。丢失：出镜召回——遮挡或镜头移动丢失后持续搜寻，3 秒内回到画面仍能重新找到并续跟[23]。可借鉴：**丢失后限时搜索 + ReID 重认领**最接近"丢失重锁"需求；"特征自学习"意味着在线更新模板，而非只守初始框。

### OPPO
硬件：常规 PDAF + OIS，未见专用追焦硬件宣传。算法：Reno5 Pro+ 的"视频锁定追焦"实时检测人脸/人体/宠物/花朵，自动优先追焦，记忆物体特征点实时锁焦，并用 AI 运动趋势预测提前追焦[25]；Find X8 主打"无影抓拍"（按快门自动多帧抓拍）[26]。丢失：官方未给明确丢失/重锁规则。可借鉴：预测式追焦与"抓拍优先"的取舍；含宠物/花说明检测要覆盖非人目标；证据偏宣传稿。

### vivo
硬件：官方规格强调 85mm 长焦"60 fps AF Tracking"，脚注明确**仅 Snapshot 模式**支持、实际帧率随光照变化[27]；V29 页强调 AF 自动追焦、面部表情锁定[28]。算法：媒体提 AI 运动轨迹预测、影像芯片实时计算，但无官方细节（存疑）。可借鉴：高帧率追焦限定在特定模式、按场景分级给算力；追焦与表情识别耦合。

### 荣耀（Honor）
专利信息量最大：
- **CN118509697A**（2023 申请）：注册人脸（相册常拍前 5 人）→ 主角追焦框；多人按人脸占比选主角、非主角异色框；人脸占比低于阈值切人体框，恢复后**不切回**，避免框来回跳[29]；录制中目标丢失则追焦框消失、改对实际人脸对焦，**30 秒内**恢复则继续主角追焦[29]；用户点选可覆盖注册人脸优先级，长按空白区可锁 AF/AE[29]。
- **CN117714857B**（2023 申请、2024 授权）：某帧人脸检测失败时，若对焦框状态"稳定"，就沿用历史稳定框继续对焦，减少检测抖动导致的焦点乱跳[30]；CN117356103A 同属提高对焦画面稳定性[31]。
- 产品侧 Robot Phone 的 AI 运镜有主角跟随/双击跟随/预构图跟随（九宫格构图点），锁定并保持构图[32]。
可借鉴：这是"锁定/丢失/重锁/防抽动"最完整的公开蓝本。

## 2. 对比表

| 厂商 | 对焦硬件 | 算法 / 追踪 | 锁定行为 | 丢失行为 | 可借鉴点 |
|---|---|---|---|---|---|
| Apple | 双像素 PDAF + LiDAR | 视差 + ML 检测，group ID 关联 | strong 保持到轨迹结束；点按再点锁定 | 轨迹结束回落 base 自动决策 | 决策分层、分组跟踪、提前移焦 |
| Google | 多区 LDAF + Dual/Quad PD + OIS | ML 双像素深度；Motion Mode 主体保焦 | 点按对焦 + AF/AE 锁定 | 未见持续重锁公开资料 | Camera2 AF 区域归一化语义 |
| Samsung | Dual Pixel Pro ± 激光 | Tracking AF、Director's View、My FanCam ReID | 跟踪移动主体 | 跟丢回落默认（推断）；过大/过小失效 | 外观记忆 + 多目标并行 |
| 华为 | 全像素八核 PDAF + XD Fusion | AI 跟拍（人/猫/狗≤3，自动变焦居中）、人眼追焦 | 锁定后持续跟随、可切主体 | 手机端未公开；云台方案持续跟随 | 识别在手机、执行在外设 |
| 小米 | CyberFocus + 双像素类 | 检测 + ReID + 特征自学习 + 出镜召回 | 主动锁焦 + 特征记忆 | 3 秒内回画面可续跟 | 限时搜索 + ReID 重认领 |
| OPPO | PDAF + OIS | 视频锁定追焦（人/宠物/花）+ 运动预测 | 特征点记忆实时锁焦 | 未公开 | 预测式追焦；多类别检测 |
| vivo | 长焦 60fps AF Tracking（仅抓拍）+ OIS | AI 自动追焦、表情锁定；运动预测（存疑） | AF 自动追焦 | 未公开，仅模式限制 | 追焦帧率/模式分级 |
| 荣耀 | 常规 PDAF（无专用硬件） | 注册人脸主角追焦、优先级判定、历史稳定框 | 点选优先、主角框常驻 | 30s 内恢复续跟；人↔人体框迟滞 | 锁定/重锁/防抽动蓝本 |

## 3. 宣传 vs 证据

- **强（官方技术文档/API/专利）**：Apple WWDC 与 AVFoundation 文档、华为支持文档与 Camera Kit 文档、Samsung 用户手册/Newsroom、荣耀专利、小米官方产品页、vivo 规格页脚注、Google 规格页。
- **中（发布会/媒体转述官方）**：OPPO"AI 运动趋势预测"、华为"人眼追焦"、小米"3 秒出镜召回"。
- **弱/存疑**：vivo"追焦成功率 92.3%"一类问答站数字，疑为生成内容；各家"AI 预测轨迹"均无公开可复现指标。
- 专利只证明"方案存在"，不代表量产机行为一致；"AI"多半是 NPU 跑检测/分割，不等于轨迹预测。Photonic Engine、XD Fusion、vivo VS1+ 属成像/画质管线，别当追焦算法。

## 4. 适合鸿蒙手机端移植的 5 条设计建议

1. **三级流水线**：检测（人脸/人/宠物，Core Vision Kit 或轻量模型）+ 单目标跟踪（相关滤波/轻量 Transformer）+ ReID；NPU 上跑，30fps 输出 `(id, box, score, ts)`，推理与 UI 线程分离（TaskPool/Worker）。
2. **状态机与锁定语义**：DETECTED（灰虚线）→ LOCKED（黄实线）→ LOST（保留位置 + 匀速预测）→ SEARCH（全屏检测 + ReID）→ REACQUIRE；丢失窗口分级：快速运动 1–3s（小米），注册/主角 10–30s（荣耀）；用户点选优先级最高。
3. **防抽动三件套**：死区（位置变化 <2–3% 画面宽不更新）+ 迟滞（目标/框类型切换设单向阈值，参考荣耀历史稳定框与人↔人体框不来回切）+ 指令限速（速度/加速度/频率上限）。抖动多来自逐帧重算，"少发、慢变、可预测"比更准的模型更有效[30][33]。
4. **映射与延迟补偿**：手机归一化框 → 相机 AF 区域/主体（项目已实测 LUMIX Wi-Fi 可写 `afmode`/`af_auto_target`/`af_auto_parts`）；先测 USB PTP 与 Wi-Fi 的 RTT，按半程 RTT 用 Kalman/匀速模型补偿；预测不可信或超时就停发（宁停勿抖）；相机原生主体检测兜底，手机只决定"选谁"。
5. **鸿蒙工程与可视化**：Camera Kit 预览 + ImageReceiver/PixelMap 取帧；MindSpore Lite/Neural Network Runtime/CANN Kit 走 NPU；USB Manager Kit（PTP bulk）或 Socket/RCP 连相机；`backgroundTaskManager` 长时任务 + 前台服务防断链；UI 用灰/黄/红三态框与"锁定/丢失/重锁"提示（可直接抄 Apple 的视觉语言）；记录 RTT、框跳变、重锁次数做回归。HarmonyOS 6 的"手机识别→云台执行"[21]与 Camera Kit `setFocusMode`/`setFocusPoint`[34] 的公开边界可作系统能力参照。

## 5. 参考链接

1. DPReview：iPhone 11 发布（100% focus pixels 解读）, https://www.dpreview.com/news/8211993333/apple-debuts-iphone-11-and-iphone-11-pro-with-ultra-wide-camera/
2. Apple WWDC23 10137：Support Cinematic mode videos in your app, https://developer.apple.com/videos/play/wwdc2023/10137/
3. Apple WWDC25 319：Capture cinematic video in your app, https://developer.apple.com/videos/play/wwdc2025/319/
4. Apple 支持：录制电影效果模式视频, https://support.apple.com/zh-cn/guide/iphone/ipha0706e2bc/ios
5. Apple Developer：CinematicVideoFocusMode, https://developer.apple.com/documentation/avfoundation/avcapturedevice/cinematicvideofocusmode
6. Apple Developer：setCinematicVideoTrackingFocus, https://developer.apple.com/documentation/avfoundation/avcapturedevice/setcinematicvideotrackingfocus(at:focusmode:)
7. Apple Developer：isCinematicVideoCaptureSupported, https://developer.apple.com/documentation/avfoundation/avcapturedeviceinput/iscinematicvideocapturesupported
8. Google Pixel 硬件技术规格（多区 LDAF、Dual PD）, https://support.google.com/pixelphone/answer/7158570
9. Google Research（中译）：用 ML 改进 Pixel 4 人像模式, https://cloud.tencent.com/developer/article/1588175
10. Android Police：Pixel 6 Motion Mode, https://www.androidpolice.com/motion-mode-on-the-pixel-6-speed/
11. XDA：Pixel 6 Motion Mode, https://www.xda-developers.com/google-pixel-6-motion-mode/
12. Android Developers：Camera2 CaptureRequest（AF 区域/模式）, https://developer.android.com/reference/android/hardware/camera2/CaptureRequest
13. Samsung Semiconductor：ISOCELL GNK（Dual Pixel Pro）, https://semiconductor.samsung.com/image-sensor/mobile-image-sensor/isocell-gnk/
14. Samsung Galaxy S24 用户手册：Tracking auto focus, https://www.manualslib.com/manual/4272421/Samsung-Galaxy-S24-Enterprise-Edition.html?page=83
15. Samsung 用户手册：Director's View, https://downloadcenter.samsung.com/content/UM/202312/20231228111126142/SM-F721B_F711B_UM_Open_UU_Rum_Rev.1.0_231211.pdf
16. Android Police：Galaxy S11 相机拆解（Director's View）, https://www.androidpolice.com/2020/01/02/apk-teardown-reveals-galaxy-s11-camera-features-super-fast-charging-for-fold-2/
17. Samsung Newsroom：My FanCam 专访, https://news.samsung.com/br/samsung-newsroom-entrevista-as-pessoas-por-tras-das-inovacoes-de-camera-do-galaxy-z-fold8-%e2%91%a0-como-o-recurso-my-fancam-mantem-o-foco-nas-pessoas-favoritas
18. IT之家：华为 P40 全像素八核对焦, https://www.ithome.com/0/479/777.htm
19. 华为支持：用 AI 跟拍追踪拍摄目标, https://consumer.huawei.com/hk/support/content/zh-hk15769117/
20. IT168：nova7 人眼追焦, https://mobile.it168.com/a2020/0421/6181/000006181933.shtml
21. 华为支持：鸿蒙智能追焦, https://consumer.huawei.com/cn/support/content/zh-cn16071109/
22. 小米官网：Xiaomi 12（CyberFocus 万物追焦）, https://www.mi.com/mi12
23. 小米官方发文（转述）：CyberFocus 技术详解（出镜找回 3 秒）, https://zhuanlan.zhihu.com/p/455588513
24. IT之家：曾学忠谈小米 12 万物追焦, https://www.ithome.com/0/597/792.htm
25. 中国新闻网（OPPO 发布稿）：Reno5 Pro+ 视频锁定追焦, http://www.chinanews.com.cn/business/2020/12-24/9370349.shtml
26. OPPO 官网：Find X8（无影抓拍）, https://www.oppo.com/cn/smartphones/series-find-x/find-x8/
27. vivo 官网：X300 Ultra 规格（60 fps AF Tracking 脚注）, https://www.vivo.com/en/products/x300-ultra
28. vivo 官网：V29（AF 自动追焦）, https://www.vivo.com/tw/products/v29
29. 荣耀专利 CN118509697A：一种拍摄方法和电子设备, https://zhuanli.tianyancha.com/b3f62ca24a07a658a138db0b4eeb6140
30. 荣耀专利 CN117714857B：对焦方法及电子设备, https://m.tianyancha.com/zhuanli/66208fccee753611c0e6e6f1ac738b07
31. 荣耀专利 CN117356103A：对焦方法及电子设备, https://patentimages.storage.googleapis.com/20/6c/67/5e109c8029e9cd/CN117356103A.pdf
32. 荣耀支持：主角跟随/双击跟随/预构图跟随, https://iknow-dl.service.hihonor.com/ctkbfm/applet/simulator/zh-cn15906103/index.html
33. 自动对焦死区专利（稳定/响应权衡）, https://patents.google.com/patent/JPS59228209A/en
34. 华为开发者文档：Camera Kit 对焦（ArkTS）, https://developer.huawei.com/consumer/cn/doc/harmonyOS-guides/camera-focus
