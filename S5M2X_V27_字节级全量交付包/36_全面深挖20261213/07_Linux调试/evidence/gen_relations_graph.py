#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""gen_relations_graph.py —— 生成 relations.csv 与 graph.json（WF15/WF17）。

relations.csv 列固定：rid,subject,writer,reader,condition,evidence,confidence
一行一条「谁写 → 谁读 → 何时」，同 rid 可多行；rid 前缀 REL-。
graph.json：两张工作流（WF15/WF17），节点 rows[] 引用 rows.csv 的 LD-xxxx。
"""
import csv
import json
from pathlib import Path

OUT = Path(__file__).resolve().parent.parent
ROWS = list(csv.DictReader(open(OUT / "rows.csv", encoding="utf-8")))
RIDS = {r["rid"] for r in ROWS}

# (rid, subject, writer, reader, condition, evidence, confidence)
REL = [
    ("REL-0001", "rtos→linux 配置事件", "RTOS（ICC 写端，unit1）", "nwa（/dev/icc1 读端）",
     "开机后、Linux 起 nwa 时；事件 id 0x5004", "LD-0017/0018；out_e2_nwa_wrapper.csv", "◆"),
    ("REL-0002", "nwa→RTOS 回包", "nwa（CPU_Icc_Write）", "RTOS 事件循环",
     "netstart/usbdevstart/usbhostinit 执行完毕；buf[0]=0x5010 buf[4]=2", "LD-0018；objdump nwa 0x402094–0x4020B4", "◆"),
    ("REL-0003", "netstart 挂载 rfs2", "netstart（mount -t squashfs /dev/mtdblock1）", "usbd/psm/…（/mnt/rfs2 上的可执行文件）",
     "nwa 收到 0x5004 后第一条命令；挂载成功才可 exec /usr/pvc/bin/*", "LD-0003/0018；R500 §2.1", "◆"),
    ("REL-0004", "net 拉起应用进程", "net（fork+execl 11 项表）", "picm/link/psm/lvdp/nws/bt/rtmp/rtp/rtsp/linuxutil/frameio",
     "netstart 末尾 ./net&；CWD=/usr/pvc/bin，继承 LD_LIBRARY_PATH", "LD-0025；out_e2_net_children.csv", "◆"),
    ("REL-0005", "psm 按需拉起 PTP/云进程", "psm（execl/system）", "ptpip/dlna/overnat/ust/dhcpcd",
     "相机模式/网络事件触发（execl 站点已定位，触发条件未逐事件还原）", "LD-0028/0029；out_e2_exec_sites.csv", "◇"),
    ("REL-0006", "usbd 控制 gadget 生命周期", "usbd（system）", "/etc/init.d/usbdevicestop|usbdevicestart|usbgadget|usbhoststart|usbhoststop",
     "USB 角色切换/主机模式切换事件", "LD-0031；out_e2_exec_sites.csv（0x402130/0x4044F0/0x404544）", "◆"),
    ("REL-0007", "nwa 冻结进程再进睡眠", "nwa_execute_dev_stop（pgrep+kill）", "usbd/uha/bt/btproperty（被 SIGTERM 的进程）",
     "NET_EVT_LINUX_SUSPEND；每名最多 11×300 ms", "LD-0020/0022；out_e2_nwa_wrapper.csv", "◆"),
    ("REL-0008", "nwa 写 /sys/power/state", "nwa（system echo）", "kernel PM（/sys/power/state）",
     "睡眠/冻结分支：echo -n mem 或 echo freeze", "LD-0022；out_e2_exec_sites.csv 0x402138/0x402268", "◆"),
    ("REL-0009", "finit 写 initctl 命令面", "sysvinit（/dev/initctl 写端）", "finit（mkfifo /dev/initctl 读端）",
     "关机/重启：命令 1 → kill -1 → umount → remount ro → reboot(0x01234567)", "LD-0009；R500 §1.4", "◆"),
    ("REL-0010", "finit 挂载 tmpfs 配置目录", "finit/S02-mount（mount tmpfs）", "psm 等（读取 /usr/pvc/etc 配置）",
     "rc.local 早期；之后 /usr/pvc/etc 变为可写内存盘", "LD-0012；E1 S02-mount 第 34 行", "◆"),
    ("REL-0011", "S02 记录早期 dmesg", "S02-mount（dmesg > /var/log/dmesg）", "后续读 /var/log/dmesg 的人（无守护进程）",
     "rc.local 第一项；/var/volatile/log 随后被 tmpfs 覆盖为内存盘", "LD-0012；out_e4_logs.csv", "◆"),
    ("REL-0012", "icc 用户态→内核", "libiefwcpu（write(8 B 头+payload)）", "iefwcpuiccdrv（write 路径→ring）",
     "每个 ICC 事务；unit 由头 u16 低 6 位决定（1..6）", "LD-0057；09b §7.1 + 本轮内核反汇编", "◆"),
    ("REL-0013", "icc 内核→RTOS", "iefwcpuiccdrv（写 ring entry）", "RTOS ICC 收端（按 CPU id）",
     "ring entry 空闲（状态 +0x10 ≤0）且边界校验通过；ring 基址 PA 0x4_00100018", "LD-0057；objdump 0x9c–0x280", "◆"),
    ("REL-0014", "icsm 块交用户态", "iefwcpuicsmdrv（0xC0205D01 取 32 B 描述符）", "libiefwcpu CPU_Icsm_MemoryMap（/dev/mem mmap）",
     "调用方要 DMA 共享块时；描述符 +0x08 = PA、+0x10 = len", "LD-0054；09b §7.2", "◆"),
    ("REL-0015", "eeprom PA oracle", "/dev/pvc_eeprom ioctl 0xC0205E01", "libpvc_eeprom 调用方（拿到 4 个 PA）",
     "每次读数前；需 root/root:sys 组（0660）", "LD-0055；out_e3_ioctl_cmds.csv", "◆"),
    ("REL-0016", "scullp 任意物理读写", "/dev/scullp0 ioctl 100–103", "任何 uid 的调用进程（内核 VA/PA 转换与拷贝）",
     "设备 0666；无 capability 检查", "LD-0056/0089；out_e3_dis_scullp.txt", "◆"),
    ("REL-0017", "服务模式主机→相机命令", "host（bulk OUT ep0x01 16/1030 B 帧）", "服务模式 handler（loader1/EL3 侧）",
     "先 ctrl(0x40,wIndex=0) prepare；帧 csum 正确；0x5C 地址 1 KiB 对齐", "LD-0062/0063/0065；common.py _xfer", "◆"),
    ("REL-0018", "服务模式相机→主机应答", "服务模式 handler（bulk IN ep0x81）", "host（1 B 类型+整帧 + csum 校验）",
     "每个请求后；16 B（t=0x08）或 1030 B（t=0x01）", "LD-0068/0069；E5 replies 统计", "◆"),
    ("REL-0019", "0x9B/0x9C 半字访问", "host 0x9C 帧（value@[8:10]）", "相机内存（PA<4 GiB）",
     "0x9C 应答 rx[3]∈{0,1}；背靠背写会 wedge ⇒ 3 ms/半字", "LD-0064/0072；el3warm pace", "◆"),
    ("REL-0020", "0x5C 页读", "host 0x5C 1030 B 帧", "相机内存（1 KiB 对齐页）",
     "应答 00 FF 05 + 1024 B payload；1 请求/页", "LD-0065；out_e5_batch.csv", "◆"),
    ("REL-0021", "0x48 64-bit PA 读", "host 0x48 帧 addr64@[6:14]", "相机 64-bit PA 空间（4 B/帧）",
     "应答 rx[3]=0x49；cap 190 帧/会话", "LD-0066/0071；el3warm read48", "◆"),
    ("REL-0022", "0x4A 32-bit 写", "host 0x4A 帧（addr32@[6:10] value32@[10:14]）", "相机 32-bit 地址空间",
     "应答 rx[3]=0x01；106 B class-5 变体同理", "LD-0067；R440", "◆"),
    ("REL-0023", "EL3 桩安装", "host 0x9C 写 588 B 到 PA 0x0820C300", "EL3 分派器（0x0820CC2C switch 读到 0x97FF）",
     "0x5C 页校验一致；开关字由 0xFC64→0x97FF", "LD-0076/0077；R430", "◆"),
    ("REL-0024", "写桩触发与回读", "host 写 MB.REQ=SEQ=1 后拍照（SMC）", "EL3 写桩邮箱 0x08404F00（DONE=0x5A5AA5A5）",
     "一次会话只 arm 一次；DONE 判据 SEQ=1/STATUS=0/APPLIED=2/DONE", "LD-0077/0078；09l §3", "◆"),
    ("REL-0025", "UART 控制台输出", "kernel console（mlb_usio_console_write）", "ttyUSI0/e700010 物理串口（若 console=ttyUSI0）",
     "出厂 console=null ⇒ 不输出；改 bootargs 后生效", "LD-0080/0081；out_e4_summary.json", "◆"),
    ("REL-0026", "finit 潜伏 root shell", "finit（open /dev/ttyUSI1 + execl /bin/sh）", "e700070（serial1）上的操作者",
     "需 DTB serial1=okay 且 UART 通道存在；出厂 disabled", "LD-0008/0084；R177", "◆"),
]

with open(OUT / "relations.csv", "w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["rid", "subject", "writer", "reader", "condition", "evidence", "confidence"])
    for r in REL:
        w.writerow(r)

# ---------------- graph.json ----------------
def N(i, lane, seq, label, sub, addr, kind, rows):
    return {"id": "wf%s-%02d" % (i, seq), "lane": lane, "seq": seq, "label": label,
            "sub": sub, "addr": addr, "kind": kind, "rows": rows}


WF15 = {
    "workflow": "WF15",
    "title": "Linux 用户态：点火器→事件总线→进程树",
    "summary": "rootfs0 点火（init/finit/S02/S03/S10/nwa）→ RTOS 事件 0x5004 → netstart 挂 rfs2 → net 11 子进程 / usbd / dfs / uha；ICC/ICSM 内核面与悬空依赖、V2.6→V2.7 差分。",
    "lanes": ["HOST", "HW", "BOOTROM", "EL3", "RTOS", "LINUX", "USER", "STORAGE"],
    "nodes": [
        N("15", "LINUX", 1, "rootfs0 点火器", "238 实体 / 121 设备 / 540 链接", "PA 0x4_012A0000", "fw", ["LD-0001", "LD-0003"]),
        N("15", "LINUX", 2, "inittab→finit", "fini::sysinit:/sbin/finit", "0x401038", "fw", ["LD-0005", "LD-0007"]),
        N("15", "LINUX", 3, "rc.local→S02/S03/S10", "原厂仅 3 个 S 脚本", "", "fw", ["LD-0011", "LD-0012", "LD-0014"]),
        N("15", "LINUX", 4, "ICC/ICSM 驱动就绪", "S03 modprobe 2 个跨核驱动", "123:0/124:0", "fw", ["LD-0013", "LD-0059"]),
        N("15", "LINUX", 5, "nwa 事件总线", "ICC open 0xFFFFC001 → /dev/icc1", "0x40198C", "fw", ["LD-0016", "LD-0017", "LD-0018"]),
        N("15", "RTOS", 6, "RTOS 事件 0x5004", "NET_EVT_MODEL_CONFIG", "ICC unit1", "fw", ["LD-0018"]),
        N("15", "LINUX", 7, "nwa 执行 netstart", "mount rfs2 + ./net&", "0x402040", "fw", ["LD-0003", "LD-0018"]),
        N("15", "LINUX", 8, "net 11 子进程", "picm/link/psm/lvdp/nws/bt/…", ".data 0x411070", "fw", ["LD-0025"]),
        N("15", "LINUX", 9, "psm 控制面", "ptpip/dlna/overnat/ust + socket", "0x40465C", "fw", ["LD-0027", "LD-0028", "LD-0029"]),
        N("15", "LINUX", 10, "usbd 设备面", "system 控制 5 个 init.d 脚本", "0x401BCC", "fw", ["LD-0031"]),
        N("15", "LINUX", 11, "dfs 存储面", "rootfs0 内唯一存储实体", "0x401F8C", "fw", ["LD-0032"]),
        N("15", "LINUX", 12, "link/nws/uha/lvdp", "Wi-Fi/USB host/取景", "", "fw", ["LD-0033", "LD-0034", "LD-0035"]),
        N("15", "LINUX", 13, "suspend/resume", "dev_stop + /sys/power/state", "0x402310", "fw", ["LD-0022"]),
        N("15", "LINUX", 14, "失败分支", "rfs2 悬空/MTK 缺失/无守护", "", "fw", ["LD-0036", "LD-0037", "LD-0038"]),
        N("15", "LINUX", 15, "V2.6→V2.7 差分", "脚本 0 变/2 二进制+2 模块变", "", "fw", ["LD-0042", "LD-0043"]),
    ],
    "edges": [{"from": "wf15-%02d" % i, "to": "wf15-%02d" % (i + 1), "label": ""} for i in range(1, 15)],
}

WF17 = {
    "workflow": "WF17",
    "title": "调试与服务模式：04DA:2370 / EL3 写桩 / UART",
    "summary": "服务模式 USB 描述符(FF/A0/B0)→两级 prepare 事务→0x9B/0x9C/0x5C/0x48/0x4A 帧与预算→EL3 写桩邮箱；UART 8×USIO/ttyUSI0 驱动/console=null/两条调试通道；rootfs 安全姿态。",
    "lanes": ["HOST", "HW", "BOOTROM", "EL3", "RTOS", "LINUX", "USER", "STORAGE"],
    "nodes": [
        N("17", "HOST", 1, "服务模式入口", "04DA:2370 / bcdUSB 0x210", "04da:2370", "hw", ["LD-0060"]),
        N("17", "HOST", 2, "接口 FF/A0/B0", "EP 01/81/82", "iface0", "hw", ["LD-0061"]),
        N("17", "HOST", 3, "事务骨架", "ctrl 0x40×2 + bulk EP1/EP81", "", "hw", ["LD-0062"]),
        N("17", "HOST", 4, "帧格式", "0x9B/0x9C/0x5C/0x48/0x4A", "", "hw", ["LD-0063", "LD-0064", "LD-0065", "LD-0066", "LD-0067"]),
        N("17", "HOST", 5, "应答码", "0x36/0x49/0x05/0x01", "", "hw", ["LD-0069"]),
        N("17", "HOST", 6, "预算/节奏", "420 req / cap48 190 / 3 ms", "", "hw", ["LD-0070", "LD-0071", "LD-0072", "LD-0073"]),
        N("17", "EL3", 7, "EL3 写桩", "PA 0x0820C300 / switch 0x0820CC2C", "0x0820C300", "fw", ["LD-0076"]),
        N("17", "EL3", 8, "写桩邮箱", "0x08404F00 REQ/SEQ/STATUS/DONE", "0x08404F00", "fw", ["LD-0077"]),
        N("17", "EL3", 9, "DONE 判据", "0x5A5AA5A5 / APPLIED=2", "", "fw", ["LD-0078"]),
        N("17", "LINUX", 10, "USIO 8 节点", "仅 e700010 okay", "0xE700010", "fw", ["LD-0079", "LD-0080"]),
        N("17", "LINUX", 11, "ttyUSI0 驱动/console", "mlb-usio-uart/ttyUSI nr=4 major 246", "0xcb9c80", "fw", ["LD-0082", "LD-0083"]),
        N("17", "LINUX", 12, "console=null/loglevel=0", "出厂串口静默 + 日志面", "", "fw", ["LD-0081", "LD-0085"]),
        N("17", "LINUX", 13, "ttyUSI1 潜伏 shell", "serial1 disabled；使能即 root", "0xE700070", "fw", ["LD-0084"]),
        N("17", "LINUX", 14, "USB-C ACM 控制台", "改装件 v9.3a 04da:2380", "", "fw", ["LD-0086"]),
        N("17", "LINUX", 15, "安全姿态", "SUID 0/root 空口令/39×0666", "", "fw", ["LD-0087", "LD-0088", "LD-0089"]),
        N("17", "HOST", 16, "勘误/边界", "net 11 / console / EP 0x81 / 0x5C07", "", "fw", ["LD-0092", "LD-0093", "LD-0094", "LD-0095"]),
    ],
    "edges": [{"from": "wf17-%02d" % i, "to": "wf17-%02d" % (i + 1), "label": ""} for i in range(1, 16)],
}

graph = [WF15, WF17]
(OUT / "graph.json").write_text(json.dumps(graph, ensure_ascii=False, indent=1), encoding="utf-8")
print("relations", len(REL), "graph nodes", len(WF15["nodes"]) + len(WF17["nodes"]))
