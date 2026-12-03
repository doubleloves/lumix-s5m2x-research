# 271 — DNG 压缩器与 RAW 时的 JPEG 流程

> 对象：LUMIX DC-S5M2X（MC8223X）V2.7 明文组件
> 方法：静态字符串定位 + AArch64 反汇编 + 指针表/调用点核对；**未接真机、未拍实照**
> 口径：◆ = 代码/字符串直接证据；◇ = 由代码结构推断；○ = 未确认
> 配套原始证据：`local-work/dngjpeg/evidence.md`（本地，不发布）

---

## ① 一句话结论

| 假设 | 结论 | 一句话证据 |
|---|---|---|
| **A. 机内有 DNG 压缩器** | **成立（能力层），但不是 RW2 的压缩器** | raw worker 有 `raw_compress==4 → prefab 0x18` 的 DNG 分支 + `STL_DNG_RAW_ENCODE`；但 RW2 实际走 RCM/pana8，且没有 DNG 拍摄菜单/写出链路 |
| **B. 拍 RAW 走完整 JPEG 流程** | **RAW 主数据：不成立；预览/缩略图：成立** | raw 主数据走独立 raw worker/RCM；但 still recorder 带 `StcRecThumbInfo`、存在独立 JPEG 记录器，RAW 文件的内嵌预览走 YC→JPEG |

**假设 A（机内有 DNG 压缩器）：成立，但要限定。**

- **成立的部分（◆）**：机内确实有 DNG 编码能力。ISP 前端 raw worker（`Isp_Front_raw_worker_task`，任务入口 `0x1_1D7B9E80`）里有一个**按 destination `raw_compress == 4` 分叉的 DNG 分支**：目标格式为 DNG 时选 prefab `0x18`（编码），否则 `0x19`；DNG 分支按 **16-bit 样本**校验输出行偏移。worker 同时有 `output:raw.dng`（编码）与 `input:raw.dng`（解码）两套日志，另有 `STL_DNG_RAW_ENCODE / STL_DNG_RAW_DECODE / COMPRESSED_DNG / DNG_%u`。
- **不成立的部分（◆/◇）**：S5M2X 正常拍照写出的 **RW2 不是 DNG/lossless JPEG**。RW2 的 raw 压缩走的是松下自有 **RCM**（Raw CoMpression，外部解码器称 pana8 / RawFormat 8）——代码里的 `Isp_common_RcmEncEnd/RcmDecEnd`、`STL_RCM_RAW_DECODE`、`raw.rcm.div_num_h/v` 分块结构都指向它。
- **本机是否真的用 DNG 拍照（○）**：没有找到 DNG 拍摄菜单项、没有找到 DNG 文件写出路径；运行时 SMU 统计里 `RAW_DNG` 池 **0 次分配**，而 `RAW_RCM` 池有 **2×100 MiB**。DNG 分支更像**共享平台/其他机型留下的休眠能力**，S5M2X 照片路径大概率没走。

**假设 B（拍 RAW 时走完整 JPEG 流程）：不成立（就 RAW 像素而言）；但“RAW 时跑 JPEG 预览/缩略图”成立。**

- **RAW 像素本身没有进 JPEGC（◆ 字符串 + ◇ 调用关系）**：raw 走独立的 ISP 前端 raw worker（B2B 之后分出）；raw worker 的消息表/日志里只有 `raw.dng`/`raw.raw`/`raw_compress`，没有 JPEG 编码调用。RAW 主数据由 RCM（或 DNG 分支）编码后交给文件层。
- **但 RAW 拍摄确实会跑色彩/YC 前端并生成 JPEG 缩略图/预览（◆ 符号 + ◇ 行为）**：still capture 同时有 `SFW_FrontStillBuf_AllocCapturingRawBuffer` 和 `...AllocCapturingYcBuffer`，写文件层有独立的 `WriteRawData` / `WriteYcData`，still recorder 的 `setRecDescriptor(..., const StcRecThumbInfo&, ...)` 明确带缩略图信息，另有 `StcWrapperVclJpegRec` / `jpeg_header.c` / `CE_JPEG_Encode_Start`。
- **结论**：用户看到的“RAW 也走 JPEG”最可能是**预览/缩略图 JPEG**（RW2 容器里的 embedded JPEG），不是 RAW 主图被 JPEG 编码。若把“完整流程”理解为“整条色彩管线 + 预览 JPEG”，则**部分成立**；若理解为“RAW 数据经过 JPEG 编解码”，则**不成立**。

---

## ② DNG 相关字符串/代码的搜索结果

### 2.1 材料纠正

任务材料里写的 `local-work/unpacked\program\`（8 个子镜像）在当前解包目录中**不存在**。实际布局是：

```
local-work/unpacked\
  others\05_program\       05_program.bin（46,923,776 B，8 子镜像容器）
  others\06_compress_pr\   06_compress_pr.bin（16,777,216 B，LZ4）
  rtos\、kernel\、uboot\、rootfs0\、rootfs1\、dtb\、image7\、others\
local-work/program_decomp\sub\   8 个子镜像的落盘结果
```

- 8 个子镜像 = `00_rtos / 01_linux_entry / 02_uboot / 03_kernel / 04_devicetree / 05_rootfs_slram0 / 06_rootfs_slram1 / 07_image7`，**不含 compress_pr**。
- `compress_pr` 是 UPD 的第 06 个组件，LZ4 解压后才是 `compress_pr_app.bin`（36,160,000 B）。本文的 app 地址都用 `VA = 0x1_1CA36000 + file_offset`。
- rootfs（`rootfs0\tree` / `rootfs1\tree`）里 **没有** DNG 字符串；DNG 相关字符串集中在 RTOS 侧的 app 与 postboot3/postboot5。

### 2.2 `compress_pr_app.bin` 里的 DNG 字符串

| 字符串 | file offset | VA | 含义 |
|---|---:|---:|---|
| `COMPRESSED_DNG` | 0x1D19C48 | 0x1_1E74FC48 | compress-format 枚举值（紧邻 `COMP_50_00`/`COMP_75_00`） |
| `raw_compress = %d (0:uncomp, 4:dng)` | 0x21A4E90 | 0x1_1EBDAE90 | raw 编码格式参数，4=DNG |
| `output:raw.dng.address_lsi` | 0x21A4B60 | 0x1_1EBDAB60 | DNG 编码输出缓冲 |
| `input:raw.dng.address_lsi` | 0x21A4C50 | 0x1_1EBDAC50 | DNG 解码输入缓冲 |
| `STL_DNG_RAW_ENCODE` | 0x2187888 | 0x1_1EBBD888 | still 管线的 DNG raw 编码 usecase |
| `STL_DNG_RAW_DECODE` | 0x21878A0 | 0x1_1EBBD8A0 | still 管线的 DNG raw 解码 usecase |
| `DNG_%u` | 0x20B3630 | 0x1_1EAE9630 | `sfw_imgfilter_V11.c` 的 DNG 图像缓冲名 |
| `RAW_DNG` | 0x20B6318 | 0x1_1EAEC318 | SMU 内存属性名 |
| `Isp_Front_raw_worker_task` | 0x21A4A40 | 0x1_1EBDAA40 | raw worker 任务名 |
| `Isp_Front_raw_worker_GetPrefabId` | 0x21A4A80 | 0x1_1EBDAA80 | 按 raw_compress 选 prefab 的函数 |
| `Isp_Front_raw_worker_Main` | 0x21A4A60 | 0x1_1EBDAA60 | raw worker 主函数 |
| `isp_front_raw_worker_CheckParam` | 0x21A4AC8 | 0x1_1EBDAAC8 | 参数检查 |

### 2.3 没有找到的东西（明确说）

在 `compress_pr_app.bin` 里**没有**：

- `DNGVersion` / `DNGPrivateData` / `Adobe` / `.dng` 扩展名 / `TIFF` / `IIU\0` / `II*\0`
- `LJPEG` / `SOF3` / `lossless` / `Huffman`
- 标准 JPEG/DNG lossless DC Huffman 码长表（`00 01 05 01 01 01 01 01 01 00 ...`）
- DNG 文件写出路径、DNG 菜单/UI 字符串

> 这说明：**没有“软件 LJPEG 编码器 + DNG 容器写出”这一整套东西**。DNG 能力是 ISP 前端 raw worker 的一个“格式模式”，位流大概率由 RCM/ISP 硬件产生（◇）。

### 2.4 `postboot3` / `postboot5` 里的 DNG

这两个是 RTOS 空间的 LOAD 容器（共享平台文件/网络/编解码层）。它们**认识** DNG，但不是“拍照写 DNG”：

| 组件 | file offset | 字符串 | 读法 |
|---|---:|---|---|
| postboot3 | 0x56F940 | `StcStandardControllerRecStl::setRecDescriptor(..., const StcRecThumbInfo&, bool)` | still recorder 带缩略图信息 |
| postboot3 | 0x583B90 | `StcWrapperVclJpegRec::setStartParam` | JPEG 记录器封装 |
| postboot3 | 0x577D68 | `StcBufferJpegRec::createFileInfo` | JPEG 缓冲/文件信息 |
| postboot3 | 0x592B20-0x592E08 | `.RAW / .RW2 / .JPG / .DNG` 扩展名表 | 文件层认识 DNG（可能是回放/导入/命名） |
| postboot5 | 0x119A10 | `/DO%s.DNG`（同表有 `/DO%s.RW2`、`/DO%s.RAW`…） | 网络浏览 worker 的文件名模板（`netapl_worker_wlv_play_browse.c`） |
| postboot5 | 0x139200 / 0x139220 | `<format>dng_jpeg</format>` / `<format>dng</format>` | LUMIX Sync 内容列表的格式标签 |
| postboot5 | 0x15F9E8 / 0x160450 | `jpg_dng` / `l_dng / m_dng / s_dng` | PTP/拍摄格式枚举里的 DNG 名称 |
| postboot5 | 0x13D450 / 0x13D588 | `menu_item_id_quality_raw_fine` / `menu_item_id_raw_bit` | RAW+JPEG 画质/位深菜单项（共享菜单；S5M2X 手册只列 FINE/STD./RAW+FINE/RAW+STD./RAW，无 DNG） |

> 官方 S5M2X 说明书（[影像画质](https://eww.pavc.panasonic.co.jp/dscoi/DC-S5M2X/html/DC-S5M2X_DVQP3004_twn/0031.html)）：静态图像文件格式 = JPEG / RAW，画质 = FINE / STD. / RAW+FINE / RAW+STD. / RAW；**没有 DNG**。这也说明 `quality_raw_fine/standard` 是“RAW+JPEG”的组合档，不是“RAW 压缩方式”。（◇ 外部核对）

> 结论：postboot3/5 的 DNG 属于**共享平台的格式枚举/网络浏览/PTP**层；找不到“DNG 拍摄 → DNG 文件”的完整链路。

---

## ③ lossless JPEG 的证据

### 3.1 软件侧：没有 LJPEG

`compress_pr_app.bin` 里没有 SOF3（`0xFFC3` 标记）、没有 `LJPEG`/`lossless`/`Huffman` 字符串、没有标准 DC 亮度/色度 Huffman 码长表。因此可以明确：

> **本机 app 里没有“软件 lossless JPEG 编码器”。**

### 3.2 硬件侧：DNG 是 raw 压缩前端的一种模式

关键代码在 `Isp_Front_raw_worker_GetPrefabId`（file 0xD81174，VA `0x1_1D7B7174`）：

```asm
0x1_1D7B7174  mov  w1, #0x19
0x1_1D7B7178  ldr  x0, [x21, #0x320]      ; request/raw_info
0x1_1D7B717C  ldr  w0, [x0, #0x18]        ; format.raw_compress
0x1_1D7B7180  cmp  w0, #4                 ; 4 = DNG
0x1_1D7B7184  mov  w0, #0x18
0x1_1D7B7188  csel w0, w0, w1, eq          ; DNG ? prefab 0x18 : 0x19
0x1_1D7B718C  strh w0, [x21, #8]
...
0x1_1D7B71A8  ldrh w0, [x21, #8]
0x1_1D7B71AC  cmp  w0, #0x18
0x1_1D7B71B0  str  x22, [x21, #0x10]
0x1_1D7B71C0  b.eq #0x1_1D7B7488          ; prefab 0x18 = DNG 专用分支
```

DNG 分支 `0x1_1D7B7488` 先做：

```asm
ldr w6, [x22, #0x158]        ; lineoffset_byte
ldr w5, [x22, #0x15c]        ; width
add w0, w5, #0x1f
and w0, w0, #0xffffffe0
cmp w6, w0, lsl #1           ; lineoffset == align(width, 32) * 2
b.eq ...
```

**按 16-bit 样本校验行偏移**（每像素 2 字节）是 lossless JPEG/DNG 的典型布局：DNG 的 LJPEG 用 16-bit 精度存 12/14-bit 样本。这说明 prefab 0x18 不是普通 raw copy，而是 16-bit DNG 路径（◇ 具体位流由硬件产生）。

**方向补充（◇ 强推断）**：`GetPrefabId` 把 `request+0x40` 存到 `ctx+0x318`（source raw），把 `request+0x48` 存到 `ctx+0x320`（destination raw）。同函数里 source 的 `raw_compress` 从 `ctx+0x318 + 0x30` 打印（file 0xD80524，行 0x12b，前面紧跟 `source_raw`），而 prefab 选择读的是 `ctx+0x320 + 0x18`（destination）。所以 **0x18 是“目标格式为 DNG”时的编码 prefab**，不是解码；解码方向在 worker 里走 `input:raw.dng → output:raw.raw` 的另一条日志/分支。

> 注：`GetPrefabId` 函数体从 file 0xD80380 开始（函数名指针在 0xD80358），prefab 选择点 0xD81174 只是它的后半段；`GetPrefabId` 是本 worker 的“按格式选 prefab”函数（◆ 函数名/位置，◇ 方向推断）。

### 3.3 RCM：RW2 的真实压缩

| 证据 | 位置 | 说明 |
|---|---|---|
| `Isp_common_RcmEncEnd` / `Isp_common_RcmDecEnd` | VA `0x1_1EBC5C18` / `0x1_1EBC5C30` | RCM 硬件编码/解码结束回调 |
| `IM_STAT_RCM_Control_RcmMode` | VA `0x1_1EBC5AAF` | RCM 模式控制（encode/decode/DNG?） |
| `iefw_isp_common_rcm.c` | file 0x218F9E0 | RCM 驱动源码 |
| `STL_RCM_RAW_DECODE` | VA `0x1_1EBBD870` | still 管线的 RCM raw 解码 usecase |
| `isp_Front_rcm_worker_Main` | VA `0x1_1EBDB268` | RCM worker 主函数（`ISPFRCM` 任务入口 `0x1_1D7BEA70`） |
| `sts = %s, div_num_h = %d` | VA `0x1_1EBDB320` | RCM 分块参数 |
| `sts = %s, targetStripNum = %d` | VA `0x1_1EBDB370` | RCM 条带数 |
| `raw.rcm.div_num_h/div_num_v/address_lsi[y][x]` | file 0x1D29E18 起 | 压缩 raw 的分块（tile）结构 |
| `vRecTest_RawDevelopment_DecodeRcm` | — | 机内 RAW 开发测试用 RCM 解码 |
| SMU `RAW_RCM` 0x22 | 2×100 MiB @ `0x4_80000000` | RAW 压缩工作缓冲，实际分配 |

> 结构上：front raw worker 把 raw 写到 DRAM（destination `raw_compress=0`，prefab 0x19），再由 `ISPFRCM` worker 按 `div_num_h/targetStripNum` 分块压成 RCM；RW2 文件层拿 RCM 位流。这条链与“`RAW_RCM` 2×100 MiB 实际分配、`RAW_DNG` 0 分配”一致（◇）。

外部旁证（◇）：

- [FFmpeg `libavcodec/rw2dec.c`](https://www.ffmpeg.org/doxygen/trunk/rw2dec_8c_source.html)：S1II/S5II/GH6 的 RW2 是 **RawFormat 8**，与 LibRaw `pana8.cpp` 逐位一致；解的是松下自有量化压缩，不是 LJPEG。
- [dpreview 讨论](https://www.dpreview.com/forums/threads/s5-ii-and-lightroom.4695527/)：S5M2 RW2 约 28–31 MB（24MP），明显是熵编码后的尺寸，而不是 14-bit 未压缩的 ~43 MB。
- [lightcraft PR #215](https://github.com/storytold/lightcraft/pull/215)：RW2 raw format 4 的块结构（0x4000 块、2-bit scale + 8-bit codes），与 pana8/RCM 一致，不是 JPEG。

> 因此：**DNG 压缩器存在，但不是 RW2 的压缩器。** RW2 的 raw 位流 = RCM/pana8，DNG 是同一前端上的另一种模式。

---

## ④ RAW 拍摄时的管线（和 JPEG 对比）

### 4.1 两条分支

```
拍照（still）：
  传感器 → SRO → B2B（黑电平/坏点）
                    ├─ raw worker → raw buffer（destination raw_compress 0:uncomp / 4:dng）
                    │                 ├─ 0 → RCM worker（div_num_h/targetStripNum）→ RW2（pana8）
                    │                 └─ 4 → DNG encode（prefab 0x18，16-bit LJPEG 风格）
                    └─ B2R → R2Y → CNR → IPU → RSZ → YC buffer → JPEGC（主图或缩略图）
```

- `SFW_FrontStillBuf_AllocCapturingRawBuffer`（VA `0x1_1EAE09B8`）与 `SFW_FrontStillBuf_AllocCapturingYcBuffer`（VA `0x1_1EAE09E8`）是并排的两个分配函数，说明 still capture 的缓冲层同时准备 raw 与 YC。
- 写文件层有两套 API：`[WriteRawData (Input)]`（VA `0x1_1E75F761`）与 `[WriteYcData (Input)]`（VA `0x1_1E760511`），结构完全分开。
- front raw worker 只负责 raw→raw/DNG；RCM 压缩由独立任务 `ISPFRCM`（入口 `0x1_1D7BEA70`，消息 `div_num_h/targetStripNum`）完成，所以正常 RW2 不需要 DNG 分支。
- JPEG 编码在另一条线：`CE_JPEG_Encode_Start`（`ce_jpeg.c`，VA `0x1_1EB9F4FE`）、`JPEG` 任务入口 `0x1_1D4ECAE0`（236-b），以及 postboot3 的 `StcWrapperVclJpegRec` / `StcBufferJpegRec`。

### 4.2 那为什么“拍 RAW 像走了 JPEG”？

因为 still recorder 确实为 RAW 文件准备**缩略图/预览**：

- postboot3 `StcStandardControllerRecStl::setRecDescriptor(..., const StcRecThumbInfo&, bool)`（file 0x56F940）——still 记录描述符里带 `StcRecThumbInfo`。
- postboot3 `StcWrapperVclJpegRec::setStartParam`（file 0x583B90）——JPEG 记录器封装。
- app 里 `jpeg_header.c`（VA `0x1_1E7F0A68`）与 `Exif` 相邻，说明 EXIF/JPEG 头构造器存在。
- `rec_cam_rawheader.c`（VA `0x1_1EAD2888`）的静态表把 `MANUFACTURE_NAME` 映射到 `"Panasonic"`、`CCDFORMAT_NAME` 映射到 `"VENUS 12bit CCD IMAGE"`，是 RW2/PANA 私有头的构造器。

所以最合理的解释（◇）：

> 拍 RAW 时，主图 raw 走 raw worker/RCM；同时相机用同一套 YC 前端生成一张**缩略图/预览 JPEG**（RW2 里嵌的那张），供回放、LUMIX Sync、相机内 RAW 开发预览用。用户看到的“JPEG 流程”是这张预览图，不是 RAW 主图。

### 4.3 另一个易误读的字符串

`filter_prm->sGrainInfo.bRawInJpeg`（file 0x20B0ADA）是“颗粒效果”参数（RAW 在 JPEG 里如何应用颗粒），**不能**当作“RAW 走 JPEG”的证据。

---

## ⑤ 关键技术发现（地址级）

### 5.1 DNG 分支（核心）

| 项 | 地址 |
|---|---|
| `Isp_Front_raw_worker_GetPrefabId` 函数体 | file 0xD80380（函数名指针在 0xD80358） |
| 其中 prefab 选择点 | file 0xD81174 / VA `0x1_1D7B7174` |
| `raw_compress` 字段（destination） | `[dest_raw_info + 0x18]`，即 `[ctx+0x320]+0x18` |
| `raw_compress` 字段（source） | `[source_raw_info + 0x30]`，即 `[ctx+0x318]+0x30` |
| DNG prefab | `0x18`（destination=DNG，编码）/ `0x19`（其它） |
| DNG 专用分支 | VA `0x1_1D7B7488`（16-bit lineoffset 校验） |
| `ISPFRAW` 任务入口 | VA `0x1_1D7B9E80`（pri 27；236-b 已列） |
| `ISPFRCM` 任务入口 | VA `0x1_1D7BEA70`（pri 27；236-b 已列） |

`[raw_info + 0x18]` 就是 `raw_compress`，这一点有独立证据：raw worker 的 dump 函数在 file 0xD8213C–0xD82160 用**同一偏移**取字段并打印成 `raw_compress`：

```asm
0xD8213C  ldr  x0, [x20, #0xcf0]
0xD82140  mov  w3, #0x13c
0xD82144  ldr  w1, [sp, #0x78]
0xD82148  ldr  x0, [x0, #0x320]
0xD8214C  ldr  w4, [x0, #0x18]        ; 这里打印为 raw_compress
0xD82150  adrp x0, #0x11d7b9000
0xD82154  ldr  x2, [x0, #0xcc8]
0xD82158  adrp x0, #0x11d7b9000
0xD8215C  ldr  x0, [x0, #0xda0]       ; "raw_compress = %d (0:uncomp, 4:dng)"
0xD82160  blr  x5
```

所以 `0x1_1D7B717C` 读的 `[x0+0x18]` 与日志里的 `raw_compress` 是**同一个字段**（◆）。

### 5.2 DNG 格式枚举

`COMPRESSED_DNG` 在 compress-format 枚举中紧邻 `COMP_50_00`/`COMP_75_00`。按枚举顺序推断：

```
... COMP_56_25(1) / COMP_62_50(2) / COMP_50_00(3) / COMPRESSED_DNG(4) / COMP_75_00(5) ...
```

这与 raw worker 里的 `4:dng` **数值一致**（◇ 枚举起点按 0 计）。

### 5.3 SMU 内存：DNG 池未用

| attr | 名字 | 运行时分配 | 地址 |
|---:|---|---:|---|
| 0x22 | `RAW_RCM` | 2 × 100 MiB | `0x4_80000000` / `0x4_86400000` |
| 0x23 | `RAW_DNG` | **0** | — |

（数据来自 255/260 报告的运行态统计；说明该次启动里 DNG 路径没有分配工作缓冲。）

### 5.4 预览/缩略图链路

| 项 | 地址 |
|---|---|
| `SFW_FrontStillBuf_AllocCapturingRawBuffer` | VA `0x1_1EAE09B8` |
| `SFW_FrontStillBuf_AllocCapturingYcBuffer` | VA `0x1_1EAE09E8` |
| `[WriteRawData (Input)]` | VA `0x1_1E75F761` |
| `[WriteYcData (Input)]` | VA `0x1_1E760511` |
| `bNeedRawNR` / `[sCCD_WNR_INFO]` | VA `0x1_1EAE8E3F` / `0x1_1EAE9078` |
| `rec_cam_rawheader.c` / `MANUFACTURE_NAME` / `VENUS 12bit CCD IMAGE` | VA `0x1_1EAD2888` / `0x1_1EAD28A0` / `0x1_1EAD28D8` |
| `jpeg_header.c` | VA `0x1_1E7F0A68` |
| `CE_JPEG_Encode_Start` | VA `0x1_1EB9F4FE` |

### 5.5 postboot 侧（file offset）

| 组件 | 项 | file offset |
|---|---|---:|
| postboot3 | `StcStandardControllerRecStl::setRecDescriptor(..., StcRecThumbInfo&, bool)` | 0x56F940 |
| postboot3 | `StcWrapperVclJpegRec::setStartParam` | 0x583B90 |
| postboot3 | `StcBufferJpegRec::createFileInfo` | 0x577D68 |
| postboot3 | 扩展名表 `.RW2` / `.DNG` | 0x592B28 / 0x592E08 |
| postboot5 | `/DO%s.DNG`（网络浏览模板） | 0x119A10 |
| postboot5 | `<format>dng_jpeg</format>` / `<format>dng</format>` | 0x139200 / 0x139220 |
| postboot5 | `jpg_dng` / `l_dng/m_dng/s_dng` | 0x15F9E8 / 0x160450 |
| postboot5 | `menu_item_id_quality_raw_fine` / `raw_bit_12/14` | 0x13D450 / 0x13D608 |

---

## ⑥ 对用户的意义

1. **“机内有 DNG 压缩器”这句话，代码层面是对的**：ISP 前端 raw worker 真的有一个 DNG 分支，而且按 16-bit 样本布局；说明这块硬件/固件具备输出标准 DNG 位流的能力。
2. **但 S5M2X 的 RW2 不是 DNG**：它用松下的 RCM（pana8）压缩。这个区别很重要——
   - 如果用户以为“RW2 是 DNG/lossless JPEG，所以无损”，那是不对的；pana8 是有量化步长的（近似无损/弱有损），这也是为什么第三方解码器要专门实现 `pana8`。
   - 如果用户想“从固件里把 DNG 打开”，方向是改**拍摄格式/prefab 选择**（让 `raw_compress=4` 进 0x18 分支），而不是找 LJPEG 库；但还要有文件层把 DNG 位流封装成 `.DNG`（目前没找到这条写出链路）。
3. **“拍 RAW 也走 JPEG 流程”要拆开看**：
   - RAW 主数据：不进 JPEGC，不损失；
   - 预览/缩略图：代码里 still recorder 带 `StcRecThumbInfo`、还有独立的 JPEG 记录器/JPEG 头模块，**合理推断** RAW 文件里的内嵌预览走 YC + JPEG（◇；未做运行时 trace）；
   - RAW 域也有处理：`bNeedRawNR` / `sCCD_WNR_INFO` 说明某些条件下会对 raw 做 WNR（RAW 降噪），所以“RAW 完全未处理”也不成立。
4. **对画质讨论的启示**：如果 RAW 文件里嵌的预览图经过了完整色彩/降噪/锐化，那么“RAW 的预览看起来和 JPEG 一样”是正常的；但解 RAW 主数据时不应把预览的处理当成 raw 的处理。

---

## ⑦ 未确认的部分

1. **没有运行时证据证明 `raw_compress` 在 S5M2X 拍照时被设成几**。代码里 0/4 两个分支都在；没有真机/模拟器触发一次 still capture 并读该字段。因此“正常拍照走 0x19（RCM）、DNG 不启用”是**强推断**（◇），不是 100% 实测。
2. **没有真实 RW2 样本做位流解析**。RW2=RCM/pana8 的判断依据是：RCM 字符串/任务/分块结构 + 外部 FFmpeg/LibRaw 的 pana8 证据；没有在本机文件上验证 SOF3/Huffman。
3. **prefab 0x18/0x19 的具体配置没有展开**。0x18 是“destination=DNG”的 DNG 编码 prefab 这一点现在有结构证据（source/dest 分别从 ctx+0x318/ctx+0x320 取，prefab 选择读 dest）；但它内部调用的 RCM/ISP 配置表没有逐项还原。0x19 对应哪种“非 DNG”模式（uncomp 还是 RCM）也未钉死。
4. **RAW-only 时缩略图是否 100% 生成**：`StcRecThumbInfo` 在 still recorder 的签名里，但没有运行时 trace 证明 RAW-only（不是 RAW+JPEG）也一定填它。按 RW2 需要内嵌预览的惯例，概率很高（◇）。
5. **DNG 能力的来源**：postboot5 里同时有 Leica PTP 符号（如 `USB_ptp_leica_Cardress_PhotoRec`，file 0x1652B0），说明这是跨品牌共享平台；DNG 可能是给同平台其他机型/其他品牌用的，S5M2X 没启用（◇）。
6. **DNG 位流到底由谁产生**：是 RCM 硬件的 DNG 模式，还是 ISP 里另一个 LJPEG 硬件块，未定（○）。软件里没有 Huffman 表，所以“软件 LJPEG”可以排除。

---

## 附录 A · 复现与产物

```
local-work/dngjpeg\
  evidence.md          原始证据（字符串表、反汇编、指针表）
  addrs.py             关键字符串 VA 批量定位
  xref.py / xref2.py   ADRP+ADD/LDR 反查
  pagescan.py          按 4KB 页扫描 ADRP 使用
  dump_ctx.py          字符串上下文
  dump2.py             qword/字符串 dump
  cmp4.py              区间内 cmp #4 扫描
  scan_store4.py       全 app “mov #4 + str +0x18” 扫描
  blscan.py            任务函数 BL 目标扫描
  findstrref.py        postboot5 基址/字符串引用暴力验证
  postboot_map.py / postboot_ptr.py / pb3map.py   LOAD 容器基址试验
  dis_ispfraw_entry.txt / dis_raw_worker_region.txt / dis_conv_path.txt  反汇编落盘
  store4.txt           raw_compress=4 静态写入点扫描结果
```

关键命令：

```powershell
cd local-work/dngjpeg
python addrs.py
python dump_ctx.py 0x21A4B8C:1024:2048
python cmp4.py 0xD80000 0xD83E80
```

## 附录 B · 相关报告

| 报告 | 关系 |
|---|---|
| 236-e 拍照链路 | 给出 JPEGC/RAW 分支与任务入口；本文补上 raw worker 内部 DNG 分支 |
| 236-b RTOS 任务全景 | `ISPFRAW` / `ISPFRCM` 任务入口 |
| 236-g 色彩管线 | R2Y/YC/CNR 的完整链路；本文说明 raw 主数据不过这条线 |
| 255 / 260 SMU 内存 | `RAW_RCM` 2×100 MiB、`RAW_DNG` 0 分配 |
| 80 媒体数据库 | 扩展名表里 `.DNG`（文件层认识 DNG，不等于写入） |
| 235 IMX410 调研 | 传感器读出模式背景 |
