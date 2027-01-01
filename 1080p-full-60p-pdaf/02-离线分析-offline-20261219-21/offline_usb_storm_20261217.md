# 60p 录制期 USB re-enumeration storm · 离线归因 · 2026-12-17

> 范围：**全程只读离线**（未连相机、未写 NAND、未改其他文件）。数据源：`work/round11/dmesg_now.txt`（16:45:05 起那次 boot 的 dmesg 快照，uptime 0–616 s，截到 16:55:21）、本机 `log show`（可回溯到 12-16 07:28；本报告查了 12-17 09:00–18:10 与 12-14 00:00–12-17 00:00 的 `04da` 事件）、`research/oss/S5M2X/linux/linux-4.19.124` 源码、`work/dbgacm/v9.3b`、rootfs 全树、`work/compress_pr_app.bin`（36,160,000 B）、`work/round11/*.md` 与 `analysis/*.md`。
> 口径：◆ 直证 ｜ ◇ 强推断 ｜ ○ 待证。时间 = 本机本地时间（CST）。boot 对齐：host `16:45:14.009`（2382 枚举完成）＝ dmesg `8.759`（CONNECTED）⇒ **boot ≈ 16:45:05.25**（此对齐下 16:45:15.886↔10.543、16:46:54.103↔108.762、16:52:30.423↔445.120、16:54:59.727↔594.424 全部逐条吻合）。

---

## 0. 一页纸结论

- **◆ 这是设备（相机）侧自己把 USB 断掉又接回来，不是整机重启，不是 Linux oops。** host log 每次都是同一 `04da:2380` → `terminateDevice ... hardware connection lost` → 几乎立刻重新 `enumerated 0x04da/2380`（同 PID、同 Product、480 Mbps）；storm 中 `terminate→enumerate` 的中位数 **13.5 ms**（16:30–17:10 的 74 对里 50 对 < 30 ms，最小 9 ms），与 boot 的 1.2–1.3 s、人工 unbind/rebind 的 0.46–1.25 s 明显不同。没有一次变成 2382/2370。
- **◆ 相机侧 dmesg 与 host 逐条对齐**，storm 段**只有** `android_work: sent uevent USB_STATE=DISCONNECTED → CONNECTED → CONFIGURED`（+ `configfs-gadget gadget: high-speed config #1: c`、`did not send uevent (0 0 (null))`）。**没有** oops/BUG/WARN/panic、**没有** dwc3 报错、**没有** PM suspend/resume、**没有**第二次 `dwc3_milbeaut_probe`；uptime 连续（daily 亦记 /tmp、补丁、conloop 仍在）。
- **◆ 常规 Linux 用户态路径基本排除**：rootfs 全树里带 `/sys/kernel/config/usb_gadget/g1/UDC` 字面量的**只有 usbd**；S99 在 boot 对（存在的）usbd/ua/ua_p2 `SIGSTOP` 一次，只在 boot 动 UDC，conloop v3 只读 tty 不碰 UDC；`console.py unbind` 是人工命令；rootfs 里**没有 `soft_connect` 字面量**；`cclogic.ko` 只发 `UDC_VBUS` uevent（不改 UDC）；`usbhoststart`/`usbdevicestop` 的模块重载会留下 dwc3 重 probe 或 Host 模式打印——都**没有**；storm 时 host 也没有 `cableChangeOccurred`（cable 只在 14:50/15:00/16:35/16:45/17:15/17:17 电源周期前后出现）。
- **◆ 新发现（关键）：app 镜像里有直接复位 DWC3 的代码。** file `0x1016ef0–0x1017090`（第二套 `0x10170b0–0x1017278` + helper `0x10172a0`）直接写 **DCTL(`0x1988C704`).CSFTRST(bit30)**、**GCTL(`0x1988C110`).CORESOFTRESET(bit11)+PRTCAP=DEVICE(2)**、GUSB2PHYCFG(`0xc200`)、GUSB3PIPECTL(`0xc2c0`)、reset ctrl `0x1BA00000`、USB31 glue/PHY `0x1BA6xxxx` —— 语义与 `dwc3-milbeaut.c` 的 device-mode 初始化一致。**RTOS 具备“把 USB 控制器软复位/重初始化”这一物理能力**；但调用者/是否在 storm 时被跑过 = ○（未定位直接 xref）。
- **◆ app 镜像的 USB 字符串面**：`soft_connect` / `pullup` / `dwc3` / `gadget` / `usb_gadget` / `configfs` / `USB_STATE` / `usbdev` = **0 命中**；命中的是 RTOS 侧 USB 主机/PD/供电/挂载代码（`USB_StartHost`、`USB_PD`、`USBCHARGE`、`USBMNT`、`bis_usbmnt.c`、`evm_usbif.c`、`evm_usb_msg_handler.c`、`usbd_core.c`、`USBC_MasMng_*`）。`DD_UDC_*` / `UDCR` / `RCR` 是带 ch/prescaler 的计数器类 SDK，**不是 USB UDC**，不要当证据。
- **◆ 不是全新现象**：12–18 ms 的“同 PID 快重枚举”在无 60p 补丁证据的场景也**偶发**——12-16 22:12:29（2370，12 ms）、12-17 09:26–09:42 五连散点（2380，14–18 ms）、13:24:06（2370，13 ms）。但 **“成簇 storm”（15:17:55 起共 156 次 <0.3 s 快重枚举、14 簇）只在 15:17 之后（= console 上首次 60p 补丁栈 15:17、361-only 16:40、数据栈 only 16:54、后续 17:02/17:21/17:34）出现**；stock 60p 15:09、stock 30p 15:12、30p golden 15:22 都没有。→ **快的重枚举是相机既有行为，storm 是它被高频触发；60p 补丁态是放大器/触发条件，不是新造了机制。**
- **◇ 最可能**：**RTOS/app 侧在 60p h1v3（361）补丁态 + 录制前后，重复执行了 USB 设备侧复位/重初始化**（软复位 DWC3 或 RunStop/pullup 级动作），LINUX 的 dwc3 gadget 只是被动看到 DISCONNECT/CONNECT 事件。次可能：某个被补丁态放大的固件错误/超时路径回到“重新 init USB”（与“单次快重枚举本来就有”一致）。
- **◇ 不是“补丁把 Linux USB 栈内存写坏”**：补丁全部写在 RTOS app 的 `0x4_1C..–0x4_1EA..` DRAM（PA），位于 Linux System RAM（`0x4_03700000–0x4_0D700000`，high_memory≈`0x40d700000`）之外，**直接覆盖 dwc3/udc 结构在地址上不可能**；dmesg 也没有 oops/BUG。剩下的只能是**间接**：补丁 → RTOS 异常/误动作 → 由固件去复位 USB（见 H1/H2）。
- **○ 未确定**：具体是 Linux UDC/gadget 路径（soft_connect/pullup / 新 usbd 重绑），还是 RTOS 直接 MMIO 复位，还是 nwa 重启 usbd。**一次“开 trace 后录一轮”的上机即可三选一**（§6）。**不要在未做此观测前继续改补丁/改 S99。**

---

## 1. 事实基线（今天到底看到了什么）

### 1.1 时间线（host log ↔ dmesg，◆）

| host（本地时间） | dmesg uptime（boot=16:45:05.25） | 说明 |
|---|---|---|
| 16:45:14.009 enum **2382** → 15.886 terminate → 17.162 enum **2380** | 8.759 CONNECTED / 9.432 configured / 10.543 DISCONNECTED / 11.925 CONNECTED | boot；S99 接管：2382→2380；1.25 s 级间隔 |
| 16:46:54.103–56.558 连续 5 次 terminate→enumerate（gap 0.46–0.48 s） | 108.762–111.786 | **人工 5 连发 unbind→rebind 测试**（conloop v3 验证），**不是 storm** |
| 16:48:37.070 起、16:51:05.564 起 | 211.77 起、360.26 起 | storm 簇（gap 9–70 ms 为主） |
| **16:52:30.423** 起 | 445.120 起 | dmesg 有完整对照：`[445.120497] USB_STATE=DISCONNECTED` → `[445.186785] CONNECTED` → `[445.199163] high-speed config #1: c` → `[445.200045] CONFIGURED` → `[445.509906] DISCONNECTED` → `[445.853013] CONNECTED` → `[445.862802] config #1` → `[445.863697] CONFIGURED` → … |
| 16:54:59.727–16:55:21.573 | 594.424–616.34 | storm；dmesg 文件截到 616.34（≈16:55:21.6） |
| 17:02:23.951–17:03:05.841 | （此 boot 后面，未采到 dmesg） | storm 9 次 |
| 17:21:12.344–17:23:33.523；17:34:48–17:34:53 | — | 后续两簇（obs5 附近） |

### 1.2 host log 统计（◆）

- `04da` 相关 kernel 行：14:50–16:35 = 214 行；16:30–17:10 = 149 行；17:05–18:10 = 59 行。
- 16:30–17:10 全部 74 对 terminate→enumerate：**50 对 <30 ms（median 13.5 ms，min 9 ms）**，10 对 100–300 ms，14 对 >300 ms（boot/人工/等待）。
- **15:17:55 起共 156 次 <0.30 s 的同 PID 快重枚举，粗聚类 14 簇**（相邻快枚举间隔≤120 s 归一簇）：
  - 15:17:55(2)、15:26:08–38(12)、15:30:54–31:22(5)、**15:34:08–15:36:55(32)**、15:40:35–42:47(11)、15:46:03–47:44(4)、15:51:42(1)、15:56:22(2)、16:09:51(2)、**16:40:44–16:43:37(15)**、**16:48:37–16:55:21(36)**、17:02:23–17:03:04(9)、17:21:12–17:23:33(23)、17:34:48–53(2)。
  - 里数“对”=「terminate 后紧跟的 enumerate」；人工 0.46–0.48 s 的 5 连发（16:46:54）与 boot 的 1.2 s 级都**不在**此 156 次内。
- **15:00:35–15:13:05 无任何事件**（覆盖 stock 60p 15:09、stock 30p 15:12）；**15:19–15:26 无事件**（覆盖 30p golden 15:22，当时配置=361+T0+A0）。
- 15:26:08 首次快重枚举里还出现过 1 次 `enumeration failed` / `destroying 0x0000/0000/0000 ... enumeration failure`（08.419 T → 08.426 fail → 08.713 重新 enum 2380），即**重枚举过程中被 host 判失败**；随后 15:26:15 起继续快重枚举。→ 不是“一切顺利的软重连”，更像设备是突然从总线上掉的。
- 一次异常前**有** host 端 endpoint 错误：仅 09:26–09:48 的散点前出现 `AppleUSBIORequest ... endpoint 0x01 ... 0xe00002ed (transaction error)`（09:26:15.735 比 terminate 早 266 ms；09:42:29.722 是 `0xe00002d6 timeout`）。**16:40–16:55 的 storm 首个 terminate 之前没有**任何 USB 错误行（首行就是 terminate；错误都是 terminate 之后端点被拆的完成码）。→ 下午 storm 不像“host 先出错再断”。

### 1.3 dmesg 告诉我们什么/不告诉什么（◆）

- 有：`android_work`（`drivers/usb/gadget/configfs.c:1451`，`CONFIG_USB_CONFIGFS_UEVENT=y` 的厂商 Android uevent hack）、`configfs-gadget ... config #1: c`。
  - `android_disconnect`/`android_setup` 设置 `gi->connected` 并 `schedule_work(&gi->work)`；所以 `USB_STATE=DISCONNECTED/CONNECTED/CONFIGURED` 只说明 composite gadget 收到 disconnect / setup(SET_CONFIGURATION)。
  - `did not send uevent (0 0 (null))` = android_work 被调度时 `connected==sw_connected==0` 且 `cdev->config==NULL`（无状态变化），是上述 hack 的副产物，不是错误。
- 没有：`dwc3: ...` 任何错误、`Unexpected event`、`reset`/`suspend` 信息、`PM: suspend entry (deep)`（该行只在 uptime 4.932 出现一次，位于 dwc3 probe 8.299 **之前**）、第二次 `dwc3_milbeaut_probe`（全程仅 8.299–8.359 一次，`dr_mode is Peripheral`）、`usb_gadget_*` 报错。
- 配置层：`work/unpacked/kernel/kernel.config.embedded`：`CONFIG_PM_SLEEP=y`、`# CONFIG_FUNCTION_TRACER is not set`、`CONFIG_EVENT_TRACING=y`、`CONFIG_TRACING=y`、`CONFIG_KPROBES=y`、`CONFIG_KPROBE_EVENTS=y`、`CONFIG_DEBUG_FS=y`、**`CONFIG_PM_RUNTIME` 未设**（全文件 0 命中）⇒ `dwc3_runtime_suspend/suspend_common` 的自动挂起路径本树不可达。
- 局限：`dmesg_now.txt` 只到 16:55:21，是**事后快照**；17:02/17:21/17:34 的 storm 没有 dmesg 对照（只有 host log）。dmesg 环形缓冲未见丢消息迹象（全 26 KB）。

---

## 2. 候选触发源表（含证据）

| # | 候选触发源 | 机制/位置 | 证据 | 裁定 |
|---|---|---|---|---|
| C1 | S99-dbgacm / conloop / `console.py unbind` 写 `g1/UDC` | S99 在 boot 等 configured → SIGSTOP usbd → `echo "" > $PROD/UDC` → 加 acm.DBG → `echo "$UDC" > $PROD/UDC`；conloop v3 只读 tty、`rebuild_node` 读 `/sys/class/tty/ttyGS0/dev`；`console.py` 的 unbind 只有人工调用 | S99 脚本源；rootfs 全树只有 usbd 含 `.../g1/UDC`；16:46:54 人工 5 连发 gap 0.46–0.48 s，storm 9–20 ms；S99 只有 `/tmp/.dbgacm.lock` 的 once-per-boot 门；dmesg 里 `S99-dbgacm:` 仅 boot 的 8.355/9.432/11.653/11.726 四行，storm 段 0 条 | **✖ 排除为 storm 源**（除非有人/脚本在 storm 时逐次 unbind，未发现） |
| C2 | `soft_connect` sysfs / `dwc3_gadget_pullup`（DCTL.RUN_STOP） | `udc/core.c:1474 soft_connect_store`（"connect"/"disconnect" → `usb_gadget_connect`/`disconnect`）；`gadget.c:1770 dwc3_gadget_pullup` → `dwc3_gadget_run_stop` 改 DCTL bit31 | rootfs 与 app **均无 `soft_connect` 字面量**；app 无 `pullup`；`soft_connect_store` 无调用者前无写入者。**但**若 RTOS 直接写 DCTL.RunStop，则同效（见 C7） | **◇ 没有已知写入者；stub 未证伪“某隐藏 writer / 直接寄存器改 RunStop”** |
| C3 | dwc3 runtime / system PM | `dwc3_runtime_suspend → dwc3_suspend_common → dwc3_gadget_suspend → run_stop(false)`；system suspend 同理 | `CONFIG_PM_RUNTIME` 未设；storm 时段 dmesg **0** 条 PM 行（全文件仅 boot 4.932/4.939 的 entry/exit）；无 `dwc3` 输出 | **✖ 排除**（◆ 配置 + dmesg） |
| C4 | usb role switch / OTG ID / VBUS / usbhoststart | `usbhoststart` 会 `modprobe xhci-plat-hcd; modprobe dwc3-milbeaut hostmode=1`（由 nwa event22 调）；`usbhoststop` rmmod；`usbvbus_on/off` 写 GPIO234；`cclogic.ko` 轮询 PTN5150A 发 `UDC_VBUS=CC1/CC2_PRESENT` uevent | DTS `dr_mode="peripheral"`、`hostmode=0`；dmesg 全程只有一次 `dwc3_milbeaut_probe`（dr_mode is Peripheral），此后 0 条 dwc3；host log storm 段**无 cableChangeOccurred**（只有电源周期前后的 4 次）；`cclogic` 只 uevent 不操作 UDC | **✖ 排除**（◆ dmesg + host；cclogic.ko 本人只广播） |
| C5 | S99 SIGSTOP 了 usbd/ua/ua_p2，它们背后的定时器/看门狗 | usbd 是 USB 总管（`/dev/icc2`，24 项事件表；event 4 set personality/start、event 5 stop：`echo "" > g1/UDC`+`usbgadget stop`）；`ua/ua_p2` 只在 idx==1 legacy UMS 时才运行，PTP(2382) 模式大概率根本不在；`nwa` 的 0x5004 handler **无去重门** → RTOS 重发 0x5004 会再跑 `usbdevstart` 拉出第二个 usbd | 500 §3.2/§4.5、usbd 字符串；rootfs 无针对 usbd 的 watchdog 二进制（`nws` 是网络/`pkill nwa`+`modprobe -r dhd/pvc01s...`；`psm` 是 `psmthd_net_cpu_watchdog`，不碰 USB）；未查到任何“usbd 被 stop ⇒ 定时器触发”的代码 | **○ 未排除**（次要，但是最便宜的检查：pgrep/usbd PID、`/tmp/usbgadget.conf` mtime、`nwa` 是否重跑） |
| C6 | `nwa` 重收 ICC 0x5004 → 新 usbd → `usbgadget start` 重绑 g1 | 见 500 §4.5 H5：`0x402028` 无去重门，会 `netstart→usbdevstart→usbhostinit`；新 usbd 会写 `/tmp/usbgadget.conf` 并 `usbgadget start`（可能尝试重绑） | 仅代码可能；无实证（dmesg 无第二次 dwc3 probe，但 usbgadget 若 insmod 时 dwc3 已加载会直接继续；仍会留 shell/uevent 痕迹）。若成立，dmesg 仍可能只显示我们看到的 USB_STATE 行 | **○ 未排除**；可与 C5 同一次观测判（新 usbd PID/conf mtime） |
| C7 | **RTOS app 直接复位 DWC3/USB PHY/控制器** | app file `0x1016ef0` 等：写 `0x1988C000+0xC110` GCTL(CORESOFTRESET=bit11) → 等 0x63c → 清 bit11 → `bl 0x1144`；再写 `0xc200` GUSB2PHYCFG、`0xc2c0` GUSB3PIPECTL；`bfi` PRTCAPDIR=2(device)；写 `0xc704` DCTL.CSFTRST(bit30) 并等自清；写 reset controller `0x1BA00000+0x600/0x604`、`0x1BA01028+0x5C000`=USB31 subsys 0x1BA60000 的 PHY 寄存器；还有第二套同型（0x10170b0/0x1017160/0x10172a0） | 用 capstone 解出并逐条核对 `core.h`（DWC3_GCTL 0xc110、GUSB2PHYCFG 0xc200、GUSB3PIPECTL 0xc2c0、DCTL 0xc704、CORESOFTRESET BIT(11)、DCTL_CSFTRST BIT(30)、PRTCAPDIR）；与 `dwc3-milbeaut.c` 的 `dwc31_subsys_init` + dwc3 device init 语义吻合。**没有找到 caller/xref**（直接 `bl`/adrp/指针表都没有），无法证明 storm 时执行 | **◇ 最强“机制候选”，调用时机 ○**；若成立，dmesg 无任何 Linux 侧痕迹是自洽的 |
| C8 | 我们的补丁导致内存越界/异常 → Linux 侧 USB 栈/驱动复位 | 补丁位置：361 A（`0x4_1EAF9F60` 等）、T0[46]（`0x4_1EAD48C8`）、T0（`0x4_1EAFA002…`）、A0（`0x4_1EAFA008…`）、SDM18+8E（`0x4_1EAF99EE`）、NOP-1（`0x4_1CDB3CE8`）、NOP-2（`0x4_1CDBF69C`）、g3thr（`0x4_1CDB1460/4F4`） | **直接**写坏 Linux：✖（这些 PA 在 Linux System RAM `0x4_03700000–0x4_0D700000` 之外；Linux 的 dwc3/udc 结构在 System RAM 里，无法被这些写命中）。dmesg 无 oops/BUG/WARN/panic、无重 probe、uptime 连续，也不支持“Linux 驱动异常复位”。**间接**仍可能：补丁态让 RTOS 走到 assert/错误恢复→复位 USB（=C7 的触发条件） | **✖ 直接排除；◇ 间接未排除**（见 H2） |
| C9 | host 侧（macOS / USB 栈 / Edge / 打开 tty） | 每次重枚举后都出现 `Microsoft Edge ... AppleUSBHostUserClient::openGated: failed ... already opened for exclusive access by AppleUSBCDCCompositeDevice`；AppleUSBACMControl allocateResources 等 | Edge 的 open 在**枚举完成之后**（16:52:30.434 enum → 30.441 Edge）；storm 首行永远是 terminate；之前无 host reset/timeout/error。清晨散点里出现的 0x01 endpoint error 在 **terminate 之前**（09:26:15.735），但那 5 次的 console 活跃；下午 storm 没有。host-side "instrument" 拿不到“设备为何掉”的因果 | **○ 低**；可用换 host/Usb 分析仪或断掉 Edge 复测否证 |
| C10 | 线缆/VBUS/PHY 电气/供电 | 接触不良、掉电 | storm 中 host 无 cableChangeOccurred；每次都 2380 再枚举；同时段同一线在 stock/30p/其它录制无 storm；接的机器是同一台 Mac 同一个 usb-drd1-port-hs | **○ 低**（除非 60p h1v3 功耗导致） |
| C11 | vendor `USB_STATE` uevent 被监听者反噬 / 轮询循环 | `android_work` 发 kobject uevent；rootfs 仅 `link` 含 `USB_STATE` 串（`NET_E_USB_STATE`），无 udev；可能是网络 link 管理器 | 无证据：无 udev 进程；`link` 是否听 netlink 未证；即便有反应，也从第一断之后才可能 | **○ 低** |
| C12 | `nws` / `psm` 等系统看门狗 | `nws`：`pkill nwa`、`modprobe -r dhd/pvc01s_sdio/ppckao/...`、`/dev/mem`（网络 watchdog，135 §14）；`psm`：`psmthd_net_cpu_watchdog`、`PsmThd_isDriverCriticalError` | 字符串里没有任何 usb/udc/dwc3；两者的看门狗均以网络命名；未看到它们与 storm 时间对齐的日志 | **○ 低** |

> 补充：**S99 的 SIGSTOP 不是“停掉 usbd 的定时器/看门狗”**——usbd 没有可被 SIGSTOP 影响的用户态 watchdog；它只是个阻塞在 `/dev/icc2` 的服务器。若 RTOS 发事件等它回复，它无法回（C5）；这属于“把总管冻住”的**次生**风险，不是“看门狗超时”。
> 真正的看门狗若存在，只可能在 RTOS/硬件里；目前**没有任何 RTOS 看门狗日志**（也拿不到）。

---

## 3. app 镜像 / RTOS 侧 USB 证据（这次新查的）

### 3.1 字符串扫描（`work/compress_pr_app.bin`，36,160,000 B，ASCII，◆）

| 模式 | 命中 |
|---|---:|
| `soft_connect` / `pullup` / `pull-up` / `dwc3` / `gadget` / `usb_gadget` / `configfs` / `USB_STATE` / `usb_state` / `usbdev` | **0** |
| `udc` | 1 次，仅是源文件名 `usbd_core.c`（file `0x20C7138`，和 `us_timer.c`/`util_mpl.c` 同一张源文件名表） |
| `UDC` | 30 次：全是 `sdk:DD_UDC_*`（`Open/Close/Start/Stop/Ctrl_Common/Ctrl_Timer/Int_Handler/Set_UDCR_Counter/Get_UDCR_Counter/Set_RCR_Counter`，带 ch、prescaler、UDCR/RCR 计数）与 `IPUDCE01CLK/IPUDCE2CLK` 脉宽/时钟名 ⇒ **计数器类 SDK，不是 USB UDC** |
| USB 相关实际命中 | `USB_StartHost(Missing Param)`（`0x1D432C0`，字符串指针在 `0x661148`）、`USBCHARGE`、`USBMNT`、`bis_usbmnt.c`、`evm_usbif.c`、`evm_usb_msg_handler.c`、`evm_UsbHost_ctrl.c`、`usbd_core.c`、`USBC_MasMng_StrmReadEnable/WriteEnable/STC_SetCallback`（导入 thunk，`0x1D2DA00` 一带）、`USB_PD`/`USB_PS`（与 HDMI `hdmi_tc.c` 相邻的字符串）、`UIEventUSB.c`、`USB micon firm addr mismatch.`、`REC_SEQLOG_ID_SFW_THREADING_USB_FILE_WRITE` |

**结论**：app 里没有 Linux gadget/configfs/sysfs 那套控制（没有 `soft_connect` 也没有 `g1/UDC` 路径），其 USB 面是 **RTOS 自己的 USB 主机/PD/供电/挂载 + 设备侧 PHY/控制器初始化**。这与既有报告一致（`analysis/250-去Linux化与重构路线.md:168`：「RTOS 只有 USB 供电/PD 字符串，没有 USB 协议栈，只有 PHY/电源管理」；`analysis/140…:430`：「主程序只有 USB 主机/PD/供电管理…USB 设备侧由 Linux gadget 负责」——**后半句需按下面的发现修正：RTOS 对控制器也有直接寄存器操作**）。

### 3.2 直接写 DWC3 的代码（新，◆ 静态）

`file 0x1016ef0–0x101708c`（第一个函数；第二套 `0x10170b0–0x1017278`，helper `0x1016e00`/`0x10172a0`）读 `0x1017090` 表：

```
[0x1017090]=0x0D150000 (misc_top)  [0x1017098]=0x1BA00000 (reset ctrl)
[0x10170a0]=0x1BA01028             [0x10170a8]=0x19880000 (DWC3)
```

实际写（节选，file/VA）：
- `ldr x19,[x0,#0xa8]; add x19,x19,#0xc,lsl #12` ⇒ **0x1988C000**（DWC3 globals）
  - `+0x110` = **GCTL**：`orr #0x800`(CORESOFTRESET) → `bl 0x63c`（延时）→ 清 `#0x800` → `bfi w20=2, #0xc,#2`（**PRTCAPDIR=DEVICE**）
  - `+0x200` = **GUSB2PHYCFG**：清 bit6 (`#0x40`)
  - `+0x2c0` = **GUSB3PIPECTL**：清 bit17 (`#0x20000`)
  - `+0x704` = **DCTL**：`orr #0x40000000`（**CSFTRST bit30**）→ `tbnz bit30` 轮询自清
- `0x1BA00000+0x600/0x604`（reset ctrl 相应位）、`0x1BA01028+0x5C000+0x2FE8..0x3010`（= USB31 subsys `0x1BA60000` 的 PHY/MPLLA 寄存器）、`0x0D150000+0x20CC/0x20AC`（misc_top）

这套顺序与 `dwc3-milbeaut.c` 的 `dwc31_subsys_init()`（MPLLA/BANDWIDTH、PHY_CFG、USB_CTRL_CFG）+ core `dwc3_core_soft_reset`/`dwc3_gadget_run_stop` 的 device 初始化高度同构。

**能证明什么**：RTOS **有**“把 USB 控制器复位/重 init”的代码，且会让 Linux 侧只看到 disconnect→枚举（没有 Linux 日志）。
**不能证明什么**：这段代码何时被调、是否在 storm 时被调用。**直接 `bl`/`adrp`/指针表 xref 都未找到**（可能经函数指针/表调用，或只在 boot/host-role 时用）。→ **◇ 机制存在，○ 触发未证**。

### 3.3 RTOS 侧对 USB 的已知行为

- RTOS 发 ICC 事件：event 2（VID/PID/字符串）、event 4（USB 个性 index）、event 5（stop）、event 22/23（切 host）；开机发 `0x5004` → nwa → `netstart → usbdevstart → usbhostinit`。这些是 500/443 的既有结论（◆）。
- RTOS 负责 USB31 的时钟/复位/PHY 初始（本次 app 代码直证）；Linux 的 `dwc3-milbeaut` 只做 driver 层（hostmode=0/peripheral）。
- **没找到**：RTOS 发“USB reset”事件给 usbd/Linux 的 ICC 事件；usbd 事件表 24 项里没有“reset 控制器”语义（event 4 只是重配/重绑，且 usbd 已被 STOP）。
- **未找到**任何 RTOS log 面（seqlog/ims）与 storm 对齐的记录；dmesg 只有 Linux 侧。

---

## 4. 历史先例

### 4.1 旧轮 60p 有没有这种 storm？——**没有文献先例，但“没有”不可当反证**

- 全部 `work/round11/*.md` 与 `analysis/*.md` 搜 `re-enum/重枚举/storm/terminateDevice/USB_STATE`：除了今天的 `daily_20261217_console_noprobe.md` 之外，**没有任何“录制中反复重枚举”的记载**（其余命中都是安全红线里的“掉线→拔电池”）。
- 旧轮 60p 录制全部在**服务模式 04DA:2370** 下做；按快门进入/退出服务模式时 USB 本来就掉：
  - `analysis/361…:302`：「约 30 秒后 `04DA:2370` 消失（预期“快门后 USB 掉”）」；
  - `analysis/345…:122` / `604` / `728d` / `810`：clone18 等 fatal 后「USB 掉线」（服务模式退出/硬挂的后果），是**单次掉线后读不回**，不是 10 ms 级往返；
  - 服务模式触发/读出本来就要分两阶段（`129` 外部研究：“录制/拍照/回放时 USB 会掉”）。
- **旧轮没有 console（04da:2380）上的“正常模式 60p 录制”这件事**：console 路线 12-09 才有，12-17 才拿来边录边看。因此“旧轮没看到 storm”是**没有可比观测面**，不是反证。
- 外部同族（S5IIX，非本机）：`analysis/129-S5IIX研究仓库导读.md:471` 有「录制/拍照/回放/live view 期间 USB 会掉：**录制时相机枚举成 `04da:2381` 然后消失，停止录制才回来**；拍照时读会 stall」——说明「录制会影响 USB 行为」在该家族有先例，但那是另一机型、整段消失/2381 变体，**不等于**本机的 2380 同 PID 快重枚举。
- **host log 历史**（本机能查到的部分）：
  - 12-14 00:00–12-17 00:00：只有 12-16 07:28 之后的 90 行（全 `04da/2370`），**没有 2380、没有 storm**；12-16 22:12:29.656→.668 有一次 **12 ms** 的 2370→2370 快重枚举（详见下）。
  - 12-17 08:00–14:50（下午 60p 之前）：09:12:35 boot 2382→2380；**09:26:16.001→.019（18 ms）、09:27:06.118→.135（17 ms）、09:30:10.306→.321（15 ms）、09:39:28.266→.280（14 ms）、09:42:30.709→.723（14 ms）** 五次 2380→2380 快重枚举；13:24:06.814→.827（13 ms）一次 2370→2370。**这 6 次都没有 storm 簇，早上也没有 60p 补丁录制的记录。**
- **对“快重枚举”的结论**：12–18 ms 同 PID 快重枚举在**无 60p 补丁证据**的 2370/2380 会话中也偶发（12-16 22:12、12-17 09:26–09:42、13:24）⇒ 机制是相机本来就有的；**成簇（storm）才是新现象**，且只在 15:17 后。早上 09:12–09:48 相机上到底做了什么（有没有手动操作/录制）**无操作日志可查**，不能断言“当时无补丁”。

---

## 5. 可证伪假设排序

> 排序 = 证据支持度 × 解释力；每条都给“若对则见 / 若错则见”。

### H1（首选机制）· ◇：**相机侧（RTOS/固件）自己做了 USB 设备侧重初始化/软复位**
- 内容：60p h1v3+361 补丁态的某条路径（或固件的常规定时/状态机）反复执行类似 app `0x1016ef0` 的 DWC3 device init（GCTL.CORESOFTRESET / DCTL.CSFTRST / PHY / RunStop 级），使 Linux 侧只是收到 disconnect→枚举。
- 支持：app 里确有这套代码（§3.2）；dmesg 无任何 Linux 错误/PM/重 probe；与“同 PID、~13 ms、无 cableChange”一致；同现象在非补丁场景偶发（§4）。
- 若对：**kprobe `dwc3_gadget_pullup`/`dwc3_gadget_run_stop`/`usb_gadget_*` 不命中**；`events/dwc3/dwc3_writel` 只有正常非 storm 写（或根本没有 DCTL runstop 写）；storm 仍出现。
- 若错：看到 Linux 侧 pullup/unbind 调用或 DCTL 写入来自 Linux 驱动（则转 H3）。

### H2（次选）· ◇：**补丁态触发 RTOS 的异常/错误恢复 → 重 init USB**
- 内容：不是“任意内存越界写坏 Linux”（那已被 C8 直接排除），而是 361 的 SDM10/h1v3 配置让 60p 某模块越界/asserts/超时，固件走到恢复路径，其中一步是 USB re-init。
- 支持：storm 只在 361 参与的 60p 轮出现；30p golden（同样的 361+T0+A0 但 30p 不走 h1v3 行）无 storm；stock 60p/30p 无 storm。这正好说明**“被改的 60p 路径”**才是钥匙。
- 判据：**最小 A/B** —— 60p 下 `361 A only`（只装 A 批，T0[46] 仍 7 ⇒ eSM46 走 SDM7、不消费 SDM10）vs `361 A+B`；若前者不 storm、后者 storm，则支持“h1v3 被消费”这条；若 A-only 也 storm，则 h1v3 具体路径无关、只是“任意 60p 补丁态”。再看是否有 RTOS seqlog/断言计数变化（目前读不到）。

### H3 · ◇：**Linux UDC/gadget 路径被某个 writer 重绑（含 nwa 拉新 usbd）**
- 内容：某进程写 `g1/UDC` / `soft_connect` / `usbgadget start`（如 nwa 的 0x5004 重放拉新 usbd；或隐藏的监控脚本）；或 usbd 被 SIGCONT/新 PID。
- 支持：路径在 Linux 侧确实存在（`soft_connect_store`；usbd event4/5 的 `g1/UDC`）；`nwa` 0x5004 无去重门。
- 若对：kprobe/堆栈命中 `soft_connect_store`/`usb_gadget_remove_driver`/`dwc3_gadget_pullup`；`pgrep -x usbd` 出现新 PID、`/tmp/usbgadget.conf` mtime 变；`g1/UDC` 期间有变化。
- 若错：这些都无变化 → 转 H1/H2。

### H4 · ○：**把 usbd/ua/ua_p2 冻住（S99）使 RTOS 期待的 USB 事件无人应答 → 重试/复位**
- 内容：usbd 被 SIGSTOP 后不能回 ICC 事件（event 4/5 等），RTOS 超时后重发或复位 USB。
- 支持：console 态一直是 usbd 被冻；“reset” 事件链可解释。
- 判据：storm 时 usbd 仍 `T` 且 PID 不变；抓 RTOS ICC 侧无从做起（需 RTOS 日志）；可做单变量：让 S99 不 SIGSTOP？那会冲突；或 **只冻 nwa 不冻 usbd** 的变体？代价高。
- 若错：storm 时 usbd/nwa 状态无异常且无新增 usbd。

### H5 · ○：**host / macOS 侧把设备复位（以“hardware connection lost”形式呈现）**
- 支持：host log 只能看到 terminate 后枚举；`AppleUSBCDCCompositeDevice` 是独占设备；Edge 在枚举后一直试图打开它；清晨单次快重枚举前有 0x01 endpoint 错误。
- 反对：下午 storm 首个 terminate 之前无 host 错误、无 reset 记录；同样的 host 在 stock/30p 下无 storm。
- 判据：换 host（Linux host + `dmesg -w`+usbmon）或 USB 协议分析仪；或先禁用 Edge/防休眠；若 storm 只在 Mac 出现、Linux host 不出现 → H5。

### H6 · ○（最低）：线缆/供电/PHY 电气
- 反对：无 cableChange；同线同口 stock/30p 正常；每次同 PID 同速度立即回来。除非 60p h1v3 功耗/发热特定影响 PHY。
- 判据：换线/换口/Usb 分析仪；看 storm 是否跟温度/供电有关。

### 已基本排除
- **H0「补丁直接把 Linux USB 栈/驱动内存写坏」**：✖ 直接不可能（地址在 Linux System RAM 外）+ 无 oops/BUG/重 probe/uptime 连续。只保留间接版本 H2。
- **H7「dwc3 runtime/system PM」**：✖（CONFIG_PM_RUNTIME 未设；dmesg 无 PM 行）。
- **H8「usbhoststart/OTG/role switch/VBUS」**：✖（仅一次 probe、dr_mode Peripheral、无 cableChange、cclogic 只 uevent）。
- **H9「S99/conloop/console.py unbind 本身」**：✖（时序与人工 0.46–0.48 s 不符；S99 只 boot 执行；conloop 不动 UDC）。

---

## 6. 最省的上机观测设计

**原则**：先用**只读**观测二选一（Linux 驱没驱动 / 谁在动 UDC），不要再加补丁、不要改 NAND。最省的是 **一次“开 trace 后录一轮已知会 storm 的配置（361-only 或完整栈）”。** 总成本：1 次上电/录音、~20 分钟、无写入持久状态。

### O0（零成本，拿到任何下一次 storm 时先做）
在 console 中（storm 后 conloop v3 会自动重开 tty；先别电源周期）：
```
cat /proc/uptime
dmesg | tail -60                 # 只应多出 android_work 行；记下有没有 dwc3/PM/oops
cat /sys/class/udc/19880000.dwc3/state
cat /sys/kernel/config/usb_gadget/g1/UDC
pgrep -x usbd ; pgrep -x nwa ; pgrep -x ua ; pgrep -x ua_p2
ls -l /tmp/usbgadget.conf /tmp/dbgacm.log /tmp/conloop_v3.out 2>/dev/null
cat /proc/modules | grep -E 'dwc3|libcomposite|usb_f'
```
判读：有新 `usbd` PID / `usbgadget.conf` mtime 变 → H3；`dmesg` 出现 dwc3/PM/oops → 直接改走对应分支；全部不变 → 继续 O1。

### O1（**首选，一次即可三选一**）：打开 Linux 侧 dwc3 trace + kprobe，然后录一轮 60p
console 里（busybox 合成命令；先 `mount -t debugfs none /sys/kernel/debug` 或 `tracefs` 到 `/sys/kernel/tracing`，看哪个有 `events`）：
```
T=/sys/kernel/debug/tracing            # 或 /sys/kernel/tracing
# 1) kprobes（名字若不存在会报错，逐条看 /sys/kernel/debug/kprobes/list）
echo 'p:usb_pullup dwc3_gadget_pullup'        >> $T/kprobe_events
echo 'p:usb_runstop dwc3_gadget_run_stop'     >> $T/kprobe_events
echo 'p:usb_connect usb_gadget_connect'       >> $T/kprobe_events
echo 'p:usb_disconnect usb_gadget_disconnect' >> $T/kprobe_events
echo 'p:usb_udc_start usb_gadget_udc_start'   >> $T/kprobe_events
echo 'p:usb_udc_stop usb_gadget_udc_stop'     >> $T/kprobe_events
echo 'p:usb_rmdrv usb_gadget_remove_driver'   >> $T/kprobe_events
echo 'p:usb_softconn soft_connect_store'      >> $T/kprobe_events
# 2) dwc3 寄存器写（只留 DCTL/GCTL/PHY 关键寄存器，避免爆 ring）
echo 1 > $T/events/dwc3/dwc3_writel/enable
echo 'offset == 0xc704 || offset == 0xc110 || offset == 0xc200 || offset == 0xc2c0' > $T/events/dwc3/dwc3_writel/filter
echo 1 > $T/events/dwc3/dwc3_event/enable    # 可选：看 device event（DISCONNECT/RESET/CONNECT_DONE）
# 3) 开 trace；顺手把 trace 位置先清空
: > $T/trace ; echo 1 > $T/tracing_on
# 4) 正常做一轮已知会 storm 的 60p 录制（建议 361-only，最省；或完整栈）
# 5) 录完、storm 过去后：
cat $T/trace > /tmp/trace_storm.txt ; echo 0 > $T/tracing_on
cat /tmp/trace_storm.txt | tail -200
dmesg | tail -30
```
判读表（**这是核心**）：

| 观测 | 指向 | 下一步 |
|---|---|---|
| kprobe `usb_pullup`/`usb_runstop`/`usb_udc_stop` 在 storm 时间点命中，`stacktrace` 显示 `soft_connect_store`/`usb_gadget_remove_driver`/`dwc3_gadget_suspend` 等 | **Linux 路径 = H3**（谁调的看栈） | 看栈上游是哪个进程/sysfs；查对应脚本 |
| kprobe 全不命中；`dwc3_writel` 在 storm 时刻**没有** `0xc704/0xc110` 写；`dwc3_event` 出现 DISCONNECT | **Linux 没动手 → RTOS/MMIO 或 host** = H1/H2 | 转 O2 + 读 DCTL 状态 + 查 rootfs/RTOS 日志；把 app 0x1016ef0 的 caller 做运行期追踪（需 RTOS 侧手段，不是本次） |
| `dwc3_writel` 看到 DCTL 写（bit30/bit31）但 kprobe 未命中 | 可能是 Linux driver 的 init/reset 路径（dwc3_core_soft_reset/gadget_start）；看栈/时间 | 继续抓 `dwc3_gadget_*` 符号/`usb_gadget_udc_start` |
| `dwc3_event` 出现 RESET（而不是 DISCONNECT） | host 侧复位（Host 发 bus reset） | 转 H5 |

> 说明：事件名/字段以真实 tracefs 为准（`cat $T/events/dwc3/dwc3_writel/format` 看 filter 字段名；若 `events/dwc3` 不存在，则用 kprobe 即可）。kprobe 支持是 `CONFIG_KPROBES=y + KPROBE_EVENTS=y`；trace 支持是 `CONFIG_TRACING=y/EVENT_TRACING=y`，都在 `kernel.config.embedded` 里。**这一步不需要新的 DRAM 补丁，也不改 NAND。**
> 如 trace 量大：可只开 kprobe + 只留 `dwc3:dwc3_event`；或用 `trace_pipe` 落 `/tmp`。

### O2（可选，10 分钟，给“快重枚举”做签名对照）
在 storm 不在时做两组合法控制，量 host `terminate→enumerate` gap：
1. **纯 gadget/pullup 级**：`echo disconnect > /sys/class/udc/19880000.dwc3/soft_connect`，等 100 ms，`echo connect > ...`（会走 `soft_connect_store`→`usb_gadget_udc_stop/start`，可能把 console tty 打断；conloop v3 或电源周期可恢复）。
2. **UDC 重绑级**：`echo "" > .../g1/UDC` → `echo 19880000.dwc3 > .../g1/UDC`（已知 0.46–1.25 s）。
- 若 (1) 的 host 签名（同 PID、gap ~10–20 ms、无 cableChange）≈ storm ⇒ 快重枚举**像** pullup/soft reset 级；若 (1) 也 0.4 s+ ⇒ storm 不是这种路径。
- 风险：会短暂断 console；建议最后做、准备好电源周期（且按既有工作法：电源周期前先 `console.py unbind`）。**不是首选，只作为 O1 的补证。**

### O3（若 O1 显示 Linux 无涉，再做的“补丁依赖”最小 A/B）
两次冷启动、两次 60p 录制（都用 O1 的 trace 开着），只改一个变量：
- 臂 A：`361 A`（4 desc：SDM10 body+map10+TG+VdOut10）**不装** `361 B`（T0[46] 仍 7）。
- 臂 B：`361 A+B`（= 今天有 storm 的最小配置）。
读：A 有没有 storm / trace 有没有同一签名；B 是否复现。
- 若 A 无 storm、B 有 → 支持 h1v3 被消费是触发条件（H2）。
- 若 A 也有 → 与 T0[46]/h1v3 路径无关，可能是“任意 60p 补丁态/时序/负载”（H1 更纯）。
- 若 B 这次也没有（storm 是间歇的，今天 sfields3 16:56 那轮就没有）→ 需重复 N=3 或改回最大 storm 轮（完整栈）再判，别把一次阴性当否证。

### O4（只在你已经看到新 usbd/conf 变化时才做）
若 O0/O1 指向 H3/`nwa`：检查 `nwa` 的 ICC 0x5004 是否重发；试在 S99 里也 `SIGSTOP nwa`（`kill -STOP $(pgrep -x nwa)`，先于 unbind）**单变量**：若 storm 消失 → 指向 nwa 重拉 usbd；若不变 → nwa 无关。改 S99 是脚本改动、有成本，不作为第一轮。

### O5（**只做一件事时的建议**）
**只做 O1**（打开 dwc3 trace+kprobe，跑一轮 361-only 或完整栈 60p，录后 dump trace）。它能直接回答“Linux 有没有写 DCTL/调 pullup”这个分水岭：
- Linux 有 → 去查那个 writer（脚本/新 usbd/soft_connect）；
- Linux 全无 → 就是 RTOS/固件侧复位（H1/H2），补丁本身只是“把 60p 开到了会让固件常做 USB 重 init 的状态”，不用再怀疑 Linux 栈被写坏。

---

## 7. 附：证据与边界

- **数据文件**：`work/round11/dmesg_now.txt`（16:45:05 boot，uptime 0–616.34）；`work/round11/daily_20261217_console_noprobe.md`（今天读数、15:xx/16:xx 配置）；`work/dbgacm/console/{console稳定化说明-20261217.md,电源周期问题与修法-20261217.md}`；`work/round11/console_handoff_20261217.md`；`work/dbgacm/v9.3b/etc/init.d/S99-dbgacm`、`work/dbgacm/console/dbgacm_conloop_v3.sh`、`work/dbgacm/console/console.py`。
- **host log 取数（只读）**：
  - `log show --start '2026-12-17 14:50:00' --end '2026-12-17 18:10:00' --predicate '(eventMessage CONTAINS[c] "04da" OR eventMessage CONTAINS[c] "usb-drd1-port-hs")' --style compact`
  - 同类查询 12-17 08:00–14:50、12-16 18:30–21:00；12-14 00:00–12-17 00:00 只有 12-16 07:28 起的 log。
  - host 时间＝本地（CST）；是 `kernel[..] (IOUSBHostFamily)` 行。
- **kernel 源码**：`research/oss/S5M2X/linux/linux-4.19.124/drivers/usb/dwc3/{core.c,gadget.c,core.h,dwc3-milbeaut.c}`；`drivers/usb/gadget/udc/core.c`（`soft_connect_store` 1474 行）；`drivers/usb/gadget/configfs.c`（`android_work` 1451 行）；`drivers/platform/milbeaut/cclogic.c`。
- **app 镜像**：`work/compress_pr_app.bin`；用 Python `bytes.find` 做精确子串、`capstone 5.0.7` 做 AArch64 线性反汇编（skipdata）；file→VA = `+0x1_1CA36000`，PA = `+0x3_00000000`（即 `file 0x1016ef0` → VA `0x1_1DA4CEF0`；`0x4_1EAD48C8`↔file `0x209E8C8` 一带）。
- **没有做的/拿不到的**：storm 时段没有 `dmesg` 实时流（只有 16:45 boot 的快照到 16:55:21）；没有 `trace`、`kprobe`、`/tmp/dbgacm.log`、`/proc` 进程快照、服务模式/RTOS 日志；没有 USB 分析仪、没有换 host；`CONFIG_FUNCTION_TRACER` 未设（所以不能 ftrace 函数调用图，但 kprobe/事件可用）。
- **要注意的坑**：`did not send uevent (0 0 (null))` 不是错误；`configfs-gadget gadget: ... config #1: c` 只在 host `SET_CONFIGURATION` 时打；`android_work` 的 `USB_STATE=DISCONNECTED` 是 composite 的 disconnect 回调（`android_disconnect`），**不是** Linux 判断“设备自己要断”的证据——它两边都成立；别把 `DD_UDC_*` 当 USB UDC；别把“0.46 s 人工 unbind”混进 storm 计数。
- 本文件只读离线写成，未改其它文件；**没有**建议任何真机写入/补丁变更，§6 的 O1 只动 `debugfs` 运行时开关（重启即失），不写 NAND、不写 DRAM 数据。
