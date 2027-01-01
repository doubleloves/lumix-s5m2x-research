# round11 · v9.4a-r6B 上机方案：event 0x11 上游 + 下游入口锚点（一次判死）

> 2026-12-15｜u126｜**纯离线构建/验收**（未连相机、未跑 stage/apply、未写 NAND）。
> 交付：`work/s9port/probe/v94r6b/`（build/read/stage/unicorn/sim/README/NOTES/SELFTEST/样例）+ 本文件。
> 输入：`work/round11/r6a_hook_audit.md`(u124)、`r6a_read_60p/30p.json`、`work/s9port/probe/v94r6a/`（已修 read）、`plane_38dd88.md`(u121)、`planb_60p.md`(u118)、`analysis/823`/`824`。
> 记号：◆ 已证实（指令/动态/读数）｜◇ 强推断｜○ 待上机。

---

## 0. 一句话目标（r6A 之后要判死的三件事）

r6A 已证：15 hook 语义等价、30p 差计数闭合、60p/30p 均 **event 0x11 未送达 `0x7DD3B0`**（`e11=0`）、`TBL3/CMD3/D38=3=0`；但 r6A 没挂上游（`0x4E8BE0/0x4ECA5C/0x84B890/7DD5F8`）与下游锚点（`0x33C440/0x389390/0x33B150` 等），也没回答 r4 30p `0x33C444=530` 从哪条入口进来。

**r6B 目标**：同一 boot 一次判死——
1. **event 0x11 上游断在哪一层**：msgid 0x10 发送链 `0x4E8BA0 → 0x4E8BB4(0x4E6040==0) → 0x4E8BE0(三标志) → 0x4ECA60(主循环 msgid0x10 分支=0x84B890 调用) → 0x84B8D0(event 11 发送)`，以及是否到达 `0x7DD5FC`（`(0x2004/0x2002,0x11)` 块）。
2. **30p 的 `0x33C444` 来源**：`0x33B150` 旁路（w24==3 & state18，`byp_state18`）还是 `0x33C548` 入口侧 mode 旁路（mode byte0==3 & byte1∈{0,>5} & state18，`disp18`）？
3. **60p 差在哪一级**：上游 → `0x33AC40` 入口 w0（D38 快照）→ `0x33B150` → `0x33B6B0` → `0x33C440` → `0x389390` → gate；并检查 `0x33D414`（0x33D408 state18 生成）与 `0x706.bit2` 拦截。

**判死规则**：若 r6B 30p 出现 `c440≈530` 且来源清晰 → 坐实 r4 入口；若 r6B 30p `c440=0` → **与 r4 冲突 ⇒ 录制条件/姿势/安装/基线差异**（不是 hook 语义），read 直接给 `30P_C440_ZERO_CONFLICT_R4` / `30P_EVENT11_MISSING_CONFLICT_R4`。若 60p 上游 `event11_sent=0` → 与 r6A 一致，断点由 r6B 细分；若 60p `event11_sent>0` 而 `block=0`/`c440=0` → 新方向。

---

## 1. 站点 / 批次 / 字节 / 预算（15 站点，两批各 8 desc）

**预算**：cave `0x2900..0x2C68`（limit 872 B）→ 本包 **code 860 B / payload 864 B / pad 4**（215 指令=185 body+30 exit；余 8 B）；批 A = cave + 7 站 = **8 desc / NEW=892 B**；批 B = 8 站 = **8 desc / NEW=32 B**；DESC 各 128 B；每批 ≤8 desc、NEW≤0x400 ✓。
**洞**：沿用 `0x17800..0x17A00`（8×64 B，r4/r5/r6A 同址、已验证）；不碰 `0x17A00..0x18200`（v94b/v94b2/v94c 历史洞）。选择理由：8 行恰好容纳 41 字段、与 r6A 同址便于对照、冷启动可清；stage 批 A 默认拒绝非零洞。
**cave 互斥**：与 r6A/r5/r4/v94a 同 cave 0x2900；r6B 与 r5 站点重叠 7 个、与 r4 4 个、与 v94a 3 个、与 r6A 0 个（但 cave 覆盖会使 r6A 其它 hook 跳入 r6B cave）⇒ **任一旧包 live 一律拒绝，必须拔电池冷启动**；r6B 不内嵌旧包恢复（无 `--restore-v94r5`）。

| 批 | 站点/file | PA（=file+`0x4_1CA36000`） | stock（重放） | next | 采什么（洞字段） |
|---|---|---|---|---|---|
| A | `0x4E8BA0` | `0x4_1CF1EBA0` | `str x30,[sp,#-0x10]!` | `0x4E8BA4` | `u8ba0_n`：msgid 0x10 发送函数入口（唯一 caller 0x4E8CC4） |
| A | `0x4E8BB4` | `0x4_1CF1EBB4` | `ldr x0,[x0,#0xbf8]` | `0x4E8BB8` | `u8bb4_n`：`0x4E6040()==0` 首门通过（x0=页 0x1_1CF1E000） |
| A | `0x4E8BE0` | `0x4_1CF1EBE0` | `mov w0,#0x10` | `0x4E8BE4` | `u8be0_n`：三标志 `0x1_15D299E0` 全非 0+清 0 → msgid 0x10 实际发送 |
| A | `0x4ECA60` | `0x4_1CF22A60` | `mov x1,x0` | `0x4ECA64` | `u4eca60_n`：主循环 0x4EC4B0 跳转表 msgid 0x10 分支（=0x84B890 调用数；表项已解：entry[0x10]=236→0x4ECA5C） |
| A | `0x84B8D0` | `0x4_1D2818D0` | `mov w0,#0x11` | `0x84B8D4` | `u84b8d0_n`：event 0x11 实际发送（0x84B890 四门全过） |
| A | `0x7DD5FC` | `0x4_1D2135FC` | `ldr x19,[x21,#0x740]` | `0x7DD600` | `u7dd5fc_pack`：`0x7DD5F8` BL 返回后（(2004/2002,11) 块）；低16=total，高16=state2004；state2002=total−2004 |
| A | `0x33AC40` | `0x4_1CD70C40` | `stp x19,x20,[sp,#-0x70]!` | `0x33AC44` | `ac40_w0_h0..h3`+`ho`+`last_w0`：入口 w0（cam+0xD38/调用者入参） |
| B | `0x33B150` | `0x4_1CD71150` | `ldr x1,[x21,#0x5d0]` | `0x33B154` | `b150_h0..h3`：0=nobyp/1=byp_state5/2=byp_state18/3=byp_700；`last_state`/`last_706` |
| B | `0x33B6B0` | `0x4_1CD716B0` | `cmp w0,#0x15` | `0x33B6B4` | `b6b0_h18/h5/ho`：state 分发；`last_state`/`last_w24`；exit 重放 cmp 保标志 |
| B | `0x33C440` | `0x4_1CD72440` | `ldr w0,[x26]` | `0x33C444` | `c440_n/w0/state/w24/state18_n`（0x33C444 bl 0x389390 前；r4 30p=530/60p=2 锚点） |
| B | `0x33D414` | `0x4_1CD73414` | `ldr x0,[x22,#0x650]` | `0x33D418` | `d414_n`+`d414_pack`=mode\|camAA0<<8\|ctx6F0<<16（0x33D408 成功路径） |
| B | `0x33C548` | `0x4_1CD72548` | `ldr x1,[x22,#0x650]` | `0x33C54C` | `c548_n`、`c548_disp18_n`（state18 & byte1∈{0,>5}）、`c548_last`=state\|byte1<<8（入口侧 mode 旁路） |
| B | `0x389390` | `0x4_1CDBF390` | `stp x19,x20,[sp,#-0xb0]!` | `0x389394` | `s390_w0_h0/h1/ho`+`last_w0`（0/1/other；w0=0→38DD88，1→33C444，5→3797DC） |
| B | `0x388100` | `0x4_1CDBE100` | `stp x19,x20,[sp,#-0x20]!` | `0x388104` | `gate_ent_n`（PD 资格门入口） |
| B | `0x388124` | `0x4_1CDBE124` | `ldp x21,x30,[sp,#0x10]` | `0x388128` | `gate_ext_n/ret0_n/ext_w0`（公共出口；ret1=ext−ret0） |

**最小判读集**：event 0x11 上游 + `0x33B150`/`0x33B6B0`/`0x33C440`/`0x389390` 入口为硬要求（均含）；`0x33AC40 w0`、`0x33D414`、`0x33C548`、`gate` 为“D38 快照 / state18 生成 / mode 旁路 / 资格门”补齐。
**裁剪（相对 r6A/r5/r4）**：`0x7DD3B0` pair 直方图（由 `0x84B8D0`+`0x7DD5FC` 覆盖）、`0x7DD618`、`0x4E8BA0` 三标志直读（gate1/send 分层替代）、`0x84B890` 入口（=`0x4ECA60`）、`0x33C4E8`（改挂下游 `0x33C548`）、`0x33B17C/0x33BA70/0x389860`、`0x936B04/TBL3/CMD/D38` 写者（r6A 有，r6B 不含）。**r6B 不含 TBL3/D38**：若 `event11_block>0` 而 `c440=0`，需结合 r6A 字段/下一包判 TBL3/D38。

**字段布局（洞 0x17800..0x17A00，41 字段；PA `0x4_1A017800`）**：
- 行0 `0x000..0x014`：`u8ba0_n,u8bb4_n,u8be0_n,u4eca60_n,u84b8d0_n,u7dd5fc_pack`
- 行1 `0x040..0x054`：`ac40_w0_h0..h3,ac40_w0_ho,ac40_last_w0`
- 行2 `0x080..0x0A8`：`b150_h0..h3,b150_last_state,b150_last_706,b6b0_h18,b6b0_h5,b6b0_ho,b6b0_last_state,b6b0_last_w24`
- 行3 `0x0C0..0x0D8`：`c440_n,c440_w0,c440_state,c440_w24,c440_state18_n,d414_n,d414_pack`
- 行4 `0x100..0x118`：`s390_w0_h0/h1/ho,s390_last_w0,c548_n,c548_disp18_n,c548_last`
- 行5 `0x140..0x14C`：`gate_ent_n,gate_ext_n,gate_ret0_n,gate_ext_w0`；行6–7 保留。

---

## 2. 判读树（read_v94r6b.py 输出；`conclusion`/`codes`/`derived`）

### 2.1 上游（批 A 同窗口；先看这一层）
| 观测 | 结论主干 | 含义 |
|---|---|---|
| `u8ba0_n=0` | `EVENT11_MSGID10_NOT_CALLED` | 发送函数从未被调（上游 0x4E8CC4 未触发） |
| `u8ba0_n>0, u8bb4_n=0` | `EVENT11_MSGID10_GATE1_BLOCKED` | `0x4E6040()!=0` 首门拦住 |
| `u8bb4_n>0, u8be0_n=0` | `EVENT11_MSGID10_FLAGS_NOT_SET` | 三标志 `0x1_15D299E0` 未全 1（r6A 60p 预期落这里或下层） |
| `u8be0_n>0, u4eca60_n=0` | `EVENT11_NO_LOOP_BRANCH` | msgid 0x10 已发但主循环 0x4ECA5C 未命中（队列/分发/时序） |
| `u4eca60_n>0, u84b8d0_n=0` | `EVENT11_SENDER_GATED` | 0x84B890 被调但四门未过（0x84A320/[x19+0x14]/0x84F420/0x84F3E0） |
| `u84b8d0_n>0, u7dd5fc_total=0` | `EVENT11_STATE_MISMATCH` | event 0x11 发了，但 0x7DD3B0 当时 state 非 0x2004/0x2002 |
| `u84b8d0_n>0, u7dd5fc_total>0` | → 下游 §2.2 | `(2004/2002,0x11)` 块命中（2004/2002 由 pack 分出） |

> 与 r6A 对齐：r6A `e11=0`（0x7DD3B0 pair 中 event 0x11 计数 0）↔ r6B `u84b8d0_n=0`。若 r6B 60p 仍 `u84b8d0_n=0`，上层细分直接回答“差在哪一层”；若 `u84b8d0_n>0` 而 r6A 会话 `e11=0`，说明两次会话 event 上游状态不同（操作/时序/安装），需记录对照。

### 2.2 下游来源（批 B 同窗口；`c440_source`）
| 观测 | 结论/代码 |
|---|---|
| `b150_h2>0`、`c548_disp18_n=0`、`c440_n≈b150_h2` | `C440_FROM_150_BYPASS`：0x33C444 来自 0x33B150 w24==3 旁路（state18）→`0x33BD9C→0x33B6B0→0x33BA88→0x33C434` |
| `c548_disp18_n>0`、`b150_h2=0`、`c440_n≈c548_disp18_n` | `C440_FROM_548_MODE_BYPASS`：来自入口侧 mode==3 旁路（`0x33C548` byte1∈{0,>5} & state18）→`0x33B6A8→0x33B6B0` |
| 两者都 >0 | `C440_FROM_MIXED_150_DOM` / `MIXED_548_DOM`（按 c440 与两者距离判主次） |
| 两者 0、`b150_h0(nobyp)>0`、`c440_n>0` | `150_sixgate_or_other`（六门 `0x33B17C..0x33BA68` 置 state18 或其它来源） |
| `c440_n=0`、`b150_h2>0`、`b150_last_706 bit2=1` | `STATE18_TBZ_706_BLOCK`：旁路到了但 `0x33BA90 tbz 706.bit2` 可能拦；对比 `b6b0_h18` |
| `c440_n>0`、`b6b0_h18 > c440_n+3`、`last_706 bit2=1` | `STATE18_TBZ_706_BLOCK` |
| `c440_n>0`、`s390_h1≈c440_n`、`gate_ret0_n>0` | `GATE_PASS`（0x389390 w0=1 来自 0x33C444；gate=0x388100 通过） |
| `c440_n>0`、`gate_ent>0`、`gate_ret0=0` | `GATE_CALLED_NO_PASS`（资格门被调未过/早退） |
| `d414_n>0` | `D408_PATH`：0x33D408 state18 生成活跃；看 pack（期望 mode∈{1,2,3,9}、camAA0=8、ctx6F0=2） |

### 2.3 30p 应当看到什么 vs 60p（正对照/差异判读）
- **30p 正对照（r4 外部基线 `0x33C444=530`、`0x389390` 553、gate ret0=544）**：
  `u8ba0_n,u8bb4_n,u8be0_n,u4eca60_n,u84b8d0_n >0` → `u7dd5fc_total` 高 → **预期 `b150_h2(byp_state18)` 高（30p 主来源=0x33B150 旁路）** → `b6b0_h18` 高 → `c440_n≈530`/`c440_state18_n≈n`/`c440_w0=1`/`c440_w24=3` → `s390_h1≈530`、`s390_h0≈23` → `gate_ent≈553`、`gate_ret0≈544`；`c548_disp18_n` 预期 0（若 >0 则 r4 可能也含入口 mode 旁路）。read 输出 `30P_CHAIN_OK` + `C440_FROM_150_BYPASS`/`548` + `GATE_PASS`。
- **30p 若 `c440_n=0`** → `30P_C440_ZERO_CONFLICT_R4`（与 r4 冲突）：若上游 `event11_sent>0 & block>0`，先查录制条件/姿势/安装/基线与 r4 一致性；若 `event11_sent=0` → `30P_EVENT11_MISSING_CONFLICT_R4`（30p 本次未发 event 0x11，更说明条件/安装差异）。**不先归因 15 hook 语义**。
- **60p**：
  1) `u84b8d0_n=0` → 按 §2.1 上游断点（与 r6A `e11=0` 一致；若 `u4eca60>0` 则断在 0x84B890 四门，需下一包/手读）。
  2) `u84b8d0_n>0`、`u7dd5fc_total=0` → state 不匹配（查 0x7DD3B0 state）。
  3) `u84b8d0_n>0`、`u7dd5fc_total>0`、`c440_n=0` → `EVENT11_BLOCK_BUT_C440_ZERO`：看 `ac40` w0 hist（w0=3?）、`b150_n/byp18`、`b6b0_h18`、`b150_last_706`；若 `ac40_h3` 低 → D38 未保持 3（r6A 链）；若 `ac40_h3` 高且 `byp18>0` 但 `c440=0` → 706.bit2/tbz 或 b6b0。
  4) `c440_n>0`（甚至 r4 级 2 次）→ 按 §2.2 来源；若 60p 只 2 次而 30p 530 → 差异在 `event 0x11` 上游或 `w24==3` 到达率/`706.bit2`（`b150`/`ac40`/`s390` 对照）。
- **读取口径**：推荐 30p 先读（正对照），再 60p 读 `--diff read_v94r6b_30p.json`（60p 差分）；或先 60p 后 30p（30p 自动取差）。`--apply --mode 30p` 默认找同目录/`HERE` 的 `read_v94r6b_60p.json`（或 `r6b_read_60p.json`）自动取差；无差值 30p 打 `30P_CUMULATIVE`。差值输出 `DELTA_READING` + `diff` 块 + `[DELTA 表]`。

---

## 3. 上机命令（冷启动；不写 NAND；禁 PLAY+半快门；异常即拔电池）

**推荐顺序（严格同一次录制、最干净）：拔电池冷启动 → 重建 361+T0+A0（+可选 v9.3b-1）→ 装 EL3 写桩 → 装 r6B 批 A→批 B → 录 30p→读 → 录 60p→读（--diff）。**

1. **冷启动/基线/写桩**：拔电池（清 DRAM cave/hooks/洞）；重建 361+T0（+A0/可选 v9.3b-1）；按既有 SOP 装 EL3 写桩；确认 361+T0 baseline 7 字段；A+B+T0 变体 `t0_63=0xFFFF` 等失配时加 `--allow-baseline-mismatch`（默认拒绝）。
2. **装批 A**（cave + 7 站点；一次 ARM→快门）：
   ```bash
   cd work/s9port/probe/v94r6b
   ../../../../.venv-mac/bin/python stage_v94r6b.py --plan-only
   ../../../../.venv-mac/bin/python stage_v94r6b.py --apply --batch a --wait-done 60
   ```
   等待后按一次快门/短录触发；期望 `DONE=0x5A5AA5A5 STATUS=0 APPLIED=8`（未触发同 boot 再拍一张，不要关机）。
3. **装批 B**（8 站点；一次 ARM→快门；需批 A 已装）：
   ```bash
   ../../../../.venv-mac/bin/python stage_v94r6b.py --apply --batch b --wait-done 60
   ```
   期望 `APPLIED=8`；脚本复核 `cave=pkg` 且 15 站点全 pkg。
4. **录 30p 正对照**（FULL 16:9 29.97p / AF-C 不半按+目标动 / F1.8 / 10 s，与 r4 30p 同姿势）；电源周期回服务模式（**不在录制态直接服务读**）：
   ```bash
   ../../../../.venv-mac/bin/python read_v94r6b.py --apply --mode 30p
   ```
   输出 `read_v94r6b_30p.json`；期望 `30P_CHAIN_OK` + `GATE_PASS` + `C440_FROM_150_BYPASS`（或实际来源）。
5. **录 60p**（FULL 16:9 59.94p / AF-C 同姿势；单变量矩阵 (a) 不半按+目标动、(b) 半按/AF-ON、(c) 近→远；MF/AF-S 阴性对照）；电源周期后读：
   ```bash
   ../../../../.venv-mac/bin/python read_v94r6b.py --apply --mode 60p --diff read_v94r6b_30p.json
   ```
   输出 `read_v94r6b_60p.json`（60p 差分；若先 60p 后 30p 则 30p 默认自动取差）。每次只改一个变量；异常/黑屏/掉线立即拔电池。
6. **冷启动/回滚**：拔电池/完全断电冷启动（清 cave/hooks/洞+SRAM 写桩）；不写 NAND/loader1/program#0/compress_pr；回 r6A/r5/r4 时冷启动后重装对应包；无旧包 restore。

**若现场是 r6A/r5/r4/v94a live**：r6B stage **默认拒绝**（同 cave 互斥且不内嵌旧包恢复）→ 拔电池冷启动后重装；旧洞非零：批 A 默认拒绝（严格同次请冷启动；`--allow-stale` 仅安装验证）。

---

## 4. 离线验收数字 / 哈希

- `probe_hash`：`c512f085d8e4f3ef3e847ce6bbf22f753ba7b7bd24e7d3ccb53bafc2d63b02ae`
- `cave`：code 860 B（sha `86262ed8…`）/payload 864 B（sha `d1bd9ef188f9e76f91886906501459287c42fa8c4c8322134034708de09e67e0`），limit 872 B，pad 4；215 指令（185 body+30 exit）
- 批 A：8 desc / NEW 892 B / DESC 128 B（new `52a003e2…` / desc `afa044fe…`）
- 批 B：8 desc / NEW 32 B / DESC 128 B（new `9cba2623…` / desc `02877224…`）
- 审计：185 body 指令 / sp 写 0 / 标志写 0 / site clobber live 0 / flags-dead 15/15；`audit.ok=True`
- 验收：**Unicorn 31 + read 30 + stage 28 + sim 25 = 114 PASS / 0 FAIL**（`SELFTEST_v94r6b.txt`）；build/offline/sim 均 PASS；样例 `sample_raw_OFFLINE.bin` → `60P_EVENT11_MSGID10_FLAGS_NOT_SET`（`sample_read_OFFLINE.json`）。
- 同址关系：`overlaps_prev` = r5:{0x33ac40,0x33b150,0x33b6b0,0x33c440,0x33d414,0x388100,0x388124}；r4:{0x33c440,0x388100,0x388124,0x389390}；v94a:{0x388100,0x388124,0x389390}；r6A:∅；与 v93b/L96 无重叠。
- **r6A read 修订（任务 A，已随本轮完成）**：`work/s9port/probe/v94r6a/read_v94r6a.py`（备份 `read_v94r6a.py.bak-u126`）——修 u120 真值表标签、30p 前缀/差值、early_w2/guard_fail/writer_total 窗口、D38 写者分解、M4 阈值、批次窗口 gap；self-test **41 PASS/0 FAIL**；真实 r6A 60p 不再报 ANOMALY（`BATCH_WINDOW_GAP=7167`），30p−60p 差 `e144=gb=19811`、`guard_fail_delta=0`、`writer_total_delta=19825`；详见 `v94r6a/NOTES.md §9`。

---

## 5. 风险 / 限制 / 回滚（上机前必读）

1. **跨批窗口**：A（上游+AC40）先装、B（下游）后装；60p 累计 A 计数可能含 B 生效前活动；A/B 跨批比较（`event11_block>0` vs `c440=0`）优先用 30p−60p 差/冷启动单次；批内对账/同窗口有效。r6B 无跨批共享探针，不能像 r6A 算 gap 数值。
2. **不含 TBL3/CMD/D38**：`event11_block>0` 只证块到达；TBL3=1/CMD3/D38=3 需 r6A/后续；`c440=0` 时 read 会提示查 `ac40 w0`、TBL3/D38、`b150`。
3. **0x4E8BA0 三标志未直读**：`gate1>0,sent=0` 只能判“标志未全 1”，不能指出哪一字节；`0x84B890` 四门同理只到 `EVENT11_SENDER_GATED`（需手读/下一包）。
4. **0x7DD5FC 低16溢出**：total≥65536 污染 state2004；r6A 级调用量 ~150，预期安全。
5. **0x33C548 口径**：`c548_n` 含 state==4 回跳；`disp18` 仅 state18 & byte1∈{0,>5}；`0x33C4E8` 入口未单挂。
6. **0x388100 gate**：`gate_ent` 可能含 pathB（`0x38A098/0x38A0E0`）；`gate_ent − s390_n` 不等于异常；r6B 不在 gate 内解引用 `[C98]`（风险低于 r6A FG）；若异常/黑屏立即拔电池。
7. **同址互斥**：r6A/r5/r4/v94a live 一律拒绝（无 restore）；必须拔电池冷启动；不写 NAND/loader1/program#0/compress_pr；旧洞非零批 A 默认拒绝（`--allow-stale` 仅安装验证）。
8. **操作治理**：触发后不在服务模式读/装；ARM→快门→等 2–3 s→电源周期；异常立即拔电池；录制姿势与 r4 30p 同条件（AF-C 不半按+目标动、FULL 16:9、F1.8、10 s）；每轮单变量并记录时间/轮次/探针 sha/基线/触发读数/JSON。
9. **回滚**：拔电池/完全断电冷启动（清 DRAM cave/hooks/洞 + SRAM 写桩）；回 r6A/r5/r4 冷启动后重装对应包；任何切换后先校验 cave/洞与站点 stock/pkg 状态。

---

## 6. 产物清单

```
work/s9port/probe/v94r6b/
  build_v94r6b.py / build_v94r6b.json / build_v94r6b.log / disasm_v94r6b.txt
  cave_v94r6b_code.bin / cave_v94r6b_merged.bin
  payload_new_a.bin / payload_desc_a.bin / payload_exp_stock_a.bin
  payload_new_b.bin / payload_desc_b.bin / payload_exp_stock_b.bin
  stage_v94r6b.py / read_v94r6b.py / unicorn_test.py / stage_sim_test.py / sess79.py
  README_v94r6b.md / NOTES.md / SELFTEST_v94r6b.txt
  sample_raw_OFFLINE.bin / sample_read_OFFLINE.json
work/round11/r6b_plan.md（本文）
```

*本文件只写 `work/round11/r6b_plan.md`；未连相机、未跑 stage/apply、未写 NAND、未改其它文档。*
