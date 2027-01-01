# round11 · 离线：取景左半（H3）修法路径复核 —— 改什么、怎么改、风险与前置条件

> 2026-12-18 17:35–18:00｜子代理 `h3-fix-path`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM/DRAM；**只新建本文件** `work/round11/offline_h3_fixpath_20261218.md`。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B；capstone 5.0.7，本轮复算了 §1 的指令/字节）；数据：`work/round11/*.md` + 今日 `offline_preview_af_state_20261218.md`、`offline_rec_s16_shift_20261218.md`、`offline_valid_history_20261218.md`、`MASTER_CHAIN_BIBLE_20261218.md`。
> 地址口径：**file** = app 镜像文件偏移；VA = file + `0x1_1CA36000`；**PA = VA + `0x3_00000000`**（项目记法 `0x4_…`）。文中指令地址写 **file**，字段写 **PA**；给 console 的 `pdwrite/pdstream` 一律用 PA。
> 证据级：**◆证实**（逐指令/逐字节/既有真机直读）｜**◇推断**（静态+多源，未 live 点）｜**○待证**（离线不能定；给读点/判据）。
> 承接：u248 `evf_h3_fix_offline.md`（§0/§2–§6 为底）、u200 `evf_h3_decompile.md`、u192 `evf_ce_imgpipe.md`、u182 `evf_upstream_3042.md`、u203 `geom3_probe_plan.md`、`chain_master_20261216.md`、`MASTER_CHAIN_BIBLE_20261218.md`。
> ✅ 已对齐：`work/round11/offline_h3_directread_20261218.md`（`h3-console-directread`，436 行）**17:49 已落盘**（我 17:40 检查时还没有；它另于 17:4x 预沟通了表基址/`ctx+0x430=PMD[0]` 等，已并入 §1.4）。它给表/ctx 的绝对地址表、8 条 entry 地址表、判读树、fallback patch；**本报告与它口径一致**（差异只在 H3-a 的 `0xA88DF4` 第二生成者/回读判据与 A1 同名，见 §1.4/§2.2/§3.2-5）。

---

## 0. 一页纸结论（先看这一屏）

### 0.1 一句话

> **H3 没有一个“已验证、一改就满幅又保 h1v3/PD/1080”的字段。** 修法 = 先用 2380 console 直读 4 个候选的 live 值 → 按读数只选 **1 个** 字段写 → 立刻回读/重触发/行为验证。当前静态证据下，**最可能是 H3-a（strip_num 残留）与 H3-d（IHW 影子旧）**；H3-b（img_in 半）与 H3-c（hmix）的写者未定，只有读到才动。**先读，不要先写。**

### 0.2 十条结论（◆/◇/○）

1. **◆ H3 的四个可区分形态仍成立，但 `strip_num` 的“最小改法”修正为「改上游 `ctx+0x24`」**：本轮复算确认 `strip_num` 有 **两个生成者**——`0xA91BD8 strb w22,[x0,#0x138]`（`w22 = Σ 入口4槽 ctx+0x24`，`0xA91AD4–D8`）与 `ce_imgpipe_sen_calc_strip` 的 `0xA88DF4 ldrb w25,[x1,#0x24]`（**读 `entry+0x5a/+0x5c` 参考槽的 ctx+0x24**，不一定是同一 4 槽；u248 说 calc_strip 也写 strip_num: `0xA88A70/0xA88ABC/0xA88D54`）。⇒ 只预写 `entry+0x138` 会被覆盖；**改 4 槽上游 `ctx+0x24`（把 Σ 调到 1）** 是数据级首选；**code patch 先上 directread 的单点 `0xA91AD8`，并立刻回读 strip_num —— 若回弹到 2，再补 `0xA88DF4`**（§2 H3-a）。
2. **◆ 上游槽读法（v95geom3 没采，本轮补）**：`SEN entry+0x5e` 起 **4×s16**（`+0x5e/60/62/64`；det 循环 `w19=2..5`，`0xA91454–0xA91490`）。逐槽：idx≠−1 → `up_entry = 0x4_17875938 + idx*0x2D0`；判据 `up_entry 首字==1` 且 `up_entry+0xc!=1`；**计数 = `ldrb [up_ctx+0x24]`**（`up_ctx=[up_entry+0x28]`）；首个合格槽定 `ctx+0x20` 格式，后续须同格式。`w22>4` 会报错（`0xA91494`）。**要改的是哪一个 ctx，必须 live 读出来（不能猜）。**
3. **◆ 实际写进 LDIV 的宽度不是影子原值**：`OVW←img_in.H`（`0xA84FD0`）、`OHW[0]←img_in.W`（strip≤1 分支 `0xA85994`）或 `strip_info_r.h_pix[0]`（>1 分支 `0xA84F3C`）、`IHW←ctx+0x406`（`0xA84FBC`）。⇒ 读影子时 **shadow OVW/OHW0 旧 ≠ 实际错配**，别误判；唯一真信影子的是 **IHW**。
4. **◆ 要改的字段/PA（`SEN entry PA = 0x4_17875938 + idx*0x2D0`，`idx` 由 usecase 表 live 读）**：`img_in.W=entry+0x38`(u32)、`img_in.H=entry+0x3C`(u32)、`strip_num=entry+0x138`(u8)、`IHW=ctx+0x406`(u16，=`ctx+0x3F8+0x0E`)、`hmix=ctx+0x430`(u32，**=LDIV 影子 ch0+0x38=PMD[0] 整字，见 §1.4**)。全部是 **DRAM 数据**，`pdwrite`（console）可写；**NAND 零写**。
5. **◇ 冻结性（决定“直接写字段”能不能活）**：`strip_num` 每次 config 当场重算（◆）；`img_in`、`ctx+0x3F8` 影子、`ctx+0x430` 在 **CE 区无 writer**（◆ 扫描）。写者在 CE 外（请求/容器构造层）。⇒ **三种可能：一次初始化（写得进）/ 每 config 重写（当场被覆盖）/ 每拍重写**。**必须用 pdstream 先采样（看抖不抖）→ pdwrite → 立刻回读 → 触发一次重配置（切模式/开录）再读**，才知道命中哪一种。**不能假设写了就活。**
6. **◇ 今天（12-18）的新变数**：`sB8`（4/1/0）/`s8C` 是 **AF 的 S 状态字段**（`S+0xB8`、`S+0x8C`；20 B 行表 `0x1500DC0` 的 row4/row1/row0 拷贝）——**与 CE/LDIV/取景几何零共享**，不影响 H3。`eSM 46↔42` 是 **预览（eSM46→T0[46]=10→SDM10 h1v3）** 与 **录制/fill（eSM42→T0[42]=18→SDM18 h2v2）** 两条行的切换；行为上「取景/预览跟 T0[46]，录制/fill 跟 T0[42]」。**`SDM18+0x8E=1` 不改几何**（`+8E` 只进 `pblm_pas` 首门 / layerA flags / `0x34D870`→6F0 / 状态机 / pathB，「门过不过」的使能，不改元素值/不改 W/H）。
7. **◇ 「eSM 切换时 SEN/RSZ 配置跟不跟」：静态没有直接答案，必须 live**。CE/SEN/RSZ **全链不查 SDM、不读 eSM**（u200/u182 复核）——它们只听请求带进来的 `img_in/strip_num/LDIV 影子`。间接行为证据：361 取景跟 T0[46]（改 T0[46] 取景随之变：B′/Option S/345/P1）。⇒ **下一轮直读必须「预览态（只预览）」与「录制态（录中）」各采一次**；这同时回答「REC 是否有另一套 SEN/RSZ 几何」「录中取景会不会变」。**在拿到这个前，不要断言 H3 修法是“一态”的。**
8. **◇ 旁路：没有“不修字段还保 h1v3/PD/1080”的已证路。** 当前基线唯一已知满幅 = `T0[46] 10→7`（失 PD/1080，**仅诊断**）；`row109.eSM 46→42` 预测满幅但**失预览 PD**、且 snapshot 随行时 1080 可能丢（**备选**）；`T0[46]=23`/SDM1 路由/改 SDM10 几何皆不投（§6）。显示层/VdOut/descB/TG/CE 面积/PUB/GW 全负（不再投）。
9. **◇ 次序**：0 变量直读（§4.1）→ 判形态（§4.2）→ **只改 1 个字段**（§2 对应行）→ 回读/重触发 → 行为回归（取景满/仍左半、文件 1920×1080、30p、静照、AF/PD）→ 写回旧值或拔电池。**本报告不预授权任何上机写操作。**
10. **○ 边界**：SEN `img_in`/`ctx+0x3F8`/`ctx+0x430` 写者未定；`strip_num` 的 upstream 具体是哪个 pipe（哪个 ctx）未 live；REC 态是否重配 SEN/RSZ 未 live；h1v3 下 `img_in.W` 是 6084(H_win) 还是 6064(Hact) 仍 ◇（读到 6064 也算 full 级，目标值取“与 SDM10 H_win 6084 一致”）。**所有“改法”都以“先读到对应指纹”为前置。**

---

## 1. 机制复核（承接 u248；本轮 capstone 逐条复核，补 2 个新事实）

### 1.1 一条链（◆，file 偏移）

```
SEN det (0xA90F90 的 op0x15；op0x15 handler 起 0xA913D4)
  0xA91400  ldp x4,x5,[x0,#0x30]   ; x4=(x,y), x5=(W,H) = img_in（+0x30..0x3F）
  0xA91408  stp x4,x5,[x6]         ; global_in  ← img_in
  0xA91410  stp x4,x5,[x6]         ; global_out ← img_in
  0xA91418  ldr w1,[x3,#0x430]     ; ctx->hmix
  0xA9141c  cbz w1, 0xA9142c
  0xA91420  ldr w1,[x0,#0x9c]      ; global_out.W
  0xA91424  lsr w1,w1,#1           ; ★ /2
  0xA91428  str w1,[x0,#0x9c]
  ...
  0xA91454  x1 = entry+0x5e ; w19=2
  0xA91460  ldrsh x0,[x1]          ; 4 个上游槽 (+0x5e/60/62/64)
  0xA91478  cmp w0,#1 ; b.eq 0xA91ab0   ; 上游 pipe 首字==1 才看
  0xA91ab0  ldrb w0,[x2,#0xc] ; cmp w0,#1 ; b.eq 跳过
  0xA91abc  ldr x0,[x2,#0x28]      ; up_ctx
  0xA91ac4  ldr w2,[x0,#0x20] ; cmp w2,w24 ; b.ne 0xA92958 (格式不同)
  0xA91ad0  ldrb w0,[x0,#0x24]     ; ★ 上游计数（u8）
  0xA91ad4  add w7,w22,w0
  0xA91ad8  and w22,w7,#0xff
  0xA91bd8  strb w22,[x0,#0x138]   ; ★ strip_num = Σ 上游 ctx+0x24
  0xA91be0  bl 0x9E09C0 ...
  ...
  0xA91650 / 0xA917c0  bl 0xA888D0 ; ce_imgpipe_sen_calc_strip
  0xA91854  bl 0xA8C1B0            ; set_config_fix
  0xA91c7c  bl 0xA82E40            ; update_addr
  0xA91c88  bl 0xA84660            ; ce_imgpipe_sen_set_config
```

`ce_imgpipe_sen_calc_strip 0xA888D0` 也读同一个上游计数：
`0xA88DF4  ldrb w25,[x1,#0x24]`（`x1=up_ctx`；`0xA88DE4` 路径 = `up_entry+0xc!=1`）。
→ **`strip_num` 的两个生成者同源：上游 `ctx+0x24`。** 只改 `entry+0x138` 不行（两份都会盖回来）；改上游计数两处一起跟。

`ce_imgpipe_sen_set_config 0xA84660`（实际 HAL 值，◆）：
```
0xA84EAC  ldrb w4,[x1,#0x138]    ; w24=strip_num
0xA84F28  cmp w24,#1
  ≤1 → 0xA85988: OHW[0]←entry+0x38(img_in.W) (0xA85994/8)；OHW[1..3]=4/2/2；OH[1]←影子 OH[4]
  >1 → 0xA84F3C..68: OHW[0..3]←strip_info_r.h_pix[0..3] (entry+0xA8/+B8/+C8/+D8)
0xA84FBC  ldrh w0,[x22,#0x406]   ; IHW ← 影子 ctx+0x406（唯一“直接信影子”的宽度场）
0xA84FD0  ldrh w0,[x0,#0x3c]     ; OVW ← img_in.H（影子 OVW 被覆盖）
0xA84FD4  strh w0,[sp,#0x330]
```

### 1.2 本轮新静态复核（◆，字节）

| 项 | file | 原字节 | 指令 |
|---|---:|---|---|
| 上游计数读 | `0xA91AD0` | `00 90 40 39` | `ldrb w0,[x0,#0x24]` |
| Σ 上游计数 | `0xA91AD4` | `c7 02 00 0b` | `add w7,w22,w0` |
| 截 8 位 | `0xA91AD8` | `f6 1c 00 12` | `and w22,w7,#0xff` |
| 写 strip_num | `0xA91BD8` | `16 e0 04 39` | `strb w22,[x0,#0x138]` |
| calc_strip 读上游计数 | `0xA88DF4` | `39 90 40 39` | `ldrb w25,[x1,#0x24]` |
| hmix 门 | `0xA91418` | `61 30 44 b9` | `ldr w1,[x3,#0x430]` |
| hmix 分支 | `0xA9141C` | `81 00 00 34` | `cbz w1,#0xA9142C` |
| hmix 折半 | `0xA91424` | `21 7c 01 53` | `lsr w1,w1,#1` |
| set_config 读 strip | `0xA84EAC` | `24 e0 44 39` | `ldrb w4,[x1,#0x138]` |
| IHW←影子 | `0xA84FBC` | `c0 0e 48 79` | `ldrh w0,[x22,#0x406]` |
| OVW←img_in.H | `0xA84FD0` | `00 78 40 79` | `ldrh w0,[x0,#0x3c]` |
| OHW0←img_in.W | `0xA85994` | `00 38 40 b9` | `ldr w0,[x0,#0x38]` |

> 本轮还确认：`w22` 在 `0xA91AE0..0xA91D48` 只用于 `0xA91BD8` 那一条 `strb`（之后 `ldp x21,x22,[sp,#0x30]` 恢复 x22；循环头 `0xA91440 mov w22,#0` 重置）。⇒ `0xA91AD8→mov w22,#1` 在这一窗口内是自洽的（见 §2 H3-a 备选）。
> 上游槽数：`entry+0x5e/60/62/64` 共 4 个；`w19` 从 2 到 6。`u200` 写的“6 槽”是另一处（`0xA849C0` 的 set_config 上游循环），det 累加这里是 4 槽。

### 1.3 现在能拍板的唯一结论

**在 live 读数出来之前，不能选定 H3-a/b/c/d 中任何一个**（u248 §2.3 的表仍然有效；本轮把它改成 console 直读版，见 §4.2）。u248 的「`strip_num` 预写会被盖」被本轮复核加强为 **“det 的 w22 与 calc_strip 的 w25 都读（各自参考的）上游 `ctx+0x24`；改 4 槽上游 ctx+0x24 是数据级单点，但 code patch 只上 0xA91AD8 之后要回读确认 calc_strip 没写回”**。

### 1.4 来自 `h3-console-directread` 代理 17:4x 预沟通 + 17:49 落盘报告的新线索

- **`ctx+0x430` 不是独立字段**：`ctx+0x3F8`（LDIV 影子 ch0 的 0x78 块）`+0x38` = `ctx+0x430` = **`PMD[0]`**（u32；`0x1089280` 把 `+0x38+4i` 的 u32&0xf 写 LDIV `+0x40+4i`）。H3-c 的“hmix”是这个 32b 字的**整字非零判定**（`0xA91418 ldr w1,[x3,#0x430]`；`0xA8ABA8/0xA8ADE8/0xA8BC48` 也读它），**不是单独的 4B 开关**。⇒ 关 hmix 最好只清对应位（位定义 ○）；**整字清零会把 PMD[0] 其它位一起清**（风险 ○，先读原值再决定）。
- **表基址确认（我用 qword 复核 ✓）**：`[0x4_1D4BD0D0]=[0x4_1D4ABF90]=0x1_17875938`（pipe 表 8×0x2D0）；`[0x4_1D4ABFB0]=0x1_172E5FE0`（usecase 表 32×0x2E0）。
- **`sen_pipe_idx` 不是全局单值**：它只是 `set_config(pipe,w1)` 的 w1 参数。直读定位 SEN entry 要按 usecase state + `entry+0x50` usecase_num 回指 + ctx 的 LDIV 指纹来归；不要硬套固定索引（见 §4.1 改后的段落）。
- 直读方法：`pdstream <pa> 512 1 0`（≤2048 B/次），表分 3 次读（`0x417875938/0x417876138/0x417876938`）；ctx 一次 376 words（0x5E0）；**PA 连写不能带下划线**（`hex()` 遇 `_` 停）。directread 报告 §1.3 给了 8 条 entry 的 key 字段**绝对地址表**（+0x38/+0x3C/+0x138/+0x94/+0xA8/+0xE8/+0x28/+0x50 等）——直接照用，省得自己算。
- 直读代理的候选改法与本文一致（`0xA91AD8`→`mov w22,#1`，PA `0x4_1D4C7AD8`；`0xA91418/0xA91424` 关 hmix；`0xA84FBC` 改 IHW；`0xA91400` cave hook 改 img_in；见 §2.4）。**本文的 `0xA88DF4` 第二处 patch 是“两生成者”复核的补充**（先只上 0xA91AD8，回读若 strip 回弹再补它——见 §2.2 B）。
- 它也确认：**G0（时机）= `eSM==0x2E(46) ∧ T0[46]==0x0A`**；`eSM=0x2A(42)` 是录制态、`T0[46]≠10` 是别的配置 → 不判 H3（见 §4.2）。

---

## 2. 候选 → 最小可执行改法 → 风险 → 回滚（逐候选）

> 前提：已经按 §4.1 读完、读到对应指纹行。**一次只做一行**。所有写都走 `pdwrite <PA> <hex> [sync]`（console 04da:2380）。
> 写前记 **原字节**；写后立刻 `pdstream` 同一 PA 回读；再触发一次重配置（切模式/开录）后再读。
> **关于“cave hook”**：本轮只走 04da:2380 console，**不需要服务模式/EL3 桩，也不需要 cave 跳板**。若数据字段写不住而要改行为，用 `pdwrite <code PA> <bytes> sync ic` **直接改指令字节**（4B 原位替换，`ic ialluis` 生效）；下文的 code patch 都是这种“原位 4B 指令替换”，不是 cave 跳板（无 cave 空间/互斥问题；但仍属代码改动、有风险，写前必须记原 4B 并在必要时写回+`ic`）。

### 2.1 汇总表

| 候选 | 先读到的指纹（60p 预览同一拍；见 §4.2） | 最小可执行改法（单变量） | 写者 / 冻结性 | 风险 / 副作用 | 回滚 |
|---|---|---|---|---|---|
| **H3-a** strip 残留 | `strip_num 2–4`；`img_in.W≈6084`；`strip_info_r.h_pix[0]≈3042`；`OHW0≈3004/3042` | **首选（数据）**：读 `entry+0x5e..64` → 找到贡献 Σ 的上游 ctx → 写 **`up_ctx+0x24`=1**（单槽时；多槽见 §2.2）。**备选（code patch）**：先上 directread 的单点 `0xA91AD8`→`mov w22,#1` (`36008052`, PA `0x4_1D4C7AD8`)；**回读 strip_num 若回弹到 2 → 再补 `0xA88DF4`→`mov w25,#1` (`39008052`, PA `0x4_1D4BEDF4`)**；`pdwrite … sync ic` | `0xA91BD8`+`calc_strip` **每次 config 重算**（◆）；上游 `ctx+0x24` 的 writer ○（若被重写→换 code patch） | 改上游计数可能波及共享该 pipe 的其它 usecase（REC/1080/30p）；改后 OHW0 6084 / OVW=img.H / IHW 仍可能是旧 3050（→ 需再看 H3-d）；可能影响 PD/1080/30p/静照 | 写回原字节（`pdwrite`）；最终 **拔电池**（清 DRAM） |
| **H3-b** img_in 半 | `strip_num=1`；`img_in.W≈3042`；`h_pix[0]≈3042`；`OHW0≈3042` | 写 **`entry+0x38`=6084**（`c4170000`，u32）；再读 `+0x3C`，若≠1370 → 写 **1370**（`5a050000`）（**8 B 一起：`c41700005a050000`**）。若被写者覆盖 → directread 备选：**20 B cave hook @`0xA91400`**（`b 0x1CA38900`=`40c5d517`；cave=`041443a985f882d245abc0f2031440f9be3a2a14`） | CE 区 **0 writer**（◆）；写者疑在 CE 外请求层 → **可能每 config 被覆**；必须先 pdstream 确认稳 | 若被 rewrite 则无效（不是“没生效”是“被清掉”）；只改 W 不改 H → OVW 旧、比例错；img_in 可能同时是别条链的源；cave hook 是硬编码 6084/1370、所有 usecase 该路径都吃 | 写回原 4B；cave：写回原 `0xA91400` 4B+`ic`；或拔电池 |
| **H3-c** h-mix | `ctx+0x430≠0`；`img_in.W≈6084`；`rsz global_out.W≈3042`；`strip=1` | **`ctx+0x430`=LDIV 影子 ch0 的 PMD[0] 整字（§1.4）**：先读原值看是否只含 hmix 位；位定义不明 → 整字写 1 个“要验证的位组合”/或整字 0 做单变量试验（先记原值）。**不要**先改 img_in。若被每 config 重置 → directread fallback：`0xA91418 ldr w1,[x3,#0x430]`→`mov w1,#0`（`01008052`，PA `0x4_1D4C7418`），或 `0xA91424 lsr`→`nop`（`1f2003d5`，PA `0x4_1D4C7424`）**仅诊断**（只关折半，其它 hmix 效应还在） | `ctx+0x430` 属 `ctx+0x3F8` 影子块（ch0+0x38=PMD[0]）；CE 区无 store（◆）；写者 ○ | **整字清 0 会同时清 PMD[0] 其它位**（定义 ○）；hmix 另有 `0xA8ABA8` 等的 ×2/相位效应；关 hmix 可能动相位/PD；只 patch 分支只解决 `global_out.W>>1` 一处 | 写回原 u32；或拔电池 |
| **H3-d** IHW 影子旧 | `img_W≈6084`；`strip=1`；`sir0≈6084`；`siw0≈960`；`go≈960`；**`IHW≈3050`**（其它 shadow 可能也旧但不作判据） | 写 **`ctx+0x406`（u16）=6088–6092**（如 6088=`c817`，2 字节；勿碰邻 `ctx+0x404` IV 与 `ctx+0x408` OVW）。若被覆回 → directread fallback：`0xA84FBC ldrh w0,[x22,#0x406]`→`mov w0,#6088`（`00f98252`；6092=`80f98252`；PA `0x4_1D4BAFBC`） | `ctx+0x3F8` CE 区 0 store（◆）；shadow 写者 ○ | 只动 LDIV IHW（改动面最小）；若源数据其实半宽 → 把不足的宽度“拉长”会有黑边/花屏；需同轮行为验证 | 写回原 2B；或拔电池 |
| **H3′-out** 输出侧 | 源全宽（img/sir_full）但 `strip_info_w.h_pix[0]` 或 `rsz global_out.W` ≈480/3042 | **本轮不给字段级改法**（写者未定）：只确认读数、留记录；下一轮追 `strip_info_w`/`MEM ctx+0xD84` 表/`rsz_out` 写者 | — | 盲改输出表风险高、无依据 | — |
| **不是 H3**（读数全宽） | 全宽 + Y 右半有图 / `ihw` 已 6088 / OVW 1370 | 停手：不写；核时序（是否采到 idle/旧快照）、Y/C 缓冲、显示面 | — | — | — |

### 2.2 H3-a 的最小改法细则（最重要的候选）

**A) 数据路线（首选）：改上游 `ctx+0x24` 使 Σ=1**

1. 读 `SEN entry+0x5e/60/62/64`（4×s16）；对每个 idx≠−1 读 `up_entry = 0x4_17875938 + idx*0x2D0` 的 `首字` 与 `+0xc`、`+0x28`（ctx）、`ctx+0x20`（格式）。
2. 按 det 累加的同一判据筛出“贡献槽”：`up_entry 首字==1 ∧ up_entry+0xc!=1`；首个贡献槽的 `ctx+0x20` 为基准格式，其余须相同。逐槽读 `u8 [up_ctx+0x24]`，**Σ 应等于读到的 `strip_num`**（交叉校验；不等=读错槽/错 entry）。例：单槽 `ctx+0x24=2` → 它就是要改的；两个槽各 1（Σ=2）→ 见下。
3. **单槽**：`pdwrite <up_ctx+0x24 的 PA> 01 sync`（1 字节）。若多槽：优先 **code patch**（因为把某个上游计数改成 0 可能破坏它自己的语义）；非要做数据改，则只保留一个贡献槽为 1、其余不能动（风险高，不推荐）。
4. 写后：`pdstream` 同 PA、50 ms×20 看是否被重写；触发一次 mode 切换/开录（触发 SEN set_config）→ 再读 `strip_num`（应=1）、`strip_info_r.h_pix[0]`（应≈6084）、`OHW0`、`OVW`（应 1370）、`IHW`。
5. 如果 `strip=1, img_W=6084` 但 `IHW≈3050` → 再做 **H3-d**（`ctx+0x406`→6088–6092）作为**下一步单变量**（不要与上一步同拍改：先看 H3-a 改后的读数）。
6. 风险提示：`up_ctx+0x24` 是某个上游 pipe 的计数，可能被别的 usecase 共用（EVF/预览 vs 录制/其他）。改前用 usecase 表（`0x4_172E5FE0`）核对这个 pipe 被哪些活跃 usecase 引用；不确定就优先 code patch（只改 det/calc_strip 的 strip 结果，不改 upstream 对象）。

**B) code patch 路线（若数据写被重写 / 多槽不敢动）**

- **第一步（directread 的单点方案，先只上它）**：`0xA91AD8` `and w22,w7,#0xff`（`f61c0012`）→ `mov w22,#1`（`36008052`）；**PA `0x4_1D4C7AD8`**。
  - 写前记录原 4B；`pdwrite 0x41D4C7AD8 36008052 sync ic`；回滚 `pdwrite 0x41D4C7AD8 f61c0012 sync ic`。
  - 注意 `0xA91AD8` 每个上游槽循环都会执行：多次执行仍令 `w22=1`（最终 1），`w22>4` 判据也过；w22 之后只在 `0xA91BD8` 用（本轮核过 0xA91AE0–0xA91D48）。**directread §4.1 B 也认为单点可行。**
- **回读判据（关键）**：写后触发 set_config → 读 `entry+0x138`。
  - 若 `=1`：够了（`0xA91BD8` 的效果在；calc_strip 没有把它写回）。
  - 若又变回 2：说明 **`calc_strip` 用参考槽重写了** → **补第二步**：`0xA88DF4` `ldrb w25,[x1,#0x24]`（`39904039`）→ `mov w25,#1`（`39008052`）；**PA `0x4_1D4BEDF4`**。它把 calc_strip 的 split 数 w25 也钉成 1（其读的是 `entry+0x5a/+0x5c` 参考槽的 `ctx+0x24`，不一定是 4 槽中的那个）。两步同属“strip=1 的两个生成点”，不是两个变量。
- **备选（directread §4.1，cave 版）**：hook `0xA91BD8`（PA `0x4_1D4C7BD8`）→ `b 0x1CA38900`；cave 12 B：`mov w22,#1; strb w22,[x0,#0x138]; b 0xA91BDC`。等价、更直观，但占 cave（与旧探针同址，要确认清场）→ 不如 4B 原位。
- **不要**只 patch `0xA84EAC ldrb w4,[x1,#0x138]`→`mov w4,#1`（`24008052`，PA `0x4_1D4BAEAC`）当修法：它只让 `set_config` 走 ≤1 分支（OHW0←img.W），`calc_strip`/`strip_info_r`/RSZ 的 strip 仍是 2 → 半修，会半新半旧；只可做“只看分支效应”的诊断。
- **不要**只 patch `0xA91BD8` 的 store 或只改 `ctx+0x24` 的一个槽：两个生成者都要一致。

### 2.3 风险 / 回滚（所有候选共用）

- **全部 DRAM-only**：SEN entry/ctx 字段、code patch 字节。**不碰 NAND/eep/loader/program#0/固件包**；不刷机。
- **回滚**：`pdwrite` 写回原字节（数据/代码都行）；代码 patch 要 `ic`。**最终回滚 = 拔电池冷启动**（清 DRAM 字段+code patch+整套 S6/v6/A1 补丁；拔电池后需要重装 S6，不是“恢复原样还能继续”）。**注意 warm 电源周期不回滚数据补丁**（`chain_master` 已记：数据补丁跨电源周期保留）。
- **副作用面**：同一 CE/SEN/LDIV 链也可能被录制/PD/1080/30p/静照消费。写后同轮必看：取景满/左半、录 10 s 文件 1920×1080（不是 1072）、30p 正常、静照不花、AF/PD（accept/main 如有采样）、F1.8 vs F22。任一异常 → 写回或拔电池，**不要叠第二变量**。
- **失败判据要先写死**（例：H3-a 写后仍 `strip=2` → 写的位置不对/被上游重写；`strip=1` 但 `IHW` 仍 3050 → 只是 H3-d 叠加，不算“改了没效”）。

### 2.4 fallback patch 速查（引自 `offline_h3_directread_20261218.md` §4；已核对编码）

| 候选 | fallback（数据写被覆盖时） | 原字节 → 新字节 | PA |
|---|---|---|---|
| H3-a | `0xA91AD8` `and w22,w7,#0xff` → `mov w22,#1` | `f61c0012` → `36008052` | `0x4_1D4C7AD8` |
| H3-a（若 strip 回弹） | `0xA88DF4` `ldrb w25,[x1,#0x24]` → `mov w25,#1` | `39904039` → `39008052` | `0x4_1D4BEDF4` |
| H3-b | cave hook @`0xA91400` → `b 0x1CA38900`，cave 20 B | `a9431404` → `40c5d517`（cave=`041443a985f882d245abc0f2031440f9be3a2a14`） | `0x4_1D4C7400` / cave `0x4_1CA38900` |
| H3-c | `0xA91418 ldr` → `mov w1,#0`（或 `0xA91424 lsr`→`nop`） | `613044b9`→`01008052`（`217c0153`→`1f2003d5`） | `0x4_1D4C7418`（`0x4_1D4C7424`） |
| H3-d | `0xA84FBC ldrh` → `mov w0,#6088`（6092=`80f98252`） | `c00e4879` → `00f98252` | `0x4_1D4BAFBC` |

> 本表是**二线备选**（数据写被重写时才用）；全部 `pdwrite <PA> <hex> sync ic`，写后要**触发一次 set_config**才生效；写前记原 4 B、写后回读；回滚=写回原字节+`ic` 或拔电池。cave 方案须先确认旧探针洞/cave 已清（拔电池），且与以后 v95geom3 的 cave 互斥。

---

## 3. 今天（12-18）的新变数：对 H3 有没有影响？

### 3.1 `sB8`（4/1/0）与 `s8C`：不是几何字段（◆，不影响 H3）

- 位置：**`S+0xB8`**（`S=0x1_15C893D8` → PA `0x4_15C89490`）、**`S+0x8C`**（PA `0x4_15C89464`）。
- 来源：`0x389390` 把 20 B 行（`0x1500DC0`，20 B/行）拷到 `S+0x84..0x94`；`0x389484 str w21,[S+B8]` 写行号。**row4**：`S8C=−1`（3→5 门被 `tbnz #31` 永闭，s98 停 3）；**row1**：`S8C=5`（可到 s98=5→w21=0 停 CALL）；**row0**：半按 row（`0x38DD88` w0=0）。
- 今天观测：ns3 预览 `sB8=4 / s8C=−1 / s98=3 / s16=0` = **照片态 AF 快照冻结**（不是视频预览 AF 在跑）；REC 一按（row257）`eSM 46→42` + `AFM 0→2` + `sB8 4→1`、`s8C −1→5` 同拍出现（`0x33D434` 这次读 9EC==0 → CD=1 → row1）。
- **与 H3 的关系：无。** sB8/s8C 的写者/读者在 `0x389390`/`0x33AC40`/`0x388xxx` AF 状态机里；与 SEN/RSZ/LDIV 没有任何共享写者、也没有任一读点读 sB8/s8C。**不要用 sB8 当几何判据**；但可当 **状态标记**（例如采样时同拍记 `eSM=46,sB8=4` = 预览；`eSM=42,sB8=1` = REC；`eSM=46,sB8=0` = 半按/row0）用来给直读样本贴标签。
- `s8C` 的 −1/5 只影响 `s98` 的 3→5 门（AF），不改任何宽度。

### 3.2 `eSM46→SDM10` ↔ `eSM42→SDM18`：**有关**，但不改“H3 机制”，改“读法/验证范围”

- 两条线（◆ 静态 + 行为）：
  - **预览**：eSM46 → T0[46]=10 → **SDM10 h1v3**（H_win 6084 / V_start 232 / V_win 1138 / Hact 6064 / Vact 1136；`+8A=1,+8C=0,+8D=1,+8E=1`；8-wide 41×19）。**取景/预览跟它**（T0[46] 变→取景变：B′/Option S/345/P1 行为证）。
  - **录制/fill**：eSM42 → T0[42]=18 → **SDM18 h2v2**（H_win 3042 / V_start 26 / V_win 1718 → OVW 1744）。不产 PD（f0c/f28=0）。
  - **文件 1080**：走 VdOut[10]/plan key 10（SDM10 的 h1v3 几何）→ 当前 1080 全幅（361）。
- **对 H3 的影响**：
  1. **H3 的“源/配置半幅”应当只用预览态的 SDM10/h1v3 读数去判**（`strip_num`、`img_in.W`、`LDIV IHW/OVW/OHW0` 目标 6084/1370/6088–6092）。不要拿录制态（SDM18 h2v2，3042/1744）的读数当“H3 半幅”的证据——那是另一条几何。
  2. **REC 一按 eSM 就切 42**：`cam+0x17E4` 46→42（ns3 row257 实测）→ 若「预览 config 跟当前 drive/行」成立，则录中 SEN/RSZ 可能**重配为 SDM18 h2v2** → 临场取景可能变（满/半不定）。**这是今天的新问题，旧数据没有人「录前 vs 录中取景」的逐拍读数（○）**。→ 下一轮直读**必须**在预览态与录中态各采 1 次（至少 `strip_num/img_in.W/h_pix0/IHW/OVW/OHW0/global_out.W`）；同时记行为（录前/录中取景是否变化、文件是否 1080）。
  3. **`SDM18+0x8E=1` 不改几何（◆）**：`+0x8E` 的读者全在「门/状态机」：`0x7F1BB4`（pblm_pas 首门）、`0x7F2940`（layerA flags）、`0x89B744`（g_write）、`0x896D00`（记录构造器）、`0x8AF4C8`、`0x34D870`（=SDM[T0[eSM]]+8E → 6F0=2/state18）、pathB `0x37947C`；**没有 CE/SEN/RSZ/LDIV 读它**（u200/u182 扫描 + b2_reassess §2.6：不改元素值、不改 W/H）。⇒ “SDM18+0x8E 让几何不同” 不成立；它只是把 eSM42/SDM18 也拉进 6F0=2/state18 的 AF 消费侧（并影响 PAS 首门/layerA flags 等）。**H3 修法要把 +0x8E=1 当“不存在的几何变量”。**
  4. **修好 H3 后还要不要考虑 REC 几何？要，但分两层**：
     - **EVF 录中几何**（临场屏）：同上第 2 点，未知 → 读/看。若录中会切到 SDM18 h2v2 而源也 h2v2，则录中也许是满幅（不可假设）；若 H3 修的是预览 SEN entry 而 REC 用另一 entry，REC 不受影响。
     - **录制/fill 几何**（文件/PD 消费）：这是另一条链（eSM42→SDM18 h2v2 + VdOut[10] 1080），**当前正常（1080 全幅、10 s 可录）**。改 H3 若动的是**共享**字段（上游 ctx+0x24、SDM10 body 几何、T0[46]、或公共 SEN entry），可能连带改它 → 必须做“录 10 s 文件 1920×1080 + fill/accept（若可读）+ 30p”回归。**优先选“只影响预览 SEN entry”的字段/局部 patch**；
     - 若 H3 修好且预览 = h1v3 全宽，**不要为了 REC 再去动 T0[42]/SDM18**（历史上 T0[42]→h1v3/routeA/clone18/T0[42]=14 全是录制左半+报错/fatal，不投）。
  5. **`A1` 同名提醒（重要，○ 未定）**：`NEXT_SHOT_PLAN_20261218.md` §3.4/§6.3 明说「a1rt 的 a1 是哪套补丁（C 三元组 vs pick `0x37F524`）没随数据落盘」。今天 a1rt 数据行把 A1 记为 **pick-A1**（`0x37F524 e0053037→2f000014`）——本文按这个口径（它**与几何无关**，只动 accept 之后的 pick）；但 `offline_h3_directread_20261218.md` 按“当前栈有 24B A1→movieCtx”写的 REC 备注。**两者对 H3 预览态判定没有影响**（G0 = eSM46、T0[46]=10；预览 config 仍 SDM10 h1v3）；影响只在 **REC 态**：若真有 24B A1，则 movieCtx/C 槽亦被拉向 eSM42（几何会变）；若只是 pick-A1，REC 就只是 eSM42→T0[42]=18→SDM18 h2v2。**上机前先核 `0x4_1D282740..767` 是否被改（24B）或 `0x37F524`=2f000014（pick），把“当前 A1”钉死**；u148 的 24B C-三元组已证伪/回滚（仍左半）。

### 3.3 今天数据的新增可当“旁证”的东西

- `offline_preview_af_state_20261218.md`：ns3 预览 12.85 s **32/32 列全等**（s78=1、S70 有效、D0=9369、B0=9371、S30=0）→ 预览 AF 是照片态冻结；REC 一起才 `eSM 46→42` 等。**这只说明 AF 状态，不说明取景几何。**
- `offline_rec_s16_shift_20261218.md`：REC 瞬间 s16 0→1757、B0>AC 等；`sB8 4→1` 等是 AF 状态切换。**与 H3 无关。**
- `offline_valid_history_20261218.md`：S6 + v6 门（G3=150）+ A1 pick 的 a1rt 等窗（accept=0 等）；**与 H3 无直接关系**，但确认“当前配置”与“sB8/eSM”读数来源一致（本报告用作配置核对）。

---

## 4. 先做什么：0 变量直读 → 判读到 X 就改 Y

### 4.0 顺序（不要跳过）

1. **不要先写**。先用 `pdstream`（或 `pdmulti` 50 ms）在 **60p 预览（只预览、不录、AF-C 不半按、F1.8、目标动）** 直读 §4.1 的字段（同一拍或 50 ms 内），**重复 3 次**看稳不稳。然后再「按 REC 录 10 s → 录中同读一次 → 停」做 **REC 对照**（回答 §3.2 第 2 点）。
   - 工具签名：`pdstream <base_pa> <n_words> <count> <interval_ms> [sync]`（每次读连续 n_words 个 u32，≤512）；`pdwrite <pa> <hexdata> [sync] [ic]`（写后自回读 match=1；数据写用 `sync`，code patch 加 `ic`）。
2. 用读数在 §4.2 的表里选 **唯一一行**（H3-a/b/c/d 或 H3′-out/不是 H3）。
3. 按 §2 的对应行做**单变量**改 → 回读 → 触发重配置 → 再读 → 行为回归。
4. 若该行改完仍不对 → 看**下一读数**（ex. strip 1 了但 IHW 3050 → 再做 H3-d）。**绝不同拍改两处**。
5. 收尾：写回旧值或拔电池（清 DRAM + 全套 S6 补丁；下次重装）。

### 4.1 直读清单（console 版；PA 见下）

> **怎么找 SEN entry**（与 `h3-console-directread` 代理对齐；表指针已复核：`[0x4_1D4BD0D0]=[0x4_1D4ABF90]=0x1_17875938`、`[0x4_1D4ABFB0]=0x1_172E5FE0`）：读 `usecase 表 0x4_172E5FE0` 的 32 条（每 0x2E0）→ `+0x00` state（活跃 1..6；0/7 不用）→ `+0x04..0x13` 8×s16 pipe 索引。对每个 idx 读 `entry=0x4_17875938+idx*0x2D0`：SEN 候选的判别 = `entry+0x128 == 0x4001`（in_format）、`entry+0x50` usecase_num 回指当前 usecase、`ctx=[entry+0x28]` 的 LDIV 指纹（`ctx+0x3F8` 块）成立、`entry+0x138 ∈ 1..4`、`entry+0x38 ∈ [3000,6100]`。**`sen_pipe_idx` 不是全局单值**（只是 set_config 的 w1 参数）→ 不能硬套一个索引；扫错 entry 的读数会自相矛盾（`Σ up_ctx+0x24 ≠ strip_num`、`h_pix0` 与 img_in 不齐）→ 重找。
> 若 `offline_h3_directread_20261218.md` 给出更细的扫描式（例如 usecase state 过滤、entry 快照合理性），**照它**。

| # | 读什么 | PA（动态前） | 宽 | 期望（60p 预览正常 = h1v3 全宽） | H3 半幅/异常时 |
|---|---|---:|---:|---|---|
| 1 | usecase state / 8×pipe idx | `0x4_172E5FE0 + u*0x2E0`（`+0x00`,`+0x04..0x13`） | u32 / 8×s16 | state∈1..6 | — |
| 2 | **SEN entry.img_in** | `entry+0x30..0x3F` → `+0x38` W、`+0x3C` H | 4×u32 | ≈(0,0,**6084**,**1370**)（6064 也 full） | 3042/3032 等（H3-b） |
| 3 | **SEN strip_num / target** | `entry+0x138` u8 / `+0x139` u8 | u8×2 | **1** / 0 | 2–4（H3-a） |
| 4 | strip_info_r | `entry+0xA8` h_pix[0] u16（`+0xAA` v_pix[0]） | u16 | ≈6084 / 1370 | 3042 |
| 5 | strip_info_w | `entry+0xE8` h_pix[0] u16 | u16 | ≈960 | 480/3042 → **H3′-out** |
| 6 | global_out | `entry+0x94..0xA3`（W=+0x9C） | 4×u32 | ≈960×540/640 | 3042 → H3-c/out |
| 7 | **上游 4 槽** | `entry+0x5e/60/62/64` | 4×s16 | （不要求==-1） | 读到 idx→ `up_entry+0x0/+0xc/+0x28`、`up_ctx+0x20/+0x24` |
| 8 | **SEN ctx in_frame** | `ctx = [entry+0x28]`；`ctx+0x00/02/04` | u16×3 | ≈6084 / 1370 / ≥6084 | 3042 / 半 |
| 9 | **ctx 计数** | `ctx+0x24` | u8 | （本 ctx 自己的计数；**别当上游**） | 记录 |
| 10 | **LRSB** | `ctx+0x2CC` | u32 | **1**（off） | ≠1 → 另记，不混判 |
| 11 | **hmix** | `ctx+0x430` | u32 | **0** | ≠0 → **H3-c 优先** |
| 12 | **IHW 影子** | `ctx+0x406` | u16 | **6088–6092** | 3050 → H3-d |
| 13 | **OVW 影子** | `ctx+0x408` | u16 | 1370（shadow 可旧） | 2052/1744 — 但 **实际=img_in.H** 不是它 |
| 14 | **OHW0 影子** | `ctx+0x41A` | u16 | （shadow 可旧） | 实际=img_in.W/strip h_pix |
| 15 | OH[0]/OH[1]/OHW[1..3] | `ctx+0x40A` / `+0x40C` / `+0x41C/41E/420` | u16 | OHW[1..3]=4/2/2 | — |
| 16 | ch1..3 使能 | `ctx+0x3D8/+0x3DC/+0x3E0` | u32 | — | 记录 |
| 17 | **RSZ 对照** | `RSZ entry = 0x4_17875938+rsz_idx*0x2D0`：`+0x38,+0x138,+0xA8,+0xE8,+0x94` | — | 同全宽 | 判 H3 vs H3′-out |
| 18 | usecase 上游 chain | `entry+0x50/52/66/5e..` | — | — | 判共享/写者范围 |
| 19 | 姿态标记（同时记） | `cam+0x17E4`（eSM）；`S+0xB8`（sB8）；`S+0x8C`；`S+0x98` | — | 预览：eSM46、sB8=4（或 0/1 视 AF）；REC：eSM42、sB8=1 | 用来给样本贴“预览/录制/半按”标签 |

> **读数守卫**：只读 `0x4_00000000..0x4_80000000` 的 PA；entry/ctx 指针高 32∈{1,4} 且低窗合理；`W/H` 在 [0x40,0x1000] 类才信。读错地址/错 entry 的读数**不要**拿来下结论（先校验 `Σ up ctx+0x24 == strip_num`、`strip_info_r.h_pix[0]` 与 img_in 对齐）。
> **别读 MMIO `0x16003000`** 作主判据（u200/u248 已说）；本报告的“实际写入值”由 `img_in/strip/shadow` 推出来。
> **Y/C 缓冲采样**（判 H3 数据半幅 vs 输出半幅）不在本报告范围；沿用 geom3 的 `d_yc_ok` 守卫思路；**无守卫不读** `0xC_9F…`。

### 4.2 读数 → 结论 → 改什么（单变量决策表）

> 「同一拍」= 同一次 pdstream/pdmulti 采样。先看有效性（条目 1/2/3/8/10 到位），再看 `hmix`，再按序。
>
> **G0（时机门，directread §3.2）**：先读 `eSM=cam+0x17E4`（PA `0x4_172BDBC4`）**==0x2E(46)** 且 `T0[46]`（PA `0x4_1EAD48C8`）**==0x0A(10)**。`eSM=0x2A(42)`=录制态（等回预览再读）；`T0[46]≠10`=别的配置；G0 不过 → 不判 H3。

| # | 读到的组合（60p 预览；按优先级自上而下） | 判定 | 改什么（只做这一行） | 改后应看到 |
|---|---|---|---|---|
| 1 | **`ctx+0x430≠0`**；`img_in.W≈6084`；`strip=1`；`rsz_global_out.W≈3042`（`go_half`） | **H3-c** | `ctx+0x430=0`（u32，PA `ctx+0x430`）；被重置才试 `0xA9141C` patch（仅诊断） | 再读 `global_out.W≈960`；`img_mix=0`；看是否仍左半 |
| 2 | `strip_num 2–4`；`img_in.W≈6084`；`sir0≈3042`；`OHW0` 实际（由 strip>1 → sir0）3042 | **H3-a** | **改上游 `ctx+0x24`（Σ→1）**；或 2×4B code patch（§2.2 B） | `strip=1`；`sir0≈6084`；OHW0=6084；OVW=1370；`IHW` 看下一个 |
| 3 | `strip=1`；`img_in.W≈3042`；`sir0≈3042`；OHW0（≤1→img.W）3042 | **H3-b** | `entry+0x38`→6084；若 `+0x3C`≠1370 → 也→1370（同属 img_in，一起） | `sir0≈6084`；`OHW0=6084`；OVW=1370 |
| 4 | `img_W≈6084`；`strip=1`；`sir0≈6084`；`siw0≈960`；`go≈960`；**但 `IHW≈3050`**（其余影子可能旧：OVW 2052/OHW0 3004 不是判据） | **H3-d** | `ctx+0x406`（u16）→ **6088–6092**（写 2B；推荐 6088 或 6092 与旧 h1 值一致；u200 说 6088–6092） | `IHW≈6088–6092`；行为看满幅/花屏 |
| 5 | 源全宽（`img≈6084`,`strip=1`,`sir≈6084`）但 **`siw0` 或 `rsz global_out.W`≈480/3042** | **H3′-out** | 本轮不改字段；记录 `strip_info_w/global_out/rsz_out` 与 MEM `ctx+0xD84`；下一轮追写者 | — |
| 6 | 上面 2/3/4 的组合（如 strip=2 且 img_W=3042；或 strip=1 img=6084 且 IHW=3050） | 叠加 | **按 2→3→4 的次序一次一个**：先做 strip；回读后再判 img；再做 IHW | 每步后重读整组 |
| 7 | 全宽 + IHW≈6088 + OVW 1370 + Y 右半有图（`Y_RIGHT_IMAGE`） | **不是 H3/H3′-out** | **停**：不写；核采样时序（是否 idle/旧快照）、显示面/VOU/MONI、行为是否仍左半 | — |
| 8 | `OVW≈2418` | h1v1 竖窗错配（SDM11 类） | 不要按 H3 字段乱改；回查 SDM/T0/请求错配 | — |
| 9 | `rsz_n=sen_n=0`、`d/slot` 有数（只适用旧探针）/ 读不到合理 entry | 未采到（不是假设错） | 重找 entry/等流建立后再读（进普通模式/预览后采，不要在 idle） | — |
| 10 | `strip=1`、`img=6084`、`sir=6084`、`ihw=6088`、`siw=960`、`go=960`、`hmix=0`，但屏仍左半 | 静态全正常 ⇒ 不是字段级可解 | 停；下一步查 Y 缓冲/显示面（不要改 CE/LDIV） | — |

**关键判读陷阱（u248 §3.4，复核）**：
- 你读的 `OVW/OHW0` 是 **shadow 原值**，不是 HAL 实际值（实际 `OVW=img_in.H`、`OHW0=img_in.W`（strip≤1）或 `sir0`（>1））。**别因 shadow 2052/3004 就判“LDIV 半”**。
- 只有 **IHW** 是 shadow 直通（`ctx+0x406`）→ 它是 H3-d 的唯一宽度候选。
- `ctx+0x24` 是 **SEN 本 ctx 自己的计数**，不是上游的；上游计数在 `up_ctx+0x24`。

### 4.3 不投清单（保持 u248；本轮复核）

- 显示表 `0x1_1EAD8370`、VdOut `0x1_1EAF1280`、descB、TG、`0x1_0FABD318`、PUB/GW、`0x102C4D0/0x102C6E0` 裁剪、CE 面积：**全负**，不再投。
- 直接写 LDIV MMIO `0x16003000+…`、LRSB、h-mix 开关盲改：**不投**（无回滚/不透明）。
- 4 个候选同拍一起改 / strip 仍 2 时先改 img_in / 只改 shadow OVW 当修法：**不投**（半新半旧、不可归因）。
- `T0[42]` 改动、`T0[46]=23`、SDM18 原地 h1v3、41×19/41×13 网格、`T0[46]=7` 当修复：**不投**（T0[46]=7 仅诊断）。
- A1（24B C 三元组，已证伪）、`sdm8c/sdm7c`、`W06/W34`、`E4`、41×13、路由 A/eSM63/clone18/B′/Option S：不投。
- 改 sB8/s8C：不投（AF 状态、与几何无关）；把 sB8 当几何判据：不要。
- 无守卫读 `0xC_9F…`/旧 VOU/MMIO；写 NAND/eep/固件包：红线。

---

## 5. 上机前检查清单（console-only，04da:2380）

### 5.1 前置（0 写）

- [ ] **只走 04da:2380 console**（`root` shell）。**不进 2370 服务模式、不用 EL3 写桩**；确认 conloop v3 在（`deploy_conloop_v3.sh` 已跑）；电源周期前先 `console.py unbind`（否则下次不枚举，SOP）。
- [ ] 推送 `pdstream` / `pdwrite` / `pdmulti` 到相机 `/tmp`（console.py push）。
- [ ] **配置回读**（现有栈 S6 + v6 门 + A1 pick）：
  - `T0[46]=10`（`0x4_1EAD48C8`）、`T0[42]=18`（`0x4_1EAD48B8`）；T0 4×u16=`0x4_1EAFA002/004/010/012` = 4/1/4/1；
  - A0=`0x4_1EAFA008/00A/018` = 6064/334/334；`SDM18+0x8E`=`0x4_1EAF99EE`=01；
  - `NOP-1`=`0x4_1CDB3CE8`=1f2003d5、`NOP-2`=`0x4_1CDBF69C`=1f2003d5；
  - v6 门开：`0x4_1CDB1458`=81008052、`0x4_1CDB14E8`=82008052（x4[0x0C] 1→4）；**G3=150 stock**；**A1 先确认是哪套**：`0x37F524`=2f000014（pick-A1，今天 a1rt 数据行口径）还是 `0x4_1D282740..767` 被改（24B C 三元组；NEXT_SHOT_PLAN §6.3 说未落盘）——两套对 H3 预览判定无影响，但 **REC 几何**不同（§3.2-5）。
  - 任一不符 → 停手、回读、重装（不在带病读数上做 H3 结论）。
- [ ] **基线行为**：60p 预览左半（或拍照留证）；录 10 s → 文件 1920×1080；30p 正常。记录 AF 区/姿势/焦距（AF-C 不半按、F1.8、目标动）——与 u248/geom3 计划同姿势。
- [ ] **读 §4.1 字段**（预览态）：3 次采样；记录**原值**与 `eSM/sB8/s98` 标签；确认 `Σ up_ctx+0x24 == strip_num`、`entry` 合理性（否则重找）。
- [ ] 如需 REC 对照：录 10 s → 录中同样读一次（`strip/img_W/h_pix0/IHW/OVW/OHW0/global_out` + `eSM=42`）→ 停。**只读，不改**。
- [ ] 选**唯一一行**（§4.2）；写死“成功/失败判据”。**不要**在同一轮改两个字段。

### 5.2 写（仅当 §4.2 命中且已记录旧字节）

- [ ] 记录：PA、长度、原字节、新字节、写入命令、期望读数、回滚命令（写进本次 log）。
- [ ] 数据写：`pdwrite <PA> <hex> sync`（不需要 `ic`）；code patch：`pdwrite <PA> <hex> sync ic`（刷 I-cache）。**写前再读一次该地址确认没变**。
- [ ] `pdwrite` 返回 `OK pa=0x… n=… match=1`（否则不继续）。
- [ ] 立刻 `pdstream` 同 PA ×20（50 ms）：**值在不在 / 抖不抖 / 会不会被同拍重写**。
- [ ] 触发一次重配置（切模式 / 开录）→ 再 `pdstream`：`strip/img/h_pix0/IHW/OVW/OHW0` 是否符合预期。
- [ ] **只改一处**：若读数是叠加（ex. strip=2 且 img=3042），写完 strip 后重新读整组，再决定是否做下一步。

### 5.3 行为回归 + 回滚

- [ ] 行为：预览取景 满/仍左半（同姿势拍照）；录 10 s → 文件 1920×1080（不是 1072）；30p 正常；静照不花；AF/PD 现象（如可读 accept/main 更好）；F1.8 vs F22 若条件允许。
- [ ] 读数对账：`strip=1`、`sir0≈6084`、`OHW0=6084`、`OVW=1370`、`IHW=6088–6092`、`siw0≈960`、`go≈960`、`hmix=0`。
- [ ] **回滚**：`pdwrite` 写回原字节（代码 patch 要 `ic`）→ 再读确认；或**拔电池**（清 DRAM 字段 + code patch + 全套 S6/v6/A1 补丁；拔电池后需重装 S6）。
- [ ] **warm 电源周期不是回滚**（数据补丁跨电源周期保留）。
- [ ] 结束清场：拔电池（本报告所有字段/补丁均为 DRAM，不写 NAND）；若相机异常（黑屏/掉线/USB 超时/花屏/异响）**立即拔电池**。

### 5.4 红线（不变）

- 不写 NAND（`/dev/nvmd0`）、不写 eep、不改固件包、不碰 loader1/program#0/compress_pr/启动区。
- 不进服务模式/不装 EL3 桩（本任务路线）；不 `PLAY+半快门`；不无守卫读 `0xC_9F…`/旧 VOU/MMIO。
- 只写已记录、已回读的 DRAM 地址（PA 在 `0x4_00000000..0x4_80000000`）；先记旧值，能一键写回。
- 一次只改一个变量；不改 sB8/s8C、不改 T0[42]、不碰 `T0[46]` 10→7 之外的历史死路（7 仅诊断）。

---

## 6. 旁路 / 不修字段的路线（逐一结论）

| 旁路 | 做法 | 结果 | 判定 |
|---|---|---|---|
| **`T0[46] 10→7`**（`0x4_1EAD48C8` 4B） | 回 stock SDM7 h2v2 | **已知满幅**；失 h1v3/PD/1080 | **只作诊断**，不是修复（u248/历史） |
| **`row109.eSM 46→42`**（`0x4_1EAD64B0` 4B：`2E→2A`；row110 对应 30p MP4 另有） | 让预览 config 走 eSM42→T0[42]=18→**原厂 SDM18 h2v2** → 预测取景满幅 | **失预览 PD**（SDM18 不产 PD：f0c/f28=0）；**`snapshot+0x94`（`0x4_11F2BDC4`）若随行变 42 → D/文件走 SDM18→VdOut[18]=3042 → 1080 可能变 1072**；T1[42]=video vs T1[46]=live 行身份冲突/O/PD 归属。**备选，只作最后手段**；做前先读 `0x4_11F2BDC4`、`0x4_15D28F74`；u248 说失预览 PD | **仅备选**；高风险；不先投 |
| **`T0[46]=23`**（SDM23 原生 h1v3） | — | 满屏洋红/1072（历史 345）；3:2/1352 竖窗不配 | 不投 |
| **SDM1 路由**（eSM46→T0[46]=1 → SDM1 h1v1，或 row109→34） | 借用 30p 的 SDM1（6084×4070，7-wide，+8E=1，每帧 PD） | 纸面：h1v1 分辨率/竖窗（4040 vs 3408）→ 16:9 目测会变（3:2）；7-wide PD 与 S5 消费侧 8-wide 几何不配（未测）；高概率花屏/错比/PD 异常 | **不投**（仅当其它全死才讨论；需静态先算 SDM1 与 S5 消费侧 41×19 的兼容） |
| **改 SDM10 自身几何**（Hact/h/V_win） | 让“config 宽度”去适配半幅源（如把 Hact·h 改成 3042） | 等于把 config 也变 h2v2（失 h1v3/PD/1080）；或拉伸画面；且 SDM10 是 PD 唯一来源（8-wide 供体） | 不投 |
| **30p 模式正常** | 30p 走原生 SDM1 h1v1，正常 | 不修 60p；不能替代 | 不是旁路 |
| **A1（24B）/ A1 pick** | 24B 已证伪（仍左半）；pick-A1 只动 pick、不碰几何 | 与 H3 无关 | 不投/无关 |
| **抬高/压低 v6、G3、G2…** | AF 侧门 | 与宽/几何无关 | 无关 |
| **显示层/VdOut/descB/TG/CE 面积/PUB/GW** | — | 全负（u182/u200） | 不投 |
| **hmix 关（H3-c）** | 见 §2 — 不算旁路，是候选 | 若命中 H3-c 才是真修法 | — |

**结论**：**没有“不修字段、保 h1v3/PD/1080”的已验证旁路。** 两条已知满幅路都以丢弃 PD/1080 为代价：`T0[46]=7`（唯一已知满幅，只诊断）和 `row109→42`（预测满幅、失预览 PD、可能失 1080）。**H3 修法是唯一能保 60p h1v3 PD 的来源**。

---

## 7. 边界 / 未决（诚实）

1. **写者未定**：`img_in (+0x38/+0x3C)`、`ctx+0x3F8` 影子、`ctx+0x430` 的 writer 在 CE 区以外（◆ 扫描：CE 区无直接 store）。**它们是“写一次”还是“每 config 重写”是 ○** — 只有 §4.1 采样 + 写后回读能答。
2. **上游具体是哪个 pipe / ctx**：未 live；§1.1 给的是读法与判据。v95geom3（未上机）也没采上游；需靠 console 直读 `entry+0x5e/60/62/64`。
3. **REC 态是否重配 SEN/RSZ**：未 live（旧数据没人录中读 CE 字段）→ §3.2 必须补。
4. **h1v3 的 `img_in.W` 是 6084(H_win) 还是 6064(Hact)**：◇；目标值按 6084（H_win）与既有 LDIV OHW=6084 一致；若读到 6064，_wclass 仍 full，但改的目标建议跟同源（别把 6064 改成 6084 只为凑数——先确认）。
5. **`ctx+0x24` 是否被共享**：改上游计数前用 usecase 表核引用；共享则优先 code patch。
6. **本轮未执行**任何 stage/apply/pdwrite/连相机；所有写操作只是纸面方案，**不预授权**。`offline_h3_directread_20261218.md` 已于 17:49 落盘（436 行）；本文 §1.4/§2.4/§4.1 已并入其地址表与 fallback patch；以它的绝对地址表 + 本文的修正口径为准。

## 8. 引用（只读）

- 主：`work/round11/evf_h3_fix_offline.md`（u248，§0/§2–§6）、`evf_h3_decompile.md`（u200）、`evf_ce_imgpipe.md`（u192）、`evf_upstream_3042.md`（u182）、`geom3_probe_plan.md`（u203）、`chain_master_20261216.md`、`MASTER_CHAIN_BIBLE_20261218.md`。
- 直读方案（同日 17:49 落盘）：`work/round11/offline_h3_directread_20261218.md`（表/ctx 绝对地址表、8 entry key 地址表、§3.2 判读树、§4 fallback patch、§5 geom3 2380 stage）。
- 今日变数：`work/round11/offline_preview_af_state_20261218.md`（sB8=4/s8C/s98）、`offline_rec_s16_shift_20261218.md`（REC s16/sB8 4→1）、`offline_valid_history_20261218.md`（a1rt/S6 配置）。
- 旧决：`work/round11/evf_lefthalf_fix.md`（u148 行为表 P1/B′/Option S/361/345）、`evf_left_half_deep.md`（u158）、`row109_audit.md`、`offline_request_mix_20261217.md`、`offline_esm_rows_20261217.md`、`b2_reassess.md`（+0x8E 消费点表）、`6f0_cause_or_effect.md`。
- 工具：`work/dbgacm/pdwatch/{pdstream.c,pdwrite.c,pdmulti}`、`work/round11/HANDOVER_20261217_1845.md`（console 路线/conloop v3）、`work/dbgacm/console/`。

---

*只写本文件；未改其它文件；未连相机、未跑 stage/apply/pdwrite；未连 QEMU；NAND 零写。*
