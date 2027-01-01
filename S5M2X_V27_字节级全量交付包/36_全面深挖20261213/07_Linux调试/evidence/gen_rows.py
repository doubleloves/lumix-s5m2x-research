#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""gen_rows.py —— 生成 07-linux-debug/rows.csv（18 列，与 443-data 同 schema）。

口径：
  ◆ 直证 = 本目录 evidence/ 脚本可复跑的不变量（文件字节/反汇编/脚本原文/工件日志），或已落盘真机实测；
  ◇ 强推断 = 多源自洽但未单点直证；
  ○ 未验证。
file_offset 一律指“该证据所在工件内的字节偏移”（ELF：VA-0x400000；kernel Image：VA-0xffffff8008080000；
模块：.text 偏移；squashfs 文件：无 → 空；协议帧：帧内偏移写在 register/bits 列）。
"""
import csv
from pathlib import Path

OUT = Path(__file__).resolve().parent.parent / "rows.csv"

# name: (workflow, stage_seq, stage, lane, layer, component, file_offset, length,
#        va, pa, register, bits, value, meaning, evidence, confidence, tags)
R = []


def add(workflow, stage_seq, stage, lane, layer, comp, fo="", ln="", va="", pa="",
        reg="", bits="", val="", meaning="", ev="", conf="◆", tags=""):
    R.append([workflow, stage_seq, stage, lane, layer, comp, fo, ln, va, pa,
              reg, bits, val, meaning, ev, conf, tags])


S = "rootfs0/rootfs1 静态清单"
F = "finit/init"
B = "启动脚本 S02/S03/S10"
C = "rc.local 执行序"
N = "nwa 事件总线"
E = "net 子进程表"
P = "常驻进程与启动器"
X = "失败分支/悬空依赖"
V = "V2.6→V2.7 差分"
D = "设备节点"
K = "ICC/ICSM/EEPROM 内核面"
I = "ICC 帧与 ring"
U = "ipcufs"
M = "服务模式 04DA:2370"
T = "服务模式事务/帧"
Q = "服务模式预算/实测"
L = "EL3 写桩"
A = "UART/console/日志"
G = "rootfs 安全姿态"
H = "勘误/边界"

# ---------------- WF15: 镜像与启动 ----------------
add("WF15", 1, S, "LINUX", "fs", "rootfs0", "program#5", "3497984", "", "0x4_012A0000",
    "", "", "squashfs LZO", "rootfs0 = program#5 squashfs，slram0 载入 PA 0x4012A0000；986 个 inode（238 实体文件/87 目录/540 符号链接/121 设备节点）", "E1 out_e1_inventory.json + unsquashfs -ll v27_r0.sqfs；R443 09d §5", "◆", "rootfs;squashfs;slram")
add("WF15", 1, S, "LINUX", "fs", "rootfs1", "program#6", "19226624", "", "0x4_016A0000",
    "", "", "squashfs", "rootfs1 = program#6，19,226,624 B；547 个 inode，无符号链接/无设备节点；/mnt/rfs2 由 netstart 挂载", "E1 out_e1_inventory.json；R500 §2.1", "◆", "rootfs;squashfs;rfs2")
add("WF15", 1, S, "LINUX", "fs", "/usr/pvc/bin", "", "", "", "",
    "", "", "2 实体 + 38 链接", "rootfs0 的 /usr/pvc/bin 只有 nwa(18,912 B)/dfs(481,832 B) 两个实体文件，其余 38 个符号链接指向 /mnt/rfs2/usr/pvc/bin/*；⇒ rfs2 未挂前只有 nwa/dfs 可执行", "E1 out_e1_inventory.json（type=l 目标 /mnt/rfs2）；work/alldiff/rootfs/v27_r0_x", "◆", "rootfs;symlink;bootstrap")
add("WF15", 1, S, "LINUX", "fs", "rootfs0 实体文件集", "", "238", "", "",
    "", "", "", "rootfs0 238 个实体文件 = bash、coreutils、kmod、sysvinit/finit、libc/pam/libkmod、icc/icsm/sdd/eeprom/usb_mem/nvmd/pvc_dfs_lock.ko、nwa/dfs、libiefwcpu/libpvc/libnetutil/libpvc_eeprom + /etc 配置", "E1 out_e1_inventory.json；E2 inode 类型表", "◆", "rootfs;bootstrap;deps")
add("WF15", 2, F, "LINUX", "init", "/etc/inittab", "", "172", "", "",
    "", "", "id:5:initdefault:", "inittab 只有两行有效内容：id:5:initdefault: 与 fini::sysinit:/sbin/finit；runlevel 固定 5", "E1 out_e1_scripts/etc_inittab；R500 §1.4", "◆", "inittab;sysvinit")
add("WF15", 2, F, "LINUX", "init", "/sbin/init.sysvinit", "0x2360", "36248", "0x402360", "",
    "TIOcSCTTY", "", "0x540E", "sysvinit 2.88 ELF e_entry=0x402360（file 0x2360）；TIOCSCTTY 建立控制终端；V2.6→V2.7 内容有变（SHA 不同）", "E1/E2；R09b §3；V 差分", "◆", "sysvinit;entry")
add("WF15", 2, F, "LINUX", "init", "/sbin/finit", "0x1038", "10408", "0x401038", "",
    "mapsize/fd", "", "", "finit e_entry=0x401038；逐段行为：setenv UA_USE_OLD_P2_VERSION=1 / mount proc,sysfs,devpts,tmpfs,/run,/var/volatile,/var/log / fork+open(/dev/ttyUSI1)+setsid+TIOCSCTTY+execl(/bin/sh) / 读 /etc/early-modules / execv(rc.local) / mkfifo(/dev/initctl)+读 0x180 结构", "R500 §1.4（VA 表 0x400ABC–0x400E80，objdump 复核）；E1 文件存在", "◆", "finit;mount;shell;initctl")
add("WF15", 2, F, "LINUX", "init", "finit 潜伏 shell", "0x400B28(VA)", "", "0x400b28", "",
    "/dev/ttyUSI1", "", "", "finit 在 0x400B28 fork：dup2 到 /dev/ttyUSI1 → setsid → TIOCSCTTY → execl(/bin/sh)；出厂 DTB serial1(e700070)=disabled ⇒ 静态节点存在但 UART 未注册 = 潜伏 root shell", "R500 §1.4；E4 out_e4_uart.csv(status=disabled)；R177 /proc/tty/drivers", "◆", "finit;shell;ttyUSI1;latent")
add("WF15", 2, F, "LINUX", "init", "/dev/initctl 协议", "0x400C6C(VA)", "", "0x400c6c", "",
    "magic", "", "0x03091969", "finit 父进程 mkfifo(/dev/initctl,0600)+open(O_RDWR|O_NONBLOCK)，读 0x180 B 结构（magic 0x03091969）；命令 1 → kill(-1,15)/sleep/kill(-1,9)/逐个 umount2/mount remount RO/reboot(0x01234567)", "R500 §1.4（objdump 反汇编）", "◆", "initctl;shutdown;finit")
add("WF15", 2, F, "LINUX", "init", "finit 电源路径", "0x400E80(VA)", "", "0x400e80", "",
    "reboot", "", "0xCDEF0123", "0x400E80 reboot(0xCDEF0123) = poweroff 路径；与 sysvinit 的 /dev/initctl 命令面并存", "R500 §1.4", "◆", "poweroff;reboot")
add("WF15", 3, B, "LINUX", "init", "/etc/init.d/rc.local", "", "407", "", "",
    "", "", "for i in S??*", "rc.local（407 B, sha256 eebaf184…）按字典序串行执行 /etc/init.d/S??*：*.sh 走子 shell `trap - INT QUIT TSTP; . $i`，其余 `$i start`；原厂只有 S02/S03/S10 三项", "E1 out_e1_initd.csv + out_e1_scripts/etc_init.d_rc.local；R500 §1.4/1.5", "◆", "rc.local;order")
add("WF15", 3, B, "LINUX", "init", "S02-mount", "", "1262", "", "",
    "", "", "sha256 2f102b72…", "S02-mount：mount -t proc /proc、mount -t sysfs /sys、mount -a（fstab 5 行）、tmpfs 覆盖 /usr/pvc/etc、mkdir /tmp/var、dmesg > /var/log/dmesg、touch /var/log/wtmp", "E1 out_e1_initd.csv；E1 out_e1_scripts/etc_init.d_S02-mount；E4 out_e4_logs.csv", "◆", "S02;mount;logs")
add("WF15", 3, B, "LINUX", "init", "S03-modules", "", "1107", "", "",
    "", "", "sha256 ebc8d44f…", "S03-modules 调 load_from_file 逐行 modprobe /etc/modules；/etc/modules 内容 = iefwcpuiccdrv + iefwcpuicsmdrv；再扫 /etc/modules.d、/etc/modules-load.d（目录不存在 ⇒ 无额外模块）", "E1 out_e1_scripts/etc_modules + etc_init.d_S03-modules；E2 out_e2_script_cmds.csv", "◆", "S03;modules;icc;icsm")
add("WF15", 3, B, "LINUX", "init", "S10-ifup", "", "135", "", "",
    "", "", "sha256 6023cc2a…", "S10-ifup：export LD_LIBRARY_PATH=/usr/pvc/lib；cd /usr/pvc/bin；./nwa&（135 B，点火即返回）", "E1 out_e1_scripts/etc_init.d_S10-ifup", "◆", "S10;nwa")
add("WF15", 3, B, "LINUX", "init", "S?? 集合", "", "49", "", "",
    "", "", "", "rootfs0 /etc/init.d 共 49 个脚本（48 个含可解析命令）；脚本之间不互相调用，全部由运行期进程（nwa/link/usbd/psm 等）按事件调用", "E1 out_e1_initd.csv；E2 out_e2_script_cmds.csv（1070→752 命令行）", "◆", "initd;inventory")

# ---------------- nwa ----------------
add("WF15", 4, N, "LINUX", "daemon", "nwa", "0x198c", "18912", "0x40198c", "",
    "", "", "e_entry", "nwa e_entry=0x40198c；ELF ET_EXEC，VA=file+0x400000；动态链接 libiefwcpu/libnetutil/libpvc/libpthread/libc", "E2；R500 §1.6；E1 rootfs0 实体", "◆", "nwa;entry;libs")
add("WF15", 4, N, "LINUX", "daemon", "nwa→ICC", "0x2f50", "", "0x402f50", "",
    "0xFFFFC001", "", "", "nwa 在 0x402F50 调 CPU_Icc_Open(0xFFFFC001) → /dev/icc1（unit 1），紧接 0x402F60 CPU_Icsm_Open(sp+0x228) 打开 /dev/icsm；事件循环读 512 B 事件到 sp+0x180，按 w20 switch", "R500 §1.6（objdump）；09b §4.1 CPU_Icc_Open 语义", "◆", "nwa;icc1;eventloop")
add("WF15", 4, N, "LINUX", "daemon", "nwa 事件 0x5004", "0x202c", "", "0x402028", "",
    "cmp w20,#0x5004", "", "0x5004", "0x5004 分支（0x402028 起）：NETUTIL_SetModelConfig(sp+0x180) → 返回 false 只打印 warning 仍继续(0x4022B8) → 依次执行 netstart / usbdevstart / usbhostinit", "R500 §1.6；E2 out_e2_nwa_wrapper.csv", "◆", "nwa;event;0x5004")
add("WF15", 4, N, "LINUX", "daemon", "nwa 执行器 A", "0x1d38", "", "0x401d38", "",
    "fork+system+wait", "", "", "nwa_execute_shell(cmd) @0x401D38：fork → 子进程关 ICC fd 后 system(cmd) → 父进程 wait()；同步阻塞执行脚本/命令（x0=命令串）", "E2 out_e2_nwa_wrapper.csv + out_e3_dis 无；objdump 0x401d38–0x401de4", "◆", "nwa;exec;system")
add("WF15", 4, N, "LINUX", "daemon", "nwa 执行器 B", "0x1b08", "", "0x401b08", "",
    "pgrep %s", "", "pgrep \\b%s\\b", "nwa_execute_dev_stop(name) @0x401B08：sprintf(\"pgrep \\\\b%s////b/") → popen(...,\"r/") → fread/strtol 取 pid → kill(pid,15) → usleep(300ms)，最多 11 次 ≈3.3 s", "E2 out_e2_nwa_wrapper.csv；objdump 0x401b08–0x401bc8（字符串 0x3580 pgrep 模板）", "◆", "nwa;devstop;pgrep;kill")
add("WF15", 4, N, "LINUX", "daemon", "nwa 脚本调用点", "0x2040", "", "0x402040", "",
    "", "", "/etc/init.d/netstart", "nwa 调 shell 执行器的 20 个站点（E2 CSV）：netstart@0x402040、usbdevstart@0x402050、usbhostinit@0x40206c、mediastart@0x402014(x27+0x690)、usbhostterm@0x402304、/usr/pvc/bin/bt&@0x402180、pkill -e ipeasyc@0x4022d0、mfgdevstop@0x402b6c", "E2 out_e2_nwa_wrapper.csv；E2 out_e2_script_cmds.csv", "◆", "nwa;scripts;call sites")
add("WF15", 4, N, "LINUX", "daemon", "nwa 挂起/恢复", "0x3138(VA)", "", "0x403138", "",
    "", "", "/sys/power/state", "挂起分支：dev_stop(usbd)→dev_stop(uha)+usbhostterm→dev_stop(bt/btproperty)→system(\"echo -n mem > /sys/power/state\")；另一分支先 open(/dev/exmem)+mmap+ioctl 0x7003(flush)+munmap 再 system(\"echo freeze > /sys/power/state\")", "E2 out_e2_exec_sites.csv（0x402138/0x402268）；E2 out_e2_nwa_wrapper.csv（0x402318/0x4022f8/0x402304/0x402114/0x40212c）", "◆", "nwa;suspend;resume;power")
add("WF15", 4, N, "LINUX", "daemon", "nwa 本地服务端口", "", "", "", "",
    "", "", "/tmp/unix_sockstream_nwa", "nwa 同时是本地 socket 服务端：/tmp/unix_sockstream_nwa（0x3830 字符串），接受 psm/dfs/link/nws/linuxutil 连接；另有 nwa_server_start/nwa_new_client_accept/nwa_recv_thread 残留符号名", "E1 字符串扫描（nwa strings）；09b §5 socket 矩阵", "◆", "nwa;socket;server")

# ---------------- net ----------------
add("WF15", 5, E, "LINUX", "daemon", "net", "0x778", "6208", "0x400778", "",
    "", "", "fork 11", "net e_entry=0x400778，.text 仅 0x294 B；父进程循环 11 次 fork+execl，然后 sleep(10000)×2 死循环；SIGCHLD 处理 0x400888 循环 waitpid 回收", "E2 out_e2_net_children.csv；objdump net .text 0x4006a0–0x400778", "◆", "net;fork;children")
add("WF15", 5, E, "LINUX", "daemon", "net 子进程表", "0x411070", "88", "0x411070", "",
    "", "", "11×8B", "net 子进程表在 .data 0x411070–0x4110C0 共 11 项：picm, link, psm, lvdp, nws, bt, rtmp, rtp, rtsp, linuxutil, frameio（execl(name,NULL)，CWD=/usr/pvc/bin，继承 LD_LIBRARY_PATH）", "E2 out_e2_net_children.csv（entry_va/str_va 逐项）；R443 07-sw 旧文为 10 个子进程 ⇒ 勘误", "◆", "net;children;table;errata")
add("WF15", 5, E, "LINUX", "daemon", "net 启动顺序", "0x4006f4", "", "0x4006f4", "",
    "cmp w19,#0xb", "", "0xb", "fork 循环上界 w19=0..10（cmp #0xb）；父进程两个 sleep(10000) 后回跳，等价于常驻；子进程按表序启动（psm 在 picm/link 之后、rtp/rtsp 之前）", "E2 net .text 反汇编；E2 out_e2_net_children.csv", "◇", "net;order;loop")

# ---------------- 常驻进程与启动器 ----------------
add("WF15", 6, P, "LINUX", "daemon", "psm", "0x465c", "692328", "0x40465c", "",
    "", "", "e_entry", "psm e_entry=0x40465c（main 0x4042a0）；控制面中枢，起 16 条 /tmp/unix_sockstream_psm_*；已直证它可以 execl/system 拉起 ptpip/dlna/overnat/ust/dhcpcd 并执行 openssl 命令", "E2 out_e2_exec_sites.csv；09b §3/§5", "◆", "psm;children;entry")
add("WF15", 6, P, "LINUX", "daemon", "psm→ptpip", "0x466a00", "", "0x466a00", "",
    "execl", "", "/usr/pvc/bin/ptpip", "psm 在 0x466A00 execl(/usr/pvc/bin/ptpip)；错误串 \"PSM:%08u [PTPIP] execl Error(PATH=%s)\"；⇒ ptpip 不是 net 的子进程，由 psm 按需拉起", "E2 out_e2_exec_sites.csv（psm/execl/0x466a00）；E1 psm strings", "◆", "psm;ptpip;execl;WF13边界")
add("WF15", 6, P, "LINUX", "daemon", "psm→dlna/overnat/ust", "0x434618/0x405400/0x4460ac", "", "", "",
    "execl", "", "", "psm execl 站点：/usr/pvc/bin/dlna@0x434618、/usr/pvc/bin/overnat@0x405400、/usr/pvc/bin/ust@0x4460ac；另有 pkill rtp@0x432df0、pkill rtsp@0x432e00、rm -f /tmp/devid@0x41b63c、route del default@0x46aa90、pkill -f dhcpd@0x46ad9c", "E2 out_e2_exec_sites.csv", "◆", "psm;dlna;overnat;ust")
add("WF15", 6, P, "LINUX", "daemon", "psm 证书面", "0x4687fc/0x469c18", "", "", "",
    "system(openssl)", "", "/tmp/root_certs.cer", "psm 生成/检查证书：openssl x509 -text -noout -fingerprint -in /tmp/root_certs.cer > /tmp/cert_info.txt（0x4687fc）、openssl x509 ... -in /tmp/rca.pem（0x469c18）；并调用 /etc/init.d/make_cert_root、make_cert_server", "E2 out_e2_exec_sites.csv；E1 psm strings", "◆", "psm;cert;openssl")
add("WF15", 6, P, "LINUX", "daemon", "usbd", "0x1bcc", "44096", "0x401bcc", "",
    "", "", "e_entry", "usbd e_entry=0x401BCC；会 system() 调用 usbdevicestop/usbdevicestart/usbgadget/usbhoststart/usbhoststop 与 /tmp/usbgadget.conf、/tmp/usb_maxpacket*、/tmp/hid、/tmp/mnt、/tmp/ptp、/tmp/usb_configured", "E2 out_e2_exec_sites.csv（usbd 0x402130/0x4044f0/0x404544）；E1 strings", "◆", "usbd;gadget;scripts;WF13边界")
add("WF15", 6, P, "LINUX", "daemon", "dfs", "0x1f8c", "481832", "0x401f8c", "",
    "", "", "e_entry", "dfs e_entry=0x401F8C；rootfs0 内唯一存储面实体二进制；system() 执行 USB/SCSI sysfs 命令（remove 2-1/1-1、cache_type temporary none）；mediastart 拉起", "E2 out_e2_exec_sites.csv（dfs 4 站点）；E1 实体文件", "◆", "dfs;storage;entry")
add("WF15", 6, P, "LINUX", "daemon", "link", "0x3f30", "220976", "0x403f30", "",
    "", "", "e_entry", "link e_entry=0x403F30；Wi-Fi/USB 网络：system() wpa_cli 5 连发@0x405ae4–0x405b20、myftm@0x405d08、wlan_mod_restart mfg/normal@0x4064e8/0x406594、wait_supp_start/stop@0x4124c8/0x412648；execl /usr/bin/iperf@0x408114", "E2 out_e2_exec_sites.csv；09b §3", "◆", "link;wifi;children")
add("WF15", 6, P, "LINUX", "daemon", "nws", "0x0e78", "10472", "0x400e78", "",
    "", "", "e_entry", "nws e_entry=0x400E78；system() 站点 0x401050–0x401098：pkill nwa、pkill kaosmile、modprobe -r dhd/pvc01s_sdio/ppckao/ppcirq/ppcdev（卸载 Wi-Fi 驱动组）", "E2 out_e2_exec_sites.csv（nws）", "◆", "nws;wifi;unload")
add("WF15", 6, P, "LINUX", "daemon", "uha/lvdp", "", "", "", "",
    "", "", "", "uha（USB host agent，/dev/uhadev）与 lvdp（网络实时取景）为 16 常驻之二；uha 由 usbhostinit 拉起、lvdp 由 net 子进程表拉起；本域只登记启动归属，数据面见 08d/06 域", "E2 out_e2_net_children.csv；E1 init.d/usbhostinit；09b §3", "◆", "uha;lvdp;ownership")

# ---------------- 失败分支 ----------------
add("WF15", 7, X, "LINUX", "fs", "rfs2 前置依赖", "", "", "", "",
    "", "", "dangling symlink", "S02/S03/S10 在 rfs2 挂载前运行：/usr/pvc/bin/* 的 38 个符号链接此时全部悬空；只有 nwa（S10）与 dfs（mediastart 时）是 rootfs0 实体，故启动链合法", "E1 out_e1_inventory.json；E2 by_source：rootfs0-real 453/752、rfs2(挂载后) 123/752", "◆", "failure;dangling;bootstrap")
add("WF15", 7, X, "LINUX", "fs", "缺失 MTK 工具", "/usr/pvc/bin", "", "", "",
    "", "", "wmt_tool 缺失", "wmt_tool / wmt_launcher_sdio / mtkbt / bt_drv 在 rootfs0/rootfs1 均不存在；引用它们的 wifidevrestart(6处)/btteststart(3处)/wifidevstop 属 MTK Wi-Fi 机型分支，本机 wifi 为 QCA/Atheros（lib/firmware/ar3k + wlan_org）⇒ 这些脚本在本机型必然 exec 失败", "E2 out_e2_script_cmds.csv（missing）；E1 out_e1_inventory.json（无对应 inode）", "◆", "failure;mtk;wifi")
add("WF15", 7, X, "LINUX", "fs", "缺失 start-stop-daemon", "/sbin", "", "", "",
    "", "", "-", "start-stop-daemon 在 rootfs0/1 均不存在（rootfs0 /sbin 实体只有 agetty/finit/ifdown/ifup/init/killall5 + kmod 链接）；引用它的 8 处（lighttpd/fuse 等）在 V2.7 上走 fallback 分支", "E2 out_e2_script_cmds.csv（missing=start-stop-daemon）；E1 inode 表", "◆", "failure;start-stop-daemon")
add("WF15", 7, X, "LINUX", "fs", "NAND/mtd 节点", "/dev/mtdblock0", "", "", "",
    "", "31:0", "b", "rootfs0 启动设备 = /dev/mtdblock0（slram0 分区）；/dev/mtdblock1 = rfs2 分区（netstart 挂载 /mnt/rfs2）；/dev/mtd0..3 = mtdchar（90:0/2/4/6），其背后是 slram（RAM），不是真 NAND。`/dev/nvmd0`（125:0, 0666）节点身份未定：旧口径称 NAND 写面，06 域 nvmd.ko 显示为 XQD/CFexpress；节点绑定 ○，禁写红线不变（C21）。", "E1 out_e1_devnodes.csv；R500 §2.1；AGENTS 红线", "◆", "mtd;slram;nvmd;storage")
add("WF15", 7, X, "LINUX", "init", "S02 的 PATH", "", "1", "", "",
    "PATH=/bin:/sbin:/usr/bin:/usr/sbin", "", "", "S02-mount 第 17 行 export PATH=/bin:/sbin:/usr/bin:/usr/sbin（不含 /usr/pvc/bin）⇒ 49 个脚本里的裸命令名只能解析 rootfs0 的 /bin,/sbin（及其符号链接链）；要用 /usr/pvc/bin 的程序必须 cd 后 ./name 或绝对路径", "E1 out_e1_scripts/etc_init.d_S02-mount 第 17 行；E2 resolve_cmd PATH 口径", "◆", "failure;path;scripts")
add("WF15", 7, X, "LINUX", "proc", "进程守护", "", "", "", "",
    "", "", "pgrep", "nwa 的 dev_stop 用 pgrep+kill；net 只 fork 不守护（SIGCHLD 仅回收）；psm/link 用 system/popen 调外部命令但不统一托管 ⇒ 守护是分布式的，无 systemd/init 级 restart", "E2 out_e2_nwa_wrapper.csv；E2 net .text；E1 无 systemd", "◇", "failure;supervision")

# ---------------- 差分 ----------------
add("WF15", 8, V, "LINUX", "diff", "init.d 脚本", "", "49", "", "",
    "", "", "V2.6→V2.7 全同", "V2.6→V2.7：/etc/init.d 下 49 个脚本内容全部相同（逐文件 sha256 比较），启动链脚本层零变化", "E1 out_e1_initd.csv + v26_r0_x/v27_r0_x 逐文件 sha256", "◆", "diff;initd;v26")
add("WF15", 8, V, "LINUX", "diff", "关键二进制", "", "", "", "",
    "", "", "4 变 2 同", "V2.6→V2.7 关键二进制/模块 8 个里 6 变 2 同：变更 = init.sysvinit(36,248B)/dfs(481,832B)/iefwcpuiccdrv.ko(30,872B)/iefwcpuicsmdrv.ko(15,360B)/sdd.ko(459,896B)/pvc_eepromdrv.ko(11,592B)；相同 = nwa(18,912B)/finit(10,408B)", "E1 inode 表 + 逐文件 sha256（v26_r0_x vs v27_r0_x）", "◆", "diff;binaries;v27")

# ---------------- WF15 设备节点 ----------------
add("WF15", 9, D, "LINUX", "dev", "/dev 总数", "", "121", "", "",
    "", "", "", "/dev 是 squashfs 静态 inode 共 121 个字符/块设备节点（非 devtmpfs）；其中 39 个 0666、3 个 0660、9 个 0640、3 个 0644、67 个 0600", "E1 out_e1_devnodes.csv（逐节点）；R139 复核一致", "◆", "dev;static;inventory")
add("WF15", 9, D, "LINUX", "dev", "/dev/icc0..15", "", "16", "", "",
    "c 123:0..15", "", "0666", "/dev/icc0..15 = c 123:0..15 0666；但驱动只注册 7 个 cdev（minor 0..6），icc7..15 为死节点（open=-ENXIO）；ICC 通道类型 u16 低 6 位 unit 1..6", "E1 out_e1_devnodes.csv；K out_e3_fops；R145 §2.1", "◆", "icc;nodes;dead")
add("WF15", 9, D, "LINUX", "dev", "/dev/icsm", "", "1", "", "",
    "c 124:0", "", "0644", "/dev/icsm = c 124:0 0644，共享块分配器；与 /dev/mem 配合 mmap 数据面", "E1 out_e1_devnodes.csv；09b §7.2", "◆", "icsm;node")
add("WF15", 9, D, "LINUX", "dev", "/dev/scullp0", "", "1", "", "",
    "c 231:0", "", "0666", "/dev/scullp0 = c 231:0 0666，任意物理内存 R/W（ioctl 100-103），任何 uid 可开", "E1 out_e1_devnodes.csv；K out_e3_dis_scullp.txt；R139", "◆", "scullp;node;rw")
add("WF15", 9, D, "LINUX", "dev", "/dev/pvc_eeprom", "", "1", "", "",
    "c 260:0", "", "0660", "/dev/pvc_eeprom = c 260:0 0660；ioctl 0xC0205E01 回传 4 个物理地址（地址 oracle）", "E1 out_e1_devnodes.csv；K out_e3_ioctl_cmds.csv；R139", "◆", "eeprom;node;oracle")
add("WF15", 9, D, "LINUX", "dev", "/dev/usb_mem0", "", "1", "", "",
    "c 240:0", "", "0666", "/dev/usb_mem0 = c 240:0 0666；ioctl 0x10000000 = kmalloc+回传 phys；0x10000001 = 按 phys 任意 kfree（double-free 面）", "E1 out_e1_devnodes.csv；K out_e3_ioctl_cmds.csv（usb_mem imm 0x10000000）", "◆", "usb_mem;node;abuse")
add("WF15", 9, D, "LINUX", "dev", "/dev/g_ms*,/dev/ttyGS,/dev/exmem", "", "", "", "",
    "232:0/233:0/242:0/1:12", "", "0666/0666/0666/0644", "g_ms=232:0、g_ms_p2=233:0、ttyGS=242:0 为 gadget 面（0666）；exmem=1:12 0644（需 CAP_SYS_RAWIO）；usbd 通过 /dev/g_ms 私有 ioctl 0x67xx", "E1 out_e1_devnodes.csv；09b §6", "◆", "usb;gadget;exmem")

# ---------------- WF15 内核面 ----------------
add("WF15", 10, K, "LINUX", "kernel", "iefwcpuiccdrv fops", "0x18(.rodata)", "0x100", "", "",
    "slot +0x48", "", "0x1944", "iccdrv_fops（.rodata+0x18）字段：read=.text+0x1d24、write=.text+0x1bcc、poll=.text+0x1b6c、unlocked_ioctl=.text+0x1944、open=.text+0x16c8、release=.text+0x1810", "K out_e3_fops.csv；E3 out_e3_dis_iefwcpuiccdrv.txt", "◆", "icc;fops;handler")
add("WF15", 10, K, "LINUX", "kernel", "icc ioctl 命令面", "0x1944", "", "", "",
    "0x5C01/0x5C02/0xC0085C03/0x5C04/0x5C05", "", "", "ICC ioctl 分派（.text+0x1944）：0x5C01 把用户 u32 写入设备+0x04；0x5C02 写设备+0x08；0xC0085C03 copy_from_user 8 B 解出 CPU id(2 bits)+unit，与 MPIDR_EL1&3 比较回 bool；0x5C04/0x5C05 直接返回 0；其余返回 -ENOTTY(-25)", "K out_e3_ioctl_cmds.csv（imm 0x5c01..0x5c05/0xc008）+ out_e3_dis 0x1944–0x1b60", "◆", "icc;ioctl;dispatch")
add("WF15", 10, K, "LINUX", "kernel", "nwa 0x5C07", "", "", "", "",
    "0x5C07", "", "-ENOTTY", "nwa 直发的 ioctl 0x5C07 不在 iccdrv 分派表（5C01/02/03/04/05 + default）内 ⇒ 必然返回 -ENOTTY；07-sw §11 的未决项由此收口", "K out_e3_ioctl_cmds.csv；E2 ioctl 常量扫描（nwa 0x403184）", "◆", "icc;0x5C07;errata")
add("WF15", 10, K, "LINUX", "kernel", "icsm ioctl 命令面", "0x4bc", "", "", "",
    "0xC0205D01/0x40205D02/0x40085D03", "", "", "icsm ioctl 分派（.text+0x4bc）：0x40085D03 分配块、0xC0205D01 取 32 B 描述符、0x40205D02 释放块（与 libiefwcpu 用户态常量逐位一致）", "K out_e3_ioctl_cmds.csv（icsm mov/movk 0x5d01/02/03）", "◆", "icsm;ioctl")
add("WF15", 10, K, "LINUX", "kernel", "pvc_eeprom ioctl", "0x8", "", "", "",
    "0xC0205E01", "", "", "pvc_eepromdrv unlocked_ioctl = .text+0x8；唯一命令 0xC0205E01（用户态 4 个 PA 回传口径复核一致）；另出现 0x10400000/0x10000000 等寄存器访问常量", "K out_e3_fops.csv/out_e3_ioctl_cmds.csv", "◆", "eeprom;ioctl")
add("WF15", 10, K, "LINUX", "kernel", "scullp ioctl", "0x3fc", "", "", "",
    "100..103", "", "0x64..0x67", "scullp_ioctl @.text+0x3fc：sub w2,w1,#0x64; cmp #3; b.hi default ⇒ 仅接受 100/101/102/103（0x64..0x67），跳表分派（adr+ldrh）", "K out_e3_dis_scullp.txt（0x424–0x444）；R139 §4.1", "◆", "scullp;ioctl;100-103")
add("WF15", 10, K, "LINUX", "kernel", "ICC 头/ring", "0x9c", "", "", "",
    "u16 type; u32 len; ring stride 0x18", "", "PA 0x4_00100018", "Cpu_Icc_core_Write 校验头 u16：top2=CPU(0..3)，low=unit(1..6)（0x0001–0x0006/0x4001–0x4006/0x8001–0x8006/0xC001–0xC006）；len = [hdr+4]；按 MPIDR_EL1&3 选 ring；ring 条目 0x18 B、状态字段 +0x10、基址 PA 0x4_00100018", "K objdump iefwcpuiccdrv.ko .text 0x9c–0x280（E3 反汇编窗口）", "◆", "icc;header;ring;dma")
add("WF15", 10, K, "LINUX", "kernel", "ipcufs 函数面", "", "", "", "",
    "ipcufs_*", "", "", "ipcufs 为内核 builtin：kallsyms 有 ipcufs_mount/ipcufs_transfer/ipcufs_direct_IO/ipcufs_readpage；DT snipcufs_rtos@0 reg=<0x4 0xac000008 0x0 0x1000>；用户态 38 个二进制 + 全部 .ko 搜 ipcufs/mount -t ipcufs 0 命中 ⇒ 默认不挂载", "E4 out_e4_kernel_syms.csv（ipcufs 符号）；DTB devicetree.dts；09b §7.5", "◆", "ipcufs;builtin;unused")
add("WF15", 10, K, "LINUX", "kernel", "icc 驱动加载", "", "", "", "",
    "S03→/etc/modules", "", "vermagic 4.19.124", "iefwcpuiccdrv.ko/iefwcpuicsmdrv.ko 由 S03 的 modprobe 加载（/etc/modules 第 1/2 行）；CONFIG_MODULE_SIG 未开 ⇒ 任意 .ko 可 insmod（finit /etc/early-modules 亦是裸 load）", "E1 etc_modules/S03；E1 initd 清单；R500 §1.4（finit syscall 273）", "◆", "modules;signature;load")

# ---------------- WF17 服务模式 ----------------
add("WF17", 11, M, "HOST", "usb", "04DA:2370 设备描述符", "", "18", "", "",
    "bcdUSB", "16", "0x210", "服务模式设备 04DA:2370：bcdUSB=0x210(2.10)、class/sub/proto=0/0/0、bMaxPacketSize0=64；产品串匹配 DC-S5M2X 后主机才继续", "E5 out_e5_summary.json service_desc；PKG/11_真机服务模式/service_desc.txt；common.py Link 校验", "◆", "service;descriptor;2370")
add("WF17", 11, M, "HOST", "usb", "接口 FF/A0/B0", "", "", "", "",
    "class=0xFF sub=0xA0 proto=0xB0", "", "", "config1（39 B，attr=0x80 总线供电 250 mA）与 config2（39 B，attr=0xC0 自供电 0 mA）各 1 个接口：class=0xFF/sub=0xA0/proto=0xB0（厂商私有）；3 个端点：0x01 bulk OUT 512、0x81 bulk IN 512、0x82 int IN 64/interval 16", "E5 out_e5_summary.json service_desc；service_desc.txt 原文", "◆", "service;interface;FFA0B0;endpoints")
add("WF17", 11, T, "HOST", "usb", "事务骨架", "", "", "", "",
    "ctrl 0x40 wIndex 0/1", "", "", "每事务：ctrl(bmRequestType=0x40,bRequest=0,wValue=0,wIndex=0) → bulk OUT EP1 送帧 → ctrl(wIndex=1) → bulk IN EP81 读 1 B 类型 → ctrl(wIndex=1) → bulk IN 读整帧（0x5C 1030 B / 其余 16 B）", "work/dumpprep/tools/common.py _xfer（L88–L98）；work/el3warm/el3warm.py read48", "◆", "service;transport;ctrl;bulk")
add("WF17", 11, T, "HOST", "usb", "0x9B 读 2B 帧", "", "16", "", "",
    "+0+1+2+3", "8b×16", "08 00 FF 9B", "0x9B：16 B 帧 = 08 00 FF 9B | addr[4:8] u32LE | 0 | csum@14=sum(f[1:14])&0xFF | 0；应答 16 B：type=0x08、rx[3]=0x36、value=rx[4]|rx[5]<<8、rx[14]=csum、rx[15]=0", "common.py frame9b/read16（L50–L60, L122–L131）；E5 replies t=8 code=54 ×33", "◆", "service;0x9B;frame")
add("WF17", 11, T, "HOST", "usb", "0x9C 写 2B 帧", "", "16", "", "",
    "+0..+3", "8b×16", "08 00 FF 9C", "0x9C：16 B 帧 = 08 00 FF 9C | addr[4:8] | value[8:10] u16LE | 0 | csum@14；应答 type∈{0x08,0x01}、rx[3]∈{0,1}；服务模式 handler 对背靠背写会 wedge ⇒ 3 ms/半字", "common.py frame9c/write16；el3warm.py pace_w=0.003；R210 §2.6", "◆", "service;0x9C;frame;wedge")
add("WF17", 11, T, "HOST", "usb", "0x5C 页读帧", "", "1030", "", "",
    "+0..+3", "8b×1030", "01 00 FF 5C", "0x5C：1030 B 帧 = 01 00 FF 5C | addr[4:8] | addr+1024[8:12] | …0 | csum@1028=sum(f[1:1028])&0xFF | f[1029]=0；addr 必须 1 KiB 对齐；应答 1030 B：type=0x01、rx[1:4]=00 FF 05、payload rx[4:1028]", "common.py frame5c/read1k（L62–L72, L146–L156）；R37 §1.2；E5 batch 对齐错误原文", "◆", "service;0x5C;page;frame")
add("WF17", 11, T, "HOST", "usb", "0x48 读 4B 帧", "", "16", "", "",
    "+0..+3", "8b×16", "08 00 FF 48", "0x48：16 B 帧 = 08 00 FF 48 | 00 03 [4:6] | addr64LE[6:14] | csum@14 | 0；应答 rx[3]=0x49、数据 rx[5:9]（4 B）、rx[14]=csum、rx[15]=0；地址为 64 位 PA", "el3warm.py read48（L150–L170）；E5 replies t=8 code=73 ×4955", "◆", "service;0x48;snap;frame")
add("WF17", 11, T, "HOST", "usb", "0x4A 写帧", "", "16/106", "", "",
    "+0..+3", "", "08 00 FF 4A", "0x4A：16 B 帧 = 08 00 FF 4A | 01 01 | addr32[6:10] | value32[10:14] | csum@14 | 0；另有 106 B class-5 变体；应答 type=0x08/code=0x01（ack）", "R440 §二；E5 frames 16B=11086/106B=520；E5 ops w4a=6023", "◆", "service;0x4A;write;frame")
add("WF17", 11, T, "HOST", "usb", "应答类型字节", "", "", "", "",
    "", "", "0x08/0x01", "bulk IN 第一包 1 B = 后续帧类型：16 B 应答恒 0x08，0x5C 应答 0x01；主机按此选长度（16 vs 1030）", "common.py _xfer/read16/read1k", "◆", "service;reply;type")
add("WF17", 11, T, "HOST", "usb", "应答码统计", "", "", "", "",
    "rx[3]", "", "0x36/0x49/0x05/0x01", "83 个历史会话 / 13,840 条事务（命令帧 11,606 = 16 B×11,086 + 106 B×520；另有 2,234 个 1 B 类型读）实测：r48 应答 code=0x49(4955)、0x9B 应答 code=0x36(33)、写 ack code=0x01(6618)；0x5C 应答头 00 FF 05；tx 帧与 16 B 应答逐条 csum 复核 0 失败", "E5 out_e5_summary.json（frames/replies/sessions）", "◆", "service;reply;evidence")

# ---------------- 预算 ----------------
add("WF17", 12, Q, "HOST", "budget", "会话预算", "", "", "", "",
    "", "", "420", "lumixctl.Session 预算 420 请求：0x5C 每页 1 请求、0x9C 每半字 2 请求、0x5C 读上限 420 页=430,080 B/会话；与 459 §2/448 §2 真机只读手册口径一致；超预算抛 OutOfBudget（工具侧，不是相机侧强制）", "work/ctl/lumixctl.py BUDGET=420 与 _charge/write32 计数（L40–L90）", "◆", "budget;420;session")
add("WF17", 12, Q, "HOST", "budget", "0x48 会话 cap", "", "", "", "",
    "", "", "190", "el3warm.Cam cap48=190：0x48 每帧 4 B ⇒ 760 B/会话（保守 cap）；到 cap 抛 CameraError 要求重进服务模式；固件侧 handler 每会话约 190–300 帧（R240/255），按 420 预算理论上限 ≈1.7 KB（459 §2）", "work/el3warm/el3warm.py __init__(cap48=190)+read48 计数；模块 docstring", "◆", "budget;cap48;190")
add("WF17", 12, Q, "HOST", "budget", "写节奏（0x9C）", "", "", "", "",
    "", "", "3 ms/半字", "0x9C 背靠背写会 wedge handler：el3warm 对每个半字 sleep 3 ms；lumixctl 按 16 B 块 + 0.5 s 间隔 + 每块计 16 请求", "el3warm.py pace_w=0.003；lumixctl.py write_bytes_paced(chunk=16,pause=0.5)", "◆", "budget;pace;wedge")
add("WF17", 12, Q, "HOST", "budget", "EL3 桩安装预算", "", "", "", "",
    "", "", "588 B", "v4 桩 588 B：294 个半字写、36 个 16 B 块块、按 0.5 s 块间隔 ≈18 s 墙钟；装完读 1 页校验（1 请求）+ 回读 switch（0x0820CC2C）4 请求", "lumixctl.py cmd_install + BUDGET 计费；R430 v4 真机验证", "◆", "budget;stub;install")
add("WF17", 12, Q, "HOST", "budget", "页面读取实测", "", "", "", "",
    "", "", "30 行", "交付包 batch_log1–3 共 30 条页读记录（每条 1024 B，地址覆盖 DISP 0x1648xxxx、ISP 0x16xxxxxx、DRAM 0x0DFFxxxx/0x0D15xxxx/0x0E200000 等）；含 1 条对齐拒绝错误原文", "E5 out_e5_batch.csv；PKG/11_真机服务模式/batch_log*.txt（UTF-16LE）", "◆", "budget;batch;page")
add("WF17", 12, Q, "HOST", "usb", "会话自动终止", "", "", "", "",
    "", "", "◇ 300 s 级", "服务模式会话有时限（超时相机关闭 USB/回正常模式）；工具侧靠 420/cap48 预算与重试 8 次自适应，不依赖固定秒数；具体阈值未从固件直证", "R210 §2.3；lumixctl retries=8；E5 无时间戳字段", "◇", "budget;timeout;session")

# ---------------- EL3 桩 (引用 09l + 工件) ----------------
add("WF17", 13, L, "EL3", "fw", "EL3 写桩入口", "", "", "", "",
    "0x0820CC2C", "", "0xFC64→0x97FF", "EL3 写桩经服务模式 0x9C 写入：桩本体 PA 0x0820C300（588 B），开关字 PA 0x0820CC2C 原厂 0xFC64（OFF），打桩后变 0x97FF；SMC 分派 0x0820BDBC", "R427/R430；work/sdsafe/stub_v4_0820c300.bin；lumixctl.py SWITCH/STUB_BASE", "◆", "el3;stub;switch")
add("WF17", 13, L, "EL3", "fw", "邮箱布局", "", "", "", "",
    "MB=0x08404F00", "", "REQ/SEQ/STATUS/DONE", "写桩邮箱 PA 0x08404F00：+0x00 REQ、+0x04 SEQ、+0x08 STATUS、+0x0C DONE、+0x10 NDESC、+0x14 FLAGS、+0x18 APPLIED、+0x1C SKIPPED、+0x20/28 DSTMIN/MAX、+0x30/38 DSTMIN1/MAX1、+0x40 DESC 表（16 B/项）；NEWBUF=0x08405000、EXPBUF=0x08405400", "work/el3warm/el3warm.py 常量区（L41–L56）；09l §3.2", "◆", "el3;mailbox;layout")
add("WF17", 13, L, "EL3", "fw", "桩 v4 判据", "", "", "", "",
    "DONE", "", "0x5A5AA5A5", "判据：内存写序列 SEQ=1/STATUS=0/APPLIED=2/DONE=0x5A5AA5A5；写桩只写 DRAM（compare-before-write 门），不碰 NAND；本域只登记调试面，写入面红线见 AGENTS", "R427/R430；work/sdsafe/stub_v4_0820c300.bin sha256 9cd1f2ef…", "◆", "el3;done;magic")

# ---------------- UART/日志 ----------------
add("WF17", 14, A, "RTOS", "uart", "USIO 节点拓扑", "", "", "", "",
    "8×usio_uart", "", "", "DTB 有 8 个 usio_uart 节点（e700000..e700070，各 0x10 B，compatible=socionext,milbeaut-usio-uart）：仅 e700010 status=okay，其余 7 个（含 e700070）disabled；aliases serial0=e700010、serial1=e700070", "E4 out_e4_uart.csv；work/unpacked/dtb/devicetree.dts L349–L421, L1014–L1015", "◆", "uart;dts;usio")
add("WF17", 14, A, "LINUX", "uart", "ttyUSI0 注册", "", "", "", "",
    "e700010", "", "IRQ 0x132/0x13b", "e700010 = serial0/ttyUSI0，interrupts=<0 0x132 4 0 0x13b 4>（rx/tx，SPI 306/315、level high），clocks=<uclk48xi_div2>；出厂即注册（status okay）", "E4 out_e4_uart.csv；DTB devicetree.dts L357–L364", "◆", "uart;ttyUSI0;irq")
add("WF17", 14, A, "LINUX", "uart", "console=null", "", "", "", "",
    "bootargs", "", "console=null loglevel=0", "V2.7 DTB /chosen bootargs：rdinit=/sbin/finit root=/dev/mtdblock0 slram=… rootwait nr_cpu=1 nokaslr loglevel=0 console=null；stdout-path=serial1:115200n8 ⇒ 出厂内核无串口控制台输出（UART 物理静默）", "E4 out_e4_summary.json bootargs/stdout_path；DTB L1017–L1020；R500 §1.3", "◆", "uart;console;silent;errata")
add("WF17", 14, A, "LINUX", "uart", "uart_driver 结构", "", "64", "0xffffff8008d39c80", "",
    "cb9c80", "", "nr=4;major=0", "mlb_usio_uart_driver（VA 0xffffff8008d39c80 / file 0xcb9c80）：driver_name→\"mlb-usio-uart/"(+0x08)、dev_name→\"ttyUSI/"(+0x10)、nr=4(+0x20)、major=0/minor=0（动态分配）、cons→0xffffff8008d39b70(+0x28，其首字段 name=\"ttyUSI/" 的 console 结构）", "E4 out_e4_summary.json uart_driver/relocs；vmlinux Image + .rela.dyn", "◆", "uart;driver;struct;console")
add("WF17", 14, A, "LINUX", "uart", "tty major 246", "", "", "", "",
    "246:0-3", "", "", "运行时 /proc/tty/drivers = mlb-usio-uart /dev/ttyUSI 246 0-3 serial ⇒ 动态分配到的 major=246 与 rootfs 静态节点 246:0/1 一致（minor 0..3 中 0/1 有节点）", "R177 模拟器 shell 实测（/proc/tty/drivers 原文）；E1 out_e1_devnodes.csv 静态节点 246", "◆", "uart;major;246;tty")
add("WF17", 14, A, "LINUX", "uart", "ttyUSI1 潜伏 shell", "", "", "", "",
    "e700070", "", "disabled", "ttyUSI1 = serial1 = e700070（U-Boot FDT 的 stdout-path 同址）在 Linux DTB 里 disabled ⇒ finit 的 open(/dev/ttyUSI1)+execl(/bin/sh) 默认走不到；使能 serial1 并给第二 chardev 后模拟器实测 root shell（R177）⇒ 是潜伏后门而非死代码", "E4 out_e4_uart.csv；R135/R177；R139 §ttyUSI", "◆", "uart;ttyUSI1;latent;root")
add("WF17", 14, A, "LINUX", "log", "内核日志面", "", "", "", "",
    "loglevel=0", "", "", "出厂 loglevel=0 + console=null：printk 只进环形缓冲，无串口/持久化；/var/log 目录为空（仅 S02 在 rc.local 早期执行 dmesg > /var/log/dmesg、touch /var/log/wtmp），tmpfs 覆盖后 /var/log 位于内存", "E4 out_e4_logs.csv；E1 out_e1_scripts/etc_init.d_S02-mount；E1 /var 仅 7 个目录 0 文件", "◆", "log;dmesg;loglevel")
add("WF17", 14, A, "HOST", "debug", "USB-C 调试控制台（改装件）", "", "", "", "",
    "04da:2380", "", "", "既有真机实证（非本域重做）：自刷 UPD v9.3a(0x0361) 后相机枚举 04da:2380 ACM debug，/dev/cu.usbmodem1102 得 uid=0 shell；usbd 被 SIGSTOP 冻结、g1=[acm.DBG ffs.ptp]；属“改装固件”通道，不是原厂行为", "R511/R512（真机实测）；R500 §三；本域仅登记为调试面备选", "◇", "debug;usbc;root;modified-fw")

# ---------------- 安全姿态 ----------------
add("WF17", 15, G, "LINUX", "security", "SUID/SGID", "", "0", "", "",
    "", "", "0 个", "rootfs0/rootfs1 全量 986+547 个 inode：SUID=0、SGID=0（busybox.suid 名字保留但权限 0755，且 rootfs0 的 busybox.suid 是指向 /mnt/rfs2 的符号链接）", "E1 out_e1_inventory.json stats；out_e1_security.csv（0 条 SUID）", "◆", "security;suid;none")
add("WF17", 15, G, "LINUX", "security", "root 口令", "", "", "", "",
    "", "", "empty", "/etc/shadow：root 口令字段为空（无口令），daemon/bin/sys/…/nobody 为 disabled(*)，dhcp/messagebus 为 locked(!)；/etc/passwd root uid=0 shell=/bin/sh ⇒ 任何能起 shell 的通道都是 root（与 USB-C 控制台实测 uid=0 自洽）", "E1 out_e1_identity_summary.csv（仅字段摘要，不含哈希）；R511 id→uid=0", "◆", "security;shadow;root;empty")
add("WF17", 15, G, "LINUX", "security", "0666 设备面", "", "39", "", "",
    "", "", "0666", "39 个 0666 节点（另 3 个 0660、9 个 0640、3 个 0644、67 个 0600）：含 /dev/icc0..15、/dev/scullp0、/dev/sdd0/1、/dev/usb_mem0、/dev/g_ms*、/dev/nvmd0、/dev/wmtWifi、/dev/ttyGS —— 任意 uid 可打开跨核/存储/内存设备", "E1 out_e1_devnodes.csv；R139 §权限分布", "◆", "security;dev;0666")
add("WF17", 15, G, "LINUX", "security", "证书/私钥", "", "", "", "",
    "", "", "无预置私钥", "rootfs 未预置私钥：/etc/ssl 仅 openssl.cnf；证书面是运行期生成 —— make_cert_root/make_cert_server（rootfs0 脚本）+ psm 调 openssl 把 rca.pem/rca.key、server.pem 放 /tmp；frameio_root_certs.cer 只是公钥证书 1672 B", "E1 out_e1_security.csv；E1 /etc/init.d/make_cert_*；E2 psm openssl 站点", "◆", "security;cert;openssl;tmp")
add("WF17", 15, G, "LINUX", "security", "更新脚本", "", "", "", "",
    "", "", "0", "rootfs 内无固件更新脚本/更新器二进制入口：49 个 init.d 脚本无 upd/upgrade/flash 语义；UPD 解析在 loader1/compress_pr（另一域）。/lib/firmware 为外设固件（wlan/bt），不是系统更新面", "E1 out_e1_security.csv update-related 分类；E1 out_e1_initd.csv", "◇", "security;update;boundary")

# ---------------- 勘误/边界 ----------------
add("WF17", 16, H, "LINUX", "errata", "net 子进程数", "", "", "", "",
    "", "", "11≠10", "勘误：443 07-sw §WF15 写 net fork 10 子进程（picm link psm lvdp nws rtmp rtp rtsp linuxutil frameio）；实测 .data 表 11 项，缺列的 bt 也在表中（execl 第 6 项）", "E2 out_e2_net_children.csv（11 行）；本目录§3", "◆", "errata;net;children")
add("WF17", 16, H, "LINUX", "errata", "ttyUSI0=控制台", "", "", "", "",
    "", "", "console=null", "勘误/降级：443 07-sw 与 09l 写“UART ttyUSI0 @0xE700010 控制台”；V2.7 原厂 bootargs 是 console=null loglevel=0，ttyUSI0 只是注册的 serial0（okay），并非 console；成为控制台需改 bootargs（R521 模拟器用 console=ttyUSI0,115200n8 变体直证）", "E4 out_e4_summary.json；R521 §console 变体；07-sw §3", "◆", "errata;uart;console")
add("WF17", 16, H, "LINUX", "errata", "0xE700070 归属", "", "", "", "",
    "e700070", "", "serial1 disabled", "补充（非简单“旧记录已更正”）：0xE700070 确为 UART 实例（serial1/U-Boot stdout-path 目标），但 Linux DTB 把它 disabled、Linux 实际注册的是 e700010/ttyUSI0；两个地址都不是“写错”，分属 U-Boot 与 Linux 两个视图", "E4 out_e4_uart.csv；DTB aliases/stdout-path；R135/R185", "◆", "errata;uart;e700070")
add("WF17", 16, H, "HOST", "errata", "0x5C EP_IN 猜想", "", "", "", "",
    "EP_IN", "", "0x81", "勘误（对 R37 §1.3 的历史猜想）：实际可用 bulk IN 是 EP 0x81，0x82 是 interrupt IN（mps 64/interval 16）；ctrl 请求用 0x40+ wIndex 0/1 两级 prepare，不是 0x41 interface-recipient 的单一结论", "E5 service_desc（ep 0x82 attr=0x03）；common.py _xfer；R37 §1.3 对照", "◆", "errata;service;endpoint")
add("WF17", 16, H, "LINUX", "boundary", "本域边界", "", "", "", "",
    "", "", "", "边界：①USB 枚举/PTP 数据面归 06/08d 域（本域只写 usbd 的进程/服务/调试面）；②ipcufs 用户态消费者=0、是否零售机曾挂载 ○；③服务模式自动关机阈值未从固件直证（◇）；④EL3 桩逐条语义见 09l（305 行），本域只引用调用面", "本目录 README §边界；09l §3；06 域任务书", "◇", "boundary;scope")

W = ["rid", "workflow", "stage_seq", "stage", "lane", "layer", "component",
     "file_offset", "length", "va", "pa", "register", "bits", "value",
     "meaning", "evidence", "confidence", "tags"]

rows = []
for i, r in enumerate(R, 1):
    rows.append(["LD-%04d" % i] + r)
with open(OUT, "w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(W)
    w.writerows(rows)
from collections import Counter
c = Counter(r[16] for r in rows)
print("rows", len(rows), "conf", dict(c))
