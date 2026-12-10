# 主 ISP 色链 MMIO 块图（静态定位报告）

> 任务树：`tree-e0a4c592ab90b5c0`（全库一致性审计与纠错）；执行：子代理 `isp-map`
> 对象：`work\compress_pr_app.bin`（DC-S5M2X V2.7 明文 app，36,160,000 B）
> 口径：`file` = app 文件偏移；`VA = 0x1_1CA36000 + file`；`PA = VA + 0x3_00000000`。
> 性质：**纯静态**（全镜像字符串/表扫描 + 字面量池 xref + Capstone 定点反汇编）。
> 未连接相机、未启动/连接模拟器、未写任何寄存器/固件/EEPROM；未上传。
> 证据等级：◆ 直证｜◇ 强推断｜○ 未定。
> 时间盒：本报告为 15 min 收尾版；未完成项显式标注（不猜）。

---

## 0. 结论摘要

| 模块 | base | stride | 命名寄存器 | 置信度 |
|---|---:|---:|---:|---|
| B2B | `0x16200000` | `0x8000`/unit | 559/unit | ◆ base/stride；◇ ch=2 |
| B2R | `0x16220000` | `0x1000`/pipe | 176/pipe | ◆ |
| LTM | `0x16240000` | `0x2000`/pipe | 217/pipe (RBK43+MAP58+LTM116) | ◆ |
| R2Y | `0x16300000` | `0x80000`/pipe | 1439/pipe（R2Y[1]=`0x16380000`） | ◆ |
| RSZ | `0x16420000` | 子块 0x100/0x200/0x800/0x1000 | 2035（单实例） | ◆ |
| 3D LUT | `0x16B00000` | `0x80000`/pipe | LUT RAM（无寄存器名表） | ◆ base/stride；◇ 平面 |
| IPU | **未找到** | — | 0 | ○ |
| MCEIS | **未找到** | — | 0 | ○ |

> 与上一轮候选对比：B2B/B2R/LTM/R2Y/RSZ/3D LUT 六个地址全部成立，且本次给出步长与寄存器级偏移；
> `0x162C0000` 不是 B2B，是 **TDNR**（本次同样解析出 154 条/unit，作为邻块旁证）。

---

## 1. 决定性证据源：app 里有**两套** dump 元数据

上一轮只用第一套，所以 B2B/B2R/LTM 只能停在“候选基址”。两套的区别是本次的核心发现：

### 1.1 套①：`iefw:dump_<UNIT>` + `{u64 addr, u64 name_ptr}` 记录

- 全镜像 `iefw:dump_*` 单元头 **500 条**（file `0x21B26F8`..`0x2245A18`）。
- 覆盖单元：**SEN 4683、CNR 2124、RSZ 2035、R2Y[0] 1439、R2Y[1] 1439、STAT 1600** 条 `{addr,name}`。
- 记录格式：主体为 16 B `{u64 addr, u64 name_ptr}`；组头有 `{u32 addr, u32 0, u64 name_ptr}` 变体。
- 全镜像 16 B 对齐扫描共命中 **13,322** 条（含 2 条 IM_DISP 误报），与 500 单元头自洽。

关键 file offset（本任务实测）：

| 内容 | file offset |
|---|---|
| `IO_R2Y[0].F_R2Y.CNTL` 记录（addr `0x16300000`） | `0xE89268` |
| `IO_R2Y[0].F_R2Y.CCYC` 记录（addr `0x163000D8`） | `0xE89BC8` |
| `IO_R2Y[0].F_R2Y.TCCTL` 记录（addr `0x16302100`） | `0xE98638` |
| `IO_R2Y[0].F_R2Y.CC2CTL` 记录（addr `0x16302E00`） | `0xEA0A60` |
| `IO_RSZ.TOPCTL` 记录（addr `0x16420000`） | `0xEFCB80` |
| `IO_RSZ.INCH[0].ISRST` 记录（addr `0x16421000`） | `0xEC7B08` |
| `IO_R2Y[0].F_R2Y.CCYC` 名串 | `0x21C8EC0` |
| `IO_R2Y[0].F_R2Y.TCCTL` 名串 | `0x21D2B48` |
| `IO_R2Y[0].F_R2Y.CC2CTL` 名串 | `0x21C90A8` |
| `IO_RSZ.TOPCTL` 名串 | `0x21EFCE0` |
| `IO_RSZ.INCH[0].ISRST` 名串 | `0x21EE8F8` |

> 注：既有产物 `analysis/443-data/08e-awb/evidence/io_regmap.csv`（3464 条）只覆盖 R2Y+CNR，
> 因为它只扫 `file 0xE00000-0xEA0000` 且限 `IO_`/`IM_` 前缀；本次扩大到全镜像才拿到 RSZ/SEN/STAT。

### 1.2 套②：`dump_<UNIT> unit:` + 单元函数内的地址算式

这是 B2B/B2R/LTM 命中的关键。每个单元（如 `dump_B2B_B2BTOP unit:`）对应**一个 dump 函数**，其字面量池形如：

```
[0] 0x1_0FAB2970            ; 源文件名
[1] 0x1_1EC334C8            ; tag
[2] header "dump_B2B_B2BTOP unit:"
[3] fmt    "iefw:%s"
[4] base   = 0x16000000（B2B） / 0x16220000（B2R） / 0x16240000（LTM）
[5..] suffix "].B2BTOP.SR.word" 、prefix "IO_PRO.B2B[" 、"" 、更多 suffix …
```

寄存器地址**不在表里**，而在同一函数代码中：

```
ubfiz xN, xUnit, #S, #0x20    ; unit 位移（S=15 B2B / 12 B2R / 13 LTM）
add   xN, xN, #imm            ; 子块/寄存器偏移（可能多条，含 lsl#12）
adrp  xB, page ; ldr x4,[xB,#slot]   ; x4 = base
add   x4, x4, xN              ; addr = base + unit<<S + Σimm
ldr   x3,[..] (suffix) ; ldr x1,[..] (prefix) ; blr print
```

关键单元头的 file offset：

| 单元头 | 字符串 file | 池引用 file | base 槽 file / 值 | 单元函数 code |
|---|---|---:|---|---|
| `dump_B2B_B2BTOP unit:` | `0x21AAB38` | `0xE151A8` | `0xE151B8` / `0x16000000` | `0xE14DF4`-`0xE1517C` |
| `dump_B2R_FB2R unit:` | `0x21B0F78` | `0xE35590` | `0xE355A0` / `0x16220000` | `0xE352B4`-`0xE3557C` |
| `dump_LTM_YSBPOF unit:` | `0x21C5338` | `0xE76610` | `0xE76620` / `0x16240000` | `0xE764E0`-`0xE76600` |
| `dump_LTM_YSBPGA unit:` | `0x21C52F0` | `0xE76780` | `0xE76790` / `0x16240000` | `0xE76650`-`0xE7676C` |
| `dump_LTMMAP_MAPSR unit:` | `0x21C5970` | `0xE7D7A0` | `0xE7D7B0` / `0x16240000` | `0xE7D7D0`-`0xE7D88C` |
| `dump_LTMRBK_RBKSR unit:` | `0x21C6850` | `0xE815A8` | `0xE815B8` / `0x16240000` | `0xE815E0`-`0xE8169C` |
| `dump_B2B_All unit:` | `0x21AA0C0` | 派发器（无 base） | — | — |
| prefix `IO_PRO.B2B[` | `0x21AAB78` | — | — | — |
| prefix `IO_B2R[` | `0x21B0C88` | — | — | — |
| prefix `IO_LTM[` | `0x21C5368` | — | — | — |

> `dump_*_All` 是“遍历所有 unit 的派发器”，本身不带 base；`dump_*_All` 的 `cmp w0,#N` 可用于复核 unit 上界。
> 本时间盒未逐条反汇编这些派发器，B2B 的 channel=2 由地址位移 1<<15 + 时钟日志 `B2B0CK/B2B1CK`（file `0x21A9BF8`/`0x21A9C20`）判断，标 ◇。

### 1.3 字面量池（base 常量）xref 数量

按 8 B 对齐全镜像扫描 u64 槽，再用 adrp+ldr 快扫引用点：

| base 值 | u64 槽数（近似） | 说明 |
|---|---:|---|
| `0x16000000` | 645+ | CE/B2B/PAS/SRO 共用；B2B 再加 +0x200000 |
| `0x16220000` | 107 | B2R |
| `0x16240000` | 260 | LTM |
| `0x162C0000` | 117 | TDNR（邻块，非本任务） |
| `0x16300000` | 129 | R2Y[0] |
| `0x16380000` | 1 | R2Y[1]（多由 pipe<<19 现算） |
| `0x16400000` | 53 | CNR |
| `0x16420000` | 45 | RSZ |
| `0x16B00000` | 14 | 3D LUT/R2Y TDL RAM |

---

## 2. 地址算式（逐块，指令级）

### 2.1 B2B：`0x16200000 + unit*0x8000`

file `0xE14DF4`（`dump_B2B_B2BTOP`）：
```
0xE14DF4  ubfiz x0, x19, #0xf, #0x20    ; unit<<15
0xE14DF8  add   x0, x0, #0x200, lsl #12 ; +0x200000
0xE14DFC  add   x0, x0, #0x20           ; +reg_off
0xE14E04  ldr   x4, [x1, #0x1b8]        ; *(0xE151B8)=0x16000000
0xE14E08  add   x4, x4, x0              ; 0x16200020 + unit*0x8000
```
同族 B2B dump 单元 51 个（`dump_B2B_*`），恢复 559 个命名寄存器/unit。
范围 `0x16200000..0x16207C18`（unit0），子块偏移见 `section.md` §2.1。

### 2.2 B2R：`0x16220000 + pipe*0x1000`

file `0xE352B4` 起（`dump_B2R_FB2R` 同族）：
```
ubfiz x21, #0xc        ; pipe<<12
add   x0, x0, #imm
ldr   x4, [slot 0xE355A0]  ; 0x16220000
add   x4, x4, x0
```
65 个 `dump_B2R_*` 单元 → 176 个命名寄存器/pipe。

### 2.3 LTM：`0x16240000 + pipe*0x2000`

file `0xE764E0`（`dump_LTM_YSBPOF` 所在函数，pool `0xE76610`）：
```
0xE76560  ubfiz x0, x21, #0xd, #0x20   ; pipe<<13
0xE76564  add   x0, x0, #0x900
0xE7656C  ldr   x4, [x1, #0x620]       ; *(0xE76620)=0x16240000
0xE76570  add   x4, x4, x0             ; 0x16240900 + pipe*0x2000
```
72(LTM)+60(LTMMAP)+44(LTMRBK) = 176 个 dump 单元 → 217 个命名寄存器/pipe（RBK 43 + MAP 58 + LTM 116）。

### 2.4 R2Y：`0x16300000 + pipe*0x80000`

pipe 步长直证：R2Y 访问器 file `0x109CB50`：
```
0x109CB50  ubfiz x2, x0, #0x13, #8     ; pipe<<19 = pipe*0x80000
0x109CB58  ldr   x0, [slot 0x109CB78]  ; 0x16300000
0x109CB5C  add   x0, x0, x2
0x109CB60  add   x0, x0, #8, lsl #12   ; +0x8000
0x109CB64  ldr   w2, [x0, #0x1058]
0x109CB68  bfxil w2, w1, #0, #1
0x109CB6C  str   w2, [x0, #0x1058]     ; R2Y[pipe].RAMAEN
```
名表① `IO_R2Y[0]`/`[1]` 各 1439 条（`0x16300000..0x16309340` 与 `0x16380000..0x16389340`）。

### 2.5 RSZ：`0x16420000`

名表① `IO_RSZ` 2035 条，地址直接编码子块步长（无需猜）：
```
TOPCTL      0x16420000 (1)
INCH[0..2]  0x16421000 + ch*0x100   18/ch
OUTCH[0..4] 0x16422000 + ch*0x100   20/ch
CORE_RSZ[0..4] 0x16423000 + ch*0x100 14/ch
CUBIC[0..4] 0x16424000 + ch*0x200   67/ch
CONV[0..4]  0x16425000 + ch*0x800   230/ch
BLEND       0x1642C000..0x1642F4DC  295
AKICK[0/1]  0x16431000 + ch*0x1000  15/ch
```

### 2.6 3D LUT / R2Y TDL RAM：`0x16B00000 + pipe*0x80000`

file `0x10AD550`（3D LUT/曲线装载器）：
```
0x10AD558  ubfiz x0, x20, #0x13, #8    ; pipe<<19
0x10AD55C  cmp   w21, #1 / #2          ; 平面选择
0x10AD56C  add   x0, x0, #0x6a, lsl #12 ; +0x6A000
0x10AD574  ldr   x21, [slot 0x10AD628]  ; 0x16B00000
0x10AD578  add   x21, x0, x21
0x10AD588  ldrh  w1, [x19, x0]
0x10AD58C  strh  w1, [x21, x0]         ; 拷 0x202 B = 257×u16
```
- 平面偏移：w21=0 → `+0x6A000`；w21=1 → `+0x6A400`；w21=2 → `+0x6A800`（文件内 `0x10AD5C0`/`0x10AD5D8` 分支）。
- 0x16B00000 每 pipe 0x80000；`+0x6A000` 区是 3×257×u16 曲线表（◆）。
- 17³ 3D LUT 平面 `+0x8000/+0x18000/+0x20000/+0x28000` 来自 `analysis/156`（◇，本次未复算；时间盒）。

---

## 3. 写者/调用者（能定位的部分）

| 模块 | writer / caller | 证据 |
|---|---|---|
| R2Y | app 访问器函数群 file `0x109C000–0x10B2000`；实例 `0x109CB6C str w2,[x0,#0x1058]` | `disf 0x109CB50 0x109CB74` ◆ |
| RSZ | app 访问器函数群 file `0x10B3F00–0x10BA400`；实例 `0x10B3FB4 str w0,[x21,x20]` | `disf 0x10B3FB0 0x10B4000` ◆ |
| 3D LUT | app 装载器 `0x10AD588 ldrh` / `0x10AD58C strh`（写 0x16B00000 窗口） | ◆ |
| LTM | app 侧 LTM 驱动区 file `0x1078000–0x107F000` 大量引用 `0x16240000` 字面量（如 `0x10781A0` 池）；`IM_LTM_*` 日志串在 0x22568D9 等 | ◇ 未逐条确认 store |
| B2B | app 侧 CE 层 `ce_imgpipe_b2b_*`（字符串 0x20DFB88 起 80 条）；直接 MMIO store 未定位 | ◇；疑 RTOS |
| B2R | app 侧 `ce_imgpipe_b2r_*`（0x20E3390 起 51 条）；dump 访问器区 `0xE33F00–0xE3C450` | ◇ |

> 说明：套② 的单元函数本身就是 MMIO **访问器**（dump 读；部分函数同时写同名寄存器），
> 所以 `0xE14xxxx`/`0xE7xxxx`/`0xE815xx` 一带既是证据也是“能定位的读/写点”。
> 真正的业务写者（拍照/录像流程）在 RTOS 侧的可能性较大，本次未越界扫 RTOS。

---

## 4. 未找到项（不编）

1. **IPU**：app 全镜像无 `IO_IPU` / `IM_IPU` 字符串、无 `dump_IPU_*` 单元头、无候选基址字面量。
   仅见 CE 层 `ce_imgpipe_ipu_*`（0x20E96E8 起 48 条）与 `Sys_Addr_IPU_SetNocDdr` 日志。⇒ 未找到 MMIO 块（○）。
2. **MCEIS**：app 内 `MCEIS`/`MCEI` 0 命中；500 个 `iefw:dump_*` 单元头中也无编码器单元。
   `analysis/443-S5M2X_V27_字节级寄存器级全拆解.md` §5.1 的 MCEIS0-23（24×40 B，u4="MCEI"）属 **RTOS 组件描述符**，
   不能当作 app 的 MMIO 基址。⇒ 未找到（○）。
3. **B2B unit 数**：地址位移与 `B2B0CK/B2B1CK` 指向 2 实例，但未反汇编派发器 `cmp w0,#N` ⇒ ◇。
4. **LTM/B2B/B2R 的直接业务写指令**：时间盒内只做到“驱动区/CE 层定位”，未逐条确认 ⇒ ◇。

---

## 5. 复现（只读命令）

```powershell
# 固定地址反汇编（file offset 口径）
python work\chain\disf.py 0xE14DF4 0xE14E30      # B2B base 算式
python work\chain\disf.py 0xE352B4 0xE352D0      # B2R base 算式
python work\chain\disf.py 0xE76550 0xE76598      # LTM base 算式
python work\chain\disf.py 0x109CB50 0x109CB74    # R2Y pipe<<19 + RAMAEN
python work\chain\disf.py 0x10AD550 0x10AD608    # 3D LUT base + 曲线拷贝
python work\chain\disf.py 0x10B3FB0 0x10B4000    # RSZ 访问器
```

```python
# 名表①：扫 {u64 addr, u64 name_ptr}（只读）
import struct
B=open(r'work\compress_pr_app.bin','rb').read(); BASE=0x1_1CA36000
def cstr(va):
    o=va-BASE; e=B.find(b'\x00',o,o+160)
    if not(0<=o<len(B)) or e<=o+1: return None
    s=B[o:e]; return s.decode() if all(32<=c<127 for c in s) else None
for o in range(0,len(B)-16,8):
    a,np=struct.unpack_from('<QQ',B,o)
    if 0x16000000<=a<0x17000000:
        s=cstr(np)
        if s and s.startswith(('IO_','IM_')): print(hex(o),hex(a),s)
```

```text
# 名表②：单元头 + 单元函数
# 1) 扫 "dump_<UNIT> unit:" 字符串（file 0x21AA0C0 起）
# 2) 找其 VA 的 qword 引用 r → 池 [r-0x10: src, tag, header, fmt, base, suffix, prefix, ...]
# 3) 反汇编 r±0x600，找 ubfiz #S + add #imm + ldr base + add → addr = base + unit<<S + Σimm
# 4) 后缀串 "].<SUB>.<REG>.word" + 前缀 "IO_PRO.B2B["/"IO_B2R["/"IO_LTM[" 即完整寄存器名
```

---

## 6. 局限

- 本次是 15 min 时间盒收尾；B2B/B2R/LTM 的 559/176/217 条是**每 unit 命名寄存器**的恢复值，
  未逐条与 iefw 的 32/64 位宽度档格式串核对（套② 的 suffix 有 `.word`/`.dword` 区分，已保留）。
- 3D LUT 的 17³ 平面偏移未在本任务内复算（◇，引 156）。
- 写者只到“函数/区域”粒度，未做完整调用图。
- 服务模式基线（`work/realread/ISP/base/`）只有 `0x1600xxxx` 16 页，不覆盖本报告主 ISP 块；live 复核需新读。

---

## 7. 合规

- 纯静态；未连接/启动模拟器、未连接相机、未写 flash/寄存器、未上传。
- 只写 `analysis/443-data/22-main-isp/isp_blocks.csv`、`section.md`、本报告；未改 `master_rows.csv` 或其它既有文件。
- 无密钥、序列号、S9 细节；只引用本地报告结论。
