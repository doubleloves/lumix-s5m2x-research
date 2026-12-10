# 491 · 从 Sony AF 到松下补丁：模拟器验证报告

> 系列：… → 490 Sony AF 评估 → **491 补丁与模拟器验证**
> 对象：S5M2X V2.7（`compress_pr_app.bin` 36,160,000 B）+ x27 QEMU 模拟器
> 方法：Sony 数据模型 → 松下补丁 A → LZ4 重打包 → x27 启动/回读/截图；本地 Unicorn 单测
> 证据分级：◆ 直证｜◇ 推断｜○ 未验证
> 日期：2026-12-08

---

## 0. 一页纸：做到了什么、没做到什么

**做到了（◆）：**

1. **Sony 侧前提纠正**：`AF1.bin` **不是 AutoFocus**，是地区/语言组 bank；112 条名字表，无 payload/代码/AF 参数；真正的 `sa_*.bin` 在 rootfs `/usr/sabin/`，**不在 462 包内**。Sony 可学的是 **appFw/RTOS 的 AF 数据模型**（AF 区/可靠性/人脸优先级/主体跟踪），不是算法。
2. **松下补丁 A 落地**：在 `0x3952E0` 用 `b` 跳到内部代码洞（`0x1B78`，252 B），保留 13×5 选格，只把"格中心"换成"格内最近 AI 检测框中心"；Unicorn **V1–V6 全 PASS + 下游契约 PASS**。
3. **模拟器 boot PASS**：`06_compress_pr.patchA_int.bin`（16,777,216 B，raw 36,160,000）在 x27 启动到 `PSM: … bootup done`；RAM 回读**逐字节匹配**补丁；首屏 SHA 与基线**完全相同**。
4. **工程结论**：内部代码洞（0x1B78）比"文件末尾追加"更稳；追加版（36,160,252）在 camera-ui 能启动，但 `drive.py` 直连 160M 会报 RAM 不足，`--ram 512M` 又会让 guest init 失败 ⇒ **推荐内部洞**。

**没做到（○，必须说清）：**

- **端到端 AF 行为无法在模拟器验证**：x27 没有镜头握手、没有 sensor/ISP 帧，`0x391E30/0x395020/0x388100/0x6FFC50` 自然路径 **0 hit**；`IAFPTSK` 阻塞在 `IAFMQMB`。补丁的"点是否更准"只能靠 Unicorn/合成数据，真机才能确认。
- **13×5 没有去掉**：补丁 A 只做"格内点细化"；完全去掉 13×5（B 方案，多候选+可靠性+优先级）只完成设计，未实现/未验证。

---

## 1. Sony 侧：挖到了什么（已纠正）

### 1.1 AF1 勘误

| 原以为 | 实际（◆） |
|---|---|
| `AF1` = AutoFocus | **地区/语言组后缀**（AF1/E38/J1/KR2/…/ALLLANG，32 个同尺寸变体） |
| 348 个 `sa_*.bin` 模块目录 | **112 条** 32 B 名字表（0x65CEC 起），同族变体逐字节相同 |
| `sa_face_enc32` = 人脸编码 | 实为 **`sa_fec_enc32`**（FEC 前向纠错） |
| 名字后跟 payload | **没有目录/偏移/长度**；无代码指纹；只有 float32 常量表 |
| 可以从这里反汇编 AF | 真正内核在 rootfs `/usr/sabin/`，**462 包内没有** |

⇒ **Sony 算法不可得；Sony 数据模型可得。**

### 1.2 可学的 Sony AF 数据模型（◆/◇）

| 结构 | 关键字段 | 对松下的意义 |
|---|---|---|
| 候选区 A（16 B） | 4×u32 矩形；manager+0x470/+0x474 | 多候选，不是单格 |
| ZPD 源区 B（stride 0x20） | +0 type/valid、+4 s32 defocus；上限 876 | **per-candidate defocus** |
| AF 点 C | active@+0x18、type@+0x1C | 点/区分离 |
| 统计块 D（0x3C） | `num_no_err@+0x24`、`num_reliable@+0x28`、`num_lockon@+0x2C`、`sum_df_abs@+0x34` | **可靠性四元组**（全局，不是 per-area） |
| 人脸 E（stride 0x550） | faceID@+4、双眼@+8/+0xA/@+0x10/+0x12、size@+0x2C、defocus@+0x6E | 人脸优先级/眼位 |

- 选择核心：**min(signed defocus)** + 类型门；人脸优先级 8 槽；主体 6 类（HUMAN/ANIMAL/BIRD/INSECT/CAR_TRAIN/PLANE）× 5 档 shift range。
- PDAF 链：镜头能力 → 区域能力 → `PID_SET_FOCAL_PLANE_PHASE_DETECTION` → CP `SET_FOCAL_PLANE_PHASE_DETECTION` → `NID_FOCAL_PLANE_PHASE_STATUS`；相位→defocus 公式 **○ 未定位**。

> 这些来自 `sections/11c-sony-af1.md`、`11d-sony-af-model.md`；不是 AF1.bin。

---

## 2. 松下补丁 A：格内点细化

### 2.1 选型

| 方案 | 做什么 | 风险 | 状态 |
|---|---|---|---|
| **A** | 保留 13×5 选格；只把格中心换成"格内最近检测框中心" | 低 | **已实现/已验证** |
| B | 25 框 → 8 候选跟踪表 + 可靠性/优先级 + 滞回 | 高 | **只设计** |

A 不改变"选哪个格"，只改变"格内点在哪"；**不是去 13×5**，是去"格中心吸附"。

### 2.2 字节

| 位置 | 原 | 新 |
|---|---|---|
| `0x3952E0`（80 B） | 原 20 条 0x3915B0 参数准备/调用 | `26 B2 F1 17`（`b 0x11CA37B78`）+ 19×`1F 20 03 D5`（NOP） |
| `0x1B78`（252 B） | 原全 0 区 | 代码洞：读 25×24 B 框表、算格矩形、找曼哈顿最近框、写退化矩形、`b 0x11CDCB330` |
| 文件长度 | 36,160,000 | **36,160,000**（不追加） |

- 数据源：`*(u64*)0x4B2260 = 0x115D23550`；count `u8@+0x258`；rec i `@+0x18+0x18i`；`+0 cx/+2 cy/+4 w/+6 h/+8 area/+0x14 src idx`。
- 距离门：`best > (cell_w+cell_h)/2` → 回退格中心；钳到格矩形。
- 寄存器：只动 caller-saved；保持 `w10=13`、`w27=5`、`w19`、`w20–w23`、`x28`、`sp`；无调用/无 `sub sp`。

### 2.3 本地验证（◆）

| 测试 | 输入 | 期望 | 结果 |
|---|---|---|---|
| V1 单框 | 框在格内 | (170,130) | PASS |
| V2 三选一 | 三框 | (165,125) | PASS |
| V3 离群 | 框在格距门之外 | 回退 (160,120) | PASS |
| V4 count=0 | 空表 | 回退 (160,120) | PASS |
| V5 等距 | 两框等距 | 先到先得 (150,120) | PASS |
| V6 边缘格 | cell(0,4) | (16,216) | PASS |
| 下游契约 | 0x395330..0x395398 原代码 | 0x070=[170,old×5]、0x080=[130,old×5] | PASS |

---

## 3. 模拟器验证（x27）

### 3.1 基线

| 项 | 结果 |
|---|---|
| 启动 | `run-x27.sh` 默认，`-m 4041M`，4 CPU |
| 到 `bootup done` | **39.4 s**（4/4 次） |
| 首屏 | “Please set the time zone” 页（非实时取景） |
| 截图 SHA | `4d546fae659c2170…` |

### 3.2 补丁版

| 项 | 结果 |
|---|---|
| 组件 | `06_compress_pr.patchA_int.bin` 16,777,216 B；header `raw=36,160,000, block=14,783,742` |
| QEMU 日志 | `foreign compress_pr container: unpacked 36160000, block 14783742`；`staged RTOS LZ4 payload` |
| 启动 | **`PSM: … bootup done`**（与基线同） |
| RAM 回读 `0x41CDCB2E0` | `26 b2 f1 17 1f 20 03 d5 1f 20 03 d5 1f 20 03 d5` ✅ |
| RAM 回读 `0x41CA37B78` | `e1 a3 00 b9 89 2f 44 f9 20 01 00 39 89 8f 44 f9` ✅ |
| 首屏 SHA | **与基线完全相同** `4d546fae…` ✅ |

> PA = `0x4_1CA36000 + file_off`；`0x3952E0` → `0x41CDCB2E0`；`0x1B78` → `0x41CA37B78`。

### 3.3 追加版 vs 内部洞（工程结论）

| 版本 | raw 大小 | 启动 | 问题 |
|---|---:|---|---|
| 追加 `patched_A.bin` | 36,160,252 | camera-ui 默认 **PASS** | `drive.py` 直连 `-m 160M` 报 RAM 不足；`--ram 512M` 时 guest init 报 `unable to open init fifo` |
| **内部洞 `patchA_int`** | **36,160,000** | **PASS（默认）** | 无；推荐 |

⇒ **真机/UPD 也应选内部洞**：不改 raw 大小，省掉 UPD `data_span`/CRC/签名/加载尺寸的连锁改动。

---

## 4. 为什么不能"再往前一步"

| 观测 | 结果 | 含义 |
|---|---|---|
| `0x391E30` / `0x395020` / `0x388100` / `0x6FFC50` 自然命中 | **0**（首屏/待机） | AF/AI 任务不跑 |
| `0x33F920` | 4.7/s | 帧任务在跑，但没有 sensor/ISP 帧 |
| 镜头握手 | `cam+0xBE1=0` / BODY | 无镜头 |
| `IAFPTSK` | 阻塞在 `IAFMQMB` | 无 AF 消息 |
| 结论 | 只能做**函数级/加载级**验证 | 端到端 AF 必须真机 |

---

## 5. 验证清单

| # | 判据 | 结果 |
|---:|---|---|
| 1 | 组件可解压/重打包，roundtrip 一致 | ✅ |
| 2 | x27 启动到 `bootup done` | ✅ |
| 3 | 补丁分支字节回读一致 | ✅ |
| 4 | 代码洞字节回读一致 | ✅ |
| 5 | 首屏截图 SHA 与基线一致 | ✅ |
| 6 | 补丁算法 Unicorn V1–V6 | ✅ |
| 7 | 下游契约（0x395330 起） | ✅ |
| 8 | 端到端 AF 行为 | **○ 不可验证（无镜头/传感器）** |

---

## 6. 下一步

1. **真机第二台**：写 `compress_pr`（或 UPD），验证 AF 点是否跟随检测框中心；需要 `eep_fix+0x1801A=1` 跳过 ECDSA。
2. **gdbstub 合成执行**：在 x27 里设 `PC=0x3952E0`、合成 `x28/sp/框表/覆盖图`，断在 `0x11CA37B78`，验证真实 CPU 执行（本轮未做）。
3. **B 方案**：多候选+可靠性+优先级；先做单区跟随，再做 41×19 直算。
4. **Sony 算法**：如要继续，去 rootfs `/usr/sabin/` 找 `sa_linear_phase.bin`/`sa_bayes_tracker.bin` 本体；462 包内没有。

---

## 7. 结论

> **Sony 的对焦"架构/数据模型"挖到了；"算法"不在 462 包里。**
> **松下补丁 A 已落地并在 x27 启动、回读、截图、Unicorn 四层验证通过；它只做"格内点细化"，没有去掉 13×5。**
> **端到端 AF 行为受限于模拟器无镜头/传感器，必须真机第二台确认——这是本轮"极限"，不是没做。**

---

## 附：产物

| 文件 | 内容 |
|---|---|
| `sections/11c-sony-af1.md` | AF1 勘误/容器结构/112 名字表 |
| `sections/11d-sony-af-model.md` | Sony AF 五结构/选择/优先级/跟踪/PDAF |
| `sections/11e-panasonic-patch-design.md` | A/B 设计、字节、测试向量 |
| `sections/11f-emulator-harness.md` | x27 基线/补丁/观测/限制 |
| `drafts/11e/06_compress_pr.patchA_int.bin` | **可启动补丁组件**（16,777,216 B） |
| `drafts/11e/patchA_int_app.bin` | 36,160,000 B 原始镜像（含补丁） |
| `drafts/11g/lead_read3-*.log` | 启动/回读日志 |
| `drafts/11g/lead_read3.png` | 补丁版首屏（与基线同 SHA） |
| `data/patch_plan.csv` / `patch_test_vectors.csv` | 字节/测试向量 |

---

*本文完。一句话：**补丁已经在模拟器里跑起来了，字节/启动/截图都对；但"对焦准不准"模拟器答不了，下一站是真机。***
