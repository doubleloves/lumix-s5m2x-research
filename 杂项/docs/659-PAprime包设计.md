# 659 · P-A' 最小 4B NOP 包设计说明（v827，2026-12-13）

> **未安装、未验证**。纯离线构建/验收，未连相机、未写设备。
> **V-D 只读确认通过前禁止上机；无条件 un-gate 可能影响全模式。**
> 产物 `work/s9port/probe/v827/`。

## 一、补丁

依据 analysis/656：file 0x89F834 的 `60 26 00 34`（cbz w0,0x1D2D5D00，word 0x34002660）
→ `1f 20 03 d5`（NOP，word 0xD503201F）；PA 0x4_1D2D5834。作用是让 dispatcher eep 块在
ctx+0x30=0 时也执行（无条件 un-gate）。仅此一处 4B 业务代码改动，无 cave/洞。

## 二、包与 stage

- 单 desc（4B）/ NEW=4B / DESC=16B / FLAGS=1；new_sha `04ca88f2…`、desc_sha `ece3460c…`、
  probe_hash `fab63ab7…`。
- stage_v827.py：默认只打印计划、不连接；`--apply` 写 NOP；`--revert` 写回 stock；
  `--plan-only`/`--offline-final`/`--no-wait-done`；未知参数报错。
- 门禁 live ∈ {stock 60260034, 本包 NOP 1f2003d5}；未知态 abort；写前读、写后回读；ARM 前
  DESC/NEW/EXP 全量回读；结果 JSON bytes→hex。
- 回滚：运行期补丁不持久，拔电池/电源周期即恢复 stock；或 --revert 写回 stock（同门禁/回读）；
  失败路径=拔电池后用 read_v827 --apply 只读确认 PA_PRIME_STOCK。未写 NAND/flash。

## 三、read_v827

读 PA 0x4_1D2D5834 4B，输出 PA_PRIME_STOCK / PA_PRIME_APPLIED / UNKNOWN；--apply 只读；
可选 --vd-hole 读 V-D A 洞 0x4_1A015400 的 last ctx+0x30（偏移 0x44，纯内存读、不 deref）。

## 四、离线验收

build 断言（镜像 sha、stock 字节/word、NOP 编码、desc、sha）；offline_test 14 PASS（stock/NOP
编码、单 desc、门禁两态/未知、apply/revert 计划与 stock→NOP→stock 往返、read 三态、默认不连接、
JSON bytes→hex、未安装/未验证+V-D 门禁元数据）；stage --offline-final 11 PASS；read --self-test
6 PASS；SELFTEST 全部返回码 0、无 traceback、无 [FAIL]。

## 五、风险/限制（必读）

- **未安装、未验证**；本包不证明任何真机效果。
- **V-D 未通过前禁止上机**；V-D（0x89F834/0x89F830/0x8A7600）用于先确认块/ring/0x8A7600 行为。
- **无条件 un-gate 可能影响全模式**（30p/静像/60p）：NOP 让 eep 块在 ctx+0x30=0 也执行，
  不是条件化修复，必须明确接受风险并准备回滚（拔电池 / --revert）。
- 只读/离线构建未执行任何相机操作；写入面仅运行期内存补丁，不写 NAND/flash。
