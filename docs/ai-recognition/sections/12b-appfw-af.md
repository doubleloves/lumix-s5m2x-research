# 12b · Sony appFw.so 的 AF 区映射 / 优先级 / 跟踪层

> 对象：`analysis/462-data/03-appli/evidence/appfw2/appFw.so.custom`（99,221,508 B，AArch64 ET_DYN，Sony A7M4 v0.13 魔改；官方对照 `appFw.so.official` 98,212,632 B）。
> 方法：静态反汇编（capstone 5.0.7，AArch64）+ `.rodata` 字符串 xref（ADRP+ADD 全量扫描）+ `.data.rel.ro` 指针表 + CPAPP-B.BIN（ARM32）字符串取证。**只读本地，未上机、未改固件。**
> 证据分级：**◆** 反汇编/数据直读；**◇** 由代码结构可复现的推断；**○** 未决。
> 本段脚本与中间产物：`analysis\AI识别全景\drafts\12b\`。
> 地址口径：appFw.so 的 `.text`/`.rodata` 是 **VA = file offset**（同像映射，◆ 见 `appfw2/elf_parse.json`）；正文中的 `0x……` 若无特别说明均为该口径。CPAPP-B 用**文件偏移**。

---

## 0. 一页结论

1. **命名订正（◆）**：`view_mp_af_window` / `cp_af_window` 里的 **mp / cp 不是"主处理器 / 相机处理器"**。`convert_focus_area_mp_to_cp` 与 `convert_zone_position_mp_to_cp` 只被 `view_mp_af_window::send_to_mp_distributor()`（VA `0x18B7228`）调用，属于 **UI 视图层（MVVM）** 的 ViewModel→分发器映射；它们与 `Camera::CamUserIf::set_param_af_area_msg`（app→CP 真实通道）是两条完全不同的链。把 mp/cp 直接读成 MPU/CP 会得出错误分工。
2. **AF 区类型是三层枚举（◆）**：
   - 模型层 `model::setting_autofocus_area_contrast_detect_af_t` 7 个值（0…6，另有 tracking 子类 12 个）；
   - 视图层 `view_mp_af_window::af_area_type_t` **24 个值（0…23）**，由 lambda `0x2419320` 组合四元组算出；
   - "CP"（视图内容层）`cp_af_window_focus_area_t` **只有 5 个有效值（1…5）+ 0=无效**，用 24 字节跳表 `0x37FB118` 映射。
3. **9 宫格 zone 是两级置换（◆）**：模型 zone(0…8) → 视图 zone `[1,0,4,7,2,5,8,6,3]` → CP zone `[2,1,5,9,3,6,8,4,7]`；**复合结果恰为 0…8 → 1…9 恒等+1**。zone 矩形查表 `0x4AF1B48`（2 种画幅 × 10 槽 × (x,y,w,h)）。
4. **app→CP 的 AF 区消息在 `set_af_area_i`（VA `0x35E6320`）里组包（◆）**：`Camera::CamUserIf::set_param_af_area_msg` 的字段偏移已逐条读出（+0x08 区类型、+0x0A/+0x0C 点坐标、+0x12 zone、+0x16/+0x17 标志、+0x1A custom 索引、+0x1C/+0x1E 自定义宽高）。坐标是 **u16 直拷**，该函数内**没有比例换算**（换算发生在上游 model；单位字符串只写 `YUV`，◇ 未定量）。
5. **优先级人脸在 CP 侧（◆）**：`curr_top` / `select_top` / `FaceID` / `add priority face ID` / `Camera::FC::DataMonFace` / `fc_alg_judge_tracking_face.cpp` 全部只出现在 **CPAPP-B.BIN（ARM32）**；appFw 里 `curr_top`/`select_top` 字符串命中 **0**。appFw 只负责把 `PID_SET_FACE_PRIORITY_TRACKING_MODE=0x408D`、`PID_SET_FACE_SELECT=0x4092` 等参数下发，并接收人脸框结果。**"8 槽"本段未证实 → ○**。
6. **主体识别 6 类参数（◆）**：HUMAN/ANIMAL/BIRD/INSECT/CAR_TRAIN/PLANE；shift range 与 tracking sensitivity 各是 1…5（NARROW…WIDE）。`master_input_event` 的 11 个 `process_EVENT_REMOTE_TRACKING_*` 处理函数在 `0x1BBD080…0x1BBD938`，把 1…5 换成**每个主体各一段连续内部事件码**（如 HUMAN shift=0x141B…0x141F、BIRD sens=0x1445…0x1449）。
7. **参数面是"名字表 + 数字 ID"（◆/◇）**：`.data.rel.ro` 有 PID 表（338 项，16 B/项，名字 + u64，**低 32 位即 PID，◆**）与 PRM 名字表（3341 项，8 B/项，纯指针数组；**下标即 PRM 号 ◇**——表内无显式 id 字段，按数组序与命名唯一性推断）。AF 相关号段：`PID_SET_AF_AREA=0x4023`、`PID_SET_ZONE=0x4035`、`PID_SET_FACE_PRIORITY_TRACKING_MODE=0x408D`；`PRM_setting_tracking_subj_shift_range_human..plane=2957..2962`、`PRM_setting_tracking_sensitivity_animal..plane=2963..2967`。

---

## 1. 命名订正：mp / cp 到底指什么（先破一个坑）

起始点给的字符串：

```
cp_af_window_focus_area_t convert_focus_area_mp_to_cp(view_mp_af_window::af_area_type_t)
cp_af_window_zone_position_t convert_zone_position_mp_to_cp(view_mp_af_window::zone_position_t)
```

xref 与调用图（◆）：

| 项 | 证据 |
|---|---|
| 字符串位置 | `0x37FB440` / `0x37FB4A0`（= file 58,700,864 / 58,700,960），均在 `.rodata` |
| 唯一代码 xref | `0x18B5ACC` / `0x18B5B60`（错误分支里的日志参数，不是函数入口） |
| 真实函数 | `0x18B5A78`（24 值 switch）/ `0x18B5AF4`（9 值 switch） |
| 全部调用点 | `0x18B7338`、`0x18B7450`、`0x18B7478`、`0x18B751C`（area）；`0x18B734C`、`0x18B7528`、`0x18B75A0`（zone） |
| 宿主函数 | `view_mp_af_window::send_to_mp_distributor()`，VA `0x18B7228`，≈0xA24 B |
| 宿主函数的上级 | 视图层 `view_mp_af_window`（typeinfo 串 `B17view_mp_af_window` @`0x37FB1A7`，文件名 `cons/view_mp_af_window.cpp` @`0x37FB1D1`） |

也就是说：这两个 convert 是 **UI 侧"给 AF 框选画法"的分类**（5 种画法 + 9 个格位），由 `mp_distributor`（UI 分发器，字符串 `14mp_distributor` @`0x37B3F58`）消费。**appFw 真正发给 CP 的 AF 区参数是另一条链**：`infra_wrapper_imaging::detail::set_af_area_i` → `Camera::CamUserIf::set_param_af_area_msg`（见 §4）。两条链的枚举值域不同（5 vs 6），不能混用。

> 结论：本报告把 `mp/cp` 一律写成"视图层/内容层（UI）"，把 CP 写成 `CPAPP-B`。任务书里"MP 的 AF 区矩形怎么变成 CP 窗口"应拆成两问：(a) UI 画法映射 = 本文 §2/§3；(b) 相机参数下发 = §4。

---

## 2. AF 区类型枚举（三层，全部可复算）

### 2.1 模型层：`setting_autofocus_area_contrast_detect_af_t`（7 值）+ 子参数

反汇编 `0x2419320`（`translator_mp_af_window::translate` 的 lambda，签名串 `0x436F2F8`）：

```
0x2419324  cmp  w0,#6          ; w0 = af mode, 0..6
0x241932c  b.hi error
0x2419330  adrp x4,#0x4366000 ; 0x4366CD8 = 7 字节跳表
0x2419338  ldrb w0,[x4,w0]
0x241933c  adr  x4,#0x2419348 ; case base
0x2419340  add  x0,x4,w0,sxtb #2
0x2419344  br   x0
```

跳表 `0x4366CD8 = [27,0,3,5,29,43,31]`，case base `0x2419348`，逐项落点（◆）：

| mode | 落点 | 行为 | 视图 `af_area_type_t` |
|---:|---|---|---:|
| 0 | `0x24193B4` | `mov w0,#0` | 0 |
| 1 | `0x2419348` | `mov w0,#1` | 1 |
| 2 | `0x2419354` | `mov w0,#2` | 2 |
| 3 | `0x241935C` | 再按 `w1`=flexible spot 尺寸（0…4）查表 `0x4366CE0=[68,0,2,6,4]` | 3 / 4 / 5 / 7 / 6 |
| 4 | `0x24193BC` | `mov w0,#8` | 8 |
| 5 | `0x24193F4` | 再按 `w3`=tracking 子类（0…11）查表 `0x4366CE8` | 12…23（见下） |
| 6 | `0x24193C4` | 再按 `w2`=custom（0/1/2）→ 9 / 10 / 11 | 9/10/11 |

- flexible spot 尺寸映射（◆）：`s=0→3, 1→4, 2→5, 3→7, 4→6`（注意 3/4 顺序互换）。
- tracking 子类映射（◆，表 `0x4366CE8=[32,0,2,4,6,8,14,12,10,16,18,20]`，case base `0x2419414`）：`t=0→12, 1→13, 2→14, 3→15, 4→16, 5→17, 6→20, 7→19, 8→18, 9→21, 10→22, 11→23`。**t=0 是"无/不跟踪"，t=1 起才是具体区型**（与 §2.3 的 CP 映射完全同构）。
- 组合语义（◇，由表反推）：`mode1=Wide`、`mode2=Zone`、`mode3=Flexible Spot`、`mode4=Expanded Flexible Spot`、`mode5=Tracking`、`mode6=Custom 1/2/3`、`mode0=未设/无`。命名依据是 `model::focus_area_limit_tracking_af_*_t` 的 typeinfo 串（`0x4F3E368…0x4F3E5E8`：wide/zone/center/flexible_spot_xs/s/m/l/xl/expanded_flexible_spot/custom_1/2/3）。

> 注意：模型层还缺一个显式的 `Center`。`PRM_focus_area_limit_tracking_af_center`（PRM 1841）与 typeinfo `0x4F3E3C8` 存在，但 7 值 mode 里没有独立 center 分支——这个 7 值枚举应视为 **UI 菜单的 7 个"区型大类"**，Center 可能编码在 spot 尺寸或 zone 索引里，未定 → ○。

### 2.2 视图层：`view_mp_af_window::af_area_type_t` = 24 值

`convert_focus_area_mp_to_cp`（VA `0x18B5A78`）本体（◆）：

```
0x18B5A78  cmp  w0,#0x17        ; 24 个合法值 0..23
0x18B5A7C  b.hi 0x18B5AC0       ; >23 → 日志 + 返回 0
0x18B5A80  adrp x1,#0x37FB000
0x18B5A84  add  x1,x1,#0x118    ; 跳表 0x37FB118（24 × int8）
0x18B5A88  ldrb w0,[x1,w0,uxtw]
0x18B5A8C  adr  x1,#0x18B5A98   ; case base
0x18B5A90  add  x0,x1,w0,sxtb #2
0x18B5A94  br   x0
```

- 返回块只有 5 个：`0x18B5A98 mov w0,#1`、`0x18B5AA0 #2`、`0x18B5AA8 #3`、`0x18B5AB0 #4`、`0x18B5AB8 #5`；另有 `0x18B5AEC mov w0,#0; ret`（返回 0）。
- 跳表 `0x37FB118`（24 B）：

```
21 00 02 04 04 04 04 04 06 08 08 08 21 00 02 04 04 04 04 04 06 08 08 08
```

逐值展开（◆，`base+offset*4`）：

| MP 视图值 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| CP focus_area | 0 | 1 | 2 | 3 | 3 | 3 | 3 | 3 | 4 | 5 | 5 | 5 |
| MP 视图值 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 | 21 | 22 | 23 |
| CP focus_area | 0 | 1 | 2 | 3 | 3 | 3 | 3 | 3 | 4 | 5 | 5 | 5 |

合起来：**CP 只有 5 种画法**，且"非跟踪 12 值"与"跟踪 12 值"一一同构：

| CP 值 | 语义（◇，由菜单串反推） | 覆盖的 MP 值 |
|---:|---|---|
| 0 | 无/非法 | 0, 12 |
| 1 | Wide | 1, 13 |
| 2 | Zone | 2, 14 |
| 3 | Flexible Spot（任意尺寸） | 3–7, 15–19 |
| 4 | Expanded Flexible Spot | 8, 20 |
| 5 | Custom 1/2/3 | 9–11, 21–23 |

错误分支（◆）：`>23` 时 `0x18B5AC0` 建栈帧，`x2=0x37FB440`（函数签名串）、`x0=0x37FB1D1`（`cons/view_mp_af_window.cpp`）、`w1=0x47A`（行 1146），调 `0x364BAD C` 日志后返回 0。

### 2.3 视图层：`zone_position_t` = 9 值，与 CP zone 的复合

`convert_zone_position_mp_to_cp`（VA `0x18B5AF4`）：

```
0x18B5AF4  cmp  w0,#8
0x18B5AF8  b.hi 0x18B5B54       ; 错误 → 日志(zone 签名 0x37FB4A0, 行 0x4A2) + 返回 0
0x18B5AFC  adrp x1,#0x37FB000
0x18B5B00  add  x1,x1,#0x130    ; 跳表 0x37FB130（9 × int8）
0x18B5B04  ldrb w0,[x1,w0,uxtw]
0x18B5B08  adr  x1,#0x18B5B14
0x18B5B0C  add  x0,x1,w0,sxtb #2
0x18B5B10  br   x0
```

跳表 `0x37FB130 = [27,0,2,4,6,8,10,12,14]`，返回 9 个块：`0x18B5B14=1、0x18B5B1C=5、0x18B5B24=9、0x18B5B2C=3、0x18B5B34=6、0x18B5B3C=8、0x18B5B44=4、0x18B5B4C=7`，以及 `off=27` 落到 `0x18B5B80 mov w0,#2`。展开（◆）：

| 视图 zone | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|---|
| CP zone | 2 | 1 | 5 | 9 | 3 | 6 | 8 | 4 | 7 |

模型 zone → 视图 zone 的映射在另一个函数 `0x241928C`（同属 translator 族，◆）：跳表 `0x4366CCC=[27,0,2,4,6,8,10,12,14]`，`mov w0,#1/#0/#4/#7/#2/#5/#8/#6/#3`，即：

| 模型 zone | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|---|
| 视图 zone | 1 | 0 | 4 | 7 | 2 | 5 | 8 | 6 | 3 |

**复合（◆ 算术）**：模型 zone 0…8 → CP zone = `[1,2,3,4,5,6,7,8,9]`。两级置换互相抵消成"恒等+1"，说明 CP zone 是 **1 起始的枚举**，模型 zone 是 **0 起始的同一顺序**，视图 zone 只是中间一层重排。

### 2.4 zone 的几何矩形（像素表，◆）

`model::get_zone_focus_frame_rect(panel_aspect, zone, &x,&y,&w,&h)` @ `0x2E2B70C`（296 B）：

- `w0=panel_aspect` 先校验 0/1/2/3：`aspect∈{2,3}` 时 `x19=1`，`aspect∈{0,1}` 时 `x19=0`（aspect=0 会先打一条日志再继续）——即**两种几何组**（◆ `0x2E2B710–0x2E2B74C`）；
- `w1=zone` 查跳表 `0x4AEED10=[40,0,20,22,24,26,28,30,32]`（base `0x2E2B78C`）→ 几何槽号 1…9（`zone0→5, zone1→2, zone2→6, zone3→4, zone4→8, zone5→9, zone6→7, zone7→1, zone8→3`）；
- 槽号 `= (x19*0xA + slot) * 0x10`，表基址 `0x4AF1B48`，每项 4×s32 = `(x, y, w, h)`；
- 输出：`*x3 = [t+8]`、`*x2 = [t+0xC]`、`*x4 = [t+0]`、`*x5 = [t+4]`（寄存器顺序见 `0x2E2B7A8–0x2E2B7CC`）。

表 `0x4AF1B48`（20 项，◆）：

| 组 | 槽 | x | y | w | h |
|---|---:|---:|---:|---:|---:|
| aspect≠1 | 1 | 68 | 37 | 302 | 212 |
| | 2 | 169 | 37 | 302 | 212 |
| | 3 | 270 | 37 | 302 | 212 |
| | 4 | 68 | 108 | 302 | 212 |
| | 5 | 169 | 108 | 302 | 212 |
| | 6 | 270 | 108 | 302 | 212 |
| | 7 | 68 | 179 | 302 | 212 |
| | 8 | 169 | 179 | 302 | 212 |
| | 9 | 270 | 179 | 302 | 212 |
| aspect==1 | 1 | 68 | 41 | 302 | 238 |
| | 2 | 169 | 41 | 302 | 238 |
| | 3 | 270 | 41 | 302 | 238 |
| | 4 | 68 | 121 | 302 | 238 |
| | 5 | 169 | 121 | 302 | 238 |
| | 6 | 270 | 121 | 302 | 238 |
| | 7 | 68 | 201 | 302 | 238 |
| | 8 | 169 | 201 | 302 | 238 |
| | 9 | 270 | 201 | 302 | 238 |

**读数**：列步长 101、行步长 71（组 1 为 80），列起点 68/169/270，格 302×212（组 1 为 302×238），矩形覆盖 x 68…572、y 37…391（组 1 y 41…439）；这是 **OSD/面板坐标**，不是传感器像素。◇ 具体面板分辨率未在代码里出现，不能倒推成 640×480 之外的结论。

---

## 3. `send_to_mp_distributor` 与视图参数结构（`view_mp_af_window::param_t`）

`view_mp_af_window::send_to_mp_distributor()` @ `0x18B7228`（≈0xA24 B，栈 0x500）。它从 `param_t` 逐字段取值，调 §2 的 convert 和 `get_current_registration_recall_index()`，组一个给 UI 分发器的结构。已确认字段（◆，`ldrb/ldr` 偏移直读）：

| 偏移 | 宽度 | 用途（◇ 由使用方式命名） |
|---:|---|---|
| +0x2A8 | u8 | 分组/模式标志 |
| +0x2A9 | u8 | 标志（落到栈 `[x29+0x9c]`） |
| +0x2AD / +0x2B6 | u8 | 二选一标志（`+0x2AD` 非 0 用自身，否则用 `+0x2B6`） |
| +0x2AE | u8 | 标志 |
| +0x2BC | u32 | `==1` 布尔 |
| +0x2C0 | u32 | `1..2` → 布尔 |
| +0x2C4 | u32 | 枚举 0/1/2（>2 走日志） |
| **+0x2C8** | s32 | **AF 窗口数组下标**（0…2 合法，其它走日志） |
| +0x2CC | u32 | 枚举，`==1` 分支 |
| +0x2D0 | u32 | 布尔（!=0） |
| +0x2D8 / +0x2E4 / +0x2E8 / +0x2EC | u32 | 各 `==1` / `==` 枚举 → 布尔/小整数 |
| **+0x2F0** | u32 | **0…4**，决定登记槽基号 3/6/9/12/0 |
| **+0x2FC + i*0x28** | u32 | **`af_area_type_t`（24 值）** |
| **+0x300 + i*0x28** | u32 | **`zone_position_t`（9 值）** |
| +0x5CC | u32 | 枚举（`==2` 布尔） |
| +0x5DC | u32 | `>0x25` 布尔 |
| +0x638 | u8 | 覆盖 `+0x2A8` 的备用值 |

数组元素步长 **0x28**，字段 +0=区类型、+4=格位；`+0x2FC + 15*0x28 = 0x554`，与后续字段（0x5CC）不冲突 → **最多约 15 槽**（◇ 由偏移上界推，未找到显式 `cmp #15`）。

`get_current_registration_recall_index()` @ `0x18B7168`（192 B，◆）：`[+0x2F0]`（0…4）→ 基号 `3/6/9/12/0`（表 `0x37FB184`，5 项），再加 `[+0x2C8]`（0…2）→ **登记/召回槽 index = 3…14**。这是"注册对焦框召回"的槽号，不是人脸槽。

---

## 4. app→CP 的真实 AF 区通道：`set_af_area_i` 与消息布局

`infra_wrapper_imaging::detail::set_af_area_i` @ **`0x35E6320`**（944 B，◆）。签名（字符串 `0x4C12C68`）含 19 个参数：区模式、flexible spot、tracking、recall 模式、recall+AF-on 模式、vh 方向、registration 状态、available 指针、zone、spot x/y、custom x/y/w/h、touch 状态/快门/x/y、`Camera::CamUserIf::set_param_af_area_msg*`。

最关键的结构写入（◆，`x19` = 消息指针）：

| 消息偏移 | 写入 | 来源 |
|---:|---|---|
| +0x08 | `u8` CP 区类型（观测值 0/1/3/0xB/0xC/0xD） | `w0`=model af mode 经跳表 `0x4C0E484` |
| +0x0A | `u16` spot X | `[x29+0x50]` 或 `[x29+0x90]`（两分支） |
| +0x0C | `u16` spot Y | `[x29+0x58]` 或 `[x29+0x98]` |
| +0x0E | `u16` 0 | 清零 |
| +0x10 | `u16` 0 | 清零 |
| +0x12 | `u16` **zone（1…9）** | `w24`=zone 经跳表 `0x4C0E4A4`（9 值 → 1…9） |
| +0x14 | `u16` 0 | 清零 |
| +0x16 | `u8` 标志 | 分支置 0/1 |
| +0x17 | `u8` 标志 | tracking 分支置 1 |
| +0x18 | `u8` | `w21`（第 5 参的低字节） |
| +0x19 | `u8` | `w23`（第 4 参，`==1` 归一为 0） |
| +0x1A | `u8` **custom 索引 0…3** | `w20`/`w26` 分支 |
| +0x1B | `u8` | 置 0/1 |
| +0x1C | `u16` custom 宽 | `[x29+0x70]` / `[x29+0x78]` |
| +0x1E | `u16` custom 高 | `[x29+0x78]` 分支 |

**坐标单位**：`+0x0A…+0x1E` 全是 `strh` 直拷 model 的 `u16`，**本函数内无 `>>`/`*`/除法**（◆ 全函数无比例运算）。model 侧类型名带 `YUV`（`model_data::autofocus_area_spot_YUV_x_type` 等），但 YUV 坐标的满量程/归一化常量未在静态数据中找到 → **○ 未定量**。不要把"YUV"当成算法。

消息经 PID 下发（◆，PID 表低 32 位）：
`PID_SET_AF_AREA=0x4023`、`PID_SET_ZONE=0x4035`、`PID_SET_AF_AREA_WITH_CMP=0x40F3`、`PID_SET_AF_AREA_POINT_CTRL=0x40B3`、`PID_SET_AF_AREA_AUTO_CLEAR_MODE=0x40EC`、`PID_SET_AF_MODE=0x4024`。反向通知：`NID_AF_AREA`、`NID_AF_AREA_POINT_STATUS`、`NID_AF_AREA_CHANGE_NOTIFICATION_PERMIT`（字符串 `0x4C0AB4A/0x4C0B128/0x4C0B28C`），由 `infra_wrapper_imaging::detail::convert_af_area_notify`（签名串 `0x4C15548`，代码 xref `0x35FAEF8/0x35FB018/0x35FB050`）解包。

---

## 5. 优先级人脸：在 CP，不在 appFw（◆）

### 5.1 CPAPP-B 证据（ARM32，16,236,816 B，非 ELF，首 4 字节 `04 10 9f e5` = ARM `ldr r1,[pc,#4]`）

`analysis/462-data/02-partitions/evidence/cp_custom_CPAPP-B.BIN` 中的字符串（◆ 直读）：

| file offset | 字符串 | 说明 |
|---:|---|---|
| `0x17518C` | `[DefocusFace]current top is tracking Face id:%d` | 当前 top 是"跟踪人脸" |
| `0x175348` | `[DefocusFace]curr_top:%d select_top:%d` | **curr_top / select_top 就在 CP** |
| `0x175370` | `[DefocusFace]curr_top = select_top FaceID:%d` | 选中与当前一致时打印 FaceID |
| `0x17552C` | `[DefocusFace]PreTopFaceID:%d` | 上一帧 top |
| `0x1751BC` | `[DefocusFace]PreFaceIsInLockOnRange id:%d min_df:%d` | 锁焦范围判据 |
| `0x175714` | `[DefocusFace]Min reliable DF FaceID:%d min_df:%d` | 最小可靠 defocus |
| `0x1757DC` | `[DefocusFace]Min Average DF FaceID:%d min_ave_df:%d` | 最小平均 defocus |
| `0x175A94` | `Priority Face Attribute date is updated.` | 优先级属性更新 |
| `0x17C75C` | `add priority face ID:%d` | **优先人脸加入** |
| `0x175C38` | `void Camera::FC::Alg::CalcGeneration(Camera::FC::DataMonFace &)` | FC 算法类 |
| `0x17AE64` | `void Camera::FC::Alg::Smoothing(Camera::FC::DataMonFace &)`（`DataMonFace` 命中点） | 平滑 |
| `0x17DAED` | `fc_alg_judge_tracking_face.cpp` | 源文件 |
| `0x179467` | `FRC error. RECOGNIZE & PRIORITY_SELECTED` | 状态机 |
| `0x179495` | `FRC error. ... PRIORITY_RECOGNIZED` | 状态机 |
| `0x175DED` | `[setAttributeYawInfo]FaceList is Empty!` | 人脸链表 |
| `0x1E58A8` 附近（命中 `0x1E58BD`） | `t_DetFace[%d].uc_status : 0x%x` | 检测人脸数组 |
| `0x31885E` 附近（命中 `0x31887A`） | `FW: MBL(KKNR) FaceData[%d] x: %d, y: %d, size: %d` | 人脸数据数组 |

类型名（CP 侧 RTTI 串）：`N6Camera2FC11DataMonFace8FaceDataE`、`N6Camera2FC8FaceBaseE`、`N6Camera2FC9HumanPartE`（`0xA81F29` 附近）。

### 5.2 appFw 侧对账（◆ 0 命中）

在 `appFw.so.custom` 全字符串表（8,391,626 B）中检索 `curr_top` / `select_top` / `faceID` / `face_id` → **0 命中**。appFw 只有"控制面"和"显示面"：

| 方向 | 名称 | 数字 | 证据 |
|---|---|---:|---|
| app→CP | `PID_SET_FACE_PRIORITY_TRACKING_MODE` | 0x408D | PID 表 `0x57A6B20` |
| app→CP | `PID_SET_FACE_SELECT` | 0x4092 | `0x57A6B70` |
| app→CP | `PID_SET_FACE_RECORD_PRIORITY_MODE` | 0x40ED | `0x57A7120` |
| app→CP | `PID_SET_FACE_RECORD_MODE` | 0x407D | `0x57A6A20` |
| app→CP | `PID_SET_OBJECT_TRACKING_MODE` | 0x4084 | `0x57A6A90` |
| app→CP | `PID_SET_TRACKING_OFF` | 0x404F | `0x57A6740` |
| app→CP | `PID_SET_PRIORITY_SETUP_AF_RELEASE` | 0x4063 | `0x57A6880` |
| app→CP | `PID_SET_TRACKING_EYE_SELECT_MODE` | 0x4100 | `0x57A7250` |
| app→CP | `PID_SET_FACE_AF_MODE` / `PID_SET_FACE_AE_MODE` / `PID_SET_FACE_FRAME_MODE` | 0x40E9 / 0x40EA / 0x40EB | `0x57A70E0…` |
| CP→app | `PID_GET_TRACKING_COORDINATE` | 0x4108 | `0x57A72D0` |
| app 参数 | `PRM_setting_face_priority_in_af` | 2038 | PRM 名字表 `0x5761F90` |
| app 参数 | `PRM_setting_priority_on_registered_face` | 2991 | — |
| app 参数 | `PRM_setting_face_identification` | 2040 | — |
| app 参数 | `PRM_face_af_mode_face_cursor_status` | — | `0x4C4B814` |
| app 参数 | `PRM_face_memory_num_of_registered_faces` | — | `0x4C4DC50` |

appFw 侧实现函数（◆；函数名取自其签名串，括号内给代码 xref）：
- `infra_wrapper_imaging::detail::set_face_priority_tracking_mode_i` @ `0x35E55DC`（64 B，串 `0x4C18068`；xref `0x35E55F8`），把 `setting_face_priority_in_af_t` 打包进 `set_param_face_priority_tracking_mode_msg`；
- `set_face_af_mode_i`（串 `0x4C14430`，xref `0x35E0B64`）、`set_face_frame_mode_i`（串 `0x4C14B68`，xref `0x35EEA1C/0x35F7FF4`）、`set_face_record_priority_mode_i`（串 `0x4C11B80`，xref `0x35E75C4`）；
- `model::sequence_change_individual_face_priority::run()`（typeinfo `0x4BA6AC0`）、`model::model_api::detail::change_individual_face_identification(uint8_t)`（串 `0x4A92168`，xref `0x26AFF44`）——"注册人脸优先级"改动；
- CP→app 的人脸框结果：`infra_wrapper_veric::detail::frame_info_holder::update(const model::ds_tracking_frame_data&, const model::ds_focus_area_frame_data*, uint32_t, ...)` @ `0x3648DFC`（1092 B，串 `0x4C2D980`；`0x3634D40` 处校验 `faceTrackingData.face_frame_type/tracking_frame_type/kind/status`）。

### 5.3 "8 槽"结论

- CP 侧确实有**人脸链表/数组**（`FaceList`、`t_DetFace[i]`、`DataMonFace::FaceData`），且 `add priority face ID:%d` 说明是"按 ID 增删 + 打分排序"的模型；
- **本段没有找到槽数上限 8 的直接证据**（无 `MAX_FACE`/`face_num==8` 字符串，CP 为 Thumb-2 未逐函数反汇编）→ **○**。可复核点：`0x17C75C` 的 "add priority face" 函数参数与循环上界；`0x175C38` `CalcGeneration` 里 `num invalid` 的判定常量。
- 明确的是：**选择/排序/curr_top/select_top 不在 appFw**，appFw 只拿 ID/坐标做显示与菜单状态。任务书里"8 槽/链表在 appFw 还是 CP"的答案：**链表与选择在 CP**；appFw 侧只有视图参数数组（最多约 15 槽、元素 0x28）与 PID/PRM 控制面。

---

## 6. 主体识别 6 类：事件入口、内部码、参数号

### 6.1 事件处理函数（◆，全部在 `master_controller.cpp`）

字符串 `0x3EA62F0…0x3EA6C40` 区（`bool master_input_eventgp_REMOTE_screen_screengp_Other_controller::process_EVENT_REMOTE_TRACKING_*`）的 xref 给出 11 个处理函数；每个都是**同一模板**：

```
stp x29,x30,[sp,#-0x20]!
mov x29,sp
str x19,[sp,#0x10]
ldr w0,[x1,#0x10]      ; ds_event::value（远端设置值）
sub w0,w0,#1
cmp w0,#4              ; 只接受 1..5
b.hi  error            ; 越界 → 日志(带本函数签名) + 返回错误码
adrp x1, <5 字节跳表>
ldrb w0,[x1,w0]
adr  x1, <case base>
add  x0,x1,w0,sxtb #2
br   x0
; 每个 case: mov w19,#<内部事件码>; b 公共尾
; 公共尾: w0=w19 → bl 0x1C18464 ; w0=w19 → bl 0x1C1855C ; return 1
```

| 主体/参数 | 签名串 VA | 处理函数 VA | 值 1…5 → 内部事件码（◆） |
|---|---|---:|---|
| SHIFT_RANGE_HUMAN | `0x3EA6A00` | `0x1BBD110` | `0x141B–0x141F` |
| SHIFT_RANGE_ANIMAL | `0x3EA6B20` | `0x1BBD2E8` | `0x142B–0x142F` |
| SHIFT_RANGE_BIRD | `0x3EA6840` | `0x1BBD778` | `0x1440–0x1444` |
| SHIFT_RANGE_CAR_TRAIN | `0x3EA6C40` | `0x1BBD498` | `0x1464–0x1468` |
| SHIFT_RANGE_INSECT | `0x3EA6BB0` | `0x1BBD080` | `0x1455–0x1459` |
| SHIFT_RANGE_PLANE | `0x3EA6A90` | `0x1BBD6E8` | `0x1473–0x1477` |
| SENSITIVITY_ANIMAL | `0x3EA6598` | `0x1BBD408` | `0x1430–0x1434` |
| SENSITIVITY_BIRD | `0x3EA62F0` | `0x1BBD8A0` | `0x1445–0x1449` |
| SENSITIVITY_INSECT | `0x3EA6620` | `0x1BBD1A0` | `0x145A–0x145E` |
| SENSITIVITY_CAR_TRAIN | `0x3EA67B8` | `0x1BBD5C0` | `0x1469–0x146D` |
| SENSITIVITY_PLANE | `0x3EA6488` | `0x1BBD808` | `0x1478–0x147C` |

> 说明：HUMAN/ANIMAL/BIRD/INSECT/PLANE 的 5 个码是"逐项 +1"直读；CAR_TRAIN 的两组首尾各有一项因跳表 target 落在 `b` 之后未取到，区间按首项+连续性给出（标 ◇）。另有 5 个 `DETECTION_SENSITIVITY_*`（检测灵敏度，`0x3EA6400/0x3EA6510/0x3EA66A8/0x3EA6730/0x3EA6900`）同模板，本段未逐项展开。
>
> 两个尾调用 `0x1C18464` / `0x1C1855C` 都是"按 int 码往全局队列/映射插入节点"的包装（`0x1C18464`→`0x1C18398`；`0x1C1855C`→`0x1C18494`，后者先 `ldr x2,[x0]; ldr x2,[x2,#0x250]; blr x2`），**不在此处直接下发 CP**。

### 6.2 参数面（◆）：6 类 × 2 组参数

PRM 名字表（`.data.rel.ro` 起 `0x574DFE0`，8 B/项；下标即 PRM 号，◇ 见 §0.7）：

| PRM 号 | 名字 |
|---:|---|
| 2957 | `PRM_setting_tracking_subj_shift_range_human` |
| 2958 | `PRM_setting_tracking_subj_shift_range_animal` |
| 2959 | `PRM_setting_tracking_subj_shift_range_bird` |
| 2960 | `PRM_setting_tracking_subj_shift_range_insect` |
| 2961 | `PRM_setting_tracking_subj_shift_range_car_train` |
| 2962 | `PRM_setting_tracking_subj_shift_range_plane` |
| 2963 | `PRM_setting_tracking_sensitivity_animal` |
| 2964 | `PRM_setting_tracking_sensitivity_bird` |
| 2965 | `PRM_setting_tracking_sensitivity_insect` |
| 2966 | `PRM_setting_tracking_sensitivity_car_train` |
| 2967 | `PRM_setting_tracking_sensitivity_plane` |
| 2994 | `PRM_setting_af_tracking_sensitivity_for_speed_change` |
| 1813 | `PRM_setting_subject_detection` |
| 2038 | `PRM_setting_face_priority_in_af` |
| 2040 | `PRM_setting_face_identification` |
| 2991 | `PRM_setting_priority_on_registered_face` |

- **HUMAN 没有 tracking_sensitivity 项**：human 的速度灵敏度走 `PRM_setting_af_tracking_sensitivity_for_speed_change`（2994，3 档 `STABLE/STANDARD/RESPONSIVE`，VAL 串 `0x4CE4E08…`）；6 类的 shift range 则齐全。
- 值域（◆，VAL 串 `0x4E87000…0x4E87ADD`）：`TRACKING_SUBJ_SHIFT_RANGE_*_1_NARROW` … `_3_STANDARD` … `_5_WIDE`，**1…5**。
- 主体检测模式（◆）：`VAL_setting_subject_detection_*` = `AUTO / HUMAN / ANIMAL_BIRD / ANIMAL / BIRD / INSECT / CAR_TRAIN / PLANE`（8 值，`0x4DCC822…0x4DCC9A6`）。注意菜单里 **ANIMAL_BIRD 是一个合并档**，而参数是 6 类分开存的。
- 远端呈现层（PTP）另有 setter（◆，`0x4387A18…0x4388688`）：`remote_presenter::set_subject_recognition_{bird,plane,insect,car_train,animal_still,person}_{tracking_sensitivity,tracking_subject_shift_range}`；其中 shift range 有 `person`，**tracking sensitivity 没有 person/human 项**（与 PRM 表一致：human 灵敏度走 2994 的 3 档）。

**下发路径（◇，由函数名/串与既有 appFw 结构推）**：
`UI/远端事件 → master_input_event::process_EVENT_REMOTE_TRACKING_*（§6.1，值 1…5 → 内部码）→ master_controller 分派 → model::model_api::detail::set_*_seq → model 值变更 → infra_wrapper_imaging::detail::set_*_i → Camera::CamUserIf::set_param_* / PID → CPAPP-B`。
其中"内部码 → 具体 setter"这一段本段未逐码追（约 0x14xx 号段的事件表未展开）→ ○。

---

## 7. AF 菜单 / 镜头参数里与 AF 区、优先级相关的项（◆）

`rtos_af_appfw_scan.json` 的 `af_menu`（80 条）与 `af_lens_param`（60 条）逐条过滤后的"有用项"：

| 类别 | 名字 | 数字/地址 | 作用 |
|---|---|---:|---|
| 下发 | `PID_SET_AF_AREA` | 0x4023 | AF 区（模式+点+zone+custom 矩形） |
| 下发 | `PID_SET_ZONE` | 0x4035 | 9 宫格 zone |
| 下发 | `PID_SET_AF_AREA_POINT_CTRL` | 0x40B3 | AF 点移动/控制 |
| 下发 | `PID_SET_AF_AREA_AUTO_CLEAR_MODE` | 0x40EC | 区自动清除 |
| 下发 | `PID_SET_AF_AREA_WITH_CMP` | 0x40F3 | 带 CMP 的区（`set_af_area_with_cmp_i`，签名串 `0x4C156F0`） |
| 下发 | `PID_SET_AF_MODE` | 0x4024 | AF-S/AF-C/MF 等 |
| 通知 | `NID_AF_AREA` / `NID_AF_AREA_POINT_STATUS` / `NID_AF_AREA_CHANGE_NOTIFICATION_PERMIT` | — | CP→app |
| 参数 | `PRM_setting_phase_detection_af_area` | 3162 | 相位检测 AF 区 |
| 参数 | `PRM_setting_display_af_area` | 3206 | 显示用 AF 区 |
| 参数 | `PRM_af_area_change_permit` | 1522 | 区变更许可 |
| 参数 | `PRM_vh_af_area_orientation_information` | 1969 | 横竖拍方向信息 |
| 参数 | `PRM_focus_area_limit_wide/zone/center/…/custom_1..3` | 1829–1858 | 菜单可选区型 |
| 参数 | `PRM_HAITA_order_for_focus_area_limit_*` | 1859–1889 | 菜单**显示顺序** |
| 镜头 | `PRM_LensFocalPlanePhaseDetectionAFSupport` | — | 镜头 PDAF 支持 |
| 镜头 | `PRM_LensContrastAFSupport` / `PRM_LensAFSupported` / `PRM_LensAFPossible` | — | 镜头 AF 能力 |
| 镜头 | `PRM_lens_only_center_focus` | — | 仅中心对焦镜头 |
| 镜头 | `PRM_LensAFMFDMF_SW_Priority` | — | AF/MF/DMF 切换优先级 |
| 镜头 | `PRM_lens_pre_af_support` / `PRM_LensAFMF_Switch` / `PRM_LensDMFSupported` | — | 预 AF / 切换 / DMF |
| 镜头 | `PRM_HAITA_exposure_modeLensFocalPlanePhaseDetectionAFSupport_LensContrastAFSupport_lens_information` | — | 曝光模式×镜头能力组合键 |

- `convert_focus_area_mp_to_cp` 的消费者**只有 UI**（`send_to_mp_distributor` 的 4 个调用点），**不在上述菜单/镜头参数链上**（◆ 调用图）。
- 菜单资源项（`No33_FocusMode`、`No13_Focusmodeicon`、`No65_gauge_af_subject_shift_sensitivity`、`No66_gauge_af_tracking_sensitivity`、`No595/890/917/1010/1352/1564/1597/1428/300_FocusMode`、`No55/56_FarAFArea`、`No193/368/369/372/373_face_eye_prio_in_af`）只是 **UI 资源 ID 字符串**，代码侧靠资源号引用，不能从串名反推算法（符合"字符串≠算法"）。

---

## 8. MP / CP 分工表

> 口径：appFw = Linux/AArch64（本文件）；CPAPP-B = RTOS/ARM32（`cp_custom_CPAPP-B.BIN`，16,236,816 B）。"◆"=指令/数据直证。

| 功能 | 在 appFw（Linux） | 在 CPAPP-B（ARM32） | 证据 |
|---|---|---|---|
| AF 区菜单状态、区型枚举、视图画法 | ◆ 7 值 model 枚举、24 值视图枚举、5 值画法映射 | — | §2、§3 |
| AF 区参数组包/下发 | ◆ `set_af_area_i` → `set_param_af_area_msg` + PID 0x4023/0x4035 | ◆ 接收并 `CheckSetAfArea`（CP 串 `0x206565`） | §4；CPAPP-B `0x206565` |
| AF 区 zone 矩形几何 | ◆ 表 `0x4AF1B48`（OSD 坐标） | ◇ 自己的窗口/裁剪换算 | §2.4 |
| AF 点坐标（YUV u16） | ◆ 直拷，不换算 | ◆ 用自己的图像坐标消费（`af_area_w` 串） | §4；CPAPP-B `0xcfa390` 附近 |
| 人脸检测结果 / 人脸框 | ◆ 只收（`frame_info_holder::update`、`faceTrackingData` 校验） | ◆ `t_DetFace[]`、`FaceData[]`、`FaceList` | §5 |
| **优先人脸选择（curr_top/select_top/ID）** | **无**（0 字符串命中） | ◆ `[DefocusFace]curr_top/select_top/FaceID`、`add priority face ID`、`Camera::FC::Alg` | §5 |
| 人脸注册/识别/优先级菜单 | ◆ PID 0x408D/0x4092/0x40ED、PRM 2038/2040/2991、sequence 类 | ◇ 识别算法 | §5 |
| 主体识别 6 类参数（shift range/sensitivity） | ◆ 事件入口 + 码段 + PRM 2957–2967 | ◇ 参数消费/跟踪器 | §6 |
| 主体检测与跟踪算法 | —（只有 UI/菜单/远程设置） | ◇ 推断：`[TRK]`、`[DETSA]`、`FRC` 串均在 CP | CPAPP-B 串 |
| 跟踪坐标查询 | ◆ `PID_GET_TRACKING_COORDINATE=0x4108` | ◆ 提供坐标 | §5 |
| 对焦/相位/DFD 实时环 | —（appFw 只做参数与显示） | ◆ 历史报告已证（443/462-data） | 既有报告 |
| 镜头能力表 | ◆ `PRM_Lens*` 名字表 + `lens_information` 通知 | ◇ 镜头驱动 | §7 |

**一句话**：appFw 是"**参数 + 菜单 + 显示**"层；AF 区的**选择/跟踪/优先级/打分**在 CPAPP-B。唯一容易被误判成"appFw 算 AF 区"的，就是 §1 的 UI 层 `convert_*_mp_to_cp`——它只决定 OSD 上画哪种框。

---

## 9. 与松下 S5M2X 的对照

松下侧数据来自既有报告（本地只读）：`analysis\AI识别全景\sections\08b-select.md`、`443-S5M2X_V27_字节级寄存器级全拆解.md` §16、`af-global\01-松下AF框架与模式总表.md`。

| 维度 | Sony A7M4 appFw（本文） | 松下 S5M2X（compress_pr，AArch64 RTOS 侧） | 可借鉴点 |
|---|---|---|---|
| AF 区枚举 | 模型 7 类 → 视图 24 值 → 画法 5 值；枚举值密集（1…23 连号） | 菜单/PTP 数值（`afmode=0x15` 等）与 AF 内部 `status+0xB8=1..6` 脱节（443 §17 未决 1/5） | **Sony 把"菜单值/视图值/画法值"三层分开并显式建表**，比松下"菜单号 ↔ 内部模式号"缺映射更可维护；复刻时先建枚举表，别直接拿菜单值当算法输入 |
| 区矩形/网格 | 9 宫格 zone 有**固定像素矩形表**（2 画幅 × 9 格，302×212/238）；spot/custom 用 u16 YUV 坐标直传 | `0x395020` 选 13×5 格 → 中心点写 `0x115C8A070/80`；`0x3915B0` 量化到 13×5（列中心 6、行中心 2） | Sony 是 3×3=9 格 + 任意 spot/custom；松下是 13×5=65 格。**格数不同不是障碍**：Sony 的"zone→矩形查表 + 点坐标直传"可直接套到松下的 65 格索引上（把 zone 换成 cell index） |
| 优先级实体 | 在 CP：`curr_top/select_top`、`FaceID`、`add priority face ID`、`DataMonFace` 打分/平滑/世代 | 6×0x3CC AF 区表（`0x115C0CA98 + n*0x3CC`，当前槽 `ctx+0x8E`，矩形 `+0x340/342/344/346`）；`0x395020` 打分选格 | **松下 6 槽 = 6 个"AF 区槽"，Sony CP 是"人脸链表 + top 选择"**；Sony 的 `curr_top/select_top` 双变量 + `PreTopFaceID` 记忆，可直接映射到松下的"当前槽/上一帧槽"状态机（08b §6） |
| 主体参数 | 6 类 × 2 组（shift range / sensitivity）各 5 档；human 灵敏度单独 3 档；另有 ANIMAL_BIRD 合并检测档 | `0x391E30` 类别直方图 + 区域生长 + 质心；`0x395020` 用 `eep+0x12E4/E6`、`0x12F0/12F2/12F4/12F6` 等门限 | Sony 的"每类独立 shift range/sensitivity"是**参数层设计**，可给松下的 `af_subject_estimation.c` 加"按类别配置的位移范围/灵敏度"而不动 13×5 算法；注意 Sony 的 6 类与松下 7 类模型（R336）不是一一对应 |
| 0x391E30 / 0x395020 | 对应物：`translator_mp_af_window::translate`（模型→视图，0x243C5BC）+ `send_to_mp_distributor`（视图→OSD，0x18B7228）+ `set_af_area_i`（→CP） | `0x391E30` = 13×5 直方图/质心；`0x395020` = 选格 + 三道门 + 中心点 | 松下的 `0x395020` 是"算法+选择"合体；Sony 把它拆成 **translate（纯映射）/ distributor（纯显示）/ set_af_area（纯下发）** 三段——这是最值得借鉴的**分层**，便于在模拟器上逐段替换验证 |
| 人脸注册/召回 | 4 组 × 3 位置 = 12 个登记槽（`get_current_registration_recall_index` 返回 3…14；VAL 串 `shoot_set_registration_focus_area0..3`） | 6 个 AF 区槽、无"注册框召回"层 | 松下若要"注册对焦框召回"，可借 Sony 的"组基号 3/6/9/12 + 子位置 0..2"槽号编排 |

> 注意：松下地址 `0x391E30/0x395020` 的语义、6×0x3CC 表字段来自 08b（◆/◇ 已分级），本表只做**结构对照**，不把 Sony 的枚举值当松下常量用。

---

## 10. 未决（○）

1. `setting_autofocus_area_contrast_detect_af_t` 的 7 个值与菜单文案（Wide/Zone/Center/Flexible Spot/Expanded/Custom/Tracking）的**逐一对应**：只有 6 个分支可对上，**Center 未定位**。复核法：找 `af_area_type_t` 写入点（`str w?,[x,#0x2FC]`）与 `PRM_focus_area_limit_tracking_af_center` 的读者。
2. **YUV 坐标满量程**：`set_af_area_i` 只直拷 u16，未找到 `>>`/`*` 归一化常量；需要从 `model::set_autofocus_area_spot`/`get_focus_area_spot_limit` 继续追。
3. **优先级人脸 8 槽上限**：CPAPP-B 未逐函数反汇编；"add priority face ID" 的容器上界未证。
4. **内部事件码（0x141B…0x147C）→ 具体 model setter** 的分派表未展开。
5. **CAR_TRAIN 两组码的首尾项**：跳表 target 落在 `b` 之后，区间按连续性给出（◇）。
6. `view_mp_af_window::param_t` 的 +0x2FC 数组**槽数**：按偏移上界推 ≈15，未见显式 `cmp #15`。

---

## 11. 复现（脚本均在 `drafts/12b/`）

```text
# 1) ELF 段表（VA=file offset 核对）
python drafts/12b/seclist.py

# 2) 一次性建全 .text 的 ADRP+ADD 物化表（约 3 s；缓存 text_xrefs.pkl）
python drafts/12b/build_xrefs.py

# 3) 字符串 → xref → 宿主函数
python drafts/12b/map_strings.py        # 产出 string_xrefs.csv

# 4) 关键函数反汇编
python drafts/12b/d3.py                 # convert_focus_area / zone
python drafts/12b/d6.py                 # 24 值 lambda（0x2419320）
python drafts/12b/geom.py               # zone 几何表 0x4AF1B48
python drafts/12b/d10.py                # set_af_area_i 消息布局
python drafts/12b/handlers.py           # 11 个 REMOTE tracking 处理函数
python drafts/12b/pid_table.py          # PID 338 项 / PRM 3341 项
python drafts/12b/cpstr.py              # CPAPP-B 字符串取证
```

关键常量/表一览（便于复核）：

| 表 | VA | 内容 |
|---|---|---|
| convert_focus_area 跳表 | `0x37FB118` | 24 × int8 |
| convert_zone 跳表 | `0x37FB130` | 9 × int8 |
| model→view 24 值跳表 | `0x4366CD8/0x4366CE0/0x4366CE8` | 7 / 5 / 12 项 |
| model zone→view zone | `0x4366CCC` | 9 项 |
| zone→几何槽 | `0x4AEED10` | 9 项 |
| zone 几何矩形 | `0x4AF1B48` | 2×10×(x,y,w,h) |
| 视图 zone 跳表 | `0x37FB130` | 9 项 |
| set_af_area_i 消息字 | `0x4C0E484/48C/494/4A0/4A4/4B0/4B4` | 7/6/12/4/9/4/6 项 |
| PID 表 | `0x57A6260` 起 | 338 × (name, u64) |
| PRM 名表 | `0x574DFE0` 起 | 3341 × ptr |
