# round11 · offline：MP4 FULL 60p 的 REC 行是不是 eSM46？—— row109 静态核实

> 2026-12-19 09:04–09:20｜子代理 `mp4-60p-esm46-check`｜**只读离线**：未连相机、未跑 QEMU/stage/apply、未改镜像/数据；只写本文件 `work/round11/offline_mp4_60p_esm46_check_20261219.md`。
> 本轮直读复算：`work/compress_pr_app.bin`（V2.7，36,160,000 B）、`work/s5m2xval/allmenu.xml`、`work/mov_console_wire/recmodes.csv`、`work/resmap/resmap_master.csv`、`work/drivenail/list1_113.txt`；并读 `offline_after_apsc_rank_20261219`、`offline_esm_rows_20261217`、`offline_hidden_60p_modes_20261218`、`offline_esm46_supply_lever_20261218`、`offline_apsc_success_dissect_20261219`、`PROBLEM_SOLUTION_SYNTHESIS_20261219`、`30p_vs_60p`、`evf_lefthalf_fix`、`NEXT_SHOT_PLAN_20261218`、`row109_audit`、`analysis/{321,684,690,692,693,694}`。
> 口径：file = app 偏移；VA = file + `0x1_1CA36000`；PA = file + `0x4_1CA36000`。证据级 **◆** 直读/逐字节/复算 ｜ **◇** 强推断 ｜ **○** 未证 ｜ **✗** 已否。

---

## 0. 一页纸裁决

1. **◆ eSM46 只有一条 60p row：list1[109]**（key=114, f4=14, eSM=46, fps=60, param `0x1EAD38F8`；row110=key115/fps30 同 param）。18 容器 516 行里 eSM46 只在 [109]/[110]。→ **「MP4 FULL 60p 行是 eSM46」这半句静态是真的。**
2. **◆ 但 row109 的 stock 几何是 FULL 3:2 6K（6064×4024, h2v2），不是 1080p 16:9**：T0[46]=7 → SDM7（Hwin 3042/Vwin 2026/h2v2/Hact 3032×2=6064/Vact 2012×2=4024），`+8E=0, f0c=f28=0` → **stock 无 PD**。只有装了 361 的 **T0[46]=10 → SDM10-A**（Hwin 6084/Vwin 1138/h1v3、Hact 6064×1=6064 / Vact 1136×3=3408 = 16:9；`f0c=f28=4`）才「有 PD」。**「eSM46→PD」依赖 361 补丁，不是原厂行为。**
3. **◆ f4=14 = MP4 格式族**（12=mp4lite / 13=MOV / 14=MP4 / 15=ProRes；`Rec. File Format` 菜单 4 项）。**行里没有宽高字段**；「分辨率」只由 T0[eSM]→SDM body 给。
4. **◆ f4=14 的 FULL 60p 行只有 row109；list1 里 f4=14 的全部 FULL 行都是 FF-3:2-6K** → **不存在「MP4 + FULL + 16:9 + 60p」的 row**。MP4 的 60p 菜单项只有 `mp4_60p_100mbps_4k_10bit`（3840×2160,59.94p,420/10-L,100M）与 `mp4_60p_28mbps`（1920×1080,59.94p,420/8-L,28M）。**任何 MP4 60p 行都不是 eSM42**：FULL→row109 eSM46；APS-C→rows50/51 eSM30→SDM13；PIXEL→rows58/59 eSM66→SDM13。
5. **◇✗ 但「换成 MP4 就翻盘」立不住，现有证据方向相反**：
   - **694（12-13）已做容器 A/B**（同档 FULL/FHD 1080p59.94）：MP4 段 eSM42 +2158（主）vs eSM46 +400；MOV 段 eSM42 +1984（主）vs eSM46 +2242（近乎全是预览）→ 结论「**容器不改 REC eSM**」；
   - **现行 60p 协议写的是「FHD 59.94p 8bit FULL」**（`evf_lefthalf_fix` §438、`NEXT_SHOT_PLAN` §S5）→ allmenu 里 1920×1080,59.94p,420/**8**-L 只有 `mp4_60p_28mbps`（**MP4 专有**）⇒ **round11 的 e1e/ns3/ns4「REC eSM=42」窗很可能本来就是 MP4**；321 的 VdOutInfo=(14,60) 也正是在「FHD 8bit 59.94p FULL」下读到；
   - ⇒「e1e 六窗走的是 MOV/平台」是**没有记录的假设**；按协议它们本来就是 MP4。
6. **○ row109(46) 与 REC 42 并存**：`VdOutInfo=(14,60)/param 38F8` 是「当前 mode 行」= row109 eSM46（321 录后读）；而 REC 的产数快照 `snapshot+0x94`=42（ns3/ns4 100%）→ **REC 的填/产数行还有第二 selector（未定位）**，`0x4E09D0` 取 eSM 走 `0x837B40(mode)`，REC 时 mode 变 → 落 eSM42 行。行选择不是 (f4, area, fps) 的单值函数（`offline_esm_rows` §1.7/§2.3 的 ○ 未变）。
7. **结论：静态不能证明「MP4 FULL 60p REC=eSM46」；相反 694 + 现行 60p 设置文本 + ns3/ns4 都指向「即使 MP4，REC 也是 eSM42」。不要为它缓手 D（S9 M1）。** 0 写探针仍值得插在同 boot 最前面（0 B / 2–3 min），**但预期是 42**；真读到 46 才是翻盘。

---

## 1. 静态核实表（list1 = 59.94Hz 主表，`file 0x209FA70`，113 行×0x18）

| f4（格式族） | 60p 行（key） | eSM | T0→SDM | 几何（Hwin×Vwin，h×v → 交付 W×H） | PD? |
|---|---|---:|---|---|---|
| **14 MP4** | **list1[109]** (114) | **46** | 7 stock / **10 (361)** | SDM7 3042×2026 h2v2 → **6064×4024（3:2）**；T0=10 → SDM10-A 6084×1138 h1v3 → **6064×3408（16:9）** | stock ✗ / 361 **✓** |
| 13 MOV | list1[66/67] (0/1) | 42 | 18→SDM18 | 3042×1718 h2v2 → 6064×3416 16:9 | ✗（f0c=f28=0） |
| 12 mp4lite/平台 | list1[94/95] (118/119) | 42 | 18→SDM18 | 同上 6064×3416 16:9 | ✗ |
| 15 ProRes | **无 FULL 60p 行** | — | — | 仅 APS-C〔30/31〕/PIXEL〔38/39〕60p → eSM30/66→SDM13 | — |
| 14 MP4 APS-C | list1[50/51] (270/271) | 30 | 13→SDM13 | 4164×2348 h1v1 → 4160×2320 16:9 | **✓ 原生** |
| 14 MP4 PIXEL | list1[58/59] (525/526) | 66 | 13→SDM13 | 4160×2320 16:9 | **✓ 原生** |
| 13 MOV APS-C / PIXEL | [76/77] / [86/87] | 30 / 66 | 13→SDM13 | 4160×2320 | ✓ |
| 15 ProRes APS-C / PIXEL | [30/31] / [38/39] | 30 / 66 | 13→SDM13 | 4160×2320 | ✓ |

- 直读复算（本轮）：`row109` file `0x20A04A8` = `72 00 00 00 | 0e 00 00 00 | 2e 00 00 00 | 3c 00 00 00 | f8 38 ad 1e 01 00 00 00` = key114 / f4=14 / eSM=46 / fps=60 / param `0x1EAD38F8`。row110 `0x20A04C0` fps=30。row111/112 = eSM48 / fps24/48。
- T0（file `0x209E810`）：`T0[42]=18, T0[46]=7(stock), T0[30]=13, T0[66]=13`；T1（`0x209E990`）：`T1[42]=0x40000005(video), T1[46]=0x1000000E(live), T1[30]=0x4000000A`；T3[42]=T3[46]=5994；T4 同为 60；T2 同 0xFFFF；T5/T6 同 (2,1)/(1,3)。**42/46 的差异只有 f4/key/param + T0 + T1 + 解析出的 SDM 链**。
- T1 的 video/live 差**不是**分水岭：唯一 BL 读点 `0x4EA964`，其 record[0] 经 `0x97C220` 把 `0x40000005` 与 `0x1000000E` 都映成 `0x1b`（`offline_e_path` §3 ◆）。
- SDM 直读（本轮）：SDM7 `0x20C3A20` Hwin3042 Vwin2026 h2v2 Hact3032 Vact2012 8E0 f0c0 f28 0；SDM18 `0x20C3960` 3042/1718/h2v2/3032/1708/0/0/0；SDM13 `0x20C41A0` 4164/2348/h1v1/4160/2320/**8E1 f0c4 f28 4**；SDM10 stock `0x20C3F60` 6084/4070/h1v1/6064/4040/8E0 f0c0 f28 0（**361+A0 运行期把它改成 16:9 1138 窗 + f0c/f28=4**，见 `offline_closedloop_60p`/`offline_esm46_supply_lever`）。
- f4=14 的 FULL 行**全部是 FF-3:2-6K**（list1：0–9 eSM34/36 30/24p→SDM1 6K open gate；109–112 eSM46/48）→ **MP4 的 FULL = 3:2 读出族，没有 16:9 行**。

---

## 2. 「MP4 1080p59.94」到底是哪一行？

- **菜单档**：`Rec. File Format` 4 项 = mp4lite / mp4 / mov / prores（`allmenu.xml` L2420–2428；真机 curmenu 另见 mp4ed/mp4hevc/avchd=disable）。60p 的 MP4 质量项只有两条：
  - `mp4_60p_100mbps_4k_10bit` — 3840×2160,59.94p,420/10-L,100Mbps（title L2876/3401）
  - `mp4_60p_28mbps` — 1920×1080,59.94p,420/8-L,28Mbps（title L2884/3409）
- **按行网格**：`(f4=14, fps=60, area=FULL)` 唯一候选 = **row109 → eSM46**；`area=APS-C` → eSM30（rows50/51）；`area=PIXEL` → eSM66（rows58/59）。**静止表里没有「MP4 + 1080p 16:9 FULL → eSM42」这一行**。
- **但「MP4 60p 菜单是否允许 area=FULL」= ○**（menu enable 条件没读）。若相机对 MP4 60p 强制 APS-C/PIXEL → 落 eSM30/66→SDM13（h1v1 **有 PD**，但是 **APS-C/PIXEL 裁切，不是 FULL 16:9**）。
- 结论：**「MP4 1080p59.94 的 row」静态答：area FULL → row109（eSM46）；area APS-C → rows50/51（eSM30）；PIXEL → rows58/59（eSM66）**。**没有 eSM42 的答案**。→ 若真的「设 MP4 后 REC 仍 42」，只能说明 **REC 走的不是这个 (f4,area,fps) 选择器的 row**（第二 selector）。

---

## 3. 「REC eSM=42」是在什么设置下看到的？—— 历史记录

| 时点 | 读数 | 设置记录 | 判读 |
|---|---|---|---|
| 12-04 `321` | 录后 4 对象+eSensorMode 全 46；VdOutInfo (14,60)、param 38F8 | 「视频档 / FHD **8bit** 59.94p / 图像区域 FULL」 | **f4=14（MP4）**；录后/预览态=row109 eSM46 |
| 12-13 `684` (V-J) | request：预览 46；录制 eSM42 主（+2069）/46 +337 | **未记**格式 | 录制窗 42 |
| 12-13 `694` A/B | MP4 段 42 +2158 / 46 +400；MOV 段 42 +1984 / 46 +2242 | 「同档 FULL/FHD 1080p59.94/8bit」只改容器 | **容器不改 REC eSM**（MP4 段 46 增量≈预览） |
| 12-16 起 `evf_lefthalf_fix` §438 | — | 「**MP4**/FHD 59.94p/FULL 16:9/**8bit** → 录 10 s」 | 明写 MP4 |
| 12-18 `NEXT_SHOT_PLAN` §S5 | ns3/ns4：REC C.eSM=42 100%（331/331、370/370） | 「60p FHD FULL 16:9 **8bit**」 | 8bit FHD60 只有 MP4 → **已是 MP4** ◇ |

- **没有任何一条记录显示「MP4 FULL 60p REC → eSM46」**。直接回读 `videoformat` 的值 = ○（只按协议档位推断）。
- 唯一同时看到 46 与 42 的是 321 与 684：321 是**录后**（回到预览态）；684/ns3/ns4 是**录制中**（C 槽）。→「REC 时当前行切到 eSM42」。
- **`e1e`/ns3/ns4 的「REC 42」大概率是 MP4 下测的**（协议 8bit FHD60）。→ 题面「那几窗走的是 MOV/平台，S6 下 MP4 60p 从未测」的前提**很可能不成立**。

---

## 4. 0 改验证设计（同 boot 最前，0 B，2–3 min）

**预置**：确认 `videoformat=MP4`；`v_quality` = `mp4_60p_28mbps`（1920×1080 59.94p 420/8-L）或 `mp4_60p_100mbps_4k_10bit`（3840×2160 59.94p 420/10-L）；`图像区域=FULL`。**把菜单原文记下来**（"MP4"+质量名），录完记文件分辨率/ext。前提：S6 在机（`T0[46]=10`，`SDM10-A` 7C/8C/8E 回读）。

**采样**（50 ms 时间线，现有 `pdmulti` 32 列 + `read_pre_evf`）：`cam+0x17E4`（C.eSM）、`VdOutInfo`（f4/fps/param/flag）、`ctx+6F0`、`w27p`（`0x714AE4`）、`s16`/`D0`/`S4C`、`0x89E8DC f_entry` 的 eSM/SDM hist。

**判据（先硬后软）**：
1. **A（行命中）**：REC 段 `C.eSM==46`（或 `eSensorMode Current=46`）且 **VdOutInfo f4=14, fps=60, param=`0x1EAD38F8`** → row109 真被 REC 用。
2. **B（真翻盘）**：`eSM==46` → `T0[46]=10` → SDM10（`f0c=f28=4`、`+8E=1`）且 **`w27p>0`、s16 随 D0 变**（fresh，非冻结）→ 才叫 P1 消失。
3. **C（否）**：REC 段 `C.eSM==42` → P1 在 MP4 下同样成立，**回 D（S9 M1）**。
4. 区分「没触发/触发了没生效」：单读 `T0[46]`、SDM10-A 7C/8C/8E、6F0；若 eSM=46 而 w27p=0 → 是 gate（f0c/8E/area 不对），不是 row。
5. **顺带做三臂**：MP4 1080p60 8bit / MP4 4K60 10bit / MOV 60p 10bit 各录 5–10 s，只读 eSM+`VdOutInfo`（f4/fps/param）；**记文件宽高**。若 area 被强制 → 记实际 area（eSM 30/66 = APS-C/PIXEL → SDM13，有 PD 但非 FULL）。

**停手线**：若 ① 读到 eSM=42（预期）→ 立刻回 D；不要再投 row109 改 eSM（B0，高风险）或 T0[42] 家族。

---

## 5. 若（反事实）REC 真走 eSM46 → 意味着什么

- eSM46 → `T0[46]=10` → **SDM10-A h1v3 16:9**（Hwin 6084/Vwin 1138/Vact 1136×3=3408, area 6064/334/334, f0c=f28=4, +8E=1）→ **REC 有 PD 产数**（同预览的 `prov FE eSM46→SDM10 883/2521` 那条链）。**P1 消失**。
- 剩：**P2**（valid 8.3%、good|valid 4.19%、zone 91 格命中 1/6）、**P2b**（A1 在 zone1 mode0 到不了）、**P4**（s98=5 冻结也能出）。⇒ **A2+A1 复活**，按 synthesis §3 第 2 项 → w4。
- 注意：**SDM10-A 的 16:9 几何是 361+A0 的补丁形态**（stock SDM10 是 3:2 h1v1 6084×4070、f0c=0），不是原厂 16:9；「REC 用预览的 SDM10-A」= 拿**预览场**（8.3%/4.19%）去打录制。
- 若 MP4 60p 被强制 APS-C → eSM30→SDM13（≈ APS-C 60p 已成功那条场，h1v1 原生 7-wide）→ 也是 PD，**但那是 APS-C，不是 FULL 16:9**。

---

## 6. 风险 / 未知（○）

- **694 矛盾未解**：唯一显式容器 A/B 没看到 46 主导；且 8bit FHD60 本来就是 MP4 → 「改格式」很可能 already-tested。
- **area 组合**：MP4 60p 菜单是否允许 FULL = ○；若强制 APS-C/PIXEL → eSM30/66→SDM13（有 PD，非 FULL 16:9）。
- **row109 的 stock 几何是 3:2 6K（6064×4024）**，不是 1080p 16:9；只有 T0[46]=10 后才是 16:9 窗 → 改格式的副作用（3:2 文件/裁切/编码）○。
- **第二 selector / 「两行同时活」**：○ 未定位。静态不能判「改 f4 就换 REC 行」。
- **T1[46]=live vs T1[42]=video**：0x97C220 都映 0x1b（◇ 不是分水岭）；T3/T4/T5/T6 全同。
- 若 321 的 f4=14/46 只是**录后（预览态）**值，则它并不能证明 REC 行是 109 —— 这也正是 684/ns3/ns4 的对照结论。

---

## 7. 证据锚

- list1 file `0x209FA70`（113×0x18）：row109 `0x20A04A8`（114/14/46/60/`0x1EAD38F8`）、row110 `0x20A04C0`、row111/112 `0x20A04D8`/`0x20A04F0`；row66/67 `0x20A00A0`/`0x20A00B8`；rows94/95 `0x20A0340`/`0x20A0358`；rows50/51 `0x209FF20`/`0x209FF38`；rows58/59 `0x209FFE0`/`0x209FFF8`；rows30/31 `0x209FD40/58`；38/39 `0x209FE00/18`；76/77 `0x20A0190/A8`；86/87 `0x20A0280/98`。
- T0 `0x209E810`（96×u32）；T1 `0x209E990`；T2 `0x20A1DB0`；T3 `0x20A2050`；T4 `0x20A2130`；T5 `0x209E210`；T6 `0x209E510`。
- SDM：SDM7 `0x20C3A20`、SDM10 `0x20C3F60`、SDM18 `0x20C3960`、SDM13 `0x20C41A0`、SDM1 `0x20C31E0`。
- `work/s5m2xval/allmenu.xml`：L2420–2428（videoformat 4 项）、L760/L776（mp4 60p 两个质量项）、L2876/3401（4K 标题）、L2884/3409（1920×1080,59.94p,420/8-L 标题）；`work/mov_console_wire/recmodes.csv`（650 条 RecMode，无 eSM 列）。
- 报告：`offline_esm_rows_20261217` §1.2（行表/§1.3 行身份/§1.6 三个 eSM）、`offline_esm46_supply_lever_20261218` §0（三块 eSM / REC 0 供给）、`offline_hidden_60p_modes_20261218` §2（60p 行网格）、`offline_after_apsc_rank_20261219` §0-7/§4.1（MP4 60p 探针提案）、`evf_lefthalf_fix` §438（MP4/FHD/8bit 协议）、`NEXT_SHOT_PLAN_20261218` §S5；`analysis/694`（容器 A/B）、`analysis/321`（VdOutInfo f4=14）、`analysis/684`、`analysis/690` §2.3。
