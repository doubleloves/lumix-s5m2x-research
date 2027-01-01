# round11 · offline：7 槽请求环 / snapshot 副本链 / H2f（fill 读的是不是 PD_CTX[6] 的 slot6？）

> 2026-12-18 09:20–09:40｜子代理 `slot-snapshot-h2f`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM/DRAM；**只新建本文件** `work/round11/offline_slot_snapshot_h2f_20261218.md`，未改其它任何文件；临时脚本只在 `/tmp/slotwork/`。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）；capstone 5.0.7 本轮新读 `0x37AF10–0x37B240`、`0x37B240–0x37B7A0`、`0x3796D0–0x379AE0`、`0x37D5C0–0x37DA40`、`0x37DC50–0x37DE40`、`0x37C400–0x37CA80`、`0x379AE0` 头部、`0x376FB8–0x377020`、`0x3465C0–0x346A60`。
> 地址口径：**file** = 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、`R=[S+0xC0]`、record 16 槽环基 `0x1_0FD61E18`（stride `0x96B8`）；**请求环** `0x1_15C21EF8`（7×0xDC）；`PD_CTX=0x1_15C22500`（7×0xE2B8）；`Punit=0x1_15C21A70`；`P_cur=0x1_0FDF8998`（固定 P 缓冲）；`arr2=0x1_0FDFBE30`（8×0x3498）。
> 证据级：**◆** 逐指令/逐字面量/纯算术/题面直读｜**◇** 控制流+读数自洽的强推断｜**○** 缺 live / 未证。
> 引据（只读）：`offline_coldhot_status_20261218.md`、`offline_h2_face_flag_20261218.md`、`offline_stageb_invalid_20261218.md`、`offline_fill_observability_20261218.md`、`offline_function_commit_fill_20261217.md`、`offline_record_table_20261217.md`、`offline_commit_fill_static2_20261217.md`、`offline_h3_quant_20261218.md`、`MASTER_CHAIN_BIBLE_20261218.md` §0.1/§3.3；a1rt 题面读数（09:20 状态）与 `pdmulti_60p_a1rt.txt`。

---

## 0. 一页纸（◆/◇/○，先看这 24 条）

### A. 7 槽请求环

1. **◆ `0x1_15C21EF8` 不是指针数组，是 7 个 `0xDC` 的请求描述符槽**（0x604 B，`0x1_15C21EF8..0x1_15C224FC`）；紧接着（正好在它之前）是 7 项回调表 `0x1_15C21E88 + slot*16 = {P 指针, 回调函数}`（7×16=0x70 B，表尾=`0x1_15C21EF8`）。另有 `0x1_15C21E80`=ready 标志、`0x1_15C21E7C`=一个 u16 计数（0x37AF10 内用，与 slot 无关）。
2. **◆ 槽结构（`0xDC`）关键字段**：`+0x00 u16 = slot`（0..6，**= ring 下标**，`0x37B650` 写入）；`+0x04 u32 = 1`（冷 tag；冷完成时被拷进 `PD_CTX[slot][0]`）；`+0x08..+0xAF` 是 desc 的请求体区，**0x379800 不写（BSS 保持 0；`0x37B240` 照样拷进 0xDC desc）**；`+0xC8 = P+0x6C`（key）、`+0xCC = P+0x70`、`+0xD0 = flag`（0=视频 A 路/1=静照 B 路）、`+0xD2/+0xD4/+0xD6` = 3×u16、`+0xD8` = 1×u8。**整个 entry 里没有任何指向 PD_CTX 的指针；PD_CTX 只由 `slot` 数值算出来。**
3. **◆ `0x1_15C8706D`（u8）= 分配游标（next）**：`0x37B650` 算 `idx=(byte[6D]+1)%7`，写 `u16[ring+idx*0xDC]=idx`，返回 `&ring[idx]`；**`0x37B6A0` 才把 `6D=entry[0]`**（并 `0x15C87070++`、写 `cb[idx]={P,fn}`、置 ready=1）。**BSS 初值 0 ⇒ 第一次分配的是 slot 1**（序列 1,2,3,4,5,6,0,1,…）。
4. **◆ `0x1_15C8706C`（u8）= 最后一次完成的 slot（cur）**：`0x37AF10@0x37af8c strb w6` 写，**冷、热完成都写**；另一写点 `0x37B720`（`6C=6D`，静态不可达）。全镜像字面量扫描里 **6C 只有写、没找到读者 ⇒ 只是记录/debug 字段，不驱动任何选择**。
5. **◆ 谁推进**：**6D 每次 `0x379800` 调用推进一次**（`0x379800` 内 `0x37B650`；caller 只有 `0x3469F0`（`0x3465C0` 内，视频事件 `0x939F40→0x93A278→0x3465C0`，且要求 `0x89AEF0()==0`）与 `0x38A5B8`（静照 `0x38A4E0`））。**6C 每次 `0x37AF10` 完成推进**（冷或热）。**都不是“每次 cold”**；也不是“每次 job 提交”（`0x37B240` 的 x4 门若拒掉，6D 早已在上一拍推进过）。
6. **◆ `0x37AF10` 选 slot**：`x0` = ring entry（`0x849700` 的 `[table_entry]→br` 传来的 `&ring[idx]`/`0x849740` 登记在 `0x16E658D8+idx*16`）；本函数先整块 `memcpy(sp+0x54 ← entry, 0xDC)`，`w6=u16[sp+0x54]` = **slot**；`x19` 是 **status**（`x1`）。**slot 不是从 x19/status 来的**；`x19` 只用于 `[x19]`=code、`[x19+8]`=DTO 指针。`cmp w6,#6; b.hi 0x37b190` 只是越界 log，之后仍照 w6 继续。
7. **◆ 0x37AF10 的冷/热**：`ldr w0,[x19]; cbz w0 → 0x37aff0`（冷）→ `memcpy(PD_CTX[slot]+8 ← DTO,0xE2B0)` → `0x37b02c bl 0x379ae0(ring_copy+0xB2, sp+0x110, PD_CTX[slot]+8)` → `PD_CTX[slot][0]=entry+4(=1)` → `0x37af70`；非 0（热）→ `PD_CTX[slot][0]=0x100|code`，不调 stage B。**两支汇合后都**：`0x37af8c strb w6,[6C]` → 按 slot 查 `cb[slot]={P,fn}` 调 `fn(P, &{code,PD_CTX[slot]})` → `0x37afb8..dc memcpy(DTO+0xC710 ← PD_CTX[slot]+0xC718,0x186C)`（block1→DTO，方向是回写）。
8. **◆ `0x37A3FC` 不是 slot**：它是 `0x379AE0` 的 **face 循环体**（`x20`=face=0/1，`0x37a230 ldrb w22,[flag]`；`cbz w22` 跳 flag=0 的 face；`0x37a3e8 mov x20,#1` 是 face1 入口）。一次 `0x379AE0` 的 slot 固定等于其 **arg2 = `PD_CTX[slot]+8`**（`x2`，来自 `0x37AF10` 的 `x20+8+PD_CTX_base`），`0x379AE0` 内不再读 ring/6C/6D。

### B. snapshot / fill / P

9. **◆ `0x37C400 fill(P,R)` 的 x0 是 P，不是 PD_CTX**：`0x37DDBC mov x0,x21`（x21=commit 的 P，自 `0x376FF0 ldr x0,[Punit]` 经 `0x376FF8..0x377c18 bl 0x37DCD0` 传下来）；`0x37C414 mov x22,x0`、`0x37C418 mov x21,x1`（R）。s16 读：`0x37c9fc..0x37ca04`：`x3 = x22 + 2·(x12 + w1)`，`x12=face·0xC36`（`0x37c7c4–c8`）、`w1=row·41+col`（`0x37c968`），`ldrsh w17,[x3,#0xC0]` ⇒ **`P+0xC0 + 2·(face·0xC36+idx)`**（face0=`P+0xC0`、face1=`P+0x192C`）。**fill 从头到尾不读 PD_CTX。**
10. **◆ snapshot `0x37DC50(src=PD_CTX[slot], dst=P)`**：`0x37dc60..70 memcpy(P+0xB0 ← PD_CTX[slot]+0xAEAC, 0x30D8)`；`0x37dc9c..a0 P+0xAC ← u32[PD_CTX[slot]+8]`；另 `P+0x3188←src+0xDF86(0x30B)`、`P+0xA8←u16[src+0xDF84]`。**⇒ P+0xC0 是 PD_CTX[slot]+0xAEBC 的一份拷贝（不同物理地址）**。caller 只在 0x3796D4/0x37976C（回调 A/B 的 **code==0** 支）→ 所以 hot 不 snapshot。
11. **◆ commit 顺序**：`0x37DDC0 bl fill(P,R)` → **之后** `0x37DDC8..d8 memcpy(R+0x61D0 ← P, 0x3498)` → `[R+4]=P+0x6C` → `memset(R+0x9668,0,0x4C)` → `byte[R]=1`。**⇒ `R+0x61D0` 是 fill 读过的同一份 P 的第三处拷贝（内容一致、地址不同）**；对 `S+0xC0=slot4`：`R=0x1_0FD878F8`，`R+0x61D0=0x1_0FD8DAC8`，**fill 实际 s16 在 `R+0x61D0+0xC0 = 0x1_0FD8DB88`**（block1 s16=`0x1_0FD8F3F4`）。
12. **◆ 三个 "P" 别混**（a1rt）：`Punit[0]`=`0x1_0FDFF2C8`=`arr2[1]`=`0x1_0FDFBE30+0x3498`（当前 snapshot P；`=P_cur+0x6930`）；`P_cur=0x1_0FDF8998` 是 `0x37DA40` 的**固定 P 缓冲**（`arr2 = P_cur+0x3498`），本窗 `Punit[0]` 不是它；**`P_obj`=record 槽内的 P 副本 `R+0x61D0`**（不是全局地址）。`Punit[0]+0xC0=0x1_0FDFF388`、`Punit[0]+0x192C=0x1_0FE00BF4`；`P_cur+0xC0=0x1_0FDF8A58`；`R(slot4)+0x61D0+0xC0=0x1_0FD8DB88`。
13. **◆ 勘误：`0x1_0FDF27C8 = P_cur−0x61D0` 不是对象/不是可读的 P**。`MASTER_CHAIN_BIBLE` §0.1/§3.3 把它叫 `P_obj` 并说它是 `0x380560/0x380580` 的 x0——本轮核对：**`0x380560` 的 x0 是 R**（`0x3883f8 ldr x0,[x21,#0xC0]`（x21=S）→`0x381d90` x0→`0x381dcc str x0,[sp,#0xc8]`→`0x38209c ldr x8,[sp,#0xc8]`→`0x382140 mov x0,x8`→`0x382144 bl 0x380fb0`→`0x380fc0 str x0,[sp,#0xd8]`→`0x381064 ldr x0,[sp,#0xd8]`→`0x381068 bl 0x380560`）。全镜像对 `0x1_0FDF27C8` 的 qword literal 命中 **0**。它只是把“R+0x61D0=P 副本”的偏移关系换算到 P_cur 的算术别名，**不能作为地址去读**。

### C. H2f 判定

14. **◆ H2f 的物理前提成立**：fill 读的是 **snapshot P 的副本**（`P+0xC0`，commit 后再在 `R+0x61D0` 留一份），**不是** `PD_CTX[6]+0xAEBC` 原位。因此“我们读的 PD_CTX[6] block0”与“fill 读的 s16”**在地址上确定不是同一处**；“内容是否相同”要靠 AC/时间链，不可由地址想当然。
15. **◇ H2f 结构上可能，但现有数据既不能证实也不能否定**：现有只有 `PD_CTX[6]` 的 s16 全 0x7FFF/u32 全 3、record T1/T2 全 0x00FF、`S+0xC0=slot4`、`Punit[0]=arr2[1]`；**没有** `R+0x61D0` 副本内容、`P+0xAC`、`PD_CTX[6]+8`、`0x15C8706C/6D` 当时值、其它 6 槽 block0、`R+0x6168..6B` ROI、任何 fill/snapshot/alloc 计数。**`S+0xC0=slot4` 是 16 槽 record 环槽（`(R−0x1_0FD61E18)/0x96B8=4`），与 PD_CTX[6] 是两套数组/两套下标，没有算术关系（更不能读成 PD_CTX[4]）**。
16. **◆ H2f 即使成立，也不能单独解释 a1rt 的 accept=0**：`S+0xC0=slot4` 且 `byte0[R]=1` 只能在“成功 commit 且已先跑过 fill(`0x37DDF8` 在 `0x37DDC0 bl fill` 之后)”时出现 ⇒ slot4 的这个 boot 至少 fill 过；T1/T2 全 0x00FF ⇒ **那次 fill 真正用的 snapshot（=R+0x61D0 副本）在 ROI 内也是全 0x7FFF（或 ROI 空）**。换言之 H2f 影响的是“我们该拿哪块 PD_CTX 当 fill 输入的证物”，不是“stage B 有没有写 valid”。
17. **◇ 为什么现在容易误判**：若“槽6”是凭 `0x15C8706C` 末值取的——6C 是**最后一次完成**（冷/热都写）的 slot，不是“最后一次 snapshot 的来源”；而且 (i) hot 完成不改 block0（保留更早 cold 的旧值），(ii) 快照后同槽可被后来的 cold 覆盖，(iii) **a1rt 录后还有 74 s preview-B（`w27p +11,021,614`、`nb7c +245,765`，行 721–2199）**，当前 `PD_CTX[6]` 很可能已被 preview-B 的 stage B 重写。⇒ 用**事后** `PD_CTX[6]` 的 block0 断言“录前最后一次 fill 的 s16 全 0x7FFF”**不成立/未证**。
18. **◆ 判定用读数（同 boot、只读）**：读 `copy = mem[R+0x61D0 .. +0x3498]`：`copy+0xC0` 的 ROI 内 n_valid、`copy+0xAC`（=snapshot 源槽的 AC）、`copy+0x6C`、`copy+0x191C+5..8`（=commit 用的 ROI，同 `R+0x6168..B`）。**若 `copy` 的 s16 与 `PD_CTX[6]+0xAEBC` 逐字相等且 `copy.AC==PD_CTX[6]+8` → 同一源/同一内容（H2f 否，至少对这一份成立）；若 `copy.s16` 不同（或 `copy.AC==PD_CTX[k]+8, k≠6`）→ H2f 成立且源槽=k。**
19. **◆ 顺带**：`S+0xC0` 是 `0x37DE40(Punit[0])` 每次 query 重算的返回值（key=`P+0x6C` 命中 record 槽且 `byte0!=0`）；单次 09:2x 的 slot4 不能反推 a1rt 录窗内一直用 slot4（H5 key drift + 无 `S+0xC0` 逐拍列）。录窗内 `6C/6D` 是否变过 = **○（a1rt 无计数；静态只有“会变”的写者）**。

### D. 下一枪（详见 §4）

20. **最小决定性一条**：`R+0x61D0` 的 **0x3498 B 整块**（不是再读 `PD_CTX[6]`）。先看 `copy+0xC0`（+`0x192C`）ROI 内 n_valid；看 `copy+0xAC`；把它与 `PD_CTX[6]+0xAEBC` 逐字节比（`memcmp(0x616B)`）。
21. **同拍字段**（同 boot，服务模式复位前）：`S+0xC0`、`R+4`、`R+0x6168..6B`、`R+0x61CC`、`R+0x61B8`；`Punit[0]`/`Punit[8]`、`Punit[0]+0xAC`/`+0x6C`/`+0xA0`/`+0xC0`；`PD_CTX[i][0]`、`PD_CTX[i]+8`、`PD_CTX[i]+0xAEBC` 的 n_valid（i=0..6 全读）；`0x15C8706C`、`0x15C8706D`、`0x15C87070`、`head=0x1_15C8898C`、`*0x1_0FA3B424`、`*0x1_15C02700`。
22. **探针一站**（下一轮 60p）：在 `0x37DC50` 入口记 `srcslot = (x0−0x1_15C22500)/0xE2B8` 与 `dst P`；在 `0x37DCD0` 入口记 `P` 与 `P+0xAC`；在 `0x37C400` 入口计数；在 `0x37B650`/`0x37AF10` 记 slot 直方图；在 `0x37DE40` 记返回 slot。**这样一次就能回答“fill 用的 snapshot 来自哪个 slot / 录窗内 slot 有没有转”。**
23. **判据一句话**：`copy.s16 == PD_CTX[6].s16` 且 `copy.AC==PD_CTX[6]+8` → 同一份（H2f ✗）；`copy.s16 != PD_CTX[6].s16` 或 `copy.AC` 指向别槽 → H2f ✓（以 copy 为准）；`copy` 全 invalid 而 `PD_CTX[6]` 也全 invalid → 仍不能说“录前最后 fill 就是槽6 那块”，只能说“内容相同”。
24. **不要**：把 `S+0xC0=slot4` 当 PD_CTX[4]；把 `0x15C8706C` 当 snapshot 源；把 `0x37A3FC` 当 slot 循环；把 `0x383B40`/`0x41a017948` 的 `call=commit`（AF drive cmd9，a1rt 134）当 `0x37DCD0` commit；把 `0x1_0FDF27C8` 当 P 去读 `+0xC0`。

---

## 1. 7 槽请求环：逐指令

### 1.1 结构总览（◆）

`0x1_15C21E88..0x1_15C21EF7` = **7 项回调表**（每项 16 B：`{P, fn}`），紧接着 `0x1_15C21EF8..0x1_15C224FC` = **7 项请求描述符**（每项 0xDC），再往后 4 B 空隙即 `PD_CTX` 基 `0x1_15C22500`（7 项×0xE2B8）。

| i | 请求环 entry `0x1_15C21EF8+i*0xDC` | 回调表 `0x1_15C21E88+i*16` | PD_CTX[i] `0x1_15C22500+i*0xE2B8` | block0 (+0xAEAC) | block0 s16 (+0xAEBC) | AC (+8) |
|---:|---:|---:|---:|---:|---:|---:|
| 0 | 0x1_15C21EF8 | 0x1_15C21E88 | 0x1_15C22500 | 0x1_15C2D3AC | 0x1_15C2D3BC | 0x1_15C22508 |
| 1 | 0x1_15C21FD4 | 0x1_15C21E98 | 0x1_15C307B8 | 0x1_15C3B664 | 0x1_15C3B674 | 0x1_15C307C0 |
| 2 | 0x1_15C220B0 | 0x1_15C21EA8 | 0x1_15C3EA70 | 0x1_15C4991C | 0x1_15C4992C | 0x1_15C3EA78 |
| 3 | 0x1_15C2218C | 0x1_15C21EB8 | 0x1_15C4CD28 | 0x1_15C57BD4 | 0x1_15C57BE4 | 0x1_15C4CD30 |
| 4 | 0x1_15C22268 | 0x1_15C21EC8 | 0x1_15C5AFE0 | 0x1_15C65E8C | 0x1_15C65E9C | 0x1_15C5AFE8 |
| 5 | 0x1_15C22344 | 0x1_15C21ED8 | 0x1_15C69298 | 0x1_15C74144 | 0x1_15C74154 | 0x1_15C692A0 |
| 6 | 0x1_15C22420 | 0x1_15C21EE8 | **0x1_15C77550** | **0x1_15C823FC** | **0x1_15C8240C** | 0x1_15C77558 |

- `PD_CTX[6]=0x1_15C22500+6×0xE2B8=0x1_15C77550`（◆ 算术）；`block0=+0xAEAC=0x1_15C823FC`；`block0 s16=+0xAEBC=0x1_15C8240C`；`u32=+0xB4D4=0x1_15C82A24`；`bit=+0xC100=0x1_15C83650`；`block1=+0xC718=0x1_15C83C68`；`block1 s16=+0xC728=0x1_15C83C78`。
- **`0x1_15C21EF8` 不是 7 个指针；`entry` 内无 PD_CTX 指针**。slot → PD_CTX 的换算是 `0x37af44 mov w20,#0xe2b8; 0x37af48 umull x20,w6,w20; 0x37af58 ldr x2,[0x37b000+0x200]=[0x37b200]=0x1_15C22500`。
- 全局字段（◆ 来自 literal qword dump）：`0x37b5f0→0x1_15C21E80`(ready)、`0x37b5f8→0x1_15C8706D`、`0x37b600→0x1_15C21EF8`(ring)、`0x37b608→0x1_15C87070`(alloc 计数)、`0x37b620→0x1_0F870000`(W)、`0x37b628→0x1_1CDB0F10`(=`file 0x37AF10`)、`0x37b690→0x1_15C8706D`、`0x37b698→0x1_15C21EF8`、`0x37b6f8/0x37b700/0x37b708/0x37b710→0x1_15C87070/0x1_15C8706D/0x1_15C21E88/0x1_15C21E80`、`0x37b230→0x1_15C8706C`、`0x37b238→0x1_15C21E88`、`0x37b780→0x1_15C8706C`、`0x37b768/770/778→0x1_15C21E80/0x1_15C8706D/0x1_15C22500`。

### 1.2 `0x37B650` — 取**下一个** slot（◆ 逐指令）

```
0x37b650 adrp x0,#0x37b000
0x37b654 ldr  x0,[x0,#0x690]        ; x0 = 0x1_15C8706D (alloc cursor)
0x37b658 ldrb w1,[x0]               ; prev = byte[6D]   (0..6; BSS 初 0)
0x37b65c add  w0,w1,#1
0x37b660 mov  w2,#7
0x37b664 udiv w1,w0,w2
0x37b668 msub w1,w1,w2,w0           ; w1 = (prev+1)%7
0x37b66c adrp x0,#0x37b000
0x37b670 ldr  x0,[x0,#0x698]        ; x0 = 0x1_15C21EF8 (ring)
0x37b674 sxtw x2,w1 ; mov x3,#0xdc ; mul x2,x2,x3
0x37b680 strh w1,[x0,x2]            ; ring[idx].u16[0] = idx
0x37b684 smull x1,w1,w3 ; add x0,x0,x1 ; ret   ; 返回 &ring[idx]
```
- **只写 `entry[0]`，不写 6D**；6D 在 `0x37B6A0` 才更新（见 1.3）。
- `0x37B650` 的 caller 只有 `0x379800@0x379820`（BL 全扫：`0x379820`）。`0x379800` 的 caller 只有 `0x3469F0`（`0x3465C0`）与 `0x38A5B8`（`0x38A4E0`）。
- 初值：`0x15C8706D` 是 BSS=0（全镜像未见别的显式写 0 站点；不改结论）⇒ **第一次分配得到 idx=1**。之后 2,3,4,5,6,0,1…（周期 7）。

### 1.3 `0x37B6A0` — 落 6D / 计数器 / 回调表 / ready（◆ 逐指令）

```
0x37b6a4 ldr x3,[x2,#0x6f8]   ; 0x1_15C87070
0x37b6a8 ldrb w0,[x0]         ; w0 = entry.u16[0] (刚由 0x37B650 写的 idx)
0x37b6ac ldr w2,[x3] ; add w2,w2,#1 ; str w2,[x3]   ; 0x15C87070++
0x37b6b4 ldr x4,[x1]          ; x1=&{P,fn}; x4=P
0x37b6c0 ldr x2,[x2,#0x700]   ; 0x1_15C8706D
0x37b6c4 strb w0,[x2]         ; 6D = entry[0] (=idx)
0x37b6c8 ldr x2,[x2,#0x708]   ; 0x1_15C21E88 回调表基
0x37b6d0 ubfiz x0,x0,#4,#8    ; idx*16
0x37b6d8 str x4,[x2,x0]       ; cb[idx][0] = P
0x37b6dc ldr x0,[x1,#8]       ; fn
0x37b6e4 str x0,[x3,#8]       ; cb[idx][1] = fn
0x37b6e8 ldr x0,[x0,#0x710]   ; 0x1_15C21E80
0x37b6f0 str w1,[x0]          ; ready = 1   (w1=1 from 0x37b6e0)
ret
```
- **`0x1_15C21E80` ready**：`set to 1` 在 `0x37B6A0`；`0=清` 在 `0x37B630`（caller `0x4ACE04`）；`0x37B240` 在入口 `ldr w1,[0x15C21E80]; cmp #1` 才走主路径（`==2` 先清 0；其它走 fallback `0x37b268`）。
- 回调表格式：`[0]=P`（snapshot 目的 P）、`[8]=fn`（视频 A=`0x3796D0`；静照 B=`0x379730`，由 `0x379800@0x37997c..0x379994` 按 `[x20+8]` csel 选；literal 在 `0x379aa8/0x379ab0`）。**先前文档把 [0] 叫 “ctx”；逐指令看它是 P 指针**（`0x37B6A0` 的 `x4=[x1]` 来自 `0x379800` 的 `[sp+0x50]=[x20+0x10]=P`）。

### 1.4 `0x379800` 究竟写 entry 的哪些字段（◆；给“槽里有什么”）

`x20`=调用方栈结构；`x20+0x10`=P（`0x3465C0` 路径是 `*(0x1_15C02700)` 非 0 时用它，否则 `arr2[cur]`）。

| entry 偏移 | 宽 | 值/来源 | 写地址 |
|---:|---|---|---|
| +0x00 | u16 | `slot=idx` | `0x37b680`（0x37B650） |
| +0x04 | u32 | `1`（冷 tag） | `0x37983c` |
| +0x08..+0xAF | — | **0x379800 不写这段**（BSS 保持 0；`pblm_gate_static` 的 ring+0x6E 永 0 ⇒ x4 路径 A 死）；0x37B240 仍把 +8..+0xAF 整段拷进 desc | — |
| +0x0C | u32 | `[x20]` | `0x379834` |
| +0xB0/+0xB2/+0xB4/+0xB6 | s16/u16/s16/u16 | cam+0x600/0x604 等 | `0x37988c..0x37993c` |
| +0xB8/+0xBC | u32/u32 | 0x7984b0(cam+0xB94,0x7b0630) / cam+0x600 | `0x379960/0x3798c0` |
| +0xC0 | u8 | `(cam+0xAA0 != 8)` | `0x379970` |
| +0xC4 | s16 | 计算值 | `0x379938` |
| +0xC8 | u32 | `P+0x6C`（key） | `0x379848` |
| +0xCC | u32 | `P+0x70` | `0x379854` |
| +0xD0 | u8 | `[x20+8]`（0=视频 A 路 / 1=静照 B 路） | `0x37985c` |
| +0xD2/+0xD4/+0xD6 | 3×u16 | `[x20+0x18/0x1a/0x1c]` | `0x379864/6c/74` |
| +0xD8 | u8 | `[x20+4]` | `0x37987c` |
| +0xDC | — | 结束 | — |

- 0x37B240 把 ring entry 的 `+8..+0xAF` 拷进栈上 desc（`0x37b32c..0x37b334 memcpy(sp+0x64, ring+8, 0xA8)`），`+0xC8/+0xCC` 读进 w26/w21（`0x37b2d8 ldp w26,w21,[x0,#0xc8]`），`+0xD0` `0x37b2d4`、`+0xD8` `0x37b338`、`+0xB4` `0x37b370`。**没有一处从 entry 取 PD_CTX 指针**。
- `0x37B240` 用 **当前 `0x15C8706D`**：`0x37b2b0 ldr x0,[0x37b000+0x5f8]=0x15C8706D; 0x37b2c4 ldrb w19,[x0]; 0x37b2c8 umaddl x23,w19,w23(0xdc),x2(ring)`。即它用的是“上一次 `0x3465C0→0x379800` 刚分配的那个 entry”。所以时间线是：
  `0x939F40 事件 → 0x376940(promote/build/commit) → 0x37B240(用当前 6D 的 entry 组请求) → 0x93A278 → 0x3465C0 → 0x379800(分配下一 idx，6D 前进，注册 cb[新idx])`。
  —— **6D 的推进发生在 0x3465C0 尾部的 0x379800**，比下一拍 0x37B240 早一步。

### 1.5 `0x37AF10` 的 slot / status 逐段（◆）

```
0x37af14 mov  x19,x1               ; x19 = status
0x37af18 mov  x2,#0xdc ; 0x37af1c mov x1,x0 ; 0x37af20 add x0,sp,#0x54 ; bl 0x10a4
                                  ; memcpy(sp+0x54, ring_entry, 0xDC)
0x37af34 ldrh w6,[sp,#0x54]        ; w6 = entry.u16[0] = slot
0x37af38 cmp  w6,#6 ; 0x37af3c b.hi 0x37b190   ; 越界 → log 后仍用 w6
0x37af44 mov  w20,#0xe2b8 ; 0x37af48 umull x20,w6,w20
0x37af4c ldr  w0,[x19]             ; code = status[0]
0x37af50 cbz  w0, 0x37aff0         ; 0 → COLD
   HOT: 0x37af68 add w0,w0,#0x100 ; str [PD_CTX+slot*0xE2B8] = 0x100|code
        0x37af70 ... → callback → 0x37afb8 memcpy(DTO+0xC710 ← PD_CTX[slot]+0xC718, 0x186C) → ret
   COLD:0x37affc ldr x1,[x19,#8]  ; DTO
        0x37b00c x22=PD_CTX[slot] ; 0x37b010 add x0,x22,#8
        0x37b014 memcpy(PD_CTX[slot]+8 ← DTO, 0xE2B0)
        0x37b018..28 x2=PD_CTX[slot]+8 ; x0=sp+0x54+0xB2 (ring 副本) ; x1=sp+0x110
        0x37b02c bl 0x379ae0
        0x37b1cc ldr w2,[sp,#0x58]  ; = entry+4 (=1)
        0x37b1d0 str w2,[PD_CTX+slot*0xE2B8]   ; PD_CTX[slot][0]=1
        0x37b1dc b 0x37af70
0x37af70 ldr w0,[x19] ; str w0,[sp,#0x40]      ; &{code}
        0x37af78 x0=[PD_CTX_base]; 0x37af7c x20+=x0
        0x37af80 str x20,[sp,#0x48]            ; &{code, PD_CTX[slot]}
        0x37af84 x0=[0x37b230]=0x15C8706C
        0x37af8c strb w6,[x0]                  ; 6C = slot (冷/热都写)
        0x37af94 x3=[0x37b238]=0x15C21E88
        0x37af98 x0=slot<<4 ; 0x37af9c x1=x3+x0
        0x37afa0 x2=[x1,#8] ; 0x37afa4 cbz x2
        0x37afa8 x1=sp+0x40 ; 0x37afac x0=[x3+x0] (=cb[slot].P) ; 0x37afb0 blr x2
```
- ⇒ **slot 只来自 `entry[0]`**；`x19`（status）只控制 cold/hot 与 code；**不是 x19→slot**。回调 `fn` 是 A/B 之一，收 `x0=P`、`x1=&{code, PD_CTX[slot]}`。
- 冷路径写 `PD_CTX[slot]+8 ← DTO 0xE2B0` 后立即用同 slot 地址（`x2=PD_CTX[slot]+8`）调 stage B。热路径 **不调** `0x379AE0`，也不 snapshot（回调里 code≠0 直接 ret）。

### 1.6 `0x37A3FC` 是 face 循环，不是 slot 循环（◆）

- `0x37a230 ldrb w22,[flag0]`；`0x37a238 cbnz w22,0x37a3fc` → face0 直接进 `0x37A3FC` 体；
- face0 收尾 `0x37a258 cbz x20,0x37a3e8` → `0x37a3e8 mov x20,#1`、`0x37a3f0 ldrb w22,[flag1]`、`0x37a3f8 cbz w22,0x37a23c`、`0x37a3fc` 体。
- `x30=face·0x281C`；s16 写 `x21 + 0xAEB4 + 2·(face·0xC36+idx)`（x21=PD_CTX[slot]+8）= `PD_CTX[slot]+0xAEBC` / `+0xC728`。⇒ **x20 只 0/1；slot 全程固定为 `arg2=PD_CTX[slot]+8` 里的那个 slot**。`0x37A3FC` 与 ring/6C/6D 无关。

### 1.7 下标速查（别混；◆）

| 下标/指针 | 地址 | 含义 | 谁写 |
|---|---:|---|---|
| **7 槽请求环分配游标** | `0x1_15C8706D` (u8) | `next`；最近分配的 ring idx（=下一次 0x37B240 用的 entry） | `0x37B6A0@0x37b6c4`（=entry[0]；entry[0] 由 `0x37B650@0x37b680`） |
| **7 槽最后完成 slot** | `0x1_15C8706C` (u8) | 最近一次 `0x37AF10` 的 slot（冷/热） | `0x37AF10@0x37af8c`；`0x37B720@0x37b75c`（=6D，静态不可达） |
| 7 槽分配计数 | `0x1_15C87070` (u32) | 每次分配 +1 | `0x37B6A0@0x37b6b8` |
| 7 槽 ready | `0x1_15C21E80` (u32) | 1=可走主路 | `0x37B6A0@0x37b6f0`=1；`0x37B630`=0 |
| **16 槽 record 环 head** | `0x1_15C8898C` (u8) | push 游标，`(head+1)&15` | `0x37D5C0@0x37d918`、`0x37DA40@0x37dbec` |
| arr2 8 槽 P 环 cur/next | `0x1_15C8898D` / `0x1_15C8898E` | `0x37D9E0` 取 `arr2[cur]`；`0x37D5C0` 换 cur/next | `0x37D5C0@0x37d6a0/0x37d6b4` |
| 5 槽 DTO/job idx | `0x1_16EA68A4`（`0x8A1010` 计数）%5 | 独立小环（0..4） | `0x8A1010` |
| **record 环当前槽 R** | `[S+0xC0]`（`0x1_15C89498`） | **R=0x1_0FD61E18+slot·0x96B8**；本窗=**slot4=0x1_0FD878F8** | `0x389544` / `0x38A068` ← `0x37DE40(Punit[0])` |

> 常见混读：`S+0xC0` 的 “slot4” = **record 16 槽环的第 4 槽**，不是 `PD_CTX[4]`（0x1_15C5AFE0），更不是 `PD_CTX[6]`。纪录：`R=0x1_0FD878F8`；`R+(0x1_0FD878F8−0x1_0FD61E18)/0x96B8=4`（整数，◆）。

### 1.8 轮转频率（结论）

- **6D**：每个 `0x379800` 一次。视频路径的 `0x379800` 在 `0x3465C0` 内、`0x93A278` 调用、**要求 `0x89AEF0()==0`**（`0x93A024..0x93A034: bl 0x89AEF0; tst w0,#0xff; b.eq 0x93A278`）。⇒ 不是“每 job 一次”，不是“每 cold 一次”；如果 0x3465C0 没跑，6D 不动。
- **6C**：每次 `0x37AF10` 完成（无论 cold/hot）一次；不保证与某次 fill/snapshot 对应。
- **一次 job 的 slot 在提交前就已确定**（0x379800 分配 entry[0]=idx；0x37B240 用 6D 的 entry；0x37AF10 用 entry[0]）。所以“错槽”只能来自“拿了一个旧 entry 的 slot / 回调与 job 的对应被打乱 / 我们读错地址”，不是 0x37AF10 临时选 slot。
- a1rt **录窗内 6C/6D 是否变过 = ○**：a1rt 32 列没有 6C/6D/计数；`e390` 与 `0x3465C0` 不是同一链。`0x89AEF0()==0` 是否在 REC 成立也未采。**不能由 “w27p 冻” 推出 “6D 没动”**（w27p 是 0x714820 的门；6D 的推进在 0x3465C0 的 0x379800，两者不同链）。

---

## 2. snapshot / fill / P 的拷贝关系

### 2.1 `0x37C400(P,R)` 实参与 s16 地址（◆）

- 调用：`0x37DCD0` 内 `x21=P`（函数入口 `x0`，`0x37dd6c mov x21,x0`）；`0x37ddb8 x1=x22+x19`（R=`slot*0x96B8` 加 base）；`0x37ddbc mov x0,x21`；`0x37ddc0 bl 0x37C400`。
- 入口：`0x37c414 mov x22,x0`（**P**）；`0x37c418 mov x21,x1`（**R**）。
- s16 读数（主循环）：
  ```
  0x37c7b0 sxtw x12,w28 ; 0x37c7c4 mov x0,#0xc36 ; 0x37c7c8 mul x12,x12,x0   ; x12=face*0xC36
  0x37c968 add w1,w5,w1      ; w5=row*41, w1=col → w1=row*41+col
  0x37c9f8 sxtw x0,w1 ; 0x37c9fc add x3,x12,x0 ; 0x37ca00 add x3,x22,x3,lsl#1
  0x37ca04 ldrsh w17,[x3,#0xc0]          ; P + 0xC0 + 2*(face*0xC36+idx)
  0x37ca08 cmp w17,w16(#0x7fff) ; 0x37ca0c b.ne 0x37c97c
  ```
- ⇒ **`fill` 的 s16 源：face0 = `P+0xC0`、face1 = `P+0x192C`（`0x37ca44 add x30,x30,#0x30B`/`0x37ca60 add x0,x0,#0xC36` 扫 face）**；`P` 是函数实参（当前 `Punit[0]`），不是 R、不是 PD_CTX。ROI 行/列来自 `R+0x6168..6B`（`0x37c47c/0x37c7d8` 等），`idx=row*41+col`，不是 W 紧排。

### 2.2 `0x37DC50` snapshot：P+0xC0 从哪来（◆）

```
0x37dc58 mov x19,x0    ; src = PD_CTX[slot]
0x37dc5c mov x20,x1    ; dst = P
0x37dc60..70 memcpy(dst+0xB0, src+0xAEAC, 0x30D8)
0x37dc74..88 memcpy(dst+0x3188, src+0xDF86, 0x30B)   ; cover
0x37dc8c..94 dst+0xA8 = u16[src+0xDF84]              ; lens/F
0x37dc9c..a0 dst+0xAC = u32[src+8]                    ; AC / src8
```
- 因为 block0=`P+0xB0`（0x30D8 里含 s16 @ +0x10），所以 **`P+0xC0` == 快照那一刻 `PD_CTX[slot]+0xAEBC` 的内容**。callers：`0x3796F4`（`0x3796D0` A 路）、`0x37976C`（`0x379730` B 路）；二者都是 **`ldr w1,[x1]`（status code）==0 才调**（`0x3796d8..dc` / `0x379744..48`）。hot 不 snapshot。
- 快照 `dst P` = 回调表 `[0]` 的 P；A 路是 `0x3465C0` 传入的 `data`（`[0x1_15C02700]` 非 0 则取它，否则 `0x37D9E0` 返回的 `arr2[cur]`）；B 路是固定 `P_cur`（`0x37DA40` 建，0x38A4E0 传）。**a1rt 的 Punit[0]=arr2[1] ⇒ A 路/P 环，不是 P_cur。**

### 2.3 commit 的次序（◆；H2f 的关键）

```
0x37ddc0 bl 0x37c400            ; fill(P, R)   ← 读 P+0xC0
0x37ddc4 mov x2,#0x3498
0x37ddc8 mov x1,x21             ; src = P
0x37ddcc ldr w0,[x21,#0x6c]
0x37ddd0 str w0,[x20,#4]        ; R+4 = P+0x6C (key)
0x37ddd4 add x0,x23,#0x1d0      ; dst = R+0x61D0
0x37ddd8 bl 0x10a4             ; memcpy(R+0x61D0 ← P, 0x3498)
0x37ddDC..f0 memset(R+0x9668,0,0x4C)
0x37ddf4 mov w0,#1 ; 0x37ddf8 strb w0,[x20]   ; byte0[R]=1
```
- **`R+0x61D0` 是 commit 时 P 的整块拷贝，写在 fill 之后**；它 +0xC0 就是那次 fill 读的 s16（逐字节相同）。R 是 16 槽 record 环槽，故**这个副本稳定保存在 record 槽里**，是事后可读的“fill 输入证据”。
- 对 `S+0xC0=slot4`（R=0x1_0FD878F8）：`R+0x61D0=0x1_0FD8DAC8`；`R+0x61D0+0xAC=0x1_0FD8DB74`（copy AC）；`+0xC0=0x1_0FD8DB88`（face0 s16）；`+0x191C=0x1_0FD8F3E4`；`+0x192C=0x1_0FD8F3F4`。记录表：`R+8`（face0 rec 基）、`R+0x30B8`（face1 rec 基）、`R+0x14`/`R+0x30C4`（score idx0）。
- commit 之后，**Punit[0] 可能被后续 snapshot/arr2 改写**；`R+0x61D0` 要到同一 record 槽再次被 commit（key 同）才会变。⇒ 要问“fill 当时读了什么”，问 `R+0x61D0`，不要问 `Punit[0]` 或 `PD_CTX[6]`。

### 2.4 三个 P / 真实地址表（◆）

`arr2 = P_cur+0x3498`（0x1_0FDF8998+0x3498=0x1_0FDFBE30，算术核对）。`arr2[1]=0x1_0FDFF2C8`；题面 a1rt `Punit[0]` 正是它。

| 名字 | 基址 | block0 head `+0xB0` | s16 `+0xC0` | block1 head `+0x191C` | s16 `+0x192C` |
|---|---:|---:|---:|---:|---:|
| **Punit[0]（a1rt）** = arr2[1] | 0x1_0FDFF2C8 | 0x1_0FDFF378 | **0x1_0FDFF388** | 0x1_0FE00BE4 | 0x1_0FE00BF4 |
| P_cur（固定缓冲） | 0x1_0FDF8998 | 0x1_0FDF8A48 | **0x1_0FDF8A58** | 0x1_0FDFA2B4 | 0x1_0FDFA2C4 |
| record 槽 P 副本（slot4） | 0x1_0FD8DAC8 | 0x1_0FD8DB78 | **0x1_0FD8DB88** | 0x1_0FD8F3E4 | 0x1_0FD8F3F4 |
| PD_CTX[6] block0（原位） | — | **0x1_15C823FC** | 0x1_15C8240C | 0x1_15C83C68 | 0x1_15C83C78 |

- P 关键字段：`P+0x6C` key、`P+0xAC` AC、`P+0xA0` commit enable（`0x376ff8` 读；=0 才 commit）、`P+0xB0` recval0、`P+0x94`（恒 0 死支）、`P+0xC0` s16[779]、`P+0x191C` block1 头（+5..+8=ROI）。
- **`0x1_0FDF27C8` 不是 P**：等于 `P_cur−0x61D0`，全镜像 qword literal 0 命中；`0x380560` 的 x0=**R**（路径 `0x3883f8→0x381d90 x0→[0x381dcc sp+0xc8]→0x380fb0 x8→[0x380fc0 sp+0xd8]→0x381068`）。`MASTER_CHAIN_BIBLE` §0.1/§3.3 的 “`P_obj`=`P_cur−0x61D0`、0x380560 的 x0” 应读作**按 R 的偏移对齐的算术别名**，不是可加载对象；按此地址读 `+0xC0`（0x1_0FDF2888）不是 P+0xC0。
- 校正（沿用 H2f 表）：**“P_obj” 在本报告一律指 `R+0x61D0` 的副本**；与 `Punit[0]`、`P_cur` 三者地址互不相等。

---

## 3. H2f 判定

### 3.1 H2f 的两种形态（◆ 结构 / ◇ 可能）

**H2f = “我们读的 `PD_CTX[6]` block0（0x1_15C823FC）不是 fill 实际读的那份 s16”**。它至少有两种可能：

| 形态 | 机制 | 需要什么 | 现有数据 |
|---|---|---|---|
| **f1 源槽不是 6** | 最后一次写 record slot4 的 snapshot 来自 `PD_CTX[k]`（k≠6）；读的 slot6 block0 是另一回 cold 写的 | `copy.AC=PD_CTX[k]+8`、`copy.s16=PD_CTX[k].s16` | ○ 未读 copy/AC |
| **f2 同槽但被后来的 cold 覆盖** | snapshot 来自 slot6，但之后 preview-B 的 cold 又写 slot6 block0（或 hot 留在旧值） | `copy.s16 != PD_CTX[6].s16`，`copy.AC` 是旧 AC | ○ 未读 copy；a1rt 录后有 74 s preview-B |
| **f3 槽号误认（6C≠源）** | 6C 是最后完成 slot（冷/热都写、可在 snapshot 后继续变），不是 snapshot 源；hot 不写 block0 但更新 6C | `0x15C8706C/6D`、7 槽 status | ○ 未读 |

**共同点**：fill 读的是 `P+0xC0`（`R+0x61D0` 副本），**不是** `PD_CTX[slot]+0xAEBC` 原位（◆）。所以“地址同一”这个默认前提本身不成立——内容相同是 **conditional**（必须靠 2.2 的 copy 链证明），不是自动成立。

### 3.2 现有数据能判什么、不能判什么

**能判（◆）：**
- `S+0xC0=slot4` → `R=0x1_0FD878F8` 且 `byte0[R]=1`。而 `byte0=1` 的唯一写者 `0x37DDF8` 在 `0x37DDC0 bl fill` **之后** ⇒ 本 boot 至少对 slot4 成功 commit 过 ⇒ slot4 至少 fill 过一次。
- `record T1/T2 全 0x00FF`（= fill reset 值）⇒ 最后一次写 slot4 的 fill **没有在 ROI 内写出任何一个 score** ⇒ 它当时的 snapshot 在 ROI 内全为 0x7FFF（或 ROI 为空；ROI 未读 ○）。
- `PD_CTX[6]` 的 block0 s16 全 0x7FFF、u32 全 3 ⇒ slot6 曾被某次 **cold** stage B 整块（779 格）写为 invalid。**但不说明这次 cold 与最后一次 fill 的先后**。
- `Punit[0]=0x1_0FDFF2C8=arr2[1]`、`P_cur=0x1_0FDF8998` ⇒ 用的是 arr2 A 路的 snapshot P（不是固定 P_cur）。

**不能判（○）：**
- fill 用的 snapshot 来自哪个 PD_CTX slot（需 `copy.AC=0x1_0FD8DB74` 比 `PD_CTX[i]+8`，或 snapshot 计数）。
- 读的 `PD_CTX[6]` 是否等于最后一次 fill 的源（需 `memcmp(copy.s16, PD_CTX[6].s16)`；现无 copy 数据）。
- a1rt 录窗内 slot 是否转过（无 6C/6D/alloc 计数；`0x3465C0` 的 `0x89AEF0()==0` 门未采）。
- “录前最后一次 fill” 是哪个 slot / 哪次 commit（无 commit/fill/snapshot 计数器；`call=commit=134` 是 **0x383B40 AF drive cmd9，不是 `0x37DCD0`**，见 `offline_fill_observability` §1.1 #13–14）。
- `record T1/T2` 的 ROI 是否为空（`R+0x6168..6B` 未读）。
- a1rt block1 的 s16/u32（未读；`offline_h3_quant` 已列盲点）。

**为什么 `S+0xC0 slot4` 与 `PD_CTX[6]` 没有关系**：前者是 16 槽 record 环（0x1_0FD61E18+4×0x96B8=0x1_0FD878F8），后者是 7 槽 PD_CTX（0x1_15C22500+6×0xE2B8=0x1_15C77550）；两套数组、两套下标写法（0x96B8 vs 0xE2B8），索引之间无公式。record 槽号来自 head/查 key，PD_CTX 槽号来自请求环分配；**二者只能通过 `R+0x61D0` 的 P 副本（+0xAC）间接对上**。

### 3.3 H2f 是否可能、是否是 a1rt 的解释

- **可能（◇）**：结构上 fill 读 copy 非原位；另外 (i) 6C 可在 snapshot 后继续变（hot 也写）、(ii) 6C 是“最后完成”而非“最后 snapshot”、(iii) a1rt 录后 74 s preview-B（`w27p +11,021,614`、`nb7c +245,765`）会重新写 PD_CTX 槽，**当前 `PD_CTX[6]` 的 block0 很可能是 preview-B 的产物，而不是录前那次 fill 的源**。⇒ 拿它当“录前最后 fill 的 s16”是**未经证明的**（如果直读确实发生在 2199 行之后）。
- **但不是 accept=0 的独立解释（◆/◇）**：无论 H2f 真/假，`record T1/T2 全 0x00FF` + `byte0[R]=1` 已要求**实际 fill 输入（`copy`）在 ROI 内全 invalid**（或 ROI 空）。若 H2f 为真且 copy 有 valid，record 就应出现 score，与观测矛盾。⇒ H2f 只影响“该用哪块当证物/该数哪个槽”，**不能把“stage B 全 invalid”翻成“stage B 其实 valid”**（除非同时 ROI 空 / fill 未按 ROI 跑）。
- **prior（◇）**：正常链路（cold stage B → 回调 snapshot → 下一拍 promote/commit → fill）内，snapshot 与 fill 相邻且同 P；**H2f 需额外的 “跨拍覆盖 / 槽误认 / 事后读” 三个条件之一**，并非常态。但 a1rt 正好有“录后 74s preview-B + 事后直读”，所以这个条件**不可忽略**。
- **判定：目前只能标 ◇/○：H2f 可能且未被现有数据排除；也不能确认。** 决定性读数见 §4。

### 3.4 H2f 与其它 H2 子案的关系（一句）

`offline_h2_face_flag` §E 的 H2a–H2h 表里，H2f 是唯一“不是 stage B 写错，而是我们读的不是它写的那份”的案子。它与 H2c（block1 有 valid 只读 block0）不同：H2c 是**同一 snapshot/blocks**内的 face 不对称；H2f 是**时间/槽/副本**错位。二者可叠加（copy block1 未读等）。

---

## 4. 下一枪（最小读数 + 预注册判据）

### 4.1 同 boot 只读（不改行为；服务模式复位前；先记 `S+0xC0` 读时值）

按优先级（◆ 每项都给地址/判据）：

1. **`R+0x61D0` 0x3498 B 整块**（`R=[S+0xC0]`；slot4 时 `0x1_0FD8DAC8`）——**本枪的第一决定项**。
   - `R+0x61D0+0xAC`：copy AC（=snapshot 源 `PD_CTX[k]+8`）。与 7 槽 `PD_CTX[i]+8` 比 ⇒ k。
   - `R+0x61D0+0xC0` 与 `R+0x61D0+0x192C`：copy 的 s16[779]；按 `R+0x6168..6B`（ROI）数 `n_valid`；与 `PD_CTX[6]+0xAEBC` 做 `memcmp(0x616B)`。
   - `R+0x61D0+0x6C`（key）、`+0xA0`（commit enable）、`+0xB0`（recval0=0）、`+0x191C+5..8`（ROI）、`+0x3188`（cover）。
2. **`R+0x6168..6B`** ROI（col0,row0,W,H；先确认是否 (0,0,41,19)）、`R+4` key、`R+0x61CC` anchor、`R+0x61B8` K。
3. **`PD_CTX[6]`**：`+8` AC、`+0xAEAC..+0x30D8` block0 整块（s16/u32/bit）、`+0xC718` block1 头/s16、`[0]` status。并把 **i=0..6 全部**读：`PD_CTX[i][0]`（0/1/0x1xx）、`PD_CTX[i]+8`、`PD_CTX[i]+0xAEBC` 的 n_valid（i=0..6，各 779 s16 或先 n_valid/u32 hist）。
4. **轮转现场**：`0x1_15C8706C`、`0x1_15C8706D`、`0x1_15C87070`、`head=0x1_15C8898C`、`cur/next=0x1_15C8898D/8E`；`Punit[0]`、`Punit[8]`、`*0x1_15C02700`、`*0x1_0FA3B424`。
   - `Punit[0]+0xAC/0x6C/0xA0/0xC0`；`memcmp(Punit[0], R+0x61D0, 0x3498)`（相等→P 自那次 commit 未变，可直接用 Punit[0] 代 copy；不等→只能信 copy）。
5. （可选）`0x1_15C21E80` ready、`0x1_15C21E7C`。

### 4.2 下一轮 60p 探针（若要钉死“哪个 slot/是否转过”）

| 站（file） | 记什么 | 回答 |
|---|---|---|
| `0x37DC50` 入口 (0x37dc58) | `srcslot=(x0−0x1_15C22500)/0xE2B8`；`x0/x1` 指针；与随后 `0x37DCD0` 的 P 对上 | fill 的真实源槽（H2f 直证） |
| `0x37DCD0` 入口 / `0x37DDC0` 前 | 计数（dedup/pass/nofind）、`P` 指针、`P+0xAC`、`P+0x6C`、`Punit[0]` vs `Punit[8]` | pass 数、AC 进展、P 身份 |
| `0x37C400` 入口 | 入口计数（fill 有无）；可加 `x0` P 和 `R` | fill 率 |
| `0x37B650` 入口 / `0x37B6A0` | 分配次数（6D 前进次数）、`entry[0]` 直方图 | 录窗内 slot 是否转 |
| `0x37AF10` 入口 | `w6` slot 直方图 + status[0] 0..8 直方图（`0x37AF4C`） | 完成槽、cold/hot 比例 |
| `0x37DE40` 返回 | `S+0xC0` slot（0..15）直方图 | 逐拍 record 槽（H5/换槽） |
| `0x37D310` 入口 | re-init 计数 | 是否清过 record 环 |

### 4.3 预注册判据（if → then；同 boot 只读，无需新计数即可判 H2f）

| 读数 | 结论 |
|---|---|
| `copy.s16` ROI 内 **全 0x7FFF** 且 `copy.AC == PD_CTX[6]+8`，且 `PD_CTX[6].s16` 同 copy | **H2f ✗（至少这一份=槽6）**；“录前最后 fill 的 s16 全 0x7FFF” 可以作为对槽6 的陈述（但仍不证明时间在录前）。 |
| `copy.s16 != PD_CTX[6].s16`（`memcmp(0x616B)≠0`） | **H2f ✓**：我们读的 `PD_CTX[6]` 不是 fill 读的那份；以 copy 为准重算 valid/w11；源槽见 copy.AC 匹配。 |
| `copy.AC == PD_CTX[k]+8`（k≠6）且 `copy.s16` 有 valid | **H2f ✓ + 源槽=k**：之前用槽6 0x7FFF 做的归因作废。 |
| `copy.s16` ROI 内有 valid，而 record T1/T2 仍全 0x00FF | 不是 H2f：查 ROI 是否覆盖、fill 是否真跑、record 偏移/face（0x37C400/0x37C9E4）。 |
| `copy.AC == 0xFFFFFFFF` / 不对应任何槽 | snapshot 已被预置/覆盖；看 `*0x1_0FA3B424`、Punit、6C/6D 历史。 |
| `0x15C8706C != 6` | 若“槽6”来自 6C，则连“最后完成槽”都不是；重定槽。 |
| `0x15C8706D != 6` 且 `0x15C87070` 大 | 6D 推进过（但仅说明“分配过”，不等于 record 槽变过）。 |
| `0x37DE40`/`S+0xC0` 后续 hist 多次变 | record 槽轮转（H5），`slot4` 只是一瞬。 |

### 4.4 不要做 / 易错点

- 不要用 `S+0xC0=slot4` 去索引 `PD_CTX[4]` 或 `PD_CTX[6]`；不要把 `R+0x61D0` 的 `P_obj` 与 `P_cur` / `Punit[0]` 当同义。
- 不要在服务模式复位后再读 `S+0xC0`（复位会清 0；`0x37D310` 也会清 record byte0 ⇒ post-hoc 读会看到 0）。
- 不要把 `0x1_15C21EF8` 当“7 个 PD_CTX 指针”；它无指针，slot 是 entry 的 u16。
- 不要用 `0x15C8706C`（只写 debug 字段）做“最后 snapshot 源”；用 `copy.AC` / snapshot 计数。
- 不要把 `call/commit` 列（`0x41a017948=0x383B40`，AF drive cmd9）当 `0x37DCD0`；a1rt 的 `134` 与此无关。

---

## 5. 复算 / 证据（只读可复跑）

```python
# /tmp/slotwork/dumpcode.py：capstone 5.0.7 读 work/compress_pr_app.bin
#   VA = file + 0x1_1CA36000
# 关键 1：0x37B650 / 0x37B6A0 的 literal 表
#   0x37b690=0x115c8706d, 0x37b698=0x115c21ef8, 0x37b6f8=0x115c87070,
#   0x37b700=0x115c8706d, 0x37b708=0x115c21e88, 0x37b710=0x115c21e80
# 关键 2：0x37AF10 的 literal 表
#   0x37b200=0x115c22500, 0x37b210=0x115c87074, 0x37b218=0x115c21e7c,
#   0x37b230=0x115c8706c, 0x37b238=0x115c21e88
# 关键 3：0x37DC50 / 0x37DCD0 / 0x37C400 的字面量
#   0x37de18=0x10fa3b424, 0x37de20=0x115c8898c, 0x37de28=0x10fd61e18,
#   0x37de30=0x115c0c1e0
#   0x37d2d0=0x10f870000, 0x37d2d8=0x115c8898c, 0x37d2e0=0x10fd61e18,
#   0x37d2f0=0x115c87120, 0x37d300=0x115c88978
# 关键 4：0x37D5C0 的 literal 表
#   0x37d970=0x115c0c1e0, 0x37d978=0x115c87079, 0x37d980=0x115c8898d,
#   0x37d988=0x115c8898e, 0x37d990=0x115c87078, 0x37d998=0x10fdfbe30,
#   0x37d9a0=0x1172bc3e0
# 关键 5：0x3465C0 → 0x379800 的 stack struct
#   0x346a10=0x115c02700 (x20+0x10=P 覆盖指针), 0x346a20=0x1172bc3e0
# 关键 6：x0 到 0x380560 的路径
#   0x3883f8 ldr x0,[x21,#0xc0] → 0x381dcc str x0,[sp,#0xc8] → 0x38209c ldr x8,[sp,#0xc8]
#   → 0x382144 bl 0x380fb0 → 0x380fc0 str x0,[sp,#0xd8] → 0x381064 ldr x0,[sp,#0xd8] → 0x381068 bl 0x380560
# 关键 7：a1rt 复算（同前）
#   rows 229..719: w27p/nb7c Δ=0；skip_score 719=256,580；accept=0
#   rows 720..2199: w27p +11,021,614；nb7c +245,765
# 关键 8：地址算术（Python）
#   0x1_15C22500 + i*0xE2B8 → i6=0x1_15C77550; +0xAEAC=0x1_15C823FC; +0xAEBC=0x1_15C8240C
#   0x1_0FD61E18 + 4*0x96B8 = 0x1_0FD878F8; +0x61D0=0x1_0FD8DAC8; +0x61D0+0xC0=0x1_0FD8DB88
#   0x1_0FDFBE30 + 0x3498 = 0x1_0FDFF2C8; +0xC0=0x1_0FDFF388; +0x192C=0x1_0FE00BF4
#   0x1_0FDF8998 - 0x61D0 = 0x1_0FDF27C8 (0 literal 命中)
```

- 本轮 capstone 复核：`0x37AF10`、`0x37B240`、`0x37B650`、`0x37B6A0`、`0x37D5C0`（cur/next 段）、`0x37D9E0`、`0x37DC50`、`0x37DCD0`、`0x37C400`（s16 读段）、`0x3796D0/0x379730`、`0x379800`、`0x376FB8–0x377020`、`0x3465C0–0x346A00` 全逐条；未跑动态、未改任何字节。
- 仅写本文件（`work/round11/offline_slot_snapshot_h2f_20261218.md`）；临时脚本在 `/tmp/slotwork/`。

---

## 6. 仍未决（○）

1. **a1rt 录前最后一次 fill 的源槽**：未知。需 `R+0x61D0+0xAC` 与 7 槽 `+8` 对照，或 snapshot 计数（§4）。
2. **`R+0x61D0` 的副本 s16 / AC / ROI**：未读；这是 H2f 唯一决定性读数。
3. **a1rt 录窗内 6C/6D 是否变过**：无 a1rt 列；静态只说“会随 0x379800/0x37AF10 变”。需 6C/6D/alloc 计数。
4. **a1rt 的 PD_CTX 全部 7 槽状态/block 内容**：只读了槽6 block0；其它 6 槽 (0..5) 未读；block1 未读。
5. **a1rt 录后 74 s preview-B 后 PD_CTX[6] 是否被覆盖**：时间戳/直读时刻未落盘；无法判定现读 block0 是否=录前最后 fill 的源。
6. **`S+0xC0=slot4` 在 a1rt 是否持续**：单点读，无 hist。
7. **a1rt 的 ROI（R+0x6168..6B）**：未读；“record 全 0xFF 是由于 s16 全 invalid 还是 ROI 0 行”未分。
8. **`0x15C8706C` 是否真的只写不读**：字面量扫描 0 读者；不排除有间接/计算地址读法（未全镜像穷举）——但即便有人读，也不改变“最后完成 slot ≠ snapshot 源”的语义。
