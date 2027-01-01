# round11 · v9.5-evf2 安全版 A1 运行期 eSM 探针上机计划（6 站点两批；60p 主判 + 30p 正对照）

> 2026-12-15｜探针包：`work/s9port/probe/v95evf2/`（README/NOTES/SELFTEST 均已备）。
> 纯离线构建完成（未连相机、未安装、未运行 `--apply`、未写 NAND）。本计划只给上机步骤/判读/风险；真机操作按 SOP + 用户授权，异常立即拔电池。
> 背景：`work/s9port/probe/v95evf/`（u150）批 B（DISP+CARRIER+FRAME）2026-12-15 22:30 真机黑屏重启；本包**删除 CARRIER/FRAME**，
> 保留已验证不崩的 C/D/A/B + 纯 DRAM 的 DISP + 安全 MON 一致性点。机制依据：`work/round11/evf_lefthalf_fix.md`（u148）§4/§7；
> `work/a1_decouple/README.md`、`monitor_89e31c_disasm.txt`、`preflight_a1.py`；`analysis/398/421`。

## 0. 目标与当前配置

- **目标**：在 `361+T0+A0 + SDM18+0x8E + NOP-1 + NOP-2 + A1` 配置下，live 抓取回答：
  - **A. A1 为什么没修好取景（运行期 eSM）**：C 构造器（`0x84C470`，预览，opcode 0x65/0x64）实际读到的 req 三元组与 drive eSM 是 **42（movieCtx/SDM18）**还是 **46（snapshot/SDM10 h1v3）**；
    C 的 `p10/p18` 两份对象 eSM（movieCtx 运行期三代）是否同为 42/46；D（`0x84E1A0`，文件链）是否仍 snapshot+46；A（`0x4EBDA0`）/B（`0x4EC180`）实际 eSM；
    dispatcher（`0x89F2A0`）把 `req+0x10/+0x18/+0x20` 拷到 `ctx+0xB8/+0xC0/+0xC8` 的三份指针/eSM 与按拍 42/46 序列。
  - **B. monitor 一致性检查**：`0x89E31C` 一致性块（`0x89E358` 比较点）的 4 个 getter 返回值、比较是否通过（`mon_eq`）、比较的两指针；
    判断 A1 三槽是否同代/是否可能走 `0x89E364`。
  - **C. 不做 3042/LDIV/MONI/frame_desc/显示缓冲**：CARRIER/FRAME 已删除；3042 载体请用服务模式 `af_read` 或行为实验。
- **真机当前配置（任务书）**：刚拔电池清空（无补丁）。下一轮完整序列：
  **拔电池冷启动 → G1 桩 → 361 A/B → T0 → A0 → SDM18+0x8E → NOP-1 → NOP-2 → A1 → 本包批 A → 批 B → 录 60p 10 s → 电源周期 → 服务模式 → 读**。
- **探针**：6 站点两批（A = cave + C/D/A/B；B = DISP + MON）；cave **864 B code / 864 B payload**（limit 872 B，余 8 B；`0x2900..0x2C60`，不碰 L96）；
  洞 `0x17800..0x17A00`（57 字段；行 5..7 保留）；probe_hash=`b59168b651bde386099fdb40d1dbe5bfb3386f16dc2532afa59309c8781968c8`；
  cave sha=`604fcfbb53114b1b1e94e8f9387852b4a9950e700758e06dce8e0727271681f0`。
- **参考读数（前序，非本探针）**：A1 后取景仍左半；`preflight_a1.py` 服务模式读 movieCtx/snapshot eSM=0、C 槽 NEW/D 槽 OLD；
  当前 60p 取景左半宽 ~3042/6084；u148 旧基线 LDIV h=2（3050/3042/2052）；417 真机 DISP+0x210=`0xC_9F2F6D00`、+0x230=`0xD_A7636E00`。

## 1. 站点 / 字段 / 字节 / 哈希速查

| 站点 | file / PA | stock → next（LE） | hook LE | 批次 | 判读用途 |
|---|---|---|---|---|---|
| **C** | `0x84c554` / `0x4_1D282554` | `ldr w0,[x19,#0xfc]` `60fe40b9` → `0x84c558` | `ebd8de17` | A | C 构造器三 literal+req 组装后：opcode、p10/p18/drive、drive eSM、p10/p18 eSM、kind/fps、42/46、末/变化 |
| **D** | `0x84e260` / `0x4_1D284260` | `stp wzr,wzr,[sp,#0x98]` `ff7f1329` → `0x84e264` | `dad1de17` | A | D 构造器（文件链）：req 三元组、drive eSM、kind、42/46、末/变化 |
| **A** | `0x4ebeac` / `0x4_1CF21EAC` | `add x0,sp,#0x50` `e0430191` → `0x4ebeb0 bl 0x8402F0` | `eb5aec17` | A | A 构造器唯一提交点前：req=sp+0x50；op/kind/drive/eSM/42/46 |
| **B** | `0x4ec1f8` / `0x4_1CF221F8` | `str wzr,[sp,#0x68]` `ff6b00b9` → `0x4ec1fc bl 0x8402F0` | `335aec17` | A | B 构造器唯一提交点前：req=sp+0x20；op/kind/drive/eSM/42/46 |
| **DISP** | `0x89f554` / `0x4_1D2D5554` | `str x0,[sp,#0x220]` `e01301f9` → `0x89f558 cbz` | `778ddd17` | B | dispatcher 三份拷贝后：req+0x20 eSM 末/变化/42/46；ctx b8/c0/c8 三份指针/eSM |
| **MON** | `0x89e358` / `0x4_1D2D4358` | `cmp w24,w23` `6b17031f` → `0x89e35c ccmp` | `2b92dd17` | B | monitor 一致性比较点：4 个 getter 值、比较通过次数、ctx+0xC0/+0xC8 两指针 |

> 完整 PA/stock_hex/hook_word 见 `work/s9port/probe/v95evf2/build_v95evf2.json hooks`。cave VA `0x1_1CA38900` / PA `0x4_1CA38900`。
> **已删除**：CARRIER `0x89F320`（MMIO）、FRAME `0x8402F8`（frame_desc 解引用）——本包不读任何 `0x1600xxxx`/`0x1648xxxx` 或 `frame_desc` 表。

- **洞布局**：`0x17800` 行0 C；`0x17840` 行1 D；`0x17880` 行2 DISP；`0x178c0` 行3 A+B；`0x17900` 行4 MON；`0x17940..0x179ff` 行5..7 保留（0）。57 字段完整见 `build_v95evf2.json layout`。
- **批哈希**：
  - 批 A：5 desc（cave+C/D/A/B）/ NEW=880B `f68d875a638535cbb42da21ff6bf08c0ba4fd7480ccced0f47a903e676f1d616` / DESC=80B `de528811ef76c7f7ad0af6a6c9550633ab9b1b5fec6ab094e5af960d40e6f552`；
  - 批 B：2 desc（DISP+MON）/ NEW=8B `22a3c869b2031c5dc3bc13a3890f91e837bf97f9224e3187546d0b43c1478b69` / DESC=32B `b632f61e97f6c3810ec8030ef29fae6e1e37c034efa592bea4eb5735375bccba`。
- **cave**：`0x2900..0x2C60`（864 B；limit 872 B，余 8 B；不碰 L96 `0x2C68..0x2E18`）。与 **v95prov/v95postgate/v95mini6/.../v94a/v95evf 同址互斥**，且 v93b1/v93b2 hook live 也保守拒绝 ⇒ **必须拔电池冷启动**。
- **eSM 语义速查**：C/D 的 `drive = req+0x20`；C 期望 `movieCtx+0x78=0x1_15D28F58`（p10=`+0xD8=0x1_15D28FB8`，p18=`+0xA8=0x1_15D28F88`）；
  D 期望 `snapshot+0x78=0x1_11F2BDA8`（p10=`0x1_11F2BE08`，p18=`0x1_11F2BDD8`）；eSM=`[ptr+0x1C]`。
  C 额外采 `c_e10=[p10+0x1C]`、`c_e18=[p18+0x1C]`（A1 后为 movieCtx `+0xF4/+0xC4` 的运行期 eSM）。
- **monitor 语义速查**：`0x89E31C` 取 `ctx+0xC0(=req+0x18)`、`ctx+0xC8(=req+0x20)`，调 `0x83D770(1/2)` 得 `w24/w22`（c0）与 `w23/w0`（c8）；
  `0x89E358 cmp w24,w23` + `0x89E35C ccmp w22,w0,#0,eq` + `0x89E360 b.eq 0x89E464`；相等走 `0x89E464`、不等走 `0x89E364`。

## 2. 上机命令（完整序列；冷启动；不写 NAND）

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（清 DRAM cave/hooks/洞；本包与 v95prov/.../v94a/v95evf 同址 0x2900 互斥，v93b hook 必须已清）
# 1) G1 装 EL3 写桩（必须 RESULT: PASS）
$PY work/ctl/install_resume.py --stub work/el3warm/stub_write_0820c300.bin

# 2) 361 A/B
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch A
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_361.json --apply --batch B
# 3) T0 门
$PY work/run_802/stage_pkg.py --pkg work/a12w_sdm10/build_t0.json --apply --batch A
# 4) A0
$PY work/run_802/stage_pkg.py --pkg work/a0_area/build_a0_area.json --apply --batch A
# 5) SDM18+0x8E 0→1（PA 0x4_1EAF99EE）
$PY work/run_802/stage_pkg.py --pkg work/sdm18_8e/build_sdm18_8e.json --apply --batch A
# 6) NOP-1 @0x37DCE8（PA 0x4_1CDB3CE8；60090054→1f2003d5；--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_37dce8/build_nop_37dce8.json --apply --flags 1
# 7) NOP-2 @0x38969C（PA 0x4_1CDBF69C；a0150054→1f2003d5；--flags 1）
$PY work/run_802/stage_pkg.py --pkg work/nop_dup_38969c/build_nop_dup_38969c.json --apply --flags 1
# 8) A1（24 B，3 desc 同批原子；C 槽→movieCtx 三元组；必要时先 preflight_a1.py --apply）
$PY work/run_802/stage_pkg.py --pkg work/a1_decouple/build_a1_decouple.json --apply
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=3；C 槽 ALL NEW / D 槽 ALL OLD

# 9) 本包批 A（cave+4 构造器站；5 desc；NEW=880B；cave=864B）
cd work/s9port/probe/v95evf2
$PY stage_v95evf2.py --plan-only
$PY stage_v95evf2.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=5；cave=pkg；A 4 站点=pkg；B 2 站点=stock；新洞预读全 0。
# 10) 本包批 B（DISP+MON；2 desc；NEW=8B；依赖批 A cave/站点已装）
$PY stage_v95evf2.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=2；A/B 站点均 pkg；cave=pkg。

# 11) 触发完成：电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p
#     AF-C 不半按 + 目标动 / F1.8 / 10 s（与 r5/mini6 同姿势）→ 停止
# 12) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读（洞 + cave）
$PY read_v95evf2.py --apply --mode 60p --out <workdir>/work/round11/evf2_read_60p.json
# 13) 事后只读复核（推荐）：A1 槽/C/D/eSM
$PY <workdir>/work/a1_decouple/preflight_a1.py --apply
```

- **说明**：`--allow-baseline-mismatch` 因 A+B+T0（无 361 批 D）常 `t0_63=0xFFFF`；批 A 新洞非零默认拒绝，**正常录制不要加 `--allow-stale`**。
- **录后回读建议**：NOP-1 `0x4_1CDB3CE8=1f2003d5`、NOP-2 `0x4_1CDBF69C=1f2003d5`、SDM18 `0x4_1EAF99EE=1`、A1 C 槽 `0x4_1D282740/748/760` = movieCtx 三元组；
  本包 cave `0x4_1CA38900` 起 864B sha `604fcfbb…`；站点 hook 字见上表。
- **若安装/录制中异常（黑屏/掉线/震动/USB 超时/2380）**：**立即拔电池**，不要反复重试、不要留在服务模式读。
  - 若异常发生在**批 A**：与 v95evf 批 A 同址却崩，说明问题不在 CARRIER/FRAME，需停线复盘（不要继续）；
  - 若异常发生在**批 B**：DISP/MON 二选一；拔电池后可按 §4 回退（只装批 A 录 60p 读，先拿 A1 主结论）。

## 3. 判读速查

先看 `read_v95evf2.py` 输出的 `verdict.conclusion / a1 / d / disp / mon / codes / reasons / warnings / hypotheses / next`，再看 `analysis.c/d/a/b/disp/mon`。完整规则见 README_v95evf2 §6。

### 3.1 60p 主判

| 输出 | 含义 | 下一步 |
|---|---|---|
| `A1_EFFECTIVE__DISP_42_46_ALT`（或 `__PHASES`） | C 已指 movieCtx 且 drive eSM=42（p10/p18 也 42）；D 仍 snapshot+46；dispatcher 42/46 按拍交替/分阶段；ctx 三份一致且同代；MON 一致 | **A1 在 C 的 eSM 层已生效**；取景仍左半 ⇒ 病灶不在 C 的 drive_info eSM（查显示源窗口/生产者/3042 载体；走安全通道） |
| `A1_MOVIECTX_ESM46__DISP_42_46_ALT` | C 三指针已是 movieCtx，但 `[movieCtx+0x78+0x1C]`=46（不是 42） | preflight 的“movieCtx eSM=42”在录制期不成立；A1 不会把 C 变 42；看 `c_e10/c_e18` 与活动行 eSM/T0 |
| `A1_LOST__DISP_46_ONLY` | C 仍 snapshot 旧三指针 + eSM=46 | A1 槽未生效/跨电源周期丢失/未原子安装；先 preflight 回读 C/D 槽再重装；**不要据此判 A1 有效性** |
| `A1_MIXED_PTRS__…` | C 三指针半新半旧（危险：`0x89E31C` 混合态） | 立即回滚 A1/拔电池，重装 24B 同批；勿判行为 |
| `A1_NOT_OBSERVED__…` | C 未命中（c_n=0） | 查预览 C 是否运行/录制/装好；看 D/A/B/DISP 是否命中；重跑 |
| `PROBE_BLIND` / `NO_HOOKS_HIT` | cave 未装/洞全 0 | 核对 stage 回读（cave=pkg、A/B 站点=pkg）与冷启动；勿在盲态判读 |
| `30P_CONTROL_*` | 30p 对照（`--mode 30p`） | 见 §3.2 |

**A1 / eSM 期望（60p 当前 A；A1 生效后）**：
- `C`：`req=movieCtx`（p10 `0x1_15D28FB8` / p18 `0x1_15D28F88` / drive `0x1_15D28F58`），eSM 全 42（`c_n42>0, c_n46=0`）；
  `c_e10=c_e18=42`（`A1_MOVIECTX_COPIES_42`）；`c_op∈{0x65,0x64}`、`c_fps=60`；
- `D`：`req=snapshot`（`0x1_11F2BE08/BDD8/BDA8`），eSM 全 46（`d_n46>0`），`d_op=0x68`；
- `A/B`：`drive=0x1_15D28F58`，eSM 全 42，`a_op∈{0x67,0x64}`、`b_op=0x67`，`kind` 预期录制族（0xD..0x11 或实测值）；
- `DISP`：`req+0x20` eSM 应同时见 42（A/B/C）与 46（D）；`ctx` 三份 `b8/c0/c8` 应与该拍同值（一致）；序列形态（ALT/PHASES）按请求顺序；`CTX_PTRS_MOVIECTX` 或 `SNAPSHOT` 随末次请求；
- `MON`：`mon_n>0` 且 `mon_eq=mon_n` ⇒ `MONI_CONSISTENT`（A1 三槽同代、monitor 走 0x89E464）；`mon_eq<mon_n` ⇒ `MONI_MISMATCH`（查三槽原子性/`0x89E364`）；`mon_n=0` ⇒ `MONI_NOT_OBSERVED`（不阻断）。
- **若 MON 未命中**：若 DISP 有命中，warning 会提示；A1/DISP 结论仍可用。

**判读注意（诚实）**：
- `w24/w23/w22/w0` 的 getter 语义未定；read 原样输出，只把“w24==w23 && w22==w0”作为比较通过条件。
- `mon_c0/c8_ptr` 末次可能与 `disp_c0/c8_ptr` 末次不同请求；完全相等才有 `MONI_PTRS_MATCH_DISP`。
- 本包不判 LDIV/h-mix、frame_desc、MONI 几何、DISP+0x210；**不要用本包结果判 3042 载体**。
- `A1_EFFECTIVE` 只说明 C 的 drive_info eSM=42（A1 在预览请求构造层生效）；是否足以让取景满幅仍是行为问题（u148 §1.4/§7）。

### 3.2 30p 正对照（单独冷启动；**推荐不装 SDM18/NOP-1/NOP-2/A1**；其余 361 A/B+T0+A0 同）

```bash
# 拔电池冷启动 → G1 → 361 A/B → T0 → A0 → 本包批 A → 批 B → 触发 → 电源周期 →
# 普通模式 FULL 16:9 29.97p 录 10 s → 电源周期 → 服务模式
cd work/s9port/probe/v95evf2
$PY stage_v95evf2.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95evf2.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
$PY read_v95evf2.py --apply --mode 30p --out <workdir>/work/round11/evf2_read_30p.json
```

- **预期**：30p 应满幅；C/D/A/B 的 eSM 与 60p 的 eSM46 链不同（原厂 30p 常见 eSM34→SDM1 或 eSM42→SDM18；需实读确认）；DISP 不应由 eSM46 主导。
- `read --mode 30p` 输出 `30P_CONTROL_OK` 的条件：**C 命中且未出现 eSM46（`c_n46=0`）** 且 **DISP 非 46_only**。
- 若输出 `30P_CONTROL_UNEXPECTED`：先查录制档位/姿势/安装/冷启动；若 30p C eSM 仍 46 或 DISP 46_only，则 30p 可能也受影响，60p 结论需谨慎。
- 同 boot 先 30p 后 60p 为累计读数；30p/60p 建议各自冷启动重装（批 A/B 均需重装）。
- 本包不含 LDIV/FD/MONI 几何判据；30p 的 3042 载体结论需服务模式 `af_read --ldiv` 或行为对照。

## 4. 风险 / 回滚 / 安全回退

1. **为什么这版安全**：批 A 与 v95evf 批 A 同址（真机验证不崩）；CARRIER（MMIO）/FRAME（frame_desc 解引用）整站删除；
   DISP/MON 只读 DRAM/栈；所有间接指针读前 `cbz`+高 32 位==1 范围门（空指针与 `<4 GiB` MMIO 直接跳过）；cave 无 MMIO 常量/数据页 adrp/movz/movk；
   无 bl/blr/br/ret；无 sp 写；MON 重放 `cmp` 恢复标志；Unicorn 不映射任何 MMIO/frame_desc 仍通过全部测试。
2. **cave 0x2900 互斥**：v95prov/v95postgate/v95mini6/.../v94a/**v95evf** 任一 live 一律拒绝；v93b1/v93b2 hook live 也保守拒绝；必须拔电池冷启动。
3. **cave 余量 8 B（864/872）**：不可随意加字段/站点；改后必须重跑 build + 4 套离线验收。
4. **MON 语义/命中率**：`0x83D770` 返回值语义未定、`0x89C0E0` 只在部分路径调用；`MONI_NOT_OBSERVED` 属正常；不要仅凭 MON 判 A1 失败。
5. **不做 3042**：本包无 LDIV/MONI/frame_desc/DISP 基址；若 `A1_EFFECTIVE` 且取景仍左半，下一步走服务模式只读 `af_read` 或行为实验，**不要**把 CARRIER/FRAME 加回本包。
6. **计数口径**：批 A/B 安装触发会带入少量计数；read 为累计；非原子 RMW 可能少量丢更新；主判据看量级/比例。
7. **A1 与探针顺序**：A1 先装；探针批 A/B 安装触发发生在其后；A1 若丢失/未装，C 读 snapshot ⇒ `A1_LOST`（判读而非探针失败）。
8. **回滚**：拔电池/完全断电冷启动（清 DRAM cave/hooks/洞 + EL3 写桩）；不写 NAND；无旧包 restore。异常（黑屏/掉线/震动/USB 超时）立即拔电池；不要留在服务模式读。
9. **安全回退（若批 B 异常）**：立即拔电池 → 重做 361→…→A1 → **只装批 A**（`--batch a`）→ 录 60p → 读 `read_v95evf2.py --mode 60p`：
   此时 C/D/A/B 数据完整（可判 `A1_EFFECTIVE/MOVIECTX_ESM46/LOST/MIXED_PTRS` 与 D/A/B），DISP/MON 未命中（结论 `...__DISP_UNKNOWN`/`MONI_NOT_OBSERVED`）。
   注意拔电池会清洞，必须重做整个安装序列。
10. **30p/60p 对照**：各自冷启动重装；不满足 `30P_CONTROL_OK` 时先查录制/安装/姿势，60p 结论降级。

## 5. 交付与离线验收

- 包：`work/s9port/probe/v95evf2/`（`build_v95evf2.py/json/log`、`disasm_v95evf2.txt`、cave/payload bin、`stage_v95evf2.py`、`read_v95evf2.py`、`unicorn_test.py`、`stage_sim_test.py`、`README_v95evf2.md`、`NOTES.md`、`SELFTEST_v95evf2.txt`）。
- 离线验收：build OK（cave 864/872 B、审计 204 指令 / sp 写 0 / 标志写 0 / clobber live 0 / flags-dead 6/6 / footprint OK / safety OK）
  + Unicorn 34 + read 24 + stage 25 + stage_sim 38 = **121 PASS / 0 FAIL**。
- 复跑：`cd work/s9port/probe/v95evf2 && .venv-mac/bin/python build_v95evf2.py && ...`（见 README §九 / SELFTEST）。
