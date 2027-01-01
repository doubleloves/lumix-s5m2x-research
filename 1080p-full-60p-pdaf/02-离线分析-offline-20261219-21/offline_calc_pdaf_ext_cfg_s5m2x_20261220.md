# round11 · offline：S5M2X V2.7 `calc_pdaf_ext_cfg` / emb_pdaf / 8 字段清零 / 时序与 888B 载荷

> 2026-12-20 16:00–16:20｜子代理 `calc-pdaf-ext-cfg-s5m2x`｜**只读离线**：未连相机、未跑 QEMU/stage、未写 DRAM/NAND/EEPROM；**只写本文件**。
> 读：`external_s5m2_1080p_pdaf_s9port_report_20261220.md`、`offline_s9_whole_path_copy_20261220.md`、`offline_h_triad_mechanism_20261219.md`、`offline_t0_30_to_10_byte_plan_20261219.md`、`offline_t0_30_vs_t0_42_why_20261220.md`、`PATH_FULL_60P_20261220.md`、`WIN_CONFIG_20261219.md`、`offline_s9_af_flow_detail_20261218.md`、`offline_e1b_vs_sdm10a_attribution_20261219.md`。
> 新做：capstone 5.0.7 直读三个 app（S5M2X `work/compress_pr_app.bin`、S5M2 V3.7 `work/emus5m2x/app_v37.bin`、S9 V2.1 `work/s9unpack/extract/06_compress_pr.app.bin`）的整函数反汇编/逐指令比对、`+8A` 数据流追到调用者、TG/888B 指针表直读复算；clang 20 汇编 hook stub（字节级）。
> 口径：**file** = `work/compress_pr_app.bin` 偏移；**VA = file + 0x1_1CA36000**；**PA = VA + 0x3_00000000 = file + 0x4_1CA36000**。S5M2 V3.7 base `0x1_1CA36000`，S9 base `0x1_1C336000`（S9 地址本文件省 `0x1_` 前缀，如 0x11CB52710 = 0x1_11CB52710）。等级：◆ 直读/复算｜◇ 强推断｜○ 未证。
> 基线 sha256 前 16：S5M2X app `75a4946f2b762f0b`；S5M2 V3.7 app 见 `app_v37.bin`；S9 app 见 `06_compress_pr.app.bin`。

---

## 0. 一页纸（先看这屏）

### 0.1 四个问题的直接回答

| # | 问 | 答（一句话） | 据 |
|---|---|---|---|
| 1 | S5M2X 同源函数在哪？有没有 emb 分支 / 8 字段清零？ | **`0x1_1D2286F0`**（file `0x7F26F0`，全函数 `0x1_1D2286F0..0x1_1D228C64` = 0x578 B / **350 条**含 tail 冷块；唯一 `ret` @`0x1_1D228AD8`；=旧报告里的 layerA `0x7F26F0`）。**emb 分支有**（`0x1_1D228B7C`，与 S9 `0x11CB52BCC` 同构）；**8 字段清零没有**（S5M2X 与 S5M2 V3.7 逐指令同，和 V3.7 一样漏 S9 那条）。**→ 要补，hook 见 §4。** | ◆ 逐指令 |
| 2 | emb_pdaf flag 是哪个字段？ | **就是 SDM `+0x8A`**（byte）。数据流：`SDM+0x8a..0x8e` 经 `0x1_1D3B9630` 抄成 5 个 byte → `x20+1 = SDM+0x8A`（`x20+0 = SDM+0x8E` = PDAF enable，`x20+2 = SDM+0x8B`）→ 入口 `ldrb w3,[x20,#1]; str w3,[x19,#0x28]` → `cbz→普通分支`，`cmp #1→emb 分支`。**8A=1 → H0=H2=out1[6]=SDM+0xAA、H1=H3=out2[6]=SDM+0xB8；8A=0 → H=rectH//d1、rectH//d2。** | ◆ |
| 3 | S9 #19 / S5M2X `entry[38..41]` 的时序+888B 载荷在哪？ | S5M2X **TG 索表 = file `0x20C4870`**（VA `0x1_1EAF9870`，79×16B `{u32 sdm,u32 fps,u64 rec}`）。同号的 **idx38..41 = (sdm 11, 5994/5000/4795/4800)**，rec `0x20BDBD8/BB0/B60/B88`，ext 全 0。但 **1080p 48/50/60p 现走 T0[42..45]=18 → idx62..65 (sdm 18)**：rec `0x20BD7C8/7A0/750/778`，ext `0x11EAF6408/6090/59A0/5D18`（4×888B）。**S9 #19 的 4 组**：TG 索引 `0x20BFE60/E70/E90/E80` → rec `0x20B6390/368/318/340`，ext `0x20BC0E0/BBD68/BB678/BB9F0`（连续 4×0x378，file `0x20BB678..0x20BC458`）。 | ◆ |
| 4 | T0[42]=10 → SDM10-A 时自动用 SDM10-A 的 TG/载荷吗？ | **按 (sdm id, fps) 查 → 会换到 id10 的那套，但 id10 只有 `(10,5994)` 一条**（idx36→`0x20BDB38`：616/616/2600，line 200，**ext=0，无 888B 载荷**）；**(10,5000/4795/4800) 三条根本不在 TG 表里**。所以「只改 T0[42..45]=10」不会自动得到 4fps 时序+载荷：59.94 有时序无载荷，另三个 fps 无 TG 项。**要 4 套必须再加/改 TG 项并挂 ext。** | ◆ 表直读；查表键按旧报告+结构 |

### 0.2 三条硬结论（本轮新证）

- **◆ S5M2X 的 `calc_pdaf_ext_cfg` ≡ S5M2 V3.7 的（350/350 条 mnemonic 同；52 处差异全是地址/ADRP/BL 立即数，去立即数后 0 差）。S9 多出来的「emb→8 字段清零」S5M2X 也没有。** ⇒ 外部报告对 S5M2 V3.7 的「需后置 inline hook」结论，**逐字适用于 S5M2X V2.7**。
- **◆ 8 字段（输出 x19 的）偏移与外部报告完全一致**：`+0x4c,+0x50,+0x64,+0x68,+0x7c,+0x80,+0x94,+0x98`。S9 的清零点 = `0x11CB52CB8` 起 4 条 `stp wzr,wzr,[x19,#0x4c/#0x64/#0x7c/#0x94]`（每条清一对），条件在 `0x11CB528A8: ldr w3,[x19,#0x28]; cmp w3,#2; b.eq 0x11CB52CB8`。
- **◆ 缺的只是「emb=1 且全局闸 !=1」这一支**：三机都有 `ldrh w3,[x1,#0x1c10]; cmp #1; b.eq <全清 8 字段>`（S5M2X `0x1_1D228860→0x1_1D228C3C/C58`；S9 `0x11CB52894→0x11CB52C8C`）。全局 `*(u16*)(*(u64*)0x1_1D228C70+0x5c10)= 0x10F875C10`（三机同一个指针 `0x10F870000`）——**该闸==1 时，S5M2X 也会自己清零**，不缺；缺的是闸≠1 时 S9 用 `[x19+0x28]==2` 兜底的那条。
- **◆ 当前 T-D 态（`+8A=0, d1=d2=4 → H=284`）下 hook 是 no-op**（走普通分支，S9 同输入也写非零）。hook 只有切到 `+8A=1`（emb 路）才生效。

### 0.3 打分

| 项 | 分值 | 说明 |
|---|---:|---|
| 「S5M2X 同源函数 = `0x1_1D2286F0`、与 V3.7 同、缺 S9 清零」 | **9.5/10 ◆** | 逐指令比对 + 唯一 ret + 地址闭环 |
| 「SDM+0x8A=emb_pdaf（+0x8E=PDAF en）」 | **9/10 ◆** | 调用者 copy 链 + 分支 3 路全对上 |
| 「TG 索引 / ext=888B 载荷 / S9#19 四组地址」 | **8.5/10 ◆**（ext 语义 ◇） | 表结构、4 个 ext 彼此恰隔 0x378（连续 4×888） |
| 「hook 方案（§4 stub 已汇编并通过静态验证）」 | **8/10 ◆（未跑 Unicorn）** | 12 条主 stub=40 B，单出口；§4.3 给了 Unicorn 判据 |
| 「**只装 hook** 的收益」 | **1.5/10** | 现 T-D `+8A=0` → no-op；须配合 emb 路线 |
| 「走 S9 #19 式 emb 整套（+8A=1 + 4fps 时序 + 888B 载荷 + hook）」 | **3–4/10 ◇** | 需 4 条 TG 项/4 个 888B 载荷；且 `+8A=1` 的 H 三元组/area 仍未解决（旧 H=334 → 0% good） |
| 「改 T0[42..45]=10 并指望它自带 4fps 时序/载荷」 | **0.5/10 ✗**（本轮表直读判死） | id10 只有 5994 一条 TG，另 3 fps 无表项，ext=0 |

---

## 1. `calc_pdaf_ext_cfg` 同源函数：地址与逐指令对照

### 1.1 三机地址（◆）

| | S5M2X V2.7 | S5M2 V3.7（外部报告） | S9 V2.1 |
|---|---|---|---|
| 函数入口 VA | **`0x1_1D2286F0`** | `0x1_1D2123E0` | `0x11CB52710` |
| file | `0x7F26F0` | `0x7DC3E0` | `0x81C710` |
| 体长 | 全函数 `0x1_1D2286F0..0x1_1D228C64` = **0x578 B / 350 条**（含 tail 冷块+1 nop）；唯一 `ret` `0x1_1D228AD8` | 同左（`0x11D2123E0..0x11D212954`，0x578 B / 350 条）；ret `0x11D2127C8` | `0x11CB52710..0x11CB52D08`（含尾部冷块，0x5F8 B） |
| 别名 | 旧报告 layerA `0x7F26F0`（`offline_h_triad_mechanism` §1.1 的 `0x7F270C/0x7F2B28` 等全落此） | — | — |

**定位特征（可复现）**：找 4 条 `stp wzr,wzr,[x19,#0x4c/#0x64/#0x7c/#0x94]`（LE 字节 `7ffe0929 / 7ffe0c29 / 7ffe0f29 / 7ffe1229`）成簇；S5M2X 全镜像只有 `0x7F2C3C/40/58/5C` 一簇（另一处 `0xD0B580` 孤条）；往前找 `ldrb w3,[x20,#1]` + `str w3,[x1,#0x28]` 即函数入口。S5M2X 编址与旧 layerA 完全对上。

### 1.2 S5M2X ≡ S5M2 V3.7（350/350），都没有 S9 的补丁（◆）

把两函数**全段**（0x578 B，350 条，含 tail 冷块）逐条（mnemonic+op）比：**350/350 条 mnemonic 全等；52 处 op 差异全是立即数**（b/b.eq 目标、adrp 页、BL 目标、字面量 offset）——去掉立即数后 0 差。语义差异 = 0。

- 入口：`ldrb w3,[x20,#1]; str w3,[x1,#0x28]`（**raw** 值；S9 则是 `cset ne; add w0,w0,#1` → 1/2 → `str [x1,#0x28]`，把所有后续 `cbz/cmp` 换成 `cmp #1/#2`）。
- emb 分支：`0x1_1D228B7C`（=S9 `0x11CB52BCC`）逐条同：`ldr w0,[x20,#0x18]; str [x19,#0xc]; ldr w0,[x20,#0x34]; str [x19,#0x14]; … ldr w0,[x20,#8]; str [x19,#0x30]; ldr w0,[x20,#0x18]; str [x19,#0x38]; b 0x1_1D2287C0`。→ **「y_start=8 / 72 行」几何分支三机同构**（值来自输入 x20+8 / x20+0x18，即 SDM+0x8a=1 时走 out1[6]/out2[6]，见 §2.3）。
- 普通分支：`0x1_1D228B28`（=S9 `0x11CB52B78`）逐条同：`H0=rectH//d1`（x20+0x58 / x20+0x10）、`H1=rectH//d2`（x20+0x58 / x20+0x2c）。

### 1.3 S9 多出来的是什么（◆）

S9 在公共填充块之后（`0x11CB52894`）多一条路：

```
0x11CB52894  ldrh w3,[x1,#0x1c10]      ; 全局闸 g
0x11CB52898  cmp  w3,#1
0x11CB5289C  b.eq 0x11CB52C8C           ; g==1 → 清零路（三机都有）
0x11CB528A0  ldr w3,[x19,#0x28]         ; ① S9 新增：刚存的 raw(==SDM+8A)
0x11CB528A4  cmp w3,#2                  ;   S9 的 2 就是「emb_pdaf 生效」
0x11CB528A8  b.eq 0x11CB52CB8           ; → 8 字段全清
...
0x11CB52CB8  stp wzr,wzr,[x19,#0x4c]    ; ← 4×STP = 8 字段清零点
0x11CB52CBC  stp wzr,wzr,[x19,#0x64]
0x11CB52CC0  stp wzr,wzr,[x19,#0x7c]
0x11CB52CC4  stp wzr,wzr,[x19,#0x94]
0x11CB52CC8  b   #0x11CB52934           ; → 公共后段（[x19+0x2c]…）
```

> 外部报告写的 `0x11CB528A8→0x11CB52CC8` 就是这条：**比较在 8A8/A4，清零点在 CB8..CC4，出口 CC8**。

**S5M2X / V3.7 在 `0x1_1D228860` 处没有 `[x19+0x28]==2` 这条**：g!=1 时直接 `ldr w0,[x20,#0x40]; cmp #1; b.ls 0x1_1D228C3C`（G40 路），照常走 `0x1_1D228884..0x1_1D2288F0` 的「写非零」路。**S9 有、S5M2X 无**；`0x1_1D228C3C/C58` 的 g 闸三机同（S5M2 V3.7 `0x11D21292C/948`，S9 `0x11CB52C8C/CAC`）。

### 1.4 「写非零」是哪 8 个、写什么（◆）

S5M2X 在 `0x1_1D228878..0x1_1D2288F0`（=S5M2 V3.7 `0x11D212568..0x11D2125E0`）按两段写；S9 同段只在非 emb 时走：

| 段 | 触发 | 写 |
|---|---|---|
| 第一/二对 (+0x4c,+0x50,+0x64,+0x68) | `x20+0x40`（**G40**）>1 | `0x4c=f0c(x20+0xc)`、`0x50=2*f0c`、`0x64=f28(x20+0x28)`、`0x68=2*f28` |
| 第三/四对 (+0x7c,+0x80,+0x94,+0x98) | `x20+0x48`（**G48**）>1 | `0x7c=f0c`、`0x80=2*f0c`、`0x94=f28`、`0x98=2*f28` |

- 我们的 SDM10-A：`f0c=f28=4` → 写的是 `4,8,4,8`（**不是大数，但是非零**）。G40/G48 来自 **A4 表（`status+0xA0` 索引，10×5 u32，`0x1DF36CF8`）**：现态 G40=0 / G48=2（`offline_h_triad_mechanism` §1.1；`pdaf_other_modes`）→ **G48=2>1 → 第三、四对必被写成 4,8,4,8**。这正对得上外部报告「af_decimation>1 时写非零」。
- 三机的 g==1 路（`ldrh [x1,#0x1c10]==1`）都一样：`0x1_1D228C3C` 清 4c/64 → 再读一次 g → `0x1_1D228C58` 清 7c/94。**所以只有 g==0 时才会撞上缺失的逻辑**。
- **sanity：hook 之后的后段不再读 output 这 8 个字段**（◆ 全函数扫：`ldr … [x19,#0x4c/0x50/0x64/0x68/0x7c/0x80/0x94/0x98]` 在 0x1_1D2288F4 之后 0 命中；只有 `[x20,#0x4c/#0x50]` 的入参读，在 0x1_1D228AAC/AB4，是 input）。⇒ 后置清零安全，不会破坏后段计算。

---

## 2. emb_pdaf flag = SDM `+0x8A`（+0x8E=PDAF enable）

### 2.1 调用者把 SDM 5 个 byte 变成输入结构（◆）

`calc` 的两个 caller：`0x1_1D2D1818`（call @ `0x1_1D2D1814`，x0=sp+0x174）与 `0x1_1D2E9620`（x0=sp+0xd4）。它属于旧报告的 `0x89B560`「g_write」拼 0x5C 输入块（x20）。

在 caller 里（同构于 V3.7 `0x11D2BDEE8`）：
```
0x1_1D2D1744 bl 0x1_1D3AE2C0   ; 薄 veneer → 0x1_1D3B9630
0x1_1D3B9630: ldrb w2,[x0,#0x8a]; strb w2,[x1, #0]     ; SDM+8a → buf[0]
              ldrb w2,[x0,#0x8b]; strb w2,[x1, #1]
              ldrb w2,[x0,#0x8c]; strb w2,[x1, #2]
              ldrb w2,[x0,#0x8d]; strb w2,[x1, #3]
              ldrb w0,[x0,#0x8e]; strb w0,[x1, #4]
0x1_1D2D1748 ldrb w0,[sp,#0x80]; strb w0,[sp,#0x174]   ; x20+0 = buf[4] = SDM+0x8e
0x1_1D2D1750 ldrb w0,[sp,#0x7c]; strb w0,[sp,#0x175]   ; x20+1 = buf[0] = SDM+0x8a  ★
0x1_1D2D1758 ldrb w0,[sp,#0x7d]; strb w0,[sp,#0x176]   ; x20+2 = buf[1] = SDM+0x8b
```
（x0 = `[x19,#0x1b0]` = 当前 SDM body 指针；同一 caller 紧接 `bl 0x1_1D3AE300→0x1_1D3B99B0` 抄 SDM `+0x9e` 14B、`+0xac` 14B 两块 area → 输入 0x178 起。）

### 2.2 calc 里怎么用这 3 个 byte（◆）

- `x20+1 → [x19+0x28]`：`0x1_1D22870C ldrb w3,[x20,#1]; 0x1_1D228710 str w3,[x1,#0x28]`。
  - `0x1_1D2287A0 cbz w3 → 0x1_1D228B28`（普通：H=rectH//d1）;
  - `0x1_1D2287A4 cmp w3,#1; b.eq 0x1_1D228B7C`（**emb 分支**）;
  - 其它 → `0x1_1D2287AC mov w2,#0x41b; bl 0x1_1D3C1440`（打日志，再跌回公共块）。
  ⇒ **SDM+0x8A = 3 态枚举：0=非 emb（decimation），1=emb_pdaf，其它=非法**。
- `x20+0 → SDM+0x8e`：`0x1_1D228940 ldrb w1,[x20]; cbz → out[0..1] 留 0，否则 0x1_1D228948 strb w0(=1),[x19], strb w0,[x19,#1]`。⇒ **SDM+0x8E = PDAF enable（output[0]/[1]）**。`x20+0x44`→out[2]/[3] 同形（另一路 enable，字段未变）。
- `x20+2 → SDM+0x8b`：本函数没读；caller 留在输入 struct 里（○ 下游）。

### 2.3 「+8A 与 H」的关系（◆，与旧 `offline_h_triad_mechanism` §1.1 一致）

| | `+8A=1`（emb） | `+8A=0`（普通） |
|---|---|---|
| H0=H2 (`x19+0xc/0x1c`) | `x20+0x18` = **out1[6]**（SDM 0x9E 起第 6 个 u16 → SDM+0xAA） | `rectH // d1`（x20+0x58 / x20+0x10） |
| H1=H3 (`x19+0x14/0x24`) | `x20+0x34` = **out2[6]**（SDM+0xB8） | `rectH // d2`（x20+0x58 / x20+0x2c） |
| `x19+0x30` | `x20+8`（=SDM? y_start 8） | `x20+0x50` |
| `x19+0x38` | `out1[6]` | `rectH` |

- d1 = out1[3] = SDM **+0xA4**；d2 = out2[3] = SDM **+0xB2**（`WIN_CONFIG` triad 地址；0xA2=f0c，0xB0=f28）。
- **所以旧名「senStripNum / H source」→ 正式定名 `emb_pdaf`**：8A=1 时 H 取 out1[6]/out2[6]；8A=0 时 H=rectH//d1（`H=94`=1136//12；`H=284`=1136//4）。
- 旧 `offline_h_triad_mechanism` §4 已记：**8A 不只换 H 源**，还换 `PLAN+0x28/+0x30/+0x38`、d1/d2 副本、pblm 块数等。本轮从 calc 侧再证「8A=1 的 emb 分支还额外走 0x1_1D228B7C 几何拷贝」。

### 2.4 三体 `+8A` 值（◆ 复算 / 直读）

| 体 | sha16 | +8A | +8E | d1(+0xA4) | d2(+0xB2) | H |
|---|---:|---:|---:|---:|---:|---|
| **S9 #19**（SDM24）file `0x20BEE58` / VA `0x1_1E3F4E58` | `0d019f11feb68bc2` | **1** | **1** | 1 | 1 | 72（out1[6]，外部报告） |
| 我们 SDM10-A 原体（361+T0+A0） | `e4f644338eed1bc5` | **1** | 1 | 1 | 1 | 334（out1[6]） |
| triad（d1=d2=12, +8A=0） | `404b57d21db7ed56` | 0 | 1 | 12 | 12 | 94 |
| **T-D（当前，d1=d2=4, +8A=0）** | `1b66e18c3c2780ad` | **0** | 1 | 4 | 4 | 284 |
| SDM18 stock（T0[42..45]=18 路） | `9e1590d26aea2d22` | 0 | 0 | 0 | 0 | — |

> 注：S9 #19 的 `+8A/+8E` 是字节直读；`d1/d2=1`、`f0c/f28=4` 引 `offline_s9_whole_path_copy` §L1a 的字段映射（S9→S5 有 `+0x10` 4B 插入位移，**不能按同偏移直读 u16**，本轮未重做该映射）。H 的「72」= 外部报告的 out1[6]=72。
> 「我们 SDM10-A 原体 +8A=1」= `build_361body.json.new_hex`+T0+A0 重建（复算 `e4f64433…` 对上），**✓ 与题面一致**；T-D 下是 0。

**含义**：我们 12-19 的 T-D 成功态（`+8A=0`）**没走 emb 分支**——H 走的是 `rectH//d1` 的普通通路。若切回 `+8A=1`（把 H 源换回 out1[6]=334）就是旧 0% good 那个病；所以 **`+8A=1` 本身不是「更对」，它要和新的 emb 几何（out1[6]/out2[6]=72 等、S9#19 式 area）一起上**。外部报告的 S5M2 是直接把 desc[11] 内容换成 S9 #19 的 192B（含 out1[6]=72）——那才自洽。

---

## 3. 时序头 + 888B 传感器载荷（TG index / `ext`）

### 3.1 S5M2X 的「`entry[..]`」= TG 索引表 `0x20C4870`（◆）

- file `0x20C4870`（VA `0x1_1EAF9870`），**79 条 × 16 B `{u32 sdm, u32 fps, u64 rec}`**（S5M2X 的字段序；**S5M2 V3.7 同构、同序**，表在 VA `0x1_1EADAC00` / file `0x20A4C00`：`{u32 sdm,u32 fps,u64 rec}` — 外部报告说的 `entry[38..41].ptr = .E68..E98` 正是 `0x1_1EADAC00+38*16+8` 起 4 个 ptr，**对得上**）。
- ⚠ **交叉核对（与并行 `offline_s9_19_port_map_s5m2x_20261220.md` §1.3 的读法冲突，请以本行为准）**：该文把 S5M2 V3.7 TG 表 base 写成 file `0x20A4BF8`、entry 读成 `{u64 ptr,u32 id,u32 fps}`（idx38 ptr→`0x11EAD3EA0`）。本轮按「fps 标签 ↔ rec 算得 fps」对 79 条做一致性复验：**本读法（base `0x11EADAC00`，`{u32 id,u32 fps,u64 ptr}`，与 S5M2X 同序）72/74 一致**（2 例外=取整：11909→119.90、3467→35.02）；**ptr-first@0x11EADABF8 仅 14/74 一致**（idx38 ptr→0x11EAD3EA0 算 35.02≠59.94）。且外部报告 `entry[38..41].ptr=.E68..E98` 只有本读法成立（`0x11EADAC00+38*16+8=0x11EADAE68`）。⇒ **V3.7 的 4 个原 ptr = `0x11EAD3F68/3F40/3EF0/3F18`**（本报告读法）。该文 §1.3 的「我们 idx62..65」部分两边一致（`0x20C4C58/68/78/88` → `0x1_1EAF37C8/37A0/3750/3778`）。
- **同号 idx38..41（S5M2X）= (sdm 11, fps 5994/5000/4795/4800)**：rec `0x20BDBD8 / 0x20BDBB0 / 0x20BDB60 / 0x20BDB88`，字段 616/616/2600、625/625/3072、616/616/3250、625/625/3200，line 160，**ext 全 0**。**它的角色 = S5M2 V3.7 的 desc[11] 的 4 槽（也是 sdm 11）**——不是我们 1080p 的现路。
- **S5M2X 现 1080p 48/50/60p 路由的是 T0[42..45]=18**（`0x209E810`: 42=18,43=18,44=18,45=18；T3=5994/5000/4795/4800）→ **idx62..65 = (sdm 18, 4 fps)**：rec `0x20BD7C8 / 0x20BD7A0 / 0x20BD750 / 0x20BD778`，ext = **`0x11EAF6408 / 0x11EAF6090 / 0x11EAF59A0 / 0x11EAF5D18`**（file `0x20C0408 / 0x20C0090 / 0x20BF9A0 / 0x20BFD18`）。这 4 个 ext 排序后恰隔 `0x378`（`59A0→5D18→6090→6408`）→ **4×888B 连续载荷**（`0x1_1EAF59A0..0x1_1EAF6780`）。
- **T0[42..45]=10 → id10 的 TG 项**：TG 表里 sdm=10 只有 3 条：idx35 (10,2997)→`0x20BDAE8`、**idx36 (10,5994)→`0x20BDB38`**、idx37 (10,3467)→`0x20BDB10`。**没有 (10,5000)/(10,4795)/(10,4800)；现有 3 条的 ext 全 0。**
  ⇒ 这就是「T0[42]=10 自动用 SDM10-A 的 TG/载荷」的准确答案：**（a）按 id 查表 → 会换 id10；（b）id10 只有 59.94 一条有 timing，且无 ext 载荷**。
  ⇒ 若要学外部 S5M2「换 desc[11] body + 重指 4 个 entry.ptr」：**我们的等价操作不是改 T0[42]=10**，而是 **原地改 SDM18 body（id 18）+ 重指 idx62..65 的 4 个 .ptr → S9#19 时序头/载荷**（T0[42..45] 保持 18，既有 `eSM42→SDM18` 不变量不变，避开 fatal 家族）。此即 PATH_FULL_60P Step 4（N3）的扩大版。

### 3.2 S9 #19 的 4 组 timing 头 + 888B 载荷（◆）

S9 TG 索引项（`0x20BFE60/E70/E90/E80` 一带，`{u32 sdm,u32 fps,u64 rec}`）：
| fps | index addr | TG rec file (VA) | clock/flags/HD/HD2/VD/f2/line | ext (file) → 888B |
|---:|---|---|---|---|
| 5994 | 0x20BFE60 | `0x20B6390` (`0x1_1E3EC390`) | 96000/0/851/869/1882/0/200 | `0x11E3F20E0` → **0x20BC0E0** |
| 5000 | 0x20BFE70 | `0x20B6368` | 96000/0/854/1062/2248/0/200 | `0x11E3F1D68` → **0x20BBD68** |
| 4800 | 0x20BFE80 | `0x20B6340` | 96000/0/851/1001/2350/0/200 | `0x11E3F19F0` → **0x20BB9F0** |
| 4795 | 0x20BFE90 | `0x20B6318` | 96000/0/857/905/2336/0/200 | `0x11E3F1678` → **0x20BB678** |
（record 结构 40B：`0x00 u32 clock; 0x04 u32 flags; 0x08 u16 HD; 0x0a u16 HD2; 0x0c u32 VD; 0x10 u32 f2; 0x14 u32 linebase; 0x18 u64 ext; 0x20 u32 0x10000; 0x24 u32 0`）

- **888B 载荷**：4 个 ext 指向的目标**恰好连续 4×0x378**：`0x20BB678..0x20BC458`（先 4795 → 4800 → 5000 → 5994），**ext[i+1]-ext[i]=0x378** 三次都成立。⇒ 外部报告「4×888B 传感器寄存器载荷」到指针级对上（◆）；载荷内容本身未逐字节解（◇，按外报）。
- （S5M2X 的 SDM18 ext 4 块亦同构：`0x1_1EAF59A0..0x1_1EAF6780`。）

### 3.3 我们现 TG 头 vs S9 #19 的差（◆）

| 字段 | **S5M2X TG(10,5994)** `0x20BDB38` | S5M2X 现路 TG(18,5994) `0x20BD7C8` | **S9 TG(24,5994)** `0x20B6390` |
|---|---:|---:|---:|
| clock / flags | 96000 / 0 | 96000 / 0 | 96000 / 0 |
| HD / HD2 | 616 / 616 | 616 / 616 | **851 / 869** |
| VD | 2600 | 2600 | **1882** |
| f2 | 0 | 0 | 0 |
| linebase | **200**（361 改；stock **320**） | 200 | 200 |
| ext | **0** | 0x11EAF6408（888B） | 0x11E3F20E0（888B） |
| 算得 fps | 59.94 | 59.94 | 59.94 |

- 50/48/47.95：**S5M2X id10 无表项**（只有 5994）；g 同 fps 的 S5M2X id18 头 = 625/625/3072、616/616/3250、625/625/3200（line 200）；S9 #19 = 854/1062/2248、857/905/2336、851/1001/2350（line 200）。
- 结论：**S9 的 4 个 TG 头与 S5 自域（616/616/2600 系）完全不同（HD/HD2/VD 全部差）→ 不可搬数值**（旧结论一致）。若照外部 S5M2 的做法，要**整块 clone S9 的 4 个 40B 头 + 4×888B 载荷**（不是搬数值算），并把 **TG 项 .ptr 重指**到 clone。
- 用我们的 id10 头（616/616/2600）当 SDM10-A 的 59.94 时序，**与 SDM18 stock 的 TG 头逐值同**（只差 ext 有无）→ 单看时序不是问题；**缺的是「50/48/47.95 的 3 个项」和「ext 载荷」**。

---

## 4. Hook 方案（给 `emb_pdaf=1` 用；S5M2X 缺 S9 8 字段清零）

### 4.1 选址（推荐：函数唯一出口、后置）

函数只有**一个 `ret`**：`0x1_1D228AD0 ldp x21,x30,[sp,#0x10]` / `0x1_1D228AD4 ldp x19,x20,[sp],#0x20` / `0x1_1D228AD8 ret`。
**在 `0x1_1D228AD0` 处下钩**（此时 `x19`=out、`x20`=in 仍在，尚未 pop；sp 仍是 `x19/x20` 的保存帧）：把该 4B 替换为 `b cave`。cave 里做「按需清零 → 复现原 2 条 epilogue → ret」。

- **cave**：零洞 `0x1_1CA37BA8..0x1CA39168`（file **0x1BA8**，zero-run 实为 0x1B78..0x3168，5616B；旧 M1 曾用 `0x1CA37BA8`，**当前 S6 栈无占用**；写前读回应全 0 5,616 B）。取 **0x1_1CA37BA8** 作 stub 起点（8 对齐，file 0x1BA8）。**`b` 距离 `0x11D228AD0→0x11CA37BA8` = −0x7F0F28（−8.32MB，在 ±128MB 内）**。
- 分支字：**`0x17E03C36`**（LE bytes **`36 3C E0 17`**）；capstone 回验：`0x11d228ad0: b #0x11ca37ba8` ✓。
- **只改 1 条指令（4B）+ 写 40B stub**；当前 T-D (`+8A=0`) 下 stub 的 `b.ne` 立即跳 restore → 行为 = 原厂 → **可先无痛装上**；写的是 DRAM 内 app 代码（与 S6 栈写数据同类）；**取指可见性同既有栈前提，本轮未在模拟器验**（旧 §㊻ 的 p5 坑提醒：模拟器上运行期改 code 未必可见；真机/stage 冷写后应可见——○）。

### 4.2 stub（12 条 = 40B；clang `--target=aarch64-none-elf` 汇编，逐字回验）

```
; 0x1_1CA37BA8  (file 0x1BA8)  — 从 0x1_1D228AD0 的 b 跳入
0x1_1CA37BA8  ldrb w3,[x20,#1]      ; = SDM+0x8A（等价于 ldr w3,[x19,#0x28]; cmp #1）
0x1_1CA37BAC  cmp  w3,#1
0x1_1CA37BB0  b.ne .Lrestore        ; → +0x1c
0x1_1CA37BB4  stp wzr,wzr,[x19,#0x4c]; 0x4c/0x50
0x1_1CA37BB8  stp wzr,wzr,[x19,#0x64]; 0x64/0x68
0x1_1CA37BBC  stp wzr,wzr,[x19,#0x7c]; 0x7c/0x80
0x1_1CA37BC0  stp wzr,wzr,[x19,#0x94]; 0x94/0x98
.Lrestore:
0x1_1CA37BC4  ldp x21,x30,[sp,#0x10]   ; 原 0x1_1D228AD0
0x1_1CA37BC8  ldp x19,x20,[sp],#0x20   ; 原 0x1_1D228AD4
0x1_1CA37BCC  ret                        ; 原 0x1_1D228AD8
```

**u32（LE file bytes）**：
`83 06 40 39 | 7f 04 00 71 | a1 00 00 54 | 7f fe 09 29 | 7f fe 0c 29 | 7f fe 0f 29 | 7f fe 12 29 | f5 7b 41 a9 | f3 53 c2 a8 | c0 03 5f d6`
→ 40 B 全串：`830640397f040071a10000547ffe09297ffe0c297ffe0f297ffe1229f57b41a9f353c2a8c0035fd6`
（`stp` 四条与 S9 `0x11CB52CB8..CC4` 的 4 字 **逐字节同** `7ffe0929 7ffe0c29 7ffe0f29 7ffe1229` ✓）。

- **为什么在 epilogue 而不是入口**：入口 hook 需保存 x0/x1 再复刻 prologue/回跳；S9 的补丁在原函数**后段**才生效，**后段不读这 8 个字段**（§1.4 ◆）→ 后置清零与 S9 输出比特等价；唯一出口 → 没有「漏钩的另一条 return」。
- **等价性**：S9 的 `[x19,#0x28]==2` ⇔ 我们 `[x20,#1]==1`（因 350 条同构，`str w3,[x1,#0x28]` 就在入口，raw 值），断言二者同值。
- **不做条件化 g**：S9 的 g==1 路也清 8 字段（已清）；g==0 才需这 4 条。stub 对 emb 无条件清 = 覆盖两者；对非 emb 不碰（保留 S5M2X 原厂 decimation 写，与 S9 非 emb 同）。
- **不动 g 闸字、不动 f0c/f28**。
- 需要 `+8A=1` 且 `G48=2` 时才有可观测差异：未装 hook → out `0x7c/0x80/0x94/0x98 = 4/8/4/8`（`f0c=f28=4`）；装 hook → 全 0。

### 4.3 Unicorn 可测 stub 伪码（测「stub 逻辑」,不测取指）

```
map: VA 区[0x1_1CA37B000..+0x1000] 读 stub；stack page
x19 = OUT (0x100 B，预填 0xA5)
x20 = IN  (0x60 B: IN[1]=1, IN[0x40]=0 (G40), IN[0x48]=2 (G48), IN[0xc]=4, IN[0x28]=4)
sp  = STACK ; [sp]=fake x19/x20 ; [sp+0x10]=fake x21/x30
emu_start(0x1_1CA37BA8, 0x1_1CA37BD0)         # 直接跑 stub
assert all(OUT[o:o+4] == b'\0'*4 for o in (0x4c,0x50,0x64,0x68,0x7c,0x80,0x94,0x98))
# 负臂：IN[1]=0（OUT 8 字段预填 0x5A）→ 重跑 → OUT 仍 0x5A（stub 不碰）
# 正臂2：IN[1]=1 且 OUT 8 字段预填 0x5A → 期望全 0 （确认是清零不是跳过）
```
真函数级（可选）：把整段 app 映射到 `0x1_1CA36000` + 全局字面量，对 `0x1_1D2286F0(x20=合成 0x5C 块, x19=OUT)` 跑，然后比较 **S9 `0x11CB52710` 对同输入输出**：装 hook 后两者 out 8 字段相同（且可选比全 0x110B）。
`x19+0x28` 的 S9 判据可由「输入 +8A=1 → 输出 +0x28=1」代换（在同构前提上已对）。

### 4.4 判据

| 判据 | 期望（装 hook） | 区分 |
|---|---|---|
| (a) 静态 | `0x1_1D228AD0` 读回 `36 3C E0 17`；cave 读回上面 40B；`b` 反解→0x1CA37BA8 | 没写/写错 |
| (b) Unicorn 正臂 (`IN[1]=1`, G48=2, f0c=f28=4) | `x19` 8 字段 **全 0**；对照无 hook 应为 `4/8/4/8`（0x7c..0x98） | 没触发/没生效 |
| (c) Unicorn 负臂 (`IN[1]=0`) | 8 字段与无 hook 逐字节同（`0x4c..0x68=0`, `0x7c..0x98=4,8,4,8`） | hook 误伤非 emb |
| (d) 同输入比 S9 | 8 字段与 S9 跑同输入**逐字同**（全 0） | 等价的最终判据 |
| (e) 真机 | 先保证 `+8A=1` 的整套（H/area/时序/888B）上；hook 装/不装只差这 8 字段；若无差异 = +8A 没到 1 或 G48≤1 | — |
| (f) 回滚 | 只 2 处：`0x1_1D228AD0 ← a9 41 7b f5`（原 `ldp x21,x30,[sp,#0x10]`，LE `f57b41a9`） | — |

---

## 5. 结论 / 变更清单 / 打分

### 5.1 结论（对 lead）

1. **同源函数 = `0x1_1D2286F0`（VA；file 0x7F26F0；=旧 layerA 0x7F26F0）**，全函数 350 条（0x578 B）、唯一 ret。**与 S5M2 V3.7 完全同；emb 分支有；S9 的「emb→8 字段清零」没有。**
2. **SDM+0x8A 就是 emb_pdaf 标志**（+0x8E=PDAF enable）。`+8A=1 → H=out1[6]/out2[6]`、`+8A=0 → H=rectH//d1`（d1=SDM+0xA4, d2=0xB2）——旧名 senStripNum 可弃。**现 T-D = 8A=0 → 不走 emb**。若切 8A=1，除了 H 变 334 还有伴生字段（旧 h_triad §4）；要与 S9#19 式 out1[6]=72/84 的整套配套。
3. **8 字段 = out +0x4c/0x50/0x64/0x68/0x7c/0x80/0x94/0x98；S9 在 0x11CB52CB8 用 4 条 `stp wzr,wzr,[x19,#…]` 清**（条件 0x11CB528A8 `[x19+0x28]==2`）。S5M2X 无该支。**要补 → §4 的 40B stub + 1 条 `b`（0x1_1D228AD0 → 0x1_1CA37BA8）**。**现在 = no-op，可预装**。
4. **时序/888B**：S5M2X TG 表 `0x20C4870`（`{u32 sdm,u32 fps,u64 rec}`）。同号 idx38..41 是 **sdm 11** 的 4fps（rec 0x20BDBD8…、ext 0）——S5M2 V3.7 的 desc[11] 同型；**现 1080p 路由的 4 个项是 idx62..65（sdm 18）**（rec 0x20BD7C8…，ext 是 4×888B）。**T0[42..45]=10 只给 59.94 一条 TG（0x20BDB38，ext=0），另 3 fps 无表项** ⇒ **只改 T0[42] 得不到 4fps 时序/载荷**。要仿外部 S5M2：**保 T0=18、原地把 SDM18 body 换 SDM10-A 等价体 + 重指 idx62..65 的 .ptr 到 4 个 S9#19 时序头 + 4×888B 载荷**（不是改 T0[42]=10）。

### 5.2 变更清单（本轮只报告，不执行；供下一轮）

| # | 项 | 位置（VA/PA/file） | 原 → 新 | 备注 |
|---|---|---|---|---|
| H1 | **hook `b`** | `0x1_1D228AD0` / PA `0x4_1D228AD0` / file `0x7F2AD0` | `a9 41 7b f5`（`ldp x21,x30,[sp,#0x10]`）→ `36 3c e0 17` | `b 0x1_1CA37BA8`；**T-D 下 no-op** |
| H2 | **cave stub** | `0x1_1CA37BA8` / PA `0x4_1CA37BA8` / file `0x1BA8` | 40B：`830640397f040071a10000547ffe09297ffe0c297ffe0f297ffe1229f57b41a9f353c2a8c0035fd6` | 写前验 5616B 零；**非当前 S6 栈占用** |
| H3 | （仅当走 emb）`+8A=1` | SDM10-A +0x8A = file `0x20C3FEA` / VA `0x1_1EAF9FEA` / PA `0x4_1EAF9FEA` | 0→1（或按 S9#19 整套） | 单改 = 旧 H=334 病；**不建议单打** |
| H4 | （仅当走 4fps 全包）`idx62..65 .ptr` | idx62 @ file `0x20C4C50`；4 个 `.ptr` 字段 = file `0x20C4C58/68/78/88`（VA `0x1_1EAFAC58/…68/…78/…88`） | 4×改为 S9#19 时序头 clone；并挂 4×888B 载荷 | **不是 T0[42]=10**；保持 T0[42..45]=18 |
| R1 | 回滚 | `0x1_1D228AD0` 写回 `a9 41 7b f5` | — | 立即回原厂 |

### 5.3 下一步建议（按性价比）

1. **先离线 Unicorn**：§4.3 的 stub 正/负臂（0 相机成本）。
2. **把 hook 当 emb 路线的「必带件」**：它本身不改变当前成功态（T-D +8A=0）；是否上机 = 0 风险。
3. **若要验 S9#19 式**：先做「**SDM18 原地**（T0 不动）+ 4 条 TG .ptr 重指 + 4×888B 载荷 clone」——绕开 `eSM42→SDM≠18` 的 fatal 家族（外部 S5M2 没碰身份，只换同槽内容）；**不要**再单打 `T0[42]=10`。
4. 若坚持 `T0[42..45]=10`：必须另加 `(10,5000/4795/4800)` 3 条 TG 项 + 给 4 条 `(10,fps)` 挂 ext（60p 的 `0x20BDB38` 现 ext=0）；不补则 50/48/47.95 无时序可查。

---

## 6. 复算（可复跑核心断言）

```python
import struct, hashlib
b  = open("work/compress_pr_app.bin","rb").read(); B = 0x11CA36000
s9 = open("work/s9unpack/extract/06_compress_pr.app.bin","rb").read(); S9B = 0x11C336000

# 1) 函数：入口 0x11D2286F0(file 0x7F26F0)，单 ret @0x11D228AD8
assert b[0x7F26F0:0x7F26F8] == bytes.fromhex("f353bea9f57b01a9")   # stp x19,x20 / stp x21,x30
assert b[0x7F26F0:0x7F2AD8+4].count(bytes.fromhex("c0035fd6")) == 1
assert [b[0x7F2C3C+o:0x7F2C40+o].hex() for o in (0,4,0x1c,0x20)] == ["7ffe0929","7ffe0c29","7ffe0f29","7ffe1229"]  # 8-字段零 (4×STP, 分两段)
# 2) TG 索引 0x20C4870：{u32 sdm,u32 fps,u64 rec}
tg = lambda i: struct.unpack_from('<IIQ', b, 0x20C4870 + i*16)
assert tg(38)[:2] == (11,5994) and tg(38)[2] == 0x11EAF3BD8
assert tg(62)[:2] == (18,5994) and tg(62)[2] == 0x11EAF37C8
assert tg(36)[:2] == (10,5994) and tg(36)[2] == 0x11EAF3B38
#   18@5994: 616/616/2600 line200 ext 0x11EAF6408 ; 10@5994: 616/616/2600 line 320(stock;361→200) ext 0
r18 = struct.unpack_from('<IIHHIIIQII', b, tg(62)[2]-B); assert (r18[2],r18[3],r18[4],r18[6],r18[7])==(616,616,2600,200,0x11EAF6408)
r10 = struct.unpack_from('<IIHHIIIQII', b, tg(36)[2]-B); assert (r10[2],r10[3],r10[4],r10[6],r10[7])==(616,616,2600,320,0)
assert sorted([r18[7], struct.unpack_from('<IIHHIIIQII',b,tg(64)[2]-B)[7], struct.unpack_from('<IIHHIIIQII',b,tg(63)[2]-B)[7], struct.unpack_from('<IIHHIIIQII',b,tg(65)[2]-B)[7]]) == [0x11EAF59A0,0x11EAF5D18,0x11EAF6090,0x11EAF6408]
# 3) S9 #19 4 个 TG 头（5994/5000/4800/4795） + ext（各自 ext[i+1]-ext[i]==0x378）
for fo,sd in [(0x20B6390,851),(0x20B6368,854),(0x20B6340,851),(0x20B6318,857)]:
    v = struct.unpack_from('<IIHHIIIQII', s9, fo); assert v[2]==sd and v[6]==200
assert [struct.unpack_from('<IIHHIIIQII',s9,f)[7] for f in (0x20B6390,0x20B6368,0x20B6340,0x20B6318)] == [0x11E3F20E0,0x11E3F1D68,0x11E3F19F0,0x11E3F1678]
assert 0x11E3F20E0-0x11E3F1D68 == 0x11E3F1D68-0x11E3F19F0 == 0x11E3F19F0-0x11E3F1678 == 0x378
# 4) SDM10-A → triad → T-D  sha16
base = bytearray.fromhex(__import__("json").load(open("work/a12w_sdm10/build_361body.json"))["descs"][0]["new_hex"])
for o,v in [(0xA2,4),(0xA4,1),(0xB0,4),(0xB2,1),(0xA8,6064),(0xAA,334),(0xB8,334)]: struct.pack_into('<H',base,o,v)
assert hashlib.sha256(base).hexdigest()[:16]=="e4f644338eed1bc5" and base[0x8a]==1
td = bytearray(base); struct.pack_into('<H',td,0xA4,4); struct.pack_into('<H',td,0xB2,4); td[0x8a]=0
assert hashlib.sha256(td).hexdigest()[:16]=="1b66e18c3c2780ad" and td[0x8a]==0
# 5) hook 字：b 0x11D228AD0 -> 0x11CA37BA8 = 0x17E03C36 ; stub 40B 见 §4.2
assert (0x14000000 | (((0x11CA37BA8-0x11D228AD0)>>2) & 0x3ffffff)).to_bytes(4,'little').hex()=="363ce017"
```

### 局限（诚实）

- **未跑 Unicorn**：stub 只做了 clang 汇编+capstone 回验（字节/分支/jump target）；**没有实测内存图**（§4.3 是伪码）。
- **ext=888B 载荷**：只到「4 个 ext 目标恰隔 0x378、连续 4 块」的指针算术 + 外部报告口径（◇）；**没解内容**、没与 S5M2 V3.7 的 888B 做逐字节对（本轮未查 V3.7 载荷块地址）。
- **G40/G48 来源**：引旧报告（A4 表 status+0xA0；G40=0/G48=2），本轮未重跑那条；**「af_decimation」的精确对应是 G40/G48，不是 d1/d2**（d1/d2 是 SDM 的 0xA4/0xB2，H 除数）。
- **`0x10F875C10` 全局闸**语义 ○（三机同址/同指针 0x10F870000，未追写者）。
- S9 的 `out1/out2` 8×u16 与 S5 的逐字段映射未重做（引旧报告「已逐字段同」）。
