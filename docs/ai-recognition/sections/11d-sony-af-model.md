# 11d · Sony A7M4 AF 数据模型与控制流复原（462 交付包）

> 对象：`analysis/462-SonyA7M4_交付包` + `analysis/462-data`（Sony ILCE-7M4 v0.1.3 魔改包）
> 方法：只读静态；字符串分类复核 → CPAPP-B.BIN 定点反汇编（Capstone/Thumb-2）→ appFw.so 字符串/类型名交叉 → 与松下 480/481/11b 对照
> 证据分级：**◆** 字节/指令直证｜**◇** 由结构/命名推断，未逐指令闭环｜**○** 未解/未验证
> 日期：2026-12-08｜作者：sonymodel（子代理）｜合规：无密钥/序列号/公网 IP/口令；Sony 原文只在本地

---

## 0. 一页纸（先看这 10 条）

1. **Sony 的“AF 区”不是一张数组，而是至少 5 个结构**：候选区矩形（16 B）、ZPD 源区（0x20 B，含 defocus）、AF 点状态（≥0x20 B）、逐区统计（0x3C B，含可靠性四元组）、人脸记录（0x550 B，含 ID/双眼/defocus）。**490 把“可靠性四元组”直接挂在 AF 区上，本次反汇编证明它属于 0x3C 统计块，需更正。** ◆
2. **ZPD 源区上限 = 0x36C(876)**；>876 时按 **0x36D(877)** 处理（越界保护）。另有一张 **7 档规模表 241/240/120/60/30/15/14**，由对象 `+0x18` 的 0..6 选择。◆（表值直读）/◇（语义）
3. **选区核心是最小 defocus**：`0x27BBE8` 在源区数组上按“类型门 + signed defocus 最小”选一个区；`0x27BD30` 再对候选矩形逐个调用它。不是“按分数排序”，至少这一条路径是 **min(signed defocus)**。◆
4. **人脸优先级 = 8 槽**：`manager+0x2F58[0..7]` 为 priority 标记，链表头 `+0x4C0`、计数 `+0x4C8`，节点 `{prev,next,face*}`；人脸记录 `faceID@+4`、双眼（◇ 眼语义）`@+8/+0xA` 与 `@+0x10/+0x12`、尺寸 `@+0x2C`、defocus `@+0x6E`。◆
5. **眼位选择器 `TrackingEyeSelector` 是一段线性插值**：输入 `{upper_ratio, lower_ratio, face_size_min, face_size_max, range}`，按脸大小在 `[min,max]` 间把阈值从 `upper_ratio` 线性插到 `lower_ratio`。◆（公式见 §3.4）
6. **按被摄体分参数是 Sony 的明确设计**：HUMAN/ANIMAL/BIRD/INSECT/CAR_TRAIN/PLANE 六类各有 `tracking_subject_shift_range`（5 档：1_NARROW/2/3_STANDARD/4/5_WIDE）与 `tracking_sensitivity`；视频另有 `MOVIE_AF_SUBJ_SHIFT_SENS` 5 档（1_LOCKED_ON…5_RESPONSIVE）。◆（枚举）/◇（存储宽度）
7. **PDAF 是“镜头能力 → 区域开关 → PID → CP → NID 状态”的显式链**：`LensFocalPlanePhaseDetectionAFSupport`(SUPPORTED/NOT/NA) + `LensContrastAFSupport` + `Lens_Information_Contrast_AF_Focal_Plane` → `setting_phase_detection_af_area`(ON/OFF) / `hybrid_af_mode` → `PID_SET_FOCAL_PLANE_PHASE_DETECTION` → CP `pGFW: SET_FOCAL_PLANE_PHASE_DETECTION[%d]` → `NID_FOCAL_PLANE_PHASE_STATUS`。◆（命名/枚举）/○（数值公式）
8. **镜头驱动在 CP 有独立状态块 `0x10FE5D0`**：`+0x74C` 模式、`+0x74D` 有符号方向累加、`+0x834/+0x836` 两轴 u16；`+0x754/+0x758` 属同区另一未命名 handler。`SET_FOCUS_DRIVE[%d:%d:%d]`、`SET_FOCUS_CONT_DRIVE[%d %d]`、`SET_TOUCH_SPOT_FOCUS[%d,%d,%d]` 是三条不同命令。◆（访问点）
9. **lens-status 主结构 `0x1407744`**：u32@`+0x15A` 的 bit12/15/21 映射到输出状态 bit2/3/4；`+0x16C` bit3 → bit5；`+0x51` bit5（仅 mode 4）→ 输出 `0x80`。`0x104C730+0x17` 是“镜头未知”门，`0x14F3774` 是总开关。◆
10. **MP→CP 的 AF 区换算只有一个函数名级证据**：`cp_af_window_focus_area_t convert_focus_area_mp_to_cp(view_mp_af_window::af_area_type_t)`。输入/输出类型名是 ◆，具体数值映射 **○**（未定位函数体）。wide/zone/spot/tracking 的映射只能按类型名给 ◇ 结论。

---

## 1. 证据与方法

### 1.1 分类数量复核（◆，全部对上）

| 域 | 类别 | 条数 | 复核 |
|---|---|---:|---|
| CP/RTOS（CPAPP-B.BIN） | af_drive | 32 | ✓ |
| CP/RTOS | af_track | 43 | ✓ |
| CP/RTOS | af_face_eye | 80 | ✓ |
| CP/RTOS | af_animal | 40 | ✓ |
| CP/RTOS | af_defocus | 39 | ✓ |
| appFw.so | pdaf | 68 | ✓ |
| appFw.so | subject_recog | 120 | ✓ |
| appFw.so | remote_tracking_event | 36 | ✓ |
| appFw.so | tracking_view | 34 | ✓ |
| appFw.so | af_menu | 80 | ✓ |
| appFw.so | af_lens_param | 60 | ✓ |

> 另：同一 RTOS 扫描里还有 `af_stm` 60 条（AF 状态机/LiroSeq 参数检查），任务书未列，本文用作旁证。
> 口径：任务书说的“RTOS”在镜像上就是 **CPAPP-B.BIN**（nflasha8 FAT12，16,236,816 B，sha256 前缀 `cebf825e…`），VA = file + `0x108000`；appFw 字符串在 `03-appli/evidence/appfw2/appFw.so.custom`（99,221,508 B），扫描只给 file offset，**没有 VA**。

### 1.2 本次新增的反汇编证据（◆）

从 `bodydata_plain.bin` 的 nflasha8 FAT12 只读提取 CPAPP-B.BIN（脚本 `AI识别全景/work/extract_cpapp.py`，哈希与 `02-partitions/section.md` 的 `cebf825e…` 一致），再按字符串 ADR 回找宿主函数：

| VA | file | 函数/片段 | 作用 |
|---|---|---|---|
| `0x27BA3C` | `0x173A3C` | AFarea 调试入口 | 打印 `--- AFarea num`，保存 `+0x468/+0x46C/+0x470/+0x474/+0x460` |
| `0x27BAE0` | `0x173AE0` | `+0x46C` 子区打印 | 打印 `start_idx/idx_size/foreground ratio` |
| `0x27BB64` | `0x173B64` | 子区属性 | 读 `[+0x478]+3`、`<< foreground ratio` |
| `0x27BBE8` | `0x173BE8` | **源区选取** | 按 `[+0x468]+0x10` 计数、`[+0x46C]+4` 基址、stride `0x20`，取 min defocus |
| `0x27BD30` | `0x173D30` | **候选区遍历** | `[+0x470]` 基址、`[+0x474]` 计数、stride `0x10`，逐矩形打印/求解 |
| `0x27BDF0` | `0x173DF0` | 点状态打印 | `status/active/type`，读 `+0x18/+0x1C` |
| `0x27CC6C` | `0x174C6C` | **逐项统计** | 0x20 区数组 + 0x3C 统计块，打印 `num_no_err…` |
| `0x27D074` | `0x175074` | priority face 选择 | 人脸 top 选择、`current top is tracking Face id` |
| `0x27D1F0` | `0x1751F0` | top face 维护 | 链表 `+0x4C0/+0x4C8`，删/换 top |
| `0x284770` | `0x17C770` | **add priority face** | 8 槽 `+0x2F58`，链表插入 |
| `0x284884` | `0x17C884` | **TrackingEyeSelector** | 5 字段线性插值 + 3 条参数校验 |
| `0x888A80` | `0x780A80` | lens-status 解码 | u32@`+0x15A` 位→状态位 |
| `0xA9D718` | `0x99D718` | lens 注入包装 | `0x14F3774` / `0x104C730+0x17` 门 |
| `0x305570` | `0x1FD570` | `SET_TOUCH_SPOT_FOCUS` | 写 `0x10FE5D0+0x5F0/+0x744/+0x834/+0x836` |
| `0x305D44` | `0x1FDD44` | `SET_FOCUS_DRIVE` | 写 `+0x74C/+0x74D`（`+0x754/+0x758` 属同区另一 handler） |

> 反汇编工具：capstone 5.0.7，Thumb-2；所有地址均可用 `VA-0x108000` 回 file offset 复核。

### 1.3 一条重要的方法论更正

**字符串 ≠ 结构归属。** `num_no_err/num_reliable/num_lockon/sum_df_abs` 与 `Valid AFarea` 在同一个日志函数附近，但反汇编显示：
- `Valid AFarea` 循环的元素 **stride 0x10**，只有 4 个 u32 矩形；
- `num_no_err…` 循环的元素 **stride 0x3C**，是另一个统计数组。

⇒ 490 §4.1 的“AF 区 = 矩形 + defocus + 可靠性四元组”应改为：**“AF 区（矩形） / ZPD 源区（defocus） / 逐项统计（可靠性）”三层**。这正是 5 个结构不能混为一谈的原因。

---

## 2. 必答 1：AF 区数据结构

### 2.1 五层结构总表（◆ 偏移，◇ 命名）

| # | 结构 | 基址/入口 | stride | 数量来源 | 已证字段 | 分级 |
|---|---|---|---:|---|---|---|
| A | **候选 AF 区**（矩形） | `manager+0x470` | `0x10` | `manager+0x474`（u32） | `+0x00/+0x04/+0x08/+0x0C` = 4×u32，按 `(%3u,%3u)-(%3u,%3u)` 打印 | ◆ |
| B | **ZPD 源区**（defocus 区） | `desc+0x04`，`desc=manager+0x46C` | `0x20` | `desc+0x10`（u16），>0x36C 时用 0x36D | `+0x00` 类型/有效位（`(v&0x90DF)==0x10`）；`+0x04` = s32 defocus | ◆ |
| C | **AF 点状态** | 由 `0x27BDF0` 的入参给出 | ≥`0x20` | 未定 | `+0x18` = active（u32，2..4 视为 active）；`+0x1C` = type（u8）；`status` 由 `(active-2)<3 && type!=0` 算出 | ◆ |
| D | **逐项统计**（可靠性四元组） | `base`（调用者给） | `0x3C` | 与 B/C 并行的一条 | `+0x24 num_no_err`、`+0x28 num_reliable`、`+0x2C num_lockon`、`+0x34 sum_df_abs` | ◆ |
| E | **人脸记录** | face pool（基址未定） | `0x550` | priority 表 8 槽；face pool 总数未定 | `+0x04 faceID`、`+0x08/+0x0A` 与 `+0x10/+0x12` 两组 u16（双眼）、`+0x2C` u16（尺寸）、`+0x6E` s16 defocus | ◆ 偏移/◇ 语义 |

### 2.2 A：候选 AF 区（16 B 矩形）

`0x27BD5C-0x27BDB6`：

```text
r5 = [fp+0x470]              ; 候选区数组
r8 = r5 + r4                 ; r4 步进 0x10
r3 = [r5+r4]                 ; +0x00
r1 = [r8+4]; r2 = [r8+8]; ip = [r8+0xC]
printf("Valid AFarea[%u]: (%3u,%3u)-(%3u,%3u)", i, r3, r1, r2, ip)
```

- 元素就是 **4 个 u32 的矩形**：`(x0,y0)-(x1,y1)`，打印宽度 `%3u` ⇒ 典型值 ≤3 位十进制，但**不能据此断言像素单位**（○）。
- 这是“候选/窗口区”，不是传感器 PDAF 点阵；一个候选区可以覆盖多个源区（B）。
- 数量在 `manager+0x474`，循环 `i<count`；`0x27BA3C` 另把 `[+0x468]+0x10` 的 u16 打印成 `--- AFarea num`，那是 **B 的数量**，不是 A 的数量。两者被 490 混用了。

### 2.3 B：ZPD 源区（0x20 B，真正带 defocus）

`0x27BCAE-0x27BCC8`：

```text
r0 = [manager+0x46C]
r0 = [r0+4]                  ; 源区数组基址
r1 = [r0+fp]                 ; fp 步进 0x20
r1 &= 0x90DF; cmp #0x10      ; 类型/有效门：只接受 0x10
r0 += fp
sl = [r0+4]                  ; s32 defocus
```

- 字段 `+0x00` 是 **类型/有效位混合字**，`(v & 0x90DF)==0x10` 才参与选取；掩码 `0x90DF` = bit0-4/7/12/15。同文件另一路径用 `(v & 0x90CF)`（bit6 替代 bit4），说明“有效”定义随调用者不同，**不能简化成一个 bool**。◆
- 字段 `+0x04` 是 **有符号 defocus**；`afarea:%u, defocus(%d)` 以 `%d` 打印，确证 signed。◆
- `afarea:%u` 的 `%u` 是 **源区数组索引**，也就是这条路径的“区 ID”；未见独立的全局部区 ID 字段（◇）。◆（打印）/◇（ID 语义）
- 上限：`ldrh r0,[desc+0x10]; cmp #0x36C; it hi; movwhi #0x36D` ⇒ 计数 876 为正常上限，877 是越界保护值。◆
- 选取是最小值：`cmp sb, sl; bge` 保留较小者，最后若仍是哨兵 `0xFFFF8000` 则返回 `0x8000`。◆

### 2.4 C：AF 点状态（status/active/type）

`0x27BDF0-0x27BE1C`：

```text
r4 = 0
if ([r5+0x1C] != 0 && (u32)([r5+0x18]-2) < 3) r4 = 1
printf("status(%u), active(%u), type(%u)", r4, [r5+0x18], [r5+0x1C])
```

- `status` 不是独立字段，是 **由 active∈{2,3,4} 且 type/使能字节非 0 计算出来的**。◆
- `active` 是 u32，`type` 是 u8；结构至少 0x20 B。◆
- 该函数与 A 的 `Valid AFarea` 是两个打印分支；`status/active/type` 不是 A 的元素字段。

### 2.5 D：可靠性四元组（0x3C 统计块）——对 490 的更正

`0x27CCF8-0x27CD7C` 的第二条 printf：

```text
r5 = stats_base + 0x34        ; 每项 +0x3C
r0 = [r5-0x10]                ; base+0x24  -> num_no_err
r2 = [r5-0x0C]                ; base+0x28  -> num_reliable
r1 = [r5-0x08]                ; base+0x2C  -> num_lockon
r3 = [r5]                     ; base+0x34  -> sum_df_abs
```

同时读出的还有 `+0x00` 标志、`+0x04` word、`+0x0C/+0x0E/+0x10/+0x12` 四个 u16、`+0x14` byte、`+0x18` word、`+0x1C` byte、`+0x20` word。

**结论**：
- 四元组属于 **0x3C 的统计项**，与 16 B 候选区、0x20 B 源区都不是同一结构。◆
- `sum_df_abs` 是“defocus 绝对值之和”（命名+循环位置），单位与 `defocus(%d)` 同域；未证与像素/毫米的换算（○）。
- 这四元组更像“每个被跟踪对象/每帧的可靠性汇总”，不是“每个 AF 区一个四元组”。**改造松下时不能照搬成 per-cell 结构。**

### 2.6 数量上限、坐标单位、与 AF 点/AF 阵列的关系

| 问题 | 答案 | 分级 |
|---|---|---|
| 元素数量上限 | ZPD 源区 876（保护值 877） | ◆ |
| 候选区数量 | `manager+0x474`，本次未见硬上限 | ◆（读点）/○（上限） |
| 7 档规模表 | `0x27BE58` 的 7×u32 = `0xF1,0xF0,0x78,0x3C,0x1E,0xF,0xE`（241/240/120/60/30/15/14），按对象 `+0x18`（0..6）选择 | ◆ 值 / ◇ 语义 |
| 与 759 点 PDAF 阵列 | **未证**；877 与 759 不是同一量纲，不能直接对齐 | ○ |
| 坐标单位 | 候选区 u32 + `%3u`，源区 defocus 为 signed 内部单位；未见像素换算常量 | ○ |
| 与 AF 点关系 | A（候选窗）→ B（源区）→ C（点状态）是三层；B 的 `+0x00` 类型位决定是否参与 | ◆ 数据流 / ◇ 语义 |

> **7 档表的读法**：`0x27BE40` 取 `[obj+0x18]`，`cmp #6` 后查表返回。241/240、120/60/30/15/14 呈“半分辨率金字塔”形状；很可能是 **AF 区规模/密度档**（最大档约 241 个单元，逐级减半），但对象 `+0x18` 的真实语义与“单元”定义未闭环，故只给 ◇。**这条比“Sony 有多少个 AF 点”更有价值：它说明 Sony 内部按尺度分层维护区，而不是一张平面网格。**

### 2.7 数据流（◆ 访问点）

```text
[manager+0x468] → desc：+0x10 u16 = 源区数（≤876）
[manager+0x46C] → +0x04 ptr → B[0x20]：type/valid + defocus
                 │
                 ├─ 0x27BBE8：类型门 + min defocus → 选一个源区
                 │
[候选区 A @ manager+0x470, 0x10×N] ──0x27BD30──► 每个候选矩形调一次 0x27BBE8
                 │                                   │
                 │                                   └─ 结果写 out[2]（0x27BDB2）
                 ▼
        0x27BD30 打印 Valid AFarea / status / active / type
                 │
[统计块 D @ 0x3C] ──0x27CC6C──► num_no_err / num_reliable / num_lockon / sum_df_abs
```

---

## 3. 必答 2：选择与优先级

### 3.1 选择流水线（◆ 字符串/函数名，◇ 顺序）

```text
ZPD 源区 (B)
  → DefocusInfoTranslator：zpd_area_num/zpd_max → select_area（0x27CB7C/0x27CC1C 打印）
  → DefocusFace：top face / lock-on range / min_df / min_ave_df
  → FaceTracking ↔ ObjTracking 状态切换
  → TrackingEyeSelector（非 HUMAN）
  → priority face（8 槽）
```

关键日志族（全部 CPAPP-B.BIN 字符串，◆ 存在性）：

| 串 | VA | 说明 |
|---|---|---|
| `[DefocusInfoTranslator]zpd_area_num:%d zpd_max:%d` | `0x27CB7C` | 输入区数/上限 |
| `[DefocusInfoTranslator]select_area:%d` | `0x27CC1C` | 选中的区号 |
| `[DefocusFace]current top is tracking Face id:%d` | `0x27D18C` | 当前 top 人脸 |
| `[DefocusFace]PreFaceIsInLockOnRange id:%d min_df:%d` | `0x27D1BC` | 锁on范围判据 |
| `[DefocusFace]curr_top:%d select_top:%d` | `0x27D348` | 当前/选择 top |
| `[DefocusFace]curr_top = select_top FaceID:%d` | `0x27D370` | top 一致 |
| `[DefocusFace]Min reliable DF FaceID:%d min_df:%d` | `0x27D714` | 最小可靠 defocus |
| `[DefocusFace]Min Average DF FaceID:%d min_ave_df:%d` | `0x27D7DC` | 最小平均 defocus |
| `[judgeTrackingLost] full_count:%d lockon:%d pre_face_locked_on:%d face_locked_on:%d` | `0xE06214` | 丢跟踪判据 |
| `Face -> ObjTracking` / `Lost -> ObjTracking` / `ObjTracking->FaceTracking` | `0x284BC4/0x284BFC/0x285008` | 双跟踪器切换 |

### 3.2 最小 defocus 选择（◆）

`0x27BBE8` 的骨架：

```text
n = [desc+0x10]; if (n > 0x36C) n = 0x36D
mid = (byte[[this+0x478]+1] - 1) / 2  ; 取中点索引
if ([this + mid*0x10 + 4] != 1) ...  ; 中点候选是否有效
for i in 0..n-1:
    if ((B[i].type & 0x90DF) != 0x10) continue
    if (B[i].defocus < best) best = B[i].defocus
if (best == 0xFFFF8000) best = 0x8000
```

- 这是 **单峰最小值**，没有加权、没有 sum_df_abs。◆
- `byte[[this+0x478]+1]` 与中点索引说明它还会参考“当前 AF 框/中心”位置；完整几何约束未逐条闭环（◇）。
- 另一条路径 `[DefocusFace]Min Average DF` 用平均值，说明 Sony 至少有两套准则：**min 单点** 与 **min 平均**。◆（日志）/◇（切换条件）

### 3.3 人脸 priority：8 槽 + ID + 双眼（◆）

`0x284770`（`add priority face ID`）：

```text
i = 0
loop i=0..7:
    if (manager[0x2F58+i] == 0) -> 空槽，写入
    r6 += 0x550              ; 人脸记录 stride
...
链表节点插入 manager+0x4C0；计数 +0x4C8
printf("add priority face ID:%d", face->[+4])
```

- **槽数 = 8**（`cmp r4,#8`），标记数组在 `manager+0x2F58`。◆
- 人脸记录 stride **0x550**，`faceID @+4`。◆
- 双眼/双点：`+0x08/+0x0A` 与 `+0x10/+0x12` 两组 u16；`0x2847D2-0x2847F2` 分别对两组算到目标点 `[sb+4],[sb+6]` 的平方距离，取更近者。◇（“双眼中心”语义）
- `+0x2C` u16 参与“尺寸”判断；`+0x6E` s16 是 defocus。◆ 偏移/◇ 语义。
- `Priority Face Attribute date is updated.`（`0x27DA94`）+ `FRC error. RECOGNIZE & PRIORITY_SELECTED`（`0x281450`）说明 priority 是 **识别结果 + 选择结果** 两条路径共同更新。◆

### 3.4 眼位选择器：脸大小 → 比例的线性插值（◆ 公式）

`0x284884`，输入结构（◆ 偏移）：

| 偏移 | 类型 | 含义（◇ 命名） |
|---|---|---|
| `+0x00` | u8 | `upper_ratio` |
| `+0x01` | u8 | `lower_ratio` |
| `+0x02` | u16 | `face_size_min` |
| `+0x04` | u16 | `face_size_max` |
| `+0x06` | u16 | `range`（输入脸大小的夹取上限） |

校验（◆ 三条错误串）：
- `face_size_min >= face_size_max !`
- `lower_ratio >= upper_ratio !`
- `range_min <= range_max !`（CP 侧同族串 `0xE031A5`）

计算（◆ 指令 `0x2848B4-0x2848E4`）：

```text
lr = upper_ratio * face_size_max
r5 = lower_ratio * face_size_min
s  = (r5 - lr) / (face_size_min - face_size_max)
out = lr + (input_size - face_size_max) * s
```

等价于：**在 `[face_size_min, face_size_max]` 上把输出比例从 `upper_ratio` 线性插值到 `lower_ratio`**。`input_size` 先被 `range` 夹取。◆

> `TrackingEyeSelector can't use for HUMAN detection.`（`0x284850`）⇒ 该 selector **只用于非 HUMAN 主体**（动物/鸟等）；人眼走另一条。◆（串）/◇（范围）
> `[TrackingEyeSelector]range_min <= range_max !` 在 appFw 也出现，说明同一参数结构跨 MP/CP 两层。◆

### 3.5 主体类型如何进入选择

**枚举（◆，appFw `subject_recog`）**：

```text
SUBJECT_DETECTION_AUTO
SUBJECT_DETECTION_HUMAN
SUBJECT_DETECTION_ANIMAL_BIRD
SUBJECT_DETECTION_ANIMAL
SUBJECT_DETECTION_BIRD
SUBJECT_DETECTION_INSECT
SUBJECT_DETECTION_CAR_TRAIN
SUBJECT_DETECTION_PLANE
```

- 注意是 **CAR_TRAIN / PLANE / INSECT**，不是只有“人/动物/鸟”。◆
- `VAL_HAITA_setting_subject_detection_animal_eye_af_phase_2_0_*` 与 `..._general_shooting_mode_animal_eye_af_in_movie_*` 说明“动物眼 AF”是 **独立能力位**，且分 still/movie。◆
- 进入选择的路径：subject detection 结果 → `DefocusFace`/`DefocusKeypoint` → 按类型选 `[DefocusFace]` 或 `[DefocusKeypoint]` 分支（两套日志族并行）。◆
- `is_once_transfer_to_animal:%d`、`is_up_transfer_animal is false by df_valid_ratio!`、`[staple] is_animal_movie:%d` 表明 **animal 模式有“一次性转入/转出”**，且转出条件与 **df_valid_ratio** 有关。◆（串）/◇（阈值）

### 3.6 有没有“主目标/次目标”字段？

- ◆ 有：`curr_top` / `select_top` / `PreTopFaceID` / `current top`，以及 `0x27BD30` 把结果写入 **2 槽输出数组**（`out[0]`/`out[1]`）。
- ◇ 补证：`0x27BD30` 的清零循环只写 `out[0]/out[1]`（`r0=0,1`），随后按 `[manager+0x474]` 写 `out[i]` ⇒ 该路径的候选数实际 ≤2；这比“任意 N 个候选”更保守，也更像“主/次两槽”。
- ◇ 解释：`out[2]` + `curr_top/select_top` 很可能是 **top-1/top-2（主/次）** 的雏形；但没有字段名或结构声明直接写“primary/secondary”。
- ○ 未找到名为 primary/secondary 的独立结构体字段。

**结论：Sony 至少有“当前 top / 选中 top / 上一个 top”三个概念，以及一个 2 槽结果数组；不能直接说“有一个主目标字段”。**

---

## 4. 必答 3：跟踪参数

### 4.1 两张参数表（◆ 枚举全列）

**(a) 主体位移范围 `tracking_subj_shift_range`**（每类 5 档）：

| 主体 | 1 | 2 | 3（默认） | 4 | 5 |
|---|---|---|---|---|---|
| HUMAN | 1_NARROW | 2 | 3_STANDARD | 4 | 5_WIDE |
| ANIMAL | 1_NARROW | 2 | 3_STANDARD | 4 | 5_WIDE |
| BIRD | 1_NARROW | 2 | 3_STANDARD | 4 | 5_WIDE |
| INSECT | 1_NARROW | 2 | 3_STANDARD | 4 | 5_WIDE |
| CAR_TRAIN | 1_NARROW | 2 | 3_STANDARD | 4 | 5_WIDE |
| PLANE | 1_NARROW | 2 | 3_STANDARD | 4 | 5_WIDE |

证据：`VAL_setting_tracking_subj_shift_range_*_TRACKING_SUBJ_SHIFT_RANGE_*_1_NARROW/2/3_STANDARD/4/5_WIDE`（appFw），`PRM_setting_tracking_subj_shift_range_*`，以及六个 `EVENT_REMOTE_TRACKING_SUBJ_SHIFT_RANGE_*`。◆
默认 3 的依据：`3_STANDARD` 的命名 + 相机菜单惯例；未见代码写默认值（◇）。

**(b) 视频 AF 主体位移灵敏度 `movie_af_subj_shift_sens`**（5 档）：

`1_LOCKED_ON` / `2` / `3` / `4` / `5_RESPONSICE`（原文拼写，应为 RESPONSIVE）+ `INVALID`。◆

**(c) 按主体的跟踪/检测灵敏度**（每类一组）：

- `subject_recognition_{person,animal_still,bird,insect,car_train,plane}_tracking_sensitivity`
- `subject_recognition_{animal_still,bird,insect,car_train,plane}_detection_sensitivity`
- `setting_tracking_sensitivity_{animal,bird,insect,car_train,plane}`
- `setting_detection_sensitivity_plane` 等
- 枚举样本：`TRACKING_SENSITIVITY_ANIMAL_1_RESPONSIVE`、`_2`（只抓到 2 个值，完整档数 ○）
- `setting_af_tracking_sensitivity_for_speed_change`：`STABLE / STANDARD / RESPONSIVE`（3 档，still 注册恢复用）◆

**(d) 其它相关旋钮**：

- `animal_bird_priority`（动物/鸟优先）
- `animal_bird_detection_parts` / `detection_parts_*`（检测部位）
- `valid_detection_parts_switch_animal_bird0..3`（4 个部位开关位）
- `subject_recognition_animal_still_*`（静态动物单独一组）

### 4.2 取值/范围/作用

| 参数 | 取值 | 作用（◇，按命名/UI） | 分级 |
|---|---|---|---|
| shift range | 1..5，3=标准 | 允许目标相对 AF 框移动多大仍保持锁定；NARROW=更粘，WIDE=更容让 | ◆ 档位 / ◇ 作用 |
| movie AF shift sens | 1..5，1=LOCKED_ON，5=RESPONSIVE | 视频中目标位移后的跟随快慢 | ◆ 档位 / ◇ 作用 |
| tracking sensitivity | 至少 1_RESPONSIVE、2；完整档数 ○ | 跟踪器对目标运动的响应 | ◆ 存在 / ○ 数值 |
| detection sensitivity | 存在；档数 ○ | 检测器阈值（更易/更难检出） | ◆ 存在 / ○ 数值 |
| AF tracking sens for speed change | STABLE/STANDARD/RESPONSIVE | 注册恢复（Recall）时按速度变化切换灵敏度 | ◆ 3 档 / ◇ 作用 |
| animal eye AF phase 2.0 | NOT_SET / ANIMAL / NOT_SUPPORT | 动物眼 AF 能力位（still + movie） | ◆ |

> **没有找到“数值范围”的字节级证据**：枚举是菜单档位，实际存 u8/u16、以及每档对应的内部系数，均未闭环（○）。不要编造 1..5 对应的具体像素/帧数。

### 4.3 与 `sa_bayes_tracker` / `target_area_tracker` 的对应

- ◆（来自 490，AF1.bin 模块目录）：存在 `sa_bayes_tracker.bin`、`sa_bayes_tracker_edge.bin`、`sa_target_area_tracker.bin`。
- ◆（本次 CP 反汇编）：存在 **FaceTracking ↔ ObjTracking** 两态切换串：`Face -> ObjTracking`、`Face Stabilized (ObjTracking on)`、`Lost -> ObjTracking`、`ObjTracking Failed`、`ObjTracking->FaceTracking`；`[Object] m_object_tracking_mod:%d`、`[Animal] m_object_tracking_mod:%d`。
- ◇ **对应假设**：
  - `tracking_subj_shift_range_*` → **target_area_tracker** 的关联门/搜索窗（NARROW 小窗、WIDE 大窗）；
  - `tracking_sensitivity_*` / `movie_af_subj_shift_sens` → **bayes_tracker** 的过程噪声/滞回（RESPONSIVE 小滞回、LOCKED_ON 大滞回）；
  - `sa_bayes_tracker_edge` → 目标贴边/出框时的边界处理（`ExpandJudgeAfareaOverlapArea angle:%d` 旁证）。
- ○ 没有找到参数名与模块名同现的字符串或调用点，**不能声称“shift range 直接写进 target_area_tracker 的某个字段”**。

### 4.4 双跟踪器状态机（◆ 串，◇ 迁移条件）

```text
FaceTracking --(face lost/failed)--> ObjTracking
ObjTracking  --(face re-stabilized)--> FaceTracking
             --(failed)--------------> Lost / 重初始化
```

- `[DefocusFace]Tracking for a face` / `Tracking for not faces`（`0x27CFE8/0x27D00C`）是分支入口。◆
- `judgeTrackingLost` 用 `full_count / lockon / pre_face_locked_on / face_locked_on` 四个量判丢。◆
- `out_of_lockon_range_count :%d reset` / `:%d th:%d`（`0x2A2DD4/0x2A2E1C`）说明有 **连续出界计数器 + 阈值**；具体阈值 ○。

---

## 5. 必答 4：PDAF

### 5.1 ID / PRM 清单（◆ 全为 appFw 字符串）

| 名称 | 类型 | 方向 | 证据(file) |
|---|---|---|---|
| `NID_FOCAL_PLANE_PHASE_STATUS` | Notification ID | CP→AP 状态 | `0x4C0B26F` |
| `PID_SET_FOCAL_PLANE_PHASE_DETECTION` | Parameter ID | AP→CP 设置 | `0x4C0CC40` |
| `PRM_LensFocalPlanePhaseDetectionAFSupport` | 参数 | 镜头能力 | `0x4C33A10` |
| `PRM_focal_plane_phase_detection_area_support` | 参数 | 区域能力 | `0x4C54C15` |
| `PRM_setting_phase_detection_af_area` | 参数 | 菜单开关 | `0x4C5A1BD` |
| `PRM_HAITA_LensFocalPlanePhaseDetectionAFSupport_LensContrastAFSupport_lens_information` | 组合参数 | 镜头信息 | `0x4C3635A` |
| `PRM_HAITA_exposure_mode...` | 组合参数 | 曝光模式×能力 | `0x4C362F6` |
| `m_focal_plane_phase_status_msg` | 成员名 | 状态消息 | `0x4F154D5` |
| `m_focal_plane_phase_detection_msg` | 成员名 | 设置消息 | `0x4F15E06` |
| `CP: pGFW: SET_FOCAL_PLANE_PHASE_DETECTION[%d]` | CP 命令 | 最终执行 | CPAPP `0x3085E4` |

### 5.2 语义链（◆ 命名/枚举，◇ 顺序，○ 数值）

```text
镜头 EEPROM/协议
  └─ LensFocalPlanePhaseDetectionAFSupport ∈ {SUPPORTED, NOT_SUPPORTED, NA}
  └─ LensContrastAFSupport             ∈ {SUPPORTED, NOT_SUPPORTED}
  └─ Lens_Information_Contrast_AF_Focal_Plane
        ∈ {NOT_SET, TYPE_NONE|TYPE_MOUNT × AF_SUPPORTED|NOT_SUPPORTED|NA}
        │
        ├─ focal_plane_phase_detection_area_support ∈ {NONE, CENTER_ONLY, FULL}
        ├─ exposure_mode（MOVIE/STILL）× 上述能力 → HAITA 组合值
        ▼
setting_phase_detection_af_area ∈ {ON, OFF}   +   hybrid_af_mode ∈ {ON, OFF}
        ▼
PID_SET_FOCAL_PLANE_PHASE_DETECTION  ──►  CP `pGFW: SET_FOCAL_PLANE_PHASE_DETECTION[%d]`
        ▼
NID_FOCAL_PLANE_PHASE_STATUS  ◄──  CP 相位检测状态
        ▼
defocus / 驱动（Sony 侧未在包内闭环，○）
```

**要点：**

1. **能力是先决条件**：`PRM_*_LensFocalPlanePhaseDetectionAFSupport` 与 `PRM_LensContrastAFSupport` 同时参与组合参数；`CAUTION_ID_FACTOR_CAM_LENS_FOCAL_PLANE_PHASE_DETECTION_NOT_SUPPORT_MSG` / `..._AREA_CENTER_ONLY` 是用户可见的“镜头不支持/仅中心”告警。◆
2. **区域能力只有三档**：NONE / CENTER_ONLY / FULL；`PRM_setting_phase_detection_af_area` 是 ON/OFF 开关，`hybrid_af_mode` 是 ON/OFF，`extern_menu_hybrid_af` 是 OFF/AUTO（菜单外部值）。◆
3. **NID vs PID**：NID 是“通知/状态”命名空间（`NID_AF_AREA`、`NID_AF_AREA_POINT_STATUS`、`NID_LENS_INFORMATION` 同族），PID 是“设置/参数”命名空间（`PID_SET_AF_AREA` 同族）；两者在 appFw 的 ID 表里成对出现。◆（命名）/◇（方向）
4. **相位状态如何变 defocus/驱动**：Sony 包内只有消息层与 CP 命令层，**本次未定位到**类似松下 `0x389390` 的相位→defocus 计算函数（○）。因此只能写到“状态进入 NID，CP 侧有 `SET_DEFOCUS_CONTROL[%d]` 与 `SET_FOCUS_DRIVE[%d:%d:%d]` 两条下游命令”，不能编公式。

### 5.3 相位/对比度/混合 AF 三者的关系

- `PRM_setting_phase_detection_af_area`（相位检测区域开关）
- `PRM_LensContrastAFSupport`（镜头对比度 AF 能力）
- `HYBRID_AF_MODE_ON/OFF` + `EXTERN_VAL_HYBRID_AF_OFF/AUTO`
⇒ Sony 把“相位开/关”和“混合 AF 模式”分成两层：**能力/区域** 与 **策略**。◆（枚举）/◇（策略触发条件）

---

## 6. 必答 5：镜头驱动

### 6.1 命令与参数（◆ 格式串；◇ 语义）

| 命令 | 格式串 | 参数个数 | 已证访问点 |
|---|---|---:|---|
| `SET_FOCUS_DRIVE` | `FW: SET_FOCUS_DRIVE[%d: %d: %d]` | 3 | `0x305D44-0x305D98`：`[arg+8]→+0x74C`、`[arg+9]` 1/2→`+0x74D` 累加 ±1 |
| `SET_FOCUS_CONT_DRIVE` | ` pGFW: SET_FOCUS_CONT_DRIVE[%d %d]` | 2 | 格式串 `0x305DF1`；宿主未定位（○） |
| `SET_TOUCH_SPOT_FOCUS` | `FW: SET_TOUCH_SPOT_FOCUS[%d, %d, %d]` | 3 | `0x305570-0x3055D8`：`[arg+4]→+0x5F0`、`[arg+8]→+0x834`、`[arg+0xA]→+0x836`、`+0x744=3` |
| `SET_DEFOCUS_CONTROL` | ` pGFW: SET_DEFOCUS_CONTROL[%d]` | 1 | 格式串 `0x306ED9`；宿主未定位（○） |
| 同区未命名 handler | — | — | `0x305DBC` 附近写 `+0x754/+0x758`（命令名未定，◇） |
| `SET_MOVIE_AF_REFOCUS_POINT` | `FW: SET_MOVIE_AF_REFOCUS_POINT[%d, %d, %d]` | 3 | 格式串 `0x3084CC` |
| `SET_STEPFOCUS` | ` pGFW: SET_STEPFOCUS[%d: %d]` | 2 | `0x309B45` |
| `SET_FOCUS_HOLD_MODE` | `FW: FOCUS_HOLD_MODE[%d]` | 1 | `0x306FEC` |

- `SET_TOUCH_SPOT_FOCUS` 的两轴是 **u16**（`ldrh [r0+8]/[r0+0xA]`），第三参是 u32/模式；这是“点触对焦”的坐标+模式三参数。◆ 类型/◇ 第三参语义。
- `SET_FOCUS_DRIVE` 的 `+0x74D` 是 **有符号方向累加器**（1→+1，2→−1），`+0x74C` 是模式字节。◆
- 已定位的 focus drive / touch / 未命名 handler 都写 **同一个 CP 状态块 `0x10FE5D0`**（见下），只是偏移不同。◆

### 6.2 CP 状态块 `0x10FE5D0`（◆ 偏移）

| 偏移 | 类型 | 写入/读取 | 语义（◇） |
|---|---|---|---|
| `+0x5F0` | u32 | `SET_TOUCH_SPOT_FOCUS` 写 | 对焦目标值/参数 |
| `+0x744` | u32 | touch 写 3 | 命令/模式码 |
| `+0x74C` | u8 | focus drive 写 | 模式 |
| `+0x74D` | u8 | focus drive 累加 | 有符号方向/步数 |
| `+0x754` | u32 | 同区未命名 handler 写 | 目标位置/步进（命令名未定） |
| `+0x758` | u32 | 同区未命名 handler 写 1/0 | 刷新/有效标志（命令名未定） |
| `+0x834` | u16 | touch 写 | X |
| `+0x836` | u16 | touch 写 | Y |
| `+0x833/+0x841/+0x842` | u8 | 自增 | 计数/统计 |

> 该块与 `0x1407744`（lens-status 指针）、`0x104C730`（AF/lens state）**不是同一个结构**；`0x10FE5D0` 是 CP 内部命令状态，`0x1407744` 是镜头状态输入，`0x104C730` 是跨模块标志块。◆（地址/访问）

### 6.3 lens-status `0x1407744` 与 `0x104C730`（◆ 位域）

`0x888A80` 解码（◆）：

```text
p = *(u32*)0x1407744
v = *(u32*)(p+0x15A)              ; 4 字节 LE
if (v & 0x001000) out3 |= 0x04
if (v & 0x008000) out3 |= 0x08
if (v & 0x200000) out3 |= 0x10
b = *(u8*)(p+0x16C)
if (b & 0x08) out3 |= 0x20 else out3 &= ~0x20
if (mode == 4 && (*(u8*)(p+0x51) & 0x20)) out0 |= 0x80
if (mode == 5 && sub_0x8870DA(0x5A) == 1) outA |= 0x01
```

| 字段 | 位 | 输出 | 证据 |
|---|---|---|---|
| `+0x15A` u32 | bit12 `0x1000` | 状态 bit2 (`|=4`) | `0x888B0A-0x888B16` |
| `+0x15A` u32 | bit15 `0x8000` | 状态 bit3 (`|=8`) | `0x888B36-0x888B40` |
| `+0x15A` u32 | bit21 `0x200000` | 状态 bit4 (`|=0x10`) | `0x888B60-0x888B6A` |
| `+0x16C` u8 | bit3 `0x08` | 状态 bit5 (`|=0x20`)，否则清 | `0x888B7E-0x888B90` |
| `+0x51` u8 | bit5 `0x20`（仅 mode 4） | 输出 `0x80` | `0x888B94-0x888BA8` |
| `+0x1BC/+0x1BD` | u8×2 | 进 `0x3C43AC` 回调 | `0x2AA016-0x2AA030` |
| `+0x2B/+0x2C` | u8×2 → u16 | 进 `0x88F5D6` | `0x2AA050-0x2AA05C` |

`0x104C730+0x17`：**lens-unknown 门**。`0xA9D718`：

```text
if (*(u8*)0x14F3774 != 1) return r0   ; 总开关未开，保持调用者值
if (*(u8*)(0x104C730+0x17) != 0) return r0   ; 镜头未知，保持
return 0                               ; 已知，强制 0
```

⇒ `0x104C730+0x17 != 0` 很可能是“镜头未知/通信失败”标志；该包装器的输出被 5 处 lens-af/LIF/lens-status 宿主用来决定走哪条分支。◆ 指令 / ◇ 语义。

### 6.4 注入点（◆）

`deep4_lensaf_verify.json` 的 5 个 recipe offset 全部落在 lens-af / lens-status 宿主；魔改把原来的 `bl` 改成 `bl 0xA9D718`，并在洞内重写。官方该洞全零。⇒ 这 5 处是 **魔改注入点**，不是 Sony 原厂 AF 算法入口。◆

---

## 7. 必答 6：AF 菜单 MP→CP

### 7.1 唯一直接证据

```
cp_af_window_focus_area_t
convert_focus_area_mp_to_cp(view_mp_af_window::af_area_type_t)
```
（appFw.so.custom file `0x37FB440`，是一段函数签名/`__PRETTY_FUNCTION__` 字符串）

- **输入类型**：`view_mp_af_window::af_area_type_t`（MP/视图侧的 AF 区类型枚举）
- **输出类型**：`cp_af_window_focus_area_t`（CP 侧的 AF 窗口区类型枚举）
- 函数体未定位（字符串不是代码入口；appFw 无 symtab，dynsym 也没有该符号）⇒ **具体数值映射 ○**。

### 7.2 Sony 的 AF 区类型（◆ 类型名，◇ 归纳）

appFw 的 model 层至少有这些并列类型/函数：

| 类型/函数 | 含义（◇） |
|---|---|
| `setting_autofocus_area_contrast_detect_af_t` | 对比度 AF 区（wide/zone 主类型） |
| `setting_autofocus_area_contrast_detect_af_flexible_spot_t` | 柔性 spot |
| `autofocus_area_spot_YUV_x_type` | spot 的 YUV 坐标类型 |
| `autofocus_area_zone_t` | zone |
| `setting_autofocus_area_custom_t` | custom |
| `tracking_af_set` / `tracking_frame_type_t` | tracking |
| `vh_af_area_orientation_information_t` | 横竖持机两套 AF 区 |
| `focus_area_frame_type_t` / `focus_area_focusing_status_t` | 显示帧类型/对焦状态 |
| `cp_af_window_focus_area_t` | CP 最终窗口区类型 |

⇒ **Sony 在 MP 层按“模式（wide/zone/spot/custom/tracking）+ 横竖 + 显示状态”建模，到 CP 只保留一个 `cp_af_window_focus_area_t`。** 这个“多对一归一化”就是 `convert_focus_area_mp_to_cp` 的职责。◆ 类型名/◇ 归纳。

### 7.3 与松下 6 槽/13×5 的对应

| Sony | 松下对应 | 说明 |
|---|---|---|
| `cp_af_window_focus_area_t` | `0x115C0CA98 + cur*0x3CC` 的 6 槽区表（`cur=ctx+0x8E`） | 都是“下游执行用的区矩形” |
| MP 层 wide/zone/spot/custom/tracking | `0x115C21A70` 区描述符的 `+0x56` 区数 / `+0x58` 形态（`0x388100` 读） | 松下把“区数/形态”放在描述符，不是枚举 |
| MP→CP 归一化 | `0x321090` 按点位置选槽（◇，480 §7） | 松下是“按点选 6 槽之一”，Sony 是“类型枚举映射” |
| 区矩形 | `+0x340..+0x346` 四边 u16 | 松下的矩形在槽内，Sony 在候选区数组 |

**给松下的最小改造**：不必引入 Sony 的枚举；在 `0x115C21A70` 描述符增加一个 `area_type` 字节（wide/zone/spot/tracking），让 `0x321090` 选槽时同时看类型，而不是只看点位置。◇

---

## 8. 必答 7：松下可借鉴的 5 条

> 选取原则：Sony 有 **结构/参数/控制点** 证据，松下能找到 **同层落点**，且改动可在现有 13×5/6 槽框架内做。

### ① 多候选 + 每候选 defocus，而不是单格直方图

- **Sony 证据**：候选区 A（16 B 矩形，`manager+0x470/0x474`）+ 源区 B（0x20 B，`+0x04` s32 defocus，`0x27BBE8` 取 min）。◆
- **松下落点**：`0x391E30`（13×5 直方图，输出单格+score）、`0x395020`（格→点）。在 `0x395020` 返回前保留 top-N 格的 **defocus/置信**，而不是只留一个 `(col,row)`。
- **改法**：`0x391E30` 输出 top-3 格及分数；`0x395020` 对每个候选格查 `0x388100`，选第一个过资格的；全不过再回退旧点。◇
- **收益**：直接抑制“13×5 单格跳变”。

### ② 人脸 priority 8 槽 + faceID + 双眼坐标

- **Sony 证据**：`manager+0x2F58[0..7]`、链表 `+0x4C0/+0x4C8`、face `ID@+4`、双眼 `@+8/+0xA`/`@+0x10/+0x12`、`add priority face ID:%d`。◆
- **松下落点**：PFID 注册人脸（485/11b）目前只到“匹配/眼位”，没有“优先脸 ID 列表”。可在 `0x395020` 后置（11b §6.2 已给最小补丁面）加 8 槽 priority 表；命中注册脸的格加权。
- **改法**：注册脸匹配输出 `faceID`；`0x395020` 选格时优先取 priority 表内的格；无命中再走原分数。
- **注意**：Sony 的 8 槽是 **跟踪人脸** 槽，不等于“注册人脸库”；松下要把“注册身份”和“当前跟踪槽”分开。

### ③ 眼位/脸大小 → 阈值线性插值

- **Sony 证据**：`0x284884` 五字段 + 线性插值公式（§3.4）。◆
- **松下落点**：PFID 眼位/人脸框（485）；目前没有“按脸大小调阈值”的结构。
- **改法**：在 PFID 输出后加一个小函数：输入脸宽/高，输出 eye 判定阈值；参数 5 个（upper/lower ratio、size min/max、range），默认值可先用 Sony 同构（如 upper=…, lower=…），但 **Sony 的具体数值未在包内**（○），需实测标定。
- **价值**：远处小脸不再用近处大脸的阈值。

### ④ 按主体类型分参数（6 类 × 5 档 shift range）

- **Sony 证据**：`PRM_setting_tracking_subj_shift_range_{human,animal,bird,insect,car_train,plane}`、`VAL_*_1_NARROW..5_WIDE`、`MOVIE_AF_SUBJ_SHIFT_SENS_1_LOCKED_ON..5_RESPONSIVE`。◆
- **松下落点**：7 个 VPMN 模型只输出检测框（481 §1），AF 侧 `0x391E30/0x395020` 对所有人/动物/车用同一套参数。
- **改法**：在 `0x4B2888` 的 subject 记录里已有 `class`（1..17，`subject_select_fields.csv` 行 35）；把 class 映射到 6 类，AF 选格时按类取“位移范围/灵敏度”两字节；先做 still，movie 单独一套。
- **注意**：Sony 的 detection sensitivity 与 tracking sensitivity 是 **两个** 参数，不要合成一个。

### ⑤ 显式 FaceTracking ↔ ObjTracking 状态机 + 丢跟踪判据

- **Sony 证据**：`Face -> ObjTracking` / `Lost -> ObjTracking` / `ObjTracking->FaceTracking` / `ObjTracking Failed`；`judgeTrackingLost` 的 `full_count/lockon/pre_face_locked_on/face_locked_on`；`out_of_lockon_range_count`。◆
- **松下落点**：ATR/短时保持（481 §4）；目前“失败下一帧重判”（10b §2.1），没有显式两态。
- **改法**：在 `0x393FE4/0x395020` 外层加一个 2 bit 状态（FACE/OBJ），失败时先转 OBJ 保持 N 帧，再失败才回中心；N 用 `out_of_lockon_range_count` 同构计数器。
- **价值**：遮挡/转头时不立即跳回中心，和 Sony 的“Lost→ObjTracking”一致。

---

## 9. 未决与可验证方法

| # | 未决 | 现状 | 怎么验（只读/离线） |
|---|---|---|---|
| 1 | 候选区 A 的 4 个 u32 坐标单位 | ○ `%3u` | 在 CP 里找写 `+0x470` 数组的调用者，追坐标来源；或运行时 dump |
| 2 | `manager+0x474` 上限 | ○ | 找 `+0x474` 的写点/分配大小 |
| 3 | 7 档表 241/240/… 的语义 | ◇ | 找 `0x27BE40` 的调用者，看 `[obj+0x18]` 由谁写 |
| 4 | `num_no_err…` 0x3C 块属于谁 | ◆ 结构/◇ 归属 | 找 `0x27CC6C` 的调用者，回溯 base |
| 5 | shift range 每档的内部系数 | ○ | AF1.bin 的 `sa_target_area_tracker` 若可解析，找参数入口 |
| 6 | PDAF 状态→defocus 公式 | ○ | appFw 的 `NID_FOCAL_PLANE_PHASE_STATUS` 消费点；CP 的 `SET_DEFOCUS_CONTROL` 宿主 |
| 7 | `convert_focus_area_mp_to_cp` 数值映射 | ○ | appFw 无符号表；可按 ADRP+ADD 找字符串引用，再反汇编 switch |
| 8 | `SET_FOCUS_CONT_DRIVE` / `SET_DEFOCUS_CONTROL` 宿主 | ○ | 同法找格式串 ADR/字面量 |
| 9 | 人眼 vs 动物眼两条路径 | ◇ | `TrackingEyeSelector can't use for HUMAN` 的反向：找人脸眼位选择器 |
| 10 | 主/次目标字段 | ◇ 2 槽输出 | 追 `0x27BD30` 的 out[2] 消费点 |

---

## 附录 A · 地址速查

### CPAPP-B.BIN（VA = file + `0x108000`）

| VA | file | 用途 |
|---|---|---|
| `0x27BA3C` | `0x173A3C` | AFarea 调试入口 |
| `0x27BAE0` | `0x173AE0` | 子区 start_idx/idx_size |
| `0x27BB64` | `0x173B64` | foreground ratio |
| `0x27BBE8` | `0x173BE8` | 源区 min defocus 选取 |
| `0x27BD30` | `0x173D30` | 候选区遍历/打印 |
| `0x27BDF0` | `0x173DF0` | status/active/type |
| `0x27CC6C` | `0x174C6C` | 0x3C 统计块/四元组 |
| `0x27D074` | `0x175074` | priority face 选择 |
| `0x27D1F0` | `0x1751F0` | top face 链表维护 |
| `0x284770` | `0x17C770` | add priority face（8 槽） |
| `0x284884` | `0x17C884` | TrackingEyeSelector |
| `0x888A80` | `0x780A80` | lens-status 解码 |
| `0xA9D718` | `0x99D718` | lens 注入包装 |
| `0x305570` | `0x1FD570` | SET_TOUCH_SPOT_FOCUS |
| `0x305D44` | `0x1FDD44` | SET_FOCUS_DRIVE |
| `0x10FE5D0` | — | CP 对焦命令状态块 |
| `0x1407744` | — | lens-status struct 指针 |
| `0x104C730` | — | AF/lens state block |
| `0x14F3774` | — | lens 注入总开关 |

### appFw.so.custom（file offset）

| file | 内容 |
|---|---|
| `0x37FB440` | `convert_focus_area_mp_to_cp` 签名串 |
| `0x4C0B26F` | `NID_FOCAL_PLANE_PHASE_STATUS` |
| `0x4C0CC40` | `PID_SET_FOCAL_PLANE_PHASE_DETECTION` |
| `0x4C33A10` | `PRM_LensFocalPlanePhaseDetectionAFSupport` |
| `0x4C583BB..` | `PRM_setting_tracking_subj_shift_range_*` |
| `0x4E87000..` | `VAL_*_TRACKING_SUBJ_SHIFT_RANGE_*_1_NARROW..5_WIDE` |
| `0x4E8D0A5..` | `VAL_setting_movie_af_subj_shift_sens_*` |
| `0x4DCC822..` | `VAL_setting_subject_detection_*` |
| `0x4C2E3A0` | `translate_focus_area_frame_type_app_to_infra` |

### 松下对照（引用 480/481/数据表）

| 项 | 地址 |
|---|---|
| AF 区表 6×0x3CC | `0x115C0CA98`，矩形 `+0x340..0x346` |
| 区描述符 | `0x115C21A70`，`+0x56` 区数 / `+0x58` 形态 |
| 当前槽 | `ctx+0x8E` |
| 13×5 选格 | `0x391E30` → `0x395020` → `0x3915B0` |
| 41×19 PDAF 资格 | `0x388100`（779 格） |
| PD 主计算 | `0x389390` |
| defocus→脉冲/镜头 | `0x382C70` → `0x382CF0` |
| 光圈门 | `0x374450` |
| AI 类别记录 | `[0x4B2888]+0x2958`（40×24 B，class@+0x12） |

---

## 附录 B · 证据索引

| 证据 | 路径 |
|---|---|
| RTOS/CP 字符串 234 条 | `462-data/02-partitions/evidence/rtos_af_rtos_scan.json` |
| appFw 字符串 398 条 | `462-data/03-appli/evidence/rtos_af_appfw_scan.json` |
| CP 启动/注入反汇编 | `462-data/02-partitions/evidence/rtos_af_boot_disasm.txt` |
| focus 注入 5 点 | `462-data/02-partitions/evidence/rtos_af_focus_inject.json` |
| 官方/魔改 lens-af 差分 | `462-data/04-versiondiff/evidence/deep4_lensaf_verify.json` |
| CP focus 函数分组 | `462-data/02-partitions/evidence/deep3_fun_groups.json`（`0x170000`/focus，19 函数） |
| appFw 全量 AI 关键词 | `462-data/03-appli/evidence/ai_keyword_hits.json`（2,680 串） |
| 本次提取脚本 | `AI识别全景/work/extract_cpapp.py`（生成 `work/CPAPP-B.BIN`，16 MB 固件副本只在本地临时，分析后已删除，可随时重建） |
| 本次反汇编脚本 | `AI识别全景/work/find_adr.py` |
| Sony 交付报告 | `462-SonyA7M4_交付包/03_报告/SonyA7M4_v013_字节级拆解报告.md`（无 AF 专章） |

### 复核命令（本地）

```powershell
python analysis\AI识别全景\work\extract_cpapp.py
python analysis\AI识别全景\work\find_adr.py
# 任意 VA 的字符串/指令：
python -c "d=open(r'analysis\AI识别全景\work\CPAPP-B.BIN','rb').read(); print(d[0x173AA8:0x173B00])"
```

---

*本文完。一句话：**Sony 的 AF 模型是“多层区结构 + 最小 defocus + 8 槽人脸优先级 + 按主体分参数 + 显式 PDAF 能力链”；最该学的是“多候选 + 可靠性/defocus 并行”，不是某个公式。***
