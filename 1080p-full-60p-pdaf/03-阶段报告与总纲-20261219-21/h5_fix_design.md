# round11 · H5 修复设计：live P_obj 键漂移（`0x37D7F4` / `0x37DCE8` / `0x37DE40`）

> 2026-12-15｜**纯离线**：未连相机、未跑 stage/apply、未写 NAND、未改其它文档；只读 `work/compress_pr_app.bin`（capstone 5.0.7）+ Unicorn 离线验证；只写本文件；临时脚本 `/tmp/u141/`。
> 依据：`work/round11/h3_shadow_60p.md`（u139）、`mini5_read_60p_clean.json`（纯 60p 新读数）、`mini5_read_60p.json`（混合，旧）、`mini4_read_60p.json`、`mini4_read_30p.json`、`pring_60p.md`（u136）、`mini5_plan.md`、`work/s9port/probe/v95mini5/README_v95mini5.md`、`443` §119.24/§119.25/§119.45。
> 地址口径：**file** = `work/compress_pr_app.bin` 文件偏移；**VA = file + `0x1_1CA36000`**；**PA = VA + `0x3_00000000`**。
> 证据等级：**◆** 已证实（逐指令/字面量/读数直算/Unicorn 复现）｜**◇** 强推断（控制流+读数，未单点动态证实）｜**○** 待证（现有读数不能唯一确定，给出验证法）。

---

## 0. 一页纸结论（先看这里）

1. **H5 机制成立且已由 mini5 clean 读数坐实（◆）**：60p 下 `Punit[0]`（live P_obj）指向 8 槽 `arr2` 的一个槽；`0x37D5C0` 每次调用按 `cur/next` 轮转并重写 `arr2[next]+0x6C = cam+0xCC0`（`0x37D7F4`）。60p 的建槽/快照节拍约 **7.2 次/snapshot**（`2903/403`；mini4 60p `3607/536=6.73`），`arr2` 只有 8 槽，约 1.1–1.2 个 snapshot 就绕一圈，因此在 snapshot→query 之间 live P_obj 槽几乎必被重建：**M1 `live_pobj_rebuild=213`（占 403 snapshots 的 52.9%）、`key_changed=213/213`、`same_as_prev=0`**；**M5 `pobj_eq_snapdst=875/875`（100%）而 `key_neq_snap=868/875=99.2%`**；**M6 `hit=766 / invalid=759（99.1% hits）/ valid=7 / miss=109 / other_valid=0`**。
2. **为什么 query 返回 0 而不是“没找到”（◆）**：commit 先于 query、在同一个 `0x376940` 调用内执行（`0x377C18 bl 0x37DCD0`，随后 `0x33AC40` 状态机 → `0x33C444` → `0x389390` → `0x38953C bl 0x37DE40`）。commit 的 dedup **只比 `P+0xAC`（AC）**：`0x37DCE4/E8 cmp w6,w1; b.eq 0x37DE14`。同一 AC 的后续 commit 全部被跳过（mini5 60p `dedup_skip=1729/2132=81.1%`；`pass=403=snap`）。AC 不变、`P+0x6C` 已漂移成新键时，新键槽只会被 push 成 `byte0=0`；query 从 head 回扫先命中这个新键 `byte0=0` 槽就立即返回 0，不会去管旧键的有效槽；旧键的已 commit 槽与当前 `P+0x6C` 不同键，也查不到。
3. **最推荐、单变量、4B 可 stage 的修法 = 方案 C-simple**：把 `0x37DCE8` 的 `b.eq 0x37DE14`（`60 09 00 54`，word `0x54000960`）改成 **NOP（`1f 20 03 d5`，word `0xD503201F`）**，即不再让 AC-only dedup 跳过 commit。文件偏移 `0x37DCE8` / VA `0x1_1CDB3CE8` / PA `0x4_1CDB3CE8`，1 desc 可 stage。Unicorn 已对真实 commit 验证：stock 下 `dedup==P+0xAC` 早退、槽 `byte0` 保持 0；NOP 后 commit 继续扫描、命中 head 槽并置 `byte0=1`（key miss 时仍不改）。**预测**：M6 `valid` 从 7 升向 `hit≈766`、`invalid` 从 759 降到 ≈0、`P_ring` 非 0 比例从 0.8% 升到 ≈87%（受 query 调用点影响，保守 ≥50%），w20 的 `P_ring==0` 杀门（mini3 1141/1148=99.4%）应解除。
4. **次选**：**C2'**（cave 版“AC 相等时先查环：当前 key 已有 valid 槽才跳过，否则允许 commit”，不占新全局、避免 NOP 的无谓重复 commit）；**A3**（只读侧修复：`0x37DE40` 先按 key 查，miss/首匹配 `byte0=0` 时回退按 **slot payload 内 AC** 查 valid 槽，cave 版）。**不建议首试**：B（只保 live 槽 key，会把 H5 变成 stale-key 重推/H3 遮蔽，且不解决 8 槽复用）；D（确认无效）；A 的“快照 key”路线（固件没有落盘字段）。
5. **重要更正（◆）**：
   - h3 §6 ② 提议的 `dedup_key` 位置 **`0x1_0FA3B428` 不是空闲**：file `0x382FE0` 这个字面量被 `0x382E84` 引用（`ldr x0,[x21,#0xfe0]` 后读 `[x0]` 与 `w20` 比较）；紧邻的 `0x1_0FA3B42C` 被 `0x388AA0/0x388AEC` 使用；`0x1_0FA3B410..` 是一组共享结构。**禁止**把 `0xFA3B428`/`0xFA3B42C` 当空闲 dedup_key。
   - h3 §1.3 的“`key ≈ AC + 常数`”只能作为**跨时 last 样本现象**，不能当推进定律：mini5 clean 的 M5 last（`P_AC=269, key=1636, cam_cc0=1640`，lag 4）与 M4 last（`P_AC=404, key=1774`）发生在不同时刻；而 M1 `same_as_prev=0` 说明 2903 次建槽 key 各不相同。key 的**精确推进速率仍是 ○**，见 §1.3 与 §4 的 mini6 站点；推荐修法 C 不依赖 key 与 AC 的 1:1 关系。
   - `0x37D7F4` 的键写只在 `cam+0xCDC!=0` 的 `0x37D7B4` 后段路径执行（主 build `0x37D730–0x37D79C` 不写 `+0x6C`）；M1 `build_n=2903` 即 CDC 非 0 次数。`cam+0xCDC` 的写者不在 app（○）。
6. **30p 为什么过（◆ 计数 + ◇ 因果）**：30p 的 `push/snapshot=2.33`（`3259/1400`）、`query/snapshot=0.40`、`commit/snapshot=1.47`，`arr2` 8 槽要 ~3.4 个 snapshot 才绕一圈，live P_obj 在 snapshot 之间很少被重建；60p 变成 `build/snapshot=6.73–7.20`、`query/snapshot=1.85–2.17`、`commit/snapshot=4.23`，`arr2` 在 ~1.1–1.2 个 snapshot 内绕完，H5 几乎必发。环代码本身无 rate/eSM/SDM 分支（◆）；SDM18 不是成因（E4/r4 的 SDM18 前 60p 已 `hit2/valid1`）。
7. **数据字段 poke**：`0x4_0FA3B424`（dedup，u32）只能在录制前/触发时改一次以**强制一次 commit**，commit 成功立刻写回 `P+0xAC`，**不是持久修复**；本机服务模式读回该字已是 `0xFFFFFFFF`（读时相机 idle/reset）。**不要**把 `cam+0xCDC/CDD`、`P+0x6C/+0xAC`、`f40`、`status+0xC0` 当 poke 修法。单变量首选是 4B 代码补丁 C-simple，回滚 = 冷启动/恢复原字。

---

## 1. H5 机制（回答 Q1）

### 1.1 对象、地址与同调用内的时序（◆）

| 对象/字段 | VA / PA | 写入者/时机 | 说明 |
|---|---|---|---|
| `Punit` | `0x1_15C21A70`（字面量 file `0x379370`） | `[0]`=当前 P_obj，`[8]`=pending | `0x376FD0 ldr x1,[x2,#8]; 0x376FD4 str x1,[x2]`：`Punit[0]=Punit[8]` 在每次 `0x376940` 开头 |
| `arr2` | `0x1_0FDFBE30 + i*0x3498`（i=0..7） | `0x37D5C0` 建槽 | 8 槽帧对象；`+0x6C`=帧键，`+0x70`=帧索引，`+0x74`=BF（`0x37D9E0`），`+0xA0`=commit 使能（arr2 恒 0），`+0xAC`=AC（`0x37DC50`），`+0xB0..+0x3497`=PD payload |
| `cur` / `next` | `0x1_15C8898D` / `0x1_15C8898E` | `0x37D5C0`（`cam+0xCDD!=0` 时 `cur=next; next=(next+1)&7`） | 0..7 轮转 |
| 16 槽环 | `0x1_0FD61E18 + j*0x96B8` | `0x37D5C0` 的 `0x37D86C` push；`0x37DCD0` commit | `+0`=byte0 valid；`+1`=槽号（`0x37D310` 初始化）；`+4`=key；`+0x61D0` 起为 P_obj 拷贝（`+0x62**`、AC 在 `+0x627C`） |
| `head` | `0x1_15C8898C` | 两个 push 点（arr2 `0x37D8F8`、arr3 `0x37DB94`） | 0..15，回扫起点 |
| `cam` | `0x1_172BC3E0`（RTOS BSS 全局；§119.25） | app 外/外部完成侧 | `+0xCC0`=key；`+0xCC4`=0..7 表索引（`0x836AE0`）；`+0xCDC`=key 写路径门；`+0xCDD`=advance/push 门 |
| `Punit[0]` 的来源 | callback A 冷路径 `0x3796D0→0x3796E4` | `0x37DC50(src=PD_CTX, dst=data=arr2[cur])` → `Punit[8]=data` | `0x3465C0` 先 `0x37D9E0` prep 得 `arr2[cur]` 并注册回调；冷路径才 snapshot；热路径直接 ret |
| `dedup` | `0x1_0FA3B424`（PA `0x4_0FA3B424`） | 仅 `0x37DD78` 写；仅 commit 读（全镜像 2 处引用：`0x37DCD8`/`0x37DD70`） | 值=上次成功 commit 的 `P+0xAC`；**AC-only，不含 key** |
| `f40` | `0x1_0FA3B430` | `0x38AA10`/`0x389B0C` | 重复帧门（w20 `0x389688` 读），与 commit dedup 无关 |

**`0x376940` 主路径单次调用顺序（◆ 逐指令；`0x376F84/90` 另有 `cam+0x2F32==1 → 0x3776F4` 分支未完全展开，60p 实测 M1/M4/M5 均活跃，以下按主路径；该分支若不同需 mini6 补测）**：

1. `0x376FCC–0x376FD4`：`Punit[0] = Punit[8]`。
2. `0x376FE4 bl 0x37D5C0`（唯一 caller）：`0x27F730` 闸 → 视 `cam+0xCDD` 做 `cur/next` 轮转 → 主 build `0x37D730` → CDD!=0 时 `0x37D86C` push `arr2[cur]+0x6C` 到环（head++、`byte0=0`、`slot+4=key`）→ 回 `0x37D6D4`；若 `cam+0xCDC!=0` 则进 `0x37D7B4`，在 **`0x37D7F4` 写 `arr2[next]+0x6C = u32[cam+0xCC0]`**（并写 `+0x70=cam+0xCC4`、`+0x78/+0x90/+0x8E/+0x93/+0x94/+0x95`）。
3. `0x376FF0–0x377C18`：`Punit[0]!=0 && [P+0xA0]==0` → `bl 0x37DCD0` commit。
4. `0x33AC40` 状态机（2 次）→ state18 `0x33C434` → `0x33C444 bl 0x389390`（pathA）；`0x3893E8` 取 `Punit[0]` 到 `x22` → `0x38953C bl 0x37DE40` → `0x389544 str x0,[status+0xC0]`。
5. `0x389670` w20 门读 `status+0xC0`，为 0 则清 w20（S15）；S16 读 `f40` 重复帧门。

> **关键控制流事实（◆）**：commit 与 query 在**同一次 `0x376940` 调用**内、commit 在前；两者都使用同一个 `Punit[0]`；`0x37D5C0` 只在 `0x376940` 中调用（全镜像唯一 `bl` 点 `0x376FE4`），commit 到 query 之间**没有 push/head 变化**（静态路径未见；跨线程重入未测，○）。因此 commit 置 valid 的 key 槽与随后 query 扫描的 key 槽在无 dedup 跳过时**应为同一槽**。

### 1.2 mini5 clean 60p 读数：H5 证据链（◆）

数据源：`work/round11/mini5_read_60p_clean.json`（纯 60p；`probe_hash=c4e94839…`）。旧 `mini5_read_60p.json` 为混合/累计，不用于 60p 比值。

| 量 | 值 | 解读 |
|---|---:|---|
| M1 `build_n`（`0x37D7F4` 执行） | 2903 | CDC!=0 的建槽键写次数 |
| M1 `live_pobj_rebuild_n` / `key_changed_n` | 213 / 213 | `arr2[next]==Punit[0]` 213 次；每次 old key≠new key（100%） |
| M1 `same_as_prev_n` | 0 | 相邻两次建槽写入的 key 从不相同 |
| M1 `last_new_key/head/slot_idx` | 852 / 11 / 12 | 末次建槽写；`slot_idx=(head+1)&15` 自洽 |
| M3 `snap_n` / `src8_changes` / `rec_ac` / `rec_key` / `rec_dst` / `rec_src` | 403 / 402 / 404 / 1774 / arr2[6] / PD_CTX[5] | 快照 403 次；PD_CTX+8 在 403 次快照间变化 402 次（last=404；步长未逐拍测）；快照记录键/AC/dst/src |
| M4 `call/att/dedup_skip` | 2132 / 2132 / 1729（81.1%） | `1−snap/call = 1−403/2132 = 81.1%`；dedup 按 AC 跳过 |
| M4 `pass≈ok` | 403 = snap_n | 每条 AC 只成功 commit 一次；被跳过的 1729 次均在 `0x37DCE8` 返回 |
| M4 `key_eq_snap` / `key_neq_snap` | 418（19.6%）/ 1714（80.4%） | commit 时 `P+0x6C` 已与最近 snapshot key 不一致 80.4% |
| M4 `pobj_eq_snapdst` | 1292（60.6%） | 60.6% 的 commit 调用 P_obj 就是最新 snapshot dst；其余是跨槽比较 |
| M5 `n` | 875 | query（`P!=0`）次数 |
| M5 `key_eq_snap` / `key_neq_snap` | 7（0.8%）/ 868（99.2%） | **query 时 `P+0x6C` 与最近 snapshot key 99.2% 不一致** |
| M5 `pobj_eq_snapdst` | 875（100%） | 每次 query 的 P_obj 都是最近 snapshot 的 dst 槽（同槽比较，干净） |
| M5 last `key/P_AC/cam_cc0/lag/head/cdd` | 1636 / 269 / 1640 / 4 / 9 / 0 | key 比 cam_cc0 仅滞后 4；P_obj=arr2[5] |
| M6 `hit/invalid/valid/miss/other_valid` | 766 / 759 / 7 / 109 / 0 | 首匹配 99.1% 为 `byte0=0`；**无更早同键 valid 槽** |
| 环直读 | head=3, valid_slots=0/16, unique_keys=16, H3_pattern=0 | 16 槽全 `byte0=0`；无同键重复；M1–M5 last key 均不在环（`by_key.found=false`） |
| `fnum`（slot+0x61CC，commit 写 `[AF_ctx+0x38]`） | 全 10552 | AF_ctx+0x38 在该时刻为常数/慢变量，不能当帧计数 |

**机制链（◆ 读数 + ◇ 时序）**：

1. snapshot 把 `PD_CTX+8`（AC）和 payload 写入 `dst=arr2[cur]`；随后回调 A 置 `Punit[8]=dst`（`0x379708`）；**不改 `dst+0x6C`**（`0x37DC50` 只写 `+0xB0/+0x3188/+0xA8/+0xAC`，◆）。
2. 下一次 `0x376940` 开头 `Punit[0]=Punit[8]=dst`；随后 `0x37D5C0` 继续按 `cur/next` 轮转并在 `0x37D7F4` 改写 `arr2[next]+0x6C`。60p 下 8 槽 `arr2` 在 snapshot 间隔内被绕完，**live P_obj 槽被重建 213 次**（M1）。
3. 重建只改 `+0x6C` 等元数据，**不改 `+0xAC`**（`0x37D5C0` 不写 `+0xAC`，◆）。于是 P_obj 出现“**AC 还是旧快照的，key 已是新帧的**”。M5 `pobj_eq=100%` + `key_neq_snap=99.2%` 直接量到这一点。
4. commit 在同调用内先跑：`P+0xAC` 与 `dedup` 相等即 `0x37DCE8` 返回（81.1% 调用）；新 key 从未被 commit 置 1。
5. query 用当前 `P+0x6C` 从 head 回扫：87.5% 能在环里找到同键槽（M6 hit），但其中 99.1% 首匹配槽 `byte0=0` → `0x37DEB0 csel` 返回 0；12.5% 连键都未 push（miss）。只有在 query 时 key 恰好等于快照 key（7 次）才命中已 commit 槽。
6. **不是 H3**：若存在更早同键 valid 槽，M6 `other_valid_n` 或环 `h3_pattern_n` 会 >0；实测均为 0。环直读 16 键唯一、无重复、全 `byte0=0`。
7. **不是 H1/H2/H4**：H1（PD_CTX+8 冻结）被 M3 `src8_changes=402` 否；H2（push 停摆）被 `build_n=2903`/`hit=766` 否；H4（键从未入环）只解释 miss=109/875（12.5%）。

> 环直读边界（○）：读取发生在录制后电源周期/服务模式，`cam_cc0=1255`、`head=3`、`cur=3/next=5`；环内键 1193..1240 属于另一相位（可能是后续 idle 或 arr3/B 路径 push，`0x37DB94` 也写同一 head）；`by_key.found=false` 说明它**不能**代表录制期 M1–M5 键时刻的环内容。H5 的主证据是 M1/M4/M5/M6 的在录制期计数与 `other_valid=0`，环直读只作“无 H3 重复结构/无稳态 valid” 的旁证。

### 1.3 `key` 的语义与推进速度（◆/◇/○）

- **字段语义（◆）**：`key = u32[P_obj+0x6C]`（query/commit）＝ `u32[arr2[cur]+0x6C]`（push）＝ `u32[cam+0xCC0]`（建槽写 `0x37D7F0/F4`）。`cam+0xCC4` 写到 `+0x70`，经 `0x836AE0` 做 `cmp #7 / and #7 / *0x2C0` 查 8 槽表，是 **0..7 表索引**，不是帧计数（◆）。
- **写者（◆/○）**：`cam` 是 RTOS BSS 链接期全局（§119.25）；app 全镜像**未找到 `cam+0xCC0` 的 store**（我按 `ldr/str [reg,#0xcc0]` 全镜像扫描并核对候选写者，均为其它结构）；`cam+0xCC0` 与 `PD_CTX+8` 同由**app 外完成侧**更新（◇，与 §119.24 PD_CTX 同源推断一致）。精确写者/单位 ○。
- **推进速度（◇）**：
  - M1 `same_as_prev=0`（2903 次）且 `key_changed=213/213`：在 M1 覆盖的建槽事件中，**相邻两次写入的 key 从不相同**，key 不是“一 AC 一值”的慢变量；P_obj key 相对 `cam+0xCC0` 的 lag 仅 2–4（mini5 60p=4；mini4 60p≈3；30p≈2；旧混合=7），说明 live 槽 key 被高频刷新。
  - 但**不要**把 h3 §1.3 的 `key ≈ AC + 常数` 当定律：clean 60p M5 last `P_AC=269, key=1636`（差 1367）与 M4 last `P_AC=404, key=1774`（差 1370）；old 混合 M5 `2861−1415=1446`、M4 `3046−1594=1452`；mini4 60p `1472/1474`、30p `541/542`。这些是**不同时刻的 last 样本**：M5 last 的 P_obj=arr2[5] 由 `pobj_eq_snapdst=100%` 可知当时 rec_dst=arr2[5]，且 `P_AC=269`，而 M4 last 的 P_obj=arr2[6] 对应 rec_ac=404（rec 记录非原子，故为 ◇ 推断），两者不是同一时刻；`Δkey≈ΔAC` 只能说明在所比较的两个事件之间两个量都变化相近，不能唯一推出逐 snapshot 同步。
  - **内部张力（○）**：若按 60p `build/snapshot≈7.2` 且 key 每次 build 都变，则 AC 269→404 的 135 个 snapshot 间 key 应 +~970，而不是 +138；反之若 key≈AC（每 snapshot +1），则 M1 2903 次建槽中大量相邻 build 应同键、`same_as_prev` 应≫0。可能解释：M1 覆盖的建槽多数发生在另一个相位/节拍、或 key 存在相位重置/回绕（clean 最大 1774，old 混合最大 3046；环键 1193..1240；`cam_cc0` 读时 1255）、或 `cam+0xCDC` 路径只在部分阶段活跃。**需 mini6 在 snapshot/commit/query 同一现场原子记录 key+AC 才能定死**（§4 D5）。
  - 对推荐修法 C：只依赖“commit 与 query 同调用使用同一 `P+0x6C`”与“M6 hit 槽存在”，**不依赖** key 的 AC 关系。

---

## 2. 30p 为什么能过（回答 Q2）

### 2.1 同包 30p/60p 计数对照（◆，mini4 为同 probe_hash；mini5 为纯 60p）

| 量 | 30p（mini4） | 60p（mini4） | 60p（mini5 clean） |
|---|---:|---:|---:|
| `snap_n`（`0x37DC50`） | 1400 | 536 | 403 |
| `push/build`（push/build 点） | 3259 | 3607 | 2903（M1） |
| `query`（`0x37DE44`） | 563 | 994 | 875 |
| `commit call/att` | 2058 / 2058 | 2268 / 2268 | 2132 / 2132 |
| `dedup_skip` | 658（32.0%） | 1732（76.4%） | 1729（81.1%） |
| `ok` / `pass` | 1400 = snap | 536 = snap | 403 = snap |
| `hit / valid / invalid / miss` | 563 / **563** / **0** / 0 | 870 / **7** / 863 / 124 | 766 / **7** / 759 / 109 |
| `builds / snapshot` | **2.33** | **6.73** | **7.20** |
| `queries / snapshot` | **0.40** | **1.85** | **2.17** |
| `commit calls / snapshot` | 1.47 | 4.23 | 5.29 |
| `1 − snap/call` | 32.0% | 76.4% | 81.1% |
| `other_valid_n` | 0（`valid=hit`） | — | 0 |
| ring 结构 | 无 H3 重复（M6 other_valid=0） | — | 16 键唯一、valid=0/16 |

### 2.2 差别点与因果（◆ 计数 / ◇ 因果）

1. **核心差别是“建槽/snapshot 比” × `arr2` 8 槽**：
   - 30p：`8 / 2.33 ≈ 3.43` 个 snapshot 才绕 `arr2` 一圈；live P_obj 在 snapshot→query 窗口内通常还没被重建，`P+0x6C` 仍等于 snapshot key → commit 过的槽保持不变，query `hit=valid=563/563`。
   - 60p：`8 / 6.73 ≈ 1.19`（mini5 `8/7.20≈1.11`）个 snapshot 就绕一圈；snapshot 之后 **必** 有多次建槽，live 槽被重建概率高（M1 `live_rebuild/snap=213/403=52.9%`），新 key push 出来是 `byte0=0`，query 首匹配即 invalid。
2. **查询/提交更密，进一步压低命中**：60p 每 snapshot 2.17 次 query、5.29 次 commit call（30p 0.40/1.47）。AC 不变而 commit 反复调用 → dedup 跳过占 81.1%（30p 32.0%，精确等于 `1−snap/call`）；新 key 越没有机会被 commit。
3. **不是 30p 专属代码分支（◆）**：`0x37D5C0/0x37D9E0/0x37DC50/0x37DCD0/0x37DE40/0x37DED0` 内不读 rate/eSM/SDM；环链只看外部输入 `cam+0xCC0/CC4/CDC/CDD`、`PD_CTX+8`、回调冷/热与时序。
4. **SDM18 不是原因（◆）**：E4（SDM18 前）60p 已 `ring_hit=2/valid=1`、`slot0=0`、`snap=472/src8=473`；r4 60p 两次 `0x389390` 第 1 次 P_ring 非 0、第 2 次 0；SDM18 只是把 state18/`0x389390` 调用数抬高，使既有 `P_ring=0` 在稳态暴露。30p 对照本轮未装 SDM18。
5. **30p 的 live P_obj 重建次数未直接测过（○）**：mini4 未含 M1；按 `build/snapshot=2.33` 预测应显著少，但需 mini6 在 30p 同包补 M1/M5/M6 确认（不要只凭比值下死结论）。若 30p M1 `live_rebuild` 仍高而 valid 仍 563/563，则说明“重建发生在 commit 之后/没落在 query 前”的相位也关键——这正是 mini6 D2/D5 要测的。
6. **30p 的 snapshot 率也更高**：30p 1400/10s≈140/s、60p 536/10s≈54/s（mini5 403/10s≈40/s）；build 率两模式相近（~326–360/s），所以是 **snapshot 变稀 + query/commit 变密** 的相对节拍，而非环代码变化。

---

## 3. 修法候选（回答 Q3）

> 通用前提：所有改动都是**运行时代码补丁**（app 文本页/DRAM cave + EL3 写桩或 stage 包），**不写 NAND/loader1/program#0/compress_pr**；回滚=拔电池/完全断电冷启动（DRAM 重建、text 从 NAND 重载）或恢复原 4B 字。cave 区沿用 v95mini5 的 `file 0x2900..0x2C68`（872 B；与旧 cave 包互斥，换包必须冷启动）；site hook 到 cave 的 B 编码已验证（例：`0x37D7F4→0x2900` 的 `0x17F21443` 与 mini5 M1 一致）。下列“预期读数”均指 **mini5 clean 同配置 60p** 的相对变化。

### 3.1 方案 C（推荐）：让 commit 不再被 AC-only dedup 锁住

#### C-simple（**首选单变量实验**）
- **改动位置/字节（◆）**：file `0x37DCE8`（VA `0x1_1CDB3CE8`，PA `0x4_1CDB3CE8`），stock `b.eq 0x37DE14`（LE `60 09 00 54`，word `0x54000960`）→ **NOP**（LE `1f 20 03 d5`，word `0xD503201F`）。
- **语义**：`0x37DCE0 ldr w1,[x1]` 后 `0x37DCE4 cmp w6,w1`；原 `b.eq` 在 `P+0xAC==dedup` 时直接返回 `0x37DE14`。NOP 后相等也落到 `0x37DCEC`，进入正常扫描/commit；不改变任何寄存器/槽/scan 逻辑（x0=P_obj、x7=page、w6=AC 都保持，0x37DCEC 起照旧）。
- **4B 可 stage？**：**是**，单 desc 4B 写代码页（PA 4B 对齐），无需 cave、无需新 DRAM、无需改读脚本；可单独打包，也可与 v95mini5 探针同 boot 安装（探针 cave 不冲突）。
- **Unicorn 离线验证（◆ 已跑）**：真实 commit 函数 + 映射 ring/head/dedup/P_obj/ctx，hook 外部调用 `0x37C400`/memcpy/memset：
  - fixture：`dedup=P_AC=100`、`P_obj+0x6C=0x1234`、ring[head=5] `byte0=0,key=0x1234`。
  - stock：commit 早退，`slot byte0=0`、无外部调用。
  - NOP：commit 继续，扫描命中 head 槽，`slot byte0=1`、调用 3 次外部函数，`dedup` 仍 100。
  - key miss（slot key=0x5555）：NOP 下 commit 仍正常返回，`byte0=0`、不写 dedup（下次可重试）。
- **预期读数（mini5 clean 60p）**：
  - **M6**：`valid_n` 从 7 升向 **`hit_n≈766`**（上界；≈87% queries）；`invalid_n` 从 759 降到 ≈0（若部分 query 不经 `0x376940` 的 commit，则保留少量）；`hit/miss` 基本不变；`other_valid_n` 观察是否因多 valid 槽出现 >0。
  - **M5**：`n`、`key_eq_snap`/`key_neq_snap`（≈99.2%）**不变**（键漂移仍在，修复的是 commit/valid，不是漂移本身）；`pobj_eq=100%` 不变。
  - **M4**：探针在 `0x37DCD0` 测到的 `dedup_skip_n` 仍按 AC 相等计数 ≈1729（**探针语义未改**，不要读成“补丁无效”）；实际进入扫描/commit 的次数从 403 升到接近 2132。若要直接看 commit 成功数，需 mini6 在 `0x37DDF8` 或 `0x37DD78` 加计数。
  - **M1/M2/M3**：预计不变（2903 / 213 / 403 等）。
  - **P_ring/w20**：M6 valid 对应的 query 会把 `0x37DE40` 返回值写入 `status+0xC0`，即 **P_ring 非 0 比例≈valid 比例（≈87%）**；mini3 中 S15 `P_ring==0` 杀门 1141/1148（99.4%）应解除，w20 期望转 1（仍需确认 S10/S11/S14/S16：`6FB.bit1`、半速、`B8==5`、f40 重复帧门；本补丁不改这些量）。
- **副作用/风险**：
  1. **commit 工作量 ×5.3**：最坏 2132 次扫描 + 命中时 `0x37C400`（425 条指令，内部调 `0x3841F0/0x37BF50/0x38AA60/0x98B460/0x98B440/0x4CE910`）+ `memcpy 0x3498`（13.5 KB）+ `memset 0x4C`。同 AC 重复 commit 的输入 P_obj payload 应相同（AC 才变 payload），大概率幂等；但 CPU/帧任务负载与时序需观察，若掉帧/异常立即回滚。
  2. **重复写环槽**：commit 每次都重写命中槽（包括已 valid 槽）的 payload/`+4`/`+0x61CC`/`byte0=1`；commit 无锁，消费者/异步读者并发拿槽指针时撕裂概率上升。因为同 AC payload 相同，数据面风险中低，但需 watch。
  3. **全局影响所有 commit caller**：视频 `0x377C18`、B/静照 `0x38A65C`、以及 `0x10039D0`；本次测试只录 60p 视频，若长期化需 scope 到视频或改 C2'。静照/B 路径是否依赖 dedup 未验证（○）。
  4. 若当前 key 槽尚未 push（commit 先于该槽出生），本次 commit 扫描 miss 且不写 dedup（NOP 下无副作用），下一调用重试；不影响正确性，只延迟 1 拍。
- **回滚**：冷启动（拔电池）即恢复；或写回原字 `0x54000960` 到 PA `0x4_1CDB3CE8` 并回读。不写 NAND。
- **结论**：**最可能让 P_ring 非 0、且是唯一 4B/单变量方案**；建议作为第一枪。

#### C2'（推荐作为 C-simple 之后的“收敛版”）
- **动机**：C-simple 在 AC 相同、key 也未漂移且槽已 valid 时仍重复 commit；C2' 只在“当前 key 没有 valid 槽”时才放行 commit。
- **位置/机制（cave，非 4B）**：site `0x37DCE8` 改为 `b cave_0x2900`（hook word `0x17F21306`，LE `06 13 f2 17`；stock word `0x54000960`）。cave 内（进入时 w6=`P+0xAC`、w1=`dedup`、x0=P_obj、x7=page、x1 已非指针；**保留 x0/x7/w6**，只用 x8–x15 临时寄存器）：
  1. `cmp w6,w1; b.ne → 0x37DCEC`（AC 变，照 stock commit；cave 内 `b 0x140DECFB` 到 `0x37DCEC`）。
  2. AC 相等时：`w5=[x0,#0x6c]`；按 stock 顺序从 `head` 回扫 16 槽，`slot+4==w5 && byte0!=0` 视为“当前 key 已有 valid 槽”。
  3. 找到 valid → 返回 0：`b 0x37DE14`（cave 内 `0x140DED45`）；否则 → `b 0x37DCEC` 继续 commit。
- **优点**：不需要新全局（避开 0xFA3B428 已占用问题）；正确语义=“同一 (AC,key) 且已有 valid 槽才跳过”；可同时处理 key 漂移、环回绕丢 valid；commit 次数介于 403 与 2132 之间。
- **风险**：cave 实现/审计成本（约 45–60 条指令，~180–240 B，需 Unicorn 测 head 回绕/NZCV/回归）；在 `0x37DCE8` site 改分支需重放原 b.eq 语义；与 v95mini5 同 cave 区互斥（需冷启动）；其余副作用低于 C-simple。**推荐在 C-simple 证实有效后替换使用**。

#### C-key（备选，2×4B，不优先）
- **改法**：`0x37DCDC ldr w6,[x0,#0xac]`（LE `06 ac 40 b9`，word `0xB940AC06`）→ `ldr w6,[x0,#0x6c]`（LE `06 6c 40 b9`，word `0xB9406C06`）；`0x37DD78 str w6,[x0]` 不变（此时 dedup 存“上次成功 commit 的 key”）；`0x37DCE4` 变为比较 key。两个 4B 补丁，无 cave。
- **风险**：dedup 不再看 AC；若 **AC 改变但 key 未变**（例如 key 滑过多个 snapshot 或某相位 key 停滞），新 AC 会被错误跳过，可能造成 AC 数据丢失；只有 mini6 证明 key 在每个 snapshot 间必然变化时才可用。**不推荐首试**。

#### 关于 h3 的 `dedup_key @ 0x1_0FA3B428`（作废）
- `0x1_0FA3B428` 被 file `0x382FE0` 的字面量持有并由 `0x382E84 ldr x0,[x21,#0xfe0]; ldr w0,[x0]` 读取（与 w20 比较）；`0x1_0FA3B42C` 被 `0x388AA0/0x388AEC` 使用；`0x1_0FA3B410`、`+0x428`、`+0x430`(f40)、`+0x434`、`+0x438/43C`、`+0x440` 等同属一组被引用的全局/结构。**任何把 dedup_key 放到 0xFA3B428/42C 的 4B 方案必须放弃**；C2' 不需要新字。

### 3.2 方案 A：让 `0x37DE40`/`0x37DED0` 改用快照 key / cam+0xCC0 / 最新 valid

- **A1 快照 key 落盘（不可行/受阻，◆）**：
  - `0x37DC50` 逐指令只写：`dst+0xB0←PD_CTX+0xAEAC`（0x30D8）、`dst+0x3188←PD_CTX+0xDF86`（0x30B）、`dst+0xA8←u16[PD_CTX+0xDF84]`、`dst+0xAC←u32[PD_CTX+8]`；**不写 `+0x6C`，也不写任何 key 副本**。
  - M3 的 `rec_key` 只存在于**探针洞**（PA `0x4_1A017800+0x098`），不是固件字段；全镜像未发现保存 snapshot key 的全局。
  - arr2 slot 无已证空闲 4B：`+0x98..+0xA7` 被 `0x37D9E0` 每帧清 0/arr3 使用，`+0xA8` 是 u16 snapshot 字段，`+0xAC` 是 AC，`+0xB0` 起是 payload；`0xFA3B428/42C` 已占用（上节）。
  - `0x37DED0` 的调用者 `0x381A50`（`0x381A84` bl）与 `0x381C20`（`0x381C6C` bl）传入的 key 来自 `cam` 其它字段（`0x4BBF20` 路径：`[cam+0x1800]+8` 或 `[cam+0x2E0C]`；`0x4B9BE8` 路径：`[cam+0x2434]`），不是 `P+0x6C`；A1 也无法自动覆盖。
  - **结论**：要 A1 必须先找/分配新存储 + 改 snapshot 写 + 改 commit/query（可能还要改 0x37DED0）；不是单变量、也没现成字段。
- **A2 改用 `cam+0xCC0`（不可行）**：`cam+0xCC0` 是“当前实时键”，而环里 `slot+4` 写的是 commit 当时的 `P+0x6C`；两者在 H5 下不同（M5 `P+0x6C=1636` vs `cam_cc0=1640`，且 commit 槽是更早的键）。用 cam+0xCC0 查环会得到 miss 或未 commit 新槽，不能修复。
- **A3 改用“slot payload 内 AC”回退（可行的只读备选，cave）**：
  - **依据（◆）**：commit `0x37DDD4 memcpy(slot+0x61D0, P, 0x3498)`，payload 内含 `P+0xAC`；故 **`u32[slot+0x61D0+0xAC] = u32[slot+0x627C]` = 该槽 commit 时的 AC**。`P+0xAC` 只由 `0x37DC50`（`0x37DCA0`）写；AC 在同一 run 唯一递增（M3 `src8_changes=402`），不会被别的帧复用。commit 每次成功都置 `byte0=1`（M4 `pass=403=snap` 说明每 AC 都成功过）。
  - **改法**：hook `0x37DE40` 入口（stock `cbz x0,0x37DEB8`，word `0xB40003C0`；hook word `0x17F212B0`，LE `b0 12 f2 17`）到 cave 0x2900；cave 先原样执行 stock key 回扫：找到首匹配且 `byte0!=0` → 返回该槽（30p 语义不变）；若首匹配 `byte0==0` 或无 key 匹配 → 回退扫 16 槽：`byte0!=0 && u32[slot+0x627C]==u32[P_obj+0xAC]` → 返回该槽；否则返回 0。约 50–60 条指令（~200–240 B）；`ret` 直接返回（入口 B 进 cave，LR 仍是 caller 返回地址）。
  - **预期读数**：M5 `key_neq_snap` 不变；M6 `valid` 上升（取决于各 AC 已 commit 槽是否还在环内；M4 pass=403 说明写过 403 个 valid 槽，若 query 紧随 commit，回退应能命中不少），但 **M6 的 hit/miss 探针只覆盖 key 扫描路径**，回退命中需另加计数（否则 M6 读数不会上涨，容易误判）；P_ring 非 0 比例有望上升。
  - **副作用/风险**：返回的槽 `slot+4` 可能≠当前 `P+0x6C`，是“同 AC、旧 key”槽。`0x389390` 内 `status+0xC0` 仅见非零门 `0x389674`；`0x38A020` 也只见非零使用；但**全局是否有别的消费者按 key 语义使用 status+0xC0/槽**未完全审计（○）。若槽已被新 push 覆盖（`byte0=0`）或 payload AC 被覆盖，回退会 miss。`0x37DED0`（第二查环）完全不受益。
  - **评价**：可作 C 的补充/备份（尤其若 C 后仍有 miss），但单补丁无法确定 P_ring 提升幅度，且返回旧 key 槽的语义需 consumer 审计；首试不如 C-simple 干净。
- **A4 “最新 valid 槽”（不推荐）**：返回与请求键无关的任意 valid 槽会给出错帧 AF payload；M6 `other_valid=0`、环直读 `valid_slots=0/16` 说明稳态甚至无任何 valid 槽；且 `0x381A50/0x381C20` 依赖槽内容与键对应。不可作修复。

### 3.3 方案 B：让 `0x37D7F4` 建槽时不覆盖 live `P_obj` 的键

- **改法（cave，非 4B）**：hook `0x37D7F4`（stock `a0 6e 00 b9`，word `0xB9006EA0`；hook word `0x17F21443`，LE `43 14 f2 17`）到 cave；cave 读 `Punit[0]`（`adrp x14,#0x11cdaf000; ldr x14,[x14,#0x370]; ldr x14,[x14]`，file 字面量 `0x379370`；M1 已验证 x14 可作 scratch、不破坏 live）：`cmp x21,x14; b.eq skip; str w0,[x21,#0x6c]; skip: b 0x37D7F8`（`0x140DEBBE`）。约 7–10 条指令（~40 B）。若要同时保护 `Punit[8]`，再 `ldr x14,[x14,#8]` 比较一次。
- **预期读数（若只测 key）**：M5 `key_eq_snap` 应大幅上升（live 槽 key 不再被 0x37D7F4 覆盖，理论上接近 100%；M6 `valid` 应上升、`invalid` 下降）；M1 若保留探针，`key_changed` 仍计 old≠w0（探针在 patch 之前/之外需改定义，否则会误读为“改了 213 次”）。
- **为什么不是好首试（◇/◆ 分析）**：
  1. **8 槽复用问题未解决**：M1 `live_rebuild=213` 说明 60p 下 8 槽 `arr2` 被 7.2 builds/snapshot 的建槽踩到 live 槽；B 只保 key，不阻止 build 覆盖 live 槽的 `+0x70/+0x78/+0x84/+0x8C/+0x90/+0x93` 等元数据，也不阻止后续 snapshot/arr3 复用该槽；`P_obj` 的 payload 与 `+0xAC` 虽不被 build 写，但对象已混入“下一帧元数据”。
  2. **会把 H5 变成 H3 遮蔽（关键）**：live 槽被“重建但保留旧 key”后，下一次调用 `cur=该槽`，`0x37D86C` 会把这个旧 key **再次 push 成新的 head 槽 `byte0=0`**；如果已有旧 key 的 valid 槽，新 push 的 `byte0=0` 同键槽在 head 侧会**遮蔽**旧 valid 槽 → `0x37DE40` 仍返 0（M6 `other_valid` 可能变成 >0）。这等于用“同键重推”替换“键漂移”。
  3. 若要让 B 完整成立，需要连带处理“同键不重推/仅保 live 槽不当作 next”等，超出单变量；且 `0x37D5C0` 仍会按 `next` 轮转，可能造成 `cur` 键序列错位。
- **该重建是不是“本来该重建”**：stock 代码对 `x21==Punit[0]` **没有任何保护/引用计数**（`0x37D5C0` 不读 Punit；`0x37D7F4` 直接写），说明设计上没有“live 槽不可复用”的检查；M1 213 次是 60p 节拍超出 8 槽池容量的结果。因此 B 是“掩盖 key 被覆盖”，不是根治；根治需要：稳定 P_obj 副本/引用计数、扩 `arr2` 槽数、或对齐 build/snapshot 节拍（均非单变量）。

### 3.4 方案 C3：让 query/commit 等到 commit 完成（时序对齐）

- **现状（◆）**：commit 与 query 已同调用且 commit 在前（§1.1）；M5 `n=875`、M4 `call=2132`，query 只在部分调用出现，但凡是 `0x33C434` 来的 query 都已在本调用 commit 之后。
- **为什么不是主因**：query 失败不是因为“commit 还没跑”，而是 (a) AC 相同被 dedup 跳过，或 (b) commit 时 key 已变、query 时 key 又变。若“等 commit”指把 query 延迟到下一帧，需要状态机/缓存重排，涉及多帧延迟与消费者时序，非单变量且可能破坏 AF 时序。**不推荐**；C-simple/C2' 已直接覆盖 (a)。

### 3.5 方案 D：`0x37DE40` 首匹配 `byte0==0` 时回扫同键 valid 槽 / 回退最新 valid

- **同键回扫（③）**：改 `0x37DEA8–B0` 使 `byte0==0` 不立即返回 0，而是继续回扫剩余 15 槽找同键 `byte0!=0`。**H5 下无效（◆）**：M6 `invalid=759` 且 `other_valid_n=0`（759 次首匹配 invalid 的 case 里，16 槽回扫没有任何“同键且 `byte0!=0`”的槽）；环直读 `valid_slots=0/16`、`unique_keys=16`、`h3_pattern_n=0`。新 key 的槽只有未 commit 的 `byte0=0` 槽；旧 key 的 valid 槽即使存在，键也不同，不会被“同键回扫”找到。若旧同键 valid 槽真的存在（H3 前提），才可能返回旧帧 payload；60p 实测不存在。
- **回退“最新/任意 valid 槽”**：返回与当前 key 无关的槽，会使 consumers（`0x381A50/0x381C20`、可能的 `status+0xC0` 读者）拿到错帧 payload；`other_valid=0`/环 valid=0 也说明稳态找不到；语义与安全都不成立。**不推荐**。
- **结论**：D 对 H5 无效；h3/mini5 的判读 `RING_NO_SAME_KEY_VALID`、`OTHER_VALID_ABSENT` 已给出定论。

### 3.6 候选对照表

| 方案 | 4B 单补丁？ | 站点/字节 | 预期 M 读数变化（60p clean） | 主要副作用/风险 | 回滚/Unicorn | 判定 |
|---|---|---|---|---|---|---|
| **C-simple** | **是**（1×4B） | `0x37DCE8`: `60090054`→`1f2003d5`（NOP） | M6 valid 7→≈hit 766、invalid 759→≈0；M5 key_neq 仍 99%；M4 探针 dedup_skip 仍 1729（语义未改）；P_ring 非 0↑；w20 望开 | commit ×5.3（0x37C400+13.5KB memcpy）；重复写环槽；影响所有 commit caller（B/静照路径） | 冷启动/写回 `0x54000960`；Unicorn 已验（stock skip / NOP set valid / miss 安全） | **首选** |
| **C2'** | 否（cave） | `0x37DCE8`→cave `0x2900`（hook `0x17F21306`），约 180–240B | 同 C-simple，但只在当前 key 无 valid 槽时 commit；M6 valid↑；M4 实际 commit 数↓ | cave 实现/审计；site 分支重放；同 cave 互斥 | 冷启动；Unicorn 需测 head 回绕/NZCV | C 之后的收敛版 |
| C-key | 是（2×4B） | `0x37DCDC`: `06ac40b9`→`066c40b9`（+`0x37DD78` 沿用写 key） | 若 key 每次 build 变：接近 C-simple；否则 AC 更新可能被跳过 | **AC 变而 key 不变时丢 AC**；未验证 | 冷启动/写回 | 备选，不首试 |
| **A3** | 否（cave） | `0x37DE40`→cave `0x2900`（hook `0x17F212B0`），先 key 扫、再 `slot+0x627C==P+0xAC` 回退 | M6 探针 hit/miss 不变；需新增 AC 回退计数才看得到 valid↑；P_ring 可能↑；M5 key_neq 不变 | 返回旧 key/同 AC 槽；consumer 是否只判非零未全审计；不修 0x37DED0 | 冷启动；Unicorn 可测回退/key 优先 | C 的备份/补充 |
| A1/A2 | 否/不可行 | 无现成 snapshot key 字段；0xFA3B428/42C 占用；cam+0xCC0 非 commit 键 | — | 需新存储+改 snapshot/commit/query/0x37DED0 | — | 不采用 |
| **B** | 否（cave） | `0x37D7F4`→cave `0x2900`（hook `0x17F21443`），跳 key 写 | 若仅看 key：M5 key_eq↑、M6 valid↑；但可能 `other_valid>0`、invalid 仍高（同键新槽遮蔽） | live 槽元数据仍被复用；旧 key 重推→H3；不解决 8 槽池 | 冷启动；Unicorn 可测 | 不首试/仅根因研究 |
| C3 | 否（状态机） | 无单站点 | 不确定 | 多帧延迟、破坏时序 | — | 不采用 |
| **D** | 否（cave） | `0x37DEA8–B0` 或返回规则 | **无改善**（H5 无同键 valid 槽） | 返回旧帧/错帧；valid=0/16 | Unicorn 可测但无收益 | **无效** |

---

## 4. 推荐与下一步（回答 Q4）

### 4.1 推荐路线

1. **第一枪：C-simple（NOP `0x37DCE8`，单 4B）**。理由：
   - 单变量、4B、可 stage、无 cave/无新存储、回滚最短；
   - 直接命中已证锁点：commit 已与 query 同调用且在前（◆），M6 hit=766 说明 query 时当前 key 的槽在环里（87.5%）；去掉 AC-only dedup 后，commit 在本调用内就会把该槽置 `byte0=1`，query 随即能返回它；
   - Unicorn 已证明语义：stock 早退、NOP 后 mark valid、miss 安全；
   - 预测可量化：M6 valid 7→≈hit 766、invalid 759→≈0、P_ring 非 0≈87%、w20 门解除（需确认其它门）。
2. **配套探针**：可与 v95mini5 探针同 boot 安装（探针 cave 0x2900 完整保留 M1–M6，NOP 不占 cave），录 60p 后 `read_v95mini5.py`；重点看 `m6_valid_n`/`m6_invalid_n`、`m5_key_eq_snap_n`、`m4_dedup_skip_n`（此时只是 AC 相等计数，不代表跳过了），以及 `status+0xC0` 非零（可由 M6 valid 推断）。
   - 若想直接观测 w20/P_ring 门与 commit 成功数，下一次用 mini6-fix 站点（§4.2 的 F 版）。
3. **若 C-simple 有效但重复 commit 负载/时序不可接受**：换 **C2'**（cave 版，只在当前 key 无 valid 槽时 commit）。
4. **若 C-simple 后 valid 仍上不去**（例如部分 query 不经 `0x376940`，或 commit 时 key 槽仍未 push）：再上 **A3**（AC 回退）作为补充；或先做 mini6 判相位。
5. **长期根因**：稳定 P_obj 副本/保护 live 槽（引用计数/16 槽 arr2/双缓冲）、对齐 build/snapshot 节拍，或走 h1v3 模式口径；B 可作为根因实验但不应替代 C 的首枪。`0x37DED0` 第二查环的 key 来源与覆盖需单独测/修。

### 4.2 mini6 站点（≤6；优先判 key 定律 + 为 C 定量；若直接测 C 可用 F 版）

> 站点全在 app 文本页；cave 可用 0x2900..0x2C68（872 B），与 v95mini5 旧包互斥，需冷启动。以下为建议字段，实际字节预算需按 builder/Unicorn 验收。

| # | 站点/file（PA） | 采什么 | 判读 |
|---|---|---|---|
| **D1** | `0x37DCE8`（dedup 跳过分支；PA `0x4_1CDB3CE8`） | 进入时若 `w6==w1`（将被跳过）：按 stock 环扫 `P+0x6C`，计 `skip_first_invalid_n`、`skip_first_valid_n`、`skip_miss_n`；另计 `dedup_eq_n`、`commit_call_n`；last key/AC/head | **C 的直接判据**：`skip_first_invalid_n` 大（预期 ≈1700）→ 去掉 dedup 后这些 commit 会把当前 key 槽置 valid；`skip_miss` 大 → C 只能救 miss；同时验证 dedup 锁的精确分布 |
| **D2** | `0x37DE44`（query 入口；PA `0x4_1CDB3E44`） | `n`；`key_eq_snap`、`pobj_eq_snapdst`；与“最近一次 commit 的 key/AC/槽”比较：`q_key_eq_last_commit_key_n`、`q_same_pobj_n`；last key/P_AC/cam_cc0/head/P_obj | 确认 query 与 commit 是否同调用同键；若 `q_key_eq_last_commit_key≈100%`，C-simple 的 valid≈hit 预测成立；若低，说明 query 来自其它路径/跨调用，需 A3/C3 |
| **D3** | `0x37DEB0`（匹配结果块；PA `0x4_1CDB3EB0`） | 沿用 M6：`hit/invalid/other_valid`；last slot/key/head/slot0 | 基线 H5 复核；C 后看 invalid→valid；`other_valid>0` 预警 H3 |
| **D4** | `0x37D7F4`（建槽键写；PA `0x4_1CDB37F4`） | `build_n`；`live_pobj_rebuild`（x21==Punit[0]）；`x21==Punit[8]`；`key_changed`、`same_as_prev`；`new_key - prev_key` 分桶（是否恒 +1/跳变）；last key/head/slot_idx；key 与 `cam+0xCC0` 比对 | 定 key 推进定律（逐 build vs 逐 snapshot）；看是否还有相位跳变/回绕；为 B/根因评估提供依据 |
| **D5** | `0x37DC50`（快照；PA `0x4_1CDB3C50`） | `snap_n`；`src8_changes`；**同现场记录 `dst_key`、`AC`、`cam_cc0`、`dst`**；`snap_key_minus_ac` 分桶、`key_eq_camcc0_n`；距上次 snapshot 的 build 数（D4 计数差） | **解开 key−AC 张力**：确认 snapshot 时 key 是否 = AC+常数、每次 snapshot 间 key 增量与 build 次数；判断 M1 `same_as_prev=0` 是另一相位还是真逐 build |
| **D6** | `0x37DED0`（第二查环；PA `0x4_1CDB3ED0`） | `n`；传入 key；`hit/valid/invalid`；last key/slot/head；与 `P+0x6C`、`cam+0xCC0`、`cam+0x2434` 比对 | 评估第二查环是否也受 H5 影响；C/C2' 只能间接帮到（若其 key 与 `P+0x6C` 同步），A3 完全不覆盖它；决定是否需要单独修 |

**F 版（直接测 C-simple，≤6 站点，建议）**：F1 `0x37DDF8`（`strb w0,[x20]`，commit 成功置 valid 计数/末槽/末 key/AC）或 `0x37DD78`（dedup 写计数）；F2 `0x37DE44`（query n/key_eq_snap/pobj_eq/last）；F3 `0x37DEB0`（hit/invalid/other_valid）；F4 `0x37D7F4`（build/live/key_changed）；F5 `0x389544`（`P_ring` 写入点：计 `P_ring!=0`/==0）或 `0x389678`（w20 的 S15 门）；F6 `0x37DED0`（第二查环）或 `0x389390` W20A 位。**C-simple 4B 补丁 + F 版 6 站（或 v95mini5 原 6 站）**可一次录 60p 验证：目标 `F3 valid≥50% hit`、`F5 P_ring_nonzero≥50%`、`M5 key_neq` 仍高（证明是“提交/valid 修复”而非键漂移消失）。

### 4.3 若结果不符预期，如何区分

- **M6 valid 仍低、D1 `skip_first_invalid` 大**：说明 commit 未在 query 前跑到/未命中；查 D2 `q_key_eq_last_commit_key` 与 query 调用点（`0x33C444` vs `0x38DD88`/`0x3797DC`）。
- **valid 上升但 w20 仍 0**：查其它 w20 门（`0x3895F8` 6FB.bit1、`0x389614` 半速、`0x389684` f40 重复帧、`0x389960` B8/706）；不是 H5 问题。
- **`other_valid>0`/环出现同键重复**：说明进入 H3 混合，需同时评估跳过 byte0 或禁止同键重推（B/D 的领域）。
- **30p 回归**：C-simple 只增加重复 commit，不改变 key 匹配；30p `valid` 应维持 ≈hit；若出现异常查额外 commit 负载/副作用。

---

## 5. 数据字段 poke（回答 Q5）

| 候选 | 地址/值 | 用途/预期 | 风险/约束 | 判定 |
|---|---|---|---|---|
| **P1 dedup** | `0x4_0FA3B424`（u32，PA=VA+`0x3_00000000`） | 改成 ≠当前 `P+0xAC`（如 `0xFFFFFFFF`）→ 下一次 `0x37DCD0` 不再在 `0x37DCE8` 跳过；若当前键在环，commit 扫到 head 首匹配槽置 `byte0=1` | **仅一次性**：commit 成功立刻把 dedup 写回 `P+0xAC`；服务模式读回该字已是 `0xFFFFFFFF`（reset/idle），录制前写可能被首个 commit 覆盖；必须核对 PA/4B 对齐、写前读原值、写后回读；低地址共享 DRAM（历史 PA 写错→重启/异常）；**不是持久修复** | 仅诊断；C-simple 已把“一次”变“每次”，无需 poke |
| P2 `P_obj+0x6C` | 由 `[Punit[0]]` 取 P_obj，再 `+0x6C` | 改成某个 valid 环槽的 `slot+4`，让 query 命中 | P_obj 逐帧变、槽指针/键会漂移；环直读 valid=0/16，难找 valid 槽；只影响单帧；改键也会影响 commit/消费者 | 不推荐 |
| P4 `cam+0xCDC`/`+0xCDD` | `0x4_172BD0BC` / `0x4_172BD0BD`（u8，位于 `0x4_172BD0B8` 字内） | 强置 1 试图恢复 build/push | **高**：多读者状态门 + 外部完成侧可能重写；需 8B 对齐 RMW 只改目标 byte；历史上 `cam+0xCDD` 风险高 | 禁止当修法 |
| 其它 | `P+0xAC`、`f40 0x4_0FA3B430`、`status+0xC0`、`PD_CTX+8`、环 payload | 瞬时改变门/指针 | 被快照/外部覆盖、多读者、f40 牵动重复帧门、伪造 P_ring 指针给 `0x381D90`；**禁止** | 禁止 |

**低 PA 历史教训（必须遵守）**：EL3 写桩里地址一律是 **PA**；`VA 0x1_…` 需 `+0x3_00000000` 才是 `0x4_…`；427 曾把 `0x4_1CA37B78` 误写成 `0x1_1CA37B78`（mirror 到 4–16 GiB 空洞）→ fault / core3 挂死 / 只能拔电池。任何 poke 必须：先读原值并核对 PA 落在目标对象、4B 对齐、写后回读、写明回滚（冷启动/写回原值）；本任务**不执行**任何 poke。

---

## 6. 边界、未决与更正（诚实）

1. **key 推进定律 ○**：M1 `same_as_prev=0`（逐 build 变）与 M4/M5 last 样本 `Δkey≈ΔAC`（clean 138/135、old 185/179）存在张力；`cam+0xCC0` 写者不在 app；key 在 clean run 最大 1774、old 混合最大 3046、环读 1193..1240、读时 cam_cc0=1255，提示相位重置/回绕或不同节拍。需 mini6 D4/D5 原子记录 key+AC 才能定论；推荐修法 C 不依赖该定律。
2. **30p 的 M1 未测**：mini5 clean 只跑 60p；30p 的 live rebuild 次数是推断（少）而非实测；mini6 应加 30p 同包。
3. **环直读的相位/来源 ○**：读在录制后电源周期/服务模式，`head=3`、`cur=3/next=5`、`cam_cc0=1255`、键 1193..1240、fnum 全 10552；`0x37DA40`（arr3/B 路径）也能 push 同一环（`0x37DB94` head）；不能把该环表当作录制期 arr2 的权威快照；主证据用 M1/M4/M5/M6 在录制期计数。
4. **`0x37DED0` 第二查环未覆盖**：它用 `w0=key`（callers `0x381A84/0x381C6C`；`0x381A50`/`0x381C20`），key 来源为 `cam` 其它字段（`[cam+0x1800]+8`/`cam+0x2E0C` 或 `cam+0x2434`，见 `0x4BBF20`/`0x4B9BE8` 路径）；A3 不覆盖它；C/C2' 只有在 caller key 与 commit 写入的 `P+0x6C` 同步时才能帮助。需 D6/单独修。
5. **consumer 语义审计边界**：`0x389390` 内 `status+0xC0` 只见非零门 `0x389674`；`0x38A020` 亦然；但不排除全局其它读者把 `status+0xC0` 当“键匹配槽”使用。A3 返回旧 key/同 AC 槽前需全局审计；C 返回的槽 `slot+4` 与当前 key 一致，语义风险更低。
6. **`0x37C400` 重复调用副作用 ○**：它对 P_obj 无写（已查 x22 基址无 store），但内部调 `0x3841F0/0x37BF50/0x38AA60/0x98B460/0x98B440/0x4CE910`；NOP dedup 下同 AC 重复调用是否完全幂等、是否影响其它状态/时序，需真机或更深 Unicorn/静态审计；C2' 可减少重复次数。
7. **更正**：
   - h3 §6 ② 的 `dedup_key @ 0x1_0FA3B428` **作废**（被 0x382E84 引用；0xFA3B42C 被 0x388AA0/0x388AEC 使用；整段是共享结构）。
   - h3 §1.3 “key≈AC+常数”仅作 last 样本现象，不能当同步定律；h3 §2.3/§6 的“0x37D7F4 在 0x37D7B4 路径、仅 CDC!=0”与本次逐指令一致，保留。
   - `0x37D9E0` prep、`0x37DC50` snapshot 均**不写 `+0x6C`**；M3 `rec_key` 是探针洞字段，不是固件落盘字段。
8. **未执行**：未连相机、未跑 `--apply`、未写 NAND/loader1/program#0/compress_pr、未改其它文档；Unicorn 临时脚本在 `/tmp/u141/`（`uc_commit.py`）。

---

## 7. 证据/地址索引

| 主题 | 地址/文件 | 依据 |
|---|---|---|
| commit/query 同调用顺序 | `0x376FE4 bl 0x37D5C0`；`0x377C18 bl 0x37DCD0`；`0x33AC40`×2；`0x33C434→0x33C444 bl 0x389390`；`0x38953C bl 0x37DE40`；`0x389544 str status+0xC0` | 本次逐指令/调用扫描 |
| 建槽键写路径 | `0x37D5C0`：`0x37D66C bl 0x27F730`；`0x37D684 CDD`；`0x37D68C–B4` cur/next；`0x37D730–79C` 主 build；`0x37D86C` push；`0x37D6D8 CDC`；`0x37D7B4`→`0x37D7F4 str w0,[x21,#0x6c]`（`0x37D7F0 ldr w0,[x22,#0xcc0]`） | 逐指令（◆）；M1 读数验证 |
| push | `0x37D86C–0x37D950`：head=`(head+1)&15`（`0x37D8F8–0x37D918`）；`0x37D930 strb 0`；`0x37D934 str w3,[slot+4]`；key=`arr2[cur]+0x6C`（`0x37D8F4`） | 逐指令 |
| commit | `0x37DCD0–0x37DE14`：dedup `0x37DCE4/E8`；写 dedup `0x37DD78`；`0x37C400` `0x37DDC0`；slot+4 key `0x37DDCC/D0`；memcpy P→slot+0x61D0 `0x37DDD4/D8`；byte0=1 `0x37DDF4/F8` | 逐指令；Unicorn 复现 |
| query | `0x37DE40–0x37DEBC`：key=`[P+0x6C]`（`0x37DE48`）；head/ring 字面量 `0x37DEC0`/`0x37DEC8`；`0x37DEA8–B0` byte0 csel；第二查环 `0x37DED0–0x37DF44`（字面量 `0x37DF48`/`0x37DF50`） | 逐指令；u136/u139 |
| snapshot | `0x37DC50–0x37DCA8`：`+0xB0←PD_CTX+0xAEAC`；`+0x3188←PD_CTX+0xDF86`；`+0xA8←u16+0xDF84`；`+0xAC←[PD_CTX+8]`（`0x37DC9C/A0`）；不写 `+0x6C` | 逐指令 |
| prep | `0x37D9E0–0x37DA20`：写 `arr2[cur]+0x74`、`+0x92=0`、`+0x98/+0xA0=0`；不写 `+0x6C/+0xAC` | 逐指令 |
| 回调/快照/Punit | `0x3796D0/0x3796E4`（A 冷路径→0x37DC50，Punit[8]=data）；`0x3465C0`（0x37D9E0 取 arr2[cur] 注册）；`0x376FD0/D4` promote；`0x3796F4/0x37976C` 调用 0x37DC50 | 逐指令；§119.24 |
| 字面量/全局 | Punit ptr file `0x379370`=`0x1_15C21A70`；arr2 `0x1_0FDFBE30`；ring `0x1_0FD61E18`；head `0x1_15C8898C`；cur/next `0x1_15C8898D/8E`；cam `0x1_172BC3E0`；dedup `0x1_0FA3B424`；f40 `0x1_0FA3B430`；status+0xC0 `0x1_15C89498`；AF ctx `0x1_15C0C1E0` | 字面量直读 |
| 不可用 spare 更正 | `0x10FA3B428` 被 file `0x382FE0` 字面量/`0x382E84` 读；`0x10FA3B42C` 被 `0x388AA0/0x388AEC` 用；0xFA3B410 等为共享结构 | 全镜像搜索+反汇编 |
| 60p/H5 读数 | `work/round11/mini5_read_60p_clean.json` | M1–M6/环/锚点 |
| 30p 对照 | `work/round11/mini4_read_30p.json`、`mini4_read_60p.json` | 计数对照 |
| 前序 | `h3_shadow_60p.md`(u139)、`pring_60p.md`(u136)、`p_and_98.md`(u109)、`443` §119.24/§119.25/§119.45、`work/s9port/probe/v95mini5/` | 结构/判据/探针接口 |
| Unicorn 验证 | `/tmp/u141/uc_commit.py`（临时） | stock/NOP/miss 三例 |

*本文件只写 `work/round11/h5_fix_design.md`；其它文档/探针/设备未改；未连相机、未跑 stage/apply、未写 NAND。*
