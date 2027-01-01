# round11 · APS-C 1080p59.94p 真机正对照可行性（离线）

> 2026-12-17｜子代理 `apsc60-control`｜**全程离线只读**：只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 `75a4946f2b762f0bee32fcd501fcdac0ff7e00f4ba31ab46fa84e2b69eb3b333`）、`analysis/*`、`work/round11/*`；未连相机、未 stage/apply、未写 NAND/EEPROM；**只写本文件**。
> 地址口径：**file** = `work/compress_pr_app.bin` 文件偏移；**VA** = file + `0x1_1CA36000`；**PA** = VA + `0x3_00000000`（= file + `0x4_1CA36000`；写作 `0x4_…`）。
> 证据级：**◆** 字节/指令直读或既有真机事实｜**◇** 强推断｜**○** 未闭环/待测。
> 对象：DC-S5M2X（MC8223X）V2.7。问题：APS-C 1080p59.94p（`eSM30→T0[30]=13→SDM13`）是否被真机测过？能否作为「60fps + 原生 h1v1 7-wide」阳性对照，分离「60fps 本身」vs「SDM10 是 8-wide 供体」？

---

## 0. 一页纸结论

1. **◆ 原厂静态链路（本次直读复核）**：APS-C 1080p59.94p = **`eSM30 → T0[30]=13 → SDM13`**（SDM 逻辑 id 13，物理 slot22，file `0x20C41A0`，PA `0x4_1EAFA1A0`）。59.94 录制容器里 22 条 APS-C 59.94p 行**全部** eSM30；`T1[30]=0x4000000A`（video TG 类）、`T3[30]=5994`、`T4[30]=60`；TG(13,5994) 记录 616/616/2600、linebase 190（与 SDM18 同帧周期 16.683 ms）。`T0[31..33]=13`、`T0[66..69]=13`（PIXEL 同 SDM13）。
2. **◆ SDM13 = SDM1 的 APS-C（1.46×裁切）同族：h1v1、原生 7-wide、PD 参数原生齐全。** `Hwin 4164 / Vwin 2348 / Hact 4160 / Vact 2320 / Htot 4184 / Vtot 2362 / h=1 / v=1`；`+8A=0 / +8C=1 / +8D=1 / +8E=1`；`tPdaf=(13,85,2,12,0)`；`f0c=f28=4/4`、`d1=d2=12/12`；`out1=[15,85,4,12,0,0,0]`、`out2=[13,85,4,12,0,0,0]`；`+0x7C=1`、`stride 2112`、`buf_h 2382`。与 SDM1（FULL 30p）的 h/v、`+8A..+8E`、`d1/d2`、`f0c/f28` 全同，只差几何/长度/`tPdaf.Y 85 vs 81`/`+0x7C` 等。与当前 60p 的 SDM10（361+T0+A0）是**两种形态**：SDM10 是 h1v3 6084×1138、v=3、8-wide S9 供体（`+8A=1/+8C=0`、`tPdaf=(13,235,2,4,0)`、`d1=d2=1`、area 6064/334）。
3. **◆ 当前补丁栈不会改掉 APS-C 60p 的映射。** 把现行 17 条 desc（361 A/B + T0 包 + A0 + SDM18+8E + NOP-1/2 + g3thr_100，共 276 B）套在 app 镜像上复算：套用后 **`T0[30]` 仍 = 13**、**SDM13 body 仍为 stock（sha `8dbbede9dbf6bd35…`）**；`T0[34]=1`、`T0[42]=18`、`T0[46]=10`（仅这一项是栈里唯一写 T0 表的）、`T0[63]=0xFFFF`。与 `T0[30]`/SDM13/`T1,T3,T4[30]`/`map[13]`/TG13/VdOut13 的字节区间**零交叠**（见 §3 表）。⚠ **「T0 包」是 SDM10 area 的 4×u16（f0c/out1[3]/f28/out2[3]），不是 `T0[eSM]` 映射表**，同名不同物。⇒ **切到 APS-C 60p 时 T0[30] 仍是 13**（运行期再读 `0x4_1EAD4888` 确认）。
4. **◆ 旧有无实测：从来没有可用读数。** 本机只「碰到」过两次 APS-C 1080p60：① 12-01 **148**：PTP AF Info 4,936 B 与 FULL 60p **逐字节相同**（PDAF=0、779 点全 0、SHA `0f2123b9…`），合焦 0.20–0.205 s 也无差 —— **PTP AF Info 是死字段，判不了 PD**；② 12-14 **810 §11.5**：stock APS-C 1080p59.94 + AF-C + 85mm 半按 2–3 s → **电源周期** → 服务模式读 `ctx+0x706/714/90/9c` 与 idle 无差异（`0x710/718/71c` 只变计数）→ **R4：运行态被重置，无效**。round11（12-15..17）里 APS-C 60p 只写在「可选正对照」计划里（`EXPECT.md`/`exit_probe_plan.md:122`/`ONCAMPAIGN:434`），**未执行**：无 `*apsc*` 文件、无 `exit_read_apsc60p.json`、无 eSM=30 样本；round11 的 76 个 JSON 里 `esm` 只出现 0/42/46。30p golden（12-17 15:22，v95cg，eSM34→SDM1）跑了，APS-C 没跑。⇒ **「APS-C 60p 有 PDAF」至今仍是静态 + 外部论坛实证（284/288/443）的 ◇，不是本机 ◆**。
5. **◊ 对照可做，且是当前最便宜的判别实验；但只能「部分」分离。** 若 APS-C 60p（干净栈）测出与 30p golden 同级的 main/accept/CALL/commit/lens 动作 ⇒ 可排除「60fps 本身（59.94 节拍 / TG 帧周期 / AF 循环）是充分原因」，把 FULL 60p 故障压到「FULL 60p 模式相关的输入形态」（SDM10 h1v3 8-wide 供体 + eSM46/eSM42 混合 + PD 帧 7.6–10%≈4.6–6 Hz + 几何）。**不能**只归因「8-wide」一个字段，也不能据此证明 FULL 60p 可修。
6. **若 APS-C 60p 也阴性**（必须先在「干净栈」上排除全局代码补丁/测量问题）⇒ 「60fps 本身不是问题」被证伪（或 SDM13 的 APS-C 形态也不成）；FULL 60p 的失败不能只归到 SDM10。**先查**：是否仍在全栈（NOP-1/2/g3thr_100 是**全局代码**，APS-C 同样吃）；是否 `eSM=30/T0[30]=13` 已成立；30p golden 同探针是否仍为阳性。

---

## 1. 旧有无 APS-C 60p 真机实测（旧文档 / 443 / 读数）

| 时间 | 出处 | 真机？ | 做了什么 | 读数 / 结论 | 能否当 PD 阳性证据 |
|---|---|---|---|---|---|
| 2026-12-01 20:22–20:50 | `analysis/148` §⑤⑥⑦；`work/pdaf_verify/modes/APSC_FHD60/`、`trigger/trigger_report_APSC.json`、`frames_APSC/`、`afdescr/APSC_*` | ★ 是（用户菜单切 APS-C） | PTP 只读 AF Info 4,936 B；APS-C FHD59.94 vs FULL FHD59.94 | 逐字节同 `0f2123b9…`；PDAF=0、PDAFFrame 779 点全 0、AFType=0、帧号 10513/5391 同；**唯一差异** `0x06000015`=0x1002（APS-C）；合焦 0.200–0.205 s 同（已合焦场景） | **否**：PTP 的 PD 字段是死缓存；只证明“PTP 看不到” |
| 2026-12-02 11:43 | `work/rmread/modes/APSC_FHD60/`（`work/rmread/diff_FF_vs_APSC.json`） | ★ 是（PTP） | 又一轮 PTP 快照 | 只 `0x06000015` FF 0→APS-C 2；AF Info 仍不可判 | 否 |
| 2026-12-14 17:2x | `analysis/810` §11.5（L342–366） | ★ 是（普通模式） | **stock APS-C 1080p59.94** + AF-C + 85mm，半按对焦 2–3 s → **电源周期** → 服务模式读 | `ctx+0x706` 0→0、`+0x714` 4→4、`+0x90/+0x9c` 0→0；`+0x710/718/71c` 只变计数（0x1a4→0x23b 等）；判 **R4 成立**（AF 运行态被重初始化） | 否：方法错误（必须同 boot / 录制期读） |
| 2026-12-15..17 | round11 计划：`work/positive_control/EXPECT.md`、`work/round11/exit_probe_plan.md:122`、`ONCAMPAIGN_20261216.md:434` | ✗ **未做** | 「可选 APS-C 1080p60 正对照」（同 30p 臂 `361 A/B+T0+A0`，不装 SDM18/NOP/A1；v95exit `--mode 60p`） | **无产物**：无 `*apsc*` 文件、无 `exit_read_apsc60p.json`；`work/round11/*.json` 无 eSM=30；30p golden 只在 30p 跑 | ○ 待做 |
| 外部 | `analysis/284` §7.1、`288` §②、`443:53522` | 非本机 | DPReview 论坛、小红书、EOSHD 用户实拍 | “FF 1080p >30p 丢 PDAF；APS-C crop 到 60p 仍有 PDAF” | 外部实证（◇），非仪器化 |

**读数/JSON 检索结果（◆ 负结论）**：`grep -rIl 'APS-C|APSC|eSM30|SDM13|T0\[30\]' work/round11/*.json` 只命中 `e1_pdctx_idx3.json`、`step0_ctx.json`，且都是 `r4_caveat`/对照建议的**文字**（不是测量）；`work/round11/*.json` 的 `"esm"` 字段只有 0/42/46；`pdmulti_30p_stock.txt` 有 eSM 34/46（无 30）；无 `pdmulti_apsc*`。`work/pdaf_verify/...APSC*`、`work/rmread/...APSC_FHD60` 都属 PTP 面（上表 148/rmread）。**结论：没有「APS-C 60p 在本机出过 main/CALL/PD 数据」的记录；也没有「本机 APS-C 60p 追焦正常」的仪器化行为记录。**

> 旧文对该问题的定位一致但只是计划：`30p_vs_60p.md:166`“APS-C 1080p60 正对照 … 运行期未同探针测（○）”；`pdaf_other_modes.md:198`“本轮未做该档行为复验”；`h1v3_final_scope.md:313`“与 30p/APS-C 60p 正对照的追焦行为同级”（验收条件，非结果）；`443:55403`“30p / APS-C 60p 是已知正对照（30p 仅口述；APS-C SDM13 h1v1 原生 PDAF 为外部/静态）”。

---

## 2. SDM13 静态事实（本次直读 `work/compress_pr_app.bin` 复核）

### 2.1 映射链（◆）

- **行→eSM**：容器 1（59.94 录制）里 APS-C 59.94p **8 条**（f4=12/13/14/15，key `0x0142/0x0143`、`0x0100/0x0101`、`0x010E/0x010F`、`0x011B/0x011C`）；容器 4–9 再有 14 条（f4=13/14/15，key `0x10003C/0x12003C/0x11003C` 等）。**合计 22 条，全 eSM30**（`work/apscpdaf/recmode_60p.csv` 全表重算）。⇒ 不依赖 f4/编码族：**任何 APS-C 59.94p 都是 eSM30→SDM13**（288 §2.4）。
- **eSM→表**：`T0[30]=13`（file `0x209E888`，u32）；`T1[30]=0x4000000A`（`0x209E990+4*30`=PA `0x4_1EAD4A08`）；`T3[30]=5994`（`0x20A2050+2*30`=PA `0x4_1EAD808C`）；`T4[30]=60`（`0x20A2130+2*30`=PA `0x4_1EAD816C`）。`T0[31..33]=13`；`T0[66..69]=13`（PIXEL 59.94p 也 eSM66→13）；`T0[34]=1`（FULL 30p→SDM1）；`T0[42]=18`（FULL 59.94 MOV→SDM18）；`T0[46]=7 stock / 10 补丁`（FULL 59.94 MP4/预览行→SDM7/10）。
- **TG**：TG 索引 `0x20C4870` 第 46 项 `(mode=13,fps=5994)` → 40 B 记录 `0x20BDD18`：clock 96000、HD/HD2/VD = 616/616/2600、linebase 190。帧周期 616×2600/96 MHz = 16.683 ms = **59.94 fps**（与 SDM18 的 616/616/2600 同周期）。mode 13 同时给 APS-C 4K/C4K/FHD 24–60p 用。
- **B 面**：APS-C 30p（`key 0x0102/0x0103`）也 eSM30→SDM13（传感器仍 59.94，抽半帧）；APS-C 120p 是 eSM50→SDM22（h2v2，无 PD），别混。

### 2.2 SDM13 全字段（◆ 直读，file `0x20C41A0` / PA `0x4_1EAFA1A0`，192 B，sha256 前 16 `8dbbede9dbf6bd35`）

`Hwin 4164 / Hstart 20 / Vstart 30 / Vwin 2348 / Htotal 4184 / Vtotal 2362 / h=1 / v=1 / Hact 4160 / Vact 2320 / class 12 / stride 2112 / buf_h 2382 / +0x7C=1 / +0x50=519 / +0x5C=519 / +0x62=0 / +0xBA=0`；
`+0x8A..0x8F = 00 00 01 01 01 00`（`+8A=0,+8B=0,+8C=1,+8D=1,+8E=1`）；
`tPdafPixel (+0x90..+0x98) = (13,85,2,12,0)`；
`f0c=out1[2]=4`、`f28=out2[2]=4`、`d1=out1[3]=12`、`d2=out2[3]=12`；
`out1 (+0x9E..+0xAA) = [15,85,4,12,0,0,0]`；`out2 (+0xAC..+0xB8) = [13,85,4,12,0,0,0]`（7-wide 原生、对称）；
tail 14×u16 = `[85,4,12,0,0,0,13, 85,4,12,0,0,0,0]`（与 SDM1/12/23 同族非零 tail）。

**与 SDM1（FULL 30p 正对照）及当前 SDM10（361+T0+A0）对照（三列都为本次直读/复算）**：

| 字段 | **SDM13**（APS-C 60p） | SDM1（FULL 30p） | SDM10 **当前 A**（361+T0+A0） |
|---|---:|---:|---:|
| id/slot/file | 13 / 22 / `0x20C41A0` | 1 / 1 / `0x20C31E0` | 10 / 19 / `0x20C3F60` |
| Hwin / Vwin / Hact / Vact | **4164 / 2348 / 4160 / 2320** | 6084 / 4070 / 6064 / 4040 | 6084 / **1138** / 6064 / 1136 |
| Htot / Vtot | 4184 / 2362 | 6104 / 4082 | 6104 / 1370 |
| h × v | **1 × 1** | 1 × 1 | **1 × 3** |
| class / stride / buf_h | 12 / 2112 / 2382 | 12 / 3072 / 4116 | 12 / 3072 / 1370 |
| `+0x7C` | **1** | 0 | 0 |
| `+8A/+8C/+8D/+8E` | **0/1/1/1** | 0/1/1/1 | **1/0/1/1** |
| tPdafPixel | **(13,85,2,12,0)** | (13,81,2,12,0) | **(13,235,2,4,0)**（S9） |
| f0c / f28 | 4 / 4 | 4 / 4 | 4 / 4（T0 补丁） |
| d1 / d2 | **12 / 12** | 12 / 12 | **1 / 1**（T0 补丁） |
| out1 | `[15,85,4,12,0,0,0]` | `[15,81,4,12,0,6055,3997]` | `[0,15,4,1,1,6064,334]` |
| out2 | `[13,85,4,12,0,0,0]` | `[13,81,4,12,0,6055,3997]` | `[72,0,4,1,4,1,334]` |
| `+0x50/+0x5C` | 519 / 519 | 519 / 556 | 519 / 519（361 后） |
| `+0x62` / `+0xBA` | 0 / 0 | 0 / 0 | 2 / 6064 |
| area W/H | **0/0**（`+8A=0` ⇒ 走 rectH/d1） | 6055/3997 | 6064/334（A0 人工） |
| 7-wide / 8-wide | **原生 7-wide 对称** | 原生 7-wide 对称 | **8-wide（S9 SDM24 供体）** |

**结论（◆ 静态）**：SDM13 是「S5 自己的 30p SDM1 的 APS-C 裁切同族」：`h=1` 保相位、`+0x8E=1` 过 `0x34D870`、`+0x8C=1` 开 44B PD 门、`+0x8A=0` 走 S5 原生分支、`f0c/f28=4/4`、`d1=d2=12/12`、7-wide 对称、`tPdafPixel` 原生。**它不是 SDM10 那种 8-wide / +8A=1 / +8C=0 / d1=d2=1 / area 6064/334 的 S9 折中形态**。S5 的 AF/PD_CTX 侧对 30p/APS-C 都按写死的 41×19 消费（S9 的 41×13 是不同的消费侧；APS-C 60p 的 `PD_CTX W/H` 运行值仍 ○，未直采）。

---

## 3. 361 / T0 / A0 及全栈会不会改掉 `T0[30]`（地址级，◆）

**当前 60p 全栈 = 17 desc / 276 B**（`work/dbgacm/console/console_stage.py load_descs()` 的清单；361 只取 A/B，不取 C/D）：

| 包 | file 字节区间（PA = +0x4_1CA36000） | 内容 | 是否碰 eSM30/SDM13/T0[30] |
|---|---|---|---|
| 361 A `sdm10_body` | `0x20C3F60..0x20C4020`（192 B） | SDM10 → h1v3 16:9（S9 供体） | 否，id10 |
| 361 A `map10` | `0x20BADD2`（1 B，`0x23→0x03`） | map[10] 指向 ims25 | 否，仅 index 10；`map[13]` `0x20BADD5` 未动 |
| 361 A `tg10_linebase` | `0x20BDB4C`（4 B，0x140→0xC8） | TG10 linebase | 否，TG(10,5994) 记录 |
| 361 A `vdout10` | `0x20BB438..0x20BB464`（44 B） | VdOut[10] | 否，`VdOut[13]` 是 `0x20BB4BC` |
| 361 B `t0_46` | **`0x209E8C8`（4 B，7→10）** | **T0[46]（唯一写 T0 表的）** | 否（eSM46 专属；APS-C 行无 eSM46） |
| T0 包 4×u16 | `0x20C4002/4004/4010/4012` | SDM10 area：f0c=4,out1[3]=1,f28=4,out2[3]=1 | 否（SDM10 area，**不是** T0 表） |
| A0 3×u16 | `0x20C4008/400A/4018` | SDM10 area：out1[5]=6064,out1[6]=334,out2[6]=334 | 否 |
| SDM18+0x8E | `0x20C39EE`（1 B，0→1） | SDM18 `+8E` | 否（仅 eSM42–45/SDM18） |
| NOP-1 | `0x37DCE8`（4 B code） | `0x37DCD0` commit dedup 早退 NOP | **全局代码**（所有模式，含 APS-C） |
| NOP-2 | `0x38969C`（4 B code） | `0x389670` S16 dup 门 NOP | **全局代码**（所有模式） |
| g3thr_100 | `0x37B460` / `0x37B4F4`（各 4 B code） | G3 阈值 150→100 | **全局代码**（所有模式，含 APS-C） |

**套用后复算（把 17 条 desc 套到 `work/compress_pr_app.bin` 的副本，逐条 old==stock 校验通过）**：
- `T0[30]`（`0x209E888`）= **13**，`T0[34]=1`、`T0[42]=18`、`T0[46]=10`、`T0[63]=0xFFFF`；
- SDM13 body sha 仍 `8dbbede9dbf6bd35…`（=stock）；SDM1 body 仍 `fbb62469537889c1…`；
- 与下列对象的**字节交叠 = 0**：`T0[30]`（`0x209E888..8C`）、SDM13（`0x20C41A0..0x20C4260`）、`map[13]`（`0x20BADD5`）、TG13 索引项（`0x20C4B50`）、TG13 记录（`0x20BDD18..0x20BDD40`）、`VdOut[13]`（`0x20BB4BC..0x20BB4E8`）、`T1[30]`（`0x209EA08`）、`T3[30]`（`0x20A208C`）、`T4[30]`（`0x20A216C`）。
- **T0 是静态表**：getter `0x83CCF0`、唯一基址字面量 `0x83CD10`=VA `0x1_1EAD4810`、18 个 BL 调用点都是读（609 §1.3）；**除补丁外未找到 T0 写者**；当前栈里唯一写 T0 的就是 `T0[46]`。361 的 C/D 批（t1/t3/t4/t6_63、rows_66_67、t0_63）**不在当前栈**，且它们只动 eSM63/row66-67，也不会碰 eSM30。
- ⚠ **切到 APS-C 60p：`T0[30]` 仍是 13**（静态；运行期用 `pdmulti` 读 `0x4_1EAD4888` 复核）。但若栈还装着，**NOP-1/NOP-2/g3thr_100 在 APS-C 60p 同样生效**（30p golden 是不装这三项的），这会让「全栈下的 APS-C 60p」不等于「干净正对照」——这是必须分臂的原因（§4）。

---

## 4. 若上机做 APS-C 60p 对照（不改任何补丁 / 最小分臂）

### 4.1 先决：状态要 Known、读面要同 boot

- **先 0 改动 readback**：用 `pdstream`/`pdwrite` 读回/确认当前 17 个补丁点（或至少 `T0[46]`、SDM18+8E、NOP-1/2、g3thr 两址）；数据栈在 = 30p-golden 还是 full-stack，要写进记录。**当前栈 = full-stack 时，NOP1/2/g3thr100 对 APS-C 也生效；当前栈 = 30p-golden 时，APS-C 路径等价 stock（数据补丁静态无关）**。若状态不明：拔电池冷启动 → 从 0 装起；**不要**拿上一次会话的栈默认继续。
- **读必须同 boot / 录制期**（R4 反面教材，`trial_error_ledger.md:104,327`）：不能用「AF 操作 → 电源周期 → 服务模式事后读」判 PD。今天可走 04da:2380 console `pdmulti`（录制中 50 ms 采样，重定向到相机侧文件）或 2370 的 v95cg 探针（30p golden 用这套）。

### 4.2 分臂（按性价比）

| 臂 | 配置（DRAM-only） | 相机设置 / 姿势 | 目的 |
|---|---|---|---|
| **L0**（0 改动、5–10 min、先做） | **当前栈原样，不动任何字节** | APS-C 1080p59.94p；AF-C 不半按、广域、目标动、F1.8、不预览、录 10 s | 只读 `pdmulti` 看：eSM 是否 30、T0[30] 是否 13、s78 是否出 main、state/B0/D0 是否动。若 L0 已阳性 → 60fps 立刻洗清；若阴性且当前=full-stack → 转 L1 |
| **L1（主判臂 / 干净正对照）** | 冷启动后：**361 A/B + T0 + A0**（= 30p golden 的 C30 配置）；**不装** SDM18+8E、NOP-1/2、g3thr_100；+ v95cg 探针（同 30p golden 的 16 站） | **与 30p golden 完全相同**：MOV（同编码族）→ 图像区域 APS-C → 1920×1080 **59.94p**；85mm F1.8；AF-C、广域、**不半按、不预览**；目标动（近/中/远或横移）；录 10 s，重复 ≥2；构图/灯光/目标轨迹尽量与 30p golden 同 | 「APS-C 60p = 30p golden 的 60fps 版」；数据补丁对 APS-C 路径静态无关 ⇒ 等价干净。与 `cg30_console_h1.json` 同口径对比 |
| **L2**（可选：全局代码补丁 A/B） | L1 再叠 **SDM18+8E + NOP-1 + NOP-2 + g3thr_100**（= 当前 60p 全栈） | 同 L1（APS-C 60p，同姿势） | 若 L1 阳性、L2 阴性 → 罪在全局代码补丁（尤其 g3thr_100 降 G3 门 / NOP 改变去重）⇒ 也是 FULL 60p 的候选共因 |
| **L3**（可选：2×2 最后一格） | 同 L1 | 同 L1，但录制 **APS-C 1920×1080 29.97p**（APS-C 30p 也 eSM30→SDM13，传感器仍 59.94 抽半帧） | 若 L1(60p) 阴性而 L3(30p) 阳性 → **差在 60fps 节拍**（SDM13 相同）；若 L3 也阴性 → 差在 SDM13/APS-C 形态或测量 |
| **L4**（可选） | 同 L2 | 同 L1 | 复现 60p 的 eSM30 正对照基线 **eSM/T0/SDM 直读**（30p golden 没采；这次补上） |

> 建议最小执行：**L0 → L1**；若 L1 阳性，再加 L2（判全栈是否破坏 APS-C，并回答 60p 全栈下为何失败）；L3 只在 L1 阴性或要完全分离 60fps 时做。L1 的姿势必须与 30p golden 一致（30p_golden_plan §2.1：不预览、AF-C 不半按、广域、目标动、F1.8、录 10 s）。
> 一键入口（console）：`python3 work/dbgacm/console/console_stage.py stage-30p`（30p golden 配置）/ `stage-stack`（全栈）；采样 `pdmulti 50 2200 <pa>:<b|h|w> ... > /tmp/pdmulti_apsc60.txt 2>&1`（**先重定向**，`timeout ~6s` 发送后后台跑；不要只打屏幕）。

### 4.3 读数（地址/字段/期望）

**A. 模式身份与映射（必须与结果同 report；运行期）**

| 读什么 | PA（`0x4_…`） | 期望（记录窗 `mode=2`） | 判定 |
|---|---|---|---|
| `mode` | `0x4_15C20BD0`（b） | 2（0=预览，4=过渡） | 只看 `mode==2` 样本；**预览 eSM 不算** |
| `eSM` = `cam+0x17E4` | `0x4_172BDBC4`（w） | **30** | 66=PIXEL；46/42=仍 FULL/未切；30p stock 前例 46(预览)→34(录制) ⇒ eSM 是随 mode 变的，别拿预览判 |
| `T0[30]` | `0x4_1EAD4888`（w） | **13** | 与静态一致；若 ≠13 先停，查补丁/写者 |
| （辅助）`T0[34]/[42]/[46]` | `0x4_1EAD4898 / 48B8 / 48C8` | 1 / 18 / 7 stock（30p-golden 栈 10） | 确认 patched/clean 状态 |
| `T1[30]` / `T3[30]` / `T4[30]` | `0x4_1EAD4A08` / `0x4_1EAD808C` / `0x4_1EAD816C` | `0x4000000A` / 5994 / 60 | 静态 sanity |
| SDM13 | `0x4_1EAFA1A0`：+0x24/+0x26；+0x8A..8E；+0x90..98 | `1/1`；`00 00 01 01 01 00`；`13,85,2,12,0` | 静态 sanity（不随 mode 变） |

**B. AF 链：v95cg 16 站（与 `cg30_console_h1.json` 同口径；30p golden 数值见括号）**

| 层 | 字段（v95cg） | 30p golden 参考值（n=401） | 阳/阴判据 |
|---|---|---|---|
| state 直方图 | `st_h`（state 0..8） | `[317,13,9,18,14,27,0,3,0]`（state0 317、state1–6 81、state7 3、state8 0） | 有 active（1..6）/state5；若 `state` 全 0 且 s78 全 2/6 → 像 60p cg（阴） |
| s98 直方图 | `s98_h` | `[0,0,0,281,92,28,0,0]` | 3/4/5 有分布；全 2 或全 0 → 像 60p cg |
| 结果码 | `s78_h`（=out+0x80 码） | `[129,118,0,1,25,128,0,0]` → **main 247/401=61.6%** | **main（0/1）>0**（量级 10^1%）→ 阳；main=0、2/6≈100% → 阴（60p cg：s78=2 1046/1046） |
| scan | `skip_score` / `skip_u32` / `accept` | 122,615（85.7%）/ 764（0.53%）/ **19,751（13.8%）** | **accept > 0**；60p cg accept=0、skip_u32 18.11% |
| 候选 | `pick_nn` / `pick_null` / `code5` / `n1a8` | **839** / 908 / 908 / 839 | **pick_nn>0**；60p cg pick_nn=0、pick_null=5281 |
| 调用 | `e390_n` / `call_n` / `commit_n` / `s16_n` | **475 / 313 / 264 / 687**（y1=401） | 全 >0；60p cg call=0、commit=0、s16=0 |
| 门 | `w27p / g3p / nb7c / patb / v6e / vap / vcp` | 4,090,622 / **318,719（7.79%）** / **228,123（5.58%）** / **501（0.01%）** / 304,737 / 312,723 / 305,238 | `g3p>0`、`nb7c>0`、`patb` 小（1e-4）；若 g3fail≈0 → 像 60p cg（G3 门 92.2% fail 是 stock 150 的正常形状） |
| 镜头/驱动（pdmulti 或探针） | `sB0` `0x4_15C89488`；`sD0` `0x4_15C894A8`；`s38` `0x4_15C89410`；`s70/s74` `0x4_15C89448/4C` | 30p pb30 末拍 B0=15385 / D0=15350（30p 逐拍 B0/D0 仍 ○）；60p **预览** main 拍 s70/s74 有值、录制时为哨兵（obs5） | B0/D0 随目标变、非哨兵；S+38 变；用户口述有追焦；文件 1920×1080/59.94 正常 |

**C. 可选更细（有预算再做）**：`PD_CTX[idx]+0xAEB3/+0xAEB4`（W/H；PA `0x4_15C22500 + idx*0xE2B8 + 0xAEB3/4`；静态 S5 写死 41×19，S9 为 41×13，这里直采看 APS-C 60p 实际）；`P+0x3188` 779 B 覆盖图；`cam+0x17E4`/`6F0`/`S+0x9C` 已足够判通。

**D. 直接读（console `pdmulti`，无需探针）最小列**（PA 无 `0x`；`:b`=2B、`:h`=4B、`:w`=8B，与今日文件同格式）：
```
pdmulti 50 2200 \
  000415c20bd0:b 0004172bdbc4:w 00041ead4888:w 00041ead488c:w 00041ead4898:w \
  000415c893f4:w 000415c893fc:w 000415c89448:w 000415c8944c:w 000415c89450:w \
  000415c89470:w 000415c89488:w 000415c894a8:w 000415c89410:w 000415c88fe8:w \
  000415be5ca1:b 000415c0c8d0:w 000415c209a6:h 0004172bce80:h > /tmp/pdmulti_apsc60.txt 2>&1
```
（字段：mode、eSM、T0[30]、T0[31]、T0[34]、S+1C、S+24、S+70、S+74、S+78、S+98、S+B0、S+D0、S+38、ST(state)、state_cam、ctx+6F0、rate、cam+0xAA0。`S=0x4_15C893D8`。）

### 4.4 判据（阳性 / 阴性 / 无效）

- **先过 3 门（否则结果无效）**：① 记录窗 `mode==2` 且 `eSM==30`、`T0[30]==13`；② 30p golden 同探针在同一 boot/姿势仍阳性（防止 R4 类空窗/probe 未命中；30p golden 的 `y1=401/e390=475` 量级作参照）；③ 明确记下配置（是否 full-stack）与姿势（不预览、不半按、广域、目标动、F1.8、10 s）。
- **阳性（APS-C 60p 有 PD）**：`s78` main（0/1）占比量级像 30p golden（参考 61.6%，不必相等）；`accept>0` 且 `pick_nn>0`；`e390_n/call_n/commit_n/s16_n` 全 >0；`g3p>0`、`nb7c>0`、`patb` 小；`s98` 3/4/5、`state` 有 1..6；B0/D0 随动 + 镜头真追焦（用户可见）+ 文件正常；`s78` 不应是 60p cg 的 `2/6` 全占。
- **阴性（APS-C 60p 无 PD，且配置/探针均已验证）**：与 60p cg 同形 —— `s78` 全 2/6、`main=0`、`accept=0`、`pick_nn=0`、`call/commit/s16=0`、state 0；或门大量 fail 且无下游。**先别下结论**，按 §5 的顺序排查。
- **无效**：`eSM≠30` / `T0[30]≠13`（切错模式/切到 PIXEL 66/仍 FULL）；30p golden 同探针也全 0；窗口混入 preview；只读了一次瞬时快照（eSM 上下文会变）。

---

## 5. 判读：若 APS-C 60p 有 / 没有 PDAF 各说明什么

**矩阵视角**：`FULL30p = SDM1 h1v1 7-wide 29.97 → 正常（30p golden）`；`FULL60p = SDM10 h1v3 8-wide 59.94 → 失败（目标）`；`APS-C60p = SDM13 h1v1 7-wide 59.94 → ?`；可选 `APS-C30p = SDM13 29.97 → ?`。

| 观测 | 可回答（◆/◇） | 不能回答（别越界） |
|---|---|---|
| **APS-C 60p 阳性（L1，干净栈）** | ◇ **“60fps 本身”（59.94 Hz 节拍 / TG13 616·616·2600 / AF 循环）不是 FULL 60p 失败的充分原因**；同一 app V2.7、同一 60Hz、原生 h1v1 7-wide + `+8C=1` + `+8E=1` 的 SDM13 能出 main/CALL/commit/镜头动作。结合 30p golden（SDM1 30fps 正常）⇒ 两个 h1v1 7-wide 端都正常，失败被压到 **FULL 60p 的模式相关输入形态**：SDM10 h1v3 8-wide S9 供体（+8A=1/+8C=0/d1=d2=1/area 6064/334/tPdaf 235/4）、eSM46/eSM42 混合（录制 PD 帧 7.6–10%≈4.6–6 Hz，AF 循环 176–202/s）、41×19 消费/几何。 | **不能**把原因限定为“8-wide”单个字段（SDM13 与 SDM10 同时差：h1v1↔h1v3、+8C 1↔0、d1/d2 12↔1、tPdaf 的 Y/IV0 85/12↔235/4、area 0/0↔6064/334、eSM30 单类 100%↔eSM 混合 10%…）；**不能**证明 FULL 60p 可修（无原生 FULL 16:9 60p h1v1 SDM；T0[42]→13 是 APS-C 窗口，会撞 TG/CE/显示/编码）；**不能**证明 h1v3 本身是问题（APS-C 是 v=1）；**不能**说明 `+8C`/44B 的作用（SDM13 也 +8C=1）。 |
| **APS-C 60p 阴性（L1，干净栈；且 30p golden 同探针仍阳性）** | ◇ **“60fps 本身不是问题”被证伪**：h1v1+7-wide+原生参数在 60fps 也不成（或 SDM13 的 APS-C 形态另有问题）⇒ FULL 60p 的失败**不能只归因 SDM10/8-wide**；60fps/59.94 读出节拍或其下游（state/时序/门）也要列为共因。“换回 30p 形态即可在 60p 工作”的假设失效。 | **不能**反过来证 SDM10 是对的；**不能**证明 60fps 是唯一原因（也可能是 SDM13 形态/APS-C 裁切读出的差，需 L3 APS-C 30p 区分；或测量/窗口问题）；**不能**立刻否定论坛外部实证（先查是否真切 APS-C、eSM=30、探针是否与 30p golden 同、是否 g3thr=100 全栈） |
| **L1 阳性、L2(full-stack) 阴性** | ◇ 罪在**全局代码补丁**（NOP-1/2 去重改变状态机；g3thr_100 把 G3 门 150→100，直接改变 `w16>阈值` 的通过池；见 30p_golden_plan §1.4 / g3thr_impact_audit）。这也能解释 60p 全栈 main=0 的一部分（不能全归 SDM10）。 | 需 L1 干净栈复验；不能只凭 L2 阴性否掉 FULL 60p 的 SDM10 形态候选 |
| **L1 阴性、L2 阳性** | 反常（“加了代码补丁反而好”）；多半是姿势/窗口差异或 NOP 去掉某门；要复跑确认。 | 不能当结论 |
| **L1 阳性、L3(APS-C 30p) 阴性** | 差异锁定 60fps/59.94 记录节拍本身（SDM13 在同一 59.94 传感器下 30p 抽半帧 vs 60p 全帧）——比 APS-C 60p 单独一枪更强。 | 仍不能定位到 FULL 60p 哪个字段 |

> **一句话回答用户**：今日**还没有**任何「APS-C 60p 真机阳性」记录；所以它现在**不能**当「已证的 60fps 正对照」。但它仍是**最值得补的一枪**（同 60Hz、同 app、原生 h1v1 7-wide）：若测出阳性，可把「60fps 本身」从嫌疑里划掉，把 FULL 60p 的差异压到 SDM10/eSM46 混合/几何那一组输入形态（不是单指 8-wide）；若测出阴性，则「60fps 无辜」这一前提被推翻，之前所有把 FULL 60p 归到 SDM10 形态上的推断都要降级。

---

## 6. 边界 / 未决（○）

- 本报告只读离线，**没有新增真机读数**；所有 APS-C 60p 运行期值（eSM=30、`T0[30]` 运行期、SDM13 被选中、`s78/state/CALL`、PD_CTX W/H）都还是 ○，等 §4 上机。
- **`eSM=cam+0x17E4` 不是常数**：30p stock 今天实测 预览 `46` / 录制 `34`；60p 预览 `46` / 录制 `42`（`offline_esm_rows_20261217.md` §1.8；`pdmulti_30p_stock` 里 46×1685（预览 1682 + 录制 3）/34×475/0×40；`obs5` 里 46×1856/42×311）。所以 APS-C 60p 必须按 `mode==2` 筛后读 eSM，不能拿预览的 eSM 断言；预期录制 30，但以实测为准。
- **「30p golden 正常」= 用户口述 + 探针**（30p_vs_60p §4.3 / 30p_vs_fp §1.1），不是独立仪器化行为验收；其 main 61.6% 等是当前最强基线，但不是“金标准”。
- **41×13 vs 41×19**：S5 消费写死 41×19；APS-C 60p 的运行期 PD_CTX W/H 未直采（静态预期 41×19）；S9 的 41×13 是不同消费侧，不要对号（`443_hist_crosscheck.md:88` 同名异义）。
- **“8-wide”与“4-phase 8-wide”同名异义**（旧=SDM area 8 组，新=face0/face1 各 4 phase；`30p_vs_60p`/`443_hist_crosscheck`）；本报告“8-wide”只指旧义 SDM10 area（S9 SDM24 供体）。
- **补丁/探针状态**：18:25 相机未枚举（HANDOVER 1845）；当前机身 DRAM 里是哪个栈不作假定；L0 前先读回。本次未改任何其它文件、未连相机。
- 外部实证（APS-C 60p 有 PDAF）来自论坛/用户实拍（284 §7.1），不是官方逐模式表；如 L1 干净栈阴性，先复核设置/探针，再讨论外部实证是否适用本机 V2.7。

---

## 7. 证据索引（可复核）

| 主题 | 来源 |
|---|---|
| APS-C 60p 静态映射/全字段/TG | 本次直读 `work/compress_pr_app.bin`：T0 `0x209E810`、T1 `0x209E990`、T3 `0x20A2050`、T4 `0x20A2130`、SDM13 `0x20C41A0`、TG 索引 `0x20C4870` 第 46 项（记录 `0x20BDD18`）；`work/apscpdaf/recmode_60p.csv`（22 行 APS-C 59.94 全 eSM30/13）；`analysis/288-APS-C_1080p60是否已有PDAF.md` §2–§4；`analysis/443…全拆解.md` L53520–53522、L52305–52311 |
| 旧 APS-C 60p 真机记录 | `analysis/148-FF与APSC的PDAF实测对比.md` §⑤⑥⑦（`work/pdaf_verify/modes/APSC_FHD60/`）；`analysis/810-真机PDAF定位总报告-20261214.md` §11.5 L342–366；`work/rmread/modes/APSC_FHD60/` |
| 补丁清单/地址 | `work/a12w_sdm10/build_361.json`（A 批 4 + B 批 t0_46）、`work/a12w_sdm10/build_t0.json`、`work/a0_area/build_a0_area.json`、`work/sdm18_8e/build_sdm18_8e.json`、`work/nop_37dce8/build_nop_37dce8.json`、`work/nop_dup_38969c/build_nop_dup_38969c.json`、`work/g3thr_100/build_g3thr_100.json`；`work/dbgacm/console/console_stage.py`（load_descs）；`work/round11/acceptance_static.md:178,248–277` |
| 映射/补丁影响面静态 | `work/round11/30p_vs_60p.md:166,232–235,316–317,387,408`；`h1v3_final_scope.md:102,357,366,381`；`pdaf_other_modes.md:13–23,191–230,251–258`；`chain_master_20261216.md:44,85`；`acceptance_static.md:24,252–264,549` |
| 30p golden / 60p cg 基线数值 | `work/round11/cg30_console_h1.json`（n=401：main 61.6%、accept 13.8%、e390/call/commit/s16=475/313/264/687、g3p 7.79%、patb 0.01%、nb7c 5.58%）；`work/round11/daily_20261217_console_noprobe.md:24,42–48`；`HANDOVER_20261217_1845.md:26–28`（60p cg：code2 100%、accept=0、pick_null、skip_u32 18.11%）；`30p_golden_plan.md:13,18,26–29,78,83–86` |
| eSM 上下文（预览/录制） | `work/round11/offline_esm_rows_20261217.md` §1.8、`pdmulti_30p_stock.txt`、`pdmulti_60p_obs5.txt`；`work/round11/30p_vs_fp.md:1–30`（口径/地址） |
| R4 / 旧口径纠错 | `work/round11/trial_error_ledger.md:104,327`；`work/round11/30p_vs_60p.md:14,333`；`work/round11/hist_symptom_search.md:145`；`work/positive_control/EXPECT.md` §3.2 |
