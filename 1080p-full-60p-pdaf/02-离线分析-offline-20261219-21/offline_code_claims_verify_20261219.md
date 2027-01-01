# round11 · offline 红队：8 条关键代码断言的反汇编复核

> 2026-12-19 18:03–18:22｜独立审计 `code-claims-verify`｜**只读离线**：未连相机、未跑 QEMU/stage/apply，未写 NAND/EEPROM/DRAM；**只写本文件**。
> 对象：`work/compress_pr_app.bin`，sha256 前 16 `75a4946f2b762f0b`；capstone 5.0.7；**file** 地址照抄报告（VA=file+`0x1_1CA36000`）。
> 复核文本：round11 最新 6 份（`offline_s30_freeze_reinterpret`、`offline_branch_i_forensics`、`offline_hdr_semantics_writer`、`offline_tpdaf_44b_mechanism`、`AF_PRINCIPLE_FINAL_V2`、`offline_c5_gate_2e9c60`），另参 `offline_sdm13_shape_mechanism`（H 三元组原文）。
> 级：**◆** 本轮逐指令复核成立｜**◊** 部分成立（措辞/数值要改）｜**○** 未证/保留｜**✗** 与代码相反。机器码为 capstone 打印的 LE 字节序。

---

## 0 一页纸

**总裁决：8 条 = 6 条 ◆ 成立 + 2 条 ◊ 部分成立（#4 的对齐公式、#6 的「IV0 拷贝」）；0 条方向相反；没有会翻转主结论的致命错。**

必须回填的两处错：
**(A) 0xA13770 不是裸 `align_up(X−h, IntervalH)`。** 代码先把 X−h / Y−v 求出（`0xa1394c/50`），但格点锚点是**匹配到的 type-3 对象的 +0x30 / +0x34**（`a13904/08` 读 `[x0,#0x30..#0x3c]` → `a13958 mov w6,w10`、`a1395c mov w5,w3`；**不是 h**），而且是双向贴：`0xa13960 cmp w24,w6; b.ge 0xa13d54` → 当 X−h ≥ 锚点走 `0xa13d5c..74` **向下**贴，只有 `< 锚点` 才走 `0xa1396c..7c` 向上贴（Y 同构：`0xa13980`→`0xa13ef8`）。若把锚点当 0（裸对齐的隐含假设）代入 SDM13 (13,85,2,12)、h=1：w24=12 → `a13d5c..74` 贴成 **0**（不是 12）。锚点 type-3 对象在共享 RAM（不在镜像），h/v 也从未 live 读 ⇒ `tpdaf_44b` §4.2 的 12/84/232/236 那列无依据，**先撤回/标 ○**。定性句「起点先用 X−h/Y−v 再按 IH/IV0 对齐」仍对。
**(B) d1/d2 不是 tPdaf.IV0 的拷贝。** 代码里是 4 个互不相干的字段（d1=out1[3]、d2=out2[3]）；「d1=IV0」只在原生 7-wide 的 SDM 数值上相等（SDM13 现镜像 12=12=12），SDM10-A 的 1≠4 是破例。应写「原生 7-wide 上数值巧合相等」，不能写「拷贝」。

| # | 断言 | 裁决 | 关键指令（file + 机器码） | 与报告的出入 |
|---|---|---|---|---|
| 1 | 支(i) 门是 ∀ | **◆ 成立** | `37abf0 29919f1a csel w9,w9,wzr,ls`；`37a770 a9130035 cbnz w9,0x37a9e4` | 无（旧文 ∃ 错）。摘要句省略了恒真的 `[sp+0x98]>W+0x5C9C` 一项（报告 §1 已写） |
| 2 | s98=5 冻结 | **◆ 成立** | `389bb4 35e6ff34 cbz w21,0x389878`；`389bdc 31e5ff97 bl 0x3830a0`（全镜像唯一 caller） | 无 |
| 3 | +0xC5 门 | **◆ 成立** | `8ce034 f313991a csel w19,wzr,w25,ne` → `8ce038 b3060039 strb w19,[x21,#1]`；`8a5b8c 60044039` → `8a5b94 400b0034 cbz` | 无（+0xF8 的 bit15/13 例外报告已写） |
| 4 | 0xA13770 | **◊ 部分成立** | 校验/4×9 全中；对齐 `a13960 1f03066b cmp w24,w6`→`a13964 54001f8a b.ge`→`a13d5c..74` | **格点锚点是匹配 type-3 对象的 +0x30/+0x34，不是 0 也不是 h**；≥锚点向下贴；12/84 数值例撤回 |
| 5 | H 三元组 | **◆ 成立**（negative 段 ◊） | `7f2b7c..a8`（8A=1→out[6]）；`7f2b28..64`（8A=0→rectH//d）；`7f1cfc`→`7f1d00 b.ls`；`89d32c 5a03030b add w26,w26,w3` | 「4 MiB」字面值不在 0x89AD40 里（比的是 ctx+0x240 的 size）；Σstride·H 的 stride 未重推 |
| 6 | d1/d2 | **◊ 部分成立** | `7f2b30 0008c11a udiv w0,w0,w1`（d1）、`7f2b40`（d2） | 行除数 ✓；「= IV0 的拷贝」不成立（不同字段，只是原生数值相等） |
| 7 | 0x896D00 44B | **◆ 成立** | `8cdf94..c4` 搬运；`a137d4 05184629 ldp w5,w6,[x0,#0x30]`；`a13900 a51c0034 cbz w5,0xa13c94` | 无 |
| 8 | 0x2E9C60 XTK | **◆ 成立**（加限定） | `2e9c60 a4391a94 bl 0x9782f0`；`2e9d08`/`2e9d24` 只读 IV0/Y | 0x8BCAB0 里 `8bcb2c 60164339 ldrb w0,[x19,#0xc5]` 是 **sfw 状态对象**字段，不是 modeRecord+0xC5 门；「路径无 +0xC5 检查」应写「无 44B 门控」 |

---

## 1 支(i) 门是 ∀ —— **◆ 成立**（旧「∃j」错，本轮新文对）

```
37a6ec  3f00006b  cmp w1, w0            ; w1=[sp+0x98]=floor(64/Xc); w0=u16[W+0x5C9C]
37a6f0  e9979f1a  cset w9, hi            ; w9 = (w1 > w0)   [unsigned]
37a6f4  7f010071  cmp w11, #0
37a6f8  29119f1a  csel w9, w9, wzr, ne   ; w9 &= (w11 != 0)
37a6fc  49260035  cbnz w9, 0x37abc4      ; 只有 w9==1 才进「∀ plane0」循环
...
37abcc  3f00196b  cmp w1, w25            ; w25=0x7fff (37a1f0 528ffff9)
37abd0  20010054  b.eq 0x37abf4          ; 0x7FFF → 不算 valid，跳过
37abdc  64a00051  sub w4, w3, #0x28      ; w3 = [sp+0x140+4*w20] = ref
37abe0  3f00046b  cmp w1, w4
37abe4  03010054  b.lo 0x37ac04          ; p < ref−40 → mov w9,#0 (从 37ac04) → 回 37abf4
37abe8  63a00011  add w3, w3, #0x28
37abec  3f00036b  cmp w1, w3
37abf0  29919f1a  csel w9, w9, wzr, ls   ; p <= ref+40 ? 保留 w9 : 0
37abf8  1f1000f1  cmp x0, #4
37abfc  61feff54  b.ne 0x37abc8
37ac00  c0feff17  b 0x37a700             ; 回 w3 簇计数（0x37a700–76c 不改 w9）
37ac04  09008052  mov w9, #0
...
37a770  a9130035  cbnz w9, 0x37a9e4      ; 支(i) 插队：跳过簇支
37aa3c  23008052  mov w3, #1             ; 硬写 w3=1
```

- `w9` 在 `0x37a700–0x37a76c` 的簇计数段**无任何写**（逐条扫 `w9`）；清 0 后后面 in-range 的 `csel w9,w9,wzr,ls` 第一操作数是 w9=0 → 救不回。所以出循环 **w9=1 ⇔ (w1>w0) ∧ w11≠0 ∧ ∀ j(plane0[j]≠0x7FFF → ref−40 ≤ plane0[j] ≤ ref+40)**。
- `w11` = plane0≠0x7FFF 的个数（`37a548 cmp w4,w25`，`37a550 add w11,w11,#1`）；`w25=0x7fff` 来自 `37a1f0`；只有 `37a6fc` 一个入口进 `37abc4`（全函数唯一引用），没有别的旁路。
- `[sp+0x98]` 的来历：`379e4c` 造 d1=64.0（`0x4050000000000000`）→ `379e68 fdiv d0,d1,d0` → `379e6c fcvtzs w1,d0` → `379e74 str w1,[sp,0x98]` (e19b00b9)。数据侧 d0 0.0557–0.0790 → 64/d0 810–1149 > 500，**恒真**（数据范围沿用 NS6 读数，本轮未重测）。
- **裁决：∀ 对、∃ 错**。摘要「w9=1 ⇔ w11≠0 ∧ ∀」省略的那一项恒真，报告 §1 有写，可接受。

## 2 s98=5 冻结 —— **◆ 成立**

- 表字节：file `0x1148AE8+5·8=0x1148B10` == `05 00 00 00 00 01 00 00` → **b5=1(w20)、b6=0(w21)**；`3894f8 1b104039 ldrb w27,[x0,#4]`、`3894fc 14144039 ldrb w20,[x0,#5]`、`389500 15184039 ldrb w21,[x0,#6]` → x0=T[98]+8·s98（`3894ec add x1,sp,#0x68`；`3894f0 ldr w0,[x24,#0x98]`；`3894f4 add x0,x1,x0,lsl#3`）。
- `389acc f4ecff34 cbz w20,0x389868`；w20=1 落空 → `389ad4 0ffaff97 bl 0x388310`、`389ad8 97fff8aa bl 0x387d80` 照跑。
- `389bb4 35e6ff34 cbz w21,0x389878`；w21=0 → 跳过 `389bdc 31e5ff97 bl 0x3830a0`。**全镜像 BL 扫描到 0x3830a0 的 caller 只有 0x389bdc 这一条**。
- **S30 写点**：detail 扫 0x380000–0x38b000 里 base=x26（S）的 store 0x28..0x38 位移：只有两条写 +0x30 —— `3830f8 b9003341 str w1,[x26,#0x30]`（S0=0 支，`3830d0 ldr w0,[x26]; 3830d4 cbnz → 0x3837fc`）和 `38382c b9003341 str w1,[x26,#0x30]`（S0=1 支，前一条 `383824 79c18281 ldrsh w1,[x20,#0xc0]`）。另有 `384a70 str w1,[x4,#0x30]` 是 `[x4]`，不是 S。
- **w20=1 后照更**（都在 0x388310 体内）：`388538 a1720e29 stp w1,w28,[x21,#0x70]`（S70/S74）；`388984 1c0700b9 str w28,[x24,#4]`（S+4）；`388a04 1cb000b9 str w28,[x0,#0xb0]`（S+B0）；`38894c/954` 读 [x24,#0x70]/[0x72] → `388950/958` 写 [x24,#0x12]/[0x14]（S12/S14），前置 `388938 ldrb w0,[x24,#0x10]; 38893c cbnz 0x388bd8`（S+10==0，报告已注）。**成立。**

## 3 +0xC5 门 —— **◆ 成立**

- `8a5b8c 60044039 ldrb w0,[x3,#1]` → `8a5b94 400b0034 cbz w0,0x8a5cfc`；caller `896800 a3120391 add x3,x21,#0xc4` → `896810 dc3c0094 bl 0x8a5b80` ⇒ x3=modeRecord+0xC4，[x3,#1]=**+0xC5**。
- 写者 0x8CDEC0：x21=第五参 = modeRecord+0xC4（`896e7c add x12,x19,#0xc4` → `896e80 mov x5,x12`）。
  - `8cdf24 991c0012 and w25,w4,#0xff`，w4=`896e84 3942ebe4 ldrb w4,[sp,#0xba]`；sp+0xba 由 `896e40..896e4c bl 0x9782c0` 抄 SDM+0x8A..0x8E（`983630` 逐字节读 `[x0,#0x8a..#0x8e]`）⇒ **w25=(SDM+0x8C)&0xff**。
  - 前置：`8cdef0 ldrh w1,[x22,#0x8da]` `8cdef4 tbz w1,#1` → 继续；否则 `8cdef8/fc` 双清 0 返回。`8cdf30 bl 0x952740; 8cdf34 tst w0,#0xff; 8cdf38 b.ne 0x8cdf80` → 双清 0。
  - mode=0 支：`8cdf54 cbnz w23,0x8cdf74` 落空 → `8cdf58 mov w0,#0; 8cdf5c bl 0x2dfc30; 8cdf60 strb w0,[x21]`（写 +0xC4）；`8cdf64 ldrh w0,[x22,#0x8da]; 8cdf68 tbz w0,#0xb,0x8ce02c`（bit11=0 才继续）。
  - `8ce02c bl 0x936730; 8ce030 tst w0,#0xff; 8ce034 csel w19,wzr,w25,ne; 8ce038 b3060039 strb w19,[x21,#1]` ⇒ **+0xC5 = (0x936730()==0) ? w25 : 0**。若 bit11=1 → `8cdf6c strb w19,[x21,#1]`（w19 此时为 0）→ 0。✓
  - mode=0 不调 0x4FCD40（它只在 `8ce004`/`8ce054` 等支；mode 分派 `8cdf3c..8ce078`）。报告列的六条件与代码一致。
- **+0xF8 派生自 +0xC5**：`896ecc add x0,x19,#0xf8`；`896ee8 ldr x8,[sp,#0x78]`（=x19+0xb0，`896e78/9c`）→ `896eec ldrb w1,[x8,#0x15]` = **+0xC5**；`896f00 bl 0x8ce140`；`8ce18c and w25,w1,#0xff` → `8ce1e0 strb w25,[x19]`（+0xF8=+0xC5）。例外确如报告：`8ce1f4 tbnz #0xf → 8ce2c4 w1=1 strb`；`8ce1f8 tbnz #0xd → 8ce2e0 strb wzr`；mode 0xA 另有 `8ce2ec`。**成立。**

## 4 0xA13770 —— **◊ 部分成立**（校验、4×9 中；对齐公式要改）

### 4.1 `0xA1DE20` 校验 —— 全中
| 断言 | 指令 | 判读 |
|---|---|---|
| req+0xC bit0=0 | `a1de38 ldr w0,[x2,#0xc]` `a1de3c tbz w0,#0` → 0xa1deb0；bit0=1 落 0xa1de98 → `mov w20,#3; ret` | ✓ |
| 1≤req+0x18≤0x40 | `a1deb0 ldr w0,[x2,#0x18]` `a1deb4 cmp w0,#0x40` `a1deb8 ccmp w0,#0,#4,le` `a1debc b.ne 0xa1defc` | ✓（w0=0 → ccmp 得 Z=1 → b.ne 不取 → 落错误支） |
| 0<IV0≤0x203F | `a1defc mov w2,#0x203f` `a1df00 ldr w0,[x19,#0x1c]` `a1df04 cmp w0,#0` `a1df08 ccmp w0,w2,#0,ne` `a1df0c b.le 0xa1df74` | ✓ |
| IV1≤0x203F | `a1df74 ldr w3,[x19,#0x20]` `a1df78 cmp w3,w2` `a1df7c b.le 0xa1dff8` | ✓ |
| IV1==0 ∨ IV1==IV0 | `a1dff8 cmp w3,#0` `a1dffc ccmp w3,w0,#4,ne` `a1e000 b.ne 0xa1e064`（w0=IV0） | ✓ |
| w1==2→w1=0→bl | `a1e004 cmp w1,#2` `a1e008 b.eq 0xa1e0c8` → `a1e0c8 mov w1,#0; a1e0d0 bl 0xa13770` | ✓ |

### 4.2 对齐 —— **格式与例子错**
- 事实：`a13794 ldp w24,w23,[x2,#0x10]`（X,Y）；`a13798 ldp w22,w21,[x2,#0x18]`（IH,IV0）；`a137d4 ldp w5,w6,[x0,#0x30]`（h,v）；`a1394c 1803054b sub w24,w24,w5`、`a13950 e902064b sub w9,w23,w6` ✓。
- 但接下来的 `a13904 ldp w9,w8,[x0,#0x30]` + `a13908 ldp w10,w3,[x0,#0x38]` 读的是**扫描命中的 type-3 对象**（x0 仍是它；type-2 的 h/v（w5/w6）只在 `a1394c/50` 被减）。`a13918..28` 重排（w10←w9、w3←w8、w7←w3、w2←w10）+ v odd 调整后，`a13958 mov w6,w10`、`a1395c mov w5,w3` ⇒ **锚点 w6=[type3+0x30]、w5=adj([type3+0x34])**；再 `a13960 cmp w24,w6` → `a13964 b.ge 0xa13d54`。
  - 若 X−h < w6（锚点 A6）：`a1396c..7c` 才向上贴（`w24 += ceil((A6−(X−h))/IH)*IH`）。
  - 若 X−h ≥ A6（一般情形）：`a13d5c 0603064b sub w6,w24,w6` … `a13d74 18138c1a csel w24,w24,w12,ne` 是**向下贴到不小于 A6 的格点**（余数 0 时取 w12=A6）。
  - Y 方向同构：`a13980..a139a0`（w21=IV0，w5=adj([type3+0x34])）与 `a13ef8..a13f18`。
- **数值反例**：取报告假设 h=1、IH=2、X=13 ⇒ w24=12；把锚点当 0（裸对齐的隐含假设）→ `a13d5c`: w6=12, w8=6→12, w12=0, w24=0, cmp eq → `a13d74` 取 w12=**0**。**不是 12**。锚点非 0 时其结果取决于 type-3 对象 +0x30/+0x34（共享 RAM，未读）；h/v 也未读 ⇒ 12/84/232/236 只是按 align_up 拍出来的数，不是代码结果。
- 结论：断言「先 X−h、Y−v，再按 IH、IV0 用 udiv/madd 对齐」**方向对**；写成裸 `align_up(·, IH)` **不成立**（格点锚在匹配 type-3 对象的 +0x30/+0x34；<锚点才向上贴，≥锚点向下贴）。`tpdaf_44b_mechanism` §4.2 的表要撤回/标 ○；「必需相 h/v」的结论不变（更强）。`pd44b_acceptance` §4.1 第 5 条已提过「相对基准并非裸 start」，本轮把它钉到具体字段。
- **4×9 阵列 ✓**：`a13a8c add x0,x3,#0x5c2` → `a13ab4 strh w6,[x0]`、`a13ab8 strh wzr,[x0,#0x24]`、`a13abc strh w6,[x0,#0x48]`、`a13ac0 strh w10,[x0,#0x6c]`，`a13ad0 cmp x2,#9` 循环 9 次 → 4 组 u16 在 +0x5C2/0x5E6/0x60A/0x62E（第 4 组用 w10 另值）✓。另 `a13a7c mov x23,#0x1d0` + `a13ae0 madd x25,x25,x23,x19` 有 0x1D0 步进的两块循环（未逐条展开）。

## 5 H 三元组 —— **◆ 成立**（negative 段 ◊）

- **+8A 开关**：`7f270c 83064039 ldrb w3,[x20,#1]`（x20+1=SDM+0x8A，来自 `89b744..` 的 copy：`9782c0` 把 SDM+0x8A..8E 写 sp+0x7c → `89b748` 取 [sp+0x80]→x20+0、`89b750` 取 [sp+0x7c]→x20+1）；`7f2b24 cbnz w3,0x7f27a4`；`7f27a0 cbz w3,0x7f2b28`；`7f27a8 b.eq 0x7f2b7c`（w3==1）。
- **+8A=0**（`7f2b28..64`）：`ldr w1,[x20,#0x10]; ldr w0,[x20,#0x58]; udiv; str [x19,#0xc]` → H0=rectH/d1；`+0x2c`→H1；重复写 [x19,#0x1c]/[#0x24] → H2=H0,H3=H1。**d1=x20+0x10=out1[3]、d2=x20+0x2c=out2[3]、rectH=x20+0x58** —— 从 `89b770..89b7c0` 的搬运（`sp+0x120..`=out1[0..6]，`sp+0x1d0..`=out2[0..6]）与 `89b7f4..89b810`（`[x21]` 4 words → x20+0x4c..0x58）核对。
- **+8A=1**（`7f2b7c..a8`）：x20+0x18→H0/H2、x20+0x34→H1/H3；由同一搬运 = out1[6]、out2[6]（x20+0x18←sp+0x18c=sp+0x12c=out1[6]；x20+0x34←sp+0x1a8←sp+0x1dc=out2[6]）。
- **w26**：`89d310 mov w26,#0`；`89d304 x0=x23+0x88`、`89d308 x4=x23+0x98`；`89d318 ldrb w3,[x1]`（x1=x19+0x3c，4 个 presence 字节）；非 0 → `89d328 ldr w3,[x0]`、`89d32c add w26,w26,w3`，x0+=4 至 x4（4 个 u32）。`89d348 cbnz w2 → 89ecf0` → `89ed30 mov w0,w26` → `89ed34 bl 0x89ad40`（x2=ctx+0x238, x3=ctx+0x240）。
- **4 MiB 门 `0x89ad40`**：`89ad40 ldr x4,[x2]`；`89ad44 cbz x4,0x89ad54`（ptr NULL → 清）；`89ad48 ldr w4,[x3]`；`89ad4c cmp w4,w0`；`89ad50 b.hs 0x89ad60`（size≥need 才保住）；否则 `89ad54 strb wzr,[x1]; 89ad58 str xzr,[x2]; 89ad5c str wzr,[x3]`。**「4 MiB」字面量不在此函数**（size=ctx+0x240 的运行值；报告引 4 MiB 来自别的读数），比较语义 ✓。
- **510 门 `0x7f1d08`**：`7f1cec add w8,w27,#1`；`7f1cf4 lsr w28,w8,#1`；`7f1cf8 sub w0,w28,#2`；`7f1cfc cmp w0,#0xfd`；`7f1d00 b.ls 0x7f1d6c`；否则 `7f1d08 mov w2,#0x10a` 报错。⇒ `(H+1)>>1 ≤ 255` ⇒ **H≤510** ✓（w27 为 pblm_pas 的局部 H，8A=1 支= `[sp+0xc0]/[sp+0xba]`，8A=0 支在 `7f1d28..` 另算）。同段 `7f1cc4/7f1cd8` 的 `(W+7)>>3−2≤0xfd` ⇒ W≤2040 ✓。
- **negative**：抽查 `388180 52800529 mov w9,#0x29`（41）、`3881a4 5100a463 sub w3,#0x29`、`3881ac 51004c84 sub w4,#0x13`（19）、`379ba0 d3422420 ubfx x0,x1,#2,#8`（76>>2=19）；phase 步进 `37a568/37a3b0 63b40011 add w3,w3,#0x2d`（45）。**41×19 / phase 索引写死、与 H 无输入的读法一致**；45×76 未逐条重推（原文引 `0x713840–0x713920` 区）；`w26` 的 4 个 u32 是否精确 = stride·H 未重推（原文引 443 §119.13.1；`4096×94=0x5E000` 的算术对）。
- 结论：**H 定义（+8A 两支）与 510/4MiB 门逐条成立**；「H 不进 41×19/phase 索引」抽查成立（◊ 非穷尽）。

## 6 d1/d2 语义 —— **◊ 部分成立**

- **「out1/out2 的行除数」✓**：+8A=0 支 `udiv` 的除数就是 d1（x20+0x10）、d2（x20+0x2c），结果写 H0/H2、H1/H3（`7f2b30/40/50/60`）。d1/d2 也进 `pblm_pas` 一致性门（报告引 0x7F1BF8…）。
- **「= tPdaf.IV0 的拷贝」✗（无代码依据）**：d1=out1[3]@+0xA4、d2=out2[3]@+0xB2 是独立字段（0xA4/0xB2），IV0=+0x96 在 `0x9782e0` 那条 getter 上，两处流没有 copy 关系。当前镜像 SDM13 body（`0x20C41A0`）实测：tPdaf=13,85,2,12,0 且 out1[3]=out2[3]=12，**数值相等**；SDM10-A 存盘 body（`work/a12w_sdm10/site_sdm10_body.bin`：tPdaf=13,235,2,4,0, out1[3]=out2[3]=1）**1≠4**。所以只是「原生 7-wide 上数值巧合」的规律，写成「= IV0 的拷贝」要改成「与 IV0 数值相等（原生 7-wide；SDM10-A 破例）」。
- 注：当前 `compress_pr_app.bin` 的 SDM 区已被多轮实验改写（0x20C3F60/0x20C41A0 一带多为 tPdaf=13/81–85/2/12，SDM10-A 原 body 已不在镜像里），故 SDM10-A 值用存盘 body 复核；SDM13 用当前镜像。
- 「d2 只是 out2 侧同一类行除数，不是列方向」——代码看不出列方向，**已用 `7f2b24` 的 +8A 分支确认走的是 H（行数）**。

## 7 0x896D00 的 44B 构造 —— **◆ 成立**

- 模板：`896e40 add x1,sp,#0xb8; 896e4c bl 0x9782c0` → `983630` 抄 SDM+0x8A..8E（sp+0xba=+0x8C）；`896e50 add x1,sp,#0xc0; 896e60 bl 0x9782e0` → `9837e0` 依次读 SDM+0x90/92/94/96/98 写 5 个 u32 到 sp+0xc0..d3；`896e64 add x1,sp,#0xd4; 896e70 bl 0x9782f0` → 4 字段（B 路用）。
- 搬运 `8cdec0`：`8cdf90 ldr w1,[x20]` → `8cdf94 str w1,[x21,#0x14]`；+4→+0x18；+8→+0x1c；+0xc→+0x20；+0x10→+0x24；`8cdfb8 ldr w0,[x20,#0x24]`→`8cdfbc [x21,#0x28]`；`8cdfc0 [x20,#0x28]`→`8cdfc4 [x21,#0x2c]`。x21=modeRecord+0xC4 ⇒ **请求 +0x10=X, +0x14=Y, +0x18=IH, +0x1c=IV0, +0x20=IV1, +0x24/+0x28=h/v fallback** ✓（+0x00..0x0F 由 `8cdf88/8cdf8c` 的 `stp wzr,wzr` 清零）。
- h/v 主源：`a137cc cmp w3,#2; a137d0 b.ne 0xa137e4` → `a137d4 05184629 ldp w5,w6,[x0,#0x30]`；`a13900 a51c0034 cbz w5,0xa13c94` → `a13c94 659a4429 ldp w5,w6,[x19,#0x24]`（仅 w5==0 回退）。**成立**。

## 8 0x2E9C60 = 产线 XTK 的 tPdaf 读者 —— **◆ 成立**（加一句限定）

- `2e9c54 bl 0x84d2d0`（SDM id 表）→ `2e9c58 add x1,sp,#0x120` → `2e9c60 a4391a94 bl 0x9782f0`（4 字段 getter，写 sp+0x120..0x12c）→ `2e9d08 ldr w3,[sp,#0x12c]`（IV0）、`2e9d24 ldr w1,[sp,#0x124]`（Y）、`2e9d18 sdiv w0,w2,w3`。全函数（0x2E9A40–0x2EA9A8）**只读 sp+0x124/0x12c，不读 sp+0x120（X）/0x128（IH）**。
- 链：`8bcbdc cmp w0,#0x1d` → `8bcbf0 bl 0x8a41f0` → `8a42b0 bl 0x2ef9b0` → `2efa30 bl 0x2e9a40`。BL 全扫：0x2e9a40 只有 0x2efa30 一个 caller；0x2ef9b0 只有 0x8a42b0；0x8a41f0 只有 0x8bcbf0。getter 0x9782f0 的 caller 全镜像仅 `2e9c60` 与 `896e70` 两处（「两个读者」对）。
- 44B：这四个函数里 BL 目标**无** `0x8a5b80/0x8a5d50/0xa1de20/0xa13770/0x8cd...` ⇒ 不经 44B、不受 modeRecord+0xC5 门控 ✓。
- **限定**：0x8BCAB0 自己有 `8bcb2c 60164339 ldrb w0,[x19,#0xc5]`（+ `8bcb34 bl 0x4fcd40` / `8bcbfc bl 0x4fcd60`）——x19 是 **sfw 检查状态对象**，这个 +0xC5 不是 modeRecord+0xC5。所以「路径无 +0xC5 检查」应改成「无 44B 的 modeRecord+0xC5 门控，也无 44B record/消费者」。

---

## 9 结论（有没有致命错）

1. **没有会翻转主结论的致命错。** 支(i)=∀（旧 ∃ 错）、s98=5 停 CALL 留旧值、+0xC5 真门、+0xF8 派生、H 定义与 H≤510、44B 构造/搬运、XTK 归属 —— **全部逐指令站得住**；「44B→P̄ 未证 ⇒ 3/10 ◇」「s98=5 停驱保持」「支(i) 未排除」等结论不受影响。
2. **两处要改的错（都属"局部数值/措辞"，不改方向）**：
   - **#4 对齐公式**：`align_up(X−h, IH)` → 实为锚在**匹配 type-3 对象 +0x30/+0x34** 的格点贴合（<锚点向上、≥锚点向下）；锚点当 0 时 (13,1,2) 得 0 不是 12。`tpdaf_44b_mechanism` §4.2 的 start 列与 `c5_gate` §4 的「startH=12、startV=84/232」应撤（或标 ○，待 live h/v 与 type-3 锚点）。
   - **#6 「= IV0 的拷贝」**：改「原生 7-wide 数值相等（SDM13/SDM1/SDM23），SDM10-A 1≠4 为破例；代码无 copy」。
3. **三句要收紧的话**：①「w9=1 ⇔ w11≠0 ∧ ∀」漏了恒真的 `[sp+0x98]>W+0x5C9C`（§1 有写即可）；②「4 MiB 门」的 4 MiB 字面量不在 0x89AD40（是 ctx+0x240 的 size 与 w26 比）；③「0x2E9C60 路径无 +0xC5 检查」应限定为「无 modeRecord+0xC5 门控」——0x8BCAB0 另读 sfw 状态对象自己的 [x19+0xC5]。
4. **○ 边界**：`[sp+0x98]` 恒真的 d0 范围（NS6 数据）未重测；w26 的 stride·H 精确等式只核到「4×u32 求和 → 0x89ad40」；45×76 未逐条重推；h/v 与 type-3 锚点字段的实际值都未 live 读；当前镜像的 SDM 区已改（SDM10-A 原 body 不在镜像内）。
5. **自检**：只写本文件；未连相机、未跑 QEMU；工具为 capstone 5.0.7 + Python 原位扫（BL caller / store [x26,#disp] / 分支目标）。sha16 `75a4946f2b762f0b`。
