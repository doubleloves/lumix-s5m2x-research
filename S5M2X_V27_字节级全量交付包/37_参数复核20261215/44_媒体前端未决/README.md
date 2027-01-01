# 44 · 媒体前端未决深挖（CPLL/AAC/AUDMAP/CODEC/MED/MISC/EXIF2/FMT/SEN/SEN5/BOOT，24 条）

> 对象：LUMIX DC-S5M2X（MC8223X）V2.7 离线包与既有复核产物；日期 2026-12-15。
> 范围：`全量逐项复核.csv` 中 `总体结论=='未决'` 且前缀属于 CPLL/AAC/AUDMAP/CODEC/MED4/MED/MISC/EXIF2/FMT/SEN5/SEN/BOOT 的行，以当前表实际集合为准共 **24 条**（当前表无 `MED3` 前缀行；`MED` 3 条为 MED-0894/0897/8044）。
> 性质：**离线静态只读**。未联网、未接触真机/模拟器、未改动任何原件；只新增本目录四件（`rid.csv`、`targets.csv`、`README.md`、`复算.py`）。

## 1. 结果总览

| 前缀 | 未决条数 | 本轮结果 |
|---|---:|---|
| BOOT | 2 | 2 未决（补 PMU 只读页证据） |
| SEN | 1 | 1 未决 |
| MISC | 3 | 3 未决（MISC-0114 LUT、MISC-0103 music、MISC-0119 grid_data） |
| EXIF2 | 1 | 1 未决 |
| MED | 3 | 3 未决（MED-0894/0897/8044） |
| FMT | 2 | **2 限定**（H3′ 输出窗半幅排除；H3/取景 crop 仍开） |
| AAC | 2 | 2 未决 |
| AUDMAP | 2 | 2 未决（AUDMAP-0070 补 AVIO 写路径静态映射） |
| CODEC | 1 | 1 未决 |
| CPLL | 3 | 3 未决 |
| MED4 | 1 | 1 未决 |
| SEN5 | 3 | 3 未决 |
| **合计** | **24** | **限定 2 / 未决 22** |

`rid.csv` 为五列最终判定（`rid,test,result,detail,source`），覆盖所选 24 条全集；`targets.csv` 为 96 条代码/数据/页定位；`复算.py` 为只读自检脚本。结果列只判本次 `test` 所列子命题；“吻合/限定”不把静态结构或基线读数当作运行行为证明。

## 2. 本轮补证与更正

### 2.1 FMT-0023/0024：H3′ 输出窗半幅排除（限定）

- 既有真机服务模式页 `work/realread/20261207/page_16485000.bin`：**+0x328=640（OVSIZE）、+0x32C=960（OHSIZE）**；`page_16484000.bin`：LIDT `0x200=0x203`、LISIZE `0x208=0x028003C0`（960×640）、L0YHGA `0x250=0x600`、FHSIZE0 `0x270=0x400`。与 `11_真机服务模式/14-真机服务模式只读.md` §2“真机同样给出 OVSIZE=640、OHSIZE=960……H3′（输出窗口半幅）正式排除”及模拟器 live 640/960 一致。
- 442 §11 记录取景态 VIF 环 8 条描述符均为 W=960×540、stride=0x600，亦排除“VIF 描述符半宽”。因此 FMT-0023 的 H3′ 子命题（输出窗/描述符半幅 480/3042）可判 **排除**；FMT-0024 的格式/行距（0x600=1536 B/行、FHSIZE0=1024 ⇒ 12-bit packed，960+64 pad）与输出窗宽度自洽。
- **新增审计点**：同一 `page_16485000.bin` 的 **+0x13A8/+0x13AC=480/640** 未在 14 报告/442 中标注归属，不能直接当作 OHSIZE，也不能据此推翻 14 报告对 +0x1328/+0x132C 的归属；需寄存器名表/写者确认它属于哪一显示层或窗口。
- 仍缺：VIF 描述符 D+0x58..+0x67 的**取景态原始 crop 值**未采；H1 缓冲右半/像素内容与上游 H3 格式/填充未判。故两条均只记 **限定**，H3 根因仍开。

### 2.2 AVIO 主控窗写路径与名字→偏移缺口（AUDMAP-0070 / CPLL / AAC）

- 新增静态链：`0x103FCC0` 内 `BL 0xAFED20`（在 file `0x103FD04`）；`0xAFED20` 把调用者配置结构体（≥0xD0 B）拷到栈后 `BL 0x99D170`；`0x99D170` 是 `BL 0x99D7A0` 的薄包装；`0x99D7A0` 写 AVIO 主控窗。
- `0x99D7A0` 实测写点（file 偏移）：`0x110`←`[x0+0x1c]`(u16)、`0x114`←`[x0+0x1e]`(u16)、`0x11C`←`[x0+0x20]`、`0x12C/0x130`←`[x0+0x24/0x28]`、`0x158/0x15C/0x164/0x168`←`[x0+0xc4..0xc8/0xc]`、`0x160/0x16C`←`[x0+0xcc/0xd0]`、`0x108/0x10C/0x188`←`[x0+0x14/0x18/0x2c]`、`0x134..0x148`、`0x190/0x194..0x1B0`、`0x1B4` 等；`0x99D800` 另一分支由 `[x0+0x14/0x18...]` 写 `0x108/0x10C/0x188/0x160/0x16C/0x158...`。
- 但 47 个 AVIO 名（AUCC/AUCKOE/DIVMCK/DIVMCKO/…）的 debug 函数（如 `0x3D56C0` 读影子对象 7 个指针后打印）仍未追到影子对象初始化→MMIO 偏移的一一对应，因此 **AUDMAP-0070 仍保留未决**；上述写路径可作为名字→偏移的反向核对材料。
- `page_0E200000.bin`（音频未启动态）：`+0x100=1、+0x108=1、+0x110=8、+0x114=0xFFF8、+0x128=0x7FFF`，不足以定 `DIVMCK/DIVMCKO/AUCKOE`；`AAC-0048`、`CPLL-0025/0027/0030` 继续保持未决。
- `0x3DFF00` Codec 初始化写序复核：`0x172=8, 0x173=0, 0x174=1, 0x175=0, 0x176=0, 0x179=0xC, 0x17A=0x2906, 0x171=1, 0x100=0x42, 0x101=0x444, 0x120=0x444`，与 95-codec-pll §1.3 一致；`CODEC-0216` 的 `0x100=0x42`（`CLK_32K_SRC=2`）源枚举仍未解。

### 2.3 PMU/BootROM（BOOT-0009/0010）

- 补既有只读证据：`0x0DFF0000` 页全 0（非命令页）；`0x0DFFF000` 页 128 个非零字（`+0x04=1、+0x18=0x08160217、+0x28=0xFFFFFFFF`）；`0x0DFF4000` strap 页（`+0x00=0x70000007、+0x04=0x00010000`）；服务模式未做电源切换（14 §3/§5）。
- 离线包仍无 BootROM；`01_loader1.bin`（131,072 B）原始字节无 ECDSA/P-256 明文常量/验签串（可能压缩/未展开，不能据此反证）；故 BOOT-0009/0010 保持未决，并写明需 BootROM 只读资料/板级上电观测；不展开验签绕过。

### 2.4 其余组（保持未决）

- **SEN-0014**：TG/ims 静态表已核；缺 SHR/SVR 与增益/HCG 的 I2C 寄存器号、完整写序列与运行期切换点。
- **SEN5-0060/0061/0080**：两批存档页均无 0x1600E000/0x16022000/0x16024000；AFPBLPD 写链与 0x2000 偏移算术已核，缺 live/SEN 活动态读数；缺页不等于零。
- **MISC-0114**：LUT 槽容量/全零、`LUT_3D_SIZE` 字符串、B2R 显示 LUT 单元名已核；`lut_data/lut2_data`→LUT 硬件/`.cube` 解析器函数级 xref 未完成。
- **EXIF2-0194 / MED-0894 / MED-8044**：全 56 组件无标准 still IFD0 模板；app 无 `II*\0/MM\0*`、仅 1 处 `Exif`（读取器）；pb1 23 份、pb5 9 份 Exif 模板，pb3 仅 SOI/APP1/APP2/Exif/MPF 片段访问器（0x4C3B30/BA0/C10/C80/CF0）与间隙填充（0x4C3D60）；pb3_2 1 处 `Exif\0\0`（0x89B4C8）。仍缺 still 写出链运行期证据。
- **MED-0897**：app 无 LJPEG 表；raw_compress=4 分支与 STL_DNG_RAW_ENCODE/DECODE 能力名已知；DNG 位流硬件来源仍无直证。
- **AUDMAP-0072 / MISC-0103**：app 仅有 audio_slideshow/aud_MusicStop/PlaySound 串族与 `sound.raw`/mount/open error；music 3.4 MB 无静态 NAND 读取者。
- **MISC-0119**：V24–V27 四份 49_grid_data.bin 均 2,359,296 B 全零（SHA-256 前 8 位 `96a12dee`），仅 app 更新器名表 @0x1E2D080；无消费者/非零数据。
- **MED4-0002**：ADC 独立可配寄存器/路径未定位；仅 Codec/AIF 0x102/0x500/0x540 受采样率档位驱动。

## 3. 逐条判定（与 rid.csv 对应）

| RID | 测试 | 结果 | 关键结论/缺口 |
|---|---|---|---|
| BOOT-0009 | PMIC/BootROM 离线边界 | 未决 | 补 PMU 页读数；缺 BootROM/板级上电树 |
| BOOT-0010 | BootROM 验签归属 | 未决 | loader1 无明文校验常量；缺 BootROM 资料 |
| SEN-0014 | 曝光/增益流程边界 | 未决 | 缺 SHR/SVR、增益/HCG I2C 序列 |
| MISC-0114 | LUT 消费者函数 | 未决 | 缺函数级 xref/运行 trace |
| EXIF2-0194 | app TIFF/Exif 字面量与写者 | 未决 | 缺 still 写出链运行期证据 |
| MED-0894 | 标准 EXIF IFD0 动态写者 | 未决 | 同上；pb3 仅片段访问器 |
| MED-0897 | DNG 位流硬件来源 | 未决 | 缺 raw_compress=4 运行观测/硬件资料 |
| MED-8044 | IFD0 动态写出位置 | 未决 | 同上 |
| FMT-0023 | VIF/显示裁剪与 H3′ | **限定** | OHSIZE=960 排除 H3′ 输出窗；+0x13A8=480 待归属；D crop 未采 |
| FMT-0024 | 左半根因：格式/行距与 live 裁剪宽度 | **限定** | 12-bit packed/stride 自洽；OHSIZE=960；D crop/右半内容仍缺 |
| AAC-0048 | BCLK 主从/分频真机判据 | 未决 | Codec 静态自洽；AVIO 实值未读 |
| AAC-0056 | AUD_IN 与 AVIO DMA 握手 | 未决 | 缺任务体/中断/邮箱/门限 |
| AUDMAP-0070 | AVIO 名→MMIO 偏移 | 未决 | 补写路径；47 名→偏移未逐条锁定 |
| AUDMAP-0072 | music NAND 读取/解码 | 未决 | 缺 NAND 读取者 |
| CODEC-0216 | CLK_32K_SRC=2 源枚举 | 未决 | 缺 Madera 手册/回读 |
| CPLL-0025 | MCLK1 物理来源 | 未决 | AVIO vs XO 未定 |
| CPLL-0027 | PLL_AUDIO 频率 | 未决 | 静态无独立频率表 |
| CPLL-0030 | DIVMCK/DIVMCKO 实值 | 未决 | 未启动态不可定 |
| MED4-0002 | ADC 采样率/位深描述 | 未决 | ADC 独立寄存器未定位 |
| MISC-0103 | music 资源 NAND 读取 | 未决 | 同 AUDMAP-0072 |
| MISC-0119 | grid_data 用途 | 未决 | 全零/无消费者 |
| SEN5-0060 | AFPB 页覆盖与写链 | 未决 | 缺 0x1600E800 页 |
| SEN5-0061 | STAT.AF 页覆盖与偏移 | 未决 | 缺 0x16022000/24000 页 |
| SEN5-0080 | PD 行号/间隔候选源 | 未决 | 缺 AFPB 活动态值 |

## 4. 复跑与自检

```sh
.venv-mac/bin/python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/44_媒体前端未决/复算.py
```

脚本先按主表筛选 24 条并校验前缀计数，再校验 `rid.csv` 五列/覆盖/结果分布、`targets.csv` 偏移有效性；随后只用本仓库原始文件复算：DISP 页 640/960 与 +0x13A8=480、14 报告 H3′ 排除、AVIO 未启动态页、0x99D7A0/0xAFED20/0x3DFF00 反汇编写链、Codec/PLL 资料、music/LUT/grid/EXIF/DNG/loader1 负结果、SEN 页缺口与 PMU 页读数，最后校验 README/产物。任何断言失败即非零退出（40 项断言）。

**边界**：运行期/真机判据均取自既有只读记录或本轮静态推导；未新做设备、模拟器或网络实验。FMT 的 live 证据来自 2026-12-07 服务模式页与模拟器既有 live 记录（640/960），仍不是普通取景态 D+0x58 crop 的同帧采样。负结论按扫描范围限定，不宣称绝对不存在。仅新增本目录；其余原件与既有专题保持只读。

| 文件 | 内容 |
|---|---|
| [rid.csv](rid.csv) | 24 条五列判定（rid/test/result/detail/source） |
| [targets.csv](targets.csv) | 96 条代码/页/数据定位 |
| [复算.py](复算.py) | 只读自检脚本（40 项断言，PASS/FAIL 打印到 stdout） |
| README.md | 本文件 |
