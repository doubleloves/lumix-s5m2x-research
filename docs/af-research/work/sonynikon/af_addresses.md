# AF 地址与证据等级（sonynikon）

> 本文件是报告 001 的地址底稿。所有索尼地址均为 `av-cam.bin` **文件偏移**；`VA(0x63000000)` 仅为候选映射，基址证据见报告 2.5。尼康地址为 `eg1620_038000.bi` 模块偏移。S1R2/S5M2X 地址来自报告 238/239/194。

## Sony A7 III 3.00 — av-cam.bin（18,276,180 B）

| 功能 | 文件偏移 | 大小 | 证据 | 等级 |
|---|---:|---:|---|---|
| determine_defocus_group | 0x87A0–0x910C | 0x96C | push.w 序言 + sub sp,#0xBC；日志串 0x924A34 在 0x9092/0x90B8 被 PC 相对引用；结尾 add sp,#0xBC; pop.w | ★◆ |
| SCANLESS AF | 0x7D80–0x81F2 | 0x472 | 0x7ED0 引用 `SCANLESS Data ympc...`；0x7F18/0x7F3A/0x7F54/0x7F82/0x7FB6 引用 ScanlessDisabled/Animal AF/Face AF/CenterOnlyLens；相邻函数 0x8440 引用 SCANLESS OK!（不在本函数体内） | ★◆ |
| PAF_bestshot_choose_one 日志桩 | 0x34CC98–0x34CCEC | 0x54 | 0x34CCCC 引用 0x93933C "PAF_bestshot_choose_one Error" | ★◆ |
| CheckSetFocusDrive | 0x60857A ref | — | 字符串 0x9B3A68 | ★◇ |
| CheckSetFocusContDrive | 0x6085AE ref | — | 字符串 0x9B39CE | ★◇ |
| CheckSetAfDriveSpeed | 0x6085E2 ref | — | 字符串 0x9B3665 | ★◇ |
| CheckSetAfArea | 0x60861A ref | — | 字符串 0x9B39AA | ★◇ |
| CheckSetAfMode | 0x608780 ref | — | 字符串 0x9B38D9 | ★◇ |
| CheckSetAfRequest | 0x6087EE ref | — | 字符串 0x9B2E18 | ★◇ |
| fc_alg_tracking.cpp | 0x54C790 一带 | — | `FC/Alg/fc_alg_tracking.cpp`、Face→ObjTracking/Lost→ObjTracking/ObjTracking Failed | ★◆ |
| fc_api_tracking.cpp | 0x5532C2 一带 | — | `FC/Api/fc_api_tracking.cpp`、ExecApiCancelTracking | ★◆ |
| Human Tracking | 0x54879C 一带 | — | `Human Tracking: BT frame is not valid` / `Face frame is not valid` | ★◆ |
| IMX410 Dfe_Reg_Access | 0x1DB64A ref | — | 字符串 0x922123 | ★◆ |
| IMX410 SetMode | 0x1DB672 ref | — | 字符串 0x921D8E | ★◆ |
| IMX410 SetRead | 0x1DB6EA ref | — | 字符串 0x921DF1 | ★◆ |
| IMX410 SetRead_ZAF | 0x1DB712 ref | — | 字符串 0x921A3A | ★◆ |
| PDAF 字面量 | 0x2514DA | 4 | ASCII "PDAF"，单独存在 | ★ |

### 关键字符串

| 字符串 | 偏移 |
|---|---:|
| `determine_defocus_group` | 0x924A34 |
| `SCANLESS Data ympc %d csum %d cpeak %d defocus %d analoggain %x` | 0x922C74 |
| `N6Camera2LC7PhaseAF5State20CPafStateTrackSelectE` | 0x924793 |
| `N6Camera2LC15MovieContrastAF12CBaseDirModeE` | 0x9240FB |
| `N6Camera6Imager6IMX41019C_ImagerCtrl_IMX410E` | 0x9222D8 |
| `N6Camera6Imager21ImagerDrvParam_IMX410E` | 0x9222ED |

## Nikon Z6 3.80 — eg1620_038000.bi（33,502,842 B）

> 模块在 Z6 3.80 解密镜像中的偏移：0x0008E0B4；长度 0x01FF367A（含末尾 CRC）。解密镜像分析后已删除；偏移供复现。

| 对象 | 模块偏移 | 证据 | 等级 |
|---|---:|---|---|
| AF 标签字典 | 0x1F737E0–0x1F742xx | `AF_AREA`、`APP_OBJ`、`APPPHUMB`、`APPCOMM`、`PDAF`、`CONTAF`、`AFLENS`、`AFSV` | ★◆ |
| AF 模式字符串 | 0x3071D0 | `AF-S  `、`AF-C  `、`AF-A  `、`AF-F  ` | ★◆ |
| PDAF dump 函数区 | 0x80EEE–0x81C62 | `push.w {r4-r8,sb,sl,fp,lr}; sub sp,#0x104`；0x80FDC 引用 `A:\PdAf%03d.bin`；下一函数序言 0x81C62（候选边界） | ★◇ |
| AF 开关名 | 0x61EDFC 起 | `ID_SW0_AEAF_LOCK`、`ID_SW0_AF_ON`、`ID_SW0_AF_AREA_LOCK`、`ID_SW1_AF_MODE` | ★ |
| PDAF 字面量 | 0x1F741F0 | ASCII "PDAF"（标签表成员） | ★ |

## S1R2（报告 238/239）

| 功能 | 地址/值 |
|---|---|
| af_cont 速度门控 | 0x11D71C514–0x11D71C8AC（229 条） |
| af_cont 主函数 | 0x11D71B170–0x11D71BC78（706 条） |
| 中心裁剪 | 0x11D73CA44（ldrh +0x56A0 → 钳位[10,100] → (100-r)/200） |
| 180 ms 保持谓词 | 0x11D782380（ldrh +0x5DB8; cmp; cset ls） |
| 6 败锁存 | 0x11D783564 |
| 3 胜恢复 | 0x11D78364C |
| 10 门控 | 0x11D711EF0（第 4 项是 +0xEA4 bit2） |
| lensFocus | 读 +0xAD70/+0xAD72 = 5/86 |
| ROI 过滤 | 0x11D95F84 / 0x11DBC9CC |

## S5M2X（报告 194/238）

| 功能 | 地址/值 |
|---|---|
| af_cont 速度门控 | 0x11CD5CE44–0x11CD5D1CC（225 条） |
| af_cont 主函数 | 0x11CD5BE90–0x11CD5C314（289 条） |
| 中心裁剪 | 0x11CD7CC64（读 +0x56A0=80） |
| lensFocus | 0x11D1AE268/264（读 +0xAD72/+0xAD74 = 5/86） |
| ROI | 0x11CD95F84 / 0x11CDBC9CC |
| DFD 可用判定 | 0x374450 |
| DFD 可用时跳过 PD 区 | 0x388100（直接返回 1） |
| 三通道入口 | 0x38DEF0 |
| PDAF 主函数（报告 134） | 0x389390（绝对/文件基址待统一） |
| defocus→pulse（报告 134） | 0x379620 |
| 13×5 网格（报告 134） | 0x3915B0 |
