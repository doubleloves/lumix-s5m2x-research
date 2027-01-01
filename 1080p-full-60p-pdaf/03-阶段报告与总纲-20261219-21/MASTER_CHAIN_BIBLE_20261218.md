# round11 · MASTER_CHAIN_BIBLE_20261218

## LUMIX S5M2X（DC-S5M2X V2.7）AF-PDAF 全链圣经

**eSM→T0/SDM→PBLM→stage A/B→commit→fill→record→（录制切换）→Y1→accept→list→pick→out×4→S+78→state→0x3830A0→F2→S4C→s98=5→停 CALL；S74→0x383CDC→ctx+57C→cmd9→lens**

> **生成**：2026-12-18 · 子代理 `fullchain-bible` · **全程只读离线**（未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM；只写本文件）。
> **输入**：`work/round11/` 的 20261216–20261218 最新离线报告；重点是 `offline_synthesis_20261217.md` §16–§17 与 20261218 的 10 份 series。
> **证据级**：**◆** = 逐指令/逐字节/直读/纯算术已证 ｜ **◇** = 控制流 + 读数自洽的强推断 ｜ **○** = 缺 live、未逐指令追死或未证。
> **地址口径**：`file` = `work/compress_pr_app.bin` 偏移；`VA = file + 0x1_1CA36000`；`PA = VA + 0x3_00000000 = file + 0x4_1CA36000`。函数/分支一律 **file + PA**（PA 写 `0x4_…`）；对象字段一律 **偏移 + PA**。
> **代码基线**：`work/compress_pr_app.bin` V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`。
> **本文只汇总旧报告结论**；不新做实验、不加探针、不改任何其它文件。冲突处以最新报告 + 已标注勘误为准。

---

## 0. 先读这一屏：口径、对象、勘误

### 0.1 对象地址速查（所有字段表的锚）

| 对象 | VA | PA | 说明 |
|---|---:|---:|---|
| **S** | `0x1_15C893D8` | `0x4_15C893D8` | AF 评估状态对象（~0xE0 B） |
| **ST** | `0x1_15C88FE8` | `0x4_15C88FE8` | `0x3843B0` 的 state 对象（`+0=state`） |
| **ctx** | `0x1_15C0C1E0` | `0x4_15C0C1E0` | 命令上下文（`+0x560=cmd`、`+0x57C=target`） |
| **cam** | `0x1_172BC3E0` | `0x4_172BC3E0` | 相机状态（`+0x17E4=eSM`、`+0xB94=镜位`） |
| **D** | `0x1_15C89050` | `0x4_15C89050` | zone / shape / 中心窗（每 Y1 由 `0x385CE0` 重建） |
| **P_cur** | `0x1_0FDF8998` | `0x4_0FDF8998` | 当前 P_DTO 快照（0x3498 B） |
| **P_obj** | `0x1_0FDF27C8` | `0x4_0FDF27C8` | `P_cur − 0x61D0` 的别名基址（`0x380560/0x380580` 的 x0）；`P_obj+0x68a8 == block0+0x628` |
| **Punit[0]** | `0x1_15C21A70` | `0x4_15C21A70` | promote 后的当前 P（`0x37DE40(Punit[0])` → R） |
| **R / R0** | `0x1_0FD61E18` | `0x4_0FD61E18` | 16 槽环 slot0；`R = [S+0xC0] = R0 + slot*0x96B8` |
| **W** | `0x1_0F870000` | `0x4_0F870000` | 全局配置；`+0x4000` 起是 EEP 参数副本（`W+0x5Cxx`） |
| **W02** | `0x1_0F875C02` | `0x4_0F875C02` | `ctx+0x818[1]`：bit2/bit6/bit7 三处行为开关 |
| **T[98]** | `0x1_1DB7EAE8` | `0x4_1DB7EAE8` | 9×8 B 模式表（`b4/b5/b6`）；`0x389390` 每拍 memcpy |
| **PD_CTX** | `0x1_15C22500` | `0x4_15C22500` | 每 slot `0xE2B8`；DTO = slot+8 |
| **arr2** | `0x1_0FDFBE30` | `0x4_0FDFBE30` | 8 槽 P 快照环（stride 0x3498） |
| **head / cur / next** | `0x1_15C8898C` / `8D` / `8E` | `0x4_15C8898C` … | record 16 槽环头 / arr2 索引 |
| **dedup** | `0x1_0FA3B424` | `0x4_0FA3B424` | commit 去重键（`=P+0xAC`） |
| **\*CD74658** | `0x1_0FA3AF94` | `0x4_0FA3AF94` | AF 阶段/模式码 1..6（只有 `==4` 跳过 `0x38A200`） |
| **retry 4 条** | `0x1_15C88FD8` | `0x4_15C88FD8` | `+6*arg10+3*zone` 的 3 B：valid / pass_cnt / fail_cnt |
| **desc10** | `0x1_1DF36CF8` | `0x4_1DF36CF8` | 10×0x14 表：`[S+A0][0]=行号→A4`，`+4=recval0`（0/4），`+8=recval1`（2） |
| **desc8** | `0x1_16E5B2A8` | `0x4_16E5B2A8` | 8×0x2C0 平面描述符（hdr 源 `+0x29C..0x2B4`） |

> **PA 速算**：任意 file 地址的 PA = `file + 0x4_1CA36000`；任意 `S/D/P/R/W` 偏移的 PA = 上表 PA + 偏移（例：`S+0x78` = `0x4_15C893D8+0x78 = 0x4_15C89450`）。
> **行内快算**：`0x38xxxx` 的 PA 形如 `0x4_1CDBxxxx`；`0x714Axx` 的 PA 形如 `0x4_1D14AAxx`。

### 0.2 报告代号（正文引用用）

| 代号 | 文件 |
|---|---|
| **SYN17** | `offline_synthesis_20261217.md`（§16–§17 是 12-17 晚函数级汇总） |
| **FAE** | `offline_function_af_eval_20261217.md`（F1–F11 逐函数卡） |
| **FCF** | `offline_function_commit_fill_20261217.md` |
| **FPP** | `offline_function_preview_pd_20261217.md` |
| **FLT** | `offline_function_lens_tail_20261217.md` |
| **AE2** | `offline_af_eval_static2_20261217.md` |
| **CF2** | `offline_commit_fill_static2_20261217.md` |
| **LT2** | `offline_lens_tail_static2_20261217.md` |
| **S16M** | `offline_s16_magnitude_20261217.md` |
| **S16W** | `offline_s16_magnitude_why_20261218.md` |
| **S16P** | `offline_s16_pick_selection_20261218.md` |
| **S16S** | `offline_s16scale_mechanism_20261218.md` |
| **PMST** | `offline_pickmode_statics_20261218.md` |
| **OUTR** | `offline_outrecord_select_20261218.md` |
| **ZAUG** | `offline_zone_augment_20261218.md` |
| **FLAG** | `offline_list_flag_7a1_20261218.md` |
| **S30** | `offline_s30_to_state5_20261218.md` |
| **P30** | `offline_30p_s16_20261218.md` |
| **CC** | `offline_callcommit_review_20261218.md` |
| **QT** | `offline_qualify_tail_20261218.md` |
| **SLOT** | `offline_slot_switch_20261218.md` |
| **REARM** | `offline_rearm_bf_20261218.md` |
| **V4** | `chain_full_v4_20261216.md`（14 段全链路 v4） |
| **INVD** | `invalid_s16_deep.md` |
| **SCORE** | `score_bitrow.md` |
| **A4R** | `offline_a4_recval_20261217.md` |
| **S98Q** | `offline_s98_qualify_20261217.md` |
| **SPHASE** | `offline_state_phase_s98_20261217.md` |
| **CONV** | `offline_convergence_mechanics_20261217.md` |
| **S74** | `offline_s74_scale_20261217.md` |
| **REC** | `offline_record_table_20261217.md` |
| **M12** | `offline_main1_vs_main2_20261217.md` |
| **GATE0** | `offline_gate0_recording_20261217.md` |
| **S1C** | `offline_s1c_20261217.md` |
| **RED** | `offline_redteam_20261217.md` |

### 0.3 必先钉死的 15 处口径（旧文/直觉容易错）

| # | 旧说法 / 易错点 | 现行结论（最新） | 依据 |
|---:|---|---|---|
| 1 | `S1 = 0x40000 − 16384·(hdr_b−hdr_a)/m` | **S1 = `0x100000` − 16384·(hdr_b−hdr_a)/m**（`0x4000000>>6=0x100000`）。P̄=1024 自然给 s16≈0，不是 451 | P30 §0.0（逐指令） |
| 2 | `w0` = 被选中的**单个** plane0 | **w0 = 簇内 w3 个 plane0 的和**（`0x37AC3C–0x37AC84`）；`u=1024·w0/w3=1024·mean`，w3 在分子/分母抵消 | S16W §0.1-1/2 |
| 3 | w3 1→4 是 4× 杠杆；w28=64 是阈值没调够 | **w3 对 s16 真实影响 ≤±10**（簇内差 ≤w28）；`w28` 只进 w3 计数循环；支 (i) 直接 `w3:=1` 不读 w28 ⇒ **w28 路判死** | S16W §0.1-3/6、S16P §5 |
| 4 | 60p 的 s16=440 是「h1v3 专属放大」/「4× 基准差」 | S1 修订后：**440 需 P̄≈1774 或 A·d0≈132 或 hdr `b−a≈+47`**（或支(ii)）；三项目前都未直读（○）。**不是已证的 60p 病** | P30 §0.1-12、S16W §0.5 |
| 5 | 30p 的 s16≈6（70× 比） | 来源只是 `S+B0−S+D0=35` 的**条件换算**，同拍 `S+74=0xFF800000`（哨兵）；**30p 的 s16 从未直读**（○）；30p 若走 S+0=1 支，`S+30` 就是 s16 现成读点，但没人读过 | P30 §0.1-4/6/7 |
| 6 | mode3 = 桶和最小 | **mode3 = 桶和最大**（Unicorn 实测，同 0x37F530 语义） | FLAG §0-12 |
| 7 | `0x37F420` 并列取先 | **并列取后**（`csel … gt`，后来的条目胜） | PMST §0-15 |
| 8 | `0x37FAB0` 的 trim 带是 `(A8,AC)` | `0x37FCB4` 的 `x24` 是 **center 结构 `{u8 cx,u8 cy,u16 idx}`**（`D+0x3C+4z`），不是 (A8,AC)；真值代入上/下界=60 ⇒ **trim 空转**。旧 (A8,AC) 带结论作废 | FLAG §3.1 |
| 9 | `[list+0x7a1] flag=0` = 被 trim 过 | **flag=0 ⇔ 合并后 count==0 → 走全桶 fallback**；flag=1 = 合并至少留 1 条。「trim 发生」与 flag 无关 | FLAG §0-2/3/4 |
| 10 | `out+0x85`=zone、`out+0x86`=pass | **`out+0x86`=zone（0/1）、`out+0x85`=选中趟 `pass`（0/1）**；`out+0x7E/0x7F`=每 zone 的 pass 位 | OUTR §0-3 |
| 11 | mode2 + flag=1 ⇒ 必得桶 30 | 缺 3 前提：**count≤1 时 `0x37F4E0` 在 `0x37F4F8` 就返回 entry0**（看不到 mode/flag）；flag=1 非常态；list 可能没有近 30 的 rep 桶 | FLAG §0-11 |
| 12 | main 的 `S+30 = 10·res/BC` | **`S+0≠0` 时走备用式 `S+30 = s16`、`S+34 = sdiv(P_A8·s16,P_68)=0.9·s16`**（`0x383824/0x383840`）；主式才用 `10·res/BC` | S30 §0-1/2、PMST §0-17 |
| 13 | `0x389098` 默认支 → s98=5 | **3→5 只有 `0x38930C` 一条**（`S4C≥S+8C=5`）；默认支把 w20 原样写回；`S6C==0` 仍为 3 | S30 §0-12（Unicorn） |
| 14 | S4C=5 → s98=5 → 自动 state5/mean | **不自动**：state5 只从 `state∈1..6 ∧ S+78≤1` 的 `0x384A14` 累积来；main 全在 state0 ⇒ 不会 state5 | S30 §0-15 |
| 15 | `call=420/commit=0` = 没发命令；`call` 是 2× | `call`=进 `0x3830A0` 次数（1/Y1），commit=写 `ctx+560=9`；**call 后有多条不写 commit 的出口**；`s16/pick` 是 out-record 层（4×/Y1），不是 call×2 | FAE F11、CC §0-3/4 |

**另外 5 条小口径**：`s16/pick_nn/pick_null` 计数在 **out-record 层**（`0x381160` / `0x380978`）；`e390` 是 `0x389390` 入口计数；`Y1` 站是 `0x389AF0`；**W+0x5C20=48** 不是 w0（w0=78）；`0x37F5E0` 的 "新候选覆盖 `x28=x26`" 只在 `W02[1].bit7=1` 时发生，13:37 live 为 0 ⇒ 不发生（FLAG §0-13、ZAUG §0-11）。

### 0.4 本文常引用的 live 窗（读数来源，别跨窗混比）

| 窗 | 文件 | 关键读法 | 告警 |
|---|---|---|---|
| v6open run1 | `pdmulti_60p_v6open.txt` | w28=32；main≈97%；s70=429×181；s16=440；Δ中位 2288；code0 282 / code1 34 | 「v6open」是老口径，**只作 s16 量级基线** |
| rt | `pdmulti_60p_rt.txt` | e390=1504, call=1300, commit=75, s16=2598, pick_nn=2598, pick_null=2640, accept=29770；D0 10552→42081；72 次 call 全 commit 后进限位带→1224 次 0 commit；行 739 re-arm→行 740 +1 commit | **门配置告警（S16W §0.3-13）**：`nb7c/g3p=92%`、g3p/w27p=2.9% 与旧 stock 60p 相反 → 只能当量纲存在性证据，不当 stock 代表窗 |
| rt2 | `pdmulti_60p_rt2.txt` | call=914, commit=52, s16=914, pick_nn=914；D0 42081→9822；52 次全 commit 后 862 次 0 commit（无 re-arm） | 同告警 |
| w28=64 | `pdmulti_60p_w28.txt` | w28=64；main 662；选中 552×406（s16≈570）/27×256（−602）；s70 换人 | 不是 /10 的单变量对照 |
| s16scale2 | `pdmulti_60p_s16scale2.txt` | `0x37AB44` ×10→#1（/10）；REC 行 192–693（502 拍）；main 30/502=6.0%；state 8:299；s78={5:446,0:23,6:21,1:7,3:5}；S30∈{72,111,121,126,140,164} | 有效样本；`s16scale`（首轮 main=0）是 **B4=1 挡资格门**的失败轮，别当 /10 效应 |
| s16scale 首轮 | `pdmulti_60p_s16scale.txt` | main=0；B4=1 1576/2200 → s98=2 | **作废**（资格门被 B4 挡） |
| goodprev / goodfill (00:29 / 00:31) | `pdmulti_60p_goodprev_rec.txt` / `goodfill_rec.txt` | 00:29 B4 曾 1（3.50–3.70s）；00:31 14.45s 录起，14.55s A4=1 锁 s98=2 | 两轮都进过 s98=2；生死在 A4 |
| #1 / #2 | 旧 OBS 窗 | #1 accept=13/Y1 (420×13)、skip_score=181/Y1、call=420/commit=0；#2 skip_score=194/Y1、accept=0 | #1 吃 preview 最后 fill 残留；#2 全 0x00FF |

---

## 1. 端到端总图（ASCII）

```
╔══════════════════════════════════════════════════════════════════════════════════════════╗
║  A. 供数（帧源 → PD 原始 → 元素 → 门）                                                   ║
╚══════════════════════════════════════════════════════════════════════════════════════════╝
  eSM = cam+0x17E4
    预览  eSM46 ── T0[46]=10 ──► SDM10  h1v3  8-wide  41×19   (Hwin 6084, Hact 6064, Vact 1136)
    录制  eSM42 ── T0[42]=18 ──► SDM18  h2v2  (不产 PD; PBLM 不跑)
    30p   eSM34 ── T0[34]= 1 ──► SDM1   h1v1  (原生, 对照)
     │  （只有 eSM46/SDM10 的帧产 PD；录制段 h1v3 仅 7.6–10% 帧；预览 ~34.8%）
     ▼
  元素 12×u16 = v0,v2,v4,v6,v8,vA,vC,vE,v10,v12,v14,v16      [elem 0x714A70]
     │  v8 = round(v4/64) ; w16 = v0*100//v2 ; t = v2 + trunc(9(v0−v2)/10)
     ▼
  PBLM 门体 0x714820 / 门区 0x714A70–0x714C4C  （per-face 配置 x4）
     range 7<v8<25
       → w27  v12 ≥ x4[8]                       [w27p 0x714AE4]
       → G3   w16 > x4[0x10]/[0x18] (=150)      [g3p 0x714B0C]
       → vA<vE                                   [vap 0x714B34]
       → vC<v10                                  [vcp 0x714B4C]
       → delta v8∈[14,18] → dfail → v6          [dfail 0x714B64]
       → t 内层 v10>t ∨ vE>t → pathB (plane2=1, plane0=0x7FFF) [patb 0x714C28]
       → v6 终门 v6==0                           [v6e 0x714B6C; pass 0x714B7C nb7c; fail 0x714BB8 nbb8]
     ▼ nb7c（plane0=v4 valid）
  plane0 = v4 ; plane1 = w16 ; plane2 = 1(仅 pathB)
     │  （DTO: block0 +0x014/+0x1ACC/+0x3584；block1 +0x504C/+0x6B04/+0x85BC）
     ▼
  0x37AF10 ──► 0x379AE0 stage A ──► 0x37A7AC stage B
     │   stage A: A(0x379F78) B(0x379F6C) C(0x379DA4) S1(0x379D34) S2(0x379D40)
     │   stage B: invalid⇒s16=0x7FFF,u32=3；valid⇒s16、u32=0/1/2
     ├─► block+0x10  s16 i16[779]     ← fill 的最原始输入
     ├─► block+0x628 u32[779]         ← 候选中心预筛（>1 拒）
     └─► block+0x1254 u8[779]         ← 4-bit phase-valid 位表（5×3 popcount 预筛）

╔══════════════════════════════════════════════════════════════════════════════════════════╗
║  B. 快照 → commit → fill → record 表                                                     ║
╚══════════════════════════════════════════════════════════════════════════════════════════╝
  0x37DC50 snapshot (PD_CTX → P) → Punit[8] → 0x376FCC–D4 promote → Punit[0] → P_cur
     │  （0x37DCB0 ← ctx+0x38 ← cam+0xB94：S+D0 镜位反馈，与 anchor 同源）
     ▼
  commit 0x37DCD0   ← 0x377C18（事件泵主路）/ 0x38A65C（callback B）/ 0x10039D0（死）
     │  dedup *0x1_0FA3B424 = P+0xAC  (0x37DCE4/E8；0x37DD78)
     │  slot 查找 0x37DE40：key P+0x6C；head 0x1_15C8898C；16 槽 ×0x96B8
     │  R+0x6168..6B ← P+0x191C+5..8 (block1 ROI)      0x37DD80–A0
     │  R+0x61CC ← u32[ctx+0x38] (anchor)              0x37DDB4
     │  memcpy R+0x61D0 ← P (0x3498) ; [R+4]=P+0x6C ; byte0=1
     ▼
  fill 0x37C400  (由 0x37DDC0 调)
     ├ reset 0x37C41C–0x37C470：两表 779×16B，+4/+8=0xFF800000，+0xC/+0xE=0x00FF
     ├ T[19] 0x37C4BC–0x37C510（T=P_cur−0x64，锚点 P+0x7C/80/84）
     ├ K/w0/scale 0x37C520–0x37C5A8：K=340787, w0=78, s8=scale=27531842
     ├ 主循环 0x37C77C–0x37CA78：ROI 行 [R+6169,+6169+R+616B) × 列 [R+6168,+6168+R+616A)
     │   s16 = ldrsh[P+0xC0 + 2*(0xC36*face + row*41 + col)]   0x37CA04
     │   s16==0x7FFF → skip（record 留 0x00FF）
     │   base  = T[row] + round(K*s16/65536)                   0x37C97C–0x37C9B4
     │   score = clamp(31 + (base−anchor)/w0, 0, 60)           0x37C9B8–0x37C9E8
     │   写 record+4=base, +8=ret, +0xC=score(u16), +0xE=score(hi)
     ├ 表1 R+0x08 (face0) / 表2 R+0x30B8 (face1)；每记录 16B（col,row,idx,base,ret,score,score）
     └ R+0x6168 ROI 只有 block1 一份，两 face 共用 ; idx=row*41+col (整幅 41 行跨距)

  ╔═══════════════════════ 录制切换（★为什么 #1 有 main、#2 无）══════════════════════════╗
  ║ 预览 eSM46→SDM10 产 PD → PBLM → stage B → fill 写表       [preview: 有 fill]        ║
  ║ 录制 eSM42→SDM18 → 无 product → PBLM 不跑 → 无新 s16      [REC: fill 无新料]      ║
  ║ → 表里保留「上一次 preview 的 fill 残留」；#1 accept=13/Y1 正是它                    ║
  ║ → 之后 preview 的一次新 commit/fill 把整表 reset 成全 invalid（0x00FF）               ║
  ║ → #2：skip_score=194/Y1 全跳、accept=0、pick_nn=0（#1→#2 的差 = record 表 fill 态）   ║
  ║  ⇒「#1 call=420/commit=0」是另一码事（G1 限位锁/早退，见 §P14、CC）                   ║
  ╚═════════════════════════════════════════════════════════════════════════════════════════╝

╔══════════════════════════════════════════════════════════════════════════════════════════╗
║  C. Y1 评估：0x389390 → gate → 4 out records → scan/accept/list/pick → S+78             ║
╚══════════════════════════════════════════════════════════════════════════════════════════╝
  0x389390 (e390=60/s) ← 0x33C444(w0=1) / 0x3797DC(w0=5) / 0x38DD88(w0=0)  → S+B8
     ├ memcpy T[98] (9×8 B) → S+84..94 20B row（→ S+88、S+8C）
     ├ S+1C ← 0x382FF0(P) → 0x384020(S)（W+0x5C04 bits8..11）
     ├ 0x37DCB0 → S+D0（镜位） ；0x389428–45C → S+A4
     ├ s98 FSM 0x389010：0/1/2→0x388F60 qualify；0→s98=3；非0→2；3→…
     │     qualify 0x388F60: P_obj==0→1; B4==0→0; A4∉{0,2..9}→B4;
     │                       cam+D64==0 ∧ 0x83C110(cam+0x1778)≠0 →0;
     │                       否则 BF!=P_obj+0x74 ? 1 : 0
     ▼  w20=T[98].b5≠0 → pathA
  0x388310 eval 入口（唯一 caller 0x389AD4）
     ├ gate 0x388100（x0=D,x1=P_obj,x2=S）：F 门 0x374450 → S+9C=1/2；之后归盖/几何→3/4
     │   返回 S+6D（0=过）；S+78=5 早退
     ▼
  0x381D90（唯一 caller 0x3883FC）：2 pass × 2 zone = 4 条 out record（每条 0x1C）
     │  pass0: arg10=desc[+0xC]=0, arg11=desc[+0xC]=0 → block0/表1
     │  pass1: arg10=desc[+0x10]=1, arg11=desc[+0xC]=0 → block1/表2  (+ OR block0 bit表)
     │  mode = 每 (pass,zone) 现算 [sp+0x114]:
     │      S+88.low!=0 → D[zone]+0x36e ? (≠0→mode0=last ; ==0→mode2)
     │      S+88.low==0 → 0x93A9C0()==3→0 ; ==4→1 ; else A4≥10 flag: 1→3 else 2
     │  D 重建 0x385CE0（zone 最多 2；0x386880 增补→D+0x36f=1；D+0x36e 恒 0）
     ▼
  对每条 out record 调 0x380FB0（评分器） → 0x380560（scan + accept + pick）
     ├ scan 5×3：idx=41*(b1+row)+(b0+col)，步长由 b2/b3；共 194 格/Y1 = 4 calls
     ├ 两滤：0x3806EC rec+0xC > 0x3C → skip_score（0x3806F4）
     │      0x380708 block+0x628 u32 > 1 → skip_u32（0x380710）
     ├ accept → 61 桶（0x380714）: bucket = score (60→59)   [bit2==0 live]
     │        bit2==1 → bucket = 15+(score>>1)；w10=LUT[u32]∈{4,2,1,0} 只加桶和
     ├ 0x37FAB0 桶→list（0x380560 栈 sp+0x128，≤61×0x20；+0x7a0 count,+0x7a1 flag）
     │        w22 = 16 (bit2=0→32；A4≥10 才走 total_w/8)
     │        上升肩合并；run 和≥w22 且 0x37EDD0(p8) 留 → 收尾；否则重开
     │        count==0 → 0x37FE94 全桶 fallback，flag=0；否则 flag=1
     ├ 0x37F4E0 初选（mode）：
     │        count≤1 → entry0 ; mode1→首条 ; mode0→末条(桶最大)
     │        mode3→桶和最大 ; 默认(2) → bit6/flag? 0x37F420 : 0x37F530(桶和最大)
     ├ 0x37F420 : argmin |桶号−30|（并列取后）
     ├ 0x380170 : 桶内选唯一 record（tier 0..1→距离²→tie→base大；mode1 反）
     │        flag=0→ref=zone 左下(col0,row0)；flag=1→中心窗中心；w23=u8[S−8]
     ├ 选出 record → s16=ldrsh[block(arg10)+0x10+2idx]
     │        |s16| < 50*(block(arg10)+0+1) → code0
     │        else → 0x37F420；==x20 → code2(dup) NULL；否则 x20←它，再评 1 轮→code2
     ▼
  0x380FB0 评分/出码（每条 out）:
     found=0 → u32 LUT 5×3 面积门：sum≥30→code0 ; ≥8→code1 ; <8→code4
     NULL → code5 ; NULL 且两维>8 → 9×5 再试 ≥8→code3 ; 初值 code6
     ▼
  4 条 out → 0x381D90 尾部 0x382230–0x3825B8 合并/选择（段A 选趟；段B 选 zone）
     ├ 段A：c0>1→(c0≥c1) 低 code 胜平局 pass1；c0≤1<c1→pass0；都≤1→启发式
     ├ 段B：c0>1→低 code 胜平局 zone1；c0≤1<c1→zone0；都≤1→tie-break
     └ 唯一终写 0x3825D0 str w3,[out+0x80]；0x3825C0→out+0x86=zone；0x3825C4→out+0x85=pass
     ▼
  0x388310：0x388470 → S+78 = out+0x80 ; 0x38852C → S+7C=zone ; 0x388538 → S+70/S+74
     │   S+70=word ; S+74=out+0xC (=0x37DF60 的返回，未 clamp)
     │   S+78=0/1 → main ; 2..6 → other ; ≤1 才进 state0 停泊 / 3→5
     ▼
  S+78 → 0x3843B0（state 0..8）→ S+B0 ; 0x387F04 调用 ; 0x387F18 写 B0
     │   S+78≤1 → state0 停泊；S+78≥2 → 扫掠 1/3→2/4→6→8；state5/mean
     │   mean 路 out+4=clamp(mean,A8,AC) → S+B0；state8 只在 B8∈{1,4} 能退 0

╔══════════════════════════════════════════════════════════════════════════════════════════╗
║  D. 驱动：0x3830A0 → F2 到位 → S4C → s98=5 → 停 CALL → cmd9 → lens                ║
╚══════════════════════════════════════════════════════════════════════════════════════════╝
  0x389BDC bl 0x3830A0 (唯一 BL; 返回点 0x389BE0 = call 站) —— 前置: S+0≠0 ∧ w21=T[98].b6≠0
     ├ S+0≠0 → 0x3837FC 备用式：S+30=s16 ; S+34=sdiv(P_A8·s16,P_68)=0.9·s16
     ├ S+0==0 → 主式：S+2C=D0; S+30=sdiv(10(B0−D0),S+BC); S+34=sdiv(10(B0−D0),P+6A)
     ├ x28=round(W34·(B0−S+2C)/100) ; S+38=D0+x28
     ├ g: |S+34|→{1000,500,300,100} 插值 → B8=1 时 ×24/S+C8 → g=0.4g0 (下限7) → S+40
     ├ S+3C=round(S+40·x28/100) ; S+50=|S+3C|·S+C8 ; S+48=sign
     ├ F2 三门（全部满足）： |S+30|≤W24(20) ∧ |B0−D0|≤2·BC·W24/10(=208) ∧ |S+34|≥|S+3C|
     │    门③常第一次不过 → 0x38338C: S+3C:=S+34（棘轮）→ 第 2 拍起才命中
     ├ 命中 → 0x383418: S+49=1; S+4C++  → 保留条件：cam+D54==0 ∧ S+78≤1 ∧
     │        P+0x88==P+0x8A==P+0x8C ∧ B8∉{4,5,6}；否则 0x383788 清
     ├ 保留/常规清零点：0x383764（|S+30|>20 或 |e2|>208 每拍清）；0x388070；0x38A1B8（re-arm）
     ├ S+4C≥S+8C(=5) → s98 FSM 0x38930C: S+6C≠0 ∧ S+10==0 ∧ 0x3841F0()==0 ∧
     │        S+78≤1 ∧ A4∈{0,2..9} ∧ S+8C≥0 → w20=5 → S+98=5
     └ S+98=5 → T[5]=(0,1,0) → w21=T.b6=0 → 0x389BB4 cbz → 不再 CALL 0x3830A0
        （w20=1 ⇒ pathA 照跑：0x388310 + 0x387D80 每拍）
     │
     ├ 提交分派 0x383B1C by S+1C：0→cmd9 (0x383B30 ctx+57C=w23; 0x383B38 ctx+0=sign; 0x383B40 ctx+560=9)
     │        1→cmd10 (0x383E00; 写 S+3C→AFobj+0xe; ctx+560=0xA; 不写 ctx+57C)
     │        3→cmd11 (0x383E70; ctx+57C=w23; ctx+560=0xB)
     │        其它→cmd7 (0x383BF0)
     ├ w23 clamp：0x383464 S+49!=0→跳过；否则 sign→0x383CDC(w23>AC 钳 AC, S+28=3) /
     │        0x383D2C(w23<A8 钳 A8, S+28=2)
     ├ G1 限位锁：0x383CDC/0x383D2C 取 w19=S+DB^1；S+DB 由 0x382CF0 写
     │        (S+28∈{2,3} ∧ S+D9/DA 端点旗 ∧ |D0−AC|≤9 或 |D0−A8|≤9 → S+DB=1)
     │        w19=0 → 0x3834C8 cbz → 早退 0x38379C（不写 ctx+560）→ 1225 次 call 0 commit
     │        re-arm 0x38A180 清 S+28 → 解锁（rt 行 739→740）
     ├ 其它早退：fast-path 0x383964（S+30==0 ∧ B0==D0）；G3 0x383A38（S+58≠0 或 S+54/3C 变号）
     ▼
  ctx+57C → ctx+560=9 → 0x364350 → cam+A18=ctx+57C, A20, A24, A2E, 16AE
     → 0x79E9D0 写 lens (+0x1CC=A18, +0x14=A20, +8=A24, +0x16=A2E, +0x1C8=16AE)
     → 0x783570 → 0x77A430 9B 帧 → 0x77A4B0 → 0x77CC20 队列 → CSIO 0xAEB760 → 镜头
     └ 反馈：cam+0xB94 → 0x376F60 → ctx+0x38 → 0x37DCB0 → S+D0 ；同时 ctx+0x38→R+0x61CC anchor
        S+74 → 0x383CDC 限位 → ctx+57C → cmd9 → lens
```

### 1.1 三十秒背诵版（一条线）

`eSM46→T0[46]=10→SDM10(h1v3 41×19)→PBLM 六门→nb7c plane0→stage A/B 写 block s16/u32/bit→snapshot→commit(0x37DCD0) 按 key 找 16 槽→fill(0x37C400) 用 s16 造 base/score→record 表(表1/表2)→[录时 eSM42→SDM18 不产 PD、新 fill 少，吃 preview 残留；新 fill 会清表]→Y1 0x389390(s98/qualify/A4/B4/BF)→gate 0x388100→0x381D90 两趟×两 zone 4 条 out record→每条 0x380FB0→0x380560 scan→两滤→accept 61 桶→0x37FAB0 折 list→0x37F4E0 按 mode 初选→0x37F420 桶 30 / 0x37F530 桶和最大→0x380170 桶内选 record→s16 门→code0/1/2/3/4/5/6→4 条 out 合并→S+78→state 0..8 出 S+B0→0x3830A0(S+30=s16/0.9s16,S+3C,S+40)→F2 三门(|S+30|≤20,|B0−D0|≤208,|S+34|≥|S+3C|)→S+49=1,S+4C++→S4C≥5→s98=5→w21=0 停 CALL→(S+74→)0x383CDC 钳 [9822,42081]→ctx+57C→ctx+560=9→0x364350→cam+A18..→lens→D0 反馈`。

**当前断点（一句话）**：60p 的 `s16` 常态大（440/570/706）→ base 过 AC → 限位/到端点；改 `0x37AB44` /10 反而把 fill score 从 60 饱和区打散→候选全换+大量 pick NULL→code5→state8（main 6%）。**「为什么 s16 大」与「为什么 selected 是它」两条目前都还没 live 定位**（§5）。

---

## 2. 逐环节总表（P0–P15）

> 列义：**入口 / 关键分支** 给 `file (PA)`；PA=`file+0x4_1CA36000`。**读 → 写** 只列环节主项；细字段见 §3。**状态** 后写「机制 / live」两段。
> 所有「阈值来源」：`[imm]`=代码立即数；`[EEP]`=`W+0x5Cxx` 影子（静态 EEP 副本）；`[P]`=P 字段/desc；`[live]`=live 读数。未标来源的视为 `[imm]`。

| # | 环节 | 入口 → 关键分支（file → PA） | 读 → 写 | 阈值 / 判据（来源） | 计数站 | 状态 |
|---|---|---|---|---|---|---|
| **P0** | **帧源 / eSM→T0→SDM** | eSM 写者 `0x939A10` / `0x939B20`(PA `0x4_1D36FA10` / `0x4_1D36FB20`)；eSM=`cam+0x17E4`；`T0[46]=10`、`T0[42]=18`、`T0[34]=1` | 读 `cam+0x17E4`、T0 行、SDM 描述符 → 产 SDM/请求/DTO | **SDM10**：h1v3，8-wide，41×19，Hwin 6084 / Hact 6064 / Vact 1136，area 6064/334，+8A=1/+8C=0/+8E=1，tPdaf `(13,235,2,4)`；**SDM18**：h2v2，+8C=1/+8E=0，tPdaf `(13,81,2,6)`；只有 eSM46/SDM10 产 PD | 无专用站；旧 prov：PB 入口 SDM10 `897/10743=8.3%`；录制 h1v3 `7.6–10%`、预览 `34.8%`；sd10 883/2521 | ◆ 静态+旧 live；◇ 份额；○ 本轮无 live |
| **P1** | **PBLM 元素 / 6 门 → plane0/1/2** | 门体 `0x714820`(PA `0x4_1D14A820`)、门区 `0x714A70–0x714C4C`(PA `0x4_1D14AA70–0x4_1D14AC4C`)；<br>range `0x714A78–98`；w27 `0x714AD8–E0`；G3 `0x714B0C`；vA<vE `0x714B34`；vC<v10 `0x714B4C`；delta `0x714B64`；t 内层 `0x714BE0`；v6 `0x714B6C–78`；pass `0x714B7C`；fail `0x714BB8`；pathB `0x714C28` | 读元素 12×u16、x4 配置 → 写 DTO `plane0/1/2`、`+0x8A..+8E`、flag/recval | 详见 §2.1；G3 `w16>150` [EEP 5C50/56]；v6 `v6==0` [EEP 5C4F/55=1]；w27 `v12≥x4[8]` [P]；range `7<v8<25` [imm] | elem `0x714A70`；w27p `0x714AE4`；g3p `0x714B0C`；vap `0x714B34`；vcp `0x714B4C`；dfail `0x714B64`；v6e `0x714B6C`；nb7c `0x714B7C`；nbb8 `0x714BB8`；patb `0x714C28` | ◆ 门序/计数；◇ v6 语义；○ bypass |
| **P2** | **stage A → stage B（s16 / u32 / bit）** | `0x379AE0`(PA `0x4_1CDAFAE0`) stage A；`0x37A7AC`(PA `0x4_1CDB07AC`) stage B；<br>A `0x379F78`；B `0x379F6C`；C `0x379DA4`；S1 `0x379D34`；S2 `0x379D40`；w0/w3 `0x37A700–770`；支(i) 门 `0x37A6D8`；`w3:=1` `0x37AA3C`；簇支 `0x37AC3C–84`；×10 `0x37AB44`；<br>invalid `0x37A7D4–A804`；valid `0x37AAE4–0x37AB90`；u32 门 `0x37AB6C–90` | 读 DTO 平面（block0 `+0x014/+0x1ACC/+0x3584`；block1 `+0x504C/+0x6B04/+0x85BC`）、`DTO+0xADF8/0xAE4C/0xAE54`、recval → 写 `block+0x10` s16 / `block+0x628` u32 / `block+0x1254` bit | `invalid ⇔ (w14==0∧R>2)∨(w11==0)∨(w11==1∧R≠0)∨(w3==0)`；u32：w6>199→0、159<w6≤199→1、≤159→2、invalid→3；`w28=32` [EEP 5C66]；`A·d0≈180`；S1=0x100000−16384(b−a)/m；S2=m·1,557,136；C=0x120000 | U32S `0x37AB6C`；INV `0x37A7D4`；GATE `0x382148` | ◆ 公式/写点；○ live w0/w3/hdr/A/d0 |
| **P3** | **snapshot → promote → P** | `0x37DC50`(PA `0x4_1CDB3C50`) snapshot；`0x37DCB0`(PA `0x4_1CDB3CB0`) 读镜位→`S+D0`；`0x37D5C0`(PA `0x4_1CDB35C0`) / `0x37DA40`(PA `0x4_1CDB3A40`) build/push；`0x376FCC–D4`(PA `0x4_1CDACFCC–D4`) promote；`0x37DE40`(PA `0x4_1CDB3E40`) 槽查找 | 读 PD_CTX 槽（`+0xAEAC…`）→ 写 P/`Punit[8]`→`Punit[0]`→`P_cur`；`0x37DE40`→`S+0xC0` | `P+0xAC`=src8（dedup）；`P+0x6C`=key；`P+0xB0`=recval0；`P+0x191C`=block1；`Punit[0]=0x1_15C21A70` | `0x37E9F0`（下游 4×s16，非回写）；`0x37E340`（整表 copy，非回写） | ◆ 布局；○ live promote/slot |
| **P4** | **commit 0x37DCD0** | `0x37DCD0`(PA `0x4_1CDB3CD0`)；caller `0x377C18`(PA `0x4_1CDB3718`) 事件泵主路、`0x38A65C`(PA `0x4_1CDC065C`) callback B；dedup `0x37DCE4/E8`、`0x37DD78`；slot 找 `0x37DE40`；ROI `0x37DD80–A0`；`0x37DDC0 bl 0x37C400`；`0x37DDC4–F0` 清 rowOff；`0x37DDF8 byte0=1` | 读 `P_obj`（`P+0xAC`、`P+0x6C`、`P+0x191C+5..8`）、`ctx+0x38`、slash head → 写 `*0x1_0FA3B424`、`R+0x6168..6B`、`R+0x61CC`、`R+0x61D0..`、`R+4`、`byte0` | dedup 等 `P+0xAC`；key 等 `P+0x6C`；16 槽 ×0x96B8；找不到/无 key → 直接 ret、不写 dedup；同一 AC 不会 commit 两次 | `0x37C400` 调用（次数未见独立站）；`0x37DCD0` pass 计数 ~40–54/s（旧） | ◆ 全链；○ live #1/#2 的 commit 数 |
| **P5** | **fill 0x37C400 → record 表** | `0x37C400`(PA `0x4_1CDB2400`)；reset `0x37C41C–470`；T `0x37C4BC–510`；K/w0 `0x37C520–5A8`；主循环 `0x37C77C–CA78`；s16 `0x37CA04`；base `0x37C97C–B4`；score `0x37C9B8–E8` | 读 `P+0xC0` s16、`R+0x6168..6B` ROI、`R+0x616C+4r` T、`R+0x61CC` anchor、`P+0x191C` ROI、`P+0x93/94/95`、`P+0x88..8C`、`W+5C20/5CA8` → 写 record `+4/+8/+0xC/+0xE`、`R+0x616C` T、`R+0x61B8/BC/C4/C8`、G 表 | `base=T[row]+((K·s16+0x8000)>>16)`；`score=clamp(31+(base−anchor)/78,0,60)`；`s16==0x7FFF→skip`；score 复位 `0x00FF`；ROI 只 block1 一份；`idx=row*41+col` | 无独立 fill 计数站（旧测 ~40/s）；`13 valid` = ROI 内 s16≠0x7FFF 格数 | ◆ 全式；○ 辅助支路 live（静态判死：P+94=0、W5CA8=0） |
| **P6** | **录制切换（eSM46→42）** | 同 P0；`0x388310`/`0x3843B0` 的「other」支路；`#1`↔`#2` 差分落点 **`0x3806F4`**(PA `0x4_1CDB66F4`) | 录制时 eSM42→SDM18→无 product→PBLM 不跑 → fill 无新 s16；record 表保留 preview 残留或变全 invalid | #1：accept=13/Y1、skip_score=181/Y1；#2：skip_score=194/Y1、accept=0（全 0x00FF）；**差 = record 表 fill 态 ⇒ 不是 gate/u32/几何** | `skip_score` `0x3806F4`；`skip_u32` `0x380710`；`accept` `0x380714`；Y1 `0x389AF0` | ◆ 差分落点；◇ 机制；○ live 表/槽态 |
| **P7** | **Y1 0x389390（s98 / qualify / A4·B4·BF / gate）** | `0x389390`(PA `0x4_1CDBF390`) ← `0x33C444`(1)/`0x3797DC`(5)/`0x38DD88`(0)；s98 FSM `0x389010`(PA `0x4_1CDBF010`)；qualify `0x388F60`(PA `0x4_1CDBEF60`)；eval `0x388310`(PA `0x4_1CDBE310`)；gate `0x388100`(PA `0x4_1CDBE100`) + F 门 `0x374450` | 读 T[98]、`S+88/8C/4C/10/6C/6D/20/A4/8C/78/98`、`cam+D64/AA0/6F0`、`W+5CA6/5C04`、`P+0x88..8C`、`P_obj+0xB0` → 写 `S+1C/20/84..94/B8/D0/A4/6D/9C/98/A0`、`S+6E` | qualify 布尔式（§2.3）；A4 白名单 `{0,2..9}`；BF==P+0x74；F 门门限 `EEP 5C26=800`(F8.0)/`5C7E=1800`(F18.0)；子码 `S+9C=1..4` | e390 `0x389390`；call `0x389BE0`；commit `0x383B40`；Y1 `0x389AF0`；GATE `0x382148` | ◆ 结构/判据；○ live A4/B4/BF/S1C |
| **P8** | **0x381D90：2 pass × 2 zone → 4 条 out record；mode/D** | `0x381D90`(PA `0x4_1CDB7D90`)（唯一 caller `0x3883FC`）；`0x381F28`(PA `0x4_1CDB7F28`) 读 `S+88`；`0x381F44`(PA `0x4_1CDB7F44`) mode0；`0x382378`(PA `0x4_1CDB8378`) mode2；`0x382220/0x38247C/0x382610/0x382770`(PA `0x4_1CDB8220/847C/8610/8770`)；D 重建 `0x385CE0`(PA `0x4_1CDBBCE0`)；`0x386880`(PA `0x4_1CDBC880`) 增补 | 读 `S+88`、`D+0x36e/36f`、`D+0x56/58`、`D+0x44..4C`、`A4`、desc[+0xC]/[+0x10] → 写 4×out record、`out+0x7E/7F`、`out+0x80/84/85/86` | pass0=(desc[+C],desc[+C])、pass1=(desc[+10],desc[+C])；A4=0 ⇒ pass0 用 block0/表1、pass1 用 block1/表2；mode 逐 (pass,zone)；zone 数≤2；D+36e 恒 0 | GATE `0x382148`；`out+0x7E/7F`（读不到，○） | ◆ 规则/布局；○ live mode/D flags |
| **P9** | **0x380560：scan → 2 滤 → accept 61 桶** | `0x380560`(PA `0x4_1CDB6560`)；scan 循环 `0x380690–0x3807D0`；两滤 `0x3806EC`/`0x380708`；accept `0x380714`；桶号 `0x380768`/`0x380B64`；popcount `0x380C70–CDC`；阈值 `0x380C34–44`/`0x380CE0`；abs(s16) 门 `0x380D0C–D34`；重选 `0x380D44`；dup `0x380E50`；code0 `0x380E64`；alt 路 `0x3811A4–0x381A34`，第二扫 `0x3818E8` | 读 `R+8+16*idx`（record score/word）、`block+0x628` u32、`block+0x1254` bit、`block+0x10` s16、`W+5C80/82/86/88/8A/8C`、`W02[1].bit2` → 写 61 桶、list（`sp+0x128`）、`x24`（候选 record） | 滤1 `score>0x3C`→skip；滤2 `u32>1`→skip；桶=score(60→59)（bit2=0）；popcount `>0.25·hw·hh`（5×3→4）；`abs(s16)<50·(block+0+1)`→code0；`area=15` | SCAN `0x3806EC`（scan_n/skip_score/skip_u32/accept）；U32S；PICK `0x380978`；CODE5 `0x381904`；N1A8 `0x3811A8`；N10D8 `0x3810D8` | ◆ scan/滤/桶；○ live 桶号分布 |
| **P10** | **0x37FAB0 list → 0x37F4E0 pick → 0x37F420 → 0x380170 → s16 门** | `0x37FAB0`(PA `0x4_1CDB5AB0`)；`0x37F4E0`(PA `0x4_1CDB54E0`)；`0x37F420`(PA `0x4_1CDB5420`)；`0x380170`(PA `0x4_1CDB6170`)；`0x37FE04`/`0x37FE98` flag；`0x37F5E0`；`0x37F530`；`0x37EDD0`(PA `0x4_1CDB4DD0`)；`0x37F7BC` 新候选 | 读 61 桶数组（`sp+0x8D0`）→ list（`sp+0x128`，≤61×0x20）；读 list 桶号/桶和、mode、`[list+0x7a1]`、`W02[1].bit6/bit7`、`S+88`、`D+0x36e` → 选 1 条 record → s16 | 详见 §2.4/§2.5；`w22=16`（bit2=0→32）；threshold bucket 30（0x1e）；`0x37EDD0` 保留门；`flag=0⇔fallback` | `0x3808A4` 后 `[sp+0x7a0/7a1]` 未采；`0x380978` pick_nn/pick_null；`code5` `0x381904`；`0x380E5C` dup | ◆ 规则（Unicorn）；○ live flag/mode/桶号 |
| **P11** | **0x380FB0 评分/出码 → 4 out → 0x381D90 选 → S+78** | `0x380FB0`(PA `0x4_1CDB6FB0`)；主搜 `0x381068`；面积门 `0x3810D4`→`0x381114/0x381124/0x381990/0x38172C`；alt 路 `0x3811A4`；`0x381140` 成功尾；`0x381160 bl 0x37DF60`；合并 `0x382230–0x3825D8`；终写 `0x3825D0`；`0x388470`(PA `0x4_1CDBE470`)→S+78；`0x388538`(PA `0x4_1CDBE538`)→S+70/74 | 读 out 4×`+4/+8/+0xC/+0x10`、`+0x74/7C/7E/7F` → 写 out 4 条、`out+0x80/84/85/86`；`0x388310` 写 `S+78/7C/70/74` | code 规则（§2.5）；段 A/段 B 选择（§2.6）；`out+0x86`=zone、`+0x85`=pass；`S+78` 写点 `0x388470`；S+74 不 clamp | `out+0x80` hist（未采）；S+78 hist（`s78_h_*`） | ◆ 规则；○ live 4 条 out 的 code |
| **P12** | **state 0..8（0x3843B0）→ S+B0** | `0x3843B0`(PA `0x4_1CDBA3B0`)（唯一 caller `0x387F04`(PA `0x4_1CDBDF04`)）；到位 `0x384110`(PA `0x4_1CDBA110`)；state0 `0x3844EC`；state8 `0x38483C–80`；mean `0x384A14–88` | 读 `S+78`、`S+74`、`S+D0`、`S+A8/AC`、`S+D9/DA`、`S+B8`、`D+0x1c`、`R+0x61B8` → 写 `ST+0/+4/+8/+1c/+1e/+20/+24/+28/+30/+34`、`out+4`、`S+28` | `S+78≤1`→state0 停泊；`state5/mean` 需 state∈1..6；state8 仅 `B8∈{1,4}` 用 `T8=((K·200)+0x8000)>>16`；`T6=((2·W24·K)+0x8000)>>16` | `st_h_*`（Y1 站 O 未采）；`state+0x20/24/28` | ◆ 表/迁移；○ live state 直方图 |
| **P13** | **0x3830A0：S30/S34/S3C/S40 → F2 → S4C → s98=5 → 停 CALL** | `0x3830A0`(PA `0x4_1CDB90A0`)（唯一 BL caller `0x389BDC`，返回 `0x389BE0`）；`0x383324`(PA `0x4_1CDB9324`)；`0x383358`(PA `0x4_1CDB9358`)；`0x383384`(PA `0x4_1CDB9384`)；`0x38338C`(PA `0x4_1CDB938C`)；`0x383418`(PA `0x4_1CDB9418`)；`0x383B1C`(PA `0x4_1CDB9B1C`) | 读 `S+0/1C/20/24/28/2C/30/34/38/3C/40/48/49/4C/50/54/58/78/A8/AC/B0/BC/B8/C0/C8/D0/DB`、`W+5C24/34/04`、`P+0x68/6A/88/8A/8C` → 写 `S+24/28/30/34/38/3C/40/48/49/4C/50/54/58/2C`、`ctx+560/57C/0/C/580` | F2 三门：`abs(S+30)≤20` ∧ `abs(B0−D0)≤208` ∧ `abs(S+34)≥abs(S+3C)`；`S+40`: `g0(abs(S34) 查表) × 24/S+C8` → `0.4g0` (限 7)；`S+3C=round(S+40·x28/100)`；`S+4C≥S+8C=5`→s98=5 | `call` `0x389BE0`；`commit` `0x383B40`；`S+4C` 直读；`s4c_h_*`；`0x38930C` | ◆ 公式/门；◇ 桶30 预测；○ live F2 现场 |
| **P14** | **S74 → 0x383CDC 限位 → ctx+57C → cmd9 → lens** | `0x383464`；`0x383CDC`(PA `0x4_1CDB9CDC`)；`0x383D2C`(PA `0x4_1CDB9D2C`)；`0x3834C8`(PA `0x4_1CDB94C8`)；`0x383B30`；`0x383B38`；`0x383B40`(PA `0x4_1CDB9B40`)；`0x383E00`(PA `0x4_1CDB9E00`)；`0x383E70`(PA `0x4_1CDB9E70`)；`0x383BF0`(PA `0x4_1CDB9BF0`)；`0x382CF0`(PA `0x4_1CDB8CF0`)；`0x364350`(PA `0x4_1CD9A350`)；`0x79E9D0`(PA `0x4_1D1D49D0`)；`0x77CC20`(PA `0x4_1D1B2C20`) | 读 `S+1C/48/49/50/A8/AC/B0/DB/D9/DA/28/54/58`、`P+0x88..8C`、`ctx+38`、`W+5C04` → 写 `ctx+57C/0/C/560`、`cam+A18/A20/A24/A2E/16AE`、lens、`S+28/DB` | 限位带 `±9`（`abs(D0−AC)≤9`→D9，`abs(D0−A8)≤9`→DA）；`S+1C`: 0→cmd9、1→cmd10、3→cmd11、其它→cmd7；`w19=S+DB^1`→G1 早退；`re-arm` 解锁 | `commit` `0x383B40`；`ctx+560` hist；`S+DB`/`S+28` 直读 | ◆ 出口表/静态；◇ rt 的 75/1300 归因 G1；○ live DB/28/58 |
| **P15** | **re-arm / BF / EC 代际** | `0x38A200`(PA `0x4_1CDC0200`) ← `0x3342F0`(PA `0x4_1CD6A2F0`)（case18，仅进 state18 时）/ `0x38EFF8`(PA `0x4_1CDC4FF8`)；`0x38A180`(PA `0x4_1CDC0180`)；`0x387C70`(PA `0x4_1CDBDC70`)；`0x38A2A8`/`0x38A2B0`；`0x38A274` | 读 `*CD74658`(1..6)、`S+B5`、`ctx+0x6F0` → 写 `S+EC`、`S+BF`、`S+B4`、`S+98/A0..A7/78`（B5==0 时）、`S+4C/49/58/28/54`（0x38A180） | `EC=(EC+1)&7`；**`BF=0x10+EC`**；`*CD74658==4` 跳过 0x38A200；`B5=1` 跳过 0x387C70 复位但不挡 BF++ | `0x38A200`/`0x387C70` 计数（未采）；`S+EC`/`BF` 直读 | ◆ 公式/调用者；◇ live 映射；○ 0x9D 服务源 |

> **状态列含义**：「机制」= 代码/数据规则已到 ◆；「live」= 本轮实测字段是否齐。**没有一个阶段的 live 是 100% 齐的**（见 §5）。

---

### 2.1 PBLM 6 门：x4 字段 → 门的映射（◆，V4/ELEM）

**入口数据**：`0x7149F0–0x714A30` 从 per-face x4 读配置；V27 live（60p）：
`x4[0]=7, x4[4]=25, x4[8]=w27(f0=0/f1=1), x4[0xC]=sp70=1, x4[0x10]=sp68=150, x4[0x14]=w26=100, x4[0x18]=sp74=150, x4[0x1C]=sp60=1056/985, x4[0x20]=sp64=1056/1075, x4[0x24]=sp78=1, x4[0x25]=w11=0, x4[0x26]=sp6c=0`。

| 门 | 判据（file） | 阈值来源 | 通过计数站（file → PA） | 失败去向 |
|---|---|---|---|---|
| range | `7 < v8 < 25`（`v8=round(v4/64)`） | x4[0]/x4[4] = 7/25 [imm/x4] | elem `0x714A70` → `0x4_1D14AA70` | nbb8 `0x714BB8` |
| w27 | `v12 ≥ w27`（`0x714AD8–E0`） | x4[8]（f0=0 / f1=1） [P] | w27p `0x714AE4` → `0x4_1D14AAE4` | nbb8 |
| **G3** | `w16 > 150`，`w16=v0*100//v2`（`0x714A78–98`） | `EEP 5C50/5C56=150`；窗口 `sp60≤v4≤sp64` 用 `sp74=150`，否则 `sp68=150` | g3p `0x714B0C` → `0x4_1D14AB0C` | nbb8 |
| vA<vE | `u16[5]<u16[7]`（`0x714B34`） | — | vap `0x714B34` → `0x4_1D14AB34` | nbb8 |
| vC<v10 | `u16[6]<u16[8]`（`0x714B4C`） | — | vcp `0x714B4C` → `0x4_1D14AB4C` | nbb8 |
| delta | `v8∈[14,18]` → 直接 v6 门（dfail）；否则进 t 内层 | — | dfail `0x714B64` → `0x4_1D14AB64` | v6 门 |
| t 内层 | `t=v2+trunc(9(v0−v2)/10)`；`v10>t ∨ vE>t` → pathB（`plane2=1`, `plane0=0x7FFF`） | — | patb `0x714C28` → `0x4_1D14AC28` | pathB 命中即 invalid 一路 |
| **v6 终门** | `v6==0`（`0x714B6C ldrh w7,[x1,#6]; cmp w9,w7; b.ls 0x714BB8`；`w9=sp70=x4[0xC]=1`） | `EEP 5C4F/5C55=1` | v6e `0x714B6C` → `0x4_1D14AB6C`；pass→nb7c `0x714B7C` → `0x4_1D14AB7C`；fail→nbb8 `0x714BB8` | nbb8 |

**V27 关键读数（v6gate 轮，v95nx）**：`nelem 1,083,456` → `w27p 495,684` → **G3fail 444,081 (89.6%)** · vA 810 · vC 839 · v6fail 47,278 (9.54%，残差) → `nbcond 16,133` → `npatB 139` → **`nb7c 2,537` (0.512% w27p)**；`nbb8 493,008`。**30p pb**：nb7c 251,479 (9.96% w27p)。**门序是单向失败、不回头**；`v14/v16` 不进任何门。

**v6**：PBLM WDATA 20B 记录 `u32@4[7:6]` 的 2-bit 质量类；V27 下 `v6==0` 唯一放行。`v6gate_skip`（`0x714B78` NOP）曾投；**NOP 在站但 nb7c/v6e 只有 5.09%** → 「生效与否」矛盾（○；S16W 另发现该轮 `nb7c/g3p=92%`，门配置告警）。

### 2.2 stage A / stage B：s16 的五个量与量纲（◆ 公式；live 未齐）

**stage A（`0x379AE0`；`A/B/C/S1/S2` 的写者都在这里）**

| 量 | 写点（file→PA） | 公式 / 来源 | 量级/备注 |
|---|---|---|---|
| **A** u16 | `0x379F78` → `0x4_1CDAFF78` | `0x78F6E0(0, col, row)`：lensDataProc 23×11 折半 u16 表（按 `abs(col−22),abs(row−10)`） | 未读；与 SDM 几何无关 |
| **B** u32 | `0x379F6C` → `0x4_1CDAFF6C` | `fcvtzs(65536/d0)`；`d0=0.7·X(col,row)+0.3·X(22,10)`（`0x790420` double） | 未读；`[sp+0x98]=floor(64/d0)`；支(i) 门限 500 ⇒ d0<0.128 |
| **C** | `0x379DA4` → `0x4_1CDAFDA4` | `floor(P_A8·65536/10)`；P_A8=180 ⇒ **0x120000**；`t1=2304·A` | ◆ |
| **S1** | `0x379D34` → `0x4_1CDAFD34` | **`S1 = 0x100000 − 16384·(hdr_b−hdr_a)/m`**；`r=f0c=4`；`hdr_a=DTO+0xAE4C(+0x10·face)`、`hdr_b=DTO+0xAE54(+0x10·face)`（=desc8+0x29C/0x2A4） | 0x100000=1024×1024 ⇒ 零点 P̄=1024；`hdr` app 内无写者（○） |
| **S2** | `0x379D40` → `0x4_1CDAFD40` | `m·0x17C290 = m·1,557,136`；`m=(recval&0xff)+1 ∈{1,3,5}` | ◆ |
| `w28` | `u16[W+0x5C66]` | EEP 阴影 **32**（w28 轮=64）；只进 w3 计数循环 | 见 §2.2b |

**s16 近似式**（S16W §0.1；精确整数式见 S16W §1 / S16M §1）：

```
u   = 1024·w0/w3                (w0=Σ_{j∈簇} plane0[j]；w3=簇大小 1..4)
S1  = 0x100000 − 16384·(hdr_b−hdr_a)/m
s16 ≈ 0.1031 · m · (1024·P̄ − S1) / (A·d0)          P̄=簇内 plane0 均值
```

- **支 (ii)（簇/多数支，`0x37AC3C–0x37AC84`）**：`w0=Σ plane0`（mask 非 0 的 phase 逐个 `add`），`w3=|簇|`；`u=1024·w0/w3`。
- **支 (i)（近参考支，`0x37A9E4–0x37AA3C`）**：`w0`=单相 plane0，`0x37AA3C mov w3,#1`；触发 `w9 = (w11≠0) ∧ ([sp+0x98] > W+0x5C9C=500)`（`0x37A6D8–0x37A6FC`），且存在 phase 的 plane0 在 `ref±0x28`（±40）内（`0x37ABC4–0x37AC08`）。支(i) 下 `u−S1 = 1024·ref−S1 = 0`（hdr 项抵消）→ `|s16|≤~24`。
- **w3 来源**（`0x37A700–0x37A770`）：4 组 ×4 个 u16 邻差，`cmp w5,w28; b.hi` 统计 `diff≤w28` 的个数，4 组取最大 → `w3∈{0..4}`；`w3=0`→invalid。
- **`0x37AB44` 的 ×10**（`mov w3,#0xa`）与 C 的 `/10` 成对：`C=floor(P_A8·65536/10)` 把 F×100 换 F×10；`t1=A·2304`；分子再 ×10 约掉 F 的 ×10 ⇒ **×10 对全部 mode 固定，无 SDM 几何/模式分支**。改 `#1` = 全局 /10 的诊断旋钮（非按模式还原）。
- **SDM 几何不进 s16**：唯一进 `S1` 的 SDM 字段是 `f0c=4`（SDM1/SDM10 同为 4）；无 mode/几何分支。

**stage B（`0x37A7AC–0x37AB80`）**

| 项 | 判据（file→PA） |
|---|---|
| invalid | `(w14==0 ∧ R>2) ∨ (w11==0) ∨ (w11==1 ∧ R≠0) ∨ (w3==0)`；`w11`=4 phase 中 plane0≠0x7FFF 的个数，`w14`=其中 plane1>199 的个数，`R=u8[sp+0x12a+arg10]`；invalid → `s16=0x7FFF`（`0x37A7D4–A804`）、`u32=3` |
| valid s16 | `0x37AAE4–0x37AB80` 写 s16（`block+0x10`）；值在同一 `block+0x10+2idx` |
| u32 | `w6`=所选 phase 的 **plane1**；`w6>199→0`、`159<w6≤199→1`、`≤159→2`（`0x37AB6C–90`；`cmp w6,#0xc7`） |
| 写点 | `s16→block+0x10+2idx`；`u32→block+0x628+4idx`；bit→`block+0x1254+idx`（4-bit phase-valid 位表；由 stage C 从 plane2 建） |

**stage B 三个读点/派生读点**：`0x37E9F0`（4×s16，caller `0x345EF0←0x377900`）与 `0x37E340`（整表 copy→`0x1_15C88990`，caller `0x389AEC`）是**下游/快照**，不回写 pick/score；`0x37CE10`（fill 混合支）死。

### 2.3 Y1 入口 / s98 FSM / qualify（P7 细节）

**0x389390 的固定骨架（◆，FAE F2）**：
`memcpy T[98]`（`0x1_1DB7EAE8`，9×8 B，`0x38937x`）→ `S+1C=0x382FF0(P)`（`0x3893FC`）→ `S+20=0x383070()`（`0x389404`）→ `0x384020(S)`（`0x38940C`，可覆盖 `S+1C`）→ 按 w0 写 `S+84/88/8C/90/94/B8` 20B 行（`0x38947C–0x38949C`）→ `S+D0←0x37DCB0`（`0x3894DC`）→ 经 T[98] 取 `w20=T.b5`、`w21=T.b6` → 仅 `w20≠0` 才 `0x389AD4 bl 0x388310`、`0x389AD8 bl 0x387D80`。
**清门**：`0x3895E0–0x3896B4`、`S+6D→s98=6`、`S+0==0` 等（FAE §5.2）；`S+6D==0 ∧ s98≠6 ∧ w20,w21≠0` 才能走到 `0x389BDC`。

**s98 FSM `0x389010`（◆ 主干；**3→5 以 S30 更正为准**）**

| 旧 s98 | 条件（file → PA） | 新 s98 |
|---:|---|---|
| 0/1/2 | `bl 0x388F60`；ret==0（B4==0 走 `0x389124`，B4≠0 走 `0x3891E0` 写 `S+D4`） | → **3**；非 0 → **2** |
| 3 | `S+6C==0` → `0x389098`（**保持 3**，S30 更正）；`S+10≠0` → 4；`0x3841F0()≠0`（state∈1..6）→ 0；`S+78>1` → 0（或保持 3）；`S+78≤1` → `0x38930C`：A4∈{0,2..9} ∧ `S+8C≥0` ∧ `S+4C≥S+8C(=5)` → **5**；否则 `S+20==3`→7，否则保持 3 | → 0/4/5/7 |
| 4 | `S+10==0 ∧ S+78≤1` → 3；`S+10≠0` → `0x387C00(S+B8)` …；否则置 `cam+7E8[1] bit0` → 0 / → 5 | → 0/3/5 |
| 5 | `S+10≠0` → 4；`S+78≤1` → `0x3891FC`（`S+8C<0`→1；`P+88/8A/8C` 不等→1；否则阈值比较→1 或 5）；`S+78>1` → 0 | → 0/1/4/5 |
| 6 | 默认支 `0x389098`：**w20 原样写回（不改）**（S30 更正）；F3 旧表写的「默认→5」作废；live 的「6 粘滞」来自 `0x389C64` 每拍写 6 | 保持 |
| 7 | `S+20≠3`→3；`S+20==3`：`0x796CF0()==0`→8，非0→`0x3891F4`（保持 7） | → 3/7/8 |
| 8 | 无条件 → 3 | → 3 |

> `S+4C≥S+8C(=5)` 是 3→5 的**最后一道**；`S+8C` 来自 B8 行（B8=1 行 `S+8C=5`）；`S+6C≠0` 是前提（=0 → 保持 3，S30）。
> `s98=5` 后：`T[5]=(0,1,0)` → `w20=1`、`w21=0` → pathA（`0x388310` + `0x387D80`）继续，但 `0x389BB4 cbz w21` → **不再 CALL 0x3830A0**。

**qualify `0x388F60`（◆ 纯谓词，无写）**：

```
if P_obj == 0:                                          return 1
if u8[S+0xB4] == 0:                                     return 0
if A4 not in {0,2..9}:                                  return B4
if u32[cam+0xD64]==0 and (0x83C110(cam+0x1778)&0xff)!=0: return 0
return (u8[S+0xBF] != u8[P_obj+0x74]) ? 1 : 0
```
`0x83C110(x) = x==0 ? 0 : ([x+0x28]==0 ? 0 : u8[[x+0x28]+0x17])`。

**A4 / A0 / B4 / BF / EC**：
- `S+A4` 唯一正常写点 `0x38945C`（`0x389390` 入口）；re-arm 清 0 `0x387CBC`。`W+0x5CA6==0` → `A4=(P_obj+0xB0!=0)`（0/1）；否则 `A4=u32[desc10+0x14·(S+A0)]`（=S+A0，0..9）。`P_obj==0` 时跳过重算 → 陈旧值。
- `S+A0`：`0x3898E8` 每 call 更新；`main` 且 `S+0x80 != 1` → 保持 `S+A4`；`S+0x80==1` → 0；`ST∈1..6` / `S+78==2` → 0；`S+78==6` 保持；`S+78>1` → 1。
- `S+B4`：置 1 `0x38A274`；清 0 `0x389AFC`（s98=3 → route-A 成功后）；`0x387C70` 不清 B4。
- `S+B5`：写者 `0x387C8C`（`0x387C70` 入参）、清 `0x389C60`/`0x389E4C`；只门控 `0x387C70` 的复位，不挡 `0x38A200` 的 BF++。
- `BF=0x10+EC`；`EC=(EC+1)&7`（`0x38A2A8/0x38A2B0`，唯一写者，字面量槽 `0x38A2E8`）。
- `P+0x74` 两个写者：`0x37D9E0`（prep A，arr2+0x74；caller `0x3465C0←0x93A278`，60p 视频主路）、`0x37DA40`（prep B，固定 P_cur）；都是 `bl 0x38A160`（读 S+BF）后 `strb [P+0x74]`。
- `*CD74658`（`0x1_0FA3AF94`）1..6：6 个写者全在 `0x33AC40`；`==4` 时 `0x3342F0` 跳过 `0x38A200`。**00:29 preview CD=4→3.50s CD=1；00:31 全程 CD=1**（由 S+B8 序列反推，◇）。

**gate `0x388100`（x0=D, x1=P_obj, x2=S；返回 0/1；子码写 `S+0x9C`）**：
1. `bl 0x374450`（F 门：镜头位置→F 值，表 28 项 F1.0–F22×100；`W+0x5C26=800`=F8.0 / `W+0x5C7E=1800`=F18.0 / `W+0x5C40=1800`）；返回 0 则 `S+0x9C=1`/2；`W02.bit4==1` 强制 ret0。
2. `D+0x56`（zone 数，非零）、`S+B8`、`D+0x58`（shape）、`cam+0xAA0`、`ctx+0x6FE` 分派 → 对每个有效 zone（`D+0x47+4z≠0 ∧ D+0x48+4z≠0`）算中心格 `idx=(D+0x46+4z + b3/2+9)*41 + (D+0x45+4z + b2/2+0x14)`，读 `P+0x3188[idx]`（覆盖图 41×19）。
3. 覆盖命中 → `0x388204`（shape≤1 还要 zone0/1 的 b2/b3 全非零）；全不命中且存在有效 zone → `S+0x9C=3`（`0x38828C`）拒；shape>1 时任一 zone 非零即可；否则 `S+0x9C=4`（`0x388274`）拒。**返回只 0/1；子码在 `S+0x9C`**。
4. `0x388100` **不读 SDM/eSM**；只读 `D+0x56/58/45..4C`、`S+B8`、`P+0x3188`、`cam+0xAA0`、`ctx+0x6FE`、`W02`（`0x374450` 那一侧读 lens/W/ctx+818）。

**A4 与 s98 的观测约束（◇，A4R）**：6 个 60p run 13,200 行里 `A4=1` 3,971 行、`s98=3` 2,385 行，**`A4=1 ∧ s98=3 = 0`**；`A4=1` 只与 s98=0/2 同拍。00:31：`14.45s` 录起 → `14.55s` A4=1 并保持 1909 行 → s98=2 永久自锁。

### 2.4 `0x37FAB0` → `0x37F4E0` → `0x37F420` → `0x380170`（P10 细节）

**`0x37FAB0`（桶 → list，`x0=R, x1=桶数组 sp+0x8d0, x2=center, w3=arg3, x4=list sp+0x128`）**

| 步 | 内容（file→PA） |
|---|---|
| init | `memset(list,0,0x7a8)`（`0x37FAEC`）；`w22=16`（`0x37FAE4`） |
| w22 | arg3≠0 → `w22=2·max(16, round(total_w/8))`（`total_w=u16[x20+0x1ff8]`，`0x37FAF4–0x37FB08`）；`bit2=1` → `w22<<=1`（`0x37FB30–38`）。**60p：arg3=0、bit2=0 ⇒ w22=32** |
| 合并 | 扫 i=0..60 非空桶：`entry.sum += B[i].sum`；`B[i].sum > B[i+1].sum` 时 `[entry+8]=&B[i]`（p8=代表桶，`0x37FC18`）；升肩/段尾时若 `entry.sum ≥ w22` 且 `0x37EDD0(p8)` 留 → **收尾 count++**（`0x37FE44–5C`/`0x37FE80–90`）；否则**重开**（`0x37FC64`） |
| `0x37EDD0(p8)` | `u16[p8+0x12] > 0x10` → 1；否则桶 node 链两两比 record[0]、record[1]，`abs(Δcol)≤1 ∧ abs(Δrow)≤1` → 1；否则 0（**1=留，0=丢**） |
| flag | **`0x37FE04` flag=1**（合并至少留 1 条）；**`0x37FE98` flag=0** 仅当 `0x37FE94` 的 `w7(count)==0` → `0x37FE9C–0x37FEDC` 全桶 fallback（所有非空桶按 0..60 append） |
| trim | `0x37FCB4–0x37FDFC`：w0=`30+clamp(((centerWord−anchor)·s8)>>31,−30,30)`、w2 同式；**中心字（D+0x3C+4z）代入 → 上下界都=60 ⇒ 空转**（FLAG §3.1）；旧 `(A8,AC)` 带 = 读错操作数，**作废** |
| Unicorn 300 形 | `flag=1 ⇔ 存在一段连续非空桶 run 其加权和 ≥32`（`0x37EDD0` 除外）；`{30:16,40:16}` 两段→flag0；`{58:16,59:16}`→flag1/count1/rep59/sum32；`{59:24}`→flag1；`{59:28}`→flag0 |

**`0x37F4E0`（初选，返回 entry `x20`；`x1=list`）**

| 条件 | 结果 | 地址（file→PA） |
|---|---|---|
| count==0 | 0/NULL | `0x37F4EC` |
| count≤1（或 w0==1） | **entry0**（第 0 条；**看不到 mode/flag**） | `0x37F4F8 → 0x37F56C` → `0x4_1CDB556C` |
| mode==1 | 第 0 条（桶号最小 → s16 最负） | `0x37F500 → 0x37F56C` |
| mode==0 | **最后一条**（桶号最大 → s16 最正） | `0x37F508 → 0x37F5C4` → `0x4_1CDB55C4` |
| mode==3 | **桶和最小？→ 否：桶和最大**（Unicorn；同 0x37F530 语义） | `0x37F50C → 0x37F57C` → `0x4_1CDB557C` |
| default（2 或其它）：`ctx+818[1].bit6==1` 或 `[list+0x7a1]!=0` | **`0x37F420`（abs(桶−30) 最小）** | `0x37F514–0x37F528 → 0x37F5E0 → 0x4_1CDB55E0`；`0x37F5F8 bl 0x37F420` |
| default：bit6=0 且 flag=0 | **`0x37F530` 桶和最大**（并列取下标大者） | `0x37F530 → 0x4_1CDB5530` |
| 新候选 scan（仅默认支 0x37F5E0 后） | 若 `x22` 中心窗非空且 `[x22+2]/[x22+3]`≠0（= `W02[1].bit7==1`）→ 命中时 `*param5=1` 且 **`x28=x26`（改成 list 最后一条）** | `0x37F5FC–0x37F7D4`（`0x37F7BC` 覆盖） |

> **live 7 个位（13:37 直读）**：`W02[0..1]=0,0` → bit2=0（桶=score）、bit3=0（0x380FB0 alt 路开）、bit4=0（F 门不旁路）、bit6=0、bit7=0（新候选 scan 不执行）、bit4=0；`D+0x36e` 恒 0；`D+0x58=1` → 静态预测 `D+0x36f=0`（两 zone 都 mode2）；`[list+0x7a1]` **未采**。**不能拿「mode2+flag1 必得桶30」当结论**（FLAG §0-11）。

**`0x37F420`（argmin |桶号−30|）**：对 list 每条 `e`：`b=u8[[e+8]+0x10]`；`d=|b−30|`；**严格更小才换；并列取后**（`0x37F488 csel … gt`）；不读 s16。返回 entry 或 0。`0x37F420` 当 `count==0` 时→NULL。

**`0x380170`（桶内选唯一 record）**：

| 步 | 内容 |
|---|---|
| x1=entry → x19=[entry+8] | 桶链 |
| 外层 `w1=0..3` | 按 `u32` 档（accept 已保证 ∈{0,1}；先 0 档后 1 档） |
| seed 快路 | 若 `w1==w5`（seed 格 tier）且 `bit2==0` 且 seed score == 桶号（或+1）→ 取 seed |
| 距离平方 | `（16·(col−refcol)）² + (w23·(row−refrow))²`，`w23=u8[S−8]`；**flag=0 → 参考=zone 左下 (col0,row0)；flag=1 → 中心窗中心** |
| 平局 | 比 `record+4`（base）：大者胜；**mode==1 时小者胜**（`0x3802A4`） |
| shape 边界 | shape∈5..14 或 15 且选中记录落在 rect 边上 → 改在边上候选里取 `abs(base−R+0x61CC)` 最小（`0x380334–0x3803C8`）；**D58=2 不生效**（shape 不在集合） |
| 兜底 | 无候选/条件不满足 → `w24`（mode）只用于 `==1` 翻转；`0x3802CC–0x3803D0` 边界 |

**回到 `0x380560` 的判分 / 重选（◆）**：
1. pick 得 x27（record）；`x27==0` → 直接 `x24=x27=0` → out code5 路。
2. `score=popcount(5×3 位表)`，`score > ((W5C86<<6)·(4·hw·hh)+0x8000)>>16`（W5C86=64；5×3=4）；不过则 `0x380E00` retry（`W5C88=1`/`W5C8A=3`，`retry 3B`）→ 可能把 found 顶 1（`0x380E88–0x380E9C`）。
3. found=1 → 读 `s16=ldrsh[block(arg10)+0x10+2·idx]`；`thr=50·(block(arg10)+0+1)`（`W+0x5C8C=50`）；**`|s16|<thr` → code0（`0x380E64`）**。
4. 否则 → `0x37F420`：若 == `x20` → **code2（dup）**（`0x380E50`）；否则 `x20←x0`，回 `0x380948` 再评 1 轮（再相等 → code2）。**失败后只有一次「改选到 0x37F420」的机会。**
5. 注意 `0x380FB0` 的 alt 路（`W02[1].bit3==0`，live 开）：候选 idx ≠ 中心 `D+0x3C+4z` 时 → `dcol/drow` → `0x37FFC0` 沿线扫 → 内插 → 新矩形（`sp+0x15C`）→ **第二次 `0x380560`（`0x3818E8`）** → `0x3818FC`。第二次返回 NULL 也直接落 code5。**alt 路无 any code 写点**（AE2 §0-2）。

### 2.5 出码表（out record `+4` / `S+78`）

| code | 名称 | 生成点（file→PA） | 判据 |
|---:|---|---|---|
| **0** | 强 main | `0x380E64` → `0x4_1CDB6E64`（｜s16｜ 门）；`0x38172C` → `0x4_1CDB772C`（u32 面积门） | `found=1 ∧ abs(s16)<50·(recval0+1)`；或 `found=0 ∧ sum≥30`（5×3 u32 LUT，2·area） |
| **1** | 弱 main | `0x381134` → `0x4_1CDB7134` | `found=0 ∧ 8≤sum<30`（0.533·area） |
| **2** | 重复候选 / null-pick | `0x380E50` → `0x4_1CDB6E50` | `abs(s16)≥thr` 且 `0x37F420` 返回同一条 `x20`；**x27=0 也可 found→判重→2**（不能当「候选活着」） |
| **3** | 9×5 二次窗 | `0x381980` → `0x4_1CDB7980` | NULL 且 shape 两维>8 → 9×5 area≥8 |
| **4** | 低分（<0.533） | `0x381990` → `0x4_1CDB7990` | `found=0 ∧ sum<8` |
| **5** | 无候选 / 区无效 | `0x381904` → `0x4_1CDB7904` | `0x380560` 返回 0（候选 NULL）→ `0x381A0C` found=0；gate 失败也直接 `S+78=5`（`0x388394`） |
| **6** | 初值 / 无结果 | `0x388310` 入口（`0x388364` 写 6） | 未评估/初值；out record 初值 code=6 |

- 判定：`S+78∈{0,1}` → **main**；`∈{2..6}` → **other**。
- `out+0x84` 子码 w1；`out+0x85`=选中 pass；`out+0x86`=选中 zone。
- `out+0x80` 初值 6；4 条 out 的初值 `code=6 / word=0x030B1329 / target=0xFF800000 / u32=3`（`0x381DF0–0x381E4C`）。

### 2.6 out record ×4 的布局与 `0x381D90` 的合并/选择（◆，OUTR）

**布局**：`out` = `0x388310` 的 `sp+0xA8`；第 `(pass,zone)` 条 = `out + 0x38·pass + 0x1C·zone`（pass∈{0,1}，zone∈{0,1}）；每条 0x1C B：

| 条内偏移 | 含义 | 写者 |
|---:|---|---|
| `+0x04` | **code** | 各 out 的 `0x380FB0` 尾（`[sp+0x28F8]`） |
| `+0x08` | 候选 word `idx<<16 \| row<<8 \| col` | `0x381140` 成功尾（`[record]`） |
| `+0x0C` | target（= `0x37DF60` 返回，即 S+74） | `0x381160 bl 0x37DF60` |
| `+0x10` | `u32[block(arg10)+0x1254]` 首 word（位表） | `0x381140` 尾 |
| 总控 | `out+0x80`=总码；`+0x84`=w1 子码；`+0x85`=pass；`+0x86`=zone；`+0x74`=阈值（45·BC=2340）；`+0x7C`=BC=52；`+0x7E/7F`=zone0/zone1 的 pass 位；`+0x78`=D0 | `0x3825C0/C4/CC/D0`；`0x382230–0x382258` |

**段 A（每 zone 选趟；`0x3822A0–0x3822BC` 正常支 / `0x3826E0–0x38273C` 两趟都≤1 支）**：`c0`=pass0 code、`c1`=pass1 code。
- `c0>1` → `b = (c0≥c1)`（**低 code 胜；平局取 pass1**）
- `c0≤1<c1` → `b=0`（pass0）
- 两趟都 ≤1 → **不比 0/1**，改按 word/target/D0 的启发式

**段 B（zone 之间；`0x382504–0x382544`、`0x382748–0x382758`、`0x3828BC–0x382910`）**：`c0`=zone0 选中趟 code、`c1`=zone1 选中趟 code。
- `c0>1` → **低 code 胜；平局→zone1**（`0x382750–0x382758`）
- `c0≤1<c1` → **zone0**（`0x3828C4`）
- 都 ≤1 → 不比 0/1，改 tie-break：`abs(t0−t1) < 5·(out+0x7C) ∧ b0==b1` → **target 大者胜**（`t0≥t1→zone0`）；否则 **`b0<b1→zone0`，其余→zone1**（`0x382984–0x38298C`）
- 终写：`0x3825D0 str w3,[x28,#0x80]`；`0x3825C0→out+0x86=zone`；`0x3825C4 ldrb [out+0x7E+zone]→out+0x85=pass`；`0x3825CC→out+0x84=w1`。
- `0x3884F0` 用 **`0x38·out+0x85 + 0x1C·out+0x86`** 反查选中 record；`0x388538` 写 S+70/S+74；`0x388470` 写 S+78。

**60p 为什么是 zone1（◇，OUTR §0-6）**：zone1= mode0（若 `D+0x36f=1`）→ last = 桶号最大 → s16 大；zone0= mode2 → 桶30 附近。但 `t1−t0≈2288 > 5·BC≈260` → 远支 `b0<b1?zone0:zone1`；观测 zone1 ⇒ 反推 `b0≥b1`（最可能 `b0=b1=1`；postgate D58=4 的 out7e=out7f=1 同形）。**注意**：`D+0x36f` 的 live 未采；`D+0x58=1` 静态预测 `D+0x36f=0`（走 clone 路，两 zone mode2）并非「必 0」→ 见 §5。

### 2.7 state 0..8（`0x3843B0`，`x0=req`，`x1=out`）

**req 映射**：`req+0 = &S+0x6C`（→`S+78` 在 `req+0xC`、`S+80` 在 `req+0x14`、`S+74` 在 `req+8`）；`req+8=R`、`+0x10=D`、`+0x18=&S+A8`、`+0x20=&S+84`、`+0x28=S+D0`、`+0x2c=S+D9`、`+0x2d=S+DA`、`+0x2e=1`、`+0x2f=(S+B8∈{1,4})`、`+0x30=R`、`+0x32=u16[D+0x1c]`、`+0x34=u8[ctx]`。ST=`0x1_15C88FE8`（PA `0x4_15C88FE8`）。

| state | 角色 / 关键（file→PA） | out+4 | 迁移（file） |
|---:|---|---|---|
| **0** | 停泊；`S+78==0` 读 `S+80`→`block(S+80)+0` head ≤2 → `0x3847BC`；否则 `0x384514`；`S+78==1`→`0x384514`；`≥2`→`0x384590` 扫掠启动（`0x3844EC`→`0x4_1CDBA4EC`） | 失败（不写 B0） | 计数到 `req+0x30=R`（`0x3845B4–D0`）→ `0x384990`→`0x384C98` → **1**（D9≠0）或 **3**（D9==0∧DA≠0 或 ctx==−1） |
| **1** | 上端准备；`0x384E14 ldrb S+D9`；==0→`0x384E5C→0x384E48` 取 A8；≠0→`0x384E34 state=2` | A8/AC | → **2**（`0x384E34`） |
| **2** | 向下扫；`0x384668 ldrb S+DA`；==0 → `0x384EB0` 输出 A8 留 2；≠0 → `0x384670`：`D+4==0`→`0x38488C`→**8**；否则 `0x3846A0 state=6`（mean） | A8/mean | → **6**（`0x3846A0`）或 **8**（`0x3848A4`） |
| **3** | 下端准备；`0x384E70 ldrb S+DA`；==0→`0x384EB0`（A8 留 3）；≠0→**`0x384E90 state=4`** 输出 AC | A8/AC | → **4**（`0x384E90`） |
| **4** | 向上扫；`0x384E54 ldrb S+D9`；==0→`0x384E5C`（AC 留 4）；≠0→`0x384670`→6 或 8 | AC/mean | → **6** / **8** |
| **5** | 主跟踪；`0x384A8C bl 0x384110`；0→`0x384D88` 输出 clamp(mean) 留 5；≠0→`0x384AAC state=7` | clamp(mean) | → **7**（`0x384AAC`） |
| **6** | 收束；`0x38487C bl 0x384110`；0→`0x384D88` 输出 clamp(mean)；≠0→`0x38488C`→**8** | clamp(mean) | → **8**（`0x3848A4`） |
| **7** | 保持；`0x384858` 清 `state+0x1c/state` → 回 `0x3844EC`；`req+0x2F==0` 分支 `0x384578`：`state+0x30==0`→fail `0x38452C`；saved 1..4 → `0x384A0C` 恢复 | 失败/恢复 | → **0** 或 restore |
| **8** | 泊位；`0x38483C ldr w0,[x21,#0xc]`=`S+78`；`cmp #1; b.ls 0x384910`；否则 `0x384848 state+0x1e=0 → 0x38452C` fail | 保留 S+74 | 仅 `B8∈{1,4}` 走 `0x384910`：`abs(S+D0−clamp(S+74))≤T8`（`0x38492C–54`，`T8=((K·200)+0x8000)>>16 ≈1040`）、`state+0x1e++` ≥ `req+0x32` → **`0x384980 state=0`**；否则留 8 |

**mean**（`0x384A14–0x384A88`）：`count=state+0x20+1`；`sum=state+0x24+S+74`；`mean=(sum+(count>>1))/count`→`state+0x28`（`0x384A5C`）；`count>1` → 若 `state∉{5,6}` 存 `state+0x30=state`、`state+0x34=S+D0` → **`0x384A88 state=5`**。
**clamp（`0x3846B0–F0`）**：mean==0xFF800000 → 取 bound；`S+74≤A8`→A8；再与 AC 比 → min → `state+4` / `[out+4]`。
**到位 `0x384110`**：`w4=state+4`；`w1=S+D0`；`T=((2·W24)·K+0x8000)>>16 ≈208`；`|w1−w4|≤T`→1；`w4==S+AC ∧ S+D9≠0`→1；`w4==S+A8 → S+DA`；否则 0。
**state8 是果不是因（S16S §0.2-11）**：299 个 state8 拍 100% `s78=5`；state8 唯一出口要求 `S+78≤1`；state 1..8 时 `0x384220/0x384250` 返回 1 → `0x3809B8` found=0、**不评分**（给 code5 铺路）；D45/D49 在 s78=5/state1–8 期间冻结为窄窗 → 自我维持（相关 ◆，因果 ◇）。

### 2.8 0x3830A0：F2 到位 → S4C → s98=5 → 停 CALL（P13 细节）

| 步 | 地址（file→PA） | 判据 / 值 |
|---|---|---|
| CALL 入口 | `0x389BDC bl 0x3830A0`；返回 `0x389BE0` | 前置 `S+0≠0`（`0x389870`）∧ `w21=T[98].b6≠0`（`0x389BB4`）；`W+0x5C06` 可覆盖 `S+B0`（`0x389BB8–BCC`） |
| 主/备式 | `0x3830D0`；`0x3837FC`（S+0≠0） | 备式：`S+30=s16`（`0x383824`）；`S+34=sdiv(P_A8·s16,P_68)`（`0x383830–40`）；主式：`S+30=sdiv(10(B0−D0),S+BC)`、`S+34=sdiv(10(B0−D0),P+0x6A)`（`0x3830E8–104`） |
| 步长 | `0x38355C–98`；`0x3831A4` | `x28=round(W34·(B0−S+2C)/100)`（W34=80；S+2C=T）；`S+38=D0+x28` |
| g / S3C | `0x3831F4–22C`、`0x3837C4–F8`、`0x383688`、`0x3836B8` | `g0`: ｜S+34｜ 查 {1000,500,300,100} 插值（<100 默认 80）；B8==1 → ×24/60 → `g=0.4g0`（下限7）→`S+40`；**`S+3C=round(S+40·x28/100)`**；`S+50=abs(S+3C)·S+C8`（`0x3835F8`） |
| **F2 三门** | `0x383324`（S+30≠0→`0x3833E0`）；`0x38359C`（门1）；`0x383E24`→`0x383358`（门2）；`0x383384`（门3） | ① `abs(S+30)≤W24=20`；② `abs(B0−D0)≤2·BC·W24/10 = 208`；③ `abs(S+34)≥abs(S+3C)` |
| 棘轮 | `0x38338C` → `0x38339C` | 第一次门③不过：`S+3C:=S+34`（符号同 S+30）；**下一拍起才命中** |
| 命中 | `0x383D50`→`0x383D84`/`0x383DF4`→`0x383418`→`0x38341C`/`0x383428` | `S+49=1`；`S+4C++`；`S+24=(W+0x5C04 & 0x10)==0 ? 2 : 0`（`0x383D64`） |
| 保留门 | `0x383778`→`0x38398C` | `cam+D54==0` ∧ `S+78≤1` ∧ `P+0x88==P+0x8A==P+0x8C` ∧ `B8∉{4,5,6}` → 否则 `0x383788` 清 S+49/S+4C |
| 清零点 | `0x383764`；`0x383788`；`0x388070`；`0x38A1B8` | 常规每拍清 / 保留门失败 / s98∈{0,1} 重置（S4C=0,S78=6,S74=哨兵,S70=0x030B1329,S49=0）/ re-arm |
| F1 fast-path | `0x383964`（`0x383338 b.eq`） | 仅 `S+30==0 ∧ B0==D0`；**s16=−15 → S+30=−15≠0 → 永不进 F1** |
| **3→5** | `0x3890EC`→`0x38930C–340`→`0x3890A4`→`0x3890BC` | `S+6C≠0` ∧ `S+10==0` ∧ `0x3841F0()==0`（state∉1..6）∧ `S+78≤1` ∧ A4∈{0,2..9} ∧ `S+8C≥0` ∧ **`S+4C≥S+8C(=5)`** → `w20=5` → **`S+98=5`**（唯一入口） |
| 停 CALL | `0x389BB4 cbz w21` | `S+98=5` → `T[5]=(0,1,0)` → `w21=T.b6=0` → **不再 `0x389BDC`**；但 `w20=1` → pathA（`0x388310`+`0x387D80`）照跑 |

**桶30 预测（◇，S30 §4）**：`s16=−15` → `S30=−15`、`S34=−13`、`S40=32`、`S3C(旧)=141..155`；第1拍门③失败 → 棘轮 `S3C:=−13`；第2拍起 F2 命中 `S4C=1`；`x28=−62` 恒定 → 6 次 CALL 后 `S4C=5` → 下一 FSM 3→5 → `s98=5` → 停 CALL。**`T≈D0`（±2）是前提**；若 `|T−D0|>130` → `|e2|>208` 会丢拍。
**state5/mean 不会自动来**：s16scale2 30/30 main 拍 state=0；state1..6 只在 s78=5/6 段且 s78≤1 计数=0。**要 state5，需要 `state∈1..6 ∧ S+78≤1` 在同一拍成立**（即先有一次 other 帧起状态机，再有 main 帧）。

### 2.9 P14：限位 / cmd9 / lens / 反馈（CC + PMST + LT2）

**commit 出口（`0x383B1C` 起，按 `S+1C`）**：
| S+1C | 去向（file→PA） | 写 |
|---:|---|---|
| **0** | **cmd9**：`0x383B30`、`0x383B38`、`0x383B3C/40`（`0x4_1CDB9B40`） | `ctx+57C=w23`；`ctx+0=ldrsb(S+48)`；`ctx+560=9` |
| 1 | cmd10：`0x383E00`（`0x4_1CDB9E00`） | `strh S+3C→[0x384000+0x10]+0xe`；`ctx+560=0xA`；**不写 ctx+57C** |
| 3 | cmd11：`0x383E70`（`0x4_1CDB9E70`） | `ctx+57C=w23`；`ctx+560=0xB`；`ctx+0=sign`；`ctx+0xC=0` |
| 其它 | cmd7：`0x383BF0`（`0x4_1CDB9BF0`） | `ctx+560=7` |
- `S+1C` 写者：`0x3893FC ← 0x382FF0(P)`（0/1）与 `0x384020(S)`（`W+5C04` bit8..11 → 0/1/2/3；按 8→9→10→11 优先级，没有置位则保留）；`0x383A58` 清 0；re-arm 不清。**=2/3 只能来自 W5C04 bit10/11**。
- **`0x383B1C→0x383B40` 之间没有任何别的条件**：`S+1C==0` 走到 `0x383B1C` 必写 9=commit（CC §0-6）。

**w23 clamp 与 G1 锁**：
- `0x383464 ldrb S+0x49; cbnz → 0x383480`（**S+49≠0 跳过钳位** `0x383CDC`）；否则 `sign(S+48)==+1` → `0x383CDC`（`w23>AC` 钳 AC，`S+28=3`；否则 `w23<A8` → `0x383D2C`，`S+28=2`）。
- `0x383CDC/0x383D2C` 取 `w19 = S+DB ^ 1`；`0x3834C8 cbz w19 → 0x38379C` 早退（不写 `ctx+560`）。
- `S+DB`：AF 带内只由 `0x382CF0` 写（`0x382E64` 置 1、`0x382DD8` 清 0）；置 1 条件：`S+28∈{2,3}` ∧ `S+D9`（`abs(D0−AC)≤9` 才置）/ `S+DA`（`abs(D0−A8)≤9` 才置）∧ 位置吻合；`S+28∉{2,3}` 清 0。**±9 限位带**。
- **rt**: 前 72 次 call 72 commit（D0 10552→40453）；行 270 首次失配（D0 进 42073–42089）→ 之后 1224 次 call 0 commit；行 739 re-arm（S+BF 18→19、s98→0、s78=6、S70/S74 哨兵）→ 行 740 恢复 1 次 commit→75。**rt2**：52 次全 commit（D0→9828）→ 862 次 0 commit（无 re-arm）。**commit=75 是真发 drive；call=1300 不是发了 1300 次 drive**（CC §0-13）。
- re-arm `0x38A180` 清 `S+58/49/28/4C/54`（S+28=0 是 G1 锁复位键）；`0x38A180` 在 `0x38A200` 的 `0x38A230` 调。
- `0x38A670`（cmd9 派发前）：`ctx+560==9` → `0x326D70(ctx+580,ctx+6EC,u8[W+0x5C28],1,1)` 返回写回 `ctx+57C`（`0x38A6F4`），再尾调 `0x364350`。默认等价（`0x326D70` 主返回恒等）；仅在 `ctx+6F0==2` 的二 F 门 + 限幅支成立时才变。

**cmd9 → lens（◆ 静态，旧 live 见 V4 §2.1）**：
`ctx+57C` → `ctx+560=9` → `0x364350`（cmd9 分支 `0x3647B8`）→ `cam+A18=ctx+57C`、`A20=(ctx+0==1)`、`A24=ctx+C`、`A2E=u16[0x38A4C0()]`、`16AE=u16[cam+B7A]` → `0x79E9D0` 写 lens 对象（`+0x1CC=A18`、`+0x14=A20`、`+8=A24`、`+0x16=A2E`、`+0x1C8=16AE`）→ `0x783570` → `0x77A430` 9B 帧 → `0x77A4B0` → `0x77CC20` 队列（≤5）→ CSIO `0xAEB760` → 镜头。cmd1/8 可覆盖 `ctx+57C`。
**反馈**：`cam+0xB94` → `0x376F60` → `ctx+0x38` → `0x37DCB0` → `S+D0`（同时 `ctx+0x38` → commit 的 `R+0x61CC` anchor）。
**`0x38A670` 重算 / `0x326D70`** 的 `0x38AA80` 二 F 门：`ctx+6F0==2` 时比 `EEP 5C22=800` 与 `pos`（F 表 28 项换算）；未 live（○）。

### 2.10 计数站总表（计数 → 站 → file → PA → 含义）

| 计数 | 站 | file → PA | 含义 / 备注 |
|---|---|---|---|
| elem | `0x714A70` | `0x4_1D14AA70` | PBLM 元素循环头（nelem） |
| w27p | `0x714AE4` | `0x4_1D14AAE4` | 过 w27 门（w27pass）= 进入 G3 的基数；`0x714AE4` 是 `str x22,[sp,#0x18]` 重放站 |
| g3p | `0x714B0C` | `0x4_1D14AB0C` | 过 G3 之后（g3pass） |
| vap / vcp | `0x714B34` / `0x714B4C` | `0x4_1D14AB34` / `0x4_1D14AB4C` | 过 vA<vE / 过 vC<v10 |
| dfail | `0x714B64` | `0x4_1D14AB64` | delta 直接进 v6 门（v8∈[14,18]） |
| v6e | `0x714B6C` | `0x4_1D14AB6C` | v6 终门入口（= dfail + tfail） |
| **nb7c** | `0x714B7C` | `0x4_1D14AB7C` | **valid plane0 写点**（`strh w15,[x0,#0x14]`） |
| nbb8 | `0x714BB8` | `0x4_1D14ABB8` | 公共失败端点（G3/vA/vC/v6） |
| patb / npatB | `0x714C28` | `0x4_1D14AC28` | pathB 命中（plane2=1 + plane0=0x7FFF） |
| GATE | `0x382148` | `0x4_1CDB8148` | `0x381D90` 调 `0x380FB0` 前：S+A4 / desc / arg10 / arg11 直方图（Gate 4812=4×1203） |
| U32S | `0x37AB6C` | `0x4_1CDB0B6C` | stage B u32 状态 0/1/2 直方图（`cmp w6,#0xc7`） |
| INV | `0x37A7D4` | `0x4_1CDB07D4` | invalid 分支计数（u32=3 / s16=0x7FFF） |
| **Y1** | `0x389AF0` | `0x4_1CDBFAF0` | 每 Y1：S98/SB8/S8C/S4C/S78/SA4/state 直方图 + y1_n |
| **SCAN** | `0x3806EC` | `0x4_1CDB66EC` | 复合站：scan_n / skip_score(`0x3806F4`) / skip_u32(`0x380710`) / accept(`0x380714`) + u32 4档 + rec+0xC 4档 |
| **PICK** | `0x380978` | `0x4_1CDB6978` | `0x380170` 返回非 NULL（pick_nn）/ 返回 0（pick_null） |
| CODE5 | `0x381904` | `0x4_1CDB7904` | code5 叶（mov w0,#5）次数 |
| N1A8 / N10D8 | `0x3811A8` / `0x3810D8` | `0x4_1CDB71A8` / `0x4_1CDB70D8` | `0x3811A8` = alt 路 NULL 入口；`0x3810D8` = 面积门前 |
| **e390** | `0x389390` | `0x4_1CDBF390` | `0x389390` 入口次数（每帧） |
| **call** | `0x389BE0` | `0x4_1CDBFBE0` | `0x3830A0` 调用返回点（call_n） |
| **commit** | `0x383B40` | `0x4_1CDB9B40` | `ctx+560=9` 写点（cmd9）；**rt=75** |
| **s16** | `0x381160` | `0x4_1CDB7160` | `bl 0x37DF60` 站（s16_n）——在 out-record 层，不在 0x3830A0 |
| code2/dup | `0x380E5C` | `0x4_1CDB6E5C` | 0x37F420 复选回同项（`0x380D44 cmp x20,x0; b.eq 0x380E50`） |
| flag 写点 | `0x37FE04` / `0x37FE98` | `0x4_1CDB5E04` / `0x4_1CDB5E98` | list flag=1 / flag=0 |
| 新候选 | `0x37F7BC` | `0x4_1CDB57BC` | x28=x26（bit7=1 时才可能） |
| 分支选择 | `0x37F5E0` vs `0x37F530` | `0x4_1CDB55E0` / `0x4_1CDB5530` | 默认支走 0x37F420 还是桶和最大 |
| 3→5 | `0x38930C` | `0x4_1CDBF30C` | s98=3→5 唯一门 |
| re-arm | `0x38A180` / `0x38A200` | `0x4_1CDC0180` / `0x4_1CDC0200` | 清 S4C/…/S28 / EC++·BF++·B4=1 |

> **口径勘误（计数字段对齐）**：`pdmulti_60p_rt/rt2/s16scale2` 每行 33 token，`#f` 的 32 列是 token1..32，token0=时间戳；token1=w27p,2=g3p,3=vap,4=vcp,5=v6e,6=patb,7=nb7c,8=scan_n,9=skip_score,10=skip_u32,11=accept,12=pick_nn,13=pick_null,14=code5,15=e390,16=call,17=commit,18=s16,19=state,20=s78,21=s98,22=sA4,23=sB4,24=sBF,25=sA0,26=sEC,27=AFobj+0,28=D0,29=B0,30=s70,31=s74,32=s4C。**照名字索引会把 s78/s98/D0/B0 读错一列**（CC §0-1）。

---

## 3. 关键寄存器 / 字段表

> 格式：**偏移 → PA（= 基址 PA + 偏移）→ 量 → 语义 → 谁写（file）→ 谁读（file）→ 值域 / live**。
> 本节所有 file 地址 PA 速算：`PA = file + 0x4_1CA36000`；只给 file 的地方照此换算。

### 3.1 S 字段表（S = `0x1_15C893D8`，PA `0x4_15C893D8`）

#### 3.1.1 输出 / 评估结果

| 偏移 | PA | 量 | 语义 | 谁写（file） | 谁读（file） | 值域 / live |
|---:|---:|---|---|---|---|---|
| **0x78** | `0x4_15C89450` | u32 | **out 总码 `s78`** | `0x388370`=6；`0x388394`=5；**`0x388470`=out+0x80** | `0x3843B0`（`0x3844EC` / `0x38483C`）；`0x383778` / `0x38398C`；`0x388400` | 0..6；**0/1=main、2=dup/null-pick、3=9×5、4=低分、5=NULL/区无效、6=初值/无结果** |
| **0x98** | `0x4_15C89470` | u32 | **s98 相位（0..8）** | `0x389010`（`0x3890C0/104/124/12C`）单写者 | `0x389390`；`0x3895D8`；`0x389098` | 0..8；live：REC 多 3；5=稳定；00:31 锁 2 |
| **0x70** | `0x4_15C89448` | u32 | 候选 word `idx<<16 \| row<<8 \| col` | `0x388538`（main，`stp w1,w28`）；`0x388364` 哨兵 `0x030B1329` | `0x3843B0`（row=byte1）等 | 0x030B1329=哨兵 |
| **0x74** | `0x4_15C8944C` | u32 | **S+74 = `0x37DF60` 输出（target，未 clamp）** | `0x388538`（main）；`0x388364` 哨兵 `0xFF800000` | `0x3843B0`（clamp/state8/mean）；`0x384910` | 0xFF800000=哨兵；live 42003…48016；Δ=S74−D0 |
| **0x7C** | `0x4_15C89454` | u32 | 选中 **zone（0/1）** | `0x38852C`（=out+0x86） | `0x3884F0` 反查 | 0/1 |
| **0x80** | `0x4_15C89458` | u32 | 选中趟的 `desc[3+pass]` 值（= arg10，0/1） | `0x388540` | `0x389a60`（`==1` 时清 S+A0） | 0/1 |
| 0x84..0x94 | `0x4_15C8945C..6C` | 20 B | **B8 行表**（`0x389000+0xF18` memcpy；`S+84/88/8C/90/94`） | `0x38947C–0x38949C` | 各评估路径 | 例：B8=1 行 → `S+88=0x101`、`S+8C=5` |
| **0x88** | `0x4_15C89460` | u32 | mode row；**低字节→mode 走哪条路** | 行表 memcpy | `0x381F28`（`ldrb`） | low=1 → D flag 路；low=0 → `0x93A9C0` 路；live B8=1 → 0x101 |
| **0x8C** | `0x4_15C89464` | u32 | **3→5 阈值** | 行表 memcpy | `0x389324`（`S4C≥S8C`）；`0x3892C4`（5 的 hold） | **5**（B8=1 行）；live 5 |
| **0x9C** | `0x4_15C89474` | u32 | gate 子码 | `0x388118` / `0x388278` / `0x388290` | 观察 | 1/2=F 门，3=覆盖全 0，4=几何 |
| **0x6D** | `0x4_15C89445` | u8 | **gate 返回（0=过）** | `0x388384` | `0x389C50`（`≠0→s98=6`）；`0x389B..` | 0/1 |
| **0x6E** | `0x4_15C89446` | u32 | out+0x84 子码 | `0x388464` | — | — |
| **0x6C** | `0x4_15C89444` | u32 | processed 标志 | `0x389E5C`=1；`0x389BB0` 清 | `0x3890EC`（3→5 前置） | 0/1；**必须≠0** 才谈 3→5 |
| **0xA4** | `0x4_15C8947C` | u32 | **A4 = block/desc 索引**（也是 qualify 白名单项） | **`0x38945C`**；re-arm 清 `0x387CBC` | `0x381D90`（desc 索引）、`0x38930C`、`0x388F6C`、`0x389B24` | WCA6=0 → 0/1（`P+0xB0!=0`）；WCA6≠0 → 0..9；live 0 或 1 |
| **0xA0** | `0x4_15C89478` | u32 | block/capture 索引（desc10 行号） | `0x3898E8`（每 call）；re-arm 清 | `0x389444`；`0x389B24` 等 | 0/1（WCA6=0）；决定 recval0=0 或 4 |
| **0xA8** | `0x4_15C89480` | u32 | 焦程下限 **A8=9822** | 常量 | `0x383CDC`、`0x3846CC`、`0x384910` 等 | 9822 |
| **0xAC** | `0x4_15C89484` | u32 | 焦程上限 **AC=42081** | 常量 | 同上 | 42081 |
| **0xB0** | `0x4_15C89488` | u32 | **最终目标 B0** | `0x388A04`(=S74)；`0x387F18`(out+4)；`0x38A290`(arm←cam+B94)；`0x389BCC`(W06)；`0x37DC70`(memcpy) | `0x3830A0`；`0x3843B0`；`0x382CF0` | ≈0..48016（未 clamp 的 S74 可 >AC） |
| **0xD0** | `0x4_15C894A8` | u32 | **D0 = 镜位反馈** | `0x3894DC` ← `0x37DCB0` ← `ctx+0x38` ← `0x376F60` ← `cam+0xB94` | `0x3830A0`；`0x384110`；`0x382CF0`；`0x384910` | 0..42089（live 10552→42081；42073–42089 限位带） |
| **0xD9** | `0x4_15C894B1` | u8 | 上端 flag（`D0≈AC`） | `0x382CF0` 区（`abs(D0−AC)≤9` 置） | state 1/4/2 `ldrb` | 0/1 |
| **0xDA** | `0x4_15C894B2` | u8 | 下端 flag（`D0≈A8`） | `0x382CF0` 区（`abs(D0−A8)≤9` 置） | state 2/3 `ldrb` | 0/1 |
| **0xDB** | `0x4_15C894B3` | u8 | **G1 限位锁** | `0x382CF0`：`0x382E64` 置 1 / `0x382DD8` 清 0 | `0x383CEC` / `0x383D3C`（`w19=S+DB^1`）；`0x38A750` | 0/1；live 未直采（rt 由 75/1300 反推=1） |
| **0xD4** | `0x4_15C894AC` | u32 | tick 时间锚 | `0x3891C8`（`0x3891E0` 支）；`0x3891B0` 等 | `0x389B80`（`ctx+6EC−S+D4 > W5C2A=2000` → s98=6） | tick 值 |

#### 3.1.2 相位 / 资格 / 代际

| 偏移 | PA | 量 | 语义 | 谁写 | 谁读 | 值域 / live |
|---:|---:|---|---|---|---|---|
| **0x00** | `0x4_15C893D8` | u32 | 「main 已产出」旗标（切备用式） | `0x38891C` 置 1；`0x389BB0` 区 | `0x3830D0`（ldr S+0 → 0x3837FC）；`0x389870` | 0/1 |
| **0x04** | `0x4_15C893DC` | u32 | 未钳目标 | `0x388984` | — | — |
| **0x10** | `0x4_15C893E8` | u8 | hold 标志 | `0x38890C` 区 | `0x388938`；`0x3834B4`；`0x3890F4` | 0/1 |
| 0x12 / 0x14 | `0x4_15C893EA/EC` | u16/u16 | 上次 main 的 word 低/高 | `0x38894C/54/58` | — | — |
| **0x1C** | `0x4_15C893F4` | u32 | **cmd 选择** | `0x3893FC←0x382FF0(P)`；`0x384020(S)`（W5C04 bits8..11）；`0x383A58` 清 | `0x3830A0`（0x383108、0x383B1C） | 0/1/2/3；live=0 |
| **0x20** | `0x4_15C893F8` | u32 | `0x383070()` 结果 / `0x384020` 覆盖 | `0x389404`；`0x384020` | `0x3839C8` 门 | 0/1 |
| **0x24** | `0x4_15C893FC` | u32 | **drive mode** | `0x3833D4`/`0x38363C`(=2)；`0x383D64`（W5C04 bit4：0→2、1→0）；`0x384020` | `0x383AB0`(==2)、`0x3839C0`(==0)、`0x38345C`(==1) | 0/1/2 |
| **0x28** | `0x4_15C89400` | u32 | 方向 / 限位旗标 | `0x383480`=1；`0x383CDC`=3（>AC）；`0x383D2C`=2（<A8）；`0x383438`/`0x383794` 清 | `0x382CF0`（S+28∈{2,3} 判 S+DB） | 0..3 |
| **0x2C** | `0x4_15C89404` | u32 | T（D0 快照） | `0x3830E0` | `0x38355C`（x28 用）、`0x383108` | ≈D0 |
| **0x30** | `0x4_15C89408` | i32 | **main：s16；S+0==0：10·res/BC** | `0x383824`（备式）/ `0x3830F8`（主式） | `0x383324`（≠0 分支）、`0x38359C`（abs(S30)≤20） | live 121/111/126/140/164/72（s16scale2）；570（w28 轮） |
| **0x34** | `0x4_15C8940C` | i32 | **main：0.9·s16；S+0==0：10·res/P_6A** | `0x383840`（sdiv(P_A8·s16,P_68)）/ `0x383104` | `0x3831A8`（abs）、`0x383384`（≥abs(S3C)） | live = 108/99/113/126/147/64 |
| **0x38** | `0x4_15C89410` | u32 | 中间目标 `D0+x28` | `0x3831A4` | `0x383108`→w23 | — |
| **0x3C** | `0x4_15C89414` | i32 | **本拍镜位步长** | `0x3836B8`（常规）; `0x38339C`（棘轮=`S34`）; `0x3835E0`; `0x383750`; `0x383288`（F3 支 S40=100） | `0x383384`；`0x383B54`；`0x383A18/24` | live 141..171；s16=−15 时第1拍 141..155 → 棘轮 −13 |
| **0x40** | `0x4_15C89418` | u32 | **g（步长增益 %）** | `0x383684`（`max(min(·,40),7)`；F3 支可=100） | `0x383688`（S3C 用） | live 25..32（s16scale2）；12（w28）；7 下限 |
| **0x44** | `0x4_15C8941C` | u32 | 时间步长因子 | — | — | 旧文 |
| **0x48** | `0x4_15C89420` | u32 | `sign(res)` ±1 | `0x383320` | `0x383B38`（ctx+0）；`0x383464`（clamp 方向）；`0x383D84` | ±1 |
| **0x49** | `0x4_15C89421` | u8 | 到位 latch | `0x38341C` 置 1；`0x383764`（常规每拍）/ `0x383788` 清 | `0x383464`（≠0 跳过 clamp）；`0x3834C8` 区 | 0/1 |
| **0x4C** | `0x4_15C89424` | u32 | **连续 F2 到位计数（S4C）** | `0x383428`++；清：`0x383764`、`0x383788`、`0x388070`、`0x38A1B8` | `0x389324`（≥ S+8C=5） | 0..5；live 0（s16scale2 全 502 拍） |
| **0x50** | `0x4_15C89428` | u32 | 速度量 `abs(S+3C)·S+C8` | `0x3835F8` / `0x383D64` | `0x3834D8`（与 w27/w28 比） | — |
| **0x54** | `0x4_15C8942C` | u32 | 上一拍步长（`=S+3C`） | `0x383B54` | `0x383A18`（G3 变号比） | — |
| **0x58** | `0x4_15C89430` | u32 | 变号/停驱动锁 | `0x383A2C` 置 1；`0x383794` 清；re-arm 清 | `0x383A10` / `0x383A38`（G3） | 0/1 |
| **0xBF** | `0x4_15C89497` | u8 | **BF（代际，0x10..0x17）** | `0x38A2B0`（`=0x10+EC`） | `0x388F60`（≠P+0x74）；`0x38A160`→P+0x74 | 0x10..0x17；live 0x11–0x14 |
| **0xEC** | `0x4_15C894C4` | u8 | **EC（3-bit 代数）** | `0x38A2A8`（唯一；`EC=(EC+1)&7`） | `0x38A2A8` 读旧值；`0x38A2AC` 加 0x10→BF | 0..7；live 00:29 6→7→0→1、00:31 1→2→3→4 |
| **0xB4** | `0x4_15C8948C` | u8 | **B4（re-arm 请求）** | `0x38A274`=1；`0x389AFC` 清 0 | `0x388F60`（==0→0）；`0x3891A4` | 0/1；00:31=1 锁死 |
| **0xB5** | `0x4_15C8948D` | u8 | **B5（跳过 re-arm 复位）** | `0x387C8C`（入参）；`0x389C60` / `0x389E4C` 清 0 | `0x38A130`、`0x38A180`（`==0` 才 `bl 0x387C70`） | 0/1；只门控 0x387C70，不挡 BF++ |
| **0xB8** | `0x4_15C89490` | u32 | **模式行号（B8）** | `0x389484`（=w0：1 / 5 / 0） | `0x3839AC`（∈{4,5,6}）、`0x383A..`、0x384110 侧 | 0..7；live 60p = 1 |
| **0xBC** | `0x4_15C89494` | u16 | 分母（BC） | — | F2 门②；`0x38925C` | **52** |
| **0xC0** | `0x4_15C89498` | u64 | **R = 当前 record 槽指针** | `0x389544` / `0x38A068` ← `0x37DE40(Punit[0])` | `0x381D90`（`0x3883F8`）；fill/commit | `0x1_0FD61E18+slot*0x96B8` |
| **0xC8** | `0x4_15C894A0` | u32 | 速度换算 | — | `0x3835F8` 等 | **60** |
| 0x54.. / 0x5C / 0x60 / 0x28 | — | — | 见 F3 表（`S+5C` 保持计时、`S+60` 阈值） | — | — | — |

> **`S+0x6F`** 不在本表：它是 `S+0x6C` 与 `S+0x70` 之间的填充；报告未定位。**`S+0xD9C`** 不存在（S 区 ~0xE0 B）；`D+0x9C` 也未在报告中定位——**gate 子码是 `S+0x9C`**。

### 3.2 D 字段表（D = `0x1_15C89050`，PA `0x4_15C89050`；每 Y1 由 `0x385CE0` 重建）

| 偏移 | PA | 量 | 语义 | 谁写（file） | 谁读（file） | 值域 / live |
|---:|---:|---|---|---|---|---|
| **0x44** | `0x4_15C89094` | u8 | 进 zone 循环前 count（1=可增补；2=直接 count=2） | `0x385FF4` | 重建内 | 1/2 |
| **0x45..0x48** | `0x4_15C89095` | 4×u8 | **zone0 rect**（b0=col0, b1=row0, b2=宽, b3=高） | `0x385CE0` 内（`0x38603C…`）；`0x37EFA0` 可写 +2/+3 | `0x380560`(x2)、`0x388100`（中心格）、`0x378..` | live（s16scale2）`D45=0x04050914` → (20,9,5,4) |
| **0x49..0x4C** | `0x4_15C89099` | 4×u8 | **zone1 rect** | 同上 | 同上 | live `D49=[17,7,11,7]` |
| **0x4E / 0x50** | `0x4_15C8909E` / `0xA0` | u16 | builder 写的 zone 中心/派生（`0x386244/254`，x21=D+0x4E） | `0x385CE0` | `0x381D90` 侧 | ○ 未解 |
| **0x56** | `0x4_15C890A6` | u8 | 循环后 **zone 数** | `0x386420` | `0x388100`；`0x381D90` zone 循环；`0x3824F4` | **1 或 2**（永远不会 3） |
| **0x58** | `0x4_15C890A8` | u32 | **shape** | `0x385DE0–0x385F9C` 4 级分派（AFZ+8 & lens+B0） | `0x388100`；`0x381D90`（mode 路） | {0,1,2,3,4,5..0xF,0xFF}；live 疑=1（`D58=1` 2200/2200）；旧轮有 2/4/7 |
| **0x5C** | `0x4_15C890AC` | 4B | **中心窗结构**（`{cx,cy,idx}` 类；`x4=x20+0x5c` 传入 `0x380FB0`） | `0x381D90` 读/传（`0x38211C`） | `0x380FB0` / `0x37EFA0` | — |
| **0x368** | `0x4_15C893B8` | u8 | D+0x56 副本 | `0x386420` 区 | — | =D+0x56 |
| **0x36E** | `0x4_15C893BE` | u8 | **zone0 已增补 flag** | `0x385F0C` 清 0；`0x386880` 写 `[D+count+0x36e]`（count≥1 → 写不到 0x36e） | `0x381F34–38`（`ldrb [D+zone+0x36e]`） | **恒 0**（⇒ zone0 恒 mode2） |
| **0x36F** | `0x4_15C893BF` | u8 | **zone1 已增补 flag** | `0x386880` 置 1（增补块 `0x386828–0x386890`）；`0x385F1C` 清 | 同上（zone=1） | 0/1；只有 `D58∈{0,2,3}` 的增补帧可为 1；D58=1 → 静态预测 0 |
| 0x3C..0x43 | `0x4_15C8908C` | 2×4B | 每 zone **center struct** `{u8 cx,cy; u16 idx}` | builder `0x386238/23C/24C`（→D+0x3D/3E/3C） | `0x381FA4–FBC`（→`D+0x3C+4z`） | 例：s16scale2 (22,10,432) |
| 0x9C | `0x4_15C890EC` | — | **未定位**（gate 子码在 `S+0x9C`，别混） | — | — | ○ |
| 0x6F | `0x4_15C890BF` | — | **未定位**；本轮盲扫 AF 带（`0x374000–0x38B000`）**无 `#0x6f]` 指令**，报告也无命中 | — | — | ○（若确指它，需另立项读码） |

**shape 分派（`0x385DE0–0x385F9C`，ZAUG §1.7）**：`D58=1`（`AFZ+8&0xfff==0 ∧ lens+B0==0x11`）→ `0x386CDC` **克隆放大**（count 1→2、zone1 宽高 ≈2×、`0x385F04` 清两 flag ⇒ 两 zone 都 mode2）；`D58∈{2,3,0}` → 增补块（`0x386828`，÷3 克隆、置 `D+0x36f=1`、count→2）；`shape=1` **永不增补**；`shape 0xFF` 等其它分支见 ZAUG §1.7。
**增补触发四条件（`0x3863F0–0x386404` + `0x386828` + `0x386d5C`）**：① `w13≠0`（zone 有效）② `D[zone+0x36e]==0` ③ `count==1` ④ `shape∈{0,2,3,4}`。

### 3.3 P 字段表（P_cur=`0x1_0FDF8998` PA `0x4_0FDF8998`；P_obj=`P_cur−0x61D0` PA `0x4_0FDF27C8`）

| 偏移(P) | PA | 量 | 语义 | 谁写（file） | 谁读（file） | 值域 / live |
|---:|---:|---|---|---|---|---|
| **0x58** | `0x4_0FDF89F0` | u8 | **P mode**（0/1/2/3） | snapshot（0x37DC50 从 PD_CTX 拷） | `0x37DF60`（`0x37DFB0`） | live mode=2（60p s16scale2 502/502） |
| **0x60** | `0x4_0FDF89F8` | u32 | **P_60**（mode1 的除数/标定） | snapshot | `0x37DF60`（`0x37DFDC–0x37E02C`；==0 → return T） | ○ 未读 |
| **0x74** | `0x4_0FDF8A0C` | u8 | **P+0x74 = P prep 时抄的 S+BF**（代际） | `0x37D9E0`（arr2 路，`0x37DA08`）/ `0x37DA40`（P_cur 路，`0x37DB04`）；均 `bl 0x38A160` 后写 | `0x388F60`（`BF==P+0x74?`） | 0x10..0x17；跨 event 追平有延迟 |
| **0x88** | `0x4_0FDF8A20` | u16 | 焦距类 u16（外推值） | snapshot / `0x37D5C0` | `0x3892C4`、`0x37CFDC`、`0x383108/534/98C` | 典型 850=85.0mm |
| **0x8A** | `0x4_0FDF8A22` | u16 | 焦距类（新值） | snapshot | `0x37DF60`（mode2 表 A 轴 `0x78ED00`）；`0x383534` | 850 |
| **0x8C** | `0x4_0FDF8A24` | u16 | 焦距类（新值/旧值） | snapshot | 三值相等门（`0x38398C`） | 850 |
| **0x93** | `0x4_0FDF8A2B` | u8 | fill 支路选择位（`0x37D82C–38`：`s16(...) > 0x4D5`） | `0x37D5C0` / `0x37DA40` | `0x37C714` | 0/1；○ live |
| **0x94** | `0x4_0FDF8A2C` | u8 | fill 跨槽平均支路（**死**） | 两 builder 无条件写 0（`0x37D840`/`0x37DB44`） | `0x37C6C8` | **恒 0**（静态） |
| **0x95** | `0x4_0FDF8A2D` | u8 | fill 捷径 bit OR | builder `0x37D850–60` | `0x37C71C` | 0/1 |
| **0xAC** | `0x4_0FDF8A44` | u32 | **src8（request/snapshot 序号；commit dedup 键）** | `0x37DC9C–A0`（`u32[PD_CTX slot+8]`） | `0x37DCE4/E8`、`0x37DD78`（`*0x1_0FA3B424`） | 例 0x153=339（pd4） |
| **0xB0** | `0x4_0FDF8A48` | u32 | **recval0**（block0 head；`0x37BD40` 算：bit2?0:desc10[S+A0][+4]） | `0x379B58`（stage 冷路径）/ `0x37DC50` memcpy | `0x389438`（A4）；`0x37C7xx`（fill x27=P+0xB0） | 0 或 4（WCA6=0）；00:31 live=4 → A4=1 |
| **0x6C** | `0x4_0FDF8A04` | u32 | **key**（slot 查找用） | snapshot（←cam+0xCC0） | `0x37DE40`（`slot+4==key`） | 例 last 0x9A1 |
| **0xC0** | `0x4_0FDF8A58` | i16[779] | **block0 s16 表**（face0；= block0+0x10） | stage B `0x37AAE4–0x37AB80` | fill `0x37CA04`（`ldrsh`） | 0x7FFF=invalid；live 440/570/706/…；30p 未读 |
| **0x191C** | `0x4_0FDFA2B4` | u32 | **block1 head（recval1=2）+ ROI**（`+5..+8`=col0,row0,W,H） | stage A/B；snapshot | `0x37DD84–A0`（ROI 源）；block1 s16 基址=`P+0x192C`（`0x4_0FDFA2C4`） | ROI 两 face 共用；`+5..8` 来自 block1 |
| 0x7C/0x80/0x84 | `0x4_0FDF8A14/18/1C` | u32 | **anchors**（T 插值三点） | snapshot（←ctx+0x38） | `0x37C4BC–0x37C510` | 典型都= D0 附近 |
| 0xC | `0x4_0FDF89A4` | u32[19] | row code 表（T 插值 `rc`） | snapshot | `0x37C4BC–0x37C510` | — |
| 0x68 / 0x6A | `0x4_0FDF8A00` / `0x4_0FDF8A02` | u16 | **P_68=200 / P_6A=58** | snapshot | K 计算；`S+34` 主式 (`P_6A`) | 200 / 58 |
| 0xA8 | `0x4_0FDF8A40` | u16 | **P_A8=180**（F×100） | snapshot（←arg0） | C=floor(P_A8·65536/10)；0x383830 `S+34=sdiv(P_A8·s16,P_68)`；`0x37DF60` | 180 |
| 0x3188 | `0x4_0FDFBB20` | u8[779] | **覆盖图**（41×19） | — | `0x388100`（中心格） | live 0x01010101→0 等 |
| 0x3498+4r | `0x4_0FDFBE30+4r` | u32[19] | mode2 的 **rowOff 缓存**（commit 清零 0x4C B） | `0x78E830` 回写 | `0x37E030–A4` | 只有 mode2 走 |
| **0x1_0FDFBE30** | `0x4_0FDFBE30` | arr2 | 8 槽 P 快照环（stride 0x3498） | `0x37D5C0` push | `0x37DA40` 等 | — |

**block 布局（block0=`P+0xB0` PA `0x4_0FDF8A48`；block1=`P+0x191C` PA `0x4_0FDFA2B4`；stride 0x186C）**

| 偏移(block) | block0 PA | block1 PA | 量 | 语义 |
|---:|---:|---:|---|---|
| `+0x00` | `0x4_0FDF8A48` | `0x4_0FDFA2B4` | u32 | recval0 / recval1（0/4；2）；fill 的 `x27` 取它 |
| `+0x05..08` | `0x4_0FDF8A4D` | `0x4_0FDFA2B9` | 4×u8 | block ROI（`block+5..8`） |
| **`+0x10`** | `0x4_0FDF8A58` | `0x4_0FDFA2C4` | **i16[779]** | **s16 表**（`idx=row*41+col`）；0x7FFF=invalid |
| **`+0x628`** | `0x4_0FDF9070` | `0x4_0FDFA8DC` | **u32[779]** | **格状态**：0/1/2 好档、3 invalid；候选中心预筛 `≤1`；LUT `{4,2,1,0}` |
| **`+0x1254`** | `0x4_0FDF9C9C` | `0x4_0FDFB508` | **u8[779]** | **4-bit phase-valid 位表**（5×3 popcount 预筛） |
| `+0x30B8`? | `R+0x30B8` | — | — | 注意：**`0x30B8` 是 record 表2（R+0x30B8），不是 block 偏移**；block1 起点是 `P+0x191C`（`+0x186C`） |

### 3.4 R 记录表（16 槽环；`R = [S+0xC0] = 0x1_0FD61E18 + slot*0x96B8`，PA R0 `0x4_0FD61E18`）

| 偏移(R) | PA(slot0) | 量 | 语义 | 谁写（file） | 谁读（file） | 值域 / live |
|---:|---:|---|---|---|---|---|
| **0x00** | `0x4_0FD61E18` | u8 | **槽 valid（byte0）** | push `0x37D930`=0；commit `0x37DDF8`=1 | `0x37DE40`（!=0 返回槽） | 0/1 |
| **0x04** | `0x4_0FD61E1C` | u32 | **key**（=P+0x6C） | commit | `0x37DE40` 比 `slot+4==P+0x6C` | — |
| **0x08** | `0x4_0FD61E20` | 779×16B | **候选 record 表1**（block0/表1 路径） | fill `0x37C400` | `0x380560` / `0x381D90`（R+8+0x30B0·arg10） | 每记录见下 |
| **0x30B8** | `0x4_0FD64ED0` | 779×16B | **候选 record 表2**（block1/表2 路径） | fill `0x37C400` | 同上 | — |
| **0x6168..6B** | `0x4_0FD67F80` | 4×u8 | **ROI**（col0,row0,W,H；←`P+0x191C+5..8`，block1） | commit `0x37DD80–A0` | fill 主循环 | 例 `D45=(20,9,5,4)` 的 ROI 来源；**只有 block1 一份** |
| **0x616C** | `0x4_0FD67F84` | u32[19] | **T[19]**（T[row]） | fill `0x37C4BC–0x37C510`（commit 时 ROI 行） | fill base；`0x37DF60`（`0x37E0D0`） | `T≈D0±2`（◆ 残差） |
| **0x61B8** | `0x4_0FD67FD0` | u32 | **K=340787** | fill `0x37C520–0x37C5A8` | fill base；`0x384110` T6/T8 | 340787 |
| **0x61BC** | `0x4_0FD67FD4` | u32 | w4（混合系数；live 0x10000） | fill `0x37C710` | fill 混合判定 | 0x10000 |
| **0x61C0** | `0x4_0FD67FD8` | u32 | dead store（S 的 w0） | `0x37C750` 唯一写点 | **无读** | dead |
| **0x61C4** | `0x4_0FD67FDC` | u32 | **w0 = (W5C20·q)>>5 = 78** | fill `0x37C5xx` | fill score | 78 |
| **0x61C8** | `0x4_0FD67FE0` | u32 | **s8 = scale = (2^31+39)/78 = 27531842** | fill | fill score；trim（`0x37FCD0`） | 27531842 |
| **0x61CC** | `0x4_0FD67FE4` | u32 | **anchor = u32[ctx+0x38]**（commit 时镜位） | commit `0x37DDB4` | fill score `base−anchor` | ≈D0；live 40000 级 |
| **0x61D0** | `0x4_0FD67FE8` | 0x3498 B | **P_obj 快照**（= P 的副本） | commit `memcpy` | 之后所有 `P_obj` 读 | — |
| **0x9668** | `0x4_0FD6B480` | u32[19] | **rowOff[19]**（mode2 缓存） | commit `0x37DDC4–F0` 清 0x4C B；`0x78E830` 回写 | mode2 `0x37E030–A4` | — |
| 0x21C8/0x21CC | — | — | 等价 `R+0x61C8/0x61CC`（`x25=R+0x4000` 时 `x25+0x21C8`） | — | trim | — |

**每条 record（16 B）**（`R+8 + 16·idx`；idx=row*41+col；**表1/表2 同构**）

| 条内偏移 | 量 | 语义 | 谁写 | 值域 |
|---:|---|---|---|---|
| `+0` | u8 | col | fill（循环 col） | 0..40 |
| `+1` | u8 | row | fill（循环 row） | 0..18 |
| `+2` | u8 | idx（=row*41+col） | fill | 0..778 |
| **`+4`** | u32 | **base = T[row] + round(K·s16/65536)** | fill `0x37C97C–0x37C9B4` | 0xFF800000=s16 invalid；live 42000–45000 |
| `+8` | u32 | ret（`0x37DF60` 前存 base 用；写同 base） | fill | — |
| **`+0xC`** | u16 | **score**（clamp 0..60） | fill `0x37C9B8–0x37C9E8` | 0..60；**0x00FF=未 fill** |
| `+0xE` | u16 | score 高字（=同值） | fill | — |

### 3.5 W（EEP 阴影）字段表（W=`0x1_0F870000` PA `0x4_0F870000`；`W+0x4000` 起为 EEP 参数副本）

| 偏移 | PA | 量 | 语义 / 用途 | 值（V27 静态） | 读/写 |
|---:|---:|---|---|---|---|
| **0x5C02 / 5C03** | `0x4_0F875C02/03` | u8×2 | **`ctx+0x818[1]`**：bit2=半分桶；bit6=默认支强制 0x37F420；bit7=新候选 scan；bit4=F 门旁路；bit3=0x380FB0 alt 路 | live `0,0` | 启动时 EEP 带入；app 无 store |
| **0x5C04** | `0x4_0F875C04` | u16 | `0x384020` 覆盖 `S+1C`：bit8→0、9→1、10→2、11→3；bit4 → F2 命中后 `S+24=0` 还是 2 | live 0（60p） | `0x384020`；`0x383D64` |
| **0x5C20** | `0x4_0F875C20` | u16 | **w0 的乘数**：`w0=(W5C20·q)>>5` | **48** | fill |
| **0x5C24** | `0x4_0F875C24` | u16 | **W24=20**：F2 门①（`abs(S+30)≤20`）；`2·BC·W24/10=208`；T6=(2·W24·K)>>16 | **20** | 0x38359C、0x383358、0x384110 |
| **0x5C28** | `0x4_0F875C28` | u16 | `0x326D70` 第三参（cmd9 重算；低字节 0x32=50） | **12850** | `0x38A670`→`0x326D70` |
| **0x5C2A** | `0x4_0F875C2A` | u16 | s98=5 的 hold 超时（`ctx+6EC−S+D4 > 2000`→s98=6） | **2000** | `0x389B80` |
| **0x5C34** | `0x4_0F875C34` | u16 | **W34=80**：`x28=round(W34·(B0−S+2C)/100)` | **80** | `0x38355C` |
| **0x5C4F/5C55** | `0x4_0F875C4F/55` | u8 | **v6 门限 =1**（`w9=1`；`v6≤w9` 过） | **1** | PBLM `0x714B6C` 区 |
| **0x5C50/5C56** | `0x4_0F875C50/56` | u16 | **G3 门限 =150**（`w16>150`） | **150** | PBLM G3 |
| **0x5C66** | `0x4_0F875C66` | u16 | **w28=32**（w3 邻差阈值） | **32**；w28 轮 64 | `0x37A720` |
| **0x5C80 / 5C82** | `0x4_0F875C80/82` | u16 | 5×3 窗尺寸（`w1=5, w2=3`） | **5 / 3** | `0x380C18/1C` |
| **0x5C84** | `0x4_0F875C84` | u16 | 无 retry 时的阈值（`x26==0` 路） | — | `0x380DE8–DFC` |
| **0x5C86** | `0x4_0F875C86` | u16 | **popcount 阈值**：`((W5C86<<6)·(4·hw·hh)+0x8000)>>16` = 0.25·hw·hh (5×3→4) | **64** | `0x380C34–44` |
| **0x5C88 / 5C8A** | `0x4_0F875C88/8A` | u16 | retry：`pass_cnt` 上限 1 / `fail_cnt` 上限 3 | **1 / 3** | `0x380E88–9C` / `0x380E20–34` |
| **0x5C8C** | `0x4_0F875C8C` | u16 | **s16 门** `abs(s16)<W5C8C·(block+0+1)` = 50·(recval0+1) | **50** | `0x380D24–34` |
| **0x5C9C** | `0x4_0F875C9C` | u16 | 支(i) 门限 `[sp+0x98] > 500`（`[sp+0x98]=floor(64/d0)`） | **500** | `0x37A6D8–FC` |
| **0x5CA6** | `0x4_0F875CA6` | u16 | A4 取法：0→`P+0xB0!=0`；≠0→desc10 | live 0（静态） | `0x389434` |
| **0x5CA8** | `0x4_0F875CA8` | u16 | fill 混合系数（w4=`<<6`，0→0x10000） | **0**（live） | `0x37C6F0–710` |
| 0x5C06 | `0x4_0F875C06` | u16 | `0x389BB8` 可选覆盖 S+B0 | — | `0x389BB8` |
| 0x5C2C/5C2D | — | — | s98=5 hold 比较阈值（`0x38925C`） | — | 0x38925C |
| **0x5C22** | — | u16 | `0x38AA80` 二 F 门（`ctx+6F0==2`） | **800** | `0x326D70@0x326E48`（○ live） |
| **0x5C26 / 5C7E / 5C40** | — | u16 | F 门门限：800(F8.0) / 1800(F18.0) / 1800 | **800 / 1800 / 1800** | `0x374450`（F 门） |
| 0x5C8E | `0x4_0F875C8E` | u16 | （保留/其它） | 2 | — |

### 3.6 ctx / cam / ST / out 关键字段

| 对象 + 偏移 | PA | 量 | 语义 | 写 / 读（file） | 值域 / live |
|---|---:|---|---|---|---|
| `ctx+0x560` | `0x4_15C0C740` | u8 | **cmd** | 写 `0x383B40`=9、`0x383E1C`=10、`0x383EAC`=11、`0x383BF0`=7；读 `0x364350` | 9 (cmd9) / 0xA / 0xB / 7 |
| `ctx+0x57C` | `0x4_15C0C75C` | u32 | **cmd9 目标** | 写 `0x383B30`；读 `0x364350`、`0x38A6F4` | 例 42081 / 41906 |
| `ctx+0x580` | `0x4_15C0C760` | u32 | 目标副本（`0x3834C4` 写） | `0x3834C4` | — |
| `ctx+0x0` | `0x4_15C0C1E0` | i32 | sign | `0x383B38` | ±1 |
| `ctx+0xC` | `0x4_15C0C1EC` | u32 | 速度 | `0x37E0D0` 区 | — |
| `ctx+0x38` | `0x4_15C0C218` | u32 | **镜位（=anchor 源）** | ←`0x376F60`；读 `0x37DCB0`、commit | = D0 |
| `ctx+0x6F0` | `0x4_15C0C8D0` | u32 | 模式（1=idle preview / 2=loop） | — | live 2（录窗）；preview 2 / 1 两种 |
| `ctx+0x6FB` | `0x4_15C0C8DB` | u8 | 位域（bit1 等） | — | bit1=0 live |
| `ctx+0x6FE` | `0x4_15C0C8DE` | u8 | gate 分派用 | — | — |
| `ctx+0x818` | `0x4_15C0C9F8` | u64 | → `0x1_0F875C02`（W02） | `0x357B58` 登记 | live 指针 |
| `ctx+0x6EC` | `0x4_15C0C8CC` | u32 | tick | — | — |
| `cam+0x17E4` | `0x4_172BDBC4` | u32 | **eSM** | `0x939A10/0x939B20` | 46 预览 / 42 录制 / 34 30p |
| `cam+0xB94` | `0x4_172BCF74` | u32 | **镜位** | `0x7B12E4` / `0x7B46EC` | = D0 源 |
| `cam+0xAA0` | `0x4_172BCE80` | u32 | gate 分派（==8） | — | live 5 |
| `cam+0xD54` | `0x4_172BD134` | u32 | **G2 门**（≠0 → 清 S4C） | 写者不在 app | — |
| `cam+0xD64` | `0x4_172BD144` | u32 | qualify 的 cam 支 | — | 多数 0 |
| `cam+0x14F8` | `0x4_172BD8D8` | u32 | `==0x102` → `S+1C=1` | — | — |
| `cam+0x1778` | `0x4_172BDB58` | ptr | → `+0x28` → `+0x17`（`0x83C110`） | — | 0 |
| `cam+0x2F4F` | `0x4_172BF32F` | u8 | bit2 → recval0=0 | — | — |
| `cam+0xCC0/0xCC4` | — | — | key 源 / desc8 索引 | — | — |
| `ST+0x0` | `0x4_15C88FE8` | u32 | **state 0..8** | `0x3843B0` | live ○ |
| `ST+0x4` | `0x4_15C88FEC` | u32 | 当前输出目标 | state 机 | — |
| `ST+0x8` | `0x4_15C88FF0` | u32 | best | state 机 | — |
| `ST+0x1c` | `0x4_15C89004` | u32 | 扫描计数（到 `req+0x30=R`） | `0x3845B4–D0` | — |
| `ST+0x1e` | `0x4_15C89006` | u32 | state8 稳定计数（到 `req+0x32`） | `0x384960–6C` | — |
| `ST+0x20/24/28` | `0x4_15C89008/0C/10` | u32 | mean count / sum / mean | `0x384A20–5C` | — |
| `ST+0x30/0x34` | `0x4_15C89018/1C` | u32 | saved state / D0@state5 | `0x384A70–88` | — |
| `ST+0x38` | `0x4_15C89020` | u32 | 上一拍 P | — | — |
| **out+0x80** | (栈) | u32 | 选中总码 | `0x3825D0` | 0..6 |
| **out+0x84/85/86** | — | u8 | w1 子码 / **pass** / **zone** | `0x3825CC/C4/C0` | pass∈{0,1}、zone∈{0,1} |
| out+0x74 | — | u32 | 阈值 45·BC=2340 | `0x382230–58` | live 2340/2295 |
| out+0x7C | — | u32 | BC=52 | — | 52 |
| out+0x7E / 7F | — | u8 | zone0/zone1 的 pass 位 | `0x3822A0–2BC`/`0x3826E0–73C` | live 1/1 |
| out+0x78 | — | u32 | D0 | — | — |

> **地址小贴士**：`ctx+0x560` 的 PA=`0x4_15C0C740`、`ctx+0x57C`=`0x4_15C0C75C`、`cam+0x17E4`=`0x4_172BDBC4`、`cam+0xD54`=`0x4_172BD134`、`cam+D64`=`0x4_172BD144`；`ST+0`=`0x4_15C88FE8`。旧报告中的 `0x1_15C0C760`（ctx+0x580）等可直接用本表基址换算。

---

## 4. 常量 / 阈值表

| 常量 / 阈值 | 值 | 出处（file→PA / EEP / 字段） | 用在哪 / 判据 |
|---|---:|---|---|
| **area** | **15**（5×3） | `W+0x5C80=5`、`W+0x5C82=3`（`0x4_0F875C80/82`）；`hw·hh` | 5×3 面积门（`0x3810D4`） |
| **2×area** | **30** | imm（`0x381114`→`0x38172C`，PA `0x4_1CDB7114`/`0x4_1CDB772C`） | found=0 且 u32 LUT sum ≥30 → **code0** |
| **0.533×area** | **8** | imm（`0x381124–0x381134`，PA `0x4_1CDB7124/134`）；`floor(0.533·15)=7.995→8` | sum≥8 → code1；9×5≥8 → code3 |
| LUT（u32→权重） | **{4,2,1,0}** | `0x37EF90`（PA `0x4_1CDB4F90`）；也用于面积和 | u32 0→4、1→2、2→1、3→0；桶和 w10 同用 |
| **u32 档门** | **199 / 159** | `0x37AB6C cmp w6,#0xc7`（PA `0x4_1CDB0B6C`）；`0x37AB94 #0x9f` | `w6>199→0`、`159<w6≤199→1`、`≤159→2`、invalid→3（**0 最好**） |
| **w0** | **78** | `R+0x61C4`（PA `0x4_0FD67FDC`）；`w0=(W5C20·q)>>5`；`W5C20=48`（`0x4_0F875C20`） | fill score 分母；`（48·52)>>5=78` |
| **q** | **52** | `(P_A8·P_6A+P_68/2)/P_68 = (180·58+100)/200`；`P_A8=180`、`P_6A=58`、`P_68=200` | 算 K 与 w0 |
| **K** | **340787** | `R+0x61B8`（PA `0x4_0FD67FD0`）；`((q<<16)+5)/10` | `base=T[row]+((K·s16+0x8000)>>16)`；T6/T8 |
| **scale=s8** | **27531842** | `R+0x61C8`（PA `0x4_0FD67FE0`）；`(2^31+39)/78` | `score=clamp(((base−anchor+31·78)·scale)>>31,0,60)` |
| **score 式** | `31 + (base−anchor)/78` | `0x37C9B8–0x37C9E8`（PA `0x4_1CDB29B8`）；31=imm | 1 分 ≈ 15.0 个 s16 单位；score 60 ⇔ s16≳+435；score 30 ⇔ s16≈−15 |
| score clamp | **0..60** | `0x37C9D0–DC`（PA `0x4_1CDB29D0`） | 60 是平台（桶 59 里 s16≥+435 全挤一起） |
| **C** | **0x120000 = 1,179,648** | `0x379DA4`（PA `0x4_1CDAFDA4`）；`floor(P_A8·65536/10)` | `t1=2304·A`；`s16` 的 C 系数 |
| **×10** | **10** | `0x37AB44`（PA `0x4_1CDB0B44`）`mov w3,#0xa`（`43 01 80 52`） | s16 分子 ×10；改 `#1`=`23 00 80 52` → 全局 /10（诊断旋钮） |
| **S1 基准** | **0x100000** | `0x379D14`（`lsl w3,w3,#0x10`）→ `0x379D2C asr #6`；PA `0x4_1CDAFD14/D2C` | `S1=0x100000−16384·(hdr_b−hdr_a)/m`（**修正旧 0x40000**） |
| **S2** | **0x17C290 = 1,557,136** | `0x379D40`（PA `0x4_1CDAFD40`）`S2=m·0x17C290`，m=(recval0&0xff)+1 | s16 定标 |
| **w28** | **32** | `W+0x5C66`（`0x4_0F875C66`）；w28 轮 64 | w3 计数邻差阈值（不是 s16 直接阈值） |
| A·d0 | **≈180**（沿用旧标定）；A 未读、d0 未读 | A=`0x78F6E0` 23×11 表；d0=0.7X(col,row)+0.3X(22,10) | s16 的分母 |
| **A8 / AC** | **9822 / 42081** | `S+0xA8`（PA `0x4_15C89480`）/ `S+0xAC`（`0x4_15C89484`） | 焦程界；clamp（`0x383CDC`/`0x383D2C`）；base 域检查（`0x37DF74/8C`） |
| **±9 限位带** | **9** | imm（`0x382E08–0x382E30`，PA `0x4_1CDB8E08–30`） | `abs(D0−AC)≤9`→S+D9；`abs(D0−A8)≤9`→S+DA；`S+28∈{2,3}`+端点→`S+DB=1` |
| **BC** | **52** | `S+0xBC`（PA `0x4_15C89494`）；u16 | F2 门②；`5·BC=260`（近支）；`2·BC·W24/10=208` |
| **W24** | **20** | `W+0x5C24`（`0x4_0F875C24`） | `abs(S+30)≤20`（F2 门①）；T6；208；`S+24` 分派 |
| **208** | `2·BC·W24/10` | `0x383358–7C`（PA `0x4_1CDB9358`） | F2 门② `abs(B0−D0)≤208`；T6=((2·W24·K)+0x8000)>>16=208 |
| **W34** | **80** | `W+0x5C34`（`0x4_0F875C34`） | `x28=round(W34·(B0−S+2C)/100)`；`S+38=D0+x28` |
| **S+C8** | **60** | `S+0xC8`（PA `0x4_15C894A0`） | `S+50=abs(S+3C)·60`；B8=1 时 `g0×24/60` |
| **g** | g0 表 {1000,500,300,100} 插值；B8=1→×24/60；`g=max(·,7)`；上限 40（常规） | `0x3831F4–22C`、`0x3837C4–F8`、`0x383678` | `S+40`；`S+3C=round(S+40·x28/100)` |
| **w22** | **16** → bit2=0 → **32**；arg3≠0 → `2·max(16,round(total_w/8))` | `0x37FAE4`、`0x37FB30–38`（PA `0x4_1CDB5B30`） | `0x37FAB0` 合并 run 的加权和阈值 |
| **桶 30** | **0x1e** | `0x37F47C `subs #0x1e`（PA `0x4_1CDB547C`） | `0x37F420` 的 argmin 中心（==score 30 ⇔ s16∈[−15,0)） |
| 桶范围 | 0..60（60 不用）；**score 60→59** | `0x380768`（PA `0x4_1CDB6768`）；`0x380B64` | bit2=0：桶=score；bit2=1：15+(score>>1) |
| **score 门** | **0x3C=60**（`b.hi`：>60 → skip；0x00FF 也是） | `0x3806EC–F4`（PA `0x4_1CDB66EC/66F4`） | skip_score（未 fill=0x00FF） |
| **u32 门** | **1**（`>1` skip） | `0x380708–710`（PA `0x4_1CDB6708/6710`） | skip_u32（候选中心） |
| **s16 门** | **50·(recval0+1)** | `W+0x5C8C=50`（`0x4_0F875C8C`）；`0x380D24–34`（PA `0x4_1CDB6D24`） | main A0=0 → **thr=50**；`abs(s16)<thr` → code0 |
| **popcount 门** | **0.25·hw·hh**；5×3 → **4** | `W+0x5C86=64`；`((W5C86<<6)·(4hw·hh)+0x8000)>>16`；`0x380C34–44` | `score > 4`（严格 >）才 found |
| retry | `W+0x5C88=1` / `W+0x5C8A=3` | `0x4_0F875C88/8A`；`0x380E88–9C` / `0x380E20–34` | `pass_cnt` ≤1、`fail_cnt` ≤3（retry 3B） |
| 0x117 | **279** | `0x3807E4`（PA `0x4_1CDB67E4`） | **仅日志容量界**，不是 accept 上限门 |
| 网格 | 41 列 × 19 行 = **779**；`idx=row*41+col` | 全链 | 41=行跨距；ROI 之外的 idx 不写 |
| 每 Y1 scan | **194 格** = 2 趟 ×(C0+C1)（C0+C1=97） | `0x380560` 站 | 4 calls/Y1；`w27p/Y1` 旧 22× |
| 16 槽 | 16 × **0x96B8** | `0x1_0FD61E18`；`head 0x1_15C8898C` | record 环；push 时 head=(head+1)&15 |
| block stride | **0x186C**（=0xC36×2） | block0=`P+0xB0`、block1=`P+0x191C` | s16 表 779×2=0x616 字节；`C36`=3090? **按字节：0xC36×2=0x186C** |
| 表 stride | **0x30B0 = 779×16** | R+8 / R+0x30B8 | 两张 record 表紧邻 |
| record 大小 | **16 B** | `R+8+16·idx` | 见 §3.4 |
| out 大小 | **4×0x1C**；`out+0x38·pass+0x1C·zone` | `0x388310` `sp+0xA8` | 见 §2.6 |
| **BF** | **0x10+EC**；EC=(EC+1)&7 | `0x38A2A8/A2B0`（PA `0x4_1CDC02A8/02B0`） | BF 0x10..0x17；`P+0x74` 抄 BF |
| **T8 / T6** | T8=`(K·200+0x8000)>>16≈1040`；T6=`(2·W24·K+0x8000)>>16≈208` | `0x384910` / `0x384110` | state8 退出；state5/6 到位 |
| **5·BC** | **260** | `out+0x7C=BC=52` | 段B「近支」门：`abs(t0−t1)<260` |
| 2000 | **2000** | `W+0x5C2A`（`0x4_0F875C2A`） | `ctx+6EC − S+D4 > 2000` → s98=6（A4=1 超时） |
| 500 | **500** | `W+0x5C9C`（`0x4_0F875C9C`） | 支(i) 门 `[sp+0x98] > 500`（d0<0.128） |
| F 门 | **800 / 1800 / 1800** | `W+0x5C26` / `5C7E` / `5C40`；F 表 28 项 | `0x374450`：F 码 > 门限 → 拒；W02.bit4 可旁路 |
| G3 | **150** | `W+0x5C50/56`；`x4[0x10]/[0x18]` | `w16>150` fail |
| v6 | **1** | `W+0x5C4F/55`；`x4[0xC]=1` | `v6==0` 过；`0x714B78 b.ls` 被 NOP 的诊断 |
| w27 | `x4[8]`（f0=0/f1=1） | per-face 配置 | `v12≥w27`；**不是 EEP** |
| 0x5C22 | **800** | `W+0x5C22`（`0x4_0F875C22`） | `0x38AA80` 第二 F 门（`ctx+6F0==2`）○ live |
| 0x5C28 | **12850**（u16；低字节 0x32=50） | `W+0x5C28`（`0x4_0F875C28`） | `0x326D70(ctx+580,ctx+6EC,u8[W5C28],1,1)` |
| **recval0** | 0 或 4（WCA6=0）；`recval1=2` | `P+0xB0` / desc10 | `m=(recval&0xff)+1`；A4=(recval0≠0) |
| **0x00FF** | 255 | fill reset（`0x37C440–470`） | 未 fill 的 score；skip_score |
| **0x7FFF** | 32767 | stage B invalid s16（`0x37A7D8/EC`） | fill skip；base 0xFF800000 |
| **0xFF800000** | 哨兵 | base（`0x37C97C`区）/ S+74 初值 | `0x37DF60` 早退；分数/域检查 |

---

## 5. 「已经打通 / 已验证」与「尚未确定」清单

> ◆=逐指令/直读/纯算术已证；◇=控制流+读数自洽；○=缺 live / 未追死。每条带依据报告代号（§0.2）。

### 5.1 已打通 / 已验证（◆ 可复述）

**A. 上游（供数 → s16）**
1. **eSM→T0→SDM**：eSM46→T0[46]=10→SDM10(h1v3 8-wide 41×19)；eSM42→T0[42]=18→SDM18(h2v2，不产 PD)；30p eSM34→T0[34]=1→SDM1。只有 h1v3 产 PD（`+8E=1`）◆ 静态+旧 live；份额 ◇（V4、FPP）。
2. **PBLM 6 门顺序/计数站/阈值**：range→w27→G3→vA<vE→vC<v10→delta→t→v6；门计数站与 V27 读数（G3 89.6%、v6 9.54% 残差、nb7c 2,537=0.512%）◆（V4、ELEM）。
3. **stage A/B 的五个量与写点**：A/B/C/S1/S2 写点、C=0x120000、S1 公式（0x100000 勘误）、S2=m·0x17C290、w28=32、w3 计数、支(i)/支(ii)、invalid 判据、u32 三档、s16 写点 ◆（S16W、S16M、INVD、P30）。
4. **s16 是 13/0 valid 的源头**：#1 13 格有效 / #2 全 0x7FFF（fill 只 reset 不写）◆（M12、REC）。
5. **`S1=0x100000`（非 0x40000）** 与由此纠正的 30p/60p 量纲结论 ◆（P30 逐指令）。

**B. commit → fill → record**
6. **快照/环槽**：PD_CTX→P→Punit[8]→Punit[0]→`P_cur`；`S+0xC0` 写点=`0x37DE40(Punit[0])`；16 槽 stride 0x96B8；`head` 只在 push 时 +1；init `0x37D310` ◆（SLOT、FCF、FT2）。
7. **commit**：dedup=`P+0xAC`（`*0x1_0FA3B424`）、key=`P+0x6C`、ROI=`P+0x191C+5..8`、anchor=`ctx+0x38`、`memcpy R+0x61D0←P`、byte0=1；同 AC 不重复 commit ◆（FCF、CF2、SLOT）。
8. **fill 全式**：reset 两表 779×16B；T[19] 插值；K/w0/scale；ROI 只 block1；`s16=ldrsh[P+0xC0+2(0xC36·face+idx)]`；0x7FFF skip；base；score；clamp；写 record+4/+8/+0xC/+0xE；表1=`R+8`、表2=`R+0x30B8` ◆（FCF、CF2、S16P、S16M）。
9. **辅助支路本配置下死**：P+0x94 恒 0、W+0x5CA8=0、P+0x93/95 只选 M0/S 同式；`R+0x61C0` dead store；`0x37CE10` 死 ◆/◇（CF2）。
10. **#1/#2 差分 = record 表 fill 态**：`0x3806F4`（score>0x3C）是决定性指令；#1 accept=13/Y1、#2 skip_score=194/Y1、accept=0；u32/几何/scan 数一致（194/Y1）◆（M12、GATE0、S16P）。
11. **录制切换**：录时 eSM42→SDM18→无 product→PBLM 不跑；填表靠 preview 残留 ◆/◇（SYN17 §15、V4）。
12. **slot 4→9 是 mod16 同余，不是 5 次 commit**；commit 不写 head；25 valid 属表1、表2 未读（○）（SLOT）。

**C. Y1 / gate / 资格**
13. **0x389390 骨架**（T[98]、S+84..94、S+1C/S+20、S+D0、w20/w21 清门）◆（FAE F2）。
14. **s98 FSM 主干**：0/1/2→qualify；0→3 非0→2；3→4/5；3→5 **仅 `0x38930C`**（`S4C≥S+8C=5`）；默认支保持（S30 更正）◆（FAE F3、S30）。
15. **qualify 布尔式**（P=0→1、B4=0→0、A4 白名单、cam/D64·C110、BF≠P+0x74）◆（FAE F4、QT）。
16. **A4/A0/recval0 链**：A4=`P_obj+0xB0!=0`（WCA6=0）或 desc10[S+A0]；S+A0 规则；recval0 0/4；**A4=1 只与 s98=0/2 同拍（6 run 零反例）**◆/◇（A4R、SPHASE）。
17. **B4/B5/BF/EC**：BF=0x10+EC；EC=(EC+1)&7；B4 置/清；B5 门控 0x387C70；P+0x74 两写者；`*CD74658` 六写者 ◆（REARM、QT）。
18. **re-arm 路径**：`0x38A200` 两 caller（`0x3342F0` case18 / `0x38EFF8`）、`0x38A180` 清 S4C/S49/S58/S28/S54、`0x38A200` 置 B4=1/EC++/BF++；`*CD74658==4` 跳过 0x38A200 ◆（REARM、CC）。
19. **gate 0x388100** 全逻辑与子码：F 门 0x374450 → S+9C=1/2；zone/覆盖/几何 → 3/4；shape≤1 需两 zone b2/b3 非零；**不读 SDM/eSM** ◆（AE2、ACCEPTANCE）。
20. **A4=1 锁死 00:31**：14.55s 起 A4=1 保持 1909 行、s98=2 自锁；re-arm 清 A4 只活到下一次 0x389390 入口即被重算回 1 ◆（QT、REARM）。

**D. scan / list / pick / out**
21. **0x380560 扫描与两滤**：idx 公式、194 格/Y1=4 calls、`score>0x3C`、`u32>1`、accept 61 桶、`bucket=score`（或 15+(score>>1)）、`w10=LUT[u32]`、popcount 阈值 0.25·hw·hh、`|s16|` 门、retry、code2 复选、alt 路+第二次 0x380560 ◆（FAE F5、S16P、S16S）。
22. **0x37FAB0 合并/flag**（Unicorn）：flag=1 ⇔ 合并留≥1 条；flag=0 ⇔ count==0 → 全桶 fallback；`0x37EDD0`；w22=32；trim 空转；**flag=0 不是 trim** ◆（FLAG）。
23. **0x37F4E0 全分派**（count≤1→entry0；mode 0/1/3/2；bit6/flag；0x37F530 桶和最大；mode3 也是最大和；新候选 caveat）◆（PMST、FLAG、S16P）。
24. **0x37F420**：argmin `|桶号−30|`（并列取后）◆（PMST、FLAG）。
25. **0x380170**：tier 0..1、seed 快路、距离²、tie（base 大 / mode1 反）、shape 边界、flag 参考点 ◆（S16P、S16S）。
26. **out record 布局与段 A/段 B 选择**（+0x86=zone、+0x85=pass、+0x80、+0x84；低 code 胜/平局 zone1；both-main 的 tie-break）◆（OUTR）。
27. **出码表 0..6** 与 S+78 语义（0/1 main、2..6 other）◆（FAE F6/F7、S16P、OUTR）。
28. **`0x37F4E0/0x37F420/0x380170` 的 A1/A2 语义与编码**：A1 `0x37F524 e0053037→2f000014`（仅 count≥2∧mode∉{0,1,3}）；A2 `0x380898 e0eb68b9→40008052`（仅 0x37F4E0 的 mode，不改 0x380954 的 w24；w24 只 mode==1 翻转 tie）◆（PMST、ZAUG、FLAG）。

**E. state / drive / lens**
29. **state 0..8 迁移表、mean 公式、state8 出口条件（B8∈{1,4}）、`0x384110` 到位** ◆（FAE F9、AE2 §5）。
30. **F2 三门**与 `S+30=s16`/`S+34=0.9·s16`/`S+3C`/`S+40` 公式；**第一拍门③失败→`0x38338C` 棘轮**；`0x383418` 的 S+49/S+4C；四个清零点；fast-path 0x383964 只 S+30==0 ◆（S30、PMST、S16S）。
31. **3→5 → s98=5 → w21=0 → 停 CALL**；**state5/mean 不自动** ◆（S30）。
32. **驱动态出口表**（S+1C 0→9/1→10/3→11/其它→7）；commit 站在 `0x383B40`；call 站在 `0x389BE0`；`S+1C=0` 到 0x383B1C 必 commit ◆（FAE F10/F11、CC）。
33. **`0x383CDC`/`0x383D2C` clamp 到 [A8,AC]**；`S+49≠0` 跳过 clamp；`w23` → `ctx+57C`；cmd9→0x364350→cam+A18..A2E→0x79E9D0→lens→0x77CC20→CSIO 静态链 ◆（FAE F10、LT2、V4）。
34. **G1 限位锁**：`S+DB`（0x382CF0 写）、`S+28∈{2,3}`、D9/DA、±9 带、`w19=S+DB^1`→0x3834C8 早退；re-arm 解锁 ⇒ **rt：72 commit→限位带→1224 次 0 commit→re-arm→+1（75）**；rt2：52→862 次 0 ◆ 静态 + ◇ 读数（CC）。
35. **re-arm 是 state18 进入时**（不是节拍器）；preview 自持/被 CD=4 跳过 ⇒ BF 只在录 start/stop 变 ◆/◇（REARM）。
36. **zone 增补**：D+0x36e 恒 0；D+0x36f 只由 0x386880 写；count 最多 2；D58=1 → clone（两 flag 清 0→两 mode2）；D58∈{0,2,3}→增补（zone1 mode0）；shape=1 永不增补 ◆（ZAUG）。
37. **A1/A2 后 …**：A1 只对默认支；A2 只改 0x37F4E0；若 D+0x36f=0（D58=1），A2 无对象；`W02[1].bit7=0` 时 A1 的新候选覆盖不发生 ◆（ZAUG、PMST、FLAG）。
38. **s16=440 是 live 真值**：Δ=round(K·s16/65536)，T≈D0±2；候选 429（440）、472（706）、511（1065）、552（570）、350（−1632）等跨窗变号；**s16 方差主要来自选中的 idx** ◆（S16M、S16W）。
39. **s16/10 的效应链**：score 60 饱和→35–41 → 桶换人 → pick NULL → code5（s78=5）→ state8；不是 abs 门；state8 = main 缺席的果 ◆/◇（S16S）。
40. **0x37D310 init 全槽**（byte0=0、byte1=i、key=−1、两表全 0xFF800000/0x00FF；slot0→15 memcpy）；init 不写 head/cur/next ◆（SLOT）。

### 5.2 尚未确定 / 缺 live（○；按"卡住结论"排序）

| # | 未定项 | 已知 / 候选 | 缺什么读数 | 依据 |
|---:|---|---|---|---|
| **U1** | **60p s16=440 的根因** | S1 修正后：440 需 `P̄≈1774` / `A·d0≈132` / `hdr b−a≈+47`（或支(ii) 的簇均值）；`P̄≈1024,hdr≈0` 时 s16≈0。**hdr_a/b app 内无写者**（要么恒 0 要么非 app 写） | 同 main 拍：`hdr_a/hdr_b`(DTO+0xAE4C/54/5C/64)、`A`、`d0`、`w3/w0`、4×plane0、`S+30`、支别（`w9`/`[sp+0x98]`） | P30 §0.1-12~17、S16W §0.5 |
| **U2** | **30p 的 s16 值** | 只有 `s16_n=687` 计数与 `Δ=35`（非 main、S74=哨兵）；`S+30` 在 30p 若 `S+0=1` 即 s16，可直读但没读；30p S74 从未见非哨兵 | 30p `S+30`（或 s16 表）、`S+70/74`、`hdr`、支别 | P30 §0.1-4~7 |
| **U3** | **live mode 向量** | `S+88=0x101`（B8=1）→ 读 `D+0x36e/36f`；`D+0x36e` 恒 0 ⇒ zone0=2；`D+0x36f`：D58=1 预测 0（两 zone2），若增补帧则 1（zone1=0）；`[sp+0x114]` 未采 | `D+0x36e/36f`、`D+0x58`、`D+0x56`、`[sp+0x114]` | ZAUG、PMST |
| **U4** | **live `[list+0x7a1]` / list count / 桶号** | 440 的三解：(A) flag=0→0x37F530 最大桶（首推）；(B) count==1→entry0；(C) flag=1+count≥2 但无近 30 rep 桶。`W02[1].bit6/bit7` 只 13:37 读过=0 | `0x3808A4` 后 `[sp+0x7a0/7a1]`、前/末 entry 桶号+桶和、`W02[1]`、`x20` 桶 | FLAG §0-11、S16P |
| **U5** | **4 条 out record 的 code** | 只有 postgate D58=4 的末样本：out4=5、out7e=1、out7f=1、out85=1、out86=0、out84=0、out74=2340、out7c=52。zone0 code 未知（◇ 两解） | `out+4/+0x20/+0x3C/+0x58`、`out+0x7E/7F/85/86`、`S+7C/80` | OUTR §0-8 |
| **U6** | **G1 锁的 live 证实** | rt/rt2 的 `S+DB/S+28/S+D9/DA/S+1C/W04` **未采**；G1 是 ◇强（±9 带、D0 轨迹、re-arm 解锁三件对上）；`#1` call=420/commit=0 不能 100% 归 G1（未采 S+1C/W04） | `S+DB/S+28/S+D9/DA`、`S+1C`、`W+5C04`、`ctx+560` hist、`S+58/S+54/S+49/S+48` | CC §0-15、S1C |
| **U7** | **S+1C / W5C04 的 live** | 60p 历史 26,400 样本 S+1C=0；s16scale2 2200 行全 0、W04=0；rt/rt2 未采 | `S+0x1C`、`W+0x5C04` | CC §0-14、S1C |
| **U8** | **live state / S+78 直方图（rt）** | `st_h_*`、`s78_h_*` 未读（v95nx 无 state 站）；S16S 的 state 8:299 来自 s16scale2 | Y1 站直方图（state/s78/s98/sA4/sB8/s8c/s4c） | CC §0-12、S16S |
| **U9** | **A4=1 的来路 / 17:0x31 的短命 pass** | 00:31 14.45 录起→14.55 A4=1；`P_obj+0xB0=4` ⇐ recval0=4 ⇐ `S+A0=1`；A4=1 在 0x388F60 先短路；re-arm 清 A4 只一闪。未采 `cam+D64`、`0x83C110`、`P+0x74`、`S+A0`、`cam+2F4F bit2` | 同拍这些字段 + `S+80`（pass） | QT §0-9~16、REARM |
| **U10** | **BF vs P+0x74 是否追平** | 00:29 给了 ~150 ms 追平的自然对照；00:31 14.61s 时 A4=1 先拒，轮不到 BF；`P+0x74`/cam+D64/C110 未采 | `BF`、`P+0x74`、`cam+D64`、`C110`、`*CD74658` | QT §0-9/12、REARM |
| **U11** | **25 valid 为什么没进 main** | 候选解释：(A) 25 valid 在 zone 外（16 个已知 valid 全落两翼）；(B) 只是 00:31:45 瞬时（00:33 slot9 全 0x00FF）；(C) u32>1 挡；(D) accept 后 pick NULL。**D45 未采**（该窗）、表2 未读 | `D+0x45..4C`、`P+0x3188`、25 个 idx 的 u32/s16、表2 score 直方图 | SLOT §0-15 |
| **U12** | **fill 在录制时还跑不跑** | 链不读 eSM/SDM/rate；snapshot ~40–54/s、commit pass=snap；「13 恒定⇒8s 没 fill」不成立；判别=`0x37C400` 计数 | `0x37C400` 计数、commit 计数、表 hist | FCF §5、SYN17 §16.1 |
| **U13** | **`P+0x93/94/95` / 混合支** | 静态：0x94 恒 0、W5CA8=0 → M0 主路；`R+0x61BC=0x10000` 未直读；`P+0x93/95` live 未读 | 同拍读 P+0x93/94/95、W5CA8、R+0x61BC | CF2 |
| **U14** | **anchor/s8/trim 的 live** | trim 由 center word 代入上/下界=60 → 空转；但 center word 真值/异常小值未 live；`anchor=R+0x61CC`（=ctx+0x38）未同拍读 | `R+0x61CC`、`R+0x61C8`、center word、list 桶号 | FLAG §3.1 |
| **U15** | **`D+0x6F` / `D+0x9C`** | 本轮报告均未定位；盲扫 AF 带无 `#0x6f]` 指令。若确指 D 字段需另立读码项 | — | （本次汇总的负结论） |
| **U16** | **`0x37F5E0` 新候选覆盖** | 只在 `W02[1].bit7==1` 时；13:37 live=0 ⇒ dims=0 ⇒ 不执行；未同拍复读 | `W02[1].bit7`、`[x22+2/3]`、`0x37F7BC` 命中 | FLAG §0-13、ZAUG §0-11 |
| **U17** | **`arg3`（A4≥10 的 per-zone flag）与 w22 total_w 支** | 60p A4=0 → arg3=0 → w22=32；A4≥10 路径未 live | `[sp+0x10e+zone]`、`total_w=[sp+0x28c8]` | FLAG §0-5、PMST §1 |
| **U18** | **`0x38AA80` 第二 F 门 / `0x326D70` 返回值** | `ctx+6F0==2` 时比 `W5C22=800`；`0x326D70` 主返回恒等，只有特殊支改写 | `ctx+6F0`、`0x38AA80` ret、`status+0xC0` | LT2 §0-12、hist_443 |
| **U19** | **lens 尾段** | 0x77CE40 已闭环（lensCommCtl handler id=2；RTOS 0x9D 回调→0x7BE970→…）；`0x77CE40 → 0xABAAB0` 的跳、`AFobj+0xc` 写者、FE5 未定 | `0x9D` 服务源、AFobj+0xc 写者 | SYN17 §17.5、LT2 |
| **U20** | **state5/mean 可达性** | 需 `state∈1..6 ∧ S+78≤1` 同拍；只把 pick 改到桶30（main 持续）不会 state5（会停在 state0） | 同窗 state/s78/s98/S4C 直方图 | S30 §0-15 |
| **U21** | **retry 3B live** | 3B=（valid,pass_cnt,fail_cnt）在 `0x1_15C88FD8+6·arg10+3·zone`；未读 | 4 条 3B | FAE F5、S16P |
| **U22** | **`S+BC=52` 的同窗 live / `S+10` / `S+6C` / `S+20`** | 52 沿用旧站；本窗未采 | 同拍 S+BC/10/6C/20 | S30 §0-19 |
| **U23** | **`0x380E5C` dup / `0x381904` code5 等 hits** | v95cg 有计数站但 rt 窗未同采这些细分（accept/skip 有）；`0x380E5C` 命中数未读 | 计数站 | CC、S16S |
| **U24** | **`0x381D90` 的 `[sp+0x10e+zone]` 与 arg3** | A4≥10 才置（`0x381E8C/98`）；60p A4=0 → 不进 | 同拍 `[sp+0x10e]` | PMST §0-5 |

### 5.3 已证伪 / 不要当结论（negative list）

- **w28 / w3 4× 表**：w3 只 ±10 影响；w28=64 无效；支(i) 直接 w3=1。（S16W）
- **S1=0x40000、零点 P̄=256、4× 基准差**：是 0x4000000>>6 算错；正确 0x100000。（P30）
- **「60p s16 是 70× 于 30p」**：30p 无数值，Δ=35 是条件值。（P30）
- **trim 带=(A8,AC)**、**flag=0=trim**、**flag=0 的 fallback=trim**：都错；见 §0.3-8/9。（FLAG）
- **mode3=桶和最小**、**0x37F420 并列取先**：错。（FLAG、PMST）
- **out+0x85=zone、out+0x86=pass**：反了。（OUTR）
- **mode2+flag1 必得桶30 / 0x37F420 一定能到 30**：缺 count≤1、flag 非常态、无近30桶三前提。（FLAG）
- **S+30 主式=10·res/BC（main 时）**：main 时 S+30=s16。（S30）
- **s98 3→5 走 0x389098 默认支**：错；唯一 0x38930C。（S30）
- **s98=5 → state5/mean**：不自动。（S30）
- **A1/A2 哪一项能单点治好**：A1 只对 `mode∉{0,1,3} ∧ count≥2`；A2 不改 w24；D+0x36f=0 时 A2 无对象。（PMST、ZAUG）
- **`#1 call=420/commit=0` = 没发命令 / 走 cmd10**：call≠commit；S+1C=0 时只能 early-exit；最新 rt 直接证了 G1 限位锁 + re-arm；#1 的 420/0 仍无同拍 S+1C。（CC）
- **D0 41900→9822 是 #1 的 420 call 驱动**：console 两端间夹 3.5min preview。（FAE §0-20）
- **`call` 是 2×/Y1**：call=0x3830A0 入口 1/Y1；s16/pick 是 out-record 层 4×/Y1。（CC §0-3/4）
- **`e390=480 vs y1=420` 是丢 call**：是 w20 gate；e390→call 的 204 缺口是 `0x389390` 清门，不是 0x3830A0 早退。（S1C、CC）
- **`D0` 是「启动后自动回 0」/ 回 0 因非必要**：D0 非因果；state8 是果；re-arm 不写 record。（SYN17 §15）
- **「#1 13 accept → 26÷2」**：accept 是两趟/两 face 之和，跨窗不能除 2。（SYN17 §17.4）
- **`0x37FAB0` 的 `0x37FCB4 trim` 裁桶 59**：Unicorn 复现用错带才裁；真带空转。（FLAG）
- **`0x381D90` 的 GATE `a10/a11` = 实际 arg10/arg11**：GATE 站读的是 desc[+C]/[+0x10]；实际 pass1 的 arg11 恒 desc[+C]。（SLOT §0-11）
- **`0x380560` 的 `x0=0x117` 是 accept 上限**：只是日志容量界。（S16P）
- **`0x380E64` 的 abs 门是 s16scale2 的 code0 来源**：|s16| 72–164 > 50，code0 来自面积门。（S16S）
- **`0x37F4E0` 的 `mode` 是全局量 / 由 A4/B4/B8/s98/state/D58 单独决定**：是 `0x381D90` 每 `(pass,zone)` 的栈上局部 `[sp+0x114]`，入口是 `S+88.low` 与 `D[zone]+0x36e`。（PMST §0-1/2）
- **`0x37F4E0` 的 mode3=min / 0x380170 的 w24 对 mode0 有影响**：w24 只在 mode==1 且 dist² 平局时翻转 tie。（PMST、ZAUG）
- **「有 zone1 就 mode0」**：只有 `D+0x36f=1` 才 mode0；D58=1 的 clone 路两 flag 都 0。（ZAUG）
- **`0x388100` gate 会读 SDM/eSM**：不读；只读 D/P/S/cam/W02。（ACCEPTANCE、AE2）
- **`0x37DF60` 的 G_A 对越界有饱和**：mode2 表末段线性外推，不饱和（`0x78EFE0–0x78F00C`）。（INVD）
- **`0x3843B0` 或 `0x37DF60` 有 [A8,AC] 截断 S74**：S74 不 clamp；clamp 只到 w23→ctx+57C。（FAE F10、V4）
- **`S+78=2 = 候选活着`**：可能是 null-pick→code2。（`offline_s78_code2_reconcile_20261217.md`、SYN17）
- **`s16=0x7FFF 的 s16 很大（32767 参与计算）`**：base 构造器 `cmp #0x7FFF` → 0xFF800000 → 域检查早退。（INVD）

---

## 6. 一页摘要：读这一张图就能复述整条链

### 6.1 一分钟口述稿（照读即可）

1. **帧源**：预览是 `eSM46 → T0[46]=10 → SDM10（h1v3，8-wide，41×19）`；录制切到 `eSM42 → T0[42]=18 → SDM18（h2v2）`，而 SDM18 不产 PD。30p 是 `eSM34 → T0[34]=1 → SDM1`。只有 eSM46/SDM10 的帧产 PD，录制段 h1v3 只占 7.6–10% 帧。
2. **门**：每个元素 12×u16 进 PBLM 6 门：`range(7<v8<25) → w27(v12≥x4[8]) → G3(w16>150) → vA<vE → vC<v10 → delta(v8∈[14,18]) → t 内层 → v6(=0)`。过门后 plane0=v4、plane1=w16、plane2=1（pathB 时 plane0=0x7FFF）。V27 的 60p 被 G3 杀 89.6%、v6 9.54%、nb7c 只剩 0.512% w27p。
3. **stage A/B**：`0x379AE0` 算 `A/B/C/S1/S2`；`0x37A7AC` 选相/簇，写 `block+0x10` 的 **s16**、`block+0x628` 的 **u32**（0/1/2 好，3 invalid）、`block+0x1254` 的 4-bit 位表。invalid（w3=0 / w11=0 / w14=0∧R>2 / w11=1∧R≠0）⇒ s16=0x7FFF、u32=3。`w0=Σ簇内 plane0`，`w3` 只是簇大小，`s16≈0.1031·m·(1024·P̄−S1)/(A·d0)`，`S1=0x100000−16384(b−a)/m`。
4. **快照/commit**：`0x37DC50` 把 PD_CTX 拷成 P（`P+0xAC`=src8、`P+0x6C`=key、`P+0xB0`=recval0、`P+0x191C`=block1）；`0x37DCD0` 用 `P+0xAC` 去重、按 key 在 16 槽环里找 `R`（`0x37DE40`）、把 `P+0x191C+5..8` 写 `R+0x6168` ROI、把 `ctx+0x38` 写 `R+0x61CC` anchor、memcpy `R+0x61D0←P`，再 `bl 0x37C400` fill。**`head` 只在 push 时 +1，commit 不换槽**。
5. **fill**：`0x37C400` 先 reset 两张 record 表（`R+8` / `R+0x30B8`，score=0x00FF），算 `T[19]`、`K=340787`、`w0=78`、`scale=27531842`；只扫 block1 ROI 的行列；`s16=ldrsh[P+0xC0+2(0xC36·face+idx)]`；`s16==0x7FFF` 跳过；`base=T[row]+round(K·s16/65536)`；`score=clamp(31+(base−anchor)/78,0,60)`；写 `record+4/+8/+0xC/+0xE`。
6. **录制切换**：录制时 eSM42→SDM18→无 product→PBLM 不跑，新 fill 少；表里内容 = 上一次 preview 的 fill 残留。#1 有 accept=13/Y1（吃残留）；后来一次 preview 的 fill 把整表刷成 0x00FF → #2 skip_score=194/Y1、accept=0、pick_nn=0。**#1→#2 的差 = record 表 fill 态**；`0x3806F4` 是决定性指令。
7. **Y1**：`0x389390`（e390）每帧跑：memcpy T[98]、写 20B 模式行（`S+88`、`S+8C=5`）、读 `S+D0`、`S+A4`（`P_obj+0xB0!=0`）→ `0x389010` s98 FSM：`0/1/2` 调 `0x388F60` qualify（`P=0→1; B4=0→0; A4∉{0,2..9}→B4; cam+D64==0∧C110≠0→0; else BF≠P+0x74`）；`0→3`、非0→2。`3→5` 只在 `0x38930C`（`S4C≥S+8C=5`，且 `S+6C≠0`、`S+10=0`、state∉1..6、S+78≤1、A4 合法）。`s98=5` → `T[5].b6=0` → `w21=0` → **不再 CALL 0x3830A0**。
8. **gate → 0x381D90**：`0x388310` 里 `0x388100` 过 F 门（`0x374450`，800/1800）与 zone/覆盖/几何门（子码 `S+9C`），返回 `S+6D`；然后 `0x381D90` 做 2 pass × 2 zone = **4 条 out record**：pass0 用 block0/表1、pass1 用 block1/表2；每条 `out+0x38·pass+0x1C·zone`（+4 code、+8 word、+0xC target、+0x10 u32）。**mode 是每 (pass,zone) 现算**：`S+88.low` 决定走 `D[zone]+0x36e` 路还是 `0x93A9C0` 路；`D+0x36e` 恒 0 ⇒ zone0 恒 mode2；`D+0x36f` 只在增补帧为 1 ⇒ zone1 mode0。
9. **scan → 桶 → list → pick**：每条 out 进 `0x380FB0`→`0x380560`：扫 5×3、两滤（`record+0xC > 0x3C`、`block+0x628 u32 > 1`）、accept 插 61 桶（`bucket=score`，60→59）、`0x37FAB0` 折 list（`w22=32`、上升肩、run 和≥w22、`0x37EDD0` 保留门；count==0 → 全桶 fallback，flag=0，否则 flag=1）、`0x37F4E0` 按 mode 初选（**count≤1→entry0**；mode0→末条；mode1→首条；mode3→桶和最大；默认→bit6/flag? `0x37F420` : `0x37F530` 桶和最大）、`0x37F420` 选 |桶−30| 最近的 rep 桶、`0x380170` 在桶内按 tier/距离/tie 挑 record、回 `0x380560` 做 `|s16|<50·(recval0+1)` 门（不过→0x37F420 复选→同条→code2；否则再评一轮→code2）。`0x380FB0` 的其余出口：found=0 的 u32 面积门（≥30→code0、≥8→code1、<8→code4）、NULL→code5（shape 两维>8 时 9×5→code3）、初值 code6。
10. **out 合并 → S+78**：`0x381D90` 尾部 0x382230–0x3825B8 合并：段A 每 zone 选趟（c0>1→低 code 胜/平局 pass1；c0≤1<c1→pass0；都≤1→启发式），段B zone 间（c0>1→低 code 胜/平局 zone1；c0≤1<c1→zone0；都≤1→`|t0−t1|<260 & b0==b1` 则 target 大者胜，否则 b0<b1→zone0）。`out+0x80`→`0x388470`→**S+78**；`out+8`→S+70、`out+0xC`→S+74；`out+0x86`=zone、`out+0x85`=pass。**S+78 0/1=main，2..6=other**。
11. **state**：`0x3843B0`（唯一 caller `0x387F04`）按 `S+78` 走 state 0..8：`S+78≤1`→state0 停泊；`≥2`→扫掠 `1/3→2/4→6→8`；state5=mean 跟踪（需要 `state∈1..6 ∧ S+78≤1`）；state8 只有 `B8∈{1,4}` 能按 `|D0−clamp(S74)|≤T8` 退 0。**state8 是 main 缺席的果**（s16scale2：299 state8 拍 100% s78=5）。
12. **驱动 → 停 → lens**：`0x389BDC bl 0x3830A0`（call 站 `0x389BE0`）→ `S+0≠0` 时 `S+30=s16`、`S+34=0.9·s16`；`S+3C=round(S+40·x28/100)`；**F2 三门** `|S+30|≤20 ∧ |B0−D0|≤208 ∧ |S+34|≥|S+3C|`；第一拍门③不过→`0x38338C` 把 `S+3C:=S+34`，第2拍起命中→`S+49=1, S+4C++`；`S+4C≥5`→`0x38930C`→`s98=5`→`w21=0`→停 CALL。`S+1C==0` 才写 cmd9：`ctx+57C=w23`（`w23` 在 `0x383CDC/0x383D2C` 钳到 [9822,42081]）、`ctx+560=9`（`0x383B40`）、`ctx+0=±1`；否则 cmd10/11/7。cmd9→`0x364350`→`cam+A18..`→`0x79E9D0`→lens→`0x77CC20`→CSIO→镜头。D0 从 `cam+B94→0x376F60→ctx+0x38→0x37DCB0→S+D0` 回来（也作 anchor）。
13. **为什么到不了**：s16 常态大 → base 过 AC → `D0` 爬到 AC 顶 → 进 ±9 限位带 → `S+DB=1` → 每次 call 都 `w19=S+DB^1=0` → `0x3834C8 cbz` 早退（不写 ctx+560）→ 1225 次 call 0 commit。re-arm（`0x38A180` 清 S+28/S4C/…）才解锁。**s16/10 不是解**：score 从 60 饱和掉到 35–41 → 桶成员全换 → pick 大量 NULL → code5（s78=5）→ state8；main 6%。

### 6.2 十二步背卡

| 步 | 一句话 | 关键地址（file→PA） | 判据 |
|---:|---|---|---|
| 1 | eSM46→T0→SDM10 产 PD | cam+0x17E4；T0[46]=10 | 只有 h1v3 产；录时 7.6–10% 帧 |
| 2 | PBLM 6 门 | `0x714A70–C4C`（`0x4_1D14AA70–C4C`） | G3 89.6%、v6 9.54%、nb7c 0.512% |
| 3 | stage A/B → block s16/u32/bit | `0x379AE0`/`0x37A7AC` | invalid→0x7FFF；u32 199/159 |
| 4 | snapshot → P | `0x37DC50`；`Punit[0]` | `P+0xAC`、`P+0x6C`、`P+0xB0` |
| 5 | commit | `0x37DCD0` | dedup `P+0xAC`；16 槽 0x96B8 |
| 6 | fill → record | `0x37C400` | base=T+round(K·s16/65536)；score=31+Δ/78 |
| 7 | 录制切换 | eSM 46→42 | #1 accept=13/Y1；#2 skip_score=194/Y1 |
| 8 | Y1 / qualify / gate | `0x389390`/`0x388F60`/`0x388100` | A4∉{0,2..9} 拒；s98=2 |
| 9 | 0x381D90 4 条 out | `0x381D90` | 2 pass × 2 zone；mode 逐对 |
| 10 | scan/桶/list/pick | `0x380560`→`0x37FAB0`→`0x37F4E0`→`0x380170` | 两滤；61 桶；flag；bucket30 |
| 11 | 出码/合并 → S+78 | `0x380FB0`→`0x3825D0`→`0x388470` | 0/1 main；2..6 other |
| 12 | state → 0x3830A0 → F2 → s98=5 → cmd9 | `0x3843B0`→`0x3830A0`→`0x383CDC`→`0x383B40` | abs(S30)≤20, abs(e)≤208, abs(S34)≥abs(S3C)；S4C≥5；w21=0 停 |

### 6.3 症状 → 先看哪（排查索引）

| 症状 | 先看 | 判读 |
|---|---|---|
| `main=0`（s78=2/5/6） | `skip_score`(0x3806F4)、`skip_u32`(0x380710)、`accept`(0x380714)、record score hist、`0x37C400` 计数 | `skip_score` 满 → 表未 fill / fill 后全 invalid；`accept>0` 但 pick_null → pick 链；`s78=2` → null-pick→code2 |
| `s78=5` 主导 | `S+6D`（gate）、`S+9C`、`accept`、`list flag`、`pick_null` | gate 失败（ret=1）→ S+78=5 直退；无候选→`0x380560` NULL→code5 |
| `state=8` 主导 | `S+78`（是否 ≤1）、state 1..6 段 | state8 是 main 缺席的果（不是因）；`S+78≤1` 才可能退 0 |
| `call` 涨、`commit` 不涨 | `S+DB`、`S+28`、`S+D9/DA`、`S+1C`、`W5C04` | `S+DB=1∧S+28∈{2,3}∧D0 在 A8/AC±9` → G1；`S+1C=1/3` → cmd10/11；`S+58=1`/`S+54·S+3C<0` → G3 |
| `commit>0` 但 D0 不动 | `ctx+57C`、`ctx+560`、`ctx+0`、`S+49`（是否跳过 clamp）、G3、`0x38A670` 重算 | ctx+57C 目标、cmd 是否被覆盖、`0x326D70` 改写 |
| `S4C=0`（不到 5） | `S+30`、`S+34`、`S+3C`、`S+40`、`B0−D0` | 门① abs(S30)>20（=s16 大）；门② e2>208；门③ abs(S34)<abs(S3C)（第一拍正常，第2拍应过） |
| `s98=2` 锁 | `A4`、`B4`、`BF`、`P+0x74`、`cam+D64`、`C110` | A4=1 先短路（00:31 型）；B4=0（未进）；BF≠P+0x74；cam 支 |
| `s16` 为正偏大 | `hdr_a/b`、`P̄/w3/w0`、`A`、`d0`、`S+30`、支别 | `/10` 是诊断旋钮；根因 U1 |
| 30p 的 s16 | `S+30`（若 S+0=1）、`S+70/74` | 30p 从未直读 s16（U2） |
| `[list+0x7a1]` 判 30 桶 | list count / 桶号 / `W02[1].bit6` | flag=0→0x37F530；count≤1→entry0；flag=1→0x37F420（U4） |
| 候选不换/换人 | `s70`、record hist、fill score hist、`W02[1].bit2` | /10 后 score 35–41 → 顶桶成员全换（S16S） |
| `state5` 不出现 | state、S+78 同拍 | 需 `state∈1..6 ∧ S+78≤1`；main 全在 state0（U20） |
| `S+78=1` 谁给的 | 4 条 out 的 code、out+7E/7F/86/85 | 段B both-main tie-break（OUTR §5） |

### 6.4 只需记的 10 个数

`area 15` · `2×area 30` · `0.533×area 8` · `u32 199/159` · `w0 78, K 340787` · `S1 0x100000` · `w28 32` · `W24 20, BC 52 → 208` · `A8 9822, AC 42081, ±9` · `BF=0x10+EC`。
再加 3 个：`score=31+(base−anchor)/78`（0..60）、`s16 门=50·(recval0+1)`、`3→5 门 S4C≥S8C=5`。

---

## 7. 引用 / 边界 / 本次改动记录

### 7.1 引用报告（全部在 `work/round11/`）

**20261218**：`offline_s16_magnitude_why_20261218.md`、`offline_s16_pick_selection_20261218.md`、`offline_s16scale_mechanism_20261218.md`、`offline_pickmode_statics_20261218.md`、`offline_outrecord_select_20261218.md`、`offline_zone_augment_20261218.md`、`offline_list_flag_7a1_20261218.md`、`offline_s30_to_state5_20261218.md`、`offline_30p_s16_20261218.md`、`offline_callcommit_review_20261218.md`、`offline_qualify_tail_20261218.md`、`offline_slot_switch_20261218.md`、`offline_rearm_bf_20261218.md`。
**20261217 / 16**：`offline_synthesis_20261217.md`、`offline_function_af_eval_20261217.md`、`offline_function_commit_fill_20261217.md`、`offline_function_preview_pd_20261217.md`、`offline_function_lens_tail_20261217.md`、`offline_af_eval_static2_20261217.md`、`offline_commit_fill_static2_20261217.md`、`offline_lens_tail_static2_20261217.md`、`offline_s16_magnitude_20261217.md`、`offline_s1c_20261217.md`、`offline_w16_reconcile_20261217.md`、`offline_record_table_20261217.md`、`offline_main1_vs_main2_20261217.md`、`offline_gate0_recording_20261217.md`、`offline_s98_qualify_20261217.md`、`offline_state_phase_s98_20261217.md`、`offline_a4_recval_20261217.md`、`offline_af_state_endpoint_20261217.md`、`offline_afzone_main_causes_20261217.md`、`offline_convergence_mechanics_20261217.md`、`offline_s74_scale_20261217.md`、`offline_redteam_20261217.md`、`chain_full_v4_20261216.md`、`invalid_s16_deep.md`、`score_bitrow.md`。

### 7.2 边界与诚实声明（○）

1. **本文件=汇总，不是新证据**：所有 ◆/◇/○ 都是旧报告的等级；凡旧报告未 live 的，本文件不升格。
2. **本轮的新"汇总判断"只有 3 条**（属 ◇，由已有读数拼起来）：① `s16` 大→限位/端点是「60p 不收敛」的直接机制，而 `s16/10` 打散 score 是另一条 self-locking 路径（S16S）；② `rt/rt2` 的 75/1300、52/914 已把「call→commit」缝到 G1 限位锁 + re-arm（CC），因此 `#1 call=420/commit=0` 不应再作为「没发命令」的证据，但 #1 归因仍 ○；③ 把 U1–U4 四项 live（hdr/A/d0/w3、30p S+30、D+36e/36f、list flag/桶号）列为「一枪定案」的最小集合。
3. **口径警告（引用时必带）**：`rt`/`rt2` 的 `v95cg` 门计数（`nb7c/g3p=92%`、`g3p/w27p=2.9%`）与旧 stock 60p 相反（S16W §0.3-13）；`s16scale` 首轮（main=0）是 B4=1 挡资格门的失败轮，不能算 /10 效应；`30p` 的 s16 没有数值；`S1=0x40000` 旧算式作废。
4. **没做**：未连相机、未跑 QEMU/stage/apply、未改 NAND/EEPROM、未写其它文件；未新做任何实验或探针。
5. **未定位**：`D+0x6F`、`D+0x9C`（见 §3.2 与 U15）。`S+D9C` 不是 S 的字段（S 区 ~0xE0）；`D+0x9C` 不等于 gate 子码（gate 子码在 `S+0x9C`）。
6. **与旧报告的差异**：本文件采用的最新更正 = 0.3 所列 15 条（S1=0x100000；w0=Σ；mode3=max；0x37F420 并列取后；trim 带=center 非 (A8,AC)；flag=0=fallback；out+86=zone/+85=pass；S+30=s16；3→5 唯一 0x38930C；s98=5 不自动 state5；S+1C 0→必 commit；S4C=5→s98=5 需 state∉1..6 等）；old 报告里与这些冲突的句子以本文件为准（并在正文标注了来源）。
7. **复算/可复跑**：所有 file 偏移可在 `work/compress_pr_app.bin` 上用 capstone 直读；对象偏移已给 PA；数据在 `work/round11/pdmulti_60p_*.txt`、`work/s9port/probe/v95cg/*`、`/tmp/s16w` 等（临时目录不保证存在）。

### 7.3 一页结论（最后再看一遍）

- **上游**：eSM46→SDM10→PBLM（G3 89.6%）→stage B → block s16/u32/bit。
- **中游**：commit 去重找槽 → fill 用 s16 → base/score → record 表；录时 eSM42/SDM18 不产 PD，吃 preview 残留；#1/#2 的差在 fill 态。
- **下游**：Y1 → gate → 2×2 out → scan/两滤/61 桶 → list → pick（mode/flag）→ record → code → 4 选 1 → S+78 → state → S+B0。
- **驱动**：0x3830A0 → S30=s16、S34=0.9s16、S3C/S40 → F2 三门 → S4C≥5 → s98=5 → w21=0 停 CALL → cmd9 → ctx+57C → lens → D0 反馈。
- **卡点**：s16 正偏大（根因未 live）→ 限位带 → S+DB 锁 → 1225 call 0 commit；/10 不修根，只打散 score → 桶换人 → pick NULL → code5 → state8。
- **下一枪最小**：hdr/A/d0/w3、30p S+30、D+36e/36f、list flag/桶号、4 条 out code、S+DB/28、S+1C/W04（U1–U7）。

---

## 附录 A：关键函数 file → PA 速查

| 函数 / 站 | file | PA |
|---|---:|---:|
| PBLM 门体 | `0x714820` | `0x4_1D14A820` |
| PBLM elem / w27p / g3p / vap / vcp / dfail / v6e / nb7c / nbb8 / patb | `0x714A70` / `0x714AE4` / `0x714B0C` / `0x714B34` / `0x714B4C` / `0x714B64` / `0x714B6C` / `0x714B7C` / `0x714BB8` / `0x714C28` | `0x4_1D14AA70` / `AE4` / `B0C` / `B34` / `B4C` / `B64` / `B6C` / `B7C` / `BB8` / `C28` |
| 0x37AF10（DTO→PD_CTX） | `0x37AF10` | `0x4_1CDB0F10` |
| stage A / stage B | `0x379AE0` / `0x37A7AC` | `0x4_1CDAFAE0` / `0x4_1CDB07AC` |
| snapshot / 读镜位 / push arr2 | `0x37DC50` / `0x37DCB0` / `0x37D5C0` | `0x4_1CDB3C50` / `0x4_1CDB3CB0` / `0x4_1CDB35C0` |
| prep A / prep B / commit / fill | `0x37D9E0` / `0x37DA40` / `0x37DCD0` / `0x37C400` | `0x4_1CDB39E0` / `0x4_1CDB3A40` / `0x4_1CDB3CD0` / `0x4_1CDB2400` |
| init / lookup | `0x37D310` / `0x37DE40` | `0x4_1CDB3310` / `0x4_1CDB3E40` |
| Y1 e390 / s98 FSM / qualify / eval / gate / F 门 | `0x389390` / `0x389010` / `0x388F60` / `0x388310` / `0x388100` / `0x374450` | `0x4_1CDBF390` / `0x4_1CDBF010` / `0x4_1CDBEF60` / `0x4_1CDBE310` / `0x4_1CDBE100` / `0x4_1CDAA450` |
| 0x381D90 / D 重建 / 增补 flag | `0x381D90` / `0x385CE0` / `0x386880` | `0x4_1CDB7D90` / `0x4_1CDBBCE0` / `0x4_1CDBC880` |
| 0x380FB0 / 0x380560 / 0x37FAB0 / 0x37F4E0 / 0x37F420 / 0x380170 | `0x380FB0` / `0x380560` / `0x37FAB0` / `0x37F4E0` / `0x37F420` / `0x380170` | `0x4_1CDB6FB0` / `0x4_1CDB6560` / `0x4_1CDB5AB0` / `0x4_1CDB54E0` / `0x4_1CDB5420` / `0x4_1CDB6170` |
| 0x37DF60 / 0x37E0D0 (T) / 0x37EDD0 (留门) | `0x37DF60` / `0x37E0D0` / `0x37EDD0` | `0x4_1CDB3F60` / `0x4_1CDB40D0` / `0x4_1CDB4DD0` |
| state 机 / 到位谓词 | `0x3843B0` / `0x384110` | `0x4_1CDBA3B0` / `0x4_1CDBA110` |
| drive / clamp / cmd9 `0x383B40` | `0x3830A0` / `0x383CDC` / `0x383D2C` / `0x3834C8` / `0x383B40` | `0x4_1CDB90A0` / `0x4_1CDB9CDC` / `0x4_1CDB9D2C` / `0x4_1CDB94C8` / `0x4_1CDB9B40` |
| cmd10 / cmd11 / cmd7 | `0x383E00` / `0x383E70` / `0x383BF0` | `0x4_1CDB9E00` / `0x4_1CDB9E70` / `0x4_1CDB9BF0` |
| S+DB 写 / re-arm / EC·BF | `0x382CF0` / `0x38A180` / `0x38A200` / `0x38A2A8` / `0x38A2B0` | `0x4_1CDB8CF0` / `0x4_1CDC0180` / `0x4_1CDC0200` / `0x4_1CDC02A8` / `0x4_1CDC02B0` |
| re-arm reset | `0x387C70` | `0x4_1CDBDC70` |
| cmd 消费 / lens 写 / 队列 | `0x364350` / `0x79E9D0` / `0x77CC20` | `0x4_1CD9A350` / `0x4_1D1D49D0` / `0x4_1D1B2C20` |
| 事件泵 / 事件后处理 / 帧任务 | `0x376940` / `0x3465C0` / `0x93A000` | `0x4_1CDAC940` / `0x4_1CD7C5C0` / `0x4_1D370000` |
| e390 caller | `0x33C444` / `0x3797DC` / `0x38DD88` | `0x4_1CD72444` / `0x4_1CDAF7DC` / `0x4_1CDC3D88` |
| state18 / re-arm callers | `0x33AC40` / `0x334040` / `0x3342F0` / `0x38EFF8` / `0x33AF48` | `0x4_1CD70C40` / `0x4_1CD6A040` / `0x4_1CD6A2F0` / `0x4_1CDC4FF8` / `0x4_1CD70F48` |
| 读 `0x389AF0` Y1 站 / `0x389BE0` call / `0x381160` s16 | `0x389AF0` / `0x389BE0` / `0x381160` | `0x4_1CDBFAF0` / `0x4_1CDBFBE0` / `0x4_1CDB7160` |

> 说明：`PA = file + 0x4_1CA36000` 是本文所有 code 地址的统一换算；个别只给 file 的次要分支（如 `0x381068`、`0x380C70`、`0x380CE0`、`0x37F47C` 等）请照此加。所有 `0x4_…` 的 9 位十六进制写法都可在二进制上用同一公式回验。

### 附录 B：本文件覆盖的「调用链骨架」（函数级，file）

```
[事件泵 0x376940] → 0x33C444 / 0x33AC40(state18) → 0x389390
   ├ 0x389010 (s98 FSM) → 0x388F60 (qualify)
   ├ 0x37DCB0 (读镜位→S+D0) / 0x37DE40 (R)
   ├ [w20=T.b5] → 0x388310 → 0x388100 (gate) / 0x381D90 → 0x380FB0 → 0x380560
   │                                    │                    ├ 0x37FAB0 → 0x37F4E0 → 0x37F420 → 0x380170
   │                                    │                    └ 0x37DF60 (s16→target)
   │                                    └ 0x388470→S+78；0x388538→S+70/74
   ├ 0x387D80 → 0x3843B0 (state 0..8) → 0x387F18 (S+B0)
   └ [S+0≠0 ∧ w21≠0] → 0x389BDC bl 0x3830A0 → 0x383B40 (cmd9) / 0x383E00/0x383E70/0x383BF0
                                            └→ 0x364350 → code package → 0x79E9D0 → lens → 0x77CC20 → CSIO
[0x377C18 / 0x38A65C] → 0x37DCD0 → 0x37C400
[0x3465C0] → 0x37D9E0 (prep) → 0x37DA08 P+0x74=BF
[0x38A200] → EC++/BF++/B4=1 ; [0x38A180] → 清 S4C/S49/S58/S28/S54
```

---

*（完）*
