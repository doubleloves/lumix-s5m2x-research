# 04 · WF06/WF08 深挖：ISP 色链、拍照编码与文件（S5M2X V2.7）

> 任务：`task-4`（443 全面深挖 · ISP/拍照域）。对象：DC-S5M2X（MC8223X）V2.7。
> 性质：**纯离线只读**。只读本机既有工件（`work/compress_pr_app.bin`、`analysis/comps/*`、
> `analysis/443-data/*`、`work/photos/*`、`work/upd_tools/out/v*_plain/*`），**未连相机、未启动 QEMU、
> 未访问网络、未写包/镜像/NAND**；未改 `analysis/443-S5M2X_V27_交付包/`、`analysis/443-data/`、INDEX/TODO。
> 地址口径：`file` = app 内偏移；`VA = file + 0x1_1CA36000`；`PA = VA + 0x3_00000000`；
> eep：`file` = `analysis/comps/18_eep_fix.bin` 内偏移，运行期 VA `0x1_0F870000+off`。
> 证据等级：**◆** 本机字节/指令/文件直证｜**◇** 多源强推断/引用既有工件未复跑｜**○** 未闭环（写明缺哪项）。
> 产出：`rows.csv`（103 行，◆87/◇15/○1）、`relations.csv`（32 条）、`graph.json`（WF06/WF08）、
> `evidence/`（脚本+CSV+反汇编+txt，SHA256SUMS）、`qa.py`、`README.md`。
> **交叉勘误复核**见 §9；**旧包 ○ 升级台账**见 §8 与 `evidence/wf06_wf08_open_upgrades.csv`。

---

## 0. 本轮新增事实速览（可直接引用）

1. **ISP 块地址式全部独立直证**（capstone + 字面量池）：B2B `0x16200000`+unit·`0x8000`（基字面量 `0x16000000`）、B2R `0x16220000`+pipe·`0x1000`、LTM `0x16240000`+pipe·`0x2000`、R2Y `0x16300000`+pipe·`0x80000`+`0x8000`、RSZ `0x16420000`、CNR `0x16400000`（**OTF/OFL 两个 setter 各有一个 `0x16400000` 字面量槽**）、LTM 表 RAM 别名 `0x16A40000`、R2Y TDL/3D LUT `0x16B00000`。见 `evidence/addr_formula.txt`。
2. **B2B 966 全覆盖台账**：966 名表/38 子块；**静态写者 270/966（28.0%）、静态位域 147/966（15.2%）**（119 COVER，权威口径），另有 124 模拟器动态写 281 偏移/283 位段（本表标 `writer_live`）。**未覆盖清单** = `evidence/b2b_uncovered.txt`（697 条静态无写者）+ `b2b_uncovered_by_sub.csv`。
3. **R2Y 1439 的 MC/GM“实际内容”**：MCK 用 4 张 12×9 s16 静态表（PhotoStyle DB `+0x8C/+0x164/+0x23C/+0x314`），本轮直读 **68/68 表全为单位阵（0x400=1.0 Q10）** ⇒ “非平凡 MC 系数不存在于静态工件”（E118 边界成立）。GM gamma 记录 126×0xD0，直读关键记录：**rec109(V-Log) X=0,8,12,16,20,26… Y=0,42,63,81,97,117…、Xmax=16383/Ymax=771**；rec0/rec1(HLG) Ymax=1302；rec90(SDR) Ymax=1023；rec88（desc0 指向）为全零占位记录。
4. **CNR 普通套与 V-Log 套的量化差**（此前只有定性）：`k(普通)=2`、`k(V-Log)=128`（H 向系数，下发 MCCTHH=V·k/1024 ⇒ V-Log=[128,96,64,32]）；V-Log 主记录 7 条参数**逐字节相同**且阈值顶满（MCYTH=1023,768,512,256 / LCYTH=1023,480,120,60），普通套随 ISO 键变（rec0 key0: 512,384,256,128 / 400,160,40,20；rec4 key1792: 1023,768,512,256 / 600,240,60,30）。
5. **13 版 eep_fix 冻结矩阵独立复算**（13/13 文件）：CNR 两窗、SRO 7 节点、3DNR 三套、WNR 两套、YSPR **13/13 唯一哈希=1**；R2Y 表区 4 个版本哈希（V1.1 / V1.2 / V1.3–V2.1 / V2.2–V2.7），LTM 页 3 个。
6. **WF08 文件级闭环**：真机 RW2 头 `IIU\0`@0x00 + IFD0@0x18；**内嵌预览 = IFD0 `0x002E` JpgFromRaw（file 0x1800、466,711 B 完整 JPEG）**，第二个 JPEG = `0x0127` JpgFromRaw2（file 0x73800、4,191,744 B）；CameraIFD@0x6D2 count=89，与 app 写出器 `0x99AD90` 的 89 字段表 **tag/type/count 89/89 全同**。
7. **JPEG 文件级闭环**：APP1@0x02、IFD0 15 条、ExifIFD 45 条、IFD1 8 条；**MakerNote@0x5CA 29,268 B / 197 条**，账：8+197×12+数据区 26,888；47 条越界 size 合计 26,890（比数据区多 2 B，尾对齐口径 ○）；0x0021 数组 24,584 B；IFD1 缩略图 file 0x7E00、5,421 B、**160×120**。
8. **postboot1 EXIF 模板独立解析**：file 0x315DA0、0x249E B；IFD0 10 条（Make=Panasonic / Model=PHOTOfunSTUDIO / DateTime 2013:02:26，**构建期占位头**）、ExifIFD 9 条、IFD1 8 条、缩略图 0x114C=4,428 B **160×120**。
9. **旧包 ○ 升级台账**：WF06/WF08 共 308 个 ○；本轮**静态升级 149 个**（◆8/◇141），**159 个仍 ○ 并逐条写明缺哪一项**（见 §8）。
10. **新发现边界**：RW2 `0x0111/0x0117` 不是本机预览承载；app 内 `.JPG/.RW2` 扩展名 0 命中（文件命名在其它组件）；app 无 DNG 容器写出（负结论保持）；CNR 普通窗固定记录与 V-Log 窗存在 1 个半字的结构差异（见 §5.4，已标 ○）。

---

## 1. ISP 块图：base/stride/寄存器数/子块/写者/工作项选择

### 1.1 块级总表（本轮独立复核）

| 块 | base | stride / pipe·unit | 命名寄存器 | 子块（本轮复算） | 写者/选择 | 证据 |
|---|---:|---|---:|---|---|---|
| B2B | `0x16200000` | unit·`0x8000`（`ubfiz #15`+`add #0x200,lsl#12`；基槽=`0x16000000`） | **966/unit（38 子块）** | B2BTOP 18 / PG 7 / PGAINP 47 / PZSFTA 5×2 / ELF 227 / FSHD 43 / PGAIN2(R) 15×2 / FF 17×2 / LGM 105 / MTX 18 / P2M 16×4 / PWCH 21×4 / M2P 8×6 / PRCH 21×7 / AKICK 84 | RTOS 侧（app 直写仅 13 偏移 + 103 的 23 STORE/234 FIELD） | `addr_formula.txt`§B2B；`isp_b2b_ledger.csv` |
| B2R | `0x16220000` | pipe·`0x1000`（`ubfiz #12`） | **176** | AKICK `0x000`、F_B2R `0x800`、YBRAX `0xA00`、B2RMODE `0xA4C`、DINSEL `0xA48`、YBW `0xC00`、CDCUS `0xD0C`、RSZBCS `0xE00`、RSZQK0..3 `0xE20/0xE80/0xF00/0xF80` | CE 层 `ce_imgpipe_b2r_*`；dump 访问器 file `0xE33F00–0xE3C450` | `addr_formula.txt`；79-b2b-b2r |
| LTM | `0x16240000` | pipe·`0x2000`（`ubfiz #13`） | **217** | RBK 43（`0x000–0x170`）+ MAP 58（`0x400–0x6E0`）+ LTM 116（`0x800–0xBF4`） | 写者区 file `0x1078000–0x107F000`（183 条 store，逐函数见 86-ltm-curve）；表 RAM 两条 setter | `addr_formula.txt`§LTM/de-knee/knee |
| TDNR | `0x162C0000` | unit（`0x8000`） | **154** | 帧缓存 15 + 混合 48 + 其余 | app **直接 MMIO 写 0 条**；参数由 3DNR builder 生成 | E22/E80；80-ltm-tdnr |
| R2Y | `0x16300000` | pipe·`0x80000`（`ubfiz #19`）+ **`0x8000` 偏置** | **1439/pipe** | F_R2Y `0x0000–0x34C8`(1288) + AKICK `0x8000–0x8418`(80) + 控制/输出 `0x9000–0x9340`(71)；27 语义组 | 访问器区 file `0x109C000–0x10B2000`（逐寄存器 RMW） | `addr_formula.txt`§R2Y；`r2y_groups.csv` |
| CNR | `0x16400000` | 通道由函数参数（OTF_CSPR `+0x5000..0x51D4`、OFL_REG `+0x80..0xF0`） | **2124** | `IO_CNR` 2124：OTF_CSPR/OFL_CSPR 多通道 + 主控 | `IM_CNR_OTF_Ctrl_C` file `0x1052640`（34 str）、`IM_CNR_OFL_Ctrl` file `0x1051940`；两处基址槽均=`0x16400000` | `addr_formula.txt`§CNR |
| RSZ | `0x16420000` | INCH/OUTCH/CORE `0x100`；CUBIC `0x200`；CONV `0x800`；AKICK `0x1000` | **2035** | INCH 18×3 / OUTCH 20×5 / CORE 14×5 / CUBIC 67×5 / CONV 230×5 / BLEND 295 / AKICK 15×2 | 访问器区 file `0x10B3F00–0x10BA400`（`ldr/orr/str`） | `addr_formula.txt`§RSZ；`isp_subblocks.csv` |
| R2Y TDL/3D LUT RAM | `0x16B00000` | pipe·`0x80000` | —（RAM 窗口） | 曲线表 `+0x6A000/+0x6A400/+0x6A800`，每平面 `0x202` B=257×u16 | 装载器 file `0x10AD550`（`ubfiz #19`+`0x6A000`+`ldrh/strh`） | `addr_formula.txt`§3D LUT |
| LTM 表 RAM | `0x16A40000` | pipe·`0x10000`，bank·`0x400` | —（RAM 别名） | de-knee `+0x8000..0x8C00`、knee `+0x9000..0x9C00`，每表 514 B | `Set_Deknee_Table` `0x107AF00` / `Set_Knee_Table` `0x107B170`（hold LSRAMEN bit12/13） | `addr_formula.txt` |

> **工作项/pipe 选择**：pipe 数不是由 24 模式描述符决定，而由运行时 prefab/usecase 的 `1PIPE/2PIPE` 档决定，只落在 `SRO→B2B` / `SEN→TDNR` 前段；单 pipe 主链用实例 1（◇，E101/100-pipe）。
> **B2B unit 数 = 2**（B2B0/B2B1，`unit<<15`；◇：dump 函数 51 个 + 时钟日志，未见 unit 上界比较指令——本轮未找到 `cmp w?, #2` 证据，故维持 ◇）。**B2R/LTM pipe 数 = 2**（`ubfiz #12/#13` 与名册 `D_IM_B2R_PIPE01`/`D_IM_LTM_PIPE01`；◇）。

### 1.2 直证要点（可复核指令）

```
B2B  : file 0xE14B18  ubfiz x0,x19,#0xf,#0x20 ; add x0,x0,#0x200,lsl #12 ; ldr x4,[slot 0xE151B8=0x16000000]
B2B  : file 0x107EF60  (unit+0x40)<<15 → B2BTOP.SR str wzr/str w1（启动/停止，site 0x107EF7C）
B2B  : file 0x107F004  PWCH[0..3]+0x10 ← 1（loop cmp #4）
B2R  : file 0xE352B4  ubfiz x21,#0xc ; 字面量槽 0xE355A0=0x16220000
LTM  : file 0xE764E0  ubfiz pipe,#0xd ; 基字面量 0x16240000；表 RAM 槽 0x107AEF0=0x16A40000
R2Y  : file 0x109CB50 ubfiz pipe,#0x13 ; ldr slot 0x109CB78=0x16300000 ; add #0x8000 ; str #0x1058 (RAMAEN 0x16309058)
RSZ  : file 0x10B3F00 字面量槽 0x10B4010=0x16420000 ; (ch+0x10)<<8 → 0x1000+ch*0x100
CNR  : file 0x1052640 字面量槽 0x10529C0=0x16400000；file 0x1051940 槽 0x1051B28=0x16400000
3DLUT: file 0x10AD550 ubfiz pipe,#0x13 ; add #0x6A000 ; 字面量槽 0x10AD628=0x16B00000
```

---

## 2. B2B 966 寄存器：覆盖率与未覆盖清单

### 2.1 结构（84-b2b-bits，本轮复算）

966 = 38 子块（计数见 §1.1）。访问宽度：**797 个 `.word`(32-bit) + 169 个 `.dword`(64-bit)**；名字直接给出数组维度：LGMBR[49]、LGMBX/BY[25]、MTXK[4][4]、KICK_ADRS_A/B[4][6]、PWSAA/B[4]、PRSAA/B[4] 等。
**位域不可从 dump 层提取**（◆负结果）：966 个打印块统一为 `ldr w5,[x20,#off]; ldr w6,[x20,#off]; blr printf`，load 与 printf 之间 0 个 `and/ubfx/lsr/bfi`；唯一宽度语义是后缀 `.word/.dword`。

### 2.2 覆盖矩阵（静态 = 103+119；动态 = 124 模拟器写序，引用既有工件未复跑）

| 子块 | n | 静态写者 | 静态位域 | 动态写偏移(124) | 未覆盖(静态) |
|---|---:|---:|---:|---:|---:|
| ELF（WNR/ELF） | 227 | 190（83.7%） | 114 | 34 | 37 |
| LGM | 105 | 0 | 0 | 1 | 105 |
| AKICK | 84 | 1 | 0 | 10 | 83 |
| PGAINP | 47 | 33（70.2%） | 21 | 1 | 14 |
| FSHD | 43 | 2 | 2 | 22 | 41 |
| B2BTOP | 18 | 13–15 | 0 | 5 | 3–5 |
| PG | 7 | 7 | 6 | 0 | 0 |
| MTX | 18 | 0 | 0 | 1 | 18 |
| FF[0]/FF[1] | 17×2 | 0 | 0 | 0 | 34 |
| P2M[0..3] | 16×4 | 0 | 0 | 14×4 | 64 |
| PWCH[0..3] | 21×4 | 2/21×4 | 0 | 8×4 | 76 |
| M2P[0,1] | 8×2 | 0 | 0 | 0 | 16 |
| M2P2L/3L/5/6 | 8×4 | 0 | 0 | 8/8/1/1 | 32 |
| PRCH[0..6] | 21×7 | 1–2/21 | 0 | 0–6 | 138 |
| PGAIN2(R) | 15×2 | 0 | 0 | 1×2 | 30 |
| PZSFTA/D | 2×5 | 0–1 | 0–1 | 1–2 | 5 |
| **合计** | **966** | **270（28.0%）** | **147（15.2%）** | **281 偏移** | **696–697** |

> 口径说明：**静态写者 270/966、静态位域 147/966 为 119 COVER 权威数字**；本表 `isp_regcov_b2b.csv` 由 103（23 STORE + 234 FIELD unique offset）+ 119 APP 显式 40 偏移 + 124 动态 281 偏移重建，故逐子块会 ±1–2 差异（例 B2BTOP 15 vs 13），差异已注明。**未覆盖清单**：`evidence/b2b_uncovered.txt`（697 行，逐寄存器）+ `b2b_uncovered_by_sub.csv`。
> `writer_live`（124）是模拟器 TCG 插件抓到的写序（只初始化 unit0/unit4），**不是静态直证**，本表按 ◇ 引用。

### 2.3 未覆盖面（本域结论）

- **LGM 105 / AKICK 84 / MTX 18 / FF 34 / P2M 64 / M2P 16 / PRCH 138 / PGAIN2 30** 静态面基本无写者：这些寄存器要么由 RTOS ISP 固件在运行期整块写、要么是只读状态/调试寄存器，**静态只剩“名字+宽度”**（○）。
- **可读性**：966 全部是固件自己的 dump 打印列表 ⇒ **名字≠语义**；位号/位宽无本层来源（需 RTOS 头/live trace/手册）。
- **已定位写者样例**（供 relations）：`B2BTOP.SR`←file 0x107EF7C；`PWCH[0..3]+0x10`←file 0x107F004（loop cmp#4）；`PRCH[0..6]+0x04`←file 0x107F080（loop cmp#7，常量 3）；`PWCH[0..3]+0x20`←file 0x1083534..54C。

---

## 3. R2Y 1439：27 组、MC/GM 系数表实际内容

### 3.1 27 组（`r2y_groups.csv`，本轮从 64-r2y-regs/regs.csv 复算）

| 组 | n | 写者(file) | 组 | n | 写者(file) |
|---|---:|---|---|---:|---|
| TOP | 6 | — | EG-HW | 22 | 0x10A8E9C |
| WB | 10 | 0xE892D0 | EG-MW | 22 | 0x10A97E0 |
| CC0 | 16 | 0x827D60 | EG-LW | 22 | 0x10AA010 |
| TDL | 4 | 0x10A0680 | EG-DT | 5 | 0x10AA3B0 |
| **MC** | **626** | — | EG-OCD | 8 | — |
| WGT | 8 | 0x827D60 | EG-CMP | 14 | 0x10AA4A0 |
| TC | 20 | 0x827D60 | EG-CRV | 33 | 0x10AA710/870 |
| CC1 | 9 | 0x827D60 | SKG | 5 | — |
| **GM** | **381** | 0x81D6F0 | SLPF | 25 | 0x10AF8D0 |
| CC2 | 9 | 0x10A8440 | CLPF | 11 | 0x10AAB80 |
| YC | 6 | 0x827D60 | CSY | 14 | — |
| DRC | 3 | 0x49A2E0 | AKICK | 80 | — |
| NR | 7 | 0x10A8890 | OUT | 71 | 仅 RAMAEN 0x109CB6C |
| EG-SM | 2 | 0x10A8A00 | | | |

有具体写者的 631/1439（43.8%）；**MC 626 + GM 381 = 70% 是系数 bank/gamma 表**，拉高组级覆盖率。

### 3.2 MC（626 = 26 header + 600 MCK；600 = 24 bank × 25 reg = 600 个 32-bit，实为 1080 u16 = 120 个 3×3）

- 地址：`0x16301080 + idx*0x600 + L*0x80 + s*0x14 + c*4`（24 bank = 12 字母 A–L × 2 idx）（E66）。
- 生成：`file 0x823DF0`（VA `0x1_1D259DF0`）**Q31 双路插值** `v=(T1·w7 + T2·w5 + 0x40000000)>>31`，表指针 `T1@+0x8C/T2@+0x164/T3@+0x23C/T4@+0x314`（相对风格块 `0x1D13800+pattern*0x424`）；同值复制 5 份（5 子组）。
- **实际内容**（本轮直读 `evidence/mc_tables_identity.csv`）：17 style × 4 表 = 68 张 12×9 s16，**68/68 全为单位阵**（对角 `0x400`，其余 0）⇒ 生成的 MCK 恒单位阵。**非平凡系数在静态/eep 中不存在**（E118 边界）；运行期 120 矩阵在 DRAM 槽（未读，○）。

### 3.3 GM（381 = 375 曲线 + 6 控制）

- 结构：5 族（GMAL/GMR/GMG/GMB/GMYB）×3 数组（X/Y/R）×25 reg；**25 reg = 49 个 16-bit 节点两两打包**（`reg[i]=knot[2i]|knot[2i+1]<<16`，最后一槽高半字填充）；GMAL 为全通道写别名，GMR/GMG/GMB 无固件写者（硬件分发副本）；GMYB 仅 GMCTL bit12=1 独立，**V2.7 eep+0x144AC=0x20 ⇒ bit12=0 ⇒ GMYB 写者为死代码**（◇/E75）。
- **实际曲线内容**（本轮直读 `evidence/gm_records.csv`）：126 条记录 ×0xD0 = 12 B 头 + X[49]u16@+0x0C + Y[49]u16@+0x6E。抽读：

| rec | 用途 | X[0..12] | Y[0..12] | Xmax/Ymax |
|---:|---|---|---|---|
| 109 | V-Log（desc26→rec109） | 0,8,12,16,20,26,32,40,48,56,64,72,80 | 0,42,63,81,97,117,134,152,168,182,195,206,216 | 16383/**771** |
| 0/1 | HLG（desc45→rec0/1，逐字节相同） | 0,32,64,96,128,160,192,224,256,320,384,448,512 | 0,29,57,79,101,117,133,149,165,190,215,235,255 | 16383/**1302** |
| 90 | SDR（普通族） | 0,32,64,96,128,160,192,224,256,320,384,448,512 | 0,18,35,52,69,86,102,118,134,164,194,221,247 | 16383/1023 |
| 88 | desc0 指向 | 全 0（前 13 节点） | 全 0 | 16383/1023（**占位/特殊记录**，○） |
| 26 | 16→16 bit（desc90.p4） | 0,16,48,64,80,96,112,128,144,176,208,240,272 | 0,392,1168,1512,1864,2208,2536,2856,3168,3768,4344,4888,5408 | 65535/57787 |
| 描述符表 | file 0x1D0B618，95×0x48 | desc0=[88]、desc9=[98,97,104,103]、desc26=[109]、desc45=[1,0]、desc90=[26,26] | — | 复核 66 §4.1 ✓ |

- 18 项风格索引表 `file 0x1D0B5D0` = `[9,9,9,18,10,16,18,11,12,13,13,18,18,14,15,16,18,18]`（18=invalid；本轮直读）。

### 3.4 R2Y eep 增益表区（49 张表实际值抽样，`r2y_eep_tables.csv`）

| 组 | 表 | 键 | 节点字段 | V1/V2 | 值块（11×u16） |
|---|---|---|---|---|---|
| A | A0 @0x12F40 | 768 | 16 16 16 16 16 | 14/32 | 255 128 128 128 128 128 128 384 640 768 1023 |
| A | A1 @0x12F62 | 1536 | 同 | 8/20 | 255 128 128 128 128 128 128 384 640 768 1023 |
| A | A2 @0x12F84 | 2048 | 同 | 7/18 | 255 80 64 128 128 128 128 384 640 768 1023 |
| A | A3 @0x12FA6 | 2304 | 同 | 6/14 | 255 48 16 128 128 128 128 512 640 768 1023 |
| A | A4 @0x12FC8 | 2816 | 同 | 4/10 | 255 0 0 128 128 128 128 512 640 768 1023 |
| B/C | B0/C0 @0x14660 | 0 | 3 3 3 3 3 192/400/776 | — | 255 0 128 128 128 128 128 32 192 255 255 |

> 结论：49 表 = A5 + B7 + C7 + G2–G7(30)（E59），**是 R2Y 的 EG/NR/CLPF 增益形状表，不是色彩矩阵**；轴=ISO 增益键 `ctx+0x1FA`。B/C 共用键记录、值块交错（0x149C0 / 0x149D6）。

---

## 4. 色彩表：PhotoStyle DB / CC0 / CC2 / RCG

- **PhotoStyle DB** `0x1D13800`：20×`0x424`；本轮逐字节 diff：与 style0 不同的只有 **49 B**（`0x02–0x31` 共 38 B + `0x400–0x42A` 共 11 B），其余 1011 B 全同 ⇒ **E42 复核成立**。
- **CC0**：12 个有效 s16 在 `+0x02/+0x14/+0x26/+0x2C` 各 3 个（A/B/offset 混合布局；见 `photostyle_cc.csv` 逐 style 值），style0 例：`-22 -40 -8 / 0 0 0 / 0 -2 40 / 0 0 0`；E17/E18 的“24×s16→12×s16、CCyc=77/150/29”未在本轮复算 CCyc 写入点（引 E17/E18）。
- **CC2**：`+0x400` 与 `+0x412` 各 9×s16（两处逐值相同=固件双写）；**V-Log style7 = `540 -39 11 / -20 591 -59 / 32 -306 786`**（与 09p PAT-0044 完全一致，本轮直读）；**style15 与 style7 的 CC0/CC2 逐值相同** ⇒ VLOG/VLOGL 色彩参数同一套（新事实）。
- **RCG**：真表 `file 0x1E8F8A0`（16×u32，sha256 前 8=`e7b658fb`，与 E107 跨机型同值吻合）；引用点 `file 0x805B40`：`adrp/ldr` 槽 `0x806088` 取表 → `mov x2,#0x40` → `memcpy` 到 `ctx+0x17E`；同函数前一段从槽 `0x806080` 拷 16 B 到 `ctx+0x1CE`。旧地址 `0x1E2F8A0` 的内容是小整数数组（1310,1328,…）**不是 RCG**（E16 复核成立）。

---

## 5. CNR / 3DNR / WNR / YSPR 参数套（V-Log 四处换套）

### 5.1 参数区布局（eep_fix stock V2.7，sha256 `43a58802…`）

```
0xC800–0xD800  CNR 普通 4KB   （主表 994B + 9×模式表 2772B + 固定 104B + k + 9×开关 198B + 填充）
0xD800–0xE800  CNR V-Log 4KB （同形）
0xE800–0xEB40  SRO 7 节点表
0xEB40–0xFD60  3DNR 普通套（FMDEN@0xFB1C=1）
0xFD60–0x10D20 3DNR V-Log 套（FMDEN@0x10B0C=1）
0x10D20–0x11CE2 3DNR 第三套=HLG 族（FMDEN@0x11ACC=1）
0x11CE2–0x125A2 WNR/ELF 10 张表（读者 0x1_1D2474F0）
0x127A0/0x1282C  WNR V-Log 键/因子
0x12BA0–0x12C40 YSPR（V2.7 全关：0x12C02=0、0x12C1E=0）
0x12C40–0x14B94 R2Y 49 表
0x17B00–0x17E00 LTM 曲线节点/常数页
```

**13 版冻结（本轮 13 份 eep_fix 哈希矩阵）**：CNR 两窗、SRO、3DNR 三套、WNR 两块、YSPR **13/13 唯一哈希=1**；唯二变动：R2Y 表区（4 哈希：V1.1 / V1.2 / V1.3–V2.1 / V2.2–V2.7）、LTM 页（3 哈希：V1.1–1.2 / V1.3–2.1 / V2.2–2.5，V2.6–2.7 另值）。

### 5.2 CNR 两套的量化差（本轮直读）

| 项 | 普通窗 0xC800 | V-Log 窗 0xD800 |
|---|---|---|
| 主表 7 条记录 | 参数随 ISO 键变：key0 → MCYTH `512 384 256 128`/LCYTH `400 160 40 20`；key1792(ISO12800) → `1023 768 512 256`/`600 240 60 30` | **7 条参数逐字节相同**：MCYTH `1023 768 512 256`、LCYTH `1023 480 120 60`（顶满 10-bit 量程） |
| H 系数 k（eep+0xD71E / 0xE71E） | **2**（H≈V/512，几乎无 H 向各向异性） | **128**（H=V/8；下发 MCCTHH=[128 96 64 32]、LCCTHH=[128 60 15 8]） |
| 固定记录 52 halfword | 边缘节点 `64 256 320 384 640`、前导 5 个 1 | 边缘节点 `463 575 687 799 911`、前导 4 个 1（结构差异 1 半字，见 §5.4） |
| 开关记录 9×11 | 全部 `1,1,1,1,1,1,0,0,0,10,2`（含 LCEN=1） | 同 |
| 模式表 t3/t5（V-Log） | — | 只压色度阈值 `102 76 51 25` / `102 48 12 6`，亮度阈值不变 |

⇒ **“V-Log 降噪重”的量化根因**：CNR 阈值从随 ISO 斜坡直接顶满 + H 向各向异性 ×64（k=2→128）⇒ 色度边缘保持失效、退化为强低通；而 3DNR FMDEN 三套均 1、WNR 在 V-Log 有独立键集。

### 5.3 3DNR 三套选择（◆/◇）

- 选择：`ctx[9]`=V-Log flag → `0xFD60` 套；`ctx[0xA]`=HLG 族 flag → `0x10D20` 套；都 0 → `0xEB40` 普通套；`ctx[0xA74]` 选套内 0–9 表；`ctx[0x1FA]`=ISO 增益键插值（E52/54-dnr-trigger）。
- HLG 族判据 = style 位掩码 `0x4_0208_1000` 置位集 {12,19,25,34}（E52，◇）。

### 5.4 已知边界（不掩盖）

1. **CNR 普通窗 fixed 记录与 V-Log 存在 1 halfword 结构差异**：普通窗从 `0xD6B6` 读出 `[1×5,200,300,500,600,1000,…]`，VLog 窗从 `0xE6B6` 读出 `[1×4,200,…]`；两者均 52 halfword、k/开关/填充位置按分区表对齐。可能是普通窗 fixed 记录多 1 个前导使能字段（○，未证）；引用固定记录字段值时应注明窗口。
2. **CNR 固定记录 → `0x164071xx` 的逐字段 setter 映射**仍缺（E76/E82 只到 OTF/OFL 寄存器组与 34 个 str 的 x1=R+0xEC 契约）。
3. **3DNR 常量记录数（10 vs 11）与 FDWEIGHT/MVDET/BLDOF 逐字段语义**仍 ○（名来自外部 pq_3dnr）。
4. **WNR 域归属**（RAW/ELF vs YUV）与 `dest+0x768` 消费者仍 ○；V-Log 键集仅值级直读。
5. **YSPR 全关**已直读使能=0，但“全关是否等于不写”未证（即寄存器仍可能被写 0）。

---

## 6. LTM 曲线 RAM 与 7/4 节点

- **257×u16 表装在哪**：CPU 直写“表 RAM”MMIO 别名窗口 `0x16A40000`（= `0x16240000+0x800000`）：de-knee `+0x8000..0x8C00`（4 bank 槽 ×0x400，每表 514 B）、knee `+0x9000..0x9C00`；`pipe*0x10000`。
  - `Set_Deknee_Table` file `0x107AF00`：`ldr [x4,#0x804]`→`orr #0x1000`→`strh`/`memcpy` 514 B→恢复 LSRAMEN；
  - `Set_Knee_Table` file `0x107B170`：同上但 `orr #0x2000`、目标 `+0x9000+bank*0x400`。**本轮反汇编复核（◆）**。
- **7/4 节点实际值**（eep 本轮直读）：`0x17D22={0,178,203,228}(+76,25,3)`、`0x17D30={0,64,192,306,592,788,910}`（三份副本 0x17D30/0x17D4C/0x17D68 同值）；`0x17D76=162`、`0x17D78=102`、`0x17D7A=4096`（12-bit 满量程；app 唯一 eep 常量 xref `0x805B14`）。
- **边界**：eep 7/4 节点 → BLD(12 knot)/CG(8 knot) 的重采样函数在 app/RTOS/postboot **0 命中**（E87/E103，本轮未推翻）⇒ 落点 ○。BLD/CG 每寄存器打包 2×13-bit，knot 数 12/8 与 7/4 不等，必须插值。

---

## 7. WF08 拍照链：快门→RAW/JPEG/RW2/EXIF

### 7.1 端到端（任务/函数级）

```
快门键 KEY(0x1_1D535D60, pri44) → AE/AF 锁定 → 镜头光圈 → 机械快门
 → SEN 24.5MP 读出（SEN_M 0x1_1D4C9C20 pri23 / SEN_TOP 0x1_1D4C9E70 pri12）
 → SRO0M(0x1_1D4DF4F0) → B2B0M(0x1_1D42D050) → B2R0M(0x1_1D4385D0) → R2Y0M(0x1_1D4A78B0)
 → CNOFLM0(0x1_1D442280) → IPUM0(0x1_1D46E8E0) → RSZMAIN(0x1_1D4B6B00)
 → JPEG(0x1_1D4ECAE0 pri13) / RAW worker（raw_compress=0→RCM/pana8；4→prefab 0x18 DNG 休眠）
 → EXIF/镜头/温度（模板/写出器/197 MakerNote） → compress_pr 组文件 → IPCU → Linux dfs → sdd.ko → SD exFAT
```
> 任务地址引自 `443-data/05-media §1`（旧包转引，本轮未复验任务体，◇）。

### 7.2 真实 RW2 文件结构（P1074777.RW2，33,309,184 B，本轮独立解析）

| file 偏移 | 结构 | 内容/值 |
|---:|---|---|
| 0x00 | RW2 文件头 | `49 49 55 00 18 00 00 00` = `IIU\0` + IFD0 offset **0x18** |
| 0x18 | IFD0 | count=**59**；entry46 tag `0x0064` → 私有 sub-IFD `0x684` |
| 0x684 | 私有 sub-IFD | count=6：`0x0038 / 0x0120 / 0x0121 / 0x0122 / 0x0124 / 0x0125` |
| 0x6D2 | CameraIFD | TIFF 块 0x800 B；count=**89**；5 个越界数据指针 0x712/0x722/0x72A/0x732/0x73A |
| 0x1800 | **IFD0 0x002E JpgFromRaw** | **466,711 B 完整 JPEG**（`FFD8FFE1…FFD9`） |
| 0x73800 | **IFD0 0x0127 JpgFromRaw2** | **4,191,744 B JPEG**（`FFD8FFDB…`） |
| — | 0x0111/0x0117 | 本机 IFD0 **无** 0x0111/0x0117 条目（有 0x0118 type=4 count=1）；预览由 0x002E/0x0127 承载 |

> 这 **闭环了旧包“RW2 内嵌预览偏移字段未定”**：本机 = JpgFromRaw/JpgFromRaw2；但**固件写这两个 tag 的代码仍未定位**（app/rtos 无 JpegFromRaw 串）。

### 7.3 真实 JPEG 文件结构（P1074903.JPG，9,776,640 B）

| 结构 | 位置/值 |
|---|---|
| APP1 Exif | file 0x02，`Exif\0\0` → TIFF `II*\0` @0x0C |
| IFD0 | 15 条（Make=Panasonic、Model=DC-S5M2X、Software=`Ver.2.7  `、DateTime=2026:12:06 13:27:35） |
| ExifIFD | 45 条（0x829A=10/600 1/60s、0x829D=36/10 F3.6、0x8827 ISO400、0xA002/3=6000×4000、0x927C MakerNote） |
| MakerNote | **file 0x5CA、29,268 B**；头 `Panasonic\0`；IFD@+12、**197 条** 12 B |
| MakerNote 账 | 8 B 头 + 197×12 = 2,372 B；数据区 = 29,268−2,380 = **26,888 B**；47 条越界条目 size 合计 26,890 B、覆盖 26,890 唯一字节 ⇒ 比数据区多 2 B（尾对齐/计数口径差，○ 未定） |
| MakerNote 0x0021 | type=7 count=**24,584**：12292 个 u16，非零 6815，范围 [0,65535]（AF 私有数组候选，结构未解 ○） |
| IFD1 缩略图 | `0x0201`/`0x0202` → **file 0x7E00、5,421 B、SOF0 160×120** |

### 7.4 CameraIFD 89（真机 RW2 × app 写出器）

- 89/89 三项全等：**tag 89/89、type 89/89、count 89/89**（本轮用 `09n-exif/evidence/meta_writer_fields.csv` 与 RW2 实体独立核对）。
- 私有类型码：`0x101`=1 B、`0x102`=4 B（app helper `0x11D3CF580`）。
- 语义：19 个 ExifTool 有名 tag + 28 个语义候选 = **47/89 可定性**，41 个仍无名（○，缺外部表/多机型样本/运行期记录）。
- 关键值：0x1001 MultishotOn=0、0x1100 FocusStepNear=246、0x1101 FocusStepCount=78、0x1105 ZoomPosition=246、0x1200 LensAttached=1、0x1203 25 mm、0x1301 f/3.95、0x1303 ISO≈2400、0x1300/0x3505=1650（同值）、0x1411=0x2009=8×2048、0x1512=(6,6,6,5)、0x1513=(147,−224,−2034,−3882)、0x1514=(283,1340,4635,7737)。

### 7.5 EXIF 模板（postboot1，本轮独立解析）

| 项 | 值 |
|---|---|
| 模板 | file `0x315DA0`，长 `0x249E`=9,374 B；`FFD8 FFE1 1350 Exif\0\0 II*\0` |
| IFD0 | 10 条：Make=`Panasonic`、Model=`PHOTOfunSTUDIO`、Software=`2.01L013`、DateTime=`2013:02:26 11:41:15`、ExifIFD 0x8769→0xCE |
| ExifIFD | 9 条：ExifVersion 0210、DateTimeOriginal/Digitized、ComponentsConfig、Flashpix 0100、ColorSpace sRGB、PixelX/Y=160/120、Interop 0xA005→0x168 |
| IFD1 | 8 条：Compression=6、0x0201=0x1FC、0x0202=0x114C |
| 缩略图 | file `0x315FA8`、`0x114C`=4,428 B、**SOF0 160×120**（与 A002/A003 自洽） |
| getter | file `0x8A670` `adrp/ldr/ret`，literal `0x8A680=0x1_1F0CBDA0` → VA `0x1_1EE40670` |

> 模板是**构建期占位头**（2013 年日期 + PHOTOfunSTUDIO）；真机 JPEG Model=`DC-S5M2X`/Software=`Ver.2.7  ` ⇒ 产品路径必做动态改写；**标准 still JPEG 的 IFD0 动态填充函数仍未单点确认（○）**，`makeJpegHeader` 只是 RTTI 名（审计降级成立）。

### 7.6 DNG 负结果（保持）

- app 内 `DNGVersion/OpcodeList/DefaultCrop/ColorMatrix/AsShotNeutral/Adobe` 全 **0 命中**；无 DNG 容器写出；仅 `raw_compress==4 → prefab 0x18` 休眠分支（file `0xD81174`：`cmp w0,#4; csel w0,w0,#0x18,#0x19`）。S5M2X 实际输出 RW2。

### 7.7 边界/未闭环（WF08）

1. 标准 still JPEG 的 IFD0 动态写者未定位（模板/解析器已定；候选 postboot3 makeJpegHeader 已排除为 RTTI 名）。
2. 89/197 的 tag 语义：41 个 CameraIFD tag 无名；MakerNote 0x0021 24,584 B 结构未解。
3. RW2 内嵌预览 tag 的**写出代码**未定位（文件级已闭环）。
4. still 文件命名：app 内 `.JPG/.RW2` 0 命中，DCIM 模板仅用于调试日志 ⇒ 命名在其它组件/运行期（○）。
5. JPEG 缩略图链路（同路 YC→RSZ→CE_JPEG_Encode→IFD1）为 ◇（05-media 9.3 §⑥），本轮只证文件侧。

---

## 8. 旧包 WF06/WF08 ○ 升级台账（308 条逐条）

产物：`evidence/wf06_wf08_open_upgrades.csv`（308 行，列：rid/workflow/stage/old_meaning/new_confidence/new_conclusion/evidence/still_missing/source）。

| 类别 | 条数 | 处理 |
|---|---:|---|
| 升级 ◆ | 8 | 本轮直证（RW2 头/预览、EXIF 模板、RCG 真表、CNR base、89/89 对齐、DNG 负结论等） |
| 升级 ◇ | 141 | 443-data 深挖工件/既有工件能闭环，但缺一项直证（逐条写在 `still_missing`） |
| 仍 ○ | 159 | 逐条保留原缺口并在 `still_missing` 写明（不拿“命名”充“语义”） |

主要升级组：
- **R2Y 寄存器语义 63 条**：按 `64-r2y-regs/regs.csv` 逐地址对到 27 组与写者（◇；无写者的组保持 ○）。
- **B2B 位域 RTOS 38 条（BM2-*）**：用 119 COVER 逐子块写者/位域数替换“无来源”表述（◇；位号仍缺）。
- **B2B 966 9 条（B2BIT-*）**：LGM 几何、MTX 维度、FSHD 两段、FF 候选等按 84 结论升级；FF 算法/MTX 定点/P2M 地址/通道映射/PGAIN2R/PZOFST 保持 ○（缺项明确）。
- **V-Log 端到端**：链序、CNR base/setter、VLOG/VLOGL 同参数、CNR fixed 值等升级；模式名/实拍终端/7→12 公式等保持 ○。
- **WF08**：EXIF 模板（◆）、RW2 文件级头/预览 tag（◆）、89/89 对齐（◆）、DNG 负结论（◆）、47/89 语义覆盖（◇）；IFD0 动态写者/APPn 拼装/41 tag 语义保持 ○.

---

## 9. 与 443 旧勘误交叉复核（E16/E17/E18/E42/E51/E58/E65/E66/E67/E69/E76/E82/E83/E87）

| 勘误 | 旧包结论 | 本轮复核 | 结果 |
|---|---|---|---|
| E16 RCG 地址 | `0x1E2F8A0`→`0x1E8F8A0` | 直读两处内容；`0x1E8F8A0` sha 前 8=`e7b658fb`；引用点 file 0x805B40 memcpy 0x40 → ctx+0x17E；`0x1E2F8A0` 为小整数数组 | **维持**（◆） |
| E17 CC0 结构 | 24×s16→12×s16 | 本轮直读 PhotoStyle DB +0x00..0x40 与 12 个有效 s16（A/B/offset 布局），未复算 CCyc 写入点 | **维持（◇，CCyc 引 E17/E18）** |
| E18 CC0 里的 77/150/29 | 是 R2Y +0x24 硬编码 BT.601 | 本轮未推翻；CC0 寄存器组 16 条/写者 0x827D60 已复核 | **维持（未复算）** |
| E42 PhotoStyle DB | 只有 49 B 随 style 变 | 逐字节 diff：49 位置（0x02–0x31 + 0x400–0x42A），其余 1011 B 全同 | **成立（◆）** |
| E51 EG/DRC/NR 来源 | eep R2Y 增益区 + 描述符表；轴=ISO | 49 表实际值直读（A/B/C 抽样），轴=增益键 | **成立（◆/◇）** |
| E58 R2Y 覆盖 | 27 组；MC+GM=70%；有写者 43.8% | 本轮复算 27 组、MC 626、GM 381、writer 631/1439=43.8% | **成立（◆）** |
| E65 V-Log 链 | 非独立链；四处换套；CNR 主因 | 本轮直读：CNR k=2/128、VLog 主记录平表、FMDEN 三套=1、WNR keys、style7=style15 | **成立并量化（◆）** |
| E66 MC 626 结构 | 26+600；24 bank=12×2；地址式 | 本轮复算 626 结构、MC 静态表 68/68 单位阵 | **成立（◆）** |
| E67 GM 381 结构 | 5 族×3 数组×25 reg=49 节点 | 本轮直读 gamma 记录 49+49 u16、关键 rec 值 | **成立（◆）** |
| E69 ISP 链序 | 唯一链序（LTM 前/R2Y 前 CNR 后） | 未发现反证；graph.json 按此建图 | **维持（◇）** |
| E76 CNR setter | setter 存在（OTF/OFL） | 本轮反汇编两函数+基址槽 `0x16400000` 直证 | **成立（◆）** |
| E82 CNR 字段映射 | ctx[9] 只选数值；OTF/OFL 由工作项选 | setter 存在且写同一 R 布局，与 E82 一致（未逐字段复算 34 str） | **维持（◇）** |
| E83 R2Y wrapper 写集 | 0x827D60 自身 0 MMIO，13 setter | 27 组写者表与 13 setter 一致（CC0/TC/CC1/WGT/YC 等） | **维持（◇）** |
| E87 LTM 曲线 | 257 表直写 0x16A40000；7/4 节点 0 xref | 本轮反汇编两条 setter + eep 节点值直读；转换函数仍 0 命中 | **成立（◆/○）** |

---

## 10. 未决清单（本域，均给“还缺什么”）

1. **B2B 696–697 个寄存器无静态写者**（LGM/AKICK/MTX/FF/P2M/M2P/PRCH/PGAIN2 为主）：缺 RTOS ISP 固件写序或 live trace。
2. **B2B/LTM/CNR 位域**：本层无 mask/位名来源，需 RTOS 头文件/手册/live。
3. **IPU DCE 写序列**：app 只提交 DDR 描述符；IPU MMIO 属 RTOS/IEFW（E50/IPUO-* 升级为 ◇）。
4. **CNR 固定记录→寄存器逐字段**、3DNR 常量记录数 10/11、WNR 域归属与 dest+0x768 消费者。
5. **LTM 7/4 节点重采样函数**、BLD/CG 12/8 knot 的 eep 来源。
6. **MC 120 矩阵运行期实际值**（DRAM 槽未读）、MC 系数的 Q 格式。
7. **WF08**：标准 JPEG IFD0 动态写者；41 个 CameraIFD tag 语义；MakerNote 0x0021 结构；RW2 预览 tag 写出代码；still 文件命名；JPEG 缩略图链路（◇）。
8. **旧包 159 个 ○**：逐条缺项见 `wf06_wf08_open_upgrades.csv:still_missing`。

---

## 11. 复现（全部纯离线）

```bash
cd <workspace>
python3 analysis/443-deep-data/04-isp/evidence/ev_isp_blocks.py   # 块表/B2B 台账/R2Y 分组
python3 analysis/443-deep-data/04-isp/evidence/ev_addr_formula.py # capstone 反汇编+字面量
python3 analysis/443-deep-data/04-isp/evidence/ev_color_tables.py # PhotoStyle/CC0/CC2/MC/GM/RCG
python3 analysis/443-deep-data/04-isp/evidence/ev_eep_nr.py       # CNR/3DNR/WNR/YSPR/R2Y/LTM + 13 版
python3 analysis/443-deep-data/04-isp/evidence/ev_photo_files.py  # JPEG/RW2/模板 解析与核对
python3 analysis/443-deep-data/04-isp/evidence/ev_open_upgrade.py # 旧包 ○ 升级台账
python3 analysis/443-deep-data/04-isp/gen_deliverables.py         # rows/relations/graph/SHA256
python3 analysis/443-deep-data/04-isp/qa.py                       # QA
```

输入只读：`work/compress_pr_app.bin`（36,160,000 B，sha256 前 16=`75a4946f2b762f0b`）、
`analysis/comps/18_eep_fix.bin`（131,072 B，`43a58802a3a37536`）、`work/upd_tools/out/v*_plain/*_eep_fix.bin`（13 版）、
`analysis/comps/07_postboot1_r.bin`（6,553,600 B，`00953d2d0f172890`）、`work/photos/P1074777.RW2`、`work/photos/P1074903.JPG`、
`analysis/443-data/{25-isp-registers,64-r2y-regs,84-b2b-bits,103-b2b-masks,119-b2b-mask2,124-b2b-live-masks,92-cif-tags,09n-exif}/*`。

## 12. 合规

未连相机/QEMU/网络；未写 NAND/任何包/镜像；未改 443 交付包与 443-data；无密钥/序列号/公网 IP/口令。
