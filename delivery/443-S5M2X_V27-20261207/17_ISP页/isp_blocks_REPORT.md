# ISP/CE 未命名 MMIO 块归属判定报告（4 块 + 2 个“无写者”页）

> 任务树：`tree-e0a4c592ab90b5c0`（全库一致性审计与纠错）；执行：子代理 `isp-writer`
> 对象：`work\compress_pr_app.bin`（DC-S5M2X V2.7 解压后 app，36,160,000 B）
> 地址口径：`file` = app 文件内偏移；`VA = 0x1_1CA36000 + file`；`PA = VA + 0x3_00000000`。
> CE/SEN 窗口寄存器是 **32 位总线地址**（代码直接写 `0x1600xxxx`），不是 `0x1_` 开头的 VA。
> 性质：**纯静态**（Capstone 定点反汇编 + 全镜像 u32/u64 立即数扫描 + B/BL 交叉引用 + 字面量池解析 + 固件 dump 名表解析）。
> 未连接相机、未启动/连接模拟器、未写任何寄存器/固件/文件（除本报告与 writer_module_map.csv）。
> 证据等级：`◆` 指令/字节/名表直证；`◇` 强推断；`○` 未定。

---

## 0. 结论摘要（先给答案）

| # | 页 / 步长 | 固件自己的单元名 | 归属模块 | 置信度 | 一句话 |
|---|---|---|---|---|---|
| 1 | `0x16002400 + ch*0x100`（ch0..3） | `iefw:dump_SEN_MIPID0` | **SEN.MIPID**（MIPI-D PHY 接收，4 通道） | ◆ | 传感器 MIPI-D 物理层/接收配置，不是色链 |
| 2 | `0x16002800 + ch*0x100`（ch0..1） | `iefw:dump_SEN_MPIMBRD0` | **SEN.MPIMBRD**（MIPI-MBRD，2 通道） | ◆ | MIPI 接收的 MBRD 子块，不是色链 |
| 3 | `0x16003000 + ch*0x200`（ch0..3） | `iefw:dump_SEN_LDIV0` | **SEN.LDIV**（行分割/水平混合，4 通道） | ◆ | 对应 `sen.ldiv_hmix_mode`（行分割+h-mix），不是 B2B/R2Y |
| 4 | `0x16003800 + ch*0x100`（ch0..7） | `iefw:dump_SEN_LNR0`（另见 `..._LNR4`） | **SEN.LNR**（Bayer 域低噪声/黑电平台，8 通道） | ◆ | 前端 LNR，不是 CNR，也不是 B2B/B2R/R2Y/IPU/RSZ |

**核心否证：这 4 个块没有一个是 B2B / B2R / R2Y / CNR / IPU / RSZ。**
它们全部位于 **CE/SEN 前端窗口 `0x16000000`**，是传感器接口（SEN）的子块；主 ISP 色链在另外的窗口：
B2B ≈ `0x1620xxxx`（LGM `0x16202004`、MTX `0x16202400` 一带）、B2R = `0x16220000`、LTM = `0x16240000`、
R2Y = `0x16300000`、RSZ = `0x16420000`、3D LUT = `0x16B00000`（见 analysis/152 §3.1、analysis/156 §2.5、
外部同机型研究笔记 §5）。**把 `0x1600_2xxx`～`0x1600_3Fxx` 当“ISP 后级流水线”是错的。**

**“0x16003400 / 0x16003C00 无写者”必须更正：**
- 这两个地址在全镜像里确实**没有 literal 基址写者**（`0x16003400/0x16003C00` 作为 32/64 位常量只出现在固件 dump 名表里，代码 0 处）；
- 但它们**不是独立块，也不是“无寄存器”**：`0x16003400` 是 `SEN.LDIV[2]` 的窗口（`0x16003000 + 2*0x200`），
  `0x16003C00` 是 `SEN.LNR[4]` 的窗口（`0x16003800 + 4*0x100`）；
- app 通过 **ch 偏移式 wrapper**（`0x16003000+ch*0x200`、`0x16003800+ch*0x100`）写入它们：
  LDIV 的 mode/status 循环覆盖 ch0..3，LNR 的 mode/start/status 循环覆盖 ch0..7（见 §6 的反汇编）。
- 所以正确表述是：**“无 literal 基址写者 + 有 ch 偏移写者”**，而不是“无 app 写者”。
  另外这两个页的**完整配置**是否由 app 写满仍为 ○（尤其 LNR 的 +0x10..+0xCC，见 §5/§6）。

---

## 1. 决定性的证据源：app 自带的寄存器 dump 名表

这次没有靠猜模块名，而是直接命中了 **app 里固件自己的寄存器 dump 名表**（`{name_ptr, addr}` 记录 + 单元头字符串）：

| 窗口 | 单元头字符串（固件原文） | 字符串 file | 基址记录 file → addr |
|---|---|---|---|
| `0x16002400` | `iefw:dump_SEN_MIPID0 ---...` | `0x21FBC10` | `0x0F264F8` → `0x16002400` |
| `0x16002800` | `iefw:dump_SEN_MPIMBRD0 ---...` | `0x21FD4E0` | `0x0F28BF0` → `0x16002800` |
| `0x16003000` | `iefw:dump_SEN_LDIV0 ---...` | `0x21F2108` | `0x0F2C598` → `0x16003000` |
| `0x16003400` | `iefw:dump_SEN_LDIV2 ---...` | `0x21F2E58` | `0x0F2E0F8` → `0x16003400` |
| `0x16003800` | `iefw:dump_SEN_LNR0 ---...` | `0x21F3DA8` | `0x0F30E18` → `0x16003800` |
| `0x16003C00` | `iefw:dump_SEN_LNR4 ---...` | `0x21F5C48` | `0x0F34D98` → `0x16003C00` |

名表同时给出每个寄存器的**官方命名**（`IO_PRO.SEN.<单元>[ch].<寄存器>.word`），例如：

- `0x16002408` = `IO_PRO.SEN.MIPID[0].MPITRG.word`；`0x1600240C` = `...MPIPAEN[0]`；`0x16002414..1C` = `MPIINTE1..3`；
  `0x16002420..28` = `_MPIINTF1..3`；`0x1600242C` = `MPILMODE`；`0x16002430..3C` = `MPIIOMD0[0..3]`；
  `0x1600244C` = `MPIIOMD10`；`0x16002450` = `MPIDPI`；`0x16002454` = `MPIDPVR`（每通道 17 条，4 通道共 68 条）。
- `0x16002808` = `IO_PRO.SEN.MPIMBRD[0].MBRDTRG`；`0x16002818` = `_MBRDINTF`；`0x1600281C` = `MBRDLMODE`；
  `0x16002820` = `MBRDDPI`；`0x16002824` = `MBRDDPVR`（另有 `MBRDSR/MBRDSCS`）。
- `0x16003008` = `IO_PRO.SEN.LDIV[0].LDIVPAEN`；`0x1600300C` = `LDIVCTL`；`0x16003010` = `LDIVIV`；
  `0x16003020` = `LDIVIHW`；`0x16003024..40` = `LDIVLRMD[0..7]`；`0x16003044..60` = `LDIVPMD[0..7]`；
  `0x16003064..80` = `LDIVOH[0..7]`；`0x16003084..A0` = `LDIVOHW[0..7]`；`0x160030A4` = `LDIVOVW`；
  `0x160030A8` = `LDIVINTENB`；`0x160030AC` = `_LDIVINTFLG`；`0x160030B0` = `LDIVOH2`（每通道 40 条）。
- `0x16003810` = `IO_PRO.SEN.LNR[0].LNRTRG`；`0x16003814..20` = `LNRBR[0..3]`；`0x16003824..30` = `LNRINCR[0..3]`；
  `0x16003834..40` = `LNROFSR[0..3]`；`0x16003844..50` = `LNRBGR[0..3]`；`0x16003854..60` = `LNRINCGR[0..3]`；
  `0x16003864..70` = `LNROFSGR[0..3]`；`0x16003874..80` = `LNRBGB[0..3]`；`0x16003884..90` = `LNRINCGB[0..3]`；
  `0x16003894..A0` = `LNROFSGB[0..3]`；`0x160038A4..B0` = `LNRBB[0..3]`；`0x160038B4..C0` = `LNRINCB[0..3]`；
  `0x160038C4..CC` = `LNROFSB[0..3]`（每通道约 47 条；8 通道共 376 条名表记录，横跨 `0x3800..0x3FCC`）。

> 名表记录格式说明：记录区里 `{u64 name_ptr, u64 addr}`/单元头交替出现，单元头的“addr 对”就是该单元的基址。
> 解析法：全镜像按 8 B 步长读 `(u64,u64)`，若第二字段落在 `0x1600_0000..0x1600_FFFF` 且第一字段指向合法 ASCII，即是名表项。
> 这也是 `work/regtable/gen_regtable.py` 的 `named_records()` 用的同一手法（本报告只读复用它的思路，未改该文件）。

---

## 2. 块 1：`0x16002400 + ch*0x100` = **SEN.MIPID**

### 2.1 基址/通道公式（◆）

wrapper 共同模板（以 `0x1093C30` 为例，file 反汇编）：

```
0x1093C30  cmp  w0,#3              ; ch 0..3
0x1093C34  b.hi err
0x1093C38  ubfiz x0,x0,#8,#0x20    ; ch<<8 = ch*0x100
0x1093C3C  mov  x1,#0x2400
0x1093C40  add  x0,x0,x1
0x1093C44  adrp x1,#0x11DAC9000
0x1093C48  ldr  x1,[x1,#0xC68]     ; = 0x16000000（file 0x1093C68）
0x1093C4C  adds x0,x0,x1           ; 0x16002400 + ch*0x100
0x1093C54  b    0x1088880          ; tail 到 worker
```

### 2.2 wrapper / worker / 写偏移 / 常量（◆）

| wrapper 入口 | 尾分支（任务给的点） | worker | 写入（块内偏移） | 常量/位域 | 调用者（CE 层） |
|---|---|---|---|---|---|
| `0x1093BF0` | `0x1093C14` | `0x1088860` | `+0x00` | `(w1 & 1)` | `CE_SensorCtrl_Reset_MIPID` `0xAC4240`（call @`0xAC42B8`,`0xAC42E4`） |
| `0x1093C30` | `0x1093C54` | `0x1088880` | `+0x04` | `=1` | `CE_SensorCtrl_Start_MIPID` `0xAC45F0` 区（call @`0xAC4720`） |
| `0x1093C70` | `0x1093C94` | `0x1088890` | `+0x04` | `(w1==0)?2:0`（bits0..1） | 同上（call @`0xAC4668`） |
| `0x1093CB0` | `0x1093CD8` | `0x10888B0` | `+0x28`,`+0x2C..+0x38`(4),`+0x3C`,`+0x4C` | 位域打包（见 2.3） | `CE_SensorCtrl_Ctrl_MIPID` `0xAC43D0`（call @`0xAC4468`） |
| `0x1093D40` | `0x1093D68` | `0x1088980` | mode0:`+0x10/+0x1C`；mode1:`+0x14/+0x20`；mode2:`+0x18/+0x24` | RMW 32-bit 位域 | `CE_SensorCtrl_Set_Int_MIPID` `0xAC490C`（call @`0xAC48E8`,`0xAC49A0`） |
| `0x1093DD0` | `0x1093DF8` | `0x1089000` | 只读 `[x0+4]&3` → `*x1` | 状态读取 | `Start_MIPID` @`0xAC46C0`；状态轮询 `0xAC86F8` @`0xAC8704` |

### 2.3 worker 的具体写点（◆）

- `0x1088860`：`mov w2,#0; bfxil w2,w1,#0,#1; str w2,[x0]` → `+0x00` 只写 bit0。
- `0x1088880`：`mov w1,#1; str w1,[x0,#4]` → `+0x04=1`。
- `0x1088890`：`cmp w1,#0; cset w1,eq; lsl w1,#1; bfxil w2,w1,#0,#2; str w2,[x0,#4]` → `+0x04 = 2 或 0`。
- `0x10888B0`：先 `ldr w3,[x1],#4; str w3,[x0,#0x28]`；再循环 4 次（i=0..3）从 `x1+4..0x18` 取 6 个字段
  （bit12 / bit16..21 / bit24 / bit8..10 / bit4..6 / bit0..2）打包为 `+0x2C+4i`；再分别从 `x1+0x64..0x78` 打包 `+0x3C`、
  从 `x1+0x7C..0x84` 打包 `+0x4C`。
- `0x1088980`：读 `[x0+0x10/0x14/0x18]` 原值，按 `x3`（源 0x4000 位掩码）逐位 OR/AND 后写回
  `+0x10`/`+0x1C`（mode 0）、`+0x14`/`+0x20`（mode 1）、`+0x18`/`+0x24`（mode 2）；源数据是两组 32 位掩码（`x2`）。
- `0x1089000`：`ldr w0,[x0,#4]; and w0,w0,#3; str w0,[x1]` → 读 `+0x04` 低 2 位状态。

### 2.4 调用者名字证据（◆）

`0xAC4240` 的私有字面量池（file `0xAC4278`）→ `"CE_SensorCtrl_Reset_MIPID"`；`0xAC43D0`（file `0xAC440C`）→
`"CE_SensorCtrl_Ctrl_MIPID"`；`0xAC45F0` 区（file `0xAC4624`）→ `"CE_SensorCtrl_Start_MIPID"`；
`0xAC490C`（file `0xAC4948`）→ `"CE_SensorCtrl_Set_Int_MIPID"`（均为 `[SensorCtrl]` + `../camera_element/sensorctrl/src/ce_sensorctrl.c` 同一组日志字面量）。
与 analysis/328 §2.2 的 `CE_SensorCtrl_*` 74 条清单一致：`Reset_MIPID / Ctrl_MIPID / Start_MIPID / Set_Int_MIPID`。

### 2.5 真机服务模式基线（◇/◆ 地址）

`work/realread/ISP/base/page_16002400.bin`：48 个非零，**4 通道各 12 个**，模式完全一致：

```
+0x00=1  +0x04=2  +0x2C=0x400  +0x30=0x400  +0x34=0x400  +0x38=0x400
+0x3C=0x400  +0x40=0x400  +0x44=0x400  +0x48=0x400  +0x4C=0x7E0  +0x50=0xF8000000
（ch1/ch2/ch3 分别再偏移 +0x100/+0x200/+0x300）
```

> 说明：这是**服务模式菜单态**的基线值，不是 live 取景；这里只用于块身份/地址存在性，不据此判 per-mode 行为。

### 2.6 结论

`0x16002400 + ch*0x100 (ch0..3)` = **SEN.MIPID**，即 MIPI-D PHY/接收配置（固件名表直证）。
**不是 B2B/B2R/R2Y/CNR/IPU/RSZ**。CE 层驱动是 `CE_SensorCtrl_Reset/Ctrl/Start/Set_Int_MIPID`（4 个函数、6 个 worker）。
置信度：模块名 ◆；`MIPID = MIPI-D` 的展开 ◇（与 analysis/328 的 “MIPI-D” 分组一致）。

---

## 3. 块 2：`0x16002800 + ch*0x100` = **SEN.MPIMBRD**

### 3.1 基址/通道公式（◆）

`0x1093E60` 等：`cmp w0,#1`（ch 0..1）→ `ubfiz ch<<8` → `+0x2800` → `+0x16000000` = `0x16002800 + ch*0x100`。

### 3.2 wrapper / worker / 写偏移 / 常量（◆）

| wrapper 入口 | 尾分支 | worker | 写入 | 常量/位域 | 调用者 |
|---|---|---|---|---|---|
| `0x1093E60` | `0x1093E84` | `0x1089020` | `+0x00` | `(w1 & 1)` | `CE_SensorCtrl_Reset_MPIMBRD` `0xAC4B10`（@`0xAC4B88`,`0xAC4BB4`） |
| `0x1093EA0` | `0x1093EC4` | `0x1089040` | `+0x04` | `=1` | `CE_SensorCtrl_Start_MPIMBRD` `0xAC4EA4`（@`0xAC5010`） |
| `0x1093EE0` | `0x1093F04` | `0x1089050` | `+0x04` | `=0` | 同上（@`0xAC4F2C`） |
| `0x1093F20` | `0x1093F48` | `0x1089060` | `+0x18`(bit0 RMW)、`+0x1C`(位域) | 源 `+0x04` bits14..15→bit14、`+0x08` bits8..11→bit8、`+0x09` bits4..7→bit4、`+0x0C` bit0→bit0 | `CE_SensorCtrl_Ctrl_MPIMBRD` `0xAC4D04`（@`0xAC4D30`） |
| `0x1093FB0` | `0x1093FD8` | `0x10890A0` | 只读 `[x0+4]&3` | 状态读取 | `Start_MPIMBRD` @`0xAC4F70`；状态轮询 `0xAC86F8` @`0xAC872C`,`0xAC874C` |

### 3.3 名表/调用者证据（◆）

- 单元头 `iefw:dump_SEN_MPIMBRD0`（file `0x21FD4E0`），基址记录 `0x0F28BF0 → 0x16002800`。
- 寄存器名：`IO_PRO.SEN.MPIMBRD[0].{MBRDSR,MBRDTRG,_MBRDINTF,MBRDLMODE,MBRDDPI,MBRDDPVR,MBRDSCS}`
  （`0x16002808/18/1C/20/24` 等；2 通道）。
- 调用者私有池名字：`0xAC4B10` 池 `0xAC4C68` → `"CE_SensorCtrl_Reset_MPIMBRD"`；
  `0xAC4D04` 池 `0xAC4E00` → `"CE_SensorCtrl_Ctrl_MPIMBRD"`；`0xAC4EA4` 池 `0xAC4EF4` → `"CE_SensorCtrl_Start_MPIMBRD"`。

### 3.4 真机基线（◇/◆ 地址）

`page_16002800.bin`：14 个非零 = MPIMBRD[0]/[1] 各 5 个（`+0x00=1,+0x04=2,+0x1C=0x7E0,+0x20=0xFFC00000,+0x38=5`）
加同页 `0x2A00/0x2B00` 的 LINKMG[0]/[1]（`+0x00=2,+0x04=0x30`）。
同页相邻的 `0x16002A00` = **SEN.LINKMG**、`0x16002C00` = **SEN.MONI**，进一步说明这是 SEN 前端子块序列。

### 3.5 结论

`0x16002800 + ch*0x100 (ch0..1)` = **SEN.MPIMBRD**（MIPI 接收的 MBRD 子块）。
**不是 B2B/B2R/R2Y/CNR/IPU/RSZ**。置信度 ◆（名表+worker 偏移+CE 调用者三方一致）；
`MBRD` 缩写的展开未在本地字符串中给出 → ○（只保留固件名 `MPIMBRD`）。

---

## 4. 块 3：`0x16003000 + ch*0x200` = **SEN.LDIV**

### 4.1 基址/通道公式（◆）

`0x1094380` 等：`cmp w0,#3` → `ubfiz x0,x0,#9,#0x20`（ch*0x200）→ `add x0,x0,#3,lsl#12`（+0x3000）
→ `adds` CE 基址 `0x16000000` = `0x16003000 + ch*0x200`（ch 0..3）。

### 4.2 wrapper / worker / 写偏移 / 常量（◆）

| wrapper 入口 | 尾分支 | worker | 写入（块内偏移） | 常量/位域 | 调用者（ce_imgpipe_sen.c） |
|---|---|---|---|---|---|
| `0x1094380` | `0x10943A0` | `0x10891F0` | `+0x00` | `=1` | `0xA90994`（main/start 路径） |
| `0x10943C0` | `0x10943E0` | `0x1089200` | `+0x00` | `w1 & 3` | `0xA8D574`（循环 ch=0..3，cmp w20,#4） |
| `0x1094400` | `0x1094420` | `0x1089220` | `+0x04` | bit0=w1 bit0；bit4=w2 bit0（RMW） | `0xA8E788`（stop_ram，循环 ch=0..3）、`0xA926D0`、`0xA929DC`（start_ram） |
| `0x1094440` | `0x1094464` | `0x1089240` | `+0x20+4i`（i=0..7） | 每字=源 `[x1+0x58+4i] & 1` | `0xA8C240`,`0xA8C2A0` |
| `0x10944D0` | `0x10944F4` | `0x1089280` | `+0x08,+0x0C,+0x10`；`+0x40/+0x60/+0x80` 各 8 word；`+0xA0`；`+0xAC`；`+0xB0` | 见 4.3 | `0xA85028`（ch0）、`0xA85080`（ch 循环） |
| `0x1094560` | `bl 0x1089350` @`0x109458C` | `0x1089350` + 自身 | `+0xA8`（INTENB）、`+0xA4`（OVW，RMW） | 由 2 个输入 bit 决定 | `0xA8C93C`（循环 ch=0..3；随后读 `[base+0x30A4]`=LDIVOVW） |
| `0x1094620` | `0x1094644` | `0x1089390` | 只读 `[x0]&3` | 状态读取 | `0xA8D1AC`（循环 ch=0..3）、`0xAC87D8`（轮询循环 4） |

### 4.3 worker 写点细节（◆）

- `0x1089280`：`+0x08` 由 `src[0]&3 | (src[4]&3)<<4 | (src[8]&7)<<8` 打包；`+0x0C=src[0xC]&0x3FF`；`+0x10=src[0xE]&0x3FFF`；
  `+0xA0=src[0x10]&0xFFFF`；循环 i=0..7：`+0x60+4i = src[0x12+2i]&0x3FFF`、`+0x80+4i = src[0x22+2i]&0x3FFF`、
  `+0x40+4i = src[0x38+4i]&0xF`；`+0xAC=src[0x32]&0x3FFF`；`+0xB0=src[0x34]&0x3FFF`。
- 与名表对照（**逐项吻合**）：`+0x08=LDIVPAEN`、`+0x0C=LDIVCTL`、`+0x10=LDIVIV`、`+0x20..0x3C=LDIVIHW+LRMD[0..6]`、
  `+0x40..0x5C=LRMD[7]+PMD[0..6]`、`+0x60..0x7C=PMD[7]+OH[0..6]`、`+0x80..0x9C=OH[7]+OHW[0..6]`、
  `+0xA0=OHW[7]`、`+0xA4=OVW`、`+0xA8=INTENB`、`+0xAC=INTFLG`、`+0xB0=OH2`。（名表组从 `+0x24` 起，driver 的 8-word 组
  跨在名表组边界上，但每个绝对偏移都能在名表里找到对应名字，未出现 LVDS 那种“整体 4 B 差”。）

### 4.4 调用者名字证据（◆/◇）

调用者都在 `ce_imgpipe_sen.c`（私有池含 `[SEN]` + `../camera_element/imgpipe/src/ce_imgpipe_sen.c`），
包括 `ce_imgpipe_sen_main_process`（`0xA90918` 区）、`ce_imgpipe_sen_start_ram`（`0xA92554` 区）、
`ce_imgpipe_sen_stop_ram`（`0xA8E1E4` 区）、`ce_imgpipe_sen_set_config*`（`0xA84780/0xA8C348` 区）等。
它们经 `0xA8D564` 一带对 LDIV 做 **`cmp w20,#4` 的 ch0..3 循环**、对 LNR 做 **`cmp w20,#8` 的 ch0..7 循环**。

### 4.5 真机基线（◇/◆ 地址）

`page_16003000.bin`：32 非零。ch0（`0x3000..0x31FF`）被完整配置：`+0x00=3,+0x04=0x11,+0x08=0x602,+0x10=0xBEA`，
`+0x60=0x12,+0x64=0xBE2,+0x70=0xBE2,+0x74=0x12,+0x78=0x12,+0x80=0xBBC,+0x84=4,+0x88=2,+0x8C=2,+0x90=0xA,
+0x94=0xBBC,+0x98=0xBBC,+0x9C=2,+0xA0=0x804,+0xB4=1`；ch1（`0x3200..0x33FF`）仅有少量位。
其中 `0xBE2=3042`、`0xBBC=3004`、`0xBEA=3050`、`0x602=1538` 与 analysis/328 的 **3042/6084、h-mix 行分割** 数字同量级，
是 LDIV=行分割/水平混合的强力旁证（◇）；analysis/138 也把同一功能记为 `sen.ldiv_hmix_mode`（`begin_in+0xB39`）。

### 4.6 结论

`0x16003000 + ch*0x200 (ch0..3)` = **SEN.LDIV**（行分割/水平混合，LDIV）。
**不是 B2B/B2R/R2Y/CNR/IPU/RSZ**。置信度：块身份 ◆（名表单元头+寄存器名+driver 偏移+ce_imgpipe_sen 调用者）；
“LDIV=line division/h-mix” ◇（数字旁证 + analysis/138/328）。

---

## 5. 块 4：`0x16003800 + ch*0x100` = **SEN.LNR**

### 5.1 基址/通道公式（◆）

`0x10946B0` 等：`cmp w0,#7`（ch 0..7）→ `ubfiz ch<<8` → `+0x3800` → `+0x16000000` = `0x16003800 + ch*0x100`。

### 5.2 wrapper / worker / 写偏移 / 常量（◆）

| wrapper 入口 | 尾分支 | worker | 写入 | 常量/位域 | 调用者（ce_imgpipe_sen.c） |
|---|---|---|---|---|---|
| `0x10946B0` | `0x10946D4` | `0x10893D0` | `+0x00` | `=1` | `0xA90854`（`cmp x20,#8` 循环 ch=0..7，仅当 `cfg[ch]==1`） |
| `0x10946F0` | `0x1094714` | `0x10893E0` | `+0x00` | `w1 & 3` | `0xA8D598`（`cmp w20,#8` 循环 ch=0..7） |
| `0x1094730` | `0x1094758` | `0x1089880` | 只读 `[x0]&3` | 状态读取 | `0xA8D1D8`（循环 8）、`0xAC8808`（轮询循环 8） |

**没有找到写 `+0x10..+0xCC` 配置区的 app wrapper。** 见 §7 的排除项：唯一同布局的 12 组配置 worker
`0x1089400` 的调用链是 `0x1090120 → 0x1090148 → 0x1089400`，其基址公式为
`0x16030200 + ch*0x1000`（`ubfiz ch<<12; add 0x30000; add 0x200`），**不是** `0x16003800+ch*0x100`。

### 5.3 名表/调用者证据（◆）

- 单元头 `iefw:dump_SEN_LNR0`（file `0x21F3DA8`）/ `..._LNR4`（file `0x21F5C48`），基址记录
  `0x0F30E18 → 0x16003800`、`0x0F34D98 → 0x16003C00`。
- 寄存器名：`IO_PRO.SEN.LNR[0..7].LNRTRG/LNRBR[4]/LNRINCR[4]/LNROFSR[4]/LNRBGR[4]/LNRINCGR[4]/LNROFSGR[4]/
  LNRBGB[4]/LNRINCGB[4]/LNROFSGB[4]/LNRBB[4]/LNRINCB[4]/LNROFSB[4]`。
  这是 **Bayer 四相（R/GR/GB/B）× 黑参考 BR / 增量 INCR / 偏移 OFS** 的结构，支持“前端 Bayer 域
  低噪声/黑电平校正”的语义（◇）；**与后级 CNR（色度降噪）不是一回事**。
- 调用者：`ce_imgpipe_sen.c` 的启动/模式/状态函数（`0xA90848/0xA8D598/0xA8D1D8` 等，均显式 ch0..7 循环）。

### 5.4 真机基线（◇/◆ 地址）

`page_16003800.bin` 与 `page_16003C00.bin` 各 68 个非零，形态完全相同：
每个通道 `+0x00=3`，并在 `+0x20..0x2C`、`+0x50..0x5C`、`+0x80..0x8C`、`+0xB0..0xBC` 四组各 4 个 word 为 `0x04000400`
（= 两个 16-bit `0x400`=1024）。按名表，这四组正好落在 `LNRINCR/LNRINCGR/LNRINCGB/LNRINCB`（增量组）上，
而 `LNRBR/BGR/BGB/BB`（黑参考组）为 0——是“黑参考 0 + 增量 1024”的合法默认形态（◇）。
`0x3C00` 页 = LNR[4..7]，与 `0x3800` 页同形态，说明 8 通道是同一硬件模板的 8 份实例。

### 5.5 结论

`0x16003800 + ch*0x100 (ch0..7)` = **SEN.LNR**（Bayer 域低噪声/黑电平台 LNR，前端）。
**不是 CNR，也不是 B2B/B2R/R2Y/IPU/RSZ。** 置信度：块身份 ◆；LNR 语义展开 ◇；
`+0x10..+0xCC` 配置区无 app 写者（可能复位/RTOS/另一世界）→ ○。

---

## 6. `0x16003400` / `0x16003C00`：不是“无写者”，是“无 literal 基址写者 + ch 偏移写者”

### 6.1 全镜像扫描结果（◆）

| 检查项 | `0x16003400` | `0x16003C00` |
|---|---|---|
| 作为 u32/u64 常量出现（全 36,160,000 B，4/8 B 步长） | 1 处：file `0x0F2E100`（dump 名表基址记录） | 1 处：file `0x0F34DA0`（dump 名表基址记录） |
| 代码段（file < 约 `0x2200000` 代码区）内出现 | **0 处** | **0 处** |
| `adrp+add/ldr` 直接构造该地址的指令 | 0 | 0 |
| B/BL 目标为“以该地址为基址的 wrapper” | 无（wrapper 是 ch 形参式，非 literal 地址） | 无（同左） |
| `track_ce_out.txt` / `mm_track_out.txt` 里的 STORE 行 | 无 | 无 |

`track_ce_out.txt` 的写者记录保持**符号通道** `x0`（不实例化 ch 值），例如：

```
line 13025: CALL 0x1093CD8 -> 0x10888B0  args=x0=0x16002400+256*x0
line 13112: CALL 0x10943A0 -> 0x10891F0  args=x0=0x16003000+512*x0
line 13156: CALL 0x10946D4 -> 0x10893D0  args=x0=0x16003800+256*x0
```

⇒ 扫描器只列了“基址+步长*x0”，**不会**生成 `0x16003400`/`0x16003C00` 这两个具体页的行。这是**扫描口径缺口**，
不是“没有写者”。

### 6.2 结构归属（◆，名表直证）

- `0x16003400` = `0x16003000 + 2*0x200` = **SEN.LDIV[2]** 的通道窗口；
  名表单元头 `iefw:dump_SEN_LDIV2`（file `0x21F2E58`），基址记录 `0x0F2E0F8 → 0x16003400`；
  该页含 `IO_PRO.SEN.LDIV[2].*` 与 `LDIV[3].*` 共 80 条命名寄存器。
- `0x16003C00` = `0x16003800 + 4*0x100` = **SEN.LNR[4]** 的通道窗口；
  名表单元头 `iefw:dump_SEN_LNR4`（file `0x21F5C48`），基址记录 `0x0F34D98 → 0x16003C00`；
  该页含 `IO_PRO.SEN.LNR[4..7].*` 共 188 条命名寄存器。
- 所以**“无寄存器”是明确错误的**：这两页各有整页的固件官方命名寄存器。

### 6.3 有 app 写者的直接证据（◆）

- **LDIV ch2/ch3**：`0x10943C0`（+0x00 mode）在 `0xA8D574` 被 `cmp w20,#4` 的 ch0..3 循环调用；
  `0x1094620`（status）在 `0xA8D1AC`/`0xAC87D8` 也是 ch0..3 循环；
  `0x1094400`（+0x04 ctrl）在 `0xA8E778`（stop_ram）里是 `w19=0..3` 循环。
  因此 `0x16003400`/`0x16003600` 的 `+0x00/+0x04` 等偏移在 ch=2/3 时**会被 app 写到**。
- **LNR ch4..7**：`0x10946F0`（+0x00 mode）在 `0xA8D598` 被 `cmp w20,#8` 的 ch0..7 循环调用；
  `0x10946B0`（+0x00 start）在 `0xA90854` 被 `cmp x20,#8` 循环调用（`if cfg[ch]==1`）；
  `0x1094730`（status）在 `0xA8D1D8`/`0xAC8808` 循环 ch0..7。
  因此 `0x16003C00..0x16003F00` 的 `+0x00` **会被 app 写到**（start/mode）。
- 真机基线也支持：`0x3400` 页 26 非零、`0x3C00` 页 68 非零；若这两页完全没人碰，不会在服务模式基线里呈现
  与相邻通道同形态的值（当然“复位默认非零”不能 100% 排除，见 6.5）。

### 6.4 但配置完整度不同（◇/○）

- `0x3400` 页的 LDIV[2]/[3] 非零明显少于 `0x3000` 页的 LDIV[0]：ch2/3 只有 `+0x00=2,+0x10=2,+0x80..0xA0=2,+0xB0/+0xB4` 等
  （每通道 13 个），没有 ch0 的 `0x602/0xBEA/0xBE2/0xBBC` 那套像素计数。可能只有部分 ctrl/area 写入，或这些通道是备用/未完全配置（○）。
- `0x3C00` 页的 LNR[4..7] 与 `0x3800` 页的 LNR[0..3] 形态一致（每通道 17 个非零：`+0x00` + 4 组×4），
  说明 8 通道的 **start/mode** 确实都写了；但 LNR 的 12 组完整配置（+0x10..+0xCC）在 app 里没有任何写者（见 §7），
  这部分要么是复位默认、要么由 RTOS/另一世界写（○）。

### 6.5 结论（给任务的原问题）

> **`0x16003400`、`0x16003C00` 不是“无 app 写者”，而是“无 literal 基址写者”：**
> 它们分别是 `SEN.LDIV[2]` 与 `SEN.LNR[4]` 的**通道窗口页**，由同一批 ch 偏移式 wrapper 在 ch=2/3、ch=4..7 时写入。
> 早先 `section.md` 的“无 app 写者”结论应更正；它成立于 `track_ce_out/mm_track_out` 的“符号通道不实例化”口径，
> 属于扫描缺口，不是硬件/寄存器缺失。两个页的**完整配置**是否由 app 写满：`0x3400` 部分（◇），`0x3C00` 的 +0x00 是（◆）、
> 配置区否/未定（○）。

---

## 7. 排除项与旁证（为什么不是别的块、以及扫描为什么会漏）

### 7.1 同布局但不同窗口：`PAS.LNR`（`0x16030200 + ch*0x1000`）——**不是**本报告块 4 的配置写者

- app 里存在另一套 LNR 风格 wrapper：`0x10900A0`（start）/`0x10900E0`（mode）/`0x1090120`（config）/
  `0x10901B0`（status），公式为 `cmp w0,#7; ubfiz ch<<12; add #0x30000; add #0x200; +0x16000000`
  = **`0x16030200 + ch*0x1000`**（ch0..7）。
- 它们 tail 到**同一组** worker：`0x10893D0/93E0/9400/9880`。其中 `0x1089400` 是完整 12 组×4 word 的配置 worker，
  **全镜像唯一调用者** = `0x1090148`（在 `0x1090120` 函数体内）。
- `0x10900A0..` 的调用者：`0xAD12C4`（`ce_stat.c` 统计层，池中有 `../camera_element/stat/src/ce_stat.c`）与 `0x7F24D0`。
- app 里另有 **`dump_PAS_LNR unit:`** 单元头字符串（file `0x21C71D8`），其描述符基址在 file `0x0E85E80`（含 `0x16000000` 基址字段）。
- ⇒ 该套 wrapper 服务于 **PAS 域的 LNR 实例**（dump 名 `PAS_LNR`），与 `0x16003800` 的 **SEN.LNR** 是不同窗口/实例。
  **不能**把 `0x1089400` 当成 SEN.LNR（0x3800）的配置写者（这点是本次最容易误判的坑，已在 CSV notes 标注）。

### 7.2 表驱动写者：`OBD0/OBD1`（`0x16004000 + i*0x100`）——说明“literal 扫描为 0”不等于没有写者

- file `0x225B428`（VA `0x1_1EC91428`）是一张 24 项 u64 表：`0x16004000 + i*0x100`（i=0..23）。
- wrapper `0x10947C0/47F0/4820` 用 `ldr x0,[table + idx*8]` 取基址后 tail 到
  `0x10898A0/98B0/98D0` 写 `+0x00/+0x80..0x90`；这是 **纯表驱动**，全镜像没有 `0x16004000` 的代码立即数。
- 名表把该窗口命名为 `IO_PRO.SEN.OBD0[0..3]`/`OBD1[...]`（Optical Black Detection，传感器黑电平台/统计）。
- 旁证意义：`0x1600_24xx..0x3Fxx` 的 6 个页里我们**已确认没有指向它们的 u64 指针表**（全镜像扫描只命中名表记录），
  所以表驱动缺口在这 4 个块上不成立；但它提醒后续审计：**literal 扫描 + 名表 + ch 偏移 + 表指针** 四种口径要一起用。

### 7.3 同窗口的其它 SEN 子块（非本任务块）

| 地址 | 名表单元 | 说明 |
|---|---|---|
| `0x16000C00 + ch*0x200` | `SEN.LVDS[0..3]` | CE-LVDS（CE_CHAIN.md 已详析；worker 0x10878B0/78C0/78D0/7950/7970） |
| `0x16001400 + ch*0x400` | `SEN.SLVSEC[0..3]` | SLVS-EC（wrapper 0x1093300 一带） |
| `0x16002A00 + ch*0x100` | `SEN.LINKMG[0..1]` | 合并模式（worker 0x10890C0/90D0/90F0/9140） |
| `0x16002C00 + ch*0x100` | `SEN.MONI[0..3]` | 监视/统计（CE_CHAIN §7.4） |
| `0x16004000 + i*0x100` | `SEN.OBD0/OBD1` | 表驱动，见 7.2 |

### 7.4 主 ISP 色链（证明这 4 块不在其中）

| 模块 | 窗口/依据 | 与本次块的关系 |
|---|---|---|
| B2B | ≈`0x1620xxxx`（LGM `0x16202004`、MTX `0x16202400`；外部同机型笔记 §5） | 不重叠 |
| B2R | `0x16220000`（analysis/152 §3.1、外部笔记 §5） | 不重叠 |
| LTM | `0x16240000`（外部笔记 §5） | 不重叠 |
| R2Y | `0x16300000`（analysis/152 §3.1、156 §2.5） | 不重叠 |
| RSZ | `0x16420000`（analysis/129 §648/1277） | 不重叠 |
| 3D LUT | `0x16B00000`（analysis/156 §2.5） | 不重叠 |
| CNR/IPU | 在 `0x1626xxxx/0x1638xxxx` 一带（本报告未逐块核，只给否定：均不在 `0x1600_2xxx..3Fxx`） | 不重叠 |

> 结论：按地址窗口划分，`0x1600_2400/2800/3000/3800` 一律是 **SEN 前端（传感器接口）子块**；
> analysis/136 §7.3 的链路 `SEN → SRO → B2B → B2R → R2Y → CNR → IPU → RSZ` 中，它们位于 **SEN 这一级**
> （MIPI/LDIV/LNR 属于传感器接口的接收/行分割/前端校正），不在 SRO 之后的处理级。

---

## 8. 能确认 / 不能确认

### 8.1 能确认（◆，可复核）

1. `0x16002400+ch*0x100` = **SEN.MIPID**（4 ch）；`0x16002800+ch*0x100` = **SEN.MPIMBRD**（2 ch）；
   `0x16003000+ch*0x200` = **SEN.LDIV**（4 ch）；`0x16003800+ch*0x100` = **SEN.LNR**（8 ch）——
   由 app 自有 dump 名表的**单元头字符串 + 基址记录 + 逐寄存器名**直证。
2. 四块**都不是** B2B/B2R/R2Y/CNR/IPU/RSZ；它们都在 `0x16000000` CE/SEN 窗口内，属“其它/SEN 前端”。
3. 各块 wrapper 入口/尾分支/worker/写偏移/常量/通道范围，凡本报告 §2–§5 表中列出的，均可由 `disf.py` 复现。
4. 各块的上游调用者：块 1/2 是 `CE_SensorCtrl_{Reset,Ctrl,Start,Set_Int}_{MIPID,MPIMBRD}`（名池直读）；
   块 3/4 是 `ce_imgpipe_sen.c` 的 start_ram/stop_ram/set_config/main/status 路径（[SEN] 标签池直读）。
5. `0x16003400`/`0x16003C00` 是 `SEN.LDIV[2]`/`SEN.LNR[4]` 的通道窗口页，各有 80/188 条固件命名寄存器；
   它们**没有 literal 写者**，但**有 ch 偏移写者**（mode/status 循环覆盖 ch2/3、ch4..7）。
   `section.md` 的“无 app 写者”应改为“无 literal 基址写者；有 ch 偏移写者”。
6. `0x1089400`（12 组 LNR 配置 worker）只属于 `0x16030200+ch*0x1000` 的 `PAS.LNR` 家族，**不是** SEN.LNR（0x3800）的写者。

### 8.2 不能确认（○/◇，需要后续）

1. `MIPID/MPIMBRD/LDIV/LNR` 四个缩写的**字面展开**：`MIPID=MIPI-D`（◇，analysis/328 同分组）、
   `LDIV=line division/h-mix`（◇，analysis/138 + 数字旁证）、`LNR=Bayer 域低噪声/黑电平`（◇，寄存器结构 + external 笔记
   把 `SEN.LNR[0] 0x16003800` 列在 front-end 节）；`MPIMBRD` 的 MBRD 展开本地无字符串（○）。
2. **ch2/ch3（LDIV）与 ch4..7（LNR）在各拍摄模式下是否功能启用**：服务模式基线有值，但没有 per-mode 对比；
   且这些通道可能只被写部分字段（0x3400 页明显比 0x3000 页少）。
3. **SEN.LNR 的配置区 `+0x10..+0xCC` 的写者**：app 内无（0x1089400 属 PAS.LNR）；可能是复位默认、
   RTOS/其它世界、或未发现的间接路径。需 RTOS 侧静态扫描或运行时只读对比（本次任务范围不做）。
4. **`0x16003400/0x16003C00` 的“配置完整度”**：LDIV[2/3] 是否只写 ctrl/area 而不写 geometry（0xBE2 那套）、
   LNR[4..7] 是否只写 start/mode，未在 app 内找到按通道区分的分支（循环函数体对所有 ch 相同，值来自配置数组，数组内容 ○）。
5. **名表 vs driver 的 4 B 级对齐**：LDIV 的绝对偏移逐项吻合（◆）；LNR 的 PAS 变体存在 4 B 级错位
   （0x1089400 首组 `+0x10` 与 SEN.LNR 的 `+0x14=BR[0]`），但那是不同窗口/不同实例，未影响本报告的块归属判定。

---

## 9. 复现（只读命令）

```powershell
# 1) wrapper 族反汇编（含基址公式与 tail worker）
python work/chain/disf.py 0x1093C00 0x1094A00      # 块1/2/3/4 的 IM_PRO wrapper
python work/chain/disf.py 0x1090080 0x1090200      # PAS.LNR 家族（排除项）

# 2) worker 反汇编（写入偏移/常量）
python work/chain/disf.py 0x1088860 0x1089010      # MIPID workers
python work/chain/disf.py 0x1089020 0x10890B0      # MPIMBRD workers
python work/chain/disf.py 0x10891F0 0x10893D0      # LDIV workers
python work/chain/disf.py 0x10893D0 0x1089400      # LNR start/mode/status workers
python work/chain/disf.py 0x1089400 0x1089890      # PAS.LNR 配置 worker（排除项）

# 3) 调用者（B/BL 全镜像扫描）
python work/chain/xrefs.py callers 0x1093BF0 0x1093C30 0x1093C70 0x1093CB0 0x1093D40 0x1093DD0 `
  0x1093E60 0x1093EA0 0x1093EE0 0x1093F20 0x1093FB0 0x1094380 0x10943C0 0x1094400 `
  0x1094440 0x10944D0 0x1094560 0x1094620 0x10946B0 0x10946F0 0x1094730

# 4) 名表解析（找单元头/基址/逐寄存器名；只读）
python -c @"
import struct
B=open(r'work\compress_pr_app.bin','rb').read(); BASE=0x1_1CA36000
def cstr(va):
    o=va-BASE; e=B.find(b'\x00',o); s=B[o:e]
    return s.decode() if 0<=o<len(B) and 0<len(s)<300 and all(32<=c<127 for c in s) else None
for o in range(0,len(B)-16,8):
    np,a=struct.unpack_from('<QQ',B,o)
    if 0x16002400<=a<0x16004000:
        s=cstr(np)
        if s: print('0x%08X'%a, s)
"@

# 5) 真机服务模式基线页（只读产物）
#    work/realread/ISP/base/page_16002400.bin ... page_16003C00.bin
```

> 参考既有分析：`work/chain/CE_CHAIN.md`（CE/LVDS/MONI 的同类分析、SEN 窗口的命名法）、
> `analysis/328-CE输入面积的定位.md` §2.2/§4.2（CE_SensorCtrl 名字清单与 RTOS dump 名表）、
> `analysis/136-固件逐部分详解.md` §7.3（SEN→SRO→B2B→… 管线图）、
> `analysis/138-PDAF模式门控分析.md`（`sen.ldiv_hmix_mode`）、`work/chain/track_ce_out.txt`（符号写入追踪）。

---

## 10. 合规

- 纯静态；未连接/启动模拟器、未连接相机、未写 flash/寄存器、未上传。
- 不含密钥、序列号、S9 细节；只引用本地报告结论。
- 只新增/覆写任务允许的两个文件：本报告与 `analysis/443-data/20-isp-pages/writer_module_map.csv`；
  未修改 `master_rows.csv` 或其它既有文件。

**一句话收束：四个“未命名 ISP/CE 块”其实都不是 ISP 后级色链，而是固件名表直证的 SEN 前端子块——
MIPID / MPIMBRD / LDIV / LNR；`0x3400` 与 `0x3C00` 不是“无写者的两个块”，而是 LDIV[2]/LNR[4] 的通道窗口页，
早先的“无 app 写者”是 literal 扫描口径造成的假阴性。**
