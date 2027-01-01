# round11 · offline：flag0/flag1 来源与可 0 性 · face 门 · ROI 空 · H2 全子案与判据

> 2026-12-18 08:23–08:50｜子代理 `h2-face-flag`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM/DRAM；**只新建本文件** `work/round11/offline_h2_face_flag_20261218.md`，未改其它任何文件（临时脚本只在 `/tmp/h2/`）。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`；capstone 5.0.7 本轮新读 `0x37BD00–0x37BD90`、`0x714820–0x714C50`、`0x379AE0–0x37B240`、`0x37AF10–0x37B240`、`0x37DC50–0x37DE10`、`0x37C400–0x37CA40`、`0x7F26F0–0x7F2D80`、`0x89B560–0x89B880`、`0x89C0E0–0x89F200`、`0x37B240–0x37B5C0`、`0x849740` 邻域、`0x713580` 邻域）。
> 地址口径：**file** = app 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`PD_CTX=0x1_15C22500`（7 槽，步 0xE2B8）。**本文指令地址一律 file。**
> 证据级：**◆** 逐指令/逐字节/纯算术｜**◇** 控制流+读数自洽的强推断｜**○** 缺 live / 未证。
> 引据（只读）：`offline_stageb_invalid_20261218.md`、`offline_coldhot_status_20261218.md`、`offline_function_preview_pd_20261217.md`、`offline_function_commit_fill_20261217.md`、`offline_record_table_20261217.md`、`offline_a4_recval_20261217.md`、`payload_producer.md`、`offline_block1_dup_20261217.md`、`offline_block1_source_20261217.md`、`wraw_source.md`、`h3_shadow_60p.md`。

---

## 0. 一页纸（◆/◇/○，先看这 22 条）

### A. flag0/flag1 是谁、值是多少、能不能为 0

1. **◆ flag0 = `0x37BD20()`，flag1 = `0x37BD30()`，二者都是 `mov w0,#1; ret` 的常量 1 函数**：
   `0x37BD20` 原始字节 `20 00 80 52 c0 03 5f d6`（`mov w0,#1` / `ret`），`0x37BD30` 同字节。**没有分支、没有参数、无 0 出口**。`flag` 是**运行期 8 槽描述符表** `desc8=0x1_16E5B2A8` 的字段，不是 app 镜像里的静态常量表（`0x1_16E5B2A8 < 0x1_1CA36000`，不在 file 映射内；表由 `0x89C0E0` 写、`0x37B240` 读）。因此**不能从 file 里 dump 到 `desc8+0x16C` 的原始字节**；其值只能由**写者 = 常量 1** 与**既有 live 读数**定。
2. **◆ 完整写链（逐指令）**：
   `0x37BD20/30`（=1）→ `0x89B7D0/0x89B7E0` 存进 record `sp+0x174 +0x3C / +0x44`（`strb w0,[sp,#0x1b0]`、`[sp,#0x1b8]`；同块 `0x89B7D8 0x37BD40`→+0x40 recval0、`0x89B7E8 0x37BD70`→+0x48 recval1）
   → `0x89B814 bl 0x7F26F0(x0=record, x1=大结构)`；`0x7F2A8C/90 ldr w0,[x20,#0x3c]; str w0,[x19,#0xec]`，`0x7F2A9C/A0 ldr w0,[x20,#0x44]; str w0,[x19,#0xf4]`
   → `0x89C0E0` 里 `x6=sp+0x358`（=该大结构）；`0x89D110` `add x1,sp,#0x40c; mov x2,#0x5c; x0=desc8+0x134; bl 0x10a4` ⇒ 把 `struct+0xB4..+0x10F` 拷进 `desc8+0x134..+0x18F`
   ⇒ `desc8+0x16C = struct+0xEC = flag0`；`desc8+0x174 = struct+0xF4 = flag1`（同 0x5C 块里 `+0x170=recval0`、`+0x178=recval1`；`recval1=0x37BD70 → b 0x389F70` = 2）。
   （`0x8AF554/0x8AF564` 也有同构的 `0x37BD20/30` 调用，仍为常量 1；不是非 1 的来源。）
3. **◆ 读链**：`desc8+0x134..0x18F` → `0x849740@0x849938–44` `memcpy(job+0x138, desc8+0x134, 0x5c)` → `0x8BC0D0` 组 job0x260 时 `job+0x138..0x193 → job0x260+0x130..0x18B` ⇒ **`job0x260+0x168=flag0, +0x16C=recval0, +0x170=flag1, +0x174=recval1`**（**勘误**：lead 口径的“job+0x16c/170/174/178 = flag0/…” 整体早 4：`0x714864` 读的是 `ldr x1,[x19,#0x168]` → u64 写 `DTO+0xADE0/+0xADE4`；`0x71486c ldr x1,[x19,#0x170]` → `DTO+0xADE8/+0xADEC`）。
   → gate `0x714958 ldrb w0,[x8]`（x8=DTO+0xADE0，face 步 8）；stage B `0x379B4C ldrb w0,[x10]`、`0x37A230 ldrb w22,[x0]`。**全是同一个字节**。
4. **◆ 期望的 desc8 原始值**：`desc8[idx]+0x16C = 01 00 00 00`；`+0x174 = 01 00 00 00`；`+0x170 = recval0 ∈ {0,4}`；`+0x178 = 02 00 00 00`。**live 佐证**：`pdctx60_flags.raw` u32[0..3]=`[1,0,1,2]` ⇒ flag0=1 recval0=0 flag1=1 recval1=2；v95pd4 全部 sample `flag0=1/flag1=1`；`payload_producer` 的“flag0/1 恒 1”结论本轮从函数体正面复核成立。
5. **◆/◇ flag 不能为 0（除非 desc8 该 entry 从未被写过 → BSS 0）**。全镜像 capstone scan 未找到任何把 `desc8+0x16C/+0x174` 写 0 的路径：`+0x16C/+0x174` 的立即数 store 都落在别的结构体（如 `0x8A4854 strh w0,[x25,#0x16c]`），AF/desc8 写链里没有；desc8 的该字段唯一写者就是上面那条 `0x89D110` 的 `0x5c` memcpy，其源恒为 1（“没有别的 indirect 写者”=◇，本轮未穷尽所有间接指针）。**0 只可能是“该 entry 从没被 0x89C0E0 写过”的初值**。`0x89C0E0` 写表块有门（`0x89CE60 ldrb w0,[x19,#0x30]; eor w1,w0,#1; orr w20,w20,w1; cbz w20,0x89D090`，即 `ctx[0x30]==1 ∧ w20==0` 才写）——不写时 entry 保留上一次的 1。
6. **◇ 由 a1rt 的 nb7c 反推**：nb7c 只在 `0x714B7C`（`strh w15,[x0,#0x14]`）里增长，而它在 `0x714958 ldrb/ cbnz` 的 flag 门**之后**的 element 循环里。**flag==0 → 跳过该 face 整个循环（`0x714960` 前进，0x714974 返回）→ 该 face 一个 nb7c 都不产**。所以 a1rt `nb7c=623,556>0` ⇒ 至少一个 face 在某 job 的 `flag≠0` ⇒ 该 job 用的 desc8 entry 已被 0x89C0E0 写过（否则 0）⇒ 该次写把 **flag0、flag1 同时写 1**（同一 0x5C memcpy，同一次 capture）⇒ **a1rt 的 flag0=flag1=1**。**H2a（flag0=0 → face0 跳过）判死**。
7. **○ a1rt 用了哪个 desc idx，从现有 32 列反推不出**：a1rt 没有 `cam+0xCC4`、没有 `P+0x70`、没有 desc8 直读列。历轮 60p 的 `cam+0xCC4` 实读 `4/0/1/4`，30p=0（`wraw_source` §4）；a1rt 未知。**但 idx 不影响 flag**：8 个槽都走同一个写者、写同一常量 1。`S+A4=0 ⇒ recval0=0` 也不约束 idx（recval0 由 `0x37BD40` 的 `cam+0x2F4F bit2 / S+A0` 决定，与 idx 无关）。下一枪若要钉：读 `cam+0xCC4`(0x1_172BD0A4)、`Punit[0]+0x70`、`desc8[idx]+0x16C..0x178` 四字。

### B. 若 flag0=0（face0 被跳过）会看到什么 —— 与观测不一致

8. **◆ cold 路径先整块拷贝**：`0x37AFF8–0x37B014 memcpy(PD_CTX[slot]+8 ← DTO, 0xE2B0)`。block0 = `PD_CTX[slot]+0xAEAC` = `x21+0xAEA4`，对应 **DTO+0xAEA4** 起。**DTO 每次 job 被 `0x8BC0D0` `memset(DTO,0,0xE2B0)` 清 0**；全镜像扫描 `[0xAEA4,0xE2B0]` 的立即数 store：PBLM 区（0x37/0x71/0x84–0x8C 段）**0 条**，`0x714820` 最后一个 DTO 写点 ≈ `0xAE9F`、`0x713580` 头字段到 `0xAEA1`。⇒ **flag0=0 的 cold：block0 头/ s16/ u32 = 0（全 `0x0000`），不是 `0x7FFF`、不是 3**。
9. **◆ 若最后完成是 hot（status≠0）**：`0x37AF4C/50` 分支不调 `0x379AE0`，**block0 完全不动**（保留上一次 cold 的值）——这时看到什么都可能（包括上一次的 0x7FFF）。
10. **◆ 0x7FFF 与 3 是 stage B 的 invalid 写点产物**：`0x37A7EC strh 0x7FFF` s16、`0x37A804 str w1=3` u32。**观测 block0 = 779×0x7FFF + 779×3 ⇒ 必有一次 stage B face0 的 invalid 写把 779 格（41×19）走满**。`flag0=0` 的 face0 不写；`ROI 空/ W=H=0` 的循环 0 次也不写。两者都**不能直接**给出 0x7FFF/3。
11. **◆ PD_CTX 7 槽初值 = 0（BSS）**：`0x1_15C22500` 的 64-bit 字面量全镜像只 2 处（`0x37B200`、`0x37B778`，均在 0x37AF10 邻域）；无 boot/init 写者把块填 0x7FFF；`0x37B720 str wzr` 是清 status 的另一写者（静态不可达）。⇒ **boot 后 block0 s16=0x0000**；0x7FFF 只来自 stage B invalid 写（或上一轮继承）。
12. **◆ block1 若 flag1=0：同理**——cold 后 block1=DTO+0xC710 区的 0；hot 不动它；stage B 写时 flag1=0 则跳过。**但 block1 有独立的、更重要的注意点见 §E。**

### C. ROI 空、code3 与 nb7c 的先后

13. **◆ ROI 原生公式（`0x379B4C–0x379BAC`，face0 用 x8=x2+0xC=&DTO+0xC；face1 加 0x5038）**：
    ```
    W_raw = u16[DTO+0xC]     W = min(W_raw, 41)                       → block+7
    H_raw = u16[DTO+0xE]     H = (H_raw < 77) ? H_raw>>2 : 19          → block+8
    coloff= u16[DTO+0x10]    col0 = (coloff>2) ? (coloff-2)&0xff : 0    → block+5
    rowoff= u16[DTO+0x12]    row0 = (rowoff!=0) ? (rowoff>>2)&0xff : 0  → block+6
    ```
    其中 DTO+0xC..0x13 就是 `0x7149c4–0x7149ec` 写的 `W_raw/H_raw/(45−W_raw)/2/(76−H_raw)/2`（正常 45/76/0/0 → ROI=(0,0,41,19)）。
14. **◆ W/H=0 的条件（反解）**：**W=0 ⇔ W_raw=0**；**H=0 ⇔ H_raw∈{0,1,2,3}**（<77 时 `>>2`）。另有两种畸形：`H_raw≥77` → rowoff 负 → 存 u16 大数 → row0∈{0x3F,…}；`W_raw>45` → coloff 负 → col0 大。**count>0 时 W_raw、H_raw 均≥1（f0 有 `0x713B68` 的 `count==W_raw·H_raw`）⇒ W=0 不可能（W_raw=0 ⇒ count=0）；但 H_raw∈{1,2,3} 可以 count=W_raw·H_raw>0**（f1 的 W/H×count 无独立校验，见 §0-15）。
15. **◆ code 3 有两个来源，不是恰好 count≠W×H**：
    - `0x713B68`（`0x713580` 内、**调用 0x714820 之前**）：`u16[workbuf+0x49940]`(f0 count) vs `u16[+0x49944]×u16[+0x49946]`（f0 W_raw×H_raw）不等 → `0x713B70` log → `0x713B84 ldr d0,[0x714658]`=3 → status，**hot**。**在 0x714820 之前 ⇒ 该 job 一个 nb7c 都没有**。
    - `0x7149A8`（**0x714820 的 face 循环内、flag 门之后、element 循环之前**）：`ldrh w1,[x5]`（当前 face 的 count）`cmp #0xD5C; b.hi 0x714BD8` → `mov w0,#3` → `0x714978` → `0x714448 w21=3` → `0x714498 stp w21` → status=3，**hot**。`0xD5C = 3420 = 45×76`（恰好正常几何）。**face0 超限 ⇒ 该 job 无 nb7c；face1 超限是在 face0 的 element 循环跑完之后才检查 ⇒ face0 的 nb7c 已计入，job 仍 code=3 hot、stage B 不跑。**
    - **⇒ “nb7c>0 必然 cold”只在“没有 face1 超限”的前提下成立**。**H1c（count>0xD5C 的 3，尤以 face1 为甚）尚未被 nb7c 反掉**。必须在下一枪数 `0x713B70`/`0x7149A8`/`0x714BD8`（+ status 直方图）才能把 H1 完全封死。**本轮逐指令只看到 f0 的 count/W·H 在 0x713B68 被比（x2=workbuf+0x48000，读 +0x1940/+0x1944/+0x1946）；未找到 f1 的等价乘法校验（◇；f1 只受 0x7149A8 的 count≤3420 约束）**。
16. **◆ ROI 空 ⇒ 与观测矛盾（除非是“上一轮遗产”+ 最后一次不写）**：若 stage B 的 ROI H=0/W=0（或 row0≥row0+H），`0x37A464 b.ge 0x37AEBc` 会跳过 element 循环 → 该 face 一格都不写（s16 保持 DTO 0 / 上一轮值）；**不会**写出 0x7FFF/3。**所以 a1rt 的 779×0x7FFF 说明“写它的那次 stage B”的 ROI 非空（典型 41×19）**。两种自洽解释：① 该次 ROI 正常、stage B 全判 invalid（H2b/H3）；② 更早一次 cold 正常且全 invalid，之后只来 hot（block0 不动）或最后一次 ROI 空（不写）→ 看到旧 0x7FFF。
17. **◆ “ROI 空 → fill 0 行”仍然可以成立，但用的是 block1 的 ROI**：`0x37DCD0 commit` 在 `0x37DD7C–0x37DDA0` 把 **`P+0x191C+5..8`（block1 头）** 拷到 `R+0x6168..B`；`0x37C400 fill` 的 row/col 边界只读 `R+0x6168..B`（`0x37c47c ldrb [x19,#0x169/+0x16b]`=row0/H；`0x37c7d8 [..0x168/0x16a]`=col0/W），**两 face 共用这一份**。若它为 0 行 → reset 后的 record 两表保持 `0x00FF` → skip_score 100%、accept=0（与 a1rt 一致）——**但不解释 block0 的 0x7FFF**，是叠加条件。
18. **◆ stage B 的 ROI 还会被自己改写**：`0x37A98C–0x37A9E0` 在每 face 收尾时把 `[sp+0xd8]`（=`block0+5`，`0x379DA8: x28+0xAEA9`）的 col0/W 按 per-face 的 `sp+0x138+4f` 写回（`strb [x2], [x2,#2]`）。⇒ **事后读到的 block0 头 `+5/+7` 不一定=初始 ROI**（block1 头不改，仍是初始 ROI，fill 用它）。所以“ROI 空”要读 block1 头、或 DTO/初始值，不能只看 block0 头。

### D. face / block 对齐、arg10/arg11

19. **◆ stage B 写 ↔ 快照 ↔ fill 读：三套偏移逐项对齐，没有“face 反过来”**：
    - stage B 写 s16：`x21 + 0xAEB4 + 2*(face*0xC36+idx)`（x21=PD_CTX+8）= block0+0x10 / block1+0x10；u32 `x21+0xB4CC+4*(face*0x61B+idx)` = block0+0x628 / block1+0x628。
    - `0x37DC50` 快照：`memcpy(P+0xB0 ← PD_CTX[slot]+0xAEAC, 0x30D8)` → block0=P+0xB0、block1=P+0x191C；s16=P+0xC0 / P+0x192C。
    - `0x37C400 fill` 读 s16：`x22 + 0xC0 + 2*(face*0xC36+idx)`（x22=P，`0x37c9fc–0x37ca04`，`ldrsh w17,[x3,#0xC0]`）；face 变量 `w28=0→1`（`0x37ca68–0x37ca74`），`x12=face*0xC36`（`0x37c7c4–0x37c7c8`）。⇒ **face0=P+0xC0、face1=P+0x192C**，与 stage B 的 block0/block1 一字不差（✓）。
    - **arg10/arg11 只属于评分 `0x380FB0/0x381D90`，与 stage B 的 face 无关**：`A4=0` 时 desc10 行 0（`+0xC=0,+0x10=1`）⇒ pass0 `arg10=0,arg11=0`（读 block0）、pass1 `arg10=1,arg11=0`（读 **block1**，OR block0），**两趟必跑**（`0x381D90` 外层 pass 循环无早退）。s16 取 `block(arg10)+0x10+2idx`（pass1 用 block1），bit 用 `bit[arg10]|bit[arg11]`。⇒ **不存在“只读 block0、把 block1 的数据当 block0 读”的反转**；若 block1 有 valid s16，pass1 会看到、fill 也会看到。
20. **◆ 勘误（重要）：公共尾 memcpy 的方向反了**。`0x37AFB8–0x37AFDC` 实际是 **`memcpy(x0=DTO+0xC710, x1=PD_CTX[slot]+0xC718, 0x186C)`**（x0=dst、x1=src；对照 `0x37DC50` 快照 `x0=P+0xB0, x1=PD_CTX+0xAEAC` 以及 `0x37B014` `x0=PD_CTX+8, x1=DTO` 的调用约定）。
    ⇒ 这是 **block1 → DTO 的回写**（把重建好的 block1 同步回 DTO+0xC710），**不是** 旧报（`payload_producer` §1.2-6、`offline_coldhot` §3.1、`offline_stageb_invalid` §3 等）写的“DTO→block1 覆盖”。**因此：① PD_CTX block1 事后直读仍是 stage B 重建值（与 `pdctx60_block1.raw` 有数据一致）；② hot 支也不改写 block0/block1（只写 `PD_CTX[slot][0]=0x100|code`）；③ 不要再把“block1 被 DTO 零区盖掉”当 H2 子案。**
21. **◆ 快照/提交的 s16 来源**：`0x37DCD0 commit` 的文件拷贝 `R+0x61D0←P 0x3498`；`0x37C400 fill` 只信 P。`0x37DC50`（回调 A，`0x3796F4`）在公共尾 **之前** 跑。若 0x37DC50 没跑（hot），P/环槽不会更新。

### E. H2 全部子案 + 判据（下一枪）

22. **H2 子案速查表**（已观测 a1rt：block0 s16 779×0x7FFF、u32 779×3、record 两表全 0x00FF、accept=0）：

| # | 子案 | 静态可? | 与 a1rt 已观测 | 下一枪决定性读数（同 boot 直读 / 计数） |
|---:|---|---|---|---|
| **H2a** | **flag0=0**（face0 被 stage B 跳过） | **✗**（flag=0x37BD20 常量 1；无 0 写者；同写同 1） | ✗：cold 后 block0 应全 0，不是 0x7FFF；hot 则保前值 | `PD_CTX[slot]+0xADE8` flag0、`+0xADF0` flag1、`desc8[idx]+0x16C/+0x174`（期望 1/1）；`sbblk` 应=2×cold；`0x37A230` 分支计数 |
| **H2a'** | flag1=0（只 face0 被写） | ✗ 同上 | 同上 | flag1、`sbblk` |
| **H2b** | stage B **读到的 plane0 与 gate 写的不是同一组**（slot/face/时点）⇒ eval 全 w11=0 | ◇ 结构上没找到错位；只能数据裁 | ✓ 一致（invalid 写满 779 → 0x7FFF/3） | `0x37A7AC` sb_eval>0 且 `Σw11≈0`、`0x37AB80 valid_wr=0`、`0x37A7EC invalid_wr=779×…`；同拍读 `DTO+0x14`/`PD_CTX+0x1C` 前 256 u16 与 gate nb7c 归属；`cold`/`sb_entry` |
| **H2c** | **block1 有 valid、block0 全 invalid（只读 block0 的盲点）** | ◇ 可能（旧轮 face_hist=[0,953]；16:04 block0 全空/block1 351 格） | ✓ block0 本身全 inv 不矛盾；但 pass1（A4=0 必跑）与 fill 应看见 block1 → 需 H2d/H2e 叠加 | **`PD_CTX[slot]+0xC728`**（=P+0x192C / R+0x7AFC）s16 1558B 的 n_valid；`+0xCD40` u32；`+0xD96C` bit；block1 头/ROI。要读 **PD_CTX block1（本轮已证未被尾覆写）或 P 快照**——**不能**只读 block0 |
| **H2d** | **block1 ROI 空** ⇒ fill 0 行（record 全 0xFF） | ◇ 可（H_raw∈{1,2,3} 时 H=0 且 count>0 可过 0x713B68；或 H_raw≥77/ W_raw>45 的畸形） | ✓ 解释 record 全 0xFF / accept=0；**不解释** block0 0x7FFF | block1 头 `PD_CTX[slot]+0xC718+5..8`（或 P+0x191C+5..8；=R+0x6168..B）：col0,row0,W,H 是否 (0,0,41,19)；`0x37C400` fill_cnt、`0x37C97C` fill_valid、`0x37DD7C` 命中 |
| **H2e** | last-write-wins：最后一次 cold 全 invalid（H3） | ◇ 不能排除 | ✓ 一致 | `0x37AB80` valid_wr、`0x37A7EC` invalid_wr 时序；`0x37AF4C` status hist；同一 slot 的 s16 演化（`0x37A7AC` w11 直方图） |
| **H2f** | 读错 slot / 时刻：7 槽环（=ring idx），读到旧槽、或最后是 hot | ◇ | ✓ 一致 | **7× `PD_CTX[i][0]`**（0=未写 /1=cold /0x1xx=hot|code）；`0x15C8706C`(当前 slot)、`0x15C8706D`(ring idx)、`S+0xC0` slot；对 `[i][0]==1` 的槽读 block0/block1 |
| **H2g** | “公共尾把 block1 覆 0” | **✗ 已勘误**（方向相反：block1→DTO） | — | 见 §0-20 |
| **H2h** | arg10/arg11 反了 / 只读 block0 | **✗**（pass0→block0、pass1→block1|block0，两趟必跑；arg 与 face 无关） | — | desc10[S+A4] 行：`+0xC/+0x10` 是否 0/1；`0x381D90` 两趟是否都跑（pass 计数） |

**其它仍未封死的非 H2 可能（交接给 lead）**：**H1c = code 3 hot**（见 §0-15）。若下一枪 `status[0]` 直方图里 3>0 且 `0x7149A8`（或 `0x714BD8`）命中而 `0x713B70` 未命中 ⇒ face1 超限型的 hot，**不是 H2**。若 `0x713B70` 命中 ⇒ 几何 `count≠W×H`（face0，先于 gate，nb7c 不可能涨）。

---

## 1. flag 的来源链（逐指令，◆）

```
0x37BD20  mov w0,#1 ; ret          →  flag0 常量 1   (bytes 20 00 80 52 c0 03 5f d6)
0x37BD30  mov w0,#1 ; ret          →  flag1 常量 1   (同字节)
0x37BD40  bit2?0 : desc10[S+A0][+4] →  recval0 (0/4)
0x37BD70  mov w0,#1 ; b 0x389F70   →  recval1 (= desc10[S+A0][+8] = 2)
```
- 0x89B560（capture main，caller 0x89C34C）：
  - `0x89B7D0 bl 0x37BD20; 0x89B7D4 strb w0,[sp,#0x1b0]` → record+0x3C (=sp+0x174+0x3C)
  - `0x89B7D8 bl 0x37BD40; 0x89B7DC str  w0,[sp,#0x1b4]` → +0x40
  - `0x89B7E0 bl 0x37BD30; 0x89B7E4 strb w0,[sp,#0x1b8]` → +0x44
  - `0x89B7E8 bl 0x37BD70; 0x89B7F0 str  w0,[sp,#0x1bc]` → +0x48
  - `0x89B814 add x0,sp,#0x174; bl 0x7F26F0`（x1=x20=大结构，即 0x89C0E0 的 `sp+0x358`）
- 0x7F26F0：`0x7F2A8C ldr w0,[x20,#0x3c]; str [x19,#0xec]`；`0x7F2A9C ldr w0,[x20,#0x44]; str [x19,#0xf4]`。
- 0x89C0E0：`0x89CE60` 门过后 `0x89D0C0–0x89D114`：`w0=[[x19+0x20]+4]; bl 0x836AE0` → x20=desc8 entry；`memcpy(desc8+0x134 ← sp+0x40c, 0x5c)`（`0x89D110–0x89D114`），其中 `sp+0x40c = 结构基址(sp+0x358)+0xB4`。
  ⇒ `desc8+0x16C = 结构+0xEC = flag0`、`desc8+0x174 = 结构+0xF4 = flag1`、`+0x170=recval0`、`+0x178=recval1`。
- 0x849740：`0x849938–44 memcpy(job+0x138 ← desc8+0x134, 0x5c)` → 0x8BC0D0 组 job0x260：`+0x138..→+0x130..` ⇒ `job0x260+0x168/16C/170/174 = flag0/recval0/flag1/recval1`。
- 0x714820：`0x714864 ldr x1,[x19,#0x168]; str x1,[x0,#0x1e0]`（x0=DTO+0xAC00）→ `DTO+0xADE0 = {flag0,recval0}`；`0x71486C` → `DTO+0xADE8 = {flag1,recval1}`。
- 使用者：gate `0x714958`（x8=DTO+0xADE0）；stage B `0x379B4C`（x10=DTO+0xADE0）与 `0x37A230`/`0x37A3F0`（[sp+0xd0]=`block+0xADE0`，face 步 8）；stage C 也读同一 flag（`0x37A270` 邻域）。
- 写者条件：`0x89CE60 ldrb w0,[x19,#0x30]; eor w1,w0,#1; orr w20,w20,w1; cbz w20,0x89D090` ⇒ `ctx[0x30]==1 ∧ w20==0` 时写 desc8（否则保留旧值；旧值来自上次写，仍为 1）。

> **0 的唯一途径**：该 desc8 entry 自 boot 起从未被写过（BSS 0）；此时 gate `0x714958` 与 stage B `0x37A230` 都把该 face 跳过。经验：live 读到的 flag 全为 1（16:04 `[1,0,1,2]`；v95pd4 sample 1/1）。**没有“flag0=1 而 flag1=0”的结构**（两 flag 同一 0x5C memcpy、同为常量 1）。

---

## 2. flag 与 gate 的关系（◆，逐指令）

`0x714820`（`job0x260, workbuf, DTO`）：

```
0x7148B0 x8 = DTO+0xADE0 ;  x3=DTO+4 ; x4=job+0x1e0 ; x5=workbuf+0x49940 ; x10=0(face idx)
0x714958 ldrb w0,[x8]        ; flag(f)
0x71495C cbnz w0, 0x71499C   ; flag!=0 → 该 face 的 element gate
0x714960 x8+=8; x3+=0x5038; x4+=0x28; x5+=8
0x714970 cbz x10, 0x714990   ; face0 的 flag==0 → 设 x10=1 再看 face1
0x714974 w0=0; ret           ; 两个 face 都 flag==0 → 返回 0（cold！）
0x714990 x10=1; ldrb w0,[x8]; cbz → 0x714960 ; 否则落 0x71499C
0x71499C ldrh w6,[x5+4]  ; W_raw
0x7149A0 ldrh w0,[x5+6]  ; H_raw
0x7149A4 ldrh w1,[x5]    ; count
0x7149A8 cmp w1,#0xD5C; b.hi 0x714BD8  ; → w0=3（hot）
...
0x714A34 ldrh w1,[x5]; cbz → 0x714BA0   ; count==0 → 本 face 什么都不写
0x714A58... element 循环（0x714B7C = VALID 写，nb7c 计的是它）
```
- **flag==0 ⇒ 该 face 整个 element 循环不跑 ⇒ 无 nb7c**。两个 flag 都 0 时返回 0（仍算 cold，stage B 里两 flag 也 0 → block0/1 只剩 DTO 0）。
- 反过来：**nb7c>0 ⇒ 该 job 至少一个 face 的 flag≠0**（该 face 的 gate 元素循环进过）。**这一条是对“nb7c 不能证明 flag=1”的直接回应：能证明“至少一个 face 的 flag≠0”；而两个 flag 是同一写、同一常量 1 ⇒ 两个都 1。**
- 注意：`0x7149A8` 的 count>0xD5C 检查是 **face 级、在 flag 门之后**；见 §0-15 的 H1c。

---

## 3. flag0=0 的后果：block0 到底是什么

- **cold（status=0）**：`0x37AFF8–0x37B014` 整块 `memcpy(PD_CTX[slot]+8 ← DTO, 0xE2B0)`。block0（`slot+0xAEAC`）在 DTO 里对应 `DTO+0xAEA4`。**DTO 每次 `0x8BC0D0` memset(**0**,0xE2B0)；`0x714820`/`0x713580` 都写到 ≤0xAEA1 为止；无写者 ⇒ block0 头/s16/u32 = 0**（不是 0x7FFF，不是 3）。
- **hot（status≠0）**：不调 `0x379AE0`、不 memcpy DTO→PD_CTX；**block0 原样保留上一次 cold 的结果**（`PD_CTX[slot][0]=0x100|code`，公共尾只回写 block1→DTO）。
- **boot / 初值**：PD_CTX 无 init 写者（`0x15C22500` 字面量只 2 处，都在 0x37AF10 邻域；无 0x7FFF 填充的 init）⇒ **BSS 0**。所以“首次 cold 前 block0 s16=0x0000”。
- **结论**：**“block0 全 0x7FFF + u32 全 3”不是 flag0=0 的产物**。它要么来自一次 stage B face0 invalid 写（w11==0 或 w11==1∧R≠0），要么是更早一次这样的写之后只发生 hot/ROI 空（不写 block0）而留下的旧值。⇒ 见 §0-8..11、H2a 表。
- block1（face1）若 flag1=0：cold 后=DTO+0xC710 区的 0；hot 不动；stage B 跳过。若 flag1=1：block1 正常被重建，**事后可读**（见 §0-20 勘误）。

---

## 4. ROI：公式、反解、空的条件

- **初始 ROI**（`0x379B4C–0x379BAC`，face0 x8=&DTO+0xC；face1 加 0x5038）：见 §0-13 四行式。
- **使 W=0 的 payload**：`W_raw=u16[DTO+0xC]=0`。**使 H=0**：`H_raw=u16[DTO+0xE]∈{0,1,2,3}`。`H_raw≥77`→H=19（正常），但 rowoff=(76−H_raw)/2 为负 → 以 u16 存 → row0 变成大数（ROI 起点越界）；`W_raw>45` → coloff 负 → col0 大。正常 payload：`W_raw=45,H_raw=76,coloff=0,rowoff=0` → `ROI=(0,0,41,19)`（旧 raw 实测）。
- **约束**：`0x713B68` 只在 f0 上做 `count==W_raw·H_raw`；`count>0 ⇒ W_raw,H_raw≥1` ⇒ W≥1；**H 仍可为 0（H_raw=1..3）而 count>0**（如 W_raw=45,H_raw=1,count=45 过 0x713B68；0x7149A8 45≤3420 也过；gate 会写 nb7c）。**f1 没有 count==W×H 的独立校验**（`0x7149A8` 只查 count≤3420）。
- **若 ROI H=0/W=0**：`0x37A464 b.ge 0x37AEBc` 跳 element 循环 → 0 写 → s16 保留 DTO copy 的 0（或前值）。**不会产生 0x7FFF/3**。这与“a1rt s16 全 0x7FFF+u32 全 3”矛盾；除非那 0x7FFF 是更早一轮的遗产。
- **stage B 会改写 block0 的 col0/W**（`0x37A98C–0x37A9E0`）⇒ 事后 block0 头不是初始 ROI；**block1 头不被改**。
- **fill 只看 block1 头 ROI**：commit 把 `P+0x191C+5..8` 拷到 `R+0x6168..B`（`0x37DD7C–0x37DDA0`）；fill 的 row 边界=`R+0x6169`(row0)..`+0x616B`(H)、col 边界=`R+0x6168`(col0)..`+0x616A`(W)。**H=0 或 W=0 ⇒ fill 0 行**（`0x37c47c–0x37c48c` 判 `row0 < row0+H`；`0x37c7d8–0x37c7f4` 判 col）→ 两表保持 reset 的 `0x00FF`/`0xFF800000` → skip_score 100%、accept=0、pick_null=code5。**这与 a1rt 的 record/accept 观测完全一致——它可以是独立叠加条件（H2d），但只靠它不能解释 block0 的 0x7FFF。**

---

## 5. face / block 对齐（◆）

| 阶段 | face0 | face1 | 指令 |
|---|---|---|---|
| stage B s16 写 | PD_CTX+0xAEBC（block0+0x10） | PD_CTX+0xC728（block1+0x10） | `0x37AB80` / `0x37A7EC`，`face*0xC36` |
| stage B u32 写 | PD_CTX+0xB4D4 | PD_CTX+0xCD40 | `0x37AB6C` / `0x37A804`，`face*0x61B` |
| 快照 P | P+0xB0 | P+0x191C | `0x37DC50` `0x30D8` bytes |
| fill s16 读 | P+0xC0 | P+0x192C | `0x37c9fc–0x37ca04` `[x3,#0xC0]`，`x12=face*0xC36` |
| 评分 pass0 (A4=0) | arg10=0 → block0 | — | desc10 row0 `+0xC=0` |
| 评分 pass1 (A4=0) | arg10=1,arg11=0 → **block1|block0** | — | desc10 row0 `+0x10=1` |

- 结论：**fill 的 face0/face1 与 stage B 的 block0/block1 完全一致（同一 P、同一 0xC36 stride、同一 idx）**；无“把 face1 当 face0 读”的静态路径。arg10/arg11 是评分参数，两趟必跑：block1 有 valid 时 pass1 与 fill 都会读它。
- **fill 的 ROI 是 block1 头（两 face 共用）**；stage B 的循环边界读的是 block0 头（[sp+0xd8]=`x28+0xAEA9`）→ **block0 的 ROI 正常不等于 block1 的 ROI 正常**。若 block1 头 H/W=0，fill 0 行；block0 仍可能已被 stage B 写满（若 block0 的 ROI 正常）。
- **勘误**：`0x37AFB8–0x37AFDC` 实为 `memcpy(DTO+0xC710 ← PD_CTX[slot]+0xC718, 0x186C)`（x0=DST, x1=SRC）——block1→DTO 回写；见 §0-20。**PD_CTX block1 事后直读仍是重建值**。

---

## 6. 下一枪：读什么 / 最低判据（按优先级）

### 6.1 计数站（P0，一次 shot；沿用 v95sb/v95cg 的计数站方式）

| 站（file） | 计什么 | 判什么 |
|---|---|---|
| `0x37AF4C` | `status[0]` 0..8+other 直方图（+slot, last） | `st0=0`→H1；`st0>0` 且多为 3 → H1c/H1（不是 H2）；**`sum=0` → 0x37AF10 没被调** |
| `0x713B70` / `0x7149A8` / `0x714BD8` | 3 的三个命中点 | `0x713B70`>0 ⇒ f0 `count≠W×H`（先于 gate，nb7c 不可能涨）；`0x7149A8`>0 ⇒ count>0xD5C（f0 命中=该 job 无 nb7c；f1 命中=face0 已产 nb7c 后 hot） |
| `0x379AF4` / `0x37B02C` | sb_entry / sb_call | 应=cold |
| `0x37A3FC` | sbblk（face 循环） | `sbblk=0` 而 cold>0 → flag 全 0（H2a） |
| `0x37A7AC` | sb_eval + `Σw11`（或 w11 直方图 0..4）+ R 直方图 | `eval>0 ∧ mean(w11)≈0` → H2b；`w11>0` 而 valid 少 → 看 w11==1∧R≠0 / w3 |
| `0x37AB80` / `0x37A7EC` | s16 valid 写 / invalid 写 | valid_wr>0 而末表全 0x7FFF → H3；valid_wr=0 → H2b/H1 |
| `0x37C400` / `0x37C97C` | fill_cnt / fill_valid | fill=0 → 录窗无 fill；fill>0 ∧ fill_valid=0 → s16 全 invalid 或 ROI 空 |
| `0x37DC58`/`0x37DCD4`/`0x37DD24` | snap / commit / nofind | 分 snapshot 停 / AC-dedup / nofind |

### 6.2 同 boot 直读（录后立刻、服务模式复位前；**同一 slot、同一拍**）

| 读什么 | 地址 | 判据 |
|---|---|---|
| **flag0/recval0/flag1/recval1** | `PD_CTX[slot]+0xADE8/+0xADEC/+0xADF0/+0xADF4`（=DTO+0xADE0..） | 期望 `[1,0,1,2]`；flag0=0 ⇒ 只在 entry 从未被写时；若读到 0 且 nb7c>0 ⇒ 探针/时点问题 |
| **desc8 表值** | `cam+0xCC4`=`0x1_172BD0A4`；`desc8=0x1_16E5B2A8 + idx*0x2C0`，`+0x16C/+0x170/+0x174/+0x178`；`Punit[0]+0x70`（应=cam+0xCC4） | 期望 `[1, recval0∈{0,4}, 1, 2]`；idx 记录（a1rt 现无，只能下一枪） |
| **block0 全量** | `PD_CTX[slot]+0xAEAC`：头 0x10、s16 1558B（+0x10）、u32 3116B（+0x628）、bit 779B（+0x1254） | n_valid(s16≠0x7FFF)、u32 hist、bit 数；头 `+5 col0,+6 row0,+7 W,+8 H`（post-stageB 可能被收窄） |
| **block1 全量（★盲点）** | `PD_CTX[slot]+0xC718`（头、s16 +0x10、u32 +0x628、bit +0x1254）= P+0x191C / R+0x7AEC | `n_valid>0` ⇒ H2c（block0 全 invalid 只是 face0 半的问题）；若 block1 也 0 ⇒ H2b/H3 |
| **ROI（fill 用的）** | `R+0x6168..B`（R=[S+0xC0]=0x1_15C89498 所指槽，步 0x96B8；R0=0x1_0FD61E18）；= P 的 block1 头 `+5..+8`（P+0x1921..24） | `(col0,row0,W,H)` 是否 (0,0,41,19)；H=0/W=0 ⇒ H2d |
| **P 快照** | `P_cur=0x1_0FDF8998`: block0=P+0xB0、block1=P+0x191C；+0x70(desc idx)/+0x6C(key)/+0xAC(dedup)；`Punit[0]` | 与 PD_CTX 同拍对小；`P+0xAC` vs dedup |
| **7 槽 status** | `PD_CTX[i]+0` for i=0..6；`0x15C8706C`(cur slot)、`0x15C8706D`(ring idx)；`S+0xC0` slot | `0x1xx`→该槽 hot（低字节=code）；`1`→cold；`0`→未写（H2f） |
| **辅助** | `S+A4`(0x1_15C8947C)、`S+A0`、`S+78/98`、`W+0x5C66`(w28=32)、`W+0x5C8C` | A4=0→recval0=0→R=0;w28;阈值 |
| **初始 ROI（可选）** | 下一次 cold 的 DTO+0xC..0x13（或 block1 头） | W_raw,H_raw,coloff,rowoff 原值 |

### 6.3 预注册判据（if → then）

1. `st0` 里有 3 且 `0x7149A8>0`、`0x713B70=0` → **H1c（face1 count>0xD5C 的 hot）**，不是 H2；`st0` 3 且 `0x713B70>0` → **f0 几何不符**。
2. `cold>0 ∧ sbblk=0` → **H2a**（flag 全 0）——与 §0-6 静态冲突，先查探针/读点。
3. `cold>0 ∧ sbblk>0 ∧ mean(w11)≈0 ∧ valid_wr=0` → **H2b**（stage B 读到的 plane0 全 0x7FFF）。
4. `cold>0 ∧ valid_wr>0` 而末表仍全 0x7FFF → **H3/H2e**（last-write-wins）。
5. `block1 n_valid>0 ∧ block0 n_valid=0` → **H2c**（只读 block0 的盲点）；再看 pass1 是否跑、fill 是否看到它。
6. `block1 头 H/W=0` 或 `R+0x6168..B` 的 H=0/W=0 → **H2d**（fill 0 行）；若同时 block0 有 valid 却 record 全 0xFF，这就能闭环。
7. `fill_cnt=0`（录窗内）→ 录窗内无 fill（record 0x00FF 是 legacy）；`fill_cnt>0 ∧ fill_valid=0` → fill 看不到 valid（H2b/ROI）。
8. `fill_valid>0 ∧ accept=0` → record 写了但 scan 读错槽 → 查 `S+0xC0` slot / R+0x6168 ROI / 7 槽。
9. 末读 `PD_CTX[slot][0]` 若为 `0x1xx` → 最后是 hot；block0 可能是上一轮 cold 的 0x7FFF（H2f）。

---

## 7. 未决（○）与边界

1. **a1rt 的 desc idx 未知**（无 cam+0xCC4/P+0x70/desc8 直读）。本轮只证：idx 不影响 flag（全槽同写常量 1）。
2. **a1rt 的 block1 未读**（最大盲点）；上表给的是读点。**PD_CTX block1 没有被公共尾盖（勘误），可直接读**；但录后预览-B 又继续跑，最后 slot 可能已换（H2f）。
3. **a1rt 的 flag0/1、ROI、block 头、7 槽 status、w11 直方图、fill 计数**都没采（○）。
4. **0x7149A8 的 f1 count 超限路径**（H1c）未被 nb7c 反掉；下一枪 0x713B70/0x7149A8/0x714BD8 一站裁。
5. **0x89C0E0 写表索引 `[x19+0x20][4]` 与 0x37B240 读索引 `cam+0xCC4` 是否同一套数组**：payload_producer 记 ◇ 同一套；本轮没再证。若不同，a1rt 可能读到一个长期未被写的 entry（→flag 0→gate 跳过→nb7c=0 与观测冲突）；所以按 nb7c>0 反推，该 entry 一定被写过（flag=1）。
6. **desc8 静态字节不可得**：运行期表、不在 app file 映射；下一枪只能 live 直读。本轮“值是 1”由写者常量 + live 旁证（`pdctx60_flags.raw`、v95pd4）给。
7. 本报告只读离线；未连相机、未 stage/apply、未改其它文件；新脚本只在 `/tmp/h2/`。

---

*本文件只写 `work/round11/offline_h2_face_flag_20261218.md`；未改其它任何文件；未连相机。*
