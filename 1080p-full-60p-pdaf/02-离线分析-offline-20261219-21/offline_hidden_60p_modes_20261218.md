# round11 · 离线：隐藏 / 所有 60p RecMode 的 eSM→T0→SDM→h→PD 判定

> 2026-12-18 · 子代理 `hidden-60p-modes` · **全程只读离线**（未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM；只写本文件）。
> 口径：`file` = `work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）；`VA = file + 0x1_1CA36000`；`PA = VA + 0x3_00000000`。
> 证据级：**◆** 逐指令/逐字节/表直读（本次复算或旧报告已钉死）｜**◇** 控制流+数值自洽的强推断｜**○** 未闭环。
> 输入：`829/830/833`、`144`、`340`、`443 §119.45/§5`、`143/288`、`682/685/686/691/708/723/728d`、`work/resmap/resmap_{master,sdm}.csv`、`work/apscpdaf/recmode_60p.csv`、`work/mov_console_wire/recmodes.csv`、`work/hiddenfeat/{recmode_table.tsv,sw_cases_cs.txt}`、`work/round11/{pdaf_other_modes,offline_normal_video_flow_20261218,offline_factory_debug_entries_20261218,offline_apsc60_control_20261217,offline_esm_rows_20261217}.md`。
> **口径纠偏**：`0x209E810` 是 **T0（eSM→SDM）**，不是 RecMode 表（443 §2.1 曾把它写成"RecMode 表"）；真正的 RecMode 表是 `0x1CAE260`。`resmap_master.csv` 的 `menu` 列是**几何族标签**，不是市场名（340 §7-3）。

---

## 0. 一页纸（先看这屏）

1. **◆ RecMode 60 B 记录里没有 eSM / SDM / h / use**。只有编码/容器参数：`id, rectype, framerateN/P, codec, yuv, system_bps, frametype, recsize, phototype, rcpmodeN/P, modename, versionmode`（+ `aspect/calcaspect/size` 另一个 getter）。`framerateN=4` 就是 59.94p（PAL 侧 `framerateP=8`=50p）；`recsize` 是**输出分辨率枚举**（7=4096×2160、11=3840×2160、12=1920×1080、13=1280×720、23=2048×1080、9=3328×2496…），不是传感器几何。
2. **◆ 真正的 eSM 在「18 容器 × 516 行」的 24 B 行表**（`0x209EBB8` 头 / `0x209ECD8` 起）：`{key, f4, eSM, fps, param}`，`eSM = 行+8`。`f4`=格式族（13 MOV / 14 MP4 / 15 ProRes / 12 平台），`key = area<<8 | mode_id`（FULL 0x000 / APS-C 0x100 / PIXEL 0x200；直接读 `0x20A0190` key=0x100 的 param 字节 7=1、`0x20A0280` key=0x200 的字节 8=1 已复核）。**RecMode id 不参与行查找**（行选择是 64 位 UI selector → `0x83D7F0` → 容器 → `0x83B180` 按 key 找行 → `0x83B280` 读 eSM）；**固件里没有 RecMode→eSM 的索引表**（◆ 负结果：453 E113、340 §7、443 §3.3）。两条链只有菜单层的 `v_quality` 项是公共点：`quality code → RecMode`（开关 VA `0x11CF85950`，506 case）与 `(videoformat, area, fps) → 行` 各自独立。
3. **◆ 链路**：`行+8 → eSM → T0[0x209E810][eSM] → SDM id → SDM body`（24×0xC0，指针表 `0x20C4320`）→ `h=+0x24 / v=+0x26`、`+0x8E`=PD enable、`+0x90..+0x98` tPdaf、`+0x9E..+0xBB` area（f0c=`+0xA2`、d1=`+0xA4`、f28=`+0xB0`、d2=`+0xB2`）。本次复核：`T0[30]=13, T0[42]=18, T0[46]=7, T0[66]=13`。
4. **◆ 原生 PD 使能的 SDM 只有 {1,12,13,23}**（h=1 + `+8E=1` + f0c=f28=4 + d1=d2 同值）。**60p 可用的只有 SDM13**（SDM12 无 60p TG，只 48/50p；SDM1 无 60p 行；SDM23 只在 usage 小表）。SDM11 虽然 h1v1，但 `+8E=0`、f0c/f28=0且只有 2.57:1 宽幅 → 不产 PD。
5. **◆ 隐藏 60p 全是 4K/C4K/UHD 60p（recsize 7/11）**：→ 只能 APS-C/PIXEL → **eSM30 / eSM66 → T0[30|66]=13 → SDM13（h=1,v=1，+8E=1，7-wide 原生）→ 有 PDAF**。**但这是 APS-C 裁切（4160×2320，≈1.46×），不是全幅**；与普通 4K60 100M 菜单档**同一条读出**，隐藏档只差码率/编码（v_quality→RCP），不差 eSM/SDM。
6. **◆ 全幅 60p 无 PD 是设计**：FULL 60p 行只有 `eSM42→T0[18]→SDM18`（h2v2，+8E=0，f0c=0）与 `eSM46→T0[7]→SDM7`（h2v2，+8E=0）。24 个 SDM 里**没有**「全幅 16:9 60p + h=1」；全幅 4K60 被行速率证否（144 §4.2：3422 行 > 2600 行周期）。**唯一 60p→h=1 的录制路径 = APS-C/PIXEL SDM13**。
7. **◆ SDM11/SDM23 与任何 RecMode 无关**：它们只在 `list0 / list10–17` 的 **usage/live 小表**，`key` 是 usage 名索引（0 live、1 live2、0xB afpd2、0xD zmCenter、0xE zmCenter2、0xF zmPinp、0x13 lowLive、0x14 highLive）；录制域 `list1–9` 没有任何一行落 SDM11/23。**无隐藏 RecMode 落 SDM11/23**；SDM10 stock 无引用，只有我们 361 的 `T0[46]=10` 补丁把 MP4 行变成 h1v3（不是隐藏档）。
8. **◆ 830 的 UI 门（可行性）**：9 个隐藏 60p 里 **5 个**本来就是正常菜单档（4k60p200T=mov_60p_200mbps_c4k_422_10bit、600T、800T、Proxy=mov_60p_200mbps_4k_422_10bit、ProxyEnc=mov_60p_800mbps_4k_422_10bit；另 2 个正常档 prores_c4k/mp4lite 是 30p）→ 门只是**介质/格式族**（600/800M 等要 SSD）；`qfhd60mov/qfhd60mp4` 有 selector 但本机无 150M 60p 菜单名；`ProxyAsura/ProxyProres` **无 selector、无菜单、无 PTP**（死档，只有 mov 控制台或改固件）。eep 无门，`setsetting` 不能写 RecMode。**就算启用，也只改编码，不换 eSM/SDM**。
9. **◆ `prores_c4k`(0x3DF) / `mp4lite`(0x489) 不是 60p**：两者 `framerateN=3`（29.97p）；`prores 0x3F7`、`raw 0x3E5` 也是 29p。它们不在 60p 集合。30p 的这些档按画幅落 30p 行族（FULL→eSM34→SDM1；APS-C→eSM30→SDM13，均 h1v1 原生 PD；◇）——不影响 60p 判定。
10. **◇ 判定一句话**：**全幅 60p 无 PD 是设计（除 APS-C/PIXEL 的 SDM13 外）**。隐藏档不提供「全幅 60p + h=1」的另一条路；要全幅 16:9 60p + PDAF 只能造新 h1 SDM 链（S9 SDM24 式），不是开关/隐藏档能解。

---

## 1. 链路与表：RecMode 里没有 eSM，eSM 在 516 行里

### 1.1 三层表（file 偏移）

| 层 | 地址 | 规模 | 字段 | 有 eSM? | 有 h? |
|---|---:|---|---|---|---|
| **RecMode 表** | `0x1CAE260`（VA `0x1_1E6E4260`） | 650 × `0x3C`(60 B) | `+0 id, +4 rectype, +8 frN, +0xC frP, +0x10 codec, +0x14 yuv, +0x18 system_bps, +0x1C frametype, +0x20 recsize, +0x24 scantype, +0x28 phototype, +0x2C rcpN, +0x30 rcpP, +0x34 modename[4], +0x38 versionmode` | **✗** | **✗** |
| （getter 另算） | — | — | `aspect / calcaspect / size`（`0x42C510/…`，831 §1.3） | ✗ | ✗ |
| **18 容器头** | `0x209EBB8` | 18 × 16 B `{u64 arr; u32 count}` | 选择子 bit 域 → 容器（`0x83D7F0`） | — | — |
| **516 行** | `0x209ECD8` 起（list1 `0x209FA70`…） | 516 × 24 B `{u32 key, u32 f4, u32 eSM, u32 fps, u64 param}` | **`+8 = eSM`**, `+0xC = sensor fps(整数)`, `+4 = f4 格式族`, `+0 = key` | **✓** | ✗（h 在 SDM） |
| **T0** | `0x209E810` | 96 × u32 | **eSM → SDM id**（`0x83CCF0`，literal `0x83CD10`） | — | — |
| **SDM body** | `0x20C3120`…（24×0xC0，按 id 见 `resmap_sdm.csv`） | 24 | `h +0x24, v +0x26, Hwin +0x14, Vwin +0x1A, Hact +0x3E, Vact +0x40, +0x8E PD-EN, +0x8C 44B门, +0x8A 分支, +0x90..98 tPdaf, +0xA2 f0c, +0xA4 d1, +0xB0 f28, +0xB2 d2, +0x9E..BB area` | — | **✓** |

**RecMode 60B 里没有任何 eSM/SDM/h/use 字段**；`fps` 只是 `framerateN/P` 枚举码（`4`→59.94/60，`3`→29.97/30，`12`→48，`14`→120，`15`→240…），`recsize` 只是输出尺寸枚举（实测：7=4096×2160、11=3840×2160、12=1920×1080、13=1280×720、23=2048×1080、9=3328×2496、21=3392×2544、31=3840×2560…）。**所以「RecMode id → eSM」在固件里没有表/没有公式：只能由 (f4 族 × 画幅 area × fps 组) 找行族。** 一个 RecMode 可以对应多行（换画幅），多个 RecMode 共享同一行（换码率/编码）→ row→RCP 一对多（443 §3.3/§5.3）。

### 1.2 行选择（不是 RecMode）

```
UI: videoformat(f4) + area(FULL/APS-C/PIXEL) + fps 组
        → 64 位 selector ── 0x83D7F0(selector,&hdr) → 容器 0–17
        → 0x83B180(handle) 用 key 在容器内线性找行（key = area<<8 | mode_id）→ handle
        → 0x83B280(handle) = u32[row+8] = eSM
        → 0x83B440 填 sDriveInfo {+0 f4, +0x1C eSM, +0x20 fps, +0x24 flag, +0x28 param}
        → 0x83CCF0: T0[eSM] = SDM id → 0x83EC90 解析 SDM body
```

- `key = area<<8 | mode_id`：FULL `0x000` / APS-C `0x100` / PIXEL `0x200`；`mode_id` 全局分配、跨 f4 不重叠（443 §1、§5.2）。`param` 块 `+7=1`→APS-C、`+8=1`→PIXEL、两者 0→FULL（288/340；本次直读 3 行复核）。
- **RecMode id 不进** `0x83D7F0` / `0x83B180`；`quality code → RecMode`（VA `0x11CF85950` 的 506-case switch）与 `row → RCP`（经 RecMode 的 rcpN/rcpP）是**两条独立链**，只在 `v_quality` 项（分辨率/fps/码率）这一菜单层共享语义。**quality code 如何生成 = ○**（830 §7-1、443 §3.3）。
- 18 容器分工（443 §2.1）：`list1/2/3`=59.94/50/24Hz 主录制表（113/70/51 行）；`list4–9`=VFR/S&Q（36/36/36/36/22/22）；**`list0`=14 行、`list10–17`=各 10 行 = usage/live 小表**（f4∈{0,1,2,4,7,8}，key=usage 名索引）——**不是 RecMode 菜单**。

### 1.3 有没有 PD：SDM 层判据（◆）

PD 原生 = `h==1` 且 `+0x8E==1` 且 `+0x8A==0` 且 `f0c==f28==4` 且 `d1==d2`（并配原生 tPdaf/area）。24 个 SDM 里**只有 {1,12,13,23}** 四项同时满足（`pdaf_other_modes` §1.3）：

| SDM | h×v | Hwin×Vwin / Hact×Vact | +8E | +8C | +8A | tPdaf (X,Y,IH,IV0,IV1) | f0c/f28 | d1/d2 | area (o1[5],o1[6],o2[5],o2[6]) | PD |
|---:|---|---|---:|---:|---:|---|---|---|---|---|
| **13** | **1×1** | 4164×2348 / 4160×2320 | **1** | 1 | 0 | (13,85,2,12,0) | 4/4 | 12/12 | 0,0,0,0（native 7-wide） | **✓ 原生**（APS-C/PIXEL 4K/C4K/FHD 24–60p） |
| **1** | 1×1 | 6084×4070 / 6064×4040 | 1 | 1 | 0 | (13,81,2,12,0) | 4/4 | 12/12 | 6055,3997,6055,3997 | ✓（FULL ≤30p；无 60p 行） |
| **12** | 1×1 | 4164×2800 / 4160×2772 | 1 | 1 | 0 | (13,83,2,12,0) | 4/4 | 12/12 | 0,0,0,0 | ✓（APS-C 3.3K 24–50p；无 60p TG） |
| **23** | 1×3 | 6084×1352 / 6064×1342 | 1 | 1 | 0 | (13,37,2,4,0) | 4/4 | 4/4 | 6055,1333,6055,1333 | ✓（6K 3:2 48/50/60p；**仅 usage 小表**） |
| 11 | 1×1 | 6084×2388 / 6064×2360 | **0** | 1 | 0 | (13,81,2,12,0) | 0/0 | 0/0 | 0 | ✗（h=1 也不产 PD） |
| 18 | 2×2 | 3042×1718 / 3032×1708 | 0 | 1 | 0 | (13,81,2,6,0) | 0/0 | 0/0 | 0 | ✗（h=2） |
| 7 | 2×2 | 3042×2026 / 3032×2012 | 0 | 1 | 0 | (13,77,2,6,0) | 0/0 | 0/0 | 0 | ✗（h=2） |
| 16 | 3×3 | 2028×1164 / 2020×1156 | 0 | 0 | 0 | (13,81,2,4,0) | 0/0 | 0/0 | 0 | ✗（120p 全幅） |
| 22 | 2×2 | 3042×1186 / 3032×1176 | 0 | 1 | 0 | (13,79,2,6,0) | 0/0 | 0/0 | 0 | ✗（APS-C 120p） |
| 5/4/6/15/19/20… | 3×3 / 3×6 / 2×2 | … | 0 | 0 | 0 | … | 0/0 | 0/0 | 0 | ✗（高帧率/活表） |

> 补充：SDM10 stock = h1v1、+8E=0、f0c=0、T0 无引用（空槽）；只有 361 把 `T0[46] 7→10` 后它才被 eSM46（MP4 行）当 h1v3 用（patch，不是隐藏档）。

---

## 2. 60p 的行网格（stock）：**行族 × 画幅 → eSM → T0 → SDM → h → PD**

> 同一条 RecMode 可以因**画幅设置**落不同行；下表是全 90 条 60p 行（`work/apscpdaf/recmode_60p.csv`，18 容器全量）的汇总。

| 行族（fps=60） | f4 | key（变体 A/B） | eSM | T0 | SDM | h×v | +8E | PD |
|---|---:|---|---:|---:|---:|---|---:|---|
| **APS-C 16:9**（4K/C4K/FHD 裁切） | 13 MOV | `0x0100/0x0101` | 30 | 13 | **13** | **1×1** | 1 | **✓** |
| ｜ | 14 MP4 | `0x010E/0x010F` | 30 | 13 | **13** | 1×1 | 1 | **✓** |
| ｜ | 15 ProRes | `0x011B/0x011C` | 30 | 13 | **13** | 1×1 | 1 | **✓** |
| ｜ | 12 平台 | `0x0142/0x0143` | 30 | 13 | **13** | 1×1 | 1 | **✓** |
| **PIXEL 16:9**（1:1 裁切） | 13 MOV | `0x0200/0x0201` | 66 | 13 | **13** | 1×1 | 1 | **✓** |
| ｜ | 14 MP4 | `0x020D/0x020E` | 66 | 13 | **13** | 1×1 | 1 | **✓** |
| ｜ | 15 ProRes | `0x021A/0x021B` | 66 | 13 | **13** | 1×1 | 1 | **✓** |
| ｜ | 12 平台 | `0x0245/0x0246` | 66 | 13 | **13** | 1×1 | 1 | **✓** |
| **FULL 16:9**（全幅 1080p60） | 13 MOV | `0x0000/0x0001` | 42 | 18 | **18** | **2×2** | 0 | **✗** |
| ｜ | 12 平台 | `0x0076/0x0077` | 42 | 18 | **18** | 2×2 | 0 | **✗** |
| **FULL 3:2**（全幅 MP4 60p） | 14 MP4 | `0x0072` | 46 | 7 | **7** | **2×2** | 0 | **✗** |
| **FULL 3:2**（全幅 ProRes 60p） | 15 ProRes | **无 FULL 60p 行** | — | — | — | — | — | — |
| **VFR/S&Q 60p 行**（list4–9） | 13 MOV | `0x003C`（FULL） | 42 | 18 | 18 | 2×2 | 0 | ✗ |
| ｜ | 13/14/15 | `0x10003C/0x12003C/0x11003C`（APS-C） | 30 | 13 | 13 | 1×1 | 1 | ✓ |
| **usage/live 小表**（list0/10–17，**不是 RecMode 行**） | 0 | `0x0001`(live2)、`0x000B`(afpd2) | 1/14 | 23 | **23** | **1×3** | 1 | ✓（6K 3:2 60p） |
| ｜ | 7 | `0x000D`(zmCenter) | 18 | 11 | **11** | 1×1 | **0** | ✗（h=1 也不产 PD） |
| ｜ | 0/8/7 | `0x0000`/`0x0006`/`0x000E`/`0x000F` | 0/6/22/26 | 5/4/7 | 5/4/7 | 3×3 / 2×2 | 0 | ✗ |
| **SDM10 only**（361 补丁，非 stock） | 14 MP4 | `0x0072` 改 T0[46]=10 | 46 | 10(人工) | 10 | 1×3 | 1 | ◇（人工） |

**60p 行计数（`recmode_60p.csv` 90 行）**：APS-C eSM30→SDM13 22 行；PIXEL eSM66→SDM13 8 行；FULL eSM42→SDM18 10 行；FULL eSM46→SDM7 1 行；FULL eSM1/14→SDM23 12 行、eSM18→SDM11 3 行、eSM0→SDM5 27 行、eSM6→SDM4 1 行、eSM22/26→SDM7 6 行。**录制域（list1–9）里 h=1 的 60p 行只有 APS-C/PIXEL → SDM13**。

---

## 3. 隐藏 60p 逐个（9 个）：全部 → APS-C/PIXEL → eSM30/66 → SDM13（h=1，PD ✓）

> 判据：`recsize` 7/11（4096×2160 / 3840×2160）→ f4 族 → **该 f4 的 60p 行族**；4K 的 60p 只存在 4160×2320 的 APS-C/PIXEL 读出（144 §4.2/§4.3、443 行 3998/4909/4925）→ SDM13。**不是全幅**。

| mov 名 | RecMode | rectype / codec | 输出 | bps | f4 族（推断） | 60p 行（变体 A/B） | eSM | T0→SDM | h×v | PD |
|---|---:|---|---|---:|---|---|---|---:|---:|---|---|
| **4k60p200T** | `0x31D` (797) | 5 / H264 422 | 4096×2160 | 200M | 13 MOV | `list1[76/77]` 0x0100/1（APS-C）或 `[86/87]` 0x0200/1（PIXEL） | 30 或 66 | 13 | **1×1** | **✓** |
| **4k60p600T** | `0x317` (791) | 5 / H264 422 | 4096×2160 | 600M | 13 MOV | 同上 | 30 或 66 | 13 | 1×1 | **✓** |
| **4k60p800T** | `0x314` (788) | 5 / H264 422 | 4096×2160 | 800M | 13 MOV | 同上 | 30 或 66 | 13 | 1×1 | **✓** |
| **Proxy** | `0x336` (822) | 5 / H264 422 | 3840×2160 | 200M | 13 MOV | 同上 | 30 或 66 | 13 | 1×1 | **✓** |
| **ProxyEnc** | `0x32D` (813) | 5 / H264 422 | 3840×2160 | 800M | 13 MOV | 同上 | 30 或 66 | 13 | 1×1 | **✓** |
| **ProxyProres** | `0x3EF` (1007) | 9 / ProRes 422 HQ | 3840×2160 | 1988M | 15 ProRes | `list1[30/31]` 0x011B/C（APS-C）或 `[38/39]` 0x021A/B（PIXEL） | 30 或 66 | 13 | 1×1 | **✓** |
| **ProxyAsura** | `0x2CE` (718) | 8 / HEVC 420 | 3840×2160 | 200M | 13 或 14（未钉） | 该 f4 的 APS-C 60p 行 → 30/66 | 30 或 66 | 13 | 1×1 | **✓** |
| **qfhd60mov** | `0x2CF` (719) | 5 / AVC 420 | 3840×2160 | 150M | 13 MOV | `list1[76/77]`/`[86/87]` | 30 或 66 | 13 | 1×1 | **✓** |
| **qfhd60mp4** | `0x29A` (666) | 3 / AVC 420 | 3840×2160 | 150M | 14 MP4 | `list1[50/51]` 0x010E/F 或 `[58/59]` 0x020D/E | 30 或 66 | 13 | 1×1 | **✓** |

> f4 仅按 `rectype`/codec 族推（5→MOV、3→MP4、9→ProRes、8=HEVC 未钉 MOV/MP4）。**不影响结论**：4 个录制 f4 的 60p 行都是同一张网格（见 §2），4K/C4K/UHD 60p 只会落 eSM30/66→SDM13。
> “eSM 30 或 66” = 由 `area`（APS-C / PIXEL）决定；两者 **T0 均 = 13 → SDM13**（h1v1）。
> 4k60p200T/600T/800T/Proxy/ProxyEnc 与 **普通 4K60 100M 菜单档** 用同一行族（`0x0100/1` 等）；差别只在 `v_quality`/RecMode/RCP（码率/编码），不在 eSM/SDM。

### 3.1 另外 4 个「隐藏档」不是 60p（一并钉死，避免误当 60p 候选）

| mov 名 | RecMode | frN | 输出 | RCP 名 | 60p? | 30p 族（◇，供参考） |
|---|---:|---:|---|---|---|---|
| prores | `0x3F7` | 3 | 3840×2160 | `3840x2160_PRORES_422_29p` | **✗ 29.97p** | f4=15 30p：FULL→eSM34→SDM1，APS-C→eSM30→SDM13（均 h1v1 ✓） |
| prores_c4k | `0x3DF` | 3 | 4096×2160 | `4096x2160_PRORES_422_29p` | **✗ 29.97p** | 同上（f4=15 30p） |
| raw | `0x3E5` | 3 | 3840×2160 | `3840x2160_PRORES_RAW_HQ_29p` | **✗ 29.97p** | ProRes RAW，30p（f4 未定；非 60p） |
| mp4lite | `0x489` | 3 | 3840×2560 | `3840x2560_HEVC_420_IBBP_50M_29p` | **✗ 29.97p** | f4=12 30p：FULL→eSM34→SDM1 最可能（3:2 open gate，◇）；APS-C→eSM30→SDM13 |

> 也就是说任务书里特别点到的 `prores_c4k`、`mp4lite` 是 **29.97p 档**，不是「60p 隐藏档」，不参与 60p 的 SDM 判定。

### 3.2 隐藏档的 UI 门 / 能不能启用（830 的结论）

| mov 名 | RecMode | selector case（830 §3.2） | 菜单名（allmenu） | 门 | 本机可选? |
|---|---:|---|---|---|---|
| 4k60p200T | 0x31D | 0xA4/0xA5 | `mov_60p_200mbps_c4k_422_10bit` | 格式族/介质 | **是**（正常档） |
| 4k60p600T | 0x317 | 0x9E/0x9F | `mov_60p_600mbps_c4k_422_10bit` | 介质门 | **是**（正常档，介质门） |
| 4k60p800T | 0x314 | 0x9A/0x9B | `mov_60p_800mbps_c4k_422_10bit` | **SSD** | **是**（正常档，SSD 门） |
| Proxy | 0x336 | 0xCB/0xCC | `mov_60p_200mbps_4k_422_10bit` | 格式族/介质 | **是**（正常档） |
| ProxyEnc | 0x32D | 0xBD/0xBE | `mov_60p_800mbps_4k_422_10bit` | **SSD** | **是**（正常档，SSD 门） |
| ProxyProres | 0x3EF | **无** | **无** | — | **✗ 死档**（仅 mov 控制台/改固件） |
| ProxyAsura | 0x2CE | **无** | **无** | — | **✗ 死档** |
| qfhd60mov | 0x2CF | 0xC5/0xC6 | **无**（60p MOV 无 150M 项） | — | **✗ 平台共享、本机不列** |
| qfhd60mp4 | 0x29A | 0x38/0x39 | **无** | — | **✗ 平台共享、本机不列** |

- **eep 侧没有 RecMode/格式门**（830 §6：eep_fix 差分只有机型串/policy/R2Y，无格式开关）；PTP `setsetting` 只收 `videoformat`/`videoquality` 名字，**不能写 RecMode/selector 码**；CAMSET 只改设置字节。**没有「直接写 RecMode」的 stock 接口**（830 §5/§6）。
- 唯一能「直接启动某 RecMode」的是 `mov rec console`（`keytest mov rec start <名>`，QEMU 接线才有；829 实测 15 档矩阵）。它**只设 RecMode**（`[sp+0xa0]`→公共 rec 路径），**不设 area/行 selector**；QEMU 的 success 只证明编码引擎被驱动，不能证明换了 eSM/SDM。要动 eSM/SDM 只能改行表/selector/T0（真机红线，QEMU 另说）。
- 所以即使把 ProxyAsura/ProxyProres/150M 档接出来，**它们的读出仍是当前画幅的 60p 行族**；4K60 只能 APS-C/PIXEL → 依旧 SDM13，不会因此变成全幅 h=1。

---

## 4. 所有 >30fps 的族（含 48/50/100/120/180/240p）

`resmap_master.csv` 中 `fps>30` 的 238 行聚合（`fps` 是录制/交付帧率；48/50/100/120 等共用同一批 SDM）：

| fps 组 | 行族 | eSM | T0→SDM | h×v | +8E | PD | 备注 |
|---|---|---|---:|---|---:|---|---|
| 48 / 50 / 60 | **APS-C 16:9**（eSM30–33/66–69） | 30–33,66–69 | 13 | **1×1** | 1 | **✓** | 4K/C4K/FHD，60p 唯一 h1 录制路 |
| 48 / 50（**无 60**） | APS-C 3:2 3.3K（eSM40/41/72/73） | 40,41,72,73 | 12 | 1×1 | 1 | ✓ | SDM12 无 60p TG |
| 48 / 50 / 60 | **FULL 16:9** | 42–45 | 18 | 2×2 | 0 | ✗ | 全幅 1080p/50p 等 |
| 48 / 50 / 60 | **FULL 3:2（MP4 等）** | 46–49 | 7 | 2×2 | 0 | ✗ | 全幅 (含 eSM46 60p) |
| 48 / 50 / 60 | FULL 6K 3:2（**仅 usage 小表**） | 1,14–17 | 23 | 1×3 | 1 | ✓ | 6K 3:2，非 RecMode 菜单 |
| 48 / 50 / 60 | FULL wide 2.57:1（**仅 usage**） | 18–21 | 11 | 1×1 | **0** | ✗ | h=1 但 +8E=0 |
| 60 | FULL 6K（**仅 usage**） | 0,6,22,26 | 5/4/7 | 3×3 / 2×2 | 0 | ✗ | 高合并/占位 |
| 100 / 120 | FULL 16:9 | 54,55,57,79 | 16 | 3×3 | 0 | ✗ | 全幅 120p |
| 100 / 120 / 150 | APS-C 120p 等 | 50,51,81 | 22/20 | 2×2 | 0 | ✗ | APS-C 120p |
| 180 | FULL 16:9 / wide | 78 / 80 | 15 / 19 | 3×3 / 2×2 | 0 | ✗ | 180p |
| 240 | FULL 6K | 8 | 6 | 3×6 | 0 | ✗ | 240p |

**>30fps 结论**：除 APS-C/PIXEL 16:9（SDM13）与 48/50p 的 APS-C 3.3K（SDM12）以及 usage 的 SDM23 外，**全部 h≥2 或 +8E=0 → 没有 PD**；**24 个 SDM 里没有 ≥100p 的 h=1 全幅模式**（340 §6-7）。

---

## 5. 判定（逐条回答）

1. **RecMode→eSM 的映射链是哪张表？** 没有「RecMode→eSM」表；RecMode 记录（60 B，`0x1CAE260`）只到 **fps 码 / recsize / codec / rcpN/P**；eSM 在 **18×516 行表的 `+8`**，由 `(f4, area, fps)` 的 64 位 selector 选行。链路 `eSM → T0[0x209E810] → SDM id（24×0xC0 body）→ h/v / +8E / tPdaf / area / f0c` 已逐表复核（§1）。`RecMode id` 本身不进这条链；两链只在菜单 `v_quality` 层并联，`quality code` 生成公式仍 ○。
2. **所有 60p → eSM/SDM 的落点**：见 §2 行网格 + §3 隐藏档 + 附录全 108 条。**60p 的 h=1 录制路径只有 APS-C/PIXEL → eSM30/66 → SDM13（h1v1，PD ✓）**；全幅 60p 是 eSM42→SDM18 或 eSM46→SDM7（h2v2，PD ✗）。
3. **有没有 60p 档落 h=1（SDM10/11/13/23）？** 有：所有 **4K/C4K/UHD 60p（含全部隐藏 60p）→ SDM13（h=1，原生 PD）**——但它是 **APS-C/PIXEL 1.46× 裁切**，不是全幅。**SDM11（全幅 h1v1，+8E=0→不 PD，且 2.57:1）/SDM23（全幅 h1v3，PD，3:2 6K）只出现在 list0/10–17 的 usage 小表**，key=usage 名（live/live2/afpd2/zmCenter…），无 RecMode 落点。**无「全幅 60p + h=1 SDM」的 RecMode**；SDM10 也无 stock 60p 行（仅 361 补丁 T0[46]=10）。
4. **能不能启用？** 都不能造出全幅 h=1 60p：5 个隐藏 60p 是正常菜单档（介质/SSD 门），打开也只改码率/编码；2 个 150M 无菜单；2 个死档无 selector/菜单/PTP；eep 无门，setsetting 不能写 RecMode；`mov rec` 控制台只设 RecMode 不选行。**830 的结论 = 没有可用的「隐藏档→全幅 h=1」路径**。
5. **判定句**：**全幅 60p 无 PD 是设计**（全幅 60p 只有 SDM18/SDM7 h2v2；全幅 16:9 60p h=1 的 SDM 不存在，全幅 4K60 物理被行速率证否）；**唯一的 60p + h=1 + PDAF 是 APS-C/PIXEL 的 SDM13**（eSM30/66），不在全幅。**「隐藏 60p 走 h1v3」= 已证否**（无 RecMode 落 SDM10/11/23；SDM10 是 361 人工补丁）。

---

## 6. 下一步建议

1. **收线**：隐藏 60p 这一支可以结案——没有「全幅 60p + h=1」的隐藏 RecMode；`4k60p*`/`Proxy*`/`qfhd60*` 都是 APS-C/PIXEL 的 SDM13，与现有 4K60 同读出。不要再花时间在 `RecMode→SDM11/23` 的隐藏档搜索上。
2. **补一个廉价正对照（最值钱、尚未做）**：`offline_apsc60_control_20261217` 里的 **APS-C 1080p60 正对照**（eSM30→SDM13 h1v1，原生 7-wide、+8C=1）——round11 至今无 `*apsc*`/eSM=30 运行读数（`work/round11/*.json` 的 esm 只有 0/42/46）。用与 30p golden 相同探针做一次（干净栈/不清栈分臂，注意 NOP-1/2、g3thr_100 是全局的）。这是「60fps 本身」vs「SDM10 供体形态」的唯一分辨臂。
3. **把 4K60 的 eSM 运行值钉一枪（可选，只读）**：录 4K60 200M/100M，读 `cam+0x17E4` / `eSensorModeCurrent(0x16E602C0)`，预期 **30 或 66**（T0 13）；再读 T0[30]/T0[66]。目前 4K60→eSM30/66 只有静态+外部实证（◇），这是唯一 ○ 的运行缺口。QEMU 可 `keytest rc` + 读状态，真机按只读 SOP。
4. **要全幅 16:9 60p + PDAF 的唯一路**：造新 video 类 h1 链（S9 SDM24 式：新 SDM/TG/ims/CE per-mode case/VdOut），不是隐藏档或 T0 单点能解；历史 `T0[42]=10/7/14`、clone18、B-full、eSM52 别名全 fatal（603/604/608/305），**不要重复**。SDM11 是 h1v1 但 `+8E=0`（也不 PD）、2.57:1 且没垂直量做 16:9（143 §2.3）；SDM23 是 h1v3 PD 但 3:2（6064×4026），16:9 需裁 3411 行且 per-mode 无 case23。
5. **若只做静态收尾**：可把 `v_quality(191)/quality code(506) → RecMode(650) → row key(mode_id)` 的**菜单层对应**补全（现在只有 (f4, area, fps) 族级；key 低字节= mode_id 的分配规律是 ◆ 表直读，但 v_quality→code 的生成公式仍 ○）。这不影响 §5 的判定。

---

## 7. 附录：108 个 60p RecMode（`framerateN=4`）按 `recsize` 全清单

> 来源 `work/mov_console_wire/recmodes.csv`（650 条）× `recmode_table.tsv`。**60p = framerateN=4（59.94；frP=8 时同一档为 50p）**。`recsize` = 输出尺寸（不是读出几何）。ID 为十六进制。
> 映射列是按 §2 网格的**族级**落点（不是逐档唯一行；同一 f4 同 recsize 共享行族）。

| recsize | 输出尺寸 | n | RecMode（hex） | 60p 落点（族级） |
|---:|---|---:|---|---|
| **7** | 4096×2160 (C4K) | 15 | `290 2C1 2C2 314 317 31D 323 3CB 3D1 3D7 3DD 419 41A 41E 48A` | 4K60 → **APS-C/PIXEL → eSM30/66 → SDM13 h1v1 → PD ✓** |
| **11** | 3840×2160 (UHD) | 23 | `26C 271 272 27B 27C 283 284 286 29A 2CE 2CF 32D 330 336 33C 38A 3E3 3E9 3EF 3F5 422 423 427` | 19 录制 → SDM13 ✓；`271/272/27B/27C` = streaming（无行，○） |
| **12** | 1920×1080 (FHD) | 36 | `00F 067 077 09B 09D 09E 180 182 183 275 276 27F 280 28E 2A9 2AA 2B7 2E4 2E5 2E6 2E7 2F9 364 365 36B 36C 372 407 40D 433 434 438 470 474 47C 47D` | 28 → FULL eSM42/46 → SDM18/7 h2 ✗；`407/40D` ProRes → APS-C SDM13 ✓；`2B7/2F9` VFR → FULL eSM42→SDM18 ✗；`275/276/27F/280` streaming ○ |
| **13** | 1280×720 (HD) | 5 | `084 18E 279 478 47E` | 4 录制 → 行族随画幅（FULL eSM42/46→SDM18/7 ✗；APS-C eSM30→SDM13 ✓）；`279` streaming ○ |
| **23** | 2048×1080 (17:9) | 11 | `346 34C 352 3FB 401 42B 42F 47F 480 484 485` | ○ 本机无 2048 档产品名；按 f4 族随画幅（未钉） |
| **29** | 2880×2160 (4:3) | 2 | `447 44A` | ○ 无 60p 行；产品不发行 |
| **9** | 3328×2496 (4:3) | 7 | `288 2A2 2D9 2DA 451 458 45B` | ○ 无 60p 行（SDM12 无 60p TG）→ 不可达 |
| **21** | 3392×2544 (4:3) | 4 | `3A3 3A5 3A7 3A9` | ○ 无 60p 行（SDM12 无 60p TG） |
| **20** | 4352×3264 | 1 | `305` | ○ 无 60p 行（6K 族无 60p 行） |
| **22** | 5728×3024 | 1 | `308` | ○ 无 60p 行 |
| **24** | 5376×3024 | 1 | `30E` | ○ 无 60p 行 |
| **8** | 2880×2880 | 1 | `289` | ○ 无 60p 行 |
| **10** | 3504×2336 | 1 | `287` | ○ 无 60p 行 |

**汇总**：`framerateN=4` 共 **108** 条；其中 4K/C4K（recsize 7/11）38 条（34 录制 + 4 streaming）→ **SDM13（APS-C/PIXEL）✓**；FHD 36 条（28 FULL h2 + 2 ProRes APS-C ✓ + 2 VFR FULL + 4 streaming）；HD 5；其余 29 条（C2K/3.3K/6K 等）不是产品 60p 或没有 60p 行（○）。**没有 1 条 60p RecMode 落 SDM11 / SDM23 / SDM10。**

---

## 8. 证据索引（主要）

| 结论 | 依据（file/表） |
|---|---|
| RecMode 60B 字段（无 eSM/SDM） | `0x1CAE260` 650×0x3C；829 §5；831 §1.5；本次直读（0x31D/0x314/0x3EF…）；`recmodes.csv` |
| 行表 `{key,f4,eSM,fps,param}`；eSM=+8 | `0x209EBB8` 头 / `0x209FA70` list1；`0x83B280/0x83B440/0x83D7F0/0x83B180`；686 §2；offline_esm_rows §1.3 |
| key = area<<8 \| mode_id；param+7/8 | 443 §5.2/§1；`0x20A0190` key0x100 param@0x209DBC8 byte7=1；`0x20A0280` key0x200 param@0x209DC18 byte8=1（本次直读） |
| T0 | `0x209E810` 96×u32；`T0[30]=13/42=18/46=7/66=13`（本次直读）；getter 0x83CCF0 |
| SDM 字段/PD 判据 | `0x20C3120`+`0x20C4320`；`pdaf_other_modes` §1.3；本次直读 SDM1/7/11/12/13/16/18/22/23 的 +0x24/26/8E/90..92/A2/B0 |
| 全幅 60p = SDM18/SDM7；4K60 只 APS-C/SDM13 | 143 §2.2–2.3/§4；288 §2.5；443 行 3998/4909/4925；144 §4.2/4.3；685/686/691；`recmode_60p.csv` |
| 隐藏 60p 9 档 / 15 档 / 13 RecMode / selector / UI 门 | 829 §3–§5；830 §1–§6；`recmode_table.tsv`；`sw_cases_cs.txt` |
| 隐藏 60p 都是正常菜单档 / 4 死档 / 2 平台档 | 830 §3.2/§4/§5；829 |
| SDM11/23 只在 list0/10–17 usage 小表 | `recmode_60p.csv` container 0/10–17；144 §3 的表（container 0 的 key=usage 名 idx）；340 §6-8 |
| 30p 族（prores_c4k/mp4lite） | `recmodes.csv` frN=3；443 §1 f4=15；pdaf_other_modes §1.4-A |
| 60p+PD 的现状（SDM10 补丁、不能全幅） | `offline_normal_video_flow_20261218` §1/§2；`offline_esm_rows_20261217`；686/708/723/728d |
| APS-C 60p 正对照未做 | `offline_apsc60_control_20261217` §0/§1（无 *apsc* 产物） |
