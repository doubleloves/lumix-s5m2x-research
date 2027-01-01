# round11 · 离线：fatal（OSD117）检测点 第三轮 —— 从行 param 走

> 2026-12-21 01:04–01:2x｜子代理 `fatal-detect-point-3`｜**只读离线**（未连相机、未跑 QEMU/写 DRAM、未写 NAND/EEPROM）；只写本文件。
> 口径：`file`=app 镜像偏移（`work/compress_pr_app.bin` V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）；VA=`file+0x1_1CA36000`；PA=`file+0x4_1CA36000`。级：**◆** 直读/逐指令/复算｜**◇** 强推断｜**○** 未证｜**✗** 已否。
> 新线索（12-20 晚）：T0[42]=10 或 24 + **FULL** 四行 param（3B78/3BA0/3DA8/3DD0）→ fatal；把 4 行 param 对齐到 APS-C 值（3BC8/3BF0/3DF8/3E20，只差 byte7）→ **不 fatal**（state A：s98=5 41.1%、满幅、虚）；T0[42]=24 + param → 半幅+报错（不 fatal）。旧结论「eSM42→SDM≠18 必 fatal」被这条重开。

---

## 0. 一页纸（结论先写）

1. **◆ 0x37C 的写者没有变，也没找到新的**：仍只有两条 in-app 写 `G3+0x4164` 的路 —— 42 槽状态表的 slot 11（`0x259C14 mov w2,#0x37c`）和 severity 合成（`0x1775AC`→`0x197940`→`0x197968 strh 0x37C`）。**有没有写 `G3+0x4bda=0x37C` 的初源：○ 仍未找到**。从 param 出发扫描也没有一条静态边到 0x37C／`0x2A1E40`／`0x177700`。
2. **◆ 更正旧文一条硬错误（本轮最大收获）**：旧文说「param byte7 getter `0x83c344`／byte8 `0x83c364` 在 app 0 个 BL caller」→ **错**（数的是函数中段地址）。函数入口是 `0x83c340`（byte7）／`0x83c360`（byte8）：**byte7 有 5 个 BL caller，byte8 有 8 个**。所以「param byte7 在 app 内无消费者」不成立，不能再拿它排除 param。
3. **◆ byte7 不是「质量数值」，是录制属性位**：FULL 块 `1EAD3B78` 40 B 只有 byte1=1；APS-C 块 `1EAD3BC8` = byte1=1 **+ byte7=1**。全 list1 113 行：byte7=1 的 eSM 集合 = {30,32,38,40,50}（共 39 行；eSM30 是已证 APS-C，余同域），eSM42/34/36/44/46/48/54（37 行）全 0；byte8=1 只在 eSM66/68/70/72（37 行，PIXEL）。**byte7 = 「非 FULL 区划（APS-C）位」**最合理。
4. **◆ 全 app 没有「拿 param 的 APS-C 位与 eSM/SDM 比」的显式比较器**。byte7 的 5 个读者里，只有 **`0x4DFAA0`（VdOut/窗派发）** 同时读 **SDM 的 h/v（+0x24/+0x26）** 与 **byte7**，且 byte7 直接改一段几何上界：`byte7=0 → w1=0x1770 (6000)`；`byte7=1 → w1=0xf90 (3984)`（`0x4DFCFC` bl 0x83c340 → `0x4DFD00 tst` → `0x4DFD04 b.eq 0x4DFF40`）。**这是「param 位参与几何判定」的唯一硬落点。**
5. **◇ 最可能检测点（按分）**：不是 app 里的一处 equal/NG 比较，而是 **`0x4DFAA0` 的 byte7→VdOut 上界/窗选择**（或其下游 CE/IEFW 的 geometry 一致性）**只在 REC 侧**收口成 NG → 0x37C。旁证：同一 SDM10-A + FULL param 在 **preview eSM46**（param `1EAD38F8`，byte7=0）可以 300/300，而 REC eSM42→T0[42]=10 会 fatal ⇒「FULL 参数 + SDM10-A」本身不致命，是 **REC 行/阶段** 才 fatal。`0x83ECB0` validate 这轮被**降级**（见 §2.3：两条 param 的 classifier 结果同为 3；在 `0x11D1E9490`=0 的常规假设下 error 闸也不触发）。
6. **能不能关**：治标仍首选 **A7 = `0x4_1CBAD4EC` `89020054`→`14000014`（`b.ls`→`b`，4 B）** —— 它跳掉 severity>1 的整个 fatal 体，**12-13 建好、在本家族从未试过**。数据面没有新开关；「param 对齐」不是关 fatal，是换了另一条合法度不同的支（state A：不 fatal 但虚）。

---

## 1. 0x37C 的写者（重找；从 param 走也仍是空）

**链（未变，◆）**：
`G3+0x4bda==0x37C` → 42 槽状态表（表 `file 0x14E6218`，基 0x371）slot 11 → `0x259BE4` → **`0x259C14 mov w2,#0x37c`** → `G3+0x4164=0x37C`、`G3+0x6254=2` → `0x177700(2)` → `0x1774E0` → `0x2A1E40(0x3033)` → `0x158A30` → 系统码 `0x1_0FA3A1AA=0x3033` → postboot1 → OSD ID117。
第二条：severity 合成器 `0x177570` → **`0x1775AC mov w0,#0x37c`** → `0x197940` → **`0x197968 strh 0x37C`** → `G3+0x4164`。

**本轮从 param 出发的扫描（全负，◆）**：
- 全 app `ldr x?,[x?,#0x28]`（sDriveInfo+0x28=param 指针）共 **732** 处；逐处往后 80 B 找 `ldrb w?,[同一寄存器,#7]`：**0 命中** ⇒ byte7 只能经 getter 读（没找到「直接读字节」的旁路）。
- `0x83c340` 的 5 个 BL caller：`0x2F654C / 0x4DFCFC / 0x51B3B0 / 0x83CEE8 / 0x888DF4`；`0x83c360` 的 8 个：`0x2F6630 / 0x4CEC70 / 0x51B3C0 / 0x83CEDC / 0x888E04 / 0x889410 / 0x89BE98 / 0x95377C`。
- 这 5 个 byte7 站点 ±0x800 内**无** BL 到 `0x2A1E40 / 0x177700 / 0x1774E0 / 0x197940 / 0x177570 / 0x259770`（0 命中）⇒ **没有「读 byte7 → 写 0x37C」的直边**。
- 旧结论仍成立：`0x37C` 初写 `G3+0x4bda` 无立即数写者（只有回灌的 14 站 `ldrh w1,[x,#0xbda]`）；候选仍是共享 DRAM 表 `0x1_0FA03EE0` 经 `0x25D5DC` 写（○）、外部 CPU/镜像器（○）。**本轮没有把它挖出来。**

---

## 2. param byte7 到底是什么 / 谁读

### 2.1 块内容（◆，直读）
40 B 块；`0x1EAD3B78`（FULL）非零={byte1=1}；`0x1EAD3BC8`（APS-C）={byte1=1, **byte7=1**}。4 对（3B78→3BC8、3BA0→3BF0、3DA8→3DF8、3DD0→3E20）在 40 B 内**唯一差就是 byte7**（0→1）。同族其它位：byte0x12=1 对应 f4=12 行；byte0x13=1 是 b 变体；与本次 param 对齐无关。
list1 census（◆）：byte7=1 的行 eSM∈{30,32,38,40,50}（39 行），eSM∈{42,34,36,44,46,48,54}（37 行）全 0；byte8=1 只在 eSM∈{66,68,70,72}（16 行）⇒ **byte7=APS-C(裁切) 位、byte8=PIXEL 位**。

### 2.2 谁读 byte7（◆ 入口修正）
getter `0x83C340`: `cbz x0; ldr x1,[x0,#0x28]; ldrb w0,[x1,#7]; ret`（`0x83c344/0x83c350`）；byte8=`0x83C360`（`#8`）。

| 调用点(file) | 函数/角色 | 读 byte7 后做什么 |
|---|---|---|
| `0x83CEE8` | **classifier `0x83CDE0`**（大 switch，输入 eSM/f4/fps/一串 param 字节）| 用 w20=byte7 走分支，返回 0..9 的 class |
| `0x4DFCFC` | **VdOut/窗派发 `0x4DFAA0`**（5 caller：`0x89F3A4` 请求首段…）| **byte7=0→`w1=0x1770(6000)`；=1→`w1=0xf90(3984)`**；该函数同时读 SDM `+0x24/+0x26` 的 h/v |
| `0x51B3B0` | `0x51B370`（帧率/时长上限类计算：用 global+0x1230 的 u16 与 0x2ee/0x3e8 算数）| `byte7!=0 || byte8!=0 → mov w0,#0; ret`（早退）；非几何比较 |
| `0x888DF4` | `0x888E88..`（录制设置/尺寸类大函数；同处也调 `0x940630` area getter）| 存 `[sp+0x74]`，用于 `cset ne` / `cmp` 当 bool；非 SDM 比较 |
| `0x2F654C` | `0x2F6524` 段状态机 | `if byte7!=0: strb w0,[x21,#0x4e]`（抄进结构）|

### 2.3 「拿 param 区划位与 eSM/SDM 比」有没有？—— 没有显式比较器（◆/◇）
- **classifier 实测（unicorn 2.1.4）**：把 `sDriveInfo{eSM=42, param=3B78 vs 3BC8}` 喂 `0x83CDE0`（全镜像加载；共享区 `0x10F800000` 补零）→ 两者都返回 **class=3**；再经 `0x83D660` 查表（u16@`0x209E110`）→ 值均为 0（表内只有 8/28→1，9→0，11/31→0x101）。⇒ **在这组输入上 classifier 分不出 FULL vs APS-C**（○ 真实共享态非零时是否分叉未证）。
- **validate `0x83ECB0`**（22 caller；唯一带 error 字的候选）：入口 `w21=T0[eSM]`（`0x83ECC4`）、`0x83CCD50` 取 fps/flags、`0x83CDE0` classifier（`0x83ECE0`）→ 外部 `0x11D3AE200(w0=SDM id, w1=fps, w2=1, w3=class*1000, x4=out)`；随后读 param 字节 `0x15`(w22)、`0x17`(w21)、`0x1B`(w23) 与 `0x83CCA0`(w19) 决定 error `0x3ED78`（`0x83ED48`）／`0x2F21A`（`0x83ED84`）。**3B78 与 3BC8 的 0x15/0x17/0x1B 都是 0**；`0x11D1E9490` 返回 0 时条件 `cbz w21→0x83ED80; cbz w22→return 正常` ⇒ 两者都不会走 error 出口。**⇒ validate 大概率不是那个开关**（◇，且 error 字本身此前已证无即时消费者：它只落 CE 头 `0x1_172C8D14`）。
- **0x4DFAA0 是唯一「byte7 + SDM h/v」同框**：入口 `x19=drive` → `0x83EC90` 取 SDM body → `ldrh w28,[sdm+0x24]; ldrh w27,[sdm+0x26]`（h/v 是否 0、h==v 两条大支）；支内 `0x4DFCFC bl 0x83C340`（byte7）→ `0x4DFD04 b.eq 0x4DFF40`；`0x4DFF40` 是 `w1=0x1770` 的 bound，`0x4DFD08` 是 `w1=0xf90` 的 bound（各带一对 d0 常量）。**byte7 在这里改的是「上界（比对 `cmp w0,w1`）→ 换 VdOut 候选」**；整个函数只 `mov w0,#0` 返回（无错误通道）⇒ 即使它把窗搞不一致，NG 也只能从下游回来（CE/IEFW）。
- **反例约束（别过度拟合）**：preview eSM46→T0[46]=10→SDM10-A（param `1EAD38F8`，byte7=0）300/300 正常；stock APS-C 60p 原本是 eSM30→T0[30]=13→SDM13（不是 10）也正常 ⇒ **不存在「area=FULL 就必须 SDM18」「APS-C 就必须 SDM10」的简单等价**。合数据的话只能是：**FULL 声明 + REC(eSM42 行) + 被改过的解析身份** 才收 fatal；byte7 改变的是这条 REC 路径上的几何/窗口判定档。

---

## 3. fatal 条件表（试过 → 结果；全部 stock param 态除标注）

| # | 菜单区划 / 行 | resolved SDM | 行 param | 结果 |
|---|---|---|---|---|
| S0 | FULL / eSM42 | T0[42]=18→SDM18（stock） | FULL 3B78 | **正常**（基线）|
| S1 | APS-C / eSM30 | T0[30]=13→SDM13（stock） | APS-C 3BC8 | 正常（原厂 60p）|
| S2 | APS-C / eSM30 | T0[30]=10→SDM10-A（+T-D/H） | APS-C 3BC8 | **正常**（P2，300/300）|
| A1 | FULL / eSM42 | T0[42]=10→SDM10-A | **FULL** 3B78 | **fatal**（~1 s ID117）|
| A2 | FULL / eSM42 | T0[42]=10→SDM10-A | **APS-C** 3BC8 | **不 fatal**（state A：s98=5 41.1%、满幅、虚）|
| A3 | FULL / eSM42 | T0[42]=10（+H 三元组，未 param） | FULL | fatal |
| B1 | FULL / eSM42 | T0[42]=7 | FULL | fatal |
| B2 | FULL / eSM42 | T0[42]=13 | FULL | fatal（旧账，未单独 live 行；lead 新线索口径）|
| B3 | FULL / eSM42 | T0[42]=14 | FULL | fatal |
| B4 | FULL / eSM42 | T0[42]=24（M1，22-desc S9） | FULL | fatal |
| B5 | FULL / eSM42 | T0[42]=24（M1） | **APS-C** | **不 fatal**，半幅+报错 |
| C1 | FULL / eSM42→46（route A） | T0[46]=10→SDM10-A | FULL | fatal |
| C2 | FULL / eSM42（clone18 / Option S，SDM18 body←h1v3） | 18（body 改） | FULL | fatal |
| C3 | FULL / 42→30（N1b，4 行 eSM+4 行 param） | T0[30]=10→SDM10-A | APS-C | 不 fatal；s98=5 0/600（F3.5 光圈污染，未复测）|
| C4 | FULL / 预览 eSM46 | T0[46]=10→SDM10-A | 1EAD38F8（byte7=0）| preview 300/300 **正常** |

**读表**：①同 `T0[42]=10+SDM10-A`，FULL param→fatal、APS-C param→不 fatal ⇒ **开关确实是 param**（不是 eSM 号，也不是 SDM id 本身）；②M1+param 却只是「半幅+报错」⇒ param 不只改一个「期望 SDM 相等」的比较，**更像改了某条 REC 几何/上界判定档**；③C4/preview 反证「FULL 参数+SDM10-A 必死」；④所有旧 fatal（A1/A3/B*/C1/C2）都是 **stock param=FULL** 态。

---

## 4. 可不可以「关掉」fatal

| 手段 | 站点 / 改法 | 评估 |
|---|---|---|
| **A7 治标（首选）** | `file 0x1774EC`（PA `0x4_1CBAD4EC`）`89020054`→`14000014`（`b.ls`→`b 0x17753C`） | 两条 fatal 入口都汇 `0x1774E0`；跳掉 `0x2A1E40(0x3033)`+cmd 0x5C+0xA5+`b 0x5FF800`。**在本家族从未试过**（12-13 建过 `work/p3_a7_fatal`，基座是 eSM63，别整包装） |
| `0x177700` 入口 ret | 更宽（4 caller 全封） | 失去 severity 状态；不如 A7 定点（旧评）|
| 42 表 slot11 写者 NOP（`0x259C14`/`0x197968`）| 只挡 `G3+0x4164`，不挡 severity→fatal | 旧评：无效 |
| 42 表 slot11 改指默认槽（`file 0x14E6218+22`）| 把 0x37C 动作换空 | 只挡 42 表路，severity 合成路仍在；○ 未试，不如 A7 |
| **数据面：param 对齐** | 4×u64 `0x4_1EAD60B0/60C8/6350/6368` → `3BC8/3BF0/3DF8/3E20` | **不是「关」**：把 fatal 换成了「不 fatal 但虚」（state A）；只作诊断/对照 |
| 单 bit 证实 | 只把 4 行 param 的 **byte7 置 1**（不换整块）| 若同样不 fatal ⇒ byte7 因果成立（最便宜对照；预期同 state A 现象）|

**A7 的判读**：在已 fatal 态（T0[42]=10+FULL param）同 boot 加 A7 → OSD117 消失 ~80–90%；但 `G3+0x4164=0x37C`/severity=2 仍写、底层 NG 不修 ⇒ 若画面/录制仍坏 ⇒ NG 仍在，只是通知被摘；若黑屏/挂死 ⇒ 停。

---

## 5. 检测点：最可能是什么 + 怎么证

### 5.1 排序
| 候选 | 分 | 依据 |
|---|---:|---|
| **H1 `0x4DFAA0` 的 byte7→VdOut 上界/窗选择 → 下游 CE/IEFW 的 geometry 不一致 → 0x37C** | **◇ 4/10** | 5 个 byte7 读者里唯一同时读 SDM h/v、并 `cmp` 后换候选的代码；byte7 在此直接改 bound（6000 vs 3984）；无自身错误出口 → 与「下游回报 NG」旧模型合。**caveat**：5 caller 含请求首段/preview 路，非 REC 专属 |
| H2 下游别的 REC/编码器面按 param 判定（app 无静态边） | ◇ 4/10 | REC-only（preview eSM46 同 SDM10-A 正常）；旧 729d 有 CE/IEFW NG→0x37C 的 ◇ 模型 |
| H3 `0x83ECB0` validate 的 error 字→CE 头 | ✗/○ 1/10 | 两 param 的 classifier 同为 3，0x15/0x17/0x1B 同为 0（若 `0x11D1E9490`=0 则不走 error 出口）；且 error 无即时消费者（降级） |
| H4 还有未枚举的 byte7 读者（间接/其它核） | ○ 2/10 | 本轮已补 5+8 callers；`0x4DFAA0` 之外未见其它比较 |

### 5.2 0 写（先做，只读）
1. 在 **T0[42]=10+FULL param**（fatal）与 **T0[42]=10+APS-C param**（state A）各采一份：
   - `0x4DFAA0` 出入口：BP `0x89F3A4` 后读 `[x20]`,`[x20+4]`（VdOut 候选）＋ 看 `0x4DFD04` 实际走 `0x4DFD08`（byte7=1 支）还是 `0x4DFF40`（byte7=0 支）；**同 SDM10-A 两态的输出若不同 = H1 实锤**。
   - 读 `0x83ECB0` 的 `out+0x28`（应=0 两态；若非 0 则是 validate→error 路）与 CE 头 `0x1_172C8D14`（=旧 plan+0x54 error 字，`0x97CF90` 写入点）看看是否 0x3ED78/0x2F21A。
2. 在 fatal 当刻读 `G3+0x4bda`、`G3+0x4164`、`G3+0x6254`、`0x1_150D5BFD`(severity 字节)，并在 `0x259C14`/`0x197968` 下断点：**看 fatal 这次走的是 42 表 slot11 还是 severity 合成**（决定 A7 之外要不要补第二点）。
3. 读 `0x83c340` 的返回值两态各一次（应 0/1）；读 `0x1_0FA03EE0+0x37C*16+2`（旧候选共享表 flag）。

### 5.3 1 写（判因果，一次一个变量）
- **W1（最便宜判 byte7 因果）**：在 T0[42]=10 + FULL param 态，**不改指针，只把 4 行 param 块的 byte7 由 0 置 1**（`0x4_1EAD3B78` 同址 +7 等 4 处）→ 若同 state A（不 fatal+虚）⇒ 就是这一 bit（而不是换块/换指针）；若仍 fatal ⇒ 另有原因。
- **W2（判「是不是 getter 这条路」）**：在 A1 态把 `0x83C340` 改成 `mov w0,#1; ret`（file 0x83C340: `20 00 80 52 c0 03 5f d6`，PA `0x4_1D272340`，8 B；全局影响 5 个 caller）→ 若不 fatal，则 byte7 的读者路径（首推 0x4DFAA0）就是开关；若仍 fatal ⇒ 改写 `0x83c340` 不是命中面。
- **W3（只审 0x4DFAA0 这一个分支）**：在 A1 态 `file 0x4DFD04` `540011E0`（`b.eq 0x4DFF40`，byte7=0 支）→ **NOP `d503201f`**（PA `0x4_1CF15D04`，4 B）⇒ 强制走 byte7=1 的 bound 支（`0x4DFD08`）；若 fatal 消失 ⇒ H1 成立（并且比 W2 定点得多）。若只部分好转 ⇒ 还有别的 byte7 面。
- **W4（治标判决）**：A1 态 + **A7 4 B**（`0x4_1CBAD4EC`）→ 看 OSD117 是否消失、是否可录（旧评 80–90% 消 ID117，能录 30–50%）。这是「能不能关掉」的直接答案。

**一句话**：**检测点最可能是 `0x4DFAA0` 这把「byte7 选的 VdOut 上界（6000/3984）」落到下游 CE/IEFW 的 REC geometry 一致性检查（app 内无显式 NG 比较器、无到 0x37C 的静态边，始终 ○）；先用 `0x4DFD04` NOP 或 byte7 单 bit 证因果，同时用 A7 测「关掉」。**

---

### 复算锚
- 块：`a[0x209DB78:0x209DBA0].hex()` = `000100…`（byte1=1）；`a[0x209DBC8:...].hex()` byte7=1；`a[0x209DB78+7]=0`、`a[0x209DBC8+7]=1`。
- getter：`file 0x83C340: cbz x0; 0x83C344 ldr x1,[x0,#0x28]; 0x83C350 ldrb w0,[x1,#7]; ret`；`0x83C360`→`#8`；BL 扫描得 5/8 callers（上表）。
- 0x4DFAA0 byte7 支：`0x4DFCFC bl 0x83C340`（word `940d7191`）→ `0x4DFD00 tst w0,#0xff`（`72001c1f`）→ `0x4DFD04 b.eq 0x4DFF40`（`e0110054`）；`0x4DFF40: w1=0x1770`，`0x4DFD08: w1=0xf90`（`0x4DFD10 mov w1,#0xf90`）→ `0x4DFDD0 cmp w0,w1; b.hs`。
- validate：`0x83ECB0`；classifier `0x83CDE0`；`0x83D660` 查 u16@`0x209E110`；`0x83ECC4 bl 0x83CCF0`（T0）；`0x83EC98`/`0x83ECC4` 是 18 个 T0 caller 中的 2 个；错误 `0x83ED48`/`0x83ED84`；byte 闸 `0x15/0x17/0x1B`（`0x83C090/0x83C110/0x83C1F0`）。
- 写者：`0x259C14` (`826f8052` mov w2,#0x37C)、`0x1775AC` (`806f8052`)、`0x197968` strh；A7 `0x1774EC 89020054`→`14000014`。
- 边界（○）：unicorn 只跑了 classifier 且在**共享全局区补零**下（真实全局态未采）；`0x4DFAA0` 未跑整函数（参数太多）；byte7 的「bound 变化→fatal」是◇不是◆；`0x83ECB0` 的 error 是否真无消费者仍沿用旧证；0x37C 初源仍 ○。
