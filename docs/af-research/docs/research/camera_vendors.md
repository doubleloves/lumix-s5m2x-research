# 相机厂商 AF/追焦算法调研（供 S5M2X 外挂 AI 参考）

> 调研日期：2026-11-29 · 范围：Sony / Canon / Nikon / Fujifilm / Panasonic / OM System / Leica
> **证据分级**：`官`＝官方规格书、说明书、新闻稿、宣传页或官方技术文（参数可核对，但能力描述偏营销）；`实`＝第三方测评或用户复现（受固件/镜头/拍摄水平影响）；`推`＝专利或由行为反推，置信度低。厂商均不公开追踪/预测算法细节，涉算法处按推断处理。

## 一、横向对比

| 维度 | Sony | Canon | Nikon | Fujifilm | Panasonic S5M2X | OM System | Leica |
|---|---|---|---|---|---|---|---|
| AF 硬件 | 混合 PDAF+反差；α7R V 起有专用 AI 处理单元`官`[1][3] | Dual Pixel CMOS AF II：每像素双光电二极管，全画面相位差`官`[7] | 493 点 3D 追踪混合 AF`官`[10] | 混合 AF＋主体检测`官`[16] | 779 相位点＋315 反差区＋DFD`官`[19]`实`[23] | 1053 点全交叉四像素 PDAF`官`[26] | PDAF＋深度图＋反差`官`[29] |
| 识别类别 | 人、动物/鸟、昆虫、车/列车、飞机、自动`官`[1][2] | 人（瞳/脸/头/躯干）、犬猫鸟马、赛车/火车/飞机；可检头盔、驾驶舱`官`[6][7] | 9 类：人、犬猫、鸟、车、摩托、自行车、火车、飞机`官`[11] | 人、动物、鸟、汽车、摩托&自行车、飞机、火车，部分机型 AUTO`官`[16] | 人、动物、汽车、摩托、火车、飞机（固件补齐）`官`[19] | 赛车、摩托、飞机/直升机、火车、鸟、犬猫；II 代加人`官`[26][27] | 人、动物（部分模式标 beta）`官`[30] |
| 追踪/预测公开机制 | 识别驱动 Real-time Tracking，识别/跟踪分离；细节未公开`官`[1][3]；专利仅见相位差/目标跟踪通用方案`推`[5] | iTR AF X 深度学习检测＋Servo AF 用相位差距离信息预测运动；R3 口径 60 次 AF 计算/秒`官`[7] | 3D-tracking 结合深度学习主体检测，可跟踪迎面/远离目标`官`[10][13] | 检测＋跟踪锁（focus lever 启动）；AF-C 自定义可量化预测保持时长`官`[15] | DFD 即时估算全场距离＋相位差；内设 Moving Object Prediction`官`[19][21] | AI 检测＋C-AF/TR；检测强，跟踪算法未公开`推` | 深度图辅助对象检测；场景变化自动重新合焦`官`[29] |
| 选框/锁定交互 | 区域模式＋触控/摇杆选目标；Tracking 可绑键`官`[2][4] | 先放框“拾取”目标，检测后自动扩框；R5 II 眼控选目标`官`[6][8] | Auto-area/3D-tracking/主体检测菜单`官`[10][13] | 推 focus lever 锁目标；无锁时区域会跳向更近主体`官`[16] | Tracking/全区域/Zone/1-Area+/1-Area/点＋触摸选目标`官`[19] | 区域/单点/C-AF+TR＋检测目标菜单`官`[26] | 触控/摇杆选主体＋检测自动选`官`[29] |
| 丢失/遮挡行为 | Locked-on+Zone 不切遮挡物；目标重现后仍按原目标对焦（官方教程场景）`官`[4] | 部位检测可在姿态变化/局部遮挡下续跟；R5 II 称短暂被挡仍可追踪`官`[6][8] | 锁定参数分离“遮挡响应”与“主体运动特性”`官`[12] | 预测保持 0.4–1.3 s；ZONE AUTO 时“首个捕获目标继续捕获”`官`[15] | 官方不细述，由 AF 灵敏度/区域切换/移动预测三项表达`推` | 未公开，检测优先下的丢目标行为需实测`推` | 场景变化自动重对焦；遮挡细节未公开`推` |
| 可调参数 | AF Transition Speed 1–7；AF Subj. Shift Sens. 1–5（1=锁定）`官`[4] | Servo AF Case 1–4/A；Tracking Sensitivity、加减速跟踪；Tracking On/Off`官`[7] | Blocked shot AF response / Subject motion（锁定）`官`[12] | Tracking Sens 0–4、Speed Tracking（均速/加减速）、Zone Area；视频 AF 速度 ±5、保持特性`官`[15] | AF Sensitivity、AF Area Switching Sensitivity、Moving Object Prediction；视频另设 AF 驱动速度/追踪灵敏度`官`[19][20] | 检测目标、C-AF 锁定灵敏度（以菜单为准）`官`[26] | 检测目标、AF 区域/跟踪模式（公开细节少）`官`[29] |
| 已知短板 | 类别先验强，非类别目标的稳定追踪策略未公开；复杂场景可能锁错（社区经验，未证实）`推` | 同场多目标“不一定对到想对的那个”（官方承认）`官`[7]；R5 II 用户称追踪进步但合焦跟不上`实`[9] | 3D 框可能跳动/扩大，重新构图时失锁`实`[14] | 支持机型/固件分档，老机型仅人脸；第三方称对焦仍不及同级对手`实`[16][18] | 高帧率/HDMI 下识别受限`官`[19]；FF 1080p>30p 掉 PDAF（社区，不确定）[24]；追焦粘性弱于头部厂商`实`[25] | 识别类别窄、依赖专用模式；跟踪可靠性评价不一`实`[28] | 响应与跟踪口碑弱于日系旗舰；动物检测 beta`官`[30] |
| 对我们的启示 | 学“锁定＋重现保持”行为 | 学多部位/多特征抗遮挡 | 用锁定参数防跳框 | 学“预测保持窗口＋首目标优先” | 按模式探测 AF 能力 | 专用检测器＋小区域伺服 | 深度图可作距离先验对照 |

## 二、机制细节与不确定项

- **Sony**：AI 单元把主体识别从主图像链路卸载，官方主打“形态/姿势”识别；Transition Speed 与 Subj. Shift Sens. 把“对焦快慢”和“换目标难易”解耦，是最值得对标的两个语义。追踪/预测无公开文档，专利只能证明其有相位差对焦/目标跟踪的通用方案，不能证明量产实现`推`[4][5]。
- **Canon**：每像素可测相位差，Servo AF 用距离序列外推运动，官方口径“60 次 AF 计算/秒”；抗遮挡靠瞳/脸/头/躯干多部位轮换。官方也承认多目标时可能选错——这正是外挂 AI 的补位点`官`[7]。
- **Nikon**：3D-tracking 与深度学习主体检测结合，锁定拆成“遮挡响应（1–5）”与“主体运动特性（稳态/突变）”两维；但 3D 框会扩张/漂移，用户实测重新构图易丢（第三方观察）`实`[12][14]。
- **Fujifilm**：唯一在官方 FAQ 里量化“丢失保持”：Tracking Sensitivity 为 0 不预测，1/2/3/4 按最后信息续预测 0.4/0.7/1.0/1.3 s；ZONE AUTO 优先延续首目标。视频另有“保持特性（粘/快）”与 AF 速度 ±5，几乎可直接照搬为外挂的失锁状态机`官`[15][16][17]。
- **Panasonic**：前代 S1/S5 仅 DFD，S5M2X 才加入 PDAF 并与 DFD 并存（G9 II 官方口径：静态以 DFD 为主、AF-C 混合），主体检测随固件补齐；AF Sensitivity / Area Switching Sensitivity / Moving Object Prediction 三个“锁定旋钮”最易落地。官方限制：HFR>60p 无自动检测；HDMI/USB＋HFR>60p 时 Tracking 与自动检测均不可用`官`[19][22]。
- **OM System**：检测走“专用检测器”思路（赛车、鸟、火车等），四像素全交叉覆盖好；第三方多认可检测速度，但 C-AF+TR 可靠性评价不一：“检测到”≠“锁得住”`官``实`[26][28]。
- **Leica**：SL3 用 PDAF＋深度图＋反差三合一，深度图直接给出距离先验；动物检测部分模式仍标 beta，公开信息最少，只宜作“深度先验”参考`官`[29][30]。

## 三、横向观察（批判性）

1. **识别类别数最容易被营销放大**。决定“锁得牢、跟得快、丢后重锁”的是“检测→跟踪→预测→失锁保护”闭环的时序细节，而厂商只公开首尾两段。
2. **“锁定 vs 响应”每家都是可调旋钮**：Sony Subj. Shift Sens.、Canon Tracking Sensitivity、Nikon lock-on、Fuji Tracking Sensitivity、Panasonic AF 灵敏度/区域切换。可见“丢失后立即重锁且不抽动”是取舍策略，外挂可复刻。
3. **预测/保持窗口普遍是亚秒级**：Fuji 明确 0.4–1.3 s；Canon 用相位差距离序列外推；Panasonic 有 Moving Object Prediction。外挂预测窗不应显著超过 1 s，否则重锁会锁到旧位置。
4. **相机内环延迟远低于任何外挂链路**（Canon 官方 60 次 AF 计算/秒，识别与伺服同机身闭环）。外挂不应逐帧改写焦点，只能做“目标级指挥”。
5. **营销语要打折**：识别类别数、AF 点数、−EV 与实测命中率弱相关；官方自己也承认多目标会选错[7]、高帧率/外接输出会降级[19]。

## 四、对 S5M2X 外挂 AI 增强最有价值的 5 条结论

1. **双环架构，外挂只做外环**：内环用 S5M2X 的 AF-C（优先 Tracking 或 1-Area+ 小区域），外挂只输出“目标选择＋未来位置＋置信度”，命令频率 ≤10 Hz 并加死区/迟滞。逐帧插手必然抽动——内环是连续伺服，外挂延迟只会成为扰动源。
2. **先把相机“锁定旋钮”调成锁定优先**：AF Sensitivity 降低、Area Switching Sensitivity 降低、Moving Object Prediction 开启，视频再调追踪灵敏度/驱动速度。这是厂商同款策略的 LUMIX 实现，成本最低、见效最快。
3. **照抄 Fuji 的“预测保持窗口”做失锁状态机**：丢失后 0.5–1 s 不切换，用最后位置＋速度外推；重现时以“外观相似度＋位置连续性＋运动一致性”三条件重锁，避免最近目标优先（Nikon 3D 跳框教训[14]）。窗口上限参考 0.4–1.3 s[15]；Sony 官方亦演示“重现后仍为原目标”[4]。
4. **模式感知与降级策略**：先探测当前录制模式与输出通路——HFR>60p 无自动检测，HDMI/USB＋HFR>60p 连 Tracking/自动检测都不可用`官`[19]；社区称 FF 1080p>30p 掉 PDAF（不确定，必须本机复现）[24]。无 PDAF 时降低指令带宽、加平滑，不能沿用有相位差时的激进参数。
5. **先验证“写坐标”的控制通道，再谈闭环**：LUMIX 侧 AF 写能力多为模式/枚举（afmode、af_auto_target 等），能否实时写 AF 区域坐标决定架构。若只能选模式，最优解是“外挂选目标→相机 Tracking 自跟”，外挂只做重锁与丢失决策；坐标可写才考虑轨迹外推＋预测补偿。这里不确认，其他设计都是空中楼阁。

## 五、参考链接（访问日期 2026-11-29，标注类型）

**Sony**
1. [官方] α7CR 功能页（AI 单元、识别类别）：https://www.sony.com/en-tn/interchangeable-lens-cameras/products/ilce-7cr/feature2
2. [官方] α9 III 功能页（识别类别/自动）：https://www.sony.jp/ichigan/products/ILCE-9M3/feature_2.html
3. [官方] α7R V 新闻稿（Real-time Recognition AF/AI 单元）：https://www.sony.co.in/pressrelease?prName=sony-indias-new-alpha-7r-v-camera-delivers-a-new-high-resolution-imaging-experience-with-ai-based-autofocus
4. [官方教程] AF Transition Speed 与 AF Subj. Shift Sens.：https://support.d-imaging.sony.co.jp/support/tutorial/ilc/ilce-7c/en/18.php
5. [专利/推断] US20190268545A1（对焦控制，仅作机制旁证）：https://patentimages.storage.googleapis.com/c3/22/6a/6b6585abae36da/US20190268545A1.pdf

**Canon**
6. [官方说明书] EOS R5 II AF 指南「1-3 检测的被摄体」：https://cam.start.canon/ja/C017/guide/html/AF-01_Overview_0040.html
7. [官方技术宣传] Canon Asia《Unravelling the AF Features on the EOS R3》：https://snapshot.asia.canon/sg/en/article/unravelling-the-af-features-on-the-eos-r3
8. [官方] EOS R5 II 规格页（850 手动/1053 自动 AF 位置）：https://hk.canon/zh_HK/consumer/eos-r5-mark-ii/body/product?category=photography&subCategory=mirrorless-eos-r
9. [第三方实测] DPReview《More than once around the track with the EOS R5 II's autofocus》：https://www.dpreview.com/articles/9087144206/canon-eos-r5-ii-autofocus/

**Nikon**
10. [官方] Z 9 产品页（493 点、3D-tracking、AF 区域模式）：https://imaging.nikon.com/imaging/lineup/mirrorless/z_9/
11. [官方] 尼康中国 Z 9 规格页（9 类主体）：https://www.nikon.com.cn/sc_CN/product/mirrorless/z9?tab=spec
12. [官方技术文] NPS《Z 9 TIPS - Sports AF: Custom Settings》（lock-on 两参数）：https://nps.nikonimaging.com/technical_info/technical_solutions/z9_tips/sports_af_custom_settings/
13. [官方宣传] Nikon Asia《Z 9: Unstoppable》：https://www.nikon-asia.com/articles/learn-explore/nikon-z-9-unstoppable
14. [第三方/用户实测] DPReview 论坛 Z8 对焦讨论（3D 框跳/失锁）：https://www.dpreview.com/forums/threads/z8-focusing.4819492/

**Fujifilm**
15. [官方 FAQ] AF-C 自定义设置（预测保持 0.4–1.3 s、SET1–6）：https://digitalcamera-support-en.fujifilm.com/digitalcameraengpcdetail?aid=000008362&c=a052w00000797oQAAQ&wd=bird
16. [官方 FAQ] 视频主体检测/跟踪与机型固件对照：https://digitalcamera-support-en.fujifilm.com/digitalcameraengpcdetail?aid=000008433&wd=AF
17. [官方 FAQ·日文] AF-C 三要素与保持特性：https://digitalcamera-support-ja.fujifilm.com/digitalcamerapcdetail?aid=000004688
18. [第三方] PetaPixel X-H2S 评测汇总（“对焦仍不及同级对手”）：https://petapixel.com/pixelmeter/fujifilm-x-h2s/

**Panasonic**
19. [官方规格] DC-S5M2X Specifications（AF 类型/模式/自定义/高帧率限制注 *3）：https://www.panasonic.com/au/consumer/lumix-cameras-video-cameras/lumix-cameras/lumix-s-cameras/dc-s5m2xgn.specs.html
20. [官方说明书] DC-S5M2「AF カスタム設定（動画）」：https://eww.pavc.panasonic.co.jp/dscoi/DC-S5M2jp/html/DC-S5M2_DVQP2838_jpn/0080.html
21. [官方宣传] DC-S1 DFD 技术说明页：https://panasonic.jp/dc/products/DC-S1/feature/auto-focus.html
22. [官方宣传] LUMIX G9 II 混合 AF 说明（静态 DFD/AF-C 混合）：https://www.panasonic.com/uk/consumer/cameras-camcorders/lumix-expert-advice-learn/lumix-expert-advice/lumix-g9ll-af-system.html
23. [第三方] Engadget S5II 发布报道（779 相位点/315 反差区）：https://www.engadget.com/panasonic-launches-its-first-hybrid-autofocus-cameras-the-s-5-ii-and-s-5-i-ix-150053908.html
24. [第三方/用户实测] DPReview 论坛「S5II PDAF in video support?」（1080p 高帧率掉 PDAF 的社区报告）：https://www.dpreview.com/forums/threads/s5ii-pdaf-in-video-support.4766182/
25. [第三方/用户实测] DPReview 论坛「Some S5II first impressions」（追焦粘性劣于竞品）：https://www.dpreview.com/forums/post/68203974

**OM System**
26. [官方] OM-1 高速性能页（1053 点全交叉/AI 检测类别）：https://om-digitalsolutions.cn/product/dslr/om1/feature3.html
27. [官方] OM-1 Mark II 高速性能页（新增人物检测）：https://om-digitalsolutions.cn/product/dslr/om1mk2/feature3.html
28. [第三方实测] Amateur Photographer OM-1 评测：https://amateurphotographer.com/review/om-system-olympus-om-1-review/

**Leica**
29. [官方] Leica SL3 新闻稿（PDAF＋深度图＋反差的混合 AF）：https://leica-camera.com/es-ES/press/new-leica-sl3
30. [官方] Leica SL3 产品页（动物检测 beta 等）：https://pt.leica-camera.com/loja/leica-sl3/
