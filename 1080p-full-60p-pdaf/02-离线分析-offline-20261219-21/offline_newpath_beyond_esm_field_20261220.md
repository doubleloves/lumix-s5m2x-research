# round11 · offline：「新开一条路」的其它入口 —— 除 N1 / N2 / N3 / T0[42]=10 之外

> 2026-12-20 08:05–08:40｜子代理 `newpath-beyond-esm-field`｜**只读离线**：只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）与既有 round11 报告；未连相机、未跑 QEMU/Unicorn、未 stage/apply、未写 NAND/EEPROM/DRAM；**只写本文件**。
> 口径：`file`=app 镜像偏移；`VA=file+0x1_1CA36000`；`PA=file+0x4_1CA36000`（写 `0x4_…`）。级：**◆** 逐指令/逐字节直读 ｜ **◇** 强推断 ｜ **○** 未证 ｜ **✗** 已证伪。
> 复用：`offline_esm_selection_newpath_20261220`（选择链/行表）、`offline_s9_s1m2e_newpath_20261220`、`offline_fatal_root_cause_20261220`、`offline_sdm18_h1v3_revisit_20261220`、`offline_esm_rows_20261217`、`offline_esm46_share_lever_20261220`。**本轮新增静态工作**：0x839D50 返回值的**消费闸**（0x83DF40→w24→0x83B144）、list1 的容器/首命中扫描/无空槽、空 eSM/SDM 槽清点、OSD 字符串位置。

---

## 0. 一页纸（先看这 10 条）

1. **◆ 先泼冷水：单改「0x839D50 的 60p csel」是空枪。** 60p 16:9 支 `0x83a37c–0x83a394` 确实在 cfg[0xa]≠0 时得 `0x100`；但 `0x83a6e0` 在用它前先 `w24=0x83df40(keyrec)&0xff`。**逐指令：`0x83df40(0x100)=0`**（<0x400 且 <0x300；`sub 0x300` 下溢→hi→返 0）→ `0x83a764 cbz w24,0x83b144` → `0x83b144 mov w20,w23`（w23=[desc]=0x837B40 的 usage，FULL 60p=0/1）→ **key 仍是 0/1 → row66/67 照旧**。`0x83c920` 的 global override 只换 keyrec 4 dword、也过不了 w24 闸。⇒ 「0x839D50 一条 patch」不成立。
2. **◆ 真要改 key，只改「w24=0 的落点」：1 个 word 就够。** file `0x83b144`（PA `0x4_1D271144`）`mov w20,w23`（word `2a1703f4`）→ `mov w20,#0x100`（word `52802014`）。所有 w24=0 的常规选择都命中 key `0x100` → **row76**（f4=13、eSM30、fps60、param `1EAD3BC8`）= **逐字段的 APS-C 成功行**。菜单状态不改（仍 FULL）；**1 word、无 cave、同 boot 可回滚**。副作用：其它 usage 也全看 row76（只测 60p 一 boot，可接受）。
3. **◆ list1 无空槽、不能 append。** 113 行、113 个 key 互异（0 重复）；数组紧贴下一张 list（end `0x20A0508` = list2 start）。容器表 file `0x209EBB8`（18×16 B）的 list1 项：ptr `0x1_1EAD5A70` @ `0x209EBC8`（PA `0x4_1EAD5BC8`）＋ count **113** @ `0x209EBD0`。查表是**从头线性、第一个命中即返**（0x83b1b8 先比 row0；0x83b1dc 起循环；0x83b1c0/0x83b1e8 命中即出；0x83b20c `orr x19,x19,x1` 写 index）。⇒ 追加在 index 113 的重复 key **永远轮不到**（row66 先命中）；「新 row 赢」必须插到 **index<66**，或直接改 row66 本身。
4. **◇「新建一条 row」绕不开 route A 的命运**：只要新 row 的 eSM 还是 30（→SDM10-A），选择结果与 N1 **一模一样**；route A 的教训是「eSM42 的行指向 SDM10-A」必 fatal，不是「旧行改过 vs 新行」。要新身份才需新 eSM/SDM（见 5/6）。**便宜的等价物 = N1b 整行克隆**：row66←row76 的 4 字段（eSM 42→30＋param `3B78→3BC8`）、row67←row77（`3BA0→3BF0`）、row94←row99（`3DA8→3DF8`）、row95←row100（`3DD0→3E20`）——把 N1 剩下的「FULL 行 param 差」也去掉。
5. **◆ 空 eSM 槽 32 个，但先例 eSM63 已败。** 516 行全表用掉 64 个 eSM；空号 = `4,5,9,52,53,56,58–65,74–77,82–95`（T0 全 `0xFFFF`）。eSM63 别名（T0/T1/T3/T4/T6[63]+rows66/67→63）→ 挂死/花屏/1 s 报错/fatal 都试过；eSM52 同构未上机。⇒ **不投**（除非做「**eSM30 全身份（T0–T6 + 0x4E05A0 跳转字节=7）搬新号**」，与 N1 同效，先验 10–15%）。
6. **◆ 空 SDM 槽 8 个：`0,2,3,8,9,14,17,21`。** 当前栈（T0[30]=10、T0[46]=10）被引用的 SDM={1,4,5,6,7,10,11,12,13,15,16,18,19,20,22,23}。「新身份 = SDM10-A(h1v3 T-D) 完整副本」要搬：body 192 B + VdOut[id] 44 B + TG(id,5994) 记录 + CE case + ims/map（361 给 SDM10 做的是 body+map10+tg10 linebase+VdOut10 四件）——**无先例成功**，工作量≈361 的 1.5×，P 5–10%。
7. **◆ OSD 改名：不是机制路，且不在 app。** app 全镜像无 "APS-C"（UTF-16/UTF-8 均 0 命中）；OSD 文本在 `26_osdover.bin`（UTF-16LE，54 处 "APS" 多为镜头警告，如 file 0x830e52 "Objektiv APS-C"）；「图像区域」菜单标签**未定位（○）**。改它要动第二个组件＋签名/重打包，而「菜单显示 FULL」**不改变任何机制**（只是把已成功的 APS-C 状态换个字）。⇒ 不作技术候选。
8. **◇ 旧账别回锅**：SDM18 原地 h1v3（=N3 的另一说法）P(端到端) 5–10%；eSM46 产物让 REC 吃（D1/D0′/份额）0–1% 已死。
9. **排序**：**N1b 整行克隆（首选） ＞ K1「0x83b144 1-word」 ＞ new eSM 槽 ＞ new SDM 槽 ＞ OSD 改名（非机制）**；N3 / eSM46 不投。
10. **最可能一次成功 = N1b**（若 N1 未打，先 N1；N1 仅差 param → N1b；N1 fatal → K1 同效同死，转 new eSM 槽或停）。

---

## 1. 候选表（排序）

| 序 | 候选 | 改哪里（file / PA / 原→新） | 依据 | 旧失败重复? | P（主观） | 上机要点 |
|---:|---|---|---|---|---:|---|
| **1** | **N1b 整行克隆**（N1 的 param 对齐版） | eSM 字段（row66/67/94/95 = PA `0x4_1EAD60A8/60C0/6348/6360`）`42→30`；再加 param 对齐：row66 `0x20A00B0` `3B78→3BC8`，row67 `0x20A00C8` `3BA0→3BF0`，row94 `0x20A0350` `3DA8→3DF8`，row95 `0x20A0368` `3DD0→3E20`。**f4/fps/key 不动**（PA=file+`0x4_1CA36000`） | 成功态 APS-C 60p 的**整行**（f4=13、60、eSM30、param `1EAD3BC8`）搬到 FULL 行；只换「谁的 key 命中它」 | 否（N1 只改 eSM；本项再多消一个变量=param） | **35–45%** ◇ | 先 0 写读 `0x4_172BDBC4`=42 / `0x4_172BDBA8` f4 / `0x4_172BDBD0` param 定命中 row66/67 还是 94/95，只改命中那对；回读→FULL 60p 录 10 s→看 eSM=30→lastSDM=10→无 fatal→满幅→换距 |
| **2** | **K1 1-word 强制 key=0x100** | file `0x83b144` word `2a1703f4`→`52802014`（`mov w20,w23`→`mov w20,#0x100`）；PA `0x4_1D271144`。回滚=写回 `2a1703f4` | w24=0 常规路径的 key 落点就在 0x83b144；改成立即全走 row76（=K1 同 N1b 的选择结果，**含 param 3BC8**） | 否 | **25–40%** ◇（多一个全局 code 变量） | 单变量：先读 eSM=42 确认；写完回读 word；FULL 60p 10 s 同判据；注意其它模式选择会异常=预期副作用 |
| 3 | **selector 3-word 手术版**（0x839D50 一支） | `0x83a390` `1a830042→1a831042`（csel eq→ne，令 FULL cfg[0xa]==0 落 `0x100`）；`0x83a764` `34004f18→d503201f`（NOP cbz w24）；`0x83a76c` `2a1703f4→d503201f`（NOP mov w20,w23）；PA=`0x4_1D270390/0764/076C` | 三处连改才绕过「w24 闸」与「w20=w23」两重覆盖；令 keyrec=0x100 存活 | 否，但**新风险**：绕过闸后走的是 special-key 组 handle 位型（`x1\|=0x8000000`、`x22<<24`），容器/类别未验 → 可能取错表 | 10–20% ○ | **不优先**（K1 已用「正常 path+改 key」达到同效，且不碰 handle 位型） |
| 4 | 新建 row（relocate） | 移 114 行到别处；改 ptr `0x209EBC8`（VA `0x1_1EAD5BC8`）＋count `0x209EBD0`（PA `0x4_1EAD5BD0`）113→114；新行**必须排在 index<66**（首命中） | list1 无空槽、数组紧贴（end 0x20A0508=list2）；需 2.7 KB 可写 scratch + 全消费者看到新 ptr（○ 未验） | 作「新身份」否；作「同身份」=N1b 同效 | 10–15% ○ | 只做「搬 eSM30 行」意义不大；建议用更便宜的 **覆写早行**（把 index<66 的某行整行改成 `key=0,f4=13,eSM30,fps60,param 3BC8`）→ 同 N1b 效果 |
| 5 | new eSM 槽（新号，同 SDM10-A） | 空 eSM（如 52）：T0[52]=10、T1/T3/T4/T5/T6[52]←[30]、`0x4E05A0` 跳转 byte[52]=7；rows→52 | 32 空 eSM；但 eSM63 别名先例已败（含 T0/T1/T3/T4/T6 元数据） | **是（eSM63 同构）** | 10–15% ○ | 不投；若做须**整条 eSM30 身份**（含 T2、跳转 byte）而不是只抄 T0 |
| 6 | new SDM 槽（新身份副本） | 空 SDM id（0,2,3,8,9,14,17,21）＋ T0[新 eSM]=新 id；新 SDM body=SDM10-A triad 192 B + VdOut[id] 44 B + TG(id,5994)+CE case+ims/map | 8 空 SDM；361 的配方=body+map+tg linebase+VdOut；无成功先例 | 否（但≈clone18 放大版） | 5–10% ○ | 不优先；工作量最大，收益不明 |
| 7 | OSD 改名把 APS-C 显示成 FULL | `26_osdover.bin` UTF-16 串（位置未定 ○）；改后需重打包+验签路径 | app 无 APS-C 串；OSD 在 osdover；成功态已是「APS-C 菜单+全宽 16:9 采集」 | 否（非机制） | 对 PD 无增益 | **不作技术候选**；仅「文案要求」时才看 |
| — | SDM18 原地 h1v3（N3 另一说法） | 见 `offline_sdm18_h1v3_revisit_20261220` | 该报告 | 旧 fatal 家族 | 5–10% ◇ | 不投 |
| — | 让 eSM46 产物被 REC 吃 | 见 `offline_esm46_share_lever_20261220` | 该报告 | D1/D0′ 已败 | 0–1% ✗ | 不投 |

**「0x839D50 csel」单打（题面候选 #1 的原样）**：◆ **无效**（见 §0.1）。别浪费一枪。

---

## 2. 关键新证据（逐指令 / 逐字节）

### 2.1 为什么「改 0x839D50」单独不生效（◆）

```
0x839D50(cfg, keyrec)  → 60p 16:9 支 0x83a37c:
   0x83a37c cmp w20,#0            ; w20 = cfg[9]  (PIXEL)
   0x83a380 cset w2, ne; 0x83a384 lsl w2,w2,#9   ; 0x200 if PIXEL
   0x83a388 cmp w21,#0            ; w21 = cfg[0xa] (APS-C)
   0x83a38c mov w3,#0x100
   0x83a390 csel w2,w2,w3,eq      ; w21==0 → 0/0x200 (FULL/PIXEL); w21!=0 → 0x100
   ...
0x83a6e0(desc,handle):
   0x83a6f8 ldr w23,[x0]          ; w23 = desc[0] = 0x837B40 的 usage（FULL 60p=0/1）
   0x83a6fc ldr w20,[x0,#0x10]    ; w20 = keyrec（0x839D50 的结果）
   0x83a700 bl 0x83df40           ; w24 = 0x83df40(w20)&0xff
   0x83a764 cbz w24, 0x83b144     ; ← 0x100 的 w24=0 → 走这里
0x83b144 mov w20,w23              ; → key = usage = 0/1 → row66/67（原样）
0x83a7a8 str w20,[x21,#8]         ; handle+8 = key
```
- `0x83df40`：`cmp w0,#0x407 … cmp w0,#0x400 … sub w0,#0x300; cmp #0x17` —— 对 `0x100` 的落点是 **0**（不在 0x300–0x317/0x400–0x407/0x500–0x50F，也不在其低段枚举里）。逐指令推得，非运行读数。
- `0x83c920`：读一个全局 flag（byte）→ 非零时把 `[ptr]` 的 **4 个 dword** 抄进 keyrec。它不改 w24 → 对 key=0x100 **同样无效**（`0x83c920` 两处调用：0x83ba98、0x83b850）。
- 所以「selector 生效」必须让 `w24!=0` 走 special 支，或直接改 w24=0 的落点 → K1（0x83b144 1 word）是最短路径。
- K1 原字/新字（已用 capstone 反编译确认）：`2a1703f4` = `mov w20,w23`；`52802014` = `mov w20,#0x100`。
- 3-word 手术版：`0x83a390` 的 cond 位是 bit15:12（`1a830042` eq→`1a831042` ne 才解为 `csel w2,w2,w3,ne`）；另外 0x83a764/0x83a76c 必须同时 NOP 才不会被 `mov w20,w23` 再覆盖。**handle 位型改变**（special 支 `0x83a768 orr w0,w2,#0x8000000`、`0x83a770 ubfiz x1,x22,#0x18,#3`）未验 → 降级。

### 2.2 list1 的边界（◆）

| 项 | 值 |
|---|---|
| 容器表 | file `0x209EBB8`，18 项 ×16 B `{ptr,count,pad}`；list1=第 2 项 |
| list1 | ptr `0x1_1EAD5A70`（file `0x209FA70`）；count `113` @ file `0x209EBD0` |
| 行 | `{key,f4,eSM,fps}` u32×4 + `param` u64 @ +0x10；行 0x18 B |
| 空槽 | **0**（113 key 全异，无重复）；last row（idx112）占 0x20A04F0–0x20A0508；**0x20A0508 就是 list2 起点**（ptr `0x1_1EAD6508`, count 70）→ 无余量 |
| 查找 | 0x83B180：row0 先比（0x83b1b8）；不等则 0x83b1dc 起逐行；命中即 `orr x19,x19,x1`。**miss → 返 0 → 0x83B280 视 handle 0 为 index 0 → 读 row0.eSM=34**（◆ 静态；查无 key 时会被误当 row0） |
| 容器取数 | 0x83d7f0(handle) 返回 count/ptr（由 0x83A6E0 组的 handle 高位选容器）→ 改 count 是否即时生效 **○**（读自描述符，◇可行） |

### 2.3 空槽清点（◆）

- **空 eSM（32）**：`4,5,9,52,53,56,58,59,60,61,62,63,64,65,74,75,76,77,82,83,84,85,86,87,88,89,90,91,92,93,94,95`；T0 全 `0xFFFF`。已用 64。
- **空 SDM（8，按当前栈 T0[30]=10、T0[46]=10）**：`0,2,3,8,9,14,17,21`。stock T0 下还多一个 10（T0[46]=7）。
- 已用 SDM 的 T0 映射（stock，逐字节直读 T0；`eSM→SDM`）：1←[3,10–13,34–37]；4←[6]；5←[0,2,7]；6←[8]；7←[22–29,46–49]；11←[18–21]；12←[38–41,70–73]；13←[30–33,66–69]；15←[78]；16←[54,55,57,79]；18←[42–45]；19←[80]；20←[81]；22←[50,51]；23←[1,14–17]。
- 历史：eSM63 别名（T0/T1/T3/T4/T6[63]+rows66/67→63）✗；eSM52 同构未上机（○）。→ new eSM 槽有败先例。

### 2.4 OSD 字符串（◆/○）

- `work/compress_pr_app.bin`：ASCII/UTF-16 的 `APS-C`/`APS` 均 0 命中（只有 FULL 的无关串，如 0x1cabed1 是 `raw(0:FULL…)` 调试字串）。
- `work/sdlogic/upd_v27_plain/26_osdover.bin`：UTF-16LE `A\0P\0S\0` 54 命中（例：0x830e52 "Objektiv APS-C"、0x797064 阿语"…APS-C"——多为「APS-C 镜头」警告），`F\0U\0L\0L\0` 25 命中。**「图像区域」菜单的标签串未定位**（○）。
- 结论：改 OSD 需动 postboot/osdover 组件（非 app 数据），对 PD 机制 0 增益；只算「文案作弊」。

---

## 3. 推荐与上机（同 boot，单变量）

**前提（当前成功态）**：`T0[30]=10`、`T0[46]=10`、`T0[42]=18`、SDM10-A + T-D（`d1=d2=4`、`+8A=0` → H=284/94）。**首枪仍是 N1**（只 4 个 eSM 42→30）；本报告只给「N1 之外」。

**若走 N1b（首选）**：
1. 0 写：读 `0x4_172BDBA8`(f4)、`0x4_172BDBD0`(param)、`0x4_172BDBC4`(eSM=42)；读 T0[30]=10 确认 → 定命中 row66/67（f4=13, param 3B78/3BA0）还是 row94/95（f4=12, 3DA8/3DD0）。
2. 只改命中的那一对：eSM `42→30`，param 改成同 f4 的 APS-C 60p 行 param（13 → `3BC8`/`3BF0`；12 → `3DF8`/`3E20`）。回读。
3. FULL 16:9 60p 录 10 s：`0x4_172BDBC4`=30 → `0x4_0FA66970`=10 → 无 fatal/花屏 → 满幅 → 换距看 s16 随 D0 变。
4. 若 eSM 仍 42（行没被选）→ 「别处还有 selector」；若 fatal → 回写（或冷启动）；→ 转 K1（同效，不值得）或 new eSM 槽。
**若走 K1（1 word，备选）**：写 `0x4_1D271144`：`2a1703f4→52802014`；回读→同上判据。失败回滚写回 `2a1703f4`；冷启动亦可（DRAM 补丁）。注意副作用：其它模式选择异常。
**回滚**：所有改动写回原值即可；数据补丁冷启动掉电即消。

---

## 4. 结论

- 「改 key 选择器」≠ 一条 0x839D50 csel：**返回值还要过 0x83DF40→w24 闸**，`0x100` 被分类为 0 → 被 `0x83b144 mov w20,w23` 覆盖回去；单改 selector 是空枪（◆）。能落地的 key 改法是 **K1 一个 word（0x83b144）**，得到的是**和成功 APS-C 60p 逐字段相同的 row76**（连 param 都对上）。
- 「新建 row」：list1 **无空槽**、数组紧贴下一表、查表**首命中**→ 追加行永远输给 row66；要生效必须插入 index<66（或覆写早行）——**效果与 N1b 相同，不必折腾**。**它不会绕开 route A**：route A 的命运由「eSM42 的行指向 SDM10-A」决定，与「新行/旧行」无关。
- 「新 eSM/SDM 槽」：eSM 槽有空 32 个但 **eSM63 别名已败**（同构）；新 SDM 槽有空 8 个但无先例、要把 361 的 body+map+tg+VdOut 四件在别的 id 上再复制一遍（再+CE/ims）——收益不明，排最后。
- 「OSD 改名」不是机制路（app 无串、OSD 在 osdover、改了也不产 PD），只满足「菜单字面显示 FULL」的观感。
- **最可能一次成功**：**N1b 整行克隆**（把 N1 的 eSM 改 30 ＋ 把 FULL 行 param 对齐到同 f4 的 APS-C 60p 行）；次选 K1（1 word，等价结果，多代码变量）。两者之外的成功概率都 ≤15%。

**边界（○）**：`0x83df40(0x100)=0` 为逐指令静态推得（未跑 unicorn）；0x83d7f0 的 count 读取路径未运行确认；`w24!=0` special 支 handle 位型对容器类别的影响未验；OSD 图像区域菜单串未定位；eSM 槽尝试只引旧账、未新做运行。
