# round11 · 离线：`[list+0x7a1]` flag 的写者/条件、`0x37F530`、以及「mode2 + flag1 应得桶30」的裁决

> 2026-12-18 03:05–03:25｜子代理 `list-flag-7a1`｜**全程只读离线**：未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM；**只写本文件** `work/round11/offline_list_flag_7a1_20261218.md`，未改其它任何文件（临时仿真脚本只在 `/tmp/flag7a1/`）。
> 代码 `work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 首 16 `75a4946f2b762f0b`）capstone 5.0.7 直读；**并用 Unicorn 2.1.4 对 `0x37FAB0` / `0x37F4E0` / `0x37F420` 做指令级仿真**（stub 掉 `0x25c` memset、`0x98b440/0x98b460` 日志；`0x37EDD0` 用 Python 逐指令复刻后 hook）→ 全部「实证」项是从真指令跑出来的，不只是读反汇编。
> 口径：**file** = 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。`S=0x1_15C893D8`、`D=0x1_15C89050`、`W=0x1_0F870000`、`ctx=0x1_15C0C1E0`、`R=[S+0xC0]`。
> 证据级：**◆** 逐指令/逐字节/纯算术/仿真｜**◇** 控制流+读数自洽（推断）｜**○** 缺 live。

---

## 0. 一页纸（先看这 18 条）

1. **◆ `+0x7a0` count / `+0x7a1` flag 是 `0x380560` 栈上 list 的尾巴**（list = `0x380560` 的 `sp+0x128`，`0x37FAEC bl 0x25c` memset 0x7a8 B）。**list 不是「候选 record 表」，是 61 桶折出的「桶组表」**：≤61 条 entry×0x20；entry `+0`/`+8`/`+0x10` 是 3 个桶指针（p0/p8/p10），`+0x18` 是 u16 桶和。`0x37F4E0` 选 entry（x20），`0x380170` 再用 `entry+8`→桶链挑 record（x27）。**给 0x37F420 的桶号 = `u8[[entry+8]+0x10]`**。
2. **◆ flag 的写者只有两处**（全镜像 `strb …#0x7a1]` 扫描）：`0x37FE04 strb w0,[x26,#0x7a1]`（w0=1，来自 `0x37FE00 mov w0,#1`）；`0x37FE98 strb wzr,[x26,#0x7a1]`。**2 处都在 `0x37FAB0` 内**（`x26=list`）。
3. **◆ `0x37FE98` 只在 `0x37FE94 cbnz w7,0x37FE00` 不取（w7=count==0）时执行**。即 **flag=0 ⇔ 合并循环（0x37FBCC–0x37FCA4）结束时 count==0** → 走 `0x37FE9C–0x37FEDC` 的**全桶兜底**（按桶号 0..60 顺序把所有非空桶原样 append：`entry.p0=p8=p10=桶指针, entry.sum=桶和`）→ `0x37FEE0` 返回。**flag=0 之后 count 会变成「非空桶数」**（「count==0」只在 0x37FE94 那一刻成立）。
4. **◆ 语义**：**flag=1 = 合并阶段至少留下 1 条 entry（正常路）；flag=0 = 合并全空 → fallback（全桶 append）被调用**。不是「trim 发生」，也不是「有 fallback」——恰好相反：**flag=0 就是 fallback 被调用**。
5. **◆ live 门限 `w22=32`**：`0x37FAE4 w22=16` → arg3（= `0x381D90` 的 per-zone「A4≥10」flag，链 `0x381E8C/98→[sp+0x10e+z]→[sp+0xd8]→0x382100→0x380FD8→0x381040→0x380560 arg12=[sp+0x28f0]→0x380880 ldrb w3`）live=0 → `0x37FAF0 cbz w19` **跳过 total_w 分支**，仍 16 → `0x37FB30–38`：`ldrb [ctx+0x818[1]]` bit2=0（live）→ `w22<<=1` → **32**。
   - 若 arg3≠0（A4≥10，60p 不进）：`w22 = 2·max(16, round(total_w/8))`（`0x37FAF4–0x37FB08`），`total_w = u16[x20+0x1ff8] = [sp+0x28c8]`。
6. **◆ 合并算法核心（逐指令 + Unicorn，§2）**：i=0..60 扫桶（B[i] 结构 0x18：`+0` 头、`+8` 尾、`+0x10` 桶号 u16、`+0x12` 桶和 u16）→ 非空才进；把桶和累加进当前 entry（`0x37FB40 entry.sum += B[i].sum`）；`B[i].sum > B[i+1].sum` 时 `0x37FC18 [entry+8]=&B[i]`（**p8 = 代表桶**）；段尾（`B[i+1].sum==0`，`0x37FB8C`）或升肩（`B[i].sum < B[i+1].sum`，`0x37FC40→0x37FE60`）时看 `entry.sum >= w22` → 过则**收尾**（`count++`，`0x37FE44–0x37FE5C` / `0x37FE80–0x37FE90`），不过则**重开**（`0x37FC64` 清空 entry 重设=B[i]）；`0x37EDD0(p8)` 不过也重开/丢弃。
   - **Unicorn 300 随机桶形（diversity 恒过）实证：flag=1 ⇔ 存在一个「连续非空桶段（run）」其加权和 ≥32；否则 flag=0。**（例：`{30:16,40:16}` 总32→flag0；`{58:16,59:16}`→flag1/count1/rep=59/sum=32；`{59:24}`→flag1；`{59:28}`→flag0（fallback，count=1）。）
   - **例外**：`0x37EDD0(p8)` 不过（p8 桶和 ≤16 **且** 没有一对 record 在 col±1∧row±1 内相邻）→ 该 entry 被丢；`{30:12,31:12,32:12}`（无 close pair）→ 仍 flag=0。`0x37EDD0`：桶和>16 立即返 1；否则 O(n²) 两两比 `record[0]/[1]`，|Δ|≤1 即返 1。**「有重复」不是置 flag 的条件，只是 p8 桶和≤16 时保住 entry 的第二道门。**
7. **◇ accept 数量判据**：**flag=1 的必要条件 = `total_w ≥ 32`**（`W = 4·N(u32=0) + 2·N(u32=1)`；accept 已筛 u32≤1）。→ 全 u32=0 要 **accept≥8**；全 u32=1 要 **accept≥16**；且要**连成一段**（`{30:16,40:16}`=32 但两段→flag0）。**accept 多 ≠ flag=1**。
8. **◇ 离线判 live flag（问题 4）**：**不能一锤定音**，只能给界。rt 窗（v95cg 计数，**有门配置告警** §5.4）：`accept=29770`、`pick_nn=2598`、`pick_null=2640` → **pick 调用 5238 次**（=4×1309.5，Y1≈1310）→ **5.68 accept/调用**；若 u32 全 0 则 **W̄=22.7<32** → **平均调用到不了 flag=1**。但成功调用条件均值 `29770/2598=11.45`（shape=1 下 pick_nn⇔accept>0）→ W∈[22.9,45.8] → **成功调用里 flag=1 可达**。⇒ **倾向：这类窗里 flag=0 是常态/多数**（尤其 accept≤7 的拍）；与观测 s16=440/570 自洽。
9. **◆ `0x37F530` = 桶和最大支（逐指令 §3）**：从最后一条 entry 往前扫 `u16[entry+0x18]`，**严格更大才换**（`0x37F54C cmp w2,w1; 0x37F550 csel w3,w2,w1,hi; 0x37F558 csel x28,x28,x0,ls`）→ **entry.sum 最大者；并列取下标大者（桶号大者）**。它**不读桶号、不读 s16**；返回 entry 指针 → 直接 `0x37F56C` epilogue 返回（**不跑 0x37F420，也不跑 0x37F5FC–0x37F7D4 的新候选 scan**）。
10. **◆ 0x37F530 挑得到 s16=440 的大桶**：flag=0 的 list=全部非空桶（每 entry 的 p8 就是它自己）→ `0x37F530` 选「桶和最大」的桶 → 若桶 59 最大（score=60→桶 59 是饱和端）→ **桶 59 → score 60 → s16≳+435（440/570/706 都在）**。⇒ **用 flag=0 解释 440/570 完全成立**。
11. **◆ 矛盾裁决**：`mode=2 ∧ flag=1 ⇒ 桶30 ⇒ s16≈−15` 缺三个前提：① flag=1 并非常态；② **`count≤1` 时 `0x37F4E0` 在 `0x37F4F8 cmp w5,#1; 0x37F4FC b.ls 0x37F56C` 就返回 entry0，根本看不到 mode/flag**（count==1 → entry0 = 那一条 run 的 rep 桶，**可以是 59**）；③ 即使 count≥2 ∧ flag=1，`0x37F420` 取的是「**entry 的 rep 桶号**（= run 内桶和最大者，不是原桶集合）」离 30 最近者，**list 里没有近 30 的 rep 桶时照样回大桶**。⇒ s16=440/570 的三种自洽解：**(A) flag=0 → 0x37F530 最大桶（首推）；(B) count==1 → entry0（与 flag 无关；v6open 单桶 59 即此）；(C) flag=1+count≥2 但 list 无近 30 rep 桶（对 rt 的桶 59 而言要全部 rep ≤1 或 =59 → 基本排除）**。**不需要动 D58=1 / mode=2 的推断**。
12. **◆ 对旧文的两处修正（§3.1）**：① **`0x37FCB4` 的「trim 带 = (A8,AC)」是认错了操作数**：`x24`（0x37FAB0 arg2）← `0x380560` arg8 `[sp+0x28d0]` ← `0x380FB0` arg9 ← `0x381D90` 的 `x4 = D+0x3c+4·zone` = **center 结构 `{u8 cx, u8 cy, u16 idx}`**（0x381FA4–0x381FBC 读它、0x382108 传出、0x38211C 是 x20+0x5c 的另一指针；builder 写点 `0x386238/0x38623c/0x38624c` → D+0x3d/0x3e/0x3c，x21=D+0x4e）。用真 center 值代入（cx=22,cy=10,idx=432 → w0=0x01B00A16）→ `((v−anchor)·s8)>>31` 巨大 → 上/下界都 = **60** → 所有桶<60 → `w20=count−1` → `0x37FF60 w19=0` → `b.le 0x37FE00` → **trim 是空转（flag=1，count 不变）**。旧假设 (A8=9822→下界0，AC=42081→上界56) 会让它裁掉桶 59（Unicorn 复现 count 2→1）——**无 live 证据支持，应作废**。② **`mode=3`（0x37F57C）经 Unicorn 实测也是「桶和最大」**（与 0x37F530 同义；只是 cmp 方向反过来写，并列仍取高 index）——旧文写「mode3=桶和最小」应改。`0x37F420`「并列取后」旧已改，✅ 复验一致（`csel x22,x22,x19,gt`）。
13. **◇ 不依赖 flag 的强制 0x37F420 路（§6）**：**A1 本身就不依赖 flag**（`0x37F524 tbnz w0,#6` 在 flag 读取 `0x37F528` 之前，改 `b 0x37F5E0`=`2f000014` 连 bit6+flag 一起绕过）。等价单条：**`0x37F52C`** `cbnz w0,0x37f5e0`(`a0050035`)→`b 0x37f5e0`(`2d000014`)；**`0x37F528`** `ldrb w0,[x1,#0x7a1]`(`20845e39`)→`mov w0,#1`(word `52800020`,bytes `20008052`)；**`0x37F530`**（`sub w5,w5,#1`=`a5040051`）→`b 0x37f5e0`(`2c000014`) —— **0x37F530 不是 branch 目标**（全镜像无 b/bl/cond 指到它，是 0x37F52C 的 fallthrough）。**不要直接改 `b 0x37F420`**：此时 x0=0（flag 字节）不是 x0=list；且 0x37F420 的 `ret` 会返回到 0x37F4E0 的 caller（跳过 0x37F4E0 的 prologue/epilogue，栈未恢复）→ 必须经 `0x37F5E0` 的 `bl 0x37F420`。三处生效域同 A1：`mode∉{0,1,3} ∧ count≥2`；**count==1 不经过（无效）**。副作用：0x37F528 改 mov 后 w0=1 被 0x37F5E0 的 `mov x0,x1` 覆盖；0x37F530 改 b 跳过最大和循环（w5/x0/x28 都被 0x37F5E0 重写）。**caveat**：0x37F5E0 后的「新候选 scan」命中会 `x28=x26`（改最后一条），仅当 `W02[1].bit7=1`；**live W02[1]=0**（13:37 直读）→ `0x382228` dims=0 → `[x22+2]/[x22+3]=0` → `0x37F7D4` 早退 → 恒 bestE（下一枪同拍再读 bit7）。
14. **◇ 下一枪（§7）**：在 **`0x3808A4`**（`bl 0x37F4E0` 返回后，SP 还是 0x380560 的 SP）读：**`[SP+0x128+0x7a0]`=count、`[SP+0x128+0x7a1]`=flag**；前 count 条 entry 的 `u8[[e+8]+0x10]` 桶号 + `u16[e+0x18]` 桶和（≤61 条，建议全 dump 8–16 条就够）；`x20`（返回 entry）桶号；`0x380898` 的 mode；`W02[1]` bit6/bit7；`D+0x36e/0x36f`、`D+0x58`、`S+A4`；计数 `0x37FE04`/`0x37FE98`/`0x37FE94`、`0x37F5E0` vs `0x37F530`。**判读**：flag=0 → 看 x20 桶号是否 = max entry.sum 的桶（应为 59）→ 0x37F530 实锤；flag=1 → 看 list 的 rep 桶号有没有近 30 桶；若 x20 桶=59 且 list 里有 30 附近 → 说明 0x37F420 没被走到（查 mode/count）。
15. **◇ 「桶数」**：live 未采。由 accept 数只能得「非空桶数 ≤ accept」（rt 每调用均 5.7）→ 一般 2–6 个；**不能**用 accept 数直接反推桶数/flag，只能给必要条件 `W≥32`。
16. **◆ `0x37EDD0`（保留门）语义**：`x0=p8 桶`；`u16[x0+0x12] > 0x10` → 立即 1；否则走桶的 node 链（`+0` 头/next，`+0x10` record 指针；桶指针自身作表尾），两两比 `record[0]`、`record[1]`，|Δcol|≤1 ∧ |Δrow|≤1 → 1；否则 0。**返回 0 ⇒ 该 entry 被清掉**（0x37FE40 / 0x37FE7C `b.eq 0x37Fba0/0x37fc64`）。**注意方向：1=留，0=丢**。
17. **○ 未决**：live flag、live count、live list 桶号/桶和、live W02[1] bit7、live `0x37EDD0` close-pair 频度、center word 会不会取异常小值（使 trim 生效）、rt 计数窗口的门配置告警（§5.4）。
18. **未改任何其它文件；未连相机；未跑任何 patch**（A1/0x37F52C/0x37F528/0x37F530 只是静态语义+编码+Unicorn 核对）。

---

## 1. list 是什么、flag 在哪、写者逐指令

### 1.1 调用点与参数（◆）

`0x380560` 里 `0x38088C bl 0x37FAB0`：

| 寄存器 | 值 | 备注 |
|---|---|---|
| x0 | `x25` = R | 只用 `R+0x61C8`(s8) / `R+0x61CC`(anchor)（`0x37FCC0` 后 `x25+0x4000`）|
| x1 | `x20 = sp+0x8d0` | 61 桶数组（stride 0x18）+ `+0x1ff8`=total_w（=`[sp+0x28c8]`）|
| x2 | **`[sp+0x28d0]` = `x4` = D+0x3c+4·zone（center 指针）** | 见 §3.1；**不是 A8/AC** |
| w3 | `ldrb [sp+0x28f0]`（`0x380880 ldrb w3,[x0,#0x860]`，x0=sp+0x2090） | = per-zone「A4≥10」flag（live 60p = 0）|
| x4 | `x19 = [sp+0x98]` = `sp+0x128` | **list**（0x7a8 B；`0x38067c str x2,[sp,0x98]`）|

`0x37FAB0` 开场：`x25=x0, x20=x1, x24=x2, w19=w3&0xff, x26=x4`（0x37FAC4–D4）；`0x37FAD8–EC`：`memset(x4, 0, 0x7a8)`（bl 0x25c）。
`w22=16`（0x37FAE4）；`0x37FAF0 cbz w19` → live w19=0 → 跳过 `0x37FAF4–0x37FB08`。
`0x37FB0C–0x37FB3C`：`ldrb [ctx+0x818[1]]`；`bit2==0` → `w22 = w22<<1 = 32`。

### 1.2 list 结构（◆）

| 偏移 | 大小 | 含义 |
|---|---:|---|
| `+0x00` | 8 | entry.p0（桶指针；首次写入 `0x37FBE4` 或 `0x37FC84`）|
| `+0x08` | 8 | **entry.p8（代表桶指针；`0x37FC18`/`0x37FF6C` 写；`0x37F420` 读 `[e+8]+0x10` 取桶号；`0x380170` 以 `[e+8]` 为桶链头）** |
| `+0x10` | 8 | entry.p10（收尾时写：`0x37FE54` / `0x37FC78` 等）|
| `+0x18` | 2 | entry.sum（u16；`0x37F4E0` 的 max 排序用：`0x37F530`/`0x37F57C`）|
| `+0x20` | — | 下一条 entry（stride 0x20）|
| `+0x7a0` | 1 | **count**（u8，0..61）|
| `+0x7a1` | 1 | **flag**（u8，0/1）|
| `+0x7a8` | — | list 结束（memset 长度）|

> 桶号本身在 `bucket+0x10`（u16/u8；`0x37F420` 用 `ldrb`），桶和 `bucket+0x12`（u16）。entry 的 3 个指针在 fallback 里全=同一个桶；在合并里 p0=该段第一桶、p8=代表桶、p10=收尾时桶。

### 1.3 flag 写者（全镜像扫 `#0x7a1]`，◆）

| file | 指令 | 值 | 到达条件 |
|---|---|---:|---|
| `0x37FE00` | `mov w0,#1` | — | 所有「正常尾」汇流点 |
| **`0x37FE04`** | `strb w0,[x26,#0x7a1]` | **1** | 见下：`count!=0` 且过到 0x37FE00 的一切路 |
| **`0x37FE98`** | `strb wzr,[x26,#0x7a1]` | **0** | **仅在 `0x37FE94 cbnz w7,0x37FE00` 不取（w7==0）** |

到 `0x37FE00` 的分支源（`0x37FAB0` 内全部）：
- `0x37FE94 cbnz w7 → 0x37FE00`：`x24==0` 或 `count<=1` 走到 `0x37FE94` 且 count≠0（live x24≠0 → 即 **count==1**）。
- `0x37FDC0 b.le 0x37FE00`：trim 后 `w19 = w19−w20−1 <= 0`。
- `0x37FF00 b.eq 0x37FE00`：w0==0x80000000 哨兵且 w2 也==0x80000000。
- `0x37FF54 b.hi 0x37FE00` / `0x37FF5C b 0x37FE00`：`w20==0x3d`（无 entry 桶 < 下界）分支。
- `0x37FFAC b 0x37FE00`：`0x37FF98`（先桶已 ≥ L）→ 直接回。
- （以及 `0x37FE08` 之后的 epilogue 返回）

到 `0x37FE94` 的路（◆）：
- `0x37FCA8 cbz x24 → 0x37FE94`（**x24=NULL**；live x24=&center 非空 → 不走）
- `0x37FCB0 b.ls 0x37FE94`（**count≤1**）
- 然后 `0x37FE94 cbnz w7,0x37FE00`：**count==1 → flag=1**；**count==0 → 0x37FE98 flag=0 → fallback**。

**语义**：`flag=1 ⇔ 合并阶段留下了 ≥1 条 entry`；`flag=0 ⇔ 合并阶段 count==0 → fallback（全非空桶原样 append）`。
**`flag` 不是「trim 发生」**：trim 只是 `count>1` 时的一段（0x37FCB4–0x37FE00）；trim 空结果也走 `0x37FDC0 b.le 0x37FE00` → **flag=1**（count 保持原值）。**也不是「有 fallback」**（正好反）。

---

## 2. 合并算法 / flag=1/0 的完整条件

### 2.1 关键常量与结构（◆）

- `w22`（门限）= **32**（live；推导见 §0-5）。
- 61 桶数组 `x20 = sp+0x8d0`，stride 0x18；bucket：`+0` 头、`+8` 尾、`+0x10` 桶号、`+0x12` u16 桶和；`+0x18` 下一桶（i+1）。
- 权重：accept 时 `w10 = LUT[u32] ∈ {4,2,1,0}`（u32 0→4，1→2；2/3 已在 accept 被 `u32>1` 筛掉）→ **`total_w = 4·N0 + 2·N1`**（`N0/N1`=u32=0/1 的 accept 数）→ `total_w = u16[x20+0x1ff8]`。
- **`0x37EDD0`（保留门，◆ 复刻）**：参数 x0=p8 桶指针 → 桶和>16 返 1；否则沿桶链两两比 record[0]/record[1]，有一对 |Δ|≤1×|Δ|≤1 → 1；否则 0。**返回 0 = 丢 entry**（0x37FE40 / 0x37FE7C / 0x37FE30/6C 的 `bit5` 也直接丢：`W02[1].bit5` live=0）。

### 2.2 逐指令主线（◆；地址 file）

```
i=w19 ∈0..60 ; x27=&B[i] ; w7=count (0 初)
37FBCC: if B[i].sum==0 → i++ (37FBB8)
        if entry[count].p0==0 (37FBE0→) : 首次
             entry[count].p0=&B[i]; entry[count].sum=B[i].sum        (37FBE4–F4)
             若 [entry+8]!=0 → 37FB5C（log）→ 37FB80
             else → 37FC00
           已存在 → 37FB40: entry[count].sum += B[i].sum;  … → 37FB80
37FB80: w0 = B[i+1].sum ; w7=count
   if w0!=0 → 37FC40: w1=B[i].sum;  if w1>=w0 → i++ (continue，累加未停)
                     else (w1<w0 升肩):
                         if entry.sum >= w22 → 37FE60: if bit5→丢; if 0x37EDD0(entry+8)==0→丢;
                                                        否则 count++, [oldentry+0x10]=&B[i]; 新 entry[count].p0=&B[i], sum=B[i].sum
                         else → 37FC64: 清 entry，重设 entry[count].p0=&B[i],sum=B[i].sum
   if w0==0 (段尾) → 37FB8C: if entry.sum >= w22 → 37FE24: (bit5/0x37EDD0 同上) 过→count++,[entry+0x10]=&B[i]
                               else → 37FBA0: 清 entry
37FC00 (首次进入且 p8==0):
   if i==60 → 37FF6C: [entry+8]=&B[i]; if x27→log; → 37FB8C
   if B[i].sum <= B[i+1].sum → i++ (leave entry)
   else → 37FC18 [entry+8]=&B[i]; log → 37FB80
37FCA8 (i==0x3d 退出):
   if x24==0 → 37FE94
   if count<=1 → 37FE94
   else → trim 0x37FCB4–0x37FE00（live 空转，§3.1）→ 到 37FE00 → flag=1 (count 原样)
37FE94: if w7!=0 → 37FE00(flag=1); else 37FE98(flag=0) → fallback append 所有非空桶 → return
```

**实证（Unicorn，真指令）—— flag 判定条件**：

| 桶形（`桶:桶和`）| total_w | 结果 count / flag / entries（rep桶,sum）|
|---|---:|---|---|
| `{59:32}` | 32 | 1 / **1** / (59,32) |
| `{59:28}` | 28 | 1 / **0** / fallback (59,28) |
| `{30:16,40:16}` | 32 | 2 / **0** / fallback (30,16),(40,16) |
| `{30:16,31:16}` | 32 | 1 / **1** / (31,32) |
| `{58:16,59:16}` | 32 | 1 / **1** / (59,32) |
| `{30:8,31:8,32:8,33:8}` | 32 | 1 / **1** / (33,32) |
| `{30:4,31:4,32:4,33:4,34:4,40:16}` | 36 | 6 / **0** / fallback 全桶 |
| `{29:16,30:16}` | 32 | 1 / **1** / (30,32) |
| `{30:20,31:8,32:4}` | 32 | 1 / **1** / (30,32)（rep=run 内最大桶）|
| `{30:12,31:12,32:12}`（diversity 无 close pair）| 36 | 3 / **0** / fallback（0x37EDD0=0 丢 entry）|
| `{41:36,42:40,43:28,44:36,45:2,46:2}`（多段）| 144 | 2 / 1 / (42,104),(44,68) → **边界桶 43 被两段重复计入**（104+68=172>144）|

- **300 组随机桶形（满 diversity）→ `flag == (∃ 连续非空桶段 sum≥32)` 300/300 一致**（差 0）。
- 必要条件（稳）：**`total_w < 32` ⇒ flag=0**（任何 entry.sum ≤ total_w）。**`total_w≥32` 不充分**（要看是否连成一段、p8/filter 等）。
- 若一个「run」的段和≥32 且 p8 桶和>16（或 p8 桶有 close pair）→ flag=1；此外 `0x37EDD0` 可以把 run≥32 的 entry 也丢掉（上面 {30:12×3} 反例）。
- **flag=1 时 count = 留下的 entry 条数**（不是「合并后有 1 条」）；多数 live 场景 count=1（单段）。
- **`count==1` ⇒ `0x37F4E0` 在 `0x37F4F8 cmp` / `0x37F4FC b.ls 0x37F56C` 直接返回 entry0（不看 mode、flag、0x37F420）** —— 这是独立于 flag 的「大桶」来源。

### 2.3 flag=0 的两种「味道」与 fallback 细节

- flag=0 后 `0x37FE9C..0x37FEDC`：`x20 = bucket数组; x20+=0x5b8`；`x28` 从 x20 走到 x20+0x5b8（步 0x18）：`u16[x28+0x12]!=0` 就 `entry[count].{p0,p8,p10}=x28, sum=桶和; count++`。→ **fallback 后 entry 的 rep 桶=bucket 自己、sum=该桶桶和**，list 顺序=桶号升序。
- flag=0 的 count（返回后）= 非空桶数。`0x37F4E0` 默认支（mode∉{0,1,3}）随后走 `0x37F530`。
- 若 flag=0 且 fallback 后 count==1 → 又落 `count<=1` 分支 → entry0（同一桶）。

---

## 3. `0x37F530` 逐指令 / 0x37F4E0 分派 / 两处旧文修正

### 3.1 先修旧文：`0x37FCB4` 的「trim 带」认错了操作数（◆）

- `0x37FCB4 ldp w0,w2,[x24]` 的 `x24` = 0x37FAB0 arg2 = `0x380560` 的 **arg8**（[sp+0x28d0]，0x380868 载入）。
- `0x380560` arg8 = `0x380FB0` 的 **arg9**（0x38105c `ldr x0,[sp,#0x168]; str [sp]`）。
- `0x380FB0` arg9 = caller `0x381D90` 在 0x382108 `str x4,[sp,#8]` 的 **x4**；x4 上一写 = `0x381FB0 add x4,x2,x1`（x2=D+0xc，x1=(zone+12)<<2）→ **`D+0x3c+4·zone`**。
- 该处 0x381FB4/0x381FBC 读它两个 u16 → [sp+0x11a]/[sp+0x11c]，随后 0x381FCC–0x382008 用 D+0x45+4z/D+0x46+4z 把 `{cx,cy}` 夹到范围、`w7=cy*41+cx` → 0x382060–0x38207C 写回 `[sp+0x11a..0x11d]`。**这就是 center 种子 `{u8 cx, u8 cy, u16 idx}`**（0x3811C4 alt 路以 `[x2]/[x2+1]/[x2+2]` 用它：即「中心」）。builder 写点：`0x386238 sturb w20,[x21,#-0x11]→D+0x3d`、`0x38623c sturh w28,[x21,#-0x10]→D+0x3e`、`0x38624c sturb w5,[x21,#-0x12]→D+0x3c`（x21=D+0x4e）→ **D+0x3c={cx,cy,idx16}**。
- 用真值代入 0x37FCD0–D24：`s8=R+0x21c8≈2.75e7`，`anchor=R+0x21cc≈D0≈40000`；w0=`0x01B00A16`（cx=22,cy=10,idx=432；由 s16scale2 D45=0x04050914→rect(20,9,5,4)→中心(22,10)）→ `(w0−anchor)*s8>>31≈3.6e5` → clamp→30 → `L=30+30=60`。`[x24+4]`：zone0=zone1 center 字（同量级→60）、zone1=D+0x44 起的字（count,cx,cy,idx_lo → ~8e7→60）→ **H=60**。
- L=H=60：`0x37FD34` entry0 桶<60 → 找「最后一条桶<L 的 entry」→ `w20=count−1`；`0x37FDA0` w20≠0x3d；`0x37FDAC cmp w19(61),#0x3c → b.hi 0x37FF60`：`w19 = count−w20−1 = 0` → `0x37FDC0 b.le 0x37FE00` → **flag=1，count 不变 → trim 空转**。
- 对照（Unicorn 真跑）：把 w0/w2 换成旧假设的 **9822/42081**（A8/AC）→ L=0,H≈56 → 对 `{30:16,31:16,58:16,59:16}` 会把 (59,32) 裁掉 → count 2→1。**旧「trim 带=(A8,AC)」只在错误操作数下成立；真实 list 不会被 (A8,AC) 裁。** 旧文里「trim 把 30 裁掉 / trim 带决定 list 有无 30 桶」一类推论全部作废。
- （○ 留一线：若 center 字异常小（如 cx=cy=idx=0 → w0=0 → L=0）才可能裁；live 未见；下一枪可同拍读 D+0x3c 字确认。）

### 3.2 `0x37F4E0` 分派（◆ 复验）

| 条件（按顺序）| 动作 |
|---|---|
| `count==0`（0x37F4EC cbz）| `x28=0` → 0x37F7DC → 返回 0（NULL）→ pick_null |
| `count<=1`（0x37F4F8 cmp #1; 0x37F4FC b.ls 0x37F56C）| **返回 entry0**（x28 初=x1）→ 不看 mode/flag |
| `mode==1`（0x37F500）| entry0 |
| `mode==0`（0x37F508 cbz→0x37F5C4）| **最后一条**（`count−1`）|
| `mode==3`（0x37F50C→0x37F57C）| **桶和最大**（=0x37F530 同义，Unicorn 复核）|
| 默认 | `0x37F514–20`: `ldrb [ctx+0x818[1]]`（W+0x5C03）bit6；`0x37F524 tbnz w0,#6 → 0x37F5E0`；否则 `0x37F528 ldrb w0,[x1,#0x7a1]`；`0x37F52C cbnz w0 → 0x37F5E0`；否则 **0x37F530** |

### 3.3 `0x37F530` 逐指令（◆）

```
37f530: sub  w5,w5,#1              ; w5=count-1
37f534: sbfiz x0,x5,#5,#0x20       ; x0=(count-1)*0x20
37f538: add  x0,x1,x0              ; x0=&entry[count-1]
37f53c: mov  x28,#0
37f540: mov  w1,#0                 ; best=0
37f544: nop
37f548: ldrh w2,[x0,#0x18]         ; entry.sum
37f54c: cmp  w2,w1
37f550: csel w3,w2,w1,hi           ; w3 = (w2>w1)? w2 : w1
37f554: mov  w1,w3
37f558: csel x28,x28,x0,ls         ; (w2<=w1)? keep x28 : x28=x0
37f55c: sub  w5,w5,#1
37f560: sub  x0,x0,#0x20           ; 往前一条
37f564: cmn  w5,#1
37f568: b.ne 37f548
37f56c: mov  x0,x28 ; … epilogue ; ret
```

- **= entry.sum 最大者；严格 `>` 才换 → 并列保留先遇到的（从后往前扫）→ 即并列取下标大者=桶号大者**。
- 不读桶号（`bucket+0x10`）、不读 s16、不读 score；只看 `entry+0x18`。
- 返回后直接 epilogue → **不走 0x37F5FC–0x37F7D4（新候选 scan）**，不走 `0x37F420`。
- 之后 `0x3808A4 mov x20,x0` → `0x380974 bl 0x380170`（在 x20 的桶链里选 record）。

### 3.4 它会不会挑到 s16=440 那种大桶 → 会（◆）

- flag=0 的 fallback list：entry i ≡ 非空桶 i（p8=自身，sum=桶和）→ `0x37F530` 就是「**桶和最大的桶**」。score=60 是饱和（`…→59`），故若多数 accept 在 score 60（大 s16）→ 桶 59 和最大 → 选桶 59 → s16≳+435（440/570/706 全在）。
- 例（Unicorn）：`{59:32}`→flag=1 且 count1 也→桶 59；`{59:28}`→flag=0→fallback→0x37F530→桶 59。**两种 flag 都给大桶**。
- 也可能挑到「桶和最大」的中间桶（如 s16scale2 选到 score 33–42 的候选）——若该窗的桶和峰值在 33–42。**这与 flag=0/0x37F530 一致**。

---

## 4. 矛盾裁决（题面核心）

**原矛盾**：D58=1 → 两 zone mode=2；W02[1].bit6=0；若 `[list+0x7a1]=1` → 默认支应走 0x37F420 → 桶号离 30 最近 → s16≈−15 收敛。但实测 s16=440（w28 570；s16scale2 72–164）→ 不符。

**裁决**：**没有矛盾，是「flag=1 ⇒ 0x37F420 ⇒ 桶30」这条链的中间前提不成立。** 逐条：

| # | 情形 | 结果 | 与观测 440/570 自洽? |
|---|---|---|---|
| **A** | **flag=0**（合并 count==0 → 全桶 fallback）→ 0x37F530 桶和最大 | 选桶和最大桶 → 通常桶 59（score60 饱和）→ s16 大 | ✅ **首推**；有 accept 均值 5.68<8 的量级支持（§5） |
| **B** | **count==1**（合并只留 1 条，或 fallback 后仅 1 非空桶）| 0x37F4F8 cmp / 0x37F4FC b.ls → **entry0**（不看 mode/flag）→ 若该条 rep=59 → s16 440 | ✅ 与 flag 无关；v6open 单桶 59 即此 |
| **C** | flag=1 ∧ count≥2 → 0x37F420 | 取 **rep 桶**离 30 最近者。**若 list 无近 30 的 rep 桶**（全部 rep ≤1 或=59）→ 仍回 59 | 对 rt 的桶 59 而言要「全部 rep ≤1 或=59」→ **基本排除**（除非 list 只有 59 的 rep，则 count 会=1）|
| D | mode≠2 | — | 与 zone-augment 的 D58=1→两 zone mode2（0x36e/0x36f 都清 0）矛盾；**不动它** |

- 观察侧：rt 选中候选 s16 706/1065/906 → score 60 → 桶 59。**在「flag=1 ∧ count≥2」下，0x37F420 会选到离 30 最近的 entry；要它选 59，必须 list 的所有 rep 桶都离 30 ≥29（即 ≤1 或 59）** → 等价于 count==1，或 flag=0。→ **从观测也能反推：不是 flag=0 就是 count==1。**
- **建议口径**：把「mode=2 ∧ flag=1 → s16≈−15」写成条件句：**「flag=1 ∧ count≥2 ∧ list 里有近 30 的 rep 桶」** 才成立。下一枪读 flag/count/list 桶号即可把它钉死（§7）。

---

## 5. 离线判 live flag 能到哪（问题 4）

### 5.1 硬边界（◆，纯算术）

- 门限 `w22=32`（live：A4=0 → arg3=0 → w22=16；bit2=0 → ×2=32）。
- **flag=1 的必要条件**：存在连续非空桶段，其加权和 ≥32 ⇒ **total_w ≥32** ⇒ `4·N0 + 2·N1 ≥32`（`N0/N1`=u32=0/1 的 accept 数）⇒ **accept ≥8**（全 u32=0 时）／**≥16**（全 u32=1 时）。
- **`total_w<32` ⇒ flag=0**（充分）。
- **accept 多不充要**：`{30:16,40:16}`（32）→flag0；`{30:8,40:8,50:8,59:8}`（32）→flag0。

### 5.2 用旧数据的量级（◇；rt 窗）

| 量 | 值 | 来源/算式 |
|---|---:|---|
| accept | **29770** | v95cg 计数（`offline_s16_magnitude_why` §0.3-13 引用；v95cg 16 站）|
| pick_nn | **2598** | 同上（0x380978 x0≠0 计数）|
| pick_null | **2640** | 同上；code5=2640 |
| **pick 调用** | **5238** = 2598+2640 | =4×1309.5 → Y1≈1310 ✓（e390=1504/call=1300 同量级）|
| accept / pick 调用 | **5.68** | 29770/5238 |
| （若 u32 全 0）W̄ | **22.7** | 4×5.68 < **32** → **平均调用到不了 flag=1** |
| 成功调用条件均值 | **11.45** accept | 29770/2598（**前提**：shape=1 下 `pick_null ⇔ accept==0`；见 §5.3）|
| 条件 W 区间 | **22.9–45.8** | 11.45×{2,4}；均值取中 ~34 → **成功调用里 flag=1 可达** |

- 对照：`cg30_console_h1`：y1=401，accept=19751，pick_nn=839，pick_null=908 → pick=1747（4.36/Y1）→ **accept/pick=11.31** → W∈[22.6,45.2]；`cg_read_h0`：133 Y1，accept=3241，pick_nn=209，pick_null=57 → 266 调用 → **12.2/pick**。**这两个窗 accept 密度更高 → flag=1 更可能**。**rt 的 5.68 明显更稀**。
- **没有一列 live 的桶和/桶号/flag**（32 列 pdmulti 都没有；rt/s16scale2/w28 也没配 console 计数）→ **不能从数据直接算 flag**。

### 5.3 「pick_null ⇔ accept==0」的支撑（◇）

- 0x380170：`x1=0`（0x37F4E0 返回 NULL，count==0）→ 0x380184 cbz → 立即返回 0 → pick_null。
- 若 accept>0：list 非空（合并或 fallback 至少 1 条），entry+8 指向的桶非空；0x380170 的 tier 0..3 循环必在 tier 0/1 找到 record（accept 已筛 u32≤1）→ x0≠0；对 60p **shape=1**：`0x3802CC → 0x38043C`（shape≠0xf）→ 直接返回 x0（不走边界规则、不返回 0）。⇒ **accept>0 ⇒ pick_nn**；**⇒ pick_null ⇔ accept==0**（shape=1 前提下）。
- 结论：**成功调用均值 11.45** 是可信的；拍间分布未知（Poisson 示意：若 accept~Poisson(11.45)，P(accept≥8)≈0.88；但 flag=1 还要「连成一段 + p8 过 0x37EDD0」，实际更低）。

### 5.4 读数告警（◆，必须随引用带上）

- rt/rt2 的 v95cg 门计数与旧 stock 60p 不相容：`nb7c/g3p=92.0%`（v6fail≈0）vs 旧 stock 60p `v6fail 88–95%`；`g3p/w27p=2.9%` 又像 stock 150。**该 run 的 gate 配置/场景不是旧 stock 基线**（可能挂过 v6 门旁路）。⇒ **accept=29770 只能当「量级/窗口读数」**，不能当 stock 60p 的代表；**s16scale2/w28 两轮连 console 计数都没有（○）**。

### 5.5 「反推」能做到哪一步（◇）

- 若同拍选中桶=59（rt 那样）且 mode=2：
  - 「flag=1 ∧ count≥2」要求 list 所有 rep 桶离 30 ≥29 → 只能 rep∈{≤1,59} → 基本等价 count==1；
  - ⇒ **观测反推：flag=0 或 count==1**（两者都不能再分）。
- 若同拍选中桶=33..42（s16scale2）：flag=1∧count≥2 的可能不能排除（list 里可能没有更近 30 的 rep）。**必须读 list 桶号**。
- **最终判据只有一个：live 的 `[list+0x7a1]` + `[list+0x7a0]` + list 桶号**；离线到此为止（不能定）。

---

## 6. 不依赖 flag 的强制 0x37F420 路（问题 5）

### 6.1 结论

- **A1（0x37F524 `tbnz w0,#6` → `b 0x37F5E0`，`e0053037`→`2f000014`）本身就在 flag 读取之前**（0x37F524 早于 0x37F528）→ **不依赖 flag，也不依赖 bit6**。它等价于下面三选一（都在默认支内、都到 0x37F5E0 的 `bl 0x37F420`）。
- **0x37F530 不是 branch 目标**：全镜像 b/bl/b.cond/cbz/cbnz/tbz/tbnz 无一把目标指到 0x37F530（只是 0x37F52C 的 fallthrough）。**不能单条改 `b 0x37F420`**：
  1. 到 0x37F530 时 `x0 = 0`（刚 `ldrb w0,[x1,#0x7a1]` 的 flag 值），而 `0x37F420` 要 `x0=list`；
  2. 0x37F420 结尾 `ret` 用的是 x30（0x37F4E0 的 caller，=0x3808A4）：如果直接 `b` 过去，返回时 **0x37F4E0 的 prologue（stp x19,x20,x28,x30 …）没恢复**、x19/x20/x28 也没恢复 → 破坏栈；
  3. 0x37F5E0 的 `mov x20,x1; mov x22,x2; mov x23,x3; mov x0,x1; bl 0x37F420; mov x28,x0` 这套「存上下文+调用+放回」不可省。
- **→ 要用 1 条指令，就改成跳 `0x37F5E0`（不是 0x37F420）**；三处任选其一：

| # | file | 原字（LE bytes）| 新字（LE bytes）| 指令 | 说明 |
|---|---|---|---|---|---|
| A1（已有）| `0x37F524` | `e0053037`（`373005e0`）| `2f000014`（`1400002f`）| `tbnz w0,#6,0x37f5e0` → `b 0x37f5e0` | 最早；连带绕过 bit6 测试 |
| **A1b** | **`0x37F52C`** | `a0050035`（`350005a0`）| `2d000014`（`1400002d`）| `cbnz w0,0x37f5e0` → `b 0x37f5e0` | **只跳过 flag 判定**；最贴合「不依赖 flag」 |
| **A1c** | **`0x37F528`** | `20845e39`（`395e8420`）| `20008052`（`52800020`）| `ldrb w0,[x1,#0x7a1]` → `mov w0,#1` | 把 flag 读成 1 → `cbnz` 必走 0x37F5E0；仍过 bit6 那关（bit6=0 → 落到 0x37F528，OK）|
| **A1d** | **`0x37F530`** | `a5040051`（`510004a5`）| `2c000014`（`1400002c`）| `sub w5,w5,#1` → `b 0x37f5e0` | 落进最大和支就跳走；**0x37F530 非 branch 目标**、无别路进入 → 等价 A1 |

（均 capstone 反汇编复核：0x1400002d → 0x37F52C+0xB4 = 0x37F5E0；0x1400002c → 0x37F530+0xB0 = 0x37F5E0；0x52800020 = `mov w0,#1`。A1d 的 2c 是 0x2c=44，0xB0/4=44 ✓。）

### 6.2 副作用 / 生效域 / 风险（◆）

- 生效域：**只在 `mode∉{0,1,3}` 且 `count≥2`**（count≤1 在 0x37F4F8 早退、mode0/1/3 在 0x37F500–510 早退，都到不了这 4 个点）。**count==1 想改也改不动**（见 §4-B）。
- 寄存器/状态：到 0x37F524 之前只改过 x0、w5；**x1(list)/x2/x3/x4 原样**；0x37F5E0 立刻 `mov x0,x1` 重建 x0；`tbnz`/`cbnz` 不改寄存器；被跳过的只有 `ldrb w0,[x1,#0x7a1]`（无副作用）。
- A1c 改后 w0=1；0x37F5E0 里 `mov x0,x1` 覆盖 w0 → 无残留。
- A1d 跳过 0x37F530 的循环：w5、x0、w1、x28 被 0x37F5E0 重写；无漏。
- **0x37F5E0 之后的 caveat（对 A1/A1b/A1c/A1d 都一样）**：`0x37F5FC–0x37F7D4` 的新候选 scan：`x22=center window ptr` 非空且 `[x22+2]`,`[x22+3]` 均非 0 时才有机会把 `x28` 改成最后一条（0x37F7BC `x28=x26`）。`[x22+2]/[x22+3]` 来自 `0x37EFA0` 按 dims 生成；dims 由 `0x381F54 ldrb w2,[W02+1]; tbz w2,#7 → 0x382228 strh wzr,[sp+0x118]`（**bit7=0 ⇒ dims=0**）。**live W02[1]=0 → dims 0 → `0x37F604 cbz → 0x37F7D4` 早退 → 恒 bestE**。**若 live bit7=1 → 重新评估**（下一枪同拍读 `W02[1]` bit7）。
- 若只做 A1 而不改 mode（zone1 若 mode=0，A1 对它无效）：依 zone-augment（D58=1 → 两 zone mode2）现无 mode0 对象；如 live `D+0x36f=1` 则要 A2（0x380898 `e0eb68b9`→`40008052`）→ 但那是另一条（本报告未改）。
- 不建议先动 `0x37F530`→`0x37F420` 之类会破坏栈的改法；**A1 已足够且最干净**。

---

## 7. 下一枪要读什么（判据）

### 7.1 必读（同一 Y1 / main 拍；推荐站 0x3808A4 = `bl 0x37F4E0` 返回后；SP 仍是 0x380560 的 SP）

| 量 | 位置 | 说明 |
|---|---|---|
| **flag** | `u8[SP+0x128+0x7a1]` | 0/1，判 A/B |
| **count** | `u8[SP+0x128+0x7a0]` | 0/1/2… |
| **list entry 桶号 (all)** | `u8[ [e+8]+0x10 ]`，e=`SP+0x128+0x20*k`, k<count | 排序、是否含近 30、最大桶号 |
| **list entry 桶和** | `u16[e+0x18]` | max-sum 属谁；`{e+0x10}`=p10 也可看 |
| x20（0x37F4E0 返回）桶号 | `[x20+8]+0x10`（x20 暂存于 0x3808A4 的 x0，之后 x20）| 到底选了谁 |
| mode | 0x380898 的 w0（或 0x3808A0 前的 x1/mode → 现成 `[sp+0x28e8]`）| 确认 2 |
| W02[1] | `0x4_0F875C03` | **bit6**（0x37F524）、**bit7**（中心窗 dims）|
| D+0x36e / D+0x36f | `0x4_15C893BE` / `0x4_15C893BF` | 两 zone 的增补 flag（应 0/0）|
| D+0x58 / S+A4 | `0x4_15C890A8` / S+A4 | shape / A4=0 确认 |
| total_w | `[SP+0x8d0+0x1ff8]`（或 [sp+0x28c8]）| 对照 accept 数 → W 实值 |
| 计数（探针）| `0x37FE04`（flag=1 写） / `0x37FE98`（flag=0 写） / `0x37FE94` | 直接看走了哪条；`0x37F5E0` 命中 vs `0x37F530` 命中 |
| 0x380978 的 x0 | pick_null/nn | 已有 |

### 7.2 判读表

| 观察 | 结论 / 下一步 |
|---|---|
| **flag=0** | 默认支 → `0x37F530`。看 x20 桶号：应 = 「list 里 entry.sum 最大者的 rep 桶」= 全桶 fallback 下**桶和最大的桶**；rt 应为 59。→ **A 成立，矛盾解**。 |
| **flag=1 ∧ count=1** | `0x37F4E0` 在 `b.ls` 返回 entry0 → 不看 mode。x20 rep 桶=59 即 **B 成立**。 |
| **flag=1 ∧ count≥2** | 0x37F420 argmin：x20 桶号 = list rep 桶里离 30 最近者。若 x20 桶=59 且 list 里有 30 附近 rep 桶 → 与代码不符（查 mode、是否 0x37F5E0 没走到）。若 list 里**没有**近 30 桶 → `C` → 需看桶分布（为什么全部偏离）。 |
| flag=1 ∧ count==0 | 不可能（flag=1 ⇒ count>0）。若看到 → 采样点/时序错。 |
| **count==0** | 0x37F4E0 返回 NULL → pick_null。⇒ 该拍 accept=0（若 shape=1）→ 查 scan 计数。 |
| **W02[1].bit7=1** | 0x37F5FC 的新候选 scan 可能改写 x28（0x37F7BC）；A1 后要看 `*param5`/0x37F7BC 计数。 |
| **W02[1].bit6=1** | 默认支本来就走 0x37F5E0（A1 无增量）→ flag 无关。 |
| list 里 entry.sum 最大者的 rep 桶 ≠ x20 桶（flag=0 时）| 与 0x37F530 语义不符 → 复查 list 读取偏移/时序 |
| `D+0x36f=1` | 增补发生 → zone1 mode0 → 得先 A2（与 zone-augment 的 D58=1 预测冲突→复采 D58）|

### 7.3 探针最小集（若只能加 1 站）

在 `0x3808A4`（或 `0x3808A0` 前）一次读：`SP+0x128+0x7a0`(1B)、`+0x7a1`(1B)、`count` 条 entry 的桶号/桶和（建议前 8 条，或全 61×0x20=0x7a0 B 一次 dump 进洞）。**这一站就能定 flag、count、list 桶号、rep 桶**。加计数：`0x37FE04`/`0x37FE98` 命中（flag 写者），`0x37F5E0` vs `0x37F530` 命中。

---

## 8. 未决（○）与边界

- **○ live**：`[list+0x7a1]`、`[list+0x7a0]`、list 桶号/桶和（**都没有任何一列采过**）；`W02[1]` bit7；`D+0x36e/36f/D58` 同拍；`0x37EDD0` close-pair 频度；`center word(D+0x3c+4z)` 是否可能异常小（trim 才可能生效）。
- **○ 桶分布**：没有直方图（v95cg 未装 u32h/chist）；`u32` 权重分布未知 → W 的准确值未知（本报告只给 [2·accept, 4·accept] 界）。
- **○** `0x37FAB0`被两个调用点（0x38088c main、0x381b38 alt）× 每 Y1 2 face×2 zone 共 4 次；本报告基于 main 调用点（x2=center/arg3=flag 配置），alt 调用点同函数同语义（其 x24 也是 center/由 0x381b48 附近传入）；未单独复核 alt 的 arg 值（不改变 flag 机制）。
- **○** `mode3`=max-sum 的 Unicorn 结论：基于 4 组桶形；不改本报告主结论（60p 是 mode2）；旧文若引用「mode3=min」需另核。
- **○** 旧报告「trim 带=(A8,AC)」作废后的连锁：凡「trim 裁掉 30 桶/把桶 59 裁掉」的推论（如 pickmode §3 / s16_pick §2.2）都应删除或改写为「trim 空转；list 无近 30 rep 桶只能来自桶分布本身（或 fallback 后只有高桶）」。
- **○** A1/A1b/A1c/A1d 只做静态+Unicorn 核对，未上机；未改其它文件。
- **○** `0x37F530` 分支里当 entry.sum 全 0 的退化（x28=0，返回 NULL）不会在 live 发生（fallback 只 append 非空桶 sum>0；合并 entry.sum≥32）。

---

## 9. 复算 / 地址清单

```
# ---- 只读 work/compress_pr_app.bin；capstone 5.0.7；Unicorn 2.1.4 ----
# 0x37FAB0 (0x37FAB0..0x37FFB0) 入口: x0=R, x1=bucket(sp+0x8d0), x2=center, w3=arg3, x4=list(sp+0x128)
#   0x37FAD8 mov x2,#0x7a8 ; 0x37FAE4 w22=16 ; 0x37FAEC bl 0x25c(memset)
#   0x37FAF0 cbz w19 → skip ; 0x37FAF4 ldrh [x20+0x1ff8](total_w) ; 0x37FB04 cmp #0xf ; 0x37FB08 csel
#   0x37FB0C-3C: ctx+0x818→[+1] ; 0x37FB30 ubfiz w0,w22,#1,#0xf ; 0x37FB34 tst x1,#4 ; 0x37FB38 csel → w22=32
#   0x37FBCC loop(B[i].sum) ; 0x37FB40 entry.sum+= ; 0x37FB80 next ; 0x37FB8C 段尾 ; 0x37FC00 首入
#   0x37FC18 [entry+8]=&B[i] ; 0x37FC40 升肩 ; 0x37FC60/0x37FE60 收尾/新段 ; 0x37FC64 重开
#   0x37FE24 段尾收尾 ; 0x37FE38 bl 0x37EDD0 ; 0x37FE40/7C b.eq→丢 ; 0x37FE44-5C / 0x37FE80-90 count++
#   0x37FCA8 exit ; 0x37FCAC cmp w7,#1 ; 0x37FCB4 ldp w0,w2,[x24] ; 0x37FCD0 ldr [x25+0x21c8] ; 0x37FCD4 [x25+0x21cc]
#   0x37FD34-9C 找 w20/w19 ; 0x37FDB4 w19=w19-w20-1 ; 0x37FDC0 b.le 0x37FE00
#   0x37FE00 mov w0,#1 ; 0x37FE04 strb w0,[x26,#0x7a1] ; 0x37FE94 cbnz w7,0x37FE00 ; 0x37FE98 strb wzr,[x26,#0x7a1]
#   0x37FE9C-0x37FEDC fallback(all nonempty buckets) ; 0x37FEE0 epilogue
# 0x37F4E0: 0x37F4EC count ; 0x37F4F8 cmp #1/b.ls 0x37f56c ; 0x37F500 mode1 ; 0x37F508 cbz→0x37f5c4(last)
#           0x37F50C cmp3→0x37f57c(maxsum同理) ; 0x37F514-20 ctx+818[1] ; 0x37F524 tbnz#6 ; 0x37F528 flag ; 0x37F52C cbnz
#           0x37F530-568 maxsum ; 0x37F56C epilogue ; 0x37F57C-5C0 (=maxsum) ; 0x37F5C4-5DC last ; 0x37F5E0→0x37F5F8 bl 0x37F420
# 0x37F420: 0x37F42C count ; 0x37F464 [e+8] ; 0x37F478 [b+0x10] ; 0x37F47C subs #0x1e ; 0x37F484-490 csel(le→取后)
# 0x380560: 0x380868 ldr x2,[sp,+0x28d0] ; 0x380880 ldrb w3,[sp,+0x28f0] ; 0x38088C bl 0x37FAB0
#           0x380898 ldr w0,[sp,#0x28e8](mode) ; 0x3808A0 bl 0x37F4E0 ; 0x3808A4 mov x20,x0 ; 0x380954 mode 2 读 ; 0x380974 bl 0x380170
# 0x380FB0: 0x380FD0 stp x4,x5,[sp,#0x118] ; 0x381028 ldp x4,x5,[sp,#0x118] ; 0x38105C ldr x0,[sp,#0x168]→[sp]
# 0x381D90: 0x381F24 x24=[x27+8] ; 0x381F2C [sp+0xd8]=[sp+0x10e+zone] ; 0x381F54-70 W02[1] bit7/dims
#           0x381FA4 x1=x23+0xc;x2=x20+0xc;x1<<=2;x4=x2+x1=D+0x3c+4z ; 0x381FB4 u16[x2+x1] ; 0x381FBC u16[x4+2]
#           0x382100 strb [sp+0x28] ; 0x382108 str x4,[sp+8] ; 0x38211C x4=x20+0x5c ; 0x382130 [sp]=sp+0x11a ; 0x382144 bl 0x380FB0
# 0x381D90 caller: 0x381E8C/98 set per-zone flag(A4>=10) ; 0x381F1C reads it
# builder: 0x386020 x28=D+0x4e; x21=x28 ; 0x386024... ; 0x386238 sturb w20,[x21,#-0x11]→D+0x3d ; 0x38623c sturh w28,[x21,#-0x10]→D+0x3e
#          0x38624c sturb w5,[x21,#-0x12]→D+0x3c ; 0x386244 strh w28,[x21,#2]→D+0x50 ; 0x386254 strh w0,[x21]→D+0x4e
# 0x37EDD0: 0x37EDD4 cmp w1,#0x10 ; 0x37EDDC [x0] head ; 0x37EE10-3C pair check ; 0x37EE40 return1 ; 0x37EE48 return0
# 0x380170: 0x380184 cbz x1→0 ; 0x3801AC x19=[x1+8] ; 0x3801B0-1B8 flag(tier); 0x380280 return0 ; 0x3802CC shape gate ;
#           0x38043C shape!=0xf → return x0 ; 0x38043C/40 shape==0xf → 0x3802d8(边界)
# 0x37F5E0: 0x37F5F8 bl 0x37F420 ; 0x37F5FC x28=x0 ; 0x37F600 cbz x22 ; 0x37F604/60C dims ; 0x37F7D4 → 0x37F56C(return x28)

# ---- 桶阈值仿真（Unicorn；见 /tmp/flag7a1/{emu.py,fuzz2.py,test4/5/6/8/9.py}）----
#  w22=32（arg3=0,bit2=0）:
#   {59:32}→(1,flag1) ; {59:28}→(1,flag0,fallback) ; {30:16,40:16}→(2,flag0)
#   {30:16,31:16}→(1,flag1,(31,32)) ; {58:16,59:16}→(1,flag1,(59,32)) ; {30:8,31:8,32:8,33:8}→(1,flag1,(33,32))
#   {30:12,31:12,32:12} (无 close pair) → flag0 ; {30:4,31:4,32:4,33:4,34:4,40:16} → flag0
#   fuzz 300: flag == (∃ contiguous nonempty run with sum>=32) 300/300（diversity 全过时）
#  flag=1 ⇒ 必有 run 段和≥32 ⇒ total_w≥32 ⇒ accept≥8(all u32=0)/≥16(all u32=1)

# ---- 计数复算（rt, v95cg；带门配置告警）----
#  pick=2598+2640=5238 → Y1≈5238/4=1309.5 ; accept=29770 → 5.68/pick
#  mean W(u32全0)=4*5.68=22.7<32 ; 成功调用 accept=29770/2598=11.45 → W∈[22.9,45.8]
#  cg30 h1: y1=401, accept=19751, pick=839+908=1747 → 11.31/pick
#  cg_read h0: y1=133, accept=3241, pick=209+57=266 → 12.2/pick
#  cg60e h1: y1=1283, accept=0, pick_null=5132=4×1283
```

**一句话交付**：`[list+0x7a1]` 只在 `0x37FAB0` 里被写两次——`0x37FE04` 置 1、`0x37FE98` 清 0；**清 0 仅当合并循环结束 count==0 → 立刻走「全非空桶 append」兜底（flag=0 = fallback 被调用，不是 trim/重复）**。live 门限 `w22=32`，**flag=1 ⇔ 存在一个「连续非空桶段」加权和≥32 且 `0x37EDD0(p8)` 通过**（实证）；`total_w<32` 必 flag=0。**`0x37F530` 取 entry.sum 最大者（并列取桶号大者），不读桶号/s16，返回 entry 后直接返回、不跑 0x37F420/新候选 scan**——flag=0 的 fallback 下它选「桶和最大的桶」，**桶 59/score 60 → s16≳435 → 440/570 完全自洽**；此外 `count==1` 时 `0x37F4E0` 早退返回 entry0，也不看 mode/flag。⇒ **矛盾解：不是 D58 错，也不是 mode 错；是「flag=1 ⇒ 0x37F420 ⇒ 桶30」这步没有前提（flag 未必=1；count==1 绕过；0x37F420 的 argmin 是对 entry 的 rep 桶做而非原桶集合）**。离线只能用 `accept=29770 / pick=5238=5.68 → W̄≤22.7<32` 说「平均拍到不了 flag=1、flag=0 是常态」，**定不了 live flag（须读 `[SP+0x128+0x7a1]` 与 list 桶号）**；不依赖 flag 的路已有 **A1（0x37F524→`b 0x37f5e0`，本来就在 flag 读取之前）**，还有等价的 0x37F52C / 0x37F528 / 0x37F530 三条单指令改法（**不能直接 `b 0x37F420`**：x0 不是 list、且会跳过 0x37F4E0 的栈恢复）；另修旧文两处：**trim 带不是 (A8,AC) 而是 center 字 → trim 空转**，**mode3 实为 max-sum**。
