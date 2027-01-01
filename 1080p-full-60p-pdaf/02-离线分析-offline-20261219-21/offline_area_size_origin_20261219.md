# round11 · 「录制宽 4164」从哪来 —— `area.size[4]` / LHSIZE 的来源与写者

> 2026-12-19 21:0x–21:3x｜子代理 `area-size-origin`｜**只读离线**（未连相机、未跑 QEMU/Unicorn、未写任何字节）；**只写本文件**。
> 读：`work/compress_pr_app.bin` V2.7（sha256 前 16 `75a4946f2b762f0b`，36,160,000 B，capstone 5.0.7）；前序 `offline_c1_bigcfg_verify_20261219`、`offline_e1b_record_width_fix_20261219`、`offline_e1_sdm13_window_enlarge_20261219`、`evf_ce_imgpipe`、`evf_lefthalf_fix`、`evf_upstream_3042`。
> 口径同 c1：**文中 `0x10100E0` 这类是 app file 偏移**，VA = file + `0x1_1CA36000`（例如 file `0x10100E0` → VA `0x1_1DA360E0`）；`0x4_…` 是 PA。◆ 直读/逐指令｜◇ 强推断｜○ 未证｜✗ 已证伪。

---

## 0. 裁决（先写）

1. **◆ `area` 是什么、长什么样。** VA `0x1_1EAF3120`（file `0x20BD120`，PA `0x4_1EAF3120`，0x20 B），紧挨字符串 `"tg_sub_task.c"`（`0x1_1EAF3110`）⇒ **tg_sub_task 模块的 CE/LVDS「输入窗」块**：
   - `+0x00` `u32 enable[4]`：每 ch 的使能，**只许 0/1**（校验 `0x1011fd4..0x1011fe8`：`ldr w2,[x1,x0,lsl#2]; cmp w2,#1; b.hi fail`）；
   - `+0x10` `u16 pos[4]`；`+0x18` `u16 size[4]`；
   - 静态模板 **enable=0、pos=0、size={16,16,16,16}**（`0x20BD130` 全 0；`0x20BD138` = `10 00 10 00 10 00 10 00`）。
   - **24 个 CE desc（file `0x20C44B0`，stride 0x28，VA `0x1_1EAFA4B0`）的 `+0x20` 全指它**（24 个字面量在 `0x20C44D0 + i*0x28`；SDM13 的 desc 是 **#22**，file `0x20C4820`，其 area 指针槽 `0x20C4840`），另 `+0x18` 同指共用块 `0x1_1EAF3140`。**所有模式共用同一个 area ⇒ 它不是按模式模板，是「当前模式的运行期窗」**。
2. **◆ 读链逐指令（已复核，与 c1 §2.3 一致）：** `0x10100E0`（LVDS init，type=0）的 `ch=0..3` 循环里
   - `0x101036c` `ldr x0,[x19,#0x20]` → area；`ldr w0,[x0,w21,sxtw#2]` → `enable[ch]`；`cmp w0,#0` → `csel w0,wzr,w22,eq`（转 0/1）→ `str w0,[sp,#0x60]` = **bigcfg 0x2c 块副本的 `+0x0c`** → `bl 0xac1040(ch,块)`（area.enable 就是这块的使能位）；
   - `0x1010390–0x10103a4`：`area + ch*2` 取 **`size[ch]`(+0x18) → w2、`pos[ch]`(+0x10) → w1**，`w0=ch → bl 0xac1570`;
   - `0xac1570(ch,pos,size)` 只做边界检查（`ch≤3`、`pos≤0x3fff`、`size≤0x3fff`，`0xac15e0/0xac1648`）→ `0x10931a0(ch,pos,size)` → `x0 = 0x16000C00 + ch*0x200` → `0x1087950`；
   - `0x1087950`：`bfxil w4,w1,#0,#0xe` → `str w4,[x0,#0x54]` = **LHSADD**；`bfxil w3,w2,#0,#0xe` → `str w3,[x0,#0x58]` = **LHSIZE**。**14-bit 截断。**
   ⇒ **LHSIZE ≡ area.size[ch]，LHSADD ≡ area.pos[ch]，一个 u16 对一个 ch 直落**。这个 area 还被 type1/type3 init 的 expander（`0x100d7d0`，调用点 `0x10114bc/0x10114f0`；`0x100d8d0`，`0x1012bdc/0x101308c`）整组拷走（`x2+0x16/+0x18`）⇒ 它是**所有 CE init 类型共用的输入窗**，不专属于 LVDS。
3. **◆ `ch` 是 0..3，共 4 路 CE/LVDS 通道**（`0x1010428 cmp x21,#4`、`0x101042c b.ne`；同 ch 同时索引 bigcfg 的 0x2c 块、area 的 enable/pos/size、LVDS 页 `0x16000C00+ch*0x200`）。**不是 4 plane / 4 phase**：E1-B 是 h=1（SDM13 +0x24=1），无 4-phase 语义；「4 = 4 条 LVDS/CE 通道」为 ◇，通道↔物理 lane 的映射 ○。
4. **◇ 写者：静态定位不到「直接写」的指令；唯一句柄 = desc+0x20，需先 live 读一处指针。**
   - 全镜像扫 ADRP：315,006 条 adrp / 11,143 个页，**没有任何一条指向 area 页 `0x1_1EAF3000`**（也没有指 `0x1_1EAF4000`）；
   - 8 字节字面量 `0x1_1EAF3120` 全镜像 **只有那 24 个 desc+0x20 槽**，无第二处；
   - 2548 处 `ldr xN,[xM,#0x20]`（非 sp）扫描后：所有把该指针用于 `+0x18/+0x10` 的站点**全是读**（`0x10100E0`、`0x100d7d0`、`0x100d8d0`、`0x1011fc8`、`0x1012098`），**没扫到写**；4 次循环写 u16[]+u32[] 的候选也没命中。
   - 而且 CE init 的 desc 传入前是**从 DRAM 的 shared A 拷贝来的**：`0x97cf90`（plan landing）在 `0x97d060–0x97d080` 把 `x20+0x80..+0xa0` 的 **0x28 B 写到 `0x4_172C8CC0`**（= 运行时 desc：class/bigcfg/0x1EAF3140/**area**），`0x97d084` 起再拷 0x4c 到 `0x4_172C8CF0`；之后的 CE apply（`0x97d824`、`0x97da98` 等）把 `0x172C8CC0` 的 0x4c 拷到栈 desc 再调 `0x1013a90/0x1014200` → dispatcher `0x1013950` → `0x10100E0`。**所以 `desc+0x20` 这个 area 指针的运行时值 = `x20+0xa0`（plan/desc 记录）**。
   - ⇒ **必须先读 `0x4_172C8CC0+0x20`**：若 = `0x1_1EAF3120`（期望）→ area 活的就是那块静态模板（读 `0x4_1EAF3120` 即可判 4164）；若 ≠ → 读它指的新地址（可能是 plan 现算的 per-mode 窗）。
5. **◆ 「4164」的数值身份：它就是 SDM13 的旧 `H_win`（`+0x14`），不是旧 `Hact`**（旧 Hact=4160）。E1-B 的 19 条 u16 补丁把 SDM13 的 **Hwin 4164→6084、Hact 4160→6064、Htot 4184→6104** 全改了（`offline_e1_sdm13_window_enlarge` §5.2）⇒ **E1-B 后 SDM13 body 里已没有 4164/4160**（stock 里只有 +0x14 / +0x3e 这两处是，均已被改）。所以：
   - 若 live `area.size=4164` ⇒ 它**不是**当前 SDM 现场（现场 Hwin=6084、Hact=6064 都对不上）⇒ 是**旧 Hwin 快照/未跟 E1-B 的副本**，或来自一张独立的行表（`resmap` 里 eSM30 的 Hwin 全 4164 是同一数值的另一份，E1 报告 §4.1）。
   - **注意口径**：lead 说「SDM13 Hact=6064，若读 SDM 应为 6064」——按数值身份更可能读的是 **Hwin（应为 6084）**而不是 Hact；4164=Hwin 恰好相等（stock 4164），Hact 旧值是 4160（差 4）⇒ 若要修，首选 **6084**（=Hwin，和 stock 的 `size=4164=Hwin` 同构），**6064 是次选**。两者差 20，可用 live `area.size` 是 4164 还是 4160 来反推它跟 Hwin 还是 Hact（若读到 4160 → 它读 Hact，则新值应 6064）。
6. **◇ 「图像区域=APS-C」状态给 4164」没有代码证据。** `0x06000015=0x1002` 目前唯一已证读点是 PUB `0x8AE9D0`（只跳过 `0x886E60` 的 off 修正，不改 W/H）；**没有找到 →area.size / →LHSIZE 的读点**。`+0x44/+0x46`（crop 字段）与 SDM10-A 同值 12/20 未动。**该假设 1.5 / 10（○），低于「旧 Hwin 快照」。**
7. **结论打分**：`area→LHSIZE` 读链 **◆ 成立（7/10 直接性）**；「area.size 现场=4164」**○ 未读（若读到即真凶）**；「4164=旧 SDM13 Hwin 快照 / 独立表」**◇ 4/10**；「APS-C 菜单态→4164」**1.5/10**；bigcfg H_total **1.5/10（已否，勿投）**。**下一步唯一 0 成本只读：`0x4_172C8CC0+0x20` → `0x4_1EAF3120` → `0x4_16000C58(+ch*0x200)` 三连读。**

---

## 1. `area` 结构 + desc 表（◆，直读）

| 字段 | VA | file | 静态值 | 读点 |
|---|---|---:|---|---|
| enable[4] u32 | `0x1_1EAF3120` | `0x20BD120` | 0×4 | `0x101036c`（→bigcfg blk+0xc）；`0x1011fc8/0x1012098`（0/1 校验） |
| pos[4] u16 | `0x1_1EAF3130` | `0x20BD130` | 0×4 | `0x101039c` `ldrh w1,[x0,#0x10]` → LHSADD |
| size[4] u16 | `0x1_1EAF3138` | `0x20BD138` | `0x0010`×4 | `0x1010398` `ldrh w2,[x0,#0x18]` → LHSIZE |
| 邻块 | `0x1_1EAF3140` | `0x20BD140` | 0x60B 零头 + `0xffff…`；`0x1EAF31A0` 起 4×0x30 记录 | desc+0x18；`0x100d860` 读其 enable[]；记录内 `0x17700/0x4d0/…`（TG 时基值，语义 ○） |

- desc（file `0x20C44B0` i=0..23，stride 0x28）：`{‥+0: class ptr; +8: 0; +0x10: bigcfg; +0x18: 0x1EAF3140; +0x20: 0x1EAF3120}`。desc 索引≠SDM id：**desc#22 → bigcfg slot22 = SDM13**（`0x20C4820`；+0x10=`0x1_0FA6F2D0`）；desc#19→slot19=SDM10；desc#4→slot4=SDM23。
- 另有一张 0xC0-stride 的运行表（file `0x20C3120`，VA `0x1_1EAF9120`，首条 `…0x64…` + desc 指针，`0x20C3128`→desc0）内嵌同构几何（`0x17C4/0x17D8`）——那是 mode/desc 关联表，不是 area。
- `0x1EAF3120` 是**全 24 desc 共用**的（24 个 8B 字面量）→ 写一次影响全部 mode，直到再次被写。

## 2. 0x1087950→LHSIZE 逐指令（◆）

```
0x101036c  ldr x0,[x19,#0x20]                 ; desc+0x20 = area
0x1010370  ldr w0,[x0,w21,sxtw #2]            ; enable[ch] (u32)
0x1010374  cmp w0,#0 ; 0x1010378 csel w0,wzr,w22,eq ; 0x101037c str w0,[sp,#0x60]  ; -> blk+0xC
0x1010384  bl 0xac1040                        ; 0xac1040(ch, blk): 拷 0x2c 到 shadow、应用 bigcfg 块
0x1010390  ldr x0,[x19,#0x20]
0x1010394  add x0,x0,x21,lsl #1
0x1010398  ldrh w2,[x0,#0x18]                 ; size[ch]
0x101039c  ldrh w1,[x0,#0x10]                 ; pos[ch]
0x10103a0  mov w0,w21
0x10103a4  bl 0xac1570                        ; (ch,pos,size)
0xac1570   ... ch<=3, pos<=0x3fff, size<=0x3fff ... 0xac16bc bl 0x10931a0
0x10931a0  x0 = ch<<9 + 0xc00 + [LVDS base]   ; = 0x16000C00 + ch*0x200
0x10931c8  b 0x1087950
0x1087950  bfxil w4,w1,#0,#0xe ; bfxil w3,w2,#0,#0xe
0x1087960  str w4,[x0,#0x54]  ; LHSADD  <- pos[ch]
0x1087964  str w3,[x0,#0x58]  ; LHSIZE  <- size[ch]
```
- **唯一** `0x1087950` 调用 = `0xac1570`←`0x10103a4`；`0xac1570` 调用者只有 `0x10103a4`（逐 BL 扫）。⇒ 只要 LVDS init 跑 ch 0..3，LHSIZE 就 = area.size[ch]。
- 「一行的有效像素数」：`LHSIZE` 名来自寄存器字典 `registers_clean.csv`（`0x16000C58+ch*0x200`）；它和 SDM `Hwin` 同域（stock 4164=Hwin、20=Hstart=pos）⇒ **「输入窗宽（像素）」◇ 成立**，「等不等同最终有效像素/含不含 pad」○（14-bit 截断）。
- 这是「输入窗」，不是最终 1920×1080 文件宽（`0x8AE474` W=Hact·h 已 6064 / PUB W=6064）⇒ 掉 4164 是「窗宽」不是「编码宽」。

## 3. 写者：搜了什么、没搜到什么（诚实）

| 搜法 | 结果 |
|---|---|
| ADRP→page `0x11EAF3000` | **0**（全 315,006 条 adrp 扫描）⇒ 无代码能用直接地址读写 area |
| 8B 字面量 `0x1_1EAF3120` | 只有 24 个 desc+0x20 槽 |
| `ldr xN,[xM,#0x20]`（2548 处）后 30 条内用该寄存器访 `+0x18/+0x10` | 269 个点：全部是读（0x10100E0 / 0x100d7d0 / 0x100d8d0 / 0x1011fc8 / 0x1012098…），**无 store** |
| 4×循环 strh lsl#1 + str lsl#2 的候选 | 未命中 area 写者 |
| 谁产生运行时 desc | ◆ `0x97cf90`（plan landing）从 `x20+0x80..+0xa0` 写 0x28 B 到 `0x4_172C8CC0`；`0x97d0a0` 起另拷 0x4c 到 `0x4_172C8CF0`；CE apply (`0x97d824`/`0x97da98`→`0x1013a90`/`0x1014200`→`0x1013950`→`0x10100E0`) 用的是 `0x172C8CC0` 的 0x4c 副本 ⇒ **`desc+0x20` = `x20+0xa0`** |
| x20 是谁 | ◇ plan/desc 记录（由 `0x978000` 包装 → `x6` 参数向上传；`0x97c4c0` 在 `0x97d01c` 被同一函数调用建 plan，planB=`0x1_0FA66BB8`）。`x20+0x80` 起是 desc 5 qword 组，**+0xa0 = area 指针** |

⇒ **结论**：app 里**没有对 area 的直址写**；写者只能从 `desc+0x20` 这个句柄进（或从另一核/其它模块经共享内存进，○）。因此**先 live 读 `0x4_172C8CC0+0x20`（area 指针）** 比盲读 `0x4_1EAF3120` 更保险：
- = `0x11EAF3120` → 读 `0x4_1EAF3120`（enable/pos/size）判 4164；若=4164，则**改写它**（见 §5）。
- ≠ → 说明 plan 换了新窗（可能 per-mode 动态），读该指针指向结构同理。
- 也可顺带读 `0x4_172C8CC0+0x10`（bigcfg 指针，应=slot22 `0x1_0FA6F2D0`）验证 desc 是谁。

## 4. 「4164 持有者」live 读表（按优先；只读）

| # | 面 | 地址 | 期望（E1-B 后） | 若=4164 的含义 |
|---:|---|---|---|---|
| 1 | **desc(shared A) 的 area 指针** | `0x4_172C8CC0+0x20` | `0x1_1EAF3120` | 先确认 area 是不是这块（必读） |
| 2 | **CE area** | `0x4_1EAF3120`（20B：+0 enable×4、+0x10 pos×4、+0x18 size×4） | 若跟 SDM：pos=20、size=6084（Hwin）或 6064（Hact） | **若 size=4164 / pos=20 → 真凶=area**（且 4164=旧 Hwin） |
| 3 | **LHSIZE/LHSADD** | `0x4_16000C58/54 + ch*0x200`（ch0..3） | 6064/6084、20 | 直接证实 LHSIZE 落 4164 |
| 4 | CE imgpipe 源窗 | entry=`0x4_17875938+idx*0x2D0`；`img_in` +0x30..3F（w≈+0x38）；`global_in` +0x84；`global_out` +0x94；`strip_info_r.h_pix[0]` **+0xA8**；`strip_info_w.h_pix[0]` **+0xE8**；strip_num +0x138 | 源 6064/6084 | 若=4164 → 上游传播链的 4164 副本 |
| 5 | SEN LDIV | `ctx=[SEN entry+0x28]`：`ctx+0x3F8+i*0x78`；页 `0x4_16003000+ch*0x200`：IHW+0x10、OH[1]+0x64、OH[4]+0x70、**OHW[0]+0x80**、OVW+0xA0 | h1: IHW≈6088–92、OHW0≈6084 | 若 OHW0=4164 → LDIV 没跟 |
| 6 | begin_in 开关 | `0x4_0FAB2C88` → begin_in；`+0xB34` hmix、`+0xB38` strip_num | 0/1 | 旁证；不预期是宽 |
| 7 | planB | `0x4_0FA66BB8`（0x98）：key+0x14、Hwin 等；planA `0x1_0FA66A78`；descB `0x1_0FA66C70`（+0x18 Hwin、+0x1A Vstart、+0x1C Hstart−2、+0x1E Vwin−2） | 20/6084 / key=13 | 若 planB 还是 4164 → TG plan 没跟 |
| 8 | SDM13 现地 | `0x4_1EAFA1B4`=Hwin 应 `0x17c4`；`0x4_1EAFA1DE`=Hact 应 `0x17b0`；+0x1e=`0x17d8`；+0x16=0x14 | 6084/6064 | 回读确认 E1-B 没掉 |
| 9 | PUB | `0x1_17053F10`：+8 W / +0xC H / +0x10 h / +0x14 v | 6064/3408/1/3 | 已证（e1b §1.1） |
| 10 | 其它 | VdOut13 `0x4_1EAF14C8`=6084；CE A `0x4_0FA66978`=0x02380397；lastSDM `0x4_0FA66970`=13 | 已证 | 参考 |

**其余 4164 候选（静态排除/说明）**：`0x8AE474` W=Hact·h=6064（◆ 已算）；bigcfg H_total=4184（C1 读者链已断，✗，勿投）；`0x06000015`→唯一读者 PUB 0x8AE9D0 只改 off（◇ 无 →area 证据）；`+0x44/+0x46` crop 12/20；TG13 linebase 190（不是宽）；SDM13 `+0x78/+0x7C` 已试无效。
**4164 的另一「独立副本」线索**：`resmap`/`recmode_60p.csv` 里 eSM30 的 **Hwin 列全是 4164**（E1 报告 §4.1）——若 area 来自行表（非 SDM），这就是残留 4164 的出处；但未找到该行表→area 的读点（○）。

## 5. 若 live 抓到 4164 → 怎么改（候选，PA/old/new/bytes）

**前提**：先 live 确认 `0x4_172C8CC0+0x20 == 0x1_1EAF3120` 且 `0x4_1EAF3120+0x18` 4 个 u16 = `44 10`×4、`+0x10`=20。
- **A（首选，最小，数据）**：`0x4_1EAF3138`（file `0x20BD138`，VA `0x1_1EAF3138`）4×u16：`44 10 44 10 44 10 44 10` → **`c4 17`×4**（4164→**6084**，=新 Hwin；同构 stock `size=Hwin`）。若读到 old=4160（`40 10`）→ 说明跟 Hact，改 **`b0 17`（6064）**。**改完须让 CE 重跑一次 LVDS init（切走再切回 APS-C 1080p59.94 / 或冷启）**，否则 `0x1087950` 不会重写 LHSIZE。
  - 只改 1 个 ch 的 `size` 可做阶梯（ch=enable=1 的那路先改）；先读 `enable[4]` 知道哪路有效（预期只有 1 路 =1）。
- **B（直接改寄存器，不经 area）**：`0x4_16000C58 + ch*0x200` 4 个 u32 低 14 位（`0x16000C58/0x16000E58/0x16001058/0x16001258`），old=`44 10`→new=`c4 17`（`LHSADD 0x4_16000C54` 保持 20 不动）。**仅当 A 后重跑 init 会再次被旧值回写时**才用 B（MMIO，写入通道/时机须另行确认；offline 不预授权）。
- **C（若 A 后回读又被写回）**：说明有写者每次 init 都重填 → 须抓写者（按 §3：断 `0x10100E0` 读 area 前的一瞬 vs 上一轮 LHSIZE，或断在 plan landing `0x97d060` 看 `x20+0xa0` 的值）。写者若把旧 Hwin 4164 带来，就在其源（旧 SDM 副本 / resmap 表）改。
- 回滚：A 把 `c4 17`×4 写回 `44 10`×4，B 写回 `44 10`；不用拔电池当回滚（DRAM 补丁跨电保留）。
- **预期收益**：LHSIZE→6084（或 6064）后，LVDS 输入窗=全宽，录制右 1/3 黑应消失（若 4164 真出在这条链）。若改完 LHSIZE 变 6084 但画面仍 4164 → **4164 另有持有者**（§4 的 4–7 号面：imgpipe/strip/LDIV），转那些面。

## 6. 边界（诚实）

- 纯静态只读，**无任何 live 值**：area 的运行时内容、`0x172C8CC0+0x20` 指针、LHSIZE 全是 ○。本报告没有连相机/跑模拟器。
- 「写者」没有静态定位到：ADRP/字面量/`desc+0x20` 装载-写回三种穷举式扫法**都是负结果**（正结果=读点）。可能漏：(a) 写者用 `desc+0x20` 的非自然偏移/先 `add` 再 `str`（已尽力扫）；(b) 不是 app 文本，而是别的核/驱动/共享内存写（○）；(c) 某些表经 GOT 指针间接取 area 地址。
- 「4164=旧 Hwin」是数值同一 + 旧体里只有这两处 4164/4160 的 ◆ 复算，**非 live 因果**；`6064−4164=1900` 的像素边界量测来自前序报告（未复核）。
- `LHSIZE` 语义（一行有效像素）来自寄存器名表 + 数值同域 ◇，不是手册/实测。
- 评分：`area→LHSIZE` 链 **◆ 7/10**；`area.size 现场 4164` ○（若 live 读到→9/10 真凶）；`旧 Hwin 快照 / 独立表` **◇ 4/10**；`APS-C 状态→4164` **1.5/10**；`bigcfg C1` 1.5/10（✗ 勿投）。**先做 §4 的 1→2→3 三连读，再决定 A/B/C。**
