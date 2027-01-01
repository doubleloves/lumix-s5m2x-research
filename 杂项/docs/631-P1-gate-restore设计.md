# 631 · P1 gate-restore + f_entry 观测单变量包设计（2026-12-13）

> 纯离线设计/构建，未连相机。产物 `work/s9port/probe/v820/`。

## 一、依据与假设

analysis/630 §四/§六：60p 在 file 0x89F4D0 执行 `strb wzr,[sp,#0x188]`（清 ctx+0x30，word
0x390623FF），导致 dispatcher 跳过 eep/PAS 配置。假设：NOP 该 store ⇒ 保留 ctx+0x30 ⇒ 恢复
ctx+0x3C..3F ⇒ f_entry 0x8CBDA0 在 60p 被调用。本包只改这一处业务代码并装 f_entry 观测 hook。

## 二、补丁与观测量

- gate：file **0x89F4D0** / PA **0x4_1D2D54D0**，stock bytes `ff230639` → `1f2003d5`（NOP）；
  构建期 ctx 断言 + desc 断言 + 离线 Unicorn 静态断言（业务代码唯一一处）。
- 观测：复用 v818 f_entry 单 hook（file 0x8CBDA0 入口）；入口采 x30 caller + own x0..x7；
  callerA(0x89E8E0+4)/B(0x8B4924+4)/other；x1/x4/x5 NULL；lastA/lastB 存 LR+x0..x7；不 deref。
- 洞 PA 0x4_1A014A00，read 0x14A00..0x14B00（0x14000 页内偏移 0xA00）；cave file 0x2200..0x2500
  （payload 248B；与 v819 cave 0x2600/洞 0x14C00 不重叠，可同 boot 覆盖安装）。
- 3 desc / NEW=256B / DESC=48B / probe_hash `4dbef3a8…`。

## 三、判据

- 装机成功：gate live=NOP、hook live=本包 b、cave live=本包、洞 magic/计数不变式 OK。
- **P1 成功判据**：60p 录制窗口内 f_entry total>0（read 输出 `RESTORE_OK`）⇒ gate NOP 恢复了
  ctx+0x30→ctx+0x3C..3F→f_entry 调用链。
- 反证：60p f_entry total==0（`F_ENTRY_ZERO`）⇒ 该 gate 不是 f_entry 缺失的唯一/正确原因，或另有
  ctx+0x30 写者（analysis/630 后续分支）。

## 四、stage/read 安全

默认不连相机（无 --apply 只打印/退出）；--apply/--no-wait-done/--plan-only/--offline-final/
--reset-hole/--allow-stale；未知参数报错；门禁 {stock,本包}/{stock,本包}/{stock,NOP}；
回读 0x48 小块 + ARM 前全量；结果 JSON bytes→hex（v817 TypeError 修正）。

## 五、离线验收

build OK；Unicorn 26 PASS（gate 静态、callerA/B/other、x30 入口、x0..x7、NULL/非法值、寄存器/SP/
NZCV 哨兵、计数不变式、RESTORE_OK/F_ENTRY_ZERO、read/stage JSON、read self-test、stage 离线验收）；
read self-test 10 PASS；stage 离线最终验收 10 PASS；SELFTEST 硬门无 traceback/FAIL。

## 六、限制

单变量仅验证 gate + f_entry 调用；ctx+0x3C..3F 未直接采样（间接判定）；不证明 eep/PAS 配置链；
洞页映射沿用已验证窗口；无 boot nonce；只读探针不改 canonical/NAND。
