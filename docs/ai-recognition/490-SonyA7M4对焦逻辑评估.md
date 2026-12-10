# 490 · Sony A7M4 交付包里有没有对焦逻辑？能学什么？

> 对象：`analysis\462-SonyA7M4_交付包`（6 文件 / 39.36 MB）+ `462-data`（明文/证据）
> 方法：只读静态；TAR/模块目录/字符串/反汇编证据核对
> 证据分级：◆ 直证｜◇ 推断｜○ 未验证
> 日期：2026-12-08

> **⚠ 勘误（2026-12-08 20:55，sonyaf1 复算后）**：`AF1.bin` **不是 AutoFocus**，是**地区/语言组后缀**（AF1/E38/J1/KR2/…/ALLLANG）；名字表是 **112 条**（不是 348），其中 `sa_face_enc32` 实为 `sa_fec_enc32`（FEC 前向纠错，与人脸无关）。**本文件只有模块名/路径表，没有 payload、没有代码、没有 AF 参数**；真正的 `sa_*.bin` 应在 rootfs `/usr/sabin/`，**不在 462 包内**。下文 §2 的"8 个 AF 模块"是**文件名清单**，不能当算法；§3–§4 的 CP/appFw/RTOS 证据仍有效。以 `sections/11c-sony-af1.md` 为准。

---

## 0. 一页纸

**有，而且不是"营销层"，是能落到结构/参数/低层命令的原料：**

| 证据 | 是什么 | 能学到 |
|---|---|---|
| **AF1.bin**（2,369,436 B） | **地区/语言组 bank**；112 个名字；**无 payload/代码/AF 参数** | 只能给 AF 内核清单/加载路径，给不了算法 |
| **CPAPP-B.BIN** | CP 协处理器 ARM 代码；AF/镜头相关反汇编、5 个 focus 注入点 | 镜头状态解码、AF 驱动、focus 注入 |
| **appFw.so 扫描** | `pdaf` 68、`subject_recog` 120、`tracking` 36/34、`af_menu` 80、`af_lens_param` 60 条 | PDAF 状态/ID、按被摄体类型的跟踪参数、AF 区转换 |
| **RTOS 扫描** | `af_drive` 32、`af_track` 43、`af_face_eye` 80、`af_animal` 40、`af_defocus` 39 条 | AF 区/defocus 可靠性、人脸优先级、动物跟踪 |
| **facedmy.bin**（51,200 B） | 人脸模板/默认数据 | 人脸数据管线 |

**结论：**
1. **可以学"架构与数据模型"**：Sony 的 AF 区列表带可靠性（`num_no_err/num_reliable/num_lockon/sum_df_abs`）、人脸优先级/ID、按被摄体类型的跟踪参数、PDAF 状态——这些正好补松下 13×5 的短板。
2. **不能直接抄算法**：包里没有 AF 模块的反汇编/公式；`AF1.bin` 只是地区/语言 bank（名字清单，无 payload），真正的 `sa_*.bin` 在 rootfs、不在 462 包内；要挖算法得另找 rootfs 并反汇编。
3. **最值得学的一条**：Sony 不是"没有网格"，而是**先把目标区域/人脸/眼位变成"AF 区列表 + 可靠性"**，再选；松下是"13×5 直方图 → 单格"。**差别在"多候选+可靠性"，不在"网格有无"。**

> **⚠ 勘误 2（2026-12-08 21:10，sonymodel 复核后）**：可靠性四元组（`num_no_err/num_reliable/num_lockon/sum_df_abs`）属于 **0x3C 统计块**（VA `0x27CCF8`），**不是每个 AF 区的字段**；AF 区至少分 5 个结构：候选区 A（16B 矩形）、ZPD 源区 B（stride 0x20）、AF 点 C、统计块 D、人脸 E（stride 0x550）。不要把 A/B/C/D 混成一个数组。详见 `sections/11d-sony-af-model.md`。

---

## 1. 包里到底有什么

---

| 文件 | 大小 | 性质 |
|---|---:|---|
| `03_报告/SonyA7M4_v013_字节级拆解报告.md` | 2.87 MB | 97,774 行；8 个工作流；**没有 AF 专章**（587 处 AF 关键词多为文件名/串） |
| `05_数据/master_rows.csv` | 29.3 MB | 全量行；AF 相关行主要是 TAR 成员/字符串 |
| `02-partitions/section.md` | 29 KB | 分区/CP 协处理器/镜头状态；**AF 低层在这里** |
| `03-appli/section.md` | 33 KB | appFw.so/资源/备份；AF 字符串/线程 |
| `AF1.bin`（TAR 成员） | 2,369,436 B | 地区/语言 bank；112 条名字；无 payload |
| `CPAPP-B.BIN` | — | CP 协处理器 ARM 代码 |
| `facedmy.bin` | 51,200 B | 人脸模板 |

> 报告本身是"字节级拆解"，重点在容器/分区/appFw；**AF 逻辑是原料，不是成品分析**。

---

## 2. AF1.bin 不是 AF 模块目录（勘误）

`AF1.bin` 是**地区/语言组 bank**（同族 32 个同尺寸变体），`0x65CEC` 起是 **112 条 × 32 B 名字表**；AF 相关只有 **6 条名字**，且**没有 payload/代码/参数**：

| 名字 | 能说明什么（◇） | 不能说明什么 |
|---|---|---|
| `sa_linear_phase.bin` | Sony 有一个独立的"线性相位"内核 | 公式/输入输出/与 PDAF 的关系 |
| `sa_dm_af_dirdet.bin` | 方向检测是独立内核 | 判据/阈值 |
| `sa_dm_af_movie.bin` | 视频 AF 是独立内核 | 与照片 AF 的差异 |
| `sa_bayes_tracker.bin` | Bayes 跟踪是独立内核 | 状态量/过程噪声 |
| `sa_bayes_tracker_edge.bin` | 存在边缘感知变体 | 边缘特征定义 |
| `sa_target_area_tracker.bin` | 目标区域跟踪是独立内核 | 区域生成/优先级 |

> **真正的 `sa_*.bin` 在 rootfs `/usr/sabin/`，462 包内没有**；`sa_face_enc32` 实为 `sa_fec_enc32`（FEC，不是人脸）。名字只能证明"Sony 有这些独立内核"，不能证明算法。

---

## 3. CPAPP-B：AF/镜头低层

`462-data/02-partitions/evidence/rtos_af_focus_inject.json` 记录了 **5 个 focus 注入点**（LIF lens-unknown、lens-af、lens-status decode），以及：

| 发现 | 证据 |
|---|---|
| 镜头状态结构 | `0x1407744`（+0x51/+0x15A/+0x15B/+0x16C 位域）；`0x104C730` AF/lens state blk |
| AF 驱动命令 | `pGFW: SET_FOCUS_DRIVE[%d:%d:%d]`、`SET_FOCUS_CONT_DRIVE`、`SET_TOUCH_SPOT_FOCUS` |
| 焦点注入 | `bl -> 0xA9D718` 包装器（判 `0x14F3774==1` 且 `0x104C730+0x17==0`） |
| 镜头未知/错误 | `LIF: [BL]LENS UNKNOWN/FIRMERR` 宿主 |

**能学**：Sony 把"镜头状态/AF 驱动/focus 注入"放在 CP 协处理器，主 SoC 只发命令；松下的 `0x382C70/0x382CF0` 类似，但 Sony 的抽象更清楚。

---

## 4. appFw/RTOS：AF 数据模型（最有价值）

### 4.1 AF 区 + 可靠性（RTOS `af_defocus` 39 条）

| 串 | 含义 |
|---|---|
| `--- AFarea num: %u ---` | AF 区数量 |
| `Valid AFarea[%u]: (%3u,%3u)-(%3u,%3u)` | **AF 区矩形列表** |
| `afarea:%u, defocus(%d)` | 每个区的 defocus |
| `num_no_err:%d num_reliable:%d num_lockon:%d sum_df_abs:%d` | **可靠性四元组**：无错数/可靠数/锁定数/defocus 绝对值和 |

⇒ Sony 不是"选一格"，而是**维护多个 AF 区 + 可靠性统计**，再决策。**这是松下 13×5 最该补的。**

### 4.2 人脸优先级/眼位（RTOS `af_track` 43 + `af_face_eye` 80）

| 串 | 含义 |
|---|---|
| `Priority Face Attribute date is updated.` | 人脸优先级属性 |
| `[DefocusFace] current top is tracking Face id:%d` | 跟踪人脸 ID |
| `FRC error. RECOGNIZE & PRIORITY_SELECTED` | 识别 + 优先级选择 |
| `add priority face ID:%d` | 注册/优先级人脸 ID |
| `TrackingEyeSelector can't use for HUMAN detection.` | 眼位选择器 |
| `ZpdPre::setEye / setEyePtnOffset` | 眼位图案/偏移 |

⇒ Sony 有**人脸 ID/优先级 + 眼位选择器**；松下有 PFID 眼位，但**没有 priority face ID**（这正是 485 要补的）。

### 4.3 按被摄体类型的跟踪（appFw `subject_recog` 120）

`EVENT_REMOTE_TRACKING_SUBJ_SHIFT_RANGE_HUMAN/BIRD/PLANE/ANIMAL/INSECT`
`EVENT_REMOTE_TRACKING_SENSITIVITY_*`

⇒ Sony 对**人/鸟/飞机/动物/昆虫**分别有"跟踪灵敏度/位移范围"参数；松下 7 个模型只做检测，没有按类的跟踪调参。

### 4.4 PDAF（appFw `pdaf` 68）

`NID_FOCAL_PLANE_PHASE_STATUS`、`PID_SET_FOCAL_PLANE_PHASE_DETECTION`、`PRM_LensFocalPlanePhaseDetectionAFSupport`

⇒ Sony 的 PDAF 是**焦平面相位检测状态/ID**，与镜头信息绑定；松下 `0x389390` 类似，但 Sony 的镜头支持标志更显式。

---

## 5. 能学什么（对 S5M2X）

| # | 学什么 | 怎么用到松下 | 难度 |
|---:|---|---|---|
| 1 | **多 AF 区 + 可靠性四元组** | 让 `0x391E30` 输出多个候选（格/区）+ `num_reliable/num_lockon/sum_df_abs`，再选；替代"单格直方图" | 中（改选择层） |
| 2 | **人脸优先级/ID** | 485 的注册人脸 → priority face ID；眼位用 PFID | 中（6–12 人月） |
| 3 | **按被摄体类型的跟踪参数** | 7 个模型各配 sensitivity/shift range；替代统一 13×5 | 中 |
| 4 | **模块化 AF** | 把"相位/方向/跟踪/视频/目标区"拆开；先做 target_area_tracker + Bayes 滞回 | 高（架构） |
| 5 | **AF 区 MP↔CP 转换** | 对应松下 6 槽/13×5 → 41×19 的映射 | 低（参考） |

**最值得先学的一条**：**"AF 区列表 + 可靠性"**。它直接回答"为什么索尼不跳格"——不是网格更细，而是**多候选 + 可靠性 + 跟踪**，单格跳变被抑制。

---

## 6. 不能学什么 / 边界

| 限制 | 说明 |
|---|---|
| 没有 AF 算法公式 | 包里是串/名字/反汇编片段；`AF1.bin` 是语言 bank，不是代码 |
| 没有 AF 内核 | 真正的 `sa_*.bin` 在 rootfs，462 包内没有 |
| 跨品牌 | Sony 的 SoC/镜头/执行器不同，代码不可直接移植 |
| 合规 | 462 是魔改固件分析；Sony 代码/数据只在本地，不上传、不发布原文 |
| 字符串≠逻辑 | 例如 `TrackingEyeSelector` 只能说明有眼位选择器，不能说明算法 |

---

## 7. 下一步怎么挖

| 步骤 | 做什么 | 产出 |
|---|---|---|
| 1 | 去 rootfs `/usr/sabin/` 找 `sa_linear_phase.bin`/`sa_bayes_tracker.bin` 本体 | 真正的 AF 内核 |
| 2 | 对 `sa_linear_phase`、`sa_dm_af_dirdet`、`sa_bayes_tracker`、`sa_target_area_tracker` 做架构识别（ARM/Thumb/DSP） | 反汇编入口 |
| 3 | 挖 `rtos_af_appfw_scan.json` 的 `af_defocus`/`af_track`/`subject_recog` | Sony AF 数据模型表 |
| 4 | 用 CPAPP-B 的 focus 注入点对照松下 `0x382C70/0x382CF0` | 镜头驱动对照 |
| 5 | 对照 481 §13.9：Sony 的"多候选+可靠性" vs 松下"13×5 单格" | 改造建议 |

---

## 8. 结论

> **有 Sony 的对焦"数据模型/低层"，没有"算法"：**
> - **AF1.bin** 只是地区/语言 bank：112 条名字、6 条 AF 内核名、**无 payload/代码/参数**；真正的 `sa_*.bin` 在 rootfs，不在 462 包内。
> - **appFw/RTOS** 给出数据模型（AF 区列表 + 统计块四元组、人脸优先级/ID、按被摄体跟踪参数、PDAF 状态）。
> - **CPAPP-B** 给出镜头/AF 驱动低层。
> - **没有** AF 算法公式/完整反汇编；要学算法得另找 rootfs 并反汇编。
>
> **对松下最有用的不是"抄索尼"，而是学它的"多候选 + 可靠性 + 跟踪"三件套**——这正好补 13×5 单格跳变的短板。

---

## 附：证据索引

| 项 | 位置 |
|---|---|
| AF1 名字表 | `462-data/00-base/tar_members/...CH89101_AF1.bin` @0x65CEC，112×32 B（不是 0x65D0C/348） |
| AF 内核名 | 同上：`sa_linear_phase`/`sa_dm_af_dirdet`/`sa_bayes_tracker`/`sa_bayes_tracker_edge`/`sa_target_area_tracker`/`sa_dm_af_movie` |
| CP focus 注入 | `462-data/02-partitions/evidence/rtos_af_focus_inject.json` |
| RTOS AF 扫描 | `462-data/02-partitions/evidence/rtos_af_rtos_scan.json`（af_drive 32/af_track 43/af_face_eye 80/af_animal 40/af_defocus 39） |
| appFw AF 扫描 | `462-data/03-appli/evidence/rtos_af_appfw_scan.json`（pdaf 68/subject_recog 120/tracking 36+34/af_menu 80/af_lens_param 60） |
| 镜头 AF 校验 | `462-data/04-versiondiff/evidence/deep4_lensaf_verify.json` |
| 报告 | `462-SonyA7M4_交付包/03_报告/SonyA7M4_v013_字节级拆解报告.md` |

---

*本文完。一句话：**Sony 的 AF 不是"没有网格"，是"多 AF 区 + 可靠性 + 人脸优先级 + Bayes/目标区跟踪"；数据模型在 462 包里，算法不在——要算法得去 rootfs。***
