# 167 · 松下 S5M2X `hm_d_nw_*`（VPMN）神经网络模型格式逆向

> 报告 167 / 2026-12-02 / 无人值守研究
> 对象：`analysis/comps\50_hm_d_nw_1st.bin … 56_hm_d_nw_7th.bin`（7 个，各 1,441,792 B = 0x160000）
> 产物：`work/vpmn\`（解析器、CSV/JSON、差异图、反汇编）

---

## ① 一句话结论

**`VPMN` 不是松下私有格式，而是 VeriSilicon（Vivante）的 NBG v1.14（Network Binary Graph）模型容器**——魔数 `VPMN`、版本 `0x00010014`、硬件目标 `0x84`；用公开的 TIM-VX 解析器头文件（`NBG_FORMAT_VERSION = 0x00010014`）与 `compress_pr` 里的反汇编（`0xbaa8b8` 逐字节比对 `"VPMN"`、`0xba8af8` 拒绝 `version > 0x00010014`）**双向互证**。容器、层表、操作表、I/O 描述符、量化参数、权重的分块方式均已解出；**唯一没解出的是 LCD 里 coefficient 的变长打包编码**（同一层在不同训练模型下字节数会差 64 B 的整数倍，说明是数据相关的压缩/打包，不是定长 int8 张量）。

**能否替换模型：不能"训练完直接塞进去"。** 缺的是**能产出 v1.14 / target 0x84 的 VIPLite/Acuity 编译器**；现在公开的 Acuity 只产 NBG v2（版本 0x00020000），相机的加载器在 `0xba8b08` 明确拒绝任何 `version > 0x00010014` 的文件。容器本身**没有校验和**（v1 无 CRC 字段），所以"字节级改"在原理上可行，但权重是压缩编码，改权重等于要重写压缩器。

---

## ② VPMN 的完整格式（逐字段，带偏移）

### 2.1 定性证据（两条独立证据链）

**证据 A：公开源码**
VeriSilicon 的 TIM-VX 仓库（`github.com/VeriSilicon/TIM-VX`）里有完整的 NBG v1 解析器：

- `include/tim/utils/nbg_parser/gc_vip_nbg_format.h`
  —— 定义 `gcvip_bin_header_t` / `gcvip_bin_fixed_t` / `gcvip_bin_inout_entry_t` / `gcvip_bin_layer_t` / `gcvip_bin_operation_t` …
- `include/tim/utils/nbg_parser/nbg_parser_impl.h`
  —— `#define NBG_FORMAT_VERSION 0x00010014`（**和我们 7 个文件的版本号一字不差**）
- `src/tim/utils/nbg_parser/nbg_parser.c`
  —— 逐字段的读取顺序（magic→version→hw_target→name[64]→layer_count→operation_count→input_count→output_count→feature_db→pool→sram→16 个段表），并按版本号决定是否读 feature_db / vip_sram / hw_init+ICD / ppu_param。

**证据 B：相机自己的加载器**
`compress_pr_app.bin`（36,160,000 B，加载地址 `0x11CA36000`）中 `0xbaa820` 函数就是 NBG 头解析器，`0xba8a50` 是入口：

```
00baa85c: mov  w23, #0x56                 ; 'V'
00baa860: adrp x24, #0xbaa000
00baa8b8: ldr  x0, [x24, #0xbb0]          ; *0xbaabb0 -> "VPMN"
00baa8bc: ldrsb w23, [x20, x0]            ; 取 "VPMN"[i]
00baa8a4: cmp  w0, w23
00baa8a8: b.ne #0xbaa8f0                  ; 不等 -> 返回 -3（magic 错）
...
00baa90c: bl   #0xbaa6d0 ; str w0,[x21,#8]   ; version
00baa918: bl   #0xbaa6d0 ; str w0,[x21,#0xc] ; hw_target
00baa928: ... 读 64 B 到 +0x10               ; network_name
00baa940: ... str w0,[x21,#0x50]             ; layer_count
00baa954: ... str w0,[x21,#0x54]             ; operation_count
00baa968: ... str w0,[x21,#0x58]             ; input_count
00baa96c: ... str w0,[x21,#0x5c]             ; output_count
```

版本闸门在入口函数：

```
00ba8af8: mov  w0, #0x14
00ba8afc: movk w0, #1, lsl #16             ; w0 = 0x00010014
00ba8b00: ldr  w1, [x19, #8]               ; 文件的 version
00ba8b04: cmp  w1, w0
00ba8b08: b.hi #0xba8ad4                   ; version > 0x10014 -> 失败返回
```

另外 `0xba8ab4` 还检查 `hw_target` 是否等于运行时配置的 product id（允许 `0xAE ↔ 0xD1` 的兼容别名）。

> 结论：**VPMN = NBG v1.14，消费者是 compress_pr 里的 VeriSilicon VIP Lite 运行时**。
> （顺带修正：`hm_d_ddr` 里那套 `CDNNManager/CDNNNetwork/DetectionOutputLayer` 是 **CEVA CDNN**，和 VPMN 不是同一个栈；在整个固件里只有 compress_pr 有 `"VPMN"` 字符串。）

### 2.2 头部（固定区）逐字段 —— 以 `50_hm_d_nw_1st.bin` 为例

文件头 0x000–0x1FF 是"固定区"，字段顺序与 TIM-VX 的 `gcvip_bin_header_t` + `gcvip_bin_fixed_t` 完全一致。

| 偏移 | 宽度 | 字段 | 1st 实测 | 说明 |
|---|---|---|---|---|
| 0x000 | 4 | `magic[4]` | `56 50 4d 4e` = `"VPMN"` | NBG 魔数 |
| 0x004 | u32 | `version` | `0x00010014` | v1.14，最后一个 v1 版本 |
| 0x008 | u32 | `hw_target` | `0x84` | 硬件/产品 ID（须等于运行期 product id） |
| 0x00C | char[64] | `network_name` | `"nanodetanimal4class_uint8_NCHW"` | 名字里带量化方式(uint8)与布局(NCHW) |
| 0x04C | u32 | `layer_count` | 169（4th=168） | 与 layer_table 条数吻合（169×76=0x322C） |
| 0x050 | u32 | `operation_count` | 510（2nd/3rd/5th/6th/7th=501，4th=489） | 与 operation_table 条数吻合（510×28=0x37C8） |
| 0x054 | u32 | `input_count` | 2 | input[0]/input[1] |
| 0x058 | u32 | `output_count` | 1 | uid_1_out_0 |
| 0x05C | u32 | `feature_db` 位域 | `0x23` | bit0 hi_reorder_fix=1；bit1 ocb_counter=1；bit2-3 nn_command_size=0（**128 B**）；bit4 change_ppu_param=0；bit5 起保留 |
| 0x060 | u32 | `num_pixel_pipes` | 1 | |
| 0x064 | u8 | `core_count` | 1 | |
| 0x065 | u8 | `reserved1` | 0 | |
| 0x066 | u8 | `reserved2` | 2 | |
| 0x067 | u8 | `reserved3` | 0 | |
| 0x068 | u32[13] | `vsi_reserved[13]` | `[0x0404, 0, …]` | 厂商保留 |
| 0x09C | u32[48] | `customer_reserved[48]` | 全 0 | 客户保留（0x100 B 的 feature_db 到此结束于 0x15C） |
| 0x15C | u32 | `pool.size` | 677,376 | 运行期 DDR 张量池需求（推断；4th=815,488） |
| 0x160 | u32 | `pool.alignment` | 64 | |
| 0x164 | u32 | `pool.base` | 0 | |
| 0x168 | u32 | `axi_sram.base` | 0 | |
| 0x16C | u32 | `axi_sram.size` | 0 | 本机不用 AXI SRAM |
| 0x170 | u32 | `vip_sram.base` | 0 | |
| 0x174 | u32 | `vip_sram.size` | 131,072（128 KiB） | NPU 片上 SRAM |
| 0x178 | {u32 off,u32 size} | `input_table` | `{0x000208, 0x00E8}` | 2×116 B |
| 0x180 | 同 | `output_table` | `{0x0002F0, 0x0074}` | 1×116 B |
| 0x188 | 同 | `layer_table` | `{0x000364, 0x322C}` | 169×76 B |
| 0x190 | 同 | `operation_table` | `{0x003590, 0x37C8}` | 510×28 B |
| 0x198 | 同 | `LCD_table` | `{0x037610, 0x1748}` | 745×8 B（有效块 654） |
| 0x1A0 | 同 | `LCD` | `{0x039F00, 0x10D680}` | 1,103,488 B，**权重/状态数据** |
| 0x1A8 | 同 | `nn_op_data_table` | `{0x006DC8, 0x6200}` | 196×128 B（194 有效+2 空） |
| 0x1B0 | 同 | `tp_op_data_table` | `{0x00CFC8, 0xEAC0}` | 313×192 B（312 有效+1 空） |
| 0x1B8 | 同 | `sh_op_data_table` | `{0x01BA88, 0x0018}` | 3×8 B |
| 0x1C0 | 同 | `patch_data_table` | `{0x01BAA0, 0x1BB70}` | 见 §2.6 |
| 0x1C8 | 同 | `layer_param_table` | `{0x037610, 0}` | 空 |
| 0x1D0 | 同 | `sw_op_data_table` | `{0x037610, 0}` | 空 |
| 0x1D8 | 同 | `hw_init_op_table` | `{0x038D58, 0x24}` | 3×12 B |
| 0x1E0 | 同 | `ICD_table` | `{0x038D7C, 0xE8}` | 29×8 B |
| 0x1E8 | 同 | `ICD` | `{0x038E64, 0x0FC0}` | 4032 B 初始化配置数据 |
| 0x1F0 | 同 | `ppu_param_table` | `{0x038E64, 0}` | 空 |
| 0x1F8–0x207 | 16 B | 对齐填充 | 全 0 | 下一段从 0x208 开始（16 字节对齐） |

头部实拍（1st）：

```
000000  56 50 4d 4e 14 00 01 00 84 00 00 00 6e 61 6e 6f   VPMN........nano
000010  64 65 74 61 6e 69 6d 61 6c 34 63 6c 61 73 73 5f   detanimal4class_
000020  75 69 6e 74 38 5f 4e 43 48 57 00 00 00 00 00 00   uint8_NCHW......
...
00004c  a9 00 00 00 fe 01 00 00 02 00 00 00 01 00 00 00   layer=169 op=510 in=2 out=1
00005c  23 00 00 00 01 00 00 00 01 00 02 00 04 04 00 00   feature_db=0x23 ...
```

### 2.3 文件物理布局（1st；7 个文件结构相同、尺寸略有差异）

```
0x000000 ┌──────────────────────────────┐
         │ 固定区 0x1F8（头部+池+段表） │
0x000208 ├──────────────────────────────┤
         │ input_table   0xE8           │  2 × 116 B
0x0002F0 │ output_table  0x74           │  1 × 116 B
0x000364 │ layer_table   0x322C         │ 169 × 76 B
0x003590 │ operation_table 0x37C8       │ 510 × 28 B
0x006DC8 │ nn_op_data_table 0x6200      │ 196 × 128 B
0x00CFC8 │ tp_op_data_table 0xEAC0      │ 313 × 192 B
0x01BA88 │ sh_op_data_table 0x18        │   3 × 8 B
0x01BAA0 │ patch_data_table 0x1BB70     │ 5676 × 20 B（推断）
0x037610 │ LCD_table 0x1748             │ 745 × 8 B
0x038D58 │ hw_init_op_table 0x24        │   3 × 12 B
0x038D7C │ ICD_table 0xE8               │  29 × 8 B
0x038E64 │ ICD 0xFC0                    │ 4032 B
0x039E24 │ （220 B 对齐空隙）           │
0x039F00 │ LCD 0x10D680                 │ 1,103,488 B  ← 权重/状态
0x147580 ├──────────────────────────────┤
         │ 0xFF 填充 0x18A80 (100,992 B)│
0x160000 └──────────────────────────────┘
```

7 个文件的关键尺寸：

| 模型 | layer | op | LCD 偏移 | LCD 大小 | 数据末尾 | 0xFF 填充 |
|---|---|---|---|---|---|---|
| 1st animal4class | 169 | 510 | 0x039F00 | 1,103,488 | 0x147580 | 0x18A80 |
| 2nd human2class  | 169 | 501 | 0x038D00 | 1,102,400 | 0x145F40 | 0x1A0C0 |
| 3rd ABeye        | 169 | 501 | 0x038D00 | 1,103,936 | 0x146540 | 0x19AC0 |
| 4th train        | **168** | **489** | 0x037D00 | 1,102,656 | 0x144B40 | 0x1B4C0 |
| 5th train        | 169 | 501 | 0x038D00 | 1,102,400 | 0x145F40 | 0x1A0C0 |
| 6th train        | 169 | 501 | 0x038D00 | 1,102,912 | 0x146140 | 0x19EC0 |
| 7th train        | 169 | 501 | 0x038D00 | 1,102,144 | 0x145E40 | 0x1A1C0 |

（7 个文件都恰好 0x160000 B，因为 flash 组件槽位定长；最后一字节之后全是 0xFF。）

### 2.4 I/O 描述符：116 字节

`gcvip_bin_inout_entry_t`（v1.14，version ≥ 0x0001000B 用完整 6 维版本）：

| 相对偏移 | 宽度 | 字段 |
|---|---|---|
| +0x00 | u32 | `dim_count` |
| +0x04 | u32[6] | `dim_size[6]` |
| +0x1C | u32 | `data_format`（2 = UINT8） |
| +0x20 | u32 | `data_type`（0 = TENSOR） |
| +0x24 | u32 | `quan_format`（0 = NONE，2 = AFFINE_ASYMMETRIC） |
| +0x28 | i32 | `fixed_pos` |
| +0x2C | f32 | `tf_scale` |
| +0x30 | i32 | `tf_zerop` |
| +0x34 | char[64] | `name` |

实例（1st 的 output，0x2F0）：

```
0002f0  03 00 00 00 09 00 00 00 90 06 00 00 01 00 00 00   dim_count=3 dims=[9,1680,...]
000300  01 00 00 00 01 00 00 00 01 00 00 00 02 00 00 00   ... data_format=2
000310  00 00 00 00 02 00 00 00 c6 ff ff ff c6 f2 95 3c   quan=2 fixed_pos=-58 scale=0.01830
000320  50 00 00 00 75 69 64 5f 31 5f 6f 75 74 5f 30 00   tf_zerop=80  "uid_1_out_0"
```

### 2.5 层表：76 字节/条

`gcvip_bin_layer_t`：

| 相对偏移 | 宽度 | 字段 | 实测 |
|---|---|---|---|
| +0x00 | char[64] | `name` | 层类型字符串（见 §3.1） |
| +0x40 | u32 | `id` | 0..168，与序号一致 |
| +0x44 | u32 | 公开头里叫 operation_count，**但实测更像"输入个数"** | Conv=1、Concat=2/3、其他=1 |
| +0x48 | u32 | `uid` | 源框架节点 id（pre-process=10000，其余 0..744） |

层 1 实拍（0x3B0）：

```
03b0  43 6f 6e 76 6f 6c 75 74 69 6f 6e 52 65 6c 75 50   "ConvolutionReluP"
03c0  6f 6f 6c 69 6e 67 4c 61 79 65 72 32 00 ...        "oolingLayer2"
03f0  01 00 00 00 02 00 00 00 5b 02 00 00               id=1 cnt=2 uid=603
```

> 为什么说 +0x44 更像"输入个数"：169 层该字段求和 = 187，而 operation_table 有 510 条，显然不是"操作数"；而 16 个 ConcatLayer 该值分别是 2/2/2…，层 166 的 3 输入 Concat 该值为 3，完全对得上输入个数。

### 2.6 操作表：28 字节/条（v1.14 比公开结构的 24 B 多 1 个字段）

| 相对偏移 | 宽度 | 字段 | 观测 |
|---|---|---|---|
| +0x00 | u32 | `type` | 1 / 2 / 3 / 65535 |
| +0x04 | u32 | `index` | 在该 type 的指令表里的下标 |
| +0x08 | u32 | `layer_id` | 0..168 |
| +0x0C | u32 | `state_id` | 0..653，**索引 LCD_table** |
| +0x10 | u32 | `patch_index` | 指向 patch_data_table |
| +0x14 | u32 | `patch_count` | 1..8 |
| +0x18 | u32 | 保留 | 恒 0 |

op 2 实拍（0x3590+2×28）：

```
35c8  03 00 00 00 00 00 00 00 01 00 00 00 8e 00 00 00
        type=3   index=0   layer=1   state=142
35d8  18 00 00 00 04 00 00 00 00 00 00 00
        patch=24  count=4   reserved=0
```

### 2.7 LCD 表：8 字节/条 = `{u32 offset, u32 size}`

- 745 条（size 0x1748），其中 654 条 size>0；每条指向 LCD 内一个 **64 B 对齐**的块。
- 块之间首尾相接（offset+size 向下对齐 64 即下一块 offset），654 块覆盖 LCD 1,085,168 / 1,103,488 B（98.3%）。
- 两类块：
  - **coefficient 块**（0x40 头 + 4 个 plane，见 §4）：123 个（1st/7th）/ 122 个（其余）；
  - **state 块**：其余 531 个，是"寄存器地址+值"的 8 字节对列表，例如块 142：
    `53 0e 01 08 | 00 00 00 00 | 4c 0e 01 08 | 00 00 00 02 | 54 0e 01 08 | 08 00 00 00`
    （地址 `0x08010e53` 写 0；`0x08010e4c` 写 2；`0x08010e54` 写 8）
  - 另有 10 个 4 B 标量块，内容是 float32：`124.0`、`116.0`、`104.0`、`0.017544`（0x3C8FB00C）等。

### 2.8 patch 表（重定位表）

- 大小 0x1BB70 = 113,520 B。
- 按公开的 28 B 结构算是 4054 条（余 8 B）；但按 **20 B** 解释时 113,520/20 = **5676 整**，且第 0 字段 100% 落在 {0,1}（5 个 u32 字段：`type / offset_in_states / source_type / index / orig_base(=0)`），结构非常干净。
- **推断**：v1.14 的 patch 条目是 20 B；`type=1` 表示"在 state 块的 offset_in_states 处写入 source_type 类、index 号对象的地址"，`type=0` 为空槽。
- 该表的用途是让 NBG 与加载地址无关（运行期把 LCD 块地址填进 state/command 的占位处）。

### 2.9 其余小表

| 表 | 条目 | 结构 | 观测 |
|---|---|---|---|
| `sh_op_data_table` | 3 | `{u32 lcdt_index, u32 ppu_param_index}` | `(130,0) (537,0) (554,0)`，对应 3 个 type=1 的 SH 操作 |
| `hw_init_op_table` | 3 | `{state_id, patch_index, patch_count}` | `(3,0,3) (8,3,4) (13,7,16)` |
| `ICD_table` | 29 | `{u32 offset, u32 size}` | `(0,384) (384,384) (768,64) (832,472) …` |
| `ICD` | — | 4032 B | 初始化配置数据块（实拍头部 `01 01 01 01 …`） |
| `layer_param_table` / `sw_op_data_table` / `ppu_param_table` | 0 | — | 本机为空 |

### 2.10 为什么其它组件里找不到 VPMN（路线 3 的结论）

把 58 个组件全部扫过 `VPMN / CDNN / nbg / evis / Vivante / nanodet` 之后：

- **只有 compress_pr（1 处 `VPMN`）和 7 个模型本身**命中 `VPMN`；
- `hm_d_ddr` 里有 55 处 `CDNN`，但那是 **CEVA CDNN** 的运行时代码/字符串（`CDNNManager`、`CDNNNetwork`、`DetectionOutputLayer`、路径 `C:/CEVA_DEV/InV/dev_xm4/frameworks/DeepLearning/CDNN/...`），**没有 `VPMN`**；
- `dsp_kizu_c/d`、`dsp_eisldc_*`、`raw_kizu_c/d`、`hr_d_prog`（CEVA-XM6 DSP 固件）里没有 `VPMN`/`CDNN`/`nbg`，它们做的是 kizu（缺陷校正）/EIS/LDC，不是神经网络推理；
- `program`（46.9 MB）里的 `EVIS/NBG/evis` 全是压缩数据里的误命中（"REVISE"、随机字节），不是真字符串。

**结论**：7 个 VPMN 模型的唯一消费者是 compress_pr 里的 VeriSilicon VIP Lite 栈；CEVA-XM6 的 CDNN 是另一套（很可能用于人脸/眼部，与 `PFID_SetFacePosition/GetEyePosition` 对应），二者不要混为一谈。

---

## ③ 层的组织方式

### 3.1 169 个"图节点"

1st 的层类型直方图：

| 层类型 | 个数 | 含义（推断） |
|---|---|---|
| `ConvolutionReluPoolingLayer2` | **123** | 融合的 Conv+ReLU(+Pool)，网络的真正计算层 |
| `TensorTranspose` | 17 | 张量转置（NCHW↔NHWC 之类） |
| `ConcatLayer` | 16 | 通道拼接 |
| `ActivationLayer` | 6 | 激活（可能是 Sigmoid/LeakyReLU，检测头用） |
| `TensorCopy` | 3 | 拷贝 |
| `TensorScale` | 2 | 逐元素缩放（量化/反量化） |
| `Max Pooling` | 1 | 池化 |
| `com.vivantecorp.extension.evis.pre_process_nv12_copy_U8toU8` | 1 | **NV12→U8 预处理，第 0 层** |

层序（前 24 个）呈现典型轻量检测网骨架：

```
0  pre_process_nv12_copy_U8toU8
1  Conv        2  MaxPooling   3-7 Conv
8  Concat      9  Transpose   10-12 Conv
13 Concat     14  Transpose   15-17 Conv
18 Concat     19  Transpose   20 TensorCopy  21-23 Conv
24 Transpose  25.. Conv ...
```

后面每 3 个 Conv 后接 1 个 Concat+Transpose 的模式重复（ShuffleNetV2 式的 channel split / shuffle），到 91/99 附近出现 `TensorScale`，最后是检测头（`ActivationLayer` + `ConcatLayer` + `TensorTranspose`）。

### 3.2 510 条"硬件操作"

`operation_table` 不是"图节点"，而是**编译后的硬件操作序列**：

| type | 条数 | 指令表 | 每条大小 | 含义（推断） |
|---|---|---|---|---|
| 1 | 3 | `sh_op_data_table` | 8 B | **SH**（PPU shader）操作：pre-process + 2 个 TensorScale |
| 2 | 194 | `nn_op_data_table` | **128 B** | **NN** 操作（卷积计算） |
| 3 | 312 | `tp_op_data_table` | **192 B** | **TP** 操作（张量搬运/排布） |
| 65535 | 1 | — | — | 哨兵（op0，layer_id 也是 65535） |

- `nn_op_data_table` 196×128 B，最后 2 条全 0；`tp_op_data_table` 313×192 B，最后 1 条全 0——即"有效条数 = op 的 index 上界 + 1"。
- 一个图节点可以拆成多条硬件操作：例如 layer 1（第一个 Conv）对应 114 条 op（92 TP + 22 NN），layer 166（3 输入 Concat）对应 12 条。**这就是为什么层表的 count 字段求和（187）≠ op 条数（510）。**
- op → 状态：`state_id` 指向 LCD 块（每个 op 独占一个 state 块），`patch_index/patch_count` 指向 patch 表区间。

### 3.3 操作表里能直接读出的东西

TP/NN 指令是 VIP 的硬件命令字，字段不是 32 位对齐的（bit 打包），但能肉眼认出一些量：

- TP cmd 0（对应 pre-process 后的第一段）：`+0x08 = 0x140 = 320`（宽），`+0x18 = 0x50 = 80`；
- TP cmd 311（最后一个）：`+0x00 = 0x690 = 1680`（检测头锚点数）；
- NN cmd 0：`+0x1C = 0x3d80`、`+0x20 = 0x0d2004` 这类是片上/片外地址或尺寸字段，随层变化。

### 3.4 与 NanoDet 的对应

- 输出 1680 = 40×32 + 20×16 + 10×8 → 320×256 输入在 stride 8/16/32 上的锚点数，**三个 FPN 层**；
- 输出通道 N = 1(obj) + 4(box) + C(class)：N=9↔4 类、N=8↔3 类、N=7↔2 类；
- 123 个 Conv 的融合层（Conv+ReLU+Pool）符合 NanoDet-Plus 的轻量 backbone+head 结构；
- 因此 §4 的 123 个 coefficient 块正好一一对应 123 个 Conv 层。

---

## ④ 权重的布局与量化

### 4.1 coefficient 块的结构（已确认）

每个 Conv 层在 LCD 里对应一个块，块布局：

```
+0x00  u32 plane_size[4]     ; 四个 plane 的字节数（通常相等，64 B 对齐）
+0x10  48 B 保留（全 0）
+0x40  plane 0 数据
       plane 1 数据
       plane 2 数据
       plane 3 数据
```

判定方法（可复现）：`64 + sum(plane_size[0..3]) == block_size`，654 个块里恰好 123 个满足；且这 123 个正好是整个文件里"随训练权重变化"的块（§6）。

实例（块 1，位于 LCD 内偏移 0x40；hex 偏移为相对 LCD 的偏移，layer 1 的权重）：

```
0040  00 02 00 00 00 02 00 00 00 02 00 00 00 02 00 00   plane_size = 512×4
0050  00 00 00 00 ...（48 B 0）
0080  02 0c 00 d1 29 ae 00 00 40 87 16 6a 96 67 00 00   ← plane0 数据
0090  a8 a1 86 1a 75 af 0a 00 00 70 12 44 1d 6b e5 e6
```

- 块 1：4×512 B；块 2：4×704 B；块 3：4×448 B；最大的块 44：4×9664 B（38,720 B）。
- 123 个 coefficient 块合计 **1,041,728 B**（1st）/ 1,040,960~1,042,560 B（其余），即约 **1.04 M 个系数**——和 NanoDet 量级（~1 M 参数）吻合。

### 4.2 四个 plane 是什么（推断）

- 4 个 plane 大小几乎相等：1st 的 123 个块里，**108 个四等分**、13 个有 2 种大小、2 个是 `(a,b,a,b)` 交错，差都是 64 B 的对齐量。
- 最自然的解释：**按输出通道 4 等分**（每个 plane 存 1/4 输出通道的系数），这与 VIP 硬件的并行度/对齐一致；`(a,b,a,b)` 是通道数不能被 4 整除时的余数分组。
- 未解：plane 内部是按 `[kh][kw][in_ch][out_ch/4]` 还是硬件特有的交织顺序——需要 VIP 编程手册或编译器。

### 4.3 关键发现：系数是**变长（压缩）编码**，不是定长 int8 张量

这是本次逆向最重要的负面结论，证据：

- 2nd 与 5th 是**同一架构、同样 169 层、op 表逐字节相同**（diff 0.00%）、patch 表也逐字节相同，但它们的 coefficient plane 大小有 12 个块不同：
  - 块 22：2nd `(1152,1152,1152,1216)` vs 5th `(1216,1216,1216,1216)`
  - 块 49：2nd `(2560,2496,2560,2560)` vs 5th `(2560,2560,2560,2560)`
  - 块 73：2nd `(704,704,704,704)` vs 5th `(704,640,704,704)`
- 差异**永远是 64 B 的整数倍**（对齐单位），说明"打包后长度 → 向上取整到 64"；打包长度本身随权重数值变化。
- 也就是说：**同一层的形状固定，但编码后的字节数会变**。定长 int8 布局不可能出现这种现象。

### 4.4 系数的字节统计（说明它确实是量化权重）

对 1st 的全部 123 个 coefficient plane（去掉 64 B 头）统计：

- 总字节 1,033,856；均值 116.1；标准差 51.5；零值占 5.9%。
- 直方图峰值在 0（5.9%）与 128（约 2%），其余近似单峰分布（0x60–0xB0 为主）——典型的"int8 量化权重（有符号，围绕 0）+ 打包/填充"形态。
- 用 FFT 算自相关：**lag=10 与 lag=20 有明显峰（0.35）**，lag=2 也有 0.28；说明某些层（尤其大层）内部存在 10 字节的记录节律（可能是 6+4 或 8+2 的子结构），但并非所有层都一样，尚不能还原成通用格式。

### 4.5 量化参数在哪

1. **I/O 量化**（可直接读）：输出描述符 `quan_format=2`（AFFINE_ASYMMETRIC），
   `real = (q − tf_zerop) × tf_scale`：

   | 模型 | tf_scale | tf_zerop | fixed_pos | 反量化区间(q=0..255) |
   |---|---|---|---|---|
   | 1st | 0.018304 | 80 | −58 | −1.46 … 3.20 |
   | 2nd | 0.022709 | 125 | 32 | −2.84 … 2.95 |
   | 3rd | 0.025247 | 63 | 57 | −1.59 … 4.85 |
   | 4th | 0.021938 | 73 | 73 | −1.60 … 3.99 |
   | 5th | 0.018018 | 79 | 30 | −1.42 … 3.17 |
   | 6th | 0.018290 | 88 | −37 | −1.61 … 3.05 |
   | 7th | 0.021368 | 74 | −49 | −1.58 … 3.87 |

   （输入 `quan_format=0`、`tf_scale=1.0`，即网络直接吃 0..255 的 uint8。）
2. **逐层量化参数**：在 NN 命令里。对比 2nd vs 5th（同架构、op 表相同）发现每条 NN 命令**恰好只有 4 个字节变化**，位置固定在命令内 `+11 / +63 / +71 / +88`，且是 8 位量：
   - 例：2nd 命令 0 的 `+63=8, +71=96, +88=135, +11=0xBD`；5th 对应 `2 / 23 / 127 / 0xC1`。
   - `+63` 取值 1..15（像指数/移位），`+71` 0..255，`+88` 79..191，`+11` 164..205（像尾数/偏置）。
   - 推断：这是 VIP 的定点/仿射量化参数（每 op 一组），随训练权重的动态范围而变。**具体位域格式未解**。
3. **TP 命令**里只有很少的字节随模型变化（0.58%），主要是形状/地址类信息。

### 4.6 权重布局小结

| 问题 | 结论 | 置信度 |
|---|---|---|
| 权重在哪个段 | LCD（0x39F00 起，~1.1 MB） | 确认 |
| 如何定位单层权重 | LCD_table 第 k 个 coefficient 块 ↔ 第 k 个 Conv 层 | 强推断（123=123，顺序一致） |
| 块内结构 | 64 B 头（4×plane_size）+ 4 个 plane | 确认 |
| 系数编码 | 变长/压缩、数据相关、64 B 对齐 | 确认（同架构不同权重尺寸会变） |
| 系数数值类型 | int8 量化（去 0 均值），具体 packing 未解 | 部分 |
| 逐层 scale/zerop | 在 NN 命令 4 个字节里，位域未解 | 部分 |
| 输出反量化 | affine uint8，参数已读出 | 确认 |

---

## ⑤ 输入/输出格式

### 5.1 输入（2 路）

| # | 名字 | dim_count | dims | data_format | quant | 说明 |
|---|---|---|---|---|---|---|
| 0 | `input[0]` | 4 | `[320, 256, 1, 1, 1, 1]` | 2 = UINT8 | NONE(0)，scale=1.0 | NV12 的 **Y 平面** 320×256 |
| 1 | `input[1]` | 4 | `[320, 128, 1, 1, 1, 1]` | 2 = UINT8 | NONE(0)，scale=1.0 | NV12 的 **UV 平面** 320×128（每 2×2 一个 UV 对） |

输入实拍（0x208）：

```
0208  04 00 00 00 40 01 00 00 00 01 00 00 01 00 00 00   dim_count=4 dims=[320,256,1,...]
0218  01 00 00 00 01 00 00 00 01 00 00 00 02 00 00 00   data_format=2(UINT8)
0228  00 00 00 00 00 00 00 00 00 00 00 00 00 00 80 3f   quant=0 tf_scale=1.0
0238  00 00 00 00 69 6e 70 75 74 5b 30 5d 00 00 00 00   tf_zerop=0 "input[0]"
```

预处理由第 0 层完成：
`com.vivantecorp.extension.evis.pre_process_nv12_copy_U8toU8`（type=1 的 SH/PPU 操作，state 块 1080 B 的寄存器序列）。
它把 NV12 的 Y/UV 拷贝/重排成网络要的布局；网络内部第一层自己完成归一化（输入 quant=1.0，说明不做 IO 反量化，直接把 0..255 当数值）。

### 5.2 输出（1 路）

| 名字 | dim_count | dims | data_format | quant | scale | zerop |
|---|---|---|---|---|---|---|
| `uid_1_out_0` | 3 | `[N, 1680, 1, 1, 1, 1]` | 2 = UINT8 | 2 = AFFINE | 0.0183~0.0252 | 63~125 |

- `N = 1(obj) + 4(box) + C(class)`：N=9（4 类）/8（3 类）/7（2 类）。
- `1680 = 40×32 + 20×16 + 10×8`：320×256 输入在 stride 8/16/32 三个检测头上的锚点总数（三尺度 FPN）。
- 输出总字节数 = N × 1680（如 1st = 15,120 B）。
- **报告 134 里写的"3×N×1680"其实是把 `dim_count=3` 当成了维度**；实际张量是 3 维、形状 `[N,1680,1]`，没有额外的"3"。
- 布局：属性在前、锚点在后（C-major：先 9 个属性通道，每个通道 1680 个值），NCHW 语义。`data_type=0`（TENSOR）。
- 后处理（sigmoid/NMS/阈值）不在模型里，由 compress_pr 的 `iefw` / `IAN_ObjectDetector` 软件完成（`DetectionOutputLayer` 那套名字属于 CEVA CDNN，不在这里）。

---

## ⑥ 差分分析的统计结果

### 6.1 逐段差异（相对 1st，单位 %）

| 对比 | 总体 | input | output | layer | op | LCD_table | **LCD** | nn_ops | tp_ops | patch |
|---|---|---|---|---|---|---|---|---|---|---|
| 1st vs 2nd | 78.39 | 0.00 | 7.76 | 0.00 | 5.91 | 57.11 | **95.98** | 55.97 | 39.32 | 21.92 |
| 1st vs 3rd | 78.36 | 0.00 | 7.76 | 0.00 | 2.39 | 57.20 | **95.99** | 55.92 | 39.37 | 21.92 |
| 1st vs 4th | 78.33 | 0.00 | 7.76 | **3.94** | 37.33 | 90.00 | **96.35** | 60.63 | 36.09 | 12.33 |
| 1st vs 5th | 78.40 | 0.00 | 7.76 | 0.00 | 5.91 | 57.11 | **96.00** | 55.90 | 39.32 | 21.91 |
| 2nd vs 3rd | 71.56 | 0.00 | 4.31 | 0.00 | 3.58 | 24.76 | **93.15** | 3.86 | 0.58 | 0.00 |
| 2nd vs 5th | 70.71 | 0.00 | 4.31 | 0.00 | **0.00** | 3.37 | **92.35** | 3.63 | 0.58 | **0.00** |
| 5th vs 6th | 71.95 | 0.00 | 4.31 | 0.00 | **0.00** | 12.53 | **93.88** | 3.54 | 0.54 | **0.00** |

读法：
- **头的 input_table 7 个模型逐字节相同**；output_table 只差量化参数与名字（4~8%）。
- **layer_table 除 4th 外完全相同**（4th 从 layer 101 起架构不一样：Concat→Conv，168 层）。
- **operation/patch 表在 2nd/3rd/5th/6th/7th 之间几乎完全相同**（op 0%、patch 0%）：说明这几份是同一架构的不同训练权重。
- **LCD 永远 90%+ 不同**：权重全变。
- nn_ops 差 3.5~4%（=§4.5 的 4 字节量化参数），tp_ops 只差 0.5%（形状类）。

### 6.2 全部 7 个模型逐字节相同的区域

- 完全相同字节 259,749 / 1,441,792 = **18.02%**。
- 最长的相同段：
  - `0x147580–0x160000`：0xFF 填充（100,992 B）
  - `0x032260–0x0350E4`：layer 表尾部 + op 表头部
  - `0x000321–0x002163`：output 描述符名字起、input 表、layer 表前 101 条
  - `0x000051–0x00015C`：网络名前半 + feature_db
- "相同的都是结构与常量，不同的是权重与量化参数"——这条结论在字节层面成立。

### 6.3 差异图

`work/vpmn\diffmap_vs_1st.png`：7 行（模型）× 352 列（每列 4 KiB 块），亮度 = 与 1st 的差异率。可见：
- 前 ~0x39F00（结构/表）大片黑（相同）；
- 0x040000 之后（LCD 权重区）几乎全白。
- 4th 在 0x2163（layer 101 的记录名）就开始出现结构性差异——它的第 101 层是 Conv，其他模型是 Concat，所以 4th 是**另一套 head**（168 层）。

### 6.4 尾部

7 个文件尾部都是 0xFF 填充（从 LCD 结束到 0x160000），长度 100,992~111,808 B 不等；这是 flash 组件槽位 `0x160000` 的补白，不是数据。

---

## ⑦ 联网找到的公开资料

| 资料 | 作用 | 链接 |
|---|---|---|
| TIM-VX（VeriSilicon 官方开源） | **NBG v1 解析器与结构体定义**，`NBG_FORMAT_VERSION = 0x00010014` 与我们的文件完全对上 | https://github.com/VeriSilicon/TIM-VX |
| `gc_vip_nbg_format.h` | `gcvip_bin_header_t` / `gcvip_bin_fixed_t` / `gcvip_bin_inout_entry_t` / `gcvip_bin_layer_t` / `gcvip_bin_operation_t` 字段定义 | https://github.com/VeriSilicon/TIM-VX/blob/main/include/tim/utils/nbg_parser/gc_vip_nbg_format.h |
| `nbg_parser.c` / `nbg_parser_impl.h` | 版本闸门、段读取顺序、各 version 的字段差异 | https://github.com/VeriSilicon/TIM-VX/blob/main/src/tim/utils/nbg_parser/nbg_parser.c |
| Insta360 Wave NPU 逆向（公开笔记） | 独立确认 `VPMN` 魔数 = VeriSilicon NBG；v2 头 48 B、v1 前缀表；`vip_lite.h` 公开头 | https://xaviergeerinck.github.io/insta360-custom-firmware/research/npu/format/field-map/ |
| 同上（NBG Explorer） | v2 段枚举（INPUT/OUTPUT/LAYER/OPERATIONS/LCD/NN/TP/PATCH/…），与 v1 的段顺序一一对应 | https://xaviergeerinck.github.io/insta360-custom-firmware/research/npu/format/ |
| Vivante/VIP9000 产品页 | EVIS = "Enhanced Vision Instruction Set"，VIP9000 的 NPU ISA 名称（解释了模型里 `com.vivantecorp.extension.evis.*` 前缀） | http://zsp.com/cn/IPPortfolio/VivanteVIP9000 |
| Radxa/Allwinner 文档 | Acuity Toolkit 生成 `.nbg` 的流程（`--pack-nbg-unify` / `--optimize VIP9000PICO_PID0XEE`） | https://docs.radxa.com/en/cubie/a5e/app-dev/npu-dev/cubie-acuity-sdk |
| CEVA CDNN 资料 | 说明 `hm_d_ddr` 里的 CDNN 是另一套（CEVA XM4/XM6），不是 VPMN | https://www.ceva-ip.com/blog/cdnn-generating-an-embedded-neural-network-at-the-push-of-a-button-2/ |

**公开资料给出的关键边界**：
- 现在能拿到的 Acuity/OVXLIB（2023 以后）默认生成 **NBG v2**（`0x00020000`）：48 B 头 + 子头 + 44 B 段头 + CRC，与 v1 **布局不兼容**；只有 2020–2022 年的老版 Acuity/VIPLite 才产 v1.x；
- v1 的最后一个版本就是 `0x00010014`（TIM-VX 与相机加载器都以此为上界）；
- 没有任何公开文档描述 **LCD 里 coefficient 的压缩编码**、NN/TP 命令的位域、`hw_target` 的 PID 编码表。

---

## ⑧ 能否替换模型的结论

### 8.1 三条路线逐条判

**路线 A：训练自己的模型 → 用 Acuity 编译 → 替换 flash 里的 hm_d_nw_*（推荐度：低）**
- 需要：① VeriSilicon Acuity/VIPLite 编译器（**非公开，需 NDA**）；② 该编译器要支持 **v1.14 输出**；③ `hw_target=0x84` 的 profile。
- 现实：公开的 Acuity 只产 v2（0x00020000）。相机加载器 `0xba8b08` 对 `version > 0x00010014` 直接 `b.hi` 拒绝，**v2 文件会加载失败**。
- 结论：**不可行**（除非拿到老版本 VIPLite SDK，且其 target 表里有 0x84）。

**路线 B：保持架构、只换权重（比如自己微调后重新量化）（推荐度：中，但难）**
- 容器无校验和（v1 无 CRC），理论上可以原地改字节。
- 但系数是**变长压缩**：plane 大小随权重变化（同架构不同训练会差 64 B 的整数倍），改权重必须重新打包；逐层 scale/zerop 又在 NN 命令的 4 个字节里（位域未解）。
- 结论：**原理可行，工程上需要先解出压缩编码 + 量化位域**；目前做不到"直接写回"。

**路线 C：不改权重，只改"行为"（阈值/后处理）（推荐度：高，但不是换模型）**
- 检测阈值、NMS、类别映射都在 ARM 侧 `iefw`/`IAN_ObjectDetector` 里（compress_pr），不在 VPMN 内；`hm_d_ddr` 的 CDNN 是另一套。
- 结论：要改检测行为，应该改 compress_pr 的后处理参数（或它的配置），而不是 VPMN。这是成本最低、风险最小的路线。

### 8.2 一句话

> **格式已经解到"能读、能定位每一层权重、能改 I/O 描述符"的程度，但"能写"还差两步：系数压缩编码 + 逐层量化位域。**
> 真要换模型，最短路径是搞到 **能输出 NBG v1.14、target 0x84 的 VIPLite/Acuity 工具链**；否则只能做"同架构权重替换"的逆向工程（先解 codec），或者放弃换模型、改后处理。

### 8.3 风险提示

- 7 个模型是 flash 组件（`hm_d_nw_1st..7th`），改坏会直接影响 AF 主体识别；没有校验和也意味着**改错不会被拦，只会在运行期出错**（甚至 NPU hang）。
- `pool.size`、`vip_sram.size`、op 数、LCD 块布局都是编译期算好的，改任何一个都要整体一致，不能只改一段。

---

## ⑨ 还缺什么

| # | 缺的东西 | 影响 | 可能的获取途径 |
|---|---|---|---|
| 1 | LCD coefficient 的压缩/打包编码 | 不能自己生成权重 | 逆向 libVIPlite.so（公开 BSP 里有 aarch64 版本）；或对同一层做"受控权重扰动 → 观察码流"实验 |
| 2 | NN 命令里 4 B 量化参数的位域 | 不能重算 scale | 同上；或用大量模型做统计拟合（值域 1..15 / 0..255 / 79..191 很有规律） |
| 3 | TP/NN 128/192 B 命令的完整位域 | 不能改形状/层数 | VIP 编程手册（NDA）或硬件仿真器 |
| 4 | `hw_target=0x84` 对应的 PID 表 | 不知道哪些工具链 target 可用 | Acuity 的 `--optimize` 列表 / VIPLite 源码里的 PID 枚举 |
| 5 | 能产 v1.14 的编译器 | 路线 A 的前提 | 老版本 VIPLite SDK（2020–2022 年，v1.14 时代） |
| 6 | `patch` 表的确切语义（20 B 还是 28 B） | 影响加载期重定位的理解 | 用公开的 `gcvip_bin_patch_data_entry_t` 对照 + 动态调试验证 |
| 7 | 各层真实的通道数/卷积核 | 无法做"同形状不同权重"的验证 | 从 TP/NN 命令解形状，或从权重块大小反推（被压缩干扰） |

---

## 附录 A：本次用到的工具（都在 `work/vpmn\`）

| 文件 | 作用 |
|---|---|
| `vpmn_full.py` | **主解析器**：解析 7 个模型，输出 header/sections/layers/ops/LCD 块/差异矩阵/PNG |
| `nbg_v1_parse.py` | 第一版解析器（保留作对照） |
| `diff_analyze.py` | 逐字节差分 + 段统计 + 4 KiB 熵/非零率扫描 |
| `html2txt.py` | 把下载的公开文档 HTML 转文本 |
| `vip_region.dis` | compress_pr 里 VIP 区域（0xba8c00–0xbaac00）的反汇编 |
| `nbg_loader.dis` | **NBG 加载器反汇编**（0xba8a50 入口 + 0xbaa820 头解析 + 0xbaa9b0 段表/版本闸门） |

产物：

| 文件 | 内容 |
|---|---|
| `header_fields.csv` | 7 个模型的头部字段逐项 |
| `sections.csv` | 每个模型每个段的 offset/size/md5/是否与 1st 相同/熵 |
| `layers_1st.csv` | 169 层：类型/id/count/uid/对应 coefficient 块 |
| `ops_1st.csv` | 510 条操作：type/index/layer/state/patch |
| `lcd_blocks_1st.csv` | 654 个 LCD 块：offset/size/类型/4 个 plane/对应 Conv 层 |
| `diff_matrix.csv` | 21 对模型的段级差异率 |
| `vpmn_summary.json` | 全部结构化结果（含 I/O、feature_db、尾部） |
| `diffmap_vs_1st.png` | 差异热图（7×352） |
| `coef_block_44.png` | 最大 coefficient 块（38,720 B）的字节灰度图（128 px 宽） |

依赖：Python 3.12（`<workspace>/.venv`）、numpy、capstone（反汇编用）。PNG 用纯 zlib 手写，无 matplotlib/PIL 依赖。

## 附录 B：关键证据片段

**B.1** `0xbaa8b8`（compress_pr，文件偏移 = VA − 0x11CA36000）：

```
00baa8b8: ldr  x0, [x24, #0xbb0]    ; *0xbaabb0 -> "VPMN"
00baa8bc: ldrsb w23, [x20, x0]      ; magic[i]
00baa8a4: cmp  w0, w23
00baa8a8: b.ne #0xbaa8f0            ; -> 返回 -3
```

**B.2** 版本闸门 `0xba8af8`：

```
00ba8af8: mov  w0, #0x14
00ba8afc: movk w0, #1, lsl #16      ; 0x00010014
00ba8b00: ldr  w1, [x19, #8]
00ba8b04: cmp  w1, w0
00ba8b08: b.hi #0xba8ad4            ; 拒绝更高版本
```

**B.3** 段读取顺序 `0xbaa9d0` 起：`input_table, output_table, layer_table, operation_table, LCD_table, LCD, nn_op, tp_op, sh_op, patch, layer_param, sw_op`，随后按版本读 `hw_init/ICD_table/ICD`（>0x1000B）、`ppu_param`（>0x1000D）——与 TIM-VX `nbg_parser.c` 完全一致。

**B.4** 输出描述符（1st，0x2F0）：

```
03 00 00 00 09 00 00 00 90 06 00 00 01 00 00 00
01 00 00 00 01 00 00 00 01 00 00 00 02 00 00 00
00 00 00 00 02 00 00 00 c6 ff ff ff c6 f2 95 3c
50 00 00 00 "uid_1_out_0"
→ dim_count=3, dims=[9,1680,1], UINT8, AFFINE, scale=0.018304, zerop=80
```

**B.5** coefficient 块头（LCD+0x40）：

```
00 02 00 00 00 02 00 00 00 02 00 00 00 02 00 00   plane_size = 512×4
（48 B 0）
02 0c 00 d1 29 ae 00 00 ...                        plane0 数据
```

## 附录 C：复现方法

```powershell
# 1) 解析 7 个模型，生成全部 CSV/JSON/PNG
<workspace>/.venv\Scripts\python.exe work/vpmn\vpmn_full.py

# 2) 差分统计
<workspace>/.venv\Scripts\python.exe work/vpmn\diff_analyze.py

# 3) 反汇编（需要 capstone；af_re 目录里有 adump.py）
cd work/af_re
<workspace>/.venv\Scripts\python.exe -c "import adump; adump.dump(0xba8a50,0xba8b30)"
<workspace>/.venv\Scripts\python.exe -c "import adump; adump.dump(0xbaa820,0xbaaa00)"
```

---

*报告完。所有"确认"级结论都有偏移 + hex + 反汇编三选二的证据；"推断"已明确标注。*
