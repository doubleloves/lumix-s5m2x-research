# 05 · 模型是怎么训练出来的（配方还原）

> 报告 05 / 2026-12-08 / 只读分析
> 对象：`analysis/comps/50_hm_d_nw_1st.bin … 56_hm_d_nw_7th.bin`（7 × 1,441,792 B）
> 旁证：`analysis\AI识别全景\evidence\GH7_AI.NB`（第三方 Panasonic GH7 自定义 NBG，1,441,792 B）
> 证据分级：**◆ 固件直证**｜**◇ 家族默认/强推断**｜**○ 推测**
> 纪律：本节不改固件/相机、不上传、不写密钥/序列号/公网 IP；只写 `analysis\AI识别全景\`。

---

## 0. 结论速览（先看这 12 条）

1. **7 个模型都是 3 尺度、anchor-free、320×256 NV12、uint8 量化的轻量检测器**：169 个图节点（4th=168）、123 个融合 Conv、1680 个 anchor、输出 `[1+4+C, 1680]`。
2. **输出布局是 YOLOX 风格，不是 NanoDet-Plus 的 GFL/DFL**：`[dx, dy, log(w/stride), log(h/stride), obj, cls×C]`，箱子只有 4 个通道；NanoDet-Plus 是 `C + 4×(reg_max+1)`（C+32，无 obj）。**DFL 被输出形状直接排除。**
3. **主干是 ShuffleNetV2 1.0x（◇ 强）**：初始 Conv+MaxPool、5-Conv 降采样单元、3-Conv 残差单元、Concat+Transpose 的 channel shuffle 序列，与 ShuffleNetV2 1.0x `out_stages=[2,3,4]` 高度吻合；激活以 ReLU 为主（融合进 `ConvolutionReluPoolingLayer2`），**不是 NanoDet 默认的 LeakyReLU**。
4. **颈部是 PAN 风格（◇）**：3 层、16 个 Concat/17 个 Transpose，无 resize 层；不能确认是 GhostPAN 还是普通 PAN。
5. **头更像解耦头（◇）**：6 个 `ActivationLayer` 恰好成 3 对 `(115,121) (137,143) (158,165)`，对应 3 个尺度 × 2 个分支（每对相隔 6 层）；与 YOLOX 解耦头一致，但不是 100% 排他——"3 尺度 × 2 个共享 conv"也能给出 6 个激活，只是间距通常更短。
6. **"NanoDet-Plus-m" 这个前提不成立**：Plus 是 4 尺度（stride 8/16/32/64）、`C+32`、DFL、LeakyReLU、DSLA+AGM；相机是 3 尺度、`1+4+C`、无 DFL、ReLU。正确说法是"**NanoDet 系主干/颈部 + YOLOX 风格解耦头的定制混合体**"。
7. **训练配方只能还原到"家族级"**：输入/输出/量化/编译链有硬证据；batch、LR、augmentation、assigner、校准集**固件里没有**，只能给 NanoDet-Plus / NanoDet v1 / YOLOX 的默认值并标注推测。
8. **类别语义**：1st 动物 4 类（身体/鸟/犬科/猫科，◇）；2nd 人 2 类（身体 + 头/脸，◇）；3rd ABeye 2 类（眼/脸，○）；4th 车 3 类；5th 摩托 2 类；6th 火车 2 类；7th 飞机 2 类。**`nanodettrain` 不是"训练残留"，而是这 4 个车辆类模型的共享导出名（◇ 强）。**
9. **7 个模型的关系**：V2.1.5 是 5 件（4th=`carglass`、5th=`bikenega1000`）；V2.2.5 换成 7 件（4th 车、5th 摩托、6th 火车、7th 飞机）。1st–3rd 自 V2.0.2 起冻结（8 版），4th–7th 自 V2.2.5 起冻结（6 版）。四份 `train` 权重两两不同、量化参数 100% 不同，是 4 次独立训练/量化。
10. **量化是 PTQ、uint8、asymmetric affine、per-tensor（◇ 强）**：每个 NN op 只有 4 个字节随模型变化，说明每层一组 scale/zp，不是 per-channel；Acuity `asymmetric_affine uint8` 在 VIP 上就是 per-tensor。校准集规模未知（○）。
11. **工具链有两条已验证路径**：Acuity 5.21.1 + vcmdtools IDE5.3.2 → NBG `0x0001000E` / target 0x84（本地已有、通用）；TIM-VX v1.1.42/v1.1.50 `CompileToBinary()` → NBG `0x00010014` / target 0x84（与相机同版；GH7 项目已在松下机身上验证）。
12. **训练→ONNX→量化→NBG 全链路可复现**（ISO 结论，不是推测）；不能复现的是**松下内部数据、精确超参、逐字节相同的权重/NBG**。S5M2X 对 `0x1000E/0x10014` 的运行时接受性仍需一次受控真机实验。

---

## 1. 证据与方法

### 1.1 本节用到的证据

| 证据 | 内容 | 用途 | 级别 |
|---|---|---|---|
| 7 个 VPMN 文件 | 头部、层表、op 表、LCD、I/O 描述符、输出量化 | 架构/输出/量化直读 | ◆ |
| 报告 167 | NBG v1.14 格式、169 层/510 op、123 Conv、系数块 | 格式与层统计 | ◆ |
| 报告 171 | Acuity 5.21.1 + IDE5.3.2、0x1000E/0x84、NV12 预处理复刻 | 工具链路径 A | ◆ |
| 报告 155 / 444 | V2.1.5 5 件 → V2.2.5 7 件；4th/5th 名称与拓扑变化（155 旧称 2.1→2.6；组件史精确口径为 2.1.5→2.2.5） | 谱系 | ◆ |
| 报告 379 / `hd_main` | `0x7004E8` 模式→网络选择；0x6FFC50 打包；39 上限 | 模型选择 | ◆（指令）/◇（语义） |
| `GH7_AI.NB` + gh7-unlocker | TIM-VX 0x10014、target 0x84、`[7,1680]`、scale/zp、YOLOX 通道语义 | 输出契约/工具链路径 B | ◆（GH7）/◇（S5M2X） |
| NanoDet-Plus 配置 | ShuffleNetV2 1.0x / GhostPAN / 4 尺度 / C+32 / QFL+DFL+GIoU / DSLA+AGM | 家族默认 | ◇ |
| NanoDet v1 配置 | 3 尺度 / NanoDetHead / C+32 / GFL / ATSS | 家族默认 | ◇ |
| YOLOX 配置 | 解耦头 / 1+4+C / SimOTA / BCE+IoU / Mosaic+MixUp+HSV | 头/损失参考 | ◇ |
| 松下官方说明书 | 6 类主体 + 12 部位；动物=鸟/犬科/猫科 | 类别语义 | ◆（官方） |

**本节配套 3 张数据表**：

| 文件 | 内容 |
|---|---|
| `data/training_recipe.csv` | 40 行配方要素：取值/证据级/来源/NanoDet-Plus 默认/NanoDet v1 默认/YOLOX 默认/备注 |
| `data/model_lineage.csv` | 7 个槽位的层/op/pool/系数/输出/op 表分组/用途/版本史/证据 |
| `data/dataset_estimate.csv` | 7 个域 + 总计的图像/框量级、部位、证据、备注 |

### 1.2 三个计数口径，不要混

| 口径 | 1st 数值 | 含义 |
|---|---:|---|
| **图节点/层** | **169** | NBG `layer_table` 条数（4th=168） |
| **融合 Conv** | **123** | `ConvolutionReluPoolingLayer2` 的条数；一个 Conv 层可能对应多条硬件 op |
| **硬件 op** | **510** | `operation_table` 条数（NN 194 + TP 312 + SH 3 + 哨兵 1）；不是"510 层" |
| **anchor** | **1680** | `40×32 + 20×16 + 10×8`，3 个 stride 的网格总数 |
| **输出元素** | **N×1680** | `N=1(obj)+4(box)+C(class)`；张量是 3 维 `[N,1680,1]`，**不是 3×N×1680** |

> 报告 134 的"3×N×1680"是把 `dim_count=3` 误当成了第三个维度；正确写法见 167 §5.2。

### 1.3 证据分级规则（本节执行）

- **◆**：能从文件字节、反汇编指令、组件哈希、官方说明书直接读出；不需要"猜"。
- **◇**：由多条 ◆ 证据 + 公开架构/契约推出的强结论；写法必须带"推断/最可能"。
- **○**：固件里没有、公开资料也不能唯一确定的；写法必须带"未知/待验证"，不能写成"没有"。

---

## 2. Q1 · 架构家族判定：它到底是不是 NanoDet-Plus？

### 2.1 固件直证：7 个模型的共同骨架

| 槽 | 网络名 | 层 | op | pool | 系数块 | 系数字节 | 输出 N | C | scale | zerop | fixed |
|---|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 1st | `nanodetanimal4class_uint8_NCHW` | 169 | 510 | 677,376 | 123 | 1,041,728 | 9 | 4 | 0.018304 | 80 | −58 |
| 2nd | `nanodethuman2classprecision_uint8_NCHW` | 169 | 501 | 677,376 | 122 | 1,041,216 | 7 | 2 | 0.022709 | 125 | 32 |
| 3rd | `nanodetABeye_uint8_NCHW` | 169 | 501 | 677,376 | 122 | 1,042,560 | 7 | 2 | 0.025247 | 63 | 57 |
| 4th | `nanodettrain_uint8_NCHW` | **168** | **489** | **815,488** | 122 | 1,042,048 | 8 | 3 | 0.021938 | 73 | 73 |
| 5th | `nanodettrain_uint8_NCHW` | 169 | 501 | 677,376 | 122 | 1,041,216 | 7 | 2 | 0.018018 | 79 | 30 |
| 6th | `nanodettrain_uint8_NCHW` | 169 | 501 | 677,376 | 122 | 1,041,728 | 7 | 2 | 0.018290 | 88 | −37 |
| 7th | `nanodettrain_uint8_NCHW` | 169 | 501 | 677,376 | 123 | 1,040,960 | 7 | 2 | 0.021368 | 74 | −49 |

**共同点（◆）**：

- 2 路输入：`input[0]` = 320×256 Y，`input[1]` = 320×128 UV，`UINT8`，`quan_format=0`（NONE），`tf_scale=1.0`——网络直接吃 0..255，不做 IO 反量化。
- 1 路输出：`[N,1680,1]`，`UINT8`，`quan_format=2`（AFFINE_ASYMMETRIC），`real=(q−zerop)×scale`。
- 第 0 层都是 `com.vivantecorp.extension.evis.pre_process_nv12_copy_U8toU8`（uid=10000），做 NV12→NPU 布局的拷贝/重排，不做缩放。
- 层型直方图（1st/2nd/3rd/5th/6th/7th 相同；4th 少 1 个 Concat）：

| 层型 | 1st/2nd/3rd/5th/6th/7th | 4th |
|---|---:|---:|
| `ConvolutionReluPoolingLayer2` | **123** | **123** |
| `ConcatLayer` | 16 | 15 |
| `TensorTranspose` | 17 | 17 |
| `ActivationLayer` | 6 | 6 |
| `TensorCopy` | 3 | 3 |
| `TensorScale` | 2 | 2 |
| `Max Pooling` | 1 | 1 |
| `pre_process_nv12_copy_U8toU8` | 1 | 1 |
| **合计** | **169** | **168** |

**输出语义（◇ 强，GH7 旁证）**：`N=1+4+C` 的 7 个通道不是"9 个类"，而是：

```
[dx, dy, log(w/stride), log(h/stride), obj_logit, cls_logit × C]
```

其中 `dx,dy` 是相对网格中心的偏移，`log(w/stride)/log(h/stride)` 是相对 stride 的框尺寸（YOLOX 解码），`obj/cls` 是 logits，sigmoid 在模型外做。依据：

- GH7 自定义 NBG 的 README 明确写"anchor-free **YOLOX** layout，channels `[dx, dy, log(w/stride), log(h/stride), sigmoid(obj), sigmoid(cls_body), sigmoid(cls_head)]`"，输出 `[7,1680]`、`scale=0.0227089524269`、`zero_point=125`——与 S5M2X 2nd **逐字段相同**。
- 相机输出的反量化区间约 −2.8…+3.0（2nd），正好是 logits/回归值的范围；如果模型内部已经 sigmoid，区间应是 0…1，scale 应在 0.004 量级。**所以 sigmoid 在模型外。**

> GH7 是另一台松下机身（不是 S5M2X），但它证明"松下同类 VIP/解码器"的**输出契约**是 YOLOX 布局；对 S5M2X 只能标 ◇，不能标 ◆。

### 2.2 主干：ShuffleNetV2 1.0x（◇ 强）

把 169 层按顺序排开，前 90 层的模式非常像 ShuffleNetV2：

```
0  pre_process_nv12
1  Conv 3×3 s2
2  MaxPool 3×3 s2
3-7   5×Conv → Concat → Transpose     ← 降采样单元（branch1 2 conv + branch2 3 conv）
10-12 3×Conv → Concat → Transpose     ← stride-1 单元（branch1 恒等 + branch2 3 conv）
15-17 3×Conv → Concat → Transpose
21-23 3×Conv → Transpose（+Copy）
25-29 5×Conv → Concat → Transpose     ← stage3 降采样
33-35 / 38-40 / 43-45 / 48-50 / 53-55 / 58-60 / 64-66  3×Conv → Concat/Transpose
68-73 6×Conv → Concat → Transpose     ← stage4 降采样（多 1 个过渡 conv）
76-78 / 81-83 / 87-89  3×Conv → Concat/Transpose
91-... 颈部/头部
```

对照 ShuffleNetV2 1.0x：

| 结构 | ShuffleNetV2 1.0x（公开） | 相机（推断） | 吻合 |
|---|---|---|---|
| 初始 | Conv 3×3 s2 + MaxPool 3×3 s2 | 同 | ✅ |
| stage2 | 1 个降采样 + 3 个 stride-1 单元（4 units） | 5 + 3 + 3 + 3 = 14 Conv | ✅ |
| stage3 | 1 个降采样 + 7 个 stride-1 单元（8 units） | 5 + 3×7 = 26 Conv | ✅ |
| stage4 | 1 个降采样 + 3 个 stride-1 单元（4 units） | 6 + 3×3 = 15 Conv（多 1 个过渡） | ✅/◇ |
| channel shuffle | 每单元后 Concat + Transpose | 16 Concat + 17 Transpose | ✅ |
| 激活 | ReLU（原论文） | 融合进 Conv（无 LeakyReLU 层） | ✅ ReLU |

**结论**：主干 = **ShuffleNetV2 1.0x**，`out_stages=[2,3,4]`，stage 通道大概率是 `[116, 232, 464]`（◇；由 ShuffleNetV2 1.0x 定义，未从 NBG 直接读出）。

> 宽度也能反推：NanoDet-Plus-m-1.5x 是 2.44M 参数，量化后约 2.3 MB，**装不进 1.04 MB 的系数区**；0.5x 又只有约 0.4M 参数，和 1.04 MB 的规模不符。**1.0x 是唯一合理的宽度**（◇ 强）。

**与 NanoDet 默认的差异**：NanoDet v1/Plus 的配置都写 `activation: LeakyReLU`；编出来的 NBG 里会留下大量 `LeakyReluLayer`（报告 171 用同一套 Acuity 编 320×320 NanoDet-Plus，得到 111 Conv + **71 LeakyReluLayer**）。相机 7 个模型**一个 LeakyReluLayer 都没有**，只有 6 个 `ActivationLayer`。这不是"编译器融合掉了"能解释的（LeakyReLU 不是 ReLU，不能无条件融合进 `ConvolutionReluPoolingLayer2`），更合理的解释是：**相机模型的训练代码用的是 ReLU 版 ShuffleNetV2，不是 NanoDet 官方配置的 LeakyReLU。**

### 2.3 颈部：PAN 风格，不能确认 GhostPAN（◇）

- 相机有 16 个 `ConcatLayer`、17 个 `TensorTranspose`，3 个尺度之间有明显的自顶向下/自底向上融合（层 91–114 附近出现 `TensorScale`、Concat、6 连 Conv）。
- **没有 `resize_bilinear` 层**。NanoDet-Plus 的 GhostPAN 在 320×320 上会引入 2 个 `resize_bilinear`（171 的编译产物里有 `resize_bilinear_U8toU8_UP_2X_...`）；相机没有，说明上采样可能用 `TensorTranspose`/`TensorCopy`/`Concat` 实现，或者用的是更朴素的 PAN 插值方式。
- **3 个尺度**，不是 Plus 的 4 个（stride 8/16/32，无 64）。
- 因此：**"PAN 风格颈部"是稳的；"GhostPAN"只能标 ○**，因为 GhostModule 的 1×1+深度可分离结构在没有形状信息时无法与普通 Conv 区分。

### 2.4 头部：YOLOX 风格解耦头（◇）

#### 2.4.1 6 个 ActivationLayer 成 3 对

| 尺度（推断） | 第一分支 Activation | 第二分支 Activation | 间距 |
|---|---:|---:|---:|
| stride 32 | 115 | 121 | 6 层 |
| stride 16 | 137 | 143 | 6 层 |
| stride 8 | 158 | 165 | 7 层 |

> 4th 的对应索引整体早 1 层：`(114,120) (136,142) (157,164)`，同样是 3 对。

这正是**解耦头**的典型形态：每个尺度两个分支（box 回归 / obj+cls 分类），每个分支末端一个激活；3 个尺度 × 2 分支 = 6 个 `ActivationLayer`。NanoDet 的 `NanoDetHead` 是 `share_cls_reg=True` 的共享头（分类和回归共用卷积栈），通常不会出现这种"3 对、每对隔 6 层"的间距；YOLOX 的解耦头则是每尺度两个分支。

> **保留**：也不能 100% 排除"3 尺度 × 2 个共享 conv"的 NanoDetHead 式布局——它同样能给出 6 个激活；但共享 conv 通常相邻（隔约 3 层），而相机是隔 6 层，所以"解耦"更符合。要钉死这一点，仍需从 NN/TP 命令解出每层的输入/输出通道数。

#### 2.4.2 输出通道 = 1+4+C，DFL 被排除

- 1st：9 = 1 + 4 + 4（4 类动物）
- 2nd：7 = 1 + 4 + 2（2 类人）
- 3rd：7 = 1 + 4 + 2（ABeye 2 类）
- 4th：8 = 1 + 4 + 3（车 3 类）
- 5th/6th/7th：7 = 1 + 4 + 2

NanoDet v1/Plus 的 GFL 头输出是 `C + 4×(reg_max+1)`，`reg_max=7` 时是 **C+32**，且**没有 obj 通道**。相机是 `1+4+C`，箱子只有 4 个通道——**DFL 分布回归不可能在模型内**（除非把 DFL 积分折叠成 4 个输出，但那会引入额外的 32→4 卷积，且输出语义仍是 4 个解码值）。因此：

- **DFL：排除（◆ 输出形状 + ◇ 解码契约）。**
- **QFL：不太可能（◇）**。QFL 是"分类+质量"联合分数，没有独立 obj 通道；相机有独立的 1 通道 obj，说明更可能是 **BCE(obj) + BCE(cls)** 的 YOLOX/FCOS 式损失。
- **框回归：IoU/GIoU 系列（◇）**。4 个通道是解码参数，不是 ltrb 距离；训练时对解码后的框算 IoU 损失最自然。

> 补充：NanoDet 的 legacy v0.x 配置（`config/legacy_v0.x_configs/nanodet-m.yml`）也是 `NanoDetHead + reg_max=7 + QFL/DFL`，输出 `C+32`；所以"v1 头"同样不是 `1+4+C`。**相机头不是任何公开 NanoDet 版本的默认头。**

#### 2.4.3 与 NanoDet v1 / Plus / YOLOX 的逐项对照

| 要素 | 相机（实际） | NanoDet v1 | NanoDet-Plus | YOLOX |
|---|---|---|---|---|
| 尺度 | **3**（8/16/32） | 3（8/16/32） | 4（8/16/32/64） | 3（通常 8/16/32） |
| anchor 数 @320×256 | **1680** | 1680（同） | 1700（4 尺度） | 1680（3 尺度） |
| 头结构 | **解耦，2 分支×3 尺度** | 共享头 `share_cls_reg` | 共享/半解耦 + AGM | **解耦头** |
| 输出通道 | **1+4+C** | C+4×(reg_max+1)=C+32 | C+32 | **1+4+C** |
| obj 通道 | **有（1）** | 无 | 无 | **有** |
| DFL | **无** | 有 | 有 | 无 |
| 分类损失 | 最可能 BCE（◇） | QFL | QFL | **BCE** |
| 框损失 | 最可能 IoU/GIoU（◇） | GIoU + DFL | GIoU + DFL | **IoU** |
| assigner | 未知（○） | ATSS | DSLA | **SimOTA** |
| 激活 | **ReLU（融合）** | LeakyReLU | LeakyReLU | SiLU/LeakyReLU |
| 输入 | **320×256 NV12** | 320×320 RGB | 320×320 RGB | 640×640 RGB（默认） |

**判定**：**"NanoDet-Plus-m"只能算"主干/颈部同族"，不能算"同一个模型"。** 更准确的命名是：

> **ShuffleNetV2-1.0x + PAN + YOLOX-style decoupled head（1+4+C）的 320×256 三尺度定制检测器。**

模型名里的 `nanodet` 是项目/训练框架名，不是"原样 NanoDet 网络"。

### 2.5 "123 Conv / 169 层 / 1680 anchors" 与 NanoDet-Plus-m 的吻合度

| 指标 | 相机 | NanoDet-Plus-m 320×320（公开） | 差异 | 判定 |
|---|---:|---:|---|---|
| 输入 | 320×256 | 320×320 | 少 20% 面积 | 定制 |
| 尺度 | 3 | 4 | **少 1 个 stride 64** | 关键差异 |
| anchors | 1680 | 2125（40²+20²+10²+5²） | 少 445 | 3 vs 4 尺度 |
| ONNX Conv | — | 110（43 depthwise） | — | — |
| Acuity 融合 Conv | **123** | **111**（171 实测） | **+12** | 更深/不同头 |
| 图节点 | 169 | 261（171 实测） | −92 | 相机头更简单 |
| 硬件 op | 510 | 1514 | −1004 | 3 尺度 + 无 DFL |
| 参数量 | 系数 1.04 MB（bit-packed） | 1.17 M（FP32 权重） | 同量级 | 1.0x 宽度 |
| NBG 大小 | 1,441,792 B | 2,584,896 B | −1.14 MB | 3 尺度 + 9 类输出 |
| mAP | 未知 | 27.0（COCO val） | — | 不可比 |

**吻合度评分（主观但可复核）**：

| 部件 | 与 NanoDet-Plus-m 的吻合度 | 理由 |
|---|---:|---|
| 主干 | **85–90%** | ShuffleNetV2 1.0x 的单元序列/通道 shuffle 对得上 |
| 颈部 | **50–60%** | PAN 风格对；3 vs 4 尺度、无 resize、GhostPAN 未证 |
| 头部 | **10–20%** | 解耦头、1+4+C、无 DFL，与 Plus 的 GFL 头不是一类 |
| 训练配方 | **30–50%** | ShuffleNetV2/PAN 的家族默认可能沿用；损失/assigner 未知 |
| **整体** | **"同族不同型"** | 不能把 Plus 的 mAP/超参直接套到相机上 |

---

## 3. Q2 · 训练配方还原

### 3.1 总表：哪些是固件证据、哪些是家族默认、哪些是推测

> **读法**：`相机实际` 列的证据级是这一行结论的级别；`NanoDet-Plus 默认` / `NanoDet v1 默认` / `YOLOX 默认` 是公开配置值，**不是相机值**。

| 要素 | 相机实际（证据级） | NanoDet-Plus 默认 | NanoDet v1 默认 | YOLOX 默认 | 说明 |
|---|---|---|---|---|---|
| 输入尺寸 | **320×256**（◆ 模型头） | 320×320 | 320×320 | 640×640 | 相机固定 5:4 画布 |
| 输入格式 | **NV12 2 平面，uint8，NCHW**（◆） | RGB 3 通道 | RGB 3 通道 | RGB 3 通道 | 相机是 NV12 直送 |
| 输入归一化 | **0..255 直接进，scale=1.0**（◆） | mean/std normalize | mean/std normalize | mean/std normalize | 第一层 Conv 自己学归一化 |
| 画布填充 | **左上角黑边，按有效画幅留黑**（◇ GH7） | `keep_ratio=False`（拉伸） | `keep_ratio=True`（letterbox） | letterbox | 相机 320×256 要容纳 4:3/3:2/16:9 |
| 主干 | **ShuffleNetV2 1.0x，ReLU**（◇ 强） | ShuffleNetV2 1.0x，LeakyReLU | ShuffleNetV2 1.0x，LeakyReLU | CSPDarknet（默认） | 相机是 ReLU 版 |
| 颈部 | **PAN 风格，3 层**（◇） | GhostPAN，4 层 | PAN，3 层 | PAN/FPN | GhostPAN 未证 |
| 头 | **解耦，2 分支×3 尺度，1+4+C**（◇） | NanoDetPlusHead，C+32 | NanoDetHead，C+32 | 解耦头，1+4+C | 相机头是 YOLOX 风格 |
| 框编码 | **dx,dy,log(w/stride),log(h/stride)**（◇ GH7） | ltrb 距离 + DFL | ltrb 距离 + DFL | **dx,dy,log wh** | 相机是 YOLOX 解码 |
| 尺度/stride | **3 / 8,16,32**（◆） | 4 / 8,16,32,64 | 3 / 8,16,32 | 3 / 8,16,32 | 相机少 stride 64 |
| anchors | **1680**（◆） | 2125 @320² | 1680 @320² | 1680 @320² | 数量只对 3 尺度成立 |
| 类别数 | **4/2/2/3/2/2/2**（◆ 输出 N） | 80（COCO） | 80（COCO） | 80（COCO） | 相机是 7 个专用模型 |
| 分类损失 | **最可能 BCEWithLogits**（◇） | QFL | QFL | **BCE** | 有独立 obj → 不是 QFL |
| obj/quality 损失 | **最可能 BCEWithLogits**（◇） | 无 obj（QFL 内含质量） | 无 obj（QFL 内含质量） | **BCE obj** | 相机有独立 obj |
| 框损失 | **最可能 IoU/GIoU**（◇） | GIoU + DFL | GIoU + DFL | **IoU** | 无 DFL |
| DFL | **无**（◆ 输出形状） | 有（reg_max=7） | 有（reg_max=7） | 无 | 关键差异 |
| assigner | **未知（○）** | DSLA（topk=13） | ATSS | SimOTA | 只能给候选 |
| 蒸馏 | **无证据（○）** | LAD + AGM（训练期） | 无 | 无 | 不是经典 teacher-student |
| 优化器 | **未知（○）** | AdamW | SGD | SGD | 三者都常见 |
| 初始 LR | **未知（○）** | 0.001 | 0.14 | 0.01×batch/64 | 与 batch 绑定 |
| batch | **未知（○）** | 96/GPU | 160/GPU | 64（总） | 相机可能 32–64 |
| epochs | **未知（○）** | 300 | 70 | 300 | 小数据微调常 50–150 |
| LR schedule | **未知（○）** | Cosine + 500 warmup | MultiStep [40,55,60,65] | Cosine + 5 warmup | — |
| weight decay | **未知（○）** | 0.05 | 1e-4 | 5e-4 | — |
| 梯度裁剪 | **未知（○）** | 35 | 未列 | 未列 | — |
| EMA | **未知（○）** | 0.9998 | 未列 | 有 | — |
| augmentation | **未知（○）** | scale/stretch/translate/flip/亮度/对比度/饱和度 | 同左 | **Mosaic/MixUp/HSV/RandomAffine** | 相机不一定用 Mosaic |
| BN | **编译期折叠（◇）** | BN | BN | BN | NBG 无 BN 层 |
| 量化 | **PTQ，uint8 asymmetric affine，per-tensor**（◇ 强） | — | — | — | 见 §6 |

### 3.2 哪些能写"确定"，哪些只能写"最可能"，哪些是"猜"

**能写确定（◆/◇ 强）**：

1. 输入 320×256 NV12、uint8、2 平面（◆）。
2. 3 尺度、1680 anchors、stride 8/16/32（◆）。
3. 输出 `1+4+C`、无 DFL、有独立 obj（◆ 形状 + ◇ 契约）。
4. 主干 ShuffleNetV2 1.0x 的单元序列（◇ 强）。
5. 解耦头 3 尺度 × 2 分支（◇；6 个 ActivationLayer 成 3 对，NN/TP 形状可最终确认）。
6. 框编码 YOLOX 式（◇ 强；GH7 同契约）。
7. 激活以 ReLU 为主（◇ 强；无 LeakyReluLayer）。
8. 量化 PTQ/uint8/per-tensor（◇ 强；见 §6）。

**只能写"最可能"（◇ 中）**：

1. 分类/obj 用 BCE（有独立 obj，QFL 不匹配）。
2. 框损失用 IoU/GIoU（无 DFL，解码框回归）。
3. 颈部是 PAN（不是 GhostPAN）。
4. 训练数据以内部相机图为主、公开数据预训练为辅。

**只能写"推测"（○）**：

1. batch、LR、epochs、optimizer、schedule。
2. augmentation 是否用 Mosaic/MixUp/HSV。
3. assigner 是 SimOTA/ATSS/DSLA 中的哪一个。
4. 是否用蒸馏、EMA、grad clip、label smoothing。
5. 校准集规模与采样方式。
6. 数据集具体规模与标注量。

### 3.3 为什么"有独立 obj"能排除 QFL（但排不掉 BCE）

- QFL（Quality Focal Loss）把分类分数和 IoU 质量合成一个目标，**输出只有 C 个分类通道**，没有单独的 obj 通道；NanoDet v1/Plus 的 `C+32` 输出就是这种设计。
- 相机输出是 `1+4+C`，第 5 个通道是 obj logit。**只要这个 1 是 obj（GH7 README 明确写 `sigmoid(obj)`），QFL 就不是原样使用。**
- 但"不是原样 QFL"不等于"一定 BCE"：也可能是自定义的"QFL + 独立 obj"变体。所以：**QFL 原样：排除（◇）；BCE：最可能（◇）；其他：○。**

### 3.4 蒸馏：需要纠正任务书里的一个说法

任务书写"NanoDet-Plus 的 teacher-student + 辅助 head"。公开资料的真实情况是：

- NanoDet-Plus 用的是 **Label Assignment Distillation（LAD）** + **AGM（Assign Guidance Module）**，不是经典的 teacher-student 特征/ logit 蒸馏。
- AGM 是一个**只在训练时存在**的辅助头（`SimpleConvHead`，192 通道，4 个 stacked conv），用来生成更稳的标签分配，推理时丢弃；它不是部署模型的一部分。
- 相机固件里没有任何"教师模型"或蒸馏元数据；7 个模型都是 1.44 MB 的同级模型，不存在"大教师 + 小学生"的配对。
- 如果相机训练真的用了蒸馏，最可能是"用一个大模型/AGM 指导标签分配"，但**没有固件证据**；而且相机的 YOLOX 风格头与 Plus 的 GFL 头不兼容，Plus 的 AGM 不能直接套。

**结论**：蒸馏 = **○ 推测**；"NanoDet-Plus 的 teacher-student"这个说法本身不准确，应改为"LAD/AGM 标签分配蒸馏（训练期）"。

### 3.5 输入预处理的"隐藏配方"：320×256 是画布，不是画幅

GH7 README 写得很具体：

> Input: 320×256 full-range BT.601 4:2:0 NV12, top-left undistorted black-padded to active camera aspect ratio (e.g., 320×240 for 4:3, 320×180 for 16:9), converted on-NPU via `VSI_NN_OP_PRE_PROCESS_NV12`.

这解释了为什么是 320×256 而不是 320×240/320×180：

- 320×256 是一个**固定 5:4 画布**，能容纳 4:3（320×240）、3:2（320×213）、16:9（320×180）、1:1（256×256）等画幅；
- 有效图像**左上角放置**，右侧/下方补黑；
- 训练时必须复刻同样的"缩放 + 左上角粘贴 + 黑边"流程，否则训练/推理分布不一致。

对 S5M2X：它的画幅更多（3:2、4:3、16:9、1:1、65:24、2:1 等），如果训练时只用一个画幅，其他画幅的检测会退化。**建议的复现实验必须覆盖多画幅 padding。**

### 3.6 逐层量化 4 字节不是"训练轮次"证据

报告 167 发现：同架构的 2nd vs 5th，每条 NN 命令只有 4 个字节变化（`+11/+63/+71/+88`）。本轮进一步统计：

- 2nd/5th/6th 的 op 表逐字节相同，但 194 条 NN 命令的 4 字节量化参数**全部不同**（0 条相同）。
- 3rd/7th 同样：op/patch 相同，194 条量化参数全部不同。
- 4 个字节的值域：`pos0 161–212`、`pos1 0–15`、`pos2 0–255`、`pos3 63–191`。

这说明：

1. 每个模型是**独立量化**的（不是复制同一份量化参数）；
2. 4 字节更像"每层一组 scale/zp/fixed-point"的打包，**不是训练轮次/epoch 的编码**；
3. 想从量化参数反推"训练到第几轮"没有可靠依据（○）。

---

## 4. Q3 · 数据集

### 4.1 类别语义：从"模型名 + 输出 C + 菜单 + 部位码"四链交叉

松下官方说明书（S5M2X）给出的 6 类主体和部位：

| 主体 | 官方可检测对象 | 部位选项 |
|---|---|---|
| HUMAN | 人 | 眼部/面部/身体；眼部/面部 |
| ANIMAL | **鸟类、犬科（含狼）、猫科（含狮子）** | 身体；眼部/身体 |
| CAR | 汽车（主要用于赛车） | 被摄物整体；主要部位优先 |
| MOTORCYCLE | 摩托车 | 被摄物整体；头盔优先 |
| TRAIN | 铁路车辆 | 首节车厢；主要部位优先 |
| AIRPLANE | 飞机/直升机 | 机身；机头优先 |

结合输出 C 和 `0x7004E8` 的 class→part 映射（详见 §5.2），得到下面的语义表：

| 槽 | 模型 | C | 最可能的类别语义 | 证据 |
|---|---|---:|---|---|
| 1st | `animal4class` | 4 | **身体（通用）+ 鸟 + 犬科 + 猫科** | ◇（官方 3 类 + 部位码 0/3/4/6） |
| 2nd | `human2classprecision` | 2 | **身体 + 头/脸**（具体是 head 还是 face 未钉死；GH7 同族是 Body+Head，眼/脸由 ABeye 或后处理补） | ◇（GH7 同族 + 部位码） |
| 3rd | `ABeye` | 2 | **眼 + 脸**，或**人眼 + 动物眼** | ○（"AB"可能是 Animal/Bird，也可能是 A/B 两档） |
| 4th | `nanodettrain`（原 `carglass`） | 3 | **整车 + 主要部位 + 第三部位**（车/玻璃/驾驶员？） | ◇（V2.1 名 `carglass` + 3 类） |
| 5th | `nanodettrain`（原 `bikenega1000`） | 2 | **整车 + 头盔** | ◇（官方部位 + 2 类） |
| 6th | `nanodettrain`（V2.2 新增） | 2 | **首节车厢 + 主要部位** | ◇（官方部位 + 2 类） |
| 7th | `nanodettrain`（V2.2 新增） | 2 | **机身 + 机头** | ◇（官方部位 + 2 类） |

**关键纠正：`nanodettrain` 不是"训练用的模型"。**

- V2.1.5 的 4th 叫 `nanodetcarglass`、5th 叫 `nanodetbikenega1000`（报告 155/444，◆ 组件名直读）。
- V2.2.5 把 4th/5th 改名为 `nanodettrain`，并新增 6th/7th；同一版本菜单新增 TRAIN/AIRPLANE（◆ 官方更新日志 + 菜单）。
- `0x7004E8` 的选择逻辑把主体类型 3/4/5/6 映射到网络 3/4/5/6（◆ 指令），即 4th=车、5th=摩托、6th=火车、7th=飞机。
- 因此 4 个 `train` 是"4 个车辆类检测器共用了一个导出名"，**不是 4 份训练残留**；旧报告 135/136 的"训练变体"说法应更正。

> 为什么都叫 `train`？最可能是编译/导出脚本把 `network_name` 写死成了 `nanodettrain`（或训练项目代号），而不是按类目命名。这是工程命名问题，不是模型用途。

### 4.2 数据来源：公开预训练 + 松下内部采集（◇/○）

| 来源 | 可能的用途 | 证据 |
|---|---|---|
| COCO 2017（118k 图 / 860k 框 / 80 类） | 通用预训练；人/车/动物/飞机/火车都有 | ◇ 行业惯例；NanoDet 官方用 COCO |
| Objects365（1.74M 图 / 12M 框 / 365 类） | 更大规模预训练，长尾更好 | ○ 可能，但无证据 |
| CrowdHuman（人） | 人检测/遮挡场景 | ◇ GH7 自定义模型明确用了 CrowdHuman |
| 松下内部相机图 | 最终微调：肤色、逆光、追焦场景、画幅/黑边、镜头特性 | ◇ 几乎必然；无固件证据 |
| 合成/增广 | 长尾类（火车/飞机）补样本 | ○ |

**判断**：相机模型 1.04 MB 的系数、1.17M 参数级，和 COCO 预训练的 NanoDet-Plus-m 同量级；最合理的路线是"**COCO/Objects365 预训练 → 内部相机图微调 → 量化**"。但"用了哪个公开数据集"没有固件证据，只能标 ○/◇。

### 4.3 需要多少图/多少框：量级估算（○）

**估算依据**：

- 模型容量 1.17M 参数、320×256 输入；公开的 NanoDet-Plus-m 在 COCO 118k 图上训练 300 epochs 达到 27.0 mAP。
- 相机是 6 个专用域（人/动物/车/摩托/火车/飞机），每域可以比 COCO 80 类简单，但需要覆盖画幅/光照/姿态/遮挡。
- 部位标注（眼/脸/头盔/首车/机头）比纯框贵 1.5–3 倍。

| 模型/域 | 类别 | 最少图（可训） | 典型图（可用） | 最少框 | 典型框 | 说明 |
|---|---:|---:|---:|---:|---:|---|
| 1st 动物 | 4 | 8,000 | 30,000 | 12,000 | 60,000 | 鸟/犬/猫长尾；鸟最小 |
| 2nd 人 | 2 | 20,000 | 80,000 | 40,000 | 200,000 | 人最多、遮挡/背对/口罩 |
| 3rd ABeye | 2 | 5,000 | 20,000 | 8,000 | 40,000 | 眼/脸小目标，需高分辨率裁剪 |
| 4th 车 | 3 | 8,000 | 30,000 | 12,000 | 60,000 | 赛车/街车/玻璃/驾驶员 |
| 5th 摩托 | 2 | 5,000 | 15,000 | 8,000 | 30,000 | 头盔小目标 |
| 6th 火车 | 2 | 3,000 | 10,000 | 5,000 | 20,000 | 长尾；首车/车身 |
| 7th 飞机 | 2 | 3,000 | 10,000 | 5,000 | 20,000 | 长尾；机头/机身 |
| **合计（去重）** | — | **50,000** | **150,000–200,000** | **90,000** | **400,000–500,000** | 同一张图可标多个域 |

> 这些数字是**量级估算**，不是松下实际数据量。可信的写法是"**至少几万张、几十万框；要覆盖 6 域 + 多画幅 + 部位，10 万张量级是合理起点**"。

### 4.4 类别不均衡与长尾

- 项目历史资料（报告 134 引松下官方）称"70–80% 的视频场景有人"——**人**是绝对主类；动物次之；车/摩托/火车/飞机是长尾。
- 估计比例：人 40–60%、动物 20–30%、车 10–15%、摩托/火车/飞机各 1–5%；最长/最短比可达 **100:1**。
- 长尾的后果：火车/飞机的召回率低、置信度偏低；NMS 后容易被人类目标挤掉。
- 常见对策（训练侧，○ 未证）：
  - 类平衡采样 / 重采样（rare class oversampling）；
  - focal/BCE 的 class weight；
  - 每类独立阈值（部署侧）；
  - 长尾类合成/增广（剪贴、背景替换）；
  - 分域模型（相机已经这么做了：7 个专用模型，而不是 1 个 6 类大模型）。

> 7 个专用模型本身就是"对抗长尾"的工程手段：每个模型只学 2–4 类，容量不被 80 类稀释。代价是 7 份权重、7 次推理选择。

### 4.5 标注成本（○）

| 项目 | 单价/工时 | 100k 图估算 |
|---|---|---|
| 纯框标注 | 10–30 s/框 | 150k 框 → 400–1,250 人时 |
| 框 + 部位 | 30–90 s/框 | 150k 框 → 1,250–3,750 人时 |
| QA/返工 | +20–30% | +250–1,100 人时 |
| **合计** | — | **约 2,000–6,000 人时 = 12–38 人月**（按 160 h/人月） |
| 外包成本 | $10–30/人时 | **$20k–180k** |

> 若只做 2–3 个类、复用公开数据预训练，成本可降到 1/3；若要 6 域 + 部位 + 多画幅，10 万图量级就是"十几个到几十个人月"的工程。

---

## 5. Q4 · 7 个模型的关系：版本、用途、谁给照片/视频

### 5.1 字节级关系（◆）

**层表**：1st/2nd/3rd/5th/6th/7th 的 `layer_table` **逐字节相同**；4th 从 layer 101 起不同（101 层 Concat→Conv，后续 uid 整体位移），168 层。

**op/patch 分组**：

| 组 | 模型 | op 表 SHA 前 16 | patch 表 SHA 前 16 | 含义 |
|---|---|---|---|---|
| A | 2nd, 5th, 6th | `76f12852ba81e861` | `64a2c5e041ae3c85` | 同架构（169/501），不同权重 |
| B | 3rd, 7th | `763c79f976f7a1ba` | `9a4405f4d0f30695` | 同架构（169/501），不同权重 |
| C | 1st | `f44b87adf0232f73` | `c21e27f65d512b8f` | 4 类，510 op |
| D | 4th | `b7aa00c320662012` | `60e10bac746aaf1a` | 168 层/489 op，3 类，另一套头 |

> **对任务书/旧报告的一处更正**："2nd/5th/6th/7th op 表逐字节相同"不准确。实测是 **2nd/5th/6th 一组**（`76f12852…`）、**3rd/7th 一组**（`763c79f9…`）；7th 与 2nd 的 op 表差 3.58%（167 的 diff 矩阵）。所以是"两组同架构、共 4 份权重"，不是"四份全同表"。

**输出量化**：7 个模型的 4 字节/层量化参数两两全不同（同架构组内 194 条 NN 命令 0 条相同；4th 是 190 条），说明**每一份都是独立训练/量化**，不是复制。

**系数**：四份 `train` 两两逐字节 diff 1.02–1.13 MB（报告 444），4 个独立权重。

### 5.2 槽位语义：从 V2.1 名称 + 菜单 + 选择函数三链锁定

**证据链 1：V2.1.5 的旧名字（◆）**

| 槽 | V2.1.5 | V2.2.5+ |
|---|---|---|
| 4th | `nanodetcarglass` | `nanodettrain` |
| 5th | `nanodetbikenega1000` | `nanodettrain` |
| 6th | — | `nanodettrain`（新增） |
| 7th | — | `nanodettrain`（新增） |

**证据链 2：菜单（◆ 官方）**

V2.2 更新日志："新增飞机、火车识别；汽车/摩托新增部位选择"。菜单 6 类顺序：Human、Animal、Car、Motorcycle、Train、Airplane。

**证据链 3：`0x7004E8` 选择逻辑（◆ 指令，◇ 语义）**

`human_detect_middle` 里按 `[ctx+0xa24]` 的 0..7 值和 `[x22+0x68]` 的主体类型选网络：

```
w1=1 → net 0 (1st)
w1=2 → net 1 (2nd)
w1=3 → net 2 (3rd)
w1=4 → net 3 (4th)
w1=5 → net 4 (5th)
w1=6 → net 5 (6th)
w1=7 → net 6 (7th)
w1=0 → 按 w19 回退：0→net1, 1→net0, 2→net2, 3→net3, 4→net4, 5→net5, 6→net6
```

`w1` 看起来是"网络/模式编号 + 1"（1..7 直接对应 1st..7th），`w1=0` 时走 `w19` 的"主体类型"回退。`w19` 的 0..6 正好是内部主体枚举：

| w19 | 内部主体 | 选中的网络 |
|---:|---|---|
| 0 | Human（人） | net1 = 2nd |
| 1 | Animal（动物） | net0 = 1st |
| 2 | Eye（眼） | net2 = 3rd |
| 3 | Car（车） | net3 = 4th |
| 4 | Motorcycle（摩托） | net4 = 5th |
| 5 | Train（火车） | net5 = 6th |
| 6 | Airplane（飞机） | net6 = 7th |

这张表把"6 类主体 + 眼"与 7 个槽位一一对上：**Human→2nd、Animal→1st、Eye→3rd、Car→4th、Motorcycle→5th、Train→6th、Airplane→7th**（◇ 强）。

> **不要混两个枚举**：这里的 `w19` 是"选网枚举"（0=Human, 1=Animal, 2=Eye, 3=Car, 4=Motorcycle, 5=Train, 6=Airplane）；同一个 `0x7004E8` 函数里做"class→部位"映射时用的是 `w25`（1=Animal, 2=Human, 3=Car, 4=Motorcycle, 5=Train, 6=Airplane，没有 Eye）。两者值不同，不能互换。

于是：

| 槽 | 用途（◇ 强） | 依据 |
|---|---|---|
| 1st | **动物**（4 类） | 模型名 `animal4class` |
| 2nd | **人**（2 类） | 模型名 `human2classprecision` |
| 3rd | **眼/脸**（2 类） | 选网枚举 2→net2 + 模型名 `ABeye`；与 2nd 的 eye/face 部位互补 |
| 4th | **车**（3 类） | 旧名 `carglass` + 菜单 Car + 选择逻辑 3→net3 |
| 5th | **摩托**（2 类） | 旧名 `bikenega1000` + 菜单 Motorcycle + 4→net4 |
| 6th | **火车**（2 类） | V2.2 新增 + 菜单 Train + 5→net5 |
| 7th | **飞机**（2 类） | V2.2 新增 + 菜单 Airplane + 6→net6 |

**因此：`train` 不是"训练"，是 4 个车辆类模型的共享导出名。** 旧报告 135/136/352 的"训练变体/用途未定"应改为"车/摩托/火车/飞机"。

### 5.3 哪个给照片、哪个给视频？

**没有"照片专用/视频专用"的模型。** 证据：

- `0x7004E8` 的选择依据是主体类型/部位模式，不是 Photo/Video 模式；
- 7 个模型的调用点只有 `human_detect_middle` 一条链；
- 照片/视频的差异在 AF 控制（AF-C/AF-S、区域、PDAF 门控），不在模型权重。

所以正确说法是：**同一套 7 个模型，照片和视频共用；按"主体类型 + 部位"选网，不按拍摄模式选网。**（◆ 指令 + ◇ 语义）

### 5.4 版本迭代顺序与"训练轮次"推断

**版本顺序（◆ 组件史）**：

1. V2.0.2：首次出现 `hm_d_nw_1st..5th`（5 件）。
2. V2.1.5：5 件，4th=`carglass`、5th=`bikenega1000`。
3. V2.2.5：4th/5th 换 `train`，+6th/7th → 7 件；菜单加 Train/Airplane。
4. V2.2.5–V2.7.4：7 件冻结（6 版）；1st–3rd 自 V2.0.2 起冻结（8 版）。

**从字节差异看"改了什么"（◆）**：

- 4th：`carglass` 168/489 pool 677,376 → `train` 168/489 pool **815,488**；层/op 数不变，LCD +0x100/+768 B → **同拓扑再训练/重打包**（不是换架构）。
- 5th：`bikenega1000` 168/489 → `train` 169/501，LCD 偏移 +0x1600 → **拓扑变了**（升级到 169/501 家族）。
- 6th/7th：全新 169/501。
- 1st/2nd/3rd：V2.0.2→V2.7.4 一字未改。

**能不能从输出 scale/zerop 推断训练轮次？不能（○）。**

- scale/zerop 由校准集的激活范围决定，不是 epoch 的函数；不同类数/损失/数据都会改变它。
- 观察到的聚类（1st/5th/6th ≈0.018；2nd/7th ≈0.022；3rd 0.025；4th 0.022）只能说明"校准分布相近"，不能说明"同一轮训练"。
- 4 字节/层量化参数全不同，说明每份独立量化；这能证明"不是复制"，不能证明"第几轮"。

**最合理的迭代叙事（◇）**：

> V2.0 先上"人/动物/眼/车/摩托"5 件；V2.2 为了支持火车/飞机，把车/摩托升级为统一 `train` 命名，新增火车/飞机两件；4th 车模型保留旧 168 层拓扑只重训，5th 摩托升级到 169 层，6th/7th 新建。1st–3rd 因效果稳定一直冻结。

---

## 6. Q5 · 量化流程

### 6.1 PTQ 还是 QAT？

**结论：PTQ（◇ 强），但不能 100% 排除 QAT（○）。**

支持 PTQ 的证据：

- 模型名带 `_uint8_NCHW`，输出 `quan_format=2`（AFFINE_ASYMMETRIC），是 Acuity `quantize --quantizer asymmetric_affine --qtype uint8` 的标准产物（报告 171 用同一命令复刻出同款头/层名）。
- NBG 层表里没有显式的 Quantize/Dequantize 层（只有 2 个 `TensorScale`），这与 PTQ 导出的形态一致；但 QAT 导出后也可能被折叠，所以这不是铁证。
- 7 个模型的逐层量化参数是"每层一组 scale/zp"的形态，符合 PTQ 校准后写死的做法。

不能排除 QAT 的原因：

- QAT 最终也会导出成同样的 uint8 NBG，文件层面无法区分"PTQ 校准"与"QAT 训练后量化"。
- 松下可能用 QAT 微调后再交给 Acuity 导出；没有固件元数据能证伪。

**写法**：`PTQ（最可能）；QAT 不能排除；两者在 NBG 层不可区分。`

### 6.2 per-tensor 还是 per-channel？

**结论：per-tensor（◇ 强）。**

证据：

1. 同架构的 2nd/5th/6th，op 表逐字节相同，但每条 NN 命令只有 **4 个字节**变化；如果是 per-channel，每个输出通道都要一组 scale/zp，命令里会出现几十到几百字节的数组，不可能只有 4 字节。
2. Acuity 的 `asymmetric_affine uint8` 在 VIP8000Nano/Pro2 一类目标上**只支持 per-tensor**；官方文档明确写"per-channel quantized models are NOT supported on the NPU"（Ameba/RTL8735B 文档）。VIP9000 的 NN/TP 也以 per-tensor asymmetric affine 为主。
3. 输出描述符只有一组 `tf_scale/tf_zerop`，不是数组。

**注意**：per-tensor 不等于"整个模型一个 scale"；这里是**每个 op/每层一组**（per-layer/per-tensor），不是 per-channel。

### 6.3 校准集规模

**未知（○）。**

- Acuity 的 `inputmeta.yml` 里 `dataset` 指向校准图片列表；171 的玩具实验只用了 8 张随机图。
- 生产模型通常用 **200–2,000 张**代表性相机图（覆盖人/动物/车/逆光/低光/多画幅）；太少会导致输出 scale 偏、长尾类掉点。
- 相机 7 个模型的输出 scale 不同，说明每个模型用了各自的校准集/数据分布；但具体多少张、怎么采样，固件里没有。

**建议的复现实验**：每个域 500–1,000 张，按"目标面积/类别/画幅/光照"分层采样；与 100 张、2,000 张做消融，看 mAP 与输出 scale 的稳定性。

### 6.4 为什么每个模型的输出 scale 不同？

输出 affine 量化的 `scale = (max−min)/255`（近似），`zerop` 把 0 映射到 uint8。不同模型：

- 类别数不同（4/2/3）→ 分类 logit 的分布不同；
- 训练数据/损失不同 → obj/cls 的 logit 范围不同；
- 校准集不同 → min/max 不同；
- 框回归的 `log(w/stride)` 范围随数据/画幅变化。

所以 scale 0.018–0.025、zerop 63–125 是**正常的模型间差异**，不是"训练轮次"或"精度等级"的标志。

### 6.5 量化对 mAP 的典型损失（公开数据）

| 模型 | FP32 mAP@0.5 | INT8 PTQ | Δ | 来源 |
|---|---:|---:|---:|---|
| NanoDet-m | 38.5 | 37.4 | **−1.1** | IIETA 2026（Jetson Nano，COCO） |
| 文献汇总（anchor-free） | — | — | **−0.4** 起 | 同上 Table 1 |
| 文献汇总（轻量模型） | — | — | **−1.1 … −4.8** | 同上 |
| YOLOv5s | 46.2 | 43.0 | −3.2 | 同上 |
| QAT 恢复 | — | — | **+0.8 … +2.3** | 同上 |

对相机的含义：

- 1.17M 参数的 anchor-free 检测器属于"对量化相对不敏感"的一类；PTQ 损失大概率在 **0.5–2 mAP**，但 320×256 小目标 + 长尾类可能更敏感。
- 相机没有公开 mAP，无法把"量化损失"换算成实际对焦成功率；只能做"量化前后检测框一致性"的离线验收。
- 如果 PTQ 掉点 >2 mAP，优先做 **QAT 微调** 或 **校准集分层**，而不是换模型。

### 6.6 EVIS/PPU 预处理：编译器插入还是手写？

**编译器插入（◆，171 复刻）。**

- Acuity 在 `inputmeta.yml` 里设置 `preprocess.add_preproc_node: true` + `preproc_type: IMAGE_NV12` 时，会自动生成第 0 层 `com.vivantecorp.extension.evis.pre_process_nv12_copy_U8toU8`，uid=10000，输入 2 路 NV12。
- 171 用 3 层玩具网复刻出了**同名、同 uid、同输入形状**的第 0 层；相机 7 个模型的第 0 层与之完全一致。
- 该层是 PPU/SH 操作（type=1），把 NV12 的 Y/UV 拷贝/重排成 NPU 布局；不做缩放、不做归一化（输入 scale=1.0）。
- 相机的 SH op 有 3 条（preproc + 2 个 `TensorScale`）；GH7 的自定义模型要求 `sh_ops=1`（只保留 preproc），说明"尽量把 op 留给 NN/TP"是性能原则，不是硬限制。

---

## 7. Q6 · 工具链

### 7.1 两条已验证路径（不是推测）

#### 路径 A：Acuity 5.21.1 + vcmdtools IDE5.3.2（本地已有，产 0x1000E）

- 工具链：**VeriSilicon Acuity Toolkit 5.21.1_0702** + 内置 **vcmdtools IDE5.3.2_CL346039**。
- 来源：Khadas GitLab `neural_network_large_file`，分支 `aml_npu_convert_tool`，提交 `b5d6cfcb`（2021-11-29），公开可下。
- 目标：`vcmdtools/cfg/viv_vipnanodi_pid0x84.config`，`customerID=0x84`、`productID=0x25080009`、`chipRevision=0x7131`、`chipModel=0x8000`。
- 实测产物：`tinyconv` 8,015 B、`nv12net` 106,816 B、`multinet` 82,880 B、真实 NanoDet-Plus 320×320 2,584,896 B；全部 `VPMN` / **0x0001000E** / **0x84**，TIM-VX 官方解析器 `init=0 cid=0x84`。
- 命令（完整版见 171 附录 A）：

```bash
pegasus import onnx --model model.onnx --output-model model.json --output-data model.data
pegasus generate inputmeta --model model.json --input-meta-output inputmeta.yml
pegasus quantize --model model.json --model-data model.data \
  --with-input-meta inputmeta.yml \
  --quantizer asymmetric_affine --qtype uint8 --rebuild --device CPU
pegasus export ovxlib --model model.json --model-data model.data \
  --model-quantize model.quantize --dtype quantized \
  --with-input-meta inputmeta.yml \
  --optimize VIPNANODI_PID0X84 --pack-nbg-unify \
  --viv-sdk /path/to/vcmdtools
```

#### 路径 B：TIM-VX `CompileToBinary()`（与相机同版，产 0x10014）

- 公开项目：`kajeagentspi/gh7-unlocker`（Panasonic GH7 的 RAM-only 补丁工具），README 明确写：

  > Compiler & Exact NBG Version: `VeriSilicon/TIM-VX` tags **`v1.1.42`** or **`v1.1.50`** — emits **`VPMN` `v0x00010014`**.
  >
  > `export VSIMULATOR_CONFIG=VIPNANODI_PID0X84`
  > `export VIV_VX_ENABLE_SAVE_NETWORK_BINARY=1`
  > Compile via `tim::vx::Graph::CompileToBinary()`.

- 本机复核 `analysis/AI识别全景/evidence/GH7_AI.NB`：

| 字段 | 值 |
|---|---|
| 大小 | 1,441,792 B（= 相机槽位 0x160000） |
| 魔数/版本/target | `VPMN` / **0x00010014** / **0x84** |
| 网络名 | `gh7_tracks_v2` |
| 层/op | 165 / 477 |
| 输入 | 2 路 NV12：320×256 Y + 320×128 UV |
| 输出 | `[7,1680,1]`，uint8 affine，**scale 0.0227089524269，zerop 125，fixed 32** |
| pool | 680,960 B（= 665.0 KiB） |

- **关键**：GH7 的 `[7,1680]`、scale、zerop 与 S5M2X **2nd（human2class）逐字段相同**；GH7 README 还把通道语义写死为 `[dx,dy,log(w/stride),log(h/stride),sigmoid(obj),sigmoid(cls_body),sigmoid(cls_head)]`。
- 补充：GH7 的 194 条 NN 命令 4 字节量化参数与 S5M2X 2nd **全不同**（本轮比对，0/194 相同）——说明它是**独立训练/量化**的模型；两边相同的是**输出契约**（通道语义、scale、zerop），不是权重。这反而更能证明"契约可以继承、权重可以自己训"。
- 这说明：**第三方已经能在松下同类机身上编译并加载自定义 NBG，而且可以继承原模型的输出契约。** 对 S5M2X 是 ◇（同族、同 target、同版本），不是 ◆（未在 S5M2X 上实测）。

**两条路径怎么选**：

| 目标 | 推荐 |
|---|---|
| 要"与相机同版本 0x10014" | **路径 B**（TIM-VX v1.1.42/v1.1.50） |
| 要通用、可调试、本地已有 | 路径 A（Acuity 5.21.1，0x1000E） |
| 要最快验证"能不能加载" | 路径 B 的 0x10014 更接近原厂；但仍需真机 |
| 要批量编译/CI | 路径 A 的 `pegasus` CLI 更成熟；路径 B 需要 C++ 驱动 |

> **合规提示**：Acuity 5.21.1 是芯原（VeriSilicon）专有软件，包内 LICENSE 写明"禁止再分发"，只用于本地研究；GH7_AI.NB 的权重是 CC BY-NC-SA 4.0（非商用）。本节只引用结论/字段，不再分发工具链或模型本体。

### 7.2 完整编译流程（训练 → ONNX → 量化 → NBG）

```
PyTorch/自定义训练
  → ONNX（opset 11，输入 2 路 NV12 或 1 路 RGB + preproc）
  → Acuity pegasus import（生成 .json/.data）
  → generate inputmeta（mean/scale/dataset；NV12 预处理节点）
  → quantize（asymmetric_affine / uint8；校准集）
  → export ovxlib（--optimize VIPNANODI_PID0X84 --pack-nbg-unify --viv-sdk vcmdtools）
  → network_binary.nb（VPMN）
  → 补零到 1,441,792 B（0x160000）
  → 写入相机模型槽（或 GH7 的 GH7_AI.NB 路径）
```

路径 B 的等价流程是：

```
ONNX → tim::vx::Graph（TIM-VX v1.1.42/1.1.50）
  → CompileToBinary()（VSIMULATOR_CONFIG=VIPNANODI_PID0X84）
  → VIV_VX_ENABLE_SAVE_NETWORK_BINARY=1 保存 NBG
  → 补零到 0x160000
  → samples/nbg_runner + libEmulator.so 离线验证
```

### 7.3 target 参数与硬件配置

- `--optimize VIPNANODI_PID0X84`（Acuity）/ `VSIMULATOR_CONFIG=VIPNANODI_PID0X84`（TIM-VX）。
- 0x84 是 **customerID**，不是通用 PID；配套 `productID=0x25080009`、`chipRevision=0x7131`、`chipModel=0x8000`。
- 硬件：VIP SRAM 128 KiB（`vip_sram.size=131072`，◆ 头部直读），uint8。
- 编译优化参数 `core=8`、`mad_per_core=64`、`input_buffer_depth=12`、`evis=2` 来自 171 的 `[device]` 配置（**从同系列 0x88 复制/推断，不是相机 NBG 头直读**；相机实际值 ○）。
- 相机模型 pool：1st–3rd/5th–7th 677,376 B（661.5 KiB），4th 815,488 B（796.4 KiB，正好是 GH7 README 的硬上限）。

### 7.4 `pre_process_nv12_copy_U8toU8` 是编译器插入还是手写？

**编译器插入（◆）。** 171 用 `add_preproc_node: true` + `IMAGE_NV12` 复刻出了同名/同 uid=10000 的第 0 层；相机 7 个模型的第 0 层与之完全一致。它不是松下私有扩展，是 Acuity 的标准 NV12 预处理节点。

### 7.5 NBG v1.14 的时间窗与版本闸门

- **0x00010014 是 v1 格式的最后一个版本**（TIM-VX `NBG_FORMAT_VERSION`；Insta360 的公开逆向也确认 v1 前缀表/v2 头）。
- 时间窗：
  - Acuity 5.21.1 / IDE5.3.2（2021-11 提交）→ **0x1000E**；
  - Acuity 6.0.12（2022-03）→ **0x1000F**；
  - TIM-VX v1.1.42/v1.1.50（2022）→ **0x10014**；
  - 所以 **0x10014 对应 2022 年及之后的工具链**，不是 2020 年。
- 版本闸门（`compress_pr 0xba8af8`）：

```
mov w0, #0x14
movk w0, #1, lsl #16   ; 0x00010014
ldr w1, [x19, #8]      ; 文件 version
cmp w1, w0
b.hi reject            ; 只有 version > 0x10014 才拒绝
```

  - **只有上界，没有下界**：0x1000E/0x1000F 理论上都能过静态闸门；
  - 0x00020000（v2）会被拒；
  - 但"静态能过"不等于"运行期解析器接受旧布局"；相机接受性仍需实测（○）。
- **版本号含义**：高 16 位 `0x0001` = major 1，低 16 位 `0x0014` = minor 20；它决定 `operation_table` 是 24 B 还是 28 B、`patch` 表是 28 B 还是 20 B 等布局差异。

### 7.6 GH7 证明了什么、没证明什么

**证明（◆ for GH7）**：

- TIM-VX v1.1.42/v1.1.50 能产 `VPMN 0x10014 / target 0x84`；
- 1,441,792 B 的自定义 NBG 能在松下 GH7 上加载/运行（RAM-only，不写 flash）；
- 输出 `[7,1680]`、scale 0.022708952、zerop 125 的契约可以继承；
- 通道语义 `[dx,dy,log wh,obj,cls...]` 是固件解码器要的格式。

**没证明（○ for S5M2X）**：

- S5M2X 的 `compress_pr` 是否接受同一份 NBG（同 target/version，但模型槽/加载路径可能不同）；
- S5M2X 的 AF 主体检测是否会在运行时真正调用新模型（185 已证待机 0 调用）；
- 7 个槽位是否都能独立替换（GH7 只测了一个 human 槽）；
- `pool.size`/`sh_ops`/层数是否必须严格匹配（GH7 README 给了上限，但 S5M2X 的 4th 用了 815,488 B，说明上限可能更高）。

---

## 8. Q7 · 训练成本估算

### 8.1 算力：1.17M 参数（同量级参考）、320×256、10 万图

**FLOPs 估算**：

- NanoDet-Plus-m 320×320 = 0.9G FLOPs（公开）。
- 320×256 面积是 320×320 的 0.8 → 约 **0.72G FLOPs/图**；相机是 3 尺度（少 stride 64）+ 无 DFL，实际可能 **0.6–0.8G**。
- 训练一次前向+反向约 3× 前向；但小模型主要卡在数据加载/显存带宽，FLOPs 估算会偏乐观。

**实测锚点**：公开的 NanoDet-Plus VOC 复现（5,011 图、50 epochs、batch 64、RTX 3090、FP32）用时 **50 分钟** → 约 **83 图/秒**（含验证会更低）。

**外推表（○，按 80–150 图/秒）**：

| 数据量 | epochs | 图·次 | RTX 3090 | A100 | RTX 4090 |
|---:|---:|---:|---:|---:|---:|
| 10k | 100 | 1M | 2–4 h | 1.5–3 h | 2–4 h |
| 50k | 100 | 5M | 9–17 h | 7–13 h | 8–15 h |
| 100k | 100 | 10M | 18–35 h | 14–26 h | 16–30 h |
| 100k | 300 | 30M | **55–104 h** | **42–80 h** | **48–90 h** |
| 200k | 300 | 60M | 110–208 h | 83–160 h | 96–180 h |

> 结论：**10 万图、300 epochs，单卡 A100/4090 约 40–90 GPU-hours；100 epochs 约 15–30 GPU-hours。** 若从 COCO 预训练微调，50–100 epochs 通常够，成本再减半。

### 8.2 标注成本

见 §4.5：10 万图 + 部位 ≈ **2,000–6,000 人时 ≈ 12–38 人月 ≈ $20k–180k**（外包价差大）。如果只做 2–3 类、复用公开预训练，可降到 1/3。

### 8.3 一轮迭代周期

| 阶段 | 时间 | 说明 |
|---|---|---|
| 需求/数据设计 | 1–2 周 | 定类别/部位/画幅/场景 |
| 采集 | 2–6 周 | 内部相机图/公开数据 |
| 标注 | 4–12 周 | 与采集并行 |
| 训练/调参 | 1–2 周 | 多组超参 + 消融 |
| 量化/编译 | 2–5 天 | PTQ + Acuity/TIM-VX |
| 离线验收 | 1 周 | mAP/框一致性/长尾 |
| 真机验证 | 1–2 周 | 模拟器/单槽替换 |
| **合计** | **3–5 个月** | 大版本；小版本重训 4–8 周 |

---

## 9. Q8 · 可复现性

### 9.1 哪些能复现、哪些不能

| 项目 | 能否复现 | 说明 |
|---|---|---|
| 结构（ShuffleNetV2+PAN+解耦头） | **能（近似）** | 用公开 ShuffleNetV2 + PAN + YOLOX 头搭 1.2M 模型；层数/通道可调到接近 123 Conv/169 层 |
| 输入/输出契约 | **能（精确）** | 320×256 NV12、`[1+4+C,1680]`、scale/zp 可继承 GH7 契约 |
| 训练配方（loss/assigner/aug） | **能（家族级）** | 用 YOLOX 的 BCE+IoU+SimOTA 或 NanoDet 的 ATSS+GFL（无 DFL）做对照 |
| 数据 | **不能（精确）** | 松下内部数据/标注不公开；只能用 COCO/Objects365/CrowdHuman 代理 |
| 权重 | **不能（精确）** | 没有原始训练数据/超参，无法复现同一组权重 |
| 量化 | **能（近似）** | Acuity PTQ uint8 per-tensor；校准集自选 |
| NBG 编译 | **能（两条路径）** | Acuity 0x1000E / TIM-VX 0x10014 |
| 逐字节相同 NBG | **不能** | 编译器版本/校准/权重任一不同都会变 |
| S5M2X 真机加载 | **待验证（○）** | GH7 已证同族；S5M2X 需一次受控实验 |

### 9.2 可执行的复现实验设计

**目标**：训一个"结构等价"的 320×256 人/动物检测器，编译成 1,441,792 B 的 NBG，验证"能解析、能加载、能出框"。

**Step 0：基线（1 天）**

- 用 `GH7_AI.NB` 或相机 2nd 的头部做"参考契约"：2 路 NV12、`[7,1680]`、scale 0.022708952、zerop 125。
- 用 TIM-VX `samples/nbg_runner` + `libEmulator.so` 跑通解析/仿真。

**Step 1：模型（2–3 天）**

- Backbone：ShuffleNetV2 1.0x（ReLU），out_stages [2,3,4]。
- Neck：PAN，3 层，输出 96 通道。
- Head：解耦头，每尺度 2 分支；输出 `1+4+C`；C=2（人）做最小验证。
- 输入 320×256；输出 `[7,1680]`；总参数目标 1.0–1.2M。

> **复刻起点配置（不是相机实际配置）**：
>
> ```yaml
> input: 320x256, NV12 (Y + UV), uint8, scale=1.0
> backbone: ShuffleNetV2 1.0x, activation=ReLU, out_stages=[2,3,4]
> neck: PAN, 3 levels, out_channels=96
> head: decoupled, 2 branches/level, out_channels=1+4+C
> box: dx, dy, log(w/stride), log(h/stride)
> loss: BCEWithLogits(obj) + BCEWithLogits(cls) + IoU
> assigner: SimOTA (primary) / ATSS (ablation)
> optimizer: SGD(lr=0.01*batch/64) or AdamW(lr=1e-3)
> epochs: 100-300, cosine, warmup 5%
> aug: resize/pad + flip + color jitter; Mosaic/MixUp as ablation
> ```

**Step 2：数据（1–2 周）**

- 代理数据：COCO person + CrowdHuman + COCO animal/vehicle 子集；5k–20k 图。
- 预处理：按 GH7 契约做"缩放 + 左上角粘贴 + 黑边到 320×256"；覆盖 4:3/3:2/16:9。
- 标注：框 + 部位（body/head 或 body/animal 类）。

**Step 3：训练（1–2 周）**

- 损失：BCE(obj)+BCE(cls)+IoU；assigner：SimOTA（主）/ATSS（对照）。
- 超参：SGD 或 AdamW，batch 64，100–300 epochs，cosine，warmup 5%。
- 增广：先不用 Mosaic（相机场景更接近真实构图）；做一组 Mosaic/MixUp 对照。
- 验收：float mAP（或 AF 框 IoU/召回）达到基线。

**Step 4：量化（2–3 天）**

- Acuity PTQ：`asymmetric_affine uint8`，校准集 500–1,000 张（分层）。
- 输出层保持 affine uint8；如果要"继承契约"（scale 0.022708952/zerop 125），必须在**量化时固定输出层的 scale/zp**（或量化后重算输出），不能只改 descriptor——只改 descriptor 会让 dequantize 后的值整体偏移。
- 对比 FP32 vs INT8 的框一致性（IoU>0.5 的比例、置信度偏移）。

**Step 5：编译（1 天）**

- 路径 A：Acuity 5.21.1 → 0x1000E；路径 B：TIM-VX v1.1.42/1.1.50 → 0x10014。
- 检查：`VPMN`、version、target 0x84、2 路输入、`[7,1680]`、pool ≤ 796 KiB、文件 ≤ 1,441,792 B。
- 补零到 0x160000。

**Step 6：验证（1–2 周）**

- 离线：TIM-VX parser `init=0`；nbg_runner 仿真输出与 PyTorch 对齐（框 IoU、分数）。
- 模拟器：能加载/不崩（185 的加载器在待机不调用，需强插或真机）。
- 真机：**先备份 7 个槽位**；只替换 1 个槽（建议 GH7 已证的 human 槽对应 2nd），打开主体检测，观察是否出框/是否崩；失败回刷。
- 验收指标见 §9.3。

### 9.3 验收指标

| 指标 | 目标 | 测法 |
|---|---|---|
| 结构 | 123±10 Conv、169±5 层、3 尺度、1680 anchors | NBG 解析 |
| 输出契约 | `[1+4+C,1680]`、uint8 affine | 头部直读 |
| 文件/内存 | ≤1,441,792 B；pool ≤796 KiB | 头部直读 |
| 解析 | TIM-VX `init=0`、cid=0x84 | 官方 parser |
| 数值 | INT8 vs FP32 框 IoU>0.5 的比例 ≥95%；分数偏移 <0.05 | 离线对比 |
| 精度 | 代理数据 mAP 相对 FP32 掉 ≤2 | 离线 |
| 真机 | 主体检测能出框、不崩、可回刷 | 单槽实验 |
| 延迟 | 不低于原模型（同 target） | 仿真/真机 |

### 9.4 风险与回滚

- **GH7 的路径是 RAM-only**：`gh7-unlocker` 把 `GH7_AI.NB` 读进 1.44 MB RAM cache，拔电池即恢复；这是最安全的验证形态。
- **S5M2X 的 7 个槽是 flash 组件**：替换模型需要写 flash（或走服务模式/模拟器的 RAM 补丁），风险高于 GH7。**本节的实验设计是提案，不代表已经改机。**
- **只写模型槽，不碰 `compress_pr`**：模型槽坏了相机仍能启动（185 已证 0xFF 也能 bootup），可回刷；这比改 `compress_pr` 安全。
- **一次只换 1 个槽**：优先 2nd（human），因为 GH7 已证同契约。
- **备份原模型**：7 个 1.44 MB 文件；回滚 = 写回原文件。
- **优先顺序**：TIM-VX 仿真器（`nbg_runner` + `libEmulator.so`）→ QEMU 模拟器 → 真机 RAM 补丁 → 最后才考虑 flash 槽位。
- **合规**：不上传固件/模型；不写密钥/序列号/公网 IP。

---

## 10. 哪些是事实、哪些是合理推测、怎么验证

### 10.1 事实（◆/◇，可直接写进正文）

| # | 结论 | 级别 | 验证方式 |
|---:|---|---|---|
| 1 | 7 个模型 = VPMN/NBG v1.14/target 0x84，各 1,441,792 B | ◆ | 头部直读；167 |
| 2 | 2 路 NV12 320×256+320×128，uint8，输出 `[N,1680,1]` | ◆ | I/O 描述符 |
| 3 | N=1+4+C，C=4/2/2/3/2/2/2 | ◆ | 输出维度 |
| 4 | 3 尺度、1680 anchors、stride 8/16/32 | ◆ | 1680 分解 + TP 命令 |
| 5 | 123 个融合 Conv、169/168 层、510/501/489 op | ◆ | 层表/op 表 |
| 6 | 主干是 ShuffleNetV2 1.0x 的单元序列 | ◇ 强 | 层序 + 公开结构对照 |
| 7 | 头更像解耦头（3 尺度×2 分支） | ◇ | 6 个 ActivationLayer 成 3 对；NN/TP 形状可最终确认 |
| 8 | 输出是 YOLOX 风格（dx,dy,log wh,obj,cls） | ◇ 强 | GH7 同契约 + 输出范围 |
| 9 | 无 DFL | ◆/◇ | 4 个 box 通道 |
| 10 | 4 个 `train` = 车/摩托/火车/飞机 | ◇ 强 | V2.1 名 + 菜单 + 0x7004E8 |
| 11 | V2.2.5 5→7；4th 同拓扑重训、5th 换拓扑 | ◆ | 155/444 |
| 12 | 1st–3rd 自 V2.0.2 冻结（8 版） | ◆ | 00-history/192 |
| 13 | PTQ uint8 per-tensor | ◇ 强 | 4 字节/层 + Acuity 文档 |
| 14 | 工具链两条路径均可产 target 0x84 | ◆ | 171 + GH7 |
| 15 | GH7 自定义 NBG 可在松下机身加载 | ◆（GH7） | GH7 README + GH7_AI.NB |

### 10.2 合理推测（◇ 中，写"最可能"）

| # | 推测 | 依据 | 怎么验证 |
|---:|---|---|---|
| 1 | 分类/obj 用 BCE，框用 IoU | 独立 obj + 无 DFL | 训练一个复刻模型，对比 QFL/BCE 的收敛与输出分布 |
| 2 | assigner = SimOTA 或 ATSS | YOLOX/NanoDet 家族 | 复刻实验做消融 |
| 3 | 颈部是普通 PAN，不是 GhostPAN | 无 resize、3 尺度 | 从 NN/TP 命令解形状；或编译候选模型比对层表 |
| 4 | 数据 = COCO/Objects365 预训练 + 内部微调 | 1.17M 参数 + 6 域 | 无法直接验；只能看模型对 COCO 类的响应 |
| 5 | 校准集 500–2,000 张 | Acuity 实践 | 复刻实验做校准集消融 |
| 6 | 4th 车模型是"旧拓扑重训" | 168/489 不变、pool +138 KB | 编译同拓扑模型比对 pool/LCD |

### 10.3 纯推测（○，写"未知/待验证"）

| # | 推测 | 为什么不能确定 | 怎么验证 |
|---:|---|---|---|
| 1 | batch/LR/epochs/optimizer | 固件无训练元数据 | 无法从 NBG 反推；只能复刻实验 |
| 2 | Mosaic/MixUp/HSV/RandomResize | 固件无 aug 记录 | 复刻实验对比 |
| 3 | 蒸馏/LAD/AGM | 无教师模型/元数据 | 无法验；只能看权重统计 |
| 4 | 校准集规模/采样 | 固件无 | 复刻实验 |
| 5 | 数据集具体规模/来源 | 固件无 | 无法验 |
| 6 | ABeye 的 2 类语义 | 名/输出 C 只能给候选 | 真机眼/脸模式对比；或后处理反汇编 |

### 10.4 最值得做的 5 个验证（按性价比排序）

1. **NBG 形状提取**：从 NN/TP 命令解出每层通道/卷积核，彻底确认 123 Conv 的分配和头结构；这能回答"是不是 ShuffleNetV2 1.0x / PAN / 解耦头"的最后一环。
2. **复刻编译比对**：用 ShuffleNetV2+PAN+YOLOX 头训一个 320×256/C=2 的模型，编译成 NBG，对比层数/op/pool/输出契约；如果结构等价，层表会高度相似。
3. **0x10014 加载验证（受控）**：用 GH7 已验证的 TIM-VX 路径，做一个"同 I/O、最小层数"的 NBG，先走 TIM-VX 仿真器/QEMU，最后才考虑真机 RAM 补丁/单槽替换；严格备份、可回滚。目的是验证 S5M2X 的解析器/运行时是否接受同版本 NBG。
4. **量化消融**：同一模型做 PTQ 100/500/2,000 张校准集，看 mAP 与输出 scale 的稳定性；回答"相机 scale 差异是不是校准集造成"。
5. **AF 行为对比**：在真机上对比原模型 vs 复刻模型的检测框/对焦区域，验证"结构等价"是否带来行为等价。

---

## 附录 A · 7 个模型速查表

| 槽 | 名称 | 层/op | 输出 | C | 用途 | 证据 |
|---|---|---|---:|---:|---|---|
| 1st | `nanodetanimal4class` | 169/510 | 9 | 4 | 动物（身体/鸟/犬/猫） | ◆ 名/输出；◇ 语义 |
| 2nd | `nanodethuman2classprecision` | 169/501 | 7 | 2 | 人（身体 + 头/脸） | ◆ 名/输出；◇ 语义 |
| 3rd | `nanodetABeye` | 169/501 | 7 | 2 | 眼/脸 | ◆ 名/输出；○ 语义 |
| 4th | `nanodettrain`（原 carglass） | 168/489 | 8 | 3 | 车 | ◆ 旧名；◇ 语义 |
| 5th | `nanodettrain`（原 bikenega1000） | 169/501 | 7 | 2 | 摩托 | ◆ 旧名；◇ 语义 |
| 6th | `nanodettrain` | 169/501 | 7 | 2 | 火车 | ◆ V2.2 新增；◇ 语义 |
| 7th | `nanodettrain` | 169/501 | 7 | 2 | 飞机 | ◆ V2.2 新增；◇ 语义 |

## 附录 B · 公开来源（带 URL）

**模型/训练配方**

- NanoDet-Plus 仓库：https://github.com/RangiLyu/nanodet
- NanoDet-Plus 320 配置：https://github.com/RangiLyu/nanodet/blob/main/config/nanodet-plus-m_320.yml
- NanoDet-Plus 发布页（1.17M/0.9G/27.0 mAP）：https://github.com/RangiLyu/nanodet/releases/tag/v1.0.0-alpha-1
- NanoDet v1 配置说明（3 尺度/ATSS/GFL）：https://github.com/Wulingtian/nanodet/blob/master/docs/config_file_detail.md
- NanoDet-Plus 作者解读（AGM/LAD）：https://zhuanlan.zhihu.com/p/449912627
- YOLOX：https://github.com/Megvii-BaseDetection/YOLOX
- YOLOX 输出/SimOTA/BCE 说明：https://github.com/Megvii-BaseDetection/YOLOX（README）
- ShuffleNetV2：https://arxiv.org/abs/1807.11164
- FCOS：https://arxiv.org/abs/1904.01355
- GFL：https://arxiv.org/abs/2006.04388
- ATSS：https://arxiv.org/abs/1912.02424

**松下官方**

- S5M2X 说明书（主体/部位）：https://eww.pavc.panasonic.co.jp/dscoi/DC-S5M2X/html/DC-S5M2X_DVQP3008_sch/0193.html
- S5M2X 规格（6 类主体）：https://panasonic.jp/dc/products/DC-S5M2X/spec.html

**工具链/格式**

- TIM-VX：https://github.com/VeriSilicon/TIM-VX
- TIM-VX releases/tags（v1.1.42/v1.1.50）：https://github.com/VeriSilicon/TIM-VX/releases
- NBG 字段图（Insta360 逆向）：https://xaviergeerinck.github.io/insta360-custom-firmware/research/npu/format/field-map/
- GH7 自定义 NBG 项目（TIM-VX 0x10014/0x84、输出契约）：https://github.com/kajeagentspi/gh7-unlocker
- Acuity 流程（Radxa/VIP9000）：https://docs.radxa.com/en/cubie/a5e/app-dev/npu-dev/cubie-acuity-sdk
- Acuity 量化类型/per-tensor（Ameba）：https://aiot.realmcu.com/en/latest/arduino/ai/ai_intro/nn_introduction.html

**量化/数据**

- INT8 PTQ/QAT mAP 损失：https://www.iieta.org/journals/isi/paper/10.18280/isi.310530
- COCO：https://cocodataset.org
- Objects365：https://www.objects365.org
- LVIS：https://www.lvisdataset.org
- NanoDet 训练时间锚点（VOC/3090）：https://github.com/kyc001/NanoDet

## 附录 C · 本地证据

| 文件 | 内容 |
|---|---|
| `analysis/comps/50_hm_d_nw_1st.bin … 56_hm_d_nw_7th.bin` | 7 个 VPMN/NBG 原始模型 |
| `analysis\AI识别全景\evidence\GH7_AI.NB` | GH7 自定义 NBG（1,441,792 B，0x10014/0x84，`[7,1680]`，scale 0.022708952，zp 125） |
| `analysis\167-VPMN格式逆向.md` | NBG v1.14 格式、层/op/系数块 |
| `analysis\171-老版Acuity工具链追查.md` | Acuity 5.21.1、0x1000E、NV12 预处理复刻 |
| `analysis\155-eep系数表与NR锐度分析.md` | V2.1 5 件 → V2.6 7 件、carglass/bikenega（155 旧标签；精确口径为 V2.1.5→V2.2.5） |
| `analysis\134-松下与索尼对焦技术对比.md` | 320×256/7 模型/6 类主体背景；"70–80% 视频场景有人"的出处 |
| `analysis\AI识别全景\sections\00-history.md` | 版本冻结/勘误口径（1st–3rd 自 V2.0.2 起 8 版） |
| `analysis\444-S5M2X_V21-V27_版本差分报告.md` | V2.1.5→V2.2.5 的 4th/5th 头字段/逐字节 diff |
| `analysis\379-对焦测光AI最底层逻辑.md` | 320×256→VIP→12 B→39→13×5 数据流 |
| `analysis\AI识别全景\drafts\parsed7.json` | 本轮 7 模型解析结果（头/层/op/系数/输出） |

---

*本节完。一句话：**训练→ONNX→量化→NBG 的链路已经打通，结构和输出契约可以复现；但"松下内部用了多少图、什么超参、哪套损失"没有固件证据，只能给家族默认值 + 可执行验证方案。***
