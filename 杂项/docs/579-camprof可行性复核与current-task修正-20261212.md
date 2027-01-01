# 579 — camprof 可行性复核、current-task 地址修正与落地门禁

> **完整定稿**：本报告的结论已并入 [580 camprof 完整技术方案与可行性定稿](580-camprof完整技术方案与可行性定稿-20261212.md)；本文件保留为复核过程与证据索引。
> 2026-12-12 / 对象：[578 camprof 方案](578-相机CPU内存采样工具-camprof方案-20261212.md)
> 目的：回答“方案是否可行、哪些地方必须完善”，并给出可执行的修正与验收门禁
> 口径：◆ = 本次从代码/日志重算，可复现；◇ = 推断；○ = 未验证
> 合规：未接触相机、未写 NAND/固件；模拟器使用 pristine NAND + `-snapshot`；不含密钥/序列号/服务器凭据
> 关联：[577 任务/核映射](577-线程任务绑核与CPU占用率-20261212.md)、[248 TCB 实测](248-508个TCB的真机实测数据.md)、[215 RTOS 观测](215-模拟器帧中断与RTOS观测.md)、[212 观测边界](212-RTOS观测方案.md)

---

## ① 最终判断

**camprof 值得继续做，但 578 当前版本不能直接冻结日志格式，也不能直接进入真机 Phase 2。**

| 部分 | 复核结论 | 现在能否继续 |
|---|---|---|
| 主机 CLI / JSONL / 场景标记 / 导出 | 架构合理 | ✅ 可做，但先修 schema 与指标口径 |
| Linux `/proc` 线程计数 | **方法成立**；当前 shell demo 高干扰且漏算短命进程 | ✅ 改成无 fork 的 C agent 后做 |
| 模拟器 RTOS“精确 CPU%” | **撤回**：监听的 A 是 scheduled/next，不是 active/current；解析器还混用了不同 vCPU 的计数器 | ⚠️ 必须先改地址与归属算法 |
| 模拟器指令份额 | 可作为“工作量”指标，但不能等同墙钟 busy%；idle 含 WFI，TB 计数也有量化误差 | ⚠️ 改名并单独列指标 |
| 真机 Linux 只读采样 | 技术上可设计 | ⏸ 当前项目规则要求真机暂缓 |
| 真机 RTOS `/dev/mem` 采样 | 取决于 B 地址、只读映射和 cache 新鲜度门禁；未通过前不能承诺 | ⏸ 待真机暂缓解除后做门禁 |
| 真机 RTOS 精确计数器 | 改 program#0，触碰不可恢复红线 | ⛔ 不进入 MVP，维持单独立项 |

**一句话：方向可行；578 的 Phase 1 RTOS 数值和“ground truth”说法不可用，Linux demo 也不能当低干扰基线。先完成模拟器整改，再谈真机。**

---

## ② 复核范围与原始证据

### 2.1 本次实际检查的内容

- 578 正文、`578-data/schema.json`、手写示例与 Phase 1 实测 JSONL/CSV；
- `work/cpuaff/prof_plugin.c`、`parse_plugin.py`、`camprof_emu.py`；
- 服务器上的原始 `task_switch.log`（727,666 行，含注释尾行）；
- `work/emuirq/rtos_x27.bin` 中 current-task 相关字面量与调度/异常代码；
- 历史报告 212 / 215 / 221 / 236-b / 248 / 577 的地址、WFI、TCB 与采样边界。

### 2.2 复核时原始文件指纹

| 文件 | SHA-256 |
|---|---|
| 578 原方案 | `c6df32fb33d39ee71de0391d19c55eca3a8dbf1017455cb8d7757d09c05724e5` |
| 原 `prof_plugin.c` | `a4a5f3c9b49e5835261c93090600fecfd3b50c177dadaa5e11c798fc4d1be05f` |
| 原 `parse_plugin.py` | `7844f3e47b6cd2c559ab7fa755cc9f0b261500a729f26143d8caec18a54edebd` |
| 原 `camprof_emu.py` | `cd7f6107da8e832275516e1264985f1a17bad51c26cffc1820ee65a62fbc980b` |
| 原 Phase 1 `rtos_core.jsonl` | `b2e8263961a756111a563632a0c207cd42423563b638cc463085c14ff7f29187` |
| 原始 A `task_switch.log` | `3781fc30e29a7affc0761707f104ac29be45fdc446ce0353f1f3b9c9e091f2fe` |

本次不修改上述原插件/解析器/采集脚本；单变量对照使用新增文件，原始日志不覆盖。

---

## ③ 必须先修的三条 P0 问题

### 3.1 P0-A：578 监听的 A 不是 active/current，B 才是

定义：

- **A** = `0x1_17D2A638`（PA `0x4_17D2A638`），578 原插件监听地址；
- **B** = `0x1_17D295A0`（PA `0x4_17D295A0`），本轮从调度/异常代码定位。

静态代码链（完整反汇编见 static-current-array.md）：

1. `0x10F959FB8–0x10F959FC4`：按 MPIDR aff0 读取 **A[core]**；
2. `0x10F982D48–0x10F982D50`：再次把 **A[core]** 读入 x20；
3. `0x10F982D64–0x10F982D6C`：把 x20 写入 **B[core]**，随后返回该 TCB 恢复执行；
4. `0x10F959E94–0x10F959E9C`：异常入口从 **B[core]** 取当前 TCB；
5. `0x10F959F1C–0x10F959F2C`：再从 **B[core]** 取当前 TCB，并把 SP 保存到 TCB `+0x120`。

因此：

- A 是 **scheduled/next 侧**；
- B 是 **active/current 侧**；
- 215 / 221 / 236-b / 443 / 577 中把 A 直接称作“当前任务数组”的措辞需要降级为“调度/next 数组”；其静态任务表与亲和掩码结论不受影响，但基于 A 的“正在运行”解释不能当作严格 active 证据。

这也解释了原 A 日志为什么出现“一个写入 vCPU 连续更新三个槽”的形态：调度选择可以更新多个核的 next，而不是每个核在激活自己任务时写 current。

### 3.2 P0-B：原解析器混用不同 vCPU 的指令计数器

原日志列为：

```text
host_ns insn_count vcpu core ptr tid name stack_top sp
```

`insn_count` 是**写入者 vCPU 的局部计数器**，但 `parse_plugin.py` 按 `core` 分组、按 `insn` 排序并差分，且忽略 `vcpu`。原始日志在 `phase1-demo2` 使用的窗口内：

| 检查项 | 原 A 日志结果 |
|---|---:|
| 每核行数 | **99,643 / 99,643 / 99,643** |
| 每核写入 vCPU 分布 | 三核完全相同 |
| 相邻行写入 vCPU 改变 | **53.1%** |
| 相邻 `insn` 差为负 | **26,549 / 99,642 = 26.6%** |
| 三核解析分母 `runtime_insns` | **全部 1,434,910,144** |

负差被 `if d > 0` 静默丢弃；保留的正差里又包含跨 vCPU 计数器跳变。三核同分母不是“每核恰好执行同样多指令”，而是同一组写入者计数器序列被复用了三次。

所以 578 §3.2、§⑦、§⑬ 中的以下说法全部撤回：

- “每任务精确指令份额”；
- “每核任务份额之和 100% ⇒ 校验通过”；
- “CPU0/1/2 = 97.57/28.34/21.10% 是 exact busy”；
- “该结果可作真机采样误差的 ground truth”。

“每核份额和 100%”只是同一分母下的构造性自洽，不是独立验证。

### 3.3 P0-C：指令份额、host 时间、真机 busy% 是三种指标，不能混叫 CPU%

历史报告已经给出两条硬边界：

- 212 §6.3：**TCG 时序 ≠ 真机时序**，不能用模拟器测真实 CPU 占用率；
- 215 §5.3/附录 B：idle 循环含 **WFI**。

因此：

1. vCPU 没有执行 TB 的 WFI 时间不会进入指令计数；`1 - idle_insn_share` 不是墙钟 `busy%`。
2. TB exec callback 在 TB 入口累计整个 TB 的指令数；异常/中断导致 TB 提前退出时会多记，不能笼统声称“精确、误差最多一个 TB”。
3. `host_ns` 差分包含 TCG 调度、宿主机负载和插件开销，也不是 guest/真机时间。
4. 真机 `/dev/mem` 采样是 Linux `CLOCK_MONOTONIC` 下的时间估计；它与模拟器指令份额只能做方法学对照，不能直接量化真机硬件误差。

**上一轮复核中用 A 的 `host_ns` 重算出的 90.92/30.60/17.30% 也只能用于证明“原结果随算法改变”，不能当作新的正确基线**：A 本身还是 next，host 时间也不是 guest CPU 时间。本报告不再把该组数称为“修正后的 CPU 占用率”。

---

## ④ B 地址单变量运行期对照

### 4.1 改动与判据

完整改动单：pre-change-checklist.md。

只做一个 guest 观测变量：

- 原 A VA/PA 与槽偏移 → 新 B VA/PA 与槽偏移；
- QEMU、机器模型 env、kernel/DTB/rootfs、TB 计数和 TCB 读取逻辑保持不变；
- 新插件 `work/cpuaff/prof_current_plugin.c`，新运行器 `camprof_current.py`；原文件和原日志不动；
- 稳态判据：`vcpu == core + 1`、跨 vCPU 区间/负差接近 0、TCB/TID/名字自洽；否则不接受“换 B 即可”的结论。

新增文件指纹：

| 文件 | SHA-256 |
|---|---|
| `prof_current_plugin.c` | `33a07b9f3bfae2ecc4bb113a87bc4f89a68451fe65cafcbeb29d938fc7492056` |
| `prof_current.so` | `6318f1c1e89c78b3f2bce7f84119e3cdc7cad9336dccbfb9264c94cf517323ff` |
| `camprof_current.py` | `826b50fbda5aec80015d7710a616f504b7fcd60024b37f8e0a407acd01605462` |

### 4.2 实测结果

运行：`current-b1`，统一 QEMU `6da54c30…`；插件原始日志 `current_switch.log`（约 26 MiB，459,418 hits），审计窗口为 t1=`257401153025786`、t2=`257447371914701`（host 46.2189 s）。原始日志 SHA-256 `f482f16218a36e895f6b0d1d11c227f21420763dd26365def167c6ff6ac47752`；完整结果见 current_audit.json。

**属主与计数器检查（◆，窗口内 94,582 行）：**

| 物理 RTOS 核 | 期望写入 vCPU | 行数 | 实际写入者 | 错位 | 跨 vCPU 区间 | 负 insn 差 | 各自 insn 跨度 |
|---|---:|---:|---|---:|---:|---:|---:|
| CPU0 | 1 | 39,784 | 仅 vCPU1 | **0** | **0** | **0** | 750,860,281 |
| CPU1 | 2 | 27,216 | 仅 vCPU2 | **0** | **0** | **0** | 243,706,354 |
| CPU2 | 3 | 27,582 | 仅 vCPU3 | **0** | **0** | **0** | 237,036,764 |

- 三核 insn 跨度**不再相同**；原 A 日志的“三核同分母”消失。
- 窗口内 94,582 行全部为有效 TCB，无 NULL 行；TID/名字/栈字段可解析。
- 同一 TID 重复写占比分别为 0.51% / 0.07% / 0.04%；计算“切换次数”时仍需去重，不能直接拿日志行数。
- 结论：**B 在本模拟器配置下通过 active/current 的运行期判据（◆）**。A→B 不是猜地址，而是静态调度链与运行期属主共同闭环。

**B 的指令份额与 host 事件时间份额（同一窗口）：**

| 核 | idle TB 指令份额 | 非 idle TB 指令份额 | idle host 事件时间 | 非 idle host 事件时间 |
|---|---:|---:|---:|---:|
| CPU0 | 3.74% | **96.26%** | 10.68% | **89.32%** |
| CPU1 | 5.84% | **94.16%** | 70.55% | **29.45%** |
| CPU2 | 4.34% | **95.66%** | 83.64% | **16.36%** |

这组对照非常有价值：

1. B 已解决写入者/计数器归属问题，因此左两列可作为 **TB 量化后的指令工作量份额**（仍不是逐指令精确计数）。
2. CPU1/2 的 idle 任务占指令很少，但占 host 事件时间 70.55%/83.64%，与 215 的 **WFI idle** 完全吻合：vCPU halted 时没有 TB 指令可计。
3. 所以即使换到正确的 B，**也不能把 `1 - idle_insn_share` 叫 busy%**。三核“非 idle 指令份额”都约 94–96%，显然不能代表三核墙钟占用。
4. host 事件时间列可用于本模拟器内的相对任务画像，但仍包含 TCG/插件/宿主机影响，**不能外推真机**。

B 的 host 事件时间主要任务（仅作模拟器内诊断，不作真机基线）：

| 核 | 主要任务及份额 |
|---|---|
| CPU0 | `TSK1042` 36.53%、`TSK1019` 18.98%、`TSK1043` 13.40%、idle 10.68% |
| CPU1 | idle 70.55%、`TSK2055` 13.91%、`VIFPVL0` 7.16%、`VIFPVY0` 3.03% |
| CPU2 | idle 83.64%、`PERTI02` 3.66%、`TSK4304` 3.63%、`PERTI00` 1.84% |

> 本次仍沿用原运行器的 Linux 两次 shell 快照，故 Linux busy 39.632% 仍有同样的测量干扰；本实验只验收 RTOS B 地址与归属，不把整次运行封为正式基线。正式基线需按 §⑧ 做 3 次重复、同窗和无 fork 采集。

复现：服务器 `~/cpuaff/camprof_current.py current-b1`；审计脚本 check_switch_log.py。本地已取回 `meta.json`、`current_audit.json`、Linux/RTOS 汇总到 current-b1/README.md。

---

## ⑤ Linux 侧：字段可用，但当前 demo 不是完整/低干扰基线

### 5.1 仍然成立的部分

- `/proc/<pid>/task/<tid>/sched` 的 `se.sum_exec_runtime` 存在；
- 对**两次快照都存活的线程**，该字段是比 `utime+stime` tick 差分更直接的内核运行时间计数器；
- `/proc/stat`、`/proc/meminfo`、`smaps_rollup` 的 Linux 侧路线合理。

但“计数器分辨率为 µs”不等于“整段窗口和所有线程都精确”。

### 5.2 当前 shell demo 的覆盖缺口

`camprof_emu.py` 每次快照对每个线程执行 `cat + grep + awk`：

- 59 线程 × 3 = **177 个外部命令/快照**；两次约 354 个；
- 第二次快照只保留仍存活的 59 个线程，短命 `cat/grep/awk` 子进程无法差分；
- `/proc/stat` 给出窗口 busy **13.436 s**；存活线程运行时间增量合计只有 **2.641 s = 19.66%**；其余 **10.795 s** 未被归属。

所以：

- `sh 4.832%` 只是父 shell，不包含全部子进程；
- 当前表格不是完整系统 CPU 分解；
- 577 的 sleep-only 0.79% 比这份 40.096% demo 更接近无干扰空闲状态，但仍只是 `/proc/stat` 总量口径。

### 5.3 正式 agent 必须补的机制

1. 单进程 C 读取，不在采样循环里 fork/exec；
2. 保存每线程实际读取时间，不用一个总 uptime 近似所有线程窗口；
3. 用 `boot_id + pid + tid + starttime` 防 PID/TID 复用；
4. 线程只出现在一次快照时记 `born/died/unattributed`，不能静默丢弃；
5. 输出 `thread_coverage_pct` 与 `unattributed_runtime_ms`，并与 `/proc/stat` 差分对账；
6. 若必须覆盖已退出线程，再评估 taskstats/tracepoint；MVP 不承诺“存活线程 = 系统全部”。

---

## ⑥ 数据契约与实现细节复核

### 6.1 实测 JSONL 不符合自己的 schema

按 `schema.json` 的 base required、`oneOf` 和 `top[]` required 做缺字段检查：

| 文件 | 行数 | 缺字段错误 |
|---|---:|---:|
| 手写 `sample_session.jsonl` | 12 | 0 |
| Phase 1 `rtos_core.jsonl` | 3 | **26** |
| Phase 1 `rtos_task.jsonl` | 64 | **64** |
| 旧 demo `rtos_core.jsonl` | 3 | 26 |
| 旧 demo `rtos_task.jsonl` | 56 | 56 |

原因是：实测行缺 `mono_ns`，`rtos_core.top[]` 又缺 `name`。手写示例能过，实际产物不能过。详见 schema-check.txt。

**验收必须验证真实采集输出，不能只验证手写示例。**

### 6.2 TCB 全池基址、VA→PA 与映射大小

当前任务可指向 TID1/2，不能只从 TID3 的 `0x4_17D7D2B0` 开始验证/映射：

| 项 | 值 |
|---|---|
| 全池 TID1 基址 | VA `0x1_17D7D010` / PA `0x4_17D7D010` |
| TID3 基址 | VA `0x1_17D7D2B0` / PA `0x4_17D7D2B0`（正好相差 2×0x150） |
| 槽数/步长 | 510 × 0x150 |
| 全池字节数 | 171,360 B = `0x29D60` |
| 页映射 | 从 `0x4_17D7D000` 起 **`0x2A000`（42 页）即可覆盖全池** |
| 数组中的 TCB 指针 | 是 RTOS VA；真机 `/dev/mem` 读取前必须 `PA = VA + 0x3_00000000` |

**更正上一轮复核自己的估算**：上一轮曾写“需 `0x2B000`/43 页”，核算后应为 **`0x2A000`/42 页**；578 的“约 `0x2A000`”数值本身没错，缺的是 TID1/2 全池基址和 VA→PA 规则。

### 6.3 栈水位与任务状态不能过度命名

- `+0x120` 是异常保存时的 **saved SP**，不是运行中实时 SP；
- `stack_top - saved_SP` 只能形成**换出点用量下界**，不是高水位；
- 字段建议改名 `stack_used_switchout_max`，禁止直接叫 `stack_high_water`；
- 248 已证明 `+0x20` 只有两种值，更像创建属性；578 示例的 `state:"ready"` 没有字段依据。MVP 只给 `current`/`last_seen`，不给 ready/running/waiting，除非另行定位状态机字段。

### 6.4 采样窗口、NULL 与计数器异常

- 当前 `meta.json`：Linux uptime 窗口 33.51 s，RTOS host 窗口 47.06 s；`camprof_emu.py` 把 t2 取在 `@@S2E@@`，应将 RTOS 窗口终点改到 `@@S2@@`，或记录每线程/每任务独立窗口；
- `parse_plugin.py` 不能再按 `insn` 跨 vCPU 排序；应使用日志序列/`host_ns`，并先检查 vCPU 属主；
- `ptr==0 || tid==0` 不能简单删除：NULL 表示 unknown/dispatch 区间，必须单独计数，否则区间会被并给相邻任务；
- 负差、跨 vCPU 区间、重复写、丢行必须显式输出，不能用 `max(0, …)`/`if d>0` 隐藏；
- 删除解析器中的重复 `runtime_insns` 键和无效死循环代码，保留一个明确实现。

### 6.5 全量 JSONL 的带宽与缓冲不匹配

按手写示例的紧凑 JSON 长度估算：59 Linux 线程 + 16 进程 + 64 RTOS 任务 + 其它记录，1 Hz 全量约 **28.8 KB/s**：

- 115200 baud 约 11.52 KB/s，不可行；
- 64 KiB 环形缓冲只能覆盖约 **2.27 s**，低于 10 s 看门狗；
- USB-C CDC 可能足够，但必须实测，不能默认等同于“串口肯定够”。

默认只输出 top-N、超阈值任务和变化线程；全量线程降低频率或写主机侧原始流。心跳必须带实际 `dropped_bytes/lines`。

---

## ⑦ 修订后的指标契约（v2 建议）

| 字段/指标 | 含义 | 能否叫 CPU busy |
|---|---|---|
| `linux_thread_runtime_pct` | 存活线程 `se.sum_exec_runtime` 的实际读取窗口差分 | 可称线程运行时间占比；附 coverage |
| `rtos_active_tb_insn_share_pct` | B active 数组 + TB 入口计数的任务指令份额 | **否**；TB 量化、WFI、TCG 边界 |
| `rtos_active_insn_share_pct` | B active + 每指令 exec callback 的任务指令份额 | **否**；是精确工作量，不是时间 |
| `rtos_active_host_event_time_pct` | B 激活事件间的 host 墙钟份额 | **否**；只作诊断 |
| `rtos_active_sample_pct` | 真机固定率采样 B，非 idle 样本/有效样本 | 可称采样 busy 估计；附样本数/置信区间 |
| `unknown_pct` | NULL、无效 TCB、读失败、计数器异常占比 | 必须单列，不能并入 idle |
| `stack_used_switchout_max` | 换出点栈用量最大值 | 下界，不是高水位 |

每条记录还应带：`method`、`time_base`、`window_start_ns/window_end_ns`、`samples`、`dropped`、`coverage`。模拟器批量结果不能只靠一个无窗口的 `runtime_insns`。

---

## ⑧ 修订后的实施门禁

### G0 — 文档与指标冻结（现在）

- [ ] 578 顶部加勘误指针，撤回 A/精确/ground truth 三类表述；
- [ ] 冻结 v2 指标命名，不再把指令份额写成 CPU busy；
- [ ] 用真实产物跑 schema 回归，0 缺字段错误。

### G1 — 模拟器 profiler 验收（现在唯一允许推进的采集线）

- [x] B 地址单变量对照通过属主/负差/TCB 自洽判据（`current-b1`，见 §④）；
- [ ] 同一固件同一场景独立运行 ≥3 次；结果带中位数与离散度；
- [ ] TB 指令份额与 host 事件时间份额并列输出，只作交叉诊断；
- [ ] Linux 改为无 fork 采集，输出 coverage/unattributed；
- [ ] Linux/RTOS 使用同一显式窗口；
- [ ] 做无插件/原插件/B 插件的观察开销对照，记录 guest uptime 与 host wall；
- [ ] manifest 固定 QEMU、源文件、`.so`、解析器、输入镜像、原始日志的 SHA。

### G2 — 真机只读门禁（**当前暂缓，待用户明确解除**）

1. 先确认真机操作许可；当前“先等模拟器、真机只读取证暂缓”的项目决定优先于本方案。
2. 只读检查 `/dev/mem`、`STRICT_DEVMEM`、`/proc/iomem`、`/proc/cmdline`、`/tmp` 可写/可执行和 USB-C 吞吐。
3. `O_RDONLY|O_CLOEXEC`、`mmap(PROT_READ)`；白名单只含 B 数组页和 TCB 全池页；不写、不清 cache、不刷机。
4. 同时读 A/B，验证 B 的 TID/名字/全池边界、VA→PA 和变化；A 只作 next 对照。
5. 连续 10 s + 菜单/取景两种状态检查新鲜度；静态不变或指针无效即停止，不能“猜一个地址继续”。
6. 门禁失败则不投入真机 RTOS agent；0x5C 在 248 的采集速率只有约 236.6 B/s，不能作为高频兜底。

### G3 — 真机 MVP（G2 全过后）

- 默认 200–500 Hz 起步，实测 agent 自身开销后再考虑 1–2 kHz；
- 只读 5 分钟 → 10 分钟 → 5 场景逐级扩大；
- 输出采样数、lag、dropped、unknown、coverage；
- agent 为用户态进程，kill 即回滚；不写 NAND、不改 RTOS、不改内核。

Phase 3 保持原结论：只有“真机每任务精确时间”成为硬需求且具备第二机身/编程器时再单独立项。

---

## ⑨ 验收标准修订

| 项 | 578 原口径 | 修订后 |
|---|---|---|
| RTOS 模拟器数值 | “精确指令份额、每核和 100%” | 先验 B 属主与计数器单调；负差/跨 vCPU 不得静默丢弃；指令份额与 busy 分开 |
| Linux 线程 | “59 线程精确” | 存活线程计数器有效，但必须有覆盖率、实际窗口和未归属量 |
| JSONL | “100% 可解析” | **真实产物 schema 0 错误**，不是只验手写示例 |
| 栈 | “精确-ish 水位” | `stack_used_switchout_max`，明确为换出点下界 |
| 窗口 | “33.5 s 对照” | Linux/RTOS 显式同窗，或分别标窗口不得直接对比 |
| 开销 | “目标 <2%” | 无插件/有插件 A/B 实测；分别记录 host  slowdown 与 guest busy 扰动 |
| 真机 | Phase 1 后直接 Phase 2 | 当前真机暂缓；解除后仍须 G2 门禁 |
| 真机误差 | “模拟器精确值可量化真机采样误差” | 只能评估算法/采样方法；真机误差需真机独立参照，TCG 不是 ground truth |

---

## ⑩ 建议落地顺序

1. **先合入本报告的勘误与指标口径**，停止引用 578 的原 RTOS 数值。
2. **B 单变量复核已通过（1 次）**；再把 B 版整理成 `prof_plugin_v2.c` 和新的解析器，不在原解析器上继续堆条件，并补足 3 次独立回归。
3. 解析器 v2：时间顺序、vCPU 属主检查、NULL/unknown、异常计数、真实 schema、manifest、3 次重复。
4. Linux 无 fork C 采集原型先出 1 Hz 存活线程 + coverage，再与 577 的 sleep-only 总量对照。
5. 模拟器验收未过之前，不冻结“ground truth”，不启动真机 Phase 2；真机暂缓解除后也只先做 G2 只读门禁。

工期只能在 G1/G2 结果后重新估算；578 的 Phase 2 “6–9 人日”应视为**门禁全过后的开发量**，不包含 cache/部署失败导致的路线更换。

---

## ⑪ 产物与复现

| 文件 | 内容 |
|---|---|
| pre-change-checklist.md | 历史结论、机制模型、唯一改动、判据、回滚 |
| static-current-array.md | A/B 数组的静态反汇编与字面量证据 |
| schema-check.txt | 手写示例与实测 JSONL 的契约差异 |
| linux-coverage.txt | Linux 存活线程覆盖、窗口与带宽复算 |
| check_switch_log.py | 不混 vCPU 计数器的日志审查脚本 |
| `work/cpuaff/prof_current_plugin.c` | 新增 B 地址单变量插件；原插件未改 |
| `work/cpuaff/camprof_current.py` | 新增独立运行器；原运行器未改 |

> 本报告是本地分析文档；未执行公开发布流程。若后续进入 `docs/`，须按项目清单重新做脱敏、链接和 README 同步。

---

## ⑫ 一句话收束

**camprof 的可行路线不是“在原 A 日志上修一个百分比”，而是：改用 B active 数组、按属主 vCPU 归属、把指令份额与时间占用分开、用真实产物过 schema，再等真机许可做只读新鲜度门禁。完成这些之前，578 的 RTOS 精确数值和 ground truth 说法一律停用。**
