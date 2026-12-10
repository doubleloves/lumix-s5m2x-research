# 27 · 菜单与 eep 映射：松下 AF 菜单枚举 → 状态量

> **对象**：DC-S5M2X V2.7（MC8223X）为主；对照 S1R2 V1.6、S9 V2.1、G9M2 V2.7
> **地址口径**：S5M2X 文件偏移；`VA = 0x1_1CA36000 + off`。S1R2 `0x1_1D3D6000`，S9 `0x1_1C336000`，G9M2 按本机包基址（见 evidence）。
> **证据等级**：◆ 直读（地址/文件偏移）｜◇ 强推断｜○ 未验证｜★ 外部实测
> **方法**：menuxml（UI 菜单树）+ osdover（UTF-16LE 字符串池）+ menu_save（默认存档）+ 四机型 eep_fix 逐值 + compress_pr 状态量读点。全部只读。
> **产物**：`analysis/af-global/evidence/menu/`（`af_menu_items.csv`、`menu_string_offsets.csv`、`model_menu_matrix.csv`、`model_eep_matrix.csv`、`state_fields.csv`、`osd_af_diff.txt`）。
> **合规**：含 S9（MC8259）内容，**整份留在本地、不上传**；不含密钥、口令、公网 IP、序列号。

---

## ① 一屏结论

1. **AF 菜单字符串不在 `osddata`，在 `osdover`**。`osddata`（18,612,224 B）是布局/动画（float/位图），没有可读菜单文本；`osdover`（16,252,928 B）是 UTF-16LE 字符串池，AF 菜单/帮助文本都在这里。**任务书里的「osddata 17 MB」应改指 `osdover`**。
2. **`menu_save` 对四机型都是全 `0xFF`**（S5M2X/S9/G9M2 262,144 B；S1R2 524,288 B）——空模板，**没有用户设置/默认枚举可提取**；默认值只能从代码、eep、或 menuxml 得到。
3. **S5M2X 的 menuxml 可枚举出 58 条 AF/focus 相关 item**（剔除 2 条 flash「Red-Eye」误命中）：**45 个叶子 + 13 个容器**。核心 AF 枚举值 **31 个** = 3 个对焦模式 + 8 个 AF 区域模式 + 2 个检测开关值 + 6 个主体类型 + 12 个部位。
4. **没有 AF-A / AF-F**。松下用 **AFS / AFF / AFC**；S5M2X 菜单只列 **AFS / AFC / MF** 三项，`AFF` 只出现在组合标签 `AFS/AFF/AFC` 的 OSD 串里（0x7843d8），不是 menuxml 的独立选项。AF-A/AF-F 是索尼命名，本机不存在。
5. **AF 区域 8 项**：Tracking、Full Area AF、Zone (Horz.)、Zone (Vert.)、Zone、1-Area+、1-Area、Pinpoint。它们不写 `status+0xB8`；落点是 **AF 区表 `+0x56`（区数）/`+0x58`（区形态）**，经 `0x388100` / `0x385CE0` 映射到 779 覆盖图。
6. **主体检测 20 项**：AF Detection Setting（on/off）+ 6 类主体（Human/Animal/Car/Motorcycle/Train/Airplane）+ 12 个部位（人眼/脸/体、动物体/眼体、车整体/主要部、摩托整体/头盔、火车首车/主要部、飞机机身/机头）。只影响 `af_subject_estimation` 的 ROI/优先级，**没有直接状态字节**。
7. **AF 速度/灵敏度确实存在**：`AF Custom Setting(Photo)` 有 **AF Speed、AF Sensitivity、AF Area Switching Sensitivity、Moving Subject Prediction**；`AF Custom Setting(Video)` 有 **AF Speed、AF Sensitivity**。这些标签在 `osdover` 有明确偏移，但 **menuxml 里没有节点**（由 psm/固件动态生成，○）。
8. **菜单→状态量能严格对上的很少**：3 个 focusmode（AFS/AFC/MF）→ `cam+0xD3C` 的 **0/2/3 候选**（◇，0..4 状态机在 `0x9376C8`）；8 个 afmode → AF 区表（◆ 结构）；4 个 AF Custom 参数 → eep 候选（◇/○）。`ctx+0x6F0`、`status+0xB8` 是**算法态，不是菜单落点**（0 条直连）。
9. **四机型 UI 串集完全相同**：S1R2/S9/G9M2 的 AF 英文串集与 S5M2X 的差分**为空**（`osd_af_diff.txt`）；差异不在 UI 文本，而在 **eep 默认值**：S1R2 `5/5/5, 180, 65`；G9M2 `5/5/5, 0, 80, 1000, 12`；S5M2X/S9 `20/20/20, 100, 80, 1800, 18`。
10. **一句话**：**菜单是 UI 层；AF 只读「被翻译过的状态」和「eep 标定值」。能严格闭环的是 3 条 focusmode→`cam+0xD3C` 候选、8 条 afmode→AF 区表、4 条 AF Custom→eep 候选；其余 30 条只是 UI/配置层。**

---

## ② 数据源与口径

### 2.1 四个来源的分工

| 来源 | 文件 | 大小 | 内容 | 对 AF 菜单的价值 |
|---|---|---:|---|---|
| `osddata` | `27_osddata.bin` | 18,612,224 | 布局/动画（float/位图） | **0 条**可读 AF 菜单文本；只有 337 条偶然 UTF-16 ASCII（噪声） |
| **`osdover`** | `26_osdover.bin` | 16,252,928 | **UTF-16LE 字符串池** | ★ AF 菜单/帮助文本 |
| `menu_save` | `30_menu_save.bin` | 262,144 | 全 `0xFF` | 空模板，无枚举 |
| **`menuxml`** | rootfs `etc/menuxml/MC8223X_allmenu.xml` | 6,368 行 | 菜单树 + 11 语言 title | ★ 枚举结构/命令值 |

> `osddata` 的判定：用严格 UTF-16LE 可打印字符扫描，只有 337 条 ≥3 字符 ASCII 片段（`<|l`、`0p`` 一类），没有 `AFS/AFC/AF Mode`。`osdover` 同一方法有 **约 34.6 万条候选串**，包含全部 AF 菜单文本。**所以「17 MB osddata」不是字符串池**（◆ 本次直读）。

**四机型 `menu_save` 实读**：

| 机型 | 文件 | 大小 | 内容 |
|---|---|---:|---|
| S5M2X | `30_menu_save.bin` | 262,144 | 全 `0xFF` |
| S1R2 | `28_menu_save.bin` | 524,288 | 全 `0xFF` |
| S9 | `28_menu_save.bin` | 262,144 | 全 `0xFF` |
| G9M2 | `27_menu_save.bin` | 262,144 | 全 `0xFF` |

### 2.2 menuxml 结构

```
<camrply>
 └─ <menuset model="S5M2X" version="2.0" date="20240930">
      ├─ <record_top> / <record_qmenu> / <record_menu> / <record_tab> / <record_tab2>
      │     └─ <item id=... title_id=... func_type=... cmd_type=... cmd_value=...>
      └─ <titlelist>
            └─ <language code="en"> <title id=...>text</title> …
               <language code="ja"> … <language code="zh-CN"> …
```

- S5M2X 的 AF 节点集中在 **`record_menu`**（行 1145 起）；`record_tab2` 只有 `AF-Point Scope`。
- `cmd_mode="setsetting"` + `cmd_type`/`cmd_value` 就是「菜单项 → 设置命令」的桥；真正的数值翻译在 psm/camera control，不在 XML。

### 2.3 关键地址

| 对象 | 地址/偏移 | 说明 | 证据 |
|---|---|---|---|
| menuxml | `.../v27_r0_x/etc/menuxml/MC8223X_allmenu.xml` | S5M2X V2.0 菜单树 | ◆ |
| osdover | `work/upd_tools/out/v27_plain/26_osdover.bin` | UTF-16LE 串池 | ◆ |
| menu_save | `.../v27_plain/30_menu_save.bin` | 全 0xFF | ◆ |
| AF Custom 帮助块 | osdover `0x915900–0x915F00` | Photo/Video 自定义说明 | ◆ |
| AF 英文菜单块 | osdover `0x780000–0x7B7000` | AFS/AFF/AFC、AF-ON 等 | ◆ |

---

## ③ AF 菜单枚举

### 3.1 对焦模式（Focus Mode）：3 项 + AFF 组合串

menuxml 行 1515–1521：

| 菜单项 | title_id | cmd_type | cmd_value | en | zh-CN | 说明 |
|---|---|---|---|---|---|---|
| Focus Mode | `title_focusmode` | — | — | Focus Mode | 聚焦模式 | 容器 |
| AFS | `title_focusmode_afs` | `focusmode` | `afs` | AFS | （未重定义，回落） | 单次 |
| AFC | `title_focusmode_afc` | `focusmode` | `afc` | AFC | （未重定义） | 连续 |
| MF | `title_focusmode_mf` | `focusmode` | `mf` | MF | （未重定义） | 手动 |

- **没有 AF-A / AF-F**；`AFS/AFF/AFC` 标签在 osdover `0x7843d8`（28 次），是「自动选择 AFS/AFC」的 AFF 组合，**不是独立菜单项**（◆ 全 XML 无 `cmd_value="aff"`）。
- `AF+MF` 在 osdover `0x7721f0`，是「AF 模式下允许手动微调」的开关，不是对焦模式。

### 3.2 AF 区域模式（AF Mode）：8 项

menuxml 行 1528–1544：

| # | 菜单项 | cmd_value | en | zh-CN | 区域语义（◇） |
|---:|---|---|---|---|---|
| 1 | `afmode_aftracking` | `aftracking` | Tracking | 追踪 | 全画面跟踪主体 |
| 2 | `afmode_fullarea` | `fullarea` | Full Area AF | 全域自动对焦 | 全画面自动选 |
| 3 | `afmode_v_h_horizontal` | `v_h` + `horizontal` | Zone (Horz.) | 区域（横） | 横向带状 |
| 4 | `afmode_v_h_vertical` | `v_h` + `vertical` | Zone (Vert.) | 区域（纵） | 纵向带状 |
| 5 | `afmode_oval` | `oval` | Zone | 区域 | 椭圆/自由区 |
| 6 | `afmode_1area_asst` | `1area_asst` | 1-Area+ | 1点+ | 单点 + 辅助 |
| 7 | `afmode_1area` | `1area` | 1-Area | 1点 | 单点 |
| 8 | `afmode_pinpoint` | `pinpoint` | Pinpoint | 精确定点 | 极小单点 |

> 这 8 项不写 `status+0xB8`；落点是 **AF 区表**：`x20+0x56` = 区数，`x20+0x58` = 区形态（0x0F 特殊 / 0 / 1 / >1）。`0x388100` 用矩形查 779 覆盖图；`0x385CE0` 生成覆盖图（◆ 351/330）。

### 3.3 主体检测（AF Detection）：on/off + 6 类 + 12 部位

menuxml 行 1548–1612：

**开关（1 项，2 值）**

| 菜单项 | cmd_type | cmd_value | en | zh-CN |
|---|---|---|---|---|
| AF Detection Setting | `af_auto` | `__value__`（on/off） | AF Detection Setting | 自动对焦检测设置 |

**主体类型（6 项）**

| # | cmd_value | en | zh-CN |
|---:|---|---|---|
| 1 | `portrait` | Human | 人体 |
| 2 | `animal` | Animal | 动物 |
| 3 | `car` | Car | 车 |
| 4 | `bike` | Motorcycle | 摩托车 |
| 5 | `train` | Train | 火车 |
| 6 | `plane` | Airplane | 飞机 |

**部位（12 项）**

| 主体 | cmd_value | en | zh-CN |
|---|---|---|---|
| Human | `eye_face_body` | Eye/Face/Body | 眼部/面部/身体 |
| Human | `eye_face` | Eye/Face | 眼部/面部 |
| Animal | `body` | Body | 身体 |
| Animal | `eye_body` | Eye/Body | 眼部/身体 |
| Car | `car_body` | Entire Subject | 被摄物整体 |
| Car | `car_pinpoint` | Main Part Priority | 主要部位优先 |
| Motorcycle | `bike_body` | Entire Subject | 被摄物整体 |
| Motorcycle | `bike_pinpoint` | Helmet Priority | 头盔优先 |
| Train | `train_body` | First Car | 首节车厢 |
| Train | `train_pinpoint` | Main Part Priority | 主要部位优先 |
| Airplane | `plane_body` | Airframe | 机身 |
| Airplane | `plane_pinpoint` | Nose Priority | 机头优先 |

> 这些只影响 `af_subject_estimation.c`（`0x391E30` / `0x393FE4`）的 ROI 与优先级；13×5 量化 `0x3915B0` 之后仍然落到 41×19。**没有直接状态字节**（◆ 351 §7）。

### 3.4 AF Custom Setting：2 页 + 4 预设 + 4+2 参数

这些标签**不在 menuxml**，在 osdover 的 AF Custom 帮助块（◆ 直读）：

| 标签 | osdover offset | 作用 | 出现 |
|---|---:|---|---|
| AF Custom Setting(Photo) | `0x915962` | 照片自定义页 | 1 |
| AF Custom Setting(Video) | `0x91599a` | 视频自定义页 | 1 |
| Set 1 / 2 / 3 / 4 | `0x915b38 / 0x915b58 / 0x915b48 / 0x915b68` | 4 个预设（注意 2/3 偏移顺序） | 各 6 |
| AF Area Switching Sensitivity | `0x915b7a` | 区域切换灵敏度 | 1 |
| Moving Subject Prediction | `0x915bba` | 运动主体预测 | 2 |
| AF Sensitivity | `0x910948` | AF 灵敏度 | 2 |
| AF Speed | `0x915e50` | AF 速度 | 2 |
| Locked On / Responsive | `0x915e22/0x915e3a` | 灵敏度两端标签 | 4/4 |
| Fast / Slow | `0x915e68/0x915e78` | 速度两端标签 | — |

- Photo 页 = 4 预设 + `AF Area Switching Sensitivity` + `Moving Subject Prediction` + `AF Sensitivity` + `AF Speed`（按帮助串顺序推断，◇）。
- Video 页 = `AF Speed` + `AF Sensitivity`（帮助串 `0x915ae0`「Settings for AF Speed and AF Sensitivity」；复用同一标签，视频页无独立字符串）。
- **menuxml 没有这些节点**：它们在 S5M2X V2.0 的 XML 里不存在，但 V2.7 的 osdover 有完整帮助文本 ⇒ 页面由 psm/固件动态生成（◇）。

### 3.5 其他 AF 相关项

| 项 | 来源 | 说明 | 是否 AF 模式 |
|---|---|---|---|
| AF-Point Scope | menuxml `record_tab2` 行 2542；osdover `0x9183a8` | AF 点局部放大显示 | 否（显示） |
| AF+MF | osdover `0x7721f0` | AF 模式下允许手动微调 | 否（开关） |
| AF-ON | osdover `0x784150` | 按钮功能分配 | 否 |
| AF/AE LOCK | osdover `0x77c436` | 按钮功能分配 | 否 |
| Focus Bracket | menuxml `bracket_focus` | 对焦包围（10 档步长 + 顺序 + 张数） | 否（驱动） |

### 3.6 枚举计数

| 类别 | 数量 | 说明 |
|---|---:|---|
| menuxml AF/focus item（含容器） | **58** | 原 60，剔除 2 条 flash Red-Eye 误命中 |
| 其中叶子（有 cmd 或 display） | **45** | 3+8+1+6+12+10+2+1+1 + 1 display |
| 其中容器 | **13** | Focus Mode/AF Setting/AF Mode/检测/部位等 |
| 核心 AF 枚举值 | **31** | 3 focus + 8 area + 2 detection 值 + 6 主体 + 12 部位 |
| AF Custom 标签（osdover 补充） | **12** | 2 页 + 4 预设 + 4 photo 参数 + 2 video 参数 |
| 对焦包围 | **14** | 1 模式 + 10 步长 + 1 张数 + 2 顺序 |
| AF-Point Scope | **1** | 显示 |
| **可枚举标签/项合计** | **70** | 58 XML + 12 AF Custom |

---

## ④ 菜单项 → 状态量

### 4.1 四个状态量是什么

| 字段 | 地址 | 语义 | 谁写/谁读 | 硬度 |
|---|---|---|---|---|
| `cam+0xD38` | `0x1172BC3E0+0xD38` | AF 驱动态 0/1/≥2（不是菜单枚举） | 读：`0x376C00/0x376E24/0x377120/0x3774F8`；写：未找到直接 store（○） | ◆ 读点 / ○ 写点 |
| `cam+0xD3C` | `0x1172BC3E0+0xD3C` | 焦点模式状态 0..4（**候选**） | 读：`0x9376C8`（cmp 0/1/2/3/4）；写：`0x937BA8=3`、`0x937C94=0`、`0x937710=4` | ◇ 候选 |
| `ctx+0x6F0` | `0x15C0C1E0+0x6F0` | 测量 phase 0/1/2（算法态） | 写：`0x376CD0/0x376CE8/0x3775E0`；读：多处 | ◆ 写点 / ◇ 语义 |
| `status+0xB8` | `0x15C893D8+0xB8` | PD 模式号 1..6（算法态） | 写：`0x38A05C`（wrapper 入参）；读：`0x388134` | ◆ |
| AF 区表 `+0x56/+0x58` | `x20+0x56/+0x58` | AF 区个数 / 区形态 | 读：`0x388130/0x388138`、`0x385CE0`；写：UI/配置层（○） | ◆ 读 / ○ 写 |

`cam+0xD3C` 的关键上下文（◆）：

```
0x9376C4  ldr  x20,[x19,#0x320]     ; [0x11D36E320] = 0x1172BC3E0 = cam
0x9376C8  ldr  w21,[x20,#0xD3C]
0x9376CC  cmp  w21,#2
0x9376D0  b.eq 0x937B78
0x9376D4  b.hi 0x937740             ; 3/4
0x9376D8  cbz  w21,0x937B40         ; 0
0x9376DC  cmp  w21,#1
0x9376E0  b.ne 0x937960
```

- `0x937BA8` 写 3、`0x937C94` 写 0、`0x937710` 写 4；**2 是分支值，1 也是分支值**。
- 这与「AFS(0) / AFF(1) / AFC(2) / MF(3) / 特殊(4)」的枚举**形状吻合**，但**没有找到菜单写入点**，所以只能标 **◇ 候选**。

### 4.2 映射总表

| 菜单组 | 项数 | 落点 | 映射级别 | 说明 |
|---|---:|---|---|---|
| Focus Mode | 3 | `cam+0xD3C`（候选 0/2/3） | **◇** | 0..4 状态机；AFS/AFC/MF 对应 0/2/3 是强推断 |
| AF Mode | 8 | AF 区表 `+0x56/+0x58` → `0x388100/0x385CE0` | **◆ 结构 / ◇ 数值** | 不写 `status+0xB8` |
| AF Detection on/off | 1（2 值） | `af_subject_estimation` ROI | ◇ | 无直接状态字节 |
| 主体类型 | 6 | `af_subject_estimation` 类别 | ◇ | 只影响 ROI 优先级 |
| 部位 | 12 | `af_subject_estimation` 部位 | ◇ | 只影响 ROI 优先级 |
| AF Custom（Photo/Video） | 12 | `eep+0x5DAE/B0/B2、5DB8、56A0、5D90`（候选） | **◇/○** | eep 是机型默认/标定值，未必是菜单实时值 |
| Focus Bracket | 14 | `lensFocus` 步进 | ◇ | 不是 AF 模式 |
| AF-Point Scope | 1 | 显示放大 | ○ | 不进入 AF 通道 |
| **合计** | **70** | — | — | 有具体落点 **15**（3+8+4）；纯配置 **55** |

> 「有具体落点 15」= 3 条 focusmode→`cam+0xD3C` + 8 条 afmode→AF 区表 + 4 条 AF Custom 参数→eep 候选。`ctx+0x6F0`/`status+0xB8` **0 条直连**（它们是算法态）。

#### 4.2.1 逐项落点（15 条）

| # | 菜单项 | 落点 | 级别 |
|---:|---|---|---|
| 1 | Focus Mode = AFS | `cam+0xD3C = 0`（候选） | ◇ |
| 2 | Focus Mode = AFC | `cam+0xD3C = 2`（候选） | ◇ |
| 3 | Focus Mode = MF | `cam+0xD3C = 3`（候选） | ◇ |
| 4 | AF Mode = Tracking | AF 区表 `+0x56/+0x58` → 覆盖图 | ◆结构/◇数值 |
| 5 | AF Mode = Full Area AF | 同上（全区） | ◆/◇ |
| 6 | AF Mode = Zone (Horz.) | 同上（带状） | ◆/◇ |
| 7 | AF Mode = Zone (Vert.) | 同上（带状） | ◆/◇ |
| 8 | AF Mode = Zone | 同上（椭圆/自由） | ◆/◇ |
| 9 | AF Mode = 1-Area+ | 同上（单点+辅助） | ◆/◇ |
| 10 | AF Mode = 1-Area | 同上（单点） | ◆/◇ |
| 11 | AF Mode = Pinpoint | 同上（极小点） | ◆/◇ |
| 12 | AF Speed | `eep+0x5DAE/5DB0/5DB2`（候选） | ◇/○ |
| 13 | AF Sensitivity | 同一 eep 块（候选；与 Speed 不可分） | ◇/○ |
| 14 | AF Area Switching Sensitivity | `eep+0x56A0` / `5DB8`（候选） | ◇/○ |
| 15 | Moving Subject Prediction | `eep+0x5D90` 八项表 / `af_cont`（候选） | ◇/○ |

> 这 15 条是「有具体地址/表可对」的；其余 55 条（检测开关、6 主体、12 部位、14 对焦包围、1 显示、13 容器、2 视频页复用）只到 **UI 层/配置层，AF 只读翻译量**（区表/ROI/显示/包围），不写 `cam+0xD3C/D38`、`ctx+0x6F0`、`status+0xB8`。

### 4.3 为什么 `ctx+0x6F0` / `status+0xB8` 没有菜单直连

- `ctx+0x6F0` 是「测量 phase」：`0x376CD0/0x376CE8` 写 1、`0x3775E0` 写 2；由 AF 状态机在「开始测量/进入下一阶段」时写，不是菜单项（◆）。
- `status+0xB8` 是「PD 模式号」：`0x38A020` 把调用者传入的模式 1..6 写进 `status+0xB8`；调用者是 AF 序列/PAS 回调，不是 UI（◆ 351 §3.1）。
- 所以：**菜单能影响的只有「区在哪 / 用不用检测 / 用哪种对焦模式 / 参数快慢」，不能直接写算法状态。**

### 4.4 eep 候选：AF Custom 参数的落点

| eep 偏移 | S5M2X | S1R2 | S9 | G9M2 | 与菜单的可能关系（◇） |
|---|---:|---:|---:|---:|---|
| `+0x5DAE` | 20 | 5 | 20 | 5 | AF-C 低速门控 #1（AF Speed 候选） |
| `+0x5DB0` | 20 | 5 | 20 | 5 | AF-C 低速门控 #2 |
| `+0x5DB2` | 20 | 5 | 20 | 5 | AF-C 低速门控 #3 |
| `+0x5DB8` | 100 | 180 | 100 | 0 | 区域状态保持（ms） |
| `+0x56A0` | 80 | 65 | 80 | 80 | AF ROI 中心保留（%） |
| `+0x5C26` | 800 | 800 | 800 | **0** | 默认光圈门限（F×100） |
| `+0x5C7E` | 1800 | 1800 | 1800 | **1000** | 特殊光圈门限（F×100） |
| `+0x5C20` | 48 | 48 | 48 | 48 | PD 峰值增益 |
| `+0x5D90` | 18 | 18 | 18 | **12** | 八项缩放表[0] |

> **关键限定**：这些是 `18_eep_fix` 的**机型默认/标定值**，不是用户菜单的实时值。`menu_save` 全 `0xFF`，说明固件镜像里没有用户设置快照；菜单实时值在运行期配置对象里（○，未定位）。所以「AF Speed → eep+0x5DAE」只能标 **◇ 候选**，不能当已证映射。

---

## ⑤ 四机型差异

### 5.1 UI 串集：四机型相同

四机型 `osdover` 大小：S5M2X 16,252,928；S1R2 17,301,504；S9 16,777,216；G9M2 16,777,216（◆ 文件大小）。

对四个 `osdover` 取「首个 `AFS/AFF/AFC` 附近 ±0x4000」的英文串集做差分（`osd_af_diff.txt`）：

| 对比 | extra | missing |
|---|---|---|
| S1R2 vs S5M2X | 空 | 空 |
| S9 vs S5M2X | 空 | 空 |
| G9M2 vs S5M2X | 空 | 空 |

⇒ **AF 菜单文本/选项在 UI 资源层是同一套**。计数差异（如 S1R2 `Eye/Face/Body` 3 次 vs 2 次）只是重复字符串/语言块，不是独立功能。

### 5.2 机型矩阵（Y/N + 次数）

| 功能 | S5M2X | S1R2 | S9 | G9M2 | 备注 |
|---|---|---|---|---|---|
| Focus Mode AFS/AFC/MF | Y | Y | Y | Y | 同串 |
| AFS/AFF/AFC 标签 | Y(28) | Y(28) | Y(28) | Y(28) | AFF 只是组合串 |
| AF Mode 8 项 | Y | Y | Y | Y | Tracking/Full/Zone×3/1-Area×2/Pinpoint |
| AF Detection Setting | Y | Y | Y | Y | on/off |
| 6 类主体 | Y | Y | Y | Y | 人/动物/车/摩托/火车/飞机 |
| 12 部位 | Y | Y | Y | Y | 眼/脸/体/头盔/车头等 |
| AF Custom Photo | Y | Y | Y | Y | 帮助串 |
| AF Custom Video | Y | Y | Y | Y | 帮助串 |
| AF Speed / AF Sensitivity | Y | Y | Y | Y | 各 2 次 |
| AF Area Switching Sensitivity | Y | Y | Y | Y | 1 |
| Moving Subject Prediction | Y | Y | Y | Y | 2 |
| AF-Point Scope | Y(13) | Y(19) | Y(19) | Y(15) | 次数差=重复 |
| **EVF** | Y | Y | **N** | Y | S9 无 EVF（公开规格） |

> S1R2/S9/G9M2 没有各自的 menuxml 解包；上表「Y」是 **osdover 同串集** + 同源代码推断（◇）。S9 的 EVF=N 是硬件规格（★ 公开资料），不是串推断。

### 5.3 eep 差异（真正的机型差异）

| 机型 | 5DAE/B0/B2 | 5DB8 | 56A0 | 5C26 | 5C7E | 5D90 |
|---|---:|---:|---:|---:|---:|---:|
| S5M2X | 20/20/20 | 100 | 80 | 800 | 1800 | 18 |
| S1R2 | **5/5/5** | **180** | **65** | 800 | 1800 | 18 |
| S9 | 20/20/20 | 100 | 80 | 800 | 1800 | 18 |
| G9M2 | **5/5/5** | **0** | 80 | **0** | **1000** | **12** |

读法：

- **S1R2**：AF-C 低速门控 5（比 S5M2X 20 更灵敏）、保持 180 ms、ROI 65%（更收紧）——与 238/285 的「S1R2 调校更积极」一致。
- **G9M2**：门控 5、保持 0、`5C26=0`/`5C7E=1000`、`5D90=12`；光圈门语义可能不同（0 可能是「不启用默认门」），需单独核对（○）。
- **S5M2X / S9**：同一套 20/20/20、100、80、800/1800、18——与 330 的「两机型 AF 参数逐值相同」一致。

### 5.4 机型备注（菜单层之外）

| 机型 | 菜单/UI | AF 算法/调校 | 视频读出 |
|---|---|---|---|
| S5M2X | 8 区 + 6 主体 + 12 部位 + AF Custom Photo/Video | 290 条 af_cont；6 败 3 胜未编入（◇ 285）；`AFC` 门控 20/20/20 | 1080p60 FULL h=2 无 PDAF |
| S1R2 | 同串集 | **706 条 af_cont；6 败 3 胜；5/5/5、180、65** | 逐模式未分析（○） |
| S9 | 同串集；**无 EVF** | 334 条 af_cont；20/20/20、100、80 | **1080p60 h=1 有 PDAF**（★ 外部 + ◆） |
| G9M2 | 同串集 | 5/5/5、0、80、`5C26=0/5C7E=1000`、`5D90=12` | 未分析（○） |

> 结论：**菜单枚举层四机型同构；真正的差异在 eep 调校、af_cont 规模、滞回、EVF、视频读出。**

---

## ⑥ 菜单字符串偏移表

### 6.1 生成方法

- 对每个 menuxml title，在 `osdover` 里用 UTF-16LE 精确搜索；en 优先在 `0x780000–0x7B7000`（英文菜单块），zh-CN 优先在 `0xD00000–0xDC0000`（中文块），找不到再全文件。
- 短串（`AFS`/`AFC`/`MF`/`Zone`）会多命中；表里记**首次偏移 + 全文件出现次数**，不保证是「菜单标签那一次」。
- 完整表：`evidence/menu/menu_string_offsets.csv`（en + zh-CN，70 项）。

### 6.2 关键偏移（S5M2X osdover）

| 菜单项 | en 偏移 | zh-CN 偏移 | en 次数 |
|---|---:|---:|---:|
| Focus Mode | `0x8f6910` | `0xd65af8` | 8 |
| AFS | `0x7843d8` | （未重定义） | 196 |
| AFC | `0x7843e8` | （未重定义） | 212 |
| MF | `0x784936` | （未重定义） | 464 |
| AF Mode | `0x8f2a68` | `0xd63bd8` | 10 |
| Tracking | `0x888318` | `0xd6cfe0` | 32 |
| Full Area AF | `0x92b0d0` | — | 2 |
| Zone | `0x7e1e60` | — | 88 |
| 1-Area | `0x8f51d0` | — | 21 |
| Pinpoint | `0x869d80` | — | 18 |
| AF Detection Setting | `0x92c878` | — | 1 |
| Human | `0x92ac7a` | — | 31 |
| Eye/Face/Body | `0x938408` | — | 2 |
| AF-Point Scope | `0x9183a8` | — | 13 |
| AF Custom Setting(Photo) | `0x915962` | — | 1 |
| AF Custom Setting(Video) | `0x91599a` | — | 1 |
| AF Area Switching Sensitivity | `0x915b7a` | — | 1 |
| Moving Subject Prediction | `0x915bba` | — | 2 |
| AF Sensitivity | `0x910948` | — | 2 |
| AF Speed | `0x915e50` | — | 2 |
| Set 1/2/3/4 | `0x915b38/0x915b58/0x915b48/0x915b68` | — | 各 6 |
| Locked On / Responsive | `0x915e22/0x915e3a` | — | 4/4 |
| Fast / Slow | `0x915e68/0x915e78` | — | — |

> 短串偏移的「首次」可能是别的语言/帮助文本；要精确到菜单标签，需要 psm 的字符串 ID 表（○，未定位）。

### 6.3 为什么没有「AF Custom」的 menuxml 节点

- S5M2X menuxml 版本 2.0（2024-09-30）里有 Focus Mode/AF Mode/AF Detection，但**没有 AF Custom Setting**。
- V2.7 的 `osdover` 有完整 AF Custom 帮助文本（0x915962 起）⇒ 该页面由 **psm/固件动态生成**，不是静态 XML。
- psm 里有 `NET_DATA_SETTING_TYPE_AF_MODE` / `..._FOCUSMODE` / `..._AF_AUTO` 等类型串，但没有 AF Sensitivity/Speed 的独立类型串；参数可能走另一条 `PsmCsv_CamctrlReplyBody_Focus` 通道（○）。

---

## ⑦ 未决与缺口

| # | 未决 | 状态 | 怎么补 |
|---:|---|---|---|
| 1 | `cam+0xD3C` 的 0/1/2/3/4 与 AFS/AFF/AFC/MF 的精确对应 | ○ | 运行期读 `cam+0xD3C` + 菜单切 AFS/AFC/MF；或找 PTP 0x500A 写者（O4） |
| 2 | `cam+0xD38` 的直接写入者 | ○ | 全镜像未找到 store；可能在低地址 RTOS/IPC；查 O4 写者链 |
| 3 | AF Custom 参数 → eep/运行配置的写者 | ○ | `menu_save` 全 FF；需 psm 配置对象/PTP 0x9415 或运行期读 |
| 4 | S1R2/S9/G9M2 的 menuxml | ○ | 仅 S5M2X 有 XML；其余按 osdover 同串集推断 |
| 5 | 「AF-A/AF-F」是否存在 | ◆ 否 | 全 XML/串池无独立项；松下用 AFS/AFF/AFC |
| 6 | AF Custom 视频页的完整参数表 | ◇ | 帮助串只给 AF Speed/AF Sensitivity；其余参数未在串池展开 |
| 7 | `status+0xB8` 的 1..6 与 AF 区域模式的对应 | ◆ 否 | 它是 PD 算法模式，不是菜单；不要混 |
| 8 | 短串偏移的「菜单标签」精确位置 | ○ | 需 psm 字符串 ID/表；当前为首次出现 |
| 9 | G9M2 `5C26=0`/`5C7E=1000` 的光圈门语义 | ○ | 与 S5M2X 800/1800 不同；需单独反汇编 G9M2 0x374450 同构函数 |
| 10 | 四机型实时菜单值（非 eep 默认） | ○ | 需真机/模拟器读运行配置；本报告只有镜像默认值 |

---

## 附录 A · 地址速查

```
S5M2X menuxml（S5M2X V2.0）
  record_menu 行 1145 起；AF 节点 1515–1612；titles 3203–3243（en）/5438–5475（zh-CN）
  AF-Point Scope 行 2542

S5M2X osdover（26_osdover.bin）
  0x780000–0x7B7000  英文菜单块
  0x8f2a68           AF Mode
  0x8f6910           Focus Mode
  0x910948           AF Sensitivity
  0x915962           AF Custom Setting(Photo)
  0x91599a           AF Custom Setting(Video)
  0x915b7a           AF Area Switching Sensitivity
  0x915bba           Moving Subject Prediction
  0x915e50           AF Speed
  0x938408           Eye/Face/Body

S5M2X compress_pr（VA = 0x1_1CA36000 + off）
  0x9376C8           cam+0xD3C 状态机读点（[0x11D36E320]=cam）
  0x937BA8           写 cam+0xD3C=3（候选）
  0x937C94           写 cam+0xD3C=0（候选）
  0x937710           写 cam+0xD3C=4（候选）
  0x376C00/0x376E24/0x377120/0x3774F8   cam+0xD38 读点
  0x376CD0/0x376CE8/0x3775E0            ctx+0x6F0 写点
  0x38A05C           status+0xB8 写点
  0x388130/0x388138  AF 区表 +0x56/+0x58 读点
  0x385CE0           PD 覆盖图
```

## 附录 B · 证据文件

| 文件（`analysis/af-global/evidence/menu/`） | 内容 |
|---|---|
| `af_menu_items.csv` | 70 行：58 menuxml + 12 osdover AF Custom；含映射目标/级别 |
| `menu_string_offsets.csv` | en + zh-CN 菜单字符串偏移（osdover 首次偏移 + 次数） |
| `model_menu_matrix.csv` | 四机型 AF 功能 Y/N + 次数 |
| `model_eep_matrix.csv` | 四机型 9 个 AF eep 参数逐值 |
| `state_fields.csv` | cam+D38/D3C、ctx+6F0、status+B8、AF 区表 |
| `osd_af_diff.txt` | 四机型 AF 英文串集差分（为空） |
| `README.md` | 生成器/口径/合规 |

复现：

```powershell
.venv/Scripts/python.exe work/af-global/menu/gen_menu_evidence.py
```

## 附录 C · 合规

- 本文及 evidence 仅存本机 ``，未上传任何仓库/外部服务。
- 不含密钥、口令、公网 IP、相机序列号。
- S9（MC8259）内容按用户规定**整份留在本地、不上传**。
- 未连接相机；未写任何固件字节或 RAM。
