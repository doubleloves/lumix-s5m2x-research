# round11 · H3 取景左半：04da:2380 console 免探针直读裁决（H3-a/b/c/d）＋最小改法＋上机 5 分钟清单

> 2026-12-18｜子代理 `h3-console-directread`｜**全程只读离线**：未连相机、未跑 stage/apply、未写 DRAM/NAND；只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）、`work/round11/{evf_h3_fix_offline,evf_h3_decompile,evf_ce_imgpipe,evf_upstream_3042,geom3_probe_plan,chain_master_20261216}.md`、`work/s9port/probe/v95geom3/*`、`work/dbgacm/console/*`、`work/dbgacm/pdwatch/*`。**只写本文件**；临时脚本只在 `/tmp`。
> 地址口径：**file** = app 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`（项目记法 `0x4_…`）。**给 pdstream 的命令一律用连写 PA**：`0x4_17875938` → `0x417875938`（不能带下划线，`hex()` 遇 `_` 停止解析）。
> 证据等级：**◆证实**（逐指令/字节/静态指针/既有真机直读）｜**◇推断**（静态+多源，未 live 单点）｜**○待证**（离线不能唯一确定；给读点/判据）。
> **本文没有执行任何相机读写；§4/§5/§6 都是「下次上机可执行」的方案。**

---

## 0. 一页纸结论（先看这）

1. **◆ 可以免探针直读，且读数都在常驻 DRAM 里**：SEN/RSZ 共用同一张 **pipe 表** `base VA 0x1_17875938` / PA `0x4_17875938`，`stride 0x2D0`，8 条 = `0x1680` = **5760 B**（`0x4_17875938..0x4_17876FB8`）。它不是栈，是 **全局数组**：表基址指针静态存在 file `0xA870D0`（SEN 用 `[x19,#0xd0]`，PA `0x4_1D4BD0D0`）与 `0xA75F90`（RSZ 用 `[x23,#0xf90]`，PA `0x4_1D4ABF90`），两处 qword 都是 `0x1_17875938`；usecase 表基 `[0xA75FB0]=0x1_172E5FE0`（PA `0x4_172E5FE0`，32×0x2E0）。每条 entry 的 `+0x28` 是堆上 ctx 指针（`ctx=[entry+0x28]`），也是常驻对象。
2. **◆ 读法**：`pdstream <PA连写> <n_words> <count> <interval_ms>`（n≤512 u32=2048 B/次，count=1/interval=0 一行）。**pipe 表 3 次**（`0x417875938` / `0x417876138` / `0x417876938`，各 512 words）；**ctx 1 次 376 words**（0x5E0 B，含 `0x00..0x5D7` 全字段）；**usecase 表可选 12 次**（0x5C00 B）。全程 <30 s（未扣串口字节，~15–25 KB 文本）。
3. **◆ `sen_pipe_idx` / `rsz_pipe_idx` 没有单一全局变量可直接读**：它们只是 `ce_imgpipe_sen_set_config 0xA84660` 的参数 `w1`（`0xA84690 sxtw x21,w1`）与 `ce_imgpipe_rsz_set_config 0xA73F90` 的参数 `w0`（`0xA73FD8 sxtw x24,w22`）；由 `0xA7DDC0`/`0xA90F90` 两个 dispatcher 的调用者（`0x9C5B04`/`0x9C5CC4`/`0x9C5F80`/`0x9C6110`）按用例链传入。**免探针重建办法**：读 **usecase 表**（`state ∉ {0,7}` 的 u32）拿 `+0x04..0x13` 的 **8×s16 pipe 索引** → 对 8 条 entry 全读 → `entry+0x50=usecase_num` 反查 `0x4_172E5FE0+uc*0x2E0`，候选 idx 必须在该 usecase 的 8 索引里（即 geom3 的 `uc_pipe_match`）。**认 SEN 行**看它的 ctx 的 LDIV 指纹（`ctx+0x3F8` 块 IHW∈{≈3050,≈6088–6092,≈2032} 且 OVW∈{≈1370,2052,1744,2418,1376}）；**认 RSZ 行**看 `global_out` / `siw h_pix[0]` 是否 960 级。**没有 `sen_pipe_idx` 全局标量；用 usecase+扫描+指纹三路互证**（多条 plausible 时按 usecase state / eSM / 模式切换差分）。
4. **◆ 要读的字段（每条 entry，8 条都读，别只猜一条）**：`+0x38 W`、`+0x3C H`、`+0x138 strip_num`、`+0x94 global_out`、`+0xA8 strip_info_r.h_pix[0]`、`+0xE8 strip_info_w.h_pix[0]`（**绝对地址表见 §1.3**）；外加 `+0x28 ctx` → ctx `+0x00 in_frame(W/H/stride)`、`+0x20 fmt`、`+0x24 cnt`、`+0x2CC lrsb`、`+0x3F8..0x5D7` LDIV shadow、`+0x430 hmix`（**见 §1.4**）。
5. **◆ 新发现（重要）：`ctx+0x430` 不是独立字段**——它正是 **LDIV shadow ch0 的 `+0x38`**（= `PMD[0..1]` 的 32-bit 字；u200 映射：`+0x38..0x57 → PMD[0..7]`）。即「h-mix 门」与 LDIV PMD 共用同一字段：零化 `ctx+0x430` 等于把 `PMD[0]/PMD[1]` 一并清零；h-mix 的「源」大概率就是构造 LDIV shadow 的同一处（◇，源写者仍未定位）。
6. **◆/◇ 新（H3-a 上游钉死到 4 个槽）**：`strip_num` 在 `0xA90F90` op0x15 内合成：**SEN entry `+0x5E/+0x60/+0x62/+0x64` 四个 s16 上游索引**（`0xA91454–0xA91490`，起始 `w19=2` 到 6 共 4 槽）→ 每槽 `j>=0` 且 `entry[j]+0x0C != 1` 时取 `ctx_j=[entry_j+0x28]`，把 **`u8[ctx_j+0x24]`** 累加（`0xA91AD0–0xA91AD8`）→ `strb w22,[entry+0x138]`（`0xA91BD8`）。**"改上游 ctx+0x24" = 改这 4 个槽所指 entry 的 ctx 的那个字节**（读到先核对 Σ=strip_num）。不是 `+0x52` 单槽。
7. **◆ 判读树（顺序：hmix → strip → W → IHW；见 §3）**：`HMIX≠0 → H3-c`；`N>1 → H3-a`（若同时 W≈3042 → a+b 复合，先 a 复读）；`N==1 ∧ W≈3042 → H3-b`；`N==1 ∧ W≈6084 ∧ SIR0≈W ∧ IHW≈3050 → H3-d`；`SIR0/W 全宽但 SIW0/GO≈480/3042 → H3′-out`（不是 a/b/c/d）；全部合理 → 四候选全否 → §5（探针/其它读点）。
8. **◆ 2380 最小改法候选（一次只一条，先读旧值、写后回读；全部 DRAM only）**：
   - **H3-a**：最省 **4B 原地 patch `0xA91AD8`**（PA `0x4_1D4C7AD8`）`and w22,w7,#0xff`（`f61c0012`）→ `mov w22,#1`（`36008052`）；`pdwrite <pa> 36008052 sync ic`；或改上游 `ctx+0x24` 字节。**不能**只预写 `entry+0x138`（每次 set_config 当场重算覆盖）。
   - **H3-c**：先数据写 `ctx+0x430`=0（4 B `00000000`）；若被块拷贝覆回 → 4B patch `0xA91418`（PA `0x4_1D4C7418`）`ldr w1,[x3,#0x430]`→`mov w1,#0`（`01008052`）或 `0xA91424 lsr→nop`（`1f2003d5`）——**只作诊断**（另有 `0xA8ABA8` 等 hmix×2 分支仍读该字段）。
   - **H3-d**：写 `ctx+0x406` u16 → 6088(0x17C8, `c817`) 或 6092(0x17CC, `cc17`)；fallback 4B patch `0xA84FBC`（PA `0x4_1D4BAFBC`）`ldrh w0,[x22,#0x406]`→`mov w0,#6088`（`00f98252`）。
   - **H3-b**：数据写 `entry+0x38`=6084 / `entry+0x3C`=1370（8 B `c41700005a050000`，PA=该 entry+0x38）；若被写者覆盖 → §4.2 的 **20 B cave hook @`0xA91400`**（`b 0x4_1CA38900`，cave 内 `ldp x4,x5,[x0,#0x30]; mov x5,#0x17c4; movk x5,#0x55a,lsl#32; ldr x3,[x0,#0x28]; b 0xA91408`）。
   代码 patch 必须 `sync ic`（pdwrite 的 `ic` = ioctl 0x7002 → `ic ialluis`）且**触发一次 set_config**（切 30p↔60p / 录 1–2 s 停 / 或电源周期）才生效；回滚=写回原字节或拔电池。
9. **◆ 时机**：读必须在 **同 boot、60p FULL 16:9 预览态**：`eSM=46` @ PA `0x4_172BDBC4`（=0x2E）、`T0[46]=10` @ `0x4_1EAD48C8`（=0x0A）。**录制段 eSM42 走 SDM18 h2v2（A1 还把它牵到 movieCtx），不是 H3 预览态**；**服务模式/回放 idle 是 SDM5 h3v3**（u200）——拿 idle 值判 H3 会错。entry 表/ctx 常驻，预览中读即可；但 set_config 只在建流/配置时跑，**改完必须触发一次配置**再读回。
10. **◇ 若直读全合理（W≈6084、N=1、SIR0≈6084、IHW≈6088–6092、OVW shadow≈1370、HMIX=0、SIW0/GO≈960）**：H3-a/b/c/d 都不成立。还差：① 抓错时机/usecase（核对 eSM、usecase state，隔 1 s 再读）；② H3′-out（读 RSZ 行的 SIW0/GO）；③ 数据半幅/Y 右半（直读够不到 D/slot/Y-C）；④ 瞬时态（set_config 时错、之后被覆盖）。→ **v95geom3 可以 2380 stage**（§5：拆 `payload_new_a/b.bin` + 清洞 512 B，全用 pdwrite，不需要 EL3 桩）；但需先拔电池冷启 — 重装六项 — 触发，是第二轮 20–30 min 的活，不是 5 分钟。
11. **○ 边界**：全篇是离线静态指令级推导 + 既有读数；**本表/ctx 的 60p 预览 live 值从未被任何探针/直读采过**（v95geom3 建而未上机）。数值判据（6084/3042/1370/2052/1744/6088–6092）沿用 u200/u248。
12. **不投**：四个字段一起改；strip_num 仍 >1 时先改 img_in；只改 shadow 的 OVW/OHW0 当修法（实际 HAL 值由 img_in/H 覆盖）；直接写 LDIV MMIO `0x16003000+…`；显示表/VdOut/descB/TG/PUB/GW/`0x1_0FABD318`；NAND/EEPROM/固件包（红线）。**本轮未执行任何写入。**

---

## 1. 免探针直读：地址 / 长度 / 解析

### 1.1 指针/锚点（◆：app 镜像静态值 + 指令）

| 对象 | file | VA | PA（命令用） | 值/用途 |
|---|---:|---|---|---|
| SEN pipe 表指针全局（`[x19,#0xd0]`） | `0xA870D0` | `0x1_1D4BD0D0` | `0x41D4BD0D0` | qword=`0x1_17875938`（静态已初始化 `38 59 87 17 01 00 00 00`） |
| RSZ pipe 表指针全局（`[x23,#0xf90]`） | `0xA75F90` | `0x1_1D4ABF90` | `0x41D4ABF90` | qword=`0x1_17875938` |
| usecase 表基（`[x7,#0xfb0]`） | `0xA75FB0` | `0x1_1D4ABFB0` | `0x41D4ABFB0` | qword=`0x1_172E5FE0` |
| usecase 表基（callback） | `0x9CA990` | `0x1_1D400990` | `0x41D400990` | qword=`0x1_172E5FE0` |
| **pipe 表** | — | `0x1_17875938` | `0x417875938` | **8×0x2D0=0x1680=5760 B**，end `0x4_17876FB8` |
| **usecase 表** | — | `0x1_172E5FE0` | `0x4172E5FE0` | **32×0x2E0=0x5C00=23552 B** |
| eSM（cam+0x17E4） | — | `0x1_172BDBC4` | `0x4172BDBC4` | u32：**0x2E(46)=60p 预览**；0x2A(42)=录制 |
| T0[46] | — | `0x1_1EAD48C8` | `0x41EAD48C8` | u32：**0x0A(10)=SDM10 h1v3**；7=SDM7 诊断态 |

> 指针全局可读来确认 PA 映射（★ 建议前 3 条各 1 次，只 24 B）；不读也行，静态值已确定。
> 指令依据：SEN `0xA8468c adrp x19,#0xa87000; 0xA84694 ldr x0,[x19,#0xd0]; 0xA8469c madd x23,x21,#0x2d0,x0; 0xA846a0 ldr x22,[x23,#0x28]`；RSZ `0xA73fdc ldr x21,[x23,#0xf90]; 0xA73fe4 mul; 0xA73fe8 add x19,x21,x0; 0xA74020 ldr x28,[x19,#0x28]`；usecase `0xA73ffc ldr x4,[x7,#0xfb0]`、`0xA74000 ldrh w0,[x19,#0x50]`、`0xA74008 madd x0,x0,#0x2e0,x4`。
> **"8 条"的范围**：任务/geom3 的约定是 0..7。usecase 的 `+0x04` 起其实是 264×s16（`CE_ImgPipe_RegisterCallback 0x9CA6B0` 会扫 `+0x04..+0x213`）；若 8 条里无 plausible 或 usecase 索引 >7，**续读 8..15 条**（`0x4_17876FB8..0x4_17878638`，再 6 次 pdstream），别断言"表只有 8 条"。

### 1.2 读法 / 工具（◆：console/pdwatch 源码 + 既有上机用法）

- 相机 root shell 工具（`/tmp/pdstream`，每次 reboot `/tmp` 清空后要重 push）：
  `pdstream <base_pa> <n_words> <count> <interval_ms> [sync]`，n≤512（=2048 B/次）；count=1/interval=0 → `# …` 1 行 header + 1 行 `<t_ns_hex> <w0 0x…> …`；**w 是 u32**。
  ⚠ `devmem3 … w` 是 **u64**（别混）。⚠ 命令里 PA 用连写 `0x417875938`。
- 上机命令（host，读为只读；若工具已推过）：
  ```
  cd <workdir>
  PY=.venv-mac/bin/python
  $PY work/dbgacm/console/console.py status
  $PY work/dbgacm/console/console.py run "/tmp/pdstream 0x417875938 512 1 0" --timeout 40
  $PY work/dbgacm/console/console.py run "/tmp/pdstream 0x417876138 512 1 0" --timeout 40
  $PY work/dbgacm/console/console.py run "/tmp/pdstream 0x417876938 512 1 0" --timeout 40
  ```
  缺工具：`$PY work/dbgacm/console/console.py push work/dbgacm/pdwatch/pdstream /tmp/pdstream --allow-write`（新 boot 还要 `bash work/dbgacm/console/deploy_conloop_v3.sh`）。
- host 端最省事：直接用 **附录 A 的只读快照脚本**（用 `console_stage.read_bytes` 按 2048 B 分块；一次跑完 eSM/T0、表、ctx，打印成一张表；只写 host 端 `/tmp`）。
- `pdstream` 的一行 `u32` 是 little-endian；`u16` 取低/高半字；`s16` 高位符号扩展（链接字段可能 -1）。`t_ns` 是 `cntvct_el0` 单调时间。

### 1.3 pipe entry：字段偏移 + **8 条 key 字段绝对地址**

字段（entry 内偏移；`◆` 来自 u200 dump/指令；对 SEN 与 RSZ 同一布局，因为两者都 `base+idx*0x2D0`）：

| 偏移 | 字段 | 宽 | 备注 |
|---|---:|---|---|
| `+0x00` | type（容器 type） | u32 | 小枚举；read 时先看 `+0x50/+0x7C` |
| `+0x04` | CID | s16 | 回调按 CID 匹配 |
| `+0x08` | unit | u32 | RSZ set_config 用它做 per-unit 下标、uc+0x230/0x236 的 unit |
| `+0x0C` | bypass | u8 | `==1` 时 strip_num 累加跳过该上游槽（`0xA91470–80`） |
| `+0x24` | flags | u32 | |
| `+0x28` | **ctx 指针** | u64 | 高32∈{1,4}；VA(0x1_…) → PA = +0x3_00000000；已是 0x4_… 则直接用 |
| `+0x30..+0x3F` | **img_in** 4×u32 | | `x,y,W,H`；**W=+0x38、H=+0x3C** |
| `+0x50` | usecase_num | u16 | → usecase 表 `0x4_172E5FE0 + uc*0x2E0` |
| `+0x52` | 上游 pipe 索引 | s16 | |
| `+0x5A` | 参考上游 | s16 | |
| `+0x5E,+0x60,+0x62,+0x64` | **上游/输出槽 4×s16** | 4×s16 | strip_num 合成循环用这 4 个（`0xA91454–90`）；也用于 LDIV 输出链接 |
| `+0x66` | 下游 pipe 索引 | s16 | |
| `+0x7C` | state | u32 | |
| `+0x84..+0x93` | global_in 4×u32 | | |
| `+0x94..+0xA3` | **global_out 4×u32** | | SEN op0x15 写 `(0,0,W,H)`；hmix≠0 时 W>>1 |
| `+0xA8` | **strip_info_r.h_pix[0]** | u16 | 其余：v_pix=+0xAA、h_ofst=+0xAC、v_ofst=+0xAE；h_pix[1]=+0xB8… |
| `+0xE8` | **strip_info_w.h_pix[0]** | u16 | v_pix=+0xEA |
| `+0x124` | total_unit_num | u8 | |
| `+0x128` | in_format | u32 | SEN op0x15 在 `0xA91450` 写 **0x4001**（h1v3） |
| `+0x12C` | out_format | u32 | |
| `+0x138` | **strip_num** | u8 | `0xA91BD8` 当场写 |
| `+0x139` | target_strip_num | u8 | |
| `+0x13C` | overlap | u32 | |

**关键字段地址表（key，PA 记法 `0x4_…`；给 pdstream 时去掉下划线）**：

| i | entry | +0x28 ctx | +0x00 type | +0x04 CID | +0x50 uc | +0x52 up | +0x66 down | +0x7C state | +0x128 fmt |
|---:|---|---|---|---|---|---|---|---|---|
| 0 | 0x4_17875938 | 0x4_17875960 | 0x4_17875938 | 0x4_1787593C | 0x4_17875988 | 0x4_1787598A | 0x4_1787599E | 0x4_178759B4 | 0x4_17875A60 |
| 1 | 0x4_17875C08 | 0x4_17875C30 | 0x4_17875C08 | 0x4_17875C0C | 0x4_17875C58 | 0x4_17875C5A | 0x4_17875C6E | 0x4_17875C84 | 0x4_17875D30 |
| 2 | 0x4_17875ED8 | 0x4_17875F00 | 0x4_17875ED8 | 0x4_17875EDC | 0x4_17875F28 | 0x4_17875F2A | 0x4_17875F3E | 0x4_17875F54 | 0x4_17876000 |
| 3 | 0x4_178761A8 | 0x4_178761D0 | 0x4_178761A8 | 0x4_178761AC | 0x4_178761F8 | 0x4_178761FA | 0x4_1787620E | 0x4_17876224 | 0x4_178762D0 |
| 4 | 0x4_17876478 | 0x4_178764A0 | 0x4_17876478 | 0x4_1787647C | 0x4_178764C8 | 0x4_178764CA | 0x4_178764DE | 0x4_178764F4 | 0x4_178765A0 |
| 5 | 0x4_17876748 | 0x4_17876770 | 0x4_17876748 | 0x4_1787674C | 0x4_17876798 | 0x4_1787679A | 0x4_178767AE | 0x4_178767C4 | 0x4_17876870 |
| 6 | 0x4_17876A18 | 0x4_17876A40 | 0x4_17876A18 | 0x4_17876A1C | 0x4_17876A68 | 0x4_17876A6A | 0x4_17876A7E | 0x4_17876A94 | 0x4_17876B40 |
| 7 | 0x4_17876CE8 | 0x4_17876D10 | 0x4_17876CE8 | 0x4_17876CEC | 0x4_17876D38 | 0x4_17876D3A | 0x4_17876D4E | 0x4_17876D64 | 0x4_17876E10 |

| i | **+0x38 W** | **+0x3C H** | **+0x138 strip(+139 tgt)** | **+0x94 global_out** | **+0xA8 sir.h_pix0** | **+0xE8 siw.h_pix0** |
|---:|---|---|---|---|---|---|
| 0 | 0x4_17875970 | 0x4_17875974 | 0x4_17875A70 | 0x4_178759CC | 0x4_178759E0 | 0x4_17875A20 |
| 1 | 0x4_17875C40 | 0x4_17875C44 | 0x4_17875D40 | 0x4_17875C9C | 0x4_17875CB0 | 0x4_17875CF0 |
| 2 | 0x4_17875F10 | 0x4_17875F14 | 0x4_17876010 | 0x4_17875F6C | 0x4_17875F80 | 0x4_17875FC0 |
| 3 | 0x4_178761E0 | 0x4_178761E4 | 0x4_178762E0 | 0x4_1787623C | 0x4_17876250 | 0x4_17876290 |
| 4 | 0x4_178764B0 | 0x4_178764B4 | 0x4_178765B0 | 0x4_1787650C | 0x4_17876520 | 0x4_17876560 |
| 5 | 0x4_17876780 | 0x4_17876784 | 0x4_17876880 | 0x4_178767DC | 0x4_178767F0 | 0x4_17876830 |
| 6 | 0x4_17876A50 | 0x4_17876A54 | 0x4_17876B50 | 0x4_17876AAC | 0x4_17876AC0 | 0x4_17876B00 |
| 7 | 0x4_17876D20 | 0x4_17876D24 | 0x4_17876E20 | 0x4_17876D7C | 0x4_17876D90 | 0x4_17876DD0 |

> 读表分块：`0x417875938`（覆盖 +0x0000..+0x07FF）、`0x417876138`（+0x0800..+0x0FFF）、`0x417876938`（+0x1000..+0x17FF，表尾 +0x1680）。**三块合起来 0x1800 B，前 0x1680 为表**。`0xFFFFFFFF` / 负数 / 0 的字段常见（未用）。

### 1.4 SEN ctx（`ctx=[entry+0x28]`）：一次读 `ctx+0x000..0x5DF` = **376 words**

| 字段 | ctx 偏移 | 宽 | h1v3 应然（u200/u248） | 判读 |
|---|---:|---:|---|---|
| in_frame W / H / stride | `+0x00 / +0x02 / +0x04` | u16×3 | ≈6084 / 1370 / ≥6084 | H3 时常 3042/…（旁证） |
| format | `+0x20` | u32 | 0x4001 | |
| count | `+0x24` | u32（合成只读 `u8`） | 1（待 live） | 不是上游 Σ；上游槽的 ctx 里另有自己的 `+0x24` |
| LRSB 门 | `+0x2CC` | u32 | **1 = off** | ≠1 另记 |
| **LDIV shadow ch0** | `+0x3F8..+0x46F` | 0x78 | | 4×0x78 = ch0..3（ch1=+0x470，ch2=+0x4E8，ch3=+0x560） |
| ├ IV | `+0x404` | u16 | | |
| ├ **IHW** | **`+0x406`** | u16 | **6088–6092**；H3-d 时 ≈3050 | **唯一直接取自 shadow 的宽场**（`0xA84FBC`） |
| ├ **OVW** | **`+0x408`** | u16 | **1370**；h2 2052/1744；h1v1 2418；h3v3 1376 | **shadow 值 ≠ 实际 HAL**（实际=`img_in.H`） |
| ├ OH[0..4] | `+0x40A / 40C / 40E / 410 / 412` | u16×5 | — | `OH[1]` 在 strip≤1 时 ← shadow OH[4]（`0xA8599C`） |
| ├ **OHW[0]** | **`+0x41A`** | u16 | 应≈6084 | shadow；实际值见 §3.1（N≤1 时=W） |
| ├ OHW[1..3] | `+0x41C / 41E / 420` | u16×3 | shadow；N≤1 时实际=4/2/2 | |
| ├ PMD[0..7] | `+0x430..+0x44F` | u16×8 | | **PMD[0..1] 这 32b 字就是 `ctx+0x430`** |
| ├ LRMD[0..7] | `+0x450..+0x46F` | u16×8 | | |
| └ ch1..3 IHW | `+0x47E / +0x4F6 / +0x56E` | u16 | | 可选 |
| **HMIX** | **`+0x430`** | u32 | **0** | **= PMD[0..1]**（见 §0-5）；≠0 → H3-c；期望 `GO.W = W>>1` |

读法：`pdstream <ctx_pa连写> 376 1 0`（一次 0x5E0 B）。ctx 指针归一化：`hi=ptr>>32`；`hi==1` → `pa=ptr+0x3_00000000`；`hi==4` → `pa=ptr`；其它 → 跳过该条形（守卫）。
**可选**：`ctx+0x688` 是 MEM 的 conf_p（rsz_in/out），`ctx+0xD84` 是 MEM 的 5×16B global_out 来源表 —— 属 H3′-out 排查，非本次必需。

### 1.5 usecase 表（可选、但"idx 哪来"要靠它）

- base PA `0x4_172E5FE0`，stride `0x2E0`，u=0..31；`+0x00 state`（**0/7 视为未启**，其它值=active（u200/read 脚本口径））；`+0x04..+0x13` = **8×s16 pipe 索引**（-1 空）。
- 读法：12× `pdstream 0x4172E5FE0 + k*0x800 512 1 0`（0x6000 B，含整表 0x5C00）；或先用 32 次 `pdstream … 1 1 0` 只取 state，再只读 active 的 24 B。附录 A 的脚本默认只读表+ctx；要 idx 时按附 A 末尾那两行追加 usecase 扫描。
- 用途：`entry+0x50 = uc` → `usecase = 0x4_172E5FE0 + uc*0x2E0`；`entry` 的 i 应 ∈ 该 usecase 的 8 个索引。`uc` 的 state∉{0,7} 才像 active。
- 旁证（◇）：`usecase+0x230+unit`（目标计数）/`+0x236+unit`（RSZ set_config 每跑一次 +1，`0xA74018–24`）可看谁在被跑；`usecase` 的 `+0x04..+0x213` 全段是 264×s16（`0x9CA6B0` 的 RegisterCallback 扫描），不只是 8 个——8 个是 probe 读的表面，**索引 >7 时续扫**。
- 若多个 active/多个 plausible：先看哪个 usecase 的 state 不是 0/7；仍多 → **切换 30p→60p 再读一遍做差分**（掉的那个是 60p 预览链）；或比对 eSM=46 时的几何。

### 1.6 常驻性 / 时机（◆ 静态 + ◇ 经验）

1. **表是全局数组**：指针 `0x1_17875938` 字面量在 app 里被 363 处引用（u192）；`ce_imgpipe_sen_set_config` 从全局 `[x19,#0xd0]` 取表、`madd idx*0x2D0`；**不是栈**。
2. **ctx 是堆对象**：`entry+0x28` 长期对象（u200 的 `ctx+0x5e4` 上限、`ctx+0xD84` 等都在同一对象内）。探针读到的 `sen_ctx_ptr` 与这里读到的应一致。
3. **只在 60p 预览活跃时读**：`eSM=46`（0x4172BDBC4）、`T0[46]=10`（0x41EAD48C8）。录 10 s 时 eSM42→SDM18 h2v2（且当前栈有 A1 → movieCtx）→ 几何会变；**别把录制态读数当 H3**。服务模式 idle 读 `ctx+0x3F8` 是 SDM5 h3v3（u200），同样不算。
4. **稳定性**：同 boot 读两次（隔 ~0.5–1 s）比对 `W/H/strip/IHW`；若不同说明切窗/切态，记录两次时间戳（pdstream 行首 ns）并重取。
5. **重建触发**：set_config/op0x15 只在建流或配置时跑（v95geom3 §5.3：arm 前没装 → `ENTRY_NOT_REACHED`）。**改完字段/patch 后必须触发一次**（切 30p↔60p、录 1–2 s 后回预览、或电源周期）再读；否则读到旧值会误判"改无效"。
6. **读不改变状态**：pdstream 只 `/dev/exmem` mmap 只读，不写；对相机是安全的。

---

## 2. `sen_pipe_idx` / `rsz_pipe_idx` 从哪来、active entry 怎么认

### 2.1 静态事实（◆）

- **没有单一大全的「当前 sen_pipe_idx / rsz_pipe_idx」全局变量**。二者只是 set_config 的入参：
  - SEN：`0xA84690 sxtw x21,w1` → `0xA84694 ldr x0,[x19,#0xd0]` → `0xA8469c madd x23,x21,#0x2d0,x0` → `0xA846a0 ldr x22,[x23,#0x28]`。
  - RSZ：`0xA73fd8 sxtw x24,w22` → `0xA73fdc ldr x21,[x23,#0xf90]` → `0xA73fe4 mul x0,x24,#0x2d0` → `0xA73fe8 add x19,x21,x0`。
- 调用链：`0xA84660` 唯一 caller `0xA91c88`（在 `0xA90F90` SEN dispatcher 的 op0x15 内）；`0xA73F90` 唯一 caller `0xA7e90c`（在 `0xA7DDC0` RSZ dispatcher 内）。dispatcher 由 `0x9C5B04 / 0x9C5CC4 / 0x9C5F80 / 0x9C6110` 的用例循环按 `entry+0x00 type` 分派，`w1/w0` 是从用例链数组里 `ldrsh` 出来的 **s16 pipe 索引**。
- 两个全局只有：表指针（`0x4_1D4BD0D0`/`0x4_1D4ABF90`）与 usecase 表基（`0x4_1D4ABFB0`）。**没有 "current idx" 全局**。

### 2.2 免探针定 active entry：三路互证

1. **usecase 引导（首选）**：读 usecase 表 → `state∉{0,7}` 项 → 8 个 s16 索引 → 这些就是候选 idx 集合。对每 i 读 entry，检查 `entry+0x50=uc` 反查的 usecase 是否 active 且 i 在其 8 索引里（=`uc_pipe_match`）。
2. **SEN / RSZ 行指纹**：
   - **SEN 行** = ctx 的 `+0x3F8` shadow 块有**可读 LDIV 指纹**（IHW 在 {2032,3050,6088–6092} 一带；OVW 在 {1376,2052,1370,1744,2418} 一带；OHW0 在 {2028,3004,6084} 一带），且 `ctx+0x2CC=1`。`entry+0x128==0x4001`、`+0x84..0x93 == img_in`（op0x15 的 `stp x4,x5,[entry+0x84]`）是旁证。
   - **RSZ 行** = 读 `global_out`/`strip_info_w.h_pix[0]`/`strip_info_r.h_pix[0]`；它输出端应是 960 级（`go≈960`）或异常半幅（`480/3042`）。`strip_info_r.h_pix[0]` 由上游带（`0xA7311C–48`），`global_out` 来自下游 MEM ctx+0xD84。
   - **不要**用「`entry+0x00` type 的数值」硬认 stage（type→SEN/RSZ 的映射未解全；只保证小枚举|0x11+）；也不要用 CID 猜。
3. **多候选时**：先 state active；再 eSM=46 时哪个几何像 h1v3；仍不能分 → 切换 30p→60p 复读一遍看哪行变；或直接用附录 A 把 8 行的全部字段打出来人工看（一般 1–2 行 plausible）。
4. **若一条 plausible 都没有**：先核 eSM/T0/是否 idle/是否看错 PA 域（读回全 0 说明映射/越界）；再续扫 8..15 条；仍无 → 不是"H3-a/b/c/d 字段值"能解释，转 §5。

**注意**：不要拿 `sen_ctx_cnt`（SEN 自己的 `ctx+0x24`）当上游计数——那是 probe 的 `sen_ctx_cnt` 字段；上游计数是 4 个 `entry+0x5E..0x64` 槽各自 ctx 的 `+0x24`（§0-6）。

---

## 3. 判读树：读到什么 → 哪个 H3 候选 → 下一步

### 3.1 先把「实际 HAL 值」和 shadow 分开（◆；u248 §3.4）

`ce_imgpipe_sen_set_config 0xA84660` 把 `ctx+0x3F8` 的 4×0x78 拷到栈后，**在栈上覆盖再交 HAL**：

| 进 HAL 的字段 | 实际值来源 | 备注 |
|---|---|---|
| IHW | `ctx+0x406`（shadow 直通） | **唯一信 shadow 的宽场** → H3-d 只改它 |
| OVW | `entry+0x3C` = **H**（`0xA84FD0/4`） | shadow 的 `+0x408` 旧值不算数 |
| OHW[0] | N≤1 → **W**（`0xA85994/8`）；N>1 → `SIR.h_pix[0]`（`0xA84F3C`） | shadow 的 `+0x41A` 旧值不算数 |
| OHW[1..3] | N≤1 → 4/2/2；N>1 → SIR h_pix[1..3] | |
| OH[1] | N≤1 → shadow OH[4]（`0xA8599C`） | |
| strip_info_r | `calc_strip 0xA888D0` 从 W/H/N 算：N==1 时 `h_pix[0]≈W`；N>1 时切分 | 读 SIR0 与 W/N 自洽性 |
| global_out | op0x15：`(0,0,W,H)`；**hmix≠0 → W>>1**（`0xA91420–28`） | H3-c 的判据 |

**容差（u248/read 脚本 `_wclass`）**：full6064=6000–6100；half3042=3000–3070；disp960=900–1000；half480=450–510。OVW 指纹：**1370=h1v3**（232+1138）；2052=h2 SDM7；1744=SDM18；2418=h1v1（SDM11）；1376=h3v3；1352/1370 等。

**h1v3 应然（修好后）**：`W≈6084`（或 6064）、`H≈1370`、`N=1`、`target=0`、`SIR0≈6084`、`SIW0≈960`、`GO≈960×540/640`、`in_frame≈(6084,1370,≥6084)`、`fmt=0x4001`、`lrsb=1`、`hmix=0`、`IHW≈6088–6092`、`OVW_shadow≈1370`、`OHW0_shadow≈6084`（shadow 可能旧，见 §3.1）。

### 3.2 树（**按顺序**；首个命中即裁；每次只改一个变量）

先过 **G0（有效性）**：`eSM==0x2E(46)` ∧ `T0[46]==0x0A`；`eSM=0x2A(42)` → 录制态，等回预览；`T0[46]≠10` → 配置不是 h1v3，另查。读到至少一条 plausible entry，ctx 指针 hi∈{1,4}，ctx 的 IHW/OVW 属合理值族。若 G0 不过 → 重读/换时机，不判 H3。

| # | 观测（同一时刻、SEN 行） | 判 | 关键依据 | 下一步（改什么） |
|---:|---|---|---|---|
| 1 | **`HMIX`（ctx+0x430）≠0**（并且 `GO.W≈W>>1` 如 3042） | **H3-c** | `0xA91418–28` hmix→global_out.W>>1 | 先关 hmix（§4.3）；再复读（可能仍叠 a/b） |
| 2 | **`N=strip_num>1`**（W≈6084） | **H3-a** | `0xA84F28 cmp w24,#1` → N>1 走 SIR 分支：OHW0..3=SIR h_pix；N 来自 Σ上游 ctx+0x24 | **strip_num→1**（§4.1）：改上游 ctx+0x24 或 4B patch 0xA91AD8；复读 |
| 2b | N>1 且 W≈3042 | **H3-a+b 复合** | 先按 a 修 → 复读后大概仍是 b | 先 strip→1 复读；再按 H3-b 改 W/H |
| 3 | **`N==1` 且 W∈[3000,3070]** | **H3-b** | N≤1 → OHW0←W；SIR0≈W；`OVW=H` | `W→6084`、配套 `H→1370`（§4.2）→ 复读；若 IHW 仍 3050 再走 H3-d |
| 4 | N==1 ∧ W∈[6000,6100] ∧ `SIR0≈W` ∧ **IHW≈3050**（或 h2 档 IHW） | **H3-d** | IHW 是唯一直通 shadow 的宽场 | `ctx+0x406`→6088–6092（或 4B patch 0xA84FBC）→复读 |
| 5 | W、N、SIR0、IHW 都 full/6088+，但 **SIW0∈{480,3042} 或 GO.W∈{480,3042}** | **H3′-out**（非 a/b/c/d） | 输出侧半幅（RSZ/MEM），不是 SEN 配置 | 按 u248 §6：查 RSZ `rsz_out`/`strip_info_w`/MEM ctx+0xD84；转探针 |
| 6 | N=1、W≈6084、SIR0≈6084、SIW0≈960、GO≈960、IHW≈6088–6092、OVW≈1370、OHW0(实际)=W、HMIX=0、LRSB=1 | **a/b/c/d 全否** | 所有字段应然 | 转 §5：查 R 行/时序/数据半幅；v95geom3 2380 stage 或读 D/slot/Y-C |
| 7 | G0 失败 / 全 0 / 不可解 | — | | 核 eSM/T0/entry/ctx guard；重读；续扫 8..15 |

补充：
- **别把 shadow 的旧 OVW/OHW0 当证据**（§3.1）：若 W=6084、N=1、SIR0=6084 但 shadow OVW=2052/OHW0=3004，**实际 HAL 写的是 1370/6084**；只看 IHW 是否旧。
- **不要拿 3042 一刀切**：h2 三件套旧值是 `IHW 3050 / OHW0 3004 / OVW 2052`（OH0/OH4 也可能 3042）；h1v3 目标 `6088–6092 / 6084 / 1370`。用容差族判（half3042=3000–3070）。
- 若 `HMIX≠0` 但 `GO.W==W`（没见折半）：op0x15 可能没在 hmix 写入后重跑 → 先触发一次 set_config 再判。
- `LRSB`（ctx+0x2CC）应为 1=off；≠1 另记，不要与 H3 混判。

---

## 4. 用 04da:2380 改：最小改法、触发、风险（全部 DRAM only）

> 通用：`pdwrite <pa连写> <hex> sync [ic]`（`ic`=ioctl 0x7002 → `ic ialluis`）。**改前读旧值/存文件 → 写 → 回读 → 触发配置 → 再读**。一条一轮、只动一个变量。**不写 NAND/EEPROM/MMIO**；回滚=写回旧字节；拔电池=清 DRAM（也清六项与所有补丁）。
> 代码 patch 必须 `ic`；数据字段只需 `sync`。改完若不触发 set_config，读到的仍是旧值。

### 4.1 H3-a：`strip_num→1`（先做这个）

**写者/合成（◆）**：`0xA91440 w22=0`；`0xA91454–0xA91490` 循环 entry `+0x5E,+0x60,+0x62,+0x64` 四个 s16 槽（w19 从 2 到 6）；每槽 j≥0 且 `entry_j+0x0C != 1`：`ctx_j=[entry_j+0x28]`，`w0=u8[ctx_j+0x24]`，`w22=(w22+w0)&0xff`（`0xA91AD0–D8`）→ `0xA91BD8 strb w22,[entry+0x138]`；随后 `0xA91C88 bl 0xA84660` 读它。**预先写 `+0x138` 会被覆盖 → 无效。**

**方法 A（数据，改上游计数）**
1. 取 SEN entry 的 4 个槽 `entry+0x5E/+0x60/+0x62/+0x64`（s16）。对每个 j：若 j<0 跳过；若 `entry_j+0x0C==1` 跳过；`ctx_j=[entry_j+0x28]`（归一化）；`cnt_j = u8[ctx_j+0x24]`。`Σ cnt_j` 应 `== strip_num`（先对账）。
2. 让 Σ=1：选一个（非 bypass、计数>0）槽把 `ctx_j+0x24` 写 **1**，其它贡献槽写 **0**（1 字节写：`pdwrite <ctx_j+0x24的PA> 01 sync` / `00 sync`）。若只有一个槽计数=2，只写它=1。
3. 触发 set_config（切 30p→60p 或录 1–2 s 停）→ 复读 `entry+0x138`：应=1；再看 SIR0/OHW0 是否→6084，IHW 是否仍旧（若旧转 H3-d）。
   **风险**：`ctx+0x24` 是上游 stage 自己的计数，改它可能改上游行为；故仅作一次单变量试验，失败即回写。

**方法 B（4B 代码 patch，最省、单变量）**
- **`0xA91AD8`（PA `0x4_1D4C7AD8`）**：`and w22,w7,#0xff`（`f61c0012`）→ **`mov w22,#1`（`36008052`）**。
  效果：每个上游槽迭代都把 w22 置 1 → 循环结束必为 1（无论 Σ 是几）。已核：w7 在 `0xA91AD8` 后到 `0xA91B70` 才被重写、w22 之后只在 `0xA91BD8` 用；flag 在 `and` 后没有被读。→ `strip_num=1`，set_config 走 `N≤1` 分支（OHW0←W、OHW1..3=4/2/2、OH1←shadow OH4）。
- 命令：`pdwrite 0x41D4C7AD8 36008052 sync ic` → 触发 set_config → 复读；回滚：`pdwrite 0x41D4C7AD8 f61c0012 sync ic`。
- 备选（若想要可逆的 cave 开关）：hook `0xA91BD8`（PA `0x4_1D4C7BD8`，`strb w22,[x0,#0x138]`）→ `b 0x4_1CA38900`；cave：`mov w22,#1; strb w22,[x0,#0x138]; b 0xA91BDC`（12 B）。等价且更明显，代价是 cave 12 B + hook 4 B（共 16 B）。
- **风险**：强制 strip=1 会改 LDIV 输出段数/OHW/OH 计算，可能花屏/影响 PD；**只预览、别录**；异常立即回滚/拔电池。它会作用到所有 SEN set_config（不只预览）——所以读回要快、回滚要快。

### 4.2 H3-b：`img_in.W→6084`（+`H→1370`）

**写者事实**：CE 区（0x9C5000–0xAB6000）内**没有**对 `entry+0x30..0x3F` 的直接 store（u248 全段扫描 0 条）；写者在请求/容器层或整块 memcpy（○ 未定位）。所以先"试数据写"看能否存活，再考虑 hook。

**方法 A（数据，先读后写，试存活性）**
- 目标 PA：`entry+0x38`（W）与 `+0x3C`（H）。写 8 B：**`c41700005a050000`**（W=6084=0x17C4，H=1370=0x055A，LE）。命令例：`pdwrite 0x417875970 c41700005a050000 sync`（以 i=0 为例，按实际 entry PA 算）。
- 触发 set_config → 复读：`W=6084, H=1370`？→ 再看 `SIR0=6084`、`OHW0(实际)=6084`、`OVW(实际)=1370`、`IHW`（若仍 3050 → 再走 H3-d）。
- 若 1–2 s 后/触发后值被覆盖回来 → writer 每配置重写 → 用 B。

**方法 B（只读 0xA91400 的 cave hook，强制 W/H；20 B）**
- `0xA91400` 是 op0x15 的 `ldp x4,x5,[x0,#0x30]`；`0xA91404` 是 `ldr x3,[x0,#0x28]`。把 `0xA91400`（PA `0x4_1D4C7400`）的 `a9431404` 换成 **`b 0x4_1CA38900` = `40c5d517`**；
- cave（PA `0x4_1CA38900`，**必须先拔电池/确认该处旧探针已清**）写 20 B：**`041443a985f882d245abc0f2031440f9be3a2a14`**
  = `ldp x4,x5,[x0,#0x30]; mov x5,#0x17c4; movk x5,#0x55a,lsl#32; ldr x3,[x0,#0x28]; b 0xA91408`。
  （x5 低32=W=6084，高32=H=1370；x4 保持 x,y；x3 重放原 0xA91404；已用 capstone 验证跳转目标。）
- 然后 `sync ic` + 触发 set_config → 复读（W/H/SIR0/OHW0/OVW/IHW）。回滚：`pdwrite 0x41D4C7400 a9431404 sync ic`（写回原 `ldp x4,x5,[x0,#0x30]`）。
- **风险**：这是硬编码 6084/1370，只适用于 h1v3；只读 op0x15 路径；若还有其他 stage 写 img_in 可能覆盖；影响所有 usecase 的该路径。先只做预览。

**可选最小 patch（不推荐优先）**：只改消费者 `0xA85994 ldr w0,[x0,#0x38]`→`mov w0,#6084`（`80f88252`）与 `0xA84FD0 ldrh w0,[x0,#0x3c]`→`mov w0,#1370`（`40ab8052`），只改 HAL 的 OHW0/OVW，不改 SIR0；可作"如果 OHW0/OVW 是唯一问题"的诊断，但不覆盖 h_pix。

### 4.3 H3-c：关 h-mix（`ctx+0x430`）

- **先数据**：`pdwrite <ctx_pa+0x430 连写> 00000000 sync` → 触发 set_config → 复读 `hmix==0` 且 `GO.W==W`（6084）。**注意**：该字=shadow ch0 `+0x38`=PMD[0..1]；清零会同时把 PMD0/1 清 0（u200 认为本来 h1 就应关）——若被块拷回，说明 shadow 每配置重造 → 找源；否则数据可保持。
- **若被覆盖（fallback patch，诊断级）**：
  - `0xA91418`（PA `0x4_1D4C7418`）`ldr w1,[x3,#0x430]`（`613044b9`）→ **`mov w1,#0`（`01008052`）** → `cbz` 跳过折半；或
  - `0xA91424`（PA `0x4_1D4C7424`）`lsr w1,w1,#1`（`217c0153`）→ **`nop`（`1f2003d5`）**。
  ⚠ 这两个只堵 op0x15 的 `GO.W>>=1`；`0xA8ABA8` 的 `add w1,w1,w1`（x25+0x198/+0x20c）与 `0xA8ADE8/0xA8BC48` 分支仍按 hmix 走 → 可能"半修"。所以优先数据清零/找源；patch 只用来确认因果。
- **风险**：h-mix 是相位混合；关掉可能影响图像相位/PD/AF；需行为回归。只在预览。

### 4.4 H3-d：`IHW`（`ctx+0x406`）→ 6088–6092

- **数据**：`pdwrite <ctx_pa+0x406 连写> c817 sync`（6088=0x17C8；或 `cc17`=6092）。u16 只写 2 B，别碰 `+0x404 IV` / `+0x408 OVW`。→ 触发 → 复读 IHW、OHW0(实际)/OVW；若被覆回则 patch。
- **fallback 4B patch**：`0xA84FBC`（PA `0x4_1D4BAFBC`）`ldrh w0,[x22,#0x406]`（`c00e4879`）→ **`mov w0,#6088`（`00f98252`）**（或 6092=`80f98252`）。它使 ch0 的 IHW 直通值=6088，不再读 shadow。
  - 若 ch1..3 也旧：一并看 `ctx+0x47E/+0x4F6/+0x56E`（各 ch 的 IHW）、必要时一起写/另 patch。
- **风险**：IHW 是 LDIV 输入水平宽，写错会行错位/花屏；一次只写一个值；先 6088。回滚写回旧两字节或 patch 旧字 `c00e4879`。

### 4.5 触发、回读、回滚（所有分支通用）

1. 写前：把旧字节存档（`pdstream` 读出、保存到 host 文件）+ 记时间/uptime；确认 eSM=46。
2. 写：`pdwrite <pa> <hex> sync [ic]`；确认输出 `match=1`（+`icflush=1`）。
3. 触发 set_config：**切 30p→60p**（或 录 1–2 s→停→回预览）——**最快**；或 `console.py unbind` → 电源周期 → 重新部署 conloop → 重进 60p 预览（DRAM 保留；⚠ 需 unbind 才重新枚举）。
4. 复读：eSM/T0 确认仍预览 → 表 3 块 + ctx → 按 §3.2 重判。**只有"读回值变了且行为变了"才算生效**。
5. 回滚：写回旧字节（代码 patch 也要 `sync ic`）；不行就**拔电池**（清 DRAM + 所有补丁；之后要重装六项/当前 AF 栈才能再测）。
6. 风险边界：只写 DRAM（表/ctx/cave/代码 patch 站点）；**不碰 NAND、EEPROM、MMIO**；不明异常（黑屏/掉线/震动/USB 超时）立即拔电池。`pdwrite` 单次 hex ≤4096 B，足够 cave 864 B（1728 hex chars）。

---

## 5. 如果直读判不了：还差什么；v95geom3 能不能用 2380 stage

**"全合理"（W≈6084、N=1、SIR0≈6084、IHW≈6088–6092、OVW shadow≈1370、OHW0 shadow≈6084、HMIX=0、SIW0/GO≈960）时，H3-a/b/c/d 全否。** 还剩的未知：
1. 抓错对象/时机：读到的不是 60p 预览的 active usecase（用 §2 三路核；隔 1 s 复读；看 usecase state）。
2. **H3′-out**：看 RSZ 行的 `strip_info_w.h_pix[0]`/`global_out`；若 480/3042 → u248 §6 的输出侧（改输出侧/再探针）。
3. **数据/显示半幅**：直读没有 D/slot/Y-C，**够不到**；要读需 D/slot 站（geom3）或地址链。
4. **瞬时态**：set_config 时值错、之后被覆盖 → 只有 hook 才看得到。

### 5.1 v95geom3 用 2380 stage：**可行，但非 5 分钟**

- `stage_v95geom3.py` 是按 2370/EL3 邮箱（`DONE=0x5A5AA5A5/STATUS/APPLIED`）写的，**不能直接在 2380 用**；但探针内容本身不需要 EL3——像 `console_stage.load_cg()` 对 v95cg 那样，用 **pdwrite** 逐 desc 写即可。它共 **5 个 desc**（`build_v95geom3.json` 的 `descs_A/B`；`payload_new_a.bin` 872 B / `payload_new_b.bin` 8 B）：

| 批 | 对象 | PA（连写） | 长度 | 内容（file 片段） |
|---|---|---:|---:|---|
| A | cave | `0x41CA38900` | 864 B | `payload_new_a.bin[0:864]`（= `cave_v95geom3_merged.bin`；sha256 `352554f7…`） |
| A | hook RSZ `0xA7400C` | `0x41D4AA00C` | 4 B | `payload_new_a.bin[864:868]` = `3d3ad617`（0x17D63A3D） |
| A | hook SEN `0xA846A4` | `0x41D4BA6A4` | 4 B | `payload_new_a.bin[868:872]` = `d0f8d517`（0x17D5F8D0） |
| B | hook D `0x102CDA0` | `0x41DA62DA0` | 4 B | `payload_new_b.bin[0:4]` = `4a57bf17`（0x17BF574A） |
| B | hook SLOT `0x903680` | `0x41D339680` | 4 B | `payload_new_b.bin[4:8]` = `5dfddb17`（0x17DBFD5D） |
| — | 洞 | `0x41A017800` | 512 B | **全 0**（`pdstream` 确认） |

- 写：`pdwrite <pa> <hex> sync ic`（cave/hook 都算代码 → `ic`）；回读：`pdstream 0x41CA38900 128 1 0` 对 cave sha；4 个 hook 字逐个读回；洞读 `pdstream 0x41A017800 128 1 0` 全 0。
- 读洞：`pdstream 0x41A017800 128 1 0` → 512 B raw → host 存成文件 → `read_v95geom3.py --raw <raw> --cave-file work/s9port/probe/v95geom3/cave_v95geom3_merged.bin --mode 60p --out …`（该脚本支持离线 `--raw`/`--cave-file`，不需 `--apply`）。`--anchors`（usecase 表遍历）在有 apply 时才有；直读已能做。
- **触发**：hook 打在 `0xA7400C`/`0xA846A4`（set_config 时执行），装好时若在预览中，要**切 30p→60p 或录→停**触发一次建流；或装好后 `console.py unbind` → 电源周期 → 重新 `deploy_conloop_v3` → 60p 预览/录 10 s。用电源周期方式更贴近原 geom3 计划（"arm 前装好"）。
- **要冷启/重装**：v95geom3 的 cave (0x2900)/洞 (0x17800) 与其他探针同址、互斥（u248 §7）；**必须先拔电池冷启**；拔电池会清六项 → 之后要按 console_stage 重装当前栈（S6 + v6gate G3=150 + A1），再装 probe。⇒ 20–30 min，不是这 5 分钟的事。
- 若只要 idx/少量字段：可做**更小的 cave 站**（比如只在 0xA846A4 存 x21/x23/x22、在 0xA7400C 存 x24 → 洞 16 B）；要新建包/自审，本轮不展开。
- **另一个便宜办法**：用 `pdmulti`/`pdstream` 在"切 30p→60p"或"预览→录→停"的过渡期间做 50 ms 采样（看 entry 字段的瞬态）；但直读拿不到 hook 的调用瞬间寄存器，收效有限，优先级低于 geom3。

---

## 6. 下次上机 5 分钟清单（只读判读；先不写）

> 前提：相机在普通模式 + 04da:2380 console 在线（`console.py status`）。**全部只读，不 pdwrite、不装探针。** 5 分钟是"读数+判读"，不含写后的复读轮。

| 时 | 做什么 | 地址/判据 |
|---:|---|---|
| 0:00 | console 在线；`/tmp/pdstream` 在（不在就 push）；`deploy_conloop_v3` 已部署；记 `/proc/uptime` | `console.py status`；`ls -l /tmp/pdstream` |
| 0:30 | 相机：FULL 16:9 **59.94p 预览**（AF-C 不半按，不录）；**同一时刻读** eSM、T0[46] | `pdstream 0x4172BDBC4 1 1 0` → **0x2e**；`pdstream 0x41EAD48C8 1 1 0` → **0x0a**。若 eSM=42 停录；若 T0≠10 配置不对，停 |
| 1:00 | （可选）指针 sanity：3 个 qword | `0x41D4BD0D0`→`0x117875938`；`0x41D4ABF90`→同；`0x41D4ABFB0`→`0x1172E5FE0`（各 2 words） |
| 1:20 | **读 pipe 表 3 块**（或直接跑附录 A 脚本） | `pdstream 0x417875938 512 1 0`；`0x417876138`；`0x417876938` → 合成 5760 B → 解析 8 行（+0x38/+0x3C/+0x138/+0x94/+0xA8/+0xE8/+0x28/+0x50/…） |
| 2:00 | **逐行看**：W∈{3042,6084}？H 属哪档？strip 1/2/3？SIR0/SIW0/GO？ctx 指针 hi∈{1,4}？ | 挑出 plausible 行（一般 1–3 条）；按 §2.2 认 SEN/RSZ；与 usecase 表（可选 12 块）state/idx 互证 |
| 2:40 | **对每条 plausible 的 SEN 行读 ctx**：`pdstream <ctx_pa连写> 376 1 0` → 解析 in_frame/fmt/lrsb/**hmix(+0x430)**/IHW(0x406)/OVW(0x408)/OH0..4/OHW0..3 | 先看 `hmix ≠ 0`→H3-c；再看 `strip`→a；`W`→b；`IHW`→d（§3.2 顺序） |
| 3:30 | 隔 ~1 s 再读一次**关键 4 words**（或整表）确认没变：`+0x38 W`、`+0x138 strip`、ctx+0x406、ctx+0x430；若变 → 记时间戳，按第二次为准 | 可 `pdstream` 逐字段；或重复 3 块 |
| 4:00 | **出结论**：命中哪条（a/b/c/d/全否/H3′-out/无效）；把原始读数行+时间+uptime 写进 `work/round11/directread_60p_*.json`（host 端） | 记录 `eSM/T0/各行 W,H,strip,SIR0,SIW0,GO,IHW,OVW,hmix,lrsb` |
| 4:40 | 若命中 a/b/c/d：**停手**（本轮只读），把下一枪（§4 对应改法）写进计划；若全否 → 停手，转 §5（geom3 2380 stage） | 不在这次 5 min 内写 |

**若只做最小 3 条**（时间紧）：eSM/T0 → 表 3 块 → 一条 SEN 行的 ctx 1 次。够判 H3-a/b/c/d 的大半。
**判读记录模板**（host 输出，建议落盘）：
```
uptime=… eSM=46 T0[46]=10
i  W    H    N  SIR0 SIW0 GO_W GO_H IHW  OVW hmix lrsb  uc state  ctx
0  …    …    …  …    …    …    …    …    …   …    …     …  …     0x…
…
判定: H3-?  下一步: …
```

---

## 7. 结论 / 边界（○）

- **能直读的**：pipe entry 的几何/strip/global_out/SIR/SIW，ctx 的 in_frame/format/count/lrsb/LDIV shadow/hmix。这些是 H3-a/b/c/d 的**全部直接字段**（u248 §1.3/§2.3）。
- **直读不能给的**：调用计数 `n`（是否命中/时机）、set_config 瞬间寄存器（`sen_pipe_idx` 只在调用瞬间可确证）、D/slot/Y-C（另需地址链）、跨态时间线（要 pdmulti 采样）。
- **未 live 证**：本表/ctx 的 60p 预览值从未读过 → §3 的阈值都是 u200/u248 静态+历史读数；第一次读可能遇到表里 0/旧值/多 active（这正是要记录 `n`/重复读的原因）。
- **新静态（本轮新增）**：① `ctx+0x430` = LDIV shadow ch0 +0x38（PMD[0..1]）；② strip_num 的上游=entry+0x5E..0x64 四槽各自 ctx+0x24（u8）之和；③ 4B in-place 改法候选：`0xA91AD8`→`mov w22,#1`、`0xA91418`→`mov w1,#0`、`0xA84FBC`→`mov w0,#6088`、`0xA91400`→cave（W/H）；④ `ctx+0x430` 与 PMD 重叠提示 h-mix 的真实来源可能在 LDIV shadow 构造层（不是独立开关）。
- **不投**同 u248 §8.2（显示表/VdOut/descB/TG/PUB/GW/MMIO/4 字段齐改/预写 +0x138 等）。

## 附 A · host 只读快照脚本（`python -` 直跑；只读 console，不写相机）

```python
# 用法: cd <workdir> && .venv-mac/bin/python - <<'PY'
import sys, struct
sys.path.insert(0, "work/dbgacm/console")
from console import Console
import console_stage as cs

con = Console(); con.open()
def rd(pa, n):
    b = b""
    while n > 0:
        k = min(n, 2048)
        b += cs.read_bytes(con, pa, k); pa += k; n -= k
    return b
u32 = lambda b,o: struct.unpack_from("<I", b, o)[0]
u16 = lambda b,o: struct.unpack_from("<H", b, o)[0]
s16 = lambda b,o: struct.unpack_from("<h", b, o)[0]
q64 = lambda b,o: struct.unpack_from("<Q", b, o)[0]

print("eSM", hex(u32(rd(0x4172BDBC4,4),0)), "T0[46]", hex(u32(rd(0x41EAD48C8,4),0)))
print("ptrs", hex(q64(rd(0x41D4BD0D0,8),0)), hex(q64(rd(0x41D4ABF90,8),0)),
      hex(q64(rd(0x41D4ABFB0,8),0)))
pipe = rd(0x417875938, 5760)                       # 8 x 0x2D0
sencand = []
for i in range(8):
    b = pipe[i*0x2d0:(i+1)*0x2d0]
    ctxp = q64(b, 0x28)
    W,H = u32(b,0x38), u32(b,0x3c); N=b[0x138]
    print("i=%d entry=0x%x type=%d cid=%d uc=%d up=%d dn=%d st=%d fmt=0x%x "
          "img=(%d,%d,%d,%d) go=%s sir0=%s siw0=%s N=%d/%d ctx=0x%x" % (
          i, 0x417875938+i*0x2d0, u32(b,0), s16(b,4), u16(b,0x50), s16(b,0x52),
          s16(b,0x66), u32(b,0x7c), u32(b,0x128),
          *struct.unpack_from("<4I", b, 0x30),
          struct.unpack_from("<4I", b, 0x94), struct.unpack_from("<4H", b, 0xa8),
          struct.unpack_from("<2H", b, 0xe8), N, b[0x139], ctxp))
    hi = ctxp >> 32
    if hi in (1,4) and (2900 <= W <= 6200) and (900 <= H <= 2200):
        pa = ctxp + (0x300000000 if hi==1 else 0)
        c = rd(pa, 0x5e0)
        print("   ctx in_frame=%s fmt=0x%x cnt=%d lrsb=%d hmix=0x%x"
              " IHW=%d OVW=%d OH=%s OHW=%s" % (
              struct.unpack_from("<4H", c, 0), u32(c,0x20), u32(c,0x24), u32(c,0x2cc),
              u32(c,0x430), u16(c,0x406), u16(c,0x408),
              [u16(c,0x40a+2*k) for k in range(5)], [u16(c,0x41a+2*k) for k in range(4)]))
con.close()
PY
```
> 可选 usecase 扫描：`uc = rd(0x4172E5FE0, 0x5c00)`；`for u in range(32): if u32(uc,u*0x2e0) not in (0,7): print(u, u32(...), struct.unpack_from("<8h", uc, u*0x2e0+4))`。
> `console_stage.read_bytes` 内部就是 `pdstream <base> <nw> 1 0` 并切掉前 `skip` 字节；所以这里按 2048 B 分块（每次 nw≤512）。附 A 的 `rd()` 已处理块切分。

## 附 B · 关键地址/字节速查

| 项 | 值 |
|---|---|
| pipe 表 base / end / 长度 | `0x4_17875938` / `0x4_17876FB8` / `0x1680`（8 条） |
| pipe 表 3 块 | `0x417875938`、`0x417876138`、`0x417876938`（各 512 words） |
| 表指针全局 | `0x41D4BD0D0`（SEN）、`0x41D4ABF90`（RSZ）→ `0x117875938` |
| usecase 表 / 基指针 | `0x4172E5FE0`（32×0x2E0）；`0x41D4ABFB0` |
| eSM / T0[46] | `0x4172BDBC4`（46）/ `0x41EAD48C8`（10） |
| ctx 关键 | `+0x00` inframe、`+0x20` fmt、`+0x24` cnt、`+0x2CC` lrsb、`+0x406` IHW、`+0x408` OVW、`+0x41A` OHW0、`+0x430` hmix(PMD0/1) |
| patch 站点 (file→PA) | `0xA91AD8`→`0x41D4C7AD8`；`0xA91418`→`0x41D4C7418`；`0xA91424`→`0x41D4C7424`；`0xA84FBC`→`0x41D4BAFBC`；`0xA91400`→`0x41D4C7400`；`0xA91BD8`→`0x41D4C7BD8` |
| 旧字→新字 | `f61c0012`→`36008052`（0xA91AD8）；`613044b9`→`01008052`（0xA91418）；`217c0153`→`1f2003d5`（0xA91424）；`c00e4879`→`00f98252`（0xA84FBC）；`a9431404`→`40c5d517`（0xA91400→cave）；`041443a985f882d245abc0f2031440f9be3a2a14`（cave 20B） |
| v95geom3 stage | `0x41CA38900`(864B) + `0x41D4AA00C` / `0x41D4BA6A4` / `0x41DA62DA0` / `0x41D339680`（各 4B）；洞 `0x41A017800` 512B 清零 |

---

*只写本文件；未改其它文件；未连相机；未跑 stage/apply；未写 DRAM/NAND。*
