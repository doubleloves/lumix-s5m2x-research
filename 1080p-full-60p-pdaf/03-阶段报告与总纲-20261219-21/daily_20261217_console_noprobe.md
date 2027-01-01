# 2026-12-17 全天读数汇编 · console 直读（无探针）路线

> 说明：本文件只汇总今天（2026-12-17）用 04da:2380 控制台（conloop v3）做的实验与读数。
> 证据级：◆ 直读/算术｜◇ 推断｜○ 待证。地址口径：S=0x1_15C893D8、ctx=0x1_15C0C1E0、cam=0x1_172BC3E0、D=0x1_15C89050、ST=0x1_15C88FE8、W=0x1_0F875C00、PD_CTX[6]=0x1_15C77550；PA=VA+0x3_00000000。

## 0. 今天解决的

1. **console 稳定化**（详见 `work/dbgacm/console/console稳定化说明-20261217.md`）：
   - 根因：v1 conloop 单次 open tty，USB 重枚举后 EOF → 空转死循环不重开 → console 永久哑。
   - 修：`dbgacm_conloop_v3.sh`（EOF→重建设备节点→重开；open 失败不杀脚本）→ **5 连发 unbind/rebind storm 后自动恢复** ✅
   - 部署：`deploy_conloop_v3.sh`（每 boot 跑一次；/tmp 重启清空）。
   - 未修：电源周期前必须先 `console.py unbind`，否则下次 boot 完全不枚举（dwc3 层，照旧）。
2. **60p 栈可以「不重启」热装**：`pdwrite ... sync ic`（写后 ioctl 0x7002 → `ic ialluis` 刷 I-cache）→ 代码补丁立即生效（不用电源周期）。
3. **分步装**（361 → 录 → T0 → 录 → A0 → 录 → +SDM18/NOP1/NOP2/g3thr → 录）可减少崩：多次成功；但**间歇性仍会**在录制时触发 USB re-enumeration storm（不影响录制/数据；v3 兜底）。
4. console 直读（无探针）可以拿到完整时间线（`pdmulti` 多地址采样，输出重定向到相机侧文件，连接断开也不丢）。

## 1. 今天的读数文件（work/round11/）

| 文件 | 内容 |
|---|---|
| `pdmulti_60p_stock.txt` | 15:09 stock 60p 录制（22 字段）|
| `pdmulti_30p_stock.txt` | 15:12 stock 30p 录制 |
| `pdmulti_60p_stack1.txt` | 15:17 控制台装配后 60p（stack via icache flush）|
| `cg30_console_h0/h1.*` | 15:22 30p golden（361+T0+A0）+ v95cg 探针 A/B/C |
| `sb_console_h0/h1.*` | 15:19 60p + v95sb A+B |
| `pdmulti_60p_incr.txt` | 16:03 分步装完整栈 60p（state18 全程）|
| `pdmulti_60p_sfields.txt` | 16:07 S 字段采样（s78 等）|
| `pdmulti_60p_sfields2.txt` | 16:54 **数据栈 only**（361+T0+A0，无 SDM18/NOP/g3thr）|
| `pdmulti_60p_sfields3.txt` | 16:56 **完整栈**，不半按录制 |
| `pdmulti_60p_sfields4.txt` | 17:04 完整栈，**录制中途多次半按** |
| `pdmulti_60p_obs5.txt` | 17:24 **预览 vs 录制** 28 字段并排 |
| `pdctx60_*.raw` | 16:04 PD_CTX[6] 直读快照（完整栈录后 idle）|

（/tmp/pdmulti_60p_stock、30p_stock、stack1 已复制进 round11）

## 2. 关键读数

### 2.1 stock
- **stock 60p**：state 2/3（275/22）无 18；eSM 42；**6F0=1**；T0[46]=7 → eSM42→T0[42]=18→SDM18(h2v2 无 PD)。
- **stock 30p**：state 18 (475)；eSM 34；6F0=2；S98 3/4/5；P 轮转；→ eSM34→T0[34]=1→SDM1(h1v1 原生 7-wide)。

### 2.2 30p golden（361+T0+A0，v95cg）— 正对照
- main 61.6%（s78 0:129 1:118 4:25 5:128）
- Y1 401 / e390 475 / call 313 / commit 264 / s16 687
- w27p 4,090,622；g3fail 92.2%（stock 150 阈值）；v6fail 1.87%；**patb 0.01%**；nb7c 5.58%
- SCAN skip_score 85.7% / skip_u32 0.5% / **accept 13.8% (19,751)**；pick_nn 839 / pick_null 908 / code5 908
- valid 20179/262722 = 7.7%；invalid 92.3%；w11==0 占 invalid 83.9%

### 2.3 60p + 完整栈（A 配置）录制的 AF 侧
- state_cam=18 全程；6F0=2；eSM 42（录）→ SDM18
- **s78=2**（重复候选）为主（约 100%），个别 6/5；s70/s74 哨兵（0x030B1329 / 0xFF800000）→ 无 main
- B8=1, 8C=5, s98=3, s24=2, sB0=26437, D0=26437, A4=0, s1C=0
- D56=2, D58=2（录制中偶尔 D58=7, D4=256 两小段）

### 2.4 数据栈 only（无 SDM18+8E/NOP/g3thr）
- state=0 全程；6F0=1；eSM=42；B8=0；8C=0；s78=6（无结果）；s98=2；sB0/D0=0
- ⇒ 6F0=2 来自 SDM18+8E；没有它状态机不启动。

### 2.5 预览 vs 录制（obs5，完整栈）
| | 预览 mode=0 | 录制 mode=2 |
|---|---|---|
| n | 1856 | 312 |
| eSM | **46**（全程） | **42**（311/312） |
| state | 动（active 236: 2/6/8/1/5/4） | **恒 0** |
| s78 | 6:1452、5:181、2:136、**0:62、1:24**、4:1 → main 86（4.6%）| **2:307、6:5** → 无 main |
| main（state≠0 时） | **34.3%**（81/236） | — |
| s70/s74 | main 时有值 | 哨兵 |
| s38 | 变 | 恒 16240 |
| s98 | 0:1450、3:163、2:243 | 3:308、2:4 |
| D4 | 1:237（main 全 1）| 0:259、256:53 |
| D58 | 2 | 2（两段 7:53） |
| 6F0 | 2 | 2 |
| rate | 60 | 60 |
| camAA0 | 5 | 5 |
| D9C | 0 | 0 |
| eSM46 占比 | 100% | **0.4%**（旧读数 7.6–10%） |
| 9EC | 0x7fff7fff | 同 |
| 6F8 | 3/7/525459/… | 3 |

### 2.6 录制中途半按（sfields4）
- state 动了（1/2/3/4/6/8），s78 只有 2/5/6 —— **仍无 main**；s70/s74 仍哨兵。
- D56=2, D58=2 全程。
- 预览半按 → main（state 5, s78=0, s38 14660）。
- ⇒ 「录制」这个条件本身（eSM=42/SDM18 无 PD）让 main 出不来；不是「没有半按」。

### 2.7 PD_CTX[6] 直读快照（16:04，完整栈录后 idle）
- head: status=1；+0x10: 45/76
- flag0=1 recval0=0；flag1=1 recval1=2
- block0: tag 0，bit0 全 0（800B）、4phase0 全 0（512B）→ 空
- block1: tag 2，**bit1 462 bit 置位（351B 非零）**、**4phase1 45/256 个 1**；`41,19` 可见
- cover 31/32 B 非零

## 3. 全局问题清单（今天结束时）

### 已明
1. 30p（eSM34→SDM1 h1v1）链路正常（main 61.6%）。
2. 60p 录制 eSM=42→T0[42]=18→SDM18（h2v2 无 PD）→ s78=2（重复候选）→ 无 main → 镜头不动。
3. 60p 预览 eSM=46→T0[46]=10→SDM10 h1v3 → 有 main。
4. 6F0=2 需要 SDM18+8E；否则 6F0=1，state=0。
5. console 不稳根因 = conloop 单次 open tty（已修 v3）。
6. 60p 录制 + 补丁栈 → 间歇 USB re-enumeration storm（不影响录制/数据；v3 自愈）；原因未明。

### 未明（需离线深挖 / 已派子代理）
- A. **E 路线报错机制**：T0[42]=10 等为何报错/fatal；T1 class、行身份、fill 描述符、0x37C 置位点。
- B. **SDM10 h1v3 PD 质量差**：valid 7.7%、w11==0 83.9%、预览 main 34.3%（active）vs 30p 61.6%。
- C. **eSM 行表 / eSM46 占比**：旧 7.6–10% vs 今天 0.4%；预览 46 vs 录制 42 的行机制。
- D. **block1 s16/u32 评分输入**；**s78=2 重复候选**（0x37F420）机制。
- E. D58=7 / D4=256 两小段（录中）是什么。
- F. 录制时 USB re-enumeration storm 的触发源。

## 4. 补充：eSM46 占比差异的线索

今天采的 eSM 地址是 `cam+0x17E4` = 0x4_172BDBC4（C drive_info / 消费侧）。
旧文档明确：「**eSM=42 来自 `cam+0x17E4`（C drive_info）、prov 的 eSM=46 来自 `f_entry` 链，不同源**」
（work/round11/30p_vs_60p.md §3；h1v3_final_scope）。
⇒ 旧「录制段 eSM46 7.6–10%」（U7，多半是 f_entry/产数链口径）与今天的 0.4%（`cam+0x17E4` 口径）
**很可能是两个不同的源，而不是同一量在波动** —— 待离线子代理确认。
