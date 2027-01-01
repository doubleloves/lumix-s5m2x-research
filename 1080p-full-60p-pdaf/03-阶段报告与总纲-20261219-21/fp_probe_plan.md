# round11 · u270 · v95fp 同批两读「纯录制窗」探针 — 上机计划 / 判读速查

> 2026-12-17｜**全程离线**：未连相机、未跑 stage/apply、未写 NAND/EEPROM。
> 只新建 `work/s9port/probe/v95fp/` + 本文件；未改其它已有文件。
> 包：`work/s9port/probe/v95fp/`（README_v95fp.md / NOTES.md / SELFTEST_v95fp.txt）。
> 地址：file = app 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。
> `S=0x1_15C893D8`、`state=0x1_15C88FE8`、`ctx=0x1_15C0C1E0`、`cam=0x1_172BC3E0`、`*CD74658=0x1_0FA3AF94`。

## 0. 一页纸（16 条）

1. **为什么**（u268 §6.3）：u262–u268 把 H1/H2/H3 与 Q3 分路都收窄了，但 C 轮的 `call=79 / e390=1297 / wr9=111` 是**跨批/跨窗**拼的；缺「同一窗」的 state/S98/B8/D0/B0/S38/S3C/S30/主D路/下游。本包一次在同一窗采齐。
2. **同批两读**：装完 A+B → **立刻读 h0** → 电源周期 → 60p 录 10 s → 电源周期 → 服务模式 → 读 h1 → **h1−h0 = 纯录制窗**（不再跨批对账）。
   读侧原生支持：`read_v95fp.py --snapshot h0.json` / `--h0 h0.json --out h1.json`（差窗 → `analysis.delta` / `_derive(delta)` / `_judge`）。
3. **12 站点两批**：**批 A** = cave + Y1/D434/CALL/MAIN/DPATH/DGATE（7 desc，NEW 896 B）；**批 B** = E390/FAST/COMMIT/SM/WRB0/S16（6 desc，NEW 24 B）。
   **cave 872/872 B 刚好用满（pad 0）** ⇒ P0 全采 + P1 6 个；下游/AB/AE/DE2 置清/ack 三站未装。
4. **Y1 `0x389AF0`**（x28=S）：`y1_n` + `s98_h[8]` `sb8_h[8]` `s8c_h[8]` `s4c_h[8]` `s78_h[8]` `sa4_h[8]` `st_h[16]`。
   桶为**位掩码**（`v&7`；state `&15`）；`s8c` 先 `+1` 再 `&7`（−1→0、0→1、5→6）。
5. **D434 `0x33D434`**：`c9ec_h[4]`（`v&3`；0x7fff7fff→3）、`cd38_h[4]`、`cd3c_h[8]`、`cd40_h[4]`、`cde2_h[4]`、
   `c6fc_h[4]`（`(byte>>3)&3`，1=bit3 置）、`ccd_h[8]`（`*CD74658 &7`）；cam 由 `[x19,#0x5e0]` 取（stock 同款）；
   `*CD74658` 距 cave >4 GB → `movz/movk` 绝对地址（ADRP 够不到）。
6. **CALL `0x389BE0`**（x21=S）：`call_n`；`sd0 sb0 s38 s3c s30`（u32 last）；`d0r_0..15`（自增后 `idx=call_n&15`，读侧给 `d0r_ordered`）。
7. **分路**：MAIN `0x382144`、DPATH `0x382C38` 是 `bl 0x380FB0`（exit 重放 stock BL，x30 原样）；**DGATE `0x386814`** ——
   不是钩 `0x3864e8`（b.eq 会破坏标志），而是钩它的 **taken 目标**：全镜像扫描到 `0x386814` 的分支只有 `0x3864e8` 一条，且 `0x386810` 是 `b`（无 fallthrough）
   ⇒ `dgate_n` = `b.eq` taken 数。
8. **P1 6 个**：E390 `0x389390`、FAST `0x383964`（fast-path 块）、COMMIT `0x383b40`（写 ctx+560=9）、SM `0x3843b0`、WRB0 `0x387f18`（写 S+B0）、S16 `0x381160`（`bl 0x37DF60`）。
9. **为什么 P1 只 6 个**：P0 占 636 B（Y1 228 + D434 224 + CALL 96 + 3 路计数 108），limit 872 ⇒ 余 236 ⇒ 6×36 B（正好 872）。
   用了 **`and` 位掩码桶**（不用 `cmp+csel`：那要 `mrs/msr nzcv` +2 指令/大 stub，总 cave 会到 924，等于再砍 3 个 P1）。
   全部 stub **不写标志位**（`cmp` 0 条）→ 站点携带的旧 NZCV 原样保留（Unicorn 12/12 验）。
10. **哈希**：`probe_hash ad7a19013ddd4394bded121b6ee1ade7057058e0ed7063014fcf62c464941d6c`；
    cave code/payload sha `a7a4b0aec76a3ddbbefbfd4c616e4d459a2c06cdd67dbdb0a5bfa12353b3102a`（872 B）；
    A NEW `f3ac4730…b368b1` / DESC `b24fc294…7afb`；B NEW `0e9fd221…86ce4` / DESC `2ef043f6…9995`。
11. **验收**：build audit（194 body / sp0 / flags0 / footprint OK / clobber live 0）+ **Unicorn 52** + **read self-test 13** + **stage offline 30** + **stage_sim 24** = **119 PASS / 0 FAIL**（`SELFTEST_v95fp.txt`）。
12. **同址互斥（必须拔电池冷启动）**：v95c9 在 `0x383b40/0x389390/0x389be0` 同址；v95drv `0x389390/0x389af0/0x389be0`；v95drop/g2/pb/pd2/3/4 `0x389af0`；v95mini `0x33d434`；v95s16 `0x381160`。
13. **判读结论**：`PROBE_BLIND`、`NO_HOOKS_HIT`、`FP_WINDOW_CLEAN`（code）/`FP_WINDOW_DIRTY`、`FP_STATE_S98_3_4`/`_S98_LOCK`/`FP_STATE_B8_1`/`_B8_4`/`FP_STATE_IDLE`/`_ACTIVE`/`_ST8`、
    `FP_CALL_ANY`/`_NONE`/`FP_COMMIT_EQ_CALL`/`FP_FAST_EXCESS`、`FP_PATH_MAIN_ONLY`/`_D_ONLY`/`_MIXED`/`_NONE`/`FP_DGATE_ANY`、`FP_S16_ANY`/`FP_SM_ANY`/`FP_WRB0_ANY`、`FP_D434_NONZERO_*`、`FP_DOWNSTREAM_NOT_INSTALLED`。
14. **上机**：6 项 + g3thr_100 → fp A → fp B → **读 h0** → 电源周期 → 60p 录 10 s → 电源周期 → 服务 → **读 h1（--h0）**（命令见 §3）。
15. **不投**：不改阈值/9EC/B8/S8C/S4C/S98/D38；不 poke；不跨批相减；不把合成 sample 当读数；下结论必须先 `FP_WINDOW_CLEAN`（或至少 e390>0 且无负差）。
16. **未装 P1**（下一包）：L1 `0x79E9D0`、L2 `0x783570`、L3 `0x77A430`、L4 `0x77CC24`、AB `0xABACC4`、AE `0xAEB760`、SET6FC `0x34D7F4`、SETDE2 `0x378780`、
    CLRDE2 `0x376F1C`、ACKS `0x7835DC`、ACKC `0x77D140`、ACKCL `0x77D538`（都在 `build_v95fp.json` 的 `BATCH_B_ALL` / `SIMPLE_SITES` 里写好了 ASM，只是没进 BATCH_B）。

## 1. 站点 / 字段 / 字节（`build_v95fp.json hooks` 为权威）

| 站 | file | stock → next | hook word (LE) | 批 | 字段（hole 偏移） |
|---|---|---|---|---|---|
| **Y1** | `0x389af0` | `ldr w0,[x28,#0x78]` → `0x389af4` | `0x17f1e384` (`84e3f117`) | A | `y1_n`@0x000；`s98_h`@0x004；`sb8_h`@0x014；`s8c_h`@0x024；`s4c_h`@0x034；`s78_h`@0x044；`sa4_h`@0x054；`st_h`@0x064（16） |
| **D434** | `0x33d434` | `ldr x0,[x19,#0x5e0]` → `0x33d438` | `0x17f3156c` (`6c15f317`) | A | `c9ec_h`@0x0c0；`cd38_h`@0x0c8；`cd3c_h`@0x0d0；`cd40_h`@0x0e0；`cde2_h`@0x0e8；`c6fc_h`@0x0f0；`ccd_h`@0x0f8 |
| **CALL** | `0x389be0` | `ldr x0,[x24,#0xf20]` → `0x389be4` | `0x17f1e3b9` (`b9e3f117`) | A | `call_n`@0x140；`sd0`@0x144；`sb0`@0x148；`s38`@0x14c；`s3c`@0x150；`s30`@0x154；`d0r_0..15`@0x158..0x197 |
| **MAIN** | `0x382144` | `bl 0x380FB0` → `0x382148` | `0x17f20278` (`7802f217`) | A | `main_n`@0x198（BL 重放） |
| **DPATH** | `0x382c38` | `bl 0x380FB0` → `0x382c3c` | `0x17f1ffc4` (`c4fff117`) | A | `dpath_n`@0x19c（BL 重放） |
| **DGATE** | `0x386814` | `ldr x8,[sp,#0x60]` → `0x386818` | `0x17f1f0d6` (`d6f0f117`) | A | `dgate_n`@0x1a0（0x3864e8 b.eq taken 目标） |
| **E390** | `0x389390` | `stp x19,x20,[sp,#-0xb0]!` → `0x389394` | `0x17f1e600` (`00e6f117`) | B | `e390_n`@0x1a4 |
| **FAST** | `0x383964` | `strb w0,[x26,#0x49]` → `0x383968` | `0x17f1fc94` (`94fcf117`) | B | `fast_n`@0x1a8 |
| **COMMIT** | `0x383b40` | `strb w1,[x0,#0x560]` → `0x383b44` | `0x17f1fc26` (`26fcf117`) | B | `commit_n`@0x1ac |
| **SM** | `0x3843b0` | `stp x19,x20,[sp,#-0xb0]!` → `0x3843b4` | `0x17f1fa13` (`13faf117`) | B | `sm_n`@0x1b0 |
| **WRB0** | `0x387f18` | `str w0,[x1,#0xb0]` → `0x387f1c` | `0x17f1eb42` (`42ebf117`) | B | `wrb0_n`@0x1b4 |
| **S16** | `0x381160` | `bl 0x37DF60` → `0x381164` | `0x17f206b9` (`b906f217`) | B | `s16_n`@0x1b8（BL 重放） |

- cave VA `0x11CA38900`（PA `0x4_1CA38900`）：stub 偏移 Y1 +0x000(228) / D434 +0x0e4(224) / CALL +0x1c4(96) / MAIN +0x224(36) / DPATH +0x248(36) /
  DGATE +0x26c(36) / E390 +0x290(36) / FAST +0x2b4(36) / COMMIT +0x2d8(36) / SM +0x2fc(36) / WRB0 +0x320(36) / S16 +0x344(36) = **872 B**。
- 洞 `0x17800..0x17A00`（PA `0x4_1A017800`；132 字段 444 B）。行：0-2 Y1；3-4 D434；5-6 CALL；6-7 简单计数。
- 批 A desc：`cave`（r=872，src_off 0）+ 6 站；批 B：6 站。**总 13 desc ≤ 14（每批 ≤8）**；NEW_A=896 ≤0x400；DESC_A=112；NEW_B=24；DESC_B=96。
- 桶语义：`s98` 8（`v&7`）；`sb8` 8；`s8c` 8（`(v+1)&7`）；`s4c` 8；`s78` 8；`sa4` 8；`st` 16（`v&15`）；
  `c9ec` 4（`v&3`）；`cd38` 4；`cd3c` 8；`cd40` 4；`cde2` 4；`c6fc` 4（`(v>>3)&3`）；`ccd` 8。
  **位掩码非饱和**：值域外回绕（已知值域内精确；判读用 `sum(hist)=y1_n` 等交叉核对）。
- **未装**：L1/L2/L3/L4、AB、AE、SET6FC、SETDE2、CLRDE2、ACKS、ACKC、ACKCL（BATCH_B_ALL 里保留；cave 满）。

## 2. 读侧（新 `read_v95fp.py`）与 h0/h1 差

```bash
cd work/s9port/probe/v95fp
PY=../../../../.venv-mac/bin/python
$PY read_v95fp.py --self-test                                   # 13 PASS / 0 FAIL
$PY read_v95fp.py --apply --mode 60p_rec --snapshot h0.json     # 装完立刻读：存 h0 快照（fields+raw_hex）
$PY read_v95fp.py --apply --mode 60p_rec --h0 h0.json --out h1.json   # 录后读：h1 和 h1−h0 差值
$PY read_v95fp.py --raw sample_raw_60p_CLEAN_SYNTH_OFFLINE.bin --mode 60p_rec \
   --cave-file cave_v95fp_merged.bin --h0 sample_h0_zero_SYNTH_OFFLINE.json
```

- `--h0` 支持 `{fields}` 或 `{raw_hex}` 快照；`decode()` 算 `delta = h1 − h0`（逐字段/逐桶）→ `analysis.delta`（差窗）与 `analysis.base`（h0）。
- **差窗判据 `clean_ok`**：无负差 且 `y1_delta>0, e390_delta>0` 且 `y1_delta/e390_delta ∈ [0.70, 1.02]`（e390/Y1=1.146 标定 → 0.872 中心）。
  成立 → code `FP_WINDOW_CLEAN` + `FP_E390_RATIO_OK`（conclusion 继续按状态/路径）；不成立 → `FP_WINDOW_DIRTY`（conclusion=FP_WINDOW_DIRTY，**不看数**）。
- 无 h0 时：`FP_WINDOW_NOH0`；结论按原始累计（仅调试/现场初看）。
- `analysis` 关键量：`hist`（14 组）、`hn`、`y1_n`、`call_n`、`main_n`、`dpath_n`、`dgate_n`、`e390_n`、`fast_n`、`commit_n`、`sm_n`、`wrb0_n`、`s16_n`、
  `sd0/sb0/s38/s3c/s30`、`d0r_ordered`（最后 min(call,16) 拍，时间序）、`s98_mode`/`sb8_mode`/`st_mode`、`ratios`（y1/e390、call/y1、main/call、dpath/call、fast/call、commit/call、s16/e390、d0−b0、d0−s38）、`clean_ok`。
- `warnings`：`sum(s78_h)!=y1_n`、`commit>call`、`main>4*s16+4`、负差名单。
- **别忘**：h1−h0 是「装完→录完→读 h1」整段；主段是 10 s 录制，含前后空转（不是严格 10.000 s）；用 `e390_delta` 当分母。

## 3. 上机命令（同批两读：6 项 + g3thr_100 → fp A → fp B → 读 h0 → 电源周期 → 60p 录 10 s → 电源周期 → 服务 → 读 h1）

> **⚠ 同 cave 0x2900 + 同洞 0x17800..0x17A00 互斥**；与 v95c9 在 0x383b40/0x389390/0x389be0 同址 ⇒ **必须拔电池冷启动**。
> 所有 `--apply`：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同一 boot 内完成。

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin
# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E 0→1（PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 7) NOP-2 @0x38969C（--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1
# 8) g3thr_100（G3 阈值 150→100；--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/g3thr_100/build_g3thr_100.json --apply --flags 1

cd work/s9port/probe/v95fp
PY=../../../../.venv-mac/bin/python

# 9) fp 批 A（cave + Y1/D434/CALL/MAIN/DPATH/DGATE；7 desc；NEW=896 B）
$PY stage_v95fp.py --plan-only
$PY stage_v95fp.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=7；cave=pkg；A 6 站=pkg；B 6 站=stock
# 10) fp 批 B（E390/FAST/COMMIT/SM/WRB0/S16；6 desc；NEW=24 B）
$PY stage_v95fp.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=6；A 6 站 + B 6 站均 pkg；cave=pkg

# 11) ★ 立刻读洞 h0（第一读；不要再录/不要再触发）
$PY read_v95fp.py --apply --mode 60p_rec --snapshot <workdir>/work/round11/fp_read_h0.json
#    看 cave_ok=True；h0 的 y1_n/call_n 可能非 0（安装期触发）—— 后面做差

# 12) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：不预览；AF-C 不半按、目标动、F1.8；录 10 s → 停止
# 13) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读 h1（差窗）
$PY read_v95fp.py --apply --mode 60p_rec \
  --h0 <workdir>/work/round11/fp_read_h0.json \
  --out <workdir>/work/round11/fp_read_h1.json
```

- `--flags 1`：NOP-1/NOP-2/g3thr_100 用；本包 `_arm_batch` 内部已写 `MB_FLAGS=1`。
- 回读校验：cave PA `0x4_1CA38900` 起 872 B = `cave_v95fp_merged.bin`；12 站 hook 字见 §1。
- A+B+T0 常 `t0_63=0xFFFF` ⇒ 需 `--allow-baseline-mismatch`；正常录制**不要** `--allow-stale`。
- **回滚**：拔电池/完全断电冷启动即清 DRAM cave/hooks/洞；不写 NAND、不持久化；异常立即拔电池。

## 4. 判读速查（30 秒）

1. `conclusion`：`PROBE_BLIND` → 别读；`NO_HOOKS_HIT` → 没触发；`FP_WINDOW_DIRTY` → 差窗不干净，别读；
   其他 → 在 `FP_WINDOW_CLEAN` 前提下按下面看。
2. `[Y1]`：`s98_mode`：
   - `3 or 4` → CALL 放行（`FP_STATE_S98_3_4`）；`5 or 6` → 3→5 已过、w21=0 → `FP_STATE_S98_LOCK`（固定点）。
   - `sb8_mode`：`1`=行1（S8C=5）；`4`=行4（S8C=−1，3→5 永闭）。
   - `st_mode`：0=idle；1..6=`FP_STATE_ACTIVE`；8=`FP_STATE_ST8`（H2 端点脉冲）。
   - `s78`：0/1=main 码；4/5=other 码（u268 分码表：main=0,1；other=4,5）。
3. `[CALL]`：`call_n`；`sd0−sb0`（趋向 0=收敛）、`sd0−s38`；`s3c`（步长，应趋 0）；`s30`；`d0r_ordered`（D0 轨迹）。
4. `[PATH]`：`main_n` vs `dpath_n`：D-only → Q3「s16 池全 D 路」；`dgate_n` 应 ≈ `dpath_n`（若不等 → b.eq taken 与 D 路计数不一致）。
5. `[GATES]`：`e390_n`（分母；`y1/e390≈0.872` → `FP_E390_RATIO_OK`）；`fast_n`（fast-path）；
   `commit_n`（写 9）；`s16_n`（s16 池）；`sm_n`/`wrb0_n`（state endpoint 入口/写 S+B0）。
6. `[D434]`：`c9ec` 非 0 → 0x33D434 读到 9EC≠0（B8=4 的静态充要）；`c6fc[1..3]>0` 或 `cde2[1..3]>0` → 9EC 被压的上游（6FC.bit3 / DE2.bit1）；
   `cd38/cd3c/cd40` → D38 命令态/握手相位/应答；`ccd` → B8 值。
7. **候选结论（H1/H2/H3）**：
   - **H1 收敛停**：`fast_n>0 ∧ commit_n<call_n`（`FP_FAST_EXCESS`）且 D0→B0（`sd0−sb0≈0`）、`s3c→0`、`s30→0`、D0 环递减收尾。
   - **H2 state 端点脉冲**：`st` 非 0（1..6/8）占比高、`sm_n>0`、`wrb0_n>0`；CALL 在脉冲后归零。
   - **H3 下游**：本包**未装**下游 4 站（`FP_DOWNSTREAM_NOT_INSTALLED`）→ 只能看「到没到 COMMIT」；要判下游需下一包。
   - **Q3 分路**：`main_n≈0 ∧ dpath_n>0` → 953 全 D 路；`main_n>0` → 主路有量（看 `s16 vs 4×main` 律）。
   - **B8 机制**：`sb8_mode=4` 且 `c9ec` 非 0 主导 → 0x33D434 的 9EC≠0→B8=4 充要；`c6fc/cde2` 说明被压来源。
8. 反例/对照：`sum(s78_h)==y1_n`、负差、`commit>call`、`main>4*s16+4` → `warnings` 会报。

## 5. 验收数字（`SELFTEST_v95fp.txt`）

| 项 | 结果 |
|---|---|
| build_v95fp.py | OK：cave code 872 / payload 872 / limit 872（pad 0）；A 7 desc NEW 896 DESC 112；B 6 desc NEW 24 DESC 96；probe_hash `ad7a1901…1d6c` |
| audit | 194 body insns；sp 写 0；标志写 0；footprint OK；site clobber live 0；12 hook 入口不重复 |
| unicorn_test.py | **52 PASS / 0 FAIL**（Y1 7 直方图/掩码回绕/NZCV；D434 7 字段+0x7fff7fff；CALL 5 拍+17 拍环覆写；BL 重放 x30/返回；DGATE；NZCV+哨兵；洞边界；12 站串跑） |
| read_v95fp.py --self-test | **13 PASS / 0 FAIL**（h0 差窗 clean/dirty、D 路、锁、blind、zero、warning） |
| stage_v95fp.py --offline-final | **30 PASS / 0 FAIL**（layout 锚点、desc 自洽、旧包门禁、审计、overlaps） |
| stage_sim_test.py | **24 PASS / 0 FAIL**（假相机：A/B 装、幂等、依赖、旧包拒绝、baseline、新洞脏、cave 脏、半装、read --apply --snapshot/--h0 clean/dirty/D/CALLNONE/LOCK） |
| **合计** | **119 PASS / 0 FAIL** |

## 6. 风险 / 回滚

- **同 caver 0x2900 / 同洞 0x17800..0x17A00 互斥**（含 v95c9）；旧包 live → stage 拒绝 → **拔电池冷启动**。
- **同址**：0x383b40 / 0x389390 / 0x389be0 与 v95c9；0x389af0 与 v95drv 系；0x33d434 与 v95mini；0x381160 与 v95s16。
- **cave 872/872（pad 0）**：没有余量再塞站；修改任何一字节都要重 build+audit+Unicorn。
- **位掩码桶**：值域外回绕（s4c≥8→0、state≥16→0、9EC≥4 回绕）；已知值域内精确；用 `sum(hist)` 与 u268 的表交叉核。
- **`S+8C` 的 `+1` 掩码**：−1→0、0→1、5→6；其它负→7。
- **不改阈值 / 不 poke / 不写 NAND**：本包含 cave/洞写（仅经 EL3 写桩）与 12 个 B 补丁（每条 1 字），其余全只读。
- **回滚**：拔电池/完全断电冷启动（DRAM cave/hooks/洞清空）；不持久化。异常（黑屏/掉线/震动/USB 超时）→ 立即拔电池。
- **量**：`--apply` 读 512 B 洞 + 872 B cave ≈ 346 次 `0x48`；`--snapshot` 同。
- **诚实边界**：合成 sample 只验判读树；h0/h1 真实数未取；P1 下游 7 站未装；「纯录制窗」含前后空转（用 e390 归一化）。

*（u270 · 2026-12-17 · 只新建 `work/s9port/probe/v95fp/` + 本文件）*
