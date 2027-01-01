# round11 · offline：候选单变量补丁「编码 + 语义」验证（一页纸）

> 2026-12-18 22:07–22:12｜子代理 `verify-patches2`｜**只读离线**：未连相机、未跑 QEMU/stage、未改其它文件。
> 二进制 `work/compress_pr_app.bin`（36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）；capstone 5.0.7 + Unicorn 2.1.4 本地直跑。
> 口径：**file**=镜像偏移；**VA**=file+`0x1_1CA36000`；**PA**=VA+`0x3_00000000`=file+`0x4_1CA36000`。下文地址均 **file**（PA 另列）。

## 0. 先看结论（4 条）

1. **A2 / u32 门 / w11 / N1 / N2 / N3 / D1 / D0′ 两处：地址、原字节、新字节全部复核通过**。原字节与候选表一致；新字节 capstone 解码即预期指令；已给 PA 的与 readplan2 所列 `0x4_…` 一致。**没发现错地址/错编码。**
2. **w11 gate 的 4B 找到了**：`file 0x37ABA8`（PA `0x4_1CDB0BA8`）：`01 e1 ff 34` = `cbz w1, 0x37a7c8` → `08 ff ff 17` = `b 0x37a7c8`。**4B 是 0x37ABA8 的 `cbz`（不是 0x37ABA4 的 `ldrb`，也不是 0x37ABAC 的 `b`）**；nodes-pd §0.2-4 / §K7 / 附A 给出 `0x37ABA0/0x37ABA8/0x37ABAC` 三条（`cbz w1,0x37a7c8` / `b 0x37a7d4`），readplan2 §6.2 同址给出同一对字节，本轮从 file 读出原字节并 capstone + Unicorn 复核。路径：`w11==1` → `0x37aba0` 读 R 字节 → 原 `cbz`（R=0→valid）/`b 0x37a7d4`（R≠0→invalid）；补丁后 R≠0 也进 `0x37a7c8`；该处 `cmp w11,#0; ccmp w3,#0,#4,ne; b.ne 0x37aae4` → **w3≠0 即 valid，w3=0 仍 invalid**。
3. **Unicorn 已跑**（局部代码段 + 寄存器/内存，不是整函数仿真）：A2、u32 门、N3、D1、D0′ 的指令效果；w11、N2 的**原/补丁控制流对照**。结果见各条。
4. **推荐序（条件式）**：**A2 → u32 门 → w11 放宽 → N1 → N2 → N3 → D1 → D0′**。前三者 4B 单点、语义最清楚；N1–N3 必须先有 live list/trim/桶和证据；D1/D0′ 是供数侧诊断，风险高，D0′ 是 3 处写（2 代码 + 1 数据）。**readplan2 的 Boot A 前置门（SAME_GEN / good_accepted / D+0x36f / list 重放）仍优先；本表的“推荐度”是离线可投性，不是无条件执行序。**

## 1. 逐条（原字节 → 新字节 / 改的指令 / 预期 / 风险）

### A2 — `0x380898`（PA `0x4_1CDB6898`）
- 原 `e0 eb 68 b9` = **`ldr w0,[sp,#0x28e8]`**（读 mode）；新 `40 00 80 52` = **`mov w0,#2`**。下一条 `0x38089c ldp …`、`0x3808a0 bl 0x37f4e0` 不变。**只改 0x37F4E0 这一次调用**；`0x380954` 的 mode 读取与 0x380170 的 w24 不改。
- Unicorn：w0 预置 `0xdead`，原从栈读到 `0x1234`；补丁后 `w0=2`。
- 预期：4 条 (pass,zone) out 全按 mode=2 走默认支（`0x37F5E0`/`0x37F530`）。**对象仅 zone1 mode0（D+0x36f≠0）**；zone0 恒 mode2；`0x37F4F8` 先判 count≤1 → 返 entry0。
- 风险：count≤1 / list 无 30 邻桶（ns5 `{B0,B59}`→仍 B59）时无收益；诊断性质。

### u32 门 — `0x38070C`（PA `0x4_1CDB670C`）
- 原 `1f 04 00 71` = **`cmp w0,#1`**；新 `1f 08 00 71` = **`cmp w0,#2`**。上下文：`0x380708 ldr w0,[x0,#0x8a8]`（x0=[sp+0xa8]+4·idx，[sp+0xa8]=x25+0x6000；与报告「block+0x628」同物 ⇔ block=x25+0x6280），`0x380710 b.hi 0x3807d0` = skip_u32。新 `cmp #2`+`b.hi` ⇒ 接受 u32∈{0,1,2}，仍拒 3；权重 LUT `0x380f90`={4,2,1,0} → u32=2 权 1。
- Unicorn：w0=1 原/新 ACCEPT；w0=2 原 SKIP→新 ACCEPT；w0=3 原/新 SKIP。
- 预期：只多接受 u32=2（权 1）；**只在别的窗（cg/sb）有量**；ns5 只多 idx571/+333、idx775/+1108 两格且都差 → ns5 无益；只可能 code1/弱 main，**不产 code0**。
- 风险：把远格放进 accept；与 A2 不得同 boot 叠。

### w11 gate — `0x37ABA8`（PA `0x4_1CDB0BA8`）★ 4B 定位
- 原 `01 e1 ff 34` = **`cbz w1, 0x37a7c8`**；新 `08 ff ff 17` = **`b 0x37a7c8`**（target 经 Unicorn 命中）。上下文：`0x37a7c0 cmp w11,#1; 0x37a7c4 b.eq 0x37aba0` → `0x37aba0 add x1,sp,#0x12a; 0x37aba4 ldrb w1,[x1,x20]`（R 字节）→ 原 `0x37aba8 cbz`→`0x37abac b 0x37a7d4`(invalid)。改后 R 被旁路。
- Unicorn（w11=1,w3=1）：原 R=0→`0x37aae4` VALID、R=1→`0x37a7d4` INVALID；补丁后 R=0/1 均→`0x37aae4` VALID；**补丁 + w3=0 → 仍 `0x37a7d4` INVALID**（`ccmp w3,#0` 守门保留）。
- **等价备选**（未单独 Unicorn 跑）：`0x37ABAC` 原 `0a ff ff 17`（`b 0x37a7d4`）→ `07 ff ff 17`（`b 0x37a7c8`），保留 R=0 的 `cbz`。**不要**把 0x37ABA8 改 nop（会落到 `0x37abac b 0x37a7d4` → 全 invalid，方向相反）。
- 预期：sb 窗 `w11==1∧R≠0` 的 39,073 格（占 invalid 的 16.1%）解禁，valid 上限 20,179→59,252（**×2.94**）；w11==0 的 203,470 仍 invalid；u32 分档不变；只影响 block1 单相格。
- 风险：**R 语义未解**（为何 R≠0 要 invalid）；解禁格 P̄ 只来自 1 phase（w3=1），s16 噪声/假产品可能更大；可能只增 u32=2/3 或远格（K7 未读）。**先决**：stage-B 计数 / P block 单相 invalid 证据；不能只凭 valid 少就投。

### N1 — `0x37FACC`（PA `0x4_1CDB5ACC`）
- 原 `f8 03 02 aa` = **`mov x24,x2`**；新 `f8 03 1f aa` = **`mov x24,xzr`**。语义：`0x37FCA8 cbz x24,0x37FE94` 恒跳走 trim，`0x37FCB4 ldp w0,w2,[x24]` 不再执行（避免 x24=0 解引用）→ 关 trim（不按 S+A8/AC 裁桶）。
- 预期：保留 pre-trim 全桶（flag=1、count 原样），`0x37F420` 仍按 |桶−30| 选；仅当 live S+A8/AC 高到把 30 邻桶裁掉时有对象。ns5（L=56、list{B0,B59}）→仍 B59。
- 风险：多留的桶可能把 pick 从近桶拉走；先读 S+A8/AC/trim 后 list 再投。

### N2 — `0x37EDD8`（PA `0x4_1CDB4DD8`）
- 原 `48 03 00 54` = **`b.hi 0x37ee40`**；新 `1a 00 00 14` = **`b 0x37ee40`**（0x37ee40=`mov w0,#1; ret`）。语义：`0x37EDD0` 由「`u16[x0+0x12]>0x10` 或 close-pair 才返 1」变成**恒 1**（等价 bit5=1，但只改这一处、两个调用点共用）；≤0x10 的原 close-pair 判（无 pair 在 `0x37ee48` 返 0）被跳过。
- Unicorn：`u16[x0+0x12]`=5/0x10 时原→`0x37ee48`(返 0)、新→`0x37ee40`(返 1)；=0x11 时原/新均→`0x37ee40`(返 1)。
- 预期：解锁「run 和≥32、但 rep 桶和≤16 且无 close-pair」的段；ns5 无对象（被丢的 10/17/24/35 run 和 2/2/2/4<32）。
- 风险：把隔离单桶放进 list；先有 live list/桶和证据。

### N3 — `0x37FB38`（PA `0x4_1CDB5B38`）
- 原 `16 00 96 1a` = **`csel w22,w0,w22,eq`**；新 `1f 20 03 d5` = **`nop`**。上下文：`0x37fae4 w22=16`；`0x37fb30 ubfiz w0,w22,#1,#0xf`(=32)；`0x37fb34 tst w1,#4`；`0x37fb38 csel`（bit2=0→w22=32）。nop 后 w22 保持 16（arg3=0 时）；arg3≠0（0x37fb08 赋 w22）也不再 ×2。
- Unicorn：初始 w22=16、bit2=0 → 原 32 / 补 16；bit2=1 → 原/补 16。
- 预期：w22 门槛 32→16；16≤桶和<32 的 run 也可成 entry（仍受 0x37EDD0）；ns5 桶和 2/2/2/4<16 无对象。
- 风险：低和桶进 list；需 live 桶和分布有 16–31 的 run；arg3=0（A4<10）时才确定是 16。

### D1 — `0x4E0A04`（PA `0x4_1CF16A04`）
- 原 `f4 3f 40 b9` = **`ldr w20,[sp,#0x3c]`**；新 `d4 05 80 52` = **`mov w20,#0x2e`**。语义：0x4E09D0 唯一 eSM 取数点；w20=46 后 `0x4E0A18 mov w0,w20`、`0x4E0A20 ubfiz x2,w20,#3,#0x20`（表索引也按 46）、`0x4E0A3C str w20,[x19,#0x1c]` → 所有 0x4E09D0 产物 eSM=46，snapshot/movieCtx 刷新源都变 46。
- Unicorn：`[sp+0x3c]=0x2a` → 原 w20=42、新 w20=46。
- 预期：请求 eSM46 份额 7.6–10%→~100%；**不改 eSensorMode(42)/TG/几何** → 高概率「SDM10 参数 × h2v2 源」假产品/左半/1 s 报错。**全格式全局**（30p/静照也 46）。
- 风险：极高，仅诊断级；一次只它；主率崩/左半/报错立即回滚。

### D0′ — `0x956820` / `0x956850` → `ret`，再写 `0x4_11F2BDC4=46`
- 原（两处均）`fe 0f 1f f8` = **`str x30,[sp,#-0x10]!`**；新 `c0 03 5f d6` = **`ret`**。PA `0x4_1D38C820` / `0x4_1D38C850`。第三处是 DRAM 数据：`0x4_11F2BDC4`（snapshot+0x94）=46（u32）。两函数入口都在 4B 边界（不是函数中段）。
- Unicorn：两处 `ret` 后 pc=x30、sp 不变（0x110000）→ 未做 prologue 即返回，安全。
- 语义：0x956820=payload→snapshot 0x168 B；0x956850=movieCtx→snapshot 0x168 B；两写者都 ret ⇒ snapshot 冻结，写 +0x94=46 持久（据 esm46 报告：全镜像只这两个写者）。
- 风险：**整块 snapshot 0x168 B 全冻**（f4/param/fps 也旧）；建议先把 cam+0x17C8..0x17F7 的 48 B sDriveInfo 拷到 snapshot+0x78 保 f4/param 一致；**3 处写、非单变量**；高。与 D1 同判据；D1 无信号不投。

## 2. 一张表（候选 → file/PA → 原→新 → 预期 → 判据 → 回滚；按推荐度）

| 顺 | 候选 | file / PA | 原→新（LE hex） | 预期 | 判据（先决 → 成功） | 回滚 |
|---|---|---|---|---|---|---|
| 1 | **A2** | `0x380898` / `0x4_1CDB6898` | `e0eb68b9`→`40008052` (`ldr w0,[sp,#0x28e8]`→`mov w0,#2`) | 0x37F4E0 这次调用的 mode=2（4 条 out 的 mode 入参都变） | 先决 `D+0x36f=1`、count≥2、list 有 30 邻桶/好桶；→ S70 变近 30 rep、S30≤20、S4C≥1；否则不投 | 写回 `e0eb68b9`+ic；或电源周期 |
| 2 | **u32 门** | `0x38070c` / `0x4_1CDB670C` | `1f040071`→`1f080071` (`cmp #1`→`cmp #2`) | 接受 u32=2（权 1）；只 code1 | 先决 SAME_GEN、好格被 u32 门挡；→ accept↑ 且好格进 S70/S30≤20/S4C≥1；只增远格/code1 即否 | 写回 `1f040071`+ic；电源周期 |
| 3 | **w11 gate** | `0x37aba8` / `0x4_1CDB0BA8` | `01e1ff34`→`08ffff17` (`cbz w1,0x37a7c8`→`b 0x37a7c8`) | `w11==1∧R≠0` 不再 invalid（w3≠0）；valid 上限 ×2.94 | 先决 stage-B `w11==1∧R≠0` 计数大 / P 单相 invalid；→ block1 valid↑且 u32≤1/accept/main 改善；只增 u32=2/3 或远格→否 | 写回 `01e1ff34`+ic；电源周期 |
| 4 | **N1** | `0x37facc` / `0x4_1CDB5ACC` | `f80302aa`→`f8031faa` (`mov x24,x2`→`mov x24,xzr`) | 关 trim，不按 S+A8/AC 裁桶 | 先决 live S+A8/AC 高、30 邻桶被裁；→ list 保留 pre-trim 且 0x37F420 选到近桶、S30≤20 | 写回 `f80302aa`+ic；电源周期 |
| 5 | **N2** | `0x37edd8` / `0x4_1CDB4DD8` | `48030054`→`1a000014` (`b.hi 0x37ee40`→`b 0x37ee40`) | 0x37EDD0 恒 1（≤16 的 close-pair 门失效） | 先决 list 有「run 和≥32 但 rep 桶和≤16 无 pair」被丢段；→ list/accept 增且 S70 改善；ns5 无对象 | 写回 `48030054`+ic；电源周期 |
| 6 | **N3** | `0x37fb38` / `0x4_1CDB5B38` | `1600961a`→`1f2003d5` (`csel w22,w0,w22,eq`→`nop`) | w22 32→16（arg3=0；否则也去 ×2） | 先决 live 桶和有 16–31 run 且 arg3=0（A4<10）；→ list 出现这些 run、accept/S70 改善；否则不投 | 写回 `1600961a`+ic；电源周期 |
| 7 | **D1**（诊断） | `0x4e0a04` / `0x4_1CF16A04` | `f43f40b9`→`d4058052` (`ldr w20,[sp,#0x3c]`→`mov w20,#0x2e`) | 请求 eSM46 份额→~100%；全局 | 先决 0 改已排除 pick；→ eSM46 份额 >80–100%、新 fill 出现、P block valid/good↑、main 不塌、S4C≥1；左半/1 s 报错/主率崩→立即停 | 写回 `f43f40b9`+ic；电源周期 |
| 8 | **D0′**（最后） | `0x956820` / `0x4_1D38C820`；`0x956850` / `0x4_1D38C850`；数据 `0x4_11F2BDC4` | 两处 `fe0f1ff8`→`c0035fd6` (`str x30,[sp,#-0x10]!`→`ret`)；+ 写 u32=46 | 冻结 snapshot 0x168B，eSM46 持久 | 先决 D1 无新 fill；先 dump snapshot/cam+0x17C8..0x17F7 48B；→ 与 D1 同；多写/高风险 | 写回两处 `fe0f1ff8`+ic，恢复 `0x4_11F2BDC4` 原值与 snapshot 0x168B；或电源周期 |

> 回滚统一：单地址 4B 写回原字节 + `ic`（写前存原 4B；写后回读）；异常立即回写/电源周期。**一次 boot 只一个变量**；A2 与 u32 门不得同 boot；D0′ 不得与 D1 同 boot 叠。

## 3. 边界 / 未做

- Unicorn 只做**指令/分支级**（用原/补丁字节对照）；未做整函数仿真（依赖 P/R/S 大对象），未跑 QEMU/stage/上机、未连相机。w11/N2 的结论来自真实代码段的控制流 + 寄存器/内存桩。
- `w11` 的 R 语义、`w3=0` 占比、`w11==1∧R≠0` 39,073 格的质量（K7）仍是 ○；**「valid 上限 ×2.94」是算术上限，不是收益承诺**。
- `u32` 门读数：报告写 `block+0x628`，capstone 实见 `ldr w0,[x0,#0x8a8]`、x0=`[sp+0xa8]`+4·idx、`[sp+0xa8]=x25+0x6000`；若 block=x25+0x6280 则同物（此等价未独立证）。**数值门地址/编码本身（0x38070c）不受影响。**
- 本文件之外未写任何文件；未连相机、未写 NAND/EEPROM/DRAM。
