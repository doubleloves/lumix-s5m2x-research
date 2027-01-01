# round11 · H-B 闭环：S16 dup 门 / f40 写者 / P+0xAC 冻结 / 30p 对照 与 单变量修法（u144）

> 2026-12-15 20:2x–21:0x｜**纯离线**：未连相机、未跑 stage/apply、未写 NAND、未改其它文档；只读 `work/compress_pr_app.bin`（capstone 5.0.7）、`work/round11/*.json`、`work/s9port/probe/v95mini6/`、`work/round11/{nop_w20_timing,h5_fix_design,s98_w20_60p,pring_60p,w20_60p_gate,p_and_98,h3_shadow_60p,6f0_cause_or_effect}.md`、`analysis/443-S5M2X_V27_交付包/03_报告/S5M2X_V27_字节级寄存器级全拆解.md` §119.24/§119.42/§119.45；临时脚本 `/tmp/u144/`（Unicorn 微仿真）；只写本文件。
> 地址口径：**file** = `work/compress_pr_app.bin` 文件偏移；**VA = `0x1_1CA36000` + file**；**PA = VA + `0x3_00000000`**（`0x4_…`）。capstone 打印的 9 位 hex 即 VA（如 `0x11cdbf684` = `0x1_1CDBF684`）。
> 证据等级：**◆** 已证实（逐指令/字面量/读数直算/Unicorn）｜**◇** 强推断（控制流+读数，未单点动态证实）｜**○** 待证（现有读数不能唯一确定，给出验证法）。

---

## 0. 一页纸结论（先看这里）

1. **S16 dup 门逐指令已核清（◆）**：`0x389684 cbz x22` → `0x389688/68c` 取 `f40` 指针 → `0x389690 ldr w0,[x0]`（`*f40`）→ `0x389694 ldr w2,[x22,#0xac]`（`P_obj+0xAC`）→ `0x389698 cmp w2,w0` → `0x38969c b.eq 0x389950`。命中时 `0x389950 mov w20,#0`；随后 `0x389954 cmp w1,#5; 0x389958 csel w21,w21,wzr,ne`：**B8!=5 保留 w21，B8==5 才清 w21**。因本 run B8=1，dup 命中只清 w20、不清 w21——这与 `w21_nz=940` 精确自洽（若 dup 清 w21，w21_nz 应≈0：S98=2 的 T[2].b6=0，本 run 无 98=7/B8=5 强置）。**更正 u133/u142 的相反表述（◆，Unicorn 复现）**。
2. **dup=99.1% 的读数闭环（◆）**：V2 `dup=1074/1084`、`f40 first=-1/last=0x10b`、`P+AC first=0x10a/last=0x10b`；V5 `0x389B18` 只执行 1 次且写 `f40=0x10b`；V2 `w20_nz=1`（`0x389864` 只有 1 拍进 pathA）。**最简划分（◇）**：10 个非 dup 拍 = 9 个 `S98=2` + 1 个 `S98=3`（即唯一 pathA 拍）；那 1 个 `S98=2` dup 拍与末拍吻合（V2 last `S98=2, dup=1`）。=> 唯一 pathA 把 `f40` 写成 `0x10b` 后，后续 `S98=3` 且 `P_ring≠0` 的拍中除唯一 w20=1 外，约 939 拍以上 `P+0xAC==0x10b`（否则 dup 断→w20=1→pathA→V5>1；可例外的只有 `P_ring=0` 或 `w27&&D4` 半速门；按 r5/mini3 AA0=5 预期 w27=0）。
3. **`f40=0x1_0FA3B430` 的写者/读者全镜像已定（◆）**：全镜像只有 literal `0x389F40` 与 `0x38AA50` 引用它，且无 ADRP 指向其页（全镜像 literal + ADRP 扫描）。**写者 2 个**：`0x389B18`（pathA 段内，条件 `status+0x78∈{0,1}` 且 `P_obj!=0`，写 `P+0xAC`）与 `0x38AA30`（函数 `0x38AA10`，由 `0x374A5C` 在 `0x374770` 内、**`ctx+0x6F0==2`** 时调用，写 `Punit[0]?P+0xAC:0xFFFFFFFF`，并清 `status+0xBE`）。**读者只有 1 个**：`0x389690`（dup 门）。`f40` 与 `dedup=0x1_0FA3B424`（`0x37DD78` 写）不是同一物（相隔 12 B）。
4. **`0x389B18` 不是“每次 pathA 收尾都写”（◆）**：它在 pathA（`0x389AD0` 起）调完 `0x388310/0x387D80/0x37E340` 之后、`0x389B1C` 之前；仅当 `status+0x78 != 6 && <=1` 且 `P_obj!=0` 才写。V5 `n=1` 与 `w20_nz=1` 同包，说明本 run 唯一一次 pathA 时该条件成立；若 `0x78∈{5,6}`，pathA 会走 `0x389DD8/0x389DD4` 跳过 f40 写。
5. **`0x38AA10` 是本 run 唯一未被 V5 计数的 f40 写者（○，重要保留）**：`0x38AA10` 在 `ctx+0x6F0==2` 时被 `0x374770` 调用；`0x374770` 由 `0x94B080(w0=2)` → 调用者 `0x9468A8`。SDM18+0x8E 后 60p 的 `6F0==2` 明显抬高（r5 的 `c440_ctx6f0=2`），因此它可能在本 run 写过 f40（写值恰为 `P+AC` 时不可见）。V2 first `f40=0xFFFFFFFF` 恰好只能由 `0x38AA10` 的 `P=0` 支或外部初始化产生，提示它可能运行过。**下一包必须计 `0x38AA10` 入口**。
6. **`P+0xAC` 不是全局冻结，而是在 W20A 流内冻结在 `0x10b`（◆ 读数 / ◇ 机制）**：V2 `P_obj=arr2[1]`，first `P_AC=0x10a`、last `0x10b`；V4 last=V2 last（见 §3.1）给出同时刻 `P+0x6C=0x79f`、`P+0xAC=0x10b`；V3 last 同样是 `P_obj=arr2[1]`，但 `AC=0x230`、`key=0x8c8`、`dedup=0x230`、`head=12`。=> `arr2[1]+0xAC` 在最后一个 W20A 之后被 snapshot 更新为 `0x230`（`0x37DC50` 是 `P+0xAC` 唯一写者；`0x37DD78` 写 `dedup=0x230` 说明 AC=560 的 commit 成功过）。**snapshot 链在本 run 是活的**；mini6 未采 `0x37DC50`，无法判定它在 W20A 流内是否调用过（○），但流内 `P+AC` 仅 0x10a→0x10b、几乎不动。
7. **为什么 P+0xAC 在 W20A 流内不推进（◇）**：`P+0x6C` 由 `0x37D5C0→0x37D7F4` 每 build 重写，`P+0xAC` 只由 `0x37DC50` 在 callback 冷路径（`*x1==0`）按 `PD_CTX+8` 写入；`Punit[0]` 由 `0x376FD4` 从 `Punit[8]` 提升，`Punit[8]` 只在回调冷路径 `0x379708/0x379788` 更新。60p 下 live `P_obj` 槽被 build 反复重建（H5）而 `P+0xAC` 仍是上次冷快照的值（本 run 为 0x10b）；因此同一槽出现 `key=0x79f`、`AC=0x10b`。`0x37D5C0/0x37D7F4/0x37D9E0` 都不写 `+0xAC`（◆），唯一写者是 `0x37DC50`（`0x37DCA0`）；即 AC 不推进是“没有新冷快照落到该槽/PD_CTX+8 未推进”，不是 build 改写。
8. **为什么 `dup=99.1%`（一句话）**：唯一 pathA 把 `f40` 置为当时 `P+0xAC=0x10b`；此后 W20A 流内 `P+0xAC` 几乎恒为 `0x10b`（first 0x10a→last 0x10b），于是 S16 对 1074/1084 拍都为真、每拍清 w20；w20=0 → pathB 清 `status+0x6C=0` → FSM 在 S98=3 自锁 → 再无 pathA（V5=1）→ `f40` 不再变。**这就是自洽的 H-B 自锁环**。
9. **修法总览（单变量优先，全部 4B 可 stage）**：
   - **首选 C-dup-off（4B）**：`0x38969c` `b.eq 0x389950`（LE `a0 15 00 54`）→ **NOP**（`1f 20 03 d5`）。命中不再清 w20；预测 `w20_nz` 从 1 升到 ≈940（≈S98=3 且 P_ring≠0 的拍数），gate ent 从 1 升到 >0，V1/V4 不变。代价：pathA 从 1 次变 ≈940 次（≈30p 的 440/445 密度），可能重复处理旧 AC/旧 payload，需观察 S98/D4/gate 副作用。
   - **次选 C-key（2–3×4B，语义对齐）**：把 dup 的“帧身份”从 `P+0xAC` 改成 `P+0x6C`：`0x389694`（load 比较值）、`0x389B14`（pathA 写入值）、可选 `0x38AA24`（0x38AA10 写入值）三处 `#0xac`→`#0x6c`。这样重复帧判定与 ring/query/commit 的 key 身份一致；H5 下 key 会变，dup 自然少。
   - **不首选**：NOP `0x389B18`（f40 写者）——若 `0x38AA10` 在跑，仍可能被重写；若 `0x38AA10` 不跑，则 dup 永不命中、pathA 仍每拍重复（等于放弃 pathA 的 f40 标记）；`0x389B18` 单点不能解决 0x38AA10。改比较不为 AC 的单点（如 `0x389694` 改读 `+0x6c` 而 f40 仍存 AC）等价于“永不等”，可作为 C-dup-off 的替代 4B，但语义不清晰。
   - **根因方向（非单变量，不能作为首枪）**：让 `P+0xAC` 推进/让 `P_obj` 拿到新冷快照；关键字段/时机见 §3 与 §5.4。**不要** poke `P+0xAC/+0x6C`、`f40`、`status+0xC0`、`cam+0xCDC/CDD`、`PD_CTX+8`（u142/u139 禁止清单）。
10. **30p 为什么过（dup 层）**：r4 30p W20A 记录 `x22ac` 首 `359/360` → 末 `1312`，`f40` 首 `-1` → 末 `1311`（≠1312，`g_repeat=false`；前两条可能是录制前过渡样本，u136 §3.1 注），说明一轮内 `P+0xAC` 明显随帧推进，f40 仅记上次 pathA 值而滞后；`w20_nz=523/530`、W20B `nz=21/23`、gate ret0=448/448、valid=563/563。60p mini6 相反：W20A 流内 `P+0xAC=266→267` 几乎不动（r4 60p 仅 2 条录制前过渡样本，不作流内证据 ○）。静态上 dup 门/环代码不读 rate/eSM/SDM；差别在**外部节奏**（30p snap/query=2.49、build/snap=2.33；60p snap/query=0.46–0.54、build/snap=6.73–7.20，H5 键漂移更强）。30p 也有尾段（mini4 30p query 末 P_AC=1121 vs 终 1402），但**W20A 流内** AC 推进强，dup 不锁。

---

## 1. Q1：S16 dup 门逐指令（`0x389684`–`0x38969c` / `0x389950`–`0x38995c`）

### 1.1 进入门前的寄存器约定（◆）

`0x389390` 内，`x19` = 页基址 `0x1_1CDBF000`；`x22` = `Punit[0]`（`0x3893e8 ldr x22,[x0]`，`x0=[page+0xef0]=Punit`）；`x23` = 页基址（用于 `[x23,#0xf00]=ctx`）；`w1` 在 `0x389660/0x389664` 被赋成 `status+0xB8`（入参 w0），之后到 `0x38995c` 前不再被改写。`status=[page+0xef8]=0x1_15C893D8`。

### 1.2 逐指令（◆；字节为 `work/compress_pr_app.bin` 原样）

| file | 指令（word / LE 字节） | 语义 / 说明 |
|---|---|---|
| `0x389660` | `ldr x0,[x19,#0xef8]`（`f9477e60` / `607e47f9`） | `x0=status` |
| `0x389664` | `ldr w1,[x0,#0xb8]`（`b940b801` / `01b840b9`） | `w1=B8` |
| `0x389668` | `cmp w1,#5`（`7100143f` / `3f140071`） | B8==5 → `0x389960`（强置 w21/w20；本路径 B8=1 不取） |
| `0x389670` | `ldr x0,[x19,#0xef8]`（`f9477e60`） | `x0=status` |
| `0x389674` | `ldr x0,[x0,#0xc0]`（`f9406000` / `006040f9`） | `x0=P_ring`（status+0xC0） |
| `0x389678` | `cmp x0,#0`（`f100001f` / `1f0000f1`） | **V1 挂点** |
| `0x38967c` | `csel w21,w21,wzr,ne`（`1a9f12b5`） | P_ring!=0 才保留 w21，否则清 0 |
| `0x389680` | `csel w20,w20,wzr,ne`（`1a9f1294`） | P_ring!=0 才保留 w20，否则清 0 |
| `0x389684` | `cbz x22,#0x3896a0`（`b40000f6` / `f60000b4`） | `P_obj==0` → 跳过 dup 比较（不是“P=0 清零门”） |
| `0x389688` | `adrp x0,#0x11cdbf000`（`90000000` / `00000090`） | 页 `0x1_1CDBF000` |
| `0x38968c` | `ldr x0,[x0,#0xf40]`（`f947a000` / `00a047f9`） | 取 literal `[0x389F40]=0x1_0FA3B430`（f40 指针） |
| `0x389690` | `ldr w0,[x0]`（`b9400000` / `000040b9`） | `w0 = *f40`（u32） |
| `0x389694` | `ldr w2,[x22,#0xac]`（`b940aec2` / `c2ae40b9`） | `w2 = u32[P_obj+0xAC]` |
| `0x389698` | `cmp w2,w0`（`6b00005f` / `5f00006b`） | 比较 AC vs f40 |
| `0x38969c` | `b.eq #0x389950`（`540015a0` / `a0150054`） | **dup 命中跳转** |
| `0x3896a0` | `ldr x0,[x23,#0xf00]`（`f94782e0`） | 汇合点；之后 ctx+0x818 bit1 只清 w21；再走到 `0x389860` |
| `0x389950` | `mov w20,#0`（`52800014` / `14008052`） | **命中：w20=0** |
| `0x389954` | `cmp w1,#5`（`7100143f`） | 用 B8 判 w21 |
| `0x389958` | `csel w21,w21,wzr,ne`（`1a9f12b5`） | **B8!=5（ne 真）→ 保留 w21；B8==5 → w21=0** |
| `0x38995c` | `b #0x3896a0`（`17ffff51`） | 回汇合点 |

分支可达性（◆，`0x389390–0x389F60` 全扫描）：到 `0x389950` 的分支只有 `0x38969c b.eq`；`0x3896a0` 可由 `0x389684 cbz`、`0x38995c b` 及 `0x38969c` 不跳时落入；无其它入口。

### 1.3 命中时对 w20/w21 的精确效果与数据闭环（◆）

- **w20 = 0**（`0x389950`）→ `0x389864 cbnz w20,0x389AD0` 不取 → 进 pathB `0x389868`。
- **w21**：dup 命中分支**只在 B8==5 时清 w21**；本 run `B8=1`，故 w21 保留。之后 `0x3896a0` 的 `ctx+0x818.bit1` 仍可清 w21（本 run 未采该位，但 `w21_nz=940` 表明其余 w21 门影响很小：最简情形 0 拍，或少量拍）。
- **数据反证**：V2 `n=1084、w21_nz=940、S98=3 1074、S98=2 10、pzero=135、dup=1074`。
  - `S98=3` 时 `T[3].b6=1`，`S98=2` 时 `T[2].b6=0`；若 dup 在 B8=1 下清 w21，则 1074 个 dup 拍 w21 全 0、10 个 S98=2 拍初值也为 0，`w21_nz` 只能≈0，与 940 矛盾。
  - 若 `pzero` 全在 `S98=3` 内，则 `S98=3 & P_ring≠0 = 1074−135 = 939`；实测 `w21_nz=940`。最简且无需额外 w21 门的是 `1` 个 `S98=2` 的 pzero（`a=134, b=1`）；若 `a<134`，则 `1074−a` 与 940 的差需被其它 w21 门清掉（本 run 未采 ctx+0x818/0xB7C/S20）。**无论哪种，若 dup 在 B8=1 下清 w21，则 1074 个 dup 拍 w21 全 0、10 个 S98=2 拍 T[2].b6=0，w21_nz 只能≈0，与 940 矛盾**。=> **dup 命中保留 w21** 被读数证实（◆）。
- **非 dup 拍计数**：`non-dup = 1084−1074 = 10`。`w20_nz=1` 要求至少 1 个 `S98∈{3,4,5}` 的非 dup 拍（`S98=2` 的 `T[2].b5=0`，即使非 dup 也 w20=0）。因此 10 个非 dup 拍中至少有 1 个 `S98=3`（唯一 pathA 拍，V5=1）；最简划分是 9 个 `S98=2`（首拍 `f40=-1` 起，等 pathA 前） + 1 个 `S98=3`（pathA）非 dup；剩下的 1 个 `S98=2` 为 dup（最可能就是末拍：V2 last `S98=2, dup=1, f40=0x10b, pac=0x10b`）。这解释了为何 `S98=2` 只有 10 拍，却同时出现在 first 和 last。
- **未采门保留（◇）**：mini6 未采 w27/AA0/D9C 与 D4 逐拍；若 w27!=0 且 D4!=0，半速门可额外清 w20。按 r5/mini3 W20A 的 AA0=5、mini B6B0 AA0=5 100%（u134），预期 w27=0；若实际 w27!=0，则“其余 P_ring≠0 拍全由 dup 清 0”的下界需扣掉半速门拍数（不影响 dup=1074 的实测）。
- **命中后为何状态锁死**：pathB 在 `0x389868` 开头（或 `0x389BB0`）执行 `strb wzr,[status+0x6C]`（清 6C=0）→ `0x389888 bl 0x389010`（FSM#2）在 `98=3、6C=0` 时按 `0x3890EC` 保留 3；于是 `S98=3` 自锁（◆ 指令 + 读数）。w20=0 又使 pathA 不再运行、`f40` 不再被 `0x389B18` 改写 → `dup` 条件保持。

### 1.4 为什么 dup=99.1%（`P+0xAC` 与 f40 同为 0x10b）

1. V2 first：`f40=0xFFFFFFFF`、`P_AC=0x10a`、`S98=2`、`dup=0`；此时 `f40` 还不是 AC 值（见 §2.2 对 `0x38AA10` 的讨论）。
2. 唯一 pathA 拍（`w20=1`）时 `P+0xAC=0x10b`，`0x389B18` 把 `f40` 写成 `0x10b`（V5 first=last=`0x10b`）。
3. 之后 W20A 流内 `P+0xAC` 在绝大多数 `S98=3` 拍为 `0x10b`（V2 last=`0x10b`；若 `P_ring≠0` 且 `P+AC≠0x10b`，dup 断→w20=1→pathA→V5>1，与 V5=1 矛盾；仅 `P_ring=0` 的拍可例外）。于是 `P+0xAC==f40` 在几乎每一拍成立：`dup=1074/1084=99.1%`。
4. 末拍 V2 last：`P_obj=arr2[1]`、`P_AC=0x10b`、`f40=0x10b`、`dup=1`、`S98=2`、`w20=0`；同一拍 V4 last 给出 `key=0x79f`、`S98=2`、`ring slot2` valid（见 §3.1）。即同一槽 `key=0x79f` 而 `AC=0x10b`——**重复帧门把“新 key、旧 AC”的新帧当成了重复帧**。

---

## 2. Q2：f40 的写者、读者与语义

### 2.1 字段位置、全镜像引用扫描（◆）

- `f40 = u32 @ 0x1_0FA3B430`（PA `0x4_0FA3B430`）；`dedup = u32 @ 0x1_0FA3B424`（PA `0x4_0FA3B424`）。两者相隔 12 B，**同名/近址不同义**。
- 全镜像 `0x1_0FA3B430` 的 8B literal 只出现在：`file 0x389F40`（`0x389B0C adrp; 0x389B10 ldr` 取用）与 `file 0x38AA50`（`0x38AA28/2c` 取用）；4B 低位扫描同样仅这两处；`adrp #0x10fa3b000` 0 命中 ⇒ 无其它 `adrp+off` 形式引用。
- 因此 `f40` 的**直接引用写者仅 2 个**：`0x389B18`（`str w1,[x0]`，`x0=f40`、`w1=P+0xAC`）与 `0x38AA30`（`str w0,[x1]`，`x0=Punit[0]?P+0xAC:0xFFFFFFFF`）；**直接读者仅 1 个**：`0x389690`（dup 门）。`0x38AA24` 是读 `P+0xAC`（不是读 f40）。**别名边界（○）**：f40 位于 `0x1_0FA3B3C0..0x1_0FA3B490` 的共享结构簇（同页有 46 个字段指针 literal，如 `0x1_0FA3B410`/`0x1_0FA3B3F0`）；本报告只对 f40 地址本身做了全镜像直接引用扫描，未做完整结构别名分析（抽查 `0x1_0FA3B410` 仅读 +0x104/+0x106、`0x1_0FA3B3F0` 仅读 +0，未见 +0x20/+0x40 写），不能 100% 排除经结构基址+偏移的间接写。

### 2.2 写者 1：`0x389B18`（pathA 段内，条件写）

```
0x389AD0 mov x0,x22 ; bl 0x388310          ; pathA 处理
0x389AD8 bl 0x387D80
0x389ADC x28=status
0x389AE0..0x389AEC bl 0x37E340             ; x0=status, x1=[page+0xf58]
0x389AF0 ldr w0,[x28,#0x78]                 ; w0=status+0x78
0x389AF4 cmp w0,#6
0x389AF8 b.eq 0x389DD4                      ; 0x78==6 → 跳过 f40 写
0x389AFC strb wzr,[x28,#0xb4]               ; B4=0
0x389B00 cmp w0,#1
0x389B04 b.hi 0x389DD8                      ; 0x78>1（如 5）→ 跳过 f40 写
0x389B08 cbz x22,0x389B1C                   ; P_obj==0 → 跳过
0x389B0C adrp x0,#0x11cdbf000
0x389B10 ldr x0,[x0,#0xf40]                 ; x0=f40
0x389B14 ldr w1,[x22,#0xac]                 ; w1=P+0xAC
0x389B18 str w1,[x0]                        ; f40 = P+0xAC
0x389B1C ...                                ; 继续 pathA 后段（非函数 epilogue；ret 在 0x389934）
```

- **结论（◆）**：`0x389B18` 只在 pathA（`0x389AD0`）且 `status+0x78∈{0,1}`、`P_obj!=0` 时执行；**不是每次 pathA 都写**。Unicorn 微仿真（`/tmp/u144/uc_389b18.py`，从 `0x389AF0` 到 `0x389B1C`）：`0x78=0/1,P_obj≠0` → `f40=0x10b`、`B4=0`；`P_obj=0` → f40 不变；`0x78=5/6` → 在 `0x389B04/0x389AF8` 跳走、不写。
- **本 run**：V5 `n=1`、`first=last=0x10b`、`P_obj=arr2[1]`、`D4=0`；V2 `w20_nz=1`。两者一致：唯一一次 pathA 时 `0x78∈{0,1}`，故写入了 `0x10b`。但 V5 不能证明 `0x38AA10` 没写；见 §2.3。

### 2.3 写者 2：`0x38AA10`（6F0==2 事件路径；V5 不计）

```
0x38AA10 adrp x0,#0x11cdc0000; ldr x0,[x0,#0xa48]   ; [0x38AA48]=Punit ptr 0x1_15C21A70
0x38AA18 ldr x1,[x0]                                 ; x1=Punit[0]
0x38AA1C mov w0,#-1
0x38AA20 cbz x1,0x38AA28
0x38AA24 ldr w0,[x1,#0xac]                           ; w0=Punit[0]+0xAC
0x38AA28 adrp x1,#0x11cdc0000; ldr x1,[x1,#0xa50]    ; [0x38AA50]=f40 ptr
0x38AA30 str w0,[x1]                                 ; f40 = w0
0x38AA34 adrp x0,#0x11cdc0000; ldr x0,[x0,#0xa58]    ; [0x38AA58]=status 0x1_15C893D8
0x38AA3C strb wzr,[x0,#0xbe]                         ; status+0xBE=0
0x38AA40 ret
```
- Unicorn（`/tmp/u144/uc_38aa10.py`）：`Punit[0]=0` → `f40=0xFFFFFFFF`、`status+0xBE=0`；`Punit[0]=arr2[1](AC=267)` → `f40=0x10b`、`BE=0`（◆）。
- **调用者（◆ BL 扫描）**：全镜像仅 `0x374A5C bl 0x38AA10`，在函数 `0x374770` 内：`0x3747fc ldr w2,[ctx+0x6f0]; 0x374860 cmp w2,#2; 0x374868 b.eq 0x374A5C`（`ctx=[0x374B60]=0x1_15C0C1E0`，`x20=页 0x1_1CDAA000`）。
- **更上游（◇/○）**：`0x38AA10` 的 caller `0x374770` 由 `0x94B09C` 调用；`0x94B080` 在 `w0==2` 时 `bl 0x374770`，其 caller `0x9468A8` 在一条支路 `mov w0,#2`。即：**`0x9468A8 → 0x94B080(w0=2) → 0x374770(若 ctx+0x6F0==2) → 0x38AA10`**。这条路径只在 `w0=2` 事件发生、且当时 `6F0==2` 时才写 f40；频率 mini6 未计（○）。
- **为何必须保留（○）**：
  1. `0x38AA10` 写 `f40=P+AC` 时，若与 `0x389B18` 同值则不可见；若 P+AC 变化时它先写，则 dup 会再次命中，pathA 不跑（V5 仍=1）。所以**不能仅凭 V5=1 断言 f40 只有 0x389B18 写**。
  2. V2 first `f40=0xFFFFFFFF` 只能由 `0x38AA10` 的 `P=0` 分支或外部初始化产生；提示 `0x38AA10` 可能在本 run 前/中活动过。
  3. 本 run `ctx+0x6F0==2` 的相位经 SDM18+0x8E 放大（r5 NOP `c440_ctx6f0=2`；mini6 同配置），正是 `0x374770` 的触发条件。
- **因此**：`f40` 的语义是「**重复帧门的上一次已处理帧 AC 基线**」；可由 pathA（`0x389B18`）或 6F0==2 事件（`0x38AA10`）写入。它**不是**“只由 pathA 收尾写”，也不等于 commit dedup（`0x1_0FA3B424`）。

### 2.4 为什么 V5 n=1 而 V2 n=1084（问题 2 的直接回答）

- V2 n=1084 是 W20A 命中次数；V5 计的是 `0x389B18`（pathA 写 f40）次数，**只在 pathA 且 `0x78∈{0,1}` 时执行**。
- 本 run `w20_nz=1` ⇒ pathA 只进入 1 次；V5 n=1 说明这唯一一次 pathA 走了 `0x78∈{0,1}` 分支并写了 f40=0x10b（否则 V5=0，而 V2 first f40=-1、last f40=0x10b 要求至少有一次写；若这次写来自 0x38AA10，则 V5 可为 0，但实测 V5=1，所以 0x389B18 确实写过 0x10b）。
- 若 `0x78∈{5,6}` 或 P=0，pathA 仍可执行但不写 f40；本 run 不是。
- **注意**：V5 的“n=1”只约束 `0x389B18`，不约束 `0x38AA10`（未挂探针）。

---

## 3. Q3：P+0xAC 为何停在 0x10b（而 V3 last AC=0x230）

### 3.1 对象/槽位解算与“末拍对齐”（◆）

- `arr2` 基址 `0x1_0FDFBE30`，步长 `0x3498`；`P_obj=0x1_0FDFF2C8` → `(0x1_0FDFF2C8−0x1_0FDFBE30)/0x3498 = 1` → **`arr2[1]`**。V2 last、V5 last、V3 last 的 P_obj 都是 `arr2[1]`。
- 环基址 `0x1_0FD61E18`，步长 `0x96B8`；V2/V1/V4 last 的 `P_ring=0x1_0FD74B88` → **ring slot 2**；V2 first `P_ring=0x1_0FDA3D20` → **ring slot 7**。
- **末拍对齐（◆）**：
  - V1 n=1084=V2 n；V4 hit=949=V1 nonzero=949；V4 hit_lr540=949、lr068=0（全来自 `0x38953C`）。V2 last `P_ring=slot2≠0`，说明最后一个 W20A 拍是一次 query hit；V4 last 是最后一次 hit ⇒ **V4 last 与 V2 last 是同一次 `0x389390` 调用**。
  - 该拍同时读出：`P_obj=arr2[1]`（V2）、`P+0xAC=0x10b`（V2）、`f40=0x10b`（V2）、`S98=2`、`dup=1`、`w20=0`；`P+0x6C=0x79f`（V4 last_key；query `0x37DE48 ldr w7,[x0,#0x6c]`）、`P_ring=ring slot2`、`slot0=1`（valid）、`head=6`（V4 last_head）。
  - **=> 同一槽同一拍：key=0x79f、AC=0x10b。** 这是 H5 键漂移在 mini6 的直接证据，也是 dup 门误判“新 key、旧 AC”为重复帧的直接现场。

### 3.2 V3 last 与 snapshot 链是否推进（◆/◇）

- V3 last：`P_obj=arr2[1]`、`AC=0x230`、`key=0x8c8`、`dedup=0x230`、`head=12`（V3 stub 记录 `w6=P+0xAC`、`w1=*dedup`、`[x0+0x6c]`、`[x7+0xec0]→head`；`last_ac_eq_dedup=true`）。
- `P+0xAC` 的唯一写者是 `0x37DCA0`（snapshot `0x37DC50`：`ldr w0,[x19,#8]; str w0,[x20,#0xac]`，`src=PD_CTX`、`dst=arr2`）；`0x37DC50` 的静态调用者只有 `0x3796F4/0x37976C`（回调 A/B 的冷路径；冷路径条件 `0x3796DC cbz w1→0x3796E4`，即 `*x1==0`；热路径 `*x1!=0` 直接 return，不做快照）。
- 因此 **V3 last AC=0x230 证明**：本 run 至少发生了一次 `0x37DC50` 快照，把 `PD_CTX+8=0x230` 写进 `arr2[1]+0xAC`；且 `dedup=0x230` 说明该 AC 的 commit 成功过（`0x37DD78` 只在命中同键槽时写 dedup）。
- **时间序**：V2 last 时 `arr2[1]+0xAC=0x10b`，V3 last 时同槽 `0x230`，所以这次 snapshot 发生在最后一个 W20A 拍之后。`V3 n=2502 > V2 n=1084`、`V4 last_head=6 → V3 last_head=12`（模 16）也与“commit/push 流在 W20A 流后继续”一致。V3 计数覆盖 `0x37DCD0` 全部 caller（`0x377C18` 视频；`0x38A65C` B/静照；`0x10039D0` 未核）；无论来自哪一路，V3 last `P_obj=arr2[1]` 都说明该槽 AC 到 0x230（◇ 假设无另一 caller 写同槽）。
- **mini6 没有采 `0x37DC50`**；下面用同配置其他 run 的 M3/M5/M4 对比（◇）：

| run | 模式 | 快照数 / query 数 | query/W20A 末 `P_AC` | 末 commit/snapshot `AC` | 尾差 ΔAC | 关键 key 差 |
|---|---|---:|---:|---:|---:|---|
| mini4 30p | 30p | 1400 / 563 = 2.49 | 1121（s1） | 1402（s4/s6） | 281 | 1662→1944（+282） |
| mini4 60p | 60p | 536 / 994 = 0.54 | 385（s1） | 537（s4/s6） | 152 | 1857→2011（+154） |
| mini5 clean | 60p | 403 / 875 = 0.46 | 269（M5） | 404（M3/M4） | 135 | 1636→1774（+138） |
| **mini6** | 60p+NOP | 未采（V3 n=2502） | **267**（V2） | **560**（V3） | **293** | 1951→2248（+297） |
| r4 30p W20A | 30p | — | first `x22ac=359/360` | last `x22ac=1312`；f40=1311 | — | — |
| r4 60p W20A | 60p（无SDM18） | — | `x22ac=359→360`（仅2拍，录制前过渡，不作流内证据 ○） | f40=-1 | — | — |

- 观察（◇）：60p 的多个 run 都有“query/W20A 流先停、snapshot/commit 流继续”的尾段（ΔAC 135–293），且尾段 `Δkey≈ΔAC`（h3 的 `key≈AC+const` 现象）；30p 也有尾段（mini4 30p ΔAC=281），但 **30p 的 W20A 流内 `P+AC` 推进了 359→1312**（r4 30p W20A 首末记录），而 **mini6 60p 的 W20A 流内 `P+AC` 只从 266→267**。这就是“30p 过、60p 锁”的直接对照。
- **AC 每快照步进量的现有证据（◆，mini4）**：mini4 60p `s6_src8 first=1→last=537、changes=535、inc=535、same=0`；mini4 30p `1→1402、changes=1399、inc=1399`。即 `PD_CTX+8` 几乎每个快照 +1。若 mini6 同类（未采 M3，◇），V2 last `0x10b` → V3 last `0x230`（+293）约对应 **尾段 ~293 次快照**；V2 first `0x10a` → last `0x10b`（+1）则约对应 **W20A 流内 ~1 次冷快照**。这也解释了 Δkey≈297 与 ΔAC≈293 的近似相等（每快照 key/AC 约同步 +1 的尾段现象，h3 §1.3）。

### 3.3 P+0xAC 在 W20A 流内不推进的可能机制（◇，含未测项）

1. **H5 live-slot 重建（首选，◇）**：`0x37D5C0` 每 build 用 `0x37D7F4` 重写 `arr2[next]+0x6C`（key）等元数据，**不写 `+0xAC`**；`P+0xAC` 只由 snapshot `0x37DCA0` 从 `PD_CTX+8` 写入。若 W20A 活跃期没有新的冷快照落到 live `arr2[1]`（或 `PD_CTX+8` 未推进），`arr2[1]` 就呈现“key 新、AC 旧”。这与 mini6 末拍 `key=0x79f, AC=0x10b` 完全吻合，也解释 mini5 clean `m5_last_key=1636 vs rec_key=1774`、`m5_last_p_ac=269 vs rec_ac=404`（同一个 live 槽在 query 时 AC 尚未更新到末快照值）。
2. **快照只在回调冷路径发生**：`0x3796D0` 的 hot 分支（`*x1!=0`）直接 return，不调用 `0x37DC50`、也不更新 `Punit[8]`；只有 cold 分支（`*x1==0`）快照并 `Punit[8]=data`。因此若 W20A 流正好落在“冷快照稀疏/暂停、hot 完成主导”的相位，`P_obj` 会停在旧槽、其 AC 停在旧值，直到冷快照恢复（tail）才跳到 0x230。**mini6 未采 `0x37DC50`/`0x37AF10` 冷热计数，此条 ○**。
3. **`0x38AA10` 的 6F0==2 重写（○）**：即使 `P+AC` 在流内变化，`0x38AA10` 也可能在每次 `6F0==2` 事件把 f40 刷成当前 `P+AC`，维持 `dup=1`、`V5=1`。但本 run 首末 `P_AC` 为 266→267，说明流内 AC 本身没有大幅推进，故 0x38AA10 是“维持锁”的候选而非“AC 未推进”的原因；仍需计数排除。
4. **不是 NOP@0x37DCE8 造成**：NOP 只改 commit 的 dedup 早退；`0x37D5C0/0x37D7F4/0x37D9E0/0x37DC50/0x37DE40` 都不读该分支。NOP 前 60p 的 W20A 流内 AC 变化未采（mini4 60p 无 first；r4 60p 仅 2 条录制前过渡样本，○）；因此“60p 的 AC 不随 W20A 推进”是 mini6（NOP 后）的实测，NOP 前是否同样如此仍 ○。NOP 修复的是 P_ring/valid，不是 AC 推进。
5. **与 pathA 只跑 1 次的关系**：pathA 只跑一次正是 dup 锁的结果（不是 AC 不推进的原因）：pathA 写 f40=当前 AC → 之后 AC 不变则 dup 命中 → w20=0 → pathB 清 6C 保持 S98=3 → 再无 pathA。**“AC 不推进”与“pathA 只跑1次”互为因果闭环**：AC 不推进使 dup 持续命中；dup 命中使 pathA/`0x389B18` 不再运行，但即使 pathA 运行，也只是再次写同一 AC，不能推动 AC（AC 只能靠 snapshot）。

---

## 4. Q4：为什么 30p 过？（dup 层 + 静态/计数）

### 4.1 30p 直接读数（◆）

- **r4 30p W20A 记录**（`r4_read_30p.json`，records 3 条；u136 §3.1 注：r4 30p/60p 前两条 W20A 记录完全相同，可能是录制前过渡样本）：
  - first：`S98=2, f40=0xFFFFFFFF, x22ac=359, w20=0, cam6f0=2, 6FB=0, g_repeat=false`
  - 2nd：`S98=2, f40=0xFFFFFFFF, x22ac=360, w20=0, g_repeat=false`
  - last：`S98=2, f40=1311, x22ac=1312, w20=0, cam6fb=2 (6FB.bit1=1), g_repeat=false`
- **r4 30p W20B（哨兵路 `0x389AC8`）last**：`S98=3, f40=1155, x22ac=1163, w20=1, w21=1, B8=0, g_repeat=false`。
- r4 30p `w20a_total=530/nz=523`、`w20b_total=23/nz=21`；r5 30p clean `w20a 445/440`、gate ret0=448/448；mini4 30p `valid=563/563, invalid=0, miss=0, ok=1400=snap`。
- **要点**：30p 的 `P+0xAC` 在一轮内从 359 推进到 1312（+953）；`f40` 末值 1311 是**上一次** pathA 的 AC，比当前 `P+AC` 滞后 1 → `g_repeat=false`；W20B 中 `f40=1155` vs `P_AC=1163`（滞后 8）同样不重复。=> **30p 的 dup 门不持续命中**，w20 可由 T[3/4/5].b5=1 保留，pathA 可反复跑（f40 能更新到 1311），gate 能通过（r5 448/448 ret0）。
- **30p `w20_nz=440/445` 直接约束 dup 必低（◆/◇）**：若 30p 像 60p 一样 dup 持续命中，`w20_nz` 不可能达到 440/445；r4 30p 可回放的 W20A/W20B 样本 `g_repeat` 全 false，与“dup 低”一致。30p 中段未逐拍采 `dup`，故“中段 dup 数值”本身仍 ○，但“dup 未持续命中”由 `w20_nz` 与样本共同约束（◆ 逻辑 + ◇ 中段）。

### 4.2 60p 对照（◆/◇）

- mini6 60p+NOP：V2 `P_AC` first=266→last=267（1084 拍几乎不动）；f40 由唯一 pathA 写为 267；dup=1074/1084；w20_nz=1；V5=1；gate ent=1。
- mini3 60p（SDM18 无 NOP）：W20A 1145 拍，P_ring=0 1138/1145，dup=0（pathA 从未跑，f40 未被 0x389B18 写），w20=0；卡点在 P_ring 不是 dup。
- r4 60p（无 SDM18/NOP）：仅 2 次 W20A，均为录制前过渡样本（u136 §3.1 注），`x22ac=359→360`、`f40=-1`；**不能作为录制期 AC 推进/冻结的证据**（○）。
- mini4 60p（无 NOP）：query 末 `P_AC=385` vs 终 AC=537（tail 152）；**query 的 W20A 流内 AC 推进幅度未记录**（s1 无 first），不能直接与 mini6 的 266→267 比；但 mini6 是本问题唯一给出 first/last 的 60p 落点。

### 4.3 静态差别（◆）与外部节奏（◇）

- **代码本身无 rate/eSM/SDM 分支**：`0x389684–0x38969c`、`0x37D5C0`、`0x37D7F4`、`0x37DC50`、`0x37DE40` 都不读 rate/eSM/SDM；dup 门、snapshot、build 对所有模式同码。因此 30p/60p 的差别只能来自外部事件/节拍。
- **节拍对照（◆ 计数）**：
  - mini4 30p：snap=1400、query n=563 → **snap/query=2.49**；build/push 3259、snap=1400 → build/snap=2.33；commit call=2058 → 1.47/snap。
  - mini4 60p：snap=536、query n=994 → **snap/query=0.54**；push=3607 → build/snap=6.73；commit call=2268 → 4.23/snap。
  - mini5 clean 60p：snap=403、query n=875 → **0.46**；build=2903 → 7.20/snap；commit call=2132 → 5.29/snap。
  - mini6：snap 未采；W20A=1084、commit att（V3）=2502 → 2.31×；与 mini5 clean 的 commit/query=2.44 同量级。
- **H5 因果**：30p 的 `build/snap` 低（8 槽 arr2 要 ~3.4 个 snapshot 才绕一圈），live P_obj 槽少被重建，`P+0x6C` 多数时间仍等于 snapshot key；60p 的 build/snap 高（~1.1–1.2 snapshot 绕一圈），live 槽被重建，key 漂移（mini5 clean M1 live_rebuild=213，build=2903、same_as_prev=0；M5 key_neq_snap=99.2%）。在 dup 层，这表现为：30p 的 W20A 流内 AC 随快照推进；60p 的 W20A 流内 live 槽 AC 停在旧值（mini6 266→267），于是 f40 与 AC 同值锁定。
- **30p 也有尾段**：mini4 30p s1 末 P_AC=1121 vs s6 末 AC=1402（Δ281），说明“query 先停、snapshot 后继续”并非 60p 独有；**决定 dup 的是 W20A 流内 AC 是否变化**，不是尾段有无。

---

## 5. Q5：修法候选（单变量优先）

### 5.1 通用前提与禁止清单

- 所有补丁都是**运行时代码补丁**（DRAM 代码页/EL3 写桩/短包 stage），**不写 NAND/loader1/program#0/compress_pr**；回滚=完全断电冷启动（DRAM 重建、text 从 NAND 重载）或写回原字；不碰相机。
- **禁止 poke**（u142/u139 已列）：`cam+0xCDC/CDD`、`P+0x6C/+0xAC`、`f40`、`status+0xC0`、`PD_CTX+8`、环 payload、`status+0x98/B4` 等；`f40/P+AC/status+0xC0` 多读者/被重算/牵动门，不能当修法。**没有低风险数据修法**；低风险数据只能用于只读探针。
- 本目录下临时 Unicorn 脚本仅验证指令窗口（`/tmp/u144/uc_dup.py`、`uc_dup_key.py`、`uc_389b18.py`、`uc_38aa10.py`），不是整机验证。

### 5.2 候选 1（首选，单 4B 可 stage）：禁用 S16 dup 分支

- **位置/字节（◆）**：file `0x38969c`（VA `0x1_1CDBF69C` / PA `0x4_1CDBF69C`），stock `b.eq 0x389950` = word `0x540015A0` / LE `a0 15 00 54`；→ **NOP** = word `0xD503201F` / LE `1f 20 03 d5`。4B 对齐，1 desc 可 stage。
- **备选写法（同样 4B）**：`0x389950 mov w20,#0`（word `0x52800014` / LE `14 00 80 52`）→ NOP（`1f 20 03 d5`）。它保留 `0x389954..5c` 的 w21 语义：dup 命中时 w20 保留，B8==5 仍清 w21、B8!=5 保留 w21；而 NOP `0x38969c` 直接不跳转，B8==5 时 w21 也保留。本 run B8=1，两者等价；若未来跑 B8=5 路径，`0x389950` 方案更保守。
- **语义**：命中（`P+0xAC==f40`）时不再把 w20 清 0；其余门（P_ring、S98、6FB、半速、B8/706）不变；`f40`/`P+0xAC` 不被修改；dup 探针仍会看到 `dup=1`（它只测条件，不代表门生效）。
- **Unicorn 验证（◆）**：`/tmp/u144/uc_dup.py`（真实指令 + 真实 literal 页）：
  - stock：dup 命中 B8=1 → `w20=0,w21=1`；dup 命中 B8=5 → `w20=0,w21=0`；非 dup → `w20=1,w21=1`；P_ring=0 → `w20=0,w21=0`。
  - 补 `0x38969c=NOP`：dup 命中 B8=1 → `w20=1,w21=1`；非 dup → `w20=1,w21=1`。
  - 补 `0x389950=NOP`：dup 命中 B8=1 → `w20=1,w21=1`；dup 命中 B8=5 → `w20=1,w21=0`。
- **预期读数（同配置：SDM18+0x8E=1 + NOP@0x37DCE8 + 该补丁 + 探针）**：
  - V2：`w20_nz` 从 **1 → ≈940**（最简预测：`S98=3 & P_ring≠0` 的 940 拍；至少应 ≥ 0.5×n）；`w21_nz` 维持 ≈940；`dup_n` 仍 ≈1074（探针语义未变，勿误读为无效）；`pzero_ring` 仍 135；`S98` 直方图可能变化（pathA 会写 status+0x6C/6D 等，FSM 可能不再自锁 3）。
  - V5：`f40w_n` 从 1 升到 ≈pathA 次数（≈940；仅在 `status+0x78∈{0,1}` 且 P≠0 时写；若仍≈1 而 w20_nz 高，说明 `0x78` 条件跳过或 pathA 在别处退出）；`first/last f40` 仍为写入时的 `P+AC`（应仍 0x10b 或后续值）。
  - V1：`nonzero` 预期维持 ≈949（pathA 若改 S98/FSM，可能连带变化，需解释）；V4：预期 `hit=valid≈949、invalid≈0`（NOP 仍生效）；V3：`n` 仍≈att（NOP 仍生效）；V6：ret0/ret1 分布可能因 FSM 变化而变。
  - Gate：`0x388100 ent/ext/ret0` 应从 1 明显上升（具体取决于 PD/几何/覆盖图；若 gate 仍 0，说明 w20 起来后卡在 gate 或 pathA 前段，不是 dup）。
- **副作用/风险**：
  1. **pathA 密度 ×940**：`0x388310`（清 6C/6D/6E/7C/80、置 78=6、70=0x030B1329、74=0xFF800000、调 `0x388100` gate、写 6D/78、调 `0x381D90` 消费等）、`0x387D80`、`0x37E340` 全部每拍执行；约 30p 的 440/445 密度，但本 run AC 仍为旧 0x10b，**可能反复处理同一旧 PD payload**（H5 的 payload 未被 build 更新），AF 行为/画质/日志需观察。
  2. **S98 可能离开 3**：pathA 成功会置 `status+0x6C=1` 等，FSM#2 可能转 4/0/5；`0x388F60`/`0x38A200` 窗口可能重新打开；需保留 V6/S98 直方图与 D4 序列。
  3. **f40 仍会被 0x38AA10 写**：若 6F0==2 路径活跃，f40 可能被刷；但 dup 分支已禁用，影响仅为 V5 读数（0x389B18 的写次数不等于 f40 总写次数）。
  4. **未改变根因**：P+0xAC 仍可能冻结；若 gate 通过但 AF 结果不更新，需回到 §5.4 的根因。
- **回滚**：冷启动；或写回原字 `0x540015A0` 到 PA `0x4_1CDBF69C` 并回读。不写 NAND。
- **判定**：本项是当前**唯一 4B 单变量**能直接回答“dup 是否唯一剩余杀门、pathA 多跑是否安全”的实验；应作为下一枪。

### 5.3 候选 2（2–3×4B，语义对齐）：把 dup 门改成按 key 判定

- **动机**：当前 pipeline 的 ring push/commit/query 全部以 `P+0x6C`（key）为帧身份；S16 却用 `P+0xAC`（旧 AC）。H5 下 key 已漂移、AC 未更新（末拍 key=0x79f、AC=0x10b），所以“重复帧”应以 key 为准。
- **改法**：
  - `0x389694 ldr w2,[x22,#0xac]`（word `0xB940AEC2` / LE `c2 ae 40 b9`）→ `ldr w2,[x22,#0x6c]`（word `0xB9406EC2` / LE `c2 6e 40 b9`）：dup 比较值改为 `P+key`。
  - `0x389B14 ldr w1,[x22,#0xac]`（word `0xB940AEC1` / LE `c1 ae 40 b9`）→ `ldr w1,[x22,#0x6c]`（word `0xB9406EC1` / LE `c1 6e 40 b9`）：pathA 把 key 写入 f40。
  - 可选一致性：`0x38AA24 ldr w0,[x1,#0xac]`（word `0xB940AC20` / LE `20 ac 40 b9`）→ `ldr w0,[x1,#0x6c]`（word `0xB9406C20` / LE `20 6c 40 b9`）：6F0==2 也写 key（若不做，0x38AA10 写 AC 只会导致一次 dup 不命中，偏安全）。
- **语义**：dup 命中 ⇔ `P+key == f40`（f40 存“上次处理过的 key”）；`P+0xAC` 不再参与 S16（仍被 commit dedup 使用，互不影响）；`f40` 的读者仍只有 `0x389690`。
- **Unicorn 验证（◆）**：`/tmp/u144/uc_dup_key.py`（补 `0x389694`+`0x389B14`）：`key==f40(1951)` → `w20=0`；`key!=f40(1952)` → `w20=1`；`f40=-1` → `w20=1`。
- **预期读数**：V2 `dup_n` 会从 1074 降到“相邻 W20A 拍 key 相同”的次数；`w20_nz` 上升（幅度取决于 key 重复率，预计远高于 1，但可能低于候选 1 的 940）；V5 `f40w_n` 上升；V5/V2 的 f40 值将变成 key 范围（~0x7a0 量级），不再等于 `P+0xAC`—**读脚本时不要把 f40 ≠ P_AC 误判为异常**；V1/V4 同前。
- **风险**：① 多字补丁（不是单变量）；② 若 key 在连续 W20A 拍相同，仍会 dup（这正是“重复”语义）；若 H5 的 key 漂移使每拍 key 都不同，则退化为候选 1 的“几乎每拍 pathA”；③ 改变 f40 原设计语义（AC→key），可能有未知消费者（全镜像已确认无其它读者，但仍需真机观察）；④ 0x38AA10 未同步时 f40 混用 AC/key，行为偏向放行（安全但读数需解释）。
- **回滚**：冷启动/写回原字。**判定**：若候选 1 能 unlock 但 6F0==2 的 0x38AA10 干扰严重，或希望保留“同 key 去重”，再上本方案。

### 5.4 候选 3：只 NOP `0x389B18`（不推荐首试）

- `0x389B18 str w1,[x0]`（word `0xB9000001` / LE `01 00 00 b9`）→ NOP（`1f 20 03 d5`）。4B。
- 效果：pathA 不再更新 f40；若 `0x38AA10` 在 W20A 流内不写 f40，则 f40 保持初始/旧值，dup 永不命中 → w20 可升到 ≈940（类似候选 1）；若 `0x38AA10` 在跑，dup 仍会被重写（可能仍锁）。
- **为何不首选**：① 不解决 `0x38AA10`；② 语义上让 pathA 每次都不留“已处理 AC”标记，等于放弃重复帧去重但保留了 dup 分支的其它效果；③ 不解决 P+AC 冻结根因；④ 若以后想恢复去重需再改回。**仅作候选 1 的对照/备选**。

### 5.5 候选 4（根因方向，非单变量，建议先探针）

- **目标**：让 `P+0xAC` 推进 / `P_obj` 拿到新冷快照，使 `P+0xAC != f40`。
- **涉及的字段/代码/时机（◆ 定位）**：
  - `P+0xAC` 唯一写者：`0x37DCA0`（`0x37DC50`，`src=PD_CTX`，`dst=arr2`）；`PD_CTX+8` 由 app 外完成侧更新（`0x37AF10` 冷路径 memcpy；app 无 direct store）。
  - `Punit[8]`（`P_obj` 来源）由回调冷路径 `0x379708/0x379788` 写；`Punit[0]` 由 `0x376FD4` 从 `Punit[8]` 提升；`P_obj` 经 `0x3893e8` 取 `Punit[0]`。
  - 回调冷/热：`0x3796D0` 的 `0x3796DC cbz w1→0x3796E4`；`*x1!=0` 热路径直接 return，不 snapshot、不更新 Punit[8]；`*x1==0` 冷路径才 `0x37DC50` + `Punit[8]=data`。
  - `0x37AF10` 由外部完成侧调用；冷（status[0]==0）整块 memcpy PD_CTX+8；热（status[0]∈{2,3,5}）只更新 face1 并调回调。=> 要让 AC 推进，需外部冷完成在 W20A 活跃期发生（或改回调/PD 数据链）。
- **单变量 app 补丁的可行性**：
  - 没有安全的 4B 补丁能“凭空”让 `P+0xAC` 更新；强行改 `0x37DCA0` 源（如改写成 `cam+0xCC0` key）会改变 dedup/下游 AC 语义，不是单变量，风险高。
  - 把 `0x3796DC` 的冷路径判断改成热路径也走 snapshot（例如强制跳 `0x3796E4`）会改变回调 A/B 的数据流（热路径 PD_CTX+8 未必新鲜、`data`/face1 语义未核），高风险，不建议先做。
  - 因此根因验证应先上**只读探针**：M3（`0x37DC50` 计数/`src+8` 变化/last src,dst,ac）+ `0x37AF10` 冷热计数 + `0x38AA10`/`0x374770` 计数 + `0x37D7F4` build/live_rebuild；再决定是否动上游。
- **若必须给低风险数据项**：无。`P+0xAC`/`PD_CTX+8`/`f40` 均禁止 poke。

### 5.6 候选汇总表

| # | 方案 | 4B 可 stage？ | 站点/字节 | 预期（mini6 同配置） | 主要副作用/风险 | Unicorn 已验证 | 判定 |
|---|---|---|---|---|---|---|---|
| **1** | 禁 dup 分支 | **是**（1×4B） | `0x38969c`: `a0150054`→`1f2003d5`（NOP）；或 `0x389950`: `14008052`→`1f2003d5` | w20_nz 1→≈940；gate ent 1→>0；V1/V4 预期基本不变；dup 探针仍≈1074 | pathA×940（≈30p 密度）；重复处理旧 AC/payload；S98/FSM 可能变化 | ✅ `/tmp/u144/uc_dup.py` | **首选** |
| **2** | dup 改 key | 是（2–3×4B） | `0x389694`: `c2ae40b9`→`c26e40b9`；`0x389B14`: `c1ae40b9`→`c16e40b9`；可选 `0x38AA24`: `20ac40b9`→`206c40b9` | dup 降至 key 重复率；w20_nz↑（可能<940）；f40 存 key | 多字/语义改变；key 重复仍 dup；0x38AA10 混用 AC/key | ✅ `/tmp/u144/uc_dup_key.py` | 次选/收敛 |
| **3** | 只 NOP f40 写 | 是（1×4B） | `0x389B18`: `010000b9`→`1f2003d5` | 若不跑 0x38AA10：dup=0、w20_nz≈940；若跑则不确定 | 不解决 0x38AA10；放弃 pathA 去重标记 | 静态（str→NOP） | 备选，不首试 |
| **4** | 让 P+AC 推进/换 P_obj | 否（非单变量） | 上游 `0x37DCA0`/`0x3796DC`/PD_CTX+8 | 未知；需先 M3/AF10/38AA10 探针 | 改回调/PD/data 风险高；无安全 4B | — | 根因，先探针 |
| — | poke `P+AC`/`f40`/`PD_CTX+8`/`status+0xC0`/`cam+0xCDC/CDD` | 否 | — | 不可靠/高 | 多读者/外部覆盖/消费危险；禁止 | — | **不做** |

### 5.7 下一包验证建议（候选 1 + 探针）

- **组合**：保持 `SDM18+0x8E=1` 与 `NOP@0x37DCE8`（否则 P_ring=0 再次成为主杀门）；加 `0x38969c=NOP`（候选 1）；装探针。
- **探针站点（按优先级，cave 预算内取舍）**：
  1. **V2 `0x389860`**（mini6 同款）：`n/w20_nz/w21_nz/pzero/6fb1/dup/S98 直方图/first+last`（必要）。
  2. **V5 `0x389B18`**：`f40w_n/first/last/Pobj/D4`（验证 pathA 次数与 f40 写条件）。
  3. **Gate `0x388100`**（r5 的 ent/ext/ret0，或 `0x388380/0x38A098/0x38A0E0`）：验证 gate 是否从 1 上升。
  4. **M3 `0x37DC50`**：`snap_n`、`src8 changes`、`last src8/dst/ac`——补 mini6 缺口，看 W20A 流内快照是否发生。
  5. **`0x38AA10` 入口计数**（及 `0x374770`/`0x374868` 处 `6F0==2` 计数）：判定 alternate writer 是否活动。
  6. **V1 `0x389678` / V3 `0x37DCEC` / V4 `0x37DEB0`**：保留 NOP 正对照与 valid 对账。
- **判读**：
  - V2 `w20_nz ≥ ~500` 且 gate ent 上升 ⇒ dup 确为剩余主杀门，候选 1 生效；再看 pathA 副作用（S98 直方图、D4、V6、gate ret 分布、AF/画面）。
  - `w20_nz` 仍 ≈1、`dup` 仍高 ⇒ 检查补丁是否生效（读回 `0x4_1CDBF69C=1f2003d5`）、是否另有 w20 杀门（6FB/D4/98=7）或 `0x38969c` 被覆盖；再查 `0x38AA10`/f40 重写与 gate。
  - `w20_nz` 高但 gate ent=0 ⇒ 卡在 pathA 前段/gate 本身（0x388100 ret 非 0），不是 dup；看 gate 9C 值/PD 几何。
  - M3 snap 在 W20A 流内≈0 ⇒ 印证“W20A 活跃期无冷快照”；若 0x38AA10 计数高 ⇒ f40 可能被持续重写，需要在候选 1 下也观察 V5 与 f40 值。

---

## 6. Q6：历史复盘（dup/f40/w20/0x389684/0x389B18/0x389678/w21）

### 6.1 旧结论表

| 出处 | 旧结论 | 与本次/ mini6 的关系 | 状态 |
|---|---|---|---|
| u109 `p_and_98.md` §2.5（L242）、§4.1（L326）、§5.1（L364） | `0x389688` 读 `f40` 与 `P+0xAC` 比；等→`0x389950` w20=0；f40 写者 `0x38AA10`（`0x374A5C` 调，P?P+AC:-1，清 BE）；r4 f40=-1（P=0）→重复帧未触发；f40≠dedup | 一致；本次补：`0x389B18` 为第二写者、V5=1 与 0x38AA10 未测；r4 30p 末 f40=1311 vs P_AC=1312（不重复） | **一致 ◆ + 补充** |
| u133 `w20_60p_gate.md` §1.2 S16（L67）、§2.6（L209–213）、§2.8（L235） | S16：`P+AC==f40`→w20=0；**写“w21 仅当 B8==5 保留，否则 0”**；r4 60p f40=-1 vs 359/360（未触发）；30p first -1 vs 359、last 1311 vs 1312（不等）；dup 列低优先候选 | w21 句**反了**（B8==5 才清 w21）；r4 30p/60p f40 读数一致；dup 在 NOP 前确实低（因 pathA 不跑），NOP 后成为主杀门 | **旧文极性错→以本节+Unicorn 为准；其余一致** |
| u134 `s98_w20_60p.md` §0-9（L22）、§3.1 f40（L224）、§4.1（L272） | 重复帧门低优先；r4 30p f40 首 -1/末 1311，r4 60p 两次 -1；若 S98 到 3 但 w20=0，持续杀门含 P_ring/6FB/dup；未单列 dup 的 w21 分支（只列“重复帧清 0”） | f40 读数一致；H-A/H-B 判读在 mini6 得解：H-A 否、H-B 是（但因 P_AC 流内冻结，非“新快照破 dup”） | **一致（w21 细节未述；其余一致）** |
| u136 `pring_60p.md` §0、§2.4（L134）、§3.1（L174/176）、§3.2（L191）、§7.1（L319） | f40 是重复帧门、与 dedup（`0x1_0FA3B424`）不同；mini3 dup=0（pathA 未跑）；r4 30p f40 1311 vs P_AC 1312（不重复）；r4 60p f40=-1；H1 去重卡死候选 | 一致；mini3 dup=0 因 P_ring=0（pathA 未进）；NOP 后 P_ring 修好但 dup 暴露；f40 vs dedup 区分正确 | **一致 ◆** |
| u139 `h3_shadow_60p.md` §0、§3.2/§3.3、§5 | 60p dedup_skip=1−snap/call；键在 snapshot/commit/query 间漂移；30p snap/query 低；未测 dup/f40 | H5 键漂移机制被 mini6 末拍（key=0x79f, AC=0x10b）坐实；dup 是 H5 在下游 gate 层的表现 | **一致（H5 更硬）** |
| u141 `h5_fix_design.md` §1.1/§3.1/§4.1 | 推荐 C-simple：NOP@0x37DCE8 去 AC-only dedup；预测 P_ring 非 0≈87%，w20 仍需看 6FB/半速/B8/dup；H5 键漂移；30p build/snap 2.33 vs 60p 6.73–7.20；dedup 与 f40 区分 | NOP 的 P_ring/valid 预测实测成立（949/1084、valid 949）；w20 被 dup 截住（预测“dup 需看”正确）；30p/60p 速率对照一致 | **一致 ◆（NOP 这一步已验证）** |
| u142 `nop_w20_timing.md` §2.5 H-B（L114–118）、§3.1 f40（L144）、§4.1–4.2（L191–206） | 提出 H-A（S98 落 2 自锁）首选、H-B（f40 重复帧锁）次选；H-B 需 `P_AC` 几乎不变或 `0x37DC50` 不推进；H-B 预测 dup 高、`0x389B18` 次数少；S16 写“若 B8!=5 也清 w21” | **mini6 结果=H-B，H-A 被否**（S98 3/4/5=1074，V6 ret0=1）；`P_AC` 流内确实几乎不变（266→267）；`dup=99.1%`、V5=1；但 `0x37DC50` 并非全程不推进（V3 last AC=0x230），冻结只覆盖 W20A 流；S16 w21 句反了 | **H-B 方向正确；H-A 降级；w21 句错** |
| 443 §119.42.3（L52825）、§119.45.5（L53157）、§119.45.7（L53174） | w20 完整门表；`0x389688` 重复帧门；f40 vs dedup；P_ring 链/H1/H2 候选；T 表被误写“0x387DFE0 填” | 门表与 f40 定位一致；T 表来源错误（u109 已更正）；本轮补上 dup 门的现场数据与 f40 双写者 | **门表一致；T 表旧误已更正** |
| 旧 H-B 疑问“若期间有新快照改 P_AC，dup 会重新放行，nz 应≈快照数（数百），与 1 不符”（u142 L116） | 若 P_AC 每拍变，dup 不会锁 | mini6 给出答案：**W20A 流内 P_AC 几乎不变（266→267）**，所以不满足“新快照改 P_AC”；冻结只发生在流内，随后 tail 才到 0x230 | **旧疑问已解（◇/◆）** |

### 6.2 能解释“1/995 vs 880”和“H-B”的旧线索

- **mini5 NOP valid=880 vs r5 W20A nz=1（u142 §2.5）**：mini5 的 880 是 `0x37DE40` 返回非零（P_ring 侧），r5 的 1 是 W20A 处复合门最终 w20。mini6 同时测到：P_ring 非零 949/1084（≈valid 侧）、V4 valid=949、S98 3/4/5=1074，但 **dup=1074/1084、w20_nz=1**。=> 两者不矛盾；**880 侧修好后，dup 门是下一个持续杀门**。这与 u142 的 H-B 预测完全一致，H-A（S98 落 2）在 mini6 被否。
- **H-B 的旧线索**：u142 L115–118 已写 `0x389B18` 把 f40 写成 `P+0xAC`，下一拍 AC 不变即清 w20；并指出“若 P_AC 不变则 dup 高”。这正是 mini6 的情况；旧文缺的是 `0x37DC50`/`P_AC` 在流内的实测，mini6 first/last=266/267 补上。
- **30p 的旧线索**：u133 §2.6、u134 §3.1/§4.1、u136 §0-8 的 r4 30p `f40=-1→1311` vs `P_AC=359→1312` 已显示 30p `f40` 滞后、不重复；mini6 的 60p 对照（`P_AC=266→267`）解释了为何 60p 会锁。
- **旧口径教训**：
  1. **不要混 f40 与 dedup**：`0x1_0FA3B430` vs `0x1_0FA3B424`；且 `0x37DD78` 是 dedup 写，不是 f40 写（u142 任务书已更正）。
  2. **首/末样本不能代表 bulk**：V2 first/last `S98=2` 曾让旧文误判 H-A；直方图 `S98=3=1074` 才定案（u133 §1.4）。
  3. **同名字段/同名门**：`w21` 在 dup 分支的 csel 极性必须逐指令读；`f40` 有两个写者、一个读者；`P_AC` 与 `key` 是同一槽的两个独立字段，H5 下可长期不相等。
  4. **累计/混合洞会骗人**：mini5 NOP 是累计增量；r5 的 30p/60p 60p 读数是累计（u133/u142）；本报告只用 mini6 纯 60p 读数与 r4/r5/mini4/mini5 clean 的明确口径。
  5. **“0x389B18 收尾写 f40”不是全称**：需带 `status+0x78∈{0,1}` 且 `P_obj!=0` 条件；`0x38AA10` 是另一写者且未在 V5 中计数。

---

## 7. 边界、未执行与下一步

- **未执行**：未连相机、未跑 stage/apply、未写 NAND/loader1/program#0/compress_pr、未改其它文档；仅离线读镜像/JSON/探针源码 + Unicorn 微仿真；临时脚本在 `/tmp/u144/`。
- **未测/未知（○）**：
  1. mini6 未采 `0x37DC50` 快照计数/`PD_CTX+8` 推进；无法判定 W20A 流内是否发生过冷快照（只能确定 V2 last 时 `P+AC=0x10b`、V3 last 时同槽 `0x230`）。
  2. `0x38AA10`（6F0==2 路径）在本 run 的调用次数/是否写 f40；V5 只计 `0x389B18`。
  3. `P_obj` 是否全程固定 `arr2[1]`（mini6 只记 V2/V5/V3 的 last、V5 的 first 未记 Pobj）；V2 first `P_obj` 未采。
  4. `status+0x78` 在本 run 唯一 pathA 时的值（V5=1 只说明它 ∈{0,1}，未直采）；`status+0x6C`/`0x6D`/`0xA4` 中段值未采。
  5. 候选 1 下 pathA×940 的 AF/画面副作用、gate 通过率、S98 变化；候选 2 的 key 重复率与 f40 混用行为。
  6. 30p 的“W20A 流内 AC 推进”只有 r4 的 3 条首/末记录；中段未采；mini4 30p 无 W20A 字段。
- **下一步（建议按顺序）**：
  1. **候选 1（4B NOP@0x38969c）+ 探针包**（V2/V5/gate/M3/0x38AA10/V1/V3/V4）单变量验证；先看 V2 `w20_nz`、gate ent、M3 snap、0x38AA10 计数，再决定是否需要候选 2。
  2. 若 0x38AA10 计数高、V5 与 f40 行为复杂：评估候选 2（key 对齐）或把 dup 门改为“允许每 N 拍一次”的 cave（非首试）。
  3. 若 w20/gate 通了但 AF 结果/画面不更新：回到 §3.3/§5.5 根因，查 `0x37AF10` 冷/热、`PD_CTX+8` 推进、`0x37D7F4` live rebuild 与 `0x37DC50` 冷快照时机；不要再从 w20 门反推。
- **证据边界**：本报告所有“当前运行”结论都来自 mini6 的 6 站读数；没有真机新实验；Unicorn 只验证指令窗口，不替代整机。

---

## 8. 证据/地址索引

| 主题 | 地址/文件 | 依据 |
|---|---|---|
| S16 dup 门 | `0x389684–0x38969c`、`0x389950–0x38995c`；字面量 `0x389F40` | 本次逐指令 + Unicorn `/tmp/u144/uc_dup.py`；数据 V2 `dup=1074/w21=940` |
| f40 | `0x1_0FA3B430`（PA `0x4_0FA3B430`）；写 `0x389B18`、`0x38AA30`（fn `0x38AA10`）；读 `0x389690` | 全镜像 literal/ADRP 扫描；Unicorn `uc_389b18.py`、`uc_38aa10.py` |
| 0x389B18 条件 | pathA `0x389AD0`；`status+0x78∈{0,1}`、`P_obj!=0`；`0x389AF0–0x389B18` | 本次逐指令 + Unicorn |
| 0x38AA10 上游 | `0x374A5C`（`0x374770` 内，`ctx+0x6F0==2` → `0x374868 b.eq 0x374A5C`）；`0x94B080(w0=2)`←`0x9468A8`；`ctx=[0x374B60]` | 本次逐指令/BL 扫描；`6f0_cause_or_effect.md` |
| dedup（≠f40） | `0x1_0FA3B424`；commit `0x37DCD8/E0/E4/E8`、写 `0x37DD78` | 本次逐指令；u141/u142 |
| P_obj/arr2 | `Punit=0x1_15C21A70`（`[0x389EF0]`）；`arr2=0x1_0FDFBE30+i*0x3498`；P_obj `0x1_0FDFF2C8`=arr2[1]；`Punit[0]=Punit[8]` `0x376FD4`；`Punit[8]=data` `0x379708/0x379788` | 本次算术+反汇编 |
| P+0xAC | `0x37DCA0`（唯一写者，在 `0x37DC50`）；`src=PD_CTX+8`；`0x389694/0x389B14/0x38AA24/0x37DCDC` 读 | 本次逐指令；全镜像 +0xac 访问扫描；u141/u142 |
| snapshot 冷路径 | `0x37DC50` 调用者仅 `0x3796F4/0x37976C`（回调 A/B）；`0x3796D0` 冷路径 `*x1==0` | 本次 BL 扫描 + 反汇编；443 §119.24 |
| 环/末拍 | `ring=0x1_0FD61E18+i*0x96B8`；slot2=`0x1_0FD74B88`；slot7=`0x1_0FDA3D20`；head `0x1_15C8898C`；query `0x37DE40` | 本次算术 + V1/V2/V4 读数 |
| 读数（mini6） | `work/round11/mini6_read_60p.json`；探针 `work/s9port/probe/v95mini6/`（V1–V6 字段定义） | 本次直算 + 与 raw_hex 对照 |
| 30p/60p 对照 | `work/round11/r4_read_30p.json`（W20A 首末）、`r4_read_60p.json`、`mini4_read_30p.json`、`mini4_read_60p.json`、`mini5_read_60p_clean.json`、`mini3_read_60p.json`、`r5read_30p_clean.json` | 本次直算；u133/u134/u136/u139/u141 |
| 历史 | `u109 p_and_98.md`、`u133 w20_60p_gate.md`、`u134 s98_w20_60p.md`、`u136 pring_60p.md`、`u139 h3_shadow_60p.md`、`u141 h5_fix_design.md`、`u142 nop_w20_timing.md`、`443 §119.42.3/§119.45.5/§119.45.7` | 见 §6 |
| 临时脚本 | `/tmp/u144/{uc_dup.py,uc_dup_key.py,uc_389b18.py,uc_38aa10.py}` | 本次 Unicorn 微仿真；不落仓库 |

*本文件只写 `work/round11/hb_dup_f40.md`；其它文档/探针/设备未改；未连相机、未跑 stage/apply、未写 NAND。*
