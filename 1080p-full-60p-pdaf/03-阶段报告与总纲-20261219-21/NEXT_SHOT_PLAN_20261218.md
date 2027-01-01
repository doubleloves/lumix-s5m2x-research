# round11 · NEXT_SHOT_PLAN_20261218 — a1rt 之后「下一枪」统一执行单

> 2026-12-18 09:20–09:55｜子代理 `nextshot-plan`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM/DRAM；**只新建本文件** `work/round11/NEXT_SHOT_PLAN_20261218.md`。
> 输入（只读）：`offline_stageb_invalid_20261218.md`、`offline_coldhot_status_20261218.md`、`offline_h2_face_flag_20261218.md`、`offline_h3_quant_20261218.md`、`offline_accept_diff_20261218.md`、`offline_fill_observability_20261218.md`、`offline_state_sweep_d0_20261218.md`、`offline_callgate_s98_20261218.md`、`MASTER_CHAIN_BIBLE_20261218.md`、**`offline_h3_mechanism_20261218.md`（09:36）**、**`offline_slot_snapshot_h2f_20261218.md`（09:34）**、`work/s9port/probe/v95cg/{build_v95cg.json,NOTES.md,README_v95cg.md}`、`pdmulti_60p_a1rt.txt`、`pdmulti_60p_rt.txt`、`sb_console_h1.json`、`pdctx60_*.raw`。
> 口径：**file** = `work/compress_pr_app.bin` 偏移；**VA** = file + `0x1_1CA36000`；**PA** = VA + `0x3_00000000` = file + `0x4_1CA36000`。下文写 **PA**（`0x4_…`），有 VA 的照录。`S=0x1_15C893D8`、`PD_CTX=0x1_15C22500`（7 槽，步 0xE2B8）、`R0=0x1_0FD61E18`（16 槽环，步 0x96B8）、`R=[S+0xC0]`、`P=P_cur=0x1_0FDF8998`（`Punit[0]=0x1_15C21A70` 所指）、`W=0x1_0F870000`、`desc8=0x1_16E5B2A8`。
> 窗口口径（全文统一）：**W1** = preview-A（a1rt 的 file 行 0–228；Δw27p=+1,587,034、Δnb7c=+56,456）；**W2** = 录窗（行 229–720，24.55 s；gate Δ=0）；**W3** = preview-B（行 721–2199，Δnb7c=+245,765）。**h0→h1 的 Δ 取 W1+W2 整段时，必须自己再按行切**。
> 证据级：**◆** 逐指令/直读/纯算术｜**◇** 控制流+读数自洽｜**○** 缺 live。
> 所有「a1rt 已读」= `a1rt` 那枪的同 boot 录后直读（`PD_CTX[6]` block0 s16 全 0x7FFF、u32 全 3、record 两表全 0x00FF、`S+0xC0=0x1_0FD878F8`→ record 槽 rs=4、`Punit[0]=0x1_0FDFF2C8`、`S+A4=0`）；**block1 / flags / ROI / `R+0x61D0` copy / R 元数据 / 7 个 PD_CTX 槽 / S+0 都还没读（○）——这是本轮最大盲点**。
>
> **★ 09:34–09:36 新到两份离线报告后的更正（已并入本文；`offline_slot_snapshot_h2f_20261218.md`、`offline_h3_mechanism_20261218.md`）**：
> ① `S+0xC0` 的「slot4」是 **record 槽 rs=4**（16 槽环 `0x96B8`，0..15），**不是 `PD_CTX[4]`/`[6]`**；PD_CTX 槽是另一套 0..6（`0x15C8706C` 最后完成 / `0x15C8706D` 分配游标）——**两套下标没有算术关系**。a1rt 之前读的 `PD_CTX[6]` 是从 `0x15C8706C` 来的「最后完成槽」，不是「record 快照的来源槽」。
> ② `Punit[0]`（a1rt = `arr2[1]` = `0x1_0FDFF2C8`）才是当前 P；`P_cur=0x1_0FDF8998` 是固定缓冲、**不是它**；`P_cur−0x61D0` **不是可读对象**。
> ③ fill 读的是 snapshot P（`Punit[0]`），commit 后 `R+0x61D0` 留一份 **0x3498 副本 = fill 的输入证物**（`R+0x61D0+0xC0` 才是 fill 读的 s16 地址）；**「第一决定项」= 读 `R+0x61D0` 整块**（`copy.AC` 找源 PD_CTX 槽 / `copy.s16` n_valid / `memcmp` 对 `PD_CTX[k]`）。
> ④ 0x7FFF 有**第二写者 `0x37AE10`**（特殊支 `0x37AD28`，M2；门 `W+0x5C03 bit0=1 ∧ DTO+0xA074≠0 ∧ flag0 ∧ recval0&0xff==0 ∧ ROI 非空`；**只写 block0**）→ H3 分 **M1/M2/M3**；`0x37A7EC` 不再是唯一 0x7FFF 写者。
> ⑤ `0x37A3FC` 是 **face 循环体**（per face-block 入口）；空 DTO → `w11=4` → **valid**（「空 DTO → 全 invalid」静态被否）。

---

## 0. 一页纸（先看这一屏；细节都在后面）

### 0.1 现状一句话

- a1rt 录窗：`accept=0`、`skip_score=256,580=scan 全部`、`pick_null=code5=5,219`、`pick_nn=s16c=0`、`main=0`（s78∈{5,6}）、`S+74=0xFF800000`。
- 录窗内 **gate 全冻结**（Δw27p=Δg3p=Δv6e=Δnb7c=0）；`nb7c=377,791`（REC 起）是 preview-A 的；`623,556` 是 preview-B 后的全文件末值。**「gate 好」不是录窗内事实**。
- 录后直读：`PD_CTX[6]` block0 s16 779×`0x7FFF`、block0 u32 779×3、record 表1/表2 全 `0x00FF`；`S+0xC0=0x1_0FD878F8`（**record 槽 rs=4**，`0x96B8` 环）；`Punit[0]=0x1_0FDFF2C8`（`arr2[1]`，即当前 P，不是 `P_cur`）；`S+A4=0`。
- 但：**block1 未读、flags/ROI 未读、`R+0x61D0` 的 P 副本（fill 的实际输入）未读、`R` 元数据未读、7 个 PD_CTX 槽未读、`S+0` 未读** → H1/H2b/H2c/H2d/H3/slot **都还没被直读裁决**。
- **「已读 block0」到底是谁的 block0 也要先定**：a1rt 的 `PD_CTX[6]` 是由 `0x15C8706C`（最后完成槽）拿的；**最后一次 fill 的 snapshot 源槽**要由 `copy.AC = R+0x61D0+0xAC` 去匹配 `PD_CTX[i]+8` 才知道（可能是 k≠6，H2f）。

### 0.2 这一枪按顺序只做 3 件事（不跳、不叠）

| 序 | 事 | 成本 | 先看什么 |
|---|---|---|---|
| **A** | **同 boot 同拍直读（0 改）**：**`copy=R+0x61D0`（fill 输入）** / block1 全量 / 头 ROI / flags / 7 个 PD_CTX 槽 / R 元数据 / `S+0xC0`·`S+A4`·`S+0` / `W+0x5C03`·`DTO+0xA074` | 0 改；1 次录后读 | 见 **§2.2–2.5 + §2.4.1**；直读树 **§4 的 T0** |
| **B** | **下一包探针**（砍 Y1+7 门+call/commit/s16；换 14 站，见 §3.3）| 1 次 build + 1 枪 | `STATUS → SBFN → SBBLK(+zblk/tailz) → EVAL/Σw11 → S16V/I → FILL/FILLV → CIN/NOFIND/SNAP`；**§4 的 T1–T4** |
| **C** | 只对 B 已定向的分支做**单变量 A/B**（§3.4 / §5），首选「**去 A1**」「**缩 preview**」 | 1 枪/变量 | 见 §3.4 |

### 0.3 三句判读口诀（背这 3 句就够）

1. **先直读 `copy = R+0x61D0`（fill 的输入）**：`copy.s16` n_valid>0 → **H2c**（再看 ROI→H2d）；`copy` 全 0 → 进计数；`memcmp(copy, PD_CTX[k])≠0` → **H2f**（以 copy 为准）。`H=0` 或 `W=0` → **H2d**（fill 0 行；不解释 block0 的 0x7FFF，是叠加条件）。
2. **计数三分**（W1 的 Δ）：`Σstatus==0` → **H1b**（没调）；`cold==0 ∧ (GEO3|RET3)>0` → **H1c code3**；`cold>0 ∧ EVAL>0 ∧ mean w11≈0` → **H2b**；`cold>0 ∧ w11>0 ∧ S16V>0 ∧ tailz≥2 ∧ 末表 0 valid` → **H3** → 再分 **M1**（末块 Σw11=0 ∧ Δnb7c=0 ∧ SP_INV=0）/ **M2**（SP_INV>0 ∧ W03 bit0=1）/ **M3**（没被写）；`FILL==0` → fill 链断。
3. **fill 三句**：`FILL==0` → 录窗没 fill（0xFF 是遗产）；`FILL>0 ∧ FILLV==0` → fill 在跑但读到的 s16 全 invalid / ROI 0 行；`FILLV>0 ∧ accept==0` → 槽/arg10/ROI/scan 错（不是 H3）。

### 0.4 这一枪不要做 / 容易读错（硬约束）

- **不要先动**：w28 32→64（结构已否：`w3==0 ⇔ w11==0`，w28 改不了 invalid）、`0x37AB44` s16/10、G3、state 机、强置 state、`0x37AF50` 强走 cold、`0x37AF4C` 的 cbz。
- **不要混**：`0x383B40` 的 `commit` 列是 **drive cmd9**（不是 `0x37DCD0` 的 fill commit）；`0x381160` 的 `s16` 列是 out-record 的 `bl 0x37DF60` 次数（**不是 s16 表**）；`0x37AF10` 的调用数 ≠ cold 数（**要 status[0] 直方图**）。
- **不要只读 block0**（block1 是 blind spot）；**不要用 `PD_CTX[i][0]==0` 当「没冷过」**（初值 0，冷=1、热=0x100|code）。
- **不要混三套下标**：`S+0xC0`→ record 槽 rs（0..15，`0x96B8`）≠ `PD_CTX` 槽 ps（0..6，`0xE2B8`）≠ DTO idx（0..4）。**不要用 `S+0xC0` 去索引 PD_CTX；不要把 `0x15C8706C` 当 snapshot 源**。fill 读的是 `copy=R+0x61D0`（`Punit[0]` 的副本），**不是 `PD_CTX[k]` 原位**；`P_cur` 不是当前 P（a1rt 的 P=`Punit[0]`=arr2[1]）。**0x7FFF 有第二写者 `0x37AE10`（M2）**。
- **不要用 0.9232^779 否 H3**（独立性已被 w11 过散 1.40× 否掉）；**不要用旧的 nb7c 双计表**（v95nx 订正：nx60_prev 345,936 不是 669,604）。
- 不要拿「录窗内 gate 冻结」当「这一 boot 没 gate」；**stage B / fill 的计数要在 W1（preview-A）看，W2 只看有没有 Δ（应为 0）**。

---

## 1. 候选 / 现状 / 本枪唯一裁决

| 编号 | 一句话 | 现在 | 本枪唯一裁决（读数） |
|---|---|---|---|
| **H1a** | `0x37AF10` 走 hot（code 2/5/6）→ stage B 没跑 | ○；2/5/6 都在 `0x714820` 之前，同窗有 nb7c 则要「部分 hot」解释 | `STATUS`: `st0=0` 且 code∈{2,5,6} 为主 |
| **H1b** | `0x37AF10` 根本没被调（链断/探针） | ○；静态链无早退，先验极低 | `STATUS sum==0`（且 `0x379AF4==0`） |
| **H1c** | hot **code 3**：`count>0xD5C`（0x7149A8 支）或 `count≠W×H`（0x713B70）| ○ 不能排除（face1 超限时 face0 已产 nb7c） | `cold=0`（或 hot>0）∧ `GEO3>0`（0x713B70）或 `RET3>0`（0x714BD8） |
| **H2a** | flag0/1=0 → face 被跳过 | **已否**（flag 是常量 1 函数；cold 后 block0 应全 0 而不是 0x7FFF） | 只有 `flags` 读回 0 才回头复核（且先查槽/desc idx） |
| **H2b** | stage B **读到的 plane0 全 0x7FFF**（eval 走满但 w11==0） | ○ | `EVAL>0 ∧ mean w11=Σw11/EVAL<0.01`；同拍读 `PD_CTX[ps]+0x1C` / DTO+0x14 |
| **H2c** | **block1 有 valid、block0 全 invalid**（只读 block0 的盲点） | ○ 必须读 block1 | `block1 s16 n_valid>0`（block0 仍 0） |
| **H2d** | **block1 ROI 空**（H=0/W=0）→ fill 0 行 → record 全 0xFF | ○；**只解释 0xFF/accept=0，不解释 block0 0x7FFF** | block1 头 `+5..+8` 或 `R+0x6168..B` 的 H=0/W=0；`H_raw∈{1,2,3}` 或 `W_raw=0` |
| **H3** | last-write-wins：最后一次 cold 把 valid 全盖成 invalid | ○ 不能排除（block 级 ICC 下量级合理；新：**M1/M2/M3**） | `cold>0 ∧ EVAL>0 ∧ w11>0 ∧ S16V>0 ∧ sb_zblk_n>0 ∧ tailz≥2 ∧ 末表(b0+b1)0 valid ∧ FILLV=0`；再分 M1/M2/M3（见下） |
| **H2f** | **读的 PD_CTX[k] 不是 fill 实际读的 snapshot 副本 / 时点（preview-B 后）/ 槽误认** | ○ | 读 `copy=R+0x61D0`：`copy.s16 ≠ PD_CTX[k].s16`（memcmp）或 `copy.AC ≠ PD_CTX[k]+8`；`copy.AC` 指向别的 k；h1/h2 表不同 |
| **H5** | commit/dedup/key 链断 → fill 没跑 | ○ | `FILL==0`（用 SNAP/CIN/NOFIND 细分，§4 T4） |

**H3 的 3 个可行机制（新；`offline_h3_mechanism`）**：
- **M1（gate 整块 all-fail）**：该 job 的 gate 把 ROI 的 4 phase 全写成 0x7FFF（range/w27/G3/vA/vC/pathB/v6 全灭）→ 末块 `Σw11==0 ∧ Δnb7c==0 ∧ SP_INV==0`。
- **M2（特殊支 `0x37AD28`，不看 plane0）**：`W+0x5C03 bit0==1 ∧ DTO+0xA074!=0 ∧ flag0 ∧ recval0&0xff==0` → 读 `DTO+0xA07E`（45×76 element 字节图），4 phase 和 >2 → `0x37AE10` 写 s16=0x7FFF + `0x37AE24` u32=3（**只写 block0**；另 memset `block0+0x155F`）。判据：`SP_INV>0`（或 `0x37AD38` 入口>0）且 `W+0x5C03 bit0=1`、`DTO+0xA074≠0`；**13:37 live W02[0..1]=0,0 → 先验 dormant**。
- **M3（这块没被最后 stage B 写）**：flag=0 / ROI 空 / 最后一次是 hot → 保留旧 0x7FFF（=读时点/H2f/ROI）。
- 另：**空 DTO → w11=4 → valid**（不是 invalid）；**无「预填」/「中断」**（eval 循环 0 BL）；**`0x37A7EC` 不是唯一 0x7FFF 写者**（还有 `0x37AE10`）。

**已排除 / 不要重投**：H4（`w14==0∧R>2`：R∈{0,2}，w14 极稀）｜`w3==0` 独立杀（**⇔ w11==0**）｜H2g「尾 memcpy 把 block1 覆 0」（**方向反了**：`0x37AFB8` 是 block1→DTO 回写）｜H2h「arg10/arg11 反」（A4=0：pass0=block0、pass1=block1\|block0，两趟必跑）｜`0x37F524` 的 pick-A1（accept=0 ⇒ list count=0 ⇒ `0x37F4F0` 早退，**到不了 0x37F524**，与 s16 表无因果）。

> ⚠ **「A1」同名两物**：① `work/a1_decouple` 的 **C 三元组**（3×u64 @ `0x84C740/48/60`，改 eSM42→movieCtx→T0[42]→SDM18 h2v2；**动几何**）；② `0x37F524` 的 **pick-A1**（`e0053037→2f000014`；只动 accept 之后的 pick）。**本计划 §3.4/§5 说「去 A1」= ①（C 三元组）**；若 a1rt 实际装的只是 ②，那这个 A/B 直接无效（静态已证到不了），改用 AB-2（缩 preview）。

---

## 2. 必读直读（0 改，同 boot，同拍）

> 读法：`pdstream <base_pa> <n_words> <count=1> 0`（**≤512 u32/次**，连续、快）或 `console.py devmem <pa> w|h|b`。⚠ **`pdmulti`/`pdstream` 的 `w` 是 u32；`devmem3` 的 `w` 是 u64**（读 `S+0xC0` 这种 64-bit 指针用 devmem3 `w`，或用 pdmulti 读两次 u32：lo=`S+0xC0`、hi=`S+0xC4`）。**不要用 devmem3 逐字读 779 格 s16（≈390 次命令，太慢会跨过下一次 commit）。**

### 2.1 指针链（先读这 14 个；**rs / ps / DTO idx 三套下标别混**）

| 字段 | PA | 宽 | 期望 / 判据 |
|---|---:|---:|---|
| **`S+0xC0`（R）** | `0x4_15C89498` | u64 | a1rt `0x1_0FD878F8`（=R0+4×0x96B8 → **record 槽 rs=4**，0..15）。**=0 ⇒ `0x37DE40` 未命中 → 无记录（查 7 槽[0]/`0x15C8706C`）**。**rs≠PD_CTX 下标！** |
| `0x15C8706C` | `0x4_15C8706C` | u8 | **最后完成的 PD_CTX 槽号 ps（0..6；冷/热都写）**；只记录/debug（无读者驱动选择），**不是 record 槽 rs、也不是 snapshot 源** |
| `0x15C8706D` | `0x4_15C8706D` | u8 | 请求环**分配游标 next**（`0x37B650`：idx=(prev+1)%7；BSS 0 → 第一次分到 1） |
| `R0` | `0x4_0FD61E18` | — | **rs = (R−R0)/0x96B8 ∈ 0..15**（步 0x96B8；a1rt rs=4）。与 PD_CTX 槽无公式关系 |
| **`Punit[0]`** | `0x4_15C21A70` | u64 | → **当前 P**（a1rt = `arr2[1]` = `0x1_0FDFF2C8`）。`P_cur=0x1_0FDF8998` 是固定缓冲、**不是它**；`R+0x61D0` 是 record 槽里的 P 副本（**“P_obj”只指这个**；`P_cur−0x61D0` 不是可读对象，别读） |
| `P+0x6C` / `P+0xAC` | P 基址 + `0x6C`/`0xAC`（a1rt P=`0x4_0FDFF2C8` → `0x4_0FDFF334` / `0x4_0FDFF374`） | u32 | key / **AC(=src8)**；`P+0xAC` vs `*0x4_0FA3B424`（相等=AC 未变→dedup=1） |
| `P+0x70` | P+0x70（a1rt `0x4_0FDFF338`） | u32 | desc idx；对 `cam+0xCC4` 与 `desc8` |
| `P+0xB0` | P+0xB0（a1rt `0x4_0FDFF378`） | u32 | **recval0**（0/4）；`S+A4 = (P+0xB0 != 0)`。a1rt=0 |
| `P+0x74` | P+0x74（a1rt `0x4_0FDFF33C`） | u8 | P 快照时的 BF；对 `S+0xBF`（0x10..0x17） |
| `P+0xC0` / `P+0x191C` | P+0xC0（a1rt `0x4_0FDFF388`） / P+0x191C（a1rt `0x4_0FE00BE4`） | | P 快照里的 block0 / block1 头；`P+0xC0` 是 fill 读的 s16 起址（不是 PD_CTX 原位） |
| `P+0xA0` | P+0xA0（a1rt `0x4_0FDFF368`） | u32 | commit enable（`0x376ff8` 读；=0 才 commit） |
| **`0x1_16EA66F0`** | `0x4_16EA66F0` | u64 | **最后一次 cold 的 DTO 指针**（`0x8A0F10` 当 st0==0 时存）；`0x1_16EA66EC`=该次 PD_CTX 槽。**H2b 时读 `DTO+0x14` 的 plane0 原样** |
| `head` | `0x4_15C8898C` | u8 | 16 槽 record 环 head（`+8D` cur、`+8E` next） |
| `*0x1_0FA3B424` | `0x4_0FA3B424` | u32 | dedup 键（与 `P+0xAC` 同拍读） |
| `Punit[8]` | `0x4_15C21A78` | u64 | 上一份 P（promote 用；`Punit[0]` vs `Punit[8]` 比可看是否刚换 snapshot） |

**7 个 `PD_CTX[i][0]`（u32，i=0..6，PD_CTX 槽号 ps）**：`0x4_15C22500 + i*0xE2B8`
= `0x415C22500, 0x415C307B8, 0x415C3EA70, 0x415C4CD28, 0x415C5AFE0, 0x415C69298, 0x415C77550`。
**值：0=未写 / 1=cold（`0x37B1D0`）/ `0x100|code`=hot（code=低字节，`0x37AF6C`）**。a1rt 的 7 槽全部 ○。只作旁证（per-slot 最后写者胜）；**全程统计必须看 §3 的 STATUS 直方图**。
环 `0x1_15C21EF8`（7×0xDC，PA `0x4_15C21EF8`）：**不是指针数组**；`u16[0]=该 entry 的槽下标（0..6）`；`+4=1`（冷 tag）；`+0xC8=P+0x6C` key、`+0xCC=P+0x70`；`+0xD0=flag`（0=视频 A 路 / 1=静照 B 路）；**entry 内无 PD_CTX 指针**（slot→`PD_CTX[ps]` 由 `u16[0]`×0xE2B8 算）。
**三套下标（别混）**：**rs** record 槽 0..15（`(R−R0)/0x96B8`）｜ **ps** PD_CTX 槽 0..6（ring 分配/`0x15C8706C`）｜ **DTO/job idx** 0..4（`0x1_16EA68A4` %5）。**record 背后的 snapshot 源 ps 要由 `copy.AC == PD_CTX[k]+8` 找**（见 §2.4.1）。

### 2.2 block 全量（**必须 block0 + block1 同时读**；同一 **PD_CTX 槽 ps**）

PA = `0x4_15C22500 + ps*0xE2B8 + 偏移`；**ps=6 例（a1rt 之前读的 `PD_CTX[6]`）：block0=`0x4_15C823FC`、block1=`0x4_15C83C68`**（ps 由 `copy.AC`/`0x15C8706C` 定，不是 rs=4）。

| 区 | block0 相对 | block1 相对 | 长度 | a1rt 现值 | 判据 |
|---|---:|---:|---:|---|---|
| **head** | `+0xAEAC` | `+0xC718` | 16 B | block0 ○ | `+0`=recval0/1（0/2）；**`+5`=col0、`+6`=row0、`+7`=W、`+8`=H**（+0xA..+0xF 也 dump） |
| **s16[779]** | `+0xAEBC` | `+0xC728` | 1558 B | b0=779×0x7FFF；b1=**○** | **n_valid = count(s16≠0x7FFF)**；b1>0 ⇒ **H2c** |
| **u32[779]** | `+0xB4D4` | `+0xCD40` | 3116 B | b0=779×3；b1=○ | hist {0,1,2,3}：0/1/2=好档（中心预筛 `≤1` 才进 scan）、3=invalid。b1 若 histogram 有 0/1/2 ⇒ block1 有料 |
| **bit[779]** | `+0xC100` | `+0xD96C` | 779 B | ○ | 4-bit phase-valid 位；`#byte≠0` / popcount |

- **block0 头 ROI 会被 stage B 收尾改写**（`0x37A98C–0x37A9E0` 按 face 写回 col0/W）⇒ 事后 block0 头 `+5/+7` **不一定=初始 ROI**；**fill 用的 ROI 看 block1 头（不被改）**，或 `R+0x6168..B`。
- block1 的 `head +0x10` 之后即 s16 基址（= `P+0x192C` = `R+0x7AFC`）。**只要读「PD_CTX block1」或「P 快照 block1」之一**：`P+0x192C`（**P=[Punit[0]]；a1rt 下 `0x4_0FE00BF4`**；`0x4_0FDFA2C4` 是 `P_cur` 的、不是当前 P 的）与 `PD_CTX[ps]+0xC728` 应逐字一致（同一 0x186C 表，snapshot 在 stage B 之后）。
- **fill 实际读的是 `P+0xC0`（P=[Punit[0]]），commit 后又存到 `R+0x61D0`（copy）** → 读 copy（§2.4.1）比读 `PD_CTX[ps]` 原位更接近 fill 输入；两者可能不同（H2f）。
- `n_valid=0` 时还要看 **ROI** 是否 0（0 行 ⇒ 0 格也 n_valid=0，不能当「读了 779 格全 invalid」）。
- **读法**：`pdstream 0x… 512 1 0` 读 2048 B / 次，block 0x186C=6252 B → 4 次；两个 block 共 8 次。**读前读 `S+0xC0`、读完再读 `S+0xC0`，变了就这次作废重读**。

### 2.3 flags / recval / desc8 / DTO（勘误都在这一格）

| 读点 | PA | 宽 | 期望（活值） | 判据 |
|---|---:|---:|---|---|
| `PD_CTX[ps]+0xADE8` | ps*0xE2B8+0xADE8 | u8 | **flag0=1** | ==0 ⇒ H2a（与静态/与 0x7FFF 冲突 → 先核实 ps/desc idx） |
| `+0xADEC` | | u32 | recval0=0（a1rt `S+A4=0`） | 0/4；`R` 的`w27` 阈值用 |
| `+0xADF0` | | u8 | **flag1=1** | 同上 |
| `+0xADF4` | | u32 | recval1=2 | |
| `DTO+0xADE0` | `DTO`=0x1_17180180+idx*0xE2B0，`idx=u32[0x1_16EA68A4]%5` | u64 | `{flag0,recval0}` | 用 `PD_CTX[ps]+0xADE8` 更省事（cold 后同字节）；DTO 可核对 |
| `DTO+0xADE8` | 同上+8 | u64 | `{flag1,recval1}` | |
| **`desc8[idx]`** | `0x1_16E5B2A8 + idx*0x2C0` | | `+0x16C=01 00 00 00`（flag0）、`+0x170=recval0`、`+0x174=01 00 00 00`（flag1）、`+0x178=02 00 00 00` | idx 来自 `cam+0xCC4` = `0x4_172BD0A4`（u32）；亦 = `Punit[0]+0x70`（`P+0x70`） |
| **job0x260 偏移（勘误）** | — | | **flag0=`+0x168`、recval0=`+0x16C`、flag1=`+0x170`、recval1=`+0x174`** | 旧文写「job+0x16c/170/174/178」整体早 +4（`0x714864` 读的是 `[x19,#0x168]`、`0x71486c` 读 `[x19,#0x170]`） |

- 期望 `flag0/flag1` 都是 1（`0x37BD20/0x37BD30` 是 `mov w0,#1;ret` 常量函数；同一 0x5C memcpy 写同一对）；**0 只能是 desc8 该 entry 从未写过**（BSS 0）——与 nb7c>0 冲突。**a1rt 的 desc idx 未知**（`cam+0xCC4` 历史 4/0/1/4，30p=0）。
- 一个 `flag==0` 的 face：cold 后 block 应是 **DTO 的 0（全 0x0000）**，**不是 0x7FFF** ⇒ a1rt 的 0x7FFF+u32=3 必来自某次 stage B 的 invalid 写（或旧值）。

### 2.4 R 元数据（`R = [S+0xC0]`；下表 PA 是 R0（rs=0）处的量，**rs≠0 再加 `rs*0x96B8`**；rs=(R−R0)/0x96B8）

| 字段 | 相对 R | PA（R0 处） | 宽 | 期望 | 判据 |
|---|---:|---:|---:|---|---|
| **byte0（valid）** | `+0` | `0x4_0FD61E18` | u8 | **1** | 1 只在 `0x37DDF8` 写（在 `0x37DDA0` 之后、`bl 0x37C400` 之后）→ 证 commit+fill 跑过 |
| key | `+4` | `0x4_0FD61E1C` | u32 | = `P+0x6C` | 对不上→key 漂移 |
| **ROI** | `+0x6168..B` | `0x4_0FD67F80` | 4×u8 | **`(0,0,41,19)`** | 与 **block1 头 +5..+8** 相同；H=0/W=0 ⇒ **H2d**（fill 0 行） |
| **T[19]** | `+0x616C` | `0x4_0FD67F84` | u32[19] | ≈ **commit 时 D0 ±2** | fill 的 base 用；逐行应≈D0 |
| **K** | `+0x61B8` | `0x4_0FD67FD0` | u32 | **340787** | fill 写；非 0 = fill 跑过 |
| w4 | `+0x61BC` | `0x4_0FD67FD4` | u32 | 0x10000 | |
| dead w0 | `+0x61C0` | `0x4_0FD67FD8` | u32 | 0（dead store，无读） | 不要当 w0 |
| **w0** | `+0x61C4` | `0x4_0FD67FDC` | u32 | **78** | fill score 分母 |
| s8 | `+0x61C8` | `0x4_0FD67FE0` | u32 | **27531842** | score 尺 |
| **anchor** | `+0x61CC` | `0x4_0FD67FE4` | u32 | **= commit 时 `ctx+0x38`（≈该拍 D0）** | 不是「现在」的 D0；对齐 D0 轨迹（50ms 列） |
| **P 副本（`copy`）** | `+0x61D0` | `0x4_0FD67FE8` | 0x3498 | = commit 时的 P 快照（**fill 的输入证物**） | **本节第一决定项**：见 §2.4.1；a1rt rs=4 → `copy`=`0x1_0FD8DAC8` |
| b0 s16 | `+0x6290` | `0x4_0FD680A8` | 1558 | = **copy+0xC0** | 同上 `n_valid`；a1rt rs=4 → **`0x1_0FD8DB88`** |
| b0 u32 | `+0x68A8` | `0x4_0FD686C0` | 3116 | | hist |
| b0 bit | `+0x74D4` | `0x4_0FD692EC` | 779 | | |
| b1 s16 | `+0x7AFC` | `0x4_0FD69914` | 1558 | | **n_valid>0 ⇒ H2c** |
| b1 u32 | `+0x8114` | `0x4_0FD69F2C` | 3116 | | |
| b1 bit | `+0x8D40` | `0x4_0FD6AB58` | 779 | | |
| rowOff | `+0x9668` | `0x4_0FD6B480` | u32[19] | 0.. | mode2 缓存 |
| **record 表1 score** | `+0x14+16i` | `0x4_0FD61E2C+16i` | 779×16 | a1rt **全 0x00FF** | `n_le3c`=0、`n_00ff`=779；`+4`=base、`+8`=ret、`+C`/`+E`=score |
| **record 表2 score** | `+0x30C4+16i` | `0x4_0FD64EDC+16i` | 779×16 | a1rt **全 0x00FF** | 同上（表基 `R+0x30B8`） |

#### 2.4.1 **第一决定项：`copy = R+0x61D0` 的 0x3498 B 副本**（fill 真正读的 snapshot）

> `0x37C400 fill` 读的是 **P**（`Punit[0]` 指向的 snapshot）：`P+0xC0 + 2*(face*0xC36+idx)`；`0x37DC50` snapshot 把 `PD_CTX[ps]+0xAEAC → P+0xB0`（0x30D8 B）；commit **先** `0x37DDC0 bl fill`（读 P），**之后** `0x37DDC8..d8 memcpy(R+0x61D0 ← P, 0x3498)` → **`copy` 是 fill 读过的同一份 P 的第三处拷贝**。`copy+0xC0` 才是 fill 的 s16 地址（**不是** `PD_CTX[k]+0xAEBC` 原位）。rs=4 时：`R=0x1_0FD878F8` → `copy=0x1_0FD8DAC8`；`copy+0xC0=0x1_0FD8DB88`；`copy+0x192C=0x1_0FD8F3F4`；`copy+0xAC=0x1_0FD8DB74`；`copy+0x6C=0x1_0FD8DB34`；`copy+0xA0=0x1_0FD8DB68`；`copy+0xB0=0x1_0FD8DB78`；`copy+0x191C=0x1_0FD8F3E4`；`copy+0x3188=0x1_0FD90C50`。

**读（同拍，先于 PD_CTX 槽）**：
1. `copy+0xAC`（=AC/src8）↔ **7 个 `PD_CTX[i]+8`**（`0x4_15C22508 + i*0xE2B8`）→ 命中 i = **源 PD_CTX 槽 k**（snapshot 源）。
2. `copy+0xC0` / `copy+0x192C` 按 `R+0x6168..B` 的 ROI 数 n_valid；与 `PD_CTX[k]+0xAEBC` / `+0xC728` 逐字比（memcmp 0x616B / 0x616B）。
3. `memcmp(Punit[0], copy, 0x3498)`：等 → commit 后 P 未变（可直接用 `Punit[0]` 代 copy）；不等 → **只信 copy**（P 已被更新/覆盖）。
4. `copy+0x6C`（key）、`+0xA0`（commit enable）、`+0xB0`（recval0）、`+0x3188`（cover）；`copy+0x6C` 应=`R+4`。
5. 顺：`0x1_15C8706C`（最后完成 ps）、`0x1_15C8706D`（分配游标）、`0x1_15C87070`（alloc 计数）、`head`；`Punit[0]` vs `Punit[8]`。

**判据（同 boot 只读即可）**：

| 读数 | 结论 |
|---|---|
| `copy.s16` ROI 内全 0x7FFF ∧ `copy.AC==PD_CTX[k]+8` ∧ `PD_CTX[k].s16==copy.s16` | H2f ✗（至少这份=槽 k）；「录前最后 fill 的 s16 全 0x7FFF」只对 k 成立 |
| `copy.s16 ≠ PD_CTX[k].s16`（memcmp≠0） | **H2f ✓**：我们读的 PD_CTX[k] 不是 fill 读的那份 → **以 copy 为准**重算 valid/w11；源槽 = copy.AC 匹配 |
| `copy.AC == PD_CTX[k]+8`（k≠6）且 `copy.s16` 有 valid | **H2f ✓ + 源槽 k**：之前用「PD_CTX[6] 全 0x7FFF」做的归因作废 |
| `copy.s16` 有 valid 而 record T1/T2 仍全 0x00FF | 不是 H2f：查 ROI 是否覆盖 / fill 是否真跑 / record 偏移/face |
| `copy.AC == 0xFFFFFFFF` 或不对应任何槽 | snapshot 被预置/覆盖；看 `*0x1_0FA3B424`、Punit、6C/6D |
| `0x15C8706C != 6` | 「槽 6」连「最后完成槽」都不是；重定槽 |
| `0x15C8706D != 6` 且 `0x15C87070` 大 | 6D 推进过（只说明分配过，≠ record 槽变） |

**不要**：用 `S+0xC0=rs4` 去索引 `PD_CTX[4]`/`[6]`（两套下标无关系）；把 `0x15C8706C` 当 snapshot 源；把 `R+0x61D0` 的 P 副本与 `P_cur`/`Punit[0]` 当同义；读 `0x1_0FDF27C8`（=`P_cur−0x61D0`，不是对象）。

### 2.5 S / ST / W / cam / 全局（必读子集，按「同拍」组读）

**S（`0x4_15C893D8` 起；只列必读）**

| 字段 | PA | 宽 | a1rt / 期望 | 用途 |
|---|---:|---:|---|---|
| **`S+0`** | `0x4_15C893D8` | u32 | a1rt ○（最简=0） | **主式/备用式开关**：0→`S+30=10(B0−D0)/BC`、`S+2C=D0`；≠0→`S+30=s16`、`S+2C=T[row]`。**不读它，S+30 不能当 s16** |
| `S+A4` | `0x4_15C8947C` | u32 | 0（a1rt） | `=(P+0xB0 != 0)`=recval0≠0；a1rt=0 ⇒ block0 的 R=0 |
| `S+A0` | `0x4_15C89478` | u32 | ○ | block/capture 索引（desc10 行号） |
| `S+0xC0` | `0x4_15C89498` | u64 | `0x1_0FD878F8` | → R（§2.1） |
| `S+70`/`S+74` | `0x4_15C89448`/`4C` | u32 | `0x030B1329`/`0xFF800000` | 候选 word / target 哨兵；a1rt 全哨兵⇒无 main |
| `S+78`/`S+98` | `0x4_15C89450`/`70` | u32 | 5/6；2/3 | 出码（0/1 main）；相位 |
| `S+B0`/`S+D0` | `0x4_15C89488`/`A8` | u32 | — | 目标 / 镜位 |
| `S+2C` | `0x4_15C89404` | s32 | ≈D0（主式） | T=D0 |
| `S+30`/`S+34`/`S+3C`/`S+40` | `0x4_15C89408/0C/14/18` | s32 | — | 残差/步长/增益（主式不是 s16） |
| `S+38`/`S+4C`/`S+49`/`S+48` | `0x4_15C89410/24/21/20` | | a1rt S4C=0 | 中间目标 / F2 计数 / 到位 / 方向 |
| `S+BC`/`S+8C`/`S+B8` | `0x4_15C89494/64/90` | | 52/5/1 | F2 分母 / 3→5 阈值 / 模式行 |
| `S+1C`/`S+B4`/`S+BF`/`S+EC` | `0x4_15C893F4/48C/497/4C4` | | 0 / 1 / ○ / ○ | cmd 选择 / re-arm / BF 代际 / 3-bit 代数 |
| `S+6C`/`S+6D` | `0x4_15C89444/45` | | ○ | processed / gate 子码（≠0→s98=6） |
| `S+D9`/`DA`/`DB` | `0x4_15C894B1/B2/B3` | u8 | ○ | 限位旗标（state 跳变门） |
| **最省一枪**（state_sweep §8.3）：`S+0`、`S+2C`、`S+D9`、`S+DA` + 已有 state/S78/S98/D0/B0/S30/S34/S3C/S40/S4C | | | | |

**ST（0x4_15C88FE8）**：`ST+0` state（`0x4_15C88FE8`）；`ST+4`（`0x4_15C88FEC`，4→6/8 判据，3→4 后应=42081）；`ST+0x1c`(0x4_15C89004)、`ST+0x1e`(0x4_15C89006)、`ST+0x20/24/28`(0x4_15C89008/0C/10)、`ST+0x30/34`(0x4_15C89018/1C) — 扫掠计数/mean。
**W（0x4_0F870000）**：`W+0x5C66`=w28=`0x4_0F875C66`(u16，**32**)｜`W+0x5C20`=48｜`W+0x5C8C`=50｜`W+0x5C24`=20｜`W+0x5C34`=80｜`W+0x5CA6`=0｜`W+0x5CA8`=0｜`W+0x5C2A`=2000。
**cam（0x4_172BC3E0）**：`cam+0x17E4`=eSM=`0x4_172BDBC4`（42 录 /46 预览）｜`cam+0xAA0`=`0x4_172BCE80`｜`cam+0xD54`=`0x4_172BD134`｜`cam+0xD64`=`0x4_172BD144`｜`cam+0xCC4`=`0x4_172BD0A4`（desc idx）｜`cam+0xB94`=`0x4_172BCF74`（镜位）。
**ctx（0x4_15C0C1E0）**：`ctx+0x38`=`0x4_15C0C218`（anchor 源）｜`ctx+0x560`=`0x4_15C0C740`（cmd）｜`ctx+0x57C`=`0x4_15C0C75C`｜`ctx+0x6F0`=`0x4_15C0C8D0`｜`ctx+0x6EC`=`0x4_15C0C8CC`｜`ctx+0x818`=`0x4_15C0C9F8`（→W02 指针）。
**诊断补读（H1c/H2b 才用）**：`u16[workbuf+0x49940]`=count、`+0x49944`=W_raw、`+0x49946`=H_raw（workbuf 指针未定；**拿不到就读 `DTO+0xC..0x13`（face0）与 `DTO+0x5044..0x504B`（face1，+0x5038）**：W_raw、H_raw、coloff、rowoff 顺序 = u16[0..3]）；`DTO+0x14`（plane0 起点，4-phase：idx=180·row+45·p+col+2）。

**M2 直读（H3 机制用；3 个字节，必读）**：`W+0x5C03`=`0x4_0F875C03`（u8；**bit0==1 才可能 M2**；`W+0x5C02` 一并读；13:37 live=0,0 → 先验 dormant）；`DTO+0xA074`（u8；=0 → M2 关；5 个 DTO 槽都读 `0x1_17180180+i*0xE2B0+0xA074`）；`DTO+0xA07E`（45×76 的 element 字节图；取 4-phase：`+0xA07E+180·row+col+2+45·b`，抽 8–16 格看和是否 >2）。**M2 只写 block0**（0x37AE10 s16=0x7FFF / 0x37AE24 u32=3；另 memset `block0+0x155F`）。

### 2.6 「必须同拍 / 必须同 boot」硬约束（照这张表检查，缺一不算）

**必须同 boot（两次读之间不得电源周期/重启）**
1. **h0 与 h1**（512B 洞）与**回读的 block/R/S**必须在同一 boot；计数 Δ 只能同 boot 相减（不要拿上一枪或上一 boot 的数）。
2. `S+0xC0` 的 R 指针、`Punit[0]`→P、`head`、`0x15C8706C/6D` 都是**运行期地址**——跨 boot 失效，不要写死 **record 槽 4** 或 PD_CTX 槽 6。**rs（0..15）≠ ps（0..6）≠ DTO idx（0..4）**，三套下标、三套数组。
3. `desc8` / `W`（EEP 阴影）也是运行期表；`desc8[idx]` 的 idx 来自同 boot 的 `cam+0xCC4`。
4. **h1 直读要在停录后立刻、在 preview-B 把表改写之前**（a1rt preview-B 74 s 里 Δnb7c=+245,765）；a1rt 的直读如果是 preview-B 之后做的，**所谓「block0 全 0x7FFF」可能只是「后来那一张」**（h1 vs h2 要比）。理想：停录→（<1–2 s）读 `S+0xC0`→block/头/ROI→再回读 512B 洞。
5. 服务模式（0x48/2370）开机常清 S/ctx（pd4 经验）→ **直读别指望 0x48**；用**同 boot 的 console devmem3/pdstream**。0x48 只用于已知不依赖 S 的静态/拷贝页。

**必须同拍（一个 snapshot 内连着读，不能隔开）**
6. `S+0xC0` → R → `R+0` / `R+4` / `R+0x6168..B` / T/K/w0/anchor / **`R+0x61D0` 的 0x3498 copy（第一优先）** / record 两表 / `R+0x6290`·`R+0x7AFC` —— **同一次 S+0xC0 之后**；**读前/读后各读一次 S+0xC0，变了作废重读**。
7. 一个 **PD_CTX 槽 ps** 的 **block0 + block1 + flags + recval + 两个头 ROI + u32 + bit** —— 必须同一次快照（否则可能跨一次 cold 的 40–54/s 更替）；**同时读 `copy`（R+0x61D0）与 Punit[0]，做 memcmp**。
8. **`S+0` 与 `S+30/S+34/S+2C` 同拍**（否则主式/备用式判错）；**`S+A4` 与 `P+0xB0`、`P+0x74` 与 `S+0xBF` 同拍**；**`P+0xAC` 与 `*0x1_0FA3B424` 同拍**；`P+0x6C` 与 `R+4` 同拍。
9. **`R+0x61CC` anchor、`R+0x616C` T[] 是 commit 时值**：只能跟**该次 commit 当拍**的 D0（50 ms 列的历史值）比，不能跟「现在」的 D0 比。`R+0x6168..B` 应与 **block1 头 ROI** 相同（不是 block0 头）。
10. **7 个 `PD_CTX[i][0]` + `0x15C8706C/6D` + 环 entries** 同一 snapshot；**rs=(R−R0)/0x96B8（0..15）与 ps=0x15C8706C（0..6）不是一回事**；`PD_CTX[i][0]` 是 1（cold）或 0x1xx（hot）。**record 的 snapshot 源槽 k 由 `copy.AC == PD_CTX[k]+8` 找**（不是 6C、不是 rs）。
11. W 的当前值（`W+0x5C66`=32 等）与计数器同拍读（确认没被上一次 A/B 改动）；**`W+0x5C03`（M2 门）与 `DTO+0xA074` 同拍**（M2 诊断）。
12. `DTO+0xC..0x13`（W_raw/H_raw/coloff/rowoff）与 block1 头 ROI 同拍（H2d 诊断时）；`0x1_16EA66F0`（最后 cold DTO 指针）与 `DTO+0x14` 同拍。
13. **`copy`（`R+0x61D0`, 0x3498）与 `Punit[0]`、`PD_CTX[k]` 必须同拍读**：`copy.AC` 匹配 `PD_CTX[k]+8`、`memcmp(copy+0x616B, PD_CTX[k]+0xAEBC, 0x616B)`、`memcmp(Punit[0], copy, 0x3498)` → 三件套必须同一 snapshot；否则 H2f 的「源槽/同一份」结论不成立。

### 2.7 直读判读（不用计数就能定的分支；照 §4 T0 走）

- **`copy = R+0x61D0`：`copy.AC` 匹配 `PD_CTX[k]+8` → 源槽 k；`copy+0xC0` n_valid（按 `R+0x6168..B` ROI）才是 fill 读到的**。`copy.s16` 有 valid → 进 T4/fill 侧；`copy.s16` 全 invalid 且与 `PD_CTX[k]` 一致 → H2f ✗（这一份就是 k）；`memcmp≠0` → H2f ✓（**以 copy 为准**）。
- `copy` 的 s16 n_valid > 0 → **H2c**（→ 看 copy/block1 ROI / FILLV）。
- `copy` n_valid == 0 且 `copy` 与 `PD_CTX[k]` 都 == 0 → 进计数（T1）。
- `block1 头 H=0 或 W=0`（或 `R+0x6168..B` 的 H/W=0）→ **H2d → fill 0 行**（仅解释 record 0xFF/accept=0；仍要找 block0 0x7FFF 的来源）。
- `flags` 的 flag0/flag1=0 → H2a（先查 ps/desc idx 是否读对）；期望 1/1。**`W+0x5C03 bit0=1` 且 `DTO+0xA074≠0` → 记 M2 候选**（`SP_INV` 判）。
- 7 个 `PD_CTX[i][0]` 任一 `==0x1xx` → 该 PD_CTX 槽的**最后一次**是 hot（code=低字节 `&0xff`）→ 该槽 block0 可能是上一轮 cold 的旧表（H2f/H1）。
- `S+0xC0==0` / 7 槽全 0 → 无有效记录槽；读 7 槽 + `0x15C8706C/6D` 找。
- `byte[R]=1` 而 record 全 0x00FF、K/T/anchor 正常 → commit/fill 跑过、fill 白跑（不是「从未 fill」）。
- `S+0 != 0` → 改按备用式解释 `S+30`/`S+2C`（a1rt 最简应为 0）；`S+A4 != 0` → recval0 可能 4，block0 的 R 不是 0。

---

## 3. 计数（下一包探针）

### 3.1 优先级总表（每一条都带：hook → 计什么 → 预期量级 → 读数→结论）

> 预期量级 = **W1（a1rt preview-A，Δnb7c=56,456；w27p→job 数 ≈678）** 用 a1rt 自己的尺度（§3.2；**不是** sb 窗的 234/块）；W2（录窗）= **0**（gate 冻结，若 >0 说明窗口切错/门又活了）。**★ 新包必须「装成功」再解释**（`sbfn=0` 上次是批 C 没装，不是 stage B 没跑——h3 §2）。

| 优先 | 代号 | hook（file → PA） | 计什么 / 字段 | W1 预期（a1rt 同型） | 读数 → 结论 |
|:--:|---|---|---|---|---|
| **P0** | **STATUS** | `0x37AF4C` → `0x4_1CDB0F4C` (`ldr w0,[x19]`) | `status[0]` 0..8+other 直方图 + total（x19=status；slot=w6 也记） | total ≈ **678**（用 a1rt 自己的 w27p→job 数，§3.2）；st0≈total（全冷） | `sum==0`→**H1b**；`st0==0` 且 code∈{2,5,6}→**H1a**；`st0==0` 且 code3 多→**H1c/H1a**；`st0>0`→**H1 排除**→T2 |
| **P0** | **SBFN** | `0x379AF4` → `0x4_1CDBAF4` (`mov x24,x1`) | `0x379AE0` 入口（=0x379AE0 被调数；唯一 BL `0x37B02C`） | ≈cold ≈**678**；W2=0 | `0`∧`st0>0`→探针/装钩错（静态必过 0x379AF4）；可对 `0x37B02C` 直计 |
| **P0** | **SBBLK/Z** | `0x37A3FC` → `0x4_1CDB03FC`（**face 循环体**入口，per face-block） | `sbblk`；每块 `d=S16V−prev` → `d==0→zblk++`、`tailz=(d==0)?tailz+1:0`、`prev=S16V`；**再加 per-block `ΔΣw11` 与 `Δnb7c`**（块入口读 Σw11/nb7c 现值减上次） | sbblk≈**1,356**（2×678）；`Δnb7c` 合计≈56,456（**均值≈42/块**） | `sbblk==0`∧cold>0→**H2a**；`zblk>0 ∧ tailz≥2`=H3 第一手；**末块 Σw11==0 ∧ Δnb7c==0 ∧ SP_INV==0 → M1**；末块 Σw11>0 → 看 SP_INV（M2） |
| **P0** | **SBEVAL** | `0x37A7AC` → `0x4_1CDB07AC`（`cbnz w14`） | `sb_eval` + **Σw11**（+ 可选 w11 hist 0..4） | eval≈**1.06×10⁶**；Σw11≈**56,456**（≈nb7c）；**mean w11≈0.053**（a1rt 自己；不是 0.30） | `EVAL>0 ∧ mean w11≪0.01`→**H2b**（读到的 plane0 全 7FFF）；mean≈0.05 正常→看 S16V；mean>0 而 S16V=0→规则 invalid（`w11==1∧R≠0`，读 w11 hist + R/flags） |
| **P0** | **S16V** | `0x37AB80` → `0x4_1CDB0B80` (`strh w0,[x3,#4]`) | stage B valid s16 写次数 | ≈**1.3×10⁴**（0.233×nb7c） | `S16V>0`→stage B 写过 valid→去 fill/ROI；`=0`→H1/H2b；`>0` 而末表全 0x7FFF→**H3** |
| **P0** | **S16I** | `0x37A7EC` → `0x4_1CDB07EC` (`strh w3,[x1,#4]`) | stage B **主 eval** invalid s16 写次数 | ≈**1.04×10⁶**（=EVAL−S16V） | 与 S16V 对账 `S16V+S16I+SP_INV≈EVAL`；`0x37A7EC` 不是唯一 0x7FFF 写者（还有 SP_INV）→ `S16I + SP_INV == sb_inv` |
| **P0** | **SP_INV** | `0x37AE10` → `0x4_1CDB0E10`（M2 特支 `0x37AD28` 里的 `strh w10,[x1,#4]`；**或** `0x37AD38` → `0x4_1CDB0D38` 入口） | **M2 特支的 invalid s16 写次数**（写 s16=0x7FFF＋u32=3；**只 block0**） | **0**（13:37 W03=0 ⇒ 先验 dormant） | `SP_INV>0` ⇒ **M2 实证**（配 `W+0x5C03 bit0=1 ∧ DTO+0xA074≠0`）；`SP_INV==0` 才可排 M2 → M1/M3；`S16I < 779×块数` 且 SP_INV>0 → M2 |
| **P0** | **FILL** | `0x37C400` → `0x4_1CDB2400`（入口 `stp`） | `0x37C400` 调用数 | W1 ~**460–620**；W2 ~**980–1300**（mini5 40–54/s，仅量级） | `W2 Δ==0`→录窗没 fill（0xFF 是遗产）→查 snapshot/commit；`>0`→看 FILLV |
| **P0** | **FILLV** | `0x37C97C` → `0x4_1CDB297C` (`ldr w3,[x20,#0x21b8]`；唯一入边 `0x37CA0C b.ne`) | fill 读到的 valid 格累计（每次 fill 的 ROI 内 s16≠0x7FFF 的格数） | a1rt 现状≈**0** | `FILL>0 ∧ FILLV==0`→fill 读了全 invalid/ROI 0（→H2b/H2d）；`FILLV>0 ∧ accept==0`→槽/arg10/ROI/scan；`FILLV>0`→不是 H3 |
| **P1** | **GEO3** | `0x713B70` → `0x4_1D149B70`（0x713B68 geo fail；亦 0x714240 第二几何检查） | `0x713B70` 命中（count≠W×H → code 3，**先于 gate**） | 0 | `>0`⇒**H1a-geo**（且该 job 无 nb7c）；读 count / W_raw / H_raw（DTO+0xC..0xE） |
| **P1** | **RET3** | `0x714BD8` → `0x4_1D14ABD8`（唯一入边 `0x7149AC b.hi`） | `count>0xD5C(=3420)` 的 code3 次数 | 0 | `>0`⇒**H1c**；若同窗 nb7c>0 → 是 face1 超限（face0 已产 nb7c 后 hot）。读 count/W×H |
| **P1** | **C3REACH**（可选） | `0x7149A8` → `0x4_1D14A9A8` (`cmp w1,#0xd5c`；`x10`=face) | 到 count 检查的 face 数（+face 0/1 分账 + 是否 taken） | ≈sbblk ≈1,356 | `reach≈sbblk` 说明每个使能 face 都到了检查；与 RET3 互证。**默认不装**（RET3 站顺手按 x10=face 分账即可） |
| **P1** | **CIN** | `0x37DCD4` → `0x4_1CDB3CD4`（`0x37DCD0 cbz x0` 之后、adrp） | `0x37DCD0` 入口且 P≠0（含 dedup） | W1 ~**2.4×10³**；W2 ~**5.2×10³**（mini5 213/s） | 闭合：`CIN − NOFIND − FILL = dedup`；`CIN>0∧FILL=0`→看 NOFIND/dedup |
| **P1** | **NOFIND** | `0x37DD24` → `0x4_1CDB3D24`（16 槽 no-match 汇合） | 16 槽按 key 找不到 | ≈0 | `≈CIN`→key 漂移（`P+0x6C` vs `R+4` / 16 槽 / head）；`NOFIND≪CIN`→dedup 大（AC 没变） |
| **P1** | **SNAP** | `0x37DC58` → `0x4_1CDB3C58`（`0x37DC50` 入口 `mov x19,x0`） | snapshot 调用数 | W1 ~460–620；W2 ~980–1300 | `=0`→snapshot 没被调（caller 只有 `0x3796F4/0x37976C`；上游 `0x377C18/0x38A65C`）；`>0∧CIN=0`→commit 入口没到 |
| **P2** | w11 hist / face | 同 SBEVAL/SBBLK | w11 0..4 桶；face 0/1 分账；每块 eval | **mean≈0.053（a1rt 自己）**；face0/1 约对半 | `w11==1 ∧ R≠0` 占多→规则 invalid；`face1` 全 invalid→H2c 侧；per-block eval<779→ROI 缩了（解释 sb 的 580 格差） |
| **P2** | W03/DTO74（可选计数） | `0x37A288` → `0x4_1CDB0288`（`DTO+0xA074` 门后）；或 `0x37A2A0` → `0x4_1CDB02A0`（`W+0x5C03` 读） | M2 土壤：`DTO+0xA074!=0` 次数 / `W+0x5C03 bit0=1` 次数 | 0 | 两者都 >0 才谈 M2；**先直接读 `W+0x5C03` 与 `DTO+0xA074` 更省**（§2.5） |

**最小集**（预算紧时；**09:36 后把 `SP_INV` 提为 P0、`nb7c` 留一门**）：
- **5 站 ≈224 B**：`STATUS`(60)、`SBEVAL`(56，含 Σw11/w11 hist)、`S16V`(36)、`FILL`(36)、`FILLV`(36) → 「没跑 / 读了 0 / 写了没进 fill」三分。
- **8 站 ≈356 B**：+ `SBFN`(36)、`SBBLK(+zblk/tailz)`(60)、`S16I`(36) → 加 H3 判据。
- **14 站 ≈580 B（推荐；§3.3 底 320 + 新 544 = 864 ≤ 872，余 8 B）**：再加 `SP_INV`(36)、`CIN`(36)、`NOFIND`(36)、**`nb7c`(36，留一门做 Σw11↔nb7c / per-block Δnb7c 交叉)**、`GEO3`(36)、`RET3`(44，含 face 分账) → 356+36+36+36+36+36+44 = **580**。
- **可选**：`C3REACH`(52)、`SNAP`(36)、`W03/DTO74`(36) —— 装就要从 14 站里砍等价字节（例如砍 `NOFIND` 或 `SBFN`；见 §3.3 注）。

### 3.2 预期量级（**用 a1rt 自己的尺；不要用 sb 的 234/块**）

> ⚠ 修正（09:36 h3m §2.1）：a1rt 的 **nb7c/块 只有 ≈42**（preview-A：50 ms Δnb7c mean 247.6；w27p→job 数 ≈3 job/50 ms → 228×3≈678 job ×2 face=1356 块 → 56,456/1356=41.6）——**sb 窗的 234/块 是另一窗（5.6×）**。早先按 sb 密度算的 `SB≈121 / eval≈188k / mean 0.30` 是**错的**，别拿去当 a1rt 的判据；**用下表**。

| 计数 | W1 (preview-A) | W2 (录窗) | 依据 |
|---|---:|---:|---|
| `SB` / `STATUS.total` | **≈678** | **0** | w27p Δ1,587,034 ÷0.35 ÷6688 ≈678 job（h3m：~3 job/50 ms，◇），全冷假设 |
| `sbblk` | **≈1,356** | 0 | 2 face/job |
| `sb_eval` | **≈1.06×10⁶** | 0 | 1356×779 |
| `Σw11` | **≈56,456** | 0 | =Δnb7c（sb 同窗 Σw11≈nb7c；a1rt 同窗等价 ◇） |
| **mean w11** | **≈0.053** | — | 56,456/1.06M；**不是 0.30（那是 sb 窗）**；H2b 判据 `≪0.01` 仍成立（0 才叫全 7FFF） |
| `S16V` | **≈1.3×10⁴** | 0 | valid/nb7c=0.233（sb 七窗）；a1rt 自己的 valid 密度未证 |
| `S16I` | **≈1.04×10⁶** | 0 | = eval−valid（主 eval invalid；+SP_INV 见下） |
| `FILL` / `SNAP` | ~460–620 | ~980–1300 | mini5 60p 40–54/s（**不能外推**，只给数量级） |
| `CIN` | ~2.4×10³ | ~5.2×10³ | mini5 213/s |
| `FILLV` | 0 | 0 | a1rt 现状等价（若 stage B 有 valid 而 fill 看到 → >0） |
| `GEO3`/`RET3` | 0 | 0 | 无 code3 时 |
| `SP_INV`（`0x37AE10`） | **0**（`W+0x5C03 bit0=0` 先验） | 0 | M2 特支（dormant 除非 W03=1）；若 >0 ⇒ M2 |
| per-block `Δnb7c` | **均值≈42**；50 ms var/mean=25（强异质） | 0 | **末块 Δnb7c=0 ∧ Σw11=0 → M1**；h3m §2.1 |

> **通用关系**：`Σw11≈Δnb7c`（同窗）；`mean w11=Σw11/eval`；`sbblk≈2×cold`；`eval≈sbblk×779`；`S16V` 只能借 valid/nb7c≈0.233（sb 七窗）估 ≈0.233·Δnb7c；`S16I≈eval−S16V−SP_INV`。**量级只用于对账，不作判据**（判据一律「是否为 0 / 比值 / 是否相等」）。
> 若 h0 在「装完探针/整段 preview 起点」（a1rt 到 REC 起 nb7c=377,791）→ 全部 ×6.69：SB≈4,540、sbblk≈9,080、eval≈7.07M、Σw11≈377,791、S16V≈88k。
> 若 W2 的 `SB/SBEVAL/S16V` **不是 0** → 先别解释，回查窗口划分（a1rt 的 W2 gate Δ=0 是硬读数）或探针站是否装错。
> 若 W1 的 `Σw11` 与同窗 `Δnb7c` 对不上（差很多）→ **stage B 读的 plane0 ≠ gate 写的**（H2b 的直接证据）；若 `Σw11≈nb7c` 而 `S16V=0` → 规则 invalid（w11/R）而不是数据缺。

### 3.3 v95cg 的 16 站怎么改（砍 / 换 / 预算）

**v95cg 现状**：cave 872 B；16 站 = Y1(228 B) + 7 门(`w27p/g3p/vap/vcp/v6e/nb7c/patb`=7×36=252) + SCAN(120) + PICK(44) + CODE5(36) + N1A8(48) + e390/call/commit/s16(4×36=144) = 872；洞 512 B，105 字段用 292 B（0..0x150）。

**砍**：

| 站 | 字节 | 处置 | 理由 |
|---|---:|---|---|
| **Y1**（`0x389AF0`；s98/sB8/s8C/s4C/s78/sA4/state 直方图） | **228** | **砍** | state/s78/s98/sA4/sB4/s4C 已在 32 列 pdmulti（50 ms）覆盖；本轮不要再裁 state 分布 |
| **7 门里砍 6 个**（`w27p/g3p/vap/vcp/v6e/patb`；**留 `nb7c` 36 B**） | **216** | 砍 6 留 1 | a1rt 录窗 Δ=0 已证冻结；**留 nb7c** 做 `Σw11≈nb7c` 交叉 + **per-block Δnb7c**（M1 判据） |
| **call / commit / s16**（`0x389BE0` / `0x383B40` / `0x381160`） | **108** | **砍** | call==commit 已证（S+1C≡0）；s16 列 = out-record 层（=pick_nn），与 s16 表无因果 |
| CODE5 36 / N1A8 48 | | 超限时先砍 | `n1a8_null==pick_null` 已证；有 PICK 就够 |

**底**：`SCAN`120 + `PICK`44 + `e390`36 + `CODE5`36 + `N1A8`48 + **`nb7c`36** = **320 B**；砍掉 = 872−320 = **552 B 可用**。
**推荐 14 站（含已留 nb7c；新增 13 站 = 544 B）→ 320+544 = 864 ≤ 872（余 8）**（按 v95cg 站型估：简单计数 36、带 `cmp`/分支 44–52、hist 60–70、`sbblk+delta` 60）：

| 新站（hook） | 估字节 | 新字段（洞内） |
|---|---:|---|
| STATUS `0x37AF4C` | 60 | `st_h[0..8]` u16、`st_other` u16、`st_n` u32（+slot hist 可选） |
| SBFN `0x379AF4` | 36 | `sb_n` u32 |
| SBBLK/Z `0x37A3FC` | 60 | `sbblk_n`、`sb_zblk_n`、`sb_tailz`、`sb_prevval`、`sb_prev_sumw11`、`sb_prev_nb7c`（per-block Δ） |
| SBEVAL `0x37A7AC` | 56 | `sb_eval_n`、`sb_sum_w11`、`w11_h[0..4]` u16 |
| S16V `0x37AB80` | 36 | `s16_valid_wr` |
| S16I `0x37A7EC` | 36 | `s16_invalid_wr`（主 eval invalid；与 SP_INV 分开） |
| **SP_INV** `0x37AE10` | 36 | `sp_inv_n`（M2 特支 invalid 写；可加 `0x37AD38` 入口计数） |
| FILL `0x37C400` | 36 | `fill_n` |
| FILLV `0x37C97C` | 36 | `fill_valid_n` |
| GEO3 `0x713B70` | 36 | `geo3_n` |
| RET3 `0x714BD8` | 44 | `ret3_n` + `ret3_face[2]`（`x10`=face 分账） |
| CIN `0x37DCD4` | 36 | `cin_n` |
| NOFIND `0x37DD24` | 36 | `nofind_n` |
| （已留）`nb7c` `0x714B7C` | （36） | 原有字段（`Σw11≈nb7c` 交叉 / per-block Δnb7c） |
| **合计** | **544 新 + 36 旧 = 580** | 320+544 = **864 ≤ 872（余 8）**；audit 紧就砍 `NOFIND`(36) 或 `w11_h`(10) / 把 STATUS 压到 36 B |

- **可选（要装就再腾）**：`C3REACH`(52；默认不装，RET3 已按 face 分账)、`SNAP`(36)、`W03/DTO74`(36，其实直接读字节更省)、`0x37AD38`(入口计数，可与 SP_INV 合并)。
- **洞 512 B**：砍掉 Y1 的 132 B 字段与门字段 32 B + 原洞尾 176 B + gap 44 B ⇒ 给新字段 ~100 B 绰绰有余。
- **装法**：沿用 v95cg 的三批 A/B/C 同构（cave + hooks；`payload_new_*`/`desc_*`/`exp_stock`）；build 后按既有 **52 PASS Unicorn + 15 read self-test + 30 stage offline-final + 18 stage_sim = 115 PASS** 全过再上机。**同址互斥（cave 0x2900 + 洞 0x17800）：必须拔电池冷启**。
- 若「只换 7 门（252 B）」不愿动 Y1：**不够**（光 P0 12 站 ≈500 B）；至少还要砍 Y1+call/commit/s16。**Y1 还是最没用的 228 B**。
- **不要装 / 不要读错**：`0x37A3FC` 只记 sbblk 不加 delta（H3 无判据）；STATUS 只记 cold 计数不记 code 直方图（H1c 判不出）；**`0x37A7EC` 不是唯一 0x7FFF 写者**（还有 `0x37AE10` → 必须装 SP_INV）；SBFN 用 `0x37B02C` 代替 `0x379AF4` 也可以（同一事，但 0x37B02C 是 BL 的调用点，站型同 e390 的 BL 重放）。

### 3.4 不重编探针就能做的 A/B（单变量；按价值排）

| 代号 | 单变量 | 改法（PA / 命令类） | 预测 / 判读 | 评价 |
|---|---|---|---|---|
| **AB-1 去 A1（C 三元组）** | `0x84C740/48/60` 三个 u64 → old（snapshot 三元组）；eSM 回到 46→T0[46]=10→SDM10 h1v3 | `stage_pkg --pkg work/a1_decouple/build_a1_decouple.json --apply --revert`（或 pdwrite 回 3×old）；**同配置、同 preview、同录** | accept>0 回 → 几何/C 三元组有罪（H1c/H2b 根）；仍 0 → A1 无罪 | **★首选**；仅在 a1rt 确实装了 ① 时有效；若只是 pick-A1 则**别做**（静态已证到不了） |
| **AB-2 缩 preview** | 时间（0 字节改） | 冷启装探针→**不预预览（或 ≤12 s）直接录 10–25 s** | accept>0 → 问题来自长 preview 的历史/最后一次冷（H3 型）；仍 0 → 配置/几何 | **★ 最便宜**；a1/a1rt 都失败、rt 12 s 成功，这是唯一能切「preview 历史 vs 配置」的 0 改 A/B |
| AB-3 w28 32→64 | `W+0x5C66` u16 0x20→0x40（`0x4_0F875C66`） | pdwrite 2 B | **结构上改不了 invalid**（`w3==0 ⇔ w11==0`；w28 只进 w3 计数）→ 仍 0 只是印证；若 >0 无法解释 | ✗ 别当修；accept_diff 的旧建议已被 stageb §0-7 否掉 |
| AB-4 G3 150→100 | `0x4_1CDB1460/14F4` 两个 imm（回 old `#100`） | 2 word patch | 仅当 STATUS/H0 指 H1a/G3 门时；accept>0 → 门问题；否则否 | 次选（a1rt nb7c 很大，先验低） |
| AB-5 s16/10 | `0x37AB44` `mov w3,#0xa`→`#1`（`0x4_1CDB0B44`） | 1 word | 只改 score 饱和/s16 数值，**不改 valid** → 不能救 accept | 诊断用，不用于 accept |
| AB-6 复现同枪 | 无 | 同配置再打一枪 | a1/a1rt 都失败 → 再失败=确定性；偶发成功→时序/竞态 | 基线 |

> 规则：**A/B 是「改一个变量再录一枪」，不是「同枪里叠改」**；A/B 前先 `console.py probe` + 回读被改变量；每次 A/B 后同样跑 A 组直读（§2）与 §4 主判据。
> 建议顺序：**先做 A 组直读（0 改，同一枪）→ 若直读已分案（H2c/H2d）→ 直接做对应修复 A/B；否则先做 AB-2（缩 preview）看 H3 影子，再 AB-1**。别先 w28/G3。

---

## 4. 判读树（if → then；按序走，先 T0 再 T1）

```
T0 直读（同 boot，h1；§2；**先读 copy = R+0x61D0**）
 ├─ S+0xC0 == 0 ─────────────────────────────→ 「无有效 record」：读 7 个 PD_CTX[i][0]/6C/6D → H2f / 无 commit
 ├─ rs=(R−R0)/0x96B8（a1rt=4；0..15）——**record 槽；≠ PD_CTX 下标**
 ├─ ★ copy=R+0x61D0 的 0x3498（fill 真正读的 snapshot）：
 │    ├─ copy+0xAC == PD_CTX[k]+8 → 源 PD_CTX 槽 k（k=0..6；**k 未必=6**）
 │    ├─ copy+0xC0 / copy+0x192C 按 R+0x6168..B ROI 数 n_valid ← **fill 看到的就是这个**
 │    └─ memcmp(copy+0x616B, PD_CTX[k]+0xAEBC, 0x616B)：不等 → **H2f ✓**（以 copy 为准）
 │                                                        相等 → H2f ✗（这一份=槽 k）
 ├─ copy 的 block1 s16 n_valid > 0 ──────────→ H2c（走 T0a）
 │      ├─ 头 H=0 或 W=0（或 R+0x6168..B H/W=0）→ H2d（fill 0 行）→ §5.3
 │      ├─ ROI 正常 ∧ FILLV>0 ∧ accept=0 → 槽/arg10/scan（§5.2 末）
 │      └─ ROI 正常 ∧ FILLV=0 → fill 没看到 block1（比 copy+0x192C vs PD_CTX[k]+0xC728）→ §5.2
 ├─ copy 的 block0 n_valid > 0（block1=0）───→ 不是「表全 invalid」→ T4（槽/ROI/arg10）
 ├─ copy 全 0 valid → 读 flags / PD_CTX[k]：
 │      ├─ flag0|flag1 == 0 → H2a（先查 ps/desc idx）
 │      ├─ 7 个 PD_CTX[i][0] 出现 0x1xx → 该槽最后是 hot；读其 olds → T1
 │      └─ 正常（copy 与 PD_CTX[k] 一致）→ T1
 └─ block1 头 H/W=0 但 block0 有料 ──────────→ H2d（只坏 fill 行）+ 解释 block0；T1
```
```
T1 STATUS（0x37AF4C，W1 的 Δ）
 ├─ sum == 0 ───────────────────────────────→ H1b：0x37AF10 没被调（查 0x713580 / 0x8A0F10 / 0x8CAC00 / 0x849700；先疑探针）
 ├─ cold(st0) == 0 ∧ hot>0 ─────────────────→ H1（stage B 没跑）
 │      ├─ GEO3>0 → H1a-geo：f0 count≠W×H（0x713B68 / 0x714234–0x714240）→ 读 count/W/H → 修几何
 │      ├─ RET3>0 → H1c：count>0xD5C(3420)（face1 型）→ 读 count/W×H → 修几何
 │      └─ 都没：-> code 2/5/6 → H1a 配置门（job0x260 的 0x16c/0x174/0x1a4/0x1b4/0x1ac/0x1d0/0x190/0x198）
 └─ cold > 0 ──────────────────────────────→ H1 排除 → T2
       （cold>0 ∧ hot>0：对 cold 走 T2；hot 只在解释「哪些 job 没跑」）
```
```
T2 stage B（W1 Δ）
 ├─ SBFN==0（cold>0）─────────────────────→ 探针/装钩错（唯一 BL 0x37B02C 必过 0x379AF4）→ 回读站点
 ├─ sbblk==0（SBFN>0）────────────────────→ H2a：flag0=flag1=0（读 flags/desc8）
 ├─ EVAL==0（sbblk>0）────────────────────→ ROI 0 行 → H2d（读 ROI / eval per block）
 ├─ EVAL>0 ∧ mean w11=Σw11/EVAL < 0.01 ──→ H2b（读到全 7FFF plane0）→ §5.5
 ├─ EVAL>0 ∧ mean w11>0:
 │      ├─ S16V==0 → 规则 invalid（多为 w11==1∧R≠0；看 w11 hist + R/flags）→ §5.5 末
 │      ├─ S16V>0 ∧ 末表(b0+b1) n_valid==0 → T3（H3）
 │      └─ S16V>0 ∧ 末表 n_valid>0 ───────→ T4（fill 侧）
 └─ 若 S16V+S16I+SP_INV ≠ EVAL 或 Σw11 与 nb7c 差很多 → 先当探针/窗口错，别下结论
```
```
T3 H3（last-write-wins）＋ M1 / M2 / M3
 ├─ 基线：zblk>0 ∧ tailz≥2 ∧ 末表(copy) b0+b1 n_valid==0 ∧ FILLV==0 → H3 ✓（尾块 EVAL>0 且 flags=1/1）
 ├─ 末块 Σw11==0 ∧ Δnb7c==0 ∧ SP_INV==0 →  **M1**（gate 该 job 整块 all-fail）
 ├─ 末块 Σw11>0 ∧ SP_INV>0 ∧ W+0x5C03 bit0=1 ∧ DTO+0xA074≠0 → **M2**（0x37AD28 特支；只 block0）
 ├─ SP_INV==0 ∧ 末块 Σw11==0 但 Δnb7c>0 → 不是 M1/M2 → 查 w14/R（w11==1∧R≠0 等）
 ├─ 末块 eval<779 或 sbblk/flag/ROI 异常 → **M3**（没被写；旧 0x7FFF）
 ├─ tailz==0 → 最后一块有 valid → H3 ✗ → 查 H2f（slot/时点）或 h1/h2 覆写
 ├─ tailz==1 → 只 1 块 0-valid → 读 flags（是否只使能一面）/ sbblk==2×cold?
 └─ tailz≥2 但末表有 valid → 读时点问题（h2 后 preview-B 又变）→ 比 h1/h2
```
```
T4 fill / commit（W2 的 Δ 为主；W1 也看）
 ├─ FILL==0:
 │     ├─ SNAP==0 → snapshot 没调 → 上游（0x37DC50 caller 0x3796F4/0x37976C；0x377C18/0x38A65C）
 │     ├─ SNAP>0 ∧ CIN==0 → commit 入口没到（P=0?）→ 查 Punit[0]/P
 │     └─ CIN>0 → dedup=CIN−NOFIND−FILL
 │           ├─ NOFIND≈CIN → H5 key 漂移（P+0x6C vs R+4 / 16 槽 / head）
 │           └─ dedup≈CIN → AC 未变（P+0xAC == *0x1_0FA3B424）
 ├─ FILL>0:
 │     ├─ FILLV==0 → fill 读了全 invalid 或 0 行
 │     │      ├─ ROI(block1 头 / R+0x6168) H=0 或 W=0 → H2d
 │     │      ├─ ROI 正常 → 回 T2（H2b/H3）
 │     │      └─ S16V>0 而 FILLV=0 → 比 copy.s16 与 PD_CTX[k].s16：不等 → H2f（以 copy 为准）；等 → 回 T2（H2b/H3）
 │     ├─ FILLV>0 ∧ accept==0 → 槽/arg10/ROI/scan：读 S+0xC0 hist、R+0x6168、record n_le3c、desc10 arg10
 │     └─ FILLV>0 ∧ accept>0 → 成功（记录配置，收工）
```
```
兜底：以上全部自洽但 accept 仍 0（矛盾）→
  ① 复核窗口（h0/h1 是否真同 boot、是否跨了 preview-B）；
  ② 复核探针（身份式：sbblk=2×cold、S16V+S16I=EVAL、CIN=NOFIND+FILL+dedup、Σw11≈nb7c）；
  ③ 重跑同枪；不要用随机阈值补丁掩盖矛盾。
```

**一枪裁决表（最短路径版）**

| 看到 | 判定 | 立刻做 |
|---|---|---|
| `copy`（R+0x61D0）的 s16 n_valid>0；ROI H/W=0 | H2c+H2d | 改 ROI（§5.3）/ 去 A1 |
| `copy.s16` 全 invalid 且 `memcmp(copy, PD_CTX[k])≠0` | **H2f ✓** | 以 copy 为准重算；看 copy.AC 找源槽 k |
| `copy`/block1 n_valid=0；flags 0 | H2a | 查 desc8 idx / ps |
| STATUS sum=0 | H1b | 查探针/链 |
| cold=0；GEO3/RET3>0 | H1a/H1c | code3 几何（§5.4） |
| cold>0；EVAL>0；mean w11<0.01 | H2b | 读 DTO plane0（§5.5） |
| cold>0；S16V>0；zblk>0；tailz≥2；末表 0 | H3 | 再分 M1/M2/M3（§5.1） |
| 末块 Σw11=0 ∧ Δnb7c=0 ∧ SP_INV=0 | **M1** | gate 该 job all-fail；看该 job 的 gate 计数 |
| 末块 Σw11>0 ∧ SP_INV>0 ∧ W03 bit0=1 | **M2** | 0x37AD28 特支；读 DTO+0xA074/0xA07E |
| FILL=0 | fill 链断 | SNAP/CIN/NOFIND（§4 T4） |
| FILL>0；FILLV=0；ROI 正常 | 回 H2b/H3 | 同 T2 |
| FILLV>0；accept=0 | 槽/arg10 | 读 S+0xC0 hist / record |

---

## 5. 「如果……就……」——分支对策（确认后的替换实验）

> 原则：**一次只改一个变量**；每个分支先写「判据已满足」，再动。所有修改都只写 DRAM（console pdwrite/pdstream）；不碰 NAND/loader/EEPROM。

### 5.1 如果确认 **H3（last-write-wins）**：`S16V>0 ∧ zblk>0 ∧ tailz≥2 ∧ 末表 b0+b1 全 invalid ∧ FILLV=0`

先排除「tail 块是 0-eval（ROI 空）」：看尾块 EVAL 增量是否为 0；再看 flags 1/1。**然后先按 M1/M2/M3 分型**（`offline_h3_mechanism`，决定「修输入」还是「防覆盖」）：
- **M1（末块 Σw11==0 ∧ Δnb7c==0 ∧ SP_INV==0）**：最后一块是 gate 整块 all-fail（数据/门）→ **不是锁存能修的**；看该 job 的门（g3/w27/v6/patb；可临时把 6 门装回或读 gate 计数）、先 AB-2 缩 preview / AB-1 去 A1 / AB-4 G3。→ 目标 = `Δnb7c` 别为 0。
- **M2（末块 Σw11>0 ∧ SP_INV>0 ∧ W+0x5C03 bit0=1 ∧ DTO+0xA074≠0）**：0x37AD28 特支把 valid 覆盖成 invalid（只 block0）→ **关它**：把 `W+0x5C03` bit0 写 0（W 是 EEP 影子；等同改 W02 byte1，`0x4_0F875C03`），或 NOP `0x37A2A4 tbnz #0`，或清 `DTO+0xA074`；然后看 accept。**改输入优先于锁存**。
- **M3（末块 eval<779 / sbblk/flag/ROI 异常）**：这块没被写（旧 0x7FFF）→ 修 ROI/flag/时点（§5.3 / H2f）。
- 只有 M1/M2 都排掉、`S16V>0 ∧ zblk>0 ∧ tailz≥2` 仍成立，才是「真 last-write-wins」的锁存/防覆盖实验（下面 1–4）。

1. **补观测（不改行为）**：
   - **valid 快照**：在块尾（下一次 `0x37A3FC` 入口）若 `S16V−prev>0` → 把**上一块的 779×i16** 拷到 shadow（DRAM 临时区）→ 录后读 shadow：若 shadow 有 valid 而末表 0 → **H3 直接证**；再画「每块 valid 数」的时序。
   - **fill 前快照**：每次 `0x37C400` 入口前把 `R` 的 s16（`R+0x6290`/`R+0x7AFC`）n_valid 记一笔（或在循环里每 N 次把表读回主机）。
   - **w11 hist 已装**；尾块 w11=0（真全 invalid 数据）还是 w11>0（规则 invalid）由此分。
2. **锁存 / 防覆盖（diag patch，证 H3 后第一刀）**：
   - **valid-sticky**：在 `0x37A7EC`（invalid `strh 0x7FFF`）**及 `0x37AE10`（M2 写者）**前插 `ldrh w4,[x1,#4]; cmp w4,#0x7FFF; b.ne skip`——**已有的 valid 不再被 0x7FFF 盖**。预期：录后表保住了 ~1.3×10⁴ valid → `FILLV>0` → `accept>0`。副作用：valid 可能过期；只当证伪/证明用。
   - 或 **块级锁存**：每块开始记 `valid_before=prev`；块尾若 `valid>0` 则把该块 779 s16 复制到 shadow，并标记「last valid block」；fill 读 shadow（=改 fill 输入）。这是「在 fill 后立刻保存快照 / 复读 valid 表」的落地版。
3. **改 fill 的输入**（让 fill 用有 valid 的那张）：
   - (a) 若 `S16V>0` 但 `FILLV=0`：先确认 **`copy`（`R+0x61D0`）的 `copy+0xC0`/`copy+0x192C` 是否也被盖**（n_valid）——若 copy 是旧 valid 而 `PD_CTX[k]` 是新的 invalid / 或相反 → **commit/snapshot 时点**问题：把 `0x37DC50` 的快照 / `0x37DCD0` 的 commit 改成「只在 blocks valid>0 时做」或「先存 valid 再等」。
   - (b) **commit 门**：在 `0x37DCD0`（或 `0x37DC50`）入口插「上一块 valid>0 才继续」→ 全 invalid 的冷不再把好 snapshot 换掉 / 不再 fill 清零。
   - (c) **直接填**：从 shadow 表的 779 s16 重跑一次 `0x37C400`（或把 `P+0xC0` 改成 shadow 指针再 fill）——危险/大改；放最后。
4. **避开最后一次**（不改代码）：**缩 preview**（AB-2）：在 preview-A 里 `S+70/S+74` 出现 main 候选 / 表刚 valid 时**立刻录**；或把 `w28/G3` 等「让 valid 更常见」的旋钮试试（先验低）。
5. **找 why**：尾块 `status`（是否 code 0 全冷）、w11 hist、flags；若是「w11=0 的块」→ 改 **输入**（G3/v6/w28 等），不是 fill。
6. **不要**：只读一次末表就断言「表永远全 invalid」；不要把 `tailz` 单独当 H3（要 flags+eval）；**不要只锁存不查 M1/M2**（若 M1，锁存会锁住旧 valid 但输入永不再 valid）。

### 5.2 如果确认 **H2c（block1 有 valid、block0 全 invalid）**

**注意**：A4=0 时 pass1（`arg10=1`）读 **block1**，fill 也读 two-face；所以 H2c **单独不能解释 accept=0**，它必须再叠一个条件（H2d / FILLV=0 / slot / arg10）。先找叠加项，别急着改：

1. 读 **`copy+0x192C`（=R+0x7AFC；即 fill 的 block1 输入）n_valid** 与 `Punit[0]+0x192C`、`PD_CTX[k]+0xC728` 三者是否同 valid；`R+0x8114` u32 hist。若 copy 没带 block1 → 是 P 快照/时点（H2f）。
2. 读 **block1 头 ROI** 与 `R+0x6168..B`：H/W=0 → **H2d**（走 §5.3）。
3. 读 **`desc10[A4]`** 的 `+0xC` / `+0x10`（A4=0 的 row0 应=`0 / 1`，对应 pass0 arg10=0、pass1 arg10=1（arg11=0））；`0x381D90` 的 pass0/pass1 两趟是否都跑（可加 pass 计数）→ 若 pass1 没跑（arg10 恒 0）→ **修 desc10 或 pass 循环**。
4. 若 `FILLV>0` 而 `accept=0`：`FILLV` 的 valid 格如果来自 block1 的 ROI，scan 应按 `block(arg10=1)` 读 T2 → 读 `R+0x30C4+16i` 的 score 是否 ≤0x3C（n_le3c）；若 T2 有 score 而 skip_score 100% → 是 scan 的 arg10/槽错（H2f），不是数据。
5. 若 **ROI 正常、snapshot 正常、FILLV>0 仍 accept=0** → 矛盾（先查槽/S+0xC0/arg10）；**不要**靠改 block1 数据硬凑。
6. **实验（确认 H2c 且确认 fill 看不到 block1 时）**：
   - **把 block1 s16 复制到 block0 的 779 表**（diag；让 `copy`/P 的 block0 也有 valid）→ 若 accept 立刻 >0 ⇒ 证明数据可用、问题在「哪一块被读」；反之说明还有 fill/ROI 门。
   - **改 fill 的输入**：把 fill 的 `s16` 读取基址从 `P+0xC0+2*(face*0xC36+idx)` 的 face1 段指到 block1（应当已如此）；若 face 循环 `w28` 恒 0（只跑 face0）→ patch `face` 循环。
   - **ROI 改到包含 block1 的 valid**：若 valid 落在 ROI 之外 → 把 block1 头 `+7/+8` 设 41/19（或 `R+0x6168..B`）。

### 5.3 如果确认 **H2d（block1 ROI 空 → fill 0 行）**

确认：block1 头 `+5..+8`=`(col0,row0,W,H)` 的 **H=0 或 W=0**；`R+0x6168..B` 同样为 0；`0x37C400` 行循环 0 次（FILLV=0、record 全 0x00FF）。ROI 公式（`0x379B4C–0x379BAC`）：
```
W = min(W_raw, 41)                    ; W_raw = u16[DTO+0xC]  → block+7
H = (H_raw < 77) ? H_raw>>2 : 19      ; H_raw = u16[DTO+0xE]  → block+8
col0 = (coloff>2)? (coloff-2)&0xff : 0 ; coloff=u16[DTO+0x10] → block+5
row0 = (rowoff!=0)? (rowoff>>2)&0xff: 0; rowoff=u16[DTO+0x12] → block+6
```
1. **读 raw**：`DTO+0xC..0x13`（face0）与 `DTO+0x5044..0x504B`（face1，+0x5038）；正常 45/76/0/0。若 `H_raw∈{1,2,3}`→H=0；`W_raw=0`→W=0；`H_raw≥77`/`W_raw>45`→row0/col0 大数异常。
2. 读 `count/W×H`（`workbuf+0x49940/44/46`；拿不到用 DTO 的 raw）：`count==W×H` 是否成立（0x713B68 只查 f0）；**看 f0 与 f1 的 raw 是否不同**（为什么只 block1 空）。若都正常而 block1 头=0 → 是 stage B 头写入问题（回 0x379B9C 区查）。
3. **先疑 A1/几何**：a1 的 `D45/D49`（0x03060813/0x070A0611）与其它窗（0x04050914/0x070B0711）不同 → **先做 AB-1 去 A1**；若 ROI 回到 (0,0,41,19) 且 accept>0 → 定案。
4. **临时 diag（改 ROI 一行）**：把 `0x379B9C–0x379BAC` 的 H 计算强制 19（`mov w0,#19`），或把 block1 头 `+7/+8` 写 41/19（在 fill 前）；或改 commit 的 ROI copy 源为 `block0` 头/常量 `(0,0,41,19)`（`0x37DD7C–0x37DDA0` 把 `P+0x191C+5..8` → `R+0x6168..B`）。预测：FILLV>0、accept>0（**前提**：block1 的 s16 真有 valid；若它也是全 invalid，则还叠 H2b/H3）。
5. **不要**：把 H2d 当唯一根因（它不解释 block0 的 0x7FFF / stage B 为什么全 invalid）；不要只读 block0 头（会被 stage B 改写）。
6. 若 H2d+block1 全 invalid → 回 T2；若 H2d+block1 valid → 上面 4 应把 accept 拉回。

### 5.4 如果确认 **code3 hot（H1a-geo / H1c）**

- **geo 型（GEO3>0，0x713B70）**：f0 `count≠W×H` → 该 job 连 gate 都没跑（**无 nb7c**）。读 `count`、`W_raw`、`H_raw`（DTO+0xC..0xE；workbuf+0x49940..）。可能是 `h2v2(18)` 几何与 W/H 对不上（**A1 三元组的头号嫌疑**）、或 count 被放大了。
- **超限型（RET3>0，0x714BD8；0x7149A8 的 count>0xD5C=3420）**：face 级检查（flag 门后、element 循环前）；**face1 超限时 face0 的 nb7c 已计入** → 这就是「nb7c 很大却无 stage B」的 H1c 路径。读 count 与 W×H；`count>3420` 说明几何/计数 > 45×76。
- **修法**（单变量、按序）：
  1. **AB-1 去 A1（C 三元组）** → 回 eSM46→T0[46]→SDM10 h1v3（W/H 正常、geometry 回 45×76）→ 若 accept 回 → 定案；
  2. 若不能去 A1 → 把 job 的 count/W/H 弄回一致（改 h2v2 的几何/窗口；或做 A1 的「只修几何」变体）——属工程改动，先离线算好；
  3. **不要** NOP `0x7149AC b.hi` 来绕过 count 门（count 可 >3420，后续 element 循环/缓冲边界未证；可能 OOB）。
- **2/5/6 型**：读 `job0x260` 字段（2 型：`+0x190==0` 或 `+0x16c>8`、`+0x174>8`、`+0x1a4/+0x1b4/+0x1d0∉{0,1}`、`+0x1ac∉{3,4,6,8,9}`；5 型：`+0x198 ≤ 0x49B4F`（缓冲尺寸门）；6 型：HW 失败 `0x10c3c00`/`0x94c`）→ 这些是配置/参数门（不是数据差）；先 AB-1 回滚最近改动，code6 复跑/查 HW。
- 若 code3 确认后你选择先确认 **H1c/H1a** 再动：**别在同一枪改几何**（要在下一枪做单变量 A/B，见 §3.4）。

### 5.5 如果确认 **H2b（mean w11≈0；stage B 读到全 0x7FFF plane0）**

- 先做（0 改）：
  1. 读 `0x1_16EA66F0`（最后 cold 的 DTO 指针）→ `DTO+0x14` 的 4-phase plane0：按 `idx=180·row+45·p+col+2`，数 `s16≠0x7FFF`；**同时**读 `PD_CTX[k]+0x1C`（=x21+0x14；k=copy.AC 匹配的源槽）；`DTO+0xADE0` flags。
  2. 若 DTO plane0 **有 valid**（应≈nb7c 的量级）而 stage B 的 w11=0 → **读的块/face/时点不对**（H2b2）：读 `x21` 基址/`x20` face/`x30` 偏移、slot、`0x1_15C8706C`；重核 `0x37AF10` cold 的 DTO 是否 = gate 写的 DTO（slot vs DTO idx）。
  3. 若 DTO plane0 **全 0x7FFF** 而 nb7c>0 → gate 的 valid 写到别处 / 事后被清（`0x8BC0D0` memset DTO 的时点、0x37AF10 的 memcpy 时点）；比 `Σw11` 与 nb7c 的Δ是否对得上。
- 实验：
  - **AB-1 去 A1**；**AB-2 缩 preview**（都是单变量）。
  - **改 stage B 的输入**：在 `0x714820` 返回前把 plane0（或 gate 后的 DTO 有效段）复制到安全 shadow/直接让 `0x37AF10` 冷支用它；或把 `0x37AF10` 的 `memcpy(PD_CTX←DTO, 0xE2B0)` 时点改到 gate 之后（现应如此）→ 先看 `0x37A530` 的 `x1` 地址与它对比。
  - 加一个 **Σw11 与 nb7c 的同窗比**：`Σw11≈nb7c` 而 S16V=0 → **规则 invalid**（不是 H2b）：看 `w11==1 ∧ R≠0`（`R=2` 的 face1 需要 w11≥2）；读 w11 hist / R/flags；若是数据质量（w11 多为 1）→ 想办法抬 w11（G3/w28 —— 但 w28 不动 validity），或改用 face0 的 R=0 规则。
- 不要：拿「w11 全 0」直接改 s16/阈值；先用 `Σw11 vs nb7c` 判「读错」还是「没写」。

### 5.6 如果确认 **H2f（slot / 时点 / hot 残表）**

**H2f 的准确含义**：我们读的 `PD_CTX[k]` 不是 fill 实际读的 snapshot 副本（`copy=R+0x61D0`）。三形态：**f1** 源槽不是 k；**f2** 同槽被后来的 cold 覆盖（a1rt 录后还有 74 s preview-B：Δw27p=+11.0M、Δnb7c=+245,765）；**f3** 槽号误认（`0x15C8706C` 是最后完成槽，不是 snapshot 源）。**H2f 不是 accept=0 的独立解释**（无论真/假，record 全 0x00FF + byte0[R]=1 已要求实际 fill 输入 `copy` 在 ROI 内全 invalid 或 ROI 空）——它只决定「该拿哪块当证物」。

- 判据（§2.4.1）：`copy.s16 != PD_CTX[k].s16` 或 `copy.AC != PD_CTX[k]+8` → **H2f ✓（以 copy 为准）**；相等 → H2f ✗（这一份就是 k）。`copy` 有 valid 而 record 仍 0x00FF → 不是 H2f（查 ROI/fill/record 偏移）。
- 读 7 个 **`PD_CTX[i][0]`**（`0x1_15C22500+i*0xE2B8`）＋`PD_CTX[i]+8` AC＋`PD_CTX[i]+0xAEBC` n_valid；`0x15C8706C/6D/70`、`head`、`Punit[0]/Punit[8]`、`0x1_15C21E80` ready。**`[0]==0x1xx`** → 该槽最后是 hot；其 block0 是上一轮 cold 旧表 → 找 `[0]==1` 的其它槽。
- 若 `S+0xC0` 在读中变了（读前/读后不一致）→ 这次快照作废、重读；或等一帧稳定。
- 时点：**h1 必须在停录后立刻读**（preview-B 74 s 会再 cold/fill）——h1/h2 对比；h2 与 h1 不同 → 你的「末表」是后改的。
- 下一包探针（钉源槽/轮转；本包**没含**，有余量再加）：`0x37DC50` 入口记 `srcslot=(x0−0x1_15C22500)/0xE2B8` 与 P；`0x37DCD0` 入口记 P/P+0xAC；`0x37C400` 入口记 x0/P、R；`0x37B650`/`0x37B6A0` 记分配；`0x37AF10` 记 w6（PD_CTX 槽）直方图；`0x37DE40` 记返回的 record 槽。
- 修复：若最后是 hot 且其 code=3 → 回 §5.4；若源槽 k≠读的槽 → 按 k 读；若 copy 与 PD_CTX 不同 → 用 copy 重算。

### 5.7 如果确认 **H1b（sum==0，0x37AF10 没被调）**

- 先查是不是**探针/装钩**：回读 `0x37AF4C` 处的指令、`0x379AF4`、`0x37B02C` 三处 hook 字；确认批 C 已装（上次 `sbfn=0` 就是批 C 没装——h3 §2）。
- 加 3 个简单计数：`0x713580`（PBLM 完成函数入口）、`0x8A0F10`、`0x849700`；看链断在哪。静态：`0x713580` 全函数只有 1 个 ret（`0x7137ac`），3 个 blr 都汇到 `0x7137a4` → 所有出口都会回调；`0x8A0F10` 的 status[+4] 恒 0 无早退；`0x8CAC00`/`0x849700` 是通用 call-through；表项 `{ring[idx],0x37AF10}` 由 `0x849740` 写。**静态链无早退 → 先疑探针/覆盖**。
- 若链真的断（例：`0x713580` 没进）→ 回 `0x714670`/`0x8A1160`/`0x8BC0D0` 的 job 派发；属另一立项。
- 不要：因为 `sum==0` 就直接去改 `0x37AF4C` 的 `cbz`。

### 5.8 如果 accept 回 >0（任何 A/B 之后）

- 记下：改了什么（1 个变量）、同 boot 的 `S+70`/`S+74`/`S+78`/`state`、`FILLV`/`S16V`、`R+0x61CC anchor`、record n_le3c；
- 判这是「真修复」还是「只解 accept」：看 `S+74` 是否在 `[A8,AC]`、`D0` 是否不走端点、state 是否 main → 才谈收敛（§state_sweep）。
- 不要一成功就把多个改动叠上去；先固化为「可复现最小配置」。

---

## 6. 上机最小流程（7 步；每步命令类 / 输出文件名）

> 前提：沿用 04da:2380 console 路线（不用 2370/EL3 桩）；只写 DRAM 的探针区/已知数据区；不写 NAND。**同址互斥**：cave 0x2900 + 洞 0x17800 上旧探针还在 → **必须拔电池冷启**再装新包（旧包 live 会被 stage 拒；且写了也不生效）。
> 设本次 tag = `ns1`（下一枪 1），下文 `<tag>` = `ns1`。

| 步 | 做什么 | 命令类别（例） | 产出 |
|---|---|---|---|
| **S0** | 冷启→2380 | 拔电池→正常开机→插 USB-C；`python3 work/dbgacm/console/console.py status`；`probe`（devmem3 验收） | `logs/…`；确认 `/mnt/rfs2/usr/pvc/bin/devmem3` 可读 `0x4_…` |
| **S1** | 推工具 & 基线 | `console.py push work/dbgacm/pdwatch/pdmulti /tmp/pdmulti`、`pdstream`、`pdwrite`；`console_stage.py baseline`（确认 stack/探针目标=old；hole/cave 空） | `logs/…` |
| **S2** | 装新包 + 回读 | `console_stage.py stage-ns1`（或 `stage_ns1.py --apply --batch a/b/c`）→ `verify` → 读洞**全 0 初始化**；**读 h0**（512 B 洞 raw + 要的直读快照） | `ns1_hole_h0.raw` / `ns1_h0.json`（可无）；`ns1_h0_meta.json` |
| **S3** | 同 a1rt 配置 + 记录基线 | 按 a1rt 同配置（S6 + v6 开 [+ 是否 A1 按 §3.4 选择]）；回读 `W+0x5C66`=32、`W+0x5C20`=48、`T0[46]`=10、`S+A4`…；记录「本枪变量」（0 改首枪=无） | `ns1_cfg.json` |
| **S4** | 预览期采集（**W1 就在这里**） | 相机先 preview 同 a1rt 节奏（~10–12 s + 可按需更长）；`console.py run "/tmp/pdmulti 50 2200 <新 32 列 + S+0xC0 lo/hi…> > /tmp/pdmulti_60p_ns1.txt 2>&1 &"`；或 `pdstream 0x41a017800 128 0 50`（新洞全字段时间线） | `pdmulti_60p_ns1.txt`（50 ms 时间线）；`ns1_hole_ts.bin/txt` |
| **S5** | 录（W2） | 60p FHD FULL 16:9 8bit；录 10–25 s（a1rt 同型 24.55 s）；**记 REC 起/停行号**；`pdmulti` 继续 | 同上（时间序列已含 W2）；stop 备注 |
| **S6** | 停录→**立刻**同 boot 直读（h1，<1–2 s） | ① 读 `S+0xC0`（rs）与 `Punit[0]`→P；② **读 `copy=R+0x61D0` 的 0x3498 B**（≤512 u32/次×7）；③ `copy+0xAC`（AC）↔7 个 `PD_CTX[i]+8` → 源槽 k；`copy+0xC0`/`+0x192C` n_valid；`memcmp(copy+0x616B, PD_CTX[k]+0xAEBC, 0x616B)`；④ 读 7 个 `PD_CTX[i][0]`、`+8`、`+0xAEBC` n_valid→命中 k 的 block0/1 全量（各 0x186C，≤512 u32/次×8）；⑤ flags（`PD_CTX[k]+0xADE8` 16B）、block1 头 ROI（`PD_CTX[k]+0xC71D..20`）；⑥ R 元数据（R+0、+4、+0x6168..、+0x61B8/61C4/616C/61CC、record hist）；⑦ `0x15C8706C/6D/70`、head、`Punit[8]`；⑧ `S+0/A4/A0/78/98/70/74/B0/D0/2C/30/34/3C/40/4C` + `W+0x5C03` + `DTO+0xA074`；⑨ 读新洞 `pdstream`；⑩ 再读 `S+0xC0` 确认没变 | **见 §6.1 文件命名** |
| **S7** | （可选）h2 / A/B | 等 preview-B 30 s 再读一次（`ns1_h2.*`）；或做 §3.4 的 AB-2/AB-1（改 1 变量→同流程→`pdmulti_60p_ns1_ab1.txt`） | `ns1_h2.raw`…；`ns1_ab1_*` |

**6.1 文件命名（照抄）**

| 文件 | 内容 |
|---|---|
| `work/round11/ns1_hole_h0.raw` / `ns1_hole_h0.json` | 装完探针/预览前：512 B 洞 raw + 解析（全 0 基线） |
| `work/round11/ns1_hole_h1.raw` / `ns1_hole_h1.json` | 停录后立刻：512 B 洞 raw + 解析（h1−h0=W1+W2） |
| `work/round11/pdmulti_60p_ns1.txt` | 50 ms × N 时间线；`#f` 行逐列标出地址（只读；**先重定向到相机 /tmp，再取回**） |
| `work/round11/ns1_copyP.raw` | **`R+0x61D0` 的 0x3498 B = fill 的输入 P 副本（第一决定项）** |
| `work/round11/pdctx60_ns1_block0.raw` / `_block1.raw` | **源槽 k** 的各 0x186C 整块（头 0x10 + s16 + u32 + bit）；k 由 `copy.AC` 定；同时留 `PD_CTX[6]` 的作对照 |
| `work/round11/pdctx60_ns1_flags.raw` | `PD_CTX[k]+0xADE8..0xADF7`（16 B：flag0/recval0/flag1/recval1） |
| `work/round11/pdctx60_ns1_all7_nvalid.json` | 7 个 `PD_CTX[i][0]` / `+8` AC / `+0xAEBC` n_valid（i=0..6） |
| `work/round11/ns1_m2bytes.json` | `W+0x5C02/5C03`、5 个 DTO `+0xA074`、`+0xA07E` 抽样（M2 门） |
| `work/round11/pdmeta_ns1.json` | `S+0xC0`/rs、`Punit[0]`、copy.AC→k、R 元数据、7 槽、`0x15C8706C/6D/70`、desc8 idx、S/ST/W/cam 字段、判读结论 |
| `work/round11/ns1_read.json` | 读侧判读（可直接复用 `read_v95cg.py` 同构；新增字段扩展） |
| `work/round11/ns1_h2.raw` / `ns1_h2.json` | （可选）preview-B 后再读一次 |
| `work/round11/pdmulti_60p_ns1_ab1.txt` | （可选）A/B 枪的时间线 |

**6.2 读序 & 取数技术点**

- 直读顺序：**`S+0xC0`（rs）→ `Punit[0]`→P → `copy=R+0x61D0`（0x3498，7 次 pdstream）→ copy.AC 找 k → `PD_CTX[k]` block0/1 → flags/ROI → R 元数据 → 7 槽 → S 字段**；每段前后可各读一次 `S+0xC0` 判是否滑槽。**先读 copy（填输入证物）再读 PD_CTX[k] 原位**。
- 读 779 s16 用 `pdstream`（≤512 u32/次）或 `console.read_bytes`（内部同）：1 次进程 mmap 几 ms；**不要用 devmem3 逐字**（400+ 次命令会跨 commit）。
- 读大小端：所有表 little-endian；`pdstream` 每行 = `<t_ns_hex> <u32_hex>…`；解析 `#f` header 的地址列（别按位置猜）。
- 读回后**先做 5 条身份式**：`S16V+S16I+SP_INV==EVAL`、`sbblk==2×cold`（两 flag 全开）、`Σw11≈nb7c`、`CIN−NOFIND−FILL==dedup`、`copy.AC∈{PD_CTX[i]+8}`。任一条破 → 别下结论，先怀疑探针/窗口。
- **读前/读后 `S+0xC0` 不一致** → 快照作废重读（或改用没有 preview 的间隙）。
- **时间线**：`pdmulti_60p_ns1.txt` 里要标出 REC 起/停的行（a1rt 的 229/720 就是例子）；W1/W2 的 Δ 用相同行号切。

**6.3 安全 / 回滚**

- 只读 DRAM（console devmem3/pdstream）；探针安装走既有 console_stage（写 cave 0x2900 / 洞 0x17800 / hooks）→ **不写 NAND/loader/program#0/EEPROM**。
- 回滚 = 拔电池/电源周期（DRAM 易失）→ 旧探针/栈自动清；电源周期前先 `console.py unbind`（否则下次可能不枚举，见 console 文档）。
- A/B 写（pdwrite）只动已列地址；每次写前先读 old、写后回读；同 boot 改完要记住「当前变量」，下一枪前恢复或重新冷启。
- 任何 `x` 值、`S+0xC0` 都不能跨 boot 复用。

---

## 7. 边界 / 未决（诚实声明）

1. 本报告**未连相机**、未改除本文件外任何文件；所有地址由 `work/compress_pr_app.bin`（V2.7，`75a4946f…b333`）+ 既有报告推导；除核对 hook 处指令外未做新的反汇编。
2. **a1rt 的 block1 / flags / ROI / `R+0x61D0` copy / R 元数据 / 7 个 PD_CTX 槽 / S+0 都未读（○）** → H2c/H2d/H3 的「第一次裁决」只能等下一枪直读；本计划的树按「读到的值」分支，不预设结论。
3. `a1rt` 的「a1」是哪套补丁（C 三元组 vs pick 0x37F524）没随数据落盘（stageb §7-2）；§3.4 的 AB-1 以「a1rt 装了 C 三元组」为前提，**先确认再打**。若只是 pick-A1 → 改 AB-2（缩 preview）。
4. 预期量级（§3.2）是按 a1rt 的 W1 Δnb7c 与 sb 窗同型/密度外推（◇）；不是实测；只能当数量级与身份式基准。
5. 「fill 率 40–54/s / snapshot 率 / CIN 213/s」来自 mini5 60p 旧轮，**不能外推**；只给量级。
6. `0x37AF4C` 的 status 直方图在 **W1** 的预期 total（≈678）依赖「全冷」+「w27p→job 数 ≈678」假设；若真读到 hot 混合，先看 code 桶再套树；若 job 数不同（nelem 比 0.35/6688 是 ◇）按比例缩放即可。
7. H3 的「量级」已被说明为可用 block 级 ICC 解释（h3 §1.4），**也不是证据**；判断只看 tailz/zblk + 末表 + FILLV；**机制分型 M1/M2/M3 见 §1 / §4 T3**。
   7b. **09:34–09:36 的两份新报告更正了三个口径**（已全篇并入）：rs/ps 两套下标、`Punit[0]`≠`P_cur`、fill 读 `copy`（`R+0x61D0`）；另有 M2 第二 0x7FFF 写者 `0x37AE10`、空 DTO→w11=4→valid、`0x37A3FC`=face 循环。**旧文里「`S+0xC0`=slot4 ⇒ `PD_CTX[4]`」「`P+0xC0`=`0x4_0FDF8A58`」「`0x37A7EC` 唯一 0x7FFF 写者」均按本报告更正**；`MASTER_CHAIN_BIBLE` §0.1 的 `P_obj=P_cur−0x61D0` 是算术别名、不是可读对象（slot_snapshot §2.4）。
8. 本计划不含「改真机固件 / 改 NAND / 刷机」；所有 A/B 都是 DRAM 临时变量或探针包，冷启即回。
9. 复算引用：`sb_console_h1.json`（eval 262,722 / valid 20,179 / w11 mean .3006 / R0=169×779）、v95nx 订正表（h3 §3.1）、`pdmulti_60p_a1rt.txt` 行 0/228/229/719/720/2199 的 nb7c=321,163→377,619→377,791→623,556、W1 Δw27p=1,587,034。
10. **来源归并（本计划对旧建议的取舍）**：STATUS 直方图 + H0 ← coldhot §6.1（不再只记 cold 计数）；SB/EVAL/valid/block ← stageb §6.1；block1 + flags + ROI + desc8 + 7 槽 ← h2 §6；zblk/tailz + FILLV + 末表 ← h3 §5；FILL/CIN/NOFIND/SNAP/FILLV ← fill §3.1；GEO3/RET3 ← coldhot §6.1 / h2 §0-15；S+0/S+2C/D9/DA/ST+4 ← state_sweep §8.1；S+6D/S+B8/s98 ← callgate §6.1；**copy/R+0x61D0 三件套 + rs/ps 更正 + Punit[0] ← slot_snapshot_h2f §2.4/§4.1；SP_INV/0x37AE10 + M1/M2/M3 + 空DTO→valid ← h3_mechanism §5**；A/B ← accept_diff §0.6 + 本报告 AB-1（去 C 三元组）/AB-2（缩 preview）。**没采纳**：`w28→64` 当修法（stageb §0-7 已否）、只读 block0、只增加 4 站却不装 STATUS（分不了 H1）、把 `0x37A7EC` 当唯一 0x7FFF 写者（漏 M2）。

---

*本文件为唯一产出（`work/round11/NEXT_SHOT_PLAN_20261218.md`）；未连相机、未改其它文件。*
