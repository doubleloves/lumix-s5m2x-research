# round11 · offline：stage B「invalid 四条件」逐条复核 ＋ a1rt「nb7c 623,556 却 s16 全 0x7FFF」归因

> 2026-12-18 07:40–08:20｜子代理 `stageb-invalid-deep`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM/DRAM；**只新建本文件** `work/round11/offline_stageb_invalid_20261218.md`，未改其它任何文件。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`；capstone 5.0.7 本轮重读 `0x379AE0–0x37B240`、`0x714820–0x714C50`、`0x37C400–0x37CA00`、`0x37AF10–0x37B240`）。数据：`pdmulti_60p_a1rt.txt`、`pdmulti_60p_rt.txt`、`pdmulti_60p_a1.txt`、`sb_console_h1.json`、`v95nx_corrected/*.json`、`nx60_*_h1.json`、`pdctx60_*.raw`。
> 口径：**file** = 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、`PD_CTX[slot]=0x1_15C22500+slot*0xE2B8`、`block=x21=PD_CTX[slot]+8`（0x379AE0 的 arg2）、`block0=PD_CTX+0xAEAC=x21+0xAEA4`、`block1=x21+0xC710`。**本文指令地址一律 file。**
> 证据级：**◆** 逐指令/逐字节/JSON 直读/纯算术｜**◇** 控制流 + 读数自洽的强推断｜**○** 缺 live / 未证。
> 引据（只读）：`offline_function_preview_pd_20261217.md`（§5）、`invalid_s16_deep.md`（§2/§4）、`offline_function_commit_fill_20261217.md`、`offline_s16scale_mechanism_20261218.md`、`offline_callcommit_review_20261218.md`、`offline_a4_recval_20261217.md`、`offline_block1_dup_20261217.md`、`offline_block1_source_20261217.md`、`offline_fill_observability_20261218.md`（同轮并行子代理，用于 a1rt 列映射/fill 观测；其 a1rt 时间线与本报告独立复算一致）。

---

## 0. 一页纸（◆/◊/○，先看这 24 条）

### A. 判据（逐指令复核；全部 ◆）

1. **四条件复核通过**（`0x37A7AC–0x37A7D4` ＋ `0x37ABA0–0x37ABAC`，capstone 重读）：
   ```
   invalid ⇔ (w14==0 ∧ R>2) ∨ (w11==0) ∨ (w11==1 ∧ R≠0) ∨ (w3==0)
   ```
   等价写法（R∈{0,2} 时）：`invalid ⇔ (R==2 ∧ w11≤1) ∨ (w11==0)`。
2. **w11** = 4 个 phase 中 `plane0[b]≠0x7FFF` 的个数（`0x37A530–0x37A574`：`ldrh w4,[x1,#0x14]` → `cmp w4,0x7FFF` → `w11++`；`and #0xff`）。
3. **w14** = 上述 **plane0 有效的 phase 里** `plane1[b] > 0xC7(199)` 的个数（同循环 `0x37A540 ldrh w1,[x1,#0x1acc]; 0x37A55c cmp w1,#0xc7; csel w14,w14+1,w14,hi`）。**只在 w11 非 0 时才有意义**。
4. **w3** = 把 4 个 phase 的 plane0 **降序排序**（`0x37A578–0x37A5D4`，plane1 同步换位）→ 构造 4×4 的“邻差矩阵”（`0x37A5D8–0x37A6C8`：自值/两两差，`0x7FFF` 哨兵；差值取 u16）→ 每行数 `≤ w28` 的个数（`0x37A700–0x37A770`）→ 取 4 行最大值 `w3`。**w28=u16[W+0x5C66]=32**（`0x379E7C ldrh w21,[W+0x5C66]` → `0x37A224 mov w28,w21`）。
5. **R** = `u8[sp+0x12a+arg10]` = **`u32[block+0xADE4+8·arg10]` 的低字节 = recval0 / recval1 的低字节**（`0x379CD4–0x379CE4` 由 `DTO+0xADE4/+0xADEC` 拷到 sp+0x12a）；`arg10`=0/1=face=block 号（`x20`）。同一循环里 `0x379CE8 add w0,#1` 说明 R 被当 `(R+1)` 作分母（S1/ref 归一化）。
   - recval0∈{0,4}（desc10 row0/row1）、recval1≡2（`offline_a4_recval` §1）；`pdctx60_flags.raw` 实测 `[flag0=1, recval0=0, flag1=1, recval1=2]`。
   - `S+A4=0 ⇒ P+0xB0=recval0=0 ⇒ block0 的 R=0`；**R 不会 >2**（R=0/2 两种，见 §1.3 的 sb R 直方图 `[131651,0,131071,0…]`）。
6. **`(w14==0 ∧ R>2)` 在现有数据里是死条件**（R 只有 0/2）；**`w3==0` 与 `w11==0` 完全等价**（下条），所以 sb 窗的 invalid 拆法只有两项：
   `w11==0` 203,470（83.9%）＋ `w11==1∧R≠0` 39,073（16.1%）＝ 242,543（`sb_console_h1.json`）。
7. **◆ `w3==0 ⇔ w11==0`（结构 + 数据双证）**：排序后只要有一个 plane0 有效，它一定是最大值 p0≠0x7FFF，第 0 组自值写 0 → 计数≥1 → w3≥1；w11=0 时全 0x7FFF → w3=0。sb 实测 `w3_h_0 = w11_h_0 = 203,470`（逐位相等），**w3==0 没有额外的 invalid**。
8. **有效的是**：`w11≥2`（16,241）＋ `w11==1∧R==0`（3,938）= **20,179（7.68%）**。即“**4 个 phase 至少 2 个 plane0 有效，或仅 1 个但 R=0（block0）**”。

### B. 数据从哪来（◆）

9. **plane0 = gate 在 DTO 里写的 `v4`**：`0x714B7C strh w15,[x0,#0x14]`（唯一 VALID 端；`x0 = DTO + 2·(face·0x281c + idx)`）；失败六端写 `0x7FFF`（`0x714AB8/0x714BB8/0x714BC4/0x714C2C` 等）；plane1 在 `[x0,#0x1acc]`（`0x714A98`，`w16=100·v0/v2`）；plane2 在 `[x0+0x2000,#0x1584]`（`0x714AA0=0`、`0x714BC8/0x714C28=1`）。
10. **stage B 读的是同一张 plane0**：`0x37A530 add x1,x30,w3; add x1,x21,x1,lsl#1; ldrh w4,[x1,#0x14]`，其中 `x30=face·0x281c`、`x21=PD_CTX[slot]+8`、`w3=180·row+45·phase+col+2`。与 gate 的 `idx=45·(4row+phase)+col+2` 对齐（gate 的 `w6=41、w0=76、coloff=2` → `idx=45·row+col+2`；**gate 的 row 是 0..75 的 4-phase 行**）。**同一 DTO、同一 face、同一数组，不是两套 plane。**
11. **⚠ 旧报告的“4phase0=PD_CTX+0x358C”其实是 plane2**（`PD_CTX+0x358C = x21+0x3584 = DTO+0x3584`）；真正的 **plane0 在 `PD_CTX+0x1C`（x21+0x14）、plane1 在 `PD_CTX+0x1AD4`（x21+0x1ACC）**。`offline_block1_dup` 已把 +0x358C 叫 plane2；`offline_function_preview_pd` §5.4 的“4phase0”是把它当成了 plane0，**读它会看到 0/1（plane2），不是 w11 的输入**。这条最可能被误当成“另一套 plane 数据”。

### C. 调用路径 / 写哪块 / 时机（◆ 静态）

12. **唯一入口**：`0x37AF10`（PBLM 完成回调）冷路径 `0x37B02C bl 0x379AE0`（唯一 BL）。链：`0x8A0F10 → 0x8CAC00 → 0x849700`（`ldr x2,[x0,#8]; ldr x1,[x1,#8]; ldr x0,[x0]; br x2`）→ `0x37AF10`；回调在 `0x849740` 登记（`0x16E658D8+idx*16={desc,0x37AF10}`）。
13. **不是每 job 都调 stage B**：`0x37AF4C ldr w0,[x19]; 0x37AF50 cbz w0,0x37AFF0`。**`status[0]==0`（冷）** → memcpy DTO→PD_CTX[slot]+8 + `0x379AE0`（stage B）+ snapshot/commit；**`status[0]!=0`（热）** → **不调 0x379AE0**，只写 `PD_CTX[slot][0]=0x100|code`、只把 `DTO+0xC710` 的 block1 段拷到 `PD_CTX[slot]+0xC718`（`0x37AFB8–0x37AFDC`），block0 不动。
14. **它写哪块**：一次 `0x379AE0` 处理**同一个 PD_CTX slot 的 2 个 face**（`x20=0→1`；`x30=face·0x281c`）：block0（face0，`PD_CTX+0xAEAC`，s16=`+0x10`，u32=`+0x628`，bit=`+0x1254`）＋ block1（face1，`PD_CTX+0xC718`）。每个 face 由 **`DTO+0xADE0/+0xADE8` 的 flag0/flag1** 使能（`0x37A230 ldrb w22,[flag]`；`0x37A3F8 cbz w22` 跳过该 face）。`flag==0` 的 face **整块不动**。
15. **覆盖时机**：每次冷完成 → stage B 对每个使能 face **把 ROI 内全部格重写**（s16 写法：invalid→`0x37A7EC` 写 0x7FFF，valid→`0x37AB80` 写 s16；u32：invalid→`0x37A804`=3，valid→三档）。**没有累加，后写覆盖先写（last-write-wins）**。ROI 由 block 头 `+5 col0/+6 row0/+7 W/+8 H` 定（由 `0x379B60–0x379BAC` 从 payload 的 `45/76/0/0` 算得 `col0=row0=0, W=41, H=19`），正常覆盖 779/779 格。
16. **a1rt 的关键时间事实**：`w27p/g3p/v6e/nb7c` 在**行 229–720（≈24.55 s 录窗）增量严格为 0**（e390 却从 0→1475、60/s）。**录窗内没有 PBLM job ⇒ 不可能有 stage B 调用**；录窗内 scan 读到的 record 全是录前 fill 的遗产。**`nb7c=623,556` 是 preview 段（行 0–228 ＋ 行 721–2199）的累计，不是录窗产出**（§4.1）。

### D. 归因（◆ 读数 + ◇ 判断）

17. **◆ 先纠正“gates 很好”**：a1rt 的 nb7c 有两段来源：preview-A `321,163→377,619`（行 0–228，+56,456）、preview-B `377,791→623,556`（行 721–2199，+245,765）。录窗内 nb7c 377,791 固定 491 拍。**与成功窗 rt 结构相同**（rt 录窗内 w27p/nb7c 也冻结；rt 的 accept 29,770 吃的是 preview 的 s16）。
18. **◆ 不是“这一轮 PD 数据特别差”**：a1rt 的**全文件** gate 漏斗 `w27p 21.94M → g3p 734,648（3.35%）→ v6e=nb7c 623,556（84.9% of g3p）`，与成功窗 rt（`14.06M → 407,491（2.90%）→ 375,076（92.0%）`）同型；nb7c/g3p 84.9% 高于 cg60e 预览（26/39）。v95nx 里 nb7c 与 valid 强相关（§4.2）：**nb7c 669,604 的 nx60_prev 实测 valid 85,712（7.53%）**；按此关系 a1rt 的 623,556 若 stage B 正常跑，应有 **~8 万格 valid**（即使按最差窗 0.044% 也应有几十格）。实测 **779×2 全 0x7FFF、u32 全 3、record 全 0x00FF** ⇒ **0 valid 不是数据决定的**。
19. **◆ 录窗开始（行 233）时 s16 就已经全 invalid**：行 233 起 `skip_score` 从 0 开始涨，**到行 719 一直是 100%**（256,580=scan 全部，accept=0、skip_u32=0、pick_null=code5=5,219、pick_nn=0、s16 站=0）。⇒ 录窗开始前的最后一次 fill 用到的 s16（= 最后一次冷 stage B 的 block 表）**当时就是全 0x7FFF**。而 rt 在行 242 第一拍就 accept=22（s16 有效）。
20. **◇ 归因排序（不能从现有列唯一裁决，下一枪见 §6）**：
    - **H1（首选）stage B 对这批 plane0 没跑**：preview 段 0x37AF10 走热路径/没被回调（cold=0）→ s16 停在更早一次“全 invalid”写入。证据：录窗内 gate 冻结已排除；preview 段 gate 正常产 nb7c；s16 却从录窗一开始就全 invalid。`a1rt` 没有 cold/hot、没有 stage B 任何计数（○）——这必须下一枪直接数。
    - **H2（次选）stage B 跑了，但写/读的块或 face 不是读回的那张**：`flag0/flag1` 只使能一边；或 block1 才是有效块、读回只看了 block0（`pdctx60` 旧 raw 就是 **block0 全空、block1 有 351/779 格**；v95pb 的 `face_hist=[0,953]` 全是 face1）。要读 **block1 s16/u32 + flags + ROI** 才能排除。注意：若 block1 有 valid，fill（用 block1 的 ROI、读 face1 s16）应写出 T2 的 score；**实测“record T1/T2 全 0x00FF”使 H2 需要额外解释（ROI=空/flag1=0 时 fill 0 行）**，所以 H2 不如 H1。
    - **H3（不能排除）stage B 跑了、但“最后一次”写的那块恰好全 invalid（last-write-wins）**：s16 每次冷完成整块覆盖；valid 成岛状。要在下一枪看 `valid s16 写计数` 与 per-block 分布；若长时间 `valid写>0` 而最终表全 0x7FFF → H3。
    - **H4（已排除）**：`R>2 ∧ w14==0`：`S+A4=0 ⇒ recval0=0 ⇒ R=0`；sb 的 w14 总和 771/262,722（0.29%），w14>0 极稀少；a1rt 不可能靠 w14 门全灭。
    - **H5（已排除）**：w3 单独为零：w3==0 ⇔ w11==0（§0-7）。
21. **◇ 若是 H1，为什么 rt 的 preview 成了、a1rt 的不成**：rt preview（行 0–241，11.9 s）与 a1rt preview-A（行 0–228，11.45 s）状态列**逐项同型**（state0/s78=6/s98=0/A4=0/B4=0）；rt 只产 `nb7c +111,626` 就让 s16 变 valid（REC 首拍 accept=22），a1rt 产 `+56,456`（累计 377,619）却全 invalid。→ 差别不在“数据面”，在 **0x37AF10 的冷/热或用哪个 block**（须下一枪）。另一可能：a1rt 在 capture 前（行 0 已有 321,163 nb7c）的那段 preview 把某状态带进来（a1 与 a1rt 两轮都全 invalid，说明该配置/姿态下可持续复现，不是随机）。

### E. fill / 下一枪

22. **fill 时间线（◆ 静态）**：`0x37DCD0 commit`（dedup `P+0xAC`）→ 找 16 槽 → `R+0x6168..B ← P+0x191C+5..8`（**block1 的 ROI，两 face 共用**）→ `0x37DDC0 bl 0x37C400 fill` → reset 两表（score 0x00FF/base 0xFF800000）→ **按 ROI 行×列**读 `P+0xC0+2·(face·0xC36+idx)` 的 s16；`s16==0x7FFF` → 只写 G=0xFF800000、record 留 0x00FF；valid → base/score。**fill 只读 snapshot P（= 最后一次冷 stage B 写的 block0/block1 表）**。⇒ “fill 全 0x00FF” ⇔ 最后一次 fill 的 ROI 内 s16 全 0x7FFF（或 ROI 为空——若 block1 ROI=0 则 0 行、同样全 0x00FF）。**要定“录窗内 fill 跑没跑”，必须加 `0x37C400` 入口计数**（`offline_fill_observability` 给出了 4 站最小包）。
23. **下一枪（§6 有表）**：① stage B 侧：`0x379AF4`(entry)/`0x37AF50`(cold/hot)/`0x37A3FC`(sbblk)/`0x37A7AC`(w11/w14/w3/R 直方图)/`0x37AAE4`(valid)/`0x37AB80`(valid s16 写)/`0x37A7EC`(invalid s16 写)；② fill 侧：`0x37C400`/`0x37C97C`/`0x37DCD4`/`0x37DD24`/`0x37DC58`；③ 同 boot 直读 **block0 和 block1 两块**（flags/recval/ROI/s16 全 779/u32）、`R` 的 ROI/K/anchor、`S+0xC0` 槽、`P+0xAC` vs dedup。
24. **判据一句话**：`cold=0 或 sb entry=0`（而 gate>0）→ **H1**（stage B 没跑）；`cold/entry>0` 且 `sb eval>0` 而 `w11==0 ≈100%` → 读到的 plane0 全是 0x7FFF → **H2**（块/face/time 不一致，读 block1 + flags + 同拍 plane0）；`w11>0` 却 invalid 占多 → 看 `w11==1∧R≠0`（R 是否 2）与 `w3`；`valid s16 写>0` 而 fill_valid=0 → **fill/ROI/块1**；`fill_valid>0` 而 accept=0 → **record/scan 槽错**。

---

## 1. invalid 四条件逐指令复核

### 1.1 判据段（capstone 直读，◆）

`0x37A7AC–0x37A7D4`（w11/w14/w3/R 已在 `0x37A530–0x37A770` 算好；`w20=arg10=face`）：

```
37a7ac: cbnz  w14, 37a7c0        ; w14!=0 → 跳过 c1
37a7b0: add   x1,sp,#0x12a
37a7b4: ldrb  w1,[x1,x20]        ; R = u8[sp+0x12a+arg10]
37a7b8: cmp   w1,#2
37a7bc: b.hi  37a7d4             ; (w14==0 ∧ R>2) → invalid          [c1]
37a7c0: cmp   w11,#1
37a7c4: b.eq  37aba0             ; w11==1 特殊支
37a7c8: cmp   w11,#0
37a7cc: ccmp  w3,#0,#4,ne        ; w11!=0 → 比 w3；w11==0 → NZCV=#4(Z=1)
37a7d0: b.ne  37aae4             ; w11>=2 ∧ w3!=0 → valid；否则 invalid
37aba0: add   x1,sp,#0x12a
37aba4: ldrb  w1,[x1,x20]        ; R
37aba8: cbz   w1, 37a7c8         ; w11==1：R==0 → 去 0x37a7c8（还要 w3!=0）
37abac: b     37a7d4             ; w11==1 ∧ R!=0 → invalid           [c3]
37a7d4: mov   w0,w15             ; invalid
37a7d8: mov   w3,#0x7fff
...
37a7ec: strh  w3,[x1,#4]         ; s16[face*0xc36+idx] = 0x7FFF
37a800: mov   w1,#3
37a804: str   w1,[x0,#0xc]       ; u32[block+0x628+4idx] = 3
```

（`0x37a7cc ccmp w3,#0,#4,ne`：`#4` 的 NZCV=0100 ⇒ **Z=1**，所以 w11==0 时 `b.ne` 不取 → **必 invalid**；w11≥2 时比较 w3 vs 0：w3≠0 → Z=0 → `b.ne` 取 → valid。）

### 1.2 四个量的定义、来源（◆）

| 量 | 指令 | 定义 | 来源 |
|---|---|---|---|
| **w11** | `0x37A530–0x37A574` | 4 phase 中 `plane0≠0x7FFF` 的个数（0..4） | `ldrh w4,[x1,#0x14]`（plane0）；`0x37A548 cmp w4,0x7FFF; 0x37A54c b.eq`；非等 → `w11++`（`0x37A550`） |
| **w14** | `0x37A540–0x37A564` | plane0 有效的 phase 中 `plane1>0xC7(199)` 的个数（0..4） | `ldrh w1,[x1,#0x1acc]`（plane1，=w16=100·v0/v2）；在 `w11++` 之后 `cmp w1,#0xc7; csel w14,w14+1,w14,hi` |
| **w3** | `0x37A578–0x37A770` | 4 个 phase 的 plane0 降序排序后，4×4 邻差矩阵中每行 `≤ w28` 的个数，取 4 行最大值（0..4） | 排序 `0x37A578–0x37A5D4`（plane0 与 plane1 成对换位）；矩阵 `0x37A5D8–0x37A6C8`（自值/两两差 mod 65536；任一方 0x7FFF → 0x7FFF）；**w28=`u16[W+0x5C66]`=32**（`0x379E7C` 读、`0x37A224 mov w28,w21`）；计数 `0x37A720 cmp w5,w28`；取 max `0x37A748 csel w3,w3,w1,hi` |
| **R** | `0x379CD4–0x379CE4` → `0x37A7B4/0x37ABA4` | `u8[sp+0x12a+arg10]` = **recval0/recval1 的低字节** | `u32[block+0xADE4+8·face]`：`0x379CE0 ldr w0,[x6]`（x6=block+0xADE4，face 步 8）；`strb w0,[sp+0x12a+face]`。= DTO+0xADE4（face0）/+0xADEC（face1）的 recval 低字节（由 `gate 0x714864–0x714870` 从 desc8 的 flag/recval 对拷进 DTO+0xADE0/+0xADE8） |

**w28 的阈值不是 EEP 常量**：`u16[W+0x5C66]`（W=`0x1_0F870000`，`W+0x4000` 是 EEP 副本区）；`pdmulti_60p_a1.txt` 列 27 直读 **32**（=0x20）；`w28=64` 的对照轮即改此值（`offline_s16_magnitude_why`）。`w28` 只进 `w3` 计数循环（`0x37A720`），**不进 s16 数值公式**。

**R 的语义**：`recval0/recval1` 是 desc10 行里的常量（row0: recval0=0、recval1=2；row1: recval0=4、recval1=2）；`0x37BD40` 算出后进 block 头 `+0`、`S+A4`、`|s16|` 门阈值（`50·(recval+1)`）与 face0 的 `w27`。它**不是“PD 有效位”**。在 a1rt：`S+A4=0` 全 2200 行 ⇒ `P+0xB0=recval0=0` ⇒ **block0 的 R=0**；block1 固定 R=recval1=2（若 flags 与 sb/16:04 同构）。

### 1.3 化简（◆）

- R∈{0,2}（sb 实测 `sb_r_h=[131651,0,131071,0,…]`；`pdctx60_flags` recval0=0/recval1=2）⇒ **`w14==0∧R>2` 永不触发**（w14 直方图 `[262340,168,95,63,56]` 也证 w14>0 极稀少）。
- `w3==0 ⇔ w11==0`（结构证明见 §0-7；sb 的 `w3_h_0=w11_h_0=203470` 逐位相等）⇒ **`w3==0` 不加新 invalid**。
- 于 sb 窗（60p，R=0/2 各半）：
  - invalid 242,543 = `w11==0` 203,470 + `w11==1∧R≠0` 39,073；`w14` 0；`w3` 0 新增。
  - valid 20,179 = `w11≥2` 16,241（2:13,211 / 3:2,578 / 4:452）+ `w11==1∧R==0` 3,938。
  - 平均每个 phase 的 plane0 有效率 p = mean(w11)/4 = 0.3006/4 = **7.5%**；P(w11=0)=77.45%（独立近似 73.2%，略正相关/成簇）。
  - 对 **block0（R=0）**：valid ⇔ w11≥1（且 w3≥1）；对 **block1（R=2）**：valid ⇔ w11≥2。
- **a1rt**：A4=0 ⇒ 主评 block0（R=0）⇒ **invalid ⇔ w11==0**（w3 自动同）；block1（R=2）⇒ invalid ⇔ w11≤1。所以要“全 invalid”，需要 **4 phase 的 plane0 全是 0x7FFF**（block0）——即 gate 的 valid 写（nb7c）没有落到 stage B 读到的那 779×4 个位置上。

---

## 2. plane0/w11 从哪来：gate → DTO → stage B（同一套数组）

### 2.1 gate 写（`0x714820`；x20=DTO，x21=workbuf，x19=job0x260）

- 逐 element 24B（12×u16）记录，`x1 = x21 + face*0x140a0 + i*0x18`；`w16 = u16[x1]*100/u16[x1+2]`（w26=x4[0x14]=100）→ **plane1**（`0x714A98 strh w16,[x0,#0x1acc]`）。
- `w0` = DTO 内 4-phase 索引：`row=w2/w6; col=w2%w6; idx=45*(row+rowoff)+col+coloff`（`0x714A58–0x714A6C`），`w6=41、w0=76、rowoff=(76−76)/2=0、coloff=(45−41)/2=2`（`0x7149b0–0x7149e8` 的 `strh w6→[x3+8]`、`w0→[x3+0xa]`、`coloff→[x3+0xc]`、`rowoff→[x3+0xe]`；与 `pdctx60_block` 的 `W/H=41/19`、`head +0x10/+0x12=45/76` 一致）→ `idx=45·row+col+2`，`row`=0..75（4-phase 行）。x0 = `DTO + 2·(face·0x281c + idx)`。
- **plane0**：`[x0,#0x14]`。唯一 VALID 端 **`0x714B7C strh w15,[x0,#0x14]`**（w15=v4；v6 门后）；失败端写 `w23=0x7FFF`：`0x714AB8`（range/`v14/v13` 前门）、`0x714BB8`（G3/vA/vC/v6 通用）、`0x714BC4`（pathA，x4[0x26]=0 死）、`0x714C2C`（pathB）。
- **plane2**：`x7=x0+0x2000` → `[x7,#0x1584]` = DTO+0x3584(+2idx)。每 element 先 `0x714AA0 strh wzr`；pathB `0x714BC8/0x714C28` 写 1。
- **face 使能**：`0x714958 ldrb w0,[x8]`（x8=DTO+0xADE0，face 步 8）；flag=0 → 跳过该 face 的整个 element 循环（不改 plane）。`0x7148D0` 从 `[x19+0x178]` 写 DTO+0xAE38…（其它头字段）。

### 2.2 stage B 读（`0x379AE0`；x21=arg2=PD_CTX[slot]+8=block）

- `x30 = face·0x281c`（`0x37A4C0–0x37A4C4`）；`w3 = 0x8b·row + 2 + (0x29·row+col0)` = **180·row+col0+2**，phase 步 45（`0x37A510–0x37A574`）→ `x1 = x21 + 2·(face·0x281c + w3)`。
- **`ldrh w4,[x1,#0x14]`** → plane0；**`ldrh w1,[x1,#0x1acc]`** → plane1。比对 §2.1：`x21+0x14+2·(180·row+45·p+col+2)` 与 gate 的 `DTO+0x14+2·(45·(4row+p)+col+2)` **逐项一致**（face1 加 0x5038）。**同一数组、同一索引、同一偏移。**
- 因此“stage B 用另一套 plane 数据”在**地址层面不成立**；唯一“另一套”是旧文把 `PD_CTX+0x358C`（plane2）当成了 plane0。若拿 `pdctx60_4phase0.raw`（+0x358C）当 plane0 看，会看到全 0（block0）——那只是 plane2，不是 w11 的输入，**不能据此判 w11==0**。

### 2.3 为什么 w11==0 只能是“plane0 没写进来/被盖掉/读错块”

`w11==0` 的 4 个 phase plane0 全 0x7FFF 只有三种来源：(i) gate 对每个 phase 都走了失败端（G3/vA/vC/v6/pathB/range）→ nb7c 应为 0；(ii) gate 写了 valid，但 stage B 读的是另一组地址（block/face/slot 不一致，或时间上不是同一 DTO）；(iii) 写了 valid 又被后续 stage B 覆盖成 invalid（last-write-wins）。<br>
a1rt 的 gate 计数 `nb7c=623,556` 与 `g3p=734,648` 说明 (i) 在总量上不成立 —— 除非这些 nb7c 都不属于 stage B 实际读的那个 block/时刻（→ §4）。

---

## 3. stage B 的调用路径、频率、写哪块、时机（◆）

```
0x37AF10 (唯一入口; 完成回调; arg1=status 结构 [0]=code, [8]=DTO)
  ├─ 0x37AF4C ldr w0,[x19]; 0x37AF50 cbz w0,0x37AFF0     ; code==0 → 冷路径
  │    HOT (code≠0): PD_CTX[slot][0]=0x100|code             ; 0x37AF68–0x37AF6C
  │                  memcpy(PD_CTX[slot]+0xC718, DTO+0xC710, 0x186C)  ; 0x37AFB8–0x37AFDC（只 block1 段）
  │                  QH/bit2 回调；不调 0x379AE0、不 snapshot/commit
  └─ COLD (code==0):
       0x37AFF8–0x37B014 memcpy(PD_CTX[slot]+8, [x19+8]=DTO, 0xE2B0)  ; 0x37B000–0x37B014
       0x37B018–0x37B028 x2=PD_CTX[slot]+8; x1=sp+0x110; x0=sp+0x106
       0x37B02C bl 0x379AE0(x0=desc+0xB2, x1=desc+0xBC, x2=PD_CTX[slot]+8)   ; 唯一 BL
       0x37B030–0x37B184 QH/bit2 + 逐行 s16 delta（读/加/写 s16；遇 0x7FFF 跳过）
       0x37AF90–0x37AFB4 回调 A/B（0x37DC50 snapshot 等）
       0x37DC50 snapshot → P+0xB0… ; 0x37DCD0 commit → 0x37C400 fill → 0x380560 scan
```

- **0x379AE0 的调用条件**：仅 `0x37AF10` 冷路径；`0x37AF10` 是 `0x849740` 登记的完成回调。**是否每 job 都调取决于 status code**（`cbz w0`）；`a1rt` 没有采 code，**不能断言“每 job 都调”**。13:37 窗的旧读数 cold=941/941、hot=0（`offline_function_preview_pd` 引），说明那轮是全冷。
- **0x379AE0 内部**：`x20=0→1` 两 face（`0x37A1FC–0x37A23C`、`0x37A3E8–0x37A3F8`），每 face：
  - `[sp+0xd0]` 初 = `block+0xADE0`（= DTO+0xADE0 = flag0/qword flag0+recval0）；face1 = +0xADE8；`0x37A230/0x37A3F0 ldrb w22,[flag]`；flag==0 → 跳过整个 face（`0x37A3F8 cbz`）。
  - stage B：`0x37A3FC`（block/face 循环头）→ `0x37A7AC`（逐格 eval）→ invalid `0x37A7EC` / valid `0x37AB80`；`u32` `0x37A804` / `0x37AB6C`。
  - stage C（bit 表）：`0x37A2EC` memset(`block+0x1254`,0,0x30B)，然后按 ROI 读 **plane2**（`180·row+col+2+45·b`）非 0 → `1<<b` → `0x37A3C4 strb [block+0x1254+idx]`。`x23` 在 stage C 里临时指向 flag 区（`0x37A270`），stage C 在 stage B 之后，不冲突。
  - 末尾 `0x37A2C8` 恢复/ret。
- **写地址**：s16 `x21 + 0xAEB4 + 2·(face·0xC36+idx)` = **block0+0x10 / block1+0x10**（`0x37AB80` valid `strh w0,[x3,#4]`；`0x37A7EC` invalid `strh w3,[x1,#4]`）；u32 `x21 + 0xB4CC + 4·(face·0x61B+idx)` = **block0+0x628 / block1+0x628**。**每 face 一次就写满 ROI（典型 41×19=779 格）**，无累加。
- **频率（a1rt 可说的）**：录窗 229–720 内 gate 冻结（Δw27p=0）⇒ **那些拍不可能有 0x379AE0**（它只在冷完成回调里）。preview 段 gate 活跃，但 stage B 调用次数 **a1rt 未采（○）**。0x37AF10 的“冷”计数与 0x379AF4 入口计数是下一枪的 P0。
- **写哪块**：同一个 `PD_CTX[slot]` 的 block0（face0）和 block1（face1）；arg10=0/1 只是 face 号。`0x381D90` 的 pass0/pass1 用 desc 的 `arg10/arg11`（A4=0: pass0 block0、pass1 block1|block0 OR）。**不是“stage B 用另一块”**——它同时写两块；但“哪块的 flag=1/哪块有 valid”需读 flags。

---

## 4. a1rt 数据解剖与「全 invalid 却 nb7c 623k」归因

### 4.1 三段账（◆ 直读 `pdmulti_60p_a1rt.txt`，2200 行×50 ms=110.4 s）

| 段 | 行 | 时长 | 状态 | gate（Δ） | e390 / call=commit | scan |
|---|---:|---:|---|---|---|---|
| preview-A | 0–228 | 11.45 s | state0, s78=6, s98=0, **B4=0**, A4=0, mode=0 | w27p 9,332,191→10,919,225（**+1,587,034**）；g3p 378,182→444,868（+66,686）；v6e=nb7c 321,163→377,619（+56,456） | 0 / 0 | 0 |
| **录窗** | **229–720** | **24.55 s** | mode=2（229–720；eSM 未采；同型 a1 轮 mode=2↔eSM=42、mode=0↔eSM=46）、B4=0（233–719）、s98 2/3、state 0→1→3→4→8→0→2→8→0 | **w27p/g3p/v6e/nb7c 全 Δ=0**（冻结在 10,922,186 / 445,083 / 377,791 / 377,791） | e390 **1,475**（60/s）；call=commit **134**（全在行 247–399，全到 0x383B1C，S+1C=0 ⇒ 全 cmd9） | skip_score 0→**256,580**（=scan 全部）、skip_u32=0、accept=0、pick_null=code5=5219、pick_nn=0、s16 站=0 |
| preview-B | 721–2199 | 73.95 s | state0, s78=6, s98=2, **B4=1**, A4=0, mode=0 | w27p 10,922,186→21,943,800（**+11,021,614**）；g3p 445,083→734,648（+289,565）；nb7c 377,791→**623,556**（+245,765） | 0 / 134（不涨） | 冻结 |

- 录窗从行 233 起 `skip_score` 就 100%（行 233 一行就 +376；行 719 到 256,580），**从头到尾没有一次 accept**：`skip_score+skip_u32+accept=256,580`，accept=0。
- `skip_score=100%` 的直读含义：`0x3806F4` 那条分支是 `record+0xC(=score) > 0x3C`；`record+0xC` 只在 fill 里被写成 `0..0x3C` 或保留 reset 的 `0x00FF`。100% skip ⇒ **这次录窗读到的 record 表全部是 0x00FF（fill 未写或 fill 读到全 0x7FFF）**。record 基址已在 `offline_fill_observability` §2.3 逐指令确认就是 `S+0xC0` 的 R（同一次 `0x389390` 调用内），**不是别的槽**。
- `S+0xC0 → slot4`（录后直读）证“这个 boot 至少 commit+fill 过一次”（`byte0[slot]` 只有 `0x37DDF8` 写 1，在 `0x37DDC0 bl 0x37C400` 之后）。但**不是“录窗内”**。
- `A4=0` 全 2200 行 ⇒ `P+0xB0=recval0=0` ⇒ block0 的 **R=0**；`S+A4=0 → 0x381D90` 的 pass0=block0、pass1=block1|block0 OR。`s78∈{5,6}` 全程 → 无 main → `S+0=0` → **`S+30/S+34` 是主公式 `10·(B0−D0)/BC` 与 `/P_6A`，不是 s16**（本报告数值验证：`10·res/S30` 落在 41–53 的整数、`10·res/S34` 落在 41–58 的整数；`S+0≠0` 的备用式未走）。**不能把 a1rt 的 S30 当 s16 读**。

### 4.2 正常窗的 valid 比例（v95nx 读数；◆ 直读 JSON，`eval = u32h0+u32h1+u32h2+inv_n`，`blocks = eval/779`）

| 窗口 | nb7c | eval(=块×779) | blocks | nb7c/block | valid | valid% | valid/block |
|---|---:|---:|---:|---:|---:|---:|---:|
| g3thr100（G3=100） | 107,725 | 116,850 | 150 | 718.2 | 31,842 | 27.25% | 212.3 |
| nx60_prev | 669,604 | 1,138,898 | 1,462 | 458.0 | 85,712 | 7.53% | 58.6 |
| nx60_goodprev_rec | 1,567,959 | 6,918,470 | 8,881 | 176.5 | 205,901 | 2.98% | 23.2 |
| nx60_goodfill_rec | 1,640,184 | 12,771,648 | 16,395 | 100.0 | 206,211 | 1.62% | 12.6 |
| v6gate_skip | 4,683 | 252,396 | 324 | 14.5 | 733 | 0.29% | 2.3 |
| eep_v6_nx | 1,340 | 319,390 | 410 | 3.3 | 141 | 0.044% | 0.34 |
| nx_read_60p | 198 | 311,600 | 400 | 0.5 | 10 | 0.003% | 0.03 |
| nx_read_60p_highcontrast | 5,650 | 730,702 | 938 | 6.0 | 727 | 0.099% | 0.8 |
| **a1rt（全文件）** | **623,556** | **未采** | 未采 | 未采 | **0** | **0** | **0** |

- **valid% 随 nb7c/block 单调**（3.3→0.04%、14.5→0.29%、100→1.6%、176→3.0%、458→7.5%、718→27%）。把 a1rt 的 623,556 nb7c 代入“同量级 nb7c 的 nx60_prev”（669,604→85,712 valid）→ **应 ~8 万格 valid**；即使按最差的 eep_v6 比例（0.044%）也应有 ~几十格。**实测 0（s16 全 0x7FFF、u32 全 3、record 全 0x00FF）**。
- **w16 分布旁证**：v95nx 的 w16 五桶（lo=两 face 合计）——g3thr100（G3=100）：`[0, 245385, 15674, 9147, 5094]`（>150 占 10.87%）；nx60_goodfill（stock 150）：`[0, 19,995,992, 840,571, 123,438, 6,834]`（>150 只占 4.62%）。a1rt 没采 w16；其 **g3p/w27p=3.35%** 是 stock 150 的通过率，与成功窗 rt 的 **2.90%** 同档（g3thr100 的 10.87% 是阈值降到 100 的另轮）→ 不能据 w16 说“这轮数据差”。
- **所以“这一轮 PD 数据特别差”被数据否掉**：a1rt 的 G3 通过率、v6 通过率（84.9% of g3p；rt 92.0%）、以及 nb7c 绝对量（623k）都不是“差”的形状；差的是 **gate 的 nb7c 没有变成 stage B 的 s16**。

### 4.3 与成功窗 rt 的直接对照（◆ 直读）

| | **rt**（成功） | **a1rt** |
|---|---:|---:|
| preview 段（状态） | 行 0–241，11.9 s，state0/s78=6/s98=0/A4=0/B4=0 | 行 0–228，11.45 s，state0/s78=6/s98=0/A4=0/B4=0（**同型**） |
| preview gate 累计 | w27p 3,310→1,512,872；g3p 326→123,671；nb7c 293→**111,919** | w27p 9,332,191→10,919,225；g3p 378,182→444,868；nb7c 321,163→**377,619** |
| 录窗 gate Δ | **0**（w27p/nb7c 冻结） | **0**（冻结） |
| 录窗首拍 eval | 行 242：accept=**22**、skip_score=172 → s16 有效来自 preview | 行 233：skip_score=376、accept=**0** → s16 全 invalid |
| 录窗合计 | accept 29,770、pick_nn 2,598、s16 2,598、skip_score 236,478（88.7%）、skip_u32 498 | accept 0、pick_nn 0、s16 0、skip_score 256,580（100%）、skip_u32 0 |
| gate 终值（含行 0 前累计） | w27p 14.06M→g3p 407,491(2.90%)→nb7c 375,076(92.0%) | w27p 21.94M→g3p 734,648(3.35%)→nb7c 623,556(84.9%) |

**→ rt 的 preview 用 111,919 nb7c 就产生了足够的 valid s16（录窗首拍就 accept 22）；a1rt 的 preview 产了 3.4× 的 nb7c 却 0 valid。** 这使“gate 数据差”彻底不成立；差别只能在 **stage B 是否对这堆 plane0 执行/写到读的那块**（或 last-write-wins）。

### 4.4 归因（◇，按证据排序；待下一枪裁决）

- **H1（首选）preview 段的 stage B 没跑 / 没把这批 DTO 送进 0x379AE0**：例如 `0x37AF10` 的 status code 非 0（热路径）、或完成回调/队列没有把 preview 的 PBLM 结果交到 0x37AF10。此时 s16 停留在更早一次“全 invalid”的写入。**支持**：① 录窗内 gate 冻结 ⇒ 无 stage B；② preview gate nb7c 大；③ 录窗一开始 s16 已全 invalid；④ a1 与 a1rt 两轮同时全 invalid → 像状态/配置性而非随机数据。**反证/待证**：a1rt 没采 cold/hot、没采 0x379AF4/0x37A3FC 入口（○）；a1rt 与 rt 的状态列同型，为什么 rt 会冷而 a1rt 不冷，未解释。
- **H2（次选）stage B 跑了，但写的块/face 与读回的块不一致**：`flag0/flag1` 只使能了另一块；或 **block1 才有 valid**（旧 raw：block0 全空、block1 351/779 格；v95pb `face_hist=[0,953]` 全 face1）。**要排除只需同 boot 读 block1 的 s16/u32 + flags + ROIC**。注意 record T1 **和** T2 全 0x00FF，若 block1 有 valid 则 fill 应写出 T2 的 score；除非 fill 的 ROI（来自 block1 头 `P+0x191C+5..8`）为 0/flag1=0 → fill 0 行 → 两表留 0x00FF。**这一支可以在下一枪用 block1 读 + flags + ROI 一枪裁决。**
- **H3（不能排除）stage B 跑了且写了 valid，但“最后一次”写覆盖成 all-invalid（last-write-wins）**：s16 整块覆盖，valid 成岛状。**要证伪需 `valid s16 写计数` 与 per-block 分布**：若整个窗口 valid 写 >0 而末表全 0x7FFF → H3。
- **H4/H5 已排除**：R>2∧w14==0（R=0、w14 极稀少）；w3==0 单杀（⇔w11==0）。
- **为什么“只写 block0 的一小部分”不像主因**：stage B 每 face 写满 ROI（41×19=779 格，含全 s16 表）；若只写小 ROI，未写格保留旧值（旧值也是 0x7FFF 的可能性有，但 ROI 内应出现 valid）。且 old raw 的 ROI=(0,0,41,19) 是全幅。→ 更可能是**整块没写**而不是写小部分。

---

## 5. fill 时间线与「最后一次 stage B 的 s16」

- `0x37DCD0 commit`：`P+0xAC == *0x1_0FA3B424` → dedup ret；否则 `0x37DD80–0x37DDA0` 从 `P+0x191C+5..8` 拷 **block1 的 ROI** 到 `R+0x6168..B`（两 face 共用这份 ROI）；`R+0x61CC ← u32[ctx+0x38]`；`0x37DDC0: bl 0x37C400 fill`；之后 `memcpy(R+0x61D0 ← P, 0x3498)`、`[R+4]=P+0x6C`、`byte0=1`。
- `0x37C400 fill`：reset 两 record 表（`R+0xC..R+0x616C`，2×779×16B：`+4/+8=0xFF800000`，`+0xC/+0xE=0x00FF`）；T[19]/K/w0/scale；**主循环只走 ROI 行 `[R+0x6169, +…)`、列 `[R+0x6168, +…)`**（idx=row*41+col）；每格 `s16=ldrsh[P+0xC0+2·(face·0xC36+idx)]`：
  - `s16==0x7FFF` → 跳过（`0x37CA04–0x37CA0C`；只写 G=0xFF800000，record 留 0x00FF）。
  - `s16≠0x7FFF` → base=`T[row]+((K·s16+0x8000)>>16)`，score=clamp(...)；写 record+4/+8/+0xC/+0xE。
- **“fill 前最后一次 stage B 的 s16”** = 最近一次进入 `P` 的那张 block0/block1 表（`P+0xC0` / `P+0x192C`）。a1rt 的直读：`P+0xC0`（block0 s16）全 0x7FFF；两次 fill（若发生）读到的都是这张 ⇒ record 全 0x00FF ⇒ skip_score 100%。
- **录窗内 fill 跑没跑 = ○**：a1rt 没有 fill/commit 计数。两种世界同像（`offline_fill_observability` §2.2）：A 录窗内 fill=0（record 冻在 0xFF）；B 录窗内 fill 仍跑（~40–54/s）但每次读 s16 全 0x7FFF → 同样 reset 回 0xFF。**`0x37C400` 入口计数 + `0x37C97C`(valid s16 分支) 一站分。**
- 注：`0x37C400` 的 ROI 来自 **block1 头**（`P+0x191C+5..8`）；若 block1 flag=0/ROI=0，fill 会 0 行 → 两表留 0x00FF（这也让“只读 block0 全 0x7FFF + record 全 0xFF”可同时成立）。→ 下一枪必须读 **block1 头/ROI**。

---

## 6. 下一枪：加什么计数、读什么、判据

> 原则：a1rt 已证 **7 个 gate 计数在录窗内冻结**（可以整组砍掉腾 ~252 B 给 stage B/fill 站）；录窗是主战场，但要把 **preview 段**也分成 h0/h1（例如 h0 在行 228 读、h1 在行 720 读、h2 在 2199 读）。所有站取同 boot 的 Δ。

### 6.1 计数站（P0；按 v95sb/v95cg 同构做法，重放 stock 指令后回 next）

| 组 | 站（file） | 计什么 | 判什么 |
|---|---|---|---|
| **SB 入口/冷热** | `0x379AF4`（`0x379AE0` 入口 `mov x24,x1`） | `sb_entry` | `0` 而 gate>0 → **H1** |
| | `0x37AF4C`/`0x37AF50`（`ldr w0,[x19]; cbz w0,0x37AFF0`） | `cold` / `hot` | cold=0 而 gate>0 → **H1**（0x37AF10 走热） |
| | `0x37B02C`（`bl 0x379AE0` 调用点） | `sb_call` | =cold |
| **SB 结构** | `0x37A3FC` | `sbblk`（face-block 循环次数；应≈2×cold） | `sbblk=0` 而 entry>0 → **flags 0**（H2） |
| | `0x37A7AC`（逐格 eval） | `sb_eval` + **w11/w14/w3/R 直方图 + 4-bit mask**（照抄 v95sb 的 sbinv 站；`0x37A7D4`/`0x37AAE4`/`0x37AB6C` 直计） | 见 §6.3 |
| | `0x37AB80` / `0x37A7EC` | `s16_valid_wr` / `s16_invalid_wr` | `valid_wr>0` 而 fill valid=0 → fill 看不到 → H2/ROI；`valid_wr=0` → H1/H3 |
| | `0x37A804` | `u32=3` 写次数（与 invalid 写同计） | 对账 |
| **fill/commit** | `0x37C400` | `fill_cnt` | 录窗 δfill=0 vs >0（A/B 两世界） |
| | `0x37C97C`（`ldr w3,[x20,#0x21b8]`，唯一入边 `0x37CA0C b.ne`） | `fill_valid`（每次 fill 的 valid 格数累计） | `fill_valid=0` → s16 全 invalid（S2）；>0 而 accept=0 → 槽/ROI |
| | `0x37DCD4`（commit 入口 P≠0）/`0x37DD24`（no find） | `cin` / `nofind` | `cin−nofind−fill = dedup`（闭合） |
| | `0x37DC58`（snapshot 入口） | `snap` | 分 snapshot 停 vs AC-dedup |
| **辅助** | push `0x37D91C–0x37D934`（arr2 支）/`0x37DB94–0x37DBD4`（固定 P 支）；head `0x1_15C8898C` | push 次数 / head | 换槽（若 S+0xC0 变动） |

> 也可只装**最少 4 站**先分案：`0x37AF4C`(cold 计数) + `0x37A7AC`(eval，含 w11 求和) + `0x37AB80`(valid s16 写) + `0x37C400`(fill)。`w11==0` 占比用 `Σw11` 与 `sb_eval` 比（`mean w11=Σw11/eval`）：**mean w11≈0 ⇒ plane0 全 0x7FFF → H2**；`mean w11>0` 但 invalid 多 ⇒ 看 `w11==1∧R≠0` 与 w3。

### 6.2 同 boot 直读（不改 probe；录后立刻、服务模式复位前）

**必须同时读 block0 和 block1**（a1rt 只读了 block0，这是目前最大的盲点）：

| 读什么 | 地址（slot 相对） | 判据 |
|---|---|---|
| flags / recval | `PD_CTX[slot]+0xADE8..0xADF4`（即 DTO+0xADE0..0xADEC） | flag0/flag1 是否 1/1；recval0/1；`flag0=0` ⇒ block0 没被 stage B 重建（H2） |
| block0/1 头 | `+0xAEAC` / `+0xC718`（+5 col0,+6 row0,+7 W,+8 H,+0xA,+0xC） | ROI 是否 `(0,0,41,19)`；`W=0/H=0` ⇒ fill 0 行/H2 |
| **block0 s16** | `+0xAEBC`（=P+0xC0），1558 B | n_valid（≠0x7FFF）应 0（已知） |
| **block1 s16** | `+0xC728`（=P+0x192C），1558 B | **★ 若 >0 → H2（读到 block1 才有 valid）** |
| block0/1 u32 | `+0xB4D4` / `+0xCD40`，2×3116 B | hist 0/1/2/3；若 block1 有 0/1 → 有 valid |
| ROI | `R+0x6168..B` | 与 block1 头 ROI 是否一致；=0 ⇒ fill 0 行 |
| `R` 元数据 | `byte[R]`、`R+0x61B8`(K)、`R+0x616C`(T)、`R+0x61CC`(anchor)、`R+0x4` key | 非 0 证 fill/commit 写过；K/T/anchor 值是否合理 |
| record 两表 | `R+0x14+16idx` / `R+0x30C4+16idx` | `n_le3c`（应 0）/`n_00ff`（应 779） |
| 控制量 | `S+A4`、`S+A0`、`P_cur+0xB0`、`Punit[0]`、`P+0x6C`、`P+0xAC`、`*0x1_0FA3B424`、`head` | A4=0→recval0=0(R=0)；P+0xAC vs dedup 判定是否新 AC |
| 门/尺度 | `W+0x5C66`(w28=32)、`W+0x5C20`(score scale)、`W+0x5C80..8E`、`W+0x5C9C`(w9 阈值) | 同轮是否被改 |
| DTO 原样（可选） | 对一个刚完成的 job：`DTO+0x14` 的前 256 u16 plane0、`DTO+0x1ACC`、`DTO+0x3584` | 直接看 gate 写的 plane0 与 stage B 的输入是否一致（对 H2/H5） |

**分拍读**：在行 228（preview-A 末）、行 720（录窗末）、行 2199（preview-B 末）各读一次 s16/record/flags → 直接看“s16 是在哪一段变成全 0x7FFF 的”（若 preview-A 末已全 invalid ⇒ 从最初就没 stage B；若录窗后才变 ⇒ 是 preview-B 干的）。

### 6.3 预注册判据（if → then）

| # | 观测 | 判定 / 下一步 |
|---:|---|---|
| 1 | `gate Δ>0` ∧ `cold=0`（或 `sb_entry=0`） | **H1：0x37AF10 没走冷 / 没送到 0x379AE0** → 查 0x849700 完成链、status[0] 来源、0x37B240/849740 提交侧 |
| 2 | `cold>0` ∧ `sb_entry>0` ∧ `sbblk=0` | **H2a：face 全被 flag=0 跳过** → 读 DTO flag0/flag1、0x714958 的 face 门、何时置 1 |
| 3 | `sb_eval>0` ∧ `mean(w11)≈0`（w11==0≈100%）∧ gate nb7c>0 | **H2b：stage B 读的 plane0 全 0x7FFF** → 同拍读 block0/1 s16+flags+ROI；若 block1 有 valid ⇒ 读错块；再核 plane0 原样（`DTO+0x14` 前 256 u16）与 gate nb7c 的 face 归属 |
| 4 | `sb_eval>0` ∧ `w11>0` 且 invalid 主要来自 `w11==1∧R≠0` | 是**规则**（R 值）问题：读 recval0/1 是否 0/2/4；核对 `A4` 与 R 是否一致 |
| 5 | `sb_eval>0` ∧ `s16_valid_wr>0` ∧ `fill_valid=0`（或 fill=0） | stage B 有 valid，但 fill 没看到 → **ROI/block1/读路径**：读 `R+0x6168..B`、`P+0x192C`、`P+0x191C+5..8` |
| 6 | `fill_valid>0` ∧ `accept=0` ∧ skip_score 仍 100% | record 写了但 scan 读错 → 查 `S+0xC0` 槽、arg10、record 偏移、换槽 |
| 7 | `fill_cnt>0` 且 `fill_valid=0` 且 `s16_valid_wr=0` | 录窗内 fill 在跑，s16 全 invalid → 回 stage B 输入（同 #3/#4） |
| 8 | `fill_cnt=0`（录窗内），`fill_valid=0` | 录窗没 fill（0x00FF 是上次遗产）→ 先修 snapshot/commit 链（`snap`、`cin`、dedup、nofind） |
| 9 | `sb_eval>0 ∧ w11>0 ∧ valid_wr>0`，但末表读回仍全 0x7FFF | **H3：last-write-wins** → 看最后一次冷调用的 s16 输入 plane0（或 valid 写与 invalid 写的时间序列） |

### 6.4 不要做 / 容易读错

- **不要把 `commit` 列（0x41a017948=0x383B40，drive cmd9）当 0x37DCD0 commit**；不要把 `s16` 列（0x41a01794c=0x381160 bl 0x37DF60 的次数）当 s16 表；不要把 `S+30` 当 s16（a1rt 的 S+0=0，是主公式 10·res/BC）。
- **不要再用 `PD_CTX+0x358C/+0x85C4` 当 plane0**（那是 plane2）；w11 的输入在 `PD_CTX+0x1C/+0x5054`（=block+0x14/+0x504C）。
- **不要把 `nb7c=623,556` 当录窗 gate 产出**：录窗内 Δ=0；它是 preview 累计。
- **不要只读 block0**：必须同读 block1（+ flags/ROI）；“record T1/T2 全 0xFF”不能单独证明 block1 全 invalid（ROI=0 也会 0xFF）。
- **不要用 `w14` 门解释 a1rt**：R=0（A4=0），w14 门不触发；`w3==0` 不独立于 `w11==0`。
- 不要在“stage B 到底有没有跑”没数清前改 w28/阈值/填 s16/动 s16 缩放。

---

## 7. 未决（○）与证据边界

1. **a1rt 没有采**：cold/hot、0x379AE0/0x37A3FC 入口、w11/w14/w3/R 直方图、valid/invalid s16 写计数、fill/commit 计数、block1 s16/u32、flags/ROI、`S+0xC0` 逐拍槽、`P+0xAC`/dedup、`S+A0`、`Punit[0]`。→ 归因 H1/H2/H3 不能从现有 32 列唯一裁决（◇ 排序）。
2. **`a1rt` 的配置/姿态**（“a1”是什么：AF 模式/实验 tag/补丁）没有随数据落盘；本报告只以文件里的列与 rt/a1 的同型为据。a1 与 a1rt 两轮都“录窗 100% skip_score、无 main” → 疑似配置/姿态性，不能归为随机。
3. **`S+0xC0 → slot4`** 是录后一次直读，不是逐拍（a1rt 32 列里没有 S+0xC0）；不能证明录窗内槽没换。
4. **fill 的 ROI 来自 block1**：block1 头未读 ⇒ 不能排除 ROI=0 的“fill 0 行”退化。
5. **`0x37AF10` 的 status[0] 语义**（为什么为 0/非 0）只到“冷走 stage B、热不走”；`cold=941/941` 是 13:37 的旧窗，非 a1rt。
6. **w28=32 的取数**在 a1rt 没有同轮 `W+0x5C66`（`a1` 有：col27=32；a1rt 的 32 列没含它）；按 a1 同配置推 32。
7. 本报告只读离线；未连相机、未 stage/apply、未写其它文件。证据边界如上；下一枪 §6 可把 H1/H2/H3 一次分清。

---

## 附：本轮复算（只读；`.venv-mac/bin/python`）

```python
# a1rt 时间线（33 token：ts + 32 col；col i = token[i+1]）
# rows 0..228  preview-A: GATE 增量 w27p +1587034, g3p +66686, v6e=nb7c +56456
# rows 229..720 录窗:     w27p/g3p/v6e/nb7c Δ=0；e390 0->1475；call=commit 0->134；
#                         skip_score 0->256580 (=scan 全部)、accept=0、pick_null=code5=5219、pick_nn=0
# rows 721..2199 preview-B: w27p +11021614, g3p +289565, nb7c +245765 -> 623556
# sb_console_h1: eval=262722, inv=242543, valid=20179, sbblk=338
#   w11=[203470,43011,13211,2578,452], w14=[262340,168,95,63,56],
#   w3=[203470,54077,4777,327,71], R=[131651,0,131071,0], u32=[27,34,20118]
#   mask: valid 20179 | w11==1&R!=0 39073 | w11==0(&&w3==0) 203470
# v95nx: eval=u32h0+u32h1+u32h2+inv_n; blocks=eval/779; valid=u32h0+u32h1+u32h2
#   nx60_prev: 669604 nb7c / 1462 blk / 85712 valid (7.53%)
#   nx60_goodfill: 1640184 / 16395 / 206211 (1.62%)
#   eep_v6: 1340 / 410 / 141 (0.044%)
# r: w27p 3310->1512872, g3p 326->123671, nb7c 293->111919 in rows 0..241; 行242 accept=22
# a1rt: w27p 21,943,800; g3p 734,648; nb7c 623,556；录窗首拍(233) skip_score=376, accept=0
# S30/S34（a1rt）: 10*(B0-D0)/S30 ∈ {41..53} 整数、10*(B0-D0)/S34 ∈ {41..58} → 主公式，非 s16
```

*本文件只写 `work/round11/offline_stageb_invalid_20261218.md`；未改其它任何文件；未连相机。*
