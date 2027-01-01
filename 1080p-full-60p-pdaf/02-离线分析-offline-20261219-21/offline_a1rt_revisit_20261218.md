# round11 · offline：a1rt accept=0 重审 —— `0x381D90` 两趟 pass 的 gate / arg10 来源 / desc10 vs desc8 / 新候选与判据

> 2026-12-18 12:42–13:0x｜子代理 `a1rt-revisit`｜**全程只读离线**：未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM；**只新建本文件** `work/round11/offline_a1rt_revisit_20261218.md`，未改其它任何文件。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`，capstone 5.0.7 直读）。
> 数据：`pdmulti_60p_a1rt.txt`、`pdmulti_60p_ns1.txt`、`pdmulti_60p_w28.txt`、`pdmulti_60p_s16scale2.txt`、`pdmulti_60p_a1.txt`、`pdmulti_60p_s16scale.txt`、`pdmulti_60p_qualfields.txt`、`ns1_t0_ns1_123107.json`、`ns1_record_summary.json`。
> 口径：**file** = 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、`D=0x1_15C89050`、`desc10=0x1_1DF36CF8`（file `0x1500CF8`）、`desc8=0x1_16E5B2A8`、`PD_CTX=0x1_15C22500`（7 槽，步 0xE2B8）、`R=[S+0xC0]`、`P=[Punit[0]]`。**本文指令地址一律 file。**
> 证据级：**◆** 逐指令/逐字节/直读/纯算术｜**◇** 控制流+读数自洽的强推断｜**○** 缺 live/未证。
> 行号：**0-based 数据行**（与 `offline_accept_diff_20261218.md` 一致）。a1rt 录窗=233–719；ns1 主窗=311–747。

---

## 0. 一页纸（先看这 20 条）

### A. 两趟 pass 的 gate（题面 1）

1. **◆ 0x381D90 的两趟 pass 是固定 2 次循环，无条件跑，不看 pass0 的结果。** `w20=0`（`0x381EA0`）→ pass0 → 尾 `0x3821D0 cbnz x20,0x382230`（false）→ `0x3821D4 w2=zone_count; 0x3821D8 x20=1; 0x3821DC b 0x381EB0` → pass1 → `0x3821D0 cbnz x20` 成立 → 才去 `0x382230` 的合并/选趟。
2. **◆ 循环里没有「pass0 得 0 就跳过 pass1」的 gate**（全函数只有 `0x3825F0` 一个 `ret`；所有到 `0x3825B8` 收尾的 b 全在 `0x382230` 之后=两趟都跑完；`0x381F00–0x3821D0` 内的分支全部回接到 zone 循环/本趟尾部，没有提前退出）。**唯一的两处「跳过」是**：① `0x381EC0 cbz w2,0x3821C4`（**zone 数==0** → 两趟都只做 pass 变量自增、不做 zone 循环；仍然是 2 趟）；② `0x3820DC cbz x8,0x382148`（**R==0** → 每条 out record 不调 `0x380FB0`，但这是对**所有 pass** 的，不是 pass1 专属）。
3. **◆ arg10 的读取链（每趟一个，来自 `desc10[ A4 ]`，不是 desc8）**：
   `0x388338 ldr w22,[x21,#0xa4]`→`w22=u32[S+0xA4]=A4`；`0x3883C8 ldr x24,[0x388ed0]`=`0x1_1DF36CF8`=desc10 基址；`0x3883D0 madd x0,x22,#0x14,x24`→`desc10+0x14*A4` → 作 `0x381D90` 的 req[0]。
   进函数后：`0x381DC0 ldr x24,[x1]`（desc 指针）；`0x381E64 ldr w0,[x24,#0xC] → [sp+0xDC]`=**arg11（两趟恒 desc[+0xC]）**；`0x381E9C add x1,x24,#0xC → [sp+0xB0]`；**pass 顶部 `0x381EB0`: `x3=[sp+0xB0]; w3=[x3]; [sp+0xF0]=w3`=arg10**（pass0 → `desc[+0xC]`）；`0x3821C4 add x1,x1,#4; [sp+0xB0]=x1`（pass1 → `desc[+0x10]`）；`0x382124 ldr w0,[sp+0xF0]; str [sp,#0x10]` → `0x380FB0` 的 `[sp+0x170]`；`0x380FDC ldr w2,[sp+0x170]`；`0x380FE8 madd x0,arg10,#0x186C,R; +0x6280`=**block(arg10)**；再经 `0x381054→[sp,#8]`→`0x380560` 的 `[sp+0x28D8]`（`0x38058C`）→ `R+0x30B0*arg10+8` 候选表/record 表。**⇒ 早前「arg10=[sp+0x28D8]」与「每趟的 desc 字段」两者都对，是同一量在两层函数里的不同栈位。**
4. **◆ 所以 A4=0（本次 a1rt 采样全窗 0）⇒ pass0：arg10=0,arg11=0 → block0/表1；pass1：arg10=1,arg11=0 → block1/表2（bit 表 OR block0）。** A4=1 → desc10 row1（(1,0)）把两块对调；A4=2..9 → 同 row0 的 (0,1)。
5. **◆ `desc10`（file `0x1500CF8`，10×0x14）逐行直读**（+0=行/A4、+4=recval0、+8=recval1、+0xC=pass0 arg10、+0x10=pass1 arg10）：

   | row | file | +0 | +4 | +8 | +0xC | +0x10 | (arg10 pass0, pass1) |
   |---:|---|---:|---:|---:|---:|---:|---|
   | 0 | 0x1500CF8 | 0 | 0 | 2 | 0 | **1** | **(0,1)** |
   | 1 | 0x1500D0C | 1 | 4 | 2 | **1** | 0 | **(1,0)** ← 唯一对调 |
   | 2 | 0x1500D20 | 2 | 1 | 2 | 0 | 1 | (0,1) |
   | 3 | 0x1500D34 | 3 | 2 | 2 | 0 | 1 | (0,1) |
   | 4 | 0x1500D48 | 4 | 3 | 2 | 0 | 1 | (0,1) |
   | 5 | 0x1500D5C | 5 | 4 | 2 | 0 | 1 | (0,1) |
   | 6 | 0x1500D70 | 6 | 5 | 2 | 0 | 1 | (0,1) |
   | 7 | 0x1500D84 | 7 | 6 | 2 | 0 | 1 | (0,1) |
   | 8 | 0x1500D98 | 8 | 7 | 2 | 0 | 1 | (0,1) |
   | 9 | 0x1500DAC | 9 | 8 | 2 | 0 | 1 | (0,1) |

   **⇒ 「两趟 arg10 都 =0」在 10 行里不存在**；任何合法 A4 行都至少有**一趟**读 block1。**题面的 (b) 静态排除。**
6. **◆ 另一道「A4 ↔ 行」的旁路**：`S+A4` 的唯一正常写点 `0x38945C`（在 `0x389390` 入口）：`W+0x5CA6==0` → `A4=(P_obj+0xB0 != 0)`（`0x389938 cmp w1,0; cset; b 0x389458`）；`W+0x5CA6≠0` → `A4=desc10[S+A0][+0]`（0x38942C–0x389454）。`W+0x5CA6` 旧窗 live=0（静态）；a1rt 没采，但 **`S+A4` 的采样值 0 已把「行=0」钉住**（487/487 与 2200/2200 全 0）。**`W+0x5CA6` 即使非 0 也不改变「行=0」这一事实**（A4 采样=0）。
7. **◆ `desc8` 与 arg10 无关，题面把两张表混了**：`desc8=0x1_16E5B2A8`（8×0x2C0，索引 `cam+0xCC4`）是**运行期平面描述符表**（hdr/S1、flag/recval1、DFD 用；`0x836AE0(idx)` 取它），**不在 file 映射**；它的 `+0xC/+0x10` 是 `0x89D0CC` 从 `sp+0x470+0x1C0` 拷 0x38 B 来的运行期值，**不可静态 dump**。**0x381D90 从头到尾只读 desc10（A4 行），不读 desc8 的任何字段**；`cam+0xCC4` 只是 `P+0x70` 的 desc8 索引，不进 A4/arg10 链。**⇒ a1rt 的 desc idx 从现有 32 列推不出；且它不影响 pass/arg10；「desc idx 不同 → 两趟 arg10 都 0」这条路不存在。**
8. **◇ 数据层也把 (b) 否掉两次**：a1rt `pick_null`（`0x380978`，`0x380170` 返 0 的次数；`0x380170` 有 `cbz x1`→返 0，所以 list 空也算）= **5,219**，`e390`=**1,475** → **3.54 次 out-record pick / Y1**；**单趟最多 2 次（2 zone）** → 必须有两趟。rt: (2598+2640)/1504=**3.48**；rt2: (914+2742)/1054=**3.47**（同构）。另 `scan=256,580`，`scan/e390`=**174.0** vs rt 177.4 / rt2 168.2；按 w28/ns1 的 zone 面积 97（a1rt 的增量反推也 ≈97，§4.2）单趟上限 97、两趟 194 → **174 必 >1 趟**。**⇒ pass1 确实跑了、扫了、也到了 pick（只是没 accept）。**（alt 路的第二次 0x380560 在 `0x3818E8` 只在 `[sp+0xb8]≠0` 时走（`0x3811A8 cbz x0→0x381A0C`；`0x381A10 cbz [sp+0x155]→0x381904`）；a1rt 主搜全 NULL ⇒ 二次扫不执行 ⇒ 上述 scan/pick 数就是主 4 out-record 的。）
9. **◇ 用 `S+0x80`（选中趟的 arg10）还能再验**：`0x38853C` 取 `desc10[A4][3+pass]` 写 `S+0x80`（成功窗应看到 1=pass1 被选中）。a1rt 现有 32 列**没采**（○，下一枪加）。ns1 的 S70 落在 zone1（见 §0-B-11），与 pass1 胜出一致。

### B. 新认知下的 a1rt accept=0（题面 2）

10. **◆ ns1（12:31:07 快照）把「block0 全 0x7FFF 是正常的」钉死了**：`block0 s16 n_valid=0`（u32 全 3）、**`block1 n_valid=25`**（同一 P 副本；PD_CTX 槽 0: 28、槽 6: 1）、`ROI=(0,0,41,19)`、`flags=[1,0,1,2]`、`W5C03=0`；**REC 主窗 311–747 的 `s78=1` 有 435/437（99.5%）**（题面 98.4% 的窗略宽）。⇒ **pass0 读 block0 得 0 accept，pass1 读 block1 得 main** —— 旧「a1rt block0 全 0x7FFF ⇒ s16 全 invalid ⇒ accept=0」的推理不成立。
11. **◇ ns1 的 main 是 `s78=1`（code1，不是 code0）**：`S+30=1298`=`s16`（`S+0=1` 的备用式），`s74=16592`、`anchor=13607`、`K=150733`,`w0=34`：`16592−13607=2985 ≈ 1298·150733/65536=2984.4` ✓；`S70=0x1da0b17` → **idx=474（row11,col23）**，落在 **zone1=(17,7,11,7)** 内（`D45=0x04050814`→(20,8,5,4)，`D49=0x070b0711`→(17,7,11,7)）；`|s16|=1298` ≥ `thr=150`（block1 head=2 → 50·3），故是 **`0x380FB0` 的 area 门 code1**（`0x381134`），不是 `|s16|` 门 code0。**⇒ pass1+block1 确实产出了被选的候选并成 main（选的是 zone1/block1 的候选 474）。** 注意 ns1 是换镜头后的窗（K/w0/anchor 与旧窗不同，P_A8 变了），只作结构证据、非同配置对照。
12. **a1rt 可观测的硬事实 = 「两张 record 表在扫描矩形内没有任何 score≤0x3C 的格」**：`skip_score=256,580`（=全部 scan，100%）、`skip_u32=0`、`accept=0`、`pick_nn=0`、`pick_null=code5=n1a8_null=5,219`、`s16c=0`。因为 score 只可能 0..60 或 reset 的 `0x00FF`（`>0x3C` 的只有 0x00FF）、且 skip_u32=0，⇒ **pass0 的 T1 在 zone 矩形内无有效格（block0 全 invalid，正常），pass1 的 T2 在 zone 矩形内也无 score（或 T2 根本没被写/没盖到 zone）。** **⇒ 重审后的核心问题变成：「block1/T2 那边为什么也没给东西」**——不是 block0。
13. **候选重排（先验为主观）**：
    - **(b) pass1 没跑 / arg10 两趟都 0 —— 排除（<1%）（◆ 静态 + ◇ 数据，见 1–8）**。
    - **(a) block1 也没有可被 fill 看到的 valid（最多数）—— 高（~60%）**：① `w11(face1)≤1` 全灭（per-face plane0 独立，face0 坏不蕴含 face1 坏；ns1 正是 face0 坏、face1 有 25）；② stage B 根本没跑（cold=0/hot）；③ last-write-wins（H3）；④ flag1=0（H2a，但 nb7c>0 已反推 flag=1，先验低）。**注意 (a) 不是「自然」事件：旧 10 窗 valid/nb7c 20–45%，a1rt nb7c 623k 而 valid 0 是唯一窗 —— 若 (a)，仍须回答「stage B 为什么没把这 623k 变成 valid」的旧 H1/H3 问题。**
    - **(c) block1 有 valid，但 fill/scan 没消费 —— 中（~35–40%）**：c1 **fill ROI 空**（`R+0x6168..B` = block1 头 `P+0x191C+5..8` 的 H=0/W=0 → fill 0 行 → T1/T2 全 0x00FF，**同样只需这一个条件、且无需 block1 invalid**，=H2d）；c2 fill 没跑/没新 commit（录窗 gate 冻结 ⇒ 无新 PBLM ⇒ 若上次 fill 之后表被 reset…）；c3 槽错位（scan 的 R 与 fill 写的/Punit[0] 不是同一块）；c4 block1 valid 的格**都在 zone 矩形之外**（zone 由 D 重建决定；a1rt 的 D45/D49 未采）；c5 其他读错块。
14. **◆「area 门能救回来吗」：不能解释 a1rt。** 0x380FB0 的 area 门（code1/0/4）只在「`0x380560` 有返回 x24 但 found=0」时算；`accept=0` ⇒ `0x380560` 走 NULL 路 → `code5`（a1rt 全 5/6），**没有 area 门可用的候选**。ns1 能 code1 是因为 pass1 有候选（S70=474 非哨兵）。
15. **◇ M2（0x37AD28 特殊支，`0x37AE10` 只写 block0）不是 accept=0 的独立解释**：它只改 block0（不碰 block1），最多解释「block0 为何全 0x7FFF」；accept=0 仍要求 block1/T2 侧出问题。且 ns1 的 `W+0x5C03=0` ⇒ M2 门关；a1rt 的 W5C03 未采（○）。**若下一枪 W5C03 bit0=1 且 `0x37AE10>0`/block0+0x155F 有 1 → M2 实证（只解释 block0）。**
16. **◇ a1rt 采样列 vs 成功窗：没有能分 (a)/(c) 的 pre-REC 列**（同 `accept_diff`）：a1rt 录窗 `sA4=0`(487/487)、`sB4=0`(487)、`s4C=0`、`S1C=0`、`AFmode=2`；ns1 主窗同（sA4=0、sB4=0、s4C=0、S1C=0、AFmode=2）；w28 同。差异列全是「果」：a1rt `state` 扫掠/`s78`=5:476,6:11/`s74`=哨兵/`s70`=哨兵/`s98` 3:441,0:46；ns1 `state=0`、`s78=1`、`s74=16592`、`s70=0x1da0b17`。**⇒ 现有 32 列与 (a)/(c) 都相容，不能分。**
17. **◆ 题面一处要更正：a1rt 没有 D45/D49 列。** `pdmulti_60p_a1rt.txt` 的 `#f` 28/29 = `0x415c8947c`=`S+A4` / `0x415c8948c`=`S+B4`；`D45/D49` 是 `0x415c89095/0x415c89099`，只在 G-C 族（w28/s16scale2/s16scale/qualfields/a1/ns1）有；rt/rt2/a1rt 都没有。**所以「a1rt 的 D45/D49 是否与成功窗一致」目前是 ○（没采）。** 只能间接用 scan 数反推：a1rt 每 50 ms 的 scan 增量最大 **564 / 3 个 Y1 = 188/Y1**；w28/ns1 的 zone 面积=97 → 两趟上限 194；a1 的 88 → 两趟上限 176；**188>176 ⇒ a1rt 的 zone 几何更像 w28/ns1（97），不像 a1 的（88）** ⇒ 「几何变窄」先验低（但 zone 位置/原点仍未知）。
18. **◆ a1rt 的 `S30` 不是 s16，不能拿来当「s16 无效」的证据**：a1rt 全窗 `s78∈{5,6}`（无 main）→ `S+0=0` → `0x3830D0` 走主式（`10·(B0−D0)/BC` 等），不是备用式 `S+30=s16`。抽样自洽：`B0−D0=177 ↔ S30=170`（行 310）、`−218 ↔ −205`（行 420）；与 s16 无关。**a1rt 的 `S30` 直方图 `-205(321)/170(85)/1486(17)/0(14)` 是驱动残差，不能指 (a)/(b)。**
19. **○ 盲点**：a1rt 的 **block1 s16/u32/bit 全未读**、block1 头/ROI 未读、`R+0x6168..B` 未读、fill/commit/snapshot/STATUS/sb 计数未采、`W5C03/W5CA6`、`S+A0`、`S+0`、`S+0x80`、`cam+0xCC4`、`P+0x70`、desc8[+0x16C..0x178] 全未采；`PD_CTX[6]` 是否 = fill 的 snapshot 源槽（`copy.AC` match）也没配平。**⇒ (a) vs (c) 不能从现有数据裁。**
20. **下一枪（§5 表）**：0 改先读 **block1（P+0x192C / PD_CTX+0xC728）+ 头/ROI + T2 score + `R+0x6168..B` + fill 计数**；加 3 个计数：`0x382144` 的 arg10 分桶（pass0/pass1）、`0x380714` 的 accept 分桶、`0x37C400`/`0x37C97C`(fill/fill_valid)；同拍读 `S+0x80`（选中趟）、`cam+0xCC4`、`desc8[idx]+0x16C..0x178`、`W5C03`。判据见 §5.2（一行一刀）。

---

## 1. 两趟 pass 的 gate —— 逐指令（题面 1）

### 1.1 pass 循环（`0x381EA0–0x3821DC`，◆）

```
0x381E9C  add x1,x24,#0xC ; str [sp,#0xB0]     ; ptr = desc+0xC（pass0 的 arg10 槽）
0x381EA0  mov x20,#0                           ; pass = 0
0x381EA4  str x1,[sp,#0xB0]
0x381EA8  str x24,[sp,#0xD0]                   ; desc 指针
0x381EAC  mov x24,x28                          ; out
0x381EB0  sxtw x1,w20                          ; ← pass 循环顶（pass=0/1）
0x381EB4  ldr  x3,[sp,#0xB0]
0x381EB8  ldr  w3,[x3]                         ; w3 = desc[+0xC]（pass0）/ desc[+0x10]（pass1）
0x381EBC  str  w3,[sp,#0xF0]                   ; ★ arg10
0x381EC0  cbz  w2,0x3821C4                     ; 仅 zone_count==0 的短路（仍继续下一 pass）
   ...（zone 循环 0x381F00–0x3821B4，见 1.2）...
0x3821B8  mov  x26,x20 ; 0x3821BC mov x24,x25 ; 0x3821C0 ldr x20,[sp,#0xA8]  ; 取回 pass
0x3821C4  ldr  x1,[sp,#0xB0] ; add x1,x1,#4 ; str x1,[sp,#0xB0]   ; desc 指针 → +0x10
0x3821D0  cbnz x20,0x382230                   ; pass==1 → 结束（两趟都完成）
0x3821D4  mov  w2,w0                          ; w0=zone_count（0x3821AC ldrb [D+0x56]）
0x3821D8  mov  x20,#1
0x3821DC  b    0x381EB0                       ; → pass1
```

- **没有 pass0 结果的条件分支**：`0x381D90–0x3821DC` 没有任何一条读 out record / `w20=pass` 的代码来决定是否进 pass1。pass 判据只有 `w20` 的 0/1。
- **只有两条与 pass 无关的旁路**：`0x381EC0 cbz w2`（zone 数 0，**两趟**都跳过 zone 循环）、`0x3820DC cbz x8`（`[sp+0xC8]=R==0` → 每条 out record 不调 `0x380FB0`，**两趟**都跳）。
- **唯一 `ret` = `0x3825F0`**；所有到 `0x3825B8` 的 b 都在 `0x382230` 之后（两趟都完）——capstone 全函数分支扫描确认无「pass 内提前到 epilogue」的边。
- `0x382148–0x38216C` 的 `desc[0]` vs pass 检查**不是 gate**：它算 `w1 = (desc[0]==0 或 2..9)`、`w0 = (pass==0)`，`tst w1,w0; b.ne 0x382930` → `0x382930` 只写 `[sp+0x10E+zone] = (out_code∈{4,5})` 后 `b 0x382170` 回 zone 循环；不满足也落到 `0x382170`。该字节只在 `S+88.low==0`（B8∈{0,2,3}）的 mode 支被用；**60p B8=1 不进**。
- **结论**：**两趟 pass 恒跑**；pass1 的运行不依赖 pass0 的码、计数或列表（`0x37F4E0/0x380170` 的返回也不反馈到 pass 循环）。

### 1.2 zone 循环 / 调用（◆）

- `0x381F00–0x3821B4` 逐 zone（`w26 = 0..D[+0x56]-1`，≤2）：`D[zone]+0x45..0x4C` 的 4B 矩形（`0x381F08 ldrb [D+4z+0x47]`、`0x381F10 ldrb [D+4z+0x48]` → 0 则 `0x3821E0` 写 `out+4=5` 不评分）；`0x382144 bl 0x380FB0`（x0=R、x1=retry、x2=D+4z、**w3=arg10**、…、`[sp+0x30]=out_record+4`）。
- `0x382170–0x3821B4`：写 retry 3B 回 `0x1_15C88FD8+6*arg10+3*zone`；`0x3821A4 add w26,#1` → 下一 zone / 下一 pass。
- **a1rt 数据侧**：`scan=256,580`、`e390=1,475` → `scan/e390=174.0`；按 zone 面积 97（w28/ns1：20+77）两趟满扫 = 194/Y1，174/194=**0.897**，与 rt 177.4/194=0.914、rt2 168.2/194=0.867 同量级（rt/rt2 的 D45/D49 未采，此处借 97）；**若只跑一趟，上限 97** ⇒ 观测 174 **必须两趟**。

### 1.3 arg10 / arg11 的完整字节链（◆）

| 步骤 | file | 指令/式 | 结果 |
|---|---|---|---|
| A4 → 行 | `0x388338` | `ldr w22,[x21,#0xa4]`（x21=[0x388ec0]=S） | `w22=A4` |
| desc10 基址 | `0x3883c8` | `ldr x24,[x0,#0xed0]`（literal `0x1_1DF36CF8`） | desc10 |
| 行指针 | `0x3883d0` | `madd x0,x22,#0x14,x24` → `[sp+0x70]` | `desc10+0x14*A4` |
| arg11 | `0x381E64` | `ldr w0,[x24,#0xc] → [sp+0xDC]` | `desc[+0xC]`（两趟同一值） |
| arg10 指针初值 | `0x381E9C` | `add x1,x24,#0xC → [sp+0xB0]` | desc+0xC |
| pass 顶 arg10 | `0x381EB4–BC` | `x3=[sp+0xB0]; w3=[x3]; [sp+0xF0]=w3` | pass0=desc[+0xC] |
| pass1 arg10 | `0x3821C4–CC` | `[sp+0xB0]+=4`（回 `0x381EB0` 再读） | pass1=desc[+0x10] |
| → 0x380FB0 | `0x382124–128` | `w0=[sp+0xF0]; str [sp,#0x10]` | 0x380FB0 `[sp+0x170]` |
| → block | `0x380FDC`,`0x380FE8–FF4` | `w2=[sp+0x170]; x0=R+0x186c*w2+0x6280` | **block(arg10)** |
| → 0x380560 | `0x381054–58`; `0x38058C` | `w0=[sp+0x170]→[sp,#8]`; `[sp+0x28D8]` | 0x380560 的 arg10 |
| → 记录/表 | `0x380594`; `0x3806DC–E8` | `R+0x30B0*arg10+8` | 表1（arg10=0）/表2（arg10=1） |

> 引：`0x380FB0` 用 `arg10` 的 block 做 s16/阈值主块；`arg11` 仅做 bit 表 OR（`arg10!=arg11` 时 `x27=block(arg11)`；`0x380C88–0x380CA4` OR）。A4=0 → pass1 的 `arg10=1,arg11=0` ⇒ 用 block1 的 s16/u32/头，bit 用 `bit1|bit0`（OR）。
> **注（题面里的「0x382148 的 a10/a11」）**：`0x382148` 那几条指令本身读的是 `[sp+0xD0]=desc` 的 `desc[0]` 与 `[sp+0xA8]=pass`（算 `w1=(desc[0]∈{0,2..9})`、`w0=(pass==0)` → 只写 `[sp+0x10E+zone]`），**不是**读 arg10。若 GATE 站把「desc[+0xC]/[+0x10]」列为 a10/a11，那只是 desc 两字段的静态快照；**每趟实际生效的 arg10 是 `[sp+0xF0]`**（pass0=`desc[+0xC]`、pass1=`desc[+0x10]`，见上表）；arg11 恒 `[sp+0xDC]=desc[+0xC]`。

---

## 2. desc10 vs desc8 —— 同名不同表（题面 1 的「desc8 检查」）

| 项 | **desc10**（真正喂 arg10 的） | **desc8** |
|---|---|---|
| 地址 | `0x1_1DF36CF8`；**file `0x1500CF8`**（静态 rodata） | `0x1_16E5B2A8`；**不在 file 映射**（运行期/BSS 表） |
| 结构 | 10 行×0x14；`+0`行号/A4、`+4`=recval0、`+8`=recval1、`+0xC/+0x10`=arg10 | 8 槽×0x2C0；`+0x16C/+0x170/+0x174/+0x178`=flag0/recval0/flag1/recval1；`+0x29C..0x2B4`=hdr_a/b；`+0x13C`=f0c |
| 索引 | `A4=u32[S+0xA4]`（`0x388338`）；`S+A4←(P+0xB0!=0)` 或 `desc10[S+A0][0]` | `cam+0xCC4`（0..7，`0x836AE0` 取）；同一值写 `P+0x70` |
| 读它的代码 | **`0x381D90` 只读它**（arg10/arg11，见 §1.3）；`0x389F70` 取 `[S+A0][+4/+8]`（recval0/1） | `0x37B240`/`0x849740` 等（hdr→S1、flag、DFD）——**与 0x381D90 / arg10 无数据边** |
| 静态值 | file 直读，见 §0-5 表 | **不可静态 dump**；`+0xC/+0x10` 是 `0x89D0CC` `memcpy(desc8+0xC ← sp+0x470+0x1C0, 0x38)` 的运行期值；写者是 `0x89C0E0`（`+0xC..0x43`、`+0x100..0x118`、`+0x134..0x18F`） |
| a1rt 的 idx | A4=0（**已采**，487/487）= 行 0 | **未知**（未采 `cam+0xCC4`/`P+0x70`） |

- **desc8 的 idx 从现有数据推不出**：`cam+0xCC4` 的 writer 不在 app（外部/模式配置；`h5_fix_design` 只追到它写 `P+0x70`）；历史 60p 读数 4/0/1/4，30p=0，ns1（换镜头后）=1。**与任何已采列无已知函数关系**；`S+A4=0` 也不约束它（A4 由 `P+0xB0` 决定）。
- **但它无关紧要**：arg10 只由 A4→desc10 决定。desc8 idx 的影响只在 hdr/S1（`S1 = 0x100000 − 16384·(hdr_b−hdr_a)/m`，且 app 内 hdr 无写者、多半恒 0）与 flag（全槽同写常量 1）。**「idx 不同 ⇒ 两趟 arg10 都是 0」无路径**（§0-5 的表已穷举：无 (0,0) 行）。
- ns1 的 desc idx=1，`desc8[1]` 四字=[flag0=1,recval0=0,flag1=1,recval1=2]（`ns1_t0_*.json`），与 60p 旧值一致 ⇒ **idx 换槽不换 flag**（again）。

---

## 3. a1rt 新候选：逐条（题面 2）

> 前提（◆）：`accept=0` 且 `skip_score=100%`、`skip_u32=0` ⇒ **pass0（block0/表1）与 pass1（block1/表2）的扫描矩形里都没有 score≤0x3C 的格**。pass0 的 block0 全 invalid 已不再能解释任何事（§0-10）。**必须说明 block1/T2 侧为什么空。**

| 候选 | 机制 | 与 a1rt 观测 | 先验（主观） | 决定性判据（下一枪） |
|---|---|---|---:|---|
| **(b) pass1 没跑 / arg10 两趟=0 / 只评 block0** | 循环 gate 或 desc 行导致 pass1 不读 block1 | ✗ 静态：循环固定 2 趟、10 行无 (0,0)、A4=0 采样 487/487；✗ 数据：pick_null/e390=3.54>2、scan/e390=174>97、三个窗同型 | **排除 (<1%)** | `0x382144` 按 w3(=arg10) 分桶：`a10_1>0` 即再证；`a10_1==0` 才翻案（且先查 desc10 内存/补丁） |
| **(a1) 最后一次 cold stage B 的 face1 也全 invalid**（`w11(face1)≤1` 全格） | per-face plane0 独立；face1 的 plane0 全 0x7FFF 或只有 1 个 phase valid → block1 n_valid=0 → 无 T2 score → 两趟都空 | ✓ 与「block0 全 7FFF + block1 未读」相容；✓ skip_u32=0 | **高** | 读 **block1 s16 n_valid=0**；`0x37A7AC` eval、`Σw11` 按 face 分；`0x37AB80` valid_wr |
| **(a2) stage B 没跑 / hot 路径** | `0x37AF10` status≠0（hot 不调 0x379AE0）或未回调 → block0/block1 停在上一次（invalid） | ✓ 相容（旧 H1） | 中 | `0x37AF4C/50` status 直方图；`0x379AF4` entry；`0x37A3FC` sbblk；`cold=0` → H1 |
| **(a3) last-write-wins / 最后写全 invalid** | 之前有 valid，最后一次 cold 覆盖全 invalid（H3） | ✓ 相容 | 中低 | `0x37AB80` valid_wr>0 但末 block1 全 7FFF；`0x37A7EC` invalid_wr |
| **(a4) flag1=0** | face1 整个循环被跳过 | ✗ 与 `nb7c=623,556>0` 冲突（flag 同写同 1 常量；H2 已反推 flag0=flag1=1） | 低 | `desc8[idx]+0x174`、`PD_CTX+0xADE8` 的 flag1 |
| **(c1) fill ROI 空（H2d）** | fill 的 ROI 来自 **block1 头** `P+0x191C+5..8` → `R+0x6168..B`；H=0/W=0（H_raw 1..3 或 W_raw=0）→ fill 0 行 → 两表留 0x00FF → accept=0（**与 block1 是否 valid 无关**） | ✓ 与观测一致（只需 ROI 空，**不需要 block1 invalid**） | 中 | `R+0x6168..B`、`P+0x191C+5..8` 是否 (0,0,41,19)；`0x37C400` fill_cnt>0 ∧ `0x37C97C` fill_valid=0 |
| **(c2) fill 没跑 / 没新 commit** | 录窗 gate 冻结（w27p=0）⇒ 无新 commit/fill；若 record 表在上次 fill 被 reset 后没再写 | ✓ 相容（前一轮已讨论的 A/B 世界） | 中低 | `0x37C400`(fill) / `0x37DCD4`(commit) / `0x37DC58`(snap) / `0x37DD24`(nofind) 计数 |
| **(c3) 槽错位 / 读错块** | scan 的 `R=[S+0xC0]` 与 fill 写的/Punit[0] 非同一块（H2f） | ✓ 相容 | 低中 | `S+0xC0`、`byte[R]`、`R+4` key、`R+0x61D0` copy vs `Punit[0]`；`memcmp` |
| **(c4) block1 valid 都在 zone 矩形之外** | fill 写 T2 是全 ROI（41×19），但 scan 只扫 `D+0x45+4z` 的 20+77 格；zone 若移了/恢复错位，T2 有 score 却不在 zone 内 | ✓ 相容（a1rt D45/D49 未采；a1 的几何确实变了） | 低中 | `D45/D49`（`0x415c89095/99`）同拍；T2 valid idx ∩ zone 矩形；`S+0x7C`(选中 zone) |
| **(c5) 其他**（score>60 / u32>1） | score clamp 0..60，>0x3C 的只有 0x00FF；u32>1 会记 skip_u32 | ✗ `skip_u32=0`（◆ 排除 u32 门）；score 门只能是 0x00FF（未 fill） | — | — |

**排序一句话**：**(b) 排除；(a) 最高（~60%，但仍是「stage B 没把 623k nb7c 变成 valid」这个旧谜）；(c1) 是最有威胁的「block1 其实有 valid」分支（~30–40% 整体，c1 是其中首项）**。**二者只差「block1 n_valid 是否 >0」+「ROI 是否空」两读。**

---

## 4. a1rt 采样数据 vs ns1/w28（题面 3）

### 4.1 同名列（a1rt 录窗 233–719 vs ns1 主窗 311–747 vs w28 260–666，◆ 直读）

| 列 | a1rt（487 行） | ns1（437 行） | w28（407 行） | 读法 |
|---|---|---|---|---|
| `state` | **8:367, 0:68, 1:8, 2:15, 3:15, 4:14** | 0:437 | 0:407 | a1rt 扫掠 = 无 main 的果 |
| `s78` | **5:476, 6:11** | **1:435, 6:2** | 1:406, 6:1 | a1rt 无 main |
| `s98` | 3:441, 0:46 | 3:437 | 3:407 | 同 |
| `s74` | 0xFF800000 ×487 | 16592×422… | 45045×192… | 哨兵 = 无 main |
| `B0` / `D0` | 9822/10040 或 42081/41904 | 16592 / 13607 | 45045 / 42080 | 果 |
| `s70` | 0x030B1329 ×487 | 0x1DA0B17 ×435 | 0x2280D13 ×407 | 哨兵 |
| `sA4` | **0 ×487** | 0 ×437 | 0 ×407 | 同（→ desc10 row0） |
| `sB4` | **0 ×487** | 0 ×437 | 0 ×407 | 同 |
| `s4C` / `S1C` | 0 / 0 | 0 / 0 | 0 / 0 | 同 |
| `AFmode` | 2 ×487 | 2 ×437 | 2 ×407 | 同 |
| `S40` | 22:321 / 25:85 / 8:52 / 0:14 | 8 ×437 | 12 ×407 | 有重叠；非判据 |
| `S30/S34/S3C` | -205/-205/-192（321）、170/153/178（85）、1486/1329/485（17）、0（14） | **1298/1298/133** | 570/513/285 | a1rt 是主式（无 main）；ns1 才是 s16 |

- **共同列里没有 pre-REC 判据**：`sA4/sB4/s4C/S1C/AFmode/s98` 全窗同分布；`state/s78/s74/s70/B0/D0` 是 accept=0 的果。与 `offline_accept_diff` §2 一致。
- **a1rt 没有 D45/D49**（§0-17，更正）；**`S30` 不是 s16**（§0-18，更正）。

### 4.2 间接几何/通过量（◆ 算术）

- `scan=256,580`；`e390=1,475`；`scan/e390=174.0`（rt 177.4 / rt2 168.2）。
- `pick_null=5,219`；`e390=1,475` → **3.54/Y1**（rt 3.48 / rt2 3.47；单趟 max=2）。
- `scan = 194 × 1322.6`（`offline_callgate_s98` 同结论 = 194×1322.6）；194=2 pass × (20+77)。→ **两趟、两 zone 都扫**。
- `scan` 的每 50 ms 增量：`564`（3 Y1 → 188/Y1，278 次）或 `376`（→125/Y1，167 次），另有少数大值；**最大 188 > a1 的 176（2×88）** ⇒ zone 面积更近 w28/ns1 的 97。
- a1rt `s98≈3` 的 441 行 + 0 的 46 行在 24.55 s 录窗里；`e390` 60/s 全程；`call=commit=134` 全在行 247–399（`0x389BE0`=0x3830A0 返回点，**不是** 0x380560 的调用数！）→ 与 0x380560/pick 无关。**不要把这 134 当 out-record 数**（上一份 accept_diff 写「call=commit=134」是 drive 侧）。

---

## 5. 下一枪：读什么 / 计什么 / if→then

### 5.1 同 boot、停录后立刻（<1–2 s，preview-B 前）—— 必读（0 改）

| 项 | 地址（PA） | 用途 / 判据 |
|---|---|---|
| **desc idx** | `cam+0xCC4` `0x4_172BD0A4`；`Punit[0]+0x70` | 补 a1rt 未知；与 ns1=1/旧 4/0/1/4 对 |
| **desc8[idx]** | `0x4_16E5B2A8 + idx*0x2C0 + 0x16C/0x170/0x174/0x178`（+0x16C=flag0, +0x170=recval0, +0x174=flag1, +0x178=recval1） | 期望 `[1, recval0∈{0,4}, 1, 2]`；flag1=0 ⇒ (a4) |
| **A4/desc10** | `S+A4` `0x4_15C8947C`；`S+A0` `0x4_15C89478`；`W+0x5CA6` `0x4_0F875CA6`；**desc10+0x14*A4+0xC/+0x10**（A4=0: `0x4_1DF36D04`/`0x4_1DF36D08`） | 期望 A4=0、+C=0、+10=1（row0）；A4=1 则应是 1/0 |
| **W 门** | `W+0x5C03` `0x4_0F875C03`（bit0=M2）；`W+0x5C66`(w28)、`W+0x5C8C`(50)、`W+0x5C20`(48) | W5C03 bit0=1 ⇒ M2 可能；0 同 ns1 |
| **S 直读** | `S+0` `0x4_15C893D8`；`S+0x80` `0x4_15C89458`（**上一 Y1 选中趟的 arg10**）；`S+0x7C` `0x4_15C89454`（zone） | S+0=0 证 S30 非 s16；S+0x80 看 pass0/1 谁被选中 |
| **P＝`Punit[0]`** | `[0x4_15C21A70]` | 当前 P（不是 P_cur） |
| **block1（★最大盲点）** | `P+0x191C` 头（+5..+8=col0,row0,W,H）；**s16 `P+0x192C`**（779×2B）；u32 `P+0x1F44`；bit `P+0x2B70`；第二表 `P+0x2E7B`；**n_valid = #(s16≠0x7FFF)** | **决定 (a)/(c) 的第一读**：=0 → (a) 侧；>0 → (c) 侧 |
| **block1（PD_CTX 旁证）** | `PD_CTX[ps]+0xC718` 头 / `+0xC728` s16 / `+0xCD40` u32 / `+0xD96C` bit / `+0xDC77` 第二表；`PD_CTX[ps][0]` status | 与 P 快照 memcmp 对账（H2f） |
| **block0** | `P+0xB0` 头；`P+0xC0` s16；`P+0x6D8` u32；`P+0x1304` bit；`P+0x160F` 第二表（M2 痕迹：有 1 ⇒ `0x37AE10` 写过） | block0 n_valid（已知 0）；第二表看 M2 |
| **R＝`S+0xC0`** | `R+0x6168..B` **fill 的 ROI**（←block1 头）；`R+0x61B8` K；`R+0x61CC` anchor；`R+0x30C4+16i` **T2 score**；`R+0x14+16i` T1；`byte[R]`；`R+4` key；`R+0x61D0` copy | **ROI 是否 (0,0,41,19)**；T2 是否 n_le3C>0；copy 与 P 对账 |
| **7 槽** | `PD_CTX[i][0]` i=0..6；`0x15C8706C/6D`；`S+0xC0`(rs) | 谁 cold/hot；slot 是否对 |
| **P 参数** | `R+0x61B8`/`P+0x61B8`(K)、`P+0x61C4`(w0)、anchor | 与 a1rt 旧窗 340787/78 比；ns1 是 150733/34（换镜头） |

### 5.2 计数站（最小新增；能分 a/b/c）

| 站（file） | 计什么 | 判什么 |
|---|---|---|
| `0x382144`（`bl 0x380FB0`） | 按 `w3`（arg10）分 2 桶：`a10_0` / `a10_1` | **`a10_1==0` ⇒ (b)**；正常期望 `a10_0≈a10_1`，合计≈4/Y1 |
| `0x380714`（accept） / `0x3806EC`（scan 首） | **各按 arg10 分 2 桶**（现有只有总计） | `accept_pass0` / `accept_pass1` 各为 0？；scan 各半？ |
| `0x3821D0`（pass exit）/ `0x381EB0`（pass 顶） | `pass_n`、`pass_done` | `≈2×Y1` ⇒ 两趟都完成 |
| `0x37C400` / `0x37C97C` / `0x37DCD4` / `0x37DC58` / `0x37DD24` | fill_cnt / fill_valid / commit / snap / nofind | `fill_cnt>0 ∧ fill_valid=0` → (c1 或 a)；fill_cnt=0 → (c2) |
| `0x379AF4` / `0x37AF4C` / `0x37AF50` / `0x37B02C` | sb_entry / **cold 直方图** / hot / sb_call | cold=0 → H1 (a2)；`st0` 3→H1c |
| `0x37A3FC` / `0x37A7AC` / `0x37A7D4` / `0x37AB80` / `0x37A7EC` | sbblk / eval / invalid / valid_wr / invalid_wr（**按 face 分**） | `Σw11(face1)≈0` → (a1)；`valid_wr>0` 而 block1 末表全 invalid → (a3) |
| `0x37AE10` / `0x37A2A4` / `0x37A288` | M2 s16 inv 写 / gateB(bit0) / gate 到 | M2 是否写过 block0（只 block0） |
| `0x380978` 已有 | pick_null（=out-record 数） | 对账两趟 |

### 5.3 预注册判据（if → then）

1. **`a10_1` 计数 == 0**（或 `0x3821D0` 的 pass 完成数 ≈ Y1 而不是 2×Y1）→ **(b) 成立**（静态冲突，先查 desc10 内存/补丁/desc 指针）。`a10_1>0` → **(b) 彻底关闭**，接受后文。
2. **block1 s16 n_valid == 0** → **(a)**。再分：`cold=0`/`sb_entry=0` → H1（stage B 没跑，a2）；`cold>0 ∧ Σw11(face1)≈0` → (a1) face1 plane0 全 7FFF；`valid_wr(face1)>0` 而末表全 7FFF → (a3) H3；`flag1=0` → (a4)。
3. **block1 s16 n_valid > 0** → **(c)**。再分：`R+0x6168..B` 不是 (0,0,41,19) 或 H/W=0 → **(c1) H2d ROI 空**；`fill_cnt=0` → (c2)；`fill_cnt>0 ∧ fill_valid=0` → (c3) fill/snapshot 看不到 block1（对 Punit[0] vs R+0x61D0 vs PD_CTX[ps]）；`fill_valid>0 ∧ T2 n_le3C==0` → 查 fill 写表偏移；`T2 n_le3C>0 而 accept=0` → **(c4)** 读 D45/D49 看 T2 valid idx ∩ zone；`S+0x80` 选的是 pass0 还是 pass1 也一并记。
4. **`W+0x5C03 bit0=1` ∧ (`0x37AE10>0` ∨ block0+0x155F 有 1)** → **M2 已写 block0**（只 block0；解释 block0 全 7FFF，不解释 accept=0；若 block1 同时 n_valid=0，仍回到 2/3）。
5. **`S+A4=1`（意外）** → desc row1 ⇒ pass0=(a10=1,a11=1)、pass1=(a10=0,a11=1)；仍覆盖两块。**accept=0 依然要求 block1 侧空**，判据不变（但 `a10_0/a10_1` 的块要互换解读）。
6. **`s78=1/0` 但 `|s16|≥150`** → main 走的是 area 门（`0x380FB0` 的 sum≥2·area→code0 / ≥0.533·area→code1；ns1 的 s78=1 即 code1），不是 `|s16|` 门；别把「main」当「|s16| 通过」。
7. **`S30` 只在 `S+0=1` 时 = s16**；若 `S+0=0`（如 a1rt 全窗），不要把 S30 当 s16 读。

---

## 6. 边界（○）

- a1rt **block1 s16/u32/bit、block1 头 ROI、`R+0x6168..B`、`R+0x30C4` T2、fill/commit/snapshot/STATUS/sb 计数、`W5C03/W5CA6`、`S+A0`、`S+0`、`S+0x80`、`cam+0xCC4`、`P+0x70`、desc8 四字** 全部未采（○）→ (a) vs (c) 不能裁。
- a1rt 的 `S+A4=0` 是 50 ms 采样（487/487）；不能 100% 排除 `0x381D90` 调用瞬间 A4 短暂≠0（若 A4=1，仍是 (1,0)/(0,1) 两种，不产生 (0,0)，且仍有一趟读 block1；判据不变）。
- `desc10` 在 file 里虽是 rodata 内容，但运行期是否被写过：**未查**（无 store 引用；三处 literal 全是 load）。若被改，只可能改 arg10 组合；已由数据 `a10_1>0`（=3.54/Y1）反证其未变 0。
- `desc8` 的 idx 语义/写者、`desc8+0xC/+0x10` 的值：**不可静态得**（运行期表；app 内无 `cam+0xCC4` writer）；与 arg10 无关。
- `PD_CTX[6]`（07:39 直读）是否为 fill 的 snapshot 源槽：未配平（H2f）；且读在 preview-B 之后（74 s，Δnb7c=+245,765）→ 那张 block0 可能已是后来的状态。
- ns1 的 P 参数与旧窗不同（K=150733, w0=34, anchor=13607；旧 340787/78）→ 只作「block0 空 + main」结构证据，不作同配置 A/B。
- 本轮**没有**任何新 live 读数；全部来自既有 pdmulti/json + `compress_pr_app.bin`。
- **只写本文件**；未连相机；未跑 patch/QEMU。

---

## 7. 复算清单（可重跑；`.venv-mac/bin/python`）

```python
# --- 只读 file 0x1500CF8 = desc10 (10×0x14) ---
import struct
d=open('work/compress_pr_app.bin','rb').read()
for r in range(10):
    w=struct.unpack_from('<5I',d,0x1500cf8+r*0x14)
    print(r, w)          # (0,0,2,0,1) (1,4,2,1,0) (2,1,2,0,1) ... (9,8,2,0,1)
# arg10 pair = (w[3], w[4])  -> NO (0,0); row1 = (1,0); others (0,1)

# --- 0x381D90 循环/分支（capstone 直读）---
# 0x381eb0 pass-top: sxtw x1,w20; ldr x3,[sp,#0xb0]; ldr w3,[x3]; [sp,#0xf0]=w3
# 0x3821c4: x1=[sp,#0xb0]+4; 0x3821d0 cbnz x20,0x382230; 0x3821d8 x20=1; b 0x381eb0
# single ret 0x3825f0; 到 0x3825b8 的 b 全在 0x382230 之后
# 0x388338: ldr w22,[S+0xa4]; 0x3883d0: madd x0,x22,0x14,desc10; 0x3883d4 str [sp,#0x70]
# 0x381e64: desc[+0xc] -> [sp+0xdc]=arg11; 0x381e9c: ptr=desc+0xc;
# 0x380fdc w2=[sp+0x170]; 0x380fe8 madd x0,arg10,0x186c,R; +0x6280 = block(arg10)

# --- a1rt（录窗 233–719）---
# s78: 5:476 6:11 ; state: 8:367 0:68 1:8 2:15 3:15 4:14 ; s98: 3:441 0:46
# sA4=0 487/487 ; sB4=0 487/487 ; s4C=0 ; S1C=0 ; AFmode=2
# skip_score 376->256580 ; skip_u32=0 ; accept=0 ; pick_null=code5=n1a8_null=5219 ; pick_nn=0 ; s16c=0
# e390 11->1474 (行720=1475) ; scan/e390=174.0 ; pick_null/e390=5219/1475=3.54
# S30 hist: -205x321 170x85 1486x17 0x14 ; S40: 22x321 25x85 8x52 0x14
# 增量: de=3 时 ds=564(278)/376(167) -> 188/Y1 max > a1 的 176
# a1rt #f 28/29 = 0x415c8947c (S+A4) / 0x415c8948c (S+B4)  ≠ D45/D49(0x415c89095/99)

# --- ns1（主窗 311–747）---
# state 0 ; s78 1:435 6:2 ; s98 3 ; s74=16592 ; B0=16592 ; D0=13607 ; S30=S34=1298 ; S3C=133 ; S40=8
# s70=0x1da0b17 -> idx474 row11 col23 (在 zone1=(17,7,11,7) 内)
# D45=0x04050814 -> (20,8,5,4) ; D49=0x070b0711 -> (17,7,11,7)
# 16592-13607=2985 ~ 1298*150733/65536=2984.4 (K,w0,anchor 来自 ns1_t0 json)
# ns1_t0: block0 s16 nvalid=0 (u32 h3:779) ; block1 nvalid=25 (slot0 28, slot6 1) ; ROI (0,0,41,19)
#         flags [1,0,1,2] ; W5C03=0 ; cam+0xCC4=1 ; T1 nvalid=0 ; T2 nvalid=22
```

**一句话交付**：**0x381D90 的两趟 pass 是无条件固定循环（`w20=0→1`；无 pass0 结果 gate；唯一/两处跳过都非 pass1 专属），arg10 来自 `desc10[A4]` 的 `+0xC`（pass0）/`+0x10`（pass1）、arg11 恒 `+0xC`；**desc10 十行无 (0,0)**（row1 才 (1,0)），a1rt `S+A4=0` 全窗 ⇒ row0 → pass0=block0、pass1=block1；desc8/cam+0xCC4 与 arg10 无关（两张表，别混）。数据也证 pass1 跑了（pick_null/e390=3.54>2、scan/e390=174>97）。**新认知（ns1：block0 nvalid=0 而 block1 nvalid=25、main 99.5%=code1、S70=idx474 在 zone1）⇒ block0 全 0x7FFF 是正常的，a1rt accept=0 必须解释 block1/T2 侧空**：**候选 = (a) block1 也无 valid（~60%，含 stage B 没跑/全 invalid/last-write-wins）∪ (c) block1 有 valid 但 fill/scan 没消费（~35–40%，首项 c1 = fill ROI 空 H2d；c4 = zone 没盖住）**；**(b) 排除**。a1rt 无 D45/D49（28/29 是 S+A4/S+B4），S30 非 s16。**下一枪=同 boot 读 block1 s16/头/ROI + T2 score + R+0x6168..B + fill 计数 + `0x382144` 的 arg10 分桶；先分 block1 n_valid=0 还是 >0**。
