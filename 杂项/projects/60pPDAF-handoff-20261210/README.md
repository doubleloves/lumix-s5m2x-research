# 60p(h1v3) PDAF 研究交接包 · 2026-12-10 晚

> 本文件夹把 2026-12-10 全天（约 19 小时）与 60p PDAF 相关的**报告、深挖分析、探针包、交接文档、台账、快照、补丁**集中到一起。
> 相机当前状态：服务模式、DRAM 内为易失补丁（电源周期即回原厂，NAND 未动）。
> **先读**：`04-交接文档/60pPDAF-交接-20261210晚.md`（最新、最全的交接）。

## 文件夹结构

| 目录 | 内容 |
|---|---|
| `01-报告/` | 编号分析报告 528–540（60p PDAF 决策链、试验全景、审计、方案、复盘） |
| `02-深挖报告/` | `work/s9port/open/` 下全部 deep_* 逆向分析（fill 触发、G2 desc 源、ctx+0x1B0 写者、CE/描述符/环格式、S9/RTOS 对照等） |
| `03-探针包/` | v54–v66、v70 探针/补丁包（build/stage/read/unicorn/json/README） |
| `04-交接文档/` | 最新交接 `60pPDAF-交接-20261210晚.md` + 历年 PDAF 交接/复盘/Runbook |
| `05-台账/` | `attempts.jsonl`（实验台账）、`denylist.json`（禁止再试）、gate-plan（六道门计划） |
| `06-快照/` | SNAPSHOT26–30（逐步积累的完整产物备份） |
| `07-补丁与表/` | `mode7/`：h1v3 五件套（payload/expect/desc/apply 脚本） |

## 当前状态（一句话）

**60p PDAF 尚未打通；但已把链路压到"G2 的 desc 数据源"这一处**：
`drive_info+0x1C=0` → `T0[0]=5` → SDM5（`+0x8E/+0xA2/+0xB0` 全 0）→ G2 清 ctx pas 标志。
**全局改 T0[0]/指针表会花屏（已实测并回滚）**，必须走"只影响 PAS/stats 侧"的方案。

## 下一步（v7.1 离线已完成，2026-12-10 21:3x 更新）

> **v7.1 已产出并通过离线自测**：`work/s9port/probe/v71/`（`probe_hash ffdc461d…`，unicorn 93 / read 44 PASS），
> 整改与复核详情见本包 `01-报告/542-60pPDAF-v7.1离线整改与独立复核-20261210.md`。
> **仍未上机**；第一次上机先验服务会话预算（stage 单轮 2168 B；wedge ⇒ 电源周期重跑）。
> 两轮 Runbook（Round A 正对照 APS-C 60p / Round B 目标 FF 60p S3）见 542 §五。

### （历史）按独立审计：先离线整改 v7.1，v7.0 已冻结

> `60pPDAF-独立审计与收束方案-20261210.md` 指出的致命问题：v7.0 混用 STATS_CTX/PD_CTX、
> "进入 StatPas"被当成"CE 已配置"、LR 未参与判读、无 raw/boot nonce。**v7.0 不得上机**。
> 正确对象与判据见 `CANONICAL-OBJECTS.md`。
> 下一包 v7.1 要求：对象字典修正 + 视频 LR 判读 + CE 写点(0xCF0380/0xCF0570)+门后(0xCEF004)+PD_CTX 绝对地址 + raw/JSON 元数据；
> 正对照优先 **APS-C 1080p59.94（SDM13/h=1）**，不把 fill 作为正对照存活条件。

## 下一步（2026-12-10 22:0x 更新：v7.5 对照实验）
> 详见 `Runbook-v75-对照实验.md`。v7.0/v7.1/v7.4 判据已被审计/复核淘汰；v7.5 = PD 数据链自证探针（30p 应 ALIVE、60p 目标判 DEAD）。
> 数据引用先查 `历史数据筛选-可信vs错误.md`（白名单/黑名单）。

## （已作废）原 v7.0 计划

`03-探针包/v70/`（86 PASS，4 desc/416B）：
1. 电源周期 → 服务模式 → 装桩 PASS → `stage_v70.py` → ARM → 同 boot 快门应用 → 电源周期；
2. **正常模式录 stock 30p（正对照）** → 服务模式 → `read_v70.py --out stock30.json`；
3. 补 h1v3 五件套 + E1 + E2 → 应用 → 电源周期 → **录 h1v3 60p** → `read_v70.py --out target60.json`；
4. `read_v70.py --compare stock30.json target60.json` 定案：
   - `B4_CE_WRITES_NO_PD_DATA` ⇒ 转 CE/address_lsi 路线；
   - `TARGET_UPSTREAM_DEAD` ⇒ 转请求层 `P+0xE64=1` 路线；
   - `PROBE_BLIND_CONTROL_BROKEN` ⇒ 先修观测。

**停止条件**：同一判据连续 2 轮无新证据即停；再花屏立即电源周期；不再"最后一枪"式叠补丁。

## 关键地址速查

| 项 | 地址 |
|---|---|
| app 基址 | VA `0x1_1CA36000` / PA `0x4_1CA36000`（file = VA−base） |
| h1v3 SDM10 | file `0x20C3F60` / PA `0x4_1EAF9F60`（`+0x8E=1,+0xA2=8,+0xB0=0xD`） |
| T0 表 | file `0x209E810` / PA `0x4_1EAD4810`（`T0[46]=10` 为 h1v3 用；**勿动 T0[0]/T0[7]**） |
| SDM 指针表 | file `0x20C4320` / PA `0x4_1EAFA320`（24 项，pt[10]=SDM10） |
| G2 | `0x89B050`；desc 构建 `0x89B560`/`0x89B818`/`0x7F26F0`；G2 调用点 `0x89C438` |
| `ctx+0x1B0` 写者链 | `0x89F35C` → `0x83EC90` → `0x83CCF0`（`idx=u32[drive_info+0x1C]`，`id=T0[idx]`） |
| drive_info+0x1C | PA `0x4_15D28F74`（movie_ctx）/ `0x4_11F2BDC4`（VdOut 快照）——实测均=0 |
| fill 写者 | thunk `0x8CB1B0` → `0xD4BB90`；memcpy 后站点 `0xD4BCD0` |
| Begin memset | file `0xD3B518`（清 record 0x22B8） |
| End 描述符读取 | file `0xD40758` |
| StatPas 入口 | file `0xCEEE80` |
| CE 写点 | `0xCF0380`；CE_STAT_PAS_TOP_Ctrl 下装 `0xCF0570` |
| 事件 | A6654/A6658 PA `0x4_160B6654`；PD 环 base `0x4_0FD61E18`（stride 0x96B8） |
| E1/E2 | E1 file `0x89F834` `60260034→1f2003d5`；E2 file `0x89BFF0` `22144038→22008052` |
| 洞地址 | PA `0x4_1A000000` 起（各探针 hole 偏移见各自 README/json） |

## 重要教训（避免重复踩坑）

1. **不要再改共用 SDM 选择**（T0[0]/T0[7]/指针表）——会让取景/录制花屏；
2. 探针计数必须带 **LR/模式标签**，否则分不清视频/静照/服务模式快门；
3. 洞跨 boot 保留：每轮必须**电源周期 + live 门禁**；
4. 静态推断不得直接当结论（G1/G2 判据、T0 索引、fill 写者都踩过）；
5. 每轮只问一个问题，连续 2 轮无进展即切换路线（见 540 复盘）。

## 原始位置

这些文件在仓库中的原始路径：`analysis/`、`work/s9port/open/`、`work/s9port/probe/`、`work/test-ledger/`、`HANDOVER/`、`work/mode7/`。本文件夹只是副本集合，原文件仍在原处。

## 2026-12-11 00:3x 更新（深夜）

- **已定位 60p 断点**：`Isp_common_StatPas` 第二个几何 helper（`0xCEC550`）返回 3 → StatPas 提前返回 → CE 零配置 → PD 无数据（详见 `01-报告/543-...md`）；
- **P1 几何补丁**（4B：`SDM+0xB0 0x0D→0x08`、`+0xB2 0x08→0x04`）部分生效：helper1 通过、helper2 仍 3；
- **深位观测存在自洽性问题**（desc 采样读 0 但代码要求非 0）→ 下一步先修观测（helper 入口采样/验证映射），再谈 P2；
- 新增探针 v7.7–v7.11、报告 542/543、快照 SNAPSHOT36。

## 2026-12-11 01:2x 状态（覆盖前次）
- 先读 `最新结论速览-20261211-0120.md`（一页）；
- 修正：`[ctx+0x368]`(PAS desc) 30p/60p 都 NULL，helper2=3 是共有假路径**不是断点**（见 01-报告/544）；
- 仍然成立：CE 写点 `0xCF0380` 30p +16290 vs 60p +0；PD 快照 +2033 vs +0；
- 进行中：v7.13 CE 写点路径标签探针 + 30p PD 数据真实来源离线分析。

## 2026-12-11 09:0x 状态（以本节为准）
- 当前断点结论：**60p 下 StatPas 的 helper2 返回 3 ⇒ S1/CE 写点不执行**（累计增量：30p +2483/+18646 vs 60p 0/0）；
- 但"desc 是否 NULL""30p 通过调用是否视频"仍需 **v7.19 累计计数 + LR 标签** 判定（8 槽法已作废）；
- 新方法规则：只用探针内累计分类计数，不读"事后 8 槽"做逐帧归属；
- 文档：`最新结论速览-20261211-0120.md`、`01-报告/542-548`、`work/s9port/open/audit_20261211_morning.md`。

## 2026-12-11 10:2x 状态（最新）
- **60p PDAF 数据链已打通（实验性）**：h1v3(P-A 几何)+E1+E2+**G2 NOP**；
- 60p 计数增量：gateB 通过 +5368、fill +5369、CE 写点 +648、PD 快照 +49；
- **分发教程**：`HANDOVER/60pPDAF-启用教程-分发版-v1.0-20261211.md`（已在包内）；
- 报告：`01-报告/553-60pPDAF-数据链首次打通-20261211.md`；
- 待验证：AF 行为、重复性、30p 影响、G2 NOP 副作用。

> **2026-12-21 补充：** 本交接包是 12-10 阶段的旧方案/旧结论（后多被证伪）。**FULL 1080p 60p 真 PDAF 已于 2026-12-21 真机通过**，最终方案见 443 交付包 `03_报告` §121（原资料已归档）（`PD2121-*` 21 行主表）。该专题告一段落。
