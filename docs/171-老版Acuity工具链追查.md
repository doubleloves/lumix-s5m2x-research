# 171 · 老版 Acuity 工具链追查：为 NBG v1.14 / hw_target 0x84 找到可用的编译器

> 报告 171 / 2026-12-02 / 无人值守追查
> 关联：报告 167（VPMN 格式逆向）、树 `tree-7b080a112979200c`（S5M2X 无人值守深度研究）
> 产物：`work/acuity\`（工具链压缩包、目标配置、测试 NBG、解析器、校验脚本）
> 结论级别：**工具链已找到并实测产出合法 NBG；还差"上相机实测"这一步**

---

## ① 一句话结论

**找到了能产出 `VPMN` / NBG v1.x / `hw_target = 0x84` 的编译器，而且它自带 0x84 这个客户目标。**

- 工具链：**VeriSilicon Acuity Toolkit 5.21.1_0702** + 其内置 **vcmdtools `IDE5.3.2_CL346039`**
- 来源：Khadas 在 GitLab 公开镜像的 `khadas/neural_network_large_file` 仓库，分支 `aml_npu_convert_tool`，提交 `b5d6cfcb`（2021-11-29）
- 关键证据：该工具链的 `vcmdtools/cfg/` 里有 **`viv_vipnanodi_pid0x84.config`**，内容为
  ```
  chipModel    = 0x8000;
  chipRevision = 0x7131;
  productID    = 0x25080009;
  customerID   = 0x84;
  ```
  与相机文件的 `hw_target = 0x84` 精确对应（0x84 是客户 ID，不是通用 PID）。
- 实测：用该工具链编译了 4 个模型（从 1 层玩具网到 309 节点的真实检测网），生成的文件头为
  ```
  56 50 4d 4e 0e 00 01 00 84 00 00 00 ...   VPMN, version=0x0001000E, hw_target=0x84
  ```
  并且第二个测试模型**完整复刻了相机的输入接口**：2 路 NV12 输入（Y 320×256、UV 320×128）+ 第 0 层 `com.vivantecorp.extension.evis.pre_process_nv12_copy_U8toU8` + `pool.size`/`vip_sram` 同一量级。
- 进一步：把公开的真实 **NanoDet-Plus 320×320 检测模型（309 个 ONNX 节点）** 也完整走通 import→quantize→export，生成 **2,584,896 B** 的 NBG（261 层 / 1514 op，target 0x84）。说明这不是只能编玩具模型的工具链。
- 官方 TIM-VX 的 NBG 解析器（`NBG_FORMAT_VERSION = 0x00010014`）能同时解析我们生成的文件和相机的原文件，且都报告 `CID=0x84`、相同的 2 路输入形状。

**因此："能不能自己生产模型"的答案是：能。** 需要说明的一个技术保留项是：我们生成的是 **v0x0001000E**，比相机自带的 **v0x00010014** 低 6 个版本号；相机的加载器只做"版本 > 0x10014 就拒绝"的上界检查（报告 167，`0xba8af8`），理论上接受更低版本，但"运行时解析器是否接受旧布局"必须上相机实测才能 100% 确认。这一项的退路见 §④。

---

## ② 搜索过程和结果

### 2.1 方向①：VeriSilicon / Vivante 官方发布

| 查了什么 | 结果 |
|---|---|
| `github.com/VeriSilicon` 组织 | 只有 TIM-VX、tflite-vx-delegate、tvm fork 等**运行时/框架**，没有 Acuity 编译器 |
| TIM-VX 源码 | `include/tim/utils/nbg_parser/` 有完整 NBG v1 解析器；`NBG_FORMAT_VERSION = 0x00010014`；`VERSION = 1.2.22`；**没有编译器、没有 codec** |
| VeriSilicon 官网 Acuity 页面 | 只接受商务申请/NDA；无公开下载 |
| `VivanteIDE` / `Acuity Toolkit` 公开下载 | 官方不提供；所有能下载到的都是芯片厂商（NXP/Realtek/Allwinner/Sunplus/Khadas）二次分发的 |

**结论**：官方路线不通；必须找"用 Vivante NPU 的芯片厂商 SDK"。

### 2.2 方向②：用 Vivante NPU 的芯片厂商

| 厂商/平台 | 事实 | 版本/产出 | 可得性 | 结论 |
|---|---|---|---|---|
| **NXP i.MX 8M Plus** | NPU = VIP8000Nano（AN13854 确认） | NXP eIQ NPU 工具链，需 NXP 账号/许可；未找到公开直链 | 需登录/NDA | 不作为主路径 |
| **Realtek Ameba（RTL8735B）** | NPU = VIP8000NANONI_PID0XAD | 文档明确：**Acuity 5.21.1 + VivanteIDE5.3.0_cmdtools**；另有 6.18.8 | 需公司/学校邮箱申请私有仓库 | **重要旁证**：5.21.1 与 IDE5.3 是同一时代组合，正是我们要的老版本 |
| **Allwinner V853** | NPU = VIP9000 系列 | 文档：**Acuity 6.6.1（2022-03）+ VivanteIDE 5.7.0（2022-04）** | 原网盘分享 `ZIruS49kj` 已失效（Synology 返回"页面不存在"）；100ask/aw-ol 文档只列文件名 | 版本可能正好是 0x10014，但拿不到包 |
| **Allwinner T527/A733** | VIP9000NANODI_PLUS_PID0X1000003B 等 | Radxa 文档用 Allwinner 网盘 Docker 镜像（`ubuntu-npu:v1.8.13` / `v2.0.10.2`），Acuity 6.x | 需 Docker 镜像（数 GB），目标不是 V8 | 不适合 0x84 |
| **Sunplus** | 用 VeriSilicon NPU | Wiki 有"NPU Toolkit Information and Download Site"，但页面需登录/申请 license | 需联系原厂 | 不通 |
| **Khadas / Amlogic VIM3** | NPU = VIPNANOQI_PID0X88；DDK 6.4.x | GitHub `khadas/aml_npu_sdk` 是脚本；`acuity-toolkit/bin` 指向 GitLab 子模块 | **GitLab 公开可下** | **最终突破点（见 2.5）** |
| **Socionext SC2006B** | 相机本体，NPU 客户 ID 0x84 | 原厂 SDK 不公开 | 不可得 | 只能靠通用工具链 + 0x84 客户配置 |

### 2.3 方向③：开源项目里有没有夹带

| 查了什么 | 结果 |
|---|---|
| `github.com/VeriSilicon/TIM-VX` issues/PR | 只有运行时问题；无人贴过 Acuity 安装包 |
| `onnxsim/scripts/allwinner`（Allwinner NPU RPC runner + ONNX→NBG 转换器） | 作者明确写：**"Acuity is not publicly downloadable (Allwinner distributes it as a Docker image through its customer portal)"**；"There is no from-scratch ONNX → NBG compiler here: an NBG is machine code for the NPU and only Acuity emits it." |
| GitHub 搜 `acuity-toolkit` / `vivanteide` / `nbg compiler` | 只有 `nsbb/ai-sdk`（T527 的 scripts + 已编译 .nb）、`CLD1994/docker-vivante-acuity-toolkit`（空壳）等，没有可用编译器 |
| grep.app 搜 `VIPNANODI_PID0X84` / `Verisilicon_Tool_Acuity_Toolkit` | 均 0 命中（说明这些字符串不在公开源码里） |

### 2.4 方向④：存档 / 网盘 / 泄露

| 查了什么 | 结果 |
|---|---|
| archive.org 搜 "acuity toolkit"/VivanteIDE | 当前网络到 archive.org 连接超时，未能检索 |
| 全志 netstorage 分享 `ZIruS49kj`（100ask 文档给的 Acuity 5.21.1/6.0.14 包） | **分享已失效**（Synology 页面"您所指定的页面不存在"） |
| 全志 V853 文档、腾讯云/EEWorld 转载 | 只给文件名和安装步骤，不给直链 |
| 百度网盘/蓝奏云 | 未找到可匿名直下的链接；中文博客基本都指向已失效的全志网盘 |

### 2.5 关键突破：Khadas 的 GitLab 子模块

`github.com/khadas/aml_npu_sdk` 的 `.gitmodules`（2022 年提交）写着：

```
[submodule "acuity-toolkit/bin"]
    path = acuity-toolkit/bin
    url = https://gitlab.com/khadas/neural_network_large_file.git
    branch = aml_npu_convert_tool
```

这个 GitLab 仓库是**公开的**，而且保留了三个历史版本：

| 提交 | 日期 | Acuity 版本 | 备注 |
|---|---|---|---|
| `08b3e131` | 2021-09-27 | **5.16.3_0205** | 最早版本 |
| **`b5d6cfcb`** | **2021-11-29** | **5.21.1_0702** | **本次使用；vcmdtools = IDE5.3.2_CL346039** |
| `d1729b52` | 2022-03-22 | **6.0.12** | vcmdtools 的 `extra_info` 写明 `Generate NBG version: 0x0001000F` |

`b5d6cfcb` 的完整源码包（1.43 GB）可从 GitLab 直接下载（支持 Cloudflare 加速，实测 ~3.8 MB/s）：

```
https://gitlab.com/khadas/neural_network_large_file/-/archive/b5d6cfcb/neural_network_large_file-b5d6cfcb.tar.gz
SHA256: e44bdb7364c5247f324f57a7f251ba290d0f3ac3dad8567d2d4fa877e79c3417
```

包内 `VERSION` = `5.21.1_0702`，`vcmdtools/VERSION` = `IDE5.3.2_CL346039 CMDSRC@OL_CL338762C_6.4.x_vip_0321_CL345497`。

**更关键的是**：`vcmdtools/cfg/` 里有一整套 VeriSilicon 原厂硬件配置，其中就有

```
vcmdtools/cfg/viv_vipnanodi_pid0x84.config
```

内容为：

```
chipModel              = 0x8000;
chipRevision           = 0x7131;
productID              = 0x25080009;
ecoID                  = 0x0;
customerID             = 0x84;
```

这与相机 NBG 头里的 `hw_target = 0x84` **精确对应**：`0x84` 是 VeriSilicon 的 customer ID 字段，`productID 0x25080009` / `chipRevision 0x7131` / `chipModel 0x8000` 是芯片识别参数。这就是"为什么相机是 0x84、为什么现代通用工具链不一定带它、而这个 2021 年的工具链带它"的答案。

### 2.6 候选汇总

| 候选 | 版本 | 产出格式 | 能不能下 | 授权 | 能否产 0x84 |
|---|---|---|---|---|---|
| VeriSilicon 官方 Acuity | 各版本 | NBG v1/v2 | 否（NDA） | 商业 | 理论上可，拿不到 |
| NXP eIQ NPU | 2020–2022 | NBG v1.x | 需 NXP 账号 | NXP EULA | 可能，但未验证 |
| Realtek Ameba | 5.21.1 / 6.18.8 | NBG v1.x/v2 | 申请私有仓库 | Realtek | 目标 0xAD，不含 0x84 配置 |
| Allwinner V853 | 6.6.1 + IDE5.7.0 | NBG v1.x | 网盘已失效 | 全志/芯原 | 很可能含 0x84 |
| Allwinner T527/A733 | 6.x Docker | NBG v1.3x/v2 | 需数 GB 镜像 | 全志/芯原 | 目标为 V9，不匹配 |
| **Khadas GitLab 镜像** | **5.21.1 + IDE5.3.2** | **NBG v0x1000E** | **公开可下** | **芯原（禁止再分发）** | **✅ 有 `viv_vipnanodi_pid0x84.config`** |
| 自己写生成器 | — | — | — | — | 不需要了（工具链已解决） |

---

## ③ 找到的工具链：怎么用

### 3.1 身份与目录

```
acuity-toolkit-binary-5.21.1/
├── pegasus -> ./acuitylib/pegasus          # PyInstaller 打包的 Acuity CLI（自带 Python 3.5 运行时）
├── VERSION                                 # 5.21.1_0702
├── VIPNANOQI_PID0X88                       # Acuity 目标配置文件（[device] 段）
├── acuitylib/                              # Acuity Python 库（含 onnx/tf/caffe 前端）
├── vcmdtools/
│   ├── VERSION                             # IDE5.3.2_CL346039
│   ├── bin/vcCompiler, bin/vcompiler       # 编译器/打包器
│   ├── cfg/viv_vipnanodi_pid0x84.config    # ★ 相机的 0x84 客户配置
│   ├── cfg/viv_vipnanodi_pid0x7e/7f.config # 同系列其它客户
│   ├── include/                            # ovxlib 头文件
│   └── lib/vsim/                           # PC 端 VIP 仿真库
├── tools/                                  # onnx 可视化、golden dump 等
└── client/                                 # 自定义算子示例
```

### 3.2 准备：0x84 目标（可直接用，附显式配置）

Acuity 的 `--optimize` 参数按"配置名"查找目标。原包可见目录里只带了 `VIPNANOQI_PID0X88` 等 7 个 `[device]` 文件，**没有 0x84 的可见文件**；但实测直接写 `--optimize VIPNANODI_PID0X84` 就能编译成功并产出 `hw_target=0x84`（把下面这份手写配置临时移走也照样成功），说明目标表已经在 `acuitylib`/`vcmdtools` 内部，可见文件只是配套样例。

为了显式记录，我们还是放了一份 `[device]` 配置（由同系列 0x88 复制、只改 target/pid；**非必需**）：

```bash
cd /root/acuity5211
sed 's/VIPNANOQI_PID0X88/VIPNANODI_PID0X84/; s/0X88/0X84/' \
    VIPNANOQI_PID0X88 > VIPNANODI_PID0X84
cat VIPNANODI_PID0X84
# [device]
# target = VIPNANODI_PID0X84
# pid = 0X84
# optimization = True
# core = 8
# mad_per_core = 64
# input_buffer_depth = 12
# float16_support = False
# dynamic_fixed_point-8_support = True
# dynamic_fixed_point-16_support = True
# asymmetric_quantized-u8_support = True
# evis = 2
```

> 说明：`core/mad_per_core/input_buffer_depth/evis` 这几个是 Acuity 的编译优化参数，复制自同系列 0x88；硬件相关的 `chipModel/productID/customerID` 由 `vcmdtools/cfg/viv_vipnanodi_pid0x84.config` 决定，已精确匹配相机。

另外，`vcmdtools/lib/vsim/libEmulator.so` 的字符串里同时有 `VIPNANODI_PID0X7E`、`VIPNANODI_PID0X7F`、`VIPNANODI_PID0X84`——说明这套 IDE 5.3.2 的 PC 端仿真器原生就认识 0x84 这个硬件目标，不是我们硬改出来的。

> 实测细节：把 `vcmdtools/cfg/viv_vipnanodi_pid0x84.config` 或手写的 `VIPNANODI_PID0X84` 任一临时移走，重新编译仍能产出 `hw_target=0x84` 的合法 NBG（7,936 B，0x1000E）。说明 0x84 的目标参数已经编进 `vcmdtools`/Acuity 内部，可见的 cfg/`[device]` 文件只是配套描述，不是"没有它就编不了"。

### 3.3 实测一：最小模型（验证版本号 + 目标号）

用 ONNX 建一个单层 Conv+Relu（输入 1×3×32×32，输出 1×8×32×32），走完整流程：

```bash
export ACUITY_PATH=/root/acuity5211/
cd /root/work

# 1) 导入
/root/acuity5211/pegasus import onnx \
  --model tinyconv.onnx --output-model tinyconv.json --output-data tinyconv.data

# 2) 生成输入元数据（然后改 mean/scale/dataset）
/root/acuity5211/pegasus generate inputmeta \
  --model tinyconv.json --input-meta-output tinyconv_inputmeta.yml

# 3) 量化（8 张随机 32×32 图做 calibration）
/root/acuity5211/pegasus quantize \
  --model tinyconv.json --model-data tinyconv.data \
  --with-input-meta tinyconv_inputmeta.yml \
  --quantizer asymmetric_affine --qtype uint8 --rebuild --device CPU

# 4) 导出 NBG（关键：--optimize VIPNANODI_PID0X84）
/root/acuity5211/pegasus export ovxlib \
  --model tinyconv.json --model-data tinyconv.data \
  --model-quantize tinyconv.quantize --dtype quantized \
  --with-input-meta tinyconv_inputmeta.yml \
  --optimize VIPNANODI_PID0X84 \
  --pack-nbg-unify \
  --viv-sdk /root/acuity5211/vcmdtools
```

产物 `network_binary.nb`（8,015 B）的头：

```
000000  56 50 4d 4e 0e 00 01 00 84 00 00 00 74 69 6e 79   VPMN........tiny
000010  63 6f 6e 76 5f 4e 43 48 57 00 ...                    conv_NCHW
```

| 字段 | 实测值 | 相机原模型 |
|---|---|---|
| magic | `VPMN` | `VPMN` |
| version | **0x0001000E** | 0x00010014 |
| hw_target | **0x84** | 0x84 |
| layer_count | 1 | 169 |
| operation_count | 3 | 510 |
| input_count / output_count | 1 / 1 | 2 / 1 |
| feature_db | 0x3 | 0x23 |
| vip_sram.size | 131072 | 131072 |
| 文件大小 | 8,015 B | 1,441,792 B |

这一步证明：**目标号、魔数、版本族、SRAM 配置都对**；剩下的是"输入接口"和"规模"。

### 3.4 实测二：复刻相机的 NV12 双输入 + EVIS 预处理层

建一个 3 层 Conv+Relu（输入 1×3×256×320，输出 1×9×64×80），在 `inputmeta.yml` 里设置：

```yaml
preprocess:
  reverse_channel: false
  mean: [0, 0, 0]
  scale: 0.00392157
  preproc_node_params:
    add_preproc_node: true
    preproc_type: IMAGE_NV12
```

导入/量化/导出同上（`--optimize VIPNANODI_PID0X84`）。产物 106,816 B，解析结果：

| 字段 | 实测值 | 相机原模型 |
|---|---|---|
| version | **0x0001000E** | 0x00010014 |
| hw_target | **0x84** | 0x84 |
| input[0] | 320×256, UINT8, quan NONE, scale 1.0 | 320×256, 同 |
| input[1] | 320×128, UINT8, quan NONE, scale 1.0 | 320×128, 同 |
| layer[0] | **`com.vivantecorp.extension.evis.pre_process_nv12_copy_U8toU8`**（uid=10000） | 同 |
| 后续层 | `ConvolutionReluPoolingLayer2` | 同 |
| layer_count / op_count | 4 / 208 | 169 / 510 |
| pool.size | 246,912 | 677,376 |
| vip_sram.size | 131,072 | 131,072 |

**这是最强的可行性证据**：Acuity 在 `add_preproc_node: true + IMAGE_NV12` 时自动生成的第 0 层，与相机模型里的第 0 层**同名、同 uid、同输入形状**。相机的 NV12 双输入接口不是什么松下私有扩展，就是 Acuity 的标准 NV12 预处理节点。

命名也完全对得上：相机模型的输入名 `input[0]` / `input[1]`、输出名 `uid_1_out_0` 都是 Acuity 的默认命名；`ConvolutionReluPoolingLayer2` 是 Acuity 融合 Conv+ReLU+Pool 后的默认层名。也就是说，**相机模型本身就是同一套 Acuity 流程的产物**，只是用了比我们更新的 vcmdtools（0x10014 vs 0x1000E）。

### 3.5 实测三：depthwise + 分支 Concat（NanoDet/ShuffleNet 常见算子）

再建一个带深度可分离卷积和双分支 Concat 的模型（输入 1×3×256×320，输出 1×24×128×160）：

```
input → Conv3x3/s2(3→8) → ReLU → DepthwiseConv3x3(8→8) → ReLU → Conv1x1(8→16) → ReLU ─┐
                              └→ Conv1x1(8→8) → ReLU ────────────────────────────────────┴→ Concat → ReLU → output
```

编译结果（`multinet_0x84.nb`，82,880 B）：

| 字段 | 实测值 |
|---|---|
| version | 0x0001000E |
| hw_target | 0x84 |
| layer_count / op_count | 5 / 138 |
| 层类型 | 4 × `ConvolutionReluPoolingLayer2` + 1 × `ActivationLayer` |
| 输入 / 输出 | 1×3×256×320 → 1×24×128×160 |

说明 depthwise conv、分支、Concat、Activation 都在 Acuity 的支持范围内，并且会被编译/融合成相机同款的 `ConvolutionReluPoolingLayer2` 指令序列。

### 3.6 实测四：真实 NanoDet-Plus 检测网络（309 个 ONNX 节点）

为了证明"不是只能编玩具模型"，从 FastDeploy 的公开地址下载了真实 NanoDet-Plus 320×320 检测模型：

```
https://bj.bcebos.com/paddlehub/fastdeploy/nanodet-plus-m_320.onnx   (4.6 MB)
```

ONNX 结构：309 个节点，110 Conv、71 LeakyRelu、36 Reshape、33 Concat、26 Slice、17 Transpose、5 Add、4 Split、4 Sigmoid、2 Resize、1 MaxPool；输入 `[1,3,320,320]`，输出 `[1,2125,112]`（COCO 80 类）。

用同一套 Acuity 5.21.1 流程：import → generate inputmeta → quantize uint8 → export `--optimize VIPNANODI_PID0X84`，**全部成功**。产物：

| 字段 | 实测值 | 相机原模型 |
|---|---|---|
| 文件 | `nanodet_plus_320_0x84.nb`，2,584,896 B | 1,441,792 B |
| version | **0x0001000E** | 0x00010014 |
| hw_target | **0x84** | 0x84 |
| layer_count / op_count | 261 / 1514 | 169 / 510 |
| 输入 | 1×3×320×320（RGB） | 2×NV12 320×256 |
| 输出 | [112, 2125] uint8 affine | [9, 1680] uint8 affine |
| pool.size | 1,110,784 | 677,376 |
| vip_sram.size | 131,072 | 131,072 |

说明：这个 320×320、112 类、带 80 类 COCO 头的模型比相机模型大（2.58 MB vs 1.44 MB），但**编译链路和目标号完全一致**。给相机用时只需要把模型改成 320×256、类别数改成 2/3/4、输入改成 NV12（§3.4 已证明可以），规模会落在相机模型附近。

> 注：5.21.1 的 export 在写完 `.nb` 之后，后处理代码生成阶段有一个路径拼接 bug（`FileNotFoundError: .../nanodet_nbg_unify`），但 `.nb` 已经完整写出，不影响使用。这是本次遇到的 output-path 命名问题，不是编译失败。

### 3.7 用官方 TIM-VX 解析器交叉验证

用 TIM-VX 1.2.22 的 `nbg_parser.c` 编译了一个小工具（`work/acuity\parse_nbg.c`），对五个文件做解析：

```
tinyconv_0x84.nb:  size=8015    init=0 name=tinyconv_NCHW in=1 out=1 cid=0x84 | in0: dc=4 [32,32,3,1]
nv12net_0x84.nb:   size=106816  init=0 name=nv12net_NCHW  in=2 out=1 cid=0x84 | in0: 320,256,1,1 | in1: 320,128,1,1
multinet_0x84.nb:  size=82880   init=0 name=multinet_NCHW in=1 out=1 cid=0x84 | in0: dc=4 [320,256,3,1]
nanodet_plus_320_0x84.nb: size=2584896 init=0 name=nanodet_NCHW in=1 out=1 cid=0x84 | in0: dc=4 [320,320,3,1]
50_hm_d_nw_1st.bin: size=1441792 init=0 name=nanodetanimal4class_uint8_NCHW in=2 out=1 cid=0x84 | in0: 320,256,1,1 | in1: 320,128,1,1
```

`init=0` 表示官方解析器接受；`cid=0x84` 是解析器直接从 `hw_target` 读出的 CID。注意：TIM-VX 的 `NBG_FORMAT_VERSION` 也是 `0x00010014`，它能解析 0x1000E，说明**同一套解析器是向下兼容旧版本号的**。

### 3.8 版本兼容性：0x1000E vs 0x10014

这是目前唯一需要上机确认的点：

> 版本号写法说明：报告 167 把 `0x00010014` 写成 "v1.14"（取低字节的十六进制 `14`）。本文为免歧义，统一写完整十六进制值。`0x0001000E` 的低字节是 `0x0E`，比 `0x14` 低 6 个步进；按同一种写法可叫 "v1.0E"。

- 相机原模型：`version = 0x00010014`（报告 167 里写作 "v1.14"）
- 我们生成：`version = 0x0001000E`
- 相机的版本闸门（报告 167，`compress_pr 0xba8af8`）：
  ```
  mov  w0, #0x14
  movk w0, #1, lsl #16      ; 0x00010014
  ldr  w1, [x19, #8]        ; 文件 version
  cmp  w1, w0
  b.hi reject               ; 只有 version > 0x10014 才拒绝
  ```
  **只有上界，没有下界**。0x1000E < 0x10014，可以通过。
- 格式差异：0x1000E 的 `operation_table` 每条 24 B，0x10014 每条 28 B（确定）；`patch_data_table` 在相机文件里按 20 B/条整除（113,520 / 20 = 5,676），我们的 0x1000E 文件基本按 28 B/条（个别文件余 20 B，可能是表头/对齐）。VIPLite 的解析器按 `version` 分支选择布局（TIM-VX 的 `nbg_parser.c` 就是一堆 `if (version >= 0x0001000X)`），因此旧版本布局是设计上支持的。
- 用 `simulate_loader.py` 按相机加载器的规则做了静态检查（magic、`version <= 0x10014`、`hw_target == 0x84`、16 个段表不越界/不重叠）：四个生成文件与相机原文件全部 `PASS`。
- 风险：如果相机的 VIPLite 被裁剪成"只认 0x10014 一种布局"，就会解析错。这个只能上相机试。

### 3.9 授权与安全

- 工具链 `LICENSE` 第一行：**"Redistribution of this software is prohibited"**（禁止再分发）。它是芯原的专有软件，Khadas 把它公开放在 GitLab 上属于厂商二次分发；个人研究可以使用，但**不要再次分发/商用**，商用需向芯原申请授权。
- 下载的压缩包是 1.43 GB 的 tar.gz，解压后 2.8 GB；`pegasus` 是 PyInstaller 二进制，`vcmdtools` 是静态链接的 x86-64 ELF。**不要在 Windows 上直接运行**；用 Ubuntu 20.04（WSL2 即可）。
- 没有发现恶意代码迹象；但仍建议在隔离环境运行。

---

## ④ 如果相机拒绝 0x1000E：退路

### 退路 A：换一个能产 0x10014 的 vcmdtools（推荐）

`vcmdtools` 是决定 NBG 版本号的组件。已知：

| Acuity | vcmdtools | 产出 NBG |
|---|---|---|
| 5.21.1 | IDE5.3.2（2021-03） | **0x1000E** |
| 6.0.12 | （2022-03 构建） | **0x1000F** |
| 6.6.1（Allwinner V853） | **IDE5.7.0（2022-04）** | 很可能 **0x10014** |

只要拿到 Allwinner V853 的 `Vivante_acuity_toolkit_binary_6.6.1_20220329_ubuntu20.04.tgz`（内含 IDE5.7.0 cmdtools），把 `--viv-sdk` 指向它，其余流程不变，就能试 0x10014。获取渠道：
- 全志 netstorage 原分享已失效；
- 可向全志/100ask 论坛要新链接；
- 或找 NXP i.MX 8M Plus 的 eIQ NPU 包（VivanteIDE 5.5/5.7，需 NXP 账号）。

### 退路 B：直接用 0x1000E 上相机（预期可行）

这是最省事的路径。建议先做一个"最小可加载模型"测试：用 Acuity 生成一个与相机同 I/O（2 路 NV12、输出 [9,1680]）的极简网络，替换某一个 `hm_d_nw_*` 槽位，看 compress_pr 是否报错/能否初始化。如果加载成功，再换真实模型。

### 退路 C：写 NBG 版本转换器（不推荐）

把 0x1000E 的 `operation_table` 从 24 B/条扩成 28 B/条、`patch_data_table` 从 28 B/条缩成 20 B/条，并重算所有段偏移，再把 version 改成 0x10014。理论上可行，但需要精确知道 0x10014 的 patch 语义（报告 167 只推断到 20 B 结构），风险高于退路 A/B。

### 退路 D：只改权重（现在不需要）

报告 167 的路线 B（解 LCD coefficient 压缩编码 + 逐层量化位域）仍然是可行的备选，但既然编译器已经拿到，优先级应降到最低。

---

## ⑤ 下一步

1. **上相机实测 0x1000E**（最高优先级）
   - 先备份 7 个 `hm_d_nw_*` 槽位；
   - 用 Acuity 生成一个与相机同 I/O 的最小 NBG（可基于本次 `nv12net` 改输出为 [9,1680]）；
   - 写入一个槽位，观察 compress_pr 的加载日志/是否 hang；
   - 若通过，再编译真实 NanoDet-Plus 模型。
2. **拿 IDE5.7.0 的 vcmdtools**，确认能否精确产出 0x10014（退路 A）。
3. **把 NanoDet-Plus 适配到相机接口**
   - 本次已跑通 320×320 RGB/112 类的 NanoDet-Plus 编译；
   - 下一步改成 320×256 输入、`add_preproc_node: true` + `IMAGE_NV12`，输出布局对齐相机 `[N,1680]`（N=1+4+类别数），类别数 2/3/4；
   - 用真实场景图做 calibration；
   - 对比生成 NBG 与相机原模型的段大小、pool.size、op 数。
4. **确认相机运行时的版本下限**
   - 若能拿到 compress_pr 里的 VIPLite 解析器反汇编，检查它对 `0x1000E` 的 branch；
   - 或在相机上直接试。
5. **合规**：工具链禁止再分发；商用/对外发布前向芯原申请授权。相机固件修改涉及保修/法律风险，自行评估。

---

## 附录 A：复现命令（Ubuntu 20.04 / WSL2）

```bash
# 0) 准备 Ubuntu 20.04（WSL2 即可），安装依赖
sudo apt update
sudo apt install -y python3 python3-pip build-essential curl

# 1) 下载工具链（1.43 GB）
curl -L -o gl_5211.tar.gz \
  'https://gitlab.com/khadas/neural_network_large_file/-/archive/b5d6cfcb/neural_network_large_file-b5d6cfcb.tar.gz'
sha256sum gl_5211.tar.gz
# e44bdb7364c5247f324f57a7f251ba290d0f3ac3dad8567d2d4fa877e79c3417

# 2) 解压
mkdir -p ~/acuity5211 && tar -xzf gl_5211.tar.gz -C ~/acuity5211 --strip-components=1

# 3) （可选，非必需）放一份 0x84 的显式目标配置
cd ~/acuity5211
sed 's/VIPNANOQI_PID0X88/VIPNANODI_PID0X84/; s/0X88/0X84/' \
    VIPNANOQI_PID0X88 > VIPNANODI_PID0X84

# 4) 测试 pegasus
export ACUITY_PATH=$HOME/acuity5211/
$ACUITY_PATH/pegasus help

# 5) 编译（以 tinyconv 为例；模型/数据生成脚本见 work/acuity/make_test.py）
cd ~/work
$ACUITY_PATH/pegasus import onnx --model tinyconv.onnx \
  --output-model tinyconv.json --output-data tinyconv.data
$ACUITY_PATH/pegasus generate inputmeta --model tinyconv.json \
  --input-meta-output tinyconv_inputmeta.yml
# 编辑 inputmeta：dataset 指向 dataset.txt；mean/scale 按需
$ACUITY_PATH/pegasus quantize --model tinyconv.json --model-data tinyconv.data \
  --with-input-meta tinyconv_inputmeta.yml \
  --quantizer asymmetric_affine --qtype uint8 --rebuild --device CPU
$ACUITY_PATH/pegasus export ovxlib --model tinyconv.json --model-data tinyconv.data \
  --model-quantize tinyconv.quantize --dtype quantized \
  --with-input-meta tinyconv_inputmeta.yml \
  --optimize VIPNANODI_PID0X84 --pack-nbg-unify \
  --viv-sdk $ACUITY_PATH/vcmdtools

# 6) 看头
xxd -l 32 work_nbg_unify/network_binary.nb
# 00000000: 5650 4d4e 0e00 0100 8400 0000 ...
```

## 附录 B：产物清单（`work/acuity\`）

| 文件 | 说明 |
|---|---|
| `gl_5211.tar.gz` | Acuity 5.21.1 完整包（1.43 GB，SHA256 见上） |
| `deliverable/tinyconv_0x84.nb` | 最小测试 NBG（0x1000E / 0x84），8,015 B |
| `deliverable/nv12net_0x84.nb` | NV12 双输入测试 NBG（0x1000E / 0x84），106,816 B |
| `deliverable/multinet_0x84.nb` | depthwise+Concat 测试 NBG（0x1000E / 0x84），82,880 B |
| `deliverable/nanodet_plus_320_0x84.nb` | 真实 NanoDet-Plus 320×320 NBG（0x1000E / 0x84），2,584,896 B |
| `deliverable/VIPNANODI_PID0X84` | 给 Acuity 的目标配置 |
| `deliverable/viv_vipnanodi_pid0x84.config` | vcmdtools 的原厂 0x84 硬件配置 |
| `deliverable/timvx_parser_check.txt` | TIM-VX 官方解析器对 5 个 NBG 的解析结果 |
| `deliverable/nanodet-plus-m_320.onnx` | 真实 NanoDet-Plus 320×320 源模型（4.6 MB） |
| `simulate_loader.py` | 按相机加载器规则做的静态校验脚本 |
| `parse_one.py` | 纯 Python NBG 头/段/层/op 解析器 |
| `parse_nbg.c` | 基于 TIM-VX `nbg_parser` 的 C 校验工具 |
| `make_test.py` / `make_nv12_test.py` | 测试模型与 calibration 数据生成脚本 |
| `TIM-VX-main/` | TIM-VX 1.2.22 源码（用于交叉验证/后续运行时） |

## 附录 C：关键证据索引

| 证据 | 位置 |
|---|---|
| 相机加载器版本上界 `0x00010014` | 报告 167 §2.1 / `work/vpmn/nbg_loader.dis` `0xba8af8` |
| 相机模型 `hw_target=0x84`、2 路 NV12 输入 | `analysis/comps\50_hm_d_nw_1st.bin`，报告 167 §2.2/§2.4 |
| 0x84 客户配置 | `work/acuity/deliverable/viv_vipnanodi_pid0x84.config`（来自 GitLab `b5d6cfcb`） |
| 工具链版本 | `VERSION=5.21.1_0702`；`vcmdtools/VERSION=IDE5.3.2_CL346039` |
| 生成 NBG 头 | `deliverable/*.nb` 前 96 B；`parse_one.py` 输出 |
| 官方解析器接受 | `deliverable/timvx_parser_check.txt` |
| 6.0.12 产出 0x1000F | GitLab `d1729b52:vcmdtools/extra_info` |
| 5.21.1 与 IDE5.3 配套 | Realtek Ameba 文档（Acuity 5.21.1 + VivanteIDE5.3.0_cmdtools） |

---

*报告完。核心结论：**工具链已找到并实测可用；下一步只剩"上相机验证旧版本号是否被运行时接受"和"把检测网络适配到相机的 320×256/NV12 接口"。***
