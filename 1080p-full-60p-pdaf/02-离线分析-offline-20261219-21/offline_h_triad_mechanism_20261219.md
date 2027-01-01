# round11 · offline：H 三元组凭什么有效？——`d1=d2=12, +8A=0 → H=94` 的消费者复查

> 2026-12-19 22:51–23:10｜子代理 `h-triad-mechanism`｜**只读离线**：未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM；**只写本文件** `work/round11/offline_h_triad_mechanism_20261219.md`。
> 读：`offline_sdm13_shape_mechanism_20261219.md`、`offline_working_config_commonality_20261219.md`、`offline_e1b_vs_sdm10a_attribution_20261219.md`、`offline_tpdaf_44b_mechanism_20261219.md`、`offline_e1_sdm13_window_enlarge_20261219.md`、`offline_sdm11_mode2_detail_20261218.md`、`offline_h1v3_family_newchain_20261218.md`、`30p_vs_60p.md`、`WIN_CONFIG_20261219.md`、`ONCAMERA_PLAN_20261219.md`、`b2_reassess.md`。
> 新做：capstone 5.0.7 逐指令复读 `work/compress_pr_app.bin`（V2.7，sha256 前 16 `75a4946f2b762f0b`，**file 口径**）；用 `work/sdm23_geometry/{check,pas}.py`＋`work/pdaf_window_replay/replay.py` 的 Unicorn 夹具**回放** `0x7F1B60` 与 `0x89B724→0x89D300→0x8CBDA0` 全链（合成输入，不碰设备）。
> 复算 body：SDM10-A = `work/a12w_sdm10/build_361body.json` new_hex + T0 4 u16 + A0 3 u16 → sha16 **`e4f644338eed1bc5`**；**triad body** = 同 body 只改 `0xA4=12, 0xB2=12, 0x8A=0` → sha16 **`404b57d21db7ed56`**（本轮新算）。
> 级：**◆** 直读/逐指令/回放/纯算术｜**◇** 强推断｜**○** 未证｜**✗** 已证伪。评分是编者主观。

---

## 0. 一页纸（先看这屏）

1. **◆ 回放先对上题面**：triad body 只改 3 字段 → layerA `H0..H3=94`、`w26=0x5E000`、`plan` 四相 `(W,H)=(1516,94)×2,(505,94)×2`、`PROFILE sizes=144384/144384/48128/48128`、`CTX+0x240=0x5E000`；基线 SDM10-A = `334 / 0x14E000 / (1516,334) / 513024…`。**同一套回放，门/产品两边都过**（见 §2、§3）。

2. **◆ 先纠旧表述：「H 只进容量门 / 510 门 / plan，之后没有读者」把 `plan` 当成了终点，错了。** `plan` 本身就是**下游载荷**：
   - **`calc_in` 形结构（`0x8CBDA0` 填的 0x120 B `OUT`）** 的每相位条目 `0x88+0x20i`：`+0x14=valid_width`（1516/1516/505/505）、**`+0x18=valid_height`=H_i（334→94）**、`+0x10=lineoffset`（1536/1536/512/512）、`+0x08=数据指针`；另把 `PLAN+0x28` 起 0x78 B 原样搬到 `OUT+0x0C`。字段名与 `calc_in->pas_valid_size_pix[i].width/height`、`calc_res->pas_data_size_byte[i]`、`pas_lineoffset_byte[i]` 逐项对得上（dump 字符串 0x1D1AA8A / 0x1D1D7FC 一带）。
   - **`w26=Σ stride·H`** 经 `0x89D300→0x89ED34` 的 `0x89AD40`（通用「余量 ≥ 需求」比较器）**不是 4 MiB 常量**，余量是 ring 槽预算（0x400000/槽）；两臂都过，**不是开关**。
   - **`pblm_pas 0x7F1B60` 是第二个 H 消费者（旧报告只把它当「一致门」）**：它输出到 `record+0x7E8`，其中 `+0x24..+0x40` 是 4 份 `(block_num_h=190, block_num_v=(H+1)>>1)`，`+0x44..+0x60` 是 4 份 `(8,2)`——**块尺寸 8×2、块数 = ceil(W0/8)×ceil(H/2)**。triad 把 **167→47**；`0x7F1D08` 的「510 门」其实是对 `w28=(H+1)>>1` 做 `w28−2≤0xFD` ⇒ **`block_num_v≤255`**（=H≤510）的 u8 范围门。**H 是通过「块数」进 PBLM 的**。

3. **◆ d1/d2 的读者全表（capstone 复核）**：只有 **layerA `0x7F26F0`**（`+8A=0`: `0x7F2B30/0x7F2B40` udiv → H）和 **`pblm_pas 0x7F1B60`**（一致门 `0x7F1C00/0x7F1C10`；`+8A=0` 支 `0x7F1D38`=`4000/d1`、`0x7F1D64`=`rectH/d1`；`+8A=1` 支 `0x7F1CB4`=`out1[6]/d1`）。此外 d1/d2 只作为**副本**写进 `plan`（`+0x48/+0x60/+0x78/+0x90` 及 `0xb4/0xd0` 两个 0x1C 块内的 `0xc0/0xdc` → 又被 `0x8CBDA0` 搬进 `OUT+0x2C/+0x44/+0x5C/+0x74` 等，1→12）。**代码中没有「d1 与 tPdaf.IV0 自洽」的检查**（triad 的 IV0 仍=4 也照样 work）——所谓「自洽式」只是观察。

4. **◆ +8A 的读者也只有两处**：layerA `0x7F270C`→`0x7F27A0`（=0→`0x7F2B28` 除数支，=1→`0x7F2B7C` 直取支）与 pblm_pas `0x7F1C90`（`sp+0xA3`）=0→`0x7F1D28` 支，=1→`0x7F1C94` 支。**它除换 H 源外还改了一串别的字段**（回放差，◆）：`PLAN+0x28` 1→0、`+0x30` 15→0、`+0x38` 334→1136（8A=1 写 out1[6]，8A=0 写 rectH）、d1/d2 副本 1→12、pblm 块数 167→47。**所以 triad 不是「纯 H」**（见 §4 的 T-A′）。

5. **◆ 两道门都不是开关（求证完毕）**：**510 门**：334→165✓、94→45✓（`Check.run` 回放：SDM10-A `('pass',334)`、triad `('pass',94)`；H=510→pass、H=511→`range`（height 取 6120/6132））；**容量门**：`0x14E000`=1,368,064(32.6% of 4 MiB) 与 `0x5E000`=385,024(9.2%) 都 ≤ 槽 0x400000，`0x89D300` 回放两臂的 `filtered/final` 标志均 `1111`、`product` 均出；基线旧日志 fentry 611/product 611 也早证过它过。**两个门不改任何分支行为，只是放行。**

6. **◆ 44B / tPdaf 在 triad 里仍然死**：triad 没动 `tPdaf=(13,235,2,4,0)`、未动 `+8C=0x0100` ⇒ `+0xC5=0` ⇒ `0x8A5B94` 早退、`0xA13770` 不调用；`0x896D00` 的 44B 内容也不读 d1/d2。**tPdaf/44B 彻底不是因**（triad 跑在它关着的情况下）。

7. **✗ 「7-wide 原生自洽」也不是必要条件**：triad 后 SDM10-A 仍是「拼装体」：`tPdaf.Y=235 / IV0=4`、`+8C=0`、`out1[1]=15`、`out2[0]=72`、8-wide 残位都在，仍 99% 收敛 ⇒ 旧「一套自洽几何」的归因退场，**剩下的唯一量级候选就是 H 及其分支伴生量**。

8. **◇ 最可能（M1，5.5/10）**：**H = 4 张 phase 平面（PAS）的竖直有效尺寸 / PBLM 块数**；H=334 是从 SDM23 3:2 档（1336/4）借来的值，与 16:9 的 1136 窗不配（1136/334=3.40，既非 d1 也非 IV0）；H=94=`rectH//d1`=1136//12 是 7-wide 16:9 该有的行数 ⇒ `calc_in` 的 `pas_valid_size_pix.height`、`pas_data_size_byte`（513024→144384）、相位数据指针布局（差 1536·240 等）与 PBLM `block_num_v`（167→47）同步回到自洽档。**「H 是因为把竖直有效尺寸/块数写对了才有效」**，不是容量门，也不是「每格更多样本」（每格样本反而少 3.55×）。

9. **◇ 备选（M2，2.5/10）**：**+8A=0 支路的伴生字段**才是因——`PLAN+0x38` out1[6]→rectH(334→1136)、`PLAN+0x30` 15→0、d1/d2 副本→12、`pblm_pas` 本地 H 从 out1[6]/d1 变 rectH/d1。只有 T-A′（只改 out1[6]/out2[6]→94、保持 +8A=1/d1=1）能分开。**T-A′ 没做过**（旧 T-A 一直未上机）。

10. **◇ 读/枪（下次上机，详见 §5）**：0 写先读 **triad 态 T2 全场 41×19（s16/valid）+ element 直方图**（E1-B 的 T2 是宽场 median 587 而 s98=5，所以别把「场平」当前提）；再读 **`calc_in` 的每相位 height=94 / size=144384 / 指针** 与 **pblm 块数 190×47**。1 变量枪 **T-A′（H-only：out1[6]/out2[6] 334→94，+8A=1,d1=d2=1）** 与 **T-C（d1/d2 only 1→12，+8A=1 → H 仍 334、pblm 本地 H=27）**；T-A′ 阳 ⇒ H 数值本身就够（M1）；T-A′ 阴而 triad 阳 ⇒ 8A=0 支路伴生量（M2）。**T-D：d1=d2=4,+8A=0 → H=284** 判「必须 =rectH/d1」还是「94 这个数」。

11. **打分**：M1（H 是 PAS valid height/块数）**5.5/10 ◇**｜M2（8A=0 支路的其它字段）**2.5/10 ◇**｜M3（w26 改数据指针布局→读错块）**1.5/10 ○**（基址 CTX+0x238 未变、仅偏移按 H 移位；本质仍属 M1）｜M4（容量门/510 门开关）**0.5/10 ✗**｜M5（tPdaf/44B）**0/10 ✗**｜M6（7-wide 自洽）**0/10 ✗**。

---

## 1. 逐消费者：H / w26 / d1 / d2 / +8A 从哪进、往哪去

### 1.1 layerA `0x7F26F0` → PLAN（`x19`，0x110 B 量级）——◆

- 输入 desc `x20`（由 `0x89B560`「g_write」把 SDM 7-wide area / 8A / flags 拼成 0x5C 块）：`[x20+1]=+8A`、`[x20+0x10]=d1`、`[x20+0x2c]=d2`、`[x20+0x18]=out1[6]`、`[x20+0x34]=out2[6]`、`[x20+0x54]=rectW(6064)`、`[x20+0x58]=rectH(1136)`、`[x20+0xc]=f0c(4)`、`[x20+0x28]=f28(4)`、`[x20+0x40]=G40=0`、`[x20+0x48]=G48=2`。
- `0x7F270C ldrb w3,[x20,#1]`（=+8A）→ `0x7F27A0 cbz w3` / `cmp #1`：
  - **8A=0** (`0x7F2B28–0x7F2B78`)：`H0=H2=rectH//d1`（`0x7F2B30`）→ `x19+0xc/0x1c`；`H1=H3=rectH//d2`（`0x7F2B40`）→ `x19+0x14/0x24`；`[x20+0x50]`→`x19+0x30`；**rectH→`x19+0x38`**。
  - **8A=1** (`0x7F2B7C–0x7F2BAC`)：`H0=H2=out1[6]`、`H1=H3=out2[6]`；`[x20+8]`→`x19+0x30`；**out1[6]→`x19+0x38`**。
- W 四份（两臂共用 `0x7F2714–0x7F2780`）：`W0=W1=rectW/((G40+1)·f0c)=1516`、`W2=W3=rectW/((G48+1)·f0c)=505`；`0x7F2704 str wzr,[x1,#4]`；`0x7F2708 str 1,[x1,#0xa8]`。
- d1/d2 副本：`0x7F27E0/0x7F2808`→`x19+0x48/+0x60`；`0x7F2830/0x7F2858`→`+0x78/+0x90`；`0x7F2A6C/0x7F2A88` 两个 `memcpy(0x1C)`（`x19+0xB4←x20+4`、`x19+0xD0←x20+0x20`）把 d1/d2 再抄进 `+0xC0/+0xDC`。
- 输出字段 = `PLAN`：`+8` 起 8×u32 就是 **`(W0,H0,W1,H1,W2,H2,W3,H3)`**（回放里 `pas.py` 的 `dims=read(PLAN+8,'8I')` 直接读它）。

### 1.2 `PLAN` 的消费者 1：`0x89B2C0`/`0x89D300` 容量与 ring ——◆

- `0x89D300`（`0x89D318–0x89D33C`）对 4 个 enabled 相位累加 `[x19+0x88+4i]`（= `PROFILE` sizes）得 **w26**；`0x89D348 cbnz w2 → 0x89ECF0`。
- `0x89ECF0`：`0x8A7F90(x0=x19+0x238, x1=x19+0x240, …)` 把**余量**填进 `x19+0x240`（`0x8A7600` 池子入口，ring 槽 size=0x400000；README：8 槽 × 0x400000 全注册）；随后 `0x89ED34 bl 0x89AD40(w0=w26, x1=flag, x2=x19+0x238, x3=x19+0x240)`。
- **`0x89AD40` 全文只有 9 条指令（◆）**：`if [x2]!=0 && [x3]>=w0: return；else 清 [x1]=0、[x2]=0、[x3]=0`。**没有 4 MiB 字面量**；阈值来自 `[x3]`（ring 预算）。两臂 `w26`（0x14E000 / 0x5E000）都远小于 0x400000；`0x89D300` 回放两臂 `final=1111`，故**不是开关**。
- 回放 diff（◆）：`CTX+0x240`：0x14E000→0x5E000（= w26）；`CTX+0x238`（ring 数据基址）**不变**。`PROFILE+0x88..0x94`（4 个 size）：[513024,513024,171008,171008]→[144384,144384,48128,48128]；`+0x98..` strides [1536,1536,512,512] 不变。

### 1.3 `PLAN` 的消费者 2：`0x8CBDA0` fill builder → `OUT`（`calc_in` 形，0x120 B）——◆

`0x8CBDA0(w0=…, w1=&rect, w2=PROFILE, w3=0, w4=CTX+0x238, w5=PLAN, w6=OUT)`：`memset(OUT,0,0x120)`；`OUT[0]=rectW 6064`、`OUT[4]=rectH 1136`；`OUT+0xC ← PLAN+0x28` 的 **0x78 B**（`0x8CBE98 memcpy`）；然后 4 个相位条目 `entry_i=OUT+0x88+0x20i`：
`entry+0x00=PLAN+4(0)`、`entry+0x08=数据指针`、`entry+0x10=lineoffset（1536/1536/512/512）`、`entry+0x14=width（1516/1516/505/505）`、**`entry+0x18=height=H_i`**。指针是**同一基址上的累加**：`P0=base`，`P1=P0+1536·H`，`P2=P1+512·H`…（回放值：`OUT+0x90=0x06000000`；`0xB0/0xD0/0xF0` 基线 `0x0607D400/0x060FA800/0x06124400` → triad `0x06023400/0x06046800/0x06052400`；**基址不变，只按 H 挪**）。
- 字段名与 `calc_in->pas_valid_size_pix[i].width/height`、`calc_res->pas_data_size_byte[i]` / `pas_lineoffset_byte[i]` 的 dump 字符串逐项吻合（`calc_in` 结构 dump，file 0x1D1AA8A 起）。
- **所以「H 只到 plan」= 说反了：plan 就是 4 相位 valid size / 数据布局 / PBLM 块数的源头。**

### 1.4 第二个 H 消费者：`pblm_pas 0x7F1B60`（旧文只当它是闸）——◆

- 入口门：`+8E!=0`（`0x7F1BB4`）；`f0c/d1/f28/d2` 非零且 `f0c==f28 ∧ d1==d2`（`0x7F1BF8/0x7F1C00/0x7F1C08/0x7F1C10/0x7F1C18`）——**baseline 1=1、triad 12=12 都过**（不是差别）。
- 分支 `0x7F1C90 ldrb w0,[sp,#0xa3]` = +8A：
  - **8A=1**：`0x7F1C94–0x7F1CB8`：`w26=out1[5]/(f0c·(recval0+1))=1516`、`w22=out1[5]/(f28·(recval1+1))=505`、`w23=out1[6]/d1`（=334/d1）。
  - **8A=0**：`0x7F1D28–0x7F1D64`：`w26=6000/(f0c(rec0+1))=1516`、`w22=6000/(f0c(rec1+1))=505`、`w23=4000/d1`（=333）、**`w27=rectH/d1`（=94）**。
  - 汇合 `0x7F1CC4`：`w21=(w26+7)>>3=190`、`w20=(w22+7)>>3=64`、**`w28=(w27+1)>>1`**；范围门 `w21−2≤0xFD`、`w20−2≤0xFD`、`w28−2≤0xFD`（`0x7F1D08` 失败 ⇒ log `0x10A`，直接 return，不写输出）⇒ **w28≤255 ⇔ H≤510**。
  - 输出块 `0x7F1F3C–0x7F2268` 写进 `record = x19+0x7E8`：`+0x24..0x40`=4 份 `(w21, w28)`=基线 `(190,167)`×4 → triad `(190,47)`×4；`+0x44..0x60`=4 份 `(8,2)`（块尺寸）；`+0x68/+0x70/+0x78/+0x80` 两个 buffer 指针；`+0x88=0x40003FFF`；`+0x90`=「块表与上次是否不同」的 dirty 标志（**回放里两臂首次都是 1**，之前看到的 1→0 是复用同一 Unicorn 实例的假象，**不是** triad 效应）。
  - 输出是 4 相位块数 = **block_num_h `ceil(1516/8)=190` × block_num_v `ceil(H/2)`**，8×2 块；triad 把行块数 167→47、`w23` 333… 等局部量全改。
- `record` 由 `0x896D00` 构（stride 0x1B88，0..0x43 数组，基址指针在 file 0x897078）。`0x7F1B60` 的输出**消费者尚未追到**（○；`0x713580` 的 45×76 job / 41×19 block 是另一条固定路径，不含这些块数）。

### 1.5 44B / tPdaf / 一致门：triad 后都没变——◆

- `0x896D00` 的 44B 模板只取 SDM `+0x90..+0x98`（tPdaf）与 `+0x8C` 门候选；**不读 d1/d2/8A**。
- triad：`+8C u16=0x0100`（未动）→ `+0xC5=0`（0x8CDEC0 路线）→ `0x8A5B94` 早退 → `0xA1DE20/0xA13770` 不调用。**44B 不算因**（这条由 triad 自己证：它关着也 99%）。
- `0x7F1B60` 一致门两者都过；`0x7F1D08` range 门两者都过。
- 无任何 `d1 == tPdaf.IV0` 比较指令；triad 的 IV0 仍=4、d1=12「不自洽」而 work ⇒ 自洽式不是程序条件。

---

## 2. 回放差分：triad 到底改了哪些量（◆，Unicorn 合成输入）

体：SDM10-A（`e4f64433…`）vs triad（`404b57d2…`）；`0x89B724`→`0x89D300`→`0x8CBDA0` 全链；`steps=(0,2)`、rect=6064×1136、ring slot=needed。

| 对象 | 字段 | SDM10-A | triad（d1=d2=12,+8A=0） |
|---|---:|---:|---:|
| PLAN | `+0xc/+0x14/+0x1c/+0x24` = H0..H3 | 334 | **94** |
| PLAN | `+0x28` = +8A | 1 | 0 |
| PLAN | `+0x30`（8A=1: x20[8]; 8A=0: x20[0x50]） | 15 | 0 |
| PLAN | `+0x38`（8A=1: out1[6]; 8A=0: rectH） | 334 | **1136** |
| PLAN | `+0x48/+0x60/+0x78/+0x90/+0xc0/+0xdc` = d1/d2 副本 | 1 | 12 |
| PROFILE | `+0x88..0x94` sizes | 513024,513024,171008,171008 | **144384,144384,48128,48128** |
| PROFILE | `+0x98..0xa4` strides | 1536,1536,512,512 | 同（不变） |
| CTX | `+0x240` = w26 | 0x14E000 | **0x5E000** |
| CTX | `+0x238` ring 数据基址 | — | 同（不变） |
| OUT(calc_in) | `+0x00/+0x04` rect | 6064/1136 | 同 |
| OUT | `+0xc` =8A；`+0x14`=15→0；`+0x1c`=334→**1136**；`+0x2c/+0x44/+0x5c/+0x74` d1/d2 副本 1→12 | — | — |
| OUT entries | `+0xa0/c0/e0/100` = height H_i | 334×4 | **94×4** |
| OUT entries | `+0x98/b8/d8/f8` = lineoffset（1536/1536/512/512） | 同 | 同 |
| OUT entries | `+0x9c/bc/dc/fc` = width（1516/1516/505/505） | 同 | 同 |
| OUT entries | 数据指针 `+0x90/b0/d0/f0` | 0x06000000/0x0607D400/0x060FA800/0x06124400 | 0x06000000/**0x06023400/0x06046800/0x06052400** |
| pblm_pas 输出 | record+0x7E8 `+0x28/+0x30/+0x38/+0x40`（block_num_v） | 167 | **47** |
| pblm_pas 输出 | record+0x7E8 `+0x24/+0x2C/+0x34/+0x3C`（block_num_h） | 190 | 190 |
| pblm_pas `Check` | (kind=14) | `('pass',334)` | `('pass',94)` |

> 读法：**H 不是「只多一个数」，而是 4 相位 valid_height、4 个 data size、4 个数据指针、PBLM block_num_v 一起动**。同一批回放里 `filtered=final=1111`、`product` 两臂都出 ⇒ 容量/门/产品链都过。

---

## 3. 假说清单 + 判据（排序，含打分）

| # | 假说 | 讲法 | 支持 | 反证/缺口 | 判 |
|---|---|---|---|---|---:|
| **M1** | **H = PAS valid height / PBLM 块数** | H=334 是 SDM23 3:2 的 1336/4 借值，配 16:9 的 1136 窗不配（1136/334=3.40）；H=94=1136//12 回到 7-wide 该有的行数 ⇒ `calc_in.pas_valid_size_pix[i].height=94`、size 144384、指针按 94 排、block_num_v=47 | 唯一随「行」的量级差；回放把下游 valid height/size/指针/块数全对上；原生 7-wide 全族 `H=rectH//d1`；同 16:9 的 S9 原生 H=72 也同量级 | **app 内仍无 H/PAS→45×76 PBLM 41×19 的直接指令边**（PBLM 入口的 45×76 是写死/硬件回报）；「H=94 使场平」前提未测（E1-B T2 median 587 仍 99.6%） | **5.5/10 ◇** |
| **M2** | **8A=0 支路伴生量**（非 H） | `PLAN+0x38` 334→1136（out1[6]→rectH）、`+0x30` 15→0、d1 副本 1→12、pblm 本地 H 由 out1[6]/d1 改 rectH/d1、`w23` 333、w21/w28 同变 | 三字段同时翻两个分支；triad 的 0x38/0x30 变化旧报告从未单测 | 不能解释为什么「差不多同量级」的 d1/d2→H 会区分 0% vs 100%；若无 H 只改 0x38 未见机制 | 2.5/10 ◇ |
| **M3** | **w26 改数据指针布局** | w26 变 3.55× → 4 相位数据指针间距变（1536·240 等）→ PBLM 读到的「哪块内存」不同 | 回放确认指针确实按 H 移位（◆）；同基址 | 基址没变、只按 H 移位；本质是 M1 的结果，不是独立因 | 1.5/10 ○ |
| **M4** | 容量门 / 510 门开关 | 334 与 94 都在门内；`0x89AD40` 是通用 budget 比较器（阈值=ring 槽 0x400000）；`Check` 回放两臂 `pass`；基线旧日志 fentry 611 也过 | — | **已证伪**（两门都过） | **0.5/10 ✗** |
| **M5** | tPdaf / 44B | triad 没开 44B（+8C 仍 0，+0xC5=0，0xA13770 不调），tPdaf 仍 235/4 | — | **已证伪**（关着也 99%） | **0/10 ✗** |
| **M6** | 7-wide 自洽（d1=IV0 等） | triad 仍 IV0=4/d1=12、out1[1]=15、out2[0]=72、area 8-wide | — | **已证伪**：自洽不是必要；代码里也没有 IV0==d1 比较 | **0/10 ✗** |

**最可能 = M1**（H 把 4 相位 valid_height/size/指针 + PBLM 行块数从「SDM23 3:2 借来的 334」改回「1136//12 的 94」）。**但仍是 ◇**：app 里没有 H→P̄ 的指令链，只能经 PAS 硬件/PBLM 侧的「valid 高度/块数」；**而且 T-A′ 没做，无法把「H 数值」与「8A=0 支路伴生字段」分开。**

### 3.1 建议的判别枪（一次一变量，回滚=写回/拔电）

| 枪 | 改什么（SDM10-A 底座） | 回读/预期 | 阴阳判 |
|---|---|---|---|
| **T-A′（最优先，H-only）** | `0x4_1EAFA00A`(out1[6])`/0x4_1EAFA018`(out2[6])：334→**94**；**保持 +8A=1、d1=d2=1** | H=94、w26=0x5E000、plan (1516,94)；pblm `pass` 94；**但 plan+0x38 仍 94、+0x30=15、d1 副本=1** | **阳** ⇒ H 数值本身足够（M1）；**阴** ⇒ 8A=0 支路伴生量/ d1=12（M2） |
| **T-C（d1/d2-only）** | `0x4_1EAFA004`/`0x4_1EAFA012`：1→12（**+8A=1**、out1[6] 保持 334） | H 仍 334；pblm 本地 `w23=334/12=27`、w28=14；d1 副本=12 | 阳 ⇒ d1 有 H 以外的消费者；阴 ⇒ d1 只在 `8A=0` 支路/自洽里起作用 |
| **T-D（H=284）** | `d1=d2=4` + `+8A=0` ⇒ H=1136//4=**284** | 门内、w26=0x11C000 | 阳 ⇒ 「必须是 rectH/d1 的自洽值」；阴 ⇒ 94 这个数值/量级特定（罕见，需另找） |
| **T-E（反证 44B）** | triad + `+8C u16 0x0100→0x0101` | 44B 门候选开（+0xC5 待读） | 若掉锁 ⇒ 44B 必要（与 triad 直接冲突，说明是组合）；不掉 ⇒ 再次确认无关（预期） |
| 负对照（可选） | `d1=d2=1`+`+8A=0` ⇒ H=1136 | 510 门/容量门应挂（0x10A，w26=0x470000） | 验证 510/容量门的失败路径确实是「挂」——但**不是**本问题的开关 |

---

## 4. 下次上机读什么能证（0 写优先）

1. **triad 态 T2 全场 41×19（s16 + valid + bit）**：SDM10-A 基线 valid median 333、E1-B（H=94）T2 是**宽场 median≈587 却 s98=5 99.6%** ⇒ 别把「场平」当前提。**若 triad 的 T2 仍宽 ⇒ H 改的是「选格/valid 池」而不是场**；若 triad T2 真的塌到 ~0 ⇒ H 改 P̄ 本身（M1 的强形态）。同步读 `element 直方图`（w11/v6/G3/v8、nb7c/nelem）：valid 池/通过率有没有变。

2. **`calc_in`（`0x8CBDA0` 的 OUT）的现场值**（这是 M1 的直接判据）：4 相位 `valid_width=1516/1516/505/505`、`valid_height=94`、`lineoffset=1536/1536/512/512`、`data_size=144384/144384/48128/48128`、`data_ptr` 间隔 1536·94 / 512·94；对照基线 334 系。**若现场仍写 334 而 triad 已 work ⇒ M1 直接死**。

3. **`pblm_pas` 输出（record+0x7E8，`0x896D00` 构，stride 0x1B88）**：`+0x24..0x40` 的 `(block_num_h=190, block_num_v=47)`、`+0x44..0x60`=8/2；基线 167。查 `0x7F1D08` 无 0x10A。

4. **`w26=0x5E000`、`CTX+0x240`、`f_entry/product` 计数**：确认 chain 全过（预期 product 611 类）。**同时确认 `+0xC5=0`（44B 未发）**，以把 44B 彻底钉死。

5. 若可读：`PLAN+0x38` 是否为 1136、`+0x30` 是否 0、`PLAN+0x48` 是否 12——用于判 M2 的伴生量（回放已给期望值）。

**判读顺序**：先读 2（`calc_in` 的 height 是否真=94）→ 再读 1（T2/直方图）→ 再读 3（块数）。只有第 1 条（T2）能回答「为什么 s98=5」（场平还是选格）；第 2 条回答「H 的值到底进了谁」。

---

## 5. 结论 + 边界

1. **◆ 语义**：H 不是只有「容量门/510 门」这两个不敏感的门；**H 的真下游 = layerA PLAN → 4 相位 valid_height/数据大小/数据指针 → `calc_in` 的 `pas_valid_size_pix[i].height`、`pas_data_size_byte[i]`、`pas_lineoffset_byte[i]`；以及 `pblm_pas` 的 `block_num_v=(H+1)>>1`（167→47，块 8×2，`block_num_h=190` 不变）**。所谓「plan (1516,94)」= 4 张 phase 平面的 `(W_i,H_i)`：`(1516,94)/(1516,94)/(505,94)/(505,94)`，由 `0x8CBDA0` 填进 `calc_in`，并由 `0x89D300` 求和成 `w26` 做槽预算检查。
2. **◆ 不是开关**：510 门（H≤510）/ 4 MiB budget 门（实际是 ring 槽 0x400000 的余量比较，`0x89AD40` 无字面量）两臂都过；44B（+8C=0→+0xC5=0）仍关；triad 仍带 tPdaf 235/4、area 8-wide、`+7C=0` 等「不自洽」——**「7-wide 自洽」不是必要条件**。
3. **◇ 最可能（5.5/10）**：**H=94=1136//12 是 7-wide 16:9 该有的「PAS 竖直有效行数 / PBLM 行块数」**；H=334 是 SDM23 3:2 的 `1336/4` 借值、与 1136 窗不配（1136/334=3.40）。triad 实际是把 `pas_valid_size_pix.height`、4 相位 size/指针、`block_num_v` 一起搬回自洽档——**「H 对了」不是「样本更多」**（每 41×19 格相位样本 183 vs 650，少 3.55×，旧方向反的结论仍成立）。
4. **未决（必须留的 ○）**：app 内无 H→P̄（41×19/2×4 分组/一致簇）的直接指令链；`pblm_pas` 输出的消费者未定位；**「H 数值」与「8A=0 支路伴生量」未被单变量分开**（T-A′ 未做）。成功可能只因 `+8A=0` 支路伴生的其它字段（M2，2.5/10）。
5. **下一步**：先 0 写读 §4.2 的 `calc_in` 三个字段 + §4.1 的 T2 全场；再打 **T-A′**（只 out1[6]/out2[6]→94，+8A=1/d1=1）与 **T-C**（只 d1=d2→12，+8A=1）；**T-A′ 阴 + triad 阳** ⇒ 转 M2（8A=0 支路伴生量）。
6. **边界（○）**：全部静态+Unicorn 合成回放（`Check`/`pas` 夹具）、**未连相机**；回放初值用的是夹具合成的 ring slot=needed（不是现场余量）；pblm 输出字段的「block_num_h/v、8×2」是按数值+门限反推的**语义标签**（◇）；`0x90` dirty 标志的 1→0 是复用同一 Unicorn 实例的假象，已剔除；`d1/d2` 的 6 个 PLAN 副本、`0x8AF4B0`（第三个 `0x978300` 调用者，把 7-wide area 拷到另一结构）去向未追（○）；评分主观；**只写这一份文件**。

---

### 附：复核地址（file）
- layerA：`0x7F26F0`；`0x7F270C`(+8A)、`0x7F27A0`分支、`0x7F2B28–0x7F2B64`(8A=0 H)、`0x7F2B7C–0x7F2BAC`(8A=1 H)、`0x7F27E0/0x7F2808`(d1/d2 副本)、`0x7F2A6C/0x7F2A88`(0x1C memcpy)。
- plan/capacity：`0x89B724`(层A 调用者)、`0x89B818 bl 0x7F26F0`、`0x89B2C0`、`0x89D300`(w26 求和 `0x89D318–0x89D33C`)、`0x89ECF0`、`0x89ED34 bl 0x89AD40`、`0x8A7F90`→`0x8A7600`、`0x89AD40`(9 条指令)、`0x8CBDA0`(fill builder；`0x8CBE98` `memcpy PLAN+0x28,0x78`；`0x8CBE04` 相位条目循环；`0x8CBEBC` 首条目)、`0x10A4`(memcpy)。
- pblm_pas：`0x7F1B60`；门 `0x7F1BF8/0x7F1C00/0x7F1C08/0x7F1C10/0x7F1C18`；`0x7F1C90`(+8A)；8A=1 `0x7F1C94–0x7F1CB8`；8A=0 `0x7F1D28–0x7F1D64`；range `0x7F1CC4–0x7F1D08`；输出 `0x7F1F3C–0x7F2268`；`0x896FF8 bl 0x7F1B60`（record `x19+0x7E8`）；`0x896D00` record（`0x897078` 基址指针）。
- 回放：`work/sdm23_geometry/check.py`（`Check`，kind=14；`Check.run` 返回值 `('pass',H)`）、`work/sdm23_geometry/pas.py`（`Replay.run`：`dims`, `product`, `needed`, `strides`）、`work/pdaf_window_replay/replay.py`（`Check`/`plan`）。
- body：`work/a12w_sdm10/build_361body.json` new_hex → T0/A0 → `e4f64433…`；triad = 改 `0x8A/0xA4/0xB2` → `404b57d21db7ed56`；`work/a12w_sdm10/payload_new.bin` 是 S9 形 H=72 候选（**不是** SDM10-A body，别混）。
- 字段名（dump strings）：`calc_in->pas_valid_size_pix[i].width/height` @file 0x1D1AA8A 起；`calc_res->pas_data_size_byte[i]`/`pas_lineoffset_byte[i]` @0x1D1D7FC 起。
