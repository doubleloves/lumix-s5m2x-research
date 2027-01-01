# round11 · u199：PD payload 写入链、block0/1 与 desc 表、4-phase 平面、T/行码/mode 与 `S+74`

> 2026-12-16 14:16–14:40｜**全程离线**：未连相机、未跑 `--apply`/stage、未写 NAND/EEPROM。只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B；`file = VA − 0x1_1CA36000`、`PA = VA + 0x3_00000000`），并复核 `work/round11/{score_zero_root.md(u194), grid_4119_4113.md(u195), state0_misc.md(u196), chain_master_20261216.md(u197), score_bitrow.md(u190), pdshape_other5.md(u183), other5_state8.md(u181), pring_60p.md, s74_range_why.md, af_flow_full.md}` 与 `pd2_read_60p_rec.json`。临时反汇编只在 `/tmp/u199/`；**只写本文件**。
>
> 证据级：**◆ 证实**（本轮逐指令/逐字节复核，或「◆ 静态 + ◆ 同轮读数」）｜**◇ 推断**（控制流+读数自洽，未见 live 单点）｜**○ 待证**（缺 live 值或本轮未拆到底）。**「引 uXXX」** = 本轮未重拆、沿用前文逐指令结论。

---

## 0. 一页纸结论（先看这里）

1. **payload 布局比前文多出两层（新，◆ 逐指令）**：`PD_CTX[slot]+8` 起的 `0xE2B0` 载荷不止「flag/ROI/两张块表」，而是**每块 4 个 u16 原始 ROI + 3 个 19×180 的 u16 平面（每面 `0x1AB8` B）**：
   - block0：raw ROI `slot+0x14..0x1B`（payload `+0x0C`）；**plane0** `slot+0x1C`（payload `+0x14`）、**plane1** `slot+0x1AD4`（payload `+0x1ACC`）、**plane2** `slot+0x358C`（payload `+0x3584`，即前文所说“4-phase 源”）；
   - block1：raw ROI `slot+0x504C..0x5053`（payload `+0x5044`）；plane0 `slot+0x5054`、plane1 `slot+0x6B0C`、plane2 `slot+0x85C4`（payload `+0x85BC`）。
   - 三面下标同为 `180*row + col + 2 + 45*b`（`b=0..3`，`180=4*45`，代码把行步长拆成 `row*139 + row*41`，相加恰为 180）。
   - **stage B（`0x37A3FC` 起）读 plane0/plane1 + 中间图 → 写 block `s16[779]`/`u32[779]`；stage C（`0x37A25C` 起）读 plane2 → 重建 `u8[779]` 位表**（§4）。
2. **4-phase 平面（plane2）与 plane0/1 都是外部完成侧写进 payload 的，app 自己不写**（◆ 静态）：app 内唯一写 payload 的地方是 `0x37AF10` 冷路径的 `memcpy(PD_CTX+slot*0xE2B8+8, [pkt+8], 0xE2B0)`（`0x37AFF0–0x37B014`）；plane2 在 app 内只有 stage C 读（`0x37A390`），没有写者。因此「60p 位表空/稀疏」首先应读 payload plane2，而不是先改阈值。
3. **`flag`/`recval`/`head` 链（◆）**：`0x379B58` 写 `block+0 = [flag_ptr+4]` 的**唯一条件是 `flag = payload[+0xADE0+8*iter] != 0`**（`0x379B4C–0x379B5C`）；`flag==0` 时连 ROI 都不写（保留 payload 原值）。`recval` 是 producer 放进 payload `+0xADE4` 的 u32；`head` 就是 `block+0`，与 `recval` 同一个字。`recv=1, recval=0, head=0` = **记录有效 + 记录值确为 0**（有效零值），不是“没有值/失败”。`recval=0` 的连带作用：`S+A4=(当前P+0xB0!=0)=0` → desc0 → 趟 0 主评 block0；`0x380560` 的 `|s16|` 门阈值降为 `W5C8C*(0+1)=50`；`0x3844F0` 的 `block+0≤2` 门成立。
4. **30p `head≠0` vs 60p `head=0` 的静态定位（◆ 链路 + ◇ 归因）**：当前 P 对象（`*[0x1_15C21A70]=Punit[0]`；视频为 arr2 槽，静照/arr3 为 `P_cur=0x1_0FDF8998`）+`0xB0` 是 `0x37DC50` 从 `PD_CTX+0xAEAC` 拷来的 **block0+0 = recval0**。所以 `S+A4` 字面上就是「**当前 P 的 block0 recval 是否非 0**」（`WCA6=0` 时；`WCA6≠0` 时改为 `desc[S+0xA0][0]`，`0x38942C–0x38945C`）。30p `S+A4=1` ⇒ 30p producer 把 `recval0` 写成非 0；60p `recval0=0` ⇒ 60p producer 写 0。**块选择差异是 producer 给的 `recval0` 驱动的，不是 app 另有“面有效位”**。app 里没有把 `recval0` 置 0/非 0 的写者。为什么 60p producer 给 0（真实零 vs 该块无数据）需读 block1 flag/recval 及 30p 同字段才能定（○，§2.4）。
5. **block0/block1 不是 face0/face1，而是 8-wide 的两半（每块 4 个 phase）（◆ 逐指令，新）**：每块 `u8[779]` 位表 `bit b` = 该格 plane2 的 phase b 非零；两块合起来 8 bit。`0x380560` 在 `arg10!=arg11` 时把 `block(arg10)+0x1254` 与 `block(arg11)+0x1254` 按字节 OR 后 popcount（`0x3808b8–0x380ca4`）。
6. **`0x381D90` 的“2 face×2 zone=4 次调用”要改写（◆ 逐指令，更正 u194/u197）**：外层 `w20=0,1` 固定跑 **2 趟**，内层按 `D+0x56` 个 zone 跑（本轮 2）；**两趟都用同一 desc，但块参数不同**：
   - **趟 0**：`arg10=arg11=desc[+0xC]`（`0x381E64–0x381EBC`、`0x382104–0x382128`）→ 只评主块；
   - **趟 1**：`[sp+0xb0]` 从 `desc+0xC` 加 4 到 `desc+0x10`（`0x3821C4–0x3821CC`），`arg10=desc[+0x10]`、`arg11=desc[+0xC]` → **主块 = desc[+0x10]，并与 desc[+0xC] 的块 OR = 两块全 8 bit**。
   - 故 desc0（`+C=0,+10=1`）：趟0=block0 单块；**趟1=block1 | block0（8 bit）**。desc1（`+C=1,+10=0`）：趟0=block1 单块；趟1=block0 | block1。
   - 前文「两个 caller 都 arg10==arg11 ⇒ 无 OR」只对趟 0 成立；**趟 1 一定 OR 两块**。「pass=23 来自 block1 路径」不能只归因 `0x382C38`，主路的趟 1 本身就在评 8 bit。
7. **desc 表（`0x1_1DF36CF8`，file `0x1500CF8`）是 10 项静态表，不是 2 项，也无运行时构造者（◆）**：每项 `0x14` B、5×u32；`S+A4=0/1` 只取前两项（`+C`/`+10` 为 (0,1)/(1,0)）；`S+A0` 可索引 0..9（helper `0x389F70` 取 `+4` 等字段；`WCA6!=0` 时 `S+A4=desc[S+A0][0]`）。字段 `[+0]`=face/type 索引（用于分类/重试记录）、`[+4]`=辅助索引（0/4/1..8，语义 ○）、`[+8]`=恒 2（用途本轮未定 ○）、`[+0xC]`=主 block、`[+0x10]`=次 block。**谁建：静态 rodata，无 app 写者**；只在 `0x388310`、`0x389440–0x38945C`、`0x389F70` 被读。
8. **`0x15C85810` 不是“未知外部全局输入”（更正 u190/u194/u197）**：它是 `0x379AE0` 内部的 **41×19 中间图暂存**（至少含 `+0x618 u32[779]`、`+0x1244 u16[779]` 两数组，另有 `+0` 附近 u16 行）；由 `0x379AE0` 的 stage A（`0x379C50–0x37A22C`）写入（`0x379F6C`、`0x379F78` 等），再由 stage B 第二段读（`0x37AAE4` `ldrh [x16]`、`0x37AB38` `ldr [x17]`）参与生成 `s16`/`u32`。位置恰在 `PD_CTX[7]+8`，但**不是第 8 个 PD 槽**（代码 `cmp slot,#6` 只收 0..6）。
9. **60p 当前最可能卡点（静态排序，◇/○）**：**两块（或两块 OR 后）的 plane2 phase-valid 在候选 5×3 窗内稀疏/为空，或 ROI/行列原点与候选窗错位**；「单纯块选择错」解释力下降，因为趟 1 已经 OR 两块，仍 `fail=4024/4047=99.4%`、last score window 15 B 全 0。次候选：h1v3 8-wide 的 8 phase 打包方式与消费端「2 块×4 phase、行步长 180、相步 45」不匹配；行数 13/19 与窗行 4..11 无交集已基本排除（u195）。**先读 plane2 两块的非零分布 + block0/1 flag/recval/ROI/位表，才能区分**（§6）。
10. **`S+74` 静态答案（◆ 公式；A–F 判别见 §5.5）**：`0x37DF60` 输出**不钳位**、只有 3 条路：① `base=[cand+4]` 原样返回（`W02 bit3=1`、`base∉[S+A8,S+AC]`、`P+0x58∉{1,2}`、`P+0x60==0`）；② mode1 `T[row] + trunc(P_A8·s16/(100000·P_60))`（`P_A8=u16[P+0xA8]`、`P_60=double[P+0x60]`）；③ mode2 `0x78ED00(P+0x8A, rowOff + ((P_A8·s16)<<16)/100000)`。`P+0x58` 写者 = `0x37D76C/0x37D774`（`0x37D5C0` 内）`0x78E7F0()&0xff`；`P+0x60` 只在 mode==1 时由 `0x37D954–0x37D964` 用 `0x78E590(w23, 0x7966D0())` 写。`S+74=3485` 若 `S+A8=9822` 虽低于下界，但 mode1 负 PD 项、base<A8 早退、或本轮 A8 改变都可能；`0x37DF60` 不钳位，故 **3485 本身不证明换算错**。`47728>AC=42081` 由 A（base>AC 早退）/C（T 外推）/D（PD 项大）/E（mode2）产生，须读 mode/T/s16/P_60/base 复算。
11. **历史更正**：见 §7（含 OR 误判、block≠face、`0x15C85810` 来源、`0x37AF10` 热路径还拷 block1、stage A/B/C 结构、`0x37A3FC` 读的是 plane0/1 而非 plane2）。

---

## 1. 地址口径与 payload 结构（◆，本轮重拆）

### 1.1 对象/地址表

| 对象 | VA | 说明 |
|---|---|---|
| `S` | `0x1_15C893D8` | `S+A4=+0xA4`、`S+A0=+0xA0`、`S+70=+0x70`、`S+74=+0x74`、`S+78=+0x78`、`S+A8/AC=+0xA8/+0xAC`、`S+B0=+0xB0`、`S+D0=+0xD0`、`S+12/14=+0x12/+0x14` |
| `D` | `0x1_15C89050` | zone rect `D+0x45+4z`={col0,row0,W,H}；`D+0x56`=zone 数；`D+0x58`=shape |
| `W` | `0x1_0F870000` | `W5C80=+0x5C80`、`W5C82`、`W5C84`、`W5C86`、`W5C88`、`W5C8A`、`W5C8C`、`WCA6=+0x5CA6` |
| `PD_CTX[slot]` | `0x1_15C22500 + slot*0xE2B8`（slot 0..6；7 槽） | slot6 = `0x1_15C77550` |
| `Punit` / 当前 P / `P_cur` | `Punit=0x1_15C21A70`；`Punit[0]`=当前 P（视频=arr2 槽，`0x376FCC–0x376FD4` 把 `[8]→[0]`；静照/arr3=`0x1_0FDF8998`） | 当前 P：`+0x58` mode、`+0x60` P_60、`+0xC..+0x58` 行码、`+0x7C/80/84` 锚点、`+0xA8`、`+0xB0` block0 快照。**`0x1_0FDF8998` 只是 arr3 槽，视频轮不要假定当前 P 就是它** |
| `P_ring` 槽基 `R` | `0x1_0FD61E18 + slot*0x96B8`（16 槽） | `P_obj=R+0x61D0`、block0=`R+0x6280`、block1=`R+0x7AEC`、`T[19]=R+0x616C`、`K=R+0x61B8` |
| 回调表（7×16 B） | `0x1_15C21E88`（literal `0x37B238`） | `{arg0, fn}`；`0x37AF10` 尾调 `fn([table+slot*16], &{status, PD_CTXslot})` |
| 0xDC 请求环（7×0xDC） | `0x1_15C21EF8`（literal `0x37B698`） | 当前槽 byte `0x1_15C8706D`；`0x37B240` 组包→`0x849740` |
| 请求就绪/状态字 | `0x1_15C21E80` | `0x37B6A0` 置 1、`0x37B720` 置 2、`0x37B630` 清 0 |
| 暂存图（41×19 中间图） | `0x1_15C85810`（literal `0x37AEE0`） | 见 §4.3；位于 `PD_CTX[7]+8` 但独立于 7 槽环 |
| desc 表 | `0x1_1DF36CF8`（file `0x1500CF8`） | 10×0x14 B 静态表（§3.4） |
| 回调 A / B | `0x3796D0`（视频，冷体 `0x3796E4`）/ `0x379730`（静照/arr3） | 冷路径里先 `0x37DC50` 快照；视频 `desc+8==0`→A，静照 `+8==1`→B（`0x37998C–0x37999C`） |
| 完成回调 | `0x37AF10` | 由 `0x37B240` 写进 `0x849740` 描述符 `+0x110/+0x118`（VA `0x1_1CDB0F10`，literal `0x37B628`） |
| 快照 | `0x37DC50` | `memcpy(dst+0xB0, src+0xAEAC, 0x30D8)`、`+0xDF86→+0x3188(0x30B)`、`+0xDF84→+0xA8`、`+8→+0xAC` |
| commit | `0x37DCD0` | `0x37C400`、拷 block1 ROI→`R+0x6168`、`P_obj=R+0x61D0` |
| 位表重建 | `0x379AE0` | stage1 块头/ROI（`0x379B4C–0x379C4C`）→ stage A 暂存图（`0x379C50–0x37A22C`）→ stage B s16/u32/ROI（`0x37A3FC–0x37A9E0`）→ stage C 位表（`0x37A25C–0x37A3E4`） |
| 行码 | `0x37C090` | 写 `P+0xC+4i`（19×u32） |
| T 表 | `0x37C400` | 写 `R+0x616C+4i`（只写 block1 ROI 行） |
| S+74 换算 | `0x37DF60` | 见 §5 |

### 1.2 `PD_CTX[slot]`（= slot 基，payload 从 `+8` 起）字段全表（◆）

> `payload_off = slot_off − 8`。下表同时给 slot 相对偏移与 payload 相对偏移（便于对照 producer 载荷）。

| slot 偏移 | payload 偏移 | 大小 | 内容 | 写者/读者 |
|---:|---:|---:|---|---|
| `+0x00` | — | u32 | status：冷=`request+4`=1；热=`incoming_status+0x100` | `0x37AF68`、`0x37B1CC` |
| `+0x08` | `+0x000` | u32 | src8（载荷首 u32；本轮=6）；`P+0xAC` 来源 | 拷贝自 `[pkt+8]`；`0x37DC9C` 读 |
| `+0x14` | `+0x00C` | 4×u16 | block0 raw ROI `{W_raw,H_raw,col_raw,row_raw}` | 冷 `memcpy`；`0x379B60–0x379BAC` 读 |
| `+0x1C` | `+0x014` | 0x1AB8 | **block0 plane0** u16（phase 值；`0x7FFF`=哨兵） | producer；stage B `0x37A538` 读 |
| `+0x1AD4` | `+0x1ACC` | 0x1AB8 | **block0 plane1** u16（phase 质量/辅助；`>0xC7` 计数门） | producer；stage B `0x37A540` 读 |
| `+0x358C` | `+0x3584` | 0x1AB8 | **block0 plane2**（前文“4-phase 源”；`u16!=0`→bit b） | producer；stage C `0x37A390` 读（**无 app 写者**） |
| `+0x504C` | `+0x5044` | 4×u16 | block1 raw ROI | producer；`0x379B60–BAC`（x8+=0x5038）读 |
| `+0x5054` | `+0x504C` | 0x1AB8 | **block1 plane0**（= block0 plane0 + 0x5038） | producer；stage B 读 |
| `+0x6B0C` | `+0x6B04` | 0x1AB8 | **block1 plane1** | producer；stage B 读 |
| `+0x85C4` | `+0x85BC` | 0x1AB8 | **block1 plane2**（前文“4-phase 源 block1”） | producer；stage C 读 |
| `+0xA07C` | `+0xA074` | 8 B | block1 plane2 之后紧邻字段；stage C 收尾 `0x37A288–0x37A2A4` 读 | ○ 语义 |
| `+0xADE8` | `+0xADE0` | 1 B(+3) | **flag0**（`[+0]` 有效字节，`+4`=recval0） | producer；`0x379B4C` 读；`0x37AF10` 尾回调只用 status |
| `+0xADEC` | `+0xADE4` | u32 | **recval0** | producer；`0x379B58` 写 block0+0；stage A `0x379CE0` 读 |
| `+0xADF0` | `+0xADE8` | 1 B(+3) | **flag1** | producer；`0x379B4C` 读 |
| `+0xADF4` | `+0xADEC` | u32 | **recval1** | producer；`0x379B58` 写 block1+0；stage A 读 |
| `+0xAE00..+0xAE9F` | `+0xADF8..` | — | stage A 读取的 header 字段（`0x379CA4` `[slot+0x8008+0x2DF8]`=`slot+0xAE00` 等，本轮未全拆） | ○ |
| `+0xAEAC` | `+0xAEA4` | 0x186C | **block0 基**：`+0` u32 head/recval、`+5` col0、`+6` row0、`+7` W、`+8` H、`+0xA/+0xC` u16、`+0x10` s16[779]、`+0x628` u32[779]、`+0x1254` u8[779] 位表 | `0x379B4C–BAC`、`0x379AE0`、`0x37AF10`、`0x37DC50` 快照 |
| `+0xC718` | `+0xC710` | 0x186C | **block1 基**（同布局）；热路径整块拷此区 | `0x37AFB8–0x37AFDC` |
| `+0xDF84` | `+0xDF7C` | u16 | A8 源（=9822；→`P+0xA8`）；**写者 = `0x379AE0` 收尾 `0x37A2B0`，源 `u16[req+0xB2]`** | app 写；`0x37DC90` 读→`P+0xA8` |
| `+0xDF86` | `+0xDF7E` | 0x30B | 覆盖图（→`P+0x3188`） | producer；`0x37DC74` 拷 |

> 校验：`0xAEAC + 0x186C = 0xC718`；`0xC718 + 0x186C = 0xDF84`；`0x37DC50` 的 `0x30D8 = 2×0x186C` 正好是 block0+block1。`0x37A350 x9=0x1AC0`、`0x37A26C x22=0x281C`：`2*0x1AC0=0x3580`、`2*0x281C=0x5038`，即为 4-phase 基址/块跨距的来源。

---

## 2. Q1：PD payload 写入链与 flag/recval/head 语义

### 2.1 谁提交、谁完成、谁写 payload（◆ 控制流）

```
AF 主循环/帧任务                     app                             外部完成侧（○ 组件名）
0x38A5B8 bl 0x379800  ──┐
                        ├─ 0x37B650 取 0xDC 请求槽（0x15C21EF8+idx*0xDC，idx←[0x15C8706D]）
                        ├─ 填请求（slot/ROI/几何/暗角/…；req+4=1、req+0xC4=s16 delta、req+0xB2/…）
                        └─ 0x37B6A0 注册 {arg0, cb} 到 0x15C21E88[slot]，置 [0x15C21E80]=1
0x37B240（读 [0x15C21E80]；1=提交）─ 组 0xDC 描述符 → 0x37B590 取 0x37AF10 → 0x37B59C bl 0x849740
                                                             │
                                      0x849740 发送/下发 ──→ 产数/完成（CE/PAS/PBLM/DTO…，○）
                                                             │ 回调 x0=请求槽, x1={u32 status, payload* @+8}
                                                             ▼
                                                       0x37AF10（唯一处理入口；无 BL 调用者）
```

- `0x37B240` 入口读 `[0x1_15C21E80]`：`1`→`0x37B2A4` 提交；`2`→清 0 后走另一支；其它也走另一支（`0x37B254–0x37B268`）。
- 请求槽 `0xDC` 由 `0x37B650` 取：`w1 = ([0x15C8706D]+1) % 7`，写 `[0x15C21EF8 + w1*0xDC]` 的 `u16` 槽号，并读回 byte。`0x37B720` 会清 `PD_CTX[slot][0]=0`。
- `0x37AF10` **无静态 BL、无函数指针字面量引用**：它只通过 `0x37B594 stp x23, x0, [sp,#0x110]`（`x0=[0x37B628]=0x1_1CDB0F10=0x37AF10`）写进交给 `0x849740` 的描述符；`0x849740` 侧在完成时以 `x0=请求槽, x1=完成包` 回调（◆ 静态；`0x849740`→…→PBLM→`0x1D2D6F10` 为 u197/trial_error_ledger C-03 的旧证据，○）。
- 因此 **payload 的 flag/recval/raw ROI/plane0/1/2/A8/cover 全部由完成侧写入 `[x19+8]` 所指向的缓冲**；app 只读/拷贝/转换。app 内没有任何指令写 `payload+0xADE0/0xADE4` 或 plane0/1/2（◆ 静态扫描：`0x37AF10/0x379AE0` 对 `slot+0x14/0x1C/0x1AD4/0x358C` 等只有 load）。

### 2.2 `0x37AF10` 冷/热路径逐步（◆ 逐指令，修正 u190 摘要）

入参：`x0`=请求槽（`0xDC` B，先 `memcpy` 到 `sp+0x54`，`0x37AF18–0x37AF2C`）；`x1`=完成包（`[x1]`=incoming status，`[x1+8]`=payload 指针）。`slot = u16[sp+0x54]`，`>6` 报错（`0x37AF38–0x37AF3C`）；`x20 = slot*0xE2B8`。

| 路径 | 指令 | 行为 |
|---|---|---|
| **冷** `status==0` | `0x37AFF0–0x37B014` | `memcpy(PD_CTX+slot*0xE2B8+8, [x19+8], 0xE2B0)`：整块 payload 进入 PD_CTX |
| | `0x37B020–0x37B02C` | `0x379AE0(sp+0x106, sp+0x110, PD_CTXslot+8)`：传 `arg0=req+0xB2`、`arg1=req+0xBC`、`arg2=PD_CTXslot+8`；三阶段重建 block 头/ROI、s16/u32、位表（§4） |
| | `0x37B030–0x37B0A0` | 全局/QH 检查：`[0x37B208]+0x2F4F` bit2；比 `src8=PD_CTX+8` 与 `[0x37B210]=0x15C87074`；计 `[0x37B218]=0x15C21E7C` 与 `[0x37B220]=0x15D5FEF0+0x1138/1139`（○ 语义） |
| | `0x37B0A4–0x37B18C` | 取 `w9=ldrsh[sp+0x118]=s16[req+0xC4]`（=请求里预计算的 delta，`0x379938` 写）；`w9!=0` 时对 **block0/block1 的 ROI 内每个 `s16!=0x7FFF`** 加 `w9`（`0x37B154–0x37B164`；地址=`PD_CTX+slot*0xE2B8+block*0x186C+0xAEBC+2*idx`） |
| | `0x37B1CC–0x37B1D4` | `PD_CTX[slot][0] = u32[sp+0x58] = req+4`；`0x379800` 把 `req+4` 置 **1**（`0x379838–0x37983C`）→ 冷完成 status=1 |
| | `0x37B1DC` → `0x37AF70` | 汇入公共尾（回调 + block1 拷贝） |
| **热** `status!=0` | `0x37AF68–0x37AF6C` | `PD_CTX[slot][0] = incoming_status + 0x100`（不调 `0x379AE0`、不重建、不快照） |
| | `0x37AF90–0x37AFB4` | 调 `0x15C21E88[slot]` 回调（视频 `0x3796D0`；静照 `0x379730`），参数 `{status, PD_CTXslot}` |
| | `0x37AFB8–0x37AFDC` | `memcpy(PD_CTX+slot*0xE2B8+0xC718, [x19+8]+0xC710, 0x186C)`：**热路径也把 payload 的 block1 区整块拷入**（前文“热只写 status 与 face1”不完整；block1 是直接拷贝、不重建） |
| **公共尾**（冷/热都到） | `0x37AF70–0x37AFB4` | 写 `sp+0x40`=incoming status、`sp+0x48`=PD_CTX slot ptr；调 `0x15C21E88[slot]` 的 `{arg0, fn}`。**冷路径在 `0x37AF90` 时 `0x379AE0` 已跑完**；回调 A/B 入口检查 `[x1]`（=`sp+0x40`）：`==0` 才进冷体调 `0x37DC50`（视频 0x3796E4/静照 0x379764），`!=0`（热）直接 return（`0x3796D0–0x3796E0`、`0x379730–0x379748`） |
| | `0x37AF84–0x37AF8C` | `[0x37B230]=0x15C8706C` 写当前 slot 字节（QH/追踪用） |

> 结论：**冷完成 = 拷贝整块 payload + `0x379AE0` 重建 + s16 delta + status=1 + 回调快照**；**热完成 = status=status+0x100 + 回调 + block1 原样拷贝**。`0x37AF10` 不写 flag/recval/4-phase。

### 2.3 `0x379B58` 条件与 recval/head 语义（◆）

- **条件**（`0x379B4C–0x379B5C`）：`x10 = payload+0xADE0 + 8*iter`（iter=0/1 → flag0/flag1）；`ldrb w0,[x10]`；`cbz` 跳过；`!=0` 才：
  ```
  block(iter)+0 (u32) = [x10+4] = payload[+0xADE4+8*iter] = recval(iter)
  ```
  即 `0x379B58 ldr w3,[x10,#4]; 0x379B5C str w3,[x7]`，`x7=block(iter)`。
- `flag==0`：**不写 block+0，也不写 block+5..+8**；block 头/ROI 保留 payload 原值（可能全 0/旧值）。`0x379AE0` 随后对 flag==0 的块也不跑 stage B/C（`0x37A238`、`0x37A274–0x37A27C`）。
- `recval` 语义（◆ 角色 + ◇ 物理义）：
  - `head = block+0 = recval`（同一字），不是块计数/面号；当前 P 对象 `+0xB0 = PD_CTX+0xAEAC = block0+0 = recval0`（快照仅取 block0+0 作 `+0xB0`）。
  - 角色 1：`0x380560` 的 `|s16|` 门阈值 `= W5C8C*(block+0+1)`（`0x380924–0x380930`；`W5C8C=50`，recval=0→阈值 50）。
  - 角色 2：`0x3844F0` 读 `block[idx]+0`，`≤2` 时清 `state+0x1C`（u196 引）。
  - 角色 3：stage A 把 `recval0/1` 作为循环输入（`0x379CE0 ldr w0,[x6]`，`x6=slot+0xADEC/+0xADF4`，每轮 +8）；当 `w0` 低字节 `+1` 作除数（`0x379CE8–0x379CF0`）并影响写入暂存图的值。→ recval 是 producer 给的**块级记录值/基准量**（低 8 位参与归一化），物理单位/含义 ○。
  - 角色 4：`0x381D90` 收尾 `0x382234–0x382258`：`w1 = u16[当前P+0x8E]*u16[S+0xBC]`；`recval = u32[当前P+block*0x186C+0xB0]`；`out+0x74 = w1*(recval+1)`（s16 截断；`0x382254 madd w1,w0,w1,w1`）。◇ 语义（像“尺度×记录值”）。
- **为什么 60p `recval0=0` 而 30p `head≠0`**：
  - `S+A4` 写者 `0x38942C–0x38945C`：`x22=*[0x15C21A70]=Punit[0]`（当前 P）；`w1 = u32[x22+0xB0]`；`WCA6=[W+0x5CA6]`；`WCA6==0` → `S+A4 = (w1!=0)`（`0x389938–0x389940`）；`WCA6!=0` → `S+A4 = desc[S+0xA0][0]`（`0x389440–0x38945C`）；`x22==0` 时跳过写（`0x389428`）。
  - 所以 **`S+A4` 字面就是 `block0 的 recval 是否非 0`**（WCA6=0 时）。30p `S+A4=1` ⇒ 30p `recval0≠0`；60p `recval0=0` ⇒ `S+A4=0`。这是 producer 载荷值的直接后果，不是 app 的独立“面有效位”。
  - `recv=1`（flag0=1）已证记录有效；`recval=0` 是**有效零值**。若 60p 只是 block0 没数据（数据在 block1），producer 仍可把 flag0 置 1、recval0 置 0；若 60p 真实记录值就是 0，则同样是有效零。**静态不能区分**，必须读 60p 的 `flag1/recval1` 与 30p 的 `recval0/1`（§6 判据）。
  - 注意：30p `S+A4=1` 只证明 30p 末拍当前 P 的 `+0xB0≠0`（`recval0≠0`），不保证整轮恒 1；直方图未采（○）。

### 2.4 冷完成/快照/热完成在 13:37 轮的读数对账（◆）

| 读数 | 解释 |
|---|---|
| `0x37AF10` cold=941/941、hot=0 | 每次都是冷完成；`0x379AE0`、`0x37DC50` 都跑（941 次） |
| SNAP `status=1` | 冷路径 `req+4=1` 写入（◆ 指令） |
| `recv=1` | `PD_CTX+0xADE8`=flag0=1 → block0 头/ROI 写入、stage B/C 都执行 |
| `recval=0` / `head=0` | `0x379B58` 把 recval0=0 写入 block0+0；有效零值 |
| `W/H=41×19` | block0+7/+8 来自 payload `u16[slot+0x14]/[+0x16]`：`W=min(raw,41)`、`H=raw>>2`（raw<0x4D 否则 19）；`0x379B8C–0x379BAC` |
| `S+A4=0` | 当前 P `+0xB0 = block0+0 = 0`，自洽 |
| `src8=6` | `PD_CTX+8`=payload 首 u32=6；与 `0x37B030–0x37B0A0` 的 QH/比较逻辑相关（○ 语义） |

---

## 3. Q2：block0/block1、desc 表与 `0x381D90` 的 4 次调用

### 3.1 先纠正结构：block0/1 是 8-wide 的两半，不是 face0/face1（◆）

1. **每块 4 bit**：stage C 对每格读 plane2 的 4 个 phase（`0x37A390 ldrh w4,[x1,#4]`），`w4!=0` 则 `orr w1,w8<<w2`（`w8=1`，`b=0..3`），写 `block+0x1254+row*41+col`（`0x37A394–0x37A3C4`）。→ block0 4 bit + block1 4 bit = 8 phase。
2. **`0x380560` 可合并两块**：`arg10` 选主块、`arg11` 为 OR 块；`arg10!=arg11` 时 `x27=block(arg11)`（`0x3808b8–0x3808E0`），循环里 `ldrb [x19+0x1304+idx]`（=`block(arg10)+0x1254+idx`）与 `ldrb [x22+0x1254+idx]`（=`block(arg11)+0x1254+idx`）`orr`（`0x380C88–0x380CA4`）。
3. **h1v3 是 8-wide**（SDM10：`+8A=1,+8C=0,+8D=1,+8E=1`，`tPdaf=(13,235,2,4,0)`，`d1=d2=1`）；h1v1 是 7-wide（SDM1：`tPdaf=(13,81,2,12)`，`d1=d2=12`）。消费端没有 7/8-wide 分支，恒 2 块×4 phase；producer 只能通过 plane/ROI/flag 改变结果。
4. **face 的含义**：`0x381D90` 外层 `w20=0,1` 是**两趟评估**（前文记 face）；两趟输出记录在 `out+0x38*w20+0x1c*zone`，最终 `out+0x85`=选中趟、`out+0x86`=选中 zone、`out+0x80`=码。**它并不对应 block0/block1**：同一趟内对 zone 调用同一组块参数（§3.2）。

### 3.2 `0x381D90` 的 2 趟 × 2 zone 与块参数（◆，更正 u194/u197）

- 入口 `0x381D90(x0=R, x1=&ctx, x2=&out)`；`x24=[x1]`=desc（`0x3883CC` 算出 `desc+0x14*S+A4`）；`x26=[x1+0x20]`=D；`[sp+0xdc]=[desc+0xC]`（`0x381E64–0x381E68`）。
- 外层：`w20=0`（`0x381EA0`），`[sp+0xb0]=desc+0xC`（`0x381E9C–0x381EA4`）；每趟 `w3=[sp+0xb0]` → `[sp+0xf0]`（`0x381EB4–0x381EBC`）。
- 内层 zone：`w26=0..[D+0x56)-1`；每 zone 在 `0x3820E0–0x382144` 调 `0x380FB0`，栈参：
  - `[sp+0x10] = [sp+0xf0]`（`0x382124–0x382128`）= 本趟 block（arg10）
  - `[sp+0x18] = [sp+0xdc]`（`0x382104–0x38210C`）= desc[+0xC]（arg11）
- 趟尾（`0x3821C4–0x3821D0`）：`[sp+0xb0] += 4`（desc+0xC→desc+0x10）；`x20=[sp+0xa8]`（当前趟号）；`x20!=0` 退出，否则 `x20=1` 回 `0x381EB0`。→ 固定 2 趟。
- `0x380FB0` 内（`0x380FD8–0x380FF4`、`0x380FE8–0x380FF4`）则 `block(arg10)=P_obj+arg10*0x186C+0xB0`；`0x381044–0x381060` 把 `arg10`→`0x380560` 的 `[sp+8]`、`arg11`→`[sp+0x10]`；`0x380560` 内主块=arg10、OR 块=arg11（§3.1）。
- 调用计数对账：`2 趟 × 2 zone = 4 次/Y1`；`Y1=1037` → 期望 4148，实测主搜索 4073（98.2%）、SCORE 4047（3.90/Y1）→ **两趟都跑**（◆ 读数+控制流）。

| desc 索引 | `+0xC` | `+0x10` | 趟0（arg10,arg11） | 趟1（arg10,arg11） | 效果 |
|---|---:|---:|---|---|---|
| 0（60p S+A4=0） | 0 | 1 | (0,0) → block0 | (1,0) → block1 **OR** block0 | block0 单评 + 两块 8-bit 合评 |
| 1（30p 末拍 S+A4=1） | 1 | 0 | (1,1) → block1 | (0,1) → block0 **OR** block1 | block1 单评 + 两块 8-bit 合评 |
| 2..9 | 0 | 1 | (0,0) | (1,0) | 同 desc0 |

> **推论**：60p 的 `fail=4024/4047` 包含趟 0（block0）与趟 1（block1|block0）。即使 block1 有值，趟 1 也应能 popcount 到；实测仍 99.4% 失败且末窗 15 B 全 0 ⇒ **不能只用「块选择错」解释**，必须看两块位表/plane2/ROI/候选窗对齐（§4.4、§6）。

### 3.3 `0x381D90` 的输出与码（◆ 相关指令）

- `out+0x80` = 最终码（初始化 6：`0x381E4C`；结束写 `0x3825D0`）；`out+0x85`=选中趟、`out+0x86`=选中 zone（`0x3825B8–0x3825CC`）。
- 每 zone 默认码 6（`0x3820B8 str w1=6,[x0+4]`）；`W 或 H=0` → 码 5（`0x3821E0`）；`D[zone]+0x36E` 非 0 → 另一支；最终由 `0x388310` 按码更新 `S+70/74/76/78`（main=0/1 才写 `S+70/74`，other 2..5 不写）。
- `0x380FB0` 候选扫描过滤（引 u183/u195）：`record+0xC>60` 跳过（`0x3806EC`）、`block(arg)+0x628+4idx>1` 跳过（`0x380708–0x380710`）；`|s16|` 门用 `block(arg10)+0`。

### 3.4 desc 表（`0x1500CF8`）逐项与字段（◆ 静态）

| idx | `[+0]` | `[+4]` | `[+8]` | `[+0xC]` | `[+0x10]` | 备注 |
|---:|---:|---:|---:|---:|---:|---|
| 0 | 0 | 0 | 2 | 0 | 1 | 60p `S+A4=0` 用；主块0、次块1 |
| 1 | 1 | 4 | 2 | 1 | 0 | 30p 末拍 `S+A4=1` 用；主块1、次块0 |
| 2 | 2 | 1 | 2 | 0 | 1 | |
| 3 | 3 | 2 | 2 | 0 | 1 | |
| … | … | … | … | … | … | |
| 9 | 9 | 8 | 2 | 0 | 1 | 表到 `0x1500DC0` 结束（10×0x14） |

- `[+0]`：face/type 索引；`0x381D90` 用它分类（`desc[0]==0 或 2..9` vs `==1`：`0x381E6C–0x381E84`、`0x382148–0x382168`）；u194 引「重试记录 `0x15C88FD8 + 6*desc[0] + 3*zone`」；`WCA6!=0` 时 `S+A4=desc[S+A0][0]`。
- `[+4]`：辅助索引（0/4/1..8）。helper `0x389F70`：`idx=S+0xA0`（`[0x389FA0]=S`），返回 `desc[idx*5 + w0 + 1]`，即 `[+4]` 起可越到后续字段；w0 选择字段。语义 ○。
- `[+8]`=恒 2：本轮未在 `0x381D90` 找到直接读（zone 数来自 `D+0x56`）；○。
- `[+0xC]`/`[+0x10]`：**主/次 block**，由 §3.2 证明。
- **谁建**：app 内无写者；只有 3 处读（`0x388ED0`、`0x389F10`、`0x389F98`）。静态表，无需运行时构造。

### 3.5 「block1 有值而 block0 空」怎么判

- 若 block1 有值、block0 空，且 `flag1=1`：
  - 趟 0（desc0，arg10=arg11=0）评 block0 → 必低分；
  - 趟 1（arg10=1, arg11=0）评 **block1|block0** → 应能得分（除非候选窗落在 block1 的 ROI/有效区之外）。
  - 实测总分仍 99.4% fail ⇒ **要么 block1 也空/稀，要么两张表的有效区与 5×3 候选窗错位**；不能把失败归给“块选错”。
- 若 block1 有值但 `flag1=0`：`0x379AE0` 不重建 block1，block1 的位表是 payload 原值；`0x381D90` 趟 1 仍会 OR 它（`0x380560` 不检查 flag）。此时若要「按设计」用 block1，还须 flag1 正确。
- **设计如此还是块选错**：从代码看，desc 的主/次块 + 趟 0/趟 1 是显式设计（趟 0 单块、趟 1 合评）；30p/60p 的差异只来自 `S+A4`（即 block0 recval）→ desc0/1。**若最终证明 block0 空、block1 密，那是 producer 的 recval0=0 把 desc 选成 0，并非 app 把 block 选坏**；但趟 1 仍合评，故还要看 ROI/窗口。建议诊断顺序：先读两块，再决定是否做诊断性单变量（§6）。

---

## 4. Q3：3 个平面与“4-phase 源”的布局、写入者、h1v3/h1v1 差异

### 4.1 布局与公式（◆ 逐指令）

- 每块 3 个 19×180 u16 平面，每面 `19*180*2 = 6840 = 0x1AB8` B；三面占 `0x5038` B。块间跨距 `0x5038`（`0x37A26C x22=0x281C`，u16 单位；`0x379B2C x13=0x5038`）。
- 面内下标：`idx_u16 = 180*row + col + 2 + 45*b`（`b=0..3`）。**代码分解**：`0x37A334 w0=0x8b(139)`，`0x37A338 w13=row*139`；`0x37A330 w11=row*41+col0+W`；`0x37A360 w6=-col0+w11=row*41+col`；`0x37A378 w3=(row*139+2)+w6 = 180*row+col+2`；`0x37A3B0 w3+=45` 每 phase；`0x37A3D8 w13+=0x8b` 每 row。→ **180 = 139 + 41 = 4×45**；+2 为列偏置。
- 地址（block0/1 通用，`slot=PD_CTX[slot]` 基）：
  - plane0：`slot+0x1C+2*(180*row+col+2+45*b)`（+block*0x5038；block1 基 `slot+0x5054`）
  - plane1：`slot+0x1AD4+2*(...)`（block1 `slot+0x6B0C`）
  - plane2：`slot+0x358C+2*(...)`（block1 `slot+0x85C4`）
- 三面超界保护：stage B/C 均按 `block+5..8`（col0,row0,W,H）循环（`0x37A2FC–0x37A318`、`0x37A404–0x37A418`），ROI 由 payload raw ROI 生成并被 stage B 调整（`0x37A85C–0x37A9E0`，引 u190 `0x37A9B0–0x37A9DC`）。

### 4.2 stage C：位表重建（◆）

`0x37A25C` 起，按 `w21=0,1` 两块循环；`x23=[sp+0xe8]`（flag 指针）；`[x23]!=0` 才：
1. `memset(block+0x1254, 0, 0x30B)`（`0x37A2EC–0x37A2F8`；`x20=slot+8+block*0x186C+0xC0F8`）。
2. 读 `block+5..8`（`0x37A2FC–0x37A318`，`[x20-0x124F]`=col0、`-0x124E`=row0、`-0x124D`=W、`-0x124C`=H）。
3. 对 ROI 每格（`row0..row0+H-1`、`col0..col0+W-1`）：
   - `ldrb w0,[x10+w5+0xC0F8]`（当前位表字节，`x10=slot+8+block*0x186C`）；
   - 4 个 phase：`addr = slot+0x358C+block*0x5038+2*(180*row+col+2+45*b)`（`0x37A384–0x37A390`，`x9=0x1AC0`、`x1+4`）；
   - `u16!=0` → `orr w1, w0, (1<<b)`（`0x37A394–0x37A3A8`）；
   - 写回 `block+0x1254+row*41+col`（`0x37A3BC–0x37A3C4`）。
4. 收尾 `0x37A288–0x37A2C4`：若 `u32[slot+0xA07C]!=0`，读 `ctx=[0x37AEE8]` 的 `[ctx+0x818]` 字节 bit0（`0x37A298–0x37A2A4`）；命中则跳 `0x37AD28`；随后 `0x37A2AC–0x37A2B4` 把 `u16[[sp+0xF8]]`（=`req+0xB2` 的 u16）写入 `slot+0xDF84`（A8 源），并清 `block0+4`/`block1+4` 字节（`0x37A2BC`/`0x37A2C0`）。

**结论**：位表 `bit b` 只由 **plane2** 决定；plane2 空 → 位表全 0；plane2 在错误行/相布局 → 位表稀疏/落错。

### 4.3 stage A/B：plane0/1 与中间图 `0x15C85810`（◆ 结构，◇/○ 细节）

- **stage A**（`0x379C50–0x37A22C`）：
  - 读请求槽字段（`0x379CA4–0x379CC8`：`slot+0xAE00`、`+0xAE5C`、`+0xAE6C` 等）、`recval0/1`（`0x379CE0` 的 `x6=slot+0xADEC/+0xADF4`）、调用 `0x790DB0/0x790DC0/0x790420`（`0x379E20–0x379E48`、`0x379FD4`）。
  - 把结果写入 **全局暂存图 `0x15C85810`**：`0x379F6C str w0,[x20]`（`+0x618 + 4*(41*row+col)`）、`0x379F78 strh w0,[x27+0x1244]`（`+0x1244 + 2*(41*row+col)`）。
  - 另有行搬移/对齐循环（`0x37A020–0x37A0C0`：源 `x3=[0x37AEE0]=0x15C85810`，读 `+0x618` u32、`+0x1244` u16、`+0` 附近 u16；写 `+0x1244` 与 `+0x618` 行）。
  - 另读 `cam`/`W` 等全局（`0x37AED0=0x1_172BC3E0`、`0x37AED8=W`）；`0x15C0C1E0`（ctx）只在本函数 stage C 收尾读（`0x37A298`）。
  - 注意：stage A 也读写 payload 的 `0xDF7E` 邻域（覆盖图区，`0x37A078–0x37A090`），但**不写 plane0/1/2**。
- **stage B**（`0x37A3FC–0x37A9E0`，每块 flag!=0 才跑）：
  - `x30=block*0x281C`、`x7=block*0x281C`（u16 索引）；每格读 **plane0** `[x1+0x14]` 与 **plane1** `[x1+0x1acc]`（`0x37A530–0x37A544`；对 row0=col0=0 即 `slot+0x20/slot+0x1AD8`）。
  - 4 个 phase 做排序/筛选：`w4==0x7FFF` 跳过（`0x37A548`）、`w1>0xC7` 计数（`0x37A560–0x37A564`）、4 元素冒泡排序（`0x37A578–0x37A5D4`）。
  - 第二段（`0x37AAE4–0x37AB50`）读暂存图 `ldrh [x16]`（`+0x1244` 区）、`ldr [x17]`（`+0x618` 区），算最终 `s16` 写 `block+0x10+2*idx`（`0x37AB80`）；按 `w6`（phase 质量/计数）与 `0xC7/0x9F` 门写 `block+0x628+4*idx` 的 u32 状态（`0x37AB94–0x37ABBC`；0/1/3 等）。
  - 同时用 `x20`（block 号）与 `block+5..8` 调整 ROI：`0x37A85C–0x37A9E0`（引 u190：`0x37A9B0–0x37A9DC` 最终写 ROI）。
  - **因此 `s16`/`u32` 不是 plane 的直接拷贝**；它们由 stage A 中间图 + plane0/1 共同产生。`plane2` 仅用于位表（stage C）。
- 物理义（◇/○）：plane0 像 phase 值（`0x7FFF` 哨兵、s16 表来源之一）；plane1 像 phase 质量/有效性（`>0xC7` 门参与 u32 状态）；plane2 是 phase 存在位（`!=0` 置 bit）。最终由 producer 定义，需 live 对照。

### 4.4 4-phase 源的写入者与 h1v3/h1v1 差异（◆ 静态边界）

- **写入者**：完成侧（外部 producer）；app 内无写者。冷路径 `memcpy(0xE2B0)` 原样带入；热路径只拷 block1 整块（含 block1 plane2）。`0x37AF10`、`0x379AE0` 都不写 plane0/1/2。
- **h1v3 vs h1v1**：app 消费代码无 h1v3/h1v1/7-wide/8-wide 分支（◆）；恒按「2 块×4 phase、41 列、行步长 180、相步 45」读。差异只能来自 producer 载荷：
  - 8-wide（h1v3）→ 预期 8 条 phase 线；若 producer 按「block0=phase0..3、block1=phase4..7」打包，则消费端正确；
  - 若 producer 把 8 phase 打成不同行布局（例如单块 8×45 行步长 360、或 13 行/8 行），则 stage C 在 `45*b` 位置读到错位/空 → 位表稀疏/空；
  - h1v1 7-wide 的 30p 数据（SDM1）能工作，说明 7 phase 至少能映射进 2×4 结构或部分位被放行；
  - 60p 有效 PD 帧仅 4.6–6 Hz（引 u197；SDM10 h1v3），但冷完成每次仍按最新 payload 重建，故**低频本身不会让位表空**；只会让内容陈旧。
- **为什么 60p 位表可能稀疏/空（候选排序）**：
  1. **plane2 本身稀疏/零**（producer/8-wide 打包/该帧无有效 phase）——最强候选；
  2. **ROI/原点/宽高错位**：`block+5..8` 由 payload raw ROI 与 stage B 调整得到；若 col0/row0 非 0 或 W/H 与候选窗区不交，位表只在别处有值（候选窗 5×3 在 `row 3..12/col 7..28`，见 u195）；
  3. **相位/行步长布局不匹配**：见上；
  4. **flag0=1 但 plane2 全 0，或 flag1=0 且 block1 原值为空**；
  5. 阈值/口径（`0.25*hw*hh=4` 需 ≥5 bit）是次因，不是根因（即便全有效，5×3 全满 60 bit；失败源于绝大多数窗 0）。
- **可证伪的一枪读**：读 block0/1 的 `plane2` 每行/每 phase 非零计数（或 15 格窗内 4×2 相位的非零值），同时读 `block+5..8`、`flag0/1`。若 phase2 在预期 `(row,col,phase)` 有值而位表空 → 消费端/ROI；若 phase2 空/错位 → producer/打包（§6）。

---

## 5. Q4：`0x37C400` 的 T/行码/锚点、`P+0x58` mode、s16 与 `S+74`

### 5.1 `0x37C400`：T[row] 与 block1 ROI 行范围（◆ 本轮复核）

- 写入范围来自 `R+0x6168..0x616B`：`row0=u8[R+0x6169]`、`row_cnt=u8[R+0x616B]`（`0x37C47C–0x37C488`）；`R+0x6168..616B` 由 commit 从 `P_obj+0x191C+5..8`（=**block1 ROI**）拷入（`0x37DD84–0x37DDA0`，◆ 复核）。→ **T 只写 block1 ROI 的行**；ROI 外保留旧值/零。
- 行码源 `x5=P+0xC`（`0x37C474`）；每行 `rc=[x5+4i]`（`0x37C4E4`）。
- 映射（`0x37C4BC–0x37C510`）：
  - `rc <= 0xFFFF`：`T = [P+0x84] + ((rc*([P+0x80]-[P+0x84]) + 0x8000)>>16)`（`0x37C4BC–0x37C4D4`）
  - `rc > 0xFFFF`：`T = [P+0x80] + (((rc-0x10000)*([P+0x7C]-[P+0x80]) + 0x8000)>>16)`（`0x37C4F4–0x37C510`）
  - **无 clamp/无上下界**；`P+0x84/P+0x80/P+0x7C` 是锚点（`0x37D798/0x37D910/0x37D63C–654` 写，引 u190）。
- 行码 `P+0xC[0..18]` 由 `0x37C090` 生成：先 `memset(P+0xC,0,0x4C)`，按 `0x8AEBA0` 几何 + fps(`0x83CCA0`) + `0x3576D0`(60p=16683/30p=33367 µs) + `E=P+0x78+1` 等算 `((S<<16)+D/2)/D`，只写 `[sp+0x85]` 起始的 `[sp+0x87]` 行（引 u190 §2.2）。fps 项在分子分母大体抵消，60p/30p 的 T 差异主要来自几何、E、锚点/行码取整（◇）。
- `base`（candidate+4）= `T[row] + ((K*s16 + 0x8000)>>16)`，`K=R+0x61B8=((R<<16)+5)/10`，`R=(P_A8*P_6A + P_68/2)/P_68`（引 u190/s74_range_why；commit 预计算）。**base 与 mode1 是两套系数**：base 用 K，mode1 用 `P_A8/(100000*P_60)`。

### 5.2 `P+0x58`/`P+0x60`/`P+0x68/6A` 的写者与值域（◆ 本轮复核）

| 字段 | 写点 | 来源 | 值域/条件 |
|---|---|---|---|
| `P+0x58` mode | `0x37D76C–0x37D774`（`0x37D5C0` 内） | `0x78E7F0() & 0xff` | `0x78E7F0`：`p=[0x78E818]=0x1_16D2F290`；`p[0x390]==0` 返回 0；否则 `q=[0x78E820]=0x1_16D2F6F0`，返回 `byte[[q+0x188]]`。→ 0..255；**仅 1/2 有专门公式**，其它值 0x37DF60 一律返回 base |
| `P+0x60` P_60 (double) | `0x37D954–0x37D964`（`0x37D5C0` 内） | `0x78E590(w23=u16[ctx+0x4A], 0x7966D0())`；**仅 `mode==1` 才调用**（`0x37D778–0x37D77C b.eq 0x37D954`） | `0x78E590`：`w1>0` 时 `w5=0xF4240/w1=1e6/w1`，再查表插值返回 double；`w1≤0` 用 `0x7FFFFFFF`；`P_60==0` 时 mode1 退回 base（`0x37E000–0x37E004`）。mode≠1 时 `P+0x60` 保留旧值 |
| `P+0x68` u16 | `0x37D75C–0x37D768` | `0x356AC0(cam+0x144A)` | F 值×100 转换器（引 u197） |
| `P+0x6A` u16 | `0x37D748–0x37D758` | `0x353BA0()` | base 系数 K 的因子 |
| `P+0x7C/80/84` 锚点 | `0x37D63C–654`/`0x37D910`/`0x37D798` | `w22=ctx+0x38`、`P+0x78` 外推 | 见 u190 |
| `P+0x78` | `0x37D800–0x37D808` | `[0x15C87088]`（`memcpy 0xA0 from 0x4E6FD0`） | 外推计数 |
| `P+0xA8` | `0x37DC90–0x37DC94` | `u16[PD_CTX+0xDF84]` | =9822 |
| `P+0xAC` | `0x37DC9C–0x37DCA0` | `u32[PD_CTX+8]` | =src8（≠S+AC） |

> `P+0x58` 写于 **arr2 建槽**（`0x37D5C0`，视频路），commit 时整块 `P` 拷入环槽（`0x37DCD0`）。`0x37DA40`（arr3/静照）另建 P 槽，未走此 mode/P60 写点（○ 静照另论）。

### 5.3 `0x37DF60` 三条路（◆ 本轮复核）

入口：`x0=R`、`x1=candidate`（16 B 记录：`+0=col|row<<8|idx<<16`、`+1=row`、`+2=u16 idx`、`+4=base`）、`x2=&S+A8`、`w3=face`。

1. `w4=[cand+4]=base`（`0x37DF68`）。
2. `w5=byte[[ctx+0x818]]`；`bit3=1` → 返回 base（`0x37DF6C–0x37DF74`；本轮 13:37 `W02/W03=0`，排除；u196）。
3. `base<S+A8` 或 `base>S+AC` → 返回 base（`0x37DF78–0x37DF8C`；`[x2]=S+A8`、`[x2+4]=S+AC`）。
4. `w6=[P_obj+0x58]`（`R+0x6228`）；`==2`→mode2；`==1`→mode1；其它→返回 base（`0x37DFAC–0x37DFD0`）。
5. **mode1**（`0x37DFDC–0x37E02C`）：
   - `T=[R+0x616C+4*row]`（`0x37DFA4`、`0x37DFB4`）；
   - `s16 = ldrsh [R+0x6290 + 2*(face*0xC36 + idx)]`（`0x37DFEC–0x37DFF0`；`0x37E0E0` 为 `P_obj+0xC0`）；
   - `P_A8=u16[R+0x6278]`、`P_60=double[R+0x6230]`；`P_60==0`→返回 base；
   - `result = T + trunc( (P_A8*s16) / 100000.0 / P_60 )`（`0x37E008–0x37E028`；`100000.0`=`0x40F86A0000000000`）。**不加 base，不 clamp**。
6. **mode2**（`0x37E030–0x37E0A4`）：
   - `w4 = [R+0x9668+4*row]` 缓存；若 0 则 `w4=0x78E830(P+0x8A, T[row])` 并缓存（`0x37E054–0x37E064`）；
   - `w2 = ((u16[R+0x6278] * s16) << 16) / 100000`（`0x37E06C–0x37E090`，magic 定点除）；
   - `w1 = w4 + w2`；**尾调 `0x78ED00(P+0x8A, w1)`**（`0x37E094–0x37E0A4`，`w0=u16[R+0x625A]=P+0x8A`）；最终输出是 0x78ED00 返回值（表义 ○）。
7. **写者/下游**：结果由 `0x38116C` 写 `R+0xC`，`S+74` 由 `0x388538 stp w1,w28,[S+0x70]` 写入（w28=R+0xC）；`0x388A04` 写未钳 `S+B0`；`0x3843B0` 做滑动平均+clamp 到 `[S+A8,S+AC]`，成功时 `0x387F18` 覆盖 `S+B0`；`0x37DF60` 自身**不钳位**。

### 5.4 s16 表来源（本轮新增，◆ 结构）

- block0 的 `s16[779]` 位于 `PD_CTX+0xAEBC`，block1 位于 `+0xC728`（即 `block+0x10`）；`u32[779]` 位于 `block+0x628`。
- 写者：`0x379AE0` stage B（`0x37AB80` 写 s16、`0x37AB94–0x37ABBC` 写 u32）；**不是 plane 的直接拷贝**：s16 由 stage A 中间图（`0x15C85810` 的 u16/u32 数组）+ 排序后的 plane0/plane1 计算；u32 状态由 plane1/phase 质量门（`0xC7`/`0x9F`）决定。
- `0x37AF10` 冷路径在 `0x379AE0` 后，再把 `req+0xC4` 的 s16 delta 加到两块 ROI 内所有 `!=0x7FFF` 的 s16（`0x37B0A8–0x37B18C`）。
- `0x37DF60` 用 `s16`（mode1/mode2）与 `T[row]`；`base` 用 `K*s16`。**故 s16 同时影响 base（早退门）与 mode1/mode2 结果**。

### 5.5 `S+74=3485` / `47728` 的静态答案（A–F 判别）

| 类型 | 静态条件 | 3485 可能？ | 47728 可能？ | 一枪读点 |
|---|---|---|---|---|
| **A** base 外域早退 | `S+74==base` 且 `base∉[S+A8,S+AC]`（`0x37DF78–8C`） | 是（base<A8） | 是（base>AC） | `cand+4` vs S+74；`T[row]`/`K`/`s16` 复算 base |
| **B** 模式/门 | `P+0x58∉{1,2}` 或 `W02 bit3=1` 或 `P+0x60==0`（`0x37DF74`、`0x37DFB0–C4`、`0x37E000–04`） | 是 | 是 | `P+0x58`、`W02`、`P+0x60` |
| **C** T 外推/锚点/行码 | `T` 复算一致但 `T>AC` 或 `T<A8`；`rowcode>0x1FFFF`；锚点异常（`0x37C4E4–0x37C510`） | 可能（T<A8） | 是 | `T[row]`、`P+0xC[0..18]`、锚点 `7C/80/84`、`rowcode`、`P+0x78` |
| **D** PD 项过大/过负 | `T` 在域内但 `T+trunc(P_A8·s16/(1e5·P_60))` 越界（`0x37E008–28`） | 是（s16 负、P_60 小等） | 是（s16 正大、P_60 小） | `s16`@`idx`、`P_A8`、`P_60`、mode1 复算 |
| **E** mode2 | `P+0x58==2`；`0x78E830/0x78ED00` 表路径（`0x37E030–A4`） | 是 | 是 | `P+0x58`、`P+0x8A`、`R+0x9668+4row`、0x78E830/0x78ED00 输入出 |
| **F** T 行陈旧/未写 | row 不在 block1 ROI `[row0,row0+row_cnt)`（`0x37C47C–488`）或不在 `0x37C090` 行范围 → T 为 0/旧值 | 是 | 是 | `R+0x6168..6B`、`block1+5..8`、`P+0xC` 行覆盖 |

- **3485（13:37 末拍 main；S+70→col15,row7,idx302）**：
  - 若 `S+A8=9822`，3485 低于下界；但 `0x37DF60` **不钳位**，mode1 的 PD 项为负 / base 恰为 3485（<A8 早退）/ 本轮 A8 已变，均可能；**3485 本身不足以证明“换算错”**。
  - 判别：先读同 boot `S+A8/S+AC`；再读 `P+0x58`、`cand+4`（若 `S+74==cand+4` → A/B）、`T[7]`、`s16[302]`（face 由 S+70 低/高？`S+70=col|row<<8|idx<<16`，face 由 `0x38116C` 的 w3？需读 CAND 站点 w3）、`P+0x60`、`P_A8`；按 mode1 复算。
  - 若 `S+74` 与 mode1 复算一致且 T 正常 → D（PD 项/符号/系数）；若 T 异常/未覆盖 → C/F；若 `mode==2` → E。
- **47728（u152 pg60；S+70=(col15,row10,idx425)、S+B0=S+4=47728、D0=AC-1）**：
  - 静态：先看 `P+0x58`：∉{1,2} → B；==2 → E；∈{1,2} 且 `S+74==cand+4` → A（再拆 T 外推 vs K·s16）；≠ base 且 mode1 复算一致 → C（T/锚点/行码）或 D（PD 项）；row=10 是否在 block1 ROI → F。
  - `47728>AC=42081` 且 S+B0=47728 说明当拍 `0x3843B0` 失败/未覆盖（`0x387F18` 未写），未钳值留下；`D0=42080` 是 clamp 后的另一个量。

---

## 6. Q5：60p 当前最可能卡点 + 一枪判据（配 u198 v95pd3）+ 诊断/修法

### 6.1 静态结论（按可能性排序，◇/○）

1. **块内 phase-valid（plane2）在候选窗/ROI 内稀疏或为空（最强）**：冷完成 941/941、flag0=1、W/H=41×19 都证重建跑了；score 窗 15 B 全 0、4047 次仅 23 次过门。趟 1 已 OR 两块仍 99.4% fail ⇒ 不是“只评了空块”能解释；最直接是两块 plane2 在 `row 3..12/col 7..28` 的 5×3 窗里几乎没有非零。
2. **ROI/原点/行列布局错位（次强）**：`block+5..8` 未读；stage B 会改 ROI；若 row0/col0 非 0 或 W/H 与候选窗不交，位表会写到别处。h1v3 的 8-wide 行布局（13 行/19 行）或相位步长若与 180/45 不同，也会表现为“源有值但位表不落在窗内”。
3. **h1v3 8-wide 打包不匹配（与 1/2 同源）**：消费端硬编码 2 块×4 phase×45 列；若 producer 把 8 phase 打成别的布局（如单块 8×45 或不同行距），plane2 在 `45*b` 位置会稀疏/空。
4. **block 选择/`S+A4`（降级为放大器，非充分）**：`recval0=0` 使 desc0、趟 0 只评 block0；若 block0 空、block1 密，趟 0 全败，但趟 1 OR 两块应部分通过。故需与 1/2 合并判断；**不能单靠改 S+A4/desc 修**。
5. **阈值/口径（最弱）**：`0.25*hw*hh=4`（满 5×3）；正常 8-bit 相位至少应有几十 bit；99.4% fail 不是阈值 4 太严，而是位表内容 0/极稀。
6. **其他已排除/降级**：冷路径没跑/快照没跑（否，941/941）；41×13 剪裁（u195：W/H=19、zone 窗不触 13..18 行）；`recval=0` 是失败码（否，有效零值）。

### 6.2 一枪判据（与 u198 v95pd3 读点对齐；只读，同 boot 紧接录制后）

**第一组（定根因，必须）——`PD_CTX[6]`（slot6=`0x4_15C77550`）**

| 读点 | PA | 判据 |
|---|---:|---|
| `flag0/recval0/flag1/recval1` | `0x4_15C82338/3C/40/44` | 两块是否都有效；30p/60p 对照；block1 是否 recval≠0 |
| block0/1 ROI `+5..+8` | `0x4_15C82401..404` / `0x4_15C83C6D..C70` | col0/row0/W/H；是否 `col0+W≤41`、`row0+H≤19`；是否覆盖候选窗 `row3..12,col7..28` |
| block0/1 **位表非零图** | `0x4_15C83650` / `0x4_15C84EBC`（u8[779]） | 逐行/逐列非零；`(15,7)` 5×3 窗 popcount；两块 OR 后窗 popcount；`last=0` 复现 |
| block0/1 **plane2 非零图** | `0x4_15C7AADC` / `0x4_15C7FB14`（u16，按 `180r+c+2+45b`） | 按 row/phase/col 统计；检查 8 phase 是否按 4+4 分块、是否 45 相步、是否有行偏移（如行 3..12 是否覆盖） |
| block0/1 plane0/1 抽样 | `0x4_15C7756C/0x4_15C79024` 等 | 若 plane2 空而 plane0/1 有值 → plane2 语义/写入问题；若三者都空 → producer 未给该块数据 |
| `block+0`（head）、`H/W` | 由 block0/1 头读 | 验证 `head=recval`、`|s16|` 阈值=50；`H=13?`（u195 预期 19） |
| 当前 P / 环槽 P_obj | 先读 `Punit[0]=*0x4_15C21A70`（视频=arr2 槽；静照/arr3=`0x4_0FDF8998`）；或同 boot 用 `R=[S+0xC0]` 读 `P_obj=R+0x61D0` | 对象 `+0xB0`、`+0xA8`、`+0xAC`、`+0x58`、`+0x60`、`+0x7C/80/84`、`+0xC[0..18]`、`+0x191C+5..8`；block1 ROI/T 行覆盖；mode/P60；`+0xB0` 与 S+A4 自洽。**不要默认视频当前 P=`0x4_0FDF8998`** |
| `S+A8/AC/74/B0/D0/S78` | `0x4_15C89480/84/4C/88/A8` 等 | 3485 是否域内；同拍 main/other；A8/AC 是否仍 9822/42081 |
| `WCA6`、`D+0x56/0x58`、`D+0x45..` | `0x4_0F875CA6`、`0x4_15C890A6/A8/95` | `S+A4` 用哪条门；zone 数/shape/rect |

**判据矩阵（一枪定）**

- **G1**：`plane2_0` 与 `plane2_1` 在 `row3..12/col7..28` 均几乎全 0（或只在非 45 相步/非 180 行距处有值）→ **producer/h1v3 平面布局（走产数/载荷线，不是 score 阈值）**。
- **G2**：`plane2` 有值且按 180/45/2 预期位置，但 `bit0/bit1` 在对应格为空/稀 → **stage C/ROI/flag 问题**：查 `flag0/1`、`block+5..8`、stage B ROI 调整、`0x379AE0` 是否真以该 flag 跑（本轮的 `0x379AE0` 一次会同时跑 stage B/C）。
- **G3**：`bit0` 稀而 `bit1` 密（或反之），且 plane2 两块的 4+4 phase 分布正常 → **看趟 0/趟 1 与候选窗**；若 OR 窗 popcount 仍低 → 候选/窗口/ROI 对齐（查 `0x380560` 窗口与 `D+0x45` zone、`S70` 行/列）。
- **G4**：`bit0/bit1` 在 `(15,7)` 5×3 窗内 popcount>4 而 `score_last=0` → 最后评估的候选不在 `(15,7)`（候选分布/扫描问题），不是位表空。
- **G5**：两块位表密、5×3 窗 popcount 高但 score 仍 fail → 查 `0x37EE50` 窗/ROI 夹取、`arg10/arg11` 与 0.533 门（这类更多是探针/窗口问题）。
- **G6**：`recval1≠0/flag1=1` 而 `recval0=0/flag0=1` → 60p producer 把记录值放在 block1、block0 为有效零；则 `S+A4=0 → desc0` 是 producer 值驱动；若趟 1 OR 后仍 fail，回到 G1–G4，不要先改 S+A4。

**第二组（`S+74=3485` 专读，与 P0-3 合）**：`P+0x58`、`P+0x60`、`T[7]`（`P_obj+0x616C+28`）、`s16[face*0xC36+302]`（`+0xC0`）、`cand+4`、`K=R+0x61B8`、锚点 `7C/80/84`、行码 `P+0xC[7]`、`R+0x6168..6B`（block1 ROI）、`S+A8/AC`；按 §5.5 A–F 判读。

### 6.3 诊断/可执行修法（单变量，按顺序；未读前不做）

1. **先只读**（上面两组）：零风险，直接分 G1–G6。
2. **若 G1（producer/plane2 空/布局错）**：属产数侧；离线核对 h1v3 8-wide 的 4-phase 打包/行布局、SDM10 `tPdaf/d1/d2/area/+8A` 与 44B 门；不要动 `0x380560`/W5C80..8C。单变量（若上游有开关）：改 h1v3 帧供给/相位打包后重录，比较 plane2 非零图与 bit 表；不改 app 阈值。
3. **若 G2（flag/ROI/重建）**：优先确认 `flag0/1` 与 `block+5..8`；如确证 `flag1=0` 但 block1 有值，可做诊断性单变量（只读改 payload flag1？风险高；应通过产数/请求侧确认），不改 `S+A4`。
4. **若 G3（块/窗错位）**：只读在 `0x380560` 的 `0x380C58`/`0x380CE0` 采 `x19/x22`（块基址）、`arg10/arg11`、窗起点/hw/hh、候选 col/row、15 B 位表、score；用窗口与 zone/ROI 对照。**不**盲改 `S+A4`/desc/`recval`。
5. **若 G4/G5**：转候选/窗口/zone/`0x381D90` 输出；诊断可只读采 `0x380FB0` 0.533 门、`0x381904` 9×5、`out+0x80` 直方图（本轮缺）。
6. **若 G6**：先 30p 同字段对照（`flag0/1`、`recval0/1`、`S+A4` 直方图、block1 位表/plane2），再决定是否做诊断性单变量（临时把 desc 主块指到 block1 仅单拍/单包；回滚=冷启动/写回）。**不是产品修法**。
7. **`S+74` 线**：只读补齐后按 A–F；只有证实「base 外域早退拦掉正确 mode1」才考虑 `0x37DF60` 早退诊断 A/B（高风险，先模拟器）；其它情况不动。

### 6.4 不投清单（当前证据）

- **不投**：改 `S+A4`/`recval`/`head`/`block+0` 当修复；改 desc `+0xC/+0x10` 选块当修复；NOP `0x380CE4`；改 `W5C80/82/84/86/88/8A/8C`；改 `0x3810D4`/`0x381904`/`0x38116C` 门；强置 state 1..6/旁路 D2；改 `0x37DF60` 早退/钳位作为产品修法；盲改 41×13/row109；SDM B-2/44B 叠包盲改；未读位表/plane2 前重投 `0x380CE4`/阈值。
- **不投**：写 NAND/loader1/`/dev/mem` 关键区；真机写操作（相机控制台暂缓）；任何未回滚方案的 payload/代码补丁。

---

## 7. 历史更正（与本轮复核冲突处）

| # | 旧说法（来源） | 本轮结论（证据） |
|---|---|---|
| 1 | 「`0x380560` 两个 caller 都 `arg10==arg11` → 无 OR，单块」（u194 §1.2/§0-1、u197） | **仅趟 0**；`0x381D90` 外层 2 趟，趟 1 `arg10=desc[+0x10]`、`arg11=desc[+0xC]`，**一定 OR 两块**（`0x3821C4–0x3821CC`、`0x382104–0x382128`、`0x3808B8–0x3808E0`、`0x380C88–0x380CA4`）。 |
| 2 | 「block0=face0 / block1=face1」（任务书候选、前文“2 face×2 zone”） | block0/1 是 **8-wide 的两半（4 phase+4 phase）**；外层 2 趟是 pass/face 评估，不是块归属（§3.1/§3.2）。 |
| 3 | 「`0x1_15C85810` 是外部全局/未知输入」（u190 §1.2、u194 §1.3、u197） | 它是 `0x379AE0` 内部暂存图（41×19，`+0x618` u32 / `+0x1244` u16 等），stage A 写（`0x379F6C/0x379F78`）、stage B 读（`0x37AAE4/0x37AB38`）；位于 `PD_CTX[7]+8` 但不是第 8 槽（§4.3）。 |
| 4 | 「`0x37A3FC` 从全局 + 4-phase 读/排序」（u190/u194/u197） | stage B 直接从 **plane0/plane1** 读（`0x37A538/0x37A540`）并读中间图；plane2 只在 stage C 读（§4.1–4.3）。 |
| 5 | 「热完成只写 status 与 face1，不拷 payload」（u190/u194 摘要） | 热路径**整块拷贝 block1 区** `payload+0xC710 → PD_CTX+slot+0xC718`，`0x186C` B（`0x37AFB8–0x37AFDC`）；冷路径在回调后也会再拷一次（同指令公共尾）（§2.2）。 |
| 6 | 「`0x379AE0` 只有三遍：头/0x37A3FC/0x37A25C」（u194 §1.3） | `0x379AE0` 是 **stage1 头 + stage A 暂存图（`0x379C50–0x37A22C`）+ stage B s16/u32/ROI（`0x37A3FC`）+ stage C 位表（`0x37A25C`）**；0x37A3FC/0x37A25C 是同一函数内分支目标，不是独立函数（§1.1、§4）。 |
| 7 | 「`s16` 表由 4-phase 源直接得到」（前文概括） | `s16` 由 stage A 中间图 + plane0/1 排序计算；`u32` 由 plane1/phase 质量门；只有**位表**由 plane2 直接重建（§4.2–4.3、§5.4）。 |
| 8 | 「`S+A4` 是“面0 有效/PD 有效位”」（u181/u183 口径） | 精确为：`WCA6=0` 时 `S+A4=(当前 P 的 +0xB0≠0)=(block0 的 recval≠0)`；`WCA6≠0` 时 `desc[S+0xA0][0]`；它是 **block0 recval 的函数**，并进而选 desc 主块（§2.3）。 |
| 9 | 「`0x381D90` 的 2×2=4 次调用都是 block0/1 的某 face×zone」 | 4 次 = 2 趟 ×2 zone；每趟对两个 zone 用同一组块参数；趟 0 单块、趟 1 合评（§3.2）。 |
| 10 | 「`recval` 物理义 = 记录值/尺度，待定」（u194 §附录 D） | 角色已加到 4 类（阈值、state 门、stage A 除数、`out+0x74`）；物理单位仍 ○（§2.3）。 |
| 11 | 「`0x15C85810` 来源未知；位表内容静态不可知」 | 位表内容仍运行期；但中间图来源已定位为 `0x379AE0` stage A（§4.3）。 |
| 12 | 「P+0x58 值域 1/2」（部分表述） | `0x78E7F0()&0xff` 是 u8（0..255）；仅 1/2 有专门公式，其它值走 base 早退（§5.2）。 |
| 13 | 「`PD_CTX+0xDF84`（A8 源）由 producer 写」（u194 §1.3 等） | **app 写**：`0x379AE0` 收尾 `0x37A2B0` 把 `u16[req+0xB2]` 写入 `slot+0xDF84`；`req+0xB2` 由 `0x379800@0x379890–0x379898` 用 `0x356AC0(u16[obj+0x604])` 填。故 `P+0xA8`（mode1 里的 `P_A8=9822`）源头是请求槽，不是 PD payload（§4.2、§5.3）。 |

---

## 8. 附录

### 8.1 关键 PA 读点（`PD_CTX[6]=0x1_15C77550`；PA=VA+0x3_00000000）

| 内容 | VA | PA |
|---|---|---|
| flag0/recval0/flag1/recval1 | `0x1_15C82338/3C/40/44` | `0x4_15C82338/3C/40/44` |
| block0 头/ROI | `0x1_15C823FC`，ROI `0x1_15C82401..404` | `0x4_15C823FC`（ROI `0x4_15C82401..404`） |
| block0 s16/u32/bit | `0x1_15C8240C/0x1_15C82A24/0x1_15C83650` | 同左 +0x3_00000000 |
| block0 plane0/1/2 | `0x1_15C7756C / 0x1_15C79024 / 0x1_15C7AADC` | 同左 |
| block1 头/ROI | `0x1_15C83C68`，ROI `0x1_15C83C6D..C70` | `0x4_15C83C68`（ROI `0x4_15C83C6D..C70`） |
| block1 s16/u32/bit | `0x1_15C83C78/0x1_15C84290/0x1_15C84EBC` | 同左 |
| block1 plane0/1/2 | `0x1_15C7C5A4 / 0x1_15C7E05C / 0x1_15C7FB14` | 同左 |
| cover / A8 源 | `0x1_15C854D6 / 0x1_15C854D4` | 同左 |
| `Punit` / 当前 P | `Punit=0x1_15C21A70`；`Punit[0]`=当前 P（视频=arr2 槽；静照/arr3=`0x1_0FDF8998`：`+0xB0=0x1_0FDF8A48`、`+0x58=0x1_0FDF89F0`、`+0x60=0x1_0FDF89F8`） | `0x4_15C21A70`；`P_cur=0x4_0FDF8998`（arr3） |
| `S` 关键 | `S+A4=0x1_15C8947C`、`S+A8/AC=0x1_15C89480/84`、`S+74=0x1_15C8944C`、`S+70=0x1_15C89448`、`S+B0=0x1_15C89488`、`S+D0=0x1_15C894A8`、`S+78=0x1_15C89450` | +0x3_00000000 |
| `D` | `0x1_15C89050`；`+0x45..=0x1_15C89095`、`+0x56=0x1_15C890A6`、`+0x58=0x1_15C890A8` | 同左 |
| `WCA6` | `0x1_0F875CA6` | `0x4_0F875CA6` |
| desc 表 | `0x1_1DF36CF8`（file `0x1500CF8`，10×0x14） | 只读 DRAM/镜像 |

### 8.2 关键指令速查（file）

| 地址 | 指令/事实 |
|---|---|
| `0x37AF4C–0x37AF50` | `ldr w0,[x19]; cbz → 0x37AFF0` 冷/热分叉 |
| `0x37AFF8–0x37B014` | 冷：`memcpy(PD_CTX+slot*0xE2B8+8,[x19+8],0xE2B0)` |
| `0x37B018–0x37B02C` | 冷：`0x379AE0(req+0xB2, req+0xBC, PD_CTXslot+8)` |
| `0x37AFB8–0x37AFDC` | 热：`memcpy(PD_CTX+slot*0xE2B8+0xC718,[x19+8]+0xC710,0x186C)` |
| `0x37AF68–0x37AF6C` | 热：`status = incoming + 0x100` |
| `0x37B1CC–0x37B1D4` | 冷：`status = req+4`（=1） |
| `0x37B0A8–0x37B18C` | 冷后：把 `req+0xC4` s16 delta 加到两块 ROI 内 s16（除 0x7FFF） |
| `0x37AF90–0x37AFB4` | 调 `0x15C21E88[slot]` 回调（`{status, PD_CTXslot}`） |
| `0x37B240` / `0x37B590–0x37B59C` | 读 `[0x15C21E80]`；写 `0x37AF10` 到描述符；`bl 0x849740` |
| `0x37B6A0`/`0x37B650`/`0x37B720` | 注册回调 `{arg0,fn}` / 取 0xDC 请求槽 / 清状态 |
| `0x379B4C–0x379B5C` | `flag!=0` 才 `block+0=recval`（`0x379B58`） |
| `0x379B60–0x379BAC` | ROI：`col0=max(raw-2,0)`、`row0=raw>>2`、`W=min(raw,41)`、`H=(raw<0x4D)? (raw>>2) : 19` |
| `0x37A260–0x37A3E4` | stage C：`memset 0x30B`；`row*139+2` + `col` → `180*row+col+2`；`+45`/phase；`x9=0x1AC0`；`ldrh [x1,#4]`；`strb`→`block+0x1254` |
| `0x37A3FC–0x37A9E0` | stage B：ROI/plane0/plane1 排序、s16/u32、ROI 调整 |
| `0x37A4C4/0x37A4D8/0x37A4E4` | `block*0x281C`、`block*0xC36`、`block*0x61B`（u16/u32 索引） |
| `0x37A518–0x37A574` | 读 plane0/1、`0x7FFF`、`0xC7` 门、排序 |
| `0x37A7DC–0x37A804`、`0x37AB80`、`0x37AB94–0x37ABBC` | 写 `s16`/`u32`（含 `0x7FFF` 清位、状态 0/1/3） |
| `0x37AAE4/0x37AB38` | 读暂存图 `[x16]`/`[x17]`（`0x15C85810+0x1244/+0x618`） |
| `0x37AEE0` | literal `0x1_15C85810` |
| `0x37C454–0x37C488` | T 行范围 `R+0x6168..6B` |
| `0x37C4BC–0x37C510` | T 分段线性（`0xFFFF` 分界；无 clamp） |
| `0x37DD84–0x37DDA0` | commit 拷 block1 ROI→`R+0x6168` |
| `0x37D5C0`：`0x37D748/75C/76C/774/798/800/910/954–964` | P+0x6A/68/58/84/78/80/7C/60 写点 |
| `0x37DF60–0x37E0A4` | base 早退 / mode1 / mode2 全分支 |
| `0x381D90`：`0x381E64–0x381EBC`、`0x382104–0x3821D0`、`0x3825B8–0x3825D0` | 2 趟×zone、arg10/11、out+0x80/85/86 |
| `0x3808B8–0x3808E0`、`0x380C88–0x380CA4` | 0x380560 主块/OR 块、popcount |
| `0x38942C–0x38945C` | `S+A4=(P_cur+0xB0!=0)`（WCA6=0）或 `desc[S+A0][0]` |
| `0x389F70` | helper：`desc[S+0xA0]` 字段 `+4` 等（`[0x389FA0]=S`、`[0x389F98]=desc`） |
| `0x388310`：`0x388338/0x3883C4–0x3883D4/0x3883F8–0x3883FC` | 读 S+A4、desc+0x14*S+A4、调 0x381D90 |

### 8.3 离线复跑（只读 capstone）

```bash
# 说明：file=VA-0x1_1CA36000；仅离线反汇编/读镜像，未连相机
.venv-mac/bin/python /tmp/u199/ds.py 0x37AF10 210     # 0x37AF10 冷/热 + 回调 + block1 拷贝
.venv-mac/bin/python /tmp/u199/ds.py 0x379AE0 590     # 0x379AE0 四阶段（头/A/B/C）
.venv-mac/bin/python /tmp/u199/ds.py 0x381D90 540     # 2 趟×zone、arg10/11、desc
.venv-mac/bin/python /tmp/u199/ds.py 0x388310 100     # S+A4/desc 索引
.venv-mac/bin/python /tmp/u199/ds.py 0x37DF60 110     # base/mode1/mode2
.venv-mac/bin/python /tmp/u199/ds.py 0x37C400 80      # T 映射
# desc 表：file 0x1500CF8，10×0x14；entry0=(0,0,2,0,1)、entry1=(1,4,2,1,0)、2..9=(i,i-1,2,0,1)
```

### 8.4 边界与诚实声明

- 全程离线；未连相机、未跑 `--apply`、未写 NAND/EEPROM、未改其它文档；反汇编脚本只在 `/tmp/u199/`。
- **本轮未 live 读**：`PD_CTX[6]` 两块 flag/recval/ROI/位表/plane0-2；`P_cur` 的 mode/P60/锚点/rowcode/T/s16；`S+A8/AC/S74/S+B0/D0/S78` 同拍；`WCA6`；30p 同字段；`out+0x80` 直方图。凡涉及这些的结论均标 ◇/○。
- stage A 的完整数值公式（`0x379C50–0x37A22C`：`0x790420/0x790DB0/0x790DC0` 的具体语义、暂存图三数组的精确基址与行搬移规则）**未拆到底**，标 ○；不影响「payload 三平面/两 block/desc/2 趟 OR/`0x37DF60` 公式」等结论。
- `0x37AF10` 的完成侧组件（`0x849740`→PBLM/DTO）与 `0x849740` 的完整调用链未在本轮展开；沿用 u197/ledger 的 ○ 证据。
- `0x37AF10` 回调表对应关系（视频 A `0x3796D0`、静照 B `0x379730`）与 `0x37DC50` 快照调用来自 pring_60p/u194；本轮复核了 `0x37B6A0` 表写入与 `0x37AF90` 调表指令。
- 若后续 live 读数与本文件冲突，以 live 为准；本文件所有「更正」只针对本仓 round11 旧文中的表述。

*本文件只写 `work/round11/payload_block_chain.md`；未改其它文档、未连相机、未写 NAND。*
