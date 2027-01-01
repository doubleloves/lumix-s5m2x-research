# round11 · M2 专案：末级 `strip_info_w`（siw0=3072/3264）是不是「取景左半」的真凶？

> 2026-12-18 19:45｜子代理 `h3-m2-siw-laststage`｜**全程只读离线**：未连相机、未写 DRAM/NAND、未改其它文件（只新建本文件）。
> 代码：`work/compress_pr_app.bin`（V2.7；capstone 5.0.7，本轮复算）。读数：lead 19:19 的 60p (eSM46) 8 条 pipe 表 + `work/round11/ns7_ctx_pipe0_190000.raw`（=pipe0 ctx 0x5E0）。
> 证据级：**◆证实**（逐指令/逐字节或既有 live 读数）｜**◇推断**（静态多源，未 live 单点）｜**○待证**（离线不能定，给读点/判据）。
> 承接：`offline_h3_strip1_model_20261218.md`（M1/M2）、`offline_strip_writer_60p_20261218.md`、`offline_h3_directread_20261218.md`、`evf_ce_imgpipe.md`、`evf_h3_decompile.md`、`evf_h3_fix_offline.md`。

---

## 0. 一页纸（先看这一屏）

### 0.1 五句话结论（◆/◇/○）

1. **◆ `strip_info_w`（entry+0xE4，h_pix[0]=+0xE8）不是「显示宽」，是每一级的「本条带写描述」**：4 槽×16 B（`h_byte@+0`、`h_pix@+4`、`v_pix@+6`、`h_ofst@+8`、`v_ofst@+0xA`、`addr_ofs@+0xC`）。它给**下一级**当 `strip_info_r` 的来源（下一级 det 里 `memcpy(entry.sir ← 上游 ctx+0xEC 或上游 entry+0xE4)`），或给 IPU 当 `out_frame.w`（`0xA2F4A8`）。**本 60p 8 条里没有 IPU（type 11–13 一条都没有）→ 这个"读 siw 当 frame.w"的消费者不在链上**。`ce_imgpipe_mem_get_info` 的 `kind=5`（`0xA60DC0`→`0xA61148`）才把 `ctx+0xEC` 的 siw 元素交出去，**58 个调用点全在 CE 区（0x9E..0xAA）**；pipe 表基址的 363 处字面量也全在 `0x9C5000–0xCFAA48`（CE）。**显示/VOU/DISP/PUB 侧不读 pipe 表、不读 strip_info_w**。
2. **◆ 60p eSM46 的 siw 是「逐级重算」而不是一个全局量**：`SRO(3/4) siw←sir`（`0xAA5520`）→ `B2B(5) siw←sir`（`0x9E362C`）+ 用 `+0x5A=7`（B2R）的 ctx 调整（`0x9E4248–0x9E436C`，得到 `v=1128, v_ofst=256`）→ **`B2R(7) siw` 从 SEN ctx 的「输出计划」描述符算**（`0x9F8B10–0x9F8B54` 取 `ctx0+0x1334` / `ctx0+0x1384+0x28i`，`0x9F8F28–0x9F8F94` 逐槽写：**`h_pix=u16[ctx0+0x1394+0x28i] >> u16[ctx0+0x1398+0x28i]`**，`v_pix` 同理，ofst/addr 清零）→ **`MEM(2) siw` = 自身 `ctx+0xEC` 的拷贝**（`0xA5F0DC–0xA5F104`），`ctx+0xEC` 由 **`ce_imgpipe_mem_calc_strip 0xA59800`** 的 w 侧循环（`0xA59C80` 起，写 `0xA59D08/0x9D28/0x9D2C/0x9D34`）算出。
3. **◇ 3072 不是「整幅宽 × 51.2%」——它极可能只是 strip0 去掉 overlap 后的那一条的写宽**：`3318+3178−6004=492`（overlap）；`492/2=246`；**`3318−246=3072`**、`3178−246=2932`、**`3072+2932=6004`**。若 `siw[1]≈2932`、`h_ofst[1]≈3072`（或等价 addr），两条正好无缝拼满 6004。⇒ **M2 的「siw0 就是屏幕那条宽」不成立/未证**；3072 是**两个 tile 的其中一个**。这一条是 `◇`（须读 `siw[1]` 确认，本轮只有 siw0）。
4. **◆/◇ 「谁决定显示宽」**：app 内没有任何地方把 `strip_info_w` 当最终显示宽；显示面是固定 960（D/slot、DISP），PUB 走 SDM（6064）。最终**画面里有多少列有内容**取决于：末级 MEM 的**输出缓冲里实际写了几条/哪几条 strip**、以及显示侧怎么取源窗（app 外）。**「最后一级」= pipe2 MEM（type1；sir0=3264 正好接 B2R 的 siw0=3264）**。若屏幕真的只有一条 strip 有内容，最像的数字是末级的 **3072（51.2%）**，不是中间的 3264（54.4%），也不是 LDIV 的 3318（55.3%）。
5. **○ 不能静态判「正常/病」**：旧 h1v3「应然」（W=6084、strip=1、siw0≈960）是给**含 RSZ 的假想链**写的；本 60p eSM46 usecase 实际是 **SEN/SRO×2/B2B×2/B2R/MEM×2 的 8 条链、没有 RSZ/IPU、工作宽 6004、2 条带**。所以「siw0 本该=6004」没有依据。**要害不是 3072 本身，而是 `siw[1]` 在不在、有没有被下游/显示消费**。

### 0.2 一枪判死（0 改读，详见 §5）

> **读 pipe2（0x417875ED8）的 `+0xE4..+0x123`（64 B：siw[0..3] 全 4 槽）+ `+0x138`；`siw[1]≈2932`（且 h_ofst/addr 与 3072 对齐）→ 「siw0=半幅」假说死，转「为什么 strip1 没显示」；`siw[1]=0/无` → 单条带输出（M2′）成立。**
> 同时**必须**补读：`+0x28` 指向的各 pipe ctx（我们只有 pipe0 的 0x5E0；`ctx+0xAC/0xEC` 在 pipe0 里全 0，因 SEN 无上游）、`ctx+0x1334..0x1424`（0x1334 四元组 + 0x1384 起 4×0x28 描述符）、`usecase uc[0]+0x2c0/+0x2c4` 和图 **46×8 索引表**（见 §4）。

---

## 1. 链路表：60p eSM46 的 8 条（读数 [lead 19:19]）与 `strip_info_w` 的来路

> 表里 `sir0`=`+0xA8` u16、`siw0`=`+0xE8` u16；`sir[i]` 每槽步进 0x10。**19:19 是 lead 直写 strip 后的残留态 `[2,1,1,1,1,2,1,2]`，不是 clean**；`siw/sir` 数值可能是 clean（19:12 strip=2）那轮算的，也可能是混合 —— 读回时以 `+0x138` 同拍为准（§4.3）。

| 处理序 | pipe | type（模块） | img_in | 观测 `sir0` | 观测 `siw0` | **siw 谁写 / 公式（file offset）** | 备注（本轮回读/静态） |
|---:|---:|---|---|---|---|---|---|
| 1 | **0** | 2 **SEN** | 6004×1384 | 3318×1384（strip1 3178@2826, overlap245） | **0** | **无**：SEN 是源（无上游）；`ctx+0xAC/0xEC`=0（本轮 raw 实读） | `calc_strip 0xA888D0` 切 2 条：`3318/3178/2826`；**LDIV `OHW[0]=3318`（M1 数字）** (`0xA84F3C`) |
| 2 | 3 | 3 **SRO** | 6004×1128 | 3318×1384 | 3318×1384 | **siw←sir 拷贝**：`0xAA54E4–0xAA5520`（dst=entry+0xE4, src=entry+0xA4, len 0x40；`0xAA551C add x1,entry,0xA4`）；strip 由上游拷贝 | `siw0=sir0=3318` 自洽 |
| 2 | 4 | 3 **SRO** | 6004×1128 | 3318×1384 | 3318×1384 | 同 pipe3（同代码路径） | 与 3 对称（`+0x5A=3/+0x5C=4` 的 2 条 SRO） |
| 3 | **5** | 4 **B2B** | 6004×1128 | 3318×1384 | 3318×1128, v_ofst=256 | **siw←sir**：`0x9E360C–0x9E362C`（`memcpy(entry+0xE4, entry+0xA4, 0x40)`）；随后 `0x9E4248–0x9E436C` 用 `+0x5A=7`（B2R）的 ctx 调整 `h_pix/h_ofst/v_pix`（`0x9E42E8–0x9E4308`、`0x9E434C`…） | `+0x5A=7`→type5=B2R；`+0x52=3`（SRO）是数据上游 |
| 3 | **6** | 4 **B2B** | 同 5 | 3318 | 3318（v=1128?） | 同 5 的拷贝+调整；**`+0x5A=8`（可能是 entry8，不是 -1）** | 19:19 strip=1；`+0x5A=8` → **8 条表不够，见 §4.1** |
| 4 | **7** | 5 **B2R** | 6004×1128 | 3318×1128 | **3264×1128** | **来自 SEN ctx 的输出计划**：`0x9F8B10–0x9F8B54`（`+0x66=0`→entry0→取 `ctx0`；`global_out←ctx0+0x1334`(4×u32)；描述符指针 `ctx0+0x1384/0x13ac/0x13d4/0x13fc`）；`0x9F8F28–0x9F8F94` 逐槽：**`siw[i].h_pix = u16[ctx0+0x1394+0x28i] >> u16[ctx0+0x1398+0x28i]`**，`v_pix=u16[ctx0+0x1396+0x28i]>>shift`，h/v_ofst、addr_ofs←0。此前的 `sir` 来自上游（B2B）siw：`0x9F8DF0 memcpy(entry+0xA4(经x0), 上游 entry+0xE4, 0x40)`；strip_num 从上游 `+0x138` 抄（`0x9F8DF4`） | `+0x52=5`→B2B；**`+0x5A=-1/+0x5C=13`**（13 若为真索引→entry13，见 §4.1）；`+0x66=0` 指回 SEN 做"输出计划提供者" |
| 5 | **2** | 1 **MEM** | 6004×1128 | 3264×1128 | **3072×1128** | **`entry.sir←自身 ctx+0xAC`；`entry.siw←自身 ctx+0xEC`**：`0xA5F0DC–0xA5F104`（`memcpy(entry+0xE4, ctx+0xEC, 0x40)`）。`ctx+0xEC` 由 **`ce_imgpipe_mem_calc_strip 0xA59800`** 的 **w 侧循环**算出（`0xA59C80 add x27,ctx,0xEC`；写 `0xA59D08/0x9D28/0x9D2C/0x9D34` 等；首条分支 `0xA5A7F8–0xA5A848`，后续 `0xA59D4C–0xA59E30`） | **末级**（sir0 正好=B2R siw0 3264）；`+0x5A=15/+0x5C=16` 很可能是真实索引（§4.1） |
| — | 1 | 1 **MEM** | 0 | 270×0 | 0 | — | img_in=0；不在这条预览链（僵尸/旁路） |

**关键断言（◆）**：
- `strip_info_r` 与 `strip_info_w` 在 **entry**（`0xA4..0xE3` / `0xE4..0x123`）与 **ctx**（`0xAC..0xEB` / `0xEC..0x12B`）各有一份同构 4×16B 副本；`ce_imgpipe_mem_get_info 0xA60DC0` 的 **kind=4** 返回 `ctx+0xAC[idx]`（`0xA60F58`→`0xA60F64`），**kind=5** 返回 `ctx+0xEC[idx]`（`0xA61148`→`0xA60F64`）——这是本轮把 ctx 与 entry 两份连起来的直接证据。
- **唯一把 siw.h_pix 当"frame 宽"用的是 IPU**：`0xA2F49C–0xA2F4AC`（`target=entry+0x139` → `(entry+0xE4+target*0x10).h_pix` → `out_frame.w`）。**本链 8 条 type=[2,1,1,3,3,4,4,5] 里没有 IPU** ⇒ 这条消费者不在。
- 其余读 siw 的地方（`0x9E3AD4`/`0x9F9680`/`0xA0AC84`/`0xA12C6C`/`0xA2557C`/`0xA2DBD8`/`0xA3A10C`/`0xA441F0`/`0xA4C220` 等成组的 4×ldrh）都是 log/dump 字符串，不是宽度消费者。

---

## 2. `strip_info_w` 是什么、给谁用、是不是「最终输出宽」

### 2.1 字段语义（◆，按 16B 槽）

```
槽 i（i=0..3）基址 = entry(+0xE4)+16i   [ctx 同构版基址 = ctx+0xEC+16i]
 +0x00 u32  h_byte（或 flag/字节数；本轮观测多 0）
 +0x04 u16  h_pix   ← 条带输出宽（就是 siw0 = +0xE8）
 +0x06 u16  v_pix   ← 条带输出高（+0xEA）
 +0x08 u16  h_ofst  （+0xEC）
 +0x0A u16  v_ofst  （+0xEE）
 +0x0C u32  addr_ofs（+0xF0）
```
（`evf_ce_imgpipe.md §2`、`0xA2F4A8`、`0x9F8F4C–0x9F8F90`、`0xAA66D8..0xAA6708` 的逐槽清零指令一致。）

### 2.2 谁读它（◆）

| 消费者 | 位置 | 说明 |
|---|---|---|
| 下一级 det 的 `strip_info_r` | 例：B2B `0x9E3508/0x9E3528`（上游 ctx+0xAC）或 `0x9E3D10–0x9E3D30`（**上游 w 块 → 本级 r 块**）；B2R `0x9F8DC8–0x9F8DF0`（上游 entry+0xE4→本级 r）；SRO `0xAA6854–0xAA6884`（上游 ctx+0xAC） | `strip_info_w` 是**给下一级当输入**的条带描述（"写出的条带" → 下游"读入的条带"） |
| IPU out_frame | `0xA2F49C–0xA2F4AC` | 用 `strip_info_w.h_pix[target]` 当 DCE `out_frame.w`；**本链无 IPU** |
| `get_info(kind=5)` | `0xA60DC0`（`0xA61148`） | 58 个 caller 全在 CE（0x9E..0xAA），无显示/VOU/MONI caller |
| 日志/dump | 0x9E3AD4 / 0x9F9680 / 0xA0AC84 / 0xA12C6C / 0xA2557C / 0xA2DBD8 / 0xA3A10C / 0xA441F0 / 0xA4C220 / 0xA6B… / 0xA70E… | 4×ldrh 连取四槽，是打印 |

### 2.3 「谁决定显示宽」——本轮判定（◆/◇）

- **不是 `strip_info_w`**。全 app 363 处 pipe 表基址字面量（`0x117875938`）全在 `0x9C5000–0xCFAA48`（CE）；显示链的代码（`0x102CDA0`、`0x102C6E0`、`0x404F80`、`0x903680`…）**一处也不引用 pipe 表**；PUB 走 SDM（`Hact·h=6064`）；D/slot 尺寸固定 960。⇒ **app 层没有"把 siw0 当显示源宽"的读者**。
- app 内能决定"屏上内容有多宽"的只剩两处：① **CE 链往输出缓冲写了多少列 / 几条 strip**（末级 MEM pipe2）；② **显示侧取源窗**（旧结论=app 外，`0x102CDA0` 的输入尺寸/publish 的 SDM 快照）。①是唯一在 app 内可查、可改的面。
- 所以把 siw0 叫"最终输出宽"或"屏幕宽"不准确：它是**末级 MEM 在 strip0 上的写描述**。真正的画面里有没有右半，要看 **siw[1] 及两条带是否都真的被写/被取**。

---

## 3. `siw0=3072` 的写者 / 公式（本轮最硬的产物）

### 3.1 逐级写者（地址全为 file offset；PA=file+`0x4_1CA36000`）

| 值 | 谁算出 | 指令/公式 |
|---|---|---|
| SRO 3/4 siw0=3318 | 自身 sir 拷贝 | `0xAA54E4–0xAA5520`：`memcpy(entry+0xE4, entry+0xA4, 0x40)`（该路还先判 `ctx+0xB4/0xB8` 等，见 `0xAA54F0–0xAA5510`） |
| B2B 5/6 siw0=3318 | 自身 sir 拷贝 + 调整 | `0x9E360C–0x9E362C`（siw←sir）；`0x9E4248–0x9E436C`（`+0x5A` 指 B2R 时，读 B2R `ctx+0x364` 系列：`0x9E42E8` 读 siw h_pix、`0x9E4300` 写 `h_ofst[0]`、`0x9E4308` 写 `h_pix[0]`、`0x9E434C` 写 addr/offset） |
| **B2R 7 siw0=3264** | **SEN ctx 输出计划描述符** | `0x9F8B10–0x9F8B54`（取 ctx0：`+0x1334` 四元组→`global_out`；`P_i=ctx0+0x1384+0x28i`）；**`0x9F8F28–0x9F8F94`**：`h_pix=(u16 ptr[0x10]) >> ptr[0x14]) & ~1`（`0x9F8F50–0x9F8F6C`）、`v_pix=(ptr[0x12])>>ptr[0x14]`（`0x9F8F70–0x9F8F7C`）、`h_ofst=v_ofst=addr_ofs=0`（`0x9F8F80–0x9F8F8C`）。⇒ **要算 3264 必须读 ctx0 的 `[0x1394+0x28i]`/`[0x1398+0x28i]`（本轮 raw 只到 0x5E0，没读到）**；`3264=3318−54` 只是数字巧合待核，静态不支持把它当公式 |
| **MEM 2 siw0=3072** | **MEM `ce_imgpipe_mem_calc_strip 0xA59800` 写 ctx+0xEC；handler 再拷进 entry+0xE4** | handler：`0xA5F0F4–0xA5F104`：`memcpy(entry+0xE4, ctx+0xEC, 0x40)`（x23=自身 ctx，`0xA5EE94 ldr x23,[x6+0x28]`）。calc：`0xA59C80 add x27,ctx,0xEC`；w 侧每槽 `0xA59D08 strh w23,[x1,#4]`（h_pix）、`0xA59D0C strh w2,[x1,#8]`（h_ofst）、`0xA59D2C str addr_ofs`、`0xA59D34 strh v_pix`、`0xA59D28 str h_byte`；首条分支 `0xA5A7F8–0xA5A848`，其余 `0xA59D4C–0xA59E30` |

> 补充：`0xA5A7F8`/`0xA59D4C` 两段都有「`2*(差值)/unit`、再 `(x|1)+1>>1`、`csel` 取整、再减累计 `w13`」这类**半 overlap 扣减**算术（`0xA5A7F8–0xA5A848`、`0xA59D7C–0xA59DB0`、`0xA59DF0–0xA59E10`）。这是 §0.1-3「3072 = strip0 去半 overlap」的静态旁证（◇，不是完整复算）。

### 3.2 数字对账（◇→强）

```
sir0/sir1 = 3318 / 3178, h_ofst1 = 2826, W = 6004
overlap  = 3318 + 3178 − 6004 = 492
overlap/2 = 246
3318 − 246 = 3072      ← 观测 siw0
3178 − 246 = 2932      ← 预测 siw1
3072 + 2932 = 6004     ← 两条正好无缝铺满
```

→ **如果 `siw[1]=2932`（且 `h_ofst[1]≈3072` 或 `addr_ofs[1]` 指向 3072 处），那么 3072 是「strip0 的写出份额」，不是 "半幅"**；`siw0` 也不可能单独代表整帧宽。**只读 siw0 是当前 M2 推理的最大缺口。**
（另一个待核的：3264 若对应 `ctx0+0x1394`（shift 0）或 `6528>>1`（shift 1）；须读 ctx0 才知道。）

---

## 4. 「正常 or 病」：和 h1v3 / 30p / T0=7 的对照

### 4.1 先纠两个读表口径（◆）

1. **pipe 表很可能不止 8 条**。`usecase` 表是 46 行 ×8 列 s16 索引（`0x2E0=46×8×2 B`）；dispatcher `0x9C5A10`/`0x9C5DB0` 按
   `w27 ∈ [0, [uc+0x2c0])`, `w23 ∈ [0, [uc+0x2c4])`, `idx = s16[uc+0x04 + 2*((w27*46+w23)*8)]`（`0x9C5A40–0x9C5B3C`）
   遍历（`ldrsh`）→ **索引可以是 8..264**。lead 读到的 `+0x5A=8`（pipe6）、`+0x5A=15/+0x5C=16`（pipe2）、`+0x5C=13`（pipe7）**极可能就是真实的 entry 索引，不是垃圾**。⇒ **必须读表 0..至少 16（很可能要到 usecase 索引表里的最大值），并读 `uc+0x2c0/+0x2c4`**。
2. **「uc[0] state=4 ⇒ 只有 (0,1) active」不成立**：dispatcher 的门是 `uc+0x2c0`（行数）与 `uc+0x2c4`（列数）非 0，**不是 `uc+0` 的 state**；`+0x04..` 那个一看就 `0,1,...` 的只是 46×8 表的第一行开头。须读 `+0x2c0/+0x2c4` 后枚举全部索引；不能据 "(0,1)" 判 active pipe。
   （另：`uc+0x2b4` 的 bit31 被 B2R 用，`0x9F8984/0x9F8AE8`；`uc+0x230/0x236` 是计数旁证。）

### 4.2 h1v3「应然」对照

- 旧口径 `W≈6084、strip=1、sir0≈6084、siw0≈960、global_out≈960、IHW≈6088–6092、OVW≈1370、OHW0≈6084` 是在**假设链尾有 RSZ/IPU（缩到 960）**下写的。
- **本 60p eSM46 的 8 条中没有 RSZ、没有 IPU**；工作宽=6004（不是 6084）；`strip=2` 是设计（两条 SRO 引用，见 `offline_h3_strip1_model_20261218.md §0.1-4`）；`siw` 是每级逐步重算的条带描述。
- ⇒ **不能拿「siw0 应该 = 6004」/「siw0 应该=960」来判 M2**。在这个 usecase 里 `siw0<W` 本身是**合法**的（2 条带）；**正常与否取决于 siw1 是否在、两条是否拼满**。旧 h1v3 应然值对本链 **不适用**（○ 若 30p 也用别的链则另说）。

### 4.3 30p（h1v1）与 T0[46]=7 对照（都 ○）

- **30p**：从未读过 30p 的 pipe 表 / ctx；其 usecase、`entry+0x138`、siw/sir 全是 ○，不能静态写"应有值"。静态只可推：h1v1 与 h1v3 的**区分点应是 SDM/T0→sensor 几何与 strip 引用配置**（是否还 2 条 SRO）——需 30p 同表 0 改读（8+ 条 + ctx）做差。**不要**拿 60p 的 3072/3264 直接当 30p 期望。
- **T0[46]=7（SDM7 h2v2，已知满幅）**：v95geom3 从未跑过 → **没有任何 60p T0=7 的 pipe/siw 读数**（○）。静态推不出 `siw0` 会变成 3042 还是 3042−overlap；要上机做一次同表读。这是最有价值的"满幅对照"：若 T0=7 时 strip=1 且 `siw0≈全宽/单条带`，则 60p 的 2 条带 + 每带 3072 就与"设计上要靠 2 条拼"一致；若 T0=7 也 2 条且 siw0 仍 ≈3300，则说明 3072/3264 不是"满幅的指纹字段"。
- **T0[46]=7 的代价**：它会失 h1v3/1080/PD（旧记录，仅诊断）；改前按 SOP，单变量、可回滚。

### 4.4 结论：siw0 是「正常」还是「病」

- **单独看 siw0=3072：正常（◇，按 2 条带+半 overlap 的读法）**，不是病；把它当"51.2% 显示宽"是误读。
- **可能是病的是「只显示/只写了一条」**：若 `siw[1]` 为 0/缺失/偏移错，或下游只取 target_strip 0，则屏上=3072（51.2%）/ 或 LDIV 的 3318（55.3%）。**这才是 M2 该继续查的形态（M2′）**。
- **若 `siw[1]=2932`、拼满 6004**：则「左半」既不是 M1 也不是 M2 的 siw0 能解释；要回到"谁把两条拼起来 / 显示取源窗 / 末级写内存的地址/offset 是否只落一条"（stripe 2 的 h_ofst/addr_ofs、target_strip_num、buffer 地址）。

---

## 5. 下一枪：0 改读清单（离线能定 vs 要上机）

### 5.1 必须先补的 0 改读（全只读，先读不写）

> PA 连写（`0x4_…`去下划线）；`pdstream <pa> <nword> 1 0`。file=`PA−0x41CA36000`。

1. **8 条（并扩到 0..16）每条的 `+0xE4..+0x123`（64 B）全槽**：`siw[0..3]` 的 h_pix/v_pix/h_ofst/v_ofst/addr_ofs。
   - 特别：**pipe2 的 `+0xE8`(siw0)、`+0xF8`(siw1)、`+0xFC`(h_ofst1)、`+0x100`(addr_ofs1)**；pipe7 同；pipe5 同。
   - 绝对地址：pipe2 entry=`0x417875ED8` → siw 块 `0x417875FBC`（读 16 words=64 B 起 0x417875FBC）；`+0x138`=`0x417876010`；`+0x28`=`0x417875F00`。pipe7 entry=`0x417876CE8` → siw 块 `0x417876DCC`。pipe5 entry=`0x417876748` → siw 块 `0x41787682C`。
   - 判：**pipe2 siw1=2932 且 h_ofst1≈3072/addr 对齐 → §0.1-3 成立（M2 死）**；siw1=0 → M2′ 成立。
2. **每条 `+0x28` 的 ctx**（之前只读过 pipe0 的 `0x1_17868CA8`→PA `0x417868CA8`，0x5E0 B，且 `ctx+0xAC/0xEC` 全 0）。
   - 读 **ctx+0x000..0x12B**（0x130 B，含 `+0x24` strip count / `+0xAC` r / `+0xEC` w）、**ctx+0x12A4..0x1424**（0x180 B：`+0x1334` go 四元组、`+0x1384+0x28i` 4 条带描述符、`+0x1394/+0x1398` …）、可选 `ctx+0x300..0x430`（B2B 调整用）。
   - 目的：**把 3264 的来路钉死**（ctx0+0x1394 / ctx0+0x1398），并看各 ctx+0xEC 是否 = 各自 entry 的 siw。
   - 若 pipe2 ctx+0xEC 的 siw1 已 2932 → 逻辑闭合。
3. **usecase 表**：`uc[0]` 的 `+0x2c0/+0x2c4`（计数）、`+0x2b4`，以及 `uc+0x04..0x213` 的 46×8 s16 全表 → 得**真正参与 dispatcher 的 pipe idx 全集**；补读 `entry[8..16]`（`0x417876FB8 + …`）的 `+0x00 type` / `+0x28` / `+0x38` / `+0x52` / `+0x5A..66` / `+0x138` / `+0xE8`。**在没读它之前，M2 的"最后一级=pipe2"也只能算 ◇**（因为有 13/15/16 可能是别的 stage）。
4. **0 改像素/行为判据（最省事）**：若读 `siw[1]` 后仍想直接判"屏上那条是 3318 还是 3072 还是 3264"——量取景边界在 960 宽里的像素位置：`3318/6004→531 px`（M1）、`3072/6004→491 px`（M2）、`3264/6004→522 px`。读显示缓冲一行 Y（D/slot 的 base+stride，旧 v95geom2 口径）或截图量；**491→M2；531→M1；若两条都在=960 满幅则 M1/M2 都错**。这是 0 写、一次定案的判别。

### 5.2 离线能定 / 不能定

| 项 | 状态 |
|---|---|
| `strip_info_w` 的字段布局 / 谁读它（下一级 r、IPU、get_info kind5） / 不是显示宽 | **◆**（本轮指令级） |
| SRO/B2B 的 siw = sir 拷贝；B2R siw = ctx0 描述符 >>shift；MEM siw = ctx+0xEC（calc_strip） | **◆**（地址见 §3） |
| `3072 = 3318 − 246`（半 overlap）⇒ 只是 strip0 份额 | **◇**（须 siw1） |
| 3264 的源值（ctx0+0x1394/0x1398） | **○**（没读到 ctx0>0x5E0） |
| 谁把两条拼起来 / 显示取源窗 / 是否只显示 strip0 | **○**（要读 siw1 + 像素/或显示侧） |
| 30p、T0[46]=7 的对照值 | **○**（30p pipe 表从未读过；v95geom3 从未上机） |
| 表只有 8 条？ / (0,1) 是 active？ | **否**：46×8 索引表 + `+0x2c0/+0x2c4` 才是口径；`+0x5A=8/15/16`、`+0x5C=13` 很可能是真索引 ⇒ **大概率不止 8 条**（§4.1） |

### 5.3 如果 siw0 真是元凶：能不能改？要一起动哪些？

- **不要直接写 `siw0=6004`**：
  1) 它是**派生/拷贝**字段：MEM 每次 config 从 `ctx+0xEC` 重拷（`0xA5F104`），B2R 每次从 ctx0 描述符重算（`0x9F8F6C`），SRO/B2B 从自身 sir 拷 → **写 entry 会被下一次 set_config 冲掉**（与 strip 直写回弹同因）；
  2) **会与上游不一致**：上游 LDIV 每条只给 3318（read side），写 6004 的写描述 = 让末级从 3318 宽的源"多要" 6004 → 花屏/拉伸；且 `siw[1]`、`h_ofst/addr_ofs`、`sir0`、`strip_num=2`、`ctx+0xAC/0xEC`、`global_out` 都还按 2 条带在跑 → 与"单改 strip"同级的失配。
- **要动就得动一整组（◇）**：
  - SEN 路由：`entry+0x138`（strip_num）、`+0x139`（target）、`+0x13C/+0x140/+0x144`（overlap/对齐）、`strip_info_r`（`0xA4..0xE3`）、`ctx+0xAC`；
  - 中间：SRO/B2B 的 r/w 块（会由拷贝自动跟）＋ B2B `+0x5A/+0x5C/+0x5E..64` 的引用（决定要不要走 B2R 调整）、`entry+0x16C/+0x170`（B2R/B2B 用的 `+0x16c`/`+0x170`）、`+0x5A` 的 ref；
  - B2R 的 **SEN ctx 输出计划**：`ctx0+0x1334`（go 四元组）、`ctx0+0x1384..0x1424`（4 条带 h_pix/v_pix/shift；0x1394/0x1398 等）——这是 3264 的直接源头，也是"改宽度"最可能真正生效的地方（◇）；
  - MEM：`ctx+0xAC/0xEC`（由 `calc_strip` 重算，要靠改 `ctx+0x24`/`entry+0x140/+0x144` 等输入，不是写输出）；`entry+0x5A=15/+0x5C=16`（若有下游）；
  - LDIV 影子：`ctx+0x406` IHW、`0x41A` OHW0、`0x408` OVW 等（`0xA84660` 从 strip 分支覆盖）。
  ⇒ **没有干净的一个字段能改**；先读 siw[1] 判"是拼条缺失还是单一宽度"再说。
- 若最终证实"只显示 strip0"（M2′）——最可能的低风险修法是**让 strip1 进画面**（查 `target_strip_num`、`siw[1]`、`h_ofst/addr_ofs`、buffer 基址/stride），而不是把 siw0 改大。

---

## 6. 引用

- lead 19:12/19:19–19:21 读数（pipe 表 8 条、ctx 0x5E0、`ns7_ctx_pipe0_190000.raw`/`1920.raw`）。
- 同轮：`offline_h3_strip1_model_20261218.md`（M1/M2、OHW 公式、strip=2 设计）、`offline_strip_writer_60p_20261218.md`（strip writer / +0x5A/5C）、`offline_h3_directread_20261218.md`（字段偏移/绝对地址）、`evf_ce_imgpipe.md`（字段布局/det 链）、`evf_h3_decompile.md`（IPU 0xA2F4A8）、`evf_h3_fix_offline.md`、`geom3_probe_plan.md`。
- 代码：`work/compress_pr_app.bin`（V2.7，capstone 5.0.7）。本轮复核的关键地址：
  - siw 拷贝：`0xAA54E4–0xAA5520`（SRO）、`0x9E360C–0x9E362C` / `0x9E4248–0x9E436C`（B2B）、`0x9F8DC8–0x9F8DF0`（B2R 的 sir←上游 siw）、`0xA5F0DC–0xA5F104`（MEM siw←ctx+0xEC）。
  - B2R siw 公式：`0x9F8B10–0x9F8B54`（ctx0 四元组/描述符指针）、`0x9F8F28–0x9F8F94`（逐槽 shift）。
  - MEM calc_strip：`0xA59800`（函数）、`0xA59C80`（x27=ctx+0xEC）、`0xA59D08/0x9D28/0x9D2C/0x9D34`（w 槽）、`0xA5A7F8–0xA5A848`（首条分支）。
  - get_info：`0xA60DC0`（kind4=`0xA60F58`、kind5=`0xA61148`；58 caller 全 CE）。
  - IPU 消费者：`0xA2F49C–0xA2F4AC`；SEN 描述符/plan：`0xA8AD38–0xA8B4DC`（`0xA8B4B4` 写 `ctx+0x1394`，hmix 分支）、`0xA8AE3C`（写 shift 字段）、`0xA8BAAC`（读 `ctx+0x1334` 记日志）。
  - usecase 循环：`0x9C5A10`/`0x9C5DB0`，`0x9C5A40–0x9C5B3C`（`uc+0x2c0/+0x2c4` 门与 46×8 索引）。

*只写本文件；未改其它文件；未连相机；未写 DRAM/NAND。*
