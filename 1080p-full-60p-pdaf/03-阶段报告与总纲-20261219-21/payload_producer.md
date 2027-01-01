# round11 · u202：PD payload producer — 0xE2B0 载荷的写入链、plane2、flag/recval 与 60p `recval0=0`

> 2026-12-16 14:47–15:2x｜**全程离线**：未连相机、未跑 `--apply`/stage、未写 NAND/EEPROM。只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B；`file = VA − 0x1_1CA36000`；下文的「app 0xXXXX」都是 file 偏移，括号内给 VA 时另标）、`work/check443_1215/native/app/` 的 Ghidra 还原稿（仅作交叉核对，关键结论都回到逐指令反汇编）、`work/alldiff/dump/eep_V12.bin`/`eep_V13.bin`（EEP 静态镜像；V27 运行期 EEP 未直读），以及 `work/round11/{payload_block_chain.md(u199), chain_master_20261216.md, pd2_read_60p_rec.json, drop_read_30p.json, sb0_47728_origin.md}`、`work/s9port/probe/v95pd4/{build_v95pd4.json, pd4_probe_plan.md}`。临时脚本只在 `/tmp/u202/`；**只写本文件**。
>
> 证据级：**◆ 证实**（本轮逐指令/逐字节复核，或「◆ 静态 + ◆ 同轮读数」）｜**◇ 推断**（控制流+读数自洽，未见 live 单点）｜**○ 待证**（缺 live 值或本轮未拆到底）。**「引 uXXX」** = 沿用前文结论、本轮未重拆。EEP 数值来自 V12/V13 静态镜像；V27 运行期同偏移只有 `W5C8C=50`、`W5C48/4A=981`、`WCA6=0` 等少量点被旧轮直读对上，故凡以 EEP 值做的推演标 ◇。

---

## 0. 一页纸结论（先看这里）

1. **0xE2B0 载荷的写入者全部在 app 内，是 app 自己的 PBLM 任务链**，不是「外部未解包件」或 RTOS 直接写的（更正 u199 §0-2「plane2 在 app 内无写者」）◆：
   - **DTO 缓冲** = `0x1_17180180 + idx*0xE2B0`（5 槽 `idx=0..4`；literal 在 app `0x8BC308`）——这才是 0xE2B0 载荷本体；`0x37AF10` 冷路径只是把 `status+8`（= DTO 指针）`memcpy` 到 `PD_CTX[slot]+8`。
   - **PBLM 任务入口** `0x713580`（`iefw_pblm.c`；3 个任务 `0x715CC0/40/C0` 收 RTOS DTQ 0x9B/0xDE/0x10F）驱动 PBLM 硬件（`0x10C3B50..`，寄存器窗 `0x17284000`）后，调 **`0x714820`** 把结果逐项写进 DTO；**`0x714820` 同时写 src8、flag/recval、face 几何/raw ROI、以及 plane0/plane1/plane2（两块都写）**。
   - 另有 **`0x713580`** 写 DTO 头字段 `+0xAE90..+0xAEA1`、**`0x714c50`** 写 `+0xA074` 等；**`0x8BC0D0`** 在发 job 前 `memset(DTO, 0, 0xE2B0)`。
   - 真正「外部」的只有两件事：RTOS DTQ 把 job 交给 app 的 3 个 PBLM 任务；PBLM **硬件** DMA 产出原始 SAD/统计（app 驱动读回并打包）。**载荷字节的打包在 app 内完成**。
2. **完整触发/完成链（◆ 静态，逐段对过 BL 目标）**：
   ```
   0x37B240(app) 组 0xDC 请求/sp+0x50 描述符 ──bl 0x849740──┐
   0x849740: 0x8BC310 分配 0x268 job；填 job；写外层表 0x16E658D8+idx*16={req,0x37AF10}
             job->idx=idx(0..4, 0x8A1010 mod 5)；job+0x198=&外层表项；job+0x1a0=thunk 0x849700
             ──bl 0x8BC390→0x901130（投递/入队）──┐
   0x8BC0D0: idx=job+0x194；slot_rec=0x16EA6710+idx*0x50；
             memset(DTO=0x17180180+idx*0xE2B0, 0, 0xE2B0)；组 0x260 job 结构；memset slot_rec；
             0x16CC3DC0={slot_rec,0x1D2D6F10}；0x16CC4050={0, job@0x16CC3DD0, DTO, cb@0x16CC3DC0}
             ──0x8A1140/0x8A1160→0x714670：拷 job 0x260，登记回调与 DTO，发 RTOS DTQ──┐
   app 3 个 iefw_pblm 任务 0x715CC0/40/C0 → 0x713580：跑 PBLM 硬件，调 0x714c50、0x714820 写 DTO；
             ──完成回调：0x1D2D6F10(slot_rec,&status)=app 0x8A0F10──┐
   0x8A0F10: [status+8]=DTO；status[0]==0 时把 DTO 存全局；调 0x8CAC00(slot_rec+0x40,{0,status})
             → [slot_rec+0x48]=thunk 0x849700：读 [entry+8]=0x37AF10、x1=[status+8]=DTO → br 0x37AF10
   0x37AF10: 冷路径 memcpy(PD_CTX[slot]+8, DTO, 0xE2B0) → 0x379AE0 四阶段重建 → 回调 A/B→0x37DC50 快照
             → 公共尾 memcpy(PD_CTX+0xC718, DTO+0xC710, 0x186C)（注意：冷路径在回调之后也会再拷一次）
   ```
   ——即 u73/u84 的「外部完成方 = app 内 3 个 iefw_pblm 任务」方向正确；本轮补上的是**真正写载荷字节的是 0x713580/0x714820/0x714c50，DTO 是 0x17180180 而不是「外部未解包件」**。
3. **flag/recval 不是 PBLM 的逐帧结果，而是 8 槽平面描述符表 `0x16E5B2A8 + idx*0x2C0`（`0x836AE0(idx)`）的字段，由捕获主函数 `0x89C0E0` 在 `uVar58==0 && ctx[0x30]==1` 时从 `0x7F26F0`(layerA) 输出拷入** ◆ 链路 + ◇ 索引同一性：
   - `idx = P+0x70 = cam+0xCC4`（60p live=4、30p live=0，引 h3_shadow/primg）；`P+0x6C = cam+0xCC0`。
   - 描述符 `+0x16C..+0x17B` 四字段的真值（`0x89B560`→`0x7F26F0`→`0x89C0E0`，◆ 逐指令）：
     | 载荷字段 | 表偏移 | 来源函数 | 真值 |
     |---|---|---|---|
     | `flag0` `DTO+0xADE0` | `desc+0x16C` | `0x37BD20()` | **1（常量）** |
     | `recval0` `DTO+0xADE4` | `desc+0x170` | `0x37BD40()` | **`cam+0x2F4F` bit2==0 ? `desc[S+0xA0][+4]` : 0** |
     | `flag1` `DTO+0xADE8` | `desc+0x174` | `0x37BD30()` | **1（常量）** |
     | `recval1` `DTO+0xADEC` | `desc+0x178` | `0x37BD70()` | **`desc[S+0xA0][+8]` = 2（常量）** |
     （`0x37BD40` 的反转是本轮关键复核：`0x37BD50 tbz w0,#2,0x37bd5c` → **bit2=0 才**走 `0x389F70(0)`；bit2=1 直接 `return 0`。）
   - 因此 **60p `recval0=0` 不是「PBLM 产了零记录」**，而是：`cam+0x2F4F bit2==1` 或 `S+A0==0`（`desc[0][+4]=0`；`S+A0` 由 `0x3898E0` 写、re-arm `0x387C70` 清 0）二者之一。**30p `recval0≠0` ⟺ 当时 `bit2==0` 且 `S+A0∈{1..9}`**。
   - **对 v95pd4 的可证伪预言（◆ 机制 + ◇ 索引同一）**：60p 应读到 `flag1=1`、`recval1=2`、`head1=2`；30p 应读到 `flag1=1`、`recval1=2`、`head1=2`、`recval0∈{1..8}`（若 S+A0=1 则 =4）。若 v95pd4 读出 `flag1=0` 或 `recval1≠2`，则说明 `0x89C0E0` 写表与 `0x37B240` 读表不是同一 entry（见 §6.2 B 项）。
4. **plane2/plane0/plane1 同由 `0x714820` 写、且两块都写**（◆ 逐指令）：对每个 face `f=0,1`，若 `DTO[0xADE0+8f] != 0`（正常恒 1），按 PBLM 结果数组 `puVar18+0x21800+f*0x140A0`（每项 0x18 B，`count=[puVar18+0x49940+8f]`，`W=[+4]`、`H=[+6]`，`count==W*H` 在 `0x713b58–0x713b6c` 校验、上限 `0xD5C=3420`）逐项写：
   - `plane1`（`DTO+0x1ACC+2*idx`）= `w16 = ([x1]*[x4+0x14])/[x1+2]`（分母 0 则 `0xFFFF`）；
   - `plane0`（`DTO+0x14+2*idx`）= `[x1+4]`（有效）或 `0x7FFF`（无效）；
   - `plane2`（`DTO+0x3584+2*idx`）= **默认 0**；仅在 `0x714bc8` / `0x714c28` 两个分支写 `1`；
   - 下标 `idx = 45*row_p + col_p`，`row_p=(76-H_raw)/2 + i/W_raw`、`col_p=(45-W_raw)/2 + i%W_raw`（`W_raw=[x5+4]`、`H_raw=[x5+6]`）；face1 整体 +0x5038 B（`2*0x281C`）。
   - **与消费端完全同构**（◆ 公式）：当 `W_raw=41, H_raw=76`（live `W/H=41×19` 与之自洽）时 `idx = 45*(i/41)+2+i%41`，令 `i=41*(4*row+b)+col` 即 `idx = 180*row + 45*b + col + 2` = 消费端 stage C 的 `180*row+col+2+45*b`。**180=4×45；45 不是 45 个相位，而是每个 phase 带的宽度（41 有效列+左右各 2 列偏置）；4 个 phase 是同一 camera row 内 4 个连续的 45 列带**；`+2=(45-41)/2` 是列偏置。8-wide = face0 4 phase + face1 4 phase；h1v1 7-wide 就是 7 个带（8 个槽中 1 个空），并不存在「消费端 4+4 与 8-wide 打包不符」的布局错位（除非 W_raw≠41 或 H_raw≠76，见 §2.1）。
5. **为什么 60p 位表可能空/稀：不是没人写，而是 plane2 的置 1 条件几乎不成立**（◇ 强；待 v95pd4 直证）：
   - `plane2` 置 1 的路径 A（`0x714bc4/0x714bc8`）要求 `x4[0x26]!=0`；`x4` 是 `0x37B240` 写进描述符的 0x28 B face 记录（描述符 `+0x54`/`+0x7C`，即 ring `+0x48`/`+0x70` 位置；`0x37B240` 拷入 ring 后逐字段覆写），其 `+0x26` 在 `0x37B240` 里**没有写**（保留 ring 拷贝值；ring 该字节无写者，BSS 初值 0）→ 路径 A 基本死。
   - 路径 B（`0x714be0→0x714c24/0x714c28`）要求 `x4[0x24]!=0`（`0x37B240` 硬写 1，两块都有）+ `([x1+8]-0xe)&0xffff>4`，之后还要过 `[x1]`、`[x1+2]`、`[x1+0xc]`、`[x1+0x10]`、`w16` 与 `x4` 阈值的比较；不满足就落回 `plane0=0x7FFF`、`plane2=0`。`x4` 的阈值全部来自 **EEP `W+0x5C48..0x5C5E`**（`0x0F870000` 即 EEP RAM 镜像；V12/V13 静态值见 §4.2）。
   - 即：**plane2 空/稀首先应归因到「PBLM 元素值 vs EEP 阈值/门」或「元素数组本身全不满足」**，而不是 writer 缺失。v95pd4 的 `ph2ph_*`/`ph2row_*`/`bitrow_*` 能把 A（plane2 空/稀）与 B（plane2 有值而位表空/稀）一枪分开。
6. **ROI/W/H/行数**（◇，v95pd4 直证）：令 `W_raw=[x5+4]`、`H_raw=[x5+6]`；`[x3+8]=W_raw`、`[x3+0xa]=H_raw`、`[x3+0xc]=(45-W_raw)/2`、`[x3+0xe]=(76-H_raw)/2`；`0x379AE0` 再算 `col0=max(col_raw-2,0)`、`row0=row_raw>>2`、`W=min(W_raw,41)`、`H=(H_raw<0x4D)?H_raw>>2:19`。故：
   - `H_raw=76` → `H=19,row0=0`（60p live `W/H=41×19` 自洽）；`H_raw=52` → `H=13,row0=3`（41×13 会落在 row 3..15，与 v95pd4/zone 行带 3..12 仍相交）；
   - 若 `W_raw=41` → `col0=0`、`ph2ph_*` 的非零只在 45 列中的 2..42；若 `W_raw=45` → `col0=0` 但 producer 写满 0..44，消费端只读 +2..+42（会丢左右各 2 列）→ v95pd4 的 `ph2ph` 边列（0,1,43,44）是否非零即可判别 W 原始值。
7. **30p vs 60p 差异链（◆ 机制 + ◇ 归因）**：两块 flags 恒 1、recval1 恒 2，所以「60p 只有 block0 有数据/flag1=0」的旧猜想不成立；真正模式相关的输入是：`cam+0xCC4`（表索引，60p=4/30p=0）、`cam+0x2F4F` bit2、`S+A0`、以及 PBLM 几何/元素值（8-wide h1v3 vs 7-wide h1v1、T0/A0 S9 折中）。`recval0` 只把 60p 推到 desc0（主评 block0、`|s16|` 门阈 50、`w27=0` 放宽一个门）而 30p 走 desc1（主评 block1、head=2 → 阈 150、`w27=1`）——**是放大器/镜像，不是位表空的唯一原因**（趟 1 本来就 OR 两块）。
8. **根因排序（当前静态证据）**：① **plane2 置 1 条件几乎不成立 / PBLM 元素+EEP 阈值不匹配**（◇ 强，待 v95pd4 `ph2ph/ph2row`）；② **plane0/1 也稀疏或 s16 空**（plane0=0x7FFF 时 stage B 跳过 → s16/base 空；v95pd4 未扫 plane0，需下一包/服务模式补）；③ **W_raw/H_raw 与 41×19/45/76 的偏差**（例如 H=52 只填 13 行，或 W=45 丢边列；v95pd4 ROI/ph2 可判）；④ **block 选择/`recval0` 语义**（降级为放大器，非充分；因为两块的 plane2 都应被写）；⑤ 阈值/口径（最弱）。
9. **下一步（配 v95pd4）**：先跑 60p + 30p 两组 v95pd4；读 `flag1/recval1/head1`、`roi0_raw/h0`、`ph2ph_0..7`/`ph2row_0..18`/`bitrow_0..18`；再补只读点：`cam+0xCC4`、`cam+0x2F4F`、`S+A0`、`P+0x70`、表项 `0x16E5B2A8+idx*0x2C0`（+0x16C..+0x18F）、EEP `0x5C48..0x5C5F`；若 plane2 确为空，下一包在 `0x714ab8/0x714bc8/0x714c28` 采分支计数 + 元素 `[x1]` 样本（0x18 B），或在 `0x713b54` 采 `W/H/count`。
10. **历史更正**：见 §7（plane2 写者、`0x37AF10` 外部源、`recval` 语义、`flag` 语义、45 相、DTO 与 PD_CTX 的 block1 覆盖、`0x37BD40` 极性等）。

---

## 1. 对象与写入链（◆，逐指令）

### 1.1 本轮新定位的对象/缓冲

| 对象 | VA / file | 说明 |
|---|---|---|
| **DTO（0xE2B0 载荷本体）** | VA `0x1_17180180`；literal app `0x8BC308` | `0x17180180 + idx*0xE2B0`，`idx=0..4`；`0x37AF10` 冷路径 `memcpy(PD_CTX[slot]+8, DTO, 0xE2B0)` 的源 |
| DTO 槽数/索引 | `0x8A1010`（app） | `return (++counter at 0x1_16EA66A4) % 5`；`0x849740@0x849958` 取 idx；`0x8BC0D0@0x8bc0e0` `cmp idx,#4` 门 |
| 外层表 | `0x1_16E658D8`；literal app `0x8499D8` | 16 B/项：`{req 记录(=0x37B240 的 sp+0x110), 0x37AF10}`；`0x849740@0x849958–0x84997C` 写 |
| job 对象 | `0x8BC310` 分配 0x268 B（池 `0x1_0FA648D0`，literal `0x8BC360`） | 0x849740 填；`job+0x194=idx`、`+0x198=&外层表项`、`+0x1a0=thunk 0x849700`、`+0x1b0=0x1D27F720`、`+0x1b8=池` |
| job 0x260 结构（PBLM 用） | 运行期 `0x1_16CC3DD0`；`0x714670@0x7146A8` 拷入 | 由 `0x8BC0D0` 在栈上 `sp+0x50` 组好（0x260 B） |
| jobctx | `0x1_16CC4050`；`0x714670@0x7146D4–0x7146DC` 写 | `{+0=0, +8=job@0x16CC3DD0, +0x10=DTO, +0x18=cb@0x16CC3DC0}` |
| cb 结构 | `0x1_16CC3DC0`；`0x8A1140` 写 | `{slot_rec=0x16EA6710+idx*0x50, 0x1D2D6F10}`（`0x1D2D6F10`=app `0x8A0F10`，literal app `0x8A1158`） |
| 3 个 PBLM 任务 | app `0x715CC0/40/C0`（TID 302/382/436，引 u84） | 收 RTOS DTQ 0x9B/0xDE/0x10F；调 `0x713580`（`0x715D28/DA8/E28` 三处 BL） |
| 完成回调入口 | app `0x8A0F10` | `0x713580` 尾 `ldp x0,x2,[x20]; blr x2`（`0x713B94–0x713B98`、`0x713BF8–0x713BFC`、`0x71379C–0x7137A0`） |
| 通用回调跳板 | app `0x8CAC00` | `if x0 && [x0+8]: x0=[x0]; blr [x0+8]`（`0x8CAC04–0x8CAC14`） |
| thunk | app `0x849700`（VA `0x1_1D27F700`；literal `0x8499E0`） | `ldr x2,[x0,#8]; ldr x1,[x1,#8]; ldr x0,[x0]; br x2` |
| 入口 `0x37AF10` | app `0x37AF10` | 冷：整块 `memcpy`→`0x379AE0`→回调→公共尾；热：`status+0x100`→回调→公共尾 |

### 1.2 写入链逐步（file 偏移 + 指令）

1. **请求侧（`0x37B240`）**：
   - 取 `0x15C21EF8+idx*0xDC` 请求记录（`0x37B650`：`idx=(旧 idx+1)%7`，`0x37B650@0x37B658–0x37B688`；`0x37B6A0` 注册 7 项回调表 `0x15C21E88+idx*16={data,cb}`、`ready=1`）。
   - 描述符 `sp+0x50`：`+8 = w21 = ring+0xCC`（`0x37B2D8` `ldp w26,w21,[x0,#0xc8]`）；`+0xC = w25 = (ring+0xD0==0 && ring+0xC!=0) ? 0x340A70(w21, w1) : w21`（`0x37B2E0–0x37B2F4`；`0x340A70` 实现为 `(w0−w1)&7`，`w1` 取自调用点上下文未完全定（○；可能是 ready/序号），w25 只影响 job+0x90.. 等第二描述符字段、不影响 flags/recval）；`+0x14..+0xBB = ring+8..+0xAF`（`0x37B32C–0x37B334` 拷贝后再局部覆盖，如 `sp+0x64=[0x15C87070]`，`0x37B340–0x37B35C`）；`+0xC0=x23`、`+0xC8=0x37AF10`（`0x37B58C–0x37B594`）。
   - **face 记录 x4**：`0x37B240` 把 W/EEP 阈值写进 `sp+0xA4..0xCB`（face0）和 `sp+0xCC..0xF3`（face1），它们最后落在 `ring/请求` 的 `+0x48/+0x70`，最终成为 `0x714820` 的 `x4`（见 §4.2）。
2. **提交（`0x849740`）**：
   - `0x849740` 先查 `W+0x18808 & 0xf == 1` 早退（`0x849740–0x849758`）；`0x956890`、`0x8BC370`（忙标记 `0x8BC370 → [0x8BC388]`）。
   - `0x8BC310` 分配 job（`0x849848`）；填 job：`+0x194=idx`、`+0x198=&外层表项`、`+0x1a0=0x849700`、`+0x1b0=0x1D27F720`（`0x84995C–0x849998`）；写外层表（`0x849958–0x84997C`：`x1=0x16E658D8+idx*16`，`str [x19+0xc0]→[x1]`、`str [x19+0xc8]→[x1+8]`）。
   - **job 的 0x836AE0 来源**：`x21=0x836AE0(desc+8=w21)`、`x0=0x836AE0(desc+0xC=w25)`（`0x8497A4–0x8497CC`、`0x849860/0x849870`）；`memcpy(job+0x138, x21+0x134, 0x5c)`（`0x849938–0x849944`）；`memcpy(job+0x1c0, 请求, 0xa8)`（`0x849944–0x849954`）；`job+0x110..`/`+0x90..` 来自 `x21/x0` 的 0x210..0x28F/0x294（`0x8498A0–0x849930`）。
   - `0x8499A0 bl 0x8BC390` → `0x901130` 入队。
3. **发 job（`0x8BC0D0`）**：
   - `idx=job+0x194`；`0x8A11A0(idx)` 得 `slot_rec=0x16EA6710+idx*0x50`（`0x8BC144–0x8BC14C`）。
   - **`memset(DTO=0x17180180+idx*0xE2B0, 0, 0xE2B0)`**（`0x8BC158–0x8BC178`；`x25=[0x8BC308]=0x17180180`，`x23=idx*0xE2B0`）；同时清 `slot_rec` 0x50 B（`0x8BC164–0x8BC174`）。
   - 组 job 0x260：`sp+0x50` 清 0；拷贝 `job+0x10..0x2F→+0x8..`、`+0x90..→+0x88..`、`+0x118..→+0x110..`、`+0x110→+0x108`、`+0x138..+0x193→+0x130..+0x18B`、`+0x1c0..+0x267→+0x1a0..+0x247`（`0x8BC19C–0x8BC244`）。
   - 填 `slot_rec`：`+0=job+4`、`+8=xVar3(0x1D336410)`、`+0x40=job+0x198`、`+0x48=job+0x1a0`（`0x8BC250–0x8BC270`）；`0x8A1140(slot_rec,&cb={slot_rec,0x1D2D6F10})`（`0x8BC274–0x8BC278`）；`0x8A1160(&job0x260, DTO, &cb)` → `0x714670`（`0x8BC27C–0x8BC288`）。
   - `0x714670`：拷 job 0x260→`0x16CC3DD0`；写 `0x16CC3DC0={slot_rec,cb}`；写 jobctx `0x16CC4050`；按 `req[0]` 选 DTQ 0x9B/0xDE/0x10F 发 RTOS（`0x714670@0x714690–0x7147F8`）。
4. **PBLM 任务（`0x713580`）**：
   - 入口 `ldr x0,[x0,#0x10]`（jobctx）；`ldp x28,x19,[x0,#8]` → `x28=job`、`x19=DTO`；`ldr x20,[x0,#0x18]` → cb 结构（`0x713580–0x713590`）。
   - 跑 PBLM 两趟（`0x10C3B50..`，结果计数 `0x10C4070` 写 `0x16CC3C18`，校验 `count==W*H`，`0x713B50–0x713B6C`；错误码 5/2/3/6 见 u89）；调 `0x714C50(job, 工作缓冲, 0x16CC3C80, DTO, cb)`（`0x713ACC–0x713ADC`）写 `DTO+0xA074` 等；成功/失败分别走 `0x714820`/`0x714810`（`0x714430–0x714474`）。
   - 写 DTO 头：`0x713E98–0x713EC0` 写 `DTO+0xAE90/94/98/9C/A0`（`[job+0x1c/0x20/0x1c2]`、`[sp+0x90/94]`）；`0x714404–0x71442C` 写 `DTO+0xAE92/96/9A/9E/A1`（`[job+0x5c/0x60/1de]`、`[sp+0x78/0x88]`）。
   - 尾：`ldp x0,x2,[x20]; blr x2` → `0x8A0F10(slot_rec,&status)`，status 在 `sp+0xa0`：`+0=错误码(0=成功)`、`+8=DTO`（`0x713B8C–0x713B98`）。
5. **完成回调（`0x8A0F10`）**：
   - `ldr w2,[x1,#4]; cbz`（status+4≠0 丢弃）；`x19=status`；`status[0]==0` 时 `x22=[status+8]=DTO` 写入全局 `0x16EA66F0`/`0x16EA66EC`（`0x8A0F10@0x8A0F34–0x8A0F78`）。
   - 调 `0x8CAC00(slot_rec+0x40, {0, status})`（`0x8A0F80–0x8A0F90`）：`[slot_rec+0x40]=外层表项`、`[slot_rec+0x48]=0x849700`；`0x8CAC00` 取 `x2=[slot_rec+0x48]`、`x0=[slot_rec+0x40]`；thunk `0x849700` 取 `x2=[entry+8]=0x37AF10`、`x1=[x1+8]=status`、`x0=[entry]=请求记录` → `br 0x37AF10`。
   - 之后 `0x8CAC60(slot_rec+8,1,1)`（`0x8A0F94–0x8A0FA0`）。
6. **`0x37AF10`（app）**：
   - 冷：`memcpy(PD_CTX+slot*0xE2B8+8, [status+8]=DTO, 0xE2B0)`（`0x37AFFC–0x37B014`）→ `0x379AE0(req+0xB2, req+0xBC, PD_CTXslot+8)`（`0x37B018–0x37B02C`）→ QH/bit2 检查（`0x37B030–0x37B0A0`）→ s16 delta（`0x37B0A4–0x37B18C`）→ status=1（`0x37B1CC–0x37B1D4`）→ 公共尾。
   - 热：`PD_CTX[slot][0]=status+0x100`（`0x37AF68–0x37AF6C`）→ 公共尾（不调 `0x379AE0`、不快照）。
   - 公共尾：回调 A/B（`0x37AF90–0x37AFB4`）→ **`memcpy(PD_CTX+slot*0xE2B8+0xC718, DTO+0xC710, 0x186C)`**（`0x37AFB8–0x37AFDC`）。**冷路径在回调（含 `0x37DC50` 快照）之后也会执行该拷贝**：因此 `PD_CTX[slot]+0xC718..` 在 `0x37AF10` 返回后是 DTO 的 `+0xC710..` 区（当前追踪未见 `0x714820/0x713580` 写该区，◇ 为零），而重建后的 block1（头/ROI/s16/u32/位表）只保存在回调时 `0x37DC50` 拷进 `P+0xB0+0x186C` 的快照里。
     - 对探针的含义：`v95pd4` 在 `0x37DC50` 入口扫 `slot+0xD96C`（block1 位表）发生在公共尾覆盖**之前**，读到的才是重建结果 ✓；服务模式事后读 `PD_CTX+0xC718..` 的 block1 字段可能已被覆盖（○/◇），要用 `P+0xB0` 或探针洞内值。
   - 注意：`0x37AF10` 的 `memcpy` 源是 `status+8`，而 `0x8A0F10` 给 `0x37AF10` 的 `x1` 是 thunk 换过的 `status`（`[status]=0`、`[status+8]=DTO`），**不是 DTO 本身**；所以 `0x37AF10` 里 `[x19+8]`=DTO，`[x19]`=冷/热状态。

### 1.3 「谁写 payload」一句话表（◆）

| 载荷字段（payload 相对偏移） | 写入者（component=app / file 地址） | 来源/指令 |
|---|---|---|
| `+0x000` src8（u32） | **`0x714820@0x714850–0x714854`** | `u32[job+0x1a0]`（= `0x37B240` 写入的 `[0x15C87070]`，见 `0x37B340–0x37B35C` → `0x849944` → `0x8BC0D0`） |
| `+0x004` recval0（face0 记录）+`+0x008`=45、`+0x00A`=76、`+0x00C..+0x012` raw ROI | **`0x714820@0x7148B4–0x7149EC`** | `[x3]=[job+0x16C]`（=recval0）；`[x3+4]=0x2D`；`[x3+6]=0x4C`；`[x3+8]=W`；`[x3+0xA]=H`；`[x3+0xC]=(45-W)/2`；`[x3+0xE]=(76-H)/2`；`x3=DTO+4`（face1 → `x3+0x5038`，`+0x503C=recval1`） |
| `+0x014/+0x1ACC/+0x3584` block0 plane0/1/2 | **`0x714820`** `0x714A98`（plane1）/`0x714AB8,0x714B7C,0x714BB8,0x714BC4,0x714C2C`（plane0）/`0x714AA0,0x714BC8,0x714C28`（plane2） | PBLM 结果数组 `puVar18+0x21800`（face0）/`+0x358A0`（face1, `+0x140A0`） |
| `+0x504C/+0x6B04/+0x85BC` block1 plane0/1/2 | **`0x714820`**（同一循环 `f=1`） | 同上 + `0x5038` 跨距 |
| `+0xADE0` flag0/`+0xADE4` recval0 | **`0x714820@0x714864–0x714868`** | `u64[job+0x168]` = `desc_0x16E5B2A8[idx] +0x16C` |
| `+0xADE8` flag1/`+0xADEC` recval1 | **`0x714820@0x71486C–0x714870`** | `u64[job+0x170]` = `desc+0x174` |
| `+0xAE00..+0xAE9F` 头字段 | **`0x714820@0x714858–0x714958`** + **`0x713580@0x713E98–0x713EC0`、`0x714404–0x71442C`** | job 字段；`+0xAE90..+0xAEA1` 见 §1.2-4；`+0xAE38`=`job+0x178`；`+0xAE0C..+0xAE28` 来自 `job+0x14C`；`+0xAE4C..+0xAE78` 来自 `job+0x110..0x12C`、`0x248..0x258` |
| `+0xA074`（stage C 收尾读） | **`0x714C50@0x714D10–0x714D14`** | `strb wzr,[DTO+0xA074]`（写 0；后续可能改写，○） |
| `+0xC710` block1 派生区（后被 `0x37AF10` 公共尾拷到 `PD_CTX+0xC718`） | 当前未见 `0x714820/0x713580` 写（◇ 应为 0）；`0x37AF10@0x37AFB8–0x37AFDC` 原样拷 | 若未来发现生产者写该区，会直接影响 `PD_CTX` block1 快照后的值（待核 ○） |
| 整块清零 | **`0x8BC0D0@0x8BC158–0x8BC178`** | `memset(DTO+idx*0xE2B0,0,0xE2B0)` |

> 结论：**0x37AF10 只做 copy/转换**；`0x379AE0` 只读 payload 并写 PD_CTX 的派生区（block0 `+0xAEAC`、block1 `+0xC718`）；真正的 payload 字节写入者是 **`0x714820`（主力）+ `0x713580`/`0x714c50`（头部/辅助）+ `0x8BC0D0`（清零/准备）**，全部在 app（`compress_pr_app.bin`）。

---

## 2. `0x714820` 逐段（◆ 逐指令）

入口：`0x714820(x0=job, x1=puVar18+0x21800, x2=DTO)`（调用点 `0x714440–0x714444`）。
- `x19=job`、`x20=DTO`、`x21=puVar18+0x21800`（`0x71482C–0x714848`）。
- 常量：`w24=0x2D(45)`、`w25=0x4C(76)`、`w23=0x7FFF`、`x28=0x5038`（`0x714834–0x71483C`、`0x7148C8`）。
- **src8**：`ldr w0,[x19,#0x1a0]; str w0,[x2]`（`0x714850–0x714854`）。
- **头**：`x0=DTO+0xAC00`；`[+0x1E0]=job+0x168`、`[+0x1E8]=job+0x170`（→ `DTO+0xADE0/+0xADE8`，`0x714864–0x714870`）；`[+0x2E38]=job+0x178`（→ `DTO+0xAE38`，`0x7148D0–0x7148D4`）；`memcpy(DTO+0xAE0C, job+0x14C, 0x1C)`（`0x7148A0–0x7148A4`）；`DTO+0xAE4C..0xAE78` 来自 `job+0x110..0x12C`、`0x248..0x258`（`0x7148D8–0x714954`）。
- 初始化：`x3=DTO+4`、`x8=DTO+0xADE0`、`x5=puVar18+0x49940`（= `x21+0x28140`）、`x10=0`（face 计数）、`w30=0x2D`、`w18=0x4C`（`0x7148AC–0x7148CC`）。
- **face 循环**（`0x714960–0x714B9C`；`x8+=8`、`x3+=0x5038`、`x4+=0x28`、`x5+=8`，`x10=0→1`）：
  - `ldrb w0,[x8]`：`cbnz` → 进入 `0x71499C`；否则跳下一 face（`0x714958–0x714998`）。
  - `x4 = job+0x1E0+0x28*f`（face 记录，见 §4.2）；`x5 = puVar18+0x49940+8*f`（`{count,W,H}`）。
  - 读 `[x5]`（count）、`[x5+4]`（W_raw）、`[x5+6]`（H_raw）；`count>0xD5C` → 错误码 3（`0x71499C–0x7149AC`，`0x714BD8`）。
  - 写 `x3`（= `DTO+4+0x5038*f`）：`[x3]=recval(f)`（`[job+0x16C+8f]`）、`[x3+4]=45`、`[x3+6]=76`、`[x3+8]=W_raw`、`[x3+0xA]=H_raw`、`[x3+0xC]=(45-W_raw)/2`、`[x3+0xE]=(76-H_raw)/2`（`0x7149B0–0x7149EC`）。
  - 读 `x4` 字段：`w11=[x4+0x25]`、`w13=[x4+0]`、`w14=[x4+4]`、`w27=[x4+8]`、`[sp+0x70]=[x4+0xC]`、`[sp+0x68]=[x4+0x10]`、`w26=[x4+0x14]`、`[sp+0x74]=[x4+0x18]`、`[sp+0x60]=[x4+0x1C]`、`[sp+0x64]=[x4+0x20]`、`[sp+0x78]=[x4+0x24]`、`[sp+0x6C]=[x4+0x26]`（`0x7149F0–0x714A30`）。
  - **元素循环** `i=0..count-1`（`0x714A34–0x714C48`；`x1` = 元素指针 = `puVar18+0x21800 + f*0x140A0 + i*0x18`；`x1+=0x18`）：
    - `idx = 45*( (76-H_raw)/2 + i/W_raw ) + (45-W_raw)/2 + i%W_raw`（`0x714A58–0x714A6C`；`w0` 在 `0x7149CC–0x7149D4` 留成 `(76-H_raw)/2`）；
    - `w15=[x1+4]`，`w16 = ([x1]*w26)/[x1+2]`（分母 0→`0xFFFF`）（`0x714A70–0x714A8C`）；
    - **`plane1[idx]=w16`**（`0x714A90–0x714A98`：`x0=DTO+2*(f*0x281C+idx)`，`strh w16,[x0,#0x1ACC]`）；
    - **`plane2[idx]=0`**（`0x714A9C–0x714AA0`：`x7=x0+0x2000`，`strh wzr,[x7,#0x1584]`）；
    - `if (w11!=0)` → `plane0[idx]=w15` 并 continue（`0x714AA4→0x714B88`）；
    - 否则按 `[x1+8]`、`[x1+0x12]`、`[x1+4]`、`[x1+6]`、`[x1+0xE]`、`[x1+0xA]`、`[x1+0xC]`、`[x1+0x10]`、`[x1+0]`、`[x1+2]` 与 `x4` 阈值/`w16` 比较（`0x714AA8–0x714C44`）：
      - 不满足 → `plane0[idx]=0x7FFF`（`0x714AB8/0x714BB8`）；
      - 满足 → `plane0[idx]=w15`（`0x714B7C`）；
      - **`plane2[idx]=1`** 仅在 `0x714BC4→0x714BC8`（条件：`[sp+0x6C]!=0` 且 `[sp+0x70] <= [x1+6]`）与 `0x714C24→0x714C28`（条件：`x4[0x24]!=0 && (([x1+8]-0xE)&0xFFFF)>4` 且后段比较落到 else；否则 `0x714C2C` 写 `plane0=0x7FFF`）。两处置 1 的同时 `plane0` 写 `0x7FFF`。
  - 循环结束后回到 `0x714960`；face1 完成后返回。

### 2.1 几何/下标自洽核对（◆）

- 消费端 stage C：`addr = slot+0x358C + 2*(180*row + col + 2 + 45*b)`，`b=0..3`（u199 §4.1，逐指令复核过）。
- 生产端：`plane2` 地址 = `DTO+0x3584 + 2*idx + f*0x5038`，`idx=45*row_p+col_p`。
- 当 `H_raw=76`（→ `row_base=0`）、`W_raw=41`（→ `col_base=2`）时：`idx = 45*(i/41) + 2 + i%41`。令 `i=41*(4*row+b)+col`（`row=0..18,b=0..3,col=0..40`）→ `idx = 45*(4*row+b)+2+col = 180*row+45*b+col+2`，与消费端逐项相等。**故 layout 一致**。
- 边界值：
  - `W_raw=45`：`col_base=0`，生产端写 0..44；消费端 `col0=max(0-2,0)=0`、`W=41`，只读 band 偏移 2..42 → 左右各丢 2 列。
  - `H_raw=52`（4×13）：`row_base=12`、`H=13`、`row0=12>>2=3` → 写 camera row 3..15；消费端 ROI 若用同一公式即 (col0=0,row0=3,W,H=13)，与 zone 行带 3..12 仍重叠，但只覆盖 13 行。
  - `count` 上限 `0xD5C=3420=45×76` 与 `W≤45,H≤76` 完全吻合（`0x71499C`、`0x713B58`）。

### 2.2 对 60p 的推论（◇/○）

- 若 `W/H` 实为 41×19，则 `count` 只能是 41×76=3116（或若 W_raw=45 则 3420），`ph2ph_*` 应显示 cols 2..42 非零（W_raw=41）或 0..44（W_raw=45）。
- 若 `W_raw=41,H_raw=76`，则 **19 行全部由循环覆盖**；`plane2` 的稀疏度只由 §2 的置 1 条件决定，不存在「只写了 13 行」的构造性原因（除非 H_raw≠76）。
- 消费端 `0x379AE0` stage1 的 `W=min(W_raw,41)`、`H=(H_raw<77)?H_raw>>2:19`、`col0=max(col_raw-2,0)`、`row0=row_raw>>2` 与生产端 `(45-W_raw)/2`、`(76-H_raw)/2` 成对设计；**如果 60p 的 W_raw/H_raw 与 41/76 不同，ROI 会直接反映在 v95pd4 的 `roi0_raw`/`h0` 上**（`roi0_raw` 读 `block0+4..+7`：byte1=col0, byte2=row0, byte3=W；`h0`=H）。

---

## 3. 消费链核对（与 u199 对齐，◆）

- `0x379B4C–0x379B5C`：`flag = payload[+0xADE0+8*iter]`；`flag!=0` 才 `block+0 = u32[flag+4]`（即 `recval`）；`flag==0` 不写 block 头/ROI，也不跑 stage B/C（`0x37A238`、`0x37A274–0x37A27C`）。
- `0x379B60–0x379BAC`：读 `payload+0xC` 的 4×u16 raw ROI → `col0/row0/W/H`（偏移见 §2.1）。
- stage B `0x37A3FC–0x37A9E0` 读 plane0/plane1（`0x37A538/0x37A540`）；stage C `0x37A25C–0x37A3E4` 读 plane2（`0x37A390`）重建 `u8[779]` 位表。
- `0x37DC50` 快照：`PD_CTX+0xAEAC` 0x30D8 → `P+0xB0`；`+0xDF86` 0x30B → `P+0x3188`；`+8` → `P+0xAC`；`+0xDF84` → `P+0xA8`。
- `S+A4 = (P+0xB0 != 0)`（WCA6=0；`0x38942C–0x38945C`）；`S+A4` 选 desc0/1 → `0x381D90` 2 趟；趟 1 一定 OR 两块（u199 §3.2）。
- 因此：**只要两个 face 的 flag=1，两个块的 plane/bit 表都会被写/重建**；60p desc0 只让趟 0 单评 block0、趟 1 合评 block1|block0。位表若空，两块都会空（除非某块 flag=0，见 §5.4 预言）。

---

## 4. flag/recval 的 provenance（本轮核心新发现，◆ 链路）

### 4.1 索引链（◆/◇）

```
0x37D5C0 建 P 对象:  P+0x6C = cam+0xCC0;  P+0x70 = cam+0xCC4   （0x37D5C0.c:131-132；◆ 源码/反编译）
0x37B240 读 0xDC 请求环: w21 = ring+0xCC = [P+0x70] = cam+0xCC4;
          描述符 sp+0x50: +8 = w21, +0xC = w25 = (ring+0xD0==0 && ring+0xC!=0)? 0x340A70(w21,w1): w21
0x849740:  x21 = 0x836AE0(w21); x0 = 0x836AE0(w25)   （◆；w25 只供 job+0x90.. 等第二描述符字段）
          flags/recval 只取 x21=0x836AE0(w21) 的 +0x16C/+0x174（与 w25 无关）
           memcpy(job+0x138, x21+0x134, 0x5C)        （0x849938–0x849944；◆）
0x8BC0D0:  memcpy(job0x260+0x130, job+0x138, 0x5C)  （0x8BC22C–0x8BC230；◆）
           ⇒ job0x260+0x168 = x21+0x16C；+0x170 = x21+0x174
0x714670:  job0x260 拷到 0x16CC3DD0（0x7146A8）
0x714820:  DTO+0xADE0 = u64[job+0x168] = u64[0x836AE0(w21)+0x16C]
           DTO+0xADE8 = u64[job+0x170] = u64[0x836AE0(w21)+0x174]   （0x714864–0x714870；◆）
0x836AE0:  return 0x1_16E5B2A8 + (idx&7)*0x2C0        （0x836AE0；literal 0x836B28 = 0x1_16E5B2A8）
```

- `0x37D5C0` 同时把 `P+0x70=cam+0xCC4` 作为 8 槽表索引；live：60p `cam+0xCC4=4`、30p `=0`（引 h3_shadow/primg，◆ 读数）。◇：该索引与 `0x89C0E0` 写表时用的 `[ctx+0x20][4]` 是同一套 0..7 索引（两处都喂 `0x836AE0`；`cam+0xCC4` 由 app 外/模式配置更新）。若不同，则 `0x37B240` 读到的 entry 可能是旧值/全 0 —— 但 60p 实测 `flag0=1` 说明该 entry 至少被 `0x89C0E0` 写过，或表初值非 0（待核 ○）。

### 4.2 表项 `+0x16C/+0x170/+0x174/+0x178` 的构造（◆ 逐指令）

`0x89C0E0`（capture main）在 `uVar58==0 && param_1[0x30]==1` 条件内（`0x89C0E0.c:1910–1924`）：
- `iVar30 = 0x836AE0(*(*(param_1+0x20)+4))`（`0x89C0E0@0x89D0C0–0x89D0C8`）
- `memcpy(iVar30+0xC, [sp+0x470]+0x1C0, 0x38)`；`iVar30+0x100..+0x118` 来自 `[sp+0x470]+0x1F8..+0x210`；**`memcpy(iVar30+0x134, sp+0x40C, 0x5C)`**（`0x89D110–0x89D114`）。`sp+0x40C` 是结构 `sp+0x358`（0x2D8 B，先由 `0x89B560` 填、`0x89B050` 修）内的 `+0xB4` 子块。
- `0x89B560`（`0x89C0E0@0x89C34C`）先建局部 0x5C 输入结构（`memset(sp+0x174,0,0x5C)` at `0x89B724–0x89B730`；以下写入均相对 sp+0x174）：
  - `+0x3C` ← `0x37BD20()`（`0x89B7D0–0x89B7D4`）
  - `+0x40` ← `0x37BD40()`（`0x89B7D8–0x89B7DC`）
  - `+0x44` ← `0x37BD30()`（`0x89B7E0–0x89B7E4`）
  - `+0x48` ← `0x37BD70()`（`0x89B7E8–0x89B7F0`）
  - 其余 `+4..+0x34` 来自 `0x978300`/`0x9782C0` 的 CE/传感器几何；`+0x4C..+0x58` 来自 capture 请求向量；然后 `bl 0x7F26F0(&sp+0x174, sp+0x358)`（`0x89B818`）。
- `0x7F26F0`（layerA）写 `param_2 = sp+0x358`（`0x7F26F0.c:241–253`，逐指令核对）：
  - `param_2+0xEC = param_1+0x3C` → `desc+0x16C`（**flag0**）
  - `param_2+0xF0 = param_1+0x40` → `desc+0x170`（**recval0**）
  - `param_2+0xF4 = param_1+0x44` → `desc+0x174`（**flag1**）
  - `param_2+0xF8 = param_1+0x48` → `desc+0x178`（**recval1**）
  - `param_2+0x10C = uVar9` 等；`param_2+0xB4/+0xD0` 子块来自 `param_1+4/+0x20`（0x1C B 各）——这些不在 `desc+0x16C..+0x17B`，但同属 0x5C 块。
- 四个 getter 的真值（◆ 逐指令）：
  - **`0x37BD20`: `mov w0,#1; ret`** ⇒ `flag0 ≡ 1`。
  - **`0x37BD30`: `mov w0,#1; ret`** ⇒ `flag1 ≡ 1`。
  - **`0x37BD40`**：`ldr x0,[0x37BD68]=cam(0x1_172BC3E0)`；`ldrb w0,[cam+0x2F4F]`；`tbz w0,#2,0x37BD5C`：
    - `bit2==1` → `mov w0,#0; ret` ⇒ **recval0 = 0**；
    - `bit2==0` → `mov w0,#0; b 0x389F70` ⇒ `0x389F70(0)` = **`desc[S+0xA0][+4]`**。
  - **`0x37BD70`**：`mov w0,#1; b 0x389F70` ⇒ `0x389F70(1)` = **`desc[S+0xA0][+8]` = 2**（描述符表 file `0x1500CF8` 10 项 `+8` 全为 2；◆ 逐字）。
- `0x389F70`（file `0x389F70`）：`idx=[S+0xA0]`；`w1=idx*5+w0`；`x0=desc table (0x1_1DF36CF8)`；返回 `u32[desc + (idx*5+w0)*4 + 4]`（literal `0x389F98=0x1_1DF36CF8`、`0x389FA0=S=0x1_15C893D8`）。故 `w0=0→desc[idx][+4]`，`w0=1→desc[idx][+8]`。
- desc 表 `0x1500CF8` 逐项（◆）：`[+0]=0..9`、`[+4]=(0,4,1,2,3,4,5,6,7,8)`、`[+8]=2`、`[+0xC]=(0,1,0,0,…)`、`[+0x10]=(1,0,1,1,…)`。

### 4.3 真值表与 60p `recval0=0`

| 量 | 表达式（◆） | 正常 60p 预测 | 30p（末拍 S+A4=1）要求 |
|---|---|---|---|
| flag0 | 1 | 1（live 已证） | 1 |
| recval0 | `bit2==0 ? desc[S+A0][+4] : 0` | 0（live 已证） | 非 0 ⇒ bit2=0 且 S+A0∈{1..9} |
| flag1 | 1 | **1（待 v95pd4 证）** | 1 |
| recval1 | `desc[S+A0][+8]=2` | **2（待 v95pd4 证）** | 2 |
| block1 head | flag1?1:保留；=recval1 | **2（待 v95pd4 证）** | 2 |

- **所以 60p `recval0=0` 的两个可能来源**：
  1. **`cam+0x2F4F` bit2 = 1**（QH/握手位；app 内只有 `0x37AF10` 清 bit2、`0x37B240`/`0x37AF10`/`0x37BD40` 读 bit2，**没有 app 写 1 者**，应由 app 外/RTOS 置位；读点 PA `0x4_172BF32F`）。bit2=1 时 `0x37AF10` 的 QH 分支也会活跃（`0x37B030–0x37B0A0`），且 `0x37B240@0x37B358` 读到 bit2=1 会把 `[0x15C87070]` 写进 `[0x15C87074]`（`0x37B5B8–0x37B5C0`）。
  2. **`S+A0 = 0`**（`desc[0][+4]=0`）。`S+A0` 由 `0x3898E0` 在 route-A 活跃期写；`0x387C70` re-arm 会把 `S+A0..A7=0`（re-arm 60p≈209–213/10s，30p≈212，引 u196）。60p 13:37 轮 `state0=96.5%`、末拍 main，S+A0 末值未被采集（○）；若 60p 常在 re-arm 后、S+A0 尚未推起时建 descriptor，则 recval0=0。
  3. （○）表项陈旧/帧相位：`0x89C0E0` 只在 `uVar58==0 && ctx[0x30]==1` 时写表；若 60p 这段时间没重写，读到旧 entry（旧 bit2/S+A0 下的值）。
- **对 60p 的连带影响**：
  - `0x37BD40` 的结果还被 `0x37B240@0x37B438` 读（`[x22+0x170]=recval0`）来决定 face0 记录 `x4[8]`：`recval0!=0 ? u8[EEP+0x5C4E] : 0`。60p recval0=0 → `w27=0` → `0x714AD8` 的 `w27 > [x1+0x12]` 门**永不失败**（放宽一个门）；30p recval0≠0 → `w27=1`（EEP+0x5C4E=1）→ 该门需 `[x1+0x12]≥1`。**即 recval0=0 不是让 plane2 更稀的直接原因；反而放宽了 face0 的一个门**。
  - `0x37B240@0x37B4C8` 用 `[x22+0x178]=recval1=2` 决定 face1 `x4[8]=1`（`0x37B4C8–0x37B4DC`），与 30p 相同。
  - `S+A4 = (P+0xB0 != 0)`（WCA6=0）→ 60p 0 → desc0（主块 block0，`|s16|` 阈值 `50*(0+1)=50`）；30p 1 → desc1（主块 block1，head=2 → `50*(2+1)=150`）。60p 的阈值反而**更低**。
  - stage A 用 `recval0/recval1` 低字节+1 作除数（`0x379CE0–0x379CF0`）：60p block0 除 1、block1 除 3（recval1=2）；30p block1 除 3。这会影响 s16/中间图归一化（○ 影响量）。
  - `out+0x74 = (P+0x8E*S+0xBC)*(recval+1)`（`0x382234–0x382258`）：60p block0 head=0 → 因子 1；30p block1 head=2 → 因子 3（◇ 语义）。

### 4.4 EEP 阈值（`W = 0x1_0F870000` = EEP RAM 镜像；V12/V13 静态值，◇ V27 同值）

`0x37B240@0x37B428–0x37B580` 用 EEP 构造 face 记录 `x4`（描述符 `+0x54/+0x7C` = ring `+0x48/+0x70` 位置，由 `0x37B240` 覆写）；`0x714820@0x7149F0–0x714A30` 读出使用。V12/V13 EEP 在以下相关偏移逐字节相同（◇ V27 运行期同值）：

| EEP 偏移 | u8 值 | 去向（`x4` 偏移） | 用途（`0x714820` 条件） |
|---|---:|---|---|
| `0x5C48`/`0x5C4A` | u16 981/981 | `0x37B380`/`0x37B3DC` | 与 `ring+0xB4`（s16）比较；本轮未深挖 |
| `0x5C4E` | 1 | `x4+0x08`（仅当 `recval0!=0`） | `w27`；`w27 > [x1+0x12]` → invalid |
| `0x5C4F` | 1 | `x4+0x0C`（或 `0x5C70` 若 `desc+0x20==9`）；`x4+0x18` | 路径 A 阈值 `[x4+0xC] <= [x1+6]`；`[sp+0x74]`（`w15==0` 时与 `w16` 比较） |
| `0x5C50` | 150 | `x4+0x10` | `[x1+4]!=0` 时要求 `w16 > 150` |
| `0x5C51` | 100 | `x4+0x14` | `w26`：`w16=([x1]*w26)/[x1+2]` |
| `0x5C52`/`0x5C53` | 7 / 25 | face1 `x4+0/+4`（当 `0x3841F0()==0`，即 state∉1..6） | 范围门 `w13 < [x1+8] < w14` |
| `0x5C54` | 1 | face1 `x4+0x08`（`recval1=2` 必非 0） | `w27=1`；`[x1+0x12] ≥ 1` |
| `0x5C55`/`0x5C56`/`0x5C57` | 1 / 150 / 100 | face1 `x4+0x0C/+0x10/+0x14` | 同 face0 |
| `0x5C58`/`0x5C59` | 9 / 23 | face0 `x4+0/+4` | 范围门 `9 < [x1+8] < 23` |
| `0x5C5A`/`0x5C5B` | 9 / 23 | face1 `x4+0/+4`（state∈1..6） | 范围门 `9 < [x1+8] < 23` |
| `0x5C5E` | 0 | `x4+0x25`（两块） | `w11`；为 0 → 不走「直接 plane0=w15」捷径 |
| `0x5C70` | 0 | `x4+0x0C`（仅 `desc+0x20==9`） | 正常 `desc+0x20=5` 用不到 |
| `0x5CCE`/`0x5CD0` | 0/0 | `x4+0x1C=差`、`+0x20=和` | `0x714AE8–0x714AFC` 分支（0 时落到 `[sp+0x68]<w16`） |
| `0x5CD4`/`0x5CD6` | 0/0 | face1 `x4+0x1C/+0x20` | 同上 |
| `0x5DE0..` | 1,1,2,2,3,16,4,3 | `sp+0xF6..0x106`（非 `x4`） | PBLM 参数（未深挖 ○） |
| `0x5C8C` | 50 | `W5C8C`（`0x380560`） | live 已对上（u199）；`|s16|` 门阈值 = `50*(head+1)` |

> 备注：本文件只列本轮在 `0x5C48..` 直接由 `0x37B240` 代码偏移读出的字段；V12/V13 静态镜像里 `0x5C26=95`、`0x5C40=800`、`0x5C42=1835`，与旧文「eep+0x5C26=800 / +0x5C7E=1800」的数值/版本口径对不齐（可能旧文用了别的基址或 V27 EEP 不同；`0x5C26` 不在本路径），不据此下结论。V27 运行期是否与 V12/V13 相同存 ○；V12/V13 两版在 `0x5C48..` 逐字节相同。

---

## 5. 与 8-wide / 41×13 / 45 相 / S9-S1M2E 的关系

### 5.1 8-wide 与 4+4（◆ 静态 + ◇ 语义）

- 生产端：**2 个 face × 4 个 phase 带**；face 由 `DTO[0xADE0+8f]` 选择，phase 带由 PBLM 结果数组的行（每 45 列）自然给出；两块跨距 `0x5038`。消费端：`block0/block1` = 两个 face，每块 4 phase（`b=0..3`）→ 8 bit。**8-wide 的 8 个相位正好装进 2×4；h1v1 7-wide 装 7 个带，第 8 个带为空/无效，仍可工作**。没有「producer 8 行/13 行无法映射到 consumer 4+4」的结构性矛盾。
- 仍需 live 确认的是：PBLM 结果数组是否真按 `4 phase × 19 row` 排列（`0x714C50`/PBLM pass 配置决定），以及 60p 的 `W/H/count` 实际值。v95pd4 的 `ph2ph_0..3`（每相 45 列）与 `ph2row_0..18`（每行 180 u16）能直接看相位/行分布。

### 5.2 41×13（S9）在本 producer 里的表达（◇）

- 若 producer 的 `H=[+0x49946]=52`（4×13），则 raw ROI `H_raw=52`、`row_raw=(76-52)/2=12` → 消费端 `H=52>>2=13`、`row0=12>>2=3`；即 ROI=(col0,3,W,13)，写 row 3..15（13 个 camera row）。S9 的 41×13 动态网格若能通过 PBLM 几何给出 H=52，本 producer 能直接表达；S5 消费端写死 41×19 容量（`0x3881A4/AC`、`0x37C7BC`）但与 13 行 ROI 并不冲突（只是容量多出 6 行）。
- 60p live `W/H=41×19`（`snap_wh=0x1329`）说明当前 producer 给的 `H_raw` 落在 `76..`（或 `H_raw≥0x4D` 而被钳到 19）；**若 v95pd4 读出 `roi0_raw` 的 row0=0、h0=19 → H_raw=76；若 row0=3、h0=13 → H_raw=52**。这能直接判定 S9/8-wide 的 13 行 vs 19 行是否在 S5 上「被 19 行覆盖」。

### 5.3 S9 / S1M2E 原生对照（引 638/732c/811，不新增真机）

- **S9 60p**：h1v3、SDM24（`0x1DB2700`，8-wide，`tPdafPixel=(13,235,2,4)`）；PD 快照/网格/索引有 58 字段快照 + 动态 41×13（`status+0x34B2/B4`）；每帧经事件回调进 AF 主计算；PD 统计产品由 ISP/PAS 硬件生产（app 外，两机同），但 S9 有完整 per-mode PD 使能/几何写者族（638 §三、732c §1）。
- **S1M2E/S1M2**：另一代平台（IMX820 疑；无 SDM/`+0x8E`，1283×96 B 模式表+57 SRO+模块化 TG；16:9 60p=5888×3312）；PD 在 `sro.sdc_pdaf_enable`/`CE_ImgPipe_SRO_SDC_PDAF_*`/`tPdafPixel.IntervalH/V`；per-mode 使能未标定，不可搬表（732c §3–§6）。
- 与 S5 的对照意义：**S9 的 41×13 是「动态几何+动态消费」，S5 的 41×19 写死**；本 producer 的 45/76 公式是「按 H 自动算行数」的，理论上兼容 13/19 行——所以 60p 问题更可能在**数据/阈值/配置**（plane2 置 1 条件、W/H/count、元素值）而不是「8-wide 打包布局」。S1M2E 只作设计参照，不能作为 S5 的直接对照。

---

## 6. 根因排序、证据级与可执行诊断

### 6.1 排序（当前静态 + 旧读数）

| # | 假说 | 证据 | 级 | 一枪判据（v95pd4 / 新读点） |
|---:|---|---|---|---|
| 1 | **plane2 置 1 条件几乎不成立 / PBLM 元素值与 EEP 阈值不匹配** → 位表空/稀 | §2/§4.4；`plane2` 默认 0，仅两分支置 1；`x4[0x26]` 无人写→路径 A 死；路径 B 要求 `x4[0x24]!=0` + 一连串比较；60p `recval0=0` 只放宽 `w27` 门，不修位表 | ◇ 强 | `ph2ph_*`/`ph2row_*` 全 0 或极低；`bitrow_*` 同步低 → A；再采 `cam+0x2F4F`、`S+A0`、EEP `0x5C48..5C5F`、元素值 |
| 2 | **plane0/1 也稀疏或 s16 空**（`0x714AB8` 大量 `0x7FFF`）→ stage B s16/u32 空/低 | `plane0` 有效需过与 plane2 相似/更严的门；u199 未读 plane0/1 内容；s16 由 stage A 中间图+plane0/1 共同产生 | ◇ | 需下一包扫 plane0 非零/0x7FFF 比例、s16 非零分布（v95pd4 未扫 plane0）；或用 `P_cur` 快照 s16 |
| 3 | **W/H/count 与 41×19/45/76 偏差**（H=52→13 行；W=45→丢边列） | §2.1/§2.2；公式自洽但 W/H 来自 job/PBLM 配置（T0/A0 S9 折中） | ◇ | `roi0_raw`/`h0`、`ph2ph` 边列、`ph2row_13..18` 是否全 0 |
| 4 | **block 选择 / `recval0=0`** | §4；两块 flag=1、recval1=2，趟 1 OR 两块；`S+A4=0` 只让趟 0 单评 block0、阈值 50（更低） | ◆ 机制 / ◇ 贡献小 | `flag1/recval1/head1`：若 `flag1=1,recval1=2,head1=2` 且位表两块都空/稀 → 非块选主因；若 `flag1=0` → 表项问题（§5.4） |
| 5 | **阈值/口径（0.25*hw*hh=4 等）** | u194/u195：即使全有效 5×3 窗 60 bit；99.4% fail 不是阈值 4 太严；`|s16|` 阈值 50/150 反更宽松 | ◆ 已弱化 | `score_hist`/`pass`/`fail` + `bit` 窗 popcount 与阈值交叉 |

**最可能根因（当前）**：①（◇ 强）`0x714820` 的 plane2/plane0 置有效条件在 60p（尤其 8-wide h1v3 + S9 T0/A0 折中 + `x4`/EEP 阈值）下几乎不满足，导致两块位表空/极稀、s16 也稀；`recval0=0` 是同一套 layerA/descriptor 配置的**伴生现象**（`bit2`/`S+A0`），不是 plane2 空的直接原因，也不是「记录无效」。②（◇）W/H 与 41×19/45/76 的偏差（H=52/W=45）会进一步放大小窗 miss。
**不把「8-wide 与 4+4 打包结构不符」列为主因**（◆ 公式上自洽）；**不把「plane2 无写者」当根因**（◆ 有写者）。

### 6.2 证明/证伪的读点（按顺序；只读）

**A. 先跑 v95pd4（已设计）**：
- 60p / 30p 各一组（`pd4_probe_plan.md`）。
- 看 `flag0/recval0/flag1/recval1/head0/head1`、`roi0_raw/h0`、`bitrow_0..18`、`ph2ph_0..7`、`ph2row_0..18`。
- **预言核对**：60p/30p 均应 `flag1=1,recval1=2,head1=2`；60p `head0=0`；30p `head0=recval0∈{1..8}`。若 `flag1=0`/`recval1≠2` → 表项不是同一 entry 或 `0x89C0E0` 条件未跑（转 B1）。
- **A/B/C 判别**（与 pd4 计划一致）：
  - A1 `ph2*` 空/稀 且 `bitrow` 同步 → producer/plane2 门（根因①）；进一步看是否只 13 行（③）或 45 列中只 2..42（W=41）。
  - A2 `ph2*` 有值但 `bitrow` 空/稀 → stage C/ROI/flag（查 `roi0_raw/h0`、flag1）。
  - A3 `bitrow` 在行 3..12/列 7..28 有值但 score 仍 fail → 转候选/窗/阈（不是位表空）。
  - A4 两块都稀 → 根因①；只 block0 稀而 block1 密 → 查 `recval0`/desc/块选（但趟 1 已 OR，仍需解释候选窗）。

**B. 补只读点（服务模式或下一包；都是 DRAM/EEP，不写）**：
| 读点 | PA（VA+0x3_00000000） | 判据 |
|---|---:|---|
| `cam+0xCC4`（表索引） | `0x4_172BD0A4` | 60p=4 / 30p=0？与 `P+0x70` 一致？ |
| `cam+0x2F4F`（QH/bit2） | `0x4_172BF32F` | bit2=1 → `recval0=0` 直接成立；=0 → 查 `S+A0` |
| `S+A0` / `S+A4` | `0x4_15C89478` / `0x4_15C8947C` | `S+A0=0` → `desc[0][+4]=0`；`S+A4` 与 `P+0xB0` 自洽 |
| `P+0x70` / `P+0x6C` | 当前 P（`Punit[0]`；PA 运行期） | 应 = `cam+0xCC4`/`cam+0xCC0` |
| 表项 `0x16E5B2A8+idx*0x2C0` 的 `+0x16C..+0x18F` | idx=4: `0x4_16E5BF14` 起；idx=0: `0x4_16E5B414` 起 | `flag0=1,recval0,flag1=1,recval1=2`；及 `+0x120` 是否 0x101；`+0x134..` 的 0x5C 块 |
| EEP `W+0x5C48..0x5C5F`、`+0x5C70`、`+0x5CD4/6` | `0x4_0F875C48..` | 确认 V27 运行期 = V12/V13（981/1/1/150/100/…/9/23/0） |
| `PD_CTX[6]` block0/1 flag/recval/ROI/位表/plane2 | 见 u199 §8.1 | 若在 `0x37DC50` 后读，注意 block1 可能被 DTO+0xC710 覆盖（§1.2-6），以 v95pd4 运行期扫描为准 |
| `0x37B240` 组好的 face 记录（`x4`）是**瞬时**（描述符 `sp+0x54/+0x7C`→job→`0x714820`），不在固定地址；若要验证，只能在 `0x71499C`/`0x7149F0` 加采 `x4`（0x28 B）或直接读 EEP `0x5C48..0x5C5F` 复算 | 运行期（探针） | `x4+0x24=1`、`+0x25=(5C5E!=0)=0`、`+0x26` 是否 0、`x4[0..4]`=9/23、`+0xC..+0x14`=1/150/100 |

**C. 若确证 plane2 空（根因①），下一包（需新 probe，单变量/只读）**：
- 在 `0x714AB8/0x714BC8/0x714C28`（或 `0x714A98` 入口）加计数 + 采第一/最后一个元素的 `x1` 0x18 B 与 `x4` 0x28 B，判：
  - 元素字段是否溢出/全 0/符号异常（例如 `[x1+8]` 是否落在 9..23 之外、`w16` 是否 ≤150 等）；
  - 是否 `W/H` 不是 41/76（`0x713B54` 处采 count/W/H）；
  - 若元素本身正常而只是阈值不满足 → 是 **EEP/W 阈值与 h1v3 数据口径不匹配**；若元素本身异常/全 0 → 回到 PBLM 两趟/硬件输入（0x713580/0x714C50）或 T0/A0 的 S9 折中参数（`f0c/f28/d1/d2/area`）。
- 单变量（只在诊断轮、可回滚）：
  - **30p 正对照** 用同一探针先验证「同一公式在 30p 有密集 plane2/bit」；
  - 只改一个 EEP/W 阈值（如 `W+0x5C58/59` 范围门或 `0x5C4F/50/51`）观察 plane2 置 1 比例是否恢复——**这属于诊断，不是产品修法**；改 EEP 可能影响其它模式，须先备份/回滚计划；
  - 检查 T0/A0 是否导致 PBLM 输出口径/量纲差异（`F0C/F28/D1/D2/area` 已是 S9 8-wide 折中，见 final_config_acceptance）；优先通过 30p/原生 APS-C 对照确认。
- **不投**：盲改 `0x714820` 常量/绕过条件、直接把 plane2 填 1、改 `S+A4`/`recval`、改 `0x379AE0`/stage C 索引、写 `PD_CTX`/DTO、改 `0x380560` 阈值、改 desc/block 选择当修复；未读 v95pd4/未确认 plane2 前不动阈值。

### 6.3 若需看 payload 原始字节（只读）

- 运行期（同 boot、`0x37DC50` 之后或探针洞）：DTO 槽 `0x4_17180180 + idx*0xE2B0`（idx 0..4）或 `PD_CTX[6]+8`（`0x4_15C77558`）：
  - `+0x000` u32 src8；`+0x004` u32 recval0；`+0x00C..+0x012` raw ROI；`+0x014/+0x1ACC/+0x3584` plane0/1/2（block0）；`+0x504C/+0x6B04/+0x85BC`（block1）；`+0xADE0` flag0、`+0xADE4` recval0、`+0xADE8` flag1、`+0xADEC` recval1；`+0xAEA4` block0 base；`+0xC710` block1 base；`+0xDF7E` cover。
  - 扫描公式：`u16 plane[b][row][col]` at `slot+0x358C+block*0x5038 + 2*(180*row+col+2+45*b)`；位表 `u8` at `slot+0xC100`（block0）/`slot+0xD96C`（block1），`row*41+col`。
  - 离线无法给出 DTO/PD_CTX 内容（无该 DRAM dump；`v95pd4` 只给聚合扫描）。**不要拿镜像里的静态 0 当运行值**。
- 若服务模式开机后 `PD_CTX/P_cur/S` 被清（pd4 计划已实测常如此），用探针洞内运行期值或下一包在 `0x37DC50` 入口 dump DTO 前 64 B + plane2 首行。

---

## 7. 历史更正（与本轮逐指令复核冲突处）

| # | 旧说法（来源） | 本轮结论（证据） |
|---|---|---|
| 1 | 「payload 全部由完成侧写；plane2 在 app 内无写者，全部来自完成侧」（u199 §0-2、§2.1、§4.4） | **有写者，且在 app 内**：`0x714820` 写 flags/recval、src8、face 几何/raw ROI、plane0/1/2（两块）；`0x713580`/`0x714c50` 写头部/`+0xA074`；`0x8BC0D0` memset DTO。外部只有 RTOS DTQ 与 PBLM 硬件统计（§1、§2）。 |
| 2 | 「0x37AF10 的 4-phase 源/载荷来自外部完成侧 `[x1+8]`；`[x1+8]` 是外部共享缓冲」（u199 §2.1、u73/u84 的“候选共享缓冲 0x1_17180180”） | `[x1+8]` 的源是 **DTO `0x17180180+idx*0xE2B0`**（literal `0x8BC308`），由 `0x8BC0D0` 清零、`0x713580/0x714820/0x714c50` 填；`0x8A0F10` 只是把 `status+8` 存全局并转调 `0x37AF10`（§1.2）。 |
| 3 | 「`recval` 是 producer 放进 payload 的块级记录值/基准量；60p producer 把 recval0 写成 0」（u199 §2.3、§0-4） | **细化**：recval0 = `bit2==0 ? desc[S+A0][+4] : 0`；recval1 = `desc[S+A0][+8] = 2`；flag0/flag1 恒 1。`recval0=0` 是两个上层状态（`cam+0x2F4F` bit2 或 `S+A0=0`）的函数，不是 PBLM 数据为 0（§4）。 |
| 4 | 「`flag0=1`（recv=1）= block0 有效数据存在/重建使能」（u199 §2.4、§0-3） | `flag0` 是 `0x37BD20()` **常量 1**、`flag1` 是 `0x37BD30()` **常量 1**；它们只表示「运行 stage1/2/3」的使能（表项被写过才为 1），不表示该块有有效 phase 数据（§4.2）。 |
| 5 | 「`0x37BD40` 在 `cam+0x2F4F` bit2=1 时查 desc[S+A0][+4]，否则 0」（若按「bit2=使能」的直觉推） | **相反**：`0x37BD50 tbz w0,#2,0x37BD5C` → **bit2=0** 才 `0x389F70(0)`；bit2=1 直接 `return 0`（§4.2）。另 `0x37BD70` 返回 `desc[+8]=2`，不是 `+4`。 |
| 6 | 「45 相步 / 4 相×45」（u199 等的措辞） | 45 是每个 phase 带的**列宽**（含左右各 2 列偏置；41 有效列）；`180=4×45` 是 camera row 的行宽（4 个 phase 带）；4 个 phase 是同一 row 内 4 个连续 45 列带，不是 45 个相位（§2.1、§5.1）。 |
| 7 | 「8-wide 的 8 phase 与消费端 2 块×4 phase/45 相步可能不匹配」（u199 §4.4 候选） | 若 `W=41,H=76`，producer 下标 `45*i/41+2+i%41` 与 consumer `180row+45b+col+2` 逐项相等；8-wide=2×4 天然装下；布局不是首要矛盾（§2.1、§5.1）。 |
| 8 | 「60p `recval0=0` 使 desc0/block0，是 score 失败的直接放大器；30p recval0≠0→desc1」（u199 §0-4） | 机制正确（`S+A4` 选出 desc0/1），但 **60p 的 `|s16|` 阈值反而更低（50 vs 30p 150）**，且趟 1 一定 OR 两块；`recval0=0` 不是同位表空同因（它是 `bit2`/`S+A0` 的伴生），最多是块选择/阈值放大器（§4.3、§6.1）。 |
| 9 | 「`0x37AF10` 冷路径拷 block1 后在调用者看来仍是重建结果」（u199 已注意公共尾，但未明确对读点的影响） | 冷路径：`0x379AE0`→回调(`0x37DC50` 快照，含 block1 重建)→**公共尾** `memcpy(PD_CTX+0xC718, DTO+0xC710,0x186C)`；返回后 `PD_CTX` block1 被 DTO 覆盖，重建值只在 `P+0xB0+0x186C` 快照里（§1.2-6）。服务模式/事后读 `PD_CTX` block1 要当心。 |
| 10 | 「S9/S1M2E 原生 60p 怎么填可由 S5 直接对照」 | S9 是 8-wide/41×13 动态消费（58 字段快照）；S1M2E 是另一代平台（无 SDM/`+0x8E`），不可搬表；S5 producer 的 45/76 公式能表达 13/19 行，但 S5 consumer 写死 41×19（§5.3）。 |

---

## 8. 附录

### 8.1 关键地址速查（file=VA−0x1_1CA36000；PA=VA+0x3_00000000）

| 地址/file | 指令/事实 |
|---|---|
| `0x8BC158–0x8BC178` | `memset(DTO=0x17180180+idx*0xE2B0, 0, 0xE2B0)` |
| `0x8BC1A0–0x8BC244` | 组 job 0x260 到 `sp+0x50`（`+0x130←job+0x138` 等） |
| `0x8BC174`/`0x8BC188`/`0x8BC288` | `slot_rec` 清 0；`0x8A11C0`；`0x8A1160`→`0x714670` |
| `0x8A1140` | `{slot_rec, 0x1D2D6F10}`（cb 结构） |
| `0x8A1160` | 尾调 `0x714670` |
| `0x714670` | 拷 job 0x260→`0x16CC3DD0`；写 `0x16CC3DC0`/`0x16CC4050`；按 `req[0]` 选 DTQ |
| `0x713580` | PBLM 任务；`0x713B50–0x713B6C` count==W*H；`0x713B94–0x713B98` 完成回调 |
| `0x714820` | DTO 主写者：src8/flag/recval/几何/plane0/1/2（§2） |
| `0x714C50` | 写 `DTO+0xA074` 等（`0x714D10–0x714D14`） |
| `0x8A0F10` | 完成回调：`status+8→全局 0x16EA66F0`；`0x8CAC00(slot_rec+0x40,{0,status})` |
| `0x8CAC00` | `if [x0+8]: x0=[x0]; blr [x0+8]` |
| `0x849700` | thunk：`x2=[x0+8]`、`x1=[x1+8]`、`x0=[x0]`、`br x2` → `0x37AF10` |
| `0x37AF10` | 冷：`0x37AFFC–0x37B014` memcpy DTO；`0x37B018–0x37B02C` `0x379AE0`；`0x37B1CC–0x37B1D4` status=1；`0x37B030–0x37B0A0` bit2/QH；`0x37AFB8–0x37AFDC` block1 公共尾拷贝 |
| `0x37B240` | 请求/描述符：`0x37B2D8` w21=ring+0xCC；`0x37B2F0` 0x340A70；`0x37B314–0x37B318` 存 sp+0x58/0x5C；`0x37B35C` sp+0x64=[0x15C87070]；`0x37B358` 读 cam+0x2F4F；`0x37B428–0x37B580` 写 face 记录（EEP `0x5C48..`）；`0x37B590–0x37B59C` 调 `0x849740` |
| `0x37B438`/`0x37B4C8` | 读 desc+0x170（recval0）/desc+0x178（recval1）决定 face `w27` |
| `0x37D5C0`（c:131-132） | `P+0x6C=cam+0xCC0`、`P+0x70=cam+0xCC4` |
| `0x89C0E0` | capture main：`0x89C34C` 调 `0x89B560`；`0x89C438` 调 `0x89B050`；`0x89D0C4` `0x836AE0`；`0x89D110–0x89D114` `memcpy(desc+0x134, sp+0x40C, 0x5C)` |
| `0x89B560` | `0x89B7D0/7D8/7E0/7E8` 取 `0x37BD20/40/30/70`；`0x89B818` 调 `0x7F26F0` |
| `0x7F26F0`（c:241–253） | `param_2+0xEC/F0/F4/F8 = param_1+0x3C/40/44/48` → `desc+0x16C/170/174/178` |
| `0x37BD20` | `mov w0,#1; ret`（flag0=1） |
| `0x37BD30` | `mov w0,#1; ret`（flag1=1） |
| `0x37BD40` | `tbz [cam+0x2F4F],#2` → bit2==0: `0x389F70(0)`；bit2==1: 0（recval0） |
| `0x37BD70` | `0x389F70(1)` = desc[+8] = 2（recval1） |
| `0x389F70` | `idx=S+A0`；返回 `desc[idx*5+w0+1]`（`+4`/`+8`） |
| desc 表 `0x1500CF8` | 10×0x14：`[+4]={0,4,1..8}`、`[+8]=2`、`[+0xC]=(0,1,0×8)`、`[+0x10]=(1,0,1×8)` |
| `0x16E5B2A8` | 8×0x2C0 描述符表（`0x836AE0`，literal `0x836B28`）；entry idx=4 `0x16E5BDA8` |
| `0x37B5B8–0x37B5BC` | `bit2=1` 时 `[0x15C87074]=[0x15C87070]` |
| `0x37B030–0x37B0A0` | `0x37AF10` 的 bit2/QH 分支：计数>0x3c 时 `0x37B078–0x37B07C` 清 bit2；`src8==[0x15C87074]` 时走 `0x37B1E0` 支（匹配清 bit2） |
| `0x714820` 条件地址 | 范围门 `0x714AAC–0x714AB4`；`0x714AD8` w27 门；`0x714AE8–0x714B08`；`0x714B10–0x714B20`；`0x714B24–0x714B48`；`0x714B4C–0x714B60`；plane2 置 1 `0x714BC8`/`0x714C28`；plane0 `0x714AB8/0x714B7C/0x714BB8/0x714BC4/0x714C2C` |

### 8.2 离线复跑（只读 capstone）

```bash
# 本轮脚本：/tmp/u202/lit.py、/tmp/u202/ds.py（沿用 /tmp/u199/ds.py 思路）、/tmp/u202/full_*.txt
.venv-mac/bin/python /tmp/u199/ds.py 0x714820 300   # DTO 主写者
.venv-mac/bin/python /tmp/u199/ds.py 0x713580 900   # PBLM 任务（含 0x714820/0x714c50 调用）
.venv-mac/bin/python /tmp/u199/ds.py 0x37B240 260   # 请求/face 记录（EEP 0x5C48..）
.venv-mac/bin/python /tmp/u199/ds.py 0x89B560 200   # 0x37BD20/40/30/70 + 0x7F26F0
.venv-mac/bin/python /tmp/u199/ds.py 0x89C0E0 3000  # capture main（写 0x836AE0 entry）
.venv-mac/bin/python /tmp/u199/ds.py 0x7F26F0 260   # layerA（-- 反汇编地址为 file）
.venv-mac/bin/python /tmp/u199/ds.py 0x37BD20 80    # getter 真值
.venv-mac/bin/python /tmp/u199/ds.py 0x389F70 30    # desc 字段 helper
.venv-mac/bin/python /tmp/u202/lit.py 0x1_17180180 0x1_16E5B2A8 0x1_16E658D8 0x1_1D2D6F10
# 表值：file 0x1500CF8 10×0x14；EEP：work/alldiff/dump/eep_V12.bin 0x5C48..0x5C5F
```

### 8.3 边界与诚实声明

- 全程离线；未连相机、未跑 `--apply`、未写 NAND/EEPROM、未改其它文档。
- **未 live 读**：`cam+0xCC4`/`cam+0x2F4F`/`S+A0`/`S+A4` 同拍；表项 `0x16E5B2A8+idx*0x2C0` 的 60p/30p 运行值；`x4` 与 EEP V27 运行值；plane0/1/2 与位表实际内容；`W/H/count` 运行值；`[x1]` 元素值。凡涉及这些的结论标 ◇/○。
- **未拆到底**：`0x714C50`（PBLM 结果归约/`+0xA074` 等）只看了开头与 DTO 写点，未逐条拆完；`0x713580` 两趟 PBLM 配置（W/H 计算所用 job 字段 +0x1B0..+0x1DD/0x1C/0x20/0x5C/0x60）未完全映射到请求/EEP；`0x89C0E0` 写表条件 `uVar58`/`ctx[0x30]` 未追到底；“`0x89C0E0` 写表索引 = `cam+0xCC4`”为 ◇。
- `flag1/recval1/head1` 的 60p 值是基于 `0x7F26F0`/`0x37BD30/70`/desc 表的**预测**，须由 v95pd4 首读验证；若被证伪，最可能是写表 entry 与读表 entry 不同（转 §6.2 B 项）。
- 本文件所有「更正」只针对本仓 round11 旧文/任务书口径；若后续 live 读数与此冲突，以 live 为准。

*本文件只写 `work/round11/payload_producer.md`；未改其它文档、未连相机、未写 NAND。*
