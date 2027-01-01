#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""生成 analysis/443-deep-data/06-io/rows.csv（18 列，schema 同 443 交付包 05_数据/schema.md）。
本脚本只读本地工件；不连相机、不跑模拟器、不联网。
用法：python3 analysis/443-deep-data/06-io/evidence/gen_rows.py
"""
import csv
import os

HEADER = ["rid", "workflow", "stage_seq", "stage", "lane", "layer", "component",
          "file_offset", "length", "va", "pa", "register", "bits", "value",
          "meaning", "evidence", "confidence", "tags"]

ROWS = []


def R(rid, wf, seq, stage, lane, layer, comp, fo="", ln="", va="", pa="",
      reg="", bits="", val="", meaning="", ev="", conf="", tags=""):
    assert meaning and ev and conf, rid
    ROWS.append([rid, wf, str(seq), stage, lane, layer, comp, fo, ln, va, pa,
                 reg, bits, val, meaning, ev, conf, tags])


# ============================ WF12 存储 ============================
# --- DTB / DTS / defconfig ---
R("IO7-0001", "WF12", 1, "DTB 存储节点", "HW", "chip", "work/unpacked/dtb/devicetree.dts",
  "", "", "", "", "0x19830000", "[31:0]",
  "compatible=socionext,milbeaut-m20v-sdhci-3.0; reg=0x4000; IRQ=186",
  "运行期 DTB 只有 mmc0@0x19830000 一个 SDHCI 主机（sdhci-3.0/UHS-I 变体），无其它 MMC 主机",
  "work/unpacked/dtb/devicetree.dts:514-524", "\u25c6", "dtb;sdhci;mmc0")
R("IO7-0002", "WF12", 1, "DTB 存储节点", "HW", "board", "work/unpacked/dtb/devicetree.dts",
  "", "", "", "", "0x19830000", "clocks=<CCU 4>,<CCU 3>",
  "clock-names=core/iface; bus-width=4; status=okay",
  "mmc0 时钟来自 CCU 0xD152000 的 gate 4/3，4 位总线，节点启用",
  "work/unpacked/dtb/devicetree.dts:514-524", "\u25c6", "dtb;clock;mmc0")
R("IO7-0003", "WF12", 1, "DTB 存储节点", "HW", "board", "work/unpacked/dtb/devicetree.dts",
  "", "", "", "", "0x19830000", "property", "sd-uhs-sdr25; max-clock-with-jitter",
  "运行期 DTB 相对 GPL DTS 多出 sd-uhs-sdr25 与 max-clock-with-jitter 两个属性",
  "work/unpacked/dtb/devicetree.dts:522-523 vs GPL dtsi:664-672（后者无这两项）", "\u25c6",
  "dtb;uhs;clock")
R("IO7-0004", "WF12", 1, "Linux 根文件系统视图", "LINUX", "kernel", "GPL DTS chosen/bootargs",
  "", "", "", "0x4_012A0000/0x4_016A0000", "slram0/slram1", "[31:0]",
  "root=/dev/mtdblock0; slram0=0x4012A0000+0x400000; slram1=0x4016A0000+0x2060000",
  "Linux root 是 loader1 预载到 DRAM 的 slram MTD 窗口（RAM），不是 NAND 上的 rootfs",
  "work/oss/panasonic/linux-4.19.124/arch/arm64/boot/dts/socionext/pvc04v-MC8223X.dts:30", "\u25c6",
  "bootargs;slram;rootfs")
R("IO7-0005", "WF12", 1, "NAND 与 Linux 边界", "HW", "chip", "work/unpacked/dtb/devicetree.dts",
  "", "", "", "", "0x19800000/0x19000000", "[31:0]", "status=disabled; compatible=cdns,hp-nfc",
  "NAND 控制器节点在运行期 DTB 中 status=disabled（reg/sdma 两窗口仍存在）",
  "work/unpacked/dtb/devicetree.dts:526-543", "\u25c6", "nand;dtb;disabled")
R("IO7-0006", "WF12", 1, "NAND 与 Linux 边界", "HW", "chip", "GPL dtsi nand 节点",
  "", "", "", "", "0x19800000+0x10000", "[31:0]",
  "ecc-sec-size=1024; IRQ=199; reset=M20V_NAND_RESET; cdns,board-delay-ps=4830",
  "GPL DTS 定义同一 NAND 控制器；发行版把 status 改为 disabled 后才用于真机",
  "work/oss/panasonic/linux-4.19.124/arch/arm64/boot/dts/socionext/pvc04v-MC8223X.dtsi:709-726", "\u25c6",
  "nand;dtb")
R("IO7-0007", "WF12", 1, "NAND 与 Linux 边界", "LINUX", "kernel", "pvc04v_MC8223X_defconfig",
  "", "", "", "", "", "", "CONFIG_MTD_NAND_CDN_HPNFC=y; CONFIG_MTD_NAND_CADENCE=y",
  "Cadence HP-NFC NAND 驱动编进内核，但 DTB 节点 disabled ⇒ 驱动不会 probe 真实 NAND",
  "work/oss/panasonic/linux-4.19.124/arch/arm64/configs/pvc04v_MC8223X_defconfig:153-160", "\u25c6",
  "nand;defconfig")
R("IO7-0008", "WF12", 1, "Linux 根文件系统视图", "LINUX", "kernel", "pvc04v_MC8223X_defconfig",
  "", "", "", "", "", "", "CONFIG_MTD_SLRAM=y; CONFIG_MTD_BLOCK=y",
  "slram+block 使 DRAM 窗口可作 /dev/mtdblock0/1：rootfs0/rootfs1 均从 RAM 挂载",
  "work/oss/panasonic/linux-4.19.124/arch/arm64/configs/pvc04v_MC8223X_defconfig:150-159,478", "\u25c6",
  "slram;mtdblock;defconfig")
R("IO7-0009", "WF12", 2, "UHS-II 控制器布局", "HW", "chip", "GPL dtsi sd1/sd2 注释节点",
  "", "", "", "", "0x19820000/0x19828000/0x19824000/0x1982c000", "[31:0]",
  "sd1 reg=<0x19820000 0x4000>,<0x19828200 0x200>,<0x19828000 0x200>; sd2 对应 0x19824000/0x1982c200/0x1982c000",
  "GPL DTS 里两个 UHS-II 主机节点（sdhci-4.0，reg-names=uhs1/uhs2/uhs2_sn）被整段注释 → Linux 不绑定，改由 sdd.ko 驱动",
  "work/oss/panasonic/linux-4.19.124/arch/arm64/boot/dts/socionext/pvc04v-MC8223X.dtsi:674-706", "\u25c6",
  "uhs2;dtb;sdd")
R("IO7-0010", "WF12", 2, "UHS-II 控制器布局", "HW", "board", "GPL dtsi sd1 注释节点",
  "", "", "", "", "", "", "sd40_enable; uhs2-power-limit=<4> 注释 0:0.72W(default) 1:1.44W 4:1.80W",
  "UHS-II 相关板级属性（sd40_enable、UHS2 功率上限）在注释文本中给出取值语义",
  "work/oss/panasonic/linux-4.19.124/arch/arm64/boot/dts/socionext/pvc04v-MC8223X.dtsi:675-685", "\u25c6",
  "uhs2;power;dtb")
R("IO7-0011", "WF12", 2, "UHS-II 控制器布局", "HW", "chip", "work/unpacked/dtb/devicetree.dts",
  "", "", "", "", "pinctrl@d151000", "interrupt-names",
  "uhs1-1,uhs1-2,uhs2-1,uhs2-2 -> IRQ 0xbd/0xc0/0xc2/0xc5",
  "运行期 DTB 的 pinmux 仍保留 UHS-II 卡检测中断命名，说明板级走线存在（即使 Linux 主机节点被注释）",
  "work/unpacked/dtb/devicetree.dts:423-435", "\u25c6", "uhs2;gpio;irq")

# --- sdd.ko 直接寄存器面 ---
R("IO7-0012", "WF12", 3, "sdd.ko 寄存器窗口", "LINUX", "driver",
  "rootfs0:/lib/modules/4.19.124/extra/sdd.ko (MD_SD1_Reg_Init)",
  "0x17158", "0x254", "", "", "0x19820000", "[31:0]", "ioremap(0x19820000,0x254,prot)",
  "sdd.ko 为 SD 通道 1 直映射 0x19820000 共 0x254 B（UHS-I host 寄存器区），不经 Linux MMC 核心",
  "work/unpacked/kernel/modules/sdd.dis:28429-28431; evidence/e2-sdd-windows.txt", "\u25c6",
  "sdd;ioremap;sd1")
R("IO7-0013", "WF12", 3, "sdd.ko 寄存器窗口", "LINUX", "driver",
  "rootfs0:/lib/modules/4.19.124/extra/sdd.ko (MD_SD1_Reg_Init)",
  "0x170fc/0x17104", "0x324", "", "", "0x19828000", "[31:0]", "ioremap(0x19828000,0x324,prot)",
  "SD 通道 1 另映射 0x19828000 共 0x324 B（UHS-II link/PHY 寄存器），与 GPL DTS 的 uhs2 window 对应",
  "work/unpacked/kernel/modules/sdd.dis:28401-28404; evidence/e2-sdd-windows.txt", "\u25c6",
  "sdd;ioremap;uhs2")
R("IO7-0014", "WF12", 3, "sdd.ko 寄存器窗口", "LINUX", "driver",
  "rootfs0:/lib/modules/4.19.124/extra/sdd.ko (MD_SD2_Reg_Init)",
  "0x2409c/0x240a4", "0x324", "", "", "0x1982C000", "[31:0]",
  "mov x0,#0xc000 + movk #0x1982,lsl16 -> ioremap(0x1982C000,0x324,prot)",
  "sdd.ko SD 通道 2 的 UHS-II 寄存器窗口 = 0x1982C000（0x324 B），与 GPL DTS sd2 的 uhs2/uhs2_sn 三元组对应",
  "work/unpacked/kernel/modules/sdd.dis:44253-44261; evidence/e2-sdd-windows.txt", "\u25c6",
  "sdd;ioremap;sd2;uhs2")
R("IO7-0015", "WF12", 3, "sdd.ko 寄存器窗口", "LINUX", "driver",
  "rootfs0:/lib/modules/4.19.124/extra/sdd.ko (MD_SD2_Reg_Init)",
  "0x240f8/0x24100", "0x254", "", "", "0x19824000", "[31:0]",
  "mov x0,#0x4000 + movk #0x1982,lsl16 -> ioremap(0x19824000,0x254,prot)",
  "sdd.ko SD 通道 2 的 UHS-I host 主窗口 = 0x19824000（0x254 B），与 SD1 的 0x19820000 同构",
  "work/unpacked/kernel/modules/sdd.dis:44281-44289; evidence/e2-sdd-windows.txt", "\u25c6",
  "sdd;ioremap;sd2")
R("IO7-0016", "WF12", 3, "sdd.ko 寄存器窗口", "LINUX", "driver",
  "sdd.ko Register_Access_Init misc_top", "0x185c0/0x185c4", "0x800", "", "",
  "0xD150000", "[31:0]", "ioremap(0xD150000,0x800)",
  "sdd.ko 直映射 misc_top 0xD150000（0x800 B）用于 SD 顶层控制/桥接寄存器",
  "work/unpacked/kernel/modules/sdd.dis:30098-30105; evidence/e2-sdd-windows.txt", "\u25c6",
  "sdd;ioremap;misc")
R("IO7-0017", "WF12", 3, "sdd.ko 寄存器窗口", "LINUX", "driver",
  "sdd.ko Register_Access_Init exsint", "0x18608/0x18620", "0x10", "", "",
  "0x1BA00000", "[31:0]", "ioremap(0x1BA00000,0x10)",
  "sdd.ko 映射 0x1BA00000 起 16 B，并由 DD_Exs_Set_Debounce_DEBRSTX/DEBTIM/DEBEN/INTMSK/SIGMON_Y（0x182F0-0x183AC）按 8 B/channel 读写 ⇒ 是 exsint 外部中断 debounce/mask 窗口，不是 UHS-II PHY（纠正 443 未决 4 的猜测）",
  "work/unpacked/kernel/modules/sdd.dis:29836-29930,30127-30135; work/unpacked/dtb/devicetree.dts:793-801", "\u25c6",
  "sdd;ioremap;exsint")
R("IO7-0018", "WF12", 3, "sdd.ko 寄存器窗口", "LINUX", "driver",
  "sdd.ko Register_Access_Init exsint", "0x18670/0x18674", "0x10", "", "",
  "0x1BA01000", "[31:0]", "ioremap(0x1BA01000,0x10)",
  "第二个 16 B 中断窗口 0x1BA01000 由 DD_Exs_Set_INTSTAT（0x18358，4 B/channel、2-bit 值）使用 ⇒ exsint 状态页",
  "work/unpacked/kernel/modules/sdd.dis:29956-29992,30160-30162; work/unpacked/dtb/devicetree.dts:793-801", "\u25c6",
  "sdd;ioremap;exsint")
R("IO7-0019", "WF12", 3, "sdd.ko 寄存器窗口", "LINUX", "driver",
  "sdd.ko Register_Access_Init CCU", "0x186b8/0x186d0", "0x1000", "", "",
  "0xD152000", "[31:0]", "ioremap(0xD152000,0x1000)",
  "sdd.ko 直映射 CCU 0xD152000（1 页）；SD 时钟门/选择寄存器由驱动自己写，不经 clk framework",
  "work/unpacked/kernel/modules/sdd.dis:30184-30191; evidence/e2-sdd-windows.txt", "\u25c6",
  "sdd;ioremap;ccu")
R("IO7-0020", "WF12", 3, "sdd.ko 寄存器窗口", "LINUX", "driver",
  "sdd.ko Register_Access_Init PMC/EXI", "0x18720/0x18728", "0x500", "", "",
  "0xD151000", "[31:0]", "ioremap(0xD151000,0x500)",
  "sdd.ko 映射 0xD151000（pinctrl/GPIO 页）用于卡片检测与 GPIO 操作",
  "work/unpacked/kernel/modules/sdd.dis:30216-30219; work/unpacked/dtb/devicetree.dts:423-425", "\u25c6",
  "sdd;ioremap;gpio")
R("IO7-0021", "WF12", 3, "sdd.ko 寄存器窗口", "LINUX", "driver",
  "sdd.ko Register_Access_Init PMC/EXI", "0x18778/0x18780", "0x500", "", "",
  "0xDFFB000", "[31:0]", "ioremap(0xDFFB000,0x500)",
  "sdd.ko 映射 0xDFFB000（PMC pinctrl/exiu 页），与 DTB pinctrl@dffb000 对应",
  "work/unpacked/kernel/modules/sdd.dis:30244-30247; work/unpacked/dtb/devicetree.dts:436-444", "\u25c6",
  "sdd;ioremap;pmc")
R("IO7-0022", "WF12", 3, "SD 时钟门", "LINUX", "driver",
  "sdd.ko Register_Access_Set_CLKSTOP", "0x183b8", "", "", "", "CCU+0x9C+4*n", "bit[1:0]<<bit",
  "写 CCU+0x9C+4*n 的 2-bit 字段：值=(val&1)|2 左移 bit；实质是 clock-stop req/ack 对",
  "SD 时钟停止由 sdd 写 CCU+0x9C+4n 的 2 位字段完成（不是写 SDHCI clock register）",
  "work/unpacked/kernel/modules/sdd.dis:29994-30000; evidence/e2-sdd-windows.txt", "\u25c6",
  "sdd;ccu;clkstop")
R("IO7-0023", "WF12", 3, "SD 时钟门", "LINUX", "driver", "sdd.ko SDD_Open", "0x1914/0x1924", "", "", "",
  "CCU+0xA0", "bit4/bit6", "Set_CLKSTOP(1,4,0); Set_CLKSTOP(1,6,0)",
  "打开 SD 通道 0 时释放 CCU+0xA0 的 bit4/bit6 时钟停止对",
  "work/unpacked/kernel/modules/sdd.dis:1908-1928; evidence/e2-sdd-windows.txt", "\u25c6",
  "sdd;ccu;clkstop")
R("IO7-0024", "WF12", 3, "SD 时钟门", "LINUX", "driver", "sdd.ko SDD_Open", "0x1914/0x1924", "", "", "",
  "CCU+0xA0", "bit12/bit14", "Set_CLKSTOP(1,0xc,0); Set_CLKSTOP(1,0xe,0)",
  "打开 SD 通道 1 时释放 CCU+0xA0 的 bit12/bit14 时钟停止对（与通道 0 的 4/6 成 8 位间隔）",
  "work/unpacked/kernel/modules/sdd.dis:1900-1928; evidence/e2-sdd-windows.txt", "\u25c6",
  "sdd;ccu;clkstop")
R("IO7-0025", "WF12", 3, "sdd 双通道模型", "LINUX", "driver", "sdd.ko SDD_Init/SDD_Attach",
  "0x1660", "0x198", "", "", "", "[31:0]", "sdd_devinfo[2] stride 0x198",
  "sdd 维护 2 个 0x198 B 设备实例（通道 0/1），SDD_Init 逐实例建 event flag/semaphore/cyclic handler",
  "work/unpacked/kernel/modules/sdd.dis:1585-1758; symbol sdd_devinfo .bss 0x330 size 0x330", "\u25c6",
  "sdd;device;instances")
R("IO7-0026", "WF12", 3, "sdd 双通道模型", "LINUX", "driver", "sdd.ko SDD_Init",
  "0x1718", "", "", "", "", "", "w1=0x32 (50)",
  "每实例注册 50 ms 周期卡片检测 handler（Sdd_CardDetectCheckTimerHandler）",
  "work/unpacked/kernel/modules/sdd.dis:1710-1722", "\u25c6", "sdd;carddetect;timer")
R("IO7-0027", "WF12", 3, "sdd 设备面", "LINUX", "driver", "sdd.ko 模块初始化",
  "", "", "", "", "char dev sdd", "[31:0]", "register_chrdev_region + cdev_add",
  "sdd 注册字符设备 'sdd'（/dev/sdd0、/dev/sdd1），用户态经 read/write/ioctl 访问裸扇区",
  "work/unpacked/kernel/modules/sdd.strings.txt:737-742; sdd.dis symbol SDD_Read/SDD_Write/SDD_Ioctl", "\u25c6",
  "sdd;chardev;device")
R("IO7-0028", "WF12", 3, "sdd 时钟档位表", "LINUX", "driver", "sdd.ko .rodata",
  "0x2E2A0", "0x38", "", "", "", "[31:0]x14",
  "7x{u32 mode,u32 div}: {6,0x40},{5,0x20},{4,0x10},{3,8},{2,4},{1,2},{0,1}",
  "sdd 的 7 档时钟表：div 依次 64/32/16/8/4/2/1，mode 6→0 对应 SD 时钟档位递减（具体 Hz 需基频，◇）",
  "work/unpacked/rootfs0/tree/lib/modules/4.19.124/extra/sdd.ko .rodata:0x2E2A0; evidence/e2-sdd-windows.txt", "\u25c6",
  "sdd;clock;table")
R("IO7-0029", "WF12", 3, "sdd UHS-II 实现", "LINUX", "driver", "sdd.ko strings",
  "", "", "", "", "", "", "SDIO1 initialize(UHS2)/UHS1 success/fail; sd1_uhs1/sd1_uhs2/sd2_uhs1/sd2_uhs2",
  "sdd 内同时有 UHS-I/UHS-II 初始化与两通道中断 handler 名（MD_SD1_Uhs1_Int_Handler 等），UHS-II 在驱动内自实现",
  "work/unpacked/kernel/modules/sdd.strings.txt:723-735,802-820,872-877", "\u25c6",
  "sdd;uhs2;strings")
R("IO7-0030", "WF12", 3, "sdd UHS-II 实现", "LINUX", "driver", "sdd.ko strings",
  "", "", "", "", "", "", "source: .../pf/sdd/src/bottom/sd_ch1/md_sd1_main.c; sd_ch2/md_sd2_main.c",
  "构建路径字符串证明 sdd 是松下私有 SD 栈，分 sd_ch1/sd_ch2 两套 bottom 实现",
  "work/unpacked/kernel/modules/sdd.strings.txt:811,946", "\u25c6", "sdd;source;channels")
R("IO7-0031", "WF12", 4, "sdhci-milbeaut 寄存器面", "LINUX", "kernel",
  "drivers/mmc/host/sdhci-milbeaut.c", "", "", "", "", "vendor regs", "[31:0]",
  "MLB_BCLKSEL 0x1E0; MLB_CS_PORT_CONTROL 0x1E4; MLB_SOFT_RESET 0x200; MLB_CR_SET 0x220; MLB_CR_SET2 0x224; MLB_CDR_SET 0x230; MLB_PV_SET5 0x250",
  "sdhci-milbeaut 在标准 SDHCI 之后追加一组厂商寄存器（基址=控制器 base，mmc0 即 0x19830000+offset）",
  "work/oss/panasonic/linux-4.19.124/drivers/mmc/host/sdhci-milbeaut.c:28-79", "\u25c6",
  "sdhci;registers;mmc")
R("IO7-0032", "WF12", 4, "sdhci-milbeaut 时钟计划", "LINUX", "kernel",
  "drivers/mmc/host/sdhci-milbeaut.c", "", "", "", "", "clk_table", "[31:0]",
  "jitter 表: LEGACY/HS/SDR12/SDR25 input=177777778 div=4 sdbase=44425000; SDR50 input=320000000 sdbase=80000000; SDR104 sdbase=200000000",
  "启用 max-clock-with-jitter 时 SDR25 档被压到 44.425 MHz（非 jitter 表为 50/100/200 MHz）",
  "work/oss/panasonic/linux-4.19.124/drivers/mmc/host/sdhci-milbeaut.c:150-157,1172-1173", "\u25c6",
  "sdhci;clock;jitter")
R("IO7-0033", "WF12", 4, "sdhci-milbeaut UHS2 参数", "LINUX", "kernel",
  "drivers/mmc/host/sdhci-milbeaut.c", "", "", "", "", "MLB_CR_SET2(0x224)", "[31:28]/[27:24]/[23:20]/[15:8]",
  "18VDD2SUP|UHS2GAP=1|UHS2DAP=1|UHS2MAXBLEN=0x200|UHS2NFCU",
  "sdhci-4.0 变体 probe 时写 CR_SET2 的 UHS2 参数（1.8V、gap/dap、最大块长 0x200）",
  "work/oss/panasonic/linux-4.19.124/drivers/mmc/host/sdhci-milbeaut.c:1106-1115", "\u25c6",
  "sdhci;uhs2;register")
R("IO7-0034", "WF12", 4, "sdhci-milbeaut quirks", "LINUX", "kernel",
  "drivers/mmc/host/sdhci-milbeaut.c", "", "", "", "", "host->quirks", "[31:0]",
  "NO_ENDATTR_IN_NOPDESC|INVERTED_WRITE_PROTECT|CLOCK_BEFORE_RESET|CAP_CLOCK_BASE_BROKEN|DELAY_AFTER_POWER; quirks2: SUPPORT_SINGLE|TUNING_WORK_AROUND|PRESET_VALUE_BROKEN|BROKEN_SDR50_TUNING",
  "probe 固定 quirk 集决定了 mmc0 的复位/调优/预设值行为（与 sdd 独立实现不同）",
  "work/oss/panasonic/linux-4.19.124/drivers/mmc/host/sdhci-milbeaut.c:1150-1170", "\u25c6",
  "sdhci;quirks;mmc")
R("IO7-0035", "WF12", 4, "mmc0 角色判定", "LINUX", "kernel",
  "rootfs0:/etc/init.d/netdevstart", "", "", "", "", "netdevstart $4", "", "sdio->modprobe sdhci_milbeaut then wlan",
  "WiFi 启动脚本的 sdio 分支先 modprobe sdhci_milbeaut 再 modprobe wlan ⇒ 运行期 mmc0 是 QCA9377 的 SDIO 主机（◇ 综合判定）",
  "work/unpacked/rootfs0/tree/etc/init.d/netdevstart:100-170; evidence/e5-network.txt", "\u25c7",
  "wifi;sdio;mmc0;role")
R("IO7-0036", "WF12", 4, "mmc0 角色判定", "LINUX", "kernel",
  "work/unpacked/dtb/devicetree.dts + sdhci jitter 表", "", "", "", "", "mmc0 caps", "", "44.425 MHz @SDR25",
  "用户 SD 卡槽若只挂在 mmc0 则上限 44.4 MHz(4bit≈22MB/s)，与 6K 视频写速不符；结合 sdd 双通道可判定用户卡槽走 /dev/sdd0/1（◇）",
  "work/unpacked/dtb/devicetree.dts:514-524 + sdhci-milbeaut.c:150-157 + sdd ioremap 0x19820000", "\u25c7",
  "mmc0;sd;role;boundary")

# --- DFS / exFAT / ipcufs ---
R("IO7-0037", "WF12", 5, "DFS 驱动装载", "USER", "middleware", "rootfs0:/usr/pvc/bin/dfs",
  "", "", "", "", "", "", "modprobe sdd debug_log_addr=%lld debug_log_size=%d",
  "DFS 自己用 modprobe 带参数装载 sdd，debug log 缓冲区地址/大小由用户态传入",
  "work/unpacked/rootfs0/strings/usr/pvc/bin/dfs.strings:1772; evidence/e6-storage-misc.txt", "\u25c6",
  "dfs;sdd;modprobe")
R("IO7-0038", "WF12", 5, "DFS 驱动装载", "LINUX", "driver",
  "sdd.ko sdd_debug_log_init", "0x17fe0/0x18000", "", "", "", "", "", "args(addr,size)",
  "ioremap(addr,size) 并记录 size/4 字长：sdd 接受外部传入的 debug log 物理窗口",
  "work/unpacked/kernel/modules/sdd.dis:29580-29612", "\u25c6", "sdd;debuglog;dfS")
R("IO7-0039", "WF12", 5, "DFS 设备面", "USER", "middleware", "rootfs0:/usr/pvc/bin/dfs",
  "", "", "", "", "", "", "/dev/sdd0; /dev/sdd1; /dev/sda; /dev/sdb",
  "DFS 同时管理两个 SD 槽（/dev/sdd0/1）与 USB SSD（/dev/sda/sdb）",
  "work/unpacked/rootfs0/strings/usr/pvc/bin/dfs.strings:1773,1781,1784-1785; evidence/e6-storage-misc.txt", "\u25c6",
  "dfs;device;sd;usbssd")
R("IO7-0040", "WF12", 5, "DFS 套接字", "USER", "middleware", "rootfs0:/usr/pvc/bin/dfs",
  "", "", "", "", "", "", "/tmp/unix_sockstream_dfs_th; /tmp/unix_sockstream_nwa; /tmp/unix_sockstream_dfslib",
  "DFS 三个本地 socket：线程管理、向 nwa 报网络事件、对 libDFSLib 客户提供服务",
  "work/unpacked/rootfs0/strings/usr/pvc/bin/dfs.strings:1818,1828,1831", "\u25c6",
  "dfs;socket;ipc")
R("IO7-0041", "WF12", 5, "DFS USB SSD 特殊路径", "USER", "middleware", "rootfs0:/usr/pvc/bin/dfs",
  "", "", "", "", "", "", "SGIO_T7s physicalformat_01/03; SGIO_FORMAT; blockdev --flushbufs; fdisk -l; cache_type",
  "DFS 对 USB SSD 走 SG_IO 直发（Samsung T7s 物理格式化命令 + SGIO_FORMAT），并有 cache_type/flush 处理",
  "work/unpacked/rootfs0/strings/usr/pvc/bin/dfs.strings:1766-1807; evidence/e6-storage-misc.txt", "\u25c6",
  "dfs;usbssd;scsi")
R("IO7-0042", "WF12", 5, "DFS USB SSD 特殊路径", "USER", "middleware", "rootfs0:/usr/pvc/bin/dfs",
  "", "", "", "", "", "", "echo 1 > /sys/bus/usb/devices/1-1/remove; 2-1/remove",
  "DFS 通过固定 sysfs 路径移除 USB 存储设备（1-1/2-1）以重枚举",
  "work/unpacked/rootfs0/strings/usr/pvc/bin/dfs.strings:1783-1792", "\u25c6",
  "dfs;usbssd;sysfs")
R("IO7-0043", "WF12", 5, "DFS EEPROM", "USER", "middleware", "rootfs0:/usr/pvc/bin/dfs + libpvc_eeprom",
  "", "", "", "", "", "", "pvc_eeprom_read/write/init/exit; eep [drv info sd]/[drv info sd2]/[volume label]",
  "DFS 经 libpvc_eeprom 读写 SD 卡 EEPROM 区（驱动信息/卷标）；SD1/SD2 各一套驱动信息",
  "work/unpacked/rootfs0/strings/usr/pvc/bin/dfs.strings:2203-2212,1820-1841", "\u25c6",
  "dfs;eeprom;sd")
R("IO7-0044", "WF12", 6, "exFAT 内核支持", "LINUX", "kernel", "pvc04v_MC8223X_defconfig",
  "", "", "", "", "", "", "CONFIG_EXFAT_FS=y",
  "exFAT 编进内核（staging 驱动），DFS 挂载 SD/USB 文件系统时直接可用",
  "work/oss/panasonic/linux-4.19.124/arch/arm64/configs/pvc04v_MC8223X_defconfig:318", "\u25c6",
  "exfat;defconfig")
R("IO7-0045", "WF12", 6, "exFAT 挂载选项", "LINUX", "kernel",
  "drivers/staging/exfat/exfat_super.c", "", "", "", "", "Opt_discard", "",
  "Opt_discard enum;{\"discard/"};case Opt_discard",
  "内核 exFAT 支持 discard(=trim) 挂载选项；相机侧是否传 discard 是运行期决定，静态不可判（边界）",
  "work/oss/panasonic/linux-4.19.124/drivers/staging/exfat/exfat_super.c:3728,3748,3841", "\u25c6",
  "exfat;discard;boundary")
R("IO7-0046", "WF12", 7, "ipcufs 协议", "LINUX", "kernel", "fs/ipcufs.c",
  "", "", "", "", "", "", "file_system_type .name=\"ipcufs/"",
  "Linux 侧 ipcufs 是独立文件系统类型（FS_REQUIRES_DEV），由 RTOS 侧 FS 代答 inode/page 操作",
  "work/oss/panasonic/linux-4.19.124/fs/ipcufs.c:2476-2481", "\u25c6", "ipcufs;fs")
R("IO7-0047", "WF12", 7, "ipcufs 协议", "LINUX", "kernel", "fs/ipcufs.h",
  "", "", "", "", "", "", "IFSA_MOUNTING=0x2000..IFSA_CLOSE=0x200C (13 cmds)",
  "ipcufs 消息动作码 0x2000-0x200C：mounting/umounting/lookup/readdir/readpage/writepage/iget/icreate/idelete/irename/istatfs/open/close",
  "work/oss/panasonic/linux-4.19.124/fs/ipcufs.h:64-78", "\u25c6", "ipcufs;protocol;opcode")
R("IO7-0048", "WF12", 7, "ipcufs 协议", "LINUX", "kernel", "fs/ipcufs.h",
  "", "", "", "", "", "", "COMMEM=0x8000; PAGE=0x2000; DIO=4MiB; MAX_DRV=16; MAX_INODE=65536; READDIR_MAX=44; PATH=520",
  "ipcufs 共享内存布局：commem 32 KiB，其中 8 KiB page buf + 24 KiB table；单次 DIO 4 MiB；44 条 readdir 上限",
  "work/oss/panasonic/linux-4.19.124/fs/ipcufs.h:10-58", "\u25c6", "ipcufs;shmem;limits")

# --- nvmd（纠错） ---
R("IO7-0049", "WF12", 8, "NVM 设备（纠错）", "LINUX", "driver",
  "rootfs0:/lib/modules/4.19.124/extra/nvmd.ko", "", "", "", "", "PCI XQD/CFexpress", "",
  "modinfo description=XQD/CFexpress Device Driver for Linux; parms CFE_CAPA_ADDR/CFE_SN_ADDR/CFE_FR_ADDR/CFE_VID_ADDR/APST_ENABLE/PCI_LANE_TYPE",
  "nvmd.ko 是 XQD/CFexpress（PCIe）设备驱动，不是板载 NAND 驱动；/dev/nvmd0 若存在对应的是 PCIe 卡槽",
  "rootfs0 nvmd.ko .modinfo; evidence/e6-storage-misc.txt", "\u25c6",
  "nvmd;xqd;cfexpress;correction")
R("IO7-0050", "WF12", 8, "NVM 设备（纠错）", "LINUX", "driver",
  "rootfs0:/lib/modules/4.19.124/extra/nvmd.ko", "", "", "", "", "pci alias", "",
  "alias=pci:v*d*sv*sd*bc01sc80i*; pci:v*d*sv*sd*bc01sc08i02*; depends=pvc_pci_power",
  "nvmd 只按 PCI class 01/80 与 01/08/02 匹配（NVMe/大容量类），并由 pvc_pci_power 供电控制",
  "rootfs0 nvmd.ko .modinfo; lib/modules/4.19.124/modules.alias", "\u25c6",
  "nvmd;pci;alias")
R("IO7-0051", "WF12", 8, "NVM 设备（纠错）", "LINUX", "driver",
  "rootfs0:/lib/modules/4.19.124/extra/nvmd.ko", "", "", "", "", "ioctl", "",
  "nvm_ioc_get_media_type / get_extra_info / set_ring_buff; nvm_dev_ioctl; nvm_read_write_common_pri_proc",
  "nvmd 字符设备接口：媒体类型/额外信息/ring buffer 设置 + 通用读写；媒体类型分 XQD/CFE 两类",
  "work/unpacked/kernel/modules/nvmd.dis 符号表; nvmd.strings.txt:63-74", "\u25c6",
  "nvmd;ioctl;media")
R("IO7-0052", "WF12", 8, "NAND 写入边界", "RTOS", "middleware", "loader1/RTOS 更新引擎",
  "", "", "", "", "", "", "Linux 无 NAND 写者",
  "边界：Linux 侧 NAND 节点 disabled、root 在 slram、nvmd 非 NAND ⇒ 运行期 Linux 没有写板载 NAND 的驱动路径；NAND 写只可能来自 loader1/RTOS/EL3 的更新引擎",
  "综合 IO7-0004/0005/0007/0049；更新引擎见 443 §9.4 / R335", "\u25c7",
  "nand;boundary;update")
R("IO7-0053", "WF12", 8, "NAND 写入边界", "EL3", "middleware", "NAND 写入单元",
  "", "", "", "", "", "", "2048x(2KiB+64B)pages/128KiB block",
  "板载 NAND 写入单元=128 KiB/block、2 KiB+64 B/page；Linux 不可达（◇，来自 443 既有结论，未在本轮新增直证）",
  "analysis/443-data/09a-storage/section_r3.md §2; 本域边界声明", "\u25c7",
  "nand;geometry;boundary")

# --- USB mass storage / host SSD ---
R("IO7-0054", "WF12", 9, "USB 设备侧 Mass Storage", "LINUX", "kernel",
  "drivers/usb/gadget/legacy/pvc_mass_storage.c", "", "", "", "", "idVendor/idProduct", "[15:0]",
  "DEVICE_VENDOR_NUM=0x04DA; DEVICE_PRODUCT_NUM=0x2834",
  "g_pvc_mass_storage 内核硬编码 VID:PID = 04da:2834（SCSI/大容量存储人格）",
  "work/oss/panasonic/linux-4.19.124/drivers/usb/gadget/legacy/pvc_mass_storage.c:88-94", "\u25c6",
  "usb;gadget;massstorage;pid")
R("IO7-0055", "WF12", 9, "USB 设备侧 Mass Storage", "LINUX", "kernel",
  "drivers/usb/gadget/legacy/pvc_mass_storage.c", "", "", "", "", "GET_MAX_LUN", "u8",
  "usblun=CONFIG_PVCUSB_LUN=1; GET_MAX_LUN 返回 usblun-1",
  "单 LUN，GET_MAX_LUN=0；SCSI INQ vendor/product/revision 分别 8/16/4 B 可由用户态设置",
  "work/oss/panasonic/linux-4.19.124/drivers/usb/gadget/legacy/pvc_mass_storage.c:74,1405-1408; pvc_mass_storage.h:22-64", "\u25c6",
  "usb;gadget;lun;scsi")
R("IO7-0056", "WF12", 9, "USB 设备侧 Mass Storage", "LINUX", "kernel",
  "include/linux/pvc_mass_storage.h", "", "", "", "", "ioctl 'g'", "",
  "PVCUSB_GET_DATA/_IOR('g',0); SET_DATA _IOW('g',1); COMMAND_STATUS _IOR('g',2); SET_STATE 3; SET_STR_DATA 4; SET_DEV_DATA 5; SET_INQ_DATA 6; SET_CHARGE 7; SET_LUN 8",
  "g_pvc_mass_storage 的 9 个 ioctl：用户态整包搬运 CBW/CSW、设置 VID/PID、字符串、INQ、充电与 LUN",
  "work/oss/panasonic/linux-4.19.124/include/linux/pvc_mass_storage.h:159-168; evidence/e6-storage-misc.txt", "\u25c6",
  "usb;gadget;ioctl;abi")
R("IO7-0057", "WF12", 9, "USB 设备侧 Mass Storage", "USER", "app",
  "rootfs0:/etc/init.d/usbdevicestart", "", "", "", "", "", "",
  "insmod scullp -> dwc3 -> dwc3-milbeaut hostmode=0 -> libcomposite -> g_pvc_mass_storage -> ua",
  "USB 设备模式启动顺序：先 scullp 物理页缓冲与 dwc3 设备控制器，再 libcomposite/g_pvc_mass_storage，最后由 ua 用户态守护",
  "work/unpacked/rootfs0/tree/etc/init.d/usbdevicestart:14-70; evidence/e4-usbd-ptpip.txt", "\u25c6",
  "usb;gadget;startup")
R("IO7-0058", "WF12", 9, "USB 设备侧 Mass Storage", "USER", "app", "rootfs1:/usr/pvc/bin/ua",
  "", "", "", "", "", "", "/dev/g_ms; /dev/scullp0; /sys/class/udc/19880000.dwc3/current_speed",
  "ua 在用户态实现 BOT：从 /dev/g_ms 取 CBW、用 scullp 物理页缓冲搬运数据、按 current_speed 判 USB 代际",
  "work/unpacked/rootfs1/strings/usr/pvc/bin/ua.strings:154-199; evidence/e6-storage-misc.txt", "\u25c6",
  "usb;gadget;bot;ua")
R("IO7-0059", "WF12", 9, "USB 设备侧 Mass Storage", "USER", "app", "rootfs1:/usr/pvc/bin/ua",
  "", "", "", "", "", "", "SCSI: INQUIRY/READ/WRITE/VERIFY/PREVENT-ALLOW/START-STOP/SYNC-CACHE/FORMAT-UNIT/REPORT-LUNS/SUPPORTED-OP",
  "ua 的 SCSI 命令分派覆盖标准 SATA/USB 桥子集；MODE_SELECT 明确不支持，LUN 访问经 DFSLib_Device* 转 SD/USB 存储",
  "work/unpacked/rootfs1/strings/usr/pvc/bin/ua.strings:199-240; evidence/e6-storage-misc.txt", "\u25c6",
  "usb;gadget;scsi;ua")
R("IO7-0060", "WF12", 9, "USB 主机侧 SSD", "USER", "app", "rootfs0:/etc/init.d/usbhoststart",
  "", "", "", "", "", "", "quirk 054c:0cfe:u; xhci-plat-hcd; dwc3-milbeaut hostmode=1",
  "USB host 模式：为 Sony 设备加 usb-storage quirk，加载 xHCI 平台 HCD 后把 dwc3 切到 host",
  "work/unpacked/rootfs0/tree/etc/init.d/usbhoststart:6-22", "\u25c6", "usb;host;xhci;startup")
R("IO7-0061", "WF12", 9, "USB 主机侧 SSD", "LINUX", "kernel", "pvc04v_MC8223X_defconfig",
  "", "", "", "", "", "", "CONFIG_USB_UAS=y; CONFIG_USB_STORAGE=y; CONFIG_USB_XHCI_HCD=y",
  "内核同时带 UAS 与 usb-storage，USB SSD 可走 UAS 或 BOT；主机控制器为 xHCI",
  "work/oss/panasonic/linux-4.19.124/arch/arm64/configs/pvc04v_MC8223X_defconfig:250-262", "\u25c6",
  "usb;host;uas;defconfig")
R("IO7-0062", "WF12", 9, "USB 主机侧 SSD", "USER", "app", "rootfs0:/etc/init.d/usbhostinit",
  "", "", "", "", "", "", "modprobe usbcore; modprobe uhadev; ./uha",
  "USB 主机侧用户态入口：uhadev 字符设备 + uha 守护进程（uha 与 ua 配对）",
  "work/unpacked/rootfs0/tree/etc/init.d/usbhostinit", "\u25c6", "usb;host;uhadev;uha")

# ============================ WF13 USB/PTP ============================
R("IO7-0063", "WF13", 1, "usbd 功能身份表", "USER", "app",
  "rootfs1:/usr/pvc/bin/usbd", "0x8F78", "224 (7x32)", "0x408F78", "", "", "[31:0]",
  "idx0 usb_f_acm/acm/GS0 UseFFS=0; idx1 usb_f_fs/ffs/msc 1; idx2 ffs/mnt 1; idx3 ffs/ptp 1; idx4 全空; idx5 ffs/hid 1; idx6 ffs/ptp 1",
  "usbd 用 7x32 B 身份表按模式选 gadget 功能；表项=3 个字符串指针 + UseFFS 标志（逐项已解）",
  "evidence/e4-usbd-ptpip.txt（原始 224 B 逐项 dump）", "\u25c6", "usbd;gadget;table")
R("IO7-0064", "WF13", 1, "usbd 功能身份表", "USER", "app",
  "rootfs1:/usr/pvc/bin/usbd", "0x4820", "", "0x404820", "", "", "[31:0]",
  "idx = BSS[0x41A820]; entry = 0x408F78 + idx*32; fields +0/+8/+0x10/+0x18",
  "消费点指令级：0x404820 读索引，0x404824 lsl#5 得 32 B 步长，0x408F78 为表基址",
  "analysis/443-data/08d-usb/section_r3.md §3.6 + evidence/e4-usbd-ptpip.txt", "\u25c6",
  "usbd;gadget;code")
R("IO7-0065", "WF13", 1, "usbd 身份结构", "USER", "app",
  "rootfs1:/usr/pvc/bin/usbd", "0x47d8-0x4940", "", "0x4047D8-0x404940", "", "", "[15:0]/char[]",
  "+0x480 bcdUsb; +0x484 bcdDevice; +0x488 idVendor; +0x48C idProduct; +0x498 lang; +0x49C Serial; +0x4C0 Product; +0x4D4 Manufacture; +4 BusPower",
  "usbd 把身份结构 13 个字段格式化成 /tmp/usbgadget.conf 的 13 字段格式串（VA 0x4092F0）",
  "evidence/e4-usbd-ptpip.txt；08d §3.7-3.8", "\u25c6", "usbd;identity;config")
R("IO7-0066", "WF13", 1, "usbd 身份结构", "USER", "app",
  "rootfs1:/usr/pvc/bin/usbd", "", "", "", "", "", "", "0 hits",
  "负结果：usbd 整个 .text/.rodata 内没有 0x2382/0x2370/0x2372/0x2380/0x2834/0x04da 的 movz/movk 立即数 ⇒ PID/VID 全部运行期由 RTOS/ICC 下发",
  "evidence/e4-usbd-ptpip.txt（movz/movk 全文件扫描）", "\u25c6", "usbd;pid;runtime;negative")
R("IO7-0067", "WF13", 1, "usbd 启动动作", "USER", "app", "rootfs1:/usr/pvc/bin/usbd",
  "", "", "", "", "", "", "str /tmp/usbgadget.conf(0x9290); system /etc/init.d/usbgadget(0x8B48); ls /sys/class/udc(0x93C8)",
  "usbd 写配置 -> 调 usbgadget 脚本建 configfs gadget -> 读 /sys/class/udc 绑定 UDC",
  "evidence/e4-usbd-ptpip.txt（字符串定位）+ usbd 0x4048D8/0x40490C 调用点", "\u25c6",
  "usbd;configfs;udc")
R("IO7-0068", "WF13", 1, "configfs gadget 脚本", "USER", "app",
  "rootfs0:/etc/init.d/usbgadget", "34-61", "", "", "", "idVendor/idProduct", "[15:0]",
  "idVendor=0x04DA; idProduct=0x2372; bcdUsb=0x0200; bcdDevice=0x0100; BusPower=0",
  "usbgadget 脚本缺省身份为 04da:2372、USB2.0 0x0200、自供电；实际值由 usbd 生成 conf 覆盖",
  "work/unpacked/rootfs0/tree/etc/init.d/usbgadget:34-61; evidence/e4-usbd-ptpip.txt", "\u25c6",
  "usbgadget;pid;script")
R("IO7-0069", "WF13", 1, "FunctionFS 描述符", "USER", "app",
  "rootfs1:/usr/pvc/bin/usbd", "0x8978/0x9590/0x98F8", "0x84/0x84/0x69", "0x408978/0x409590/0x4098F8", "", "magic/length/flags", "[31:0]",
  "PTP: magic3 len0x84 flags0x207 fs4 hs4 ss7; MNT 同; HID: len0x69 flags0x7 fs3 hs3 ss4",
  "三份 FunctionFS V2 描述符块逐字节自洽；只有 PTP/MNT 带 0x200=PHYADDR_REMAP，HID 不带",
  "evidence/e4-usbd-ptpip.txt; include/uapi/linux/usb/functionfs.h:29-43", "\u25c6",
  "usbd;ffs;descriptor")
R("IO7-0070", "WF13", 1, "PHYADDR_REMAP", "LINUX", "kernel",
  "include/uapi/linux/usb/functionfs.h", "43", "", "", "", "FUNCTIONFS_PHYADDR_REMAP", "bit9(0x200)",
  "512",
  "内核私有 flag：允许 FFS 描述符用物理地址重映射端点缓冲（配合 usb_mem.ko）",
  "work/oss/panasonic/linux-4.19.124/include/uapi/linux/usb/functionfs.h:43", "\u25c6",
  "ffs;flag;phyaddr")
R("IO7-0071", "WF13", 1, "PHYADDR_REMAP", "LINUX", "driver",
  "rootfs0:/lib/modules/4.19.124/extra/usb_mem.ko", "", "", "", "", "char dev usb_mem", "",
  "usb_mem_major; copy_to/from_user; memstart_addr/kimage_voffset",
  "usb_mem 把内核物理地址映射给用户态（usbd 打开 /dev/usb_mem），支撑 FFS PHYADDR_REMAP",
  "usbd strings /dev/usb_mem(file 0x9998); usb_mem.dis 符号; evidence/e6-storage-misc.txt", "\u25c6",
  "usbd;usb_mem;phyaddr")
R("IO7-0072", "WF13", 1, "PID 人格表", "HOST", "protocol", "usbd/usbgadget/g_pvc_mass_storage",
  "", "", "", "", "VID:PID", "[15:0]",
  "04DA:2382 普通 PTP(tether 实测); 04DA:2370 服务模式; 04DA:2372 usbgadget 缺省; 04DA:2834 大容量存储内核",
  "四种枚举人格的 PID 来源不同：2382/2370 运行时 ICC 下发，2372 脚本缺省，2834 内核常量",
  "R08/R107/511 + 本域 IO7-0054/0066/0068", "\u25c6", "usb;pid;personality")
R("IO7-0073", "WF13", 2, "ptpip 监听", "LINUX", "app", "rootfs1:/usr/pvc/bin/ptpip",
  "0x46B0-0x46BC", "", "0x4046B0-0x4046BC", "", "sockaddr_in", "[15:0]",
  "mov w0,#2; movk w0,#0x7c3d,lsl#16; str -> sin_family=2, sin_port=0x3d7c=15740",
  "ptpip 在 AF_INET 上 bind/listen TCP 15740（PTP/IP 标准端口）；指令级还原",
  "evidence/e4-usbd-ptpip.txt（0x46B0 反汇编）", "\u25c6", "ptpip;tcp;15740")
R("IO7-0074", "WF13", 2, "ptpip 监听", "LINUX", "app", "rootfs1:/usr/pvc/bin/ptpip",
  "", "", "", "", "", "", "TLSv1_2_method; cipher TLSv1.2:!IDEA:!3DES:!SEED:!MD5:!SHA1:!NULL:!ADH; /tmp/server.pem",
  "PTP/IP 用 TLS1.2 服务端，证书固定读 /tmp/server.pem（与 HTTPS 共用），套件串排除弱算法",
  "evidence/e4-usbd-ptpip.txt（/tmp/server.pem@0x9858、TLSv1_2_method@0xCB2）", "\u25c6",
  "ptpip;tls;cert")
R("IO7-0075", "WF13", 2, "ptpip 报文分派", "LINUX", "app", "rootfs1:/usr/pvc/bin/ptpip",
  "0xA230", "120 (15x8)", "0x40A230", "", "type table", "[31:0]",
  "15 指针：type0 0x404E00; 1 0x404A20; 3 0x404C20; 6 0x404E30; 9 0x405058; 10 0x405210; 11 0x4055F0; 12 0x405758; 13 0x405AA8; 14 0x405B98; 2/4/5/7/8 NULL",
  "PTP/IP 报文类型表 15 项（含 type0 非空 handler）；分派循环 cmp #0xe + 表跳转",
  "evidence/e4-usbd-ptpip.txt（表 dump + 0x405F60 反汇编）", "\u25c6", "ptpip;dispatch;table")
R("IO7-0076", "WF13", 2, "ptpip 转发层", "LINUX", "app", "rootfs1:/usr/pvc/bin/ptpip",
  "", "", "", "", "", "", "0 hits for movz #0x94xx",
  "负结果：ptpip 内无任何 0x94xx 立即数，也无 DeviceInfo/AFInfo 等串 ⇒ 它只做 PTP/IP<->Unix socket 的不透明转发",
  "evidence/e4-usbd-ptpip.txt（全文件 movz 扫描）", "\u25c6", "ptpip;forwarder;negative")
R("IO7-0077", "WF13", 2, "PTP 容器布局", "RTOS", "middleware", "postboot5_r dispatcher",
  "0x105520", "", "", "", "", "", "PTP container: +0x00 type, +0x06 opcode u16, +0x0C payload, +0x10 length",
  "分发器指令级：0x10554C ldrh w1,[x2,#6] 取 opcode；handler 用 [x19+8]+0xC 为 payload、[x19+0x10] 为总长并先查 len>0xB",
  "evidence/e3-ptp-dispatch.txt；artifact analysis/comps/11_postboot5_r.bin", "\u25c6",
  "ptp;container;dispatch")
R("IO7-0078", "WF13", 2, "PTP 容器布局", "RTOS", "middleware", "postboot5_r dispatcher",
  "0x105520-0x105FE8", "", "", "", "", "", "response code @resp+6",
  "handler 统一把响应码写回响应容器 +6：0x2001=OK、0x201D=GeneralError、0x2002/0x2009/0x200C/0x200E/0x2013/0x2019/0x201D 等",
  "evidence/e3-ptp-dispatch.txt（0x105830-0x105860、0x105D4C 等）", "\u25c6", "ptp;response;codes")
R("IO7-0079", "WF13", 2, "PTP opcode 分发", "RTOS", "middleware", "postboot5_r dispatcher",
  "0x105520", "", "", "", "", "", "31 opcodes",
  "本树显式处理的 31 个 opcode: 0x1007/1009/100A/100C/100D/1014/1016/101B; 0x9110/9112/9116; 0x9403/9409/940B/940F/9411/9415/9416/9418/9421/9422/9423; 0x9606/9607; 0x9704; 0x9801/9803/9805; 0x9902/9904/9905（逐 cmp+b.eq/b.ne 提取；0x9401 不在其中，见 IO7-0083）",
  "evidence/e3-ptp-dispatch.txt", "\u25c6", "ptp;opcode;dispatch")
R("IO7-0080", "WF13", 2, "PTP property 分发", "RTOS", "middleware", "postboot5_r property dispatcher",
  "0x100824", "", "", "", "", "", "cmp 0x5001/0x5007/0x500A/0x500D/0x500F",
  "设备属性通道单独分派：0x5001(BatteryLevel) 走 0x1000E0/0x1001C0，0x500D-0x500F 走 0x100A18 公共路径",
  "evidence/e3-ptp-dispatch.txt（0x100820-0x100880）", "\u25c6", "ptp;property;dispatch")
R("IO7-0081", "WF13", 2, "PTP 0x94xx handler", "RTOS", "middleware", "postboot5_r 0x9416",
  "0x105CF8", "", "", "", "", "", "1-byte parse -> 0xC0460; resp 0x2001/0x201D",
  "0x9416 handler 只把 payload 首字节交给 0xC0460 判型；0x9416 作为 u16 还出现在数据区 0x24224/0x46F3C（AF 点记录表候选）",
  "evidence/e3-ptp-dispatch.txt（0x105CF8-0x105D60 + u16 数据命中）", "\u25c6",
  "ptp;9416;af")
R("IO7-0082", "WF13", 2, "PTP 0x94xx handler", "RTOS", "middleware", "postboot5_r 0x9403/9422/9423",
  "0x1055A8/0x1059EC/0x105930", "", "", "", "", "", "payload len>0xB; calls 0xC29A0/0xBA540",
  "0x9403 调 0xBA540 并把 16-bit 返回映射到 0x2019/0x2001/0x201D；0x9422 调 0xC2890；0x9423 先要求容器 type=1 再调 0xC29A0",
  "evidence/e3-ptp-dispatch.txt", "\u25c6", "ptp;9403;9422;9423")
R("IO7-0083", "WF13", 2, "PTP 广告面 vs 实现面", "RTOS", "middleware", "postboot5_r + DeviceInfo",
  "0x105520", "", "", "", "", "", "6/19 advertised in tree",
  "DeviceInfo 广告 19 op，但 0x105520 树只覆盖 0x1007/1009/100A/1014/1016/101B（6 个）；其余标准 op 在别的层/树实现（○ 待定位），0x9401 也未见比较",
  "evidence/e3-ptp-dispatch.txt + work/ptp_config/device_info.bin 重解", "\u25c7",
  "ptp;advertised;gap")
R("IO7-0084", "WF13", 2, "DeviceInfo", "HOST", "protocol", "work/ptp_config/device_info.bin",
  "0x00B/0x035/0x061/0x06B", "235 (0xEB)", "", "", "", "[15:0]",
  "19 ops; 20 events; 1 prop(0x5001); 0 capture formats; 5 image formats(0x3001/3006/300D/3800/3801); 串 Panasonic/DC-S5M2X/2.7",
  "独立重解 235 B DeviceInfo：字段顺序与长度逐字节闭合（u8 长度前缀 + UTF-16LE 私有 STRING）",
  "work/ptp_config/device_info.bin; evidence/e7-deviceinfo.txt", "\u25c6",
  "ptp;deviceinfo;dataset")
R("IO7-0085", "WF13", 2, "StorageIDs", "HOST", "protocol", "work/ptp_config/storage_ids.bin",
  "0", "12", "", "", "", "[31:0]", "count=2; IDs=0x00010000,0x00020000",
  "GetStorageIDs(0x1004) 真机返回两个 slot 型 storage ID；标准 0x1005 对该两 ID 返回 0x2008（08d 实测）",
  "work/ptp_config/storage_ids.bin; 08d §5.2", "\u25c6", "ptp;storageids")
R("IO7-0086", "WF13", 2, "AF Info 边界", "RTOS", "middleware", "postboot5_r AF Info schema",
  "0xB4228", "", "", "", "", "", "4936 B = 13 TLV",
  "AF Info 4936 B = 13 TLV（PDAF 0x1A / PDAFFrame 0x1B=779x4 / PDAFFrameNum 0x1D / ContrastAFFrameNum 0x1C 等）；本轮仅转引 08d/738a，未新增直证",
  "analysis/443-data/08d-usb/section_r3.md §5.4; analysis/738a-443原始目录逐文件核对-20261213.md U7", "\u25c7",
  "ptp;afinfo;boundary")

# ============================ WF13 网络 ============================
R("IO7-0087", "WF13", 3, "网络启动链", "USER", "app", "rootfs0:/etc/init.d/S10-ifup",
  "", "", "", "", "", "", "cd /usr/pvc/bin; ./nwa &",
  "INIT 阶段只启 nwa；nwa 再按事件启 netstart/usbdevstart/usbhostinit/mediastart/bt 等脚本",
  "work/unpacked/rootfs0/tree/etc/init.d/S10-ifup; nwa.strings 服务表", "\u25c6",
  "init;nwa;startup")
R("IO7-0088", "WF13", 3, "网络启动链", "USER", "app", "rootfs0:/etc/init.d/netstart",
  "", "", "", "", "", "", "mount -t squashfs -r /dev/mtdblock1 /mnt/rfs2; wlan_setting; bt_setting; ./net &",
  "netstart 把第二个 slram 窗口 /dev/mtdblock1 挂到 /mnt/rfs2（rootfs1），再准备 WiFi/BT 并启 net",
  "work/unpacked/rootfs0/tree/etc/init.d/netstart", "\u25c6", "init;slram;rootfs1")
R("IO7-0089", "WF13", 3, "网络运行期配置", "USER", "middleware", "rootfs0:/usr/pvc/lib/libnetutil.so",
  "", "", "", "", "", "", "/tmp/NETUTIL_Config_*; /var/lighttpd_port.conf; /tmp/NETUTIL_Config_RtspdPort",
  "网络配置走 /tmp 文件：ModelInfo/UseLan/UseWifi/Version/Destination/ServiceMode/VideoSystem/ModelNumber/MediaKind/UseWifiDongle/RtspdPort/InitStreamType/LvClientType + lighttpd 端口文件",
  "work/unpacked/rootfs0/strings/usr/pvc/lib/libnetutil.so.strings:234-303; evidence/e5-network.txt", "\u25c6",
  "netutil;config;runtime")
R("IO7-0090", "WF13", 3, "HTTP 服务", "LINUX", "app", "rootfs0:/etc/lighttpd.conf",
  "160", "", "", "", "server.port", "", "unset -> default 80; document-root=/etc/www; /cam.cgi -> /etc/www/cam.fcgi (fastcgi)",
  "明文 HTTP 服务：默认 80，docroot /etc/www，/cam.cgi 走 lighttpd fastcgi socket /tmp/cam.fcgi.socket",
  "work/unpacked/rootfs0/tree/etc/lighttpd.conf:40-41,138-160,220-235", "\u25c6",
  "http;lighttpd;cgi")
R("IO7-0091", "WF13", 3, "HTTPS 服务", "LINUX", "app", "rootfs0:/etc/lighttpd_ssl.conf",
  "247-255", "", "", "", "server socket :443", "", "ssl.pemfile=/tmp/server.pem; TLS1.0/1.1 disabled; ECDHE/DHE cipher list",
  "HTTPS 服务：443，证书 /tmp/server.pem，禁用 TLS1.0/1.1/SSL2/3，指定 ECDHE/DHE-GCM 套件与 honor-cipher-order",
  "work/unpacked/rootfs0/tree/etc/lighttpd_ssl.conf:244-255; evidence/e5-network.txt", "\u25c6",
  "https;tls;lighttpd")
R("IO7-0092", "WF13", 3, "HTTPS 服务", "LINUX", "app", "rootfs0:/etc/lighttpd_json_ssl.conf",
  "", "", "", "", "", "", "52 FastCGI endpoints; :443; stream-response-body=1",
  "JSON API 配置：52 个端点（auth/gallery/preview/firmware/remote/flow/frame/media/lut/transfer）全部转 cam.fcgi，443+mod_openssl",
  "evidence/e5-network.txt（端点清单）", "\u25c6", "https;api;endpoints")
R("IO7-0093", "WF13", 3, "CGI 后端", "LINUX", "app", "rootfs0:/etc/www/cam.fcgi",
  "", "18640", "", "", "", "", "/tmp/unix_sockstream_psm_cgi; /tmp/camcgi1.lock/2.lock; /dev/exmem",
  "cam.fcgi 是 FastCGI 前端：连 psm 的 Unix socket、两个文件锁串行化、经 /dev/exmem 共享内存收发 XML/JSON",
  "work/unpacked/rootfs0/strings/etc/www/cam.fcgi.strings; evidence/e5-network.txt", "\u25c6",
  "cgi;psm;exmem")
R("IO7-0094", "WF13", 3, "CGI 后端", "LINUX", "app", "rootfs0:/etc/www/cam.fcgi",
  "", "", "", "", "", "", "X-Frame-Options deny; X-XSS-Protection; X-Content-Type-Options; Range; HTTP_AUTHORIZATION/SESSION_ID",
  "cam.fcgi 输出安全头并解析 Range/Authorization/Session；响应含 XML <camrply> 与 JSON Header/ResponseCode 两种",
  "work/unpacked/rootfs0/strings/etc/www/cam.fcgi.strings; evidence/e5-network.txt", "\u25c6",
  "cgi;http;security")
R("IO7-0095", "WF13", 3, "证书生成", "USER", "app", "rootfs0:/etc/init.d/make_cert_root",
  "", "", "", "", "", "", "openssl req/ca/x509; output /tmp/lighttpd/RCA/rca.pem+rca.key; root.pem",
  "自签 Root CA 生成脚本：openssl req -> openssl ca(selfsign,v3_ca) -> rca.pem/rca.key -> root.pem",
  "work/unpacked/rootfs0/tree/etc/init.d/make_cert_root:37-50; evidence/e5-network.txt", "\u25c6",
  "cert;openssl;rootca")
R("IO7-0096", "WF13", 3, "证书生成", "USER", "app", "rootfs0:/etc/init.d/make_cert_server",
  "", "", "", "", "", "", "genrsa 2048/aes256 -> req -> x509 -CA; SAN IP; server.pem=key+cert+root",
  "服务器证书链生成：2048-bit RSA（AES256 保护），支持 subjectAltName，最终 /tmp/server.pem = server.key+server.crt+root.pem",
  "work/unpacked/rootfs0/tree/etc/init.d/make_cert_server:44-80; evidence/e5-network.txt", "\u25c6",
  "cert;openssl;serverpem")
R("IO7-0097", "WF13", 3, "证书生成", "USER", "app", "rootfs1:/usr/pvc/bin/psm",
  "", "", "", "", "", "", "3650 days; -n \"LUMIX %s %s/"; .lumix.local; -a \"IP:%s/"; password=固件内固定 8 位常量（本地 evidence 保留原文，上传前需脱敏）",
  "psm 调证书脚本的参数：有效期 3650 天、CN='LUMIX <model> <serial>'、服务器 CN='<name>.lumix.local'、SAN=IP:<ip>、脚本口令为固件内固定常量（本地 evidence 保留原文，上传前需脱敏）",
  "work/unpacked/rootfs1/strings/usr/pvc/bin/psm.strings:6681-6712; evidence/e5-network.txt", "\u25c6",
  "cert;psm;params")
R("IO7-0098", "WF13", 3, "证书生成", "USER", "app", "rootfs0:/usr/pvc/etc/ssl/certs/root_certs.cer + psm",
  "", "", "", "", "", "", "PsmEvt_HttpServerPreserveRootCer/Key; PsmEvt_Cer_Set",
  "psm 支持主机下发的证书/私钥（Cer_Set）与 Root CA 保留；root 证书在 /usr/pvc/etc/ssl/certs/root_certs.cer，指纹经 openssl 输出 /tmp/pem_info.txt",
  "work/unpacked/rootfs1/strings/usr/pvc/bin/psm.strings:6640-6660; libnetutil GetHttpServerPemFingerprint", "\u25c6",
  "cert;psm;runtime")
R("IO7-0099", "WF13", 3, "WiFi AP 配置", "USER", "app", "rootfs0:/etc/hostapd.conf",
  "", "77287", "", "", "", "", "ssid=AP_SC2006; hw_mode=g; channel=1; auth_algs=3; max_num_sta=255",
  "hostapd 缺省 AP：SSID AP_SC2006、2.4G ch1、开放认证（配置文件内无 WPA 段）、最多 255 客户端",
  "work/unpacked/rootfs0/tree/etc/hostapd.conf; evidence/e5-network.txt", "\u25c6",
  "wifi;hostapd;ap")
R("IO7-0100", "WF13", 3, "WiFi STA 配置", "USER", "app", "rootfs0:/etc/wpa_supplicant.conf",
  "", "", "", "", "", "", "ctrl_interface=/var/run/wpa_supplicant; update_config=1; network{key_mgmt=NONE}",
  "wpa_supplicant 缺省为开放网络、允许更新配置；实际连接参数由 psm 写入/覆盖",
  "work/unpacked/rootfs0/tree/etc/wpa_supplicant.conf", "\u25c6", "wifi;wpa;sta")
R("IO7-0101", "WF13", 3, "DHCP", "USER", "app", "rootfs1:/usr/pvc/bin/psm",
  "", "", "", "", "", "", "exec /usr/sbin/dhcpd or dhcpcd; /var/lib/dhcp/dhcpd.conf; dhcpd.leases",
  "psm 在 AP 模式起 dhcpd、STA 模式起 dhcpcd；dhcpd 配置与租约写 /var/lib/dhcp，并有 psmthd_watchdhcpc 监视线程",
  "work/unpacked/rootfs1/strings/usr/pvc/bin/psm.strings:3585,6749-6772; evidence/e5-network.txt", "\u25c6",
  "dhcp;psm;ap")
R("IO7-0102", "WF13", 3, "防火墙", "USER", "app", "rootfs1:/usr/pvc/bin/psm",
  "", "", "", "", "", "", "iptables -I/-D INPUT -p tcp --dport %d -j DROP",
  "psm 运行期用 iptables 对指定 TCP 端口做 INPUT DROP/删除（端口级开关，配合服务启停）",
  "work/unpacked/rootfs1/strings/usr/pvc/bin/psm.strings:3912; evidence/e5-network.txt", "\u25c6",
  "iptables;psm;security")
R("IO7-0103", "WF13", 3, "RTSP", "USER", "app", "rootfs1:/usr/pvc/bin/rtsp",
  "", "", "", "", "", "", "RTSP/1.0 200 OK; Content-Base rtsp://%s/%s/; Transport RTP/AVP/TCP interleaved / UDP client_port",
  "rtsp 实现 RTSP 1.0 服务端：会话/传输协商（TCP interleaved 或 UDP 对端口）、Content-Base、Describe 参数",
  "work/unpacked/rootfs1/strings/usr/pvc/bin/rtsp.strings:180-230; evidence/e5-network.txt", "\u25c6",
  "rtsp;streaming")
R("IO7-0104", "WF13", 3, "RTSP", "USER", "app", "rootfs0:/etc/rtsp/* + psm",
  "", "", "", "", "", "", "rtsp_uri_video='stream'; rtsp_uri_audio='stream/trackID=2'; psm pkill -f rtsp/rtp",
  "RTSP URI 静态文件给出视频/音频 track 路径；psm 负责 pkill rtsp/rtp 做停止；监听端口由 /tmp/NETUTIL_Config_RtspdPort 运行期决定（○ 默认值待定）",
  "work/unpacked/rootfs0/tree/etc/rtsp/rtsp_uri_video,rtsp_uri_audio; psm.strings:3884-3885; libnetutil RtspdPort", "\u25c6",
  "rtsp;uri;port")
R("IO7-0105", "WF13", 3, "DLNA", "USER", "app", "rootfs1:/usr/pvc/bin/dlna",
  "", "", "", "", "", "", "SSDP 239.255.255.250:1900; presentationURL http://%s:80%s; X_PTPPortNo 15740",
  "dlna 守护：SSDP 发现用 1900 组播、设备描述 presentationURL 用 80 端口、PTP 端口广告 15740；UPnP AVTransport 服务",
  "work/unpacked/rootfs1/strings/usr/pvc/bin/dlna.strings:1970-2020,2489-2528; evidence/e5-network.txt", "\u25c6",
  "dlna;upnp;ssdp")
R("IO7-0106", "WF13", 3, "WiFi 驱动", "LINUX", "driver",
  "rootfs1:/lib/modules/4.19.124/extra/wlan.ko", "", "7208064", "", "", "", "",
  "build path .../DevelopSoft/qualcomm/QCA9377/AIO/.../qcacld-new/CORE/HDD/src/*.c; ath_hif_sdio_probe",
  "WiFi 为 Qualcomm QCA9377 + qcacld-new HDD 驱动、SDIO 总线（443 的 QCA9377 推断由此证实）",
  "work/unpacked/rootfs1/strings/lib/modules/4.19.124/extra/wlan.ko.strings:12855-13021; evidence/e5-network.txt", "\u25c6",
  "wifi;qca9377;driver")
R("IO7-0107", "WF13", 3, "WiFi 固件", "LINUX", "driver", "rootfs1:/lib/firmware",
  "", "", "", "", "", "", "qwlan30.bin 608K; bdwlan30.bin 8K; otp30.bin 28K; utf30.bin 368K; ar3k/*; wlan_org/*",
  "QCA9377 所需 WLAN 固件/板级数据齐全（qwlan30/bdwlan30/otp30/utf30），另有 Bluetooth ar3k；wlan_org 存 regulatory.db 与 3 份 qcom_cfg.ini 变体",
  "work/unpacked/rootfs1/tree/lib/firmware/; evidence/e5-network.txt", "\u25c6",
  "wifi;firmware;regulatory")
R("IO7-0108", "WF13", 3, "WiFi 启停", "USER", "app", "rootfs0:/etc/init.d/netdevstart",
  "", "", "", "", "", "", "argv: country ACS WIDTH sdio|pcie rst_l pcie_idx; iw reg set; qcom_cfg.ini symlink",
  "netdevstart 参数化选择国家码/ACS/信道宽度/总线(sdio|pcie)/PCIe 复位脚，并按配置切换 qcom_cfg.ini 变体",
  "work/unpacked/rootfs0/tree/etc/init.d/netdevstart:1-200; evidence/e5-network.txt", "\u25c6",
  "wifi;startup;config")
R("IO7-0109", "WF13", 3, "USB 网共享", "USER", "app", "rootfs0:/etc/init.d/usbtethering_standard",
  "", "", "", "", "", "", "iface usb0; rndis_host; default MAC 20:C6:EB:EF:02:00",
  "标准 USB 网共享：加载 rndis_host，等 usb0 出现，必要时补默认 MAC 并 ifconfig up；结果写 /tmp/usbtethering_standard_result",
  "work/unpacked/rootfs0/tree/etc/init.d/usbtethering_standard:1-80; evidence/e5-network.txt", "\u25c6",
  "usb;tethering;rndis")
R("IO7-0110", "WF13", 3, "USB 网共享", "USER", "app", "rootfs0:/etc/init.d/usbtethering_iphone",
  "", "", "", "", "", "", "iface eth0; ipheth; usbmuxd",
  "iPhone 网共享：加载 ipheth 并起 usbmuxd，等 eth0 链路；两条网共享路径由 netutil 的 tethering 类型选择",
  "work/unpacked/rootfs0/tree/etc/init.d/usbtethering_iphone:1-90; libnetutil Get/SetUsbTetheringType", "\u25c6",
  "usb;tethering;iphone")
R("IO7-0111", "WF13", 3, "USB WiFi dongle", "USER", "app", "rootfs0:/etc/init.d/wifidonglestart",
  "", "", "", "", "", "", "rt3070sta/rtnet3070sta/rtutil3070sta; 8821au; 8812au",
  "外接 USB WiFi dongle 支持：Ralink RT3070 与 Realtek 8811/8812AU；netutil 另有 r8152/ax88179 有线 dongle 识别字符串",
  "work/unpacked/rootfs0/tree/etc/init.d/wifidonglestart:10-45; libnetutil 字符串", "\u25c6",
  "usb;wifi;dongle")

R("IO7-0116", "WF12", 3, "SD 时钟选择", "LINUX", "driver",
  "sdd.ko DD_Top_Get/Set_CLKSEL1_SDCLK0/1", "0x18408-0x18464", "", "", "",
  "CCU+0x0", "[5:0]/bit7; [13:8]/bit15",
  "SDCLK0: get=w0&0x3f，set=(val&0x3f)|0x80；SDCLK1: get=ubfx(w0,8,6)，set=(val<<8)|0x8000",
  "sdd.ko 直接读写 CCU+0x0 的 CLKSEL1：SDCLK0 取 [5:0]、bit7 为写入指示；SDCLK1 取 [13:8]、bit15 为写入指示（时钟源选择，不经 clk framework）",
  "work/unpacked/kernel/modules/sdd.dis:29956-29992", "\u25c6",
  "sdd;ccu;clksel")
R("IO7-0117", "WF12", 3, "exsint 判据", "LINUX", "driver",
  "sdd.ko DD_Exs_Set_Debounce_* / DD_Exs_Set_INTSTAT", "0x182F0-0x183AC", "", "", "",
  "0x1BA00000(debounce)/0x1BA01000(INTSTAT)", "[31:0]",
  "DEBRSTX +0/ch；DEBTIM/DEBEN/INTMSK/SIGMON_Y 在 +4 的位域；INTSTAT 4 B/ch、2-bit",
  "0x1BA00000 窗口被 debounce 函数按 8 B/channel 使用、0x1BA01000 被 INTSTAT 按 4 B/channel 使用 ⇒ 两个 16 B 窗口确为 exsint 控制面（非 UHS-II PHY）",
  "work/unpacked/kernel/modules/sdd.dis:29820-29930", "\u25c6",
  "sdd;exsint;debounce")

# ============================ 汇总/勘误 ============================
R("IO7-0112", "WF12", 10, "汇总：SD 槽归属", "HW", "board", "S5M2X 双卡槽",
  "", "", "", "", "", "", "/dev/sdd0,/dev/sdd1 <- sdd.ko; mmc0 <- QCA9377 SDIO",
  "结论（◇）：两个用户 SD 槽由 sdd.ko 以 /dev/sdd0/1 提供（UHS-II 自实现）；Linux mmc0 是 WiFi SDIO 主机。与 522 模拟器把 mmc0 当 SD 卡的建模不同，需在跨域对齐时显式说明",
  "IO7-0012..0036 + 522 模拟器存储报告", "\u25c7", "summary;sd;conflict")
R("IO7-0113", "WF12", 10, "汇总：NAND 边界", "LINUX", "kernel", "S5M2X 板载 NAND",
  "", "", "", "", "", "", "Linux 不可达",
  "结论（◇）：板载 NAND 在 Linux 侧不可达（DTB disabled + root 在 slram + nvmd 是 XQD/CFE 驱动）；443 旧结论“/dev/nvmd0 是 NAND 写入面”只能改为“驱动语义待重判、节点绑定 ○”；禁写红线不变",
  "IO7-0004/0005/0007/0049/0052", "\u25c7", "summary;nand;correction")
R("IO7-0114", "WF13", 4, "汇总：PID 人格", "HOST", "protocol", "USB 枚举人格",
  "", "", "", "", "", "", "2382/2370/2372/2834",
  "结论：2382=普通 PTP(tether)、2370=服务模式、2372=gadget 脚本缺省、2834=大容量存储；PID 不是 usbd 静态常量而是运行期 ICC+脚本+内核三源",
  "IO7-0066/0068/0072", "\u25c6", "summary;usb;pid")
R("IO7-0115", "WF13", 4, "汇总：PTP 分发器定位", "RTOS", "middleware", "postboot5_r",
  "0x105520", "", "", "", "", "", "correction: not 0x108420",
  "勘误：443 08d §6 把 opcode 比较树记在 file 0x108420；本轮指令级定位为 0x105520（0x108420 处是另一函数，无 opcode 比较）",
  "evidence/e3-ptp-dispatch.txt vs analysis/443-data/08d-usb/section_r3.md §6", "\u25c6",
  "correction;ptp;dispatch")

# schema 规则：无地址的事实行（脚本/配置/协议步骤）tags 必须含 flow
for _r in ROWS:
    if not any([_r[7], _r[9], _r[10], _r[11]]) and "flow" not in (_r[17] or ""):
        _r[17] = (_r[17] + ";flow") if _r[17] else "flow"

OUT = os.path.join(os.path.dirname(__file__), "..", "rows.csv")
with open(OUT, "w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(HEADER)
    w.writerows(ROWS)
print("rows:", len(ROWS), "->", os.path.abspath(OUT))
from collections import Counter
c = Counter(r[16] for r in ROWS)
print("confidence:", dict(c))
