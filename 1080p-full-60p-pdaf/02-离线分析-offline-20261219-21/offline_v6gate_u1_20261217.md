# round11 · v6gate U1 离线复核 —— NOP 在 site，为什么 nb7c 只有 5.09%？

> 2026-12-17｜**纯离线**：未连相机、未 stage/apply、未写 NAND/EEPROM/F 区；只写本文件。
> 输入：`work/round11/{v6gate_result_analyze.md,v6gate_skip_plan.md,v6gate_skip_read_60p_rec.json,30p_vs_60p.md,chain_master_20261216.md,elem_stats_deep.md,window_rebuild.md,gap_review_20261216.md,g3thr_review.md,offline_synthesis_20261217.md}`、`work/round11/v95nx_corrected/v6gate_skip_read_60p_rec_corrected.json`、`work/round11/v6g_*.log`、`work/s9port/probe/v95nx/{build_v95nx.json,disasm_v95nx.txt,read_v95nx.py,stage_v95nx.py}`、`work/s9port/probe/v95cg/build_v95cg.json`、`work/round11/{nx_read_60p_rec,eep_v6_nx_read_60p_rec,nx_read_60p_highcontrast,g3thr100_read_60p_rec,pb_read_60p_rec,cg_read_h0,cg_read_h1}.json`、`work/compress_pr_app.bin`（V2.7，sha256 `75a4946f…`，36,160,000 B）。
> 地址口径：**file** = `work/compress_pr_app.bin` 偏移；**VA** = file + `0x1_1CA36000`；**PA** = VA + `0x3_00000000`。文中同址常写 file（`0x714B78`）或 VA（`0x11D14AB78`）。
> 证据级：**◆ 证实**（逐指令/逐字节/读数直算）｜**◇ 推断**（控制流+读数自洽）｜**○ 待证 / 未定**。
> 计数口径：一律用 **u240 修正口径**（64-bit 对：低字=两 face 合计=total，高字=只 face1；`w27p` 例外，真 per-face 相加）。原 `v6gate_skip_read_60p_rec.json` 的 `analysis.gate.total` 仍是**未修正的旧值**（v6e 84,363 / nb7c 4,683，face1 双计）；本文数字取 `v95nx_corrected/…_corrected.json`。

---

## 0. 一页纸（先看这 16 条）

1. **◆ v6 终门（本配置）就是 `0x714B78 b.ls → 0x714BB8` 这一条。** live：`sp6c=x4[0x26]=0`、`w11=x4[0x25]=0`、`sp70=x4[0x0C]=1`。`0x714B6C`（v6e）只有两条入边：`0x714C20 b.ls`（tfail 路）与 `0x714B68 cbnz` 不跳的 fallthrough（dfail 路）；`0x714B70/74/78` **全镜像 0 条直接入边**；`0x714B7C` 另两条入边（`0x714B68 cbnz`、`0x714C44 b.hs`）都要求 `sp6c≠0`，live 不走。
2. **◆ NOP 之后到 `0x714B7C` 是直线必达，没有第二个门。** `0x714B6C`(V6E hook，replay `ldrh w7,[x1,#6]`) → `0x714B70 ldr w9,[sp,#0x70]` → `0x714B74 cmp w9,w7` → **NOP** → `0x714B7C`(NB7C hook，replay `strh w15,[x0,#0x14]`) → `0x714B80 ldr x22,[sp,#0x18]` → `0x714B84 b 0x714AABC`。中间无分支、无 flag 消费、无外部门。
3. **◆ 若 NOP 生效：`nb7c = v6e = 49,815`（100%）**，`v6fail=0`，`nbb8 = 445,730`（=g3fail 444,081+vafail 810+vcfail 839）。实测 `nb7c=2,537` → **5.09%**，缺口 **47,278（94.91%）**；要补到 49,815 是 **19.6×**。
4. **◆ 0x714B78 在 site 是硬的**：5 个时点 0x48 读回都是 `1f2003d5`——22:53:44 `v6g_done`、22:56:24 `v6g_nxA`、22:59:03 `v6g_nxB`、22:59:45 `v6g_nxB2`、23:01:20 `v6g_post`（含录后+电源周期后）。22:48 `v6g_start` 读回还是 `09020054`（stock）。
5. **◆ 同轮没有把 0x714B78 改回/覆盖的东西。** v6gate_skip 之后只装了 v95nx：A = cave+7 站（含 6C）、B = 6 站（含 7C）；两批 desc 的地址都不含 0x714B78（全包扫描：除 `v6gate_skip` 外无任何 pkg 写 0x714B78）。23:24 `g3_start.log` 的 `09020054` 是**之后另一次冷启动**（同时 NOP-1/NOP-2/cave 都回 stock），不是轮内回写。
6. **◆ 两枚 hook 都在，但「rec JSON 的 fields 里有 hook 值」这句不成立。** `v6gate_skip_read_60p_rec.json` 的 `fields` 只有洞的 100+ 计数，**没有** site/hook 校验字段；`cave_ok=true` 只验 cave（872B 与包一致）。hook 字证据在 `v6g_hooksite.log`（23:01:29）：`0x41d14ab6c = 17e3b7aa` → `b 0x11ca38a14`（cave+0x114 = V6E stub）；`0x41d14ab7c = 17e3b7ba` → `b 0x11ca38a64`（cave+0x164 = NB7C stub）。外加：v6e/nb7c 计数非零且恒等式闭合，说明两个 stub 都在执行。
7. **◆ 计数自洽、无丢更新迹象**：`v6e 49,815 = dfail 33,821 + tfail 15,994`；`vcp−patb = 49,954−139 = 49,815 = v6e`；`nbb8 493,008 = w27p−patb−nb7c = 444,081+810+839+47,278`；face0/1 也逐 face 闭合。**`v6fail=47,278` 是 `v6e−nb7c` 的残差，不是 `b.ls taken` 或 `0x714BB8` 的直计数**（全线没有这种 counter）。
8. **◆ `sp70` 在 NOP 后死掉，`sp74` 不在这条路上。** `ldr w9,[sp,#0x70]; cmp w9,w7` 仍执行但结果无人消费；`sp74` 只在 `0x714ABA8`（G3 的 alt 窗，在 `0x714B0C` g3p **之前**）被读，不能解释 v6e→nb7c 的缺口。`sp68/sp60/sp64` 在 g3p 之前；`sp78/sp6c/sp7c` 只决定 dfail/tfail 入口走法（两条都在 `0x714B6C` 汇合）；`w11` 是 g3p 前的捷径（live 0）。**唯一卡在 v6e 与 nb7c 之间的条件就是 0x714B78。** `g3p→v6e` 通过率 96.54%（只有 810 vafail + 839 vcfail + 139 patb 掉队），说明 g3p 之后没有别的门。
9. **◇ 5.09% 不是「天然不可能」的通过率，它就是 stock 门在同一池下的样子。** stock-150 四轮 `nb7c/v6e`：**0.09%（nx）/ 1.70%（eep_v6）/ 5.71%（hc）/ 5.09%（v6gate）**；g3thr-100 轮 42.18%、v95cg 的 h1−h0 窗 53.06% ⇒ 通过率随 G3 池/配置大变，**不能拿「5.09% 太低」当证据**。反过来，2,537 正是「stock 的 cmp 仍在起作用」时该有的量级。
10. **◇○ 唯一没被静态/回读排除的解释 = A→B 混窗**（v6e 是 A 批、nb7c 是 B 批：A 后累计含 22:56:24→22:59:45 的盲窗）。**但定量上非常勉强**：
    - 若窗贡献 `V=47,278`，因 `v6e ⊂ g3p` ⇒ `g3p_win≥47,278` ⇒ **`g3p_rec≤4,325`**、`w27p_rec≤448,406` ⇒ **录制 g3p/w27p ≤0.96%**（stock-150 历史 4.53/7.34/14.72%，低 5–15×）。
    - 若要求录制 `w27p/nelem ≥0.382`（历史最低 hc；nelem 1,083,456）⇒ `w27p_rec ≥413,880` ⇒ `W ≤ 81,804`（且 ≥47,278）⇒ **窗 g3p/w27p ≥57.8%**（stock 4.5–14.7%；只有 g3thr-100 才 99.9%）。注：历史最高 0.624 不能套到本轮，否则 w27p_rec=676k > 本轮总 495,684。
    - 若窗池≈录制池（g3p/w27p≈10.4%）⇒ 窗最多 **~8.5k**（≤18% 缺口）⇒ **u240 的「≤~1.2 万」bound 基本仍成立**。
    - 若窗=47,278，录制侧 `v6e=nb7c=2,537` ⇒ **v6e/Y1=2.2**，而 stock-150 四轮 27.7–75.7（g3thr 220.5）；录制 v6e/w27p≤0.6%（总 10.05%）⇒ 录制变成极端离群。
    - 时序：22:56:25 版 `stage_v95nx.json` 的 `pre_hole` 512B **全 0**（`live`=A 7 站 pkg、B 6 站 stock，`batch_req=b`）——但 **u265 已证 pre_hole 读时刻 ≠ timestamp**（在 baseline/残差/旧包扫描之后读），故这个 0 只证明「读到那一刻」前为 0（T∈[22:56:25, 22:59:03]），盲窗 = T→22:59:45，**≤~2.5 min**（对照 g3thr 轮同模板：pre_hole 0 在 23:32:50、B 在 23:33:02，盲窗仅 12 s）。
11. **◆ I-cache / 取指视图 不是可行解释（除非硬件怪事）。** `0x714B6C/78/7C` 都在同一条 64B line（VA `0x11D14AB40–0x11D14AB7F`）——能取到 6C/7C 的 hook 字就必取到 78 的 NOP。写桩对目标 line 做 `dc civac` + `dsb` + `ic ialluis; dsb; isb`（`stub_write_0820c300.dis` 0x820c3c0–0x820c520）；且 22:56/22:59 两次 v95nx 写**同一 line** 又各 ialluis 一次。**「78 仍旧、6C/7C 已新」没有一致性机制。**
12. **◆ U1 结论（计数口径）：NOP 在 site（◆）≠ NOP 生效（○→计数否定）。** 若 NOP 被取指，nb7c 必 = v6e = 49,815；实测 2,537（5.09%）与「NOP 生效」不相容 ⇒ **判「未生效 / 至少未大面积生效」**；机制未明（○），唯一未排除的出路是 A→B 盲窗（且需要极端池）。**不要写「v6 门已拆 / 已旁路」**；不要拿 `v6fail=47,278` 做 what-if 当已拆。
13. **◆ main 1093/1151 不能归因 NOP。** 全 code1（0.533×area 弱 main）、code4 58；同轮 `u32 valid 733`（before 141）；hc 轮 nb7c 2,898（≈同量级）且 valid 727 **没有** main；本轮 nb7c 未涨（2,537）。`S74=48,016`、`D0=42,083`、`S98=4/5` 是下游读数，不是「NOP 生效」的证据。
14. **◆ 旧文档一个坑**：现在的 `work/s9port/probe/v95nx/stage_v95nx.json` 是 **23:30:46 的 g3thr 轮**（`batch_req=b`、`pre_hole` 全 0、`done=null`），**不是 U1 轮**的；U1 轮的 22:56:25 版已被覆盖（23:02 的 u240 会话 `4a3e9801-0353-4a0f-8b0f-c75109c6b530` 读记录里还能看到：`timestamp=22:56:25`、`live`=A pkg/B stock、`pre_hole` 全 0、`batches={B: armed=true}`、`done=null`；`ls` 显示该版 mtime **22:59**）。引 U1 时不要把现在这份当证据。
15. **○ U1 状态：未决（计数否定，机制未明）**。三种读法：① NOP 真没生效（计数说这个）；② NOP 生效但 v6e 里 47k 是 A→B 盲窗灌的（量化很勉强，但只有它结构上可行）；③ 计数/取指怪事（同 line 论排除，无机制）。**目前没有正证据支持 ②。**
16. **下一步**：**T1 同批 A 双计数**（直接复用已建好的 v95cg——它的 batch A **同时含 v6e+nb7c**）是决定性一枪；**T2 三点洞快照**（hA/hB/hC，不换探针）可判混窗；**T3 78 到站直计**（把 0x714B7C 前 / 0x714B70 加站）与 **T4 无探针行为轮+同 boot S 直读** 做旁证。判据见 §6。

---

## 1. 静态复核：`0x714B6C–0x714B7C` 的完整控制流

### 1.1 本配置的 live x4 值（决定走哪条支）

`x4` 快照（`work/round11/pb_read_60p_rec.json`，同日 60p 的 v95pb 轮；两 face 同）：`x4_0_00=7, 04=25, 08=0(f1=1), 0c=1, 10=150, 14=100, 18=150, 1c=1056, 20=1056(f1 985/1075), 24=1, 28=7, 2c=25`；
⇒ `w13=7, w14=25, w27=x4[8], sp70=1, sp68=150, w26=100, sp74=150, sp60/64=1056, sp78=1, w11=x4[0x25]=0, sp6c=x4[0x26]=0`（`x4_0_24=1` 的 byte0=1、byte1/2/3=0）。
⇒ 本轮的 v6 比较实质 = **`v6==0` 才过**（`cmp w9=1, w7=v6; b.ls` 当 `1<=v6` 跳 fail）。`eep_v6` 写 `0x5C4F=4` 已在电源周期后被重载回 1（`eepv6_after.log`），所以本轮 sp70 仍是 1。

### 1.2 静态流图（stock 字节；`[hook]` 为 v95nx 装上的站）

```
face loop ×2 (x10=0→1)            ELEM 0x714A70 [hook] (nelem; v6 hist/v8 hist/last)
        │
0x714AAA4 cbnz w11 ──(w11=1→0x714B88 捷径写 plane0=v4; live w11=0 不走)
        ▼
0x714AAA8..  range 门 (v8 7..25) / w27 门 (v12)
        ▼
0x714AAE4 W27P [hook] (w27p)  →  0x714AF0..0x714B08  G3 窗 (sp60/64/sp68/ sp74 alt @0x714ABA8)
        ▼   b.hs 0x714BB8(fail) 或 走 0x714ABA8→0x714B0C
0x714B0C G3P [hook] (g3p)   replay `ldr w16,[sp,#0x6c]`(=sp6c=0)
0x714B10 cbz w16 → 0x714B24          ; sp6c≠0 才走 0x714B14/18/20 的「早 v6 门」(→0x714BC4)
        ▼
0x714B24 ldrh w16=[x1,#0xe]; ldrh w17=[x1,#0xa]; cmp; b.hs 0x714BB8 (fail)
0x714B34 VAP [hook] (vap); `ldrh w17,[x1,#0x10]; ... cmp w17,w22; b.hs 0x714BB8` (fail)
0x714B4C VCP [hook] (vcp); `sub w9,w9,#0xe` ; `ldr w17,[sp,#0x78]`(=1); ccmp w9,#4,ne; b.hi 0x714BE0
        │                                           │
        │ v8∈14..18 (delta band)                   │ delta 外 (v8<14 或 >18)
        ▼                                           ▼
0x714B64 DFAIL [hook] (dfail)              0x714BE0: ldrh w9=[x1] ; cbnz sp6c → 0x714AC38 (sp6c≠0)
0x714B68 cbnz w7(=sp6c), 0x714B7C             ... 0x714C14..1C cmp/ccmp
        │(sp6c=0 → fall)                      0x714C20 b.ls 0x714B6C   (tfail 路; = v6e−dfail)
        └──────────────┬───────────────────────────────┘
                       ▼
              ┌─ 0x714B6C V6E [hook] (v6e)  replay `ldrh w7,[x1,#6]`
              │  0x714B70 ldr w9,[sp,#0x70]   ; sp70=1
              │  0x714B74 cmp w9,w7           ; w7 = v6 ∈ 0..3
              │  0x714B78 b.ls 0x714BB8       ; STOCK；本轮 = NOP (1f2003d5)
              │  0x714B7C NB7C [hook] (nb7c) replay `strh w15,[x0,#0x14]` (plane0=v4)
              │  0x714B80 ldr x22,[sp,#0x18] ; 0x714B84 b 0x714AABC (回 loop)
              └─ 0x714BB8 strh w23(=0x7fff),[x0,#0x14] → 0x714BBC → 0x714AABC
   其他入 0x714B7C（live 不走）：0x714B68 cbnz (sp6c≠0)、0x714C44 b.hs (在 0x714AC38 的 sp6c≠0 支里)
   0x714B88: w11 捷径；另一条 strh w15,[x0,#0x14]，不经 v6e、无计数
```

### 1.3 「v6 终门到底是不是 0x714B78 这一条」——逐项穷举（◆）

| 检查 | 结果 |
|---|---|
| 全镜像 branch xref（capstone skipdata，9,040,000 条 4B，间接 B/BL/B.cond/CBZ/CBNZ/TBZ/TBNZ）落到 `0x714B70/74/78` | **0 / 0 / 0**（只有 0x714B74 fallthrough 到 78） |
| 落到 `0x714B6C`（v6e） | `0x714C20 b.ls`；+ `0x714B68 cbnz` 不跳 fallthrough。**无第三入边** |
| 落到 `0x714B7C`（nb7c） | `0x714B68 cbnz w7`；`0x714C44 b.hs`；+ `0x714B78` fallthrough。**前两条都要求 sp6c≠0**（live sp6c=0） |
| 落到 `0x714BB8`（fail 写点） | 直接 `b` 4 条：`0x714B08`(G3)、`0x714B30`(vA)、`0x714B48`(vC)、`0x714B78`(v6) **+ fallthrough `0x714ABB4`**（G3 alt 窗不过）。live sp6c=0、w11=0 时 `nbb8` 的四项**全部从 BB8 出**：0x714BC4 是 sp6c≠0 支、0x714AAB8 是 w27p 计数站之前的 range/w27 fail、0x714C2C 是 patb——都不属 nbb8 ⇒ **BB8 命中数 == nbb8**（stock 493,008；NOP 生效应 445,730；差 47,278） |
| `w11` 捷径（`0x714AAA4 cbnz`，写 v4 的第二路） | `w11=x4[0x25]=0`；`0x714B88` **不经过 v6e、无计数**；不能解释缺口 |
| 早 v6 门（`0x714B14–20`，`sp70<=v6` → `0x714BC4`） | 只有 `sp6c≠0` 才走（`0x714B10 cbz`）；live sp6c=0 |
| `sp70/sp74` | `sp70` 是 0x714B78 cmp 的右端；NOP 后 `ldr w9`/`cmp` 仍在但**结果无人消费**（下一个 flag 消费者是 0x714AAC8 的 cmp）。`sp74` 只在 `0x714ABA8`（G3 alt 窗，**g3p 之前**）读 |
| 同语义 3 条指令序列（`ldrh;ldr;cmp;b.ls`）全 app | **仅 0x714B6C 一处**（16B 字节串唯一命中；另有若干近似副本如 0x739xxx，不在 60p 这条链） |
| 中间有无「别的门」 | `g3p→v6e` 通过 96.54%（`g3p 51,603 → vap 50,793 → vcp 49,954 → v6e 49,815`；掉 810+839+139=1,788）；v6e 之后到 nb7c **无任何条件/分支** |

**⇒ 结论（◆）**：本配置下 v6 终门就是 `0x714B78` 这一条；NOP 之后 `0x714B70→74→78→7C` 是直线，无第二个门、无 sp70/sp74 残卡。`0x714B7C` 的另两条入边在 sp6c=0 下为 0，所以 **`nb7c` 唯一来源就是 `0x714B78` 的 fallthrough** ⇒ 只要 NOP 被取指，`nb7c = v6e`（1:1，无漏）。

---

## 2. 历史日志：NOP 写没写进 / 回读 / 有没有被改回 / hook 在不在

### 2.1 时间线（mtime，◆）

| 时点 | 日志 | 关键读数（0x48） |
|---|---|---|
| 22:48 `v6g_start` | 本 boot 起点 | `0x41d14ab78=09020054`(stock) · `0x41ca38900=0`(cave 空) · NOP-1/NOP-2=stock · T0[46]=7 → **冷启动态** |
| 22:49–22:53 | 361 A/B→T0→A0→SDM18→NOP-1→NOP-2→v6gate_skip | 逐步 `DONE=0x5A5AA5A5`、`APPLIED` 正常 |
| **22:53:44 `v6g_done`** | v6gate_skip 后 | `DONE=0x5A5AA5A5`、`APPLIED=1`、**`0x41d14ab78=1f2003d5`** |
| **22:56:24 `v6g_nxA`** | v95nx 批 A 后 | `APPLIED=8`、cave=`f1aefef0`、**78=NOP** |
| **22:59:03 `v6g_nxB`** | 批 B 写前 | `DONE=0`、`APPLIED=0`、cave=pkg、**78=NOP** |
| **22:59:45 `v6g_nxB2`** | 批 B 后 | `DONE=0x5A5AA5A5`、`APPLIED=6`、cave=pkg、**78=NOP** |
| 23:00:58 | `v6gate_skip_read_60p_rec.json` 落盘 | 读数（下节） |
| **23:01:20 `v6g_post`** | 读后+电源周期后 | **78=NOP**、cave、NOP-1/2=1f2003d5、SDM18=01000d00 |
| **23:01:29 `v6g_hooksite`** | 读后 | `41d14ab6c=17e3b7aa`(→cave+0x114 V6E)、`41d14ab7c=17e3b7ba`(→cave+0x164 NB7C) |
| 23:17–23:23 | P0-1 无探针行为轮（S6+NOP，无 v95nx） | 用户「有对焦动作，但只动了两下就停」；S 直读是复位态；`p01_read.log` 78=NOP、cave=0 |
| 23:24 `g3_start` | **另一 boot**（冷启动） | `0x41d14ab78=09020054`(stock)、NOP-1/2=stock、cave=0 → 不是轮内改回 |

- **5 个时点**读回 78=`1f2003d5`，跨过 v95nx A、B、录、电源周期、读；**没有一次**读到 stock。
- v95nx 的 desc 地址集：A = cave 0x2900(872B) + `0x714AE4, 0x714B0C, 0x714B34, 0x714B4C, 0x714B64, 0x714B6C, 0x714C28`；B = `0x714B7C, 0x714A70, 0x382148, 0x389AFC, 0x37AB6C, 0x37A7D4`。**都不含 0x714B78**。
- 整仓 pkg 扫描（`build_*.json`）：除 `work/v6gate_skip/build_v6gate_skip.json` 外无任何包写 0x714B78（`work/eep_v6/build_eep_v6.json` 只在注释里提到）。
- 回读方式：`0x48` 服务读 PA（`read48` 返回 rx[5:9] 4B），不是缓存数据视图；`v6g_*.log` 里 `ok=true`、CRC/长度校验通过。
- ⚠ 本轮的 `MB_FLAGS` 实际值没有回读记录（`v6g_*.log` 只记了 DONE/APPLIED/站点字节；`stage_pkg.py` 默认 `flags=1`、plan 也要求 `--flags 1`）。即便那次实际 `flags=0` 没有 `ic ialluis`，22:56/22:59 的 v95nx 两次写**同一 line** 都带 ialluis（`stage_v95nx._arm_batch` 固定 `MB_FLAGS=1`）→ 同 line 会被刷新。**不能拿 flags 解释缺口。**

### 2.2 「fields 里 0x714B6C/0x714B7C 的 hook 值」——**答：没有**

- `v6gate_skip_read_60p_rec.json` 顶层键 = `version, rev, mode, probe_hash, raw_sha256, cave_ok, fields, analysis, warnings, verdict`；`fields` = 100+ 个洞计数器（`w27p_0…`, `v6e_0/1`, `nb7c_0/1`, `s78h_*`, `sa8/sac/s74/sb0/sd0`…）。**没有任何 site / hook 字段**；`cave_ok=True` 只代表 872B cave 与 `cave_v95nx_merged.bin` 相等。**所以不能说「fields 里两个 hook 值都在」**。
- hook 在的硬证据 = `v6g_hooksite.log`（23:01:29）两条 r48：`0x41d14ab6c → aab7e317 = 0x17e3b7aa → b 0x11ca38a14`；`0x41d14ab7c → bab7e317 = 0x17e3b7ba → b 0x11ca38a64`。反解目标正是 V6E stub（cave+0x114）/ NB7C stub（cave+0x164）。
- 外加：`v6e=49,815`、`nb7c=2,537` 都非 0 且恒等式闭合 → 两 stub 的确执行了；`cave_ok=true` → cave 没被写坏。
- 注意：现盘 `work/s9port/probe/v95nx/stage_v95nx.json` 是 **23:30:46 的 g3thr 轮**（`batch_req=b`、`pre_hole` 全 0、`done=null`、`live`=A pkg/B stock），**不是 U1 轮**；U1 轮的 22:56:25 版在 23:02 时还在（u240 会话 `4a3e9801-…` 里读过：`timestamp=22:56:25`、`batch_req=b`、`live`=A pkg/B stock、`pre_hole.any_nonzero=false`、`batches={B:armed=true}`、`done=null`；`ls` 显示 mtime 22:59），之后被覆盖。**引用 U1 时不要拿现在这份**。

---

## 3. 算术：如果 NOP 生效，v6e=49,815 应该变成多少？

| 量 | 实测（after） | **若 NOP 生效** |
|---|---:|---:|
| `v6e`（0x714B6C 到站） | 49,815 | 49,815（不变） |
| `nb7c`（0x714B7C 写 plane0=v4） | 2,537 | **49,815**（100%；sp6c=0 ⇒ 没有别的 7C 入边） |
| `v6fail = v6e − nb7c`（残差） | 47,278 | **0** |
| `nbb8 = g3fail+vafail+vcfail+v6fail` | 493,008 | **445,730**（=444,081+810+839） |
| 对账 `w27p−patb−nb7c` | 495,684−139−2,537=493,008 ✓ | 495,684−139−49,815=445,730 ✓ |
| `nb7c/w27p` | 0.512% | 10.05% |

恒等式（实测，◆）：
```
vcp − patb = 49,954 − 139 = 49,815 = v6e          (g3p→v6e 上游无缺)
v6e = dfail + tfail = 33,821 + 15,994 = 49,815     (tfail 是 v6e−dfail 的残差；tfail 路径=0x714C20)
nbb8 = g3fail 444,081 + vafail 810 + vcfail 839 + v6fail 47,278 = 493,008
w27p = 495,684 = g3p 51,603 + g3fail 444,081;  g3fail 89.59% w27p; v6fail 9.54% w27p
face: v6e f0=15,267 / f1=34,548 ; nb7c f0=391 / f1=2,146 ; 通过率 f0 2.56% / f1 6.21%
```
**⇒ 47,278 的缺口到底能不能由别的门解释？不能**：v6e 之后没有别的门（§1）；v6fail 不是独立 counter，只是这个差。任何「v6e 里有一半没过另一个门」的设想都与静态流图冲突。

---

## 4. 为什么 nb7c 只 5.09% —— 候选逐条判

| # | 候选 | 判据 | 判 |
|---|---|---|---|
| A | **还有别的门 / 还有第二个 v6 判断** | 静态穷举：v6e 之后只有 0x714B78（§1）；`g3p→v6e` 96.54%；sp70 cmp 结果 NOP 后死、sp74/sp68/sp60/sp64 在 g3p 前、sp78/sp6c/sp7c 只决定入口分支 | ✗ 排除 |
| B | **0x714B7C 有旁路入边「补」nb7c 少** | 0x714B68 cbnz / 0x714C44 b.hs 都要 sp6c≠0；live x4[0x26]=0；且旁路只会**多**计，不能补 47k 的缺 | ✗ 排除 |
| C | **V6E hook 自己拦门/分流** | cave+0x114 = adrp/add → 计 v6e pair → `ldrh w7,[x1,#6]`(replay) → `b 0x714B70`；无 cmp、无 0x714BB8、无分支；cave_ok=true | ✗ 排除 |
| D | **NOP 没写进去 / 被改回 / 被覆盖** | 5 时点 78=1f2003d5；无 pkg 覆盖 714B78；v95nx 只写 cave+13 站；23:24 stock 是另一次冷启动 | ✗ 排除 |
| E | **A→B 混窗**（v6e 从 A 起计、nb7c 从 B 起计） | 结构上真实存在；u240 的 ≤~12k 基于「窗池≈录制池」；若窗贡献 47,278，则要 窗 g3 通过率≥57.8%（stock 4.5–14.7%）+ 录制 g3 通过率≤0.96%，且录制 v6e/Y1 只有 2.2（27.7–75.7）——**要两段都极端离群** | ◇ 低概率 · 未排除 |
| F | **I-cache / 取指视图 / 写可见性** | 6C/78/7C 同一条 64B line（0x11D14AB40–7F）；能取 6C/7C 就必取 78；`dc civac`+`dsb`+`ic ialluis`，写 same line 共 3 次 ialluis | ✗ 无机制（○ 硬件怪事留白） |
| G | **计数丢更新 / 错位 / 旧值** | 恒等式 1-count 闭合；`vcp−patb=v6e=49,815`；`nbb8` 对账 0 差；face 分对 | ✗ 无迹象 |
| H | **5.09% 是「天然通过率」太低** | stock-150 四轮 0.09–5.71%；g3thr-100 42.18%、v95cg 53.06% ⇒ 通过率随池变，5.09% 不能当异常 | ✗（不能当证据） |

### 4.1 只有 E 还需要定量对账（◇）

设盲窗贡献 `W=w27p_win`、`V=v6e_win`。NOP 真 ⇒ `V = 49,815 − 2,537 = 47,278`（录制由 `nb7c=2,537` 反推 v6e=2,537 才有 100%）。
- `v6e ⊂ g3p` ⇒ `g3p_win ≥ 47,278` ⇒ `g3p_rec ≤ 51,603−47,278 = 4,325`（**g3p_rec/w27p_rec ≤0.96%**，因 `w27p_rec ≤ 495,684−47,278`）；stock-150 是 4.53/7.34/14.72%。
- `nelem=1,083,456`、历史最低 `w27p/nelem=0.382` ⇒ `w27p_rec≥413,880` ⇒ `W≤81,804`（且 ≥47,278）⇒ **`g3p_win/w27p_win ≥ 47,278/81,804 = 57.8%`**（stock-150 max 14.7%；g3thr-100 才 99.9%）。历史最高 0.624 不能套本轮（会让 w27p_rec=676k > 总 495,684）。
- 同池假设：`g3p/w27p≈10.41%` ⇒ 最多解释 `0.104×81,804 ≈ 8.5k`（≤18% 缺口）——**u240 的「≤~1.2 万」在「窗池≈录制池」前提下成立**。
- 若 V=47,278，则录制侧 v6e=2,537 → `v6e/Y1=2.2`（Y1=1151），stock-150 四轮为 27.7 / 39.9 / 43.3 / 75.7；同时录制 `w27p/Y1≈(495,684−W)/1151≈360–431`（历史 431–654，g3thr 364）略低但可接受，而 `v6e/w27p` 只有 ≤0.6%（总 10.05%）⇒ **录制本身变成极端离群**。反过来，若窗≈0，整轮所有比率都正常，只剩「NOP 未生效」一条。

**窗的时间边界**：u265 已证 `pre_hole` 不是 timestamp 时刻读、是脚本扫完 baseline+残差+旧包之后才读；U1 轮的 22:56:25 版 `pre_hole` 全 0（`live`=A pkg/B stock）⇒ 只能盖住 T 之前（T∈[22:56:25, 22:59:03]）；盲窗 `T→22:59:45` ≤ ~2.5 min（对照 g3thr：pre_hole 读 23:32:50→B 23:33:02 仅 12 s）。所以「窗=47k」还得在 ≤2.5 min 内让 gate 跑到约 10 s 等效工作量（录制 10 s 的 v6e 是 49,815）且池像 g3thr——**没有正证据**。

---

## 5. U1 结论

- **◆ 静态**：NOP 生效 ⇒ nb7c = v6e = 49,815（100%），v6fail = 0，nbb8 = 445,730。
- **◆ 回读**：0x714B78 = `1f2003d5` 在 site，跨越 A/B、录制、电源周期；两枚 hook 字 23:01:29 都在（`v6g_hooksite.log`）；无轮内回写。
- **◆ 计数**：实测 `nb7c=2,537`（5.09%）`v6fail=47,278`；恒等式闭合、无丢计数迹象；`v6fail` 是残差不是直计。
- **○ 机制**：与「NOP 生效」不相容。**计数判定 = NOP 未生效（或未大面积生效）**；但机制未定。唯一结构上可行的出路是 A→B 盲窗（需极端池，且录制端要变成离群），**无正证据**。
- **措辞**：**U1 = 未决（计数否定 · 机制○）**。不要写「v6 门已拆 / 已旁路」；不要把 `v6fail=47,278` 当 taken 实测；不要把 `main 1093/1151`（全 code1 弱 main）、`u32 valid 733`、`S74=48,016` 归因给 NOP（hc 轮 nb7c 2,898、valid 727 没有 main；`main 1093` 的 `S74=48016>AC=42081→clamp→D0=42083` 是另一个问题）。

---

## 6. 可证伪判据（若再上机怎么测）

> 目标：把「NOP 生效 vs 未生效 vs 混窗」一次分开。**判据先写死**；不要只看 `conclusion`/`codes`。带 `v6gate_skip` 的 round 一律 **`--flags 1`**；写后回读 `0x41d14ab78=1f2003d5`；同 boot 只加 U1 一个变量。

### T1（决定性 · 最小改动）— **同批 A 双计数**：v6e + nb7c 同一次安装

- **做法**：复用**已存在并已上机验证的 `v95cg`**——它的 **batch A = `y1, w27p, g3p, vap, vcp, v6e, nb7c`**（`build_v95cg.json`：v6e=`0x714B6C`、nb7c=`0x714B7C`，**同一批 A**；3 批 A/B/C，probe_hash `44e821ab…`）。流程：冷启动 → S6（361 A/B→T0→A0→SDM18_8E→NOP-1→NOP-2）→ **v6gate_skip**（readback=NOP）→ v95cg A→B→C（各 DONE/APPLIED 正常，回读 6C/7C hook）→ 电源周期 → 60p 10 s 录 → 电源周期 → 服务 → `read_v95cg.py`。**（或者更省：做 2 站 v6e+nb7c 同批的小包。）** ⚠ v95cg 上次上机是 g3thr-100 栈（12-17）；stock-150 下计数器照常（这只是读数大小不同），但 `read_v95cg.py` 的 verdict 文案阈值别当判据——只看 `v6e`/`nb7c` 两个字段。
- **判据**（看 A 批的 `v6e`、`nb7c`；用 h1−h0 的 delta 更干净）：
  - **`nb7c/v6e ≥ 0.90`（≈100%）⇒ NOP 生效**：上次 5.09% 是 A→B 混窗/操作伪影；可接着做 `v6gate_skip + g3thr_100`（see T5）。
  - **`nb7c/v6e ≤ 0.10`（仍 ~5%）⇒ NOP 未生效**（同批仍不合流 → 混窗被排除，机制问题坐实）。
  - 中间值（0.1–0.9）⇒ 部分生效/计数异常，按 T3 拆。
- 为什么决定性：**同批 ⇒ v6e 与 nb7c 同一时间窗、同一行为段**，A→B 混窗不可能；且它同时是「U1 生效性」和「v95nx 旧 5.09% 是不是窗」的一枪两判。

### T2（不换探针 · 判混窗）— **三点洞快照**

- 仍用 v95nx 的 A/B 结构；**A 装完（DONE 后立刻）读一次 512B 洞 hA**；**B 装前再读一次（记时刻）hB**（= 现成的 `pre_hole`，但必须记实际读时刻，或手动读）；录后读 hC；同时保留 read JSON。
- 判据：`v6e_win = hB.v6e − hA.v6e`；`v6e_rec = hC.v6e − hB.v6e`；`nb7c_rec = hC.nb7c`（B 之后才有）。
  - **NOP 生效 / 窗是伪影**：`v6e_win` 应 ≈47,278（≈全部 v6e），`v6e_rec ≈ nb7c_rec ≈2.5k`。
  - **NOP 未生效（窗≈0）**：`v6e_win` 小；`v6e_rec` 仍 ≈49k ≫ `nb7c_rec` 2.5k。
- 不用换探针、不增加代码；唯一要求是**记录 hA/hB 的实际读时刻**（u265：`timestamp` 不是 `pre_hole` 读时刻）。

### T3（直计「到站 / taken」）— 把 NOP 站换成计数 trampoline、或加 0x714B70 站

- 把 `0x714B78` 的 NOP 换成 `b cave`（cave：计 `v6e→78` 到站数 → `b 0x714B7C`，等价于 NOP 的 fallthrough）；**同时**保留 0x714B6C 的 v6e、0x714B7C 的 nb7c。或只在 `0x714B70` 加 1 站（"到 v6 门口"数，应=v6e）。
- 判据（`hit78` vs `v6e`=49,815 / `nb7c`=2,537）：
  - `hit78 ≈ v6e` 且 `nb7c ≈ hit78` ⇒ 到站→7C 全通（NOP 语义成立）→ 5.09% 只能是窗伪影；
  - `hit78 ≈ v6e` 但 `nb7c ≪ hit78` ⇒ **0x714B7C 的 nb7c 计数/写点有鬼**；
  - `hit78 ≈ nb7c ≪ v6e` ⇒ 多数 v6e 根本不到 78（v6e 计数/入边有鬼）；
  - `hit78 = 0`（或 ≪）且 `v6e>0` ⇒ 78 站「补不上」→ 取指/流异常（硬件级），转 F 方向。
- **另一个单站直计：`0x714BB8` fail sink**。live sp6c=0 时 nbb8 四项都从 BB8 出（G3 的 `b.hs` + `0x714ABB4` fallthrough；vA/vC 的 `b.hs`；v6 的 `b.ls`；唯一不经 BB8 的 0x714BC4 是 sp6c≠0 支）。⇒ **BB8 命中数 == nbb8**：NOP 生效应 = 445,730；NOP 未生效 = 493,008（差 47,278 ≈ 9.6%）。加 1 站在 `0x714BB8` 即可一枪判。

### T4（行为/归因）— 无探针行为轮 + **同 boot 直读 S**

- 复做 P0-1（S6 + v6gate_skip，**不装 v95nx**），并在**同一 boot** 正常模式回读 `S+0x78/S+0x74/S+0xB0/S+0xD0/S+0xA8/S+0xAC/S+0x98`（上一回读到的是 `0x388310` 复位态，不算数）。
- 判据：若出现 `S78=1`（main）+ `S74=48,016>AC` → `D0=42,083`→顶 AC 的行为，与 v6gate 轮一致 ⇒ 行为侧支持「NOP 有作用」；若与无 NOP 的 stock 行为无区别 ⇒ 行为侧也不支持。

### T5（T1 判「生效」后才做）— `v6gate_skip + g3thr_100`

- 单变量叠在 g3thr 基线上（`g3thr100_read_60p_rec.json`：v6e=166,930、nb7c=70,414、nb7c/v6e=42.18%）：
  - 生效 ⇒ `nb7c → v6e = 166,930`（~2.37×）、`v6fail→0`、`u32 valid` 看涨、盯 `S74` 是否再越 AC；
  - 未生效 ⇒ nb7c 仍 ≈70,414（25.58% w27p）。
- 先别投（U1 未清，两变量；先 T1/T2/T3）。

### 不投 / 不判

- ❌ 再读 0x714B78（5 次回读已经足够；再读不会回答 U1）。
- ❌ 拿 `v6fail=47,278` 当 taken；拿 `main 1093` 当 NOP 生效；拿 5.09% 当「天然不可能」。
- ❌ 改 `0x714B74 cmp`、`0x714B20` 早 v6 门、`0x714B88` w11、`0x714BB8` 其它入边、x4/sp70/sp74。
- ⚠ 旧 `stage_v95nx.json`（现盘 = g3thr 轮）不要当 U1 轮证据。

---

## 7. 复算（离线可跑）

```bash
cd <workdir> && PY=.venv-mac/bin/python

# (1) 修正后的 v6gate 读数
$PY - <<'EOF'
import json
d=json.load(open('work/round11/v95nx_corrected/v6gate_skip_read_60p_rec_corrected.json'))
g=d['analysis']['gate']['total']; f=d['fields']
print('v6e',g['v6e'],'nb7c',g['nb7c'],'v6fail',g['v6fail'],'nbb8',g['nbb8'])
print('dfail',f['dfail_0'],'tfail(v6e-dfail)',f['v6e_0']-f['dfail_0'])
print('ratio nb7c/v6e',f['nb7c_0']/f['v6e_0']*100,'gap',f['v6e_0']-f['nb7c_0'])
print('ids: vcp-patb-v6e',f['vcp_0']-f['patb_0']-f['v6e_0'],
      '| w27p-patb-nb7c',f['w27p_0']+f['w27p_1']-f['patb_0']-f['nb7c_0'],
      '| g3fail+...',(f['w27p_0']+f['w27p_1']-f['g3p_0'])+(f['g3p_0']-f['vap_0'])+(f['vap_0']-f['vcp_0'])+(f['v6e_0']-f['nb7c_0']))
print('if NOP: nb7c',f['v6e_0'],'nbb8',(f['w27p_0']+f['w27p_1']-f['patb_0']-f['v6e_0']))
EOF

# (2) NOP 5 时点 / hook 字（读日志）
grep -l 1f2003d5 work/round11/v6g_{done,nxA,nxB,nxB2,post}.log
cat work/round11/v6g_hooksite.log

# (3) 静态：0x714B78 = b.ls 0x714BB8；NOP 后下一跳 0x714B7C
$PY - <<'EOF'
from capstone import *
md=Cs(CS_ARCH_ARM64,CS_MODE_ARM)
for w in (0x54000209, 0xD503201F):
    for i in md.disasm(w.to_bytes(4,'little'), 0x11D14AB78):
        print(i.mnemonic, i.op_str)
EOF
```
（全镜像 branch xref 的复算脚本见 `v6gate_result_analyze.md` §7；本次复核同结果：0x714B70/74/78 直接入边 0；0x714B7C 只有 0x714B68/0x714C44 + 78 fallthrough。）

---

## 8. 关键地址/数字速查

| 项 | 值 |
|---|---|
| NOP 站 | file `0x714B78` / VA `0x11D14AB78` / PA `0x41D14AB78`：`09020054`(b.ls `#0x11D14ABB8`) → `1f2003d5`(NOP) |
| v6e 站 | `0x714B6C` stock `270c4079`(ldrh w7,[x1,#6]) → hook `17e3b7aa` → cave+0x114 (`0x11ca38a14`) |
| nb7c 站 | `0x714B7C` stock `0f280079`(strh w15,[x0,#0x14]) → hook `17e3b7ba` → cave+0x164 (`0x11ca38a64`) |
| cave | VA `0x11CA38900`（file 0x2900，872B；`cave_ok=true`） |
| 洞 | VA `0x11A017800`；v6e=+0x28；nb7c=+0x38 |
| 入边 | 0x714B6C: 0x714C20 b.ls + 0x714B68 fallthrough；0x714B7C: 0x714B68 cbnz(sp6c≠0) + 0x714C44 b.hs(sp6c≠0) + 0x714B78 fallthrough |
| x4 live | sp70=1, sp68=150, sp74=150, sp78=1, w11=0, sp6c=0（`pb_read_60p_rec.json`） |
| 期望（NOP 生效） | nb7c 49,815；v6fail 0；nbb8 445,730；nb7c/w27p 10.05% |
| 实测 | v6e 49,815 / nb7c 2,537（5.09%）/ v6fail 47,278 / nbb8 493,008；valid 733；main 1093/1151 全 code1 |
| 对照 | stock-150: nb7c/v6e 0.09 / 1.70 / 5.71 / 5.09%；g3thr-100: 42.18%；v95cg(h1−h0): 53.06% |
| 读回时点 | 22:53:44 / 22:56:24 / 22:59:03 / 22:59:45 / 23:01:20（均 1f2003d5）；23:24 g3_start = stock（另 boot） |

*本文件仅复核 v6gate U1；未改其它文件；未连相机。*
