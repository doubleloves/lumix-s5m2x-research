# 花屏 53B 假说验证 — 「id18 的 h2v2 残账」清单、A2 校准、辨误与下一枪

> 2026-12-21 01:04–01:15｜子代理 `huaping-53b-verify`｜**只读离线**（未连相机、未跑 QEMU、未写镜像/NAND/DRAM）｜**只写本文件**。
> 输入：`offline_huaping_cause_20261221.md`（HC）、`offline_s9_19_failure_postmortem_20261220.md`（PM）、`offline_s9_19_v2_port_map_s5m2x_20261220.md`（V2）、`offline_v2_orig_en_hwmode_20261220.md`（OE）、`offline_sdm18_h1v3_revisit_20261220.md`、`offline_vdout18_h1v3_preplan_20261220.md`、`offline_desc11_family_v37_vs_v27_20261220.md`、`offline_reboot_cause_20261221.md`、`analysis/443…§119.11.2`、`604/605/608/687`。
> 口径：**file**=app 偏移；VA=file+`0x1_1CA36000`；PA=VA+`0x3_00000000`；RTOS file=VA−`0x1_0F926000`。**◆** 直读/复算｜**◇** 强推｜**○** 未证｜**✗** 已否。
> 本轮只读复算（`work/compress_pr_app.bin` sha16 `75a4946f2b762f0b`；`rtos_x27.bin` sha16 `d5560d157761dd32`）：VdOut18 old sha16 `af161c6e6d8aad94` / 目标 `870fd6eefc07af13`；bigcfg slot11 `0x0BEC`×4；map18=`0x1A`；`0x97B54C`=`b42d8052`→`f42e8052`。

---

## 0. 一页纸（裁决）

1. **◆ 三个字节组都对**：VdOut18 44 B @PA `0x4_1EAF1598` 旧 `(18,0,0,3042,8,26,1716,2536,512,26,8)`→新 `(18,0,0,6084,18,232,1136,0,6104,224,6)`（sha16 `870f…`）；bigcfg slot11 4×u16 @PA `0x4_0FA6B9CA/9EA/A0A/A2A` `0x0BEC`→`0x17D8`；map18 @PA `0x4_1EAF0DDA`=`0x1A`（目标 0x03）。44+8+1 = **53 B**。
2. **◆ 但「53B」不是一套能一起打的补丁**：**`map18 0x1A→0x03` 在 v2 态里不能改**（本轮新发现，HAZARD）。map 表 `0x20BADC8[18]=0x1A` 经 `0x97A470` → handler `0x97A504` 返回 **w21=19（hw_mode 19）**；`0x03` → handler `0x97A4A8` 返回 **w21=25**。v2 的整条 S9 路是 `SDM18→w21=19→ims_set_mode idx19→0x1E7EFDC0（186 项表）`；改成 25 会把 186 表、`req[+8]==19` 的 caveCr gate 一起踢掉。⇒ **下一枪应打 52 B = VdOut18 44 B + bigcfg 8 B；map18 保持 0x1A 不动**。HC 的「map18 可选·③」在 v2 态是错的（它是旧 A2 栈的 361/ims25 偏好，不是 h2v2 几何）。
3. **◆ 第 6 问辨误：HC 那句「v2 #28 = CE case18 w20 同一个 4 B」是对的**。同一函数 `0x97B350`（旧称 CE per-SDM SHR/SVR switch；v2 映射里叫 `tg_ims_ctrl`）内 `0x97B540 cmp w0,#0x12; b.ne` → `0x97B54C mov w20,#0x16d`；`0x97B418 strh w20,[x0,#0x10]` 写 20 B ROI/ims 记录的 `+0x10`。v2 #28 正是在 `0x4_1D3B154C` 写 `f42e8052`（`mov w20,#0x177`）⇒ **w20 已是 0x177，HC 用它排除 CE 成立**。旧正文的错字要钉死：`offline_s9_route_restart_audit_20261218.md:149` 的 `0x97B584` **不是** case18，它是 `cmp w0,#0x11` 支（case17）的 `mov w20,#0x171`；v2 脚本用 `0x97B54C` 才是对的。同一个 `+0x10` u16：v2 叫「ROI 起点」，PM 叫「CE w20/SHR-SVR」——名字两套，地址只有一个。
4. **◇「53B 够不够」要分两层**：
   - **账本层**：在可枚举的 per-id 几何表里，扣掉 v1/v2 已改的（SDM18 192 B 含 Vtot/Vact/Hact/stride/area、TG 4 头+4×888、CE w20、12×VFR rec ptr），**剩下的只有 VdOut18 44 B + bigcfg slot11 8 B 两件**（52 B）。没有找到第 3 件「按 id18 查的 h2v2 几何」。map18 不是几何；desc11 40 B 是纯指针；area/win/class 非 per-id（且 area 已被 PHASE_REPORT §3.2 否掉）；encoder 无独立几何。
   - **证据层**：**52 B「足够修花屏」只是假说，不能从静态判定为已足够**。A2 正证不干净（见 §2：同批还有 map18=3、desc_ptr 借 slot19 得 bigcfg=6104，且是旧 SDM10 h1v3 体+stock TG，不是 v2 的 a959+S9 TG）；VdOut18 的机制只够解释半幅/窗错位，bigcfg 的读链未闭合。A2 还明说「**画面正常仍 fatal**」⇒ 52 B 至多角逐「画面」，**不角逐 fatal**。
5. **◆ REC 后才花屏的原因**：v2 全量后，**预览 59.94p 走 eSM46→T0[46]=10→SDM10-A T-D**（id10 全家 h1v3 自洽，没被动过）→ 没事；**一按 REC 才切 eSM42→T0[42]=18→SDM18(a959)** → 花屏 + OSD117（fatal 后回 eSM46/lastSDM10）。所以 id18 的 h2v2 残账只在 REC 后上桌；**预览正常不能当「53B 无关」的证据，测试必须按 REC**。
6. **◇ 若 52 B 后仍花**：先回读确认「plan key=18、descB H_win=6084、bigcfg=0x17D8」——没生效则先重打；生效仍花 ⇒ 回 20% 的 **TG/888 vs body** 二分（§4：先回 4 个 TG ptr 到 stock 616/616/2600 + S5 888；仍花再换 triad 体）。另备：整槽 bigcfg slot11←slot19（0x530 B，仅 32 B 差）、VFR extra 12 条（○）、T1[42]/T1[46] class（非几何）、以及旧 304/305 说的「第二份 18 几何」。
7. **◇ 一句话**：**打 v2 全量 + 52 B（不要 map18）**，按 REC 看画面；这是当前唯一把「id18 h2v2 残账」一次清干净、信息值最高的一枪。**别把「画面正常」当成功**：A2/B-full 都证明了 fatal 仍可独立存在；下一步仍需拆 TG/body/fatal。

---

## 1. 「id18 在 SDM18=h1v3 之后还按 h2v2 算」的逐项账本

### 1.1 账本总表（=HC §2 的核实版；★=本轮要补）

| 项 | 现态/旧值 | 应改成（h1v3 / S9 #19） | 地址 | 裁 |
|---|---|---|---|---|
| **SDM18 body 192 B** | stock `9e1590d2…`；h2v2 | v1 已写：sha16 **`a959e266671149ac`**；44 u16/192 B（保留 +0x08/+0x68/+0x70 三 S5 指针） | `0x4_1EAF9960`（file 0x20C3960） | **已跟**，不动 |
| ├ Hwin/Hstart/Vstart/Vwin | 3042/10/26/1718 | 6084/20/232/1138 | body +0x14/16/18/1A | 已跟（`0x14 3042→6084`…） |
| ├ Htot/Vtot/Vtot2/stride | 3052/1730/1750/1536 | 6104/1370/1370/3072 | body +0x1E/+0x34/+0x36/+0x82/+0x88 | 已跟 |
| ├ Hact/Vact/Hhalf | 3032/1708/1542 | 6064/1136/3078 | body +0x3E/+0x40/+0x42 | 已跟 |
| ├ h/v/h2/v2 | 2/2/2/2 | 1/3/1/2 | body +0x24/26/28/2A | 已跟 |
| ├ +8A/+8E / 二段 area | 0/0 / 全 0 | 1/1 / `+0x9A=6064`、`+0x9C=1138`、`+0x9E=15`…`+0xAC=13` | body +0x8A/+0x8E、+0x9A..+0xBA | 已跟（S9-native 体；`+8A=1`→H=72） |
| **TG18 ×4 头 + 4×888 B** | 616/616/2600，S5 888；4 ptr→old | v1 已写：5994 851/869/1882、5000 534/1062/2248、4795 595/1001/2336、4800 595/1001/2350；linebase 200；4×888=S9 4 块；ptr→`0x4_1CA37BD0/1BF8/1C20/1C48` | TG ptr `0x4_1EAFAC58/68/78/88`；头/载荷 cave `0x4_1CA37BD0…` | **已跟**，不动 |
| **VdOut[18] 44 B** | `(18,0,0,3042,8,26,1716,2536,512,26,8)` sha16 `af161c…` | **`(18,0,0,6084,18,232,1136,0,6104,224,6)`** sha16 **`870fd6ee…`**，hex 见 §5 | file `0x20BB598` / **PA `0x4_1EAF1598`** | **★ 52 B 之 1** |
| **bigcfg slot11 4×H_total** | `0x0BEC`(3052)×4 | **`0x17D8`(6104)×4**（LE `EC 0B`→`D8 17`） | **PA `0x4_0FA6B9CA/9EA/A0A/A2A`**（RTOS file `0x1459C0+0xA/2A/4A/6A`） | **★ 52 B 之 2** |
| **map18 1 B** | `0x1A`（→handler 0x97A504→**w21=19**） | HC 说 →`0x03`（→w21=25 / ims25） | PA `0x4_1EAF0DDA`（file 0x20BADDA） | **✗ 不要改（v2 态）**，见 §1.4 |
| **ims18 / preset19** | id 未换（仍 18）→ preset19/ims 原套（MDSEL57…） | 不动（身份级，非几何；无 0x37C 门） | — | **不动** |
| **CE case18 w20** | v2 已 `0x177`(375) | 无需再改 | PA `0x4_1D3B154C`（file 0x97B54C） | **已跟**（v2 #28）；w19 自动=568，w21=19（map18 未改） |
| **desc11 40 B** | `0x1EAFBDD0, 0, 0x0FA6B9C0, 0x1EAF3140, 0x1EAF3120` | 不动（纯指针；无几何） | file `0x20C4668` / PA `0x4_1EAFA668` | **不动** |
| **area/win/class** | area `0x1EAF3120`、win `0x1EAF3140` 24 desc 共用；静 area.size=16，live 4164 非模板；class 块也不按几何变 | 不动 | — | **不动**（area.size/LHSIZE 已实测否掉：PHASE_REPORT §3.2） |
| **VFR 12×rec ptr** | 旧 4800 头 | v2 已写 12 条→`0x1CA37C48` | PA `0x4_1EAFAD68…AE70` | **已跟**（v2 #30–41） |
| **VFR 12×extra** | `0x1EAFB8A0..B950` 未动 | v2 没动、v37 同构也共享 4800 头 | file `0x20C58A0` | **○ 未证**；不是已知 h2v2 几何，但若余花可查 |
| **T1[42]/T1[46] class** | `0x40000005`(video) / `0x1000000E`(live) | 未改 | PA `0x4_1EAD4A38` / `0x4_1EAD4A48` | 非几何；fatal 候选（未验） |
| **encoder / 文件宽** | 无按 id 的几何；文件恒 1920×1080（ISP 出） | — | — | **不是账本**（`offline_record_width_remainder`） |
| **4×SPI 186 表 / descriptor / ROI / ims hooks** | v2 已写 | — | — | 已上，不动 |

> 余项核对：`T0[42]=18 / T0[46]=10` 为 v2 态（未动）；4 行 param（row66/67/94/95）v1 已回 stock；`param[7]`、5400 阈值、hdr a0/b0、`0x10FA552B0` 缓存均按 v2 约定不动（非 h2v2 几何）。**未找到别的「按 id18 的 h2v2 几何表」。**

### 1.2 bigcfg slot11 的核查（本轮新读）

- slot11 `0x1459C0` sha16 `b69dc1d138452f37`（V3.7 同值）；**slot19（SDM10，`0x148340`）与 slot4（SDM23，`0x143570`）sha16 都是 `ea21491b638b1084`**，4×H_total 都=6104。
- slot11 vs slot19 **全 0x530 B 只有 32 B 差**：4×H_total（8 B）+ `0x208/0x20C/0x210` 3 个 u32 的 `0x0F→0x00`（3 B 变）+ `0x263..0x277` 21 B 索引/置换。**只有 H_total 是已知几何**；其余 24 B 语义○——若 52 B 仍花，可备「**整槽 slot11 ← slot19 0x530 B**」。
- **A2 的 bigcfg=6104 是借来的**：clone18b 的体里 `desc_ptr` 指向 SDM10 的 descriptor slot19（`+0x10=0x0FA6E340`），所以当时并未改 slot11，而是直接绕过了 slot11。v2 的 a959 体把 3 个 S5 指针**留在 SDM18 自己的 desc11**（`+0x10=0x0FA6B9C0`）⇒ **v2 必须自己改 slot11**。二者不矛盾。

### 1.3 谁还在算/存旧几何（读者侧；确认没别的）

- **宽/采集源**：`0x8AE420` 与 `0x8AE474..` 直接读 SDM `+0x3E/+0x40`×h/v → 换 body 后＝6064/1136，**没有第二份缓存**（HC §1.2）。
- **H_win 的读者只有两个**：`0x97C708`（plan builder→planB）与 `0x97E190`（VdOut 表→descB `0x1_0FA66C70`）。前者读 SDM 新值（6084）；后者读的 VdOut18 是 52 B 里的那一项。
- **area/LHSIZE**：实测模板 16/0 不是 4164 持有者（PHASE_REPORT §3.2 已否）；`area` 是共享/运行期块，不是 per-id。
- **encoder/文件宽**：没有按 id 的几何，文件恒 1920×1080（ISP 出，`offline_record_width_remainder`）。
- **还没解释的老副本**：304/305 的「录制路还持有一份 18（3032）」；613 静态排掉 movie ctx 几何副本、但留 `movie ctx+0x78 drive_info eSM=42`、快照 +0x94；VFR extra 12 条（○）。这些是 52 B 之后的残余候选，不在账本内。

### 1.4 为什么 map18 在 v2 态不能改（本轮新增，关键）

- `map` 表 `0x20BADC8[18]=0x1A` → `0x97A470` 里 `ldrb` 得 26 → `0x97A49C+4*26=0x97A504`：`mov w0,#0x13` ⇒ **w21=19**。
- 改成 `0x03` → `0x97A49C+12=0x97A4A8`：`mov w0,#0x19` ⇒ **w21=25**。
- w21 在 `tg_ims_ctrl` 被写入请求 `+8`（`0x97B430 stp w21,wzr,[x0,#8]`）。v2 的整套 S9 机制是：`SDM18→w21=19→ims_set_mode idx19（跳表 0x1E7ED3C0）→槽 0x1D1731C8→0x1E7EFDC0（186 项 SPI 表）`（OE §2.3 ◆）；caveCr 也以 `req[+8]==19` 为门。**map18=3 ⇒ w21=25 ⇒ 186 表与 caveCr 全不生效** —— 等于把 v2 拆了。
- A2 时的 map18=3 是「跟 SDM10 的 ims25」的旧栈选择（当时没上 186 S9 表），不可照搬到 v2。

---

## 2. A2 旧账校准：它到底改了什么

| 项 | A2 时的实际（12-12 晚，361+E1/E2/G2NOP；T0[46]=10、T0[42]=18） | 依据 |
|---|---|---|
| 底 | 361 基线；clone18b：SDM18 `[+0x08..+0xC0)` ← **SDM10 h1v3**（12-12 的 canonical/当时体，**不是** v2 的 a959；H 后来被复算为“错样本”）；**`desc_ptr→SDM10 desc slot19` ⇒ bigcfg 槽19=6104** | 604/605；`sdm18_h1v3_revisit` |
| **+VdOut18** | 44 B：old→`(18,0,0,6084,18,232,1136,0,6104,232,26)`（**361 型尾 232/26**，不是 224/6） | 605 §三；687 §1.1 |
| **+map18** | 1 B：`0x1A→0x03`（→w21=25→ims25） | 605 §三 |
| **TG18** | **stock 未动**（616/616/2600） | 605 §三 |
| **bigcfg slot11** | **没改**（仍 3052；被 desc_ptr→slot19 绕过） | 605；608 §三 |
| desc slot11 / area / CE | 没改；CE 当时留 0x16D | 608 §三 |
| 结果 | **录制画面显示正常**（687 原话「录制画面显示正常」），但 REC **仍 ~1 s fatal**，无救 | 687 §1.3/§1.1；443 §119.11.2 |
| 资料 | 443 §119.11.2 只有一句总括（「A2（VdOut18+map18）画面正常仍 ~1 s fatal；B-full 仍 fatal」）；605 §三=设计、§四=clone18c 包；608 §三/§8=B-full 与「未补 bigcfg slot11」的注 | — |

**校准要点（别过度读 A2）**：

1. **A2 不是「VdOut18 单变量」**：VdOut18 与 map18 同批；且 clone18b 已带 desc_ptr→slot19（=bigcfg 6104）；TG18 stock；体是旧 SDM10 h1v3 而不是 a959。**把 A2 的「画面正常」全记在 VdOut18 头上不成立**，也不能直接当作「v2+53B 一定行」。
2. **A2 的反向价值更高**：它是「**画面**与 **fatal** 可拆」的直接证据（画面正常仍 fatal）。HC 把 70% 概率押在 id18 配套族，但它最多只说明「画面」的候选；**fatal 仍应单独立项**。
3. **B-full（608 §8，另一栈 D1）确实把「desc slot11←slot19 + bigcfg slot11 3052→6104 + TG18←TG7」都补了 → 仍 fatal**（「补 bigcfg slot11 仍不能通过一致性检查」）。这不能否掉「52 B 修花屏」（B-full 的 D1/T0[46]=7 栈不同，且未报「画面」结论），**但它再次说明 52 B 不可能顺带修 fatal**。
4. 608 §8 说 B-full 的 bigcfg 是「+0x0A/+0x2A u16 3052→6104（或整槽）」，只提到两处——若当时的 8 B 只改写了两处，则与本次 4 处不一致；**下一枪按 4 处全改**（我们复算 4 处都是 0x0BEC）。

---

## 3. 为什么「预览不花、REC 才花」→ 53B 只在 REC 后有意义

- **◆ PM §0.2**：预览 59.94p 始终是 **eSM46→T0[46]=10→SDM10-A T-D（没被动过，正常/不花）**；**一按 REC 才切 eSM42→T0[42]=18→SDM18(a959)** → 整屏花 → OSD117；fatal 后回 eSM46/lastSDM10。
- ⇒ **预览根本不读 id18 这一户的 VdOut18/bigcfg slot11/CE case18**（它读 id10 的那套，361 已对齐）；v2 把 SDM18 本体+TG 改了，预览也看不见。REC 启动后才把 eSM42→SDM18 的 h1v3 几何交给下游，id18 的旧账本这时才被消费。
- **推论**：
  1. 「切 60p 预览正常」**不能**用来判「SDM18 h1v3/v2 包没事」；
  2. 53B 的效应**只会在按 REC 后出现**，测试不可省 REC；
  3. 若未来「切 60p 就花」则不是本 id18 残账族（而是 v2 的 186 表/hook 等把 preview 路径也影响）——回 `offline_reboot_cause` 的 caveA/caveCr 分支；
  4. 同理，**预览满幅**不能证「52 B 生效」；要读 id18 自己的记账（plan key=18、descB）。

---

## 4. 若补 52 B 还花 → 20% 回退分支怎么查

**先分「没生效」vs「了无效」**：回读 ① `descB+0x18`(H_win)=**6084** 且 plan key=18（非 18 时 6084 可能只是 id10 的旧值）；② bigcfg 4 值=**0x17D8**；③ VdOut18 sha16=`870f…`。全对才进入下面。

| 顺序 | 候选 | 怎么打（单变量） | 判读 |
|---:|---|---|---|
| 1 | **S9 TG/888（20% 的一半）** | 保留 a959 体 + 52 B，**把 4 个 TG ptr 回 stock**：`0x4_1EAFAC58←0x1_1EAF37C8`、`…C68←0x1_1EAF37A0`、`…C78←0x1_1EAF3750`、`…C88←0x1_1EAF3778`（旧 616/616/2600 + S5 888 随之回来，v2 的 cave 数据还在但不被指）。 | 花消/转半幅 ⇒ **S9 TG 是罪**（真 h1v3 行时序走不通→回 triad/旧路）；仍花 ⇒ 体或别处。 |
| 2 | **S9-native body 形（20% 的另一半）** | 体换 **SDM10-A triad** `404b57d21db7ed56`（+8A=0,d1=d2=12,H=94,7C=0；**保留 SDM18 三指针** `+0x08/+0x68/+0x70`）+ 52 B + stock TG（=D1f 式）；即 `offline_sdm18_h1v3_revisit` §3 的 canon。 | D1f 曾「取景正常、录花屏」⇒ 若此时预览/画面好，问题锁定在需要 h1v3 的「真行时序」；若仍花 ⇒ 别处。 |
| 3 | **bigcfg 整槽** | 若 1/2 均否，且 52 B 回读对：把 **slot11 整 0x530 B ← slot19（slot4 同）**（32 B 差：4×H_total 8 B + 0x208/20C/210 3 B + 0x263–277 21 B）。 | 只当「H_total 不是唯一有害字段」的验证。 |
| 4 | **VFR extra 12 条** | `0x1_1EAFB8A0..B950`（16 B 级 VFR 定时）v2 只改了 12 个 rec ptr，没改 extra（v37 也共享 4800 头，○）。 | 若 VFR/慢动作档花、常速不花才像它；本轮不首投。 |
| 5 | **T1[42] class / 行身份 / 第二份 18 几何** | `T1[42] 0x40000005→0x1000000E`（U14，仅诊断）；304/305 的「录制路还持有一份 18（3032）」；613 已静排 movie ctx 几何副本，但 `movie ctx+0x78 drive_info eSM=42`、快照 +0x94 仍在。 | **fatal 线**，不是花屏线；先只读，别再叠变量。 |
| 6 | **app 外消费者** | CE/IEFW/RTSP/编码器/RTOS 的 DMA 描述符不在此 app 镜像；静态负结论只覆盖 app。 | ○ 边界，不吹。 |

> 20% 源的原文：HC §0.7 ② = S9 TG 851/869/1882+4×888 或 S9-native body 形（+8A=1/H=72）。A 枪（S5 TG+body）/B 枪（S9 TG+triad）各单边仍雪，所以这两项必须**二分**；不要一次又改 200 B。

---

## 5. 下一枪完整补丁单（推荐：v2 全量 + **52 B**，不是 53 B）

前提：`v2_apply_20261221.py` 的 v2 全量已在 DRAM（含 186 表/desc/cleanup/caveA/caveCr/ROI 0x177/12×VFR；**`map18` 留 0x1A**）；中间不拔电。

### 5.1 写前读（不符则停）

| 读 | 地址 | 期望 |
|---|---|---|
| VdOut18 sha16 | PA `0x4_1EAF1598` 44 B | `af161c6e6d8aad94` |
| bigcfg 4×u16 | PA `0x4_0FA6B9CA / 9EA / A0A / A2A` | `0x0BEC`×4 |
| map18 | PA `0x4_1EAF0DDA` | `0x1A`（**写后仍 0x1A**） |
| v2 已落的 4B | PA `0x4_1D3B154C` | `f42e8052`（`mov w20,#0x177`） |
| SDM18 sha16 | PA `0x4_1EAF9960` 192 B | `a959e266671149ac` |
| TG ptr×4 | PA `0x4_1EAFAC58/68/78/88` | `0x4_1CA37BD0/1BF8/1C20/1C48` |
| plan key（REC 后/能读时） | `0x4_0FA66BB8+0x14` / `0x4_0FA66A78+0x14` | **0x12(18)**；**若不是 18，descB=6084 不能当 VdOut18 生效的证据** |
| descB H_win | `0x4_0FA66C88` u16 | 写前（key=18）**3042** → 写后 **6084**；`0x4_0FA66C74` 应 6104 |
| 其他 | `lastSDM 0x4_0FA66970` / `eSM 0x4_172BDBC4` | REC 时 18 / 42；CE 记录 `0x4_0FA66978+0x10`=0x177、`+0x12`=0x238(568)、`+8`=19 |

### 5.2 两个写（52 B；DRAM，可回滚）

**① VdOut18 44 B @ PA `0x4_1EAF1598`（file `0x20BB598`；VA `0x1_1EAF1598`）**

- old u32×11：`(18, 0, 0, 3042, 8, 26, 1716, 2536, 512, 26, 8)`；sha16 `af161c6e6d8aad94`；hex `120000000000000000000000e20b0000080000001a000000b4060000e8090000000200001a00000008000000`
- **new u32×11：`(18, 0, 0, 6084, 18, 232, 1136, 0, 6104, 224, 6)`；sha16 `870fd6eefc07af13`**
- **new hex（44 B）：`120000000000000000000000c417000012000000e80000007004000000000000d8170000e000000006000000`**
- 变 8 个 u32（12 B）：`[3] 3042→6084`、`[4] 8→18`、`[5] 26→232`、`[6] 1716→1136`、`[7] 2536→0`、`[8] 512→6104`、`[9] 26→224`、`[10] 8→6`。
- 次选（若主选仍半幅/颜色但 A2 曾用）：361 型尾 `[9]/[10]=232/26` → 改 `0x4_1EAF15BC` u32 `224→232`、`0x4_1EAF15C0` u32 `6→26`（sha16 `486441b6ddf31c2b`）。

**② bigcfg slot11 4×u16（8 B）**

- `0x4_0FA6B9CA`、`0x4_0FA6B9EA`、`0x4_0FA6BA0A`、`0x4_0FA6BA2A`：各 `0x0BEC`→**`0x17D8`**（LE `EC 0B`→`D8 17`）。

**③ 不改**：`map18`（0x1A）：**不要** 0x03（§1.4）；CE w20（已 0x177）；desc11 40 B；area/win/class（area 已否，模板 16 不是 4164）；T0[42]=18/T0[46]=10；SDM18 body；TG ptr/888；4×SPI/ROI/hooks/VFR 12 ptr。

### 5.3 写后判读

| 现象 | 读 | 结论/下一步 |
|---|---|---|
| **花消失、满幅** | plan key=18、descB H_win=6084、bigcfg=0x17D8 | id18 h2v2 配套 = 画面根因（方向成立）；**仍看 fatal**（A2 曾「正常仍 fatal」）→ 转 fatal 线，不庆祝 |
| **花变「左半/半幅/窗错位」** | descB=6084 已变 | VdOut18 生效；下一步**单改 bigcfg**（或反向）；不要同轮再改 TG |
| **仍整屏花** | 回读全对（尤其 plan key=18） | 转 §4 的 TG/888 vs body 二分；若回读不对→先重打/查写序（icache/flush、plan 重建） |
| **fatal ~1 s** | 0x37C/OSD117 | 与花屏独立（A2 旧证）；立刻回滚/断电，fatal 另案 |
| **只变颜色** | — | VdOut 已生效但尾 224/6 不合 → 试 232/26 次选 |

### 5.4 回滚

写回 VdOut18 原 44 B（sha16 `af161c…`）+ 4×u16 回 `0x0BEC`；map18 从未动。DRAM-only，拔电即回 stock（v2 亦失）。**先回读 old 相符再写。**

---

## 6. 未决 / 边界（○）

- **bigcfg H_total 的消费者未闭合**：c1 verify 只追到 CE dispatcher `0x1013950`→expander `0x100d970` 的 LVDS type0 支（24 class 静态 type=1，不可达）；即使活，写的是 EAB 同步字不是宽（◇ 1.5–2/10 旧打分）。**598 D1c 的「3052→花、6104→正常」是相关性先例**；HC 把 70% 押它，机制未证。
- **VdOut18 的机制**只到「0xA8 输出窗模板→descB」；历史 375/365/386 单改 VdOut18 不翻盘；A2 的「画面正常」与 map18 / desc_ptr 借 slot19 混在一起。**它是不是整屏花的因，纯静态不能裁，只能靠 §5 的真机一枪**。
- **A2 的体不是 a959**（12-12 SDM10 h1v3，h 错样本），因此 A2 的「正常」不能外推到 v2 的 S9-native 体。**20% 的 TG/body 仍实打实未拆**。
- **VFR extra 12 条**（`0x1_1EAFB8A0..B950`，16 B 级 VFR 定时）v2/v37 都没动，值是否随新几何有效 ○。
- **T1[42] class（video）/T1[46]（live）**、行 f4/param 声明、`0x83EA80` 行身份、`0x83ECB0` validate 等是 fatal 线的旧候选，不是几何残账，**不得混进 52 B**。
- 所有概率为主观；未读任何真机新字节；未连相机/未跑 QEMU；未改 NAND/DRAM/镜像。只写本文件。

---

### 附：可复算的一行命令（只读）

```
# VdOut18 old (44B) -> 目标新 44B
python3 -c "import struct,hashlib;b=open('work/compress_pr_app.bin','rb').read();v=b[0x20BB598:0x20BB598+44];print(struct.unpack('<11I',v),hashlib.sha256(v).hexdigest()[:16])"
# bigcfg slot11 old ×4 (RTOS file 0x1459C0+0x0A/2A/4A/6A)
python3 -c "import struct;r=open('work/emuhandshake/x27/rtos_x27.bin','rb').read();print([hex(struct.unpack_from('<H',r,0x1459C0+o)[0]) for o in (0xA,0x2A,0x4A,0x6A)])"
# 0x97B54C 的同一 4B（case18 w20）；0x97B584 是 case17 的 0x171（旧审计行应作废）
python3 -c "from capstone import *;b=open('work/compress_pr_app.bin','rb').read();md=Cs(CS_ARCH_ARM64,CS_MODE_LITTLE_ENDIAN);print([ (hex(a), next(md.disasm(b[a:a+4],a)).op_str) for a in (0x97B54C,0x97B584)])"
```
