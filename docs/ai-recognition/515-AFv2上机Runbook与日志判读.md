# 515 · Sony-AF v2 上机 Runbook 与日志判读

> 对象：S5M2X V2.7 + B2 v2.1 / B3 v2 / 组合镜像（核心/full）。
> 前提：机身 loader1=s3（UPD `0x0371` / v9.3b）、rootfs0 v9.3b S99、USB-C 调试控制台 2380 已通；
> **服务模式 04DA:2370**；组合键 PLAY+半快门 = 黑屏陷阱；**不写 NAND**。
> 目标：一次上电 / 分会话完成 core 验证，再决定是否单独打第 3 seam。
> 2026-12-09。未上机。

---

## 0. 先看什么

```bash
cd /Users/yp/Documents/lumix
source work/mac/env.sh

# 0.1 只读状态
python work/ctl/lumixctl.py info
python work/dbg/read_policy_state.py

# 0.2 B3 v2 A1/A2 + 第三 seam 判读（33+? 帧，只读）
python analysis/AI识别全景/drafts/14b/probe_b3v2_runtime.py --selftest
python analysis/AI识别全景/drafts/14b/probe_b3v2_runtime.py --go | tee logs/afv2_probe_$(date +%H%M).txt

# 0.3 判读
python work/ctl/af_v2_logcheck.py --probe logs/afv2_probe_*.txt
```

判读表（probe 输出）：

| 读数 | 含义 | 行动 |
|---|---|---|
| `ai_w/ai_h` = 0 或主体 rect 越界 | A1/A2 未闭合 | **不打 B3**；先让 AF/AI 跑起来 |
| `cam+0x2E74 != 1` | v2 gate 不成立 | 不打 B3 |
| `P+0x92 = 0` | 当前帧走主 PD 计算分支（W1/AF 帧任务路径静态写 0，task-16） | 核心 2 seam 不覆盖；**记录比例**，考虑第 3 seam 单独 A/B |
| `P+0x92 != 0` | AF 资格分支（W2/描述符路径写非 0） | 核心 2 seam 覆盖 |
| `status+0x98 = 6` | 本轮非 PD 完成 | 第 3 seam 可能改变此门；A/B 必看 |
| `PD bit4 = 1` | 资格-only 分支走通 | 与 0x98=6 组合判读 |

> task-16 已把写者定位到 app：W1（`0x37DA0C`，AF 帧任务路径）写 0、W2（`0x37DB08`，描述符路径）写非 0。**AF 跟踪模式预计以主分支为主**，但仍需 probe 实测比例；主分支帧不可忽略时开第 3 seam。

---

## 1. 上机顺序（核心，1 次上电）

### 1.1 B2 v2.1 单层（先隔离点层）

```bash
python analysis/AI识别全景/drafts/14a/run_b2v2_ram.py --plan
python analysis/AI识别全景/drafts/14a/run_b2v2_ram.py --go --confirm-v2 --trigger video \
  | tee logs/afv2_b2v21_$(date +%H%M).txt
python work/ctl/af_v2_logcheck.py --batch b2cave --status logs/afv2_b2v21_*.txt   # APPLIED=6
```

判据：每批 `DONE=0x5A5AA5A5 / STATUS=0 / SKIPPED=0`；cave 0x41CA37B78 344 B、seam 0x41CDCB2E0 80 B 与 `b2v2_cave.bin` 一致。

### 1.2 B3 v2 核心单层（A1/A2 通过后）

```bash
python analysis/AI识别全景/drafts/14b/run_b3v2_ram.py --plan
python analysis/AI识别全景/drafts/14b/run_b3v2_ram.py --go --confirm-v2 --trigger video \
  | tee logs/afv2_b3v2_core_$(date +%H%M).txt
```

判据：cave_a APPLIED=8、cave_b 6、seams 2；cave_b 0x41CA37F20 376 B、seams 0x41CDC0098/E0 各 4 B。

### 1.3 组合核心（B2+B3 同一次上电）

```bash
python analysis/AI识别全景/drafts/combined/run_sonyaf_v2_ram.py --plan
python analysis/AI识别全景/drafts/combined/run_sonyaf_v2_ram.py --go --confirm-v2 --trigger video \
  | tee logs/afv2_combined_core_$(date +%H%M).txt
```

5 批 ≈37 会话/≈2540 帧；**首次不要与单层混跑**。

---

## 2. 第 3 seam（**第一批不接**；单独一批）

> task-17：R2 真实（结构性）——两上下文共用同一 cave、descriptor save/restore 无锁；单核 LIFO 不产生残留，双核并行才可能。**第一批仍只上 2 seam**，先观测 cave 嵌套/核 id/TPIDR，再决定。

仅在 1.1/1.2 或 1.3 通过、且 probe 显示主分支帧不可忽略时：

```bash
# 单层 B3 追加
python analysis/AI识别全景/drafts/14b/run_b3v2_ram.py --go --confirm-v2 --with-seam3
# 或组合追加
python analysis/AI识别全景/drafts/combined/run_sonyaf_v2_ram.py --go --confirm-v2 --with-seam3
```

- 只改 4 B：`0x388380` `bl 0x388100` → `bl cave`；cave 888 B 不变。
- 单独 A/B：看 `status+0x6D/0x78/0x98`、`0x706 bit4`、`0x381D90` 提交帧；风险 R1/R2（task13/17）。
- 若观测到异核同窗：停止 seam3；最小防护方案 L = cave 入口 1 B 原子忙标志 + 忙 fallback（洞尾 `0x2098–0x2120` 有 136 B 零，需另选全局字节），需改 cave 并重跑 task15/task12。
- **不要**把第 3 seam 和 B2 首次测试同轮混跑。

---

## 3. 日志收集（给“看日志一起解决”）

每次上机保存：

| 文件 | 来源 |
|---|---|
| `logs/afv2_probe_*.txt` | `probe_b3v2_runtime.py --go` |
| `logs/afv2_b2v21_*.txt` / `..._b3v2_core_*.txt` / `..._combined_core_*.txt` | runner 输出（含 wait/status/snap） |
| `logs/afv2_seam3_*.txt` | `--with-seam3` 输出 |
| `logs/afv2_*.snap.txt` | 需要时单独 `lumixctl snap --addr ... --len ...` |

自动判读：

```bash
python work/ctl/af_v2_logcheck.py --status logs/afv2_b3v2_core_*.txt --batch b3cavea
python work/ctl/af_v2_logcheck.py --probe logs/afv2_probe_*.txt
```

判读器已覆盖：DONE/STATUS/APPLIED/SKIPPED、ai_w/h、subject rect、cam274、P+0x92、status 6D/78/98/9C、PD bit、Q。

---

## 4. 失败矩阵

| 现象 | 含义 | 处理 |
|---|---|---|
| `DONE=0` | 没进桩 / 没触发 | 再录 10 s；仍 0 → `--trigger photo`；不要按快门 |
| `STATUS=0xFFFFFFFF` | EXPECT 过期/目标已变 | 先 snap 目标：=payload 则本批已生效；否则拔电池冷启动重来 |
| `APPLIED` 少于 expected | 部分描述符未写 | 立即停，不要写 seam；snap 目标判已生效/回滚 |
| `desc snapshot MISMATCH` | stage 失败/窗口错 | runner 会停；重跑 stage（幂等） |
| USB 掉/“正在写入” | H2 wedge | 拔电池 10 s；NAND 未写可恢复 |
| 第 3 seam 后 AF 异常 | 提交门被改 | 拔电池回原厂；只用核心 2 seam 重测 |

---

## 5. A/B 记录

用 `data/af_v2_ab_matrix.csv` 记录：场景 × (stock / B2 v2.1 / B3 v2 / 组合 core / 组合 full)；
服务模式无 PTP 点读数，量化靠录像回放/主观；**不要宣称正常模式生效**（正常模式注入未解决）。

---

## 5.1 正常模式：devmem 路线已被红线否决

USB-C root shell + `devmem2/3` 写 compress_pr 的路线**已被红线否决，禁止执行**；记录见 [516-正常模式注入-devmem路线-红线否决.md](516-正常模式注入-devmem路线-红线否决.md)。

## 6. 产物

| 文件 | 内容 |
|---|---|
| `work/ctl/af_v2_logcheck.py` | status/probe 日志判读（`--selftest`） |
| `data/af_v2_ab_matrix.csv` | A/B 记录矩阵 |
| `514-SonyAF-v2组合镜像.md` | 组合镜像/组件 |
| `498`/`499` | B3 v2 / B2 v2.1 细节 |

---

*一句话：先 probe 判 A1/A2 + P+0x92，再单层 B2 → 单层 B3 → 组合 core；第 3 seam 单独一批；所有日志交给 `af_v2_logcheck.py`。*
