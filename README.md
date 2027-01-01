# LUMIX DC-S5M2X 研究知识库

> 欢迎交流学习！B站：醒目不醒目

面向 Panasonic LUMIX DC-S5M2X（MC8223X，主要固件基线 V2.7）的固件、对焦、计算摄影、模拟器与只读工具研究。**2027-01-01 重组：从大量历史报告改为 18 个可维护主题；公开树只保留脱敏结论与核心工程。**

[English README](README.EN.md) · **[主题索引](docs/topics/INDEX.md)** · [项目实现](docs/PROJECTS.md) · **[救砖系列](救砖系列/README.md)** · [历史资料](docs/ARCHIVE.md) · [中文兼容入口](README.zh-CN.md)

## 先看结论

- 事故后相机没有已验证可交付的纯软件恢复路径。**不重试盲刷组合键或刷包**；精确挂点未证，不能把“必经Linux”或硬件恢复100%当作定论。见 [恢复边界](docs/topics/02-recovery.md)。
- [FULL1080p高帧率PDAF](docs/topics/06-pdaf.md)保留历史多制式真机功能记录；其后几何复核发现纵向坐标及相位网格疑点，画面、相位功能、长期画质分别验收。
- [模拟器](docs/topics/04-emulator.md)在指定基线能启动到首屏并验证部分USB/存储能力；七线收束不等于完整相机，统一构建未重跑全套。
- [原生AF](docs/topics/07-native-af.md)的加载/回读与真实镜头收益分开；[画质与CNR](docs/topics/10-image-quality.md)的槽号机制有族身份与派发条件，不直接等同已验证的同帧成片效果。
- 本仓库整理不改相机、不运行原研究实验，也不宣称重新验证了全部旧结果。

## 18 个现行主题

| 领域 | 从这里读 |
|---|---|
| 系统、安全与方法 | [架构](docs/topics/01-system.md) · [恢复](docs/topics/02-recovery.md) · [调试安全](docs/topics/03-debug-safety.md) · [方法学](docs/topics/18-methodology.md) |
| 模拟器和视频 | [模拟器](docs/topics/04-emulator.md) · [几何](docs/topics/05-video-geometry.md) · [PDAF](docs/topics/06-pdaf.md) |
| 对焦和AI | [原生AF](docs/topics/07-native-af.md) · [AI识别](docs/topics/08-ai-recognition.md) · [外置AI](docs/topics/09-external-ai.md) |
| 画质和算法 | [CNR/白平衡/PQ](docs/topics/10-image-quality.md) · [ARRI LogC3](docs/topics/11-arrilogc3.md) · [HDR](docs/topics/12-hdr-compute.md) |
| 系统/工程/发布 | [Linux与OH](docs/topics/13-linux-oh.md) · [Lumix-Core](docs/topics/14-lumix-core.md) · [无线与NAS](docs/topics/15-wireless-nas.md) · [硬件](docs/topics/16-hardware-evidence.md) · [工具与发布](docs/topics/17-tools-publishing.md) |

**自研硬件：** [救砖系列](救砖系列/README.md)收录 NAND RAW READER v6 的 EasyEDA 工程、原理图、PCB、BOM/CPL、Gerber、装配测点、审计与配套软件。它们不是可直接刷回故障机的恢复装置：需按已知限制检查版本、由 EDA 重新审阅导出并独立验证。

每篇都包含当前结论、适用条件、证据与反证、撤回解释和开放边界。正文给的是适用范围与技术判断；历史失败与实验记录不继续冒充活动待办。

## 核心项目与历史资料

- **[项目目录](docs/PROJECTS.md)**：保留谷歌相机算法、防抖、OpenHarmony、原生AF、AI识别、ARRI、Lumix-Core、CamTop 八个根项目的实现、说明与资产，以及独立PDAF脚本。公开工程仍可能有真机/模型边界，不因归档完成就自动可用。
- **[历史研究资料](docs/ARCHIVE.md)**：旧600份文档、全量交付快照及 FULL1080p 历史实验资料已补回公开，按原目录可查阅；它们是研究快照，不以旧结论替代18主题。**本仓库不发布私密归档包、固件、密钥、逐机EEPROM转储或凭据**，也不恢复未获公开许可的第三方原件。
- 本次将长日志式首页改为主题入口；旧报告、数据与代际文档可同时从原目录和 Git 历史追溯。现行主题不另并存多份互相覆盖的“最终报告”。

## 安全与使用边界

本仓库内容面向离线学习与复现前阅读，不是对故障机的维修或刷机邀请。任何涉及设备、写入或恢复的说明应先查适用机型/版本/现场条件。当前相机暂停上电测试；其他主机/模拟器功能局限见各主题。

只在获得明确发布授权后运行本地发布流程：私密扫描、链接与结构检查、记录失败和删节豁免。公开README由已审核主题派生；`README.zh-CN.md`仅兼容跳转，英文 `README.EN.md` 同批更新。

## 维护者更新日志

| 日期 | 更新 | 提交 |
|---|---|---|
| 2026-12-29 | 旧首页状态更新至12-29、443增补记录；历史链接与数据见原Git历史 | `853d3fb` |
| 2027-01-01 | 公开区域收敛为18主题、唯一索引与项目入口；完整备份后撤下8629个旧展开文件，保留独立PDAF脚本；旧正文不作现行答案 | `0488f79` |
| 2027-01-01 | 按需补回公开：经核验与脱敏后恢复8629个旧报告、全量交付快照、PDAF数据/日志和工具；18主题继续主导结论，合规CLEAN、路径型断链0 | `e0c6fe3` |
| 2027-01-01 | 新增根目录 **救砖系列**：整理公开 v6 NAND 读板工程、原理图/PCB/BOM/Gerber、焊接与测点、硬件审计、固件和上位机；记录 BOM/哈希与固件验证边界 | `PENDING` |

[返回仓库根](#lumix-dc-s5m2x-研究知识库)
