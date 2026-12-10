# 514 · Sony-AF v2 组合镜像：B2 v2.1 + B3 v2

> 对象：S5M2X V2.7 `compress_pr_app.bin` 36,160,000 B。
> 组合：**B2 v2.1**（点/主体中心 EMA，[499](499-B2v2-主体中心EMA.md)）+ **B3 v2**（PD 区画布映射，[498](498-B3v2-画布映射原型.md)）。
> 目的：给 x27/真机一个**同时含两层**的镜像/组件，避免“先 B2 再 B3”两次拼包。
> 日期：2026-12-09。**未上机、未碰相机、未写 NAND。**

---

## 0. 一页纸

| 项 | 值 |
|---|---|
| 组合 app（核心） | `drafts/combined/patchSonyAFv2_int_app.bin`（36,160,000 B，2 B3 seam） |
| 组合组件（核心） | `drafts/combined/06_compress_pr.SonyAFv2_int.bin`（16,777,216 B；LZ4 roundtrip OK） |
| 组合 full（可选） | `patchSonyAFv2_full_int_app.bin` / `06_compress_pr.SonyAFv2_full_int.bin`（3 B3 seam） |
| SHA-256 | 核心 app `af556ff8…aebd`；核心组件 `799546dc…c7a2`；full app `4772877c…6dc2`；full 组件 `cb33ce1c…7e6c` |
| 与原文差异 | **核心 1,196 B**（B2 384 + B3 812）；**full 1,199 B**（+ 第 3 seam 3 B 实际变化） |
| B2 v2.1 | cave `0x1B78..0x1CD0`（344 B）；seam `0x3952E0`（80 B） |
| B3 v2 | cave `0x1D20..0x2098`（888 B）；核心 seams `0x38A098`/`0x38A0E0`（各 4 B）；可选第 3 seam `0x388380`（4 B，task-13） |
| 重叠 | 无；B2 cave 尾 `0x1CD0` < B3 cave 头 `0x1D20` |
| H2 顺序 | B2 cave → B2 seam → B3 cave_a → B3 cave_b → B3 seams（核心）；`--with-seam3` 再加第 6 批 |
| H2 预算 | 核心 **≈37 会话 / ≈2540 帧 / 1 次上电**；加 seam3 约 +1 批（≈+1%，不新增 install） |
| 验证 | 组合 diff = B2/B3 并集；组件 roundtrip；B2 v2.1 9/9+真 0x395330 9/9、B3 v2 19/19+真 0x388100 5/5、第3 seam 6/6+ABI；**x27 核心/full 都 bootup done、PA 回读逐字节一致（[534](../af-research/docs/534-SonyAFv2-x27模拟器验证-20261210.md)）** |

---

## 1. 补丁图

```
file 0x1B78  B2 v2.1 cave 344 B ─┐
file 0x1CD0                      │ 不重叠
file 0x1D20  B3 v2 cave 888 B  ──┘
file 0x3952E0 B2 seam 80 B
file 0x38A098/0x38A0E0 B3 core seams 4+4 B
file 0x388380  B3 optional seam 4 B（full）
```

- B2 只写点/score，不碰 descriptor。
- B3 保存/恢复 descriptor rect0/count/shape，调 `0x388100`；不碰点。
- 执行顺序上 B3 seam 在 `0x38A0xx`、B2 seam 在 `0x3952E0`；两层独立，无共享写。

---

## 2. 构建/验证

```bash
.venv-mac/bin/python analysis/AI识别全景/drafts/combined/build_sonyaf_v2.py
```

校验（离线）：

```text
B2 diff 384 B; B3 diff 812 B; combined diff 1196 B = union
combined[i] == b2[i] if i in B2 diff else b3[i]
component 16,777,216 B; lz4 roundtrip == combined app
```

`build_sonyaf_v2.py` 还会断言：
- 原 app 在 B2/B3 cave 区间全零；
- B2 cave 尾 < B3 cave 头；
- 组件解压逐字节一致。

---

## 3. H2 上机（组合）

前置：服务模式 `04DA:2370`；**B3 A1/A2 只读 probe 先过**（`probe_b3v2_runtime.py --go`）；v4 桩可装。

```bash
.venv-mac/bin/python analysis/AI识别全景/drafts/combined/run_sonyaf_v2_ram.py --plan
.venv-mac/bin/python analysis/AI识别全景/drafts/combined/run_sonyaf_v2_ram.py --go --confirm-v2 --trigger video
# 效果闭环（先 probe P+0x92/status 6D/98/706 bit4（probe 已加），再单独 A/B）：
# 追加 --with-seam3
```

脚本按 5 批顺序：B2 cave → B2 seam → B3 cave_a → B3 cave_b → B3 seams；每批 `stage` 拆 desc/new/expect 三会话，`arm` 后提示触发，`wait/status` 校验 `DONE=0x5A5AA5A5 / STATUS=0 / APPLIED / SKIPPED=0`，再回读 cave/seam。

**判据**：

| 批 | APPLIED | 回读 |
|---|---:|---|
| B2 cave | 6 | `0x4_1CA37B78` 344 B |
| B2 seam | 2 | `0x4_1CDCB2E0` 80 B |
| B3 cave_a | 8 | `0x4_1CA37D20` 512 B |
| B3 cave_b | 6 | `0x4_1CA37F20` 376 B |
| B3 seams | 2 | `0x4_1CDC0098`/`E0` 各 4 B |

> 失败即停，不要继续写 seam；回滚：电源开关/拔电池（RAM only）。B3 seams 后立即离开服务模式。

---

## 3.1 上机 runbook/logcheck

完整上机顺序、probe 判读、第 3 seam 决策、失败矩阵见 [515-AFv2上机Runbook与日志判读.md](515-AFv2上机Runbook与日志判读.md)；日志用 `work/ctl/af_v2_logcheck.py` 自动判读。

## 4. 与单层镜像的关系

| 镜像 | 用途 |
|---|---|
| `14a/patchB2v2_int_app.bin` | 只 B2 v2.1；单层 A/B |
| `14b/patchB3v2_int_app.bin` | 只 B3 v2；单层 A/B |
| `combined/patchSonyAFv2_int_app.bin` | **B2+B3 组合**；x27/真机最终形态 |

- 建议顺序：先单层 B2 v2.1 A/B，再单层 B3 v2 A/B，最后组合。
- 组合镜像不改变单层 bytes；任何单层更新后重新跑 `build_sonyaf_v2.py`。

---

## 5. 未决 / 风险

| 项 | 状态 |
|---|---|
| B3 A1/A2（主体 rect/ai_w/h） | task-8 已证字段序/类型；运行期写者 ○，需 probe |
| B3 第三调用点 `0x388380` | **第一批不接；可选且已验证**：核心镜像只接 2 个 AF seam；full/`--with-seam3` 接主 PD 提交分支（task-13/15，4 B，cave 不改；Unicorn 6/6+ABI）。风险 R1（改提交闸门）/R2（descriptor save/restore 无锁）；task-16 证 AF 帧任务路径 `P+0x92=0`，主计算帧有实际触发面；task-17 判 R2 真实结构性 ⇒ **第一批只用核心 2 seam，不接 seam3** |
| B2 v2.1 | 仿真≈v1/略优；真机未打 |
| 正常模式注入 | 未解决；组合镜像只在服务模式 DRAM |
| x27 | 服务器当前未接；组件已可放 `~/emus5m2x/x27/` |

---

## 6. 产物

| 文件 | 内容 |
|---|---|
| `drafts/combined/build_sonyaf_v2.py` | 组合镜像/组件生成 + 断言 |
| `drafts/combined/run_sonyaf_v2_ram.py` | 组合 H2 runner（5 批，split staging） |
| `drafts/combined/patchSonyAFv2_int_app.bin` | 36,160,000 B（核心） |
| `drafts/combined/patchSonyAFv2_full_int_app.bin` | 36,160,000 B（full，可选） |
| `drafts/combined/06_compress_pr.SonyAFv2_int.bin` | 16,777,216 B（核心） |
| `drafts/combined/06_compress_pr.SonyAFv2_full_int.bin` | 16,777,216 B（full） |
| `drafts/combined/x27/` | x27 离线 staging bundle（核心/full 组件 + MANIFEST + README；服务器未接） |
| `drafts/14a/`、`drafts/14b/` | 单层镜像/组件 |

---

*本文完。一句话：**B2 v2.1 + B3 v2 已合成一个 36.16 MB app / 16.78 MB 组件，diff 1,196 B，无重叠；H2 5 批 ≈37 会话/≈2540 帧/1 次上电，等 probe/x27/真机。***
