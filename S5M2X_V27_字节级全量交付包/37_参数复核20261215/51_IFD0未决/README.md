# 51 · EXIF/IFD0/DNG/grid_data 未决深挖（5 条）

> 对象：LUMIX DC-S5M2X（MC8223X）V2.7 离线包与既有复核产物；日期 2026-12-15。
> 范围：`全量逐项复核.csv` 中 `EXIF2-0194`、`MED-0894`、`MED-0897`、`MED-8044`、`MISC-0119` 共 **5 条未决**。以主表当前集合为准，五条均为 `总体结论=='未决'`。
> 性质：**离线静态只读**。未联网、未接触真机/模拟器、未改任何原件；只新增本目录四件（`rid.csv`、`targets.csv`、`README.md`、`复算.py`）。主表与既有专题未改动。

## 1. 结果总览

| RID | 测试 | 结果 | 关键结论/缺口 |
|---|---|---|---|
| EXIF2-0194 | 标准 still IFD0 动态写者与 TIFF/Exif 字面量边界 | **未决** | 全量扫描确认静态模板与字面量两条路线均为负；**新增**：app 唯一动态 TIFF 头构造 `0x99ADE4/E8` 属 `0x99AD90` 的 CameraIFD 私有块，不是 still IFD0。标准 IFD0 15 项动态写者仍未单点。 |
| MED-0894 | 标准 EXIF IFD0 动态写者与片段访问器边界 | **未决** | 同一缺口。补充：`0x99AD90→0x4AA2C0` 是 RW2 CameraIFD（0x0120）独立小端 TIFF 块写者；pb3 五片段访问器与 `0x4C3D60` 只做片段拷贝/间隙填充，`0x57FF7E` 仅 RTTI 文本。 |
| MED-8044 | 标准 still IFD0 动态写出位置 | **未决** | 58 条 UPD 记录（54 非空）+ app + RTOS + V27 rootfs0/1（1,364 文件/54.6 MB）均无标准 still IFD0 模板；app 唯一动态 `II*\0` 构造已归属 CameraIFD；32 份模板中 30 份 IFD0 计数 0，T1/T2 为 29 项缩略图模板。 |
| MED-0897 | DNG 位流硬件来源与 DNG 能力边界 | **未决** | 静态链复核：`raw_compress=4 → prefab 0x18`、`STL_DNG_RAW_ENCODE/DECODE`、`COMPRESSED_DNG`、`RAW_DNG` 池；RCM 是 raw 压缩硬件且为唯一候选（`R_RCM_*` 67 名、`RCM_ENC_TOTAL_SIZE`、`Isp_common_RcmEncEnd` 等），但 DNG prefab 与 RCM 编码器之间仍无直接绑定；S5M2X 无 DNG 菜单/容器写出，`RAW_DNG` 运行态 0 次分配。 |
| MISC-0119 | grid_data 用途（镜头网格 vs AF 13×5）及消费者/生成步骤 | **未决** | V2.4–V2.7 与 S5M2 V3.4–V3.7 共 8 份均 2,359,296 B 全 0（SHA-256 `96a12dee…`）；`grid_data` 仅 app 更新器名表 `0x1E2D080` 一处，其余组件/app 其余/RTOS/rootfs/kernel 均 0；NAND 槽常量扫描仅假阳性；旧错偏移样本非全零但为伪影。用途仍不能二选一。 |

`rid.csv` 为五列最终判定（`rid,test,result,detail,source`），覆盖且仅覆盖上述 5 条；`targets.csv` 为 58 条代码/数据定位。五条全部保留 **未决**：本轮没有把结构/静态链证据当成运行行为直证，只把缺口收敛为可执行的单点验证条件。

## 2. 范围与方法

- **UPD 组件**：V27 共 58 条记录；`00_boot`/`02_loader2`/`03_loader3`/`04_storage` 为空，非空 54 条。`06_compress_pr` 为 LZ4 容器，另以解包 `work/compress_pr_app.bin`（36,160,000 B）代表。`05_program` 内 RTOS（`rtos_x27.bin`，1,726,976 B）另扫；kernel/U-Boot/DTB/image7 取自 `work/program_decomp/sub/`。
- **rootfs**：`work/v11v27/rootfs/v27_img5`（rootfs0）+ `v27_img6`（rootfs1），与 `work/unpacked/rootfs1` 的 `psm` SHA-256 一致；逐文件扫描 1,364 个常规文件、54,642,592 B（不跟随符号链接）。
- **模板/字面量**：对 55 份大对象（54 非空组件中的 53 份 + app + RTOS，另含 kernel/uboot/dtb/image7）扫描 `II*\0`、`MM\0*`、`Exif\0\0`、`jpeg_header`、`makeJpegHeader`、`DNG`、`LJPEG`、`grid_data`、`UniqueCameraModel`、`DNGPrivateData` 等 token。
- **指令级**：对 app 关键站点用 Capstone AArch64 反汇编；重点检查为什么字面量扫描漏掉了动态 TIFF 头（`movz/movk` 立即数），并核对 `raw_compress==4` 分支与 `0x4d4d` 字节序分支。
- **NAND 槽/旧样本**：核对 UPD#49 的 `file_offset`/`logical`/`size`/`flags`；对 `0x9FE0000`、`0x4FF00` 做 u32 常量扫描并人工看上下文；核对 `analysis/out/comps_WRONG_OFFSET_20261123/49_grid_data.bin` 是否可作非零实据。
- 本目录之外全部只读；无网络、设备、模拟器会话；未改 `全量逐项复核.csv` 与任何既有专题。

## 3. 本轮补证与边界

### 3.1 still IFD0：动态 TIFF 头确在 app，但属 CameraIFD 私有块

1. **字面量路线为何是负的**：app/RTOS/V27 rootfs 中 `II*\0`、`MM\0*`、`Exif\0\0` 均为 0；`Exif\0\0` 在 app 仅 1 处（`0x1DBAA60`，紧邻 `jpeg_header.c` `0x1DBAA68`），在 pb1 23 处、pb5 9 处、pb3_2 1 处（`0x89B4C8`）。模板侧：pb1 23 份 + pb5 9 份含 Exif 的 JPEG（30 份 IFD0 计数 0；T1 `pb1 0x315DA0`、T2 `pb1 0x567940` 为 29 项缩略图模板），另 `pb1_2` 有 1 份独立 TIFF。`makeJpegHeader` 仅 pb3 RTTI 文本 `0x57FF7E`；pb3 五片段访问器 `0x4C3B30/BA0/C10/C80/CF0` 与间隙填充 `0x4C3D60` 已由 07 报告还原，不能构成完整 IFD0 写出。
2. **新增：app 确实会动态构造 TIFF 头，但目标不是 still JPEG IFD0**。`0x99ADE4` 为 `mov w0, #0x4949`，`0x99ADE8` 为 `movk w0, #0x2a, lsl #16`（拼成 `0x002A4949` = `II*\0`），`0x99AE00` 以 `stp w0, w22, [x19]` 落盘。该站点位于 `0x99AD90` 函数内；据 07 报告，`0x4AA2C0` 调到 `0x99AD90`，生成 RW2 的 89 项 CameraIFD（0x0120 私有目录）独立小端 TIFF 块。它解释了“字面量扫描 0 + 确有 TIFF 头”的表观矛盾，但不解决标准 still JPEG IFD0 的 15 项动态填充。
3. **still IFD0 的目标 tag 已从实物固定**：实物 `work/photos/P1074903.JPG` 的 IFD0 为 15 项：`0x010F 0110 0112 011A 011B 0128 0131 0132 013B 0213 8298 8769 C4A5 C6D2 C6D3`（其中 `C4A5/C6D2/C6D3` 为厂商/打印类 tag）。除 pb1/pb5 模板 JPEG 中既有的目录字节外，在 app/pb1/pb3/pb3_2/pb5 中未找到同时携带这些 tag 的写者描述表或调用链；`0xC4A5/C6D2/C6D3` 无 movz 立即数命中。app 中 0x20A6BC0 附近的“IFD0 tag 聚簇”经核为递增 u16 序号表（0xDF,0xE0,…），属假阳性，不能当 tag 表。
4. **跨机型旁证**：463 报告已在 S1M2E 定位 `jpeg_header.c` 链 3（`0x7F27C8`，字节序 `#0x4d4d` 读取逻辑）；S1M2E 侧同样未定位二进制写出器，且其报告明确写出器为 movz 立即数 + 指针表。因此 S1M2E 的链 3 只能作为 S5M2X 读取器族对照，不能直接给出 still IFD0 写者。
5. **验证条件（仍为未决）**：
   - 运行期抓 still JPEG 写出链：在主 JPEG 的 `SOI→APP1→Exif→TIFF→IFD0` 上断点/内存抓取，定位写入 `0x010F/0110/.../C6D3` 的函数；静态侧可先定位“非 0x99AD90 的 TIFF 头构造”或“写 `C4A5/C6D2/C6D3` 的代码”。
   - 若只能静态推进：把 S1M2E `0x7F27C8` 链 3 的指令/指针表映射到 S5M2X 等价函数，检查同模块内是否存在 write/encode 兄弟函数；目前尚无该映射证据。

### 3.2 DNG：RCM 候选链更清楚，但“哪一硬件块”仍缺直证

1. **静态能力链已逐项复核**：`raw_compress = %d (0:uncomp, 4:dng)` `0x21A4EA7`；`0xD81174` 置 `0x19`、`0xD81180` `cmp w0,#4`、`0xD81184/88` 选 prefab `0x18`(DNG) / `0x19`；`STL_DNG_RAW_ENCODE` `0x2187888`、`STL_DNG_RAW_DECODE` `0x21878A0`、`STL_RCM_RAW_DECODE` `0x2187870`、`COMPRESSED_DNG` `0x1D19C48`、`output:raw.dng`/`input:raw.dng` `0x21A4B81/0x21A4C71`、`DNG_%u` `0x20B3630`、SMU 池 `RAW_DNG` `0x20B6318`、属性 `eSMU_ATR_RAW_DNG` `0x20B68C8`。
2. **RCM 是 raw 压缩硬件，且是唯一自然候选**：RTOS `0x18D008` 起 67 条 `R_RCM_*` 寄存器名（含 `RCM_ENC_TOTAL_SIZE` `0x18DA68`、`HUFF_0..16`、`GM_*`、`RCM_ENC`/`RCM_DEC`、`CLKCFG`）；app 有 `Isp_common_RcmEncEnd/DecEnd` `0x218FC18/30`、`IM_STAT_RCM_Control_RcmMode` `0x218FAAF`、`iefw_isp_common_rcm.c` `0x218FA36`。`25b/25c` 已判 RCM 为 NoC slave、窗口运行期由 `IM_NoC_*` 配置，静态无 RCM 基址。
3. **为何仍保留未决**：`0x18`（DNG encode prefab）与 RCM 编码器之间没有静态的直接调用/寄存器绑定；`STL_DNG_RAW_ENCODE` 是管线 usecase 名，`RCM_ENC_*` 是 RCM 硬件名，二者相邻只能说明同处 raw 压缩域。`RAW_DNG` 运行态 0 次分配、`RAW_RCM` 2×100 MiB；S5M2X 没有 DNG 菜单/容器写出，`105-dng-res` 已闭合 rootfs/kernel 的 DNG 库/驱动负结果（kernel 仅 1 处 kallsyms 残留），产品路径 RW2 走 RCM/pana8。`271` 的结论与本轮一致：DNG 能力在，位流“大概率由 RCM/ISP 硬件产生”，但缺直证。
4. **验证条件（仍为未决）**：S5M2X 以 `raw_compress=4` 运行（工程模式/配置改写）时读 RCM 寄存器或断 RCM 编码回调；或取得 SoC RCM 资料证明其支持 DNG 模式；或定位 DNG 容器写出链（`DNGVersion`/`C612` 等 tag 写出）。任一成立即可把“候选”升级为直证。

### 3.3 grid_data：唯一静态命中是更新器名表；仍无消费者/生成步骤

1. **数据面**：V2.4–V2.7 四版与 S5M2 V3.4–V3.7 四版共 8 份 `49_grid_data.bin` 均 2,359,296 B 全 0，SHA-256 均 `96a12deebdc8a342…`；V2.1–V2.3 无该记录。UPD#49 为明文槽：`file_offset=0x9EE7A00`、`logical=0x9FE0000`、`size=0x240000`、`flags=2`；V2.4.6 与 `compress_pr` 同版新增，均早于旧表“V2.6 新增”。
2. **全量扫描**：`grid_data` 串仅 app 更新器名表 `0x1E2D080` 一处（与 `lut_data@0x1E2D060`、`lut2_data@0x1E2D070` 相邻）；其余 53 个非空 V27 组件（06_compress_pr 以 app 代表）、app 其余区域、RTOS、V27 rootfs0/1（1,364 文件）、kernel 均 0 命中。app 内 57 条 `grid` 相关串经分类均为显示网格（`ce_display_param_check_grid`、`IM_DISP_Set_Grid`）、9Grid/17Grid LUT（`avio_get_lut MONW 9Grid` `0x1CA79B0`）与图像网格计算，未出现 `grid_data` 消费者/生成函数。
3. **NAND 槽常量与旧样本**：
   - `0x9FE0000`/`0x4FF00` 在 app 的命中（如 `0x14F20C6`、`0x14F0317`）经上下文核对为递增 u32 表（0x9F1、0x9FE、0xA0B… 与 0x4FF、0x500、0x501…）的跨字中子串，属假阳性；其余组件命中亦无独立有效上下文。
   - `analysis/out/comps_WRONG_OFFSET_20261123/49_grid_data.bin` 虽非全零（2,359,296 B 中 1,044,485 非零；前 0x140000 B 为 0；SHA-256 `75b52b479894…`），但它来自已标注“WRONG_OFFSET”的旧错偏移提取，后续 32 B 块无法匹配 V27 有效组件，不能作为 `grid_data` 非零实据。
4. **尺寸语义**：`2,359,296 = 64³×9`；可分解为 `64³×3×3 B`（64³ 节点、每节点 RGB 各 24-bit 的 3D LUT 网格）等，但全零数据不能证明格式。`avio_get_lut MONW 9Grid/17Grid` 是 9³/17³ 网格，与 64³ 不直接对应；不能据此把 `grid_data` 判成 LUT，也不能排除镜头网格/AF 13×5 之外的第三种解释。
5. **验证条件（仍为未决）**：取得非零 `grid_data`（真机 NAND 槽 `0x9FE0000` 只读 dump，或产线/后续版本包）；或定位更新后生成/消费步骤（按 NAND 槽读、用户 LUT/网格导入、V2.4+ 新功能）；或找到 64³×9 格式说明。当前静态范围内只能确认“更新器管理的全零明文槽、非静态内置数据”。

### 3.4 负结果汇总（V27，字节计数）

| 对象 | `II*\0` | `MM\0*` | `Exif\0\0` | `jpeg_header` | `DNG` | `LJPEG` | `grid_data` |
|---|---:|---:|---:|---:|---:|---:|---:|
| app（36,160,000 B） | 0 | 0 | 1 | 1 | 6 | 0 | 1 |
| RTOS（1,726,976 B） | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| V27 rootfs0+1（1,364 文件） | 0 | 0 | 0 | 0 | 7（psm 1/dlna 6，共享平台串） | 0 | 0 |
| kernel（13,834,248 B） | 0 | 0 | 0 | 0 | 1（kallsyms 残留） | 0 | 0 |
| pb1（`07_postboot1_r.bin`） | 23 | 0 | 23 | 0 | 0 | 0 | 0 |
| pb1_2（`12_postboot1_r.bin`） | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| pb3（`09_postboot3_r.bin`） | 0 | 0 | 0 | 0 | 3（`.DNG` 扩展名等） | 0 | 0 |
| pb3_2（`13_postboot3_r.bin`） | 0 | 0 | 1 | 0 | 0 | 0 | 0 |
| pb5（`11_postboot5_r.bin`） | 5 | 4 | 9 | 0 | 1（`/DO%s.DNG`） | 0 | 0 |

注：`Exif\0\0` 在 pb1/pb5 的整数与 07 报告“23/9 份含 Exif JPEG 模板”一致；`II*\0`+`MM\0*` 合计 33 = 32 份含 Exif 模板 + `pb1_2` 1 份独立 TIFF。`jpeg_header` 仅 app 命中（`0x1DBAA68` 的 `jpeg_header.c` 文件名），并非模板。

## 4. 逐条判定（与 `rid.csv` 对应）

| RID | 判定 | 说明 |
|---|---|---|
| EXIF2-0194 | 未决 | 动态 TIFF 头在 app 但属 CameraIFD；still IFD0 15 项写者缺运行期证据 |
| MED-0894 | 未决 | 同缺口；pb3 片段访问器/填充与 `makeJpegHeader` RTTI 不构成写者 |
| MED-8044 | 未决 | 模板/字面量/全组件/rootfs 均负；仍需 still JPEG 写出链 |
| MED-0897 | 未决 | DNG 位流在 raw worker DNG prefab；RCM 为唯一硬件候选，缺直接绑定 |
| MISC-0119 | 未决 | 8 份全零；仅更新器名表；无消费者/生成步骤；旧错偏移样本不可用 |

## 5. 复跑与自检

```sh
.venv-mac/bin/python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/51_IFD0未决/复算.py
```

脚本只读本仓库文件：先核对主表 5 条、`rid.csv` 五列/5 RID、`targets.csv` 结构与偏移；再复算 V27 manifest/UPD#49 字段、V24–V27 与 S5M2 V34–V37 全零与 SHA-256、旧错偏移样本非零计数；随后扫描 app/RTOS/pb1/pb1_2/pb3/pb3_2/pb5/kernel/rootfs 的关键 token，并用 Capstone 校验 `0x99ADE4/E8/0x99AE00`、`0x7581B8/0x758278`、`0xD81174..0xD81188`、`0x999948` 指令；最后核对 `grid_data` 唯一命中、NAND 槽常量假阳性上下文与 README/产物齐全。任何断言失败即非零退出。

## 6. 文件与边界

| 文件 | 内容 |
|---|---|
| [rid.csv](rid.csv) | 5 条五列判定（`rid,test,result,detail,source`） |
| [targets.csv](targets.csv) | 58 条代码/数据/槽定位（`rid,module,offset,topic`） |
| [复算.py](复算.py) | 只读自检/复算脚本 |
| README.md | 本文件 |

**边界**：本轮结论只覆盖 V27 离线镜像、既有 V24–V27/S5M2 包、既有真机只读记录与既有调研报告；未新做运行期、真机、模拟器或网络实验。所有“负结果”均按所述扫描范围限定，不宣称绝对不存在；运行期行为（still IFD0 写者、DNG 位流硬件、grid_data 用途）需按 §3 的验证条件另做实验。仅新增本目录四件，原件与既有专题保持只读；主表合入与“未决复核对照”更新由统筹任务完成。
