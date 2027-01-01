# round11 · 离线：sfwerr 金丝雀 → fatal（0x37C→OSD117）

> 2026-12-21 01:41–01:54｜子代理 `sfwerr-canary-fatal`｜**只读离线**（未连相机、未跑 QEMU/Unicorn、未写其它文件）｜只写本文件。
> 口径：**◆** 直读/逐指令/复算 ｜ **◇** 强推断 ｜ **○** 未证 ｜ **✗** 已否。
> `file`=app 镜像偏移（`work/compress_pr_app.bin` V2.7，36,160,000 B）；VA=`file+0x1_1CA36000`；PA=`file+0x4_1CA36000`。
> 读法沿用：**PA = VA + 0x3_00000000**；本文给 **PA** 的读单。

---

## 0. 一页纸（结论先写）

**◆ 0x8CFA30 是什么**：`sfwerr(w0=fileNo, w1=line, w2=status)` —— app 的通用**错误 trace 记录器**，不是 fatal 闸门。

- 入口闸：`w2==0` → 直接 ret；**`w2 == -401`（0xFFFFFE6F）→ 直接 ret**（不记账）。
- 记两条 32-bit code：`A = 0x04000000 | (fileNo&0xff)<<16 | (line&0xffff)`；`B = 0x04000000 | (status&0xffffff)`。各调一次 `0x11D12D920`（= `b 0x7C6C30` 的时间戳错误码环写者）→ **两对 4-word** `[t1, A, t2, B]` 进「错误码环」；随后 `printf` 到串 `0x20B36A8 = "-sfwerr fileNo=%d line=%d status=%d\r\n"`（`w1=fileNo,w2=line,w3=status`）。
- **239 个 BL caller，全部在 `sfw_*` 层（不是 CE/IEFW）**：`sfw_seq_jpegrec.c` 76、`sfw_seq_hrs.c` 42、`sfw_mmap_smu.c` 34、`sfw_stop_motion_V11.c` 31、`sfw_storage_impl.c` 24、`sfw_seq_livecomp.c` 23、`sfw_videodev_impl.c` 6、`sfw_seq_cmn.c` 3（◇：按邻近 `.c` 字面量归类；fileNo 1/4/39 等与文件名非 1:1）。**无一个在 0x37C 链块内**。
- **✗ 旧线索的「CE/IEFW 错误记录器」定性不成立**：CE_ImgPipe/IEFW 区（0x9C…–0xC6…）对 `0x8CFA30` **0 caller**；CE 的 0x104 也不进 sfwerr。它是 **sfw 序列层通用错误 trace**，不是 CE/IEFW NG 记录器。

**◆ 两个环不是同一个，别混**（这是本轮最大的口径纠正）：

| 环 | 写者 | 基址（PA，boot init 推出的） | 容量/索引 | 记录 | caller |
|---|---|---|---|---|---|
| **错误码环（sfwerr 的）** | `0x7C6C30`（`0x11D12D920` 尾跳） | **`0x4_10F8C5C00`**（指针槽 `0x4_15D61700`） | 0x100 u32=128 对；idx u16 @ **`0x4_10F825C0E`** | 2 对/次：`[t1,A,t2,B]` | 18（含 `0x8CFA30` 的 2 次） |
| **4-word 事件环** | **`0x6F7930`**（`0x11D12D930`） | **`0x4_10F896400`**（指针槽 `0x4_15D616F8`） | 0x1000 words=1024 条；idx u16 @ **`0x4_10F8180A2`** | 4 words/条 | 114（`eis.c` 110 + `sys_service2.c` 4，◇） |

**0x8CFA30 不调用 0x6F7930，0x6F7930 也不是 sfwerr**；`-sfwerr` 一次写 **4 words**（两个 2-word 对）——「4-word」是这么来的。4-word 事件环是另一条「事件/状态 trace」通道（`w0` 常为 `state<<24`，`w1` 像事件码，如 `0x3a000001`、`0x18012`、`0x101`，`w3` 为时间戳）。

**◆ CE 0x104 = FORCE_STOPPED，不是状态位，也不是「几何 NG」**：`0x9CE2C8`（`CE_ImgPipe_Address_Update`，fn `0x9CDC30`）与 `0x9CF75C`（`CE_ImgPipe_QuickStart`，fn `0x9CF420`）都是 **0x104 recovery 分支里的 `cmp #0x104`**（cmd 0x0D/0x13 返回 0x104 → 重试 cmd 0x1C）。真正把 0x104 写成函数返回立即数的只有 **`0x9CE320`（w21）与 `0x9CC300`（w26）**；其余 11 处是 `cmp/csel` 的传递/重试。**无持久状态位**可事后读。

**◆/✗ 静态邻接：0 条**。239 个 sfwerr caller 与 114 个 ring caller 的**函数块**与 0x37C 链节点（`0x2597E0..0x25A0EC`、`0x177034..0x17788C`、`0x1975A8..0x197C80`、`0x2A1D34..0x2A1E80`、`0x4DF98C..0x4DFC84`、`0x83EB94..0x83ED60`、`0x97B050..0x97B0F4`、CE 各 fn）**无重叠**；fatal 链节点函数 caller 集 ∩ sfwerr/ring caller 集 = **∅**；镜像里没有 `0x8CFA30 / 0x6F7930 / 0x11D12D920` 的函数指针引用。**「谁调 sfwerr 后跟 fatal」静态答：没有。**

**◇ 结论：金丝雀路不能「定位检测点」，只能当一次廉价观测闸**——
- fatal 后立刻读两环。**若错误码环在 REC→fatal 之间新出一条**：`(fileNo,line,status)` 直接说明哪条 sfw 序列调用报了错（先查 `sfw_seq_jpegrec.c`，REC 主线）；这可能是 fatal 的**上游触发事件**，但到 0x37C 仍是 ○。
- **若环无新记录**：说明 fatal 没走 sfw 错误记录这条；不排除 CE/IEFW 事件路（更符合旧 774d 的「CE NG→事件→severity」模型）。
- 0x104 只在**断点**上可见（`0x9CE2C8` / `0x9CE320` / `0x9CC300`）；事后 0 写只剩 IEFW 的「非零 CE 返回计数器」（`0xC47AA0`，指针槽 `0x4_10FAB2908`）可看是否增长。
- **最可能**：错误码环在 fatal 当刻**没有**新条目（或只有 REC 起始的常规 sfw 日志）；金丝雀最有价值的产物是**排除 sfw 层**，而不是指出检测点。检测点仍按 FD3 的 H1：`0x4DFAA0` byte7→VdOut 上界→下游 CE/IEFW geometry 不一致（◇4/10）。

---

## 1. 0x8CFA30 逐指令（◆）

```
8cfa30: cmn w2,#0x191 ; b.eq ret      ; w2==-401 → 不记
8cfa38: cbz w2, ret                    ; w2==0 → 不记
8cfa44: w19=w2(status); w21=w1(line); w20=w0(fileNo)
8cfa50: w1=(w0&0xff)<<16
8cfa58: w0=(w1&0xffff)|0x4000000      ; A = 0x04000000|fileNo<<16|line
8cfa60: bl 0x11D12D920                 ; 记 A（带时间戳的一对）
8cfa64: w0=(w19&0xffffff)|0x4000000     ; B = 0x04000000|status
8cfa6c: bl 0x11D12D920                 ; 记 B
8cfa70: w3=w19; w2=w21; w1=w20; x0=[0x11D305A98]=0x11EAE96A8(fmt file 0x20B36A8)
8cfa8c: b 0x11D130240                  ; 变参 log：-sfwerr fileNo=%d line=%d status=%d
```
- **参数**：w0=fileNo（只用 8 bit）、w1=line（16 bit）、w2=status（24 bit 有符号）。**不是 code 在前**；「code」就是 status=w2。常例：`w0=0x1d(29), w1=0x1b8(440), w2=-4`；`w0=0x22(34), w1=0x71d, w2=-6`；也有 `w2` 由上一调用返回（`mov w2,w0`）。
- **status 常见值**（按 caller 分组）：`-4`（最常见）/`-6`/`-9`/`-1`/`-3`/`-301`/`-302`/`-401`/`-402`/`-405`/`-102`/`-11`/`1`/`90`。`-401` 被入口闸吞掉（有些 caller 把 -401 当「取消」传来，属噪声）。
- **return**：无（`void`）。`0x8CFA30` 的返回值不被消费（`0x8CFA30` 无调用者用 w0）。
- **239 caller 来源（◇）**：`sfw_seq_jpegrec.c` 76、`sfw_seq_hrs.c` 42、`sfw_mmap_smu.c` 34、`sfw_stop_motion_V11.c` 31、`sfw_storage_impl.c` 24、`sfw_seq_livecomp.c` 23、`sfw_videodev_impl.c` 6、`sfw_seq_cmn.c` 3。**无 CE / IEFW / fatal 链节点**。fileNo 分布：1/33/38/10/4/26/37/39/34/29（同一 .c 会占多个 fileNo，**fileNo 不能直接当文件名索引**）。
- 其它对照：`0x11D12D920` 全镜像 18 caller（除 sfwerr 2 次外，还有 `0x102c7c,0x102cc4,0x4ff40c..0x4ff4fc,0x672524,0x6848b4,0x6ac670,0x6ac740,0x82e144,0x833f10`），所以它不是 sfwerr 专属。
- `-sfwerr` 的**日志输出**走 `0x11D130240`（变参 logger 外壳）→ 真正的打印函数；只写 log，不做判定（`0x8CFA30` 尾 b）。

## 2. 时间戳错误码环（错误码环 A）怎么读（◆）

**写者 `0x7C6C30`**（`0x11D12D920` 的尾跳目标；file 0x7C6C30；`0x11D12D920` 是 `b` thunk）：
- 时间字：`bl 0x11CF311C0` 取 6 字节时间结构（RTC getter），取其中 4 字节做 **BCD**：`t = bcd(b36)<<24 | bcd(b37)<<16 | bcd(b38)<<8 | bcd(b39)`（`bcd(x)=(x/10)<<4 | x%10`）。→ 这不是 unix 时间，是 **packed BCD 时间**（不可直接当秒数比大小；读时要解码）。
- `idx = u16 @ [0x10F810000 + 0x15C0E]` (**0x4_10F825C0E**)；`base = *(u64*)0x115D61700`（**应 = 0x4_10F8C5C00**，见下）
- `base[idx] = t`；idx=(idx+1)%0x100；`base[idx] = payload`；idx=(idx+1)%0x100；再写回 idx。
- 容量 0x100 u32 = **0x400 B**；boot init（file `0x5125D0` 函数，在 `0x51317C/0x513484` 被 startup 调用）**0x5126A8..0x5126B8** 写 `*0x115D61700 = 0x10F8C5C00`，**0x5126BC..** 写 `*0x115D616F0 = 0x10F8C6000`（=base+0x400，印证容量）。→ **不依赖解指针也能直接读 `0x4_10F8C5C00`**；但首次仍建议先读 `0x4_15D61700` 的 u64 复核（应 0x4_10F8C5C00）。
- 尾段另有回调槽：`0x7C6D38` 读 `[0x11D1FCDA0]=0x116D31B98`，`[+8]` 为函数指针，非空则以 (时间字,code) 回调（`blr x2`）；**未解**（可能只是把错误码转送别处），全部只读。
- **解码一次 sfwerr**：若 `idx` 是下一次写位置，则最近 4 个 slot（模 0x100）= `[t1, A, t2, B]`，起点 `s=(idx-4)&0xff`：
  - `A=base[s+1]`：`A>>24` 应为 `0x04`；`fileNo=(A>>16)&0xff`；`line=A&0xffff`；
  - `B=base[s+3]`：`st=(B&0xffffff)`；若 `st&0x800000` 则 `st-=0x1000000`（=有符号 status）；
  - `t1=base[s]`, `t2=base[s+2]` 是 BCD 时间；可看两条时间差是否 0。
  读数不对（top byte 不是 4 或 idx 不是 2 的倍数）→ 环被别的写者踩/还没启用（为 0）。
- **读之前/之后各 dump 一次整环 + idx**，做 diff 才能说“新记录”。`idx` 是权威：直接看它变了多少。

## 3. 4-word 事件环 B（0x6F7930，不是 sfwerr）〔◆〕

- 写者 `0x6F7930`（VA `0x11D12D930`）：`w0..w3` 4 words 连续写入，`idx` 在 **0x4_10F8180A2**（u16，字单位，0..0xFFC，步进 4）；`base = *(u64*)0x115D616F8`（**应 = 0x4_10F896400**，boot init 0x512670 写；end 0x115D61708=0x10F89A400，0x4000 B 吻合）。
- **114 caller**：110 邻近 `eis.c`（0x57c…–0x963…）、4 `sys_service2.c`（0x963e74/0x963f34/0x961da8/0x95f564，相邻 0x9CE2C8 约 0x6a394，不是同函数）；**0 个 fatal 链节点**。
- 记录内容像**事件 trace**：例 `0x57c188` 写 `{w0=state<<24, w1=0x3a000001, w2=[x21+0x240], w3=BCD时间}`；`0x59ad20` 写 `{0x101, ldp[state], ldp[state], …}`；`0x963f34` 写 `{state<<24, 0x00018012, …, BCD时间}`。**不是错误码，也不带 file/line**。可当“fatal 前最后发生了什么事件”的第二层金丝雀，但先验低。
- 读法：`idx` 是下一写位置；最后一条 = `base[((idx-4)&0xfff)..+3]`；dump 全 0x4000 B 做 diff 即可。

## 4. CE 0x104 NG（0x9CE2C8 / 0x9CF75C）〔◆ 代码，语义见 772b/774c〕

- **0x104 = FORCE_STOPPED**（`0xCF3928` 名表 / `0xC6C548–0xC6C5B8` IEFW 码名表：`0x101 NG_USECASE_ERROR, 0x102 USECASE_LINK, 0x104 FORCE_STOPPED`）。**不是“SET_ADDRESS NG 的错码含义”**，是「被 force stop」。
- `0x9CE2C8`（**CE_ImgPipe_Address_Update**，fn `0x9CDC30` 内）：`0x9CE15C bl 0x0D` → `0x9CE168 cmp #0x104` → 是则 `0x9CE294 bl 0x1C`（重试，w1=0x1c）→ `0x9CE2A0 w21=w0` → **0x9CE2C8 `cmp w21,#0x104`**：等于 → `0x9CE2D0…` 记 “has Force Stopped” → **`0x9CE320 w21=0x104`** 作函数返回；不等 → `0x9CE1CC w21=4`。
- `0x9CF75C`（**CE_ImgPipe_QuickStart**，fn `0x9CF420` 内）：`0x9CF750 bl 0x13` → **0x9CF75C `cmp w0,#0x104`** → `b.eq 0x9CF7FC` → `mov w1,#0x1c; bl 0x9CF804`（重试）→ `0x9CF830 cmp w22,#0x104`。同构。
- **谁写 0x104**：CE_ImgPipe 区仅 **`0x9CC300`（IQ_Update，w26）** 与 **`0x9CE320`（Address_Update，w21）** 两条 `mov w#, #0x104`；其余 11 处 `cmp #0x104` 是 recovery 的 `cmp/csel`；0x104 还能从 cmd 子模的返回一路 w0 传上来（`0x9C5DB0` 派发器）。**没有任何持久状态位在记 0x104**（0x9CE320 后直接走 epilogue 返回）→ 事后读不到，只能下断点。
- **它到 fatal 没有静态边**：IEFW 收码者在 `0xC47A64`（`bl 0x9CDC30` 的 CE_ImgPipe_Address_Update）→ 把 w19 按名表打印（0xC47B28 `cmp #0x104`→选 `FORCE_STOPPED` 串）→ 然后只是打印/走后续状态机；`0xC00000–0xC70000` 对 `0x158A30/0x2A1E40/0x1774E0/0x177700/0x197940` **0 调用**（复扫，◆）。→ **0x104 不能当 fatal 检测点**，且它本身有 recovery、正常 stop 流也会 0x104。
- **唯一可量化残留**：`0xC47AA0..0xC47AB4` 对「任意非零 CE 返回」自增一个 u16 计数器：`p = *(u64*)0x10FAB2908`（指针槽 `0x4_10FAB2908`），`u16 @ p += 1`。读 `p` 再读 `u16 @ p`，REC 前/后比大小 → 可判“REC 后有没有 CE 非 0 返回”。（◇ 该计数器具体分桶含义未解）
- 断点（非写）：`0x9CE2C8` 命中且 w21=0x104；`0x9CE320`；`0x9CC300`；`0x9C5DB0` 入口 w1=cmd、返回 w0；`0x9CDC30` 返回 w0。

## 5. 静态邻接复核（为什么接不上）〔◆〕

- 239 sfwerr callers: 0x8D37D0–0x906638，全部 sfw 层。114 ring B callers: 0x57C188–0x963F34，eis/sys_service2。
- 24 个 fatal 链节点所在函数块（用相邻 ret 粗界）：`0x2597E0..0x25A0EC`（42 表 slot11 / 0x37C）、`0x177034..0x17788C`（severity/0x1774E0/0x177570）、`0x1975A8..0x197C80`（0x197940/0x197968）、`0x2A1D34..0x2A1E80`（0x2A1E40）、`0x4DF98C..0x4DFC84`（0x4DFAA0）、`0x83EB94..0x83ED60`（0x83ECB0）、`0x97B050..0x97B0F4`（0x97B060）、CE（0x9CDD8C..0x9CF4DC 等）—— **与上述 callers 0 重叠**。
- fatal 链函数 caller 集（0x177700:3、0x2A1E40:648、0x158A30:452、0x197940:3、0x4DFAA0:5、0x83ECB0:22、0x97B060:1、0x9C5DB0:66、0x9CDC30:1、0x9CF420:4、0x9CB2F0:11、0x9CFA40:3、0x9CFFC0:10…）∩ {239 sfwerr callers} = **∅**，∩ {114 ring callers} = **∅**（复算）。
- 没有 u64 指针字面量指向 `0x11D305A30 / 0x11D12D930 / 0x11D12D920`（→ 无函数指针/表间接调用）。
- **补一条弱邻接（不是 0x37C）**：4 个 ring4 caller 地址（`0x5ae75c/0x5aeac0/0x5aeaf8/0x5f933c`）所在函数也 BL 系统码 setter `0x158A30`——`0x5B01AC` 的 w0 是变量 `[x19+4]`，`0x5F94AC` 的 w0=**0x3001**（不是 0x3033）；⇒ ring4 事件层与「系统码」层有耦合，但仍 **0 条边到 0x37C/0x3033**（扫 ±0x2000 全 BL，无 0x177700/0x1774E0/0x197940/0x2A1E40）。
- ⇒ **「sfwerr 后紧接 fatal」的静态邻接 = 0**。要从这里接上 0x37C 只能靠**运行时同拍抽样**：某一 sfw caller 在 fatal 前被调用并成功/失败，属于“事件先后”，非静态因果。
- 已知 0x37C 侧节点：`G3+0x4bda==0x37C → 0x259BE4 → 0x259C14 G3+0x4164=0x37C, G3+0x6254=2 → 0x177700(2) → 0x1774E0 → 0x2A1E40(0x3033) → 0x158A30 → 0x1_0FA3A1AA=0x3033`；或 `0x177570→0x197940→0x197968`。fatal 当刻这些**已在旧 FD3 读单里**，不重复展开。

## 6. 下次上机 0 写读单（先按 REC，再出现 fatal 当刻）

**时间轴**：`T0`=REC 前基线 → `T1`=按 REC 后 0.2 s → `T2`=fatal/OSD117 出现当刻（或 0.8–1 s）→ `T3`=fatal 后 2 s（可选）。**每次同读 6 个标量 + 2 个整环 dump**；全部只读。

| # | 读什么 | PA / 地址 | 宽 | 判读 |
|---|---|---|---|---|
| 1 | 错误码环 base 指针确认 | `0x4_15D61700` | u64 | 应 `=0x4_10F8C5C00`（boot init 0x5126A8 值）；不等则以读到的指针为准 |
| 2 | 错误码环 idx | `0x4_10F825C0E` | u16 | T0→T2 变了 = 有新 sfwerr；**每次 +4 为一条**。必须是 2 的倍数 |
| 3 | **错误码环整 dump** | `0x4_10F8C5C00` | 0x400 B（256×u32） | 起点 `s=(idx-4)&0xff` → `t1,A,t2,B`；A top byte 0x04；fileNo=(A>>16)&0xff，line=A&0xffff，status=signext24(B&0xffffff)。逐条 decode；出错就手工看 hex |
| 4 | 4-word 事件环 base 指针 | `0x4_15D616F8` | u64 | 应 `=0x4_10F896400`（init 0x512670）；end 槽 `0x4_15D61708` 应 `0x4_10F89A400` |
| 5 | 4-word 环 idx | `0x4_10F8180A2` | u16 | T0→T2 增量 = 新事件条数×4；最后一条 at `(idx-4)&0xfff` |
| 6 | **4-word 环 dump** | `0x4_10F896400` | 0x4000 B | 4×u32/条；看 T2 前最后几条（事件码/状态/时间） |
| 7 | IEFW 非零 CE 返回计数器 | 先读 `0x4_10FAB2908` u64 得 `p` → 读 `u16@p` | u16 | T0→T2 增长 = REC 后出现过 CE 非 0 返回（含 0x104/0x101/0x102…）；不增 ⇒ CE 没 NG 或没记录 |
| 8 | 系统码 / severity / 37C 旁证（旧单） | PA `0x4_0FA3A1AA` u16（VA `0x1_0FA3A1AA`）；PA `0x4_150D5BFD` u8；`G3+0x4bda` u16、`G3+0x4164` u16、`G3+0x6254` u16 | — | 0x3033/0x37C/severity=2 出现即 app 已判死；`G3+0x4bda` 0x37C 是初源候选 |
| 9 | （可选）PA `0x4_15D61710` → 期望 `0x4_10F8C1C00`；PA `0x4_15D61718` → 期望 `0x4_10F818200` | u64 | — | 另外两个 init 写过的 buffer 指针；未解，留作旁证 |

**如允许断点（仍是 0 写，只是运行期）**：`0x8CFA30` 入口（w0=fileNo,w1=line,w2=status，LR=caller 回址 → 直接看到谁报）、`0x7C6C30` 入口 w0、`0x6F7930` 入口 w0..w3、`0x9CE2C8`（w21==0x104）、`0x9CE320`、`0x9CC300`、`0x9CDC30` 返回 w0、`0x9C5DB0` 返回 w0。命中 `0x8CFA30` 后 **LR 就回答“谁调 sfwerr”**。

**判读表**：
- 环 A 有新的合法 `(fileNo,line,status)`（top byte 0x04）→ 记下，用 §1 的 fileNo/line 去对 `sfw_seq_*` 源码行号（本轮未建 fileNo→文件名表）；**新记录出现时刻 ≈ fatal 前** ⇒ 该 sfw 调用是 fatal 的上游；记下 status（-4/-6/…）。
- 环 A 无新记录、环 B 无新记录 → sfw 层未报错；fatal 起点在 sfw 之外（CE/IEFW/event 路），回到 FD3 的 H1/旧 0x37C 读单。
- 环 A 只有旧记录、rec 后无 → 同上（注意别把旧记录当“前一刻”）。
- 计数器增（#7）而环 A 无新 → CE/IEFW 非 0 返回存在但没进 sfwerr（证明「CE NG 不走 sfw 错误环」）。
- 任何环反解不出 top=0x04/idx 非偶数 → 环被别写者复用/未启用；别硬解读。

## 7. 结论（能定位吗？）

1. **金丝雀路接不到 0x37C 的静态链**：239 个 `-sfwerr` caller 全是 sfw 序列/存储/mmap 层；114 个 4-word 环 caller 是 eis/sys_service2；没有一个在 fatal 链块内或共 caller。**不能把 「sfwerr 记录 → fatal」写成静态因果。**
2. **能做的**：把环当「fatal 前最后 N 条」的黑匣子；0 写读一次 diff 即可。**若环 A 在 REC→fatal 间新增合法记录**，它给的是「哪个 sfw 调用在 fatal 前报了什么 status」，最可能是 `sfw_seq_jpegrec.c`（REC 主线，76 caller）的一行 → 这是**真线索**，不是检测点本身。
3. **0x104 不是金丝雀**：它是 FORCE_STOPPED 的返回码（有 0x1C 重试 recovery），无持久状态位；事后读不到，只能下 `0x9CE2C8/0x9CE320/0x9CC300` 断点；即便命中也不能证明与 fatal 有因果（正常 stop 也会 0x104）。唯一残留是 `0xC47AA0` 的 CE 非 0 返回计数器。
4. **本轮最大纠偏**：`0x8CFA30` 的 `-sfwerr` 痕是 **2-word 对有符号错误码环**（2 对=4 words），不是 `0x6F7930` 的 4-word 事件环；两环并存、基址/idx 都不同（见 §0 表）。**读单两份都要读**。
5. **最可能的预期**：fatal 当刻环 A **不会**新写（因为 fatal 链不经过 sfw）；本次上机的金丝雀最多给出“排除 sfw 层”和 CE 返回计数。检测点仍最可能按 FD3 的 H1（`0x4DFAA0` byte7→Vdout 上界→下游 CE/IEFW geometry NG）或旧「CE NG→事件→severity」模型（◇，未证）。**不要因为金丝雀无记录就宣布检测点不在 CE。**

---

### 复算锚（只读，全部可重现）
- 入口/参数：`0x8CFA30` `cmn w2,#0x191`→`b.eq`；`cbz w2`；`ubfiz w1,w0,#0x10,#8`；`and w0,w21,#0xffff`；`orr #0x4000000`；`bl 0x11D12D920` ×2；`adrp/ldr 0x11D305A98=0x11EAE96A8`→fmt `0x20B36A8`；尾 `b 0x11D130240`。
- 错误码环：`0x7C6C30`：`ldr x0,[0x11D1FCD98]`=`0x115D61700`→ `*`=`0x10F8C5C00`；`ldr x2,[0x11D1FCD90]`=`0x10F810000` → idx `+0x14000+0x1c0e`=`0x10F825C0E`；wrap 比较 `#0x100`。
- 4-word 环：`0x6F7930`：`ldr x4,[0x11D12D9B0]`=`0x10F810000` → idx `+0x8000+0xa2`=`0x10F8180A2`；`ldr x1,[0x11D12D9A8]`=`0x115D616F8`→`*`=`0x10F896400`；wrap `#0xfff`；step 4。
- init：`0x512660`（函数 `0x5125D0`，被 `0x51317C/0x513484` 调）：`0x5126A8` 写 `*0x115D61700=0x10F8C5C00`；`0x5126BC` 写 `*0x115D616F0=0x10F8C6000`；`0x512670` 写 `*0x115D616F8=0x10F896400`；`0x512694` 写 `*0x115D61710=0x10F8C1C00`；`0x5126D0` 写 `*0x115D61718=0x10F818200`。
- 0x104：`0x9CE2C8 cmp w21,#0x104`（同函数 0x9CE294 `mov w1,#0x1c; bl 0x9C5DB0`、0x9CE320 `mov w21,#0x104`）；`0x9CF75C cmp w0,#0x104`（0x9CF804 `mov w1,#0x1c`；0x9CF830/0x9CF99C 另 cmp）；`0x9CC300 mov w26,#0x104`；名表 0x104=FORCE_STOPPED。
- IEFW 计数器：`0xC47AA0..0xC47AB4` 经 `[0x11D6A25F0]=0x10FAB2908` 取指针再 `ldrh/strh +1`；`0xC47A64 bl 0x9CDC30` 收 CE 返回；0xC47B28 `cmp w19,#0x104`→名串。
- 负结果：`0x8CFA30` 239 BL callers ∈ 0x8D37D0..0x906638；`0x6F7930` 114 ∈ 0x57C188..0x963F34；与 fatal 链块/共享 caller 均 ∅；无 `0x11D305A30/0x11D12D930/0x11D12D920` u64 函数指针引用。

*自检：只写本文件；未连相机/未跑 QEMU/未改镜像；以上地址均从 `work/compress_pr_app.bin` 直接 capstone 反汇编/直读得出（脚本只在内存），并引用旧证（729d、759、772b、774c、774d、758b、FD3）。*
