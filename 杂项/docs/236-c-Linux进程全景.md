# 236-c — Linux 进程全景：一个核、160 MiB、16 个守护进程

> 属于 [236 总览](236-相机完整工作原理框架.md)。
> **口径**：◆ = 模拟器 `/proc` 实测 / 本机静态可复核；◇ = 推断；○ = 未决。
> **一句话**：Linux 侧不是「相机主控」，而是 **网络/存储/文件服务器的协处理器**。它只拿到 1 个 A53 核 + 160 MiB 窗口，跑 16 个常驻用户进程，空闲时 CPU 0.48%、内存 66 MiB。

---

## 目录

- [① 它到底管什么](#-它到底管什么)
- [② 启动链：从 init 到 net](#-启动链从-init-到-net)
- [③ 16 个进程全表](#-16-个进程全表)
- [④ 逐进程详解](#-逐进程详解)
- [⑤ 内核线程与任务数](#-内核线程与任务数)
- [⑥ 进程间通信矩阵](#-进程间通信矩阵)
- [⑦ 内存账本](#-内存账本)
- [⑧ 进程树（ASCII）](#-进程树ascii)
- [⑨ 与 RTOS 的边界](#-与-rtos-的边界)
- [⑩ 未决清单](#-未决清单)

---

## ① 它到底管什么

### 1.1 硬件视角

| 项 | 值 | 证据 |
|---|---|---|
| CPU | 1× Cortex-A53（CPU3） | DTB `cpu@3 okay`，`nr_cpu=1` |
| 内存 | 160 MiB 窗口（`MemTotal` 131.5 MiB） | DTB `/memory`，`/proc/meminfo` |
| 内核 | Linux 4.19.124，`PREEMPT_NONE`，4 KiB 页，VA_BITS=39 | 内核配置 |
| 中断 | 只有 5 个源（iccdrv、arch_timer、ttyUSI0/1） | `/proc/interrupts` |
| 显示 | **无** DRM/KMS、无 `/dev/fb0`、无 `/dev/dri` | 配置 + 实测 |
| ISP/传感器 | **无** DTB 节点、无 V4L2 真实驱动 | DTB |
| 音频 | **无** ASoC/Codec 驱动 | 配置 |
| NPU/GPU | DTB disabled、无驱动/库 | DTB + rootfs |

### 1.2 职责清单

| 职责 | 实现 | 证据 |
|---|---|---|
| Wi-Fi/蓝牙协议栈 | QCA9377 `wlan.ko`（7.2 MB，SDIO）+ `bt` | rootfs |
| USB 网络 | `rndis_host.ko`、`ipheth.ko`、`usb0` 192.168.7.2 | rootfs/脚本 |
| HTTP/HTTPS | `lighttpd` + `cam.fcgi`（80/443） | rootfs |
| PTP/IP | `ptpip`（15740，TLS1.2） | rootfs |
| RTSP | `rtsp`（554） | rootfs |
| DLNA | `dlna`（1900/udp SSDP） | rootfs |
| 文件/媒体管理 | `psm`、`dfs`、exFAT/VFAT/NFS | rootfs |
| 相机设置/菜单 | `psm` + `/etc/menuxml/MC8223X_allmenu.xml`（455 KB） | rootfs |
| 固件升级 | `cam.fcgi` 的 `/firmware/send`、`psm` | rootfs |
| USB gadget | `usbd` + `ua` + `g_pvc_mass_storage` | rootfs |
| 块设备服务 | `dfs`（给 `ua` 提供扇区读写） | rootfs |
| 存储挂载 | `psm → libnfs → mount(2) → exfat` | rootfs |

### 1.3 它**不**做什么

- 不碰 ISP/传感器（DTB 里没有节点；`/dev/video*` 只可能来自 `vivid` 测试驱动）。
- 不碰 HDMI/显示（无 DRM/KMS；UI 在 RTOS 的 `DISP_*`/`HDMI`）。
- 不碰音频 Codec（无 ASoC；音频在 RTOS 的 `AUIN/AUOUT`）。
- 不直接录视频（编码在 RTOS 的 MCE/RCM；Linux 只写文件/发流）。
- 不做实时控制（CFS、`PREEMPT_NONE`、无 RT 进程）。

---

## ② 启动链：从 init 到 net

### 2.1 总链（◆ 205 §3.1）

```
/sbin/init（sysvinit 2.88）
  └─ /etc/inittab
       └─ fini::sysinit:/sbin/finit
            └─ finit
                 └─ /etc/init.d/rc.local
                      ├─ S02-mount
                      ├─ S03-modules
                      └─ S10-ifup
                           └─ ./nwa &
                                └─ nwa
                                     ├─ netstart
                                     │    ├─ mount /mnt/rfs2
                                     │    ├─ wlan_setting
                                     │    ├─ bt_setting
                                     │    └─ ./net &
                                     │         ├─ picm
                                     │         ├─ link
                                     │         ├─ psm
                                     │         ├─ lvdp
                                     │         ├─ nws
                                     │         ├─ bt
                                     │         ├─ rtp
                                     │         ├─ rtmp
                                     │         ├─ rtsp
                                     │         ├─ linuxutil
                                     │         └─ frameio
                                     ├─ mediastart → pvc_dfs_lock + dfs
                                     ├─ usbhostinit → uhadev + uha
                                     └─ usbdevicestart → scullp + dwc3 + gadget + usbd
```

### 2.2 时间戳（◆ 模拟器）

| 时间(s) | 事件 |
|---:|---|
| 32.08 | `/sbin/init` → sysvinit |
| 32.1 | runlevel 5 |
| 33.85 | `iefwcpuiccdrv` |
| 33.92 | `iefwcpuicsmdrv` |
| 34.06 | `pvc_eepromdrv` |
| 34.3 | `dfs process start` |
| 35.99 | `scullp` 分配 3 个 4 MiB 缓冲 |
| 36.0 | `NET process start` / fork |
| 38.29 | `uhadev` |
| ≈38.3 | `PSM bootup done` |

> 含 30 s `rootdelay`；扣除后用户态约 **6.2 s**。

### 2.3 为什么这么慢

- 16 个进程串行 `fork/exec`；
- 每个进程加载 glibc/共享库；
- `psm` 建 6 个 server socket + 多个 client socket，读 455 KB 菜单 XML；
- `scullp` 要 3×4 MiB 连续页；
- `cfg80211`（1.0 MB）+ `mac80211`（958 KB）无条件加载。

**没有一项是 CPU 算不过来。** 所以换更快的 CPU 不会让开机变快；只能减进程/延后模块。

---

## ③ 16 个进程全表

> `大小` = 可执行文件大小（◆ 205 数据）；`RSS` = 模拟器 `/proc/<pid>/status` 实测（◆ 209）；`私有数据` = `.data+.bss` 静态大小（◆ 205）。
> `通信` 一列：U = Unix socket，I = ipcufs，S = 共享内存，P = IPCU，N = 网络。

| # | 进程 | 大小(B) | RSS(kB) | 私有数据(B) | 启动者 | 职责 | 通信 |
|---:|---|---:|---:|---:|---|---|---|
| 1 | `psm` | 692,328 | 1,796 | 222,600 | `net` | 相机控制后端 / 服务编排 / 菜单 / PTP/HTTP 后端 | U I S P |
| 2 | `dfs` | 481,832 | ~250 | 78,280 | `nwa→mediastart` | 媒体/文件系统：SD 挂载、`sdd` 加载、扇区服务 | U I S |
| 3 | `link` | 220,976 | 688 | 11,240 | `net` | Wi-Fi/USB 网络链路管理 | U N |
| 4 | `rtp` | 138,120 | ~200 | 2,912 | `net` | RTP 流 | U N |
| 5 | `rtsp` | 60,352 | ~200 | 6,272 | `net` | RTSP server（554） | U N |
| 6 | `picm` | 64,496 | 1,572 | 23,016 | `net` | 图片管理/缩略图 | U I |
| 7 | `lvdp` | 72,576 | 1,416 | 25,488 | `net` | liveview 分发（HDMI/网络取景） | U S |
| 8 | `frameio` | 47,720 | **3,656** | **6,653,072** | `net` | Frame.io 云上传 | U N |
| 9 | `rtmp` | 31,320 | 1,840 | 5,424 | `net` | RTMP 直播推流 | U N |
| 10 | `nws` | 10,472 | ~300 | 984 | `net` | Web 服务辅助 / SET_CONFIG | U N |
| 11 | `linuxutil` | 14,600 | 1,152 | 1,512 | `net` | 杂项工具 | U |
| 12 | `nwa` | 18,912 | 1,380 | 2,160 | `S10-ifup` | 事件总线（插卡/插 USB/Wi-Fi） | U |
| 13 | `usbd` | 44,096 | ~300 | 8,128 | `nwa` | USB device 模式（PTP/存储） | U P |
| 14 | `uha` | 10,328 | ~200 | 976 | `nwa` | USB host（读卡器/U 盘） | U |
| 15 | `bt` | — | 2,676 | — | `net` | 蓝牙协议栈 | U N |
| 16 | `net` | — | — | — | `nwa` | 网络服务父进程，fork 10 个子进程 | U N |
| — | `init` | 180(kB) | 180 | — | 内核 | sysvinit | — |

**合计（用户进程）：18.0 MiB RSS**，其中 `frameio` 3.6 MiB 最大。

> `RSS` 列里带 `~` 的是 209 报告 156–380 kB 区间的中值近似；`psm/frameio/bt/...` 是精确读数值。

> 口径差异：205 报告统计 14 个「相机服务」，209 实测 16 个（含 `net`/`bt`）；`/proc` 共 48 个任务/60 个线程（含内核线程）。

---

## ④ 逐进程详解

### 4.1 `psm` — 相机控制后端（最重要的 Linux 进程）

- **大小** 692,328 B；RSS 1,796 kB；私有数据 222,600 B。
- **启动**：`net` 无条件 fork。
- **职责**：
  - 服务编排：ptpip/HTTP/RTSP 都通过它；
  - 相机控制：曝光/对焦/白平衡/录制/回放；
  - 菜单：读 `/etc/menuxml/MC8223X_allmenu.xml`（455 KB）；
  - 固件升级状态机；
  - 共享内存：`PsmEvt_LiveViewCopySharedMemory`、`Psm_SharedMemGet/Copy/CopyJpeg`；
  - liveview MJPEG 取景。
- **通信**：6 个 server socket + 多个 client socket（`/tmp/unix_sockstream_*`）；IPCU 消息；video 共享内存。
- **证据**：221 的 `SET_CONFIG` 就是 psm/nws 链路；136 §3.5.2 的 PSM 字符串。

### 4.2 `dfs` — 媒体/文件系统

- **大小** 481,832 B；私有数据 78,280 B。
- **启动**：`nwa → mediastart`，`modprobe pvc_dfs_lock` 后启动。
- **职责**：
  - 挂载/管理 SD 卡（exFAT）；
  - `modprobe sdd debug_log_addr=... debug_log_size=...`；
  - 打开 `/dev/sdd0`、`/dev/sdd1`，做裸扇区读写；
  - 给 `ua` 提供扇区服务（USB 读卡器模式）；
  - 44 字节 DIRECT_IO 魔数的用户态实现（`SDM_NVM_Read_Write`）。
- **通信**：`/tmp/unix_sockstream_dfs_th`、`/tmp/unix_sockstream_dfslib`；`/dev/sdd*`；IPCU。
- **风险**：DIRECT_IO 魔数 + `pvc_dfs_lock` 全局锁；见 137 §5。

### 4.3 `link` — 网络链路管理

- 大小 220,976 B；RSS 688 kB。
- Wi-Fi STA/AP、USB 网卡、手机共享（RNDIS/IPHETH）的链路状态机。
- 无网络时基本空转；停掉不影响拍照。

### 4.4 `rtp` / `rtsp` / `rtmp` — 流媒体三件套

| 进程 | 作用 | 端口/协议 | 停掉的影响 |
|---|---|---|---|
| `rtp` | RTP 流 | RTP/RTCP | 远程监看/推流没了；拍照不受影响 |
| `rtsp` | RTSP server | 554 | 远程取景没了 |
| `rtmp` | RTMP 推流 | RTMP | 直播没了 |

三者都通过 `psm`/`lvdp` 拿 liveview 帧，自己不碰 ISP。

### 4.5 `picm` — 图片管理

- 缩略图、回放索引、图片数据库。
- 停掉会影响回放/缩略图，不影响拍照写入。

### 4.6 `lvdp` — liveview 分发

- 把 RTOS 写进 video 共享区的帧分发给：
  - HDMI（通过 RTOS 的 DISP）；
  - 网络（MJPEG/RTSP）；
  - `psm` 的取景。
- 是「共享内存 → 网络」的搬运工。

### 4.7 `frameio` — Frame.io 云上传

- **47 KB 的程序，6.65 MB 的 `.bss`**——全机最大的单笔静态分配（Linux RAM 的 4.2%）。
- 实际 RSS 3.6 MiB，说明开机后就触碰了一大半（◆ 209）。
- 如果不用 Frame.io，这是唯一值得为「省内存」去动的进程（最多 6.65 MiB，但 BSS 惰性，实际 0–6.65）。

### 4.8 `nws` — Web 服务辅助 / 启动配置

- **221 的 `SET_CONFIG` 就是它发的**：把 RTC/机型/媒体/网络/时钟设置打包给 RTOS。
- 字段：Year/Month/Day/Hour/Min/Sec、ModelInfo、MediaKind、UseLan、UseWifi、Destination、SoftVersion、ClockSetting。
- `ClockSetting: 0` → RTOS 显示首设向导。

### 4.9 `nwa` — 事件总线

- 监听：插卡、插 USB、Wi-Fi 开关、按键。
- 拉起 `dfs`、`uha`、`usbd`。
- 是 Linux 用户态的「init 第二层」。

### 4.10 `usbd` / `uha` — USB 双角色

| 进程 | 角色 | 依赖 | 作用 |
|---|---|---|---|
| `usbd` | device | `g_pvc_mass_storage`、`f_fs`、`usb_mem` | 相机当 U 盘/PTP/MTP 设备 |
| `uha` | host | `uhadev`、`xhci-plat-hcd` | 相机接 U 盘/SSD/网卡/手机 |

`uha` 的特别之处：**USB 设备协议解析在用户态**。内核只负责发 URB，`uha` 决定读什么、写什么。

### 4.11 `bt` — 蓝牙

- QCA9377 的 BT 部分（H4 UART）。
- 负责蓝牙遥控/传输（如果产品启用）。

### 4.12 `linuxutil` — 杂项

- 厂商工具集合：看门狗喂狗、LED、温度读取、工厂测试入口（◇）。
- 具体职责没有符号，只能从字符串/调用推断。

### 4.13 `net` — 网络服务父进程

- 本身不做业务，只 `fork/exec` 10 个子进程。
- 它退出会导致所有子进程被 `init` 收养（或一起退出，取决于实现）。

---

## ⑤ 内核线程与任务数

### 5.1 实测规模

| 项 | 值 | 证据 |
|---|---:|---|
| `/proc` 任务总数 | **48** | ◆ 209 |
| 线程总数 | **60** | ◆ 209 |
| 用户进程 | 16 | ◆ 209 |
| 内核线程 | 约 32 | 48 − 16 |
| 上下文切换 | 59 次/秒 | ◆ 209 |

### 5.2 典型内核线程（◇，4.19 标准）

| 线程 | 作用 |
|---|---|
| `kthreadd` | 内核线程之父 |
| `kworker/0:*` | 工作队列（块层、USB、MMC、网络） |
| `ksoftirqd/0` | 软中断 |
| `rcu_sched` / `rcu_bh` | RCU |
| `kswapd0` | 内存回收 |
| `kcompactd0` | 内存压缩 |
| `irq/4-iccdrv` | IPCU 中断线程 |
| `irq/10-ttyUSI0` / `irq/12-ttyUSI1` | 串口 |
| `mmcqd/0` | MMC 队列（Wi-Fi SDIO） |
| `jbd2/*` | ext4 日志（如果挂 ext4） |
| `kblockd` | 块层 |
| `watchdogd` | 看门狗（如果有） |

> 具体名单没有在模拟器里逐行 dump（○）；上表是 4.19 + 本机驱动组合的标准集合。

### 5.3 为什么内核线程这么少

- 单核、无网络风暴、无磁盘阵列；
- 大部分驱动是轮询/中断 + 工作队列；
- 没有 KVM/XDP/eBPF 等重后台；
- 所以 32 个内核线程足够。

---

## ⑥ 进程间通信矩阵

### 6.1 Unix socket（用户态）

```
/tmp/unix_sockstream_nwa          nwa ↔ psm/dfs
/tmp/unix_sockstream_psm_cgi      cam.fcgi → psm
/tmp/unix_sockstream_psm_fugu     psm 内部
/tmp/unix_sockstream_psm_rtp      psm → rtp
/tmp/unix_sockstream_dfs_th       dfs 线程
/tmp/unix_sockstream_dfslib       DFSLib 客户端
/tmp/unix_sockstream_ptpip        psm ↔ ptpip
```

- 全部 `root:root`，普通进程无法 connect——这是一层**隐式权限边界**（◆ 136 §3.5.4）。

### 6.2 内核态通道

| 通道 | 设备/接口 | 方向 | 用途 |
|---|---|---|---|
| IPCU 邮箱 | `/dev/snrtos*`（默认 disabled）/ `ipcufs` 内部 | 双向 | 控制面消息 |
| `ipcufs` | 挂载点（默认不挂） | 双向 | 把 RTOS 文件服务包装成 VFS |
| 共享内存 | `shared_commem` → `shared_mem_get_mem()` | 双向 | buf/sync/video/audio |
| `iefwcpuiccdrv` | `/dev/icc`（major 123） | 双向 | Linux↔RTOS 消息 |
| `iefwcpuicsmdrv` | `/dev/icsm`（major 124） | 双向 | 共享内存块分配 |
| `pvc_eepromdrv` | `libpvc_eeprom.so` | 双向 | EEPROM |
| `scullp` | `/dev/scullp0`（0666） | 双向 | 任意物理内存读写 |
| `/dev/exmem` | `mmap` | 双向 | 物理内存映射 |
| `/dev/mem` | `mmap` | 双向 | 物理内存（无 STRICT_DEVMEM） |

### 6.3 共享内存四区

| 区 | 地址 | 大小 | 谁写 | 谁读 |
|---|---|---:|---|---|
| buf | `0x4_AC10_0000` | 768 KiB | RTOS/Linux | 双向 |
| sync | `0x4_AC1C_0000` | 96 B | 双向 | 双向 |
| video | `0x4_C27E_0000` | 180 MiB | RTOS（帧/码流） | Linux（psm/lvdp） |
| audio | `0x4_ACF0_8000` | 1.5 MiB | RTOS | Linux |

**零拷贝：** `psm` 不读设备节点，直接 `memcpy` video 共享区（`PsmEvt_LiveViewCopySharedMemory`）。这是「RTOS 出帧、Linux 分发」的核心。

---

## ⑦ 内存账本

### 7.1 `/proc/meminfo`（◆ 209，空闲取景态）

| 项 | kB | MiB | 说明 |
|---|---:|---:|---|
| MemTotal | 134,696 | **131.5** | 160 MB 扣掉内核保留/CMA |
| MemFree | 67,280 | **65.7** | 真正空闲（含未分配 CMA 15.75） |
| MemAvailable | 89,712 | 87.6 | 可回收后可用 |
| Buffers | 6,740 | 6.6 | 块设备缓冲（squashfs） |
| Cached | 13,900 | 13.6 | page cache |
| Slab | 16,756 | **16.4** | 内核 slab |
| AnonPages | 4,708 | **4.6** | 所有用户进程匿名内存 |
| KernelStack | 960 | 0.94 | 48 个任务的内核栈 |
| PageTables | 456 | 0.45 | 页表 |
| CmaTotal/Free | 16,384/16,128 | 16.0/15.75 | CMA 只用了 256 KB |
| Committed_AS | 106,988 | 104.5 | 虚拟承诺 |

**读法：**

- 实际占用 ≈ **66 MiB / 131.5 MiB（50%）**，空闲 65.7 MiB。
- 用户进程真正碰过的内存只有 **4.6 MiB**（AnonPages）。
- 大头是 **slab 16.4 + page cache 13.6 + buffers 6.6 ≈ 36.6 MiB**（可部分回收）。
- **CMA 16 MiB 几乎没动** → Linux 侧没有视频/相机 DMA 大缓冲；图像缓冲都在 RTOS 的 180 MiB video 区。

### 7.2 进程 RSS

| 进程 | RSS(kB) | 占用户 RSS |
|---|---:|---:|
| `frameio` | 3,656 | 20% |
| `bt` | 2,676 | 15% |
| `rtmp` | 1,840 | 10% |
| `psm` | 1,796 | 10% |
| `picm` | 1,572 | 9% |
| `lvdp` | 1,416 | 8% |
| `nwa` | 1,380 | 8% |
| `linuxutil` | 1,152 | 6% |
| `link` | 688 | 4% |
| 其余 | 156–380 | — |
| **合计** | **≈18,000** | 100% |

> 18 MiB 只占 Linux RAM 的 14%；代码页是 page cache，可回收。

### 7.3 可回收

| 项 | 大小 | 怎么回收 |
|---|---:|---|
| `frameio` BSS | 0–6.65 MiB | 停进程 / 改 `net` |
| `mac80211` | 958 KB | 删 `wlan_setting` 一行 |
| `cfg80211` | 1.0 MB | 延后到真正开 Wi-Fi |
| page cache/buffers | ~20 MiB | 内存压力时自动回收 |
| **实收** | **≈1.87 MiB（模块）+ 0–6.65 MiB（frameio）** | — |

---

## ⑧ 进程树（ASCII）

```
init(1)
└─ finit
     └─ nwa
          ├─ net
          │   ├─ picm
          │   ├─ link
          │   ├─ psm
          │   │   ├─ (unix sockets)
          │   │   └─ (IPCU/共享内存)
          │   ├─ lvdp
          │   ├─ nws
          │   ├─ bt
          │   ├─ rtp
          │   ├─ rtmp
          │   ├─ rtsp
          │   ├─ linuxutil
          │   └─ frameio
          ├─ dfs
          ├─ uha
          └─ usbd
```

**权限边界：**

- `init`/`finit`/`nwa` 是 root；
- `psm`/`dfs`/`usbd` 是 root（要访问设备/IPCU）；
- 网络服务（rtsp/rtmp/frameio）可能降权（◇，未确认）；
- 所有 Unix socket 都是 root:root，普通进程连不上。

---

## ⑨ 与 RTOS 的边界

### 9.1 数据面

```
RTOS 出帧 → video 共享区 → psm/lvdp memcpy → 网络/HDMI
RTOS 编码 → video 共享区 → psm 封装 → dfs → SD
Linux 读文件 → ipcufs → IPCU → RTOS 文件服务
```

### 9.2 控制面

```
Linux psm → /dev/icc 或 ipcufs → IPCU 门铃 → RTOS IPCUS/R 任务
RTOS 事件 → IPCU → Linux iccdrv 中断 → psm
```

### 9.3 时间面

- Linux 的时钟/定时器是 `arch_timer` 62.5 MHz；
- RTOS 用 `CNTFRQ_EL0 = 24 MHz`（loader1 设置）；
- 两边通过 IPCU 消息交换时间戳；`nws` 的 `SET_CONFIG` 是第一次对时。

### 9.4 故障面

- Linux 崩溃/重启，取景还能活着（RTOS 独立）；
- RTOS 崩溃，Linux 还在，但相机功能全失；
- 两者共享内存，没有 IOMMU；Linux 的野指针可以写坏 RTOS（◇ 安全边界）。

---

## ⑩ 未决清单

1. **每个进程的精确权限/uid**：没有在模拟器里逐进程 dump `status`（○）。
2. **`linuxutil` 的具体职责**：只有字符串，没有符号（○）。
3. **`bt` 是否真的启用**：QCA9377 BT 需要固件/配置；模拟器里只看到进程在跑（◇）。
4. **`frameio` 的 6.65 MB BSS 是否全触碰**：RSS 3.6 MB，说明触碰了一大半，但剩余是否会用未知（◇）。
5. **内核线程完整名单**：没有逐行 dump（○）。
6. **psm 与 RTOS 的消息格式**：IPCU 消息结构没有符号级还原（○）。
7. **`ipcufs` 默认是否挂载**：DTB enabled，但 rootfs 里没有 `mount -t ipcufs`；只在 probe 时占 IPCU unit0 mb6/7（◆ 137 §8.1）。
8. **`scullp` 的 `/dev/scullp0` 权限**：报告说 0666，但没在真机确认（○）。

---

## 附录 A · 进程相关地址/文件

```
psm                    /usr/pvc/bin/psm
dfs                    /usr/pvc/bin/dfs
net                    /usr/pvc/bin/net
nwa                    /usr/pvc/bin/nwa
usbd / uha             /usr/pvc/bin/
菜单 XML               /etc/menuxml/MC8223X_allmenu.xml（455 KB）
Unix socket 目录       /tmp/unix_sockstream_*
ipcufs 挂载参数        mount -t ipcufs -o fs=N
共享内存描述块         PA 0x4_AC00_0000
video 共享区           PA 0x4_C27E_0000（180 MiB）
```

## 附录 B · 实测日志

| 文件 | 内容 |
|---|---|
| `work\hwload\209_meas.log` | meminfo/stat/interrupts/vmstat/mount |
| `work\hwload\209_meas2.log` | loadavg / 每进程 RSS/CPU / 中断双采样 |
| `work\hwload\209_derived.json` | 解析后的进程/RSS/中断数据 |
| `work\hwload\209_uart0.log` | 完整启动日志 |

---

*236-c 完。往下读：[236-d CPU 与内存分配](236-d-CPU与内存分配.md)。*
