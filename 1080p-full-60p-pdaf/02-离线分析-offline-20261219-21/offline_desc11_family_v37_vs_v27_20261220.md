# round11 · offline：S5M2 V3.7 vs S5M2X V2.7 ——「desc[11] 全家当」逐表对比

> 2026-12-20 20:0x｜子代理 `desc11-family-v37-vs-v27`｜**只读离线**：未连相机、未跑 QEMU/Unicorn/stage、未写任何镜像/NAND/EEPROM/DRAM；**只写本文件**。
> 基线：S5M2X V2.7 `work/compress_pr_app.bin`（36,160,000 B，sha16 `75a4946f2b762f0b`）；S5M2 V3.7 `work/emus5m2x/app_v37.bin`（36,029,824 B，sha16 `ab9e862d6f1010f7`）；S9 V2.1 `work/s9unpack/compress_pr.app.bin`（sha16 `d0f3c58b47ca58a9`）；S5M2X RTOS `work/emuhandshake/x27/rtos_x27.bin`；S5M2 V3.7 RTOS `work/keytest2/compare/s5m2_v37_rtos.bin`。
> 口径：**file**=app 偏移；**VA = file + `0x11CA36000`**（两版同 base）；PA=VA+`0x3_00000000`；S9 VA=file+`0x11C336000`；RTOS VA=file+`0x10F926000`。**◆** 直读/复算｜**◇** 强推｜**○** 未证｜**✗** 已否。
> 读：`offline_s9_19_final_changeset_20261220.md`（CS）、`offline_s9_19_port_map_s5m2x_20261220.md`（PM）、`offline_vdout18_h1v3_preplan_20261220.md`（VP）、`offline_calc_pdaf_ext_cfg_s5m2x_20261220.md`、`offline_t0_30_vs_t0_42_why_20261220.md`、`offline_area_runtime_bytes_20261219.md`、外部报告 `external_s5m2_1080p_pdaf_s9port_report_20261220.md`。

---

## 0. 一页纸（先看这 12 条）

1. **◆ 索引对正（最重要更正）**：V3.7 的 SDM 解析表在 file **`0x20A46B0`**（24×16 B `{u32 id,u32 pad,u64 ptr}`，**id 0..23**）。**id 18 → body `0x11EAD9CF0`**（= 192B body 按地址序的第 11 条 = 40B desc index 11）。上一轮把基址读成 `0x20A46B8`（偏 8 B）才得到「slot18 id=19」——**V3.7 的 id 也是 18，和 S5M2X 同号**。下文「desc[11] 对应表」一律按 **id 18** 查：`VdOut[18]`、CE `case 0x12`、`map[18]`…；**这与 V3.7 的 `entry[38..41]`（id=11）不是一回事**（第 6 条）。
2. **◆ VdOut = 3042，不是 6064；V3.7 与我们 24 行全同**。V3.7 VdOut 基 **`0x209B610`**（24×44 B，`[0]=id`，同 S5M2X `0x20BB280` 的 layout）；`0x209B750` 只是 **row7 的 [3] H_win**，不是表头。**24 行整套 diff=0**；`VdOut[18]=(18,0,0,3042,8,26,1716,2536,512,26,8)`。⇒ 外部／我们都没改；「VdOut18 没跟」不是 V3.7↔S5M2X 的差异。（`VdOut[11]=6084` 属 SDM11 另一模式，别混。）
3. **◆ CE per-mode：两边一样**。V3.7 CE switch @`0x96C93C`：**case 0x12 (18) → w20=`0x16D`(365)**；`w19=[SDM+0x40]>>1`（Vact>>1，换 body 后自动 568）；`w21` 由 map 链给 **19**。S5M2X switch @`0x97B350` 的 case 18 完全同（`0x16D`, Vact>>1, 19）。**两边都不是 S9-native 的 (375,568,26)**。V3.7 的 `case 0x13 → 0x461` 是 SDM19 的，不是 desc[11]。
4. **◆ bigcfg：两边完全相同**。desc+0x10 → V3.7 `0x0FA6B210` / S5M2X `0x0FA6B9C0`；整个 **0x530 B slot 逐字节同**（sha16 `b69dc1d138452f37`），4×H_total=`0x0BEC`=**3052**（+0x0A/+0x2A/+0x4A/+0x6A）。⇒ V3.7 也是 3052，没改。
5. **◆ map / preset / ims：同**。map 表 24 B 逐字节同（V3.7 file `0x209B158` vs S5M2X `0x20BADC8`），`map[18]=0x1A`→handler→**w21=19**（两边同）。preset 跳表 52 B 同（V3.7 `0x1D97840`，S5M2X `0x1DB73C0`）；**preset19 → ims descriptor 内容逐条同**（V3.7 `0x1D9A240` vs S5M2X `0x1DB9DC0`，15 条 body hash 全等，首 body `(1,57)`=MDSEL57）。
6. **◆ TG：desc[11] 的 4 槽 = idx62..65（id18），不是 38..41**。两边 TG 表 80 条 `(id,fps)` **全同**；`idx38..41` 是 **id 11 = SDM11**（6084×2388 h1v1，linebase 160/ext0），`idx62..65` 才是 **id 18 = desc[11]**（linebase 200，ext→4×888 B）。**V3.7 idx62..65 的 40B head 与 S5M2X idx62..65 原 head 除 ext 指针 3 B 外逐字节同**（616/616/2600…；clock 96000；line 200）。**V3.7 的 head ≠ S9 #19 的 head**（S9：851/869/1882、854/1062/2248、857/905/2336、851/1001/2350）。
   ⚠ **外部写的 `entry[38..41].ptr`（…0x11EADAE68..E98）走的是 id11 的槽**。按 id18 语义（S9 的「#19」也是引 SDM24 的 TG 行，非 desc 索引 19），它在 V3.7 上打的是 SDM11 的 4 条 → **对 1080p60 是空枪**；**我们 S5M2X 写 62..65 反而对**。若反过来信外报 38..41，则我们的 62..65 就是错的（见 §5 反证条件）。
7. **◆ 888 B payload**：old = V3.7 = S5M2X 原四组，hash `236b2fa8 / 3eab6882 / 5cc70551 / 0c19703f`（也 = S9 id19 2×2 的 4 组）；S9 #19 新四组 = `e7793970 / 68ac6f13 / 8a5ede65 / fc046749`（按 fps 对）。我们 20 写里的 payload 用 S9 新四组 → 对。
8. **◆ 40B desc / class / win / area**：40B 五 qword 除 4 个指针外全同；其指向块 class 128 B 仅 2 个自指指针差、win 128 B 全同、area 128 B 全同。**body 内 7-wide area 15 u16 也全同**（192 B 总 diff 只有 9 B=3 指针：+0x08/+0x68/+0x70）。
9. **◆ T0 对正**：V3.7 T0 在 `0x207EC30`（不是 S5M2X 的 `0x209E810`）；对齐后 96 项 **diff=0**，`T0[42..45]=18` → id 18（同一模式）。旧说「T0 整表一致」成立（只是地址不同）。
10. **◆「差异清单」= 只有地址（指针）**：body 3 指针(9 B)、40B 4 指针、class 2 自指、TG 4×ext u32、payload/map/preset 等地址偏移。**没有一处语义/数值差异**。
11. **结论**：desc[11]-family 在 V3.7 与 S5M2X 是**同一套** ⇒ 「外报改而我没改的配套表」= **∅**，**「没跟」假设排除**（◆ 9.5/10）。VdOut18 / CE / bigcfg 等没改 = 外部也没改（两边同值）。下一步只能往：**a) 外报 recipe 本身在真机不成立**（且它 TG 写错槽，QEMU PASS 对 1080p 无效）；**b) 我们映射/字节另有错**（SDM 44 u16 / hook）；**c) 别处差异**（hdr/支(i)、SLVS-EC、sensor 响应）。**不要再往这几张配套表上叠变量。**
12. **打分**：对比覆盖/证据 **9/10 ◆**；「family 同构」**9.5/10**；「外报 entry38..41 错位、正确 62..65」**8/10**（静态多证据，无 live 反证）；「照抄缺表」**✗ 排除 9/10**。

---

## 1. 身份对正（V3.7「desc[11]」= 哪一行）

| 项 | S5M2 V3.7 | S5M2X V2.7 |
|---|---|---|
| SDM 解析表（id→body） | file `0x20A46B0`，24×16 B `{u32 id,u32 pad,u64 ptr}`，id 0..23 | file `0x20C4320`，24×16 B 同构，id 0..23 |
| id 18 项 | `(18, 0, 0x11EAD9CF0)` | `(18, 0, 0x1EAF9960)` |
| 192 B body | file `0x20A3CF0` / VA `0x11EAD9CF0`，sha16 `4112cc206ef60b24` | file `0x20C3960` / VA `0x1EAF9960`，sha16 `9e1590d26aea2d22` |
| 40 B desc（body+8 指） | file `0x20A49F8`（= body 数组第 11 条） | file `0x20C4668`（= 同 index 11） |
| 口径提醒 | 以前写的「slot18 id=19」是基址 `0x20A46B8` 偏 8 B 的读法 → **作废**（V3.7 id 仍=18） | id=18 |

> 复算：`u16` 读 V3.7 body `+0x14..` = 3042/10/26/1718/… 与 S5M2X SDM18 逐值同；两版 body 192 B **只差 9 B**（+0x08/+0x68/+0x70 三指针）。「desc[11]」= 40B desc index 11 = body 数组（地址序）index 11 = **SDM id 18**，三者不冲突。

---

## 2. 「desc[11] 全家当」逐表对比（V3.7 vs S5M2X）

| 对象 | V3.7（地址 / 值） | S5M2X（地址 / 值） | 同？ |
|---|---|---|---|
| **VdOut** 表 | file `0x209B610`，24×44 B，`[0]=id` | file `0x20BB280`，同 | **24 行全同**（diff 0） |
| VdOut[18] | `(18,0,0,3042,8,26,1716,2536,512,26,8)` | 同 | **同（3042，不是 6064）** |
| **CE** switch | `0x96C93C`；case 0x12 → `w20=0x16D`，`w19=[SDM+0x40]>>1`，`w21`=mapper | `0x97B350`；case 18 → 同 | **同**（换体后 w19 自动 568） |
| → w21（map 链） | `map[18]=0x1A` → handler → **19** | 同 | **同** |
| **bigcfg** | desc+0x10 → `0x0FA6B210`（RTOS file `0x145210`） | `0x0FA6B9C0`（file `0x1459C0`） | **0x530 B 逐字节同**，sha16 `b69dc1d138452f37` |
| bigcfg H_total | +0x0A/+0x2A/+0x4A/+0x6A = `0x0BEC`×4 = **3052** | 同 | **同（3052）** |
| **map** | file `0x209B158`，24 B | file `0x20BADC8`，24 B | **逐字节同**（`map[18]=0x1A`） |
| **preset** 跳表 | file `0x1D97840`，26×s16=52 B | file `0x1DB73C0`，同 | **逐字节同** |
| preset19 处理 | `0x729D30` → GOT `0x72A118` → desc `0x1D9A240` | `0x73CDE0` → GOT `0x73D1C8` → desc `0x1DB9DC0` | **内容同**（15 条 hash 全等） |
| **ims**（preset19） | 15 条：counts `181,181,130,181,181,181,1,3,1,9,4,9,3,3,3`，首 body `(1,57)` | 同 | **逐条 hash 同**（MDSEL57） |
| **40 B desc** | `(0x11EADC160,1,0,0,0x0FA6B210,1,0x11EAD34D0,1,0x11EAD34B0,1)` | `(0x1EAFBDD0,1,0,0,0x0FA6B9C0,1,0x1EAF3140,1,0x1EAF3120,1)` | 除 4 指针外同 |
| desc→class 块 | `0x11EADC160`，128 B | `0x1EAFBDD0`，128 B | 仅 2 个自指指针差（`0x11EADC0E0` vs `0x1EAFBD50`） |
| desc→win 块 | `0x11EAD34D0`，128 B | `0x1EAF3140`，128 B | **逐字节同** |
| desc→area 块 | `0x11EAD34B0`，128 B | `0x1EAF3120`，128 B | **逐字节同** |
| body 内 **area** | 15 u16 @+0x9A..+0xBC | 同 | **全同**（192 B diff 只有 3 指针 9 B） |
| **TG** 4 槽 | idx **62..65**（id18） | idx **62..65**（id18） | 两边 `(id,fps)` 80 条全同 |
| TG 40 B head | 616/616/2600、625/625/3072、616/616/3250、625/625/3200；clock 96000；line **200** | 同值 | **除 ext 指针 3 B 外全同** |
| **888 B**（old） | 4 组 sha16 `236b2fa8 / 3eab6882 / 5cc70551 / 0c19703f` | 同 4 组 | **逐字节同**（也=S9 id19 2×2） |
| **TG idx38..41** | 首字段 **11** → SDM11（6084×2388）；616… line **160**，ext 0 | 同（idx38..41） | **同**（但这不是 desc[11]） |
| **T0** | `0x207EC30`，96×u32 | `0x209E810`，96×u32 | **对齐后 diff 0**；`T0[42..45]=18` 两边同 |

> 说明：VdOut 表两版 **整张 24 行**（不止第 18 行）逐值相同；`map` 与 preset 跳表整张也逐字节相同。`bigcfg` 比的是整个 0x530 B slot（不是只看 4×u16）。

---

## 3. TG head / 888B payload 三源对照（V3.7 vs S5M2X 原 vs S9 #19）

| fps | V3.7 原 head（= S5M2X 原 head，仅 ext 地址差） | S9 #19 head（我们在 S5M2X 写的新值） |
|---|---|---|
| 59.94 | 616/616/2600，line 200，ext→`236b2fa8` | 851/869/1882，line 200，tail `0x10000`，payload `e7793970` |
| 50.00 | 625/625/3072，line 200，ext→`3eab6882` | 854/1062/2248，line 200，payload `68ac6f13` |
| 47.95 | 616/616/3250，line 200，ext→`5cc70551` | 857/905/2336，line 200，payload `8a5ede65` |
| 48.00 | 625/625/3200，line 200，ext→`0c19703f` | 851/1001/2350，line 200，payload `fc046749` |

- **V3.7 的 head ≠ S9 的 head**（4 条 HD/HD2/VD 全不同；V3.7 原来的 ext 载荷是 2×2 的旧 888 B）。外报得靠「重指向到插件内嵌的 4×40B+4×888B」才有 S9 时序。
- **V3.7 idx62..65 的 head = S5M2X idx62..65 的旧 head**（差 ext 指针 3 字节）；**V3.7 idx38..41 的 head = S5M2X idx38..41 的旧 head**（全同）。两版 TG 表 80 条 `(id,fps)` 全等。
- **S9「#19」的 TG 键也是 SDM id**：S9 解析表 id 24 → body `0x11E3F4E58`（= desc#19 的 body）；它用的 4 条 TG（`0x20BFE60/E70/E80/E90`）首字段都是 **24**；S9 TG 表里另有首字段 19 的 4 条（`0x20BFD90…`）是别的模式。⇒ **TG 的键 = SDM id（不是 desc 索引）**，这一条把「外报 38..41」判为错位。

---

## 4. 全量差异清单（V3.7 vs S5M2X，逐字节口径）

**语义差异：0 项。** 下面全部是「同一内容、不同地址」的指针重定位：

| # | 位置 | V3.7 | S5M2X |
|---|---|---|---|
| 1 | body +0x08（desc40 指针） | `0x11EADA9F8` | `0x11EAFA668` |
| 2 | body +0x68 = +0x70 | `0x11D3A94B0` | `0x11D3B7ED0` |
| 3 | 40B desc → class / bigcfg / win / area | `0x11EADC160` / `0x0FA6B210` / `0x11EAD34D0` / `0x11EAD34B0` | `0x1EAFBDD0` / `0x0FA6B9C0` / `0x1EAF3140` / `0x1EAF3120` |
| 4 | class 块 +0x30/+0x68 自指 | `0x11EADC0E0` | `0x1EAFBD50` |
| 5 | TG idx62..65 rec +0x18 ext | `0x11EAD6798 / 6420 / 5D30 / 60A8` | `0x11EAF6408 / 6090 / 59A0 / 5D18`（内容同） |
| 6 | 888 B payload / map / preset / ims 的落盘地址 | 各自地址 | 各自地址（内容逐字节/逐 hash 同） |

> 其余我们关心的值（VdOut 24×44、map 24 B、preset 52 B、T0 96×u32、TG 80×(id,fps)、bigcfg 0x530 B、win/area 块 128 B、PRESET19 ims 15 条 body）**整表 diff=0**。所以「照抄还缺什么」= **不缺任何表**（缺的只可能是 `entry[38..41]` 这个外报写错的槽号，而它不该照抄）。

---

## 5. 结论 · 对 fatal 的判读 · 下一步

1. **「没跟配套表」= ✗ 排除（◆ 9.5/10）。** V3.7 的 VdOut18 / CE case18 / bigcfg slot11 / map18 / ims / preset19 / desc40 / area 与我们 **同值**（且整表同构）——外报没改它们是因为 v3.7 与 v2.7 本来就同；QEMU 对它们无反应（或根本没消费到）不构成差异证据。
2. **更要紧：外报的 TG 槽号 `entry[38..41]` 是 SDM11 的**（line 160，id=11），不是 desc[11]（id=18）的 **idx62..65**（line 200）。由 S9 的 #19（desc 索引 19 → body id 24 → TG 条目 field=24）与 S5 的 per-id 查找（VdOut[18]/CE case18/map[18] 全都按 18 对上）可证 **TG 键 = SDM id**。故外报的 QEMU 8/8 PASS 只说明「写 38..41 没崩」，**没验证 1080p60 的 TG 真的换了**（按原文照抄在 V3.7 上那 4 条是 SDM11 → 对 desc[11] 是空枪）。**我们 S5M2X 写 62..65 是对的**（与 body id18 一致）。
3. **fatal 归因（本报告边界内的排序，◇）**：
   - **a) 外报 recipe 本身在真机不成立**：只有 QEMU 8/8；QEMU 不模拟 IMX410 对 888B 的响应；叠加 TG 槽 misindex → 它不能当「真机已成功」的 golden。我们可能是第一次在真机同时把 新 body+新 TG+新 payload 一起上。
   - **b) 我们的映射/字节另有错**：SDM18 44-u16、hook B 版 epilogue、或 S9→S5 7-wide 映射。P0 回读若全过则更像 a/c；否则先查 b。
   - **c) 别处差异**：hdr 零点/支(i)、SLVS-EC、sensor 响应、IMX410 对 6064×1136 1×3 的实际出图——本报告未覆盖。
4. **下一步 0 写检查（便宜、决定性）**：切到 1080p 59.94 后读 `planB+0x14`（key 应=18）/ 实际命中的 TG rec（应=idx62..65 的新 head）→ 钉死「TG 键=id18」；再读 `0xA8 desc H_win`（若=3042 则 VdOut 仍旧）、bigcfg slot11 H_total（3052）。这些是「记录」，不是「差异」。
5. **反证条件（若被推翻）**：如果你能证明 TG 键其实是 desc 索引（11），那正确槽就是 38..41，**我们写的 62..65 反而错** ⇒ 新 body(6064×1136) 撞旧 2×2 TG（616/616/2600）足以解释花屏+fatal。当前静态证据（S9 id24→TG field24；VdOut/CE/map 都按 18；361 走 TG(10)）**不支持**这个读法，所以仍判 62..65 对。
6. **不要做**：继续往 VdOut18/CE/bigcfg 这几张「同值表」上叠变量（只会给 fatal 再加杂变量）。**打分**：本报告对比覆盖 **9/10**、family 同构 **9.5/10**、TG 错位 **8/10**、照抄缺表 **✗ 9/10**。

---

## 6. 复现（只读；Python struct/hashlib 直读）

- `v37[0x20A46B0+18*16:...]` → `(18,0,0x11EAD9CF0)`；`v27[0x20C4320+18*16:...]` → `(18,0,0x1EAF9960)`。
- body diff：`v37[0x20A3CF0:0x20A3CF0+192]` vs `v27[0x20C3960:...]` → 9 B（0x8,0x9,0xa,0x68,0x69,0x6a,0x70,0x71,0x72）。sha16 `4112cc206ef60b24` / `9e1590d26aea2d22`。
- VdOut：`<11I` @ `0x209B610+18*44` 与 `0x20BB280+18*44` 逐值同；24 行整表 `==`。
- CE：`0x96C93C` 的 `cmp w0,#0x12` 分支 → `mov w20,#0x16d`；S5 `0x97B350` 同；`w19=ldrh [SDM+0x40]>>1`。
- bigcfg：`r37[0x145210:0x145210+0x530]==r27[0x1459c0:+0x530]`（sha16 `b69dc1d1…`）；4×u16 @ +0x0A/2A/4A/6A = `0x0BEC`。
- map：`v37[0x209B158:0x209B158+24]==v27[0x20BADC8:...24]`；preset 表 52 B 同；`0x1D9A240` 与 `0x1DB9DC0` 的 15 条 `(count, sha256(body)[:16])` 序列 `==`。
- TG：80×`<IIQ` @ `0x20A4C00` vs `0x20C4870` 只比 (id,fps) → 0 diff；idx62..65 rec 40 B 仅 offset 24..26 差；idx38..41 rec 完全同。
- pay：`sha256(rec.ext 888B)[:16]` old = `236b2fa8, 3eab6882, 5cc70551, 0c19703f`；S9 #19 = `e7793970, 68ac6f13, 8a5ede65, fc046749`。
- **未做**：live 读、QEMU、Unicorn、「TG 键」动态确认；无任何写操作。
