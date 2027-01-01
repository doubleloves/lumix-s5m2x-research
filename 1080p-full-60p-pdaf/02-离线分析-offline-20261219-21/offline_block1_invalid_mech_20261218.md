# round11 · offline：block1「全 invalid」的判据、概率与「抓 valid」流程

> 2026-12-18 13:00–13:35｜子代理 `block1-invalid-mechanism`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM/DRAM；**只新建本文件** `work/round11/offline_block1_invalid_mech_20261218.md`，未改任何其它文件。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`；capstone 5.0.7）。
> 数据：`ns1_t0_ns1_123107.json` / `..._copy.raw`（12:31:07，block1 nvalid=25）、`ns1_t0_ns2_125540.json` / `..._copy.raw`（12:55:40，block1 nvalid=0）、`pdmulti_60p_ns1.txt` / `pdmulti_60p_ns2.txt`（各 2200 行×50 ms）、`sb_console_h1.json`、`ns1_record_T1/T2.raw`、`ns1_record_summary.json`、`pdmulti_60p_a1rt.txt`（仅用于读速/时域校正）；`work/round11/offline_{h3_quant,h3_mechanism,stageb_invalid,a1rt_revisit,lens_scale,7fff_writers_review,ns1_reconcile}_20261218.md` 与 lead session 的时间戳（仅用于 12:57 读数/读耗时）。
> 地址口径：**file** = 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、`Punit=0x1_15C21A70`（`[0]`=P，`[8]`=pending）、`R=[S+0xC0]`、`PD_CTX[slot]=0x1_15C22500+slot*0xE2B8`、`curslot=0x1_15C8706C`、`Punit[0]` 是 8 个 `arr2` 缓冲（`0x1_0FDFBE30+i*0x3498`）之一。**本文指令地址一律 file。**
> 证据级：**◆** 逐指令/逐字节/JSON 直读/纯算术｜**◇** 控制流+读数自洽的强推断｜**○** 缺 live/未证。

---

## 0. 一页纸（先看这 30 条）

### A. block1 的 invalid 判据（◆；与 block0 的差别只在 R=recval1=2）

1. **◆ 判据原样**（`0x37A7AC–0x37A7D4` + `0x37ABA0–0x37ABAC`，本轮 capstone 复读）：
   ```
   invalid ⇔ (w14==0 ∧ R>2) ∨ (w11==0) ∨ (w11==1 ∧ R≠0) ∨ (w3==0)
   ```
   `R∈{0,2}`（本窗）⇒ 第一项永远假；`w3==0 ⇔ w11==0` ⇒ **化简：`block0(R=0) invalid ⇔ w11==0`；`block1(R=2) invalid ⇔ w11≤1`**。
2. **◆ 差别就在 `w11==1` 的那条豁免**（`0x37ABA0: add x1,sp,#0x12a; ldrb w1,[x1,x20]; cbz w1,0x37a7c8; b 0x37a7d4`）：**只有 R==0 时 `w11==1` 才回 `0x37A7C8` 再要 `w3!=0` → valid；R≠0 直接 invalid**。所以 **block1 valid ⇔ w11≥2**（4 个 phase 里至少 2 个 plane0≠0x7FFF）；block0 valid ⇔ w11≥1。
3. **◆ R 就是 recval1 的低字节，来源逐段对上**：
   - 取：`0x379C80 x6 = x28+0xADE4`（x28=block=PD_CTX[slot]+8）→ `0x379CE0 ldr w0,[x6]` → `0x379CE4 strb w0,[sp+0x12a+face]` → 循环尾 `0x379D44 add x6,x6,#8`（face0 用 block+0xADE4=**recval0**，face1 用 block+0xADEC=**recval1**）→ 判据处 `0x37A7B4/0x37ABA4 ldrb w1,[sp+0x12a+x20]`（x20=face=arg10）。
   - 灌入：gate `0x714864 ldr x1,[x19,#0x168]→DTO+0xADE0`、`0x71486c ldr x1,[x19,#0x170]→DTO+0xADE8`（x19=job/desc8 区：**flag0=+0x16C、recval0=+0x170、flag1=+0x174、recval1=+0x178**）；cold 拷贝 DTO→PD_CTX[slot]+8；stage A 再拷进 sp。
   - 值：ns1/ns2 的 `desc8`（idx 1 / 7）**都** `flag0=1,recval0=0,flag1=1,recval1=2`；`desc10` row0（file `0x1500CF8`）= `(0, 0, 2, 0, 1)`（+4=recval0=0，+8=recval1=2）；`S+A4=0` 全程（ns1/ns2/a1rt）。⇒ **block1 的 R 恒=2，没有豁免**。
   - 旁证：R 同值还进 stage A 的归一化分母 `0x379CE8 and #0xff; add #1; sdiv`（R+1）；`recval` 不是"PD 有效位"。
4. **◆ 一个未用到的"可控口"**：A4=1 时 desc10 row1 recval0=4（仍 recval1=2）→ **两块都 R≠0 ⇒ 两块都要求 w11≥2**。今晚所有窗 A4=0（row0，face0 才有豁免），所以"block0 松、block1 严"；**若哪天 A4=1，block0 会更难**（本报告只记录，不建议改）。
5. **◆ w14 与本题无关**：R∈{0,2} ⇒ `R>2` 假；w14 只存在于那一项里。`u32` 三档、`s16` 数值都不进 w11 判据（u32 是后置门，见 §2）。

### B. ns1 的 block1=25 是怎样过的（无 w11 直读；只能从 side 量推）

6. **◆ 没有 w11 直读**：ns1/ns2 这轮没装 v95sb/v95cg（pdmulti 32 列无 w11/nb7c），JSON 也只有 s16/u32。○ "25 个格各自的 w11" 不可知。
7. **◆ 25 个格就是 `w11≥2` 的格**（由判据反推）：copy block1 s16 nvalid=**25**（`s16≠0x7FFF`）；u32 hist `{3:754, 1:18, 2:7}`（=25 个非 3）——**s16/u32 自洽**；block0 全 0（u32 全 3）。
8. **◆ 这 25 个是「空间成簇的一小片」**：rows 5–17、cols 14–19（bbox 13×6=78 格，占 779 的 10%，却装了 25/25 个 valid → 局部密度 32%）；8-邻接无序对数 **43**，随机抽 25 格只有 **2.88±1.64**（z≈24，p<0.001）→ 不是散点，是一块"valid 岛"。
9. **◇ 这 25 个大概率多数是「刚好 2 个 phase」**：按 sb 的 w11 条件分布（w11≥2 的 16,241 格中：w11=2 81.3%、3 15.9%、4 2.8%）→ ~20 个 `w11=2`、~4 个 3、~1 个 4；相位成本 = 2.21×25 ≈ **55 nb7c**（下界 2×25=50）。**所以 25 valid ⇒ 这一块至少 ~50 个 plane0 有效写**（若按 sb 2.21 系数 ≈55）。
10. **◆ 另一个"过门"条件：u32 档。** scan `0x380708 ldr w0,[x0,#0x8a8]; cmp #1; b.hi skip` ⇒ **accept 要 u32≤1**（tier0/1）。ns1 这 25 个：**tier1=18、tier2=7、tier0=0 ⇒ 18/25（72%）过 u32 门**。对照 sb 窗：valid 20,179 中 u32 `[27,34,20118]`，**≤1 只有 61 格（0.30%）** → sb 的 valid 几乎全会在 u32 门被拒。**ns1 这一块不仅 w11≥2，而且 u32 档恰好"好"（w6 160–199）——两件事同时成立，才有 main。**
11. **◇ 25 不是孤例、状态能持续**：12:41 的 T2 有 22 valid，其 idx 与 12:31 copy 的 25 个 valid **重合 16 个**（Jaccard 0.52；`copy25\T2` 9 个、`T2\copy25` 6 个）；12:33 的 T2 也有 25 valid。⇒ **同一片 valid 岛至少活了 ~10 分钟**（12:31→12:41），只是边缘在变。
12. **⚠ 25（copy）≠ REC 当时那张表**：REC 时 main 选的 idx474（s16=1298）在 copy 里是 0x7FFF，copy 的 25 个值里也没有 1298；12:33 T2 的 25 个分数也不是 copy 25 个 s16 的分数。⇒ 同一"好状态"下也换过表；**"数到 25"不能当成"必是那张能 accept 的表"**（还要看 T2/u32/zone，见 §6）。

### C. 「最后一次 stage B 全 invalid」要什么 / nb7c 定量

13. **◆ 要"两表全 invalid"**：**block0**：face0 的 779 格 `w11==0`（=4×779 plane0 全 0x7FFF）；**block1**：face1 的 779 格 `w11≤1`。**注意 block0 的 `w11==1` 是 valid**，所以"全表 invalid"里 block0 的条件比 block1 更狠（连 1 个有效 phase 都不许有）。
14. **◆ 本窗（ns1/ns2）里 block0 早就全 invalid**：6 次 block0 读（ns1: slot0/slot6/copy；ns2: slot3/slot6/copy）**全是 nvalid=0、u32 全 3**；而 12:31 copy 的 block0 第二表也全 0。⇒ 在 ns1/ns2 的配置里，**"全表 all-invalid" 实际只由 block1 决定**（block0 的 face0 supplement 已≈0；v95pb 旧数 `nb7c f0/f1=55/455` 说明 face0 本就极弱；反例：goodfill 的 block0 曾有 25 valid、sb 的 w11==1∧R==0 3,938 格 valid ⇒ "face0 死"不是永久定律）。
15. **◆「全 invalid」≠「gate 全灭」**：block1 允许 `w11==1`；sb 里 `w11==1` 占 **16.37%** 的格、贡献 **43,011/78,975 = 54.5%** 的 nb7c，其中 R≠0（face1，block1 判 invalid）**39,073 = 49.5% 的全部 nb7c 是"单 phase 白写"**。⇒ 一个块即使有 ~100 个 nb7c，只要全是"每格 1 个"，block1 仍能 0 valid（但这时 block0 反而会因 R=0 的豁免而有 valid——要"两表全 invalid"，face0 必须 0 phase）。
16. **◆ nb7c→valid 的定标（sb 窗，85mm/G3=100，池化）**：`valid/nb7c = 20179/78975 = 0.2555`（含 block0 豁免）；`w11≥2` 只算 block1 类型 = `16241/78975 = 0.2056`；**每个 w11≥2 有效格平均吃 35,964/16,241 = 2.214 个 nb7c**（该块最低 2）。
17. **◆ 若 nb7c = N（这块的 Σw11；779 格 × 4 phase），预期 valid 数由 w11 边际决定**（用 sb 的 w11 直方图拟合 cell 级 β-binomial：mean=0.3006、Var=0.3903 vs 二项 0.2780 → ICC=0.135；每 phase 通过率 `m=N/3116`、`α=m·6.424, β=(1−m)·6.424`）：

    | N | E[block1 valid] (BB) | iid 相位 | P(block1 全 invalid) BB | iid |
    |---:|---:|---:|---:|---:|
    | 0 | 0 | 0 | 1 | 1 |
    | 25 | 3.8 | 0.3 | 2.2e−2 | 0.74 |
    | 42 | 6.5 | 0.8 | 1.4e−3 | 0.43 |
    | 50 | 7.9 | 1.2 | 3.6e−4 | 0.31 |
    | 75 | 12.3 | 2.6 | 4.2e−6 | 0.072 |
    | 100 | 16.9 | 4.6 | 3.6e−8 | 9.8e−3 |
    | 125 | 21.9 | 7.1 | 2.3e−10 | 7.8e−4 |
    | **150** | **27.1** | 10.1 | 1.1e−12 | 3.7e−5 |
    | 200 | 38.2 | 17.6 | 9.4e−18 | 1.8e−8 |
    | **234** | **46.4** | 23.8 | 1.7e−21 | 3.2e−11 |
    | 300 | 63.3 | 38.0 | 2.1e−29 | 1.3e−17 |
    | 400 | 91.6 | 64.5 | 4.9e−43 | 5.9e−30 |

    - 反推：**ns1 的 25 valid ⇒ N≈135–140（BB 反解；下界 ≥50）** ⇒ 那一块 nb7c 很足。
    - **ns2 的 nb7c 没采（○）**：ns1/ns2 没装 v95cg/pdmulti 无 gate 列。其它窗的参考：sb 234/face-block、nx60_prev 237、**a1rt ≈42（G3=150，同一栈；但这是按"3 job/50 ms"推的，○）**。**若 ns2 的 N 只有 ~42–50，则 iid 模型下 P(全 invalid)≈0.3–0.4（很常见）；若 N~234，则必须引"块级 latent"（§4）。** 现在分不了。
18. **◆ ns2 的「全 invalid」是 M1（主 eval 全 invalid），不是 M2**：ns2 T0 的 `W+0x5C03=0`、`DTO+0xA074=0`（M2 两门都关）、copy 里 **真第二表**（`copy+0x160F` / `copy+0x2E7B`）**全 0**（M2 从没写过）。⇒ w11≤1 ×779 是唯一解释。
    - ⚠ 更正：`ns1_t0_*.json` 的 `second_tbl_155F_nz=779` 是**读错偏移**（脚本读 `PD_CTX+0x155F`，而 block0 第二表在 `PD_CTX+0xAEAC+0x155F=PD_CTX+0xC40B`，P copy 里是 `+0x160F`）→ **该字段作废**，真表全 0。
19. **◆ 观测到的 block1 nvalid（直接读）= 7 个块读数、3 个时点**：
    - **12:31:07（ns1）**：PD_CTX[0]（curslot）=**28**、copy=**25**、PD_CTX[6]=**1**；block0 均 0。
    - **12:55:40（ns2）**：PD_CTX[3]（curslot）=**0**、PD_CTX[6]=**0**、copy=**0**；block0 均 0；u32 全 3。
    - **12:57:07（同 ns2 boot，无用户动作）**：`Punit0+0x192C` = **1**（Punit0 回到 `0x10fe12e58`，R 仍 `0x10fd90fb0` 但 byte0→1、key 0x583e→0x636e：期间又 commit 过一次、仍是 0 valid）。
    - ⇒ 块间/时刻间可差 **0 ↔ 28**（两个数量级）；而且**同一时刻** ns1 的三个块 = 25/28/1 也不同 → **per-block 异质是硬的**。
20. **◆ 同一次 T0 读内部就已经在变**：ns1 的 slot0（curslot）读回 `s16_1_nvalid=28` 但 `u32_1_hist` 只有 **4** 个非 3（`{3:775,1:3,2:1}`）——s16 与 u32 本该逐格同生同灭（同一次 eval 成对写）⇒ **读 s16（1558 B）与随后读 u32（3116 B）之间，slot0 被 stage B 重写/或 curslot 换了**。**T0 全程 1.67 s，表在 1 s 量级内就会变**（见 §6）。
21. **◆ 状态是可持久的（分钟级）**：§0-B-11 的 16/25 重合；12:31 的 25 → 12:41 的 22 → 12:55 的 0 → 12:57 的 1。⇒ 不是"每个 job 一枚独立硬币"；是**慢变量**（焦点/场景/数据面状态）在变，块是它的采样。

### D. 概率（详见 §4）

22. **◆ 只用 sb 边际的 cell 级独立假设**：`(1−0.06183)^779 = 3.2e−11`（block1 型；用全 valid 0.0768 是 `9.2e−28`，不适用于 block1 的严判据）；**cell 级 β-binomial(ICC=.135)**：pooled p=.0618 → P0≈**0.14**；face1 若拿走全部 w11≥2（a=0，p=.124）→ P0≈**0.019**（quant 的 1.9%）。⇒ 模型之间相差 12 个数量级 ⇒ 不可当事实。
23. **◆ 把观测当样本（最接近可用）：7 个块读数 `[25,28,1,0,0,0,1]` → BB 矩估计 p=.0101、ρ=.0257 → `P(block1 all invalid)=0.307`**（bootstrap 90% CI 0.037–0.65）；取每时点代表 `[25,0,1]` 也给 **0.30**；直接数：0 占 3/7=43%，≤1 占 5/7=71%。**⇒ 工作数字：P(一块 block1 全 invalid) ≈ 0.3（10⁻¹ 量级），不是 10⁻²⁷。**
24. **◇ 连续 k 块全 invalid**：独立 `P0^k` → k=2 **0.094**、k=3 **0.029**、k=4 **0.0089**；**若状态共享（慢变量持续，更符合 §0-21）**，用同一 β 先验 `E[(1−p)^{779k}]` → k=2 **0.237**、k=3 **0.204**、k=4 **0.183**、k=5 0.168。**观测上 12:55:40 同一时刻 3 个块读数（slot3/slot6/copy）全 0** ⇒ "多块同时 0" 也是常态。**"最后一块全 invalid" ≈ 0.1–0.4/枪**（不是小概率），"连续 2–3 块全 invalid" 也非奇事。

### E. 什么能改变它（逐条，§5）

25. **◆ 不是这些索引**：`desc idx`（1 vs 7）、`head`（13 vs 0）、`rs/curslot/nextslot`（2/0/2 vs 5/3/4）、`Punit0` 的 arr2 槽（ns1=**arr2[7]**，ns2=**arr2[2]**）、`Punit8`（arr2[1] vs arr2[3]）——**它们都没有到 w11 的代码路径**：w11 只由 gate 写进 DTO plane0 的字节决定；P 缓冲整块被 snapshot `memcpy` 覆盖（不残留旧内容）；`desc idx` 只改 desc8 的 hdr/S1（影响 s16 大小）而 ns1/ns2 的 desc8 四个 flag/recval 字节都是 `[1,0,1,2]`，desc10 row0 也一样（A4=0）。
26. **◆ 也不是 eSM/SDM、preview 时长**：ns1/ns2 的采样流程逐项相同（开机→部署→**preview ~3 min**→110 s pdmulti→在窗内按录；两窗 preview 开始态都是 `state=0 s78=6 s98=0 eSM=46 D0=0`；preview 各 ~201/207 s；REC 各 22.15/18.0 s）。eSM：两窗都是预览 46 → REC 42。**REC（eSM42）冻结 PD → 表冻结**，这是"按录即冻结"的机制（ns1 main 435/437 拍）。
27. **◇ 与 valid 同向变化的只有"数据面状态"**：ns1 读时 D0=**13607=AC**、S30=**1298**；ns2 读时 D0=**13542**（=AC−65）、S30=**142**；12:57 同 ns2（D0 13542、S30 142）但 nvalid 1。**D0/焦点位置最像那个"慢变量"**（也可能只是果/共同果）；**时间**：按 cntvct 时间戳（假定开机起算）ns1 窗口 367→478 s、ns2 259→369 s ⇒ **两窗不是同一 boot（中间重启过，12:49:31）**；"开机后多久"是个未验证候选，但没有静态机制。
28. **◇ 结论：ns1 会 25 不像被某个索引"打开"，更像这一 boot/这一段数据面落在"好状态"**（且好状态持续 ≥10 min；坏状态至少 2 min 后还 0→1）；**唯一可控的杠杆是"按录时机"**：REC → eSM42 → 无 PD → 把当下那张 T2 冻住 22 s。**按录那一刻 T2 有没有 valid，决定这一枪的 main。**

### F. 可操作：poll block1 nvalid → 用户按录（详见 §6）

29. **◆ 最快读 = `[Punit0]+0x192C` 的 1558 B（779×s16，390 个 u32 = 1 次 `pdstream`，≤512 上限）**；实测 T0 脚本 **1672 ms / 约 65 次 read_bytes ⇒ ~26 ms/次**（ns2: 1661 ms；含 Python 启动 ≈ 上界，纯读应 ≤ 此）。⇒ **只读它 ≈ 38 次/s（上界）；连"读 Punit0→读 1558 B→复读 Punit0"3 次调用约 78 ms → ~13 次/s**（主机侧）。
   - `R+0x30C4`（T2 score）是 779×16 B=**12,464 B = 7 次调用 ≈ 180 ms**（8 倍慢，且中间会被下一次 fill 撕），只适合"确认/收尾"，不适合做触发。
   - 更快的办法：上机写一个只读小工具（仿 pdmulti/pdstream）：每次 `Punit[0]` 取指针 + `+0x192C` 数 nvalid，按 20–50 ms 打印 `ts,P,nvalid`（20–50 Hz；输出 ~几十 B/样本）。
30. **◆ 读到的 nvalid 对应哪一份 / 时序（**先更正题面口径**）**：真实顺序是 **stage B → snapshot(PD_CTX→P) → (promote Punit[0]) → commit(dedup→**fill**→`memcpy(R+0x61D0←P)`→byte0=1) → 下一 Y1 的 scan**（不是 fill→commit→snapshot）。四份表各有归属，见 §6.1 表。**触发用 `[Punit0]+0x192C`（下一份 fill 输入）；确认用 `R+0x30C4` 的 n_le3c（scan 现在看到的）**。
31. **◆ 触发判据**：`nvalid(Punit0+0x192C) ≥ 1` → 再确认 `T2 n_le3c ≥ 1`（且 u32≤1 至少 1 个、ROI=(0,0,41,19)）→ 让用户**立刻按录**（REC 冻结）。**建议阈值 nvalid≥10 更稳**（好状态 nvalid 25–28；12:57 的 1 可能只是边缘，还不一定过 u32/zone）；**若只看到 1 → 先别按录，继续 poll**。**时间判据**：poll 周期 ~80 ms ≪ 好状态寿命（分钟级）⇒ 看到 25 级别后再按完全来得及；真正的 deadline 是"下一次 fill 把它盖掉"（快变量，可能 <100 ms）——所以**以 T2 `n_le3c>0` 为最后确认**，确认后 1 s 内按录；按录后立刻再读一次 T2 记下"被冻结的那张表"（读数 12,464 B，REC 中表冻结、可慢慢读）。
32. **下一枪（§7）**：① 每 80 ms poll `Punit0+0x192C` nvalid（必须）＋同拍 `D0/S30/state/s98`（找慢变量）；② 在"当 nvalid>0"那一刻读 `R+0x30C4` n_le3c、`R+0x8114` u32、`R+0x6168` ROI、`D45/D49`、`S+0xC0`/byte0；③ 同读 `curslot` block1（`PD_CTX[curslot]+0xC728`）与 block0（+0xAEBC）以及 **block0 真第二表**（`PD_CTX[curslot]+0xC40B`，或 copy+0x160F）——判 M1/M2、判 last-write-wins；④ T0 里别只读 block0；⑤ 若要 per-block 分布：装回 `sb_zblk/sb_tailz`（quant §5.1）或至少 per-block `sb_valid` 增量。

---

## 1. block1 的 invalid 判据：R=recval1 的哪一字段（逐指令）

### 1.1 判据段（◆，`0x37A7AC–0x37A7D4`，capstone 重读）

```
37a7ac: cbnz  w14, 37a7c0        ; w14!=0 → 跳过 c1（R>2）
37a7b0: add   x1, sp, #0x12a
37a7b4: ldrb  w1, [x1, x20]      ; R = u8[sp+0x12a + face]
37a7b8: cmp   w1, #2
37a7bc: b.hi  37a7d4             ; c1: (w14==0 ∧ R>2) → invalid
37a7c0: cmp   w11, #1
37a7c4: b.eq  37aba0             ; w11==1 特殊支
37a7c8: cmp   w11, #0
37a7cc: ccmp  w3, #0, #4, ne     ; w11>=2 比 w3；w11==0 → Z=1
37a7d0: b.ne  37aae4             ; w11>=2 ∧ w3!=0 → valid
37a7d4: ... invalid（s16=0x7FFF @37a7ec；u32=3 @37a804）

37aba0: add   x1, sp, #0x12a
37aba4: ldrb  w1, [x1, x20]      ; 再读 R
37aba8: cbz   w1, 37a7c8         ; w11==1：R==0 → 回 37a7c8（还要 w3!=0）
37abac: b     37a7d4             ; w11==1 ∧ R!=0 → invalid
```

- `w11` = 4 phase 里 `plane0≠0x7FFF` 的个数（`0x37A530–0x37A574`，`ldrh w4,[x1,#0x14]; cmp w4,0x7FFF`）；`w3==0 ⇔ w11==0`（sb 数据逐位相等 `w3_h0=w11_h0=203470`；结构上 w11≥1→w3≥1）。`w14` 在 R∈{0,2} 时无效（`R>2` 假）。
- **⇒ 本题两档**：`R=0`：invalid ⇔ `w11==0`（w11=1 有效）。`R=2`：invalid ⇔ `w11≤1`（**valid ⇔ w11≥2**）。
- 附加：`w11==1 ∧ R==0` 还要 `w3!=0`；sb 数据里 w11==1 时 w3≥1 ⇒ 实际就等于 w11≥1。

### 1.2 R 的完整来源（◆）

| 步 | file | 指令 | 结果 |
|---|---:|---|---|
| 取 recval 对 | `0x714864–0x714870` | `ldr x1,[x19,#0x168]→DTO+0xADE0`；`ldr x1,[x19,#0x170]→DTO+0xADE8` | flag0/recval0、flag1/recval1（x19+0x16C=flag0、+0x170=recval0、+0x174=flag1、+0x178=recval1；即 desc8 区） |
| cold 拷贝 | `0x37B000–0x37B014` | `memcpy(PD_CTX[slot]+8 ← DTO, 0xE2B0)` | block/flag/recval 都进 PD_CTX |
| stage A 拷 sp | `0x379C80` / `0x379CE0` / `0x379CE4` / `0x379D44` | `x6=x28+0xADE4`；`ldr w0,[x6]`；`strb w0,[sp+0x12a+face]`；`x6+=8`/face | face0←block+0xADE4=**recval0**；face1←block+0xADEC=**recval1**（都只取低 8 位） |
| 判据读 | `0x37A7B4` / `0x37ABA4` | `ldrb w1,[sp+0x12a+x20]` | R |
| 也作分母 | `0x379CE8–0x379CF0` | `and #0xff; add #1; sdiv w3,w7,w0` | `(R+1)` 进 stage A 归一化（同字段） |

- ns1/ns2 实测：`desc8` idx=1 / 7 → `flag0=1, recval0=0, flag1=1, recval1=2`（两轮相同）；`desc10` row0（file `0x1500CF8`）= `(0, 0, 2, 0, 1)` → +4 recval0=0、+8 recval1=2、+0xC/+0x10 = arg10 (0,1)；`S+A4=0`（ns1/ns2 pdmulti 2200/2200）→ 用 row0。
- `DTO_ADE0_flags = 01 00 00 00 | 00 00 00 00 | 01 00 00 00` → flag0=1、recval0=0、flag1=1（recval1 未在这 12 B 里）→ 与 JSON flags 一致。
- **所以"block1 的 R=2" = `recval1`（u32=2）的低字节**，不是 flag、不是 readback 的高位、不是 desc10 的 arg10。
- 注：`recval0/1` 是 desc10（A4 行）里的 v0/v1 标记（row0 0/2、row1 4/2、row2 1/2…）；`R>2` 只有 A4=1（row1 recval0=4）才会出现。**A4 由 `S+A4` 写点决定（`W+0x5CA6==0` 时 A4=(P_obj+0xB0)!=0）**；本窗 P+0xB0=copy_B0=0 ⇒ A4=0。

---

## 2. ns1 的 25：`w11≥2` 的格是怎么聚出来的

### 2.1 直接读数（◆）

- `ns1_t0_ns1_123107.json`：`copy_s16_face1_nvalid=25`、`copy_s16_face0_nvalid=0`；`slots.0.s16_1_nvalid=28`、`slots.6.s16_1_nvalid=1`；block0 全 0。
- copy block1：`u32 {1:18, 2:7, 3:754}`（=25 个非 3，与 s16 nvalid 对得上）；`s16` 均值 182、中位 **135**、sd 934、范围 **−1972…1850**。
- 25 个 idx（row,col）：(5,15); (6,14),(6,15),(6,16),(6,17); (7,15),(7,16),(7,17),(7,19); (8,14),(8,15); (9,14),(9,15); (10,14),(10,15),(10,16),(10,19); (11,14),(11,15),(11,16); (14,14),(14,19); (17,14),(17,15),(17,16) → 见 §2.2 的簇。
- **没有 w11 直读**：本轮没有 sb/`w11` 站；`pdmulti_60p_ns1/ns2` 的 32 列（`#f`）里没有 gate/w11/nb7c 列。⇒ 以下不能标 ◆。

### 2.2 25 = 「一片 valid 岛」，不是散点（◆ 算术）

- 8-邻接无序对 = **43**；随机取 25/779 格（5000 次）均值 **2.88**、sd 1.64、max 11 ⇒ z≈**24**。
- bbox：rows 5–17（13）× cols 14–19（6）= 78 格 → 局部密度 **25/78=32%**（全表 3.2%）。行内：r6 有 14–17 连续 4 格；r10 14,15,16 + 19；列 14/15 各 7/8 个。
- 即：这一块的 plane0 在 `(col 14–19, row 5–17)` 一带成片地有 ≥2 个 phase 过门 → 是一帧/一 job 的"局部 valid 岛"。

### 2.3 它为什么能过 w11≥2（◇）

- 25 个都是 `w11≥2` 的格（判据反推）。按 sb 的 w11 条件分布，**条件于 w11≥2 时**：`w11=2` **81.3%**（13,211/16,241）、`w11=3` 15.9%、`w11=4` 2.8% ⇒ 25 个里大概率 ~20 个是"恰好 2 phase"。**所以 25 个有效 = 至少 2×25=50 个 plane0 有效写、期望 ~55 个**（sb 的 `Σw11(w11≥2)/N(w11≥2)=35,964/16,241=2.214`）。
- 反过来看：sb 窗有 `78,975` nb7c → `16,241` 个 w11≥2；**ns1 的 25 至少对应 50 nb7c（face1）**。若按 §3.3 / §0-17 的表反解（BB）：25 valid ⇔ N≈135–140。
- **u32 档也是"能 accept"的**：18/25 是 u32=1（w6∈(159,199]）→ 过 `0x380708 cmp w1,#1; b.hi skip`（u32≤1）的 18 个；sb 窗 valid 的 u32≤1 只有 61/20,179=0.3%。**ns1 这块"w11≥2 且 u32 档顺"是 main 的前提。**
- 「w11=1（仅 1 个 phase 有效）的格数」在这块不可知；sb 里 w11=1 占 16.4% ⇒ 若同比例，这块另有 ~127 个 w11=1 格（对 block1 无效，但若是 face0 会给 block0；block0 是 0 ⇒ face0 的 w11=1 也为 0 ⇒ face0 这轮比 sb 弱得多）。

### 2.4 「25」还会变：别把 25 当那张表

- 12:31 copy 的 25 与 12:41 T2 的 22：**交集 16**（`copy25\T2`=220,260,304,306,429,588,593,711,713；`T2\copy25`=301,310,506,522,629,674）。T2 22 的 bbox 扩到 cols14–30（多出 310、522、674 等）。
- REC 时 main 的 idx474（s16=1298）在 copy 25 里 = **0x7FFF**；copy 25 的值里没有 1298；12:33 的 T2 25 个分数（60×9,0×9,29×2,50,52,59,2,24）**也不是** copy 25 的 s16 用 K=150733/w0=34/anchor=13607 算出来的分数（copy25 分数是 60×10,0×5,55,43,40,26,21,13,11×2,10,8）。⇒ **12:31 的 copy、12:33 的 T2、REC 时的 T2 是不同快照**；"valid 岛"是**同一区域上随时间换内容**的。
- 12:31 T0 的 `slots.0`（curslot=0）28 valid 与它的 u32 hist（仅 4 非 3）**自相矛盾** ⇒ 读的过程中这块被重写（或 curslot 变）——**§6 的"中途会变"实证**。

---

## 3. 「最后一次 stage B 全 invalid」需要什么

### 3.1 条件（◆）

设 `block0=PD_CTX[slot]+0xAEAC`（face0）、`block1=PD_CTX[slot]+0xC718`（face1）。

| 表 | 判据（R∈{0,2}） | 全 invalid 的条件 | 备注 |
|---|---|---|---|
| block0 (R=recval0=0) | invalid ⇔ w11==0 | **779 格全部 w11==0**（4×779 个 face0 plane0 全是 0x7FFF） | `w11==1` 也 valid（R=0 豁免）→ 比 block1 更狠 |
| block1 (R=recval1=2) | invalid ⇔ w11≤1 | **779 格全部 w11≤1**（每格最多 1 个 phase 有效） | 允许 `w11==1`（占比大） |

- **fill 的输入 = snapshot P = 最后一次 cold stage B 写的 block0+block1**（`fill` 读 `P+0xC0` / `P+0x192C`）。**"最后一次 stage B 全 invalid"= 这两条件同时成立**。
- 本窗（ns1/ns2）实测：**block0 的 6 次读数都是 0（u32 全 3）** ⇒ block0 条件已满足；**"全表 invalid" ≈ "block1 全 invalid"**。但要记住：goodfill 的 block0 有过 25 valid、sb 有 3,938 个 `w11==1∧R=0` valid ⇒ face0 不是永远死。
- 若 M2（`0x37AD28` 特殊支）被触发，它**只写 block0**，完全不碰 block1（`0x37AD28–0x37AE48` 全用 x28=block 的 block0 偏移、无 face 步长）。**要 block1 全 invalid 仍只能靠 w11≤1** ⇒ **M2 不能单独解释"block1 全 invalid"**；本窗 `W5C03=0`、`DTO+0xA074=0`、真第二表全 0 ⇒ **M2 关**。

### 3.2 「全 invalid」≠ gate 全灭：允许 `w11=1` 的单 phase 白写

sb（60p，85mm，G3=100）的 w11 直方图（`sb_console_h1.json`，n=262,722）：

| w11 | 0 | 1 | 2 | 3 | 4 |
|---|---:|---:|---:|---:|---:|
| 格数 | 203,470 | 43,011 | 13,211 | 2,578 | 452 |
| 占比 | 77.45% | 16.37% | 5.03% | 0.98% | 0.17% |
| 贡献 nb7c | 0 | 43,011 | 26,422 | 7,734 | 1,808 |

- `Σw11=78,975`：**w11=1 的格贡献 43,011（54.5% 的 nb7c）**；其中 `w11==1∧R≠0`（face1、block1 invalid）= **39,073**（=49.5% 的全部 nb7c）、`w11==1∧R==0`（face0 valid）=3,938。**w11≥2 的格贡献 35,964（45.5%），16,241 格 → 2.214/w11≥2 格**。
- 所以：**一个块可以 nb7c 不小、但 block1 仍 0 valid**——只要这些有效 phase 都落在不同格（w11=1）。真正决定 block1 valid 的是"**同一格凑到 ≥2 个 phase**"（配对率），不是 nb7c 总量。
- 反过来：要 block0 (R=0) 全 invalid，必须**一个 w11=1 的格都没有**（face0 全部 0 phase）；本窗 6/6 block0=0 说明 face0 这轮确实几乎无供给。

### 3.3 nb7c→valid 的换算表（◇ 模型 + ◆ 定标）

- 经验正比：sb 的 `valid/nb7c=0.2555`（含 block0 豁免）、`w11≥2/nb7c=0.2056`；`2.214 nb7c / w11≥2 格`。
- 若该块 `Σw11 = N`，且把 sb 的 w11 边际（含 cell 内 4-phase 过散 ICC=0.135）按 β-binomial 缩放：见 §0-17 表。**粗略 V ≈ 0.20–0.26·N**（小 N 时非线性的尾巴更长）。
- 反查：**V=25 → N≈135–140**；**V=1 → N≈15**（BB）；N=234 → V≈46。
- **ns2 的 N 没测**：没装 v95cg/pdmulti 无 gate 列。可比的窗：sb 234/face-block（G3=100，85mm，不能直接套）／nx60_prev 237（G3=150）／**a1rt 42（同栈 G3=150，但 job 数按"3 job/50ms"推，○）**。**若 ns2 N≈42–50 → iid 下 P(0)=0.31–0.43（正常）；若 N≈234 → iid 下 P(0)≈3e-11（必须靠块级 latent）。** 目前无法区分（○ 最大缺口）。

---

## 4. 概率估计

### 4.1 四把尺子（同一问题，差 20 个数量级）

| 模型 | P(block1 全 invalid) | 依据 |
|---|---:|---|
| cell 独立，sb 边际 p=w11≥2=.06183 | **3.2e−11** | `(1−.06183)^779` |
| cell 级 β-binomial，ICC=.135，p=.06183 | **0.14** | 用 sb w11 过散 fit（§4.2） |
| 同上，p=.1239（face1 独占全部 w11≥2，a=0） | **0.019** | quant §1.4 那档（1.9%） |
| **观测 7 个块读数拟合 β-binomial**（p=.0101, ρ=.0257） | **0.31**（90% CI 0.04–0.65） | `[25,28,1,0,0,0,1]` 矩估计 |

- 为什么 sb 边际和观测差这么多：**sb 窗（85mm、G3=100、不同配置）的 w11 均值/供给不是 ns1/ns2 窗的**；ns1/ns2 的 nb7c 未知（§3.3）。**直接用 sb 的 p 套到 ns1 的块就是错的**（sb 的 valid/block=59.7 是 ns1 25-28 的 2 倍）。所以真正可信的是**直接读数的经验频率**：0 有 3/7，≤1 有 5/7。
- 观测量只 7 个块读数、3 个时点（12:31 / 12:55 / 12:57），且**同一时刻不独立**（同一状态的多份槽）→ CI 很宽，只配当"数量级=10⁻¹"。

### 4.2 计算口径（可复算）

- sb w11：mean=0.300603, Var=0.390332。二项零假设：`4p(1−p)`（p=.075151）=0.278012 → 比 1.404；ICC=(ratio−1)/3=**0.135**。β-binomial 参数：`k=1/ICC−1=6.424`；`α=m·k, β=(1−m)·k`（m=每 phase 通过率）。
- 当每块 Σw11=N → m=N/3116 → `f=Σ_{x≥2} BB(4; α,β)` → `E[valid]=779f`；`P(全 invalid)=(1−f)^779`（cell 级给定块均值）。表中数字即此（N=0/25/…/400）。
- 7 个观测的 BB 矩估计：mean=7.857、Var=163.1 → p=.01009、`ρ=(Var/(n p(1−p))−1)/(n−1)=.0257` → α=.383、β=37.57 → `P0=B(α,β+779)/B(α,β)=.307`；bootstrap（重抽 7 个）90% CI [0.037, 0.65]。
- 连续 k：独立用 `P0^k` → .094/.029/.0089（k=2/3/4）；共享 latent（同一 β 先验）用 `B(α,β+779k)/B(α,β)` → **.237/.204/.183/.168**（k=2..5）。**建议用后者**（§0-21 的持久性）。
- 观测：12:55:40 同时 3 个 block1（slot3/slot6/copy）全 0；ns1 同时 3 个是 25/28/1；12:57 是 1。**"全 invalid 块"是常见事件，"valid 块"也不是稀有（2/7）。**

### 4.3 数字怎么用

- **「最后一次 stage B 全 invalid」≈ 0.3（0.04–0.65）/ 枪** → 和 ns1/ns2 一成一败的观测（50% 量级）相符。
- **「连续 k 块全 invalid」**：若状态独立 ≈0.31^k（k=2 ~9%，k=3 ~3%）；**若状态持续（更像，§0-21）≈0.20（k=2–4 都 ~0.18–0.24）**。→ 一旦"坏状态"来了，多半会连着好几块。
- **「两块（block0+block1）同时全 invalid」**：本窗 block0 6/6 已是 0 ⇒ 就 = block1 的概率；一般情形两者不是独立（face 独立、R 规则不同），别直接相乘。

---

## 5. 什么能改变它：逐条评估

| 候选 | 观测差异（ns1 vs ns2） | 有无到 w11 的路径？ | 判定 |
|---|---|---|---|
| **desc idx**（`cam+0xCC4`） | 1 vs 7 | 无。它只选 desc8（hdr、flag、recval）与 DFD；ns1/ns2 的 desc8 四字都 `[1,0,1,2]`；A4=0 → desc10 row0 也一样（arg10 仍 (0,1)） | **不是**（除非 idx 还改 hdr/S1 → 只改 s16 大小，不改 w11；未采 hdr，○） |
| **head** / **rs** / **curslot/nextslot** | 13 / 2 / 0,2 vs 0 / 5 / 3,4 | 无。ring 轮转/`head` 只是槽号；Punit[0] 由 snapshot 整块覆盖（无残值） | **不是**（head=0 只是 ns2 重启后的初值） |
| **Punit0 的 arr2 槽** | arr2[7] vs arr2[2]（Punit8: [1] vs [3]） | 无。8 个 P 缓冲每轮被 `memcpy(0x30D8)` 全量覆盖 | **不是**（是状态的结果/随机） |
| **时间**（uptime） | 窗 start 367 s vs 259 s（按 cntvct）；**两窗不同 boot（12:49:31 重启）** | 无静态路径；只是"开机后多久" | ○ 候选（弱）：两窗都 ~3 min preview 而结果相反；难归因 boot 时长 |
| **preview 时长** | 201 s vs 207 s（几乎相同；两窗均 preview→REC→preview） | — | **不是** |
| **eSM/SDM** | 两窗同：预览 46 → REC 42 | REC(eSM42)→SDM18 无 PD ⇒ 表冻结；**冻结之后不再变** | **不是因果**——但它是"**冻结**"的机制（按录即冻结） |
| **D0 / 焦点位置** | 读时 **13607=AC** vs **13542**；S30 1298 vs 142 | 间接：s16 与 (1024P̄−S1)/(A·d0·P_A8) 相关；D0 是焦点位置，会影响输入面 | **最像慢变量（◇）**；12:57 同 D0 却 nvalid=1 ⇒ 不是唯一因子；需同拍采样验证 |
| **W5C03 / DTO+A074 / 第二表** | 均 0 / 0 / 0 | M2 门关 | **不是**（两窗同） |
| **A4 / desc row** | 均 0 | A4=1 会把 row0→row1（recval0=4），**两块都变严** | 两窗同；未来可作"可控开关"但**不建议** |
| **recval/flags** | 均 `[1,0,1,2]` | R=2 来自 recval1；想改 R 没有合法写点（desc10 rodata） | 不是（两窗同） |
| **G3/w28/…阈值** | 两窗同（A1=0x41CDB5524 在机；G3=150；w28=32） | 改阈值→改 nb7c（G3 阈值降、如 150→100 → nb7c↑；w28 只进 w3 不进 validity）| 是"可改的量"，但**不是本两窗的差**；sb 是 G3=100 的窗，别拿来当同配置 |

**结论**：能解释 ns1(25) vs ns2(0) 的、有机制路径的只有"**那一段的 PD 数据面状态**"（焦点位置/场景/phase 配对），它是慢变量（≥10 min 持续）；**desc idx / head / 槽号 / Punit0 地址都不是因**。**唯一能操控的是"按录冻结哪张 T2"**：eSM46 预览时 PD 源源不断重写 block1；按录→eSM42→SDM18→无 PD→S16/T2 冻住整段 REC（ns1 435/437 拍 main 就是这么来的；ns2 那 360 拍（eSM42）没有 main）。

---

## 6. 「抓 valid 时刻」的流程

### 6.1 先更正时序（◆，读 `0x37DC50/0x37DCD0/0x37C400/−0x37AF10`）

```
cold PBLM 完成 0x37AF10
  └ memcpy(PD_CTX[slot]+8 ← DTO) → 0x379AE0 stage B（写 block0/1 的 s16/u32/bit）
     → 完成回调（0x3796F4 A / 0x37976C B）
        → 0x37DC50 snapshot: P_dst ← PD_CTX[slot]+8 (0x30D8 B: block0+block1+…)
                              P_dst+0xAC ← PD_CTX+8（AC，世代号）
        → Punit[8] = P_dst     （callback A 到此；等下一次 0x376940 开头 promote）
                               （callback B: 立刻 Punit[0]=Punit[8] → 直接 commit）
     → 0x376940 开头: Punit[0] = Punit[8]
     → 0x37DCD0 commit: 若 Punit[0]+0xAC == *0x1_0FA3B424 → dedup return（无 fill）
                          否则: dedup=AC; ROI←P+0x191C+5..8; anchor←ctx+0x38;
                                **0x37C400 fill(P → record R 的 T1/T2)**
                                **memcpy(R+0x61D0 ← P, 0x3498)**（committed copy）
                                R+4=P+0x6C; byte0[R]=1
     → 下一次 0x389390: S+0xC0 ← 0x37DE40(Punit[0]) ; scan 0x380560 读 R 的 T2 (+u32)
```

**⇒ 正确顺序是 `stage B → snapshot → (promote) → commit → fill → copy → scan`；题面里的 "fill→commit→snapshot" 应反转。**
`fill` 读的是 `P`（`Punit[0]`，snapshot 后的 block0/1 s16），写的是 record `R` 的 T1/T2（score）。`R+0x61D0` 的 copy 是 **commit 时** 才 `memcpy(R+0x61D0←P)`，**晚于 fill**、**同一次 commit 内**。

### 6.2 读哪一份、各是什么

| 读什么（PA/偏移） | 对应哪一份 | 何时被写 | 用在 |
|---|---|---|---|
| **`[Punit0]+0x192C`**（1558 B；`Punit0` = `0x4_15C21A70` 的 u64） | **最新 promote 的 snapshot P 的 block1 s16**（stage B 之后、commit 之前；下一份 fill 的输入） | snapshot `0x37DC50`；promote | **最快 poll**；nvalid>0 ⇒ 下一次 fill 会写 T2 |
| `PD_CTX[curslot]+0xC728`（`curslot`=`0x4_15C8706C`） | **最近一次 cold stage B** 写进当前槽的 block1 s16（正在写/刚写完） | 每次 cold `0x379AE0` 原地 | "**last stage B** 的真身"；但 curslot 会换、读时可能半更新 |
| `R+0x7AFC`（=`R+0x61D0+0x192C`；`R`=`[S+0xC0]`，`S+0xC0` PA=`0x4_15C89498`） | **committed copy** 的 block1 s16（= 上次成功 commit 的 P 副本 = fill 的输入） | commit 的 `memcpy(R+0x61D0←P)` | 与 T2 对账；scan 的 block 也在这里（block1 基=R+0x7AEC，s16=R+0x7AFC） |
| **`R+0x30C4 + 16·i`**（u16 score @ +0xC，i=0..778） | **T2 score 表**（fill 的产物） | fill（commit 内） | **scan 实际读的**；`n_le3c=#(score≤0x3C)`；**"按录会不会 main" 的最终必需条件** |
| `R+0x8114`（=`R+0x61D0+0x1F44`，779×u32） | committed copy 的 block1 u32 tier | stage B 写的（copy） | scan 第二门：**`u32≤1` 才可能 accept**（§0-10） |
| `R+0x6168..0x616B` | fill 的 ROI（=block1 头 +5..8） | commit | 必须是 `(0,0,41,19)`；若 0 → fill 0 行 |
| `R+0x61B8` / `+0x61C4` / `+0x61CC` | K / w0 / anchor | fill/commit | 用来复算 T2 score 对不对（K=150733、w0=34、anchor=13607 ns1 / 13542 ns2） |

- 读 **T2** 的代价：779×16 B = **12,464 B** = 7 次 `read_bytes`（每次 2048 B）≈ **180 ms**——是 1558 B 的 8 倍，期间可能被下一次 fill 撕。**触发不要用它，确认才用。**
- `pdstream` 上限 512 u32：1558 B（390 u32）一次 ok；**T2 要分 7 次**（除非把 pdstream cap 提到 3116 / 或新增只读工具）。
- `S+0xC0` 是 **缓存**（`0x389390`/`0x38A020` 每次重算）——**会滞后**：ns2 T0 时 `R_byte0=0`（槽被 push 尚未 commit / 刚被重置），`copy_AC=0x48e3 ≠ dedup=0x48dc`；`R` 的 `byte0`、`R+4` 与 copy_6C 要读。读 R 时先判 `byte0[R]==1`；否则以 PD_CTX[curslot] 为准。
- `copy_AC_match_slot` 这个 JSON 字段是**把值当地址比**（`copy_AC`=0x4869 vs `PD_CTX[k]+8` 地址）→ 永远 null，**无信息**，别当矛盾。

### 6.3 读速（◆ 实测）

- ns1 的 `ns1_t0_read.py`（约 65 次 read_bytes：u64/1B/4B/1558/3116/2048…）从 **12:31:07 → 12:31:08 = 1672 ms**；ns2 = **1661 ms**（tool-call job 时间戳 1797568267266→1797568268938 = 1672 ms，1797569740008→1797569741669 = 1661 ms）。**≈25.7 ms / 次 console roundtrip（含 Python 启动 ⇒ 单次纯读的上界）**。
- ⇒ **只读 `Punit0+0x192C`（1 次 1558 B）≈ 26 ms → ~38 次/s**；
  - 带指针校验（读 Punit0 → 1558 B → 复读 Punit0）3 次 ≈ **78 ms → ~13 次/s**；
  - **最省事：`pdmulti` 的 50 ms 间隔本身证明 32 字段×300 B/行只需 ~0.16 ms 输出 → 串口/看门狗余量足够**；可上机写个只读小工具（`pdstream` 改造）每 20–50 ms 采 1 次 `Punit[0]`+数 779 s16 → **20–50 Hz**。
- 对照：**冷 stage B 写入频率**：sb 窗 338 face-block / 10 s → **~17 cold/s ⇒ 每 ~60 ms 一次**（ns1/ns2 未知，同量级）；**snapshot/fill ~40–54/s**（mini5 60p 旧测）。⇒ 一个 78 ms 的 poll 循环 ≈ 1 个冷 job；**表 26 ms 内就可能变**（§0-20 的 slot0 28/4 就是实证）。所以：**指针前后各读一次、以稳定读到的那次为准；看 T2 确认。**

### 6.4 具体流程（可执行）

**准备**：控制台连着（2380），相机在 preview（eSM=46，`S+0x98` 0/2），未录；确认 `W5C03=0`；`S+0xC0`、`Punit0` 可读。

**Step 1 — poll（主机 Python，~13 Hz）**
```python
while True:
    P = u64(0x4_15C21A70)                      # Punit[0]
    if not P: continue
    b = read_bytes(P + 0x3_00000000 + 0x192C, 1558)   # 1 次 pdstream (390 u32)
    nv = sum(1 for x in u16s(b) if x != 0x7FFF)
    if u64(0x4_15C21A70) != P: continue       # 指针变了 → 作废
    if nv > 0: break                           # 命中；记 (t, P, nv)
```
- 记录每秒 nvalid 序列（用 host 时钟，与 D0/S30 一并）。
- **建议阈值**：`nv≥10`（好状态 25–28）；`nv=1` 时继续 poll（12:57 的 1 只有 1 个 w11≥2 格，过不了 u32≤1/zone 的概率高）。
- **不要**用 `s78` 做 preview 的信号：preview 时 s98=0/2，s78 恒 6（even if T2 valid）；`s78=1` 只在 REC（s98=3）才出现（ns1 main 435/437 拍都在 REC 内）。

**Step 2 — confirm（一次 ~6–8 次 read，≤250 ms）**
1. `R = u64(S+0xC0)`（PA 0x4_15C89498）；若 `R==0` 或 `byte0[R]==0` → 重来（R 缓存滞后/槽在变）；读 `R+0x6168..B` ROI == (0,0,41,19)。
2. 读 `R+0x30C4` 的 T2：`n_le3c=#(u16[+0xC]≤0x3C)`；同时读 `R+0x8114` 的 u32（779×u32，2 次）→ `n_u32le1=#(u32≤1)`（只看 n_le3c 那些 idx）。
3. **触发判据（全部）**：`nv≥10` ∧ `n_le3c≥1` ∧ `∃i: score_i≤0x3C ∧ u32_i≤1` ∧ ROI=(0,0,41,19)。（可选：这些 idx 是否落在 D45/D49 的 zone 矩形内——reconcile §0-11 说 ns1 选中 idx474 反而在矩形外，且其字节序/几何口径未定；**zone 只做参考**。）
4. **如果 P 有 nv>0 而 T2 的 n_le3c==0**：多半是 commit 还没发生 / 新 AC→fill 还没跑（<1 event cycle），**等 100–300 ms 再读 T2**，不要按录。
5. （可选）读 `curslot` 的 block1（`PD_CTX[curslot]+0xC728`）→ 看"**最后一次 stage B**"是不是 also valid（若是 → 不是被覆盖的旧值）。

**Step 3 — 让用户按录**
- 满足 Step2 3 的全部条件后：**立刻告诉用户按 REC**（不要等）。eSM 变 42 → PD 停 → **此刻的 T2 被冻结整个 REC**（ns1：435/437 拍 main；ns2：eSM42 的 360 拍里 s78=5 有 353 拍 / 6 有 7 拍 → 无 main）。
- **按录后 1–2 s 内**：再读一次 `R+0x30C4` 的 n_le3c + `R+0x8114` u32 hist + copy block1 nvalid（此时表冻结，可从容读 12,464 B）→ 记下"被冻结的表"（这一枪的因）。
- 若 REC 中 s78 从不为 1 → 看 u32/zone/|s16| 门（不是 block1 的问题）。

**时间判据汇总**
| 项 | 数值 | 来源 |
|---|---:|---|
| 一次 console roundtrip | ~26 ms | ns1/ns2 T0 1672/1661 ms ÷ 65 |
| 1× 1558 B poll | ~26 ms（~38 Hz 理论） | 同上 |
| 3 调用 poll（带指针校验） | ~78 ms（~13 Hz） | 26×3 |
| 读 T2 全表（7 次） | ~180 ms | 12464 B/2048→7 次 |
| 冷 stage B 写频率 | ~17/s → 60 ms/次 | sb 10 s 338 face-block |
| snapshot/fill | ~40–54/s | mini5 旧测（另一窗） |
| 好状态寿命 | ≥10 min（12:31→12:41 16/25 重合） | ◆ 观测 |
| 坏状态→1 | ≥90 s（12:55:40=0 → 12:57:07=1） | ◆ 观测 |
| 按录→冻结 | eSM 46→42 在 1 拍内（ns1 row 307→308） | pdmulti |

**⇒ 结论**：**poll 用 `Punit0+0x192C`（最快，1558 B 一次），触发用 `nv≥10`；确认用 `R+0x30C4` 的 n_le3c（>0）＋`R+0x8114` 的 u32≤1；确认后立即按录**。**读到的 `nv` 对应"最新 snapshot（下一份 fill 的输入）"；`R+0x30C4` 对应"上一次 fill 的产物（scan 正在看的）"**；`curslot PD_CTX` 才是"最后一次 stage B"。三者不要混。

---

## 7. 下一枪判据（预注册）

| 观测 | 判定 / 下一步 |
|---|---|
| block1 `nv=0` ∧ W5C03=0 ∧ DTO+A074=0 ∧ 真第二表全 0 ∧ block0=0 | **M1**：最后一次 cold 的 main eval 对 block1 全格 w11≤1（block1 全 invalid）；**不是 M2**（ns2 12:55 就是这个） |
| block1 `nv=0` 但 `curslot` 的 block1 nv>0 或 P 快照 nv>0 | 不是"最后一块全 invalid"而是**读错块/读到旧槽**（last-write-wins / 槽轮转）→ 看 `curslot`、`Punit0`、`Punit8`、`Punit0` vs `Punit8`、`R` |
| `curslot` block1 nv>0（像 ns1 12:31 的 28） | 最后 stage B 有效 → 不是 M1；看是否被下一次覆盖（T2 是否 0） |
| T2 `n_le3c>0` 但 s78 从不为 1 | **u32≤1 门 / zone / |s16| 门**（ns1：18/25 u32=1 过来 → main；sb：valid 的 0.3% 过 u32） |
| T2 `n_le3c=0` 而 copy block1 nv>0 | fill/ROI/commit：ROI 是否 (0,0,41,19)、`R+0x61D0` 的 copy 是否真=P、fill 有没有被 AC-dedup（`P+0xAC` vs `*0x1_0FA3B424`） |
| `sb` 类窗出现 nv=0 且 `u32` 全 3 | 同 M1；看 per-block Σw11/Δnb7c（per-block 探针） |
| block1 nv>0 ∧ `W5C03` bit0=1 ∧ 真第二表有 1 | M2 参与（只 block0）→ 需 `SP_INV` 计数 |
| 同一 T0 的 s16 与 u32 不一致（如 ns1 slot0 28 vs 4） | **读中表在变** → 以"稳定读到的配对"为准；别把单次读数当整块 |

**最小直读包（只读，2 s 内）**：`Punit0`(8B)→`P+0x192C`(1558)→`curslot`→`PD_CTX[curslot]+0xC728`(1558) & `+0xCD40`(3116)；`S+0xC0`→`R`→`byte0`、`R+0x6168` ROI、`R+0x30C4` T2(n_le3c)、`R+0x8114` u32(2 次)、`R+0x7AFC` copy s16；`D45/D49`；block0 真第二表 `PD_CTX[curslot]+0xC40B`（或 `P+0x160F`）。**「同拍 D0/S30」要记**（§5 的慢变量候选）。

**若装探针**（quant §5 那套仍有效；追加）：
- `0x37A3FC` 的 per-block：`sb_valid` 增量 → `sb_zblk`（0-valid 块数）→ `sb_tailz`（末尾连续 0-valid）；**按 face 分桶**（face0 通常 0；face1 才是判据）。
- `0x37A7AC` 的 w11 **按 face** 的直方图（face1 的 w11≥2 计数直接对 valid；face0 的 w11≥1）。
- `0x37AB80` / `0x37A7EC` valid/invalid 写计数（按 face）；`0x37C400` fill、`0x37C97C` fill_valid；`0x37AF4C` status(cold/hot) hist；`0x37AE10` SP_INV（M2）；`0x714B7C` nb7c 与 per-block Δnb7c（看是否"nb7c 少"vs"配对差"）。
- 目标：把 `sb_zblk` 的**直方图**（0/1/2/…）拿到 → P0 从模型变读数。**目前所有 P0 都是 ◇ 模型（§4）。**

---

## 8. 更正 / 边界（○）

1. **◆ 更正 h3_mechanism §2.1 的"50 ms Δnb7c 过散 20–25× ⇒ job 级 dispersion≈21"**：这是**采样别名**。`pdmulti_60p_a1rt.txt` 的 50 ms Δnb7c 有强周期 2：lag1 自相关 **−0.924**、lag2 **+0.956**（preview-A）；A 段 50 ms 差分 `[323,155,323,149,301,161,…]` 明显高低交替。**按 100 ms（同一 job 的整桶）看：preview-A mean 494.8、sd 30.3、var/mean=1.86、min 443；preview-B mean 332.5、sd 42.9、var/mean=5.53、min 39（<100 的 100 ms 桶：2/1478，且都在 REC 刚结束的过渡段）**；200 ms：A var/mean 2.48、B 10.0。⇒ **"块级 nb7c 供给极度异质"没有依据**（100 ms 尺度只有轻度过散，多数时候很稳）。**block1 valid 的 0↔28 变化不能归因于 nb7c 总量波动**（要归因于"配对/落点"或块级 latent，§4）。
2. **◆ 更正：`second_tbl_155F_nz=779`（ns1/ns2 JSON）是读错偏移**：`ns1_t0_read.py` 的 `read_block` 读的是 `PD_CTX+0x155F`，而 block0 第二表在 `PD_CTX+0xAEAC+0x155F=PD_CTX+0xC40B`（copy 里 `+0x160F`）。**真表：copy+0x160F 全 0、copy+0x2E7B（block1）全 0（ns1/ns2 都是）** → M2 没写过。**该 JSON 字段不能用。**
3. **◆ `copy_AC_match_slot=null` 无意义**：脚本拿 `copy[0xAC]`（AC 值 0x4869）去比 `PD_CTX[k]+8`（地址）——永远不等。别用它推"H2f"。
4. **◆ sb 窗（85mm、G3=100、v95sb）≠ ns1/ns2 窗**：w11 的 absolute 边际、`valid/nb7c` 只能作**形状**参考；不要把 sb 的 59.7 valid/块 当 ns1/ns2 的期望（ns1 25–28、ns2 0）。跨窗比"valid/nb7c"也有 G3 差异（sb 是 g3thr100）。
5. **○**：ns1/ns2 的 **nb7c / w11 / cold-hot / sbblk / fill 计数全没有**（没装 v95cg/v95sb；32 列 pdmulti 里无）；所以"ns2 的 nb7c 多少"**答不了**（§3.3 给了参照区间与两种自洽故事）；P0 只能给 10⁻¹ 量级。
6. **○**：ns2 T2/T1 的全表读（lead 12:56）未落 raw；`R_byte0=0` 的时点（ns2 T0）可能是 push 后 commit 前的瞬间 → "R 的 copy=0" 不如 `PD_CTX[3]/[6]` 两个 0 硬；结论（block1 真 0）两者一致。
7. **○**：12:57 的 nvalid=1 是 lead 在 12:57:07 的现场读数（`Punit0 0x10fe12e58 block1 nvalid 1`，无 json/raw 落盘）；本报告把它当观测引用。
8. **○**：`u32` 是**后置的 accept 门**（`0x380708 cmp w0,#1; b.hi`），不是 w11；u32 三档的语义 = `w6`（被选 phase 的 plane1 最大值）分档：`u32=0` iff w6>0xC7(199)；`u32=1` iff 0xA0..0xC7；`u32=2` iff ≤0x9F。**ns1 25 的 u32=1(18)/2(7)，sb valid 的 u32=2(99.7%) → 两窗的 w6 分布不同**（为什么？大概率与 s16 尺度/镜头有关 ○）。
9. **边界**：所有概率都是 ◇ 模型/小样本；**没有 per-block valid 直方图**（`sb_zblk` 未装）→ 不能从 pooled 边际识别 block 级方差（quant §1.3 的界 `[0, 42943]` 仍成立）。**要有"每块 valid 分布"，只有下一枪的 per-block 计数**。
10. 本文件只写 `work/round11/offline_block1_invalid_mech_20261218.md`；未改其它任何文件；未连相机。

---

## 9. 复算清单（`.venv-mac/bin/python`）

```python
# 判据（capstone 直读）：0x37a7ac..37a7d4 + 0x37aba0..37abac；R 来源 0x379c80/ce0/ce4/d44、0x714864..870
#   w11==1: R==0 → 0x37a7c8(还需 w3!=0)；R!=0 → 0x37a7d4 invalid
#   R=recval0(block+0xADE4)/recval1(block+0xADEC) 低 8 位；desc10 row0=(0,0,2,0,1)；desc8 idx1/7=[1,0,1,2]
# ns1 copy: b1 nvalid=25; u32 {1:18,2:7,3:754}; s16 mean 182 med 135 sd 934 [-1972..1850]
#   bbox rows 5..17 cols 14..19 (78 cells); 8-adj unordered=43 vs rand 2.88±1.64 (z 24.4)
#   copy25 ∩ T2_22 = 16 ; T2_22: 22 valid ; 12:33 T2=25 valid
# ns2 copy: b1 nvalid=0; u32 {3:779}; block0 nvalid 0
# block1 nvalid 观测: [25(copy),28(slot0),1(slot6)] / [0,0,0] / 1(12:57)
# sb: w11 [203470,43011,13211,2578,452]; sum=262722; P>=2=.06183; var=.390332; var_bin=.278012; ICC=.1347
#   sum_w11=78975; w11>=2 sum w11=35964; c3(w11==1,R!=0)=39073; n0_1=3938; 2.214 phases/valid
#   valid/nb7c=20179/78975=.2555; block1-only=16241/78975=.2056; u32 [27,34,20118], u32<=1=61(0.30%)
#   BB-cell: k=6.424; N=150 -> E=27.1, P0=1.06e-12; N=234 -> E=46.4, P0=1.74e-21
# observed 7 reads [25,28,1,0,0,0,1]: p=.010086, Var=163.14, rho=.02568 -> alpha=.38275,beta=37.57,
#   P0=.307 ; bootstrap 90% CI [.037,.651]; shared-latent k2/k3/k4 = .237/.204/.183; indep = .094/.029/.0089
# read speed: T0 1672 ms / ~65 read_bytes = 25.7 ms; 1558B=1 call; T2 12464B=7 calls~180ms
a1rt 100ms dn: A mean 494.8 sd 30.3 var/mean 1.86; B mean 332.5 sd 42.9 var/mean 5.53
a1rt 50ms lag1=-.924 lag2=.956 (preview A)  -> period-2 alias, not dispersion
```

**一句话**：**block1 invalid ⇔ w11≤1（R=recval1=2 无豁免；block0 R=0 在 w11==1 有豁免）；ns1 的 25 是一片空间成簇（43 邻接 vs 2.9 随机）、多数恰好 w11=2、18/25 过 u32≤1 门的 valid 岛（≥50 nb7c，BB 反解 ~135）；ns2 的 0 是 M1（W5C03/A074/第二表全 0 → 非 M2）；P(block1 全 invalid) 工作值 ≈0.3（10⁻¹，不是 10⁻²⁷；状态分钟级持续、连续 2–4 块全 invalid ≈0.2）；desc idx/head/槽/Punit0 地址都不是因，唯一能做的是"按录冻结"：以 `Punit0+0x192C`（1558 B/26 ms，~13–38 Hz）poll nvalid，nv≥10 后用 `R+0x30C4` T2 `n_le3c>0` + `u32≤1` 确认，立刻按录。**
