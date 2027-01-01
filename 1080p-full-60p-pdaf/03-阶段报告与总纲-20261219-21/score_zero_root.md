# round11 · u194：`0x380560` score=0 的直接机制、位表读法与 state0=96.5% 对账

> 2026-12-16 13:38–14:1x｜**全程离线**：未连相机、未跑 stage/apply、未写 NAND/EEPROM。只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，SHA-256 `75a4946f2b762f0b…`）、`work/round11/pd2_read_60p_rec.json`（2026-12-16T13:37:55，v95pd2，60p 广域+动目标+录 10 s）、`work/round11/{pring_read_60p_rec.json,drop_read_60p_rec.json,drop_read_60p_afzone.json,drop_read_30p.json,s74_read_60p_afzone2.json}`、`work/round11/{score_bitrow.md,pdshape_other5.md,other5_state8.md,state_machine_3843b0.md,s74_range_why.md,pd2_probe_plan.md}`、`work/s9port/probe/v95pd2/{build_v95pd2.py,build_v95pd2.json,read_v95pd2.py,README_v95pd2.md,NOTES.md,sess79.py}`。临时反汇编/算术脚本只在 `/tmp/u194/`；**只写本文件**。
>
> 地址口径：`file` = app 镜像文件偏移；`VA = file + 0x1_1CA36000`；`PA = VA + 0x3_00000000`。对象：`S=0x1_15C893D8`、`D=0x1_15C89050`、`ctx=0x1_15C0C1E0`、`state=0x1_15C88FE8`、`PD_CTX=0x1_15C22500`（stride `0xE2B8`，7 槽）、`W=0x1_0F870000`（`W+0x4000+off`：`W5C80=W+0x5C80` 等）、`P_cur=0x1_0FDF8998`、`P_ring` 基 `0x1_0FD61E18`（16 槽 × `0x96B8`）、`P_hist` 基 `0x1_0FDFBE30`（8 槽 × `0x3498`）。
>
> 证据级：**◆证实**（逐指令/逐字节/读数直读）｜**◇推断**（控制流+读数自洽，未单点动态证实）｜**○待证**（缺 live 值）。凡与旧文不同处单列并给依据。

---

## 0. 一页纸结论（先看这里）

1. **score=0 的直接机制（◆ 指令 + ◆ 读数）**：`0x380560` 对候选记录做一次 **5×3 窗**（`0x37EE50`：`hw=min(W5C80=5, block[7]=W)`、`hh=min(W5C82=3, block[8]=H)`，中心=候选记录 `byte0/byte1`，再夹进 block ROI `[col0,col0+W)`×`[row0,row0+H)`），逐格取 `idx=row*41+col`，读 `block(arg10)+0x1254+idx` 的 u8（4-bit phase-valid 掩码）做 popcount 累加；阈值 `((W5C86<<6)·(4·hw·hh)+0x8000)>>16 = 0.25·hw·hh`，`W5C86=64`、满 5×3 时 **=4**，`cmp w0,w13; b.ls` 即 `score≤4` 失败。本轮 `score_last=0`、`thr_last=4` → **最后一次评估的 15 个格子位表字节全为 0**；`fail=4024/4047=99.4%`、`pass=23`（0.57%）。`pass=23` 只证明**至少一个被评分的块**（block0 或 block1；两个 caller 的 block 不同）有 ≥5 个 bit；它**不**证明主路 block0 非空——`0x382C38` 路径（arg=1）评的是 block1。因此“位表全空（两块皆空）”被证伪；“主路 block0 稀疏/落点错/块选错/ROI 错位”是待读验证的主假设（§1、§2）。
2. **“block”是什么（◆ 归约，新）**：`0x380560` 里 `x19=P_obj+arg10*0x186C`、`P_obj=R+0x61D0`、`R=[S+0xC0]`，故 `block0=P_obj+0xB0=R+0x6280`；位表 `x19+0x1304+idx = block(arg10)+0x1254+idx = R+0x74D4+idx`。本轮 `S+A4=0` → 描述符表 `0x1_1DF36CF8+0x14·S+A4`（`0x14` 字节记录）的 `+0xC` 字段为 **0** → `arg10=arg11=0` → **score 读的是 block0**；30p 末拍 `S+A4=1`（`drop_read_30p.json`）→ 按同一链路走记录 1（`+0xC=1`）→ **读 block1**（整轮是否恒 1 未采直方图，◇）。`P_obj` 是 commit 时从 `P_cur` 拷入环槽的副本（`0x37DCD0`：`memcpy(R+0x61D0, P_cur, 0x3498)`）；`P_cur` 的 block0 由冷快照 `0x37DC50` 从 `PD_CTX[slot]+0xAEAC` 拷来（`0x30D8` B）。所以 score 用的位表 = `PD_CTX[slot]+0xAEAC+0x1254` 的副本（本轮 `slot=6` → `PD_CTX[6]+0xC100`）。
3. **`P+0xB0=0xFF800000` 是探针地址错位（◆ 指令 + 3 组读数互证）**：v95pd2 的 Y1 读的是 `[S+0xC0]+0xB0`，而 `S+0xC0` 是 **0x96B8 环槽基址 R**，`R+0xB0` 落在候选记录数组（`0x37C400` 每帧用 `0xFF800000` 初始化 `R+0x0C..R+0x30B7`）里，本来就是哨兵值；真正的 P 对象在 `R+0x61D0`（`P_obj+0xB0=R+0x6280`）或 `P_cur=0x1_0FDF8998`。证据：① `SNAP` 读 `PD_CTX+0xAEAC`（=block0+0）=**0**、`P+0xAC=src8=[PD_CTX+8]`=**6**，但 Y1 `pac_last=0xFF800000` ≠6；② 若 `WCA6=0`（本轮未读；u183/u190 静态=0），`S+A4=(P_cur+0xB0!=0)`（`0x389438–45c`）=0，与 head=0 自洽；若读的是 `R+0xB0=0xFF800000`，S+A4 应为 1，矛盾；③ `R+0xAC` 也在哨兵填充区。**结论：本轮实际 `P+0xB0=0`、`P+0xAC=6`；Y1 的 `pb0_last/pac_last/p_ok` 不能当 P 状态用，应以 SNAP 为准**（§3.2）。
4. **`recv=1 / recval=0 / head=0 / P+0xB0=0` 的语义（◆ 指令）**：`0x379AE0` 的条件是 `flag = [slot+0xADE8] != 0`（即 payload+0xADE0）；`flag!=0` 时写 `block+0 = [flag_ptr+4] = recval`（`0x379b58–5c`），再按 4-phase 源重建位表。故 `recv=1` = **记录有效（重建已执行）**，`recval=0` = **记录值就是 0**，`head=0` 是 `block+0=recval` 的直接结果，**不是“失败/无效”**。由此连带：`S+A4=(head!=0)=0` → 选描述符 0/block0；`0x380560` 的 `|s16|` 门阈值 `W5C8C·(block+0+1)=50·1=50`（`0x380924–28`、`0x380d0c–34`）——`block+0=0` 不是“无阈值”，而是最小阈值 50。
5. **“冷完成 100% + score fail 99.4%”可以共存（◆/◇）**：冷完成 941/941 只证 `0x37AF10→0x37AFF0→0x379AE0→0x37DC50` 跑过；`flag=1` 证 `0x379AE0` 确实清了位表并按 4-phase 源重建。位表稀疏/空只能来自 **4-phase 源（payload `+0x358C/+0x85C4`）在 ROI 内稀疏/为空、ROI/原点错位、或块选择（block0 vs block1）/相位布局不匹配**；不能从“cold=100%”推出“位表非空”。`pass=23` 证明两块中至少一块有 bit（可能是 block1 路径），**不能证明主路 block0 非空**。**“位表未重建/两块全空”假设：不成立；“主路 block0 稀疏/落点错/块选错/ROI 错位”是当前主假设**（§1.5、§2、§5）。
6. **score fail ≠ code5（◆ 控制流，关键对账）**：`0x380560` 的 score 失败路径（`0x380E00`）并不必然返回 NULL。若候选列表 `x27 != 0`，失败分支把返回候选 `x24=x27`（`found` 标志另置 0），调用方 `0x380FB0` 收到非 NULL 后在 `found==0` 时进入 **`0x3810d4` 的第二道门**：5×3 窗上对 **u32 状态表 `block+0x628`** 按 LUT `{4,2,1,0}` 求和，`≥2×area`→码 0、`≥0.533×area`→码 1、否则码 4；**码 5 只来自 `0x380560` 返回 NULL（主搜索 NULL → `0x381904`，9×5 二次窗不过才留 5）**。本轮 `NULL=2064/4073=50.7%`、非 NULL `2009`；`E00=4024=score_fail`（每个 score 失败都进 E00），`E94=7`（pass 路径中 `x26!=0∧x26[0]==0` 的首次放行）。因此 **99.4% 的 popcount 失败里，约一半主搜索仍返回非 NULL 候选去走 0.533 门**（非 NULL 2009 中只有 23 次 score 过门，其余只能来自失败仍返回/非 score 路径）；而当前轮 `S78 last=1`、`S0=1`、`S70=0x012E070F`、`S12/S14` 为同值副本、`state0=96.5%` 指向 **main 占优**（与纯录 60p `state=8/other5=100%`、afzone `main 35.4%` 不同）。**不要把本轮 99.4% fail 直接写成“本轮 99.4% 码5/失焦”**；`out+0x80` 直方图本轮未采（○）。
7. **`state0=96.5%` 最可能是“main 停泊 + re-arm/复位门”的混合，不是 score=0 造成（◇）**：`0x3843B0` 在 `S78≤1` 时 state0 即失败留 0；末拍 `S78=1`、`S0=1`、`S70/S12/S14` 有效 → 末拍是 main，state0 是正常停泊。另一方面 `re-arm=213`（≈20.5% 的 Y1）每次清 state=0；`0x387D80` 另有 6 个复位门（`B8∈{5,6}`、`S+6D≠0`、`W03.bit1`、`WCA6≠0`、`mode∈{4,5,6}`、`B8∈{1,4}∧S78==2`）也会清 state=0 并跳过状态机。本轮 **`W03=0` 排除 `W03.bit1` 门**；其余（`B8`、`mode`、`S6D`、`WCA6`、`S78` 直方图）未采。1037 拍里活跃态只有 `state3=6、state4=12、state6=10、state8=8`（无 1/2/5/7）→ 状态机只在罕见的 `S78≥2` 拍上从 0→3→4→6→8；main 拍基本从 0 起步（无 5/7）。**是否被旁路门整体跳过，需下一枪读 `B8/mode/S6D/WCA6` + `0x387DD0` 原因分桶 + `0x387F04` 调用数 + `S78` 直方图**（§4）。
8. **`S0=1 / S12=1807 / S14=302`（◆ 解码）**：`S+0x12 = col|row<<8 = 0x070F` → `(col=15,row=7)`；`S+0x14=0x012E=302`；与 `S70=0x012E070F`（低 8 位 col=15、次 8 位 row=7、高 16 位 val=302）完全一致 → `S+0x12/S+0x14` 是**上一主结果**（`S0=1` 时 `0x381D90` 用它作 zone 起点/夹取，`0x381f94–fa0`）；`S0=1` 只在主路冷支写（`0x38890c–91c`）。`S74=3485`：若沿用 afzone2 的 `S+A8=9822/S+AC=42081`，3485 **低于下界**（域外下侧）；本轮未读 `S+A8/S+AC`，且 `0x37DF60` 不钳位（`base` 外域早退/mode1 可 <A8）→ **“域内”待证**，下一枪必读 `S+A8/S+AC` 与 `P+0x58/60/7C/80/84`（§4.4）。
9. **地址更正（◆ 算术）**：`PD_CTX[6] = 0x1_15C22500 + 6×0xE2B8 = 0x1_15C77550`（**不是** `0x15C78350`；差 `0xE00`）。`block0=slot+0xAEAC=0x1_15C823FC`；`flag0=slot+0xADE8=0x1_15C82338`；`recval0=slot+0xADEC=0x1_15C8233C`；`bit0=slot+0xC100=0x1_15C83650`；`4phase0=slot+0x358C=0x1_15C7AADC`；`block1=slot+0xC718=0x1_15C83C68`；`bit1=slot+0xD96C=0x1_15C84EBC`；PA 全部 `+0x3_00000000`（§2.2 全表）。
10. **修法排序（§5）**：先做**纯只读**（PD_CTX[6] block0/1 的 flag/recval/ROI/位表/4-phase/u32 表 + P_cur + S+A8/AC/B8/mode/S78 直方图）——零风险、直接分辨“4-phase 空 / ROI 错位 / 块选错 / 0.533 门”；再做探针扩展（0x380560 窗口 15 字节 + 候选列表 x27/arg10/ROI + 0x380FB0 0.533/2×area 分布 + 0x387DD0 原因）；行为 A/B（D58/shape、AF 区、30p 对照）排第三；**不做**强置 state、旁路 score 门、盲改 W5C80/82/86、盲改 S+A4/recval、盲搬 SDM/44B（§5.4）。

---

## 1. Q1：score=0 的直接机制（`0x380560` 5×3 窗）

### 1.1 窗口选格：`0x37EE50`（◆ 逐指令）

`0x380c28 bl 0x37EE50`（`0x380560` 内），入参：`x0=&sp+0x120`（`[sp+0x120]=候选记录 word0`，byte0=col、byte1=row）、`w1=W5C80=5`、`w2=W5C82=3`、`x3=[sp+0xb0]=block(arg10)`、`x4=&sp+0x124`（输出 4 字节）。

| 步骤 | 指令（file） | 行为 |
|---|---|---|
| hw | `0x37ee58–6c` | `w6=min(w1, block[7]=W)`；`[x4+2]=w6`（5 与 W 取小） |
| hh | `0x37ee70–84` | `w5=min(w2, block[8]=H)`；`[x4+3]=w5`（3 与 H 取小） |
| 中心 | `0x37ee88–94` | `w2=rec.col − (hw>>1)`；`w0=rec.row − (hh>>1)`（5→−2、3→−1，即**以候选格为中心的 5×3**） |
| 列夹取 | `0x37ee98–b4`、`0x37eed8` | 若 `col0_roi ≥ c0` → 起点=col0_roi；否则 `c0=min(c0, col0_roi+W−hw)`；`[x4]=起点` |
| 行夹取 | `0x37eeb8–d4`、`0x37eedc` | 同上，用 `row0_roi`/`H`；`[x4+1]=起点` |

- **原点/步长**：无额外步长；窗内连续 `row∈[row0,row0+hh)`、`col∈[col0,col0+hw)`。网格宽固定 **41**（`row*0x29+col`，`0x380c60/0x380c7c–84`），不是相对 ROI 的局部索引。
- **ROI 来源**：`block+5/+6`（col0/row0）、`block+7/+8`（W/H），由 `0x379AE0` 从 payload `u16[slot+0x14/16/18/1A]` 生成（`0x379b60–bac`），并可能被 `0x37A3FC` 在重建前调整（`0x37a9b0–dc`）。`0x37EE50` 的夹取保证**窗口必在 ROI 内**；若候选中心在 ROI 外，窗口会被吸到 ROI 边界。
- 本轮 `thr_last=4` ⇒ `0.25·hw·hh=4` ⇒ `hw·hh=15` ⇒ **满 5×3**（W≥5、H≥3、ROI 足够），故本轮 `W=41,H=19` 与阈值 4 自洽。

### 1.2 阈值与 score 循环（◆ 逐指令）

- **阈值**（`0x380bf4–0x380c44`）：`w10 = W5C86<<6`（`W5C86=W+0x5C86=64` → 4096；若 `x26==0` 或 `x26[0]==0` 则用 `W5C84=64`，`0x380de8–fc` 同值）；`w13=hw·hh`；`ubfiz w13,w13,#2,#0xe` → `4·hw·hh`；`umaddl x10,w10,w13,0x8000`；`lsr w13,x10,#16` → `(((W5C86<<6)·4·hw·hh)+0x8000)>>16 = 0.25·hw·hh`（64 时）。满 5×3 = `(4096·60+32768)>>16 = 4.25→4`。**严格 `>` 才过**（`cmp w0,w13; b.ls 0x380e00`，`0x380ce0–e4`）：`score≤4` 即失败。
- **累加**（`0x380c48–0x380cdc`）：
  - `w10=row_start`、`w12=row_start+hh`；若 `w10≥w12` → 空窗 → `0x380e00`（算失败；本轮 `E00==score_fail`，无额外空窗计数 → 空窗路径未发生，◇）。
  - `w11=col_start`、`w4=col_start+hw`；`w7=row*41+col_start`；内层 `x1=(w7−col_start)+col = row*41+col`；`ldrb w2,[x19+0x1000+x1+0x304]`；若 `x22!=0` 再 `ldrb w1,[x22+0x1000+x1+0x254]` 并 `orr`；`cnt v0.8b/addv` 得 popcount，累加并 `&0xffff`。
  - ⇒ `score = Σ_{row,col} popcount( block(arg10)+0x1254+row*41+col | (arg10≠arg11 ? block(arg11)+0x1254+… : 0) )`。本轮两个已知 caller 都 `arg10==arg11`（§1.3）→ **无 OR，单块**。
- **失败/放行**（`0x380ce8–0x380f4c`）：
  - 过门：`x26==0`→`0x380cfc`；`x26[0]==0`→`0x380e74`（`x26[1]++`，与 `W5C88=1` 比；`≥`→`0x380f44` 置 `x26[0]=1` 后 `0x380cfc`；否则 `0x380ea0`）；`x26[0]!=0`→清 `x26[1]/[2]` 后 `0x380cfc`。
  - `0x380cfc`：`[sp+0x2900]`（=调用方 `0x380FB0` 的 `[sp+0x155]`，**found 标志**）写 1；再走 `|s16|` 门（`0x380d0c–34`：`|s16[block0+0x10+2·idx]| < W5C8C·(block+0+1)` → `0x380e64`：写 out code=0、`x24=x27`）或 `0x37F420` 去重（相等→`0x380e50` 码 2）。
  - 失败 `0x380e00`：`x26==0`→`0x3809b8`；`x26[0]==0`→`0x380ea8`（清计数、`x24=x27`、found→0）；`x26[0]!=0`→`x26[2]++`，若 `W5C8A=3 > x26[2]` → `0x380cfc`（**失败但仍放行**），否则清 `x26[0]/[2]`、`x24=x27`、found→0（`0x380e38–4c`）。
- **`E94=7` 的正确语义**：`0x380e94` 只在 **score 过门且 `x26!=0 ∧ x26[0]==0`** 的路径（`0x380ce8→0x380cec→0x380cf0→0x380e74`）执行；因 `W5C88=1`，`x26[1]` 由 0→1 后 `1≥1` → `0x380f44` 置 `x26[0]=1` 放行。故 7 = 所有过门中走该分支的次数；`x26==0` 的 `0x382C38` 路径过门走 `0x380ce8 cbz→0x380cfc`，不到 E94。**不是“失败重试 7 次”**。

> **本轮读数对账**：`fail=4024、pass=23、last=0、thr=4`（`pd2_read_60p_rec.json`）→ 最后一次 score 评估的 15 个位表字节全 0；历史 4047 次评估中只有 23 次 popcount>4。`E00=4024=E00_minus_scorefail=0` ⇒ 4047 次 score 比较的失败全部进了 `0x380E00`（无空窗、无其它来源）。`4073−4047=26` 是总主搜索数减 score 比较数（◇：若每调用至多 1 次候选评估，即 26 次主搜索未到 score 比较的 early 路径，如 `0x3809a8/0x3809b4`；若存在多候选评估的调用，则未到 score 的调用数更多）。

### 1.3 谁填位表、何时填（◆ 控制流）

- **冷路径**：`0x37AF10`（`status=[x19]`）`cbz w0,0x37aff0` → `memcpy(PD_CTX[slot]+8, [pkt+8], 0xE2B0)`（`0x37aff8–0x37b014`）→ `bl 0x379AE0(sp+0x106, sp+0x110, PD_CTX[slot]+8)`（`0x37b018–2c`）。热路径（`status!=0`）只令 `PD_CTX[slot][0]=status+0x100`，不调 `0x379AE0`、不做 `0x37DC50` 快照（`0x37af68/6c`、`0x37af70–dc`）。
- **`0x379AE0` 三遍**（◆）：
  1. block 头（`0x379b4c–0x379c1c`）：`x10 = payload+0xADE0 + 8·iter`（flag）；`x7 = block(iter)`；`x8 = PD_CTX+slot+0x14 + 0x5038·iter`（ROI 源）。**仅 `[x10]!=0`** 才写 `block+0=[x10+4]=recval`、`block+5=(u16[x8+4]−2)&0xff`（>2）、`block+6=u16[x8+6]>>2`（≠0）、`block+7=min(u16[x8],41)`、`block+8=(u16[x8+2]>>2)`（<0x4D）否则 19；`flag==0` 跳过并保留 payload 原内容。
     - **flag 谁写/何时=1**：app 内没有写 `payload+0xADE0` 的指令；它是完成包 `[x19+8]` 的 0xE2B0 载荷的一部分，在冷路径被 `memcpy(PD_CTX[slot]+8, [pkt+8], 0xE2B0)`（`0x37aff8–0x37b014`）原样带入。故 `flag0=1` 的写者是 **产数/完成侧（payload 生产者，app 外，○）**；`0x379AE0` 只在 `0x379b4c` 读它。热路径不拷贝、不重建。
  2. `flag!=0` → `0x37A3FC`：从全局 `0x1_15C85810` 与 block ROI 读/排序 4-phase，写 `block+0x10` s16、`block+0x628` u32，并调整 block ROI（`0x37a9b0–dc`）。
  3. `flag!=0` → `0x37A25C`：`memset(block+0x1254,0,0x30B)`（`0x37a2ec–f8`）；读 ROI `w16=block+5(col0)、w13=block+6(row0)、w15=block+7(W)、w14=block+8(H)`（`0x37a2fc–318`）；对 `row∈[row0,row0+H)`、`col∈[col0,col0+W)`（`0x37a31c–3d4`）：
     - `bit b`（b=0..3）读 `u16[PD_CTX+slot+0x358C+block·0x5038 + 2·(180·row+col+2+45·b)]`（`0x37a37c–390`：`+0x1AC0`、`+0x3584`、`#4`，与 u190 同）；`!=0` 则 `1<<b` OR 进当前字节；写回 `block+0x1254+row*41+col`（`0x37a3bc–c4`）。
  - `flag==0`：第 2/3 遍都不跑，位表保留 payload 原值。
- **快照**：`0x37DC50(x0=PD_CTX 槽, x1=P 基)`：`memcpy(x1+0xB0, x0+0xAEAC, 0x30D8)`（`0x37dc60–70`）；`memcpy(x1+0x3188, x0+0xDF86, 0x30B)`（`0x37dc74–88`）；`x1+0xA8=u16[x0+0xDF84]`；`x1+0xAC=u32[x0+8]`（`0x37dc8c–a0`）。调用者是冷回调 `0x3796E4/0x379730`（`0x3796F4/0x37976C bl 0x37DC50`），`x1`=回调注册的 arg0。
- **P_cur / 环槽 / 提交（◆，新定位）**：
  - `0x37D4C0/0x37D4E8/0x37D4E0` 初始化：`0x1_0FD61E18` 为 16 槽 ×`0x96B8` 环（模板 `0x1_1DF36C00`）；`0x1_0FDF8998` 为 `P_cur`（`0x3498` B）；`0x1_0FDFBE30` 为 8 槽 ×`0x3498` 的 P 历史（`0x37d454–480`）。
  - `0x37DE40` 用 key `[obj+0x6C]` 在 16 槽环中找当前槽并返回槽基址 R；`S+0xC0 = R`（`0x38953c/0x389544`、`0x38a060/0x38a068`）。
  - `0x37DA40` 构建/返回 `P_cur`（末尾 `0x37dbd0 ldr x0,[x23,#0xc18]=0x1_0FDF8998`）；冷回调注册的 arg0 = 描述符 `[+0x10]` = `0x37DA40` 返回的 `P_cur`（`0x38A594–b8`、`0x379800: [x20+0x10]`），故 `0x37DC50` 把 block0 拷进 **`P_cur+0xB0`**。
  - commit `0x37DCD0`：`0x37ddb8 bl 0x37C400(P_cur, R)`；`0x37ddd4 add x0,x23,#0x1d0`（`x23=R+0x6000`→`R+0x61D0`）；`0x37ddd8 bl memcpy(…, P_cur, 0x3498)`；`0x37ddf8 strb w0,[x20]`（槽 valid=1）。⇒ `P_obj=R+0x61D0` 是 `P_cur` 的提交副本，`P_obj+0xB0=R+0x6280` 即 block0 快照。
  - `0x37C400`（T/记录构建）在 `R+0x0C..R+0x30B7`（0x10 步长，末项 `R+0x30AC..30B7`）用 `0xFF800000/0xFF800000/0x00FF00FF` 填充（`0x37c41c–50`）→ **`R+0xB0/R+0xAC` 是候选记录区哨兵**，非 P 字段。

### 1.4 两个 caller 的 `arg10/arg11` 与“块选择”（◆，新）

`0x380FB0` 只有两个 caller：`0x381D90@0x382144`、`0x382C38`；`0x380560` 只有 `0x380FB0@0x381068/0x3818e8` 两处 BL（全镜像扫描；与 u190 一致）。`0x380FB0` 把 `arg10/arg11`（栈 `[sp+0x10]/[sp+0x18]`）分别送入 `0x380560`。本轮主路的 `arg10/arg11` 链：

1. `0x388310` 入口：`w22 = u32[S+0xA4]`（`0x388338`）；`x24=[0x388ED0]=0x1_1DF36CF8`（描述符表，静态在 app file `0x1500CF8`）；`x0 = 0x1_1DF36CF8 + 0x14·S+A4`（`0x3883c4–d4`，存 `[sp+0x70]`）；`x1 = sp+0x70`；`x0 = [S+0xC0]`；`bl 0x381D90`（`0x3883f8–fc`）。
2. `0x381D90`：`x24=[x1]`（描述符）；`w0=[x24+0xC]` → `[sp+0xdc]`（`0x381e64–68`）；`[sp+0xb0]=x24+0xC`，`w3=[x24+0xC]` → `[sp+0xf0]`（`0x381eb4–bc`）；调 `0x380FB0` 时 `[sp+0x10]=[sp+0xf0]`、`[sp+0x18]=[sp+0xdc]`（`0x382104–128`）→ **`arg10=arg11=desc[+0xC]`**。
3. 描述符表（◆ 静态，file `0x1500CF8`，每项 `0x14`）：

| S+A4（索引） | `[0]` | `[4]` | `[8]` | `[0xC]`→arg/block | `[0x10]` |
|---:|---:|---:|---:|---:|---:|
| **0**（60p 各轮：60p_rec/afzone/pd2） | 0 | 0 | 2 | **0 → block0** | 1 |
| **1**（30p） | 1 | 4 | 2 | **1 → block1** | 0 |
| 2..7 | idx | idx−1 | 2 | 0 → block0 | 1 |

- `S+A4` 的写者（◆）：`0x389438–45c`：`x22=*[0x1_15C21A70]=P_cur`（global：`0x38a620–38` 把 `+8` 拷到 `+0`；`0x379708` 把冷回调 arg0=P_cur 写入 `+8`）；`w1=[x22+0xB0]=P_cur+0xB0`；`WCA6=[W+0x5CA6]`；若 `WCA6==0` → `S+A4 = (w1!=0)`（`0x389938–40`）。否则取行表（未采 WCA6；u183 静态 0）。
- ⇒ **60p 本轮 `S+A4=0` → 索引 0 → `arg10=0` → score 读 block0**；30p 末拍 `S+A4=1` → 索引 1 → `arg10=1` → **score 读 block1**（◇ 整轮恒 1 待直方图）。`0x382C38` 路径固定传 1（`0x382c28–30`）→ 也读 block1，且 `arg1=0`（`0x382c18`，无 retry 记录，`x26=0`）。
- **连带影响**：`head`（`P_cur+0xB0`）为 0 使 `S+A4=0`，不仅是一个标志，还**决定被评分的块是 block0**；若 60p h1v3 的 4-phase 有效数据落在 block1（或 block0 稀疏），会被“块选择”放大成 score 失败（◇候选假设，需读两块的表/4-phase 验证，§2）。

### 1.5 本轮 score=0 的机制判断（◇/○）

**直接结论**：`last=0/thr=4` = 最后一次评估的 15 字节位表全 0；`fail=99.4%` = 绝大多数候选窗 popcount≤4；`pass=23` = **至少一个被评分的块**（block0 或 block1；两个 caller 不同）有 ≥5 bit，**不能**单凭它断定主路 block0 非空。可能原因按可检性排序：

> **“若位表全 0 或 ROI 内全 0 → score=0”的精确化**：若被评块位表 779 B 全 0 → 任何窗 popcount=0 → score=0（不可能有 pass）；若只有 ROI 外的字节为旧/残值、ROI 内全 0 → `0x37EE50` 把窗夹在 ROI 内，窗内仍全 0 → score=0；若 ROI 原点/宽高偏移，重建写入区与候选窗（zone rect）错开，也会大量 0。本轮 `pass=23` 只排除“两块都全 0”；**主路 block0 全 0 或 ROI 内全 0 仍可能**（pass 可来自 block1 的 `0x382C38` 路径），必须直读 block0 位表/ROI。

1. **4-phase 源稀疏/为空（◇→强候选）**：`flag0=1`、`W/H=41×19` 说明 `0x379AE0` 重建跑了；若 payload `slot+0x358C` 的 4-phase u16 在 ROI 内大面积 0（h1v3 8-wide 稀疏帧/行，或相位/行布局与硬编码 `180·row+col+2+45·b` 不匹配），位表自然稀疏。需读两块 4-phase 非零直方图 + 两块位表非零计数。
2. **block0 稀疏而 block1 有值（◇）**：本轮 `S+A4=0`→block0；30p 读 block1；`0x382C38` 也读 block1。需对比 `block0+0x1254` 与 `block1+0x1254` 非零计数、`flag0/flag1`、`recval0/recval1`、ROI。
3. **ROI/原点/格错位（◇）**：`block+5/+6`（col0/row0）本轮未读；`0x37A3FC` 会调整 ROI（`0x37a9b0–dc`）。若 origin 非 0 或 `origin+W/H` 越出 41×19，重建循环会写偏/越界，zone 内候选窗可能落在未写区。需读 `block0+5..+8`、`block1+5..+8` 并检查 `col0+W≤41 ∧ row0+H≤19`。
4. **窗口落点/候选分布（◇）**：zone0=(9,4,13,7)→col9..21,row4..10；zone1=(14,7,13,5)→col14..26,row7..11。若 4-phase 有效格只在少数行/区，多数 5×3 窗踩空。用位表逐行/逐列非零图 + 在 `(15,7)` 窗复算即可分辨。
5. **阈值/相位计数口径**：阈值只有 4（满 5×3），不是“popcount 天然不够”；单一格 4 bits 全非零即 4，仍需至少 2 格/5 bit 才过。若 8-wide 实际需要两 block 合并（`arg10≠arg11`），当前两位相等会丢掉一半相位——但两个 caller 都等值（◆），只能靠读两块验证。

---

## 2. Q2：位表 `block+0x1254` 的读法、PA 地址与判据

### 2.1 数据结构归约（◆）

```
S+0xC0 (u64) = R = P_ring 槽基址 = 0x1_0FD61E18 + slot*0x96B8   (slot 0..15；P_ring 16 槽)
R+0x61D0             = P_obj（P_cur 的 commit 副本，0x3498 B）
P_obj+0xB0           = block0 = R+0x6280
P_obj+0x191C         = block1 = R+0x7AEC
P_obj+0xA8/0xAC      = u16[PD_CTX+0xDF84] / u32[PD_CTX+8]
P_obj+0x1304+idx     = block0+0x1254+idx = 4-bit phase-valid 位表（score 的 x19 项）
P_obj+0x2B70+idx     = block1+0x1254+idx = 位表（score 的 x22 项；仅 arg10!=arg11 时 OR）
R+0x0C..R+0x30B7     = 候选记录数组（0x37C400 以 0xFF800000 初始化；R+0xB0 在此内！）

P_cur               = 0x1_0FDF8998（= 16*0x96B8 环之后）
P_cur+0xB0          = block0（0x37DC50 冷快照目标）；P_cur+0x191C=block1
P_cur+0x1304+idx    = block0 位表；P_cur+0xB0+0x1254=0x1_0FDF9C9C
P_cur+0x2B70+idx    = block1 位表（0x1_0FDFB508）
P_cur+0xA8/0xAC     = A8 源 / src8

PD_CTX[slot]        = 0x1_15C22500 + slot*0xE2B8   (slot 0..6；7 槽)
  +0x000 status；+0x008 src8（payload 首 u32）
  +0xADE8 flag0（payload+0xADE0）；+0xADEC recval0（payload+0xADE4）
  +0xADF0 flag1（payload+0xADE8）；+0xADF4 recval1（payload+0xADEC）
  +0xAEAC block0 基：+0x00 u32(=recval0 当 flag0!=0)；+0x05 col0；+0x06 row0；+0x07 W；+0x08 H
                      +0x10 s16[779]；+0x628 u32[779]；+0x1254 u8[779] 位表
  +0x358C 4-phase 源 block0（u16 索引 180*row+col+2+45*b）
  +0xC718 block1 基（同布局）；+0x85C4 4-phase 源 block1
  +0xDF84 u16（→P+0xA8）；+0xDF86 覆盖图（0x30B）；+0xDF86.. 由 0x37DC50 拷到 P+0x3188
```

**score 侧的地址归约（◆）**：`0x3808a8 mov x2,#0x61d0; add x8,x25,x2`（`x25=arg0=R`）→ `P_obj`；`0x3808b8–c0` 得 `x8=R+0x61D0+arg11*0x186C+0xB0`；`0x3808c8–d0` 得 `x2=R+0x61D0+arg10*0x186C+0xB0`；`0x3808f8–900` 得 `x19=R+0x61D0+arg10*0x186C`；`0x380c88–90` 读 `x19+0x1304+idx` = `block(arg10)+0x1254+idx`。`0x380FB0` 里 `0x380fe8–ff4` 另算 `block(arg10)=arg0+arg10*0x186C+0x6280`（与 `R+0x6280` 相同）。

### 2.2 服务模式可读 PA 地址表（本轮 `idx=6`，`slot=6`）

> PA = VA + `0x3_00000000`。`PD_CTX[6] = 0x1_15C77550`（**更正**：不是 `0x15C78350`；`6×0xE2B8=0x55050`）。

| 读点 | VA | PA（服务模式 `0x48`） | 说明/判据 |
|---|---|---|---|
| PD_CTX[6] 基 | `0x1_15C77550` | `0x4_15C77550` | status(+0)、src8(+8) |
| flag0 / recval0 | `0x1_15C82338` / `0x1_15C8233C` | `0x4_15C82338` / `0x4_15C8233C` | `[+0]`=valid 字节；`+4`=u32 记录值。**flag0=1 才重建 block0** |
| flag1 / recval1 | `0x1_15C82340` / `0x1_15C82344` | `0x4_15C82340` / `0x4_15C82344` | block1 同义（本轮未读，必补） |
| block0 头 +5..+8 | `0x1_15C82401..404` | `0x4_15C82401..404` | col0,row0,W,H；`W/H` 本轮 SNAP 已得 41/19；**origin 未读** |
| block0 位表 `+0x1254` | `0x1_15C83650` | `0x4_15C83650` | **u8[779]**；非零数/逐行/`(15,7)` 窗 popcount |
| block0 4-phase 源 | `0x1_15C7AADC` | `0x4_15C7AADC` | u16；索引 `180*row+col+2+45*b`（b=0..3） |
| block0 s16 表 | `0x1_15C8240C` | `0x4_15C8240C` | `+0x10`；`|s16|<50` 判决（block+0=0） |
| block0 u32 表 | `0x1_15C82A24` | `0x4_15C82A24` | `+0x628`；0.533/2×area 门（LUT `{4,2,1,0}`） |
| block1 头 +5..+8 | `0x1_15C83C6D..C70` | `0x4_15C83C6D..C70` | 30p/`0x382C38` 用；必读对比 |
| block1 位表 `+0x1254` | `0x1_15C84EBC` | `0x4_15C84EBC` | u8[779] |
| block1 4-phase 源 | `0x1_15C7FB14` | `0x4_15C7FB14` | u16；索引同上 |
| block1 s16 / u32 | `0x1_15C83C78` / `0x1_15C84290` | `0x4_15C83C78` / `0x4_15C84290` | `+0x10` / `+0x628` |
| 覆盖图 | `0x1_15C854D6` | `0x4_15C854D6` | `+0xDF86`，0x30B |
| A8 源 / P+0xA8 | `0x1_15C854D4` | `0x4_15C854D4` | u16；S+A8 同值（强推断） |
| **P_cur** | `0x1_0FDF8998` | `0x4_0FDF8998` | 固定地址；`P+0xB0`=`0x4_0FDF8A48`；位表0=`0x4_0FDF9C9C`；block1=`0x4_0FDFA2B4`；位表1=`0x4_0FDFB508`；`+0xA8/0xAC`=`0x4_0FDF8A40/A44` |
| P_ring 槽基 R | `0x1_0FD61E18+slot*0x96B8` | `0x4_0FD61E18+slot*0x96B8` | `S+0xC0`；**本轮 13:38 live 读 S+0xC0=0**（power cycle 后 S 复位）；`R+0xB0=哨兵`，`P_obj=R+0x61D0`、block0=`R+0x6280`、位表=`R+0x74D4` |
| S / D / state / W | `0x1_15C893D8` / `0x1_15C89050` / `0x1_15C88FE8` / `0x1_0F870000` | `0x4_15C893D8` / `0x4_15C89050` / `0x4_15C88FE8` / `0x4_0F870000` | `S+A4=+0xA4`、`S+C0=+0xC0`、`S+B8=+0xB8`、`S+6D=+0x6D`、`S+A8/AC=+0xA8/+0xAC`；`WCA6=W+0x5CA6`；`W5C80..8E=W+0x5C80..` |
| P_cur 全局指针 | `0x1_15C21A70` | `0x4_15C21A70` | `[+0]`=`P_cur`（`0x38a620–38` 同步）；`[+8]` 冷回调写入 |
| retry 状态记录 | `0x1_15C88FD8 + 6*desc[0] + 3*zone` | 同 | 本轮 desc[0]=0 → `0x1_15C88FD8`(zone0)/`+3`(zone1)，3 字节 `[0]`valid、`[1]`/`[2]`计数 |
| 描述符表（静态） | `0x1_1DF36CF8`（file `0x1500CF8`） | 不必 live | `S+A4=0`→rec0 `+0xC=0`→block0；`S+A4=1`→rec1 `+0xC=1`→block1 |

### 2.3 判据（读回后按表判）

1. **flag 与 ROI**：`flag0/flag1` 决定是否重建；`block+5..+8` 读 `col0,row0,W,H`。若 `col0+W>41` 或 `row0+H>19` → ROI 越界（◇ OOB/错位）；若 origin 非 0 → 候选窗/位表索引可能整体偏移。本轮 `W/H=41/19`；**origin 未读，是首要缺口**。
2. **位表非零计数**：`count(bit0[0..778]!=0)` 与逐行计数（0..18 行）。判据：
   - `bit0` 全 0 **且** `4phase0` 有非零 → `0x379AE0` 重建/索引/ROI 问题（◇）；
   - `bit0` 全 0 **且** `4phase0` 全 0 → 4-phase 源为空（payload/产数/块选择问题）；
   - `bit0` 稀疏（如仅某几行/区）而 `4phase0` 也稀疏 → 源稀疏（h1v3 稀疏/相位布局）；
   - `bit0` 密集但 `(15,7)` 窗为 0 → 候选窗与位表区域错位/zone 对齐问题。
3. **`(15,7)` 5×3 窗复算**（用 `S70` 主结果位置）：`rows=6..8, cols=13..17`；`score = Σ popcount(bit0[row*41+col])`（单块；`arg10==arg11`）。判据：`score>4` 才过；若 `(15,7)` 窗 >4 而 `score_last=0`，说明最后评估的候选不是 `(15,7)`（候选中心另在别处，需探针采 `x27` 的 col/row）。
4. **4-phase 源核对**：对 `bit0` 非零格，检查对应 4 个 u16（`4phase0 + 2*(180*row+col+2+45*b)`）是否非零；若 `bit0` 与 `4phase0` 不一致 → ROI/索引/布局问题。若 4-phase 非零集中在不按 `180*row+col+2+45*b` 的位置（如不同 stride/8 相位），→ 相位布局不匹配（◇）。
5. **0.533 门复算**（解释 `S78=1` 主结果）：对同一 5×3 窗，`s53 = Σ LUT{u32_0[row*41+col]}`（LUT=`{4,2,1,0}`，file `0x37EF90`）；`area=15`；`2×area=30`、`0.533×area` 阈值=`(15*0x8889+0x8000)>>16=8`。判据：`s53≥30`→码 0；`8≤s53<30`→码 1；`<8`→码 4（`0x381114–30`、`0x381990`）。**该门只在 found=0 的候选路径（`0x381084→0x3810d4`）执行**；若 found=1（score 过门/失败放行）且 out code ≤1，`0x3810b4` 直接跳 `0x381140` 返回，不跑 0.533 门（此时码 0 可来自 `|s16|` 门 `0x380e64`）。若 `S78=1` 且 `s53≥8`，本轮 main 码可由 **u32 表门**产生，与 popcount 失败无关（与 §1.5/§0-6 自洽）。
6. **`|s16|` 门**：本轮 `block0+0=0` → 阈值 `50·(0+1)=50`；读 `s16[idx]`（`block0+0x10`），统计候选窗内 `|s16|<50` 比例；`<50` 会走 `0x380e64` 写码 0（`0x380d0c–34`）。
7. **块对比**：`flag1/recval1/ROI1/bit1/4phase1/u32_1` 与 block0 并排；若 block1 明显更密 → 60p `S+A4=0→block0` 的块选择本身就是失败放大器（30p 读 block1 可解释 77% main 的另一半）。
8. **状态相关**：`S78` 直方图、`S+B8`、`mode=[0x1_15C20988+8]&0xffff0fff`、`S+6D`、`WCA6`、`S+A8/S+AC`、`S+74`、`S+0/12/14/70`；见 §4。

### 2.4 最小只读脚本（服务模式；`--apply` 语义与既有脚本一致，只读不改）

> 需要相机在服务模式 `04DA:2370`；沿用 `sess79.CamBox`（`0x48` 限额 + fd 重开）。**只写本文件，不新建脚本**；以下为可直接粘贴的只读片段（纯只读，等价 `read_v95pd2.py --apply` 的只读语义；位表 779B≈195 次 `0x48`，两块≈390 次，CamBox 自动重开）。读之前确认相机已由 lead 允许只读访问。

```python
# 只读：PD_CTX[6] block0/block1 + P_cur + 关键 S/D/W 字段（不写任何内存）
import struct, sys
sys.path.insert(0, "work/s9port/probe/v95pd2")
from sess79 import CamBox

def rd(c, pa, n):
    b = bytearray(); s = pa & ~3; e = (pa + n + 3) & ~3
    for a in range(s, e, 4):
        b += c.read48(a)          # CamBox 内建 limit/reopen
    return bytes(b[pa - s: pa - s + n])
def u32(c, pa): return struct.unpack("<I", rd(c, pa, 4))[0]
def u16(c, pa): return struct.unpack("<H", rd(c, pa, 2))[0]
def u8(c, pa):  return rd(c, pa, 1)[0]

PD = 0x4_15C77550            # PD_CTX[6]（=0x15C22500+6*0xE2B8）
c = CamBox(limit=150, pace=0.01)
out = {}
out["status"] = u32(c, PD); out["src8"] = u32(c, PD + 8)
out["flag0"] = u8(c, PD + 0xADE8); out["recval0"] = u32(c, PD + 0xADEC)
out["flag1"] = u8(c, PD + 0xADF0); out["recval1"] = u32(c, PD + 0xADF4)
for blk, base in (("b0", 0xAEAC), ("b1", 0xC718)):
    o = PD + base
    out[blk] = dict(head=u32(c, o), col0=u8(c, o+5), row0=u8(c, o+6),
                    W=u8(c, o+7), H=u8(c, o+8))
    bits = rd(c, PD + base + 0x1254, 779)
    out[blk]["bit_nz"] = sum(1 for x in bits if x)
    out[blk]["bit_rows"] = [sum(1 for x in bits[r*41:(r+1)*41] if x) for r in range(19)]
    # (15,7) 5x3 窗：row 6..8, col 13..17
    cells = [(r, cc) for r in range(6, 9) for cc in range(13, 18)]
    out[blk]["win_157_pop"] = sum(int(bits[r*41+cc]).bit_count() for r, cc in cells)
    # 4-phase：只抽样该 15 格 ×4 phase（避免整块 20KB 扫描；需要全图再单独跑）
    ph4 = []
    for r, cc in cells:
        for b in range(4):
            v = u16(c, PD + (0x358C if blk == "b0" else 0x85C4)
                    + 2 * (180*r + cc + 2 + 45*b))
            ph4.append(v)
    out[blk]["win_157_4ph_nz"] = sum(1 for v in ph4 if v)
    # 0.533 门（u32 表 + LUT {4,2,1,0}）：只需 15 格
    lut = (4, 2, 1, 0)
    vals = [u32(c, PD + base + 0x628 + 4*(r*41+cc)) for r, cc in cells]
    out[blk]["win_157_u32"] = vals
    out[blk]["win_157_s53"] = sum(lut[v] if v < 4 else 0 for v in vals)

# P_cur（固定地址，power cycle 后仍在）+ S 关键字段
PC = 0x4_0FDF8998
out["P_cur"] = dict(B0=u32(c, PC+0xB0), A8=u16(c, PC+0xA8), AC=u32(c, PC+0xAC),
                    mode=u8(c, PC+0x58), P60=rd(c, PC+0x60, 8).hex())
for name, pa in [("S0", 0x4_15C893D8), ("SA4", 0x4_15C8947C), ("S70", 0x4_15C89448),
                 ("S74", 0x4_15C8944C), ("S78", 0x4_15C89450), ("SA8", 0x4_15C89480),
                 ("SAC", 0x4_15C89484), ("SB8", 0x4_15C89490), ("S6D", 0x4_15C89445),
                 ("S12_14", 0x4_15C893EA), ("state", 0x4_15C88FE8),
                 ("WCA6", 0x4_0F875CA6), ("AFmode", 0x4_15C20990),
                 ("D45_50", 0x4_15C89095), ("D56", 0x4_15C890A6), ("D58", 0x4_15C890A8)]:
    out[name] = rd(c, pa, 8 if name == "S12_14" else 4).hex()
print(out)
```

- 说明：`bit_rows`/`win_157_pop`/`win_157_4ph_nz`/`win_157_s53` 直接回答“位表空/稀疏/ROI 错/块选择/0.533 门”。全 4-phase 非零图（`0x5038` B）如需可另跑一次（≈5000 次 `0x48`，建议 `pace` 调小、分两次会话），先做上面最小集即可分流。
- 后置读：`0x380560` 的候选列表/窗口/score 分布、`0x380FB0` 的 0.533 门、`0x387DD0` 原因分桶需要探针（§5）。

---

## 3. Q3：与本轮读数的对账

### 3.1 `recv=1 / recval=0 / head=0 / P+0xB0=0` 意味着什么（◆ 指令 + 读数）

| 读数 | 来源/语义 | 判读 |
|---|---|---|
| `PD_CTX cold=941/941`、`hot=0`、`status(快照)=1` | `0x37AF4C` 入口 `*x19==0` 计冷；冷路径尾 `PD_CTX[slot][0]=[sp+0x58]`（`0x37b1cc–d4`；本轮 SNAP 读回=1） | 冷完成发生 941 次（100%），`0x379AE0`/`0x37DC50` 都执行；**“只有热完成/冷路径没跑”被排除** |
| `SNAP n=941`、`src8=6`、`head=0` | SNAP 在 `0x37DC50` 入口采 `PD_CTX+8`（=6）、`PD_CTX+0xAEAC`（=block0+0=0） | 与 `0x37DC50` 拷贝顺序自洽 |
| `snap_recv=1` | `u8[PD_CTX+0xADE8]`=flag0=1 | **记录有效**；`0x379AE0` 第 1/2/3 遍都执行（block0 头=recval0、ROI、位表重建） |
| `snap_recval=0` | `u32[PD_CTX+0xADEC]`=0 | 记录值=0（不是失败码）；`flag0!=0` → `block0+0=recval0=0`（`0x379b58–5c`），即 `head=0` 的成因 |
| `W/H=41×19` | `PD_CTX+0xAEB3/B4`=block0+7/+8 | `0x379b8c–bac` 生成；**由 payload u16[slot+0x14/0x16] 决定**；与 `0x37EE50` 窗口阈值 4 自洽 |
| `S+A4=0`（Y1 直方图 [1037,0]） | `0x389438–45c`：WCA6=0 时 `S+A4=(P_cur+0xB0!=0)` | 与 `head=0` 一致；**同时**把描述符索引置 0 → 主路评 block0（§1.4） |
| `pb0_last=0xFF800000`、`pac_last=0xFF800000` | Y1 读 `[S+0xC0]+0xB0/+0xAC`=`R+0xB0/+0xAC` | **探针地址错位**：`R+0xB0`、`R+0xAC` 都在 `0x37C400` 用 `0xFF800000` 初始化的候选记录区（实测两处均 0xFF800000）；**不是 P 字段**。真值：`P+0xB0=0`（SNAP）、`P+0xAC=6`（src8）；若 WCA6=0，`S+A4=0` 也反证真 P+0xB0=0（若读 R+0xB0=0xFF800000≠0，S+A4 会=1） |

### 3.2 探针错位的三条独立证据（◆）

1. **`R+0xB0` 是哨兵**：`0x37C400`（每个 route-A commit 调用，`0x37DDB8 bl 0x37C400`）在 `0x37c41c–50` 把 `R+0x0C..R+0x30B7` 按 16B 步长写成 `{0xFF800000,0xFF800000,0x00FF00FF}`；`R+0xB0 = R+0x0C+10×0x10+4` → `0xFF800000`。`R+0xAC = R+0x0C+10×0x10+0` → `0xFF800000`。**与 Y1 读数逐字节吻合**。
2. **`0x37DC50` 的 dst 是 `P_cur`**：回调注册 arg0=`P_cur`（`0x38A594–b8`→`0x379800` `[x20+0x10]`→`0x37B6A0` 表），`0x37DC50` 写 `P_cur+0xB0`；`0x37DCD0` 把 `P_cur` 拷到 `R+0x61D0`。故 ring 中 P 字段在 `R+0x627C/0x6280`（P+0xAC/+0xB0），不在 `R+0xAC/0xB0`。
3. **`S+A4` 读的是 `*[0x1_15C21A70]=P_cur`**（`0x3893e0–3e8`，`0x38a620–38` 维护），不是 `S+0xC0`；`S+A4=0` 与 `P_cur+0xB0=0` 一致。

### 3.3 `cold=100%` 与 `score fail 99.4%` 共存 → 冷完成但位表/值空？

- **不可能“值空”**：`recv=1`、`W/H=41×19` 证冷完成/重建已跑；`recval=0` 是“有效零值”，不是空记录。
- **位表不是“两块全空”**：`pass=23`（4047 次中 0.57%）说明至少有 ≥5 bit 的评分窗存在；但评分覆盖两个块（主路 block0、`0x382C38`/30p 的 block1），**不能逐块证明**。**“主路 block0 稀疏/落点错/块选错/ROI 错位”** 才是与读数相容的假设；主路 block0 是否全 0 必须直读（§2.4）。
  - 若 4-phase 源在 60p 下确实稀疏（h1v3 帧率/行稀疏），多数窗口 score≤4 正常；23 次过门来自局部密集窗；
  - 若 4-phase 源其实密集但被写进 block1（或不同 stride/相位布局），block0 位表就会稀疏/空；
  - 若 ROI 原点/宽高偏移，位表只在 ROI 内写，zone 窗可能踩空。
- **与 `NULL=2064/4073`（50.7%）的关系**：本轮失败分两类：①候选列表 `x27==0`（`0x380bd0 cbz x27,0x380dd0`）→ 走 fallback 中心（`0x380dd0` 从 `[sp+0x108]` 取中心）评 score，失败 → `x24=x27=0` → NULL → 0x9×5 二次窗（`0x381904`）；②`x27!=0`：score 失败仍返回候选 `x24=x27`（found=0），`0x380FB0` 转而用 **u32 状态表**的 0.533/2×area 门出码 0/1/4。另有 early 分支（`0x3809a8/0x3809b4→0x3809b8`）设 `x24=x27`：`x27!=0` 时同样非 NULL、`x27==0` 才 NULL。**所以 99.4% popcount 失败不等于 99.4% 码 5**：本轮非 NULL 占 49.3%，`S78 last=1`（码 1，main）说明最后拍至少过了 0.533 门；`state0=96.5%` 与 `S0=1/S70/S12/S14` 有效进一步支持 main 占优（但 `out+0x80` 未采，主/other 精确比例 ○）。
- **对“score 门失败为主”的限定**：本轮 `0x380560` 的 popcount 门几乎全失败（◆），但**它并不单独决定码 5**；码 5 的直接判据是 `0x380560` 返回 NULL + 9×5 二次窗不过（`0x381904–0x381988`）。若要解释纯录 60p 的 `code5=100%`，根因是“主搜索 NULL≈100%”（候选列表为空 / early reject），而非 score≤4 本身；afzone 60p（main 35.4%、code4=685、code5=1635）则是非 NULL 约 54% + 0.533 门部分过；本轮（pd2）非 NULL 49.3% + 末拍 main → 更接近 afzone 一侧，但因广域+动目标与 D58=2 的具体几何不同，需 `out+0x80` 直方图定比例。

### 3.4 与 30p / afzone / u152 的 `flag`/位表/`recval` 对账（◇/○）

| 轮次 | `S+A4` | 评分块 | `recval`/head | 已知 out+0x80 | 预期 `flag`/位表/`recval` |
|---|---:|---|---|---|---|
| **本轮 pd2 60p**（广域+动目标，D58=2） | 0 | **block0** | recval/head=0（◆） | 未采；末拍 S78=1、state0=96.5% → 偏 main | flag0=1（◆）；位表稀疏/落点/ROI 待读；block1 未读（○） |
| afzone 60p（D58=2，main 35.4%） | 0 | block0 | 未采 | main 1274/3599；code4=685；code5=1635 | 若同机制：非 NULL≈54%，popcount 可能也大量失败；`0x380FB0` 0.533 门出 main/4；需同探针复测（○） |
| 纯录 60p（D58=1，main 0%、code5=837） | 0 | block0 | 未采 | main 0；code5=100% | 主搜索 NULL≈100%（候选列表空/early reject）→ code5；`flag` 未必 0（本轮已证冷完成/flag=1 仍可 code5） |
| 30p（D58=1，main 77.1%） | **1** | **block1** | 预期非 0（S+A4=1 → head≠0） | main 415/538；code4=23；code5=100 | `recval` 非 0 → head≠0 → S+A4=1 → desc1 → **block1**；block1 位表/4-phase 应较密（○） |
| u152 60p（D58=4，main 960/960） | 未采 | 未知（S+A4 决定） | 未采 | main 100% | 若 S+A4=0→block0、若 1→block1；需补测 S+A4/块表（○） |

> 对账要点：**30p 与 60p 不只是 D58/帧率不同，评分块也不同（block1 vs block0）**（◆ 静态 + 读数 S+A4=1/0 吻合）。这使“60p block0 稀疏、30p block1 密集”成为一个自然可检假设；u152 的 S+A4 未知，不能用它反证。另：`u152` 是 60p D58=4 且 main 100%，若其 S+A4=0，则 block0 在“shape=4/该 AF 区”下可密集——说明 60p 的 block0 并非永远空，差异在 AF 区/shape/目标/帧供给。

---

## 4. Q4：为什么 `state0=96.5%`

### 4.1 读数（◆）

- Y1=1037，state 直方图 `[1001,0,0,6,12,0,10,0,8]`：**state0=1001（96.5%）**、活跃 1..6=28（2.7%）、state8=8（0.8%）；**state1=state2=state5=state7=0**；非零只有 3/4/6/8。
- `re-arm=213`（`0x38A148` 路径 210 + `0x38A19C` 路径 3）；`S78 last=1`；`S0=1`；`S70=0x012E070F`（col15,row7,val302）；`S12/S14` 同值副本；`S+A4=0`；`D56=2,D58=2`；zone0=(9,4,13,7)、zone1=(14,7,13,5)；`D+0x44=1`、`D+0x40=0x14`、`D+0x41=9`、`D+0x42=0x85`、`D+0x4E=15`、`D+0x4F=7`；`W02=W03=0`。

### 4.2 三条来源，按证据排序（◇）

1. **main 停泊（最强，与末拍自洽）**：`0x3843B0` 的 state0 逻辑在 `S78≤1` 时失败留 0（`0x3844EC`，u187 §3.3）；末拍 `S78=1`、`S0=1`、`S70` 非哨兵、`S12/S14` 为上一主结果 → 末拍是 main。本轮 `S0=1` + `S70=0x012E070F`（`(15,7)` 落在 zone0 9..21,4..10 与 zone1 14..26,7..11 内）说明主结果路在工作；`state0` 是 main 帧的**正常停泊**。若整轮以 main 为主（广域+动目标，D58=2 与 afzone 同形），96.5% state0 与 28 个 other 拍（3/4/6/8）自洽：other 拍从 state0 启动 sweep，走到 6/8；下一 main 拍时状态机若已被 re-arm/门清 0，则不会进 state5/7（解释了 state5=state7=0）。
2. **re-arm 复位（确定存在，量级 20.5%）**：`re-arm` 213 次（≈20.5% 的 Y1）经 `0x387C70 → 0x387CD4 → 0x3841B0` 清 state=0（u187 §2.2/§6.1）；同时清 `S+98` 等，造成后续 `0→2→3` route-B 过渡（◇）。re-arm 与 Y1 的精确相位未采（◇），但 20% 量级的复位是 state0 的重要来源；其余 state0 需 main 停泊或旁路门解释。
3. **`0x387D80` 旁路/复位门（可能与 re-arm 叠加）**：命中任一即 `bl 0x3841B0` 清 state=0 并**跳过状态机**（`0x387DD0`）：
   - `S+B8∈{5,6}`（`0x387d90–9c`）；
   - `S+0x6D≠0`（`0x387da0–a4`）；
   - `ctx+0x818` 指向字节的 bit1（`W02+1=W+3=W03` 的 bit1；`0x387dac–b8`）；
   - `WCA6=[W+0x5CA6]≠0`（`0x387dbc–cc`）；
   - `state∉1..6 ∧ (u16[0x1_15C20988+8]&0xffff0fff)∈{4,5,6}`（`0x387de0–0e0c`）；
   - `state∉1..6 ∧ B8∈{1,4} ∧ S78==2`（`0x387f28–f50`）。
   **本轮 `W03=0` ⇒ 第 3 门排除**；`S6D/B8/mode/WCA6` 未采（○）。

> 说明：u191 的旁路门结论若与本文件不同，以本文件引用的 `0x387D80` 逐指令为准；`W03=0` 是确定的排除项。`S+B8` 是“模式/结果相关量”（`0x389390` 写入 `S+B8=w21`，u187/u183），旧轮 r4-30 的 B8 读数（W20A/W20B）不一致，**不能假定 B8∉{5,6}**。

### 4.3 `S+78=1 / S0=1 / S12=1807 / S14=302` 的意义（◆）

- `S+0x70` 是**主结果输出**（`0x388538 stp w1,w28,[S+0x70]`，u183 §0-3；低 16=col|row<<8、高 16=PD 值）。本轮 `0x012E070F` → col=15,row=7,val=302；`S+0x12=0x070F`、`S+0x14=0x012E` 是同一结果的副本（`S+0x10..17` 的 u64=`0x0000_012E_070F_0000`，byte2..5 正好是 col/row 与 val）。`S0=1` 表示“已有主结果”，`0x381D90` 在 `S0==1` 时用 `S+0x12/14`（上一主结果）作 zone 起点（`0x381f94–fa0`）；本轮 `(15,7)` 同时落在 zone0 与 zone1 内 → 与 `S12/S14` 自洽。
- `S+0x78=1`：末拍 `out+0x80=1`（main，`0x388468–470`），不是 5/other；`0x387F18` 才在 `0x3843B0` 成功时写 `S+B0`；state0 遇 main 时 `0x3843B0` 不产出 target，主路另有 `0x388A04` 写 `S+B0`（u187 §6.1）。
- `S74=3485`：`0x37DF60` 的 PD→位置输出。**待证**：若 `S+A8=9822/S+AC=42081`（afzone2 pring 实测），则 `3485<A8`，属域外下侧；但 `0x37DF60` 不钳位（base 外域早退或 mode1/mode2 可产出 <A8），且本轮未读 `S+A8/S+AC`（可能随 mode/区变化）。**下一枪必读 `S+A8/S+AC` 与 `P+0x58/0x60/0x7C/0x80/0x84`**，再判“域内”。若确为域外，需查 `0x37DF60` 的 A/B/C/D 路（`s74_range_why.md` §1.5）。

### 4.4 结论

`state0=96.5%` 与“score=0”没有直接因果：状态机在 `S78/S74` 之后，**state0 主要由 (a) main 帧停泊（本轮末拍 main、S0=1、S70 有效，支持 main 占优）+(b) re-arm 213+(c) 可能的 `0x387D80` 旁路门** 共同造成。`state3/4/6/8=28` 说明状态机不是“从未运行”，而是只在 `S78≥2` 的少量拍上从 0 起步扫到 6/8；`state5/7=0` 说明 main 帧未在 1..6 状态下累积跟踪（要么状态从 0 起步、要么被复位门/re-arm 清掉）。**判定“停泊 vs 旁路”的最小补读**：`S78` 直方图 × `state` 直方图、`S+B8`、`AFmode`、`S+6D`、`WCA6`、`0x387DD0` 原因分桶、`0x387F04`（真正调状态机）与 `0x387F28`（state∉1..6 冷路径）计数、`0x387C70` caller 分桶。**不要**用强置 state=1..6 / 旁路 D2 来“修”（u187 不投清单）。

---

## 5. Q5：可执行的修法/诊断（按风险/收益）

### 5.1 只读（零风险，最高收益；先做）

1. **PD_CTX[6] block0/block1 + P_cur 全表读**（§2.4 脚本）：flags、recval、ROI（origin+W/H）、位表非零计数/逐行、`(15,7)` 5×3 窗 popcount、4-phase 非零（窗内/全图）、u32 0.533 分、`|s16|` 分布、`S+A8/S+AC/S74/B8/6D`、`S78/state`、`AFmode`、`WCA6`、D 字段。**判据矩阵见 §2.3**。这一步直接回答：位表空 vs 稀疏 vs ROI 错位 vs block0/block1 块选 vs 4-phase 布局 vs 0.533 门。
2. **`out+0x80` × `S78` × `state` 三联直方图**（下一包；当前轮完全缺）：确认本轮 main/other 比例、code4/5 比例与 state0 的真实对应；决策“99.4% popcount 失败是否真的影响码 5”。
3. **30p 同探针 + 同场景对照**：30p `S+A4=1 → block1`；读 block1 位表/4-phase/ROI/recval 与 out+0x80；与 60p block0 对比，直接验证“块选择 + 2 路相位”假设。
4. **afzone/u152 复测**：同 v95pd2 或扩展包；对比 D58=2/4、zone rect、S+A4、两块位表/4-phase、0.533 门。u152（main 100%）若 S+A4=0 则 block0 正常，若 =1 则 block1 正常；这条能区分“块选”与“AF 区/目标”。

### 5.2 诊断性探针扩展（低风险；只读 DRAM，不改数据）

1. **0x380560 内部**（`0x380CE0` 附近或 `0x380c58` 窗入口）：采 `x19/x22`（块基址）、`arg10/arg11`、`[sp+0x124..127]`（窗起点/hw/hh）、候选 `col/row`（`[sp+0x120]`）、15 字节位表、`w0` score、`w13` thr；并计 `x27!=0` vs `x27==0`、`found` 标志（`[sp+0x2900]`）、`x26[0]`、E94/E00 分桶。**判据**：`x27==0` 比例高 → NULL/码 5 来自候选列表空；`x27!=0` 且 score≤4 常发生 → 走 0.533 门；窗口 15 字节全 0 与位表非零区不重叠 → 落点/ROI。
2. **0x380FB0 两道门**：`0x3810d4` 路径的 `0x37EEF0` 分数、`0x2Xarea`/`0.533×area`、码 0/1/4/5 分支计数；`0x381904` 9×5 二次窗通过率；`0x381084` found 分支计数。**判据**：码 0/1 是否主要来自 0.533 门（而非 score 过门）；本轮 `S78=1` 是否由此产生。
3. **state 旁路**：`0x387DD0` 各原因分桶（`0x387D90/DA4/DB8/DCC/DF0/E0C/F50`）、`0x387F04` 调用数、`0x387F28`、`0x387C70` caller 分桶、Y1 处 `S78` 直方图 × `state`；同步采 `S+B8`、`AFmode`、`S+6D`、`WCA6`。**判据**：若 `B8∈{5,6}`/`mode∈{4,5,6}`/`S78==2` 导致 `0x387DD0` 高且 `0x387F04` 低 → “旁路门”；若 `0x387F04` 高、`S78` 多 ≤1、state0 高 → “main 停泊”。

### 5.3 行为 A/B（中风险，仅诊断；每次只改一个变量）

1. **同配置复现 D58=1 vs 2 vs 4（AF 区）+ 静止 vs 动目标**：对照 `0x380560` NULL/score、block0/1 位表、out+0x80、state。已有证据：D58=1→main 0/code5 100%；D58=2→main 35.4%；D58=4（u152）→main 100%。**先确认 D58=2 的广域+动目标 vs afzone 的差异**。
2. **若读数证实“block0 空/稀、block1 有值”**：可做**诊断性**单变量（不改产品）：临时把 `S+A4` 或描述符 `+0xC` 指到 block1（即 60p 走 30p 的评分块），观察 score/NULL/out+0x80 是否改变。**风险**：`S+A4` 同时影响 desc[0]（retry/zone 语义）、`|s16|` 阈值（随 block+0 变）、以及 30p 的块选择耦合；仅单拍/诊断包、有回滚（拔电池/冷启动）。
3. **若读数证实“4-phase 空/布局错”**：走产数/配置线（SDM10/h1v3 帧供给、44B/plan、相位打包），不是 app 段 score 阈值；先读 4-phase 全图/非零分布再定。
4. **若读数证实“ROI 原点/宽高错位”**：先量 `block+5..+8` 与 payload `u16[slot+0x14/18]`；任何“修 ROI”都属诊断（改变 `0x37A3FC` 调整/夹取或 payload），需先确认哪个写者错（producer payload vs 0x37A3FC vs 0x379AE0）。

### 5.4 不投清单（按当前证据）

- **不要**把 `score≤4` 当作码 5 的唯一/直接原因去 NOP `0x380CE4`、调 W5C80/82/84/86、改 `0x3810d4`/`0x381904` 门：码 5 只来自 NULL+9×5 失败，且本轮 `S78=1` 已证 main 可在 popcount 失败下产出；盲改阈值会同时改 0.533/|s16| 行为。
- **不要**强置 state=1..6、旁路 D2、改 `0x3841F0`/NOP `0x38483C`/改 `0x384910` 阈值（u187 §6.4）：不改变 score/码 5 根因，且破坏 other×非活跃保护。
- **不要**盲目改 `S+A4`、`recval`、`head`、`block+0` 作为“修复”：它们与描述符索引、|s16| 阈值、30p 块选择强耦合；只能读数后做诊断单变量。
- **不要**在未读 4-phase/两块表前重投 SDM10/44B/B-2、41×13 全局补丁、W06/W34/T0[42]/0x388A04 NOP 等历史已否项。
- **不要**用 `Y1 的 pb0_last/pac_last/p_ok` 判 P 状态（已证地址错位）；也不要用 13:38 的 pring live 读（`S+0xC0=0`，S 已复位）当录制期状态。

---

## 6. Q6：结论 + 下一步（≤5）

1. **`score=0` 机制已钉到指令层**：`0x37EE50` 5×3 窗（中心=候选、夹 ROI）→ `block(arg10)+0x1254+row*41+col` 单块 4-bit 掩码 popcount → 阈值 `0.25·hw·hh=4`；`last=0` = 末窗 15 字节全 0；`pass=23` 只证至少一个评分块非空（可能 block1），主路 block0 是否全空待读 → 定位在“块0 稀疏/落点/ROI/块选”，不是“冷完成失败/两块必全空”。
2. **块选择链（新）**：`S+A4=(P_cur+0xB0!=0)` 同时索引 `0x1_1DF36CF8` 描述符表，`desc[+0xC]` 即 `arg10=arg11`；本轮 `S+A4=0→block0`，30p `S+A4=1→block1`。读 block0 与 block1 两张位表/4-phase 是下一枪最高价值动作。
3. **`pb0_last=0xFF800000` 是探针错位**：Y1 读 `R+0xB0/0xAC`（候选记录区哨兵），真值 `P+0xB0=0`、`P+0xAC=6`（SNAP），`S+A4=0` 自洽；后续任何 P 状态读数改用 `PD_CTX[6]`/`P_cur=0x1_0FDF8998`/`S+0xC0+0x6280`。
4. **本轮不是纯录 60p 的“码 5 100%”形态**：`S78=1`、`S0=1`、`S70=0x012E070F`、`S12/S14` 有效、`state0=96.5%` 指向 main 占优；`score fail 99.4%` 与 `NULL 50.7%` 通过“失败仍返回候选→0.533 门（u32 表）”共存。**下一枪必须采 `out+0x80` 直方图** 来给 main/other/code4/5 定量，不能仅凭 score 计数下“失焦/码5”结论。
5. **下一步（按顺序）**：① 用 §2.4 只读脚本读 `PD_CTX[6]` block0/block1（flag/recval/ROI/位表/4-phase/u32）+ `P_cur` + `S+A8/S+AC/S74/B8/6D` + `S78/state`；② 扩展探针采 `0x380560` 候选/窗口/score/found、`0x380FB0` 0.533 门、`out+0x80`×`S78`×`state`、`0x387DD0` 原因；③ 30p 同探针/同场景对照 + afzone/u152 复测；④ 若证实块选/ROI/4-phase 具体项，再做单变量诊断（§5.3）；⑤ 在此之前不投任何 score 阈值/state/数据盲改。

---

## 附录 A：关键指令/字节速查（file）

| 地址 | 指令/字节 | 含义 |
|---|---|---|
| `0x37ee58–84` | `ldrb w6,[x3,#7]` / `ldrb w5,[x3,#8]` | `hw=min(5,W)`、`hh=min(3,H)` |
| `0x37ee88–d8` | 中心 `col−(hw>>1)`/`row−(hh>>1)`，夹 ROI `[block+5/6, +7/8]` | 5×3 窗起点 |
| `0x380924–28` | `ldr w2,[x19,#0xb0]`; `madd w1,w2,w1,w1`（w1=W5C8C=50） | `|s16|` 阈值=`50·(block+0+1)` |
| `0x380c00` | `ldrh w10,[W+0x5C86]`; `lsl #6` | 阈值权重（64→4096） |
| `0x380c18–28` | `W5C82/W5C80` → `bl 0x37EE50` | 窗选格 |
| `0x380c34–44` | `4·hw·hh`、`+0x8000`、`>>16`、`w13` | 阈值=0.25·hw·hh（5×3→4） |
| `0x380c88–90` | `ldrb w2,[x19+0x1304+idx]` | block(arg10)+0x1254+idx |
| `0x380c98–a4` | `ldrb w1,[x22+0x1254+idx]`、`orr`（x22=block(arg11) if arg10≠arg11） | 第二块 OR |
| `0x380ca8–b4` | `cnt v0.8b; addv` | popcount |
| `0x380ce0–e4` | `cmp w0,w13; b.ls 0x380e00` | score≤thr 失败 |
| `0x380e00–4c` | 失败分支（x26[0]/W5C8A） | 失败仍可能 `0x380cfc` 放行或 `x24=x27` 返回 |
| `0x380f44–4c` | `strb #1,[x26]`; `strb wzr,[x26,#1]`; `b 0x380cfc` | E94 走过后的首次放行 |
| `0x381084–88` | `ldrb [sp+0x155]`（found）；`cbz → 0x3810d4` | found=0 走 0.533 门 |
| `0x3810f4–130` | `0x37EEF0`；`cmp w0,w2`(2·area)；`0x8889`；`cmp w0,w1`(0.533·area) | 码 0/1/4 门 |
| `0x381134–3c` | `mov w0,#1; str [out]` | 码 1（main） |
| `0x38172c–30` | `str wzr,[out]` | 码 0（main） |
| `0x381904–10` | `mov w0,#5; str [out]`；`0x381914–7c` 9×5 二次窗 | 码 5→3 升级门 |
| `0x381990–94` | `mov w0,#4` | 码 4 |
| `0x380fe8–ff4` | `madd x0,arg10,0x186C,x8; add x0,x0,#0x6280` | `block(arg10)` in `0x380FB0` |
| `0x3808a8–900` | `R+0x61D0`、`arg10/11*0x186C`、`+0xB0` | `P_obj`/`block` 归约 |
| `0x388338` | `ldr w22,[S+0xA4]` | S+A4 作描述符索引 |
| `0x3883c4–d4` | `[0x1_1DF36CF8]+0x14·S+A4` | 描述符表（file `0x1500CF8`） |
| `0x381e64–68` / `0x382104–128` | `desc[+0xC]` → 栈 arg10/arg11 | 块选择（0→block0；1→block1） |
| `0x37dc60–a0` | `memcpy(dst+0xB0, src+0xAEAC, 0x30D8)`、`+0xDF86→+0x3188`、`+0xDF84→+0xA8`、`+8→+0xAC` | 冷快照 |
| `0x37dcd0–ddc` | `0x37C400(P_cur,R)`；`memcpy(R+0x61D0, P_cur, 0x3498)` | commit 环副本 |
| `0x37c41c–50` | `0xFF800000` 填 `R+0x0C..0x30B7` | 证明 `R+0xB0/0xAC` 是哨兵 |
| `0x37da40–37dbd0` | 构建/返回 `P_cur=0x1_0FDF8998` | 快照 dst |
| `0x37de40–7eb4` | 16 槽 ×0x96B8，基 `0x1_0FD61E18` | 找 S+0xC0 环槽 |
| `0x37d4c0/d4e0/d4e8` | 初始化 16×0x96B8 环、8×0x3498 P 历史、`P_cur` | 对象布局 |
| `0x379AE0` 路径 `0x37a25c–3d4` | `memset(block+0x1254,0,0x30B)`；ROI 循环；4-phase `+0x358C+block*0x5038+2*(180r+c+2+45b)` | 位表重建 |
| `0x379b4c–b9c` | `[slot+0xADE8]!=0` 才写 block 头/ROI；`block+0=[+0xADEC]` | flag/recval/ROI |
| `0x37a3fc–a9dc` | 读全局 `0x1_15C85810`，写 s16+u32，**调整 block ROI** | 重建前处理 |
| `0x387d90–f50` | 六条旁路门；命中 → `bl 0x3841b0` | state=0 复位门 |
| `0x389438–45c` | `S+A4=(P_cur+0xB0!=0)`（WCA6=0） | S+A4 写者 |
| `0x389390` 入口 `mov w21,w0`、`str w21,[S+0xB8]` | `S+B8` 写者（模式/结果相关） |

## 附录 B：本轮读数与地址核对

- `PD_CTX[6]=0x1_15C77550`；`cnt_idx=6`；`cnt_st0=941`；`snap n=941`、`status=1`、`head=0`、`src8=6`、`recv=1`、`recval=0`、`W/H=41×19`。
- `S+A4` 直方图 `[1037,0]`；`S0=1`；`S70=0x012E070F`→`(col15,row7,val302)`；`S12=0x070F=1807`、`S14=0x012E=302`；`S74=3485`；`S78=1`；`S+A8/S+AC` 未采（○；afzone2 为 9822/42081）。
- `D56=2`、`D58=2`；`D+0x44=1`、`+0x45..50` = zone0 `(9,4,13,7)`、zone1 `(14,7,13,5)`；`+0x4E=15,+0x4F=7`（上一结果）；`+0x40=20,+0x41=9,+0x42=133,+0x43=1`。
- `W5C80..8E = 5/3/64/64/1/3/50`（`w.matches_expect=true`）；`W02/W03=0`。
- `0x380560`：`score_last=0`、`thr_last=4`、`pass=23`、`fail=4024`、`NULL=2064/4073`、`E00=4024`、`E94=7`、`W5C88=1`、`W5C8A=3`。
- `state` 直方图 `[1001,0,0,6,12,0,10,0,8]`；`arm1=210, arm2=3, total=213`。
- 13:38 live `pring` 读：`S+0xC0=0`（null）、`S0=0`、`S70=0x030B1329`、`S74=0xFF800000`、`S78=6`、`D56=0`、`D58=0` → **power cycle 后 S/route-A 复位态**，不能与录制期 Y1 快照混用。

## 附录 C：离线复跑（只读 capstone）

```bash
cd <workdir>
.venv-mac/bin/python /tmp/u194/ds.py 0x37EE50 100   # 窗选格
.venv-mac/bin/python /tmp/u194/ds.py 0x380BD0 110   # 阈值/score 循环
.venv-mac/bin/python /tmp/u194/ds.py 0x380E00 90    # 失败/放行
.venv-mac/bin/python /tmp/u194/ds.py 0x3810D0 60    # 0.533 门
.venv-mac/bin/python /tmp/u194/ds.py 0x387D80 140   # 旁路门
# 描述符表：file 0x1500CF8（0x14 B/项；[0]=0/[0xC]=0 → block0；[1]=1/[0xC]=1 → block1）
```

## 附录 D：边界与诚实声明

- 全程离线；未连相机、未跑 `--apply`、未写 NAND/EEPROM；只写本文件。§2.4 脚本为只读片段，须由 lead 按相机安全流程执行。
- 本轮 **未读**：`PD_CTX[6]` block0 的 origin（`+5/+6`）、4-phase 非零、位表非零、block1 全部、`P_cur` 实值、`D+0x45` 已在 Y1 读到（zone 已读）但 `D+0x44/D+0x40..43` 只在洞内；`S+A8/S+AC`、`S+B8`、`S+6D`、`WCA6`、`AFmode`、`S78` 直方图、`out+0x80` 直方图、`x27`/found/0.533 门/`0x387DD0` 分桶均未采。凡涉及这些的结论均标 ◇/○。
- **`S74=3485` 的“域内”**：按 afzone2 的 `A8=9822/AC=42081` 属域外下侧；本轮未读 A8/AC，不能排除域界随 mode/区变化；标 ○，已在 §4.3 列入必读。
- **`u191` 报告未见于 `work/round11/`**；§4 的旁路门为对 `0x387D80` 的独立逐指令复核（u187 之外补 `W03.bit1` 精确地址与六门顺序），与 u191 若有差异以代码为准。
- 其余未定：`src8=6` 的语义（payload 首 u32；与 idx=6 是否同源 ○）、`recval` 的物理含义（记录值/尺度，○）、`0x37A3FC` 的 ROI 调整细节（仅确认存在与入口，未逐支拆）、`0x380560` 候选扫描/去重（u183 已述，本文件未重拆）。

*本文件只写 `work/round11/score_zero_root.md`；未改其它文档、未连相机、未写 NAND。*
