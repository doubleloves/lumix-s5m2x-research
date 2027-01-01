# round11 · offline：block0 的 0x7FFF/3 写者全举 ＋ 0x37AD28 特殊支触发链 ＋「只能来自 stage B invalid」重评

> 2026-12-18 10:30–10:55｜子代理 `a7fff-writers-review`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM/DRAM。**只新建本文件** `work/round11/offline_7fff_writers_review_20261218.md`，未改任何其它文件。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`；capstone 5.0.7；临时脚本只在 `/tmp/w7f/`）。
> 地址口径：**file** = app 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。**本文指令地址一律 file。**
> 对象：`ctx=0x1_15C0C1E0`、`W=0x1_0F870000`、`PD_CTX[slot]=0x1_15C22500+slot*0xE2B8`；`block = PD_CTX[slot]+8`（0x379AE0 的 x2/x21/x28）、`block0 = block+0xAEA4 = PD_CTX[slot]+0xAEAC`、`block1 = block+0xC710`；`DTO=0x17180180+idx*0xE2B0`；cold 后 `block ↔ DTO` 同偏移。`block0+0x10` = s16[779] 基址、`block0+0x628` = u32[779] 基址。
> 证据级：**◆** 逐指令/逐字节/纯算术｜**◇** 控制流+读数自洽的强推断｜**○** 缺 live / 未证。
> 引据（只读）：`offline_h3_mechanism_20261218.md`、`offline_stageb_invalid_20261218.md`、`offline_h2_face_flag_20261218.md`、`offline_coldhot_status_20261218.md`、`offline_h3_quant_20261218.md`、`offline_function_preview_pd_20261217.md`、`offline_block1_dup_20261217.md`、`invalid_s16_deep.md`、`offline_pickmode_statics_20261218.md`、`offline_cg60e_flip_20261218.md`、`offline_valid_history_20261218.md`、`NEXT_SHOT_PLAN_20261218.md`。

---

## 0. 一页纸（◆/◇/○，先看这 30 条）

### A. 写者穷举（问 1；全部本轮 capstone 重读）

1. **◆ block0 s16 的「新值 0x7FFF」写点全镜像只有 2 个，且都在 `0x379AE0` 一个函数里**：
   - **P1 `0x37A7EC`**：`strh w3,[x1,#4]`（`w3=0x7FFF`，`0x37A7D8` 装入）——**主 eval invalid**（`0x37A7AC–0x37A7D4` 四条件）；同分支随后 **`0x37A804`** `str w1,[x0,#0xc]`（`w1=3`）写 u32=3。**s16 与 u32 成对、同一次 eval、同一条 invalid 分支**。
   - **P2 `0x37AE10`**：`strh w10,[x2,#4]`（`w10=0x7FFF`，`0x37AD98`）——**0x37AD28 特殊支**；同分支 **`0x37AE24`** `str w8,[x2,#0xc]`（`w8=3`）=u32=3，另 **`0x37AE28`** `strb w21,[x0,#0x403]`（w21=1）写第二表 `block0+0x155F+idx`。
   ⇒ **「0x7FFF×779 ＋ 3×779」这个联合观测的候选写点全集 = {P1, P2}**（P2 是 h3 报告新发现、本报告复核成立）。
2. **◆ u32=3 的另一半**：除 `0x37A804`（main invalid）与 `0x37AE24`（特殊支）外，全镜像无第三处把 3 写入 block0 u32 表。valid 支的三档只有 **0/1/2**（`0x37AB98`/`0x37ABB8`/`0x37AC30`），`0x37AB6C` 判 w6 后必落其中之一。
3. **◆ 另有 2 个「搬运型」s16 写点 = `0x37A8F4` / `0x37A95C`**（`strh w18,[x1,#4]`）：ROI 边界成对搬运，**同址还搬 u32**（`0x37A910`/`0x37A978`，`ldr w1,[x11,#0xc]; str w1,[x0,#0xc]`；s16 是 `ldrsh`→`strh`）。它们**不产生新值**：源格是 0x7FFF/3 则目标格也变成 0x7FFF/3（传播），源是 valid 则照抄 valid。只有 `[sp+0x100]>0`（ROI 窄于 41 宽时的边界补）才走。**不是 a1rt 全表 0x7FFF 的独立来源**。
4. **◆ 还有 2 个会写 s16、但不可能解释 (0x7FFF, u32=3) 对的数值写点**：
   - **`0x37AB80`** valid 写 s16（`sxth` 后 `strh`）——**纯数值上**可能算出低 16 位 0x7FFF，但同格 u32 必是 **0/1/2**（不是 3）⇒ 与观测矛盾；
   - **`0x37B164`** delta 加写（`0x37B030–0x37B184`：对 ROI 每格 `ldrsh old; if old==0x7FFF skip; old += w9; strh`；`w9=ldrsh[sp+0x118]=row0*41`，`w9==0` 时整段跳过）——**不动 u32**；只在旧值恰为 `0x7FFF−w9` 时凑出 0x7FFF，不可能让 779 格同时成立。
5. **◆ 唯一的整块拷贝 `0x37B014`**（cold：`memcpy(PD_CTX[slot]+8 ← DTO, 0xE2B0)`）不会带 0x7FFF 进来：**每个 job 在 `0x8BC0D0` 里先 `memset(DTO_slot,0,0xE2B0)`**（`0x8bc154–0x8bc178`，`bl 0x25c`；slot=`w22=[job+0x194]≤4`），而 DTO block0 区（`0xAEA4..0xC710`）**没有任何写者写 0x7FFF**：`0x714820` 的 DTO 写点最大到 `0xAE9F`（`0x713580` 到 `0xAEA1`）、`0x714C50` 只写 `0xA074/A07E` 一带；在 0x370000–0x720000 扫 `[0xAEA4,0xE2B0)` 的立即数 store = **0 条**。⇒ cold copy 给的是 0x0000/0（flag0=0 或 ROI 空时「清」也是 0 不是 7FFF）。
6. **◆ boot/init 没有 0x7FFF 初始化**（问 1 第一项）：
   - `PD_CTX` 基址 `0x1_15C22500` 的 **64-bit 字面量全镜像只有 2 处**：`0x37B200`（被 `0x37AF10@0x37AF58` 用，写 `PD_CTX[slot]`）与 `0x37B778`（被 `0x37B720@0x37B74C` 用）。**无 ADRP 目标命中 PD_CTX 页（0 条）**；**无其它 movz/movk/立即数编码（0 条）**。
   - `0x37B720` 的唯一写是 `str wzr,[PD_CTX+idx*0xE2B8]`（**只写 slot 首 u32=0，不碰 block0**）；全镜像唯一入边 `0x379824 cbz x0,0x379a6c`（`0x379820 bl 0x37B650`），`0x37B650` 恒返回 `ring+idx*0xdc`（`ring=0x1_15C21EF8`，非 0）⇒ **静态不可达**。
   - `PD_CTX` 不在 file 映射（file 段 VA 从 `0x1_1CA36000` 起，`0x1_15C22500` 在其下）⇒ BSS、初值 0。**无 memset 0xFF、无循环写 0x7FFF 的 init**（对 `0x379AE0` 的 memset 同款检查：只有 `0x37A2F8`/`0x37AD38` 两个 `bl 0x25c`，都是 0x30B 位表/第二表；`0x37AF10` 内 0 个 `bl 0x25c`）。
7. **◆ `0x37D310`（record init）不碰 block0**（问 1 第二项）：全镜像唯一 caller `0x357B80`（ctx 初始化）；它只清 **16 个 record 槽**（`0x1_0FD61E18` 与 `0x1_0FD6B4D0` 的 16×0x96B8 拷贝，`0x37D41C–0x37D43C`）、**8 个 P 单元**（`0x1_0FDFBE9C`，步 `0x3498`，`0x37D45C–0x37D480`）、`P_cur=0x1_0FDF8998`（0x3498，`0x37D494–0x37D49C`）。其 6 个字面量（`0x37D4C0..0x37D4E8`）无一落在 `0x15C2…`（PD_CTX 范围）；其 callees 只有 `0x98B460`(log)/`0x10A4`(memcpy 到 record)/`0x25C`(memset 到 record)。⇒ **record 表重置 ≠ block0 清**。
8. **◆ 没有 SDM / session / 模式切换的 block0「清」写**（问 1 第三项）：PD_CTX 地址构造只有 §A-6 的两处；唯一能把 slot 指针带出 `0x37AF10` 的是栈上 `{code, slotptr}`（`0x37AF80 str x20,[sp,#0x48]`）→ 回调 `0x3796D0/0x379730` → **`0x37DC50` snapshot（只读）**。`0x37DC50` 只 `memcpy` 到 P；`0x37C400` fill 只写 record 表；`0x37DCD0` commit 只写 P/R；`0x38A200` reset 包不引 PD_CTX。全镜像没有「mode/SDM/session 切换 → 写 block0」的边。**能「清」block0 的只有 cold `0x37B014` memcpy（源=0，见 §A-5）与不可达的 `0x37B720`（首 u32=0，不碰 block0）**。
9. **◆ 其它函数对 `PD_CTX+0xAEAC+0x10` 的写者（全镜像搜）= 0**：`0x379AE0` 只被 `0x37B02C` 一条 BL 进入，`0x37B02C` 只在 `0x37AF10` cold 路径；`0x37AF10` 无静态 BL/B（只由 `0x849700` 的 `br x2` 进，callback 表 0x849740 登记）。`0x379AE0` 内 7 个 BL 里，`0x790DB0/0x790DC0/0x790420/0x78F6E0` 只拿 `w0/w1/w2` + 栈指针（`x3=sp+0x170`、`x4=0`），不拿 block 指针；`0x25C` 只碰位表/第二表。⇒ **对 block0 s16/u32 的写者全集 = 上述 P1/P2 + 搬运 2 点 + valid/delta + cold copy**。

### B. 0x37AD28 特殊支触发链（问 2）

10. **◆ 唯一入口**：`0x37AD28` 在全镜像的引用**只有 1 条** = `0x37A2A4 tbnz w0,#0,#0x37AD28`；无字面量、无别处分派。
11. **◆ 0x37A288 门在每次 `0x379AE0` 调用都必过**：对 `0x379AE0–0x37AF10` 做 CFG 可达性（截断 0x37A288 后）——从入口出发**没有任何路径能到 ret**（唯一 ret = `0x37A2DC`）；`0x37A2A8` 的 5 个前驱全部在门内（`0x37A290`/`0x37AD44`/`0x37AD54`/`0x37AD70`/`0x37AE48`）。它位于 stage B、stage C 之后、公共尾之前；**ROI 空/flag0=0 也会走到**。
12. **◆ 门的顺序（逐指令）**：
    ```
    0x37A288  ldr  x0,[sp,#0xc8]        ; x0 = block+0xA000（0x37A218 由 x28=block 算）
    0x37A28C  ldrb w0,[x0,#0x74]        ; block+0xA074 = cold copy 的 DTO+0xA074  ← 门A
    0x37A290  cbz  w0, 0x37A2A8         ; =0 → 不走
    0x37A294  adrp x0,#0x37a000 ; ldr x0,[x0,#0xee8]  ; = 0x1_15C0C1E0 = ctx
    0x37A29C  ldr  x0,[x0,#0x818]       ; = 0x1_0F875C02（0x357B58 登记；字面量 0x357CB8）
    0x37A2A0  ldrb w0,[x0,#1]           ; = W+0x5C03  ← 门B
    0x37A2A4  tbnz w0,#0, 0x37AD28      ; bit0=1 → 特殊支
    ```
    进门后（`0x37AD28–0x37AE48`）还要：**门C** `0x37AD40 ldrb w0,[block+0xADE0]`=flag0≠0；**门D** `0x37AD48–0x37AD54`：`[block+0xADE0..0xADE4]` 读 recval0=`[block+0xADE4]&0xff` 必须 ==0；**门E** ROI 非空（`0x37AD58–0x37AD70`：读 block0 头 `block+0xAEA9..0xAEAC` = col0,row0,W,H；`H≤0` 或 `W≤0` → 退）。
13. **◆ 进门前先 `memset(block0+0x155F,0,0x30B)`**（`0x37AD28–0x37AD38`；x0=x28+0xC403，`x28=block`；`0xC403+0xAEA4 偏移关系` → block0+0x155F）。**这个 memset 在门C/D/E 之前**：门A/B 一过就清；即使后面 flag0=0/recval0≠0/ROI 空退出，第二表也已被清 0。
14. **◆ 逐格写什么（几何/索引）**：按 **block0 头 ROI** 遍历 `row∈[row0,row0+H)`、`col∈[0,W)`（`W×H`，正常 41×19=**779 格**）；`idx = 41*row + col0 + col`（**带 col0**，与主 eval 的 idx 同式；`w13=w4−2`、`w4=−139*row`、`w1=180*row+col0+2+col`）→ 4-phase 索引 `180*row+col0+2+45*b`（b=0..3；`0x37ADB4–0x37ADF8` 四个 `ldrb`，offsets `w1, w1+45, w1+90, w1+135`，都加 `0xA0000..` 后的 `+0x7E` ⇒ `block+0xA07E`）。**和 = Σ4 > 2（即 ≥3 个 phase 字节非 0）才写**：`0x37AE10 s16=0x7FFF`、`0x37AE24 u32=3`、`0x37AE28` 第二表=1；**和 ≤2 的格不动**（保持主 eval 的结果/无写者）。
15. **◆ 只写 block0，不碰 block1**：全部地址用 `x28=block`（`block0=block+0xAEA4`），flag0/recval0 也是 `block+0xADE0/+0xADE4`（face0）；循环里没有 face 变量、没有 `+0x186C` stride。**block1 的 s16/u32/第二表一字不动**。
16. **◆ 它不修改 w11/主判、不是「预先整块写 0x7FFF」**：只有 `sum4>2` 的格被覆盖；**所以「一次触发」≠「写满 779」**。要由它单独造成「779 全 0x7FFF + u32 全 3」，必须 **ROI 内 779 格全部 sum4>2**（或其余格早已被主 eval 判 invalid）。**A07E 图的密度从未 live 读（○）；这是 M2 能否单独解释 a1rt 的硬门槛**。

### C. 上游：谁写 `DTO+0xA074` / `DTO+0xA07E`（问 2 中段）

17. **◆ 唯一写者 = `0x714C50`**（唯一 caller `0x713ADC`，在 `0x714820` gate 之前；x0=job0x260、x3=DTO、x1/x2/x4 为工作缓冲）：
    - `0x714D14 strb wzr,[DTO+0xA074]`（先清 0）；`0x714D18 ldrb w1,[job+0x230]`，**=0 → 直接 return**；`0x714D2C` 按 `job+0x1AC`(mode) 走 `{3,4,5,6,7,8,9}`（0/1/2 → log+return）；`0x714EAC–0x714EC0` 要 `job+0x1B4∈{0,1}`（=0→`0x714FFC`，=1→`0x714F10`，否则 log+return）；`0x714F54 ldr x0,[job+0xB0]`，**=0 → 只执行 `0x714F6C–0x714FD4` 把 DTO+0xA07E 图清零后 return（A074 仍留 0）**；≠0 → `0x715008…` 主归约循环，走到 `0x714E58–0x714E60` 才 `strb w0=1,[DTO+0xA074]`（同时 `0x714E64` 写 DTO+0xA076..0xA07D 四个 u16 几何）。
    - A07E 图：`0x714F18` 先清零；`0x714DDC strb w0=1,[x25=DTO+0xA07E, x21=idx]` 只对满足内层条件的 element 置 1（0x714D5C–0x714DD8 的多重比较；逐条语义 ○）。
    - **`job+0x230` 的来历（◆ 新读）**：`0x37B4C4–0x37B4DC`：`w0 = (desc8[+0x178]≠0) ? W[0x5C54] : 0`（`x22=desc8`；`+0x178`=recval1=2（正常）→ `W+0x5C54`=1）。⇒ **正常 60p 此门=1**。
    - **正常 60p 的 job：mode=5（`0x37B394` 硬写）、job+0x1B4 = S 的 cset(0/1)、job+0x230=1 ⇒ 前 3 个门都过**。剩下只取决于 `job+0xB0`（○ 未解；`0x8BC0D0` 从 job+0xB8 拷进 job0x260+0xB0）与 `0x715008` 循环能否走到 `0x714E58`。**A074 是否常为 1：○（没采过）**。
18. **◆ `W+0x5C03` 的写者/静态性**：`ctx+0x818`=0x1_0F875C02（`0x357B58`，字面量 `0x357CB8`）→ `[+1]`=W+0x5C03。全镜像**没有对 `#0x5C02/0x5C03` 的直接 store**（0 条；`offline_pickmode_statics` 同结论）；W+0x4000 起是 EEP 参数副本区 ⇒ 启动时随 EEP 副本带入的静态字节。**13:37 live `W02[0..1]=0,0`**。**bit0 全镜像只有 `0x37A2A4` 一个用法**（bit1=0x387D80 跳过、bit2/3/4/6/7/5 各有别用；`offline_pickmode_statics`/`offline_list_flag_7a1`）→ 像「专给此覆盖支的功能位」；**a1rt 未读（○）**。
19. **◇ 触发概率（结构性结论）**：
    - 若 **a1rt 的 W+0x5C03 bit0=0**（与 13:37 同机 EEP 一致、且 A1 只改 C 三元组不动 EEP）⇒ **M2 概率=0**（门B 一票否决），只能回 M1/M3。
    - 若 bit0=1 且 `DTO+0xA074` 成功为 1 ⇒ 特殊支**每个 cold job 完成都会跑**。a1rt preview-A 约 **678 个 job**（w27p→job 量级；见 NEXT_SHOT_PLAN §3.2）⇒ 不是「极小概率偶发」，一旦门开就是**整窗常态**；若它常开，任何窗的 block0 都会被反复覆盖——旧窗只有 16:04 的 `block0 s16[0:40]` 全 0x7FFF + `block1 s16[21]=−1109` 的**不对称**（只 block0 全 invalid）与「M2 只写 block0」相容，但那是**另一 boot、前 40 格、无 W03 读数**，不能当证据（且正常主判下 block0 的 valid 条件 w11≥1 比 block1 的 w11≥2 宽，理应 block0 更容易有 valid ⇒ 这处不对称**值得注意**，见 §4.3）。
    - 「它一次能写满 779 吗」：**只写 `sum4>2` 子集**；能否 779 全看 A07E 密度（○）。**M2 单独解释 a1rt 的必要条件 = 该 job 的 A07E 在 ROI 内 779 格全部 sum4>2**（或与主 invalid 的并集覆盖 779 且没有遗留 valid 格）。就现有信息，**这是「未证、需读 A07E」**，而不是静态可判。
    - **量级粗算（◇，iid 玩具模型，只为说明门槛）**：a1rt 的 `mean(w11)=Δnb7c/eval≈0.053`（NEXT_SHOT_PLAN §3.2）⇒ 主 eval valid ≈5%（~40 格/块）。M2 要**单独**把一块刷成全 invalid，须这 ~40 个 valid 格都落进 `sum4>2`。设每 phase 被 A07E 标 1 的 iid 概率 q，`P(sum4>2)=4q³(1−q)+q⁴`：q=0.5→0.31（`0.31^40≈10⁻²⁰`）；q=0.8→0.82（≈3×10⁻⁴）；q=0.9→0.95（≈0.12）；q=0.99→0.9996（≈0.98）。⇒ **非「随便一张图」就能全刷**；须 A07E 在这些格上近饱和（或与 w11 的空间聚簇强相关，只覆盖 valid 岛）。这是「M2 单独=主因」的先验折扣；若主 eval 本来就全 invalid（M1），M2 只是叠加、无需覆盖 anyway。
20. **◇ 是否会在「录制开始/SDM 切换」被触发**：**没有独立的触发点**。0x37AD28 只在 `0x379AE0` 里；`0x379AE0` 只有 cold PBLM job 完成这一条来路（`0x37B02C←0x37AF10←0x849700←0x8CAC00←0x8A0F10←0x713580`）。record 段 eSM42→SDM18 的 `w27p=0`（a1rt 录窗 gate 冻结）⇒ **录窗内没有 0x379AE0 调用、没有任何 M2**。「录制开始」能留下的只是**录前最后一次 cold job** 的产物；SDM 切换本身没有改 W03/A074 的写者。若 A1 改变几何让 `0x714C50` 更容易 success（○），那也仍是通过 job 字段，不是 SDM 直连。

### D. 重评（问 3/4）

21. **◆ 旧推断拆开看**：
    - 「**0x7FFF×779 + 3×779 只能来自 `0x379AE0` 的 invalid 写**」——**仍然成立**（无 boot/init、无 0x37D310、无 mode/session 清、无其它函数写者；A 节穷举只有 P1/P2 两个新值写点，且都在这一个函数）。
    - 「**只能是 `0x37A7EC`/`0x37A804`（主 eval invalid）**」——**不成立**：**P2 `0x37AE10`/`0x37AE24` 是第二个写点**，且它 **不看 w11**（只看 A07E sum4>2 + W03 bit0 + A074 + flag0 + recval0 + ROI）。
    - 「**全 invalid ⇒ 该冷 job 的 w11 全 0（4 phase plane0 全 0x7FFF）⇒ gate 整块全 fail**」——**只在 M2 未触发时成立**。M2 可以把 `w11>0`（主判有效）的格覆盖成 invalid ⇒ **H1/H2/H3 的 `w11` 论证链条都必须加一句「若 SP_INV=0/bit0=0」**。
22. **◆ 因此 a1rt 的归因新增 `M2`（特殊支）候选，原先的候选排序不变但分叉**：
    - **M1（原首选）**：最后一次 cold job 主 eval 全 invalid（w11==0）；`0x37A7EC` 写满 779。若 M2 没开（W03 bit0=0）→ 这是**唯一**候选。
    - **M2（新）**：W03 bit0=1 且该 job `DTO+0xA074=1` → 特殊支把 sum4>2 的格刷成 0x7FFF/3（**只 block0**）。它能把原本 valid 的格也刷掉，**无需要求 w11==0**。要独自产出「779 全 7FFF + u32 全 3」须 A07E 在 ROI 内满格 sum>2（○）；若 A07E 稀疏，则只能解释一部分，余下仍看主 eval。
    - **M3（原 H3 的「最后一块没被写」）**：hot/flag0=0/ROI 空 → 保留旧值 0x7FFF。
    - **M2 与 M1 可叠加**：即使主 eval 也全 invalid，只要门开/`SP_INV>0`，读数上分不开（除计数器/第二表）。
    - **不是 H1（cold=0）**：`nb7c>0 ⇒ 0x714820 返回 0 ⇒ cold` 已由 coldhot 反推；与旧同。
23. **◇ 对 a1rt 的个人排序（在现有数据下）**：**M1 仍最高**（13:37 W03=0 的旁证、且 M2 需多道未被采的门同时成立）；**M2 是唯一与 M1 同量级、且能绕开「w11 全 0 才是全 invalid」这一小概率链条的候选**；M3 不能排除。**不能仅凭现有 32 列把 M1/M2 分开**（`W+0x5C03`、`DTO+0xA074`、`SP_INV`、block0 第二表、block1 全部 ○）。
24. **◆ 一个可立即用的「历史痕迹」判据**：`block0+0x155F` 第二表（779 B）**只有 P2 会写 1**（`0x37AE28`；clear 是 `0x37AD38`）。若 a1rt 那块 block0 曾一并读过 1 字节 >0 ⇒ **M2 实证**；全 0 ⇒ 不能排除「门开但 sum≤2 一个未命中」，但配合 `SP_INV` 可判。snapshot P 的同位置（`P+0xC0+0x155F`=P+0x160F…）会随之拷走（`0x37DC50` 0x30D8 覆盖 0x10..0x186B）→ **同 boot 读 P 快照也可判**。`block1` 的第二表（`block1+0x155F=block+0xDC77`）特殊支不写（控制对照）。
25. **○ 未决（本轮不能裁）**：a1rt 的 W+0x5C03 bit0、DTO 5 槽 +0xA074、A07E 的密度、SP_INV、block0/1 第二表、block1 s16/u32、flags/ROI、`job+0xB0`、`0x714C50` 循环的成功率。**旧结论「H3=最后一块全 invalid」也仍待 per-block 计数；本报告只改「全 invalid 的成因集合」。**

### E. 下一枪判据（问 5）

26. **◆ 零改动直读（同 boot，一次）**：`W+0x5C03`（`0x4_0F875C03`，连 `0x5C02`）｜5 个 DTO 槽 `+0xA074`（`0x1_17180180+i*0xE2B0+0xA074`）＋`+0xA07E` 抽 4-phase 求和直方图｜**block0+0x155F 的 779 B 第二表**（看有无 1）｜block1 全量 s16/u32 + flags/ROI（仍最大盲点）｜`S+A4`。
27. **◆ 计数站（最小新增）**：**`SP_INV` = `0x37AE10`**（0x37AD28 特殊支的 s16 invalid 写次数；or `0x37AD38` 入口 `M2IN`）｜`0x37A2A4`（bit0=1 的 GATEB 计数）｜`0x37A288`（到门次数）｜已有 `S16I`(`0x37A7EC`)/`S16V`(`0x37AB80`)/`EVAL`(`0x37A7AC`)/`sbblk`(`0x37A3FC`)/`STATUS`(`0x37AF4C`)/`FILL`/`FILLV`。**「M2IN>0 ∧ SP_INV=0」= 门开但一个格都不满足 sum>2（A07E 稀疏）**。
28. **◆ 预注册判据（if → then）**：
    | 观测 | 判定 |
    |---|---|
    | `W+0x5C03 bit0=0` | **M2 关**（一票否决；只能 M1/M3） |
    | `bit0=1 ∧ SP_INV=0 ∧ block0+0x155F 全 0` | M2 无命中 → 回 **M1/M3**（若 `S16I≈eval` → M1） |
    | `SP_INV>0`（或 block0+0x155F 有 1） | **M2 已写** → 0x7FFF 至少部分来自 P2；`S16I+SP_INV` 与 `eval` 对账 |
    | `SP_INV>0 ∧ S16I<eval`（w11 有 valid） | **M2 覆盖成立**（旧「全 invalid⇒w11=0」被推翻的实证） |
    | `M2IN>0 ∧ SP_INV=0` | 门开但 A07E 无 sum>2 → M2 未生效（A07E 稀疏）→ M1 |
    | `W03 bit0=1 ∧ DTO+A074=0`（全 5 槽） | `0x714C50` 没成功 → M2 关（看 `job+0xB0`/循环） |
    | `cold>0 ∧ S16I≈eval ∧ SP_INV=0` | **M1**（主 eval 全 invalid）→ 再查该 job `Δnb7c=0`/`Σw11=0` |
    | `cold=0` 或 `sbfn=0`（已装） | **H1**（与旧判据同） |
29. **◆ 若 `SP_INV>0` 想关 M2（单变量）**：把 `W+0x5C03` bit0 写 0（W 是 EEP 影子；`0x4_0F875C03`）或 NOP `0x37A2A4 tbnz`（改输入优先）→ 看 accept/`S16V`；**不要**先动 `0x714C50`/A07E 生成。
30. **一句话**：**「只有两写点、都在 0x379AE0」仍真；「只有主 eval 的 0x37A7EC/0x37A804」已假；a1rt 归因目前 = M1（主 eval 全 invalid）∪ M2（A07E 覆盖，需 W03 bit0=1 ∧ A074=1，只 block0）∪ M3（旧值）；下一步只做三件事：读 `W+0x5C03`、读 `DTO+0xA074/A07E`、数 `0x37AE10`（外加读 block1/第二表）。**

---

## 1. 证据口径与全镜像扫描（复算）

### 1.1 本轮重读的代码范围（capstone）

`0x379AE0–0x37B240`（stage A/B/C/特殊支/`0x37AF10` 冷热/delta）、`0x37B240–0x37B790`（desc 组包 + `0x37B720`）、`0x37D310–0x37D4BC`（record init）、`0x37DC50–0x37DCAC`（snapshot）、`0x357B20–0x357B90`（ctx 初始化 → `0x357B58`/`0x357B80`）、`0x714C50–0x715C60`（A074/A07E 生成；只逐条读到门/入口/归约循环首段）、`0x8BC0D0–0x8BC2C0`（DTO memset/组 job）、`0x3796D0–0x379800`（回调）、`0x37D440–0x37D4B8`、`0x379940–0x3799B0`、`0x379800–0x379830`。

### 1.2 全镜像扫描（都是实测 0 命中/命中数）

| 扫描 | 目标 | 结果 |
|---|---|---:|
| 8B 对齐 64-bit 字面量落在 `[0x1_15C22500, +7*0xE2B8)` | PD_CTX 基址 | **2**：`0x37B200`、`0x37B778` |
| ADRP 目标页 ∈ `[0x1_15C22000,0x1_15C86000)` | PD_CTX | **0** |
| 任何指令立即数/文本含 `0x5c22…`/`0x15c22500`/`0x5c22500` | PD_CTX 别种编码 | **0**（命中都是分支目标假象） |
| `mov wN/xN,#0x7fff` 后 40 条内同寄存器 `strh/str` | 0x7FFF 写点 | 221 个候选；**只有 `0x37A7EC`、`0x37AE10` 是 block0 s16**；`0x37B0D8` 的 0x7FFF 只作 cmp |
| 0x370000–0x720000 内 `[0xAEA4,0xE2B0)` 立即数 `str*` | 写 DTO block0 区 | **0**（全镜像 11 条都在 0x11…/0x19…，无关） |
| 近 `PD_CTX + 0xAEAC` 写者的「常量」：`0xAEAC/0xAEA4/0xAEB4/0xAEBC/0xE2B8/0x186C/0x30D8/0x5758/0x2D30/0x155F/0xC403/0x1254` | 定位 block 访问者 | 命中集中在 `0x379AE0`、`0x37AF10`、`0x37C400/0x380560…`（读）、`0x37DC50`（读快照）；无别的写者 |
| 目标为 `0x37AD28` 的 b/bl/cbz/cbnz/tbnz + 64-bit 字面量 | 特殊支入口 | **1**：`0x37A2A4 tbnz w0,#0,#0x37ad28`；字面量 0 |
| `0x37A288`、`0x37AE10`、`0x37AE24`、`0x37AD38` 的引用 | 同 | 0 / 0 / 0 / 0（都是 fall-through/内部 label） |
| `#0x5c02]`/`#0x5c03]` 的 store | W+0x5C02/03 写者 | **0**（与 pickmode_statics 同） |
| `ctx+0x818` 后 5 条内 `ldrb [reg,#1]` | W+0x5C03 读者 | 14 处；**bit0 只有 `0x37A2A4`**；bit1→0x387D80；bit2→0x37F1BC/0x380768/0x382698；bit3→0x381080/0x382690；bit4→0x382390/0x3827C0；bit5→0x37FE30/0x37FE6C；bit6→0x37F524；bit7→0x381F5C/0x382890 |
| `bl 0x37B02C` 的 caller | 0x379AE0 入口 | **1**（`0x37B02C` 自身是 BL；全镜像进 `0x379AE0–0x379B20` 仅此一条；`0x37AF10` 无 BL） |
| `bl 0x37D310` | record init | 1：`0x357B80` |
| `bl 0x37B720` | PD_CTX slot[0] 清零 | 1：`0x379A6C`，唯一入边 `0x379824 cbz x0`（`0x37B650` 恒非 0） |
| `bl 0x37DC50` | snapshot | 2：`0x3796F4`、`0x37976C` |
| `bl 0x37C400` / `0x37DCD0` / `0x37AF10` BL | fill/commit/回调 | 1（`0x37DDC0`） / 1（`0x377C18`） / 0（只 `br x2`） |

### 1.3 关键 CFG（0x379AE0）

- **唯一 ret = `0x37A2DC`**。从 entry 出发**阻断 `0x37A288` 后无法到达任何 ret** ⇒ 所有可达路径必过 `0x37A288`（含 ROI 空 `0x37A464 b.ge 0x37AEBc → 0x37A9B8 → 0x37A23C` 的支、face `flag=0` 的支）。
- `0x37A2A8`（公共尾）前驱只有：`0x37A290`（A074 门 fail）、`0x37AD44`（flag0 fail）、`0x37AD54`（recval0 fail）、`0x37AD70`（ROI fail）、`0x37AE48`（特殊支正常结束）。**没有别的路能跳过门**。
- 特殊支 `0x37AE48 b 0x37A2A8` 回到公共尾（`0x37A2B4` 写 `block+0xDF7C` u16；`0x37A2BC/2C0` 清 block0+4 / block1+4 字节）。

---

## 2. 全写者表（block0 s16 的 0x7FFF / u32 的 3）

### 2.1 新值写点（能产生 0x7FFF 或 3 的「原点」）

| # | 写点(file) | 指令 | 写值 | 目标（face0） | 条件（化简） | 对 a1rt 的判别 |
|---:|---|---|---|---|---|---|
| **P1a** | `0x37A7EC` | `strh w3,[x1,#4]`；`x1=x21+2*(face*0xC36+idx+0x5758)` | `0x7FFF`（`0x37A7D8` w3） | `block0+0x10+2idx`（face0）；face1 同式加 0xC36 | 主 eval invalid：`(w14==0∧R>2) ∨ (w11==0) ∨ (w11==1∧R≠0) ∨ (w3==0)`；R=0（A4=0）时 **⇔ w11==0** | **M1**（与 P1b 同分支） |
| **P1b** | `0x37A804` | `str w1,[x0,#0xc]`；`x0=x21+4*(face*0x61B+idx+0x2D30)` | `3`（`0x37A800` w1） | `block0+0x628+4idx` | 同 P1a（同一次 eval 的同一分支，**必成对**） | **M1** |
| **P2a** | `0x37AE10` | `strh w10,[x2,#4]`；`x2=x28+2*(idx+0x5758)` | `0x7FFF`（`0x37AD98` w10） | `block0+0x10+2idx` **仅 face0** | 0x37A288 门：A074≠0 ∧ W03 bit0=1；再 flag0≠0 ∧ recval0&0xff==0 ∧ ROI非空；↑ 且 **Σ4 u8[block+0xA07E+180row+col0+2+45b] >2** | **M2** |
| **P2b** | `0x37AE24` | `str w8,[x2,#0xc]`；`x2=x28+4*(idx+0x2D30)` | `3`（`0x37AD98` w8） | `block0+0x628+4idx` **仅 face0** | 同 P2a（同格、同分支） | **M2** |
| **P2c** | `0x37AE28` | `strb w21,[x0,#0x403]`；`x0=block+0xC000+idx` | `1`（w21；stage C 留 1） | `block0+0x155F+idx`（**第二表**） | 同 P2a-Σ4>2 | **M2 指纹**（只 P2 写) |

### 2.2 搬运/数值/拷贝（不产生新 invalid 的 s16 写者）

| # | 写点 | 指令/来源 | 说明 | 对 a1rt |
|---:|---|---|---|---|
| **B1** | `0x37A8F4` / `0x37A95C` | `strh w18,[x1,#4]`（`ldrsh w18,[x12,#4]` 同表另一格）；同址 u32 由 `0x37A910`/`0x37A978` 也整字拷 | **ROI 边界补**：`[sp+0x100] = max(0,(ref−W)/2)`（0x37A41C–0x37A440，`ref=[sp+0x138+4f]`，`0x379BE8` 写入、odd 化）>0 才走（0x37A858）；**正常 f0/f1 `W_eff=41=W`（`wraw_source` §1.4）⇒ [sp+0x100]=0 ⇒ 不走**。**同值复制**（0x7FFF/3 会随之复制）；非新值 | 传播，不解释 |
| **B2** | `0x37AB80` | `strh w0,[x3,#4]`（`0x37AB64 sxth w0,x0`） | valid 的 s16（公式见 `offline_function_preview_pd` §5.2）；**纯数值**可低 16 位=0x7FFF，但同格 u32=`0/1/2` | **排除**（u32≠3） |
| **B3** | `0x37AB98` / `0x37ABB8` / `0x37AC30` | `str wzr/w1,[x0,#0xc]` | valid 的 u32 三档 0/1/2 | — |
| **B4** | `0x37B164` | `strh w2,[x0,#0xc]`（`ldrsh w2,[x0,#0xc]; cmp w2,0x7FFF; add w2,w2,w9`） | `w9=ldrsh[sp+0x118]=row0*41`（`0x37A484`: row0=block0+6 字节；`0x37B0A4 cbz w9` → 0 时跳过）；**old 已是 0x7FFF 跳过**；**不改 u32** | 排除 |
| **B5** | `0x37B014` | `memcpy(PD_CTX[slot]+8 ← DTO, 0xE2B0)` | cold 全块拷贝；DTO 每 job memset 0（0x8bc178），DTO block0 区无 0x7FFF 写者 | 给 0，不给 7FFF |

### 2.3 其它碰 block0 的写点（非 s16/u32，证明不是来源）

- 头/ROI：`0x379B5C`(recval u32)、`0x379B74/88/98/AC`(col0,row0,W,H)、`0x379C10/38`(block+0xA/+0xC u16)；`0x37A9B0/9B4/9D0/9DC` 收尾回写 ROI；`0x37A2BC/2C0` 清 block0+4/block1+4；`0x37A2B4` 写 `block+0xDF7C` u16（block1 尾后）。
- 位表（`block0+0x1254`，779 B）：`0x37A2F8` `memset 0`（`0x30B`）；`0x37A3C4 strb` 4-bit mask。
- 第二表（`block0+0x155F`，779 B）：`0x37AD38 memset 0`；`0x37AE28 strb 1`（P2c）。
- 无 `memset` 到 s16/u32（`0x379AE0` 内只有 2 个 `bl 0x25c`，均 0x30B；`0x37AF10` 内 0 个）。
- **boot/init、0x37D310、模式切换、0x37DC50/0x37C400/0x37DCD0/0x38A200：无 block0 s16/u32 写**（§A-6..9）。

### 2.4 `3` 写进 u32 的其它可能？

- 唯一候选是 `0x37A804`（P1b）与 `0x37AE24`（P2b）。
- valid 的 u32 只 0/1/2（`0x37AB6C–0x37AC34`）。
- 整块 copy 来自 DTO（0）——不可能是 3。
- 没有别的函数写 u32 表（`0x380674`/`0x381174` 等只是读：`0x61b`/`0x2d30` 的其它命中在 0x380… 是读 u32 的 score 路）。
⇒ **「u32 全 3」在 a1rt 的指纹里等价于「全表 invalid 写（P1b 或 P2b）」**。

---

## 3. 0x37AD28 特殊支逐段（含完整门链）

### 3.1 入口/前置（从 job 到 0x37A288）

```
PBLM job（0x37B240 组 desc → 0x849740 → 0x8BC0D0：memset DTO 0xE2B0、组 job0x260）
  → 0x714670 → DTQ → 0x715CC0/D40/DC0 → 0x713580
        0x713ADC  bl 0x714C50   ; 写 DTO+0xA074 / +0xA07E（唯一写者）
        0x714444  bl 0x714820   ; PBLM 门 → 写 DTO plane0/1/2、flags/recval、ROI 头
        0x713B98 回调           ; status[0]=0（cold）← 0x714820 返 0
  → 0x8A0F10 → 0x8CAC00 → 0x849700 → 0x37AF10
        0x37AF4C ldr w0,[x19]; 0x37AF50 cbz w0 → cold（0x37AFF0）
        0x37B014 memcpy(PD_CTX[slot]+8 ← DTO, 0xE2B0)   ; block+0xA074 ← DTO+0xA074
        0x37B02C bl 0x379AE0                              ; 唯一入口
  → stage A（0x379C50–0x37A22C；写 block0 头：recval/ROI/…）
  → stage B 主 eval（0x37A3FC–0x37A9E0；P1 在这里）
  → stage C（0x37A25C–0x37A3E4；位表）
  → 0x37A288 门（每次调用必过）→ P2 或跳过 → 公共尾 0x37A2A8
```

### 3.2 0x37A288 门与 0x37AD28 行为（◆ 逐指令）

见 §0-B-12/13/14/15。补充：

- **门A 读的是「cold copy 进来的 DTO+0xA074」**：`[sp+0xc8]` = `x28+0xA000`（`0x37A218`，x28=block；`0x37A220` 交换 x21/x28 后仍 block）；`[+0x74]`=block+0xA074=DTO+0xA074 的副本。**同 job**（DTO 每 job 被 memset 0，`0x714C50` 在同 job 前段写）。
- **门D recval0**：`[sp+0x108]`=`block+0x8000`（`0x379CAC`，x1=x28+0x8000）→ `[+0x2DE4]`=block+0xADE4 = DTO+0xADE4 = recval0（`&0xff`）。a1rt `S+A4=0 ⇒ P+0xB0=recval0=0` ⇒ **a1rt 满足门D**（只要 S+A4 对应的是同一 block）。
- **门E 的 ROI 来自 block0 头**（stage A 从 DTO 的 `+0xC..+0x13` 算得，`0x379B60–0x379BAC`）：正常 `W_raw=45,H_raw=76,coloff=0,rowoff=0` → `col0=0,row0=0,W=41,H=19`。
- **索引/循环**：`w4 <- row0*0x8b` 的负数累加、`w5 <- (row0+H)*−0x8b`；`w1` 从 `180*row+col0+2` 走到 `180*row+col0+W+2`（`0x37AE2C`），`w0 = w13+w1 = 41*row+col0+col`（`0x37AE04`）；外层 `w3 += 0xB4`、`w4 -= 0x8B`（`0x37AE38–44`）。**w1 的 +45/90/135 就是 4 phase**；**w0 是 s16/u32 的 idx**。
- **w21 在 0x37AE28 时恒=1**：stage C 的循环把 w21 置 1（`0x37A2E0 mov w21,#1`），body 只读 w21（`0x37A344`）→ 第二表写 1 而非计数。
- **只 block0**：`x28 = block` 全程不变（`0x37A25C mov x28,x21`，随后 `0x37AD28` 未改）；`0x37AE10` 的 `x2=x28+2*(w0+0x5758)`→block0+0x10+2idx；`0x37AE24` 同 block0+0x628+4idx；`0x37AE28` block0+0x155F+idx。**无 face1 路径**。
- **不写 block1**：block1 的 s16/u32 在 stage B 由各自 face（arg10=1, R=2）写；P2 不碰 `0x37AD40` 的 flag1/recval1，也不改 `block1` 头。

### 3.3 A074 / A07E 的写者 0x714C50（可触发性）

- **调用**：`0x713ADC`（`x0=job0x260`、`x3=DTO`；`x1=[sp+0x60]` 工作缓冲、`x2=[0x7145e0]`、`x4=[0x714620]`）。它在 `0x714820` 之前；`0x714C50` 的返回值不被使用（void）。
- **A074 写**：`0x714D14` 清 0；`0x714E60` 置 1（`strb w0=1,[x1=DTO+0xA000,#0x74]`，并在 `0x714E64` 写 `DTO+0xA076..0xA07D` 的 4 个 u16）。
- **A07E 写**：`0x714F18` 先把 `DTO+0xA07E` 图清零（按 ROI 循环，`0x714FB0 strb wzr,[x25,idx]`）；`0x714DDC strb w0=1,[x25=DTO+0xA07E, x21]` 在归约内层条件满足时标 1；`0x714E5C/60` 成功后返回。
- **A074 能否 1**（门序）：`job+0x230≠0`（= `recval1≠0 ? W[0x5C54] : 0`；正常=1）→ `mode=job+0x1AC ∈{3..9}`（60p=5）→ `job+0x1B4∈{0,1}`（S 的 cset）→ `job+0xB0≠0`（○ 未解；0 → 只清图+return，A074=0）→ `0x715008…` 主循环走完 → `0x714E58–60`。**中间任一 early exit 都留 A074=0**（`0x715458`/`0x7156C4`/`0x7150D0` 等）。
- **A07E 的密度/语义**：A07E 是一个 `45×76` 的 element 级 u8 图（=3420 格，0xD5C；`0xA07E..0xADDA` 附近），4 个 phase 是相邻 45 步的 4 个 element；**语义未逐条解（○），从未 live 读（○）**。P2 的 sum4>2 需要至少 3/4 个 phase 被标 1；能否「779 格全 sum>2」**完全取决于这张图的密度**。

---

## 4. 重评「a1rt block0 全 0x7FFF 只能来自 stage B invalid 写点」

### 4.1 原推断的历史口径（要复核的原文）

- `offline_h2_face_flag` §0-10：「0x7FFF 与 3 是 stage B 的 invalid 写点产物……观测 block0 = 779×0x7FFF + 779×3 ⇒ 必有一次 stage B face0 的 invalid 写把 779 格走满」。
- `offline_stageb_invalid` §0-17..19：全 invalid ⇒「不是数据决定」，H1/H2/H3 排序；H2b = `w11==0`、H3 = last-write-wins。
- `offline_h3_mechanism` §0-25：「`0x37A7EC` 不再是唯一 0x7FFF 写者；还有 `0x37AE10`」；M2 = 特殊支。

### 4.2 逐句重评

| 旧句 | 本轮结论 | 依据 |
|---|---|---|
| 0x7FFF/3 是 stage B invalid 写点产物 | **成立**（广义：0x379AE0 的 invalid 写族；**P1+P2**） | §2.1 |
| 唯一写点 0x37A7EC/0x37A804 | **✗**；P2 0x37AE10/0x37AE24 是第二对，且不看 w11 | §2.1、§3.2 |
| 全 779 invalid ⇒ 该 job w11 全 0（4 phase plane0 全 0x7FFF） | **只在 M2 未触发（W03 bit0=0 或 A074=0 或 SP_INV=0）时成立**；M2 可覆盖 w11>0 的格 | §3.2 |
| 全 invalid ⇒ gate 该 job 全 fail（M1） | 同上；M2 是**不看 gate 的覆盖支** | §3.2 |
| boot/init/0x37D310/模式切换 不能解释 | **成立**；无别的写者 | §A-6..9 |
| H1（cold=0）排除 | 仍成立（nb7c>0 只能在 gate 后产，cold 已反推） | 沿用 `offline_coldhot_status` |
| H3 last-write-wins | 仍可能；**另加 M2 作为「最后一写」** | — |

**结论**：**「只能是 0x379AE0 的 invalid 写」站得住（无第三写者族）；「只能是主 eval 0x37A7EC/0x37A804」不成立，必须把 0x37AE10/0x37AE24 并列。** 由全 invalid 反推「w11=0 / gate 全 fail」的逻辑**只能作为 M1 的前提**，不能再当无条件结论。

### 4.3 对 a1rt 的新候选（重排）

| 候选 | 机制 | 与 a1rt 已观测 | 前提/判别 |
|---|---|---|---|
| **M1**（首选） | 该 cold job 主 eval 全 invalid（w11==0）→ P1 写满 779 | 一致 | `S16I≈eval`、`SP_INV=0`、该块 `Δnb7c=0`、`Σw11=0` |
| **M2（新）** | 0x37AD28：W03 bit0=1 ∧ DTO+0xA074≠0 ∧ flag0 ∧ recval0=0 ∧ ROI 非空；A07E sum4>2 的格 → P2 | 一致（只 block0；**block1 未读**）；要 **779 全 → A07E 满格 sum>2**；可覆盖 w11>0 | `SP_INV>0`（或 block0+0x155F 有 1）、W+0x5C03 bit0=1、DTO+0xA074=1 |
| **M3**（旧） | 最后一块没被写（hot/flag0=0/ROI 空），保留旧 0x7FFF | 一致 | `eval<779`/status hot/flags 0/ROI 0 |
| 其他 | boot/init/0x37D310/模式切换/valid 数值/delta/整块 copy | 均 ✗（见 §2.3/§2.2） | — |

**新增的「REC 开始/SDM 切换」答案**：**没有这种候选** — 没有独立触发点（§0-B-20）；只有「录前最后一次 cold job」的 M1 或 M2。若 a1rt 最终确认 M2，则归因是「**preview 最后一块的 0x37AD28 特殊支**」而不是「REC/SDM 切换把表刷了」。

**注意（◇ 线索，非证）**：`pdctx60_block0.raw`（16:04，另一 boot）`block0 s16[0:40]` 全 0x7FFF，而 `block1 s16[0:40]` 有 1 个 valid（idx21=−1109）。按主判 R=0 的 block0 只在 w11==0 invalid，R=2 的 block1 在 w11≤1 invalid（**block0 应比 block1 更易 valid**），这处「只 block0 全 invalid」的**不对称**与 M2 的「只写 block0」相容；但只有 40 格、无 W03/A074/SP_INV 读数、且另一 boot ⇒ **不能当 M2 证据**，只是支持把 M2 单列的价值。a1rt 的 block1 未读（○），同类不对称还无法判。

---

## 5. 下一枪：读什么 / 数什么 / 判据

> 与 `NEXT_SHOT_PLAN_20261218.md` 的 M2 部分兼容；本节只列与本报告相关的**必需项**与**判别力**。

### 5.1 只读直读（不改 probe，一次同 boot）

| 项 | 地址 | 判据 |
|---|---|---|
| **W+0x5C03 / W+0x5C02** | `0x4_0F875C03` / `0x4_0F875C02` | bit0=0 ⇒ **M2 关**（唯一一票否决）；=1 ⇒ 继续看 A074/SP_INV |
| **DTO 5 槽 +0xA074** | `0x1_17180180+i*0xE2B0+0xA074`（i=0..4） | 任一 ≠1 ⇒ `0x714C50` 在这几个 job 没成功；若 5 槽全 0 ⇒ 最近 job 未成功 |
| **DTO 5 槽 +0xA07E** | 同基 + `0xA07E`；4-phase 索引 `180row+col0+2+45b`；抽 4–8 个完整 ROI（或全 779×4）算 sum 分布 | `n_sum4>2 / 779` = A07E 密度；**=779 才可能 M2 单独造「全 7FFF」**；稀疏则不 |
| **block0 第二表** | `PD_CTX[ps]+0xAEAC+0x155F`（779 B）；P 快照 `P+0x160F`（若用 P） | **任一字节=1 ⇒ P2 写过**（P2c）；全 0 ⇒ 无命中（或只 memset） |
| **block1 第二表** | `PD_CTX[ps]+0xC718+0x155F` | 对照：P2 不写（应全 0/旧） |
| **block1 全量** | s16 `+0xC728` 1558 B、u32 `+0xCD40` 3116 B、flags `+0xADE8..`、ROI `+0xC71D..20` | **仍最大盲点**；block1 n_valid>0 ⇒ 主判或 block1 侧另有事（旧 H2c） |
| flags/ROI/头 | `PD_CTX[ps]+0xADE8`（flag0..recval1）、block0 头 `+0xAEAC+5..8` | flag0=1、recval0=0、ROI 是否 41×19；**a1rt 从未读** |
| 7 槽 status | `PD_CTX[i][0]`（i=0..6）＋ `0x15C8706C/6D` | 最后 hot（0x1xx）? / cold=1 |
| 其它 | `S+A4`、`Punit[0]`/P、`S+0xC0`、`W+0x5C54` | 辅助 |

### 5.2 计数站（若走新 probe；与 NEXT_SHOT_PLAN P0/P2 并集）

| 代号 | 站（file） | 计什么 | 判读 |
|---|---|---|---|
| **SP_INV** | **`0x37AE10`**（`strh w10,[x2,#4]`） | 特殊支 s16=0x7FFF 写次数 | **>0 ⇒ M2 实证**；=0 ⇒ M2 没写过（还需 M2IN/W03 佐证） |
| **M2IN** | `0x37AD28`（或 `0x37AD38`） | 进特殊支次数（门A/B 都过的次数） | >0 & SP_INV=0 ⇒ A07E 无 sum>2；0 ⇒ 门未过 |
| **GATEB** | `0x37A2A4` | W03 bit0=1（过门B）次数 | 应≈M2IN（门A 也过时） |
| **GATEA** | `0x37A288` | 到 0x37A288 的次数（=每次 0x379AE0） | 应=SBFN/冷计数 |
| S16I/S16V | `0x37A7EC` / `0x37AB80` | 主 eval invalid/valid s16 写 | `S16I+SP_INV` 与 `eval` 对账 |
| EVAL/SBBLK | `0x37A7AC` / `0x37A3FC` | eval 数 / face 块数 | 每块 eval=779? |
| STATUS | `0x37AF4C` | status[0] 0..8 直方图 | cold=0 → H1 |
| FILL/FILLV | `0x37C400` / `0x37C97C` | fill 次数 / valid 格累计 | — |

> 若装不下：**SP_INV 一个点 + W+0x5C03 字节 + DTO+0xA074 = 最少 3 项**即可把 M2 从「猜想」判成「是/否」。

### 5.3 预注册判据（if → then）

| # | 观测（同 boot/同窗） | 判定 |
|---:|---|---|
| 1 | `W+0x5C03 bit0=0` | **M2 关**；只留 M1/M3 → 按旧判据（`S16I≈eval`→M1；否则 M3/flag/ROI） |
| 2 | `bit0=1 ∧ SP_INV=0 ∧ block0+0x155F 全 0` | M2 无命中；回 M1/M3（`S16I≈eval` → M1） |
| 3 | **`SP_INV>0`**（或 `block0+0x155F` 有 1） | **M2 写过**；`S16I+SP_INV` vs eval 对账；`S16I<eval` ⇒ M2 覆盖了主 eval valid（旧「全 invalid⇒w11=0」被推翻的实证） |
| 4 | `M2IN>0 ∧ SP_INV=0` | 门开但 A07E 无 sum>2（图稀疏）→ M2 未生效 → M1 |
| 5 | `bit0=1 ∧ DTO 5 槽 +0xA074 全 0` | `0x714C50` 未成功 → M2 关（查 `job+0xB0`/循环） |
| 6 | `cold>0 ∧ Σw11≈0 ∧ Δnb7c=0 ∧ SP_INV=0` | **M1**（主 eval 全 invalid；该块 4 phase 全 0x7FFF） |
| 7 | `cold>0 ∧ S16V>0 ∧ 末表全 0x7FFF ∧ SP_INV=0` | **H3/M3**（last-write-wins 或旧值）→ per-block `sb_zblk/tailz` |
| 8 | `cold=0`（或 sbfn=0 但已装） | **H1**（与旧同） |
| 9 | `block1 n_valid>0` | 「两块全 invalid」不成立 → 回 fill/scan/槽（H2c/H2f） |
| 10 | `bit0=1 ∧ SP_INV>0`（M2 确认） | 关 M2 的**输入优先**：写 `W+0x5C03 bit0=0`（0x4_0F875C03）或 NOP `0x37A2A4`；看 accept/`S16V` 是否恢复 |

### 5.4 不要做 / 容易错

- **不要**再把 `0x37A7EC` 当唯一 0x7FFF 写者；P2 的 0x37AE10/0x37AE24 必须并列。
- **不要**再用「全 invalid ⇒ w11=0」直接判 gate/M1；先看 `SP_INV`/W03/A074。
- **不要**把「特殊支跑过」=「779 全被它写」：它只写 sum4>2 的格；`M2IN>0∧SP_INV=0` 完全可能。
- **不要**把 `0x37A8F4/0x37A95C` 当新值来源；它们只搬运（s16+u32 成对）。
- **不要**用 `0x37D310`/boot/`0x37B720`/模式切换 解释 0x7FFF（见 §1、§2.3）。
- **不要**只读 block0 就断「全表全 invalid」：block1 仍 ○；M2 只写 block0。
- **不要**用 `W+0x5C03 bit0` 的 13:37 读数外推 a1rt（同机同 EEP 的「先验」可以，但 a1rt 未直读，要标 ○）。

---

## 6. 复算 / 边界

```text
# 关键地址（file）复核（capstone 直读）
37a288 gate:  ld x0,[sp,#0xc8]; ldrb w0,[x0,#0x74]; cbz 37a2a8
              ldr x0,[0x37aee8]=0x1_15C0C1E0; ldr x0,[x0,#0x818]; ldrb w0,[x0,#1]; tbnz w0,#0,37ad28
37ad28:       memset(x28+0xC403,0,0x30B); ldrb fd, [block+0xADE0]; ldr w0=[block+0xADE4]&0xff
37ad58..:     w7=col0, w4=row0, w6=W, w5=H (block+0xAEA9..0xAEAC)
              4 loads: [DTO? block+0xA07E + 180*row+col0+2+45b], b=0..3; sum>2 → 37ae10/37ae24/37ae28
              idx = 41*row+col0+col;  w21=1
37a7ec/37a804: 主 eval invalid; w11==0 (R=0)   |  37ab80/37aba…: valid
37a8f4/37a95c: 边界成对搬运 (s16+u32)           |  37b164: delta (s16 += row0*41, skip 7fff)
37b014:       memcpy(PD_CTX+8←DTO,0xE2B0);  8bc178: memset(DTO,0,0xE2B0)
37b720:       str wzr,[PD_CTX+idx*0xE2B8] (only slot[0]); 唯一入边 379824 cbz (37b650 恒非0)
37d310:       record ring 16×0x96B8 @0FD61E18; P 8×0x3498 @0FDFBE9C; P_cur 0FDF8998 — 不碰 PD_CTX
357b58:       ctx+0x818 = 1_0F875C02 ; 357b80 bl 37d310
714c50:       714D14 A074=0; 714D18 job+0x230; 714D2C mode; 714EAC job+0x1B4; 714F54 job+0xB0;
              714E60 A074=1; 714DDC A07E[idx]=1
37b4c4..:     job+0x230 = (desc8+0x178 != 0) ? W+0x5C54 : 0

# 全镜像扫描计数
PD_CTX 64-bit literal: 2 (37B200, 37B778); adrp→PD_CTX page: 0
mov #0x7fff→store candidates: 221; block0 s16 新值: 2 (37a7ec, 37ae10)
tgt 37ad28 引用: 1 (37a2a4 tbnz); literal: 0
[D AEA4,E2B0) imm str in 0x370000..0x720000: 0
#0x5c02/#0x5c03 store: 0 ; W03 bit0 readers: 仅 37a2a4
```

- **边界（○）**：a1rt 的 `W+0x5C03`、`DTO+0xA074`、`A07E` 密度、`SP_INV`、block0/1 第二表、block1 全量、flags/ROI、`job+0xB0`、`0x714C50` 循环成功率 —— 全未采。`0x714C50` 的归约循环只读到入口/门/首段（`0x714F10–0x7150D0`），其内层阈值语义与 A07E 的逐条判定**未完全拆**（○）。
- **「全镜像搜」的边界**：四路 = (a) 64-bit 字面量、(b) ADRP 页、(c) 指令立即数、(d) 参数流（谁拿到 slot/block 指针）。**没有做完整 alias/二次间接指针传播**（例如「某全局保存一个 pointer to PD_CTX，再由另一函数读它」这类）——按「未发现写者」口径，不按「证明不存在」口径。另：`0x37A8F4/0x37A95C` 这类搬运写点已单列；`0x37AB80`/`0x37B164` 的「纯数值可能」也已列，未把它们并入「新值 0x7FFF」写点。
- 引据：`offline_h3_mechanism_20261218.md`（M2 初发现）、`offline_stageb_invalid_20261218.md`（P1/四条件）、`offline_h2_face_flag_20261218.md`（flags/ROI）、`offline_coldhot_status_20261218.md`（cold/hot/0x37D310）、`offline_function_preview_pd_20261217.md`（gate/0x714C50 调用序）、`invalid_s16_deep.md`（搬运写点）、`offline_pickmode_statics_20261218.md`（W02/W03）、`offline_cg60e_flip_20261218.md`（M2 备选）、`offline_valid_history_20261218.md`（无 valid=0 旧窗）。
- 本文件只写 `work/round11/offline_7fff_writers_review_20261218.md`；未改其它任何文件；未连相机。
