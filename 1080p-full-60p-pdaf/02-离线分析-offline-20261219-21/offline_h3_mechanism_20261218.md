# round11 · offline：H3「最后一次 stage B 全 invalid」的机制清单 ＋ 第二条 0x7FFF 写路（0x37AD28）＋ cg60e 重填分析

> 2026-12-18 09:20–10:30｜子代理 `h3-mechanism-cg60e`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM/DRAM。**只新建本文件** `work/round11/offline_h3_mechanism_20261218.md`，未改其它文件。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`；capstone 5.0.7；临时脚本只在 `/tmp/h3m/`）。
> 地址口径：**file** = app 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。**本文指令地址一律 file。**
> 对象：`S=0x1_15C893D8`、`ctx=0x1_15C0C1E0`、`W=0x1_0F870000`、`PD_CTX[slot]=0x1_15C22500+slot*0xE2B8`、`DTO=0x17180180+idx*0xE2B0`（5 槽）、`x21=PD_CTX[slot]+8`（=DTO 副本基）、`block0=x21+0xAEA4`、`block1=x21+0xC710`、`W02=0x1_0F875C02=W+0x5C02`。
> 证据级：**◆** 逐指令/逐字节/JSON 直读/纯算术｜**◇** 控制流+读数自洽｜**○** 缺 live / 未证。
> 引据（只读）：`offline_h3_quant_20261218.md`、`offline_stageb_invalid_20261218.md`、`offline_h2_face_flag_20261218.md`、`offline_gate0_recording_20261217.md`、`offline_record_table_20261217.md`、`offline_function_preview_pd_20261217.md`、`offline_main1_vs_main2_20261217.md`、`offline_fill_observability_20261218.md`、`offline_coldhot_status_20261218.md`、`offline_slot_switch_20261218.md`、`offline_block1_dup_20261217.md`、`payload_block_chain.md`、`cg60e_*.json`、`pdmulti_60p_a1rt.txt`、`pdmulti_60p_cg60e.txt`。

---

## 0. 一页纸（◆/◇/○，先看这 26 条）

### A. 直接回答：一个 block 怎么会全 invalid

1. **◆ stage B 不预填，也不是"先整块写 0x7FFF 再填 valid"**：`0x379AE0` 内只有两处 memset——`0x37A2F8`（stage C 位表 `block+0x1254`，0x30B）与 `0x37AD38`（特殊支的**第二张表** `block0+0x155F`，0x30B）；**没有对 s16/u32 表的 memset / 预填**。每个 ROI 格在 `0x37A520–0x37A818` 的 eval 循环里**恰好走一次** valid（`0x37AB80`）或 invalid（`0x37A7EC`）之一，没有第二轮填 valid。"stage B 被打断会留全 0x7FFF"不成立（循环内 0 个 BL，也无法被打断；见 6）。
2. **◆ s16 表的 0x7FFF 只有两个写者，u32=3 也只有两个**：`0x37A7EC`（主 eval invalid，`w3=0x7FFF`）与 `0x37AE10`（**新确认：0x37AD28 特殊支**，`w10=0x7FFF`）；u32=3 对应 `0x37A804` 与 `0x37AE24`。全镜像查 `0x5758`（s16 表基偏移的立即数构造）只 3 条（`0x37A1F4`、`0x37AD94`、`0x37B0D4`——最后一个属 delta 加写路径），`0x2D30` 只 2 条（`0x37A1F8`、`0x37AD9C`）。**未发现第三条显式的 "清表/写 0x7FFF" 写点**（其余 0x7FFF 立即数都是比较/别结构；`memset` 只对位表/第二张表）。
3. **◆ w11==0 的判定**：`0x37A530–0x37A574` 对每格读 4 个 phase 的 plane0（`DTO/PD_CTX` `+0x14+2*(face*0x281C+180*row+col+2+45*b)`；`b=0..3`），`ldrh w4,[x1,#0x14]`；`cmp w4,0x7FFF`；**不等才 `w11++`**。故 **w11==0 ⇔ 该格 4 个 phase 的 plane0 全部 0x7FFF**。判据 `0x37A7AC–0x37A7D4` 化简后：**block0（R=0）invalid ⇔ w11==0**；**block1（R=2）invalid ⇔ w11≤1**（`w11==1∧R≠0` 也是 invalid）；`w3==0 ⇔ w11==0`（不新增 invalid），`w14` 在 R∈{0,2} 时永不触发。
4. **◆ "offset/face 错位"不存在**：gate 写 plane0 是 `x0 = DTO + 2*(face*0x281C+180r+col+2+45b) + 0x14`（`0x714A6C` 后用 `0x714B7C/0x714AB8/0x714BB8/0x714C2C` 写）；stage B 读的是 cold 路径 `memcpy(PD_CTX[slot]+8 ← DTO, 0xE2B0)`（`0x37AFF8–0x37B014`）**之后**的同一拷贝里的同一偏移（`0x37A530`：`x21 + 2*(x30 + w3) + 0x14`，`x30=face*0x281C`，`w3=180*row+col+2+45b`；`x21=PD_CTX[slot]+8`）。**逐项相同**。唯一"另一套 plane"是旧文把 `PD_CTX+0x358C`（plane2）当 plane0 的误读。
5. **◆ 空/零 DTO ≠ 全 invalid（重要否证）**：`0x8BC0D0` 每个 job 都 `memset(DTO,0,0xE2B0)`（`0x8bc150–0x8bc178`，5 槽轮转 `w22=[job+0x194]` 且 `cmp #4; b.ls`）。若 gate 没写（count==0 / flag=0 / job 没来），plane0 留下 0 → `w11==4`（4 个 phase 都不等于 0x7FFF）→ `w3==4`（全 0 的邻差 ≤32）→ **走 valid**（`0x37AAE4`），不会 0x7FFF。⇒ **"收尾/空 DTO 跑 stage B → 全 invalid"静态不成立**；要全 invalid 必须有人**明确写过 0x7FFF**。
6. **◆ 没有 flush/收尾的 stage B 入口**：全镜像（4B 对齐解 B/BL）进入 `0x379AE0` 的直接分支**只有 1 条 BL = `0x37B02C`**（`0x37AF10` cold 路径）；`0x37AF10` 没有直接 BL/B，**只有 1 条 8B 字面量 `0x37B628`→`0x1_1CDB0F10`**（`0x849740` 的 callback 表登记）；`0x37B240` 调用者只有 `0x93A0E0`/`0x38A5BC`（视频/静照帧任务）。**没有任何"停止/收尾/flush"第二入口会用空 DTO 调 stage B**。要让它跑，只能是一个真实 PBLM job 完成（`0x713580` 的 3 个出口回调 `0x8A0F10→0x8CAC00→0x849700→0x37AF10`；cold 且 `status==0` 才进）。
7. **◆（新）存在第二条与 gate 无关的 0x7FFF 写路 = `0x37A288–0x37A2A4` → `0x37AD28–0x37AE48` 特殊支**。它**不看 plane0**，改看另一张 element 级字节图 **`DTO+0xA07E`（0xD62≈3426 B = 45×76 网格，每 element 1 B）**：
   - 门（全部要成立）：`DTO+0xA074 != 0`（`0x714C50` 的"成功"标志；`0x714D14` 清 0、`0x714E60` 置 1）；`[ctx+0x818]+1` 即 **`W+0x5C03`（W02 byte1）bit0 == 1**（`0x37A2A0 ldrb; 0x37A2A4 tbnz #0`）；`flag0 != 0`（`0x37AD40`）；`recval0 & 0xff == 0`（`0x37AD4C–54`，A4=0 时成立）；block0 ROI 非空。
   - 行为（`0x37ADAC–0x37AE44`）：对 ROI 每格取 4 个 phase 的 `u8[DTO+0xA07E + 180*row+col+2+45*b]`，**求和 >2（≥3 个 phase 非 0）** → `s16=0x7FFF`（`0x37AE10`）＋`u32=3`（`0x37AE24`）＋第二张表 `block0+0x155F+idx` 写 `w21`（入口时 w21=1）＋`0x37AD38` 先 `memset(block0+0x155F,0,0x30B)`。**只写 block0**（用 block0 头 ROI；block1 不碰）。可把 gate 判出的 valid 覆盖成 invalid（不看 plane0）。
8. **◆ 关于 `W+0x5C03`**：`ctx+0x818`→`0x1_0F875C02`（`0x357B58` 登记）；`[ctx+0x818]+1`=`W+0x5C03` 是 EEP 参数区静态字节（app 无直接 store）。13:37 live `W02[0..1]=0,0`（`offline_pickmode_statics_20261218` §0-7）。**a1rt 未采 W02/W03（○）**；若 a1rt 同为 0，则此特殊支 dormant。**先验：`bit0=0` 时此路完全不走（绝大部分已知 boot）。**
9. **◇ 结论：H3 只有 3 类可行机制**（详见 §3）：
   - **M1 = 该 job 的 gate 把整个 ROI 的 4 phase 全写成 0x7FFF**（frame 级 all-fail：所有元素死在 range/w27、G3、vA/vC、t→pathB、或 v6 某一道）；
   - **M2 = 0x37AD28 特殊支**（不看 gate；需 `W+0x5C03 bit0=1 ∧ DTO+0xA074≠0 ∧ flag0 ∧ recval0&0xff=0`；**只影响 block0**）；
   - **M3 = 这块没被最后那次 stage B 写**（该 face flag=0 / ROI 空 / 最后一次是 hot（不调 stage B）→ 保留旧 0x7FFF）。
   - **M4（空 DTO/收尾）与 M5（偏移/face 错位）静态排除**；M6（中途断）不成立（无 BL、不能断）。
10. **◇ H3 的概率不是 10⁻⁸⁷ 量级，也不一定只是 β-binomial 的 8.8%**——真正的自变量是**每 job/每块的 nb7c（或 valid 数）**，不是格级 iid。a1rt 的 50 ms nb7c 增量给了一个直接的"块级异质"读数（§2）：mean 248/sd 79（preview-A）；mean 166/sd 59（preview-B），**var/mean = 25.4 / 20.9**（Poisson=1）→ 若 50 ms≈3 job，单 job 的 dispersion index≈21 → 块间强异质。负二项近似给 `P(一块 nb7c=0)≈10⁻⁴–10⁻⁵`、`P(≤4)≈4×10⁻³`（◇ 模型）——**"最后一块全 invalid"是 10⁻³ 级事件，不是 10⁻⁸⁷**。
11. **◆ block1 的 invalid 条件宽得多（w11≤1 即 invalid）**：a1rt 只读了 block0（顺带补：block1 s16/u32 是 ○，最大盲点）。"block0 全 0x7FFF"≠"两张表全 invalid"：fill 同时读 block0(`P+0xC0`) 与 block1(`P+0x192C`)；若 block1 有 valid（w11≥2），fill 会写表 2 → pass1 会 accept。**下一枪必须同读 block1**（判据见 §5.2/5.3）。

### B. cg60e 两窗（§4）

12. **◆ 操作/时序（转录）**：没有 reboot、没有重装、没有改设置；两个 8 s rec-only 窗都是**录制中**把洞 `0x41A017800`（512 B）清 0 → sleep 8 → 读。`#1` 22:36:39→:47；`#2` ~22:39:04→:12；22:38:10 只读了一次 console（`state=0 s78=6 s98=2 D0=9822 B0=9822 s74=0xFF800000 s38=9182 A4=0 B4=1 BF=21`，uptime 1025）。**#1/#2 的 `w27p=0` 是"洞清零+录制段无 PD"的读数，不是"preview 没 gate 活动"**。
13. **◆ 两窗唯一的实质差 = record 表**：`accept 5460=13×420 → 0`；`skip_score 76,020=181×420 (93.3%) → 81,674=194×421 (100%)`；`pick_nn 420→0`；`s16 420→0`；`call 420→0`；其余（`scan/Y1=194`、`pick/Y1=4`、`s98=3`、`s8c=5`、`s4c/sa4=0`、GATE 0）逐项相同。state 0→8 是 s78=5 的果。
14. **◆ preview 的 gate 读数（console 窗 h1，22:30→22:33:02，含 85.35 s preview + 24.55 s rec）**：`w27p 17,162,477 → g3p 39 → vap 39 → vcp 37 → v6e 26 → patb 11 → nb7c 26`；`g3p/w27p=2.27e−6`、`nb7c/w27p=1.51e−6`。⇒ cg60e 的 preview 是 **G3=150 下的"w16 塌缩"极端窗**：**26 个 nb7c / 85 s**。按 v95nx 的 `w27p/nelem ∈[0.256,0.419]` 反推 nelem≈41–67M → **job 当量 ≈6,100–10,000** ⇒ **平均每 job 0.003–0.004 个 nb7c** ⇒ 该 preview 里**绝大多数 job 的 block 全 invalid 是常态**（不是 8.8% 的稀有事件）。
15. **◆ 22:33:02 读回时 accept 仍=0**（s16_n=0）；**22:36:39 #1 却 accept=13×420**。⇒ **22:33:02→22:36:39 的 3.5 min preview 里发生了：某次 cold stage B 产了 ≥1 个 valid 格 → snapshot → 新 AC commit → `0x37C400 fill` 写出 13 个 filled 格**（record 表只有 fill 能写）。#1 内 `w27p=0`、8 s 里 `accept` 恒 13 ⇒ 录制中无新 snapshot（eSM42/SDM18 不产 PD）→ AC 不变 → dedup → fill 不跑 → **表冻结**。
16. **◆ 反方向：22:36:47 停录 → 22:38:10 的 reset packet（state0/s78=6/s98=2/B4=1/BF=21/D0=9822）不写 record**；随后 preview 恢复 → #2 却 `skip_score=100%`。⇒ 从 13 valid 变 0 valid 的**唯一候选**是 record 表又被重写（或换槽）。
17. **◆（逻辑收紧）`#2` 的 `scan=81,674=194×421>0` ⇒ 有 4 次/Y1 的 `0x380FB0` 调用 ⇒ `R=[S+0xC0]≠0` 且 `byte0[R]=1`**（`0x37DE40` 只在 key 命中且 byte0≠0 时返回槽；`0x3820dc cbz x8` 会在 R=0 时跳过 `0x380FB0`）。所以：
    - **排除 `0x37D310` 全表 init**：它把 16 槽 byte0 全清 0 → `S+0xC0=0` → 不会有 194×421 次 scan（要恢复必须重新 push+commit）；
    - **排除"换到未 commit 的新槽"**（byte0=0 同样 → lookup 返 0 → scan=0）。
    - 剩下两种：**(a) 同槽被新一次 fill 写成全 0x00FF**（新 AC，`0x37C400` reset 全表 + s16 全 0x7FFF 跳过）；**(b) 换到另一个 `byte0=1` 但上次 fill 已全 invalid 的槽**。两者都要求**之前有过一次"snapshot 的 s16 全 0x7FFF 的 fill"**。
18. **◇ 何时**：在 #1 结束（22:36:47）之后、#2 第一次 scan 之前；期间预览恢复（eSM46→SDM10 PD）→ stage B→snapshot→commit→fill 会重新跑。**`w27p=0` 的窗（录制中）本来就不会有 fill**：`w27p=0` 只说明录制段 eSM42→SDM18 无 PD（不产新 snapshot）；console 窗（含 preview）的 17.16M w27p 证明 preview 有 gate 活动。fill 发生在停录后的 preview 段，不在 w27p=0 的窗内。
19. **◇/○ 不能从旧数据分 (a)/(b)**：没有 `S+0xC0`、没有 `0x37C400`/`0x37DCD4` 计数、没有 record score 直读。**"#2 前 fill 真的跑过" 不能直接证**；但能说：**在 #2 的 scan 仍工作的前提下，record 表唯一能被改写的路径是 fill（或换到一个之前 fill 过的槽）** → "某次以全 invalid s16 为输入的 fill 存在" 是解释 accept 13→0 的当前**唯一自洽机制**。
20. **◇ 是不是 H3**：cg60e 是**观察级**"valid 13 → valid 0"的覆盖例；但它发生在 **G3 极度贫瘠**（26 nb7c/85 s）的 preview。**最省事的解释 = M1**：中间某次 cold job 的 gate 整块 all-fail（在该 preview 是常态）→ 新 snapshot 全 0x7FFF → fill 全 reset → skip_score 100%。**不能外推 a1rt**（a1rt 的 nb7c=623,556，不是 G3 贫瘠型），也**不能区分 M1/M2**（cg 没有 sb 站、没有 W02/DTO 读）。
21. **◇ 另一个旧例（不同 boot，但同机制）**：`goodfill` 窗（00:31:45）slot4 表 1 有 25 个 valid；到 00:33 `[S+0xC0]` 变 slot9、表 1 全 0x00FF（`offline_slot_switch_20261218` §1.3/§4.1）。⇒ **表确实会从有 valid 变全 0x00FF，且可以换槽**；cg60e 的 (b) 换槽并非臆想（但那是另一 boot，○ 不可当 cg60e 证据）。

### C. 下一枪（§5，机制针对性）
22. **P0 站**：`0x37AF4C`（status hist，cold 必须 >0）｜`0x379AF4`/`0x37B02C`（entry）｜`0x37A3FC`（sbblk + **每块 valid 增量** → `sb_zblk`、`sb_tailz`；**每块 Σw11 增量**；**每块 Δnb7c**）｜`0x37A7AC`（eval + w11 hist）｜`0x37AB80`/`0x37A7EC`（valid/invalid s16 写）｜**`0x37AE10`（或 `0x37AD38` 入口）→ SP_INV**（新）｜`0x37C400` FILL｜`0x37C97C` FILLV｜`0x37DCD4` CIN / `0x37DD24` NOFIND。
23. **P0 直读**：**block1 的 s16（`PD_CTX[slot]+0xC728`，779×i16）+ u32（`+0xCD40`）+ flags/ROI**（仍最大盲点）｜`W+0x5C03` 字节（`0x4_0F875C03`）与 `W+0x5C02`｜5 个 DTO 槽的 `+0xA074`、`+0xA07E`（抽 4 phase 采样）。
24. **判据速查**：
    - `cold>0 ∧ eval>0 ∧ Σw11≈0` → **M1**（gate 整块 all-fail；看该 job 的 `g3p/nb7c` 是否=0、`0x37A7EC` 是否=eval）——若该块 `Δnb7c=0` 即 M1 成立；
    - `eval>0 ∧ w11>0 ∧ valid_wr>0` 而末表仍全 0x7FFF，且 **`0x37AE10>0`** → **M2 特殊支**（再读 `W+0x5C03 bit0=1 ∧ DTO+0xA074≠0`）；
    - `0x37AE10=0 ∧ 0x37A7EC<eval` 或 末块 `eval<779` → **M3**（未写/ROI 局部/旧值）；
    - `sbfn=0（已确认装）` 或 `cold=0` → H1；
    - `fill_valid>0 ∧ accept=0` → 不是 H3（槽/arg10/ROI）。
25. **`0x37AD28` 特殊支的专用判据**：若下一枪采到 `W+0x5C03 bit0=1` 且 `DTO+0xA074` 常见非 0，则 **M2 必须单列**；若 `bit0=0`（13:37 live 是 0），M2 直接关掉，余下 M1/M3。`SP_INV>0` 是 M2 的充分证据；`SP_INV=0` 才可排除 M2。
26. **不要做**：不要再用"`0.9232^779≈0`"否 H3（独立性已被 w11 过散 1.40× 否掉；见 quant）；不要把 `0x37A7EC` 当唯一 0x7FFF 写者（还有 `0x37AE10`）；不要把"空 DTO"当 H3 机制；不要只读 block0。

---

## 1. stage B 的 invalid 判据 / 写点 / 有没有预填（逐指令复核）

### 1.1 `0x379AE0` 的三段（◆，本轮重读）

| 段 | 入口 | 做什么 | 是否写 s16/u32 |
|---|---|---|---|
| stage A | `0x379C50–0x37A22C` | 读 DTO 头/recval/hdr；调 `0x790DB0/0x790DC0/0x790420`；写暂存图 `0x15C85810`（`+0x618` u32 / `+0x1244` u16） | 否 |
| stage B（主 eval） | `0x37A3FC–0x37A9E0` | 按 flag/ROI 对每 face 逐格：读 4 phase 的 plane0/plane1 → 排序/选相 → 判 invalid/valid → 写 s16/u32 → 边界补/ROI 回写 | **是** |
| stage C | `0x37A25C–0x37A3E4` | `memset(block+0x1254,0,0x30B)`；按 plane2 非零 → 4-bit 位表 | 只写位表 |
| 收尾 | `0x37A288–0x37A2C4` | `DTO+0xA074`/`W+0x5C03` 门 → 可能进 `0x37AD28` 特殊支；随后 `[sp+0xf8]=u16` 写 `DTO+0xDF7C`，清 `block0+4`/`block1+4` | 特殊支写 s16/u32 |

- `0x379AE0` 的入口：`x0=[sp+...]` `x1` `x2=PD_CTX[slot]+8`（`x21`），`x30=face*0x281C`，`x28` 在 face 循环后=block 基。
- **`w11` 循环（0x37A530–0x37A574，◆）**：

  ```
  37a520: add w3, w19, w15             ; w3 = 180*row + col + 2  (w19 = 0x8b*row0+2)
  37a530: add x1, x30, w3, uxtw        ; x1 = face*0x281C + idx
  37a534: add x1, x21, x1, lsl #1
  37a538: ldrh w4, [x1, #0x14]         ; plane0
  37a548: cmp  w4, w25 (0x7FFF)
  37a54c: b.eq  0x37A568               ; ==0x7FFF → 不计数
  37a550: add  w11, w11, #1            ; 否则 w11++
  37a568: add  w3, w3, #0x2D           ; 下一 phase（+45）
  37a570: cmp  x0, #8 ; b.ne
  ```
  `w14` 同循环里：plane0 有效时 `ldrh w1,[x1,#0x1ACC]`（plane1）；`cmp w1,#0xC7` → `hi` 才 `w14++`。
- **判据（0x37A7AC–0x37A7D4，◆）**：

  ```
  37a7ac: cbnz w14, 37a7c0
  37a7b4: ldrb w1, [sp+0x12a + x20]   ; R = recval[face]&0xff
  37a7b8: cmp w1,#2 ; b.hi 37a7d4     ; (w14==0 ∧ R>2) → invalid
  37a7c0: cmp w11,#1 ; b.eq 37aba0
  37a7c8: cmp w11,#0 ; ccmp w3,#0,#4,ne ; b.ne 37aae4   ; w11>=2 ∧ w3!=0 → valid
  37a7d4: mov w0,w15 ; mov w3,#0x7fff
  37a7ec: strh w3,[x1,#4]             ; s16 = 0x7FFF
  37a800: mov w1,#3
  37a804: str  w1,[x0,#0xc]           ; u32 = 3
  ```
  - `0x37A7D8 w3=0x7FFF` → `0x37A7EC strh w3,[x1,#4]`：`x1 = x21 + 2*(face*0xC36 + idx + 0x5758) + 4` = **`block+0x10 + 2*(face*0xC36+idx)`**（`x26=0x5758`；`[sp+0x88]=face*0xC36`）。
  - `0x37A804 str w1,[x0,#0xc]`：`x0 = x21 + 4*(face*0x61B + idx + 0x2D30) + 0xC` = **`block+0x628 + 4*(face*0x61B+idx)`**（`w27=0x2D30`；`[sp+0x90]=face*0x61B`）。值=3。
  - Valid：`0x37AB80 strh w0,[x3,#4]` 同址；u32：`0x37AB98` 写 0（`w6>0xC7`）、`0x37ABBC` 写 1、`0x37AC30` 写 2。
  - 这里 `idx` 是 **`row*41+col`（0..778）**（非 plane 的 180 步长索引）；plane0 的 4-phase 索引是 `w3=180*row+col+2+45b`。
- **化简（◆，沿用 stageb 报告并复核）**：`R` 只有 0/2；`w3==0 ⇔ w11==0`。⇒ **block0（R=0）**：invalid ⇔ `w11==0`（即 4 phase 全 0x7FFF）；**block1（R=2）**：invalid ⇔ `w11≤1`。
- **没有预填**：`0x379AE0` 里 `bl memset` 只有 `0x37A2F8`（size 0x30B）与 `0x37AD38`（size 0x30B）两处（disasm 里其余 `bl` 是 `0x790DB0/0x790DC0/0x790420/0x10a4` 等，位于 stage A / 拷贝）；对 `block+0x10` 或 `block+0x628` 没有 memset。
- **不会被打断**：`0x37A520–0x37A818` 的 eval 循环内 0 个 `bl`（只有条件分支与纯算术）⇒ 不存在"中途退出的 stage B 留下全 0x7FFF"。

### 1.2 gate 的 0x7FFF 写点 ↔ 什么条件下四 phase 全 0x7FFF（◆）

`0x714820` 的写点（本轮 capstone 复核，全部 `strh w23/w15,[x0,#0x14]`，`x0=DTO+2*(face*0x281C+idx)+0x14` → 与 stage B 读的 plane0 同一地址）：

| 写点 | 值 | 进入条件（化简） |
|---|---|---|
| `0x714AB8` | `0x7FFF` | **early fail**：range / w27 未过（`0x714AA8–0x714AB4` 的 v8/v12 比较；`b.lo 0x714AAD8` 才继续，否则落 0x714AB8） |
| `0x714BB8` | `0x7FFF` | **generic fail**：G3 fail（w16≤150 等，`0x714B08 b.hs`）、vA≥vE（`0x714B2C/30`）、vC≥v10（`0x714B44/48`）、以及 delta 之后 v6 终门 fail（`0x714B78 b.ls`） |
| `0x714BC4` | `0x7FFF` + plane2=1 | **pathA**：`x4[0x26]!=0`（`0x714B10 cbz` 后 `0x714B1C/20` 的 v6 比较 `b.ls`）→ 结构死（x4[0x26] 无写者） |
| `0x714C2C` | `0x7FFF` + plane2=1 | **pathB**：delta 段 → `0x714BE0–0x714C20` 的 t 内层命中（`v10>t ∨ vE>t`）→ `0x714C28` pathB |
| `0x714B7C` / `0x714B88` | **valid** `w15` | 正常 valid（v6 过 / `x4[0x26]!=0` 旁路 / **`x4[0x25]!=0` 的 w11 捷径** `0x714AA4 cbnz w11` 直跳 `0x714B88`） |
| `0x714AA0` | plane2=0 | 每个 element 入口先清 plane2 |
| `0x714A98` | plane1 | `w16 = v0*100/v2` |

- 所以**一格 4 phase 全 0x7FFF** 的充要条件（R∈{0,2} 且 pathA 死）是：**4 个 phase 都在 `0x714AB8`/`0x714BB8`/`0x714C2C` 三条 fail 写点之一**（都失败，或 pathB 命中）。
- **让整块 779 格全这样** = 该 job 的 4×779 个 element **全部** fail 同一道或各自 fail（frame 级 all-fail）。`w16>150` 的 G3 门最容易"整帧塌"（cg60e preview 的 `g3p/w27p=2.27e−6` 就是一例）；range/w27、v6、t 内层同理。
- **不会被算成 w11==0 的两种情形（重要）**：`flag==0`（gate 连 element 循环都没进 → plane0 仍是 DTO memset 的 0 → w11=4 → 走 valid；且 stage B 的 `0x37A3F8 cbz w22` 会**跳过整个 face**，那这块保留旧值）；`count==0`（`0x714A34 ldrh w1,[x5]; cbz → 0x714BA0` 跳过 element 循环 → DTO plane0=0 → w11=4 → valid）。
  - 也就是说：**"gate 没写" ≠ "全 0x7FFF"**；"gate 写失败" 才是。想用"空 DTO/没跑"解释全 invalid 会得到相反结果（valid）。

---

## 2. H3 的量化：从"格级 iid"换成"job/块级异质"（◆读数 + ◇模型）

### 2.1 a1rt 的 50 ms nb7c 增量（◆，本轮新算，`pdmulti_60p_a1rt.txt`）

| 段 | 行 | n | Δnb7c mean | sd | **var/mean** | Δw27p mean | corr(Δw27p,Δnb7c) |
|---|---:|---:|---:|---:|---:|---:|---:|
| preview-A | 1–228 | 228 | **247.6** | 79.2 | **25.36** | 6,960.7 | 0.781 |
| preview-B | 721–2199 | 1,479 | **166.2** | 58.9 | **20.88** | 7,452.1 | 0.740 |

- **Poisson 的话 var/mean=1**；实测 20–25×。50 ms 桶按 nelem≈w27p/0.35 ÷ 6688 ≈ **3 job/桶** ⇒ 单 job 的 dispersion index 仍是 ~21。**块间/帧间强异质**（大帧给多、小帧给极少）——这比"格级 iid + ICC=0.135"更贴近 H3 要的"整块"尺度。
- **负二项粗估**（◇）：以 preview-B 的 μ≈55–80/块、r=μ²/(σ²−μ)≈2.6–3.4 → `P(一块 nb7c=0) ≈ 1.7×10⁻⁵ – 2.1×10⁻⁴`；`P(≤4)≈4×10⁻³`。a1rt 110 s ≈ **7,800–12,800 job**（w27p 21.94M ÷ nelem 比 ÷ 6688）→ **期望每窗 ~0.2–2 个零-nb7c job（= 天然全 invalid 块）**。
- 这解释了为什么"全 invalid 块"**可以**在 a1rt 出现（10⁻⁴–10⁻³/块 量级），远不是 `(0.9232)^779≈10⁻²⁷`。**但它没说"最后一块"一定是**：最后一块中 0-nb7c 的概率仍是 10⁻³ 级（除非"最后"有别的机制偏置）。⇒ 仍然要下一枪的 **per-block** 计数（`sb_zblk`/`sb_tailz`）裁决。
- 与 quant 的 β-binomial 口径的区别：quant 用 pooled w11 的 phase 级 ICC 当 block 级外推 → 8.8%；本节的 NB 是用 **job 级（50 ms）nb7c 增量的过散**直接说明"块级异质存在"（不是从 cell 外推）。两套都是 ◇ 模型，**不能互相证明**；但都指向同一结论：H3 在量级上可行。
- **注意**：a1rt 的 `nb7c` 是 preview-A/B 累计（录窗冻结）；**不能**把 50 ms 增量当"每 job valid 数"（中间还隔 stage B 的 w11/w3/选相、fill 的 ROI/u32 等）。

### 2.2 `w11` 的过散（◆，引 quant）与"该看什么"

- sb 窗 `w11 hist [203470,43011,13211,2578,452]`、mean=0.3006、Var=0.3903、二项零假设 Var=0.2780 → **1.404×**，ICC_phase≈0.135。⇒ 4 phase 不独立；但这是 **cell 内 4 phase** 的尺度，**不能**直接拿来算 block 级 P0。
- 真正要测的是：`Y_b`（每块 valid 数）的分布（`sb_zblk`、`sb_tailz`、per-block Σw11）。quant §5 的下一枪判据仍然有效，本节只是换了一个（job 级）理由说明 H3 不荒谬。

---

## 3. 机制清单（H3 的可行形式）

| # | 机制 | 静态能否 | 与 a1rt 已观测（block0 779×0x7FFF、u32 全 3；accept=0） | 如何判 |
|---:|---|---|---|---|
| **M1** | **该 job 的 gate 整块 all-fail**（4×779 个 element 全走 0x714AB8/0x714BB8/0x714C2C）→ 每个 phase plane0=0x7FFF → 每格 w11=0 → `0x37A7EC` 全写 0x7FFF、`0x37A804` 全写 3 | **✓**（cg60e preview = G3 贫瘠的实证） | ✓（block0；block1 还要 w11≤1） | `cold>0 ∧ sb_valid_n>0 ∧ 末块 Σw11=0 ∧ Δnb7c=0 ∧ 0x37AE10=0` → M1 |
| **M2** | **0x37AD28 特殊支**（不看 gate）：`DTO+0xA074≠0 ∧ W+0x5C03 bit0=1 ∧ flag0≠0 ∧ recval0&0xff==0` → 4-phase `u8[0xA07E]` 和>2 的格写 0x7FFF/3（**只 block0**） | **◇ 可**（条件门清楚；`W+0x5C03 bit0` 13:37 live=0，a1rt ○） | ✓ block0 可；但 block1 未覆盖 → 仍需 block1 也 invalid/ROI 空才 accept=0 | `0x37AE10>0`（或 0x37AD38 入口>0）→ M2；再读 `W+0x5C03`/`0xA074` |
| **M3** | **最后一块没被写**：face `flag=0`（stage B 跳过）、ROI 空（`0x37A464 b.ge`）、最后一次是 hot（`status[0]≠0`，不调 stage B）→ 保留旧 0x7FFF | ✓（静态可行） | ✓ 若更早某次把块写成全 invalid 后不再写 | `eval` 计数 < 779×块数 / `sbfn` 有但 eval 小 / `status` hist 有 hot / flags=0 / ROI=0 |
| **M4** | 空/零 DTO（收尾/flush 用空 DTO 跑 stage B） | **✗ 静态排除** | ✗：zero DTO → w11=4、w3=4 → **valid** | —（空 DTO 反而产 valid） |
| **M5** | 地址/face/offset 错位（stage B 读的 plane0 不是 gate 写的那块） | **✗ 静态排除** | ✗：逐指令同址同 face 同 stride | — |
| **M6** | stage B 中途断（先整块 0x7FFF 再填） | **✗** | ✗：无预填、循环内无 BL | — |
| **M7** | block1 的 invalid 规则更宽（w11≤1）→ block1 全 invalid 比 block0 容易 | ✓ | a1rt block1 **未读（○）**；若 block1 有 valid → fill 表2 → pass1 accept | 必须同读 block1 s16/u32/flags/ROI |
| **M8** | 旧 valid 被后一次 cold 覆盖（H3 的 umbrella：last-write-wins） | ✓ | ✓ | 需 valid_wr 时序 + per-block 计数 |

- **M1 的细节**：gate 的 4 个 phase 是同一 job 同一帧的 4 个 element；"全 fail"是 frame 级的事件（例：整帧 w16≤150），或 4 个 phase 各自 fail 但都 fail。**没有任何"一次性把 4 phase 都置 0x7FFF"的指令**——只能逐 element 写失败。
- **M2 的细节**：`0x37AD28` 前还会 `memset(block0+0x155F,0,0x30B)`（第二张表）。第二张表**不是** s16。它只写 block0。`w21` 在入口恒=1（stage C 的 face 计数收尾）。`DTO+0xA07E` 是 0x714C50（PBLM 结果归约，**在 gate 之前**）写的 element 级字节图（45×76，每 element 1 B；`0x714F18` 先清零，`0x714DDC/0x714E60` 等写 1）；`DTO+0xA074` 只有 `0x714E60` 置 1（0x714D14 置 0）。**0x714C50 是否成功（0xA074=1）的条件**：`job0x260+0x230 != 0` 后进 switch（`job0x260+0x1ac`）；一轮计算命中才置 1（○ 未拆到底）。
- **M3 的细节**：若是 hot 路径，`0x37AF10` 不调 `0x379AE0`，不改 block0（只改 `PD_CTX[slot][0]=0x100|code` 并回写 block1→DTO，现已更正方向）。所以"最后一次是 hot"会让 block 停在更早的 cold 结果；若更早的 cold 是全 invalid，就"看起来像 H3"。
- **M2 只可能解释 block0**；a1rt accept=0 还要求 block1 也在 scan 区无 valid（或 block1 ROI 空 / flag1=0）。**block1 未读仍是最大盲点**（quant §4.2 的同一结论）。

---

## 4. cg60e 两窗的复习（旧数据能给出什么 / 给不出什么）

### 4.1 事实表（◆ 直读；两窗均为"洞清零后的 8 s 增量"）

| | `#1` 22:36:39–47 | `#2` 22:38:5x–39:12 | 变化 |
|---|---:|---:|---|
| y1_n | 420 | 421 | 同 |
| s78 | **0:420（main）** | **5:421** | 唯一实质 |
| state | 0:420 | 8:421 | 果 |
| s98 / s8c / s4c / sa4 | 3 / 5 / 0 / 0 | 3 / 5 / 0 / 0 | 同 |
| GATE 7 项 | 全 0 | 全 0 | 同（录制段） |
| scan_total | 81,480 = 194×420 | 81,674 = 194×421 | 同形 |
| skip_score | 76,020（93.3%）=181×Y1 | **81,674（100%）=194×Y1** | 从 13 filled 变 0 |
| skip_u32 | 0 | 0 | 同 |
| **accept** | **5,460 = 13×420** | **0** | 唯一实质 |
| pick_nn / pick_null | 420 / 1,260 | 0 / 1,684 | |
| e390 / call / commit(cmd9) / s16_n | 480 / 420 / 0 / 420 | 481 / 0 / 0 / 0 | |
| 22:33 console | `accept=0, s16_n=0`（w27p=17.16M, nb7c=26 已记） | | |

- `#1` 的 `13/Y1` 恒 420 拍 → record 表从第一拍到最后一拍是一种状态；`#2` 的 `194/Y1` 扫描全部落在 unfilled（score=0x00FF）上。`skip_score 100%` ≡ record+0xC>0x3C ≡ 未 fill（fill 写出的 score 必被 clamp 到 0..60）。
- 22:38:10 console（#1→#2 之间）：`state=0 s78=6 s98=2 D0=9822 B0=9822 s74=0xFF800000 s38=9182 A4=0 B4=1 BF=21`（uptime 1025.13）——`0x38A200` reset packet（不写 record）；`D0` 在 #1 从 ~41,900 → 9,822（A8）。
- 转录确认：**无 reboot/重装/改设置**；`#1`/`#2` 前都把洞清零；22:33→22:36 "什么都没做"；22:36:47→22:38:10 停录空闲（user 只等），22:38:10 只读，然后重新开录。

### 4.2 `w27p=0 时怎么会有 commit/fill？`

- **不是同一窗**：`w27p=0` 是 8 s **rec-only** 窗的读数（洞在录制中清零 + 录制段 eSM42→SDM18 不产 PD）。**fill/commit 发生在停录后的 preview 段（eSM46→SDM10）**——22:33 console 窗（含 85 s preview）的 `w27p=17,162,477 → g3p 39 → nb7c 26` 就是 preview 有 gate 活动的直接证据。
- 录制段 `/accept` 冻结（13×420）与"录制段不产新 snapshot → 无新 AC → commit dedup → fill 不跑"自洽。**停录后 preview 恢复**：新 cold job → `0x37AF10` cold → snapshot → 下一次事件泵 commit → `0x37C400` fill（`P+0xAC` 新 AC → 不走 dedup，`0x37DCE4`）。
- 所以 "w27p=0 时有 commit/fill" 的答案是：**没有，也不需要**；fill 在窗口外的 preview 段发生。22:33:02→22:36:39 的 `accept 0→13` 已证 preview 会产生 fill；22:36:47→#2 的 `13→0` 同理。

### 4.3 `#2` 前有没有 fill？——逻辑收紧（◆ 新）

- **`#2` 的 `scan=81,674=194×421>0` ⇒ `0x380FB0` 被调 4 次/Y1 ⇒ R=[S+0xC0]≠0 且 `byte0[R]=1`**：
  - `0x389ad4 bl 0x388310` → `0x3883f8 ldr x0,[S+0xC0]` → `0x381d90` → `0x3820dc cbz x8`（R=0 直接跳过 `0x380fb0`）→ `0x3820e4 ldrb w0,[x8]; cbz w0`（byte0=0 也跳过）。
  - 而 `byte0=1` 的唯一写点是 `0x37DDF8`（commit 内、`0x37DDC0 bl 0x37C400` **之后**）。
  ⇒ **#2 的 record 表是从一个「已 commit 的槽」读的**（`byte0=1`）→ 排除 `0x37D310` 全表 init（会全清 byte0 → S+0xC0=0 → scan 不涨）以及"换到未 commit 的新槽"（byte0=0 → lookup 返 0 → scan 不涨）。（前提：这 194×421 的 scan 来自 `0x389390→0x388310→0x381d90` 主路——#1/#2 的 4 次/Y1、`e390`≈60/s 与 `#1` 的 4×out-record 形状支持；0x382c38 那条 B 路不计。）
- 剩下的两条：**(a) 同槽新一次 `0x37C400` fill**（reset 全表 → s16 全 0x7FFF → 全部留 0x00FF）；**(b) lookup 换到另一个 `byte0=1` 但上次 fill 已全 invalid 的槽**。两者都需要**此前存在过一次"snapshot 的 s16 全 0x7FFF 的 fill"**。
- **不能直接证"#2 前 fill 跑过"**：○ 无 `0x37C400`/`0x37DCD4` 计数、无 `S+0xC0`、无 record hist；若 (b) 换槽，fill 也可能发生在更早。**但 (a)/(b) 共同的必要件（全 invalid 的 fill 快照）已由"#2 scan 仍 194/Y1"锁定**——它是唯一能让 record 在"既有 scan、又全 0xFF"之间自洽的路径。
- **"何时"**：只能是 (22:36:47 停录 → #2 第一次 scan) 之间；22:38:10 的 reset 只是 `0x38A200`（不写 record），不是清表。**"哪个 slot"** = ○（未采）；如果 (a) 则同槽，如果 (b) 则不同槽（goodfill 窗 slot4→9 的换槽已证会发生，但那是另一个 boot）。

### 4.4 对 H3 的含义（◇）

- cg60e 的 **preview 是"G3 极度贫瘠"**：`w27p 17.16M → nb7c 26`（85 s）、`g3p/w27p=2.27e−6`、`nb7c/w27p=1.51e−6`；按 `w27p/nelem` 0.256–0.419 → **~6,100–10,000 job** ⇒ **~0.003–0.004 nb7c/job** ⇒ 该 preview 里**大多数 job 的 gate 整块 all-fail 是常态**。这给 **M1** 提供了"非罕见"的实证；cg60e 的 `13→0` 用 M1 最省事（中间某次 cold job 全 fail → 全 invalid snapshot → fill 全 reset）。
- **但不能把 cg60e 当 a1rt 的直接证据**：a1rt preview 的 nb7c 623,556、w27p 21.94M（nb7c/w27p 2.84e−5，比 cg60e 高 ~19×；`g3p/w27p` 3.35% vs 2.27e−6，高 ~1.5 万倍）→ **a1rt 不是 G3 贫瘠型**。a1rt 的 "全 invalid" 要另外的解释（M1 的 frame 级 bad-job 只是其中一途；M2 特殊支也未排除）。
- cg60e 也**不能区分 M1/M2**（无 sb 站、无 W02/0xA074）；cg60e 的 M2 还要求 `W+0x5C03 bit0=1`（13:37 live 0,0）——未采。

---

## 5. 下一枪：机制针对性的计数/读数/判据

> 与 quant §5 的 P0 表基本一致；本节只列**新增/修改**（M1/M2 的判别），其余照 quant 执行。

### 5.1 站（file）——按 M1/M2 判别力

| 代号 | 站 | 计什么 | 判什么 |
|---|---|---|---|
| **SBZ** | `0x37A3FC`（每 face-block 入口） | 块计数 + **每块 valid 增量**（req: 在 0x37AB80/0x37A7EC 累计 `sb_valid_n` 后，在入口取差）→ `sb_zblk`, `sb_tailz`；**每块 Σw11 增量**；**每块 Δnb7c**（读 `0x714B7C` 的全局计数） | `tailz≥2 ∧ 末块 Σw11=0 ∧ Δnb7c=0` → **M1**；`Δnb7c>0 ∧ Σw11>0` 而末表全 0x7FFF → 看 SP_INV |
| **S16I/S16V** | `0x37A7EC` / `0x37AB80` | invalid/valid s16 写次数 | 应 = `sb_inv_n` / `sb_valid_n`；末块 invalid_wr==eval(779) 才 M1 |
| **SP_INV**（新） | `0x37AE10`（w10=0x7FFF 的 strh）或 `0x37AD38`（特殊支 memset 入口） | **特殊支 invalid 写次数 / 进入次数** | `SP_INV>0` ⇒ **M2 实证**；`SP_INV=0` 才可排 M2。若只装 0x37AD38：≥1 说明支路跑了（不一定有命中） |
| **COLDH** | `0x37AF4C` | `status[0]` 0..8+other 直方图（cold=0 才 stage B） | cold=0 → H1；cold>0 → 看 SBZ |
| **SBFN** | `0x379AF4`（批 C **确认已装**）或 `0x37B02C` | sb entry / sb call | 应 = cold（验证） |
| **FILL/FILLV** | `0x37C400` 入口 / `0x37C97C` | fill 次数 / valid 格累计 | FILL>0 ∧ FILLV=0 ⇒ fill 在跑、读到的 s16 全 invalid → 回 stage B；FILL>0 ∧ FILLV>0 ∧ accept=0 → 槽/ROI |
| **CIN/NOFIND** | `0x37DCD4` / `0x37DD24` | commit 入口 / 16 槽 no-match | dedup = CIN−NOFIND−FILL |
| **W03/DTO74**（新，可选） | `0x37A288`（读 `[DTO+0xA074]` 后的分支）或 `0x37A2A0` | `DTO+0xA074!=0` 计数 / `W+0x5C03 bit0=1` 计数 | 两者都 >0 才有 M2 的土壤；与 SP_INV 对照 |

- **per-block 计数是核心**：quant §5 的 `sb_zblk`、`sb_tailz` 已有；本轮补 **per-block Δnb7c**（把 M1 的"该 job gate 无 valid"钉死）和 **per-block Σw11**（区分 w11==0 vs w11 被别条规则杀）。
- **`Δnb7c` 怎么算**：`0x714B7C` 的 nb7c 是全局累计；在 `0x37A3FC` 入口（或 `0x379AF4`）读它并减去上次值 → 该块处理前（=该 job）的 nb7c。`nb7c` 是两 face 合计；必要时按块读 face 归属（`x20` 是 face，`0x37A3FC` 处可取）。

### 5.2 同 boot 直读（不改 probe，立刻；quant §5.3 之外的新增）

| 读什么 | 地址 | 判据 |
|---|---|---|
| **`W+0x5C03`（W02 byte1）** | `0x4_0F875C03`（u8）；`W+0x5C02` 也读 | bit0=1 ⇒ M2 可能；=0 ⇒ **M2 关**（13:37 live W02[0..1]=0,0） |
| **5 个 DTO 槽 `+0xA074` / `+0xA07E`** | `0x17180180+i*0xE2B0 + 0xA074`；`+0xA07E` 抽 4 phase 字节（− 首尾/中段） | 若 `0xA074` 常见非 0 且 0xA07E 很密（sum>2 多数格）→ M2 可产生大面积 invalid；若常见 0 → M2 dormant |
| **block1 全量** | `PD_CTX[slot]+0xC728`（s16 1558 B）、`+0xCD40`（u32 3116 B） | **n_valid>0 ⇒ a1rt 的 H3 作为"整表全 invalid"不成立**（fill 会写表 2、pass1 可能 accept） |
| flags/ROI | `PD_CTX[slot]+0xADE8..+0xADF4`；block0/1 头 `+5..+8` | `flag0/1`；ROI 是否 (0,0,41,19)（ROI=空 → fill 0 行） |

### 5.3 预注册判据（本轮增量；quant §5.2 的 1–9 条仍有效）

| 观测 | 判定 |
|---|---|
| `cold>0 ∧ sb_eval>0 ∧ sb_valid_n>0 ∧ sb_zblk>0 ∧ sb_tailz≥2 ∧ 末表 block0+block1 n_valid=0 ∧ FILLV=0` | **H3 ✓**（quant 原判据） |
| 上述 + **末块 Σw11=0 ∧ 末块 Δnb7c=0 ∧ SP_INV=0** | **M1**（gate 整块 all-fail）——最省事 |
| 上述 + **末块 Σw11>0 ∧ SP_INV>0**（`0x37AE10`）∧ `W+0x5C03 bit0=1` ∧ `DTO+0xA074≠0` | **M2**（特殊支覆盖）；此时 `0x37A7EC` 的 invalid 数 < 779×块数 |
| `0x37AE10=0 ∧ 末块 Σw11=0` 但 **Δnb7c>0** | 不是 M1/M2 → 查 `w14`/`R`（w11==1∧R≠0 等）或读回/计数器 |
| 末块 `eval<779` 或 `SBFN` 有但 `sbblk` 不足 / `status` hot / flag=0 / ROI=0 | **M3**（没被写；旧 0x7FFF） |
| `sb_zblk=0` | H3 ✗（窗内无 0-valid 块） |
| `FILLV>0 ∧ accept=0` | 不是 H3（槽/arg10/ROI） |
| `block1 n_valid>0` | **"两张表全 invalid"不成立** → 回 fill/scan 侧 |
| `W+0x5C03 bit0=0` ∧ `SP_INV=0` | M2 关；只需 M1/M3 |

### 5.4 建议的最小包（预算 ~200–260 B，砍 7 gate 门）

`COLDH(0x37AF4C)` + `SBFN(0x379AF4)` + `SBZ(0x37A3FC, 带 per-block valid/Σw11/Δnb7c)` + `S16V(0x37AB80)` + `S16I(0x37A7EC)` + **`SP_INV(0x37AE10)`** + `FILL(0x37C400)` + `FILLV(0x37C97C)` + `CIN(0x37DCD4)` + `NOFIND(0x37DD24)`。
（并：`W+0x5C03`/`DTO+0xA074` 位读；同 boot 读 block0+block1。）

---

## 6. 复核要点（复算/引据）

```text
# 1) 0x37A7EC / 0x37A804 地址（capstone 直读）
#    0x37a4d8: mov w0,w20; mul x1,x0,#0xC36; str x1,[sp,#0x88]   ; face*0xC36
#    0x37a4e4: mov x1,#0x61b ; 0x37a4e8: mul x0,x0,x1; str [sp,#0x90]; face*0x61B
#    0x37a7d4: mov w0,w15 (idx=row*41+col); 0x37a7d8: w3=0x7fff
#    0x37a7dc..: x1=[sp+0x88]+w0; +x26=0x5758; x21+...lsl1; strh [x1,#4]
#      ⇒ x21+0xAEB4+2*(face*0xC36+idx) = block0+0x10+2idx
#    0x37a7f0..0x37a804: x0=x21+4*(face*0x61B+idx+0x2d30)+0xC ⇒ block0+0x628+4idx, 值 3
# 2) 唯一 BL 进入 0x379AE0 = 0x37B02C；唯一 0x37AF10 字面量 = 0x37B628；
#    0x37B240 调用者 = 0x93A0E0 / 0x38A5BC。无 flush/收尾入口。
# 3) 0x379AE0 内 memset: 0x37A2F8 (block+0xC0F8 → block0+0x1254, 0x30B)、
#    0x37AD38 (block0+0x155F, 0x30B)。无 s16/u32 memset。
# 4) special path gates:
#    0x37A288 ldr x0,[sp,#0xc8]=x28+0xA000; 0x37a28c ldrb [x0,#0x74]=DTO+0xA074
#    0x37A290 cbz → skip; 0x37A29c ldr x0,[ctx+0x818]=W02; 0x37a2a0 ldrb [x0,#1]=W+0x5C03;
#    0x37A2A4 tbnz #0 → 0x37AD28
#    0x37AD40 ldrb [DTO+0xADE0](flag0)!=0; 0x37AD4C ldr [x28+0xADE4] & 0xff == 0 (recval0)
#    0x37AD58.. LDRB [DTO+0xA07E + w0], w0=180r+col+2(+45b); sum>2 → 0x37AE10 s16=7fff/0x37AE24 u32=3
# 5) 0x8BC0D0: 0x8bc150-0x8bc178 memset(x25+w22*0xE2B0,0,0xE2B0); w22=[x0+0x194] (0..4)
# 6) cg60e: 50ms Δnb7c stats (a1rt) preview-A n=228 mean=247.6 sd=79.2 var/mean=25.36;
#    preview-B n=1479 mean=166.2 sd=58.9 var/mean=20.88; corr(Δw27p,Δnb7c)=0.78/0.74
#    cg60e preview: w27p=17,162,477, g3p=39, v6e=nb7c=26, 85.35 s → 0.30 nb7c/s
#    job 当量 (w27p/nelem 0.256–0.419, nelem/6688): 6,100–10,000 → 0.0026–0.0043 nb7c/job
#    a1rt: w27p=21,943,800 → nelem 52.4–85.7M → job 7,834–12,815 → nb7c/job 48.7–79.6
# 7) #2 scan>0 ⇒ S+0xC0≠0 & byte0[R]=1 → 排除 0x37D310 init / 未 commit 新槽
```

- 关键引据：`offline_stageb_invalid_20261218.md`（invalid 四条件、w11/w14/w3/R、gate 写点）、`offline_h3_quant_20261218.md`（w11 过散/ICC、β-binomial、下一枪 P0）、`offline_h2_face_flag_20261218.md`（flag/ROI/face 对齐/`0x37AFB8` 方向勘误）、`offline_gate0_recording_20261217.md`（eSM42→SDM18、rec-only 0、cg60e 混窗）、`offline_record_table_20261217.md` / `offline_main1_vs_main2_20261217.md`（record 写者/commit/fill、13→0 三子机制）、`offline_coldhot_status_20261218.md`（status=0 冷、code 域）、`offline_block1_dup_20261217.md`（第二张表 +0x155F 的存在）、`offline_slot_switch_20261218.md`（slot4→9、goodfill 25→0 的另一旧例）。
- **本轮新增（相对已有报告）**：§1.2 的 gate 写点→全 0x7FFF 条件表；§3 M2 = 0x37AD28 特殊支的完整条件与行为（含 `W+0x5C03 bit0`、`DTO+0xA074`、`DTO+0xA07E` 4-phase 掩码、只写 block0）；M4/M5/M6 的静态排除（空 DTO→valid；无预填；无收尾入口）；§2 的 a1rt 50 ms nb7c 过散与 NB 粗估；§4.3 #2 scan>0 对 init/未 commit 槽的排除；§4.4 cg60e preview 的 G3 贫瘠定量（26 nb7c / 85 s）。
- **边界（○）**：a1rt 没有 cold/sbblk/eval/valid 写计数/block1/W+0x5C03/DTO+0xA074（全 ○）；M2 的两个门是 live 未知；`0xA07E` 图的内容/密度从未被读；cg60e 无 fill/S+0xC0 计数（(a)/(b) 不可分）；"最后一块"的时点（录后多久读）未知。
