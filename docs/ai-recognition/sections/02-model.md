# 02 · 模型本体逆向（7× VPMN + CEVA CDNN）

> 报告 02 / 2026-12-08 / 子代理 `model` / **只读静态分析**
> 对象：`analysis/comps/50_hm_d_nw_1st.bin … 56_hm_d_nw_7th.bin`（各 1,441,792 B = 0x160000）
> 对照：`analysis\AI识别全景\evidence\GH7_AI.NB`（GH7，公开项目样本，同格式）
> 前置：`analysis\167-VPMN格式逆向.md`（容器/段表/I-O 已解）
> 产物目录：`analysis\AI识别全景\data\`、`analysis\AI识别全景\drafts\`
>
> 证据分级：**◆ 直证**（字节/字段/反汇编直接读出）｜**◇ 推断**（多证据交叉、可证伪）｜**○ 未验证/候选**

> **勘误（2026-12-08，与 training 线核对后）**
> 1. **本模型的头不是公开 NanoDet 头**。公开 NanoDet v0.x / v1 / Plus 三代默认头都是 `C + 4×(reg_max+1)`（=C+32）+ DFL；本模型是 **`1(obj)+4(box)+C`、无 DFL**，属 **YOLOX 风格解耦头**。NanoDet 只提供**主干（ShuffleNetV2 1.0x）/ 颈部（PAN）/ 训练框架**血统，头/损失/解码是另一套（最可能 BCE(obj)+BCE(cls)+IoU+SimOTA）。GH7_AI.NB 的通道语义 `[dx, dy, log(w/stride), log(h/stride), obj, cls_body, cls_head]` 坐实这一点。
> 2. **4th 的 168/489 是 V2.1 `carglass` 的同拓扑重训**（同 168 层/489 op，pool 677,376→815,488 是编译期工作区变化，不是换 head）；**5th 才是真拓扑变化**（168/489→169/501）；6th/7th 为新增 169/501。本报告 §6 说的「4th 比 1st 少一个 Concat」是**相对 1st** 的图差，**不等于**「4th 换了 head/另一代架构」。

---

## 0. 结论摘要

| # | 结论 | 等级 | 关键证据 |
|---|---|---|---|
| 1 | 7 个模型全部是 **VeriSilicon NBG v1.14**（`VPMN`，hw_target 0x84），同一代 **NanoDet 系主干/训练血统**的 320×256、3 尺度、uint8 NCHW 检测器（**头为 YOLOX 风格，§8.1**）；backbone 是 **ShuffleNetV2 1.0x** 结构（stage 通道 24/116/232/464） | ◆ 格式/结构；◇ 通道 | §1、§4、§5 |
| 2 | 每模型 **123 个 Conv**；1st 有 169 层/510 op，2nd/3rd/5th/6th/7th 169 层/501 op，**4th 168 层/489 op** | ◆ | 头部 0x4C/0x50；层表 |
| 3 | 输出 `[N,1680]`，**1680 = 40×32 + 20×16 + 10×8**（stride 8/16/32 三个尺度） | ◆ | TP 命令 300/303/307：w2=1280/320/80，w3=w2×9 |
| 4 | **N = 1(obj)+4(box)+C(class)**：9/7/7/8/7/7/7 ↔ 4/2/2/3/2/2/2 类，算术全吻合 | ◇（强） | N 值 + 模型名 + 输出通道契约（**YOLOX 风格头，不是公开 NanoDet 默认头**，见 §8.1） |
| 5 | **无 DFL**：DFL 需要 4×(reg_max+1)≥32 个 box 通道，N 只有 9 → box 就是 4 通道；公开 NanoDet 是 `C+32+DFL`，故本模型头**不属于 NanoDet 家族** | ◆（由 N 反证） | §7.4、§8 |
| 6 | **4th 不是另一代架构**：它就是 1st 的图**去掉第 101 层那个 2 输入 Concat**，其余 67 层（name/uid/count）逐项一一对应，id 只是重编号；该 168/489 拓扑即 V2.1 carglass 的拓扑（V2.2 同拓扑重训，pool 677,376→815,488） | ◆ | §6 对照、model_lineage |
| 7 | V2.2 把 4th=`carglass`、5th=`bikenega1000` 换成 `nanodettrain`（**4th 同拓扑重训、5th 真拓扑变化**），并新增 6th/7th（169/501）；1st–3rd 13 版冻结 | ◆ | master_rows VDSEM-0051/0063/0093 |
| 8 | 网络选择：`mode` 值 **N → 网络 N−1**（3→2、7→6 为锚点，1→0…6→5 全表由 switch 反汇读出） | ◆ 映射；◇ mode 语义 | `compress_pr` 0x7004E8–0x700B5C |
| 9 | 参数约 **1.26 M**，MACs 约 **0.381 G**（0.76 GFLOPs）；系数区 1,041,728 B → **0.824 B/参数**，与 1 B/权重同量级 | ◇（±20–25%） | §5.5 |
| 10 | LCD coefficient 的**变长/压缩编码仍未解**；已排除定长 int8、纯 4 路输出切分、8+2 记录、4-bit 打包等假设 | ◆（排除本身有证据） | §10 |
| 11 | CEVA 侧是**另一套栈**：`hm_d_ddr` = CDNN 运行时（Proposal/DetectionOutput/ROIPooling 层）+ `hudet` 工程；3 MB `hm_c_ddr` = 无字符串的高熵权重；`hr_*` = CEVA-XM6 程序/数据 | ◆ 字符串/RTTI | §9 |

**一句话**：7 个 VPMN 是同一套轻量检测骨架的 7 份专家权重，差异在类别数与 4th 的一个 Concat；真正没解的是权重码流和 head 内部逐层通道，不是"它是什么"。

---

## 1. 七个模型的档案

### 1.1 头部直读（◆）

头部字段偏移见报告 167 §2.2；下表全部由 `0x00C–0x1A0` 直接读出。

| 模型 | network_name | layer/op | 输入 | 输出 `[N,1680]` | 类别 C | scale | zerop | fixed | LCD off | LCD size | coef 块 | coef 字节 | pool |
|---|---|---:|---|---|---:|---:|---:|---:|---|---:|---:|---:|---:|
| 1st | `nanodetanimal4class_uint8_NCHW` | 169/510 | 320×256 Y + 320×128 UV | 9 | **4** | 0.01830424 | 80 | −58 | 0x039F00 | 1,103,488 | **123** | 1,041,728 | 677,376 |
| 2nd | `nanodethuman2classprecision_uint8_NCHW` | 169/501 | 同上 | 7 | **2** | 0.02270895 | 125 | 32 | 0x038D00 | 1,102,400 | 122 | 1,041,216 | 677,376 |
| 3rd | `nanodetABeye_uint8_NCHW` | 169/501 | 同上 | 7 | **2** | 0.02524720 | 63 | 57 | 0x038D00 | 1,103,936 | 122 | 1,042,560 | 677,376 |
| 4th | `nanodettrain_uint8_NCHW` | **168/489** | 同上 | **8** | **3** | 0.02193846 | 73 | 73 | 0x037800 | 1,102,656 | 122 | 1,042,048 | **815,488** |
| 5th | `nanodettrain_uint8_NCHW` | 169/501 | 同上 | 7 | 2 | 0.01801782 | 79 | 30 | 0x038D00 | 1,102,400 | 122 | 1,041,216 | 677,376 |
| 6th | `nanodettrain_uint8_NCHW` | 169/501 | 同上 | 7 | 2 | 0.01828997 | 88 | −37 | 0x038D00 | 1,102,912 | 122 | 1,041,728 | 677,376 |
| 7th | `nanodettrain_uint8_NCHW` | 169/501 | 同上 | 7 | 2 | 0.02136841 | 74 | −49 | 0x038D00 | 1,102,144 | **123** | 1,040,960 | 677,376 |
| GH7 对照 | `gh7_tracks_v2` | 165/477 | 同上 | 7 | 2 | 0.02270895 | 125 | 32 | 0x037800 | 1,096,256 | 122 | 1,036,416 | 680,960 |

> 注：coef 块数为"`64 + Σ4 plane == block_size`"判定的块；1st 含最后一块 **64 B 空块**（layer 168 无 op，属占位，见 §5.4）。7th 也多一块。GH7 的 165 层用 **ReorgLayer2** 代替 Concat/Transpose（§1.3）。

**输入**（7 个模型逐字节相同 ◆）：`input[0]` = 4 维 `[320,256,1,1]` UINT8、quant=NONE、scale=1；`input[1]` = `[320,128,1,1]`。即 NV12 的 Y + UV 两平面，第 0 层 `pre_process_nv12_copy_U8toU8` 做重排。

**输出量化**（◆）：`quan_format=2`（AFFINE_ASYMMETRIC），`real=(q−zerop)×scale`。

| 模型 | q=0 | q=255 | 动态范围 |
|---|---:|---:|---|
| 1st | −1.464 | 3.203 | 4.67 |
| 2nd | −2.839 | 2.952 | 5.79 |
| 3rd | −1.591 | 4.850 | 6.44 |
| 4th | −1.602 | 3.993 | 5.59 |
| 5th | −1.423 | 3.172 | 4.60 |
| 6th | −1.609 | 3.055 | 4.66 |
| 7th | −1.581 | 3.868 | 5.45 |

（输出是 obj/box/cls 混合张量，单个 scale/zerop 是整张量的仿射参数；逐层/逐支路量化在 NN 命令的 4 个变化字节里，见报告 167 §4.5。）

### 1.2 类别语义（◇，附候选）

| 模型 | C | 语义（结论） | 依据 | 竞争候选 |
|---|---:|---|---|---|
| 1st | 4 | **Animal 动物**：4 类 | 名字 `animal4class`；菜单 Animal 项 | 4 类具体是什么（dog/cat/bird/other？）○ |
| 2nd | 2 | **Human 人**：2 类 | 名字 `human2classprecision`；菜单 Human | 人/脸 vs 人/头 vs 全身/上半身 ○ |
| 3rd | 2 | **Eye/Face 眼/脸**：2 类 | 名字 `ABeye`；并行成果 `data/model_lineage.csv` 与 `01-pipeline:263` 均判为"眼/脸"；app 侧 `PFID_GetEyePosition` 返回 left/right | (a) **眼 + 脸**（与并行结论一致，主候选）；(b) 左眼/右眼；(c) 睁眼/闭眼 |
| 4th | 3 | **Car 车 3 类**（旧名 carglass） | `data/model_lineage.csv`：整车 + 主要部位 + 第三部位；V2.1.5 carglass→V2.2.5 train | 整车/主部件/玻璃（继承 carglass）或 整车/主部件/第三部位 |
| 5th | 2 | **Motorcycle 摩托 2 类**（旧名 bikenega1000） | `model_lineage.csv`：整车 + 头盔 | 整车/头盔 vs 整车/人 |
| 6th | 2 | **Train 火车 2 类** | `model_lineage.csv`：首节车厢 + 主要部位 | 首车/车厢 |
| 7th | 2 | **Airplane 飞机 2 类** | `model_lineage.csv`：机身 + 机头 | 机身/机鼻 |

> `ABeye` 的 "AB" 在本项目里没有直接展开。**主候选是"眼 + 脸"两类**（与 `model_lineage.csv`/`01-pipeline:263` 一致：ABeye 在 320×256 上出眼/脸粗框，PFID 再做二级眼位）；**备选是"左眼/右眼"**（app 侧 `PFID_GetEyePosition` 正好返回 left/right，调试标签 `EYE_B`/`EYE_P` 成对）。两者都保持 ◇；若要 ◆，需找到 app 里 "AB" 的展开串，或把 2 类的 class id 与 GetEyePosition 的 left/right 对齐。

### 1.3 GH7 对照样本（◆）

`GH7_AI.NB` 与 S5M2X 2nd 的**输出契约逐字段相同**（`[7,1680]`、scale=0.022708952、zerop=125、fixed=32），但层数 165、op 477、用 ReorgLayer2。它的 122 个 coeff 块中 **77/122 与 1st 尺寸逐块相同**，说明：

1. 同一形状族的模型，系数块尺寸**主要由形状决定**（§10）；
2. GH7 是**同代不同机型/不同 neck**的样本，可作为"同架构不同权重"的第三个对照（另外两个是 1st↔4th、2nd↔5th）。

---

## 2. 模型谱系：V2.2 的 5→7

### 2.1 版本演化（◆，来自 `443-data/00-base/master_rows.csv`）

| 版本节点 | 证据 ID | 事实 |
|---|---|---|
| V2.2 之前 | VDSEM-0051 | 只有 **5 件**：1st=animal4class、2nd=human2classprecision、3rd=ABeye、4th=**carglass**、5th=**bikenega1000** |
| V2.2 | VDSEM-0051/0063 | 4th 换 `nanodettrain`：**与 carglass 同拓扑重训**（168 层/489 op 不变，pool 677,376→815,488；字节差 1,053,230 B）；5th 换 `nanodettrain`：**真拓扑变化**（168/489→169/501，字节差 1,134,074 B）；新增 6th/7th（各 169/501，1,441,792 B）→ **5→7 件**；同版本菜单 +25 项、app +106 串（飞机/火车/汽车部件） |
| V2.2 起 | VDSEM-0093 | 4th–7th 冻结；1st–3rd 在 13 个版本中**逐字节相同** |

### 2.2 为什么是 4 个 `nanodettrain`（◇）

菜单主体类别只有 6 项：Human / Animal / Car / Motorcycle / Train / Airplane；Parts 子项里出现 **Helmet Priority（头盔）**、**First Car（首车）**、**Airframe / Nose Priority（机身/机鼻）**。把 6 类与 7 个网络对齐，唯一不需要"多出一个网络"的解释是：

> **7 个网络 = 1 个 Animal + 1 个 Human + 1 个 Eye + 4 个载具专家（Car / Motorcycle / Train / Airplane）**；
> `nanodettrain` 是这 4 个载具专家的**共同工程名/训练代码名**，不是"火车专用"。

这也解释了 V2.2 的槽位继承：

- 4th 原是 **carglass**（车窗/汽车玻璃）→ 换成 Car 专家（保留在 4 号槽）；**168/489 拓扑原样保留，只重训权重 + 改 pool**；
- 5th 原是 **bikenega1000**（bike + 1000 负样本）→ 换成 Motorcycle 专家（保留在 5 号槽）；**这一件才是真拓扑变化：168/489→169/501**；
- 6th/7th 是新增槽，给 Train / Airplane。

`carglass` 的字面语义 = **汽车玻璃检测**（"car glass"），`bikenega1000` = **摩托车检测、1000 个负样本**（"bike negative 1000"）。两者是 V2.2 前的**载具/部件专用模型**，与"主体 6 类"中的 Car/Motorcycle 对应——这条把"槽位继承"钉死。◇

> **与并行成果对齐**：`data/model_lineage.csv`（本交付包 00/01 线）给出同一结论并补了细节——4th=**车(3类)**（整车+主要部位+第三部位）、5th=**摩托(2类)**（整车+头盔）、6th=**火车(2类)**（首节车厢+主要部位）、7th=**飞机(2类)**（机身+机头）；并记录旧 4th carglass = 168层/489op/pool 677,376、旧 5th bikenega1000 = 168层/489op。两条独立路径（本报告从 N 值+槽位历史，00/01 线从版本差分）得到同一张表，置信度由 ◇ 升为 **◇（强）**。

### 2.3 为什么 4th 是 3 类、为什么它比 1st 少一个 Concat（◇/◆）

- **3 类**（N=8）：载具里只有它 3 类。`model_lineage.csv` 判为 **Car（整车 + 主要部位 + 第三部位）**；旧名 carglass 也指向"车"。第三类最可能是**玻璃/车窗**（carglass 的遗产），也可能是"主要部位"之外的一个车部件。菜单 Parts 的 Car 项只有 Entire/Main Part 两个，第三个类名目前没有界面串可对。**Car 为主候选（◇），Airplane（整机+机身+机鼻）为备选（○）**。
- **相对 1st 少一个 Concat**（◆，见 §6）：4th 只是少了 layer 101 的 2 输入 Concat，其余 67 层完全一样。**这不是"换 head"**：168/489 这个拓扑在 V2.1 的 carglass 上就已经是 168/489（同层数/同 op 数），V2.2 只是**同拓扑重训**（pool 677,376→815,488 是编译工作区变化）。真正发生拓扑变化的是 **5th**（bikenega1000 168/489 → train 169/501）。

> 结论：**4th 相对 1st 只差 1 个节点，且这个 168 层拓扑是 carglass 时代就有的**；把它说成"另一套 head/另一代架构"是错的。V2.2 里真正改拓扑的是 5th。

---

## 3. 模型索引 ↔ 菜单 ↔ 模式

### 3.1 反汇编（◆）

`compress_pr` 文件偏移 **0x7004E8–0x700B5C**（`human_detect_middle.c`，日志串 `%s %05u IAN_ObjectDetector_NetworkSel %u` @0x1D62350）：

```
7004e8: ldrh w1, [x0, #0xa24]     ; mode
7004ec: cmp  w1, #3
7004f0: b.eq 7008c4              ; mode 3 -> w0=2
...
700500: cmp  w1, #5  -> 700b28   ; mode 5 -> w0=4
70050c: cmp  w1, #6  -> 700b30   ; mode 6 -> w0=5
700514: cmp  w1, #7  -> 70051c   ; mode 7 -> w0=6
700898: cmp  w1, #1  -> 700ba4   ; mode 1 -> w0=0
7008a4: b.hi 700520              ; mode 2 -> w0=1
7008c4: mov  w0, #2              ; (mode 3)
700b58: mov  w0, #3              ; (mode 4)
700ba4: mov  w0, #0              ; (mode 1)
```

即 **mode N → network N−1**（N=1..7）。网络号随后被写进 `[sp,#0xa0]` 并打印为 `IAN_ObjectDetector_NetworkSel`。另有一个**次级选择器** `[x22,#0x68]`，只在 mode=0（非法/缺省）时生效，可落到 0..6。

### 3.2 映射表（◇，锚点 ◆）

| 菜单类别 | Parts 子项 | mode | 网络号 | 文件 | 语义 | 置信 |
|---|---|---:|---:|---|---|---|
| **Animal** | Eye/Face/Body | 1 | 0 | `50_..._1st` | 动物 4 类 | ◇（mode 1 锚点 ◆，语义由名字） |
| **Human** | Eye/Face/Body | 2 | 1 | `51_..._2nd` | 人 2 类 | ◇（mode 2→net1 ◆，net1 名字 human） |
| （Eye，内部） | — | 3 | 2 | `52_..._3rd` | 眼 2 类，Human+Eye 时辅助 | ◇ |
| **Car** | Entire/Main Part | 4 | 3 | `53_..._4th` | 载具 3 类（继承 carglass 槽） | ◇ |
| **Motorcycle** | Helmet Priority | 5 | 4 | `54_..._5th` | 载具 2 类（继承 bikenega 槽） | ◇ |
| **Train** | First Car | 6 | 5 | `55_..._6th` | 载具 2 类 | ◇ |
| **Airplane** | Airframe / Nose | 7 | 6 | `56_..._7th` | 载具 2 类 | ◇ |

> **交叉印证**：`01-pipeline:485` 独立列出 `1→animal4class、2→human2class、3→ABeye、4→train3class、5/6/7→train2class`，与本表逐项吻合；`data/model_lineage.csv` 的 role 列给出 4th=车/5th=摩托/6th=火车/7th=飞机。两条证据链（反汇编 mode→net + 版本差分/模型名）在 7 个槽位上完全一致。
>
> 为什么把 Eye 插在 3：如果 4 个 `nanodettrain` 依次是 Car/Motorcycle/Train/Airplane，那么 mode 1=Animal、2=Human 之后正好是 3=Eye、4=Car……与 4/5 号槽的 carglass/bikenega 历史**四重自洽**。这是本报告最强的"语义推断链"。

**可证伪点**：若能在 app 里找到 subject 菜单值到 mode 的直接赋值（0x1D6xxxx 一类的属性 ID 表），或 PTP 读 `Subject` 时观察到 mode=1 出现在 Animal 档，则升级为 ◆；若观察到 mode 顺序是 Human=1/Animal=2，则整表整体平移，需重排。

---

## 4. 图结构

### 4.1 169 个节点（1st，◆）

| 层类型 | 数量 | 作用 |
|---|---:|---|
| `ConvolutionReluPoolingLayer2` | **123** | 真正的卷积层（Conv+ReLU 融合） |
| `TensorTranspose` | 17 | NCHW↔NHWC / channel shuffle 前的布局变换 |
| `ConcatLayer` | 16 | 通道拼接（15 个 2 输入 + 1 个 3 输入） |
| `ActivationLayer` | 6 | 检测头激活（sigmoid 候选，◇） |
| `TensorCopy` | 3 | 分支拷贝（20/63/86） |
| `TensorScale` | 2 | 逐元素缩放（92/100） |
| `Max Pooling` | 1 | stem 后 3×3 s2 |
| `pre_process_nv12_copy_U8toU8` | 1 | NV12→U8 预处理 |

op 表 510 条：type1（SH）3、type2（NN）194、type3（TP）312、哨兵 1。

### 4.2 卷积分组 = backbone + neck + head（◆ 分组，◇ 归属）

按层序把 123 个 Conv 按"Concat/Transpose/Activation"切开：

| 段 | 层号 | Conv 数 | 解释 |
|---|---|---:|---|
| stem | 1 | 1 | 3→24 k3 s2（320×256→160×128） |
| stem pool | 2 | – | MaxPool 3×3 s2（→80×64） |
| stage2 ds | 3–7 | **5** | 见 §5.2 异常 |
| stage2 basic ×3 | 10–12, 15–17, 21–23 | 9 | 每块 1×1 / DW3×3 / 1×1 |
| stage3 ds | 25–30 | 6 | 116→232，8 倍下采样到 20×16 |
| stage3 basic ×7 | 33–35, 38–40, 43–45, 48–50, 53–55, 58–60, 64–66 | 21 | 116 通道 |
| stage4 ds | 68–73 | 6 | 232→464，到 10×8 |
| stage4 basic ×3 | 76–78, 81–83, 87–89 | 9 | 232 通道 |
| conv5 | 91 | 1 | 464→96（FPN 通道） |
| SPP | 94–99 | 6 | 1×1 / 1×1 / 5×5 DW / 1×1 / 1×1 / 1×1 |
| P5 塔 | 102–114 | 13 | 10×8 |
| P5 输出 | 116–120 | 5 | 10×8 |
| P4 塔 | 122–136 | 15 | 20×16 |
| P4 输出 | 138–142 | 5 | 20×16 |
| P3 塔 | 144–157 | 14 | 40×32 |
| P3 输出 | 159–164 | 6 | 40×32 |
| 输出 | 166/167/168 | 0 | 3 输入 Concat → Transpose → 无 op 的占位 Conv |

**关键结构性事实**：
- 4 个 stage 的 downsample/basic 模式 = ShuffleNetV2 的 **[4,8,4]** 重复（stage2 4 块、stage3 8 块、stage4 4 块）——这是把 backbone 认定为 ShuffleNetV2 1.0x 的**结构级**证据（◆ 计数）。
- 16 个 Concat 中，前 14 个在 backbone（channel split/shuffle），1 个在 SPP 后（2 输入），**最后 1 个是 3 输入的 FPN 合并**（◆ 层 166 count=3）。
- 3 个 `TensorCopy`（20/63/86）正好是 stage2/3/4 的**分支输出副本**，对应 FPN 的三条横向连接（◇）。

### 4.3 每层的 kernel 从 NN 命令直读（◆）

每个 Conv 对应第一条 NN 命令的第一个 u32（`nn_op_data_table + idx*128`），低字节编码卷积核：

| w0 低字节 | k | 出现位置 |
|---|---|---|
| 0x04 | **1×1** | 绝大多数 |
| 0x0C | **3×3**（depthwise） | 每块中间层、SPP、head 少数 |
| 0x14 | **5×5**（depthwise） | SPP / head 少数 |
| 0x08 | 3×3（stride 2 的 stem 特例） | 仅 layer 1 |

> 这条把"123 个 Conv 的 k 序列"变成了逐层事实，已写入 `data/layer_shapes_1st.csv` 的 `k_obs` 列（123/123 有值）。

w0 的 bits12–15 还随 stage 单调：stage2=0、stage3=1、stage4=3、head=1、末层=0，对应 `floor(输入通道/64)`（24/116/232/96/32）——这是**通道宽度 24/116/232/464** 的旁证（◇）。

---

## 5. 架构还原

### 5.1 backbone（◇，结构 ◆）

**ShuffleNetV2 1.0x 主干**（NanoDet 系同款主干；头不是 NanoDet 头，见勘误/§8），320×256 输入：

| stage | 输出分辨率 | 输出通道 | mid | 块数 | 说明 |
|---|---|---|---:|---:|---|
| stem | 160×128 | 24 | – | 1 | 3→24 k3 s2 |
| pool | 80×64 | 24 | – | – | MaxPool 3×3 s2 |
| stage2 | 40×32 | 116 | 58 | 4 | 1 ds + 3 basic |
| stage3 | 20×16 | 232 | 116 | 8 | 1 ds + 7 basic |
| stage4 | 10×8 | 464 | 232 | 4 | 1 ds + 3 basic |
| conv5 | 10×8 | 96 | – | 1 | 464→96 1×1 |

- basic block：`split → 1×1(mid) → DW3×3(mid) → 1×1(mid)`，与 identity 做 Concat；
- downsample：两个分支各 `1×1 → DW3×3(s2) → 1×1`，Concat；
- 每块后的 `TensorTranspose` 就是 **channel shuffle** 的实现（◇）。
- **层序与公开前向序不完全一致**：downsample 的逐层 k 序列实测是 **1,1,3,1,3,1**（stage3 的 25–30、stage4 的 68–73），而 PyTorch ShuffleNetV2 的 down 块是 `b1(1,3,1)` 后接 `b2(1,3,1)` = 1,3,1,1,3,1。k 的**多重集**一致（{1,1,1,1,3,3}），只是两个分支的 1×1 被排到了一起 → **导出/调度器重排了层序**。因此逐层 Cin/Cout 的角色分配（哪一层属于 b1/b2）只能算 ◇，只有 k 和块数是 ◆。

### 5.2 stage2 的 5-Conv 异常（◆ 事实，◇ 解释）

标准 ShuffleNetV2 的 stage2 downsample 应有 **6** 个 Conv，实测只有 **5**（层 3–7），k 序列 = **1,3,1,3,1**。最自洽的映射：

```
L3  1x1  24→58      (branch1)
L4  DW3x3 58  s2
L5  1x1  58→58
L6  DW3x3 24  s2    (branch2 直接吃 stem 的 24 通道，省掉 1x1)
L7  1x1  24→58
L8  Concat(58+58) → 116
```

即 **branch2 的第一个 1×1 被省掉**（DW 直接作用在 24 通道 stem 输出上）。这解释了 5 个 Conv、k 序列 1-3-1-3-1、以及 L6 的 plane 尺寸比 L3/L5 小。◇（若实际是"branch1 少一个 1×1"也能凑 5 个，但 k 序列会把 3×3 放错位置。）

> **注意**：如果硬按"1 B/权重"读尺寸，L3 的 2816 B 更接近 `24×116=2784` 而不是 `24×58=1392`。也就是说**尺寸证据本身不足以区分 24→58 与 24→116**；本节的映射是由 **k 序列（1-3-1-3-1）+ ShuffleNetV2 的 [4,8,4] 块结构** 定的，尺寸只作为弱约束。这也再次说明 §10 的码流未解会限制形状精度。

### 5.3 SPP / neck / head（◇）

- **SPP（94–99）**：`1×1 → 1×1 → 5×5 DW → 1×1 → 1×1 → 1×1`，96 通道、10×8；层 92/100 的 `TensorScale` 是 scale/反量化，101 的 2 输入 Concat 是 SPP 汇合。
- **FPN/head（102–164）**：3 个尺度 × (特征塔 + 输出头)：
  - P5：13 Conv 塔 + 5 Conv 头（10×8）
  - P4：15 Conv 塔 + 5 Conv 头（20×16）
  - P3：14 Conv 塔 + 6 Conv 头（40×32）
  - 塔内以 1×1 为主，夹 DW3×3/5×5（k 从 NN 命令直读，见 CSV）
  - 每个头段末尾接 `ActivationLayer`（§7.4）
- **输出汇聚（166–168）**：3 输入 Concat 把 3 个尺度的 `[9,H,W]` 拼成 `[9,1680]`；168 号 Conv **无任何 op**（`nops=0`），是编译器留下的占位节点，其 coefficient 块是 64 B 空块（◆）。

### 5.4 逐层表

`data/layer_shapes_1st.csv`（169 行）：

- `k_obs`：◆（NN 命令直读）
- `plane0..3 / block_bytes / coef_block`：◆（LCD 直读）
- `Cin/Cout/H/W/params/macs`：◇（ShuffleNetV2 1.0x + 96 通道 head 假设；`confidence` 列逐行标注）
- `confidence`：backbone 行 = "◆结构/◇通道"；末层 168 = ○

**head 的通道是最大不确定项**：1×1 头的 coefficient 块总字节（9728–10240）与 `96×96=9216` 只差 6–11%，支持"96 通道"；但 3×3/5×5 头块的字节数比"96 通道 depthwise"大 3–4 倍，说明 head 里的 3×3 可能不是纯 depthwise（或码流含额外元数据）——这一项保持 ○，见 §10。

### 5.5 参数量 / MACs（◇，±20–25%）

按 §5.1–5.3 的形状假设，逐层 `params = k²·Cin·Cout`（depthwise 用 `k²·C`），`MACs = params × H_out × W_out`：

| 段 | Conv 数 | 参数 | 占比 | MACs | 占比 |
|---|---:|---:|---:|---:|---:|
| stem | 1 | 648 | 0.1% | 13.27 M | 3.5% |
| stage2（40×32） | 14 | 28,636 | 2.3% | 42.00 M | 11.0% |
| stage3（20×16） | 27 | 251,604 | 19.9% | 80.51 M | 21.1% |
| stage4（10×8） | 15 | **548,680** | **43.4%** | 43.89 M | 11.5% |
| SPP/neck | 7 | 93,024 | 7.4% | 7.44 M | 2.0% |
| P5 头 | 18 | 107,664 | 8.5% | 8.61 M | 2.3% |
| P4 头 | 20 | 119,280 | 9.4% | 38.17 M | 10.0% |
| P3 头 | 20 | 114,672 | 9.1% | **146.78 M** | **38.6%** |
| **合计** | **122** | **1,264,208** | 100% | **380.68 M** | 100% |

> 合计 122 = 123 个 Conv 中**有系数块的 122 个**；第 123 个（layer 168）是无 op 的占位，不计参数。

- **参数量 ≈ 1.264 M**（1st）；其余 6 个同架构，按 coef 字节比例折算差异 <0.1%。
- **MACs ≈ 0.381 G**，即 **0.76 GFLOPs**（1 MAC=2 FLOPs）。
- 与系数区 **1,041,728 B** 相比：**0.824 B/参数**。这落在"int8 权重 + 少量逐通道元数据/压缩"的合理区间，是形状假设的**独立交叉验证**（◇）。
- **误差来源**（±20–25%）：
  1. head 3×3/5×5 是否 depthwise（影响 ±8%）；
  2. head 末层通道（96→48→9 的收缩点）位置（±5%）；
  3. stage2 的 5-Conv 映射（±2%）；
  4. MACs 对 head 的分辨率归属（P3 40×32 占 38.6%，若把某段归到 P4/P5，总量可动 ±10%）；
  5. 系数码流不是严格 1 B/权重（§10），参数量真值可能比形状假设低 10–20%。

> 与公开 NanoDet-Plus-m（1.2 M 参数、320 输入约 1.0–1.3 GFLOPs）相比：**参数量几乎一致**（说明主干/颈部同源），FLOPs 偏低（3 个尺度 + 320×256 少 20% 像素；且头无 DFL/无 32 通道回归）。但**头不是同一个家族**（见勘误/§8），所以这个对比只证明「主干体量同源」，不证明「头同源」。◇

### 5.6 与 1.04 MB 系数的自洽性

| 量 | 值 | 说明 |
|---|---:|---|
| 1st coef 总字节 | 1,041,728 | LCD 内 123 块之和（◆） |
| 形状假设参数 | 1,264,208 | §5.5 |
| 比值 | 0.824 B/param | 若真值 1.0 M，比值 1.04；若真值 1.26 M，比值 0.82 |
| 24 个 10304 B 块 | 247,296 B | stage3 的 1×1（116²）与 head 的 1×1（96²）**共用同一尺寸档**——尺寸对形状不是线性映射（§10） |
| 9 个 38720 B 块 | 348,480 B | stage4 的 1×1（232²=53824，块只有 0.72×） |

> 结论：**"约 1 M 参数、1 B/权重"与"1.26 M 参数、0.82 B/权重"都在同一量级**；这也反过来说明码流不是"4 bit"或"2 B/权重"级别的压缩。

---

## 6. 4th 模型为什么不同（◆）

把 4th 与 1st 逐层对齐：

| 项 | 1st | 4th |
|---|---|---|
| layer_count | 169 | **168** |
| operation_count | 510 | **489** |
| ConcatLayer | **16** | **15** |
| 首个差异层 | L101 = **ConcatLayer(count=2, uid=268)** | L101 = **ConvolutionReluPoolingLayer2(uid=358)** |
| L102 起 | uid=358,307,267,… | 从 L101 起 uid=358,307,267,…（**同一串**） |
| 末层 | L168 uid=0xFFFFFFFF，无 op | L167 uid=0xFFFFFFFF，无 op |
| pool.size | 677,376 | **815,488** |

**验证**：4th 的 L101..L167 与 1st 的 L102..L168 **name / count / uid 三元组逐项相同**（id 只是重编号 0..167）。差异仅：

1. 少了 1st 的 L101 `ConcatLayer`（2 输入，uid 268）；
2. 因此后续 id 整体 −1；
3. pool 需求 +138,112 B（20%），说明少了 concat 后某段张量生命周期变长（◇，不影响结构结论）。

> **结论**：4th 不是"另一套 head/另一代架构"，而是**同图去掉一个 2 输入 Concat**。此前"从 layer 101 起 Concat→Conv，head 不同"的说法应更正为"少一个 Concat，其余完全相同"。补充：**这个 168/489 拓扑在 V2.1 carglass 上就已存在**，V2.2 是**同拓扑重训**（pool 677,376→815,488）；5th 才是 168/489→169/501 的真拓扑变化。3 类（N=8）本身不要求改图。

---

## 7. 输出解码

### 7.1 1680 的三尺度分配（◆）

TP 命令（`tp_op_data_table`，192 B/条）中与 head/输出相关的 4 条（编号 300/303/307/311）直接把三个尺度和最终输出写在脸上：

| TP idx | w0 | w2 | w3 | 解释 |
|---:|---:|---:|---:|---|
| 300 | 320 | **1280** | 11520 | 1280 = 40×32（stride 8） |
| 303 | 80 | **320** | 2880 | 320 = 20×16（stride 16） |
| 307 | 20 | **80** | 720 | 80 = 10×8（stride 32） |
| 311 | 1680 | **1680** | 15120 | 最终输出：1680 anchors × 9 通道 |

且每条 `w3 = w2 × 9`（11520=1280×9、2880=320×9、720=80×9、15120=1680×9），**同时证明输出通道数 N=9** 与"每尺度 9 通道"。

**所以 1680 = 1280 + 320 + 80 = 40×32 + 20×16 + 10×8**，与 320×256 输入在 stride 8/16/32 下的网格完全一致。◆

### 7.2 通道顺序（◇ 强，GH7 同契约）

N=9 = **1 + 4 + C**。按 GH7_AI.NB（与 2nd 输出契约逐字段相同）的通道语义，顺序是：

```
[ dx, dy, log(w/stride), log(h/stride), obj, cls_0..cls_{C-1} ]
   └────── 4 box ──────┘              └1┘  └──── C ────┘
```

- GH7（N=7、2 类）= `dx, dy, logw, logh, obj, cls_body, cls_head`，正好 4+1+2=7；本模型 1st 的 9 = 4+1+4。**N−5=C** 对 7 个模型全成立（9/7/7/8/7/7/7 ↔ 4/2/2/3/2/2/2）。
- `dim_count=3, dims=[N,1680,1]` 说明是 C-major（先通道后 anchor）◆。
- 顺序（box 在前、obj 在后）当前为 **◇ 强**（training 线从 GH7 同契约读出）；最终以 DSP/CDNN `DetectionOutputLayer` 的读取偏移为准（○）。
- 与 §7.1 的 N=1+4+C 不矛盾：**通道集合**是 {obj,4box,C cls}，差别只在排列；本报告采用 GH7 的排列。

### 7.3 box 编码：中心偏移 + log 尺寸（◇ 强）

- GH7_AI.NB 的通道语义是 **`dx, dy, log(w/stride), log(h/stride)`**（YOLO/YOLOX 风格），不是 ltrb 距离；
- 这与「N=9 只有 4 个 box 通道、无 DFL」相互印证：4 个通道直接回归 `(dx,dy,logw,logh)`；
- 反量化后再按 `cx=(anchor_x+dx)*stride, w=exp(logw)*stride` 还原（具体 anchor 生成方式见 §7.5 / post-processing，○）；
- **修正**：本报告早期草稿写的「ltrb（NanoDet GFL）」不成立——GFL/DFL 属公开 NanoDet 头，本模型头是另一套。◇（强）

### 7.4 sigmoid / DFL（◆/◇）

- **DFL 不存在**（◆）：DFL 的 box 分支需要 `4×(reg_max+1)`，最小 reg_max=3 也要 16 通道；N=9 装不下。故 box 是**直接 4 通道回归**。**注意**：公开 NanoDet（v0.x/v1/Plus）默认就是 `C+32+DFL`，所以「无 DFL」本身就是「这不是公开 NanoDet 头」的直接证据。
- **sigmoid**（◇）：6 个 `ActivationLayer` 位于 3 个尺度的塔/头之后（层 115/121/137/143/158/165），位置正好是 cls/obj 输出的激活；`hm_d_ddr` 的 CDNN 运行时字符串里也有 `Sigmoid`。但 VPMN 的 ActivationLayer 状态块是 4104 B 的 `0x00070000` 重复串（◆ 内容），不像 256 项 LUT，因此**不能从状态块证明是 sigmoid**；标 ◇。
- 置信度归一化：app 侧把 u16 置信度 `conf% = conf*100/65536`（报告 133），说明模型输出的 score 被映射到 0..65535，符合 sigmoid/uint8 反量化后的概率语义。◇

### 7.5 后处理在哪（◆ 位置 / ○ 数值）

- 模型只输出 `[9,1680]` 原始张量；**阈值/NMS/框解码不在 VPMN 里**。
- ARM 侧 `human_detect_middle` 只做结果拉取/坐标变换/打包（0x700470/0x6FFC50），**没有 confidence 门限比较**（报告 133 ◆）。
- 门限/NMS 在 CEVA CDNN 的 `DetectionOutputLayer`（`hm_d_ddr` 字符串）里，具体数值 ○。

---

## 8. 与公开 NanoDet-Plus 的对照（主干同源，头不同源）

### 8.1 先纠正一个容易写错的口径（◇ 强）

**`1+4+C` 不是任何公开 NanoDet 版本的默认头。** 实测（training 线交叉核对）：

| 版本 | 公开默认头 | 输出通道 |
|---|---|---|
| NanoDet v0.x / v1（legacy 配置） | NanoDetHead + QFL/DFL，`reg_max=7` | `C + 4×8 = C+32`，**无 obj** |
| NanoDet-Plus | 同族 GFL 头 + LAD/AGM 蒸馏 | `C + 32`，**无 obj** |
| **本相机** | 单张量、obj/box/cls 同表 | **`1 + 4 + C`** |
| 最接近的公开头 | **YOLOX 解耦头** | `obj + 4 + C`（框为 `dx,dy,log(w/stride),log(h/stride)`） |

所以正确写法是：**ShuffleNetV2 1.0x 主干 + PAN 颈部 + YOLOX 风格 `1+4+C` 头的定制混合体**。NanoDet 只提供了主干/颈部/训练框架的血统；头、损失、解码是另一套（最可能 BCE(obj)+BCE(cls)+IoU+SimOTA，见 475）。GH7 的 `[7,1680]` 自定义 NBG 把这一通道语义写死，正好坐实。

### 8.2 结构对照

| 项 | 公开 NanoDet-Plus-m | 本模型（S5M2X 1st） | 判定 |
|---|---|---|---|
| backbone | ShuffleNetV2 1.0x（24/116/232/464，[4,8,4]） | 同结构、同 stage 数 | ◆ 结构 / ◇ 通道 |
| 输入 | 320×320（m_320） | **320×256** | ◆ |
| 检测尺度 | 默认 4 级（8/16/32/64） | **3 级（8/16/32）**，无 stride-64 | ◆（1680 分解） |
| 头/输出 | `C+4×(reg_max+1)`（=C+32）+ **DFL**，cls/reg 分离 | **单张量 `[N,1680]`，`[4box,1obj,C cls]`，无 DFL**（YOLOX 风格解耦头） | ◆（N 值）/◇（顺序，GH7） |
| 参数量 | 1.2 M（80 类） | **1.26 M（4 类）** | ◇ ±20% |
| FLOPs | 1.0–1.3 G @320 | **0.76 G @320×256** | ◇ |
| 层数 | 依实现 | 169 节点 / 123 Conv | ◆ |
| 蒸馏 | 官方有 NanoDet-Plus 蒸馏版 | 本模型名字无 distill 标记；4 个 train 变体更像"专家模型"而非蒸馏 | ○ |

**相同点**：ShuffleNetV2 1.0x 主干、PAN 颈部、320 级输入、~1 M 参数、uint8 量化；训练框架/数据管线大概率沿用 NanoDet 系。
**差异点**：① 只有 3 个尺度（砍掉 stride-64）；② **头是 YOLOX 风格 1+4+C 解耦头、无 DFL**，不是公开 NanoDet 的 `C+32+DFL` GFL 头；③ box 是 `(dx,dy,logw,logh)` 而非 ltrb；④ 6 个 ActivationLayer = 3 尺度 × 2 支路的激活点，最终拼成一张量；⑤ 7 个模型是**同一骨架的 7 份专家权重**，不是一份 80 类大模型。

---

## 9. CEVA CDNN 件解剖

### 9.1 组件清单（◆ 文件/尺寸，◇ 角色）

| 文件 | 大小 | 熵 | 字符串 | 判定 |
|---|---:|---:|---:|---|
| `34_hm_c_ddr.bin` | 3,145,728 | **6.40** | 0 条有效（878 条 ≥6 字符伪串） | CDNN **权重/网络数据**（高熵、无代码特征） |
| `35_hm_d_ddr.bin` | 1,048,576 | 0.98 | **566 条** | **CDNN 运行时库**（C++ RTTI/错误串/层类名），文件内**两份拷贝**（0x0 与 0x6A3C 各一份 `proposal0`） |
| `36_hr_c_prog.bin` | 65,536 | 6.14 | 14 条 | CEVA-XM6 程序/常量（"hr" 模块） |
| `37_hr_d_prog.bin` | 524,288 | **0.18** | 17 条 | CEVA-XM6 程序镜像（大量 0；含 `CEVA-CSL/.../mss.c`） |
| `38_hr_c_ddr.bin` | 524,288 | 5.12 | 83 条 | CEVA 数据 |

### 9.2 字符串证据（◆，详见 `data/cdnn_strings.csv`）

`35_hm_d_ddr.bin` 里能直接读到：

- `C:/Users/4034139/Desktop/MC891_100/trunk/hudet/src/detect.c` —— **工程名 MC891_100**（S1R 的工程代号）+ **hudet**（human detection 的缩写）；
- `CDNNManager / CDNNNetwork / CDNNSubNetwork / CDNNLayer / CDNNTarget / CDNNDevice / CDNNXM4Device`；
- 层类型：`CNNHAConvLayer / NormLayer / FullyConnectedLayer / ConcatLayer / EltwiseLayer / **ProposalLayer** / **PriorBoxLayer** / **DetectionOutputLayer** / **ROIPoolingLayer** / PoolLayer / ConvLayer / UpsampleLayer / SliceLayer`；
- kernel 类：`XM4InputKernel / XM4ConvKernel / XM4DetectionOutputKernel / XM4ProposalKernel / XM4ROIPoolingKernel / XM4PriorBoxKernel`；
- 调试打印字段：`Layer Name / Input Dimension X,Y / Num. of input channels maps / Kernel Dimension / Padding / Stride / Groups / Pooling Mode / Activation Mode (Sigmoid...) / Number Of MACs Per Layer`。

**判定**：CEVA 侧是一个**两阶段/带 proposal 的检测网络**（Proposal + PriorBox + ROI + DetectionOutput），不是纯分类；`hudet` + `MC891_100` 指向"人/脸检测"。◆

### 9.3 3 MB 权重能不能估层数/输入尺寸（○）

- `34_hm_c_ddr` 无任何可读的层名/张量名/尺寸；CDNN 的网络定义（层表/形状）不在字符串区，需要在 CEVA 工具链的 CDNN 序列化格式里解析，或用 XM4 仿真器加载。
- 只能给**量级**：3 MB / 1 B ≈ 3 M 权重（若 int8），是 VPMN（~1 M）的 **3 倍**；若含 int16/BN 参数则 1.5 M 级。属于"640×480 级人脸/人检测器"的合理规模。**层数/输入尺寸：不可读，需 CEVA 工具链。○**
- `36/37/38` 是 `hr` 模块的 XM6 程序/数据，`37` 的 0.18 熵 + CSL 路径说明它是**代码镜像**而非权重。

### 9.4 与 7 个 VPMN 的分工（◇）

| 层 | 引擎 | 模型/数据 | 分辨率 | 任务 | 证据 |
|---|---|---|---|---|---|
| 主体检测 | **VeriSilicon NPU**（compress_pr / VIPLite） | 7× VPMN（本报告） | 320×256 | 动物/人/眼/4 载具的**框+类** | ◆ VPMN 只在 compress_pr 里被解析（167） |
| 人脸/眼位精修 | **CEVA-XM6 DSP**（CDNN） | `hm_d_ddr` + `hm_c_ddr`，`hudet` | 未读（640×480 级，○） | 人脸/瞳孔/眼位，供 `PFID_GetFacePosition/GetEyePosition` | ◆ 字符串；◇ 任务 |
| 其他 CEVA 视觉 | CEVA-XM6 | `hr_*` | – | 未定（hr = ?） | ○ |

**注意**：`PFID_*` API 在 ARM app 里（`ian_pupil_and_user_detection_debug.c`、`EYE_B/EYE_P`）。并行成果 `01-pipeline:263/308-310` 的结论是：**3rd VPMN（ABeye）只在 320×256 上出"眼/脸"粗框**，真正的二级眼位由 **PFID（Y8+ROI）→ CEVA-XM6/CDNN** 完成；即 ABeye 与 PFID 是"粗检测/精定位"两级，不是同一个模型。本报告采纳该分工（◇），但"PFID 是否 100% 由 CEVA 跑"仍未排他证明（○ 升级点）。**不要把"VPMN 的 7 个模型"和"CEVA CDNN"混成一个栈**——它们是两套运行时。

---

## 10. 权重编码攻坚（时间盒 ~90 min，未解）

### 10.1 做过的四类检验

**H1：定长 int8、4 路输出切分** `plane = align64(Cin·(Cout/4)·k²)`

- 对 123 块逐块枚举 `k∈{1,3,5}`、`Cin,Cout∈{3,4,8,…,464}`。
- 结果：**不可识别**。因为 4×plane 总是 64 的倍数，任意一个 4p 都能被大量 (Cin,Cout) 精确分解。例：
  - block 1（p=512，W4=2048）：`(4,512)(8,256)(16,128)(32,64)(64,32)(128,16)` 全部 0% 误差；
  - block 16（p=2560，W4=10240）：`(32,320)(40,256)(64,160)(80,128)(128,80)(160,64)` 全部 0%；
  - block 44（p=9664，W4=38656）：k=5 时 `(8,192)(16,96)(24,64)(32,48)` 全部 0.7%。
- **用结构先验排除**：block 2 对应 L3（NN 命令 k=1），`24×116=2784` 落在 2816 的 64 B 对齐区间内 ✓；但同一 block 的 `8×352 / 16×176 / 32×88` 也同样自洽 → 单靠尺寸**无法**定 (Cin,Cout)。

**H2：跨模型差分（同架构、不同权重）**

- 1st↔2nd：122 块中 **104 块尺寸完全相同**，18 块差 **64 B 的整数倍**（最大 ±512 B）；
- 2nd↔5th（op/patch 表逐字节相同）：**110/122 相同**，12 块差 64 B 整数倍；
- 5th↔6th：108/122 相同。
- **结论**：码流 **不是纯定长**（否则同形状必同尺寸），但也**不是强压缩**（85–90% 的块尺寸不变）。变化集中在少数块，且总是 64 B 的整数倍 → **按 64 B 分配的、数据相关的尾部/元数据**（例如整组通道为零时裁掉、或逐通道 scale 表长度随内容变）。◆

**H3：字节统计 / 节律**

- 对最大块 44（9664×4）与中等块 16/50/85 做：
  - 熵：5.7–6.1 bit/B，均值 105–137，零值 2–10%；
  - **mod 8 / mod 10 / mod 16 的逐位置熵与零率几乎均匀**（mod10 各位置熵 5.61–6.18，零率 0.01–0.06）→ **不存在"8+2/6+4 记录头"的固定位置**；
  - 自相关：lag=1 0.45、lag=2 0.28、**lag=10 0.38、lag=20 0.36**（1st 报告也看到 lag=10/20 峰），但 lag=10 的峰**不伴随位置依赖的统计差**，更像**布局步长**（例如 10 字节 = 某种 2×5 交错）而非"8 权重+2 scale"；
  - 高/低 nibble 分布都接近同一分布 → **不是 4-bit 打包**（4-bit 打包会让两个 nibble 近似独立、且熵显著低于 6 bit/B）。
- **结论**：数据本身像**带零点的 8-bit 量化权重**（零点约 100–140，随块变），但平面切分/尾部规则不是简单的 `W/4`。◇

**H4：GH7 对照**

- GH7（`gh7_tracks_v2`，165 层，Reorg 版）与 1st：**77/122 块尺寸相同**；与 2nd 的输出契约逐字段相同。
- 说明尺寸**主要由形状决定**（同一形状族的两个机型有 2/3 的块完全对齐），进一步支持"变长只发生在少数块"的结论。◆

### 10.2 明确排除的假设

| 假设 | 判定 | 反证 |
|---|---|---|
| 定长 int8、plane=W/4 | **排除** | 同架构不同权重有 12–18 块尺寸不同（H2） |
| 定长 int8、plane=W（4 个 plane 各存一份完整权重） | **排除** | 10304 B 对应 2576 权重，与 232×232=53824 差 20 倍；且 4 个 plane 会重复 4 倍 |
| 4-bit 打包 | **排除** | nibble 熵、字节熵 5.7–6.1 不支持；尺寸也不是 W/2 |
| 16-bit 权重 | **排除** | 若 16-bit，总参数只有 ~0.5 M，与 123 层/96 通道头不匹配 |
| 8+2 记录（每 10 B 一组） | **排除** | mod10 逐位置熵/零率均匀，无 scale 位置特征 |
| 纯零游程 (RLE) | **排除** | 零值仅 2–10%，且块内无长零游程；全零 plane 是"整组裁掉"（0 B），不是 RLE |
| 纯 per-tensor 压缩 | **排除** | 多数块尺寸与 1 B/权重吻合（0.82–1.06），压缩率不可能恰好≈1 |

### 10.3 目前能说的编码器伪代码（**不完整，仅结构级**）

```text
for each Conv layer:
    W = quantize_int8(weights, per_tensor_or_per_group)   # 零点 ~100..140
    split W into 4 groups by output-channel (or input-channel) quads
    for g in 0..3:
        if group g is all-zero:  plane[g] = empty (0 B)    # 已证实（block 77/83/98...）
        else:                    plane[g] = pack(W_g)      # 未解；长度 = 64B 对齐
    header = [len(plane0..3)] (16 B) + 48 B reserved (0)
```

**缺的正是 `pack()`**：它决定了 10–15% 块的 64 B 级差异。在拿到 VIPLite 的 coefficient 解包代码之前，不能给出可复现的编码器。

### 10.4 下一步（按性价比）

1. **拿到 VIPLite / Acuity 的 aarch64 库**（公开 BSP 里有），定位 LCD coefficient 的上传/解包函数；这是唯一能"从软件侧"解开的路径。
2. **用 GH7 + S5M2X 的 7 份样本做统计拟合**：把 122 块按尺寸聚类，找出"哪些块的尺寸永远相同/哪些总在变"，把变化块与 NN 命令里的量化参数（4 个变化字节）对齐。
3. **受控扰动**（需真机/模拟器，当前不做）：同一模型只改一层权重，观察 plane 长度是否变——能直接判定"变长"是内容驱动还是对齐驱动。
4. 若只要"能跑"而不改权重：放弃 codec，改后处理/阈值（见 §11）。

---

## 11. 可替换性再评估

| 路线 | 结论 | 差什么 |
|---|---|---|
| A. 自己训练 → 编译 → 替换 | **可行，剩集成与实机验证**（本条已在 171/GH7 之后更新） | 工具链两条已通：Acuity 5.21.1 产 **NBG 0x1000E / target 0x84**（171，本地已有）；TIM-VX v1.1.42/50 `CompileToBinary()` 产 **NBG 0x10014 / target 0x84**（GH7 公开项目 + 本地 `GH7_AI.NB` 复核）。差：S5M2X 运行时接受性、1.44 MB 槽位写入、后处理/类别契约（见 476） |
| B. 同架构换权重（微调后重打包） | **比之前更近一步，但仍不可行** | 形状已能还原到"123 层 + 3 尺度 + 1+4+C"；缺 **① coefficient `pack()` 编码器 ② NN 命令里 4 B 量化位域 ③ 逐层 scale 重算**。三者缺一不可 |
| C. 不改权重，只改行为（阈值/NMS/类别映射） | **成本最低，但收益上限有限** | 阈值/NMS 的执行可能在 CEVA `DetectionOutputLayer`，但 ARM 侧有 `nms_thresh/post_nms_topn/min_size` 解析器（`0xBA3800–0xBA3964`），"解析下发"与"实际执行"未闭环；改 compress_pr/后处理参数仍是成本最低的路线 |

**新增判断**（相对报告 167）：

- "同架构换权重"现在**知道该换哪些字节、换几层、输出契约是什么**（123 层、`[N,1680]`、N=1+4+C、3 尺度），但**仍不知道权重怎么打包**；难度从"完全黑盒"降到"只差一个 codec + 量化位域"。
- 由于 4th 被证明只是"少一个 Concat"，**"同架构"的范围比想象的大**：1st/2nd/3rd/5th/6th/7th 六份可以共用一套形状表；4th 只多一个分支差异。这对"把 2 类模型换成 4 类"之类的改造是利好（图不用重画，只改输出通道和权重）。
- 但**没有校验和**意味着改错不会在加载时被拦，只会在运行期出错（NPU hang/框乱飞），风险不变。

---

## 12. 未决清单

| # | 问题 | 影响 | 下一步 |
|---|---|---|---|
| 1 | LCD coefficient 的 `pack()` 编码 | **卡死路线 B** | 拿 VIPLite 库反汇编；或多机型统计拟合 |
| 2 | NN 命令 4 B 量化参数的位域 | 不能重算 scale | 同上 |
| 3 | head 内部逐层通道（96→48→9 的收缩点） | 参数量 ±8%，形状表 ◇ | 用 NN w0 的 bits12–15 + 尺寸联合拟合 |
| 4 | 3×3/5×5 head 块为何比 depthwise 大 3–4 倍 | 可能是非 DW 或含元数据 | 解 codec 后自然回答 |
| 5 | 输出通道顺序（obj/box/cls 谁在前） | 后处理索引 | 反汇编 `DetectionOutputLayer` 的读取偏移 |
| 6 | box 解码公式/单位（当前最佳答案：`dx,dy,log(w/stride),log(h/stride)`，◇ 强，来自 GH7 同契约） | 框解码 | 反汇编 `DetectionOutputLayer` 的读取偏移；或看 app 的 `cx=(anchor+dx)*stride, w=exp(logw)*stride` |
| 7 | `ABeye` 的 "AB" 与 2 类语义 | 类别映射 | 找 app 里 AB/EYE 字符串或 PTP 实测 |
| 8 | mode 1..7 与菜单类别的硬对应 | §3 表是 ◇ | 找 subject 属性→mode 的赋值点 |
| 9 | 4 个 `nanodettrain` 的顺序（当前最佳答案：4th=Car、5th=Motorcycle、6th=Train、7th=Airplane） | 选型 | 已与 `model_lineage.csv`/01-pipeline 交叉一致（◇），只剩"界面串直接命名"这一级证据 |
| 10 | 4th 的 3 类具体是什么（整车/主要部位/第三部位；第三类疑为玻璃） | 类别语义 | 找 Car Parts 的第三项界面串，或 CEVA 的 class 映射表 |
| 11 | CEVA `hm_c_ddr` 3 MB 的层数/输入尺寸 | 分工量化 | CEVA CDNN 工具链/仿真器 |
| 12 | `hr_*` 模块是什么 | 未知 | 字符串/调用点 |
| 13 | VPMN 的 7 个模型是否全部常驻/何时切换 | 运行时行为 | 读 NetworkSel 日志（0x1D62350） |
| 14 | GH7 `gh7_tracks_v2` 的 tracks 语义 | 跨机型对照 | GH7 固件菜单/字符串 |

---

## 附录 A：复现

```powershell
# 7 模型 + GH7 解析、生成 4 张数据表
.venv/Scripts/python.exe analysis\AI识别全景\drafts\build_tables.py
.venv/Scripts/python.exe analysis\AI识别全景\drafts\build_cdnn.py

# 4th vs 1st 结构对照
.venv/Scripts/python.exe analysis\AI识别全景\drafts\_cmp.py
.venv/Scripts/python.exe analysis\AI识别全景\drafts\_cmp2.py

# 形状枚举（不可识别性演示）
.venv/Scripts/python.exe analysis\AI识别全景\drafts\_enum.py

# 系数节律/熵
.venv/Scripts/python.exe analysis\AI识别全景\drafts\_coef_stats.py
```

## 附录 B：数据表

| 文件 | 内容 | 行数 |
|---|---|---:|
| `data/model_roster.csv` | 7 模型 + GH7 档案（名字/层/op/N/量化/LCD/coef） | 8 |
| `data/layer_shapes_1st.csv` | 169 层：类型/id/uid/k/系数块/plane/Cin/Cout/params/MACs/置信度 | 169 |
| `data/params_summary.csv` | 7 模型参数量/MACs/FLOPs/系数字节/每段占比 | 7 |
| `data/cdnn_strings.csv` | CEVA 件关键字符串 + 推断 | 25 |
| `data/params_summary.json` | 关键数字的机器可读版 | – |

## 附录 C：关键偏移速查

| 对象 | 偏移/地址 | 值 |
|---|---|---|
| 网络名 | 0x00C | `nanodetanimal4class_uint8_NCHW` 等 |
| layer_count / op_count | 0x04C / 0x050 | 169/510（4th 168/489） |
| LCD 段 | 0x1A0 | `{off,size}`，1st = `{0x39F00,0x10D680}` |
| 层表 | 0x188 | 76 B/条 |
| op 表 | 0x190 | 28 B/条 |
| NN 命令 | 0x1A8 | 128 B/条；每层第一条的 u32 低字节 = k |
| TP 命令 | 0x1B0 | 192 B/条；末尾 4 条的 w2 = 1280/320/80/1680 |
| 输出描述符 | 0x2F0 | `[N,1680,1]`、scale/zerop |
| NetworkSel switch | 文件 0x7004E8 | mode N → net N−1 |
| 日志串 | 0x1D62350 | `%s %05u IAN_ObjectDetector_NetworkSel %u` |
| CDNN 运行时 | `35_hm_d_ddr` | `proposal0` @0、`hudet/src/detect.c` @0xC |
| CDNN 权重 | `34_hm_c_ddr` | 3,145,728 B、熵 6.40、无字符串 |

---

*报告 02 完。所有 ◆ 结论均可由附录 A 脚本复现；◇/○ 已逐项标注。*
