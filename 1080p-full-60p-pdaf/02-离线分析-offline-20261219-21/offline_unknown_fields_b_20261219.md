# round11 · SDM B 块未定字段：area 头 / tail / 0x9A·0x9C / 高字节 8B·8D·8F —— 读者与语义

> 2026-12-19 21:52–22:15｜子代理 `unknown-fields-area-tail`｜**只读离线**：未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM；**只写本文件** `work/round11/offline_unknown_fields_b_20261219.md`。
> 数据：`work/compress_pr_app.bin`（sha256 前 16 `75a4946f2b762f0b`，36,160,000 B）逐指令 capstone 5.0.7；E1-B SDM13 body `6102247890bdc27a`（192 B）；SDM10-A `e4f644338eed1bc5`；S9 SDM24 `work/s9port/sdm24_pkg/s9_sdm24_192.bin` `0d019f11feb68bc2`；`work/a12w_sdm10/build_361body.json`、`build_a9b.json`、`work/a0_area/build_a0_area.json`。
> 读：`offline_e1b_byte_ledger_20261219`、`offline_sdm13_shape_mechanism_20261219`、`offline_e1b_vs_sdm10a_attribution_20261219`、`offline_sdm23_transplant_plan_20261218`、`offline_h1v3_family_newchain_20261218`、`offline_apsc60p_sdm13_control_20261218`、`offline_s9_af_flow_detail_20261218`、`offline_s16_magnitude_20261217`、`evf_upstream_3042`、`b2_reassess`。
> 级：**◆** 直读/逐指令/纯算术；**◇** 强推断；**○** 未证；**✗** 已证伪。地址=**file 偏移**（VA=+`0x1_1CA36000`，PA=+`0x4_1CA36000`）。

---

## 0. 一页纸（先看这屏）

**0.1 结论（7 条）**

1. **B 块在 app 里真正参与计算的只有 area 的 6 个数（f0c,d1,out1[5],out1[6],f28,d2），其余是「搬进描述符 / DTO 头就停」。**
   - `layerA 0x7F26F0` 读到的 area 字段 = **out1[0,1,2,3,6] / out2[0,1,2,3,6]**（其中 out1[6]/out2[6] 仅 +8A=1 支）；f0c/d1/f28/d2 进 W/H 公式，其余纯搬运；**不读 out1[5]、out2[5]**。
   - `pblm_pas 0x7F1B60` 只读 **out1[2]=f0c、out1[3]=d1、out1[5]、out1[6]、out2[2]=f28、out2[3]=d2**（逐指令见 §2）。**不读 out1[0]、out1[1]、out2[0]、out2[1]、out2[5]、out2[6]**——「out1[0]/out2[0] 去向 pblm_pas」的旧说法**不成立**（pblm 的栈上确有这两份 14 B 拷贝，但没有任何 `ldrh` 读它们）。
   - 其余去向只有：`layerA` 的输出描述符（x19+0x3C…）与 **DTO 头**（`0x714820` 把 0x5C block 原样拷进 DTO+0xADF0..0xAE24）。**DTO 头里的 area 字段除 f0c 外没有找到读者**：stage A 只从这一区读 `DTO+0xADF8=f0c`（`0x379CA4 ldr w12,[x1,#0x2df8]`，x1=DTO+0x8000）。
2. **`out2[0]=13=X`、`out1[0]=15=X+IH`（不是恰好 X+2：IH=2 ⇒ 13+2=15；SDM1/13/23/SDM24 同式）。** 两者是同一套 PD area 的两份记录（同 Y，X 错开一个 IntervalH）。**app 无一处把它换算成 41×19 网格** ⇒ H4「area 原点挪网格」没有指令链（本表复核支持旧判断、排除「pblm_pas 读」这一误挂）。
3. **`tail0` = 「宽模式」布尔与门**：`0x8CDCD0` 计算 `([x4] > 0x14B3) & (SDM+0xBA & 0xFF)`，结果写 `modeRecord+0x64` 与 `+0x68`（同一值两份）。`[x4]` = `x22+8`，即 `0x89B0E0` 填的 16 B 几何 struct 的 **对齐 W**（`stp w22,w21,[x20,#8]`，w22=(w23+3)&~3）。**0x14B3=5299 落在 APS-C 4164 与 FULL 6064/6084 之间** ⇒ ◇「only wide modes」。E1-B tail0=0 → 该 flag 恒 0；SDM10-A tail0=6064（非 0）→ 宽模式 flag=1。
4. **`tail1=72` 不是 tail 字段，是 S9 SDM24 的 8-wide out2 记录第 7 项（H=72）原样留在 0xBC**；`tail0=6064` 同源（8-wide out2 的第 6 项 W）。**SDM10-A 的 6064/72 只是 361 底盘把 S9 body 0x9E..0xBF 原偏移拷进来留下的残位**（`build_361body.json` new_hex 可复算）。tail 三格 7-wide getter **完全不拷**（G2 只 memcpy 0x9E 与 0xAC 各 14 B），**无读者**。
5. **`0x9A/0x9C` = S9 8-wide 区的前置 W/H = 6064/1138 = Hact/Vwin**（SDM24 原值；E1-B/SDM13 stock=0）。S5 7-wide getter 从 0x9E 起，**读不到它们 → app 内无读者**（扫描未见）⇒「8-wide 残位」成立，且不是 SDM10-A 独有：SDM24 也有 6064/1138，SDM13 原生 7-wide 正是 0。
6. **高字节 8B/8D/8F = 被单独 byte-read 的伴生 flag，不是 16-bit 数的一部分**：
   - `8B`：`0x8AF4DC ldrb w0,[sp,#0x30]`（G1 返回的第 2 字节）→ `strb w0,[x19,#2]`（第二 block 构造器块+2）；另一路 `g_write 0x89B758` → block+2 → DTO+0xADF2。layerA/pblm 不读。
   - `8D`：**唯一读者 `0x981528 ldrb w0,[sp,#0x5e]`（G1 返回第 4 字节）→ `0x98152C strb w0,[x19]`**，x19=`modeRecord+0x12C`（caller `0x896F5C`），门 = 位掩码 `0x61410d`（bit {0,2,3,8,14,16,21,22}，且 arg2≤0x16；arg2 形似 eSM 下标，未证）。**旧账「8D 无读者」作废**。
   - `8F`：六家 G1 消费者（`0x34D88C→0x34D890`、`0x7F1BB0→0x7F1BB4`、`0x896E4C→0x896E84`、`0x89B744→0x89B758`、`0x8AF4C8→0x8AF4DC`、`0x981524→0x981528`）**无一读 G1 的第 5 字节**；无读者。
7. **`0x82`（1370）= TG plan builder 的 `buf_h` 读点已钉**：`0x97C728 ldrh w16,[x1,#0x82]` → `0x97C928 str w16,[sp,#0x120]` → plan(0x98 B)+0x50 → `0x97C9B4 memcpy` 到 `planB`。与 `Hwin` 的读点同一批（`0x97C708 ldrh w10,[x1,#0x14]`）。◆ reader / ◇ 义（buf_h）。

**0.2 三个口径更正（写给下一轮；与旧账冲突处以此为准）**

- **DTO 头偏移改对**：`0xADF0=out1[0]`、`0xADF4=out1[1]`、`0xADF8=f0c`、`0xADFC=d1`、`0xAE00=out1[5]`、`0xAE04=out1[6]`、`0xAE08=0`；`0xAE0C=out2[0]`、`0xAE10=out2[1]`、`0xAE14=f28`、`0xAE18=d2`、`0xAE1C=out2[5]`、`0xAE20=out2[6]`、`0xAE24=0`（= 两块 7×u32 描述符，out1/out2 各一块）。**旧账「`DTO+0xADF0 = flag1`」是误读**（flag0/recval0 在 0xADE0，flag1/recval1 在 0xADE8；见 `0x714864–0x714870`）。
- **pblm_pas 读点**：只读 `0x7F1BF8`(out1[2])、`0x7F1C00`(out1[3])、`0x7F1C08`(out2[2])、`0x7F1C10`(out2[3])、`0x7F1C94`(out1[5])、`0x7F1CAC`(out1[6])；8A=0 支 `0x7F1D28/0x7F1D30` 只重读 out1[2],out1[3]。**没有 out2[5]/out2[6] 的读点**；`out2[5]` 全 app 无读者。
- **`out1[1]→layerA x19+0x30` 只在 +8A=1 成立**。E1-B 是 **+8A=0**：`0x7F2B68 ldr w0,[x20,#0x50]` → `0x7F2B6C str w0,[x19,#0x30]`（block+0x50 = 请求向量 word1，**不是 out1[1]**）；E1-B 的 out1[1] 走 `0x7F27C8→x19+0x40`、`0x7F2818→x19+0x70`。

---

## 1. 读者别名与全景（逐指令）

| 别名 | 入口 | 做什么 |
|---|---|---|
| **G1** | `0x983630` | 逐字节 `ldrb` SDM+0x8A..0x8E → 5 B。**仅 8A..8E，不读高字节以外任何东西** |
| **G2** | `0x9839B0` | `memcpy(0xE)` @SDM+0x9E → out1[0..6]；`memcpy(0xE)` @SDM+0xAC → out2[0..6]。**从 0x9E 起 → 0x9A/0x9C 与 tail（0xBA..0xBE）都不拷** |
| **W** | `0x89B560` g_write | G1→sp+0x7c..0x80；G2→sp+0x120 / sp+0x1d0；再把 out1/out2 **逐 u16 扩成 u32** 写进 0x5C block（下表「block」） |
| **L** | `0x7F26F0` layerA | 读 block → W0..W3 / H0..H3 / 描述符 x19+…；+8A=1 支用 out1[6]/out2[6]，+8A=0 支用 rectH/d1,d2 |
| **P** | `0x7F1B60` pblm_pas | 自调 G1/G2 → 一致性门（f0c,d1,f28,d2）→ W/H/容量门 |
| **H** | `0x714820` | PBLM job 收尾：block(0x5C) → DTO 头（0xADF0..0xAE24） |
| **S** | `0x896D00` | record/plan 构造器：G1（8A..8E）→ 8C 门；`0x896E84` 读 G1[2]=8C |
| **E** | `0x8AF4B0` | 第二块 0x5C block 构造器（0x8B3614 调它，再做 L）：G1→block+0/1/2；G2→block+4.. |

```
SDM 0x9A..0xBF
 ├─ G2 0x9839B0 ─► W 0x89B560 (0x5C block) ─┬─► L 0x7F26F0 ─► x19 描述符
 │                                             ├─► H 0x714820 ─► DTO 头 (0xADF0..0xAE24) ─? 仅 f0c @0xADF8 被 stage A 读
 │                                             └─► (block+0x20..0x3B 也给 stage B 等，本轮只看 area 切片)
 ├─ P 0x7F1B60 自带 G1/G2（读 f0c/d1/out1[5]/out1[6]/f28/d2）
 ├─ 0x896D00 → 0x8CDCD0 直接读 SDM+0xBA（tail0）→ modeRecord+0x64/+0x68
 └─ 0x896D00 → 0x981170 → G1 → 读 8D（0x981528）→ modeRecord+0x12C
```

**0x5C block 布局（W 写，`0x89B560`；u32 扩位）**：
`+0=8E,+1=8A,+2=8B,+3=0,+4=out1[0],+8=out1[1],+0C=f0c,+10=d1,+14=out1[5],+18=out1[6],+1C=0(out1[4] 被跳过),+20=out2[0],+24=out2[1],+28=f28,+2C=d2,+30=out2[5],+34=out2[6],+38=0(out2[4] 跳过),+3C=flag0,+40=recval0,+44=flag1,+48=recval1,+4C..+58=4 words(rectW/rectH)`。
（`0x89B790 ldrh w0,[sp,#0x12a]` 跳过 0x128=out1[4]；`0x89B7C0 [sp,#0x1da]` 跳过 0x1d8=out2[4]。）

---

## 2. 逐字段表（B 块；E1-B vs SDM10-A）

| off | field | E1-B | SDM10-A | 谁读（逐指令） | 语义 / 去向 | 级 |
|---:|---|---:|---:|---|---|---|
| 0x9A | `+0x9A` | 0 | 6064 | **无读者**（G2 自 0x9E 起；0x9A/0x9C 无 ld 点） | SDM24 都=6064=**Hact** ⇒ 8-wide 整区 W 位；7-wide 留 0 | ○ / ◇W |
| 0x9C | `+0x9C` | 0 | 1138 | 同上 | SDM24=1138=**Vwin** ⇒ 8-wide 整区 H 位 | ○ / ◇H |
| 0x9E | `out1[0]` | 15 | 0 | G2 `0x9839D4`；W `0x89B770`→block+4；L `0x7F27C4`→x19+0x3C、`0x7F2814`→x19+0x6C；H `0x714878`→DTO+0xADF0；**P 不读** | **area1 的 X 原点**；原生 = `tPdaf.X + IH`（13+2=15） | ◆读/◇义 |
| 0xA0 | `out1[1]` | 85 | 15 | G2；W `0x89B778`→block+8；L `0x7F27CC`→x19+0x40、`0x7F281C`→x19+0x70；**仅 8A=1** `0x7F2BA0`→x19+0x30；H `0x714884`→DTO+0xADF4；P 不读 | **area1 的 Y 原点**；原生 = `tPdaf.Y` | ◆读/◇义 |
| 0xA2 | `f0c`（已定） | 4 | 4 | L `0x7F2714`、P `0x7F1BF8` … | W 分母（`2·IH`） | ◆ |
| 0xA4 | `d1`（已定） | 12 | 1 | L `0x7F2B30`、P `0x7F1C00` | H 除数 / 一致门 | ◆ |
| 0xA6 | `out1[4]` | 0 | 1 | **无**：G2 拷了，但 W 跳过（`0x89B790` 读 0x12a 跳过 0x128）；H 处 DTO+0xAE08 恒 0 | 被 W 丢弃 ⇒ 不参与任何东西 | ◆ 无读者 |
| 0xA8 | `out1[5]` | 0 | 6064 | G2；W `0x89B790`→block+0x14；**P `0x7F1C94`**（仅 8A=1 支）；L **不读**；H→DTO+0xAE00 | 8A=1 的 **W 分子**（W0..W3，除以 `(recval+1)·f0c`）；E1-B 8A=0 ⇒ 0 无害 | ◆读/◇义 |
| 0xAA | `out1[6]` | 0 | 334 | G2；W `0x89B798`→block+0x18；**L `0x7F2B7C`（仅 8A=1）**→H0..H3；**P `0x7F1CAC`**（8A=1）；H→DTO+0xAE04 | 8A=1 的 **H**；E1-B 8A=0 → rectH/d1=94 | ◆读/◇义 |
| 0xAC | `out2[0]` | 13 | 72 | G2；W `0x89B7A0`→block+0x20；L `0x7F27EC`→x19+0x54、`0x7F283C`→x19+0x84；H→DTO+0xAE0C；**P 不读** | **area2 的 X 原点**；原生 = `tPdaf.X`=13 | ◆读/◇义 |
| 0xAE | `out2[1]` | 85 | 0 | G2；W `0x89B7A8`→block+0x24；L `0x7F27F4`→x19+0x58、`0x7F2844`→x19+0x88；H→DTO+0xAE10；P 不读 | **area2 的 Y 原点**；原生 = `tPdaf.Y` | ◆读/◇义 |
| 0xB0 | `f28`（已定） | 4 | 4 | L `0x7F272C`、P `0x7F1C08` | W 分母 | ◆ |
| 0xB2 | `d2`（已定） | 12 | 1 | L `0x7F2B40`、P `0x7F1C10` | H 除数 / 一致门 | ◆ |
| 0xB4 | `out2[4]` | 0 | 4 | **无**：G2 拷了，W 跳过（0x1d8）；DTO+0xAE24 恒 0 | 被 W 丢弃 | ◆ 无读者 |
| 0xB6 | `out2[5]` | 0 | 1 | G2；W `0x89B7C0`→block+0x30；**L 不读（无 x20+0x30 读点）、P 不读（无 sp+0xcc）**；H→DTO+0xAE1C | **无消费者**（g_write 后即死；旧账「pblm_pas 用」✗） | ◆ 无读者 |
| 0xB8 | `out2[6]` | 0 | 334 | G2；W `0x89B7C8`→block+0x34；**L `0x7F2B84`（仅 8A=1）**→H1/H3；**P 不读**（无 sp+0xce）；H→DTO+0xAE20 | 8A=1 的 **H（area2）**；E1-B 8A=0 不进 | ◆读/◇义 |
| 0xBA | `tail0` | 0 | 6064 | **`0x8CDD04 ldrb w1,[x1,#0xba]`**（in `0x8CDCD0`）；`and w0,(>0x14B3),w1` → `[x5+4]`/`[x5+8]`（`0x8CDD0C stp`） | 宽模式布尔与门（`W>5299`）；→ modeRecord+0x64/+0x68 | ◆读/◇义 |
| 0xBC | `tail1` | 0 | 72 | **无**（G2 到 0xB9 止） | = SDM24 8-wide out2 的第 7 项 **H=72** 的原位残留（非真 tail） | ◆ 无读者 |
| 0xBE | `tail2` | 0 | 0 | **无** | = SDM24 8-wide out2 的第 8 项 0 的残留 | ◆ 无读者 |
| 0x8B | 高字节(8A) | 0 | 0 | W `0x89B758/5C`→block+2；**E `0x8AF4DC`→blk2+2**；→DTO+0xADF2；L/P 不读 | 独立 flag（不是 8A 的高半）；无算术读者 | ◆读/○义 |
| 0x8D | 高字节(8C) | 1 | 0 | **`0x981528 ldrb w0,[sp,#0x5e]` → `0x98152C strb w0,[x19]`**（`0x981170`，caller `0x896F5C`）；门 arg2∈{0,2,3,8,14,16,21,22}（≤0x16）；低字节 8C 走 44B 门 | 独立 flag；写 modeRecord+0x12C；下游 ○ | ◆读/○义 |
| 0x8F | 高字节(8E) | 0 | 0 | **六家 G1 消费者无一读第 5 字节**（均只 ldrb 8A/8B/8C/8D/8E 的低 byte 各自） | 无读者 | ◆ 无读者 |
| 0x82 | `buf_h` | 1370 | 1370 | **`0x97C728 ldrh w16,[x1,#0x82]`** → `0x97C928 str w16,[sp,#0x120]` → plan+0x50 → `0x97C9B4 memcpy` → planB | TG plan 的 buf_h/Vtot 字段（=Vtot 1370）；与 Hwin `0x97C708` 同批 | ◆读/◇义 |

**「级」读法**：读点都是 ◆（逐指令）；「语义」的『area X/Y 原点』= ◇（由 tPdaf 同源 + 原生自洽推出），并不是有算术的已完成语义。
**未定 vs 已定**：`f0c/d1/f28/d2` 只列作对照（旧账已 ◆），本轮不再展开。

---

## 3. 逐题回答

### 3.1 `out1[0]=15` vs `out2[0]=13`（= X+2 vs X）：什么含义、谁读、做什么

**◆ 数字关系（native 全族）**：`tPdaf.X=13`、`tPdaf.IH=2` ⇒ `out2[0]=13=X`；`out1[0]=15=13+2=X+IH`。
- SDM13（APS-C 60p）：`tPdaf=(13,85,2,12)`，out1[0]=15、out2[0]=13 ✓
- SDM1（FULL 30p）：`tPdaf=(13,81,2,12)`，out1[0]=15、out2[0]=13 ✓（同源）
- SDM23（3:2）：out1[0]=15、out2[0]=13 ✓
- SDM24（S9 16:9 8-wide）：tPdaf=(13,235,2,4)、8-wide record `[15,8,4,1,0,6064,72,0]/[13,8,4,1,0,6064,72,0]` ⇒ 同样 15/13 ✓
⇒ 不是巧合的「X+2」，是 **out1 相对 out2 错开一个 IntervalH** 的两份 area 记录（同一 Y、同一 f0c/d1/f28/d2），读作「同组双 area 原点」最自然。**◇ 义 / ◆ 数**。

**◆ 读点（两条，都是纯搬运，无算术）**：
- `layerA 0x7F26F0`：`0x7F27C0 ldr w0,[x20,#4]` → `0x7F27C4 str w0,[x19,#0x3C]`；`0x7F2810`→`0x7F2814`→`x19+0x6C`；`0x7F27E8`→`0x7F27EC`→`x19+0x54`；`0x7F2838`→`0x7F283C`→`x19+0x84`。**全部只是 str，无 add/sub/udiv**。
- `0x714820` 把 block 原样拷进 DTO 头：`0x714878 ldr x3,[x19,#0x130]` → `0x71487C str x3,[x0,#0x1f0]`（x0=x2+0xAC00 ⇒ DTO+0xADF0）；第二块 → DTO+0xAE0C（memcpy @0x7148A4 起）。
- **pblm_pas 不读它们**（栈上 sp+0xb4/0xb6/0xc2/0xc4 无 load；只 0xb8/0xba/0xc6/0xc8/0xbe/0xc0 有 load）。
- **DTO 头的这两个位置没有读者**：`0x379AE0` stage A 只读 `0xADF8(f0c)`（`0x379CA4`）、`0xAE4C/0xAE54/0xAE5C/0xAE64`（hdr），`0x37AD4C` 读 `0xADE4`(recval0)。对 `0x2DF0/0x2DF4`（=ADF0/ADF4 经 +0x8000 基）的 imm 扫描 0 命中；`0xadf0/0xadf4` 的 mov/add 材料化只有 0x831D30 区（那是向 x20+0xACCC.. 的 **copy 终点**，不是读）。

**⇒ 回答「用来做什么」：app 内没有用它做任何事。** 它是「area 原点」的**描述符/记录字段**：写进 layerA 的描述符（x19+0x3C / 0x54 / 0x6C / 0x84）与 DTO 头，然后没有静态可证的下游。没有指令把它变成网格偏置，也无「选中格」偏移算术 → **H4（area 原点挪网格）在 app 层无链**（◇/○）。

### 3.2 `out1[1]=85=Y`：为什么等于 Y、用在哪

- **◆ 等值**：原生 7-wide SDM13：tPdaf.Y=85 = out1[1]=out2[1]=85；SDM1：81=81；SDM23：37=37。**SDM24 例外**：tPdaf.Y=235，但 8-wide 的 out1[1]=out2[1]=8（不是 235）——所以「out1[1]==Y」是 **原生 7-wide 族的写法**，不是跨族定律（旧 attribution 已注）。
- **◆ 读点（layerA）**：`0x7F27C8 ldr w0,[x20,#8]`→`0x7F27CC str w0,[x19,#0x40]`；`0x7F2818`→`0x7F281C`→`x19+0x70`；**+8A=1 支** `0x7F2B9C`→`0x7F2BA0`→`x19+0x30`。out2[1]：`0x7F27F0`→`0x7F27F4`→`x19+0x58`；`0x7F2840`→`0x7F2844`→`x19+0x88`。
- **◆ E1-B 是 +8A=0**：`0x7F2B68 ldr w0,[x20,#0x50]` → `0x7F2B6C str w0,[x19,#0x30]`——**x19+0x30 不是 out1[1] 而是 block+0x50（请求向量 word1）**；out1[1] 只在 x19+0x40 / x19+0x70 里。旧账「out1[1]→layerA x19+0x30」只在 SDM10-A（8A=1）成立。
- **语义（◇）**：area 记录的 Y 原点（= tPdaf 起点 Y 的副本）；layerA 把它原样存进描述符（+0x40/+0x70 一组 / +0x30 的一处特别分支），**无算术**。它与 out1[0] 配对，正是 §3.1 的两条 area 记录。**「为什么等于 Y」= 因为这一族把 tPdaf 的起点复制进两份 area 记录**；不是 Y 被算出来。
- **pblm_pas 不读 out1[1]（也不读 out2[1]）**。

### 3.3 tail0 / tail1 / tail2

**`0x8CDCD0` 的 tail0 用法（逐指令，◆）**：
```
0x8CDCF0  mov w0,#0x14B3
0x8CDCF4  ldr w2,[x4]          ; x4 = x22+8（0x896D74 add x10,x22,#8 → x4=x10）
0x8CDCF8  cmp w2,w0
0x8CDCFC  cset w0,hi           ; w0 = ([x4] > 0x14B3)
0x8CDD00  ldr x1,[x3,#8]        ; x3 = desc（x21）→ [x3+8] = SDM body
0x8CDD04  ldrb w1,[x1,#0xba]    ; tail0 低 byte（只 ldrb）
0x8CDD08  and w0,w0,w1
0x8CDD0C  stp w0,w0,[x5,#4]     ; [x5+4] = [x5+8] = flag
```
唯一 caller：`0x896D98 bl 0x8CDCD0`（在 record 构造器 `0x896D00` 内），args：x3=x21=desc、x4=x22+8、x5=x19+0x64（`modeRecord`）。⇒ 两个 flag 写 **modeRecord+0x64 / +0x68**。
**`[x4]` 是什么**：x22=arg3=`0x8CB2F0` 的 arg1=`x20`；其 `[x20+8]` 由 `0x89B0E0` 填：
`0x89B0FC ldp w23,w24,[x0]` → `0x89B104 add w22,w23,#3; and w22,~3` → `0x89B1B0 stp w22,w21,[x20,#8]`（w22=(W+3)&~3，w21=(H+3)&~3）。
⇒ **`[x4]` = 对齐后的 W**（把 0x89B0E0 的 16 B 几何 struct 第 3 个 word；第 4 个 word 是对齐 H）。
**◇ 义**：`0x14B3=5299` 介于 **APS-C Hwin 4164** 与 **FULL Hwin 6064（Hact）/6084（Hwin）** 之间 ⇒ 「只在宽（FULL）模式生效的 tail0 门」。**E1-B tail0=0 ⇒ flag=0（即使 W>5299）；SDM10-A tail0=6064≠0 ⇒ 宽模式下 flag=1**。这是 E1-B 与 SDM10-A 除 area 外的又一处行为级差（旧账只记「>0x14B3 时一位」，没认出 `w2` 是 W）。下游 modeRecord+0x64/+0x68 的读者未追（○）。
（另 `0x8CDC90` 是同一谓词的 early 版：`w0=[x20+8]`、`w1=(SDM+0xBA)`、`w2==0` → 返回 `(w0>0x14B3)&w1`；caller `0x8CB344`。）

**tail1=72（SDM10-A）是谁的**：**是 S9 SDM24 的 8-wide out2 记录第 7 项 H（0xBC=72）在 7-wide 框架里的原位残留**，不是真 tail，也无人读。
- SDM24 raw 0x9A..0xBF = `[6064,1138, 0, 15,8,4,1,0,6064,72,0, 13,8,4,1,0,6064,72,0]`，即 8-wide 二记录各 8 u16；第二记录 0xB0..0xBE = `[13,8,4,1,0,6064,72,0]` ⇒ **0xBA=6064=W、0xBC=72=H**。
- `build_361body.json` new_hex 的 0x9E..0xBF 与 SDM24 的 0x9E..0xBF **逐字节同**（361 只是原偏移拷入）；S5 7-wide 的 G2 只读 0x9E/0xAC 各 14 B（到 0xAB/0xB9），**0xBA..0xBF 落在 getter 之外** ⇒ tail0=6064，tail1=72 就这么被留下。
- SDM13/SDM1 原生 7-wide 的 tail=0（没有 8-wide 第 2 记录），A9b 的 8→7 换算显式把 tail 写 `[1,0,0]`（把 0xBC 的 72 丢掉）；A0 的 SDM10-A 是 361 底盘，所以保留 6064/72。
- **tail2=0**：S9 8-wide 的最后一个 0；无意义。
- 无读点：G2 不拷；`0x8CDCD0` 只读 0xBA；没有任何读 SDM+0xBC/+0xBE 的代码（在 SDM getter 路线上未见）。

### 3.4 0x9A / 0x9C：SDM10-A 的 6064/1138 是什么

- **◆ 值同源**：S9 SDM24 的 0x9A=6064=**Hact（0x3E）**、0x9C=1138=**Vwin（0x1A）**；SDM10-A 是 361 原样 ⇒ 这两个数还在。SDM13/SDM1/SDM23 的 7-wide 正文里 0x9A/0x9C=0（stock 0）。
- **◆ 读者**：S5 的 G2（0x9839B0）从 0x9E 起，**不读 0x9A/0x9C**；G1 也不读；`0x8CDCD0`、pblm、layerA 均不读。**app 内无 reader（imm 扫描未见 SDM 域读点）**。
- **◇ 义**：它们是 S9 8-wide 区块的两个「整区 W/H 前置」字段（在两条 8-wide 记录之前；值=Hact、Vwin）。S5 7-wide 把这两格改成「保留 0」。
- **所以不是 SDM10-A 独有**：SDM24 也有 6064/1138；「8-wide 残位」的准确说法 = 「8-wide 的前置 W/H，S5 7-wide getter 不读 ⇒ 残位」；SDM10-A 把它们带进来是因为 361 用 SDM24 原样 body。
- 不是「out 尺寸」：out 尺寸由 Hact×v=6064×3、Vact×v=1136×3 给；0x9A/0x9C = Hact(6064) / Vwin(1138)。

### 3.5 高字节 8B / 8D / 8F

**共同事实（◆）**：G1（0x983630）是**逐字节 `ldrb`** 8A,8B,8C,8D,8E → 5 字节。所有已定位消费者都是 **`ldrb` 某一字节**，**没有任何 `ldrh` 把 0x8A/0x8C/0x8E 当 u16 读**（逐指令核：`0x34D890`, `0x7F1BB4`, `0x896E84`, `0x89B748–75C`, `0x8AF4CC–E0`, `0x981528`）。⇒ 高字节是**独立 byte flag**，不是「16 位字段的高半」。

| 高字节 | 值 E1-B / SDM10-A | 读者（逐指令） | 去向 | 判 |
|---|---:|---|---|---|
| **8B**（8A 高） | 0 / 0 | W `0x89B744`（G1 到 sp+0x7c）→ `0x89B758 ldrb w0,[sp,#0x7d]` → `0x89B75C strb w0,[sp,#0x176]`=block+2；**E：`0x8AF4DC ldrb w0,[sp,#0x30]` → `0x8AF4E0 strb w0,[x19,#2]`**（blk2+2） | block+2 → H 拷 → **DTO+0xADF2**；layerA/P 不读；DTO 读点未见 | ◆读/○义 |
| **8D**（8C 高） | **1 / 0** | **`0x981170` 内 `0x981528 ldrb w0,[sp,#0x5e]` → `0x98152C strb w0,[x19]`**；caller `0x896F5C bl 0x981170`（x0=w20=0x896D00 的 arg2=w2，0..0x16，形似 eSM 下标；x1=x21=desc；x5=x19+0x12C=`modeRecord+0x12C`）；门 `0x98150C–1518`: arg2≤0x16 且 bit∈mask **0x0061410d**（{0,2,3,8,14,16,21,22}）才拷 | **modeRecord+0x12C** 的字节；下游 ○ | ◆读/○义 |
| **8F**（8E 高） | 0 / 0 | **无**：六家 G1 消费者分别读 8E（`0x34D890` sp+0x17、`0x7F1BB4` sp+0xa7、`0x89B748` sp+0x80、`0x8AF4CC` sp+0x33）、8A（`0x7F1C88`/`0x8AF4D4`）、8B（`0x89B758`/`0x8AF4DC`）、8C（`0x896E84`）、8D（`0x981528`）——**没有读第 5 字节的** | 无 | ◆ 无读者 |

**8C/8D 分辨**：低字节 `8C` = **44B PD 请求门**（`0x896E84 ldrb w4,[sp,#0xba]` 之后经 `0x8CDEC0` 写 `modeRecord+0xC5`；`0x8A5B94 ldrb w0,[x3,#1]` 早退）；E1-B 8C=1 开、SDM10-A 8C=0 关。**8D 只在 0x981170 一条链上被读**（此前「8D 消费者未定」作废，但语义仍 ○）。

### 3.6 `0x82`（=`Vtot2/buf_h` 1370）

- 读者（◆）：**`0x97C6B4`（TG plan builder）的同一批 SDM 查表**：`0x97C708 ldrh w10,[x1,#0x14]`(Hwin)、… `0x97C728 ldrh w16,[x1,#0x82]`；`0x97C928 str w16,[sp,#0x120]` → 0x98 B plan 的 +0x50 → `0x97C9B4 bl 0x10a4` memcpy → `planB=0x1_0FA66BB8`。
- 语义（◇）：与 Hwin 同批、体积/窗口高度（buf_h，=Vtot=1370、=Vstart+Vwin）——plan 的「buffer height」字段；不参与 pblm 门（pblm 不读 0x82）。E1-B=SDM10-A=1370（不是差）。

---

## 4. 结论、订正与边界

1. **B 块（0x9A..0xBF）在 E1-B 下是「静默」的**：它保留 SDM13 原值（area 全 0、0x9A/0x9C=0、tail=0、8B=0/8D=1/8F=0）；E1-B 下真正改分支/门的只有已定的 8A=0（layerA 分支）、8C=1（44B 门）、8E=1（门/状态机）。E1-B 下 layerA 走 `+8A=0` 分支（H=rectH/d1），**out1[5]/out1[6]/out2[6] 都不进 H**；pblm 的 8A=0 支只读 f0c/d1。**B 块这些未定字段在 E1-B 上没有任何算术后果**（8D 的 0x981170 拷贝在 arg2=0 时会被写，但 modeRecord+0x12C 下游未用）。 **〔级：◆ 读点 / ◇ 义〕**
2. **「X/Y 原点」= area 记录头，不是网格**：`out2[0]=X`、`out1[0]=X+IH`、`out1[1]=out2[1]=Y`（原生 7-wide 族）；只到 layerA 描述符与 DTO 头。**app 无 reader 把 DTO 头这两格读回** ⇒ 不改变 41×19 网格（H4 在 app 指令层无链）。SDM10-A 自己的 out1[1]=15、out2[0]=72 等本来就与 tPdaf 不自洽（旧账已记）。 **〔级：◆ 数 / ◇ 义 / ○ 因果〕**
3. **tail 的真义**：tail0 是「宽度>5299 才放行」的 tail0 布尔门（写 modeRecord+0x64/+0x68）；tail1=72/tail0=6064 是 SDM24 8-wide 第二记录 W/H（0xBA/0xBC）在 7-wide 框架里的残留（361 原样拷贝），无读者。**E1-B 的 tail0=0 让它这条 `w>5299` flag 为 0；SDM10-A 的 tail0=6064 为 1**（数值大小对布尔无关，两者非 0 等价）。 **〔级：◆ 读点 / ◇ 义〕**
4. **0x9A/0x9C 不是 SDM10-A 独有**：SDM24 原生=6064/1138=Hact/Vwin（8-wide 前置 W/H）；S5 getter 不读 ⇒ 残位；SDM13 stock=0。 **〔级：◆ / ◇〕**
5. **高字节是独立 byte flag**：8B→block+2/DTO+0xADF2（+E blk+2）；8D→modeRecord+0x12C（0x981170，位掩码 0x61410d）；8F 无读者。**8D 不是「无读者」——本轮找到 0x981528**（但语义仍 ○）。 **〔级：◆ 读点 / ○ 义〕**
6. **订正旧账**（详见 §0.2）：pblm 不读 out1[0]/out1[1]/out2[0]/out2[1]；pblm 不读 out2[5]/out2[6]；out2[5] 无全 app 读者；out1[1]→x19+0x30 仅 +8A=1；DTO 偏移成对 7×u32（0xADF0.. / 0xAE0C..），旧「DTO+0xADF0=flag1」错；8D 有读者（0x981528）。 **〔级：◇〕**
7. **边界（○）**：全部离线指令级；未跑 QEMU / Unicorn / 上机。§§3.1–3.5 的「语义」是字段语义/去向，不是行为因果；`modeRecord+0x64/+0x68`、`modeRecord+0x12C` 的下游未追（○）；DTO 头（除 f0c）是否有别核/硬件读，app 内不可见（○）；0x9A/0x9C 的「无 reader」是「SDM 域读点扫描未见」（可能仍有间接按指针访问）；`0x14B3` 门 = 对齐 W 是 ◇（0x89B0E0 的 w23 与 Hact 配对，定性为 W 是强推断）；`tail0` 语义「wide-only」= ◇，数值阈 5299 是直读。
8. **未做**：未重跑 `work/sdm23_geometry/check.py`（本轮纯静态读）；未改任何其它文件；没连相机。

---

### 附：本轮新引/复核的指令地址（file）

- G1 `0x983630`：`0x98363C–0x983660`（ldrb 8A..8E → strb [x1,+0..4]）
- G2 `0x9839B0`：`0x9839D4–0x9839EC`（memcpy 0xE @0x9E / @0xAC）
- W `0x89B560`：`0x89B744`(G1)、`0x89B76C`(G2)、`0x89B770/778/780/788/790/798/7A0/7A8/7B0/7B8/7C0/7C8`；`0x89B75C`(8B→block+2)；`0x89B790` 跳过 out1[4]、`0x89B7C0` 跳过 out2[4]
- L `0x7F26F0`：读 x20：`0x7F270C`(+1=8A)、`0x7F2714`(+c)、`0x7F2718`(+10)、`0x7F27C0`(+4)、`0x7F27C8`(+8)、`0x7F27E8`(+20)、`0x7F27F0`(+24)、`0x7F272C`(+28)、`0x7F2734`(+2c)、`0x7F2B7C`(+18,8A=1)、`0x7F2B84`(+34,8A=1)；写 x19：`0x7F27C4`(→3C)、`0x7F27CC`(→40)、`0x7F27EC`(→54)、`0x7F27F4`(→58)、`0x7F2814`(→6C)、`0x7F281C`(→70)、`0x7F283C`(→84)、`0x7F2844`(→88)；8A=0 支 `0x7F2B68→0x7F2B6C`(x19+30←block+50)、`0x7F2B70→0x7F2B74`(x19+38←block+58)
- P `0x7F1B60`：`0x7F1BB0`(G1→sp+0xa3)、`0x7F1BB4`(sp+0xa7=8E)、`0x7F1BF0`(G2→0xb4/0xc2)、`0x7F1BF8`(0xb8=f0c)、`0x7F1C00`(0xba=d1)、`0x7F1C08`(0xc6=f28)、`0x7F1C10`(0xc8=d2)、`0x7F1C88`(0xa3=8A)、`0x7F1C94`(0xbe=out1[5])、`0x7F1CAC`(0xc0=out1[6])、`0x7F1D28`/`0x7F1D30`(8A=0: b8/ba)
- H `0x714820`：`0x714878–0x714894`（qword×3+word → 0xADF0..0xAE0C）、`0x7148A4` memcpy 0x1C → 0xAE0C；`0x714864/6C` flag qword → 0xADE0/0xADE8
- stage A：`0x379C7C`(x1=DTO+0x8000)、`0x379CA4`(0x2df8=f0c)、`0x379CA8`(0x2e54)、`0x379CB4–CC8`(0xAE4C..)、`0x37AD4C`(0x2de4=recval0)
- tail0：`0x8CDCF0–0x8CDD0C`；caller `0x896D98`；args `0x896D74 add x10,x22,#8`；W 来自 `0x89B0FC/0x89B104/0x89B1B0`
- tail1 源：SDM24 raw 0xBA=6064/0xBC=72（`s9_sdm24_192.bin`）；361 new_hex 0x9E..0xBF 同；a9b new 起 0x9E 重排 `[15,8,4,1,0,6064,72, 13,8,4,1,0,6064,72, 1,0,0]`
- 8B：`0x8AF4CC–0x8AF4E0`（E）；`0x89B758/5C`（W）
- 8D：`0x98150C–0x98152C`、`0x981170` 入口、caller `0x896F5C`；`0x896F44 x5=x19+0x12C`
- 0x82：`0x97C728`、`0x97C928`、`0x97C9B4`；Hwin 同批 `0x97C708`
- 扫描口径：`0xAD00..0xAF00` 与（+0x8000 基的）`0x2D00..0x2F00` 的 AArch64 unsigned-imm load/store 全扫（`scan_imm.py` 口径，本轮 `/tmp/r11u/`），`0x2DF0/0x2DF4` 0 命中、`0x2DF8` 仅 0x379CA4；`0xADF0/0xADF4` 的 mov/add 材料化仅 0x831D30 区（作 copy 终点）。
