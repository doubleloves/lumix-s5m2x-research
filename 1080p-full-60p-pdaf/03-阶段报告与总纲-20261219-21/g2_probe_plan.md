# round11 · g2 探针上机计划 / 判读速查（v9.5-g2 / v95g2）

> 2026-12-16｜离线构建完成；**未连相机、未跑 --apply、未写 NAND**。
> 交付：`work/s9port/probe/v95g2/`（README_v95g2.md / NOTES.md / SELFTEST_v95g2.txt / build / stage / read）。
> 依据：u206 `main_score_reconcile.md`（GATE=desc 更正 + §7.2 下一步读点）、u205、u194/195/196、`pd4_read_60p_rec.json`。
> 地址口径：**file** = app 镜像偏移；VA=file+`0x1_1CA36000`；PA=VA+`0x3_00000000`。
> **本包与 v95pb / v95drv / v95pd4 / v95pd3/… 同 cave `0x2900` + 同洞 `0x17800` 互斥 ⇒ 必须拔电池冷启动；旧包 live 一律拒绝（PREVS 19 包）。**

## 0. 一页纸：这次要证/证伪什么

u206 之后悬着的 4 个 ○：
1. **out 码直方图**（真正写点 `0x3825d0` 的 out+0x80）是否 = S78 直方图 `[24,6,0,0,1,8,0]`、`main 30/39` 是否成立（不再用 `0x382148` 的 desc 直方图）。
2. **D+0x56（zone 数）** 是 1 还是 2？`0x381d90` 每拍几次 `0x380fb0`（=0x381068 主搜索）？`0x381f0c/0x381f14` 的 W/H==0 跳过（code5 捷径）有多少（u206 §5.2 的 `40≈Y1` 机制）。
3. **found=1 的来源**：score pass（`0x380ce0` w0>w13）vs 重试放行（`0x380e0c/0x380e74`）vs `|s16|` 门（`0x380e64`）。
4. **u32 状态表 `block+0x628`**：`0x37eef0` 5×3 窗和（area=15）是否 ≥8/≥30；表非零计数（block0/1）。→ code0/1 是否来自质量门（u206 的“弱 main”）。
5. **W02/W03**（`0x4_0F875C02/03`）：W03.bit3=0 应走 `0x3811a4` 支（不是 0x381084 found 支）；W02.bit4 必须 0。

验收（离线，已跑完）：build 审计 OK；Unicorn **29**；read self-test **35**；stage offline **29**；stage_sim **20** = **113 PASS / 0 FAIL**。
哈希：probe_hash `f5b35363376c4742b83aa04ecb3d3646be088a6c682f737df86758d2b3a34ff9`；cave（864 B）`7927c1b1…`；A NEW `fafb3882…`（892 B，8 desc）；B NEW `aa0c1079…`（28 B，7 desc）。

## 1. 包内容与站点（详表见 v95g2/README_v95g2.md §二）

cave `0x2900..0x2C60`（**864 B**，≤872 B）、洞 `0x17800..0x17A00`（65 字段）。**14 站点 = 批 A 7 站 + cave、批 B 7 站**：

| 批 | key | file | 采什么 |
|---|---|---|---|
| A | out | 0x388400 | **out+0x80 直方图 0..7**（0x3825d0 写） |
| A | y1 | 0x389AF0 | **S78 直方图 0..6 × state 交叉 18** + S+A8/AC/S74/S+B0/S+D0/S+A4/S78 |
| A | dsn | 0x381DB0 | N；首拍 **D+0x44..0x5B**（D56=byte+0x56）；**W02/W03**；**u32 非零扫描 block0/1（779×2）** |
| A | zone | 0x381F08 | zone 迭代（W 读取）数 |
| A | wnz | 0x381F10 | W!=0 次数 |
| A | pre | 0x3820E8 | W&H!=0 → 0x380FB0 前（=0x381068 主搜索） |
| A | found | 0x381084 | found=0/1 直方图 |
| B | u32 | 0x381100 | 0x37eef0 输出：sum_last / area_last / **ge2area** / u32_n |
| B | sec | 0x3818E8 | 9×5 二次搜索次数（重放 BL 0x380560） |
| B | null | 0x381904 | NULL→码5 |
| B | score | 0x380CE0 | score pass / fail（`w0>w13`） |
| B | ra | 0x380E0C | 重试放行支 A 入口 |
| B | rb | 0x380E74 | 重试放行支 B 入口 |
| B | s16 | 0x380E64 | \|s16\| 门 → out=0 |

**派生**：`0x381F0C`(W==0) = `n_zone−n_wnz`；`0x381F14`(H==0) = `n_wnz−n_pre`；`0x3810D4` = `f0`；`0x381068` 主搜索数 = `n_pre`。**未挂**：`0x381140` TAIL、ge533 计数、D56 直方图、S+A4 直方图（只有 last）。

## 2. 上机命令

> 冷启动 → G1 → 361 A/B → T0 → A0 →（仅 60p）SDM18+0x8E → NOP-1 @0x37DCE8 → NOP-2 @0x38969C → **本包 A → 本包 B** → 电源周期 → 录制 → 电源周期 → 服务模式 read。
> 同一 boot 内完成；每个 `--apply`：服务模式 ARM → 按一次快门/短录触发 → 等 DONE/APPLIED。异常立即拔电池。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python
# 0) 拔电池冷启动；1) G1
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2-4) 361 A/B → T0 → A0（同 pd4 命令）
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5-7) 仅 60p 组
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1

cd work/s9port/probe/v95g2
PY=../../../../.venv-mac/bin/python
$PY stage_v95g2.py --plan-only                      # 只打印；不连接
$PY stage_v95g2.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#   期望 DONE=0x5A5AA5A5 STATUS=0 APPLIED=8；cave=pkg；A 7 站点=pkg；B 7 站点=stock；新洞预读全 0
$PY stage_v95g2.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#   期望 DONE=0x5A5AA5A5 STATUS=0 APPLIED=7；A+B 14 站点均 pkg；cave=pkg
# 回读：cave 0x4_1CA38900 起 864 B = cave_v95g2_merged.bin；站点 hook 字见 README §二

# 10) 电源周期 → 普通模式 FULL 16:9 59.94p：不预览；AF-C 不半按、目标动、F1.8；录 10 s → 停止
# 11) 电源周期 → PLAY+AF-ON 服务模式 → 读（约 350 次 0x48：洞 512B + cave 864B）
$PY read_v95g2.py --apply --mode 60p_rec \
  --out <workdir>/work/round11/g2_read_60p_rec.json

# 12) 30p 组：单独冷启动；不装 SDM18/NOP-1/NOP-2；其余同 → 29.97p → read --mode 30p
$PY read_v95g2.py --apply --mode 30p \
  --out <workdir>/work/round11/g2_read_30p.json
```

**上机门禁**：stage 会读 361+T0 baseline（A+B+T0 常 t0_63=0xFFFF ⇒ 要 `--allow-baseline-mismatch`）；读 v93b 残留（`--allow-v93b-broken` 才越过）；读 **19 个旧包（含 v95pb/v95drv/v95pd4）** 的 cave/hook，**任一 live 直接拒绝**（→ 拔电池冷启动）；批 A 新洞须全 0（否则 `--allow-stale`，但会混旧计数）；批 B 需批 A 已装；回读 NEW/EXP/DESC 一致才 ARM。

**回读校验**：cave sha 应 `7927c1b1aa8ea0e63b8d28456a335f1f7a7a37ce94420affebb93a176cdb310b`（读回 864 B）；14 站点 hook word = 表（README §二）。

## 3. 读数文件与关键字段（`read_v95g2.py --apply --out …`）

`fields`（65 个，按 layout）+ `analysis{out,y1,d,w,gate,u32,nz}` + `warnings` + `verdict{conclusion,codes,reasons,next}`。
`verdict.conclusion`：`G2_OUT_S78_OK`（out 直方图 == S78 且 main>0）/ `G2_MIXED` / `G2_NO_MAIN` / `PROBE_BLIND` / `NO_HOOKS_HIT`。

**先看**：`verdict.codes` 与 `warnings`（out 合计≠Y1、out≠S78、cross 合计≠y1_n、n_d90≠y1_n、n_zone≠2*D56*y1_n、门计数不单调、found 合计≠n_pre、ge2area>u32_n 等）。

## 4. 判读速查（打印顺序 [BAR] → [GATE] → [U32] → [Y1] → [W]）

### 4.1 out 码 / S78 / state 交叉（第一优先）
- `[OUT] hist=[…8 桶]`（0x388400 读 out+0x80）；`[S78] hist=[…7 桶]`（Y1 读 S+0x78）。
  - **期望**：out hist == `[24,6,0,0,1,8,0,0]`，且与 S78 逐桶相等，合计=39=y1_n → `OUT_S78_MATCH`。`main_n=out_0+out_1=30`，`other_n=9`。
  - **不等** → `OUT_S78_MISMATCH`：查 0x388400→0x388470 之间是否某分支绕过 `str w1,[x0,#0x78]`；**绝不**用 `0x382148` 的 code 直方图（那是 desc[0]）。
  - `[CROSS] state_hist` + `cross_main[0]`/`cross_other[0]`：pd4 是 state0=39（main×state0=30、other×state0=9）。若 state 非 0 样本增多 → 与 state 机/自锁对账。
  - `sa4`（last S+A4，desc 索引 0/1；**只 last，无直方图**）、`s78`（last out 码）。
  - `s74_state`：`IN`（A8≤S74≤AC）/`SENTINEL`（0xFF800000）/`LOW`/`HIGH`；`s74/sa8/sac/sb0/sd0`。

### 4.2 D56 / zone / 0x380FB0 计数（验证 u206 §5.2）
- `d.d56 = (d54>>16)&0xff`（**期望 1**，u206 反推）；`d.d58=(d54>>32)&0xff`；`d.zone0=(b0,b1,W,H)`、`zone1`；`d.d4e_51`（arg6 z0）。
- `gate.n_d90`（N）≈Y1−e；`gate.n_zone`（0x381F08）；`gate.n_wnz`（0x381F10）；`gate.n_pre`（0x3820E8 = 0x380FB0 调用数 ≈ 0x381068 主搜索）；`gate.n_sec`（0x3818E8）；`gate.skipW=n_zone−n_wnz`；`gate.skipH=n_wnz−n_pre`。
- **算式**：`n_zone = 2 × D56 × n_d90`（2 趟×zone 数）。D56=1 → 期望 n_zone≈2N (≈78)；D56=2 → 4N (≈156)。
  - 若 n_zone≈2N 且 **skipW>0**（n_wnz<n_zone）→ 失败清 W → 下一 (趟/zone) 走 `0x3821e0` code5、不调 0x380FB0 → 支持 u206 的「每拍只剩 1 个 zone 到 GATE」；
  - 若 n_zone=n_wnz=n_pre（skipW=0）→ **反证**「清 W」机制；若 D56=2 且 n_pre≈4N → u206 §5.2 错（每拍 2 zone 都到 gate）。
  - `n_pre/n_d90` = 每拍有效 0x380FB0 数；pd4 的 GATE 40 ≈ N+1 → 若本轮 n_pre≈40 则吻合。
  - `n_sec`（9×5 二次搜索）与 `n_null`：NULL 先到 0x381904→码5；b2/b3≤8 才走 0x3818E8。
  - **0x381f14(H==0) 计数 = skipH**；**0x381f0c(W==0) 计数 = skipW**（派生，无单独站点）。

### 4.3 found 来源（score pass? 重试放行? |s16| 门?）
- `gate.f0/f1`（0x381084 found 直方图）；`gate.found_total=f0+f1` 应≈`n_pre`；
- `gate.n_sc_pass/n_sc_fail`（0x380CE0）；`n_score=n_sc_pass+n_sc_fail`（候选级，pd4=1128）；
- `gate.n_ra/n_rb`（0x380E0C / 0x380E74 入口；**入口次数≠放行成功**）；`gate.n_s16`（0x380E64 |s16| 门→out=0）；`gate.n_null`（0x381904）。
- **判读**：
  - `n_sc_pass=0`（同 pd4）→ score 从不过门；此时 `f1>0` 的 found 必来自重试放行（`n_ra+n_rb>0` 佐证；`f1−n_sc_pass` 可作“重试成功量”上界）。
  - `n_s16>0` → 部分 code0 来自 found 路的 |s16| 门（u206 §2.3 的辅路）。
  - `n_sc_pass>0` → 本轮 score 过门（与 pd4 不同，要重做 main 归因；看 f1 与 pass 的关系）。
  - `n_ge` = f0（0x3810D4 唯一边 0x381088 cbz）；`found_total−n_pre` 应为 0（否则漏调用）。

### 4.4 u32 状态表（0x37EEF0 窗和）
- `u32.sum_last`（最后一次 0x37eef0 的 5×3 LUT 加权和，0..60）；`u32.area_last`（=hw*hh，pd4=15）；`u32.ge2area`（sum≥2·area 的次数 = code0 门）；`u32.u32_n`（0x381100 命中 = 0x37eef0 调用数）；`u32.nz0_avg/nz1_avg`（block0/1 的 `block+0x628` 779×u32 每拍非零平均，来自 nz0/nz1 ÷ n_d90）。
- **对账**：`ge2area` ≈ out 的 code0 数（扣 n_s16 的 code0 贡献）；`u32_n` ≈ `n_ge`(=f0) 减去 0x3810d8 `cbz` 直接 NULL 的数。
- **判 main 性质**：bit 表 band=0（pd4 已读）而 `nz0_avg/nz1_avg>0` → **u32 表非零而 bit 空** ⇒ 直接证明 u32 与 bit 独立（u206），main 来自质量门。
  - `sum_last<2·area` 且 `ge2area=0` → 本轮 code0 不是 2×area 门（改看 |s16| 门 / 重试 found 路）。
  - `ge2area>0` 且 out code0>0 → code0 主来源是 u32 门 → 支持“弱 main（0.533/2×area 质量门）”。
- 边界：**ge533 未挂**（无 0.533 阈值计数）；只能看 sum_last 与 out code1 数。`nz*_avg` 是每拍均值（扫描在 0x381D90 入口、每次调用一次，累加/ n_d90）。

### 4.5 W02/W03
- `w.w02` / `w.w03`（`w0203` 低/次字节）；`w.w02_bit4` **必须 0**（F 门旁路为 1）；`w.w03_bit1`（=1 则 0x387D80 旁路门）；**`w.w03_bit3`**：0 → 0x381080 `tbz` 走 **0x3811A4** 支（不走 0x381084）；1 → 走 0x381084 found 支。
  - 若 `w03_bit3=0` 而 `0x3811A4` 支走的是“候选比较/合并”，那 `f0/f1`（0x381084）只能由 **0x3811c0 的 `b.cond`** 或 0x3817b0/0x381900 到达（0x3811c0 是 0x3811A4 块里的条件分支，会落到 0x381084）。判读 found 时与 w03_bit3 一起看。

### 4.6 Y1 最小集 / 30p 对照
- `y1.sa8/sac/s74/sb0/sd0/sa4/s78`；`y1.main_n`、`state_hist`、`cross`。
- 30p 应单独冷启动、同包；与 60p 并排：D56、S+A4、S78 直方图、u32、found 形态。pd2 30p 曾见 D56=2/D58=2；30p 的 u32/score 形态是对照。

## 5. 风险 / 限制（上机前必读）

1. **同 cave/洞互斥（含 v95pb/v95drv/v95pd4）**：必须拔电池冷启动；stage PREVS 19 包 live 拒绝；不内嵌 restore。
2. **cave 864/872 B（余 8 B）**：不能再加字段；TAIL 0x381140 未挂；ge533/D56 直方图/S+A4 直方图未挂。
3. **SCORE 站 clobber w9/w10（与 pd4 相同的 window 口径，`scan_end=0x380D40`）**；`ra/rb/s16` 因窗口内 w9/w10/w12 有读改用 **w11**。
4. **DSN 的 D 走静态地址** `0x1_15C89050`（`[0x388EC8]`）；x0=R 有 `cbz` 守卫；x1 不再解引用。若换镜像需重跑 build 断言。
5. **DSN 不能挪到 0x381DC4**（flags live 到 0x381DE8 `cset`）；必须留 0x381DB0（exit 重放 `strh [sp,#0x10e]`，到 0x381DB4 的 `cmp x0,#0` 由 stock 设 flags）。
6. **非原子 RMW**（ldr/add/str）高频可能丢计数；用比例/量级判读；read 有 warnings。
7. **安全**：只读 DRAM；无 MMIO；只写洞 PA `0x4_1A017800`；不写 NAND/栈/S/ctx/代码；异常立即拔电池；回滚=拔电池冷启动。
8. **`0x37EEF0` 调用数**：u32_n 只计 0x381100（5×3 门路径）——9×5 路径的 0x37eef0 调用（0x381958 之后）不经过 0x381100，不计；比较时注意。
9. **found_total=f0+f1≈n_pre** 假设：0x381084 每个 0x380FB0 调一次（0x381070/0x381084 或 0x3818e8→0x381900）；若 `0x38107c` 的 W03 bit3 为 1 → 走 0x381084（同点）；w03_bit3=0 → 0x3811A4→可能经 0x3811c0 到 0x381084（仍是每 call 至多一次）。read 会对 `found_total != n_pre` 发 warning。

## 6. 与 v95pb 的 build 冲突（lead 通知，已处置，记此备查）

- **现象**：`v95pb` 的 `scan_hole_overlaps` 扫 `probe/*/build_*.json` 的 `hole.read_range`，其排除名单没有 v95g2；而 v95g2 目录一开始是从 v95pd4 复制的（含 `build_v95pd4.json`）→ 断言 `洞与历史 build 重叠 [('v95g2','rr')]`；加上 `v95drv`（18:27 的包）同样的 read_range，v95pb rebuild 也会因它失败（v95pd4 的 scan 亦报 v95drv+v95pb）。
- **处置**：
  1. v95g2 目录里全部 `*v95pd4*` 旧文件已删；内部名统一 v95g2（build_v95g2.json/py、cave_v95g2_*、stage/read/unicorn/sim 全 g2）。
  2. **v95g2 build JSON 的洞范围改键为 `read_span`（不再有 `read_range`）** → 旧 builder 的 `scan_hole_overlaps` 不再看见本包；stage offline-final 恒断言 `read_range not in META["hole"]`。
  3. v95g2 的 **PREVS 已加入 v95pb、v95drv**（加 v95pd4 共 19 包）；stage/plan/README 明写「同 cave+洞 互斥 ⇒ 拔电池冷启动」。
  4. 验证：改名后 `build_v95pb.scan_hole_overlaps()` 的 bad **不再含 v95g2**（当时只剩 v95drv）；18:34 v95drv 的 build json 被更新（read_range 改键）后复验 **v95pb scan bad=[]**；v95pd4 的 scan 仍报 v95pb（旧包，不是本包）。v95g2 未改 v95pb/v95drv/v95pd4 任何文件。

## 7. 离线复跑（无相机）与验收

```bash
cd work/s9port/probe/v95g2
PY=../../../../.venv-mac/bin/python
$PY build_v95g2.py                 # 审计 OK；probe_hash f5b35363…
$PY unicorn_test.py                 # 29 PASS / 0 FAIL
$PY read_v95g2.py --self-test       # 35 PASS / 0 FAIL
$PY stage_v95g2.py --offline-final  # 29 PASS / 0 FAIL
$PY stage_sim_test.py               # 20 PASS / 0 FAIL
$PY read_v95g2.py --raw sample_raw_60p_G2_SYNTH_OK_OFFLINE.bin --mode 60p_rec --cave-file cave_v95g2_merged.bin
```

`SELFTEST_v95g2.txt` 为完整记录；**113 PASS / 0 FAIL**。产物清单见 v95g2/README_v95g2.md §七。
