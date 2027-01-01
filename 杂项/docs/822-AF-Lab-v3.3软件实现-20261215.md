# 822 · AF Lab v3.3 软件实现：身份线索、门控保持与可靠度

> 日期：2026-12-15。对象：`work/af-tracker-v3` 离线追焦软件。只读离线仿真，**未连接相机、未写 NAND、未刷固件**。
> 前置：[821 索尼/尼康对焦逻辑对比与 S5M2X 借鉴](821-索尼尼康AF逻辑对比与S5M2X借鉴-20261215.md)（“先补身份/多候选，再谈保持”）。
> 证据分级：**◆** 代码/测试直证｜**◇** 机制推断｜**○** 未验证。

---

## 0　一页纸

按 821 的 P0 结论，先把软件写出来：**AF Lab v3.3** 在保持原 v3.2 兼容的前提下，加入 Sony/Nikon 启发的最小可用实现：

| 能力 | 实现 | 对应来源 |
|---|---|---|
| 身份/外观通道 | 候选框可选 `look` 标记；不匹配时拒绝关联；缺帧短暂时保持最近身份 | Sony faceID/priority、Nikon SubjectSelect/3D 身份线索（软件占位） |
| 身份门控保持 | 只有当前身份明确才启用“遮挡响应/滞后”；无 `look` 退回 v3.2 选择 | Sony top/PreTop 保持、Nikon `BlockedShotAfResponse 1–5` |
| 遮挡响应档位 | UI 1–5，映射 `switchHold = blocked-1` | Nikon `Blocked shot AF response` |
| 可靠度/锁定计数 | 连续可靠匹配帧 `lockCount`；残差 < 0.85 且强观测才累加 | Sony `num_reliable/num_lockon` 思路 |
| 场景与界面 | 新增“身份交叉”“遮挡与身份”场景；AF-Lab-v3.3.html 控件与 CSV 字段 | 本软件 |

**结果**：

| 场景 | 身份 + 门控保持 | 无身份 + 保持（危险路径） | 无身份、无保持（v3.2 式） |
|---|---:|---:|---:|
| 身份交叉 p95 / 错跟帧 | **4.31 / 0** | 625.41 / 59.30 | 35.43 / 3.10 |
| 遮挡与身份 p95 / 错跟帧 | **4.76 / 0.47** | 32.38 / 30.07 | 45.54 / 40.23 |

原有回归全部通过：`test.js` 36 序列 12636 帧、`test-camera.js` 20 个 AI 序列、`test-v32.js` 800 条序列、`test-v33.js` 策略对照。单页已用本地 Edge 无头加载（默认“机内 AI · 移动遮挡”场景）验证渲染与控件正常，状态行显示锁定计数。**无相机，未做真机验证。**

---

## 1　软件结构

新增/修改文件：

| 文件 | 作用 |
|---|---|
| [engine.js](../projects/af-tracker-v3/engine.js) | 新增 `look` 关联、`identityGate`/`useIdentity`、`blocked`、`lockCount` 输出 |
| [identity.js](../projects/af-tracker-v3/identity.js) | 两个合成身份场景：`身份交叉`、`遮挡与身份` |
| [test-v33-id.js](../projects/af-tracker-v3/test-v33-id.js) | 身份、门控、遮挡响应、无 look 回退测试 |
| [v33-id-results.csv](../projects/af-tracker-v3/v33-id-results.csv) | 本报告结果原始行 |
| [view.html](../projects/af-tracker-v3/view.html)、[ui.js](../projects/af-tracker-v3/ui.js)、[build.js](../projects/af-tracker-v3/build.js) | 增加身份/遮挡控件、身份场景与 CSV 字段，构建 v3.3 单页 |
| [AF-Lab-v3.3.html](../projects/af-tracker-v3/AF-Lab-v3.3.html) | 可直接打开的软件（50 KB）；旧 v3.2 单页保留 |
| [V33-README.md](../projects/af-tracker-v3/V33-README.md) | 软件使用说明 |

### 1.1 数据模型

原有 `boxes[]` 增加可选 `look`（1–64 字符字符串或安全整数；缺省/null 表示无身份）：

```json
{"x":120,"y":360,"w":120,"h":214,"score":85,"kind":"person","look":"A"}
```

真实 0x204 发布块没有此字段；它是留给 PFID/ATR/外观跟踪的接口位，本软件用合成 `look` 验证逻辑。`truth`/`distractors` 评分字段不变。

### 1.2 关联与身份

- `affinity(p, b, useIdentity)` 在原有 `kind/位置/IOU/尺寸/分数` 代价外：仅当双方都有 `look` 且不同时返回 `Infinity`；任一方缺省时按原几何代价。
- 轨迹使用**最近已知身份**：当前帧候选缺 `look` 时沿用上一帧 `last.look`；避免身份线索短暂缺失就立即丢失。
- `useIdentity=false` 可用于对照“无身份线”的旧行为；`identityGate=true` 时，没有已知身份就不允许保持/滞后。

### 1.3 门控保持与可靠度

- `blocked` 1–5 → `switchHold=blocked-1`（1 快切，5 延迟切）；`switchHold=0` 关闭。
- `identityGate=true` 时，只有 `last.look` 存在且当前候选中有同 `look` 的框，才应用保持；否则保持不生效，退回 v3.2 选择。
- 每帧输出 `identity`（当前身份）与 `lockCount`（连续强观测且与预测残差 < 0.85 的帧数）；UI 状态行显示，CSV 末尾增加 `identity, lock_count`。`lockCount` 仅诊断，不改变主选择。

### 1.4 场景

`identity.js` 生成两个 30 Hz 6 秒序列：

- **身份交叉**：0–600 ms 只出现 A（`look=A`）；600 ms 后 B（`look=B`）出现并与 A 交叉；A 的分数略低于 B，专门制造“想切到 B”的诱惑。
- **遮挡与身份**：A（`look=A`）在 2000–2800 ms 被遮挡；B（`look=B`）在 A 附近出现并向右移开；2800 ms 后 A 恢复。

---

## 2　验证结果

运行：`node test-v33-id.js`（30 seeds/场景，均值；原始行见 `v33-id-results.csv`）：

| 场景 / 策略 | p95 | 无输出帧 | 错跟帧（可见） | 错跟帧（含遮挡，`wrongFrames`） | 焦点峰值 |
|---|---:|---:|---:|---:|---:|
| 身份交叉 · 身份+blocked3 | **4.31** | 2 | 0 | **0** | 11.26 |
| 身份交叉 · 身份+blocked0 | 4.31 | 2 | 0 | 0 | 11.26 |
| 身份交叉 · 无身份+blocked3 | **625.41** | 2 | 56.00 | **59.30** | 11.54 |
| 身份交叉 · v3.2 式（无身份、无保持） | 35.43 | 2 | 2.80 | 3.10 | 11.48 |
| 遮挡与身份 · 身份+blocked3 | **4.76** | 18 | 0 | **0.47** | 6.91 |
| 遮挡与身份 · 身份+blocked0 | 4.76 | 18 | 0 | 0.47 | 6.91 |
| 遮挡与身份 · 无身份+blocked3 | 32.38 | 2 | 0 | **30.07** | 23.97 |
| 遮挡与身份 · v3.2 式（无身份、无保持） | 45.54 | 2 | 2.43 | **40.23** | 59.88 |

> 遮挡场景的 `wrongFrames=0.47` 是 30 seeds 平均：个别 seed 在 A 恢复瞬间有 1–2 帧落在 B 框内；`p95` 用可见且有点的帧计算，因此仍为 4.76。

判读：

1. **身份是决定性的**：身份交叉中，无身份 + 保持把 p95 从 identity 的 4.31 拉到 625.41、错跟 59.30 帧；开身份后 0 帧错跟。
2. **身份门控让保持变安全**：同样打开 `blocked=3`，有身份时结果与 `blocked=0` 一致（4.31/4.76），不再出现“位置保持错锁”。`blocked` 1–5 在身份场景全部 0 错跟。
3. **遮挡场景**：身份线索让 B 出局，p95 4.76 / 错跟 0.47；无身份、无保持基线 p95 45.54 / 错跟 40.23；无身份 + 保持仍有 30.07 帧错跟，印证 821 的结论。
4. **兼容性**：8 个无 `look` 的标准场景在 `identityGate+blocked=3` 下与 v3.2 的 p95/wrong/missing 逐项相等（测试断言）；原有 `test.js`、`test-camera.js`、`test-v32.js`、`test-v33.js` 全部通过。
5. **输入校验**：`look` 超长（>64）或非字符串/安全整数会被 `validate` 拒绝；`null` 允许；`observations` 正确携带 `look`。

---

## 3　使用

### 3.1 浏览器

打开 [AF-Lab-v3.3.html](../projects/af-tracker-v3/AF-Lab-v3.3.html)：

1. 场景选“身份 · 身份交叉”或“身份 · 遮挡与身份”；
2. 保持“身份/外观线索”勾选，切换“遮挡响应档位”0–5；
3. 取消勾选可对照无身份行为（此时仍开档位会复现错锁）；
4. 导出 CSV 含 `identity, lock_count`。

详见 [V33-README.md](../projects/af-tracker-v3/V33-README.md)。

### 3.2 Node API

```js
const A = require('./engine'), S = require('./stability'), I = require('./identity');
const d = I.make(0, 30, 1);
const rows = A.run(d, {stabilizer: S, weak: true, identityGate: true, blocked: 3});
console.log(A.metrics(d, rows, 'v3'));
```

无身份数据继续使用旧接口，行为与 v3.2 一致：

```js
A.run(data, {hold:350, ttl:110, minScore:30, confirm:3});
```

### 3.3 复现

```bash
node work/af-tracker-v3/test.js
node work/af-tracker-v3/test-camera.js
node work/af-tracker-v3/test-v32.js
node work/af-tracker-v3/test-v33.js
node work/af-tracker-v3/test-v33-id.js
node work/af-tracker-v3/build.js
```

---

## 4　与索尼/尼康的对应与未做项

| 索尼/尼康机制 | v3.3 软件对应 | 状态 |
|---|---|---|
| Sony faceID / priority / `fc_alg_tracking`；Nikon SubjectSelect/3D | `look` + `affinity` 身份拒绝 + 最近已知身份保持 | **软件占位已实现**；真实 PFID/ATR/外观提取未接 |
| Sony top/PreTop 保持；Nikon `BlockedShotAfResponse 1–5` | `identityGate` + `blocked`/`switchHold` | **已实现**（仅身份存在时启用） |
| Sony `num_reliable`/`num_lockon` | `lockCount` 连续可靠计数（诊断） | **已实现基础版**；未用多候选统计做选择 |
| Sony 多候选 A/B + 每候选 min + 两套判据 | 未实现（需 `0x391E30` 内部或 `0x204` 多框） | **下一步 P2** |
| Nikon 测量任务解耦 / 3D KLT | 未实现 | 长期参考（36 评分 1.5/5） |

**本轮没写什么**：没有改机内 ARM64 模块（N1-B 仍为 968 B，保持不变）；没有从真实图像提取外观特征；没有接 `0x391E30` 内部 top-N；没有相机会话或 NAND 操作。

## 5　下一步

1. **P2 多候选**：在离线/Unicorn 从 `0x391E30` 内部（13×5 直方图/区域生长/包络）或 `0x204` AI 框提取 top-N 候选与可靠度，接入 v3.3 的选择层。
2. **真实身份**：核对 PFID/ATR 是否能提供 faceID/主体 ID；把 `look` 从合成标记换成真实输入。
3. **eep 对照**：`0x12F2`/`0x12F6`/`0x1310`/`0x1312` 做单变量，验证松下同树可达到的“滞回/最小格数”效果。
4. **相机/整机**：N1-B 真机包在 `work/af-native-s5x27/out-n1b/rampatch/`；相机接入后按 806 §5 三步判据执行；AF Lab v3.3 作为 A/B 的离线判读工具。

---

## 6　产物索引

| 文件 | 内容 |
|---|---|
| [821 索尼/尼康对比](821-索尼尼康AF逻辑对比与S5M2X借鉴-20261215.md) | 逻辑对比、固件证据与策略实验 |
| [822 本报告](822-AF-Lab-v3.3软件实现-20261215.md) | 软件实现与验证 |
| [AF-Lab-v3.3.html](../projects/af-tracker-v3/AF-Lab-v3.3.html) | v3.3 单页软件 |
| [V33-README.md](../projects/af-tracker-v3/V33-README.md) | 使用说明 |
| [identity.js](../projects/af-tracker-v3/identity.js) | 身份场景 |
| [test-v33-id.js](../projects/af-tracker-v3/test-v33-id.js) / [v33-id-results.csv](../projects/af-tracker-v3/v33-id-results.csv) | 测试与结果 |
| [engine.js](../projects/af-tracker-v3/engine.js) | 引擎（v3.3 选项默认关闭，兼容 v3.2） |

**合规**：未连接相机、未写 NAND、未改机身持久状态、未上传；报告不含密钥/口令/公网 IP/序列号。
