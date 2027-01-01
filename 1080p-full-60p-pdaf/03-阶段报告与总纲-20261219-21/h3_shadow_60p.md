# round11 · H3 精确机制：`0x37DE40` 为何 99.2% 命中 `byte0=0`（mini4 60p vs 30p）

> 2026-12-15 18:36–19:0x｜**纯离线**：未连相机、未跑 stage/apply、未写 NAND；只读 `work/compress_pr_app.bin`（capstone 5.0.7）、`work/round11/mini4_read_60p.json`、`mini4_read_30p.json`、`pring_60p.md`(u136)、`p_and_98.md`(u109)、`s98_w20_60p.md`(u134)、`443` §119.24/§119.28/§119.45、`work/s9port/probe/v95mini4/` 构建/反汇编；只写本文件；临时脚本在 `/tmp/u139/`。
> 地址口径：**file** = app 镜像文件偏移；**VA = file + `0x1_1CA36000`**；**PA = VA + `0x3_00000000`**。capstone 打印的 9 位 hex 即 VA（如 `0x1cdb3e40` = `0x1_1CDB3E40`）。
> 证据等级：**◆** 已证实（逐指令/字面量/真机读数直算）｜**◇** 强推断（控制流+读数，未单点动态证实）｜**○** 待证（现有读数不能唯一确定，给出验证法）。

---

## 0. 一页纸结论（先看这里）

1. **H3 的直接机制已证实（◆），但“同键”二字尚未证实（○）**：`0x37DE40(P_obj)` 从 `head` 回扫 16 槽，按 `u32[slot+4]==u32[P_obj+0x6C]` 找首个匹配；`0x37DEA8/B0` 对该槽 `byte0` 做 `cmp #0; csel x0,x0,xzr,ne` —— **首匹配 `byte0==0` 立即返回 0**，不再找更早同键槽。mini4 60p 的命中槽是**环槽 3 / key `0x741` / byte0=0**（head=5，即该槽仅落后 head 2 次 push）。
2. **它是一次“commit 之后的 push”**：S1 末次读数 `P+0xAC=0x181(385)==dedup=0x181`（`dedup_eq=994/994`），说明该 P_obj 对应 AC 已 committed；而 `key=0x741` 相对实时 `cam+0xCC0=0x744` 只滞后 3（新鲜键），S2 末次首匹配就在槽 3（距 head 2 推）；S5 的 536 次成功 commit 全是 `prev0=0`（写入前全为新鲜 0 槽）。⇒ **不是 commit 失败**（S4 过 dedup 的 536 次全部 ok）；是这次 push/键变化发生在该 AC 的 commit 之后，随后所有同 P_obj 的 commit 都被 **`0x37DCE8` dedup 跳过**（`P+0xAC==dedup`），这个新槽永远保持 `byte0=0`。
3. **“同键新槽” vs “P_obj 键漂移”仍待证**：
   - 若 key 按 snapshot 推进（见 §1.3 的 `key−AC` 常数证据），一次 snapshot 内多次 push 会用**同一个 key** → 后推的新同键槽 `byte0=0` 遮蔽前面已 commit 的同键槽（**H3 字面义成立**）。
   - 若 key 按 push 推进，则 `P_obj` 的 arr2 槽在 commit 后被 `0x37D5C0` 重建（`0x37D7F4` 改写 `+0x6C`），`P+0xAC` 不变 → 查询用新键，旧 commit 槽是旧键（**H5 键漂移**）。
   - S3 本应判定（是否重复键），但 **S3 键环字段在 60p 与 30p 都自相矛盾**（§1.2），不能用；需 mini5 同键多重性扫描（§7）定死。
4. **H1 证伪（◆）**：S6 `PD_CTX+8` first=1→last=537、changes=535、inc=535、same=0（536 snapshots），**没有冻结**；S4 过 dedup 的 536 次全部 ok=536=snap=536。**H2 证伪（◆）**：S1 `cdd_nz=991/994`，S2 hit=870/994，S5 ok=536；push/commit 链活动。**H4 只解释 124/994 miss（12.5%）**，不是主因。
5. **`dedup_skip 76.4%` 的精确算术（◆）**：`dedup_skip_n = call_n − snap_n`（60p：`2268−536=1732`，76.37%；30p：`2058−1400=658`，31.97%），每条 P_obj/AC 只有第一次 commit 通过，其余重复调用被跳。不是 `P+0xAC` 陈旧，也不是 `0x1_0FA3B424` 被反复写（它只由 commit `0x37DD78` 写）。**但 dedup 以 AC 为键、不以 key 为键**，键在 AC 内变化时它会把新键的 re-commit 也一起挡掉——这是“槽未 commit”的间接原因（§4）。
6. **30p 正对照已存在**（`mini4_read_30p.json`，18:46，同 probe_hash）且完美对照：**S2 valid=563/563、invalid=0、miss=0**；S5 ok=1400=snap=1400；dedup_skip=32.0%。60p：valid=7/870、invalid=863、miss=124；S5 ok=536=snap=536；dedup_skip=76.4%。**环代码本身不读 rate/eSM/SDM**；差别在**外部节奏**：每 snapshot 的 push 数 6.73 vs 2.33、查询数 1.85 vs 0.40、commit 调用 4.23 vs 1.47（§5）。
7. **SDM18 不是成因（◆）**：E4（SDM18 前）60p 已见 `ring_hit=2/valid=1`、末槽 `slot0=0`、`snap=472/src8=473`；r4 60p 两次 `0x389390` 首次环槽13、次 0；SDM18 只是让 `0x389390` 从 2 次升到 1148 次（mini3），把既有 `P_ring=0` 暴露到稳态。
8. **新发现（◆）**：还有第二个查环函数 **`0x37DED0(key)`**（`0x37DED0–0x37DF44`，取 w0=key 而非 P_obj），与 `0x37DE40` 用同一 head/ring 字面量（`0x37DF48/0x37DF50`）、同一 `byte0==0 → 0` 规则；调用者 `0x381A84`/`0x381C6C`，位于下游消费函数 `0x381A50`（callers `0x4BBF20..0x4BCCF0`，消费槽 `+0x7AEC/+0x30B8/+0x61D0/+0x6168` 等）与 `0x381C20`（caller `0x4B9BE8`，消费槽 `+0x6278/+0x6260`）。任何“跳过 byte0==0”的补丁必须同时考虑它，且 `0x37DE40` 之外还有这条 key→slot 消费路径。
9. **不能把 `key!=cam+0xCC0` 当“旧 arr2 build”**：S1 的 3（60p）/2（30p）、S3 的 4 是**建槽/快照相对实时 `cam+0xCC0` 的流水滞后**（§3.1；滞后 2–4 个键单位，不等于“P_obj 来自旧帧”——S1 的 P_obj 键相对其实时源是新鲜的）；S1 末次 key `0x741` 与 S6/commit 的 `0x7db` 不一致，是因为 **S1 末次样本在 AC=385、S4/S6 末次在 AC=537**（相差 152 snapshots），30p 同样（AC 1121 vs 1402，Δkey 282/ΔAC 281）。不是同一时刻的 P_obj 矛盾。
10. **修法建议摘要**：先 mini5（改 S3 + 6 站 + 0 站 ring 读取 + 30p 同包）；不要先 poke。若必须单变量诊断，唯一相对低副作用的是 `0x4_0FA3B424` 一次性改成 ≠`P+0xAC`（强制一次额外 commit，证明 dedup 门；非持久修复，低地址 DRAM 需核对 PA/4B 对齐）。`cam+0xCDD`、`cam+0xCC0/CC4`、`PD_CTX+8`、`P+0xAC`、`P+0x6C`、`status+0xC0`、环 payload **都不能当修复 poke**（多读者/外部覆盖/被重算/消费危险）。代码补丁方向见 §6。

---

## 1. 数据对账：mini4 60p vs mini4 30p（同 probe_hash `b7d87aed…`）

### 1.1 全字段对照（◆，直接取自两个 read JSON）

| 量 | 60p（`mini4_read_60p.json`，18:36） | 30p（`mini4_read_30p.json`，18:46） | 备注 |
|---|---:|---:|---|
| S1 `n`（`0x37DE44`，P≠0） | 994 | 563 | |
| S1 `dedup_eq_n` | 994（100%） | 563（100%） | 每次查询时 `P+0xAC==dedup` |
| S1 `cdd_nz_n` | 991（99.7%） | 560（99.5%） | CDD 几乎总=1 |
| S1 key / cam+0xCC0 / 差 | `0x741`(1857) / `0x744`(1860) / **3** | `0x67e`(1662) / `0x680`(1664) / **2** | 见 §3.1 |
| S1 `P+0xAC` = dedup | 385 = 385 | 1121 = 1121 | |
| S1 P_obj | `0x10FE02760` = **arr2[2]** | `0x10FDFBE30` = **arr2[0]** | |
| S1 cam+0xCC4 | 4 | 0 | 0..7 表索引，非帧计数（§2.1） |
| S1 head / cam+CDD / CDC / flag2 / P+A0 | 5 / 0 / 0 / 0 / 0 | 2 / 0 / 0 / 0 / 0 | |
| S2 `hit / valid / invalid / miss` | **870 / 7 / 863 / 124** | **563 / 563 / 0 / 0** | miss=S1_n−hit |
| S2 末次 key / slot / slot0 / head | `0x741` / 环槽3 (`0x10FD7E240`) / **0** / 5 | `0x67e` / 环槽1 (`0x10FD6B4D0`) / **1** / 2 | |
| S3 `push_n` | 3607 | 3259 | 见 §1.2 警示 |
| S3 末 key / head_before / cdd / cur / cc0 / cc4 | `0x597`(1431) / 13 / 1 / 5 / `0x59b`(1435) / 4 | `0x4cf`(1231) / 6 / 1 / 6 / `0x4d3`(1235) / 4 | 键字段不可靠 |
| S4 `call / pzero / att` | 2268 / 0 / 2268 | 2058 / 0 / 2058 | |
| S4 `dedup_skip` | **1732（76.37%）** | **658（31.97%）** | =1−snap/commit |
| S4 `a0nz` | 0 | 0 | arr2 +0xA0 恒 0 |
| S4 末次 `P+0xAC / key / P_obj / head` | 537 / `0x7db`(2011) / arr2[3] / 14 | 1402 / `0x798`(1944) / arr2[1] / 12 | |
| S5 `ok / prev0_nz` | **536 / 0** | **1400 / 0** | 全部写新鲜 byte0=0 槽 |
| S5 末次 `slot / key / head` | 环槽12 (`0x10FDD2EB8`) / 2011 / 14 | 环槽10 (`0x10FDC0148`) / 1944 / 12 | |
| S6 `snap / src8 first→last / changes / inc / same` | **536 / 1→537 / 535 / 535 / 0** | **1400 / 1→1402 / 1399 / 1399 / 0** | PD_CTX+8 持续推进 |
| S6 末次 `src / dst / dst_key` | `0x115C69298`=PD_CTX[5] / arr2[3] / 2011 | `0x115C3EA70`=PD_CTX[2] / arr2[1] / 1944 | |

**派生（◆）**：

| 比率 | 60p | 30p |
|---|---:|---:|
| 每 snapshot 的 push（S3/S6） | 6.73 | 2.33 |
| 每 snapshot 的 commit 调用（S4/S6） | 4.23 | 1.47 |
| 每 snapshot 的查询（S1/S6） | 1.85 | 0.40 |
| 每 snapshot 的 ok（S5/S6） | 1.00 | 1.00 |
| `dedup_skip / att` | 76.37% | 31.97% |
| `1 − snap/call` | **1−536/2268 = 76.37%** | **1−1400/2058 = 31.97%** |
| 每 push 的 commit 调用（S4/S3） | 0.629 | 0.631 |
| key−AC（S1 末 / S4 末） | 1472 / 1474 | 541 / 542 |

- **`ok = snap` 两模式都精确成立（◆）**：每条 P_obj 的 AC 只成功 commit 一次；S5 `prev0_nz=0` 说明每次都写一个此前 `byte0=0` 的槽，不存在“重复 commit 同一已有效槽”。
- **`dedup_skip = call − snap` 两模式都精确成立（◆）**：dedup 不是“卡死”，是“commit 调 4.23（60p）/1.47（30p）次、只有 1 次有新鲜 AC”。

### 1.2 S3 键环/元数据自相矛盾——probe 数据质量警示（◆，两模式均出现）

读取脚本已给 warning `key_ring[idx] != last_key`。逐字节核对后，问题比“非原子”更严重：

| 项 | 60p | 30p |
|---|---|---|
| `s3_key_h0..h15` | 1406,1407,…,1421（16 个连续、互不重复） | 1202,1203,…,1217（16 个连续、互不重复） |
| `s3_keyring_idx` | 6 | 10 |
| `push_n mod 16` / `(push_n−1)&15` | 3607 mod16=7 / **6** | 3259 mod16=11 / **10** |
| `ring[idx]` | 1412 | 1212 |
| `last_key` | 1431 | 1231 |
| `last_key − ring[idx]` | **19** | **19** |
| `last_key − ring[15]` | 10 | 14 |
| `last_head_before`（落槽） | 13（槽14） | 6（槽7） |
| 与 S1/S4/S6 末键比较 | S3 key 1431/cc0 1435 **低于** S1 1857、S4/S6 2011 | S3 key 1231/cc0 1235 **低于** S1 1662、S4/S6 1944 |

- `keyring_idx=(push_n−1)&15` 在**两模式都精确成立**，而 `ring[idx]` 恒 = `last_key−19`，且环内 16 值是连续递增段；`last_key` 又比环最大值高 10/14。
- 单线程顺序执行时，同一 stub 里 `ring[new_idx]=key` 与 `last_key=key` 必须相等（§2.3 指令序）；出现这种固定结构只能是 **S3 行在运行期被并发/缓存/丢失更新污染**，或 stub 的 key 环/元数据记录存在系统性错位（两者都足以判其**不可用于键序/重复判定**）。
- **重要**：30p 同样出现该矛盾，而 30p 的 P_ring 100% 有效——**S3 异常不是 60p 失败原因**，只是 probe 盲区。mini5 必须重做 S3（§7）。

### 1.3 `key ≈ AC + const`：cam+0xCC0 与 PD_CTX+8 同源推进（◇，关键新线索）

两模式各取 S1 末次与 S4/S6 末次：

| | S1 末（key, AC） | S4/S6 末（key, AC） | Δkey | ΔAC | key−AC |
|---|---|---|---:|---:|---|
| 60p | 1857, 385 | 2011, 537 | 154 | 152 | 1472 → 1474 |
| 30p | 1662, 1121 | 1944, 1402 | 282 | 281 | 541 → 542 |

- `key−AC` 在同一轮内恒定到 ±1–2，跨轮常数不同（541 vs 1473）。
- 若 key 按 push 递增，则 S1 末→S4 末之间必须只有 ~154（60p）/282（30p）次 push；但按 S3 push_n/S6 snap 的整轮均值是 6.73/2.33 次 push/snapshot，且 S1 `cdd_nz≈99.7%`、S4 调用远多于 154。⇒ **更可能是 `cam+0xCC0` 与 `PD_CTX+8` 跟随同一外部帧/完成事件推进（≈每 snapshot +1）**，而 P_obj 键相对实时 `cam+0xCC0` 的 2–4 滞后是建槽/push 流水偏斜。
- 若该结论成立（mini5 验证），则一次 snapshot 内多次 push 会重复**同一 key** → H3 字面“同键新槽遮蔽”成立；若 key 实际按 push 递增（S3 push_n 含大量录制前 push，使整轮比值失真），则 H5“P_obj 槽重建导致键漂移”成立。**这是当前唯一未决的二选一**。

---

## 2. 指令级复核（本次重新反汇编，file 偏移；◆）

### 2.1 查环：`0x37DE40(P_obj)`（及第二个查环 `0x37DED0(key)`）

`0x37DE40–0x37DEBC`（字节序按 file）：

| file | 字节 | 指令 | 语义 |
|---|---|---|---|
| `0x37DE40` | `c00300b4` | `cbz x0, 0x37DEB8` | P_obj==0 → 0 |
| `0x37DE48` | `076c40b9` | `ldr w7,[x0,#0x6c]` | 键=u32[P_obj+0x6C] |
| `0x37DE4C/50` | — | load `0x37DEC0`=`0x1_15C8898C` | head 指针 |
| `0x37DE54` | `01004039` | `ldrb w1,[x0]` | head |
| `0x37DE60/64` | — | load `0x37DEC8`=`0x1_0FD61E18` | ring base |
| `0x37DE8C/90` | — | `madd x3,idx,#0x96B8,ring` | 槽指针 |
| `0x37DE94/98/9C` | — | `ldr w4,[x3,#4]; cmp w7,w4; b.ne` | 比对 slot+4 |
| `0x37DEA8/AC/B0` | `61004039`/`3f000071`/`00109f9a` | `ldrb w1,[x3]; cmp w1,#0; csel x0,x0,xzr,ne` | **首匹配 byte0==0 → 0** |
| `0x37DEB4` / `0x37DEB8` | `c0035fd6` / `000080d2` | `ret` / `mov x0,#0` | 返回槽指针 / 0 |

**新发现（◆）**：`0x37DED0` 是另一个同构查环入口（`w0=key`，不读 P_obj）：
- `0x37DED0–0x37DF44`：`0x37DF48` 载 head、`0x37DF50` 载 ring（与上面同址），同样的 16 槽回扫；`0x37DF30/34/38` 同样 `ldrb; cmp #0; csel`。
- 调用者：`0x381A84`（在 `0x381A50`，7 个 caller `0x4BBF20..0x4BCCF0`）与 `0x381C6C`（在 `0x381C20`，caller `0x4B9BE8`）。
- 影响：① `0x37DE40` 与 `0x37DED0` 是两条 key→slot 消费路径，改 `0x37DE40` 的 `byte0` 规则不会自动改到 `0x37DED0`；② 环槽 `byte0` 语义对下游 `0x381A50/0x381C20` 同样重要。

另：`0x37DE40` 的直接调用只有 `0x38953C`（`0x389390`，x22=Punit[0]）与 `0x38A064`（`0x38A020`，x20=Punit[0]）；两处 `P_obj` 都从 `[Punit+0]` 取（literal 0x389EF0 / 0x38A0F0 载 `0x1_15C21A70`）。

### 2.2 commit：`0x37DCD0(P)`（dedup → 扫描 → 写槽）

| file | 字节 | 指令 | 语义 |
|---|---|---|---|
| `0x37DCD0` | `200a00b4` | `cbz x0,0x37DE14` | P==0 → ret 0 |
| `0x37DCD8` | — | load `[0x37DE18]`=`0x1_0FA3B424` ptr | dedup 指针 |
| `0x37DCDC` | `06ac40b9` | `ldr w6,[x0,#0xac]` | w6=P+0xAC |
| `0x37DCE0` | `210040b9` | `ldr w1,[x1]` | w1=`*0x1_0FA3B424` |
| `0x37DCE4/E8` | `df00016b`/`60090054` | `cmp w6,w1; b.eq 0x37DE14` | **相等即跳过** |
| `0x37DD1C` | `056c40b9` | `ldr w5,[x0,#0x6c]` | 键=P+0x6C |
| `0x37DD20–5C` | — | 从 head 回扫 16 槽，`[slot+4]==w5` | 找槽（无 byte0 检查） |
| `0x37DD78` | `060000b9` | `str w6,[x0]` | **dedup ← P+0xAC** |
| `0x37DDCC/D0` | `a06e40b9`/`800600b9` | `ldr w0,[x21,#0x6c]; str w0,[x20,#4]` | slot+4 ← P+0x6C |
| `0x37DDD4/D8` | — | memcpy slot+0x61D0 ← P, 0x3498 | 快照 |
| `0x37DDF4/F8` | `20008052`/`80020039` | `mov w0,#1; strb w0,[x20]` | **byte0 ← 1** |

- 调用条件（`0x376940`）：`0x376FF0 ldr x0,[Punit]; 0x376FF4 cbz x0; 0x376FF8 ldr x1,[x0,#0xa0]; 0x376FFC cbz x1,0x377C10; 0x377C10..18 ldr w1,[ctx+0x38]; bl 0x37DCD0`。
- **commit 不检查槽 `byte0`**；直接覆盖 `slot+4` 并置 1。

### 2.3 push/建槽：`0x37D5C0`（arr2 build→push）与 S3 现场

- 入口 `0x37D66C bl 0x27F730`；`0x37D670 tst w0,#0xff; b.ne 0x37D3718`（非 0：清 flag2 后整段返回，不 advance/build/push）。
- `0x37D684 ldrb w0,[cam+0xcdd]; cbz 0x37D36b8`：仅 CDD≠0 时 `0x37D368C-0x37D36B4` 做 `cur=next; next=(next+1)&7`（cur 指针 `[0x37D980]`，next `[0x37D988]`）。
- `0x37D3730–0x37D3868` 建 **arr2[next]**：`0x37D3734` 取 next、`madd` 到 arr2（`0x37D998`=`0x1_0FDFBE30`）；`0x37D37F0 ldr w0,[x22,#0xcc0]; 0x37D37F4 str w0,[x21,#0x6c]`（**键**）；`0x37D37F8/FC` 写 `+0x70=cam+0xCC4`；其余 `+0x68/+0x6A/+0x58/+0x78/+0x84/+0x8C/+0x8A/+0x8E/+0x90/+0x93/+0x94/+0x95`。
- `0x37D379C cbnz w0,0x37D386c`：CDD≠0 → **push**；否则可经 `[frame_slot+0x130]!=0` 只 build 不 push、不 advance。
- `0x37D386C` push：`0x37D3878 w21=byte[cur]`（cur 指针 `0x37D980`）；`0x37D38F4 ldr w3,[arr2[cur]+0x6c]`；`0x37D3900–0x37D3918 head=(head+1)&15`（head 指针 `0x37D9C0`）；`0x37D3930 strb wzr,[ring+head*0x96B8]`；`0x37D3934 str w3,[slot+4]`。
- **S3 两处关键采样点**：`0x37D7F4`（build 写字，x21=arr2[next]，w0=key）与 `0x37D86C`（push 入口，arr2[cur]+0x6C）。S3 的 `push_n` 若可信，则说明**每次 `0x37D5C0` 调用平均写 1 个键、推 1 个槽**；但键环/元数据矛盾（§1.2）使其只能当量级参考。

### 2.4 prep / 回调 / 快照 / promote

- **`0x37D9E0` prep**（caller `0x3465D4`，在 `0x3465C0` 内）：`0x37D39E4/8` 取 cur（literal `0x37DA28`=`0x1_15C8898D`）；`0x37D39F0 bl 0x38A160` 得 BF；`0x37D3A08 strb w0,[arr2[cur]+0x74]`；`0x37D3A0C strb wzr,[+0x92]`；`0x37D3A18 stp xzr,xzr,[+0x98]`（+0x98/+0xA0=0）；返回 x0=arr2[cur]。**不写 +0x6C、+0xAC**。
- **回调 A `0x3796D0`**：`0x3796D8 ldr w1,[x1]; 0x3796DC cbz w1,0x3796E4`（冷路径）；热路径直接 ret，**不 snapshot、不写 Punit[8]**。冷体 `0x3796F4 bl 0x37DC50` → lock → `0x379708 str x19,[Punit,#8]` → unlock。
- **`0x37DC50` 快照**：`0x37DC60–70` +0xB0←PD_CTX+0xAEAC（0x30D8）；`0x37DC74–88` +0x3188←PD_CTX+0xDF86（0x30B）；`0x37DC94` +0xA8←PD_CTX+0xDF84；`0x37DC9C ldr w0,[x19,#8]; 0x37DCA0 str w0,[x20,#0xac]`（**+0xAC←PD_CTX+8**）。**不写 +0x6C**。
- **promote（`0x376940`）**：`0x376FCC ldr x2,[Punit]; 0x376FD0 ldr x1,[x2,#8]; 0x376FD4 str x1,[x2]`（`Punit[0]=Punit[8]`）。
- **查询参数**：`0x3893E0` 取 Punit literal `0x389EF0`；`0x3893E8 ldr x22,[x0]`；`0x389538 mov x0,x22; 0x38953C bl 0x37DE40; 0x389540/44 str x0,[status+0xC0]`。pathB `0x38A030/34` 同取 `Punit[0]`→`0x38A060/64/68`。
- **`cam+0xCC4` 不是帧计数**：`0x37D36bc` 读 `cam+0xCC4` → `bl 0x836AE0`；`0x836AE0` 做 `cmp w0,#7; b.hi; and w1,w0,#7; umaddl` 取 8 槽表（`0x116E5B2A8+idx*0x2C0`）。30p S1 采到 0、60p 采到 4，S3 两轮都 4，说明它是 0..7 的**表索引**，不是单调帧号。

---

## 3. 回答 Q1：H3 的精确机制与“870/863/7”和“dedup_skip 76.4%”

### 3.1 触发链（◆ 结构 + ◇ 时序）

以 60p 末次查询（S1/S2 last）为例：

1. `P_obj=arr2[2]`（`0x10FE02760`）；`P+0x6C = 0x741(1857)`；`P+0xAC = 0x181(385)`；`P+0xA0=0`。
2. 查询前，commit 已为该 AC 写过 dedup：`dedup=*0x1_0FA3B424=0x181`，且 **`dedup_eq=994/994`** → 每次 `0x37DE40` 查询时，该 P_obj 的 AC 都已在之前被 commit 过。
3. `0x37DE40` 用 `key=0x741` 从 `head=5` 回扫：槽 5、槽 4 的 `+4 ≠ 0x741`；**槽 3（`0x10FD7E240`）`+4=0x741`**，但 `byte0=0` → `0x37DEB0 csel` 令 `x0=0` 返回。**只落后 head 2 次 push**。
4. 该 AC 的 commit 发生在**槽 3 被 push 之前**：否则 commit（无 byte0 检查）会选中槽 3 并置 `byte0=1`；而 S5 的 536 次 commit 全部 `prev0=0`，说明 commit 确实总把首个同键槽从 0 写 1。此后所有 `P+0xAC=385` 的 commit 调用在 `0x37DCE8` 被 dedup 跳过，槽 3 永远为 0。
5. 为什么槽 3 的键是“新”的：S1 采样 `cam+0xCC0=0x744`，`key=0x741` 仅滞后 3；S3 末相同步 `key=0x597` vs `cc0=0x59b` 滞后 4；30p 对应 2 / 4。⇒ 键是建槽→push 流水的正常滞后，**槽 3 是 commit 之后 push 的新槽**。
6. 若该新槽与 committed 槽**同键** → 扫描在槽 3 提前命中 `byte0=0` 并返回 0（H3 字面义）；若 `P_obj+0x6C` 在 commit 后被 rebuild 成新键（旧 committed 槽是旧键）→ 槽 3 是新键的未提交槽（H5 键漂移）。两者对 `0x37DE40` 输出完全等价；**现有 S3 数据不能区分**（§1.2）。

### 3.2 “870 hit / 863 invalid / 7 valid”怎么读

- `hit=870`（87.5%）：`P_obj+0x6C` 在环里能找到同键槽 → 键已 push（否掉 H2/H4 的“键未入环”为主因）。
- `invalid=863`（占 hit 99.2%）：首匹配槽 `byte0==0` → 该键的最新槽未 commit（或同键新槽遮蔽已 commit 槽）。
- `valid=7`（占 hit 0.8%）：查询时首匹配槽恰好是已 commit 槽；**与 mini3 的“P_ring 非 0 = 7/1145”数量吻合**（两次独立上机、同 probe 结构），可信。
- `miss=124`（12.5%）：环里无该键 → 键尚未 push、或该键已被 >16 次 push 覆盖（H4 只解释这一块）。
- **对照 30p**：`hit=563, valid=563, invalid=0, miss=0`。同样的 `dedup_eq=100%`、同样的 `P+0xAC`/`dedup` 逻辑、同样的 `ok=snap`，但每次查询都命中已 commit 槽 → **问题不在 `0x37DE40` 或 commit 的固定逻辑，而在“commit 之后到查询之间键/槽发生了变化”的时序**。

### 3.3 与 `dedup_skip=76.4%` 的关系（◆ 算术）

- S4 共 2268 次调用：`pzero=0`、`a0nz=0`、`att=2268`；`dedup_skip=1732`（76.37%）；`pass=536`；S5 `ok=536`；S6 `snap=536`。
- 恒等式：`pass(=ok=snap) = att − dedup_skip`；`dedup_skip = call − snap`。30p：`2058−1400=658`（31.97%）。
- 物理含义：每条 P_obj 在其 AC 被 snapshot 更新后，commit 只在下一轮 `0x376940` 成功一次；同一 AC 的其余 3.23 次（60p）重复调用在 `0x37DCE8` 被跳过。
- 因此：**dedup 跳过不是“槽未 commit”的直接充分原因，但它是“commit 之后新键/新同键槽永远不被 commit”的锁**。`P+0xAC` 与 `PD_CTX+8` 同步推进（§4），dedup 本身没有“陈旧”。

---

## 4. 回答 Q3：`P+0xAC` vs `PD_CTX+8`、`0x1_0FA3B424` 的写者与去重语义

| 字段 | 地址 | 写者/时机 | 读数（60p / 30p） |
|---|---|---|---|
| `PD_CTX+8` | `0x1_15C22500 + idx*0xE2B8 + 8`（60p idx=5→`0x1_15C69298`；30p idx=2→`0x1_15C3EA70`） | **app 外**完成侧；app 内无直接 store（◆ 全镜像扫描/§119.24） | 60p 1→537（536 snap，0 same）；30p 1→1402（1400 snap，0 same） |
| `P+0xAC` | `P_obj+0xAC` | 仅 `0x37DC50`（`0x37DC9C/A0 ldr w0,[src,#8]; str w0,[dst,#0xac]`）；P_obj 为 arr2 槽 | S1 末 385==dedup；S4 末 537==dedup；30p 1121/1402 |
| `*0x1_0FA3B424`（dedup） | `0x1_0FA3B424` / PA `0x4_0FA3B424` | 仅 commit `0x37DD78` 写 `=P+0xAC`；`0x37DCD8` 读；初始 0 | 60p 末 537；30p 末 1402 |
| `f40`（重复帧门，非 dedup） | `0x1_0FA3B430` / PA `0x4_0FA3B430` | `0x38AA10`：`[0x38AA48]=Punit`，取 `P+0xAC`（P 空则 `0xFFFFFFFF`）→ 写 `[0x38AA50]=f40`，清 `status+0xBE`；另 `0x389B0C` 写 `f40=P+0xAC` | 与 `0x37DCE8` 无关；w20 门 `0x389688` 读 |

**结论（◆/◇）**：
1. `P+0xAC` 不是陈旧字段：S6 显示 `PD_CTX+8` 严格 1→537/1→1402 推进、零 same；S4 每次 pass 的 commit 都对应一个新 AC（`ok=snap`）。所谓“dedup 反复相等（76.4% 跳）”是**同一 P_obj/AC 上重复调用**：60p 每 AC 4.23 次 commit 调用（1 过 3.23 跳），30p 每 AC 1.47 次（1 过 0.47 跳）。`1 − snap/call` 精确等于 `dedup_skip/att`。
2. `P+0xAC` 只在 snapshot 时更新；`P+0x6C` 只在 `0x37D5C0` build 时更新（`0x37D7F4`）。**两字段更新时机不同、无原子配对**：AC 是“上一个完成帧”的，key 可以是“当前 build/上次 build”的。
3. dedup 相等**间接导致槽未 commit**：当 P_obj 的 AC 未变而 key（或同键新槽）在其后出现时，`0x37DCE8` 仍然跳过；因此新 key/新槽永远不会被置 `byte0=1`。要修这一点，必须让“已 commit 判定”含 key（或避免同 AC 内 key 变化/同键新槽），见 §6。
4. 若 poke `P+0xAC` 或 `PD_CTX+8`，还会牵动 `f40` 重复帧门（`f40==P+0xAC` → `w20=0`，`0x389684/0x389950`）和外部完成侧覆盖，**不能作为修法**。

---

## 5. 回答 Q4：30p 为什么 P_ring 非 0、60p 卡

### 5.1 30p 实测（mini4 30p，同 probe；◆）

- 30p 30P_CONTROL_OK 判定：`s2 hit=563, valid=563, invalid=0, miss=0`；`s5 ok=1400=snap=1400`；`s6 src8 1→1402`；`dedup_skip=658/2058=32.0%`。
- 旧 30p 旁证：r5 clean 30p `W20A n=445, w20_nz=440`；r4 30p `W20B` 末 `SC0=环槽5, w20=1`；W20A 首次 `SC0=环槽13`。⇒ 30p 的 P_ring 在稳态大多数拍非 0，与 mini4 30p `valid=563/563` 一致。
- 旧 60p（SDM18 前）：E4 `ring_hit=2, valid=1`，末次 `slot=环槽5, key=0x5A4(1444), slot0=0`，同时 `snap=472, src8=473, dst=arr2[7], dst_ac=465`；r4 60p `0x389390=2`、首环槽13→次 0。⇒ **60p 在 SDM18 之前已是同样失败模式**；SDM18 只是让 state18/`0x389390` 从 2 次变为 1148 次（mini3），使 `P_ring=0` 的稳态暴露。

### 5.2 30p 与 60p 的可测差别（◆ 计数器 / ◇ 因果）

| 差别点 | 60p | 30p | 影响 |
|---|---:|---:|---|
| 每 snapshot 的 push（S3/S6） | **6.73** | **2.33** | 60p 每个 AC 窗口内 push 更多 → 同键新槽/槽重建更多 |
| 每 snapshot 的查询（S1/S6） | **1.85** | **0.40** | 60p 每 AC 窗口有近 2 次查询（多在 commit 之后）；30p 平均 2.5 个 snapshot 才有 1 次查询 |
| 每 snapshot 的 commit 调用（S4/S6） | 4.23 | 1.47 | dedup_skip 76.4% vs 32.0%（精确等于 1−snap/call） |
| ok/snapshot | 1.00 | 1.00 | 两模式都是“每 snapshot 恰好 1 次成功 commit” |
| S1 `dedup_eq` | 994/994 | 563/563 | 查询时 AC 都已 committed |
| S2 hit/valid/invalid/miss | 870/7/863/124 | 563/563/0/0 | 60p 命中新槽 byte0=0；30p 命中已提交槽 |
| S2 末匹配槽相对 head | 槽3，head5（落后 2 推） | 槽1，head2（落后 1 推） | 30p 最新同键槽已 commit；60p 最新同键槽未 commit |
| S5 末 ok 槽相对 head | 槽12，head14（落后 2 推） | 槽10，head12（落后 2 推） | commit 可在 key 已非最新后匹配旧槽 |
| key−AC（S1/S4 末） | 1472 / 1474 | 541 / 542 | 两模式都≈1:1（◇，§1.3） |
| `cam+0xCC4` | 4（S3 也 4） | 0（S3 4） | 0..7 表索引，非率 |
| S3 键环异常 | 有（§1.2） | 有（§1.2） | probe 问题，非模式差别 |
| `cam+0xCDD`/flag2/P+A0 | 末 0/0/0；cdd_nz 99.7% | 末 0/0/0；cdd_nz 99.5% | 不是 60p 特定停摆 |

### 5.3 静态推断的 30p/60p 差别点（哪些能解释、哪些不能）

1. **环函数与 w20 门都不读 rate/eSM/SDM（◆）**：`0x37D5C0/0x37DCD0/0x37DE40/0x37DC50/0x37D9E0` 内无 rate/eSM/SDM 读；`0x388F60` 也不读。因此不存在“60p 专属环分支”，差异只能来自**外部节奏/时序**（push 速率、snapshot/commit 速率、查询相位、键源 `cam+0xCC0` 与 `PD_CTX+8` 的关系）。
2. **30p 每 snapshot 只 2.33 次 push、0.40 次查询**：从 commit 到下一次查询之间推的槽少、查询稀疏；即便同键重复，数量也少（且查询更可能落在 commit 同轮），首匹配容易落在已 commit 槽。60p 每 snapshot 6.73 推、1.85 查：commit 之后大量同键/新键槽 + 高频查询，首匹配几乎必落未 commit 槽。
3. **SDM18+0x8E 不是原因**：E4/r4（SDM18 前）已是 60p 环链失败；补丁只抬 state18/0x389390 调用数。30p 对照本轮**未装 SDM18**（按 plan），其 0x389390/查询仍能到 563 次；因此不能把差别归给补丁。
4. **D64/BF/`0x83C110`（`0x388F60` 门）不是 P_ring 差别的直接原因**：它们只决定 98 能否进 3；mini3 已证 60p 稳态 1128 次 `S98=3`（越过该门），环链代码不读 D64/BF。**顺带：任务里的“D65”未在镜像/读数/文档中找到对应符号；按 `cam+0xD64`/`0x388F60` 门理解**（若有其它出处请指出）。
5. **不是“30p 键序列格式不同”**：两模式键值都在 ~1200–2000；key−AC 常数都≈1:1、只是常数偏移不同；S1/S3 的 lag 2–4 一致。
6. **不是 w20/98 自锁解释**：30p `w20_nz=440/445` 的反证已证 P_ring 非 0；60p `w20_nz=0` 且 98 已到 3（mini3）→ 唯一持续杀门是 `P_ring==0`（`0x389670`）。本报告把 `P_ring=0` 的原因落到环链时序。
7. **本轮 30p 每 snapshot 的 commit/ok=1.47/1.00，60p=4.23/1.00**：60p 的 commit 调用是 30p 的 2.9 倍/每 snapshot（因为每 snapshot 的 `0x376940` 调用更多，而 snapshot 更稀）。这既造成 76.4% dedup 跳，也意味着 60p 每个 AC 窗口的“commit 之后的注入”更多。

**一句话**：**30p 不是跑在不同环代码上，而是“每 snapshot 只 2.33 推/0.40 查、commit 稀疏（1.47 次/snap）”，commit 之后的同键/新键槽少且查询少；60p 变成 6.73 推/1.85 查/4.23 commit 每 snapshot，1 次成功 commit 之后槽继续被推、被查询，dedup 又把后续 commit 全锁掉 → 首匹配 99% 落在 `byte0=0`。**（◇ 因果；mini5 §7 定 H3/H5 与 0x27F730/30p 同测。）

---

## 6. 回答 Q5：修法候选（单变量/补丁/方向；哪些不能 poke）

> 红线：不写 NAND/loader1/program#0/compress_pr；真机运行时补丁需 EL3 写桩/代码 cave，本机无软件救援。以下为离线候选与诊断价值排序，**未执行任何 poke/补丁**。

| # | 候选 | 地址/改法 | 检验/预期 | 风险/副作用 | 判定 |
|---:|---|---|---|---|---|
| **①** | **dedup 一次性诊断**（H1 类） | poke `0x4_0FA3B424`（u32，PA）为 ≠ 当前 `P+0xAC`（如 `0xFFFFFFFF`）；先读原值、核对 PA/4B 对齐、写后回读 | 下一次 `0x37DCD0` 在 `0x37DCE4` 不再 `b.eq`；若当前 P_obj 键在环（hit），commit 扫到 head 侧首匹配槽（例：环槽3/key 0x741）并置 `byte0=1` → 随后 `0x37DE40` 应返回该槽（P_ring 非 0），`w20`/`98` 可观察是否推进 | **中**：低地址共享 DRAM（历史 PA 写错重启）；仅一次有效（commit 立刻把 dedup 写回 `P+0xAC`）；只证明“dedup 锁”与“槽可被 commit”，**不是持久修复**；若当前键不在环则无效果 | 仅诊断；**不是修法** |
| **②** | **让 commit 的 dedup 键包含 key**（H5 键漂移类） | 代码改 `0x37DCE4` 附近：存 `dedup` 同时存 `dedup_key`（可放 `0x1_0FA3B428` 空缺 u32，需确认无引用），仅当 `P+0xAC==dedup && P+0x6C==dedup_key` 才跳；否则允许 commit | AC 不变但 key 漂移时，新键仍能 re-commit → 新槽可置 1；S4 pass 会 >snap，`prev0_nz` 可能出现 | 代码补丁（cave/EL3），不可逆风险；需处理 `0x1_0FA3B428` 是否被外部使用；若 H3 同键重复则不生效（key 仍等于 dedup_key） | 若 H5 成立才有效；方向性候选 |
| **②'** | **对齐 push/commit 键序（根因）** | ① 在 `0x37D5C0` build（`0x37D7F4`）时，若 `x21==Punit[0]` 或 `==Punit[8]` 或仍在回调表/描述符引用中，则不覆盖 `+0x6C`（或将该槽判为“live”延迟复用）；② 或扩大 arr2/延长 8 槽环周期；③ 或 `0x37DC50` 快照时把 `P+0x6C` 另存稳定字段，`0x37DCD0`/`0x37DE40`/`0x37DED0` 改用该字段 | 若 H5：P_obj 的 key 不再漂移；若 H3（同键重推）：需配合 dedup 键含 key 或禁止同 AC 内同键再推 | 均需代码补丁；改 arr2 结构/引用计数影响大；改 `cam+0xCC0/0xCC4` 无效且多读者（不可） | 根因方向，需 mini5 定位 H3/H5 后选 |
| **③** | **让 `0x37DE40` 跳过 `byte0==0` 继续找同键槽** | 改 `0x37DEA8–0x37DEB0`：`byte0==0` 时不立即返回 0，继续回扫；`0x37DED0`（`0x37DF30–38`）同改 | **只对 H3（存在更早同键有效槽）有效**；对 H5（无有效同键槽）无效，仍返 0；若旧槽有效但 payload 来自旧帧，会返回旧槽 | 高：`0x381D90`/`0x381A50`/`0x381C20` 会拿到旧槽；`0x37DED0` 也要改；代码补丁；语义改为“可回退旧同键槽” | 若确认 H3 可考虑；**不能单靠它** |
| **④** | **不改环链，走 h1v3**（项目最终口径） | 60p 改用 h=1 全宽读出 + PD（S9/S1M2E 同型，§119.45.10）；SDM18 仅诊断 | 绕开 60p FULL h=2 相位丢失；环链不再是主路径 | 硬件/模式级方案，不是单变量 poke；需按 824/h1v3 流程 | 长期方向 |
| **⑤** | **降低查询/提交/推送节奏、改 30p 式时序** | 无安全单变量；`0x37D5C0` 入口 `0x27F730`/`cam+0xCDD` 是外部闸，不可控 | 仅理论 | `cam+0xCDD` 多读者、`0x27F730` 未展开；不可 poke | 不推荐 |
| **⑥** | **改 `cam+0xCC0/0xCC4` 或 `P+0x6C`/`P+0xAC`** | poke `P+0x6C` 成已有效环槽 key（u136 P2）可瞬时验证 `0x37DE40`；poke `P+0xAC` 可打破 dedup | 仅瞬时诊断；P_obj 逐帧变、外部/快照随时覆盖 | `cam+0xCC0/CC4` 多读者（`0x37D5C0`/`0x836AE0` 等）；`P+0xAC` 牵动 f40/重复帧门；`P+0x6C` 只影响单帧 | 不推荐为修法 |
| — | **明确不能 poke** | `status+0xC0`（每拍 `0x389544` 重算；伪造指针会给 `0x381D90`）；`cam+0xCDD`（多读者）；`cam+0xCC0/CC4`；`PD_CTX+8`（外部覆盖/多读者）；`P+0xAC`（快照覆盖+重复帧门）；环槽 payload（消费危险）；`0x1_0FA3B430` f40（重复帧门）；代码补丁（无安全 cave/回滚） | — | — | 禁止 |

**建议顺序**：**先 mini5（下节）判 H3 vs H5 + 修 S3** → 再决定 ②/②'/③；**不要先 poke**。若必须一次会话内验证链路，首选 ①（`0x4_0FA3B424`）且严格核对 PA/对齐/回读，预期只得到一次性证据。

---

## 7. 回答 Q6：mini5 站点建议（≤6 站 + 0 站只读）

> 目标：一次分死 **(a) H3 同键重复遮蔽 vs (b) H5 P_obj 键漂移**，并解释 `push/commit/query/snapshot` 节奏与 `0x27F730`；同包跑 60p 与 30p（各自冷启动）。**必须修 S3**（§7.3）。

### 7.1 6 站（建议）

| # | 站点/file（PA） | 采什么（最小高信息集） | 判据 |
|---:|---|---|---|
| **M1** | **`0x37D7F4`**（`0x37D5C0` 建槽键写；PA `0x4_1CDB37F4`；stock `a06e00b9 str w0,[x21,#0x6c]`，replay 本字） | `build_n`；`live_pobj_rebuild_n`（x21==Punit[0]）；`live_p8_rebuild_n`（x21==Punit[8]）；`key_changed_n`（旧 `[x21+0x6c]` != 新 w0）；last `{slot=x21, old_key, new_key, cam_cc0(x22+0xcc0), cam_cc4, cur/next, Punit0, Punit8}` | 若 `key_changed_n` 高且 `live_pobj_rebuild_n>0` → **H5 键漂移**成立；若 live 重建时 old==new（同键）→ 同键重推，配合 M6 |
| **M2** | **`0x37D9F0`**（`0x37D9E0` prep 内，`bl 0x38A160`；PA `0x4_1CDB39F0`，replay `bl 0x1cdc0160`）或 `0x37D9E0` 入口（重放 `stp`） | `prep_n`；last `{cur(x19), arr2[cur], slot_key=[arr2+0x6c], cam_cc0/cc4, Punit0, Punit8}`；`prep_slot==Punit0/P8` 计数 | 与 M3 的 snapshot `dst_key` 对照，测 prep→snapshot 之间槽键是否已变（H5 前置）；测 `0x37D9E0` 是否碰 `+0x6C`（代码已证不碰，作审计） |
| **M3** | **`0x37DC50`**（快照入口；PA `0x4_1CDB3C50`，沿用 S6 站） | `snap_n`；`src+8` changes/inc/same；last `{src, dst, dst_key=[dst+0x6c]}`；**并保存一条“最近 snapshot 记录” `{AC=src+8, dst_key, dst}` 到 cave** 供 M4/M5/M6 比对 | `dst_key` 与 M4/M5 的 commit/query key 比对：等=未漂移，不等=键漂移（H5） |
| **M4** | **`0x37DCD0`**（commit 入口；PA `0x4_1CDB3CD0`，沿用 S4 站） | 沿用 `call/pzero/att/dedup_skip/a0nz`；新增 `commit_key_eq_snap_key_n`（`P+0x6C` vs 最近 snap `dst_key`，且 `P+0xAC==snap AC`）与 `neq_n`；last `{P_obj, P+0xAC, P+0x6C, snap_AC, snap_key, dedup, head}` | 若 commit 时 key 已≠snap_key → 键在 snapshot→commit 间漂移（H5）；若等且 commit 成功而查询 seeing byte0=0 → 查询时已被更新槽遮蔽（H3/after-commit push） |
| **M5** | **`0x37DE44`**（P_obj 查询入口；PA `0x4_1CDB3E44`，沿用 S1 站） | 沿用 `n/dedup_eq/cdd_nz` 与 last `{P_obj, key, P+AC, cam_cc0, cam_cc4, head, cdd, flag2}`；新增 `query_key_eq_snap_key_n/neq_n`（同上与最近 snap 比对）；可选 `key_lag=cam_cc0−key` 分桶（0,1,2,3,4,>4） | `query_key_neq_snap` 高 → 键在 snapshot→query 间漂移（H5）；`eq` 高但 S2 invalid 高 → 同键新槽遮蔽（H3）或 commit 未覆盖到该槽 |
| **M6** | **`0x37DEB0`**（匹配结果块；PA `0x4_1CDB3EB0`，沿用 S2 站） | 沿用 `hit/valid/invalid` 计数与 last `{slot,key,slot0,slot4,head}`；**新增同键多重性扫描**：用 `w7=key`、head、ring base 扫 16 槽，统计 `multi_same_key_n`（除首匹配外同键槽数）、`other_valid_same_key_n`（同键且 byte0!=0 的槽数）、`first_is_headmost_n` | **决定性**：`multi>0 && other_valid>0` → **H3 同键重复/遮蔽**（存在有效旧同键槽）；`multi==0`（仅这一个未提交槽）或 `other_valid==0` → **H5 键漂移**（查到的键只有这一个新槽） |

- **可选第 7 站/合并**：`0x37D5C0` 入口或 `0x37D670`（`bl 0x27F730` 返回后 `tst w0,#0xff`）计 `push_call_n/early_exit_n`，把 `push/snapshot` 与 `0x27F730` 盘清；若 6 站满，可先放在 M1 的 `build_n` 与 `0x27F730` 二选一（M1 对 H3/H5 更关键）。
- **相机参数**：在 60p 与 30p 各自冷启动跑同一包；记录录制起止时间/帧数（若能从 `PD_CTX+8` 或外部日志得到），避免 30p 录制时长不同污染 `0x376940` 频率解释。
- **S2 标志重放**：M6 是标志消费者（`csel` 消费 `cmp w1,#0`），cave body 末尾必须重放 `cmp w1,#0`（沿用 mini4 审计规则）；加同键扫描循环时注意不要在 csel 前破坏 NZCV，最好扫描放在 `cmp` 之前，最后由 cmp 重设标志。

### 7.2 0 站只读（强烈建议；直接看“环里到底有几个同键槽/哪些有效”）

录制后电源周期（不拔电池）进服务模式，读：
1. **16 槽环**：`0x4_0FD61E18 + i*0x96B8` 每槽读 `byte0`（+0）、`byte1`（+1 槽号）、`u32[+4]`（key）、`u32[+0x61CC]`（commit 时写入的帧号/ctx+0x38）。共 16 组小读；判断是否存在**多个同 key 槽**、哪些 `byte0=1`。
2. `0x4_15C8898C`（head）、`0x4_15C8898D/8E`（cur/next）、`0x4_15C87078/79`（flag2/init）。
3. `0x4_15C21A70`→P_obj，读 `P+0x6C/+0xAC/+0xA0`；`0x4_0FA3B424`(dedup)、`0x4_0FA3B430`(f40)；`cam+0xCC0/CC4/CDD/CDC`（`0x4_172BD0A0/A4/BD/BC`）；`status+0xC0`（`0x4_15C89498`）。
4. 若上机条件允许，读 `0x4_1A017800` 的 512B 洞（现有 `--raw` 已做），并特别对比 `S3` 两行。

### 7.3 S3 修正（mini5 必须）

- 现有 S3 的 keyring 与 `last_key` 自相矛盾（§1.2），**不要再把 `repeat_key=false` 当证据**。
- 最小改法：**删掉 16-key 环**，改存：`push_n`、`last_key`、`prev_push_key`、`same_as_prev_n`（新 key==上次 key 次数）、`key_changed_n`、`last_head_before/cdd/cur/cc0/cc4`；并用 `cinc`/原子读改写或单写者假设重审（`ldr/add/str` 并发下丢更新）。
- 若要保留 16 槽对应：用**硬件 head 作索引**（`key_by_slot[(head_before+1)&15]=key`），使 key 环与硬件槽一一对应；写后回读校验。
- 同时加 `0x37D5C0` 入口/`0x27F730` 计数（可并到 M1 或单独 1 站），确认 `push_n` 是否含录制前 push。

### 7.4 判读树（mini5 回来直接套）

1. **M1 `live_pobj_rebuild_n>0` 且 `key_changed_n>0`** → **H5 键漂移**（P_obj 槽在 snapshot/commit 后被重建，AC 不变）；看 M4 `commit_key_eq_snap_key` 与 M5 `query_key_eq_snap_key` 定量；修法方向 ②/②'，不是 ③。
2. **M6 `multi_same_key_n>0 && other_valid_same_key_n>0`，且 M4/M5 key==snap_key 占多数** → **H3 同键重复遮蔽**（存在旧同键有效槽被新槽挡住）；修法方向 ③（或 dedup 键含 key / 禁止同 AC 内同键重推）。
3. **M6 `multi_same_key_n==0` 或 `other_valid==0`，且 M5 `neq_snap` 高** → **H5**；③ 无效。
4. **M2/M3/M4/M5 的 key 始终 ==snap_key，但 S2 invalid 仍高** → commit 未命中/被 dedup 之外的路径挡住；查 `0x37DCD0` 内是否因 `P+0xA0`/其他条件跳过（本包 a0nz=0 已排除入口；查 0x37DD20-5C 是否匹配到别的槽/`0x37C400` 副作用）。
5. **30p 对照**：同包 30p 应 `valid≈hit`、`invalid≈0`、`miss≈0`；若 30p 也出现 invalid/miss 高，需检查 probe 安装或录制姿势，而不是 60p 结论。
6. **若 M1/M6 显示既有 live 重建、又有同键重复** → 两机制并存：以 `other_valid_same_key_n` 与 `key_changed_n` 比例分配；修法可先 ②（让 commit 追踪 key）再评估 ③。

---

## 8. 关键证据索引

| 主题 | 地址/文件 | 依据 |
|---|---|---|
| 查环逻辑 | `0x37DE40–0x37DEBC` | `cbz P`；key=`[P+0x6C]`；head=`0x1_15C8898C`；ring=`0x1_0FD61E18`；stride `0x96B8`；`0x37DEA8-B0` 首匹配 byte0==0→0 |
| 第二查环 | `0x37DED0–0x37DF44`；callers `0x381A84/0x381C6C` | 同 head/ring 字面量（`0x37DF48/50`）；同 byte0 规则；`0x381A50` 消费 `+0x7AEC/+0x30B8/+0x61D0/+0x6168`，`0x381C20` 消费 `+0x6278/+0x6260` |
| commit | `0x37DCD0–0x37DE14` | dedup `0x37DCE4/E8`；写 dedup `0x37DD78`；写 slot+4 `0x37DDD0`；置 byte0 `0x37DDF8`；无 byte0 检查 |
| 建槽/push | `0x37D5C0–0x37D950` | `0x37D66C bl 0x27F730`；`0x37D684` CDD 门；`0x37D368C` cur/next；`0x37D37F0/F4` key=cam+0xCC0；`0x37D379C` CDD 门；`0x37D386C` push；`0x37D3930/34` byte0=0/+4=key |
| prep | `0x37D9E0–0x37DA20` | `0x37D3A08` +0x74=BF；`0x37D3A0C` +0x92=0；`0x37D3A18` +0x98/+0xA0=0；不写 +0x6C/AC |
| 快照/回调 | `0x37DC50–0x37DCA8`；`0x3796D0/0x3796E4` | `0x37DC9C/A0` +0xAC←PD_CTX+8；`0x3796F4` bl 0x37DC50；`0x379708` Punit[8]=data |
| promote/查询参数 | `0x376FCC–0x376FD4`；`0x3893E0/3E8/538/53C/544`；`0x38A030/34/60/64/68` | 均用 `Punit[0]`（`0x1_15C21A70`） |
| cam+0xCC4 | `0x37D36BC`→`0x836AE0` | `0x836AE0` `cmp #7/and #7/0x2C0` 8 槽表索引，非帧号 |
| f40 | `0x38AA10`（`0x38AA48`=Punit，`0x38AA50`=f40） | f40=P+0xAC；清 status+0xBE；与 dedup 分离（`0x389B0C` 亦写） |
| 60p 读数 | `work/round11/mini4_read_60p.json` | S1–S6 全字段；verdict H3_SAME_KEY_SHADOW；warnings 2 条 |
| 30p 读数 | `work/round11/mini4_read_30p.json` | valid=563/563；ok=snap=1400；dedup_skip=658/2058；warnings 同型 |
| 旧 30p/60p | `r5read_30p_clean.json`（W20A 445/nz 440）；`r4_read_30p.json`（W20B 环槽5，w20=1）；`e4_read_v94.json`（hit2/valid1，slot0=0，snap472/src8 473） | 旁证 |
| 探针/构建 | `work/s9port/probe/v95mini4/`（build/disasm/README/NOTES） | 站点/字段/重放/审计；S3 字节 |
| 前序分析 | `pring_60p.md`(u136)、`p_and_98.md`(u109)、`s98_w20_60p.md`(u134)、443 §119.24/§119.28/§119.45 | 环链结构、w20/98 门、h1v3 口径 |

## 9. 限制与未决（诚实边界）

1. **S3 键环/元数据不可用（◆）**，两模式同型；因此“是否同键重复”当前无直接数据，H3 字面义 vs H5 键漂移仍待 mini5 M6/M1 定死。
2. **`cam+0xCC0` 的写者/单位 ○**：app 内无直接 store；由 `key−AC` 常数推断其与 `PD_CTX+8` 同源推进（◇），但 push 是否都同键、键推进是“每 snapshot”还是“每 push”，需 M1/M3/M4/M5 与 30p 同包数据确认。
3. **`0x27F730` 未展开**：它是 `0x37D5C0` 的独立早退门；本轮 mini4 未采，S3 `last_cdd=1` 不能排除早期/局部 `0x27F730` 非 0；mini5 建议顺带采。
4. **`0x376940` 内部两分支（`cam+0x2F32==1` → `0x3776F4`）未完全展开**：commit（`0x377C18`）与 state18 查询（`0x33AC40`→`0x389390`）是否同一分支/同一轮、以及 60p 下查询与 commit 的相位关系，需 mini5 在 `0x376940` 入口/`0x377C18`/`0x38953C` 做同轮配对，才能解释“查询为何几乎从不与成功 commit 同轮”。
5. **`dedup` 键含 key 的补丁地址 `0x1_0FA3B428`**：仅提出，未验证该 u32 是否被其它组件引用；改前须全镜像+RTOS 扫描。
6. **30p 录制时长/帧数未记录**：`mini4` 30p 的 snapshot=1400、push=3259、query=563 与 60p（536/3607/994）不是同一 snapshot 分母，故“每 snapshot”比值是计数比值（◆），但不能直接换算成绝对 Hz；建议 mini5 记录起止时间/帧数。
7. **未执行任何 poke/补丁/真机/模拟器操作**；临时脚本只在 `/tmp/u139/`；只写本文件。

---

*本文件只写 `work/round11/h3_shadow_60p.md`；其它文档/探针/设备未改。*
