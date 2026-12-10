# 12a · CPAPP-B.BIN AF 算法反汇编（Sony A7M4 CP/RTOS 侧）

> 对象：`analysis/462-data/02-partitions/evidence/cp_custom_CPAPP-B.BIN`（16,236,816 B，sha256 前缀 `cebf825e…`；官方对照 `cp_official_CPAPP-B.BIN` 同尺寸）
> 口径：**VA = file + 0x108000**（用 `rtos_af_focus_inject.json` 复核：file 2797574 → VA 3878918 = `0x3B3006`）。
> 方法：只读静态；Capstone 5.0.7 / Thumb-2；字符串 ADR 回找宿主 → 逐指令读控制流 → 结构偏移交叉验证。
> 分级：**◆** 指令/字节直证｜**◇** 由结构/命名/上下文推断｜**○** 未闭环。
> 日期：2026-12-08｜作者：cpaf（子代理）｜合规：无密钥/序列号/公网 IP/口令；固件只读，未上传。

---

## 0. 一页纸（10 条结论）

1. **AFarea 是“三层结构”，不是一张数组**：候选矩形 A（16 B，`mgr+0x470/+0x474`）、ZPD 源区 B（0x20 B，`[[mgr+0x46C]+4]`，`+0x04` 为 s32 defocus）、每区统计/人脸统计 D（0x3C B，8 项）。◆
2. **区→候选的映射表在 `mgr+0xF0`**（u8[877]，初值 0xFF），另有全局 per-area 使能掩码 `0x10C86B8`。`0x27BBE8` 用这两张表把源区 i 映射到候选 ci，再取 **signed min defocus**。◆
3. **`SetDefocusAddrValue` 不是选择函数，是一段 work/defocus 地址映射日志**：宿主 `0x2798F4`（vtable slot at `0xC18870`），把 3 个 64-bit 地址按 4 项表 `0xB9B1B0` 解析，清零 `arg1+0xB4/+0xD0/+0xD4` 三块工作区（0x2800/0x2800/0x1000），并把 0xF0 步长源记录复制成 **0x114 步长输出记录**（`[arg0+8]`）。◆（写点）/◇（读者）
4. **DefocusInfoTranslator 是“区号→点”**：`zpd_area_num > 0x36C` 直接报错；否则用 `[sl+4]` 的 u16 对（stride 4）取点，`sum(block_counts) > index` 时加 `+0x70/+0x72` 偏移，两次虚调用变换后 **x/y 各 >>1**。◆（算术）/◇（几何语义）
5. **`select_area` 用 -1 表示“未选”**：`[r6+0x88] == 0xFFFFFFFF` → 打印 `Not Select Point` 并返回 0；否则走 `[[c]+0x18]` 虚调用。◆
6. **DefocusFace 是显式三态分派**（`priority_defocus_face_selector.cpp`）：链表空→返回；`mgr+0x3A03` 模式门→`Tracking for a face / not faces`；否则按 `[[c+4]]+0x10` 是否为 1 分 **电影锁定 / 电影 AF 辅助 / 非电影** 三条路，各有独立失败日志。◆
7. **“当前 top 正在跟踪”= 保持**：`face->+0x25 ∈ {1,2}` 且 `mgr+0x3B4C != 0` → 直接写 `c+0x10=faceID, c+0xC=1`，打印 `current top is tracking Face id`。◆
8. **`PreFaceIsInLockOnRange` 判据**：前 top face 存在且 `+0x4D3 != 0`，且 `(mgr+0x26C != 0 || face+0x4A4 != 0)`，且 `mgr+0x264==0` 时虚查询 `min_df` 返回 1；满足即写 `c+0x10=pre->faceID`。日志打印 `id` 与 `min_df`。◆
9. **两套最小 defocus 判据真的不同**：`Min reliable DF`（0x27D668）按 `num_reliable/+0x14/+0x30` 过滤后取 `+0x18` 最小；`Min Average DF`（0x27D748）按 `num_lockon<<8 >= k*num_no_err` 过滤后取 `(+0x38)/(+0x2C)` 最小。两者都输出 `faceID@+4`。◆
10. **8 槽 priority + 0x550 人脸记录步长**：`mgr+0x2F58[8]` 是槽标记；槽索引 = `(face - (mgr+0x4D8)) / 0x550`，上界 `0x2530 = 7×0x550`。链表 `mgr+0x4C0`，计数 `+0x4C8`。◆（除法常量 `0xC0C0C0C1` + `lsr #10`）

---

## 1. 方法、工具与对 11d 的两处更正

### 1.1 工具链（脚本在 `drafts/12a/`，只读）

| 脚本 | 作用 |
|---|---|
| `cpaf.py` | 目标串 VA 表；`xref`（ADR/字面量）、`fn`（回找 prologue）、`range`（区间线性反汇编）、`callers`（BL/B.W 全镜像扫描） |
| `ptrfind.py` | 找 4 字节函数指针（含 Thumb 位） |
| `movwt.py` | 找 `movw/movt` 组成的 32 位常量 |

关键点：本镜像里 AF 调试串与代码**混排**，编译器用 **ADR**（不是字面量池）引用字符串，所以 `find_literal_refs` 命中 0，`find_adr_refs` 命中 32 处。`find_adr.py` 的思路正确。

### 1.2 对 11d 的更正

| # | 11d 原说法 | 本次反汇编 | 证据 |
|---|---|---|---|
| 1 | `0x27BD30` 的 `out` 是“2 槽（主/次）” | **只预置 2 槽为 0x8000，但循环按 `mgr+0x474` 写 `out[i]`**，N 可 >2 | `0x27BD44-0x27BD4C` 清 2 槽；`0x27BDAE str r0,[sl,r6,lsl#2]` 在 i<count 循环内 |
| 2 | 源区选取是“类型门 + min defocus” | 还多两层：**全局掩码 `0x10C86B8[i]`** 与 **`mgr+0xF0[i]`→候选索引**，且要求该候选 `+4 == 1` | `0x27BC84/0x27BC8A/0x27BC98-0x27BCA8` |
| 3 | `manager+0x4C8` 是“人脸链表计数” | 对；并新增 **8 槽 priority 与 0x550 步长**的除法证据 | `0x2845D8/0x284608-0x28461A` |
| 4 | `0x284770` 是 `add priority face` 函数起点 | 实际函数起点 **0x2845C4**；0x284770 只是其内部日志/分支标签 | `0x2845C4 push {r4,r5,r6,r7,lr}` |

> **方法论**：本次所有“函数起点”都由 `push {…,lr}` 字节模式（0xB5xx / 0xE92D+bit14）回找得到；日志函数 `0x738FCA(r0=1,r1=3,r2=line,r3=file,[sp]=fmt,…)` 的 `line` 与 `file` 常量进一步确认归属（如 `0xE027BE = "priority_defocus_face_selector.cpp"`）。

---

## 2. 必答 1：AFarea 数据结构

### 2.1 五层结构总表（◆ 偏移 / ◇ 命名）

| # | 结构 | 入口 | 步长 | 数量来源 | 已证字段 |
|---|---|---|---:|---|---|
| A | **候选 AF 区（矩形）** | `mgr+0x470` | 0x10 | `mgr+0x474`（u32） | `+0/+4/+8/+0xC` = 4×u32，按 `(%3u,%3u)-(%3u,%3u)` 打印 |
| B | **ZPD 源区（带 defocus）** | `[[mgr+0x46C]+4]` | 0x20 | `[[mgr+0x468]+0x10]`（u16），>0x36C 用 0x36D | `+0x00` 类型/有效（`&0x90DF==0x10`）；`+0x04` s32 defocus |
| C | **区→候选映射** | `mgr+0xF0` | 1 | 同上 877 | u8：源区 i → 候选 ci；0xFF=无效 |
| D | **每 face/槽统计** | 调用者栈上 8×0x3C | 0x3C | 固定 8（0x1E0） | `+0` valid、`+4` faceID、`+0x14` flag、`+0x18` min_df、`+0x24` no_err、`+0x28` reliable、`+0x2C` lockon、`+0x30` scaled、`+0x34` sum_abs、`+0x38` sum |
| E | **人脸记录** | `mgr+0x4D8` 池 | **0x550** | 8 槽（`0x2530=7×0x550`） | `+4` faceID、`+0x25` 跟踪态、`+0x4A2/+0x4A4/+0x4D3` 标志、`+0x525`；眼/尺寸/defocus 见 11d |

### 2.2 A：候选矩形（16 B）

`0x27BD30` 逐项打印并求解（◆）：

```text
0027bd5c  ldr.w r5,[fp,#0x470]      ; 数组基址
0027bd68  ldr r3,[r5,r4]            ; +0x00
0027bd6e  ldm.w ip,{r1,r2,ip}       ; +0x04/+0x08/+0x0C
0027bd76  adr r1,#0x50              ; "Valid AFarea[%u]: (%3u,%3u)-(%3u,%3u)"
0027bdae  str.w r0,[sl,r6,lsl#2]    ; 结果写 out[i]
```

- 元素是 4×u32 的矩形；`%3u` 只说明十进制宽度，**不能据此断言像素单位**（○）。
- 结果数组由调用者给（`sl`），函数只预置 `out[0]/out[1]`，循环写 `out[i]`（i 可达 `mgr+0x474-1`）⇒ **不是 2 槽结构**。◆

### 2.3 B：ZPD 源区（0x20 B，真正带 defocus）

`0x27BBE8` 主循环（◆）：

```text
0027bcae  ldr r0,[r4,#0x46c]        ; 区描述符
0027bcb6  ldr r0,[r0,#4]            ; 源区数组基址
0027bcb8  ldr.w r1,[r0,fp]          ; +0 = 类型字
0027bcbc  ands r1,r2                ; r2=0x90DF
0027bcbe  cmp r1,#0x10              ; 只接受 0x10
0027bcc4  ldr.w sl,[r0,#4]          ; +4 = s32 defocus
0027bcc8  cmp sb,sl ; bge skip      ; 取更小（signed）
```

- 计数：`ldrh r0,[[mgr+0x468]+0x10]`；`cmp #0x36C; it hi; movwhi #0x36D` ⇒ **876 正常上限 / 877 越界保护**。◆
- 字段 `+0x00` 是“类型/有效”混合字；同文件另一条路径用 `(v & 0x90CF)`（`0x285636`），说明**“有效”定义随调用者不同**，不能简化成 bool。◆
- 选取是 **signed 最小值**，哨兵 `0xFFFF8000`，全无效时归一到 `0x8000`。◆

### 2.4 C：区→候选映射（本次新增，◆）

```text
0027bc84  ldrb.w r0,[r8,r6]         ; r8=0x10C86B8 全局掩码
0027bc88  cbz r0,skip
0027bc8a  mov r0,r5 ; mov r1,r6
0027bc8e  bl #0x714f3a              ; 区资格查询（r5=mgr+0x464）
0027bc98  ldr r1,[r4,#0x478]
0027bc9c  ldrb r0,[r0,r6]           ; ★ byte[[mgr+0xF0]+i] = 候选索引 ci
0027bca0  cmp r0,r1                 ; r1=byte[[mgr+0x478]+1]
0027bca4  add.w r0,r4,r0,lsl#4      ; ci*0x10
0027bca8  ldr r0,[r0,#4]            ; 候选 +4 必须 ==1
0027bcae  ...                       ; 再查 B[i] 类型字
```

- `mgr+0xF0` 在 `0x27BA3C` 里被 `memset(…, 0xFF, 0x36D)` 初始化（`0x27BA74`）。◆
- 这解释了 11d 的“中点候选”快路径：先用 `mid=(byte[[mgr+0x478]+1]-1)/2` 查一次映射，命中就返回 0（`0x27BD14`）。◆

### 2.5 D：0x3C 统计块（8 项）

`0x27D668`/`0x27D748` 的循环上界都是 `0x1E0`，步长 `0x3C` ⇒ **固定 8 项**。字段由两条判据 + 日志共同确认：

| 偏移 | 类型 | 语义 | 证据 |
|---:|---|---|---|
| +0x00 | u8 | 有效标记 | `0x27D760` |
| +0x04 | u32 | faceID（输出） | `0x27D6C6/0x27D700` |
| +0x14 | u8 | 低可靠时的附加门 | `0x27D68E` |
| +0x18 | u32 | min_df（Min reliable 的键） | `0x27D6BA` |
| +0x24 | u32 | num_no_err | `0x27D766`；`0x27CCF8` 日志 |
| +0x28 | u32 | num_reliable | `0x27D688` |
| +0x2C | u32 | num_lockon（平均 DF 分母） | `0x27D76E/0x27D77A` |
| +0x30 | u32 | 比例门用（<<8） | `0x27D6A0` |
| +0x34 | u32 | sum_df_abs（日志名） | `0x27CCF8-0x27CD7C` |
| +0x38 | u32 | sum_df（平均 DF 分子） | `0x27D778` |

> 11d 把这四元组叫“逐区统计”；本次证明它是 **8 项定长、含 faceID** 的**按人脸/槽**统计，不是 per-AF-cell。改造松下时不要照搬成 13×5 的每格结构。◇

### 2.6 数据流（◆ 访问点）

```text
0x27DFB0 每帧入口
  ├─ 0x715268/0x71528C/0x7152A0/0x7152B0 取 4 指针
  ├─ out[0..1]=0x8000
  └─ 0x27BA3C(mgr,sl,sb,r8,r6,&local)
        ├─ mgr+0x468=sl, +0x46C=sb, +0x470=r8, +0x474=r6, +0x460=arg6
        ├─ memset(mgr+0xF0,0xFF,0x36D)
        └─ 0x27BD30(mgr,out)
              └─ i<mgr+0x474:
                   print Valid AFarea
                   if i==0: 0x27BAE0 / 0x27BB64
                   0x27BBE8 → out[i]
                        ├─ 全局掩码 0x10C86B8[i]
                        ├─ 资格查询 0x714F3A(mgr+0x464,i)
                        ├─ ci=byte[mgr+0xF0+i]；候选 ci 的 +4==1
                        └─ B[i].defocus（s32）取 min
```

---

## 3. 必答 1（续）：`SetDefocusAddrValue` 写哪、谁读

### 3.1 它不是选择函数

`SetDefocusAddrValue`（file 0x172860 / VA `0x27A860`）是**日志标签**，被 3 处 ADR 引用：`0x279978`、`0x2799E4`、`0x279A5A`。三处都在同一个函数 `0x2798F4` 内。`SetWorkOutDefocusAddr`（VA `0x27A884`）同样，3 处引用（`0x279F24/0x279F86/0x279FB0`）也在 `0x2798F4` 内。◆

- `0x2798F4` 是 **vtable 方法**（vtable slot 位于 `0xC18870`，值 `0x2798F5`）；全镜像 **0 个直接 `bl` 调用者** ⇒ 只能经虚表/接口进入（◇）。
- 同 vtable 还有 `0x2754C5` 与 `0x27B515`；日志文件标签在 `0xE01EFE`：`[TRK]: [Staple] Work null pointer…` ⇒ 属 **[TRK] staple work** 层，不是 `priority_defocus_*_selector`。◆（文件串）

### 3.2 它写什么（◆）

```text
002798f6  ...                         ; arg0 = 对象，arg1 = work 结构
00279906  ldr r4,[r0,#8]              ; ★ 输出记录数组基址 = [arg0+8]
00279908  ldr r0,[r5]                 ; 源首字
0027990a  str r0,[r4]                 ; 输出[0] = 源[0]

; 三个 64-bit 地址值 → 表 0xB9B1B0（4 项 × 0x20）
00279944  ldrd sb,r8,[r0,#0x20]       ; 地址 1 = arg0+0x20
00279948  adds r0,sb,#0xF100          ; +0xF100
0027994c  adc  r1,r8,#0
00279952  ldrd r4,r6,[r2]             ; 表项 +0x00 = base(64)
0027995e  ldrd r5,ip,[r2,#0x18]       ; 表项 +0x18 = len(64)
00279984  ldrd r2,r3,[r2,#8]          ; 表项 +0x08 = add(64)
0027998c  adds r0,r0,r2               ; value = (addr-base)+add
00279990  beq #0x27B250               ; ★ 越界/未命中 → 冷块
00279994  movs r0,#0
00279998  mov.w r2,#0x2800
0027999c  ldr.w r1,[r1,#0xb4]
002799a0  blx #0x585FB8               ; memset([arg1+0xB4], 0, 0x2800)
002799e4  ...                         ; 地址 2 → memset([arg1+0xD0],0,0x2800)
00279a5a  ...                         ; 地址 3 → memset([arg1+0xD4],0,0x1000)
```

- 表 `0xB9B1B0` 4 项实测值（64-bit 小端）：

| # | base(+0x00) | add(+0x08) | len(+0x18) | 解释 |
|---|---:|---:|---:|---|
| 0 | `0x0000000500000000` | `0x0000000080000000` | `0x000000007E000000` | 区间 `0x5_00000000`..`0x5_7E000000` |
| 1 | `0x0000000800000000` | `0` | `0x0000000080000000` | 区间 `0x8_00000000`..`0x8_80000000` |
| 2 | `0x00000000FE000000` | `0x00000000FE000000` | `0x0000000000500000` | 区间 `0xFE000000`..`0xFE500000` |
| 3 | `0x00000000FE800000` | `0x00000000FE800000` | `0x0000000000500000` | 区间 `0xFE800000`..`0xFED00000` |

> 区间落在 >4 GiB 与 `0xFE…` MMIO 段 ⇒ 这是**地址映射/重定位表**，不是 AF 区数据。◇（语义）

- 主复制循环（`0x279B5A` 起）：`fp = out_base + i*0x114`，源 `r4 = arg1 + i*0xF0`，逐字段复制：

```text
00279b60  mla fp,r1,r0,r4            ; fp = out + i*0x114
00279b64  rsb r0,r1,r1,lsl#4         ; r0 = i*15
00279b68  add.w r4,r5,r0,lsl#4       ; r4 = arg1 + i*0xF0
00279bf2  ldr.w r0,[r4,#0xf0]
00279bf6  str.w r0,[fp,#0xd4]
00279bfa  movs r0,#1
00279bfc  str.w r0,[fp,#0xcc]        ; 有效=1
00279c5a  mov.w r0,#0x400000
00279c62  str r0,[r4,#0x94]!         ; 0x400000 常量
00279c86  movs r0,#2
00279c88  strd r0,r5,[fp,#0xac]      ; 2 / 源值
```

- 写点汇总：`[arg0+8]` 输出数组（**0x114 B/项**）、`[arg1+0xB4/+0xD0/+0xD4]` 三块工作区、记录内 `+0x04…+0x110`。◆
- **谁读**：`0x2798F4` 本身无直接调用者（vtable slot `0xC18870`）；输出数组的消费者本次未定位（○）。可确认的是它属于 `[TRK]` work 层，与 `priority_defocus_*` 选择层**不是同一模块**。◆（文件串）/○（下游）

---

## 4. 必答 2：DefocusInfoTranslator

### 4.1 `0x27CA98`：区号 → 点

函数签名（按指令）：`bool f(Ctx *c, Point *out, u32 zpd_area_num, AreaDesc *sl, Desc5 *r5, Desc6 *sb)`（arg5/arg6 从栈取：`ldrd r5,sb,[r7,#8]`）。◆

```text
0027caaa  cmp.w r4,#0x36c
0027caae  bls  ok
0027cab8  adr r2,#0xc0               ; "[DefocusInfoTranslator]zpd_area_num:%d zpd_max:%d"
0027cabc  str r0,[sp]                ; 0x36D
0027cac4  bl #0x738f1e               ; 错误日志
0027cad0  movs r4,#0                     ; 返回 0
ok:
0027cad4  ldrd r5,sb,[r7,#8]         ; arg5/arg6
0027cade  add.w r3,r5,#0x30
0027cae2  ldm r3,{r0,r1,r2,r3}
0027cae4  add r0,r1 ; add r0,r2 ; add r0,r3   ; sum(4 counts)
0027cae6  ldr.w r1,[sl,#4]           ; u16 pair 数组基址
0027caf2  cmp r0,r4                  ; sum vs zpd_area_num
0027caf4  ldrh.w r2,[r1,r4,lsl#2]    ; x = base[idx*2]
0027caf8  add.w r1,r1,r4,lsl#2
0027cafc  it hi ; addhi r2,r3        ; sum>idx 时 x += [r5+0x70]
0027cb0a  ldrh r1,[r1,#2]            ; y = base[idx*2+1]
0027cb0c  it hi ; addhi r1,r3        ; sum>idx 时 y += [r5+0x72]
0027cb14  add r4,sp,#8
0027cb16  movs r1,#0x12
0027cb1a  blx #0x5866ac              ; 构造局部对象（0x12 B）
0027cb1e  ldrh.w r1,[sb,#0x18]
0027cb22  ldr.w r0,[sb,#0xc]
0027cb26  ldrh.w r2,[sb,#0x1a]
0027cb2a  ldr r5,[r6,#4]
0027cb2e  blx r5                     ; 虚调用 1：接口 [c+4]
0027cb3c  blx r6                     ; 虚调用 2：接口 [c+8]
0027cb40  ldrh.w r0,[r8,#4]
0027cb44  movs r4,#1
0027cb46  lsrs r0,r0,#1
0027cb48  strh.w r0,[r8,#4]          ; out.x >>= 1
0027cb4c  ldrh.w r0,[r8,#6]
0027cb50  lsrs r0,r0,#1
0027cb52  strh.w r0,[r8,#6]          ; out.y >>= 1
```

**语义（◇）**：把 ZPD 区号转成该区的代表点；`sum>idx` 分支说明前 4 段计数之外的区要加块偏移。两次虚调用是坐标/窗口变换；最终坐标减半（可能是 MP 坐标→CP 坐标或 2× 定点）。**没有像素换算常量**，不要断言单位。

### 4.2 `0x27CBB0`：select_area 与 `Not Select Point`

```text
0027cbca  ldr.w r0,[r6,#0x88]        ; 选中区号
0027cbd2  ... 日志 "[DefocusInfoTranslator]select_area:%d"
0027cbde  ldr.w r2,[r6,#0x88]
0027cbe2  adds r0,r2,#1
0027cbe4  beq  not_select            ; == 0xFFFFFFFF
0027cbe6  ldr r1,[r4]
0027cbec  ldr r5,[r1,#0x18]
0027cbf6  blx r5                     ; 虚调用：接口 [c]+0x18
0027cbfa  ... adr r0,#0x44           ; "Not Select Point"
0027cc10  movs r0,#0                 ; 返回 0
```

- **`select_area` 是“已选中的区号”，`-1` = 无选中**。◆
- 两个函数都在 vtable `0xC18C0C`（`0x27CA99` / `0x27CBB1`），第三个槽 `0x27CC6D` 是统计打印。◆
- `zpd_max = 0x36D` 与 §2.3 的上限一致 ⇒ 同一套 0..876 区号空间。◆

---

## 5. 必答 3：DefocusFace

### 5.1 模块与入口

- 文件串 `0xE027BE = "priority_defocus_face_selector.cpp"`；日志格式 `0x738FCA(1,3,line,file,...)` 的 `file` 恒为 `0xE027BE`。◆
- 入口 `0x27CDDC`（`df_face_dispatch`）；子函数 `0x27D074 / 0x27D1F0 / 0x27D3A0 / 0x27D4D4 / 0x27D54C / 0x27D668 / 0x27D748`。◆

### 5.2 主分派（`0x27CDDC`，◆）

```text
c+0xC=0; c+0x10=0; M+0x43A8=1
if (M+0x4C8 == 0) return                    ; 0x27CDFA 人脸链表计数
f = sub_73C0DA(M); if (f) f+0x525=1         ; 0x27CE04
if (sub_72379E(M) != 1) return              ; 0x27CE12
if (M+0x3A03 != 0) {                        ; 0x27CE1E 模式门
    if ((u8)(f+0x25 - 1) <= 1) { M+0x43A8=1; log "Tracking for a face"  (line 0xDA) }
    else                       { M+0x43A8=0; log "Tracking for not faces"(line 0xDF) }
    return;
}
// 打包 7 字段：M+0x54/+0x55→u16、M+8/+0xC、M/+4、M+0x24C、M+0x64、M+0x50
cur = sub_73C0DA(M)
if (!cur) log "[DefocusFace]get ZpdDensityInfo fail" (0xE027E1); return
sel = vtbl[c+8][+0xC](cur, M+0x50)
if (!sel) log "Mario Detect Not available" (0x27D030); return
if (vtbl[c+8][+0x10](sel,&idx) != 1) return
if (vtbl[c+4][+0xC](idx) == 0) log "Mario Detect Not available"; return
if (vtbl[c+4][+0x10](idx) == 1) {           ; 0x27CEDE
    log "isMovieLockOn" (0x27D058)          ; 0x27CEE6
    if (0x27D074(...)==1) { 0x27D1F0(c); return; }
    log "Fail to select priority Face in Movie lock-on" (0xE02806)
} else if (M+0x275 != 0) {                  ; 0x27CF56
    log "isMovieAfAssist" (0xE02841)
    if (0x27D3A0(...)==1) { 0x27D1F0(c); return; }
    log "Fail to select priority Face in Movie Af Assist" (0xE0285E); M+0x43A8=0
} else {
    log "NotMovieLockon not movie af assist" (0xE0289B); M+0x43A8=1
}
```

> **“Mario Detect Not available”只在一条路径出现**：`0x27CED0` 的 `vtbl[c+4][+0xC](idx) == 0` 跳到 `0x27CF42` 打印；更早的 `vtbl[c+8][+0xC]` 失败打印的是 `[DefocusFace]get ZpdDensityInfo fail`（`0x27CF1E`）。◆

### 5.3 `current top` / `select_top` / `PreTopFaceID`

**(a) `0x27D074` movie lock-on / priority top（◆）**

```text
0027d092  movw r1,#0x3b4c
0027d096  ldrb r0,[r0,r1]          ; M+0x3B4C != 0
0027d09a  ldrb.w r0,[r6,#0x25]
0027d09e  subs r0,#1
0027d0a2  cmp r0,#1                ; (track_state-1) <= 1  ⇔ 1 或 2
0027d0ac  adr r1,#0xdc             ; "current top is tracking Face id:%d"
0027d16c  ldr r0,[r6,#4]
0027d16e  str r0,[r4,#0x10]        ; c+0x10 = faceID
0027d170  strb r5,[r4,#0xc]        ; c+0xC = 1
```

- **当前 top 已在跟踪（+0x25∈{1,2}）且 `M+0x3B4C` 门开 → 直接保持，不做重选。** ◆
- 否则取 `pre = get_pre_top_face(c)`（`0x27D4D4`）；`pre && pre+0x4D3` 才进入 lock-on 判据。◆
- **`PreFaceIsInLockOnRange` 的完整判据**（`0x27D10C-0x27D148`）：

```c
if ((M+0x26C != 0) || (pre+0x4A4 != 0)) {      // 0x27D10E-0x27D11A
    if (M+0x264 == 0) {                        // 0x27D120
        if (vtbl[c+4][+0x20](&min_df, pack) != 1) goto fallback;
    }
    log("PreFaceIsInLockOnRange id:%d min_df:%d", pre+4, min_df);  // 0x27D14C
    c+0x10 = pre+4; c+0xC = 1; return 1;
}
```

**(b) `0x27D4D4` PreTopFace（◆）**

```text
0027d4de  ldr.w r5,[r0,#0x4c0]     ; 链表头
0027d4e4  ldr r1,[r5,#8]           ; node->face
0027d4e6  ldrb.w r2,[r1,#0x4a2]
0027d4ea  cbz r2,next
0027d4ec  ldrb.w r0,[r1,#0x24]
0027d4f0  bl #0x74153e             ; 状态筛选
0027d506  ... "PreTopFaceID:%d"    ; 0x27D52C
```

**(c) `0x27D1F0` curr_top/select_top 对齐（◆）**

```text
if (c+0xC == 0) return
cur = sub_73C0DA(M); if (!cur) return
if (cur+4 == c+0x10) { log "curr_top = select_top FaceID:%d"; return; }  ; 0x27D370
// 链表找 faceID==c+0x10 且 sub_74153E(face+0x24)!=0
log "curr_top:%d select_top:%d"                                          ; 0x27D348
if (M+0x4C8 >= 8) {                                                      ; 0x27D294
    // (face-(M+0x4D8))/0x550 → M+0x2F58[idx]=0 清 priority 槽
    sub_73C112(&M+0x4C4);
}
unlink(node); M+0x4C8--; sub_717222(M+0x4CC,node)
```

**0x550 的除法证据**（`0x27D2C0-0x27D2D4`）：`cmp r1,#0x2530`（=7×0x550，上界）；`umull r1,r2,r1,0xC0C0C0C1; add r1,r0,r2,lsr#10`。`0xC0C0C0C1/2^32 ≈ 0.75294`，`>>10` 后 ≈ `/1360.1` ⇒ **步长 0x550**。◆

### 5.4 `Min reliable DF` vs `Min Average DF`（差别）

| 维度 | Min reliable DF `0x27D668` | Min Average DF `0x27D748` |
|---|---|---|
| 入口 | `Af Select Valid`（`0x27D54C`） | `Af Assit Running`（`0x27D3A0`） |
| 阈值来源 | `sub_7383AA()` / `sub_73839C()` 两个动态阈值 | `sub_738356()` 一个系数 k |
| 主过滤 | `num_reliable(+0x28)`：低于阈值时要求 `+0x14 != 0`；否则要求 `(+0x30<<8) >= k*num_reliable` | `(+0x2C<<8) >= k*(+0x24)` 且 `+0x00 != 0` |
| 比较键 | `+0x18`（min_df），**越小越优先** | `avg = +0x38 / +0x2C`（`udiv`），**越小越优先**；分母 0 → `0xFFFFFFFF` |
| 输出 | `c+0x10 = faceID@+4`，`c+0xC=1` | 同左 |
| 日志 | `Min reliable DF FaceID:%d min_df:%d` | `Min Average DF FaceID:%d min_ave_df:%d` |

> 两者都是 **8 项循环、faceID 输出**；`reliable` 看“可靠计数”，`average` 看“锁定计数的平均 defocus”。◆
> 11d 的“两套准则”结论成立；本文补齐了**具体门限算式**。◆

### 5.5 movie lock-on 与 8 槽 priority

- 电影锁定分支由 `vtbl[c+4][+0x10](idx) == 1` 选出（`0x27CEDE`）；进入后打印 `isMovieLockOn`，再走 `0x27D074`。◆
- 电影 AF 辅助由 `M+0x275 != 0` 选出，打印 `isMovieAfAssist`，走 `0x27D3A0`（min average）。◆
- 8 槽：`M+0x2F58[0..7]`（`0x2845E0`）；记录池 `M+0x4D8 + slot*0x550`；满 8 时清槽（`0x284608-0x28462A`）。◆
- 链表：`M+0x4C0` 哨兵、节点 `{next@0, prev@4, face*@8}`、计数 `M+0x4C8`。◆

---

## 6. 必答 4：AF 区重叠/扩展

### 6.1 `ExpandJudgeAfareaOverlapArea`（`0x2844BC`，◆）

```text
002844ce  ldrh.w sl,[r8,#0x1be]     ; w2
002844d2  ldrh.w fp,[sb,#8]         ; a+8
002844d6  ldrh.w r5,[r8,#0x1c0]     ; h2
002844da  ldrh.w r4,[sb,#0xa]       ; a+0xA
002844e2  mul r0,r5,r4 ; lsrs r1,r0,#4   ; m0 = (h2 * a[+0xA]) >> 4
002844e8  mul r0,sl,fp; lsrs r0,r0,#4    ; m1 = (w2 * a[+0x8]) >> 4
002844ee  cmp r6,#2 ; beq case2
002844f2  cmp r6,#1 ; beq case1
002844f6  cbnz r6, default
case0:
002844f8  ldrh r2,[sb,#4] ; subs r2,r2,r0 ; [sp+4]=r2   ; x0 -= m0
00284502  [sp+6]=a[+6]                                  ; y0 不变
0028450a  r0 = a[+8] + 2*m0 ; [sp+8]=r0                 ; x1 += 2*m0
00284516  r0 = a[+0xA] + m1 ; [sp+0xA]=r0               ; y1 += m1
case1:
0028452a  [sp+4]=a[+4]                                  ; x0 不变
00284536  a[+6] - m0 → y0
00284540  a[+8] + m1 → x1
0028454a  a[+0xA] + 2*m0 → y1
case2:
00284522  a[+4] - m1 → x0
0028452e  y0 = a[+6] - m0
0028453c  x1 = a[+8] + m1
00284546  y1 = a[+0xA] + 2*m0
default:
00284554  movw r1,#0x3093 ; movt r1,#0xe0    ; 文件串
00284558  adr r2,#0x40                        ; "ExpandJudgeAfareaOverlapArea angle:%d"
0028455a  movw r0,#0x2e9
0028455e  mov r3,r6
00284564  bl #0x738f1e                        ; 非法 angle
00284570  ... ldrh r1,[r8,#0x18]; ldrh r2,[r8,#0x1a]
0028457c  bl #0x736c2c                         ; 重叠判定
```

- **angle ∈ {0,1,2}**，其它值走错误日志；`angle` 是**扩展方向**（左/右/上?，◇）。◆
- 扩展量是**非对称的**：每种方向把一条边扩 `m`、对边扩 `2m`，另一轴扩另一侧的 `m`。公式已逐条列出，**不编造语义**。◆
- 最后调 `0x736C2C(expanded_rect, d+0x18, d+0x1A, a)` 做重叠判定。◆

### 6.2 `BeforeExpandLockon / AfterExpandLockon defocus_th`（`0x2854DC`，◆）

```text
002854e8  ldr r0,[r1,#0x18]         ; th_lo
002854ee  ldr r1,[r1,#0x20]         ; th_hi
002854f0  subs r4,r1,r0             ; th = th_hi - th_lo
002854f2  cmp r3,#1
002854f6  it eq ; ldrbeq r0,[sb,#0x11]; muleq r0,r4,r0; asreq r4,r0,#8
                                    ; mode1: th = th * ctx[+0x11] >> 8
00285516  bl #0x738fca              ; "BeforeExpandLockon defocus_th %d"
00285520  bl #0x72654e              ; 缩放因子
00285524  muls r4,r0,r4
0028552e  lsrs r0,r4,#4
0028552e  ... "AfterExpandLockon defocus_th:%d"
0028553c  r0=[r5,#0x18]
00285540  r3 = r0 + (r4>>4)         ; hi
00285548  r2 = r0 - (r4>>4)         ; lo
00285562  bl #0x738fca              ; 第三条日志（含 hi/lo）
```

逐区统计（`0x2855A2-0x285670`）：

```text
r5 = 0xDB4                         ; 877 个源区（0xDB4/4）
r2 = [desc+0x2c]                   ; s16 (x,y) 对，stride 4
if (x>=0 && y>=0 && 2*(a8+a4) >= 2x >= 2*a4 && 2*(aA+a6) >= 2y >= 2*a6)
    out+0x18++
    t = [desc+0x14 + i*8]
    if (!(t & 0x8000)) {
        out+0x04++
        if ((t & 0x90DF) == 0x10) { out+0x00++; if (lo<=df<=hi) out+0x08++; }
        if ((t & 0x90CF) == 0) {
            if (df > hi) { out+0x10++; out+0x0C++; }
            if (df < lo)  { out+0x0C++; }
        }
    }
```

**阈值链**：`th_hi/th_lo`（descriptor `+0x18/+0x20`）→ mode1 乘 `ctx+0x11/256` → 再乘 `sub_72654E()/16` → 围绕 `+0x18` 形成 `[lo,hi]` → 逐区计数。◆
**877 = 0xDB4/4** 与 `zpd_max=0x36D` 不同：前者是“源区对”上限（也是 876+1），后者是区号上限；两者**不能混用**。◆

---

## 7. 必答 5：DefocusKeypoint

### 7.1 模块与入口

- 文件串 `0xE06268 = "process/post/priority_defocus_keypoint_selector.cpp"`。◆
- 顶层 `0x2A09C0`；选择器 `0x2A0C68`；精选 `0x2A1360`（○ 未展开）。◆/○

### 7.2 输入（◆ 偏移）

| 输入 | 位置 | 说明 |
|---|---|---|
| keypoint 结果 | `k+0x1C` | 为 0 → `[DefocusKeypoint]get getLcZpdResultInfo fail` |
| keypoint/眼区矩形 | `k+0x70..+0x76` | 4×u16（x0,y0,x1,y1），后续各 `>>1` |
| 接口 A | `c+4` | 虚表 `+0xC/+0x1C/+0x20` |
| 接口 B | `c+0xC` | 虚表 `+0xC/+0x10/+0x1C` |
| 接口 C | `c+0x10` | 虚表 `+0xC/+0x10` |
| 全局对象 | `sub_74AFDC()` | `+0xF4/+0xF8` 必须都返回 1；字段 `+0x1C/+0x20`（u16）、`+0x24`、`+0xEC`、`+0x14` |

### 7.3 输出/控制流（◆ 控制流 / ◇ 语义）

```text
0x2A09C0:
  k+0x1C == 0 → "getLcZpdResultInfo fail"; return 0
  o=sub_74AFDC(); o[+0xF4]!=1 or o[+0xF8]!=1 → return 0
  打包 o 的 +0x1C/+0x20（拼 u16）、+0x24、+0xEC、+0x14
  vtbl[c+0x10][+0xC] == 0 → "Mario Detect Not available"; return 0
  vtbl[c+0x10][+0x10] != 1 → return 0
  log "isMovieAfAssist" (0x2A0C44)
  return 0x2A0C68(c, ..., k, ...)

0x2A0C68:
  if (mode == 0) { vtbl[c+0xC][+0x1C](&tmp,...); return 0x2A1360(...); }
  建 0x3C 统计 s；sub_2A0F74(...,&s)
  rect = {k+0x70,k+0x72,k+0x74,k+0x76}
  sub_74E768(&s,&rect,...)
  rect.x0>>=1; rect.y0>>=1; rect.x1>>=1; rect.y1>>=1
  log "PreFaceIsInLockOnRange num:%d in-range:%s" (0x2A0E1C)
  if (in_range) return 1
  if (num==0) ...
  vtbl[c+0xC][+0x1C](&tmp,...)
  return 0x2A1360(...)
```

- 与 DefocusFace **同构**：三个接口 + `Mario Detect Not available` + `isMovieAfAssist`/`isMovieLockOn` + `PreFaceIsInLockOnRange`。◆
- `PreFaceIsInLockOnRange num:%d in-range:%s` 的 `%s` 由 `cmp r5,#0` 选 `"true"/"false"`（`0x2A0D56-0x2A0D66`）。◆
- `0x2A1360` 是 keypoint 精选（输入 `(this,desc,sl,sb,num,&stat)`），本次未逐指令展开 ⇒ 具体评分/权重 **○**。

---

## 8. 必答 6：选择算法伪代码（摘要）

> 完整 10 段伪代码见 **`data/cp_af_pseudocode.md`**（P1–P10，每段标函数/地址）。这里给主链：

```c
// 每帧：0x27DFB0 → 0x27BA3C → 0x27BD30
set_afarea(mgr, src, area, rects, n, x);
for (i = 0; i < mgr->+0x474; i++)
    out[i] = pick_min_defocus(mgr);              // 0x27BBE8

s32 pick_min_defocus(Ctx *c) {                   // §P3
    n = min(u16[c->+0x468 + 0x10], 0x36D);
    best = 0xFFFF8000;
    for (i = 0; i < n; i++) {
        if (!byte[0x10C86B8 + i]) continue;      // 全局使能
        if (sub_714F3A(c->+0x464, i) != 1) continue;
        ci = byte[c->+0xF0 + i];                 // ★ 区→候选
        if (ci >= byte[c->+0x478 + 1]) continue;
        if (*(u32*)(c + ci*0x10 + 4) != 1) continue;
        B = (SourceArea*)(*(u32*)(c->+0x46C + 4) + i*0x20);
        if ((B->type & 0x90DF) != 0x10) continue;
        if (best < B->defocus) continue;         // signed min
        best = B->defocus;
    }
    return (best == 0xFFFF8000) ? 0x8000 : best;
}

// 人脸：0x27CDDC 分派 → 0x27D074 / 0x27D3A0 / 0x27D54C
if (cur && M+0x3B4C && track_state(cur) ∈ {1,2})
    keep(cur);                                   // 0x27D074 快路径
else if (pre = get_pre_top_face())               // 0x27D4D4
    if (pre+0x4D3 && (M+0x26C || pre+0x4A4) && (M+0x264 || query_min_df()==1))
        keep(pre);                               // PreFaceIsInLockOnRange
    else pick_min_reliable_df(stats8);           // 0x27D668
else if (movie_lockon) pick_min_reliable_df(stats8);
else if (M+0x275)      pick_min_average_df(stats8);  // 0x27D748
commit_top();                                    // 0x27D1F0
```

**结论**：Sony 的选择不是“单一分数排序”，而是 **“先资格/可靠性过滤 → 再按 defocus 最小（或平均最小）→ 再由 top/前 top 状态保持/切换”** 的三段式。◆

---

## 9. 必答 7：与松下 13×5 / 6 槽 / 41×19 的对照

> 松下侧地址引自 480/481/11b/11d（本项目既有结论），本文不重新反汇编松下；对照为 ◇。

| 维度 | Sony CPAPP-B | 松下（S5M2X） | 对应/可借鉴 |
|---|---|---|---|
| 区/点空间 | 候选矩形 A（≤N，16 B）+ ZPD 源区 B（≤876，0x20 B）+ 区→候选映射 `mgr+0xF0` | 13×5 直方图（`0x391E30`）→ 点（`0x395020`）；41×19 相位资格（`0x388100`，779 格） | **Sony 是“两层区 + 显式映射”，松下是“单层网格 + 格→点”**；可在 `0x395020` 前保留 **top-N 格 + defocus/置信**，等价于 A/B 分层 |
| 6 槽 | 8 槽 priority（`mgr+0x2F58`）+ 链表（`mgr+0x4C0`） | 6 槽区表 `0x115C0CA98 + cur*0x3CC`（`cur=ctx+0x8E`） | **都是“少量具名槽 + 当前索引”**；Sony 的槽是**人脸/目标**，松下的槽是**AF 区类型**，语义不同，不能直接互搬 |
| 可靠性 | 0x3C 统计：`num_no_err/num_reliable/num_lockon/sum_df/sum_df_abs`；两套门槛 | 未见同名结构；松下用 `0x388100` 的资格 + 直方图分数 | **最值得借鉴**：把“可靠性计数 + 比例门”作为 defocus 之外的**第二维**，抑制低置信区 |
| 优先级 | 当前 top（`+0x25∈{1,2}`）保持；pre-top 在 lock-on range 保持；否则 min DF | 单一“最小 defocus/分数”选格，失败下一帧重判（10b §2.1） | **可借鉴“保持”**：给松下加 2 bit 状态（current/prev），命中就保持 N 帧，避免逐帧跳格 |
| 电影锁定 | `isMovieLockOn` / `isMovieAfAssist` 两条显式分支；AF 辅助走 **min average** | 视频/静态共用一套 AF 选格；无 movie lock-on 分支 | **可借鉴“视频用平均、静态用最小”**：视频下用 `sum/num` 平滑，静态用单点 min |
| 扩展/重叠 | `ExpandJudgeAfareaOverlapArea`：angle 0/1/2，非对称扩展（m、2m），再判重叠 | 区矩形在 6 槽内（`+0x340..+0x346`）；未见按 angle 的非对称扩展 | **可借鉴“按方向扩展再判重叠”**，用于目标贴边/出框 |
| 阈值链 | `Before/AfterExpandLockon defocus_th`：`(hi-lo)` → `×ctx[+0x11]/256` → `×scale/16` → `[lo,hi]` | 光圈门 `0x374450`（F 值→PDAF 开关）；无同类“defocus 带”展开 | 两者都是“**先算门限再判资格**”；Sony 的门限是**动态带**，松下是**固定光圈门**，可并存 |
| 眼/关键点 | `priority_defocus_keypoint_selector.cpp`：keypoint 矩形 `+0x70..+0x76`，坐标减半，`PreFaceIsInLockOnRange num/in-range` | PFID 眼位（485/11b）；无独立 keypoint 选择器 | **可借鉴“眼区矩形独立选择 + 坐标减半”**，但 Sony 的具体评分 ○ |
| 数量语义 | 876（源区）/ 8（人脸槽）/ 0x114（记录） | 13×5=65 / 41×19=779 / 6 槽 | **876 与 779 不是同一量纲**，不能直接对齐（○） |

**三条最小可借鉴（按收益排序）**：
1. **可靠性第二维**：在松下 `0x395020` 选格时，除 defocus/分数外增加“该格有效样本数/锁定数”比例门（Sony `num_reliable`/`num_lockon` 同构）。◇
2. **top 保持**：加 2 bit 状态 + `pre_top`，命中 lock-on 条件就保持，避免 13×5 单格跳变。◇
3. **视频平均/静态最小**：视频用 `sum/num_lockon`，静态用 min，分别对应 Sony 的 `Min Average DF` / `Min reliable DF`。◇

---

## 10. 未决与可验证方法（只读/离线）

| # | 未决 | 现状 | 怎么验 |
|---|---|---|---|
| 1 | `mgr+0xF0` 映射表由谁写 | 只证 `0x27BA3C` 清零 | 找写 `mgr+0xF0` 的循环（可能在 `0x27BAE0/0x27BB64` 附近或 AF 上游） |
| 2 | `0x10C86B8` 全局掩码由谁写 | 只证读 | 搜该地址的 `strb`；或运行时 dump |
| 3 | 候选矩形 A 的坐标单位 | `%3u` | 追 `0x27BA3C` 的 4 个入参来源（`0x715268/0x71528C/0x7152A0`） |
| 4 | `SetDefocusAddrValue` 输出 0x114 记录的消费者 | vtable-only | 查 vtable `0xC18870` 的构造者/调用者（`movw/movt` 或类型信息） |
| 5 | `0x2A1360` 的 keypoint 评分 | 未展开 | 反汇编 `0x2A1360`，看是否同样是 `min avg/ min reliable` |
| 6 | `736C2C` 的重叠判定公式 | 只知调用 | 反汇编 `0x736C2C`（矩形交/并/面积比） |
| 7 | `<DefocusKeypoint>` 的 `in-range` 具体量纲 | 只知 `num` 与 bool | 看 `0x2A0F74` 与 `0x74E768` 的返回 |

---

## 附录 A · 地址速查（VA / file）

| VA | file | 名称 |
|---|---|---|
| `0x2798F4` | `0x1718F4` | `[TRK]` defocus 地址设置（SetDefocusAddrValue ×3 / SetWorkOutDefocusAddr ×3） |
| `0x27BA3C` | `0x173A3C` | AFarea 缓存 |
| `0x27BBE8` | `0x173BE8` | min defocus + 区→候选映射 |
| `0x27BD30` | `0x173D30` | 候选矩形遍历 |
| `0x27CA98` | `0x174A98` | DefocusInfoTranslator |
| `0x27CBB0` | `0x174BB0` | select_area / Not Select Point |
| `0x27CC6C` | `0x174C6C` | 8×0x3C 统计打印 |
| `0x27CDDC` | `0x174DDC` | DefocusFace 主分派 |
| `0x27D074` | `0x175074` | movie lock-on top |
| `0x27D1F0` | `0x1751F0` | curr_top/select_top 对齐 |
| `0x27D3A0` | `0x1753A0` | AF assist（min average） |
| `0x27D4D4` | `0x1754D4` | PreTopFace |
| `0x27D54C` | `0x17554C` | Af Select Valid（min reliable） |
| `0x27D668` | `0x175668` | Min reliable DF |
| `0x27D748` | `0x175748` | Min Average DF |
| `0x2844BC` | `0x17C4BC` | ExpandJudgeAfareaOverlapArea |
| `0x2845C4` | `0x17C5C4` | 8 槽 priority / add priority face |
| `0x2854DC` | `0x17D4DC` | Before/AfterExpandLockon defocus_th |
| `0x2A09C0` | `0x1989C0` | DefocusKeypoint 顶层 |
| `0x2A0C68` | `0x198C68` | DefocusKeypoint 选择 |
| `0x2A1360` | `0x19A360` | keypoint 精选（○） |
| `0x27DFB0` | `0x175FB0` | 每帧 AF 入口 |

## 附录 B · 证据索引（本地）

| 证据 | 路径 |
|---|---|
| AF 串（file offset → 串） | `462-data/02-partitions/evidence/cp_strings_all_custom.txt` |
| 官方/魔改镜像 | `.../evidence/cp_official_CPAPP-B.BIN`、`cp_custom_CPAPP-B.BIN` |
| focus 注入 5 点（VA 复核） | `.../evidence/rtos_af_focus_inject.json` |
| 启动/注入反汇编 | `.../evidence/rtos_af_boot_disasm.txt` |
| 本次脚本 | `AI识别全景/drafts/12a/cpaf.py`、`ptrfind.py`、`movwt.py` |
| 本次反汇编片段 | `AI识别全景/drafts/12a/f_*.txt`、`xref1.txt` |

### 复核命令（本地，只读）

```powershell
$py = ".venv/Scripts/python.exe"
& $py "analysis\AI识别全景\drafts\12a\cpaf.py" xref
& $py "analysis\AI识别全景\drafts\12a\cpaf.py" range 27D668 27D748
& $py "analysis\AI识别全景\drafts\12a\cpaf.py" range 2844BC 2845C4
```

---

*本文完。一句话：**Sony CP 侧 AF 是“区/源区两层 + 可靠性/平均两套判据 + top/前 top 保持 + 电影锁定三态”的显式状态机；最该学的是可靠性门与保持逻辑，不是某个公式。***
