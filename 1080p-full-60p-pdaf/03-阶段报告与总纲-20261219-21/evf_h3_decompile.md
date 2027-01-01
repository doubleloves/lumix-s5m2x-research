# round11 · 取景左半 H3 vs H3′-out 的反编译裁决：CE imgpipe/RSZ、LDIV 配置链、VIF 显示链与 v95geom3 站点（u200）

> 2026-12-16｜**全程离线**：只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B；capstone 5.0.7）、`work/round11/{evf_ce_imgpipe(u192), evf_upstream_3042(u182), fd_source_geom(u174), evf_left_half_deep(u158), sdm23_route(u156), geom2_probe_plan, h1v3_final_scope, chain_master_20261216, evf_probe_plan, postgate_phase}` 与 `analysis/{738a,819,822}` 相关节。**未连相机、未跑 stage/apply、未写 DRAM/MMIO/NAND、未改其它文档**；临时脚本在 `/tmp/u200/`，只写本文件。
> 地址口径：**file** = app 镜像文件偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`（项目记法 `0x4_…`）；MMIO `0x1600xxxx` / `0x1680xxxx` 不加 `0x4_`。文中指令地址写 **file**。
> 证据等级：**◆证实**（逐指令/逐字节/真机直读/数值对账）｜**◇推断**（静态+多源，未 live 单点）｜**○待证**（离线不能唯一确定，给读点/判据）。
> 与 u192 的关系：u192 给出 CE/LDIV 的**字段与写者存在性**；本文把 HAL 寄存器写入**逐位解到 LDIV 影子块偏移**、把 app→HW 的**赋值方向/分支条件**钉死，并新给出 **OVW=V_start+V_win（361 h1v3 期望 1370，不是 2418）**、`strip_num<=1` 时的 **OHW[0]=img_in.w** 路径、HAL 去向更正（只有 `0x10944D0` 写 LDIV），以及 H3/H3′-out 的静态判读与 v95geom3 站点。

---

## 0. 一页纸结论（12 条）

1. **CE 链源几何是"链内传播 + SEN 入口已定"（◆）**：`ce_imgpipe_rsz_det_img_info 0xA73020` 里 `global_in(+0x84) ← 上游 global_out(+0x94)`（`0xA73054–68`）、`global_out(+0x94) ← 下游 MEM ctx+0xD84` 的 5×16B 表按 CID 匹配（`0xA7306C–E4`）、`strip_info_r(+0xA4) ← 上游 ctx+0xAC` 0x40B（`0xA7311C–48`）、`in_format ← 上游 ctx+0x20`、`strip_num ← 上游 entry+0x138`；IPU DCE 配置函数 `0xA2F2A0`（日志名 `ce_imgpipe_ipu_set_start_dce`）的 `in_frame.w/h/stride ← 上游 ctx+0/+2/+4`（`0xA2F424–50`）、`out_frame.w ← 本 entry strip_info_w.h_pix[target]`（`0xA2F49C–AC`：`ldrb [entry+0x139]` → `(entry+0xE4+target*0x10).h_pix`）。**全链没有 SDM 查表 / H_win 读取**（复核 u192/u182）。

2. **SEN 的 `strip_info_r` 是 `ce_imgpipe_sen_calc_strip 0xA888D0` 从 `img_in.w/h` 算出来的（◆）**：`v_pix` 直接取 `entry+0x3c`（`0xA88938`→`strh sp+0x5a`）、`h_pix[0]` 初值取 `entry+0x38`（`0xA88940/4C`），多 strip 时按 `img_in.w`、strip 数与 `get_size_info 0x9D5DC0` 对齐值切分（`0xA88B70–0xC08`）；输出写进 `entry+0xA4` 起 0x40B（`strip_num>1`/`w1=0` 路径）或 `entry+0x190` 起（`w1!=0` 路径）。`entry+0x138` = strip 数。**因此 `strip_info_r.h_pix` 不是 SDM 表直接给的，而是 `img_in.w` 与 strip 数的函数**。

3. **`strip_num` 分支与 LDIV 宽度跟 `H_win`（◆ 代码 + ◇ 数值）**：`ce_imgpipe_sen_set_config 0xA84660` 用 `w24=entry+0x138` 分支：`<=1 → 0xA85988`（OHW[0]←img_in.W），`>1 → OHW[0..3] ← entry+0xA8/+B8/+C8/+D8`（`0xA84F30–68`），且 `strip_num==2/3` 时提前停（`0xA84F4C/5C`），最多 4（`0xA84A18` 超 4 报错"LDIV output count > 4"，串 `0xA87140`）。旧实测 LDIV OH=**H_win**（h2 档 SDM7/18 `H_win=3042`→3042；h3 档 SDM4/5 `H_win=2028`→2028；h1 档 `H_win=6084`→6084；`3042=6084/2`、`2028=6084/3` 只是数值巧合，不是除法；`analysis/738a §U1`）。`strip_num∈{1..4}` 与 h=1/2/3 档对应（◇）；**h1v3 预期 strip_num=1**。

4. **LDIV 0x78 影子块 → 寄存器映射逐位解出（◆，`0x1089280`/`0x1089240`）**：
   `+0x00/+0x04/+0x08 → LDIVCTL(+0x08)`；`+0x0c → LDIVIV(+0x0c)`；`+0x0e → LDIVIHW(+0x10)`；`+0x10 → LDIVOVW(+0xa0)`；`+0x12..+0x21 → OH[0..7](+0x60..7c)`；`+0x22..+0x31 → OHW[0..7](+0x80..9c)`；`+0x32/0x34 → OH2/OHW2(+0xac/+0xb0)`；`+0x38..0x57 → PMD[0..7](+0x40..5c)`；`+0x58..0x77 → LRMD[0..7](+0x20..3c)`。**4×0x78 = LDIV ch0..3（`0x16003000+ch*0x200`），不是 4 个 output；每个 ch 有 8 组 OH/OHW**。

5. **HAL 去向更正（◆）**：只有 **`0x10944D0`（→`0x1089280`）写 LDIV IHW/OH/OHW/OVW/PMD/CTL**；**`0x1094440`（→`0x1089240`）写 LDIV LRMD**。u192 列的另 5 个调用不是 LDIV：`0x1094F40`/`0x1096B30`/`0x1096C80` → **SDC**（`0x16007800+ch*0x800`，ch0..13，名表 `0xF4AC30`）；`0x1096CC0` → `0x16800000` 表（ch8..13）；`0x1097320`/`0x1097170` → **PRCH**（`0x1600F500+ch*0x100`，ch0..8，名表 `0xF08828`）；`0x1097440` → **LRSB**（`0x1600FE00`，名表 `0xF0C7E8`）。名表 `0xF2C5A0` 给出 LDIV 字段名，与 `0x1089280` 完全对齐。

6. **app→LDIV 赋值方向（◆）**：
   - **`OHW[0..3]`**：`strip_num>1` 时 ← `entry+0xA8/+B8/+C8/+D8`（`strip_info_r.h_pix[0..3]`，`0xA84F30–68`）；**`strip_num<=1` 时 ← `entry+0x38`（`img_in.w`），且 `OHW[1..3]=4/2/2`、`OH[1] ← 影子 OH[4]`（`0xA85988–B8`）**。
   - **`OVW`（ch0，块+0x10）← `entry+0x3c`（`img_in.h`）**（`0xA84FD0`→`0xA84FD4`）。ch1 若阴影 IHW=0 时回退为 ch0 的 `{OVW,OH[0],OHW[0]}`（`0xA85BC0–D0`）。
   - **`IHW`（块+0x0e）← 影子 `ctx+0x406`**（`0xA84FBC`，即 `ctx+0x3F8+0x0e` 自身，冗余回写）；`IV ← ctx+0x404`；`block+0x08 ← max(1, strip_num-1)`（`0xA84F9C–B0`/`0xA85A7C`）。**IHW/OVW(ch1..3)/OHW[4..7] 不由 `img_in` 算，来自影子**。
   - `OH[0..3]`（`strip_num>1` 且在 4 槽上游链循环中）由 `img_in.x + 上游 ctx+0xF4`、`OHW` 初值 `上游 ctx+0xF0` 填（`0xA84CD0–D28`）；无上游槽时保持影子/初值 `2`（`0xA8499C`）。

7. **h1v3（361 SDM10）各层应有值（◆ 公式 + ◇ 数值）**：SDM10 361 窗口 `H_win=6084, V_start=232, V_win=1138, Hact=6064, Vact=1136, h=1, v=3`。预期：
   - 显示：`960×640`（LCD 面）/ `960×540`（16:9 画面）、stride `0x600`；PUB `W=Hact·h=6064`、`H=Vact·v=3408`、`h/v=1/3`（u158/u182）。
   - SEN/CE 源：`img_in.w≈6084`（=H_win）、`img_in.h≈1370`（=V_start+V_win；361 的 `V_total` 也设成 1370，`sdm23_route §2.2`）、`strip_num=1`；`strip_info_r.h_pix[0]≈6084`、`v_pix[0]≈1370`。
   - LDIV：`IHW≈6088–6092`、`OHW[0]≈6084`、`OVW≈1370`（见 §2.4）。
   - 输出/显示侧：RSZ/IPU `strip_info_w.h_pix[target]`、`global_out.w`、`rsz_out.w` 应收敛到 `960×540/640`（若 RSZ 在 IPU 后；若 IPU 输出是 RSZ 前中间宽则约 6084/3042；链序○，见 §1.5）；`D`/`slot` 的 `+0x50/+0x54/+0x60/+0x64=960×540(640)`、`+0x20/+0x24=0x600`。

8. **旧期望 `h=1 → OVW≈2418` 是 h1v1 的指纹，不是 361 h1v3（◇→强 数值对账；旧实测值来自 738a/819，重要更正）**：实测 LDIV 旧三档 `{3050,3042,2052}`（h2）、`{2032,2028,1376}`（h3）、`{6088–6092,6084,2418}`（h1）可分别对到 SDM body：
   - h2 `2052 = 2026(V_win)+26(V_start)` → **SDM7**（`file 0x20C3A20`，H_win=3042,h=2,v=2）；
   - h3 `1376 = 1352+24` → **竖窗 1352+24 族**（`0x20C3420`=SDM23 h1v3 与 `0x20C34E0`=h3v3 共用该竖窗；h3v3 body `H_win=2028,h=3,v=3`）；
   - h1 `2418 = 2388+30` → **SDM11**（`0x20C4020`，H_win=6084,h=1,v=1）；
   - **361 SDM10 h1v3：`OVW = V_start+V_win = 232+1138 = 1370`**（不是 2418；也与 361 把 `+0x36 V_total` 改成 1370 自洽）。
   所以 v95geom3 若读到 `OVW≈2418`，说明配置落到了 **h1v1（SDM11 类）竖窗**而非 361 的 16:9 竖窗；若读到 `2052` 说明是 **h2 SDM7 类**；`1744` 才是 SDM18 h2v2（1718+26）。

9. **VIF/显示链复核：960 源窗不可能来自 SDM/LDIV，更不可能"源取 3042 列"（◆）**：`0x903680` 用 `slot+0x50/+0x54` 作 W/H（`0x90371C ldp w3,w1,[x19,#0x50]`、`0x903AD0 stp w26,w27,[sp,#0xe8]`→`P+0x28/2c`）→ `0x430DA0`→`0x405240`→`0x404F80` 建 D：`D+0x50/54 ← P+0x28/2c`（`0x40506C/0x405034`→`0x40508C`）、`D+0x60/64 ← 同值`（`0x405094`）、`D+0x58/5c ← P+0x20/24`（`0x405030`→`0x405090`）、`D+0x20/24 ← P+0x18/1c` stride（`0x40503C/48`）、`D+0x10/18 ← P+8/10` base（`0x405038/44`）→ `0x102CDA0`。`0x102C4D0` 只按 `0x1_0FABD318[ch]` 上限缩 `+0x50/54/+0x60/64`（`0x102C57C/5BC`），不碰 stride/base；`0x102C6E0` 的 `0x1024F70→0x1023E10` 只是**矩形有效性判定**（相交则原样拷回 `x0`，否则写 0，`0x1023E10–5C`），**不做裁剪求交**（更正 u182 措辞）。显示面尺寸来自 `avio_vfmt_size 0x4115D0`（960×640）→ `0x903378`→`0x904290` 写 slot（u182）。**所以 `D`/`slot` 的源窗宽恒 ≈960，`3042/6064` 不可能出现在这里；FD 的 960 不能反推 builder 输入**。

10. **H3 vs H3′-out 静态裁决（◇→强，倾向 H3 上游/配置侧）**：
    - 左半最自然的一类：**`img_in.w` 仍是 3042（或 3032）且/或 `strip_num` 仍是 2（h=2）** → `calc_strip` 得 `h_pix[0..1]≈3042` → LDIV `OHW[0..1]≈3042/3004`（数据只出半宽列），而显示侧仍按 6064 配置/960 缓冲 → **左半留白（H3）**。361 h1v3 若 `strip_num`/`img_in` 没跟 h=1，正好落这条；`T0[46]=7`（h2v2 回配）满幅、`T0[46]=10` 左半与此一致。
    - **H3′-out 仍需排除**：若 `strip_info_r.h_pix[0]≈6084` 且 `img_in.w≈6084`（源全宽），但 `strip_info_w.h_pix[0]`/`global_out.w`/`rsz_out.w` 只有 ≈480/3042，且 LDIV `OHW[0]≈6084`，则是输出侧半幅。**判据三件套**：`entry+0x38/img_in.w`、`entry+0xA8(strip_info_r.h_pix[0])`、`entry+0xE8(strip_info_w.h_pix[0])` + `entry+0x94(global_out.w)` + LDIV `OHW[0]`。
    - **数值归属（关键）**：左半宽度 3042 不是"6084 的一半"这种任意数，它恰是 **h2v2 档 SDM18/SDM7 的 `H_win=3042`**（`0x20C3960`/`0x20C3A20`；Hact=3032）；361 SDM10 h1v3 的 `H_win=6084`。由 §2.4/§1.4，LDIV 宽度场跟 `H_win`，故左半的直接含义是"**生产者/LDIV 仍按 h2v2 的 H_win=3042 读出**，而显示/config 按 SDM10 h1v3 的 Hact·h=6064 布置 960 面"——这正是 H3（源/生产者半幅）的指纹；`T0[46]=7` 把 config 也切回 SDM7（H_win=3042）→ 满幅，`T0[46]=10` 只切 config → 左半，与此完全自洽。
    - 数值自洽：6084 源配 960 面，有效列 3042 恰好落左半 960×(3042/6084)=480px，与"左半宽 ~3042/6084"观测一致；若源全 6084 而输出只写 3042 进 960，也会是左半 480 列，**两者静态都可产生左半，必须靠上面三件套分开**。**H3 优先级更高**：因为 LDIV 的 OHW 与源 `strip_info_r`/`img_in.w` 是同一组变量（§2.3），且 `T0[46]=10` 只改了 SDM10 的窗口/h/v（config），最容易漏改的正是 `img_in.w/strip_num` 与 LDIV 影子。

11. **v95geom3 最小站点（DRAM 只读优先，不读 MMIO）**：① usecase `0x4_172E5FE0`→pipe 索引→SEN entry（`0x4_17875938+idx*0x2D0`）：`+0x28` ctx、`+0x30..3f` img_in、`+0x138` strip_num、`+0xA4..E3` strip_info_r、`+0xE4..123` strip_info_w、`+0x84..A3` global_in/out；② SEN ctx：`+0x00/+0x02/+0x04`、`+0x20`、`+0x24`、`+0xAC`、`+0x3F8..0x5D8`（LDIV 影子；重点 `+0x0e` IHW、`+0x10` OVW、`+0x12` OH[0]、`+0x14` OH[1]、`+0x22` OHW[0]、`+0x38` PMD、`+0x58` LRMD）；③ LDIV `0x16003100` 附近（若允许 MMIO：`+0x10/+0x64/+0x70/+0x80/+0xA0`）或只读影子；④ MEM/RSZ/IPU：`global_out(+0x94)`、`strip_info_w.h_pix[0](+0xE8)`、MEM `ctx+0x688+0x20..2C/+0x94..A0`；⑤ pre-clamp：`0x404F80` 入口 P（`P+0x18/1c/20/24/28/2c`）、`0x102CDA0` 入口 D（`D+0x10/18/20/24/50/54/58/5c/60/64`）、slot `0x903680`（`slot+0x10/20/28/40/44/48/4c/50/54`）；⑥ Y/C 缓冲多点（左/中/右、多行）。判读表见 §4.2。

12. **修法排序（◇）**：**首选不是改 LDIV 寄存器或显示表**，而是先定 `img_in.w/strip_num/LDIV 影子` 是否跟随 h1v3；若 H3 坐实，需改**生产者/配置层**（使 `img_in.w`→6084、`strip_num`→1、LDIV 影子 IHW/OVW 同步），或退回 h2v2 配置（`T0[46]=7` 类，失 h1v3/PD/1080，仅诊断）；若 H3′-out 坐实，改 RSZ/MEM 输出侧（`strip_info_w`/`global_out`/`rsz_out`），风险较低。**没有干净 4B 能区分 H3/H3′-out**；只读诊断优先；不投显示表/VdOut/descB/直接写 LDIV 寄存器。

---

## 1. Q1 · CE imgpipe/RSZ：源窗/输出窗怎么算、从哪来、h1v3 应是什么

### 1.1 两张表（◆ 地址/步长，复核 u192）

| 表 | VA / PA | 步长 | 已证字段 |
|---|---|---|---|
| usecase/流程表 | `0x1_172E5FE0` / `0x4_172E5FE0` | `0x2E0`（最多 32） | `+0x00` state（0/7 未启）、`+0x04..0x13` 8×s16 pipe 索引 |
| CE pipe 表 | `0x1_17875938` / `0x4_17875938` | `0x2D0`/pipe（`+0x04`=CID） | 见 §1.2 |

定位：`ce_imgpipe_sen_set_config 0xA84694–0xA846A0`：`ldr x0,[x19,#0xd0]`（=pipe 表基址）→ `madd x23,x21,#0x2d0,x0`；`ldr x22,[x23,#0x28]`（ctx）。`ce_imgpipe_rsz_det_img_info 0xA73034–44` 同法。

### 1.2 pipe entry 字段（◆ 偏移来自指令；4 元组次序见下）

| 偏移 | 字段 | 证据/指令 |
|---|---|---|
| `+0x04` | CID（s16） | 复核 u192（`0x9CA7F0–0x9CA80C`）；本文未再复核 |
| `+0x24` | 标志（bit2/5/6/8/9/14..17 等） | `0xA846A8–B0`、`0xA850FC–0xA8512C`（bit14..17=ch0..3 相关） |
| `+0x28` | ctx 指针 | `0xA846A0`、`0xA730A8` |
| `+0x30..+0x3F` | **img_in** 4×u32 = `(x,y,W,H)` | `0xA88938–40`（H←+0x3c、W←+0x38）；`0xA85994–98`（OHW[0]←+0x38）；`0xA84FD0–D4`（OVW←+0x3c） |
| `+0x50` | usecase_num（u16） | `0xA737C4`、`0xA85754` |
| `+0x52` | 上游 pipe 索引（s16） | `0xA73054`、`0xA2F424` |
| `+0x5A` | 参考/另一上游（`det_img_info` 格式校验） | `0xA733A8–C4` |
| `+0x5E..+0x69` | 上游链接表（循环 4 槽：`0xA849C0–A84A14`；另有 6 槽初扫 `0xA91454–0xA91490`） | `0xA849C0`、`0xA91454` |
| `+0x66` | 下游 pipe 索引（-1 空） | `0xA7306C` |
| `+0x6C..+0x74` | 下游 5×s16 输入索引表（`0xA730B8–C0` 与 self pipe 索引 `w19` 比较，匹配则取下游 ctx+0xD84） | `0xA730A0–E4` |
| `+0x7C` | state | `0xA7B19C` |
| `+0x84..+0x93` | **global_in** 4×u32 | `0xA73058–68`；`0xA913FC–0xA91410` |
| `+0x94..+0xA3` | **global_out** 4×u32 | `0xA730D0–D4`、`0xA9140C–10` |
| `+0xA4..+0xE3` | **strip_info_r**：`h_byte` +0xA4/B4/C4/D4；`h_pix` +0xA8/B8/C8/D8；`v_pix` +0xAA/BA/CA/DA；`h_ofst` +0xAC/BC/CC/DC；`v_ofst` +0xAE/BE/CE/DE；`addr_ofs` +0xB0/C0/D0/E0 | `0xA73A18–F4` dump；`0xA888D0` 写者；`0xA84F3C–68` 读 |
| `+0xE4..+0x123` | **strip_info_w**：`h_pix` +0xE8/F8/108/118 等 | `0xA2F49C–AC` 读 +0xE8；dump |
| `+0x124` | total_unit_num（u8） | `0xA5F044` |
| `+0x128` | in_format（u32） | `0xA73130/38`、`0xA2F4B0–B8` |
| `+0x12C` | out_format | `0xA73880` |
| `+0x138/+0x139` | strip_num / target_strip_num（u8×2） | `0xA73144–48`、`0xA2F49C`、`0xA84EAC`、`0xA91BD8` |

**4 元组次序 `(x/left, y/top, W, H)`（◆ 由使用侧反证）**：`+0x38` 被 `calc_strip` 当水平像素数（h_pix←0x38）、被 `set_config` 当 OHW[0]；`+0x3c` 被当垂直像素数（v_pix←0x3c）且当 OVW；`entry+0x30` 被当 x 偏移加到 strip 偏移上（`0xA84EEC/CF0–CF8`）。故 `+0x30=x,+0x34=y,+0x38=W,+0x3c=H`。

### 1.3 链内传播（◆ 逐指令）

**RSZ `det_img_info 0xA73020`**：
- `global_in ← 上游 global_out`：
  `0xA73054 ldrsh x8,[x2,#0x52]` → `0xA7305C madd x3,x8,#0x2d0,x1` → `0xA73060 add x3,x3,#0x94` → `0xA73064 ldp x4,x5,[x3]` → `0xA73068 stp x4,x5,[x7]`（`x7=entry+0x84`）。
- `global_out ← 下游 MEM ctx+0xD84 表`：
  `0xA7306C ldrsh w2,[entry+0x66]`；下游 type!=2 路径 `0xA7309C–0xA730E4`：`downstream ctx = [downstream+0x28]`；表基 `ctx+0xD84`（5×16B，末尾 `ctx+0xDD4`）；`0xA730B8 ldrsh w1,[x0]` 与 self pipe 索引 `w19` 比；命中 `0xA730D0 ldp x6,x7,[x2]` → `0xA730D4 stp x6,x7,[entry+0x94]`。type==2 下游走 `0xA73240`。
- `strip_info_r ← 上游 ctx+0xAC`：
  `0xA7312C ldr x1,[x22,#0x28]`（上游 ctx）→ `0xA73130 ldr w2,[x1,#0x20]`（in_format）→ `0xA73134 add x1,x1,#0xac` → `0xA73138 str w2,[x23,#0x128]` → `0xA7313C mov x2,#0x40` → `0xA73140 bl memcpy`（目标 `entry+0xA4`）→ `0xA73144 ldrb [upstream+0x138]` → `0xA73148 strb [entry+0x138]`（strip_num）。上游 type==0xF 走 `0xA73214`（源 `ctx+0xE4`）。
- 校验：`0xA733A8–C4` 读 `entry+0x5a` 参考 ctx `+0x20`，比 {0x1214,0x214,0x224,0x1003}。

**IPU DCE 配置 `0xA2F2A0`（日志名 `ce_imgpipe_ipu_set_start_dce`）**：
- `in_frame.w/h/stride ← 上游 ctx+0/+2/+4`：
  `0xA2F424 ldrsh x0,[x6,#0x52]` → `0xA2F428 madd x0,x0,#0x2d0,x5` → `0xA2F42C ldr x1,[x0,#0x28]` → `0xA2F430 ldrh w0,[x1]; 0xA2F434 str w0,[x26,#4]` → `0xA2F438 ldrh w0,[x1,#2]; 0xA2F43C str w0,[x26,#8]` → `0xA2F444 ldrh w0,[x1,#4]; 0xA2F450 str w0,[x26,#0xc]`。
- `cut/out ← strip_info_w[target]`：
  `0xA2F49C ldrb w0,[x2,#0x139]`（target_strip_num）→ `0xA2F4A0 add x1,x23,x0` → `0xA2F4A4 add x1,x5,x1,lsl #4` → `0xA2F4A8 ldrh w5,[x1,#0xe8]` → `0xA2F4AC str w5,[x28,#4]`（out_frame.w）；随后 `ldr w1,[x2,#0x128]; and #0xff000; cmp #0x12<<12`（格式分支）。即 **IPU 最终输出宽度 = 本 entry 的 `strip_info_w.h_pix[target_strip_num]`**。

**SEN `det_img_info` 之一（0xA90F90 的 op 0x15，`0xA913D4`）**：
- `0xA91400 ldp x4,x5,[entry+0x30]`（img_in）→ `0xA91408 stp x4,x5,[entry+0x84]`（global_in←img_in）→ `0xA91414 stur xzr,[entry+0x94]`（global_out 清 0）→ `0xA91450 str w3,[entry+0x128]`，`w3=0x4001`（in_format）。
- 之后 `0xA91454–A91490` 循环 4 槽 `entry+0x5e`，统计上游 ctx+0x20 格式一致性与 ctx+0x24 计数；`0xA91B7C–D8` 在无 type3 上下游时把累计 strip 数写 `entry+0x138`；再 `0xA91BE0 bl 0x9E09C0`。
- **全局：没有 SDM 查表 `0x978230`、没有 `H_win` 读取**（复核 u182 §1.1/§1.3）。

### 1.4 SEN 侧的计算：`calc_strip` 与 `strip_num`（◆）

`ce_imgpipe_sen_calc_strip 0xA888D0(pipe, w1)`：
- `x2=entry; x27=ctx=[entry+0x28]`；`x19 = entry+0x50`（`w1=0`）或 `entry+0x190`（`w1!=0`）（`0xA8890C–20`）。
- `0xA88944–48 bl 0x25c`：`memset(x19+0x54, 0, 0x40)` → 对 `x19=entry+0x50` 清零 **entry+0xA4..0xE3 = strip_info_r**。
- `0xA88938 ldrh w21,[entry+0x3c]`、`0xA8893C ldr w24,[entry+0x38]`；`0xA8894C–54`：`h_pix[0]=img_in.W、v_pix[0]=img_in.H、h_ofst[0]=0`（`entry+0xA8/AA/AC`）。
- 多 strip 时 `0xA88B58–0xA88C08`：以 `w11=w24&0xffff`（img_in.W）、`w25`（strip 数）、`get_size_info 0x9D5DC0`（`0xA88B38`，读 `sp+0x84/0x88/0x8c` 对齐量）切分，逐条写 `h_pix[i]`（`[x2]`）、`v_pix[i]`（`[x2+2]`）、`h_ofst[i]`（`[x2+4]`）、`addr_ofs[i]`（`[x2+8]`），`x2=x19+0x58` 步进 0x10。
- `0xA88A70/0xA88ABC/0xA88D54`：`[x19+0xE8] = w25`（strip 数）→ 对 `x19=entry+0x50` 即 **`entry+0x138`**。
- 宽度/档位关系（◇→强）：旧实测 LDIV 宽度 = 对应 SDM 的 **H_win**（h2 档 H_win=3042；h3 档 H_win=2028；h1 档 H_win=6084），不是 `6084/h` 的算术；`set_config` 按 `strip_num` 1/2/3/4 分支（`0xA84F28`/`0xA84F4C`/`0xA84F5C`）。**h=1 预期 strip_num=1、H_win=6084**。
- 对齐差（◇）：`strip_num=1` 时 LDIV OHW[0] 直接取 **raw `img_in.W`**（`0xA85994`），而 `calc_strip` 写入 `strip_info_r.h_pix[0]` 时经过 `get_size_info 0x9D5DC0` 的 `w3` 对齐（`0xA88B84` `w25==1` 支 → `0xA88D8C` 算 `floor(w11/w3)*w3` → `0xA88BD4` 写 `[x2]`），二者可差一个对齐粒度（≤ 数个像素，6080/6084 量级）；判读给 ±64 容差，不要因 6080 vs 6084 误判。

### 1.5 h1v3 各层应有 W/H/裁剪/源窗

以 361 SDM10（`H_win=6084, V_start=232, V_win=1138, Hact=6064, Vact=1136, h=1, v=3`）为基准：

| 层 | 字段 | h1v3 应有值（◇/◆） | 备注 |
|---|---|---|---|
| SDM10 | H_win/V_start/V_win/Hact/Vact/h/v | 6084/232/1138/6064/1136/1/3 | ◆ 361 字段（`sdm23_route §2.2`） |
| 显示 PUB | W/H/h/v | 6064/3408/1/3 | ◆ `W=Hact·h`、`H=Vact·v`（u158/u182） |
| LCD 面 | W×H / stride | 960×640（面）/ 960×540（16:9 画面）/ 0x600 | ◆ u182/417 |
| SEN entry | img_in (x,y,W,H) | (≈0, ≈?, 6084, 1370) | `W=H_win`、`H=V_start+V_win`（◇，见 §2.4） |
| SEN entry | strip_num `+0x138` | **1** | 若为 2/3 → 半宽/三分宽 |
| SEN entry | strip_info_r.h_pix[0..3] `+0xA8..` | [≈6084, —, —, —] | `calc_strip` 输出；`strip_num=1` 时只有 [0] 有效 |
| SEN entry | strip_info_r.v_pix[0] `+0xAA` | ≈1370 | 同 img_in.H |
| SEN entry | global_in `+0x84` | 来自上游 global_out（应同源窗口） | `0xA73058` |
| SEN entry | global_out `+0x94` | 下游 MEM 分配的输出（RSZ/IPU 处理后，最终 960 级） | 下游 MEM ctx+0xD84 |
| LDIV ch0 | IHW/OHW[0]/OHW[1]/OVW | 6088–6092 / 6084 / 4 / 1370 | 见 §2.4（OHW[1..3]=4/2/2） |
| IPU entry | out_frame.w | = strip_info_w.h_pix[target]；若 IPU 在 RSZ 后→960，若在 RSZ 前→6084/3042（链序○） | `0xA2F4A8–AC` |
| 显示 D | +0x50/54, +0x20/24 | 960×540(640), stride 0x600 | `0x404F80` |

> 注：`img_in.W` 取 `H_win=6084` 还是 `Hact=6064`、`img_in.H` 取 `V_start+V_win=1370` 还是 `Vact=1136`，由上游请求构造器决定（当前未在 CE 区内找到写者，○）。旧 LDIV 实测 OH=3042/2028/6084 分别等于对应档 SDM 的 **H_win**（3042/2028/6084），因此 **SEN 输入更可能取 `H_win`（6084）**（◇）。

### 1.6 容易"配错"的函数/点

| 风险点 | 位置 | 配错后果 |
|---|---|---|
| **h/v 只改 SDM，未改 `strip_num`/`img_in`** | `entry+0x138`（`0xA84EAC`/`0xA85988`）、`entry+0x30..3c` | h1v3 仍按 h=2 切 2 strip → OHW[0..1]≈3042/3004，LDIV 出半宽 → 左半 |
| **`strip_info_r.h_pix` 与 LDIV OHW 同源** | `calc_strip 0xA888D0` → `0xA84F30–68` | 改 OHW 不改源数据无意义；改源数据才真满 |
| **h 分段 vs v 分段混淆** | `h` 控制 strip 数/OHW（`0xA84F28–68`）；`v` 不直接进 CE 源窗宽度（`W=Hact·h` 的 v 只影响高度） | 把 `v`/`V_win` 当宽度或把 `V_win+V_start` 当 W；注意 361 `V_total=1370` 是高度不是宽度 |
| **IHW/OVW 取影子，OHW 取 img_in/strip** | `0xA84FBC`（IHW←ctx+0x406）、`0xA84FD4`（OVW←entry+0x3c）、`0xA84F30`（OHW←strip） | 影子没跟（仍 3050/2052）而 strip/img_in 已 6084/1370 → **LDIV 内部半新半旧**（IHW 3050 + OHW 6084 + OVW 2052），看 `+0x10/+0x80/+0xA0` 会互相矛盾 |
| **`strip_info_w` / `global_out` 取半** | IPU `0xA2F4A8`、RSZ/MEM 下游表 | 源全宽但输出只写 3042/480 → H3′-out |
| **PD 41×19 / 41×13 误当 EVF 几何** | 41×19 是 S5 AF 消费侧写死（`0x379AE0` 等）；41×13 是 S9/S1M2E 16:9 几何（chain_master 环 1） | 与 CE/LDIV 宽度无共享变量；不是左半原因（u195） |
| **`0x1_0FABD318`/`0x102C4D0` 裁剪** | 上限 ch0=960×640；只缩 0x50/54/60/64 | 不可能把 960 裁成 3042，也不可能产生左半；若 FD 见 3042 先查 ch>3 fast-path 或 cave |

---

## 2. Q2 · LDIV 配置链：影子块、HAL 字段、h1v3 期望与"h2 配 h1v3"

### 2.1 LDIV 寄存器影子 0x78 块字段图谱（◆ 由 `0x1089280`/`0x1089240` 反推）

`0x10944D0(w0=ch 0..3, x1=块指针)`：
```
ubfiz x0, w0, #9, #0x20        ; ch*0x200
add   x0, x0, #3, lsl #12      ; +0x3000
ldr   x2, [0x1094558]          ; =0x16000000
adds  x0, x0, x2               ; LDIV base = 0x16003000+ch*0x200
b     0x1089280
```
`0x1089280(x0=LDIV base, x1=0x78 块)` 写寄存器（◆ 逐位）：
| 块偏移 | 位域/读法 | → LDIV 寄存器（`+0x…`） | 名表字段 |
|---|---|---|---|
| `+0x00` | `&3` → CTL[1:0] | `+0x08` | LDIVCTL |
| `+0x04` | `&3` → CTL[5:4] | `+0x08` | LDIVCTL |
| `+0x08` | `&7` → CTL[10:8] | `+0x08` | LDIVCTL |
| `+0x0c` | `u16 &0x3ff` | `+0x0c` | LDIVIV |
| `+0x0e` | `u16 &0x3fff` | **`+0x10`** | **LDIVIHW** |
| `+0x10` | `u16 &0xffff` | **`+0xa0`** | **LDIVOVW** |
| `+0x12+2i` | `u16 &0x3fff` (i=0..7) | **`+0x60+4i`** | **LDIVOH[0..7]** |
| `+0x22+2i` | `u16 &0x3fff` (i=0..7) | **`+0x80+4i`** | **LDIVOHW[0..7]** |
| `+0x32` | `u16 &0x3fff` | `+0xac` | LDIVOH2 |
| `+0x34` | `u16 &0x3fff` | `+0xb0` | LDIVOHW2 |
| `+0x38+4i` | `u32 &0xf` (i=0..7) | `+0x40+4i` | LDIVPMD[0..7] |
| `+0x58+4i` | `u32 &1` (i=0..7) → `0x1089240` | `+0x20+4i` | LDIVLRMD[0..7] |

名表 `0xF2C5A0`（`0x16003000` 起）与 `0x16003000/ch` 条目证实名字与顺序：TRG+0、PAEN+4、CTL+8、IV+c、IHW+10、LRMD[0..7]+20..3c、PMD[0..7]+40..5c、OH[0..7]+60..7c、OHW[0..7]+80..9c、OVW+a0、INTENB+a4、INTFLG+a8、OH2+ac、OHW2+b0。

`0x1094440(w0=ch, x1=块)` → `0x1089240`：只写 `LDIVLRMD[0..7]`（`x1+0x58+4i` 的 bit0 → `+0x20+4i`）；调用者是 `ce_imgpipe_sen_set_config_fix 0xA8C1B0`（`0xA8C240/0xA8C2A0`，块在 `sp+0xd0+i*0x78`，LRMD 在 `sp+0x128+i*0x78`，先清零 `0xA8C1E0–1FC`）。

### 2.2 HAL 调用去向（◆ 更正 u192）

| 调用（`set_config`） | thunk | 目标基址 | 实际写者 | 写什么 |
|---|---|---|---|---|
| `0xA85028/0xA85080` | `0x10944D0` | `0x16003000+ch*0x200`（ch0..3） | `0x1089280` | **LDIV IHW/IV/OVW/OH/OHW/OH2/OHW2/PMD/CTL**（§2.1） |
| `0xA8C240/0xA8C2A0`（fix） | `0x1094440` | 同上 | `0x1089240` | **LDIV LRMD[0..7]** |
| `0xA85154` | `0x1094F40` | `0x16007800+ch*0x800`（ch0..13） | `0x108A460` | **SDC** +0x04/+0x20/+0x24/+0x28（SDCCTL/SDCCTL2/SDCVDDLYV/H） |
| `0xA85190` | `0x1096B30` | 同上 | `0x108A4B0` | SDC +0x104/+0x108 |
| `0xA851BC` | `0x1096C80` | 同上 | `0x108AEB0` | SDC +0x114（1 bit） |
| `0xA851EC/0xA8520C` | `0x1096CC0` | `0x16800000` 表（ch8..13） | `0x108AED0` | 另一接口表（非 LDIV） |
| `0xA85244/0xA85598` | `0x1097320` | `0x1600F500+ch*0x100`（ch0..8） | `0x108ECB0` | **PRCH** +0x80/+0x84/+0x88（PRLSIZE/PRVSIZE/PRHSIZE） |
| `0xA8529C` | `0x1097170` | 同上 | `0x108EBA0` | PRCH +0x0c（PRAXCTL） |
| `0xA854C0` | `0x1097440` | `0x1600FE00`（LRSB） | `0x108F140` | **LRSB** +0x04(bit4)/+0x08/+0x0c/+0x10/+0x14/+0x18（CTL/LRSBH/LRSBHW/LRSBOVW） |

> 结论：**能把一行宽度写成 `3042` 的只有 LDIV 通道的 OHW/IHW/OVW（经 `0x10944D0→0x1089280`）**；SDC/PRCH/LRSB 是传感器时序/读出控制，不写 LDIV 的 OHW/OVW（LRSB 的 LRSBHW 是行缓冲宽，需另看；但旧基线 h2 的 3042 出现在 LDIV OH[1]，与 LRSB 无关）。

### 2.3 app→HW 赋值路径（◆ 逐指令）

`ce_imgpipe_sen_set_config 0xA84660`：
1. `0xA84914–A8493C`：把 **SEN ctx+0x3F8 起 4×0x78** 拷到栈 `sp+0x320..0x4FF`（ch0..3 影子）。`x22=[entry+0x28]`。
2. `0xA8499C–A8`：`sp+0x342..0x348`（ch0 OHW[0..3]）预置 `2,2,2,2`。
3. `0xA849C0–A84A14`：遍历 `entry+0x5e` 4 槽上游；命中 type1 时（`0xA84C94–A84D40`）：
   - `OH[i] = img_in.x + 上游 ctx+0xF4`（`0xA84CD8–CF8`：`ldrh [x11,#0xbc]`，x11=上游 ctx+0x38）；
   - `OHW[i] = 上游 ctx+0xF0`（`0xA84D00`）；若上游 `ctx+0x24>1`，加 `entry+0x144` 后写 `OHW[i]`（`0xA84D14–24`）；
   - 累计 `w23` 为 strip/output 数；`>4` 报错（`0xA84A18`→串 `0x1 87140` "LDIV output count( %d ) > 4"）。
4. `0xA84F98`：`w0=[ctx+0x400]`（=ch0 块 +0x08）；若 0 → `0xA85A7C` 写 `sp+0x328 = strip_num-1`；若结果 0 → 置 1（`0xA84FA4–B0`）。
5. `0xA84FB4–D4`：`sp+0x32c ← ctx+0x404`（即 ch0+0x0c，冗余）；`sp+0x32e ← ctx+0x406`（ch0+0x0e，冗余）；**`sp+0x330 ← entry+0x3c`（ch0 OVW ← img_in.H）**。
6. **strip 分支**：
   - `w24 = entry+0x138`（strip_num，`0xA84EAC`）；
   - `if w24 <= 1 → 0xA85988`：`OHW[0] ← entry+0x38 (img_in.W)`（`0xA85994–98`）；`OH[1] ← 影子 OH[4]`（`0xA8599C–A0`，`sp+0x33a`=ch0+0x1a）；`OHW[1]=4; OHW[2]=2; OHW[3]=2`（`0xA859A4–B8`）；跳到主循环（**不读 strip_info_r**）。
   - `if w24 > 1`：`OHW[0..3] ← entry+0xA8/+0xB8/+0xC8/+0xD8`（`0xA84F3C–68`；`w24==2` 时只覆盖 [0..1]，`w24==3` 时覆盖 [0..2]，`0xA84F4C/5C`）。
7. `0xA84FE8–A85090`：逐个 ch 调 `0x10944D0`：ch0 恒调（`0xA85020`）；ch1..3 仅当 `ctx+0x3d8/+0x3dc/+0x3e0 == 1`（`0xA84FFC–A8501C`）。ch1 若影子 IHW（`sp+0x3a6`）==0，回退为 ch0 的 `{OVW,OH[0],OHW[0]}`（`0xA85BC0–D0`）。
8. `0xA8509C–A854C0`：SDC/PRCH/LRSB/LRMD 等（§2.2）。

**结论（◆）**：
- **OHW[0..3]**：`strip_num>1` 由 `strip_info_r.h_pix[0..3]` 决定；`strip_num<=1` 由 `img_in.W` 决定（OHW[1..3]=4/2/2）。
- **OVW(ch0)**：恒由 `img_in.H` 覆盖（`entry+0x3c`）。
- **IHW/OH/OVW(ch1..3)/OHW[4..7]**：恒由影子 `ctx+0x3F8` 决定（IHW=ctx+0x406，OH=ctx+0x3F8+0x12…，OHW[4..7]=ctx+0x3F8+0x2a…）。
- 因此 **"h1v3 全宽"必须同时满足**：`entry+0x138=1`、`img_in.W≈6084`、`img_in.H≈1370`、影子 `IHW≈6088–6092`（若影子 IHW 仍 3050，即使 OHW=6084 也是半新半旧配置）。

### 2.4 h1v3 的 LDIV 期望值（◆ 公式 + ◇ 数值，含更正）

| 字段（LDIV 寄存器偏移） | 旧 h=2 实测 | 旧 h=3 实测 | **361 h1v3 期望（修正）** | 依据 |
|---|---|---|---|---|
| IHW `+0x10` | 3050 | 2032 | ≈6088–6092 | 影子值；旧 h1 实测；H_win+4~8 |
| OHW[0] `+0x80` | 3004 | 未记（≈2028） | **≈6084**（若 img_in.W=H_win）或 ≈6064（若取 Hact） | `strip_num=1` 时=entry+0x38 |
| OH[1] `+0x64` | 3042 | 2028 | ≈6084（仅参考；ch0 用 OHW[0]） | 旧 h 值=6084/h |
| OHW[1] `+0x84` | — | — | 4（`strip_num=1` 路径） | `0xA859A4` |
| OVW `+0xA0` | 2052 | 1376 | **≈1370** | `entry+0x3c`；361 `V_start+V_win=232+1138=1370` |
| IV `+0x0c` | 未记 | 未记 | 待读（影子） | — |

**OVW 数值对账（◆ 文件/字段 + ◇ 因果）**：
- 旧 h2 `2052` = **SDM7** `V_win 2026 + V_start 26`（body `0x20C3A20`）；
- 旧 h3 `1376` = **SDM23 与 h3v3 族** `1352 + 24`（SDM23 `0x20C3420`、SDM4 `0x20C34E0`、SDM5 `0x20C37E0`）；
- 旧 h1 `2418` = **SDM11** `V_win 2388 + V_start 30`（`0x20C4020`，h1v1）；
- **361 SDM10 h1v3**：`V_start 232 + V_win 1138 = 1370`（且 361 已把 `+0x36 V_total` 改为 1370）。
> 这是本文对 u192/819 旧期望的关键更正：**`OVW≈2418` 是 h1v1 的指纹，不是 361 h1v3**。v95geom3 判读应写：`OVW≈1370` = h1v3 16:9；`2418` = h1v1（SDM11 类）；`2052` = h2 SDM7 类；`1744` = SDM18 h2v2；`1376` = h3v3。

### 2.5 "若 app 按 h2 基线（3050/3042/3004/2052）配 h1v3 → 左半"是否成立？

**分层回答（◆ 代码/算术 + ◇ 因果）**：
- **成立的部分**：若 `strip_num` 仍=2（h2）或 `img_in.W` 仍=3042，则 `OHW[0..1]` 会是 3004/3042（`0xA84F30–68` 或 `0xA84F3C`），LDIV 按半宽读/切行 → 下游收到 3042 有效列；而显示/发布按 6064 配置 → 左半留白。`T0[46]=7`（回 h2v2）满幅、`T0[46]=10`（h1v3）左半，与该机制一致。
- **不充分/可能相反的部分**：
  1. 若只把影子改回 h2（IHW=3050/OVW=2052）但 `img_in.W=6084`、`strip_num=1`，则 OHW[0]=6084 仍全宽，IHW/OVW 只是旧值；**单独看影子不能判左半**。
  2. 若 `strip_num=1` 且 `img_in.W=3042`（config 认为 h=1 但源只给 h2 的 3042），OHW[0]=3042 → 显示把 3042 拉满 960（应满屏拉伸，不是左半）；此时若仍左半，须看输出侧（H3′-out）或显示只消耗 3042 列。
  3. 若 `strip_num=2`、`img_in.W=6084`，calc_strip 会把 6084 切成两段（≈3042/3042）并通过 OH/OHW 组合输出；输出是否左半取决于 LDIV 多段拼法（OH[0]/OH[1]/OHW[0]/OHW[1]），不能只凭"h=2"断言左半。
- **判定必须读**：`entry+0x38`（img_in.W）、`entry+0x138`（strip_num）、`entry+0xA8`（strip_info_r.h_pix[0]）、`ctx+3F8+0x0e`（IHW）、`ctx+3F8+0x10`（OVW）、`ctx+3F8+0x22`（OHW[0]）**同拍**。三种组合分别对应 H3（源半宽）、影子未跟、H3′-out。

### 2.6 SEN ctx+0x3F8 的构造者与内容（○ 边界）

- **构造者未找到（○）**：CE imgpipe 区域（`0x9C5000–0xAB6000`）内对 `#0x3f8` 的 `add/sub` 只有 `0xA84914`（**读**，拷到栈）；无 `str` 指向 ctx+0x3F8；无 0x1E0/0x78 的 memcpy 写（仅 `0xA84920` 循环拷 0x78）。全区域也未见把 `ctx+0x3F8+0x00..0x5D8` 逐字段写的指令。⇒ 该 0x1E0 块很可能由 **CE 区外（公共/请求构造层或初始化）**写入，或由运行期 `memcpy` 整块带入（地址形态未落在 0x3F8 立即数上）。
- **可读点**：SEN entry→`[+0x28]`=ctx；读 `ctx+0x3F8..0x5D8` 全 0x1E0 B（ch0..3 各 0x78）。若 ch1..3 全 0，说明只配 ch0，符合 `0xA84FE8–A85090` 的 ch1..3 使能门。
- **内容判读**：ch0+0x0e=IHW、+0x10=OVW、+0x12..=OH、+0x22..=OHW、+0x38..=PMD、+0x58..=LRMD（LRMD 由 `set_config_fix` 写，见 §2.1）。`ctx+0x3d8/+0x3dc/+0x3e0` 为 ch1..3 使能；`ctx+0x3d0` 被 `0xA846E0` 读（`==1` 走分支）；`ctx+0x400`（=ch0+0x08）为输出计数。
- **未决**：影子 IHW/OVW 是"app 按 SDM 算好写"还是"由图像格式/请求写入"——决定修法（改 app 配置 vs 改 CE 层）。v95geom3 读影子即可先判"是否跟随 h1v3"。

---

## 3. Q3 · VIF/显示侧：960×640/540 的源窗从哪来、能否源取 3042/半幅

### 3.1 链（◆ 复核 u182/u174）

```
sfw_videodev 0x903680(videv, w1=slot, x2=slot_ptr)
  0x9036E4 ldp w25,w24,[x19,#0x40]   ; slot+0x40/44 → 偏移
  0x9036E8 ldp w21,w28,[x19,#0x48]   ; slot+0x48/4c → start x/y
  0x90371C ldp w3,w1,[x19,#0x50]     ; slot+0x50/54 → W,H
  0x903720–2C  W'=max(0,W−负偏移), H'
  0x903AD0 stp w26,w27,[sp,#0xe8]    ; P+0x28/2c = W',H'
  0x903AFC bl 0x430da0(x0=P)
→ 0x430DA0→0x405240→0x404F80(P):
  0x405030 ldp w3,w2,[P+0x20] → D+0x58/5c(rect x/y)   [0x405090]
  0x405034 ldr w1,[P+0x2c]; 0x40506C ldr w0,[P+0x28]
  0x40508C stp w0,w1,[sp,#0xb0] → D+0x50/54 = P+0x28/2c
  0x405094 stp w0,w1,[sp,#0xc0] → D+0x60/64 = 同值（恒等）
  0x40503C ldr d0,[P+0x18] → D+0x20/24(stride)        [0x405048]
  0x405038 ldp x6,x7,[P+8] → D+0x10/18(Y/C base)       [0x405044]
  D+0x40/44 ← P+0x28/2c（对齐路径 0x405060/178–190）
→ 0x102CDA0(w0=ch,w1=?,x2=D,...)
→ 0x1037010→…→0x102D500（写 T=0x1_17CE84B8）
→ 0x102D120:
  0x102D1EC bl 0x10249E0(ch,&param) → 0x1023CA0 取 0x1_0FABD318[ch]
  0x102D20C bl 0x102C4D0(ch,param,...)
  之后 0x102C6E0(ch, desc, ...)
```

### 3.2 960 源窗（x/width）从哪来（◆）

- `slot+0x50/+0x54` = 显示面 W/H（`0x903378` 从 `avio_vfmt_size 0x4115D0` 得 960×640，经 `0x904290` 写 `slot`；u182 §2.1/§2.3）。`slot+0x28/+0x2c`→P+0x18/1c=stride（`0x903834/928/B28/B5C ldp w6,w7,[x19,#0x28]`→`0x903AA0 stp w6,w7,[sp,#0xd8]`）；`slot+0x10/+0x20`→P+0x08/+0x10=Y/C base（`0x903738/3C`→`0x903A9C`）；`slot+0x40/44`（偏移）→ P+0x20/24 rect（`0x9036E4`、`0x903ACC stp w0,w4,[sp,#0xe0]`）；`slot+0x48/4c`（start x/y）→ 调整 Y/C base（`0x9036E8`、`0x903840 madd w0,w28,w6,w21; add x4,x4,w0`）；`slot+0x50/54`→P+0x28/2c W/H（`0x90371C`、`0x903AD0`）。**没有 SDM/LDIV 输入**；`0x903680` 无 SDM 调用。
- `P+0x28/+0x2c` = slot W/H；`P+0x20/+0x24` = rect x/y；`P+0x18/+0x1c` = stride。
- `D+0x50/54` = `D+0x60/64` = P+0x28/2c；`D+0x58/5c` = P+0x20/24；`D+0x20/24` = P+0x18/1c；`D+0x10/18` = P+8/10。**D 内没有 3042/6064 来源，且 +0x50 与 +0x60 恒等（1:1，无缩放）**。
- `0x102C4D0`：param=`0x1_0FABD318[ch]`（ch0=960×640；ch1..3=720×480，u174）；只对 `block+0x10(base)!=0` 的块，按 `0x1024F90` 比值和 `param_lo/param_hi` 缩 `+0x50/+0x54/+0x60/+0x64`（`0x102C57C/5BC–5F8`），**不碰 `+0x20/+0x24` stride、不碰 `+0x10/+0x18` base**；`ch>3` 走 `b.hi` fast-path 不裁（`0x102C4F0 b.hi 0x102C640`）。
- `0x102C6E0`：`0x102C828 x0=desc+0x58`（rect）→ `0x1024F70→0x1023E10` 与 `x21`（param）做**相交有效性判定**；`0x102C838 ldp w3,w2,[desc+0x50]` 才是最终 W/H；`0x102C7AC ldr w0,[desc+0x40]` round_up(128)；`0x102CA34 bl 0x105CC00`（`IM_DISP_Set_Input_Size`）、`0x102CA10 bl 0x105D250`（`IM_DISP_Set_Addr`）（末两跳来自 u182，本文未再逐条展开）。
- **更正**：`0x1023E10` 只在 rect 与 limit 有交集时把 rect 原样拷回（`0x1023E58 ldp x8,x9,[x0]; 0x1023E5C stp x8,x9,[x2]`），无交集写 0；**它不是求交裁剪**。裁剪只发生在 `0x102C4D0` 对 D 的 `+0x50/54/60/64`。

### 3.3 能否出现"源取 3042 列/取半"？

**静态结论：在 VIF/DISP 层不可能（◆）**。
- `D`/`slot` 的 W/H 只有 960×540/640 与（上限 960×640）两组来源；`0x102C4D0` 只会把超过上限的值缩小到 ≤960/640；`0x102C6E0` 不再放大。任何 3042/6064 值若真进入 D，必先在 `0x404F80` 入口 P 或 `0x102CDA0` 入口 D 被 `0x102C4D0` 缩成 ≤960（FD 站看到的是裁剪后值，u182 §2.4）。因此 **FD=960 不证明 builder 输入是 960**，但 **FD=3042 一定意味着 param 异常或 ch>3 fast-path**，不是正常显示链。
- 显示只"消费 960 成品缓冲"；若缓冲里只有左半有效列，只能是**写缓冲的上游（CE/RSZ/传感器）只填了半宽**或**描述符源窗/裁剪另有通道（app 外 VOU/DISP）**。app 内 VIF 无法把 960 裁成 3042，也无法把 6064 缩成半宽。
- 4K 通道固定 4096×2160/stride 0x4000（`0x406ED0`/`0x407ED4`，u182），与 960 无关。

---

## 4. Q4 · H3 vs H3′-out 静态裁决、v95geom3 站点与判据

### 4.1 从链上参数推"最可能由哪个参数造成"（◇→强）

按"能独立产生左半留白 + 361/7 行为翻转"排序：

1. **`img_in.w`（SEN entry `+0x38`）仍 3042/3032，且/或 `strip_num`（`+0x138`）仍 2** — 源配置半幅（**H3 配置/上游**）。
   - 机制：`calc_strip`→`strip_info_r.h_pix[0..1]≈3042`→LDIV `OHW[0..1]≈3004/3042`（`0xA84F30–68`）；显示按 6064→960 缩整帧 → 左半 480px。`T0[46]=10` 只动了 SDM10 窗口/h/v，若 CE 请求的 `img_in/strip_num` 由旧 h2v2 请求对象或影子固化，就会这样。
   - **数值归属**：3042 正是 h2v2 档 SDM18/SDM7 的 `H_win`（不是 6084 的任意二分之一）；结合 §1.4/§2.4 的"LDIV 宽度跟 H_win"，左半最简解释 = **生产者仍按 h2v2 H_win 读出**，显示/config 按 SDM10 h1v3 布置 960。
2. **影子 IHW/OVW 未跟 h1v3（仍 3050/2052）** — LDIV 半旧配置。单独不能造成左半（OHW 仍可能 6084），但会造成"半新半旧"（IHW 3050/OHW 6084/OVW 2052），是强诊断指纹；若 `OHW[0]` 也落在 3042 则是 1+2 叠加。
3. **H3′-out：`strip_info_w.h_pix[0]`/`global_out.w`/`rsz_out.w`≈480/3042**，而源 6084 全宽。机制上是 RSZ/MEM 输出窗或下游 MEM ctx+0xD84 表取半；静态上无 SDM 依赖，须靠 live 排除。
4. **源窗 x 偏移/裁剪（H3′-src）**：`img_in.x`/`strip_info_r.h_pix_ofst`/`HSTA` 取半起点。但 `strip_info_r.h_pix_ofst` 在 `set_config` 只进 OH[0..3]（`img_in.x+上游ctx+0xF4`）；若 x=3042 而 w=3042，会显示右半而非左半；若 x=0,w=3042 且输出 960 → 拉伸满屏（非左半）。⇒ 单靠源窗 x/width 不能产生左半留白（除非同时输出侧只写 3042）。
5. **显示描述符/VdOut/PUB/GW/裁剪**：u182 已排除；本文复核 VIF 链无 3042 来源。**不投**。

**旁证（◇，行为级）**：
- **345（SDM23 原生 h1v3，V_win=1352）满屏**、**307 B′（SDM14 16:9 6084×1138 h1v3）取景满幅但录制左半 3032**（`sdm23_route §6`）。说明：① 整条链在"原生 h=1"时能做到全宽（支持 H3 的可达性）；② 当 h1v3 配置只落在某一段（B′ 的录制段）时，该段就出现半幅——与"h=1 配置未传到 `strip_num/img_in/LDIV` 时半幅"的 H3 机制一致；③ H3′-out 若成立，也须解释为何 B′ 的录制段（另一条输出链）同样半幅——更支持"源/分段几何"而非"显示描述符"。
- **361 的 h1v3 是"借槽 dead id"手改 SDM10**（u158/chain_master）：SDM10 的 `h/v`、窗口改了，但 T0/行/CE 请求/影子可能仍按旧链；这正是 H3 配置/上游失配的典型形态。
- 因此本文静态裁决：**H3（配置/上游源半幅）优先度明显高于 H3′-out**；但在读到 `strip_info_w/global_out/rsz_out` 之前，仍不能把 H3′-out 判死。

### 4.2 判读表（v95geom3 同拍）

| 观测组合 | 判定 | 下一步 |
|---|---|---|
| `entry+0x38≈6084`、`+0x138=1`、`+0xA8≈6084`、`ctx+0x3F8+0x0e≈6088–6092`、`+0x10≈1370`、`+0x22≈6084`，但屏左半 | H3 变体（LDIV 配好但硬件/传感器实际列仍半）或 H3′-out | 读 `strip_info_w`/`global_out`/`rsz_out`、Y/C 多点；查 LDIV 实际寄存器（`0x16003010/+0x80/+0xA0`）是否写入 |
| `entry+0x38≈3042/3032` 或 `+0x138=2/3`、`+0xA8≈3042`、`OHW[0]≈3004/3042`、`IHW≈3050`、`OVW≈2052/1744` | **H3（源/配置半幅）**；最可能 `img_in/strip_num` 仍是 h2v2 | 查请求构造器/影子写者；见 §5 修法 |
| `entry+0x38≈6084`、`+0x138=1`、`+0xA8≈6084`、`OHW[0]≈6084`，但 `entry+0xE8≈480/3042` 或 `entry+0x94 global_out.w≈480/3042` 或 `rsz_out.w≈480/3042` | **H3′-out**（输出/描述符侧半幅） | 查 MEM ctx+0xD84 表/RSZ rsz_out/下游输出 builder；改输出侧 |
| `entry+0x38=6084`、`OHW[0]≈6084`、`strip_info_r` 6084、`strip_info_w` 960、`global_out` 960、D=960×540/640，但屏仍左半 | 显示面缓冲/Y 只写半，或 app 外 VOU/DISP/MONI 源窗 | Y/C 多点；检查 app 外源窗（风险高）；查 D 入口 pre-clamp |
| `OVW≈2418` | 配置落到 **h1v1（SDM11 类）**，不是 361 h1v3 | 查 SDM/影子来源；属竖窗/模式错配 |
| `FD=960` 但 `pre-clamp D/P W/H=3042/6064` | builder 输入异常（param 非 960×640 或 ch>3） | 查 `0x1_0FABD318[ch]`、`0x102CDA0` 入口 |
| `ctx+0x430!=0` 或 `begin_in+0xB34=1` | h-mix 开（相位/半幅另一路） | 与 LDIV 分开记；h-mix 也会合并相位 |

### 4.3 v95geom3 站点/字段清单（先 DRAM，后 MMIO；同包同拍）

**A. 入口与 SEN entry（必读，DRAM）**
- `0x4_172E5FE0 + u*0x2E0`：`+0x00` state（非 0/7）、`+0x04..0x13` 8×s16 pipe 索引（找预览链）；`+0x14..0x213`（0x200B 映射，含 LDIV 配置可能，○）。
- `0x4_17875938 + idx*0x2D0`（SEN/IPU/RSZ/MEM entry）：`+0x04` CID、`+0x24` flags、`+0x28` ctx ptr、`+0x38` **img_in.W**、`+0x3c` **img_in.H**、`+0x52` 上游、`+0x66` 下游、`+0x138/+0x139` strip_num/target、`+0x84..0x93` global_in、`+0x94..0xA3` global_out、`+0xA8/+0xB8/+0xC8/+0xD8` **strip_info_r.h_pix[0..3]**、`+0xAA/BA/CA/DA` v_pix、`+0xE8/+0xF8/+0x108/+0x118` **strip_info_w.h_pix[0..3]**、`+0x128` in_format。
- 判据：正常/h1v3 `img_in.W≈6084`、`strip_num=1`、`strip_info_r.h_pix[0]≈6084`（对齐粒度内可 6080/6084）、`strip_info_w.h_pix[0]≈960`、`global_out.w≈960`；异常见 §4.2。

**B. SEN ctx（必读，DRAM）**
- `[entry+0x28]+0x00/+0x02/+0x04`（**in_frame W/H/stride**，IPU 消费）、`+0x20` format、`+0x24` 计数、`+0xAC..+0xEB`（strip_info_r 传播源）、`+0x3D0..0x3E8`（LDIV 使能/模式）。
- `ctx+0x3F8` 起 0x1E0（4×0x78）：ch0：`+0x0c` IV、`+0x0e` **IHW**、`+0x10` **OVW**、`+0x12..0x21` OH[0..7]、`+0x22..0x31` OHW[0..7]、`+0x32/34` OH2/OHW2、`+0x38..0x57` PMD、`+0x58..0x77` LRMD。ch1..3 同构。
- 判据：IHW≈6088–6092、OHW[0]≈6084、OVW≈1370（h1v3）；IHW≈3050/OHW≈3042/OVW≈2052→h2；IHW≈2032/OHW≈2028/OVW≈1376→h3；OVW≈2418→h1v1。

**C. 下游 MEM / RSZ / IPU（H3′-out 判别，DRAM）**
- MEM entry→ctx `+0xD84` 5×16B 表（`+0xDD4` 第二表）；`global_out` 来源。
- RSZ entry `+0x94..+0xA3` global_out、`+0xE8` strip_info_w.h_pix[0]；MEM `ctx+0x688`：`+0x20..0x2C` rsz_in、`+0x94..0xA0` rsz_out（候选；u192 §1.4）；RSZ per-unit 表 `0x4_17375C60+unit*0x58`。
- IPU entry `+0xE8` strip_info_w.h_pix[target]（`out_frame.w` 来源；IPU 在 RSZ 后应 960，在 RSZ 前应 6084/3042，链序 ○）。
- 判据：源 6084 而 `strip_info_w.h_pix[0]/global_out.w/rsz_out.w`≈480/3042 → H3′-out。

**D. 显示 pre-clamp / slot / limit（DRAM；可选 MMIO 上限读）**
- slot（`0x903680` 入口 x2）：`+0x10/+0x20` Y/C base、`+0x28/+0x2c` stride、`+0x40/+0x44` 偏移、`+0x48/+0x4c` 起点、`+0x50/+0x54` **源窗 W/H**。
- P（`0x404F80` 入口 x0）：`+0x08/+0x10` Y/C base、`+0x18/+0x1c` stride、`+0x20/+0x24` rect、`+0x28/+0x2c` W/H。
- D（`0x102CDA0` 入口 x2）：`+0x10/+0x18` base、`+0x20/+0x24` stride、`+0x40/44`、`+0x50/54`、`+0x58/5c` rect、`+0x60/64`（=+0x50/54）。
- `0x1_0FABD318` ch0..3 `{W_limit,H_limit}`（960×640/720×480）与 `0x102C4D0` 裁剪、`0x102C6E0` 的 `0x1024F70` 判定。
- 判据：正常 960×540(640)/stride 0x600；若 pre-clamp D/P 出现 3042/6064 → builder 输入异常；若只有 slot 960 而输出左半，问题不在 VIF。

**E. Y/C 缓冲多点（若可达）**
- D+0x10（Y base）；采样左/中/右、多行；H3（源半宽）与 H3′-out（输出半宽）都可能右半空/常量，需结合 A/B/C 字段区分。若 Y/C 落在不可读窗口（416/421，`0xC_9F…`）则不作主判据（u192 边界）。
- 可加 `0x1_0FABD318`、`avio_vfmt_size` 旁证。

**F. h-mix/LRSB 旁证（与 LDIV 分开记）**
- `begin_in+0xB34/+0xB38`（PA `0x4_0F820B34/+38` 候选、或 `0x4_0FAB2970+0x318` 解引用）、`begin_res+0x08/+0x09/+0x0C`、CE pipe `ctx+0x2CC/+0x430`。正常均 0/off；若 h-mix 开或 LRSB 开，记录但不与 LDIV 混判。

**预算/安全**：全部为 DRAM 只读；一包控制在 A（usecase+4 entry）+ B（SEN ctx 0x600B）+ C（MEM/RSZ/IPU 各 0x100B）+ D（slot/P/D）≈ 2–3 RD 组；**不读 `0x16003000` MMIO 作为主判据**（若允许，只读 5 个寄存器：`+0x10/+0x64/+0x70/+0x80/+0xA0`，且与影子对照）；不写任何地址。

---

## 5. Q5 · 修法候选（风险/收益）、4B、不投、历史更正

### 5.1 修法候选（按风险/收益排序，◇）

| # | 修法 | 前提/判据 | 收益 | 风险/代价 |
|---|---|---|---|---|
| **R1** | **修配置/上游，使 h1v3 全链几何一致**：使 SEN `img_in.W≈6084`、`img_in.H≈1370`、`strip_num=1`、`strip_info_r.h_pix[0]≈6084`、LDIV 影子 IHW≈6088–6092/OHW[0]≈6084/OVW≈1370 跟随 h1v3 | v95geom3 证 H3（`img_in.w/strip_num/h_pix` 半幅或影子旧） | 根治，保留 h1v3/PD/1080 | 需先定位写者（§2.6 ○）；若生产者（SRO/LDIV/传感器）实际仍只出 h2 列，还需同步改生产者；可能影响 PD/1080，需 30p/静照回归 |
| **R2** | **若 H3′-out 坐实：改输出侧**（MEM ctx+0xD84 表 / RSZ `rsz_out` / `strip_info_w` 写者） | 源 6084 全宽、`strip_info_w`/`global_out`/`rsz_out` 半幅 | 低风险、影响面小、可保留 h1v3 | 需先读 C 组；若是 app 外 VOU/DISP 源窗，app 内改不了 |
| **R3** | **退回 h2v2 配置**（`T0[46] 10→7` 类，4B 诊断） | 仅用于对照，非交付 | 验证"配置跟随"与确认左半归属 | **失 h1v3/PD/1080**；只作诊断，不作修复 |
| **R4** | **只改 LDIV 寄存器/影子 IHW/OHW/OVW** | 仅当确认"源数据已全宽、仅 LDIV 配半" | 4B 级、易回滚（掉电/冷启） | 若源只填 3042，把 OHW 改 6084 只会把半幅拉伸/带黑边，不产生缺失像素；直接写 MMIO 还需防无回滚；**不首选** |
| **R5** | **改 strip_info_r/entry+0x38 等 DRAM** | 同 R4 前提 | 与 R4 类似 | 若生产端未跟，效果同 R4（只改消费参数）；且改 DRAM 影响 PD/其他行，需冷启重建；不首选 |
| **R6** | **改显示面/slot/裁剪上限**（`0x1_0FABD318`、D/P W/H） | — | 无 | **不投**：无法产生缺失的右半；历史全负；破坏所有模式 |

**推荐的只读诊断/4B 策略**：
- **0 变量**：先跑 v95geom3 A+B+C+D，直接判 H3 vs H3′-out（无需写）。
- **4B 单变量（诊断）**：`T0[46]=10→7`（已知：满幅、失 h1v3/PD/1080）验证"配置/行"因果；**其余 4B 不建议**——改影子/entry 字段的 4B 无法区分"源半幅 vs 输出半幅"，且可能把半幅变成拉伸/花屏；改 MMIO 风险更高。
- **4B 若必须选**：只考虑只读回滚的 DRAM 影子字段（如 ch0 `IHW` 或 `OHW[0]`），前提是 v95geom3 已证"源 `img_in.w=6084` 且 `strip_info_r.h_pix=6084` 但 LDIV 寄存器为 h2"；即便如此，也要先确认源数据全宽。

### 5.2 不投清单（当前证据下）

- 显示表 `0x1_1EAD8370`、VdOut `0x1_1EAF1280`、descB、TG、`0x1_0FABD318`、PUB/GW 字段、`0x102C4D0/0x102C6E0` 裁剪：u182 已排除，本文复核 VIF 链无 3042 来源；**不投**。
- 直接写 LDIV `0x16003000` MMIO、LRSB、h-mix 开关：非必要；无回滚（仅掉电/冷启）；**不投**。
- 改 41×19/41×13 PD 网格：与 EVF 宽度无共享变量；**不投**。
- 无证据的 "A1"（24B C→movieCtx）：已证伪（u148），不改宽度；**不再投**。
- `row109.eSM 46→42`：高连带（动 h1v3/1080/PD/快照）；**不投**（除专门 config-vs-source 诊断）。

### 5.3 历史更正/冲突表（本文新增）

| 旧说法 | 更正 | 证据 |
|---|---|---|
| u192：`ce_imgpipe_ipu_set_config_w 0xA2F2A0` | 该函数入口日志名为 **`ce_imgpipe_ipu_set_start_dce`**（`0xA2F314` 串）；u192 的 `ipu_set_config_w` 是描述性命名；功能仍是 IPU in_frame/strip_info_w 配置 | `0xA2F308–31C` 字面量 |
| u192：`0x1094F40/0x1096B30/0x1096C80/0x1096CC0/0x1097440` 写 LDIV 字段 | **只有 `0x10944D0→0x1089280` 写 LDIV IHW/OH/OHW/OVW/PMD/CTL；`0x1094440→0x1089240` 写 LDIV LRMD；其余是 SDC/PRCH/LRSB/`0x16800000`** | 各 thunk 基址 + 名表 `0xF2C5A0/0xF4AC30/0xF08828/0xF0C7E8` + 写函数 `0x1089280/0x1089240/0x108A460/0x108ECB0/0x108F140` |
| u192：4×0x78 B 的 LDIV 影子块（语义未细分） | **4×0x78 = LDIV ch0..3**（`0x16003000+ch*0x200`）；每 ch 含 8 组 OH/OHW（多段输出，◇），ch1..3 由 `ctx+0x3d8..0x3e0` 使能 | `0x10944D0`（ch*0x200）、`0x1089280` 循环 i=0..7、`0xA84FFC–A8501C` |
| old 819/u192：h=1 期望 `IHW≈6088–6092、OHW[0]≈6084、OVW≈2418` | **OVW 是 `V_start+V_win`**；`2418` 是 h1v1（SDM11）指纹；**361 h1v3 期望 `OVW≈1370`（232+1138）**，`IHW≈6088–6092`、`OHW[0]≈6084` 保留 | 旧三档 `2052=2026+26(SDM7)`、`1376=1352+24(SDM23)`、`2418=2388+30(SDM11)`；361 `232+1138=1370`；`0xA84FD4` OVW←entry+0x3c |
| u192：strip_info_r.h_pix[0..3] 覆盖 4 个字段（`0xA84F30–68`） | 仅 `strip_num>1`；**`strip_num<=1`（h=1）时 OHW[0]←`img_in.W`、OHW[1..3]=4/2/2、OH[1]←影子 OH[4]**；strip_num=2/3 时覆盖数量相应减少 | `0xA84F28–68`、`0xA85988–B8` |
| u182：`0x1024F70/0x1023E10` 把 rect 与 limit "求交" | 实际是**相交有效性判定**：相交则原样拷回 rect，否则写 0；不计算裁剪尺寸 | `0x1023E10–5C` |
| u158：`display W=Hact·h` 与 `T0[46]` 关系 | 保留；本文补充：`VIF D/slot` 源窗恒 960，**不来自 SDM/LDIV**；`T0[46]=10` 的 SDM10 只影响配置/行，若 CE `img_in/strip_num` 未跟则成 H3 | §3、§4 |
| "LDIV=行分割" | 更准确：**LDIV 是 SEN 水平读出分段/抽取块**；宽度场跟 **H_win**（h1 档 6084、h2 档 3042、h3 档 2028），OVW=`V_start+V_win`；含 OH/OHW 多段与 IHW/IV/OVW/PMD/LRMD 模式；不是显示裁剪 | §2.1–2.4 |

---

## 6. 结论与下一步（≤5）

**结论（◇→强）**：
1. 左半的最可能静态载体是 **SEN/CE 源配置半幅（H3）**：`img_in.W` 仍 3042/3032 且/或 `strip_num` 仍 2 → `strip_info_r.h_pix` 半幅 → LDIV `OHW[0..1]` 半幅；显示侧 960 源窗与 VIF 裁剪不可能产生 3042/左半。
2. **H3′-out 未排除但次优先**：只有 `strip_info_r`/`img_in.W`≈6084 而 `strip_info_w.h_pix[0]`/`global_out.w`/`rsz_out.w` 半幅时才成立。
3. **LDIV 期望值已更新**：361 h1v3 应为 `IHW≈6088–6092、OHW[0]≈6084、OVW≈1370`；`OVW≈2418` 是 h1v1（SDM11）指纹，`2052` 是 h2 SDM7，`1744` 是 SDM18；`OVW` 是模式指纹。
4. **修法**：先只读判 H3/H3′-out；H3 修配置/上游（`img_in/strip_num/影子`，必要时生产者）；H3′-out 修输出侧；不投显示表/MMIO 写/4B 盲改。**保留 h1v3/PD/1080** 是目标，退回 h2v2（T0[46]=7）只作诊断。
5. **边界**：SEN ctx+0x3F8 写者、`strip_info_w` 写者、`img_in`/`strip_num` 的请求构造器未在 CE 区内找到（○）；需 v95geom3 或下一轮静态扫描（`0x9C5xxx` 公共层/请求层）补。

**下一步（≤5）**：
1. 跑 **v95geom3（只读）**：usecase→SEN/IPU/RSZ/MEM entry + SEN ctx（含 `ctx+0x3F8` 0x1E0）+ MEM/RSZ/IPU 输出字段 + slot/P/D pre-clamp + Y/C 多点；**不读 MMIO 为主**。
2. 同拍对照 §4.2 判读表，先定 **H3（源/配置）** 还是 **H3′-out**，并记录 `OVW` 指纹（1370/2418/2052/1744/1376）。
3. 若 H3：离线追 `entry+0x30..3f`/`entry+0x138`/`ctx+0x3F8` 写者（重点公共层 `0x9C5xxx` 与请求构造器），确定改配置还是改生产者；再评估 1 个字段的单变量。
4. 若 H3′-out：读 `0x4_17375C60` per-unit 表、`MEM ctx+0x688`、`global_out`/`rsz_out`/`strip_info_w`，定位输出侧写者并评估低风险修法。
5. 行为回归：30p/静照/1080/60p 10 s + 2 次冷启；不预授权任何写；NAND 零写、仅掉电/冷启回滚。

---

## 附：关键地址/字节/指令速查（file 偏移）

### A. CE imgpipe / SEN / RSZ
| 项 | 地址 | 关键指令/字节 |
|---|---|---|
| RSZ det_img_info | `0xA73020–0xA73F90` | `0xA73054–68` global_in←上游+0x94（`48a48079 e90308aa 0305009b 63500291 641440a9 e41400a9`）；`0xA730AC/B0` 下游客 ctx+0xD84/+0xDD4；`0xA7312C–48` strip_info_r←上游 ctx+0xAC/0x40B（`a34a47f9 175a80d2 560c179b … d937d697`）|
| IPU set_config | `0xA2F2A0`；in_frame `0xA2F424–50`；out `0xA2F49C–D4` | `c0a48079 0014019b 011440f9 20004079 400700b9 20044079 400b00b9 20084079 400f00b9`；`40e44439 e102008b a110018b 25d04179 850700b9` |
| SEN calc_strip | `0xA888D0–0xA89160` | `0xA88938/3C` 读 entry+0x3c/+0x38；`0xA88944–48` memset 0x40；`0xA8894C–54` 写 h_pix/v_pix；`0xA88B58–C08` 多 strip 写；`0xA88A70/ABC/D54` 写 strip_num |
| SEN set_config | `0xA84660–0xA888D0` | `0xA84914–3C` 拷 ctx+0x3F8 4×0x78；`0xA84F30–68` OHW←strip h_pix；`0xA84F9C–D4` 计数/OVW←entry+0x3c；`0xA85988–B8` strip_num≤1 路径；`0xA85020/80` bl `0x10944D0` |
| SEN set_config_fix | `0xA8C1B0–0xA8C760` | `0xA8C1E0–1FC` 清 LRMD；`0xA8C240/2A0` bl `0x1094440`；`0xA8C2FC` bl `0x1094F40` |
| SEN calc_strip(det dispatcher) | `0xA90F90–0xA93C20` | `0xA913FC–A91450` global_in/out/in_format；`0xA91454–A91490` 上游槽；`0xA91B7C–D8` strip_num；`0xA91C7C/88` update_addr/set_config |
| SEN update_addr | `0xA82E40–0xA84660` | 地址/缓冲设置；无 strip_info/ctx+3F8 写 |
| pipe 表/usecase 表 | `0x1_17875938`/`0x1_172E5FE0` | stride 0x2D0/0x2E0（u192） |

### B. LDIV / HAL
| 项 | 地址 | 关键 |
|---|---|---|
| `0x10944D0` | ch*0x200+0x3000+0x16000000 | `ubfiz #9; add #0x3000; b 0x1089280` |
| `0x1089280` | LDIV 写 | CTL[0x08]、IV[0x0c]、IHW[0x10]、OVW[0xa0]、OH[0x60+4i]、OHW[0x80+4i]、PMD[0x40+4i]、OH2[0xac]、OHW2[0xb0] |
| `0x1094440`/`0x1089240` | LRMD 写 | `x1+0x58+4i` bit0 → `+0x20+4i` |
| `0x1094F40`/`0x108A460` | SDC 0x16007800+ch*0x800（ch≤13） | SDC +0x04/+0x20/+0x24/+0x28 |
| `0x1096B30`/`0x108A4B0` | SDC | +0x104/+0x108 |
| `0x1096C80`/`0x108AEB0` | SDC | +0x114 |
| `0x1096CC0`/`0x108AED0` | `0x16800000` 表 | ch 8..13 |
| `0x1097320`/`0x108ECB0`；`0x1097170`/`0x108EBA0` | PRCH 0x1600F500+ch*0x100（ch≤8） | +0x80/+0x84/+0x88；+0x0c |
| `0x1097440`/`0x108F140` | LRSB 0x1600FE00（base literal `0x10974B8`=`0x1600fe00`） | +0x04/+0x08/+0x0c/+0x10/+0x14/+0x18 |
| SDM bodies（表 `0x20C4320`→body 指针） | `0x20C3A20`=SDM7(Vsum2052)、`0x20C3960`=SDM18(1744)、`0x20C3F60`=SDM10 stock(4100)、`0x20C4020`=SDM11(2418)、`0x20C3420`=SDM23(1376)、`0x20C34E0`=SDM4(h3v3,1376)、`0x20C37E0`=SDM5(1376) | `Vsum=V_start+V_win`（LDIV OVW 指纹）；SDM10 361 改 `V_start 30→232、V_win 4070→1138 → Vsum=1370` |

### C. VIF/显示
| 项 | 地址 | 关键 |
|---|---|---|
| slot→P | `0x903680` | `0x9036E4/6E8`；`0x90371C` W/H；`0x903AD0` P+0x28/2c；`0x903AFC` bl 0x430DA0 |
| P→D | `0x404F80` | `0x405030/34/3C/38/6C/8C/90/94`；`0x4050A8` bl 0x102CDA0 |
| disp 主链 | `0x102CDA0`→`0x102D120`→`0x102C4D0`→`0x102C6E0` | `0x102D1EC` param；`0x102D20C` crop；`0x102C57C/5BC` 上限；`0x102C828` 0x1024F70；`0x102C838` W/H |
| param/limit | `0x10249E0`→`0x1023CA0`（`0x1023D00` 字面量=`0x1_0FABD318`，`ldr x0,[x0,w22,uxtw #3]` 取 `[ch]`） | ch0 960×640；ch1..3 720×480（u174）；getter 已逐指令核实 |
| rect 判定 | `0x1024F70`→`0x1023E10` | 相交→原样拷回；否则 0（`0x1023E58–5C`） |

### D. 边界/未决（诚实）
- ○ `SEN ctx+0x3F8` 0x1E0 块的写者（CE 区外）；`img_in`/`strip_num` 的请求构造器；`strip_info_w`（`+0xE4..`）写者（RSZ/SEN set_config/update_addr 内无直接 store，疑经 `0xA60DC0 ce_imgpipe_mem_get_info`/公共层）。
- ○ 361 时 SEN `img_in.W/H` 实际值（6084/1370 还是 6064/1136）——由上游请求决定；旧 LDIV OHW=6084 倾向 H_win。
- ○ `OH[0..3]`（strip_num>1 且上游槽存在时）的 `上游 ctx+0xF4/+0xF0` 来源；无上游槽时 OH 保持影子。
- ○ LDIV ch1..3 在实际 60p 是否使能（`ctx+0x3d8..0x3e0`）；旧基线 `OH[1]=OH[4]=3042` 是 ch0 内的多段值。
- ○ h-mix（`ctx+0x430!=0`/`begin_in+0xB34`）录制期 live 值；若开，会叠加相位/宽度效应，需与 LDIV 分开。
- 本报告所有 `OVW=V_start+V_win` 为旧实测三档 + SDM body 的**数值对账（◇强）**，未 live 验证 1370；v95geom3 读 `ctx+3F8+0x10` 或 LDIV `+0xA0` 即可一枪定。
