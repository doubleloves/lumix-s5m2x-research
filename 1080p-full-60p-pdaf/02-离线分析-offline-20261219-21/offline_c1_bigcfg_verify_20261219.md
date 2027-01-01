# round11 · C1 读者链验证 —— bigcfg slot22 的 H_total 4184→6104 真能修「录制右 1/3 黑」吗？

> 2026-12-19 20:5x–21:0x｜子代理 `c1-bigcfg-verify`｜**只读离线**（未连相机、未跑 QEMU/Unicorn、未写任何字节）；只写本文件。
> 对象：`work/compress_pr_app.bin` V2.7（sha256 前 16 `75a4946f2b762f0b`，36,160,000 B，capstone 5.0.7）、`work/emuhandshake/x27/rtos_x27.bin`（sha256 前 16 `d5560d157761dd32`，file=VA−`0x1_0F926000`）。
> 口径：下文地址**全是 app file 偏移**（本报告「file」= 该偏移）；VA=file+`0x1_1CA36000`；PA=VA+`0x3_00000000`。RTOS 另标 file。等级：◆ 直读/逐指令｜◇ 强推断｜○ 未证｜✗ 已否。

---

## 0. 裁决（先写）

1. **◆ e1b 报告的「消费者 = CE LVDS init `0x10100E0`」对 H_total 不成立。** `0x10100E0` 反汇编全函数（`0x10100E0..0x1010464`）没有任何 `#0x0a/#0x2a/#0x4a/#0x6a` 的 bigcfg 读；它的 bigcfg 读点只有 `+0xe0/+0x160/+0x180/+0x278/+0x28c/+0x2a4/+0x2bc/+0x2ec/+0x304/+0x352/+0x384..0x398` —— 正好是 443 §7.1 那张「消费者」表列的那一串，**那张表本来就不含 H_total**。443 的「CE LVDS init 读 bigcfg」说的是「读 bigcfg 的另外 18 组」，不是 H_total。
2. **◆ 全镜像唯一按 4×0x20 窗口模式读四个 H_total（+0x0A/2A/4A/6A）的代码 = CE dispatcher `0x1013950` 的 expander `0x100d970` 的 type==0（LVDS）分支**（`0x100dca8..0x100de80`；4 条 `ldrh` 在 `0x100dd88/0x100ddd8/0x100de28/0x100de78`）。它读的源是 **`[[desc]+0x20]` = class 块 +0x20**，**不是** `desc+0x10` 的 bigcfg。静态 24 个 class 块全 type=1（`0x1EAFBDD0` 首字=1）且 class+0x20=0 ⇒ 该分支静态不可达（要 0x10100E0 被调用，先得 type=0）。
3. **⇒ C1 的「读→宽」因果链没闭合，不是「快闭环」。** C1 要生效必须两个未证的运行时条件**同时**成立：**A** 24 个 class 块运行时 type=0（走 LVDS init）；**B** class+0x20 指向 bigcfg（或与它同构的 4 窗表）。两者都 ○（本离线无 live 读数）。**不建议直接投 C1。**
4. **◆ 「H_total−H_start=4164」不是代码里的算式，是 SDM 恒等式**：SDM13 `+0x1e H_total=4184`、`+0x16 H_start=20`、`+0x14 H_win=4164`。**bigcfg 里没有 H_start**：24 槽只差 36 B（4×u16 H_total + flags/list），`+4/+6/+8` 三个 u16 24 槽恒为 `0x0101/0x0204/0x0004`（装不下 6/10/20 的 H_start）。全 app 也没有 `H_total−H_start` 的指令；宽度公式是 `0x8AE474–0x8AE480` 的 `W=SDM+0x3E(Hact)×SDM+0x24(h)=6064`。
5. **新落点（◇，比 C1 更该先读）**：LVDS init 里真正的「宽」寄存器是 **LHSIZE `0x16000C58+ch*0x200`** ← `0x1087950`，值来自 **`area`（`desc+0x20`→`0x1_1EAF3120`）的 `size[4]`（+0x18）**（`0x1010390–0x10103a4` → `0xac1570`→`0x10931a0`→`0x1087950`）；`LHSADD 0x16000C54` ← `area.pos[4]`（+0x10）。**若 live 读到 LHSIZE=4164 / area.size[ch]=4164，那才是「录制宽仍 4164」的直接源**（且「20」就是 LHSADD 的 H_start）。这条比 bigcfg 好读、好判。
6. **评分**：C1 由 4–4.5 → **1.5–2 / 10（◇ 链路断；不投）**。先做 §4 的 4 个只读；若 class type=0 且 class+0x20=bigcfg（同时成立）可回升 ~6/10；否则**跳过 C1 和 C1b**（C1b 同一条读者问题），去查 §2 的 CE area / LHSIZE / LDIV / img_in.w。

---

## 1. `0x10100E0` 的 bigcfg 访问全表（◆，逐指令）

入口 `0x10100E0`（w0=cmd, x1=desc, x2=expanded 0x510B 栈结构）；`0x1010100 ldr x23,[x1,#0x10]` = **desc+0x10 = bigcfg**（x23 一路不变，`0x101013c` 才 reload 返回）。随后：

| file | 指令 / 访问 | 用途（下游） |
|---|---|---|
| `0x1010154` | `add x0,x23,#0x160` → `bl 0xac6470` | 0x10929a0 一类（0x1e+…结构） |
| `0x1010168` | `add x22,x23,#0x2a4`；`0x1010174 ldr w1,[x22]` ×6 | `bl 0xac6720`（6 个 u32） |
| `0x101019c` | `+0x278` → `0xac6350` | — |
| `0x10101b0` | `+0x2bc` ×6×8B → `0xac68b0` | — |
| `0x10101fc` | `+0x2ec` ×6 u32 → `0xac6a50` | — |
| `0x1010228` | `+0x180` → `0xac6be0` | — |
| `0x1010254` | `+0x304` → `0xac6cf0` | — |
| `0x1010264` | `+0x352` ×6 → `0xac6f50` | — |
| `0x101027c` | `+0x28c` ×6 u32 → `0xac6590` | — |
| `0x1010288..0x10102e0` | `+0x384/+0x388/+0x38c/+0x390/+0x394/+0x398` 6×u16 → 5-bit 打包进 `[obj+0x1a0/+0x1a4]` | — |
| `0x1010308` | `+0xe0` → `0xac5d10` | — |
| `0x1010340` | **`madd x0,x21,x24,x23`**（x24=0x2c, x21=0..3）整块拷 0x2c B 到 `sp+0x54` → `0x1010384 bl 0xac1040` | ch0..3 每 ch 一份 0x2c 块 → shadow → `0x1093110`→`0x10878d0` |

**结论**：`0x10100E0` 对 bigcfg 的**显式字段**读点里没有 H_total；它只把 4×0x2c 的块**整块拷走**。这几块确实「含」H_total 字节：ch0=0x00..0x2b 含 `0x0a` 和 `0x2a`；ch1=0x2c..0x57 含 `0x4a`；ch2=0x58..0x83 含 `0x6a`；ch3 无。但是：
- 0x2c 块交给 `0xac1040` 拷进 shadow（`[0xac12b8]+ch*0x2c`），其即时消费者 `0x1093110`→`0x10878d0` 只取**低位域**：`[0]`→bits0-1（`+0x48=LVDSCTL1`）、`[4]`→bits4-6、**`[8]`→bits8-9（`bfi #8,#2`，只取 [8] 的 bit0..1；H_total 在 [8] 的高 16 位，不进）**、`[0xc]`→bit12、`[0x10]`→bit16、`[0x14..0x28]` 若干位 → 写 LVDSCTL1/CTL2/DATS。**H_total 位不进任何算术**。`0x10878d0` 是这条 shadow 的即时消费者；其它读者 ○（未穷举）。
- 而且 `0x10100E0` 整体是 **type=0 才调**（dispatcher `0x1013a58`），静态 24 个 class block type=1 ⇒ 静态不执行。

---

## 2. 唯一 4×H_total 读点：`0x100d970` type=0 分支（◆/◇）

### 2.1 链路

```
0x1013950 (CE dispatcher, w0=cmd, x1=desc; 0x10139b4 bl 0x100d970 → 得 sp+0x68 的 expanded 0x510B)
  ├ type=1 → 0x1010ff0 (SLVS-EC init)   [0x1013a1c]
  ├ type=0 → 0x10100e0 (LVDS init)      [0x1013a58]
  ├ type=2 → 0x10135e0；type=3 → 0x1012890
```

`0x100d970` 开头 `ldr x2,[x0]; ldr w2,[x2]`（x0=desc → `[desc]`=class → [class]=type），`cmp #1/#2/#3/#0`。**type=0 → `0x100da40 cbz w2, 0x100dca8`**。该路径上 x0 未被改写（全段只 `0x100da4c` 的 type=3 分支写 x0）⇒ `0x100dd40` 的 `ldr x3,[x0]; ldr x3,[x3,#0x20]` = **class 块 +0x20 指针**，不是 desc+0x10。

源块（若 = bigcfg 或同构表）的 4 个 u16 → 4 个输出「窗块」（每块 0x20B，4 套指针在 expanded `+0x48/+0x50/+0x58/+0x60` = dispatcher 在 `0x101396c/0x1013978` 填的 `sp+0x110/0x210/0x310/0x410` 四个 0x100B 数组）：

| 块 i | 读指令（file） | 源偏移 → 写入 |
|---|---|---|
| 0 | `0x100dd4c` `ldrh #4` → out+0x10；`0x100dd60 #6` → out+0x00；`0x100dd74 #8` → out+0x08；**`0x100dd88 ldrh w3,[x3,#0xa]` → out+0x18** | src+0x04/6/8/0A |
| 1 | `0x100dd9c #0x24`、`0x100ddb0 #0x26`、`0x100ddc4 #0x28`、**`0x100ddd8 #0x2a`** | src+0x24/26/28/2A |
| 2 | `0x100ddec #0x44`、`0x100de00 #0x46`、`0x100de14 #0x48`、**`0x100de28 #0x4a`** | src+0x44/46/48/4A |
| 3 | `0x100de3c #0x64`、`0x100de50 #0x66`、`0x100de64 #0x68`、**`0x100de78 #0x6a`** | src+0x64/66/68/6A |

（步长 0x20；`out+0x18`=H_total 的 4 份 → 四个块的第 4 个 u16）。之后 `0x100de80` 若源 `[0]`==3 再读 +0xc4..（bigcfg 的 +0=0，不符合；又一次对不上）。
源布局与 bigcfg 前 0x70B 逐字节同构（+4=0x0101、+6=0x0204、+8=0x0004、+0x0A=H_total、+0x20=1…）→ **◇ 这份表「就是 bigcfg 的 4 窗原型」**；但 **静态 class+0x20=0**，要它指到 bigcfg 得等运行时写（○）。

### 2.2 若该分支成立，H_total 到底去哪（◇）

`0x10100E0`（type0）`0x1010320–0x101042c`：`x20=expanded+0x48`，`x21=0..3`（`0x101042c cmp x21,#4`）——每次把 1 个 0x100B 数组复制到 `sp+0x80`，调 `0x101040c bl 0xac1780`（w0=ch, x1=数组）→ 存 shadow（`[0xac19d0]`+ch*0x100）→ `0x10931e0` → `0x10931e0` 里 `ubfiz x0,w0,#9,#0x20; add #0xc00; +[0x1093268]=0x16000000` ⇒ **`0x16000C00+ch*0x200`（LVDS[ch] 寄存器页）** → `0x1087970` 把 8×0x20 块写入：

| block | 写寄存器（ch0 绝对址） | 名字（`registers_clean.csv`） |
|---|---|---|
| out+0x00 组 | `0x16000C60 + i*8` | `LVDS[0].SAV[i].word[0..1]` |
| out+0x08 | `0x16000C80 + i*8` | `EAV[i]` |
| out+0x10 | `0x16000CA0 + i*8` | `SAB[i]` |
| **out+0x18（H_total）** | **`0x16000CC0 + i*8`** | **`EAB[i].word[0]`** |
| out+0x80..0x9e → | `0x16000D00..0x16000D7C` | SAVO/EAVO/SABO/EABO[i] |

（`i`=0..3；`0x1087970` 是 `str w,[x0+0x60+i*8]`/`+0x64+i*8` 的两 u32 拼 4×u16）。
⇒ 若链真通：**4 个 H_total 会落在 LVDS 的 `EAB[i].word[0]`（4 个 EAB 同步字，`0x16000CC0+i*8`）** —— 不是水平尺寸寄存器。**LVDS 真正的「宽」是 `LHSIZE=0x16000C58`**（见 §2.3）。所以即便 C1 改到这四个字，也只能证明「改 EAB 同步字」——它是否影响列宽仍是 ○。

### 2.3 本函数里真正的「宽」：area → LHSIZE（◇，新落点）

`0x1010390–0x10103a4`（`0x10100E0` 内、ch 循环里）：
```
ldr x0,[x19,#0x20]            ; desc+0x20 = area_ptr (0x1_1EAF3120)
add x0,x0,x21,lsl#1
ldrh w2,[x0,#0x18]            ; area.size[ch]
ldrh w1,[x0,#0x10]            ; area.pos[ch]
mov w0,w21 ; bl 0xac1570        ; → 0x10931a0 → 0x1087950
```
`0x1087950`：`str w4,[x0,#0x54]` / `str w3,[x0,#0x58]`（14-bit）→ **`0x16000C54` = LVDS[ch].LHSADD / `0x16000C58` = LHSIZE**（字典名；各 ch +0x200）。**这才是「录制水平宽」的直接寄存器**。

- `area` 模板静态（file `0x20BD120`，VA `0x1_1EAF3120`，0x20B）：`enable[4]=0`、`pos[4]=0`、`size[4]={16,16,16,16}`；24 个 desc+0x20 全指它（◆）。**运行时谁写它、E1-B 后是不是 6064 —— ○，要 live 读**。
- 如果 live 读 `0x16000C58`（或 area.size）= **4164** → 那就是右 1/3 黑的直接源（`LHSIZE=H_win=H_total−H_start` ⇔ 4164；`LHSADD=20`）。此时要改的是 `area.size`（4×u16）或它的写者链，**不是 bigcfg**。
- 「20」= SDM13 `+0x16 H_start`，也 = LHSADD；bigcfg 无此字段（见 §0.4）。

---

## 3. 「H_total−H_start」算式 / 4 槽语义 / 别的副本

### 3.1 算式（◆）

- `0x8AE474–0x8AE480`：`ldrh w0,[SDM+0x3e]; ldrh w1,[SDM+0x24]; mul w0,w0,w1; str w0,[out+0x14]`（W=Hact·h=6064）。`0x8AE484–0x8AE490`：H=Vact·v=3408。`0x8AEAE8–0x8AEB14` 同式 → PUB `0x1_17053F10` `+0x08/+0x0C`。
- SDM 的 `+0x1e H_total` 由 `0x9829A0`（TG）/`0x108BA90`（SDM→CE packer：out+0x48={row_pre,H_total}）读，是**行总长**（行时序），不是宽；**没有** `H_total−H_start` 的指令。**「4184−20」只是 SDM 恒等式，不是 bigcfg 算式**。

### 3.2 4 个 H_total 槽 = ？

- 由唯一读点的用法：4 个 **0x20B「窗块」**，各写 out+0x18 → LVDS 的 `EAB[0..3]` 四个同步字位（§2.2）；`0x10100E0` 之后按 ch=0..3 循环（4 个 CE 通道，循环上界 4 是 443 §6 已证）。
- ⇒ **◇ 最可能 = 4 个 LVDS 同步字位 / 4 通道各一份；不是 4 phase、不是 4 plane**（E1-B h=1、SDM13 +0x24=1，没有 4-phase 语义）。语义 ○（来自 type=0 死分支）。
- 4 值恒等（0x1058×4；SDM10 0x17D8×4），跟着 SDM H_total 走 —— 这一点 ◆。

### 3.3 别的「录制宽度副本」候选（按优先）

| 候选 | 地址/字段 | 证/否 | 备注 |
|---|---|---|---|
| **CE area → LHSIZE**（新，最优先） | `0x1_1EAF3120+0x18` size[4]；`0x16000C58+ch*0x200` | ◇ 未读 | 直接宽度寄存器；若 4164 → 真凶 |
| CE imgpipe 源窗 | pipe entry `+0x38 img_in.w`、`+0xA8 strip_info_r.h_pix[0]`（evf_ce_imgpipe 偏移） | ○ | 若 6064 则录制已拿到 6064；若 4164 → CE 链前段 |
| SEN LDIV 影子 | SEN ctx `+0x3F8..`：IHW(+0x0e)/OHW[0](+0x80)/OVW(+0x10) | ○ | h1 旧值 6088–6092/6084/2418（u200 口径） |
| 录制 pipe（RESZ/LDIV） | strip_num / global_out | ○ | h=1 → strip_num=1 路径 OHW[0]=img_in.w（u200） |
| VdOut13 | 已改 6084（E1-B） | ✗ 不是采集宽源 | 只影响显示/颜色（311/337） |
| CE per-mode `0x97B350` case#0xD | w19=Vact>>1、w20=919 | 已随 Vact 变（e1 §3.3） | 不是宽 |
| TG13 linebase 190 | 0x20BDD2C | ○；C2 2.5/10 | 不是宽 |
| bigcfg H_total（C1） | 4×u16 | **✗ 读者链断** | 见 §0–2 |

**两条链**：取景 = `0x8AE420` 的 `Hact·h=6064` → 显示/PUB（E1-B 改 SDM13 后**满**）；录制 = CE→SEN/LDIV（`img_in.w`→`strip_info_r.h_pix`→OHW/LHSIZE），**这条的宽源若来自「SDM 现场」也会满**，除非它拿的是 E1-B 之前的快照：`area.size`（+0x18）与 `LHSIZE` 是最可查的「快照」面。**「哪个字段不跟 SDM 走」→ 现在只能指认 §3.3 前 4 个只读面；bigcfg H_total 不在其列（静态无读点）**。

---

## 4. 判据 / 阶梯（改 C1 之前先 4 个只读，1 分钟）

**先读（全只读）**：
1. **class 块 type**：`0x4_1EAFBDD0` 首 u32（静态=1）。**=1 ⇒ LVDS 链死 ⇒ C1 直接枪毙**（当前预计 =1）。
2. **class+0x20**：`0x4_1EAFBDF0`（静态=0）；若 =bigcfg 指针（§2.1 的 B 条件）才谈 C1。
3. **bigcfg slot22 活值**：`0x4_0FA6F2DA/2FA/31A/33A` 期望 **0x1058×4**；slot19 `0x4_0FA6E340+0xA` = 0x17D8。若已 0x17D8 → C1 早被证伪。
4. **CE area / LHSIZE**：`0x4_1EAF3120`: enable[4]@+0、pos[4]@+0x10、size[4]@+0x18；`0x16000C54/58+ch*0x200`（ch0..3）。**4 个里若 size/LHSIZE=4164 -> 真凶在此**（把 `area.size[ch]` 或 LHSIZE 写 6084 的候选，比 C1 真有读点）。
5. CE imgpipe `img_in.w` / `strip_info_r.h_pix[0]` / LDIV OHW[0]；`0x978260` PUB 的 off_x 是否小偏（e1 §4.2）。

**若硬要 C1（只在 1、2 都过时）**：写 `d8 17`×4 后回读= `0x17D8×4`；回读不到（仍 0x1058）→「1 没生效」；写后 **切一次 APS-C 1080p59.94 或切走再切回**（让 CE init 重读）。10s 录制：**右边界列 68.7%→100%** 才叫成；花屏/黑屏/报错 → 立即写回 0x1058。0 态另须验 E1-B 指纹仍 `6102247890bdc27a` / T0[30]=13。

**C1 落空后的下一枪（不是 C1b）**：C1b（slot19→slot22 整块 0x530B）**同一条断链，不要投**；转 §4 的 4→5 只读；同栈只做 `area.size` 单变量（若读到 4164）。C2/C3 仍 2.5/2 底。

---

## 5. 风险 / 阶梯 / 打分

- **4 个 u16 改错的后果**：若这条 path 真被读到 → 改的是 4 个 LVDS `EAB[i].word[0]`（§2.2）—— 若 EAB 同步字位错，**最可能同步码丢/错行 → 花屏、横条、黑屏、或报 CE/LVDS 错误**；不经过任何状态门，**fatal/挂死 概率低**（没有 gate 读它）。若 path 没被读（静态预期）→ **完全无效果**。6104 是 SDM10 的合法 H_total（slot19/slot4），数值在合法域 ⇒ 就算读也不会超出时序域。
- **「只改 1 个」的阶梯**：4 个块各自独立：块 i 的 H_total 地址 = `0x4_0FA6F2DA + i*0x20`（i=0..3）。可先只改 block0（`2 B`，0x0FA6F2DA）→ 看 1/4 区有无变化，再 0+1 → 全 4。**但 reader 链不成立时，阶梯只是多烧 boot 次数**；阶梯只在 §4 条件 1/2 过了才值。
- **打分：C1 = 1.5–2 / 10**（原 4–4.5）；比 C2(2.5)/C3(2) 低。**不值得先投**；§4 的读（尤其 class type、area.size/LHSIZE）是 0 成本、比 C1 信息量高的下一步。若读回 class type=0 且 class+0x20→bigcfg 且 LHSIZE 仍=6084 → C1 才回升 ~6。

## 6. 边界（诚实）

- 纯静态只读：未连相机/未跑 QEMU/Unicorn，**无任何 live 值**；area 的运行时内容、class type 的运行时值、class+0x20 是否被 package builder 写 → 全 ○。
- 「0x100d970 type0 分支的源 = class+0x20」是逐指令直读（◆）；但「运行时它指 bigcfg」未证（同构是 ◇，数值来自 bigcfg 文本读）。
- 只读查找「4×H_total 簇」是**ldrh 立即数扫描**（0xa/2a/4a/6a）；若存在用 `ldr w` 连读（含 H_total 高 16 位）或经别的基址/指针的计算读点，本扫不保证穷尽；但是 `0x10100E0` 函数内 `[x23,#imm]` 全表已核对，**它不读 H_total** 这一条是 ◆。
- 时序/硬件语义（EAB word[0] 是否同时携带行宽、LHSIZE 是否等价于「采集宽」）为 ◇，待 live 读/一次写验证。
