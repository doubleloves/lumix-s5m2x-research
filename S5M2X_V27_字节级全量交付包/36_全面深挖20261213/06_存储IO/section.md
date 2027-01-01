# 06-io 深挖：存储 / USB-PTP / 网络（WF12 / WF13）

> 对象：LUMIX DC-S5M2X（机型码 MC8223X）V2.7 固件包。
> 范围：**WF12 存储**（NAND 边界、SD/UHS-II、DFS/exFAT/ipcufs、USB Mass Storage、USB SSD）与
> **WF13 USB/PTP/网络**（dwc3/UDC、configfs gadget、FunctionFS、PTP 0x94xx、PTP/IP、HTTP/HTTPS/RTSP/DLNA/WiFi）。
> 方法：**纯离线**读既有解包工件、GPL 源码树、反汇编与真机只读工件；**未连接相机、未启动 QEMU、未联网、未写 NAND、未改任何包/镜像**。
> 等级：`◆` 直证（字节/指令/源码行/实测工件）｜`◇` 强推断｜`○` 未验证。
> 数据：`rows.csv`（117 行，`◆` 109 / `◇` 8）、`relations.csv`（32 条写者→读者关系）、`graph.json`（WF12/WF13 两图）、`evidence/`（e1–e8）。
> 本域**不写**服务模式调试控制台细节（属 07 域）；只涉及 USB 枚举报文/人格/PID 的数据面事实。

> ⛔ **主控安全裁决（必须与本文结论一起读）**：本文从 `nvmd.ko` 的 `.modinfo`/PCI alias/符号层证明它是 **XQD/CFexpress（PCIe）驱动**（◆），但**没有**证明相机上 `/dev/nvmd0` 这个运行期节点到底绑定谁。`AGENTS.md` 的现行红线仍把 `/dev/nvmd0` 视为 NAND 写入面并禁止写；在该节点的只读身份（`ls -l /dev/nvmd0`、sysfs class、lspci、模块绑定）被真机只读确认前，**红线不放宽、不拿本结论去尝试写入**。本文只改“驱动语义”，不改“能不能写”的操作禁令。

---

## 0. 一句话结论

1. **运行期 DTB 只有一个 MMC 主机 `mmc0@0x19830000`（sdhci-3.0），NAND 节点 `disabled`，Linux root 是 slram（DRAM）窗口 `/dev/mtdblock0`**（◆，DEEP-06-0001…0008）。
2. **两个用户 SD 卡槽不是 Linux MMC**：由松下私有 `sdd.ko` 直驱 `0x19820000`（SD1）与 `0x19824000`（SD2），对用户态暴露字符设备 `/dev/sdd0`、`/dev/sdd1`，UHS-II 初始化在驱动内自实现（◆/◇，DEEP-06-0009…0036、0112）。
3. **`mmc0` 是 QCA9377 的 SDIO 主机**：WiFi 启动脚本的 `sdio` 分支先 `modprobe sdhci_milbeaut` 再 `modprobe wlan`；`sdhci-milbeaut` 在 `max-clock-with-jitter` 下把 SDR25 压到 **44.425 MHz**（◆/◇，DEEP-06-0032/0035/0106）。
4. **`nvmd.ko` 是 XQD/CFexpress（PCIe）驱动，不是 NAND 驱动**：modinfo `description=XQD/CFexpress Device Driver for Linux`，PCI alias class 01/80、01/08/02（◆，DEEP-06-0049…0051）。⇒ 旧口径“`/dev/nvmd0` 是板载 NAND 写入面”只能改为“驱动语义待重判、节点绑定 ○”；禁写红线不变。
5. **USB 设备侧 Mass Storage 的 BOT 在用户态**：内核 `g_pvc_mass_storage.ko` 只做 CBW/CSW 队列（ioctl `'g'` 0–8），`ua` 用户态用 `/dev/g_ms` + `/dev/scullp0` 实现 SCSI 命令，扇区读写转 `DFSLib_Device*` 到 SD/USB SSD（◆，DEEP-06-0054…0059、0062）。
6. **usbd 的功能人格来自运行期**：7×32 B 身份表（`usb_f_acm/acm/GS0`、`ffs/{msc,mnt,ptp,hid}`）选中功能；`usbd` 内**没有任何 PID/VID 立即数**，`04DA:2382/2370` 由 RTOS/ICC 下发，`2372` 只是 usbgadget 脚本缺省，`2834` 是内核常量（◆，DEEP-06-0063…0072、0114）。
7. **PTP/IP 监听 TCP 15740 + TLS1.2**：`ptpip` 用 `movk w0,#0x7c3d,lsl#16` 组 `sin_port=0x3d7c`，证书 `= /tmp/server.pem`，15 项类型表（type0 也有 handler），并把报文不透明转发到 `/tmp/unix_sockstream_ptpip`（◆，DEEP-06-0073…0076）。
8. **PTP opcode 分发树在 postboot5_r 的 file `0x105520`（不是 08d 记的 `0x108420`）**：`ldrh w1,[req+6]` 取 opcode，payload=容器+0xC、长度=容器+0x10，响应码写响应容器+6；显式处理 31 个 opcode（含 0x9403/9416/9421/9422/9423），`0x9401` 不在本树（◆/◇，DEEP-06-0077…0083、0115）。
9. **HTTPS/PTP-IP 共用同一套运行期证书链**：psm 调 `make_cert_root`/`make_cert_server`（自签 Root CA、RSA-2048、3650 天、CN=`LUMIX <model> <serial>`、服务器名 `<name>.lumix.local`、SAN IP），输出 `/tmp/server.pem` 给 lighttpd 443 与 ptpip；HTTP 有明文 80（`/cam.cgi`）与 JSON 443（52 个 FastCGI 端点）两种配置（◆，DEEP-06-0090…0098）。
10. **WiFi = Qualcomm QCA9377（SDIO，qcacld-new）**：`wlan.ko` 构建路径含 `DevelopSoft/qualcomm/QCA9377/AIO/.../qcacld-new/...`，固件 `qwlan30.bin/bdwlan30.bin/otp30.bin/utf30.bin` 齐全，`netdevstart` 参数化国家码/ACS/信道宽度/总线（◆，DEEP-06-0106…0108）。

---

## 1. 口径、方法与边界

| 项 | 本域做法 |
|---|---|
| 地址口径 | `sdd.ko`/`nvmd.ko`/`usb_mem.ko`：file=模块文件偏移（未 strip，可回 ELF/symbol）；`usbd`/`ptpip`：ET_EXEC，`VA = file + 0x400000`（seg0）/`+0x410000`（seg1）；`postboot5_r`：LOAD 容器，**只给 file/容器相对偏移**，VA/PA 未钉死 |
| DTB/DTS | 运行期 `work/unpacked/dtb/devicetree.dts`（发行版实际）与 GPL 源码树 `work/oss/panasonic/linux-4.19.124/arch/arm64/boot/dts/socionext/pvc04v-MC8223X.{dts,dtsi}`（作者意图）**分开引用**，差异单列为证据 |
| 反汇编 | `work/unpacked/kernel/modules/*.dis`（既有 `objdump -dr` 工件）+ 本轮 Capstone 复核（postboot5、usbd、ptpip、sdd） |
| 真机数据 | 只引用既有只读工件：`work/ptp_config/device_info.bin`、`storage_ids.bin`、R08/R107/R182/R511 等报告结论；**本轮未产生新的真机数据** |
| 规范 | 18 列 `rows.csv` 与 `analysis/443-S5M2X_V27_交付包/05_数据/schema.md` 一致；`relations.csv` 7 列（本轮 lead 追加要求） |
| 合规 | 不含 AES 密钥本体、不含机身序列号值（DeviceInfo 序列号只写长度并脱敏）、不涉及 S9、不含公网 IP/口令；全部产物留在本地 |

**本域不能从静态得出的边界**（详见 §5）：运行期实际挂载选项（exFAT `discard`）、HTTP/RTSP 的最终端口值、PTP `0x9401` 真正的应答层、eMMC/CFexpress 是否在该机型硬件上装配、证书是否为每台唯一等。

---

## 2. WF12 存储

### 2.1 运行期 DTB / GPL DTS / defconfig 三方对照

| 事实 | 运行期 DTB（发行值） | GPL DTS（作者意图） | 置信 |
|---|---|---|---|
| SDHCI 主机 | 只有 `mmc0@0x19830000`，`compatible=socionext,milbeaut-m20v-sdhci-3.0`，reg 0x4000，IRQ 186，bus-width 4，`status=okay` | `sd0: mmc0@19830000` 同兼容串（无 status/uhs 属性） | ◆ |
| mmc0 额外属性 | `sd-uhs-sdr25`、`max-clock-with-jitter` | 无 | ◆ |
| SD1/SD2（UHS-II） | 不存在（节点被整段注释后未编入） | `sd1@19820000`、`sd2@19824000`（sdhci-4.0，reg-names `uhs1/uhs2/uhs2_sn`）**整段注释** | ◆ |
| NAND | `nand-controller@19800000 status=disabled`（compat `cdns,hp-nfc`，reg 0x19800000+sdma 0x19000000） | 同节点但未 disabled；ecc-sec-size=1024、IRQ 199、reset | ◆ |
| 根文件系统 | — | `bootargs="rdinit=/sbin/finit root=/dev/mtdblock0 slram=slram0,0x4012A0000,+0x00400000,slram1,0x4016A0000,+0x02060000 ..."` | ◆ |
| 内核配置 | defconfig：`CONFIG_MMC_SDHCI_MILBEAUT=m`、`CONFIG_MTD_NAND_CDN_HPNFC=y`、`CONFIG_MTD_SLRAM=y`、`CONFIG_MTD_BLOCK=y`、`CONFIG_EXFAT_FS=y` | — | ◆ |
| USB | `usb31@19880000`（glue 0x1BA60000/0x20000）+ `dwc3@19880000`（IRQ 185，`dr_mode="peripheral"`） | 同结构，注释 `/* or host */` | ◆ |

**关键推论（分割）**：
- `root=/dev/mtdblock0` + `slram=...` ⇒ **Linux rootfs0/rootfs1 是 loader1 预载到 DRAM 0x4_012A0000/0x4_016A0000 的 RAM 映像**；`mtdblock0/1` 是 slram 的块设备视图，不是 NAND 上的文件系统（◆）。
- NAND 控制器节点 `disabled` ⇒ Cadence HP-NFC 驱动即使编进内核也不会 probe 板载 NAND（◆）。
- 运行期 DTB 比 GPL DTS **多** `sd-uhs-sdr25`+`max-clock-with-jitter` ⇒ 发行固件把 mmc0 的时钟/时序按“SDIO/无卡槽”约束收窄（见 2.2）。

### 2.2 谁拥有 SD 卡槽：`sdd.ko` 直驱 vs `mmc0`

**证据链（按强度排序）**：

1. `sdd.ko` 是**字符设备驱动**，不是 MMC host：`register_chrdev_region`+`cdev_add` 注册 `sdd`（strings `v11 sdd attach start`、`cdev_add error`），fops 为 `v11_sdd_fops`，入口 `SDD_Open/SDD_Read/SDD_Write/SDD_Ioctl`（◆）。
2. `sdd.ko` 直接 `__ioremap` SD 控制器寄存器：`0x19820000`(len 0x254)、`0x19828000`(len 0x324)、`0x1982C000`(len 0x324)、`0x19824000`(len 0x254)（◆，§2.3），完全绕开 Linux MMC/SDHCI 核心。
3. `sdd.ko` 名字里就分 `sd_ch1/md_sd1_main.c`、`sd_ch2/md_sd2_main.c` 两套 bottom，strings 有 `SDIO1/2 initialize(UHS2)/(UHS1)`、`sd1_uhs1/sd1_uhs2/sd2_uhs1/sd2_uhs2` ⇒ 两个卡槽的 UHS-II 在驱动内自实现（◆）。
4. DFS 打开 `/dev/sdd0`、`/dev/sdd1` 并 `modprobe sdd debug_log_addr=%lld debug_log_size=%d`；卡槽 EEPROM 操作也按 `[drv info sd]`/`[drv info sd2]` 两套（◆）。
5. `mmc0` 侧：`netdevstart` 的 WiFi `sdio` 分支先 `modprobe sdhci_milbeaut` 再 `modprobe wlan`；`wlan.ko` 是 QCA9377 SDIO 的 qcacld 驱动；`sdhci-milbeaut` 的 jitter 时钟表把 SDR25 限制在 44.425 MHz（◆/◇）。

⇒ **结论（◇）**：**用户 SD 槽 = sdd.ko 的 `/dev/sdd0`(/ `/dev/sdd1`)；`mmc0@0x19830000` = QCA9377 SDIO 主机**。这与 522 模拟器“SDHCI/SD→mmcblk0 exFAT”的建模不同（模拟器把 mmc0 当用户卡槽），跨域引用时必须分开写（见 §6）。

### 2.3 `sdd.ko` 地址级寄存器面（新增直证）

| 窗口/函数 | file 偏移（sdd.dis） | 物理基址 | 长度 | 用途 |
|---|---:|---:|---:|---|
| `MD_SD1_Reg_Init` | 0x17158/0x1715C | `0x19820000` | 0x254 | SD 通道 1 UHS-I host 寄存器 |
| `MD_SD1_Reg_Init` | 0x170FC/0x17104 | `0x19828000` | 0x324 | SD 通道 1 UHS-II link/PHY |
| `MD_SD2_Reg_Init` | 0x2409C/0x240A4 | `0x1982C000` | 0x324 | SD 通道 2 UHS-II 寄存器 |
| `MD_SD2_Reg_Init` | 0x240F8/0x24100 | `0x19824000` | 0x254 | SD 通道 2 UHS-I host 寄存器 |
| `Register_Access_Init` | 0x185C0/0x185C4 | `0xD150000` | 0x800 | misc_top（SD 顶层控制/桥接） |
| `Register_Access_Init` | 0x18608/0x18620 | `0x1BA00000` | 0x10 | exsint mask 页（**不是 UHS-II PHY**） |
| `Register_Access_Init` | 0x18670/0x18674 | `0x1BA01000` | 0x10 | exsint status 页 |
| `Register_Access_Init` | 0x186C8/0x186D0 | `0xD152000` | 0x1000 | **CCU**（时钟门/选择） |
| `Register_Access_Init` | 0x18720/0x18728 | `0xD151000` | 0x500 | pinctrl/GPIO |
| `Register_Access_Init` | 0x18778/0x18780 | `0xDFFB000` | 0x500 | PMC pinctrl/EXIU |

- **纠错**：443 未决 #4 把 `0x1BA00000/0x1BA01000` 猜成“UHS-II PHY/控制”。本轮直证：sdd 的 `DD_Exs_Set_Debounce_DEBRSTX/DEBTIM/DEBEN/INTMSK/SIGMON_Y`（0x182F0–0x183AC）按 8 B/channel 使用 **0x1BA00000** 窗口（DEBRSTX +0、其余在 +4 的位域），`DD_Exs_Set_INTSTAT`（0x18358）按 4 B/channel 写 **0x1BA01000**；运行期 DTB 的 `exsint@1ba01010`（intstat 0x1BA01010 + intmsk 0x1BA00020）也在同两页 ⇒ 这是**exsint 外部中断 debounce/状态控制面**，不是 UHS-II PHY（◆）。
- **CCU 时钟选择**：`DD_Top_Get/Set_CLKSEL1_SDCLK0`（0x18408/0x18438）取/写 `CCU+0x0` 的 [5:0]（写时 OR bit7）；`…SDCLK1`（0x18420/0x18450）取/写 [13:8]（写时 OR bit15）⇒ sdd 自己选 SD 时钟源，不经 clk framework（◆，DEEP-06-0112）。
- **CLKSTOP 寄存器**：`Register_Access_Set_CLKSTOP(w0=n,w1=bit,w2=val)` 实际写 `CCU + (n*4-4) + 0xA0`，2-bit 字段值 `((val&1)|2)<<bit`。`SDD_Open`：
  - dev0（SD 通道 0）写 `CCU+0xA0` bit4/bit6（值 `2<<bit`）⇒ 释放该通道时钟停止；
  - dev1（SD 通道 1）写同寄存器 bit12/bit14（8 位间隔）。（◆）
- **时钟档位表**：`.rodata:0x2E2A0` 起 7×8 B：`{mode,div} = {6,0x40},{5,0x20},{4,0x10},{3,8},{2,4},{1,2},{0,1}` ⇒ div 64→1 的档位梯；`sdd_botch_tbl` 紧跟其后（`0x38` 起 7×8 B，含 `{0,1}×2,{2,3},{4,0}` 的修正项）。（◆，基频未给出 ⇒ 绝对 Hz 为 ◇）
- **双实例模型**：`sdd_devinfo` `.bss` 0x330 字节 = 2×0x198，`SDD_Init` 逐实例建 event flag/semaphore/cyclic handler（周期 50 ms = `0x32`，`Sdd_CardDetectCheckTimerHandler`）。（◆）
- **debug log 窗口**：`sdd_debug_log_init(addr,size)` 直接 `__ioremap` 调用者给的物理地址并记录 `size/4` 字长；DFS 以 `modprobe sdd debug_log_addr=… debug_log_size=…` 传入 ⇒ **debug log 缓冲区归属用户态/上层**，sdd 只管映射与写。（◆）

### 2.4 UHS-II、SD 协议与 424/429/431-433 对齐

- UHS-II 主机在 GPL DTS 有完整 reg 三元组但被注释；sdd.ko 自实现的窗口与注释节点一致（0x19820000/0x19828200/0x19828000、0x19824000/0x1982C200/0x1982C000）⇒ 429/431-433 讨论的 UHS-II 栈实际落在 **sdd.ko**，不是 Linux `sdhci-milbeaut`（◆/◇）。
- DTB 仍保留 UHS-II 卡检测中断命名（`uhs1-1/uhs1-2/uhs2-1/uhs2-2` → IRQ 0xBD/0xC0/0xC2/0xC5）⇒ 板级走线存在（◆）。
- `sdhci-milbeaut`（Linux 侧）寄存器面：`MLB_BCLKSEL 0x1E0`、`MLB_CS_PORT_CONTROL 0x1E4`、`MLB_SOFT_RESET 0x200`、`MLB_CR_SET 0x220`、`MLB_CR_SET2 0x224`、`MLB_CDR_SET 0x230`、`MLB_PV_SET5 0x250`；UHS2 参数写 `CR_SET2`（18VDD2SUP|GAP=1|DAP=1|MAXBLEN=0x200|NFCU）（◆）。
- `m20v_sd30_clk_table(_jitter)`：非 jitter 档 `LEGACY/HS/SDR12/SDR25=50 MHz, SDR50=100, SDR104=200`；jitter 档 `44.425 MHz, 80, 200`。运行期 DTB 启用 `max-clock-with-jitter` ⇒ **实际按 jitter 表**（◆）。这条与 429“快卡反而慢”的“档位试错”解释并不冲突：Linux 侧只有 WiFi SDIO 会走该表。

### 2.5 NAND 写入边界与 `nvmd` 纠错

- 板载 NAND：运行期 DTB `disabled` + Linux root 在 slram + defconfig 虽编 NAND 驱动但无 DTB 节点 ⇒ **Linux 没有写板载 NAND 的驱动路径**（◆/◇）。
- `nvmd.ko`：`.modinfo` 原文 `description=XQD/CFexpress Device Driver for Linux`、`depends=pvc_pci_power`、`alias=pci:v*d*sv*sd*bc01sc80i*`、`bc01sc08i02*`、参数 `CFE_CAPA_ADDR/CFE_SN_ADDR/CFE_FR_ADDR/CFE_VID_ADDR/APST_ENABLE/PCI_LANE_TYPE`；符号 `nvm_init_pci/nvm_probe/nvm_dev_ioctl/xqd_*/cfe_*`、DMA 队列 `nvmd_admin_sq/cq`、`nvmd_nvm_sq/cq`（◆）。
- ⇒ **`nvmd` 是 PCIe XQD/CFexpress 卡驱动；`/dev/nvmd0`（若存在）对应的不是板载 NAND**。旧口径“`/dev/nvmd0` 是真实 NAND 写入面、666 全可写”只能改为“驱动语义待重判、节点绑定 ○”；本机型是否装配 XQD/CFE 卡槽属硬件事实（○）。**禁写红线不变。**
- 板载 NAND 的真实写者仍是 loader1/RTOS/EL3 的更新引擎（443 §9.4 / R335）；本卷只保留边界，不重复其写路径（◆/◇）。

### 2.6 DFS / exFAT / ipcufs

| 项 | 值/直证 | 置信 |
|---|---|---|
| DFS 套接字 | `/tmp/unix_sockstream_dfs_th`（线程管理）、`/tmp/unix_sockstream_nwa`（向 nwa 报网络事件）、`/tmp/unix_sockstream_dfslib`（libDFSLib 客户） | ◆ |
| 设备面 | `/dev/sdd0`、`/dev/sdd1`（sdd.ko）；`/dev/sda`、`/dev/sdb`（USB SSD） | ◆ |
| sdd 装载 | `modprobe sdd debug_log_addr=%lld debug_log_size=%d` | ◆ |
| USB SSD 特殊路径 | `SDM_USBSSD_SGIO_T7s_physicalformat_01/03`（Samsung T7 物理格式化）、`SGIO_FORMAT`、`blockdev --flushbufs`、`fdisk -l`、`/sys/class/scsi_disk/*/cache_type`、`echo 1 > /sys/bus/usb/devices/{1-1,2-1}/remove` | ◆ |
| EEPROM | `libpvc_eeprom` 的 `pvc_eeprom_read/write`；错误串 `[drv info sd]`/`[drv info sd2]`/`[volume label]`/`XqdCfe` ⇒ SD1/SD2/CFE 三类介质都有 EEPROM 处理 | ◆ |
| exFAT | 内核 `CONFIG_EXFAT_FS=y`（staging 驱动）；支持 `discard` 挂载选项（`Opt_discard`/`"discard"`/`case Opt_discard`） | ◆（是否实际传 discard=○） |
| ipcufs | 文件系统名 `ipcufs`（`FS_REQUIRES_DEV`）；消息动作 `IFSA_MOUNTING=0x2000 … IFSA_CLOSE=0x200C`（13 条）；commem 0x8000 B（page buf 0x2000 + table），单次 DIO 4 MiB，MAX_DRV=16、MAX_INODE=65536、READDIR_MAX=44、path 520/name 516 | ◆ |

### 2.7 USB：设备侧 Mass Storage（`ua` 用户态 BOT）与主机侧 SSD

```
[主机]
  │ USB (BOT/UAS)
  ▼
dwc3@0x19880000 (peripheral, dr_mode=peripheral; host 模式由 hostmode=1 切)
  │  configfs/libcomposite
  ▼
g_pvc_mass_storage.ko  ← ioctl 'g' 0..8（GET_DATA/SET_DATA/COMMAND_STATUS/SET_*）
  │  /dev/g_ms
  ▼
ua (userspace)  → /dev/scullp0（物理页缓冲 ioctl：GETBUFLIST/GETPHYADDR/BUFCPY*）
  │  DFSLib_DeviceOpen/SectorRead/SectorWrite/GetGeoInfo
  ▼
DFS → /dev/sdd0,1 (SD) / /dev/sda,b (USB SSD)
```

- 内核 `pvc_mass_storage.c`：VID `0x04DA`、PID `0x2834`（内核常量），`CONFIG_PVCUSB_LUN=1`、`GET_MAX_LUN` 返回 `usblun-1`，SCSI INQ vendor/product/revision 长度 8/16/4（◆）。
- ioctl ABI：`PVCUSB_GET_DATA=_IOR('g',0)`、`SET_DATA=_IOW('g',1)`、`COMMAND_STATUS=_IOR('g',2)`、`SET_STATE=3`、`SET_STR_DATA=4`、`SET_DEV_DATA=5`、`SET_INQ_DATA=6`、`SET_CHARGE=7`、`SET_LUN=8`；结构体 `PVCUSB_GET_DATA_STRUCT/SET_DATA_STRUCT/DMA_INFO/COMMAND_STATUS/SET_STR/SET_DEV/SET_INQ`（◆）。
- `ua`：字符串直证 `/dev/g_ms`、`/dev/scullp0`、`/sys/class/udc/19880000.dwc3/current_speed`；SCSI 命令分派：INQUIRY/READ/WRITE/VERIFY/PREVENT-ALLOW/START-STOP/SYNC-CACHE/FORMAT-UNIT/REPORT-LUNS/SUPPORTED-OP；`MODE_SELECT` 明确不支持；`Lun=%ld, cannot access this card`（◆）。
- 主机侧：`usbhoststart` 设 `usb_storage quirks=054c:0cfe:u`、`modprobe xhci-plat-hcd`、`dwc3-milbeaut hostmode=1`；defconfig `CONFIG_USB_UAS=y`+`CONFIG_USB_STORAGE=y`+`CONFIG_USB_XHCI_HCD=y`；`usbhostinit` 起 `uhadev`+`uha`（◆）。
- 设备侧启动链：`usbdevicestart` = `scullp` → `dwc3` → `dwc3-milbeaut hostmode=0` → `libcomposite` → `g_pvc_mass_storage` → `ua`（◆）。

---

## 3. WF13 USB / PTP / 网络

### 3.1 `usbd` 功能身份表、描述符与人格

**7×32 B 身份表 @ file 0x8F78 / VA 0x408F78**（逐字节）：

| idx | Module | Function | Interface | UseFFS |
|---:|---|---|---|---:|
| 0 | `usb_f_acm` | `acm` | `GS0` | 0 |
| 1 | `usb_f_fs` | `ffs` | `msc` | 1 |
| 2 | `usb_f_fs` | `ffs` | `mnt` | 1 |
| 3 | `usb_f_fs` | `ffs` | `ptp` | 1 |
| 4 | — | — | — | —（全 0，host/无 gadget 模式） |
| 5 | `usb_f_fs` | `ffs` | `hid` | 1 |
| 6 | `usb_f_fs` | `ffs` | `ptp` | 1（第二个 PTP 入口） |

消费点：`0x404820` 读 `BSS[0x41A820]`，`lsl #5` 得步长，表基 `0x408F78`；字段 `+0/+8/+0x10/+0x18`（◆）。
身份结构：`+0x480 bcdUsb`、`+0x484 bcdDevice`、`+0x488 idVendor`、`+0x48C idProduct`、`+0x498 lang`、`+0x49C Serial`、`+0x4C0 Product`、`+0x4D4 Manufacture`、`+4 BusPower`（◆）。
`usbd` 全文件**没有** `0x2382/0x2370/0x2372/0x2380/0x2834/0x04DA` 的 movz/movk 立即数（◆ 负结果）。

**PID 人格表（区分普通/服务/调试/存储）**

| 人格 | VID:PID | 来源 | 置信 |
|---|---|---|---|
| 普通 PTP（tether） | `04DA:2382` | RTOS/ICC 运行期下发（`usbd` 无立即数；R08/R107 真机实测） | ◆ |
| 服务模式 | `04DA:2370` | RTOS/ICC 运行期下发（R107/R511） | ◆ |
| usbgadget 脚本缺省 | `04DA:2372` | `rootfs0:/etc/init.d/usbgadget:39` 缺省值 | ◆ |
| 大容量存储 | `04DA:2834` | `pvc_mass_storage.c:94` 内核常量 | ◆ |

> ACM/CDC 人格（`acm/GS0`，表 idx0）是调试/串口通路，其协议与用途属 07 域；本域只登记“存在该功能身份且 PID 运行期决定”。

**FunctionFS V2 描述符块**（三份 headers）：

| 功能 | file | length | flags | fs/hs/ss |
|---|---:|---:|---|---|
| PTP | 0x8978 | 0x84 | 0x207（含 0x200 PHYADDR_REMAP） | 4/4/7 |
| MNT | 0x9590 | 0x84 | 0x207 | 4/4/7 |
| HID | 0x98F8 | 0x69 | 0x7（无 PHYADDR_REMAP） | 3/3/4 |

`FUNCTIONFS_PHYADDR_REMAP=512`（GPL `include/uapi/linux/usb/functionfs.h:43`）；`usbd` 打开 `/dev/usb_mem`，`usb_mem.ko` 用 `memstart_addr/kimage_voffset` 把内核物理地址交用户态 ⇒ **PTP/MNT 走物理地址重映射，HID 不走**（◆）。

`usbd` 启动动作：写 `/tmp/usbgadget.conf`（13 字段格式串 VA 0x4092F0）→ `system("/etc/init.d/usbgadget start …")` → 读 `/sys/class/udc` 绑定 UDC（◆）。

### 3.2 PTP/IP（`ptpip`）

| 项 | 直证 | 置信 |
|---|---|---|
| 监听 | `mov w0,#2; movk w0,#0x7c3d,lsl#16; str`（file 0x46B0–0x46BC）⇒ `sin_family=2`, `sin_port` 字节 `3d 7c` = **15740** | ◆ |
| TLS | `TLSv1_2_method`（file 0xCB2）、`SSL_CTX_use_certificate/PrivateKey`、证书 `/tmp/server.pem`（0x9858）、cipher `TLSv1.2:!IDEA:!3DES:!SEED:!MD5:!SHA1:!NULL:!ADH`（0x98D0） | ◆ |
| 本地中继 | `/tmp/unix_sockstream_ptpip`（0x9910）+ `pvc_mem_open_no_sync/pvc_mmap/pvc_exmem_cache_flush_dcache`（经 /dev/exmem 共享内存） | ◆ |
| 类型分派 | 15×u64 表 @ file 0xA230（VA 0x40A230）：type0=0x404E00、1=0x404A20、3=0x404C20、6=0x404E30、9=0x405058、10=0x405210、11=0x4055F0、12=0x405758、13=0x405AA8、14=0x405B98；2/4/5/7/8=NULL；分派循环 `cmp #0xe`+`blr` | ◆ |
| 不透明转发 | 全文件 0 处 `movz #0x94xx`、无 DeviceInfo/AFInfo 串 | ◆ 负结果 |

⇒ 任务书里“在 ptpip 里找 0x94xx handler”的假设不成立（与 08d 一致，本轮用更完整扫描复核并补上 type0 handler 与表地址）。

### 3.3 PTP 应答器（`postboot5_r`）——分发器定位与容器布局

**勘误**：08d §6 记“主树 file `0x108420`–`0x108E80`”。本轮 Capstone 复核：`0x108420` 处是另一函数（写状态字/调 0x1083B0），**没有任何 opcode 比较**；真正的 opcode 分发树在 **file `0x105520`–`0x105FE8`**（◆）：

```
105520  stp x19,x20,[sp,#-0x30]!
105528  mov x19,x0            ; req
105544  adrp x3,#0x105000
105548  ldr  x2,[x3,#0xfe8]   ; 全局请求指针
10554C  ldrh w1,[x2,#6]       ; opcode = PTP 容器 +6
105550  mov  w4,#0x940b
105554  cmp  w1,w4
105558  b.eq #0x105cdc        ; 0x940b handler
...
```

- 容器布局（指令级）：`+0x00` 为类型（handler 先判 `==1` 才处理 command），`+0x06` opcode u16，`+0x08` 容器指针，`+0x0C` payload 起点，`+0x10` 总长度；每 handler 先查 `len > 0xB`（即去掉 12 B 容器头）（◆）。
- 响应码写响应容器 `+6`：`0x2001`=OK、`0x201D`=GeneralError，另见 `0x2002/0x2009/0x200C/0x200E/0x2013/0x2019`（◆）。
- **本树显式比较的 31 个 opcode（含 0x9409）**（逐 `cmp`+`b.eq` 提取）：

```
0x1007 1009 100A 100C 100D 1014 1016 101B
0x9110 9112 9116
0x9403 9409 940B 940F 9411 9415 9416 9418 9421 9422 9423
0x9606 9607 9704 9801 9803 9805 9902 9904 9905
```

  各 opcode → handler file 偏移（节选）：`0x1007→0x1059DC`、`0x1009→0x105A40`、`0x100C→0x105B98`、`0x100D→0x105AC4`、`0x100A→0x1056B8`、`0x1014→0x105870`、`0x101B→0x1058C0`（与 0x9112 共享）、`0x1016→0x105920`、`0x9110→0x105894`、`0x9112→0x1058C0`、`0x9116→0x105C78`、`0x9409→0x105760`、`0x9403→0x1059EC`、`0x940B→0x105CDC`、`0x9411→0x105C98`、`0x9415→0x105A9C`、`0x9416→0x105CF8`、`0x9421→0x105BD0`、`0x9422→0x105930`、`0x9423→0x1055A8`（b.ne 型，body=比较块+4）、`0x9606→0x105CC0`、`0x9607→0x105818`、`0x9704→0x105BB4`、`0x9801→0x105870`、`0x9803→0x105870`、`0x9805→0x105B24`、`0x9902→0x105BE8`、`0x9904→0x105988`、`0x9905→0x105608`（◆）。
- **`0x9416`** handler（file 0x105CF8）：`strb wzr,[sp,#0x2f]` → payload 首字节交 `0xC0460` 判型 → 写 `0x2001/0x201D`；`0x9416` 作为 u16 也出现在数据区 **0x24224 / 0x46F3C**（AF 点/记录表候选，◇）。
- **`0x9403`**：调 `0xBA540`，按 16-bit 返回映射 `0x2019/0x2001/0x201D`；**`0x9423`** 先要求容器类型=1 再调 `0xC29A0`（◆）。
- **property 通道**单独分派（file 0x100824）：`0x5001/0x5007/0x500A/0x500D/0x500F`；`0x5001`（BatteryLevel）走 `0x1000E0/0x1001C0`（◆）。
- **广告面 vs 实现面**：DeviceInfo 广告 19 个 op，但本树只覆盖其中 6 个（`0x1007/1009/100A/1014/1016/101B`）；`0x1001/1002/1003/1004/1005/1006/1008/100B/100F/1015/9102/9103/9104` 与 **`0x9401` 不在本树** ⇒ 由其它层/树实现（○ 未定位，见 §5）。这与 08d“0x9401-0x9423 中 15 个有 handler”的口径需要收缩为“**本树只见 0x9403/0x940B/0x940F/0x9411/0x9415/0x9416/0x9418/0x9421/0x9422/0x9423 共 10 个 0x94xx**”（◆）。

### 3.4 DeviceInfo / StorageIDs / AF Info（数据集复核）

`work/ptp_config/device_info.bin` 独立重解（235 B 逐字节闭合）：

| 字段 | 值 |
|---|---|
| StandardVersion / VendorExtensionID / Version | `0x0064` / `0x0000001C` / `0x0064` |
| VendorExtensionDesc | 空串（u8 长度 0） |
| FunctionalMode | 0 |
| OperationsSupported | 19 个：`0x1001–0x100B,0x100F,0x1014,0x1015,0x1016,0x101B,0x9102,0x9103,0x9104` |
| EventsSupported | 20 个：`0x4004/4005/4006/4008/400C`、`0xC101-0xC104/0xC106/0xC107/0xC108/0xC109/0xC10A/0xC201-0xC205/0xC212` |
| DevicePropertiesSupported | 1 个：`0x5001` |
| CaptureFormats / ImageFormats | 0 / 5（`0x3001,0x3006,0x300D,0x3800,0x3801`） |
| Manufacturer / Model / DeviceVersion | `Panasonic` / `DC-S5M2X` / `2.7` |
| SerialNumber | u8 长度 32 个 code unit（**值脱敏**） |

- PTP STRING 编码：`u8 n`（UTF-16 code unit 数，含结尾 0x0000）+ `n*2` 字节 UCS-2LE；总消费 235/235（◆）。
- `storage_ids.bin`：12 B = count 2 + `0x00010000`、`0x00020000`（◆）；`0x1005 GetStorageInfo` 对两者返回 `0x2008`（08d 实测，◇ 转引）。
- AF Info 4936 B = 13 TLV（PDAF 0x1A、PDAFFrame 0x1B=779×4、PDAFFrameNum 0x1D、ContrastAFFrameNum 0x1C、AFFace、AFFrameDisplay）：本轮只复核 schema 引用，**无新增直证**（◇，08d §5.4 / 738a U7）。

### 3.5 网络：启动链与运行期配置

```
init(S02 mount, S03 modules) → S10-ifup → /usr/pvc/bin/nwa
   ├─ /etc/init.d/netstart   (mount /dev/mtdblock1 -> /mnt/rfs2; wlan_setting; bt_setting; ./net&)
   ├─ /etc/init.d/usbdevstart(usbd)
   ├─ /etc/init.d/usbdevicestart (gadget/ua)         [USB 设备模式]
   ├─ /etc/init.d/usbhostinit / usbhoststart         [USB host 模式]
   ├─ /etc/init.d/mediastart
   └─ bt
nwa/psm ──libnetutil──► /tmp/NETUTIL_Config_* / /var/lighttpd_port.conf / 证书 / iptables / dhcp
```

| 服务 | 关键直证 | 置信 |
|---|---|---|
| 明文 HTTP | `/etc/lighttpd.conf`：无 `server.port` ⇒ 80；`document-root=/etc/www`；`/cam.cgi` → `bin-path=/etc/www/cam.fcgi`（socket `/tmp/cam.fcgi.socket`） | ◆ |
| HTTPS | `/etc/lighttpd_ssl.conf`：`$SERVER["socket"]==":443"`，`ssl.pemfile=/tmp/server.pem`，禁用 TLS1.0/1.1/SSL2/3，`ssl.cipher-list` 指定 ECDHE/DHE-GCM，`honor-cipher-order` | ◆ |
| JSON API | `/etc/lighttpd_json_ssl.conf`：同样 443 + mod_openssl；**52 个 FastCGI 端点**（`/auth`、`/media/*`、`/preview/*`、`/firmware/*`、`/remote/*`、`/flow/*`、`/frame/*`、`/lut/*` 等）全部转 cam.fcgi；`stream-response-body=1` | ◆ |
| CGI 后端 | `cam.fcgi`（18,640 B）：FastCGI；连 `/tmp/unix_sockstream_psm_cgi`；`/tmp/camcgi1.lock`、`/tmp/camcgi2.lock`；`/dev/exmem`；解析 `HTTP_X_SESSION_ID/HTTP_AUTHORIZATION/HTTP_RANGE`；回 XML `<camrply>` 或 JSON `{"Header":{"ResponseCode":…}}`；输出 `X-Frame-Options: deny` 等安全头 | ◆ |
| 证书链 | `make_cert_root`（openssl req→ca selfsign v3_ca→rca.pem/key→root.pem）；`make_cert_server`（genrsa 2048 aes256→req→x509 -CA，支持 SAN，`server.pem=key+crt+root`）；psm 传 `-d 3650`、`-n "LUMIX …"`、服务器 `*.lumix.local`、`-a "IP:…"`，脚本口令为固件内固定值；`root_certs.cer` 可被主机证书事件覆盖（`PsmEvt_Cer_Set`） | ◆ |
| AP | hostapd.conf：`ssid=AP_SC2006`、`hw_mode=g`、`channel=1`、`auth_algs=3`、配置内无 WPA 段（开放）、`max_num_sta=255` | ◆ |
| STA | wpa_supplicant.conf：`update_config=1`、`network{key_mgmt=NONE}`（缺省开放，参数由上层覆盖） | ◆ |
| DHCP | psm：AP 起 `/usr/sbin/dhcpd`、STA 起 `dhcpcd`；配置/租约写 `/var/lib/dhcp/dhcpd.conf`、`dhcpd.leases`；有 `psmthd_watchdhcpc` | ◆ |
| 防火墙 | psm：`iptables -I/-D INPUT -p tcp --dport %d -j DROP`（运行期端口级开关） | ◆ |
| RTSP | `rtsp` 服务端：`RTSP/1.0 200 OK`、`Content-Base: rtsp://%s/%s/`、`Transport: RTP/AVP/TCP … interleaved` / `RTP/AVP/UDP client_port`；URI 文件 `/etc/rtsp/rtsp_uri_video`=`stream`、`rtsp_uri_audio`=`stream/trackID=2`；psm 用 `pkill rtsp/rtp` 停止 | ◆（端口由 `/tmp/NETUTIL_Config_RtspdPort` 运行期定 = ○） |
| DLNA | `dlna`：SSDP `HOST: 239.255.255.250:1900`；设备描述 `presentationURL http://%s:80%s`；`<pana:X_PTPPortNo>15740</pana:X_PTPPortNo>`；UPnP `AVTransport` | ◆ |
| WiFi | `wlan.ko` 构建路径含 `DevelopSoft/qualcomm/QCA9377/AIO/.../qcacld-new/CORE/HDD/src/*.c`；`ath_hif_sdio_*`（SDIO）；固件 `qwlan30.bin/bdwlan30.bin/otp30.bin/utf30.bin`；`netdevstart` 参数 `country ACS WIDTH sdio|pcie rst_l pcie_idx` + `iw reg set` + qcom_cfg.ini 变体切换 | ◆ |
| USB 网共享 | `usbtethering_standard`：iface `usb0`、`rndis_host`、默认 MAC 补位、结果写 `/tmp/usbtethering_standard_result`；`usbtethering_iphone`：iface `eth0`、`ipheth`、`usbmuxd` | ◆ |
| USB WiFi dongle | `wifidonglestart`：Ralink `rt3070sta/rtnet3070sta/rtutil3070sta`、Realtek `8821au/8812au`；`libnetutil` 另有 `r8152/ax88179_178a/rt3070` 识别串 | ◆ |

---

## 4. 相对 443 / 08d / 09a 的增补与勘误

| # | 旧口径 | 本轮结论 | 依据 | 等级 |
|---|---|---|---|---|
| C1 | 08d §6：PTP 主树在 postboot5 `file 0x108420–0x108E80` | **真正 opcode 树在 file 0x105520–0x105FE8**；0x108420 是另一函数 | 指令级 `ldrh w1,[req+6]; cmp #0x940b…` | ◆ |
| C2 | 08d：0x9401-0x9423 中 15 个有 handler | 本树只见 **10 个 0x94xx**（9403/940B/940F/9411/9415/9416/9418/9421/9422/9423）；0x9401 不在此树 | 31 opcode 全集提取 | ◆ |
| C3 | 443 未决 #4：sdd ioremap `0x1BA00000/0x1BA01000` 疑 UHS-II PHY | 实为 **exsint 外部中断控制器** mask/status 页（DTB exsint@1ba01010 同页） | DTB + sdd ioremap 参数 | ◆ |
| C4 | AGENTS/旧口径：“/dev/nvmd0 是真实 NAND 写入面，666 全可写” | `nvmd.ko` = **XQD/CFexpress（PCIe）** 驱动；板载 NAND 在 Linux 侧不可达 | nvmd.ko .modinfo/符号/PCI alias | ◆ |
| C5 | 443/09a 默认“SD 卡槽 = Linux mmcblk” | 用户 SD 槽 = **sdd.ko `/dev/sdd0/1`**（UHS-II 自实现）；mmc0 = QCA9377 SDIO | sdd ioremap/cdev + netdevstart + jitter 表 | ◇ |
| C6 | 443 §2.2：ptpip 15 项类型表（9 个非空） | 表 15 项，**type0 也非空**（handler VA 0x404E00），共 10 个非空 | file 0xA230 逐项 dump | ◆ |
| C7 | 08d：usbd 用 7×32 B 表按模式选一个 | 复核一致；新增“**usbd 内 0 PID/VID 立即数**，PID 由 ICC/脚本/内核三源”与“PHYADDR_REMAP 只给 PTP/MNT” | 逐字节表 + 全文件 movz 扫描 + FFS flags | ◆ |
| C8 | 443 §4：WiFi 芯片推断 QCA9377（○） | 由 `wlan.ko` 构建路径/固件集合证实 **QCA9377 + qcacld-new + SDIO** | wlan.ko 字符串/固件清单 | ◆ |
| C9 | 443 §2.1：USB 普通模式 PID 待补 | 普通 PTP = `2382`（真机），gadget 缺省 `2372`，存储 `2834`，服务 `2370`；无静态缺省常量 | DEEP-06-0066/0068/0072 | ◆ |
| C10 | 443 §1.3：UHS-II 顺序写 ~137MB/s、双卡锁等 | 本轮不新增实测；补出 UHS-II 由 **sdd.ko** 自实现（窗口/函数/UHS2 初始化串），Linux 侧 sdhci 只到 UHS-I | §2.3/2.4 | ◇ |

---

## 5. 未闭环 / 边界（明确写清“静态不能得出”）

| # | 未闭环项 | 当前能到哪 | 需要什么 |
|---|---|---|---|
| U1 | exFAT 实际挂载选项（`discard`/`sync`/簇大小） | 内核支持 discard（源码直证）；DFS 挂载参数在运行期决定，静态未见 | 只读真机 `/proc/mounts`/DFS 日志 |
| U2 | HTTP/RTSP 最终端口 | lighttpd 静态 80/443；JSON/SSL 配置 443；RTSP 端口只看到 `/tmp/NETUTIL_Config_RtspdPort` 机制，默认值未定位 | 真机读 `/var/lighttpd_port.conf` 与 `/tmp/NETUTIL_Config_RtspdPort` |
| U3 | PTP `0x9401` / 标准 op（1001–1006 等）真正应答层 | 已证不在 0x105520 树；可能在 postboot5 其它函数/psm/RTOS 侧 | 在 postboot5 全文件按“opcode 来源”回溯，或真机 PTP 事务跟踪 |
| U4 | 0x9416 记录格式（AF 点坐标/序号） | 已定位 handler 与数据区命中（0x24224/0x46F3C），payload 首字节判型 | 读 AF 点记录表或真机 0x9416 事务 dump |
| U5 | nvmd 在本机型是否装配（XQD/CFE 槽） | 驱动/模块存在，但 S5M2X 官方为双 SD；PCIe 设备是否枚举未知 | 真机 `lspci`/只读枚举 |
| U6 | `/dev/nvmd0` 的 666 权限与可写性 | 本卷只能证驱动性质；设备节点权限来自 udev/init 脚本（未见创建规则） | 真机 `ls -l /dev/nvmd0`（若存在） |
| U7 | 证书是否每台唯一 | psm 有 Cer_Set/自签 CA 路径，但出厂证书来源未见 | 真机 `/tmp/server.pem` 指纹对比（只读） |
| U8 | mmc0 是否只接 WiFi（vs 另有用例） | 证据链指向 QCA9377 SDIO；未见其它消费方 | 真机 `/sys/class/mmc_host/mmc0` 设备枚举 |
| U9 | AF Info 4936B 的 TLV 逐字段 | 只有 08d/738a 的 schema 转引，本轮未重解二进制 | 重解 4936 B 真机 dump |
| U10 | eMMC（0x19810000，DTB disabled）是否装配 | DTB disabled、defconfig 未见 eMMC 驱动绑定 | 硬件/真机枚举 |

---

## 6. 与其它域的冲突/对齐提醒

1. **与 522（模拟器存储）**：模拟器把 `mmc0` 建模成可插 SD 卡的主机并挂 exFAT（S1–S3 PASS）。静态固件证据（sdd ioremap/cdev、netdevstart sdio→sdhci_milbeaut、jitter 44.425 MHz）指向“mmc0=WiFi SDIO，用户槽=sdd.ko”。**两者不矛盾但语义不同**：模拟器验证的是“内核块设备/exFAT 路径”，不是“真机 SD 槽驱动归属”。跨域引用时请按 DEEP-06-0114 写清。
2. **与 09a（存储）**：“SDHCI/SD→mmcblk0”在 09a 里是通用栈描述；本域补：真机用户槽走 sdd 字符设备，Linux MMC 仅 WiFi SDIO。
3. **与 07-linux-debug**：ACM/CDC 调试串口人格（`usb_f_acm/acm/GS0`）与 04DA:2380 控制台协议属 07 域；本域只登记“存在该功能身份 + PID 运行期决定”。
4. **与 01-boot**：NAND 写者（loader1/RTOS/EL3 更新引擎）在 01 域；本域只给“Linux 无 NAND 写路径”的边界。
5. **与 05-media**：USB SSD 上的视频写入/带宽属 05/522；本域只到 DFS 的 SG_IO/设备面。

---

## 7. 证据与复现

| 文件 | 内容 |
|---|---|
| `evidence/e1-dts-defconfig.txt` | 运行期 DTB 节点（mmc0/nand/usb31/dwc3/exsint/pinctrl）逐行 + GPL DTS/DTSI（bootargs/sd0/sd1/sd2/nand）+ defconfig 关键项 |
| `evidence/e2-sdd-windows.txt` | sdd.ko 全部 `__ioremap` 参数（含 movk 常量）、CLKSTOP 反汇编、SDD_Init/Open、.rodata 时钟表/botch 表逐字节、符号表与 UHS2 字符串 |
| `evidence/e3-ptp-dispatch.txt` | postboot5_r 分发器反汇编（0x105520 入口、0x105520–0x105FE8 提取的 opcode/handler 对、property 树、0x9416/0x9423 handler 体） |
| `evidence/e4-usbd-ptpip.txt` | usbd 7×32 B 身份表逐字节 + PID movz/movk 全文件负结果 + 三份 FFS 头 + 关键字符串；ptpip 15740 指令编码、TLS/证书/中继、15 项类型表、0x94xx 负结果；usbdevicestart/usbhoststart |
| `evidence/e5-network.txt` | S10-ifup/netstart/nwa 服务串、libnetutil 配置文件与端口、三份 lighttpd 配置（含 52 端点清单）、cam.fcgi、证书脚本全流程、psm 证书/HTTP/RTSP/DHCP/iptables 串、hostapd/wpa/dhcp、rtsp URI、dlna SSDP、wlan.ko 身份/固件、netdevstart 参数 |
| `evidence/e6-storage-misc.txt` | nvmd .modinfo/符号/ioctl、usb_mem、exfat discard 源码行、ipcufs 名称/常量、pvc_mass_storage PID/ioctl/INQ/LUN、dfs 设备/socket/SG_IO/eeprom、ua BOT/SCSI、libpvc /dev/exmem |
| `evidence/e7-deviceinfo.txt` | `device_info.bin` 235 B 逐字段重解、`storage_ids.bin`、postboot5 数据区 0x9416/0x9421/0x9401 u16 命中 |
| `evidence/e8-sha256.txt` | 上述证据文件与关键工件的 sha256 清单 |
| `evidence/gen_rows.py` | 由上述事实生成 `rows.csv` 的可复跑脚本 |

复现（只读，本地）：

```bash
cd <repo>
python3 analysis/443-deep-data/06-io/evidence/gen_rows.py      # 重新生成 rows.csv
python3 analysis/443-deep-data/06-io/qa.py                     # 自检（18 列/rid/证据/◆ 占比/relations/graph）
# 关键产物：
#   analysis/comps/11_postboot5_r.bin (sha256 63d61254aad4daea…)
#   work/unpacked/rootfs0/tree/lib/modules/4.19.124/extra/{sdd.ko,nvmd.ko}
#   work/unpacked/rootfs1/tree/usr/pvc/bin/{usbd,ptpip,ua}
#   work/unpacked/rootfs0/tree/etc/{lighttpd*.conf,init.d/*}
#   work/oss/panasonic/linux-4.19.124/{drivers/mmc/host/sdhci-milbeaut.c,fs/ipcufs.c,drivers/staging/exfat/,drivers/usb/gadget/legacy/pvc_mass_storage.c}
```

---

## 8. 数据产物说明

- `rows.csv`：117 行；18 列严格按 schema；`rid` 前缀 `IO7-`（避免与 06-io 的 `IO-`、08d 的 `IO6-`、09a 的 `STOR-` 撞号）；地址行可回 file/VA/PA/寄存器或源码行；flow 行 tags 含 `flow`。
- `relations.csv`：7 列固定 `rid,subject,writer,reader,condition,evidence,confidence`；一行一条“谁写→谁读→何时”，同 rid 可多行（本轮 32 条，覆盖 sdd/DFS、gadget/PTP、网络配置）。
- `graph.json`：`WF12`/`WF13` 两图，节点按 `stage_seq` 分组，`rows` 引用本目录 rid；跨域节点仅作摘要（如 DEEP-06-0114/0113）。
- `qa.py`：检查 18 列/rid 唯一/必填非空/枚举/◆ 占比/地址覆盖/relations 外键/graph 外键/section/README/evidence/sha256。

*06-io 深挖完。*
