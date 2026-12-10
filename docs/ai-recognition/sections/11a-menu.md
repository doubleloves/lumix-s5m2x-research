# 485 · 机内人脸识别与菜单方案 · 第 1 部分：菜单系统与新增入口

> 项目：LUMIX DC-S5M2X（MC8223X）V2.7 固件逆向 · 子任务 11a
> 方法：**只读静态**（组件文件 + rootfs 解包 + 反汇编）；未连相机、未写固件/RAM、未上传
> 证据分级：**◆ 直证**（我亲自读到的字节/串/指令）｜**◇ 推断**（有证据但需一步解释）｜**○ 未验证**
> 日期：2026-12-08　｜　时间盒 75 min
> 工具：`analysis\AI识别全景\tools\rdc.py`（本次新写，组件通用：grep/ctx/xml/xref/dis/tables）、`tools/scan_menu_markers.py`

---

## 0. 一页纸（先看这 8 条）

1. **菜单不是一张二进制结构表，是 XML。** 机内 UI 菜单的权威定义在 rootfs 的
   `/etc/menuxml/MC8223X_allmenu.xml`（**455,470 B**，`model="S5M2X" version="2.0" date="20240930"`）：
   **1140 个 `<item>` 标签 / 851 个唯一 id / 3772 条 `<title>` / 11 种语言**。◆
2. **postboot5 不存菜单树，只存"运行期状态覆盖层"**：它把每个菜单项拼成
   `<item id="…" enable="yes|no" value="…" />` 文本，包进
   `<camrply><result>ok</result><menuinfo model="%s" version="2.0">…</menuinfo></camrply>`。
   源码文件名就写在这段数据旁边：**`netmw_wlv_menu_info.c`**（postboot5 `0x154958`）。◆
3. **纠正任务书的一处说法**：postboot5 里 **`menuxml` 出现 0 次**、`record_menu` 0 次。
   `menuxml` 只在 `05_program.bin` 出现 1 次（`0xaa53e1`），且位于 rootfs 的 **squashfs 目录表**里
   （同处有 `MC8223X_allmenu.xml` `0xaa4ec1`）——那是**路径**，不是记录类型。◆
4. **两套菜单词表不是同一套**：postboot5 模板 **1582 条 / 1426 个唯一 id**；静态 XML **851 个唯一 id**。
   差集 635 个 id **只在 postboot5**（`afmode_facedetection`、`af_auto_target_face`、`afmode_auto_recognize*`、
   `afmode_225area/23area/49area`、`v_quality_*`、`4kphoto*`、`scn_gid_*`…）；
   反向差集 60 个 id **只在 XML**（`zoom`、`self_shot`、`tch_ae`、`tch_shtr`、`af_point_scope`、`pictsize_L*/M*/S*`…）。◆
   ⇒ 任务书里那三条"人脸菜单现状"里，**只有 `af_auto_parts_eye_face` 是真机内 UI 项**；
   `afmode_facedetection` / `af_auto_target_face` **不在机内菜单 XML 里**，它们是**手机遥控菜单**的词表。◆
5. **"人脸注册"没有任何现存节点**：XML 851 个 id 里 `recog / regist / gallery / person / ninsho` **零命中**；
   `face` 只命中 `af_auto_parts_eye_face(_body)` 两个"目标部位"项。◆
6. **新增一个机内菜单项的最小改动 = 只改 XML（数据），不改代码**——前提是 UI 真的是 XML 驱动。
   直接证据只到"XML 里有 `img`(288)/`img_type=svg`(288)/`code`/`min_val·max_val·step_val`/`cmd_mode` 这些
   **纯 UI 语义字段**"，**消费者进程不在已解包 rootfs 里**（解包只剩 7.3 MB，899 个文件多数 0 B）⇒ **◇ 未闭环**。
7. **菜单值保存块 `30_menu_save.bin` 是 262,144 B 全 `0xFF` 空白模板**（无头、无串、无结构可读）；
   组件名 `menu_save` 在 `06_compress_pr.bin` 的组件名表里（`0xbd4700`）。◆
   ⇒ 保存块的**字段布局无法从静态镜像读出**（○），只能从"谁写它"的代码反推，本次未定位到写点。
8. **人脸注册最自然的落点**：`record_menu`（机内设置页）→ `menu_item_id_afsettings`(AF 设置) 子菜单下、
   `af_auto_targets`(检测拍摄对象) 之后。**不要放播放页**：`play_menu` 在本 XML 里是**空容器**（0 项）。◆

---

## 1. 菜单数据模型（必答 Q1）

### 1.1 静态定义：`MC8223X_allmenu.xml`（◆）

文件：`work/alldiff/rootfs/v27_r0_x/etc/menuxml/MC8223X_allmenu.xml`（455,470 B，UTF-8，LF）
固件内路径：`/etc/menuxml/MC8223X_allmenu.xml`（由 `05_program.bin` `0xaa4ec1` 的 squashfs 目录项证实）

```
<?xml version="1.0" encoding="utf-8"?>
<camrply>
  <result>ok</result>
  <menuset model="S5M2X" version="2.0" date="20240930">
     <home_menu><menu>…</menu></home_menu>            ← 0 项（空）
     <play_menu><menu>…</menu></play_menu>            ← 0 项（空）
     <record_top><menu>…</menu></record_top>          ← 223 项（拍摄首屏/参数条）
     <record_qmenu><menu>…</menu></record_qmenu>      ← 296 项（快捷菜单）
     <record_menu><menu>…</menu></record_menu>        ← 610 项（主设置菜单）
     <record_tab><menu>…</menu></record_tab>          ← 6 项
     <record_tab2><menu>…</menu></record_tab2>        ← 5 项
     <titlelist model="S5M2X" version="1.0" date="20240930">
        <language code="en" default="yes"><title id="…">…</title>…</language>
        <language code="ja">…</language>  … 共 11 种
     </titlelist>
  </menuset>
</camrply>
```

**元素只有 8 种**：`camrply / result / menuset / home_menu|play_menu|record_top|record_qmenu|record_menu|record_tab|record_tab2 / menu / group / item / titlelist / language / title`。
`<group>` = **单选组**（一组互斥叶子），`<menu>` = **子菜单容器**（点进去的新一屏）。

**`<item>` 的 12 个属性**（实测出现次数，◆）：

| 属性 | 次数 | 含义 | 谁用 |
|---|---|---|---|
| `id` | 1140 | 菜单项标识，全局名 `menu_item_id_*`；**同 id 可出现多次**（289 个 id 重复，如 `whitebalance_auto` 分别在 `record_top`(行 464，带图标) 与 `record_qmenu`(行 595，无图标)） | UI 定位 + 状态回填 |
| `title_id` | 1140 | 标题串键，指向 `titlelist` 的 `<title id=…>` | UI 取多语言串 |
| `func_type` | 111 | 控件类型：`select`(52，单选容器)、`submenu`(12，子菜单容器)、`on_off`(8，开关)、`sp_embeded_*`(39 种，特殊内嵌控件：光圈/快门/F·SS/曝光补偿/ISO/WB/AF-Point Scope…) | UI 渲染器分派 |
| `cmd_mode` | 1053 | **命令类别，全表只有一个值 `setsetting`** | 业务分派 |
| `cmd_type` | 1053 | **设置键**（字符串，如 `af_auto_target`、`af_auto_parts`、`photostyle`、`focusmode`、`afmode`） | 业务分派 |
| `cmd_value` | 1052 | **设置值**（字符串枚举，如 `portrait`、`eye_face`、`v_h`+`cmd_value2=horizontal`） | 业务分派 |
| `cmd_value2` | 203 | 第二值（二维枚举，如 `v_h`+`horizontal/vertical`、`__value__` 占位=取当前显示值） | 业务分派 |
| `img` | 288 | 图标资源名（svg symbol id，如 `s_lvf_image_ctrl_standard_sp1`） | UI 图标 |
| `img_type` | 288 | **只有 `svg` 一个值** | UI 图标格式 |
| `min_val` `max_val` `step_val` | 各 9 | 滑条型项的上下限/步长 | UI 滑条 |
| `code` | 11 | **不是 item 属性**，是 `<language code=…>`（en/ja/de/fr/it/es/zh-TW/zh-CN/nl/ru/ko） | 本地化 |

**标题/本地化**（◆）：`<titlelist>` 里 `<language>` 11 个；`en` 带 `default="yes"` 且 **1089 条 title（全量）**，
其余语言是**部分覆盖**：ja 311、de 253、fr 261、it 255、es 264、zh-TW 275、zh-CN 277、nl 252、ru 268、ko 267。
⇒ 架构上**本来就允许"某语言缺串 → 回落 en"**（否则非 en 语言不会只有 1/4 的条数）。

AF 子树的父子关系（◆，行号=XML 行）：

```
record_menu / menu
└─ <item id=menu_item_id_focusmode  func_type=select>       行1515  └ group{ afs, afc, mf }
└─ <item id=menu_item_id_afsettings func_type=submenu>      行1526
   └ menu
      ├─ <item id=menu_item_id_afmode func_type=select>      行1528  └ group{ aftracking, fullarea, v_h(×2), oval, 1area_asst, 1area, pinpoint }
      ├─ <item id=menu_item_id_af_auto func_type=on_off cmd_type=af_auto cmd_value=__value__>  行1548
      ├─ <item id=menu_item_id_af_auto_targets func_type=submenu>   行1550
      │  └ menu
      │     ├─ <item id=menu_item_id_af_auto_target func_type=select>  行1552
      │     │  └ group{ portrait, animal, car, bike, train, plane }     行1554-1564
      │     ├─ <item id=menu_item_id_af_auto_parts_portrait func_type=select> 行1568
      │     │  └ group{ eye_face_body, eye_face }                      行1570/1572
      │     ├─ …_parts_animal → group{ body, eye_body }                 行1576-1580
      │     ├─ …_parts_car    → group{ car_body, car_pinpoint }         行1584-1588
      │     ├─ …_parts_bike   → group{ bike_body, bike_pinpoint }       行1592-1596
      │     ├─ …_parts_train  → group{ train_body, train_pinpoint }     行1600-1604
      │     └─ …_parts_plane  → group{ plane_body, plane_pinpoint }     行1608-1612
      └─ （无 face detection / auto recognize / registration 节点）
```

### 1.2 运行期状态层：postboot5 的 `<menuinfo>`（◆）

组件 `11_postboot5_r.bin`（1,835,008 B，`LOAD` 容器：`4c 4f 41 44 00…` @0，4 个 qword @0x08）里，
菜单相关只有**一处代码 + 一大片字符串常量**：

| 地址（文件偏移） | 内容 | 说明 |
|---|---|---|
| `0x139338` | `<?xml version="1.0" encoding="utf-8"?>` | 响应头 |
| `0x139368` | `<camrply>` | 协议信封（与 Wi-Fi 其它应答同构：`0x124b67/0x126517/0x127ec7` 也有 `<camrply>`） |
| `0x139378` | `<result>ok</result>` | |
| `0x139390` | `<menuinfo model="%s" version="2.0" >` | **`%s` = 机型名**（由 `bl 0x38fc0` 取） |
| `0x1393b8` | `</menuinfo>` | |
| `0x1393c8` | `</camrply> ` | |
| `0x139310` | `<rotate>%d</rotate>` | 该响应里还夹了旋转角（另一子块用） |
| `0x1393e0` 起 | **1582 条** `<item id="menu_item_id_…" enable="%s" />` 或 `… enable="no/yes" value="%s" />` | 逐项状态片段 |
| `0x154958` | `netmw_wlv_menu_info.c` | **源文件名**（netmw=网络中间件，wlv=无线实时取景） |

**生成函数（◆）**：`0x6cc00`（唯一调用者 `0x830d4`，在响应组装函数内）。核心循环（原文）：

```
0x6cc3c  adrp x21, #0x78000
0x6cc40  ldr  x2, [x21, #0xf50]        ; → [0x78f50] = 0x1223e6580  ← 每项 u32 属性数组（在 BSS/RAM）
0x6cc44  …
0x6cc5c  ldr  w1, [x2, x0, lsl #2]     ; attr[i]
0x6cc64  cmp  w1, #2
0x6cc68  b.ne next                     ; 只有 attr[i]==2 的项才输出
0x6cc6c  adrp x0, #0x78000
0x6cc70  ldr  x0, [x0, #0xf58]         ; → [0x78f58] = 0x154d40  ← value 字符串指针数组（2220 项）
0x6cc74  ldr  x24, [x0, w3, uxtw #3]   ; 取该项的 value 串
0x6cca0  ldr  x1, [x0, #0x28]          ; → 0x139f10 "<item id="menu_item_id_crtv_ctrl" enable="no" />"
0x6cca8  bl   #0x33c                   ; 追加（返回长度，累加到 w19）
0x6cccc  ldr  x1, [x0, #0x30]          ; → 0x139f48 "… enable="no" value="%s" />"
0x6ccd4  bl   #0x33c                   ; 格式化追加
```

⇒ **运行期数据模型 = 3 个平行数组 + 1 个模板指针数组**（全部按"项序号 i"索引，不按字符串 id）：

| 数组 | 指针槽（postboot5） | 目标 | 元素 | 证据 |
|---|---|---|---|---|
| 属性/可见性 | `[0x78f50]` | `0x1223e6580`（**在文件外 = BSS/RAM**） | `u32`，`==2` 才输出 | `0x6cc40/0x6cc5c/0x6cc64` ◆ |
| value 串 | `[0x78f58]` | `0x154d40`（2220 × 8 B） | `char*`（`pop`/`noeffect`/`portrait`/`1area`…） | `0x6cc70/0x6cc74` ◆ |
| 片段模板 | `0x78f60` 起**连续 8 B 指针表**（直至 `0x7aac8`+） | `0x139xxx` | `char*` 到 `<item … enable="%s" />` | `0x79028/0x79030` 直接取槽 ◆ |
| `enable` 取值 | — | — | 参数 `w22`（`mov w22,w1; and #0xff`）+ attr[i] 逻辑与 | `0x6cc18/0x6ccbc-0x6ccd0` ◇ |

**地址基址**：本次用"指针表反解"确认 `postboot5` 的装载基址候选 **`0x11FC16000`**——
`0x83160/0x83170/0x83178/0x83180` 连续 4 个 qword 正好等于 `0x11FC16000 + {0x139338,0x139368,0x139378,0x139390}`（◆，与 `178` 报告表中 postboot5 的 `0x11FC16000` 一致）。
另两个候选（`0x1222B6000`=LOAD 头第 3 个 qword、`0x4BA0000`=`172` 报告的加载址）也是页对齐，
**本报告所有 adrp 推导都只依赖页对齐，与取哪个基址无关**（◇ 注释）。

### 1.3 谁解析/渲染（必答"哪个函数/表"）

| 环节 | 结论 | 依据 |
|---|---|---|
| 生成运行期 XML | **postboot5 `0x6cc00`（发射器）+ `0x83000` 附近的组装器（唯一调用者 `0x830d4`）** | ◆ 反汇编 |
| 组装器还调 `0x6ca30`、`0x7b190` 两个子块发射器 | ◇ 同一文件内的分页/分组发射 | ◆ 调用点 |
| 解析静态 XML | **不在 RTOS 侧**：postboot1/3（`07/09`）、compress_pr、osdover 对 `menu_item_id`/`title_id`/`setsetting` **全部 0 命中** | ◆ 58 组件扫描 |
| 解析器存在的证据 | `05_program.bin` 内有 `libexpat.so.1.6.7`(`0xaa0743`) 与 `libxml2.so.2.9.7`(`0xaa1d21`) 及其**挂载路径** `/mnt/rfs2/usr/lib/…` | ◆ 字符串 |
| 消费者二进制 | **○ 未找到**：rootfs 解包只有 7.3 MB / 899 文件，`usr/bin` 多为 0 B 占位 | ◆ 实测目录 |

⇒ **◇ 工作模型**：Linux 侧 GUI 进程读 `/etc/menuxml/MC8223X_allmenu.xml`（结构+标题+图标+cmd 三元组）→
渲染菜单 → 用户选择后按 `cmd_mode/cmd_type/cmd_value` 下发设置；RTOS 侧（postboot5）只在**被问"现在哪些能点/现在是什么值"**时回 `menuinfo`。
这条链**缺 GUI 进程这一环**，是本报告最大的未闭环点（见 §9）。

---

## 2. 新增一个菜单项要动哪里（必答 Q2）

### 2.1 一个菜单项在两侧各要什么

| 侧 | 需要的元素 | 是否可只改数据 |
|---|---|---|
| **机内 UI（静态 XML）** | ① `<item id title_id func_type cmd_mode cmd_type cmd_value [img img_type min/max/step]>` ② 放进某个 `<menu>`/`<group>`（决定父容器与顺序）③ `titlelist` 里加 `<title>`（至少 en）④ 若要图标：`img=` 指向一个已存在的 svg symbol | **是**（若 UI 真按 XML 渲染）◇ |
| **运行期状态（postboot5）** | ① 一条 `<item … enable="%s" />` 模板串（并进 `0x78f60` 起的指针表，占一个新序号）② 属性数组 `[0x78f50]→0x1223e6580` 新序号填 2 ③ value 串数组 `0x154d40` 若需要 `value="%s"` ④ 发射器里新增该序号的 `cmp/emit` 代码（**代码**） | **否** —— 除非复用已有序号/已有模板 ◇ |
| **业务处理** | `cmd_type` 必须被下游认识（设置键注册表） | **○ 未定位** |
| **保存** | 值落到 `menu_save`/eep 的哪个键 | **○ 未定位** |

### 2.2 顺序与"序号"的绑定方式（重要）

- **UI 顺序 = XML 文档顺序**（元素顺序即渲染顺序，`group` 内顺序即选项顺序）。◆（结构直接可读）
- **运行期状态 = 按"序号 i"对齐**，不是按字符串 id。发射器用 `attr[i]`、`templates[i]`、`values[i]`。
  ⇒ 新增项**若要在遥控菜单里也出现**，必须把新项插到数组尾部或同步平移所有索引（**高风险**）；
  **若只在机内 UI 出现**，则完全不用碰 postboot5。◇（由 §1.2 的索引式寻址推出）

### 2.3 结论

- **"只加数据不改代码"有一条路**：只改 rootfs 的 `MC8223X_allmenu.xml`（+ titlelist）。
  代价：**必须重建 squashfs 并重签名整包 UPD**（见 §7）。
- **要让"遥控菜单/手机 App"也看见新项**：必须改 postboot5（新模板串 + 索引表 + 代码分支）→ 必动代码。◇

---

## 3. 处理器绑定（必答 Q3）

### 3.1 声明的绑定三元组（◆）

XML 里 **1053/1140** 个 item 带 `cmd_mode="setsetting"`（**唯一值**）+ `cmd_type` + `cmd_value`(+`cmd_value2`)。
这就是"菜单项 → 业务属性"的**声明式映射表**：

| cmd_type（设置键） | 例子项 | cmd_value 例 | 语义 |
|---|---|---|---|
| `afmode` | `…_afmode_aftracking` | `aftracking / fullarea / v_h(+cmd_value2=horizontal\|vertical) / oval / 1area_asst / 1area / pinpoint` | AF 区域形态 |
| `af_auto` | `menu_item_id_af_auto` | `__value__`（取当前显示值） | 主体检测 开/关 |
| `af_auto_target` | `…_portrait/animal/car/bike/train/plane` | 同名枚举 | 检测对象类型 |
| `af_auto_parts` | `…_eye_face_body / eye_face / body / eye_body / car_body / car_pinpoint / bike_body / bike_pinpoint / train_body / train_pinpoint / plane_body / plane_pinpoint` | 同名枚举 | 目标部位 |
| `focusmode` | `…_afs/afc/mf` | 同名枚举 | 对焦模式 |
| `photostyle` | `menu_item_id_ph_sty_*` | `standard/vivid/…` + `cmd_value2=__value__` | 照片风格 |

- **`__value__` 的语义（◇）**：取"该项当前的显示值"——用于那些值不是固定枚举、而由状态算出来的项
  （曝光补偿、ISO、WB 色温）。证据：`cmd_value="__value__"` 出现在 9 个 `sp_embeded_*` 项与 2 个滑条项的
  `cmd_value2` 上，且这些项没有固定 `cmd_value` 枚举。
- **`func_type=select/submenu` 的项没有 cmd_***：它们是**容器**（点击=进入下一屏/展开），不产生设置事件。◆

### 3.2 事件怎么送到业务（◇/○）

- **找不到**任何组件里存在 `cmd_type` 的键表：全 58 组件中 `setsetting` **只在 XML 里**出现；
  `af_auto_target`/`af_auto_parts`/`photostyle`/`focusmode` 只在 **postboot5 的 XML 模板串内部**出现（◆）。
  ⇒ 业务侧不是按这些字符串查表，而是**UI 侧把字符串翻成内部 id/命令号**再发（◇）。
- 已知的状态出口（`af-global` 的 `state_fields.csv`）：`cam+0xD3C`（focusmode 候选）、AF 区表 `+0x56/+0x58`、
  `cam+0xD38`（驱动态）——这些是"菜单值最终落到哪"的**候选**，本次未新增证据，沿用 `af-global/27` 的 ◇ 级别。
- **若要接"人脸注册"**：入口应是**新的 `cmd_type`**（如 `face_regist`）+ `cmd_value`（`add/del/list`），
  由 UI 侧翻成一个新的设置键。**不要复用 `af_auto_target`**（那是"检测对象类型"的枚举，语义不同）。◇
- **○ 未定位**：`setsetting` → RTOS 设置结构 的那一跳（GUI 进程不在解包内）。

---

## 4. 人脸相关菜单现状 + 人脸注册该放哪（必答 Q4）

### 4.1 三个被点名的项，逐个对账（◆）

| 项 | 在机内 UI XML？ | 在 postboot5 模板？ | 父菜单（XML） | 值/使能 |
|---|---|---|---|---|
| `menu_item_id_af_auto_parts_eye_face` | **在**，行 **1572** | 在（`0x148167`） | `af_auto_parts_portrait`（行 1568，`func_type=select`）→ `<group>` | `cmd_type="af_auto_parts" cmd_value="eye_face"`，标题 en `Eye/Face`、zh-CN `眼部/面部`、ja `被写体の部位(人物)` |
| `menu_item_id_afmode_facedetection` | **不在** | 在（`0x13ad17`，紧邻 `afmode` 与 `afmode_aftracking`） | —（仅遥控词表） | 模板 `enable="%s"`，无 value |
| `menu_item_id_af_auto_target_face` | **不在** | 在（`0x147aa7`，夹在 `…_portrait` 与 `…_animal` 之间） | —（仅遥控词表） | 模板 `enable="%s"`，无 value |
| `afmode_auto_recognize`(+`_animal_on/off`) | **不在** | 在（`0x13aeff`–`0x13b08f`） | —（仅遥控词表） | 两种 enable 变体 |

> **对既有报告的更正**：`484` §1.1 把 `afmode_facedetection`/`af_auto_target_face` 当作"人脸/眼检测"的**菜单证据**。
> 严格说这两条只是 **`netmw_wlv_menu_info.c` 的遥控词表**（该词表是跨机型共用的超集，含 AVCHD/4KPhoto/场景指南等
> S5M2X 机内 UI 根本不存在的项）。**机内 UI 的人脸证据只有 `af_auto_parts_eye_face`**（+ 已确认的 AF 链路）。
> 这不改变 484 "有检测、无识别"的结论，但**证据链要换成"眼/脸作为目标部位可选"**。

### 4.2 放哪里最自然

| 候选父菜单 | 现状 | 评价 |
|---|---|---|
| **`record_menu` → `afsettings`（AF 设置）→ `af_auto_targets` 之后** | AF 设置子菜单已有 5 级嵌套、`af_auto_parts_*` 同级 6 个 select | **首选**：语义最近（都在"认什么/对哪里"），且是设置页，符合"注册/删除/列表"这种低频配置 |
| `record_menu` 顶层（与 `focusmode`/`afsettings` 平级） | 顶层 610 项里空间充裕 | 次选：可见性高但语义不够聚焦 |
| `record_qmenu`（快捷菜单） | 296 项，按拍摄档位显示 | 不合适：注册人脸是低频配置，不该占快捷位 |
| `play_menu`（播放页） | **空容器（0 项）** | **不可行**：S5M2X 这一版播放页没有菜单项定义，凭空新建一页 = 新容器 + 新 UI 布局，成本最高 |
| `home_menu` | **空容器（0 项）** | 同样不可行 |

⇒ **建议**：`record_menu → afsettings → （新 submenu `menu_item_id_face_regist`）→ { 注册 / 删除 / 列表 }`，
与 `af_auto_targets` 并列，位于其后（JSON/C 顺序即 UI 顺序）。

---

## 5. 字符串与本地化（必答 Q5）

| 问题 | 结论 | 证据 |
|---|---|---|
| 标题串在哪 | **在 XML 的 `<titlelist>` 里**（不在 osdover 的 UTF-16 池里——那是**另一套** UI 文本：`osdover` 16 MB 内 58 个菜单串命中，属"复用文本"） | ◆ `af-global/evidence/menu/menu_string_offsets.csv` 的 osd_offset 均为 osdover 内偏移；XML 里同一 title 有 11 语言 |
| 有几种语言 | **11**：en(default)/ja/de/fr/it/es/zh-TW/zh-CN/nl/ru/ko | ◆ |
| 只加英文行不行 | **行**。en 是唯一全量（1089 条），其余语言本来就缺大半（252–311 条）——缺串必然已有回落逻辑，否则非 en 语言无法显示 | ◆（计数）+ ◇（回落行为未实测） |
| 中/日要不要一起加 | 建议加：产品主要市场；zh-CN/ja 对 AF 项覆盖率很高（`title_af_auto` 等都有） | ◆ |
| 宽度/字体限制 | **○ 未验证**。XML 里没有长度字段；UI 侧截断/换行策略未知。已知：`title_f_and_ss` 这类最长串约 20 字符，`title_af_auto_parts_portrait` = `Target Parts (Human)`(19)；**新串建议 ≤ 18 字符英文 / ≤ 9 汉字**（按现有最长项对齐，◇） | 经验对齐，非实测 |
| OSD 字体 | osdover 存 UTF-16LE 文本与图形，但**菜单标题不来自那里**（本次确认 XML 自带标题） | ◆ |

---

## 6. 保存 / 恢复（必答 Q6）

| 问题 | 结论 | 证据 |
|---|---|---|
| 菜单值存哪 | 组件 **`30_menu_save.bin`（262,144 B = 0x40000）**：**整块 0xFF**（唯一字节值 255，`non-FF count = 0`，无 ASCII 串） | ◆ |
| 结构/偏移 | **读不出**（空白模板）。`history`(262,144)、`lens_hist`(393,216) 是邻居，语义上像"运行历史/镜头历史"，不是菜单值 | ◆ 文件；◇ 语义 |
| 保存块是否有头/校验 | **无任何可读头**（全 FF） | ◆ |
| 谁写它 | 组件名 `menu_save` 出现在 `06_compress_pr.bin` 的**组件名表**（`0xbd4700`，同表邻居 `fix`/`wifi_info`/`vizu_dp`/`xtk`/`grid`/`usbcharge`/`xlr`）——那是**组件清单/读写分发**，不是字段布局 | ◆ |
| 加新键会不会破坏现有块 | **未知（○）**。若是"定长记录数组 + 0xFF 表示未设置"，加键可能只是多一条记录；若是"按版本整体序列化"，加键会改变布局 ⇒ 必须先在模拟器里抓一次真实写入（见 §9） | ○ |
| eep 与 menu_save 优先级 | **○ 未定**。已知 eep 侧有 AF 参数（`eep+0x5DAE/B0/B2`、`0x5DB8`、`0x56A0`、`0x5C26`、`0x5C7E`，见 `af-global/27`），但那是**机型默认/标定值**；菜单用户值应在 `menu_save`。两者的覆盖顺序本次无新证据 | ◇ 沿用旧结论 |

---

## 7. 风险（必答 Q7）

| 改动 | 后果 | 可否恢复 | 依据 |
|---|---|---|---|
| **改 rootfs 里的 `MC8223X_allmenu.xml`** | 需解 squashfs → 改 → 重打包 → **整包 UPD 重签名**。签名是 ECDSA P-256；私钥不在手 ⇒ **必须走 `eep_fix+0x1801A=1` 跳过验签** | postboot/rootfs 属 **"能救"** 档（`335`：program#2~#7 与 postboot/eep 资源类可救） | AGENTS.md 事实 4/5；`335` |
| **改 postboot5（`11_postboot5_r.bin`）** | 模块在 RTOS 里按需加载；改字符串常量且**不动长度**最安全（模板串是 NUL 结尾、4 B 对齐，等长替换不破坏相邻指针）；若**新增串**必须同时扩表并平移索引 → 高风险 | postboot 可救（同上） | ◆ 结构；◇ 风险评估 |
| **UPD 组件的 SHA-256** | `MANIFEST.csv` 每组件都有明文 sha256 + digest 比对列（`digest_match=True` 全表）；改任一字节 ⇒ 必须同步改头里的 digest，否则 loader 直接拒 | 重打包工具 `work/upd_tools/upd_tool.py` 支持重算 | ◆ MANIFEST 结构 |
| **签名** | 未跳验签的机器上**任何改动都装不进去**；跳了验签后仍需 loader1→program#0→compress_pr 三级完好才有救砖通道 | — | AGENTS.md 事实 5 |
| **回滚** | 保留原 UPD（官方 V2.7 有签名）⇒ 可刷回；eep 只改 1 B（`+0x1801A`）可改回 | — | AGENTS.md |
| **"只加数据不改代码"可行路径** | **有**：只改 XML（结构+标题+cmd 三元组）。**但** 它的价值取决于 UI 是否 XML 驱动（§1.3 的 ◇）——**这是本项目最该先验证的一件事**，成本远低于改 postboot5 | — | ◇ |

---

## 8. 最小可行菜单：3 项（必答 Q8）

目标：`注册人脸` / `删除人脸` / `人脸列表`。

### 8.1 最小改动面

| # | 改动 | 文件 | 量 |
|---|---|---|---|
| 1 | 新增一个 `submenu` 容器项 `menu_item_id_face_regist` | `MC8223X_allmenu.xml`，`afsettings` 下、`af_auto_targets` 之后 | +1 个 `<item func_type="submenu">` + `<menu>` 包装 |
| 2 | 3 个叶子项（`_add` / `_delete` / `_list`） | 同上，容器内 `<menu>` | +3 个 `<item>`（`cmd_mode=setsetting cmd_type=face_regist cmd_value=add\|delete\|list`） |
| 3 | 4 条标题 × 11 语言（最小只做 en，建议 en+zh-CN+ja） | 同上 `<titlelist>` | +4×N 条 `<title>` |
| 4 | 图标（可选） | `img=` 引现有 svg symbol 或省略（288/1140 项有图标，说明**可省**） | 0–4 个引用 |
| 5 | 运行时状态（**仅遥控菜单需要**） | postboot5 | 若只做机内 UI：**0**；若遥控也要：+4 条模板 + 索引表扩展 + 发射器分支 |
| 6 | 业务处理 | GUI 侧 + RTOS 设置键注册 | **○ 未知**（本次未定位 dispatcher） |
| 7 | 存储 | `menu_save`（○ 布局未知）/ 或独立 `face_db` 文件（更安全，避开 §6 未知） | 建议**独立文件**，不动 menu_save |

### 8.2 三项的字段清单（可直接照抄进 XML）

```xml
<item id="menu_item_id_face_regist" title_id="title_face_regist" func_type="submenu">
<menu>
  <item id="menu_item_id_face_regist_add"    title_id="title_face_regist_add"
        cmd_mode="setsetting" cmd_type="face_regist" cmd_value="add" ></item>
  <item id="menu_item_id_face_regist_delete" title_id="title_face_regist_delete"
        cmd_mode="setsetting" cmd_type="face_regist" cmd_value="delete" ></item>
  <item id="menu_item_id_face_regist_list"   title_id="title_face_regist_list"
        cmd_mode="setsetting" cmd_type="face_regist" cmd_value="list" ></item>
</menu>
</item>
```
标题（建议值，英文 ≤18 字符）：`Face Registration` / `Register Face` / `Delete Face` / `Face List`；
zh-CN：`人脸注册` / `注册人脸` / `删除人脸` / `人脸列表`；ja：`顔登録` / `顔を登録` / `顔を削除` / `顔一覧`。

> **注意**：以上是**方案**，不是已验证可用的补丁。XML 的合法性（能否被消费者接受）、
> `cmd_type="face_regist"` 是否会被下游当未知键丢弃、以及 UI 是否有"submenu 下只允许 select 叶子"的约束——**全部 ○ 未验证**。

---

## 9. 未决 + 只读验证方法

### 9.1 未决清单（按价值排序）

| # | 未决 | 为什么重要 | 只读验证方法（不碰相机/固件） |
|---|---|---|---|
| U1 | **静态 XML 的消费者是谁**（哪个进程解析 `MC8223X_allmenu.xml`） | 决定"只改数据"这条路成不成立（§7 最后一行） | ① rootfs 完整解包（现在只有 7.3 MB/899 文件，多数 0 B）→ 在 `usr/bin`、`mnt/rfs2` 里 `grep -a "menuxml\|allmenu\|<menuitem"`；② 模拟器里 `lsof`/`/proc/*/fd` 看谁打开该文件；③ 在模拟器里把该 XML 改坏（只读挂载/内存覆盖）看哪一屏崩 |
| U2 | **`menuinfo` 的请求方**（是纯 Wi-Fi 遥控，还是机内 UI 也走它） | 若机内 UI 也走，则新项必须同时进 postboot5（§2.1） | 在模拟器抓 `netmw_wlv_*` 的套接字流量；或静态找 `0x83000` 组装器的上层调用者，回溯到命令分发（按 `0x1210f` 这个立即数找命令号表） |
| U3 | **`setsetting` → 设置结构 的那一跳** | 新 `cmd_type` 能否被识别 | 静态：在 program.bin 里找"字符串→id"的 hash/表（如 `crc32`/`strcmp` 循环 + 大跳转表）；动态：模拟器里发一条设置看哪个结构变 |
| U4 | **`menu_save` 布局** | 加键会不会破坏保存块 | 模拟器里改一个菜单值 → dump `menu_save` 分区 → 前后差分出"键→偏移"；再改第二个验证 |
| U5 | **eep vs menu_save 优先级** | 同上 | 同时改 eep 与 menu_save 里的同一参数，看启动后取哪个 |
| U6 | **UI 标题宽度/换行/截断规则** | 新串会不会被裁 | 模拟器里把某 title 换成 40 字符，看显示 |
| U7 | **postboot5 三个平行数组的完整边界** | 加项时索引平移的准确范围 | 已完成：模板指针表 `0x78f60` 起连续；`[0x78f50]`→BSS、`[0x78f58]`→`0x154d40`（2220 项）。**未做**：属性数组 `0x1223e6580` 的长度与填充者（在 BSS，需找写点） |
| U8 | **`af_auto_target_face` 是否在 S5M2X 上真的会被 emit** | 若会，说明机内已存在"人脸"作为主体类型（只是 UI 没暴露） | 找 `0x1223e6580` 的写入者：哪些函数把 attr[i] 置 2；再对 `af_auto_target_face` 的序号做交叉验证 |

### 9.2 只读验证的执行顺序（建议）

1. **U1 第一步就做**：它决定后面 80% 的工作量。手段是**补全 rootfs 解包**（纯本地，对 squashfs 解压即可），
   然后在解出的 ELF 里搜 `menuxml`/`allmenu`/`<item`/`img_type`。
2. U8（纯静态，1–2 h）：找 BSS 数组写点，确认 `af_auto_target_face` 在 S5M2X 上是否可达。
3. U3（模拟器）：这是"新菜单项能不能真的生效"的关键一跳。
4. U4/U5（模拟器，需要可写盘）：只改一个值、前后 dump 差分。
5. U6（模拟器）：最便宜的 UI 约束验证。

> **共同前提**：任何一步都不需要在真机上改固件。U1/U8 纯静态；U3–U6 在模拟器（`209`/`408`，7/7 稳定启动）里做。

---

## 10. 附：证据索引（本次亲自确认的地址）

| 项 | 位置 | 值/说明 |
|---|---|---|
| 静态菜单 XML | `work/alldiff/rootfs/v27_r0_x/etc/menuxml/MC8223X_allmenu.xml` | 455,470 B，`model=S5M2X version=2.0 date=20240930` |
| XML 在固件里的路径 | `05_program.bin` `0xaa4ec1`（`MC8223X_allmenu.xml`）、`0xaa53e1`（`menuxml`） | squashfs 目录项，**不是代码引用** |
| postboot5 响应头 | `11_postboot5_r.bin` `0x139338` | `<?xml version="1.0" encoding="utf-8"?>` |
| postboot5 `<menuinfo>` | `0x139390` | `<menuinfo model="%s" version="2.0" >` |
| postboot5 首个 item 模板 | `0x1393e0` | `<item id="menu_item_id_liveview_quality" enable="no" value="%s" />` |
| postboot5 源文件名 | `0x154958` | `netmw_wlv_menu_info.c` |
| 发射器 | `0x6cc00`（唯一调用者 `0x830d4`） | 索引式：attr[i]==2 才 emit |
| 组装器 | `0x83000` 附近（含 `bl 0x6cc00` @`0x830d4`） | 依次拼 `<?xml…`/`<camrply>`/`<result>ok`/`<menuinfo>`/子块/`</menuinfo>`/`</camrply>` |
| 子块发射器 | `0x6ca30`、`0x7b190` | 由组装器调用 |
| 属性数组指针槽 | `0x78f50` → `0x1223e6580`（BSS） | `u32 attr[i]`，`==2` = 输出 |
| value 串数组 | `0x78f58` → `0x154d40` | 2220 × 8 B 指针 |
| 模板指针数组 | `0x78f60` 起连续 | 指向 `0x139xxx` 各 `<item …>` |
| 菜单保存块 | `30_menu_save.bin` | 262,144 B，**全 0xFF** |
| `menu_save` 组件名 | `06_compress_pr.bin` `0xbd4700` | 组件名表内 |
| AF 项 XML 行号 | `focusmode`1515 / `afsettings`1526 / `afmode`1528 / `af_auto`1548 / `af_auto_targets`1550 / `af_auto_target`1552 / `portrait`1554 / `parts_portrait`1568 / `eye_face_body`1570 / `eye_face`1572 / `af_point_scope`2542 | ◆ |

**工具**（本次新增，均只读）：
`tools/rdc.py`（`grep/ctx/xml/xref/dis/tables`，任意组件）、`tools/scan_menu_markers.py`（58 组件菜单标记统计）。
基址约定：postboot5 = `0x11FC16000`（指针表反解，◇ 与 `178` 一致）；adrp 推导与基址选择无关。

---

*本文完。一句话：**S5M2X 的菜单是"XML 树 + 运行期 enable/value 覆盖"，人脸相关的机内入口只有"目标部位→眼部/面部"这一个；
要加人脸注册，最小面是 XML 里加 1 个 submenu+3 个叶子+4 条标题，不改代码——但"谁在读这份 XML"这一环尚未闭环。***
