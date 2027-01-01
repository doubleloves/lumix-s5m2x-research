# 250 — S5M2X「去 Linux 化」与整体重构路线

> **对象**：Panasonic DC-S5M2X（机型码 MC8223X），固件 V2.7（内部 BCD `0x0274`）
> **日期**：2026-12-03
> **性质**：纯离线静态分析 + 既有模拟器实测数据复核 + 本轮新增的 ELF/字符串/交叉引用统计。
> **没有连接相机、没有写 flash、没有改任何设备状态、没有联网。**
> **合规**：本文不含任何密钥、序列号、公网地址、账号密码；不含任务范围外的机型内容。
>
> **证据分级**（沿用项目口径）：
> `◆` = 本机二进制/模拟器数据可直接复核；`◇` = 由多项事实拼出的强推断；`○` = 离线无法闭环、需要真机或运行期数据。
>
> **关系**：本文回答「能不能干掉 Linux / 能不能统一 / 能不能删 / 怎么优化交互 / 怎么重构」。
> 分层工期与二进制手术边界沿用 [204](204-S5M2X固件重构方案.md)；减负与内存窗口沿用 [205](205-系统减负与功能扩展方案.md)；
> HJ Shell 的入口追踪沿用 [140](140-HJShell与rec_test输入通道.md)；ICC 驱动细节沿用 [145](145-icc与usb_mem设备审计.md)；
> 进程/任务/内存全景沿用 [236-c](236-c-Linux进程全景.md) / [236-b](236-b-RTOS任务全景.md) / [236-d](236-d-CPU与内存分配.md)。
> **本轮新增的产物在** `work\refactor2\`（见附录 A）。

---

## 目录

- [① 一句话结论](#-一句话结论)
- [② Linux 到底在干什么（逐进程）](#-linux-到底在干什么逐进程)
- [③ 「干掉 Linux」的三种方案评估](#-干掉-linux-的三种方案评估)
- [④ 可以统一/合并的功能](#-可以统一合并的功能)
- [⑤ HJ Shell 是什么](#-hj-shell-是什么)
- [⑥ RTOS 与 Linux 交互的优化空间](#-rtos-与-linux-交互的优化空间)
- [⑦ 删无用能省多少](#-删无用能省多少)
- [⑧ 重构路线图（分阶段）](#-重构路线图分阶段)
- [⑨ 诚实评估（哪些不现实）](#-诚实评估哪些不现实)
- [附录 A · 本轮产物](#附录-a--本轮产物)
- [附录 B · 地址/数字速查](#附录-b--地址数字速查)
- [附录 C · 复现命令](#附录-c--复现命令)
- [附录 D · 未决清单](#附录-d--未决清单)

---

## ① 一句话结论

**「干掉 Linux」不现实；「最小化 Linux」不划算；真正该做的是「让 Linux 只干它必须干的」+「把 Linux 侧的死重删掉、把重复的栈统一、把 IPC 变成可观测的」。**

三句话展开：

1. **Linux 不是「相机主控」，是「网络/存储/USB 协处理器」**。它只拿 1 个 A53 核 + 160 MiB 窗口，空闲 CPU **0.48%**、常驻内存 **66 / 131.5 MiB**、用户态 RSS **18.0 MiB**（◆ 209）。
   相机的时间关键路径（传感器、ISP、编码、显示、音频、电源）**一点都不在 Linux 上**。
2. **它独占三样 RTOS 没有的东西**：QCA9377 Wi-Fi 驱动（`wlan.ko` 7,208,064 B，闭源，5,350 个函数，依赖 Linux `cfg80211`）、USB device/host 协议栈（`dwc3` + `libcomposite` + `functionfs` + `ua`/`uha`）、以及 **TCP/IP + PTP/HTTP/RTSP** 整套服务。
   在已解包的 `rtos.bin`（1,726,976 B）与 `compress_pr`（36,160,000 B）里 **`socket`/`TCP`/`UDP` 字符串 0 命中**；RTOS 侧没有一个可用的网络栈。⇒ 方案 A（完全去 Linux）**不成立**。
3. **删无用能省的是「安全 + 可维护性 + 启动时间」，不是「性能」**。这台机器 8 GiB 物理内存只用了 6%、Linux CPU 空闲 99.5%；
   删内容**不回收 flash**（`program` 是一整块 46,923,776 B 的组件）；真正实的账只有：`mac80211` 958 KB + `frameio` 0–6.65 MB + `slram1` 窗口 13.4 MiB，且**这些 DRAM 目前没人缺**。
   而 rootfs 里躺着 **≈11.6 MB 静态死重**（无人使用的库 ≈4.9 MiB、无人加载的 `.ko` 2.4 MiB、死掉的 DHCP/BIND 3.3 MB、`image7` 0.29 MiB）——删它是为了**少一个攻击面、少一层维护负担**，不是为了跑得更快。

### 1.1 决策表

| 问题 | 答案 | 一句话理由 |
|---|---|---|
| 能不能**完全去掉 Linux**？ | **不能（对 S5M2X 这个产品）** | Wi-Fi 驱动无源码、USB 栈不存在、TCP/IP 不存在；重写 30–60 人月，且换不来任何性能 |
| 能不能**最小化 Linux**？ | **技术上能，经济上不值** | 能搬的只有 `nws`/`linuxutil` 这类 10–15 KB 的小进程；`psm`/`dfs`/Wi-Fi/USB 全搬不动 |
| 能不能**统一功能/协议栈**？ | **能，但只能「一个功能一个 owner」+ 删重复库** | 现存 6 种 IPC、2–3 套 FAT、2 个 XML 解析器、3 代 Wi-Fi 脚本；已编译的二进制不能重构，只能替换 |
| 能不能**删掉 HJ Shell 这类**？ | **能删，但不值得** | HJ Shell 只有 8,896 B 代码 + 16 KB 栈，CPU 0，且无入口；删它要动 `compress_pr`（砖级风险），收益 <30 KB |
| 不能去 Linux 的话，**怎么优化交互**？ | **先测量，再批处理/改轮询/减通道** | 现在连「每秒多少条消息、延迟多少」都没有数据；ICC 每条消息 ≈4 次系统调用 + 1 次 SGI + 1 次中断 |
| **整体重构**怎么做？ | **只做「Linux 侧可复现构建 + RTOS 侧二进制手术 + 参数化」，不做全量重写** | `compress_pr` 55,000–63,000 个函数、位置相关、无源码、无恢复通道；全量重写 125–500 人年 |

### 1.2 最值钱的动作顺序（不能换）

```
① 造恢复通道（U-Boot / SD 救援）           ← 没有它，后面每一次写入都是单程票
② 删死重 + 缩 slram1 窗口（写 program）      ← 收益确定：安全 + 13.4 MiB + 少 10 个进程
③ 统一 Linux 用户态（rootfs 重建）           ← 收益：少 5 MB 库、少 3 代脚本、启动快 ~1 s
④ IPC 观测 + 批处理（内核模块/用户态）        ← 收益：可维护性；性能收益未证实
⑤ 去 Linux                                ← 只在「产品砍掉 Wi-Fi/USB/推流」时才谈
```

> **一句话给决策者**：这台相机的双 OS 分工本身是对的；「屎山」不在「Linux 存在」，而在**胶水层**（6 种 IPC、几十种 ad-hoc 消息、两套文件系统、三代 Wi-Fi 脚本、一个二进制里 20 个机型的代码）和**没人清理的死重**。

---

## ② Linux 到底在干什么（逐进程）

> 方法：对 rootfs0/rootfs1 里 18 个 ELF 做「节大小 + DT_NEEDED + 未定义符号 + 字符串设备节点」扫描（◆ 本轮，脚本 `scan_linux_procs.py`）。
> 236-c 的 16 个常驻进程 + `ua`/`ua_p2`/`ptpip` 三个按需进程 = 19 个二进制；`bt` 未纳入本轮 ELF 扫描（它在 rootfs1，进程存在但二进制未单独分析）。

### 2.1 它到底管什么（硬件视角）

| 项 | 值 | 证据 |
|---|---|---|
| CPU | 1× Cortex-A53（CPU3），`nr_cpu=1` | ◆ DTB / 236-c |
| 内存 | 160 MiB 窗口，`MemTotal` 131.5 MiB | ◆ DTB `/memory`、`/proc/meminfo` |
| 内核 | Linux 4.19.124，`PREEMPT_NONE`，4 KiB 页 | ◆ 内核 config |
| 中断 | 只有 5 个源：`iccdrv`、`arch_timer`、`ttyUSI0/1` | ◆ `/proc/interrupts` |
| 显示 | 无 DRM/KMS、无 `/dev/fb0`、无 `/dev/dri` | ◆ 配置 + 实测 |
| ISP/传感器 | 无 DTB 节点、无 V4L2 真实驱动 | ◆ DTB |
| 音频 Codec | 无 ASoC；音频在 RTOS 的 `AUIN/AUOUT` | ◆ 配置 |
| NPU/GPU | DTB disabled、无驱动/库 | ◆ DTB + rootfs |
| 空闲负载 | CPU 0.48%、loadavg 0.00–0.07、上下文切换 59/s | ◆ 模拟器 `/proc/stat` |

### 2.2 Linux 侧进程全表（16 常驻 + 3 按需）

> `大小` = ELF 文件字节；`RSS` = 209 模拟器实测；`关键依赖` = 本轮 ELF 扫描的 DT_NEEDED/未定义符号/字符串设备节点。
> `ua`/`ua_p2`/`ptpip` 是 USB/PTP 事件才拉起的**按需进程**，单列在 2.2.1；本表是 236-c 口径的 16 个常驻进程。

| # | 进程 | 大小(B) | RSS(kB) | 关键依赖/系统调用（◆ 本轮 ELF 扫描） | 职责 | 功能性质 | 能否搬 RTOS？ |
|---:|---|---:|---:|---|---|---|---|
| 1 | `psm` | 692,328 | 1,796 | `libexpat` + `libparson` + `libcurl` + `libcrypto` + `libnfs`；socket/unix socket/POSIX mq/SysV shm/ioctl/`fork`+`execl`+`popen` | 相机控制后端、服务编排、菜单 XML、PTP/HTTP/CGI/RTSP 的公共后端、固件升级状态机 | **控制 + 网络 + 文件 + 进程管理** | ❌ 不能：692 KB 闭源 C，依赖 expat/curl/TLS/文件系统/多进程 |
| 2 | `dfs` | 481,832 | ~250 | `/dev/sdd0`、`/dev/sdd1`、`/dev/sda`、`/dev/sdb`、`/dev/exmem`；unix socket、ioctl、mmap | SD 卡挂载（exFAT）、裸扇区读写、给 `ua` 提供扇区服务、`modprobe sdd` | **存储/文件系统** | ❌ 不能：SD 块设备在 Linux；搬它=重写块驱动+FS |
| 3 | `link` | 220,976 | 688 | socket/netlink/ioctl/mmap/`fork`+`execl`；`wpa_supplicant`、`hostapd`、`/etc/init.d/*` | Wi-Fi STA/AP、USB 网卡、手机共享（RNDIS/IPHETH）的链路状态机 | **网络链路管理** | ❌ 不能：Wi-Fi 驱动在 Linux |
| 4 | `lvdp` | 72,576 | 1,416 | `libssl`/`libcrypto`、`/dev/exmem` mmap、POSIX mq、SysV shm、socket | liveview 分发：共享内存 → HDMI/网络（MJPEG/HTTPS） | **显示/网络搬运** | ❌ 不能：目标端是网络 |
| 5 | `picm` | 64,496 | 1,572 | `libexpat`、`libcurl`、`libcrypto`、socket/unix socket | 图片管理/缩略图/回放索引/图片数据库 | **文件 + 图像 + 网络** | ❌ 不能：要 FS + JPEG + HTTP |
| 6 | `frameio` | 47,720 | **3,656** | `libcurl`、`libparson`、`libiefwcpu`；socket/unix socket/`system` | Frame.io 云上传 | **云服务** | ⚪ **可删**（不用云上传时） |
| 7 | `usbd` | 44,096 | ~300 | `/dev/ttyGS`、`/dev/usb_mem`、ioctl、unix socket；`libiefwcpu` | USB device 模式（PTP/存储/MTP） | **USB gadget** | ❌ 不能：USB 栈在 Linux |
| 8 | `rtsp` | 60,352 | ~200 | `libnetutil`/`librt`、socket/unix socket | RTSP server（554），远程取景 | **网络 + 协议** | ❌ 不能 |
| 9 | `bt` | 未扫 | 2,676 | QCA BT 栈（`libbluetoothdefault`） | 蓝牙遥控/传输（若产品启用） | **BT 协议栈** | ⚪ 可删（不用 BT 时） |
| 10 | `rtmp` | 31,320 | 1,840 | `librtmp`、`libssl`、`libz`、socket/mmap | RTMP 直播推流 | **网络** | ❌ 不能 |
| 11 | `rtp` | 138,120 | ~200 | socket/unix socket/mmap/ioctl | RTP/RTCP 流 | **网络** | ❌ 不能 |
| 12 | `nwa` | 18,912 | 1,380 | unix socket/mmap/ioctl/`fork`；`libiefwcpu` | Linux 用户态「事件总线/第二层 init」：插卡/插 USB/Wi-Fi 事件，拉起 `dfs`/`uha`/`usbd` | **进程管理** | ❌ 不能：它是 Linux 的 init 逻辑 |
| 13 | `linuxutil` | 14,600 | 1,152 | `libssl`/`libcrypto`、`/dev/exmem`、mmap、socket | 杂项工具：喂狗/LED/温度/工厂入口（◇） | **管理/调试** | ⚪ 可搬（收益≈0） |
| 14 | `nws` | 10,472 | ~300 | `/dev/mem`、unix socket、`fork`+`system` | 启动时发 `SET_CONFIG`（RTC/机型/媒体/网络/时钟）给 RTOS | **一次性配置** | ⚪ 可搬（收益≈0） |
| 15 | `uha` | 10,328 | ~200 | `/dev/uhadev`、`fork`；`libiefwcpu` | USB host：用户态发 URB（读卡器/U 盘/网卡/手机） | **USB host** | ❌ 不能 |
| 16 | `net` | 6,208 | — | 只有 `fork`/`execl` | 网络服务父进程，无条件 fork 10 个子进程 | **进程管理** | ❌ 不能（它是父进程） |

**三个按需进程**（不常驻，USB/PTP 事件时拉起）：

| 进程 | 大小 | 触发 | 职责 | 能否搬 |
|---|---:|---|---|---|
| `ua_p2` | 62,376 | 旧 P2 路径（`UA_USE_OLD_P2_VERSION=1`） | USB 大容量存储旧实现，`/dev/g_ms_p2` + `/dev/scullp0` | ❌ |
| `ptpip` | 43,832 | USB/PTP 连接 | PTP/IP 服务 | ❌ |
| `ua` | 39,288 | USB 存储事件 | 扇区服务 | ❌ |

### 2.3 它**不**做什么（很关键）

- 不碰 ISP/传感器（DTB 里没有节点；`/dev/video*` 只可能来自 `vivid` 测试驱动）。
- 不碰 HDMI/显示（无 DRM/KMS；UI 在 RTOS 的 `DISP_*`/`HDMI`）。
- 不碰音频 Codec（无 ASoC；音频在 RTOS 的 `AUIN/AUOUT`）。
- 不直接录视频（编码在 RTOS 的 MCE/RCM；Linux 只写文件/发流）。
- 不做实时控制（CFS、`PREEMPT_NONE`、无 RT 进程）。

### 2.4 逐进程判定的结论

**Linux 的「不可替代内核」只有四块：**

```
① Wi-Fi/BT 驱动 + 链路管理（wlan.ko 7.2 MB + link + wpa_supplicant/hostapd）
② TCP/IP + 应用层协议（lighttpd/cam.fcgi、ptpip、rtsp、rtp、rtmp、frameio、picm）
③ USB device + host（dwc3/composite/functionfs/g_pvc_mass_storage + usbd/ua/uha）
④ SD 块设备 + 文件系统（sdd.ko + dfs + exfat + USB 大容量存储服务）
```

**其余都是「增值功能」或「胶水」**：`nws`（10 KB 一次性配置）、`linuxutil`（15 KB 杂项）、`net`（6 KB 父进程）、`nwa`（19 KB 事件总线）。
它们可以搬，但搬了也省不出东西——这四个加起来 **<60 KB 代码、RSS <3 MB**。

**注意一个反直觉事实**：`psm` 是「后端核心」，但它不是「实时核心」。
它的大部分代码在处理 JSON/XML、socket、菜单、协议状态机——这些恰好是 Linux 擅长、RTOS 不擅长的。
把它搬到 RTOS，等于在 RTOS 里重新实现一个 Linux 用户态。

---

---

## ③ 「干掉 Linux」的三种方案评估

### 3.1 方案 A：完全去 Linux（把所有功能搬到 RTOS）

#### A.1 先看 RTOS 到底有没有这些能力（本轮实测）

| 能力 | RTOS 侧证据 | 结论 |
|---|---|---|
| **TCP/IP** | `rtos.bin`（1,726,976 B）里 `socket` 0 命中、`TCP`/`UDP` 0 命中；`compress_pr`（36,160,000 B）里 `socket` 0 命中 | ❌ **完全没有网络栈** |
| **Wi-Fi** | `rtos.bin` 里只有 `FACTORY_WIFI_TEST` 一个 Wi-Fi 字符串（没有驱动）；Wi-Fi 驱动是 Linux 的 `wlan.ko`（7,208,064 B，QCA9377/qcacld，5,350 个函数，无源码） | ❌ **无法移植**（除非拿到 QCA 源码或换 FullMAC 固件接口） |
| **USB device** | RTOS 只有 USB 供电/PD 字符串（`USBCHARGE`、`USB_StartHost`、`USB_PD`），没有 `dwc3`/`xhci`/`gadget`/`composite`/`functionfs` | ❌ **没有 USB 协议栈**，只有 PHY/电源管理 |
| **USB host** | 同上 | ❌ |
| **文件系统** | `compress_pr` 里有 FAT/exFAT 的代码痕迹：`fse_direntcache.c`、`fs_osres.c`、`EXFAT`/`FAT12`/`FAT16`/`FAT32`、`DFS_API.c`、`dfs_api_ex.c`、`dfs_common.c`、`dfs_getcardinfo.c`、`dfs_task.c`；`rtos.bin` 有对象名 `MWEMMC`/`MWNF`/`MWSD1`/`MWSD2` | ✅ **有代码**（但主路径是否用它，未闭环） |
| **SD 块设备** | Linux `sdd.ko`（459,896 B，Proprietary）+ `/dev/sdd0/1`；DTB 只有 `mmc0@19830000`（sdhci，okay） | ⚠️ 块设备在 Linux；RTOS 侧的 `MWSD*` 只是对象名 |
| **相机控制后端** | Linux `psm`（692,328 B，闭源 C，依赖 expat/parson/curl/openssl） | ❌ 搬它 = 重写 |
| **PTP/HTTP/RTSP** | 全在 Linux 用户态（`ptpip`/`lighttpd`/`cam.fcgi`/`rtsp`/`rtp`/`rtmp`） | ❌ |

> **一句话**：RTOS 有「文件系统」的代码痕迹，但没有「网络」和「USB」；而后两者恰好是 S5M2X 的产品卖点（Wi-Fi 图传、USB 网卡/SSD、PTP 联机、RTMP/Frame.io）。

#### A.2 真要做得补什么、多久

| 要补的模块 | 现在在哪 | 可复用性 | 工作量（现实值） | 风险 |
|---|---|---|---|---|
| TCP/IP 栈 | 无 | lwIP 可移植，但 **没有 Wi-Fi 驱动就无处可挂** | 1–2 人月（纯栈） | 中 |
| Wi-Fi 驱动 | Linux `wlan.ko` 7.2 MB | **无源码**；QCA qcacld-3.0，5,350 函数，依赖 `cfg80211`/`mac80211` ABI + `qwlan30.bin` 固件 | **不可行**（6–12 人年也未必等价） | 极高 |
| USB device 栈 | Linux `dwc3` + `libcomposite` + `functionfs` + `g_pvc_mass_storage` + `ua` | 无 RTOS 版；`ua`/`usbd` 闭源 | 6–12 人月（枚举/描述符/批量/中断/SCSI/PTP） | 高 |
| USB host 栈 | Linux `xhci-plat-hcd` + `uhadev` + `uha` | 无 RTOS 版；`uha` 闭源 | 6–12 人月 | 高 |
| SD 块驱动 | Linux `sdd.ko`（无源码） | 需反汇编或重写 | 3–6 人月 | 高 |
| exFAT/FAT | RTOS **已有**（见上） | ✅ 可直接用（若确认未被启用） | 0–1 人月（接线） | 中 |
| `psm` 后端 | Linux 692 KB 闭源 C | 只能反编译/重写 | 12–24 人月 | 极高 |
| 流媒体（RTSP/RTMP/RTP） | Linux 闭源 | 重写或移植开源 | 3–6 人月 | 中 |
| **合计** | | | **30–60 人月**（不含 Wi-Fi；含 Wi-Fi 则不可行） | 极高 |

#### A.3 收益是什么？

| 收益 | 数值 | 真的需要吗？ |
|---|---|---|
| 省 1 个 A53 核 | 25% CPU | ❌ 不需要：Linux 空闲 99.5%，RTOS 模拟器也 idle |
| 省 160 MiB 内存窗口 | 160 MiB | ❌ 不需要：8 GiB 物理只用 6%，Linux 自己只用 66 MiB |
| 少一个 OS | 维护面 | ❌ 换来的是 30–60 人月的新代码 + 丢失 Wi-Fi/USB/推流 |
| 少一层 IPC | 延迟 | ❌ IPC 不是已测瓶颈（见 ⑥） |

**⇒ 方案 A 对 S5M2X 不成立。** 它只在一种情况下成立：**产品决定砍掉 Wi-Fi、USB、推流、PTP，做一台「只拍照/录像」的相机**——那是另一个产品，不是 S5M2X。

### 3.2 方案 B：最小化 Linux（只留「必须由 Linux 做」的）

#### B.1 哪些能搬、哪些不能

| 进程/功能 | 能否搬 RTOS | 搬过去要做什么 | 收益 | 结论 |
|---|---|---|---|---|
| `nws`（10,472 B） | ✅ 能 | 把 SET_CONFIG 的字段（RTC/机型/媒体/时钟）改成 RTOS 直接读 RTC/EEPROM | 省 10 KB 代码、~0.3 MB RSS | **不值**（收益≈0） |
| `linuxutil`（14,600 B） | ✅ 能 | 喂狗/LED/温度本来就是 RTOS 的活 | 省 15 KB、~1.2 MB RSS | **不值**（收益≈0） |
| `net`（6,208 B） | ❌ | 它是 Linux 的 fork 父进程 | — | 不能 |
| `nwa`（18,912 B） | ❌ | 它是 Linux 的事件总线/第二层 init | — | 不能 |
| `picm`（64,496 B） | ⚠️ 理论能 | 需要 FS + JPEG 解码 + 缩略图 + HTTP | 省 64 KB、~1.6 MB RSS | **不值**（RTOS 有 JPEG 任务，但要重写图片数据库/HTTP） |
| `lvdp`（72,576 B） | ❌ | 它的输出端是网络/HTTPS | — | 不能 |
| `dfs`（481,832 B） | ❌ | SD 块设备在 Linux；搬它要重写 `sdd` 等价物 | — | 不能 |
| `psm`（692,328 B） | ❌ | 见 A.2 | — | 不能 |
| `frameio`（47,720 B + 6.65 MB BSS） | ✅ 直接删 | 改 `net` 不 fork 它 | 0–6.65 MB | **可删**（产品决定） |
| `bt`（RSS 2.7 MB） | ✅ 直接删 | 改 `net` 不 fork 它 | ~3 MB 文件 + 2.7 MB RSS | **可删**（若不用 BT） |
| `dlna`（996,840 B） | ✅ 直接删 | 不启动 | 1 MB | **可删**（若不用 DLNA） |
| `rtsp`/`rtp`/`rtmp` | ✅ 直接删 | 不 fork | 0.34 MB | **可删**（若不用推流） |

**能搬的只有 `nws` + `linuxutil` ≈ 25 KB 代码。** 这不会让 Linux 变小，也不会让系统变快；只会让 RTOS 多两段没人维护的代码。

#### B.2 最小化 Linux 的真实代价

- 每一次「搬」都要动 `compress_pr`（36,160,000 B 运行时 / 16,777,216 B 容器）——**无源码、无恢复通道**。
- 搬完还要证明「行为等价」：没有源码、没有差分基准，只能行为测试。
- 省下的资源（25 KB 代码、~1.5 MB RSS）在 160 MiB / 8 GiB 里测不出来。

**⇒ 方案 B 技术上可行，经济上不成立。** 唯一值得做的是「**删**」（`frameio`/`bt`/`dlna`/推流），不是「搬」。

### 3.3 方案 C：保持双 OS，优化交互 + 统一 + 删死重（推荐）

**这不是「什么都不做」，而是把力气花在四件有确定收益的事上：**

| 工作流 | 具体动作 | 收益 | 风险 |
|---|---|---|---|
| **C1 删死重** | rootfs 里 ≈11.6 MB 静态死重（见 ⑦）；`mac80211` 958 KB；死脚本 | 安全面、维护面、启动 ~0.5–1.5 s | 中（要写 `program`） |
| **C2 缩内存布局** | `slram1` 32.4→19 MiB、`/memory` base 下移；联动删 rootfs 再缩 5 MB | +13.4…18 MiB DRAM（但 DRAM 不缺） | 中（DTB，模拟器可验） |
| **C3 统一 Linux 用户态** | 一个 DHCP（busybox）、一个 XML（expat）、删 libxml2/pcrecpp/fcgi++/BIND；合并 rootfs；删三代 Wi-Fi 脚本 | 少 ≈5 MB 库、少 3 代脚本、启动更快 | 中（rootfs 重建） |
| **C4 IPC 观测/优化** | tracepoint、poll+read、批处理、减少空转通道 | 可维护性；性能收益未证实 | 中高（内核模块） |

**⇒ 推荐 C。** 判断标准不是「能不能去 Linux」，而是「**Linux 是不是只干了它必须干的**」。目前它干了太多「历史包袱」：三代 Wi-Fi 脚本、两套 DHCP、两套 FAT、两个 XML 解析器、6 种 IPC。

### 3.4 三方案对比

| 维度 | A 完全去 Linux | B 最小化 Linux | C 保持双 OS + 优化 |
|---|---|---|---|
| 工作量 | 30–60 人月（Wi-Fi 不可行） | 5–10 人月（只能搬 25 KB） | **3–6 人月**到「可复现 + 可手术」 |
| 风险 | 极高（重写 + 无恢复） | 高（动 `compress_pr`） | **中**（Linux 侧为主） |
| 性能收益 | ≈0 | ≈0 | ≈0（但可观测性↑） |
| 功能损失 | Wi-Fi/USB/推流/PTP | 无 | 无（只删不用的） |
| 安全收益 | 少一个 OS | 小 | **大**（0666→0600、删 scullp 路径、删死服务） |
| 维护收益 | 少一个 OS，但多 30–60 人月新代码 | 小 | **大**（少 5 MB 死库、少 3 代脚本、one-owner） |
| 结论 | ❌ | ⚠️ 只做「删」 | ✅ **主线** |

---

## ④ 可以统一/合并的功能

### 4.1 「一个功能一个 owner」矩阵（建议）

| 功能 | 现在的 owner | 是否重复 | 建议 owner | 动作 |
|---|---|---|---|---|
| 传感器/ISP/编码/显示/音频/电源 | RTOS | 否 | **RTOS** | 不动 |
| AE/AF/AWB/镜头 | RTOS | 否（Linux 只传菜单参数） | **RTOS** | 不动 |
| 菜单/参数/UI 状态 | Linux `psm` + RTOS UI 状态机 | 部分重复（两边都有状态机） | **psm 管参数，RTOS 管实时状态** | 明确边界，禁止双写 |
| TCP/IP、HTTP、PTP、RTSP、RTMP、DLNA | Linux | 否（RTOS 没有） | **Linux** | 不动 |
| Wi-Fi/BT | Linux | 否 | **Linux** | 不动 |
| USB device | Linux `usbd`+`ua` | 否 | **Linux** | 不动 |
| USB host | Linux `uha` | 否 | **Linux** | 不动 |
| USB PHY/PD/供电 | RTOS | 否 | **RTOS** | 保持「RTOS 管电、Linux 管协议」 |
| SD 块设备 | Linux `sdd.ko` | 否 | **Linux** | 不动 |
| 文件系统（媒体） | Linux `dfs` + kernel exFAT | **是**（RTOS 也有一组 FAT/DFS 代码，是否启用未证） | **Linux `dfs`** | 先证明 RTOS 那套不用，再退役 |
| 共享内存/IPC | 两边 | **是**（6 种机制） | **ICC+ICSM 为边界；Unix socket 为 Linux 内部** | 新代码只用一种 |
| 时间 | RTOS 主时钟；`nws` 开机对一次 | 弱 | **RTOS 主，Linux 从** | 改周期对时（新功能） |
| 日志 | RTOS UART + Linux syslog + psm 日志 | **是**（3 套） | **一个共享内存环 + Linux 单读** | 需 RTOS 改动 |
| 固件升级 | `psm` 下载/校验 + RTOS 写 flash | 边界模糊 | **Linux 下载校验，RTOS 写** | 文档化 |

### 4.2 重复实现清单（带证据/大小）

| # | 重复项 | 实现 A | 实现 B | 实现 C | 证据 | 建议 |
|---:|---|---|---|---|---|---|
| 1 | **FAT/exFAT** | RTOS：`fse_direntcache.c`、`fs_osres.c`、`EXFAT`/`FAT12/16/32`、`DFS_API.c`、`dfs_task.c` | Linux 内核：staging exFAT（`CONFIG_EXFAT_FS=y`） | Linux 用户态：`dfs` 自己的 exFAT/裸扇区 | ◆ 字符串 + 137 §8.3 | **保留 `dfs` 作为媒体 FS 唯一 owner**；内核 exFAT 只用于「相机当 U 盘」；RTOS 那套先验证是否被 `DFS_*` 调用 |
| 2 | **IPC** | ICC（`/dev/icc0-6`，128 B 消息 + SGI） | ICSM（共享块 + mmap） | POSIX mq + SysV shm + Unix socket + ipcufs | ◆ 145、236-c | 新代码只用 ICC+ICSM；POSIX mq/SysV shm 逐步淘汰 |
| 3 | **XML** | `libexpat`（`psm`/`picm` 用） | `libxml2`（**无任何 ELF 依赖**，1,423,384 B） | — | ◆ 本轮 `orphan_libs2.py` | **删 `libxml2`**（1.42 MB） |
| 4 | **DHCP** | `dhclient` 345,432 B + BIND 库 2,500,632 B | `dhcpd` 559,456 B + 同套 BIND | busybox `udhcpc`/`udhcpd` applet | ◆ 全树字符串：`dhclient` 只被死脚本 `ifup` 引用；`dhcpd` 只被 `dhcp-server` init 引用 | **删 `dhclient`/`dhcpd`/BIND**（≈3.42 MB），用 busybox |
| 5 | **HTTP 服务** | `lighttpd`（80/443） | `cam.fcgi`（18,640 B，CGI） | `psm` 的 JSON/CGI 端点 | ◆ `lighttpd.conf` 只启用 5 个模块；`psm` 有 `PsmEvt_HttpServerStartCGI/JSON` | 保持单 server；`psm` 只做 CGI/JSON handler |
| 6 | **Wi-Fi 脚本** | Broadcom `dhd.ko`/`ifup`（2.6.32-ts-armv5l 时代） | Ralink/Realtek dongle（`rt3070sta`/`8821au`/`8812au`） | MediaTek MT6630 BT 测试 | ◆ 205 §2.2/2.4；驱动全缺（现用 QCA9377 `netdevstart`） | **删 3 代死脚本**（≈7 KB） |
| 7 | **rootfs 分裂** | rootfs0（`/`，镜像 3.5 MB，238 文件） | rootfs1（`/mnt/rfs2`，镜像 19.2 MB，465 文件） | 540 个符号链接（273 个指向 `/mnt/rfs2`） | ◆ squashfs 列表 | 能合则合（rootfs0 窗口只有 4 MiB，合并不下）；不能合就把 symlink 清单化 |
| 8 | **多机型代码** | `psm` 里有 20 个机型 XML 名（`MC571`/`MC891-893`/`MC792`/`MC801`/`MC501/502/513`/`MC8223/8224`/`DC1231/1232`/`MC5229/7231`/`MC471`/`MC8223X`） | 只出货 `MC8223X_allmenu.xml`（455,470 B） | — | ◆ `psm.strings` | 零售版死代码；**不能删**（无源码），只能记录 |
| 9 | **控制台** | RTOS `UART_RX`（pri 46） | Linux `ttyUSI0/1`（IRQ 10–13） | — | ◆ 236-b/236-c | 两条串口是不同物理口的合理分工；不是重复 |
| 10 | **TLS** | `libssl`/`libcrypto` 1.0.2（OpenSSL） | — | — | ◆ 只有一套 | 已统一；但 1.0.2 EOL，升级需重编所有闭源依赖 → 暂不动 |

### 4.3 统一的具体动作（按风险从低到高）

| 风险 | 动作 | 落在哪 | 收益 | 验证 |
|---|---|---|---|---|
| 🟢 零 | 建「功能-owner」清单 + 死重清单（本文 ④/⑦） | 文档/工具 | 后续所有决策的基线 | 人工评审 |
| 🟢 零 | 把 `libxml2`/`libpcrecpp`/`libfcgi++`/`libpng` 标记为「不参与重建」 | 打包工具 manifest | 少 4.2 MB | `orphan_libs2.py` 复核 |
| 🟡 低 | busybox `udhcpc` 替换 `dhclient`；删 `dhcpd` | rootfs1 | 3.42 MB | 模拟器起网 + `ps`/`ip addr` |
| 🟡 低 | 删 `mac80211` 加载行（`wlan.ko` 只依赖 `cfg80211`） | rootfs0 `/etc/init.d/wlan_setting` | 958 KB DRAM | 模拟器 Wi-Fi 初始化不报错 |
| 🟡 中 | `cfg80211` 延迟到真正开 Wi-Fi | 同上 | 1.0 MB DRAM | 开 Wi-Fi 后 `lsmod` 有它 |
| 🟡 中 | 合并 rootfs（若窗口允许） | `program` #5/#6 | 少 540 symlink、少一次 mount | 模拟器启动到首屏 |
| 🟠 中高 | 新代码统一 IPC 消息头（type/len/seq/crc） | RTOS + Linux | 可观测、可扩展 | 只影响新功能 |
| 🔴 高 | 让 RTOS 的 FAT/DFS 退役 | `compress_pr` | 去掉一套重复 FS | 需先证明零调用 |
| 🔴 高 | 日志共享内存环 | `compress_pr` | 3 套日志合一 | 需 RTOS 改动 |

### 4.4 诚实边界：已编译的二进制不能「重构」

- `psm`/`dfs`/`link`/`rtsp`/`rtmp`/`lvdp`/`picm`/`usbd` 都是**闭源 ELF**，没有源码，不能「合并成一个大进程」或「抽公共库」。
- 唯一能做的统一是：**删掉不用的**、**换掉开源的**（dhclient→busybox、libxml2→expat）、**在新代码里用一套 API**。
- 「把 6 个流媒体进程合并成一个」需要重写 6 个闭源程序——不是重构，是重写。

---

## ⑤ HJ Shell 是什么

> **结论先行**：HJ Shell 是 **RTOS 应用里的一个串口调试壳**，不是「屎山」的主体。
> 它只有 **8,896 B 代码 + 16 KB 栈 + 360 B 命令表**，任务 `TSK1119` **只创建、不自动启动**，CPU 占用 **0**。
> 删它省不到 30 KB（甚至可能是 0），却要动 `compress_pr`（写坏 = 砖）。**不建议删**；它真正的价值是「如果哪天要 RTOS 调试口，它是现成的」。

### 5.1 身份卡（◆ 本轮 + 140）

| 项 | 值 | 地址/证据 |
|---|---|---|
| 版本串 | `HJ Shell v0.02` | 文件 `0x1D61CA8` / VA `0x11E797CA8` |
| 主函数 | `0x6FDD50`（VA `0x11D133D50`） | `sub sp, sp, #0x290` 标准帧 |
| 静态任务 | `TSK1119`（静态 ID `0x77`=119） | TCB 池 `0x117D91440`（index 245） |
| 创建点 | `0x7647EC`（应用初始化 `0x75E330` 的 309 项任务注册表） | 140 §2.2 |
| 入口指针表 | `0x76BD78`（值 `0x11D133D50`） | 全镜像唯一 8 B 指针 |
| 栈/优先级 | `0x4000`=16 KiB / `0x5B`=91（TCB 记录 90） | 描述符 `0x0000_4000_0000_005B` |
| 属性 | `attr=1`（bit1=0 ⇒ **只 `tk_cre_tsk`，不 `tk_sta_tsk`**） | 140 §2.2 的 `tbnz w1,#1` |
| 代码范围 | `0x6FDD50–0x6FF010` = **8,896 B** | 以 `ret` 为界 |
| 内置命令表 | `0x1D61940`，15 条 × 0x18 = 360 B | 本轮 `hj_cmdtable.py` |
| 外部命令表 | 35 条 × 0x100 = 8,960 B，源 `0x116CBB1B0`（镜像外） | 140 §2.5 |
| 输入 | stdin 流对象 `0x116BB8778`；控制台可用标志 `0x116BB8808` | 140 §2.3 |
| 输出 | 流对象 `0x116BB8810`；vtable `0x1D61798`；最终写 `0x11FD5C1A0`（镜像外） | 140 §2.4 |

### 5.2 它到底能干什么（◆ 字符串 + 命令表）

**15 条内置交互命令**（`0x1D61940` 起，每条 `{name, func, help}`）：

```
help      keytest   rx        sx        ls
dbgprint  dbgon     brklst    brkrsm    dbgoff
clear     view      echo      script    wait
```

- `keytest` / `keycode dump`：终端键盘码测试（不是机身按键）。
- `rx` / `sx`：XMODEM 收发文件（`rx [-b] filename`、`sx filename`）。
- `ls` / `view`：列目录 / 看文本文件（**说明它假定有一个文件系统**；这正是 140 说「命令表在镜像外」的原因）。
- `brklst` / `brkrsm`：断点列表 / 恢复断点（**调试器语义**）。
- `dbgon` / `dbgprint` / `dbgoff`：开/关调试打印。
- `script`：跑脚本，支持 `%if/%else/%endif/%loop/%next/%leave`（**一套小型脚本语言**）。
- `wait`：等待超时（ms）。
- **8 条脚本/EEPROM 命令**：`write_ow` / `write_fix` / `write_adj` / `write_temp` / `sxseqlog` / `dumpseqlog` / `dbgon` / `dbgprint`，在初始化时注册到共享命令表（`0x6FDE04–0x6FDE60`；`dbgon`/`dbgprint` 同时也是交互命令）。

**输入协议**（140 §2.1）：VT100 转义序列（ESC `[A/B/C/D`）、TAB 补全、BS/DEL、回车提交；`0x6F8A50` 把原始字节翻译成事件号。
**输出协议**：`hj_printf` `0x6F9490` → console 类 vtable → 外部 `0x11FD5C1A0`（不在 36 MB 镜像内）。

### 5.3 为什么说它是「调试壳」而不是「后门」

| 判据 | 证据 | 结论 |
|---|---|---|
| 有没有网络入口？ | 全镜像 `socket` 0 命中；shell 不 open 任何 `/dev/` | ❌ 不是网络后门 |
| 有没有 PTP/USB 入口？ | 140 全量 BL/指针/ADRP 扫描：0 条路径从 PTP/USB 到 shell | ❌ |
| 有没有文件/配置触发？ | 无 `*.ini`/`*.cfg` 读取路径；只有「写 dump」的路径 | ❌ |
| 唯一物理候选 | UART7 `0xE700070`，115200 8N1（U-Boot 同族）；shell 解 VT100 + XMODEM | ✅ **串口终端** |
| 任务起了吗？ | `attr=1`（不自动启动）；镜像内找不到 `tk_sta_tsk(TSK1119)`；模拟器启动日志无 `HJ Shell` 横幅 | ◇ **大概率没起** |

> 140 的保留意见仍然成立：**「设计上是串口终端，但零售版是否启动它，未闭环」**。本轮补充的证据是：本轮检索 209 模拟器的 UART 日志，未见 `HJ Shell v0.02` 横幅（◆ 日志检索），与「不自动启动」一致。
> 140 §2.2 末尾曾把应用启动序列里的 `0xAAC(0..0xF)` 推测为「批量启动任务」，从而判断 shell 是开机常驻；但该调用的参数是 0..0xF，不像 309 项静态 TSK ID，本轮**不采纳**这个推测，仍按 `attr bit1=0` + 无启动点 + 无横幅判为「大概率没起」（○）。

### 5.4 删它到底省多少？

| 账 | 数值 | 说明 |
|---|---:|---|
| shell 代码 | **8,896 B** | `0x6FDD50–0x6FF010` |
| 命令表数据 | 360 B | 15 条 × 0x18 |
| 任务栈 | **16,384 B** | 创建时由 `tk_cre_tsk` 从系统内存分配；若实际是静态预留，则删了也不回收 |
| TCB | 336 B | TCB 池是**静态 508 槽**；删任务只释放槽位，不回收这 336 B |
| **合计** | **≈16–26 KB** | 取决于栈是否动态分配；不含共享的 console 库 |
| CPU | **0** | 任务没启动；即使启动也阻塞在 stdin |
| flash | **0**（不回收） | 在 `compress_pr` 里，容器仍是 16,777,216 B；删了只让解压后镜像小 ≈9 KB（栈是 RAM，不在 flash） |
| 风险 | **砖级** | 要改 309 项任务注册表 / `compress_pr` 重压 |

**关键区分**：`hj_printf`（`0x11D12F490`）在全镜像有 **1,975 个调用点**（◆ 本轮 BL 统计），它是**应用的公共日志/printf 基础设施**，不是 shell 私有。
`0x6F83F0–0x6F9D90` 的 console 类（约 6.5 KB）被 shell 和大量日志共用。
⇒ **能删的只有 shell 那一层（≈9 KB），不能删 console。**

### 5.5 同类死代码：`rec_test` 与 `TEST CONSOLE`

| 项 | 地址 | 规模 | 入口 | 结论 |
|---|---|---|---|---|
| `rec_test` 转发线程 `vRecTest_TaskMain` | `0x8550C0` | 数十 KB | DTQ 113 | 只有 `rec_test_main` 会发合法命令 |
| `rec_test` 执行线程 | `0x854EA0` | 数十 KB | DTQ 114 | 25 个测试函数（含 `vRecTest_StartTestAutoFocus`） |
| `rec_test_main` | `0x8553A0` | — | **零引用**（BL/指针/ADRP 全 0） | 本镜像不可达 |
| `TEST CONSOLE` 主函数 | `0x6FEE70` | — | **零引用** | 本镜像不可达 |

> 这几项 + HJ Shell 构成「工厂/QA 遗留」的一簇死代码。它们的共同点是：**占 flash，不占 CPU；删它们要动 `compress_pr`，收益是「好看」，不是「好用」。**

### 5.6 给用户的回答

> 「HJ shell 这类我们吐槽的东西」——它不是「无用功能」，是「**没启用的调试功能**」。
> 它不跑、不占 CPU、不开放网络；删它省 16–26 KB、风险是砖。
> **真正该吐槽的不是它，而是**：rootfs 里 5 MB 没人用的库、2.3 MB 没人加载的 `.ko`、3 代全缺驱动的 Wi-Fi 脚本、20 个机型的死代码、6 种 IPC。

---

## ⑥ RTOS 与 Linux 交互的优化空间

### 6.1 现状：两套 IPC，六种用法

**硬件/驱动层（◆ 145 + 本轮 GPL 源码复核）：**

| 项 | 值 |
|---|---|
| 设备节点 | `/dev/icc0` … `/dev/icc6`（**只注册 7 个 cdev**；镜像里有 `icc0..15` 16 个静态节点，`icc7..15` open 直接 `-ENXIO`） |
| 主设备号 | 123（`icc_major` 模块参数可改） |
| 驱动 | `iefwcpuiccdrv.ko`（30,872 B，Proprietary，无源码） |
| 寄存器 | `ioremap(0x400100000, 0x2000)` + GIC `0x0D000000`（0x140000） |
| 消息格式 | `{u16 chan/target, u16 pad, u32 len, payload[len]}`，**payload ≤ 128 B**（库侧限制） |
| 发送 | 写入 ring → `msr icc_sgi1r_el1` 发 **SGI INTID 15** 给目标 CPU |
| 接收 | 硬中断 → `Cpu_Iccdrv_Receive_Data` → 8 个固定 152 B 本地缓冲 → `wake_up` → `read()` |
| 中断计数 | 模拟器 `/proc/interrupts` 只有一行 `4: 3 ... iccdrv`（整个启动只触发 3 次）→ **无流量可测** |

**共享内存层（◆ 236-c/236-d）：**

| 区 | PA | 大小 | 方向 |
|---|---|---|---|
| IPC desc | `0x4_AC00_0000` | 0.75 MiB + 96 B | 控制面 |
| buf | `0x4_AC10_0000` | 768 KiB | 双向 |
| sync | `0x4_AC1C_0000` | 96 B | 双向 |
| audio | `0x4_ACF0_8000` | 1.5 MiB | RTOS→Linux |
| video | `0x4_C27E_0000` | **180 MiB** | RTOS→Linux |

**用户态 API（◆ 本轮反汇编 `libiefwcpu.so`，14,216 B）：**

```
CPU_Icc_Open / Close / Write / Read
CPU_Icsm_Open / Close / GetBlock / FreeBlock
CPU_Icsm_MemoryMap / MemoryUnmap / GetPhysicalAddress / GetVirtualAddress / GetLength
CPU_Initialize
```

- `CPU_Icc_Write(handle, chan, buf, len, flags)`：`len ∈ [0,0x80]`，`len+8 ≤ 0x88`；栈上组 `{u16 chan, u32 len, payload}`；`ioctl(fd, 0x5C02, &flags)` + `write(fd, msg, len+8)`。
- `CPU_Icc_Read(handle, buf, len, flags)`：`ioctl(fd, 0x5C01, &flags)` + `read(fd, buf, 0x80)`。
- `CPU_Icsm_GetBlock`：`ioctl(fd, 0x40085D03, {u16, u32})` + `ioctl(fd, 0xC0205D01, block)`；`MemoryMap` 用 `mmap(NULL, len, PROT_READ|WRITE, MAP_SHARED, fd, phys & ~0xFFF)`。
- 结论：**控制面走 128 B 小消息，数据面走共享块 + 描述符**——这本身已经是「零拷贝」设计，不是「每条消息都 memcpy 大块数据」。

**Linux 用户态实际用了 6 种机制：**

```
① ICC（/dev/icc0-6）            psm / frameio / usbd / uha / nwa
② ICSM 共享块（/dev/icsm）      大数据块
③ POSIX mq（/mq_audio、/mq_jpeg）psm / lvdp
④ SysV shm（shmget/shmat）      psm / lvdp
⑤ Unix socket（/tmp/unix_sockstream_*） psm / dfs / nwa / link / …
⑥ ipcufs（VFS 代理，默认不挂）   未使用（DTB enabled，但无 mount）
```

> `psm` 一个进程就同时用 ①②③④⑤ + 网络 socket（◆ 本轮 ELF 导入：`mq_open`/`shmget`/`socketpair`/`ioctl`/`open`）。这是「屎山」的直接证据：**同一件事有 5 条路可走**。

### 6.2 每条消息的成本（下界，未实测）

一次「请求-应答」至少要：

```
发送侧：1 次 ioctl（0x5C02）+ 1 次 write + 1 次 SGI
接收侧：1 次硬中断 + 1 次 memcpy(128 B) + 1 次 wake_up + 1 次 read
        (+ 若用 ioctl 等：再多 1 次 ioctl)
调度：  发送任务 → 内核 → 接收 CPU 中断 → 接收任务   ≈ 2 次上下文切换
```

| 成本项 | 量级（◇ 推断） | 说明 |
|---|---|---|
| 系统调用 | 4 次/请求-应答 | `ioctl`+`write`+`ioctl`+`read` |
| SGI/中断 | 1 + 1 | 每消息一次 SGI、一次接收中断 |
| 有效载荷 | **≤120 B**（128 − 8 B 头） | 大块数据必须走共享块 |
| 端到端延迟 | **10–30 µs（最好）～ms（ISP 繁忙）** | 接收任务 pri 47，排在 ISP pri 12/23 之后；**没有真机数据** |

> **必须诚实**：模拟器里 `iccdrv` 中断只触发 3 次，**没有任何 IPC 流量**；真机也没有 trace。所以「IPC 慢不慢」目前是**未知**，不是「已知瓶颈」。

### 6.3 结构性浪费：48 个任务 ↔ 7 个设备节点

| 项 | 数值 | 证据 |
|---|---:|---|
| RTOS 侧 IPCU 任务 | **48**（`IPCUS0-23` + `IPCUR0-23`） | ◆ 236-b |
| 优先级 | 全部 47 | ◆ 236-b |
| 入口 | `0x11D4EC900`（S）/ `0x11D4EC7D0`（R） | ◆ 236-b |
| 每个任务栈 | **18,432 B**（TCB 的 SP 间隔 0x4800） | ◆ TCB 表 |
| 48 个任务栈合计 | **884,736 B ≈ 864 KiB** | ◆ 计算 |
| Linux 可见通道 | **7 个**（`/dev/icc0-6`） | ◆ 145 |
| 用户态 `CPU_Icc_Open` 接受的通道号 | 1–6（`x & 0xffff3fff` 后校验 ≤6） | ◆ 本轮反汇编 |

**观察**：RTOS 建了 24 对通道，Linux 只暴露 7 个，用户态库只接受 1–6。**大部分通道很可能是「为多核/多单元预留、实际空闲」**。
但这是 ◇ 推断：`IPCUS/R` 也可能服务 DSP/内部单元，不只是 Linux。**要证明只能靠真机读 TCB 状态/队列计数。**

### 6.4 优化清单（按「先测量、后优化」排序）

| # | 动作 | 改哪 | 预期收益 | 风险 | 前置 |
|---:|---|---|---|---|---|
| 1 | **加 tracepoint / 计数** | `iefwcpuiccdrv.ko`（或 GPL `sni_ipcu` 的 `trace/events/ipcu.h`） | 得到 msg/s、每通道延迟、队列深度 | 🟢 零 | 真机或模拟器 |
| 2 | **poll+read 替代 ioctl+read** | `libiefwcpu.so`（用户态） | 每消息少 1 次系统调用（~1–2 µs） | 🟢 低 | 有源码/可重编 |
| 3 | **批量发送：N 条消息 1 次 SGI** | 驱动 | SGI/中断降 N 倍 | 🟡 中 | 驱动源码或重写 |
| 4 | **提高单条载荷 128→512/1024 B** | 驱动 ring + 库 | 小文件/参数批量传输少 round-trip | 🟡 中 | ring capacity 未验 |
| 5 | **减少空转通道（48→N）** | RTOS `compress_pr` | 省 (48−N)×18 KB 栈 | 🔴 高 | 需真机确认通道用途 |
| 6 | **视频路径去掉一次 memcpy** | `psm`（`PsmEvt_LiveViewCopySharedMemory`） | 省一次 180 MiB 环的读拷贝 | 🟠 中高 | 网络/TLS 仍需拷贝 |
| 7 | **共享内存 cache 策略** | 驱动/映射 | 未缓存→缓存可能快数倍（未测） | 🔴 高 | 一致性协议未验 |
| 8 | **中断合并/绑核** | 驱动/GIC | 降低 CPU3 中断开销 | 🟡 中 | 需测中断率 |

**关键判断**：**① 之前，2–8 都是盲调。** 当前 Linux CPU 0.48% 空闲、RTOS 模拟器 idle，**没有任何证据表明 IPC 是瓶颈**。
所以 IPC 优化的正确目标是「**可观测 + 少一条路**」，不是「提速」。

### 6.5 结论

- **不要为了性能去优化 IPC**：没有基线，改完也无法证明变好。
- **要为了可维护性去统一 IPC**：新代码只用 ICC+ICSM；POSIX mq/SysV shm 不再新增；`psm` 的 4–5 条路逐步收敛。
- **唯一确定的结构性浪费**是 48 个 IPCU 任务 / 7 个节点 / 864 KiB 栈——但删它要动 RTOS，收益是内存（而这台机器不缺内存），所以**优先级低**。

---

## ⑦ 删无用能省多少

### 7.1 先把四本账分开（否则所有数都会算错）

| 账本 | 含义 | 本机实际情况 |
|---|---|---|
| **省 NAND** | flash 上少占字节 | **≈0**：`program` 是 46,923,776 B 的**一个组件**，删子镜像内容不会自动回收；UPD 的 `logical` 地址写死 |
| **省 DRAM** | 运行期少占 | 唯一可观的账：`mac80211` 958 KB + `frameio` 0–6.65 MB + `slram1` 窗口 13.4 MiB |
| **省 CPU** | 少执行指令 | **≈0**：死代码本来就不执行；Linux 空闲 0.48% |
| **省启动时间** | 少加载/少初始化 | **≈0.5–1.5 s**（◇ 估计，未实测）：少 10 个进程 + 2 个模块 |
| **省攻击面** | 少一个入口 | **最大的一项**：12–25 个 0666 节点、`scullp` 任意物理内存、root 服务 |

> **一条贯穿全节的规则**：删除内容**不会回收 flash**。`program` 头部的 512 B 表 + UPD 的 `logical` 把 8 个子镜像的地址写死；
> 写一个更小的镜像，只会让旧内容的尾巴留在原地。**真想回收 flash，必须改布局**（`loader1` 表解析 / 更新器写入范围）——那是 204 第 14 项，**【未验证】**。

### 7.2 死重清单（本轮实测，单位 B）

#### (a) 无人使用的库（rootfs1，SONAME 全树 0 引用）

| 库 | 大小 | 谁在用 | 说明 |
|---|---:|---|---|
| `libxml2.so.2.9.7` | 1,423,384 | **无** | `psm`/`picm` 用 `libexpat`；`dlna` 不链它 |
| `libpcrecpp.so.0.0.1` | 1,319,864 | **无** | lighttpd 的 `mod_rewrite` 用 C 版 `libpcre` |
| `libfcgi++.so.0.0.0` | 1,307,408 | **无** | `cam.fcgi` 只链 C 版 `libfcgi.so.0` |
| `libpng16.so.16.34.0` | 175,040 | **无** | UI 在 RTOS，Linux 无 PNG 消费 |
| `libplist++-2.0.so.3.3.0` | 64,520 | **无** | `usbmuxd` 用 C 版 `libplist` |
| OpenSSL engines（12 个） | ≈249,136 | **无** | `libgost/libchil/libsureware/...` 全是历史引擎 |
| `libnl-nf` / `libnl-xfrm` / `libnl-idiag` | 186,696 | **无** | 只用 `libnl-3`/`libnl-route` |
| lighttpd 未启用模块（23 个） | ≈386,120 | 配置未加载 | `lighttpd.conf` 只启用 `mod_rewrite/alias/access/fastcgi/cgi` |
| **小计** | **5,112,168** | | **≈4.88 MiB** |

#### (b) 死掉的 DHCP/BIND 栈

| 项 | 大小 | 证据 |
|---|---:|---|
| `dhclient` | 345,432 | 全树只有死脚本 `ifup`/`ifdown` 引用；`link` 不用它 |
| `dhcpd` | 559,456 | 只被 `dhcp-server` init 引用，该脚本不在 `rc.local` 链上 |
| `libdns` / `libisc` / `libisccfg` / `libirs` / `libomapi` | 2,500,632 | 只被 `dhclient`/`dhcpd`/`libdhcpctl` 依赖 |
| `libdhcpctl` | 18,528 | 只被 dhcpd 依赖 |
| **小计** | **3,424,048** | **≈3.27 MiB**；busybox 已有 `udhcpc`/`udhcpd` applet |

#### (c) 无人加载的内核模块

| 项 | 大小 | 证据 |
|---|---:|---|
| 49 个无调用者 `.ko` | **2,305,456** | 205 §2.3：NFS 6 件 1.02 MB、V4L2 测试 7 件 311 KB、L2TP 8 件 189 KB、`nvmd` 137 KB、rcutorture/torture/usbmon 149 KB、DMA 72 KB、netlink diag 127 KB、cclogic/pci 38 KB |
| 与内建重复的 `usb_f_*`/`usbserial` | 259,976 | `F_MASS_STORAGE/F_FS/F_MTP/ACM` 全部 `=y` |
| **小计** | **2,565,432** | **≈2.45 MiB**（`nvmd` 含在 49 个内，不重复计） |

#### (d) 死数据/重复数据

| 项 | 大小 | 证据 |
|---|---:|---|
| `image7` | 303,104 | `load=0`，三版本逐字节相同，无消费者 |
| `eep_ow_a/b`、`eep_act_a/b`、`eep_exp_a/b` 三对逐字节相同 | 143,872 | 204 §3.5 |
| 死脚本 `ifup`/`wifidonglestart`/`wifidonglestop`/`bttest*`/`btdev*` | ≈7,000 | 205 §2.4；驱动全缺 |
| **小计** | **≈453,976** | |

#### (e) 合计

| 类别 | 字节 | MiB |
|---|---:|---:|
| 无人使用的库 | 5,112,168 | 4.88 |
| 死 DHCP/BIND | 3,424,048 | 3.27 |
| 无人加载的 `.ko` | 2,565,432 | 2.45 |
| 死数据/重复 | 453,976 | 0.43 |
| **合计** | **11,555,624** | **≈11.02 MiB（11.56 MB）** |

> 对照 205 的「真死重 ≈4.3 MB」：205 只算了「无调用者模块 + QA 测试台 + image7」；本文把**库和 DHCP 栈**也算进来，所以是 11.6 MB。
> 两者不矛盾，口径不同。

### 7.3 可选的产品级裁剪（不是「垃圾」，是「不用」）

| 项 | 大小 | 前提 | 收益 |
|---|---:|---|---|
| 蓝牙栈（`libbluetoothdefault` 2.41 MB + `btapp` 0.41 MB + `bt` 0.12 MB + `libbt-vendor` 0.08 MB + `libaudioa2dp` 0.04 MB） | **3.07 MB** | 产品不用 BT 遥控/传输 | 3 MB 文件 + 2.7 MB RSS |
| DLNA（`dlna` 996,840 B） | **1.00 MB** | 不用 DLNA | 1 MB |
| Frame.io（`frameio` 47,720 B + **6,651,672 B BSS**） | 6.70 MB | 不用云上传 | 0–6.65 MB DRAM（BSS 惰性） |
| 推流三件套（`rtsp` 60,352 + `rtp` 138,120 + `rtmp` 31,320 + `librtmp` 109,960） | 0.34 MB | 不用 RTSP/RTMP | 0.34 MB + 唤醒 |
| QA/工厂工具（`strace` 654,248 + `openssl` 518,048 + `iperf` 158,864 + `libiperf` 127,968 + `less` 123,304 + `myftm` 117,472 + MTD/UBI/I2C/PCI/idevice 等） | **≈3.0 MB** | 不保留工厂模式 | 3 MB |

### 7.4 收益换算（把「省」落到四个指标）

| 指标 | 数值 | 说明 |
|---|---:|---|
| **DRAM（模块）** | **1,963,728 B = 1.87 MiB** | `mac80211` 957,984 + `cfg80211` 1,005,744（延后加载） |
| **DRAM（窗口）** | **14,024,704 B = 13.4 MiB** | `slram1` 32.4→19 MiB + `/memory` base 下移（205 §4.4） |
| **DRAM（rootfs 联动）** | **≈5 MB** | 若 rootfs1 从 19.2 MB 缩到 ≈14.2 MB，窗口还能再缩 5 MB |
| **DRAM 合计** | **≈20.3 MiB** | 1.87 + 13.4 + 5.0；占 Linux 131.5 MiB 的 15.4% |
| **flash** | **0** | 不回收；`program` 仍写 46,923,776 B |
| **CPU** | **≈0** | 死代码不执行；Linux 空闲 0.48% |
| **启动时间** | **≈0.5–1.5 s**（◇ 估计） | 少 10 个进程 fork/exec + 少 2 个模块解压；需真机测 |
| **攻击面** | 12–25 个 0666 节点 → 0600；删 `scullp` 路径；root 服务减少 | 204/208/139 |

> **必须说清楚**：这台机器 **8 GiB 物理内存只用 6%**，Linux 自己还有 65 MiB 空闲。
> 所以「省 20 MiB DRAM」**不是需求，是布局卫生**；真正值钱的是「少 12–25 个 0666 节点、少 5 MB 死库、少 3 代脚本」。

### 7.5 删除的技术前提（顺序不能反）

1. **恢复通道**：U-Boot 的 SD 救援（AGENTS.md 第 10 条）——没有它，写 `program` 是单程票。
2. **细粒度更新或整包写入**：删 rootfs 要重写 `program`（46,923,776 B）；除非 204 第 14 项「只写子镜像」被验证。
3. **模拟器回归**：7/7 启动到首屏 + 截图 0 像素差（209 口径）。
4. **真机 A/B**：UART 日志 + 可回滚（SD 救援）。

---

## ⑧ 重构路线图（分阶段）

> 排序原则：**先「不写 flash」的，再「只写独立区」的，最后才「重写 `program`/`compress_pr`」的。**
> 工期是「1 个熟练逆向/嵌入式工程师」的现实值，给区间不给点估计。

### 阶段 0：测量基线 + 恢复通道（2–4 周）

| 任务 | 产出 | 判据 |
|---|---|---|
| 测零售开机到首屏 | 秒表/UART 日志 | 有数（当前 ○） |
| 测 Linux CPU/内存/唤醒 | `/proc/stat`、`/proc/interrupts`、`perf` | 基线表 |
| **测 IPC**：msg/s、每通道延迟、队列深度 | 驱动 tracepoint 或 `sched_switch` | 有数（当前 ○） |
| **造恢复通道**：U-Boot `bootdelay`/`distro_bootcmd`/SD 救援 | SD 卡可启动的 U-Boot | **拔 NAND 也能从 SD 起** |
| 模拟器回归矩阵 | 一键 base+N 变体 | 7/7 启动 + 截图 0 差 |

**退出条件 G0**：SD 救援在模拟器 + 真机只读验证通过。**不通过就停在这里，不要写任何 flash。**

### 阶段 1：删死重 + 内存布局（4–6 周）

| 任务 | 改哪 | 收益 | 风险 |
|---|---|---|---|
| 删 49 个无调用者 `.ko`（2.31 MB）+ 重复 `usb_f_*`（0.26 MB） | rootfs1 | 少 2.57 MB | 低 |
| 删 `image7`/重复 eep | `program` | 少 0.45 MB | 中 |
| 删 `mac80211` 一行 | rootfs0 `wlan_setting` | 958 KB DRAM | 低（需验 Wi-Fi） |
| `cfg80211` 延后 | 同上 | 1.0 MB DRAM | 低 |
| `slram1` 32.4→19 MiB + `/memory` 下移 | DTB | +13.4 MiB | 中（模拟器可验） |
| 12–25 个 0666 → 0600；非 P2 路径不加载 `scullp` | rootfs0 `/dev` + init | 安全 | 中 |

**退出条件 G1**：模拟器 7/7 启动 + 首屏截图 0 像素差；`free` 多 13.4 MiB；Wi-Fi/USB 功能回归通过。

### 阶段 2：统一 Linux 用户态（6–10 周）

| 任务 | 改哪 | 收益 |
|---|---|---|
| 删无人使用的库（5.11 MB：`libxml2` 1.42 / `libpcrecpp` 1.32 / `libfcgi++` 1.31 / OpenSSL engines 0.25 / `libnl` 0.19 / lighttpd 模块 0.39 / `libpng` 0.18 / `libplist++` 0.06） | rootfs1 | 5.11 MB |
| busybox `udhcpc` 替换 `dhclient`；删 `dhcpd`/BIND | rootfs1 | 3.42 MB |
| 删 3 代 Wi-Fi 死脚本 + 死 `ifup`/`rcS` | rootfs0 | 少维护面 |
| `net` 按需 fork（流媒体/Frame.io/DLNA/BT 不默认起） | rootfs1 `net`/脚本 | 启动快 ~1 s、少唤醒 |
| 合并 rootfs（若窗口允许） | `program` #5/#6 | 少 540 symlink |
| 一个 HTTP server（lighttpd）+ 一个 handler（cam.fcgi/psm） | 用户态 | 少一个端口/进程 |

**退出条件 G2**：启动到首屏 ≤ 基线；所有服务功能回归；内存/进程数达标。

### 阶段 3：IPC 观测 + 优化（8–12 周）

| 任务 | 改哪 | 收益 | 风险 |
|---|---|---|---|
| tracepoint/计数器 | 驱动 | 可观测 | 🟢 |
| poll+read | `libiefwcpu` | 少 1 syscall/消息 | 🟢 |
| 批量发送（1 SGI / N 消息） | 驱动 | SGI 降 N 倍 | 🟡 |
| 载荷 128→512 B | 驱动/库 | 少 round-trip | 🟡 |
| 减空转通道（48→N） | `compress_pr` | 省栈 | 🔴 |
| 视频零拷贝 | `psm` | 少一次 memcpy | 🟠 |

**退出条件 G3**：合成基准上延迟/吞吐改善 ≥20%，且无回归；否则回滚。

### 阶段 4：去 Linux（不推荐，30–60 人月）

- 只在「产品砍掉 Wi-Fi/USB/推流/PTP」时立项。
- 否则不做（理由见 ③）。

### 阶段 5：全量重写 `compress_pr`（不做，125–500 人年）

- 55,000–63,000 个函数、位置相关、无源码、无链接脚本、无恢复通道。
- 局部「重编译替换」不成立（`ADRP` 绝对地址）；只能 code cave + `b`/`bl`。

### 路线图总表

| 阶段 | 工期 | 写入目标 | 风险 | 收益 | 闸门 |
|---|---:|---|---|---|---|
| 0 测量+恢复 | 2–4 周 | 无（U-Boot 只读验证） | 🟢 | 有恢复通道 | G0 |
| 1 删死重+布局 | 4–6 周 | `program` | 🟡 | 安全 + 13.4 MiB + 3.0 MB 死重 | G1 |
| 2 统一用户态 | 6–10 周 | `program` | 🟡 | 少 8.5 MB、启动快 | G2 |
| 3 IPC | 8–12 周 | 内核模块/用户态 | 🟠 | 可观测/延迟 | G3 |
| 4 去 Linux | 30–60 人月 | 全部 | 🔴 | 省 1 核/160 MiB（不需要） | 不立项 |
| 5 重写 | 125–500 人年 | — | 🔴 | 无 | 不做 |

---

## ⑨ 诚实评估（哪些不现实）

### 9.1 不现实的（明确说「不」）

1. **「干掉 Linux」不现实。**
   不是 CPU/内存不够，而是 **Wi-Fi 驱动无源码**（7.2 MB、5,350 函数、`cfg80211` ABI）、**RTOS 没有 TCP/IP**（已解包的两个镜像 0 命中）、**RTOS 没有 USB 栈**（只有 PD/供电）。
   即使花 30–60 人月补上 TCP/IP/USB，Wi-Fi 仍然补不上。
2. **「最小化 Linux」不划算。**
   能搬的只有 `nws` + `linuxutil` ≈25 KB；`psm`/`dfs`/Wi-Fi/USB 全搬不动。
   搬过去要动 `compress_pr`，风险 >> 收益。
3. **「删无用」的收益被高估。**
   flash 不回收、CPU ≈0、DRAM 不缺（8 GiB 只用 6%）。
   真正值钱的是安全面/维护面/启动时间，不是性能。
4. **「统一协议栈」只能在「新代码/新功能」上做。**
   已编译的 `psm`/`rtsp`/`rtmp`/`link`/`dfs` 是闭源 ELF，不能「抽公共库/合并进程」；只能删、换开源件、或重写。
5. **「重构整个项目」不可能。**
   `compress_pr` 55,000–63,000 函数、位置相关、无源码；全量重写 125–500 人年；局部替换不成立（`ADRP` 绝对地址）；没有恢复通道。
6. **「HJ Shell 是屎山」是误判。**
   它 8,896 B 代码、16 KB 栈、CPU 0、无入口；删它省 26 KB、风险是砖。真正的屎山是 6 种 IPC / 2 套 FAT / 3 代 Wi-Fi 脚本 / 20 个机型的死代码。
7. **「改 4 核/提频率」不是重构。**
   4 核是抢 RTOS 的核，收益未知、风险极高；频率在 `loader1` 里，改=永久砖。

### 9.2 现实的（可以做，且有确定收益）

| 事 | 收益 | 风险 | 前提 |
|---|---|---|---|
| 造恢复通道（U-Boot/SD） | 把「无恢复」变「有恢复」 | 🟢 | 1–3 人周 |
| 删 11.6 MB 死重 | 安全 + 维护 + 启动 | 🟡 | 写 `program` |
| 缩 `slram1` 窗口 | +13.4 MiB（联动 +18） | 🟡 | 写 DTB/`program` |
| 0666→0600、去 `scullp` 默认路径 | 安全 | 🟡 | 写 `program` |
| busybox 替换 dhclient、删 BIND | 3.42 MB | 🟡 | rootfs 重建 |
| IPC tracepoint + poll+read | 可观测、少 1 syscall | 🟢/🟡 | 驱动/用户态 |
| Linux 侧可复现构建 | 能改内核/U-Boot | 🟢 | GPL 源在盘上 |
| RTOS 二进制手术（单功能） | 加功能/修 bug | 🔴 | 模拟器 + 恢复通道 |

### 9.3 什么会改变结论

| 变量 | 如果成立 | 结论会怎么变 |
|---|---|---|
| 拿到 QCA `qcacld` 源码 / 换 FullMAC 固件接口 | Wi-Fi 可移植（12–24 人月） | 「去 Linux」从不可行变成「30–60 人月」，仍不推荐 |
| 恢复通道验证成功（SD 救援） | 可回滚 | 所有 `program`/`compress_pr` 写入从「单程票」变「可试错」 |
| 产品决定砍掉 Wi-Fi/USB/推流 | 需求变了 | 「去 Linux」可立项（主要成本是 `psm` 重写，12–24 人月） |
| 真机 IPC trace 显示 ms 级延迟/丢消息 | IPC 真是瓶颈 | 阶段 3 从「可观测」升级为「必须做」 |
| 细粒度更新验证成功（204 #14） | 只写 26 KB DTB / 3.5 MB rootfs | 阶段 1/2 风险降一个量级 |

### 9.4 最大的风险

1. **没有恢复通道**：写坏 `program`/`compress_pr` = 砖；服务模式只能读 + 写易失 RAM；U-Boot `bootdelay=-2`；唯一物理口 `0xE700070` 在 Linux DTB 里 disabled。
2. **模拟器不建模 sensor/ISP/IPC 负载**：7/7 启动只能证明「启动路径对」，不能证明「满载对」。
3. **闭源二进制**：`psm`/`dfs`/`sdd`/`iefwcpuiccdrv` 无源码；改它们只能反汇编/二进制 patch。
4. **位置相关代码**：`compress_pr` 的 `ADRP` 把绝对地址烧进指令；局部重编译替换不成立。
5. **「删了但没回收」的错觉**：flash 账最容易算错；本文反复强调「不回收」。

### 9.5 最终建议（给决策者）

```
① 不要立项「去 Linux」。它对 S5M2X 不成立；对「砍掉网络/USB 的新产品」才成立。
② 先造恢复通道（U-Boot/SD）。这是唯一能把「砖级风险」降下来的动作。
③ 再做「删死重 + 缩窗口 + 收权限」：一次 program 写入，换 11.6 MB 死重、13.4 MiB、12–25 个 0666 节点。
④ 然后做「统一 Linux 用户态」：busybox 替 dhclient、删 libxml2/pcrecpp/fcgi++、删三代 Wi-Fi 脚本。
⑤ IPC 只做「可观测 + 收敛到一条路」，不做「为性能而优化」——因为没有基线。
⑥ 永远不要「全量重写 compress_pr」。
```

> **一句话**：这台相机的双 OS 分工是对的；要重构的不是「Linux」，是**胶水层和死重**。
> 「干掉 Linux」是把一个 30–60 人月、换不来性能、还会丢功能的方案，包装成「重构」；真正的重构是**把该删的删掉、该统一的统一、该测量的测量**。

---

## 附录 A · 本轮产物

目录：`work\refactor2\`

| 文件 | 说明 |
|---|---|
| `scan_linux_procs.py` | 18 个 Linux 进程 ELF 扫描：节大小/DT_NEEDED/未定义符号/设备节点/能力标签 |
| `linux_procs.csv` / `linux_procs.md` / `linux_procs_undef.json` | 扫描结果（18 行 + 符号表） |
| `cap_matrix.py` | 进程能力矩阵（socket/mq/shm/fork/TLS/XML/JSON…） |
| `elf_deps.py` / `elf_needed.csv` | rootfs1 全部 440 个 ELF 的依赖图 |
| `orphan_libs.py` / `orphan_libs2.py` | 按 SONAME 找「无消费者」的库（`libxml2`/`libpcrecpp`/`libfcgi++`…） |
| `rootfs_size.py` | rootfs0/1 文件数/总大小/Top30 |
| `dis_libiefwcpu.py` / `dump_plt.py` / `dump_lib_strings.py` | `libiefwcpu.so` 反汇编：ioctl 号、ICC/ICSM API、PLT 符号 |
| `hj_shell.py` / `hj_shell2.py` / `hj_table.py` / `hj_strings.py` / `hj_cmdtable.py` / `hj_start.py` / `hj_callers.py` | HJ Shell 地址/命令表/任务表/调用点分析 |
| `rtos_capability_scan.py` | RTOS/compress_pr 的 socket/TCP/FS/USB/console 字符串统计 |
| `xref_scan.py` / `xref_scan2.py` | ADRP+ADD / ADRP+LDR 交叉引用扫描器 |
| `check_adrp.py` | ADRP 解码器校准 |

**关键输出（可复核）**：
- `orphan_libs2.py` 输出 `libxml2.so.2` / `libpcrecpp.so.0` / `libfcgi++.so.0` 全树 0 引用。
- `hj_callers.py` 输出 `hj_printf @0x11D12F490` 有 **1,975 个调用点**，`TEST CONSOLE @0x11D12EE70` 0 个，`rec_test_main @0x11D2853A0` 0 个。
- `rtos_capability_scan.py` 输出 `rtos`/`compress_pr` 的 `socket` 0 命中。

---

## 附录 B · 地址/数字速查

### B.1 地址

```
RTOS 镜像            PA 0x4_0F926000 / VA 0x1_0F926000（1,726,976 B）
compress_pr 应用      VA 0x1_1CA36000（36,160,000 B）
HJ Shell 主函数       0x6FDD50（VA 0x11D133D50）
HJ Shell 任务         TSK1119（静态 ID 0x77=119），TCB 0x117D91440
HJ Shell 入口指针表   0x76BD78（值 0x11D133D50）
HJ Shell 创建点       0x7647EC（应用 init 0x75E330）
HJ Shell 代码范围     0x6FDD50–0x6FF010（8,896 B）
HJ Shell 命令表       0x1D61940（15 条 × 0x18）
hj_printf            0x6F9490（VA 0x11D12F490），1,975 调用点
console vtable       0x1D61798
stdin/输出/标志       0x116BB8778 / 0x116BB8810 / 0x116BB8808
TEST CONSOLE         0x6FEE70（零引用）
rec_test_main        0x8553A0（零引用）
rec_test DTQ         113（0x71）/ 114（0x72）
ICC 设备              /dev/icc0..6（major 123，7 个 cdev）
ICC ring              PA 0x400100000（0x2000）
ICC 消息              {u16 chan, u16 pad, u32 len, payload ≤128}
ICSM ioctl            0x40085D03 / 0xC0205D01
ICC ioctl             0x5C01（读）/ 0x5C02（写）
SGI                   INTID 15
IPC desc/buf/sync     PA 0x4_AC00_0000 / 0x4_AC10_0000 / 0x4_AC1C_0000
audio / video         PA 0x4_ACF0_8000（1.5 MiB）/ 0x4_C27E_0000（180 MiB）
rootfs0 / rootfs1     3,497,984 B / 19,226,624 B
program               46,923,776 B
```

### B.2 数字

```
Linux：1 核 / 160 MiB 窗口 / MemTotal 131.5 MiB / 空闲 66 MiB / CPU 0.48% / RSS 18.0 MiB
RTOS：508 TCB / 310 TSK / 198 命名任务 / 48 IPCU 任务 / IPCU 栈 864 KiB
IPCU：7 个 Linux 节点 ↔ 48 个 RTOS 任务
rootfs1：465 文件 / 44.77 MiB 解包 / 19.23 MiB squashfs / 440 ELF / 209 库
死重：≈11.56 MB（库 5.11 + DHCP 3.42 + ko 2.57 + 数据 0.45）
DRAM 可回收：1.87 MiB（模块）+ 13.4 MiB（窗口）+ ≈5 MB（rootfs 联动）≈ 20.3 MiB
flash 回收：0
```

---

## 附录 C · 复现命令

```powershell
# 1) 进程 ELF 扫描（18 个）
python work\refactor2\scan_linux_procs.py

# 2) 能力矩阵
python work\refactor2\cap_matrix.py

# 3) 依赖图 + 孤儿库
python work\refactor2\elf_deps.py
python work\refactor2\orphan_libs2.py

# 4) rootfs 体量
python work\refactor2\rootfs_size.py

# 5) libiefwcpu 反汇编（ICC/ICSM）
python work\refactor2\dis_libiefwcpu.py
python work\refactor2\dump_plt.py

# 6) HJ Shell
python work\refactor2\hj_cmdtable.py
python work\refactor2\hj_callers.py
python work\refactor2\hj_start.py

# 7) RTOS 能力字符串
python work\refactor2\rtos_capability_scan.py

# 8) ADRP 解码器自检
python work\refactor2\check_adrp.py
```

> 环境：系统 Python 3.12 + `capstone 5.0.7` + `pyelftools`（`.venv` 里没有 `elftools`，要用系统 Python）。
> 所有输入来自已解包明文产物；不含密钥。

---

## 附录 D · 未决清单（○）

1. **TSK1119 在零售机是否启动**：镜像内无 `tk_sta_tsk` 调用点；本轮检索模拟器 UART 未见横幅；需要真机 TCB 状态或 UART。
2. **RTOS 的 FAT/DFS 是否真的被使用**：`DFS_API.c`/`dfs_task.c`/`fse_direntcache.c` 存在，但主媒体路径在 Linux；需要 `DFS_*` 调用点/运行期确认。
3. **真机 IPC 消息率/延迟**：模拟器 `iccdrv` 只触发 3 次；无 trace。
4. **7 个 ICC 节点 ↔ 48 个 IPCU 任务的实际映射**：哪些通道被打开、哪些空转。
5. **`psm` 的 4–5 种 IPC 各自用在哪些路径**：需要运行期 `strace`/`ltrace` 或源码。
6. **零售开机时间**：未测；模拟器 38.3 s 含 30 s `rootdelay`，不能当结论。
7. **`dhclient` 是否被运行期动态构造调用**：静态只被死脚本 `ifup` 引用；需运行期确认。
8. **postboot 模块（`0x11EE/0x11F7/0x11FC` 区）是否含网络代码**：未逐模块反汇编；但 Linux 用户态已有完整协议栈，RTOS 侧大概率没有。
9. **UART7 `0xE700070` 的物理测试点**：未拆机。
10. **细粒度更新（204 #14）是否成立**：未验证；成立则阶段 1/2 风险降一个量级。

---

*250 完。本文的所有「能/不能」都给了证据边界；没有把「推断」写成「实测」。*

