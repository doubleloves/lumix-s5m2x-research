# 07-linux-debug · WF15/WF17 深度补充：Linux 启动链、ICC 内核面、服务模式协议、UART 与安全姿态

> 对象：LUMIX DC-S5M2X（MC8223X）**V2.7**｜域：Linux 用户态调试 + 服务模式/调试面｜日期：2026-12-13
> 性质：**纯离线静态/既有工件分析**。本轮未连接相机、未启动 QEMU、未联网、未写 NAND、未改固件包。
> 数据行：`rows.csv` **96 行**（`LD-0001`–`LD-0096`；◆89 / ◇7，直证 92.7%）；
> 关系表：`relations.csv` 26 条「谁写→谁读→何时」；图谱：`graph.json`（WF15/WF17 各一张）。
> 工件：`evidence/e1…e5 + gen_rows.py`（全部可复跑，见 §8）。
> 口径：**◆** 本地工件字节/反汇编/脚本原文/已落盘实测直证｜**◇** 多源自洽强推断｜**○** 未验证。
> 分工与边界：USB 枚举/PTP 数据面属 06/08d 域，本域只写 **usbd 的进程/服务/调试面**；EL3 写桩逐条语义属 09l，本域只引用其调用面与预算；RTOS SVC 属 WF14。
> 合规：不含密钥、序列号、口令哈希、私钥/证书本体；身份文件只留字段摘要（`out_e1_identity_summary.csv`）。

---

## 0. 一句话结论（先看这 10 条）

1. **rootfs0 是"点火器"，不是应用盘**：3,497,984 B 的 squashfs 里只有 **238 个实体文件**，`/usr/pvc/bin` 仅 `nwa`(18,912 B) 与 `dfs`(481,832 B) 是实体，其余 38 项都是指向 `/mnt/rfs2` 的符号链接。这解释了启动链设计：S02/S03/S10 只能在 rfs2 挂载前跑 rootfs0 实体（◆ LD-0001/0003/0012）。
2. **启动链 = `sysvinit → inittab(fini::sysinit) → finit → rc.local → S02/S03/S10`**，原厂 S 脚本只有 3 个；`/etc/init.d` 里另外 46 个脚本全部由运行期进程按事件调用（◆ LD-0005/0009/0015）。
3. **`nwa` 是事件的唯一"执行器"**：它开 `/dev/icc1`+`/dev/icsm`，收 RTOS 事件 `0x5004` 后依次执行 `netstart → usbdevstart → usbhostinit`，回包 `0x5010/status=2`；内部两个执行器 `nwa_execute_shell`(0x401D38 fork+system+wait) 与 `nwa_execute_dev_stop`(0x401B08 pgrep+kill×11) 已逐指令解出（◆ LD-0016…0021）。
4. **`net` 子进程表 11 项、不是 10 项**：`.data:0x411070` 指针表逐项 = `picm, link, psm, lvdp, nws, bt, rtmp, rtp, rtsp, linuxutil, frameio`；循环上界 `cmp w19,#0xb`。443 旧文缺 `bt` —— 勘误（◆ LD-0024/0025，§6）。
5. **ICC 内核面全解到命令级**：`iccdrv_fops.unlocked_ioctl = .text+0x1944`，**只接受 0x5C01/0x5C02/0xC0085C03/0x5C04/0x5C05**，其余 `-ENOTTY`；⇒ nwa 直发的 **0x5C07 必然失败**（07-sw 未决项收口，◆ LD-0052/0053）。
6. **ICC 帧头/ring 的内核侧定案**：头 u16 = top2 CPU(0..3) + low unit(1..6)，长度在 +4；按 `MPIDR_EL1&3` 选 ring；ring 条目 **0x18 B**、状态字段 +0x10、基址 **PA 0x4_00100018**（◆ LD-0057）。
7. **服务模式 04DA:2370 的协议现在是"字段级"而不是"传闻级"**：`bcdUSB=0x210`、接口 **FF/A0/B0**、EP 0x01 bulk OUT 512 / **0x81 bulk IN** / 0x82 int IN 64；事务 = 两级 `0x40` control prepare + EP1 OUT 帧 + EP81 1 B 类型 + 整帧；opcode 0x9B/0x9C/0x5C/0x48/0x4A 的**逐字节布局与校验式**全部落表（◆ LD-0060…0069，§3）。
8. **"0x5C 页读/0x48 snap" 的预算可算**：0x5C=1 请求/1 KiB、0x9C=2 请求/半字、页地址必须 1 KiB 对齐；工具预算 420 请求/会话（≈430,080 B 页读）、0x48 cap 190 帧（760 B）；v4 EL3 桩 588 B = 294 半字/36 块 ≈18 s 安装（◆ LD-0070…0074）。
9. **UART 三件事要分开说**（§4）：① DTB 里 8 个 USIO，仅 `e700010`(serial0/ttyUSI0) 是 okay，`e700070`(serial1) disabled；② 原厂 **`console=null loglevel=0`** ⇒ 内核串口**默认静默**，ttyUSI0 只是注册的 serial0，不是 console（对 443 旧文"UART ttyUSI0=控制台"的勘误）；③ 驱动 `mlb_usio_uart_driver` 名字/号段/major 结构已解：driver_name `mlb-usio-uart`、dev_name `ttyUSI`、nr=4、major=0（运行时动态得 **246**，与 rootfs 静态节点 246:0/1 吻合）（◆ LD-0079…0085）。
10. **静态安全姿态是"无 SUID + root 空口令 + 39 个 0666 设备"**：两个 rootfs 全量 SUID/SGID=0；`/etc/shadow` root 口令字段为空；`/dev/icc*`、`/dev/scullp0`、`/dev/sdd*`、`/dev/usb_mem0` 等 39 个 0666；证书不预置私钥、由 `psm`+`make_cert_*` 运行期在 `/tmp` 生成（◆ LD-0087…0091）。

---

## 1. WF15 · 启动链（脚本级 + 进程级 + 失败分支）

### 1.1 两段 rootfs 的分工（先看这一张表，后面全由它决定）

| 项 | rootfs0（`program#5`） | rootfs1（`program#6` = `/mnt/rfs2`） |
|---|---|---|
| 大小 | 3,497,984 B（squashfs LZO） | 19,226,624 B（squashfs） |
| 载入 | slram0 PA `0x4_012A0000` | slram1 PA `0x4_016A0000` |
| inode | 986（238 实体文件 / 87 目录 / **540 符号链接** / **121 设备节点**） | 547（474 实体文件 / 73 目录，无符号链接、无设备节点） |
| 角色 | 点火器：init/finit/busybox 工具链、内核模块、`nwa`、`dfs`、nwa/dfs 所需 .so、全部 `/etc` 配置与 49 个 init.d 脚本 | 应用盘：`psm/ptpip/usbd/link/lvdp/nws/...`、`/usr/pvc/lib`、`lib/modules` 剩余 ko、firmware |

- ◆ 证据：`evidence/out_e1_inventory.json`（`unsquashfs -ll` 解析、逐 inode 类型/权限/uid/gid/majmin）、`out_e1_devperm.json`。
- ◆ rootfs0 `/usr/pvc/bin` 的两实体 + 38 链接：`nwa`、`dfs` 实体（owner uid 22），其余链接目标 `/mnt/rfs2/usr/pvc/bin/*`。
- ◆ 结论：**rfs2 未挂载时，`/bin/*` 的 coreutils/kmod/bash 等大部分是 rootfs0 内部相对符号链接链（最终实体在 rootfs0）**，而 `/usr/pvc/bin/*` 大多是悬空的；启动脚本必须只用前者。这也是 S02/S03/S10 能成立的原因。

### 1.2 inittab → finit（finit 行为逐段）

| 阶段 | 文件:行/VA | 行为 | 证据 |
|---|---|---|---|
| inittab | `rootfs0:/etc/inittab:1-6` | `id:5:initdefault:` + `fini::sysinit:/sbin/finit`（172 B，仅此两条有效） | `out_e1_scripts/etc_inittab`；R500 §1.4 |
| sysvinit | `/sbin/init.sysvinit` e_entry `0x402360`（file `0x2360`，36,248 B） | 读 inittab、建控制终端（`TIOCSCTTY`=0x540E） | E1/E2；09b §3 |
| finit | `/sbin/finit` e_entry `0x401038`（10,408 B） | VA `0x400ABC` setenv `UA_USE_OLD_P2_VERSION=1`；`0x400AF8–0x400B24` mount proc/sysfs/devpts/tmpfs/run/var/volatile/var/log；`0x400B28` fork 潜伏 shell；`0x400BB4` 读 `/etc/early-modules`；`0x400BE4` execv rc.local；`0x400C6C` `/dev/initctl`（magic `0x03091969`）；`0x400E80` reboot `0xCDEF0123` | R500 §1.4（objdump 逐段）；E1 文件实体 |
| 潜伏 shell | finit `0x400B28` | fork → dup2 `/dev/ttyUSI1` → setsid → TIOCSCTTY → `execl("/bin/sh")`；出厂 `serial1(e700070)=disabled` ⇒ 走不到（见 §4） | R500 §1.4；E4 `out_e4_uart.csv` |

### 1.3 S02/S03/S10：原厂唯一的 3 个 S 脚本

| 序 | 脚本 | 大小/sha256 | 动作（逐命令） | 失败分支 |
|---:|---|---|---|---|
| 1 | `S02-mount` | 1,262 B / `2f102b72…` | 第17行 `export PATH=/bin:/sbin:/usr/bin:/usr/sbin`（**不含 /usr/pvc/bin**）；`mount -t proc /proc`、`mount -t sysfs /sys`、`mount -a`、`mount -t tmpfs tmpfs /usr/pvc/etc`、`mkdir -p /usr/pvc/etc/network/run`、`mkdir -p /tmp/var`、`dmesg > /var/log/dmesg`、`touch /var/log/wtmp` | 全部 `2>/dev/null` 吞错；tmpfs 覆盖失败时后续写 `/usr/pvc/etc` 会落只读根（静默） |
| 2 | `S03-modules` | 1,107 B / `ebc8d44f…` | `load_from_file()` 逐行 `modprobe $module`（`/etc/modules` 两行 = `iefwcpuiccdrv`、`iefwcpuicsmdrv`），再扫 `/etc/modules.d`、`/etc/modules-load.d`（**目录不存在**） | 单模块失败继续；无 modprobe 检查 |
| 3 | `S10-ifup` | 135 B / `6023cc2a…` | `export LD_LIBRARY_PATH=/usr/pvc/lib`；`cd /usr/pvc/bin`；`./nwa&` | nwa 挂掉无人重启（见 §1.7） |

- ◆ 49 个 init.d 脚本全量清单 + sha256 + 首行：`out_e1_initd.csv`；逐命令解析（752 条有效命令、目标解析到 rootfs0/ rfs2/ missing 三类）：`out_e2_script_cmds.csv`。
- ◆ 解析统计：`rootfs0-real 453 / rfs2(挂载后) 123 / missing 176`（missing 多为 `$变量` 命令、MTK 工具、`start-stop-daemon` 等，见 §1.7）。
- ◆ 注意：`/etc/init.d/rcS`、`rc`、`mount` 这些 SysV 脚本存在但**不在启动路径**上——inittab 只调 finit，finit 直接 execv `rc.local`（R500 §1.4）。

### 1.4 nwa 事件总线（WF15 的控制面）

`nwa`（rootfs0 实体，e_entry `0x40198C`，18,912 B）是 RTOS→Linux 的事件执行器。本轮把它补到**调用点级**：

| 事实 | 地址/偏移 | 说明 | 证据 |
|---|---|---|---|
| 初始化 | `0x402F50` | `CPU_Icc_Open(0xFFFFC001)` → `/dev/icc1`；`0x402F60` `CPU_Icsm_Open(sp+0x228)` → `/dev/icsm` | objdump nwa；LD-0017 |
| 事件循环 | `0x401E90` 一带 | 读 512 B 事件到 `sp+0x180`，`ldr w20,[sp+0x180]` 后 switch | R500 §1.6 |
| 事件 `0x5004` | `0x402028–0x4020B8` | `NETUTIL_SetModelConfig` →（false 仅 warning，`0x4022B8` 继续）→ `netstart`@`0x402040` → `usbdevstart`@`0x402050` → `usbhostinit`@`0x40206C` → 回包 `{u32 0x5010; u32 2}`@`0x402094` | LD-0018/0019 |
| 执行器 A | `0x401D38` | `nwa_execute_shell(cmd)`：fork → 子进程关 ICC fd → `system(cmd)` → `exit(1)`；父 `wait()`（同步） | LD-0019 |
| 执行器 B | `0x401B08` | `nwa_execute_dev_stop(name)`：`sprintf("pgrep \\b%s\\b")`+`popen(...,"r")`+`strtol` → `kill(pid,15)` → `usleep(300000)`，最多 **11** 轮（≈3.3 s） | LD-0020 |
| 脚本调用点 | 20 处 | `netstart`@0x402040、`usbdevstart`@0x402050、`usbhostinit`@0x40206C、`mediastart`@0x402014（`x27+0x690`）、`usbhostterm`@0x402304、`/usr/pvc/bin/bt &`@0x402180、`pkill -e ipeasyc`@0x4022D0、`mfgdevstop`@0x402B6C 等 | `out_e2_nwa_wrapper.csv` |
| 挂起/恢复 | 0x402310/0x4022F0/0x402114/0x402130/0x402268 | 挂起：`dev_stop(usbd)`→`dev_stop(uha)`+`usbhostterm`→`dev_stop(bt)`/`dev_stop(btproperty)`→`system("echo -n mem > /sys/power/state")`；另一分支：`open(/dev/exmem)+mmap+ioctl 0x7003(flush)+munmap`→`system("echo freeze > /sys/power/state")` | `out_e2_exec_sites.csv` + `out_e2_nwa_wrapper.csv` |
| 本地服务端 | 0x3830 字符串 | `/tmp/unix_sockstream_nwa`；`nwa_server_start`/`nwa_new_client_accept`/`nwa_recv_thread` 残留函数名 | E1 strings；09b §5 |

> 结论：**RTOS 通过 ICC 事件把"脚本名/命令串"交给 nwa 同步执行**——这是设计上的跨核命令通道（不是漏洞），也是 WF15 所有后续进程（net/psm/usbd/dfs/...）真正的"启动闸门"。

### 1.5 net 的 11 个子进程（对 443 旧文的勘误）

```
net (.text 0x4006A0..0x400778, e_entry 0x400778)
  sigaction(SIGCHLD=17, handler 0x400888=循环 waitpid(-1,WNOOHANG))
  for i = 0; i < 11; i++:            ; 0x4006F4 / cmp w19,#0xb @0x40074C
      fork(); child: execl(table[i], NULL)   ; execl@plt 0x4005F0
  parent: sleep(10000); sleep(10000); 回跳      ; 永驻
.data:0x411070 (11 × 8 B):
  0x4009A8 picm | 0x4009B0 link | 0x4009B8 psm | 0x4009C0 lvdp | 0x4009C8 nws
  0x4009D0 bt   | 0x4009D8 rtmp | 0x4009E0 rtp | 0x4009E8 rtsp | 0x4009F0 linuxutil
  0x400A00 frameio
```

- ◆ 证据：`out_e2_net_children.csv`（11 行，逐项 entry_va/str_va/name）+ objdump net `.text/.data/.rodata` 原始字节。
- ◆ 启动顺序：`psm` 排第 3（picm/link 之后、lvdp 之前）；`bt` 第 6。
- ◆ 勘误：443 `07-sw` §"常驻进程" 写 net fork **10** 个（列名缺 `bt`）——实测 11 个（LD-0025/§6）。
- ◇ 父进程 `sleep(10000)` 语义（10,000 s）按 libc sleep 参数 interpreted 为秒；不排除编译器把 `sleep(0x2710)` 当"永久挂起"占位。

### 1.6 进程/启动器矩阵（谁拉起谁）

| 进程 | 启动者 | 直接子进程/外部命令（本轮直证） | 主要设备/接口 |
|---|---|---|---|
| `init`→`finit`→`rc.local` | kernel（`rdinit` 无效→/sbin/init） | S02/S03/S10 | `/dev/ttyUSI1`、`/dev/initctl` |
| `nwa` | S10-ifup | `netstart`/`usbdevstart`/`usbhostinit`/`mediastart`/`usbhostterm`/`bt`/`pkill -e ipeasyc`/`mfgdevstop`（20 站点） | `/dev/icc1`、`/dev/icsm`、`/dev/exmem` |
| `net` | `netstart` | fork 11：picm/link/psm/lvdp/nws/bt/rtmp/rtp/rtsp/linuxutil/frameio | — |
| `psm` | net 子进程 | `ptpip`(0x466A00)、`dlna`(0x434618)、`overnat`(0x405400)、`ust`(0x4460AC)、`dhcpcd`(0x46B75C/0x46B878)、`pkill rtp/rtsp`、`route del default`、openssl×2、`make_cert_*` | `/tmp/unix_sockstream_psm_*`、`/dev/sdd0/1`、ICC/IPCU |
| `usbd` | `usbdevstart`（nwa 触发） | `usbdevicestop`/`usbdevicestart`/`usbgadget`/`usbhoststart`/`usbhoststop`（system 站点 0x402130/0x4044F0/0x404544） | configfs、`/dev/g_ms`、`/dev/ttyGS` |
| `dfs` | `mediastart` | system：USB/SCSI sysfs（`2-1/1-1 remove`、`cache_type temporary none`） | `/dev/sdd0/1`、`/dev/mtdblock1` |
| `link` | net 子进程 | `wpa_cli`×5、`myftm`、`iperf`、`wlan_mod_restart mfg/normal`、`wait_supp_start/stop` | `/dev/wmtWifi`、`/dev/stpwmt` |
| `nws` | net 子进程 | `pkill nwa`/`pkill kaosmile`、`modprobe -r dhd/pvc01s_sdio/ppckao/ppcirq/ppcdev` | `/dev/mem` |
| `uha` | `usbhostinit` | — | `/dev/uhadev` |
| `uia/ua_p2` | `usbdevicestart` | — | `/dev/g_ms`、`/dev/scullp0` |
| `lvdp` | net 子进程 | — | `/dev/exmem`、`/mq_jpeg` |

- ◆ 依据：§1.4/1.5 的调用点 + `out_e2_exec_sites.csv`（46 条实参解析）+ `out_e2_script_cmds.csv`。
- ◆ ptpip 不是 net 的子进程（表里没有它），而是 **psm 用 execl 按需拉起**（0x466A00，错误串 `PSM:%08u [PTPIP] execl Error(PATH=%s)`）——这补上了 443 `07-sw §11` 的 ◇ 未决项（LD-0028）。

### 1.7 失败分支与悬空依赖（本轮新增）

| # | 分支 | 事实 | 后果/等级 |
|---:|---|---|---|
| 1 | rfs2 未挂前 | `/usr/pvc/bin` 38 个链接悬空；S02/S03/S10 只引用 rootfs0 实体 | 设计自洽；若在 S10 前插脚本调用 `/usr/pvc/bin/*` 会 `not found`（◆） |
| 2 | MTK 工具缺失 | `wmt_tool`/`wmt_launcher_sdio`/`mtkbt`/`bt_drv` 在两个 rootfs **都不存在**；引用它们的 `wifidevrestart`(6)/`btteststart`(3)/`wifidevstop` 是 MTK 机型分支 | 本机（QCA/Atheros：`ar3k`+`wlan_org`）执行必失败，脚本靠 `&`/`2>/dev/null` 静默（◆） |
| 3 | `start-stop-daemon` 缺失 | rootfs0/1 均无该二进制；8 处引用（lighttpd/fuse 等） | 走脚本内 fallback 或失败即返回（◆） |
| 4 | PATH 不含 `/usr/pvc/bin` | S02 设置的 PATH 只含 `/bin:/sbin:/usr/bin:/usr/sbin` | 脚本里的裸命令名不会跑到 rfs2 应用盘（◆） |
| 5 | `/dev/mtd*` 不是 NAND | `/dev/mtdblock0/1` 背的是 cmdline 的 `slram`；`/dev/nvmd0`（c 125:0 0666）的节点身份 **○**：旧口径称 NAND 写面，06 域 `nvmd.ko` 的 modinfo/PCI alias 显示为 XQD/CFexpress | mtd=slram ◆；nvmd 节点身份 ○；**禁写红线不变** |
| 6 | 守护是分布式的 | nwa 用 pgrep+kill；net 只回收 SIGCHLD；无 systemd/restart 机制 | nwa/net/psm 任一挂掉不会自动恢复（◇） |

### 1.8 V2.6 → V2.7 差分（Linux 侧）

| 对象 | 结果 | 证据 |
|---|---|---|
| `/etc/init.d/*`（49 个） | **全部逐字节相同** | v26_r0_x vs v27_r0_x sha256（E1） |
| `init.sysvinit` 36,248 B | 变更 | `out_e6_summary.json` |
| `dfs` 481,832 B | 变更 | `out_e6_version_diff.csv` |
| `iefwcpuiccdrv.ko` 30,872 B / `iefwcpuicsmdrv.ko` 15,360 B | 变更 | 同上 |
| `sdd.ko` 459,896 B / `pvc_eepromdrv.ko` 11,592 B | 变更 | 同上 |
| `nwa` 18,912 B / `finit` 10,408 B | **逐字节相同** | 同上 |

> 意义：V2.7 对 Linux 侧的改动**不在启动脚本**（49/49 同），而在 6 个二进制/模块（init、dfs、ICC×2、sdd、eeprom）；做跨版本行为对比时这 6 处是唯一变量（◆ LD-0042/0043，`out_e6_summary.json`）。

---

## 2. WF15 · ICC/ICSM/EEPROM 内核面（设备→fops→命令→帧）

### 2.1 设备节点（121 个静态 inode；权限分布本轮复核）

| 权限 | 数量 | 代表节点 |
|---|---:|---|
| 0666 | 39 | `/dev/icc0..15`、`/dev/scullp0`、`/dev/sdd0/1`、`/dev/usb_mem0`、`/dev/g_ms`、`/dev/g_ms_p2`、`/dev/nvmd0`、`/dev/wmtWifi`、`/dev/stpwmt`、`/dev/ttyGS`、`/dev/console` |
| 0660 | 3 | `/dev/pvc_eeprom`(260:0) 等 |
| 0640 | 9 | `/dev/mem`、`/dev/mtd0..3`、`/dev/mtdblock0..3` |
| 0644 | 3 | `/dev/icsm`(124:0)、`/dev/exmem`(1:12) 等 |
| 0600 | 67 | `/dev/hdmac0..31`(131:0..31)、`/dev/ttyUSI0/1`(246:0/1)、`/dev/snrtos*` 等 |

- ◆ `out_e1_devnodes.csv`（逐节点 major:minor/mode/uid/gid）+ `out_e1_devperm.json`（分布统计）；与 R139 的 39/3/9/3/67 分布一致。
- ◆ `/dev/icc0..6` 是 7 个活 cdev（minor 0..6），`icc7..15` 死节点（open=-ENXIO）；ICC 通道号 = u16 头低 6 位 unit 1..6（§2.3）。
- ◆ `/dev/scullp0`=231:0 0666（任意物理 R/W，ioctl 100–103）；`/dev/usb_mem0`=240:0 0666（ioctl 0x10000000 泄露 PA、0x10000001 按 PA kfree）；`/dev/pvc_eeprom`=260:0 0660（0xC0205E01 回 4 个 PA）。

### 2.2 fops → unlocked_ioctl（模块级，全直证）

| 模块 | fops 对象 | read/write/poll/open/release | **unlocked_ioctl** | 证据 |
|---|---|---|---|---|
| iefwcpuiccdrv | `iccdrv_fops` @.rodata+0x18 | 0x1d24 / 0x1bcc / 0x1b6c / 0x16c8 / 0x1810 | **.text+0x1944** | `out_e3_fops.csv` |
| iefwcpuicsmdrv | `icsm_fops` | open 0x4b4 / release 0x6e8 | **.text+0x4bc** | 同上 |
| pvc_eepromdrv | `pvc_eeprom_fops` | open 0x0 / release 0x1cc | **.text+0x8** | 同上 |
| usb_mem | `usb_mem_fops` | open 0x0 / release 0x168 | **.text+0x8** | 同上 |
| scullp | `scullp_fops`(named) | llseek/read/write/open/release 具名 | **`scullp_ioctl`=.text+0x3fc** | 同上 |

> 方法：`objdump -t` 取 fops 对象区间 → `objdump -r` 取 `R_AARCH64_ABS64` 重定位 → 按 Linux 4.19 `struct file_operations` 布局（0x48=unlocked_ioctl）映射；全部 handler 反汇编窗口落盘 `out_e3_dis_*.txt`。

### 2.3 ICC ioctl 分派（内核侧，◆）

`.text+0x1944`（icc unlocked_ioctl）按 `w1`（cmd）分派：

| cmd | 内核动作 | 用户态对应（09b） |
|---|---|---|
| `0x5C01` | `get_user(u32,arg)` → 写 `icc_device+0x04` | libiefwcpu 0x1520 "读前等待/状态" |
| `0x5C02` | `get_user(u32,arg)` → 写 `icc_device+0x08` | libiefwcpu 0x1380 "设置下一条长度" |
| `0xC0085C03` | `copy_from_user(8 B)` → 取 bit15:14 为 CPU id（00/01/10/11→0..3），与 `MPIDR_EL1&3` 比较，bool 回用户 | libiefwcpu 0xfc0/0x1d2c CPU/通道匹配查询 |
| `0x5C04` | 直接返回 0（空实现） | — |
| `0x5C05` | 直接返回 0（空实现） | — |
| 其它 | `-ENOTTY`（0x199c `mov x0,#-25`） | ⇒ **nwa 的 0x5C07 必失败** |

- ◆ `out_e3_ioctl_cmds.csv`（imm 0x5c01..0x5c05、0xc008 联合）+ `out_e3_dis_iefwcpuiccdrv.txt` 0x1944–0x1b60 反汇编。
- ◆ ICSM：`.text+0x4bc` 接受 `0x40085D03`(分配)/`0xC0205D01`(取 32 B 描述符)/`0x40205D02`(释放)；与用户态常量逐位一致。
- ◆ EEPROM：唯一命令 `0xC0205E01`；USB_MEM：`0x10000000`；SCULLP：仅 100–103（`sub w2,w1,#0x64; cmp #3` + 跳表）。

### 2.4 ICC 帧头、ring 与 DMA 缓冲（内核侧新增）

`Cpu_Icc_core_Write`（.text+0x9c）与 `Cpu_Icc_core_Read`（.text+0x15ac）：

```
头（用户 struct 前 8 B）:  +0 u16 type = [15:14]=CPU(0..3) | [5:0]=unit(1..6)
                          +4 u32 length（≤ 128 由用户态 lib 约束）
合法 type 集合: 0x0001..0x0006 / 0x4001..0x4006 / 0x8001..0x8006 / 0xC001..0xC006
                              （四组分支：0x4000/0x8000/0xC000/0x0000 掩码比较）
按 MPIDR_EL1&3 选择目标 ring；
ring 条目 stride = 0x18 B，entry+0x10 = 状态（>0 占用），基址常量 = PA 0x4_00100018
                              （= 0x400100000 + 0x18；x6 = 0x18 | 0x10<<16 | 0x4<<32）
写路径：逐条找空 entry → 校验 [entry+0x08] + len 边界 → 写数据（copy_from_user / memcpy）
```

- ◆ 证据：`objdump -d --start-address=0x9c --stop-address=0x280 iefwcpuiccdrv.ko`（本轮落盘于 evidence）。
- 与 443 `07-sw §7.1` 的用户态 8 B 头（type/pad/len/payload ≤128）**在 +0/+4 语义上一致**；内核侧新增了 **type 的 CPU/unit 位域解码** 与 **24 B ring 条目** 两个事实。

### 2.5 ipcufs（DT 有、用户态 0 消费者）

| 项 | 值 | 证据 |
|---|---|---|
| DT 节点 | `snipcufs_rtos@0`，`compatible="socionext,ipcufs-rtos"`，`ipcu_mb=<7 6>`，`reg=<0x4 0xac000008 0x0 0x1000>` | `work/unpacked/dtb/devicetree.dts:1084-1089` |
| 内核函数 | `ipcufs_mount` / `ipcufs_transfer` / `ipcufs_direct_IO` / `ipcufs_readpage` | `out_e4_kernel_syms.csv`（kallsyms 72,706 符号中抽取） |
| 用户态消费者 | rootfs0/1 全部二进制+库+ko 搜 `ipcufs`/`mount -t ipcufs` = **0 命中**；49 个 init.d 无挂载 | 09b §7.5（复核）；`out_e2_script_cmds.csv` |

> 结论：ipcufs 是**默认不挂载**的完整内核文件系统（DT enabled），不是生产路径。

---

## 3. WF17 · 服务模式 04DA:2370（字段级）

### 3.1 设备/接口/端点（真机历史工件，◆）

```
device 04da:2370  bcdUSB=0x210  class=0/0/0  bMaxPacketSize0=64
config1  total=39  ifaces=1  attr=0x80（总线供电） power=250 mA
config2  total=39  ifaces=1  attr=0xC0（自供电）   power=0
  interface 0 alt=0  class=0xFF sub=0xA0 proto=0xB0  eps=3
    ep 0x01 bulk OUT  mps=512 interval=0
    ep 0x81 bulk IN   mps=512 interval=0
    ep 0x82 int  IN   mps=64  interval=16
```

- ◆ 数据源：`analysis/443-S5M2X_V27_交付包/11_真机服务模式/service_desc.txt`（真机读取落盘），`out_e5_summary.json` 中结构化。
- 对 443 的勘误点：`117 §4.4`/`37 §1.3` 引用公开 G97 资料写 "bulk IN 0x82 / interrupt 0x83"；S5M2X V2.7 实测是 **bulk IN 0x81 / int IN 0x82**（0x81 也确实是成功工具唯一使用的 IN 端点）。

### 3.2 事务骨架（主机侧协议唯一实现口径）

```
exchange(frame):
  ctrl_transfer(0x40, bRequest=0, wValue=0, wIndex=0, data=None)   # prepare OUT
  bulk OUT ep1 <- frame
  ctrl_transfer(0x40, bRequest=0, wValue=0, wIndex=1, data=None)   # prepare IN
  kind = bulk IN ep0x81 <- 1 byte                                  # 后续帧类型
  ctrl_transfer(0x40, bRequest=0, wValue=0, wIndex=1, data=None)
  reply = bulk IN ep0x81 <- 16 B（除 0x5C） 或 1030 B（0x5C）
```

- ◆ 证据：`work/dumpprep/tools/common.py` `_xfer()`/`read16()/write16()/read1k()`（L82–L156）；`work/el3warm/el3warm.py` `read48()`（L150–L170）。
- 失败语义：任一应答 type/长度/校验不符 ⇒ `CameraError`；0x9C 写不重试（wedge 只能断电重进服务模式）。

### 3.3 帧格式总表（逐字节，◆）

| opcode | 用途 | 帧长 | 帧布局（LE） | 应答 |
|---|---|---:|---|---|
| `0x38` | identify 读设置字 | 16 | `08 00 FF 38` |[4:6]=index u16，[6]=area 0x20 | 16 B，reply[3]=0x36，payload reply[4:6] |
| `0x9B` | 绝对 2 B 读 | 16 | `08 00 FF 9B` | addr u32@[4:8] | `[14]=sum([1:14])&0xFF`、`[15]=0` | 16 B：t=0x08、rx[3]=**0x36**、value=rx[4]\|rx[5]<<8 |
| `0x9C` | 绝对 2 B 写 | 16 | `08 00 FF 9C` | addr u32@[4:8]、value u16@[8:10] | 同上 | 16 B：t∈{0x08,0x01}、rx[3]∈{0,1} |
| `0x5C` | 绝对 1 KiB 块读 | **1030** | `01 00 FF 5C` | addr u32@[4:8]、addr+1024@[8:12] | `[1028]=sum([1:1028])&0xFF`、`[1029]=0` | 1030 B：t=0x01、rx[1:4]=**00 FF 05**、payload rx[4:1028]、rx[1028]=chk、rx[1029]=0 |
| `0x48` | 64-bit PA 4 B 读（snap） | 16 | `08 00 FF 48` | `00 03`@[4:6]、addr64@[6:14] | `[14]=sum([1:14])`、`[15]=0` | 16 B：rx[3]=**0x49**、data rx[5:9] |
| `0x4A` | 32-bit 任意写 | 16 / **106** | `08 00 FF 4A` | `01 01`@[4:6]、addr32@[6:10]、value32@[10:14] | 同上 | 16 B：t=0x08、rx[3]=0x01 ack |
| `0x35/0x75/0x76` | 索引/相对读写（历史） | 16 | 见 R37/R440 | — | 同 16 B 口径 |

- ◆ 0x9B/0x9C/0x5C：`common.py` 的 `frame9b/frame9c/frame5c` 逐行；0x48：`el3warm.py read48`；0x4A：`R440 §二`（16 B 与 106 B class-5 两种）。
- ◆ 0x5C 强制 1 KiB 对齐（`frame5c` 入口检查）；历史日志里有一条拒绝原文：`0x5C page address must be 1 KiB aligned`（`out_e5_batch.csv` ERR 行）。

### 3.4 应答码与实测统计（83 个历史会话、13,840 条事务）

| 统计项 | 值 | 说明 |
|---|---:|---|
| JSONL 事务日志 | 108 个文件 / **83 个会话** / **13,840 条事务** | `work/**/*.jsonl` 中带 `tx`/`rx` 的记录 |
| 命令帧合计 | **11,606** | 16 B×11,086 + 106 B×520 |
| 106 B 帧 | 520 | 0x4A class-5 变体（R440） |
| 1 B 类型读 | 2,234 | 每个事务一次 bulk IN 1 B |
| r48 应答 `code=0x49` | 4,955 | 全部 csum 通过 |
| 0x9B 应答 `code=0x36` | 33 | |
| 写 ack `code=0x01` | 6,618 | 0x4A/0x9C |
| 0x5C 应答头 `00 FF 05` | — | 页读应答（R37 §1.2 + batch 日志） |
| tx 帧 csum 失败 | **0**（11,606/11,606） | tx 逐条按 0x9B/0x9C/0x5C/0x48 校验式复核；16 B 应答 csum 0 失败 |

- ◆ 证据：`out_e5_summary.json`、`out_e5_ops.csv`、`out_e5_frames.csv`；tx/rx csum 复核 0 失败（11,606 命令帧 + 11,606 应答）。
- 备注：`tx` 帧按 0x9B/0x9C/0x5C/0x48/0x4A 的校验式逐条验证；`0x4A` 106 B 帧按 R440 结构未做通用校验（按已知布局）。

### 3.5 预算与节奏（把"能读多少"变成数字）

| 项 | 值 | 依据 |
|---|---:|---|
| lumixctl 会话预算 | **420 请求** | `work/ctl/lumixctl.py` `BUDGET=420`；与真机只读手册 459 §2/448 §2 的"420 请求/会话（snap 4B/req≈1.7 KB、page 1KiB/req≈420 KB）"口径一致 |
| 0x5C 页读上限/会话 | 420 页 = **430,080 B** | 派生 |
| 0x48 工具 cap | **190 帧** = 760 B/会话 | `el3warm.py` `cap48=190`（保守值；固件侧观测 ~190–300 帧/会话 R240/255；按 420 预算理论上限 ≈1.7 KB） |
| 0x9C 写节奏 | **3 ms/半字**；块 16 B + 0.5 s 间隔 + 计 16 请求 | `el3warm.py pace_w=0.003`；`lumixctl.write_bytes_paced(16,0.5)` |
| v4 桩安装 | 588 B = 294 半字 = 36 块 ≈ **18 s** + 1 页校验 + 4 次 switch 回读 | `lumixctl.cmd_install` + 派生 |
| 重试 | 8 次/事务（失败 0.5 s 间隔） | `lumixctl.Session(retries=8)` |
| 会话时限 | **◇ 数百秒级**（相机自动退出服务模式） | R210 §2.3；本域无时间戳工件，标 ◇ |
| 危险边界 | 0x4A 是**任意 32-bit 写**；0x9C 背靠背会 wedge；0x5C 必须对齐 | R440/R210 + common.py |

### 3.6 服务模式 vs 产品 PTP 的边界

- 04DA:2370 是**独立 USB 人格**（loader1/RTOS 服务会话），不是 Linux `usbd` 的产品 PTP（2382）。两者共用 dwc3 物理口但由不同层接管；本域只登记服务模式协议，2382/PTP 数据面归 06/08d。
- `usbd` 侧调试面补充（WF13 交界，只登记不展开）：`usbd` 会用 `system()` 调 `usbdevicestop/usbdevicestart/usbgadget/usbhoststart/usbhoststop`（站点 0x402130/0x4044F0/0x404544），配置文件 `/tmp/usbgadget.conf`、`/tmp/usb_maxpacket{CONTROL,BULK_IN,BULK_OUT,INT}`、`/tmp/hid`、`/tmp/mnt`、`/tmp/ptp`、`/tmp/usb_configured`（◆ `out_e2_exec_sites.csv` + strings）。

---

## 4. WF17 · UART / console / 日志

### 4.1 USIO 拓扑（V2.7 DTB，逐节点）

| 节点 | reg | status | interrupts | 说明 |
|---|---|---|---|---|
| `usio_uart@e700010` | `0xe700010`+0x10 | **okay** | rx SPI 0x132 / tx 0x13b（level） | alias `serial0` = **ttyUSI0** |
| `usio_uart@e700070` | `0xe700070`+0x10 | **disabled** | rx 0x138 / tx 0x141 | alias `serial1` = 名义 ttyUSI1；U-Boot `stdout-path=serial1:115200n8` |
| `e700000/20/30/40/50/60` | 各自 +0x10 | disabled | — | 未用 |

- ◆ `out_e4_uart.csv`（8 行）；`devicetree.dts:349-421` 与 `:1014-1020`。
- ◆ clocks：全部挂 `uclk48xi_div2`（24 MHz/2 = 12 MHz 源域）；compatible `socionext,milbeaut-usio-uart`。

### 4.2 ttyUSI0 的驱动/console 结构（kernel Image 直读）

| 项 | 值 | 证据 |
|---|---|---|
| `mlb_usio_uart_driver` | VA `0xffffff8008d39c80` / file `0xcb9c80`，64 B | `out_e4_summary.json` |
| driver_name | `"mlb-usio-uart"`（.rela.dyn +0x08 → `0xffffff8008a21cf2`） | 同上 |
| dev_name | `"ttyUSI"`（+0x10 → `0xffffff8008a21ec8`） | 同上 |
| major / minor / nr | **0 / 0 / 4**（动态分配；运行时 `/proc/tty/drivers` = `mlb-usio-uart /dev/ttyUSI 246 0-3 serial`） | 同上 + R177 模拟器实测 |
| cons | +0x28 → `0xffffff8008d39b70`（其首字段 name="ttyUSI" 的 `struct console`） | 同上 |
| 驱动函数 | `mlb_usio_probe` 0xffffff8008454d48、`..._console_write` 0x8453d24、`..._early_console_write` 0x8453d54、`..._set_termios` 0x845423c、rx/tx irq 0x845451c/0x8455988 | `out_e4_kernel_syms.csv`（430 行 USIO/uart/console 相关） |

- ◆ 结论：驱动**注册了 console 结构**（名字 ttyUSI），所以 `console=ttyUSI0,115200n8` 是合法参数；但**出厂 bootargs 是 `console=null`**，所以默认没有串口 console 输出。
- ◆ 静态 /dev 节点 `246:0/1` 与运行时 major 246 一致（动态分配但初始化顺序确定 ⇒ 固定 246）。

### 4.3 console 与日志路径（为什么默认抓不到日志）

| 项 | 事实 | 证据 |
|---|---|---|
| bootargs | `... rootwait nr_cpu=1 nokaslr loglevel=0 console=null`；`stdout-path=serial1:115200n8` | `out_e4_summary.json`；DTB chosen |
| 内核日志 | `loglevel=0` + console=null：printk 只进 ring buffer；无串口输出 | ◆ |
| 持久日志 | `/var/log` 在 rootfs0 是空目录（0 文件）；S02 在 rc.local 早期执行 `dmesg > /var/log/dmesg`、`touch /var/log/wtmp`，随后 `/var/volatile{,/log}` 被 finit 挂 tmpfs ⇒ 日志只在内存 | `out_e4_logs.csv`；E1 /var 统计；R500 §1.4 |
| 日志"外带" | 无 syslogd/klogd 守护；外带只有：① 改 bootargs `console=ttyUSI0,115200n8`（R521 模拟器直证）② USB-C ACM 控制台（改装件，§4.4）③ psm 等进程自带 `/tmp/*.log` | ◆/◇ |
| 内核 printk 相关符号 | 430 行 USIO/uart/console 符号落盘（含 `mlb_usio_console_*`、`earlycon`、`console_*`） | `out_e4_kernel_syms.csv` |

### 4.4 两条调试通道对比

| 通道 | 物理/协议 | 默认可用性 | 证据等级 |
|---|---|---|---|
| ttyUSI0 串口 console | e700010，115200（`console=` 需改 bootargs） | 出厂**不可用**（console=null）；改 bootargs/DTB 后可用 | ◆ 静态 +◇ 模拟器（R521） |
| ttyUSI1 root shell | e700070，finit 潜伏 shell | 出厂**不可用**（serial1 disabled）；使能后即 root shell | ◆ 静态 +◆ 模拟器（R177） |
| USB-C ACM 控制台 04da:2380 | 改装固件 v9.3a（UPD 0x0361）u_serial+usb_f_acm，SIGSTOP usbd | 需刷自制包；真机已得 uid=0 shell | ◆ 真机（R511/512，改装件） |
| 服务模式 0x5C/0x48 | 04DA:2370 厂商协议 | 组合键进入；只读/受限写 | ◆ 真机工件（§3） |

---

## 5. rootfs 静态安全姿态

| 项 | 结论 | 证据 |
|---|---|---|
| SUID/SGID | **0 / 0**（986+547 inode 全扫；`busybox.suid` 只是名字，权限 0755；rootfs0 的 busybox.suid 是指向 rfs2 的符号链接） | `out_e1_inventory.json`、`out_e1_security.csv` |
| root 口令 | `/etc/shadow` root 口令字段**为空**；绝大多数系统账号 `*`(disabled)，dhcp/messagebus `!`(locked) | `out_e1_identity_summary.csv`（仅字段摘要，不含哈希） |
| 0666 设备 | 39 个（icc/scullp/sdd/usb_mem/g_ms/nvmd/wmtWifi/ttyGS/console…） ⇒ 任意 uid 可开跨核/存储/内存设备面 | `out_e1_devnodes.csv` |
| 证书/私钥 | 不预置私钥：`/etc/ssl` 仅 `openssl.cnf`；证书运行期生成（`make_cert_root`/`make_cert_server` + psm `openssl` 写 `/tmp/rca.pem|rca.key|server.pem`）；`frameio_root_certs.cer` 为公钥证书 1672 B | `out_e1_security.csv`；`out_e2_exec_sites.csv`（psm openssl 站点） |
| 更新面 | rootfs 内**无固件更新脚本/更新器**（49 脚本无 upd/flash 语义）；`/lib/firmware` 是外设固件 | `out_e1_security.csv`、`out_e1_initd.csv` |
| 模块签名 | `.ko` 加载无签名强制（finit `/etc/early-modules` 直接 syscall 273 init_module；S03 modprobe） | R500 §1.4；R137 |
| 结论 | 原厂出厂态：**无 SUID、root 空口令、设备面大开放**；安全性依赖"没有登录通道"而非权限模型 | 综合 ◆ |

---

## 6. 对 443 `07-sw` / `08d` / `117` 的增补与勘误

> 来源标注：**静态** = 本域离线工件直证；**真机** = 历史真机会话落盘工件（服务模式/交付包）；**模拟器** = 历史模拟器实测报告。

| # | 对象/旧文 | 旧说 | 本轮 | 证据 | 等级/来源 |
|---:|---|---|---|---|---|
| E1 | `07-sw` §WF15 常驻进程 | net fork **10** 子进程，列表缺 `bt` | net fork **11**，按 `.data:0x411070` 表：picm/link/psm/lvdp/nws/**bt**/rtmp/rtp/rtsp/linuxutil/frameio | `out_e2_net_children.csv`、objdump `.data` | ◆ 静态 |
| E2 | `07-sw` §11 未决 | nwa 的 ioctl `0x5C07` 用途未知 | iccdrv 分派表只有 5C01/02/03/04/05 ⇒ **0x5C07 必 -ENOTTY** | `out_e3_ioctl_cmds.csv`、反汇编 0x1944 | ◆ 静态 |
| E3 | `07-sw` §3 / `09l` §WF17 | "UART ttyUSI0 @0xE700010 控制台" | ttyUSI0 是注册的 serial0，但原厂 **console=null / loglevel=0** ⇒ 默认不是 console、无输出；改 bootargs 才成为 console | `out_e4_summary.json`、R521 | ◆ 静态 + ◇ 模拟器 |
| E4 | `453` E8 / `07-sw` §3 | "ttyUSI0 控制台 0xE700070→0xE700010（硬错）" | 453 E8 在"Linux console 地址"层面成立（0xE700010 是实际注册的 serial0）；本域补充：0xE700070 不是错地址而是 serial1（U-Boot stdout-path 目标，Linux DTB disabled），且原厂 console=null ⇒ 两者默认都不是 console | `out_e4_uart.csv`、DTB；453 E8 | ◆ 静态 |
| E5 | `07-sw` §11 未决 | psm 是否按需拉起 ptpip/dlna 未直证 | **已直证**：psm execl `/usr/pvc/bin/ptpip`@0x466A00、`dlna`@0x434618、`overnat`@0x405400、`ust`@0x4460AC（错误串 `[PTPIP] execl Error`） | `out_e2_exec_sites.csv` | ◆ 静态 |
| E6 | `08d` §3.7 usbgadget 缺省值 | 脚本参数面 | 补 usbd 的 system 站点与 `/tmp/usb_maxpacket*`/`/tmp/usbgadget.conf`/`/tmp/hid`/`/tmp/mnt`/`/tmp/ptp` 文件面（进程/调试域口径） | `out_e2_exec_sites.csv`、strings | ◆ 静态 |
| E7 | `117` §4.4 服务模式 | bulk OUT 0x01 / bulk IN 0x82 / int IN 0x83（公开 G97 口径） | S5M2X V2.7 实测描述符：**bulk IN 0x81 / int IN 0x82**；且事务为两级 0x40 prepare；opcode 实为 0x9B/0x9C/0x5C/**0x48/0x4A/0x38** | `service_desc.txt`（真机）、`common.py`/`el3warm.py`（主机工具） | ◆ 真机+静态 |
| E8 | `07-sw` §3 常驻进程 16 个 | 进程表 | 保持 16，但补"启动者归属"：psm/ptpip/usbd/dfs/link/nws/uha/lvdp 的确切拉起链（§1.6） | `out_e2_*` | ◆ 静态 |
| E9 | `443` 版 V2.6→V2.7 | — | Linux 启动脚本 **0 变更**；变化集中在 init/dfs/icc/icsm 四个二进制/模块 | E1 差分 | ◆ 静态 |
| E10 | `139`/`07-sw` 设备节点 | 121 节点、39×0666 等 | 复核一致；补"icc7..15 死节点"与"ttyUSI 246 动态分配一致性" | `out_e1_devperm.json`、R177 | ◆ 静态 + ◆ 模拟器 |

---

## 7. 未闭环清单

| # | 项 | 等级 | 缺什么/怎么补 |
|---:|---|---|---|
| 1 | 服务模式会话自动终止阈值（秒/请求数） | ○ | 需真机时间戳实验（本轮只读工件无时间字段） |
| 2 | 0x48 的 36-bit/64-bit 地址语义与 handler 本体（loader1/EL3 侧） | ◇ | 09l 有协议面；handler 本体在 loader1，需继续反汇编/Unicorn |
| 3 | ipcufs 在零售机是否**曾经**挂载 | ○ | DT enabled 但无脚本/无消费者；需真机 `/proc/mounts` |
| 4 | net 父进程 `sleep(10000)` 真实意图 | ◇ | 编译器/源码不可得 |
| 5 | usbd 与 04DA:2370 的切换点（谁在服务模式占用 dwc3） | ◇ | 服务模式会话期间 Linux 未起/被挂起，需真机/模拟器交叉验证；本域只给边界 |
| 6 | 49 个脚本中 176 条 "missing 命令" 的逐条运行时行为 | ○ | 需要 dry-run（模拟器）或脚本静态污点分析 |
| 7 | 0x9C wedge 的精确触发条件（连续写间隔/次数） | ○ | 只有 3 ms 经验值（工具侧），无固件侧证据 |

---

## 8. 证据、复跑与产物

### 8.1 产物清单（本目录）

| 文件 | 内容 |
|---|---|
| `section.md` | 本文 |
| `rows.csv` | 96 行 × 18 列；`LD-0001..LD-0096`；◆89/◇7 |
| `relations.csv` | 26 条「subject, writer, reader, condition」关系（启动/ICC/服务模式/UART） |
| `graph.json` | WF15/WF17 两张工作流图（lane/seq/addr/rows 引用） |
| `README.md` | 30 秒入口：结论、边界、复跑 |
| `qa.py` | 结构/口径自检（行数、列数、◆占比、graph 引用、evidence 存在性） |
| `evidence/` | 见下表 |

| evidence 文件 | 生成器 | 内容 |
|---|---|---|
| `out_e1_inventory.json` / `out_e1_devnodes.csv` / `out_e1_devperm.json` / `out_e1_security.csv` / `out_e1_initd.csv` / `out_e1_scripts/` / `out_e1_identity_summary.csv` | `e1_rootfs_inventory.py` | rootfs0/1 全量 inode、121 设备节点、SUID/证书/更新面、49 脚本 sha256、关键脚本原文、身份字段摘要 |
| `out_e2_script_cmds.csv` / `out_e2_net_children.csv` / `out_e2_exec_sites.csv` / `out_e2_nwa_wrapper.csv` / `out_e2_summary.json` | `e2_bootchain.py` | 752 条脚本命令解析、net 11 子进程表、46 条 exec/system 实参、nwa 20 调用点 |
| `out_e3_fops.csv` / `out_e3_ioctl_cmds.csv` / `out_e3_dis_*.txt` / `out_e3_summary.json` | `e3_module_ioctls.py` | 6 模块 fops 槽位、handler 反汇编、ioctl 命令常量 |
| `out_e4_uart.csv` / `out_e4_kernel_syms.csv` / `out_e4_logs.csv` / `out_e4_summary.json` | `e4_uart_logs.py` | 8 USIO 节点、uart_driver 结构/relocs、430 条内核符号、日志面 |
| `out_e5_ops.csv` / `out_e5_frames.csv` / `out_e5_batch.csv` / `out_e5_summary.json` | `e5_service_mode.py` | 108 JSONL/83 会话、11,606 帧统计、30 条页读、预算常量与派生 |
| `out_e6_version_diff.csv` / `out_e6_summary.json` | `e6_version_diff.py` | V2.6→V2.7 rootfs0 脚本与关键二进制/模块差分 |
| `gen_rows.py` | — | rows.csv 生成器（可复跑） |

### 8.2 复跑

```bash
cd analysis/443-deep-data/07-linux-debug/evidence
P=<workspace>/.venv-mac/bin/python   # 仅需 python3 + objdump/unsquashfs
$P e1_rootfs_inventory.py     # rootfs 清单/权限/设备/脚本
$P e2_bootchain.py            # 脚本命令解析 + net 子进程表 + exec 站点
$P e3_module_ioctls.py        # 模块 fops/ioctl
$P e4_uart_logs.py            # DTS/USIO/console/日志
$P e5_service_mode.py         # 服务模式历史工件归集
$P e6_version_diff.py         # V2.6→V2.7 差分
$P gen_rows.py                # rows.csv
$P qa.py                      # 自检
```

依赖：`/opt/homebrew/bin/unsquashfs`（读 squashfs inode 元数据）、`objdump`（Apple LLVM，支持 elf64-littleaarch64）、Python 3.13。全部只读本地工件。

### 8.3 边界与合规

- 未连接相机、未启动 QEMU、未联网、未写 NAND、未修改交付包/443-data/INDEX/TODO。
- 不含密钥、序列号、口令哈希、私钥/证书本体；`/etc/shadow|passwd|group` 原文**不落盘**（仅字段摘要）。
- 服务模式 0x4A 为任意写通道，本文只做协议/字段分析，不给可直接执行的写序列；EL3/loader1 写入红线见 AGENTS 与 09l。
- 旧文冲突处一律给出旧/新/证据三列（§6），不静默覆盖。
