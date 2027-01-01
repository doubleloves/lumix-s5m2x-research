# round11 · offline：0x37AF10 的 status 结构 / cold-hot 语义 / `code` 来源 / 下一枪判据

> 2026-12-18 08:05–08:45｜子代理 `coldhot-status`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM/DRAM；**只新建本文件** `work/round11/offline_coldhot_status_20261218.md`，未改其它任何文件。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）；capstone 5.0.7 本轮新读：`0x37AF10–0x37B240`、`0x37B240–0x37B7A0`、`0x3796D0–0x379AE0`、`0x713580–0x714670`、`0x714810–0x714C50`、`0x8A0F10–0x8A11C0`、`0x8CAC00–0x8CACD0`、`0x849700–0x849A00`、`0x8BC0D0–0x8BC310`、`0x3893D8–0x389990`。
> 地址口径：**file** = 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`PD_CTX[slot]=0x1_15C22500+slot*0xE2B8`、`ring=0x1_15C21EF8`（7×0xDC）、`S=0x1_15C893D8`。
> 证据级：**◆** 逐指令/逐字面量/JSON 直读｜**◇** 控制流 + 读数自洽的强推断｜**○** 缺 live / 未证。
> 引据（只读）：`offline_stageb_invalid_20261218.md`（§C/D）、`offline_function_preview_pd_20261217.md`（§0/§1）、`invalid_s16_deep.md`、`offline_a4_recval_20261217.md`、`offline_fill_observability_20261218.md`、`offline_accept_diff_20261218.md`、`work/s9port/probe/v95pd2/{README_v95pd2.md,NOTES.md,build_v95pd2.py}`、`work/round11/pd2_read_60p_rec.json`、`work/a1_decouple/README.md`。

---

## 0. 一页纸（◆/◇/○，先看这 18 条）

1. **◆ `status` 是 `0x713580` 的 16 B 栈上完成包**：`[+0x00]=u32 code`、`[+0x04]=u32 0（恒 0）`、`[+0x08]=DTO 指针（=x19）`。它在 0x713580 的 4 个出口写好，**作为 x1** 经回调链传给 `0x8A0F10`（x0=slot_rec）。
2. **◆ `code` 是 PBLM job 的完成/错误码，不是"冷热状态"**：**0 = 成功**（唯一来源：`0x714820` 返回 0 → `0x714810` 桩返回 0 → `0x713b88` 的 d0=0）；**非 0 = 提前退出/错误码**：**2**（参数/模式/flag 门）、**3**（GEO count≠W×H，或 0x714820 返回 3）、**5**（`job+0x198≤0x49B4F` 缓冲门）、**6**（`0x10c3c00`/`0x94c` 等 HW 失败支）。本函数里没出现 1/4/7/8。
3. **◆ 所以 `cbz w0` 是 成功(冷) / 失败(热) 的二分：热 = PBLM job 错误支，不是"正常稳态"**。热支：`PD_CTX[slot][0]=0x100|code`、只拷 `DTO+0xC710→PD_CTX[slot]+0xC718`（0x186C，block1 段），**不调 0x379AE0、不调 0x37DC50 snapshot、不 commit**。
4. **◆ cold ⇔ `0x714820` 返回 0**（`0x714810` 是 `mov w0,#0; ret` 的 stub，恒 0）。`0x714820` 只有 1 个 `ret`（0x71498c），只返回 **0 或 3**；返回 3 的唯一条件 = `0x7149a8 ldrh w1,[x5]; cmp w1,#0xd5c; b.hi 0x714bd8`（x5 = workbuf+0x49940，即 0x713b54 存的 count），并且它在**该 face 的 gate 循环之前**。
5. **◆ 不存在"cold 每个 slot 只发生一次"**：`status` 是 0x713580 每次 job 在栈上新造的；没有持久 `status[0]`，也没有任何"把它重置回 0"的写者（全文找不到把 status 清 0 的 store）。每个 job 各自判 cold/hot；**同一个 PD_CTX slot 可以反复 cold**。
6. **◆ 落盘的是 `PD_CTX[slot][0]`（另一个字）**：cold → **1**（= `[sp+0x58]` = ring entry+4，由 `0x379800@0x37983c` 写 1）；hot → **0x100|code**；初值 0。唯一另一写者 `0x37b720` 写 0（入口 `0x379a6c` 只在 `0x37b650` 返回 0 时，静态看不达）。**1=冷，不是热**——旧 `e1_pdctx_idx3.json` 读侧 explain 把 `tag=1` 写成"热路径 `*x1+0x100`"是误标。
7. **◆ A4 / recval0 与 `PD_CTX[slot][0]` 无关**：`0x389938 cmp w1,#0; cset w1,ne`（w1=`[P+0xB0]`，W+0x5CA6=0 时）→ `S+A4 = (P+0xB0 != 0)`；`P+0xB0` = snapshot(`PD_CTX[slot]+0xAEAC`) 首 u32 = block0 头 = **recval0**（desc8/desc10 的常量，0 或 4）。`A4=0 ⇔ recval0=0`。**pd2 实测 cold=941/941 时 S+A4 hist=[1037,0]、recval=0** ⇒ **冷也 A4=0**。所以「A4=0 ⇒ code=0」不成立；A4 根本读不出 hot/cold。
8. **◆ 链（寄存器级）**：`0x713580`（3 个 `blr`，x0=cb[0]=slot_rec、x2=cb[8]=0x8A0F10、x1=sp+0xa0=&status）→ `0x8A0F10(x0=slot_rec,x1=&status)` → `0x8CAC00(x0=slot_rec+0x40, x1=&{0,status})` → `[slot_rec+0x48]=0x849700` → `0x849700(x0=table_entry, x1=&{0,status})` → `[entry]=&ring[idx]`、`[entry+8]=0x37AF10` → `0x37AF10(x0=&ring[idx], x1=status)`。
9. **◆ `0x849700` 的 x0 是 `0x16E658D8+idx*16` 表项**（`0x849740@0x849970–97c` 写 `{ring_ptr, 0x37AF10}`：`[desc+0xC0]=&ring[idx]`、`[desc+0xC8]=literal 0x1_1CDB0F10`；literal 在 0x37b628）；x1 是 0x8A0F10 现搭的 `{0,status}`。⇒ `0x37AF10` 的 x0 **既不是 DTO 也不是 status**，而是 **ring entry（0x15C21EF8+idx*0xDC）**，`u16[0]=slot`。
10. **◆ 两套独立索引**：**PD_CTX slot = ring idx（0..6）**（ring 7×0xDC，idx 在 `0x15C8706D`；`0x37b650` 按 `(i+1)%7` 轮转并写 `u16[ring[slot]]=slot`；`0x37b6a0` 写回 `0x15C8706D`；`0x37AF10@0x37af8c` 把当前 slot 写 `0x15C8706C`）。**DTO/job idx 是另一套（0..4）**：`0x8A1010` 计数器（`0x1_16EA68A4`）%5 → `job+0x194`。两者互相独立（5 槽 DTO vs 7 槽 PD_CTX）。
11. **◆ 0x37AF10 的调用频率 = PBLM job 完成数**：`0x713580` 全函数只有 1 个 `ret`（0x7137ac），在 3 个 `blr` 之后；**所有出口（含错误码 2/3/5/6）都先写 status 再回调**。所以每次 job 完成恰好一次回调（cold、hot 都调）。`0x37AF10` 无静态 BL/B（只被 0x849700 的 `br x2` 进入）。
12. **◇ H1（"preview 全程 hot"）与数据不自洽**：`nb7c` 只在 0x714820 的 gate（`0x714B7C`）里增长；而 2/5/6 都发生在 0x714820 **之前**（这些 hot 调用不可能产 nb7c）；唯一"先有 gate、后 hot"的是 0x714820 返回 3，但 `0x7149a8` 在每个 face 的 gate 循环**之前**。⇒ a1rt preview-A `+56,456` / preview-B `+245,765` 的 nb7c **几乎不可能来自 all-hot**；有 nb7c 就说明至少这些 job 过 gate 且 0x714820 返回 0 → **cold 必已发生** → H1（作为"全热"解释）基本不成立。
13. **◇ H1 只剩两种形态**：(a) `0x37AF10` 完全没被调（回调链断）——但链上 0x8A0F10/0x8CAC00/0x849700 在本 build 都无早退（status[4] 恒 0、表项恒非空），静态看不成立；(b) **有 hot、code=3**（count/几何），把"有 gate 的 preview 段"与"hot 的段"分开看——下一枪 code 直方图 + `0x713b70`/`0x7149a8` 可判。
14. **◇ 若下一枪 status 真的非 0，首选怀疑 3（count/几何）**：`a1`/`a1rt` 两轮都挂，而 A1 把请求 C 三元组改到 movieCtx（eSM42→T0[42]→SDM18 h2v2）；若该几何使 PBLM 的 count / W×H 与 41×19 的 W/H 对不上 → `0x713b68` 或 `0x7149a8` → 3 → hot → stage B 跳过。**可证伪**：看 `0x713b70`/`0x7149a8` 谁命中；或按 accept_diff §0.6-14 去掉 A1 做 A/B。**这只是候选，不是已证。**
15. **◆ 旧 13:37 `cold=941/941` 的唯一出处**：`work/round11/pd2_read_60p_rec.json`（v9.5-pd2，probe_hash `cfcb3c86…`，timestamp **2026-12-16T13:37:55**，mode `60p_rec`，**CNT 站 `0x37AF4C`**）：calls=941、cold=941、hot=0、codes 1..8 全 0、idx_last=6、old_status=0、old_head=0；SNAP n=941、**status=1**、head=0、src8=6、recv=1、recval=0、W/H=41×19。30p 没有 cold/hot 数据。`old_status=0`（末拍单值）与 cold 写 1 表面不自洽 → 记 ○（不影响 cold/hot 结论）。
16. **◆ 下一枪最小计数**：`0x37AF4C`（**status[0] 0..8+other 直方图**，别只记 cold 计数）+ `0x713B70`/`0x7149A8`/`0x714BD8`/`0x714974`（hot 成因）+ `0x379AF4`(sb entry)+`0x37A3FC`(sbblk)+`0x37A7AC`(eval,w11 和)+`0x37AB80`(valid 写)+`0x37C400`(fill)+`0x37C97C`(fill_valid)+`0x37DC58`+`0x37DCD4`+`0x37DD24`；末读 7 槽 `PD_CTX[i][0]` + `0x15C8706C/6D` + flag0/flag1 + ROI + block1 s16/u32 + S+A4。
17. **◆ 判据一句话（新语义）**：`cold=0 ∧ all status=0` → 0x37AF10 没被调（查链/覆盖）；`cold=0 ∧ hot>0` → **H1 成立，但它是错误码**（2/5/6 发生在 gate 之前 → 若 nb7c>0 自相矛盾；3 → 看 geo/count）；`cold>0` → **H1 ✗**（stage B 必被调）→ 看 `0x37A3FC`/w11/valid 写 → H2/H3；`valid_wr>0` 而末表仍全 0x7FFF → H3。
18. **◆ "若 H1 属实怎么让它变冷"**：没有开关/状态位；**让 `0x714820` 返回 0** 即可 = 它之前的门全过 + `u16[buf+0x49940] ≤ 0xD5C` + GEO `count == W×H`。逐条门见 §6。

---

## 1. status 结构、取值域、写者

### 1.1 结构（◆）

`0x713580` 的栈帧（`stp x19,x20,[sp,#-0xb0]!`）里，**`sp+0xa0..0xaf` 是 16 B 的完成包**：

| 偏移 | 宽度 | 内容 | 谁写 |
|---|---|---|---|
| `+0x00` | u32 | **code**（0=成功；非 0=错误码） | 4 个出口（下表） |
| `+0x04` | u32 | **恒 0**（占位/保留） | 同上（`str d0` 的 d0 高 32 位全 0；`stp w21,wzr` 的 wzr） |
| `+0x08` | u64 | **DTO 指针** = x19 = `0x17180180 + idx*0xE2B0` | 每次出口前 `str x19,[sp,#0xa8]` |

- 0x713580 入口：`ldr x0,[x0,#0x10]; ldp x28,x19,[x0,#8]; ldr x20,[x0,#0x18]` → **x28=job0x260、x19=DTO、x20=cb**（cb 是 0x8BC0D0 栈上的 `{slot_rec, 0x8A0F10}`，0x8A1140 建）。
- 3 个回调调用点（**全部**是 `add x1,sp,#0xa0; str x19,[sp,#0xa8]; ldp x0,x2,[x20]; blr x2`）：`0x7137a0`、`0x713b98`、`0x713bfc`。→ `x0=cb[0]=slot_rec`、`x2=cb[8]=0x8A0F10`、`x1=&status`。
- `0x8A0F10` 第一个检查：`ldr w2,[x1,#4]; cbz w2,0x8a0f1c; ret`。本 build 4 个写点的 `[+4]` 都是 0（d0 常量高 32 位=0；`stp w21,wzr` 的 wzr）⇒ **这个早退永远不走**。

### 1.2 4 个 `status[0]` 写点（◆，capstone 直读 + 字面量 dump）

| 写点 | 指令 | 写入值 | 触发/标签 |
|---|---|---|---|
| `0x713794` | `str d0,[sp,#0xa0]`（0x713790 汇合） | **2**：`0x71378c ldr d0,[0x7145a0]`；**5**：`0x7137d4 ldr d0,[0x7145a8]`（经 0x713790） | 2 = 0x713778"默认失败"（见下）；5 = `0x7135b0 b.ls 0x7137b0`：**`[job+0x198] ≤ 0x49B4F`**（缓冲尺寸门，log w3=0x99 / x0=0x49950 / x1=0x49950−w1），随后 `0x7137cc` log → 5 |
| `0x713b88` | `str d0,[sp,#0xa0]` | **0**：`0x71447c movi v0.2s,#0`（0x714480 `cbz w0,0x713b88`）；**2**：`0x713c74 ldr d0,[0x7145a0]`（0x713c60 log 支）；**3**：`0x713b84 ldr d0,[0x714658]`（0x713b70 geo fail）；**6**：`0x713cb4`/`0x71458c ldr d0,[0x714648]` | 0 = **成功**（0x714810 返回 0）；3 = `0x713b68 cmp count,W*H` 不等；6 = `0x10c3c00`/`0x94c` 失败支 |
| `0x713bf0` | `str d0,[sp,#0xa0]` | **2**：`0x713be8 ldr d0,[0x7145a0]` | `0x713be4` 支 = `0x713bd0`（第二趟 dispatch 的 mode 门失败）fallthrough |
| `0x714498` | `stp w21,wzr,[sp,#0xa0]` | **w21 = 0x714820 的返回值（0 或 3）**；只有 `cbnz w0,0x714488` 才到这条 → 此处 w21 **非 0（=3）** | `0x714444 bl 0x714820` → `mov w21,w0` → `cbnz w0,0x714488`（log）→ `stp w21,wzr` → 0x713b8c 回调 |

**→ `code` 的取值域（本 build）**：`{0, 2, 3, 5, 6}`；`0` 只有一条路：`0x714820` 返回 0 → `0x714810` 返回 0 → `0x713b88` 的 d0=0。

### 1.3 走 2 / 5 / 3 / 6 的入口条件（◆，用于反推"为什么热"）

- **2**（`0x713778` 汇合；`mov w2,#...` + log 后 `ldr d0,[0x7145a0]`）来自：
  - `0x71359c cbz x0,0x713778`：`[job0x260+0x190]==0`（=slot_rec+0x18 的 metrics 句柄，0x8A11C0 放）。
  - `0x713744 b.hi 0x713778`：`[job0x260+0x16c] > 8`。
  - `0x7136f0 b.ne 0x7137dc` → 0x713778：`[job0x260+0x1a4] ∉ {0,1}`。
  - `0x713824 b 0x713778`：`[job0x260+0x1b4] ∉ {0,1}`。
  - `0x713770 → 0x713778`：`mode=[job0x260+0x1ac] ∉ {3,4,6,8,9}`（正常写 5，走 0x713c34 支）。
  - `0x713bd0`：第二趟 dispatch 的 mode 门（0x7139b0 起，同集合）。
  - `0x713c60` 支：`[job+0x174]>8`（0x713efc）、`[job+0x1d0]∉{0,1}`（0x713f38）、mode 支（0x7144dc/0x7144e4/0x714530/0x714544）等。
- **5**：`[job+0x198] ≤ 0x49B4F`（0x7135a8–b0）。日志里 `w3=0x99`。
- **3**：`0x713b68 cmp w0,w1,uxth`（w0=`u16[buf+0x49946]*u16[buf+0x49944]`（W×H）、w1=`u16[buf+0x49940]`（count，来自 0x10c4070））不等 → 0x713b70 log → 0x713b84 → 3；**或** `0x7149a8 ldrh w1,[x5]`（x5=`workbuf+0x49940`，同 count）`> 0xD5C` → `0x714bd8 mov w0,#3; b 0x714978`（0x714820 返回 3 → `0x714498` → 3）。
- **6**：`0x713b2c cmn w0,#0x320,lsl#12; b.eq 0x713cac`（0x94c 返回）→ 6；`0x714570 bl 0x10c3c00` 后 → 6。
- **0**：`0x714820` 返回 0 → `0x714810`（`mov w0,#0; ret`，恒 0）→ `0x713b88`（d0=0）。

> **注意**：`job0x260` 的 `+0x16c/+0x174/+0x190/+0x198/+0x1a4/+0x1ac/+0x1b4/+0x1d0` 是 0x37B240 组 desc → 0x849740 → 0x8BC0D0 拷进 job0x260 的字段（desc/ring 链，非 PBLM 结果）；0x7149a8 的 count 是 PBLM HW 读回的统计。两部分都可能是"热"的来源（前者静态/配置，后者运行期几何）。

---

## 2. 0x37AF10 入参从哪来（0x849700 链，寄存器级）

```
0x713580 (PBLM task, 3 个 blr 站点: 0x7137a0 / 0x713b98 / 0x713bfc)
  x0 = cb = {slot_rec, 0x8A0F10}   (0x8BC0D0 栈 sp+0x40 → 0x8A1160 传 0x714670 → 0x713580 的 x20)
  x1 = &status (sp+0xa0)           {code, 0, DTO=x19}
        │
        ▼  blr x2  (x2=cb[8]=0x8A0F10, x0=cb[0]=slot_rec)
0x8A0F10(x0=slot_rec, x1=status)
  x19=x1(status), x20=x0(slot_rec)
  ldr w2,[x1,#4]; cbz w2 → 继续（恒 0，不走 ret）
  ldr w0,[x19]; cbnz w0, 0x8A0F80     ; [x19]==0 时另做一段只读/记账（并存 DTO 到 0x1_16EA66F0、slot 低字到 0x1_16EA66EC）
0x8A0F80:  add x1,sp,#0x30;  x0=x20+0x40
           str wzr,[sp,#0x30]; str x19,[sp,#0x38]      ; &{0, status}
           bl 0x8CAC00(x0=slot_rec+0x40, x1=&{0,status})
0x8CAC00:  ldr x2,[x0,#8];  ldr x0,[x0];  blr x2        ; x1 原样
           ; [slot_rec+0x40] = job+0x198 (0x849740 写的表项 ptr)
           ; [slot_rec+0x48] = job+0x1a0 = 0x849700 (literal 0x1_1D27F700)
0x849700:  ldr x2,[x0,#8];  ldr x1,[x1,#8];  ldr x0,[x0];  br x2
           ; x0=table_entry → [entry+8]=0x37AF10, [entry]=&ring[idx]
           ; x1=&{0,status} → [x1+8]=status
0x37AF10(x0=&ring[idx], x1=status)
```

- **表项**（◆）：`0x849740` 在 `0x849970–0x84997c` 把 `[desc+0xC0]`、`[desc+0xC8]` 存进 `[0x16E658D8 + idx*16]`（`0x849958 bl 0x8A1010` 取 idx）。desc 是 0x37B240 的栈上 0xDC 结构（sp+0x50）；`0x37b58c stp x23,x0,[sp,#0x110]` → `desc+0xC0 = x23 = &ring[idx]`（`0x37b2c8 umaddl x23,w19,w23,x2`，w19=[0x15C8706D]），`desc+0xC8 = literal [0x37b628] = 0x1_1CDB0F10 = 0x37AF10`。**`0x37af10` 没有 BL/B 静态调用，只从 `0x849700` 的 `br x2` 来（全镜像 BL/B 扫描 0 命中）。**
- **x0 的语义**：ring entry = `0x1_15C21EF8 + slot*0xDC`，`0x37AF10` 先把 0xDC 字节 memcpy 到 `sp+0x54`；`ldrh w6,[sp,#0x54]` = **slot**（0..6，`cmp w6,#6; b.hi 0x37b190` 越界 log）。
- **x1 的语义**：status（§1）。`[x1+8]` 被 0x37AF10 当 DTO：冷路径 `memcpy(PD_CTX[slot]+8, [x19+8], 0xE2B0)`（0x37aff8–0x37b014）；热路径只 `memcpy(PD_CTX[slot]+0xC718, [x19+8]+0xC710, 0x186C)`（0x37afb8–0x37afdc）。
- `0x8A0F10` 尾部还做 `ldr x0,[x20,#8]; w1=1; w2=1; bl 0x8CAC60`（x0=slot_rec+8，0x900410 的句柄）——与 status 无关。

---

## 3. 冷/热切换、slot 环、`PD_CTX[slot][0]`

### 3.1 冷/热分支（◆，0x37AF10 逐指令）

```
0x37af4c ldr w0,[x19]          ; code
0x37af50 cbz w0,0x37aff0        ; 0 → COLD
HOT: 0x37af68 add w0,w0,#0x100
     0x37af6c str w0,[x2,x1]    ; PD_CTX[slot][0] = 0x100|code   (x2=PD_CTX base, x1=slot*0xE2B8)
     0x37af74 str w0,[sp,#0x40] ; 回调参数 x1={code, slot_ptr}（hot 时 status!=0 → 回调 A/B 不顺 snapshot）
     0x37afa0..b0 blr 回调表[slot]（0x3796D0 / 0x379730，看注册的 fn）
     0x37afb8..dc memcpy(PD_CTX[slot]+0xC718, DTO+0xC710, 0x186C)   ; 只 block1 段
     ret                                       ; 不调 0x379AE0，不 snapshot，不 commit
COLD: 0x37aff8..b014 memcpy(PD_CTX[slot]+8, DTO, 0xE2B0)
      0x37b02c bl 0x379AE0(desc+0xB2, sp+0x110, PD_CTX[slot]+8)      ; 唯一 BL，stage A/B/C
      ... QH bit2 / s16 delta（0x37b030–0x37b1b0）
      0x37b1b8 sxtw x10,w6; 0x37b1c4 x0=x10*0xE2B8
      0x37b1cc ldr w2,[sp,#0x58]      ; = ring entry+4  ← 0x379800@0x37983c 写 1
      0x37b1d0 str w2,[x1,x0]         ; PD_CTX[slot][0] = 1
      0x37b1d4.. → 0x37af70（公共尾：回调表 → block1 memcpy）
```

- **cold 的唯一判据就是 `status[0]==0`**（`0x37af50 cbz`）。没有其他"冷/热"开关。
- **`PD_CTX[slot][0]` 写者全集**（全镜像字面量 0x1_15C22500 只出现 2 处：`0x37b200`、`0x37b778`）：
  - `0x37af6c`：hot → `0x100|code`；
  - `0x37b1d0`：cold → `[sp+0x58]` = ring entry+4 = **1**；
  - `0x37b720`：`str wzr,[PD_CTX+0xE2B8*idx]` → 0（唯一调用点 `0x379a6c`，`cbz x0` 当 `0x37b650` 返回 0；`0x37b650` 恒返回 `ring+idx*0xdc` 非 0 ⇒ 静态不可达）。
  - 首次 = BSS 0。
- **"哪里把 status[0] 重置回 0"**：没有。status 是一次性栈对象（0x713580 每次进来新写 `sp+0xa0`）；上一 job 的 status 与下一 job 无关。若上一 job hot、下一 job 成功，同一个 slot 的 `PD_CTX[slot][0]` 会被 cold 覆写回 1（per-slot **最后写者胜**）。
- `0x37af8c strb w6,[0x15C8706C]` → 记录"当前 PD_CTX idx"。

### 3.2 slot 环 / 两套索引（◆）

| 项 | 值 | 机制 |
|---|---|---|
| ring | `0x1_15C21EF8`，**7 项 × 0xDC** | entry[0]=u16 slot（0..6）；entry+4=1（冷 tag）；+0xC8/+0xCC = src8/seq（来自对象+0x6C/+0x70，0x379848/50/54） |
| ring idx | `0x1_15C8706D`（u8） | `0x37b650`：`idx=(prev+1)%7`，写 `entry[0]=idx`，返回 `&ring[idx]`；`0x37b6a0` 把 `0x15C8706D=entry[0]`（=idx） |
| 当前 PD_CTX idx | `0x1_15C8706C` | `0x37AF10@0x37af8c` 写 |
| **PD_CTX slot** | = ring idx（0..6） | `0x37AF10` 的 `u16[sp+0x54]` = ring[idx][0] |
| **DTO/job idx** | `0x1_16EA68A4` 计数器 %5（0..4） | `0x8A1010` → `job+0x194`；DTO=`0x17180180+idx*0xE2B0`；slot_rec=`0x16EA6710+idx*0x50` |
| ring 写入者 | `0x379800`（`0x37b650` 分配 + 填 entry + 注册回调 + `0x37b6a0` 落 idx） | caller：视频 `0x3465C0@0x3469f0`、静照 `0x38A4E0@0x38A5B8` |
| 回调表 | `0x1_15C21E88 + slot*16 = {ctx, fn}`（fn=`0x3796D0` 或 `0x379730`；由 `0x379800@0x379984–0x379994` 按 `[x20+8]` 选，`0x37b6a0` 写） | `0x37AF10@0x37af90–b0` 按 slot 调，**cold/hot 都调**（fn 自己再看 code 决定是否 snapshot） |

> ⇒ "cold 每个 slot 只发生一次"**不成立**：slot 是 ring 的 7 槽轮转（每次 job 换一个），同一 slot 会被反复使用；每个 job 的 cold/hot 只取决于该次 job 的 status。**没有任何 per-slot 的"已冷过"标记**。

---

## 4. `PD_CTX[slot][0]` 的语义 / 和 A4、recval0 的关系（对 H1 推论的正面回答）

### 4.1 三个字段是三件事（◆）

| 字段 | 地址 | 值 | 来源 |
|---|---|---|---|
| `PD_CTX[slot][0]` | `0x1_15C22500 + slot*0xE2B8` | **1（cold）/ 0x100\|code（hot）/ 0** | §3.1；**不是** recval/A4 |
| flag0 / recval0 | `PD_CTX[slot]+0xADE8`(u8) / `+0xADEC`(u32) = DTO+0xADE0/+0xADE4 = block+0xAE0/+0xAE4（block=slot+8） | flag∈{0,1}；recval∈{0,4}（desc10 行常量） | 0x714820@0x714864–0x714870 由 job0x260 的 `[+0x168]/[+0x170]` 拷进 DTO（源 desc8：`0x1_16E5B2A8+(idx&7)*0x2C0` 的 `+0x16C/+0x170`/`+0x174/+0x178`）；0x379AE0 把它写进 block 头并读 `flag` 做 face 门 |
| **A4** | `S+0xA4` = `0x1_15C8947C` | 0/1 | `0x389938 cmp w1,#0; cset w1,ne`（w1=`[P+0xB0]`，W+0x5CA6=0 时）→ `0x389458 str w1,[S+0xA4]` ⇒ **`S+A4 = (P+0xB0 != 0)`** |

- `P+0xB0` = `0x37DC50` 从 `PD_CTX[slot]+0xAEAC` 拷的 0x30D8 首字 = **block0 头 = recval0**（`0x379B58 ldr w3,[x10,#4]; 0x379B5C str w3,[x7]`，x10=block+0xADE0、x7=block+0xAEA4=slot+0xAEAC）。
- ⇒ **`S+A4=0` 只等价于"最近一次 snapshot 的 block0 头 = recval0 = 0"**。它读的是 **P（快照）**，不是 `PD_CTX[slot][0]`，也不含 code。
- **反例（旧数据）**：pd2 13:37：`cold=941/941`，`S+A4` 直方图 `[1037,0]`（全 0），`recv=1 recval=0`，`snap_head=0`。**冷路径 100% 在跑，S+A4 仍全 0**（因为 60p 的 desc10 行 recval0=0）。
- 30p 的 `S+A4=1` 是 recval0=4（desc10 另一行）的自然结果（`offline_a4_recval_20261217.md`），不是"热/冷"。
- **结论**：题面里「A4=0 ⇒ recval0=0 ⇒ block0 的 `PD_CTX[slot][0]` 的 code 是 0（0x100|0?）」**不成立**（两处错：A4 与 slot[0] 无关；A4=0 与 cold 可同时成立）。**A4=0 不能反证 hot 没跑过，也不能证明 cold 跑过。**

### 4.2 那到底什么读数能反证 hot/cold（◆ 静态）

- 「**cold 跑过**」的直证 = `0x37AF4C` 的 status[0]==0 计数（或 `0x37B1D0` 写计数、`0x37B02C` bl 计数、`0x379AF4` entry 计数）。
- 「**hot 跑过**」= `0x37AF4C` 的 status[0]∈{1..8} 直方图非 0；或 7 个 `PD_CTX[slot][0]` 末值里出现 `0x1xx`。
- 「**有完成过（不论冷热）**」= 任一个 `PD_CTX[i][0] != 0`（cold→1，hot→0x1xx），或 `0x15C8706C`（当前 idx）被写过（初值 0，0x37AF10 第一次就写 0 也会是 0 → 只作旁证）。
- **注意末读的局限**：`PD_CTX[slot][0]` 是 per-slot **最后写者胜**；若某 slot 早先 hot 后又 cold，末读只剩 1。**要判全程，必须靠 0x37AF4C 的直方图**（v95pd2 的 CNT 站就是这么记的）。

> 旧读侧还有一处旧误读要更正：`work/round11/e1_pdctx_idx3.json` 的 explain 把 `PD_CTX[3] tag=1` 说成"热路径 `*x1+0x100`"；**1 是冷路径写的（ring[4]=1），热路径最小 0x101**。读 `PD_CTX[slot][0]` 不能只看"是否非 0"。

---

## 5. `0x37AF10` 的调用频率 / 谁调 `0x849700`

- **`0x713580` 所有路径 → 回调一次（◆）**：capstone 全函数只 1 个 `ret`（0x7137ac），3 个 `blr` 都汇到 0x7137a4；4 个 status 写点覆盖全部出口（含错误 2/3/5/6、含 0x714820 返回 3）。**⇒ 每次 PBLM job 完成=1 次 `0x8A0F10`=1 次 `0x37AF10`**；hot 也算一次"完成"。
- **谁调 0x849700**：`0x8CAC00`（`0x8A0F10@0x8A0F90`）。`0x8CAC00` 本身是通用 "call through pair"（全镜像 BL 引用 18 处，多数无关）；本链只有 `0x8A0F90` 这一处。`0x849700` 无 BL caller：它被当作 `job+0x1a0` 的指针（`0x8499e0` literal=0x1_1D27F700 → `0x849988 stp x1,x0,[x20,#0x198]`），再经 `slot_rec+0x48` 拿回。
- **队列/来源**：`0x37B240`（视频 `0x93A0E0`/`0x38A5BC` 每 AF 事件）→ `0x849740` → `0x8BC390` 入队 → `0x8BC0D0`（清 DTO/组 job0x260）→ `0x8A1160` → `0x714670`（DTQ 0x9B/0xDE/0x10F）→ 3 个 iefw_pblm 任务 `0x715CC0/D40/DC0` → `0x713580` → 回调。**每个 job 一次**。
- **频率量级**：预览 = 事件驱动（≈1 job/帧，见 `offline_function_preview_pd` §0-3）；录制窗 eSM42→SDM18 时 `w27p=0` ⇒ 那一段**没有 PBLM job ⇒ 没有 0x37AF10 调用**。a1rt 的 `nb7c` 是 preview 累计（stageb §4.1）——下一枪直接数 0x37AF4C 即可对账。
- **推论**：`0x37AF10 calls` 不是 cold 数；不能拿「0x37AF10 有调用」证 cold。要数字就要 0..8 直方图。

---

## 6. H1/H2/H3 的（修正）判据 + 下一枪最小清单

> 修正后的语义：**H1 不再叫"走热路径/没被回调"的含糊话，要拆成**：
> - **H1a = hot 错误支**（status[0]∈{2,3,5,6}）→ stage B 没跑；
> - **H1b = 0x37AF10 没被调**（回调链断 / 0x713580 没跑完）→ 链上无早退，静态几乎不可能；
> - **H1c = "有 gate 但返回 3"**（0x7149a8 count>0xD5C；或 face0 做完了 face1 才 return 3）。
>
> **H2** = cold 跑了但 block/face 不一致（flag→sbblk=0；或 stage B 读到的 plane0 全 0x7FFF；或只写 block1）。
> **H3** = cold 跑了、valid 也写了，但最后一次冷覆盖成全 invalid（last-write-wins）。

### 6.1 最小计数站（一次 shot；先装 6 站就能分 H1/H2/H3）

| # | 站（file） | 读什么 | 判读 |
|---|---|---|---|
| C1 | **`0x37AF4C`** (`ldr w0,[x19]`) | status[0] **0..8+other 直方图**；slot（w6）直方图；last | `st0=0`→**H1**；`st0>0`→H1 ✗，进 C2；`sum=0`→0x37AF10 没调（H1b / 覆盖问题） |
| C1b | `0x37AF50`(冷) / `0x37AF68`(热写) | 可省（= C1 的 0 / 非 0） | — |
| C2 | `0x37B02C`（`bl 0x379AE0`）或 **`0x379AF4`** | sb_call / sb_entry；应 ≈`st0` | `st0>0` 而 sb_entry=0 → 探针/覆盖 bug 或别的路（基本不可能：唯一 BL） |
| C3 | `0x37A3FC` | `sbblk`（face×block 循环；=2×cold 若 flag0=flag1=1） | `sbblk=0` 而 cold>0 → **H2a**（flag0=flag1=0）→ 读 flag |
| C4 | `0x37A7AC` | `sb_eval` + `Σw11`（mean w11） | mean w11≈0 → **H2b**（plane0 全 0x7FFF）；再读 block1/flags/plane0 原样 |
| C5 | **`0x37AB80`**（valid s16 写）/ `0x37A7EC`（invalid 写） | `s16_valid_wr`、`s16_invalid_wr` | valid_wr=0 → H1/H2；valid_wr>0 而末表全 0x7FFF → **H3** |
| C6 | **`0x37C400`** / **`0x37C97C`** | `fill_cnt` / `fill_valid` | fill=0 → 录窗没 fill（A 世界）；fill>0 & fill_valid=0 → fill 看不到 valid（H2/ROI/block1） |
| C7 | `0x37DC58` / `0x37DCD4` / `0x37DD24` | snap / cin / nofind | 分 snapshot 停 vs AC-dedup vs no-find（dedup 闭合：cin−nofind−fill） |
| **H0** | `0x713B70`（geo 3）、`0x7149A8`（count>0xD5C）、`0x714BD8`（0x714820 ret 3）、`0x714974`（ret 0 路径） | 4 个计数 | 若 hot 的 code=3：命中 `0x713B70` = GEO count≠W×H；命中 `0x7149A8`/`0x714BD8` = count>3420。没有命中但 code=3 来自其它支 → 查 `0x713cac` 等 |
| 末读 | **7 槽 `PD_CTX[i][0]`**、`0x15C8706C`、`0x15C8706D` | 7×u32 | `0x1xx`→该 slot 最后 hot（code=低字节）；1→cold；0→未写。**只作旁证，不能代替 C1 直方图** |
| 末读 | flag0/flag1/recval0/1（`slot+0xADE8..+0xADF4`）、ROI（`block0+5..+8`/`block1+5..+8`）、**block1 s16（`slot+0xC728`）/u32（`slot+0xCD40`）** | | H2 的非计数证据 |

> **最小 = C1 + C3 + C4 + C5 + C6 + C7**（6 站）＋末读。若预算紧：**C1 + C5 + C6** 三站先分"没跑 / 跑了没 valid / 有 valid 没进 fill"。
> 另：C1 的直方图**别忘了同时记 slot 与 last**（`0x37AF4C` 时 w6=slot、x20=slot*0xE2B8）。

### 6.2 预注册判据（if → then）

| 观测 | 判定 |
|---|---|
| `st0=0`（cold=0）且 `sum>0`（hot>0），codes 主要是 **2/5/6** | **H1a**（错误支）→ stage B 没跑。若同时 nb7c 增长 → **自相矛盾**（2/5/6 都在 0x714820 之前，产不出 nb7c）→ 先怀疑读/探针（如 nb7c 来自别处）或要查 `0x713b70`/`0x7149a8` 是否也命中 |
| `st0=0`、hot 全是 **3**，且 `0x713B70>0` | GEO count≠W×H：读 `u16[buf+0x49940]`（count）与 W×H（`+0x49944/46`）、job 的 W/H 来源（h2v2/A1 几何）；**A1 候选** |
| `st0=0`、hot 全是 **3**，且 `0x7149A8/0x714BD8>0` | count>0xD5C：看 count 是否被 h2v2/SDM18 放大；查 face0/face1 的 count 是否不同（face0 已产 nb7c 才 face1 失败） |
| `st0=0`、hot=0（sum=0） | `0x37AF10` 没被调：查 `0x713580`/`0x8A0F10`/`0x8CAC00`/`0x849700` 的入口计数、`0x379AF4`；静态链无早退 → 多半是探针未覆盖/装钩问题（H1b）；还可看 `P+0xAC`/`S+0xC0` 是否从未变 |
| `cold>0`，`sb_entry≈cold`，`sbblk=0` | **H2a**：flag0=flag1=0 → 读 flag/recval（DTO+0xADE0..）；回到 0x714958 的 face 门 |
| `cold>0`, `sb_eval>0`, `mean(w11)≈0` | **H2b**：stage B 读到的 plane0 全 0x7FFF（而 nb7c>0）→ 同拍读 block/face/flags + plane0（DTO+0x14 前 256 u16）；若 block1 有 valid → 读错块 |
| `cold>0`, `valid_wr>0`, 末表 block0 s16 仍全 0x7FFF | **H3**：last-write-wins（看最后一次冷调用的 w11/valid 与写时序） |
| `fill_cnt=0`（录窗内） | 没有 fill（record 0x00FF 是上次遗产）→ 先修 snapshot/commit |
| `fill_cnt>0`, `fill_valid=0`, `valid_wr=0` | fill 在跑但 s16 全 invalid → 回 stage B 输入（C1/C4） |
| `fill_valid>0`, `accept=0` | record 已写，但 scan 读不到 → 槽/ROI/arg10（查 S+0xC0 槽、R+0x6168 ROI、block1 头） |

### 6.3 "若 H1 属实，怎么让它变冷"

**cold 没有开关/状态位；cold ≡ `0x714820` 返回 0。** 要"变冷"= 让 0x714820 走满并返回 0，逐条（◆）：

1. `0x713580` 入口的前置门（都在 0x714820 之前，失败 → 2/5/6）：
   - `job0x260+0x190 != 0`（metrics 句柄；0x8A11C0 给）
   - `job0x260+0x198 > 0x49B4F`（缓冲尺寸门）
   - `job0x260+0x16c ≤ 8`、`+0x1a4 ∈ {0,1}`、`+0x1b4 ∈ {0,1}`
   - `mode = job0x260+0x1ac ∈ {3,4,6,8,9}`、`+0x174 ≤ 8`、`+0x1d0 ∈ {0,1}`
   - 各 HW/同步 call（0x10c3b50…、0x94c、0x10c3c00）走成功返回
2. `0x713b68`：GEO **`count == W×H`**（`u16[buf+0x49940] == u16[buf+0x49944]*u16[buf+0x49946]`）→ 否则 3。
3. `0x7149a8`：**`u16[buf+0x49940] ≤ 0xD5C(3420)`** → 否则 0x714820 返回 3 → hot（`0x714498`）。
4. 进 0x714820 后逐 face：`flag!=0` 才处理；`0x714B7C` 之前有多个 gate（range/w27/G3/v6…）但**它们只影响 plane0 valid，不产生 status**；最后循环收尾 `0x714974 mov w0,#0` → 0。
   - **即：gate 通过与否不影响 cold/hot；只有 count/几何与前置门影响。**
- **可操作杠杆**：如果下一枪 hot 的 code=3 且 `0x713B70`/`0x7149A8` 命中 → 把 PBLM job 的 count/W×H 弄回一致（例如**回滚 A1**：A1 把请求 C 三元组改到 movieCtx→eSM42→SDM18 h2v2；或把 W/H 改回 41×19 / 45×76）。**若 hot 是 2/5/6 → 是配置/参数门（job 描述符字段、缓冲），不是"数据差"。**
- 另：**不要**通过改 `0x37AF4C` 的 `cbz`/`0x37AF50` 强走 cold（会拿错误 DTO 做 stage B），也不要去清零 `PD_CTX[slot][0]`（无开关语义）。

---

## 7. 旧 `cold=941/941` 的出处与口径（◆）

| 项 | 值 |
|---|---|
| 文件 | **`work/round11/pd2_read_60p_rec.json`** |
| 探针 | v9.5-pd2，probe_hash `cfcb3c864c487ae2e04ac435436e6ec90d8f8bab9b51ac2064dcb86480761936`；timestamp **2026-12-16T13:37:55**；mode `60p_rec` |
| 站点 | **CNT `0x37AF4C`**（0x37AF10 冷/热分支前；`ldr w0,[x19]` 之前）；SNAP `0x37DC50`；Y1 `0x389AF0` |
| cold/hot | `calls=941`，`cold=941`（status[0]==0），`hot=0`；`codes 1..8` 全 0；`idx_last=6`；`old_status=0`；`old_head=0` |
| 快照 | `snap_n=941`、`snap_status=1`、`head=0`、`src8=6`、`recv(flag0)=1`、`recval0=0`、`W/H=41×19` |
| 其它 | S+A4 hist `[1037,0]`、state hist `[1001,0,0,6,12,0,10,0,8]`、score pass 23 / fail 4024、accept/Y1 1037 |

- 这是**唯一**的 cold/hot 实测数据（30p 没跑过 v95pd2；其它 Json 里没有 `cold` 字段）。`v95nx`/`v95cg` 的 `build_*.json` 里出现的 `0x37af4c` hook 字只是 `prev_v95pd2` 的**旧包元数据**（`prev_*` 段），**不是它们自己的站**；`v95nx`/`v95cg` 都没有 cold/hot 计数。
- `codes` 语义 = **status[0] 的值**（0..8；>8 归 other）。所以"codes 全 0"= 941 次全是 cold（0x714820 返回 0）。**没有单独的 `0x37AF50` hot 计数站**：探针只在 `0x37AF4C` 取 `[x19]` 的直方图，hot 就是非 0 桶之和（0x37AF50 只是 stock 的 `cbz` 指令本身）。
- **`old_status` 的疑点（○，不影响结论）**：CNT 的 `cnt_old_status` 只在**最后一拍**读一次 `PD_CTX[idx][0]`（不是直方图），末值 0；但 cold 路径会写 1（同轮 SNAP 读 `snap_status=1`）。合理候选：① last 那一拍 idx=6 的槽正好在 0x37AF10 前被清（0x37b720，静态不达）；② ring idx 没有按 7 轮转（若 0x379800 不是每 job 都调）或槽轮转与 DTO idx 混淆；③ 读数时点/偏移问题。**建议下一枪把 `PD_CTX[idx][0]` 当直方图（0/1/0x1xx）采，而不是单值**，顺便把这条钉死。
- `cold=941/941` 只证"这轮 60p 的 941 次 0x37AF10 全走 cold"（即 0x714820 全部返回 0），不能外推到 a1rt（a1rt 没采 CNT）。

---

## 8. 未决（○）与边界

1. **a1rt 的 status 值 ○**：a1rt 32 列里没有 `0x37AF4C`/`0x37A3FC`/`0x37A7AC`/`0x37AB80`/`0x37C400`；所以"H1 是否成立"只能下一枪。
2. **a1rt preview 段 0x37AF10 是否被调用 ○**：本轮只能从链（无早退）+ nb7c（gate 在 0x714820）反推；不能 100% 排除探针/派发异常。下一枪 `0x37AF4C` 的 `sum` 直答。
3. **hot code 在 a1rt 里是什么 ○**：下一枪 0..8 直方图 + `0x713B70`/`0x7149A8` 命中。
4. **A1 → hot 的因果 ○**：A1 只改请求 C 的三元组（eSM 46→42、SDM18 h2v2）；它是否改到 PBLM job 的 count/W×H 未证——`0x713B70`/`0x7149A8` 一枪即可裁。
5. **`cnt_old_status=0` vs cold 写 1 的疑点 ○**（§7）。
6. **`0x8A0F10` 在 status[0]==0 时写的两个全局**（`0x1_16EA66F0`←DTO、`0x1_16EA66EC`←slot 低字）的读者未追（○）；与 cold/hot 判定无关。
7. 本轮只读离线；未连相机、未 stage/apply、未写其它文件。

---

## 附：本轮关键字面量 dump（只读复核）

```
[0x7145a0]=0x2   [0x7145a8]=0x5   [0x714648]=0x6   [0x714658]=0x3      (status d0 常量；hi32 全 0)
[0x37b200]=0x1_15C22500 (PD_CTX base)   [0x37b230]=0x1_15C8706C (cur idx)   [0x37b238]=0x1_15C21E88 (回调表)
[0x37b600]=0x1_15C21EF8 (ring)   [0x37b608]=0x1_15C87070 (token)   [0x37b5f8]=0x1_15C8706D (ring idx)
[0x37b5f0]=0x1_15C21E80 (state)  [0x37b628]=0x1_1CDB0F10 (=0x37AF10)   [0x37b620]=0x1_0F870000 (W)
[0x37b210]=0x1_15C87074  [0x37b220]=0x1_15D5FEF0  [0x37b228]=0x1_1DF36BD8
[0x8499d8]=0x1_16E658D8 (dispatch 表) [0x8499e0]=0x1_1D27F700 (=0x849700) [0x8499e8]=0x1_1D27F720
[0x8a1158]=0x1_1D2D6F10 (=0x8A0F10)   [0x8a0fb8]=0x1_16EA66F0  [0x8a0fc0]=0x1_16EA66EC
[0x379aa8]=0x1_1CDAF730 (=0x379730)   [0x379ab0]=0x1_1CDAF6D0 (=0x3796D0)
[0x8a1040]=0x1_16EA68A4 (DTO idx 计数器)
0x713580: 只有 1 个 ret=0x7137ac；blr=0x7137a0/0x713b98/0x713bfc
0x714820: 只有 1 个 ret=0x71498c；mov w0,#0 @0x714974；mov w0,#3 @0x714bd8（b 0x714978）
0x37AF10: 0x37af50 cbz w0,0x37aff0；hot 0x37af68 add w0,#0x100；cold 0x37b1d0 str w2(=[sp+0x58])
```

*本文件只写 `work/round11/offline_coldhot_status_20261218.md`；未改其它任何文件；未连相机。*
