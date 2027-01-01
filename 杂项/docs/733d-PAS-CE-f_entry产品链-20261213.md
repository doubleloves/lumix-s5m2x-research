# 733d · PAS/CE/f_entry 产品链深挖（服务任意 h1v3 路径，纯离线）

> 2026-12-13 · 子代理 `d733-pas-ce`。**纯离线**：只读 `work/compress_pr_app.bin`（S5M2X V2.7，36,160,000 B，sha256 `75a4946f2b762f0b…`，VA=`0x1_1CA36000`+file）；
> 另引 649/652/661/705/709/728g/729d。未连相机、未跑模拟器、未改包/镜像/字节。工具：capstone 5.0.7 + Unicorn 2.1.4（`work/rt733d/disasm.py`、`unicorn_verify.py`、`unicorn_out.json`）。
> 口径：`file = VA − 0x1_1CA36000`；`PA = VA + 0x3_00000000`。等级：**◆ 指令/字节直读（本轮复跑）｜◇ 强推断｜○ 未闭环｜✗ 已证伪**。标「新」=本轮新事实或对既有报告的修正。

## 〇、结论先行（10 条）

1. **视频 PAS 缓冲不走 `0x8B3840`/`AllocPasBuffer`**：视频 monitor 自带「ring 查询 + 重填」链 `0x89ED00 → 0x8A7F90 → 0x8A7600 →（失配）0x8A75B0 → 0x8A7420`（◆ BL 全镜像扫描，`0x8A7F90` 唯一调用者 `0x89ED00`）。
2. **`AllocPasBuffer 0x8B2140` 全镜像唯一业务调用者仍是 `0x8B464C`**（静照 handler `0x8B3840` 内，紧邻 f_entry 调用点 `0x8B4924`）；它输出 `{+0 handle, +8 addr, +0x10 size}`，addr/size 由 `0x8D21D0 → 0x90F830/0x90F910` 从 handle 反查（◆+Unicorn）。
3. **`ctx+0x238/+0x240` 是每帧瞬态投影，不是持久赋值**：monitor 每次调用都从 8 槽 ring 弹一项写入；索引 `(i+1) mod 8` 必进。空槽/键不符时仍写 0/0 并推进索引（◆+Unicorn T3）。⇒ **任何补丁写 `ctx+0x238` 都会被下一帧覆盖，且破坏 handle 生命周期，禁止写入**。
4. **选择层的真正开关是 PAS 标志 `ctx+0x3C..0x3F`（计数 n）而非缓冲本身**：`0x89D300–0x89D348` 统计 n 与尺寸和；n>0 才查询 ring，查询键 = **`n<<20`**、ring 长 8（◆）。n=0 ⇒ `0x8A7F90` 一次都不调，`ctx+0x238` 保持 memset 0——这解释 60p 实测 0（645/627）。
5. **标志的上游门是配置块**：monitor 在 `0x89C434` 以 `x0=sp+0x358`（即 f_entry 的 a5 同源块）、`x1=ctx` 调 `0x89B050`；对 i=0..3，若 `ctx+0x3C+i≠0` 且 `cfg[i]==0` 则清该标志（◆）。60p 应查该 cfg 的 4 个字节来源（eep/请求），不是 CE。
6. **f_entry `0x8CBDA0` 恰 2 个调用点（◆复证）**：`0x89E8E0`（视频 monitor，a4=`[ctx+0x238]`）、`0x8B4924`（静照 handler，a4=`[sp+0x928]`=AllocPasBuffer out+8）；平行 0x80B builder `0x8CBEF0` 恰 1 个调用点 `0x89E868`（a4=`[ctx+0x248]`）。
7. **0x120 产品布局与 `record+0x1C68` 全链成立（◆+Unicorn T2）**：`+0x88+i*0x20+8 = address_lsi`（i=0=a4，i≥1 累加）；handler `0xD4BB90` 按 `process_id` 0x22B8 池复制 0x120 B 到 `record+0x1C68`；End `0xD3F920` 仅在 `[record+0x1C6C]≠0` 时导出 `param+0x90=record+0x1C68`（否则 0）。
8. **`ctx+0x368` 的物理来源仍 ○（本轮唯一关键未闭环）**：安装点 `0x898424–34` / `0x8B5A24–34` 读 getter `0x836890(id)` 返回对象的 `+0x10/+0x18`；但 getter 有 139 个调用者，未找到写 `obj+0x10/+0x18` 的直接站点。**必须先只读判定 `ctx+0x368` 等于 `record+0x1C68`（f_entry 产品）还是 `+0x1D88/+0x1E08`（0x80B 族产品）**，否则 StatPas 的 `+0xC/+0x90` 语义可能整体错位。
9. **CE 数据面零 SDM 常量（◆）**：`pd_pixel=1`(`0xCF0500`)、`mode=1`(`0xCF0528`)、`int_mode=2`(`0xCF0564`)、AD1ED0 `+0xC=0xC` / `+0x28=3`；strip/area/address 全部来自运行期产品。**修正（新）**：`strip` 的 lineoffset 附加条件是 `tbz w25,#1`，即 **bit1 置位（strip 2/3…）**，不是「odd strip（652/661/729d 口径）」；Unicorn T5 实测 strip0/1 不加、strip2/3 加。
10. **写飞风险具体化（新）**：`pas_info.address_lsi` 直进 CE DMA，StatPas 只做 `tst #0x1f` 对齐检查（`0xCF0440/0xCF0450`），**没有非零检查**；`address_lsi=0` 能通过检查并作为 CE 目标。反之 handle 失效哨兵 `0xFFFF0000000000FE` 低 5 位 =0x1E，会被对齐检查拦下。⇒ 不能靠「填 ctx+0x238」或「开 flags」验证，只能只读采样。

---
## 一、PAS 缓冲生命周期与选择层

### 1.1 两条供给路线（◆）
| 路线 | 触发 | 分配点 | 输出 | 消费者 |
|---|---|---|---|---|
| 静照 | handler `0x8B3840`（6 个调用者全是静照族） | `0x8B464C bl 0x8B2140` | out+8=addr/out+0x10=size → f_entry a4=`[sp+0x928]` | f_entry `0x8CBDA0` |
| 视频 | monitor 选 PAS 块 `0x89ED00` | ring 弹项 `0x8A7600`；失配时 `0x8A7420` 重填 | `ctx+0x238`(addr)/`ctx+0x240`(size) | f_entry a4=`[ctx+0x238]` |

`0x8B3840` 的 6 个调用点 = `0x898154/0x8981C4/0x898254/0x89A868/0x89AC98/0x8A09EC`，无视频调用者 ⇒ 视频不可能「路由到 0x8B3840」获得缓冲（与 705 结论一致，本轮 BL 复证）。

### 1.2 AllocPasBuffer 契约与 LSI 合法性（◆+Unicorn T4）
- 入口 `0x8B2140`：`w0=size, x1=&out(24B)`；写 `w3=7, x5=out+8, x6=out+0x10`，尾跳 `0x8B1ED0`。池对象全局槽 `[0x8B2170]=0x1_1EAE0AE8`。
- `0x8B1ED0`：`bl 0x8D2B90`（池取对象）→ `bl 0x8CA320`（框架注册/取 handle，◇）→ 虚方法 → handle 非 0 则 `bl 0x8D21D0(handle,&tmp)`；`out+8=tmp+8`、`out+0x10=tmp+0x10`、返回 1。
- `0x8D21D0`：`0x90F830` 取 addr、`0x90F910` 取 size，写 `{+0=1,+8=addr,+0x10=size}`。
- `0x90F830`（HandleGetAddr）：对象 `[obj+8]` 为基址，按对象类型 `+0x400`/`-0x400`/`-0x100000` 调整；失败返回 **`0xFFFF0000000000FE`**；`0x90F910` 取 `[obj+0x10]-[obj+0x28]`（长度），同样类型调整。⇒ **address_lsi 是 64-bit LSI/PA，不是 VA**；合法值应低 5 位=0（32B 对齐），哨兵值会被对齐检查拦下。
- Unicorn T4（框架桩：pool/register/GetAddr/GetSize）：输出 `handle=0x1_40022000, addr=0x4_12345000, size=0x4000, ret=1` ✓。

### 1.3 视频 ring 查询/重填（◆+Unicorn T3/T6）
```
monitor 0x89ED00: x0=&ctx+0x238, x1=&ctx+0x240, w2=n
0x8A7F90: x6=x1; x5=x0; x4=[0x8A7FB8]=0x1_16FBEF18(索引); x3=[0x8A7FC0]=0x1_16FBF710(项数组);
          w2<<=20; w1=1; w0=8; b 0x8A7600
0x8A7600: i=*x4; e=x3+i*0x20; 若 (e+0x14==0 && e+0x18==tag) 直接用；
          否则 0x8A75B0(e)（handle 校验/清死项）→ 非 0 则 0x8A7420(w0=1,w1=tag,e)；
          复制 e+8(u64)→*x5, e+0x10(u32)→*x6；*x4=(i+1)%8
0x8A7420: 池对象→虚方法取 handle→e+0=handle; 0x8D21D0→e+8=addr,e+0x10=size;
          e+0x18=tag; 另在 addr+size-0xA 写 canary 0x12345678
```
- ring 项布局 `{+0 handle, +8 addr(u64), +0x10 size(u32), +0x14 busy/可用标志, +0x18 key/tag}`（◆指令/◇+0x14 语义）。
- **空槽（handle=0）不触发分配**：validator 返回 0 → 跳过 0x8A7420 → 写 0/0 并推进索引（Unicorn T3：`idx=1` 空槽 → out=0,0，索引 2）。因此**首次注册写者不在本查询路径**（候选=另一进程/组件写共享 DRAM，○；app 内未找到写 `+0x14/+0x18` 配对的站点）。0x8A7420 只在「已有 handle 但键不符/失效」时重填（Unicorn T6：`e+0/e+8/e+0x10/e+0x18` 与 canary 均正确写入）。
- 索引 7→0 回绕已由 T3 实测 ✓；⇒ 同一 ctx 的 address 每帧可能换成不同槽，探针必须逐帧采。

### 1.4 `ctx+0x238/+0x240` 生命周期与请求选择层（◆）
```
0x89D300: x22=ctx+0x3C; x0=x23+0x88; x4=x23+0x98; w2=0; w26=0
  loop i=0..3: 若 [x22+i]!=0: w2++; w26 += u32[x23+0x88+4i]
0x89D348: if w2!=0 -> 0x89ECF0(PAS 查询)
0x89ECF0: bl 0x8A7F90(&ctx+0x238,&ctx+0x240,w2)
0x89ED04: 扫 ctx+0x3C..0x3F 第一个非 0 标志 → 0x89ED34 bl 0x89AD40(w26,&flag,&ctx+0x238,&ctx+0x240)
0x89AD40: if [addr]==0 或 [size]<w0 -> 0x89AD54 清 flag/addr/size；否则保留
```
- **选择/清零点三处**：`0x89D348` 计数门、`0x89AD54` 尺寸门、`0x89B050` 配置门（`cfg[i]==0` 清对应 flag；调用点 `0x89C434`，cfg=`sp+0x358`）。
- 生命周期时序：dispatcher 填 flags（eep 配置，受 `ctx+0x30` 门控，652/630）→ monitor 数 n/求和 → ring 弹项写 `ctx+0x238/240` → 尺寸门可能清 flags+addr+size → 扫 flags 决定 f_entry 或 0x80B。
- **结论**：`ctx+0x238` 既非持久也不是「可填字段」；它只是「n 与尺寸和」这一请求在 ring 里的本帧投影。60p 的 `ctx+0x238=0` 首先意味着 **n=0（查询未发生）**，其次才可能是空槽/键不符。

---
## 二、f_entry 产品链（录制 / 预览 / 0x80B）

### 2.1 调用点与 0x80B 分支（◆）
| 项 | 地址 | 判定 |
|---|---|---|
| f_entry 调用点1 | `0x89E8E0`（monitor） | 前驱 `0x89E8BC`；a4=`[ctx+0x238]`；out=`[x27+0x1F0]+0x5E8` |
| f_entry 调用点2 | `0x8B4924`（静照 handler） | a4=`[sp+0x928]`（AllocPasBuffer out+8） |
| 0x80B builder | `0x8CBEF0`（唯一调用 `0x89E868`） | a4=`[ctx+0x248]`（不同缓冲槽） |
| 0x80B handler | 桩 `0x8CB1D0`→`0xD4C610` | 产品 0x80 B 写 `record+0x1E08`（process class=6 分支，◆）；≠`+0x1C68` |
| 产品→记录 | 桩 `0x8CB1B0`→`0xD4BB90` | `0xD4BCBC memcpy(record+0x1C68, out, 0x120)` |

### 2.2 0x120 产品布局（◆+Unicorn T2）
| 偏移 | 语义 | 来源 |
|---|---|---|
| +0x00/+0x04/+0x08 | request_id / process_id / picture_id(u16) | a1+0 / a1+4 / a3 |
| +0x0C..+0x83 | 0x78 B 头部（首 u32=senStripNum；alignment/lnr/pgain/spt/fir） | `memcpy(a5+0x28,0x78)` |
| +0x88+i*0x20+0x00 | format | `[a5+4]` |
| +0x88+i*0x20+0x08 | **address_lsi（u64, LSI/PA 直用）** | i=0:`a4`；i≥1: 前项 + `[a2+0x88+(i-1)*4]` |
| +0x88+i*0x20+0x10 | lineoffset_byte | `[a2+0x98+i*4]` |
| +0x88+i*0x20+0x14 | size_pix.width | `[a5+8+i*8]` |
| +0x88+i*0x20+0x18 | size_pix.height | `[a5+0xC+i*8]` |
| +0x108/+0x10C/+0x110/+0x114 | 参数 | a5+0xA0/A4/A8/AC |
| +0x118..+0x11B | lnr/pgain/spt/fir_enable | a5+0xB0..B3 |

Unicorn T2（合成 a1/a2/a5/a6）：`+0x90=0x4_12340000`；i1/i2/i3=`+0x10/+0x30/+0x60` 累加；`+0x98=0x1000`、`+0x9C=0x40`、`+0xA0=0x13`、`+0x118=b0b1b2b3` 全部吻合 ✓。

### 2.3 record+0x1C68 → End → ctx+0x368（◆/○）
- handler `0xD4BB90`：`process_id=[out+4]` 的 bits16-19 → record 池基址 `[0x1_1D7820F8]+process*0x22B8`；复制 0x120 B 到 `+0x1C68`；`[record+0x1C6C]=process_id`（End 有效性判据）。
- End `0xD3F920`：`param+0x90 = (record+0x1C68 | 0)` 当 `[record+0x1C6C]≠0`；相邻导出 `param+0x98←record+0x1D88`、`+0xA0←record+0x1E08`（0xD40770–0xD407FC）。
- 安装：`0x898424 bl 0x836890(id)` → `[ret+0x10]→ctx+0x360`、`[ret+0x18]→ctx+0x368`（`0x8B5A24` 同构）。getter 是「id→0x1160 stride 对象数组」的通用取物函数（139 调用者）。
- **○ 关键**：`obj+0x10/+0x18` 的写入者未定位；故 `ctx+0x368` 指向 `record+0x1C68` 还是 `+0x1D88/+0x1E08` 未证。**判据见 P5**：若 =`+0x1D88/+0x1E08`，则 StatPas 实际消费 0x80B 产品，f_entry/`ctx+0x238` 与 CE 地址链无关——这会推翻 652 §五的因果环，必须先证。

### 2.4 「录制 0 / 预览 133」机制（◆链路 + ◇真机）
- 分支：`0x89D43C–0x89D458` 扫 `ctx+0x3C..0x3F` 任一非 0 → f_entry 块 `0x89E8BC`；全 0 → 读 `ctx+0x40` → `0x89E83C` 0x80B 块。
- 60p 录制：`0x89B050` 按 cfg 清 flags（或缺省为 0）→ n=0 → 不查询、不调 f_entry、`ctx+0x238` 保持 0 → 走 `ctx+0x40` 的 0x80B。**f_entry=0 不是探针失效**（与 627/729d §五一致）。
- 预览：flags≥1 → ring 查询成功 → 尺寸门通过 → f_entry 被调（627：15 s 133 次，LR=`0x1_1D2D48E4`）。
- 交叉判据：先采 `0x89D348` 的 n 与 cfg，再采 `0x8A7F90` 调用计数，最后采 f_entry 调用计数；三者可区分「cfg 未开 / ring 未给 / f_entry 未被选」。

---
## 三、CE 数据面（StatPas → PD）

### 3.1 入口、strip、area、address_lsi（◆）
- `StatPas 0xCEEE80`：`product=[ctx+0x368]`；前置非空门 `ctx+0x368/0x3E8/0x468/0x900`（`0xCEF134–0xCEF150`）且 `[product+0x114]==0`；`senStripNum=[product+0xC]`。
- 每 strip：`p=product+strip*0x20`；`addr=[p+0x90]`，若 `strip&2` 则 `addr += u32[p+0x98]`（**修正见 3.2**）→ `sp+0x350`；`AD1ED0(strip, sp+0x510)`、`AD2660(strip, sp+0x340)`，`AD2660 +0x10 = addr`。
- strip 计数来自 `[sp+0xC0]`（运行期，非静态表）；单/多带哨兵 `0xCEFB58 cmp w22,#1`，多带路 `0xCEFC34` 用 `0xCEBF50` 生成 4 个 area 块（`sp+0x4B0/4C8/4E0/4F8`），失败出口 `0xCEFAFC/0xCEFC2C → w23=0xD`。
- TOP ctrl（`0xCF04C0–0xCF0570`）：`pd_pixel=1`（0xCF0500）、`mode=1`（0xCF0528）、`pgain_mode=!byte[product+0x118]`、`+0x0C=(global==0?2:0)`、`int_mode=2`（0xCF0564）；AD1ED0 `+0xC=0xC`、`+0x28=3`。**h1v3 零新常量**（705 复证）。

### 3.2 修正：lineoffset 条件是 strip bit1（◆+Unicorn T5）
`0xCF0368 tbz w25,#1,0xCF037C`（编码核查：bit 位段=1）。Unicorn 实测：strip0/1 → `addr`；strip2 → `addr+lineoffset`；strip3 → `addr+lineoffset`。**不是「odd strip」**（652/661/729d 口径需改）。若 lineoffset 非 32B 对齐，`0xCF044C/0xCF0450` 会走错误出口。

### 3.3 对齐与写飞（◆）
- `0xCF0440 tst x1,#0x1f`（address）、`0xCF0450 tst x1,#0x1f`（lineoffset）→ 不满足走 `0xCF02F8` 错误分支；**无 address!=0 检查**。
- 合法 LSI：见 1.2（HandleGetAddr 基址+类型偏移；哨兵 `0xFFFF…FE` 非对齐必被拦）。**风险**：`address_lsi=0`（或任意 32B 对齐的野地址）会被当合法 CE DMA 目标；当前 60p 因 n=0 未达此；一旦强开 flags 而未先证 ring/handle，CE 可能写 LSI 0/野地址 ⇒ DRAM 写飞、无恢复通道。
- 结论：**验证顺序必须是「只读 n/cfg → 只读 ring 项/guard → 只读 product+0x90 → 只读 ctx+0x368」；不得以写 ctx+0x238、改 flags、补 alloc 作为探针**。

### 3.4 PD 快照/环/门（◆，引 652/661/729d 并复读关键指令）
| 环节 | S5 file/字段 |
|---|---|
| 快照 `0x37DC50` | `dst+0xB0←ctx+0xAEAC`（0x30D8）；`dst+0x3188←ctx+0xDF86`（0x30B）；`dst+0xA8←u16[ctx+0xDF84]`；`dst+0xAC←[ctx+8]` |
| 环更新 `0x37DCD0` | slot stride **0x96B8**；`[slot]=有效`、`[+4]=帧号`、key=`ctx+0xAC` |
| 查找 `0x37DE40` | 按 `ctx+0x6C` 查环 |
| PD 门 `0x388100` | `w9=41(0x29)`、`sub w3,#0x29`、`sub w4,#0x13(19)`；索引 `(row+9)*41+(col+20)` 查 `status+0x3188` |
- 0x30D8=`0x28+779*16`、0x30B=779=**41×19** 固定布局（729d）。S9 的 13 行是「门行数」开关（`PAS+0xA0B8==1 → rows=13,margin 6/7`），不是缓冲尺寸；S5 无此分支 ⇒ **S5 固定 41×19**。若 h1v3 的 CE 实产 41×13，门按 19 行居中会偏 3 行（AF 取错格，非写飞）。
- 判据：采 `status+0x68/0x6A`（建表 W/H）与门常量路径、`status+0x3188` 非零模式，30p/APS-C 60p 正对照。

---

## 四、对「任意 h1v3 路径」的适用性（◇ 结论）

1. **CE/PD/f_entry 层与路径无关**：整条 `PAS 标志 → ring → f_entry → 0x120 产品 → record+0x1C68 → End → ctx+0x368 → StatPas → CE` 没有 SDM/h1v3 常量；SDM10/SDM23/新 SDM24/B2 行都共用。
2. **每条 h1v3 路径只需满足同一合同**：①配置块 `sp+0x358[0..3]` 使 `ctx+0x3C..0x3F` 有 n>0 存活；②ring 有键 `n<<20`、`size ≥ Σ[x23+0x88+4i]` 的项（生产者=app 外/另一组件，○）；③`address_lsi` 为 32B 对齐的合法 LSI 且 >0；④`ctx+0x368` 指向 f_entry 产品（○，P5）。缺任一即 PD=0，且失败面不同（①选择层/②ring/③CE 参数/④产品槽）。
3. **app-only 补丁的边界**：能改的是选择层（cfg/标志）；**不能**可靠制造②（首次注册写者不在 app）、**不应**写③的 `ctx+0x238`（瞬态+生命周期）。因此「任意 h1v3」的施工顺序仍是：先把该路径的行/eSM/resolver/录制行做到不 fatal（733a/b/e/f/g 流），再只读确认①②③④，最后才谈 CE 侧。
4. **709 的 SDM24 case 补丁与本链正交**：case 0x18 只发布 20 B desc `{w20=0x177,w19=568}`，不写 CE/PD 字段；它不能替代②③④。

---

## 五、只读探针设计（全部只读；**不写 ctx+0x238**）

> 采样方式：只读断点/gdb/模拟器 hook 读寄存器与内存；不改包、不改 ctx、不写 flags、不写 ring。每点都写「没触发 / 触发没生效 / 生效被清」三分判据。

| # | 采样点（file） | 采样字段 | 判据 |
|---|---|---|---|
| P1 | `0x89C434`（配置门）/`0x89D348` | `sp+0x358[0..3]`(cfg)、`ctx+0x30`、`ctx+0x3C..0x3F`(清除前后)、w2(n)、w26(Σsize) | n=0 且 cfg=0 ⇒ 配置门；n>0 ⇒ 进入 PAS 块；flag 被 `0x89B050` 清 ⇒ cfg 未开 |
| P2 | `0x8A7F90` 入口/出口、`0x8A7600` 的 `0x8A7648` | 调用次数、w2(tag)、`[x4]`索引、`[x5]/[x6]`前后值；ring 项 `0x1_16FBF710+i*0x20` 的 `+0/+8/+0x10/+0x14/+0x18` | 0 调用 ⇒ 未到 ring；调用但 out=0/0 且项 `+0=0` ⇒ 空槽/未注册；out 非 0 ⇒ 缓冲已给 |
| P3 | `0x89AD40`（PAS 调用点 `0x89ED34`） | x0=Σsize、`[x1]`flag、`[x2]`addr、`[x3]`size；返回后三值 | addr=0 或 size<Σ ⇒ 被尺寸门清（可区分「没给」vs「给了但太小被清」） |
| P4 | `0x8CBDA0` 入口/返回 | 调用计数、x4=a4、a3、a5 头、返回 out+0x90/+0x98/+0x118 | 未调用且 P1 n=0 ⇒ 选择层；调用且 a4≠0 ⇒ 产品有效；调用且 a4=0 ⇒ 异常（guard 应已清 flag） |
| P5 | `0xD4BCBC`、`0xD4076C`、`0xCEF004` | record 基址(`[0x1_1D7820F8]+pid*0x22B8`)、`record+0x1C68/+0x1C6C`、`param+0x90/+0x98/+0xA0`、`[ctx+0x368]` | **关键**：`[ctx+0x368]==record+0x1C68` ⇒ StatPas 用 f_entry 产品；==`+0x1D88/+0x1E08` ⇒ 产品槽错位（CE 语义重估） |
| P6 | `0xCF035C/0xCF0360/0xCF0370/0xCF0384`、`0xCF0440/0xCF0450` | w25/strip、`[product+strip*0x20+0x90]`、`[+0x98]`、AD2660 `sp+0x340+0x10`、对齐 tst 出口 | addr=0 ⇒ 写飞前兆（勿继续）；非 0 但未对齐 ⇒ 被对齐门拦；非 0+对齐 ⇒ CE 已收参数 |
| P7 | `0x37DC50` 出口/`0x388180`/`0x3881A4/AC/1E0/1E4` | `dst+0xB0`、`dst+0x3188`、`status+0x68/0x6A`、w9/w3/w4 | 快照增长=CE 已产数；`+0x68/6A`=41/13 而门 19 ⇒ M1 偏行风险成立 |
| P8 | `0x37DE40`/`0x388100` 入口 | 环命中 slot、`[slot]=1`、coverage 非零模式 | 环无命中 ⇒ 尾部断点；命中但 map 空 ⇒ 门/几何问题 |

> P5 是**最关键**也是 652 §五因果环的前提；P2 的「首次项来源」是区分「生产者外部」与「app 内漏路径」的唯一判据。所有点在 30p/APS-C 60p 正对照下先采一次，再在目标 h1v3 路径采。

---

## 六、Unicorn 可验部分（本轮已跑，脚本可复跑）

脚本 `work/rt733d/unicorn_verify.py`（Unicorn 2.1.4，纯离线：只把 `compress_pr_app.bin` 读进内存映射，不写文件/不连相机），结果存 `work/rt733d/unicorn_out.json`。

| 测试 | 验证对象 | 结果（◆） |
|---|---|---|
| T1 | `0x89AD40` 尺寸门 | addr=0→清；size<req→清；size≥req→保留（flag/addr/size 原样） ✓ |
| T2 | f_entry `0x8CBDA0` 产品 | `+0=0x12345678,+4=0xA0005,+8=7,+0x88=0x2A,+0x90=0x4_12340000,+0x98=0x1000,+0x9C=0x40,+0xA0=0x13`；i1/i2/i3 地址累加 `+0x10/+0x30/+0x60` ✓ |
| T3 | ring `0x8A7F90→0x8A7600` | 有效项→addr/size 写入、索引 1；空槽→0/0、索引 2；索引 7→0 回绕 ✓ |
| T4 | AllocPasBuffer `0x8B2140` | 输出 `{handle=0x1_40022000, addr=0x4_12345000, size=0x4000}`、ret=1 ✓ |
| T5 | StatPas strip 地址 | strip0=`0x4_0AB00000`、strip1=`0x4_0AB10000`、strip2/3=`+0x120`（bit1 条件）✓ |
| T6 | ring 重填 `0x8A7420` | entry `{+0=handle,+8=addr,+0x10=size,+0x18=tag}`、canary `0x12345678`@addr+size−0xA ✓ |

**Unicorn 不可验/边界**：`0x8A7420` 的框架调用（pool/vtable）用桩替代，只证「数据写入契约」，不证真实池行为；`ctx+0x368` 的 getter 目标、首次注册写者、CE 侧真实 DMA 均不在 Unicorn 范围（需 QEMU/真机只读）。

---

## 七、历史对比与修正（避免重踩）

| 旧结论 | 本轮修正/细化 | 等级 |
|---|---|---|
| 649 Q4「S5 缺分配+注册这一环，修点=调用层」 | 视频有 app 内 ring+重填（0x8A7420），但**空槽不分配**；首次注册写者不在 app（○）。60p 实测 0 的直接原因是 **n=0（查询未发生）**，不是「查表失败」 | ◇/◆ |
| 649「直接注册写者未定位」 | 维持 ○：全镜像未找到写 entry `+0x14/+0x18` 的配对站点；0x8A7420 只写 `+0/+8/+0x10/+0x18` | ◆负 |
| 652/661/729d「odd strip 加 lineoffset」 | **修正**：`tbz w25,#1` ⇒ strip 2/3（bit1），非 odd（1/3）；T5 实测 | ◆ |
| 652「f_entry 唯一调用点 0x89E8E0」 | 728g 已修正为 2；本轮 BL 复证 2 点（+0x80B 1 点） | ◆ |
| 705「0x80B 产品落 record+0x1D88」 | 0xD4C610 的 process class=6 分支写 `record+0x1E08`（0x80 B），End 同时导出 `+0x1D88/+0x1E08`；0x80B 精确槽按分支 ◇ | ◇ |
| 652「StatPas 用 ctx+0x368=f_entry 产品」 | 安装指令已证，但 getter 对象 `+0x10/+0x18` 的写入者未定位 ⇒ 产品槽归属 ○，**P5 判决前不能当已证** | ○ |
| 729d「CE 窗 PA 0x0D150000 不是 CE」 | 采信；CE/STAT 采样用 `0x16020014` 等（729d §六 E2），本报告不重复展开 | ◇ |

---

## 八、未闭环与边界（○）

1. **getter `0x836890` 对象 `+0x10/+0x18` 的写入者**未定位（139 调用者，简单后向扫描 0 命中）⇒ `ctx+0x368` 的产品槽归属未证；P5 是唯一判据。
2. **首次 ring 注册写者**不在 app 直接可见路径（空槽不分配、0x8A7420 只重填）；候选=rootfs/RTOS/其它进程或硬件，未证。⇒ 纯 app 补丁无法凭空造缓冲。
3. **`+0x14` 语义**（busy/free）为 ◇：查询门实测为 `+0x14==0 && key==tag`，但写者/清者未全定位。
4. **h1v3 实际 CE 网格** 41×19 还是 41×13 未采；`0x30D8/0x30B` 在 h1v3 下是否仍 779 格未采。
5. **fatal 置位点**仍未定位（729d 结论保持）：本链的 CE/PD 只解释「PD=0」，不解释「~1 s 请关闭相机」。
6. 本报告纯离线：未连相机、未跑 QEMU、未改包/镜像/字节；除本文件与 `work/rt733d/` 脚本/输出外无写入。所有真机/模拟器只读实验须另过六门并记台账；任何写 `ctx+0x238`/改 flags/补 alloc 的验证均**不在本报告授权范围**。
