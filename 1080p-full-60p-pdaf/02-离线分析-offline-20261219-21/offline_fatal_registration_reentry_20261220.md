# round11 · offline：写 T0[42]=10 之后「重进 mode / 重新注册」能不能避开 fatal？

> 2026-12-20 08:21–08:50｜子代理 `fatal-registration-reentry`｜**只读离线**：只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）+ 既有报告/脚本；**未连相机、未跑 QEMU、未 stage**；**只写本文件**。
> 口径：`file`=app 文件偏移；VA=file+`0x1_1CA36000`；PA=VA+`0x3_00000000`。级：**◆** 直读/逐指令｜**◇** 强推断｜**○** 未证｜**✗** 已否。
> 主读：`offline_fatal_root_cause_20261220`、`offline_esm_selection_newpath_20261220`、`offline_e_path_20261217`（§3.5）、`offline_closedloop_60p_20261218`、`offline_s9_route_restart_audit_20261218`、`analysis/774b`、`604/608/307/309`、`trial_error_ledger`。本轮新增静态：18 个 `0x83CCF0` 调用点的归属/调用者、mode 链对 getter 的调用核对、候选「注册载体」刷新时刻表。

---

## 0. 一页纸（裁决先写）

| # | 问 | 直答 | 级 |
|---:|---|---|---|
| 1 | **「注册」在哪、何时发生？** | **没有「进 mode 时把 SDM 元组拷一份存下来」的对象。** SDM 映射只有 T0 一条 getter `0x83CCF0`（18 个 BL 调用点，**全部用时现读**）；mode 选择链 `0x839D50→0x83BA00→0x83B180→0x83B440→0x4E09D0→0x939A10` 自己**不调** `0x83CCF0`/`0x83EC90`，它只选 eSM（list1 行）+ 填 sDriveInfo（f4/eSM/fps/param/T5/T6），**不含 SDM id/几何**。所谓 registered tuple = **按 resolved SDM id 键控的静态表**（body/VdOut/TG/desc-bigcfg/map-ims，镜像各 1 份、无写者）→ T0 改后自动按 id10 取整套。 | ◆ |
| 2 | **T0[42] 实时读 or 进 mode 读一次存副本？** | **实时读（◆）**：`0x83ccf8 ldr w1,[x0,#0x1c]`（eSM）→ `0x83cd04 ldr w0,[x0,w1,uxtw#2]`（T0）。18 个调用点覆盖 请求派发 `0x89F364`→`ctx+0x1B0`、plan `0x4EA7A8`、VdOut 几何 `0x4DFB30/0x4DFC14`、显示 `0x89BEA4/0x89C14C`、fill record `0x8CEAC8`、字段 getter `0x83EDA0/0x83EE00/0x83EE50/0x83EEA0`… 每处**当时**从 `cam+0x17E4` 的 eSM 查 T0。**无 SDM id 缓存**；只有两个 old-id/lastSDM cell（§2，自动更新）。 | ◆ |
| 3 | **写完「重进 mode」能刷新什么？** | ① **SDM 派生不需要重进**：T0[42]=10 后下一次 plan build 就比 `old id 0x1_0FA4B980`(18)≠10 → `plan+0x88=1` → `0x97CF90` 写 CE头+8=1 → `0x97B060` **强制 re-apply**（一次；无错误码，`e_path §3.5`）。② 切图像区域/帧率真正能刷的是 **eSM 级状态**（eSensorMode Current/Request + 24B VdOutInfo）——`0x83EA80` 谓词只看 `Current eSM == row eSM ∧ memcmp(24B)`，**对 T0 盲**（T0 写后仍返回 1「已应用」）；eSM 变（46→30→46 / 46→34→46）才走 re-apply。③ 但那一层**不含 SDM 几何**；`T1[42]=video` 等 eSM-keyed 静态值重进 mode 也不会变。 | ◆/◇ |
| 4 | **历史有没有「写完→切→REC」？** | **有「写后重新进普通模式再 60p REC」的旧例**：**307 的 T0[42]=14**（明写「跨 warm 全保留；普通模式实测」）→ 取景满、录 60p 左半、几秒后 fatal；**608 的 T0[42]=7**（服务模式 stage 后必须 warm boot 进普通模式）→ 按快门录 10 s → fatal。**没做过**的是：**普通模式已在 FULL 60p 预览中热写 T0[42]=10 → 切图像区域/帧率 → 切回 → REC**（○ 唯一空格，= 本枪）。604 B1 的 T0[42]=10 是服务模式里直接写→录 10 s（同 07:42 的「写→REC」）。 | ◆/◇ |
| 5 | **值不值得投？** | **低。** 静态无承载体（§1–§2）+ 旧账已有写后重进普通模式的反例 ⇒ **P(不 fatal) ≈ 5–10%**（主观；T0[42]=10 单枪 15–25% 里「切 mode 能改命」的那一小块）。1 boot / 4 B / 信息明确：**死 ⇒ registered-tuple 模型封口**。**打分 3.5–4 / 10**（信息 6.5）。对照：N1（行 eSM 42→30，16 B）**6.5/10** 仍优先。 | ◇ |
| 6 | **下一枪（若投）** | 写 `0x4_1EAD48B8` 18→10 → 回读 → **不按 REC** → 图像区域 FULL→**APS-C 16:9 59.94p**（等 `0x4_172BDBC4` 46→**30**）→ 切回 **FULL 16:9 59.94p**（回读 `0x4_172BDBC4`→**46**、`T0[42]`=10）→ **按 REC** → 1 s 内看 ID117 → 读 `0x4_172BDBC4`(→42)/`0x4_0FA66970`(→10)/`0x4_0FA66978`。**还是 fatal ⇒ 模型不成立/不够**（eSM 级 re-apply 已给过，仍死）→ T0[42] 家族封口。回滚＝写回 `0x4_1EAD48B8`=18；fatal 后 console 断→电源周期（DRAM 补丁跨周期仍在）→服务模式写回 18；NAND/EEPROM 零写。 | ◇ |

**一句话**：**「写 T0[42]=10 → 切走再切回」不是一条新机制，而是一个空转：T0[eSM]→SDM 全链用时现读、无 mode-entry 快照；T0 改后的「重注册」本来已自动发生（old-id→state 1→强制 re-apply），mode 切换能额外刷的只有 eSM 级身份（不含 SDM 几何）。旧账里 307/608 在写后重新进过普通模式仍 fatal。要投只值 1 boot 3.5–4 分，判「死 = 模型封口」；不投则推进 N1（行 eSM 42→30）。**

---

## 1. T0[eSM]→SDM 的 18 个读点：全部「用时现读」（◆）

`0x83CCF0` 全镜像 **18 个直接 BL 调用点**（本轮独立全字扫描，与 `offline_t0_30_to_10_byte_plan` §2.9 的清单逐项相同）：

| # | 0x83CCF0 调用点 | 所在函数 | 角色 / 何时读 |
|---:|---|---|---|
| 1 | `0x83EC98` | `0x83EC90` SDM 解析（30 caller） | **每请求/每几何**：派发 `0x89F364`→`ctx+0x1B0`；`0x8AE66C`/`0x8AEA0C`/`0x8AEF9C`；modeRecord `0x8CEAD8`；plan `0x4EA7C4`；6F0 `0x34D880`；镜头 `0x51AD58`/`0x51AF24`/`0x7D860C`；`0x83BC3C`（helper）等 |
| 2 | `0x83ECC4` | `0x83ECB0` 行参数 validate（22 caller） | 每次 builder（plan/请求/显示） |
| 3–6 | `0x83EDB0`/`0x83EE10`/`0x83EE60`/`0x83EEBC` | `0x83EDA0`/`0x83EE00`/`0x83EE50`/`0x83EEA0` | 按 drive 取字段的小 getter（3/11/9/10 caller）——**每次调用现查 T0** |
| 7 | `0x4EA7A8` | `0x4EA780` plan builder（6 caller） | 每次 plan build：`w21 = T0[obj+0x1c]` 与 old `0x1_0FA4B980` 比较 |
| 8–9 | `0x4DFB30`,`0x4DFC14` | `0x4DFAA0` VdOut 几何派发（5 caller） | `0x89F3A4`（请求首段）/`0x8ABB8C`/`0x8ADD3C`/`0x8AF03C`/`0x8B82CC` |
| 10–11 | `0x89BEA4`,`0x89C14C` | `0x89BE60` 显示 g_write（2 caller） | `0x89C524` / `0x8ABFBC`——每帧显示发布 |
| 12 | `0x8CEAC8` | `0x8CEAA0` fill record（0x78 B；`+0=resolved SDM id`；3 caller） | `0x89C1BC`/`0x8ABE3C`/`0x8B6238`——每条 fill 描述符 |
| 13–18 | `0x2DF7DC`→`0x2DF7A0`；`0x2E7C8C`→`0x2E7BD0`；`0x4FDD38`→`0x4FDCD0`；`0x82D078`→`0x82D050`；`0x82D4B4`→`0x82D330`；`0x8ABD48`→`0x8AB…` 段 | 5 个小构造器 + 1 段几何/记录族 | 各 2/1/回调/1/4 caller；结果写进各自 out 结构（`+0` 等），**不写全局缓存** |

- getter 逐指令：`0x83ccf0 mov w1,#0; cbz x0; ldr w1,[x0,#0x1c]; adrp/ldr x0=*[0x83CD10]=T0(0x1_1EAD4810); ldr w0,[x0,w1,uxtw #2]; ret`。**无 cache、无 last 值**。
- **mode 选择链不碰 getter**：`0x83BA00`/`0x83B180`/`0x83B440`/`0x4E09D0` 内无一处 `0x83CCF0`/`0x83EC90` 调用（18/30 个调用点逐一对过；`0x839d50..0x83c000` 区间唯一 0x83EC90 命中 = 独立 helper `0x83BC20` 的 `0x83bc3c`，不是选择函数本体）。该 helper **`0x83BC20`** 由 **`0x9398F0` 的 record 构造器**在 `0x939910` 调——**同样是当时现查 T0**。
- **mode 选择 wrapper `0x939B70`**：`0x939b78 bl 0x4E09D0`（选 list1 行 → 30B temp）→ `0x939b88 bl 0x939B20` → **`0x939b34 bl 0x83EC90`（现查 T0）** → `0x939b54 bl 0x939A10` 写 C 槽 `cam+0x17C8..0x17F7`（eSM 在 `cam+0x17E4`=0x4_172BDBC4）。⇒ 连「进 mode」自己也是拿**当前** T0 现算，不是存的旧 SDM。
- T0 **无 app 写者**（只读链接期常量；补丁来自 EL3）：`T0[42]` file `0x209E8B8` / VA `0x1_1EAD48B8`，`T0[30]` `0x4_1EAD4888`，`T0[46]` `0x4_1EAD48C8`。

---

## 2. 「注册」的候选载体与刷新时刻表（◆/◇）

| 候选载体 | 地址 | 写者 / 何时 | T0[42]=10 之后 |
|---|---|---|---|
| **per-id 静态注册**：SDM body 指针 / VdOut / TG / desc+bigcfg / map→preset-ims | 见 774b §1.3–1.4 | link-time 静态 1 份，无写者 | **随 resolved id=10 整套换到 id10**（无 stale；id10 就是 eSM46 每天在用的那套） |
| **eSM 级身份**：eSensorMode Current/Request/Next | `0x16E602C0/C4/C8` | `0x83E7D0`（Request）/ `0x83EB20`（commit）；caller 0x84CA50/0x84CA9C/0x94950C | **不因 T0 重写**（`0x83EA80` 谓词盲）；eSM 变才 re-apply |
| VdOutInfo 24B | `0x0FA5E608/620/638` | 同上 | 同上 |
| C 槽 sDriveInfo 48B（eSM@`cam+0x17E4`） | `cam+0x17C8..0x17F7` | `0x939A10` ← `0x939B20`（→`0x83EC90` live→`0x83ECB0`）／g_write `0x89B8DC`→`0x939A10` | **每次已用 live T0 重算**（`0x939b34 bl 0x83EC90`） |
| planA/B（0x98 B）+ old-id `0x0FA4B980` + state `0x0FA4B97C` | `0x0FA66A78`/`0x0FA66BB8` | `0x4EA780`（`0x4EA7A8` 读 T0）；`0x97C4C0` 建容器 | 下一次 plan build 自动 10≠18 → **state=1 → 强制 re-apply**（`e_path §3.5`） |
| lastSDM | `0x0FA66970` | `0x97B060`（req id ≠ lastSDM → apply；否则 skip） | 自动改 10 |
| CE 落盘 / container | `0x172C8CC0/CF0`；`0x1D3B1610…` | `0x97CF90` / `0x97C4C0` | 随 plan apply 重写 |
| snapshot 0x168 B（eSM@+0x94） | `0x11F2BD30` | `0x956820`/`0x956850` | eSM 级；每 msg / movieCtx 刷新 |

**判读**：
- 「按 eSM 的 registered tuple」里 **唯一 T0 写后不自动更新、切 mode 才可能更新的** 是 **eSM 级 identity**（eSensorMode Current + 24B VdOutInfo）。它只有 eSM 与 24B 行信息，**没有 SDM id、没有几何**。
- 机制上的「重注册」= `0x4EA780` old-id 比对那条；**T0 一写就已自动触发**（不是等 mode 入口）。
- 所以「写后切 mode」至多补一次 eSM-level re-apply。若 fatal 检测面在 SDM/下游消费（本模型假设），**补它没有对象**。
- 换 eSM（切图像区域/帧率）会让身份从 42 变 30/34 再变回 42 —— 那是**换身份**（= N1 路线「行 eSM 42→30」的另一种走法），不是「重注册 eSM42」；`T1[42]=0x40000005`、row 24B 等 eSM-keyed 静态值不会变。

---

## 3. 历史复核：T0[42] 每次上机做了什么（◆ 除标注）

| 轮 / 日期 | 写什么 | 写时态 | 写后动作 | 结果 | 出处 |
|---|---|---|---|---|---|
| **604 B1** (12-12) | T0[42]=10（4 B） | 服务模式，361 基线 | 服务模式内直接「各录 10 s」→ REC | 录 ≈1 s 报错 | 603 §1 / 604 §2 |
| **608** (12-12) | T0[42]=7（4 B；D1 栈） | 服务模式 stage（`stage_t042_7.py`，22:43） | warm boot → 普通模式 → 60p 按快门录 10 s | fatal「请关闭相机」 | 608 §2 |
| **307 B′** (12-04) | T0[42]=14 + SDM14 h1v3 | 服务模式投送 | 「跨 warm 全保留；**普通模式实测**」→ 60p | 取景满/录 60p 左半/几秒后 fatal | 307 §3；309 §七 |
| **12-20 07:42** | T0[42]=10 | 已在 FULL 16:9 60p 预览 | 写 → 按 REC | 1 s 内 fatal | lead 口径（未落盘） |
| **未试** | T0[42]=10 | 普通模式 FULL 60p 预览 | **热写 → 切图像区域/帧率 → 切回 → REC** | — | round11 全检索无记录 |

- **307 的写后重进有明文**：服务模式投送 → 电源开关重进服务模式 verify → 再拨电源进普通模式 → 取景满/颜色正常/AF 正常 → 录 60p → fatal（309 §七 步骤 8–9、§③）。
- **608 的写也走服务模式 EL3**（EL3 触发必须电源周期回普通模式）◇：`stage_t042_7.py` 时间 12-12 22:43，608 报告同晚；「同会话 A/B（30p/60p）…按快门后录 10 s」。
- ⇒ **「写完重新进普通模式/重新按 60p 配置」已经发生过两次、仍 fatal。** 若「注册」发生在进普通模式或进 60p 配置那一刻，那它已经在 T0 写后被重做过一遍了。
- **唯一没测**：**在已处于 FULL 60p 预览中热写 → 切 eSM（图像区域/帧率）→ 回 60p**，即本轮 §4 的「eSM 级 re-apply」格。
- 口径注意：`T0[30]` 现值两份文档冲突（`WIN_CONFIG_20261219` 记 13 原值回退；`offline_esm_selection_newpath_20261220` 写「现成功态=10」）→ **上机以上机前回读为准**，本枪不依赖它（APS-C 60p 在 13 原生 / 10 已证 300/300，两条都是已跑通态）。

---

## 4. 下一枪（若仍投）：1 boot、4 B，「写 → 切 → 回 → REC」

> 前置：当前成功栈 = 361+T0+A0 + **H 三元组**；FULL 16:9 59.94p 预览（eSM46→SDM10-A）。**先 0 写回读**：`T0[42]`=18、`T0[46]`=10、`0x4_172BDBC4`(eSM)=46、`0x4_0FA66970`(lastSDM)=10、`0x4_0FA66978`(CE A)=SDM10-A 值（`w20/w19=0`、`w21=25`、`+0x10=0`）；`0x4_172BDBA8`(f4)/`0x4_172BDBD0`(param)。

1. **写** `0x4_1EAD48B8`: `12000000` → `0a000000`；回读必须 = `0a000000`。**此时不要按 REC。**
2. **切图像区域**：FULL → **APS-C 16:9 59.94p**（帧率不变），等预览稳定（1–2 s）→ 回读 **`0x4_172BDBC4` 应=30**（eSM30；T0[30]=13→SDM13 或 =10→SDM10-A，都活）。
3. **切回 FULL 16:9 59.94p** → 回读 **`0x4_172BDBC4` 应=46**（预览 eSM），**`T0[42]` 仍=10**。若回不到 46/仍 42 → 切换没生效，本枪无效（停，不判）。
   - 备选等效：**帧率 59.94→29.97→59.94**（eSM 46→34→46）。**不要**先试 拍照↔录像（上下文切换大、未知多）。
4. **按 REC** → **1 s 内**看 OSD/ID117 → 读 `0x4_172BDBC4`（→**42**）、`0x4_0FA66970`（→**10**）、`0x4_0FA66978`（CE A）。
5. **判**：
   - **1 s 内 ID117** ⇒ 本枪结论「重进无效」：**registered-tuple 模型不成立/不够**（eSM 级 re-apply 已给过、仍死）→ T0[42] 家族封口。
   - **无 ID117，eSM=42 ∧ lastSDM=10** ⇒ 「重进有效」→ 续录 10 s：满幅？文件 1920×1080？再量 s16/D0/换距（追焦）；无 fatal 只算过第一道门，还不算交付。
   - **切 mode 时就 fatal（REC 前）** ⇒ 同「无效」，且更强（eSM 级 re-apply 过程本身即死）。
   - **无 fatal 但 eSM≠42 / lastSDM≠10** ⇒ 没生效，不作模型判读（查切换/回读）。
6. **回滚**：`0x4_1EAD48B8` 写回 `12000000` → 回读 18；fatal 后 console 断 → **电源周期** →（DRAM 补丁跨电源周期仍在，不是回滚）→ 服务模式写回 18 → 回读 → 回成功栈。**NAND/EEPROM 零写**。

**「若还是 fatal」的一句话判读**：**已按新 T0 给过一次 eSM 级 re-apply（30→46，回 FULL）仍 1 s 内 ID117 ⇒「mode 入口注册旧 SDM 元组」这条候选模型不成立（或不够解释）**；剩余不变量回到「eSM42 的 resolved SDM ≠ stock SDM18」（≥9 败同族）→ **T0[42] 家族封口**，别回头再投 clone18/routeA/SDM 换身；下一站 = N1（行 eSM 42→30）或边界收束。

---

## 5. 打分 / 判据 / 边界

| 对象 | 分 | 说明 |
|---|---:|---|
| 「registered tuple 可被 mode 重进刷新」**假设** | **1.5 / 10** | 静态无载体（无 mode-entry SDM 缓存）；旧账 307/608 写后重进普通模式仍 fatal |
| 「写 T0[42]=10 → 切图像区域 → 回 FULL → REC」**一枪** | **3.5–4 / 10** | 1 boot / 4 B；P(不 fatal) 5–10%；信息 6.5（死=封口，一次把模型钉死） |
| 对照：N1（行 eSM 42→30，16 B） | **6.5 / 10** | `offline_esm_selection_newpath_20261220` §0-11；仍未上机 |

**判据（三分）**：① **没生效** = 切换后 eSM 不回 46 / 按 REC 后 eSM≠42 或 lastSDM≠10；② **生效但挂** = eSM42 ∧ lastSDM=10 ∧ 1 s 内 ID117（或切 mode 当场 fatal）→ 模型封口；③ **生效且图像正常** = 无 ID117、录 10 s、满幅 1920×1080、再谈 s16/换距。

**边界（○）**：
- 本轮纯静态 + 旧报告；**未连相机**；未重新反汇编 `0x83EA80` 的 24B 组成（引 774b/778c）。
- 未定位 fatal 的检测点/置位点（延续 `offline_fatal_root_cause_20261220` ○）；「切 mode=re-apply eSM 级」是 774b/`e_path §1.4` 的谓词 + 状态机事实的强推断（◇），未做运行期命中计数。
- `0x939B70` 是被谁、何时调（回调/事件）未钉（○）；但 `0x939B20` 内部走 live T0 已 ◆。
- 608 是否 100% 经电源周期回普通模式为 ◇（脚本 + 报告口径）。
- 12-20 07:42 的 1 s fatal 仅有 lead 口径，**无落盘文件**（本轮查无）。

**复算**：`struct.unpack_from('<I',app,0x209E810+4*42)`→18；`app[0x83CCF0:0x83CD0C]` getter；18 个 BL→`0x83CCF0` 的清单见 §1（全字扫描）；`0x939B20` 内 `0x939b34 bl 0x83EC90`；`0x4E09D0`/`0x83BA00` 区间无 `0x83CCF0/0x83EC90` 调用（上述 18/30 表逐一对过）；`T0[42]` PA `0x4_1EAD48B8`；`eSM` PA `0x4_172BDBC4`；`lastSDM` `0x4_0FA66970`；`CE A` `0x4_0FA66978`。
