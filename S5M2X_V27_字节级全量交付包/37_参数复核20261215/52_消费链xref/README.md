# 52 · 消费链 xref 最后深挖（task-50 / xref2）

> 对象：LUMIX DC-S5M2X V2.7（MC8223X）`work/compress_pr_app.bin`（36,160,000 B；VA=`0x1_1CA36000`+file）、
> `work/unpacked/rtos/rtos.bin`（VA=`0x1_0F926000`+file）、`work/upd_tools/out/v27_plain/18_eep_fix.bin`、
> `work/unpacked/rootfs0|1/tree`（707 文件、61,759,178 B）。文中 app/rtos/eep 偏移均为 **file 偏移**，VA 另行标注。
> 性质：**本地离线只读**；未联网、未运行/连接模拟器或相机、未改任何原件；只写本目录 4 个文件 + 脚本。
> 复跑：`python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/52_消费链xref/xref_scan.py ...`；自检：`python3 -B .../selfcheck.py`。

## 0. 结果先行（7 条全覆盖）

| RID | 主题 | 本轮 | 一句话结论 |
|---|---|---|---|
| **MISC-0114** | LUT 消费者函数 | **限定** | 种子 `0x1E8F978` 全量 xref 闭合：仅名称表 `0x807538` 引用 → 解析器 `0x806BD0`；`.cube` 解析/装载链 `0x41B900→0x804900→0x808170` 定位；`lut_data/lut2_data` 槽→硬件/解析器的运行期绑定仍缺。 |
| **B2-0102** | LUTL/LUTE/LUTT 20B 元组 | **未决** | 三条 5×u64 记录已核；app 无 ADRP/指针/字面量指向 `0x11499C8` 或记录（目标页 0x11DB7F000 0 条 ADRP、0 指针）；53 组件/RTOS/rootfs 仅表自身命中；消费者仍未定位。 |
| **R2YTAB-0067** | map_B 另一调用者（槽 `0x81F658`） | **限定** | **B 槽调用者已定位**：file `0x81EE80`（w3=0 分支，`adrp #0x11D255000; ldr [x0,#0x658]`，w1=7）；C 槽 `0x81EA6C`（w3≠0），A 槽 `0x81EEC0`（特殊 ctx 分支，w1=5）。旧“w3=0→A、B 无调用者”作废。 |
| **NC2-0047** | LTM CG 4→7/8 映射 | **未决** | `0x17D22` 7 值→`0x805650`→`slot+0x6438`；CG setter 输入 `slot+0x65F6`（0x2E B）来自 builder `0x995580`（不读 `0x17D22`）；二者为同对象相邻不同子块，无 4→7/8 映射。 |
| **MCS-0027** | MCK bit1 / #0x108 默认槽 | **未决** | `#0x108` 走专用分支 `0x803E80` 后仍汇入同一 builder 调用 `0x82AAC0→0x823DF0`；未发现 #0x108 专用清零/独立构建器；默认槽 MCB=0 与 MCK=0x400 冲突仍在。 |
| **LTC-0091** | LTM setter w1 bank | **未决** | 6 个调用点全数定位：常量仅 `w1=0` 与 `w1=2`，另有动态 `w22/w26`（其中 `w26` 为首次成功返回 0）；无 1/3 常量；4 槽物理语义需写序/live。 |
| **WGT-0001** | R2Y TOP.CNTL 写者/语义 | **限定** | **更正**：CNTL 并非无写者——`0x109D2A0` 清 `0x16300000+pipe<<19`；`0x10B139C..0x10B13B0` 置 bits[9:8]=01（`LDR` 在 0x10B13A4、`BFI` 在 0x10B13AC、`STR` 在 0x10B13B0）、`0x10B1438..0x10B1440` 清 bits[9:8]（`LDR` 0x10B1438、`AND` 0x10B143C）。名称来自 dump 描述符 `0xE89270/0xE89268`；RTOS 0 命中；位语义仍需 live/文档。 |

**相对 `48_RTOS消费未决`/`45_管线其余未决`**：7 条中 3 条推进为**限定**（MISC-0114、R2YTAB-0067、WGT-0001），4 条保留**未决**并给出明确负结果/已扫范围。未改主表 `全量逐项复核.csv`。

## 1. 主要新证据与更正

### 1.1 WGT-0001：TOP.CNTL 写者定位（更正 `82-r2y-wgt`）

旧结论“app 内 129 个槽 + 182 处引用扫描未找到 CNTL 写者”漏掉了**索引型 store**（基址+`pipe<<19`，非 `[base,#0]`）。本轮指令级重扫定位：

1. **清零写者**：file `0x109D230` 函数（w0=pipe 0/1）在 `0x109D2A0`：`x2=[slot file 0x109D350]=0x16300000`；`x1=pipe<<19`；`str wzr,[x2,x1]` ⇒ 写 `0x16300000 + pipe*0x80000`（pipe0=CNTL，pipe1=0x16380000）。同函数还写 `+0x8000+0x1280/0x1284` 并清 per-slot 状态；调用点 file `0xA66964`。
2. **bits[9:8] 置 01**：file `0x10B1300` 在 helper `0x11DAD31A0(pipe)==0` 后，`0x10B139C`：`x0=[slot]=0x16300000; x19=pipe<<19; ldr w1,[x0,x19]; bfi w1,#1,#8,#2; str w1,[x0,x19]`；调用点 file `0xA688BC`。
3. **bits[9:8] 清 0**：file `0x10B13E0`，`0x10B1438`：`ldr w1,[x2,x0]; 0x10B143C and w1,w1,#0xFFFFFCFF; str`；调用点 file `0xA67430`。
4. **名称来源**：file `0xE89260..0xE892C8` 是 R2Y dump 描述符表，含 `0x11EBFF370 "IO_R2Y[0].F_R2Y.CNTL" ↔ 0x16300000`、`FGRCTL 0x14`、`SECCTL 0x18`；`0xE89070` 起的 dump 函数只读记日志，不是 MMIO 写者。
5. **跨组件**：RTOS 对 `0x16300000` 0 命中；rootfs1 的 8B 命中均为无关库字节模式，无 R2Y MMIO 代码；eep 无命中。
6. **剩余边界**：bits[9:8]（enable/standby？）与 `+0` 清零的物理语义、以及 `0x10B1300/0x10B13E0` 与 `0x109D230` 的先后序需 live 读回或寄存器文档。

### 1.2 R2YTAB-0067：B 槽调用者定位（更正 `58` §4.2、`48`）

- **槽**：`0x81F650/58/60` → `0x1_1E8C6C88/6D48/6CD8`（A/B/C；B=file `0x1E90D48`）。
- **读取点（全 app 仅 3 处，均为 `adrp x0,#0x11D255000; ldr x0,[x0,#0x650/658/660]`）**：
  - **B 槽 0x658**：file `0x81EE80`，`w1=7`；来自 `0x81EA5C cbz w3,0x81EE74` 的 **w3=0** 分支；`bl 0x11D2629B0` 插值后写 `out+0x00`。
  - **C 槽 0x660**：file `0x81EA6C`，`w1=7`；**w3≠0** 分支。
  - **A 槽 0x650**：file `0x81EEC0`，`w1=5`；仅当 `ctx+0xA74` 的 `tst #0xfffffff7` 非 0 且 `ctx+9/ctx+0xA` 均为 0（`0x81EA54→0x81ED08→0x81EE28/0x81EEB4`）进入，属备用分支。
- **调用者**：file `0x820068/0x820080`、`0x8210C8/0x8210E0` 成对 `bl 0x81EA20`：先 `w3=0`（B→`out+0x00`），后 `w3=1`（C→`out+0x80`），各 128 B u8 曲线。
- **结论**：B 槽非死槽，与 C 成对；旧“w3=0→A、B 无调用者”是分支目标误读。**未证**：B/C 两段曲线的语义命名与“双 pipe/双通道”物理对应；RTOS/rootfs 无引用。

### 1.3 NC2-0047：0x17D22 数据流闭合（负结果）

```
eep+0x17D22 (7×u16) → 0x804C80 / 0x804B90 / 0x805650（7 值缩放）
0x805650（唯一调用 0x803AF0）→ 12 项展开 → slot+0x9A00*idx+0x6438（3×12 组）
apply 0x8050E0（x1=slot+0x64C0）→ BLD setter x19+0xAA (=slot+0x656A) / CG setter x19+0x136 (=slot+0x65F6)
slot+0x65F6 的 0x2E B 块 ← 0x995580（0x268 B 输出，CG@+0x136；调用 0x8A58F8）← 10-keyframe 表 A/B（不读 0x17D22）
```
- 0x805650 输出与 CG setter 输入是同一 per-slot 对象中**相邻但不同子块**（`+0x6438` vs `+0x65F6`），静态不存在 `0x17D22→CG` 转换；`4→7/8` 节点映射仍未找到。
- 已扫：app 全量 ADRP/ADD/LDR/指针/调用图；RTOS `0x17D22/0x17D30` 0 命中。

### 1.4 MCS-0027：#0x108 默认槽路径收窄

- builder `0x823DF0` 唯一调用者 `0x82AAC0`（`0x82AB48`），`0x82AAC0` 唯一调用者 file `0x803BCC`。
- 入参：`x0=ctx`；`x1=[file 0x803FE0]=0x111676898`（默认槽 #0x108 block = 槽表 `0x110C83000+0x108*0x9A00+0x6898`；供 `0x82AB7C` 拷 0xA0 B 到 `dest+0x2628`）；`x2=base+0x6898+slot*0x9A00`（当前槽 dest）。
- `w0=0xA` 且 `slot=0x108` 走 `0x803E80` 专用分支：`x21=0x9ED000(=0x108*0x9A00)`、`x22=0x9F6688`、`x26=0x9F3438`、`x2=0x9ED100`，随后仍汇入 `0x803B8C/0x803BCC` 同一 builder 调用；**未发现 #0x108 专用清零或独立构建器**。
- `bit1=[ctx+0xC000+0x140]` 在 `0x824288` 判；备用路径 `0x825BE8` 读 `0x10F87C174..`（`eep+0xC174`，12 份 eep dump 全 0）。默认槽 MCB=0 与 MCK=0x400 冲突仍无法静态解释。

### 1.5 LTC-0091：6 个 w1 调用点

| 调用点 file | setter | 实际 w1 |
|---|---|---|
| `0xA3E394` | Set_Deknee `0x107AF00` | `0` |
| `0xA3E434` | Set_Knee `0x107B170` | `0` |
| `0xA3E5F0` | Set_Knee | `w22`（动态；前有 `0xA3DE7C ldrb [x25+0x2C]` 候选，也有返回覆盖；首次 Set_Knee=0 成功时进入，配表 `[x25+0x78]`） |
| `0xA3E648` | Set_Deknee | `w26`（动态；= `0xA3E434` 返回值，成功=0；配表 `[x25+0x58]`） |
| `0xA3E714` | Set_Knee | `2`（配表 `[x25+0x80]`） |
| `0xA3E740` | Set_Deknee | `2`（配表 `[x25+0x60]`） |

静态常量只有 0/2；`w1=1/3` 是否可由配置字段产生取决于 `x25+0x2C` 等运行期值。RTOS 无 setter 调用/无 `0x16A40000` 字面量；rootfs 的 `0x16A40000` 命中仅无关模块字节模式。4 槽物理语义仍未定。

### 1.6 MISC-0114：`.cube` 解析/装载链

- 种子 `0x1E8F978`（`LUT_3D_SIZE`）只在名称表 `0x807538` 出现；该表 `0x807430..0x807560` 由解析器 `0x806BD0` 逐项读取（`0x806D08`→0x438、…、`0x806F38`→0x448、`0x807400`→0x530 等；`0x807538/40/48/50/58/60` 存 `LUT_3D_SIZE`/`DOMAIN_MIN`/`DOMAIN_MAX` 串）。
- 调用链：`.cube` 扩展名检查（file `0x41B900` 比较 `0x1CADE10` 起的 `.cube/.CUB/.cub/.CUBE`）→ `bl 0x804900`（VA `0x1_1D23A900`，小包装器）→ `bl 0x808170`（VA `0x1_1D23E170`，`.cube` 解析/装载器，内调 `0x806BD0` 并生成 33³ 采样）；另一调用者 file `0x421684`。
- 3D LUT 硬件基址候选 `0x16B00000` 有 14 个指针槽（file `0x10AD628..0x10AF6A8`），26 处 R2Y TDL setter 引用。
- **仍未证**：`lut_data`（logical `0x9500000`）/`lut2_data`（logical `0x9720000`）两 NAND 槽到 `0x41B900/0x808170` 或 `0x16B00000` 的运行期绑定（logical 值在 app 仅 1 处 u32 命中 `0x1FD8AFC`，非代码访问；组件 41/42 全零）。

### 1.7 B2-0102：负结果与已扫范围

- 表：file `0x11499C8`，`0x28 B/条`，三条 5×u64：`LUTL{0x1CA8368,1,0x16484A80,0x16484A94,0x16C8D000}`、`LUTE{0x1CA8370,0,0x16488A80,0x16488A94,0x16C8E000}`、`LUTT{0x1CA8378,0,0x16480A80,0x16480A94,0x16C8C000}`；表后 `0x1149A40` 起为 `i_range/o_range/YCtoRGB/...` 描述符。
- **全量 xref 0 命中**：app 无 ADRP 到页 `0x11DB7F000`；无 qword 指向 `0x11DB7F000..0x11DB80000` 或表基址/记录指针；9,040,000 指令字 ADRP/ADD/LDR 0 命中；`0x16484A80` 仅在表内；`0x16C8C000/D000/E000` 各仅表内 1 处；53 个非空 V27 组件、RTOS、rootfs0/1(707 文件) 的 u32/u64 扫描均未新增消费者。
- 结论：表可能是 DRAM/上下文驱动的描述符或未走静态引用；保留未决，缺表基址运行时加载路径或 DISP `ch+0xA80` 唯读快照。

## 2. 方法（脚本可复跑）

- 工具：`xref_scan.py`（capstone 5.0.7 + 原始掩码扫描）。对 app/rtos/eep 做：
  1. 全量 ADRP 扫描（页+寄存器），对目标页内 ADRP 跟踪后续 ≤10 条指令：`ADD/SUB` 立即数（含 LSL）、`LDR/STR` 立即数偏移、`LDP/STP` 双偏移、`LDR` 字面量（literal pool 值命中）、`MOV` 传递；另查直接 `BL/B/Bcond/CBZ/TBZ` 调用者。
  2. 8B 对齐 qword 指针扫描（VA/记录指针/MMIO 常量）、4B 对齐 u32 扫描。
  3. 对 0x16300000 的 129 个指针槽逐一跟随后续指令的 store，特别检查索引寻址 `[base, index]`（本轮发现 CNTL 写者的关键）；对 0x16B00000 指针槽、0x81F650/58/60 槽、0x11499C8 区域、0x807430 名称表分别做同法。
  4. 跨组件：V27 全部 53 个非空组件 + RTOS + rootfs0/1(707 文件) 的 8B/4B 字节模式扫描。
- 已扫范围：app 36,160,000 B（9,040,000 指令字）；rtos 1,726,976 B；eep_fix 128 KiB；rootfs0/1 707 文件 61,759,178 B；V27 53 非空组件。
- 边界：本轮未运行模拟器/相机；未做动态 trace/live 读回；纯静态无法判定运行期选择的 bank/曲线/位语义/DRAM 加载路径。

## 3. 交付物

- `rid.csv`：五列（`rid,test,result,detail,source`），覆盖 7 个 RID。
- `targets.csv`：39 个定位点（rid,module,offset,topic）。
- `xref_scan.py`：通用 ADRP/ADD/LDR/字面量/指针/调用者/索引 store 扫描器（可复跑）。
- `selfcheck.py`：校验 7 RID 覆盖、五列格式、关键地址字节/指令与结论一致。
- `README.md`：本文件。

## 4. 自检

运行 `python3 -B analysis/443-S5M2X_V27_交付包/37_参数复核20261215/52_消费链xref/selfcheck.py`，检查：① `rid.csv` 恰 7 行且 RID 集合完整、五列；② `targets.csv` 列与 7 RID 覆盖；③ 关键字节/指令断言（`0x1E8F978` 串、`0x807538` 指针、`0x81EE80` B 槽 LDR、`0x81EA6C` C 槽、`0x81EEC0` A 槽、`0x109D2A0` 清零 store、`0x10B139C/0x10B143C` RMW、`0x11499C8` 三记录、`0xE89268/70` dump 项）；④ 输出 PASS。
