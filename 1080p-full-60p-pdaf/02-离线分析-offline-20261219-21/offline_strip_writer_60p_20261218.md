# round11 · 60p (eSM46) `entry+0x138` (strip_num) writer 专项 —— 谁写 2 / 两刀为何无效 / 下一刀

> 2026-12-18 19:15–19:45｜子代理 `strip-writer-60p`｜**全程只读离线**：未连相机、未跑 stage/apply/pdwrite、未写 DRAM/NAND；**只新建本文件** `work/round11/offline_strip_writer_60p_20261218.md`（临时脚本只放 `/tmp/stripana/`）。
> 代码：`work/compress_pr_app.bin`（V2.7，36,160,000 B；capstone 5.0.7，本文所有指令/字节本轮复算）。
> 真机读数：lead 19:12–19:19 的 2380 实测（**原文未落盘；本文按 lead 两条消息逐字转引，标 `[lead]`**）。ns6_*.json 与 strip 无关（AF s16）。
> 地址口径：**file**=app 镜像偏移；VA=file+`0x1_1CA36000`；PA=VA+`0x3_00000000`=**file+`0x4_1CA36000`**；给 console 的 `pdwrite/pdstream` 用连写 PA（如 `0x41D4BED50`）。
> 证据级：**◆证实**（逐指令/逐字节/既定读数）｜**◇推断**（静态+多源，未 live 单点）｜**○待证**（离线不能定；给读点/判据）。
> 承接：`offline_h3_fixpath_20261218.md`、`offline_h3_directread_20261218.md`、`evf_h3_decompile.md`（u200）、`evf_h3_fix_offline.md`（u248）、`geom3_probe_plan.md`（u203）。

---

## 0. 一页纸结论（先看这一屏）

### 0.1 一句话

> **60p（eSM46）的 `strip=2` 不是 `0xA91AD8` 那条 det 路径写的，也不是 `0xA88DF4` 那条默认分支写的**：它是 **SEN 的 `ce_imgpipe_sen_calc_strip 0xA888D0` 里一个把 2 写死的分支**（`0xA88D50 mov w1,#2; 0xA88D54 strb w1,[x19,#0xE8]`，`w25=2`），入口条件是 **`entry+0x5a` 与 `entry+0x5c` 两个参考上游都指向 type==3 的 SRO entry**（或 `ctx+0x3E8==1` 的另一条 2 支路，见 §3.2）。两条都 **不经过** `0xA88DF4`；同时 `0xA91BD8` 的 store 在 `+0x5a/+0x5c` 命中 type3 时被 **跳过**（`0xA91B7C–0xA91BC8`）。**⇒ 你们两刀正好都落在被绕开的支路上。**
> **下一刀 = 把 `0xA88D50/0xA88D58/0xA88D64` 三个 `mov` 的立即数从 2/2/4 改成 1/1/1（3×4 B）**；先用 1 次只读确认 `+0x5a/+0x5c`（与 `ctx+0x3E8`）走的是哪条 2 支路（§4.1 决策表）。**改完必须触发一次 set_config（配置 op）**——这些 writer 是**配置态**跑的，不是每拍；你们 19:15 写字段后屏仍左半是预期的。

### 0.2 十条（◆/◇/○）

1. **◆ 60p 8 条 entry 的 `+0x00` type（`[lead]` 19:19）= `[2,1,1,3,3,4,4,5]`** → 按两张 dispatcher 的 type→handler 跳表（本轮逐项解出，二者完全一致）：`0=SEN(type2)`、`1,2=MEM(type1)`、`3,4=SRO(type3)`、`5,6=B2B(type4)`、`7=B2R(type5)`。**能写 pipe0（SEN）`+0x138` 的只有 SEN 自己的两处：det `0xA91BD8` 与 calc_strip 的 4 个 `[x19,#0xE8]` 写点。**（§1、§2）
2. **◆ `0xA91AD8` 只在 `0xA90F90` 的 op `0x15`→`0xA913D4`（SEN det_img_info）里**；它算的 `w22=Σ(4 槽中 type1 上游的 ctx+0x24)`，只在 `0xA91BD8 strb w22,[x0,#0x138]` 用。**但这个 store 有门**：`0xA91B7C` 先看 `entry+0x5a`，再看 `entry+0x5c`，**任一合法且其 `entry+0x00 == 3` → `b 0xA91BDC` 跳过 store**（不写）。⇒ 只要 pipe0 的 `+0x5a/+0x5c` 命中 type3（pipe3/4 是仅有的 type3），**`0xA91AD8` 那刀对这个 entry 根本没执行到 store**（写了也不会被读到的 w22 值无所谓）。
3. **◆ `0xA88DF4` 只在 `calc_strip 0xA888D0` 的「默认分支」**：`0xA889A0` 先 `strb wzr,[x19,#0xE8]`（strip=0）→ 扫 `entry+0x5e..0x64` 4 槽、找第一个 **type1** 上游 → `0xA88DE4`：非 bypass 时 `ldrb w25,[up_ctx+0x24]`（**就是 0xA88DF4**）→ `b 0xA88AC0`。**默认分支只在「`+0x5a` 与 `+0x5c` 都不是 type3」时进**；且这条路**不 store strip_num**（store 由 det 的 `0xA91BD8` 负责）→ 所以「det 写 strip、calc 用同值 w25 切分」是成对的。
4. **◆ calc_strip 另有两条把 `2` 直接写死、完全绕开 `0xA88DF4` 的路**（§3.2）：
   - **路 A**：`+0x5a` 的 type==3 **且** `+0x5c` 的 type==3 → `0xA88A68 b.eq 0xA88D50` → **`0xA88D50 mov w1,#2; 0xA88D54 strb w1,[x19,#0xE8]`；`0xA88D58 mov w25,#2`（`ctx+0x3e8==1` 时 w25=4）** → `b 0xA88AC0`。
   - **路 B**：`+0x5a/+0x5c` **只有一边** type3 → 落 `0xA88A6C` 的 strip=1 分支 → `0xA88A74 ldr w1,[ctx+0x3E8]; cmp #1; b.eq 0xA88E9C` → `0xA88E9C: cmp W,#0x2A30; b.ls 0xA88AB4` → **`0xA88AB4 mov w1,#2`；`0xA88AB8 mov w25,w1`；`0xA88ABC strb w1`**（W=6004≤10800，成立）。
5. **◇（高置信，待 1 次只读确认）60p 走的就是 A 或 B**：两者都要求 `+0x5a` 或 `+0x5c` 指向 type3（pipe3/4），而这正好 (i) 让 det 的 `0xA91BD8` 被跳过、(ii) 让计算不经过 `0xA88DF4`。**W=6004、w25=2 的切分复算＝h_pix[0]=3318、h_pix[1]=3178、h_ofst[1]=2826 三数全中**（§3.4），与 `[lead]` 读数一致 → 60p 确实按 2 条切、不是 4 条。→ 待读：`entry+0x5a/+0x5c`（及 4 槽 `+0x5e..64`）、`ctx+0x3E8`（PA 见 §4.1）。
6. **◆ 回弹 `[2,1,1,1,1,2,1,2]` 的「部分」解释**：0=SEN（路 A/B 回 2）；**5=B2B(type4)、7=B2R(type5) 的 det 是「从上游拷」**（`0x9E3534/0x9E3D38`、`0x9F8A4C/0x9F8DF8` 都是 `ldrb [up_ctx+0x24]` 或 `ldrb [up_entry+0x138]`），上游还是 2 → 跟着回 2；6 也是 type4 但保持 1（它的上游不是 SEN 那路 / 上游=1）。1,2(MEM) 3,4(SRO) 保持 1：它们的 handler 这一轮没被调用或本来就取常量 1（`0xA5FE20 mov w2,#1`、`0xAA671C mov w1,#1` 等）。（◇：上游槽未读）
7. **◆ writer 只在配置 op 时跑，不是每拍**：SEN 的写点全在 `0xA90F90`（type2 op dispatcher，op 跳表 file `0x20F5A40`）的 op 处理里：**op `0x15`→det（0xA91BD8）；op `0x20`→`0xA91648`→`calc_strip(w1=0)`；op `0x25`→`0xA917B8`→`calc_strip(w1=1)`（写 entry+0x190 那套）；op `0x06`→`set_config`（唯一 caller `0xA91C88` → `0xA84660`）**。由 `0x9C5A10` / `0x9C5DB0` 两个 dispatcher 按 usecase 状态机逐 op 调用，**不在帧循环里**（另有 19:15→19:19 四分钟无自动重算支持）。**⇒ 直接写 `entry+0x138=1` 不会当场改 LDIV：要触发 op0x06（set_config）把 OHW/OH 重写才生效。19:15 那次回弹=中间跑过一轮 config（又把 0/5/7 算回 2、LDIV 又按 2 写）；之后没 config → LDIV 仍是旧值 3318 → 屏仍左半，符合预期，不能用来否定 strip 因果。**
8. **◆ 下一刀（首选，3×4 B；PA=file+0x4_1CA36000）**：
   | file | 原字节 | 原指令 | 新字节 | 新指令 | PA（连写） |
   |---|---|---|---|---|---|
   | `0xA88D50` | `41008052` | `mov w1,#2` | **`21008052`** | `mov w1,#1` | `0x41D4BED50` |
   | `0xA88D58` | `59008052` | `mov w25,#2` | **`39008052`** | `mov w25,#1` | `0x41D4BED58` |
   | `0xA88D64` | `81008052` | `mov w1,#4`（csel 的 fallback） | **`21008052`** | `mov w1,#1` | `0x41D4BED64` |
   → `strb w1` 存 1，且 `0xA88D68 csel w25,w25,w1,ne` 两边都=1 → **w25=1，h_pix 按 1 条重算**（不会「strip=1 但 sir 仍 3318」半新半旧）。只影响走到「两 ref 都是 type3」的那条路（60p 仅 pipe0；全局副作用=所有此类 SEN entry 都从 2 条改 1 条）。
   **单字备选**（只限「路 A」且 `ctx+0x3E8≠1`）：`0xA88A68 40170054`(`b.eq 0xA88D50`)→**`20000054`**（`b.eq 0xA88A6C`，落到 strip=1 分支）；但那条会再查 ctx+0x3E8/LRSB/+0x5e → 不用它当首选。
   **路 B 专用**：`0xA88AB4 41008052`→**`21008052`**（PA **`0x41D4BEAB4`**）一字即可。
9. **◇ 左半仍指向 strip**：能给出 <6004 的宽度的只有 strip 分支——strip>1 时 set_config 取 `OHW[0]←strip_info_r.h_pix[0]=3318`、`OHW[1]←3178`、`OH[1]←h_ofst[1]=2826`；strip≤1 时 `OHW[0]←img_in.W=6004`、`OHW[1..3]=4/2/2`、`OH[1]←shadow OH[4]=6084`。其它 `[lead]` 数都给不出半幅：**IHW=6102>6004**（不是折半）、**OVW=0 是 shadow（实际 OVW 恒=img_in.H=1384，`0xA84FD0` 覆盖）**、**OHW0 shadow=0（实际被覆盖）**、**OH4=6084**（LDIV 别的 slot）。⚠ 诚实的数字：**3318/6004=55.3%**，不是恰 50%（切分含 overlap 245 → 2×3318/3178 总 6496=6004+492）。若目测边界确为精确 3002，则还差一个因子（如 LDIV 实际只输出 OHW[0] 这一段）；**但 3318 仍是唯一候选数字，先修 strip 方向**（修后 OHW[0]=6004 应满宽）。
10. **○ 边界**：`+0x5a/+0x5c` 实际值、4 槽 `+0x5e..64`、`ctx+0x3E8`、`ctx+0x24` 未 live 读；路 A vs 路 B 未裁；B2B/B2R 上游槽未读（「拷 SEN」为 ◇）；`0xA88D50` 那 2 是「写死」这件事已逐字节确认；`0xA91AD8` 的 store 是否真的被跳过也取决于上述读数。

---

## 1. 60p entry 类型 → 哪个 handler（◆）

### 1.1 `[lead]` 19:19 的 60p 读数（eSM46，S6+v6+A1；`[lead]` 消息原文汇总）

| pipe | type | CID | img_in | other | strip | 归属（本轮解 type） |
|---:|---:|---:|---|---|---:|---|
| 0 | **2** | 0 | 6004×1384 | go 6004×1384；sir[0]=3318×1384 h_ofst 0；sir[1]=3178×1384 h_ofst 2826；`+0x13C=245`；`up52=-1`；ctx=0x1_17868CA8；siw0=0 | **2** | **SEN** |
| 1 | 1 | 1 | 0 | — | 1 | MEM |
| 2 | 1 | 2 | 6004×1128 | siw 3072 | 1 | MEM |
| 3 | 3 | — | 6004×1128 | go 6004×1384 | 1 | **SRO** |
| 4 | 3 | — | 6004×1128 | go 6004×1384 | 1 | **SRO** |
| 5 | 4 | — | — | — | **2** | B2B |
| 6 | 4 | — | — | — | 1 | B2B |
| 7 | 5 | — | 6004×1128 | — | **2** | B2R |

ctx0（`0x1_17868CA8`）：IHW=6102、OVW=0、OH4=6084、OHW0=0、hmix(`+0x430`)=0、LRSB(`+0x2CC`)=1、`+0x3D4`=1、in_frame=`0,0,1`。
（19:12–19:15 已打两刀：`0xA91AD8=f61c0012→36008052`、`0xA88DF4=39904039→39008052`，回读仍在；触发 set_config 后 60p 8 条仍全=2。之后直接写 8 条 `+0x138`=1 → 立刻回弹 `[2,1,1,1,1,2,1,2]`；19:19 仍是这个混合残留，无再重算。）
照片态（mode4、eSM0）8 条 strip=1、img_in 2008×1376 等——**未取打补丁前基线**（○，不可用来判补丁因果）。

### 1.2 type→handler（两张 dispatcher 跳表逐项解出；◆）

两个 dispatcher：**`0x9C5A10`**（w1=op；w0=usecase）与 **`0x9C5DB0`**（w1=op；w0=usecase）。二者按 `entry+0x00` type 分派到同一个 handler 集合（跳表：`0x9C5A10` 用 `0x9C5DA0→VA 0x1_1EB0F974`（file **0x20D9974**）；`0x9C5DB0` 用 `0x9C6290→VA 0x1_1EB0F98C`（file **0x20D998C**））：

| type | handler (file) | 模块名（日志串） | | type | handler (file) | 模块名 |
|---:|---|---|---|---:|---|---|
| 1 | `0xA5E520` | **MEM** (`[MEM]`) | | 12,13 | `0xA358C0` | **IPU** (`[IPU]`) |
| 2 | **`0xA90F90`** | **SEN** (`[SEN]`) | | 14 | `0xA6EBA0` | **R2Y** (`[R2Y]`) |
| 3 | `0xAA5320` | **SRO** (`[SRO]`) | | 15 | `0xA10EB0` | CNROTF (`[CNROTF]`) |
| 4 | `0x9F48B0` | **B2B** (`[B2B]`) | | 16 | `0xA08CA0` | CNROFL (`[CNROFL]`) |
| 5 | `0xA00410` | **B2R** (`[B2R]`) | | 17–21 | `0xA7DDC0` | **RSZ** (`[RSZ]`) |
| 6 | `0xA29A60`（det `0xA243B0`） | **HDR** (`[HDR]`) | | 17–21 | 同上 | （`0xA7DDC0`→`0xA73020` RSZ det_img_info） |
| 7 | `0xA517C0` | LTMRBK | | | | |
| 8 | `0xA47180` | LTMMAP | | | | |
| 9 | `0xA40AB0` | LTM | | | | |
| 10 | `0xAB1700` | TDNR | | | | |
| 11 | `0xA358C0` | **IPU** | | | | |

> 两表 type 1..21 的目标逐项相同（1→0xA5E520、2→0xA90F90、3→0xAA5320、4→0x9F48B0、5→0xA00410、6→0xA29A60、7→0xA517C0、8→0xA47180、9→0xA40AB0、10→0xAB1700、11/12/13→0xA358C0、14→0xA6EBA0、15→0xA10EB0、16→0xA08CA0、17–21→0xA7DDC0）。**⇒ 60p 的 8 条 type=[2,1,1,3,3,4,4,5] 直接裁到：SEN×1、MEM×2、SRO×2、B2B×2、B2R×1。**

### 1.3 SEN（type2）的 op 表（◆：0xA90F90 的 jump table @file 0x20F5A40，s16 偏移 from `0xA90FF4`）

只列与 strip 有关的：**op `0x06`→`0xA90FF4`→`0xA91C78 update_addr`+`0xA91C88 set_config(0xA84660)`**；**op `0x15`→`0xA913D4`（det_img_info，`0xA91BD8` 写 strip）**；**op `0x20`→`0xA91648`→`bl 0xA888D0(w1=0)`（calc_strip，写 entry+0x50 区 = `entry+0xA4..`）**；**op `0x25`→`0xA917B8`→`bl 0xA888D0(w1=1)`（写 entry+0x190 区）**。其余 op（0x00..0x26）见 `/tmp/stripana/`（op→target 表本轮解出；不一一列）。
`0xA84660` 的唯一 caller = `0xA91C88`；`0xA888D0` 的 caller 只有 `0xA91650`（op0x20）与 `0xA917C0`（op0x25）——即 **SEN 的 set_config 与 calc_strip 都只在 `0xA90F90` 这一个 handler 里**，没有第二个 SEN set_config。

---

## 2. `entry+0x138` 写者清单（CE 0x9C5000–0xAB6000）◆

> 扫描口径：① 直接 `strb w?,[x?, #0x138]`（byte 级全 align 扫，`0xFFC00000==0x39000000`，imm12==0x138）→ **33 条**；② 间接 `strb w?,[x?,#0xE8]` 且基址=entry+0x50（calc_strip 的 `x19`，或 `x19=entry+0x190`）→ **calc_strip 4 条 + MEM 3 条**；③ 多字节 writes 覆叠 0x138 的 `stp/str`（0x130/0x128…）逐条看过，**全是 `[sp,…]` 栈，无 struct 写**；④ `memset(entry+0x50,0,0x140)`（`0x9C7B84`）是唯一块写（随后 `0x9C7BAC` 写 1）→ 复位/初始化。
> 警告：任何「经由任意基址算术 + 非 0xE8 偏移」的写不能靠 imm 扫描排除；但本轮补的 0xE8 族与已知 init 已覆盖 SEN 全部 strip 写点（`0xA91BD8`+calc_strip），与 report/读数自洽。

### 2.1 直接 `strb #0x138`（33 条，按 stage 分组；全部基址 = pipe 表 `0x1_17875938` + idx*0x2D0）

| stage（type） | handler / det 函数 | writer file | 值来源（紧邻指令） |
|---|---|---|---|
| IMGPIPE init/reset | `0x9C6F10`（`[IMGPIPE]` `ce_imgpipe.c`） | **`0x9C7BAC`** | `mov w2,#1` → **恒 1**；先 `memset(entry+0x50,0,0x140)`（`0x9C7B84`）。复位清场用 |
| **SEN (2)** | `0xA90F90` / det `0xA913D4` | **`0xA91BD8`** | `w22`=Σ（4 槽 `+0x5e..64` 中 type1 上游的 `ctx+0x24`）；**+0x5a/+0x5c 命中 type3 → 跳过 store** |
| SEN calc_strip | `0xA888D0`（非 det，见 §2.2） | `0xA88A70` / `0xA88ABC` / `0xA88D54` / `0xA889A0` | 见 §3 |
| MEM (1) | `0xA5E520` 区（`ce_imgpipe_mem.c`） | `0xA5F0B0` | `ldr w0,[x20,#0x10c0]`（x20=x23+0x38）；==1 → 写 **1** |
| | | `0xA5FE20` | `mov w2,#1` → **1** |
| | | `0xA60638` | `mul w1,w23,w24`（**乘积**） |
| | | `0xA60BF4` | `ldrb w1,[x23,#0x24]`（上游 ctx+0x24） |
| MEM `update_strip_info` | `0xA58EC0` | `0xA59040` | `ldrb w0,[x27,#0x24]`（ctx+0x24） |
| MEM `set_zoom_rsz` | `0xA5A8F0` | `0xA5B538` | `ldrb w0,[x23,#0x400]` |
| | | `0xA5B6F4` | `ldrb w0,[sp,#0xa8]` |
| SRO (3) | `0xAA5320` | `0xAA6674` | `ldrb w3,[x0,#0x138]` → **拷上游 entry** |
| | | `0xAA671C` | `mov w1,#1` → **1** |
| | | `0xAA6884` | `ldrb w0,[x21,#0x24]`（ctx+0x24） |
| B2B (4) | `0x9E3460` | `0x9E3534` | `ldrb w0,[x19,#0x24]`（ctx+0x24） |
| | | `0x9E3D38` | `ldrb w0,[x20,#0x138]` → **拷上游 entry** |
| B2R (5) | `0x9F88C0` | `0x9F8A4C` | `ldrb w0,[x19,#0x24]`（ctx+0x24） |
| | | `0x9F8DF8` | `ldrb w1,[x26,#0x138]` → **拷上游 entry** |
| HDR (6) | `0xA243B0` | `0xA24928` | `ldrb w0,[sp,#0x9e]` |
| | | `0xA24AA0` | `ldrb w0,[sp,#0x9f]` |
| LTMRBK (7) | `0xA4B200` | `0xA4B454` | `ldrb w2,[x20,#0xe8]` |
| | | `0xA4B5CC` | `ldrb w0,[x26,#0x24]`（ctx+0x24） |
| LTMMAP (8) | `0xA43A10` | `0xA43AC4` | `ldrb w0,[x21,#0x138]` → 拷上游 |
| | | `0xA43B6C` | `ldrb w0,[x25,#0x24]`（ctx+0x24） |
| LTM (9) | `0xA39890` | `0xA399F0` | `ldrb w0,[x27,#0x24]` |
| | | `0xA3A378` | `ldrb w0,[x27,#0x138]` → 拷上游 |
| | | `0xA3A39C` | `ldrb w0,[x25,#0x138]` → 拷上游 |
| TDNR (10) | `0xAAB610` | `0xAAB6A4` | `ldrb w0,[x25,#0x138]` → 拷上游 |
| | | `0xAAB790` | `ldrb w0,[x25,#0x24]`（ctx+0x24） |
| IPU (11–13) | `0xA2D1E0` | `0xA2D41C` | `ldrb w1,[x22,#0x138]` → 拷上游 |
| | | `0xA2DDEC` | `mov w1,#1` → **1** |
| R2Y (14) | `0xA6EBA0` | `0xA6F14C` | `ldrb w2,[x24,#0x138]` → 拷上游 |
| | | `0xA6FA78` | `ldrb w0,[x25,#0x138]` → 拷上游 |
| | | `0xA6FDA8` | `ldrb w0,[x25,#0x138]` → 拷上游（前有 ctx+0x10c0==1 分支） |
| CNROTF (15) | `0xA10EB0` | `0xA10FF8` | `ldrb w4,[x28,#0x138]` → 拷上游 |
| CNROFL (16) | `0xA08CA0` | `0xA08DB4` | `mov w1,#1` → **1** |
| RSZ (17–21) | `0xA7DDC0`→`0xA73020` | `0xA73148` | `ldrb w0,[x22,#0x138]` → **拷上游 entry**（RSZ det_img_info，type2 分支） |
| | | `0xA73238` | `ldrb w0,[x22,#0x138]` → 拷上游（type0xF 分支） |

**小结**：33 条里 **只有 SEN 的 `0xA91BD8` 是「自己算」的**；其余 stage 的 det 绝大多数是 **「拷上游 entry+0x138」或「读上游 ctx+0x24」**（少量常量 1 / 乘积 / 栈值）⇒ **SEN(pipe0)=2 会沿链被复制给 5/7**。

### 2.2 间接写 `[x19,#0xE8]`（x19=entry+0x50；`w1=1` 时 x19=entry+0x190）

| 函数 | file | 说明 |
|---|---|---|
| **`ce_imgpipe_sen_calc_strip 0xA888D0`** | `0xA889A0` | `strb wzr,[x19,#0xE8]` → strip=0（先清） |
| | `0xA88A70` | `strb w1,…` w1=**1**（strip=1 分支） |
| | `0xA88ABC` | `strb w1,…` w1=**w25**（默认分支/覆盖：ctx+0x24，或 1、2） |
| | `0xA88D54` | `strb w1,…` w1=**2**（路 A 硬编码；`w25`=2 或 4） |
| `ce_imgpipe_mem_update_strip_info 0xA58EC0` | `0xA59040` | `strb w0,[x19,#0xE8]`，w0=`ldrb [x27,#0x24]` |
| `ce_imgpipe_mem_set_zoom_rsz 0xA5A8F0` | `0xA5B538` | `strb w0,[x24,#0xE8]`，w0=`ldrb [x23,#0x400]` |
| | `0xA5B6F4` | `strb w0,[x22,#0xE8]`，w0=`ldrb [sp,#0xa8]` |

> 这 7 条加上 §2.1 的 33 条 = 全部找到的 `entry+0x138` 写点。**60p 的 SEN pipe0 只会被 `0xA91BD8` 与 calc_strip 的 4 条写**（别的 stage 写的是别的 entry）。

---

## 3. 60p 的 SEN 路径与「两刀为何无效」（◆ 逐指令）

### 3.1 det（op 0x15 → 0xA913D4）里的 `0xA91BD8` 有门（◆）

```
0xA91440  mov w22,#0            ; Σ 初值
0xA91454..0xA91490  4 槽 = entry+0x5e/60/62/64（s16）；j≥0 且 type(j)==1 → 0xA91AB0
   0xA91AB0  ldrb w0,[up_entry+0xc] ; bypass==1 跳
   0xA91ABC  ldr x0,[up_entry+0x28] ; up_ctx
   0xA91AC0.. 首槽定格式（w24=ctx+0x20），后续不同 → 0xA92958 报错
   0xA91AD0  ldrb w0,[up_ctx+0x24]  ; ★ 上游计数
   0xA91AD4  add w7,w22,w0
   0xA91AD8  and w22,w7,#0xff       ; ← 你们第一刀
   ...
0xA91494  cmp w22,#4 ; b.ls 0xA91B7C ; >4 报 "Number of output memory error"
0xA91B7C  ldrsh x0,[entry+0x5a]          ; ← 门 1
          if x0!=-1 && type(x0)==3 → b 0xA91BDC（跳过 store）
0xA91BA4  ldrsh x0,[entry+0x5c]          ; ← 门 2
          if x0!=-1 && type(x0)==3 → b 0xA91BDC（跳过 store）
0xA91BCC  ldr x1,[pipe table]; madd x0,x26,#0x2d0,x1
0xA91BD8  strb w22,[x0,#0x138]           ; ← 只有两个门都不过才写
0xA91BDC  mov w0,w27 ; bl 0x9E09C0 ; ... → 0xA91C78 update_addr → 0xA91C88 set_config
```
**⇒ 若 `+0x5a` 或 `+0x5c` 指到 type3 entry（SRO=pipe3/4），`0xA91BD8` 完全不执行** ⇒ `0xA91AD8` 改成 `mov w22,#1`（原来就是 1，随循环每轮重设）也无处可写。**这就是第一刀对 60p 无效的机制（◇，取决于 +0x5a/+0x5c 读数）。**
（另：`w22` 在 `0xA91AE0..0xA91D48` 只被 `0xA91BD8` 用（17:49 directread 已核）；`0xA91AD8` 每个命中的 type1 槽都会把它置 1，最终必为 1；`cmp w22,#4` 也过（1≤4）→ 若 store 执行，strip 必为 1。**观测到 2 ⇒ store 没执行 ⇒ 门命中**——这是上述推断的强旁证。）

### 3.2 calc_strip（`0xA888D0`，op 0x20 / 0x25）的分支树（◆，w0=pipe idx，w1=0 → x19=entry+0x50）

```
x19=entry+0x50; W=entry+0x38 (6004); H=entry+0x3c (1384);  w24=W, w21=H, w28=W&0xffff
memset(x19+0x54,0,0x40)            ; 清 entry+0xA4..0xE3
h_pix[0]=W; v_pix[0]=H; h_ofst[0]=0  ; 0xA8894C..54
strb wzr,[x19,#0xE8]               ; 0xA889A0  strip=0 清
R5A=entry+0x5a; R5C=entry+0x5c      ; 两“参考上游” s16

if R5A!=-1 && type(R5A)==3:                      ; 0xA88958..0xA88978
    if R5C!=-1 && type(R5C)==3:                  ; 0xA88A50..0xA88A68
        ── 路 A ── 0xA88D50: w1=2; strb w1,[x19,#0xe8]=2
                    0xA88D58: w25=2 ; (ctx+0x3e8==1 → w25=4)
                    0xA88D6C: b 0xA88AC0
    else:
        ── 0xA88A6C: w1=1; strb …=1
           0xA88A74: if ctx+0x3e8==1 → 0xA88E9C:
                 cmp W,#0x2a30; W<=10800 → 0xA88AB4: w1=2 → w25=2 → strb 2   ── 路 B
                 else w1=4
           0xA88A80: if LRSB(ctx+0x2cc)!=1 → 查 +0x5e ref: type1 → w25=ctx+0x24 → strb
                     else w25=w1=1 → 0xA88ABC strb 1
else if R5C!=-1 && type(R5C)==3: 同上 0xA88A6C 的 strip=1 分支（可因 ctx+3e8==1 → 路 B）
else:                                            ; 0xA889A0
    for slot in entry+0x5e,0x60,0x62,0x64:       ; 0xA889B0 循环 4 槽
        if slot!=-1 && type(slot)==1 && bypass==0:   ; 0xA88DE4
            w25 = ldrb [ctx(slot)+0x24]           ; ★ 0xA88DF4 ← 你们第二刀
            b 0xA88AC0                            ; **不 strb**（strip 由 det 负责）
    w25=0
split:  w25 决定把 W 切成几条；h_pix[i]/h_ofst[i]/v_pix[i]/addr_ofs[i]
        写 [x19+0x58+16i] = entry+0xA8+16i（= strip_info_r）
```
- **`0xA88DF4` 只属于 `else` 默认分支**（R5A、R5C 都不是 type3）。它同时是 det 那条路的「同源镜像」（det 的 w22 也是这些 type1 ctx+0x24 之和）——所以先前 `offline_h3_fixpath` 把二者当「两个生成者同源」在**默认分支**成立；**但 60p 不走默认分支**。
- **路 A/B 都不读 ctx+0x24、不经过 0xA88DF4，直接把 2 写死** ⇒ 第二刀无效。
- 路 A 的 store 在 `0xA88D54`（`[x19,#0xE8]`）；路 B 的 store 在 `0xA88ABC`（w1=2）。两者最终 `w25` 都=2。

### 3.3 其它可矛盾项（为什么不是别的原因）

- `0xA91BD8` 若执行且 w22=1（已改）→ strip 会被写成 1；**实际观测 2 ⇒ 要么 store 被跳过（+0x5a/+0x5c 命中 type3），要么 det 这一轮没跑**。若 det 没跑，则 2 只能来自 calc_strip 里某个 store ⇒ 仍是路 A/B（因为默认分支只读 0xA88DF4=已改 1；strip=1 分支只写 1（LRSB=1）；`0xA889A0` 写 0）。**所以无论 det 跑没跑，2 的落点只能是路 A 或路 B。**
- `0x9C6F10` 的 `0x9C7BAC` 写 1 是 init；不写 2。
- 其余 32 条直接写点都是别的 stage 的 entry（按 type 分配，不会写 pipe0）。
- 8 条「全 2」→ 现读已是 `[2,1,1,3,3,4,4,5]` 对应的只有 0/5/7=2（回弹后）。**0/5/7=2 的传播链：0 由路 A/B 写 2 → 5(B2B)/7(B2R) 的 det 从上游拷贝（`0x9E3534/0x9E3D38`、`0x9F8A4C/0x9F8DF8`）→ 回 2；6 的 B2B 上游是 1 → 留 1**（◇）。

### 3.4 数字对账（◇→强）：`w25=2` 能把三个读数全算出来

用 `calc_strip` 的切分式（`0xA88B84..0xA88C08` 的 `w25=2` 路径）：
- `w1 = floor(W/w25/w13)*w13`；`w14 = floor((w3-1+entry+0x144)/w3)*w3`；`h_pix[0]=w1+w14`
- `w5=w1`；`h_pix[1]=w1' + w14'`，`w1'=floor((W-w5)/w3)*w3`，`w14'=floor((w3-1+entry+0x140)/w3)*w3`，`h_ofst[1]=w5-w14'`
代入 W=6004、w25=2、取 **w13=4**：`w1=floor(6004/2/4)*4=3000` → 要 h_pix0=3318 ⇒ w14=318（w3=4 需 `entry+0x144`∈315..318；w3=2 需 ∈317..318）。
`w1'=floor(3004/4)*4=3004` → h_pix[1]=3178 ⇒ w14'=174（w3=4 需 `entry+0x140`∈171..174）；`h_ofst[1]=3000-174=2826` ✓。
⇒ **`[3318,3178,2826]` 与 w25=2、对齐 4 完全首尾相合**（w3∈{2,4} 均可；w25=4 会给出完全不同的 4 段 → 可排除）。这也说明 2 的切分确实是「2 条、有 overlap（`+0x13C`=245 是另一路的字段）」。
> 参考：若 strip=1，`0xA88D8C` 支路 `h_pix[0]=floor(W/w3)*w3`（≈6004/6000）→ 与 3318 完全不同。

### 3.5 时序：config-time，不是每拍（◆ 结构 + 读数旁证）

- 写点都在 **op handler** 里，由 `0xA9*` 的 usecase 状态机在 `op0x15(det) / op0x20(calc) / op0x06(set_config)` 时调；不是帧回调。
- `[lead]` 19:15 写 8 条→回弹后到 19:19 未再自动变 ⇒ **非每拍**（若每拍，19:19 早应又全回 2 或全被刷）。
- **⇒ 直接写 `entry+0x138=1`（不触发 config）不会改 LDIV 的 OHW/OH**。19:15 之后屏仍左半 = LDIV 还是 strip=2 那一轮写的值（3318）。**必须触发一次 op0x06 set_config（切 30p↔60p / 录 1–2 s 停 / 切照片回视频均可）再判。**

---

## 4. 下一刀（file/PA/字节/判据）

### 4.0 先做 0 写确认（1 次 `pdstream`，≤30 s）

**① `pdstream 0x417875990 8 1 0`**（=entry+0x58 起 32 B；8×u32）
```
w0(0x417875990)=entry+0x58..5B:  s16(+0x5a)=w0>>16
w1(0x417875994)=entry+0x5C..5F:  s16(+0x5c)=w1&0xffff ; s16(+0x5e)=w1>>16
w2(0x417875998)=entry+0x60..63:  s16(+0x60)=w2&0xffff ; s16(+0x62)=w2>>16
w3(0x41787599C)=entry+0x64..67:  s16(+0x64)=w3&0xffff ; s16(+0x66)=w3>>16
（+0x58 本身 4B 为 0，可忽略）
```
对每个 s16 idx（≥0）读 `type = u32 @ 0x417875938 + idx*0x2d0`（只需 4B）。
**② `pdstream 0x417869090 1 1 0`** → `ctx+0x3E8`（u32；ctx0 PA=`0x417868CA8`）。
**③ 可选**：`pdstream 0x417868CCC 1 1 0` → `ctx+0x24`；`pdstream 0x417875A78 2 1 0` → `entry+0x140`（w0）与 `+0x144`（w1）（对账 §3.4；=0x417875938+0x140）。
**④ 确认 pipe3/pipe4 type=3**：entry3 = `0x417875938 + 3*0x2d0 = 0x4178761A8`，entry4 = `0x417875938 + 4*0x2d0 = 0x417876478`；各 `pdstream <PA> 1 1 0` 读 `+0x00` type（应=3）。

### 4.1 读数 → 选哪一刀（**一次只上一行；不叠**）

| 确认读（`+0x5a`,`+0x5c` 的 ref type；`ctx+0x3E8`） | 判定 | **下一刀** |
|---|---|---|
| **两边 type 都=3**（ctx+3E8 不用管；W=6004 的 2 段读数已说明它≠1） | **路 A**（0xA88D50–54） | **3×4 B（首选）**：`0xA88D50`=21008052、`0xA88D58`=39008052、`0xA88D64`=21008052 |
| **恰一边 type=3 且 ctx+3E8==1** | **路 B**（0xA88E9C→0xA88AB4） | **1×4 B**：`0xA88AB4` `41008052`→**`21008052`**（PA `0x41D4BEAB4`） |
| 恰一边 type=3 且 ctx+3E8≠1 | 路 B 不成立；应落 strip=1 分支 → 应写 1（与观测 2 矛盾） | 先别写：回头核 ctx+0x3E8 是否读对/是否 `LRSB`≠1；再核 `+0x5e` 槽 → 0xA88AB4 那条（`LRSB` 非1 时也会走到 2） |
| 两边都**不是** type3 | 默认分支；`0xA88DF4` 本应已生效 → 说明那次没真跑 det/calc（或触发的是别的 op） | 先做「触发 → 立刻读 strip」单变量复测；**不要乱打新刀** |

> 路 A 的 3 条 `mov` 是 `0xA88D50 mov w1,#2`、`0xA88D58 mov w25,#2`、`0xA88D64 mov w1,#4`；`0xA88D68 csel w25,w25,w1,ne`（`cmp w1,#1` 的 flag）。改成 1/1/1 后 **w25=1 与 store 1 同拍**。**这是「把 strip 2→1」的修法**；`w25` 也必须=1，否则 sir 会按 2 条算（半新半旧）。
> 路 B 的 `0xA88AB4` 只改 `w1=2→1`（`0xA88AB8 mov w25,w1` 随之为 1、`0xA88ABC strb w1`=1）。**注意**：`0xA88AB4` 也是「`LRSB≠1` 时 +0x5e 默认 2」的落点——当前 LRSB=1 不会走那边；改成 1 对那条路的影响未知（○），所以**只有确认 ctx+3E8==1 才用它**。

### 4.2 首选刀（路 A，3×4 B）逐条 capstone 验（本轮已验）

| file | 原 4B（LE） | 原指令 | 新 4B（LE） | 新指令 | PA（pdwrite 连写） |
|---|---|---|---|---|---|
| `0xA88D50` | `41008052` | `mov w1, #2` | **`21008052`** | `mov w1, #1` | **`0x41D4BED50`** |
| `0xA88D58` | `59008052` | `mov w25, #2` | **`39008052`** | `mov w25, #1` | **`0x41D4BED58`** |
| `0xA88D64` | `81008052` | `mov w1, #4` | **`21008052`** | `mov w1, #1` | **`0x41D4BED64`** |

```
# 写（3 条 pdwrite；都带 ic；顺序 50→58→64）
pdwrite 0x41D4BED50 21008052 sync ic     # 原 41008052
pdwrite 0x41D4BED58 39008052 sync ic     # 原 59008052
pdwrite 0x41D4BED64 21008052 sync ic     # 原 81008052
# 回滚（写回原字节）
pdwrite 0x41D4BED50 41008052 sync ic
pdwrite 0x41D4BED58 59008052 sync ic
pdwrite 0x41D4BED64 81008052 sync ic
```

**单字备选（仅路 A 且 `ctx+0x3E8≠1`）**：`0xA88A68` 原 `40170054`（`b.eq 0xA88D50`）→ **`20000054`**（`b.eq 0xA88A6C`），PA **`0x41D4BEA68`**。落到 strip=1 分支；该分支随后查 `ctx+0x3E8`（若==1 反而又走到 2！）与 LRSB（=1 → w25=w1=1）→ 只有确认 3E8≠1 才能用。**不如 3×4B 稳。**

**路 B 专用**：`0xA88AB4` `41008052`→**`21008052`**，PA **`0x41D4BEAB4`**（坑：不是 0x41D4BEB4；file=0xA88AB4 + 0x41CA36000 逐位复算 = 0x41D4BEAB4）。

### 4.3 写入后：判据（能区分「没触发 / 触发没生效 / 生效被清掉」）

1. **写前**：记原 4B（上表）、确认 `eSM=46`、`T0[46]=10`（`0x4172BDBC4`、`0x41EAD48C8`）。
2. **写**：3×`pdwrite … sync ic`（或路 B 1 条）；读回 match=1。
3. **触发 set_config**：切 30p↔60p，或录 1–2 s→停→回预览（要跑到 `op0x06`；**只写字段不触发=无效**）。
4. **立刻读回（同拍）**：`entry+0x138` (PA `0x417875A70`) 应 **=1**；`entry+0xA8` (PA `0x4178759E0`) 应 **≈6004**（sir h_pix[0]；strip=1 时 `align(W)`）；`entry+0xB8`（sir h_pix[1]，4B 读 `0x4178759F0`）应不再是 3178；`entry+0x94` 仍 6004×1384（op0x15 写，与 strip 无关）。
   - `strip=1` 但 `sir0` 仍 3318 → 只改了 store 没改 w25（或反之）→ 回看 §4.1 是否选错行。
5. **读 LDIV/影子**（可选）：`ctx+0x41A`（OHW0 shadow 会被 set_config 重写？实际 HAL 由 strip≤1 分支 `0xA85994` 取 img_in.W；shadow 未必变）；核心看**行为**：取景是否满、录 10 s 文件仍 1920×1080、30p 正常。
   - 若 strip=1 且 sir0≈6004 但屏**仍左半** → 那就不是 strip 单一（见 §5 / 交 h3-after-strip1-model 的后续判据）。
6. **回滚**：3×`pdwrite` 写回原 4B+`ic`；或拔电池（清 DRAM+补丁）。

### 4.4 若假设被读数否定（备选诊断，不投为修法）

- **`0xA84EAC`**（`ldrb w4,[x1,#0x138]`=`24e04439` → `mov w4,#1`=`24008052`，PA **`0x41D4BAEAC`**）：只让 set_config 走 strip≤1 分支（OHW0←6004、OHW1..3=4/2/2、OH1←OH4=6084）。**诊断**：若屏变满 → 因果=LDIV 宽度（=strip）确认；但 strip_num 仍 2、RSZ/其它消费者仍按 2 → **不是修法**。
- 其它：`0xA84F28 cmp w24,#1`（`1f070071`，PA 0x41D4BAF28）强制… 需同时改多条，不推荐。
- 若读数显示两边都非 type3：先复测「触发→立即读」（也许 19:12–15 的触发根本没跑到 op0x15/0x20）；在没确定前不改。

---

## 5. 「左半」是不是 strip 引起（数字面）

- **【lead 19:2x 补】** 用户目测：在 19:15 直写后（表残留 `[2,1,1,1,1,2,1,2]`）取景器**仍左半、约 50%**。按 §3.5，此时 **set_config 没再跑 → LDIV 仍是 strip=2 那一轮写的 OHW[0]=3318**（0/5/7 已回 2）→ 这条观测**不否定 strip 因果**；必须在「strip=1 + 触发一次 set_config」之后再看屏。
- `[lead]`：img_in 6004 全宽、go 6004 全宽、sir[0]=3318、strip=2；`set_config` 在 strip>1 时 OHW[0]←sir0=3318（`0xA84F3C`），strip≤1 时 OHW[0]←img_in.W=6004（`0xA85994`）→ **唯一小于 6004 的宽度源就是 3318**。
- **其它读数都给不出半幅**：IHW=6102（比 W 还大；且 IHW 不是输出宽，是输入行宽）、OVW=0（shadow；实际 OVW←entry+0x3C=1384）、OHW0 shadow=0（实际被 strip 分支覆盖）、OH4=6084（LDIV 第 4 个 out 的 shadow，strip 分支下 OHW 才有效）；`siw0=0`（strip_info_w 还没算，是另一层）。
- **⚠ 数字诚实**：3318/6004 = **55.3%**，不是恰 50%；且 `h_ofst[1]=2826` 说明第二条从 2826 开始（重叠 492=2×246）。如果 LDIV 真把 OHW[0]=3318 与 OHW[1]=3178 都按 offset 0/2826 输出，两段并起来覆盖 0..6004（**应满**）→ 现在只见左半，可能是 (i) OHW[1..] 的下游/混合没生效，或 (ii) 画面边界不是精确 50%（是 55%）—— 需行为像素测量核对。**无论哪种，修 strip→1 都会把 OHW[0] 直接拉到 6004 并走单段，是最直接的一刀。**
- 如果 strip→1、sir0≈6004 后屏仍左半 → 转 h3-after-strip1-model 的「其余字段」判据（IHW=6102 仍偏大；hmix=0；LRSB=1；`ctx+0x3D4=1` 等），或查显示源窗/输出侧（不是本报告范围）。

---

## 6. 边界 / 未决（○）

1. **`entry+0x5a/+0x5c` 实际值未读**；路 A vs 路 B 未裁（§4.1 决策）。⇒ 「两刀无效的机制」为 **◇高置信**，不是 ◆。
2. `entry+0x5e..0x64` 4 槽与各 `ctx+0x24` 未读：不能对账 `Σ ctx+0x24`；60p 下若走默认分支本应=2（det 的 w22）——但与观测矛盾，所以大概率不走默认。
3. `ctx+0x3E8`、`ctx+0x24`、`entry+0x140/+0x144` 未读；§3.4 的对账只给了「w25=2、w13=4、w3∈{2,4} 能凑出 3318/3178/2826」的可行性（○，不是证明）。
4. B2B/B2R 的「上游」究竟是哪一个槽/哪条 entry 未读（「5/7 拷 SEN」=◇）。
5. **未执行**任何写；§4 的 pdwrite 只是纸面方案，不预授权；写前必须按 `HANDOVER/PRE-CHANGE-CHECKLIST.md` 记原字节/回滚。
6. 本报告未动其它文件、未连相机/QEMU、NAND 零写；临时脚本只在 `/tmp/stripana/`（`ana_strip.py`/`classify.py`/`ctx.py`/`callgraph.py`/`names.py`/`opcalls.py`）。

---

## 7. 引用

- 真机读数（`[lead]`，19:12–19:19 两条消息）：60p eSM46 pipe 表 8 条 type/strip/几何、ctx0 字段、两刀回读、8 条直写→回弹 `[2,1,1,1,1,2,1,2]`。
- `work/round11/offline_h3_fixpath_20261218.md`（两生成者/strip 合成/0xA84EAC 分支）；`offline_h3_directread_20261218.md`（字段表/地址表）；`evf_h3_decompile.md`（u200：det/calc_strip/set_config 链）；`evf_h3_fix_offline.md`（u248）；`geom3_probe_plan.md`。
- 代码：`work/compress_pr_app.bin`（capstone 5.0.7）：0xA90F90 的 op 跳表 file 0x20F5A40；dispatcher 跳表 file 0x20D9974 / 0x20D998C；各 writer 的指令见 §2 表。
- `/tmp/stripana/`（本轮临时脚本，非交付）：`ctx.py`（33 条 #0x138 前文）、`opcalls.py`（op 常量→caller）、`names.py`/`names2.py`（handler 日志串名）。

*只写本文件；未改其它文件；未连相机、未跑 stage/pdwrite；NAND 零写。*
