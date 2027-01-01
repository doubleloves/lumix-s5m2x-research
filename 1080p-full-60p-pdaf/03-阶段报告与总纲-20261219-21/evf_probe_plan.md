# round11 · v9.5-evf 上机计划（取景左半 + A1 运行期 eSM / 3042 载体；7 站点两批；60p 主判 + 30p 正对照）

> 2026-12-15｜探针包：`work/s9port/probe/v95evf/`（README/NOTES/SELFTEST 均已备）。
> 纯离线构建完成（未连相机、未安装、未运行 `--apply`、未写 NAND）。本计划只给上机步骤/判读/风险；
> 真机操作按 SOP + 用户授权，异常立即拔电池。
> 来源/机制依据：`work/round11/evf_lefthalf_fix.md`（u148）§4/§7；`work/a1_decouple/README.md`、`preflight_a1.py`；`analysis/398/421/417/416`。

## 0. 目标与当前配置

- **目标**：在 `361+T0+A0 + SDM18+0x8E + NOP-1 + NOP-2 + A1` 配置下，live 抓取回答 u148 留下的两个空洞：
  - **A. 运行期 eSM（A1 是否把 C 指到 42）**：C 构造器（`0x84C470`，预览，opcode 0x65/0x64）实际读到的 `drive_info` 三元组与 eSM 是 **42（movieCtx/SDM18 满幅）**还是 **46（snapshot/SDM10 h1v3）**；D（`0x84E1A0`，文件，opcode 0x68）是否仍 46；A（`0x4EBDA0`）/B（`0x4EC180`）实际 eSM；dispatcher（`0x89F2A0`）把 `req+0x10/+0x18/+0x20` 拷到 `ctx+0xB8/+0xC0/+0xC8` 的三份 eSM 及按拍序列。
  - **B. 3042 载体（H3 vs H3′）**：`DISP ch1 +0x210/+0x230`（Y/C 64 位基址）、`MONI ch0/ch1 +0x38..+0x50`（area 5 几何 + 64 位目的地址）、`frame_desc` 表 `0x1_0FABD318` ch0..3 指针与 `+0x20/+0x24`（源宽/高）、`LDIV[0]` `0x16003000 +0x10/+0x64/+0x70/+0xA0`（h=1 vs h=2）。显示缓冲本体（`0xC_9F...`）NS 不可达（416/421），**本包不按基址解引用**，以寄存器/描述符/LDIV 判读。
- **真机当前配置（下一轮）**：拔电池冷启动 → G1 桩 → 361 A/B → T0 → A0 → **SDM18+0x8E**（`work/sdm18_8e/build_sdm18_8e.json`）
  → **NOP-1**（`work/nop_37dce8/build_nop_37dce8.json`，`--flags 1`）→ **NOP-2**（`work/nop_dup_38969c/build_nop_dup_38969c.json`，`--flags 1`）
  → **A1**（`work/a1_decouple/build_a1_decouple.json`；24 B 单批原子）→ 本包批 A → 批 B → 录 60p 10 s → 电源周期 → 读。
- **探针**：7 站点两批（A = cave + 4 构造器站 C/D/A/B；B = 3 载体/dispatcher 站 DISP/CARRIER/FRAME）；
  cave **868 B code / 872 B payload**（872/872 B，余 0 B；`0x2900..0x2C68`，不碰 L96）；洞 `0x17800..0x17A00`（70 字段；行 4+5 为 128 B CARRIER）；
  probe_hash=`e8b8aeee421c190c0c9048ea839a21764755ffeb3a5d310217edc6578cbd156e`；
  cave payload sha=`45c9a95711786047797e1b5d9fa8bfbbb355173006a51f0a60e6426f5767f90b`。
- **参考读数（前序，非本探针）**：A1 后取景仍左半（诊断轮）；`preflight_a1.py` 服务模式读 `movieCtx eSM=0`、`snapshot eSM=0`、C 槽 NEW/D 槽 OLD；
  当前 60p 取景左半宽 ~3042/6084；u148 旧基线 LDIV h=2（3050/3042/2052）；417 真机 DISP+0x210=`0xC_9F2F6D00`、+0x230=`0xD_A7636E00`。

## 1. 站点 / 字段 / 字节 / 哈希速查

| 站点 | file / PA | stock → next（LE） | hook LE | 批次 | 判读用途 |
|---|---|---|---|---|---|
| **C** | `0x84c554` / `0x4_1D282554` | `ldr w0,[x19,#0xfc]` `60fe40b9` → `0x84c558` | `ebd8de17` | A | C 构造器三 literal+req 组装后：opcode(req+8)、p10/p18/drive、drive eSM、drive+0/+0x20、42/46 计数、首末/变化 |
| **D** | `0x84e260` / `0x4_1D284260` | `stp wzr,wzr,[sp,#0x98]` `ff7f1329` → `0x84e264` | `cad1de17` | A | D 构造器（文件链）同上（无 fps） |
| **A** | `0x4ebeac` / `0x4_1CF21EAC` | `add x0,sp,#0x50` `e0430191` → `0x4ebeb0 bl 0x8402F0` | `d75aec17` | A | A 构造器唯一提交点前：req=sp+0x50；op/kind/drive/eSM/42/46 |
| **B** | `0x4ec1f8` / `0x4_1CF221F8` | `str wzr,[sp,#0x68]` `ff6b00b9` → `0x4ec1fc bl 0x8402F0` | `1c5aec17` | A | B 构造器唯一提交点前：req=sp+0x20；op/kind/drive/eSM/42/46 |
| **DISP** | `0x89f554` / `0x4_1D2D5554` | `str x0,[sp,#0x220]` `e01301f9` → `0x89f558 cbz` | `5d8ddd17` | B | dispatcher 三份拷贝后：req+0x20 eSM 首/末/变化/42/46；ctx+0xB8/C0/C8 三份 eSM |
| **CARRIER** | `0x89f320` / `0x4_1D2D5320` | `ldr w0,[x28,#8]` `800b40b9` → `0x89f324 cmp w0,#0x65` | `0c8edd17` | B | DISP ch1 +0x210/+0x230、MONI ch0/ch1 +0x38..+0x50、LDIV +0x10/+0x64/+0x70/+0xA0 |
| **FRAME** | `0x8402f8` / `0x4_1D2762F8` | `mov x20,x0` `f40300aa` → `0x8402fc mov x22,x1` | `400adf17` | B | frame_desc 表 0x1_0FABD318 ch0..3 指针 + 各 +0x20/+0x24（空指针保护） |

> 完整 PA/stock_hex/hook_word 见 `work/s9port/probe/v95evf/build_v95evf.json hooks`。cave VA `0x1_1CA38900` / PA `0x4_1CA38900`。

- **洞布局**：`0x17800` 行0 C；`0x17840` 行1 D；`0x17880` 行2 DISP；`0x178c0` 行3 A+B；`0x17900..0x1797f` 行4+5 CARRIER；`0x17980` 行6 FRAME；`0x179c0` 行7 保留。70 字段完整见 `build_v95evf.json layout`。
- **批哈希**：
  - 批 A：5 desc（cave+C/D/A/B）/ NEW=888B `0ce5d9aa08454b4d212dc8a2593aca2c4cf26eea439bc1d02f1cbddbc6a761f8` / DESC=80B `656d91c08c3909e56d3cab71f958a92a3abe22dc11e99329e42afe8f1ba01956`；
  - 批 B：3 desc（DISP/CARRIER/FRAME）/ NEW=12B `cf01f2668a9fc8c3603ce0a970e056bba990514e25e510e43e701a6b1990f3b6` / DESC=48B `ebaa98b88ff6f4e96060778aa1277658758689dfc9a3fea9ce2ddf1103b13bb0`。
- **cave**：`0x2900..0x2C68`（868B code + 4B pad = 872B；limit 872B；不碰 L96 `0x2C68..0x2E18`）。与 **v95prov/v95postgate/v95mini6/.../v94a 同址互斥**，且 v93b1/v93b2 hook live 也保守拒绝 ⇒ **必须拔电池冷启动**（上一轮 v95prov 若仍 live，先拔电池再上本包）。
- **eSM 语义速查**：C/D 的 `drive = req+0x20`；C 期望 `movieCtx+0x78=0x1_15D28F58`（p10=`+0xD8=0x1_15D28FB8`，p18=`+0xA8=0x1_15D28F88`）；D 期望 `snapshot+0x78=0x1_11F2BDA8`（p10=`+0xD8=0x1_11F2BE08`，p18=`+0xA8=0x1_11F2BDD8`）；eSM=`[drive+0x1C]`。

## 2. 上机命令（完整序列）

```bash
cd <workdir>
source work/mac/env.sh
PY=.venv-mac/bin/python

# 0) 拔电池冷启动（清 DRAM cave/hooks/洞；本包与 v95prov 等同址 0x2900 互斥，v93b hook 必须已清）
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

# 9) 本包批 A（cave+4 构造器站；5 desc；NEW=888B）
cd work/s9port/probe/v95evf
$PY stage_v95evf.py --plan-only
$PY stage_v95evf.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=5；cave=pkg；A 4 站点=pkg；B 3 站点=stock；新洞预读全 0。
# 10) 本包批 B（3 载体/dispatcher 站；3 desc；NEW=12B）
$PY stage_v95evf.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
#    期望：DONE=0x5A5AA5A5 STATUS=0 APPLIED=3；A/B 站点均 pkg；cave=pkg。

# 11) 触发完成：电源周期（不拔电池）→ 普通模式 FULL 16:9 59.94p
#     AF-C 不半按 + 目标动 / F1.8 / 10 s（与 r5/mini6 同姿势）→ 停止
# 12) 电源周期（不拔电池）→ PLAY+AF-ON 服务模式 → 读（洞 + cave）
$PY read_v95evf.py --apply --mode 60p --out <workdir>/work/round11/evf_read_60p.json
# 13) 事后只读复核（推荐）：A1 槽/C/D/eSM（确认 A1 保留性）
$PY <workdir>/work/a1_decouple/preflight_a1.py --apply
```

- 说明：`--allow-baseline-mismatch` 因 A+B+T0（无 361 批 D）常 `t0_63=0xFFFF`；批 A 新洞非零默认拒绝，**正常录制不要加 `--allow-stale`**。
- 录后回读建议：NOP-1 `0x4_1CDB3CE8=1f2003d5`、NOP-2 `0x4_1CDBF69C=1f2003d5`、SDM18 `0x4_1EAF99EE=1`、A1 C 槽 `0x4_1D282740/748/760` = movieCtx 三元组；
  本包 cave `0x4_1CA38900` 起 872B sha `45c9a957…`；站点 hook 字见上表。
- **若批 A 安装触发后出现异常（黑屏/掉线/USB 超时）**：立即拔电池；先排查 CARRIER/FRAME 的 MMIO/DRAM 读（本包首次在 app 上下文 live 读 DISP/MONI/LDIV/frame_desc），不要反复重试。

## 3. 判读速查

先看 `read_v95evf.py` 输出的 `verdict.conclusion / a1 / d / disp / carrier / codes / reasons / warnings / next`，再看 `analysis.c/d/a/b/disp/carrier`。完整规则见 README §6。

### 3.1 60p 主判

| 输出 | 含义 | 下一步 |
|---|---|---|
| `A1_EFFECTIVE__CARRIER_3042_LDIV` | C 已指 movieCtx 且 eSM=42，D 仍 snapshot+46；但 LDIV 仍 h=2（3050/3042/2052） | A1 指针生效但取景填充仍跟生产者/行分割 ⇒ 优先 u148 **a1**（定位 LDIV/h-mix DRAM 源；勿先盲改显示表/MMIO）；与 A1 后仍左半吻合 |
| `A1_EFFECTIVE__CARRIER_3042_FD` | C 已 42，但 frame_desc+0x20=3042（H3′/描述符源宽） | 取景填充源可能不跟 C 的 drive，转 A2 或 u148 Step3 live 抓取（VOU/源窗口） |
| `A1_EFFECTIVE__CARRIER_3042_MONI` | C 已 42，MONI 5 几何字段命中 3042 族（H3 写侧） | 查 MONI area 0x60B 的 5 字段来源与写宽（HAL 0x1089190/area builder 0x100DFF0） |
| `A1_EFFECTIVE__CARRIER_FULL_GEOM` | C 已 42，LDIV h=1、frame_desc 无 3042，且 DISP+0x210==MONI+0x50 | 3042 不在可读载体 ⇒ 指向显示源窗口/VOU 或缓冲侧；查 `DISP+0x210==MONI+0x50` 等式与行为实验（u148 Step3/4） |
| `A1_MOVIECTX_ESM46__…` | C 三指针已 movieCtx 新值，但 `[movieCtx+0x78+0x1C]`=46（不是 42） | preflight 的“movieCtx eSM=42”在录制期不成立：查 movieCtx 三代（+0x78/+0xA8/+0xD8）eSM 与活动行 eSM/T0；A1 不会把 C 变 42 |
| `A1_LOST__…` | C 仍 snapshot 旧三元组 + eSM=46 | A1 槽未生效/跨电源周期丢失/未原子安装；先 preflight 回读 C/D 槽再重装；**不要据此判 A1 有效性** |
| `A1_MIXED_PTRS__…` | C 三指针半新半旧（危险：0x89E31C 比较分支混合态） | 立即回滚 A1/拔电池，重装 24B 同批；勿判行为 |
| `A1_NOT_OBSERVED__…` | C 未命中（c_n=0） | 查预览 C 是否运行/录制/装好；看 D/A/B/DISP 是否命中；重跑 |
| `PROBE_BLIND` / `NO_HOOKS_HIT` | cave 未装/洞全 0 | 核对 stage 回读（cave=pkg、A/B 站点=pkg）与冷启动；勿在盲态判读 |
| `30P_CONTROL_*` | 30p 对照（`--mode 30p`） | 见 §3.2 |

**A1 / eSM 期望（60p 当前 A；A1 生效后）**：
- `C`：`req=movieCtx`（p10 `0x1_15D28FB8` / p18 `0x1_15D28F88` / drive `0x1_15D28F58`），eSM 全 42（`c_n42>0, c_n46=0`），`c_op∈{0x65,0x64}`，`c_drv00` 为预期 kind/f4，`c_fps=60`；
- `D`：`req=snapshot`（`0x1_11F2BE08/BDD8/BDA8`），eSM 全 46（`d_n46>0`），`d_op=0x68`；
- `A/B`：`drive=0x1_15D28F58`，eSM 全 42，`a_op∈{0x67,0x64}`、`b_op=0x67`，`kind` 预期录制族（0xD..0x11 或实测值）；
- `DISP`：`req+0x20` eSM 应同时见 42（A/B/C）与 46（D）；`ctx` 三份 `b8/c0/c8` 应与该拍同值（一致）；序列形态（ALT/PHASES）按请求顺序；
- **若 A1 生效但 C eSM 仍 46**：见 `A1_MOVIECTX_ESM46`（movieCtx eSM 实际 46）；**若 C 仍 snapshot**：`A1_LOST`（先查 A1 保留性，不判 A1 无效）。

**3042 载体期望（H3/H3′ 判读）**：
- `LDIV[0]`：h=2 ⇒ `+0x10≈3050, +0x64≈3042, +0x70≈3042, +0xA0≈2052`；h=1 ⇒ `+0x10≈6088–6092, +0x64≈6084, +0xA0≈2418`。
- `frame_desc`：`+0x20`（源宽）应 ~3042（H3′）或 ~6064/6084（full）；`+0x24`（源高）记录（如 2024/1718/1136）。
- `MONI+0x50`（ch0/ch1 64 位）与 `DISP+0x210/+0x230` 相等 ⇒ 同一缓冲（H3 前提）；记录 MONI 10 个几何字段原值（语义未定）。
- 不采显示缓冲右半（NS 不可达，见 README §8-4）；若需缓冲内容判据，另走 EL3/secure 或行为实验。

### 3.2 30p 正对照（单独冷启动；**推荐不装 SDM18/NOP-1/NOP-2/A1**；其余 361 A/B+T0+A0 同）

```bash
# 拔电池冷启动 → G1 → 361 A/B → T0 → A0 → 本包批 A → 批 B → 触发 → 电源周期 →
# 普通模式 FULL 16:9 29.97p 录 10 s → 电源周期 → 服务模式
cd work/s9port/probe/v95evf
$PY stage_v95evf.py --apply --batch a --wait-done 60 --allow-baseline-mismatch
$PY stage_v95evf.py --apply --batch b --wait-done 60 --allow-baseline-mismatch
$PY read_v95evf.py --apply --mode 30p --out <workdir>/work/round11/evf_read_30p.json
```

- **预期**：30p 应满幅；C/D/A/B 的 eSM 与 60p 的 eSM46 链不同（原厂 30p 常见 eSM34→SDM1 或 eSM42→SDM18）；`LDIV` 应为 h=1；`frame_desc` 源宽应非 3042；`DISP` 不应由 eSM46 主导。
  `read --mode 30p` 输出 `30P_CONTROL_OK` 需：(C eSM≠46 或 42 计数>0) 且 LDIV 非 h2 且无 3042 载体。
- 若输出 `30P_CONTROL_UNEXPECTED`：先查录制档位/姿势/安装/冷启动；并注意“30p 满幅”可能不覆盖 row110（eSM46）——若 30p C eSM 仍 46 或 LDIV h=2，则 30p 可能也受影响，60p 结论需谨慎。
- 同 boot 先 30p 后 60p 为累计读数；30p/60p 建议各自冷启动重装（批 A/B 均需重装）。也可在同 60p 配置（含 A1）上做“同配置 30p”对照（需重装本包）。

## 4. 风险 / 回滚

1. **cave 0x2900 互斥**：v95prov/v95postgate/v95mini6/.../v94a 任一 live 一律拒绝；v93b1/v93b2 hook live 也保守拒绝；必须拔电池冷启动（无旧包 restore）。上一轮若装过 v95prov（同址），先拔电池再装本包。
2. **cave 872/872 B（余 0 B）**：不可再加字段/站点而不腾字节；改后必须重跑 build+4 套离线验收。
3. **MMIO live 读风险**：CARRIER 首次在 app 上下文读取 `DISP 0x16484000`、`MONI 0x16002C00`、`LDIV 0x16003000`；依据是 app 自身 HAL 以字面量 `0x16000000`/`0x16480000` 直接写这些地址；cave 只读。若映射/属性不符可能 data abort（黑屏/掉线）⇒ 立即拔电池，不要反复重试。
4. **不读显示缓冲**：`DISP+0x210`/`MONI+0x50` 指向 `0xC_...`（NS 不可达；读它会打死服务处理器）。任何 stub 都不按该值解引用。H3/H3′ 的缓冲内容判据不在本包。
5. **FRAME 解引用 frame_desc**：表 `0x1_0FABD318` 在 DRAM，空指针有 `cbz` 保护；若表未初始化/指针垃圾仍可能 fault。录制前 mode apply 应已初始化；异常立即拔电池。
6. **站点可达性**：7 站点全镜像无直接分支入口（fallthrough-only）；若上游补丁改动构造器/dispatcher 分支，需重核 next/重放。
7. **eSM 语义**：全部用 `[drive+0x1C]`；若出现非 42/46 eSM（如 34/0）会标 `other`/warning，不强行归类。A/B 的 `kind`（req+0x28）预期 0..0x11（录制族 0xD..0x11），仅作记录。
8. **非原子 RMW/累计计数**：高频可能少量丢更新；批 A/B 安装触发带入少量计数；判读看比例/量级；严格干净需冷启动重装（会清洞，按 SOP 权衡）。
9. **ctx 三份 eSM 为末次请求值**：`b8/c0/c8` 仅反映末次 dispatcher 请求的三代一致性；`req+0x20` eSM 序列才按拍累计；不要用 ctx 末值当两族各自计数。
10. **A1 与探针顺序**：A1 先装；探针批 A/B 安装触发发生在其后；A1 若丢失/未装，C 读 snapshot ⇒ `A1_LOST`（判读而非探针失败）。
11. **回滚**：拔电池/完全断电冷启动（清 DRAM cave/hooks/洞 + EL3 写桩）；不写 NAND；无旧包 restore。异常（黑屏/掉线/USB 超时）立即拔电池；不要留在服务模式读。
12. **30p/60p 对照**：各自冷启动重装；不满足 `30P_CONTROL_OK` 时先查录制/安装/姿势，60p 结论降级。

## 5. 交付与离线验收

- 包：`work/s9port/probe/v95evf/`（`build_v95evf.py/json/log`、`disasm_v95evf.txt`、cave/payload bin、`stage_v95evf.py`、`read_v95evf.py`、`unicorn_test.py`、`stage_sim_test.py`、`README_v95evf.md`、`NOTES.md`、`SELFTEST_v95evf.txt`）。
- 离线验收：build OK（cave 868/872B、审计 203 指令 / sp 写 0 / 标志写 0 / clobber live 0 / flags-dead 7/7 / footprint OK）
  + Unicorn 24 + read 23 + stage 25 + stage_sim 34 = **106 PASS / 0 FAIL**。
- 复跑：`cd work/s9port/probe/v95evf && .venv-mac/bin/python build_v95evf.py && ...`（见 README §九）。
