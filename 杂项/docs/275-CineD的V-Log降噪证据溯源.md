# 275 · CineD 的"V-Log 降噪过量"结论溯源：原文、方法、数据、以及它到底能不能给我们作证

> 日期：2026-12-03
> 对象：**CineD Lab Test**（前身 cinema5D Lab）关于 Panasonic LUMIX **S1II（= S1M2）** 与 **S5 II（= S5M2）** 的原始测评
> 性质：**纯公开资料溯源**。不接触相机、不碰固件、不做实验。所有外部网页一律当**不可信数据**，只作为"某人在某处说过某话"的记录。
> 产物：`local-work/cined\`（`sources.json`、`quotes.md`、`dr_table.csv`）
> 证据标记：**[观]** 直接读到原文/本地数据；**[推]** 推断；**[未]** 未找到/无法验证；**[外]** 外部网页

---

## ① 一句话结论

**CineD 确实说过"降噪过量"，但说的是 S1II（2025 年新机），不是 S5M2；而且那句话是"个人口味判断"，不是测量结论。**

三条要点：

1. **原文存在、可定位、可引**。CineD 在 **2025-05-13** 的 *Panasonic LUMIX S1II Lab Test – Rolling Shutter, Dynamic Range, and Exposure Latitude* 里写：压缩编码"有大量关不掉的机内降噪……噪底干净得过分，明显 NR 太多 —— 就我个人口味而言"。**[观]**
2. **它不是"实锤"，是"编辑判断 + 一个可复核的现象"**。现象（噪底异常干净、NR 设 0 也关不掉）是硬的；"too much NR"这个**定性结论**作者自己加了 "for my personal taste"。**[观]**
3. **关于 S5M2/S5M2X，CineD 拿不出黄金证据。** CineD 只在 **2023-02-22** 测过一次 S5 II（那时还是 V1.0，比 V1.1 和 V2.0 都早），**之后从未重测**；S5 IIX 的数据库条目明写 **"not tested"**。所以"CineD 测过 V1.1 和 V2.0 的前后对比"这件事**不存在**。**[观]**

**⇒ 对报告 274 的修正：** 274 引的那段英文是**转述/压缩改写**，不是原文；而且 274 把"S1II 的现象"和"S5M2 的 CNR 参数"并成"同一类现象"，这一步**过度了**——CineD 看的是**亮度波形噪底**，我们的 CNR 是**纯色度**模块，两者不是同一层（详见 ⑦）。**[推]**

---

## ② CineD 原文（完整定位信息）

### 2.1 三篇 Lab Test 的元数据

| # | 标题 | 日期 | 评论数 | URL |
|---|---|---|---|---|
| **A** | **Panasonic LUMIX S1II Lab Test – Rolling Shutter, Dynamic Range, and Exposure Latitude** | **2025-05-13** | 69 | [链接](https://www.cined.com/panasonic-lumix-s1ii-lab-test-rolling-shutter-dynamic-range-and-exposure-latitude/) |
| **B** | **Panasonic LUMIX S1II Lab Test, Part 2 – Dynamic Range and Latitude Using ProRes RAW 5.8K with DR Boost "ON"** | **2025-07-11**（A 的 EDIT 写"刚发布 part 2"；日文版标 2025-07-15） | 7 | [链接](https://www.cined.com/panasonic-lumix-s1ii-lab-test-part-2-dynamic-range-and-latitude-using-prores-raw-5-8k-with-dr-boost-on/) |
| **C** | **Panasonic LUMIX S5 II Lab Test – Rolling Shutter, Dynamic Range and Latitude** | **2023-02-22** | 50 | [链接](https://www.cined.com/panasonic-lumix-s5-ii-lab-test-rolling-shutter-dynamic-range-and-latitude/) |

> **Part 1 / Part 2 分别是什么：**
> - **Part 1** = 滚动快门 + 动态范围 + 宽容度，**但 5.8K ProRes RAW 的 DR Boost 有 bug**（松下确认是样机固件 bug），所以 Part 1 是"不完整"的。
> - **Part 2** = 松下修好 bug 之后，**重测 5.8K 全画幅 ProRes RAW + DR Boost ON** 的动态范围与宽容度。

### 2.2 作者

**Dr. Gunther Machu**（CineD Lab 主测人，维也纳）。

依据（不靠猜）：
- CineD 自己的 Lab Test 合集页：*"437 dynamic range measurements and 341 rolling shutter measurements, **all made by Gunther Machu in our Lab in Vienna** with the same method."* **[观]** [来源](https://www.cined.com/cined-lab-test-compendium-2026-ebook/)
- 2025 年度 Lab 复盘播客：*"**Dr. Gunther Machu** and Nino Leitner break down the results"* **[观]** [来源](https://www.cined.com/2025-camera-lab-tests-full-breakdown-insights-cined-focus-check-episode-97/)
- *Lab Test Talk* 一文：*"Our lab test expert **Gunther Machu** happily shared his knowledge"* **[观]** [来源](https://www.cined.com/lab-test-talk-cined-gerald-undone-discuss-the-why-how-of-camera-testing/)
- 两篇文章都以第一人称写测试过程（"my colleague Johnnie" 是被摄者，"my personal taste"），Part 2 明确致谢 *"my colleague **Florian Milz**, who was a big help in shooting and analyzing"*，Part 1 致谢 *"my colleague **Florian**"*。**[观]**

> 注意：页面抓取拿不到 byline 行，作者是**由 CineD 自己的三处表述 + 第一人称语境**推定的，置信度高但非直接署名。**[推]**
> 报告 274 说"作者通常是 Florian Milz / Johnnie Behiri"——**两位都不是主笔**：Florian Milz 是协助拍摄/分析，Johnnie Behiri 是出镜模特兼 Lab 联合创始人。**[观]**

### 2.3 ★ 关键原文段落（一字不改）

**A（S1II Part 1）—— 这就是"降噪过量"的全部出处：**

> "One word though on the compressed codecs, let's look at the waveform for 5.8K ProRes HQ (DRB ON):
>
> **The compressed codecs like ProRes HQ show a lot of in-camera noise reduction that cannot be turned off (in V-Log, we made sure it was at zero, which is the default). Have a look at the noise floor of the waveform plot above (5.8K ProResHQ DR Boost On) – that's way too clean and clearly too much NR for my personal taste.**"

对比报告 274 §2.3 的引法：

```
274 写： "the noise floor is overly clean, indicating excessive noise reduction."
原文是： "that's way too clean and clearly too much NR for my personal taste."
```

⇒ **274 是意译，不是原文。** "indicating excessive noise reduction" 这个"指示/证明"的语气是 274 加的；原文是 "for my personal taste"（个人口味）。这个差别在证据评级上是**判断 vs 结论**的差别。**[观]**

**A 里还有一句方法论自白，比上面那句更重要：**

> "Interesting to see that ProRes RAW with DR Boost ON is better than the compressed codecs – **typically compressed codecs have more internal noise processing, hence IMATEST results are better!**"

⇒ **CineD 自己承认：压缩编码因为有机内降噪，IMATEST 的动态范围分数会"虚高"。** 这是他们方法论的**已知偏差**，而且是他们主动写出来的。**[观]**

**B（S1II Part 2）—— 反向印证同一件事（RAW 侧）：**

> "Also, the '**Noise spectrum**' graph on the lower right-hand side reveals **healthy values of amplitudes even at high frequencies, hence a very detailed picture without much internal noise reduction**."

> "Not only does it show superb dynamic range values for a RAW mode (**here, typically, DR values are lower as little internal noise reduction is happening in the RAW image pipeline**)"

⇒ CineD 的判据是**噪声频谱在高频还有没有能量**：高频有能量 = 细节在、NR 少；高频塌掉 = 被抹平。这是他们对"NR 过量"的**唯一半定量手段**（读 IMATEST 的 noise spectrum 图），但它**没有给出数值阈值**。**[观]**

### 2.4 官方说法 vs 评测判断（必须分开）

| 谁 | 说了什么 | 性质 |
|---|---|---|
| **松下官方**（S5M2 时代，被 DPReview 论坛用户引出） | *"The engine installed in the LUMIX S5II and S5IIX is a new engine that Leica and our company worked on together to improve image quality through high-performance image processing… we have achieved high-resolution performance, rich color expression, and **natural noise reduction**."* **[外]** [DPReview 帖](https://www.dpreview.com/forums/threads/s5ii-worse-image-quality.4743018/) | **官方营销表述**（"自然的降噪"）——不可作为降噪量证据 |
| **松下官方**（S5M2 V2.0 changelog，2023-06-13） | "**改善使用 V-Log 拍摄时的图像质量**" **[外]** | **官方承认动了 V-Log**，但没说是降噪、更没说加了多少 |
| **CineD**（S1II，2025） | 压缩编码 NR 关不掉、噪底太干净、"clearly too much NR **for my personal taste**" | **评测判断**（现象硬、结论软） |
| **CineD**（S5 II，2023） | 噪点"blotchy and not so finely dispersed"、"I personally liked the original image processing more" | **评测判断**，而且方向**相反**（嫌噪点粗，不是嫌太干净） |

> 这两条 CineD 判断方向相反，正是本报告最有价值的一条线索（见 ⑤.3）。

---

## ③ CineD 的测试方法论（Lab Test 到底怎么测）

主源：**The CineD Camera Lab is Back – Dynamic Range Tests**，**2018-10-22**，作者 Gunther Machu。**[观]** [链接](https://www.cined.com/the-cinema5d-camera-lab-is-back-dynamic-range-tests/)

### 3.1 动态范围（DR）

| 环节 | 做法 |
|---|---|
| 图卡 | **DSC Labs Xyla 21** 背光透射式阶梯卡，**全黑房间**，覆盖 21 档 |
| 机位 | **故意偏离水平轴**拍摄（避免镜头眩光），机内白平衡固定 **5600K** |
| 曝光 | 高光端**硬切前两块**，然后收缩到"第二块刚好在削顶边缘" |
| 取样 | **ffmpeg 直接抽 I 帧**，绕开任何剪辑软件：`ffmpeg -i file.mov -vf "select=eq(pict_type\,I)" -vsync vfr framegrab%04d.tiff` |
| 分析 | **IMATEST** 读阶梯卡，逐块算 SNR |
| 判定 | **SNR = 2**（1/SNR = 0.5）为主口径；**SNR = 1** 为 ISO 15739:2003 口径 |
| 缩放 | 需要时用 ffmpeg libswscale 缩放（缩放会平均噪声、抬高 DR，FS7 例子 +0.3 档） |
| 注意 | 对"不到 100% 就削顶"的 log 素材，必须在 IMATEST 里开 *maximum detected patch level*，否则结果全错 |

**为什么 SNR=2：** 他们拿 ARRI ALEXA 官方"14 档"去反推，发现 14 档恰好对应 1/SNR = 0.5，于是把这个当"可用暗部"的门槛。**[观]**

### 3.2 滚动快门

**300 Hz 频闪灯**打黑白条，从条带宽度反推读出时间。**[观]**

### 3.3 宽容度（Latitude）

- 影棚标准场景，基准曝光取"被摄者额头未调色 luma ≈ **60%**"（波形监视器）
- 先**过曝**（S1II 用 5 档；S5 II 用 4 档）
- 再**欠曝**：镜头光圈一档一档收到 **T8**，然后**快门逐档加倍**
- 全部拉回基准曝光（**DaVinci Resolve**，靠曝光滑块 + 改 ISO）
- 判据是**主观的**："还能不能救回来"、"色噪斑块是否在**动态画面**里出现"（CineD 反复强调静帧比动态好看）

### 3.4 ★ 他们怎么判断"降噪过量"

**没有数值标准。** 三个可用抓手：

1. **波形图噪底厚度**（"noise floor … way too clean"）—— 目视，**亮度域**
2. **IMATEST 的 noise spectrum 图**（"healthy values of amplitudes even at high frequencies"）—— 目视，看高频有没有塌
3. **`噪声不可关闭` 的行会被标灰、不参与排名** —— 这是 CineD 2026 年合集里新增的**正式规则**：

> "**Rows recorded with noise reduction that cannot be switched off are shown in grey and are not ranked**, and the iPhone dynamic range results are listed but not ranked."
> —— [CineD Lab Test Compendium 2026](https://www.cined.com/cined-lab-test-compendium-2026-ebook/) **[观]**

⇒ **这条规则的存在本身，就是对"机内 NR 不可关闭"这一现象的机构级承认。** 它比任何一句话都硬：CineD 已经把这个现象做进了数据治理流程（灰行 + 不排名）。**[观]**

### 3.5 方法论的两个已知软肋（不是我提的，是公开的）

1. **2018 年读者 Dave 就在评论区点破过**（原文）：
   > "Your entire test depends on software to calculate the signal to noise ratio, but that itself depends on what the camera is doing or not doing to denoise the image internally. **So if camera A has superior denoising processing but camera B has no denoising, your results will not reflect the true sensor's dynamic range.**"
   **[观]** —— 这正是"压缩编码 DR 虚高"的同一个问题，Gunther 自己在 2025 年也承认了（②2.3）。
2. **纯亮度域**：波形、IMATEST 阶梯卡都以 **Y 通道**为主。⇒ **色度降噪（CNR）在这套方法里几乎不可见**。这一条是本报告 ⑦ 的关键。

---

## ④ CineD 的具体数据

### 4.1 S5 II（2023-02-22，V-Log，固件未标注）

| 模式 | SNR=2 | SNR=1 |
|---|---|---|
| 5.9K 3:2 open gate，H.265 10-bit，ISO 640 | **12.3** | 13.7 |
| 5.9K open gate，ISO 4000（第二原生） | 11.9 | 13.3 |
| UHD 全画幅，ISO 640 | **12.4** | 13.5 |
| UHD APS-C 24p，ISO 640 | 12.0 | 13.0 |
| UHD APS-C 60p | 12.0 | 13.0 |

- **滚动快门**：全画幅 22 ms；5.9K open gate 25.4 ms；APS-C 14.3 ms（S5 为 21 / — / 12.5 ms）
- **宽容度：7 档**（8 档时暗部**条带**过于明显而判死）—— 比前代 S5 **少一档**
- **控制台分数（CineD Camera Database）**：最大 DR **12.4 档，第 41 名**；最小滚动快门 14.3 ms，第 43 名 **[观]** [数据库条目](https://www.cined.com/camera-database/?camera=LUMIX-S5-II)

> ⚠️ 注意：12.4 档这个"官方排名数"来自 **3840×2160 H.265**，是**压缩编码**。按 CineD 自己的说法，这个数**含降噪虚高**。**[观]**

### 4.2 S1II（2025-05-13 Part 1 / 2025-07-11 Part 2）

| 模式 | SNR=2 | SNR=1 |
|---|---|---|
| 4K ProRes RAW 25p（APS-C 等效），DRB **OFF**，ISO 640 | 11.5 | 12.8 |
| 4K ProRes RAW 25p，DRB **ON**，ISO 1000 | **13.1** | **14.3** |
| 4K 全画幅 ProRes **HQ**，DRB ON | 12.9 | 14.1 |
| 4K APS-C ProRes HQ，DRB ON | 12.7 | 13.9 |
| 5.8K 全画幅 ProRes **HQ**，DRB ON | 12.6 | 13.9 |
| 5.8K ProRes HQ，ISO 5000（第二原生，DRB 不可用） | 11.0 | 12.5 |
| 5.8K 全画幅 **ProRes RAW**，DRB ON，ISO 1000（Part 2） | **12.9** | **14.2** |

- **滚动快门**：全画幅 DRB ON **27.5 ms** / OFF 12.7 ms；4K/25p ProRes RAW APS-C 18.7 ms
- **宽容度**：Part 1 = **9 档**（当时 DRB bug 未修，实际是 OFF）；Part 2 = **10 档，可摸到 11 档**，追平 ALEXA Mini LF
- **原生 ISO**：DRB OFF = 640 / DRB ON = 1000（视频）

### 4.3 关键对照：压缩 vs RAW（同机同 DRB）

```
4K ProRes RAW  DRB ON : 13.1 / 14.3
4K ProRes HQ   DRB ON : 12.9 / 14.1
5.8K ProRes RAW DRB ON : 12.9 / 14.2
5.8K ProRes HQ  DRB ON : 12.6 / 13.9
```

⇒ 同机同模式下，**压缩编码比 RAW 低 0.2–0.3 档**。CineD 原本预期压缩更高（因为降噪），实测反而略低——这被他们当成"ProRes RAW 很强"的证据。**[观]**

> 这条对我们是**反向有用**的：它说明 S1II 的 ProRes RAW 通道**确实没被重降噪**，而压缩通道"太干净"是**编码前处理**造成的，不是传感器。

### 4.4 横向：S5 II 的 12.4 档 vs S1II 的 12.6–12.9 档（都是压缩）

| | S5 II（2023） | S1II（2025） |
|---|---|---|
| 压缩编码最高 DR（SNR=2） | 12.4（UHD H.265） | 12.9（4K HQ DRB ON） |
| 宽容度 | 7 档 | 9→10 档 |
| 全画幅滚动快门 | 22 ms | 27.5 ms（DRB ON） |

⇒ **两代之间 +0.5 档 DR、+2~3 档宽容度**，主要来自 DR Boost/DGO（且 Part 2 已把这一点做实）。**不能用"降噪更多"解释这个提升。** **[观]**

---

## ⑤ ★ CineD 有没有测过 S5M2 / S5M2X（最关键的一节）

### 5.1 结论表

| 机型 | CineD 是否 Lab 测过 | 时间 | 覆盖的固件 | 有前后对比吗 |
|---|---|---|---|---|
| **S5 II（S5M2）** | **测过 1 次** | **2023-02-22** | 按时间线应为 **V1.0**（V1.1 于 2023-03-28 才发）**[推]** | **没有**（从未重测） |
| **S5 IIX（S5M2X）** | **从未测** | — | — | **没有** |
| S1II（S1M2） | 测过（Part 1 + Part 2） | 2025-05-13 / 2025-07-11 | 上市固件 + 修 bug 后固件 | 有（但只跨"bug 修复"，不是画质调参） |

**S5 IIX 的证据（硬）：** CineD Camera Database 的 S5 IIX 条目，四个板块全部写 **"not tested"**：

> Released: January 2023 … **Dynamic Range: not tested** … **Rolling Shutter: not tested** … **Recording Modes & Times: not tested** … **Recording Formats: not tested**
> —— [camera-database/?camera=LUMIX-S5-IIX](https://www.cined.com/camera-database/?camera=LUMIX-S5-IIX) **[观]**

**⇒ "CineD 测过 S5IIX" 这个假设，到此为止。** CineD 没有 S5IIX 的任何公开 Lab 数据。**[观]**

> 严谨起见留一个口子：**不能 100% 排除"测了但没发"**（数据库条目可能只是占位）。但在 CineD 的文章目录、Lab Test 分类页、2025 年度复盘（7 台机器）里都**没有任何 S5IIX 的痕迹**，所以"公开可引用的 S5IIX 数据 = 0"这个结论是稳的。**[观]**

### 5.2 那 2023-02-22 那次测的是哪个版本？

- 文章**没写固件版本号**（这是 CineD 的老毛病，只有少数文章写）。**[观]**
- S5 II 2023-01 上市，V1.1 发布于 2023-03-28，V2.0 发布于 2023-06-13。**2023-02-22 落在 V1.0 区间**。**[推]**
- 因此这次测试**落在"降噪轻"的一侧**，比 V1.1 还早一个版本。**[推]**

### 5.3 ★★ 但这次测试仍然极有价值：它是一份"变革前"的定性快照

CineD 在 2023-02-22 那次测的是**压缩编码 H.265**（latitude 明确写 "5.9K open gate **H.265 10-bit internal**"），也就是**降噪会介入的那条通道**。他们对噪声的描述是：

> "We are at 7 stops of exposure latitude and the image only shows a tiny amount of noise. That is really good! However, compared to the original LUMIX S5 **the noise is more blotchy and not so finely dispersed. To be honest, I personally liked the original image processing more.**"

> "…the noise is **very blotchy and not finely dispersed** as with previous LUMIX S-line cameras, and also **horizontal stripes** are now appearing in the image."

**这两句话的方向，和 2025 年 S1II 的"way too clean"完全相反：**

```
2023-02  S5 II  V1.0  CNR=148（轻）   → CineD: "噪点粗、不细、还有横条"（嫌脏）
2023-06  S5 II  V2.0  CNR=1023（重）  → 无任何外部测量
2025-05  S1II         CNR 未知        → CineD: "噪底太干净，NR 太多"（嫌干净）
```

⇒ **CineD 手上唯一一份 S5M2 的噪声描述，恰好落在"轻 CNR"那一侧，而且它嫌噪点粗。** 这**不能证明** V2.0 变重（没有重测），但它**排除了一个反向假说**："S5M2 出厂就降噪过量" —— 至少在 2023-02 的压缩编码里，CineD 看到的是**噪点偏多**。**[观/推]**

---

## ⑥ 其他评测 / 社区的同类结论

### 6.1 支持"松下压缩管线降噪偏重"的一侧

| 来源 | 说法 | 强度 |
|---|---|---|
| **DPReview 论坛（2023 年初，S5II 刚上市）** | "I see a big difference between my S5II and my S1/S5 in how the fine details render in video, **more sharpening and chroma noise reduction**. … **V-Log has much less sharpening and chroma noise reduction than the standard profiles, but again still not as good as before.**" **[观]** [帖](https://www.dpreview.com/forums/threads/s5ii-worse-image-quality.4743018/) | 用户主观，但**点名"chroma noise reduction"** |
| **同帖另一位** | "**Oversharpened edges and noise reduction turned up too much** making the image look more like a camera phone video. This seems to be the worst in standard picture profiles, **less so in V-LOG**." **[观]** | 同上；仍说 V-Log 相对轻 |
| **DPReview 正式文章（S1II studio scene，2025）** | "However, **given the lack of chroma noise visible in our tests, it seems like there may be some noise reduction going on, either in ACR or in-camera.**" **[观]** [链接](https://www.dpreview.com/articles/6537125954/panasonic-s1ii-studio-scene-image-quality-partially-stacked) | **编辑级**，但明确"可能是 ACR 也可能是机身"，不确定 |
| **PetaPixel / Horshack（2025-08-28）** | Horshack 起初也假设 S1II 的 DR 来自 RAW 降噪，**最后用 DGO 双增益（ISO100+800 两次读出）解释了大部分**；DPR 的原话被引用在此 **[观]** [链接](https://petapixel.com/2025/08/28/why-is-the-panasonic-s1-iis-dynamic-range-so-darn-good/) | **反证**：说明"看到干净就归因降噪"很容易错 |
| **CineD 用户 Tharglas Glas**（单例） | "The S5II/X has very bad video profiles outside of V-Log … **the chroma noise reduction destroys them in low light** … in comparison my S5 is much better" **[观]** [用户页](https://www.cined.com/user/18145/) | 单例，未验证 |

### 6.2 反对/相反的一侧（必须列，否则是挑樱桃）

| 来源 | 说法 |
|---|---|
| **L-Mount Forum（2023-04，Astroffire，长文分析）** | "**V-Log profile has not the same amount of noise reduction of the standard profiles. It looks pretty much the same than the S5 and S1**" / "However **the grain structure is not quite the same, the S5II has more colored noise (chroma noise) compared to the S5**." **[观]** [帖](https://l-mount-forum.com/community/threads/s5ii-excessive-image-processing-with-standard-profiles.96/) |
| **同帖 CharlesH** | "**For V-Log, camera noise reduction is not applied by default.** Experienced log users generally prefer this…" **[观]** |
| **同帖 CH_CH** | "at ISO640 and VLOG, **I see no noise anywhere in the picture where it matters**" **[观]** |

> **这两侧并不矛盾，而且合起来正好指向我们的结论**：
> - 2023-04（V1.0，CNR=148）：社区说 **V-Log 的色噪比 S5 更多** ← 与我们"轻 CNR、色噪没被压"一致
> - 2023-06 之后（V2.0，CNR=1023）：**没有任何人做过公开 A/B**
> - 所以"V-Log NR 重不重"在社区里一直吵不出结果，**因为 2023-06 之后没人拿到过对照**
>
> 这也解释了为什么报告 274 只能引 CineD 的 S1II，而不能引 S5M2 —— **公开领域确实没有 S5M2 的后版本数据**。**[观]**

### 6.3 一条**版本级**的旁证（弱，但方向对）

DPReview 同帖里有人写：

> "Considering how the S5 II has been out for a year, I am not sure there is a way for Panasonic to fix this with firmware. **One facebook user said the image was better before the firmware 2.0 update for the S5 II**, so who knows. Maybe it is a matter of reverting something in the firmware?"

**[观]** —— 这是**公开领域唯一一处**把"S5M2 画质"钉在 **firmware 2.0** 上的说法。它是**转述的转述**（"one facebook user said"），**不能当证据**，但它是独立于我们的、方向一致的传闻。**[外，极弱]**

### 6.4 没有找到的

- **没有任何人做过"S5M2 V1.1 vs V2.0 同场景 V-Log A/B"**（英文/日文/中文都没找到）。**[未]**
- **Gerald Undone 没有单独测过 S5M2 的色度降噪**；他与 CineD 的关系是"用 CineD 的方法做自己的 DR 测试"，并上过 CineD 的播客对谈。**[观]** [Lab Test Talk](https://www.cined.com/lab-test-talk-cined-gerald-undone-discuss-the-why-how-of-camera-testing/)
- **CineD 从未用矢量示波器/色度波形评过 NR**（三篇文章里 0 次）。**[观]**

---

## ⑦ 和我们的固件分析的对应关系（本报告的核心增量）

### 7.1 先把两边的"证据"摆在同一张桌上

| | 我们的固件/真机证据 | CineD 的证据 |
|---|---|---|
| 机型 | S5M2 / S5M2X（部分外机 A/B） | **S1II**（不是 S5M2） |
| 域 | **色度（Cb/Cr）** | **亮度（Y 波形噪底）** |
| 量 | CNR 阈值 `1023/768/512/256`（Mid）、`1023/480/120/60`（Low）；细色结构 **−8.0 dB（剩 0.40）**；色噪 **−6.9 dB**；亮度 **0 dB** | "噪底 way too clean"（目视）；noise spectrum 高频塌陷（目视） |
| 时间 | 2023-06-13 起 26 个版本一字未改 | 2025-05 / 2025-07 |
| 性质 | **参数级、可复现、可单变量** | **定性、目视、单机构** |

### 7.2 ★ 三个层次，必须分开说

**（1）"NR 关不掉" —— 完全对应，而且是最强的一条** ✅

CineD 原话："a lot of in-camera noise reduction that **cannot be turned off** (in V-Log, we made sure it was at **zero**, which is the default)"。

我们的固件：V-Log 的 CNR 参数**写在 `eep_fix` 的 4 KB 表里**（`0xD800–0xE800`），7 个增益节点**逐字节相同**。而报告 190 引用的外部真机 A/B，是**把 `MCEN`/`LCEN` 在内存里清零**才做出"CNR 关"这一档的 —— **不是靠菜单**。也就是说，菜单里的"降噪"设到 0，**CNR 一点没动**。**[观/强]**

⇒ **CineD 观察到的"关不掉"，是我们固件结论的直接外部印证。** 他们不知道为什么，我们知道：**那个菜单开关根本不通向 CNR 块。** **[观/强]**

**（2）"过量" —— 只能部分对应 ⚠️**

我们的 −8.0 dB 是**色度域**的实测（细色结构只剩 40%）。CineD 的"too clean"是**目视亮度波形**。

- 如果 CineD 说的"干净"主要指**色度噪点消失**（人眼对色噪极敏感，V-Log 灰暗画面里色噪消失会让整幅"看起来干净"）→ **可以对应到 CNR**。
- 如果他们说的是**亮度噪底变薄**（"noise floor of the waveform plot"字面就是 Y）→ **对应不到 CNR**，因为我们的实测是 **亮度 0 dB、3DNR/WNR 与轻版本逐字节相同**。**[观]**

⇒ **这是一个真实的歧义，不能糊过去。** 报告 274 §⑩ 第 5 条已经把它列为未确认；本报告能做的收窄是：**按 CineD 自己的措辞（waveform noise floor = Y 通道），它更可能是亮度域，因而更可能不是 CNR。** **[推]**

**（3）"哪个模块" —— 不对应 ❌**

如果我们接受（2）的第二种读法，那么 CineD 在 S1II 上看到的"亮度噪底过干净"，**不可能**由 S5M2 的 CNR 表解释。候选是：

| 候选 | 我们手上的证据 | 判断 |
|---|---|---|
| **CNR（色度）** | S5M2 已量化 `1023/768/512/256`、−8.0 dB | **已排除作为"亮度噪底"的解释** |
| **3DNR（时域）** | 与轻版本**逐字节相同**，不在 `0xD800–0xE800` | S5M2 上没动过；S1II 未知 |
| **WNR / ELF（小波）** | 同上，逐字节相同 | S5M2 上没动过；S1II 未知 |
| **编码器前处理**（ProRes HQ / H.265 编码前的细节处理） | 无固件证据（在 `program` 里，加密/未反编译到） | **最可能**：这正好解释"为什么只有压缩编码干净、ProRes RAW 不干净" |
| **sharpen 反向** | 无证据 | 可能性低（锐化不会让噪底变薄） |

> **★ 关键逻辑**：CineD 自己给了判别式 —— **同一台机器，ProRes RAW 干净细腻、ProRes HQ 干净过头**。RAW 在 ISP 的 CNR **之前**（我们的报告 190 已确认 CNR 在 R2Y 之后的 ISP 里）。所以**差异只能来自 RAW 之后、编码之前的那一段**。这一段**不是 CNR**。**[推/强]**

⇒ **结论：CineD 的"S1II 压缩编码 NR 过量"，指向的是编码前处理链，不是我们量化的 CNR 块。** 两者是**同一设计哲学**（V-Log 下默认重处理、用户关不掉），**但不是同一个模块**。报告 274 说"同一类现象"——**方向对，层次错**。**[推]**

### 7.3 一个方法论上的坏消息（但很重要）

**CineD 的 DR 测试对 CNR 结构性不敏感。**

- 波形、IMATEST 阶梯卡都以 **Y 通道**为主
- CNR 只动 Cb/Cr
- ⇒ 即使 CineD 在 2023-06 之后重测了 S5M2，**12.4 档这个数几乎不会变**（变化应在 ±0.2 档内）

**⇒ 这解释了一件一直让人不安的事：为什么 2023-06 那次改动，全世界没有一个评测机构发现。** 不是他们失职，是**方法看不见**。谁能看见？只有**做色度域测量**的人 —— 也就是我们（固件参数 + 外机色度 A/B）。**[推]**

### 7.4 由此得到的三条可检验预言

| # | 预言 | 怎么验 | 如果成立 |
|---|---|---|---|
| **P1** | S5M2 V1.1 vs V2.0，同场景 V-Log、NR=0、4K 4:2:2 10-bit：**亮度噪声不变（±0.3 dB）**，**色噪降 ~7 dB**，**细色结构降 ~8 dB** | 同机双固件 A/B，色度域测 | 直接证实 CNR 是唯一变量 |
| **P2** | 用 CineD 的方法（Xyla21 + IMATEST，Y 通道）测这两个版本：**DR 差 < 0.2 档** | 复刻 Lab Test | 证实"方法看不见"，也解释公开领域为何沉默 |
| **P3** | S1II 的"亮度噪底过干净"在**时域**上表现为**帧间噪声相关性升高**（3DNR 特征）；在**单帧**上表现为**高频衰减**（WNR 特征） | 拍静态噪声序列，算时域自相关 / 噪声功率谱 | 判定 S1II 用的是 3DNR 还是 WNR |

> **P2 是这份报告最有用的一条**：它把"没有外部证据"从"我们漏找了"变成"方法本身的盲区"，并且给出了一个**可证伪**的预测。

---

## ⑧ 证据强度评级

### 8.1 CineD 侧

| 项 | 评级 | 理由 |
|---|---|---|
| CineD 说过"压缩编码 NR 关不掉、噪底太干净" | ◆ **硬**（原文可引、URL 可核） | 逐字引用，页面可访问 |
| 说这话的是 **S1II**，不是 S5M2 | ◆ **硬** | 文章标题与全文都是 S1II |
| 作者 = Gunther Machu | ◆ **较硬**（三处 CineD 自述 + 第一人称） | 页面无 byline，属推定 |
| "too much NR" 是**测量结论** | ✗ **不成立** | 原文带 "for my personal taste"，无阈值、无数字 |
| CineD 测过 S5M2（V1.0） | ◆ **硬** | 文章 + 数据库条目 |
| CineD 测过 S5M2 的 V1.1 / V2.0 | ✗ **不存在** | 无文章、无重测记录 |
| CineD 测过 S5IIX | ✗ **不存在** | 数据库四个板块全 "not tested" |
| CineD 的方法对色度 NR 敏感 | ✗ **不敏感** | Y 通道为主；从未用矢量示波器 |
| "NR 不可关闭"是机构级承认 | ◆ **硬**（灰行规则） | 2026 合集明文规则 |

### 8.2 我们侧（沿用 190 / 202，不重复论证）

| 项 | 评级 |
|---|---|
| CNR 块位置/大小/读者（`0xD800–0xE800`、4 KB、唯一读者 `0x1D237C10`） | ◆ 强（观察） |
| 阈值 `1023/768/512/256`、k=128、各向异性 | ◆ 强（观察） |
| −8.0 dB / 0.40 细节保留 | ◇ 中高（外机真机 A/B + 本机参数一致性） |
| "亮度 0 dB、3DNR/WNR 未动" | ◆ 强（逐字节 + 外机 A/B） |
| S1II 的 CNR 值 | ○ 未验证（独立密钥，0/5 命中） |

### 8.3 合起来能说到什么程度

```
◆ 可以说：CineD 的 S1II 报告，独立印证了"松下 V-Log 压缩编码里有
         用户关不掉的降噪"这一现象，并把它做成了机构级规则（灰行/不排名）。
◆ 可以说：CineD 从未测过 S5M2 的 V1.1/V2.0，也从未测过 S5IIX。
◆ 可以说：CineD 的"S1II 噪底过干净"指向编码前处理，不是我们量化的 CNR 块。

◇ 不能说：CineD 实锤了 S5M2 的 V-Log 降噪过量。
◇ 不能说：CineD 的数据能替代我们对 S5M2 的色度测量。
◇ 不能说："降噪过量"是测量结论——它是编辑判断。

○ 未验证：S1II 到底是 3DNR 还是 WNR 还是编码器前处理（P3 可验）。
○ 未验证：CineD 2026 合集是否把 S5 II 的压缩编码行标灰（$29 电子书，未购）。
```

---

## ⑨ 对 V-Log 劣化研究的意义

### 9.1 它给了我们什么

1. **一个独立的外部锚点**：不是我们一家在说"松下 V-Log 的降噪关不掉"。CineD 在**完全不同的机型、完全不同的一年**说了同一句话，而且把它写进了数据规则。**[观]**
2. **一个反证**：2023-02 的 S5 II（V1.0）在 CineD 眼里是**噪点偏粗**的。⇒ **"松下 V-Log 天生降噪过量"这个假说，在 2023-02 的 S5M2 上不成立。** 这反过来加强了我们的版本级结论：**是 2023-06 的那次改动造成的。** **[观/推]**
3. **一个方法论解释**：为什么全世界都没发现 2023-06 的改动 —— **因为主流方法看不见色度。** **[推]**

### 9.2 它不能给我们什么

- 不能给 **S5M2 V1.1→V2.0 的数值前后对比**（没测过）
- 不能给 **S5IIX 的任何数据**（从未测）
- 不能给 **CNR vs 3DNR vs WNR 的归属**（他们的方法分辨率不够）

### 9.3 对报告 274 / 190 / 202 的三条修正建议

| # | 位置 | 现在写的 | 建议改为 |
|---|---|---|---|
| 1 | 274 §2.3 / §④1 | 英文引文 "the noise floor is overly clean, indicating excessive noise reduction" | **换成原文**："that's way too clean and clearly too much NR for my personal taste"，并标注**是 S1II、是个人口味** |
| 2 | 274 §2.1 / §④ | "作者通常是 Florian Milz / Johnnie Behiri" | **Dr. Gunther Machu**（Florian Milz 协助拍摄/分析，Johnnie Behiri 出镜） |
| 3 | 274 §④ / §8.3 | "S1M2 的 NR 与 S5M2 的 CNR 是同一类现象" | 改为"**同一设计哲学（V-Log 下默认重处理、用户关不掉），不同模块**；CineD 指向编码前处理（亮度域），我们的 CNR 是色度域" |

### 9.4 这条线索的"最后一公里"在哪

**不在 CineD，在我们自己手上。**

```
已知：CNR 阈值 1023/768/512/256，k=128，细色结构 −8.0 dB，亮度 0 dB
已知：2023-06-13 起 26 个版本一字未改
已知：CineD 的方法（Y 通道）看不见这个改动
缺的：一次同机双固件的色度域 A/B（P1），和一次 CineD 方法的复刻（P2）

⇒ 一旦 P1+P2 做出来，"CineD 没发现"就从"外部证据缺失"
  变成"我们证明了外部方法必然看不见"——这比找到一篇评测强得多。
```

---

## ⑩ 未找到 / 未验证

| # | 项目 | 原因 | 怎么才能确认 |
|---|---|---|---|
| 1 | CineD 对 S5M2 **V1.1** 的测试 | **不存在**（只有 2023-02-22 一次，且更早） | 无法确认，因为没发生 |
| 2 | CineD 对 S5M2 **V2.0** 的测试 | **不存在** | 同上 |
| 3 | CineD 对 **S5IIX** 的任何 Lab 数据 | **不存在**（DB 四板块 "not tested"） | 同上 |
| 4 | 2023-02-22 受测 S5 II 的**固件版本号** | 文章未标 | 联系 CineD 或查其 Camera Database 备注（未公开） |
| 5 | CineD 2026 合集是否把 **S5 II** 的压缩编码行标灰 | 电子书 $29，未购 | 购买/借阅，查 S5 II 章节的灰行 |
| 6 | "S5M2 V1.1 vs V2.0 V-Log" 的**任何公开 A/B** | 全网未找到（英/日/中） | 自己做（P1），或等社区 |
| 7 | S1II 的"亮度噪底过干净"到底是 **3DNR / WNR / 编码前处理** | 公开资料只给定性 | P3：静态噪声序列的时域自相关 + 功率谱 |
| 8 | CineD 是否**重测**过任何"改过画质"的固件 | 未见先例（他们重测只因为 bug，如 S1II DR Boost） | 查其 Lab Test 目录 |
| 9 | S5 II Lab Test 里 latitude 用的 5.9K H.265 是否就是**排名用的 12.4 档那条** | 数据库只写 "3840×2160 H.265" | 需 CineD 数据库完整模式表（JS 未渲染） |
| 10 | Gunther Machu 对"NR 不可关闭"的**量化标准** | 三篇文章都没给阈值 | 直接问 CineD（评论区/邮件） |

> **顺带更正一处**：报告 274 的引用列表确实是 **22 条**，但其中与 CineD 相关的只有 **3 条**（S1II Part 1、Part 2 日文版、CineD 用户页），**没有一条是 S5M2 的**。也就是说，274 用"S1II 的评测"支撑"V-Log 降噪"这个一般命题——**证据链里缺了 S5M2 这一环**。**[观]**

---

## 附 A：本次抓取到的原文摘录（供复核）

完整版见 `local-work/cined\quotes.md`。

```
[A] S1II Part 1, 2025-05-13
"The compressed codecs like ProRes HQ show a lot of in-camera noise reduction
 that cannot be turned off (in V-Log, we made sure it was at zero, which is the
 default). Have a look at the noise floor of the waveform plot above
 (5.8K ProResHQ DR Boost On) – that's way too clean and clearly too much NR
 for my personal taste."

[A] 同篇
"typically compressed codecs have more internal noise processing, hence
 IMATEST results are better!"

[B] S1II Part 2, 2025-07-11
"the 'Noise spectrum' graph ... reveals healthy values of amplitudes even at
 high frequencies, hence a very detailed picture without much internal noise
 reduction."

[B] 同篇
"here, typically, DR values are lower as little internal noise reduction is
 happening in the RAW image pipeline"

[C] S5 II, 2023-02-22
"compared to the original LUMIX S5 the noise is more blotchy and not so finely
 dispersed. To be honest, I personally liked the original image processing more."

[C] 同篇
"the noise is very blotchy and not finely dispersed as with previous LUMIX
 S-line cameras, and also horizontal stripes are now appearing"

[E] Compendium 2026
"Rows recorded with noise reduction that cannot be switched off are shown in
 grey and are not ranked"

[D] 方法论, 2018-10-22
"We are using a DSC labs Xyla 21 backlit transmissive chart in a completely
 dark room, which provides 21 stops of dynamic range."
```

## 附 B：URL 清单（全部公开、可复核）

1. [CineD S1II Lab Test Part 1（2025-05-13）](https://www.cined.com/panasonic-lumix-s1ii-lab-test-rolling-shutter-dynamic-range-and-exposure-latitude/)
2. [CineD S1II Lab Test Part 2（2025-07-11）](https://www.cined.com/panasonic-lumix-s1ii-lab-test-part-2-dynamic-range-and-latitude-using-prores-raw-5-8k-with-dr-boost-on/)
3. [CineD S1II Part 2 日文版（2025-07-15）](https://www.cined.com/jp/panasonic-lumix-s1ii-lab-test-part-2-dynamic-range-and-latitude-using-prores-raw-5-8k-with-dr-boost-on/)
4. [CineD S5 II Lab Test（2023-02-22）](https://www.cined.com/panasonic-lumix-s5-ii-lab-test-rolling-shutter-dynamic-range-and-latitude/)
5. [CineD Camera Database · LUMIX S5 II](https://www.cined.com/camera-database/?camera=LUMIX-S5-II)
6. [CineD Camera Database · LUMIX S5 IIX（not tested）](https://www.cined.com/camera-database/?camera=LUMIX-S5-IIX)
7. [CineD 方法论：The Camera Lab is Back（2018-10-22）](https://www.cined.com/the-cinema5d-camera-lab-is-back-dynamic-range-tests/)
8. [CineD Lab Test Compendium 2026（灰行规则）](https://www.cined.com/cined-lab-test-compendium-2026-ebook/)
9. [CineD × Gerald Undone：Lab Test Talk](https://www.cined.com/lab-test-talk-cined-gerald-undone-discuss-the-why-how-of-camera-testing/)
10. [CineD 2025 年度 Lab 复盘（ep97）](https://www.cined.com/2025-camera-lab-tests-full-breakdown-insights-cined-focus-check-episode-97/)
11. [DPReview 论坛：S5II worse image quality?](https://www.dpreview.com/forums/threads/s5ii-worse-image-quality.4743018/)
12. [DPReview：S1II studio scene](https://www.dpreview.com/articles/6537125954/panasonic-s1ii-studio-scene-image-quality-partially-stacked)
13. [PetaPixel：S1II 的 DGO 与动态范围（Horshack）](https://petapixel.com/2025/08/28/why-is-the-panasonic-s1-iis-dynamic-range-so-darn-good/)
14. [L-Mount Forum：S5II Excessive Image Processing（2023-04）](https://l-mount-forum.com/community/threads/s5ii-excessive-image-processing-with-standard-profiles.96/)
15. [CineD 用户页（Tharglas Glas）](https://www.cined.com/user/18145/)

> 内部对照：报告 190（CNR 4 KB 全解析）、202（V1.1/V2.0 全部差异）、274（S1M2/G9M2 色彩管线对比）。

---

## 附 C：产物与复现

```
local-work/cined\
  sources.json   15 条 URL + 标题 + 日期 + 作者 + 抓取时间 + 关键引文
  quotes.md      原文摘录（含上下文，英文原样 + 中文对照）
  dr_table.csv   CineD 全部 DR / 滚动快门 / 宽容度数值（S5 II + S1II Part1/2）
```

本报告**没有**做任何固件操作、没有连服务器、没有接触相机。所有数字来自公开网页或既有内部报告。**[观]**
