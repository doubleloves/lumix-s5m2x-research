# round11 · offline：60p REC 闭环 AF（实时更新 s16）可行性 —— 六问、路径排序、判死边界

> 2026-12-18 18:05–18:5x｜子代理 `closed-loop-60p`｜**全程只读离线**：未连相机、未跑 stage/apply/QEMU、未写 NAND/EEPROM/DRAM；**只新建本文件** `work/round11/offline_closedloop_60p_20261218.md`（算术只在命令行，无落盘脚本）。
> 读：`30p_vs_60p.md`、`30p_golden_plan.md`、`MASTER_CHAIN_BIBLE_20261218.md`、`offline_lens_scale_20261218.md`、`offline_rec_s16_shift_20261218.md`、`pblm_gate_static.md`、`h1v3_final_scope.md`、`6f0_cause_or_effect.md`、`offline_gate0_recording_20261217.md`、`offline_e_path_20261217.md`、`offline_preview_af_state_20261218.md`、`offline_halfpress_*20261218.md`、`offline_halfpress_state5_20261218.md`、`pdmulti_60p_ns3.txt`/`ns4.txt`、`ns5_rec_175136/175508.json`、`work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）；历史 `analysis/593、604、608、687` 等。
> 地址口径：**file**=镜像偏移；**VA**=file+`0x1_1CA36000`；**PA**=VA+`0x3_00000000`=file+`0x4_1CA36000`（写 `0x4_…`）。证据级：**◆** 直读/逐指令/纯算术｜**◇** 控制流+读数自洽的强推断｜**○** 未采/未证。
> ⚠ 题面提到的 `pdmulti_60p_ns5.txt` **不在盘上**（截至本报告：`work/round11/` 只有 `ns1–ns4.txt`；ns5 只有 `ns5_rec_175136.json`/`ns5_rec_175508.json` + raw，单拍快照 S30=179/46，无 50 ms 时间序列）。REC 冻结实证用 **ns3（17:17 窗）+ ns4（17:46 窗）**；两者与「当前栈 = S6 + v6 门 + A1 pick」同代（`offline_h3_fixpath_20261218.md` §：`0x4_1CDB1458=81008052`、`0x4_1CDB14E8=82008052`，`0x37F524=2f000014`）。

---

## 0. 一页纸（先看这一屏）

### 0.0 一句话直答

**不能**。现有全部证据下，60p REC 的 `s16` 是 **REC 起点从「录前/transition 快照表」里选出来的一个值**（ns3=1757、ns4=−112），整个 REC 期间**不随 D0 变**（D0 已经走了 4236 / 1559 个位置单位）。原因链已经闭合到：

```
REC: eSM 46→42  →  T0[42]=18  →  SDM18 (h2v2)
      → SDM18 f0c(+0xA2)=f28(+0xB0)=d1(+0xA4)=d2(+0xB2)=0
      → pblm_pas 0x7F1B60 在 0x7F1BF8(f0c==0) 必挂（log 0xAF）→ 无 plan/f_entry
      → 无新 DTO → 无新 stage B → block s16 不变 → fill 无新料 → s16 恒定
      → F2 闸1 |S30|≤20 不成立 → S4C 恒 0 → s98 恒 3 → CALL 继续 → D0 被推到端点（AC 13607 / A8 7418）
```

想让 `s16` 实时变，**只能**让 eSM42 的 resolved SDM 变成能过 `pblm_pas` 的东西（T0[42]→10/7/14、clone18、改 SDM18 字段、route A…）。历史上**所有**这类改动都在 REC 启动 ≈1 s 后 fatal「请关闭相机，然后重新打开」；唯一没试过的「**字段级 clone18**」也落在同一 fatal 触发面，而且 h2v2 相位被片内合并（◇ 强、但未 live 证实），**不构成可行方案**。故终局结论是：**60p 只能吃录前快照**；要 `s16≤20` 只能在**录前 state**（照片态 state18 / row4 的 s16=0 是唯一直接读数）拿到 —— 而且 REC 起的第一拍已经把这个好候选换掉了（0→1757；23→−112）。

### 0.1 六问直答

| # | 问题 | 直答 | 级 |
|---:|---|---|---|
| 1 | 改 `T0[42]` 让 eSM42 用 SDM10（h1v3）会怎样？只改够吗？能不能「只切 PD 配置、不动 60p 时基」？ | **✗ 已判死**。`T0[42]=10`（604 B1，唯一变量）→ 60p REC 报错；`=7` → fatal（608，D1 栈）；`=14` → fatal（307）；`clone18` 整块 / 指针 1B / route A → fatal；608 B-full（把 VdOut18/map18/TG18/desc slot11/bigcfg slot11 全补齐）**仍 fatal**。共同不变量 = **eSM42 的 resolved SDM ≠ stock SDM18**（fatal 置位点 ○ 未定位）。`T0[42]` 经唯一 getter `0x83CCF0` 被请求派发、plan builder、`0x34D870`、镜头模块共同读 → 改它=改 eSM42 全部 46 行的几何/PD/T4/TG 链，**没有「只切 PD 配置」的现成分离指针**。唯一没试的折中「字段级 clone18」= 改 SDM18 body 的 f0c/f28/d1/d2（属同一 fatal 家族，且 h2v2 的 PD 物理上很可能没有）。 | ◆ 历史行为；◇ 机制；○ fatal 点 |
| 2 | PBLM 产数门在哪？改 `f0c`/门能不能让 SDM18 产 PD？还是 h2v2 下 PD 根本没采？ | 门 = **`pblm_pas 0x7F1B60`**（唯一 caller `0x896D00@0x896FF8`）：`0x7F1BB4(+8E)` → **`0x7F1BF8(f0c)`** → `0x7F1C00(d1)` → `0x7F1C08(f28)` → `0x7F1C10(d2)` → `0x7F1C18(f0c==f28∧d1==d2)` → `0x7F1C54(pass)`。SDM18 四项全 0，`+0x8E=1` 只过 `0x7F1BB4`，随后必在 `0x7F1BF8` log 0xAF；`g_write` 的 layerA `0x7F26F0` 也因 f0c/f28=0 清 flags。**改 f0c/d1/f28/d2 数值可过门**（四值非 0 且成对相等；但要同时算 W/H→w26≤4 MiB），但这等于改 resolved SDM（→ 问题 1 的 fatal 家族）。**h2v2 的 PD：◇ 上否定**——所有原生 PD 的 SDM 都是 h=1（SDM1 h1v1 30p、SDM13 h1v1 APS-C 60p、SDM23 h1v3 3:2 60p、S9 SDM24 h1v3 60p），FULL >30p 原厂走 DFD（外部 dpreview 存档）；h=2 时相位被片内合并/h-mix 可静默合并。**没有一条 live 证据证明 h2v2 能出有效 PD**；字段级 clone18 未试。 | ◆ 门指令/字节；◇ h2 物理 |
| 3 | `SDM18+0x8E=1` 是什么？改回 0 会怎样？ | PA `0x4_1EAF99EE`，1 B `00→01`。它只被 `0x34D870`（=`SDM[T0[eSM]]+0x8E`）→`0x3775A0`→**6F0=2 / state18** 读；另有 pblm_pas 首门 `0x7F1BB4`、`g_write 0x89B744`、layerA `0x7F26F0@0x7F2940`、`0x896D00` 记录器、`0x8AF4C8` 导出器读它。**它不产 PD**（过不了 f0c 门）。改回 0 = 回到 clean 60p：state18 +2（vs 2015）、6F0=2 0.1%（vs 27% 的 30p）、W20A nz=0、gate ent/ext/ret0=0/0/0 → 现在唯一打通的 state18/门全丢。**是纯回归，不是修复；也不解决闭环**（0x8E 是 SDM18 产 PD 的必要条件之一、非充分）。 | ◆ 读点/行为 |
| 4 | REC 中还有没有别的闭环路径（另一个 PBLM 任务、30p SDM1、`0x374450` F门…）？ | **没有**。① 只有一个 PBLM 产数任务（`0x713580`，`0x714820` 唯一 caller）；rec-only 8 s 窗 `w27p=g3p=vap=vcp=v6e=patb=nb7c=0`（2/2），下游 Y1/e390/scan 照跑 → REC 中根本没有新元素。② 30p SDM1 只在 30p 行（eSM34→T0[34]=1→SDM1 h1v1）；60p REC 全程 eSM42（ns3 257–587、ns4 241–610 **100% 42**），搬 SDM1 到 60p = 改行/eSM（同 fatal 家族；SDM1 是 6K h1v1@30p，T3[34]=2997/T4[34]=30），不可行。③ `0x374450` 是 `0x388100` 里的光圈/F 门（读 lens+0x2A、EEP 0x5C26=800 等），**不读 SDM/eSM、不写 s16**，只决定 ret0/ret1；当前 `ret0=1755/1755` 已全过，改它只能更早/更晚关掉 `0x381D90`。④ re-arm `0x38A200`/`0x38A180` 不碰 block s16 / T / anchor；B8 4→1 只换 20 B row flags（`S88/S8C/S90/S94`），不改 s16。⑤ 预览 eSM46 在 REC 不再出现（旧 7.6–10% h1v3 份额是旧配置/混窗，已被 rec-only `w27p=0` 更正）；即便有也来自 preview 行、不是「REC 中更新」。⑥ DFD/对比度是另一条路（`0x38F144`，仅 `ctx+5==3`），与 `0x388100→0x381D90→0x3830A0` 无交叉，无 S5 60p 可用证据，也不写 s16。⑦ 按 D0 合成 s16 = 代码 patch；app text **无安全 cave**（519 §36：≈0 处 ret 前零填充，唯一大零区是活动 BSS）。 | ◆ 静态+读数；◇ |
| 5 | 可行性排序 + 风险，改哪些地址/字节？历史试过/被否？ | **达成闭环：全部 ✗（0 条可行）**。若必须再打：**唯一未试 = 字段级 clone18**（SDM18 `+0xA2/+0xA4/+0xB0/+0xB2` 等，见 §6.2），先验低、属 fatal 家族、只作诊断；**T0[42] 家族 / clone18 整块 / route A / 指针 1B = 死，不再投**；`SDM18+0x8E=0` = 回归；30p SDM1 = 不可行。**最低成本最高价值的一枪其实是 0 改动的读数**（block s16 / T2 桶 / `[sp+0x114]` mode / fill·commit 计数，见 §6.3）→ 判 H1（新 fill 换表）还是 H2（同表但 pick 没走 A1）。 | ◆/◇ |
| 6 | 如果都不行 → 「60p 只能吃录前快照」意味着什么？ | **意味着 REC 里是开环**：s16 恒定，F2 闸1 `|S30|≤20` 只在「REC 选中的那个 s16 本来就 ≤20」才可能过；否则 S4C≡0、s98≠5、CALL 不停，D0 被推到 AC 13607（ns3）或 A8 7418 一类端点。**要 s16≤20，只能在录前 state 拿**（照片态 state18/row4 冻结快照 s16=0 是全部 32 列窗里唯一直接读到的 `|S30|≤20`；半按窗 min `|S30|=88`，从没有 main s16≤20）；而且 ns3/ns4 证明 **REC 起的第一拍就把好候选换掉了**（s70 idx 388→348 / 431→389；s16 0→1757 / 23→−112）——「录前 ≤20」也**不保证**带进 REC。 | ◆ 读数 |

### 0.2 十条要点（可直接引用）

1. **◆ s16 不是每帧从 PD 算的**：`S+30`（s16）是 `0x3837FC` 的 **live block 读**（`ldrsh w1,[x20,#0xc0]`）；block 的 s16 只在 **新 PBLM DTO → `0x37AF10` → stage B `0x37A7AC`** 时被重写。`record 表`（fill `0x37C400`）只是同块 s16 的派生快照。
2. **◆ REC 中 PBLM 产数为 0**：两次 rec-only 8 s 窗（12-17，`cg60e_rec_only_h1/2`）`w27p=g3p=vap=vcp=v6e=patb=nb7c=0`，而同窗 `Y1=420/421、e390=480/481、scan=81,480/81,674` 仍活 → 不是探针坏，是门上游就 0 元素。机制 = eSM42→T0[42]=18→SDM18→f0c=0→`pblm_pas 0x7F1BF8` 挂。
3. **◆ REC 中 s16 冻住（直读）**：ns3 REC 257–587（331 拍，eSM42 100%）：`S30=1757` 327/331 拍，`D0` 由 9371→13607（+4236，13 个取值，0.85 s 内走完），`B0` 9371→17648、`S74=17648 > AC 13607`、`S4C≡0`；ns4 REC 241–610（370 拍，eSM42 100%）：`S30=−112` 367/370 拍，`D0` 8992→7433（−1559，18 个取值，~0.95 s），`S4C≡0`。**D0 走、s16 不走 = 开环。**
4. **◆ REC 起只换一次值**：ns3 `s16 0→1757`（row261，`s70` idx388→348）；ns4 `s16 23→−112`（row244，idx431→389）。之后 16.3 s / 18.3 s 恒定。s16_shift 的 **H1（新 fill 刷表）vs H2（同表但 pick 没走 A1 → 选桶 59）未判**；但 gate0 的 rec-only `w27p=0` 说明 **REC 期间没有持续新产数**；无论 H1/H2，「之后不更新」是 ◆。
5. **◆ `pblm_pas` 是产数门**：`0x7F1BB4` 读 `+0x8E`（0 就早退 0x7F1BD0）；`0x7F1BF8/0x7F1C00/0x7F1C08/0x7F1C10` 分别读 f0c/d1/f28/d2，全非 0；`0x7F1C18` 要求 `f0c==f28 ∧ d1==d2`。SDM18 四项全 0 → 装了 `+0x8E=1` 也只能过首门，随后 `f0c==0` 处 log 0xAF 返回（无 plan、无 f_entry、无 PD）。`prov`：FE=2521 中 SDM10=883（35%），**SDM18=0**；PB 入口 SDM10 897/10743=8.3%，SDM18=0。
6. **◆ `T0[42]` 是「一改带全链」的**：T0 = `0x4_1EAD4810`（96×u32），唯一 getter `0x83CCF0`（`T0[drive+0x1C]`，drive=C=`cam+0x17C8`，`+0x1C` 即 `cam+0x17E4`=eSM）。消费：请求派发 `0x89F2A0→0x83EC90→ctx+0x1B0`（SDM 指针）、plan builder `0x97C4C0 cfg->id`、`0x34D870`（`SDM[T0[eSM]]+0x8E`）、镜头模块 `0x51AD54/0x51AF20/0x7D85A8`。`T0[42]=10` → eSM42 全部 46 行解析到 SDM10 h1v3（6084×1138；+8A=1/+8C=0/+8E=1；f0c/f28=4/4、d1/d2=1/1；tPdaf 13/235/2/4）→ **几何、PD 参数、T4/TG/VdOut 行身份全体连带**，不是「只切 PD 配置」。
7. **◆ 历史 fatal 已判死 T0[42] 家族**：`T0[42]=10`（604 B1，唯一变量）→ 录报错；`T0[42]=7` → fatal（608，D1 栈）；`T0[42]=14` → fatal（307）；`clone18`（SDM18 192 B←SDM10）→ 取景左半→录左半→1 s 报错；`clone18b`、A2、A3、B-full 全 fatal；SDM18 指针 1 B → fatal；route A → 左半+1 s 报错。**≥9 次上机，同一 ≈1 s「请关闭相机」家族**。`0x83EA80` 行身份是盲的，`T1` class 不是分水岭（`0x97C220` 把 `0x40000005` 与 `0x1000000E` 都映射成 `0x1b`），可见注册补齐也不够 → **fatal 置位点 ○ 未定位**，但触发面钉死在「eSM42 的 resolved SDM ≠ stock SDM18」。
8. **◆ 593 的「取景花屏」要归因正确**：那是 `T0[42]=7` **叠 D1e（SDM7←SDM23 原生 3:2 克隆 + VdOut7←23 + TG7←23）**：取景/录制花屏、提示关机重启；593 的结论是「**T0[42] 路径映射本身可用（生效、不崩、可恢复）；不可用的是把预览指向 3:2 的 SDM23 克隆**」。随后 **608** 在 D1（P-A SDM7 h1v3）上**单改 T0[42]=7 → 同 fatal**。⇒「T0[42]=7 花屏」不能当「T0[42]=7 只花屏不 fatal」用；**7 也是死的**。
9. **◆ `SDM18+0x8E=1` 只是状态机开关**：`0x34D870` 严格返回 `u8[SDM[T0[eSM]]+0x8E]`（0/1），`0x3775A0` 还需 `0x38A000()==0 ∨ 706.bit2` 才写 `6F0=2`；它不产生 PD。改回 0 → clean 60p：`state18 +2`（r5-60Δ/r6b-60Δ）、`6F0=2` 0.1%、`W20A nz=0`、`gate≈0–10`（r4-60=0；r5-60Δ=+8；r6b-60Δ=+10；对照 r5r60-nop12：state18 **2015**、W20A nz **1755**、gate **1755/1755/1755**）。纯回归，不做。
10. **◆ 现行 v6 门（G3=150）+ A1 pick 不改变本题结论**：v6 门 = `x4[0x0C]` 1→4（`0x4_1CDB1458=81008052`、`0x4_1CDB14E8=82008052`），G3 阈值仍是 stock 150；A1 pick = `0x37F524 e0053037→2f000014`（无条件 `b 0x37F5E0`）。两者都在**消费侧**（把已有 record 表的候选放行/选择），不改 eSM42→SDM18→f0c=0 的产数端，也造不出 s16。

### 0.3 关键实证两窗（◆，50 ms×2200 行，32 列）

| 量 | ns3（17:17 窗） | ns4（17:46 窗） |
|---|---|---|
| preview 段 | rows 0–256（257 拍）：**32/32 列全等**，eSM=46，s98=3，B8=4，s8C=−1，**S30=0**，D0=9369，B0=S38=S74=9371，s70=0x1840913（idx388，col19/row9） | rows 0–240（241 拍）：eSM=46，B8=4，s8C=−1，**S30=23**，D0=8936→8992，s70=0x1af0a15（idx431，col21/row10） |
| REC 段 | rows 257–587（331 拍），**eSM=42 100%**；s16 **1757** 327/331 拍；D0 9371→13607（+4236，13 值）；B0 9371→17648；S74=17648 > AC=13607；**S4C=0**；s70 0x15c0814（idx348，col20/row8） | rows 241–610（370 拍），**eSM=42 100%**；s16 **−112** 367/370 拍；D0 8992→7433（−1559，18 值）；**S4C=0**；s70 0x1850914（idx389，col20/row9） |
| REC 内 s16 变化 | 仅 1 次：0→1757（row261；idx 388→348 同拍），之后 327 拍不变 | 仅 1 次：23→−112（row244；idx 431→389 同拍），之后 367 拍不变 |
| 停录后 | rows 588–2199：s16=1757 仍恒定；s98=2 锁死；D0=13607 | rows 611–2199：s16=−112 仍恒定（eSM 回 46）；D0=7433 |
| 结论 | **D0 走 +4236、s16 不走**；F2 闸1（1757>20）⇒ S4C 永 0 ⇒ s98 永不 5 ⇒ CALL 不停 | **D0 走 −1559、s16 不走**；F2 闸1（112>20）⇒ 同上 |

---

## 1. 为什么 REC 的 s16 会冻住（闭合链）

### 1.1 谁写 s16 / 谁读 s16（◆ 指令+写者，Bible §2.2/P2–P5/P13）

```
[产数] eSM 42 → T0[42]=18 → SDM18
   → g_write 0x89B560（x25=[ctx+0x1B0]）→ layerA 0x7F26F0 + pblm_pas 0x7F1B60
   → f_entry 0x89E8DC → PD_CTX[slot] → DTO
   → 0x37AF10 → stage A 0x379AE0 / stage B 0x37A7AC
        └─ writes block+0x10  i16 s16[779]（invalid 写 0x7FFF）
           block+0x628 u32[779]（0/1/2 valid, 3 invalid）
           block+0x1254 u8 bit（phase-valid）
   → 0x37DCD0 commit（新 snapshot key P+0xAC 变化才跑）→ fill 0x37C400
        └─ 全表 reset 后，用 block s16 算 base/score → record 表（R+0x08 / R+0x30B8）
[消费] 0x389390 → 0x381D90 out → 0x380560 scan/pick → 0x37DF60
   → S+30 = **live block 读**（0x3837FC: ldrsh w1,[x20,#0xc0]，idx=0xC36*pass+S+0x14）
   → 0x3830A0：S+30=s16；S+34=0.9·s16；S+3C/40/38…
   → F2 三门：|S+30|≤20 ∧ |B0−D0|≤208 ∧ **w19≥|S+3C|**（w19=时间步上限；S+0x44=0x7FFFFFFF→哨兵）→ 5 拍 → S4C=5 → s98=5 → w21=0 停 CALL
     （⚠ 旧句「第三闸 = |S+34|≥|S+3C|」已作废：0x383384 比的是 w19，见 offline_ns1_reconcile_20261218 §2.2）
```

两个写点必须分清：**s16 表在 block（stage B 写）**；record 表只是 fill 的快照。`S+30` 直接读 block，所以「record 表没变但 block 被新写」也会让 S30 变（s16_shift §3(a) 已说）。反过来说，**S30 在 16–18 s 内一个值都不变 ⇒ block 没有被新写**（不只是 record 表没变）。

### 1.2 REC 中没有新 PBLM 元素（◆ 读数）

- 12-17 两轮 **rec-only 8 s**（`cg60e_rec_only_h1.json` / `cg60e_rec_only2_h1.json`，录制中清零洞、8 s 后读）：`w27p=g3p=vap=vcp=v6e=patb=nb7c=0`（两次全 0）；同窗 `Y1=420/421`、`e390=480/481`（60 fps×8 s）、`scan_total=81,480/81,674`（194/Y1）、`pick=1680/1684`、`accept=5460→0`；`s78` 0:420→5:421。→ **REC 中 `0x714820` 一个元素都没产**；下游 eval/scan/pick 照常跑，用的是旧 record 表/旧 block。
- 机制（`offline_gate0_recording` §0-4）：`0x714820` 只被 `0x713580` 调（唯一 BL `0x714444`）；`0x713580` 是 iefw_pblm 任务（`0x715D28/DA8/E28`）在 `0x714670` 发 DTQ 后被唤醒；job 由 AF 请求 `0x37B240`（视频帧任务 `0x939F40@0x93A0E0`；静照 `0x38A5BC`）→ `0x849740` → `0x8BC0D0` 组 0x260 job。**只有过 `pblm_pas` 0x7F1B60 / layerA 0x7F26F0 的请求才有 PD 产品**；eSM42→SDM18 f0c=0 → 不过 → 无 product。
- 旧 `prov` 同向：FE 2521（SDM10=883=35%，**SDM18=0**，eSM=46）；PB 入口 10743（SDM10=897=8.3%，SDM18=0）；`H1V3_ONLY_FRESH`。

### 1.3 REC 起 eSM 切 42，s16 只换一次（◆ ns3/ns4 + 12-18 的 `preview-af-state`）

- 预览态好值 `S30=0` 不是「视频预览 AF 在跑」：ns3 preview 257 拍 **32/32 列全等**（`s78=1、s70 有效、D0=9369、B0=9371、S30=0`），`0x388310` 入口从未被调（否则会写 `S78=6`、`S70=0x030B1329`、`S74=0xFF800000`）。它是**照片态一次 state18/row4（B8=4、s8C=−1）的冻结快照**（`offline_preview_af_state`）。row4 的 `S8C=−1` 把 3→5 门永久关死，所以它「冻」不是好消息；且无 AF 事件 → 不跑。
- REC 一起：`eSM 46→42`、`AFM 0→2`、`B8 4→1`、`s8C −1→5`、`BF 20→21→22`、`B4=1`、`s98 0→2`、`s78→6`（`0x33D434` 这次读 9EC==0 → `0x33D450` 写 `*CD=1` → `0x3342F0` → `0x38A200` re-arm → state18 handler `0x33C444` → `0x389390(1)` → row1）。**s16 在 row261 变 1757（idx348/桶59）**；`B0` 冲到 17648 > AC，D0 钉 13607。照片态的 `S30=0`（idx388/桶31）**没被延续**。
- **H1 vs H2（s16_shift §2；○ 未判）**：H1=REC 后新 stage-B 写/新 fill 把候选表（或同格 s16）刷了；H2=同一张表但 pick 没走到 A1（mode≠default(2) 或 count≤1）→ 走 mode0/末条=桶59。s16_shift 倾向 H1（◇）；但 12-17 的 rec-only `w27p=0` 说明 **REC 期间没有持续的新元素**（H1 若成立只能是 transition 那一拍的 fill/新 stage-B）——两者都解释「1757 是录前表快照里选出的值」，不改变「之后冻住」的结论。
- 0 改动的判决读数（§6.3）：block s16[idx388/348] 是否仍并存、T2 桶集合里是否还有 31、`[sp+0x114]`/0x37F4E0 入口 mode、0x37F420/0x37F5E0/0x37F530/0x37F5C4 四分支计数、`D+0x36E`、`0x37C400`/`0x37DCD0` 计数。**若 T2 仍有桶31 且 mode≠2（H2）**，才有可能靠「让 REC 的 pick 走 A1 的 mode2」拿到 s16=0 候选（这是唯一「REC 选中 ≤20 候选」的机制；H2 先验低：`D+0x36E` 历来 0，两行 S+88 低字节都=1 → 都落 mode2）。

### 1.4 为什么 F2 不过、D0 被推走（◆ 公式+读数）

- ns3 REC：`S30=1757` → `Δ=(150733·1757+0x8000)>>16=4041` → `base=T+4041`；`T=13607`（稳）→ `base=17648`；`B0=17648 > AC=13607` → 目标越界 → `0x3830A0` 取端点（`0x37DF60` 返回 base/端点）→ `w23` 钳到 AC → `D0` 到 13607 后钉死。`S3C=133`、`S40=8`、`S4C≡0`。
- ns4 REC：`S30=−112` → `|S30|=112>20` → 闸1 直接挂；`D0` 8992→7433（−1559），之后不动；`S4C=0`。
- **F2 闸1 是 s16 的绝对值门**（`0x38359C` 读 `W+0x5C24=20`，不随镜头缩放）；`|s16|>20` 就永远到不了 S4C=5。所以「s16 冻结」+「s16 大」= 60p 不合焦的直接原因（不是门/环/状态机）。⚠ 第三闸是 **w19≥|S3C|**（w19=时间步上限，`0x3832a4` 覆写；旧 `|S34|≥|S3C|` 句作废）；它**不是**“第二道 s16 门”。

---

## 2. 路 1：改 `T0[42]` 让 eSM42 用 SDM10（h1v3）

### 2.1 `T0` 表与它的读者（◆）

| 项 | 值 |
|---|---|
| T0 表 | file `0x209E810` / PA `0x4_1EAD4810`，96×u32；`T0[42]`=file `0x209E8B8`/PA **`0x4_1EAD48B8`**（运行期 18=`0x12`）；`T0[46]`=PA `0x4_1EAD48C8`（stock 7，361 后 10=`0x0a`）；`T0[34]=1` |
| getter | `0x83CCF0`：`w1 = u32[x0+0x1C]`，`w0 = u32[T0+4·w1]`。`x0`=`cam+0x17C8`（C drive/mode info）→ `+0x1C`=`cam+0x17E4`=eSM |
| 上层 | `0x83EC90`（→`0x83CCF0`→SDM body）；`0x89F2A0` 请求派发：`0x89F354 bl 0x83ECB0`(validate) + `0x89F360 bl 0x83EC90` → 写 `ctx+0x1B0`（SDM 指针）；**同一主链无按 eSM 数值的过滤/配额** |
| 其他读者 | `0x34D870`（`SDM[T0[eSM]]+0x8E`→6F0/state18；`0x379430` pathB 尾调）；plan builder `0x97C4C0`（`cfg->id = T0[eSM]`）；`0x51AD54/0x51AF20/0x7D85A8`（镜头/驱动模块，读 T4 与 `+8C/+8E`） |
| 影响面 | 改 T0[42] = 改 eSM42 **全部 46 行**（66/67 f4=13 MOV、94/95 f4=12、42 条 VFR/S&Q）的：SDM body（几何 H_win/V_start/V_win/Hact/Vact/h/v、stride、class、+8A..+8E、f0c/f28/d1/d2/out1/out2/tPdaf）、plan id、T4/TG 链、PD 产数资格。**不是单开关** |

### 2.2 `T0[42]=10` 会变成什么（SDM10 运行期值，361+T0+A0 后）

| 字段 | SDM18（stock） | SDM10（361+T0+A0 运行期） |
|---|---|---|
| 几何 | H_win 3042, V_start 26, V_win 1718, Hact 3032, Vact 1708, h=2, v=2, stride 0x600 | H_win 6084, V_start 232, V_win 1138, Hact 6064, Vact 1136, h=1, v=3, stride 0xC00 |
| +8A..+8F | `00 00 01 01 00 00`（+8C=1,+8D=1,+8E=0） | `01 00 00 01 01 00`（+8A=1,+8C=0,+8D=1,+8E=1） |
| f0c/+A2, d1/+A4 | 0, 0 | 4, 1（T0 包） |
| f28/+B0, d2/+B2 | 0, 0 | 4, 1（T0 包） |
| out1[5]/+A8, out1[6]/+AA, out2[6]/+B8 | 0, 0, 0 | 6064, 334, 334（A0） |
| tPdafPixel (+0x90..) | (13,81,2,6,0) | (13,235,2,4,0) |

⇒ 若只看门：eSM42 帧会像 eSM46 帧一样过 `pblm_pas`（f0c=4、d1=1、f28=4、d2=1），**理论上就能产 PD**。但 **它把 eSM42 的几何/timing 行也一起换成 h1v3**：VdOut[10]/map[10]/TG(10)/desc slot19/bigcfg 那套是 361 给 **id10**（eSM46 的 2 行，f4=14 MP4/预览）造的；eSM42 的 46 行（f4=13 MOV/12 S&Q、`VdOut[42]`、`TG(42)`、行 → 编码/CE/显示）**一行没跟着换**。

### 2.3 历史：`T0[42]` 家族已被判死（◆ 真机）

| 轮 | 改动（精确） | 结果 |
|---|---|---|
| 604 B1（12-12） | 361 基线 + **仅** `T0[42] 0x12→0x0A`（PA 0x4_1EAD48B8，4 B） | 60p REC 报错（361 正常）→ 604 定「T0[42]=10 是唯一报错源」 |
| 603 | 服务模式 A0 基线 vs +T0[42]=10 | 同上报错（可复现） |
| 608（12-12） | D1（P-A SDM7/map7/VdOut7）+E1/E2/G2NOP+v8.14+v7.22 + **仅** `T0[42]=7` | 按快门录 10 s → 同一 fatal「请关闭相机，然后重新打开」 |
| 307 B′ | `T0[42]=14` + SDM14 h1v3 192B + TG14/TG14+case14/21+map14 | 取景满/颜色正常；60p 录制左半、几秒后 fatal；30p 正常 |
| 593（12-12 白天） | `T0[42]=7` + **D1e（SDM7←SDM23 原生 3:2 克隆 + VdOut7←[23] + TG7←23）+ v8.11** | **取景器与录制界面均花屏、提示关机重启**；593 结论：**T0[42] 路径映射本身可用（生效、不崩、可恢复）；不可用的是「预览用 3:2 读出」**（显示/录制 UI 仍按 16:9 配置） |
| 604 clone18 | SDM18 body 192 B ← SDM10 canonical（h/v=1/3、+8A/+8E=1、desc_ptr→slot19…） | 取景左半→录制左半→约 1 s 报错→USB 掉线 |
| 604 clone18b | SDM18 `[+0x08,+0xC0)` 184 B ← SDM10（避运行期字节） | 同样 ≈1 s fatal（「整块写运行期字节」假设 ✗） |
| 604/605 A2/A3 | clone18b + VdOut18（h1v3 16:9）+ map18 + TG18 | 画面正常/仍 fatal |
| 608 B-full | D1 + clone18b + 可见注册全补齐（VdOut18+map18+TG18+desc slot11+bigcfg slot11） | **仍 fatal** → 可见注册不是被校验的东西（T0[42]=18 未改） |
| 305 | SDM18 结构指针 1 B：file `0x20C4449` `0x99→0xA2` | 录制几秒后 fatal；取景正常、颜色异常 |
| 608/815 | route A：rows 66/67/94/95 eSM 42→46（T0[42] 仍 18） | 取景左半、录制左半、1 s 报错 |
| 687 审计 | 12-12 晚 ≥9 次上机，全在 REC 启动 ≈1 s「请关闭相机」 | **触发面 = eSM42 resolved SDM ≠ stock SDM18**；fatal 置位点 **○ 未定位**；`0x83EA80` 行身份盲；T1 class 不是分水岭（`0x97C220` 42/46 都→0x1b）；编码器/RCP/CE/看门狗/ring 无差异证据 |

**结论**：`T0[42]=10` 不是没试，是**试过并 fatal**；`T0[42]=7` 不是「只花屏」——593 的花屏来自 3:2 clone，608 单改 7 是 fatal。`T0[42]=18` 是 60p 录制正确性的前提，**不要再投**。

### 2.4 只改 T0[42] 够吗？有没有「只切 PD 配置、时基不变」的办法？

- **只改 T0[42] 不够**：604 B1（只 T0[42]=10）与 608 B-full（把可见注册补齐）都 fatal ⇒ 至少还缺「行/消费者/隐藏的第二份几何/缓存」；但具体缺什么 **○**（687 候选：baked 行身份/第二份 18 几何/下游 CE·ISP 配置）。
- **「只让 producer 用 SDM10 的 PD 参数、几何仍 SDM18」没有现成机制**：一个 eSM 只解析到**一个 SDM body**；`g_write`（`x25=[ctx+0x1B0]`）与请求派发/plan builder 读的是**同一个 SDM 指针**。没有「producer-only SDM」指针。
- **唯一的折中是改 SDM18 body 的字段**（「字段级 clone18」）：保持 h2v2 几何（h=2/v=2/H_win 3042/Vact 1708），只把 f0c/f28/d1/d2 设非 0（+ `out1[5]/out1[6]` 可能也要）。**后果**：① 按「resolved SDM ≠ stock」触发面，预计同样 fatal（未单测，先验低）；② H=rectH/d1 等几何公式会跟着变（见 §3.3）；③ h2v2 下 PD 是否有效是另一个 ○/◇ 否定。
- **结论**：T0[42]→10/7/14 全死；「只切 PD 配置」的唯一候选 = 字段级 clone18，未试但高风险低先验，不视为可行。

---

## 3. 路 2：PBLM 产数门 / `SDM18 f0c=0` —— 改 f0c 能不能让 SDM18 产 PD？

### 3.1 `pblm_pas 0x7F1B60`（PA `0x4_1D227B60`）逐指令门（◆）

唯一 caller：`0x896D00` 函数内 `0x896FF8 bl 0x7F1B60`。

```
0x7F1BB0  bl 0x983630                ; 拷 SDM+0x8A..+0x8E → sp+0xa3..
0x7F1BB4  ldrb w0,[sp,#0xa7]         ; = SDM+0x8E
0x7F1BB8  cbz  w0, 0x7F1BD0           ; +8E==0 → 直接 return（stock SDM18 在此早退）
0x7F1BBC  ldr  w0,[x20] …            ; 请求类型过滤
0x7F1BF4  bl 0x1D3AE300              ; out1=SDM+0x9E.., out2=SDM+0xAC..
0x7F1BF8  ldrh w0,[sp,#0xb8]         ; f0c = u16[SDM+0xA2]
0x7F1BFC  cbz  w0, 0x7F1C3C           ; f0c==0 → log 0xAF，return（无 plan）
0x7F1C00  ldrh w1,[sp,#0xba]         ; d1  = u16[SDM+0xA4]; 0x7F1C04 cbz → 0x7F1C3C
0x7F1C08  ldrh w2,[sp,#0xc6]         ; f28 = u16[SDM+0xB0]; 0x7F1C0C cbz → 0x7F1C3C
0x7F1C10  ldrh w3,[sp,#0xc8]         ; d2  = u16[SDM+0xB2]; 0x7F1C14 cbz → 0x7F1C3C
0x7F1C18  cmp w0,w2 ; ccmp w1,w3,#0,eq ; b.eq 0x7F1C54  ; f0c==f28 ∧ d1==d2 → PASS
0x7F1C54  … pass（→ f_entry/PD 产品）
```

另有 **layerA `0x7F26F0`**（`g_write 0x89B560@0x89B818` 调；`0x7F2940` 读 `+0x8E` 置 flags；`0x7F2960..84` 在 f0c/f28==0 时把 flags 清 0 → `0x80B` 无 record 产品）。`g_write` 侧：`0x89B744` 拷 `+0x8A..+0x8E`；`0x89B768` 取 out1/out2；f0c=u16[+0xA2]、f28=u16[+0xB0]。

### 3.2 SDM18 的现状（stock 直读 `work/compress_pr_app.bin`）

| 字段 | file off | PA | stock | 运行期 |
|---|---:|---:|---:|---:|
| +0x8A..+0x8F | +0x8A | 0x4_1EAF99EA | `00 00 01 01 00 00` | 不变（+8C=1、+8D=1、**+8E=1** 补丁） |
| f0c | +0xA2 | **0x4_1EAF9A02** | 0 | 0 |
| d1 (out1[3]) | +0xA4 | **0x4_1EAF9A04** | 0 | 0 |
| out1[5] | +0xA8 | 0x4_1EAF9A08 | 0 | 0 |
| out1[6] | +0xAA | 0x4_1EAF9A0A | 0 | 0 |
| f28 | +0xB0 | **0x4_1EAF9A10** | 0 | 0 |
| d2 (out2[3]) | +0xB2 | **0x4_1EAF9A12** | 0 | 0 |
| out2[6] | +0xB8 | 0x4_1EAF9A18 | 0 | 0 |

⇒ `SDM18+0x8E=1` 只过 `0x7F1BB4`；**`0x7F1BF8` f0c==0 → log 0xAF，无 plan**。layerA 也因 f0c/f28=0 清 flags。`prov` FE SDM18=0 / PB 入口 SDM18=0（◆ 旧读数）。

### 3.3 改 f0c/d1/f28/d2 能不能过门、代价是什么

- **静态门只查 4 项非 0 + 成对相等**（`0x7F1C18`）→ 数值上设 `f0c=f28=4`、`d1=d2=4`（或 1）就过 `pblm_pas`；`+0x8E=1` 已在。
- **但同样这些值是几何分母**（`b2_reassess` §1；`0x7F2714..2780`）：
  `W0=rectW/((G40+1)·f0c)`、`W1=rectW/((G40+1)·f28)`、`W2=rectW/((G48+1)·f0c)`、`W3=rectW/((G48+1)·f28)`，`G40=0、G48=2`；
  `+8A=0` 时 `H0=H2=rectH/d1`、`H1=H3=rectH/d2`；`+8A=1` 时 `H=out1[6]/out2[6]`；
  `w26=Σ stride(W_i)·H_i`，**PAS 容量门 ≤4 MiB**（A0 后 0x14E000；A0 前 0xBD8000 败）。
- 以 SDM18 h2v2 的 `rectW≈3032、rectH≈1708`（★取自 SDM body Hact/Vact，**○ 未 live 读**）：若 `+8A=0, f0c=f28=4, d1=d2=1` → H=1708，w26≈4096×1708=**6,995,968（0x6AC000）>4 MiB** → 容量门挂；若 `d1=d2=4` → H=427；W0=758→stride 1024、W2=252→512（每行 stride 合计 ~3072）→ w26≈**1,311,744（0x140400）≤4 MiB**（过容量门，算术 ◇，rect 口径未 live）。**即 f0c 不能单独改，必须连 d1/d2（有时 out1/out2）一起配**；改完几何/area 全变，属「resolved SDM 改动」。
- **改门的代码**（NOP `0x7F1BF8` 等）不可行：f0c=0 时 W 公式除 0；要绕 4 个 `cbz` + `0x7F1C18` + layerA 清零；app text 无安全 cave（519 §36）；也不解决 h2 的物理问题。
- **物理**：`h=2` 把相位片内合并（AGENTS 事实 8；`postgate_phase`：SDM18 是「h=2 相位片内合并」；`h-mix/LRSB` 可在 H=2 下静默合并相位）。所有原生 PD 的 SDM 都是 `h=1`（SDM1 h1v1、SDM13 h1v1、SDM23 h1v3、S9 SDM24 h1v3）；**S5 内没有原生 FULL 16:9 60p h1v3 + PDAF 模式**；外部口径「任何 FULL 画面（非 APS-C）>30p 只有 DFD，APS-C 1080p 到 60p 才有 PDAF」（dpreview 存档，OPEN_QUESTIONS）。SDM18 的 `tPdafPixel=(13,81,2,6)` 里 `IntervalH=2` 只是 PD 像素间隔字段（H=2 特例全过），**不是** h 因子，不能当「h=2 有 PD」的证据。SDM18 `+0x8C=1` → 44B 门对 eSM42 是开的（stock 就开）；但 44B 不是 PBLM 产品前提（E4：44B 被 SDM10 关着仍有 f_entry/product；`sdm8c` 单独开 44B 无改善）；44B 申请存在 ≠ 相位有效。
- **结论**：门可绕（改 f0c 等数值），但 ① 同属 fatal 触发面；② h2v2 的 PD 物理上很可能没有（◇强，未 live）；③ 字段级 clone18 从未上机。**判定：不可行/低概率；若只做诊断，见 §6.2。**

---

## 4. 路 3：`SDM18+0x8E=1` 是什么？改回 0 会怎样？

### 4.1 它是什么（◆ 读点全集）

- 位置：SDM18 body +0x8E，PA **`0x4_1EAF99EE`**，1 B `00→01`（当前栈在装）。
- 主读点：`0x34D870` = `SDM[T0[cam+0x17E4]]+0x8E`（严格返回 u8 0/1）。`0x3775A0` 里 `tst w0,#0xff; b.ne 0x3775C0`，**还要** `0x38A000()==0 ∨ 706.bit2!=0` 才 `str #2,[ctx+0x6F0]`（→ 6F0=2 → state18 自持/生成）。它也在 `0x379430` 尾调，用于 pathB trip（`0x376940`）。
- 其他读点：`pblm_pas 0x7F1BB4`（门首）、`g_write 0x89B744`、layerA `0x7F26F0@0x7F2940`（flags）、`0x896D00` 记录/plan 构造器、`0x8AF4C8` 导出器。
- **它不是 PD 数据源**：`+0x8E=1` 只把 `0x7F1BB4` 首门打开；SDM18 仍 `f0c=0` → 在 `0x7F1BF8` 挂。`0x34D870` 不写 DTO/block s16；`0x379430` 的 pathB 也只是状态机分支。

### 4.2 改回 0 会怎样（◆ 历史对照）

| 配置 | state18 | `0x6F0=2` 占比 | W20A nz | gate ent/ext/ret0 |
|---|---:|---:|---:|---|
| 60p clean（`361+T0+A0`，无 SDM18 补丁） | **+2**（r5-60Δ/r6b-60Δ；r4-60=2） | **0.1%**（+4/3859） | 0 | 0–10（r4 0；r5 +8；r6b +10） |
| S6（`+SDM18+0x8E=1 +NOP1/2`；r5r60-nop12） | **2015** | c440 处 2015 次（`ctx6f0=2`） | **1755** | **1755/1755/1755** |
| 30p clean（SDM1 原生 `+8E=1`） | 445–530 | 27.1% | 440–544 | 448–544（r4 544/r5 448/r6b 449） |

- 改回 0 ⇒ 回到 clean 60p：`state18` 从 2015 → +2、`0x6F0=2` 0.1%、`W20A nz=0`、gate≈0–10；`pblm_pas` 在 `0x7F1BD0` 早退（0x7F1BB8 cbz → 0x7F1BD0）。**唯一打通的 state18/门/环全丢**；而 PD 仍然没有（本来就 f0c=0）。
- 改回 0 还会让后续「若要做字段级 clone18」失去 `0x7F1BB4` 首门 → 反过来证明：**+0x8E=1 是 SDM18 产 PD 的必要条件，但远不是充分条件**。
- 判定：**不要回 0**（纯回归；除非做反向对照）。

---

## 5. 路 4：别的闭环路径（逐条判）

| 候选 | 判 | 依据 |
|---|---|---|
| REC 中「另一个 PBLM 任务」 | ✗ 不存在 | `0x714820` 唯一 caller `0x713580`（唯一 BL `0x714444`）；`0x713580`=iefw_pblm 任务（`0x715D28/DA8/E28`），由 `0x714670` 发 DTQ 唤醒；job=AF 请求 `0x37B240`（视频帧任务 `0x939F40@0x93A0E0` / 静照 `0x38A5BC`）→`0x849740`→`0x8BC0D0` 组 0x260 job。rec-only 8 s `w27p=0`（2/2） |
| 30p 的 SDM1（h1v1 原生 PD） | ✗ 不可用 | 30p clean = eSM34→T0[34]=1→SDM1（h1v1 6084×4070、7-wide、tPdaf 13/81/2/12、d1=d2=12、+8E=1/+8C=1/+8A=0）。60p REC eSM=42 100%（ns3 257–587、ns4 241–610）；eSM34 只在 30p 行（T3[34]=2997、T4[34]=30）。搬 SDM1 到 60p = 改行/eSM → 同 fatal 家族；且 6K h1v1@30p 与 60p 时基不兼容 |
| `0x374450` F 门 | ✗ 不产数 | 在 `0x388100` 内：lens+0x2A→F 表（28 项 F1.0–F22×100）→ 与 EEP `0x5C26=800`(F8.0)/`0x5C7E=1800`(F18.0)/`0x5C40=1800`、`ctx+818 bit4` 比；ret0/ret1 决定 `S+9C=1/2`、是否进 `0x381D90`。**不读 SDM/eSM；不写 s16/block**。当前 F1.8 → `ret0=1755/1755` 已全过；改门限/旁路只会更早/更晚关掉已存在的 payload，造不出新 s16 |
| re-arm / B8 行 / row4 | ✗ | `0x38A200`/`0x38A180` 写 B4=1、B0←cam+0xB94、S+9C=0、ctx+580、清 S58/49/BE/28/4C/54；**不碰 block s16/T/anchor/R 表**。REC 起 B8 4→1 是 9EC==0 → *CD=1 → 0x3342F0 → 0x38A200 → `0x389390(1)` → row1；它换 `S88/S8C/S90/S94`，不改 s16。要 row4 需 REC 时 9EC≠0（D38∈{1,3} 或 D38=2∧W4），**无已证旋钮**；且 row4 的 `S8C=−1` 只是「永不放 5」，不等于合焦 |
| 预览 eSM46（h1v3）在 REC 仍在跑 | ✗ 现窗没有 | ns3/ns4 REC **eSM=42 100%**；旧 U7/prov 的 7.6–10% eSM46 是旧配置/混窗，已被 rec-only `w27p=0`（2/2）更正（`offline_gate0_recording` §0-5）；即便有，也是 preview 行产数，不是「REC 中更新」 |
| DFD / 对比度 AF | ✗ 另一条路 | `0x38F144` 残差路径只在 `0x38ECF0` 见 `ctx+5==3` 时进；与 `0x388100→0x381D90→0x3830A0` 无交叉；无 S5 60p DFD 可用证据；**也不写 s16**（s16 是 PD 残差表） |
| 改 s16 公式/零点（让 eSM42 的 1757 变小） | ✗ 不要 | s16 的 5 量（A/d0/C/S1/S2）全在 stage A `0x379AE0`；**没有 per-mode 分支**；SDM 几何/area/tPdaf/d1/d2 全不进 s16（唯一 SDM 字段 f0c=4 在 SDM1/SDM10 同值）。只能全局改（`0x37AB44` ×10 / S1 hdr / C）→ 会把 preview 的 s16=0 一起改掉、改 `|s16|≤20` 与 score 斜率（旧 s16scale 轮 main=0~30）。1757 是同镜头正常大残差（ns1 1298；池 61..1972），不是 60p 专属尺度错 |
| 用 D0 合成 s16 / 写公式的代码 patch | ✗ | 无安全 code cave（519 §36：app text ≥0x40 零填充 3916 处但 ret 前 0 处；唯一大零区是活动 BSS → 写即挂）；也无现成机制 |
| 让 REC 的 pick 选回桶 31（H2 分支） | ○ 唯一「不产数也能拿到 ≤20」的可能 | 见 §1.3 / §6.3：**前提是 H2 成立**（T2 仍含桶31、mode≠2/count≤1）。而 `D+0x36E` 历来 0、两行 S+88 低字节都=1 → 都落 mode2；H2 先验低。若真成立，才值得改 `0x37F4E0` 的 mode/count 支路 |

---

## 6. 可行性排序 / 地址字节 / 判据

### 6.1 排序（按「能否达成 60p REC 闭环」）

| 序 | 路径 | 结论 | 一句话依据 | 风险 | 建议 |
|---:|---|---|---|---|---|
| 1 | **不投；接受「60p REC = 录前快照」边界** | ◆ **唯一推荐** | 闭环所需新 PD 无来源；所有产数端改动被 fatal 判死；边界句见 §7 | 0 | 交付边界 |
| 2 | **0 改动的判决读数**（block s16 / T2 / mode / fill·commit，§6.3） | ◆ 最高信息/最低成本 | 判 H1 vs H2；只有 H2 可能让 REC 选到 ≤20 的旧候选 | 0 | 下一枪若还想动，先做这个 |
| 3 | **字段级 clone18（SDM18 f0c/f28/d1/d2）** | ◇ 低概率；仅诊断 | 唯一未试、理论上能过 `pblm_pas` 的路径；但属 fatal 家族 + h2v2 很可能无 PD + 几何连变 | 高（≈1 s fatal；需拔电池） | 不推荐；要试先读后写、单变量 |
| 4 | `T0[42]=10` / `=7` / `=14` | ✗ 已判死 | 604/608/307/593；≥9 次 fatal | 高 | 不重开 |
| 5 | clone18 整块 / route A / SDM18 指针 1 B | ✗ 已判死 | 604/608/305 | 高 | 不重开 |
| 6 | `SDM18+0x8E=0` | ✗ 回归 | clean 60p state18 +2；无 PD 收益 | 中 | 仅反向对照 |
| 7 | 30p SDM1 / 改行 eSM / 改 SDM body 为 h1v3 | ✗ | eSM 不在 60p REC；行/消费者不匹配 | 高 | 不投 |
| 8 | 改 `pblm_pas` 门代码 / 改 f0c 门 | ✗ | 除零 + 4 处+layerA + 无 cave | 极高 | 不投 |

> 静态「是否值得再打一枪」的排序：**0 改动的 block/T2/mode 读数 > 字段级 clone18 诊断 >> 其它（死）**。

### 6.2 要改的地址/字节（PA；全部 `0x4_…`）

**A. 若做字段级 clone18 诊断（◇ 低概率，仅诊断；先读后写、单变量、备拔电池）**

| 字段 | PA | 原值 | 建议试值 | 备注 |
|---|---:|---:|---:|---|
| `SDM18+0xA2` f0c | **0x4_1EAF9A02** | 0x0000 | 0x0004 | 非 0、与 f28 相等 |
| `SDM18+0xA4` d1 | **0x4_1EAF9A04** | 0x0000 | 0x0004 | 非 0、与 d2 相等；H=rectH/d1（+8A=0） |
| `SDM18+0xB0` f28 | **0x4_1EAF9A10** | 0x0000 | 0x0004 | =f0c |
| `SDM18+0xB2` d2 | **0x4_1EAF9A12** | 0x0000 | 0x0004 | =d1 |
| `SDM18+0xA8` out1[5] | 0x4_1EAF9A08 | 0x0000 | ○（未定；可能需 rectW 类值） | 门不查；层A dims 用（`0x7F1C94` 读） |
| `SDM18+0xAA` out1[6] | 0x4_1EAF9A0A | 0x0000 | ○（334? / 427?） | `+8A=1` 才用于 H；`+8A=0` 时 H=rectH/d1 |
| `SDM18+0xB8` out2[6] | 0x4_1EAF9A18 | 0x0000 | ○（334?） | 同上（out2） |
| `SDM18+0x8A` +8A | 0x4_1EAF99EA | 0x00 | **保持 0** | 改成 1 = 走 out1[6] H 分支，需再配 out1[6] |
| `SDM18+0x8C` +8C | 0x4_1EAF99EC | 0x01 | 保持 1 | 44B 门（stock 就开） |
| `SDM18+0x8E` +8E | 0x4_1EAF99EE | 0x01（当前栈） | **保持 1** | 首门；`+8E=0` 时 pblm_pas 早退 |
| （不要动）`T0[42]` | 0x4_1EAD48B8 | 0x12 | 不改 | 死路 |

> 数值只是「过门 + 容量」的最小自洽候选：`+8A=0,f0c=f28=4,d1=d2=4` → `H=1708/4=427`；`W0=3032/4≈758→stride 1024`、`W2=3032/12≈252→512`；`w26≈3072×427≈1.31 MB ≤4 MiB`（○：rectW/rectH 取自 SDM body Hact/Vact，未 live 读；`pblm_pas` 的 rectW/rectH 口径以 live 为准）。若容量/几何不合，先回读；这是**唯一**未试路径，不保证。

**B. 现行基线（不要动；供回读核对）** —— 361+T0+A0 + SDM18+0x8E=1 + NOP1/2 + v6 门 + A1 pick：
- `T0[46]` PA `0x4_1EAD48C8` `07→0a`；`T0[42]`=`0x4_1EAD48B8`=0x12（18）。
- SDM10 的 T0 包：`0x4_1EAFA002` 08→04（f0c）、`0x4_1EAFA004` 04→01（d1）、`0x4_1EAFA010` 0D→04（f28）、`0x4_1EAFA012` 08→01（d2）。
- SDM10 的 A0：`0x4_1EAFA008` 0000→17B0（6064）、`0x4_1EAFA00A` 17B0→014E（334）、`0x4_1EAFA018` 0000→014E（334）。
- `SDM18+0x8E` PA `0x4_1EAF99EE` 00→01。
- NOP-1 `0x4_1CDB3CE8`（0x37DCE8 `60090054`→`1f2003d5`）；NOP-2 `0x4_1CDBF69C`（0x38969C `a0150054`→`1f2003d5`）。
- v6 门：`0x4_1CDB1458`=`81008052`、`0x4_1CDB14E8`=`82008052`（x4[0x0C] 1→4）；G3=150 stock（EEP `0x5C50/56`）。
- A1 pick：`0x4_1CDB5524`（0x37F524）`e0053037`→`2f000014`（`b 0x37F5E0`）；只在 `0x37F4E0` default 支（mode=2）且 count>1 可达。
- 回滚：写回原值 / 拔电池（清 DRAM+代码 patch+整套 S6，需重装）；**NAND 零写**。

### 6.3 判据（可证伪；区分「没触发 / 触发了没生效 / 生效了被清掉」）

**P0（0 改动，先做；判 H1/H2，并确认「冻结」不是采样伪影）** —— 同一 REC 起落（50 ms 32 列 + 读表）：
| 量 | 地址 | 判据 |
|---|---|---|
| block s16 | `R+0x6290+2*(0xC36*pass+idx)`（pass=0/1 → block0/block1，0xC36=3126 项步长）；`R=[S+0xC0]`；pass=`S+0x80`，idx=`S+0x14` | preview: idx388=0（ns3）/431=23（ns4）；REC: idx348=1757 / idx389=−112。**读 REC 时 idx388 是否仍 0、348 是否 1757**：并存 → H2（或两格并存）；388→1757 → H1；T2 里还有桶31 且 `mode≠2` → H2 |
| T2/T1 表 | `R+0x30B8`（779×16B）、`R+0x8` | 桶集合是否有 29/30/31/32；REC 还有 → H2；没有 → H1/H5 |
| mode / list | `[sp+0x114]`（mode）；`[list+0x7a0]` count、`[list+0x7a1]` flag；`0x37F4E0` 入口 w0；分支计数 `0x37F420`（argmin）/`0x37F5E0`（A1 支）/`0x37F530`（桶和最大）/`0x37F5C4`（mode0 末条） | mode=2 且 count>1 → A1 可达；否则 H2 |
| fill/commit/stageB 计数 | `0x37C400` 入口、`0x37DCD0` 入口、`0x37AB44`/stage B `0x37AAE4` 前 | REC 中 0 → 无新 fill（已由 `w27p=0` 强提示）；>0 → transition 有新填 |
| eSM / D 字段 | `cam+0x17E4`、`D+0x36E/0x36F`、`D+0x58`、`S+0x13/0x14/0x80/0x7C` | 确认 42 恒定、mode 算路 |

**P1（字段级 clone18 若做）**：
- **没触发**：`pblm_pas` `0x7F1BB4` / `0x7F1BF8` / `0x7F1C54` 计数（或 log 0xAF / 0xB7）、`w27p` 等。
- **触发但没生效**：`0x7F1C54` pass>0 但 `f_entry 0x89E8DC`=0、DTO 无、stage B 无 valid（w11=0）、block s16 不变。
- **生效**：`0x7F1C54`>0 ∧ `f_entry`>0 ∧ DTO valid ∧ stage B w11>0 ∧ block s16 变 ∧ **D0 走时 s16 也变**；再接 `0x381D90` 出口 / `S+30/34/38/3C/40/50`、`S4C`、`S+78`、`s98=5`。
- **安全判据**：REC 10 s 无 fatal「请关闭相机」+ 文件 1920×1080 全幅 + 静照正常 + 30p 正常 + 回读补丁在。
- 任一阶段 0 → 判「此路不通」；不要在未读 `0x7F1C54`/`f_entry` 前就宣称「SDM18 能产 PD」。

**P2（「冻结」结论的反证）**：
- 若 REC 中 `block s16` 在 D0 变时也变、或 `w27p>0`、或 `pblm_pas` 对 eSM42 有 pass → 「冻结」被推翻，回到产数端找。
- 若 REC 中 s16 恒定而 D0 继续被推 → 冻结成立（ns3/ns4 已两次）。

### 6.4 判死/边界声明（诚实）

- **◆ 已证**：REC 中 `s16` 恒定（ns3/ns4 直读）；REC 中 `w27p=0`（2×8 s 直读）；SDM18 f0c=d1=f28=d2=0（字节）；`pblm_pas` 在 `0x7F1BF8` 必挂；（旧 prov）SDM18 无 f_entry；T0[42]=10/7/14 与 clone18/route A 均 fatal。
- **◇ 强推断**：fatal 触发面 = eSM42 resolved SDM ≠ stock SDM18；h2v2 相位被片内合并 → 无有效 PD。
- **○ 未定**：fatal 置位点；H1 vs H2；字段级 clone18 是否 fatal；h2v2 是否真的「物理无 PD」（未 live）；「只切 PD 配置」不存在现成指针（从静态读点看是未见，不是不可能）。

---

## 7. 终局：如果都不行 → 「60p 只能吃录前快照」意味着什么

1. **60p REC 的 AF 是开环的**：`s16` 只在 REC 起点被选一次（从旧 record 表/block 快照），之后不随 D0/目标更新。驱动仍按这一张「录前表」推 D0：ns3 推到 AC=13607、ns4 推到 7433；`S4C≡0`，`s98` 永远到不了 5，CALL 不停（要等 STOP/超时）。**这不是「追焦慢」，是 loop 根本没有反馈输入**。
2. **`s16≤20` 只能在录前 state 拿**：
   - 全部 32 列窗里，**唯一直接读到的 `|S30|≤20`** 是 ns3 的**照片态 state18 / row4 冻结快照**：`s16=0`、`S30=S34=0`、`B0−D0=2`、`idx388/(col19,row9)`、`B8=4、s8C=−1、s98=3` → 它是 pre-record state（照片 AF 的遗留），且 `S8C=−1` 把 3→5 门关死（不跑、不合焦）。
   - 半按窗：`min|S30|=88`（`offline_halfpress_cycle`），**没有 main s16≤20**；s16 池未知。只有 ◇ 级反推候选（sfields4 431 |s16|≈4–13；无直读）。
   - **即使录前拿到 ≤20，REC 起的第一拍也会把它换掉**：ns3 0→1757、ns4 23→−112，s70 idx 388→348 / 431→389。⇒ 「录前合焦 → 按 REC」在当前栈里**不会**把 s16=0 带进 REC（至少 ns3/ns4 没有）。
3. **于是 60p REC 的「合焦」只能靠运气**：REC 起点选出来的那个 s16 恰巧 ≤20（且 `|B0−D0|≤208`、`w19≥|S3C|` 连 5 拍）→ S4C=5 → s98=5 → CALL 停。全数据里**从未**出现过 main `|S30|≤20`（s16scale2 min 72、halfpress min 88、ns1 1298、ns3 1757、ns4 −112）⇒ 没有先例。
4. **要真正闭环，必须回到产数端**：给 eSM42 一条能过 `pblm_pas` 的 PD 来源——但 12-12 的全部尝试（T0[42]、clone18、route A、指针…）都 fatal；未试的字段级 clone18 也踩同一触发面 + h2 物理。**在「不改 fatal 家族 / 不改 h2v2 物理」的前提下，60p 真 PDAF 不可达**；FULL >30p 原厂本来就是 DFD（外部存档）。
5. **一个可交付的边界句**：
   > 「60p（eSM42/SDM18）REC 期间无 PBLM 产数（f0c=0），s16 恒为录前/transition 快照值；D0 被这张表推到端点而 s16 不变（ns3/ns4）。要 s16≤20 只能在录前 state 拿（照片态 state18/row4 的 s16=0 是唯一直接读数，且 REC 起会被换掉）。因此 60p REC 不能闭环 AF；要真 PDAF 必须让 eSM42 走 h1v3（fatal 家族，未解）——这是当前边界。」
6. **能推翻「不行」的读数（下一枪若打）**：① REC 中 `block s16` 随 D0 变；② `w27p>0` / `pblm_pas` 对 eSM42 pass / `f_entry>0`；③ H2 成立且改 pick mode 后 REC 选到桶31（s16=0）→ 但这是「选旧候选」，不是「实时更新」；④ 字段级 clone18 过门且 f_entry>0、payload 有效（能过 F2 且追焦）。

---

## 8. 证据索引 / 自检

- **冻结实证**：`pdmulti_60p_ns3.txt`（rows 0–256/257–587/588–2199；s30=0→1757、D0 9371→13607、S4C=0、s70 0x1840913→0x15c0814）、`pdmulti_60p_ns4.txt`（rows 0–240/241–610/611–2199；s30=23→−112、D0 8992→7433、S4C=0、s70 0x1af0a15→0x1850914）、`offline_rec_s16_shift_20261218.md`、`offline_preview_af_state_20261218.md`、`offline_halfpress_cycle_20261218.md`（min |S30|=88）、`offline_halfpress_state5_20261218.md`（sfields4 431 ◇）。
- **链条/地址**：`MASTER_CHAIN_BIBLE_20261218.md` §2.1 PBLM 6 门、§2.2 stage A/B、§2.7 state、§3.1 S、§3.2 D、§3.4 R、§3.6 ctx/cam/ST/out、附录 A；`h1v3_final_scope.md` §1.2–1.4（f0c 门/读点）、§2.2（T0[42]、A 配置）、§4.1（fatal 史）；`pblm_gate_static.md`（0x714820 六门）；`6f0_cause_or_effect.md`、`state_inputs_30p_vs_60p.md`（0x34D870/6F0/T0 读点）。
- **历史判死**：`analysis/593`（T0[42]=7+D1e → 取景/录制花屏；结论=3:2 clone 不可行，T0 映射本身可用）、`analysis/604`（B1 T0[42]=10 → 录报错；clone18 → 左半+1 s 报错）、`analysis/608`（T0[42]=7+D1 → fatal；B-full 仍 fatal）、`analysis/687`（≥9 次 fatal 审计、触发面/未定位）、`analysis/603/307/305`；`work/round11/offline_e_path_20261217.md`（T1 class 不是分水岭、0x83EA80 盲、可见注册不够）、`trial_error_ledger.md` A-09/A-16/B-02/E-13。
- **产数门/无 product**：`offline_gate0_recording_20261217.md` §0-4/§1（rec-only w27p=0、f0c=0 链、prov SDM18=0）、`offline_request_mix_20261217.md`（请求 eSM 份额、T0 getter）、`b2_reassess.md` §3.2（f0c/f28/d1/d2→W/H/w26、+8C 44B）。
- **8E / 6F0**：`6f0_cause_or_effect.md` §2.4/§2.5（0x34D870 逐指令、+8E 读点）、`h1v3_final_scope.md` §1.3（+8E 读点全集）、`state_inputs_30p_vs_60p.md`。
- **其它路**：`hist_443_60p_sweep.md` §（DFD/外部）、`OPEN_QUESTIONS_20261217.md`（FULL>30p 只有 DFD）、`MASTER_CHAIN_BIBLE_20261218.md` §P14（F 门）、`evf_lefthalf_fix.md` `0x97C4C0`、`offline_request_mix_20261217.md`。
- **自检**：ns3 `s16=1757→Δ=((150733·1757+0x8000)>>16)=4041→13607+4041=17648` ✓；idx：`0x1840913&0xff=19,(>>8)&0xff=9,>>16=388=9·41+19` ✓；`0x15c0814→20/8/348` ✓；`0x1af0a15→21/10/431` ✓；`0x1850914→20/9/389` ✓；PA 换算用 `file+0x4_1CA36000` 复算；SDM18/SDM10 字节用 `work/compress_pr_app.bin` 直读核对。
- **边界**：只读离线；未连相机；只写本文件；未改其它文档/镜像/NAND；ns5 无 50 ms 窗（已在头注说明）。

