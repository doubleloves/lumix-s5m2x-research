# round11 · offline：S30 读的 P block 与 R copy（T2/b1）的关系 —— P/R 两代错位 + S14 语义 + 下一枪读法

> 2026-12-18 18:32–18:55｜子代理 `p-block-vs-r-copy`｜**全程只读离线**：未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM；**只新建本文件** `work/round11/offline_pblock_vs_rcopy_20261218.md`，未改其它任何文件；临时计算只在内存。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`，capstone 5.0.7 本轮新读 `0x389390–0x389BE8`、`0x3830A0–0x383110`、`0x3837E0–0x383850`、`0x388310–0x388F00`、`0x376FB8–0x377020`、`0x3796D0–0x379800`、`0x37D5C0–0x37D820`、`0x37D9E0–0x37DA20`、`0x37DC50–0x37DCA8`、`0x37DCD0–0x37DE20`、`0x37DE40–0x37DF50`、`0x38A620–0x38A660`）。
> 数据：`ns5_rec_175136.{json,T1,T2,b0,b1}`、`ns5_rec_175508.{json,T1,T2,b0,b1,u0,u1}`、`ns4_pre_rec_T2.raw`/`ns4_pre_rec_b0/b1`、`pdmulti_60p_ns4.txt`、`ns1_t0_ns1_123107.json`、`ns1_t0_ns2_125540.json`、`drv_read_60p_rec.json`/`pd4_read_60p_rec.json`/`postgate_read_60p.json`。
> 被读：`offline_pool_quality_20261218.md`、`offline_rec_s16_shift_20261218.md`、`offline_s16_small_conditions_20261218.md`、`offline_ns1_reconcile_20261218.md`、`MASTER_CHAIN_BIBLE_20261218.md`、`offline_slot_snapshot_h2f_20261218.md`、`h5_fix_design.md`、`offline_slot_switch_20261218.md`。
> 地址口径：**file**=镜像偏移；**VA** = file + `0x1_1CA36000`；**PA** = VA + `0x3_00000000` = file + `0x4_1CA36000`。正文一般写 **VA**（省略 `0x1_` 的，如 `0x15C893D8` 就是 VA），PA 用 `0x4_…` 标出。证据级：**◆** 逐指令/直读/纯算术｜**◇** 控制流+读数自洽的强推断｜**○** 未采/未证。

---

## 0. 一页纸（先看这 14 条）

1. **◆ 先纠正三个对象误称（否则读错地址）**：
   - **Punit 不是 16 槽环**：`0x1_15C21A70` 是一个指针变量，**只用两个 8 B 槽** —— `[0]`=`Punit[0]`（VA `0x1_15C21A70`，当前 promoted P）和 `[8]`=`Punit[8]`（VA `0x1_15C21A78`，**pending/latest snapshot**；这里的 `[8]` 是**字节偏移**，不是第 8 个元素）。全镜像 Punit 字面量的 9 个引用只碰 `[0]`/`[8]`（§1.2），没有步长 8 的 16 项数组。
   - **16 槽环是 R（record）**：`R0=0x1_0FD61E18`，stride `0x96B8`；`R=[S+0xC0]`。
   - **8 槽环是 arr2（P 数据）**：`0x1_0FDFBE30 + i*0x3498`（i=0..7）；`P=*(u64[Punit[0]])` 通常指向其中一个槽（a1rt=arr2[1]）；固定缓冲 `P_cur=0x1_0FDF8998` 只走静照/B 路。
2. **◆ `0x37DC50` snapshot 不写任何 Punit 槽**：它写的是调用者传入的 `dst`（arr2[cur] 或 P_cur）——`dst+0xB0 ← PD_CTX[src]+0xAEAC`（`0x30D8` B；涵盖 block0 s16）、`dst+0x3188 ← src+0xDF86`（0x30B）、`dst+0xA8 ← u16[src+0xDF84]`、`dst+0xAC ← u32[src+8]`（`0x37DC60–A8`）。**随后**由 caller 写 `Punit[8]=dst`：A 路 `0x379708`、B 路 `0x379788`。**promote 在 `0x376FCC–D4`（`0x376FD4 str x1,[x2]`）另做：`Punit[0]=Punit[8]`**；`0x38A620→0x38A638` 还有第二处 promote。**`0x37DC50` 自己既不写 Punit，也不写 `P+0x6C`**。
3. **◆ P 不是「一个固定缓冲被反复写」，而是 arr2 的 8 个 0x3498 槽之一被轮转复用**：`0x37D5C0` 每调用按 `cur/next`（`0x1_15C8898D/8E`）轮转，写 `arr2[next]+0x6C = cam+0xCC0`（`0x37D7F4`）。旧 mini5 60p（12-15，**旧窗，只作机制证据**）测得 `build/snapshot≈7.2`，8 槽约 1.1 snapshot 绕一圈、**live P_obj 槽被原地重建 213/403（52.9%）、key_changed 213/213**。s16 payload 只在 `0x37DC50` 写（同一 arr2 槽被再次 snapshot 复用时才换）。**所以「同槽被反复写」在复用意义下成立，但地址层面是 8 槽环、每槽独立。**
4. **◆ 同一 `0x376940` 事件内的顺序（关键）**：`0x376FCC–D4 promote` → `0x376FE4 bl 0x37D5C0`（build/轮转）→ `0x376FF0/0x377C18 bl 0x37DCD0`（commit）→ 状态机 → `0x33C444 bl 0x389390`（eval + S30）。**commit = `fill(P,R)` 先（读 `P+0xC0`/`P+0x192C`）→ `memcpy(R+0x61D0 ← P, 0x3498)` → `R+4=P+0x6C` / `R+0x61CC=anchor` / `R+byte0=1`**（`0x37DDC0–F8`）。⇒ **commit 一瞬 R copy = P；之后只要 P 被下一份 snapshot/promote 换掉，R copy 就停在旧一代。**
5. **◆ `Punit[8]` 是 pending 的新快照，不是「上一份 P」**：snapshot 回调先写 `Punit[8]`，下一次 `0x376940` 才 promote 到 `[0]`。**live 直读（ns1 12:31:07 / ns2 12:55:40）**：`Punit[0]=arr2[7]` vs `Punit[8]=arr2[1]`；`Punit[0]=arr2[2]` vs `Punit[8]=arr2[3]` —— **两者不等**（读序隔 ~28 ms，故只能标 ◇「读取瞬间曾不等」；但它证明 staging 槽在用）。**Punit[0] 可以是比最新 snapshot 更旧的一份。**
6. **◆ S30 的精确链**：`0x3893E0` 取 Punit 地址 → `0x3893E8 ldr x22,[x0]`（=Punit[0]=P）；`0x389AD4 bl 0x388310`（eval；写 S70/S80/S14）；`0x389BD8 x0=x22, x1=S; bl 0x3830A0`；其中 `0x3837FC` 分支：`0x383800 ldr w20,[S+0x80]`、`0x383818 ldrh w0,[S+0x14]`、`0x38381C madd x20,x20,#0xC36,x0`、`0x383820 add x20,x21,x20,lsl#1`、`0x383824 ldrsh w1,[x20,#0xC0]` → `S+0x30`。即
   **`S30 = s16[ P + 0xC0 + 2·(0xC36·S80 + S14) ]`**。
   `S80=0` → `P+0xC0+2·S14`（**block0**）；`S80=1` → `P+0x192C+2·S14`（**block1**）。**直接索引，没有 off-by-one**（§2）。
7. **◆ `S14` 是 idx，只在 `S+0x10==0` 时刷新**：`0x38894C–958` 把 `S70` 低 16 位（`row<<8|col`）→`S+0x12`，高 16 位（**idx**）→`S+0x14`；`0x388938 cbnz S+0x10 → 0x388BD8` 时**跳过**该拷贝（hold，S14 保留旧值）。`S80` 写于 `0x388540`（源 `out+0xC` = 选中趟 pass，0/1），入口 `0x388368` 先清 0。历史 3 个同时记了 S12/S14/S70 的旧窗（drv/pd4/postgate）**3/3 满足 `S14==S70>>16`、`S12==S70&0xffff`**；说明正常态 S14 跟随 S70，但 `S+0x10` 本轮 ns5/ns4 **均未采**（○）。
8. **◆ 现有数据已能证明「P block ≠ 抓到的 R copy」**（不只是怀疑）：
   - **175508**：`S30=46`、`S14=390`、`S80=1`（后两读于 snap0 之后，s70 全程稳定 390）；**46 在抓到的 b0、b1 全部 779 格中都不存在**（b1[390]=0x7FFF）；⇒ 抓到的 R copy 不可能是这次 S30 的来源。
   - **175136**：`S30∈{179,54}`（trace）；**54 在 b0、b1 全表都不存在**；179 在 b1 只有 `b1[511]=179`（且 `b0[511]=0x7FFF`），而 `s70` 只有 `idx 348/471`。⇒ 至少 54 这一拍，P block 不等于抓到的 R copy。
   - 因为 S30 是 P 的 `ldrsh` 直读（§2），这一结论不依赖 S14/s70 配对。
9. **◆ 但「P block 的完整 s16 是什么」现有数据判不出（○）**：P block 从未落盘。只知道被读那格的 S30 值。175508 若 S14=390/S80=1，则 **P block1[390]=46**（旧 R copy 该格是 invalid）；175136 没存 S14/S80，若按 `S14=s70>>16` 则 **P[348] 或 P[471] = 179/54**。**「179 = block1 idx511」只是数值巧合**，除非额外假设 `S14` 滞回在 511（S10 hold；未采，○）；54 不能由任何 R 索引解释，所以「P 新代」是更简单的解释。
10. **◇ 读序非原子必须计入：不能把 trace 的 (S30,s70) 当同一拍**。`ns5_catch_rec_t2.py` 的 `snap()` 按 S30→S34→S3C→S40→s78→s98→**s70** 逐字段串口读；按 `ns1_t0` 实测 ~28 ms/读、trace 行间隔 0.33 s（16 读/行）估，**S30 到 s70 隔 ~6 读 ≈0.09–0.17 s ≈ 5–10 个 60/s 的 Y1 拍**；**T2 raw 到 snap0 隔约 0.6–1 s**（20+ 次读）。所以 175136 的 `(179,348)/(54,348)/(179,471)/(54,471)` 混合**既可能是 P 换代、也可能是跨拍/跨读**，不可拿来判 idx。`pdmulti`（ns4）在一条记录里用 `volatile` 顺序读 32 字段（`work/dbgacm/pdwatch/pdmulti.c`，µs 级）→ **near-atomic**，可信得多；但其 32 列**没有 S14/S80/S10/S12**，且 `ns4_pre_rec_T2` 是 22 s 前的快照，不能配。
11. **◇ 从老窗 S12/S14/S70 三条等式看**，`S14` 在一般态就是当前 idx；`S+0x10` hold 是特殊态。故 175136 的 179/511 巧合更不宜优先；但 **S10/S14 未采 → 不能封死**。
12. **◇ 对 H1/H2 的冲击**：旧的 H1/H2 判据隐含两个前提——(i) `T2` 与 pick 同代；(ii) **S30 的源就是 T2**。现在 (ii) **已由逐指令证伪**（S30 读 P，不读 R copy/T2）；(i) 由读序非原子 + P/R 换代 **不成立/未证**。因此 **「T2 有 10 个好格而 S30=179」不能作为 H1 或 H2 的证据**：pick 用 R 的 T2，S30 用 P；P 前进一代就自然对不上（§4）。H1 的「新 stage-B 写」只在 **P block vs R copy** 上能证；H2 的「pick 没走 A1」必须在 **P==R copy 的同代样本** 上、用 T2/list/mode 判。
13. **◆ 改判据（一句话）**：先验 **同代**：`memcmp(P+0xC0, R+0x6290, 0x616)==0 ∧ memcmp(P+0x192C, R+0x7AFC, 0x616)==0`（且最好 `Punit[0]==Punit[8]`）→ 同代时 `S30` 必须等于 `Rcopy[(S80?0x192C:0xC0)+2*S14]`，再看 T2 记录是否同值，才判 H1/H2；**不等** → 记为「P ahead of R」，只判 S30 是否等于 `Pblock[S80][S14]`，**不判 H1/H2**。
14. **下一枪读清单（详见 §5）**：① `Punit[0]`、`Punit[8]`（u64，先读、读完复读；判 0/stale/arr2 槽/`P_cur`）；② **P 的 block0/block1 s16 各 1558 B**（`P+0xC0`/`P+0x192C`）+ metadata（+0x6C/+0xAC/+0xB0/+0x70/+0x6C 同址…见 §5 表）；③ `S30,S14,S80,S70,S10,S12,S0,S2C,S4C,S8C,S78,S98,S+B0,S+D0`；④ `R=[S+0xC0]`、`copy=R+0x61D0` 的 s16（`R+0x6290`/`R+0x7AFC`）、`T2=R+0x30B8`；⑤ `memcmp(Pblock,copyblock)` + `S30==Pblock[S80][S14]` + `Punit0==Punit8`。**被动读永远不同拍**（~15–28 ms/读、60 Y1/s）→ 最好加 probe 站（§5.5）或在 pdmulti 里补 `S14/S80/S10/S12` 列。

---

## 1. P 是什么、谁在什么时候写（Q1）

### 1.1 对象表（◆ 直读/字面量/算术）

| 对象 | VA | PA | 说明 |
|---|---:|---:|---|
| `S` | `0x1_15C893D8` | `0x4_15C893D8` | AF 评估状态对象 |
| `Punit` 基 / `[0]` | `0x1_15C21A70` | `0x4_15C21A70` | qword；`Punit[0]`=当前 promoted P |
| `Punit[8]` | `0x1_15C21A78` | `0x4_15C21A78` | qword；pending/latest snapshot（**不是**「上一份」） |
| `P` | `*(u64[Punit[0]])` | 动态 | 指向 arr2 槽，或 `P_cur`（B 路） |
| `P_cur` | `0x1_0FDF8998` | `0x4_0FDF8998` | 固定 P 缓冲（`0x37DA40` B/静照路；**不是** 60p A 路当前 P） |
| `arr2` | `0x1_0FDFBE30`，8 槽×`0x3498` | `0x4_0FDFBE30` | P 快照环；`arr2[1]`=`0x1_0FDFF2C8`（a1rt 的 P） |
| `R` | `[S+0xC0]`（u64，`0x1_15C89498`） | 动态 | record 16 槽之一：`R0=0x1_0FD61E18`，stride `0x96B8` |
| `R copy` | `R+0x61D0`，长 `0x3498` | 动态 | commit 时 P 的整块副本（stable evidence） |
| `T1` / `T2` | `R+0x08` / `R+0x30B8` | 动态 | record 表（779×16 B）；T2=face/pass1，T1=face0 |
| `Rcopy b0` / `b1` | `R+0x6290` / `R+0x7AFC` | 动态 | `R+0x61D0+0xC0` / `+0x192C`（s16×779） |
| `PD_CTX[k]` | `0x1_15C22500+k*0xE2B8`（7 槽） | `0x4_15C22500` | 7 槽请求环；`+0xAEAC`=block0 head，`+0xAEBC`=s16，`+0xC718`=block1 head，`+0xC728`=block1 s16 |

> 已核对 Punit 字面量（值 `0x115c21a70`）的 9 个文件位置：`0x379370`（`0x376fcc/0x376fec`）、`0x379720`（`0x379704`）、`0x3797f0`（`0x37977c`）、`0x37ebf8`（`0x37e9f8`）、`0x389ef0`（`0x3893e0`）、`0x38a0f0`（`0x38a02c`）、`0x38a660`（`0x38a630`）、`0x38aa48`（`0x38aa14`）、`0x391578`（`0x38eb04`）。逐条看，读/写都只碰 `[0]` 或 `[8]`：**无 `[0x10]` 及以上的访问 → 不存在 16 槽 Punit 数组**。

### 1.2 谁写 P / Punit（◆ 逐指令）

**(a) snapshot `0x37DC50(src, dst)`（唯一 caller `0x3796F4` A 路、`0x37976C` B 路）**

```
0x37dc58 mov x19,x0			; src = PD_CTX[slot]
0x37dc5c mov x20,x1			; dst = P（arr2[cur] 或 P_cur）
0x37dc60..70 memcpy(dst+0xB0 ← src+0xAEAC, 0x30D8)   ; 含 block0 s16 于 dst+0xC0
0x37dc74..88 memcpy(dst+0x3188 ← src+0xDF86, 0x30B)  ; cover
0x37dc8c..94 dst+0xA8 ← u16[src+0xDF84]
0x37dc9c..a0 dst+0xAC ← u32[src+8]                     ; AC = src8
```

- **不写 `dst+0x6C`**（key 另有写者，见下）；**不写 Punit**。
- 结构上 `dst+0xC0` 就是快照那一刻 `PD_CTX[slot]+0xAEBC` 的 `0x616` B 拷贝；`dst+0x192C` 对 `PD_CTX[slot]+0xC728`。

**(b) snapshot 后置 `Punit[8]`**

- A 路 `0x3796D0`（`0x3796D4 ldr x2,[x1,#8]; 0x3796D8 ldr w1,[x1]; 0x3796DC cbz w1,0x3796E4` — 只有 cold/status code==0 才 snapshot）：
  `0x3796F4 bl 0x37DC50` → `0x379700 adrp x1,#0x379000; 0x379704 ldr x1,[x1,#0x720]=0x1_15C21A70` → **`0x379708 str x19,[x1,#8]` = `Punit[8]=P`**。
- B 路 `0x379730`：cold 门（`0x379744 ldr w0,[x1]; 0x379748 cbz`）→ `0x37976C bl 0x37DC50` → **`0x379788 str x19,[x20,#8]` = `Punit[8]=P`**。
- 另有 `0x38a620`：`0x38a630` 取 Punit → `0x38a634 ldr x1,[x19,#8]; 0x38a638 str x1,[x19]`（**第二处 promote**）→ `0x38a65c b 0x37dcd0`（commit）。

**(c) promote 到 `Punit[0]`**

- 主路 `0x376FCC–D4`（在 `0x376940` 事件泵内）：
  `0x376FCC ldr x2,[x1,#0x370]`（Punit）→ `0x376FD0 ldr x1,[x2,#8]` → **`0x376FD4 str x1,[x2]` = `Punit[0]=Punit[8]`**。
- 第二处 `0x38A638`（见上）。
- 结论：**`0x37DC50` 不写任何 Punit 槽；它写 `dst`（arr2[cur] 或 P_cur），caller 写 staging `Punit[8]`；下次 `0x376FCC` promote 到 `Punit[0]`。** 因此 `[8]` 是「待 promote 的最新快照」，不是「上一份」；`[0]` 才是 live（可能比最新 snapshot 旧一拍）。

**(d) `P+0x6C`（key）与 build/轮转 `0x37D5C0`**

```
0x37d684 ldrb w0,[cam+0xcdd]; cbz → skip
0x37d690..b4 cur = next; next = (next+1)&7       ; 8 槽轮转 (cur=0x1_15C8898D, next=0x1_15C8898E)
0x37d730..79c main build (槽 = arr2[cur] 或 arr2[next] 按路径)
0x37d7b4..  
0x37d7e4 ldr x0,[0x37d000+0x998]=0x1_0FDFBE30
0x37d7ec madd x21, x21(idx next), #0x3498, x0
0x37d7f0 ldr w0,[cam+0xcc0]
0x37d7f4 str w0,[x21,#0x6c]                      ; ★ 写 arr2[next]+0x6C = key
0x37d7f8 ldr w0,[cam+0xcc4]; str w0,[x21,#0x70]  ; desc idx
0x37d800..  写 +0x78/+0x90/+0x8e/+0x93/+0x94/+0x95 等元数据
```

- **`P+0x6C` 的写者是 `0x37D5C0`（`0x37D7F4`），不是 snapshot。** 它在 snapshot 之外，可把 live 槽/下一个槽的 key 改掉（H5 键漂移）。
- 60p 旧 mini5：`build/snapshot≈7.2`，`live_pobj_rebuild=213/403`、`key_changed=213/213` — **同槽（地址）被复用并覆盖元数据**成立。**s16 表不被 build 写**；只有下一次 `0x37DC50` 把该槽当 dst 时才会换 s16。
- `0x37D9E0` prep A：`ldrb w19,[cur]` → `arr2[cur]+0x74`、`+0x92=0`、`+0x98/+0xA0=0`（**不写 +0x6C/+0xAC**）。snapshot 的 dst 即 `arr2[cur]`（A 路）；B 路 `0x37DA40` 用固定 `P_cur`。

### 1.3 与 R copy 的时间关系（答案：可差 1..k 代）

**(a) commit `0x37DCD0` 的逐条顺序（◆）**

```
0x37dcdc ldr w6,[x0,#0xac]          ; P+0xAC = AC
0x37dce0 ldr w1,[dedup]; cmp w6,w1
0x37dce8 b.eq 0x37de14              ; AC 相同 → 直接 return（不 commit、不 fill、不更新 R copy）
0x37dd18.. 从 head 回扫 16 槽，slot+4 == P+0x6C(key) 才继续；找不到 → ret
0x37dd78 str w6,[dedup]             ; dedup = P+0xAC（注意：在 fill 之前写）
0x37dd84..a0 R+0x6168..6B ← P+0x191C+5..8 (ROI)
0x37ddb4 R+0x61CC ← u32[ctx+0x38]   ; anchor
0x37ddc0 bl 0x37C400               ; fill(P, R)：读 P+0xC0 / P+0x192C → T1/T2
0x37ddd0 str w0,[x20,#4]            ; R+4 = P+0x6C (key)
0x37ddd4 add x0,x23,#0x1d0; 0x37ddd8 bl memcpy  ; R+0x61D0 ← P, 0x3498
0x37ddf8 strb w0,[x20]              ; R+byte0 = 1
```

- fill 的 s16 读式与 S30 完全同形：`0x37CA04 ldrsh w17,[x3,#0xC0]`，`x3 = P + 2*(face*0xC36+idx)`（face 来自 fill 的 face 循环；`0x37C7C4`）。**fill 从 P 读，不读 PD_CTX；fill 之后 R+0x61D0 再存一份 P 的拷贝。⇒ R copy 是「commit 时 P」的冻结副本。**
- **R 的 16 槽是独立槽**：一个 R 槽只有在 head 轮转被 push 覆写、或再次 commit 同 key 时才变；不会随 P 的每个 snapshot 变。**P 的 8 个 arr2 槽是另一套环**：两者只靠 `R+0x61D0` 的 `P+0xAC`/`P+0x6C` 对齐。

**(b) 为什么会「S30 读 P 的新一代，而 T2 是旧一代」**

1. 事件 E0：promote P0 → commit 成功 → fill(P0,R0)、R0 copy=P0 → eval 读 S30=P0[S14]。此刻同代。
2. 之后某个 cold 完成回调：`0x37DC50` snapshot 写一个新 arr2 槽 P1，`Punit[8]=P1`。**在下一次 promote 前，`Punit[0]` 仍是 P0，`Punit[8]=P1`（live 12:31/12:55 看到这一点）**。
3. 事件 E1：`0x376FD4` → `Punit[0]=P1`。如果 commit 被 `0x37DCE8` 的 AC-dedup 跳过（旧 60p 81% 调用）或 key 查不到（key 已由 build 漂移）→ **R0 copy/T2 仍是 P0 的**；随后 eval 的 S30 却读 `x22=Punit[0]=P1` 的 block。⇒ **S30=P1[S14]，T2 仍为 P0 的表**。
4. 即使 commit 成功，之后到下一次 `0x389390`（可能在别的调用路径，或更晚事件）前又可能有新 snapshot P2 / promote → 再次错开。

**⇒ 「P 是同一缓冲被反复写」不准确，但结论相同：R copy 是 commit 那一代的快照；S30 读的 P 可以是更新的一代（1..k 步），自然对不上 T2/b1。**

### 1.4 live 旁证（◇/◆）

- **ns1 T0 `12:31:07`**：`Punit0=0x10fe12e58`、`Punit8=0x10fdff2c8` → `(v−0x10fdfbe30)/0x3498` = **arr2[7] / arr2[1]**（不同）；`R=0x10fd74b88`、`rs=2`；`copy_AC=0x4869`、`copy_s16_face1_nvalid=25`、`copy_6C=0x6067`。
- **ns2 T0 `12:55:40`**：`Punit0=0x10fe02760`、`Punit8=0x10fe05bf8` → **arr2[2] / arr2[3]**；`R=0x10fd90fb0`、`rs=5`；`copy_s16_face1_nvalid=0`、`R_byte0=0`。
- 两处 `Punit[0]!=Punit[8]` 都是在连续两次串口读（~28 ms 间隔）之间可能跨了 promote/snapshot 的时刻读到的；**无法断定持续多久**，但足以证明 staging `[8]` 与实际 `[0]` 可以不同（◇）。
- R 槽号 175136=`rs 2`、175508=`rs 0`，3.5 min 内换过槽 → record 环在转（◆ 算术）。

---

## 2. S30 到底怎么算（Q2）

### 2.1 逐指令（file 偏移）

```
0x389390  entry...
0x3893dc adrp x0,#0x389000
0x3893e0 ldr  x0,[x0,#0xef0]        ; 0x389EF0 literal = 0x1_15C21A70 (Punit)
0x3893e8 ldr  x22,[x0]              ; x22 = Punit[0] = P  ★
...
0x389ad0 mov  x0,x22
0x389ad4 bl   0x388310              ; eval: 写 S70/S74/S80/S7C/S78；写 S12/S14
...
0x389bd0 ldr  x21,[x19,#0xef8]      ; x21 = S
0x389bd4 mov  x1,x21
0x389bd8 mov  x0,x22                ; x0 = P
0x389bdc bl   0x3830a0              ; S30/S34/S3C/S40...

0x3830d0 ldr  w0,[x26]              ; S+0=S0
0x3830d4 cbnz w0,0x3837fc           ; S0!=0 → 备用式
0x3837fc ldrb w1,[x26,#0x13]        ; row（只为 T[] 取行）
0x383800 ldr  w20,[x26,#0x80]       ; w20 = S80 (u32, 0/1 pass)
0x383804 mov  w20,w20               ; 零扩展
0x383808 ldr  x0,[x26,#0xc0]        ; R
0x38380c bl   0x37e0d0              ; R, row -> T[row]
0x383810 mov  x1,#0xc36
0x383814 str  w0,[x26,#0x2c]        ; S+2C = T[row]
0x383818 ldrh w0,[x26,#0x14]        ; w0 = S14 (u16, idx)
0x38381c madd x20,x20,x1,x0         ; x20 = 0xC36*S80 + S14
0x383820 add  x20,x21,x20,lsl#1     ; P + 2*(...)
0x383824 ldrsh w1,[x20,#0xc0]       ; ★ S30 = s16[P + 0xC0 + 2*(0xC36*S80+S14)]
0x38382c str  w1,[x26,#0x30]        ; S30
0x383830 ldrh w0,[x21,#0xa8]; 0x383834 mul w0,w0,w1
0x383838 ldrh w1,[x21,#0x68]; 0x38383c sdiv w0,w0,w1
0x383840 str  w0,[x26,#0x34]        ; S34 = P_A8*s16/P_68
```

- **直接索引，无 off-by-one**：`x20 = S80(u32 zero-ext)·0xC36 + S14(u16 zero-ext)`；`x20` 左移 1 后 `+0xC0`。`S80` 进入时 `mov w20,w20`（清零高 32），`S14` 用 `ldrh`（零扩展）→ 不存在符号/字节序/减 1。
- `S80` 语义：`0x388368 str wzr,[S+0x80]` 入口清零；主路 `0x388538 stp w1,w28,[S+0x70]`（S70/S74）后 `0x38853c ldr w1,[x22,#0xc]; 0x388540 str w1,[S+0x80]`；`x22` 指向选中的 out record，`out+0xC`=pass/arg10（0/1）。→ **S80=1 用 block1。**
- 采用 `S80=0` 的分支时 `S30` 用 **block0** `P+0xC0`；采用 `S80=1` 时即 **block1** `P+0x192C`。不是永远 block1。

### 2.2 `S14` 的来路与 hold

```
0x388938 ldrb w0,[x24,#0x10]        ; S+0x10
0x38893c cbnz w0,0x388bd8           ; S10!=0 → 跳过拷贝（S14 保持旧值）
0x38894c ldrh w0,[x24,#0x70]        ; S70 低 16 位 = (row<<8)|col
0x388950 strh w0,[x24,#0x12]        ; S12
0x388954 ldrh w0,[x24,#0x72]        ; S70 高 16 位 = idx
0x388958 strh w0,[x24,#0x14]        ; S14  ★ 唯一写点（0x388310–0x388f00 内）
```

- 数据自洽：`0x015C0814` → 高 `0x015C`=348、低 `0x0814`=row8/col20 → 8×41+20=348；`0x01D70B14` → 471=11×41+20；`0x01860915` → 390=9×41+21。**S14 是 idx，S12 是 row/col；不是 raw word 的一半搞反。**
- 三个**旧的**同时记了 `S12/S14/S70` 的窗：drv `s70=0x01830912`→S14=387/S12=2322 ✔、pd4 `0x01b20a18`→434/2584 ✔、postgate `0x01a90a0f`→425/2575 ✔（3/3）。⇒ **一般态 S14 就是当前 S70>>16**；hold（S10=1）是例外。**S10 本轮 ns5/ns4 的 32 列里没有，○。**
- 另：`S80=0` 时如果 `S78>1`/未走 main，`S70` 仍是入口哨兵（`0x388364` `S70=0x030B1329`），S80 保持 0；读 S30 要同时确认 `S78∈{0,1}`（main），否则这句就不成立。

### 2.3 P 与 R copy 的 s16 地址对照（同一张布局，差一个 `0x61D0`）

| 表 | P（S30 用） | R copy（fill/T2 用） |
|---|---|---|
| block0 s16[779] | `P+0xC0` | `R+0x6290` (=R+0x61D0+0xC0) |
| block1 s16[779] | `P+0x192C` | `R+0x7AFC` (=R+0x61D0+0x192C) |
| block0 u32[779] | `P+0x6D8` | `R+0x68A8` (=R+0x61D0+0x6D8) |
| block1 u32[779] | `P+0x1F44` | `R+0x8114` |
| block0 bit[779] | `P+0x1304` | `R+0x74D4` (=R+0x61D0+0xB0+0x1254) |
| block1 bit[779] | `P+0x2B70` | `R+0x8D40` (=R+0x61D0+0x191C+0x1254) |

> u32 地址核对：block head = P+0xB0；+0x628=u32 → P+0x6D8；block1 head=P+0x191C → u32=P+0x1F44。R copy: +0x61D0+0x6D8=0x68A8（block0 u32）；+0x61D0+0x1F44=0x8114（block1 u32，与 ns5 u1 文件尺寸/位置一致）。
> `fill` 写 T1/T2 时读的是 P 的 block s16（`0x37CA04`），**之后**才把 P 整体复制到 `R+0x61D0`；所以 **`R+0x6290` 在 commit 后与当时的 `P+0xC0` 逐字节相等**（除非之间又 snapshot/promote）。

---

## 3. 现有数据核对：P block 的 s16 是什么？（Q4）

### 3.1 读序/时刻（先看这个，否则会误判）

`ns5_catch_rec_t2.py` 是**串口逐字段**读：
1. `R`（1 读）→ `T2`（12464 B）→ `T1`（12464 B）→ `b0` → `b1` →（175508 还有 `u0,u1`）→ anchor/K/w0/ROI → `snap(con)` **16 字段逐读**（S30 第 1 个，s70 第 7 个）→ S14（1 读）→ S80（1 读）→ 7×`snap()`（每行 16 读 + 0.08 s sleep）。
2. `ns1_t0` 整脚本实测 **1.685 s / ~60 读 ≈ 28 ms/读**（`offline_ns1_ns2_diff_20261218.md` §）；`ns5` trace 行间隔 `0.33 s`（7 行 0.78→2.74 s）→ ~15–20 ms/字段。
3. ⇒ **T2 raw 到 snap0 的 S30 至少隔 20 读 ≈ 0.5–1 s**（60 Y1/s / ~40 snapshots/s → **20–40 代**）；**同一 trace 行的 S30 与 s70 隔 6 字段 ≈ 0.1 s ≈ 5–10 个 Y1 拍**。所以「同行的 S30 和 s70 是同一拍」**不成立**；「T2 的 s16 与 S30 是同一代」**更不成立**。
4. 反例对比：`pdmulti` 的每行 32 字段是 `volatile` 顺序 load（`work/dbgacm/pdwatch/pdmulti.c`：`read_field` → `*(volatile u32*)`；一行 µs 级）→ **可视为 near-atomic**；但 `pdmulti_60p_ns4.txt` 的 32 列**没有 S14/S80/S10/S12**，且 `ns4_pre_rec_T2.raw` 是 17:44:02 的 pre 快照、`pdmulti` 从 17:44:24 起 → 22 s 差，**不能配**。

### 3.2 175136（2026-12-18 17:51:43，REC eSM=42，R=0x10fd74b88 rs=2）

- `snap0`：`S30=S34=179`、`S3C=78`、`S40=23`、`s78=1`、`s98=3`、`s70=0x015C0814`（**idx348**）、`s74=9675`、`sB0=9811`、`D0=9589`、`S2C=9580`、`S0=1`、`sB8=1`、`s8C=5`、`s4C=0`。**JSON 无 `S14`/`S80`**（该版脚本没存）。
- `trace`：7 行 `(S30, s70)` = `(179,348),(54,348),(179,471),(179,348),(179,471),(54,471),(54,471)`；`s70=0x01D70B14`→idx471。
- **旧的 R copy（抓到的这一代）**：`T2 valid 81`（=b1 valid 81）、`T1 valid 48`（=b0 valid 48）。
  - `b1[348]=18`（score32, base8959）；`b1[471]=133`（score39, base9212）；`b1[511]=179`（score42, base9313）。
  - **`b0[348]=333`、`b0[471]=275`、`b0[511]=0x7FFF`**。
  - **54 在 b0、b1 全表 0 次；179 只在 b1[511]**；348/471 的 ±1 邻格也都不等于 179/54。
- 结论：
  - **若 S14=s70>>16**（一般态成立）：P[348] 或 P[471] 之一 = 179 或 54（具体哪一格取决于读取时刻）；**同时 179/54 都不在对应旧 copy 格**。
  - **179 = b1[511]** 这一巧合只在 `S14` 滞回 511（S10 hold）时才有意义；这会同时要求 `P[511]=179`。**54 无法由任何 R 索引产生**（全表没有 54），所以「P 换了一代」无需额外假设。**不要把 179 当成找到了 idx511。**
    - 补：`s16=179` 与旧 T2 idx511 的 `base=9313 / score=42` **完全自洽**（T=anchor=8919，Δ=394），所以「S14 滞回 511」这一个假设能整条解释 179 而不需要 P 换值；它是滞回假说唯一的支点。但它不能解释 54，且必须 `S10=1`（未采）→ 只标 ◇/○。
  - 若考虑 off-by-one（S14±1）：b1[347]=0x7FFF、349=113、470=0x7FFF、472=−14、510=0x7FFF、512=−18 — **全不匹配**。**off-by-one 排除。**

### 3.3 175508（17:55:12，R=0x10fd61e18 rs=0）

- `snap0`：**S30=S34=46**、S3C=28、S40=32、s78=0、s98=3、`s70=0x01860915`（**idx390**）、s74=9155、sB0=9223、D0=9134、S2C=9134、S0=1、sB8=1、s8C=5、s4C=0。
- 读到的 **`S14=390`、`S80=1`**（这两读在 snap0 之后；trace 7 行 `s70` 全 390、`S30` 全 46 稳定 → S14 大概率仍是 390）。
- **R copy**：`T2 valid 31`、`T1 valid 47`；**`b1[390]=0x7FFF`**（invalid）、**`b0[390]=0x7FFF`**；**46 在 b0、b1 全表都不存在**（不是仅 390 那一格）。
- ⇒ 按 §2 的直读公式：**P block1[390]=46** 在 S30 读取那一刻成立（`S30` 就是 P 的 `ldrsh`；S80=1）；**它不是抓到的 R copy**（R 该格 invalid，且全表没有 46）。
- **P block 的其余 s16 未采**：不能从这一条推出 P 的 valid 数/分布/有没有其他好格。

### 3.4 ns4（17:44–17:46，pdmulti 32 列，near-atomic）

- `pdmulti_60p_ns4.txt`：preview rows 0–240：`S30=23`、`s70=0x1af0a15`→idx431；REC rows 241–610：**`S30=−112`、`S34=−112` 367/370 拍**（241–243 头 3 拍仍 23）、`s70=0x1850b14`→idx389、`D0 8992→7433`；s4C=0。
- 旧 `ns4_pre_rec_T2.raw`（17:44:02，比 `pdmulti` 首行早 22 s）：`b1[431]=57`、`b1[389]=14`、`b0[389]=−64`、`b0[431]=0x7FFF`；`−112` 只在 `b0[512]`，**不在 389 的任何 face**。
- 不能把 `pre T2` 与 REC 的 S30 配（22 s + REC 后可能已换表）；但 `REC S30=−112` 本身也与 pre b1[389]=14 不符，和 175136/175508 同型。
- ns4 的 32 列**没有 S14/S80**，故 S30 对应的 block0/1 与 idx 仍只能按公式推（`s70=389` → 若 S14=389 且 S80 未采）；**下次要把 S14/S80 放进 pdmulti**。

### 3.5 对 Q4 的直接回答

1. **现有数据不能给出 P block 的 s16 表**（没采过 P block，○）；只能给出被读那一格的 `S30`。
2. **能证明**：P block ≠ 抓到的 R copy（175508 的 46、175136 的 54 都不在 R 两 face 全表；S30 是 P 直读）。
3. **175136 的 `179 = b1[511]` 不是证据**：s70 只在 348/471 跳；511 需要额外的「S14 滞回」假设且不能解释 54。**最简解释是 P 新代在 348/471 上给出了 179/54。**
4. **`0xC36*S80+S14` 无 off-by-one**（逐指令）；±1 邻格也不匹配（§3.2），所以不是索引错位。
5. 真正未定的分叉：**S14 是否滞回（S10=1）**、**S80 是 0 还是 1**（175136 未采）、**P 是否在读取前刚被 snapshot 换过**。这三者下一次同拍读可一刀切开。

---

## 4. 对 H1/H2 的影响与修正判据（Q5）

### 4.1 旧 H1/H2 的隐含前提

- **H1**（`offline_rec_s16_shift`）：REC 后 **新 stage-B 写 / 新 fill 把候选表（或同格 s16）刷了** → 表里没有桶 30± 的候选 → A1 只选 59。
- **H2**：**同一张表**，但 pick 没走 A1 支（mode≠2 或 count≤1）。

两者都默认：
- **(i) T2 就是 pick 用的表，且 T2 与 pick 同代；**
- **(ii) `S30` 的 s16 来自 T2 同一格（即「T2 好 ⇒ S30 应小」）。**

现在 **(ii) 被逐指令否定**（S30 读 `Punit[0]` 的 P block；T2 读 R；两者地址不同）；**(i) 被读序非原子与 P/R 换代否定/未证**。因此：

- 「T2 81 valid 有 10 个好格、`s70` 到过 348（T2 s16=18），但 `S30=179`」**不能证明 H1，也不能证明 H2**：若当时 P 已是新代，S30=P[348]=179，而 T2 仍描述旧代；pick（旧代）选 348 得好格这件事与 S30 并不矛盾。
- 「17:55 s70=390（T2 invalid）而 S30=46」同理：T2 是旧代；S30 是新代 P[390]=46。
- ns3 的 `S30 0→1757`、ns4 的 `23→−112` 是 **P 的直接读数变化**；H1 只能从「P block 相对 R copy 变了」来证，H2 只能在同代 T2 上判。

### 4.2 修订后的「同代」判据（下一枪预注册）

**先定义同代：**
```
SAME_GEN := memcmp(P+0xC0,  R+0x6290, 0x616)==0
         ∧ memcmp(P+0x192C,R+0x7AFC, 0x616)==0
         ∧ (Punit[0]==Punit[8])          # 可选加强：无 pending 新快照
```
- 注意：`R+0x61D0` 的 copy 是 commit 时 P 的整块；**同代**时 P 与 copy 两 face s16 应逐字节相等（`0x616`=779×2）。
- 另可看 `P+0xAC == copy+0xAC`、`P+0x6C == R+4`（同代/同键）。

**判读表（预注册）：**

| 观测 | 判读 / 动作 |
|---|---|
| `Punit[0] != Punit[8]` | 存在未 promote 的新 snapshot（`[8]` 新）；`S30` 读的 `[0]` 不是最新。先记下；不要把 S30 当最新代。 |
| `SAME_GEN` 且 `S30 == Rcopy[S80][S14]` | 同代自洽。**这时**才可用 T2 判 H1/H2（见下）。 |
| `SAME_GEN` 但 `S30 != Rcopy[S80][S14]` | **先查 S10**：若 `S10!=0` → S14 是 hold 旧 idx（见 §2.2），S30 读的是旧 idx；查 `S14` 是否 ≠ `S70>>16`。若 S10=0/S14==idx 仍不等 → 查 S80/block0-1、S0/S78、Punit[0] 是否中途换（无锁）。 |
| `¬SAME_GEN` 且 `S30 == Pblock[S80][S14]` | **确认 S30 源=P 当前代；T2 是旧代（R copy 落后）。** 不能判 H1/H2；只能记「P ahead of R」。 |
| `¬SAME_GEN` 且 `S30 != Pblock[S80][S14]` | 公式/index 有三处未定（S10 hold / S80 / S14 vs S70 非原子）。先同拍读 S10/S12/S14/S70/S80；很可能是读序非原子或 S14 旧。 |
| `¬SAME_GEN` + `Pblock[S14]` 与 `old copy[S14]` 差异被 `S30` 精确复现 | **H1′（新 stage-B/snapshot 更新 P）成立**：至少 P 的 block 被新代写。但「T2/fill 也被刷」仍需同代 T2 或 commit 证据。 |
| `SAME_GEN` ∧ T2 里有 `|s16|≤20` 的 accepted/有效候选 ∧ `s70` 不是它们 ∧ list/mode 可达 A1 | **H2′ 候选**：pick 没走 A1 / list 合并/筛选；还需 `[sp+0x114]` mode、`[list+0x7a0/7a1]`、A1 补丁回读。 |
| `SAME_GEN` ∧ T2 里无 `|s16|≤20` 候选 | **H1′/pool 解释**：这一代池子本身无好格（不要改 pick）。 |
| `¬SAME_GEN` 时「旧 copy 还有好格 / 新 P 是坏值」 | **只能记成 generation skew；H1/H2 都无结论。** 等同一代再判。 |

**对 H1/H2 的重新措辞（建议）：**
- **H1′（数据代）**：当前 P block 与 committed R copy 的同一格 s16 不同，且 S30=P 的新值 → **stage B/snapshot 给 P 写了新数据**。它是否也刷了 T2 = commit 是否成功（fill 是否跑了、是否同一次）→ 看 R copy 是否也已更新 / commit 计数。
- **H2′（pick 路）**：只在 `SAME_GEN`（P==R copy）时，用 T2/list/mode 判断 pick 是否走了 A1。
- **新增 H3′（index 路）**：`S10!=0 → S14` hold 旧 idx → S30 与 S70 不对应；这不是 H1/H2，先排掉。

### 4.3 旧数据如何重写

- 175136：若 S14 当时=348/471（一般态），则 `S30=179/54` **就是** `P[348/471]` 的新值；旧 T2 的 `18/133` 只是旧代。**这解释了「T2 有好格但 S30 大」且不需要 H1/H2。** 若后来在同一代读到 `SAME_GEN` 且 T2 仍有 10 好格、s70 选中 348 但 S30 仍 179 → 才回到「同代仍大」→ 查 H2′ / S10。
- 175508：`S30=46` 直接是 `P block1[390]`；旧 T2[390] invalid 因是旧代。**不要再用这张 T2 的 29 accepted 池去解释 S30=46。**
- ns4：`pre T2` 与 REC 相隔 22 s，不能当同代；`S30=-112` 是 P 直读，不是旧 T2 的 14。
- **ns3 的 1757**：`S30` 是 P 直读（旧窗 `ns3` delta）并不等于「T2 里 idx348 的 s16=1757」。要证 H1 必须在 REC 时抓 **P+0x192C** 的 348 格并与 copy/T2 对比。ns3 的 T2 未落盘（见 `offline_rec_s16_shift`），只能靠新一枪。

---

## 5. 下一枪：怎么读 P（Q3）+ 读清单

### 5.1 基本读法（0 改动的只读）

1. **先读指针**：`P0 = u64(PA 0x4_15C21A70)`，`P8 = u64(PA 0x4_15C21A78)`；**再读一次**确认稳定（跨 20 ms 可能变）。
   - **守卫**：`P0` 是否在 `[0x1_0FDFBE30, 0x1_0FDFBE30+8*0x3498)`（arr2） → `arr2[(P0−base)//0x3498]`；或 `P0 == 0x1_0FDF8998`（`P_cur` 固定缓冲，B 路）；否则不要解引用（`0`/垃圾）。
2. **读 P 元数据**（全部 `P+off`，动态基址）：
   - `P+0x6C` u32 key；`P+0x70` u32 desc idx；`P+0x74` u8 BF 副本；`P+0x58` u8 mode；`P+0x60` double P_60；`P+0x68/0x6A` u16；`P+0xA8` u16 P_A8；`P+0xAC` u32 AC；`P+0xB0` u32 recval0；`P+0xA0` u64 commit-enable（须=0）；`P+0x7C/0x80/0x84` anchors；`P+0x88/0x8A/0x8C` focal；`P+0x191C+5..8` ROI (4×u8)。
   - 对照：`P+0x6C` vs `R+4`；`P+0xAC` vs `R+0x627C`（copy+0xAC）；`P+0x70` vs `cam+0xCC4`；`P+0xA0`（commit 门）。
3. **读 P 的 s16 表**（本枪核心，两个 face 各 `0x616` B = 1558 B）：
   - **block0**：`P+0xC0`，`779×s16` → 与 `R+0x6290`（=copy+0xC0）逐字节比。
   - **block1**：`P+0x192C`，`779×s16` → 与 `R+0x7AFC`（=copy+0x192C）逐字节比。
   - 若要算 valid/候选：顺带 `P+0x6D8`/`P+0x1F44` u32[779]（`u32≤1` 门）与 `P+0x1304`/`P+0x2B70` bit[779]（可选）。
   - 索引 `idx=row*41+col`（41 列）；`S14` 直接当索引；`S80=1` 取 block1。
4. **读 S 侧一条**：`S30=u32[S+0x30]`（0x4_15C89408）、`S34=0x…40C`、`S3C=0x…414`、`S40=0x…418`、`S70=u32 0x…448`、`S74=0x…44C`、`S78=u8 0x…450`、`S80=u32 0x…458`、`S14=u16 0x…3EC`、`S12=u16 0x…3EA`、`S10=u8 0x…3E8`、`S0=u32 0x…3D8`、`S2C=0x…404`、`S4C=0x…424`、`S8C=0x…464`、`S98=0x…470`、`S+B0=0x…488`、`S+D0=0x…4A8`、`S+B8=0x…490`、`S+BF 0x…497`、`S+EC 0x…4C4`。
5. **读 R 侧**：`R=u64[S+0xC0]`（`0x4_15C89498`）；`R+0x6168..6B` ROI；`R+0x61B8` K；`R+0x61C4` w0；`R+0x61C8` s8；`R+0x61CC` anchor；`R+0x616C+4r` T；`T2=R+0x30B8`（或至少 `T2[S14]` 的 16B record：col,row,idx,base,base,score,score）；`copy b0/b1` 上面两处。
6. **判**：
   - `memcmp(P+0xC0, R+0x6290, 0x616)==0` 且 `memcmp(P+0x192C, R+0x7AFC, 0x616)==0` → **SAME_GEN**。
   - 否则 → `P` 与 `R copy` 差几处、在哪个 idx（可写 P diff copy 的列表；`P[348]` 等）。
   - **`S30 == (S80 ? P+0x192C : P+0xC0)[S14]`** → 确认 §2 公式；若不相等，按 §4.2 查 S10/S80/S14。
   - 同代时再读取 T2 record @S14 的 s16（由 base、T、K 反算或从 copy b1/b0 取）是否 = S30；这是「T2↔S30 同代」的最后校验。

### 5.2 P 字段/地址速查（读法用）

| 量 | 读法（VA 或 `P+off`） | 说明/判据 |
|---|---|---|
| Punit[0] / Punit[8] | u64 @ `0x1_15C21A70` / `0x1_15C21A78`（PA `0x4_15C21A70` / `0x4_15C21A78`） | 前者当前 P；后者 pending；**相等=无 pending**；不等=有更新代 |
| P | `*(u64[Punit[0]])` | 在 arr2 8 槽区间或 `P_cur`；`arr2[i]=(P−0x1_0FDFBE30)//0x3498` |
| P key / AC / recval0 | `P+0x6C` / `P+0xAC` / `P+0xB0`（u32） | 与 `R+4` / `R+0x627C` / — 比 |
| P desc idx / BF / mode / P_A8 | `P+0x70` / `+0x74` / `+0x58` / `+0xA8` | 同代时 `P+0x6C==R+4` |
| P commit 门 | `P+0xA0`（按 u64 读，须 0） | 若≠0 commit 不跑（`0x376ff8`） |
| P anchors | `P+0x7C,0x80,0x84` u32 | fill 的 T[] 三段锚点；可与 `S2C`/D0 对照 |
| P ROI (block1 head+5..8) | `P+0x1921..0x1924`（4×u8） | commit 用它写 `R+0x6168..6B` |
| **P block0 s16** | **`P+0xC0`，779×s16（0x616 B）** | 与 `R+0x6290` 比较；S80=0 用 |
| **P block1 s16** | **`P+0x192C`，779×s16（0x616 B）** | 与 `R+0x7AFC` 比较；S80=1 用 |
| P block0/1 u32 | `P+0x6D8` / `P+0x1F44`，779×u32（0xC2C B） | `u32≤1` accept 门；先看 n(u32≤1) |
| P block0/1 bit | `P+0x1304` / `P+0x2B70`，779×u8 | 可选 |
| R / copy | `R=u64[S+0xC0]`；copy=`R+0x61D0` | `copy+0xAC=R+0x627C`；`copy+0x6C=R+0x623C` |
| copy s16 | `R+0x6290`（b0）/`R+0x7AFC`（b1） | fill 的输入证物 |
| T1/T2 | `R+0x08` / `R+0x30B8`，779×16B | 与 `SAME_GEN` 的 P/copy 一起看 |
| S 侧标量 | 见 §5.1-4 的地址 | **S14/S80/S10/S12/S70/S30 要在同一轮读齐** |
| 7 槽/环游标 | `0x1_15C8706C/6D/70`、`cur/next=0x1_15C8898D/8E`、`head=0x1_15C8898C` | 判断 slot 是否在转；`6C` 只是 last-complete，不是 snapshot 源 |
| 7 槽 PD_CTX | `PD_CTX[i]=0x1_15C22500+i*0xE2B8`，`+0xAEBC`/`+0xC728` s16 | 若要回溯 P 来自哪个槽：`P+0xAC` 对 `PD_CTX[i]+8`（AC）可定位 |
| 7 槽 callback/请求环 | `0x1_15C21E88+i*16=(P,fn)`；`0x1_15C21EF8+i*0xDC` | 非本题必须先读 |

### 5.3 被动读的次序（尽量减 skew）+ 重复

1. **短标量环**（只读，~5 个寄存器）：`S30, S34, S70, S14, S80, S10, S12, S78, S98, S0`；连读 **5–10 轮**（~0.1 s/轮？每读 ~15–28 ms → 10 字段 ~0.2 s；因此只能做低采样，看到「变化沿」）。把每轮记成 tuple，**不要只取一行**。
2. **指针**：`Punit[0]`、`Punit[8]`（2 读）；再读一次 `S+0xC0` 与 Punit。
3. 立刻读 **P block s16（b0+b1 = 3116 B）**（`pdstream` 大块）；再读 P 的 key/AC/idx 几个字段；再复读 Punit[0] 与 S30 确认读块期间未换。
4. 读 R/copy/T2（大块）——放在**同一轮末尾**，并用复读 S30/Punit 验证其间是否变了。
5. **重复 3–5 轮**，取 `Punit[0]/Punit[8]/S30/S14/S70` 一致、且 `Punit[0]` 前后不变的轮次当「同代」样本；其余记 generation skew。
6. **最稳的替代：全 8 槽 arr2 dump**。因为 P 只可能落在 arr2 8 槽或 `P_cur`：
   - 读 `Punit[0]` 一次 → 得 `i0`；随后一次性 dump `arr2[0..7]` 每槽的 `+0x6C,+0xAC,+0xB0` 与 `+0xC0/+0x192C` 各 1558 B（8×2×1558=24,928 B + 元数据）；把 8 槽所有 idx 的 s16 与 **S30/S14/S80** 比对：`S30` 落在哪个 slot 的 `[S14]`。
   - 若 `Punit[0]` 在 dump 间换了，也能用 8 槽全量找 match（就是追不到 pointer 也能知道 S30 来自哪份快照）；**这比只抓一个指针稳**。`P_cur` 也照读一遍备 B 路。
   - 附带：可把 8 槽的 `+0x6C` 与 `+0xAC` 列出来，看 `R+4`/`copy+0xAC` 是旧是第几槽 → 直接量「P 比 R 新几代」。

### 5.4 建议增加到 `pdmulti` 的列（无 probe、便宜）

`pdmulti` 用固定 PA 的 32 列，建议把下列列加入（如果下一枪 50 ms 时间线还要跑）：
- `S+0x14`（u16，0x4_15C893EC）——**S14**
- `S+0x12`（u16，0x4_15C893EA）——S12
- `S+0x10`（u8，0x4_15C893E8）——**S10 hold**
- `S+0x80`（u32，0x4_15C89458）——**S80 pass**
- `Punit[0]` 的低/高 32（0x4_15C21A70 / +4）与 `Punit[8]` 的低/高 32（0x4_15C21A78 / +4）——看 [0]/[8] 何时变
- 如要 pointer→P 的槽号：`S+0xC0` 低/高 32（0x4_15C89498/+4）已有；R 的 rs 变化也有
**这样一条时间线就能直接看：S14 是否 = S70>>16（是否 hold）、S80 是否随 pass 变、Punit0/8 是否错开、S30 是否与 S14/S80 同步。**

### 5.5 要「同调用原子」的铁证 → probe 站（下一轮若有包）

被动读永远有 ~15–28 ms/字段 + 60 Y1/s 的 skew；要铁证就得在同一个 CALL 里同时记录。建议 ≤6 站：

| 站（file / PA） | 记什么 | 回答 |
|---|---|---|
| `0x3893E8` / `0x389BD8`（入口/传参前） | 当前 `Punit[0]`、`Punit[8]`、`P`；`S14,S80,S70,S10,S12,S0`；`R`；`P+0xAC`,`P+0x6C` | 同调用是否 Punit0≠Punit8；S14/S80 的现场 |
| `0x389BDC` 返回 `0x389BE0` 后 | `S30`、`S14`、`S80`、`S70`、`S10` 一次拷出；P block `[S14]`（两 face 各 2B/s16） | **`S30 == Pblock[S80][S14]` 的同调用证明** |
| `0x37DCD0` 入口 / `0x37DCE8` / `0x37DDF8` | commit 调用计数、AC==dedup skip 计数、key 命中/miss、成功数；末次 `P+0xAC`、`P+0x6C` | commit 有没有跑；R copy 是几代 |
| `0x37DC50` 入口 / `0x379708` / `0x379788` | snapshot 次数、src slot、dst(P) 指针、`Punit[8]` 写次数 | P 何时换；src 哪个 PD_CTX 槽 |
| `0x376FD4` / `0x38A638` | promote 次数、新旧 P、与 Punit[8] 的关系 | Punit0 何时推进 |
| `0x37D7F4` | build 计数、`x21==Punit[0]`/`Punit[8]` 次数、key_changed、old/new key | H5 在 ns5 这代是否仍发生（live slot 原地重建） |

> 若只能装一个站：**`0x389BE0` 读 `S30,S14,S80,S70,S10,S12` + P/S14 的两个 s16** 最具决定性。

---

## 6. 边界 / 未决（○）

1. **P block 从未被直读**：本报告所有 P 的具体 s16 值（P[390]=46、P[348]/P[471]=179/54）都是「S30 是 P 直读 + S14 假设」的推论，不是 P raw。**○** 下一枪必须 dump P。
2. **175136 无 S14/S80/S10/S12**：该版 JSON 没采（175508 才加 S14/S80）。因此 179/511 是否来自 S14=511 无法判；54 无 R 匹配仍成立。
3. **S10 hold 的 live 值全无**（ns5/ns4 的 32 列无 S10）：S14 滞回假设只由静态 `0x388938/0x388954` 支持；3 个旧窗（drv/pd4/postgate）S14=S70>>16 说明一般态不滞回，但 175136 当时是否 hold **○**。
4. **S80 live 值 175136 未采**；175508 S80=1 是后读（晚于 snap0 几读），按 s70 稳定 390 推同拍，标 ◇。
5. **`Punit[0]!=Punit[8]` 的 live 两例是串口两次读（~28 ms 间隔）** → 只能证明「曾不等」，不能证明持续时长/是否 `[8]` 始终较新（静态 `0x376FD0` 证明 promote 方向 `[8]→[0]`，故 `[8]` 是 pending 新代）。◇
6. **H5 旧数据（mini5 60p 12-15）**不是 ns5 这代：`dedup_skip 81%`、`live rebuild 213/403` 是机制旁证，**不等于 ns5 的 commit 成功率**。ns5 的 commit 次数/dedup 是否仍同样跳过 = ○。
7. **`P+0x6C` 读法**：在 snapshot 后的 P 里 `+0x6C` 是 build 写的最新 key；copy 里的 `+0x6C` 是 commit 当时 P 的 key（`R+0x623C`）。两者不等 ⇒ key 漂移（与 H5 同型），不是同代。
8. **P 的 `+0xA0`（commit 门）**按 `ldr x1` 是 8 B；读作 u32=0 通常够，但若要严格按 u64 读；○ live。
9. **本报告不改任何代码/数据**；未连相机。`P_cur=0x1_0FDF8998` 在 a1rt 的 60p A 路不是当前 P（Punit0=arr2[1]）；不要把 `P_cur+0xC0` 当普适的 S30 源——先看 `Punit[0]`。
10. **`0x37DC50` 的 dst 是调用者传入的**：A 路是 `arr2[cur]`（`0x37D9E0` 从 `0x15C8898D` 取 cur），B 路是固定 `P_cur`；`0x37DC50` 本身不看 Punit。故「0x37DC50 写哪个 Punit 槽」的答案是：**不写任何槽**；它写 dst，caller 写 `Punit[8]`。

---

## 附：复算/核对（可跑，只读）

```python
import struct
# 1) 175136: b1 与 T2 valid 集合一致（81）；b0/T1 48
for tag in ('ns5_rec_175136','ns5_rec_175508'):
    b0=struct.unpack('<779h',open(f'work/round11/{tag}_b0.raw','rb').read())
    b1=struct.unpack('<779h',open(f'work/round11/{tag}_b1.raw','rb').read())
    t=open(f'work/round11/{tag}_T2.raw','rb').read()
    sc=[struct.unpack_from('<H',t,i*16+12)[0] for i in range(779)]
    print(tag,'b0 valid',sum(v!=0x7fff for v in b0),'b1 valid',sum(v!=0x7fff for v in b1),
          'T2 valid',sum(s!=255 for s in sc), 'T2==b1', set(i for i,s in enumerate(sc) if s!=255)==set(i for i,v in enumerate(b1) if v!=0x7fff))

# 2) S30 观测值在抓到的 R copy 两 face 全表出现次数
for tag, vals in (('ns5_rec_175508',[46]),('ns5_rec_175136',[179,54])):
    for face in ('b0','b1'):
        b=struct.unpack('<779h',open(f'work/round11/{tag}_{face}.raw','rb').read())
        for v in vals:
            print(tag,face,v,[i for i,x in enumerate(b) if x==v][:10])
# 输出：175508 46 在 b0/b1 都是 []；175136 b0 无 179/54，b1 179 仅 [511]、54 无。

# 3) s70 word 解码（175136 trace / 175508 snap）
for w in (0x015C0814,0x01D70B14,0x01860915,0x01830a12,0x01b20a18,0x01a90a0f):
    idx=w>>16; row=(w>>8)&0xff; col=w&0xff
    print(hex(w),'idx',idx,'row',row,'col',col,'check',row*41+col==idx)
# 175136: 348=(8,20) / 471=(11,20); 175508: 390=(9,21); drv/pd4/postgate 同式

# 4) 旧 3 窗 S14==S70>>16, S12==S70&0xffff (drv 25364754/387/2322; pd4 28445208/434/2584; postgate 27855375/425/2575)
for s70,s14,s12 in ((25364754,387,2322),(28445208,434,2584),(27855375,425,2575)):
    assert s14==s70>>16 and s12==s70&0xffff

# 5) Punit0/Punit8 槽号 (ns1 12:31 / ns2 12:55)
for p0,p8 in ((0x10fe12e58,0x10fdff2c8),(0x10fe02760,0x10fe05bf8)):
    print((p0-0x10fdfbe30)//0x3498,(p8-0x10fdfbe30)//0x3498)

# 6) S30 = Pblock 索引式（静态，来自 0x383800–0x383824）：
#    off = 0xC0 + 2*(0xC36*S80 + S14); S80=1 -> P+0x192C+2*S14 (block1), S80=0 -> P+0xC0+2*S14 (block0)
assert 0xC0+2*0xC36 == 0x192C
```

**交底**：`0x37DC50` 只写 `dst`（`dst+0xB0` ← `PD_CTX[slot]+0xAEAC`），caller 写 staging `Punit[8]`，`0x376FD4`/`0x38A638` promote 到 `Punit[0]`；**P 不是 16 槽 Punit 环，而是 `Punit` 两槽指针 + arr2 8 槽 P 环**；`Punit[8]` 是 pending 新快照、不是上一份。`S30` 是 `Punit[0]` 的 block s16 直读：`P+0xC0+2(0xC36·S80+S14)`（S80=0 block0 / 1 block1；S14=idx，无 off-by-one）。R copy 是 commit 时 P 的冻结副本；**后一个 snapshot/promote 就能让 P 跑到 R 前面**，而且现有两窗的 `S30=46`（175508）与 `S30=54`（175136）在抓到的 b0/b1 全表都不存在 → **P ≠ 抓到的 R copy 已被数据证明**；但 P block 的 s16 表本身从未采过（○），179=b1[511] 只是巧合（除非 S14 滞回 511）。旧的 H1/H2 用 T2 判 S30 的做法被逐指令否定；下一枪必须同代读 **`Punit0/Punit8` + P block（两 face）+ `S14/S80/S10/S12/S70/S30` + R/copy/T2**，先 `memcmp(Pblock,copyblock)` 判同代，再谈 H1/H2。
