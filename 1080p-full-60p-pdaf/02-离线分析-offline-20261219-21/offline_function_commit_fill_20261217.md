# round11 · commit → fill → record 表：逐函数卡片（离线静态）

> 2026-12-17｜子代理 `func-commit-fill`｜**全程只读离线**：未连相机、未跑 stage/apply、未写 NAND；只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）与 `work/round11/*`、`work/s9port/probe/v95cg/NOTES.md`。**只写本文件**。
> 地址口径：**file** = 镜像文件偏移；**VA = file + `0x1_1CA36000`**；**PA = VA + `0x3_00000000`**（写 `0x4_…`）。例：`0x37C400` → VA `0x1_1CDB2400` → PA `0x4_1CDB2400`。命令/函数地址一律写 **file**，对象地址写 `0x1_…`。
> 证据级：**◆ 证实**（逐指令/字面量直读，本轮 capstone 复核）｜**◇ 推断**（控制流 + 已有读数自洽）｜**○ 未知**（缺 live 值/未采）。
> 读入基线：`offline_record_table_20261217.md`、`offline_main1_vs_main2_20261217.md`、`offline_gate0_recording_20261217.md`（三份 12-17 新报告；本文与它们结论一致，但**若干处被本轮指令级复核收紧/更正**（含 xref 漏尾 B，见 §0-13、§6.1、§1.1））。

---

## 0. 一页纸（先看这 15 条）

1. **◆ 更正：`0x377c18` 不是函数入口**，它是事件泵 `0x376940` 内的 **`bl 0x37dcd0` 调用点**（0x377c18 的指令就是 `bl 0x37DCD0`）。唯一能到它的分支是 `0x376ffc cbz x1,#0x377c10`（`[Punit[0]+0xA0]==0` 才走 commit）；`0x377c10/0x377c14` 把 `ctx+0x38` 装进 w1（**0x37DCD0 不读 w1**，到 0x37dcd8 就被重载 → 死参）。
2. **◆ 事件泵 `0x376940` 的调用链**：消息队列 `u32[0x1_1E7F0EC4]`（`0x12F780` 收；msgid@buf+8、payload@buf+0x10）→ `0x4EC4B0` 主消息循环（函数指针表 `0x76BBD8`）→ msgid∈{0,1,2,3} 或 ==4 → `0x93C350` → `0x4A6D90`（5 槽调度器，**id=2 槽每次必跑**）→ `0x4A6EA0`（thunk）→ `0x939F40` → **`0x93A000 bl 0x376940`**（唯一 BL caller）。**不是定时器、不是 VSYNC**；由 AF 消息驱动。
3. **◆ 「snapshot key」有两个、别混**：
   - **commit 去重 key（本文的 snapshot key）** = **`P+0xAC`**（u32，AC / 快照代际号）。它在 `0x37DC50` 里由 **`PD_CTX+8`** 拷入（`0x37DCA0`）；去重对象是全局 **`*0x1_0FA3B424`**（`0x37DCE0` 读、`0x37DD78` 写）。
   - **环槽查找 key（帧键）** = **`P+0x6C`**，由 `0x37D5C0` 从 **`cam+0xCC0`** 写入（`0x37D7F4`）。commit 用它回扫 16 槽（`[slot+4]==P+0x6C`）。**去重只看 AC、不看这个 key**（这正是 H5「key 漂移」的结构原因）。
   - 环境：`Punit=0x1_15C21A70`（`[0]`=当前 P，`[8]`=pending；`0x376FD0/D4` 在每次 `0x376940` 开头 `Punit[0]=Punit[8]`）；`P=arg0=Punit[0]`（mini4/mini5 实测可指向 `arr2` 槽 `0x1_0FDFBE30+i*0x3498`；旧文档的固定 `P_cur=0x1_0FDF8998` 是 **`0x37DA40`** 建的、同样 0x3498 的 P 对象——**不是 0x37D5C0**；两条 build 支路字段布局相同，本文公式对两者都成立）。
4. **◆ `0x37DCD0`（commit）做的事**（**可达 caller 有 2 处**：主事件泵 `0x377C18` 的 BL；回调 B 快照后的 `0x38A65C` 尾调用（`0x38A620` 内）。**另有孤立尾块 `0x10039D0`** 也 `b 0x37DCD0`，但全镜像**无任何分支/指针指向它**（疑死代码）。旧文「唯一 caller 0x377C18」是只扫 BL 的漏项 → 详见 §1.1/§2.2）：
   - `P==0` → ret；`P+0xAC == *0x1_0FA3B424` → ret（**dedup**，0x37DCE0–E8）。
   - 否则按 `P+0x6C` 从 `head=byte[0x1_15C8898C]` 往回扫 16 槽（环基 `0x1_0FD61E18`，stride `0x96B8`，`0x37DD04–0x37DD5C`）；**找不到 → 直接 ret（不写任何东西，也不写 dedup）**。
   - 找到 → `*0x1_0FA3B424=P+0xAC`；`R+0x6168..616B ← P+0x191C+5..8`（**block1 ROI**：col0,row0,W,H）；`R+0x61CC ← u32[ctx+0x38]`（commit 时镜位=score 锚点）；**`bl 0x37C400` fill**；`memcpy(R+0x61D0 ← P, 0x3498)`（P_obj 快照）；`[R+4]=P+0x6C`；`memset(R+0x9668, 0, 0x4C)`（rowOff 缓存清 19×4B）；**`byte[R]=1`**（槽 valid）。返回 void。
5. **◆ `0x37C400`（fill；唯一 caller `0x37DDC0`）先 reset 全表**：`R+0xC` 起连续 **2×0x30B0 = 2×779×16B**（face0+face1，`0x37C440–0x37C470`），每 16B 写 `+4/+8=0xFF800000`、`+0xC/+0xE=0x00FF`；**不碰 record 的 `+0/+1/+2`（col/row/idx，由 0x37D310 写）**。**fill 没有 arg10**，用它自己的 face 循环 `w28=0,1` 把两个 block 都 reset、都算。
6. **◆ fill 的循环边界不是全表、不是 arg10，而是 commit 拷进来的 block1 ROI**：`row ∈ [R+0x6169, +0x6169+R+0x616B)`，`col ∈ [R+0x6168, +0x6168+R+0x616A)`（4 个 u8 = col0,row0,W,H，来自 `P+0x191C+5..8`）。**idx 用整幅行跨距 `41`：`idx=row*41+col`**（不是紧凑 W 打包；ROI 外格永不写）。**不对称**：ROI 只有 block1 一份，两个 face 共用。
7. **◆ 每格逻辑**：`s16 = ldrsh [P+0xC0 + 2*(face*0xC36 + row*41 + col)]`（face0 = block0+0x10=`P+0xC0`=`R+0x6290`；face1 = block1+0x10=`P+0x192C`=`P+0xC0+0x186C`=`R+0x7AFC`）。**`s16==0x7FFF` → 跳过**（`0x37CA04–0C`；只把 G 全局表的该格写 `0x80000000`，record 留 `0x00FF`）。**`s16≠0x7FFF`** → 写 base 与 score（下面 8/9）。
8. **◆ base**：`base = T[row] + ((K*s16 + 0x8000) >> 16)`，i32 饱和（`0x37C97C–0x37C9A8`）；写 `record+8` 与 `record+4`（同值），同时写 **全局 base 表 `G=0x1_15C87120` 的 `G[face*0x30B+idx]`**。`K=R+0x61B8`（`0x37C520` 算：`q=(P_A8*P_6a + P_68/2)/P_68`，`K=((q<<16)+5)/10`）。`T[19]` 在 `R+0x616C`，由 `P+0xC+4*row` 的行码与三锚 `P+0x7C/0x80/0x84` 插值（`0x37C4E4–0x37C51C`，只算 ROI 行）。
9. **◆ score**（`0x37C9B8–0x37C9E8`；向量路径同式用 `sqdmulh`）：`score = clamp( ((base − [R+0x61CC] + 31*w0) * scale) >> 31, 0, 60 )`，其中 `w0=(u16[W+0x5C20]*q)>>5`、`scale=(0x80000000+(w0>>1))/w0`（Q31，≈2^31/w0）、`w24=31*w0`；`w0==0` 时 `scale=0x7FFFFFFF`、`w24=0`。等价地 **score≈clamp(31 + (base−anchor)/w0, 0, 60)**：anchor 是 commit 时 `ctx+0x38`（镜位）。**写过必 0..0x3C**；`>0x3C` 只可能是未 fill 的 `0x00FF`。score 写 `record+0xC` 与 `record+0xE` 两份。
10. **◆ 写者只有两处**：`0x37D310`（init；全 16 槽）与 `0x37C400`（fill）。**没有 per-Y1 / re-arm 的 record 清零**。`0x37D310` 唯一 caller `0x357B80`（在 `0x357A10` AF 上下文初始化内）；`0x357A10` 唯一 caller `0x4ACDC8`（一个大初始化/重初始化序列中，不是帧循环）。
11. **◆ `R=[S+0xC0]` 是"每次查询重算"的派生指针，不是常驻 slot 变量**：`S+0xC0` 只因 **`0x389544`**（`0x389390` 内，`0x38953C bl 0x37DE40` 之后）与 **`0x38A068`**（`0x38A020` 内，`0x38A064 bl 0x37DE40` 之后）被写；两次都传 `Punit[0]`。`0x37DE40` 按 `[P+0x6C]` 回扫 16 槽，**只有 `[slot+4]==key && byte0!=0` 才返回槽指针**，否则 0（`0x37DEA8–B0 csel ... ne` 是「byte0!=0→槽，byte0==0→0」）。`slot=(R−0x1_0FD61E18)/0x96B8`，槽 0..15；`S+0xC0` 也可能为 0（未命中/未 commit）。**谁写 ring 的 byte0/head**：`0x37D5C0` 的 push（arr2 支路，`0x37D91C–0x37D934`，`byte0=0,+4=key`，`head=(head+1)&15`）与 **`0x37DA40`** 的 push（固定 P 支路，`0x37DB94–0x37DBD4`），以及 `0x37DCD0` 的 `byte0=1`。`0x37D310` 把 16 槽全置 `byte0=0,key=-1`。
12. **◆ 「valid=13 / 0」**：fill 的有效格数 = **`#{ face∈{0,1}, row∈ROI行, col∈ROI列 : s16(face,row,col)≠0x7FFF }`**。sample 侧 `0x3806EC ldrh w2,[x1,#0x14]; cmp #0x3c; b.hi skip_score` 读的是 `record+0xC`；fill 写过恒 ≤0x3C ⇒ **valid = score≤0x3C 的格数**（#1：13/Y1；#2：0；`skip_u32=0`，u32 门根本没走到）。#1 的 13 与 preview `nb7c=26` 的 `26÷2=13` 只是**量级巧合**（○）。回 stage B 的链：`s16=0x7FFF` 是 stage B `0x37A7EC` 的 invalid 写点；判据 `inv=(w14==0∧R>2)∨(w11==0)∨(w11==1∧R≠0)∨(w3==0)`（`invalid_s16_deep.md` §2.1）；`w11`=4-phase 中 plane0≠0x7FFF 的个数。60p 正常态 `w11==0` 占绝对多数 ⇒ s16 几乎全 0x7FFF ⇒ fill 后 record 全 0x00FF。
13. **◇ 重要收紧（与两份旧新报告的措辞不同）**：旧文用「#1 的 13 在 420 拍里恒定 ⇒ **8 s 内没有发生 fill，表冻结**」；**这个「没有 fill」不成立/未证**。mini4/mini5 的 60p 10 s 录制里 **`0x37DC50` snaphot 403–536 次（≈40–54/s），`0x37DCD0` pass=snap（403/403）**（`h5_fix_design.md` §1.2/§1.3、`h5` 行 104/127），而快照/commit 链**不读 rate/eSM/SDM**（h5 §3）⇒ 60p 录制期 fill 很可能仍以 **~40/s** 在跑。若如此，#1 的「恒 13」只能说明**每次 fill 的结果相同（s16 表没变，仍是 preview 留下的 13 个有效格）**，不能说明「没有 fill」。**改的是 s16 内容（或槽），不是"有没有 fill"**。**判别：在 `0x37C400` 入口加 fill 计数**（见 §7）。
14. **◇ 频率**：`0x37DCD0` **总调用** = 2132/10 s≈**213/s**（mini5 60p；`a0nz=0,pzero=0` 实测）——**两路 caller 之和（事件泵 `0x377C18` + callback B `0x38A65C`）**；`0x376940` 入口率 ≤ 该值（若 `0x38A620` 路径常跑则更小，○）。**真正 fill（新 AC）**≈ snapshot 率（60p **40–54/s**；30p **140/s**（mini4/5））；`0x389390`（e390）在 #1 录窗 = 480/8 s = **60/s（=60 fps 帧计数）**。**eSM46 请求占比 7.6–10% 与 commit/fill 频率无关**：snapshot 由 **PD 结果/回调（`0x3796F4/0x37976C`←`0x3465C0` 注册的 completion，`0x93A278` 每次事件后调用 `0x3465C0`）** 驱动，不看 eSM。eSM46 占比只决定 **PBLM 门有没有产出（s16 内容）**，不决定 fill 次数。
15. **下一枪判据一句话**：加 `0x37C400` 入口计数 + `0x37DCD0` 三分支计数（dedup/pass/nofind）+ 每窗读一次 `S+0xC0`、`R+0x14+16·idx` 的 `n_le3c`（score 直方图）与 `P+0xAC` vs `*0x1_0FA3B424`。**fill=0** ⇒ 表冻结/无新 AC（旧读法）；**fill>0 且 n_le3c 恒 13** ⇒ 反复 fill 同结果（S1，s16 未变）；**fill>0 且 n_le3c→0** ⇒ 新 fill 用全 invalid s16 覆写（原 S1）；**R 变** ⇒ S2 换槽；**fill=0 但 n_le3c→0** ⇒ S3/未知写者。详见 §7。

---

## 1. 地址与对象速查

### 1.1 本文涉及函数（file / VA / PA）

| file | VA | PA | 名字（本文） | caller（BL / 尾 B） |
|---:|---:|---:|---|---|
| `0x376940` | `0x1_1CDAC940` | `0x4_1CDAC940` | 事件泵（AF 主函数） | `0x93A000`（在 `0x939F40`） |
| `0x377C18` | `0x1_1CDADC18` | `0x4_1CDADC18` | **调用点** `bl 0x37DCD0`（非入口） | 由 `0x376FFC cbz` 落入 `0x377C10` |
| `0x37D5C0` | `0x1_1CDB35C0` | `0x4_1CDB35C0` | 建 **arr2[cur]** P / push（`build`） | `0x376FE4` |
| `0x37DA40` | `0x1_1CDB3A40` | `0x4_1CDB3A40` | 建**固定 `P_cur`**（0x1_0FDF8998）P / push | `0x38A590` |
| `0x38A620` | `0x1_1CDC0620` | `0x4_1CDC0620` | callback B 后的 promote+commit 小函数 | `0x379790` |
| `0x37DCD0` | `0x1_1CDB3CD0` | `0x4_1CDB3CD0` | **commit** | BL `0x377C18`；**尾 B `0x38A65C`**（`0x38A620` 内）；孤立尾 B `0x10039D0`（无入边，疑死） |
| `0x37C400` | `0x1_1CDB2400` | `0x4_1CDB2400` | **fill** | `0x37DDC0` |
| `0x37D310` | `0x1_1CDB3310` | `0x4_1CDB3310` | **record init（16 槽）** | `0x357B80`（在 `0x357A10`，其 caller `0x4ACDC8`） |
| `0x37DC50` | `0x1_1CDB3C50` | `0x4_1CDB3C50` | snapshot（PD_CTX → P） | `0x3796F4`、`0x37976C` |
| `0x37DE40` | `0x1_1CDB3E40` | `0x4_1CDB3E40` | 查环（key→valid 槽） | `0x38953C`、`0x38A064` |
| `0x37DED0` | `0x1_1CDB3ED0` | `0x4_1CDB3ED0` | 第二个查环（同构，按 key 扫描；`0x381A84/0x381C6C`） | — |
| `0x37D9E0` | `0x1_1CDB39E0` | `0x4_1CDB39E0` | prep（取 arr2[cur]、注册回调） | `0x3465D4` |
| `0x37DF60` | `0x1_1CDB3F60` | `0x4_1CDB3F60` | 候选 base→target（S74） | `0x381160` |
| `0x37DCB0` | `0x1_1CDB3CB0` | `0x4_1CDB3CB0` | 读 `ctx+0x38`（镜位）的小函数 | （`0x3894DC` 等） |
| `0x3465C0` | `0x1_1CD7C5C0` | `0x4_1CD7C5C0` | 事件后处理：prep + 注册 snapshot 回调 | `0x93A278`（在 `0x939F40`） |
| `0x389390` | `0x1_1CDBF390` | `0x4_1CDBF390` | AF 结果/命令主路（e390） | `0x33C444`、`0x3797DC`、`0x38DD88` |
| `0x38A020` | `0x1_1CDC0020` | `0x4_1CDC0020` | state5 结果路 | `0x32B088`、`0x32C894`、`0x32D604`、`0x34BE7C`、`0x3797A8` |
| `0x939F40` | `0x1_1D36FF40` | `0x4_1D36FF40` | 每事件处理函数 | `0x4A6EA0` |
| `0x4A6EA0` | `0x1_1CEDCEA0` | `0x4_1CEDCEA0` | thunk `bl 0x939F40` | （调度器 id=2 槽 handler） |
| `0x4A6D90` | `0x1_1CEDCD90` | `0x4_1CEDCD90` | 5 槽调度器 | `0x93CBEC`（在 `0x93C350`） |
| `0x93C350` | `0x1_1D372350` | `0x4_1D372350` | 事件入口 | `0x4EC6FC`、`0x4ECCDC`（在 `0x4EC4B0`） |
| `0x4EC4B0` | `0x1_1CF224B0` | `0x4_1CF224B0` | 主消息循环 | 函数指针表 `0x76BBD8` |
| `0x357A10` | `0x1_1CD8DA10` | `0x4_1CD8DA10` | AF 上下文初始化 | `0x4ACDC8` |
| `0x4ACDC8` | `0x1_1CEE2DC8` | `0x4_1CEE2DC8` | 大初始化/重初始化序列中的 call | — |

**分支型 xref 全扫**（本轮：全镜像 4B 对齐扫 **B / BL / B.cond / CBZ / CBNZ / TBZ / TBNZ** 全部类型）结论：
- **BL 型**：`0x37DCD0←{0x377C18}`；`0x37C400←{0x37DDC0}`；`0x37D310←{0x357B80}`；`0x37D5C0←{0x376FE4}`；`0x37DA40←{0x38A590}`；`0x37DC50←{0x3796F4,0x37976C}`；`0x37DE40←{0x38953C,0x38A064}`；`0x37DED0←{0x381A84,0x381C6C}`；`0x37DF60←{0x381160}`；`0x37D9E0←{0x3465D4}`；`0x376940←{0x93A000}`；`0x939F40←{0x4A6EA0}`；`0x93C350←{0x4EC6FC,0x4ECCDC}`；`0x4A6D90←{0x93CBEC}`；`0x3465C0←{0x93A278}`；`0x357A10←{0x4ACDC8}`；`0x38A620←{0x379790}`；`0x38A020←{0x32B088,0x32C894,0x32D604,0x34BE7C,0x3797A8}`；`0x389390←{0x33C444,0x3797DC,0x38DD88}`。
- **尾 `B` 型（只扫 BL 会漏！）**：**`0x37DCD0` 另有 `0x38A65C`（在 `0x38A620` 内）、`0x10039D0`（孤立，见下）**；其它目标函数无 B / 条件分支型 caller（B.cond/CBZ/TBZ 命中 0）。
- **`0x10039D0`**：位于 `0x10038E0` 函数体内（该函数指针在 `0x1004750` 表；同表下一项 `0x1004770`=0x10039E0）。全镜像**无任何 B/BL/B.cond/CBZ/TBZ 指向它，也无函数指针 / 32-bit 字面量引用** ⇒ 判为**孤立/死尾块（○ 未找到可达路径）**，不能当第 3 条正常 commit 路径。
- **数据/指针表引用**：`0x4EC4B0` 在 `0x76BBD8` 有一处函数指针项、`0x10038E0` 在 `0x1004750` 有一处；上表其余函数**没有**函数指针引用（qword 扫描）。
- 首轮用错位 imm 解码曾把 `0x376150` / `0x359EE0` 误报成 `0x37DC50` / `0x357A10` 的 B.cond caller；**重扫为 0**，已排除。

### 1.2 对象 / 全局

| 符号 | VA | 说明 |
|---|---:|---|
| `S`（AF status） | `0x1_15C893D8` | `S+0xC0=0x1_15C89498` = `R` 指针；`S+0x70=out+8`、`S+0x74=out+0xC` 等（下游） |
| `ctx` | `0x1_15C0C1E0` | commit 时 `ctx+0x38`（u32 镜位）→ `R+0x61CC` 锚点；其字段 `ctx+0x560` 命令码 |
| `cam` | `0x1_172BC3E0` | `cam+0xCC0`=key（→`P+0x6C`）、`cam+0xCC4`=idx、`cam+0xCDC/CDD`=build/push 门 |
| `W`（AF 参数） | `0x1_0F870000` | `W+0x5C20`（score 归一化）、`W+0x5CA8`（fill 权重 w4 来源） |
| `Punit` | `0x1_15C21A70` | `[0]`=当前 P、`[8]`=pending P；`0x376FD0/D4` 做 promote |
| `arr2` | `0x1_0FDFBE30` | 8×`0x3498` P 对象；`arr2[cur]` 是 snapshot 的 dst 之一 |
| `P_cur`（固定 P 缓冲） | `0x1_0FDF8998` | 旧文档别名；`0x37D310` 会 memset 它（`+0x6C=-1`）；**`0x37DA40`**（caller `0x38A590`）建它，并由 `0x37DB8C` 取它的 `+0x6C` 做 push（`0x37DB94`） |
| `R`（环槽） | `[S+0xC0]` | `0x1_0FD61E18 + slot*0x96B8`（16 槽）；`P_obj=R+0x61D0` 是 P 的整块快照（0x3498） |
| ring base | `0x1_0FD61E18` | stride `0x96B8` |
| `head` | `0x1_15C8898C`（u8） | push 后 `(head+1)&15`；查环从它回扫 16 槽 |
| `cur` / `next` | `0x1_15C8898D` / `0x1_15C8898E` | arr2 轮转（`0x37D5C0`） |
| `dedup` | `0x1_0FA3B424`（u32） | 上次成功 commit 的 `P+0xAC`；只 commit 读写（2 处引用：`0x37DE18` 字面量） |
| `G`（base 镜像表） | `0x1_15C87120` | `G[face*0x30B+idx]`（u32×1558）＝fill 写的 base（与 record+4/+8 同值）；`G+0x1860/0x1864/0x1868` 为关联计数/标志（fill 内用，读者未闭合 ○） |
| `Q`（recval 镜像） | `0x1_15C88978` | u32×2：fill 每次把 block0/block1 的 recval0 写到 `+0/+4`（`0x37CA58`；alt 路径读它，`0x37CAA8`） |
| `PD_CTX[slot]` | `0x1_15C22500+slot*0xE2B8` | `+8`=AC（→`P+0xAC`）；`+0xAEAC`=block0；`+0xC718`=block1；`+0xDF86`=cover；`+0xDF84`=A8 |
| `state` | `0x1_15C88FE8` | 状态机（非本链写者） |

### 1.3 候选 record 地址公式（◆）

```
R  = [S+0xC0] = 0x1_0FD61E18 + slot*0x96B8,  slot∈0..15
record(face, idx) = R + 8 + 16*(0x30B*face + idx)       face∈{0,1}, idx=row*41+col∈0..778
  +0 col(u8)  +1 row(u8)  +2 idx(u16)  +4 base(s32)  +8 base副本(s32)  +0xC score(u16) +0xE score副本(u16)
record+0xC 即  [R + 0x14 + 16*(0x30B*face + idx)]  ← 0x3806EC 读的 score
record+4   即  [R + 0x0C + 16*(0x30B*face + idx)]  ← 0x381150/0x37DF60 的 base
```

- 未 fill = `record+4/8=0xFF800000`、`record+0xC/0xE=0x00FF`。
- **score 永不出现 0x7FFF**（0x7FFF 只属 s16 表）；见过 0x7FFF ⇒ 读到了 s16 表，地址错。
- 记录表两套：本表是**候选 record**（16B、常驻 R）；`0x381160` 写的是另一套 **out record**（栈上 `[sp+0xa8]` 起 4×0x1C，`+0xC` 是 target/`S+74`），**别混**（见 `offline_record_table_20261217.md` §1）。

---

## 2. 逐函数卡片

### 2.1 `0x376940`（事件泵）+ `0x377C18`（commit 调用点）

**地址**：file `0x376940` → VA `0x1_1CDAC940` → PA `0x4_1CDAC940`（函数很大，`0x376940..0x379xxx`，含 7 个 `0x33AC40` 调用点）。
**调用者（xref 全）**：唯一 BL `0x93A000`（在 `0x939F40`）。调用链：`0x4EC4B0`←表 `0x76BBD8` → `0x12F780`（收 `u32[0x1_1E7F0EC4]` 队列；msgid buf+8、payload buf+0x10）→ msgid≤3 或 ==4 → `0x93C350`（`0x4EC6FC`/`0x4ECCDC`）→ `0x4A6D90`（5 槽调度器；id=2 槽 tick=0/div=1，**每次必调** `0x4A6EA0`）→ `0x4A6EA0`（`bl 0x939F40`）→ `0x939FBC…` 每帧前处理 → `0x937050` → **`0x93A000 bl 0x376940`** → `0x937540`（TBL 推进）。
**事件来源对象/队列**：`u32[0x1_1E7F0EC4]`；msgid∈{0,1,2,3} 或 4；**不是定时器、不是 VSYNC**；msgid 0/1/2/3/4 的发送者未唯一闭合（○，`d38_command_chain.md` §3.2）。
**输入**：无显式参数（寄存器由调用前上下文决定；函数内自取 `x19→ctx`（`[0x379258]`=ctx）、`x20/x22→cam`（`[0x379268]`）、`Punit`（`[0x379370]`）、`W` 等字面量）。
**频率**：
- **入口**：每个 AF 消息一次。mini5 clean 60p 10 s：`0x37DCD0` 入口 `call_n=2132`（且 `pzero=0,a0nz=0`）⇒ **≈213/s**（作为 0x376940 入口率的实测代理）。
- 内层 `0x3773D4 bl 0x364350` 循环：旧文 20 s≈500/s（`af_flow_full.md`）——这是**循环轮数**，不是入口数，别混。
- 不是帧锁：60p 60 fps 下 213/s ≈3.5 次/帧。
**关键走向（到 0x377c18 的完整条件）**：
| 地址 | 指令 | 条件/动作 |
|---|---|---|
| `0x3769AC`/`0x3769B0` | `ldrb w24,[cam+0xB92]; cmp #1` | `==1` 走活跃支 `0x376B9C`（主路径；否则 `0x3769B8…0x376AA0` 复位支、不调 0x33AC40，`6f0_cause_or_effect.md`） |
| `0x376F80–0x376F90` | `ldrb [cam+0x2F32]; cmp #1; b.eq 0x3776F4` | `cam+0x2F32==1` → 另一条大支路 `0x3776F4`（**本支路不到 0x377C18**：全函数只有 `0x376FFC` 一个分支目标 `0x377C10`）；实测主路径（mini4/5 的 call_n>0） |
| `0x376FC4` | `bl 0x1A4C` | （资源/日志 acquire） |
| `0x376FCC–0x376FD4` | `ldr x2,[Punit]; ldr x1,[x2,#8]; str x1,[x2]` | **`Punit[0]=Punit[8]`**（promote pending P） |
| `0x376FE4` | `bl 0x37D5C0` | **build/push P**（唯一 caller；写 `P+0x6C=cam+0xCC0`（`0x37D7F4`）等；按 `cam+0xCDD` push 环槽 / `cam+0xCDC` 轮转 arr2） |
| `0x376FF0` | `ldr x0,[Punit]` | **`x0 = P = Punit[0]`**（commit 的 arg0） |
| `0x376FF8` | `ldr x1,[x0,#0xA0]` | **`x1 = P+0xA0`（commit enable；arr2 恒 0）** |
| `0x376FFC` | `cbz x1,#0x377C10` | **`[P+0xA0]==0` → commit 支**；`!=0` → 落到 `0x377000` 不 commit |
| `0x377C10` | `ldr x1,[x19,#0x258]` | x19 仍是 0x379000 页；`[x19+0x258]`=ctx → x1=ctx |
| `0x377C14` | `ldr w1,[x1,#0x38]` | **w1 = u32[ctx+0x38]（commit 时的镜位）**；**0x37DCD0 不读这个 x1**（在 0x37DCD8 被 `ldr x1,[x7,#0xe18]` 覆盖）→ 死参 |
| `0x377C18` | **`bl 0x37DCD0`** | **commit(P, ctx+0x38)** — 本任务点名的地址 |
| `0x377C1C` | `b 0x377000` | 回来继续本事件主流程（`bl 0x3537E0` … 7×`0x33AC40` 等） |

**0x376940 其它读/写**（与本链有关）：入口 `0x376984 strb wzr,[ctx+0x560]`（清命令码）；`0x376AA0 str d0,[ctx+0x6F0]`（写 6F0）；`0x377B68 bl 0x33AC40`；还有 `0x377C18` 之后 `0x377000` 的 body（`0x3537E0` 等）。**本链只读 Punit/cam/ctx/P/W，不写 record 表**。
**返回值**：void（`ret` 0x376B58 等，无有意义的 w0）。
**角色**：AF 主事件泵；`0x377C18` 是 **commit 的主入口**（另一条是 callback B 的 `0x38A65C`，见 §2.2）。
**证据**：capstone 逐条（本轮）；`d38_command_chain.md` §3、`h5_fix_design.md` §1.1、`offline_record_table_20261217.md` §3.2。

> **对题面「0x377c18（事件泵入口）」的更正**：它不是入口，只是事件泵里的一处 `bl 0x37DCD0`。如果要给这个"入口"起名：叫 **commit 调用点 / 新快照 commit 门** 更准确。

---

### 2.2 `0x37DCD0` — commit

**地址**：file `0x37DCD0` → VA `0x1_1CDB3CD0` → PA `0x4_1CDB3CD0`；函数体 `0x37DCD0–0x37DE14`，字面量池 `0x37DE18–0x37DE38`。
**调用者（xref 全，含尾 B 扫描）**：
- **`0x377C18`（BL）** — 事件泵 `0x376940` 内，主路径。`x1=ctx+0x38`（死参）。
- **`0x38A65C`（尾 `B`）** — 在 **`0x38A620`** 内：`bl 0x1a4c` → **`Punit[0]=Punit[8]`**（0x38A634–38）→ `bl 0xc9c` → `x0=Punit[0]`、`w1=u32[cam+0xB94]`（0x38A650）→ `0x38A65C b 0x37DCD0`。**`0x38A620` 唯一 caller = `0x379790`**（在 callback B `0x379730` 里：`0x37976C bl 0x37DC50` snapshot → `0x379788 Punit[8]=dst` → `0x379790 bl 0x38A620`）⇒ **callback B 快照后立刻 promote+commit** 的第二条 commit 路。`x1=cam+0xB94`（同样被 0x37DCD0 忽略）。**`0x38A620` 的调用次数未采 ○**。
- **`0x10039D0`（尾 `B`，孤立）** — 无入边/无指针引用，疑死代码（§1.1）。
**被调**（逐条）：
- `0x37DDC0 bl 0x37C400`（fill，x0=P, x1=R）
- `0x37DDD8 bl 0x10A4`（memcpy `R+0x61D0 ← P`, 0x3498）
- `0x37DDF0 bl 0x25C`（memset `R+0x9668`, 0, 0x4C）
- 无其它 BL。
**输入寄存器**：`x0 = P`（=Punit[0]；0x37DCD0 一进门 `cbz x0 → ret`）。`x1`（0x377C14 装的 `ctx+0x38`）**未被读**（到 0x37DCD8 被覆盖）→ 死参。
**字面量**：`0x37DE18`→`0x1_0FA3B424`（dedup u32）；`0x37DE20`→`0x1_15C8898C`（head u8）；`0x37DE28`→`0x1_0FD61E18`（ring base）；`0x37DE30`→`0x1_15C0C1E0`（ctx）。
**逐段流程（◆；括号内为 file 地址）**：

| 段 | 指令（地址） | 语义 |
|---|---|---|
| 早退 0 | `0x37DCD0 cbz x0,0x37DE14` | `P==0` → 返回（void） |
| dedup | `0x37DCD8 ldr x1,[x7,#0xe18]`；`0x37DCDC ldr w6,[x0,#0xac]`；`0x37DCE0 ldr w1,[x1]`；`0x37DCE4 cmp w6,w1`；`0x37DCE8 b.eq 0x37DE14` | **`P+0xAC == *0x1_0FA3B424` → 直接返回**（不 fill、不写 dedup、不写槽）。**这就是「新 snapshot key commit」的唯一条件** |
| 扫环 | `0x37DD04 ldrb w2,[x1]`（head）；`0x37DD08 sub w1,w2,#0x10`；`0x37DD0C mov w3,w2`；`0x37DD1C ldr w5,[x0,#0x6c]`（key）；`0x37DD20 b.gt 0x37DD4C`；`0x37DD4C..0x37DD50 x20=base+w2*0x96B8`；`0x37DD54 ldr w4,[x20,#4]`；`0x37DD58 cmp w5,w4`；`0x37DD5C b.ne 0x37DD34`；`0x37DD34 sub w3,w3,#1`…`0x37DD3C b.eq 0x37DD24`（未找到） | 从 head 起**往回**扫 16 槽（w2,w2−1,…,w2−15 mod 16），比 **`[slot+4] == P+0x6C`**；**不检查 byte0**（同 key 旧槽也会被当首匹配）。**未找到 → 0x37DD24→0x37DD30 ret（无任何写入）** |
| 找到后 1 | `0x37DD60 smull x19,w2,x19`（x19=slot*0x96B8）；`0x37DD6C mov x21,x0`（P）；`0x37DD70 ldr x0,[x7,#0xe18]`；`0x37DD78 str w6,[x0]` | **`*0x1_0FA3B424 = P+0xAC`**（写 dedup；只有这里写） |
| 找到后 2 | `0x37DD80 add x0,x21,#0x191c`；`0x37DD84/8C/94/9C ldrb [x0,#5/#6/#7/#8]`；`0x37DD88/90/98/A0 strb …, [x23,#0x168/#0x169/#0x16A/#0x16B]`（x23=R+0x6000） | **`R+0x6168..0x616B ← P+0x191C+5..8`**（=**block1 ROI**：col0,row0,W,H；填充 ROI 来源） |
| 找到后 3 | `0x37DDA4 add x0,x20,#4,lsl#12`；`0x37DDAC ldr x1,[0x37de30]`；`0x37DDB0 ldr w1,[x1,#0x38]`；`0x37DDB4 str w1,[x0,#0x21cc]` | **`R+0x61CC ← u32[ctx+0x38]`**（commit 时镜位 = score 锚点） |
| 找到后 4 | `0x37DDB8 add x1,x22,x19`（R）；`0x37DDBC mov x0,x21`；**`0x37DDC0 bl 0x37C400`** | **fill(P, R)** |
| 找到后 5 | `0x37DDC4 x2=0x3498; 0x37DDC8 x1=P; 0x37DDD4 add x0,x23,#0x1d0`（=R+0x61D0）；`0x37DDD8 bl 0x10A4` | **`memcpy(R+0x61D0 ← P, 0x3498)`**（`P_obj` 整块） |
| 找到后 6 | `0x37DDCC ldr w0,[x21,#0x6c]`；`0x37DDD0 str w0,[x20,#4]` | **`[R+4]=P+0x6C`**（槽 key ← 帧键） |
| 找到后 7 | `0x37DDDC–0x37DDF0` | **`memset(R+0x9668, 0, 0x4C)`**（rowOff 缓存 19×4B 清 0） |
| 找到后 8 | `0x37DDF4 mov w0,#1`；`0x37DDF8 strb w0,[x20]` | **`byte[R]=1`**（槽 valid / 已 commit） |
| 返回 | `0x37DDFC–0x37DE10` / `0x37DE14` | 恢复 x19/x20/x21/x22/x23；void ret |

**返回**：无（w0 未定义；早退/正常都 ret）。
**写**：`*0x1_0FA3B424`（u32）、`R+0x6168..0x616B`、`R+0x61CC`、`R+0x61D0..+0x9667`（0x3498）、`R+4`、`R+0x9668..+0x96B3`、`R+0`、**以及 fill 的全部写**（`R+0xC..+0x616C`、`R+0x61B8/61BC/61C4/61C8`、`G…`）。
**读**：`P+0xAC`、`P+0x6C`、`P+0x191C+5..8`、`P` 整块（fill 读 `P+0xC/0x68/0x6A/0x7C/0x80/0x84/0x8A/0x93/0x94/0xA8/0xB0/0x191C` 等）；`ctx+0x38`；`0x1_15C8898C`；`0x1_0FD61E18`；`*0x1_0FA3B424`。
**关键分支**：`0x37DCD0`(P==0)、`0x37DCE8`(AC==dedup)、`0x37DD20/3C/5C`(找槽/未找到)、`0x37DD60`(找到)。
**角色**：唯一把「新快照（新 AC）」落成 record 表 + 槽 P_obj 的 commit；**fill 唯一 caller**。
**已证/推断/未知**：逻辑/地址 ◆；"新 AC 由 snapshot 更新" ◇（`0x37DC50` 写 `P+0xAC←PD_CTX+8`，callers `0x3796F4/0x37976C`）；**每次 commit 是否真的找到槽**（pass 数）○（mini4/5 `pass=snap` 支持 100% 找到）。

---

### 2.3 `0x37C400` — fill

**地址**：file `0x37C400` → VA `0x1_1CDB2400` → PA `0x4_1CDB2400`；函数体 `0x37C400–0x37CAA0`（+辅助分支到 0x37D2D0），字面量池 `0x37D2D0–0x37D308`。
**调用者（xref 全）**：唯一 **`0x37DDC0`**（commit 内）。
**输入寄存器**：`x0 = P`（head 存 `x22`；`0x37C414`）；`x1 = R`（`x21`；`0x37C418`）。**无 arg10**。
**主要被调**：`0x98B460`（**空桩：`ret`**，0x37C6F0 等）、`0x38AA60`（0x37C5A8，→`[0x38AA70]+0x12`，给 x26）、`0x3841F0`（0x37CE64/0x37CFB0，判 u32−1<6）、`0x98B440`（空桩）、`0x37BF50`（0x37D0E8/0x37D168）、`0x4CE910`（0x37D1A0）。
**字面量**：`0x37D2D0`→`W=0x1_0F870000`；`0x37D2D8`→`0x1_15C8898C`（head）；`0x37D2E0`→`0x1_0FD61E18`（ring）；`0x37D2E8`→`0x1_0FDF92E0`；`0x37D2F0`→**`G=0x1_15C87120`**；`0x37D2F8`→`0x1_1DF36BE8`；`0x37D300`→`0x1_15C88978`。

#### 2.3.1 段 0：全表 reset（`0x37C41C–0x37C470`）◆

```
0x37C41C  mov w1,#0x00FF00FF          ; 两个 u16 = 0x00FF
0x37C420  add x0,x21,#0xC             ; 起点 R+0xC
0x37C424  mov x9,#0x30BC
0x37C428  add x3,x21,x9               ; 终点 face0: R+0x30BC
0x37C42C  mov w2,#-0x800000           ; 0xFF800000
0x37C440  stp w2,w2,[x0]              ; record+4, record+8 = 0xFF800000
0x37C444  str w1,[x0,#8]              ; record+0xC, record+0xE = 0x00FF (LE: FF 00 FF 00)
0x37C448  add x0,x0,#0x10
0x37C44C  cmp x0,x3
0x37C450  b.ne 0x37C440
0x37C454  mov x8,#0x616C
0x37C458  add x3,x21,x8               ; 终点 face1: R+0x616C
0x37C460  stp w2,w2,[x0] ; 0x37C464 str w1,[x0,#8] ; 0x37C468 add x0,#0x10 ; 0x37C46C cmp ; 0x37C470 b.ne 0x37C460
```
- **总计 2×0x30B0 = 2×779×16B = 1558 条**：`R+0xC .. R+0x30BC`（face0，779 条）+ `R+0x30BC .. R+0x616C`（face1，779 条）。
- **只写 record 的 +4/+8/+0xC/+0xE**；**不写 +0/+1/+2**（col/row/idx；由 `0x37D310` 一次性写）、不写 +3、不写 `R+0x6168..` 元数据。
- **两个 face 都 reset**；与 arg10/选中块无关（fill 无 arg10）。
- 旧文写 "w1=0xff00ff → record+0xC 低 u16=0xFF00" 已勘误为 **0x00FF**（本 reset 的 `w1=0x00FF00FF`；`0x37D310` 也 `strh 0xff`）。

#### 2.3.2 段 1：T[19]（`0x37C47C–0x37C51C`）◆

- 行范围：`w0=byte[R+0x6169]`（row0），`w1=byte[R+0x616B]`（nrows）；`0x37C47C–0x37C48C`：若 nrows≤0 → 跳过 T。
- 逐行 `r`（x3=4·r，x5=P+0xC）：
  - `0x37C4E4 ldr w0,[x5,x3]` = `u32[P+0xC + 4r]`（**row code**）；`0x37C4E8 cmp w0,#0xFFFF`。
  - **≤0xFFFF**（`0x37C4BC–0x37C4D4`）：`T[r] = P+0x84 + ((rc*(P+0x80−P+0x84)+0x8000)>>16)`。
  - **>0xFFFF**（`0x37C4F4–0x37C510`）：`rc-=0x10000; T[r] = P+0x80 + ((rc*(P+0x7C−P+0x80)+0x8000)>>16)`。
  - 写 `[R+0x616C+4r]`（`0x37C4D4`/`0x37C510`：`str w0,[x21,x1]`，x1=x3+0x616C）。**只算 ROI 行**（ROI 外的 T 保留旧值）。
- 三个锚点 `P+0x7C/0x80/0x84` 是 `0x37D5C0` build 时用 `ctx+0x38` 写的；`T≈D0≈锚点`（`invalid_s16_deep.md`、`offline_s16_magnitude_20261217.md` §1–4）。
- T 表全长 19×4B：`R+0x616C..R+0x61B7`（紧接 R+0x61B8=K）。

#### 2.3.3 段 2：K / 归一化 / scale（`0x37C520–0x37C5A8`）◆

```
0x37C520 ldrh w3,[P+0x6a] ; 0x37C524 ldrh w1,[P+0x68] ; 0x37C528 ldrh w0,[P+0xa8]
0x37C52C lsr w2,w1,#1 ; 0x37C530 madd w0,w0,w3,w2 ; 0x37C534 udiv w1,w0,w1   ; q=(P_A8*P_6a + P_68/2)/P_68
0x37C538..0x37C554  x0=(s64)(s32)(q<<16); 越负 → 0x37CF90 近似；否则 (x0+5)/10 → K
0x37C560 str w0,[R+0x61B8]                                                  ; K
0x37C564..0x37C578  w0 = (u16[W+0x5C20] * q) >> 5 ; w24 = w0*0x1F          ; (u16[W+0x5C20]=W+0x5C20)
0x37C580..0x37C598  if w0!=0: scale = (0x80000000 + (w0>>1)) / w0  (整 udiv, Q31); else scale=0x7FFFFFFF(0x37C55C mvni v8)
0x37C5A0 str w0,[R+0x61C4] ; 0x37C5A4 str s8,[R+0x61C8]                     ; w0 / scale
0x37C59C..0x37C5A0  w27=0
```
> 注：`0x37C58C add x1,x1,x2` 后 `0x37C590 mov w2,w0`（写 w2 → x2=w0）再 `0x37C594 udiv x1,x1,x2`。所以 scale 是 `(2^31 + w0/2)/w0`（≈2^31/w0，Q31），不是 `(…)/2^31`。

#### 2.3.4 段 3：非主路径前置（简要，◇/○）

- `0x37C5B0–0x37C6C8`：用 `head`/`ring` 把「`byte[slot]!=0`」的活跃槽指针收进栈数组 `sp+0x90`（计数 `w27`）——供后面 `P+0x94`/`P+0x93==0` 的"跨槽平均"支路用。
- `0x37C6C8 ldrb w0,[P+0x94]`：`!=0` → `0x37CE5C`（跨槽/复用支）；`==0` → 主路径 `0x37C6D0`。`P+0x94` 正常情况下被 `0x37D5C0` 清 0（`0x37D840 strb wzr,[P+0x94]`）；`P+0x93 = (…>0x4D5)`（`0x37D830–0x37D838`）。
- `0x37C6D0–0x37C710`：`w4 = u16[W+0x5CA8]<<6`（0 则 0x10000）→ 存 `R+0x61BC`（**fill 权重**；=0x10000 表示不混合）。
- `0x37C714 ldrb w0,[P+0x93]; cbz → 0x37CFAC`；`0x37C71C ldrb w0,[P+0x95]; cbz → 0x37CFAC`。
- `0x37CFAC–0x37D014`（`P+0x93==0` 的捷径向）：`bl 0x3841F0`；若返回 0 且 `G+0x1868 == P+0x8a` 且 `P+0x88==P+0x8a==P+0x8c` → 若活跃槽数≥4 走 `0x37D014`（用 4 个活跃槽的 base 求平均、量化成 w4），否则 `w0=[G+0x1864], w4=[R+0x61BC]` → 0x37C730。
- `0x37C730–0x37C778`：初始化 `x27=P+0xB0`（face 块指针，face1 时 +0x186C）、`w28=0`、`w30=0`、`w9=0xFF800000`、`x8=0x8000`、`x10=-0x7FFFFFFF`、`w7=0x3C`、`x11=0x7FFFFFFF`、`w24` 存 `R+0x61C0`（w0 值）。
- **`0x37C760 cmp w4,#0x10000; b.eq 0x37C77C`**：`w4==0x10000` → 主路径；否则 `0x37C774 ldr w1,[x27]; cbnz w1, 0x37CAA4`（block recval≠0 → **加权混合变体** `0x37CAA4–0x37CE54`，用 `G` 旧值与 `w4/0x10000` 线性混合；仍在同一 ROI 写 record/G/base/score）。**`P+0x94!=0` 支路 `0x37CE5C–0x37CF3C` 也走回同一主循环。** 这两支的细节见 §2.3.7（○ 未逐条闭合）。

#### 2.3.5 段 4：主循环（`0x37C77C–0x37CA78`）◆

外层：`w28=0`（face0）→ `w28=1`（face1）。face 偏移：记录 `face*0x30B0`（字节）、s16 `face*0xC36`（u16 元素）。
- `0x37C77C`：`w13=byte[R+0x6169]`（row0）；`w0=byte[R+0x616B]`；`0x37C788 cmp`；`b.le → 0x37CA44`（nrows=0 即无行）。
- `0x37C790 w5=0x29*row`；`0x37C7D0`: `x0=R+4*(0x1858+row)`→ `[x0+0xC]`=**`T[row]`** → `w6`；`dup v6.4s,w6`。
- 列：`0x37C7D8 w1=byte[R+0x6168]`（col0）；`0x37C7DC w2=byte[R+0x616A]`（ncols）；`w2=w1+w2`；
  - `0x37C7EC..0x37C7F4`：`w0=w2−8; cmp w1,w0; b.ge 0x37C960`（不足 8 列 → 直接标量尾）。
  - **向量段** `0x37C830–0x37C958`：每次 8 列；`ldr q1,[x17]` 读 8×s16；`cmeq v0,v1,v19(0x7FFF)` 标记 invalid；`sshll`×`sqrdmulh` 用 `K` 做 `K*s16`（Q31 语义）→ `add v6`（+T）→ `sub v5`（−anchor+w24）→ `sqdmulh` 用 `scale` → `sqxtn` → `smin 0x3C` / `smax 0` → 对 invalid 用 `bsl` 写回 0x00FF（不写 score）；写 record/G。
  - **标量尾** `0x37C960–0x37CA24`：`w1` 从当前列到 `w2−1`；每格：
    - `0x37C9F8 sxtw x0,w1`；`0x37C9FC add x3,x12,x0`（x12=face*0xC36）；`0x37CA00 add x3,x22,x3,lsl#1`；**`0x37CA04 ldrsh w17,[x3,#0xC0]`** → **`s16 = P+0xC0+2*(face*0xC36+idx)`**（idx=w1=41·row+col）。
    - `0x37CA08 cmp w17,w16`（w16=0x7FFF）；`0x37CA0C b.ne 0x37C97C`（有效→算 base）。
    - **invalid**：`0x37CA10 ldr x3,[G]; add x0,x4,x0; 0x37CA18 str w9,[x3,x0,lsl#2]` → `G[face*0x30B+idx]=0xFF800000`；`0x37CA1C..0x37CA24` 下一列；**不写 record**（留 0x00FF）。
    - **valid**（`0x37C97C`）：
      ```
      0x37C97C ldr w3,[R+0x61B8]           ; K
      0x37C980 smaddl x3,w3,w17,x8         ; x8=0x8000 → K*s16+0x8000
      0x37C984 add x3,x6,x3,asr#16         ; base = T[row] + ((K*s16+0x8000)>>16)
      0x37C988 mov w17,#-0x80000000
      0x37C98C cmp x3,x10 ; b.lt 0x37C99C  ; < -0x7FFFFFFF → 取 -0x80000000
      0x37C994 cmp x3,x11 ; csel x17,x3,x11,le ; ≤0x7FFFFFFF 取 x3 否则 0x7FFFFFFF
      0x37C99C add x0,x4,x0                ; x0 = face*0x30B + idx
      0x37C9A0 add x3,x21,x0,lsl#4         ; x3 = R + 16*(face*0x30B+idx)
      0x37C9A4 ldr x18,[G] ; 0x37C9A8 str w17,[x3,#0x10]   ; record+8 = base
      0x37C9AC str w17,[x18,x0,lsl#2]      ; G[face*0x30B+idx] = base
      0x37C9B0 ldr w0,[x3,#0x10] ; 0x37C9B4 str w0,[x3,#0xC] ; record+4 = base (=record+8)
      ```
    - **score**（`0x37C9B8–0x37C9E8`）：
      ```
      0x37C9B8 ldr w17,[R+0x61CC]          ; anchor
      0x37C9BC sub w0,w0,w17               ; base - anchor
      0x37C9C0 add w0,w0,w24               ; + w24 (=31*w0)
      0x37C9C4 fmov w17,s8                 ; scale (Q31 bit pattern 当 s32)
      0x37C9C8 smull x0,w0,w17
      0x37C9CC asr x0,x0,#0x1f             ; >>31
      0x37C9D0 cmp w0,#0x3C ; 0x37C9D4 csel w0,w0,w7(0x3C),le
      0x37C9D8 cmp w0,#0     ; 0x37C9DC csel w0,w0,wzr,ge
      0x37C9E0 and w0,w0,#0xffff
      0x37C9E4 strh w0,[x3,#0x14]          ; record+0xC (R+0x14+16k)
      0x37C9E8 strh w0,[x3,#0x16]          ; record+0xE (副本)
      ```
      ⇒ `score = clamp( ((base − anchor + 31*w0) * scale) >> 31, 0, 60 )`，`scale≈2^31/w0` ⇒ **≈ clamp(31 + (base−anchor)/w0, 0,60)**；`w0=0` 时 `scale=0x7FFFFFFF, w24=0`。
- 行尾：`0x37CA28 w13++`；`0x37CA2C w5+=0x29`；`0x37CA30–0x37CA40` 直到 `w13 == row0+nrows`。
- face 尾 `0x37CA44`: `x30 += 0x30B`；`w0=[x27]`（该 block 的 recval0）；**`0x37CA54–0x37CA64`：把该 face 的 recval0 写到 `0x1_15C88978+4*face`**（`str w0,[x1],#4`，x1 初值 `0x1_15C88978`，`ldr x0,[0x37D300]`），同时 `[sp+0x68]+=0xC36`、`[sp+0x70]+=4`；`x27 += 0x186C`；`0x37CA68 cbnz w28 → 0x37CA78`（face1 完成）；`w28=1; w4=[R+0x61BC]; b 0x37C760`（第二 face）。
- 收尾 `0x37CA78–0x37CAA0`：`u16[G+0x1868]=u16[P+0x8A]`（`0x37CA7C/0x37CA80`）；恢复寄存器；`ret`。

**返回**：void。**写**：`R+0xC..+0x616C`（reset）、`R+0x616C..+0x61B7`（T，ROI 行）、`R+0x61B8/61BC/61C0/61C4/61C8`、`R+0x61CC` 只读、`G` 的 base 表、`G+0x1860/0x1864/0x1868`（辅助支路）、`Q=0x1_15C88978`（face recval 镜像，0x37CA58）、record 的 +4/+8/+0xC/+0xE。**不写** `R+0x6168..616B`、不写 R+4、不写 byte0。
**读**：`P+0xC/0x68/0x6A/0x7C/0x80/0x84/0x8A/0x93/0x94/0x95/0xA8/0xB0/0x191C`、`R+0x6168..616B`、`R+0x61B8`（自写后读）、`R+0x61CC`、`W+0x5C20/0x5CA8`、`0x1_15C8898C`、`0x1_0FD61E18`、`0x1_15C88978`。**不读** arg10/S+A4/u32 表。
**角色**：把「P 里那一份 s16 快照」按 block1 ROI 铺成 `record` 的 base+score 两套字段；**record 表内容的唯一实质写者**。
**证据**：逐指令 ◆；公式与 `offline_s74_scale_20261217.md` §2.5、`invalid_s16_deep.md` §3.2 一致。

#### 2.3.6 两个 face / 两个 block 的对应（◆）

- `w28=0` → record `R+8` 起、s16 从 `P+0xC0`（block0+0x10）、x27=`P+0xB0`（block0 的 recval0）。
- `w28=1` → record `R+0x30B8` 起、s16 从 `P+0xC0+0x186C = P+0x192C`（block1+0x10）、x27=`P+0x191C`。
- **ROI 只有一份（来自 block1，`P+0x191C+5..8`），两个 face 共用**（`0x37DD80–0x37DDA0`）。⇒ 若 block0 的 ROI/W/H 与 block1 不同，候选（block0）的行列会与填充范围错位（候选来源清单 §4 的 #5）。
- `0x380560` 的 `arg10` 选 face/block（0→block0/face0，1→block1/face1）；`S+A4`（desc 索引）决定 `arg10`（`0x388310`→`0x381D90`）；本窗两轮 `S+A4=0`。

#### 2.3.7 辅助分支（只在非默认条件下；本轮未展开到逐条，◇/○）

- **加权混合变体** `0x37CAA4–0x37CE54`（条件：`w4=[R+0x61BC] != 0x10000` 且 `[P+0xB0]`/`[P+0x191C]` recval≠0，`0x37C760/0x37C774`）：用 `G` 里的旧 base 与本次 s16 结果按 `w4/0x10000` 线性混合（`(w4*new + (0x10000−w4)*old)>>16`），`0x80000000` 哨兵按 anchor 替代；仍是同一 ROI、同一 score 式、同样写 record/G。`w4` 源 `W+0x5CA8`；本窗是否走此路 ○（需读 W+0x5CA4/5CA6/5CA8）。
- **`P+0x94!=0` 支路** `0x37CE5C–0x37CF3C`（`0x37C6C8` 判）：`bl 0x3841F0`、比较 `G+0x1868/ P+0x8A/0x88/0x8C` 等，可能改 w4（0x4000 等）后回主循环；细节未逐条闭合 ○。
- **`P+0x93==0` 捷径** `0x37CFAC–0x37D014`：跨槽平均/累加（`G+0x1864`、活跃槽 base 均值）求 w4；未闭合 ○。
- `0x37D168–0x37D2CC`：对 w3 的量化/限幅（[0x28,0x50] 等）+ `bl 0x37BF50`；与 `G+0x1864` 累加、`G+0x1860` 更新有关 ○。
- **`0x98B460`/`0x98B440` 是 `ret` 空桩**（本轮实测），调用无副作用。

---

### 2.4 `0x37D310` — record 表 init（AF 上下文初始化）

**地址**：file `0x37D310` → VA `0x1_1CDB3310` → PA `0x4_1CDB3310`；函数体 `0x37D310–0x37D4B8`，字面量池 `0x37D4C0–0x37D5B8`。
**调用者（xref 全）**：唯一 **`0x357B80`**（在 `0x357A10` 的 AF 上下文初始化内；`0x357A10` 唯一 caller `0x4ACDC8`，位于一串大初始化/重初始化调用中：`0x4B29A0,0x4B2EA0,0x49B7B0,0x4AE3B0,0x7D9260,0x446DA0,…,0x37B630`）。
**输入**：无参数（全用字面量）。
**字面量**：`0x37D4C0`→ring base `0x1_0FD61E18`；`0x37D4C8`→`0x1_1DF36C00`；`0x37D4D0`→`0x1_0FD6B4D0`（=ring+0x96B8=slot1）；`0x37D4D8`→`0x1_0FDFBE9C`（=arr2+0x6C）；`0x37D4E0`→arr2 `0x1_0FDFBE30`；`0x37D4E8`→固定 `P_cur=0x1_0FDF8998`；`0x37D5B0`→`G=0x1_15C87120`；`0x37D5B8`→`ctx=0x1_15C0C1E0`。
**流程（◆）**：

| 段 | 地址 | 语义 |
|---|---|---|
| 槽 0 头 | `0x37D324–0x37D348` | `x25=ring base`；`byte[slot0]=0`、`byte[slot0+1]=0`、`u32[slot0+4]=-1`（key=-1） |
| 填 slot0 记录（2 face × 19 row × 41 col） | `0x37D358–0x37D400` | 外循环 `x22=0..18`（row，`w24=0,0x29,…,0x30B−0x29`）；内 `x28=0..40`（col）；每格 `w25=row*41+col=idx`；`w27=2` 再 `1`（两个 face） |
| 每格写 | `0x37D3BC–0x37D3E8` | `x19=R+8+16*(face*0x30B+idx)`；`strb col,[x19]`、`strb row,[x19+1]`、`strh idx,[x19+2]`；`strh 0xFF,[x19+0xC]`/`[+0xE]`；`stp -0x800000,-0x800000,[x19+4]`（base/副本）；face0→`x19+=0x30B0` 再 face1 |
| 16 槽拷贝 | `0x37D404–0x37D43C` | `x3=slot1`；`w19=1`；`memcpy(slot_i ← slot0, 0x96B8)`（`0x37D428`）；`strb w19,[x0+1]`（**byte1=i**）；`w19++` 直到 16 → 槽 1..15 |
| arr2 复位 | `0x37D440–0x37D480` | 8 槽 `arr2[i]`：`memset(arr2[i],0,0x3498)`（`0x37D46C`）；`[arr2[i]+0x6C]=-1`（`0x37D478`，x20 步进 0x3498） |
| 固定 P 复位 | `0x37D484–0x37D49C` | `memset(P_cur,0,0x3498)`；`[P_cur+0x6C]=-1` |
| 返回 | `0x37D4A0–0x37D4B8` | void ret |

**写**：整个 16 槽（record 全表、byte0/byte1、key）、arr2 8×0x3498、P_cur 0x3498。**不写** `ctx`/`S`/`cam`（仅经 `0x98B460` 空桩参数）。
**返回**：void。
**角色**：**唯一的 record 初值写者**（col/row/idx + score=0x00FF + base=0xFF800000；16 槽拷贝）。写后所有槽 `byte0=0,key=-1,score=0x00FF` ⇒ 若在 #1→#2 之间执行过，会得到 #2 的全 0xFF（S3 备选）。
**何时被调**：只在 AF 上下文初始化/重初始化（`0x357A10`）；**不是每帧、不是每 Y1、不是每事件**；具体触发条件（开机 / 模式切换 / 录像开始 / 服务模式退出）**○ 未直采**。`0x357A10` 也初始化 AFZ/AFM 一堆字段（`afzone_cmd_cov.md`）。
**证据**：逐指令 ◆；调用点 ◆。

---

### 2.5 支撑函数卡片（本链必经）

#### 2.5.1 `0x37D5C0` — build/push **arr2[cur]** P（`0x376FE4` 唯一 caller）
- file `0x37D5C0` → VA `0x1_1CDB35C0` → PA `0x4_1CDB35C0`。
- **读**：cam（`+0xCC0/CC4/CDC/CDD`）、`0x1_15C8898C`（head）、`0x1_15C8898D/8E`（cur/next）、`0x1_0FDFBE30`（arr2）等。（**不读** 固定 `P_cur`——那个字面量 `0x37DC18` 属 `0x37DA40`。）
- **写**（关键）：**`arr2[next]+0x6C = u32[cam+0xCC0]`**（`0x37D7F4`）、`+0x70 = cam+0xCC4`（`0x37D7FC`）、`+0x78`、`+0x90`、`+0x8E`、`+0x93`、`+0x94=0`、`+0x95`（`0x37D7F4–0x37D860`）。
- **push**：`0x37D91C–0x37D934`（arr2 支路）：`head=(head+1)&15`（`0x37D904–0x37D918`）；`byte[slot]=0`（`0x37D930`）；`[slot+4]=key`（`0x37D934`）。
- **不写** `+0xAC`（AC 只由 `0x37DC50` 写）；它写 arr2[next]+0x6C（建槽 key）。
- 返回 void；唯一 caller `0x376FE4`。时点：每次事件（`0x376940` 开头）。
- **注意**：`0x37DB80–0x37DBE8` 的固定 P 支路**不属于 0x37D5C0**，它属于 **`0x37DA40`**（见 2.5.1b）。

#### 2.5.1b `0x37DA40` — build/push **固定 `P_cur`**（`0x38A590` 唯一 caller）；`0x38A620` = callback B 后 promote+commit
- file `0x37DA40` → VA `0x1_1CDB3A40` → PA `0x4_1CDB3A40`；`0x37DA40–0x37DBE8`（**不是** 0x37D5C0 的一部分）。
- 输入 `x0=src`（某结果对象）、`w1`（u8 → `P_cur+0x92`）。写固定 `P_cur=0x1_0FDF8998`：
  `+0x6C←[src+0x24]`（0x37da78）、`+0x70←[src+0x20]`（0x37da80）、`+0x78←[x22+8]`（0x37da88）、`+0x7C/80/84←u32[cam+0xB94]`（0x37da98–a0）、`+0x8A/+0x88←0x7B0760()`（0x37dab8–c0）、`+0x68/6A←0x353BA0()/0x356AC0()`、`+0x74←0x38A160()`、`+0x93=(…>0x4D5)`、`+0x94=0`、`+0x95←0x4739B0`、`+0x98/+0xA0`、`+0x58←0x78E7F0()`。
  然后 **`0x37DB8C ldr w3,[P_cur+0x6C]` → push（`0x37DB94–0x37DBD4`）**：`head=(head+1)&15`、`byte[slot]=0`、`[slot+4]=key`。
- 返回 void。**作用**：与 0x37D5C0 并行的另一条 P 生产路（固定缓冲）；`Punit[0]` 可在一段时间指向它（0x38A65C commit 之后），哪个 P 由哪条支路/快照 dst 决定 ○。
- **`0x38A620`**（`0x379790` 唯一 caller；`0x379790` 在 callback B `0x379730` 内）：`bl 0x1a4c` → **`Punit[0]=Punit[8]`**（0x38A634–38）→ `bl 0xc9c` → `x0=Punit[0]`、`x1=u32[cam+0xB94]`（0x38A650）→ **`0x38A65C b 0x37DCD0`**。
  ⇒ **callback B 快照后立刻 promote+commit 的第二条 commit 路**（`0x379730`→`0x37976C snapshot`→`0x379788 Punit[8]=dst`→`0x379790 bl 0x38A620`→`0x38A65C commit`）。**`0x38A620` 的调用次数未采 ○**；`x1=cam+0xB94` 同样被 0x37DCD0 忽略。

#### 2.5.2 `0x37DC50` — snapshot（PD_CTX → P）
- file `0x37DC50` → VA `0x1_1CDB3C50` → PA `0x4_1CDB3C50`；`0x37DC50–0x37DCA8`。
- **callers（xref 全）**：`0x3796F4`（在 `0x3796D0`：callback A 冷路径）、`0x37976C`（在 `0x379730`：callback B 冷路径）。
- 签名：`x0 = src = PD_CTX slot`（`0x1_15C22500+slot*0xE2B8`；本窗 slot 6 = `0x1_15C77550`），`x1 = dst = P`（`arr2[cur]` 或固定 P）。
- **写**：`dst+0xB0 ← src+0xAEAC`（`0x30D8` 字节，block0）；`dst+0x3188 ← src+0xDF86`（`0x30B`，cover）；`dst+0xA8 ← u16[src+0xDF84]`（`0x37DC8C–0x37DC94`）；**`dst+0xAC ← u32[src+8]`**（`0x37DC9C–0x37DCA0`）；**不写 `dst+0x6C`/`dst+0x70`**。
- 返回 void。**是 `P+0xAC`（snapshot AC）的唯一写者**；其调用次数 = snapshot 次数（mini5 60p 403/10s）。
- 调用后 caller 还会：`0x3796F8/0x379700` 等 `0x1A4C`；`0x379708 str x19,[Punit,#8]`（Punit[8]=dst，**callback A 路到此为止**，等下一次 `0x376940` 开头 promote→commit）；**callback B 路** `0x379788 Punit[8]=dst` 之后还会 `0x379790 bl 0x38A620` → 立刻 `Punit[0]=Punit[8]` 并 **`0x38A65C b 0x37DCD0` 立即 commit**（见 2.5.1b）。
- **触发**：caller 是 PD 结果回调（`0x3465C0` 在事件后 `0x93A278 bl 0x3465C0` → `0x37D9E0` prep 得 `arr2[cur]` 并注册回调）；回调 `[x1]` 为 flag、`[x1+8]` 为 PD_CTX 指针，flag==0 才 snapshot（`0x3796d0` 的 `ldr w0,[x1]`/`cbz`）。

#### 2.5.3 `0x37DE40` — 查环 / 返回 valid 槽
- file `0x37DE40` → VA `0x1_1CDB3E40` → PA `0x4_1CDB3E40`；`0x37DE40–0x37DEBC`。
- `x0 = P`；`w7=[P+0x6C]`（key）；`w1=byte[0x1_15C8898C]`（head）；`x0=base 0x1_0FD61E18`；从 head 回扫 16 槽（同 commit 的循环），`[slot+4]==key` 的首个槽里 `ldrb w1,[slot]; cmp #0; csel x0,x0,xzr,ne` ⇒ **`byte0!=0` 才返回槽指针，否则 0**；未找到 → 0。
- **callers**：`0x38953C`、`0x38A064`；两者都把返回值写 `S+0xC0`（`0x389544`、`0x38A068`）。
- 返回 `x0 = R` 或 0（**这是 `S+0xC0` 唯一来源**）。

#### 2.5.4 `0x37D9E0` — prep（`0x3465D4` 唯一 caller）
- `0x37D9E0–0x37DA20`；取 `cur`（`0x1_15C8898D`）→ `arr2[cur]`；`bl 0x38A160` 得 BF；写 `+0x74`、`+0x92=0`、`+0x98/+0xA0=0`；**不写 `+0x6C`/`+0xAC`**。返回 `x0=arr2[cur]`。

#### 2.5.5 `0x3796D0` / `0x379730` — snapshot 回调（A/B 冷路径）
- `0x3796D0`：`ldr x2,[x1,#8]; cbz x2,ret; ldr w1,[x1]; cbz w1, 0x3796E4`（flag==0 才做）；`0x3796E4`: `x19=x0`（dst），`x1=x0`，`x0=x2`（src=PD_CTX），`bl 0x37DC50`；`0x379708 str x19,[Punit,#8]`。
- `0x379730`：同型（`0x37976C bl 0x37DC50`；`0x379788 Punit[8]=dst`）；**随后 `0x379790 bl 0x38A620` → 立即 promote+`0x38A65C b 0x37DCD0` commit**；再后续 `0x38a020(5)`、`0x389390(5)` 等 state5 分支。
- 返回 void。

#### 2.5.6 `0x3465C0` — 事件后处理（`0x93A278` 唯一 caller）
- 在 `0x939F40`：`0x93A018 ldrb w1,[0x93A3E0]; cbnz → 0x93A280`；`0x93A024..0x93A034` `bl 0x89AEF0; tst w0,#0xff; b.eq 0x93A278` → **`0x93A278 bl 0x3465C0`**（0x89AEF0 返回 0 时）。`0x3465C0` 开头 `0x3465D4 bl 0x37D9E0`（prep），`0x3465DC bl 0x37BD30`，等；`cam+0xCDD`/`cam+0xCDC` 门在 0x3465E8.. 附近。它是「事件 → prep → 注册 PD 回调」的桥。
- **频率**：随事件（与 `0x376940` 同量级）；snapshot 数由回调发生次数定（403/10s 等）。

---

### 2.6 `R` / slot 结构、`S+0xC0` 何时/怎么写

#### 2.6.1 槽内布局（`0x96B8` 字节；◆）

| R 内偏移 | 大小 | 内容 | 写者 |
|---:|---:|---|---|
| `+0` | u8 | `byte0` valid：1=commit 过 / 0=push 预留或 init | `0x37DCD0`(→1, 0x37DDF8)；`0x37D5C0` push (→0, 0x37D930) / `0x37DA40` push (→0, 0x37DBCC)；`0x37D310`(→0) |
| `+1` | u8 | 槽号 `i`（init 时 0..15） | `0x37D310`（`0x37D42C`/初值） |
| `+4` | u32 | key（=commit 时的 `P+0x6C`；push 时= `P+0x6C`/`cam+0xCC0`） | `0x37D5C0` push（0x37D934）/`0x37DA40` push（0x37DBD4）；`0x37DCD0`（0x37DDD0）；init（=0xFFFFFFFF） |
| `+8` | 0x30B0 | **候选 record face0**（779×16B） | `0x37D310`（+0..+2/初值）、`0x37C400` |
| `+0x30B8` | 0x30B0 | **候选 record face1**（779×16B） | 同上 |
| `+0x6168` | u8 | col0（来自 block1 ROI +5） | `0x37DCD0`（0x37DD88） |
| `+0x6169` | u8 | row0（block1 ROI +6） | `0x37DCD0`（0x37DD90） |
| `+0x616A` | u8 | W / ncols（block1 ROI +7） | `0x37DCD0`（0x37DD98） |
| `+0x616B` | u8 | H / nrows（block1 ROI +8） | `0x37DCD0`（0x37DDA0） |
| `+0x616C` | 19×u32 | `T[0..18]`（每行 base 偏移） | `0x37C400`（ROI 行） |
| `+0x61B8` | u32 | **K** | `0x37C400`（0x37C560） |
| `+0x61BC` | u32 | `w4`（fill 权重，来自 `W+0x5CA8`<<6 / 0x10000） | `0x37C400`（0x37C710） |
| `+0x61C0` | u32 | 备用 w0 | `0x37C400`（0x37C750） |
| `+0x61C4` | u32 | `w0`（归一化尺度） | `0x37C400`（0x37C5A0） |
| `+0x61C8` | u32/s8 | `scale`（Q31） | `0x37C400`（0x37C5A4） |
| `+0x61CC` | u32 | **anchor** = commit 时 `u32[ctx+0x38]`（镜位） | `0x37DCD0`（0x37DDB4） |
| `+0x61D0` | 0x3498 | **P_obj**（commit 时 P 的整块拷贝） | `0x37DCD0`（memcpy 0x37DDD8） |
| `+0x9668` | 0x4C | rowOff 缓存（19×4） | `0x37DCD0` 清 0（memset）；`0x37DF60` 等消费 |
| 合计 | `0x96B8` | `=0x61D0+0x3498+0x4C+4` | |

#### 2.6.2 `S+0xC0` 的两个写点、何时变

- `0x389390` 内：`0x3893E8 ldr x22,[Punit]`（Punit[0]）；…`0x38953C bl 0x37DE40`；`0x389540 ldr x1,[S]`；**`0x389544 str x0,[x1,#0xC0]`**。
- `0x38A020` 内：`0x38A034 ldr x20,[Punit]`；…`0x38A064 bl 0x37DE40`；`0x38A068 str x0,[x19,#0xC0]`（x19=[0x38A100]=S）。
- 所以 `S+0xC0` **不是独立状态**：它是 `0x37DE40(Punit[0])` 的返回值缓存，每次 `0x389390` / `0x38A020` 调用时重算。`Punit[0]` 会变（promote 新 snapshot dst：arr2 槽轮转，或固定 P 支路），`P+0x6C` 也会被 `0x37D5C0` 重建（H5 key 漂移）→ `S+0xC0` 会在不同槽（或 0）间变。
- **会不会「换槽」**：会（只要 `Punit[0]` 的 `P+0x6C` 对应另一个槽），但**没有"当前槽"变量**，每次查环都可能得到不同 `R`。判别：探针内采 `S+0xC0`（或直接采 `Punit[0]`）+ `slot=(R−base)/0x96B8`。
- `S+0xC0` 在服务模式下被复位为 0（不要在服务模式读，`chain_master_20261216.md`）。
- 其它 `S+0xC0` 读点（`0x389670` w20 门等）只读。**没有别的写者**（doc 记录；本轮未全镜像 re-scan 非 BL store，但字面量 `S` 只有 `0x389ef8/0x38a100` 两处，两处写点已覆盖）。
- 环 `head` 的推进：`0x37D5C0` 的 push（`0x37D91C–0x37D934`，arr2 路）与 `0x37DA40` 的 push（`0x37DB94–0x37DBD4`，固定 P 路）；`0x37D310` 不复位 head（init 只写 slot0 的 `+0/+1/+4` 与全表）——**head 的初值由别处/BSS 0 决定（○）**。

---

## 3. 数据流图

```
[PD_CTX slot] (0x1_15C22500+slot*0xE2B8; 本窗 slot6=0x1_15C77550)
   +8  AC (snapshot 代际)              +0xAEAC block0 (0x30D8)
   +0xC718 block1                      +0xDF86 cover / +0xDF84 A8
        │
        │  0x37DC50(src=PD_CTX, dst=P)     ← callers 0x3796F4 / 0x37976C
        │     dst+0xAC ← src+8 (AC)  ★snapshot key★
        │     dst+0xB0 ← block0 ; dst+0x3188 ← cover ; dst+0xA8 ← A8
        ▼
[P_obj = arr2[cur]] (0x1_0FDFBE30+cur*0x3498)  或  [固定 P_cur 0x1_0FDF8998]
        │  caller: 0x379708 / 0x379788  →  Punit[8]=dst
        ▼
[Punit] 0x1_15C21A70  [8]=pending
        │  每次 0x376940 开头：0x376FD0-D4  Punit[0]=Punit[8]
        ▼
[P = Punit[0]] (0x3498 B: +0x6C key, +0xAC AC, +0xA0 enable, +0xB0 block0, +0x191C block1)
        │  (同一事件内，0x376FE4 bl 0x37D5C0)
        │    0x37D5C0: P+0x6C ← cam+0xCC0 (0x37D7F4) ; P+0x70 ← cam+0xCC4 ;
        │               P+0x7C/80/84 anchors ← ctx+0x38 ; P+0x93/94/95 ...
        │               按 cam+0xCDD/0xCDC push 环槽 (byte0=0,[slot+4]=key, head++)
        ▼
0x376FF0 x0=[Punit]; 0x376FF8 x1=[P+0xA0]; 0x376FFC cbz → 0x377C10
        │  P+0xA0==0
        ▼
0x377C18  bl  0x37DCD0(P, ctx+0x38)      ★commit★
        │
        ├─ P==0 → ret
        ├─ P+0xAC == *0x1_0FA3B424 → ret  (dedup，81% 的调用)
        ├─ 按 P+0x6C 回扫 16 槽找 [slot+4]==key（head=0x1_15C8898C, base=0x1_0FD61E18, stride 0x96B8）
        │     没找到 → ret（不写）
        └─ 找到 R:
              *0x1_0FA3B424 ← P+0xAC                       (0x37DD78)
              R+0x6168..6B ← P+0x191C+5..8 (block1 ROI)     (0x37DD88..A0)
              R+0x61CC ← u32[ctx+0x38]                     (0x37DDB4)
              ┌─ 0x37C400 fill(P,R) ───────────────────────────────────────┐
              │ reset 2×779 records (R+0xC..R+0x616C):                     │
              │    base=0xFF800000, score=0x00FF                           │
              │ T[19] (R+0x616C) from P+0xC rowcodes & P+0x7C/80/84        │
              │ K (R+0x61B8), w0(R+0x61C4), scale(R+0x61C8), w24=31*w0     │
              │ for face in {0,1}:                                        │
              │  for row in [R+0x6169, R+0x6169+R+0x616B):                 │
              │   for col in [R+0x6168, R+0x6168+R+0x616A):               │
              │    idx = row*41 + col                                     │
              │    s16 = *(s16*)(P+0xC0 + 2*(face*0xC36+idx))             │
              │    if s16 == 0x7FFF:  G[face*0x30B+idx]=0x80000000; skip  │
              │    else:                                                   │
              │      base = T[row] + ((K*s16+0x8000)>>16)  [i32 饱和]    │
              │      record+4 = record+8 = base                           │
              │      G[face*0x30B+idx] = base                             │
              │      score = clamp( ((base−anchor+31*w0)*scale)>>31,0,60) │
              │      record+0xC = record+0xE = score                      │
              └───────────────────────────────────────────────────────────┘
              memcpy(R+0x61D0 ← P, 0x3498)                  (0x37DDD8)
              [R+4] ← P+0x6C                                (0x37DDD0)
              memset(R+0x9668,0,0x4C)                       (0x37DDF0)
              byte[R] ← 1                                   (0x37DDF8)
        ▲  第二条 commit 路（可达）：callback B 0x379730 → 0x379790 bl 0x38A620
        │      → Punit[0]=Punit[8] → 0x38A65C b 0x37DCD0（同一 commit 体；arg1=cam+0xB94，死参）
        ▼
0x389390 / 0x38A020:  S+0xC0 ← 0x37DE40(Punit[0])       (0x389544 / 0x38A068)
        ▼
0x380560 扫描候选:  record+0xC  (R+0x14+16*(0x30B*arg10+idx))
   0x3806EC ldrh w2,[x1,#0x14]; cmp #0x3c; b.hi skip_score
   (fill 过必 ≤0x3C ⇒ skip_score ⇔ 未 fill ⇔ s16==0x7FFF 或 ROI 外)
        ▼
 0x381160(0x37DF60) target = base 变换 → out record+0xC → S+74
```

---

## 4. 「valid 数为什么 13 / 0」

### 4.1 定义（◆）

- **fill 的 valid 格数** = `#{ (face,row,col) : face∈{0,1}, row∈[row0,row0+H), col∈[col0,col0+W), s16(face*0xC36+row*41+col) != 0x7FFF }`。
  **不是** u32 门、**不是** score 阈值、**不是** D0/state。`0x3806EC` 的 `cmp #0x3C; b.hi` 只是把「fill 写过（值≤60）」与「未 fill（0x00FF）」分开。
- 对 `0x380560` 的 194 个中心/Y1：#1 恰好 13 个中心 `record+0xC ≤ 0x3C`（`accept=5460=420×13`）；#2 194 个全 `>0x3C`（`skip_score=81674=421×194`）。两窗 `skip_u32=0`、几何相同（194/Y1）、`S+A4=0`（arg10=0/block0）相同。
- 两个 face 都填；`0x380560` 按 `arg10` 选 face 表；#1/#2 的 `arg10=0` ⇒ 只看 face0 的 record 表（block0）。

### 4.2 向上回溯：s16 从哪来、为什么 13→0

```
accept=13/Y1 (#1)  vs  0 (#2)
  └─ record+0xC ≤ 0x3C 的格数：13  vs  0
      └─ 最近一次 fill 时 s16≠0x7FFF 的格数：13  vs  0
          └─ stage B 写 block0 s16 (P+0xC0) ：有效 13 格  vs  全 0x7FFF
              └─ 0x37A7EC (invalid → 0x7FFF & u32=3) / 0x37AB80 (valid)
                 inv=(w14==0 ∧ R>2) ∨ (w11==0) ∨ (w11==1 ∧ R≠0) ∨ (w3==0)   [invalid_s16_deep §2.1]
                 w11 = 4-phase 中 plane0≠0x7FFF 的个数  → 60p 正常 w11==0 占绝大多数
                 └─ PBLM 门 (0x714820) 产出：仅 eSM46→T0[46]=10→SDM10 h1v3 有 PD；
                    eSM42→T0[42]=18→SDM18 f0c=0 无 PD ⇒ rec-only w27p=0
                    preview: w27p=17.16M → (g3 150) g3p=39 → nb7c=26
```

### 4.3 「同一 fill 在不同 preview 下 valid 差异」的可能来源清单（按先验/可判别性）

| # | 来源 | 机制 | 证据/判据 | 级别 |
|---:|---|---|---|---|
| 1 | **PBLM 门输出为空/稀疏** | eSM42→SDM18 无 PD（`gate_loss_semantics`/`gate0_recording`）；w27p=0 → stage B 无 valid → s16 全 0x7FFF → fill 只 reset | 两窗 GATE 7 站全 0；preview 有 w27p→nb7c | ◆ |
| 2 | **stage B invalid 判定** | `w11==0`（4-phase plane0 全 invalid）等；`invalid_s16_deep` §2.1 | `w27p>0` 到 `nb7c` 也未必落到 s16（`w11/w14/w3`） | ◇ |
| 3 | **s16 表"存量没被清/被重写"** | 录制期 stage B 不跑 ⇒ s16 保留 preview 的 13 个有效值；fill 即使反复跑也写回同样 13 | #1 的 13 恒定；但「没有 fill」未证（§0-13） | ◇ 强 |
| 4 | **ROI 错配/为空** | fill 用 block1 ROI（`P+0x191C+5..8`）；若 block1 与 block0 的 W/H/origin 不同，或 H=0/ROI 覆盖不到 → 只 reset、不写 | 两轮 `S+A4=0`、`arg10=0` 用 block0，但 ROI 只来自 block1；两轮 `scan 194/Y1` 相同 ⇒ ROI 几何两轮同（未直读 ROI） | ○ |
| 5 | **环槽切换（S2）** | `S+0xC0` 换到另一未 fill 槽（16 槽初值 0x00FF） | `[S+0xC0]` 未采；`arg10=0` 相同不排除 | ○ |
| 6 | **`0x37D310` 全表 re-init（S3）** | 16 槽全回 `byte0=0,key=-1,score=0xFF`；唯一 caller 0x357B80 在 AF ctx init（`0x357A10`←`0x4ACDC8`） | 无用户动作，先验低；无计数 | ○ |
| 7 | **新 AC 的 fill 覆写（S1）** | preview 里新 snapshot → AC 变 → commit 过 dedup → fill 用新的全 invalid s16 覆写全表 | fill 计数/`P+0xAC` vs dedup 未采（这是主解释） | ◇ 强 |
| 8 | **ROI 外 / face-arg10 错读** | fill 写 face1 而消费读 face0，或采样中心不在 ROI 内（idx 公式/arg10 错） | `skip_score` 只说明该中心处 record+0xC 是 0xFF | ○ |
| 9 | **fill 的辅助支路改变写入** | `P+0x94!=0`/`P+0x93==0`/`w4!=0x10000` 走加权/跨槽平均支路（§2.3.7）；若这些路径不写或写全 invalid | 未读 `P+0x93/94/95`, `W+0x5CA8` | ○ |
| 10 | **u32 门/其它** | 已排除：`skip_u32=0`（两轮都没到 u32 门）；`D0`/state/s78 不是因（`offline_main1_vs_main2` §4.2） | ◆ |

**能"一枪分开"的最小量**：`fill_cnt`（0x37C400 入口）+ `S+0xC0` 槽号 + `n_le3c`（record score 直方图）+ `P+0xAC vs *0x1_0FA3B424`（见 §7）。

---

## 5. commit / fill 频率 与 eSM46 的关系

### 5.1 实测/可算的频率（⚠ 不同轮/不同窗，别混）

| 量 | 值 | 来源 |
|---|---:|---|
| `0x376940` 入口（≈`0x37DCD0` call） | **2132 / 10 s ≈ 213/s**（mini5 clean 60p；`pzero=0,a0nz=0`） | `mini5_read_60p_clean.json`；`h5_fix_design.md` |
| `0x37DCD0` dedup 跳过 | 1729 / 2132 = **81.1%** | 同上 |
| `0x37DCD0` **成功（fill）** | **403 / 10 s ≈ 40/s**（mini5）；536/10s≈54/s（mini4）；30p 1400/10s≈140/s | `h5_fix_design.md` §1.2/§1.3 |
| `0x37DC50` snapshot | 403–536 /10s（60p）；1400/10s（30p）；`src8` 变化 402/403 | 同上 |
| `0x389390`（e390） | #1 录窗 480 / 8 s = **60/s**（=60 fps×8s，帧计数） | `offline_main1_vs_main2_20261217.md` §2 |
| `0x389390`（混合 110 s 窗） | 1476（≈13/s，含 preview/停录空窗） | `cg60e_console_h1` |
| `0x376940` 内 0x364350 循环 | 20 s≈500/s（**循环轮数**，不是入口） | `af_flow_full.md` |
| `0x33AC40` 入口（旧轮） | 2246–2828 /10s ≈ 225–283/s（7 个 BL 点，非 1:1） | `d38_command_chain.md` §3.4 |

### 5.2 「新 snapshot key commit」由什么产生？

- **不是 eSM46 帧**。`0x37DC50`/`0x37D5C0`/`0x37DCD0`/`0x37DE40`/`0x37DED0` **都不读 eSM/SDM/rate**（`h5_fix_design.md` §3 逐指令；本轮复核 `0x37DCD0`/`0x37C400` 亦无 eSM 读取）。链上只看 `PD_CTX+8`（AC）、`cam+0xCC0/CC4/CDC/CDD`、回调时点。
- **产生链**：`0x939F40` 每次事件 → `0x93A278 bl 0x3465C0`（条件 `0x89AEF0()==0`）→ `0x37D9E0` prep 得 `arr2[cur]` 并注册 completion 回调 → 回调 `0x3796D0`/`0x379730` 在 `[x1]==0 && [x1+8]=PD_CTX` 时 `0x37DC50`（**`PD_CTX+8`→`P+0xAC`**，`Punit[8]=dst`）→ **两条 commit 路**：(i) callback A 之后，下一次 `0x376940` 开头 promote（`0x376FD0/D4`）→ `0x377C18 bl 0x37DCD0`；(ii) **callback B 之后立刻** `0x379790 bl 0x38A620` → `Punit[0]=Punit[8]` → **`0x38A65C b 0x37DCD0`**（同一事件、不等下一次 pump）。二者都看 `P+0xAC != *0x1_0FA3B424` → fill。
- **所以 commit 频率 ≈ snapshot 完成（PD 结果回调）频率**：mini4/5 的 60p 10 s 录制为 **40–54/s**；30p 140/s。**eSM46 请求占比 7.6–10% 只影响 PBLM 门有没有产数（s16 内容），不控制 commit/fill 次数。**
- 在 **#1 的 8 s 录窗**里：`e390` 恰好 480=60 fps×8s ⇒ 帧节拍在；snapshot/commit 未直采。**若 mini4/5 的 40/s 快照率同样适用于该窗**，则 8 s 内应有 **~320 次 fill**（不是 0）。**这是两份新报告没有考虑的一种可能**（见 §0-13 / §6.1）。
- 为什么旧文会以为"录制期 GATE=0 ⇒ 表冻结"：把「没有 PBLM 产出」等同于「没有 snapshot/commit」。**两者已在代码上解耦**：snapshot 只看 PD_CTX 回调，PBLM 门只决定 s16 内容。
- **如何和 #1 的「13 恒定」兼容**：两种都行 —— (a) 8 s 内确实没有新 AC/没有 fill（旧读法）；(b) 有 ~40/s fill，但每次从**未变的 s16 快照**（stage B 没跑到，s16 仍是 preview 的 13 个 valid）重新写同一组 13 → 结果恒定。**只有 fill 计数能分**。

### 5.3 对 eSM46 7.6–10% 张力的处理

- `7.6–10%` 是**旧轮（684/682/680）的请求流 eSM46 直方图**（`offline_request_mix_20261217.md`）；`cg60e rec-only w27p=0` 是新测。两者口径/配置不同（`offline_gate0_recording_20261217.md` §2.4/§6）——**不能拿旧 7.6–10% 去否定 rec-only=0**。
- 但即使 7.6–10% 成立，它也**不是 commit/fill 频率**，而是 *producer 请求* 的 eSM 分布；snapshot 40–54/s 是另一条路（PD 结果）。**结论不受两者张力影响**。

---

## 6. 未决 / 勘误

### 6.1 需要收紧/更正的旧说法（本轮 instruction 级复核）

1. **「#1 的 13 在 420 拍恒定 ⇒ 8 s 内没有 fill，表冻结」→ 只能写「没有 *改变结果的* fill」**。
   - `offline_record_table` §0-9/§4.3、`offline_gate0_recording` §5.2 的 "没有新 fill（与 GATE=0 自洽）" 是**推断**；`h5_fix_design` 的 snapshot 40–54/s（60p 录制）+ `pass=snap` 给出反例可能。
   - **这句要改**：`「#1 吃 preview 最后一次 fill 的 13 个有效格；#1 8 s 内 fill 计数=0」` → `「#1 的 record 表 = 最近一次 fill 的 s16 快照；该快照的 13 个有效格在 8 s 内恒定（不论 fill 是否重复跑）」`。**fill 计数未采，是 ○。**
2. **「0x377c18 = 事件泵入口」→ 更正为「0x376940 内的 commit 调用点」**（不是入口）。0x377C18 的唯一前驱是 `0x376FFC cbz`→`0x377C10`；不是 `bl` 目标（BL 目标只有 `0x37DCD0`）；全 `0x376940` 仅这一条路径到 `0x377C10`（本轮 grep 复核）。
3. （旧文已自行更正）`record+0xC` 未 fill 值是 `0x00FF` 不是 `0xFF00`；`0x381160` 写的是 out record+0xC，不是候选 record+0xC。
4. 旧文 `0x37C41C w1=0xff00ff → 低 u16=0xFF00` → 应为 `0x00FF`（本 reset 写 `w1=0x00FF00FF`，LE 两个 u16 都是 0x00FF）。
5. **「`0x37DCD0` 唯一 caller `0x377C18`」→ 漏了尾 `B`**：全分支型 xref 扫出可达 caller **2 处**：`0x377C18`（BL，事件泵）与 **`0x38A65C`（尾 `B`，`0x38A620` 内，callback B 快照后立即 commit）**；另有**孤立 `0x10039D0`（无入边，疑死）**。同理「`0x37D5C0` 建固定 P」→ 固定 `P_cur` 是 **`0x37DA40`**（caller 0x38A590）建的，0x37D5C0 只建 arr2[cur]。

### 6.2 仍然未决（○）

1. **`0x37C400` fill 调用计数**、`0x37DCD0` pass 计数、`S+0xC0` 槽号、record score 直方图：都没有 live 读数 ⇒ **S1/S1'/S2/S3 未分**。
2. **`0x37D310` 的实际触发时刻/次数**（只在 AF ctx init；开机/切模式/录像开始？无计数）。
3. **`0x37C400` 辅助支路**（`P+0x93/94/95`、`w4=W+0x5CA8<<6`、跨槽平均/G+0x1864 累加）：本轮只定位到分支与写点，**未逐条闭合**；本窗走哪条支路需读 `P+0x93/94/95` 与 `W+0x5CA4..5CA8`。
4. **`0x37C400` 的 G 表（0x1_15C87120）下游读者**：本轮只证实写者/相关字段；下游消费未闭合（`G+0x1860/64/68` 的语义○）。
5. `Punit[0]` 在 #1/#2 到底指向 `arr2` 槽还是固定 `0x1_0FDF8998`（**`0x37D5C0` arr2 支路 vs `0x37DA40` 固定 P 支路**）；`P_cur` 旧名的歧义；需采 `Punit[0]` 指针+`(ptr−arr2base)/0x3498`。
6. `P+0x94`/`P+0x93`/`P+0x95`/`P+0x88..8C` 的语义未解（`P+0x94` 由 build 清 0；`P+0x93=(…>0x4D5)`）。
7. `nb7c=26 → 13 格` 的 exact 对应（26÷2）仍是量级巧合 ○。
8. 30p 的对照（`S+A4=1`→block1）未直读；本报告公式对 30p 同样适用，但未验证。
9. **head 的初值**（BSS 0? 谁写 0）未定位；`0x37D310` 不复位 head（只动 slot0 头与 16 槽）。
10. `0x37DCD0` 未找到槽时**不写 dedup**，会不会导致反复重试（每次 call 都扫）；mini4/5 的 `pass=snap` 说明几乎总找到（或 probe 的 `att=call` 没区分 no-match）——○。
11. **`0x38A620`（callback B 立即 promote+commit）这条路的实际频率/是否在 #1/#2 跑过** ○；它与 `0x377C18` 的 commit 谁先谁后、是否同一次 snapshot 连续 commit 两次（dedup 会挡第二次）未采。

---

## 7. 下一枪：加什么计数 / 读什么 / 判据

> 目标：把「#1 13 恒定」拆成 (a) 没 fill（AC 没变/槽没变） vs (b) 反复 fill 同结果（s16 没变） vs (c) 新 fill 全 invalid vs 换槽/init。**先加最小 4 组计数 + 3 个直读**。

### 7.1 计数站（按优先级）

| # | 站（file / PA） | 计什么 | 目的/判据 |
|---:|---|---|---|
| C1 | **`0x37C400` 入口**（`0x1CDB2400` / PA `0x4_1CDB2400`） | `fill_cnt`；可选：`fill_s16_7fff_cnt`（在 `0x37CA0C` 处计）、`fill_write_cnt`（`0x37C9E4` 处） | **直接回答"有没有 fill"**。`fill_cnt` 是 S1' 与旧读法的分水岭 |
| C2 | **`0x37DCD0` 入口**（`0x1CDB3CD0` / PA `0x4_1CDB3CD0`） + 分支 | `call_cnt`；`dedup_cnt`（`0x37DCE8` 相等支）；`pass_cnt`（到 `0x37DD78`）；`nofind_cnt`（`0x37DD24`） | 区分「没有新 AC（dedup 全跳）」vs「新 AC 但找不到槽」vs「pass」 |
| C3 | **`0x37DE40` 返回 / `S+0xC0`**（`0x389544`、`0x38A068` 后） | 读 `x0`/`[S+0xC0]`（u64），算 `slot=(R−0x1_0FD61E18)/0x96B8`；last+hist（0=null, 0..15） | 判 **S2 换槽**；也确认 R 两窗同不同 |
| C4 | **`0x3806EC`**（已有 SCAN 站；`v95cg` 已装）——**新增 `record+0xC` 直方图**（或 Y1 时读一次整表） | 在 Y1（`0x389AF0`）同拍扫 `R+0x14+16*idx`（779×2）→ `n_le3c / n_00ff / n_other`；或只采样：读 `S+0xC0`→R→`n_le3c`（block0，arg10=0） | **#1 期望 13 / #2 期望 0**；若 #2 n_le3c>0 而 accept=0 ⇒ 读点/arg10/块号错 |
| C5 | **`0x37DC50`** 快照入口（`0x1CDB3C50`） | `snap_cnt`；`src8`（`[PD_CTX+8]`）变化计数；last `src8` | 证明 snapshot 在录窗内是否仍发生（~40/s？）；对照 C2 dedup |
| C6 | **`0x37D310`** 入口（`0x1CDB3310`）或 caller `0x357B80` | `init_cnt` | 判 S3（>0 ⇒ 全表 re-init） |
| C7 | 同拍读 **`P+0xAC`** 与 **`*0x1_0FA3B424`**，`P+0x6C` | 每 Y1 或每 100 拍读 last / hist：`ac==dedup?`，`key` | 直接看 dedup 关系；`P+0xAC` 是否在录窗内变 |
| C8 | 同拍读 `P+0x93`/`P+0x94`/`P+0x95`、`W+0x5CA8`、`W+0x5C20` | last | 判 fill 走哪条支路（§6.2） |
| C9 | `0x37A7EC`（stage B invalid 写点）/`0x37AB80`（valid 写点） | 计数 | 录窗 stage B 是否还在跑、写 valid 还是 invalid |
| C10 | `0x37D5C0` 的 push 点（`0x37D934`）与 `0x37DA40` 的 push（`0x37DBD4`）与 `head` | 计数+last | 看录窗是否仍 push（key 变化）；S2 |
| C11 | `Punit[0]` 指针值（`0x1_15C21A70`） | last；判是 arr2 槽还是 `0x1_0FDF8998` | 解 P/ P_cur 歧义 |
| C12 | **`0x38A620` / `0x38A65C`**（callback B 的 promote+commit） | 计数 | 区分 **commit 来源**：事件泵 `0x377C18` vs callback B `0x38A65C`；也量第二路径频率 |

> 预算提示：v95cg 的 cave 已满（872 B）；下一包需重新取舍（可砍 7 门/直方图等）。最小集 = **C1 + C2（3 分支）+ C3 + C4 的 n_le3c** 就能三分。

### 7.2 同拍直读（不加代码/能 0x48 读就 0x48，但服务模式 S 会复位）

- 录后同 boot 服务模式（若 S 未复位）：`R=[S+0xC0]`、`R+0x6168..616B`（ROI）、`R+0x61CC`（anchor）、`R+0x61B8`（K）、`R+0x616C+4r`（T）、`R+0x61D0..`（P_obj 的 `+0xAB/+0xAC` 等）、`R+0x6290+2idx`（s16）、`R+0x14+16idx`（score）。
  - ⚠ 服务模式 `S+0xC0=0`（已两次证实）⇒ 需探针内采 R，或读固定 `P_cur`；`S` 在服务模式复位。
- 探针内（Y1 站同拍）：读 `S+0xC0`、`Punit[0]`、`P+0xAC`、`*0x1_0FA3B424`、`P+0x6C`、`P+0x93/94/95`、`W+0x5CA8`、record score hist（用 x0=R 直接算地址）。

### 7.3 预注册判据（一枪就能分）

| 观测 | 结论 |
|---|---|
| #1 窗 `fill_cnt>0` 且 `n_le3c` 恒 13（score 直方图稳定） | **S1′：反复 fill 同结果（s16 没变）** — 旧「表冻结」措辞要改；变更在 s16 内容而非 fill 有无 |
| #1 窗 `fill_cnt==0`，`snap_cnt==0` 或 `P+0xAC==*dedup` | **旧读法：没有新 AC/fill，表冻结**（S1a） |
| #1 窗 `snap_cnt>0` 但 `dedup_cnt==call_cnt` | 快照有，但 AC 没变/没 promote → 查 `P+0xAC` 是否真变、`0x37DC50` 是否真跑 |
| 两窗前 `fill_cnt>=1` 且 `n_le3c` 13→0（且 R 同槽） | **S1：preview 新 fill 用全 invalid s16 覆写**（主解释） |
| `R` 槽号 #1≠#2（或 C3 hist 变） | **S2：换槽**（不管 fill 计数） |
| `R` 同、`fill_cnt` 没变、`n_le3c` 13→0 | **S3：0x37D310 re-init 或未知写者** → 查 C6 init_cnt |
| `fill_cnt>0`、`n_le3c` 仍 13，但 `accept=0` | 读点/arg10/块号错（查 `S+A4`/arg10/face 公式）；或 u32 门（但 `skip_u32=0` 已排除） |
| `fill_cnt>0` 但 `fill_s16_7fff_cnt` ≈ 2×ROI（全部 invalid） | 那次 fill 确实全 reset（S1 成立） |
| `fill_cnt>0` 且 `fill_write_cnt` ≈13 | 那次 fill 写了 13 个 valid（S1′） |
| `init_cnt>0` | S3（0x37D310 被调）→ 查谁触发了 0x357A10/0x4ACDC8 |

### 7.4 最小一枪（3 步）

1. **先只加 C1（`0x37C400` 入口）+ C2（`0x37DCD0` 入口/dedup/pass）**；同包采 C3（`S+0xC0` 读，需探针内 Y1 处读 `[S+0xC0]`）与 C7（`P+0xAC`/`*dedup`）。**录同配置 8 s（#1 型）→ 停 → 1.5 min preview → 再录（#2 型）**，对比前一后二。
2. 若 C1 在 #1 窗 >0：**大结论改写**（旧「表冻结」→「同结果 fill」）；若 =0：旧读法成立。
3. 再看 C1 在 gap/ #2 前后是否 +1 且 `n_le3c` 13→0 → 钉死 S1；若 C3 槽号变 → S2；若 C6 init>0 → S3。
4. 非必须：加 `0x37A7EC`/`0x37AB80` 计数（stage B 是否写）与 `0x37DC50` 快照计数（对照 40/s 前提）。

---

## 8. 复算 / 证据（只读可复跑）

```python
# .venv-mac/bin/python，只读 work/compress_pr_app.bin
from capstone import *
b = open('work/compress_pr_app.bin','rb').read()
md = Cs(CS_ARCH_ARM64, CS_MODE_LITTLE_ENDIAN)
def dis(a, n):
    for i in md.disasm(b[a:a+n], a):
        print(f'{i.address:08x}: {i.mnemonic:8s} {i.op_str}')

# 0x37DCD0 commit: 0x37DDC0 bl 0x37C400; 0x37DCE4/E8 dedup
# 0x37C400 fill: reset 0x37C440-0x37C470; s16 0x37CA04; base 0x37C97C-0x37C9B4; score 0x37C9B8-0x37C9E8
# 0x37D310 init: 0x37D3BC-0x37D3E8 record; 0x37D428 memcpy slot; 0x37D43C loop
# 0x37DF60 target: 0x37DF68 ldr w4,[x1,#4] (record+4=base); 0x37DF78.. 域检查
dis(0x37dcd0, 0x150)
dis(0x37c400, 0x2e0)
dis(0x37c960, 0x100)
dis(0x37d310, 0x1e0)
```

**已复算的硬数（◆）**：
- reset 段：`(0x30BC−0xC)/16 = 779`（face0）+ `(0x616C−0x30BC)/16 = 779`（face1）= 1558 条。
- face 偏移：`0x30B0=779*16`（record）；`0xC36*2=0x186C`（s16 字节）；`0x191C+0x10=0x192C=0xC0+0x186C`（block1 s16）。
- `0x37C400` 环槽 total `0x96B8 = 0x61D0 + 0x3498 + 0x4C + 4`。
- K 复算：`P_A8=180, P_6a=58, P_68=200 → q=(180*58+100)//200=52 → K=((52<<16)+5)//10=340787 (5.2)`（`offline_s74_scale` §2.5 同）。
- 窗口账（已由两 JSON 复算）：#1 `scan 81480=420*194`, `accept 5460=420*13`, `skip_score 76020=420*181`, `skip_u32=0`；#2 `scan 81674=421*194`, `skip_score=81674`, `accept=0`, `skip_u32=0`；`pick=4/Y1`。
- 频率：`e390=480` 恰=60×8（#1）；`snap 403/10s≈40/s`（mini5）；`call 2132/10s≈213/s`；`dedup 1729/2132=81.1%`；`pass=snap=403`。

**引用的并行报告（只读）**：
- [offline_record_table_20261217.md](offline_record_table_20261217.md)：候选 vs out 两套 record；0x37D310/0x37C400 写者；三子机制（a）/（b）/（c）；record score 语义。
- [offline_main1_vs_main2_20261217.md](offline_main1_vs_main2_20261217.md)：#1/#2 账；S1 主解释；H5 等。
- [offline_gate0_recording_20261217.md](offline_gate0_recording_20261217.md)：eSM42→SDM18 无 PD / GATE=0；旧窗 w27p 勘误。
- [offline_s16_magnitude_20261217.md](offline_s16_magnitude_20261217.md)：s16 公式/T≈D0/ROI（block1）。
- [offline_s74_scale_20261217.md](offline_s74_scale_20261217.md)：K/base 公式；0x37DF60 的 base/域。
- [invalid_s16_deep.md](../03-阶段报告与总纲-20261219-21/invalid_s16_deep.md)：stage B invalid 判据；s16 写点 0x37A7EC/0x37AB80。
- [grid_4119_4113.md](../03-阶段报告与总纲-20261219-21/grid_4119_4113.md)：41×19 格/ROI 不对称/41 步长。
- [gate_loss_semantics.md](../03-阶段报告与总纲-20261219-21/gate_loss_semantics.md)、[af_flow_full.md](../03-阶段报告与总纲-20261219-21/af_flow_full.md)、[offline_synthesis_20261217.md](offline_synthesis_20261217.md)。
- [h5_fix_design.md](../03-阶段报告与总纲-20261219-21/h5_fix_design.md)、[h3_shadow_60p.md](../03-阶段报告与总纲-20261219-21/h3_shadow_60p.md)：Punit/promote、snapshot 率、dedup AC、H5 key 漂移。
- [d38_command_chain.md](../03-阶段报告与总纲-20261219-21/d38_command_chain.md)：事件链 `0x4EC4B0→…→0x376940`。
- `../s9port/probe/v95cg/NOTES.md`：SCAN/PICK/e390 站语义。

---

### 附：本轮 capstone 复核清单（file 地址）

- `0x37DCD0`: `0x37DCE4/E8` dedup；`0x37DD04–0x37DD5C` 扫环；`0x37DD78` 写 dedup；`0x37DD80–0x37DDA0` ROI→R；`0x37DDB4` anchor；`0x37DDC0` fill；`0x37DDD8` memcpy；`0x37DDD0` key；`0x37DDF0` memset；`0x37DDF8` byte0=1。
- `0x37C400`: `0x37C440–0x37C470` reset；`0x37C47C–0x37C51C` T；`0x37C520–0x37C5A8` K/w0/scale；`0x37C6C8` p94；`0x37C714` p93；`0x37C760` w4 分支；`0x37C77C–0x37CA44` 主循环；`0x37CA04–0x37CA0C` s16 判；`0x37C97C–0x37C9B4` base；`0x37C9B8–0x37C9E8` score；`0x37CA44–0x37CA78` face 切换；`0x37CAA4` 混合支；`0x37CFAC` 捷径。
- `0x37D310`: `0x37D340–0x37D348` slot0 头；`0x37D358–0x37D400` 全表初值；`0x37D404–0x37D43C` 16 槽拷贝；`0x37D440–0x37D49C` arr2/P_cur 复位。
- `0x37DC50`: `0x37DC60–0x37DCA8` 四个字段；`0x37DCA0` AC。
- `0x37DE40`: `0x37DE48` key=`P+0x6C`；`0x37DEA8–0x37DEB0` `csel ... ne`（byte0!=0→槽）。
- `0x376940`: `0x376FCC–0x376FFC`（promote→build→A0 门）；`0x377C10–0x377C1C`（commit 调用点）。
- **尾 B 扫描**：`0x37DCD0` 另有 `0x38A65C`（`0x38A620`，0x38A634–38 promote、0x38A654 取 Punit[0]、0x38A65C b）、孤立 `0x10039D0`（`0x10038E0` 体内）；`0x37DA40`（0x38A590 调）建固定 `P_cur` 并 0x37DB94 push。
