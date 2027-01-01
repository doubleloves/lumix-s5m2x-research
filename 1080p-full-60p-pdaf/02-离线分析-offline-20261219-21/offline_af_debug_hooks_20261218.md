# round11 · offline：AF 调试/测试挂钩 —— 隐藏开关、日志、计数、工厂 AF 模式

> 2026-12-18 18:05–18:32｜子代理 `af-debug-hooks`｜**全程只读离线**：未连相机、未跑 QEMU/stage/apply、未写 NAND/EEPROM/DRAM；只读 `work/compress_pr_app.bin`（V2.7，36,160,000 B，sha256 前 16 `75a4946f2b762f0b`）、`work/round11/*`、`analysis/{828–834,135,140,153,208}`、`work/hj_cmdtable_dump.txt`、`work/mov_console_wire/logs/mw45-extstr.bin`、`work/eeprom/eep_fix.bin`；**只写本文件**；临时脚本只在 `/tmp/afdbg/`。
> 地址口径：**file** = `work/compress_pr_app.bin` 偏移；**VA** = file + `0x11CA36000`；**PA** = VA + `0x3_00000000`。本轮新反汇编用 capstone 5.0.7 直读。`◆` 直读/逐指令；`◇` 静态+旁证；`○` 未证/边界。
> 边界：app 明文只有 36 MB；170 外部命令的 handler 落在 `0x11FCxxxxx` **不在镜像里**（只有 `work/hj_cmdtable_dump.txt` 的 2026-12-04 运行期 dump）。`0x11FC` 模块代码本轮拿不到。

---

## 0. 一页纸（先看这 24 条）

1. ◆ **V2.7 没有 AF 专用 debug level / AF 日志开关**。AF 模块区 `0x300000–0x3B0000` 对 console printf（`0x6F9490`/`0x6F92D0`）及 `0x6FA240` 的 BL 全是 **0**；对 `0x98B440`/`0x98B460` 的 BL = **383 / 128**，而这两个函数都是**裸 `ret`**（release assert 被关掉）。整镜像搜不到 `AFLOG`/`AF_LOG`/`afdbg`/`AF debug level` 一类串；AF 侧唯一带 "debug" 的串是文件名 `af_pd_debug.c`（file `0x1500C18`）。
2. ◆ `af_pd_debug.c` 的函数 **`0x37E340`** 是常规路径（唯一 BL 调用者 `0x389AEC`，在 eval 尾）的 **s16 整表快照/PD 调试记录器**——无开关、每次都跑；它在 `0x1_15C88990` 写快照（头 `0x1329`，round11 已知），**另外**还在 `ctx+0x798` 维护一个 **12 槽 × 0xD8 的写索引**（`[ctx+0x790]` 为缓冲指针，round11 未见）→ 新可读候选。
3. ◆ 全镜像唯一的 “debug level” 是 **HDMI 私有**：`0x116BB3C60`（u32 bool，`hdmi dbg` 在 `0x6E5718` 写、`0x6E5790` 清）；**33 个指向它的字面量指针槽全在 `0x6E5xxx–0x6EDxxx`**（HDMI 代码）→ 不是全局 level，AF 没有同款。
4. ◆ **新命令 A：`sync_cam_lens_test`**（外部 170 表 **idx 42**，handler **file `0x4FE090` / VA `0x11CF34090`**，**在 app 内**；外部表里只有命令名做 usage，此前只被当一行表项）。它只做 **MF 控制测试**：
   `sync_cam_lens_test [0|1|2] [0|1|2]` → 0=`LensState`/normal、1=`EvmCommand`（argv[2]：0=STOP、1=FAR、2=NEAR）、2=`LensCommand`；底层走 `0x977A70(0..3, arg)` → `0x945660/0x9456E0/0x945740/0x945790`。
5. ◆ **新命令 B：`rec_mode_ctrl`**（外部表 **idx 40**，handler **file `0x4FE220` / VA `0x11CF34220`**，app 内；usage 串 `rec_mode_ctrl [mode] [arg1] [arg2]`）。真正的参数是 **`rec_mode_ctrl <debug_mode_id> <rec_mode_id> <in_or_out> [format movrate speed ex]`**（argc≥4；可选 4 参只在 argc==8 解析；打印 `debug_mode_id(%d), rec_mode_id(%d), in_or_out(%d)`）。
   - `debug_mode_id=0` → 打印当前 EVM 状态（`eRecModeState=%d`/`psCurrentMode=%s`/`eRequestQue[]`）；
   - `=1` → **`0x838FA0(w0=rec_mode_id, w1=(in_or_out==1), w3=format, w4=movrate, w5=speed)`**，向 EVM rec 状态机发请求（打印 `Request [%s]=%s is Accepted.`）；
   - `=2` → `0x838F30(1)`；`=3` → `0x838F30(0)`（写 `0x116E60249`，随后返回）。
6. ◆ **`rec_mode_id` 就是 AF 状态名表的 index**：22 名字表 **file `0x209C9C0`（VA `0x11EAD29C0`）** 的 index **6..11 = `af60 af120 af240 af480 afpd afpd2`**（其余：0 live、1 live2、2 hdmiLive、3 sh、4 sh2、5 sh3、12 movie、13 zmCenter、14 zmCenter2、15 zmPinp、16 lowLive、17 highLive、18 movieLive、19 movieShot、20 suspend、21 3d）。**这是全镜像唯一“AF 名前缀”的调试模式名表**；143 只把它当读出模式名，本轮发现它能从 `rec_mode_ctrl` 的 `rec_mode_id` 进。
7. ◆ `sync_cam_lens_test` 的 `argv[1]=0` 无第二参 → `0x977A70(0,0)` → `0x945660(0)`：**清 MF debug bit**；`sync_cam_lens_test 0 1`（argv[1]=0、argv[2]=1）→ `0x945660(1)` → **置该 bit**。bit = **`[0x1172C3F60]`（u32 bit0；`cam+0x7B80`，字面量指针槽 file `0x9456C0`）**；置位时打印
   `--MF_CONTROL CHANGE_DBG_MODE-- DSC DONOT SEND LENS_MFCTROL_COMMAND --`，清零时 `--...NORMAL_MODE-- DSC SEND LENS_MFCTROL_COMMAND --`。
   **这是本轮唯一找到的 lens/MF 侧调试开关**（停止发镜头 MF 控制命令）。**读侧没找到**：全镜像用 `#0x7b80` 立即数做 LDR/STR 的扫描 = 0 条 ⇒ 这个 bit 到底被哪段代码消费，○。
8. ◆ `0x977A70` 的**全部调用者只有 `sync_cam_lens_test` 两处**（`0x4FE0EC`、`0x4FE12C`）；`0x838FA0` 的**唯一 BL 调用者只有 `rec_mode_ctrl` 的 `0x4FE42C`** → 两条都是只服务单个命令的私有 helper，不是通用 orphan 入口。`sync_cam_lens_test` / `rec_mode_ctrl` 在 app 内的 BL 调用者均为 0（只从外部 170 表进）。
9. ◆ 外部表另有两条 lens/AF 邻接命令：**`lns`**（idx 76，`0x11FC21400`，“lens debug command”）、**`mnt_lens_ctrl`**（idx 148，`0x11FC21720`，“mnt lens ctrl command”）。**handler 全在 `0x11FC` 外部模块，app 明文里没有代码，无法静态枚举子命令** → 这是唯一没被看过的 AF-邻接调试面（○）。
10. ◆ 复核：rec_test 25 项 / factory 23 项 / mov / 831 的 45 个 usage-型 orphan handler 里 **没有新的 AF 项**；只有 834 已认识的 `1 auto_focus、13 peaking、14 focus assist、21 lanc_command、22 mf control、23 factory_inspection`。`rec_test` 调 AF 算法区间 = 0（834 已证）。
11. ◆ **KFA_MODE1/2 不是“改相位零点”**：它们只是把 `0x1050D`/`0x1050E` 写进 `[caller+0xa18]+0x55C`（= `0x1172BF620+0x55C`）再发命令 `0x3D`→3 s→`0x24`（834 已述）。本轮新发现 app 里的应答分支 **`0x632198–0x6321BC`**：读 `[0x115D5FEF0]+0xE4/+0xE5`（两个 u8），非 0 则结果码 = `0x1050E`，为 0 则 `0x1050D`，回填 `[...+0x6A8]+4` 并置 `+0x27=1` → 更像 **KFA 检查的 pass/fail 结果码**（◇；分派入口未追）。
12. ◆ **`adj_kfa.c` / `adj_lcf.c`**（`0x2E7A30–0x2E7DF8`，断言串在 `0x2E7AAC`/`0x2E7B68`）是 `adj_*` 调整管理器的一支：只操作 cam 状态（`0x1172BC3E0` 的 `+0x1F40/+0x1F41/+0x1F4C/+0x1F53/+0x9FC`）和 RAM 小状态（`0x115BD13E8` 3×s16；`0x115BD13FC` 状态值 0..6）。**该区没有任何 `10F87…`/`10F85…` EEPROM 基址引用（grep 0 条）**，也没有 s16/PD/hdr 字段 ⇒ 没有“相位零点/视差系数”的影子。
13. ◆ **`LCF1_ADJ_SP` 的 EEPROM 写不是系数**：`0x18820=0x8000、0x18822=0x100、0x18824=0x8009` 随后 `0x8009→0x8011`、`0x100→0→0x800→0`；基线 `eep_fix` 这三项都是 `0`，结束时全部清零（`0x8505FC–0x850600`）→ 是**临时的 flag/mode 开关量**（bit 语义），不是可保留的校准值；未找到 AF 计算读它。真机红线。
14. ◆ **s16 零点是算出来的、不是标定出来的**：`s16 = u − S1`，`S1 = 0x100000 − 16384·(hdr_b−hdr_a)/m`（`0x379D2C`，30p 报告的勘误为准）⇒ **`P_zero = 1024 − 16·(hdr_b−hdr_a)/m`**；`hdr_a/b = DTO+0xAE4C/+0xAE54 ← desc8+0x29C/+0x2A4`，**app 内无写者**，多半 0 ⇒ `P_zero=1024`。eep_fix 里**没找到**可直接改这个零点的字段；KFA/LCF 也不是它。
15. ◇ 不写 EEPROM 的“零点”杠杆只有两个：① 运行时 **DTO/desc8 的 `hdr_a/hdr_b`**（改 S1；`DTO+0xAE4C/+0x54/+0x5C/+0x64`）；② **`A·d0`**（lens 表/defocus 表，只缩放）。两者都是**全局**（30p/60p、所有格一起变），改 hdr 还要同拍读 `m`。例：P̄≈2663、m=3 时 `(hdr_b−hdr_a)` 要到约 **−307** 才让 `u=S1`（纯算式示例；是否合法/是否在字段表示范围内未证）。
16. ◆ 没有独立的“AF 结果统计 / 合焦判定计数”全局块。round11 里可读的都是**状态量**（如 `S4C=0x4_15C89424`）或**要探针/模型 hook 的代码站点计数**（`e390`/`call`/`commit`/`s16`/`pick_*`，见 MASTER §2.10）。**本轮新增的可 2380 直读候选 = `ctx+0x798`（u16，每次 eval 递增）**；无持久统计表。
17. ◇ iefw 寄存器 dump 体系里有 AF 专用类型：**`SEN_AFPB*`**（AFPB 寄存器）`0x1068–0x106B` + `0x2B`；**`STAT_AF*`**（AF 统计寄存器）`0xC`（总）、`0x4B0`/`0x4B1`（AF0/AF1 总）+ 各子块。它们**只读/只打印寄存器**；触发疑似外部 `dumpreg_isp`（idx 0），app 内 dispatcher `0xF7C2A0` 的调用链断在 `0xF7C370`（无 BL 调用者）⇒ **○ 可达性**。
18. ○ **`rec_mode_ctrl` 是否真能把相机打到 `af60..afpd2` 状态、以及 `sync_cam_lens_test` 是否真能停发 MF 命令，未实测**；静态只证“命令存在 + 参数语义 + 调这些函数”。两条都是工厂/调试命令，真机禁用；full emulator（外部 170 表已注册）里可试。
19. ◇ 143 的“名字→SDM”推断：`af60→SDM4、af120→5、af240→6、afpd→1、afpd2→23`（◇强、非表证）。**若 `rec_mode_ctrl 1 <6..11> …` 真能被接受**，就是一条不需要录制的“AF 读出状态”入口——与 s16 无关，但可能让 PD 活跃而绕开 60p 录制；值得在模拟器验（○）。
20. ◆ 其它“疑似 AF 调试串”均已排掉：`DBG `（`0x1CAB440`）是 AVIO plane 名；`[MM_DBG]` 是触摸面板；`VIV_DEBUG` 是 ISP reg 名；`af_pd_debug.c` 之外没有 AF 相关 debug/assert 文案；`[ASSERT] vReadDefocusData / vReadFkDefocusPerStepData`（`0x1E23F88`/`0x1E24060`）在 **lens EEPROM 复读模块**，不在 AF 算法区。
21. ○ `rec_mode_ctrl` 的 `0x838FA0` 返回值/`eRequestQue[]`/`eRecModeState` 是否真的改掉 SDM 及 AF 统计，需要 live；`0x838FA0` 里对 `w19==0xc`（movie）有专门分支，`af60..afpd2` 走一般路径。
22. ◆ `sync_cam_lens_test` 里还有一个 `0x4FE470` 邻近函数（50 槽 × 16 B 表 `0x115D48678` 的登记）；它不在 0x4FE090 内，也不在 AF 链上，未展开。
23. ◆ **无“AF 结果统计”持久表**；`af_pd_debug` 的 `ctx+0x798` 环是最接近“AF 调试记录”的新东西，但它是 per-eval 快照索引，不是结果统计。
24. 红线：`rec_test 1/23/9`、HJ `write_ow/write_fix/write_adj/write_exp/write_temp/write_rom`、`LCF1_ADJ_SP` 的 EEPROM `0x18820–24` 写一律**不要碰真机**。`sync_cam_lens_test` / `rec_mode_ctrl` 同样**不要在真机跑**（会切 EVM 状态/清 MF flag）。模拟器只跑全表加载的镜像；首次先回读、不要连带写。

---

## 1. 搜索口径与负结论（AF 日志 / 开关）

**搜过（file 全量 strings，≥4 字节 ASCII）**：`AF`, `af_`, `AFD`, `defocus`, `Defocus`, `phase`, `PDAF`, `pd_`, `contrast`, `focus`, `AF log`, `AFLOG`, `afdbg`, `debug/DEBUG/Debug`, `dbg`, `trace/TRACE`, `dump/DUMP`, `test/TEST`。
**结果**：
- 没有 `AFLOG` / `af_dbg` / `AF debug level` / `debug level` 的 AF 版本。全镜像只有两个 `debug level:` 串（`0x1D5A878`/`0x1D5A898`），都在 HDMI handler `0x6E5690` 里。
- `debug` 只有 10 个串，其中 AF 相关的仅 `af_pd_debug.c`；另有 `bis_debug.c`、`eis_pers_debug.c`、`cam_dbg.c`、`ian_pupil_and_user_detection_debug.c`、`model_debug/...`（均其它模块）。
- AF 模块区（834 的区间 `0x300000–0x3B0000`）内 BL 统计：
  - → `0x6F9490` / `0x6F92D0` / `0x6FA240`：**0**；
  - → `0x98B440`：**383**；→ `0x98B460`：**128**；两个目标反汇编都是 **`ret`**（`0x98B440`、`0x98B460` 各 4 字节）→ assert/日志桩被 release 关掉；
  - AF 区引用到的字符串只有：**14 个 `af_*.c` 源文件名 + `../af/af_pd_set_area.h`** + 少量单字符（`'a'/'d'/'4'/'P'` 等，来自查表）+ `'af_main.c'`。
- ⇒ **“打开 AF 调试日志”没有开关可开**：V2.7 里 AF 的打印路径在编译期就没了（assert→`ret`，无 printf 串）。想拿 AF 内部量只能：读状态量 / 用 round11 的代码站点计数（需模型/探针）/ 读寄存器 dump（§4）。

**“hdmi dbg 同款 level”对照（用于排除）**：`hdmi dbg` 写的是 `0x116BB3C60`（u32，`0x6E5718 ldr x0,[#870]; ldr w1,[x0]; cbnz → 1→0`）。扫到 33 个该地址的 8 字节指针槽，**全部落在 `0x6E5870–0x6ED258`**（HDMI 代码）；无 AF/其它模块引用 → 不能拿它当通用 debug level。

**新发现之外的旧东西（别重复找）**：`rec_test` 6 个 lens/AF 项（834 §1）；`23 factory_inspection` 的 6 个 KFA/LCF 子项（834 §2）；`mov` console 19 条 usage、streaming 16 档（828/829/833）；`rec_test 1/23` 写 EEPROM（834 §5）。本轮没有推翻这些。

---

## 2. 两条新命令 + AF 状态名表（都在 app 内，外部 170 表进）

### 2.1 为什么值得看

- `work/hj_cmdtable_dump.txt`：`40 rec_mode_ctrl 0x11CF34220 … rec_mode_ctrl [mode] [arg1] [arg2]`；`42 sync_cam_lens_test 0x11CF34090 … sync_cam_lens_test`（usage 只有命令名）。
- 两个 handler 都在 **app 明文**：`0x11CF34220` → **file `0x4FE220`**（`rec_mode_ctrl`）；`0x11CF34090` → **file `0x4FE090`**（`sync_cam_lens_test`）。两者在 app 内的 **BL 调用者均 = 0**（只从外部表进）→ 解释了为何历次“orphan/usage”扫描没展开。
- 引用的串（file `0x1D2D170` 起）自解释：`sync_cam_lens_MfControl[...]`、`debug_mode_id(%d), rec_mode_id(%d), in_or_out(%d)`、`format(%d), movrate(%d), speed(%d), ex(%d)`、`eRecModeState = %d`、`psCurrentMode = %s`、`eRequestQue[] = `、`Request [%s]=%s is Accepted.`。

### 2.2 `sync_cam_lens_test`（file 0x4FE090；只做 MF 控制）

`w0=argc`、`x1=argv`；`atoi` 解析 `argv[1]`、`argv[2]`（`0xBBC`）。

| argv[1] | argv[2] | 打印 | 调用链 |
|---:|---|---|---|
| — (argc=1) | — | `sync_cam_lens_MfControl[LensState]` | `0x977A70(0,0)` → `0x945660(0)`（MF bit=0） |
| 0 | N | `[LensState]` | `0x977A70(0, argv[2])` → **`0x945660(argv[2])`**（N=0 清，N>0 **置 MF debug bit**） |
| 1 | 0 | `[EvmCommand][STOP ]` | `0x977A70(1,0)` → `0x9456E0(0)` |
| 1 | 1 | `[EvmCommand][START][FAR]` | `0x977A70(1,1)` → `0x9456E0(1)` |
| 1 | 2 | `[EvmCommand][START][NEAR]` | `0x977A70(1,2)` → `0x9456E0(2)` |
| 2 | 任意 | `[LensCommand]` | `0x977A70(2,argv[2])` → `0x945740(argv[2])` |

- `0x977A70(w0=slot, w1=arg)` 四条：`0→0x945660`（MF debug bit）、`1→0x9456E0`（EVM 命令）、`2→0x945740`（Lens 命令）、`3→0x945790`；**w0/w1 直接来自 argv**。
- 没有 usage 打印、没有 argc 上限检查（>2 的多余 arg 被忽略，argv[2] 仍按表用）。
- **`0x977A70` 全镜像 BL 调用者只有 `0x4FE0EC`/`0x4FE12C` 两处（都在本函数）** ⇒ 这不是通用 `keytest` 子入口，只是本命令的私有分派。
- **安全含义**：`sync_cam_lens_test 0 1` 就是“**置 MF debug bit**”；`sync_cam_lens_test`（无参）是“清 bit、回 normal”。**别把无参当“只读查询”。**

### 2.3 `rec_mode_ctrl`（file 0x4FE220；AF 状态名表的入口）

`argc <= 3` 直接返回 1（`0x4FE224–0x4FE240`，无打印）。`argc >= 4`：

`rec_mode_ctrl <debug_mode_id> <rec_mode_id> <in_or_out> [format movrate speed ex]`

- `argv[1]`→debug_mode_id，`argv[2]`→rec_mode_id，`argv[3]`→in_or_out；**仅当 `argc==8`** 时再解 `argv[4]=format、argv[5]=movrate、argv[6]=speed、argv[7]=ex`（`0x4FE348–0x4FE410`）。
- 打印 `debug_mode_id(%d), rec_mode_id(%d), in_or_out(%d)`（串槽 file `0x4FE448`）与 `\tformat(%d), movrate(%d), speed(%d), ex(%d)`（串槽 file `0x4FE450`，仅 8 参路径）。
- 分发（◆，`0x4FE2D8–0x4FE430`）：

| debug_mode_id | 动作 |
|---:|---|
| 0 | `0x839270` 打印当前状态（`eRecModeState`、`psCurrentMode`、`eRequestQue[]`）→ `0x93AED0` → 返回 |
| 1 | `0x838FA0(w0=rec_mode_id, w1=(in_or_out==1), w3=format, w4=movrate, w5=speed)`（w2 普通路径 0、argc==8 路径 1）→ **向 EVM rec 状态机发请求** |
| 2 | `0x838F30(1)` → 写直 `[0x116E60249]=1` → 返回 |
| 3 | `0x838F30(0)` → 写 `[0x116E60249]=0` → 返回 |
| 其它 | 直接返回 0（不请求） |

- **`rec_mode_id` 就是 22 名字表的 index**：`0x838FA0` 里 `w19=w0`，有 `cmp w19,#0xc`（movie）专门分支；打印 `Request [%s]=%s is Accepted.` 取 `[0x11EAD29C0 + w19*8]`（表见 §2.4）。`eRequestQue[]` = `0x10FA5DF80`（22×u32）；`0x838FA0` 会 `str wzr,[0x10FA5DF80 + w19*4]` 等。
- **`0x838FA0` 的唯一 BL 调用者 = `0x4FE42C`（本函数）**；`0x839270` / `0x93AED0` 的唯一 BL 调用者分别是 `0x4FE324` / `0x4FE328`（也都在本函数）；`0x838F30` 是共享 setter（另有 caller `0x8393B4`/`0x9362DC`）。
- 函数边界：`0x4FE220`（`rec_mode_ctrl`）；`0x4FE090`（`sync_cam_lens_test`）；`0x4FE470` 是另一个小函数（50×16B 表 `0x115D48678` 登记器），不在二者代码内。

### 2.4 22 个状态名（file `0x209C9C0` / VA `0x11EAD29C0`）

```
0 live       1 live2      2 hdmiLive   3 sh        4 sh2       5 sh3
6 af60       7 af120      8 af240      9 af480     10 afpd     11 afpd2
12 movie     13 zmCenter  14 zmCenter2 15 zmPinp   16 lowLive  17 highLive
18 movieLive 19 movieShot 20 suspend   21 3d
```

- 表的两个字面量指针槽在 file `0x8391F8` / `0x839328`（`0x839270` 的打印循环等用）；**AF 名 = index 6..11**。
- 143 §2.5 对 SDM 的推断（◇强，非表证）：`af60→SDM4(2028×1352@60)`、`af120→SDM5`、`af240→SDM6`、`afpd→SDM1`、`afpd2→SDM23(6084×1352,h=1)`。
- `0x838FA0` 是否成功、是否切 SDM、对 AF 统计有何影响：**○ 未证**。`debug_mode_id=1` 是唯一走 `0x838FA0` 的入口（`rec_mode_id` 可传 6..11）。**这是一条新作战面：可能把相机打到 `afpd/afpd2` 的读出态，而不必录制 60p**。

### 2.5 MF debug bit = `[0x1172C3F60]`（cam+0x7B80）

- 地址：`0x1172C3F60`（VA；PA `0x4_172C3F60`）；字面量指针槽 `0x11D37B6C0`（file `0x9456C0`）指向它。
- 写者：`0x945660(w0)`（唯一）：`ldr w2,[x3]; orr w4,w2,#1; and w1,w2,#~1; csel w0,w1,w4,le; str w0,[x3]` ⇒ `w0<=0` 清 bit0，`w0>0` 置 bit0；只在值变化时打印。
- 入口：`sync_cam_lens_test 0 <N>`（或直接 `0x977A70(0,N)`）；`0x977A70` 仅两处调用，都在 `0x4FE090` 内。
- 打印：`--MF_CONTROL CHANGE_DBG_MODE-- DSC DONOT SEND LENS_MFCTROL_COMMAND --` / `--MF_CONTROL CHANGE_NORMAL_MODE-- DSC SEND LENS_MFCTROL_COMMAND --`（`0x20B8790`/`0x20B87D8`）。`--MF_CONTROL_STATE = %s, Request STOP = (%d), FAR = (%d), NEAR = (%d)`（`0x20B8880`）是同族的 EVM/MF 状态打印。
- **读侧**：全镜像扫 `#0x7b80` 立即数（ldr/ldrb/ldrh/str…所有 scale）**0 条**；也没有别的指针槽指向 `0x1172C3F60`。⇒ 这个 bit 可能只在被内联/经 cam 基址+偏移别的形式读，或**这个打印只是提示、实际不生效**；本轮不能证“置 bit 真的停发镜头命令”（○）。**下一枪在模拟器里读 `0x945660` 后的 `cam+0x7B80` + 看 `lens MFCTROL` 发送函数是否被跳过即可判。**

### 2.6 外部表里另外两个未分析的 lens 调试入口（○，仅名单）

| idx | 名 | handler VA | usage 串 | 备注 |
|---:|---|---|---|---|
| 76 | `lns` | `0x11FC21400` | `lens debug command` | handler 在 `0x11FC` 外部模块，**代码不在 app** → 子命令未知 |
| 148 | `mnt_lens_ctrl` | `0x11FC21720` | `mnt lens ctrl command` | 同上 |

外部模块在 `work/mov_console_wire/logs/mw45-extstr.bin` 里只有字符串（36 KiB），**没有代码 dump**；`mw44-exttbl.bin` 只是命令表。⇒ 这两条只能等拿到 `0x11FC` 模块或全量运行期 dump 后再看。目前 **不能排除 `lns` 里就有 AF 调试子命令**（它名字最像）。

---

## 3. AF 内部计数 / 可直读状态（本轮新增：`ctx+0x798` 环）

### 3.1 `0x37E340`：af_pd_debug.c 的 eval 尾记录器（◆ 逐指令）

- 调用：**唯一 BL 来自 `0x389AEC`**，位于 `0x389AD8 bl 0x387D80`（PAS 回调）之后、`0x389AF0`（Y1 直方图）之前 ⇒ **每次 `0x389390` 事件处理（eval）尾**调一次。
- 入口判断：`[x0+0xC0]` 指针非 0 且 `*ptr!=0`，否则 `b 0x37E8EC` 走 `0x98B440` 断言桩返回。
- 该函数做两块工作：
  1. **已知快照**：整表 s16（`0x61A` B）copy → **`0x1_15C88990`**；`0x37E858–0x37E864` 在该缓冲写 u16 头 **`0x1329`**，随后拷若干字段（round11 `offline_s16scale_mechanism` §R8 已记）。
  2. **本轮新见**：`ctx+0x798`（u16）是 **12 槽 × 0xD8** 记录的写索引：
     - `0x37E37C ldrh w3,[ctx,#0x798]` → `%0x12`（`0x38E338E3>>0x22` 魔数除 12）→ `slot*0xD8`；
     - `w0 = (slot*0xD8 + 0x77) << 1` = `0xEE + slot*0xD8`，`x3=[ctx+0x790]` 为缓冲基址（`0x37E3B8 ldr x3,[x2,#0x790]`；`0x37E63C–0x37E650` 等 `strh [x3,x1]`）；
     - 末尾 `0x37E84C ldrh w0,[ctx,#0x798]; add #1; 0x37E854 strh w0,[ctx,#0x798]`。
  - `ctx = 0x1_15C0C1E0`（round11 口径）。
- **可读地址**：

| 量 | VA | PA | 宽 | 说明 |
|---|---:|---:|---|---|
| `ctx+0x790` 指针 | `0x1_15C0C970` | `0x4_15C0C970` | u64 | 12×0xD8 环缓冲地址（运行期分配，先读指针） |
| `ctx+0x798` 计数 | `0x1_15C0C978` | `0x4_15C0C978` | u16 | 每次 eval 尾 +1；`idx = count % 12` |
| 快照头 | `0x1_15C88990` | `0x4_15C88990` | u16 | 固定 `0x1329`（已知）；紧接 s16 表等 |

- 记录内容：`0x37E340` 的 s16 表/字段复制仍在；**12×0xD8 环里到底存了哪些字段、是否等价于 last-12-eval PD 快照尚未解**（○）。本轮只确证“有这块缓冲 + 计数”。**建议下一枪先 `dq 0x4_15C0C970` 得指针、`dw 0x4_15C0C978` 得 count**（只读）。

### 3.2 已有的可读量（不要当新）

- `S4C` = `0x4_15C89424`（u32，连续 F2 到位计数 0..5，清点 `0x383764/0x383788/0x388070/0x38A1B8`）——round11 `MASTER_CHAIN_BIBLE` §0-11。
- `ctx+6F0 / 0x706 / 0x57C / 0x560 / 0x580 / 0x6FB`、`S+0x78/0x98/0xA4/0xB4/0xBF/0xD0/0xB0` 等；`e390/call/commit/s16/pick_nn/pick_null` 等是代码站点计数（要探针，不是现成全局）。
- **没有**找到类似 `g_af_statistics[]`、`AF_RESULT_COUNT` 之类的持久统计块（全字符串/全 immediates 检索无命中）。**“AF 结果统计”只有 round11 那套“代码站点计数”**。

---

## 4. 工厂 AF 校准（KFA/LCF）与 s16 零点

### 4.1 已有（834）与本轮新增

| 项 | 写什么 | 本轮新见 |
|---|---|---|
| `15 KFA_MODE1` | `[0x1172BF620+0x55C] = 0x1050D` → 0x3D → 3 s → 0x24 | app 的应答：`0x632198` 读 `[0x115D5FEF0]+0xE4/E5` 两字节；非 0→`0x1050E`，0→`0x1050D`，写 `[+0x6A8]+4`（◇ 结果码） |
| `16 KFA_MODE2` | 同，`0x1050E` | 同上（0x1050D/0x1050E 是同一对 pass/fail 码） |
| `17 LCF1_ADJ` | 状态字节 `0x9361C0`：`0x10→0x13→0→0x12→0`；每次 `cmd 9`；`cmd 0x1F` 1/2 | 打印的 `[CMD][TSKCMD_SYNC_ADJUST]:part1(QFHD60P)/part2(DEBUG MODE1)/part3(LIVE)/part4(PINP)` 是调试/显示同步，不是相位 |
| `18 LCF1_ADJ_SP` | EEPROM 活动副本 `0x18820/22/24` 临时写：`0x8000/0x100/0x8009 → 0x8009→0x8011 → 0x800 → 0`；结束清 0 | 基线 `eep_fix` 三处全 0；像 flag 位，不是系数 |
| `19 LCF1_CHK`/`20 LCF2` | `0x1050F`/`0x10510` 码 → 0x3D/0x24 | 同属检查族 |

- `adj_kfa.c`（file `0x2E7A30–0x2E7B38`）/`adj_lcf.c`（`0x2E7B40–0x2E7DF8`）是**调整状态机**：
  - `adj_kfa` 里 `0x2E7A30` 读 `0x115BD13E8` 的 3 个 s16（`[0]`/`[2]`/`[4]`）、按 `w0=1..4` 选其一/最小值减 0x100；`0x2E7A90` 读 `[0xAE0]` 结构；断言用 `adj_kfa.c`（`0x2E7AAC`）。
  - `adj_lcf` 管 `0x115BD13FC` 状态（0/1/2/3/4/5/6）；`0x2E7C1C` 进入 `0x2E7C38…` 分支，读 `cam+0x1F40/1F4C/1F53`，成功时 `0x837E30`/`0x83CCF0` 等、`cam+0x9FC` 写 `0x7FFF`（失败/清）等。
  - **这两个文件无 EEPROM 访问、无 s16/hdr/phase 变量**（grep `10F87`/`10F85` = 0；引用只有 cam 状态 + RAM 状态）。
- ⇒ **判定（◇）**：KFA/LCF 属于“工厂检查/调整状态机”和“显示同步/临时 flag”，**不是**“相位零点 / 视差系数”的校准数据。没有证据表明 `0x1050D/0x1050E` 会写任何 AF 校准值（它们读的是 2 字节判断码）。

### 4.2 零点从哪来（按勘误后 `offline_30p_s16_20261218` §0.0）

```
u   = 1024·w0/w3            (w0 = 簇内 plane0 和；支(i) w3=1、w0=单相；见 s16_magnitude_why)
S1  = 0x100000 − 16384·(hdr_b−hdr_a)/m        (0x379D2C；(0x4000000−t1)>>6)
s16 ≈ 0.1031·m·(1024·P̄ − S1)/(A·d0)           (P̄ = 簇均值 plane0)
⇒ P_zero = 1024 − 16·(hdr_b−hdr_a)/m           (hdr=0 → 1024)
```

- 来源链（◆，30p 报告）：`hdr_a(f0)=DTO+0xAE4C ← jobB+0x110 ← jobA+0x118 ← desc8+0x29C`；`hdr_b(f0)=+0xAE54 ← …+0x2A4`；face1 = `+0xAE5C/+0xAE64 ← desc8+0x2AC/+0x2B4`。**app 内没有写者**（全镜像立即数 store 0 条；`0x8AE310` 是裸 ret），所以现状**几乎一定是 0** ⇒ `S1=0x100000`（=1024×1024）⇒ **零点 P̄=1024**。
- 支(i)（近参考支）下 `u−S1` 的 hdr 项精确抵消（`P̄=ref` 时）——要改零点只能在**支(ii)**（簇/多数支、`w0=Σ`）成立；这与 round11 的结论一致（60p 的 440 是支(ii)? ○）。
- `A`（`lensDataProc` 23×11 u16 折半表/`0x78F6E0`）、`d0`（`0x790420` 的双精度）、`m=(recval&0xff)+1` 是另三个量；`A、d0` 同镜头/姿态应同；`m` 在 5 个 pdmulti 窗为 1。

### 4.3 “能不能不通过 factory test 改零点？”

**能改了也不叫校准——只有运行时数据字段：**
1. **`hdr_a/hdr_b`（S1）**：改 `DTO+0xAE4C/+0xAE54`（face0，face1 `+0xAE5C/+0xAE64`）或它的上游 `desc8+0x29C/+0x2A4`（同 face1 `+0x2AC/+0x2B4`）。这些是 **DRAM 运行期字段**（不是 eep_fix）；改一行就改 `P_zero`。要 S1=当前 `1024·P̄`：`hdr_b−hdr_a = −(1024·P̄−0x100000)·m/16384`（P̄≈2663,m=3 → ≈−307；P̄≈1024 → 0）。
   - ⚠ 它**对 30p/60p、所有格/所有 face 全局生效**；`hdr_a/hdr_b` 的字段宽/符号性未证；可能超出字段范围；改前先同拍读 `hdr`（现在是 0 还是非 0）。
   - ⚠ 这是“把零点挪到当前 P̄”，不是修复 P̄；P̄ 逐格/逐拍变，挪一次只能让某一刻某一格 s16≈0（且 `s16=0` 本来就会锁止 target，见 pool_whatif §6）。
2. **`A·d0`**（lens 表 / defocus 表）：只缩放幅度，不改符号、不改零点（除非也改）。
3. **`m`**：`m` 变会改 S1 的 hdr 项与整式，但 m 来自 block 的 recval，不是可写标定。
4. **无 EEPROM 零点字段**：eep_fix 里已知的 AF 相关只有光圈门阈值 `0x5C26/0x5C40/0x5C7E`（284/285；本机 live 0x0708=1800）及与 AF 门相关的 `0x5C20–0x5C32` 一带（历史 V2.4 改过）；**没有**“phase zero offset / 视差系数 / per-lens 零点”字段被找到。KFA/LCF 也不是（§4.1）。

**结论**：**“校准零点”这条路在现有静态证据里不存在**——s16 的零点是公式算出来的（`S1`），不是 eeprom 标定常数。若一定要走“把零点调到 s16≈0”，只能**运行时改 DTO/desc8 的 hdr 字段**（§4.3-1）或在 producer 侧把 P̄ 拉回 1024；二者都是全局/数据层，不是“工厂 AF 校准”。

---

## 5. 新线索表（字符串 / 地址 / 读写者 / 能不能用）

| # | 线索 | 串 / 地址（file；VA） | 谁写 / 谁读 | 判定 | 能不能用 |
|---|---|---|---|---|---|
| N1 | `sync_cam_lens_test`（MF 控制测试） | 外部表 idx 42；handler file **0x4FE090** = VA 0x11CF34090 | 只从外部表进；`0x977A70` 只被本函数两处调 | ◆ 命令/参数；○ 效果 | full 模拟器可试；**真机不要跑** |
| N2 | `rec_mode_ctrl`（AF 状态请求入口） | 外部表 idx 40；handler file **0x4FE220** = VA 0x11CF34220 | `0x838FA0` 唯一 caller 0x4FE42C | ◆ 参数/打印；○ 效果 | full 模拟器可试；真机不要跑 |
| N3 | AF 状态名 `af60/af120/af240/af480/afpd/afpd2` | 表 file **0x209C9C0** = VA 0x11EAD29C0，index 6..11 | 读：`0x839270` 等打印；请求：`0x838FA0` | ◆ 名字表；◇ SDM 对应（143） | `rec_mode_ctrl 1 <6..11> …`；○ 是否切 SDM |
| N4 | MF debug bit（停发 lens MFCTROL） | **0x1172C3F60**（u32 bit0，cam+0x7B80；指针槽 file 0x9456C0）；setter **0x945660**；`0x977A70(0,N)` | 写：0x945660；读：未找到（`#0x7b80` 扫描 0） | ◆ 写/打印；○ 读侧/真效果 | **2380 可读/可写**（DRAM，非 EEPROM）；先读后改，单变量 |
| N5 | `ctx+0x798` 12 槽环索引 | VA `0x1_15C0C978` (PA 0x4_15C0C978)；buf ptr `0x1_15C0C970`；环 `[ctx+0x790]+0xEE+slot*0xD8`；ctx=0x1_15C0C1E0 | 写/增：`0x37E340`（0x37E84C–58）；读：同函数 0x37E37C | ◇ 新（字段未解）；◆ 指令 | **只读可做**：dq/dw 两地址；下一枪 |
| N6 | iefw SEN_AFPB dump | ID `0x1068`(All), `0x1069`–`0x106B`(0–2), `0x2B`(3) | dispatcher `0xF7C2A0`；表 `0x21F1508`（`[0x11D9B2350]`） | ◆ 表映射；○ 触发 | 只读寄存器 dump；入口疑似外部 `dumpreg_isp`（idx 0）→ full 镜像试 |
| N7 | iefw STAT_AF dump | ID `0xC`(总), `0x4B0`(AF0 总), `0x4B1`(AF1 总), 子块 `0x1D4C0–C5`/`0xB71B64–66`/`0xB71C2C–2E`/`0xB71C90–A1`/`0xB71CF4–F5`（AF0）；`0x1D524–29`/`0xB74274–76`/`0xB7433C–3E`/`0xB743A0–B1`/`0xB74404–05`（AF1） | 表 `0x22387D0`；服务函数 0xfc0fd0 等 | ◆ 表映射；○ 触发 | 只读；与 N6 合用；两张表 ID 各自编号（0x4B0 在 SEN 表=`SEN_SG_All`，在 STAT 表=`STAT_AF0`），需上层 category 选择（未追） |
| N8 | KFA 结果判定 | `0x1050D/0x1050E`；读 `[0x115D5FEF0]+0xE4/E5`；写 `[...+0x6A8]+4` | 0x632198–0x6321BC | ◇ 结果码推断 | 只读理解；不要跑工厂检查 |
| N9 | `lns` / `mnt_lens_ctrl` | ext idx 76/148；VA 0x11FC21400 / 0x11FC21720 | 外部模块，**无代码** | ○ | 需要 0x11FC 模块 dump；最有可能藏着 AF 调试子命令 |
| N10 | 零点杠杆 hdr | DTO `0xAE4C/54/5C/64`（← desc8 0x29C/2A4/2AC/2B4） | app 内无写者（可能 0） | ◆ 公式链；○ live | **2380 写 DRAM** 可行但全局；必须先读 `hdr` + `m`；见 §4.3 |
| — | HDMI dbg level | 0x116BB3C60 + 33 ptr slots 0x6E5xxx–0x6EDxxx | 仅 HDMI | ◆ 非 AF | 不能用（不是通用 level） |

---

## 6. 红线与安全边界

- 🔴 **真机禁止**：`rec_test 1`（写 eep 0x29D9/0x189BA）、`rec_test 23` 全部（**尤其 `LCF1_ADJ_SP` 写 eep 0x18820/22/24**、`XTK_ADJ`、`KFA_MODE1/2`）、`rec_test 9 rom_write`；HJ Shell 的 `write_ow/write_fix/write_adj/write_exp/write_temp/write_rom`。这些是 factory 校准/EEPROM 写，无回滚 = 不可逆。
- 🔴 **`sync_cam_lens_test` / `rec_mode_ctrl` 真机也不要跑**：前者会切 MF debug bit、发 FAR/NEAR 镜头驱动；后者会向 EVM 状态机请求状态（含 `af60..afpd2` 状态）。只在 **full 模拟器**（外部 170 表已注册）里试。
- 🟠 `0x1172C3F60`（MF debug bit）是 DRAM 字（不是 EEPROM）；2380 可读/写，但**先只读**；若写，必须单变量、留原值、回滚。`ctx+0x798` / `ctx+0x790` 只读。
- 🟠 `hdr_a/hdr_b` 是 **DRAM 运行期数据**（非 eep）；在真机服务模式写 DRAM 属过去 `2380 写 DRAM` 范围，但会全局改 s16，需要单变量/判据/回滚；**不是**“校准”。
- ⛔ 不写 NAND/loader1/program#0/compress_pr/内核区；无回滚包不刷机；不碰 PLAY+半快门。
- ✅ 本轮：只读 + 只写本报告；未连相机、未跑 QEMU、未写 EEPROM/DRAM。

---

## 7. 下一枪（最小读 / 想试的动作）

1. **只读就能做（2380）**：
   - `dq 0x4_15C0C970` → ring ptr；`dw 0x4_15C0C978` → `ctx+0x798` 计数（记前后差，判是否每次 eval 增）；然后 dump 该 ptr 的 12×0xD8 看最后几槽（配合 `0x1_15C88990` 快照）。
   - 同拍读 `hdr_a/b`（`DTO+0xAE4C/+0x54/+0x5C/+0x64`）确认是否 0；若否，记 `m/A/d0` 做 §4.2 反算，看 60p 的 440 是不是 H_S1。
   - 读 `0x1172C3F60` 与 `0x1_15C0C1E0+0x798` 的初始值（idle）。
2. **full 模拟器里试（不写真机）**：
   - `sync_cam_lens_test 0 1`（置 MF bit）/ `sync_cam_lens_test`（清）；回读 `[0x1172C3F60]` 与打印；`sync_cam_lens_test 1 1`（FAR）/ `1 2`（NEAR）看 `0x9456E0` 行为。
   - `rec_mode_ctrl 0 6 1` 先看当前 `eRecModeState`/`psCurrentMode`；再 `rec_mode_ctrl 1 6 1`（af60）、`1 7 1`（af120）、`1 10 1`（afpd）、`1 11 1`（afpd2）看是否 Accepted、`eRequestQue[]`/`eRecModeState` 是否变、SDM 是否变（配 0x839270 打印）。
   - 试 `dumpreg_isp`/N6–N7 的 dump ID（若外部表命令可用），看能否打出 `STAT_AF` 的寄存器；只读。
3. **不要再找**：AF debug level/日志（无）；w28/w3（判死）；`/10` 缩放（诊断旋钮）；KFA/LCF 当零点校准（无证据）。
4. **未解（○）**：`0xF7C370`（iefw dump dispatcher 外层）怎么被调用；0x11FC 外部模块的 `lns`/`mnt_lens_ctrl` 子命令；`ctx+0x790` 环记录 schema；`0x838FA0` 的 `rec_mode_id` 是否真的切 SDM。

---

## 附：本轮关键新地址速查

| 量 | file | VA | PA |
|---|---:|---:|---:|
| `sync_cam_lens_test` handler | `0x4FE090` | `0x11CF34090` | `0x4_1CF34090` |
| `rec_mode_ctrl` handler | `0x4FE220` | `0x11CF34220` | `0x4_1CF34220` |
| MF debug flag `[0x1172C3F60]` | — | `0x1172C3F60` | `0x4_172C3F60` |
| MF debug setter | `0x945660` | `0x11D37B660` | `0x4_1D37B660` |
| MF dispatcher | `0x977A70` | `0x11D3ADA70` | `0x4_1D3ADA70` |
| AF state name table | `0x209C9C0` | `0x11EAD29C0` | `0x4_1EAD29C0` |
| af_pd_debug eval-tail fn | `0x37E340` | `0x11CDB4340` | `0x4_1CDB4340` |
| `ctx+0x790` ptr / `ctx+0x798` count | — | `0x1_15C0C970` / `0x1_15C0C978` | `0x4_15C0C970` / `0x4_15C0C978` |
| s16 snapshot buffer | — | `0x1_15C88990` | `0x4_15C88990` |
| iefw dump dispatcher (SEN) | `0xF7C2A0` | `0x11D9B22A0` | `0x4_1D9B22A0` |
| SEN dump type table | `0x21F1508` | `0x11EC27508` | `0x4_1EC27508` |
| STAT dump type table | `0x22387D0` | `0x11EC6E7D0` | `0x4_1EC6E7D0` |

> 复现：`.venv-mac/bin/python` + capstone 5.0.7 直读 `work/compress_pr_app.bin`；本轮脚本 `/tmp/afdbg/{xref.py,scanstr.py}`（临时，不入库）。引用请以 `file` 地址为准（VA/PA 已按 `+0x11CA36000/+0x3_00000000` 算好）。
