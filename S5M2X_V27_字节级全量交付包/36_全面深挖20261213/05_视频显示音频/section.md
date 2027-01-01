# 05-media · WF09/WF10/WF11 深挖（S5M2X V2.7，纯离线）

> 对象：**DC-S5M2X V2.7（MC8223X）**。全部结论来自**既有工件的只读静态分析**：
> `work/compress_pr_app.bin`（36,160,000 B，app；VA=file+`0x1_1CA36000`，PA=VA+`0x3_00000000`）、
> `work/upd_tools/out/v27_plain/09_postboot3_r.bin`（8,257,536 B；**代码段 VA=file+`0x1_1F416000`**，见 §1.3 勘误）、
> `work/upd_tools/out/v27_plain/01_loader1.bin`（131,072 B，file `0x800`→PA `0x08200000`，VA=file+`0x081FF800`）、
> `rtos_x27.bin`（1,726,976 B，VA=file+`0x1_0F926000`）、
> `work/flashpath/linux_v27.dtb`、`work/emufinish/dtb_x27_cam.dtb`、
> 真机 3 个视频文件 `work/videos/{P1074915.MP4,P1061690.MOV,P1061691.MOV}`、
> 443 交付包既有真机页/文本 dump（`11_真机服务模式/page_*.bin`、`page_0E200000.bin`、`disp_*.txt`、`vif_*.txt`）。
>
> **未连相机、未启动 QEMU、未访问网络、未写 NAND、未修改任何包/镜像**；只写 `analysis/443-deep-data/05-media/`。
> 证据等级：**◆** 字节/指令/真机只读直证｜**◇** 多源强推断｜**○** 未闭环（写明缺哪项观测）。
>
> 产物：本文件、`rows.csv`（86 行×18 列，◆78/◇6/○2，◆=90.7%）、`relations.csv`（30 行）、
> `graph.json`（WF09/WF10/WF11 三图）、`evidence/`（e1–e4 脚本与 `.out.txt`、516 行 dump、MP4 解析 JSON、MANIFEST）、
> `qa.py`（运行结果 **PASS**）、`README.md`。

---

## 0. 结论摘要（10 条）

1. **516 行/18 容器的结构全量复核**：18×16 B 容器头 @file `0x209EBB8`（counts `[14,113,70,51,36,36,36,36,22,22,10×8]`，和=516，◆），
   516×24 B 行 @file `0x209ECD8` `{key,f4,eSM,fps,param}`（◆）。**录制域 f4∈{12,13,14,15} 共 422 行**，
   直播/usage 域 f4∈{0,1,2,4,7,8} 共 94 行 —— **不是旧报告写的 436/80**（新勘误，见 §5-E1）。
2. **row109 与 row66 的“冲突”实为两容器行并存**：CT1[66/67]（key0/1，**f4=13**，eSM42→T0=18→SDM18）与
   CT1[109/110]（key0x72/0x73，**f4=14**，eSM46→T0=7→SDM7）都是有效行（◆ 字节）。
   **“真机哪个文件由哪一行产生”纯离线不可判 ⇒ 按“未闭环”处理**，不给单一裁决（见 §2.2）。
   新发现：row109 与 row110 **共用同一 param 指针 `0x1_1EAD38F8`**，故“param 命中”不能单独区分 109/110（§2.2）。
3. **T1b/aux 新表**：T1 之后 file `0x209EB10` 还有 42×u32 辅助表（值只 ∈{3,9}），被 GOT 槽 `0x83D358` 引用；
   另定位 3 张辅助表（`0x20A1FA0/0x20A21F0/0x20A1FB0`）（◆ 新）。
4. **模式表访问函数族**：静态 GOT 块 `0x83BD20..0x83D358` 把容器头表/T0/T1/T2/T3/T4/T1b 暴露给代码；
   `0x83BCC0` 按 container+key 线性搜索 24 B 行（stride 0x18），`0x83CCFC` 从上下文对象 `+0x1C` 取 eSM 再查 T0（◆ 新）。
5. **封装器在 postboot3**：`ftyp/moov/mdat/stss/stts/avcC/hvcC/esds/mp42/qt` 串全部命中并有 adrp+add 代码引用
   （如 ftyp `0x3161BC/0x31BBA0`、moov `0x31AF58`、stss `0x32F88C`、avcC `0x349CFC`、hvcC `0x349DD0`、esds `0x31FAAC`）（◆ 新）。
   另定位 `IDR/GOP/FrameRate/I-frame` 参数名族（pb3 `0x52xxxx` 段）（◆ 新）。
6. **3 个真机文件与 RCP 名表交叉**：MP4=`mp42`/avcC High(100)/27.34 Mbps/IDR 每 30 帧/AAC-LC 48k 2ch ↔
   `RCP_MODE_MP4_1920x1080_60P_60P_HIGH_IBBP_CABAC_28M`（idx 349）；MOV All-I=`qt `/avcC High422(122)/无 stss（全 I）↔
   `RCP_MODE_MOV_..._HIGH_IIII_CAVLC_200M`（idx 829）；4K HEVC=`qt `/hvcC Main10/IDR 每 15 帧/143.44 Mbps ↔
   `RCP_MODE_3840x2160_HEVC_420_IPPP_150M_29p_2CORE`（idx 3077）（◆）。
7. **WF10 真机 DISP 值全部落到已命名槽**：ch1 `+0x200=0x203`、`+0x204=0x5220`、`+0x208 LISIZE=0x028003C0(960×640)`、
   `+0x250/+0x254=0x600(1536 B/行)`、`+0x270 FHSIZE0=0x400(1024)`、`+0x2C0=0x028003C0`、`+0x20C=0x03020100`、
   `+0x280=0x103`（格式字，**不是 640**）；**OVSIZE/OHSIZE=`640/960`（真机两工件一致）**；CLBDT[0]=0x00808000 其余 0（◆，双会话）。
8. **VIF 裁剪静态闭环**：真机 VIF T（`0x4_17CE84B8`）Y/C 地址 `0x4_4F273680/0x4_52603700`、stride 0x600，
   **W/H 与 crop 两处都是 960×640** ⇒ H3′（480/3042 半宽）字节级排除；VIF D（`0x4_17CE8688`）菜单态仅 1 个非零字（◆）。
9. **WF11 音频**：AVIO `0x0E200000` 真机页 40 非零字（首字=0 与 14-realread 的“读 0”相容，但页面本身是活值）；
   访问函数 `0x3DBE20` 直读 `+0x004..+0x094` 33 个寄存器；Codec SPI 写序列（I2S Format=2、BCLK 0xD→0xF、TX/RX=3）逐调用点核实；
   **AAC 1024 样本/帧被真机 MP4 反证验证**（589×1024=603136=mdhd duration）；MOV 为 4 条 LPCM（24-bit/48k）。
10. **PCM 环静态锚点已定位（新）**：loader1 在 PA `0x4_AC000000` 描述符 **+0x38 写 base=`0x4_ACF08000`、+0x40 写 size=`0x180000`（1.5 MiB）**
    （file `0x0CE0..0x0CF4`，◆）；DTB `shared_commem` 的 `audio-addr/audio-size` = 指向这两个字段的指针（◆）。
    **但消费者仍未定位**（app/rtos/pb3 对该值 0 字面量，◆ 负结果）⇒ 403/524 的边界保留：**base/size 已定位，读写者未定位**。

---

## 1. 方法、新勘误与证据

### 1.1 执行步骤

1. 遍历历史文档：`443` 的 `05-media/08f/09g/12-format-disp/120-disp-slots/14-realread/24_编码器VCL/11_真机服务模式`、
   `453/728a/738a/585/598`、`09h-audio/08c-audio/101-fdl` 等，登记旧结论与缺口；
2. 直接用 **字节直读 + Capstone 定点反汇编 + movz/movk & adrp/add 扫描** 复核，拒绝把旧报告推断当直证；
3. 新增工件全部落 `evidence/`（脚本 + `.out.txt` + `rows_516.csv` + `e2_mp4_files.json` + `MANIFEST.sha256`）；
4. `qa.py` 自检（18 列/rid 唯一/◆ 比例/证据路径存在/MANIFEST/合规）：**PASS**。

### 1.2 输入 sha256 前缀（可复核）

| 工件 | size | sha256 前 16 |
|---|---|---|
| `work/compress_pr_app.bin` | 36,160,000 | `75a4946f2b762f0b` |
| `09_postboot3_r.bin` | 8,257,536 | `e34626eecd271ae4` |
| `01_loader1.bin` | 131,072 | `f2fd6cd3d04f30e4` |
| `rtos_x27.bin` | 1,726,976 | `d5560d157761dd32` |
| `P1074915.MP4` | 45,444,871 | `94f8a2a1e48f68f3` |
| `P1061690.MOV` | 217,334,223 | `5b9c3b936e0b6bad` |
| `P1061691.MOV` | 169,213,968 | `ccb33e452f46609b` |

### 1.3 新勘误（相对 443-data / 443 包；均给可复核字节）

| # | 旧结论（出处） | 本轮复核 | 证据 |
|---|---|---|---|
| **E1** | 录制域 `{12,13,14,15}` = **436 行**、直播域 80 行（112 §1/§2.1；728a §2.1 沿用） | **422 行**（12:30 + 13:190 + 14:134 + 15:68 = 422）；直播域 **94 行**（0:56,1:1,2:1,4:9,7:18,8:9）；422+94=516 | `evidence/e1_mode.out.txt` 的 18 容器 f4 统计；`evidence/rows_516.csv` 全量 |
| **E2** | 09h §0 记 `09_postboot3_r.bin` **VA=file+`0x1_21576000`** | 字节显示应为 **`0x1_1F416000`**：ctor `0x1F596530`↔file `0x180530`、vtable 字面量 `0x1F9BD9D8`↔file `0x5A79D8`（`0x180550 adrp x0,#0x5a7000; add #0x9d8`）；05-media §9.4 已用 `0x1F416000` | `evidence/e4_audio.out.txt` convAudioSamplingRate 段（adrp 目标改基址后自洽）；`e2_mp4.out.txt` PB3 段（文件偏移不受基址影响） |
| **E3** | 09h §7.1 列 `convAudioFrameInputSize/OutputSize` 在 postboot3 file `0x525320/0x525378` | 这两处字节是 **ASCII 串**（`"static uint32_t ..."`）而非函数入口 → 该行地址无效；AAC 帧长改由真机文件验证（1024 样本/帧 PASS） | `evidence/e4_audio.out.txt`（AAC real-file 段）；`work/upd_tools/out/v27_plain/09_postboot3_r.bin` file 0x525320 字节 |
| **E4** | 112 §3.1：运行时 `drive_info(param=0x1_1EAD38F8)` 逐字节命中 list1[109] | 静态复核 row109 param 指针**确为** `0x1_1EAD38F8`（◆）；但 **row110 共用同一 param 指针**（fps 字段不同）⇒ param 指针不能单独区分 109/110，需 key/fps 一起 | `evidence/e1_mode.out.txt` ROW c1[109]/[110] |
| **E5** | 09h/14-realread：“`0x0E200000` 读 0（AVIO 未启动）” | `page_0E200000.bin` **首字=0**（与旧说相容），但整页 1024 B 有 **40 个非零寄存器** ⇒ “读 0”只覆盖首字；AVIO 活值存在但**随会话不同**（`avio.txt` 16 B 全 0 是另一会话）⇒ 引用必须标注会话 | `evidence/e4_audio.out.txt` AVIO page/dump 段 |
| **E6** | 445/12-format-disp §2.3：“OVSIZE/OHSIZE 静态拿不到数值；必须 live 读” | 服务模式**既有工件**已给出真机值：`disp_ovsize.txt`=[640,960]、`disp_outsize.txt`=[0,0,640,960] | `evidence/e3_disp.out.txt` OVSIZE/outsize 段 |

### 1.4 新证据文件

`evidence/e1_mode.py`+`e1_mode.out.txt`+`rows_516.csv`（模式表全量）、
`evidence/e2_mp4.py`+`e2_mp4.out.txt`+`e2_mp4_files.json`（真机文件全 box + pb3 封装器 + RCP）、
`evidence/e3_disp.py`+`e3_disp.out.txt`（DISP/VIF/HDMI/FDL/VdOut）、
`evidence/e4_audio.py`+`e4_audio.out.txt`（AVIO/Codec/AAC/PCM 环/DTB/RTOS）、
`evidence/scanlib.py`（adrp/add、ldr/str、movz/movk 扫描器）、`evidence/gen_rows.py`（rows/relations 生成器）、
`evidence/MANIFEST.sha256`。

---

## 2. WF09 视频录制：模式表→采集→编码→封装→写卡

### 2.1 18 容器 / 516 行（◆ 字节直读）

```
file 0x209EBB8  18×16 B 容器头 {u64 arr; u32 count; u32 pad}（counts 和=516）
  └ file 0x209ECD8  516×24 B 行 {u32 key; u32 f4; u32 eSM; u32 fps; u64 param_ptr}
```

| CT | count | f4 分布 | fps 集合 | 判读 |
|---:|---:|---|---|---|
| 0 | 14 | 0:8 1:1 2:1 4:1 7:2 8:1 | 30/60/120/240 | live/usage 小表 |
| 1 | 113 | 12:15 13:28 14:50 15:20 | 24/30/48/60/120 | **NTSC 录制主表** |
| 2 | 70 | 12:12 13:16 14:32 15:10 | 25/50/100 | PAL 录制表 |
| 3 | 51 | 12:3 13:14 14:24 15:10 | 24/48/120 | 24/48p 录制表 |
| 4–7 | 36×4 | 13:22 14:7 15:7 | 1..180（VFR） | S&Q/VFR 表 |
| 8–9 | 22×2 | 13:22 | 1..180 | 慢动作 VFR 表 |
| 10–17 | 10×8 | 0:6 4:1 7:2 8:1 | 24/25/30/48/50/60 | live/HDMI 小表 |

**录制域 f4 合计 = 30+190+134+68 = 422**（勘误 E1）。f4 语义沿用 112：13=MOV、14=MP4（◆ 由文件交叉），
15=ProRes（◇）、12=FHD-only 平台族（○）。

### 2.2 row109/eSM46 与 row66/eSM42 的冲突（**未闭环**）

| 行 | file | key | f4 | eSM | fps | T0→SDM | param_ptr |
|---|---|---:|---:|---:|---:|---|---|
| CT1[66] | 0x20A00A0 | 0x00 | **13** | 42 | 60 | 18 → **SDM18** | 0x1_1EAD3B78 |
| CT1[67] | 0x20A00B8 | 0x01 | 13 | 42 | 60 | 18 → SDM18 | 0x1_1EAD3BA0 |
| CT1[94] | 0x20A0340 | 0x76 | 12 | 42 | 60 | 18 → SDM18 | 0x1_1EAD3DA8 |
| CT1[109] | 0x20A04A8 | 0x72 | **14** | 46 | 60 | 7 → **SDM7** | **0x1_1EAD38F8** |
| CT1[110] | 0x20A04C0 | 0x73 | 14 | 46 | **30** | 7 → SDM7 | **0x1_1EAD38F8**（同 109！） |

**判据与结论**：
- **两条行都真实存在**（◆）；它们不是“同一事实的两种说法”，而是**不同 f4（格式族）下的两个 1080p59.94 档位**：
  f4=13 走 SDM18（2×2，Vwin 1718），f4=14 走 SDM7（2×2，Vwin 2026）。
- 旧报告 03 §1.3“FF1080p59.94=eSM42→SDM18”与 09o/97“row109=eSM46→SDM7 实测”**并不互斥**，取决于用户 videoformat
  （MOV vs MP4）；把任一单独写成“唯一 1080p59.94 链”是**过度合并**。
- **未闭环项**：真机 `P1074915.MP4` 由 row109 产生（运行时 `drive_info` 绑定仅见 R321/R343/R361 转引，本轮离线**不能重证**）；
  `P1061690.MOV` 由 row66/67 产生只到“f4/MOV 家族+RCP 名+All-I 变体”的**多源强推断◇**。
  且 **param 指针无法区分 109/110**（共用 `0x1_1EAD38F8`，求 E4）。
  ⇒ 按任务要求：**“视频模式行冲突”写为未闭环**，需一次运行期 `drive_info` 采样的 key/fps/row 三元组才能裁决。

### 2.3 T0..T4 / T1b / aux 表（◆）

| 表 | file | 宽度 | 本轮直读关键值 |
|---|---|---:|---|
| T0 | `0x209E810` | u32[96] | `T0[42..45]=18`；`T0[46..49]=7`；`T0[30..33]=13`；`T0[66..69]=13`；`T0[0..3]=5/23/5/1` |
| T1 | `0x209E990` | u32[96] | `T1[42..45]=0x40000005/06/08/08`；`T1[46..49]=0x1000000E/0F/11/10`（高位段 0x4 vs 0x1，◇ 家族标签） |
| T2 | `0x20A1DB0` | u32[96] | `T2[0..3]=3`，`T2[4..5]=0xFFFF`（低 eSM=3） |
| T3 | `0x20A2050` | **u16[96]** | `T3[42..45]=5994/5000/4795/4800`；`T3[54]=11988` |
| T4 | `0x20A2130` | **u16[96]** | `T4[42..45]=60/50/48/48` |
| **T1b（新）** | `0x209EB10` | 42×u32 | 值只 ∈{3,9}；GOT 槽 `0x83D358`；被 getter 簇按 `+0x1C..+0x98` 当 eSM 字段读 |
| **aux（新）** | `0x20A1FA0`（144 B） | 混合 | 首 `0x0700050B...`；GOT 槽 `0x83C5D0/0x83C680/0x83C730/0x83C7E0/0x83C890` |
| **aux（新）** | `0x20A21F0` | u32 序列 | `1,2,3,...,9,0`；GOT 槽 `0x83CC10` |
| **aux（新）** | `0x20A1FB0` | 16 B 记录 | `{u64 ptr; u32 count; u32 flag}`×n；GOT 槽 `0x83CC18` |

### 2.4 GOT 指针块与访问函数（◆ 新）

| GOT 槽 file | 指向 | 读者 file | 语义 |
|---|---|---|---|
| `0x83BD20` | `0x1_1EAD4BB8`（容器头表） | `0x83BCC0` | 按 container idx（×0x10）取 {arr,count}，再按 24 B 行搜索 key；命中返回 1 |
| `0x83CD10` | T0 | `0x83CCFC` | `eSM=[ctx+0x1C]`；返回 T0[eSM]（SDM id） |
| `0x83CD40` | T1 | `0x83CD2C` | 返回 T1[eSM] |
| `0x83D350` | T2 | `0x83CF28` | 返回 T2[eSM] |
| `0x83CCE0`/`0x83CDD0` | T3 | `0x83CCCC`/`0x83CD80` | 返回 T3[eSM]（u16） |
| `0x83CC90`/`0x83CCB8` | T4 | `0x83CC34`/`0x83CC80`/`0x83CCA8` | 返回 T4[eSM]（u16） |
| `0x83D358` | T1b | `0x83CF10`、`0x83D014`…（14 处） | getter 簇：按 `+0x58/+0x64/+0x74/+0x88/+0x98` 等字段取 eSM → 索引 T2/T3/T4 |
| `0x83C5D0` | `0x20A1FA0` | `0x83C560` | aux 表访问（另 4 槽同表） |
| `0x83CC10`/`0x83CC18` | `0x20A21F0`/`0x20A1FB0` | `0x83CB80`/`0x83CB54`/`0x83CB8C` | aux 表访问 |

> 说明：`0x83BCC0` 之后的 `0x83BD20` 起是数据（GOT 槽），不是代码；`e1_mode.out.txt` 的 `TABLE ... qword_slots` 给了逐表槽位。

### 2.5 VCL/RCP 与真机文件交叉（◆）

| 真机文件 | ftyp/hdlr | 视频编码 | 音频 | 帧/GOP | 对应 RCP 名（指针数组 idx） |
|---|---|---|---|---|---|
| `P1074915.MP4` | `mp42` | `avc1` High(profile=100) level4.2、27.34 Mbps、1920×1080@59.94 | `mp4a` AAC-LC 48k 2ch 128 kbps（esds DSI `0x1190`） | 750 帧；**stss=25，IDR 间隔 30 帧** | `RCP_MODE_MP4_1920x1080_60P_60P_HIGH_IBBP_CABAC_28M`（idx 349） |
| `P1061690.MOV` | `qt  ` | `avc1` High 4:2:2(profile=122) level4.2、187.55 Mbps | **4×lpcm** 48k（每轨 408408 样本×3 B=24-bit） | 510 帧；**无 stss ⇒ 全 I** | `RCP_MODE_MOV_1920x1080_60P_60P_HIGH_IIII_CAVLC_200M`（idx 829） |
| `P1061691.MOV` | `qt  ` | `hvc1` Main10(profile_idc=2) level5.1、143.44 Mbps、3840×2160@29.97 | 4×lpcm 48k | 270 帧；**stss=18，IDR 间隔 15 帧** | `RCP_MODE_3840x2160_HEVC_420_IPPP_150M_29p_2CORE`（idx 3077） |

- RCP 名表：指针数组 `0x14DFA0` **1358×u64**（全部指向串池 `0x11F7DD8..0x120957A`，池内 `RCP_MODE_*` 恰 **1358** 条）（◆）。
  家族统计（`RCP_MODE_` 后第 1 段）：MP4 190 / MOV 147 / AVC 23 / 3840x2160 188 / 1920x1080 171 / 4096x2160 73 / 3328x2496 46 等。
- **GOP/IDR 不是统一值**：MP4 30 帧、HEVC 15 帧、All-I 每帧 ⇒ 由 RCP 档位决定；pb3 `0x52xxxx` 段有 `IDR/GOP/FrameRate` 参数字符串族（◆ 新）。
- **封装器在 postboot3**：`ftyp`（`0x5D77F8`；引用 `0x3161BC/0x31BBA0`）、`moov`（`0x5D7878`；7 处引用）、`mdat`（`0x5C6268`；23 处）、
  `stss`（`0x5D81B0`；`0x32F88C/0x3319DC/0x331C04`）、`stts`（`0x5D81B8`；6 处）、`avcC`（`0x5D8618`→`0x349CFC`）、
  `hvcC`（`0x5D8620`→`0x349DD0`）、`esds`（`0x5D79D8`→`0x31FAAC`）、`mp42`（`0x5D7818`→`0x3161EC` 等）、`qt  `（`0x5D7800`→`0x31625C` 等）（◆）。
  这与 09h“StcCodecIfEncMovVclAAC 在 postboot3”一致，但**封装 box 的直接写入点**是本轮新增。

### 2.6 码流环与编码器上下文（◆）

| 项 | 值 | 证据 |
|---|---|---|
| video 环 | base `0x4_C27E0000`、size `0xB400000`（180 MiB） | loader1 `file 0x0CCC/0x0CD8`（PA `0x082004CC/D8`）直写描述符 `+0x28/+0x30`；DTB `video-addr`=`0x4_AC000028` 指针 |
| shared_commem 描述符 | PA `0x4_AC000000`，9×u64：`+0x00=4`、`+0x08=0x4_AC100000`(size 0xC0000)、`+0x18=0x4_AC1C0000`(0x60)、`+0x28=video`、`+0x38=audio` | loader1 `file 0x0CA0..0x0CF4` 逐条 `str`（e4 输出） |
| 编码器上下文表 | base `0x1_150CE178`，5×`0x1268`；静态字面量槽 **20 处**（`0x150BD0..0x151B18`） | e1 输出 `qword@0x151388=0x1_150CE178`；05-media §9.4 的 API/字段 |
| 参数块 | `+0x11D0` 0x80 B（A/B/C 段）；`+0x11E8` 峰值门限；`+0x121C` 码率门限 | 05-media §9.4 §④（本轮复核 ctx 基址与字面量槽，不重跑其分派链） |

---

## 3. WF10 取景与显示：CE→MONI→VIF→DISP→LCD/HDMI/OSD

### 3.1 DISP ch1 真机活值（◆，两独立工件/会话）

| 偏移 | 名称 | page_16484000（会话 A） | disp_layer.txt（会话 B） | 来源/写者 |
|---|---|---|---|---|
| `+0x200` | LIDT[0] | `0x00000203` | `0x00000203` | `0x105CB30`（`str w1,[x20,#0x200]`） |
| `+0x204` | LIDT[1] | `0x00005220` | `0x00005220` | `0x105CB38` |
| `+0x208` | LISIZE | `0x028003C0`（960×640） | `0x028003C0` | `0x105D0E0` |
| `+0x20C` | ID 常量 | `0x03020100` | `0x03020100` | 三通道同值，无写者（硬连线常量） |
| `+0x210/+0x214` | Y 地址 | `0xC_A0106D00` | `0xC_A1D26D00` | `IM_DISP_Set_Addr`（`0x1_1D3B4xxx` 区间接写） |
| `+0x230/+0x234` | C 地址 | `0xD_A5EC6E00` | `0xD_A42A6E00` | 同上 |
| `+0x250/+0x254` | L0YHGA/L0CHGA | `0x600/0x600` | `0x600/0x600` | `0x105D0E8/F0` |
| `+0x270` | FHSIZE0 | `0x400`（1024） | `0x400` | `0x105D0C8` |
| `+0x280/+0x284` | LIDT_EXT | `0x103/0x220` | `0x103/0x220` | `0x1067410` 的格式 EXT；`+0x280` **不是** 640 |
| `+0x2C0` | THSIZE\|TVSIZE | `0x028003C0` | `0x028003C0` | `0x105D118` |
| `+0x1328/+0x132C` | OVSIZE/OHSIZE | —（页只到 0x3FF） | `disp_ovsize=[0x280,0x3C0]`；`disp_outsize=[0,0,0x280,0x3C0]` | `0x1060BA0/BA8` |
| `+0x1440..` | CLBDT[0..15] | — | `disp_clbdt=[0x00808000,0×15]` | `IM_DISP_Set_Color_Bar 0x105ECA0` |

- **960×640 = `LISIZE`、`THSIZE|TVSIZE`、`OVSIZE/OHSIZE` 三处一致**；`pitch 0x600=1536 B`、`FHSIZE0=1024`
  ⇒ “1024×12-bit packed、960 有效 + 64 padding”的格式结论获得**真机直证**（此前只有模拟器 live）。
- `+0x800` 显示位置写者 `IM_DISP_Set_Display_Position 0x105E0B0`（只写 X/Y，`ldr w1,[x19]; str w1,[x20,#0x800]`）◆。
- ch0/ch2 各仅 6 个非零字（`+0x0/+0x100/+0x204/+0x20C/+0x284/+0x2A8`），无 LISIZE/pitch/FHSIZE ⇒ **ch1 是唯一活动显示通道**（◆）。
- `page_1648F000`（DISP+0xF000）：`+0x100=0x02100033`、`+0x180=0x1649`（◆ 新活值；语义 ○，暂列“DISP 高端窗口状态字”候选）。

### 3.2 VIF 裁剪（◆ 静态闭环）

| 结构 | 地址 | 本轮解码 | 结论 |
|---|---|---|---|
| VIF T | `0x4_17CE84B8`（`vif_t.txt` 76 words） | Y=`0x4_4F273680`、C=`0x4_52603700`（`+0x18/+0x1C`、`+0x20/+0x24`）；`+0x28/+0x2C=0x600`；`+0x48/+0x4C=960/640`；`+0x58/+0x5C=960/640` | **W/H 与 crop 都是 960×640 满宽 ⇒ H3′（480/3042 半宽）字节级排除**；crop 矩形=960×640 |
| VIF D | `0x4_17CE8688`（`vif_d_ch1.txt` 38 words） | 仅 dump 内 `+0x04=1`，其余 0（含 `0x58` crop=0） | 菜单态 D 描述符未初始化 ⇒ 预览 live 描述符需取景态采集（○，与 442/12-format-disp 边界一致） |

### 3.3 HDMI 与 OSD/FDL

- **HDMI-TX1 `0x16496000`**：页内 74 个非零字（`+0x90=0xE400`、`+0x94=0x3FF0000`、`+0x98=0x3FFFFFFF`、`+0xA0=0x3A44024`…）；
  **HDMI-TX2 `0x16497000`**：150 个非零字（`+0x00=0x5412`、`+0x1C=0x68000000`、`+0x20=0x200FF701`…）（◆ 真机页）。
  两路窗口基址只在 **IEFW 资源表** `file 0x114A228/0x114A240` 登记，app 代码 0 处字面量/直接 adrp 引用（◆ 负结果）。
- **显示 gamma/LUT（FDL 消费者）描述符** `file 0x11499C8`：16 B 记录，按通道给出
  `src = DISP ch 窗口 +0xA80/+0xA94`（`0x16480A80/0x16484A80/0x16488A80`…）、
  `dst = 0x16C8C000/0x16C8D000/0x16C8E000`（三路显示 gamma/LUT），另带 `0x1E6DE2xx` 子表指针（◆ 新，逐条见 e3）。
  app 内 **0 处 adrp+add 直接引用该描述符表**（◆ 负结果）⇒ 由 IEFW 资源机制/其它组件消费，未定位 ○。
- 与 E57（26_osdover 的 FDL Font 字体容器）为不同层：本轮只闭合**显示 FDL/LUT 数据面描述符**，**字体解码语义**仍以 `101/107/116` 的边界为准（不宣称字体位流已解）。

### 3.4 VdOut → crop → VIF（◆ 新消费者链）

```
0x97E190（唯一静态读者）
  ldr x22,[GOT 0x97ED90]=0x10FA66C70（DRAM 运行对象）；memcpy 0xA8 → 栈
  ldr x0,[GOT 0x97EDA0]=0x1_1EAF1280（VdOut 静态表 24×44 B）
  loop cmp #0x18, stride 0x2C：match [row+0] == [ctx+0x14]（id）
  取 row +0x0C/+0x10/+0x14/+0x18/+0x1C/+0x20/+0x24/+0x28
  → 摊成栈 +0x190..+0x1CA 的 14×u16 crop 结构 → bl 0x11D3C1440（file 0x98B440，crop/VIF setter 候选◇）
```

- 这补上了 728a 的“VdOut 唯一读者 0x97E190”只有地址没有消费链的缺口；**VdOut 字段在本固件里进入 crop 配置**，而非直接进 DISP 层。
- `+0x1C=2530/2536`、`+0x20=512` 两个字段语义 ○；`+0x24=V_start` 副本、`+0x28=8`（=H_start−2 的重复）为 ◇。

### 3.5 WF10 ○ 升级审计（268 个 ○ 的处置；按主表统计）

| 类别（stage） | 旧包 ○ 数 | 本轮能否静态升级 | 处置 |
|---|---:|---|---|
| DISP 未登记槽位（SLOT-*） | 72 | 不能升语义：0x2xx 段在 app 双向 0 写者/0 读者（120 方法复核），真机 ch1 除 `+0x20C` 全 0 | 保持 ○；观测需求：**取景 live（normal 模式）下 ch1 0x2xx 全 64 字 + SDK 名表**；本批新增 `+0x20C=0x03020100`、`+0x280=0x103`、`+0x284=0x220` 的 ◆ 值（已命名部分） |
| DISP MMIO（HW-*，含 94 槽） | 94 | **部分**：已命名槽（LIDT/LISIZE/pitch/FHSIZE0/HSP0/THSIZE/IDSH0/OVSIZE/OHSIZE/显示位置/CLBDT）全部升 **◆**（真机两会话 + writer 指令）；`0x1648F000` 页新增 2 个 ◆ 活值 | 剩余未命名槽保持 ○；观测需求：**取景态 DISP 全窗口快照**（服务模式菜单态只活动 ch1 层） |
| DISP 72 槽分类（DS-*） | 66 | 不能：66 槽无 writer/reader 且真机全 0；只有 `+0x20C`（常量）/`+0x294/+0x29C`（64 位高半）可定 | 保持 ○（120 已给 6 槽定论）；观测需求=SDK 头文件/名表 |
| MONI MMIO | 32 | **不能**：已命名 12 槽（MONIVD/MONIHD/MONIEPF ×4ch）缺 live 值；12 槽名表跳空；`+0x58` 保留区 | 观测需求：**服务模式读 `0x16002C00..0x16002F5F` 四通道**（当前 22 页清单不含 0x16002Cxx）+ MONI 名表定位 |
| 其它（FDL 偏移表/osddata/0x600/左半根因） | 4 | `0x600`=1024×12-bit 已由真机 pitch/FHSIZE0 加固（◇→◆ 证据），FDL/osddata 消费者仍缺 | 观测需求：FDL 字体指令流最后一步 + osddata 装载器（`101/107/116` 边界） |

**净结果**：本批把 WF10 中 **19 个已命名 DISP/VIF/HDMI/FDL 相关 ○/◇ 事实升为 ◆**（rows.csv 的 MED-0050..0078），
但 **66 个未命名 0x2xx 槽 + 32 个 MONI ○ 仍需 live/名表观测**，不以猜测升格。

---

## 4. WF11 音频：MIC→ADC→DSP→PCM/AAC→封装

### 4.1 AVIO 0x0E200000（◆ 真机页 + 访问面）

| 项 | 值 | 证据 |
|---|---|---|
| 真机页非零（40 字） | `+0x18=3 +0x1C=3 +0x20=6 +0x34=0x3F`；`+0x100=1 +0x108=1 +0x110=8 +0x114=0xFFF8 +0x11C=1 +0x120=1 +0x128=0x7FFF`；`+0x134..+0x140=0x400000×4`；`+0x14C=1` | `page_0E200000.bin`（1 KiB） |
| 访问函数 | `audio_get_adu_reg` file `0x3DBE20`：`mov x0,#0xE200000` + 33 个 movz/movk 常量 `0x0E200004..0x0E200094` | e4 输出 |
| 会话差异 | `avio.txt` 16 B 全 0 与页面非零矛盾 ⇒ 不同采集会话；**引用 AVIO 活值必须标会话** | e4 输出 |
| 通道尺寸候选 | `+0x134..+0x140 = 0x400000`（4 MiB）×4，与 09h 的“ch0 0x134–0x140”候选一致（语义 ◇） | e4 输出 |

### 4.2 Codec、I2S/BCLK（◆ 写序逐调用点）

- Codec 控制帧：4 B 大端寄存器地址（bit31=R/W）+ 2/4 B 数据（`AudioICIf_SendData` file `0x748540`）⇒ **Cirrus 32-bit SPI 帧，不是 I2C**（复核 09h §4.1，◇）。
- **AIF 写序（08c `crus_write_calls.csv` 220 条逐调用点，◆）**：

| 寄存器 | AIF1 / AIF2 | 写入值 | 语义 |
|---|---|---|---|
| `0x102` Sample_rate | 共享 | `3` → `4`（两次配置） | 采样率档 |
| `0x500/0x540` BCLK_Ctrl | AIF1/AIF2 | **`0xD` → `0xF`** | I2S 位时钟控制/分频 |
| `0x504/0x544` Format | AIF1/AIF2 | `2` | 数据格式=2（I2S） |
| `0x507/0x547` Frame_Ctrl_1 | AIF1/AIF2 | `0x1820` | 帧长/时隙 |
| `0x519/0x559` TX Enables | AIF1/AIF2 | `3` | 双声道 TX 全开 |
| `0x51A/0x55A` RX Enables | AIF1/AIF2 | `3` | 双声道 RX 全开 |

- I2S 格式枚举串 `AIF_I2S_FORMAT_L_JUST/R_JUST/I2S`（app `0x1530BE0/BF8/C10`）；AVIO 名表 `AudioClockControl`/`AudioClockOutEnable(0:Slave,1:Master)`（`0x15375C0/E0`，◆）；
  两者在 app 内 **0 处 adrp+add 直接引用**（◆ 负结果，名表消费方式未定位 ○）。

### 4.3 AAC / LPCM 与封装（◆ 真机文件交叉）

- `convAudioBitrate`（pb3 file `0x14AD10`）：`bps = 枚举×1000`（0x20→32000、0x30→48000、0x80→128000、0x180→384000…）◆。
- `convAudioSamplingRate`（pb3 file `0x14AF30`）：0/1/2/4/5/6 → 48k/44.1k/32k/96k/192k/24k ◆。
- **AAC 1024 样本/帧（真机验证）**：`P1074915.MP4` 音频轨 589 帧 × 1024 = 603,136 = `mdhd_duration`；`esds` DSI `0x1190` = AAC-LC 48 kHz stereo；
  平均 333 B/帧 ↔ 128 kbps/375=341 B（VBR 偏低）◇。
- **MOV 音频 = 4 条 LPCM**：`P1061690/91.MOV` 各 4 条 `lpcm` 轨，48 kHz、每轨 408,408 样本×3 B（24-bit）；与 MP4 的单条 AAC 2ch 形成封装差异（◆）。

### 4.4 PCM 环（新静态锚点；消费者仍边界）

| 项 | 值 | 证据 |
|---|---|---|
| **base** | **`0x4_ACF08000`** | loader1 file `0x0CE0..0x0CEC`：`mov x1,#0x8000; movk #0xacf0,lsl16; movk #4,lsl32; str x1,[x0,#0x38]`（x0=`0x4_AC000000`）◆ |
| **size** | **`0x180000`（1.5 MiB）** | loader1 file `0x0CF0..0x0CF4`：`mov x1,#0x180000; str x1,[x0,#0x40]` ◆ |
| DTB | `shared_commem` 的 `audio-addr`=`0x4_AC000038`、`audio-size`=`0x4_AC000040`（指针值）；`status`：`linux_v27.dtb`=**disable**、`dtb_x27_cam.dtb`=okay | e4 输出 ◆ |
| 消费者 | **未定位**：app/rtos/pb3 对 `0x4_ACF08000` 均 0 个 qword 字面量（◆ 负结果）；与 524 §13 一致 | e4 输出 ○ |

> **边界句（保留 403/524 口径）**：PCM 环的 **base/size 已由 EL3 loader1 + DTB 双源定位（◆）**；
> 但**读写者/描述符传递仍不是静态字面量可判**（○）——不把“static 已定位”写成“运行期已闭环”。

### 4.5 RTOS 音频对象（◆）

| 对象 | file | 字段 |
|---|---|---|
| DEV `AUDIN` / `AUDOUT` | `0xA8420` / `0xA8450` | class `0x41`、id `0xBA`/`0xBB`；名字串在 `0xA8430`/`0xA8458` |
| Task `AUD_IN` / `AUD_OUT` | `0xA9B40` / `0xA9BA8` | attr 3/4、prio 27/56、栈 0x3000/0x8000；名字指针表 `0xACEF8` |

---

## 5. 对 443 的增补/勘误总表

| 类型 | 条目 | 内容 | 证据 |
|---|---|---|---|
| **勘误 E1** | 录制域行数 | 436 → **422**（直播域 80 → 94） | `e1_mode.out.txt`/`rows_516.csv` |
| **勘误 E2** | postboot3 VA 基址 | 09h 的 `0x1_21576000` → **`0x1_1F416000`** | e4 convAudioSamplingRate 段 + `0x180550` 反汇编 |
| **勘误 E3** | `convAudioFrame*` 地址 | file `0x525320/0x525378` 是字符串不是函数 | e4 AAC 段 |
| **勘误 E4** | row109 param 唯一性 | row110 与 row109 共用 param `0x1_1EAD38F8` ⇒ 不能单凭 param 判行 | e1 ROW 段 |
| **勘误 E5** | AVIO “读 0” | 首字=0 与 40 非零字并存；标注会话 | e4 AVIO 段 |
| **勘误 E6** | OVSIZE/OHSIZE “必须 live” | 服务模式工件已有真机 640/960 | e3 OVSIZE 段 |
| **增补 1** | 容器/行/GOT/访问函数 | 18 容器逐表 f4/fps、T1b+3 aux 表、GOT 槽↔访问函数映射 | §2.1/2.3/2.4 |
| **增补 2** | 封装器盒写入点 | pb3 ftyp/moov/mdat/stss/stts/avcC/hvcC/esds/mp42/qt 全部定位 + 引用点 | §2.5 |
| **增补 3** | IDR/GOP 实测 | MP4 30 帧、HEVC 15 帧、All-I 每帧；pb3 IDR/GOP/FrameRate 参数名族 | §2.5 |
| **增补 4** | DISP/VIF/HDMI 真机值 | ch1 层全命名槽两会话值、OVSIZE/OHSIZE、CLBDT、VIF T crop、HDMI 两页 | §3.1–3.3 |
| **增补 5** | FDL/LUT 描述符 | file `0x11499C8` 三路 src/dst/子表结构解出（消费者 ○） | §3.3 |
| **增补 6** | VdOut 消费链 | 0x97E190→栈上 crop 结构→0x98B440 | §3.4 |
| **增补 7** | AVIO 真机面 | 40 非零寄存器 + 33 个访问地址 + 通道尺寸候选 | §4.1 |
| **增补 8** | PCM 环锚点 | base/size 由 loader1+DTB 双源定位；消费者仍 ○ | §4.4 |
| **增补 9** | 音频封装差异 | MOV=4×LPCM vs MP4=AAC 2ch（真机文件直证） | §4.3 |

---

## 6. 未闭环清单（○，含缺哪项观测）

| # | 未闭环项 | 现状 | 缺的观测/证据 |
|---|---|---|---|
| 1 | **row109/eSM46 vs row66/eSM42 的真机归属** | 两行结构均 ◆；“哪一行产生真机哪个文件”无离线判据 | 运行期 `drive_info` 三元组（row/key/fps）；或 R321/343/361 原始 dump 的 key 字段复核 |
| 2 | MOV 1080p59.94 的读出归属 | 仅 f4/MOV 家族+RCP 名+All-I 变体多源推断 ◇ | 同 #1 |
| 3 | T1 高位段（0x4 vs 0x1）语义 | 两族明显不同，语义未定 | 运行期 eSM 上下文对象（+0x1C 之外字段）dump |
| 4 | T1b/3 aux 表语义 | 值 ∈{3,9}、被 getter 簇读，语义未定 | 取景/录制两态下 aux 表内容 + 调用者栈回溯 |
| 5 | 编码器 MCE/RCM MMIO 基址与写者 | 仍黑箱（05-media §9.4 结论未变） | RTOS NoC 窗口/运行期读表 |
| 6 | DISP 66 个未命名 0x2xx 槽 + 94 槽中的未命名部分 | 无 writer/reader、真机全 0 | 取景 live 全窗口快照 + SDK/名表 |
| 7 | MONI 32 个 ○ | 缺四通道 live 值与名表 | 服务模式读 `0x16002C00..0x16002F5F` |
| 8 | FDL/LUT 描述符的消费者 | app 0 直接 xref | IEFW 资源装载器/其它组件；显示 gamma 写入时序 |
| 9 | VIF D 实时 crop 矩形 | 菜单态全 0 | 取景 live 时 `D+0x58..+0x67` |
| 10 | OSD/FDL 字体位流最后一步 | 101/107/116 边界未变 | 模板号/位宽语义 + 渲染验证 |
| 11 | PCM 环读写者 | base/size 已定位，消费者 0 字面量 | 运行期描述符传递/AUD_IN/AUD_OUT 指针 |
| 12 | AVIO 通道窗/通道基址语义 | 0x134..=4 MiB 候选、通道 stride 0x1000 来自 09h | AVIO live 会话对齐 + 通道描述符 |
| 13 | HDMI-TX1/TX2 写者 | 两页活值在，app 无字面量引用 | HDMI 组件/IEFW 消费者定位 |

---

## 7. relations.csv（写者→读者结构化）

30 行，覆盖：模式表（静态表→0x83BCC0/0x83CCFC 等 getter）、SDM（运行期 builder→per-mode switch）、VdOut（静态表→0x97E190→0x98B440）、
video 环（loader1→VCL StcRing）、编码器上下文（分配器/消费者）、RCP 名表（静态→分派器）、封装（pb3 box 写入→写卡）、
DISP 各命名槽（setter→硬件）、VIF T（运行期合成→VIF 硬件）、FDL/LUT（静态描述符→IEFW ○）、
AVIO（访问函数→硬件）、Codec AIF/BCLK（CRUS_Initialize→SPI Codec）、AAC（convAudio*→编码器）、PCM 环（loader1→AUD_IN/OUT ○）。
字段固定 `rid,subject,writer,reader,condition,evidence,confidence`；同 rid 可多行。

---

## 8. 复跑（全部离线）

```bash
cd <workspace>
# 1) 模式表/516 行/T0..T4/GOT/访问函数（输出 evidence/e1_mode.out.txt + rows_516.csv）
.venv-mac/bin/python analysis/443-deep-data/05-media/evidence/e1_mode.py
# 2) 3 个真机文件全 box 解析 + pb3 封装器 xref + RCP 名表（e2_mp4.out.txt / e2_mp4_files.json）
.venv-mac/bin/python analysis/443-deep-data/05-media/evidence/e2_mp4.py
# 3) DISP/VIF/HDMI/FDL/VdOut（e3_disp.out.txt）
.venv-mac/bin/python analysis/443-deep-data/05-media/evidence/e3_disp.py
# 4) AVIO/Codec/AAC/PCM 环/DTB/RTOS（e4_audio.out.txt）
.venv-mac/bin/python analysis/443-deep-data/05-media/evidence/e4_audio.py
# 5) 生成 rows.csv/relations.csv/MANIFEST.sha256
.venv-mac/bin/python analysis/443-deep-data/05-media/evidence/gen_rows.py
# 6) QA（18 列/rid/◆ 比例/证据路径/MANIFEST/合规）
.venv-mac/bin/python analysis/443-deep-data/05-media/qa.py   # 期望 RESULT: PASS
```

> 注：`e2_mp4.py` 的 pb3 VA 基址已按 §1.3-E2 改为 `0x1_1F416000`（文件偏移结论不受基址影响）。

---

## 9. 合规

- 未写 AES 密钥本体/指纹、相机序列号、公网 IP、口令、构建机用户名；未复制固件/签名/公钥原始字节。
- 未修改 `analysis/443-S5M2X_V27_交付包`、`analysis/443-data`、`INDEX/TODO` 或任何共享文件；
  全部新增只写 `analysis/443-deep-data/05-media/`（含 `evidence/`）。
- 未连接相机、未启动 QEMU、未访问网络、未写 NAND、未修改固件包或镜像。
