# 离线 · 工厂/调试模式入口盘点：对 AF / 60p PDAF 有什么可用

> 日期：2026-12-18　类型：**纯离线只读**（未连相机、未跑 QEMU、未改镜像、未写 NAND/EEPROM；只写本文件）
> 问题：把「工厂/调试模式」类资料翻一遍，找出对 **60p PDAF/AF** 有用的东西。
> 证据级：**◆** 逐指令/逐字节/实测直读｜**◇** 多源自洽强推断｜**○** 未闭环/未查到｜**⛔** 红线
> 坐标：未注明均为 `work/compress_pr_app.bin`（36,160,000 B）**file 偏移**；`VA = 0x11CA36000 + file`；`PA = VA + 0x3_00000000`。
> 本报告只汇总既有报告与 `work/` 产物，不新增实验、不新增反汇编结论（除明确标注的推断外）。

**检索范围**：`analysis/*.md` 全量关键词扫描（`factory/FACTORY/rec_test/KFA/LCF/AF/校准/calib/自检/self test/debug/test mode/工場/調整/検査/service`；当前 914 篇）+ `work/round11/*.md`（271 篇，含 93 篇 `offline_`）+ 关键 `work/` 数据（`weird2/factory_region.txt`、`mov_console_wire/recmodes.csv`、`resmap/*`）。命中并精读：135/130/153/208/140/372/413/214/156/831/833/834；60p/SDM 交叉 143/288/340/653 与 `30p_vs_60p`。

**读之前先记住一句**：本报告里的 `keytest`、`keytest call`、`keytest rec_test` 等都是 **QEMU 里我们自己的接线补丁**（`work/mov_console_wire/`）才有的；**零售真机没有这些入口**。凡是"能不能真机试"一律按真机 stock 状态回答。

---

## 0. 一页纸结论（先看这一屏）

1. ◆ **没有"能直接跑 AF / 强制 AF 模式 / 校准 AF"的工厂入口。** `rec_test` 有 6 个"对焦/镜头相关"项，但它们全部不调用 AF 算法：6 个函数的全部 `bl` 落进 AF 模块区 `file 0x300000–0x3B0000` 的为 **0**（834 §3）。没有 `af_*` 测试入口、没有 AF 自检套件、没有 AF 调试控制台。
2. ◆ **`rec_test 1` 名叫 `auto_focus` 但不是 AF 闭环**：它改 EEPROM 活动副本 `0x29D9` / `0x189BA`（u8：1→2→3→2→3→0；u16：2→4→0）并反复发 RTOS 命令 3，是产线状态/校准切换。**真机禁跑**（834 §1.1）。
3. ◆ **`rec_test 23`（factory_inspection）是 23 种产线校准/检查**：其中 15 `KFA_MODE1`、16 `KFA_MODE2`、17 `LCF1_ADJ`、18 `LCF1_ADJ_SP`、19 `LCF1_CHK`、20 `LCF2` 被 834 归为"对焦/镜头相关"（另有 21 SEN、22 XTK_ADJ）；但 **KFA=？LCF=？ 固件没有展开**（○）。能证到的只有行为：KFA_MODE1/2 写码 `0x1050D/0x1050E` 后走命令 `0x3D→0x24`；**LCF1_ADJ_SP 直接改 EEPROM 活动副本 `0x18820–0x18824`**。⛔ 真机绝对不要跑 23（含 17/18）。
4. ◆ **`rec_test` 入口本身不可达**：`rec_test_main = file 0x8553A0` 全镜像 0 引用（BL/指针/ADRP/编码 4 类全 0），只能从 T-Kernel DTQ 113 进入；而能发合法测试命令的只有它自己（140 §3.5、833 §5）。
5. ◆ **其它"孤儿控制台"也是 0 引用**：`mov`（`0x7E44E0`/`0x7E0B20`）、`smu64`（`0x4FD170`）、`smu`（`0x4FCE30`）、`hdmi`（`0x6E5690`）、`mbm`（`0x8D1950`）、`dfs`（`0x509760`）、`TEST CONSOLE`（`0x6FEE70` ← `0x977A50` ← `0x4FE070`）——都要靠 **QEMU 运行时接线**（我们的 `keytest` 分派器）才跑得起来（831 §3.3、833 §2）。
6. ◆ **`streaming 16 档` = 16 个 `mov transmit` 的 RecMode（0x271–0x282 / 625–642）**：AVC/HEVC 的 qfhd/fhd/hd 60/30 hi/lo 流编码档；`mov_mode_streaming=1`；16/16 冷启动 `transmit Start complete`（833 §9.1）。**不涉及 eSM/SDM 读出**，没有证据改变传感器读出 → 不是"另一条 60p 路径"。
7. ◆ **隐藏 RecMode 15 档**：13 个已定 RecMode；**其中 7 个是正常菜单档**（`4k60p200T/600T/800T` = C4K 60p 200/600/800Mbps、`Proxy`=UHD 200M、`ProxyEnc`=UHD 800M、`prores_c4k`、`mp4lite`），2 个是"平台共享、本机不列"的 150Mbps 档（`qfhd60mov 0x2CF`、`qfhd60mp4 0x29A`），**4 个无 selector / 无菜单 / 无 PTP 门**（`prores 0x3F7`、`raw 0x3E5`、`ProxyProres 0x3EF`、`ProxyAsura 0x2CE`）（830 §1/§3.2/§5）。它们只是编码/码率/分辨率档，**没有证据换 SDM**。
8. ◇ **60p / SDM 的已知图景**：FULL 1920×1080 59.94 = `eSM42 → SDM18`（h=2,v=2，无 PD；另一个 MP4 行 `eSM46 → SDM7` h=2）——**h=2 片内相加把相位加没了**，这是全幅 1080p60 无 PDAF 的直接原因（143 §1、288、340 §4.3）。**APS-C 1080p60 / 4K60 / C4K60 = eSM30 → SDM13（h=1）**，本来就有 PDAF（288）。全幅 60p 且 h=1 的只有 **10 行小表**里的 **SDM11（6064×2360，4K 宽幅，◇ 推测）** 与 **SDM23（6064×4026，6K 3:2，v=3）**（340 §4.2/§4.3）。**哪条 RecMode 对应 SDM11 还没绑（○）**——这是本轮留下的最值得离线追的一条线索。
9. ◇ **能看到"视频流/输出状态"的入口**（都只在 QEMU 接线后可调）：`voul/voue/vout/vouw`（VOU 寄存器）、`planel/planee/planet/planew`（20 个 plane 位/同步位）、`avio_print`、`hdmi get power/format`、`smu64`/`mbm` 的 UsedList/FreeList/PageInfo、`mov rec start`/`transmit` 的状态字与 `RecMode` 17 字段 dump（833 §9.4、829 §4）。**没有 AF 调试输出**；`mov play` 需要可播媒体（当前 `0025` 失败）、`sview` 分支不存在（833 §9.5/§6）。
10. ⛔ **真机红线**：`rec_test 1`、`rec_test 9 rom_write`、`rec_test 23`（含 `LCF1_ADJ_SP` 写 EEPROM `0x18820–0x18824`、`XTK_ADJ`）、HJ Shell 的 `write_ow/write_fix/write_adj/write_exp/write_temp/write_rom`、`eb/ew/ed/eq`（任意内存写）、`wr/rd`（文件回写）、服务菜单的 `RESTORE_ADJUSTMENT`/`EXE_CAMERA_ADJUST`/`EXE_FACTORY_SETTING`/`SET_MODEL_INFO`/`DEVICE_TEST`、`smu64` 3–6/10 与 `mbm` 3–10 的分配释放、`hdmi vif`/`testcon` 未知套件。**唯一的真机"可试"是正常菜单/正常 AF 的只读观测；工厂/调试入口里没有一条适合真机点。**
11. ○ **下一步（都不需要真机）**：①把 `4k60p200T/600T/800T/Proxy/ProxyEnc` 这些 RecMode 的 selector case → 容器行 → eSM 映射查清，看是否落在 SDM11/13/18；②查 `SERVICE MODE` 菜单的 `MEDIA/PLAY/REC/SELF TEST` 是否就是 `rec_test` 的挂接点；③追 RTOS 侧命令 `3 / 0x1F / 9 / 0x3D / 0x24` 的 handler 语义，回答 `rec_test 1/23` 到底在动什么。

---

## 1. 五问五答（与任务书逐条对齐）

| 问 | 一句话答 | 证据 |
|---|---|---|
| 1. 工厂/调试入口清单？ | 见 §2 总表：HJ Shell、TEST CONSOLE、rec_test、mov 控制台、smu64/smu、mbm、hdmi、dfs、服务菜单 16 事件 + 4 个自检项、facteth、gmw、170 条外部命令/45 个 handler、sfw_FrontFactory_*、adj_*。**全部是孤儿/未接线，只有服务模式是现成可达**。 | 140/831/833/834/214 |
| 2. 有 AF/对焦相关吗？能干嘛？ | **没有直接跑 AF 的**。`rec_test` 6 项：1=EEPROM 状态切换、13=peaking、14=focus assist UI、21=LANC 镜头命令、22=MF 镜头驱动、23=工厂校准（KFA/LCF）。**不能强制 AF 模式、不能看 AF 状态、不调用 af_* 算法**。KFA/LCF 是工厂调整，未证与 AF 算法有关。 | 834 §1–§3 |
| 3. 60p/视频格式相关？能提供"另一种 60p"吗？ | `streaming 16` 是编码/传输档，`隐藏 RecMode` 是编码/码率/分辨率档。**都没有证据换 eSM/SDM**。已知 h=1 全幅 60p 只有 10 行小表的 SDM11/SDM23；APS-C 60p 是 SDM13（h=1，本来有 PDAF）。隐藏档不是另一条 h=1 60p 路径；是否有个别档落到 SDM11 仍未查（○）。 | 833 §5/§9.1、830、143、288、340 |
| 4. 哪些入口可能看"正常视频流状态"？ | VOU/plane/AVIO dump、`hdmi get`、smu64/mbm 内存池表、`mov rec start/transmit` 状态字 + RecMode 17 字段 dump；**全部 QEMU-only**；没有 AF 调试输出。`mov play` 需可播媒体（现在 0025 失败）；streaming 只拿到 "Start complete"，无客户端/编码回调。 | 833 §9.4、829 §4、831 |
| 5. 有用/可试 vs 看着有用其实没用 / 不能碰？ | 有用（QEMU 读状态）：`rc` getter、RecMode dump、VOU/plane、smu64/mbm 列表、hdmi get。没用：streaming 16 对 AF、隐藏档对 SDM、facteth、gmw、dfs、testcon。不能碰：写 EEPROM/校准/任意内存/服务调整（§8 红线）。 | 本报告 §7–§8 |

---

## 2. 入口总表

> "对 AF 有用?" 只问**对 60p PDAF/AF 研究**有没有直接帮助；"真机可试?" 按 **stock 真机**（无 QEMU 补丁、无固件改动）判断。
> 所有 file/VA 行都是 `work/compress_pr_app.bin` 的口径；"0 引用"= 831 的八类引用扫描（BL/B/cond/CBZ/TBZ + u64 + u32 低字 + ADRP+ADD/LDR）为 0。

### 2.1 控制台 / 测试台

| 名称 | 入口（file / VA / 触发） | 功能 | 对 AF 有用? | 真机可试? |
|---|---|---|---|---|
| **HJ Shell v0.02** | `file 0x6FDD50` / `VA 0x11D133D50`；T-Kernel `TSK1119`（id 0x77），创建点 `0x7647EC`；stdin 对象 `0x116BB8778`、console `0x116BB8810` | 185 条命令（15 内置 + 170 外部）：`script/wait/echo/ls/view`、XMODEM `rx/sx`、断点 `brklst/brkrsm/dbgon/dbgprint`、**`write_ow/fix/adj/exp/temp` + `write_rom`**、`db/dw/dd/dq`、`eb/ew/ed/eq`、`wr/rd`、`voul/voue/vout/vouw`、`planel/...`、`avio_print`、`hdmi_raw` 等（372 §③） | 无 AF 专用命令；但**内存/寄存器/ VOU dump 是唯一"能看到状态"的通用面**（QEMU 里被 833 借用） | ❌ 不可达：任务 `attr=1` 不自启、`0x6FDD50` 无调用点；只可能物理 UART（未验证）。改固件接线 = ⛔（loader1=s3 无救援） |
| **TEST CONSOLE** | `file 0x6FEE70`；经 `0x977A50`（trampoline）← `0x4FE070`（0 引用）；suite 指针运行期 `0x10FA66600`（镜像外） | `-- TEST CONSOLE - MAIN MENU --`，`(R)un all/(S)elect suite/(L)ist suites/(Q)uit`；suite 表运行时传入，内容静态未知（831 §3.3 C7–C9） | 未知；无证据含 AF suite | ❌ 不可达；suite 表在镜像外。不建议先投入（831 优先级 P3） |
| **rec_test** | `file 0x8553A0` / `VA 0x11D28B3A0`；DTQ 113→114；worker `0x854EA0`、TaskMain `0x8550C0` | **25 个分派槽 / 24 个有效号 / 16 空槽**；23 种 `factory_inspection`；RAW dump 到 `a:\RAW_1.BIN` 等（833 §2/§3） | ⚠ **6 个"对焦/镜头"项（1/13/14/21/22/23）**，但 0 个调用 AF 算法（834 §3）；不提供 AF 状态 | ⛔ **绝对禁跑**（1/9/23 写 EEPROM/校准）。入口本来也不可达 |
| **mov 控制台** | `file 0x7E44E0` 顶层 / `0x7E0B20` 分派（约 12.5 KB，179 处 strncmp） | 5 组：help / play / sview / rec / transmit；19 条 usage；**15 隐藏录制档、16 streaming 档、RecMode 17 字段 dump 探针**（828 §2） | ❌ 只决定编码/码率/分辨率；无 AF | ❌ 不可达（顶层 0 引用）；需 QEMU 接线。真机改固件接线 = ⛔ |
| **smu64** | `file 0x4FD170` / `VA 0x11CF33170` | `0 UsedList / 1 FreeList / 2 PageList / 3 Alloc / 4 Release / 5 AllocForReserve / 6 ReleaseForReserve / 10 AutoTest`（833 §9.2） | ❌ 内存池，仅间接 | ❌ 不可达；读 0/1/2 可（QEMU），3–6/10 改池 |
| **smu** | `file 0x4FCE30` / `VA 0x11CF32E30` | 0/1/2 同 smu64 表；9 GetMemoryInfo；11 ReleaseMemory；伴随 `SMU MemLog` `0x11CF330B0` | ❌ | ❌ 不可达 |
| **mbm** | `file 0x8D1950` / `VA 0x11D307950` | `Please Set Mbm` 菜单 0–10：UsedList/FreeList/PageInfo/AllocArea/ReleaseArea/AllocBuffer/ReleaseBuffer/AddRefBuffer/AutoTest；含 RecMode 名字串 | ❌ | ❌ 不可达；0/1/2 只读，3–10 改内存池 |
| **hdmi** | `file 0x6E5690` / `VA 0x11D11B690` | `hdmi dbg`（debug level 开关）、`hdmi get power/format`、`hdmi vif` | ❌ | ❌ 不可达；`get` 只读安全，`dbg`/`vif` 别乱动 |
| **dfs** | `file 0x509760` / `VA 0x11CF3F760` | 编译期 `DFS_TEST_ENABLE=0` 的空壳，只打 `[error] Invalid Command...` | ❌ | ❌ 不可达，无价值 |
| **45 个 0 引用 usage 型 handler** | 例：`0x3D2BE0`(audio_g711) … `0x410A80`(vfr) / `0x410B10`(raw) / `0x410C90`(rate) / `0x98F510`(act) | AVS 显示/音频/LCD/EVF/斑马/波形/向量等调试命令实现；**不是主循环**（831 §3.5） | ❌ 无 AF；个别与视频格式（vfr/raw/rate）有关 | ❌ 不可达；单调用需 QEMU；写类风险自付 |
| **170 条外部命令表** | 表 `VA 0x11FD25D18` / PA `0x4_1FD25D18`（170×0x18）；handler 在 `0x11FC2xxxx`/`0x11CE3xxxx` | 内存 R/W (`db/dw/dd/dq`、`eb/ew/ed/eq`)、`wr/rd`、VOU/plane/AVIO、`hdmi_raw`、EEPROM 写 | ❌ 无 AF；**VOU/plane/AVIO 是看输出状态的唯一现成工具** | ❌ 不可达（表在 app 镜像外；QEMU 里需 `keytest call <handler>` 绕过派发） |

### 2.2 服务 / 工厂 / 自检（非控制台）

| 名称 | 入口 / 位置 | 功能 | 对 AF 有用? | 真机可试? |
|---|---|---|---|---|
| **SERVICE MODE 菜单（postboot1_r）** | `postboot1_r` UTF-16LE `0x5019B0` 起：`ROM BACKUP`、`DSC→SD`、`SDALL→DSC(FORCE)`、`SDALL→DSC(ID CHECK)`、`SDUSER→DSC(FORCE)`、`!→LUMIX`、`ADJFLAG→ALL F`、`STEPMODE→WBADJ`、`WBADJ→STEPMODE`、`SERVICE MODE`、`VER.`、`SCREEN CAPTURE`、**`MEDIA TEST / PLAY TEST / REC TEST / SELF TEST`**（214 §3.2） | 服务/工厂自检菜单；`REC TEST`/`SELF TEST` 名字与 rec_test 很像，**是否真的挂到 rec_test 未证（○）**（413 §2.12 未找到 LVDS 启动路径） | 可能相关（若 REC TEST = rec_test），但**未闭环** | ⛔ 服务模式里不要点 `SELF TEST`/`REC TEST`；只在屏上看、别执行（未知调整动作） |
| **psm 服务菜单 16 事件** | `NET_EVT_SERVICE_MENU_*`（psm `.rodata` `0x9CE70` 起）；`/tmp/NETUTIL_Config_ServiceMode` 写 `1` + dirty → 放行（156 §4.2） | `STANDBY/ASSERT_RESET/EXE_FACTORY_SETTING/GET_HISTORY/BACKUP_HISTORY/GET_MODEL_INFO_LIST/SET_MODEL_INFO/SET_BACKUP_FILE_NAME/GET_BACKUP_FILE_NAME/BACKUP_ADJUSTMENT/RESTORE_ADJUSTMENT/DEVICE_TEST/GET_VERSION_INFO/EXE_CAMERA_ADJUST/UPDATE_STATUS_CAMERA_ADJUST/SET_LAST_WATERPROOF_TEST_DATE`（156 §4.1） | 第 14 项 `EXE_CAMERA_ADJUST` 备注"相机调整（AF/EE）"只是**按名字推断**；无代码级证明是 AF 校准，也未解参数 | ⛔ 不可达（需 root/service 且要往 /tmp socket 写）；`SET_MODEL_INFO`/`EXE_FACTORY_SETTING`/`RESTORE_ADJUSTMENT`/`EXE_CAMERA_ADJUST`/`DEVICE_TEST` 全高危 |
| **facteth 工厂网络测试** | `psm` `PsmThd_FactoryTestMethodForDsc` / `NET_EVT_FACT_ETH`；S5 的 TCP 5325 + UDP 5326/5327 实测在 S5M2X 里**搜不到 5325/5326/5327/facteth 串**（130 #09、95） | 无认证 TCP 命令服务 + UDP 打流/RSSI；S5M2X 触发最后一跳没证 | ❌ | ❌ 不可达 + 暴露面；不要为了它花时间 |
| **gmw 调试命令（postboot1/Rtos）** | `postboot1_r` `0x318540`：`gmw gfxdump/osddump/capture/surface/icon_test/test/dumpvram` | 打印/导出 OSD/GFX surface 到 SD 的 TIF；显示调试（135 #17） | ❌ 与 AF 无关 | ❌ 入口未知；改 postboot1 = 全机风险 |
| **sfw_FrontFactory_*（ISP 前端工厂检查）** | `file 0x20A9E50–0x20AC878`：`...EfcInspectionMain`、`OLN/SAT/TSJ/XTK/Kizu` 等 | EFC/OLN/SAT/TSJ/XTK/坏点检查（153 E02、833 §4） | ❌ 不是 AF；未找到 rec_test 直连 BL | ❌ 无入口；写校准风险 |
| **adj_* 工厂调整模块** | 源码串 `file 0x14F2818` 起：`adj.c / adj_acc.c / adj_batgrip.c / adj_csha.c / adj_kfa.c / adj_lcf.c / adj_raw.c / adj_sshd.c / adj_xtk.c`（153 E04） | 加速度计、电池手柄、CSHA、RAW、SSHD、XTK、KFA、LCF 的工厂调整 | ◇ **KFA/LCF 可能与镜头/对焦/防抖产线有关，但无 AF 算法调用** | ⛔ 无入口；不要动 |
| **音频/LCD/AWB 工厂校准** | `avio_audio_factory_*`（135 #18、153 E03）、`avio_lcd_driver_fact_wb_*`、`awb_adjust.c` | 音频阈值→EEPROM、LCD 白平衡、AWB 调整 | ❌ | ⛔ 写 EEPROM/校准 |
| **af_pd_debug.c** | `file 0x37E8F0`（`0x1500C18` 1 个 xref） | AF 相位模块内的"debug"文件（含 240p/统计等）；**是内部代码，不是入口，也不是控制台**（133 §2.2、351 §9） | 是 AF 内部，但不是可用入口 | n/a |

**工厂状态门 / 状态串（不是入口，但读资料会碰到）**：`M_FACT_XXX(%u) Missing`（`0x20BA200`，工厂数据缺项，64×0xC 工厂表查不到即报）；`FACT.TXT Restore State Panic`（`0x20B9F30`，从 SD 的 `FACT.TXT` 恢复调整数据的状态机异常）；`Not Service Mode`（`0x20B9F68`）与 `Not M_FACT_SSHD`（`0x20B9F80`）是服务/工厂门禁失败日志；`DIAL TEST STATE PANIC` 在 postboot1 `0x36AD10`（模式盘测试状态机）。这些说明固件里确实有"服务/工厂状态"判定，但**没有给出可从零售入口进入的软件通道**（140 §4、153 D02、214 §3.1）。

### 2.3 不在 170 条内的"另两套独立控制台"

- `TEST CONSOLE`（372 旧稿曾记 `file 0x6FF040`；831/833 的当前口径是 `0x6FEE70`，本报告以后者为准）：见上表。
- `mov` 电影控制台：见上表。
- 二者都没有在 170 条外部表里；也都没有任何静态调用点（831 §3.3）。

---

## 3. rec_test 专题

### 3.1 25 个分派槽（833 §2 勘误后的编号）

| # | 名称 | file 入口 | 备注 |
|---:|---|---:|---|
| 1 | `auto_focus` | `0x84FEE0` | ⚠ 改 EEPROM 活动副本 `0x29D9/0x189BA` + 命令 3；**非 AF 闭环** |
| 2 | `normal_still` | `0x8548A0` | 静态/连拍 |
| 3 | `multi_expo` | `0x8526A0` | 多重曝光 |
| 4 | `white_set` | `0x855A00` | 白平衡设定 |
| 5 | `sh_burst` | `0x854510` | 快门连拍 `[0:normal 1:pre 2:pre_and_normal]` |
| 6 | `power_zoom` | `0x8527F0` | 电动变焦 |
| 7 | `eco_mode` | `0x850230` | 节能 |
| 8 | `hdr_still` | `0x851880` | HDR 静物 |
| 9 | `rom_write` | `0x854480` | ⛔ ROM 写；禁 |
| 10 | `ss_aperture_preview` | `0x854740` | 光圈预览 |
| 11 | `hdmi` | `0x851790` | HDMI |
| 12 | `color bar` | `0x8500C0` | 彩条 |
| 13 | `peaking` | `0x852730` | 发命令 0x2C→3s→0x2D；UI 显示 |
| 14 | `focus assist mode` | `0x8514E0` | 0=LiveMag/1=MF Assist/2=Digital Scope/3=Mag Check；UI |
| 15 | `hrs` | `0x851AB0` | `[0:tripod 1:handheld]`；**不是对焦项** |
| **16** | **空槽** | `str wzr` | usage 不打印；没有功能（140 旧说的"raw development 空操作"其实是此槽） |
| 17 | `raw development` | `0x8543B0` | `[0:decode_rcm 1:get_detection 2:get_yc]` |
| 18 | `tc in out` | `0x855830` | `[0:out_start 1:out_stop 2:in_start 3:in_stop]` |
| 19 | `lighten blend` | `0x8520B0` | 也是 **RAW dump**：把 `a:\RAW_1.BIN`/`RAW_2.BIN`/`RAW_LC.BIN` 读入并 `save to`（盘符 `'a'` 写死，不是 `C:`） |
| 20 | `mode_change` | `0x852440` | 模式切换 |
| 21 | `lanc_command` | `0x851D20` | 子项 `0=MF test 1=ZOOM test`；LANC 镜头命令 |
| 22 | `mf control` | `0x852340` | `DIRECTPOS`/`STEPS` 两型镜头驱动命令 |
| 23 | `factory_inspection` | `0x850340` | **23 种子项**（§3.3）；全部产线检查 |
| 24 | `mshut_request` | `0x852610` | `[0:close 1:open]` 机械快门请求；关联 `TSKCMD_SYNC_MSHUT_REQUEST` |
| 25 | `prores raw play` | `0x853340` | ProRes RAW 回放/解码测试（`vRecTest_StartTestProresRaw`） |

> 说明：**24 有效号 + 1 空槽（16）**，不是"22 类测试"；这是 833 对 135 的编号勘误。`rec_test_main` 的入口仍未闭环（833 §5、140 §3.5）。

### 3.2 六个"对焦/镜头相关"项：能不能强制 AF 模式 / 校准 / 看状态？

| # | 项 | 实际行为 | 能强制 AF 模式? | 能校准? | 能看 AF 状态? | 结论 |
|---:|---|---|---|---|---|---|
| 1 | `auto_focus` | 写 EEPROM 活动副本 `0x29D9`（u8 1→2→3→2→3→0）、`0x189BA`（u16 2→4→0），每次改值后发命令 `3`（参数 `0x103`/`0`）并等待；基线二者为 0 | ❌ 不写 AF 模式；无 AF 算法调用 | ❌ 不是可理解的对焦校准；是产线状态切换/写校准区 | ❌ 不读 AF 状态 | ⛔ 真机禁跑；不是 AF 测试（834 §1.1） |
| 13 | `peaking` | 打印 `[start] peaking ON` → 发命令 `0x2C` → 等 3 s → 发 `0x2D` → 打印 `[end] peaking OFF` | ❌ | ❌ | ❌ 只是 UI 显示开关 | 仅"显示测试" |
| 14 | `focus assist mode` | `u16[arg+4]` 分支：0 LiveMag、1 MF アシストモード、2 デジタルスコープ、3 倍率チェック；经 `0x850B20` 发命令 `0xB`（含 `u16 0x12C`）+ 子模式辅助；越界打 `Mode is none. End rec_test.` | ❌ | ❌ | ❌ 仅 UI/MF 辅助状态注入 | 仅"聚焦辅助显示"（834 §1.2） |
| 21 | `lanc_command` | 0 = MF test：发命令 `0x1D`×2、`0x1E`×2（16B 载荷）；1 = ZOOM test：命令 `0x1A`×4（带载荷）；其他打 `invalid sub_test_num !!` | ❌ | ❌ | ❌ | **LANC/镜头命令测试**（不是 AF） |
| 22 | `mf control` | `u16[arg+4]=0 && u32[arg+8]=1` → 打印 `[DIRECTPOS][%d][%d]`，发命令 `0x1B`（载荷类型 2，单参）；`=1 && =2` → 打印 `[STEPS]…`，发命令 `0x1B`（载荷类型 4，双参） | ❌ | ❌ | ❌ | **手动对焦镜头驱动**（不是 AF 算法） |
| 23 | `factory_inspection` | 见 §3.3；其中 15–20 被归为对焦/镜头相关（另有 21 SEN、22 XTK_ADJ） | ❌（无 AF 模式设置） | ⚠ **17/18/19/20/15/16 是工厂校准/检查**；`LCF1_ADJ_SP` 直接写 EEPROM `0x18820–0x18824` | ❌ | ⛔ 真机全部禁跑（834 §2） |

**关键否证（834 §3）**：6 个函数的全部 `bl` 目标里，落到 AF 模块区 `file 0x300000–0x3B0000` 的为 **0**。`auto_focus` 的调用目标只有打印 `0x11D12F490`、命令发送 `0x11D28B950`、延时 `0x11D28B9F0` 三个——**没有 `af_*` 地址**。

### 3.3 factory_inspection 的 23 种子项

`vRecTest_StartTestFactoryInspection`（`0x850340`）：对 `sub=17` 特判 → `0x850658`（体 `0x850684`，LCF1_ADJ）；`sub=18` → `0x850480`（LCF1_ADJ_SP）；其余 0–22 经表 `0x20A3014`（23 个 s16 相对偏移，基准 `0x850480`）分派到写码桩，把码写到对象 `[0x1172BF620+0x55C]`，再走公共路径 `0x850420`：**命令 0x3D → 3 s → 命令 0x24 → 打印 end**（834 §2）。

| sub | 名称 | 桩/入口 file | 写入码 | 备注 |
|---:|---|---|---:|---|
| 0 | WKI | — | — | 行为未逐项解（○） |
| 1 | BKI | — | — | 同上 |
| 2 | WKI_ADD | — | — | 同上 |
| 3 | SKI_ADD | — | — | 同上 |
| 4 | SAT | — | — | 同上 |
| 5 | SKI | — | — | 同上 |
| 6 | TSJ | — | — | 同上 |
| 7 | ROLLDET_H | — | — | 同上 |
| 8 | ROLLDET_GU | — | — | 同上 |
| 9 | ROLLDET_GD | — | — | 同上 |
| 10 | SH2_ESF | — | — | 同上 |
| 11 | SH2_EFC1 | — | — | 同上 |
| 12 | SH2_EFC2 | — | — | 同上 |
| 13 | SH2_EFC3 | — | — | 同上 |
| 14 | SEP | — | — | 同上 |
| **15** | **KFA_MODE1** | `0x850844` | `0x1050D` | 公共命令 0x3D/0x24 |
| **16** | **KFA_MODE2** | `0x850830` | `0x1050E` | 同上 |
| **17** | **LCF1_ADJ** | 特判 `0x850658`（体 `0x850684`） | — | 见下；`TSKCMD_SYNC_ADJUST` 四段 |
| **18** | **LCF1_ADJ_SP** | 特判 `0x850480` | — | **写 EEPROM `0x18820–0x18824`** |
| **19** | **LCF1_CHK** | `0x85081C` | `0x1050F` | 公共命令 |
| **20** | **LCF2** | `0x850808` | `0x10510` | 公共命令 |
| 21 | SEN | `0x8507F4` | `0x20001` | 公共命令（传感器项） |
| 22 | XTK_ADJ | `0x8507E0` | `0x30511` | 公共命令（XTK 校准） |

> S5M2X V2.7 是 23 种（0–22）；S1M2/S1M2E 同位置 26 种（多 `23:DSH 24:OB_ADJ 25:LKI_ADJ`）——跨机型差异（833 §4）。

#### 3.3.1 `LCF1_ADJ`（17）与 `LCF1_ADJ_SP`（18）逐条

**17 `LCF1_ADJ`**（`0x850684`）：
1. 打印 `[start] vRecTest_StartTestFactoryInspectionLcf1Adj`，发命令 `0x1F` 参数 1；
2. 把状态字节（`0x9361C0`，写的是 `*(0x1172BC230)` 指向的对象）依次设为 `0x10 → 0x13 → 0 → 0x12 → 0`；
3. 对应打印并发送 `[CMD][TSKCMD_SYNC_ADJUST]` 的 **part1(QFHD60P) / part2(DEBUG MODE1) / part3(LIVE) / part4(PINP)**，每次发命令 `9`（载荷 `0x30 0xFC`）并等 500 ms；
4. 发命令 `0x1F` 参数 2 → 打印 end。

**18 `LCF1_ADJ_SP`**（`0x850480`）：
1. 打印 `[start] ...Lcf1AdjSpecial`，发命令 `0x1F` 参数 1；
2. **直接改 EEPROM 活动副本**（基址 `0x10F870000 + 0x18000`）：
   - `+0x820` = `0x8000` → `+0x822` = `0x100` → `+0x824` = `0x8009`
   - 之后 `+0x822` 走 `0x100 → 0 → 0x800 → 0`，`+0x824` 走 `0x8009 → 0x8011`
   - 逐步打印 part1–part4 并各发一次命令 `9`（载荷 `0x30 0xFC`）
3. 最后清零 `+0x820/+0x824` → 发命令 `0x1F` 参数 2 → 打印 end。

⇒ 绝对偏移：`0x18820 / 0x18822 / 0x18824`。`LCF1_ADJ_SP` 是比 `auto_focus` 更明确的校准写流程。

### 3.4 KFA / LCF 是什么（K=？L=？）

- **固件没有给出展开名**：字符串里只有帮助 `15:KFA_MODE1 ... 20:LCF2`、函数名 `vRecTest_StartTestFactoryInspectionLcf1Adj` / `...Lcf1AdjSpecial`、源码文件名 `adj_kfa.c`（`0x14F3260`）/ `adj_lcf.c`（`0x14F3270`）。**没有长名、枚举、注释可证明 K=什么、L=什么**（○）。
- 可证的行为（834 §2）：
  - **KFA_MODE1 / KFA_MODE2 不直接写 EEPROM**：只写码 `0x1050D/0x1050E` 到对象 `+0x55C`，走公共命令 `0x3D→0x24`；更像"进入某种 KFA 调整/检查模式"。
  - **LCF1_ADJ / LCF1_ADJ_SP / LCF1_CHK / LCF2**：有独立函数名与打印点；17 走 `TSKCMD_SYNC_ADJUST` 状态机（四段里含 `DEBUG MODE1`），18 直接写 EEPROM。
  - `adj_kfa.c` / `adj_lcf.c` 与 `adj_acc/batgrip/csha/raw/sshd/xtk` 同属 `adj_*` 工厂调整模块族（153 E04）。
- 判断：**把它们称为"AF 校准"没有代码级证据**。834 把它们列为"对焦/镜头相关"主要因为名称/同族和 `LCF1_ADJ_SP` 的校准性质；**它们不调用 AF 算法**（§3.2 的 0 BL 结论包含 23 的全部子项）。KFA/LCF 的字母含义与调整对象（镜头？光学？防抖？同步？）仍是 ○。
- 真机：**禁跑整个 23（0–22）**，尤其 17/18/19/20/15/16/21/22。

---

## 4. AF 系统的"另一条线"：正常 AF 不是测试入口

**没有**发现 AF 自检 / AF 测试模式 / AF 校准菜单。AF 核心是正常拍摄时每帧运行的一组模块（834 §3）：

| 模块源文件 | 函数范围（file） | 作用 |
|---|---:|---|
| `af_main.c` | `0x358428–0x378B70` | AF 状态机/模式/镜头控制；模式入口 `0x376940`；顶层扇出 `0x38DEF0` |
| `af_cont.c` | `0x323EC0–0x325930` | 反差 AF 评价值/扫描 |
| `af_dfd_main.c` | `0x33F8D4–0x340A90` | DFD 主流程 |
| `af_phase_detection.c` | `0x388570–0x38AAD4` | 相位差→defocus；每帧 PDAF 事件 `0x0A` 调 `0x389390` |
| `af_pd_calc_peakpos.c` / `af_pd_judge_area.c` / `af_pd_set_area.c` / `af_pd_scan.c` / `af_pd_lens_drive.c` | … | 相位峰值/区域判决/区域设置/扫描/镜头脉冲 |
| `af_subject_estimation.c` / `af_isp_if.c` / `af_electronic_burst.c` / `af_pblm_main.c` / `af_pd_debug.c` | … | 主体框→AF 区 / ISP 接口 / 连拍 / 播放监视 / 调试 |

- `0x38DEF0` 是 AF 顶层调度；`0x374450` = 镜头位置→光圈 F 值；`0x388100` = PD 区资格门（F>阈值时早退）；**AF 层 0 处 h/SDM 判据**（AGENTS #8、284/285）。
- `af_pd_debug.c`（`0x37E8F0`）没有控制台、没有外部入口，不是"AF 调试输出"。**没有发现 AF 专用的调试控制台/入口**；`rec_test` 的 "对焦" 项也不打印 AF 状态（834 §1/§2）。

**AF 相关观测手段（都不是工厂入口）**：
- `work/af_read/af_read.py`（813）——服务模式只读 0x48 读 AF 状态（当前真机控制台已暂缓，按 SOP）；
- PTP `0x9401` AF Info（4936 B）——**只有 AFStatus/框/PDAF 标志，无置信度/镜头位置/PD 数据**（182 §4、381 §3）；
- round11 的探针（`work/round11/`）——需要 DRAM 补丁/stage，属另一条线，不属于本报告的"工厂/调试入口"。

---

## 5. 与 60p / 视频格式的关系

### 5.1 现有 60p 读出事实（与隐藏档比较的基线）

> 本报告里的"60p"指 round11 在攻的 **FULL 1920×1080 59.94p**；APS-C 60p 本来就 h=1、有 PDAF，是正对照，不是新路径。

- ◆ **FULL 1080p59.94 → eSM42 → SDM18**：`H_win 3042/V_win 1718, h=2, v=2, Hact 3032/Vact 1708`（有效 6064×3416 16:9）；**h=2 把水平 L/R 半像素片内相加 → 无相位**（143 §1/§2.1–2.2、288）。
- ◆ **另一个 FULL 60p 录制行 `eSM46 → SDM7`**（`Hact 6064/Vact 4024, h=2,v=2`，3:2）；`T0[46]` stock 7 → 361/T0 后可改 10→SDM10。**h=2 → 无 PD**（143、686、340）。
- ◆ **APS-C 1080p60 / 4K60 / C4K60 → eSM30 → SDM13**：`交付 4160×2320（H_win 4164 / V_win 2348）, h=1,v=1`，**h=1 → PDAF 保留**（288 §4；外部 DPReview 实测 APS-C 1080p60 有 PDAF）。
- ◇ **全幅 60p 且 h=1 的只有 10 行小表**（340 §4.2）：
  - **SDM11**：`6064×2360, h=1,v=1`，`eSM18`，2.569:1（"4K 宽幅/4K 60p 高质量"◇ 推测）；
  - **SDM23**：`6064×4026, h=1,v=3`（6K 3:2，v=3 不破坏水平相位）。
- ○ **"4K60 到底走哪条"未钉死**：340 §4.3 列三条：`eSM42→SDM18`、`eSM46→SDM7`、`APS-C eSM30→SDM13`；row→RCP_MODE 未解。`340` 还列了"全幅 4K60 宽幅高质量 → SDM11（10 行小表）◇ 推测"。
- 结论：**隐藏档不能改变 "h=2 无 PDAF" 的既有事实**，除非某个隐藏档真的走 SDM11/SDM23；这是 ○，不是现成答案。

### 5.2 `streaming 16 档`是什么

`mov transmit start <name>` 16 个名字（`file 0x7E4138` 起）对应 **RecMode 0x271–0x282（625–642）**；另有 **0x27B/0x27C（635/636）两个未暴露的 HEVC QFHD60**（833 §9.1）：

| 档 | RecMode | rectype | fps | codec | 码率 | recsize | 尺寸 |
|---|---:|---:|---|---:|---:|---:|---|
| qfhd60hi/lo | 625/626 | 11 | 4/8 | 0 AVC | 50/25 M | 11 | 3840×2160 |
| qfhd30hi/lo | 627/628 | 11 | 3/7 | 0 | 25/12.5 M | 11 | 3840×2160 |
| fhd60hi/lo | 629/630 | 11 | 4/8 | 0 | 16/8 M | 12 | 1920×1080 |
| fhd30hi/lo | 631/632 | 11 | 3/7 | 0 | 6/3 M | 12 | 1920×1080 |
| hd60hi / hd30hi | 633/634 | 11 | 4/8、3/7 | 0 | 6/4 M | 13 | 1280×720 |
| hevcq30hi/lo | 637/638 | 12 | 3/7 | 2 HEVC | 25/12.5 M | 11 | 3840×2160 |
| hevcf60hi/lo | 639/640 | 12 | 4/8 | 2 | 20/16 M | 12 | 1920×1080 |
| hevcf30hi/lo | 641/642 | 12 | 3/7 | 2 | 12/6 M | 12 | 1920×1080 |
| （未暴露）| 635/636 | 12 | 4/8 | 2 | 50/25 M | 11 | 3840×2160 |

- 16 档全部 `mov_mode_streaming=1`、`mov_mode_highres=0`；**每档都独立冷启动成功** `transmit Start complete.`（833 §5）。同一开机会话第二次 start → `[error] transmit Start Failed. (0003)`；`stop` 不返回（等流接收端/编码回调，慎用）。
- **含义**：`rectype 11/12` 与录制档的 rectype 3/5/7/8/9/10 不同；`mov_mode_streaming` 标志用来判"是否流传输档"。这是"streaming/transmit 编码档"，**不是录制菜单档**，也没在 18 张 RecMode 容器/516 行里看到对应 eSM；**没有 SDM 读出证据**。
- **对 60p PDAF**：没有直接帮助。不能证明它跑完整像素管线，更不能证明它换 h=1。

### 5.3 隐藏 RecMode 15 档 / 13 个已定 RecMode（829 + 830）

| mov 名 | RecMode | RCP/含义 | UI 门（830） | 用途判断 |
|---|---:|---|---|---|
| qfhd60mov | 0x2CF (719) | 3840×2160 60p 150M AVC | selector 有 (0xC5/0xC6)，**本机无 150M 60p 菜单** | 平台共享、本机不列 |
| qfhd60mp4 | 0x29A (666) | 3840×2160 60p 150M AVC | selector 有 (0x38/0x39)，**无菜单** | 平台共享、本机不列 |
| prores | 0x3F7 (1015) | 3840×2160 ProRes 422 29p 663M | **无 selector、无菜单** | 隐藏死档（UHD ProRes 菜单无） |
| prores_c4k | 0x3DF (991) | 4096×2160 ProRes 422 29p 648M | 有 menu `prores_30p_648mbps_c4k_422_10bit`；SSD 门 | 正常菜单档（介质门） |
| raw | 0x3E5 (997) | 3840×2160 ProRes RAW HQ 29p 1989M | **无 selector、无菜单、无 PTP** | 隐藏死档（内部 RAW 无门） |
| **4k60p200T** | 0x31D (797) | 4096×2160 H.264 422 LongG 200M 59p | 有 menu `mov_60p_200mbps_c4k_422_10bit` | **正常菜单档**（不是测试专用） |
| **4k60p600T** | 0x317 (791) | 4096×2160 H.264 422 Intra 600M 59p | 有 menu `mov_60p_600mbps_c4k_422_10bit` | 正常菜单档（介质门） |
| **4k60p800T** | 0x314 (788) | 4096×2160 H.264 422 Intra 800M 59p | 有 menu `mov_60p_800mbps_c4k_422_10bit` | 正常菜单档（SSD 门） |
| Proxy | 0x336 (822) | 3840×2160 H.264 422 LongG 200M 59p | 有 menu `mov_60p_200mbps_4k_422_10bit` | =4K UHD 200M 422 菜单档（"Proxy"只是标签） |
| ProxyProres | 0x3EF (1007) | 3840×2160 ProRes 422 HQ 59p 1988M | **无 selector、无菜单** | 隐藏死档 |
| **ProxyAsura** | 0x2CE (718) | 3840×2160 HEVC 420 IPPP 200M 59p 2CORE | **无 selector、无菜单** | 隐藏死档；`0x33C` 的 2CORE 兄弟，本机不列 |
| ProxyEnc | 0x32D (813) | 3840×2160 H.264 422 Intra 800M 59p | 有 menu `mov_60p_800mbps_4k_422_10bit` | =4K UHD 800M 422 菜单档 |
| mp4lite | 0x489 (1161) | 3840×2560 HEVC 420 IBBP 50M 29p | 有 menu `mp4lite_30p_50mbps_3_8k_10bit`；SD 下 enable=yes | 完全正常菜单档 |

（`qfhd30=0x8E(142)`、`qfhd=0x78(120)` 由 831 §2 补；两者 3840×2160 30p 100M，不影响 60p。）

**REC 档的 17 字段 dump**（`mov rec start mp4lite` 独有路径，829 §4）：
```
RecMode=(null)(1161) rectype=7 framerateN=3 framerateP=7
codec=2 yuv=1 system_bps=50000000 recsize=31 frametype=0 scantype=1
phototype=0 rcpmodeN=4535 rcpmodeP=4536 modename=MPA versionmode=86
aspect=2 calcaspect=2 size 3840,2560
```

**"隐藏 RecMode 能提供另一种 60p 路径吗？"**
- **不能从现有证据得出"能"**：这些档只是**编码/码率/分辨率**选择子；传感器读出由 `eSM→T0→SDM` 决定，与 RecMode 值不是同一层。没有资料给出这些 60p 隐藏档的 eSM/SDM 映射；没有任何一条显示它们用 SDM11/SDM23。
- **反证方向**：`4k60p200T/600T/800T` 与 `Proxy/ProxyEnc` 都是 **C4K/UHD 60p 的正常菜单档**（不是厂内保留）；按 288，`APS-C 4K60/C4K60 = eSM30 → SDM13（h=1）`（如果它们就是 APS-C 4K60，则本来有 PDAF，属于已知 APS-C 路径）；按 340，全幅 4K60 主链是 SDM18/SDM7（h=2）。**无论哪条，都不是新的 h=1 全幅 60p 路径。**
- **唯一可能还有惊喜的**：340 §3.4.5 的 9 行 `eSM18 → SDM11 (h=1) 全幅宽幅 60p`（子表 0/10/14、key13、f4=7）——**它是哪条 RecMode 还没绑**（○）。如果能把 `4k60p200T` 等的 selector case 追到这些行，才可能说"某隐藏 60p 档是 h=1 全幅"；否则不能。
- **其它隐藏格式族**（不属这次 13 个 RecMode）：`mp4ed` 23 档 + `avchd` 1 档可被 `setsetting` 写入并可录，但 **mdat 头坏、相机不索引/不播放**（208 G4-08、11/12）；ProRes RAW / 5.7K 等（153 A01–A03）是编码/产品分级，不是另一条 h=1 60p。这些与 AF 无关。

### 5.4 对 60p PDAF 真正有用的结论

- **工厂/调试入口没有给 60p PDAF 提供新旋钮**。60p 的根因（h=2 片内合并）不变；h=1 的可行路径仍是 340/288 讨论的几条：APS-C 60p（现成，SDM13）、借 SDM11（4K 宽幅，h=1）/SDM23（6K 3:2，h=1,v=3）、或造新的 h=1 16:9 链。
- **可借用的"工具"只有观测**：QEMU 的 VOU/plane/AVIO dump、smu 内存池、RecMode dump/getter，可用于验证"某档是否被引擎接受/是否分配了 buffer/输出寄存器是否有变化"；它们不改变 AF 逻辑。
- **不要期待 `rec_test 1 auto_focus`/`KFA`/`LCF1` 能"打开 60p PDAF"**：它们不在 AF 路径上，0 个 AF 算法调用；写 EEPROM 还可能毁校准。

---

## 6. 哪些入口能看"正常视频流状态" / 有没有 AF 调试输出

### 6.1 能看（QEMU 接线后；真机不可达）

| 入口 | 看到什么 | 证据/注意 |
|---|---|---|
| `voul` `0x11CE3F780`、`voue` `0x11CE3FAB0`、`vout` `0x11CE3FDE0`、`vouw` `0x11CE401F0` | VOU 寄存器块：`=== CLOCK ===`、`=== SSG ===` 等 | 833 §9.4 已用 `keytest call <VA>` 动态调到；idle 基线；输出 >4 KiB 会回绕，需 `clr` 分段 |
| `planel` `0x11CE36E20`、`planee` `0x11CE36F00`、`planet` `0x11CE36FE0`、`planew` `0x11CE380C0`、`planesw` `0x11CE38170` | 20 个 plane 位 + WaitOsdGfx/VIF 等（例：`EVM: 0xbf GUI:0xbc INIT:0xff REC:0xbf PLAY:0xff ...`） | 同上；`planet` 与 `planel` 的差异可辨（如 `GUI:0xb0 AVIO:0x00`） |
| `avio_print` `0x11CE3F620`、`hdmi_raw` `0x11CE46B10`、`hdmi get power/format`、`hdmi dbg` | AVIO/HDMI 状态、格式（TMDS/DVI）、debug level | `hdmi get power` → `OFF`；`get format` → 3 行 `unknown/unknown/TMDS(DVI)`（模拟器未填前两项） |
| `smu64 0/1/2`、`smu 0/1/2/9`、`mbm 0/1/2` | SMU Used/Free/PageList（DramCh 链、页表）；MBM bank_area 的 Used/Free/PageInfo | 833 §2.2、§9.2；只是**内存池状态**，不是 AF 状态；不证明"视频流在走" |
| `mov rec start <mode>` / `mov transmit start <mode>` 的回显 | `[success] Rec Start complete.` / `[error] Rec Start Failed. (NNNN)`、回调 `MovRecStop/Finish`、`transmit Start complete`；成功后 SD 上生成 DCIM | 829 §3、833 §5；`0001` 是引擎忙/时序，不是格式非法；**只证明引擎状态机被驱动** |
| `RecMode` 17 字段 dump（`mov rec start mp4lite`） | 静态表 17 字段（rectype/fps/codec/yuv/bps/recsize/…/size） | 829 §4；**是配置参数，不是运行时视频流统计** |
| `keytest rc <RecMode>` 三个 getter | `aspect/calcaspect/size` | 831 §1、833 §4；纯查表函数 |
| `db/dw/dd/dq`（内存读）、`rd`（file→mem） | 任意内存读、文件读入内存 | 372 §③；只读用；`wr` 是 mem→file（写）；不是视频状态专用 |

### 6.2 没看到 / 边界

- **AF 调试输出：没有**。`af_pd_debug.c` 没有控制台、没有字符串入口；`rec_test` 也没有 AF 状态打印。PTP `0x9401` 的 AF Info 4,936 B **不含 PD 数据/置信度/镜头位置**（182 §4、381 §3）。
- **streaming 是否跑完整 pipeline：没证**。只读到 `transmit Start complete`，随后没有客户端/编码回调，`stop` 不返回；`mov_mode_streaming/highres` 两个标志只是模式属性。不能把"16/16 success"当成"真实视频流/编码管线跑通"（833 §5、§8）。
- **`mov play` 回放态**：`start`/`single` 都卡 `0025`（SD 无 LUMIX 可识别视频文件）；`sview` 的 usage 在，但顶层分派里**没有 sview 分支** → `[error] sview is the unknown command.`（833 §6/§9.5）。
- **QEMU 的 VOU/plane/AVIO 只在 idle 基线验证过**；"录制中/取景中"对照还没做（833 §9.6 已列为边界）。要做可在 `mov rec start` 成功后立即 `keytest call` 读一遍，和 idle 对照（QEMU only）。
- **真机**：没有可用的工厂入口能看这些；只能走正常只读渠道（`af_read`/PTP）或服务模式的既有只读命令。QEMU 的 CE/DISP/MONI 寄存器语义**未证明与真机一致**（413 §2.11）。

---

## 7. 可试清单

### 7.1 QEMU / 离线（安全、读状态为主；需 `work/mov_console_wire/` 接线镜像）

> 前提：`work/mov_console_wire/dispatch.s` 把 `keytest` 挂到 `0x11CA37D00` 并做 `devprintf_shim`；镜像 `mov_wire_image.mw36.bin`/`app_movwire.mw36.bin`；`AUTO.TXT` 必须 CRLF；一次开机到脚本约 33–36 s；`keytest rc` 可多条连写（~45 B/条，别超 4 KiB）。

1. **`keytest rc <RecMode>`**（读）：验证 `aspect/calcaspect/size` getter；已实测 142/120/1161/797/133/616/129 全部与 `recmodes.csv` 对上；16 个 streaming ID 也全对（833 §4/§9.1）。**最安全，先跑它。**
2. **`keytest mov rec start mp4lite`**（驱动引擎一次）：拿 **RecMode 17 字段 dump**（829 §4）；同时看 `[success]`/`0001` 时序。可创建 DCIM；只在 QEMU。
3. **`keytest mov rec start <隐藏档>`**：15 档矩阵（`qfhd60mov/qfhd60mp4/qfhd30/qfhd/prores/prores_c4k/raw/4k60p200T/4k60p600T/4k60p800T/Proxy/ProxyProres/ProxyAsura/ProxyEnc/mp4lite`）；看哪些被引擎接受、错误码。**不产生真实文件；不代表真机可录。** `0001` 不是"非法模式"（829 §3）。
4. **`keytest mov transmit start <16 streaming 档>`**：**每档独立冷启动**；只发一次 start（同开机第二次 `0003`）；**不要发 stop**（不返回）。可以拿 16 条 `[success]` 作为"streaming RecMode 全部合法可启动"的实证（833 §5）。
5. **`keytest call 0x11CE3F780`（voul）、`0x11CE3FAB0`（voue）、`0x11CE36E20`（planel）、`0x11CE36FE0`（planet）、`0x11CE3F620 1`（avio_print）**：VOU/plane/AVIO 状态；`clr` 分段（>4 KiB 回绕）。**idle 基线已有**；建议接"`mov rec start` 成功后/录中"做差。只读。
6. **`keytest call 0x11CF33170 0/1/2`**（或 `keytest smu 0 0 0 0`）与 **`keytest mbm 0/1/2`**：内存池 Used/Free/PageList（只读）。**不要碰** smu64 3–6/10、mbm 3–10（分配/释放/AutoTest，改池）。
7. **`keytest hdmi get power` / `hdmi get format` / `hdmi dbg`**：`power => OFF`、format 3 行、debug level 切换；可看 HDMI 输出状态。`hdmi vif` 无参只打 usage，带参未测，别乱按。
8. **`keytest rec_test`**：仅打印 25 项 usage；`keytest rec_test 99` 曾打印两次 `Success to create task.`（833 §9.3）——**只调用菜单/越界，不碰 1–25**。真机/QEMU 都不建议跑任何实际测试项。
9. **`keytest call 0x11CE3F620 1`**（avio_print）等外部 handler：833 §9.4 已证可绕过外部派发表直接调；**写类 handler（`eb/ew/ed/eq`、`wr`、`write_*`）只用来看 usage，绝不执行**。
10. **可能可试但未验证**：`testcon`（交互菜单，喂 `L` 列 suite 可看内容，但需 `0x6F9000` 输入；未做）；不要 `R`/`S` 盲跑。
11. **不建议**：`dfs`（空壳）、`rec_test` 实际项、`mbm 3/10`（挂起/分配）、`smu64 10`（虽然跑完 AutoTest，但会动池）。

### 7.2 真机（安全）

- **工厂/调试入口里没有可试的**：全部不可达（§2），或一碰就写校准（§8）。
- 要观测 AF / 60p：只用正常菜单 + 正常 AF + 既有的只读手段：`work/af_read/af_read.py`（服务模式，按 SOP）、PTP `0x9401`、HDMI/PTP liveview；round11 的探针另属规范流程。**不要把 `SELF TEST/REC TEST` 菜单当"试一下"。**
- 如果一定要验证"另一个 60p h=1 路径"，现成的正对照是 **APS-C 1080p60**（菜单切换，SDM13 h=1，无需工厂入口）。

### 7.3 不要再花时间

- `facteth`（S5M2X 连 5325/facteth 串都没有；无 AF 用途）；
- `gmw`、`dfs`、`testcon`（入口/内容未知，无 AF）；
- `streaming 16` 当作"60p PDAF 新路径"（无 SDM 证据）；
- 把 `rec_test 1/23` 当作"AF 测试/校准"（行为已解，不是 AF）；
- 试图改 `compress_pr`/`mov` 常量在真机"接线/解锁"（§8）。

---

## 8. 红线（真机绝对不要跑）

| 入口 | 具体项 | 为什么 |
|---|---|---|
| **rec_test** | **1 `auto_focus`**（写 `0x29D9` / `0x189BA` 活动副本 + 命令 3）；**9 `rom_write`**；**23 `factory_inspection` 全部**（尤其 **18 `LCF1_ADJ_SP` 写 EEPROM `0x18820–0x18824`**、22 `XTK_ADJ`、17 `LCF1_ADJ`、19/20、15/16） | 写校准/EEPROM 活动副本；写坏丢产线校准、可能开不了机。834 §5、833 §6；140 §6 |
| **HJ Shell EEPROM 命令** | `write_ow / write_fix / write_adj / write_exp / write_temp / write_rom` | 直接写 4 个 EEPROM 区/ROM；372 §③ 标注最高风险 |
| **HJ Shell 任意内存/文件写** | `eb/ew/ed/eq`、`wr`、`rd`（rd 读文件→内存也算"写入内存"）、`write_*` | 任意写可砖；真机无入口也不该造 |
| **服务菜单（psm）** | `RESTORE_ADJUSTMENT`、`EXE_CAMERA_ADJUST`、`UPDATE_STATUS_CAMERA_ADJUST`、`EXE_FACTORY_SETTING`、`SET_MODEL_INFO`、`DEVICE_TEST`、`SET_LAST_WATERPROOF_TEST_DATE`、`ASSERT_RESET`、`STANDBY` | 覆盖调整数据/清设置/改机型码/写日期；156 §4.3 |
| **SERVICE MODE 屏上菜单** | `MEDIA TEST / PLAY TEST / REC TEST / SELF TEST`、`ADJFLAG→ALL F`、`STEPMODE→WBADJ`、`WBADJ→STEPMODE`、`SDALL→DSC(FORCE)` 等 | 未知工厂动作，可能进调整/写校准；不要在真机点 |
| **smu64 / smu / mbm 写类** | `smu64 3/4/5/6/10`；`smu 11`（ReleaseMemory）；`mbm 3/4/5/6/7/10` | 改内存池/释放；只在一次性 QEMU 会话可做（833 §9.2） |
| **hdmi / testcon** | `hdmi vif`/带参未测；`testcon R/S` | 未知配置/suite；别盲跑 |
| **固件/镜像改动** | 改 `compress_pr`（app 常量、接线、`mov`/`rec_test` 入口）、改 `postboot1`/RTOS、写 NAND、`MC8223X.upd` 盲刷、改 loader1/program#0/compress_pr | **loader1=s3、无软件救援**；ECDSA 破坏；真机禁。接线只在 QEMU 的 DRAM 运行时镜像里做 |
| **QEMU 侧** | 只加载 `--rtos-payload` 的 `app_movwire*.bin`；NAND 用 `s5m2x-pristine.raw`；不写 NAND/EEPROM | 833 §0 红线 |

> 834 §5 原话："真机禁止执行：`rec_test 1`（改 EEPROM `0x29D9/0x189BA`）、`rec_test 23`（全部工厂检查，尤其 `LCF1_ADJ_SP` 改 `0x18820–0x18824`、`XTK_ADJ`）、`rec_test 9 rom_write`，以及 HJ Shell 的 `write_ow/write_fix/write_adj/write_temp`。"

---

## 9. 未闭环 / 下一步（离线可做）

1. **`4k60p200T/600T/800T/Proxy/ProxyEnc` → eSM/SDM 映射（○）**：830 已给 selector case（0xA4/0xA5→0x31D、0x9E/0x9F→0x317、0x9A/0x9B→0x314、0xCB/0xCC→0x336、0xBD/0xBE→0x32D），只差把它们追进 18 张容器/516 行，看是 `eSM42→SDM18`、`eSM30→SDM13`，还是 `eSM18→SDM11`。这是把"隐藏 RecMode"和"全幅 h=1 60p"连起来的唯一线索（对应 340 §3.4.5 的 9 行 SDM11 60p：子表 0/10/14、key13、f4=7）。
2. **`SERVICE MODE` 的 `REC TEST`/`SELF TEST` 是否就是 `rec_test` 的入口**（214 §3.2 vs 140 §3.5/833 §5 的零引用）：若挂接，则"服务菜单→rec_test"是唯一真机可达路径，但仍禁止点击（写校准）。静态上追 postboot1_r 的 UTF-16 菜单事件表 → app 事件。
3. **RTOS 命令 handler 语义**：命令 `3`（rec_test 1 发 `0x103`/0）、`0x1F`/`9`（LCF1）、`0x3D`/`0x24`（工厂检查公共路径）、`0x2C`/`0x2D`（peaking）、`0x1B/0x1A/0x1D/0x1E`（镜头）。834 只说"未定位"。
4. **KFA/LCF 的字母含义与调整对象**：可查 `adj_kfa.c`/`adj_lcf.c` 的函数边界/调用点、EEPROM 0x188xx 在其它报告的语义；当前 ○。
5. **`EXE_CAMERA_ADJUST` 是否 AF 校准**：只从名字推断"AF/EE"；需追 psm 的 handler / 参数（156 §4.3）。当前 ○。
6. **`af_pd_debug.c` 是否真有调试开关**：0 个控制台/字符串；若要利用只能在 QEMU/断点上。
7. **录制中 VOU/plane 对照**：`mov rec start` 成功后读 `voul/planel` vs idle（QEMU）；目前只验证 idle 基线（833 §9.6）。这能回答"看正常视频流状态"到底能看多少。
8. **`streaming` 是否真走编码/传感器**：只能在 QEMU 里查它有没有分配输出 buffer/调 encoder；目前只知 `Start complete` 和 `mov_mode_streaming=1`。

---

## 10. 证据索引（主要来源）

| 报告/文件 | 在本报告中的作用 |
|---|---|
| `analysis/834-对焦系统测试入口与AF模块-20261218.md` | 6 个对焦项行为、23 子项、KFA/LCF、0 AF 调用、AF 模块清单；**本报告 §3–§4 主干** |
| `analysis/833-rec_test静态深挖-20261218.md` | 25 槽/编号勘误、RAW dump、23 子项表、零引用、红线 |
| `analysis/833-孤儿控制台接线实测与streaming矩阵-20261218.md` | 孤儿控制台动态矩阵、getter、streaming 16、VOU/plane/AVIO callable、mov 边界、smu64/mbm/hdmi |
| `analysis/829-mov控制台输出打通与隐藏录制格式实测-20261218.md` | 15 档矩阵、RecMode 17 字段 dump、650 条表、13 个隐藏 RecMode 参数 |
| `analysis/830-RecMode隐藏档UI门反查-20261218.md` | 13 个隐藏档的 selector/菜单/门、4 个死档、2 个 150M 档、9 个正常档 |
| `analysis/831-孤儿控制台扫描与getter补全-20261218.md` | 孤儿扫描（smu64/smu/hdmi/mbm/rec_test/dfs/TEST CONSOLE）、getter、45 个 handler、qfhd30/qfhd |
| `analysis/828-mov测试控制台入口定位与内部结构-20261218.md` | mov 顶层/分派/19 usage/15 档/16 streaming/17 字段 |
| `analysis/140-HJShell与rec_test输入通道.md` | HJ Shell 任务/输入/命令表、rec_test DTQ 与不可达证明 |
| `analysis/135-松下固件猎奇发现录II.md` | HJ Shell/rec_test/mov/gmw/音频工厂/工厂项字符串（早期盘点） |
| `analysis/153-隐藏功能与未实现功能.md` | 隐藏功能 A–E 清单、工厂检查、adj_*、FACT.TXT、M_FACT_XXX |
| `analysis/208-猎奇BUG可修性评估.md` | 调试台/测试残留的"别碰"评估（G3）、mp4ed/avchd 半成品 |
| `analysis/372-HJShell能力全图与文件式调试台方案.md` | 185 条命令（15+170）分类、write_* 风险、外部表 |
| `analysis/413-调试通道穷举与推荐方案.md` | SELF TEST/MEDIA TEST 未闭环、服务菜单线索 |
| `analysis/214-服务模式进入机制与S9组合键推断.md` | 服务菜单 UTF-16 字串、MEDIA/PLAY/REC/SELF TEST、Not Service Mode 等 |
| `analysis/156-隐藏色彩与服务菜单.md` | 16 个服务菜单事件、ServiceMode 文件门、devmem3 |
| `analysis/143-DFD可改参数与调优分析.md`、`288`、`340-全分辨率视频管线地图.md` | 60p→eSM→SDM 基线、h=1 的 SDM11/13/23、全幅 4K60 三条链 |
| `analysis/833` §9.1 + `work/mov_console_wire/recmodes.csv` | 16 streaming 档参数、RecMode 表 650 行 |
| `work/resmap/resmap_master.csv`、`resmap_keys.csv`、`resmap_sdm.csv` | 516 行 × eSM/SDM/h/fps 表（§5.1/§5.3 的 SDM11 线索） |
| `work/weird2/factory_region.txt` | rec_test 工厂区字符串原文（15–22、LCF1、TSKCMD_SYNC_ADJUST 等） |
| `work/dis833/850340_full.txt` 等 | 834 用的反汇编（KFA/LCF 码值/EEPROM 偏移） |

### 附：复核时必须带上的 3 个"不要读错"

1. **"22 类测试"是旧说法**：准确是 25 个分派槽、24 个有效号、1 个空槽（16）；23 种 factory_inspection（833 §2）。
2. **RAW dump 的盘符是 `a:`，不是 `C:`**：`%c` 被写死为 `'a'` → `a:\RAW_1.BIN` / `RAW_2.BIN` / `RAW_LC.BIN`（833 §3）；`135` 里的 `C:` 是误读。
3. **`keytest` 在本报告里 = QEMU 补丁的接线**：不是 stock HJ Shell 的 `keytest`（原 handler 是 keycode dump `0x11D1312D0`，被我们的 `0x11CA37D00` 覆盖）；不要把它当成真机命令。
