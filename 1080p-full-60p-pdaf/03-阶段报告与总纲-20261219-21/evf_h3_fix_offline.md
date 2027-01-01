# round11 · 取景 H3 修法离线评估：H3 机制、要改的字段/写者/时机、v95geom3 判据与备选路线（u248）

> 2026-12-16｜**全程离线**：只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，capstone 5.0.7）、`work/round11/*`、`work/s9port/probe/v95geom3/*`；未连相机、未跑 stage/apply、未写 DRAM/NAND；临时脚本在 `/tmp/u248/`；**只写本文件**。
> 地址口径：**file** = app 镜像文件偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`（项目记法 `0x4_…`）。文中指令地址写 **file**；数据/DRAM 地址写 PA（或明确标 VA）。
> 证据等级：**◆证实**（逐指令/逐字节/既有真机直读）｜**◇推断**（静态+多源，未 live 单点）｜**○待证**（离线不能唯一确定；给读点/判据）。
> 本文回答：H3 是什么、H3 修法要改哪 1–2 个字段（地址/当前→目标/写者/时机）、v95geom3 应读什么、有没有更简单的/已证伪的、上机顺序与 H3 错误时的备选、风险回滚、结论+不投清单。
> 不重复：u200 `evf_h3_decompile.md` 的字段图谱、u192 `evf_ce_imgpipe.md` 的 CE/LDIV 链、u203 `geom3_probe_plan.md` 的站点/字节/哈希；只补**修法侧**与**判读陷阱**，并给出本次新静态证据（hmix 折半、OVW/OHW 覆盖、strip_num 合成）。

---

## 0. 一页纸结论（先看这里）

1. **H3 的一句话机制（◇→强）**：60p h1v3 时，**显示/发布侧已按 SDM10 的 16:9 全宽**（`Hact·h=6064` → 960×540/640 面）布置；但 **CE/SEN 的源/配置仍半幅** —— `strip_num`（SEN entry `+0x138`）仍 >1、和/或 `img_in.W`（`+0x38`）仍 ≈3042（`strip_info_r.h_pix[0]` 随之 3042），或 `ctx+0x430` h-mix≠0 把 `global_out.W` 折半 ⇒ `ce_imgpipe_sen_set_config 0xA84660` 把 **LDIV `OHW[0]` 写 ≈3042**（配合 IHW≈3050/OVW≈2052）→ 只有约 3042 列进入按 6064 布置的 960 面 → **左半 480px 有图、右半空**。左半不是显示裁/缩放出来的，是**源/配置列数只有一半**（u200 §4.1；本文 §1 补指令级机制）。
2. **本次新静态发现（◆）：`ctx+0x430`（旧名 ldiv h-mix 门）≠0 时，SEN `det_img_info` 会直接把 `global_out.W` 右移 1 位**：`0xA91418 ldr w1,[x3,#0x430]` → `0xA91420 ldr w1,[x0,#0x9c]` → `0xA91424 lsr w1,w1,#1` → `0xA91428 str w1,[x0,#0x9c]`（`x3=ctx`、`x0=SEN entry`；`+0x9c`=`global_out.W`）。即 **h-mix on 时 `global_out.W = img_in.W/2`**（6084→3042）。这是 H3 的第 4 个可能实现（**H3-c**），v95geom3 的 `sen_hmix` 字段（`ctx+0x430`）会直接暴露它。**注意 read_v95geom3 的自动 verdict 只看 `sen_hmix` 发 warning、不把它纳入结论树**——手动必须看 `sen_hmix`。
3. **要改哪 1–2 个字段：没有唯一答案，必须由 v95geom3 的读数分支选**（不能 4 个一起改）：
   - **H3-a（`strip_num` 仍 2、`img_in.W≈6084`）→ 单变量 `strip_num→1`**（唯一首选字段；`set_config` 的 `strip_num≤1` 分支才会 `OHW[0]←img_in.W`，>1 时取 `strip_info_r.h_pix[0..3]`）；
   - **H3-b（`strip_num=1`、`img_in.W≈3042`）→ `img_in.W→6084`，配套 `img_in.H→1370`**（`img_in.W` 决定 `OHW[0]`/`h_pix[0]`；`img_in.H` 决定 `OVW`，不修宽度但是第二字段）；
   - **H3-c（`sen_hmix≠0` 且 `rsz_global_out.W≈3042`、`img_in.W≈6084`）→ 关 h-mix（清零 `ctx+0x430` 的源）**，不要改 img_in；
   - **H3-d（源已全宽、仅影子旧）→ 只改 `ctx+0x3F8+0x0E` IHW→6088–6092**（`OHW[0]`/`OVW` 在 `set_config` 里被 `img_in` 覆盖，见 §3.4）。
4. **精确地址（静态公式 ◆，值待 geom3）**：`SEN entry PA = 0x4_17875938 + sen_pipe_idx*0x2D0`（`sen_pipe_idx` 由 v95geom3 读出）。字段：`+0x38` img_in.W、`+0x3C` img_in.H、`+0x138` strip_num(u8)、`+0x139` target；`+0x94..0xA3` global_out、`+0xA8` strip_info_r.h_pix[0]、`+0xE8` strip_info_w.h_pix[0]。SEN ctx=`[entry+0x28]`（`sen_ctx_ptr`）：`+0x00/+0x02/+0x04` in_frame W/H/stride、`+0x24` 计数、`+0x2CC` LRSB、`+0x3F8` LDIV 影子（ch0：`+0x0E` IHW、`+0x10` OVW、`+0x12..` OH、`+0x22` OHW[0]）、`+0x430` h-mix。**目标值**：img_in.W **6084**、img_in.H **1370**、strip_num **1**、IHW **6088–6092**、OHW[0] **6084**、OVW **1370**、hmix **0**。
5. **写者/时机（静态能定的都在这）**：
   - `strip_num`（`entry+0x138`）由 `0xA90F90` 的 op0x15 路径**当场合成**：`0xA91AD4 add w7,w22,w0`（w0=上游 `ctx+0x24`）→ `0xA91AD8 and w22,w7,#0xff` → **`0xA91BD8 strb w22,[x0,#0x138]`**；同一 handler 随后 `0xA91C88 bl 0xA84660`（set_config）在 `0xA84EAC ldrb w4,[x1,#0x138]` 读它。⇒ **预先把 `+0x138` 写 1 会被覆盖**；要么改上游 `ctx+0x24`，要么 hook 本 handler（§2.4）。
   - `img_in`（`+0x30..0x3F`）：**CE 区（0x9C5000–0xAB6000）内没有任何直接 writer**（本次全段非 SP store `imm∈{0x30,0x34,0x38,0x3c}` 扫描 0 条落在 SEN dispatcher/set_config/update_addr；只有读：`0xA91400/0xA88938/0xA8893C/0xA85994/0xA84FD0`）。写者在 CE 区外（请求/容器构造层）或整块 memcpy → **○**；需下一轮静态追或 live writer 断。
   - `LDIV 影子 ctx+0x3F8`：CE 区也**没有 store**（只有 `0xA84914 add x24,x22,#0x3f8` 读/拷）→ 写者 ○。
   - `OVW`/`OHW[0]` 的**实际写入值不是影子原值**：`set_config` 在栈上先 `0xA84FD0/4 `OVW←entry+0x3c(img_in.H)`，`strip_num≤1` 时 `0xA85994/8 OHW[0]←entry+0x38(img_in.W)`；IHW 才是直接取影子 `0xA84FBC ldrh w0,[x22,#0x406]`。**看 v95geom3 的 shadow 值时必须记住这一层**（§3.4）。
6. **v95geom3 判据（60p h1v3 正常期望）**：`rsz_img_in=(x,y,6084,1370)` 或 `sen_img_in=(6084,1370)`；`strip_num=1`；`rsz_sir0.h_pix[0]≈6084`；`rsz_siw0≈960×540`；`rsz_global_out≈960×540`；`sen_inframe≈(6084,1370,≥6084)`；LDIV `IHW≈6088–6092`、`OHW[0]≈6084`、`OVW≈1370`；`sen_hmix=0`、`sen_lrsb=1`；`d_WH=960×640(或540)`、`d_stride=0x600`、`slot_WH=960×640`。H3 的读数组合与结论树见 §3.3。
7. **更简单/已证伪**：`T0[46] 10→7` 是唯一**已证实能满幅**的 4B（代价：失 h1v3/PD/1080，只作诊断）；`A1`（24B，C→movieCtx）已上机证伪（仍左半）；`T0[46]=23`（SDM23 原生）满屏洋红/1072，不是修法；显示表/VdOut/descB/TG/CE 面积/PUB/GW/`0x1_0FABD318`/`0x102C4D0/0x102C6E0` 全部历史负，**不投**；`row109.eSM 46→42` 是未试的“便宜回退”（把预览 config 切回原生 h2v2）但高连带、且失预览 PD — 只作 H3 走不通时的备选，不先投。H3′（显示层版本）已排除；只剩 **H3′-out（CE 输出侧）** 待 geom3 判。
8. **上机顺序**：**60p 组优先，不要先跑 30p**。拔电池冷启动 → 服务模式 → G1 装桩（`RESULT: PASS`）→ 六项（`361 A/B→T0→A0→SDM18+0x8E→NOP-1→NOP-2`；**无 A1**）→ v95geom3 批 A→批 B（`DONE=0x5A5AA5A5/STATUS=0`，APPLIED=3/2）→ 电源周期 → 普通模式 FULL 16:9 59.94p：预览 10 s（AF-C 不半按/目标动/F1.8）→ 录 10 s → 停 → 电源周期 → 服务模式 `read_v95geom3.py --apply --mode 60p` → 判读 → 拔电池清探针。
   **30p 对照（可选、组 B）**：另一次拔电池冷启动，**只装 `361 A/B+T0+A0` 3 项**（不装 SDM18+0x8E/NOP-1/2）+ geom3 A/B → 29.97p 预览/录 10 s → 读 `--mode 30p`。它只证明“探针/显示面在健康态是 960 级且 30P_CONTROL”，不能替 60p 判 H3（30p 走原生 eSM34→T0[34]=1→SDM1 h1v1，是另一条链）。
9. **若 H3 错（v95geom3 给 H3OUT_* 等）**：先看 `sen_hmix`（H3-c）→ 若 0，看 H3′-out（`rsz_siw0`/`rsz_global_out`/`strip_info_w` 写者、MEM ctx+0xD84 表）；`H3_FULL_AT_*_YC_IMAGE` → CE/缓冲都全宽，转显示面/VOU/MONI 或行为复核；`H3_FULL_AT_*_YC_FILL` → 核 Y 基址/stride/时刻，偏数据半幅；`ENTRY_NOT_REACHED`/`PROBE_BLIND` → 重装/重触发。详细树见 §6。
10. **风险/回滚**：全部为 **DRAM only**（cave/洞/字段），**NAND 零写**；回滚 = **拔电池冷启动**（清 DRAM cave/hooks/洞 + EL3 写桩）。geom3 与 25 个旧包同 cave `0x2900`/同洞 `0x17800..0x17A00`（含 v95geom2；近期 v6gate 类也在跑）——**装前必须拔电池**；`stage_v95geom3.py` 不内嵌 restore。异常（黑屏/掉线/震动/USB 超时）立即拔电池。修法数据改动可能动 PD/1080/录制 → 必须 30p/静照/1080/AF 回归；不预授权任何写。

---

## 1. H3 到底是什么（机制）

### 1.1 一句话

**H3 = 60p h1v3 的“配置-源”失配**：显示/发布配置已跟随 SDM10 的 h1v3 全宽（`Hact·h=6064` → 960×540/640 面），但 **CE/SEN 的源/行分割仍按 h2（或 h-mix）出 ≈3042 列**，`set_config` 把 **LDIV `OHW[0]`≈3042、IHW≈3050、OVW≈2052** 写给 LDIV，只有 3042 列有效进入按 6064 布置的显示面 → **左半 480px 有图、右半空**（3042/6064=50.16%、3042/6084=50.0%）。

### 1.2 指令级链（◆，file 偏移；复核 u200 并补 hmix）

`ce_imgpipe_sen_det_img_info` 的 op0x15 路径（`0xA90F90` 的 jump table：op 0x15 → `0xA913D4`）：

```
0xA91400  ldp x4,x5,[x0,#0x30]   ; img_in (x,y,W,H)
0xA91408  stp x4,x5,[x6]         ; entry+0x84 global_in ← img_in
0xA9140c  add x6,x0,#0x94
0xA91410  stp x4,x5,[x6]         ; entry+0x94 global_out ← img_in
0xA91414  stur xzr,[x0,#0x94]    ; global_out.x=y=0
0xA91418  ldr w1,[x3,#0x430]     ; ctx->ldivhmix（旧名）
0xA9141c  cbz w1, 0xA9142C
0xA91420  ldr w1,[x0,#0x9c]      ; global_out.W
0xA91424  lsr w1,w1,#1           ; ★ /2
0xA91428  str w1,[x0,#0x9c]      ; ★ global_out.W = img_in.W/2
0xA91450  str w3,[x1,#0x128]     ; in_format=0x4001
...       循环上游槽，累加 w22 = Σ(上游 ctx+0x24):
0xA91ad4  add w7,w22,w0          ; w0 = [上游 ctx+0x24]
0xA91ad8  and w22,w7,#0xff
0xA91bd8  strb w22,[x0,#0x138]   ; ★ entry+0x138 strip_num = Σ 上游计数
0xA91650/0xA917c0 bl 0xA888D0    ; ce_imgpipe_sen_calc_strip（h_pix[0]=img_in.W / v_pix[0]=img_in.H；按 strip 数切）
0xA91854  bl 0xA8C1B0            ; set_config_fix
0xA91c7c  bl 0xA82E40            ; update_addr
0xA91c88  bl 0xA84660            ; ce_imgpipe_sen_set_config
```

`ce_imgpipe_sen_set_config 0xA84660`（◆，复核 u200 §2.3）：

```
0xA84914  add x24,x22,#0x3f8      ; LDIV 影子 4×0x78 拷到 sp+0x320..0x4FF
0xA84eac  ldrb w4,[x1,#0x138]     ; w24 = strip_num
0xA84fb4..c0  IV←ctx+0x404, IHW←ctx+0x406      ; 影子直通
0xA84fd0  ldrh w0,[x0,#0x3c]; 0xA84fd4 strh w0,[sp,#0x330]  ; ★ OVW ← img_in.H
0xA84f28  cmp w24,#1
   ≤1 → 0xA85988: 0xA85994 ldr w0,[x0,#0x38]; 0xA85998 strh w0,[sp,#0x342] ; ★ OHW[0] ← img_in.W
                  0xA859a4..b8: OHW[1..3]=4/2/2；OH[1]←影子OH[4]
   >1 → 0xA84f3c..68: OHW[0..3] ← entry+0xA8/+B8/+C8/+D8（strip_info_r.h_pix[0..3]）
0xA85028/0xA85080 bl 0x10944D0    ; → 0x1089280 写 LDIV ch0..3（IHW/OVW/OH/OHW/…）
```

**所以“左半”的直接变量链只有三条（◇→强）**：`strip_num`（选 ≤1 / >1 分支）→ `OHW[0]`；`img_in.W/H`（→`h_pix[0]`、`OHW[0]`、`OVW`）；`ctx+0x430` hmix（→ `global_out.W` 折半）。显示侧不可能产生 3042（u182/u200 已排除）。

### 1.3 四个可区分形态（v95geom3 一枪可分开）

| 形态 | 静态机制 | 60p 预期读数指纹 | 修法首字段 |
|---|---|---|---|
| **H3-a** strip 残留 | `strip_num` 仍 2/3（来自上游 `ctx+0x24` 求和）→ `OHW[0..1]`←`sir h_pix[0..1]`≈3042 | `sen_strip=2/3`；`rsz_strip=2/3`；`img_W`/`sir_h0`≈3042；`OHW0≈3004`；`IHW≈3050`；`OVW≈2052/1744` | **`strip_num→1`**（+重算） |
| **H3-b** img_in 半 | `strip_num=1` 但 `img_in.W≈3042` → `OHW[0]←img_in.W`=3042；`h_pix[0]`=3042 | `sen_strip=1`；`img_W=3042`；`sir_h0=3042`；`OHW0=3042`；`IHW≈3050`或6088；`OVW≈2052`或1370 | **`img_in.W→6084`，配套 `img_in.H→1370`** |
| **H3-c** h-mix | `ctx+0x430≠0` → `global_out.W>>=1`（0xA91424）；img_in 可能已是 6084 | `sen_hmix≠0`；`rsz_global_out.W≈3042`（`go_half`）；`img_W≈6084`；`strip=1` | **清 hmix（`ctx+0x430` 的源）** |
| **H3-d** LDIV 影子旧 | 源/strip 全宽，但 IHW 影子=3050（唯一不被覆盖的宽度场） | `img_W≈6084`；`strip=1`；`sir_h0=6084`；`siw≈960`；`go≈960`；`IHW=3050`（可能 OHW0/OVW 也旧 → `MIXED`） | **`ctx+0x3F8+0x0E` IHW→6088–6092** |

> 说明：H3-a 的 `OHW0` 旧实测是 3004（不是 3042；h2 三件套 `IHW 3050 / OH1 3042 / OHW0 3004 / OVW 2052`，u200 §2.4）。**数值别拿 3042 一刀切**：判 `_wclass` 的 `half3042 = 3000–3070` 容差。
> `strip_num=2 且 img_in.W=6084` 时 `calc_strip` 把 6084 分成 ≈3042+3042，`OHW[0..1]` 都是 3042；输出是否“左半”取决于 LDIV 多段拼法，但 `u200 §2.5` 认为这就是 H3 主候选。

### 1.4 “3042” 的数值归因（别再被旧说法带偏）

- 3042 在 app 表里只有 **SDM h2v2 body（SDM7/SDM18 族，H_win）** 与 **VdOut h2v2 行**；显示链/VIF/DISP 没有 3042 来源（◆ u158/u182）。
- **不是 `6084/2` 的算术巧合**：`3042=SDM7/18.H_win`、`2028=SDM4/5.H_win`（u200 更正）；h1v3 的 `H_win=6084`、`V_start+V_win=232+1138=1370`。
- **OVW 模式指纹（u200 修正，别再写 2418 是 h1v3）**：`1370`=h1v3（361 SDM10）；`2418`=h1v1（SDM11）；`2052`=SDM7 h2；`1744`=SDM18 h2；`1376`=h3v3。**h1v3 期望 `IHW≈6088–6092 / OHW[0]≈6084 / OVW≈1370`**。
- `h-mix` 的语义（◆ 代码 + ◇ 旧名）：`ctx+0x430` 就是旧文档的 ldiv h-mix 门；本文 §1.2 的 `lsr` 证明它**对 SEN 的输出宽有直接 ×½ 作用**（不只是“相位合并”）。旧分析 138/142 说 h-mix=水平像素相加/抽取、h=2/3 时开、h=1 时应关；**60p h1v3 的 live 值从未读过**（服务模式 idle：`b34_hmix_mode=0`（pre_evf_baseline 17:13）不算数）。

---

## 2. 修法：字段 / 地址 / 当前→目标 / 写者 / 时机

### 2.1 定位公式（静态 ◆）

```
SEN entry PA = 0x4_17875938 + sen_pipe_idx * 0x2D0        ; pipe 表基址 0x1_17875938（VA）
RSZ entry PA = 0x4_17875938 + rsz_pipe_idx * 0x2D0
SEN ctx  PA = sen_ctx_ptr（v95geom3 直接给；高32∈{1,4}，写时用 0x4_… 形式）
usecase 表   = 0x4_172E5FE0（0x2E0/u），`rsz_uc_ptr_match` 应=1
```

> `sen_pipe_idx` 与 `sen_ctx_ptr` 是 v95geom3 读出的**动态值**（本轮未上机，故不能写死绝对地址）。下表给字段偏移；例：若 `sen_pipe_idx=3` → entry=`0x4_178761A8`，`+0x38=0x4_178761E0`，`+0x138=0x4_178762E0`（索引→地址表见附录 D）。

| 字段 | 偏移（SEN entry，绝对 = 上式+偏移） | 宽 | 现 60p（H3 假设，○待读） | 目标（h1v3 正常） | 读点（geom3 字段） |
|---|---:|---:|---|---|---|
| `img_in.W` | **+0x38** | u32 | ≈3042（H3-a/b）或 6084（H3-c/d） | **6084**（=H_win；若实际是 Hact 系 6064，同属 6000 级，`_wclass full6064` 也过） | `sen_img_in.W` / `rsz_img_in.W` |
| `img_in.H` | **+0x3C** | u32 | 1718/1708/1136 或 1370（○） | **1370**（=`V_start+V_win`；361 `V_total=1370`） | `sen_img_in.H` / `rsz_img_in.H` |
| `strip_num` | **+0x138** | u8 | **2**（H3-a 假设） | **1** | `sen_strip` 低8 / `rsz_strip` 低8 |
| `target_strip` | +0x139 | u8 | 0 | 0 | `sen_strip` 高8 |
| `global_out` | +0x94..0xA3 | 4×u32 | H3-c 时 W=3042；否则 960 级 | W≈960（H=540/640） | `rsz_global_out` |
| `strip_info_r.h_pix[0]` | +0xA8 | u16 | ≈3042（H3-a/b） | **≈6084**（可 6080/6084 对齐差） | `sen_sir0.h_pix0` / `rsz_sir0` |
| `strip_info_r.v_pix[0]` | +0xAA | u16 | ? | ≈1370 | `sen_sir0.v_pix0` |
| `strip_info_w.h_pix[0]` | +0xE8 | u16 | 960（正常）或 480/3042（H3OUT） | ≈960（`RSZ_SIW_FULL`） | `rsz_siw0` |
| `SEN ctx in_frame` | ctx **+0x00** W(u16)/**+0x02** H/**+0x04** stride | | 3042/…（H3） | ≈6084/1370/≥6084 | `sen_inframe` |
| `ctx 计数` | ctx **+0x24** | u32 | 1 或 2（喂 `strip_num` 的上游是**上游** ctx+0x24） | 1 | `sen_ctx_cnt`（本 ctx） |
| `LRSB` | ctx **+0x2CC** | u32 | 1=off（正常） | 1 | `sen_lrsb` |
| `h-mix` | ctx **+0x430** | u32 | 0（正常）或 ≠0（H3-c） | **0** | `sen_hmix` |
| LDIV **IHW** | ctx **+0x3F8+0x0E**（=ctx+0x406） | u16 | 3050（H3）/6088–6092（正常） | **6088–6092** | `sen_c0_08` 内 `IHW` |
| LDIV **OVW** | ctx **+0x3F8+0x10**（=ctx+0x408） | u16 | 2052（h2 影子）/1370 | **1370** | `sen_c0_08` 内 `OVW` |
| LDIV **OHW[0]** | ctx **+0x3F8+0x22** | u16 | 3004/3042/6084 | **6084** | `sen_c0_20` 第2个u16 |
| LDIV OH[1] | ctx +0x3F8+0x14 | u16 | 3042（h2）/ 影OH4 | （strip=1 时由影子 OH[4] 填，无判据） | `sen_c0_08` |
| LDIV OHW[1..3] | +0x24/+0x26/+0x28 | u16 | — | **4 / 2 / 2**（strip≤1 路径） | `sen_c0_20` |
| LDIV OH[4] | ctx +0x3F8+0x1A | u16 | — | 影子值（strip=1 时→OH[1]） | `sen_c0_18` |

> 目标值来源：u200 §2.3/§2.4（`0xA84FD0` OVW←img_in.H；`0xA85994` OHW0←img_in.W；`0xA84FBC` IHW←ctx+0x406；`0xA859A4..B8` OHW1..3=4/2/2）；**h1v3 `img_in.W` 更可能是 H_win=6084**（旧 LDIV OH=6084 的数值证据，◇）。

### 2.2 写者与时机（静态能定/不能定）

| 字段 | writer（file） | 何时 | 判定/时机后果 |
|---|---|---|---|
| `strip_num +0x138` | **`0xA91BD8 strb w22,[x0,#0x138]`**（`0xA90F90` op0x15 内），w22=Σ 上游 `ctx+0x24`（`0xA91AD4–D8`） | 每次 SEN `set_config` 请求都**当场重算**（0xA91BD8 之后 ~0xB0 就是 `0xA91C88 bl 0xA84660`） | **◆/◇：**`+0x138` 的静态预写会被这一条覆盖 → 不能作为 4B 数据补丁直接 stage；改**上游 ctx+0x24** 或 hook 该 handler 才有效。另 `calc_strip` 也写它（`0xA88A70/0xA88ABC/0xA88D54`）；RSZ det 从上游复制 `0xA73148/0xA73238` |
| `img_in +0x38/+0x3c` | **CE 区未找到直接 writer**（扫描◆：0x9C5000–0xAB6000 全部非 SP store imm=0x30/34/38/3c，0 条落在 SEN dispatcher/set_config/update_addr；`0xA90F90..0xA94000` 内无 `add #0x38/#0x3c` 间接写）；读点：`0xA91400 ldp x4,x5,[x0,#0x30]`、`0xA88938/3C`、`0xA85994`、`0xA84FD0` | 由 CE 区外请求/容器构造层或 memcpy 写（○） | **○**：写者没定 → 静态 DRAM 写会不会被覆盖未知。**必须先读或加 writer 断点**；别盲投 |
| LDIV 影子 `ctx+0x3F8` | **CE 区无 store**（`0xA84914 add x24,x22,#0x3f8` 只是读/拷；扫描◆同法）；`0xA8C1B0` 的 fix 只写 LRMD（该在 `0x1094440`） | 容器初始化/请求层整体带入（○） | **○**：影子在 CE 内只读 → 预写可能**能**存活（前提：没有更早的写者在每次 config 重写）；先只读，后议 |
| `ctx+0x430` h-mix | 读点 `0xA91418`（SEN det）等；写者未定位（CE 区无 `str [*, #0x430]`） | 每请求配置 | ○；若 geom3 见 `sen_hmix≠0`，先查源（`begin_in`）再改 |
| `OVW`/`OHW[0]` **实际 HAL 值** | `set_config` 栈覆盖：`0xA84FD0/4`（OVW←img_in.H）、`0xA85994/8`（OHW0←img_in.W，strip≤1）/`0xA84F3C..68`（OHW0..3←sir h_pix，>1） | 每次 set_config | **◆**：**shadow 原值≠实际写值**（见 §3.4） |

> `strip_num` 的合成源是**上游** `ctx+0x24`（每个上游槽加一次；`0xA91AC4..D8` 只在格式匹配时累加）——不是 SEN 自己的 `ctx+0x24`（geom3 的 `sen_ctx_cnt` 读的是 SEN 的 ctx+0x24，**不能**直接当上游计数读）。若 v95geom3 见 `strip_num=2`，下一步找**上游 entry 的 ctx+0x24**（geom3 未采上游 entry；需要下一版或按 `rsz_link0.upstream` / `sen_usecase.upstream` 推）。

### 2.3 选哪 1–2 个字段（按 v95geom3 读数分支，**不是**现在拍板）

| geom3 读数（同拍） | 形态 | 改什么（按序，单变量） | 不能改什么/注意 |
|---|---|---|---|
| `sen_strip=2/3`（`rsz_strip` 同），`img_W≈6084`，`sir_h0≈3042`，LDIV h2 指纹 | H3-a | ① **`strip_num→1`**（改上游 ctx+0x24 或 hook 0xA91BD8/0xA84EAC，**不能只预写 +0x138**）→ 重读应 `strip=1`、`sir_h0=6084`、`OHW0=6084`、`OVW=1370` | 若同时 `img_in.W=3042` 则 ① 之后还要 ② `img_in.W→6084`；不要一开始两个都改 |
| `sen_strip=1`，`img_W≈3042`，`sir_h0≈3042`，`OHW0≈3042` | H3-b | ① **`img_in.W→6084`**；② 若 `img_in.H` 不是 1370 → **`img_in.H→1370`** | 只改 W → h_pix/OHW 全宽但 OVW 仍旧（纵向比例错）；H 是配套的“第二字段” |
| `sen_hmix≠0`，`img_W≈6084`，`strip=1`，`rsz_global_out.W≈3042`（`go_half`） | H3-c | ① **关 h-mix**（清 ctx+0x430 的源；`0xA91424` 的 lsr 就是半幅来源）；② 若仍不对再看输出侧 | 不要改 img_in（已经是 6084）；`read_v95geom3` 会把它归 `H3OUT_SRC_FULL_OUT_HALF`，**看 `sen_hmix` 才不误判** |
| `img_W=6084`、`strip=1`、`sir_h0=6084`、`siw≈960`、`go≈960`，但 `IHW≈3050`（`profile=MIXED` 或 `H3_LDIV_STALE`） | H3-d | ① **`ctx+0x3F8+0x0E` IHW→6088–6092**（影子是唯一不被 `set_config` 覆盖的宽度场） | **不要**只按 shadow `OVW=2052` 判死：实际写值已被 `img_in.H` 覆盖（§3.4）；OHW0 同理 |
| `img_W=6084`、`strip=1`、`sir_h0=6084`、`siw≈960`、`go≈960`、`IHW≈6088`、`OVW≈1370`、`OHW0≈6084`，Y 右半填 0 | H3 变体/数据半幅 | 先核 Y 基址/stride/采样时刻（display apply）；再用 `--anchors` 复核 | 不是“调一个字段”能定；见 §6 |
| 同上一行但 Y 右半有图（`H3_FULL_AT_RSZ_YC_IMAGE`） | H3 不成立 | 转显示面/VOU/MONI/行为复核 | 不要再改 CE/LDIV |
| `OVW≈2418` / `2052` / `1744` / `1376` | 模式错配 | 按指纹查 SDM/请求链（h1v1/SDM7/SDM18/h3v3） | 不是 H3 的“字段”修法 |
| `rsz_n=sen_n=0`、`d/slot` 有数 | ENTRY_NOT_REACHED | 重装、在流建立前挂载后重跑 | 不是假设错 |

**如果要现在就给“最可能的 1–2 个字段”**（◇）：**`strip_num`（+0x138）→1 与 `img_in.W`（+0x38）→6084**；**`img_in.H`→1370 是配套值（不是独立宽度杠杆）**；**LDIV 影子同步只在 H3-d 才改（且只 IHW 0x0E）**。理由：`strip_num` 决定 `set_config` 走哪条 OHW 分支、且它由上游 ctx+0x24 求和生成（最像“h2 残留”）；`img_in` 是几何源；`OVW/OHW0` 实际值由 set_config 从 img_in 覆盖，改影子大概率无效。

### 2.4 落地方式（写者不明时的诚实结论）

- 任务给的候选是“**字段数据**”修改；但静态看 **`strip_num` 每次 config 都会被 `0xA91BD8` 重算**，`OVW/OHW0` 每次 `set_config` 都会被存到栈（再由 HAL 写 LDIV）。所以“在服务模式预写 DRAM 字段→进普通模式”这条路对 `strip_num`、`OVW`、`OHW0` **未必有效**（会被覆盖）。
- 可行的落地只有两条：
  1. **改源**（最优）：`strip_num` ← 上游 `ctx+0x24`（上游 entry 的 ctx）；`img_in` ← 请求/容器构造层（写者○）；`hmix` ← `ctx+0x430` 的源。需先追写者（离线下一轮 / 或 live 断点）。
  2. **在消费者处 hook**（次优，像 geom3 那样加 EL3/cave 站，在 `0xA84EAC`/`0xA84FD0`/`0xA85994` 前把寄存器/栈值改掉，再 `B next`）——不改写者，也能做“单变量”；代价是要新包、同 cave 互斥、拔电池。**本报告不预授权建包/上机**。
- 若 v95geom3 显示 `img_in`/影子值“本来就没被写者动过”（比如多次读都是同一个值），那静态 DRAM 写才可能成立——**要用 geom3 的 `n`（命中数）与重读确认**。

---

## 3. v95geom3 判据

### 3.1 先看有效性（不过门槛不看数）

1. `cave.installed=true`（cave `0x4_1CA38900` 864 B == `cave_v95geom3_merged.bin`；`probe_hash=697e80ff…e836`）。
2. 4 个 hook 字：RSZ `0x4_1D4AA00C=0x17D63A3D`、SEN `0x4_1D4BA6A4=0x17D5F8D0`、D `0x4_1DA62DA0=0x17BF574A`、SLOT `0x4_1D339680=0x17DBFD5D`；洞 `0x4_1A017800` 512 B。
3. `rsz_n>0`、`sen_n>0`（60p 预期）、`d_n>0`、`slot_n>0`；`rsz_uc_ptr≠0`/`sen_ctx_ptr≠0`（守卫过）；`rsz_uc_ptr_match=1`、`rsz_uc_pipe_match=1`。
4. `d_WH=960×640`（或 540）、`d_stride=0x600`、`slot_WH=960×640`（若 D/slot 不是 960 → `D_PRECLAMP_*`/`SLOT_OTHER`，先核 cave/守卫）。
5. `d_yc_ok=1` 才看 Y/C（Y 右半点 `d_y2/d_y5/d_y6`、C 右端 `d_c2`）；`d_yc_ok=0` 时 D 字段仍有效，Y/C 不作判据。
6. `rsz_n=sen_n=0 而 d/slot 有数` → `ENTRY_NOT_REACHED`（CE hook 在流建立后才装/未命中）→ 重装/在流建立前挂载再跑。

### 3.2 60p h1v3 正常（修后/应然）期望表

| 字段 | 正常（h1v3 全宽） | H3 半幅 | H3OUT |
|---|---|---|---|
| `rsz_img_in` (x,y,W,H) | ≈(0,0,**6084**,**1370**) | W 3042（或 H 也 h2） | 6084/1370 |
| `sen_img_in` (W,H) | ≈(**6084**,**1370**) | 3042 | 6084/1370 |
| `rsz_strip` / `sen_strip` | **1**/0 | 2（或 3） | 1 |
| `rsz_sir0.h_pix0` / `sen_sir0.h_pix0` | ≈**6084** | ≈3042 | 6084 |
| `rsz_siw0` (h_pix0,v_pix0) | ≈**960**×540 | 960（或 480） | 480/3042（半） |
| `rsz_global_out` | ≈**960**×540（x/y=0） | 960 或半 | 3042/480（`go_half`） |
| `sen_inframe` W/H/stride | ≈6084/1370/≥6084 | 3042 | 6084 |
| `sen_hmix` | **0** | 0 | 0（或 H3-c 时 ≠0） |
| `sen_lrsb` | **1**（off） | 1 | 1 |
| `LDIV.IHW`（shadow） | **6088–6092** | ≈3050 | 6088–6092 |
| `LDIV.OHW[0]`（shadow） | **≈6084** | ≈3004/3042 | 6084 |
| `LDIV.OVW`（shadow） | **1370**（或旧 2052，见 §3.4） | 2052/1744 | 1370（或旧） |
| `LDIV.OHW[1..3]` | **4 / 2 / 2**（strip≤1 路径） | — | 4/2/2 |
| `D.WH` | **960×640**（或540） | 960 | 960 |
| `D.stride` | **0x600** | 0x600 | 0x600 |
| `SLOT.WH` | **960×640** | 960 | 960 |
| Y 右半（`d_y2/d_y5/d_y6`） | **有图**（非填充） | 填 0/0xffffffff/0x33 | 填 0 |

> 判读容差：`_wclass` 把 6000–6100 归 `full6064`，3000–3070/1700–1760 归 `half3042`，900–1000 归 `disp960`，450–510 归 `half480`。`img_in.W` 若读 6064 也接受（`Hact` 系）；**6084 与 6080 的对齐差不要误判**（u200 §1.4）。
> **修后应看到**：`strip=1`、`img_W=6084`、`sir_h0=6084`、`OHW0=6084`、`OVW=1370`、`IHW≈6088–6092`、`siw≈960`、`go≈960`、`hmix=0`、`lrsb=1`；LDIV profile `H1V3`，codes 含 `OVW_1370`、`LDIV_H1V3`、`RSZ_SRC_6084`、`SEN_SRC_6084`、`SEN_STRIP1`、`RSZ_SIW_FULL`；verdict 应为 `H3_FULL_AT_RSZ_YC_IMAGE`（若 Y 右半有图）或 `H3_FULL_AT_RSZ_YC_FILL`（若右半仍填 0 → 还有别的问题）——**即“无 H3/H3′-out 的 3042 指纹”**。

### 3.3 读数 → 结论对应（read_v95geom3 的实际判定）

| 观测 | `conclusion`（代码） | 你该做什么 |
|---|---|---|
| 源 3042 / strip 2 + `sir_h0` 3042 | `H3_SRC_HALF`（codes `H3_HYPOTHESIS`、`SEN_SRC_3042`/`RSZ_SRC_3042`、`SEN_STRIP2`） | 走 §2.3 H3-a/b，先 `strip_num` 再 `img_in.W` |
| 源 6084/strip1/LDIV h1v3，但 `siw`/`go` 半（480/3042） | `H3OUT_SRC_FULL_OUT_HALF` | **先看 `sen_hmix`**：≠0 → H3-c（关 hmix）；=0 → H3′-out 输出侧（§6） |
| 源全宽、`siw/go≈960`、LDIV 影子三件套仍 h2 | `H3_LDIV_STALE` | 先读 `ctx+0x3F8` 全块；只 IHW 旧 → H3-d |
| 源全宽、`siw/go≈960`、LDIV 三件套不一致（如 IHW 3050 + OHW0 6084 + OVW 1370） | **`H3_FULL_AT_RSZ_LDIV_MIXED`**（注意：**不是** `H3_LDIV_STALE`） | 大概率=IHW 影子旧 → 改 ctx+0x3F8+0x0E→6088–6092；也看 OHW0/OVW 是不是 shadow 旧（实际被覆盖） |
| 全宽 + 全 h1v3 + Y 右半填 0 | `H3_FULL_AT_RSZ_YC_FILL` | 核 Y base/stride/采样时刻；偏 H3 数据半幅/显示写半 |
| 全宽 + 全 h1v3 + Y 右半有图 | `H3_FULL_AT_RSZ_YC_IMAGE` | CE 上 H3/H3′-out 不成立：转显示面/VOU/MONI 或复核左半行为 |
| OVW 2418/2052/1744/1376 | `LDIV_H1V1_OVW_2418`/`LDIV_H3V3_MISMATCH` 等 | 模式/竖窗错配，查 SDM/请求/影子来源 |
| `rsz_n=sen_n=0` 而 d/slot 有数 | `ENTRY_NOT_REACHED` | 重装、流建立前挂载；或检查 `0xA7400C/0xA846A4` 触发条件 |
| `cave` 不符/全 0 | `PROBE_BLIND`/`NO_HOOKS_HIT` | 先查安装（DONE/cave sha/hook 字/洞 0） |

> **必看但代码不看**：`sen_hmix`（ctx+0x430）——read 代码只发 `warnings`（“SEN ctx+0x430 ldiv h-mix=…（非 0，可能开启）”），**不进入 conclusion**；若 hmix≠0，自动 verdict 可能落 `H3OUT_*`/`H3_FULL_*` 而非“hmix”。**手动先读 `sen_hmix`；≠0 就把 H3-c 放最前**。
> 还有 `sen_lrsb`（ctx+0x2CC）应为 1=off；`sen_fmt`（ctx+0x20）应≈0x4001（101 h1v3 的 in_format 0x4001 在上游是 SEN entry+0x128；`sen_fmt` 是 ctx+0x20，读出来若不是 0x4001 别惊讶，以 entry+0x128 为准 — geom3 没采 SEN entry+0x128）。
> 注：`H3_LDIV_STALE` 要求 `_ldiv_profile` 三件套全 h2；若只是 IHW 旧，会落 `..._LDIV_MIXED`（不要以为没命中 `H3_LDIV_STALE` 就排除影子问题）。

### 3.4 重要陷阱：geom3 读的是 **DRAM 影子**，不是 HAL 实际写进 LDIV 的值（◆）

`ce_imgpipe_sen_set_config` 把 `ctx+0x3F8` 4×0x78 拷到 **栈**（`0xA84914–3C`）后，在栈上做 3 处覆盖，再交 `0x10944D0` 写 LDIV：

| 字段 | 交 HAL 的实际值 | geom3 读到的 shadow 值 |
|---|---|---|
| `IHW` | `ctx+0x406`（shadow 直通） | 同左（**唯一直接信 shadow 的宽度场**） |
| `OVW` | **`entry+0x3c = img_in.H`**（`0xA84FD0/4`） | shadow `ctx+0x3F8+0x10` 原值（可能旧，如 2052） |
| `OHW[0..3]` | `strip_num≤1` → **`img_in.W`**（`0xA84F30–68` 是 `>1` 分支）；`>1` → `sir.h_pix[0..3]` | shadow 原值（可能旧） |

⇒ 判读要**同时看** `sen_img_in`/`sen_strip`/`sen_sir0` 与 shadow：
- 若 `sen_img_in=(6084,1370)`、`strip=1` 但 shadow OVW=2052 / OHW0=3004：**实际 HAL 写的是 1370 / 6084**（不是错配）；不要因 shadow 旧就判“LDIV 半”。
- 若 `IHW=3050`：这是唯一真正沿用 shadow 的宽度场 → H3-d 的候选修法。
- `_ldiv_profile` 的分类（`LDIV_H1V3` 要求 IHW full + OHW0 full + OVW 1350–1390）会因 shadow 旧而算 `MIXED`；**修正读法**：先用 `sen_img_in`+`strip` 推出“实际 HAL 值”，再看 IHW 是否该改。

### 3.5 “RH” / 右半 怎么读

本包**没有叫 `RH` 的字段**（`build_v95geom3.json layout` 64 字段无 RH）。若你说的 RH 是：
- **RSZ/SEN 的横向 h_pix** → `rsz_sir0`/`sen_sir0` 的 `h_pix[0]`（`+0xA8`）、`rsz_siw0`（`+0xE8`）；“h0” 是 strip[0]，不是 right-half。
- **右半缓冲/右半填充** → `d_y2/d_y5/d_y6`+`d_c2`（Y row0/row1/row2 的 W−4、C row0 W−4），由 `d_yc_ok` 保护 → 判 `Y_RIGHT_FILL`/`Y_RIGHT_IMAGE`；`d_yc_ok=0` 则不可用。
- 显示面/源窗 → `d_WH`、`slot_WH`（都应 960×640/540）；`d_rect_xy/wh`。
- `rsz_global_out` 4×u32 → 用 `go_has_disp/full/half`。

---

## 4. 更简单 / 已证伪 / 对比（H3′、其它）

| 路线 | 状态 | 结论/为什么不选 |
|---|---|---|
| **H3′ 显示层**（显示表 `0x1_1EAD8370`、VdOut `0x1_1EAF1280`、descB、TG、CE 面积、`0x1_0FABD318`、PUB/GW、`0x102C4D0/0x102C6E0`） | **◆ 已排除**（多次真机负；VIF/DISP 无 3042 来源，u182/u200） | 不投；改显示/裁剪无法产生缺失的右半（只会裁/缩 960 面） |
| **H3′-out（CE 输出侧）** | **未排除，次优先** | 只有 geom3 显示“源 6084 全宽而 `siw`/`go` 半”才成立；修法=改输出侧（`strip_info_w`/MEM ctx+0xD84/rsz_out），**低风险但写者未定** |
| **T0[46] 10→7（4B）** | **已证实满幅**（诊断） | 只是把 config 也切回 SDM7 h2v2（源=config=3042）→ 满幅；**失 h1v3/PD/1080**，非修复；可做“配置-vs-源”行为对照 |
| **A1（24B，C→movieCtx）** | **已上机证伪**（仍左半） | 改不了宽度（`Hact·h=6064` 两者同）；A1 失效不证明 C 不是预览构造器，但证明显示宽度不是 C 的 drive 决定 |
| **T0[46]=23（SDM23 原生 h1v3）** | 行为级“满屏”但不合格 | 满屏洋红/1072；竖窗 1352/3:2 与 FHD60 16:9 不配；不是修法（u156） |
| **`row109.eSM 46→42`（2B, PA `0x4_1EAD64B0`）** | **未试**；便宜回退候选 | 把预览 config 切到原厂 SDM18 h2v2（满幅），T0[46]=10 留文件链 1080；但高连带（AF/PD/meta）、会失“预览 h1v3/PD”，且 row110 要一起；**只在 H3 修法走不通时再考虑**，不先投 |
| **`in.H→1370` 单独改** | 不是宽度杠杆 | 只影响 OVW（垂直窗/比例）；H 不对时是配套第二字段，不能单靠它修左半 |
| **直接写 LDIV MMIO `0x16003000+…` / LRSB / h-mix 开关** | 不首选 | 无回滚（仅掉电/冷启）、不透明；若 H3-c 应从 DRAM 源（ctx+0x430 的源）下手；`0x16003000` 不读/不写为主判据 |
| **改 41×19/41×13 PD 网格、0x34D870、T0[42]** | 不投 | 与 EVF 宽度无共享变量；T0[42] 历史致命 |
| **LRSB** | 旁证 | `sen_lrsb` 应=1（off）；若 ≠1 另记（h-mix/LRSB 可合并相位/行），先不混判 |

**“更简单”的判断**：H3 修法里最简单的两个 field 级候选：
1. 若 H3-a → `strip_num→1`（1 字节）；但**静态看它是被重算的**，需改上游/加 hook；不是“4B stage”这么简单。
2. 若 H3-d → `IHW` shadow 1 个 u16（`ctx+0x3F8+0x0E`，4B-aligned 邻近可 stage；写 6088–6092 需按 u16 写，别覆盖 IV）。
**没有“什么都不改就满幅又保 h1v3/PD/1080”的简单路**：`T0[46]=7` 是唯一已知满幅但失 PD/1080；A1 已证伪。

---

## 5. 上机顺序（60p 优先；30p 只在有余量时做对照）

> 依据 `geom3_probe_plan.md` §3.2、`flow_master_v3 §2A/§6.6`。**不改顺序之外的变量**。

### 5.1 组 A · 60p（主判）

1. **拔电池冷启动**（必须：geom3 的 cave `0x2900` 与 25 个旧包同址；近期 v6gate 等也用过 cave；旧通道必须清）。
2. 服务模式 → **G1 装 EL3 写桩**：`.venv-mac/bin/python work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin`，**必须 `RESULT: PASS`**。
3. **六项**（`stage_pkg.py --apply`，逐项回读）：
   - `work/a12w_sdm10/build_361.json --apply --batch A` → `--batch B`（361 A/B，5 处；SDM10 body 等）
   - `work/a12w_sdm10/build_t0.json --apply --batch A`（T0：4×u16 → 4/1/4/1）
   - `work/a0_area/build_a0_area.json --apply --batch A`（A0 → 6064/334/334）
   - `work/sdm18_8e/build_sdm18_8e.json --apply --batch A`（SDM18+0x8E=01）
   - `work/nop_37dce8/build_nop_37dce8.json --apply --flags 1`（NOP-1）
   - `work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1`（NOP-2）
   - **无 A1**。
4. 在 `work/s9port/probe/v95geom3/`：`stage_v95geom3.py --plan-only` → `--apply --batch a --wait-done 60 --allow-baseline-mismatch`（期望 `DONE=0x5A5AA5A5 STATUS=0 APPLIED=3`）→ `--apply --batch b ...`（APPLIED=2）；回读 cave/4 hook 字/洞预读 0。
5. **电源周期（不拔电池）** → 普通模式：FULL 16:9 **59.94p**，F1.8、AF-C 不半按、目标动；**预览 10 s → 录 10 s → 停止**。
6. 电源周期 → PLAY+AF-ON 服务模式 → `.venv-mac/bin/python read_v95geom3.py --apply --mode 60p --out <workdir>/work/round11/geom3_read_60p.json`（`--anchors` 可选，仅旁证）。
7. 按 §3.2/§3.3 先读有效性，再读 `sen_hmix`，再对表。**读完拔电池**清探针/洞（别让 cave/hooks 留到下一轮）。
8. 同级记录行为：取景是否左半、录 10 s 是否正常、文件 1920×1080、AF/PD 现象（用于和读数对账）。

### 5.2 组 B · 30p 对照（可选，**另一次**拔电池冷启动）

- 只装 **`361 A/B + T0 + A0`（3 项）**（**不装** SDM18+0x8E / NOP-1 / NOP-2 / A1）→ geom3 批 A→批 B → 电源周期 → **29.97p** 预览 10 s + 录 10 s → 读 `--mode 30p` → `geom3_read_30p.json`。
- 用途：验证探针/显示面在健康态（`30P_CONTROL`、D/slot 960）；**不能替代 60p 判 H3**——30p 走原生 eSM34→T0[34]=1→SDM1 h1v1，是另一条链（u148/flow §2A）。
- 结论：**先做 60p 组**（它一问就分 H3/H3′-out）；30p 对照只在 60p 读完还有时间/要证明探针无误时做。

### 5.3 触发/时序注意

- CE hook（RSZ `0xA7400C` / SEN `0xA846A4`）在**配置/建流时**执行；必须在进入普通模式前已装好（服务模式装 → 电源周期 → 普通模式）。若 `rsz_n=sen_n=0` → `ENTRY_NOT_REACHED`，不是假设错：需重装/改触发时机再跑。
- 60p 组一包同时采“预览+录 10 s”；若快照跨态、`n` 小，记录 `n` 与末次快照；必要时下次拆 preview-only / record-only 子臂（各自冷启重装）。
- 不读 `0x16003000` MMIO（主判据是 DRAM 影子）；不读 `0xC_9F…` 窗口（Y/C 守卫失败就跳过）。

---

## 6. 若 v95geom3 显示 H3 假设错误 → 备选路线

| 读数 | 备选路线 |
|---|---|
| **`H3OUT_SRC_FULL_OUT_HALF` 且 `sen_hmix≠0`** | **H3-c**：找 `ctx+0x430` 的源（`begin_in` 侧 `ldiv_hmix_mode`；旧口径 `begin_in+0xB30`（355 打印器映射）/`+0xB34`（evf_ce_imgpipe）有分歧，**读前先对打印字段名**）：清 hmix→0 → 看 `global_out.W` 是否回 6084；风险：h-mix 影响相位/PD，需 AF/PD 回归。 |
| **`H3OUT_SRC_FULL_OUT_HALF` 且 `sen_hmix=0`** | **H3′-out（CE 输出侧）**：读 `strip_info_w`(+0xE8)、`global_out`(+0x94)、`rsz_siw0`；考察 `rsz_out`（MEM `ctx+0x688+0x94..0xA0`，u192§1.4）、MEM `ctx+0xD84` 的 5×16B 表（下游 `global_out` 来源，0xA7306C–E4）。写者未定；下一包读 MEM/RSZ 或沿 `0xA730D4` 找写者；再评估改输出侧（低风险）。 |
| **`H3_FULL_AT_RSZ_LDIV_MIXED`** | 先读 `ctx+0x3F8` 整块：若仅 IHW 旧 → **H3-d**：`ctx+0x3F8+0x0E`→6088–6092（注意 4B 对齐/不要改到 IV=ctx+0x404）；若 OHW0/OVW 也旧，记得实际 HAL 值已被 img_in 覆盖（§3.4），别误判。 |
| **`H3_LDIV_STALE`** | 同上（三件套全 h2 → 先看 IHW；若源头是 `img_W=3042` 等则先走 H3-a/b）。 |
| **`H3_FULL_AT_RSZ_YC_FILL`** | 全宽配置 + 缓冲右半填 0：先核 Y base/stride（`d_ybase/d_stride`）与 display apply 时刻；再 `--anchors`/重采样；若确为填充→数据半幅（生产端）或显示只写半幅。不属于“改 1 字段”可解。 |
| **`H3_FULL_AT_RSZ_YC_IMAGE`** | CE 配置与缓冲均全宽 ⇒ H3/H3′-out 在 CE 链上**不成立**。转：显示面/VOU/MONI 源窗（旧 398/421 读点，注意旧 VOU 无守卫读曾黑屏，**不要无守卫读**）、或复核“左半”行为是否仍在（配置/行为时点不一致）。 |
| **`H3_FULL_AT_RSZ_YC_UNKNOWN`（d_yc_ok=0）** | 先让 Y/C 守卫过（W/stride/base 顶字节）；或换 CH0 D 站时机再采；在拿到 Y/C 前不下 H3 结论。 |
| **`OVW_2418` / `OVW_2052` / `OVW_1744` / `OVW_1376`** | 模式/竖窗错配：查 SDM10 手改是否被覆盖、SDM/影子来源（h1v1 SDM11 类 / SDM7 / SDM18 / h3v3）；不是“改宽度字段”能解。 |
| **`ENTRY_NOT_REACHED` / `PROBE_BLIND` / `NO_HOOKS_HIT`** | 重装/重触发：cave sha、hook 字、洞预读、DONE；在流建立前装好；必要时拆 preview-only/record-only 臂。 |
| H3 数据半幅成立但改不动（写者找不到） | 退路：① `T0[46] 10→7`（满幅，失 PD/1080，仅诊断）；② `row109.eSM 46→42`（未试，预览 config→h2v2 满幅，保文件链；高连带）；③ 等下一轮定位 writer 再改。**不**用显示表/MMIO 硬改。 |

---

## 7. 风险 / 回滚

- **DRAM only**：cave `0x4_1CA38900`(864B) + 洞 `0x4_1A017800`(512B) + 4×4B hook 字；**不碰 loader/NAND/启动区/L96**；NAND 零写。
- **回滚**：**拔电池冷启动** = 清 DRAM cave/hooks/洞 + EL3 写桩；无持久改动（不写 `/dev/nvmd0`，不写 eep/NAND）。warm 电源周期亦清 EL3 写桩（SOP）。
- **探针互斥**：geom3 与 25 个旧包同 cave/同洞（含 v95geom2/geom/evf2/…；近期 v6gate/p01 类也跑过）。**安装前必须拔电池**；`stage_v95geom3.py` 不内嵌 restore；half-installed/旧 live 一律拒绝。
- **写字段的额外风险**（若要试 §2.3 字段）：可能影响 **PD 相位/产数、1080 文件、录制、30p、静照**（同一条 CE/SEN 链也被录制/af 消费）；需同轮行为回归（30p/静照/1080/AF/F1.8-vs-F22）。改错可能花屏/黑屏/fatal → 拔电池。
- **probe 触发误判**：`rsz_n` 计数非原子 RMW；`ENTRY_NOT_REACHED`/`cave` 不符时不要下结论；`d_yc_ok=0` 时 Y/C 不可用；`--anchors` idle 快照只作旁证。
- **禁令**：不无守卫读 `0xC_9F…`/旧 VOU/LDIV MMIO；不投显示表/VdOut/descB/TG/`0x1_0FABD318`/`0x102C4D0/0x102C6E0`/PUB/GW 盲改；不碰 T0[42]、row109 无预检；不打/不重写 eep；**不改固件镜像/不刷机**。
- 本轮**没有执行**任何 stage/apply/写操作；此文件只是离线评估。

---

## 8. 结论 + 不投清单

### 8.1 结论（≤6 条）

1. **H3 的代码链已钉到“字段级”**（◆ 指令）：`strip_num`（SEN entry +0x138）决定 OHW 分支；`img_in.W/H`（+0x38/+0x3C）→ `h_pix[0]`/`OHW[0]`/`OVW`；`ctx+0x430` hmix≠0 会把 `global_out.W` 直接 >>1（**本次新发现**，0xA91418–28）。显示侧不可能产生 3042。
2. **修法字段排序由 geom3 定**：**H3-a→`strip_num→1`**；**H3-b→`img_in.W→6084`（+`img_in.H→1370` 配套）**；**H3-c→关 hmix**；**H3-d→`ctx+0x3F8+0x0E` IHW→6088–6092**。不知道形态时不要四个一起改。
3. **静态写者/时机**：`strip_num` 在 `0xA91BD8` 每次当场重算（Σ 上游 `ctx+0x24`），`+0x138` 预写无效 → 只能改上游或 hook；`img_in` 与 LDIV 影子在 CE 区无 writer（○），需下一轮追或 live；`OVW/OHW0` 的实际 HAL 值由 `set_config` 用 `img_in` 覆盖，**geom3 的 shadow 值不是实际写入值**（§3.4）。
4. **v95geom3 是唯一能一枪定 H3-a/b/c/d vs H3′-out 的现成包**，但必须先拔电池、六项、geom3 A/B；**先 60p，不要先 30p**。读时手动看 `sen_hmix`（自动 verdict 不纳入）。
5. **没有更简单的干净修法**：`T0[46]=7` 满幅但失 PD/1080（诊断）；A1 已证伪；`row109→42` 未试高连带；显示/表全负。**H3′ 的显示层版本已排除**，只留 H3′-out 待 geom3。
6. **不投清单**：见 §8.2。回滚=拔电池；NAND 零写。

### 8.2 不投清单（当前证据下）

- 显示表 `0x1_1EAD8370`、VdOut `0x1_1EAF1280`、descB、TG、`0x1_0FABD318`、`0x102C4D0/0x102C6E0` 裁剪、PUB/GW：已证伪（u182/u200 复核）。
- 直接写 LDIV MMIO `0x16003000+…`、LRSB、h-mix 开关盲改：无回滚/不透明；H3-c 应从 DRAM 源下手。
- 4 个字段一起改 / 在 `strip_num` 仍 2 时先改 img_in / 只改 shadow OVW 当修法：会半新半旧/被覆盖，不能归因。
- `T0[42]`、SDM18 原地 h1v3、41×19/41×13 网格、T0[46] 10→23 当修复、`in.H` 单独当宽度修法。
- `A1`（已证伪）、`sdm8c/sdm7c`、`W06/W34`、`E4`、`h-mix` 相位假设的其它旧补丁（与取景修法无关的，不混）。
- 无守卫读 `0xC_9F…`/旧 VOU；写 NAND / eep / 固件包（红线）。
- 把 `H3_LDIV_STALE` 没命中当作“LDIV 影子没问题”（只有 `H3_FULL_AT_RSZ_LDIV_MIXED` 可能才是 IHW 旧）。

---

## 附 A · 本次新静态证据（file 偏移 / 原字节）

| 项 | file | 字节 | 说明 |
|---|---:|---|---|
| hmix→global_out 折半 | `0xA91418` | `613044b9` | `ldr w1,[x3,#0x430]`（x3=ctx） |
| | `0xA9141c` | `81000034` | `cbz w1, …` |
| | `0xA91420` | `019c40b9` | `ldr w1,[x0,#0x9c]`（=global_out.W） |
| | `0xA91424` | `217c0153` | `lsr w1,w1,#1` |
| | `0xA91428` | `019c00b9` | `str w1,[x0,#0x9c]` |
| strip_num ← Σ上游ctx+0x24 | `0xA91ad4` | `c702000b` | `add w7,w22,w0` |
| | `0xA91ad8` | `f61c0012` | `and w22,w7,#0xff` |
| | `0xA91bd8` | `16e00439` | `strb w22,[x0,#0x138]` |
| set_config 读 strip_num | `0xA84eac` | `24e04439` | `ldrb w4,[x1,#0x138]` |
| strip 分支 | `0xA84f28` | `1f070071` | `cmp w24,#1` |
| OHW0（>1 分支） | `0xA84f3c` | `01504179` | `ldrh w1,[x0,#0xa8]` |
| OVW←img_in.H | `0xA84fd0` | `00784079` | `ldrh w0,[x0,#0x3c]` |
| | `0xA84fd4` | `e0630679` | `strh w0,[sp,#0x330]` |
| IHW←ctx+0x406 | `0xA84fbc` | `c00e4879` | `ldrh w0,[x22,#0x406]` |
| OHW0←img_in.W（≤1 分支） | `0xA85994` | `003840b9` | `ldr w0,[x0,#0x38]` |
| | `0xA85998` | `e0870679` | `strh w0,[sp,#0x342]` |
| 影子块拷栈 | `0xA84914` | `d8e20f91` | `add x24,x22,#0x3f8` |
| RSZ det 复制 strip_num | `0xA73148` | `e0e20439` | `strb w0,[x23,#0x138]` |
| | `0xA73238` | `e0e20439` | 同（type0xF 分支） |
| `set_config` 入口 | `0xA84660` | `ff0314d1` | `sub sp,sp,#0x500` |

> 全段扫描证据：0x9C5000–0xAB6000（CE imgpipe 区）非 SP store `imm∈{0x30,0x34,0x38,0x3c}` 无一条落在 SEN dispatcher/`set_config`/`update_addr`（0xA90F90–0xA94000、0xA84660–0xA8C760、0xA82E40–0xA84660）；`ctx+0x3F8` 同区无 store（只有 `0xA84914` 读）。→ `img_in`/影子 writer 在 CE 区外（○）。
> 另：`ctx+0x430` 相关还有 `0xA8ABA8`（hmix≠0 时对 `x25+0x198/+0x20c` 做 `add w1,w1,w1`）与 `0xA8ADE8`、`0xA8BC48` 分支 → hmix 的影响是“乘法 ×2/折半”族，不仅是相位；读 `sen_hmix` 是必要的（◇）。

## 附 B · 证据等级与未决

| 命题 | 等级 | 依据 |
|---|---|---|
| `ctx+0x430` ≠0 → `global_out.W = img_in.W/2` | ◆ 指令 | 0xA91418–28（本文） |
| `strip_num` 由 Σ 上游 ctx+0x24 在 0xA91BD8 写入 | ◆ 指令 | 0xA91AD4–D8 / 0xA91BD8（本文） |
| `set_config` 用 img_in 覆盖 OVW/OHW0、IHW 取 shadow | ◆ 指令 | u200 §2.3 + 0xA84FD0/0xA85994/0xA84FBC（本文复核） |
| h1v3 应 `img_in.W=6084/H=1370/strip=1`；LDIV `6088–6092/6084/1370` | ◇ | u200 §1.5/§2.4；361 SDM10 字段 |
| 60p 当前实际读数（是哪一形态） | **○（待 v95geom3）** | 本轮未上机 |
| `img_in` / `ctx+0x3F8` / `ctx+0x430` 的 writer | ○ | CE 区无 store；下一轮追（请求层/容器 init）或 live 断点 |
| h1v3 时 h-mix 实值（应 0） | ○ | 服务模式 idle `b34_hmix_mode=0` 不算；录制期未读 |
| `img_in.W` 是 6084(H_win) 还是 6064(Hact) | ○/◇ | 旧 LDIV OHW=6084 倾向 H_win；geom3 若读 6064 也算 full 级 |
| H3 是主因 vs H3′-out | ◇（H3 优先） | u200 §4.1 + 本文；须 geom3 裁决 |

## 附 C · 勘误区 / 与任务书的小出入（诚实）

1. 任务里点名参考的 `h3_hidden_20161215.md (u139)`、`evf_kh_20161215.md`、`u150–u151 探针` 在 `work/round11/` **找不到对应文件**（`ls`/`find` 均无）。最接近的 `h3_shadow_60p.md`（u139）是 **AF 环 `0x37DE40` 的“H3 影子”**，与 EVF 的 H3 **不是同一个 H3**（`evf_left_half_deep.md` §0 已明确区分）；两者未混用。
2. 任务书的“h1v1 6088-6092/6084/2418/1370”里 `1370` 是 **h1v3** 的 OVW；`2418` 才是 h1v1（SDM11）——以 u200 §2.4 为准。
3. `h3_hidden` 等的缺失不影响本报告：H3 机制/字段/判据全部来自 `evf_h3_decompile.md`(u200)、`evf_ce_imgpipe.md`(u192)、`geom3_probe_plan.md`(u203)、`v95geom3/README`(u203)、`evf_lefthalf_fix.md`(u148)、`evf_left_half_deep.md`(u158)、`evf_upstream_3042.md`(u182)、`flow_master_v3`/`chain_full_v4`/`ONCAMPAIGN` 与本次 capstone 复核。
4. 旧文档里 `begin_in` 的字段偏移口径有分歧（`ldiv_hmix_mode`: 355 打印器映射 `+0xB30`；138 报 `+0xB39`；evf_ce 写 `+0xB34/+0xB38`）；**未采 live，不据此定地址**；要用时先按 355 §2.3 的打印器映射核对。

## 附 D · SEN entry 地址速查（PA = `0x4_17875938 + idx*0x2D0`）

| idx | entry PA | `+0x38` img_in.W | `+0x138` strip_num |
|---:|---|---|---|
| 0 | `0x4_17875938` | `0x4_17875970` | `0x4_17875A70` |
| 1 | `0x4_17875C08` | `0x4_17875C40` | `0x4_17875D40` |
| 2 | `0x4_17875ED8` | `0x4_17875F10` | `0x4_17876010` |
| 3 | `0x4_178761A8` | `0x4_178761E0` | `0x4_178762E0` |
| 4 | `0x4_17876478` | `0x4_178764B0` | `0x4_178765B0` |
| 5 | `0x4_17876748` | `0x4_17876780` | `0x4_17876880` |
| 6 | `0x4_17876A18` | `0x4_17876A50` | `0x4_17876B50` |
| 7 | `0x4_17876CE8` | `0x4_17876D20` | `0x4_17876E20` |

> 用 v95geom3 的 `sen_pipe_idx` 取对应行（`rsz_pipe_idx` 同法；`+0xE8`/`+0xA8` 按公式加）。

---

*只写本文件；未改其它文档；未连相机、未跑 stage/apply、未写 DRAM/NAND。*
