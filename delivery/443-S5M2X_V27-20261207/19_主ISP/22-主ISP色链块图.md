# 22 · 主 ISP 色链 MMIO 块图（纯静态）

> 任务树：`tree-e0a4c592ab90b5c0`（全库一致性审计与纠错）；执行：子代理 `isp-map`
> 对象：`work\compress_pr_app.bin`（DC-S5M2X V2.7 明文，36,160,000 B）
> 口径：`file` = app 文件偏移；`VA = 0x1_1CA36000 + file`；`PA = VA + 0x3_00000000`。
> 性质：**纯静态**（全镜像字符串/表扫描 + 字面量池 xref + Capstone 定点反汇编）。
> 未连接相机、未启动/连接模拟器、未写任何寄存器/固件。
> 证据等级：◆ 直证（名表或指令可复核）｜◇ 强推断｜○ 未定。

---

## 0. 一句话结论

主色链 6 个候选块中 **5 个成立并已细化到寄存器级**：B2B=`0x16200000`（2 unit × 0x8000）、
B2R=`0x16220000`（2 pipe × 0x1000）、LTM=`0x16240000`（2 pipe × 0x2000）、
R2Y=`0x16300000`（2 pipe × 0x80000，R2Y[1]=`0x16380000`）、RSZ=`0x16420000`（单实例，2035 个命名寄存器）；
3D LUT 窗口 `0x16B00000` 成立（每 pipe 0x80000，曲线表平面 `+0x6A000/0x6A400/0x6A800` 直证）。
**IPU 与 MCEIS 在 app 内没有 iefw dump 表，也没有可复核的 MMIO 基址 → 记为“未找到”。**

---

## 1. 方法：app 里其实有**两套** dump 元数据

上一轮只用了第一套（`iefw:dump_*`），所以 B2B/B2R/LTM 只拿到“候选基址”。本次把两套都解析了：

| 套 | 记录形式 | 覆盖的单元 | 用法 |
|---|---|---|---|
| ① `iefw:dump_<UNIT> ---...`（500 条） | `.rodata` 里 `{u64 addr, u64 name_ptr}` 记录流 + 单元头 | **SEN 4683 / CNR 2124 / RSZ 2035 / R2Y[0] 1439 / R2Y[1] 1439 / STAT 1600** | 直接给出**绝对寄存器地址 + 官方寄存器名** |
| ② `dump_<UNIT> unit:`（B2B 51、B2R 65、LTM 72、LTMMAP 60、LTMRBK 44、SRO 63、TDNR 77、PAS 11 …） | 每个单元头后跟 `{ header, "iefw:%s", base, suffix, prefix, ... }` 字面量池；**寄存器偏移写在单元函数的指令里**（`ubfiz` 单元位移 + `add #imm`） | **B2B/B2R/LTM/IPU?**（IPU 无）、TDNR、SRO、PAS | 解析 500 个`dump_*`头 → 用 Capstone 逆向每个单元函数的地址算式，恢复 `(prefix+unit+suffix, addr)` |

> 关键判据：套 ② 的地址算式统一为
> `addr = base_const + (unit << S) + Σimm`，其中 `base_const` 取自单元字面量池，`S` 取自 `ubfiz wX,#S,#0x20`，`Σimm` 取自后续 `add`。
> 本任务用该法恢复出 B2B 559、B2R 176、LTM 217 个“每 unit 命名寄存器”。方法产物（临时）在 `%TEMP%\isp_map\dumpmap.txt`，最终结论不回写临时文件。

---

## 2. 块图总表

| 模块 | base | stride | channels | 命名寄存器数 | 置信度 |
|---|---:|---:|---|---:|---|
| B2B | `0x16200000` | `0x8000` | 2（◇） | 559/unit | ◆ base/stride/regs；◇ ch |
| B2R | `0x16220000` | `0x1000` | 2 | 176/unit | ◆ |
| LTM | `0x16240000` | `0x2000` | 2 | 217/unit | ◆ |
| R2Y | `0x16300000` | `0x80000` | 2 | 1439/pipe | ◆ |
| RSZ | `0x16420000` | 子块 0x100/0x200/0x800/0x1000 | In3/Out5/Core5/Cubic5/Conv5/AKICK2 | 2035（单实例） | ◆ |
| 3D LUT | `0x16B00000` | `0x80000`（pipe） | 2 | LUT RAM，无寄存器名表 | ◆ base/stride；◇ 平面偏移 |
| IPU | **未找到** | — | — | 0 | ○ |
| MCEIS | **未找到** | — | — | 0 | ○ |

### 2.1 B2B（`0x16200000 + unit*0x8000`）

- 地址算式（◆，file `0xE14DF8` 起）：`ubfiz x0,x19,#0xf`（unit×0x8000）→ `add x0,x0,#0x200,lsl#12`（+0x200000）→ `add #off` → `ldr x4,[slot=0x16000000]` → `add x4,x4,x0` ⇒ `0x16200000 + unit*0x8000 + off`。
- 寄存器名（套②，prefix=`IO_PRO.B2B[`）恢复 559 条/unit；子块：
  `B2BTOP 0x00-0xA4`、`PG 0x100`、`PGAINP 0x200`、`PZSFTA 0x300`、`ELF 0x800`、`PZSFTA2 0x1000`、
  `FSHD 0x146C`、`PGAIN2 0x1800`、`PGAIN2R 0x1900`、`FF[0/1] 0x1A00/0x1B00`、`PZSFTD 0x1C00`、
  `LGM 0x2000`、`MTX 0x2400`、`P2M[0..3] 0x2500-0x2800`、`PWCH[0..3] 0x2A00-0x2D00`、
  `M2P 0x2F00-0x3400`、`PRCH[0..6] 0x3600-0x3C8C`、`AKICK 0x7800-0x7C18`。
- 关键寄存器：`B2BTOP.B2BTOPCTL1 +0x08`、`B2BTOP.CHOUTCTL +0x40`、`LGM.LGMTRG +0x2000`、`MTX.MTXTRG +0x2400`、`PRCH[0].PRCHTRG +0x3600`、`AKICK.AKSR +0x7800`。
- 写者：app 内是 CE 层 `ce_imgpipe_b2b_*`（字符串 0x20DFB88 起）；本时间盒未定位到直接 `str` → ◇。

### 2.2 B2R（`0x16220000 + pipe*0x1000`）

- 地址算式（◆，file `0xE352B4` 起）：`ubfiz x21,#0xc`（pipe×0x1000）+ base `0x16220000`（字面量槽 107 处）。
- 176 条/unit：`AKICK 0x000-0x418`、`F_B2R 0x800-0x9B8`、`YBRAX 0xA00`、`B2RMODE 0xA4C`、`DIN* 0xAB0-0xAC8`、
  `RGB* 0xB20-0xB2C`、`YBW* 0xC00-C90`、`CDCUS 0xD0C`、`RSZBCS 0xE00`、`RSZQK0/1/2/3 0xE20/0xE80/0xF00/0xF80`。
- 关键寄存器：`F_B2R.CNTL +0x800`、`F_B2R.WBHCTL +0x84C`、`B2RMODE +0xA4C`、`DINSEL +0xA48`、`AKICK.AKSR +0x000`。

### 2.3 LTM（`0x16240000 + pipe*0x2000`）

- 地址算式（◆，file `0xE764E0`/`0xE815E0`/`0xE7D7D0` 的单元函数）：`ubfiz x21,#0xd`（pipe×0x2000）+ base `0x16240000`（字面量 260 处）。
- 三段（217 条/unit）：`RBK 43 条 0x000-0x170`、`MAP 58 条 0x400-0x6E0`、`LTM 116 条 0x800-0xBF4`。
- 关键寄存器：`RBK.RBKSR +0x000`、`MAP.MAPSR +0x400`、`MAP.MTRG +0x408`、`LTM.LTMSR +0x800`、`LTM.LTRG +0x808`、
  `LTM.LTMMD +0xB50`、`LTM.KNE +0xBE0`、`LTM.CLP +0xBF4`、`LTM.YSBPOF[0/1] +0x900/0x904`。
- 写者：app 侧 LTM 驱动区 file `0x1078000-0x107F000` 大量引用 `0x16240000`（◇）；直接 `str` 未逐条确认。

### 2.4 R2Y（`0x16300000 + pipe*0x80000`）

- 名表（套①）：`IO_R2Y[0]` 1439 条、`IO_R2Y[1]` 1439 条；R2Y[1]=`0x16380000`。
- pipe 步长直证（◆）：写者访问器 `file 0x109CB50` 用 `ubfiz x2,x0,#0x13`（pipe×0x80000）。
- 子块：`F_R2Y 0x0000-0x34C8`（1288 条）、`AKICK 0x8000-0x8418`（80 条）、控制区 `0x9000-0x9340`（71 条）。
- 关键寄存器（地址为绝对地址）：`CC0CTL 0x16300080`、`CCYC 0x163000D8`、`MCYC[0] 0x16301000`、`WGTCTL 0x16302000`、
  `TCCTL 0x16302100`、`GMCTL 0x16302220`、`GMALX[0] 0x16302400`、`GMYBX[0] 0x16302C00`、`CC2CTL 0x16302E00`、
  `YBLEND 0x16302EA0`、`DRCCTL 0x16302EC0`、`NRCTL 0x16302F00`、`AKICK.AKSR 0x16308000`、`R2YMODE 0x16309054`、`RAMAEN 0x16309058`。
- 写者（◆）：app 内每寄存器 RMW 访问器区 `file 0x109C000–0x10B2000`；实例 `0x109CB6C str w2,[x0,#0x1058]`（=RAMAEN）。

### 2.5 RSZ（`0x16420000`，单实例）

- 名表（套①）：`IO_RSZ` 2035 条，地址直接给出子块与步长：
  `TOPCTL 0x16420000`；`INCH[0..2] 0x16421000+ch*0x100`（18 条/ch）；`OUTCH[0..4] 0x16422000+ch*0x100`（20/ch）；
  `CORE_RSZ[0..4] 0x16423000+ch*0x100`（14/ch）；`CUBIC[0..4] 0x16424000+ch*0x200`（67/ch）；
  `CONV[0..4] 0x16425000+ch*0x800`（230/ch）；`BLEND 0x1642C000-0x1642F4DC`（295）；`AKICK[0/1] 0x16431000/0x16432000`（15/ch）。
- 关键寄存器：`INCH[0].ISRST 0x16421000`、`OUTCH[0].OSRST 0x16422000`、`CORE_RSZ[0].CORE_IN 0x16423000`、
  `CUBIC[0].QK0 0x16424000`、`CONV[0].CONV_EN 0x16425000`、`BLEND.OSD_CSC[0] 0x1642D000`、`AKICK[0].AKSR 0x16431000`。
- 写者（◆）：访问器区 `file 0x10B3F00–0x10BA400`；实例 `0x10B3FB4 str w0,[x21,x20]`。

### 2.6 3D LUT / R2Y TDL RAM（`0x16B00000`）

- 基址直证（◆）：字面量槽 `file 0x10AD628 = 0x16B00000`，引用点 `0x10AD574`；装载器 `file 0x10AD550`：
  `ubfiz x0,x20,#0x13`（pipe×0x80000）→ `+0x6A000` → `+{0,0x400,0x800}`（w21=0/1/2）→ `+0x16B00000` → `ldrh/strh` 循环（0x10AD588/0x10AD58C），每平面 `0x202` B（=257×u16）。
- ⇒ `0x16B00000` 是**每 pipe 0x80000 的 LUT RAM 窗口**；本次直证的是 `+0x6A000/+0x6A400/+0x6A800` 的 3×257×u16 曲线表。
- 17³ 3D LUT 平面偏移 `+0x8000/+0x18000/+0x20000/+0x28000` 引自 `analysis/156`（◇，本任务未复算）。

---

## 3. 与上一轮候选基址的差异

| 模块 | 上一轮候选 | 本次结论 | 判定 |
|---|---|---|---|
| B2B | `0x1620xxxx`（未定） | `0x16200000`，unit 步长 `0x8000`，子块偏移全部给出 | **成立 + 细化** |
| B2R | `0x16220000` | 成立；pipe 步长 `0x1000`（候选未给） | **成立 + 细化** |
| LTM | `0x16240000` | 成立；pipe 步长 `0x2000`；RBK/MAP/LTM 三段偏移 | **成立 + 细化** |
| R2Y | `0x16300000` | 成立；pipe 步长 `0x80000`；R2Y[1]=`0x16380000` 重建表直证 | **成立 + 细化** |
| RSZ | `0x16420000` | 成立；单实例 2035 条，子块/通道步长全部给出 | **成立 + 细化** |
| 3D LUT | `0x16B00000`（◇） | 基址/pipe 步长成立（◆）；3D LUT 平面偏移仍未在 app 内独立复算（◇） | **成立，平面布局待复核** |
| IPU | 未给候选 | app 无 `IO_IPU`/`IM_IPU`/dump 单元/基址字面量 | **未找到** |
| MCEIS | 未给候选 | app 无 "MCEIS"/"MCEI" 字符串；443 的 MCEIS 描述符属 RTOS | **未找到** |

> 说明：上一轮把 B2B 猜成“`0x1620xxxx`”方向正确，但 B2B 的 base **不是** 0x16202004/0x16202400（那是 LGM/MTX 子块偏移），
> 全块 base 是 `0x16200000`；`0x162C0000` 是 **TDNR** 块（本次同时解析出 154 条/unit），不要与 B2B 混。

---

## 4. 未找到项（不猜）

1. **IPU**：app 全镜像无 `IO_IPU` / `IM_IPU` 字符串、无 `dump_IPU_*` 单元头、无候选基址字面量。
   仅见 CE 层 `ce_imgpipe_ipu_*`（file 0x20E96E8 起 48 条）与 `Sys_Addr_IPU_SetNocDdr` 日志。⇒ 未找到 MMIO 块，○。
2. **MCEIS**：app 内 "MCEIS"/"MCEI" 0 命中；`iefw:dump_*` 500 个单元中也没有编码器单元。
   `analysis/443-S5M2X_V27_字节级寄存器级全拆解.md` §5.1 的 MCEIS0-23（24×40 B，u4="MCEI"）属 **RTOS 组件描述符**，
   不是 app 偏移，也不能当 MMIO 基址。⇒ 未找到，○。
3. **B2B 的 channel 数**：单元位移 1<<15 与时钟日志 `B2B0CK/B2B1CK` 指向 2 个实例，但本时间盒未反汇编 unit 上界检查（`cmp w0,#N`）⇒ ◇。

---

## 5. 下一步 live 只读建议（不做写操作）

> 服务模式/取景下用既有只读通道读；每次 4 B 起步，整页时按 1 KiB 分页；只读。
> 判据：与静态预测“块基址/子块头寄存器非零且与名表偏移对得上”一致即成立；全 0 或全 0xFFFFFFFF 视为未上电/未映射。

| 优先级 | 地址 | 长度 | 目的 |
|---:|---|---:|---|
| 1 | `0x16240000` | 0x1000 | LTM：RBK.RBKSR(+0x000)/MAP.MAPSR(+0x400)/LTM.LTMSR(+0x800) 是否存在且非零 |
| 1 | `0x16220000` | 0x1000 | B2R：AKICK.AKSR(+0x000)/F_B2R.CNTL(+0x800)/B2RMODE(+0xA4C) |
| 1 | `0x16300000` | 0x3500 | R2Y F_R2Y：CC0CTL/CCYC/MCYC/TCCTL/GMCTL/CC2CTL/YBLEND/DRCCTL |
| 1 | `0x16309000` | 0x350 | R2Y 控制区：R2YMODE(+0x54)/RAMAEN(+0x58)/YYRCTL(+0x104) |
| 2 | `0x16200000` | 0x8000 | B2B：B2BTOP 0x00-0xA4、LGM 0x2000、MTX 0x2400、PRCH 0x3600、AKICK 0x7800 |
| 2 | `0x16420000` | 0x400 | RSZ TOPCTL 页；再读 0x16421000/0x16422000/0x16423000/0x16424000/0x16425000（各 0x100） |
| 3 | `0x16208000` | 0x8000 | B2B unit1 是否存在（判据：与 unit0 同形态即 2 实例成立） |
| 3 | `0x16221000` / `0x16242000` | 0x1000 / 0x2000 | B2R pipe1 / LTM pipe1（同理） |
| 3 | `0x16B00000+0x6A000` | 0x300 | 3D LUT 曲线表区（3×257×u16）形态；`0x16B08000/+0x18000` 为 156 的 LUT 平面（◇ 待复核） |
| — | `0x16400000` | 0x1000 | CNR（邻块，顺带核对 443 的 0x1640xxxx 归属） |

---

## 6. 证据与复现（只读）

- 名表①提取：`analysis/443-data/08e-awb/evidence/io_regmap.csv`（3464 条 R2Y/CNR）+ `extract_regmap.py`；本任务用同法扩展到 `{u64 addr,u64 name}` 的 13322 条（含 RSZ/SEN/STAT）。
- 名表②（B2B/B2R/LTM）：见 `work/main_isp/REPORT.md` §2-§3 的 file offset 与命令。
- 反汇编：`work/chain/disf.py`；基址字面量 xref：`work/chain/scan_lits.py` 思路（本任务用 numpy 快扫 adrp+ldr）。

```powershell
python work\chain\disf.py 0xE14DF8 0xE14E30    # B2B：unit<<15 + 0x200000 → 0x16200000
python work\chain\disf.py 0xE352B4 0xE352D0    # B2R：unit<<12 + 0x16220000
python work\chain\disf.py 0xE764E0 0xE76598    # LTM：unit<<13 + 0x16240000（YSBPOF）
python work\chain\disf.py 0x109CB50 0x109CB74  # R2Y 访问器：pipe<<19 + 0x16300000
python work\chain\disf.py 0x10AD550 0x10AD608  # 3D LUT：pipe<<19 + 0x16B00000 + 0x6A000
```

---

## 7. 合规

- 纯静态；未连接/启动模拟器、未连接相机、未写 flash/寄存器、未上传。
- 只写 `analysis/443-data/22-main-isp/isp_blocks.csv`、`section.md`、`work/main_isp/REPORT.md`；未改 `master_rows.csv` 或其它既有文件。
- 无密钥、序列号、S9 细节；只引用本地报告结论。
