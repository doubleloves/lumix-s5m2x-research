# 2026-12-17 配置审计（console 直读路线，今天实际写的/读回的）

> 红队 P0 要求：「今天 16:03–17:24 full stack 没保存 G3 阈值读回/安装日志」。
> 本文件把今天 console staging 的**实际操作与读回**补记下来（来源：本会话 console 工具输出；非重新上机）。
> 说明：console 路线**没有**保存每次 readback 的原始文本到磁盘；本文件是据会话记录追记，证据级别 ◇（操作序列）+ ◆（读回值在当时确由工具打印 `match=1`/`verify=True`）。

## 1. 今天 console 写过什么（按时间）

| 时间 | 动作 | 读回/校验 |
|---|---|---|
| 15:57 | 361 A/B（5 desc：sdm10_body 192B、map10 1B、tg10_linebase 4B、vdout10 44B、t0_46 4B） | 5/5 `match=1 icflush=1`；verify True |
| 15:58 | T0（4×u16：f0c/o13/f28/o23 → 4/1/4/1）| `match=1`；verify True |
| 15:59 | A0（3×u16：out1[5]=6064、out1[6]=334、out2[6]=334）| `match=1`；verify True；读到 6064/334/334 |
| 16:01 | SDM18+8E(1)、NOP-1、NOP-2、g3thr_f0/f1（G3=100） | `match=1`；verify True；T0[46]=10 |
| 16:03 | **pdmulti_60p_incr.txt**（该栈下录 60p；state 18、6F0=2、eSM42） | — |
| 16:35 | **拔电池/电源周期 → stock**（T0[46] 读 7） | uptime 14.4 |
| 16:40–42 | 重新分步：361 → 录 → T0 → 录 → A0 → 录 → **16:42:30 录制时 storm，console 死** | 各步 verify True |
| 16:45 | **拔电池 → stock**（uptime 15）| — |
| 16:47–49 | 分步：361 → 录 → T0 → 录 → A0 → 录 | verify True |
| 16:54 | 加 **SDM18+8E、NOP-1、NOP-2、g3thr_f0/f1** → verify True；T0[46]=0a000000 ✓ | `verify: True` |
| 16:56 | `pdmulti_60p_sfields3.txt`（录 60p，不半按）| s78=6 404/404、state0、B8=1、8C=5、6F0=2 |
| 17:04 | `pdmulti_60p_sfields4.txt`（录+半按）| s78=2/6/5，state 动，6F0=2 |
| 17:24 | `pdmulti_60p_obs5.txt`（预览→录）| eSM46/42、main 4.6%、录 s78=2 307/312 |
| 17:2x | 相机随后断电/不再枚举（18:25 无） | — |

（16:03 之后 16:35 的冷启把前面清掉了；16:45 又清一次；16:47–16:54 的这轮是最后一次装配。16:54 之后到 17:24 没有电源周期/拔电池，只有 USB storm（uptime 连续），补丁一直在。）

## 2. 今天最后那一轮的 15 个写入项（= S6+G3）

| tag | name | PA | new 值 |
|---|---|---|---|
| 361 | sdm10_body | 0x4_1EAF9F60 | 192 B（build_361 的 new）|
| 361 | map10 | 0x4_1EAF0DD2 | 03 |
| 361 | tg10_linebase | 0x4_1EAF3B4C | c8000000 |
| 361 | vdout10 | 0x4_1EAF1438 | 44 B |
| 361 | t0_46 | 0x4_1EAD48C8 | 0a000000 |
| t0 | t0_f0c | 0x4_1EAFA002 | 0400 |
| t0 | t0_o13 | 0x4_1EAFA004 | 0100 |
| t0 | t0_f28 | 0x4_1EAFA010 | 0400 |
| t0 | t0_o23 | 0x4_1EAFA012 | 0100 |
| a0 | a0_out1_5 | 0x4_1EAFA008 | b017 (6064) |
| a0 | a0_out1_6 | 0x4_1EAFA00A | 4e01 (334) |
| a0 | a0_out2_6 | 0x4_1EAFA018 | 4e01 (334) |
| sdm18 | sdm18_8e | 0x4_1EAF99EE | 01 |
| nop1 | nop_37dce8 | 0x4_1CDB3CE8 | 1f2003d5 |
| nop2 | nop_dup_38969c | 0x4_1CDBF69C | 1f2003d5 |
| g3 | g3thr_f0 | 0x4_1CDB1460 | 810c8052（mov w1,#100）|
| g3 | g3thr_f1 | 0x4_1CDB14F4 | 820c8052（mov w2,#100）|

来源：`console_stage.load_descs()`（work/dbgacm/console/console_stage.py，加载 work/a12w_sdm10 的 build_361/t0/a0 等）。
**g3thr 在这轮确实写了**（`stage-stack` 的 `g3` tag 两个 desc；`verify: True` 是刚写完立即 readback 的 new 值比较）。

## 3. 本轮缺的（P0 建议补）

- 没存完整 readback log（只有 `verify: True` 的终端输出）。**下次**：把 `console_stage verify` 的输出写到 `work/round11/stage_<date>.log`；并加一个「读 G3 两址 + T0[46]/T0[42] + A0 3 + SDM18+8E + NOP1/2」的一行审计命令。
- 没存 `D58 / D45 / P+0x3188 覆盖`（obs5 只采了 D58 的 u32 值、D56）→ 下次采样加 `D+0x45..0x50`、`P+0x3188`（覆盖图）与 `AFZ+8`、`lens+0xB0`。
- 没存 `state` 的完整新读数（obs5 的 state 列 = 0x415C88FE8，OK）；`S+10/S+44/S+89` 没采。
