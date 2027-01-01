# round11 · u275 · v95cg — 一窗同采「状态 + PBLM 门 + 候选级 + 计数」上机计划 / 判读速查

> 2026-12-17｜u275-cgprobe｜**全程离线**：未连相机、未 `--apply`、未写 NAND。
> 只新建 `work/s9port/probe/v95cg/` 与 `work/round11/cg_probe_plan.md`。
> 地址口径：`file` = app 镜像偏移；VA = file + `0x1_1CA36000`；PA = VA + `0x3_00000000`。
> 回答 u274 §6.2 的下一枪：**候选 NULL 死在 PBLM 门（哪道）→ stage B → u32 → candidate 的哪一级**。

---

## 0. 一页纸（先看这 18 条）

1. **一个洞、三批 16 站、一窗读两次（h1−h0）**：状态（Y1，同 v95fp）+ PBLM 7 门（v95nx 同站）+ 候选级（新增 6 站）+ 计数（e390/call/commit/s16）。
2. **没有动任何阈值/任何行为**：全包只读；每站重放 stock 指令再回 next（SCAN 复合站重放 0x3806F0..0x380710 的判定）；不改 W5C80..8C / 0x3c / u32 LUT / 0.533。
3. **cave 872 B 用满**（code 872 = payload 872 = limit；pad 0；文件尾 0x2C68 = L96 起点不动）；**洞 0x17800..0x17A00** 105 字段。
4. **三批 A/B/C（8 / 5 / 4 desc，NEW=900 / 20 / 16 B）**：A = cave + Y1 + 6 门；B = patb + SCAN + PICK + CODE5 + N1A8；C = e390/call/commit/s16。
5. **批 A 批内 7 站**：Y1 `0x389AF0`、w27p `0x714AE4`、g3p `0x714B0C`、vap `0x714B34`、vcp `0x714B4C`、v6e `0x714B6C`、nb7c `0x714B7C`（后 6 站 = v95nx 的 6 个门站，**32-bit 总量桶，不分 face**）。
6. **批 B 5 站**：patb `0x714C28`；**SCAN 复合站 `0x3806EC`**（一个 stub 同时计 skip_score / skip_u32 / accept，并重放 u32 读 `0x3806F8..0x380708`）；PICK `0x380978`（0x380170 返回 null/non-null）；CODE5 `0x381904`；N1A8 `0x3811A8`（W03.bit3=0 支的 cbz null/non-null）。
7. **SCAN 是这包的核心**：`0x3806EC` 的 `ldrh w2,[x1,#0x14]`（record+0xC）→ `cmp #0x3c / b.hi` 记 **skip_score**；`0x380708 ldr w0,[x0,#0x8a8]`（block+0x628 u32）→ `cmp #1 / b.hi` 记 **skip_u32**；两滤都过（→0x380714）记 **accept**。**scan_total = skip_score+skip_u32+accept**（不另设 scan_n，省 12 B）。
8. **门 loss 恒等式（v95nx 口径，7 站足够）**：`w27p = g3fail + vafail + vcfail + v6fail + patb + nb7c`，其中
   `g3fail=w27p−g3p`、`vafail=g3p−vap`、`vcfail=vap−vcp`、`v6fail=v6e−nb7c`、`patb=patb`、`nb7c=nb7c`；
   `rest = vcp − v6e` 应 == patb（若不等，read 会给 warning）。**dfail 被砍**（它只拆 tfail=(v6e−dfail) 这一细分；不砍也能算 v6fail）。
9. **candidate funnel 读法**：`scan_total → skip_score / skip_u32 / accept → pick_null / pick_nn → code5`。
   - `accept=0` 且 skip_score 主导 → **候选 NULL 在 SCAN 级 = record+0xC>0x3c = s16 未 fill/0x7FFF** → 回 stage B/PBLM；
   - `accept=0` 且 skip_u32 主导 → **u32>1** → 回 stage B/PBLM；
   - `accept>0` 但 `pick_null` → 死在 0x380170 之前（去重/仲裁/候选表）→ 新问题，不在 PBLM；
   - `code5>0` 且 `pick_null>0` → 与 v95fp 的 s78=5 对得上（code5 叶 0x381904）。
10. **N1A8 是 W03.bit3=0 支**（`0x3811A4 → 0x3811A8 cbz x0 → 0x381A0C`）；若 `n1a8_null==pick_null` → 证实 NULL 走 0x3811A8 支（u196 的 W03.bit3=0）。**W03.bit3 本体没直采**（cave 不够）。
11. **v95nx 的 dfail/patb/v6e… 语义照抄**；**w27p 先重放 `str x22,[sp,#0x18]` 再计数**（w16 不碰）；其余门 stub 先计数再重放 stock。
12. **flags**：Y1/门/计数站 **0 标志写**（NZCV 前后一致，Unicorn 验）；候选分支站用 `cmp/tst/cset`，且其后到下一个 flag setter 前无 flag reader（静态逐条 + Unicorn 验）。
13. **cave 取舍（诚实）**：872 B 只能装 16 站。**未装（P1/候选）**：`0x3810D8`（N10D8）、`0x38106C`（mainret）、`0x381080`（W03.bit3）、`0x381118`/`0x381130`（0.533 门三分）、u32 4 档 hist、record+0xC hist、candidate table count、dfail、w27p 的 w16 桶、u32s/inv、elem/gate、D434/CALL 同拍。理由见 §7。
14. **同批两读**：装完三批 → **立刻读 h0（--snapshot）** → 电源周期 → 60p 录 10 s → 电源周期 → 服务模式 → **读 h1（--h0）**；**判读一律用 h1−h0**（本包全是计数/直方图，没有 last/环）。
15. **干净窗判据**：`e390_delta>0 ∧ y1_delta/e390_delta ∈ [0.70,1.02]`（同 v95fp）且无负差 → `CG_WINDOW_CLEAN`；否则 `CG_WINDOW_DIRTY`。分母用 `e390_delta`。
16. **判读一眼**：`conclusion` ∈ {`CG_WINDOW_DIRTY`, `CG_CAND_NULL_CODE5`, `CG_CAND_EMPTY_AT_SCAN`, `CG_CAND_EMPTY_AT_PICK`, `CG_GATE_DOM`, `CG_GATE_SPLIT`, `CG_STATE_8_DOM`, `CG_MIXED`}；codes 见 §4。
17. **验收**：build audit（218 insns，sp 0 写，flagsets 4，footprint 全 ok）· Unicorn **52 PASS** · read self-test **15 PASS** · stage --offline-final **30 PASS** · stage_sim **18 PASS** = **115 PASS / 0 FAIL**（`SELFTEST_v95cg.txt`）。
18. **互斥/回滚**：与 v95fp/v95nx/v95c9/… **同 cave 0x2900 + 同洞 0x17800** 互斥 → **必须拔电池冷启动**；stage 门禁会拒绝旧包 live；回滚 = 拔电池/完全断电；不写 NAND。

---

## 1. 站点 / 字段 / 字节（`build_v95cg.json` 的 `hooks` 为权威）

| key | file | stock | stock LE | hook_word | hook LE | entry_va | 批 | 采什么 |
|---|---:|---|---:|---|---:|---|---|---|
| y1 | `0x389af0` | `0xb9407b80` | `807b40b9` | `0x17f1e384` | `84e3f117` | `0x11ca38900` | A | **Y1 状态全套**（同 v95fp）：y1_n + s98/sb8/s8c/s4c/s78/sa4 各 8 桶 + state 16 桶 |
| w27p | `0x714ae4` | `0xf9000ff6` | `f60f00f9` | `0x17e3b7c0` | `c0b7e317` | `0x11ca389e4` | A | **w27pass**（w27 过门入口）；先重放 `str x22,[sp,#0x18]` |
| g3p | `0x714b0c` | `0xb9406ff0` | `f06f40b9` | `0x17e3b7bf` | `bfb7e317` | `0x11ca38a08` | A | **g3pass**（G3 通过后入口） |
| vap | `0x714b34` | `0x79402031` | `31204079` | `0x17e3b7be` | `beb7e317` | `0x11ca38a2c` | A | **vapass**（过 vA<vE） |
| vcp | `0x714b4c` | `0x51003929` | `29390051` | `0x17e3b7c1` | `c1b7e317` | `0x11ca38a50` | A | **vcpass**（过 vC<v10） |
| v6e | `0x714b6c` | `0x79400c27` | `270c4079` | `0x17e3b7c2` | `c2b7e317` | `0x11ca38a74` | A | **v6 终门入口**（deltafail+tfail） |
| nb7c | `0x714b7c` | `0x7900280f` | `0f280079` | `0x17e3b7c7` | `c7b7e317` | `0x11ca38a98` | A | **VALID plane0=v4 写点**（nb7c） |
| patb | `0x714c28` | `0x792b08e9` | `e9082b79` | `0x17e3b7a5` | `a5b7e317` | `0x11ca38abc` | B | **path B 命中**（npatB） |
| scan | `0x3806ec` | `0x79402822` | `22284079` | `0x17f208fd` | `fd08f217` | `0x11ca38ae0` | B | **SCAN 复合**：skip_score / skip_u32 / accept 三桶（见 §1.1） |
| pick | `0x380978` | `0xaa0003fb` | `fb0300aa` | `0x17f20878` | `7808f217` | `0x11ca38b58` | B | **PICK**：0x380170 返回 x0==0 → pick_null / !=0 → pick_nn；重放 `mov x27,x0` |
| code5 | `0x381904` | `0x528000a0` | `a0008052` | `0x17f204a0` | `a004f217` | `0x11ca38b84` | B | **code5 叶**（`mov w0,#5`）次数 |
| n1a8 | `0x3811a8` | `0xb4004320` | `204300b4` | `0x17f20680` | `8006f217` | `0x11ca38ba8` | B | **N1A8（W03.bit3=0 支）**：x0==0 → n1a8_null（→0x381A0C）；!=0 → n1a8_nn（→0x3811AC） |
| e390 | `0x389390` | `0xa9b553f3` | `f353b5a9` | `0x17f1e612` | `12e6f117` | `0x11ca38bd8` | C | e390_n 入口计数（同 v95fp 站） |
| call | `0x389be0` | `0xf9479300` | `009347f9` | `0x17f1e407` | `07e4f117` | `0x11ca38bfc` | C | call_n（同 v95fp 站，仅计数） |
| commit | `0x383b40` | `0x39158001` | `01801539` | `0x17f1fc38` | `38fcf117` | `0x11ca38c20` | C | commit_n（写 ctx+560=9） |
| s16 | `0x381160` | `0x97fff380` | `80f3ff97` | `0x17f206b9` | `b906f217` | `0x11ca38c44` | C | s16_n；exit 重放 **BL 0x37DF60**（x30 回 cave → b next） |

- **所有 hook 入口都在 cave 内的 stub 首字节**（entry_off=0）；hook word = `b entry_va`。
- **SCAN 复合站**（`0x3806EC` 起 120 B）**不是单条重放**：它重放 `ldrh w2,[x1,#0x14]`，后按 stock 走向分别重放 `0x3806F8..0x380708` 的 u32 读（`ldr x13,[sp,#0xb0]; add x13,x13,x0; ldr x14,[sp,#0xa8]; add x13,x14,x13,lsl #2; ldr w0,[x13,#0x8a8]`）并**保持 w0=u32 值、w2=record+0xC 原样**进入 0x380714；skip 支跳 0x3807d0。x13/x14/x15/x16/x17 在本函数未被使用（整函数扫过）→ clobber 安全。
- **candidate 级未装**：`0x3810D8`（n10d8）、`0x38106C`（mainret）、`0x381080`（W03.bit3）、`0x381118`/`0x381130`（0.533 门 code0/1/4）、u32 4 档 hist、record+0xC hist、candidate table count、dfail、w16 桶、u32s/inv、elem/gate、D434/CALL 同拍 —— 见 §7 取舍。

### 1.1 洞布局（PA `0x4_1A017800`，0x17800..0x17A00；105 字段）

| 区间 | 内容 |
|---|---|
| `0x000..0x083` | **Y1（同 v95fp 同址）**：y1_n @0x000；s98_h[8] @0x004；sb8_h[8] @0x014；s8c_h[8] @0x024（先 +1 再 &7）；s4c_h[8] @0x034；s78_h[8] @0x044；sa4_h[8] @0x054；st_h[16] @0x064（&15） |
| `0x084..0x0B3` | **SCAN 复合**：skip_score @0x088、skip_u32 @0x08C、accept @0x090。`0x084 scan_n`、`0x094..0x0A3 u32h_0..3`、`0x0A4..0x0B3 rech_0..3` 在 layout 里但**未装，恒 0** |
| `0x0C0..0x0FF` | **候选级**：pick_nn @0x0C0、pick_null @0x0C4、code5 @0x0C8、n1a8_nn @0x0D4、n1a8_null @0x0D8。其余（mainret_*/n10d8_*/found*/b3_*/code0/1/4）**未装，恒 0** |
| `0x100..0x11F` | **PBLM 7 门**：w27p @0x100、g3p @0x104、vap @0x108、vcp @0x10C、v6e @0x114、patb @0x118、nb7c @0x11C。`0x110 dfail` 未装（恒 0） |
| `0x140..0x14F` | **计数**：e390_n @0x140、call_n @0x144、commit_n @0x148、s16_n @0x14C |

> `layout` 105 字段 = 上述全部（含未装字段，read 会读出来检查恒 0）；**`ACTIVE` = 16 站写的 61 个字段**（read 的 `INACTIVE` 列表 = 其余 ~44）。
> 读洞：`read_v95cg.py --apply` 只读 512 B（0x17800..0x17A00）+ cave 872 B。

### 1.2 字节 / 哈希（v9.5-cg）

| 项 | 值 |
|---|---|
| probe_hash | `44e821ab6a977a231604394fe58fa93ee064c9ab4f78ddbda141f91d2a077d2f` |
| cave code / payload sha256 | `e86e431f7c21a523e540bd3986e6e77aee67390aec000eda46626f12f0a4e871`（code = payload，872 B，pad 0） |
| cave file / VA / PA | `0x2900` / `0x1_1CA38900` / `0x4_1CA38900`；limit `0x2C68` |
| 批 A | 8 desc（cave + 7 站）；NEW **900 B** sha `20b17abc…`；DESC 128 B sha `4c71e062…`；EXP sha `ad8ffdff…` |
| 批 B | 5 desc（patb/scan/pick/code5/n1a8）；NEW **20 B** sha `ebfa003c…`；DESC 80 B sha `52d24fcf…`；EXP sha `f47225dc…` |
| 批 C | 4 desc（e390/call/commit/s16）；NEW **16 B** sha `8966499b…`；DESC 64 B sha `241237a8…`；EXP sha `59a8a210…` |
| 洞 | 0x17800..0x17A00（`read_span`）；105 字段；`read_len` 512 B |
| 站点 / 批 | 16 / A 7 + B 5 + C 4 |
| 旧包元数据 | PREVS 动态扫描（含 v95fp / v95nx / v95c9 / v95drv / …，≥25 个）+ `prev_v93b`；**不内嵌 restore** |

---

## 2. 上机命令（同批两读：6 项 + g3thr_100 → cg A → cg B → cg C → 读 h0 → 电源周期 → 60p 录 10 s → 电源周期 → 服务 → 读 h1）

> **⚠ 同 cave 0x2900 + 同洞 0x17800..0x17A00 互斥**（与 v95fp/v95nx/v95c9/… 同址）⇒ **必须拔电池冷启动**。
> 所有 `--apply`：服务模式 ARM → 按一次快门/短录触发写桩 → 等 DONE/APPLIED；同一 boot 内完成。
> 前置 6 项 + g3thr_100 **与 v95fp 完全相同**（同补丁栈）。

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

cd work/s9port/probe/v95cg
PY=../../../../.venv-mac/bin/python

# 9) cg 批 A（cave + Y1 + w27p/g3p/vap/vcp/v6e/nb7c；8 desc；NEW=900 B）
$PY stage_v95cg.py --plan-only
$PY stage_v95cg.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=8；cave=pkg；A 7 站=pkg；B/C=stock
# 10) cg 批 B（patb/scan/pick/code5/n1a8；5 desc；NEW=20 B）
$PY stage_v95cg.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#    期望：APPLIED=5；A+B 12 站均 pkg
# 11) cg 批 C（e390/call/commit/s16；4 desc；NEW=16 B）
$PY stage_v95cg.py --apply --batch c --wait-done 60 --allow-baseline-mismatch
#    期望：APPLIED=4；16 站全 pkg；cave=pkg

# 12) ★ 立刻读洞 h0（第一读；不要再录/不要再触发）
$PY read_v95cg.py --apply --mode 60p_rec --snapshot <workdir>/work/round11/cg_read_h0.json
#    看 cave_ok=True；h0 的 y1_n/skip_score 可能非 0（安装期触发）—— 后面做差

# 13) 电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p：不预览；AF-C 不半按、目标动、F1.8；录 10 s → 停止
# 14) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读 h1（差窗）
$PY read_v95cg.py --apply --mode 60p_rec \
  --h0 <workdir>/work/round11/cg_read_h0.json \
  --out <workdir>/work/round11/cg_read_h1.json
```

- `--flags 1`：NOP-1/NOP-2/g3thr_100 用；本包 `_arm_batch` 内部已写 `MB_FLAGS=1`。
- 回读校验：cave PA `0x4_1CA38900` 起 872 B = `cave_v95cg_merged.bin`；16 站 hook 字见 §1。
- A+B+T0 常 `t0_63=0xFFFF` ⇒ 需 `--allow-baseline-mismatch`；正常录制**不要** `--allow-stale`。
- **回滚**：拔电池/完全断电冷启动即清 DRAM cave/hooks/洞；不写 NAND、不持久化；异常立即拔电池。
- 三批顺序（`--batch auto` 会自动按 A→B→C 走；显式逐批更稳，每批等 `--wait-done`）。
  中途失败：**不要**接着装后批（门禁会拒）；补装可用同一 `--batch`（已装站会被 skip）；半装混合态 → 拔电池冷启动重来。

---

## 3. 读侧（`read_v95cg.py`）

- 字段来自 `build_v95cg.json layout`；`--h0` 差窗：对**所有字段**逐项 h1−h0（本包无 last/环，全计数/直方图）。
- 窗口干净：`e390_delta>0 ∧ y1_delta/e390_delta ∈ [0.70,1.02]` 且无负差 → `CG_WINDOW_CLEAN`（`clean_ok=True`）。
- `--snapshot h0.json` 存 `fields`/`raw_hex`/`raw_sha256`/`cave_ok`；`--h0` 读回做差。
- `--raw FILE --cave-file FILE [--h0 ...]`：离线重放（可用于 synth/复算）。
- **注意（u271/u273 教训）**：本包没有 last/环字段 → **全部用 h1−h0** 即可，不存在「last 必须 h1 绝对值」的坑。
  但 `warnings` 里的 `n1a8_null != pick_null` 只有在 `pick_null` 可能为 0 的窗口才需看绝对值。
- 判读自动给：`verdict.conclusion`、`verdict.codes`、`verdict.reasons`、`verdict.next`、`analysis.gate_parts`/`gate_shares`/`ratios`。
- 派生恒等式：`scan_total = skip_score+skip_u32+accept`；`gate_parts` 之和应 == `w27p`（差 > max(8,2%) → warning）。

---

## 4. 判读速查（30 秒）

### 4.1 先看 `conclusion`（枚举）

| conclusion | 含义 | 下一步 |
|---|---|---|
| `PROBE_BLIND` | cave 读回 != 本包 → 不可判读 | 重跑 stage；确认 cave 未被旧包覆盖 |
| `NO_HOOKS_HIT` | 全 0：没触发（安装/时间窗） | 先查 stage APPLIED、h0 是否非零 |
| `CG_WINDOW_DIRTY` | h1−h0 不像纯录制窗 | 看 e390/y1 是否 0 / 负差 / y1/e390 离线 |
| `CG_CAND_NULL_CODE5` | **候选 NULL 走到 code5（s78=5 的机理链）** | 看 codes 里 `CG_CAND_EMPTY_AT_*` 与 `[GATE loss]` |
| `CG_CAND_EMPTY_AT_SCAN` | accept=0（两滤全踢） | 看 skip_score vs skip_u32 谁主导 → 回 PBLM/u32 |
| `CG_CAND_EMPTY_AT_PICK` | accept>0 但 pick_null（0x380170 返回 0） | 去重/仲裁/候选表（非 PBLM）→ 下一包 |
| `CG_GATE_DOM` | 某道 PBLM 门 loss 占比 ≥40% | 看 `gate_dom`（g3fail/vafail/vcfail/v6fail/patb/nb7c） |
| `CG_GATE_SPLIT` | 门 loss 分散 | 看 `[GATE loss]` 各段 |
| `CG_STATE_8_DOM` | 无候选/无门读，state 8 主导 | 看 [Y1] |
| `CG_MIXED` | 其它 | 按 reasons 逐项 |

### 4.2 codes 字典（read 自动打）

- 窗口：`CG_WINDOW_CLEAN` / `CG_WINDOW_DIRTY` / `CG_WINDOW_NOH0`
- 状态：`CG_STATE_8_DOM`（st_mode=8）、`CG_STATE_ACTIVE`（1..6）、`CG_STATE_IDLE`（0）、`CG_STATE_S98_LOCK`（5/6）、`CG_STATE_S98_3_4`（3/4）
- 门：`CG_GATE_G3_DOM` / `CG_GATE_VA_DOM` / `CG_GATE_VC_DOM` / `CG_GATE_V6_DOM` / `CG_GATE_PATHB` / `CG_GATE_NB7C`（各 ≥40% w27p）、`CG_GATE_SPLIT`、`CG_GATE_V6_FAIL_GE50`
- 候选：`CG_CAND_EMPTY_AT_SCORE_SKIP`、`CG_CAND_EMPTY_AT_U32_SKIP`、`CG_CAND_EMPTY_AT_PICK`、`CG_CAND_ACCEPT_GT0`、`CG_SKIP_SCORE_DOM`（≥80% scan）、`CG_SKIP_U32_DOM`、`CG_CAND_NULL_CODE5`、`CG_CAND_NONNULL`、`CG_NULL_VIA_1A8`（pick_null==n1a8_null, n1a8_nn=0）、`CG_1A8_NONNULL`
- 计数：`CG_CALL_NONE`、`CG_CALL_ANY`、`CG_COMMIT_EQ_CALL`、`CG_S16_ANY`、`CG_E390_RATIO_OK` / `CG_E390_RATIO_OFF`
- 其它：`PROBE_BLIND`、`NO_HOOKS_HIT`

### 4.3 一枪判定树（先 `conclusion`，再人工复核）

```
1) 先看 CG_WINDOW_CLEAN 与 [Y1]：st_mode? s98_mode? s78?  →「状态是不是又是 state8 / s98 哪档」
2) 看 [GATE loss]：g3fail / va / vc / v6fail / patb / nb7c 各占 w27p 多少。
   · v6fail 大（u274 的 g3thr 轮 35%）→ v6 终门（v6≠0）主导：要 v6/v8 桶 → 下一包
   · patb 大 → path B
   · g3fail 大 → 证实 G3 主嫌
   · 都不是 → CG_GATE_SPLIT，看 rest(vcp−v6e)（应≈patb）
3) 看 [SCAN]：total=scan_total；skip_score % / skip_u32 % / accept %；
   · skip_score 绝对多数 + accept=0 → 「record+0xC>0x3c = s16 invalid/未 fill」是直接原因
     → 与 nb7c/门 loss 对账：nb7c 占比 0.008% 级时，zone 91 格期望 <0.1 valid → 候选必空。
   · skip_u32 绝对多数 → u32>1（block+0x628）
   · accept>0 而 pick_null → 候选表/去重/仲裁（不是 PBLM）
4) 看 [CAND]：pick_null / pick_nn；code5；n1a8_null。
   · pick_null>0 且 code5≈pick_null → 与 v95fp s78 全 5 对上；
   · n1a8_null==pick_null → NULL 走 0x3811A8 支（W03.bit3=0 一致）。
5) 看 [CNT]：e390 / call / commit / s16 与 v95fp 对（call=commit 等）。
```

### 4.4 对账 / warning（read 会报）

- `scan_total = skip_score+skip_u32+accept`（恒等，定义）。
- `g3fail+vafail+vcfail+v6fail+patb+nb7c == w27p`（不等 → warning + 看 `rest=vcp−v6e`；`rest` 应==patb）。
- `sum(s78_h) == y1_n`；`commit<=call`；`n1a8_null==pick_null` 否则 `n1a8_null!=pick_null` warning（bit3=1 支或路径分叉）；`code5<=pick_null`。
- 预期量级（v95fp 同窗）：y1≈1178、e390≈1356、call≈143、commit≈143、s16≈2、state8≈843（71.6%）、s78=5 全。

---

## 5. 验收数字（`SELFTEST_v95cg.txt`）

| 项 | 结果 |
|---|---|
| build_v95cg.py | OK：cave code 872 / payload 872 / limit 872（pad 0）；A 8 desc NEW 900 DESC 128；B 5 desc NEW 20 DESC 80；C 4 desc NEW 16 DESC 64；probe_hash `44e821ab…` |
| 静态 audit | **218 body insns**；sp 写 **0**；标志写 4（SCAN 2 / PICK 1 / N1A8 1，均先消费后无 flag reader）；**footprint 全 ok**（touched ⊆ hole，dc 覆盖） |
| unicorn_test.py | **52 PASS / 0 FAIL**（Y1 6 直方图+state/掩码回绕/NZCV；7 门计数+重放；SCAN 3 支+u32 读+边界 0x3c；PICK null/nn；CODE5；N1A8 两支；E390/CALL/COMMIT/S16；哨兵寄存器+NZCV；洞边界；16 站串跑） |
| read_v95cg.py --self-test | **15 PASS / 0 FAIL**（fields roundtrip、h0 差 CLEAN/DIRTY、skip_u32 主导、accept→pick、g3 主导、blind、zero、warning、inactive=0） |
| stage_v95cg.py --offline-final | **30 PASS / 0 FAIL**（三批 desc、layout 锚点、旧包门禁、审计、overlaps、branch 落点、BL 重放） |
| stage_sim_test.py | **18 PASS / 0 FAIL**（假相机三批装、幂等、依赖、旧包拒绝、baseline、新洞脏、cave 脏、半装、read --apply/snapshot/--h0 CLEAN/DIRTY） |
| **合计** | **115 PASS / 0 FAIL** |

> 快速复跑：`cd work/s9port/probe/v95cg && for c in "build_v95cg.py" "read_v95cg.py --self-test" "unicorn_test.py" "stage_v95cg.py --offline-final" "stage_sim_test.py"; do ../../../../.venv-mac/bin/python $c; done`
> 全量输出见 `SELFTEST_v95cg.txt`；`build_v95cg.log` 有 build 摘要。

---

## 6. 风险 / 回滚 / 互斥 / 不投

- **互斥**：同 cave `0x2900..0x2C68` + 同洞 `0x17800..0x17A00`，与 v95fp/v95nx/v95c9/v95drv/v95g2/v95pb/… 全部互斥 → **安装前必须拔电池冷启动**（stage 门禁会拒绝旧包 live；不内嵌旧包恢复）。
- **回滚**：拔电池 / 完全断电冷启动（清 DRAM）→ 恢复 stock（无 NAND 写、无持久化）。若异常（黑屏/掉线）立即拔电池。
- **stage 门禁**：361+T0 baseline（`--allow-baseline-mismatch` 可越过）；v93b 残留检查；旧包 live 拒绝；批 A 洞必须全 0（`--allow-stale` 可越过但污染）；批 B/C 需前批已装；desc live ∈ {stock, 本包}；回读校验后 ARM；`STATUS!=0` 拒绝继续。
- **风险点**：① 三批 + 多次 ARM；每批都要按一次快门触发写桩（`--wait-done 60`），**一定要看 APPLIED** 再继续；② `SCAN`/`PICK`/`N1A8` 是**分支站**，改写了控制流（重放判定）；已用 Unicorn 逐支验证 + 静态 flag 审计，但没有真机验证；若任何站有偏差 → 可能表现「候选流程异常」。这是本轮最大未知（局限：Unicorn 是单站模拟，不是全函数/全核）；③ cave 872 B 用满，无余量，**不能再加站**；④ 与 v95fp 共用站（y1/e390/call/commit/s16）但 hook 字不同 → 不会误判成旧包（cave 状态分类优先）。
- **不投**：不改任何阈值（W5C80..8C / 0x3c / u32 LUT / 0.533 / 2·area / |s16| 门）；不改 `0x3810D4`/`0x381904`；不改 41×19；不搬 S9 的 5C96/5C98；不动 S+A4/desc/block；不写 NAND；不乱发 `--allow-stale`。
- **已知风险（读）**：h1−h0 必须**同批**（装完立刻读 h0 → 录 → 读 h1）；若读数出现负差 → `CG_WINDOW_DIRTY`，不要判读。

---

## 7. 取舍 / 未采（诚实清单，u274 §6.2 对照）

| u274 建议 | 本包 | 原因 |
|---|---|---|
| `0x3806F4` score-skip 计数 | ✅（并入 SCAN 复合站，0x3806EC 处的 `cmp #0x3c / b.hi`） | 省一整个站 |
| `0x380710` u32-skip | ✅（同一个 SCAN stub） | 同上 |
| `0x380974` pick0 | ✅（PICK 0x380978，x0==0→pick_null） | |
| `0x381904` code5 叶 | ✅ | |
| `0x3811A8` | ✅（n1a8_null/n1a8_nn） | |
| `0x3810D8` | ❌ 未装 | cave 872 满；W03.bit3 未直采，n1a8_null==pick_null 可间接确认 bit3=0 支 |
| 候选表数（0x3807CC 附近） | ❌ 未装 | 只有 accept（→0x380714 的数），非「插入数」；cave 不够 |
| u32 4 档 hist | ❌ 未装 | 只有 `skip_u32` 计数；cave 不够 |
| `record+0xC` hist | ❌ 未装 | 只有 `skip_score` 计数；cave 不够 |
| PBLM 门 5–8 桶 | ✅ 7 门（w27p/g3p/vap/vcp/v6e/patb/nb7c） | 足够做完整 loss 恒等式；**dfail 砍**（只拆 tfail 细分） |
| y1 / e390 / call / commit / s16 计数 | ✅ | y1 由 Y1 站；另 4 个 C 批 |
| `0x38106C` mainret | ❌ | P1；cave 不够 |
| `0x381080` W03.bit3 | ❌ | P1；cave 不够 |
| 0.533 门计数 / u32 窗和 | ❌ | P1；cave 不够 |
| 状态 | ✅ Y1 全套（同 v95fp：s98/sb8/s8c/s4c/s78/sa4/st16） | |
| 门站 w16 桶 / v6 桶 / u32s / inv / elem / gate | ❌ | v95nx 已有；本包只做「同窗」的 8 门总量 |

> 一句话：**cave 872B 只够 16 站；本轮把「状态 → PBLM 门（7 门 loss）→ SCAN 两滤 → pick → code5」这条链一次采齐，**
> 其余（W03.bit3 支、0.533 门、hist、mainret）留给下一包（若本轮显示 SCAN 两滤/门 loss 已定则不必）。
