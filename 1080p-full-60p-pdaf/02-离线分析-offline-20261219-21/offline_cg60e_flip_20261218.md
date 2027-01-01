# round11 · offline：cg60e「accept 5460 → 0」翻转的天然实验

> 2026-12-18 10:30–10:55｜子代理 `cg60e-flip`｜**全程只读离线**：未连相机、未跑 stage/apply、未写 NAND/EEPROM/DRAM；**只新建本文件**，未改其它任何文件；临时脚本只在 `/tmp`。
> 数据：`work/round11/{cg60e_console_h0.json,h0.raw,cg60e_console_h1.json,cg60e_rec_only_h1.json,cg60e_rec_only2_h1.json,pdmulti_60p_cg60e.txt}`、`~/.dsh/sessions/…/session-99ed6388-…/session.v4.jsonl.zstd`（12-17 22:19–22:41 转录）。静态：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`；capstone 5.0.7）。
> 地址口径：**file** = 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、环基 `R0=0x1_0FD61E18`（16 槽 × `0x96B8`）、`R=[S+0xC0]`、`Punit=0x1_15C21A70`、`head=0x1_15C8898C`、dedup=`*0x1_0FA3B424`。
> 证据级：**◆** 逐指令 / JSON 直读 / 纯算术 / 转录原文｜**◇** 控制流 + 读数自洽的强推断｜**○** 缺 live 值、未证。
> 与既有报告的关系：`offline_record_table_20261217`、`offline_gate0_recording_20261217`、`offline_slot_switch_20261218`、`offline_accept_diff_20261218`、`offline_stageb_invalid_20261218`、`offline_slot_snapshot_h2f_20261218` 的结论一致，不再复述其逐表；**本文只新增**：两窗之间的转录时间线（§1）、w27p=0 的「窗内/窗外」拆账（§1.3）、四机制的逐条判（§3）、以及「cg60e vs a1rt 证据层级」的对照（§4）。09:36 的 `offline_h3_mechanism_20261218` §4 已给出 cg60e 的 H3 归因；本文把它与「零操作时间线」和「a1rt 直读」合到一张判据里。

---

## 0. 一页纸（◆/◇/○，先看这 20 条）

### A. 两窗之间发生了什么（§1）

1. **◆ 什么写操作都没有**：没有 reboot、没有重装 probe、没有改任何补丁/配置/菜单、没有 AF 区切换；用户自述「跟之前一样的啥都没动」。同 boot：uptime 287 s @22:25:52、1025.13 s @22:38:10 ⇒ **boot ≈ 22:21:05**（两次自洽）。22:36:38→:47 与 22:39:03→:12 两次只对洞 `0x41A017800`（512 B）`pdwrite … sync` 清零 → sleep 8 s → 读；22:38:10 只有一次**只读**（state=0 s78=6 s98=2 D0=9822 sB0=9822 s74=0xFF800000 s38=9182 A4=0 B4=1 BF=21）。
2. **◆ 唯一变化 = 「停录 → 回到 preview → 再开录」**：22:37:27 助教「可以停了」；22:37:56 用户「跟之前一样的啥都没动」；22:38:10 读到 idle（s78=6/s98=2/state0）；22:38:34 助教请再录；22:39:00 用户「录了」；22:39:03 清洞。
3. **◆ 时间账**：#1 读（22:36:47）→ #2 清洞（22:39:03）= **136 s**。其中停录后 preview 约 45–90 s（22:37:2x–22:38:5x），另加 #2 开始后到清洞前的 ≤8 s 录制。22:33:02（console h1）→22:36:38（#1 清洞）之间 = **216 s 纯 preview、无录制、无用户动作**——这是同一 boot 里 0→13 的反向翻转（§2.3），是「表会被 preview 重填」的直证。
4. **◆「w27p=0 ⇒ 没有新 stage B」只在 8 s 录窗内成立，不能外推到两窗之间**：w27p 站是洞清零后的计数（`h0_present=false`），窗口外（preview）没有探针。cg60e 混合窗自己就证明 preview 段有 gate：85.35 s preview 内 `w27p=17,162,477`、`g3p=39`、`v6e=nb7c=26`；而 24.55 s 录制段 `w27p=0`。**所以「锁住 record 表」的是录窗内无 PD（eSM42→SDM18），不是整个 22:36→22:39 都没有 PD。**
5. **◇ 因此「若 stage B 没跑，s16 没变 → fill 应同样有效 → accept 不该变 0」这个矛盾消解在「窗内 vs 窗外」**：表在 8 s 录窗里冻结（#1 的 13/Y1 在 420 拍恒定就是冻结的读数），但在窗外的 preview 里被新的 snapshot→commit→fill 重写过。#1、#2 只是同一个「preview 产的 record 表」在两次录窗里的两个快照。

### B. 两窗差账（§2）

6. **◆ 变的只有 record 的 score**：`accept 5460=13×420 → 0`；`skip_score 76,020=181×420 → 81,674=194×421`；`scan/Y1=194` 两窗相同；`pick/Y1=4` 相同；GATE 7 站全 0 相同；`s98=3`、`sb8=1`、`s8c=6(S+8C=5)`、`s4c=0`、`sa4=0` 相同。`state 0→8`、`s78 0→5`、`pick_nn 420→0`、`s16_n 420→0`、`call_n 420→0` 全是「100% skip_score → 0x380560 全 NULL → 0x381904 code5」的**果**。
7. **◆ 由 6**：按 `0x3806EC ldrh w2,[x1,#0x14]; cmp #0x3C; b.hi skip`（对 `record+0xC` = fill 写的 score，0..60）与 fill 的初值 0x00FF（`0x37C444 str w1,[x0,#8]`，w1=0x00FF00FF）——**#1 的 194 个扫描中心里有 13 个被 fill 写过；#2 一个都没有**。这不是 u32 门（skip_u32=0）、不是 pick/A1（根本走不到）、不是 D0/state（果）。

### C. record 全 0x00FF 的机制（§3；只有两个写者）

8. **◆ 写者只剩两条**：`0x37D310`（AF ctx init）与 `0x37C400`（fill，唯一 caller `0x37DDC0`←commit `0x37DCD0`←`0x377C18`）。fill 每次先 reset 两表 779×2 的 `+4/+8=0xFF800000`、`+0xC/+0xE=0x00FF`（`0x37C440–0x37C470`），再只对 ROI 且 `s16≠0x7FFF` 的格写 base/score（`0x37CA04 ldrsh; 0x37CA08 cmp w16=0x7fff; 0x37CA0C b.ne` 才写；写出的 score 被 clamp 0..60）。⇒ **record 全 0x00FF ⇔ 最近一次 fill 的 ROI 内 s16 全 0x7FFF（或 ROI 空）**。
9. **(a)「同槽/新槽的新一次 fill，s16 全 invalid」＝◇先验最高**。需要三个环节：① 新 AC → commit 过 dedup（`0x37DCE0–E8` 比 `P+0xAC` vs `*0x1_0FA3B424`）→ `0x37C400`；② fill 读的 snapshot `P+0xC0`/`P+0x192C` 的 ROI 内 s16 全 0x7FFF；③ byte0=1（`0x37DDF8`）。**s16 全 0x7FFF 的来源**：stage B 主判 `0x37A7EC` 的 invalid 写（`w11==0`：4 个 phase 的 plane0 全 0x7FFF）或 M2 特殊支 `0x37AE10`（需 `W+0x5C03 bit0=1`；13:37 live 为 0、cg60e 未采）。**数据支持**：cg60e preview 是「w16 塌缩」极端窗——`w27p 17.16M→g3p 39→v6e=nb7c 26`（85.35 s），`g3p/w27p=2.27e-6`（正常 3–8%），`0.30 nb7c/s` ⇒ 按 w27p/nelem 反推 ~6–10k 个 job，平均每 job 0.003–0.004 个 nb7c ⇒ **该 preview 里「单 job 的块全 invalid」是常态**。所以「刚被写进 13 个 valid 的表，很快被下一次 all-invalid 的 fill 覆盖」正是这个窗的默认行为。
10. **(b)「`S+0xC0` 换到另一个已 commit 且全 invalid 的槽」＝◇可行、不能与 (a) 分**。`0x37DE40` 从 `head` 递减回扫 16 槽，比 `u32[slot+4]==P+0x6C`，**首匹配 byte0==0 即返回 0、不继续找老槽**（`0x37DEA8 ldrb; 0x37DEAC cmp 0; 0x37DEB0 csel x0,x0,xzr,ne`）。#2 `scan=194×421>0` ⇒ 每 Y1 的 `R=[S+0xC0]≠0` 且 **byte0[R]=1**（`0x3820DC cbz x8`、`0x3820E0 ldrb/cbz` 对 R=0 或 byte0=0 会跳过 0x380FB0，scan 就=0）。⇒ 换也只能换到「已提交」的槽；其全 0xFF 仍来自更早一次 all-invalid 的 fill。key 是帧键（`cam+0xCC0`，`≈AC+const`），key 漂移时 `0x37DE40` 会命中老槽（`h3_shadow_60p` 的 60p 旧例：命中距 head 2 推的槽、byte0=0）→ **换槽在结构上并非臆想**。但 (a)/(b) 都需要「一次 all-invalid 的 fill」；要 `S+0xC0`/head/key 直读才分得开。
11. **(c)「`0x37D310` 全表 re-init」＝◆ 不能单独解释，排除**。它把 16 槽 `byte0=0、key=-1、score=0xFF`（`0x37D340/344/348`、`0x37D3C8–D8`），并 zero arr2/P_cur。若它跑过而之后没 commit：`0x37DE40` 因 byte0 全 0 返回 0 → S+0xC0=0 → 0x381D90 跳过 0x380FB0 → **scan 应=0**，而实测 194×421。若之后又 push+commit，则那一次 commit 本身就是 fill（归入 (a)/(b)）；且 init 后 P/arr2 清零 → 零 s16=0（`0≠0x7FFF`）会被当 valid（`w11=4`）→ 反而 accept↑，不是全 0xFF。触发链：`0x37D310←0x357B80∈0x357A10←0x4ACDC8∈0x4ACDB0←0x955EC8∈0x955E60`（函数指针表 `0x76BBD0` 的入口，AF/PD 任务 main，进 `0x955F20` 收消息死循环之前的一次性 init 块）——不是帧/事件循环。无 reboot、无用户操作 ⇒ 先验极低。
12. **(d) 唯一不能排除的「非 record」假说：扫描中心矩形变了（○）**。现有 v95cg 只给 `scan/Y1=194`，没采 `D45/D49`。`194 = 2×(C0+C1) ⇒ C0+C1=97`；已知 pair `(20,9,5,4)+(17,7,11,7)` 的格数 20+77=97 ⇒ 2×97=194（该 pair 在 s16scale 的 s78=5 段、w28 成功窗都实测过）。#2 是 state8/s78=5，而 s16scale 已证「s78=5 先发生、state 扫掠/窄窗是后反应」——方向上 zone 变化是 accept=0 的**果**；但 #1 和 #2 是否同 zone、record 的 779 格是否真的 13→0，**都没有直读**。→ 这是下一枪 P0（§5）。
13. **○ 结论边界**：「#2 record 全 0x00FF」目前是**推论**（skip_score=100% + 假定 zone 未变），不是直读。能确定的是：「#2 的 194 个扫描中心里 score≤0x3C 的格 = 0（#1 是 13）」。要钉死 record 全 0xFF，必须直读 `R+0x14+16·idx`（表1）/`R+0x30C4+16·idx`（表2）的 779×u16 直方图 + `S+0xC0` slot。

### D. 与 a1rt 的关系（§4）

14. **◆ a1rt 的「s16 全 0x7FFF」是另一层、另一时的直读，cg60e 不推翻它**。a1rt 在 07:39:13 读 `S+0xC0=0x1_0FD878F8`（record 槽 4）、`T1/T2=[('0x00ff',779)]`；07:39:40–41 读 `PD_CTX[6]` block0：`s16 valid 0`（779×0x7FFF）、`u32 hist [(3,779)]`。这是**block 表本身**的直读，不是从 accept=0 推的。cg60e 连 s16 都没读，既不能证实也不能否定它。
15. **◆ 但 a1rt 的读发生在录后 74 s preview-B 之后**（W3 行 721–2199，Δnb7c +245,765）→ 它证明的是「**读时**的 block0 = 全 0x7FFF」，**不能直接说「录前最后一次 fill 的 s16 就是它」**（H2f：fill 读的是 snapshot 副本 `R+0x61D0`，不是 `PD_CTX[6]` 原位；源槽不一定是 6）。a1rt 的 block1 / `R+0x61D0` copy / flags / ROI 都没读。
16. **◆ 两者的证据层级不同**：cg60e = 「record 层 skip_score 100%（推断 record 全 0xFF）」；a1rt = 「record 层（T1/T2 全 0x00FF 直读）+ block0 s16/u32 直读」。**「record 全 0xFF 但 s16 还是 valid」是 cg60e 不能排除的情形**（换槽/zone/ROI 空/H2f 都能造成），但它**不能套到 a1rt**：a1rt 读了 block0 本身 = 全 0x7FFF。反过来，a1rt 的「0 valid 是数据决定的」仍不成立。
17. **◇ a1rt 的 H3 归因不能从 cg60e 外推**：cg60e 的 M1 便宜，是因为它的 preview 是 G3 贫瘠（26 nb7c/85 s）；a1rt 的 preview 很丰（nb7c=623,556；w27p 21.94M；g3p 734,648），`nb7c/w27p`=2.84e−2（2.84%）vs cg60e 1.51e−6，**高 ≈1.9×10^4 倍**（⚠ `offline_h3_mechanism` 的「2.84e−5 / ~19×」是笔误；按 623,556/21,943,800 应为 2.84e−2 / 18,757×）⇒ 「整块全 invalid 是常态」不适用于 a1rt；H1（stage B 没跑）/H2（块/face 错）/H3（最后一块恰好全 invalid）仍要下一枪直接数。
18. **◆ cg60e 反而强化了 a1rt 的模型**：录窗内 gate 冻结、accept 由 pre-REC 表决定；record 表是 preview 阶段 stage B→snapshot→fill 的产物，同一 boot 内 0⇄13 可以来回翻。a1rt「accept=0 从第一个 Y1 起」与「录前那张 record 已是全 0x00FF」同型；它的「s16 全 0x7FFF」结论来自 07:39 直读、与 cg60e 无关，**仍然成立（读时意义）**。

### E. 下一枪（§5，最小即判定）

19. **◆ 最小（0 新探针、不改行为）**：复跑 8 s rec-only 协议；**停录后立刻（<1 s）与 ~60–90 s 后各直读一次**：`S+0xC0`→slot、`head`、`R+4` key、`R+0x14`/`R+0x30C4` 的 `n_le3c/n_00ff`、`R+0x61D0+0xC0/+0x192C` 的 s16 `n_valid`、ROI `R+0x6168..6B`、`Punit[0]`/`Punit[0]+0xAC` vs dedup。**判**：`n_le3c 13→0 ∧ slot 同 ∧ s16(copy) n_valid=0` ⇒ **(a)**；`n_le3c 13→0 ∧ slot 变` ⇒ **(b)**；`n_le3c 仍 13 而 accept=0` ⇒ **(d) zone/中心**；`fill/init 计数>0` 配合分 (a)/(c)。
20. **◆ 探针包（v95cg2，8 s 录窗）**：既然录窗 gate 恒 0，可砍掉 7 个 gate 站（252 B）换：`0x37C400`(FILL)、`0x37D310`(INIT)、`0x37DCD0`(CIN/DEDUP/NOFIND)、`0x37D5C0`(PUSH)/`head`、`S+0xC0` slot 直方图；并在 Y1 拍记 `scan` 三桶（已有）+ `D45/D49/D56/D58`。预注册判据：`fill>0 ∧ 末次 s16v=0` → (a)；`fill=0 ∧ slot 变` → (b)；`init>0` → (c) 介入；`n_le3c>0`（Y1 直读）→ (d)。

---

## 1. 两窗之间到底发生了什么（转录时间线）

时间戳取自 `session-99ed6388…/session.v4.jsonl`（`time` 字段，CST；同目录 `cg60e_*.json` 的 mtime 与之吻合：h0 22:30、h1 22:33、rec_only 22:36、rec_only2 22:39）。「助」= 主会话 assistant，用户消息为原文。

### 1.1 逐秒时间线（12-17，同一 boot）

| 时间 | 事件 | 证据 |
|---|---|---|
| ~22:21:05 | 相机 boot（本段所有窗同 boot） | uptime 287 s @22:25:52、1025.13 s @22:38:10 → 22:21:05（两次自洽） |
| 22:21:26–22:28:5x | 新 boot 后：deploy conloop v3、推 pdwrite/pdstream/pdmulti；22:22:38 stage **S6（G3=150）+ v6 P1（x4[0x0C]=4）**；22:22:52、22:26:08 两轮 110 s 采样（v6open3/v6open4，无有效结果） | 转录 7181–7300 |
| 22:30:44 | `console_stage.py stage-cg` 装 **v95cg**（cave 872 B + A/B/C 三批 hook 写入 OK） | 转录 7347–7351 |
| 22:30:48 | 清洞 `0x41A017800` 并取 h0（2 个非零字节：`0x100=0xc33`） | 7355–7365 |
| 22:31:06–22:32:56 | `pdmulti` 110 s（50 ms×2200）采样（`/tmp/samp_cg60e.txt`） | 7369–7390 |
| ~22:31:33–22:31:58 | 用户录 60p（eSM42 段 541–1031 = 24.55 s；`s78=5:482/6:11`、`state8:460/0:17/4:14`） | `pdmulti_60p_cg60e.txt` |
| 22:32:0x–22:33:02 | 停录、收 sample、读 512 B 洞 → `cg60e_console_h1.raw`、decode → `cg60e_console_h1.json` | 7391–7401 |
| **22:33:02** | **console h1：accept=0、skip_score=100%、s16_n=0、s78=5、state=8、Y1=1283、e390=1476、w27p Δ=17,162,477（绝对 17,165,600，h0=3,123）、g3p=39、v6e=nb7c=26** | JSON |
| 22:33–22:35:41 | 离线讨论；22:35:41 用户「可以」 | 转录 |
| 22:35:51 | 助：「**请现在：开始录 60p … 录上之后先别停 → 回我一声『录了』**。我立刻清零洞 → 等 8 秒 → 读 → 再叫你停。」 | 转录 |
| 22:36:35 | 用户「**录了**」 | 转录 |
| **22:36:38→:47** | 清洞 `pdwrite 0x41A017800 00*512 sync` → `sleep(8)` → 读 512 B → `cg60e_rec_only_h1.raw`（read 时 `nz 37`、dt 8.0） | 7445–7448 |
| 22:36:50 | decode → **`cg60e_rec_only_h1.json`（#1）**：accept 5460、skip 76020、state0×420、s78=0×420、pick_nn 420、s16 420、call 420、commit 0、GATE 0 | 7452–7455 |
| 22:37:07 | 对 `pdmulti_60p_cg60e.txt` 的录制起点做对照（rec start 27.11 s / end 51.83 s） | 7459–7462 |
| 22:37:27 | 助：「**可以停了。**」 | 转录 |
| 22:37:56 | 用户：「**跟之前一样的啥都没动**」 | 转录 |
| 22:38:10 | **只读** console：`state=0 s78=6 s98=2 D0=9822 sB0=9822 s74=0xFF800000 s38=9182 A4=0 B4=1 BF=21`；`uptime 1025.13 982.01` → 已停录、preview 空闲 | 7474–7477 |
| 22:38:34 | 助：「**请立刻再录一次**（同样什么都不动）…」 | 转录 |
| 22:39:00 | 用户「**录了**」 | 转录 |
| **22:39:03→:12** | 清洞 → sleep 8 → 读 → `cg60e_rec_only2_h1.raw`（`nz 27`、dt 8.0）→ decode **#2** | 7496–7499 |
| 22:39:12 | 读回 `cg60e_rec_only2_h1.json`：accept 0、skip 81674、state8×421、s78=5×421、pick_nn 0、s16 0、call 0、GATE 0 | 7499 |
| 22:39:41 | 助：报两窗对比；「可以先停录了」 | 转录 |
| 22:40:19 | 用户：「先离线分析吧，把可疑点全部离线分析」 | 转录 |

### 1.2 排除清单：**没有**发生的事（◆）

| 候选事件 | 判定 | 依据 |
|---|---|---|
| 重启 / 断电 / 拔电池 | **无** | uptime 287 s@22:25:52 → 1025.13 s@22:38:10，线性一致（差 738 s / 742 s 墙钟）；boot≈22:21:05 |
| 重装 probe / 改补丁 / 改 S6+G3 / 改 v6 / 改 w28 / 改 AF 区 / 改菜单 | **无** | 22:30:44 只装过一次 `stage-cg`；之后 22:36–22:39 的 bash 只有：清洞+读（×2）、解 JSON、只读 console 读、只读文件。补丁/配置自 22:21–22:25 起未动 |
| 服务模式 / 0x48 读 / 2300 等 | **无** | 全程 04da:2380 root shell（console），无服务模式转换 |
| 用户操作（录制以外） | **无** | 用户原话「跟之前一样的啥都没动」；助手只要求 录→停→再录 |
| 清洞以外的内存写 | **无** | 两次 `pdwrite` 的地址都是 `0x41A017800`、值全 0、len 512；`22:38:10` 是纯读 |
| **停录→preview→再录** | **有（唯一变化）** | 22:37:27 叫停 → 22:38:10 读到 idle → 22:38:34 请录 → 22:39:00「录了」 |

### 1.3 时间账：w27p=0 的「窗内 / 窗外」拆开（◆/◇）

```
22:33:02 ──[216 s：纯 preview、无录制、无用户动作]── 22:36:38 ──[#1 8 s 录窗]── 22:36:47
        (accept=0, s78=5)                              (accept=13×420, s78=0)
22:36:47 ──(停录后 preview 约 45–90 s)── 22:38:55 前后 ──[#2 8 s 录窗]── 22:39:12
                                                    (accept=0, s78=5, state8)
```

- 混合窗给的速率：preview（eSM46 85.35 s）`w27p=17,162,477`（≈201,084/s）；录制 24.55 s 段 `w27p=0`。⇒ 136 s 的窗外段若全是 preview，按同速率约 **17–27M w27p**（几万 job 当量）。**窗外 preview 有 PBLM 活动，窗外有 stage B 的原料；窗内没有。**
- 反向翻转（§2.3）：22:33:02 到 22:36:38 的 216 s **纯 preview** 里，表从 accept=0 变成 accept=13 ⇒ **不需要录制、不需要用户动作，preview 的 stage B→snapshot→fill 就能把 record 从全空写成 13 个 valid**。
- 所以「#1 的 13 = 22:33→22:36 那段 preview 的最后一次成功 fill」「#2 的 0 = 22:36:47→22:39 那段 preview 的某次 all-invalid fill」是同一条机制的两个方向，不是两个机制。

> ⚠ 不要用「#1 前 preview 长 216 s、#2 前 preview 只有 ~45–90 s」推「preview 越长越容易 main」：这里答案相反（长 preview 后 #1 是 main，短 preview 后 #2 是空）。record 表 = **最后一次** fill 的内容；preview 越长，最后一次是 valid 的概率并不单调（每次新 snapshot 都重填）。

---

## 2. 两窗的差账

### 2.1 读数表（◆，直接来自三个 JSON）

| 字段 | #1 `cg60e_rec_only_h1`（22:36:38→:47） | #2 `cg60e_rec_only2_h1`（22:39:03→:12） | 每 Y1 / 备注 |
|---|---:|---:|---|
| `y1_n` | 420 | 421 | 8 s×52.5/s |
| `e390_n` | 480 | 481 | 8 s×60/s |
| `scan_total` | 81,480 | 81,674 | **194 / Y1**（同） |
| `skip_score` | 76,020（93.3%） | 81,674（100%） | **181 → 194 / Y1** |
| `skip_u32` | 0 | 0 | 0 |
| **`accept`** | **5,460（6.7%）** | **0** | **13 → 0 / Y1** |
| `pick_nn` / `pick_null` | 420 / 1,260 | 0 / 1,684 | 4 次/Y1 相同 |
| `n1a8_nn` / `n1a8_null` | 420 / 1,260 | 0 / 1,684 | 同上 |
| `code5` | 1,260 | 1,684 | |
| `s16_n`（0x381160 调用数，**不是 s16 值**） | 420 | 0 | |
| `call_n`（0x389BE0） | 420 | 0 | |
| `commit_n`（0x383B40，AF drive cmd9） | 0 | 0 | 不是 0x37DCD0 commit |
| `s78` | 0:420（main） | 5:421（code5） | 果 |
| `state` | 0:420 | 8:421 | 果 |
| `s98` | 3:420 | 3:421 | 同 |
| `sb8` / `s8c` / `s4c` / `sa4` | 1 / 6(S+8C=5) / 0 / 0 | 1 / 6 / 0 / 0 | 同 |
| `w27p g3p vap vcp v6e patb nb7c` | **全 0** | **全 0** | 录窗内 gate 没动 |
| `h0_present` | false | false | 洞是录中清零的纯 8 s 窗 |
| `raw_sha256` 前 16 | ccf25e0fb1f238e9 | 5cc8c2a3c5cf3774 | |

- 算术闭合：`skip_score + skip_u32 + accept = scan`：76020+0+5460=81480；81674+0+0=81674。✓
- `pick_nn + pick_null = 4×Y1`：420+1260=1680=4×420；0+1684=1684=4×421。✓
- **差异只有一个自由度**：每 Y1 的 194 个中心里 `record+0xC ≤ 0x3C` 的格数 13→0。其余（scan 数、pick 数、s98、sb8、s8c、s4c、sa4、GATE）逐项相同。

### 2.2 由差值得到的三条硬结论

1. **◆ `#1` 的 13/Y1 在 420 拍里完全恒定 ⇒ 8 s 内 record 表没变过** ⇒ 与 w27p=0（录窗内无 PD、无新 snapshot）自洽；表是录前就位的。若中途有 refill，计数不会恰好 420×13。
2. **◆ `#2` 的 accept=0 从窗口第一拍起就是 0**（state8 全 421 也说明进入窗口前 state 扫掠已完成）⇒ 不是窗口内某个时刻才坏，而是**窗口开始前**（preview 段）就已是空表。窗口内没有 gate、没有 PD ⇒ 窗口内没有任何东西能改它。
3. **◆ 因果链**：`record score` 全 >0x3C → `0x380560` 走 `0x3806F4 b.hi`（skip_score）→ 四个 out-record 全 NULL → `0x381904 code5` → s78=5 → state 扫掠 → state8。`pick_nn=0`、`s16_n=0`、`call_n=0` 都是这条链上的果；**不是** s16/pick/A1 的因。

### 2.3 同一 boot 的反向翻转 0→13（22:33:02 → 22:36:38，216 s 纯 preview）

| 时刻 | 读数 | 来源 |
|---|---|---|
| 22:33:02 | accept=0、skip 100%、s78=5、state=8、Y1=1283、e390=1476、w27p=17.16M、g3p=39、nb7c=26 | `cg60e_console_h1.json`（含 85.35 s preview + 24.55 s 录） |
| 22:36:38→:47 | accept=5460=13×420、skip 93.3%、s78=0、state=0、GATE 0、Y1=420 | `cg60e_rec_only_h1.json` |

- 期间**没有任何录制**（用户 22:35:41「可以」→ 22:35:51 助教才请录 → 22:36:35「录了」），也没有重启/改设置。
- ⇒ 22:33→22:36 的 216 s preview 里发生过「某次 cold stage B 产出 ≥1 个 valid 格 → snapshot → 新 AC commit → `0x37C400` fill 写出 13 个 filled 格」。**record 表的更新不需要录制**——这是「#2 的翻转也不需要窗内 stage B」的直接类比。
- 同时反证：「#1 的 13 个 filled 来自更早的 30p golden / 更早的 G3=100 窗」不成立（那些窗的记录早被覆盖；这里它是在这 216 s 内新写出来的）。

---

## 3. 机制枚举：record 全 0x00FF 到底怎么出现

### 3.0 写者 / 不变量（◆，本轮复核的指令）

| 对象 | 写者 | 关键指令 | 后果 |
|---|---|---|---|
| `record+0xC/+0xE`（score，u16） | **0x37C400** fill；**0x37D310** init | fill: `0x37C444 str w1,[x0,#8]`（w1=0x00FF00FF → 两个 u16=**0x00FF**）；`0x37C9E4/E8` 写 score（0..60）；init: `0x37D3C8–D0 strh #0xff` | 只有 fill 能写 0..60；未 fill=0x00FF |
| `record+4/+8`（base） | 同上 | fill: `0x37C440 stp w2,w2`（0xFF800000）；`0x37C9A8/B0` 写 base | |
| `byte0`（slot 有效） | init→0（`0x37D340`）；push→0（`0x37D930` / `0x37DBCC`）；**commit→1（`0x37DDF8`）** | | 只有 commit 置 1；commit 之前必有 fill（`0x37DDC0` 先于 `0x37DDF8`） |
| `head` | 只有 push：`0x37D918` / `0x37DBEC`（`(head+1)&15`） | | 每 snapshot 类事件推进；commit 不写 head |
| `key`（slot+4） | init→−1；push 写 `P+0x6C`；commit 写 `P+0x6C` | 0x37D7F4 `P+0x6C = cam+0xCC0`（帧键，≈AC+const） | 查找键 |
| commit 去重 | `0x37DCD4–E8`：`w6=[P+0xAC]` vs `*0x1_0FA3B424`，相等直接返回 | | 同 AC 只 fill 一次；**新 AC = 新 snapshot → 必重 fill** |

- **写 score 的只有这两个函数**（前报全镜像扫 + 本轮复核 `0x37D310` / `0x37C400` 的 xref：`0x37D310←0x357B80`、`0x37C400←0x37DDC0←0x37DCD0←{0x377C18,0x38A65C}`）。**没有 per-Y1 / re-arm 的 record 清零**。
- **fill 跳过 s16==0x7FFF**：`0x37CA04 ldrsh w17,[x3,#0xC0]`（`x3=x22+2·(face·0xC36+idx)`，x22=P）；`0x37CA08 cmp w17,w16`（w16=0x7FFF）；`0x37CA0C b.ne 0x37C97C`（才写 base/score）；相等则落 `0x37C9F8` 的下一个 idx（`0x37CA10–0x37CA18` 写另一处 0xFF800000 / 计数）。**`0x37C400` 不读 PD_CTX；它读 `P+0xC0`（face0）/`P+0x192C`（face1），P 是 snapshot 副本**。
- ⇒ **「record 全 0x00FF」的必要条件**：最近一次 fill 的 ROI 内，**两个 face 的 s16 全是 0x7FFF**（或 ROI 为空 → 0 行循环）。此外必须有 `byte0=1`（被 commit 过）且 `S+0xC0` 指到它。

### 3.1 机制 (a)：新一次 fill，s16 全 0x7FFF —— **◇ 先验最高**

**触发链（◆ 静态）**：
```
preview eSM46 → SDM10 → PBLM gate (0x714820; w27p) → DTO plane0
   → stage B 0x379AE0（0x37A7EC 写 s16=0x7FFF / u32=3；0x37AB80 写 valid s16）
   → PD_CTX[slot] → (cold, code==0) callback A 0x3796D0 → snapshot 0x37DC50 → arr2 P
   → 事件泵 0x376940：Punit[0]=Punit[8] → 0x37D5C0 建 P/push（head++）→ 0x377C18 commit 0x37DCD0
   → 0x37C400 fill（reset 全表 → 只写 s16≠0x7FFF 的 ROI 格）→ byte0=1
```
- 新 AC（`P+0xAC` = snapshot 的 `u32[PD_CTX[slot]+8]`）与 dedup 不等 ⇒ 过 `0x37DCE8` ⇒ fill 必跑。AC 是逐 snapshot 推进的：旧读数 S6 窗 536 个 snapshot 对应 `PD_CTX+8` 1→537（changes=535、inc=535）⇒ **AC 变了 ⇔ 有新 snapshot（= 新 PD 完成）**；没有 new snapshot 就不可能有 new AC、也就不会 fill（录窗内 AC 被 dedup 挡住）。
- fill 的输入是 snapshot：`0x37DC50` 把 `PD_CTX[slot]+0xAEAC` 起 0x30D8 B 拷到 `P+0xB0`，另 `P+0xAC←u32[PD_CTX[slot]+8]`。**只要这张 snapshot 的两个 face 在 ROI 内 s16 全 0x7FFF，fill 后 record 两表全 0x00FF**。
- **s16 全 0x7FFF 从哪来**：
  - **M1（主）**：该 job 的 gate 把 4 个 phase 的 plane0 全写成 0x7FFF（w11==0）→ stage B `0x37A7EC` 每格写 s16=0x7FFF、`0x37A804` 写 u32=3；这是 stage B 主 eval 的 invalid 支。
  - **M2（次）**：`0x37AD28` 特殊支（`0x37AE10` 写 0x7FFF）——需要 `W+0x5C03 bit0=1`（`tbnz`）、`DTO+0xA074≠0`、flag0、`recval0&0xff==0`；13:37 live W02[1]=0，cg60e 未采 W02 → 只能当 ○ 备选（详见 `offline_h3_mechanism_20261218` §3）。
  - 注意：**空/零 DTO 不会给全 0x7FFF**（w11=4 → valid）；stage B 也没有预填/收尾入口（`offline_stageb_invalid` §0 A-6）。
- **为什么 cg60e 的 (a) 很便宜**：cg60e preview 的 gate 是 `w16` 塌缩的极端窗：`w27p 17,162,477 → g3p 39 → v6e 26 → nb7c 26`（85.35 s），`g3p/w27p=2.27e−6`；按 w27p/nelem≈0.26–0.42 反推 nelem≈41–67M ⇒ **job 当量 ≈6,100–10,000 / 85 s** ⇒ 每 job 平均 **0.003–0.004 个 nb7c**（`nb7c`=0x714B7C，PBLM 元素 valid 写）。⇒ 在该 preview 里**绝大多数 job 的 block 全 invalid**；「13 valid 的 fill」是稀有事件，被下一次 all-invalid fill 覆写是常态。**这正好解释 #1 后 ~45–90 s preview 就把表从 13 翻回 0**。
- **必需条件（要写进判据）**：要两表全 0x00FF，必须**两个 face** 的 ROI 内 s16 全 0x7FFF（fill 同时读 `P+0xC0` 与 `P+0x192C`）；block1 的 invalid 条件是 `w11≤1`（比 block0 宽），所以 block1 全 invalid 更容易。

### 3.2 机制 (a2)：fill 的 ROI 为空 / 极小 —— ○ 低先验

- fill 的 ROI 来自 commit `0x37DD80`: `P+0x191C+5..8` → `R+0x6168..616B`（**block1 头**，两 face 共用）。若 `W` 或 `H` 为 0，fill 的 row 循环 0 次 → 只做 reset → 全 0x00FF（而**不需要** s16 全 0x7FFF）。
- 现有 live 60p 的 ROI 全是 `(0,0,41,19)`（`R+0x6168..6B=00 00 29 13`，goodfill 直读）；#1 有 13 accept 也说明那时 ROI 非空；#2 没直读 → 不能 100% 排除。
- 但 ROI 来自 block1 header，是 stage A 从 payload 算的；`0x37D310`/无 PD 都不会把它清零（未找到把 ROI 写成 0 的正常路径）→ 先验低。**要直读 `R+0x6168..6B`**。

### 3.3 机制 (b)：`S+0xC0` 换到另一个「已 commit 且全 invalid」的槽 —— ◇ 可行，与 (a) 不可分

- `0x37DE40`（31 条，见 `offline_slot_switch` §1.1）：`w7=P+0x6C`；从 `head`（`0x1_15C8898C`）起按 `head, head−1, …, head−15` 扫；`[slot+4]==w7` 首命中后看 `byte0`：`!=0` 返回槽，`==0` **返回 0 且不再往后找**（`0x37DEA8–B4`）。
- `S+0xC0` 只有两个写点 `0x389544` / `0x38A068`（都是 `bl 0x37DE40` 的返回值），**每次 Y1 重算**（`0x38953C→0x389544`）。`0x3883F8 ldr x0,[x21,#0xC0] → bl 0x381D90`；`0x381D90` 里 `0x3820DC cbz x8`（R==0 跳过）与 `0x3820E0 ldrb w0,[x8]; cbz w0`（byte0==0 跳过）→ 都不会调 `0x380FB0`/`0x380560`。
- **#2 `scan=194×421 > 0`** ⇒ 每 Y1 的 `R≠0` 且 `byte0[R]==1`。⇒ **换也只能换到「commit 过」的槽**；这种槽的 record 全 0xFF 仍来自更早一次 all-invalid fill。**排除了「换到未 commit 的新槽」**（若如此 R=0 → scan=0）。
- 换槽怎么发生（◇）：key 是 `P+0x6C = u32[cam+0xCC0]`（帧键，与 AC 同源推进，`h3_shadow_60p` §1.3）。`0x37DE40` 用 **P 的 key** 查；`head` 槽是最近 push 的（key 可能更新）→ 若 P 的 key 滞后，会从 head 往回匹配到更老的槽：`h3_shadow_60p` 的 60p 窗就见过「首匹配在距 head 2 推的槽、byte0=0 → 返回 0」。若首匹配槽 byte0=1 且表全 invalid（更早一次 all-invalid fill） → 就是 (b)。
- **(a) 与 (b) 的关系**：两者都要求「一次 all-invalid snapshot 的 fill」；差别只在「读到的槽是不是 #1 那个槽 / 是否刚被新 AC 重填」。**现有数据无 `S+0xC0`/head/key/byte0 直读 → 不可分（○）**；下一枪读 `S+0xC0` slot + head + `R+4` 即可分。
- 补充：**不存在「未 fill 的已 commit 槽」**：byte0=1 只在 `0x37DDF8`（fill 之后）写；所以「换到一个 byte0=1 但从未 fill 的槽」不成立。

### 3.4 机制 (c)：`0x37D310` 全表 re-init —— ◆ 不能单独解释（排除）

| 论点 | 内容 |
|---|---|
| 它写什么 | 16 槽 `byte0=0`、`byte1=slot`、`key=-1`、779×2 的 `col/row/idx` 重写、score=0x00FF、base=0xFF800000；`memcpy` 槽0→15；随后 memset arr2（8×0x3498）+ 写 `arr2[i]+0x6C=-1`、memset P_cur + `+0x6C=-1`（`0x37D340–0x37D4A0`）。**不写 head/cur/next** |
| 触发 | `0x37D310` 唯一 caller `0x357B80`（在 `0x357A10`）；`0x357A10` 唯一 caller `0x4ACDC8`（`0x4ACDB0`）；`0x4ACDB0` 唯一 caller `0x955EC8`（`0x955E60` 的入口一次性 init 块，**在 `0x955F20` 收消息死循环之前**）。`0x955E60` 是函数指针表 `0x76BBD0` 的表项（VA `0x1_1D38BE60` = file `0x955E60`，本轮读表确认）。⇒ **只在 AF/PD 任务启动（冷开机 / 任务重建）时跑**，不在帧循环/事件泵/录开始 |
| 数据排除（独立） | ① 若 init 后无 commit：all `byte0=0` → `0x37DE40` 返回 0 → `S+0xC0=0` → `0x381D90` 跳过 `0x380FB0` → **scan=0**；实测 **194×421**。② 若 init 后又 push+commit：commit 必先 `0x37C400` fill（`0x37DDC0`→`0x37DDF8`）→ 仍归入 (a)/(b)。③ init 后 arr2/P 被清零：若下一次 fill 读到零 s16，`0≠0x7FFF → w11=4` → **valid** → accept↑，不是全 0xFF（除非 ROI=空 或 有新的 all-invalid stage B）。 |
| 触发面 | 没有 reboot（uptime 线性）；没有用户动作；没有模式切换（用户没动）；§1.2 排除清单。⇒ 先验极低 |

**结论**：`0x37D310` **不能**作为「无 stage B → record 全 0xFF」的第三写者；它要么与 `scan>0` 矛盾，要么必须配一次 commit+fill（= (a)/(b)）。

### 3.5 机制 (d)：没有换 record 表，而是**扫描中心矩形**变了 —— ○ 必须保留

严格地说，现有数据只证明了「**194 个扫描中心**里 score≤0x3C 的格数 13→0」。**若这 194 个中心不是同一批格**（zone 矩形变了），record 表可以原封不动（13 个 valid 还在），accept 照样 0。

- **未知**：`D45/D49`（两 zone 的 `{b0,b1,b2,b3}`）没采（v95cg 无此字段）；`scan/Y1=194` 只给 `C0+C1=97`。
- **`194` 的算式**：`scan/Y1 = 2 趟 × (C0+C1)`，`C = cols(b2)·rows(b3)`，`cols = b2`（b2≤13）/`⌈b2/2⌉`（14–20）/`⌈b2/3⌉`（>20），`rows=b3`（b3≤9）/`⌈b3/2⌉`（>9）。`194 ⇒ C0+C1=97`。
- **已知 pair**：`D45=0x04050914` = `(20,9,5,4)` → 20 格；`D49=0x070B0711` = `(17,7,11,7)` → 77 格；**20+77=97 → 2×97=194**。这对在 `w28` 成功窗与 `s16scale` 窗都实测过（`s16scale` 的 s78=5 段固定用它；main 拍是逐拍变化的宽窗）。
- **为什么仍先验低**：`s16scale_mechanism` 已证「**s78=5 先发生，state 扫掠（带走窄窗）是后反应**」——即 zone 收窄是 accept=0 的**果**，不是因。而且 #1 的 `scan=194` 也恰是 97 的 2 倍（若 main 的 zone 逐拍变而每拍合计仍 97，是极强巧合）→ 更像 #1/#2 同一 pair、表真的变了。
- **仍不能排除的原因**：没有 D45/D49 直读、没有 record 直读。若 #2 的 194 中心与 #1 不同（或 #1 的 main 宽窗恰好合计 97），则 record 可能仍是 13。→ **P0 判据**：同拍读 D45/D49/D56/D58 与 record n_le3c；若 `n_le3c(#2)≈13` 而 accept=0 ⇒ (d)。

### 3.6 机制汇总

| 机制 | 静态可行性 | 数据支持 | 数据反对/缺口 | 判 |
|---|---|---|---|---|
| **(a) 新 fill，s16 全 0x7FFF** | ✓（`0x37C400` 跳过 0x7FFF；每新 AC 必 fill） | ✓ preview 是 G3 极端贫瘠（26 nb7c/85 s → all-invalid 是常态）；✓ 22:33→22:36 反向翻转证明 preview fill | 无 s16/record 直读；`fill_cnt` 未采 | **◇ 先验最高** |
| **(a2) fill ROI 空/极小** | ✓（0 行→只 reset） | 无 | 历史 live ROI 全 (0,0,41,19)；#1 有 13 accept | ○ 低先验，读 ROI 一日可排 |
| **(b) 换到已 commit 且全 0xFF 的槽** | ✓（key 漂移→老槽；首匹配 byte0==0 返回 0） | ✓ `scan=194×421` 只允许 byte0=1 槽；旧 `h3_shadow_60p` 见过 key 漂移命中老槽 | 无 `S+0xC0`/head/key 直读 → 与 (a) 不可分 | **◇ 次，与 (a) 同源** |
| **(c) 0x37D310 re-init** | 只在 AF 任务启动；只清 byte0/arr2/P | 无 | ✗ 会令 scan=0（若仅 init）；要 commit 又= (a)；无 reboot | **◆ 排除（独立）** |
| **(d) 扫描中心/zone 变（record 未变）** | 可能（194 只给 count） | `scan/Y1=194` 恰=已知 pair (20,9,5,4)+(17,7,11,7) 的 2×97 → 同 zone 更像；且 zone 收窄是 s78=5 的果 | **无 D45/D49 直读、无 record 直读** → 不能排除 | **○ 必须保留（P0）** |

---

## 4. 与 a1rt（07:36）的关系

### 4.1 并排（◆ 读数直取）

| 项 | cg60e #1→#2（12-17 22:36/22:39） | a1rt（12-18 07:36） |
|---|---|---|
| 窗口 | 8 s rec-only（洞清零后） | 24.55 s 录窗（行 229–720，110 s 混合窗内） |
| 录中 gate | 全 0（w27p=0，#1/#2） | 冻结（Δw27p=0；全文件 w27p 21,943,800） |
| preview gate | 贫：w27p 17.16M→g3p 39→nb7c 26（85.35 s） | 丰：g3p 734,648→v6e=nb7c 623,556（W1 Δ+56,456，W3 Δ+245,765） |
| accept | 13/Y1 → 0 | 0（第一个 Y1 起，全 24.55 s） |
| `skip_score` | 93.3% → 100% | 100%（256,580=scan 全部） |
| record 读数 | **无直读**；由 skip_score=100% 推「全 0x00FF」 | **直读** T1/T2 = 779×`0x00ff`（07:39:13，`S+0xC0`=slot4） |
| s16 读数 | **无**（v95cg 无 s16 值字段） | **直读** `PD_CTX[6]` block0：s16 779×`0x7FFF`、u32 779×`3`（07:39:40–41） |
| 读的时点 | 窗内（洞 8 s） | 录后 ~1.5 min（07:39:13–41；录窗 07:37:28 完，W3 preview-B 74 s 已跑） |
| 读的是 fill 的输入吗 | — | **否**：fill 读 `R+0x61D0` 的 snapshot 副本 `+0xC0/+0x192C`；读的是 `PD_CTX[6]` 原位（H2f） |
| block1 | — | 未读（○） |
| 同 boot 前后对照 | **有**（同 boot 0→13→0 三态） | **无**（一枪，无「录前/录后」record/s16 对照） |

### 4.2 「a1rt 的 s16 全 0x7FFF」是否还成立

**成立——但要按证据层级拆开说**：

1. **◆ 读时直读成立，且与 cg60e 无关**：07:39:40–41 读 `0x415C8240C`（`PD_CTX[6]` block0 s16 基址）779×i16 → `s16 valid 0`；读 `0x415C82A24`（u32）779×u32 → `hist [(3,779)]`；07:39:13 读 `S+0xC0=0x1_0FD878F8`（=record 槽 4）、`T1/T2=[('0x00ff', 779)]`。**这是 block 表本身**的读数，不是「record 全 0xFF」的推断；cg60e 没读过 s16，既不能证实也不能否定它。
2. **◇「录前最后一次 fill 的 s16 全 0x7FFF」没被这个读数证明**：a1rt 的直读在录后 ~1.5 min、preview-B（W3 行 721–2199，Δnb7c +245,765）之后；而 fill 读的是 snapshot 副本 `R+0x61D0`（=P 的副本）、不是 `PD_CTX[6]` 原位，源槽也不一定是 6（`0x15C8706C` 是最后完成槽，不是快照源）；block1 未读；`R+0x61D0` copy 未读。⇒ 这是 **H2f 的开口**：直读只能证明「**读时的 block0** 全 0x7FFF」，不能说是「录前那张 s16」。
3. **◆ 与 cg60e 的差别 = 证据层级不同**：
   - cg60e：只有 **record 层**（`skip_score=100%`）——「record 全 0xFF」是**推断**；更不能排除 (b) 换槽 / (d) zone。「record 全 0xFF 但 s16 还是 valid」对 cg60e 是**可能**的（换槽到老 all-invalid 槽、zone、ROI 空、H2f）。
   - a1rt：**record 层（T1/T2 直读全 0x00FF）+ block0 s16/u32 直读（全 0x7FFF / 全 3）** 两层都有。对 **block0 的读时状态**，「record 全 0xFF 但 s16 还是 valid」不成立；你不能拿 cg60e 的「record 空可能是别的原因」去解释 a1rt 的 block0——它直接读了 0x7FFF。
   - a1rt 的「录前最后一次 fill 的 s16」仍与 cg60e 一样只能靠 `record全0xFF + byte0[R]=1 ⇒ 该 fill 的输入 s16 全 invalid（或 ROI 空）` 这条逻辑推（因为 byte0=1 只能是 fill 之后）。
4. **◇ cg60e 不能外推 a1rt 的 H3 归因**：cg60e 的 (a) 便宜是因为 preview G3 极贫（26 nb7c/85 s）；a1rt 的 preview 丰（623,556 nb7c；`nb7c/w27p`=2.84e−2 vs cg60e 1.51e−6，**高 ≈1.9×10^4 倍**；g3p/w27p 3.35% vs 2.27e−6，≈1.5×10^4 倍）⇒「整块全 invalid 是常态」对 a1rt 不成立。a1rt 依旧要在 **H1（stage B 没跑）/ H2（块/face 错）/ H3（最后一块恰好全 invalid，需要块级异质：50 ms nb7c var/mean 25）** 里用下一枪直接数（`offline_stageb_invalid` §4.4/§6）。
5. **◆ 反过来说，cg60e 支持了 a1rt 的「pre-REC 表」模型**：录窗内 gate 冻结；accept 由 pre-REC 表决定；表是 preview 的 fill 产物，同一 boot 内 0⇄13 能翻。a1rt 的「accept=0 从第一个 Y1 起」= 录前那张 record 已全 0x00FF，和 cg60e #2 同型。
6. **一句**：**cg60e 不推翻 a1rt 的「s16 全 0x7FFF」；但它把 a1rt 的这句话限定成「读时 block0 的直读」，而不是「录前 fill 输入的 s16」。cg60e 自己的「record 全 0xFF」只是推断。**

### 4.3 容易混的三句

| 说法 | 判 |
|---|---|
| 「cg60e 的 accept 0→5460 翻转不需要 stage B」 | **✗ 措辞错**：只需「**窗内**不要 stage B」。让 record 从 13 变 0 的 fill 的输入 s16 必须被更早的 stage B 写过（或 ROI 空/换老槽这些低先验支）。 |
| 「a1rt 的 s16 全 0x7FFF 是从 record 全 0xFF 推的」 | **✗**：a1rt 是 07:39:40 直读 `PD_CTX[6]` block0 s16 得 779×0x7FFF（另有 u32 全 3）。 |
| 「a1rt 读的 block0 就是 fill 的输入」 | **✗/○**：fill 读 `R+0x61D0` 的 snapshot 副本；读的是 `PD_CTX[6]` 原位，且是 preview-B 之后；= H2f。 |

---

## 5. 下一枪判据（针对 cg60e 翻转，最小 → 完整）

### 5.1 最小（0 新探针、0 改行为；只需 console 只读）

复跑同样 8 s rec-only 协议（洞清零→录→8 s→停），在**停录后**做两次直读：

- **T_a = 停录后 <1 s**，**T_b = ~60–90 s preview 后**（再做一次 #1 式的 accept=13 或 #2 式的 accept=0 赢面更大：先等一个 valid 表，再观察它被覆写的过程）。
- 每次读（先 `S+0xC0`，再按它算地址）：
  | 量 | 地址 | 用法 |
  |---|---|---|
  | `R=[S+0xC0]` | `0x4_15C89498`（u64） | `slot=(R−0x1_0FD61E18)/0x96B8`（0..15） |
  | `slot+0/4` | `R+0`, `R+4` | byte0 / key |
  | `head` | `0x4_15C8898C`（u8） | 是否推进；`head==slot?` |
  | `T1 score` | `R+0x14+16·idx` ×779 u16 | `n_le3c`（≤0x3C）/ `n_00ff` / `n_other` |
  | `T2 score` | `R+0x30C4+16·idx` ×779 u16 | 同上（表2=face1） |
  | **fill 的输入** | `R+0x61D0+0xC0`（face0，779×i16）、`R+0x61D0+0x192C`（face1） | `n_valid`（≠0x7FFF）——**这是 fill 真读的副本，不是 PD_CTX** |
  | `ROI` | `R+0x6168..6B` | (col,row,W,H)；W/H=0 ⇒ (a2) |
  | `Punit[0]` / `P+0xAC` / `P+0x6C` | `0x4_15C21A70`（u64）→ P；`P+0xAC`,`P+0x6C` | vs `*0x1_0FA3B424`（dedup）、vs `R+4` |
  | `S+A4`、`D45..4D`、`D56`、`D58` | 同前报地址 | zone 几何（验证 C0+C1=97） |

- **判读（若 T_a 读到 13，T_b 读到 0）**：
  1. `slot(T_b)==slot(T_a)` ∧ `n_le3c(T_b)=0` ∧ `s16(copy,T_b) n_valid=0` ⇒ **(a)**（同槽被新 all-invalid fill 重写）。
  2. `slot(T_b)≠slot(T_a)`（且 `byte0=1`, `R+4 key` 与 `P+0x6C` 关系异常） ⇒ **(b)**（换到已 commit 的全 invalid 老槽）。
  3. `n_le3c(T_b)≈13` 而 accept=0 ⇒ **(d)**（record 没变，是 194 个中心/zone 变了）；再对 `D45/D49` 算覆盖。
  4. `ROI(W/H=0)` ⇒ **(a2)**。
  5. 若 T_a 就已经 `n_le3c=0`：说明翻转发生在录音窗内/停录前（与 w27p=0 矛盾 → 先查探针或 `S+0xC0`）。
- **判据小结**：`n_le3c 13→0` 是「record 表真变」的直接证据；`slot` 是否变分 (a)/(b)；`s16(copy)` 是否 0 分「fill 输入 all-invalid」/「ROI/别的原因」。

### 5.2 探针包（v95cg2，8 s 录窗；若能在录中/录后零延迟采）

v95cg 的 cave 872 B 已被 7 个 gate 站占 252 B；而**录窗 gate 已两次实测恒 0**，可整组砍掉换 fill/slot 站（每计数站 ~36 B）——

| 站 | 地址 | 记什么 | 判 |
|---|---|---|---|
| FILL | `0x37C400` 入口 | 计数；窗口尾值 | 窗内>0 ⇒ 窗内 refill（与 w27p=0 的预期冲突，查） |
| INIT | `0x37D310` 入口 | 计数 | >0 ⇒ (c) 介入 |
| CIN / DEDUP / NOFIND | `0x37DCD0` 入口 / `0x37DCE8` 命中 / `0x37DD24` 返回 | 3 计数 | 分清 commit 没跑 / dedup / 找不到槽 |
| PUSH / head | `0x37D918` 写 head（或读 `0x1_15C8898C`） | 计数 / 末值 | push 速率；head 与 slot 关系 |
| `S+0xC0` 槽 | `0x389544` 后读 x0（或 Y1 拍读 `S+0xC0`） | slot 直方图 | (a) 同槽 vs (b) 换槽 |
| ZONE | Y1 拍读 `D45/D49`（8 B）+ `D56/D58` | 4+4+1+1 B | 验证 194=2×(C0+C1)，分 (d) |
| SCAN3 | 已有 `0x3806F4`(skip_score)/`0x380710`(skip_u32)/`0x380714`(accept) | 已有 | 与 record 直读对账 |

**预注册判据（一枪分）**：
- `FILL 在窗外+1` ∧ `fill 时/末 s16(copy) n_valid=0` ⇒ **(a) M1**（再看 `0x37AE10`/`w11` 直方图分 M2）。
- `FILL=0` ∧ `slot` 变 ∧ `byte0=1` ⇒ **(b)**（看 `R+4` key 与 `P+0x6C`、head 差）。
- `INIT>0` ∧ `FILL>0` ⇒ **(c)** 参与（仍以 fill 为主）。
- `n_le3c(#2)>0` ⇒ **(d)** zone/中心（读 D45/D49 覆盖）。
- `FILL>0` ∧ s16(copy) 有 valid ∧ `n_le3c=0` ⇒ 不是 (a)；查 ROI 空、P/PD_CTX 不一致（H2f）、槽选错。

### 5.3 不应做 / 易错

- **不要**把 `#2 record 全 0xFF` 当已证：没有 record 直读；先直读再谈机制。
- **不要**用「w27p=0」说「两窗之间没有 stage B」：那是只覆盖洞清零后的 8 s。
- **不要**把 `skip_score` 的「181→194/Y1」当成「多扫了 13 格」：scan 都是 194，是 13 个 filled 变 0。
- **不要**把 `commit_n`（0x383B40，AF drive cmd9）当 0x37DCD0 的 commit。
- **不要**把 `s16_n`（0x381160 调用数）当 s16 表值（#1 的 420 只是「走到 0x381160 的 Y1 数」）。
- **不要**用 `state=8` 当 accept=0 的因：state8 是 s78=5→扫掠的果；s16scale 已证「s78=5 先发生，扫掠/窄窗是后反应」。
- **不要**把 cg60e 的 preview G3 贫瘠外推给 a1rt（a1rt preview 丰）；也不要拿 cg60e 的推断覆盖 a1rt 的 block0 直读。
- 读 `R` 之后要再确认 `R` 没变（每次 `S+0xC0` 重算，且在 preview 中不断被新 commit 改）；读 record/s16 的一瞬若跨了 fill 会撕裂 → 尽量在录制中（表冻结）读，或同一 `R` 连读两遍校验。

### 5.4 与统一计划的关系

`NEXT_SHOT_PLAN_20261218` 的 a1rt 下一枪（P0 STATUS/sb/eval/invalid 写/valid 写/fill 站 + 直读 `R+0x61D0` copy/block1）与本报告 §5 不冲突：**同一包**可把 cg60e 的这 4 个「翻表」站（FILL/INIT/slot/head/D45）一起带上；cg60e 的 8 s 录窗是验证「record 表→accept」这条链最干净的试验台（参数已知、能稳定复现 13→0）。

---

## 6. 复算 / 证据

### 6.1 数（可直接复算）

```python
import json
a=json.load(open('work/round11/cg60e_rec_only_h1.json'))
b=json.load(open('work/round11/cg60e_rec_only2_h1.json'))
c=json.load(open('work/round11/cg60e_console_h1.json'))
for n,x in ((' #1',a),('#2',b)):
    f=x['fields']; y=f['y1_n']; an=x['analysis']
    print(n,'y1',y,'e390',f['e390_n'],'scan/Y1',an['scan_total']/y,
          'skip_score/Y1',f['skip_score']/y,'accept/Y1',f['accept']/y,
          'pick/Y1',(f['pick_nn']+f['pick_null'])/y,'s16',f['s16_n'],'call',f['call_n'])
# #1: scan 194.0 skip 181.0 accept 13.0 pick 4.0 s16 420 call 420
# #2: scan 194.0 skip 194.0 accept 0.0 pick 4.0 s16 0   call 0
f=c['fields']; ca=c['analysis']; print('console: y1',f['y1_n'],'e390',f['e390_n'],'w27p',f['w27p'],
 'g3p',f['g3p'],'v6e',f['v6e'],'nb7c',f['nb7c'],'accept',f['accept'],'scan',ca['scan_total'])
# 194 = 2*(20+77): (20,9,5,4)->20 ; (17,7,11,7)->77
```

### 6.2 地址/指令速查（file 偏移；本轮 capstone 直读）

```
0x37C440–0x37C470  fill reset：stp w2,w2 [x0] (0xFF800000) ; str w1,[x0,#8] (0x00FF00FF) ; x0+=0x10
                   ; 两段：R+0xC..R+0x30BC、R+0x30BC..R+0x616C（=779×2 条）
0x37CA04           ldrsh w17,[x3,#0xC0]   ; fill 读 s16（x22=P）
0x37CA08 / 0x37CA0C cmp w17,w16(=0x7FFF) / b.ne 0x37C97C   ; 相等→不写 score（留 0x00FF）
0x37C9E4 / 0x37C9E8 strh w0,[x3,#0x14]/[#0x16]            ; 写 score(0..60)
0x37D340/344/348   strb 0,[slot] / strb 0,[slot+1] / str w0=-1,[slot+4]     ; init byte0/key
0x37D3C8–0x37D3D8  strh 0xff → +0xC/+0xE ; stp w26,w26 → +4/+8 (0xFF800000) ; init record
0x37D918           strb w0,[head]         ; push head=(head+1)&15（唯一写 head 之一，另一 0x37DBEC）
0x37D930 / 0x37D934 strb wzr,[slot] / str w3,[slot+4]       ; push byte0=0, key
0x37DCD4–E8        w6=[P+0xAC] ; w1=*0x1_0FA3B424 ; cmp ; b.eq 0x37DE14   ; commit dedup
0x37DDB8–DC        x0=P, x1=R → bl 0x37C400                  ; fill
0x37DDF4–F8        w0=1 ; strb w0,[x20]                      ; byte0=1（fill 之后）
0x37DE40–BC        lookup：head→回扫16；[slot+4]==P+0x6C；0x37DEA8 byte0；0x37DEB0 csel → 0
0x3820DC / 0x3820E0 0x381D90 里 R==0 / byte0[R]==0 → 跳过 0x380FB0（→ 无 scan）
0x3806EC–0x380714  scan：ldrh [x1,#0x14] ; cmp #0x3C ; b.hi skip_score ; ldr [x0,#0x8a8] ; cmp #1 ; b.hi skip_u32
0x38953C→0x389544  S+0xC0 = 0x37DE40(P) 的返回值（另一 0x38A064→0x38A068）
0x3883F8 → 0x381D90   S+0xC0 → R → 0x380FB0 → 0x380560
0x357B80           bl 0x37D310   ; 0x357A10 内（0x357A10←0x4ACDC8←0x4ACDB0←0x955EC8←0x955E60）
0x955E60           函数指针表 0x76BBD0 的表项（VA 0x1_1D38BE60 = file 0x955E60）
```

### 6.3 转录出处（`session-99ed6388…`，`seq` 号）

| 内容 | seq / time |
|---|---|
| stage-cg | 7348–7351 / 22:30:44–46 |
| h0 | 7355–7365 / 22:30:48–52 |
| pdmulti 起 | 7369 / 22:30:59 |
| h1 decode | 7391–7401 / 22:33:00–04 |
| 22:35:51 请录、22:36:35「录了」、22:36:38–47 清洞+读 | 7426–7448 |
| #1 decode | 7452–7455 / 22:36:50 |
| 22:37:27「可以停了」、22:37:56「啥都没动」 | 7458–7472 |
| 22:38:10 只读 | 7474–7477 |
| 22:38:34 再录、22:39:00「录了」、22:39:03–12 清洞+读 | 7480–7499 |
| 22:39:41 报结果 | 7502 |
| 22:40:19 用户「先离线分析吧」 | 7509 |

### 6.4 本轮复核（未依赖前报的部分）

- xref 重扫：`0x37D310←0x357B80`（唯一）、`0x37C400←0x37DDC0`（唯一）、`0x37DCD0←{0x377C18,0x38A65C,0x10039D0(B)}`、`0x37D5C0←0x376FE4`、`0x37DA40←0x38A590`、`0x37DE40←{0x38953C,0x38A064}`、`0x379AE0←0x37B02C`、`0x357A10←0x4ACDC8`（从 BL 逐 opcode 算目标）。
- `0x4ACDB0` 的 caller=0x955EC8；`0x955E60` 在 `0x76BBD0` 的值 = `0x1_1D38BE60`（= file 0x955E60）。
- 指令逐条：fill reset / s16==0x7FFF 跳过 / score 写 / init byte0+key+score / push / commit dedup / byte0=1 / lookup csel / 0x3820dc 的 R/byte0 门 / 0x3806EC 两滤（见 §6.2）。
- 未复核/仍 ○：`0x37D310` 之外是否还有间接写 score 的路径（沿用前报「全镜像无第三写者」）；ROI 是否会为 0；W+0x5C03 的 cg60e 值；`S+0xC0`/head 的 cg60e 实际值。

---

*只写了本文件 `work/round11/offline_cg60e_flip_20261218.md`；未改其它文件、未连相机、未写任何设备/DRAM。*
