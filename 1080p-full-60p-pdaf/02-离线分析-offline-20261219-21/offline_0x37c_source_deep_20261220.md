# round11 · offline：0x37C 初源深挖（错误码语义 / 变量 w1 / 注册-现算比较 / S9·S1M2E 对账）

> 2026-12-20 08:21–08:50｜子代理 `fatal-code-source-deep`｜**只读离线**：只读 `work/compress_pr_app.bin`（S5M2X V2.7，sha256 前 16 `75a4946f2b762f0b`）、`work/s9unpack/compress_pr.app.bin`（S9 V2.1，`d0f3c58b47ca58a9`）、`work/s1m2e_base/decrypted/S1M2E/_views/app.bin`（S1M2E V1.5，`f740fec0febba3ae`）与既有报告；capstone 5.0.7（全文件 skipdata 扫描 9,040,000 条指令 + 4 B 立即数/字节串扫描 + 人工逐段反汇编）；**未连相机、未跑 QEMU/Unicorn、未 stage/apply、未写 NAND/EEPROM/DRAM；只写本文件**。
> 口径：`file`=镜像偏移；S5 VA=`0x1_1CA36000`+file，S9 `0x1_1C336000`+file，S1M2E `0x1_1D3D6000`+file。级：**◆** 直读/复算｜**◇** 强推断｜**○** 未证｜**✗** 已否。
> 上游：`offline_fatal_root_cause_20261220`、`780a`、`782a/782b`、`792f`、`774b`、`750a`、`733e`；本轮`只做`前轮未做的 4 件事：S9/S1M2E 状态码对账、345 变量 w1 来源审计、全镜像「元组比较器」扫描、S9/S1M2E validate 同源检查。

---

## 0 一页纸（五问直答）

| # | 问 | 答（◆/◇/○） |
|---:|---|---|
| 1 | **0x37C 是什么错误码** | **不是有名字的 error code，而是 S5M2X 设备状态动作表（42 槽、key 0x371..0x39A）的 slot 11**。S5 的 42 槽中只有 slot 11（0x37C）→ `0x259BE4` 走 fatal；**S9 同一张表的同一 slot 11 的值是 0x3C2**（表基 0x3B7；severity 合成器 0x17B8B0 也 `mov w0,#0x3c2`）——同一状态、不同编号 ⇒ 状态码是**机型内枚举**，跨机型不可比。**S1M2E 无这张 42 槽表**（未找到），其 fatal 阶梯 0x17F6C0 由状态块（指针 `[0x17F740]=0x1_17C15E30`，全镜像 6425 处 qword 引用）的 `+0x614A` 字 `!=1` 直接触发（0x17F700）。**三机全镜像无 0x37C 的 string/enum/名字**；S9/S1M2E 各 10 处 `movz #0x37c` 无一写状态字（S9 全是日志实参/地址计算；S1M2E 9 处日志/地址 + 1 处 `csel` 数据码 0x8CC478；S5 中 4 处日志行号已解出为 `iefw_isp_common_stat_aeawb.c` 第 892 行、`isp_Front_vd_sync_worker_Main`）。 |
| 2 | **「变量 w1」从哪来** | 345 个变量 w1 已分类：**177 个内存读**（`ldrb`122 / `ldrh`50 / `ldr x`5）、**93 个 mov 传递**（其中 58 个 `mov w1,w0`）、20 ubfx+18 and（位域）、17 个只看到前序 `strh`（今轮追踪未定）。**只有 14 个显式读 `G3+0x4bda`**（=把当前状态码原样回灌，非初源）；**0 个读 `G3+0x4164`**；**0 个 w1 立即数=0x37C**；**0 个 w0 立即数=0x37C**（27 个变量 w0 也无一从状态字取）。**路径分布：CE/IEFW 区(0x9C0000–0xC6C000)、sensor/TG(0x97–0x99)、T0/行(0x83–0x84)、plan(0x4E)、SDM(0x8A–0x8B) 各 0 个站点**；101/345 挤在 0x1B2xxx–0x1B4Bxx（读 x22 配置字节的通用状态机）。**唯一新候选**：`0x25D5DC`（fn `0x25D540`）把 `0x29D6F0(*0x1_0FA03EE0 表)` 取回的 u16（可 >0xFF）同时写 `G3+0x4bda` 并作为 w1 调 `0x2A1E40`——表在共享 DRAM，离线读不到（○）。 |
| 3 | **registered tuple vs computed tuple** | **找到 2 个真正的「整结构逐字段比较器」，但都未接 0x37C**：① `0x8A8D20`（比 0x1D8 B、0xA0 步长，含 SDM 的 0x14/0x1A/0x24/0x26/0x3E/0x40/… 字段；返回 0/1 供是否 re-apply）←唯一 caller `0x89A5F0` ←唯一 caller `0x8C23EC`；② `0xCDF030`（逐字段比 0x158 步长 SDM 形状记录 + 全局参照 `[0xce01f8]`，非 0 存 `+0x4a0` 并打日志）←4 callers `0xD93F7C/0xDAB6FC/0xDCF5B4/0xDDEDAc`。两者所在 ±0x2000 **无 `0x2A1E40`/`0x177700`/`0x197940` BL**。⇒ 「存一份几何、后来比较」的代码存在；**但没有把它判 NG 的出口接到 0x37C 的静态边**（○ 只能运行期验）。 |
| 4 | **S9 / S1M2E cross-check** | **S9 有完全同形的 42 槽状态表**（同一组 default `-0xa` 槽 4/7/10/12/16/31、同样 14/15=0；slot 11 是 fatal case）⇒「S9 能行」**不是因为它缺 fatal 状态机**，只因为它的原生单一身份令 registered==computed、没有偏离可送进 0x3C2。**S9/S1M2E 没有 S5 的 validate 代码同源证据**：S5 `0x83ECB0` 的专属错误常量 `0x3ED78`/`0x2F21A` 在 S9/S1M2E 全镜像 mov 扫描 **0 命中**，其 4 段特征字节在 S9/S1M2E 也 0 命中；但两机是重编译的，**byte 同源负结果不足以断言「S9 无 validate」**（○）。 |
| 5 | **能否找到检测点 / 怎么绕** | **不能（○，边界）**：本轮没有新增「eSM42 的 SDM≠18 比较→0x37C」静态边；0x37C 仍只有第 1 轮的 2 条写者（`0x259C14`、`0x197968`）。**新的可运行期验的候选**：`0xCDF030`/`0x8A8D20` 的返回值（是否在 fatal 当刻=NG）、`0x25D5DC` 的 w1、`0x25DFA0`/`0x25D020` 的 `0x1_0FA03EE0[state*16+2]` 表 flag。**数据面绕法无新对象**；唯一已知治标仍是 `0x1774EC` 的 4 B（A7，`89020054→14000014`），本轮没找到比它更好的落点。 |

**一句话**：**0x37C 不是「错误码」，是 S5 自己的 42 槽设备状态枚举 slot 11（S9 同槽=0x3C2）；「变量 w1」在 345 站里没有一处把 0x37C 送进 `0x2A1E40`，也无一站在 sensor/TG/CE/SDM 路径上；新找到两个真正的整结构比较器，但它们只服务于 re-apply/日志、没有连到 fatal 链。初源仍 ○，本轮只把边界收窄。**

---

## 1 0x37C 的语义：state-code 枚举 slot 11（不是 error-code 名）

### 1.1 S5 ↔ S9 42 槽状态表逐槽对账（◆）

| | S5M2X V2.7 | S9 V2.1 |
|---|---|---|
| dispatcher | `0x259770`：`ldrh G3+0x4bda` → `sub w0,w0,#0x371; cmp #0x29` → `ldrh [table+idx*2]` → `br` | file `0x25DF50`：`sub w0,w0,#0x3b7; cmp #0x29`（file `0x25DF64/68`）→ 同形 |
| table | file `0x14E6218`，42×s16，基 0x371 | file `0x15047E8`（由 `[0x25E6E8]=0x1_1D83A7E8` 得），42×s16，基 0x3B7 |
| **slot 11（fatal）** | **0x37C** → off 0x10B → `0x259BE4` → `mov w2,#0x37c`（0x259C14）→ `G3+0x4164=0x37C`; `G3+0x6254=2`; `0x177700(2)` | **0x3C2** → off 0x105 → `0x25E3AC` → `mov w2,#0x3c2`（0x25E3DC）→ `G3+0x41AA=0x3C2`; `G3+0x61DA=2`; `0x17BA40(2)` |
| severity 合成器（同义） | `0x177570`：`0x1775AC mov w0,#0x37c` → `b 0x197940` | `0x17B8B0`：`0x17B8EC mov w0,#0x3c2` → `b 0x1995C0` |
| default `-0xa` 槽 | 4/7/10/12/16/31；zeros 14/15 | **完全同** 4/7/10/12/16/31；zeros 14/15 |
| 邻键 | 0x37B(idx10)/0x37D(idx12)=default 无动作；0x37E(idx13)=0x2597D0（短动作，`bl 0x2595D0`） | — |

⇒ **0x37C 只是「第 11 个状态动作槽」的 S5 编号**；`0x37B/0x37D/0x37E` 也只是邻槽（两个空动作、一个短动作），**不是带名字的 error enum**。
⇒ 任何「在 S9/S1M2E 里找 0x37C 的对应定义/名字」都问错了对象：**S9 对应值是 0x3C2**；S9/S1M2E 的 0x37C 只出现在**日志行号**与普通数据字面量里。

### 1.2 「名字」面的负结果（◆）

- S5/S9/S1M2E 全 strings 无 0x37C/state-code 名称表（`37c` 大小写全扫只命中 HDMI/CE 的无关串）；app 也无「code→name」表。
- S5 全部 12 个 `movz #0x37c`（capstone 立即数扫；780a 的 11 个 + 64 位 `0x10C60B0`）：仅 `0x1775AC`、`0x259C14` 写状态；其余 10 个 = 4 处日志行号（`0x314A98/0x435BA0/0x6F03D0/0x894970`）、4 处 `iefw` 日志行号（`0xCDDDEC/0xCDEAFC/0xDE0424/0xDE0768`）、1 处 jump-table 返回值（`0x54FADC`）、1 处 64 位地址计算（`0x10C60B0`）。**已解出 0x37C 作为行号的两处格式串**：`0xCDDDEC` → `bm_frame[%d][%d].bm_info.pix_num_in_block_h = %d` + 源文件 `.../iefw/isp/src/iefw_isp_common_stat_aeawb.c`（行 0x37C=892）；`0xDE0768` → `isp_Front_vd_sync_worker_Main`。**⇒ 0x37C 的「名」= 巧合的行号**，不是错误码名。
- S9 全部 10 个 `movz #0x37c`（`0x93E540/0xC53AFC/0xC5406C/0xCFBED0/0xCFCBF0/0xD884E0/0xD88684/0x10C1F80/0x10E0A20/0x10F5B40`）逐点看：日志实参（w2/w3）、`blr` 前 w1=0x37c 的公共调用、或 `mov x2,#0x37c; movk #0x1729` 的地址计算——**0 个 `strh` 写状态**。S1M2E 10 个里 9 个同形（日志/地址：`0x9D7A00/0xD3E76C/0xD3ECFC/0xE037F0/0xE04510/0x115C124/0x11E25D0/0x1205090/0x121A1B0`），**1 个例外 `0x8CC478`：`csel w0,w1,w0,ne` 在 `{0x6b,0x37c,0x269}` 中按两个 bool 选一个数据码**（fn `0x8CB720`；callers `0x8CC978/0x8CCB40/0x8CCC78`）——是数据码，不是状态写，也无名字。
- S1M2E：fatal 阶梯 `0x17F6C0` 存在（`mov w0,#0x3033; bl 0x162CB0; mov w0,#0x53; …0xA5`），callers 仅 `0x17F71C`/`0x17FC14`。**`0x17F700`：`ldrh w19,[ptr+0x614A]`（ptr=`[0x17F740]=0x1_17C15E30`）→ `cmp #1` → 非 1 就 `bl 0x17F6C0`**。按 `sub …#imm + cmp #0x29` 全扫 S1M2E 只有 `0x6869A4` 的假命中（0x1C4，cmp #4）⇒ **未找到 42 槽状态表**（○ 不排除别的实现）；S1M2E 的 fatal 入口是**状态字比较**，不是 42 槽枚举。

---

## 2 「变量 w1 / w0」来源审计（345 + 27 站）

- 站点总数 661（`0x2A1E40`，file 偏移）；w0：立即数 634 + 变量 27；w1：立即数 316（0x0×254、1..0x7F×62）+ **变量 345**。**全表无 w0==0x37C、无 w1==0x37C**（立即数）。
- 345 变量 w1 的来源形状（上一轮 tracker 的 `w1_sources` 重分类）：`ldrb w1`122、`ldrh w1`50、`ldr x1`5、`mov w1`93（其中 `mov w1,w0` 58）、`ubfx`20、`and`18、`strh w1`17（前一条是 store ⇒ 追踪未定）、`strb`4、`cset`2、`ubfiz`2、`csel`2、`str`2、`add`1、`eor`1、`adrp`1。
- **可判定的「值就是状态」类**：14 站 `ldrh w1,[x,#0xbda]`（`0x1627D0,0x17EFD8,0x180400,0x180460,0x197A18,0x1A680C,0x1A6E4C,0x1EA5C8,0x22CA1C,0x230284,0x23D1F8,0x24DCC8,0x26A4C8,0x29A4A0`）——**都是「先写了 G3+0x4bda、再把同一值当 w1 传给 0x2A1E40」的回灌站**（例如 0x1A680C 前一条 `strh w0,[x19,#0xbda]` 来自 `ldrb [x0,#0xa44]`；`0x197A18` 是 0x197940 自己）。**0 站读 `G3+0x4164`**（唯一 0x254 读点是 `0x17750C` fatal 阶梯读 error-type，不是状态）。
- **路径相关性**：把 345 站按镜像区段归类——**CE/IEFW（0x9C0000–0xC6C000）0、sensor/TG（0x97–0x99）0、T0/行（0x83–0x84）0、plan（0x4E）0、SDM（0x8A–0x8B）0**；最大簇 0x1B0000 bucket=110（其中 0x1B2xxx–0x1B4Bxx=101，读 x22 内一长串配置字节 u8 的通用状态机）、0x19=40、0x1C=36、0x26=25… ⇒ **没有一条在 60p sensor/TG/读出/编码器路径上**，也**没有 eSM42 专属 w1**。
- 27 个变量 w0：逐点看均为事件/错误码（0x70xx、0x115C..0x115F、0x4096..，或入参/内存读出），**无一点从 `G3+0x4164` 取**。故「w0 是 0x37C」不成立（○ 仍可能存在间接调用/未解表）。
- **唯一新来源候选（○）**：`0x25D540`（记录/采集状态机）在 `0x25D6AC` 支：`bl 0x29D6F0(table=*0x1_0FA03EE0)` → 返回一个 u16 code（按表内 `u8[+2]∈{2,3,4}` 选第一个）→ `strh w0,[G3+0x4bda]`（0x25D6C4）→ 设 w1=该 code → 以 w0=0x115C..0x115F 调 `0x2A1E40`。另一支 `0x5E0700()` 返回 `u8 G3+0x678D` 并 `and w1,#0xff`（≤0xFF，不可能是 0x37C）。**若 `0x1_0FA03EE0` 表（16 B/项，`{u16 code, u8 flag,…}`，与 0x25DFA0/0x25D020 的 state×16 索引同一张）里 `flag∈{2,3,4}` 的某项 code=0x37C，就会经这条把 0x37C 初写进 `G3+0x4bda`**。表在共享 DRAM、离线无内容（○）；其写者/初始化者本轮没找到（app 内 4 个 qword 引用全是读者）。
  - 旁证：`0x25DFA0` 用 `state=G3+0x4bda`×16 去读同一表 `ldrb [table+idx*16+2]` 判是否 ==4；`0x25D020` 同形。⇒ 该表**按状态码索引、每槽 16 B、+2 是 flag**，正是一张「状态码→等级」表（不是名字表）。**它完全可以没有 0x37C 项（若状态码不止 42 槽）**，本轮无法证。

---

## 3 全镜像「几何元组比较」扫描：找到比较器，但没接到 0x37C

**扫描方法**：对 app 全 9.04 M 条指令（skipdata 线性扫）找 `cmp wR,wR` 且前 12 条内两操作数各来自 `ldrh/ldr` → 2697 个「load-load-cmp」；限 SDM 几何偏移集（0x14/0x1A/0x24/0x26/0x3E/0x40/0x44/0x46/0x4A/0x4C/0x4E/0x50/0x52/0x5E/0x7C/0x8A/0x8C/0x8E/0x2A/0x34/0x36/0x42）后 **202** 个，人工看两处最像整结构比较器：

| 比较器 | 规模/内容 | 调用链 | 返回去向 | 到 0x37C？ |
|---|---|---|---|---|
| **`0x8A8D20`** | 逐字段比 **0x1D8 B**、0xA0 步长（含 SDM 的 0x14 Hwin、0x1A、0x24/0x26 h/v、0x3E/0x40 Hact/Vact、0x50…0x7C、0x8A/0x8C），`b.ne 0x8A8F84` 即被判不等（w19=1）；等则走 0x8A92B0。x20=对象（+0x248 指针槽），x0=栈上算出的新配置 | **唯一 caller `0x89A5F0`，唯一 caller `0x8C23EC`**（0x8C23C4 支：`w20==w24` 且 w28=0 时调用） | `0x89B690 tst w0,#0xff; b.eq 0x89BB48`（等→走「不变/跳过」支）→ 是否 re-apply，不是错误码 | **✗** 0x89A000–0x89C000 无 0x2A1E40 调用点；无 0x177700/0x197940 BL |
| **`0xCDF030`** | 逐字段比 **0x158 长度**的 SDM 形状记录（0x14..0x88）并对 `[0xce01f8]=0x1_17B52A60` 全局参照；不匹配 `b.ne 0xCDF89C` | **4 callers**：`0xD93F7C`（`str w0,[x27,#0x4a0]`）、`0xDAB6FC`（`[+0x4a0]`）、`0xDCF5B4`、`0xDDEDAc` | 返回 w0 存 `+0x4A0`；非 0 → 调 `0x1134` 日志（行 0x1F3/0x1F9/0x217）→ 跳错误 label；**没看到 `0x2A1E40`** | **未证**：4 caller ±0x2000 无 0x2A1E40/0x177700/0x197940 BL；是否经状态字间接→0x37C ○ |

- 结论：**「存一份几何、后来比较」的代码真实存在**（0x8A8D20/0xCDF030 都是逐字段 memcmp 替代物）；但**它们的语义是「是否变化→是否重装」/「参数校验→日志」**，**没有任何静态边直接到 `0x2A1E40` 或 `0x37C`**。`0xCDF030` 是唯一还可当「别处上报 NG」候选的（4 条 caller 都在 0xD9–0xDE 记录/模式设置区）。
- 旧「eSM42 专属比较器」仍 0；`0x4DFAA0`/`0x83EA80`/`0x83ECB0`/`T1 class`/fill desc 等排除结论不变。

---

## 4 S9 / S1M2E validate 同源（cross-check）

- **S9**：同形 42 槽表已证（§1.1）。`0x17B8B0` severity 合成 → 0x3C2 → `0x1995C0` 的状态 setter，与 S5 0x177570→0x37C→0x197940 逐支同形。**⇒ 「S9 为什么不 fatal」的答案不是「缺状态机/缺 fatal」**：S9 是单身份（`T0[45–48]=24 → SDM24`，全 60p 行同 id）→ registered==computed ⇒ 没有偏离可送；S5 的 eSM42 原生 `T0[42]=18→SDM18(h2v2)` 是唯一在录制 60p 上被现算的 SDM，任何 h1v3 改动 = 单类改动 ⇒ 混合元组。**这与 792f/774b 的模型一致，本轮只补「S9 有同形状态机」这一半。**
- **validate 同源**：S5 `0x83ECB0`（行参 validate）的两枚专属错码 `0x3ED78`（0x83ED48）与 `0x2F21A`（0x83ED84）——S9/S1M2E **全镜像 `movz/movk` 扫描 0 命中**；S5 的 4 段 20 B 特征代码（`0x83ECB0–0x83EBD8` 等）在 S9/S1M2E **byte 0 命中**（S5 自检各 1 命中）。**◇ 提示 S5 validate 可能是 S5 独有**，但**重编译（寄存器/栈偏移/`.text` 地址全变）下 byte 同源不是强判据，只能记 ○**，不能写「S9 没有 validate」。
- **S1M2E**：无 eSM/T0 一层（旧证）；fatal 阶梯存在、入口是状态块 `[0x17F740]+0x614A` 的字 `!=1`（0x17F700）；其状态机不是 42 槽枚举。⇒ 把 S5 的 0x37C/42 槽诊断搬去 S1M2E 无意义。

---

## 5 边界与下一步（只读，不上机）

**本轮新增的确定事实**：① 0x37C = S5 42 槽状态枚举 slot 11，S9 同槽 0x3C2（◆）；② 345 变量 w1 无 0x37C 源、无 sensor/TG/CE 路径站点（◆）；③ 两个整结构比较器存在但无 0x37C 边（◆ 无 BL 边 / ○ 间接）；④ 新共享表 `0x1_0FA03EE0`（state×16 B，flag@+2）可把「表内 code」经 0x25D5DC 写进 `G3+0x4bda`（◇/○ 表内容不可读）；⑤ S5 validate 错码在 S9/S1M2E 0 命中（◇ 非强判）。

**仍未闭（○，诚实边界）**：
1. `G3+0x4bda=0x37C` 的**首写**：还是没人；候选只剩「共享 DRAM 表/外部 CPU」与「0x25D5DC」，两个都离线判不了。**检测点仍未找到。**
2. `0xCDF030`/`0x8A8D20` 返回值是否在 fatal 当刻变 NG（运行期 1 个 BP 可判：`0xCDF030` 出口 w0、`0x8A8D20` 出口 w0、+0x4A0/+0x4A4 槽）。相机暂缓，**只写候选**。
3. `0x1_0FA03EE0` 表的初值/写者（state×16 的 flag 表）；若能离线找到它的模板，就能判「表内有没有 0x37C / flag=4」。本轮 4 个 qword refs 全是读者（0x1106e8/0x25d100/0x25d710/0x25e528），未找到写者。
4. S9 是否也有同 `0x83ECB0` 的功能（重编译后 byte 同源不可靠）⇒ **○**，不能写「S5 独有」。
5. 0x37C 无人名：三机 strings/表均无（◆ 负）。

**给 lead 的一句话**：**这一轮没有把初源挖出来，但把「0x37C 是什么」结清了（S5 的 slot-11 状态枚举，S9 同槽=0x3C2，不是 error code），把「变量 w1」的 345 站和「元组比较器」都扫空了——没有一条能静态接到 0x37C。若以后能上机，最便宜的三枪是：BP `0xCDF030` 出口 w0、BP `0x25D5DC` 的 w1、读 `0x1_0FA03EE0+0x37C*16+2` 的 flag。治标仍只有 A7 4 B。**

---

### 复算（只读）

```python
import struct
a=open('work/compress_pr_app.bin','rb').read()
s9=open('work/s9unpack/compress_pr.app.bin','rb').read()
e=open('work/s1m2e_base/decrypted/S1M2E/_views/app.bin','rb').read()
struct.unpack_from('<42h',a,0x14E6218)[11]      # 0x10b → 0x2597b8+4*0x10b = 0x259be4
struct.unpack_from('<42h',s9,0x15047E8)[11]      # 0x105 → 0x25df98+4*0x105 = 0x25e3ac
struct.unpack_from('<H',a,0x14E6218+20)[0]       # 0x37b slot10 = 0xfff6 (default)
a[0x259C14:0x259C18].hex()                      # 826f8052  mov w2,#0x37c
s9[0x25E3DC:0x25E3E0].hex()                      # 42788052 = mov w2,#0x3c2
struct.unpack_from('<H',a,0x209E810+42*4)[0]     # T0[42]=18 (背景)
```
（`0x25E3DC` = `42788052` → `mov w2,#0x3c2`；`s9[0x17B8EC]=40788052` → `mov w0,#0x3c2`。`0x1_0FA03EE0` 为共享 DRAM，文件中无内容。）
