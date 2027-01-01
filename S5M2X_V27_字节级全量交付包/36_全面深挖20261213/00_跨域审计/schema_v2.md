# 443 深挖数据合同 v2（2026-12-13 增补）

> 对象：`S5M2X_V27` 的 443 主表与本次七域深挖数据。
> 原则：**旧 18 列 `master_rows.csv` 不改、不重排、不覆盖**；本合同的 v2 只用于新增数据与关系表，保证旧工具仍能读。
> 目的：修旧包最深的三个数据模型问题：① `lane`/`layer` 枚举混用；② 没有写者-读者字段；③ 证据来源类型与置信度混在一起。

## 1. 兼容层：18 列不变

`deep_rows.csv` 的前 18 列与 `05_数据/schema.md` 完全一致，顺序不变：

```text
rid,workflow,stage_seq,stage,lane,layer,component,file_offset,length,
va,pa,register,bits,value,meaning,evidence,confidence,tags
```

硬规则：
- `rid` 必须全局唯一。各域可沿用域内前缀（如 `BOOT-`/`SEN5-`/`LD-`）；与旧 master 冲突的 01/05/06 段由交付构建统一重编号为 `DEEP-01-*`/`DEEP-05-*`/`DEEP-06-*`，映射见 `rid_remap.csv`。
- `workflow` 只能 `WF01`…`WF17`；`confidence` 只能 `◆/◇/○`。
- `lane` 只能 `HOST/HW/BOOTROM/EL3/RTOS/LINUX/USER/STORAGE`。
- `layer` 只能 `chip/board/container/boot/kernel/driver/middleware/app/data/protocol`。
- 没有字节/地址的流程行，`tags` 必须含 `flow`，四个地址列留空。
- 旧包已存在的行不复制进 `deep_rows`；只放本次新增或实质改写的事实。

## 2. 扩展层：`deep_rows_v2.csv` 的 6 个附加列

在 18 列之后追加（旧工具忽略即可）：

| # | 字段 | 含义 | 例 |
|---:|---|---|---|
| 19 | `evidence_kind` | 证据获取方式，和 layer 解耦 | `static` / `static_disasm` / `static_bytes` / `live_read` / `emulator` / `file_sample` / `inference` |
| 20 | `writer` | 写入者/构造者；未知写 `○` | `0x97A470` / `loader1` / `PC host` |
| 21 | `reader` | 读取者/消费者；未知写 `○` | `0x97B350` / `usbd` / `AF 0x37DC50` |
| 22 | `condition` | 生效条件/门控；没有写 `unspecified` | `SDM id==23` / `policy==1` / `mode==MOV` |
| 23 | `lifecycle` | 数据生命周期 | `static` / `boot` / `runtime` / `warm_resident` / `per_frame` |
| 24 | `verify` | 可复跑判据/命令 | `python .../read_sdm.py` / `BP 0x...` |

这 6 列解决：
- 旧包把 `static/live/real/emu` 塞进 `layer`，导致无法按执行层聚合；
- 旧包只有 66/20,063 行同时写了写者和读者；
- 旧包的 `◆` 不区分“代码直证/真机实测/文件样本”。

## 3. 关系表 `relations.csv`

一行只表达一条有向关系：

| 字段 | 必填 | 说明 |
|---|---|---|
| `rid` | ✅ | 关联 `deep_rows` 的 rid；可一对多 |
| `subject` | ✅ | 被写/被读的对象（寄存器、结构、文件、表项） |
| `writer` | ✅ | 写入者函数/组件；未知 `○` |
| `reader` | ✅ | 读取者函数/组件；未知 `○` |
| `condition` | ◇ | 门控/模式/时序 |
| `evidence` | ✅ | 文件偏移/反汇编行/实测命令 |
| `confidence` | ✅ | `◆/◇/○` |

硬规则：
- 不允许只写 `writer=app`；必须是函数地址/组件/具体对象。
- 同一 rid 允许多条关系（例如一个表项被多个消费者读）。
- 无法给出 reader 时，`reader=○` 并在 `evidence` 写“待验证点”，不得编造。
- `confidence` 只能是 `◆/◇/○`；合成关系若一半直证一半推断，取 `◇` 并在 condition/evidence 说明。

## 4. 证据分级的第二维

旧 `◆/◇/○` 继续保留，但新增 `evidence_kind` 后，建议读法：

| confidence | evidence_kind | 含义 |
|---|---|---|
| ◆ | `static_bytes` | 字节/结构直读，可回文件偏移 |
| ◆ | `static_disasm` | 指令直读，可回函数/地址 |
| ◆ | `live_read` | 真机只读采样，有会话/地址/值 |
| ◆ | `file_sample` | 真实文件/容器解析 |
| ◇ | `inference` | 多源自洽但缺一项直接观测 |
| ○ | 任意 | 已尝试未闭环；必须写缺什么观测 |

> 这比旧包“把 live/static 写进 layer”更可审计，也避免把“模拟器观测”误当“真机实测”。

## 5. 最小校验（每个域必须跑）

```bash
python3 qa.py
# 必须检查：
# 1) 18 列顺序/无空 meaning/evidence/confidence
# 2) rid 全局唯一（对 master_rows + 本次合并）
# 3) workflow 17 枚举、lane/layer 枚举
# 4) 有地址行必须能回 component/file；flow 行 tags 含 flow
# 5) relations.csv 的 rid 必须存在于 deep_rows.csv
# 6) 不出现密钥本体/序列号/公网 IP/口令
```

## 6. 旧表处置

- `05_数据/master_rows.csv`：**不动**，保留 20,063 行为历史基线；
- 新数据：`05_数据/deep_rows.csv`（18 列兼容）+ `05_数据/deep_rows_v2.csv`（24 列）+ `05_数据/relations.csv`；
- 合并视图：`02_总表/S5M2X_V27_字节级总表.xlsx` 的 `深挖-*` 表（2026-12-14 已并入单一总表）；不回写旧表；
- 任何“旧结论被推翻”不直接改旧行，统一进 `corrections.csv` 与第 118 章，保留可追溯性。
