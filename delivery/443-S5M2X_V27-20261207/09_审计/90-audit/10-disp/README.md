# 10-disp · WF10 DISP/显示审计（task-44）

> 代理：aud-disp；tree：tree-e0a4c592ab90b5c0；日期：2026-12-07
> 产出：`fixes.csv`（50 行：fix 32 / keep 15 / annotate 2 / downgrade 1）
> 范围：443 数据集 698 条 WF10（02-hw 352 + 05-media 270 + 09m-misc 50 + 12-format-disp 26）。
> 未改任何源文件；无密钥/IV/S9/序列号/公网 IP；未上传。

## 1. 基准（442/445，447 勘误表）

| 字段 | 正确身份 | 写者/证据 |
|---|---|---|
| +0x1440..+0x147C | 16×u32 **Color Bar CLBDT**（+0x146C/1470/1474 = CLBDT[11]/[12]/[13]） | `0x105ECA0` = IM_DISP_Set_Color_Bar（错误串 file 0x22503D0；循环 str `0x105ECDC`） |
| +0x1328 / +0x132C | **OVSIZE / OHSIZE**，两个独立 u16 | `0x1060970` IM_DISP_Ctrl_Output @0x1060BA0/BA8；源 trg+0x30/+0x32 |
| 真 HDLY/VDLY/HBLK | +0x1324 / +0x1320 / +0x131C（HCYC +0x130C） | 同函数 |
| +0x250 L0YHGA | Y 平面**字节行 pitch**；ch1=0x600=1536 B/行 | `0x105D0E8` 原样写 cfg+0xC；驱动字段 `input_size->y_global_size` |
| 0x600 | **1024 px × 12 bit/px = 1536 B/行**（960 有效+64 pad）；非 P010/10-bit | FHSIZE0 live 0x400=1024；445 §3（◇强） |
| +0x800 | 显示位置 X/Y（LDSTA），`D[0]=X|Y<<16` | `0x105E0B0` = IM_DISP_Set_Display_Position（串 file 0x2250728）；非格式 setter |
| +0x1430 | CLBHSIZE（色条宽） | `0x105EAC0` IM_DISP_Set_Color_Bar_Size |

**live 交叉（模拟器 probe8，关键）**：`0x16485328=0x280(640)`、`0x1648532C=0x3C0(960)`；
`0x16485440=0x00808000`（纯色值，CLBDT[0]）、`0x16485470=0`（若为 OVSIZE 不应为 0）；
`0x16485430=0x3C0`（CLBHSIZE）。地址：`work/probe8_disp_ch1.txt:310/327-331`。

## 2. 输入与扫描

- 已读：`work/audit/{ambiguous.csv,stale.csv,dup_reg.csv,scan.json}`、442、445、447、446、02-hw/05-media/12-format-disp 的 `rows.csv`+`section.md`、`work/dispfunc/DISP_FUNCS.md`、`work/format_disp/*`。
- **`work/audit/same_addr.csv` 不存在**（audit_scan.py 只把 same_addr 写进 scan.json）；已用 `scan.json` 的 106 组同址多条替代。DISP 相关 same_addr 组均为“同一写指令 × ch0/ch1”或“同一 CLB 循环 × i”，不是误标。
- `stale.csv` DISP 10 条命中里 FMT-0010/11/12/13 是**否定句误命中**（句中有“不是 timing/OVSIZE”），已标 keep。

## 3. 结论

1. **12-format-disp（445）的 5 类身份结论全部成立**：FMT-0008/0009（0x800）、FMT-0010/0011/0012（CLBDT）、FMT-0013/0014（+0x1328/132C）、FMT-0017（0x600）标 keep；FMT-0025 保留 ◇。
2. **02-hw 的 32 条 CLBDT 行已在 09:47 被修正**（CLBDT[0..15]，§3.4 keep 抽查 5 条）；原“输出时序块第 N 字 / HDLY / OVSIZE”已消失。
3. **02-hw 仍缺身份/单位的行已在 fixes.csv 给出修正**：HW-0002（0x147F→0x147C）、HW-0026/0106（L0YHGA 字节 pitch）、HW-0027/0107（L0CHGA）、HW-0034/0114（FHSIZE0=1024 px）、HW-0740（Ctrl_Output 全量身份）、HW-0741（0x105ECA0=Set_Color_Bar）。
4. **FMT-0018 降级**：3042/2 对齐 1536 仅是数值巧合（442 §10 已把 3042×2024 归 VIF 描述符；0x600 两态相同），◇→○。
5. **FMT-0019/0021/0024/0026 补 live 结论**：OHSIZE=960 已读；首屏全 0 只是配置前快照；“H3′ 排除”只对输出窗口成立，VIF 裁剪 w 仍未采。
6. **FMT-0016 是 CSV 列错位**（未转义逗号把 value/meaning/evidence/confidence/tags 挤乱），已按 442 §11 恢复为 crop(x,y,w,h)。
7. **附录修正**：12-format-disp 源 `rows.csv` 的 va/pa 用了 base `0x1_1C000000`（少 0xA36000），17 条已在 fixes.csv 给出正确值；`00-base/master_rows.csv` 已是正确值，重跑 `00-base/normalize_sources.py` 可批量归零。

## 4. 未闭环 / 数据缺口（不是标签错）

- **VIF 描述符 crop w**（D+0x58..+0x67）=480 还是 960：仍是 H3′ 判决唯一缺口（442 §10/§11；446 §5）。
- 0x600=1024×12-bit 仍是 ◇强（缺 LIDT 格式码与行宽的直接交叉）；FMT-0017 保留 ◇。
- **02-hw 缺 DISP 寄存器行**：+0x130C..+0x1338（HCYC/HBLK/VDLY/HDLY/OVSIZE/OHSIZE）、+0x1430 CLBHSIZE、+0x1480 BLDCTL、+0x800/+0x804/+0x1100；这些在 DISP_FUNCS 有写者，但 rows.csv 未登记（建议下一轮补，非本轮改动）。
- 05-media WF10 其余 266 行 + 09m-misc 50 行均为 OSD/FDL/osddata/VOU 窗口，未发现 DISP 字段身份冲突；MONI 96 行未触及本轮 5 类基准。

## 5. fixes.csv 字段约定

`rid,field,old,new,action,reason,evidence,confidence`
- `action ∈ fix/downgrade/annotate/keep`；keep 行 old=new（仅表示已核）。
- `confidence` 是对“该修正”的置信度，不是行原 confidence。
- 多字段合并修正用 `field="va,pa"`（17 条），old/new 以 ` / ` 分隔。
