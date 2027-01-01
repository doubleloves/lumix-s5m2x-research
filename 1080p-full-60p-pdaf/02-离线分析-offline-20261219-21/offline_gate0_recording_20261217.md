# round11 · 离线专题：录制中 GATE=0（v95cg 22:36–22:39）、旧 w27p 窗勘误、录制期候选来源

> 2026-12-17｜子代理 `gate0-recording`｜**全程只读离线**：未连相机、未跑 stage/apply、未写 NAND；只新建本文件。
> 只读输入：`work/round11/{cg60e_rec_only_h1.json, cg60e_rec_only2_h1.json, cg60e_console_h0/h1.json, pdmulti_60p_cg60e.txt, pdmulti_60p_v6open*.txt, cg_read_h0/h1.json, cg30_console_h0/h1.json, eep_v6_nx_read_60p_rec.json, nx_read_60p_rec.json, nx_read_60p_highcontrast.json, v6gate_skip_read_60p_rec.json, g3thr100_read_60p_rec.json, v95nx_corrected/*}`、`work/s9port/probe/v95cg/{NOTES.md, README_v95cg.md}`、`work/s9port/probe/v95nx/{README_v95nx.md, stage_v95nx.py, read_v95nx.py}`、`work/round11/{af_flow_full.md, gate_loss_semantics.md, grid_4119_4113.md, offline_element_supply_20261217.md, offline_v6open_analysis_20261217.md, offline_synthesis_20261217.md, offline_block1_source_20261217.md, offline_s78_code2_reconcile_20261217.md, offline_u32_relax_whatif_20261217.md, offline_s16_magnitude_20261217.md, cg_probe_plan.md}`、旧主会话转录 `~/.dsh/sessions/.../session-23537d36-…jsonl`（12-16 22:0x–23:3x、12-17 12:21–12:57）与 `session-99ed6388-…jsonl`（12-17 13:53 起，含 15:22 30p、22:19–22:41 新窗）；以及并行的 `offline_record_table_20261217.md`、`offline_main1_vs_main2_20261217.md`（22:57，已对齐）。
> 地址口径：`file` = `work/compress_pr_app.bin` 偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`；`S=0x1_15C893D8`，`R=[S+0xC0]`（环槽），`P_obj=R+0x61D0`，`block0=P_obj+0xB0=R+0x6280`。
> 证据级：**◆** 直读/逐指令/算术闭合｜**◇** 推断（有多条同向证据）｜**○** 待证。

---

## 0. 一页纸（先看这 18 条）

**A. 录制时 GATE=0 是真的，而且不是探针坏了**

1. **◆ 两次「录制中清零→8 s→读」窗口，7 个门站全 0**（`cg60e_rec_only_h1.json`、`cg60e_rec_only2_h1.json`）：`w27p=g3p=vap=vcp=v6e=patb=nb7c=0`，两次都是。同一份 512 B 洞里，**下游站却非 0**：Y1=420/421、e390=480/481、`scan_total`=81480/81674、`pick`=1680/1684；#1 还有 `accept=5460、pick_nn=420、s16=420、call=420`。
   → 探针装好、B/C 批在跑、洞读到的是活数据；**只有「PBLM 元素环节」是 0**。不是 probe 失联。
2. **◆ 录制 8 s 的 Y1/e390 速率**：420/8=**52.5 Y1/s**、480/8=**60.0 e390/s**（#2：52.6 / 60.1）。**e390 就是帧数**（60 fps×8 s=480；混合窗 24.55 s×60=1473≈1476）。Y1/e390=0.875（#1）/0.875（#2）。
3. **◆ 110 s 混合窗可被精确拆成「preview 只产元素、录制只跑 AF 评估」两段**（`cg60e_console_h1`，`pdmulti_60p_cg60e.txt`，50 ms×2200）：
   - eSM 46（0x2e）：samples 0–540 + 1032–2199 = 1707（**85.35 s**）；eSM 42（0x2a）：541–1031 = 491（**24.55 s**，=录制段）。
   - 录制 24.55 s×60=1473 ≈ `e390`=1476；24.55×52.3≈1283=`Y1`；→ **Y1/e390 全部来自录制段，preview 段 Y1/e390≈0**。
   - 而 `w27p`（delta 17,162,477）只能来自 preview（201,084/s）；录制段 w27p=0（由上条 rec-only 直接测）。
   ⇒ **「元素生产」与「AF 评估/候选消费」在时间上是分开的**：preview（eSM46）开 PBLM，录制（eSM42）跑 Y1/scan/pick。
4. **◆ 机制（静态+读数）**：PBLM 元素循环（`0x714820`，w27p 站 `0x714AE4`）只被 `0x713580` 调（唯一 BL `0x714444`）；`0x713580` 是 iefw_pblm 任务（`0x715D28/DA8/E28`）在 `0x714670` 发 DTQ 后被唤醒。job 由 AF 请求 `0x37B240`（视频帧任务 `0x939F40@0x93A0E0`；静照 `0x38A5BC`）→ `0x849740` → `0x8BC0D0` 组 0x260 job。**只有通过 PD 产品/plan 门（`pblm_pas 0x7F1B60`，唯一 caller `0x896D00@0x896FF8`；以及 `0x7F26F0` layerA）的请求才有 PD 产品**：过门要 SDM+0x8E≠0 且 `f0c=+0xA2、d1=+0xA4、f28=+0xB0、d2=+0xB2` 非 0 且 f0c==f28 ∧ d1==d2。
   - **eSM46→T0[46]=10→SDM10(h1v3)**：f0c/f28=4/4、d1/d2=1/1 → 过 → f_entry/product → PBLM 元素。
   - **eSM42→T0[42]=18→SDM18(h2v2)**：f0c=f28=out1[3]=out2[3]=**0** → 不过（`SDM18+0x8E=1` 也只能过 `0x7F1BB4` 首门，随后在 `0x7F1BF8` f0c==0 处 log 0xAF 返回）；layerA 也因 f0c/f28=0 清 flags → **无 product / 无 f_entry → 无新 PBLM 元素**。
   - 旧 prov 直接读数同向：PB 入口 n=10743（SDM10=897=8.3%、**SDM18=0**）；PBP pass=2547（SDM10）；FE=2521（**SDM10=883、SDM18=0、eSM=46**），`H1V3_ONLY_FRESH`（`prov_read_60p.json`）。
   - **OEM 实测**：`eSM 0x4172BDBC4`（=cam+0x17E4，C 槽）在 `pdmulti_60p_cg60e.txt` 里：录制段 **491/491=42（0x2a）**；preview/收尾 **1707=46（0x2e）**。→「录制时 eSM42」成立。
5. **◆ 旧 60p 窗的 w27p 不是「60p 录制」的账**（这是本轮最重要的勘误；见 §3）：
   - 所有旧 60p 窗都没有「录制开始才清零」：v95nx 的洞从**拔电池冷启动**起就零，之后装 probe/装补丁/多次按快门/开机→菜单→preview→录 10 s→停止→开机→服务模式→读，**整段 10–12 分钟都算进读数**；cg 是 h0（装完立刻读）→ 开机→preview→录→开机→服务→h1，**h0→h1=50 s 也含 preview**。**没有任何旧窗在录制中清零过**。
   - 新测：录制段 w27p=0（2/2）。⇒ 旧窗 w27p（484k/564k/1196k/495k/275k）只能来自 **preview/空闲/装机的 eSM46 段**。
   - **「w27p/Y1 463–568 是 60p 录制」的旧结论要勘误**：它们是「w27p 分子来自 preview、Y1 分母主要来自录制」的**混窗比值**，不能当 60p 录制供给，也不能拿去和 30p 的 10,201 比出「22×」。派生量（w27p/s、calls/Y1、请求份额 7.6–10% 解释 22× 等）都建立在它上面。
   - 反证：旧窗的 e390/Y1 也说明它们不是 10 s：cg `e390=1205`→**20.1 s@60fps**（实际录制只 10 s）；按 Y1/e390≈0.872 反推，v95nx 各窗 e390 相当于 **14.5–29.6 s** 的 60 fps 帧循环（§3.1 表）。
6. **◆ 新发现：`nx_read_60p_highcontrast.json`（hc）是累计窗（= eep_v6 + hc 第二轮），不是独立窗**：eep 读完后**没有冷启动、没有清洞、没有重装**（转录：「不用重装：v95nx 还在 DRAM 里…关机再开→…录 10 秒→…」），hc 读回后**所有计数/直方图都 ≥ eep**（只有 last 类字段变小）。
   - hc − eep（真正的「高对比第二轮」）= **w27p 632,466；Y1 835（w27p/Y1=757.4）；g3p 12,786（g3fail 98.0%）；vcp 11,072；v6e 11,065；patb 7；nb7c 2,222**；`inv` 410,726。
   - 因此「hc 1,196,777 / 1829 = 654」不能当独立窗；「hc g3fail 95.47%」应改 **98.0%**。
7. **◆ 录制期候选只能来自持久表**：`0x380560` 的扫描循环（`0x3806EC`）读两个东西：record 表 `R+8+16·(0x30B·arg10+idx)` 的 `record+0xC`（score，`0x3806EC`），以及 `block(arg10)+0x628` 的 u32（`0x380708`；`arg10=0` 时=block0+0x628=R+0x68A8）。
   - `w27p=0` ⇒ 这一窗没有新的 stage B；**u32 表 / s16 表 / record 表都是上一次成功填表留下的旧值**。
   - `u32` 写者 = stage B valid 路径 `0x37AB6C..`（`cmp w6,#0xC7` 后按 w6 分 0/1/2 写 `block+0x628+4·idx`；invalid 路径 `0x37A7EC` 写 `s16=0x7FFF`、`0x37A804` 写 `u32=3`）；stage B/C 的唯一 BL caller 是 `0x37B02C`（`0x37AF10` 冷完成路径），即**只有新的 PBLM DTO 到了才重建**。
   - record 表 `record+0xC` 由 `0x37C400` fill（唯一 caller `0x37DCD0` commit ← `0x377c18`）写：每次**先 reset 全部 779×2 条**（score=`0x00FF`、base=`0xFF800000`），再只对 ROI 行且 `s16≠0x7FFF` 的格写 score 0..60；**未 fill 的初值= `0x00FF`=255**（旧文写 0xFF00 是字节序误；record 表从不出现 0x7FFF）。⇒ **record 表 = 最近一次 fill 的 s16 快照**；fill 只在「新 snapshot key（`P_cur+0xAC` 变化）commit」时跑，不是每 Y1/每帧。
8. **◇ 候选来源：`accept=13/Y1` 的 13 个 filled 格，来自开录前最近一次 commit/fill 的 s16 快照**。`0x37C400` fill 每次 reset 全表后只写「s16 有效的 ROI 行格」；#1 的 13 个 filled 在 420 拍里恒定（8 s 内没有新 fill，与 GATE=0 自洽）。cg60e preview 的 `nb7c=26` 给了数字巧合 **26÷2=13=accept/Y1**（26 个 plane0-valid 元素落 13 格、每格 2 phase）；**fill 只要看到 13 个 s16 有效格就能给出 #1 的 13/Y1**。这个「最近一次 fill 的时点/因果」是 **◇**（与 `offline_record_table_20261217.md`、`offline_main1_vs_main2_20261217.md` 的主解释 S1 一致）；更早的 30p golden（15:22）或 G3=100 窗是次选。判别读 `[S+0xC0]`、`0x37C400` fill 计数、record score 直读（§6.2）。
9. **◆ #1 vs #2 的差别不在 GATE，在 record 表**：两次 Y1/e390/scan 几乎一致（420 vs 421；480 vs 481；81480 vs 81674=194.0/Y1，两次相同）；#1 `skip_score 93.3% + accept 5460(6.7%) + skip_u32 0`；#2 `skip_score 100% + accept 0`（`record+0xC>0x3C` 全拒，连 u32 门都没到）。下游：`pick_nn 420→0、pick_null 1260→1684、s16 420→0、call 420→0`，state 0→8、s78 0→5。
10. **◇ 扫描的「格数」不是 779**：`0x380560` 扫的是 zone 矩形 `(b0,b1,b2,b3)` 的格（`idx=(b1+row)·41+(b0+col)`，b2/b3 决定步长 1/2/3 与 1/2）；779=41×19 只是全图上界。本两窗 `scan_total/Y1=194.0`（cg60e 混合窗也是 194.0/Y1），`pick/Y1=4.0`（1680/420、1684/421）→ 每 pick 平均 ~48.5 格；**不是「779 格 × calls」**。
11. **◇ G3=100 在 preview 的 what-if**：cg60e preview（G3=150）`w27p 17.16M → g3p 39`。按 G3=100 旧窗（cg：g3p 99.63%）外推 → g3p≈17.0M；v6 已开（x4[0x0C]=4）下 nb7c≈v6e=vcp−patb；**按 cg 的 g3p→nb7c=26.4% 得 nb7c≈4.5M；按 cg60e preview 的 g3p→vcp 95%、patb 28% 得 ~9–14M**（量级 10^6–10^7）。
   但 **u32 墙仍在**：G3=100 旧窗的 valid 里 u32=2 占 98.1%（g3thr，u32≤1=612/31,842）～99.7%（sb，61/20,179）；cg 窗 accept=0 而 skip_u32=18.1%（83,978）→ **G3=100 能把 s16/u32/record 表「填起来」，但候选基本还是 tier2（u32=2），`0x38070C cmp #1` 会全拒**。
12. **◇ 要「填表」并把 accept 打出来，至少要一起动的门**：
    - **G3 150→100**（把 0.0002% 的 g3p 变成 ~99.6%）；**v6 门保持开**（x4[0x0C]=4；否则 G3=100 时 v6 又拦 ~58%，g3thr 窗 v6e 166,930→nb7c 70,414）；
    - **u32 中心门 `0x38070C cmp w0,#1`→`#2`**（PA `0x4_1CDB670C` `1f040071`→`1f080071`）→ accept≈skip_u32（cg 窗量级 83,978）；
    - **u32 LUT tier2 权重 1→2**（PA `0x4_1CDB4F94` `0100→0200`）**（须与上条同投）**，否则 tier2 每格 ≤1 分、5×3 窗典型 1.16 分 ≪ 8/30 → 只能 code4；
    - 只做 G3=100（+v6 开）→ 表能填、valid 多，但 **accept≈0~百级、main 只是 code1 弱 main（g3thr 窗 757/757 全 code1、u32≤1 612）**，不能 code0。
13. **◇ 30p golden 也要打折**：`cg30_console_h1` 的 h1−h0=31 s（零洞/ h0 15:22:20 → 录 15:22:48 → 读 15:22:51），`e390=475`=**15.8 s@30fps**（>10 s 录制）；30p 预览 eSM=46（`pdmulti_30p_stock.txt`：preview eSM46、录制 eSM34），且当时 361+T0+A0 使 eSM46→SDM10 同样产 PD。⇒ **10,201/Y1 不是「30p 10 s 录制」的纯数**，与 60p 的 22× 比较两边都被 preview 污染，**不能再用这个 22× 推因果**。
14. **○ 未决 #1**：录制时 PBLM 停在哪一级——(a) 根本没有 `0x37B240→0x849740→0x8BC0D0→0x714670` 的 job；(b) 有 job 但 GEO `0x713B54` 的 `count==W*H` 门／W/H=0 → 0 次元素循环；(c) job 有 0 行。**w27p=0 只说明 0x714AE4 没命中**；下一枪要在 `0x714670`/`0x713580`/`0x714820` 入口/`0x37B240` 计数（§6）。
15. **○ 未决 #2**：为什么 #1 的旧表还活着、#2 就 100% skip_score；以及「旧表」的确切时点（哪次 commit）。主解释（与 record-table/main1-vs-main2 一致）：#1 吃 preview 最后一次 fill 的 13 个 s16-valid 格（26÷2=13）；#2 前 preview 的一次新 fill 全 invalid；**未直读 `[S+0xC0]`/fill 计数** → 仍 ○。
16. **○ 未决 #3**：684/682/680 的「录制请求流 eSM46 7.6–10%」与新测 「录制期 w27p=0」有张力；需确认那几轮 T0[46] 是否=10、那几次「录制」是否纯录（可能只是不同配置/不同测量）；**不能拿旧 7.6–10% 去否定 rec-only=0**。
17. **○ 未决 #4**：`0x380560` 的 scan 194/Y1 为什么不等于 4×zone 格数（91/65 等旧值）；需同窗读 zone(b0..b3)/arg10/arg11。
18. **◆ 判据（最便宜的一枪，§6）**：同 8 s rec-only 窗加 4 个「是否提交」计数（`0x37B240`/`0x849740` 或 `0x8BC0D0`/`0x714670`/`0x713580` 入口）→ 区分「无 job」 vs 「有 job 0 元素」；再在 8 s 窗读 `T0[42]/T0[46]` 与 SDM 分类（或加 `pblm_pas` PB/PBA/PBP 三站）→ 证「eSM42→SDM18→f0c=0→无产品」。只有这两步过了，才谈 G3=100 的填表实验。

---

## 1. 「录制时 GATE=0」的证据

### 1.1 两次 rec-only 8 s 窗（`cg60e_rec_only_h1.json` / `cg60e_rec_only2_h1.json`）

操作（转录 22:36:38 / 22:39:03，`session-99ed6388…`）：**录制中**执行 `/tmp/pdwrite 0x41A017800 <512B 全 0> sync` → `time.sleep(8)` → `read_bytes(0x41A017800,512)` → 离线 `read_v95cg.py --raw … --cave-file …`。**没有 h0 差（h0_present=false）**——洞在录制中被清，读到的就是纯 8 s 录制窗。

| 字段 | #1 22:36 窗 | #2 22:39 窗 | 物理含义 |
|---|---:|---:|---|
| `y1_n` | 420 | 421 | 0x389AF0 命中（8 s×52.5） |
| `e390_n` | 480 | 481 | 0x389390 入口（=帧数，60/s） |
| `s78` 直方图 | **0:420**（main） | **5:421**（NULL→code5） | S+78 结果码 |
| `state` | 0:420 | 8:421 | PD 状态机 |
| `s98` | 3:420 | 3:421 | 状态阶段 |
| **`w27p`** | **0** | **0** | 0x714AE4（w27 过门元素数） |
| **`g3p` `vap` `vcp` `v6e` `patb` `nb7c`** | **全 0** | **全 0** | 6 个下游门 |
| `scan_total` | 81,480 | 81,674 | =skip_score+skip_u32+accept |
| `skip_score` | 76,020 (93.3%) | 81,674 (100%) | record+0xC>0x3C |
| `skip_u32` | 0 | 0 | u32>1 |
| `accept` | **5,460 (6.7%)** | 0 | 两滤都过→0x380714 |
| `pick_nn` / `pick_null` | 420 / 1,260 | 0 / 1,684 | 0x380978；4 次/Y1 |
| `code5` | 1,260 | 1,684 | 0x381904 |
| `n1a8_nn` / `n1a8_null` | 420 / 1,260 | 0 / 1,684 | W03.bit3=0 支 |
| `s16_n` | 420 | 0 | 0x381160 `bl 0x37DF60` |
| `call_n` | 420 | 0 | 0x389BE0 |
| `commit_n` | 0 | 0 | 0x383B40（写 ctx+560=9，cmd 提交计数；≠ ring commit 0x37DCD0） |
| `h0_present` | false | false | — |

**判读**：探针的 A（Y1/门）、B（SCAN/PICK/CODE5/N1A8）、C（e390/call/commit/s16）批都在工作（#1 的 s16/call 非 0；#2 的 skip_score 非 0）。**只有 7 个门站（PBLM 元素）是 0**。所以「GATE=0」不是读数丢失/探针没装。

另：`scan_total/Y1 = 81480/420 = 194.000`、`81674/421 = 194.000`；`pick/Y1=4.000`（两次）。⇒ 两次的 zone/几何完全一致；差别**只在 `record+0xC` 的第一道过滤器**。

### 1.2 110 s 混合窗（`cg60e_console_h1` + `pdmulti_60p_cg60e.txt`）的分解

- `pdmulti` 头部：`interval=50 count=2200 nf=32`；第 13 列地址 `0x4172BDBC4` = `cam+0x17E4` = **C 槽 eSM**（字段表见转录 22:30:59：`0x415C88FE8:w … 0x4172BDBC4:w …`，field idx 13 对应行第 14 列）。
- eSM 时间线（p[14]）：0–540 = 0x2e(46)；**541–1031 = 0x2a(42)（491 样本 = 24.55 s）**；1032–2199 = 0x2e(46)（1168 样本）。→ **eSM46 合计 1707 样本 = 85.35 s**，与「预览 85 s + 录 25 s」吻合。
- 同段状态：eSM42 段 `s78=5:482/6:9`、`state 8:460/0:17/4:14`、`s98=3:474`；eSM46 段 `s78=6`、`state=0`、`s98≈2/0`。→ 录制段就是 s78=5/state8 那段。
- 混合窗 delta（`cg60e_console_h1.analysis`，h1−h0，h0 `w27p=3123`）：`w27p=17,162,477`、`g3p=39`、`vap=39`、`vcp=37`、`v6e=26`、`patb=11`、`nb7c=26`、`Y1=1283`、`e390=1476`、`call=38`、`commit=38`、`s16=0`、`scan=248,902`、`skip_score=100%`、`accept=0`、`pick_null=5132`。
- 关键算术（◆）：
  - `e390=1476` ≈ **24.55 s×60 = 1473**（录制段帧数）；`Y1=1283` ≈ 24.55×52.3=1283（= rec-only 的 52.5/s）。→ **preview 段对 e390/Y1 贡献 ≈0**。
  - 若假设 preview 的 w27p 均匀：`17,162,477 / 85.35 s = 201,084/s`；录 24.55 s 若也有 w27p，则录段应 ~4.9M，但 rec-only 直接测到 **0** → 17.16M 全归 preview。**「w27p 与 Y1 来自不同的时间段」**。
  - 例：`w27p/Y1 = 17,162,477/1283 = 13,376.8` —— 这个数没有物理意义（分子来自 85 s preview，分母来自 24.55 s 录制）。**旧窗的 463–568 同病**（§3）。
- 混合窗下游：`s78=5`（100%）、`state8`、`accept=0`、`skip_score=100%`、`pick_null=5132 → code5 5132`、`s16=0`、`call=38/commit=38`。→ 读回时（22:33:00）`accept` 仍 0：`nb7c=26` 还没成为可被 0x380560 扫到的 filled record（或还没发生 fill）。**但 #1（22:36）的 accept=13/Y1 的 13 个格，很可能就是这 26 个 nb7c 经 22:33→22:36 某次 preview fill 留下的**（26÷2=13，◇；§4.4）。#2 前又有一次 fill 把表写成 0 个 valid → skip_score 100%。

### 1.3 与 v6open4 的一致性

`pdmulti_60p_v6open4.txt`（22:26–22:28，110 s）：eSM 段 = 0–225 eSM46（11.3 s）→ **226–785 eSM42（560 样本=28.0 s；s78=5:553，state8:527）** → 786–2199 eSM46。同一样式：**eSM42/录制段 s78=5、state8**（当时无 v95cg 门账）。`v6open`（20:40 run1，main 97.5%）那段 eSM 列=0（当时字段表不同），不能直接对。

---

## 2. 为什么：eSM42→SDM18 无 PD → PBLM 元素不跑

### 2.1 触发链（谁调谁，◆ 静态）

```
AF 请求（每请求，视频帧任务 0x939F40 @0x93A0E0 bl 0x37B240；静照 0x38A5BC）
  0x37B240  组 0xDC 描述符（EEP x4 门记录 + desc）
   ├─ 0x37B59C bl 0x849740   （desc→job）
   └─ 0x8BC0D0               （memset DTO 0xE2B0；组 job 0x260）
        └─ 0x714670          发 RTOS DTQ（0x9B/0xDE/0x10F）
             └─ iefw_pblm 任务 0x715CC0/40/C0 → 0x715D28 / 0x715DA8 / 0x715E28
                  └─ 0x713580    （唯一 BL 到 0x714820 的点：0x714444）
                       └─ 0x714820  ← 6 级门 + ELEM 循环（w27p 站 0x714AE4 在内）
                            └─ 0x714C50 → DTO 0x17180180+idx·0xE2B0
                                 └─ 0x8A0F10 → 0x849700 → 0x37AF10（完成回调）
                                      ├─ 冷(status==0): memcpy DTO→PD_CTX[idx]+8 → 0x379AE0（stage B/C）
                                      └─ 热: 只改 status
```
- 0x714820 的唯一 BL 调用者 = `0x714444`（在 0x713580 内）◆。
- 0x713580 的 3 个 BL 调用者 = `0x715D28/0x715DA8/0x715E28`（三个 iefw_pblm 任务）◆。
- `0x37B240` 的 BL 调用者 = `0x93A0E0`（视频 `0x939F40` 帧任务）与 `0x38A5BC`（静照 `0x38A4E0`）◆。
- `0x379AE0` 的唯一 BL 调用者 = `0x37B02C`（在 `0x37AF10` 冷路径内）◆ ⇒ **stage B 的 s16/u32 表、bit 表只在「新的 PBLM DTO 冷完成」时被重写**。

### 2.2 过门条件（为什么 SDM10 有、SDM18 没有）

**计划/产品门 `pblm_pas 0x7F1B60`**（唯一 caller `0x896D00@0x896FF8`，`0x896D00` 的 6 个 caller：`0x8AC5F0/0x8ACEC0/0x8B6288/0x8B7574/0x8B7F38/0x8CB410`）：
- `0x7F1BB4 ldrb w0,[sp,#0xa7]` = SDM+0x8E；`0x7F1BB8 cbz → 0x7F1BD0` 早退；
- `0x7F1BF8 ldrh w0,[sp,#0xb8]` = **f0c=u16[SDM+0xA2]**；`cbz → 0x7F1C3C` log **0xAF** 返回；
- 随后还要 `+0xA4(d1)≠0、+0xB0(f28)≠0、+0xB2(d2)≠0` 且 `f0c==f28 ∧ d1==d2`（`0x7F1C18`），过才到 `0x7F1C54`（PBP pass）。
- **SDM18**：`+0x8A..+0x8F = 00 00 01 01 00 00`（+0x8E=0）；`f0c`(0xA2)=0、`d1`(0xA4)=0、`f28`(0xB0)=0、`d2`(0xB2)=0；`out1[3]/out2[3]=0`、`out1[5]/out2[5]/out1[6]/out2[6]=0`。
  - 装 `SDM18+0x8E=1` 后：过 `0x7F1BB4`，但 **`0x7F1BF8` f0c=0 必败**（log 0xAF）→ **无 plan**。
- **SDM10**（stock f0c=8/f28=13/d1=4/d2=8；361+T0 后 **4/4/1/1**；A0 后 out1[5]=6064/out1[6]=334/out2[6]=334）→ 过 `0x7F1C54`。
- 另一层：`g_write 0x89B560` → `0x7F26F0` layerA：**f0c==0 或 f28==0 ⇒ layerA=0（flags 被清）**，不出 record/0x120 产品（`h1v3_final_scope.md` §1.2）。SDM18 同样被此挡。

**旧 prov 读数（`prov_read_60p.json`，12-15/16，canonical A）**：`pb_n=10743`（`pb_n_sdm10=897`、`pb_n_sdm18=0`、other 9846）；`pbpass_n=2547`（SDM10）；`pbaf_n=0`、`pbb7_n=0`；`fe_n=2521`（`fe_n_sdm10=883`、`fe_n_sdm18=0`、`fe_esm=46`）；`gw_n=10770`（sdm10=897）。⇒ **PD 产品只来自 eSM46→T0[46]=10→SDM10 h1v3**。

### 2.3 eSM 证据（能不能说「录制时 eSM42 → SDM18 → 无 PD」）

- `pdmulti_60p_cg60e.txt`（50 ms×2200，同一次 110 s 窗）：`0x4172BDBC4` = **cam+0x17E4 = C 槽 eSM**：
  - **录制段（541–1031，24.55 s）**：**42（0x2a）491/491 = 100%**；
  - preview 前段（0–540）+ 后段（1032–2199）：**46（0x2e）1707/1707**。
- 同一文件 `0x415C20BD0` = **AFM/AF 模式字节**（`0x1_15C20BD0`，不是 SDM！）preview=0x00、录制=0x02；`0x415C20BD0` 的语义别混（`9ec_b8_deep.md`：录制=2、idle=4；`0x415C20BD0` 是 mode，不是 SDM）。
- 同 session 的 `cg60e_rec_only*` 两次（#1/#2）没采 pdmulti；但同 boot、同配置、无设置改动（用户 22:37:56「跟之前一样的啥都没动」）→ 录制段 eSM42 可迁移。
- **推理**：录制时 C 槽 eSM=42 → 该帧 `T0[42]=18` → `SDM18`（h2v2）→ `f0c=f28=0` → `pblm_pas` 不过 / layerA=0 → 无 f_entry/product → 无新 PBLM DTO → 无元素 → **w27p=0**。**这个链条的方向与静态/旧 prov 全部自洽**（◆ 静态 + ◆ eSM 读数 + ◆ rec-only 0）。
- **但要注意口径**：`cam+0x17E4`（C drive_info）与 `f_entry` 链的 eSM（prov 采到 46）是**两个源**（`offline_esm_rows_20261217.md`、`30p_vs_60p.md` §0-9）。所以不能把「C 槽 42」直接当「请求流 eSM=42」：应当说「**C 槽 42 ⇒ 消费侧 SDM18**；产数侧若同样没有 eSM46 请求（或该请求的 SDM 不足），则无 PD」。旧 684/682/680 的**请求流**录制窗 eSM46 7.6–10%（11–14 次/s）与此有张力（§2.4）。

### 2.4 还没钉死的一段（○，下一枪读）

1. **「ELEM 循环没到 w27p 站」的停止点**：是
   - (a) `0x37B240`/`0x849740`/`0x8BC0D0`/`0x714670` 没被调（无 job）；还是
   - (b) job 被提交、但 `0x713B54` 的 GEO `count==W*H` / W/H=0 或 `0x714820` 的入口未到（0 行）；还是
   - (c) `0x714A70` 跑 0 圈。
   现在只有 w27p=0；**没有区分**。需在 rec-only 8 s 里加 `0x714670`（发 DTQ）/`0x713580` 入口/`0x714820` 入口计数（§6）。
2. **684/682/680 的「录制请求流 eSM46 7.6–10%」**：那几轮（12-13）T0[46] 是 stock 7 还是 10？「录制」标签是否纯录？若那几轮确实在录制中也有 eSM46→SDM10 请求，则还应看到 w27p>0——与 rec-only=0 冲突。可能的解释：(i) 旧窗不是纯录制；(ii) eSM46 请求不必然走到 PBLM（T0[46]/SDM 配置不同，或该请求是 eSM46 但 SDM 被 `camera state`/`AF mode` 改了）；(iii) 新窗的 8 s 太短/被清零操作影响了 job 提交（但 #1/#2 两次、且 eSM42 段 24.55 s 的 cg60e 窗也 0）。**建议先用 §6 的 job 入口计数定 (a) vs (b)；若 job>0 而 w27p=0，则问题变成「0 元素」而不是「无 eSM46」。**
3. **T0[42]/T0[46] 及 SDM 分类**在同一 rec-only 8s 窗里没采；eSM42→SDM18 是「静态 + 旧读数」推的，不是本窗直接读的。可在 8 s 窗读 `T0[42]=0x4_1EAD48B8`、`T0[46]=0x4_1EAD48C8`（pdmulti 字段表里的 `0x41ead48b8/0x41ead48c8`；T0 表基址 `0x209E810`，每项 4 B）与 SDM body（SDM18 file `0x20C3960`、SDM10 file `0x20C3F60`）。

---

## 3. 旧 60p 窗 w27p 的勘误（本轮核心）

### 3.1 采样协议审计（转录逐条）

| 窗 | 读法 / 清零时点 | 读到时点 | 中间实际发生（转录） | 实际跨度 | 含 preview? |
|---|---|---|---|---|---:|---|
| **nx**（22:16） | v95nx（无 h0；洞从**拔电池冷启动**起零） | 22:16:35 | 冷启动 → 装桩/361/T0/A0/SDM18/NOP1/2 → v95nx A/B（22:0x–22:15）→ 录 10 s → 关机再开 → 服务 | 冷启动→读（~12 min，22:04→22:16） | **是** |
| **eep_v6**（22:32） | 同上（22:20:40 冷启动后零） | 22:32:50 | 冷启动 → 改 EEP / 装 6 项 / v95nx A/B（22:20–22:31）→ 22:31:15「录 10s」→ 用户 22:32:09 好了 | ~12 min | **是** |
| **hc**（22:47） | **未清零、未冷启动、未重装**（「不用重装：v95nx 还在 DRAM 里」） | 22:47:27 | 只 关机再开 → 高对比录 10 s → 关机再开 → 服务 | eep 读到 hc 读 = **+14.6 min**（累计） | **是（且= eep+新窗）** |
| **v6gate**（23:00） | 22:47:44 明确「请**拔电池**冷启动」→ 洞零 | 23:00:47 | 冷启动 → 6 项 + v6gate_skip + v95nx A/B → 录 10s | ~12.5 min | **是** |
| **g3thr**（23:33） | 23:24:25 前「冷启动」（site 回 old）→ 洞零 | 23:33:44 | 冷启动 → 6 项 + g3thr_100 + v95nx A/B → 录 10s | ~9.3 min | **是** |
| **cg**（12:57） | 12:56:04 h0 快照（装完 A/B/C 后）；h1−h0 | 12:56:54 | 电源周期→普通模式→FULL 16:9 59.94p→广域→录 10 s→停→电源周期→服务 | h0→h1 = **50 s** | **是** |
| **30p golden**（15:22） | 15:22:20 清洞 + h0；h1−h0 | 15:22:51 | h0 后 28 s 才开始录 30p；录 10 s | **31 s** | **是** |
| **cg60e console**（22:33） | h0 22:30:48（装 v95cg 后）；h1−h0 | 22:33:00 | 22:31:06 起 110 s 采样：preview 85 s + 录 24.55 s | **~132 s** | **是** |

**要点（◆ 转录+数据）**：
- **v95nx 没有 h0 减差**（`read_v95nx.py` 不读/不清洞：grep 无 zero/reset；`stage_v95nx.py` 只做 `pre_hole` 全零**校验**，不写 0）→ 洞从冷启动起累计，直到服务模式读。**所以 v95nx 的每个「10 s 窗」实际是冷启动→读的 9–12 分钟累计**。
- cg / 30p golden 有 h0 差，但 h0 是「装完探针立刻读」，之后仍含「开机→菜单→preview→10 s 录→开机→服务」整段。
- **没有任何一轮是「录制开始才清零」**；只有 22:36/22:39 两次 rec-only 是。

### 3.2 旧窗不是 10 s：用 e390/Y1 反推（◆/◇）

`e390`（0x389390 入口）在两次 rec-only 里 =8 s×60=480/481；在混合窗 =24.55 s×60≈1476 → **e390≈帧数**。`Y1/e390` 在四处一致：cg 1046/1205=0.868、混合 1283/1476=0.869、#1 420/480=0.875、#2 421/481=0.875。用 0.872 反推 v95nx 各窗的 e390、时长：

| 窗 | Y1 | e390（实测/反推） | 等效帧时长@60fps | 「10 s」? |
|---|---:|---:|---:|---|
| nx | 1545 | (1772 推) | **29.6 s** | ✗ |
| eep_v6 | 994 | (1140 推) | **19.0 s** | ✗ |
| hc（累计） | 1829 | (2097 推) | **35.0 s** | ✗（且= eep+hc） |
| hc−eep（增量） | 835 | (957 推) | **16.0 s** | ✗ |
| v6gate | 1151 | (1320 推) | **22.0 s** | ✗ |
| g3thr | 757 | (868 推) | **14.5 s** | ✗ |
| cg | 1046 | **1205 实** | **20.1 s** | ✗ |
| 30p golden | 401 | **475 实** | **15.8 s@30fps** | ✗ |
| 混合 cg60e | 1283 | **1476 实** | **24.6 s** | 24.55 s 录段，刚好 |
| rec #1/#2 | 420/421 | **480/481 实** | **8.0 s** | ✓ |

⇒ 旧「10 s 窗」实为 **14.5–29.6 s 的帧循环活动**（v95nx 还要加上非帧循环的整段 9–12 min 累计）。**Y1/s、w27p/s、每帧、job/Y1、calls/Y1 的旧表都要按此重算**。

### 3.3 `hc` 是累计窗（新发现，须单列勘误）

证据：
1. 转录 22:47:20：「**不用重装：v95nx 还在 DRAM 里**（eep_v6 被电源周期重载掉了，正好=干净基线 + v95nx）→ 请：关机再开 → …录 10 秒 → 立刻关机再开 → 服务…」→ **没有冷启动、没有清洞、没有 stage**。洞从 22:20:40 冷启动起未清。
2. 数据：对 `eep_v6`（22:32）与 `hc`（22:47）两份 corrected JSON 做逐字段相减，**所有计数/直方图都 hc ≥ eep**（只有 `last*`、`sd0` 4 个 last 字段因被覆盖而变小）；`hc−eep` 的 w27p 为 632,466、`nelem` 为 1,765,632=264×6688（整数 job 数）。
3. `nx`（22:16）比 eep 小 → eep 之前确有冷启动（22:20:40），所以 eep 本身是「干净」的；hc 才是累计。

`hc` 的修正表（corrected 口径；`*_0`=total、`w27p`=w27p_0+w27p_1）：

| 量 | eep_v6（22:32） | hc 读数（22:47） | **hc−eep（真·高对比窗）** | 备注 |
|---|---:|---:|---:|---|
| w27p | 564,311 | 1,196,777 | **632,466** | |
| Y1 (=Σs78h) | 994 | 1,829 | **835** | |
| w27p/Y1 | 567.7 | 654.3（错） | **757.4** | |
| g3p | 41,405 | 54,191 | **12,786** | G3=150 |
| g3fail % w27p | 92.66% | 95.47%（错） | **98.0%** | (632466−12786)/632466 |
| vap / vcp | 40,514 / 39,664 | 52,827 / 50,736 | **12,313 / 11,072** | |
| v6e | 39,649 | 50,714 | **11,065** | |
| patb | 15 | 22 | **7** | |
| nb7c | 676 | 2,898 | **2,222** | |
| u32h（0/1/2） | 5/82/54 | 311/287/129 | **306/205/75** | |
| inv | — | — | **410,726** | |
| s78h | 5:994 | 4:39, 5:1790 | **4:39, 5:796** | |

**影响**：`offline_g3_150_limit` / `offline_element_supply` 等把 hc 当独立窗的读数（1,196,777/1829/654）应标注/改正；凡用 hc 的均值/占比都要用增量或明确说明「含 eep_v6」。**hc 的 g3fail 不是 95.47%，是 98.0%（增量）**。

### 3.4 要勘误的旧结论（清单）

| 旧说法 | 判定 | 应改成 |
|---|---|---|
| 「w27p/Y1 463–568 是 **60p 录制**的元素供给」 | **✗ 混窗** | 分子来自 preview（eSM46/SDM10），分母主要来自录制；录制段 w27p=0（2/2 8 s）。**不能用**。 |
| 「60p 录制 22× 少于 30p = 10,201/Y1」 | **✗ 基准两边的窗都不纯** | 30p golden 同样含 ~28 s preview（e390 475=15.8 s@30fps）；60p 旧值混 preview；**22× 不能作因果量**。 |
| 「G3=150 在 60p 录制中拒 85–95% w27p」「v6 终门拒 88–95% g3p」「patb 35%/nb7c 26%」 | **✗ 都是 preview 的账** | 对预览（eSM46）成立；录制段 **GATE 全 0**（没有元素可拒）。 |
| 「w27p/s、w27p/帧、job/s、calls/Y1、p_w27」旧表（element_supply §1.3–1.5） | **✗ 分母按 10 s** | 实际窗 14.5–29.6 s（v95nx 更含冷启→读 9–12 min）；且分子是 preview。需按实际窗长 + 分段重算。 |
| 「请求份额 7.6–10% 解释 22×（10.1–13.1×）」 | **✗ 不成立** | 它建立在不纯的 w27p/Y1 上；且 684 的「请求流」≠ C 槽 eSM。 |
| 「hc = 1,196,777 / 1829 = 654 / G3fail 95.47%」 | **✗ 累计** | hc−eep：632,466 / 835 = 757.4；G3fail 98.0%。 |
| 「30p golden = 30p 10 s 录制基线（10,201/Y1）」 | **△ 含 preview** | 31 s h0→h1 窗，e390=475=15.8 s@30fps；30p preview eSM=46→SDM10（且当轮 T0[46]=10）也产 PD。**不能称纯录制**。 |
| 「录制 10 s」 | **△** | 旧窗实际帧循环 14.5–29.6 s（e390 反推）；且 v95nx 从冷启动起累计 9–12 min。 |
| 「eSM 42 ⇒ 无 PD / PBLM 不跑」 | **✓ 方向成立** | 但「录制时 eSM42」是 C 槽（cam+0x17E4）；请求侧/provenance 见 §2.2/§2.4；`0x415C20BD0` 是 AFM 不是 SDM。 |
| 「旧 60p 窗有 w27p=... 说明 G3 是录制主墙」 | **✗** | 录制没有 w27p；G3 是 **preview** 的墙。 |

**不推翻的**：cg 窗的 `scan_total=463,774 / skip_score 81.9% / skip_u32 18.1% / accept 0`、`state0/s98=3/s78=2` 等**下游**量仍有效（它们来自录制的 Y1/scan 部分）——但需注意它们对应 ~20 s 的帧循环（e390=1205），非纯 10 s。`cg` 的 h0 也含 `w27p=305,356 / accept=3241 / pick_nn=209`（装探针/服务模式期间），说明「表以前被填过」不是新事。

---

## 4. 录制期候选从哪来（GATE=0 但 accept=5460）

### 4.1 `0x380560`/`0x3806EC` 的 scan 循环遍历什么（◆ 逐指令 + 旧静态）

- 入口 `0x380560(x0=R, x1=…, x2=zone_record, w3=shape, x4…x7, 栈参数)`；`x25=x0=R`、`x26=x2`、`w21=w3`。**BL 调用者只有 2 个**：`0x381068`、`0x3818E8`（都在 `0x380FB0`/`0x381D90` 的候选选择侧）。
- 扫描范围（`0x3805DC–0x380638`）：
  - 列：`w1=b2`；`b2≤13→step1,ncol=b2`；`14≤b2≤20→step2,ncol=(b2+1)>>1`；`>20→step3,ncol=(b2+2)/3`；
  - 行：`b3≤9→step1,nrow=b3`；`b3>9→step2,nrow=(b3+1)>>1`；
  - 起点 `idx0=(b0+(b1+row)·41)`，随后列 `+col_step`、行 `+row_step`；`idx` 上限 41×19−1=778。
  - ⇒ **遍历的是 zone 矩形 `(b0,b1,b2,b3)` 里的格，不是固定 779 格**。779 只是全图上界。
- 每格（`0x3806DC–0x380714`）：
  1. `ldrh w2,[x1,#0x14]` = **record+0xC**（`x1=R+8+16·(0x30B·arg10+idx)`）；`cmp #0x3C; b.hi 0x3807D0` → **skip_score**；
  2. `ldr x3,[sp,#0xb0]`（=arg10·0x61B）；`x0= x3+idx`；`ldr x3,[sp,#0xa8]`（=R+0x6000）；`ldr w0,[x0+x3·4+#0x8A8]` → = **`R+0x68A8+4·(0x61B·arg10+idx)` = `block(arg10)+0x628+4·idx`**；`cmp #1; b.hi 0x3807D0` → **skip_u32**；
  3. 都过 → `0x380714` 插入 61 桶 / 节点 → **accept**（唯一插入路）。
- `arg10`：`0x381D90` args[0]=`0x1DF36CF8+0x14·[S+A4]` 的行；`[row+0xC]` 取为 arg10/arg11；本轮 `S+A4=0`（`sa4_h_0=420/1283`）→ **arg10=arg11=0** ⇒ record 表是 `R+8+16·idx` 那张 `0x30B` 格表，u32 是 **block0+0x628**（block1+0x628 只当 arg10=1）。
- 本两窗：`scan_total/Y1=194.0`、`pick/Y1=4.0` ⇒ 每 pick ≈48.5 格（远小于 779/4）。**旧 `n_u32=779×2×calls` 与 scan 不是一个量**（n_u32 是 stage-B 事件数；scan 是候选扫描格数）。

### 4.2 两个表的写者、刷新时机（◆）

| 表 | 位置（本窗 arg10=0） | 写者 | 何时刷新 |
|---|---|---|---|
| **u32[779]** | `block0+0x628`（=R+0x68A8） | **stage B**：valid 路径 `0x37AB6C..`（`cmp w6,#0xC7` → `w6≤0x9F→2`、`0x9F<w6≤0xC7→1`、`>0xC7→0`，写 `block+0x628+4·idx`）；invalid 路径 `0x37A7EC` 写 **s16=0x7FFF**、`0x37A804` 写 **u32=3** | 只在 **`0x379AE0`** 内；`0x379AE0` 唯一 BL caller `0x37B02C`（`0x37AF10` 冷完成 `status==0`）⇒ **只有新的 PBLM DTO 冷完成时**（S6 60p 平均 4.6–6 Hz） |
| **s16[779]** | `block0+0x10` | `0x37AB80`（valid）/`0x37A7EC`（invalid=0x7FFF） | 同上 |
| **record[779]×16B** | `R+8+16·(0x30B·arg10+idx)`；`record+0xC`=+0x14 | `0x37C400`（唯一 caller `0x37DCD0` commit ← `0x377c18`；每次**先 reset 全表** score=`0x00FF`/base=`0xFF800000`，再只对 ROI 行且 `s16≠0x7FFF` 的格写 0..60 的 **fill score**；未 fill=**0x00FF**） | **快照/commit**（`0x37DCD0`）时（≠ `commit_n` 0x383B40 的 cmd9 计数；#1/#2 的 commit_n=0 不能当 ring commit 的次数） |
| **bit 表[779]** | `block0+0x1254` | `0x379AE0` stage C（`0x37A2EC memset 0x30B` 后按 4-phase 重建） | 同 u32（冷 DTO） |
| **覆盖图** | `P+0x3188`（=`PD_CTX+0xDF86`） | `0x37DC50` snapshot memcpy | 快照时 |

→ **若没有新 PBLM（w27p=0 这一窗）：u32/s16/record 全部是旧值**；`0x380560` 的扫描就是在**读旧表**。**没有第三条来源**：`0x3806EC` 只读 record+0xC；`0x380708` 只读 block(arg10)+0x628；不含 eSM、不读 0x714 门。

### 4.3 #1 与 #2 的差别（只差 record 表）

- 两次 `scan_total/Y1` 都是 194.0、pick 都是 4/Y1、Y1/e390 相同 → 几何、zone、arg10 未变。
- #1：`score-pass=5,460 (6.7%)`、`skip_u32=0`、`accept=5,460`；`pick_nn=420`（1/Y1）、`pick_null=1,260`（3/Y1）、`s16_n=420`、`call=420`、`commit=0`。
- #2：`skip_score=81,674 (100%)`、`accept=0`、`pick_null=1,684`（4/Y1）、`s16=0`、`call=0`。
- 判读：`skip_score` 是 `record+0xC>0x3C`；**fill 写过必 ≤0x3C，>0x3C 只可能是未 fill 的 `0x00FF`** ⇒ **#2 的 81,674 次扫描全落在「本次 fill 时 s16=0x7FFF（或不在 ROI）」的 unfilled record 上**；**#1 的 5,460 次落在 13 个 filled 格上**（420×13），且这些格的 u32 全 ≤1（`skip_u32=0`）。
- 中间 1.5 分钟（#1 停录→#2 再录）发生的事：停录后 22:38:10 读到 `state=0 s78=6 s98=2 D0=9822(A8) B4=1 BF=21`（#1 期间 D0 从 ~41900 被驱到 9822）；再录 → state8/s78=5。**主解释（◇ 强）**：#2 前 preview 里又跑了一轮 PBLM→stage B→**新一次 commit/fill**，这次 fill 的 s16 全 invalid → 全表 reset 成 `0x00FF` → skip_score 100%。次选：`[S+0xC0]` 换到未 fill 的槽 / `0x37D310` re-init。**判别**：读 `[S+0xC0]`、record score 直读、`0x37C400` fill 计数。

### 4.4 「13 个 filled」的时点（与 record-table / main1-vs-main2 的读法一致，◇）

- cg60e 85 s preview（G3=150）总账 `g3p=39 → nb7c=26`。**26 个 plane0-valid 元素若落进 13 格（每格 2 phase 有效），正好是 13 个 s16≠0x7FFF 的格**，对应 `accept=13/Y1`×420（`26÷2=13`，数字巧合，◇ 未证）。`offline_record_table_20261217.md` §0-13 也单列了这个巧合。
- 但 **cg60e console 那 110 s 窗读回时（22:33:00）accept 仍=0** → 若 13 格来自 preview，必发生在 **22:33:00 之后、22:36:38 之前**（中间 ~3.5 min preview）的某次 commit/fill（新 snapshot 的 s16 里有 13 个 valid 格）。
- 两条候选：
  - **(S1) 主解释（◇ 强）**：preview 的**最后一次 fill** 留下的 13 个 s16-valid 格（`offline_record_table` / `offline_main1_vs_main2` 的 S1）；#1 8 s 内 GATE=0、无新 fill → 表冻结 → 每 Y1 恒 13 accept。**与 `nb7c=26` 的 26÷2=13 量级相符**。
  - **(S0) 次选**：更早的 30p golden（15:22，accept 19,751、pick_nn 839）或 G3=100 窗留下的旧 fill；或当前 `[S+0xC0]` 指向别的旧槽。
- **判别同一组量**：`[S+0xC0]`（槽号）、`R+0x14+16·idx` 的 score 直读（n≤0x3C 是否=13）、`0x37C400` 调用/fill 计数（#1 窗内应 0；22:33→22:36 间应 >0）、`[P_cur+0xAC]` 与 `*0x1_0FA3B424` 的 dedup key（`0x37DCE0–E8`）。`offline_record_table_20261217.md` §6 给了完整判据（S1/S2/S3 三分）。
- **含义**：lead 的「录制期候选来自上次 preview 的旧值」方向对了（持久表 = 最近一次 fill 的 s16 快照）；但「preview 的 G3=150 填表」**不必等到 G3=100**——26 个 nb7c 就可能够（13 格 × 420 拍 = 5460 accept）。**#1 的 main 不能归因于 G3=100**。#1 的 13 格具体来自哪一次 fill，仍 **○**。

---

## 5. 定量外推：G3=100 / u32 门放宽，能否在 preview 里把表填好

### 5.1 现行 preview 账（G3=150 + v6 门开，`cg60e_console_h1` delta，85.35 s）

`w27p 17,162,477 → g3fail 17,162,438 (99.9998%) → g3p 39 → vap 39 → vcp 37 → v6e 26 → nb7c 26`；`patb 11`；`v6fail=0`（v6 门开已证：nb7c=v6e）。SCAN 全在录制段（`skip_score 100%`、`accept 0`）。

⇒ **G3=150 下 preview 产 17M 元素，真正 valid 的只有 26 个（1.5×10⁻⁶）**。**注意：这 26 个并非「填不了表」**——#1 的 accept=13/Y1（=420×13）与 26÷2=13 相符：只要这 26 个 valid 元素落成 13 个 s16-valid 格，就足以让 #1 的 420 拍全 main（100%）。所以 **G3=150 的 preview 也能「填出」#1 的表**（◇）；「填表」不等于填满 779 格。**G3=100 的问题是「表能不能更稳/更多」，不是「有没有表」**。

### 5.2 若 preview 设 G3=100（+v6 开）

用旧 G3=100 窗（`cg`，v6 门闭）的分段率：`g3p/w27p=99.63%`；`vafail/g3p=8.46%`；`vcfail/g3p=6.81%`；`patb/g3p=35.1%`；`nb7c/g3p=26.4%`。
外推 17.16M 的 preview：

| 量 | 用 cg 旧比率 | 用 cg60e preview 自身（n=39）比率 | 说明 |
|---|---:|---:|---|
| g3p | 17.10M | 17.10M | G3=100≈全过 |
| vap | 15.65M | 39 (≈100%) | |
| vcp | 14.48M | ~37 (95%) | |
| v6e（=vcp−patb） | 8.49M | ~26 (70%) | |
| **nb7c（v6 开时=v6e）** | **≈8.5M** | **≈9–14M** | 旧 cg 的 nb7c=127,154 是 **v6 未开**；v6 开后额外放行 v6=1/2 的 → 上界 ~vcp−patb |
| valid（stage B） | ~0.3–1.9% of nb7c → 数万–数十万 | ○ | 见下 |

（量级 ◇：以 cg 窗的「G3 后比例」外推；场景/对比不同，区间 4–14M。）

### 5.3 u32 墙（G3=100 时 valid 的分布）

已知 G3=100（v6 未开）两窗：

| 窗 | valid | u32 hist [0,1,2] | u32≤1 | 备注 |
|---|---:|---|---:|---|
| g3thr 100 | 31,842 | 158 / 454 / 31,230 | **612 (1.92%)** | main 757/757 全 code1（弱） |
| sb（15:19） | 20,179 | 27 / 34 / 20,118 | **61 (0.30%)** | 99.70% tier2 |
| cg（G3=100，v6 闭） | ○（v95cg 无 u32 站） | — | **0（由 accept=0/skip_u32=83,978 推）** | scan 463,774：skip_score 81.9%、skip_u32 18.1%、accept 0 |

⇒ **G3=100 放开后，valid 里的 u32 仍以 tier2（2）为绝对多数**；`0x38070C cmp w0,#1` 会把绝大多数拒掉（`skip_u32`）。cg 窗的 accept=0 就是这一墙的直接读数。
⇒ 「G3=100 能填表」：**s16/u32/record 表会被大量写（valid 10^5–10^7 量级）**；**「填好的表」= u32≤1 的格只有 ~0.3–1.9%（10²–10⁴ 量级），候选不会多**（cg 窗直接 0；g3thr 窗 612→main 757 code1）。
⇒ 另：`0x380560` 还有 **5×3 popcount 门**（`0x380CE0/CE4 cmp #4`，W5C84/86=64）与 `0x380FB0` 的 **0.533 门**（≥8 码1 / ≥30 码0），都在 u32 之后；tier2 每格 1 分 → 典型 5×3 窗 1.16 分 → code4。

### 5.4 要「把表填好」并让 accept/main 出来，需要哪些门一起改（◇）

| 层 | 现状（G3=150） | 单独 G3=100 | 要填出可用的表（推荐组合） |
|---|---|---|---|
| G3（w16 门，0x714B04/0x714BAC 读 `mov #150`） | 99.9998% 拒（g3p 39/17M） | g3p 99.6%，valid 10^5–10^6 | **150→100**（`g3thr_100`；全局阈值，30p/静照也吃） |
| v6 终门（x4[0x0C]） | 已开（x4=4，nb7c=v6e） | 若未开：v6e 166,930→nb7c 70,414（42%） | **保持开**（当前 0x4_1CDB1458/14E8 = `mov #4`） |
| u32 中心门（`0x38070C cmp #1`） | （GATE=0，未到） | 多数 tier2 被拒；cg accept=0、skip_u32 18.1% | **1→2**：`0x4_1CDB670C` `1f040071`→`1f080071` → accept≈skip_u32（cg 量级 83,978/窗） |
| u32 LUT tier2 权重（`0x37EEF0` LUT {4,2,1,0} 的 tier2=1→2） | — | tier2 5×3 分数 ≤15、典型 1.16 → 只 code4 | **与上条同投**：`0x4_1CDB4F94` `0100→0200` → 弱 main（code1）才可能出现；**code0 仍≈0**（需 ≥30，2×15=30 只够满窗） |
| 5×3 分数门 `cmp #4` | — | — | 不动（thr=4 是设计值） |
| record+0xC（score≤60） | — | fill 先 reset 全表=0x00FF，再只写 valid；invalid 留 0x00FF | 不需改；「skip_score 100%」是 s16 invalid 的果 |
| stage-B 的 w6 分档（0xC7/0x9F） | — | 改它=全局重分档（把 tier2 叫 tier1） | **不投**（语义全局、非单变量） |
| G3 159 | — | sb 里 w6>159 仅 127 eval（0.048%） | 不投（语义对但量太少） |

**结论（◇）**：「G3=100 单独」→ **能大量填 s16/u32/record 表，但 u32≤1 少（~0.3–1.9%）、accept 0–10²、main 只弱 code1、无 code0**；「G3=100 + u32 门 1→2（+ tier2 LUT 1→2）」→ accept≈18% 扫描、弱 main 才有量。**「G3=100 且保持 v6 开」是前提**；**u32 门是必须一起改的第二道**；要 code0 还得动 LUT/阈值（旧 what-if：P1+P2 → sb 估计 ~14 code1、code0≈0）。所有这些都是**全局阈值**（preview+录制+30p/静照同吃），且 G3 是代码即刻读、改回后下一个请求即生效——**本报告只是定量推断，不建议直接上机**；若上机按 §6 单变量。

### 5.5 与 #1 的对照

- #1 的 `accept=13/Y1`（5460）与 cg60e preview 的 `nb7c=26` **量级吻合**（26÷2=13）→ **#1 的表很可能就是 G3=150 preview 的最后一次 fill 留下的 13 个 s16-valid 格**（`offline_record_table` / `offline_main1_vs_main2` 的 S1；◇）。⇒ **不能说「G3=150 preview 填不了表」**；也不能把 #1 的 main 归因于 G3=100。
- 那为什么还要谈 G3=100？因为 G3=150 的 26 nb7c 是 85 s 的**全部**（`g3p=39/17M`），留 13 格是「刚好够 #1」的极小值；一旦某次 preview 的 G3 池为 0（如 #2 前）就全空。**G3=100 是把 13 格变成 10^5–10^6 格、让表不再靠运气**。
- 判据不变：**冷启动 → G3=100 preview（读门账）→ 恢复 150 → 录制中清零 → 读 accept/s16/scan**；若 accept/Y1 从 13 升到很高（且 skip_u32 的出现符合 u32 门推断），则「G3=100 preview 填表→录制消费」成立；若 accept 仍 ~13，说明表被 G3=150 的后续 preview 重填/覆盖了（看 fill 计数/槽）。

---

## 6. 下一步：该读什么 / 该测什么（判据）

### 6.0 先统一口径（0 变量、纯离线）

- 在旧文档/README 标注：`w27p/Y1 463–568` 为**混窗**；`hc` 为**累计**（→ hc−eep）；`30p golden` 含 preview；旧「10 s」按 e390 反推实际 14.5–29.6 s；`v95nx` 窗从冷启动起累计 9–12 min。**重算所有派生表**（element_supply §1.3–1.5 的 w27p/s、job/s、calls/Y1；g3_150_limit 的 hc 行）。
- 明确 `0x415C20BD0`=AFM（mode）不是 SDM；SDM 用 SDM body/指针或 `f0c` 分类。

### 6.1 同 8 s rec-only 窗加 4 个「是否提交」计数（最便宜、区分 (a) vs (b)）

| 站 | 地址 | 期望（若「无 job」） | 若 >0 而 w27p=0 |
|---|---|---|---|
| `0x714670`（发 DTQ） | file 0x714670 | 0 | job 发了但 0x713580/元素没跑 → 查 DTQ/任务唤醒 |
| `0x713580` 入口 | file 0x713580 | 0 | 任务跑了但 GEO/入口前退 |
| `0x714820` 入口 | file 0x714820 | 0 | 任务跑、组 0 行/门退 |
| `0x37B240` / `0x849740` / `0x8BC0D0` | file 0x37B240 等 | 看请求是否发 | 请求有→产品/plan 被 pblm_pas 拦 → 加 PB/PBA/PBP 站 |

**判据**：`0x714670=0` → 没有 job（eSM42/SDM18 无 plan 在更上游）。`0x714670>0 ∧ 0x713580>0 ∧ 0x714820>0 ∧ w27p=0` → **0 元素/GEO 或入口门**；此时读 `0x713B54`（GEO count/W/H）与 `x4` 门记录。**都不需要改任何阈值**（探针只读）。
同时读出这 8 s 的 `T0[42]`、`T0[46]`、`SDM` 指针/字段（或 PB/PBA/PBP 分类）→ 直接验「eSM42→SDM18→f0c=0→无 plan」。

### 6.2 证明「旧表来自哪里」

- 录制中清零后同时**直读**（0x48）`R+0x14+16·idx` 的 **record score**（u16；n≤0x3C 应≈13、n=0x00FF 其余）、`block0+0x628+4·idx` 的 u32、`block0+0x10+2·idx` 的 s16，对照 `accept=5460` 的位置（需在探针里加「accept 的 idx/row 坐标」或读 5×3 中心 `S+70`）。**先读 `[S+0xC0]` 的槽号 + `0x37C400` fill 计数 + `[P_cur+0xAC]`/`*0x1_0FA3B424` dedup key**。
- 读 `S+0xC0`（当前 ring 槽指针）、`S+0xB0`、`S+0xAC`、`S+0xA8`；看 ring 16 槽里是否还有别的旧槽（0x1_0FD61E18+16×0x96B8）。
- 读 `PD_CTX[6]` 的 block0/1 flag/recval/W/H（当前 G3=150 preview 后是不是 s16 全 0x7FFF、u32 全 3、W/H 是否还 41×19）。
- **判据**：`n_le3c`（record score≤0x3C 的格数）在 #1 应≈**13**、#2 应=0；若 #2 仍>0 而 accept=0 ⇒ 读点/块号错（查 arg10/S+A4）；若 #1 的 13 个与 block0 s16 有效格重合、且 `0x37C400` fill 计数在 22:33→22:36 间 >0 → S1（preview fill 残留）；若 R 槽号变了 / 槽内 0x00FF 全表 → S2/S3。详见 `offline_record_table_20261217.md` §6。

### 6.3 单变量填表实验（若 6.1/6.2 支持）

**P1（一枪）：G3=100 只在 preview 生效 → 录制前恢复 150**
1. 冷启动 + 现行栈（S6+G3=150+v6 开）+ v95cg；
2. 进 60p 预览（eSM46）→ 控制台把 `0x4_1CDB1460/14F4` 改回 G3=100（同 g3thr_100 的 8B）→ 预览 ~10–30 s（**同时读 gate 账**：预期 g3p≈99.6%、nb7c~M）；
3. 把 G3 改回 150 → 零洞 → 录 60p（8 s）→ 读（rec-only）。
**预期（若「preview 填表→录制消费」成立）**：rec-only 仍 GATE=0，但 `accept`/Y1 从 0 变 >0（或 > 基线 13/Y1）、`skip_u32` 从 0 增；s16/call 回归。
**证伪**：GATE=0、accept 仍 0 → preview 的 G3=100 表没进 ring 当前槽/被 150 preview 覆盖（查 commit/ring）。
**注意**：G3 是代码字节即时读（每个 `0x37B240` 请求现取 `w1/w2=100`），改回 150 后下个请求即回；这是「运行时阈值」实验，非永久补丁。

**P2（P1 之后，若 accept>0 而 main=0）**：叠 **u32 门 1→2**（`0x4_1CDB670C`）。**P3**：再叠 **tier2 LUT 1→2**（`0x4_1CDB4F94`）。P2/P3 的判读沿用 `offline_u32_relax_whatif_20261217.md` §3 的预测（P1+P2 → sb ~14 个 code1；code0≈0）。

### 6.4 其它该测（只读）

- 同 8 s 窗里 `S+0x98/state/s78` 的**逐拍**分布（#1 state0 全、#2 state8 全）；以及 `S+0x3C/S+34/S+30`、`D0`、`B4/BF` → 由 main1-vs-main2 线定。
- `SDM18+0x8E=1` 是否仍装（本轮配置 S6 6 项含 SDM18）：若装，`pblm_pas` 能过首门；读 PBA（log 0xAF）应在 0x7F1BF8 f0c=0 —— 可直接数出 SDM18 请求有没有走到 plan（若 PBA 有 SDM18 而 PBP 无 → 证实）。如果 PBA=0 且 PB=0 → SDM18 请求根本没到 `pblm_pas`（那是另一条上游）。
- **30p 复核**：同法在 30p 录制中清零→8 s→读 v95cg（eSM34→SDM1），预期 **w27p>0（30p 录制真产 PD）**，用同口径与 60p 的 0 对照；同时 h0→h1 的 30p golden 值需重新拆 preview/录制。
- 旧 `w27p` 的「calls/Y1」等：在 rec-only 窗里 `nelem` 站未装 → 可用 `w27p=0` 直接判「无 job」；要数 job 需加 `0x714670`/`nelem` 站（cave 已满，需换包）。

### 6.5 判据总表（一屏）

| 问题 | 读什么/测什么 | 支持 | 证伪 |
|---|---|---|---|
| 录制时 PBLM 停在哪 | 8 s rec-only：`0x37B240/0x849740/0x8BC0D0/0x714670/0x713580/0x714820` 计数 | 全 0→无 job（plan 上游）；前>0 后=0→GEO/入口；全>0 且 w27p=0→0 行 | — |
| eSM42→SDM18 无 PD | 8 s 窗读 `T0[42]/T0[46]`、SDM 分类（PB/PBA/PBP） | PB/PBA 见 SDM18、PBP=0；SDM10=0 | 若 SDM10>0、PBA=0 → 不是此因 |
| 旧表时点 | 清零后直读 record/u32/s16、S+0xC0、ring 16 槽 | 旧 u32≤1 大量 → 未覆盖；或槽非当前 | 若 block0 已全 invalid 仍 accept>0 → 读的不是这表 |
| G3=100 preview 能否填表 | P1：预览 G3=100 → 恢复 150 → rec-only 8 s | accept/Y1>0 或 ≥ #1 13/Y1；GATE 0 | accept 仍 0 → 不对/被覆盖 |
| 填表还要哪些门 | P1→∞→P2（u32 1→2）→P3（tier2 LUT 1→2） | P2 后 accept≈skip_u32；P3 后 main(c=1)>0 | code0 仍 0；弱 main |
| 22× 旧结论 | 已废：w27p/Y1 分段时间乱；30p golden 也混 preview | 录制 w27p=0；30p 录 eSM34 本可产 PD | 若 30p 同法测也 w27p=0 → 30p 的 w27p 也全来自 preview |

---

## 7. 复算 / 引据（可跑）

```python
# 1) rec-only 关键比值
# x = json.load(open('cg60e_rec_only_h1.json')); x['analysis']
# y1=420, e390=480, scan=81480=194*420, pick=1680=4*420, accept=5460
# 2) eSM 分段（pdmulti_60p_cg60e.txt, 行 p；p[0]=ts, p[14]=eSM（header idx 13 = 0x4172BDBC4））
rows=[l.split() for l in open('pdmulti_60p_cg60e.txt') if not l.startswith('#') and l.strip()]
esm=[r[14] for r in rows]  # 0x2e=46, 0x2a=42
# 541..1031 => 491 samples *50ms=24.55s; 其余 1707=85.35s
# 3) hc = eep + hc_increment（corrected JSON）
e=json.load(open('v95nx_corrected/eep_v6_nx_read_60p_rec_corrected.json'))['fields']
h=json.load(open('v95nx_corrected/nx_read_60p_highcontrast_corrected.json'))['fields']
# w27p = (h.w27p_0-e.w27p_0)+(h.w27p_1-e.w27p_1)=632466; y1=sum(s78h diff)=835; g3p_0 diff=12786; nb7c_0 diff=2222
# 4) 旧窗 e390 反推: e390≈Y1/0.872; 时长=e390/60（30p: /30）
```

关键源：
- 新数据：`cg60e_rec_only_h1.json`、`cg60e_rec_only2_h1.json`、`cg60e_console_h0/h1.json`、`pdmulti_60p_cg60e.txt`、`pdmulti_60p_v6open4.txt`。
- 旧窗：`cg_read_h0/h1.json`、`v95nx_corrected/{eep_v6_nx_read_60p_rec, nx_read_60p_highcontrast, v6gate_skip_read_60p_rec, g3thr100_read_60p_rec, nx_read_60p_rec}_corrected.json`（原 JSON 同目录上一级）、`cg30_console_h0/h1.json`、`prov_read_60p.json`。
- 静态：`work/compress_pr_app.bin`（capstone，VA=file+`0x1_1CA36000`）0x380560/0x3806EC、0x37AB6C/0x37A7EC/0x37AB80、0x37C400/0x37DCD0、0x37B240、0x7F1B60、0x37AF10/0x379AE0、0x713580/0x714820、0x714AE4。
- 旧文档：`grid_4119_4113.md` §1.3/§2.1、`af_flow_full.md` §2.1、`offline_block1_source_20261217.md` §Q1、`offline_s78_code2_reconcile_20261217.md` §1.2/§4、`h1v3_final_scope.md` §1.2–1.3、`offline_u32_relax_whatif_20261217.md`、`offline_element_supply_20261217.md` §1.3、`offline_g3_150_limit_20261217.md`。
- 操作时序：主会话 `session-23537d36…`（12-16 22:15–23:34；12-17 12:21–12:57）与 `session-99ed6388…`（15:08–15:39 30p；22:19–22:41 新窗）；关键时间戳已写入 §3.1。

**局限**：本报告未连相机、未改任何阈值/探针；**没有**直接读 `T0[42]/T0[46]`、SDM 分类、`0x714670/0x713580/0x714820` 入口或 record/u32 表的内容——这些是 ○，都列成 §6 的判据。旧表的**时点**与 **#1→#2 的失效步骤**已与 `offline_record_table_20261217.md` / `offline_main1_vs_main2_20261217.md` 对齐（它们给 S1 主解释：最近一次 fill 的 s16 快照；本报告补 gate0 机制 + 旧窗勘误 + 定量 what-if）。
