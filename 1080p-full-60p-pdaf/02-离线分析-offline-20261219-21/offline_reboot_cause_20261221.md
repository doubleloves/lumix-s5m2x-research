# 离线：S5M2X「震动 + 黑屏 + 重启」机制分析（2026-12-21）

> 00:53–01:13（20 min 硬时限）｜**只读离线，未连相机**｜只写本文件。
> 输入：12-21 00:5x 真机事实（lead 给）+ S5M2X V2.7 的 `work/program_decomp/{sub,artifacts}`、`work/compress_pr_app.bin`（VA=`0x1_1CA36000`+file）、`work/program_decomp/sub/00_rtos.bin`（VA=`0x1_0F926000`+file）、`work/program_decomp/sub/devicetree.dts`、`work/program_decomp/artifacts/config/kernel.config`、`work/alldiff/rootfs/v27_{r0,r1}_x`，以及 round11 既有报告。
> 级：**◆** 本轮指令/配置直读 ｜ **◇** 强推断 ｜ **○** 未证/需真机判据 ｜ **✗** 已排除/证伪。

---

## 0. 一页纸结论

| # | 问 | 答 |
|---:|---|---|
| 1 | **谁触发的复位？** | **最可能是 SoC 的 SP805 看门狗（`0xC86C000`）**：RTOS/实时管线被搞挂（挂死或 `b .` 异常环）→ 没人喂狗 → 硬件复位。**不是** Linux panic 自动重启（`CONFIG_PANIC_TIMEOUT=0`、cmdline 无 `panic=`、无 pstore）、**不是** OSD117 自杀（0x37C fatal 只到 UI 提示），**不是** app 主动 `SYSTEM_RESET`（全 app 只有 PSCI `CPU_ON`/`CPU_OFF`，无 reset SMC；无 reset 寄存器字面量）。**◇** |
| 2 | **为什么「去 hooks」更严重** | 两个 hook 正是 S9 `hw_mode=19` 路径**补齐的传感器寄存器**：**caveCr**（`ims_set_roi` 后写 `reg 0x0003 = 0x13 (orig_en)`）和 **caveA**（离开 19 时把 10 个 S9 专有 reg 写回 S5 默认）。去掉后：进 19 后 `reg3` 仍是上一档 S5 的旧值（S9 186 表**不含** 0x3，只靠 ims_set_roi 动态补）；离开 19 时 S9 的 10 个 reg（0x12/0x26/0x2a/0x3c/0x4b/0x4c/0x4e/0x4f/0x50/0xb8）**留在传感器里**（S5 全 32 张表从不写它们，永远盖不掉）。⇒ **传感器读出/ROI 状态破碎 → 帧同步/等帧超时或异常**。带 hooks 时切 60p 是通的（fatal 发生在 REC 之后）；去 hooks 后**切模式当场就**进这块破碎状态。**◇**（机制方向强，具体是哪一级等待/异常 ○） |
| 3 | **「震动」是什么** | 同签名先例已有两次（`551` v7.21 重 cave 热路径、`v95evf` 批 B CARRIER/FRAME → 都是**震动+黑屏+重启**，都判为实时路径被打断后的 watchdog 复位）。震动最可能是**复位/上电时镜头/光圈/IBIS(OIS) 的执行器回零/复位声**，或 OIS 环路在坏传感器/坏模式下被打到限位；**没有**静态代码能把「震动」单拎出来归因（○）。 |
| 4 | **花屏（若非 VdOut18）** | v2 全量那次的「花屏 + OSD117」发生在 **REC 之后**（切模式本身正常）；更像 **REC 触发 eSM42/SDM18 的 S9-几何链时，传感器/ISP 的 ROI·时序·输出宽度不一致**（S9 表 + 0x177 ROI 起点 + 只补了 0x13 reg3，但 h/v 几何/时序仍按 S5 的 eSM42 算），产出的是**几何对不上的帧**；`VdOut18` 只是其中一条已知候选（这份 3042→6064 的错配在旧 v1 也属「花屏」），**不能只看它**。◇ |
| 5 | **下一步** | **先恢复 hooks（v2 全量）**——它把「切 60p 就重启」压回「切 60p 正常、REC 才 OSD117」。若要隔离：先只上 **caveCr**（reg3=0x13），再上 **caveA**（10 reg 清理）。每次 fresh boot 读 `/proc/uptime`；**不要**在无 hooks 下再切 60p。判据见 §6。 |

---

## 1. 真机事实（12-21 00:5x，lead 给）

- **v2 全量（6 部分，含 caveA/caveCr）**：切 FULL 1080p59.94 → **没事**；按 **REC → 花屏 + OSD117「请关闭相机」**（0x37C→0x177700(2)→0x1774E0→0x2A1E40(0x3033)→OSD117 链）。
- **v2 去 hooks**（把 `ims_set_mode` 0x1D172BD0 的 `6818e317` 回滚 `a9bd53f3`、`bl ims_set_roi` 0x1D3B1480 的 `5c1eda97` 回滚 `97f70208`；cave 内容还在但无人调；**其余 39 条不动**）：**切到 FULL 1080p59.94 就「震动 + 黑屏 + 重启」**（没到 REC）；重启后 uptime 归零；`/var/log/dmesg` **只有本次启动日志、无 pstore**。
- 更早（v1 全套 19:47、A/B、M1、M1+param、state A 等）：全是「花屏 + OSD117」或「半幅」——**从未黑屏重启**。
- 口径：`VA = 0x1_…`，`PA = VA + 0x3_00000000`；app file = VA − 0x1_1CA36000；RTOS file = VA − 0x1_0F926000。

---

## 2. 设备里的复位 / 重启路径（逐条查过）

### 2.1 Linux 侧：**排除** panic→reboot、排除 Linux SP805

| 项 | 证据（本轮直读） | 判 |
|---|---|---|
| `CONFIG_PANIC_TIMEOUT=0` | `kernel.config:4300`；`CONFIG_PANIC_ON_OOPS` 未设（4298）；cmdline（12-17 dmesg）`rdinit=/sbin/finit root=/dev/mtdblock0 … nr_cpu=1 nokaslr loglevel=0 console=null`，**无 `panic=`** | ✗ **panic 不会自动重启**；且 `console=null`+loglevel=0 也看不见 panic 串 |
| `CONFIG_PSTORE` 未设 | `kernel.config:3898` | ✗ 无 pstore/ramoops 是**编译期就没有**，不是「没抓到」。⇒ dmesg 只有启动日志完全正常 |
| SP805 watchdog | `CONFIG_WATCHDOG=y`/`CONFIG_ARM_SP805_WATCHDOG=y`（2073/2086）**但** DTB `watchdog@c86c000` `compatible="arm,sp805"` **`status="disabled"`**（`devicetree.dts:468-477`）⇒ 驱动不 probe、没有 `/dev/watchdog` | ✗ Linux 侧没开这个 WDT |
| rootfs 喂狗/重启进程 | 全 rootfs0/1（`v27_r0_x`、`v27_r1_x`）**strings 无 `watchdog`/`wdt`**；无 `watchdogd`；无 init 脚本调 reboot | ✗（无 userspace watchdog） |
| `reboot` 系统调用 | Linux `reboot()`/PSCI 路径最终到 EL3 `SYSTEM_RESET`=`b .`（见 2.2）| 也只可能停在原地等 WDT |

### 2.2 RTOS 侧：异常 = **死循环**，不是 reset；reset 只能靠看门狗

- **VBAR_EL1** = file `0x10800`（VA `0x1_0F936800`）。同步异常入口 `0x10A00`：`EC==0x15`(SVC) → 系统调用 `0x10F95AE80`（正常）；**其余同步 EC**（0x22/24/25/26/30/31/38/3A/3C …）→ `0x10C00` → `0x11F90`：存 ESR/ELR、把 `[0x1_0F938010]+0x4000+0x24` 的 bit0 置位、调 dump，然后 **`0x10F937FD0: b .` 原地死循环**（◆ 本轮反汇编）。
  ⇒ **RTOS 同步异常/fault 不会 reset —— 它挂死；重启必须是外部看门狗干的。**
- RTOS `assert` 路径静态即死（仅 `0x63F68`←`0x63FD0`，后者 BL 调用 0 个）；`<< SYSTEM REBOOT >>`/`SHUTDOWN` 串 **0 引用**（`729d` 已证，本轮复读一致）⇒ 没有「RTOS 自己复位」的活代码路径。
- EL3 PSCI：`0x0820BE44`（`0x84000009 SYSTEM_RESET`）= **`b .`**（hang，等看门狗）—— `228` 已解。`SYSTEM_OFF` 走 `0x08201FFC` 关机流程（不是重启）；`SYSTEM_SUSPEND` 写 warm 握手后 `wfi`。
- app 内 `smc #0` 只有 3 处真调用（指令地址 `0x11CF4347C`=CPU_OFF `0x84000002`；`0x11D3D6E94`/`0x11D3D6EF4`=CPU_ON `0x84000003`，CPU 热插拔）。**没有 `SYSTEM_RESET` 的 SMC**；app 也无 `0x1BA00200`/`0x1BB00E00` 复位寄存器字面量 ⇒ **软件主动 reset 的路子不存在**。

### 2.3 真正的复位器：**SP805 WDT（app 内驱动）** ◆

**身份锁定**：`0x1_1D5337A0` 的报错分支把串 `sdk:DD_WDOG_Set_Load: input param error. wdog_load = 0`（file `0x217C858`，VA `0x1_1EBB2858`；字面量槽 file `0xAFD798`）经日志 thunk 打出来 ⇒ 这两个函数就是 **DD_WDOG 驱动**（`DD_WDOG_Set_Load` + tick）。

app 里**唯一**的 SP805 引用：file `0xAFD7E0` 与 `0xAFD8A0` 两处 `u64 0xC86C000`（VA `0x1_1D5337E0`/`0x1_1D5338A0`），代码只在一处：

- **`0x1_1D5337A0(w0)` = `DD_WDOG_Set_Load`**：`w0!=0` → `WDOGLOAD(0xC86C000)=w0`，返回 0（**只写 LOAD，不动 INTCLR/CONTROL**）；`w0==0` → 若 `*(u16*)0x10FAB2970` bit3 的调试开关开着就经 `0x1_1D533770` 打上面那句报错，返回 `0x9001`。
- **`0x1_1D5337F0`（tick，唯一调用者 = 跳板 `0x1_1DB028B0: b 0x1_1D5337F0`，在 `0x1_1DB02830…` 的 16 B/条 stub 表里）**：
  ```
  c = *(u32*)0x1178B529C                       # 倒计时
  if c > 1: c--; WDOGLOAD=0xFFFFFFFF; INTCLR=1; ret   # 平时：满载 + 喂
  elif c == 1:  c=0; w0=*(u32*)0x1178B5298; bl 0x1_1D5337A0; INTCLR=1
  else (c==0):  if (*(void**)0x1178B5290) call it; INTCLR=1
  ```
  ⇒ 这是**有倒计时/回调的看门狗状态机**（平时把 SP805 载成 `0xFFFFFFFF` 近乎「放长线」，倒计时到 0 时调回调再喂）。三个状态字在 `0x1178B5290/298/29C`（共享 DRAM，离线读不到初值 ○）。**「超时后自己重启」的静态挂点只有这一处**：倒计时到 0 → 调 `*0x1178B5290`（回调）+ 喂狗；回调是什么（复位/通知/换超时）离线读不到 ○。
- **超时值：○**（`WDOGLOAD` 实际写的是运行期变量；`0xFFFFFFFF` 时按 SP805 24 MHz 量级是「很长」，不能当成实测超时）。
- **谁把 WDOG 的 Control(0x008) 打开：○** —— app 只写 `LOAD`(+0) 与 `INTCLR`(+0xC)，**没有任何代码写 `WDOGCONTROL(0x008)`**；1.7 MB RTOS 也对 `0xC86C000` **0 引用**（`WDOG` 只是名字表里的一条资源名：`00_rtos.bin` 0xA7B98，id 0x83，无地址）。⇒ 使能只能来自 bootloader/ROM 或硬件默认（本轮无法离线证；**若真机一直不喂狗到某阈值会重启**，那就能对得上「切换失败后若干秒 → 黑屏重启」）。
- **旁证**：历史上两次完全相同的「**震动+黑屏+重启**」=`551`（v7.21 在 monitor 热路径塞重 cave→实时超时→判 watchdog）与 `v95evf` 批 B（CARRIER/FRAME 读 MMIO / 解引用 frame_desc → 疑 data abort→异常死循环→watchdog）。**这个症状组合在本项目里就是「实时路径断 → 看门狗复位」的签名**，不是 UI fatal。
- 另一候选（○，无代码证据）：外置 supervisor MCU（GP2 公开资料里的 "Moorea"/`t frw mcu heartbeat` 一类）。app 有 `sub_micon_ctrl_*`/`SUPERGUN_COM_*` 串，但没有找到「心跳超时→复位」的代码。排在 SP805 之后。

### 2.4 OSD117 之后有没有自动关机/复位？**没有**（✗）

`0x37C→0x177700→0x1774E0→0x2A1E40(0x3033)→OSD117` 是**设备状态枚举 → UI 提示**，"请关闭相机"是**让用户自己关机**的文案。v2 全量打到 OSD117 之后系统仍活着（还能被观察/断电），并未自动重启。⇒ **重启不是 fatal 链的下一步**，是另一条路（WDT）。`0x37C` 的 42 槽状态表 / 无自动 reset 调用已在 `offline_0x37c_source_deep`、`729d`、`687` 反复核过。

---

## 3. 为什么「v2 去 hooks」更严重（切模式就重启）

v2 全量 vs 去 hooks 的**唯一差别**就是两条 4 B detour：caveA（`ims_set_mode` 入口，`old==19 && new!=19` 时发 10 对 cleanup regs）与 caveCr（`bl ims_set_roi` 返回后、`req[+8]==19` 时写 `reg 0x0003 = 0x12+(req[+4]!=0)`）。**其余 39 条写码（186 表/SPI 描述符/0x177 ROI 起点/12×VFR/…）两边完全相同。**

### 3.1 caveCr 丢的：**reg 0x0003 的 0x13**

- S9 的 186 表 **不含** 0x0003，也不含 S5 的 0x22–0x25（S9↔S5 重叠 176 个 reg；S5 独有 5 个）。S9 的 0x3 是 `ims_set_roi` 里**动态补**的：`val=0x12+(req[+4]!=0)`（S9 `0x11CA9A8C4..8D0` 直读），v27 唯一调用路径 `req[+4]` 恒 1 ⇒ 正常应写 **0x13**（◆ `offline_v2_orig_en_hwmode`）。
- **去 hooks 后**：`tg_ims_ctrl` 的 ROI 起点仍是改过的 0x177，但 `reg3` 保持**上一档 S5 模式的旧值**（S5 181 表写过 0x3，值不是 0x13）。**「ROI 起点=0x177」+「reg3=旧值」这一对是 S9 才有的配平**（S9 表→0x177→0x13 三件套）；缺 0x13 的传感器 ROI 状态是**半套**。
- 直接后果候选（◇）：ROI 读出窗口/原点错位 → 无有效帧/帧同步超时 → 等帧的任务超时或拿空指针 → RTOS 异常/挂死 → WDT。

### 3.2 caveA 丢的：**离开 hw_mode=19 时 10 个 S9 专有 reg 的回收**

- S9 186 表写了 10 个 **S5 全 32 张表从不写**的 reg（0x12=0x33、0x26=7、0x2a=0、0x3c=1、0x4b=0xf6、0x4c=1、0x4e=0xf6、0x4f=1、0x50=0x2c、0xb8=0x15）。S5 自己**没有**「默认值」可抄（0 重叠）；caveA 的恢复值是从 S9 9..23 组公共值拿的（0/2/2/0/0xd6/0/0xd6/0/0x34/3）。
- **去 hooks 后**：凡是走到「19 → 别的 hw_mode」（切菜单/图像区域/帧率/录制的中间档）都会把 0x33、0xf6、0x2c、0x15 这些 **S9 才合法的值留在 S5 的传感器里**，而 S5 的 181 表根本不会去清它们 ⇒ 下一次进任意 S5 hw_mode，传感器就等于**带着 S9 残值**运行（模拟/PLL/读出时序类参数，具体语义○）。
- 这与「切到 FULL 1080p59.94 就出事」吻合：切到 60p 的菜单路径会经过**多个 hw_mode 切换**（图像区域/FHD59.94 的中间态），一次 `19→x` 的退出就把 10 个残值写进 S5 真机状态。
- **与全量对比**：勾上 hooks 时，切 60p 这一路被 caveA/caveCr 维持成「合法 S9 状态」→ **切模式 OK**；到 REC 才因为别的（SDM18/S9 几何给 eSM42 那条链）报 0x37C/OSD117。

### 3.3 流程/返回值？**不是**

- caveA 保存 x0–x7/x30、原样重放首指令 `stp x19,x20,[sp,#-0x30]!` 并 `b 0x1D172BD4`；caveCr 保存 x0–x3/x30、先 `bl 0x1D171CA0` 原 ims_set_roi、再补 reg3、`ret` 回 `0x1D3B1484`。两段 Unicorn 20/20 PASS（`offline_v2_stub_asm_unicorn`）。**返回值没有改**：`ims_set_mode` 的返回值由原函数后半设；`ims_set_roi` 的返回值本来调用者也不消费。
- 唯一副作用是 cave 里多调了 sync/queue helper（会吃 IMS staging/queue 状态）。但带 hook 的切换是通的 ⇒ 无碍（◇）。
- 所以「去 hooks 后更严重」**不是流程变了**，而是**少了两次寄存器写入**。

### 3.4 排序

**最可能 = 先丢 caveCr 的 reg3（切到 19 内、ROI 路径）＋ caveA 的 10 reg 残值（切档路径）→ 传感器帧同步/等帧超时 → RTOS 异常→`b .` 死循环或任务停摆 → SP805 WDT 复位**。◇
（若只能选一个：**caveCr/reg3** 是「进入 19 后立刻生效」的那个；caveA 是「离开 19 后污染下一档」的那个。哪一条单独就够触发，需一枪隔离验证。）

---

## 4. 「震动」是什么

- 同签名两次先例（`551`、`v95evf`）都伴随 **watchdog 复位**；当时的「震动」被当作「实时路径被打断→看门狗」的形态特征，而不是一个单独可定位的部件。**本轮没有找到新的振动源代码**（○）。
- 候选（按可能性）：① **镜头/OIS/光圈回零 + 上电初始化**（复位触发的镜头机构声，最容易解释「重启前/复位瞬间」的震动）；② **IBIS/OIS 执行器**：模式切换/坏 ROI 让 gyro–OIS 环推到限位（app 有 `bis_adj`/`ServoError`/`OIS pos`，但那是 RTOS 结构，静态到不了）；③ 机械快门或 AF 马达（可能，但没有 → 静照/快门 的路径证据）。
- 时间关系（○）：若是「先震动、后黑屏」，更像 ①/② 先在坏状态里动作、随后 WDT reset；若是「黑屏后一两秒才震动」，几乎就是 ① 的复位/上电 homing。现场一眼即可区分（震动在黑屏前 or 后），建议下次记录。

---

## 5. 重新解释「花屏」（若非 VdOut18）

- **v2 全量的花屏是 REC 之后**（切 60p 时预览正常）——说明「切 60p 的显示器路径」没问题，问题出在 **REC 才切到的 eSM42/SDM18 链**。
- 两种时序：`eSM42→SDM18(a959，S9 #19)` 的**几何**与 `TG/SPI 表(hw_mode19)` 是一套；**但 h/v 大小、VdOut、行数、TX/encoder 仍按 S5 eSM42 的账本算**。REC 一旦启用 eSM42 这条 SDM 的**帧几何/宽高**（S9 是 6064×1136 的行/宽），下游（ISP/VdOut/编码器）还按 3042×? 的窗口收 → **一行/一帧的边界全错 → 画面碎**。这就是「花屏」的**几何不变式**解释，**不需要** VdOut18 这一个具体字段：`VdOut18` 只是这一族「谁还在用旧几何」的**候选之一**（本日另一路`offline_huaping_cause_20261221`在查）。
- **不是**「花屏=重启前兆」：全量那次花屏之后是 **OSD117 fatal（受控 UI 状态）**，没有重启；去 hooks 的这次**没有花屏**就直接黑屏重启 ⇒ 两者是**不同层**：fatal 是「状态机判了 NG → 提示」，重启是「等不到帧/异常 → WDT」。
- 另一种可能（○）：`0x37C` 之前的那些 CE/IEFW NG（`SET_ADDRESS`/`Link check`/`Crop & Zoom` 返回 `0x104` 之类，729d §1.2）会造成**帧内容错**而不是整屏黑 → 也更像「花屏」；但都还没真机采到。

---

## 6. 建议（验证 / 避免）

1. **先恢复 hooks = 回 v2 全量**（`v2_apply_20261221.py` 会同时写 26/27 两条 detour）；在没有新判据前**不要再投「去 hooks」这一枪**（切 60p 就重启）。
2. **隔离（一次只改一个变量）**：
   - 枪 1：v2 全量 **只去掉 caveA**（保留 caveCr）→ 看切 60p/REC 是否回到 OSD117；ok ⇒ caveA 只负责清残值。
   - 枪 2：**只去掉 caveCr**（保留 caveA）→ 若切 60p 就黑屏重启，则 **reg3 是主因**（最该先验）。
   - 若只想改一个字节验证：把 `0x1_1D3B154C` 的 `0x177` 先回 `0x16d`（ROI 起点）＋去 caveCr → 若不再重启，说明是「0x177+缺0x13」的配对问题。
3. **每次 fresh boot 先读 `/proc/uptime`**（应小）；出现黑屏/重启：**立即拔电池**，记录是否「先震动后黑屏」；回 2370 只读，不写 NAND。
4. **验证判据（一次性只读能分清）**：
   - 复位后 `cat /proc/uptime` → 归零 = 真重启；
   - 读 `dmesg | tail` 无 panic；`/proc/sys/kernel/panic` 应 0；
   - 若能赶在重启前：采 RTOS 异常标志位 `[0x1_0F938010]+0x4000+0x24` 的 bit0（0x11F90 置位）：**=1 → RTOS 异常**（则「异常→死循环→WDT」链成立）；=0 → 是别的阻塞/等待超时；
   - 读 `WDOG` 的 `RIS/MIS/LOAD`（`0xC86C010/0x14/0x0`）或 `0x1178B529C` 倒计时是否在动：**倒计时在动/复位源 = SP805** ⇒ 证实看门狗。若 WDT 寄存器没开、而复位发生 → 转向外部 supervisor MCU 候选。
   - 若将来要加「WDT 复位原因」的记录：`CONFIG_PSTORE` 没编，没有 pstore；只能靠 RAM 印记（DRAM 在 warm 复位后可能残留：写一个 magic 到 DRAM 某处 → 重启后读，判「WDT 复位」还是「掉电」）。
5. **不要**把「0x37C fatal 之后等一会自己关机」当机制——查无此路（§2.4）。

---

## 7. 未决 / 边界（老实说）

- **WDT 是否真的使能、超时值**：○。app 只写 LOAD/INTCLR，不写 CONTROL；RTOS 0 引用 `0xC86C000`；`WDOG` 只在 RTOS 资源名表里。使能来源（bootloader/ROM/硬件默认）离线查不到，还需真机读 `0xC86C008` 或 WDT 状态寄存器。
- **「震动」的部件**：○，只有两个历史同签名，无直接代码证据。
- **「哪个等待/哪条异常」**：○。没有现场 call stack/异常 ELR（console=null、无 pstore）。候选：等帧（VSYNC/EOS）超时、ROI/geometry 校验报 NG、异常→b .、任务挂死。用 `[0x1_0F938010]+0x4000+0x24` bit0 可二分。
- **caveA 的「恢复值」是 S9 的默认（◇）**，不是 S5 自己的；10 个 S9 专有 reg 的语义未解。
- 本报告**只静态读 + 推理**，没有连接相机，没有运行模拟器。改动方向需真机一枪验证（建议顺序见 §6）。
- 参考：`offline_s9_19_v2_port_map_s5m2x_20261220.md` §3、`offline_v2_stub_asm_unicorn_20261220.md` §3/§6、`offline_v2_orig_en_hwmode_20261220.md`、`offline_0x37c_source_deep_20261220.md`、`729d`、`551`、`v95evf` 事故、`228`（PSCI）、`443` §6.5（SP805）。
