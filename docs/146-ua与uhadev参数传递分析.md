# 146 · `ua` / `usbd` 如何使用 `/dev/uhadev` —— USB 主机能否控制 `buff_addr`

> 目标问题：**USB 主机（电脑 / 我们做的 ESP32）能不能控制 `uhadev` bulk 请求里的 `buff_addr` / `buff_size`，从而免代码执行地读写任意物理内存？**
>
> 结论先行：**不能。** 见 ①，证据链见 ⑤⑥⑦。
>
> 方法：纯静态。源码（GPL）+ 二进制反汇编（自写 capstone 反汇编器，见附录 C）+ 内核模块反汇编 + RTOS 镜像字符串/字节扫描。**未上机、未运行任何 PoC。**
>
> 材料：
> - `work/oss/panasonic/linux-4.19.124/drivers/char/uha/uhadev.c`（36,097 B，与 `research/oss/S5M2X/...`、`work/kdiff` 中的副本 byte-identical）
> - `work/oss/panasonic/linux-4.19.124/include/linux/uha/{uhadev.h,Usbhd_Event.h}`
> - `work/unpacked/rootfs1/tree/usr/pvc/bin/{ua,ua_p2,uha,usbd}`（全部 **AArch64 ELF**，machine=0xB7）
> - `work/unpacked/rootfs0/tree/usr/pvc/bin/nwa`
> - `work/unpacked/rootfs0/tree/etc/init.d/{usbhostinit,usbhoststart,usbhoststop,usbhostterm,usbdevicestart,usbdevicestop}`
> - `work/unpacked/kernel/modules/uhadev.dis`（.ko 全量反汇编）、`work/unpacked/kernel/kernel.config.embedded`
> - `work/unpacked/rtos/rtos.bin`（T-Kernel，1,726,976 B，RTOS 全镜像）+ `rtos.strings.txt`
> - 反汇编产物：`work/dis146/*.dis.txt`

---

## ① 一句话结论

**USB 主机控制不了 `buff_addr`，这条"免代码执行任意物理内存读写"的路不存在。**

`/dev/uhadev` 在整个固件里**只有一个使用者：`uha`**（全镜像 raw byte 扫描唯一命中，附录 A）。而 `uha` 是 **ICC ↔ uhadev 的纯字节中继进程**——它从 `/dev/icc3` 收到 128 字节消息，原样 `write()` 给 `/dev/uhadev`，再把响应原样写回 ICC。它**不解析任何 USB 数据**，也不接触任何 USB 设备节点。

所以 `buff_addr` 的唯一来源是 **ICC 对端（非 Linux 的固件侧 CPU）** 填的内部缓冲区地址。USB 总线上的任何字节（描述符、CBW/CDB、RNDIS/CDC 报文）都无法到达这个字段——不是"难"，是**代码层面没有这条边**（⑤ 逐条验证）。

真正的结论是反向的：`/dev/uhadev` 是 **0666 节点**，任何**本地**进程（拿到代码执行之后）写一条 128 字节事件就能把 `buff_addr` 设成任意物理地址 → 任意物理 R/W。它是**后利用原语**，不是入口。而且在"本地任意进程 → 任意物理 R/W"这件事上它**是冗余的**：`/dev/scullp0`（0666、开机即由 `usbdevicestart` 加载）已经提供了同样的能力（报告 139）。

---

## ② `/dev/uhadev` 的完整接口（源码级）

### 2.1 身份

| 项 | 值 | 出处 |
|---|---|---|
| 驱动 | `uhadev.ko`，`CONFIG_UHADEV=m` | `kernel.config.embedded`；`.modinfo` `license=GPL`、`vermagic=4.19.124 SMP mod_unload modversions aarch64` |
| 源码 | `drivers/char/uha/uhadev.c`（GPL，1,464 行） | 与二进制**逐条对得上**（见 2.6） |
| 主设备号 | **121**（`UHADEV_MAJOR`，模块参数 `uhadev_major`） | `uhadev.c:33-36` |
| 次设备号 | 1 个（`CONFIG_USB_PANASONIC_LIMITDEV_NUM 1`） | `uhadev.c:25,38` |
| 节点 | `/dev/uhadev` c 121:0，**0666** | 镜像内静态节点（报告 139 §2.5/§4.4） |
| fops | `open/release/read/write`，**`.unlocked_ioctl = NULL`** | `uhadev.c:992-999` |
| 无 | 没有 `.mmap` / `.poll` / `.llseek` / `.compat_ioctl` | 同上 |
| 导出符号 | **无**（`.ko` 里除 `init_module/cleanup_module` 外无 `__ksymtab_*`，其它模块的 strings 也不引用 `uhadev`） | `uhadev.strings.txt` 无 `ksymtab` 命中 |
| 加载 | 仅 `/etc/init.d/usbhostinit`：`modprobe uhadev` + `./uha &` | init 脚本 |

> 关键：**没有任何内核模块能调用 `uhadev_coredev_submit_bulk()`**（未导出）。进入点只有字符设备的 `read/write`。

### 2.2 事件结构 `USBHD_EVENT`（`Usbhd_Event.h`）

`#pragma pack(1)`，总长 **128**（`USBHD_PAYLOAD_SIZE`，`Usbhd_Event.h:16,72,250`）。

请求 / 响应共用同一套头（`Usbhd_Event.h:87-97`，`136-146`）：

| 偏移 | 字段 | 类型 | 谁能写 |
|---|---|---|---|
| +0 | `length` | u8 | 用户（write 的 buffer）/ 内核（响应） |
| +1 | `command` | u8 | 用户 |
| +2 | `subcommand` | u8 | 用户（传输方向 / test 模式号） |
| +3 | `speed` | u8 | 用户（忽略） |
| +4 | `address` | u8 | 用户 → **usbdev->devnum**（设备寻址） |
| +5 | `endpoint_number` | u8 | 用户 |
| +6 | `submit_timeout` | u16 LE | 用户（直接进 `usb_bulk_msg` 的 timeout） |
| **+8** | **`buff_addr`** | **u64 LE** | **用户 → 直接当物理地址用** |
| **+16** | **`buff_size`** | **u64 LE** | **用户** |
| +24..127 | `payload[104]` | u8[] | 用户（`buff_addr==0` 时的内联数据；ctrl 的 setup 包也在这） |

> 偏移 8/16 已由 `.ko` 反汇编证实：`uhadev_coredev_submit_bulk` 入口 `ldp x27, x24, [x19, #8]`（`uhadev.dis:281` @0x3e4），x27=buff_addr、x24=buff_size。8 字节 → 本内核是 aarch64、`unsigned long`=64 位。

命令表（`Usbhd_Event.h:21-32`）：

| command | 语义 | 走哪条路 | 物理地址? |
|---|---|---|---|
| 0x01 START / 0x02 STOP | 起停 USB host | 只回 notify（`uhadev.c:618-621`）；`uha` 侧特判去跑 init 脚本 | 否 |
| **0x03 CTRL** | 控制传输 | `usb_control_msg()`（`uhadev.c:228-313`） | **否**（payload 内联，长度≤104） |
| **0x04 BULK** | 批量传输 | `_uhadev_coredev_submit_bulk()`（`uhadev.c:324-454`） | **是** ← 唯一 |
| 0x08 CLEARHALT | 清 halt | `usb_clear_halt()`（`uhadev.c:519-549`） | 否 |
| 0x10/0x11 ENTER/EXIT_TEST_MODE | USB2.0 端口测试模式 | `hcd->driver->hub_control(Set/ClearPortFeature, USB_PORT_FEAT_TEST, subcmd<<8\|portnum)`（`uhadev.c:560-592`） | 否 |
| 0x80/0x81/0x8F/0x90 | DETACH/ATTACH/EMERGENCY/STOP_CMP | notify，只由内核/`uha` 产生 | 否 |

> **没有 interrupt 传输接口**（源码里 `usb_interrupt_msg` 一次都没出现）。传输类型只有 control / bulk / clear-halt / port-test。

### 2.3 `write()`（唯一提交入口，`uhadev.c:927-985`）

```
count ≤ 128              (uhadev.c:947-950，上界正确，不能溢出)
access_ok(VERIFY_READ, buf, len)   (L952)  ← 只校验“用户态 buffer 指针”
copy_from_user(device->request, buf, len)  (L959)  ← 拷进 .bss 静态缓冲
mutex_lock(write_mutex)  (L966)
uhadev_coredev_submit(device, device->usbdev_list)  (L969)
```

`uhadev_coredev_submit`（`L603-730`）：`memcpy(revent, event, 128)` → 按 `event->common.header.command` 分发 → 对 BULK 用 `event->request.bulk.header.address`（= u8 `address`）在 `uhadev_usbdev_list[]` 里按 **devnum** 找 `struct usb_device*`（`L637-643`）；找不到 → `-ENODEV`。

> 注意：`length`（byte 0）**完全不参与校验**。`write(fd, buf, 1)` 只会覆盖 byte0，`command/buff_addr/buff_size` 全部沿用**上一次**的残留内容——即"1 字节重放上一次请求"。这是本地才能用的怪癖，见 ⑧。

### 2.4 bulk 路径：`buff_addr` 全裸（`uhadev.c:324-454`）

```
buff_size = request->header.buff_size;      // L358
if (!buff_size) return -EINVAL;             // L359-364  ← 唯一校验：非 0
buff_addr = request->header.buff_addr;      // L366  ← 无任何范围检查
offset      = buff_addr & ~PAGE_MASK;        // L372
pbuff_base  = ioremap_nocache(buff_addr - offset, buff_size + offset);  // L373
pbuff       = pbuff_base + offset;           // L380
kbuff       = kmalloc(buff_size, GFP_KERNEL);// L385
if (usb_pipeout(pipe))                       // OUT (HOST2DEV)
    memcpy(kbuff, pbuff, kbuff_size);        // L398  ← 【读任意物理内存】
usb_bulk_msg(usbdev, pipe, kbuff, size, &actual, timeout);   // L403
if (usb_pipein(pipe) && actual > 0)
    memcpy(pbuff, kbuff, actual);            // L421  ← 【写任意物理地址】
if (ret == 0 && buff_size > actual) { buff_size -= actual; buff_addr += actual; goto remain; }  // L444-448
```

外层 `uhadev_coredev_submit_bulk`（`L466-508`）把一次请求按 **0x20000（128 KiB）** 切片循环（`SUBMIT_BULK_SPLIT_SIZE`，`L465`），所以**单条 write 的总长度没有上限**（每片重新 ioremap + kmalloc 128 KiB）。

**校验清单（源码逐条核对）**：

| 检查项 | 有无 | 位置 |
|---|---|---|
| `access_ok` 对用户 buffer | 有 | L952（write） |
| `buff_size == 0` | 有（返回 EINVAL） | L359 |
| `buff_addr` 是否 > 物理内存 | **无** | — |
| `buff_addr` 是否落在 RAM/外设白名单 | **无** | — |
| `buff_addr & ~PAGE_MASK` 溢出检查 | **无** | L372 |
| `buff_size` 上限 | **无**（只有 128 KiB 切片） | L465-502 |
| 内核地址（VA）过滤 | **无** | — |
| `copy_from_user` 之外的对象一致性 | 无（`length` 不校验） | L959 |

`ioremap_nocache` 在 arm64 落到 `__ioremap`（`.ko` 里 `R_AARCH64_CALL26 __ioremap`，`uhadev.dis:340-341` @0x4c0），**对 RAM 也照样映射**（Device-nGnRnE 属性，`memcpy` 可读写）。这就是它能当任意物理 R/W 的原因。

### 2.5 `read()`（`uhadev.c:804-915`）

```
len = min(count, 128)                        // L824-827
access_ok(VERIFY_WRITE, buf, len)             // L829
wait_event_interruptible(read_queue, read_condition)   // L840
buf 选择：RESPONSE / NOTIFY_DETACH / ATTACH / STOP / START / EMERGENCY  // L848-885
len = uhadev_buf->common.header.length;       // L887  ← 用消息头长度覆盖用户 count
copy_to_user(buf, uhadev_buf->buffer, len);   // L891  （len ≤ 128，不越界）
```

事件来源只有两个：`write()` 的响应（`L725` `read_condition |= UHADEV_RDC_RESPONSE`）和 USB notifier（`L1248-1321`）。notify 里的 ATTACH 会把设备描述符 + 配置描述符拷进 `payload`（`L1011-1071`，`remain` 限界），所以**任何进程都能从 0666 节点读到插进来的 USB 设备描述符**（信息泄露，非内存破坏）。

### 2.6 二进制与 GPL 源码一致性（必查项）

`work/unpacked/kernel/modules/uhadev.dis`：

| 地址 | 指令 | 对应源码 |
|---|---|---|
| 0x3e4 | `ldp x27, x24, [x19,#8]` | `buff_addr`@+8 / `buff_size`@+16 |
| 0x47c-0x484 | `and x26,x22,#0xfff` / `sub x0,x22,x26` / `add x1,x26,x19` | `offset = addr & ~PAGE_MASK; ioremap(addr-offset, size+offset)` L372-373 |
| 0x490-0x4c0 | 分支取 `0x68707/0x68f07` 属性后 `bl __ioremap` | `ioremap_nocache()` L373 |
| 0x4dc | `bl __kmalloc` | L385 |
| 0x51c | `bl memcpy`（dst=kbuff, src=pbuff） | L398 OUT |
| 0x53c | `bl usb_bulk_msg` | L403 |
| 0x57c | `bl memcpy`（dst=pbuff, src=kbuff） | L421 IN |
| 0x5a4 | `cmp x19,x0; b.ls` | L444-448 续传循环 |

**结论：出货 .ko 与 GPL 源码一致，没有隐藏的额外校验。**

---

## ③ `ua` / `ua_p2` 怎么用 `/dev/uhadev`？—— **完全不用**

### 3.1 硬证据：全镜像只有 `uha` 引用该节点

对 `work/unpacked/` 全部文件（rootfs0 + rootfs1 + kernel + rtos，<30 MB 文件）做 ASCII 原文扫描 `/dev/uhadev`：

```
HITS:
  rootfs1/tree/usr/pvc/bin/uha                     ← 唯一可执行文件
  rootfs1/strings/usr/pvc/bin/uha.strings
```

`ua`、`ua_p2`、`usbd`、`usbhostinit`、`nwa`、`usb_mem` 相关程序**一个都没有**。

### 3.2 `ua` 到底在干什么（设备模式的 SCSI 数据泵）

`ua.strings`（`rootfs1/strings/usr/pvc/bin/ua.strings`）显示它完整的依赖面：

- **不链接 `libiefwcpu.so`、不链接 `libpvc.so`**（第 1-58 行动态依赖），只依赖 `libc/libpthread/libm/libDFSLib.so`。
- 打开的设备：`/dev/g_ms`（第 168-169 行：`ua_USBDriverOpen: open()`）——自研 gadget mass-storage 驱动；`/dev/scullp0`（第 172-173 行）。
- ioctl 家族：`UA_USB_GET_DATA / UA_USB_SET_DATA / UA_USB_COMMAND_STATUS`（第 158-161 行）、`UA_IOC_SCULLP_GETBUFLIST / GETPHYADDR / BUFCPYPTOV / BUFCPYVTOP`（第 175-178 行）。
- SCSI 命令实现：`ua_SCSICmdRead/Write/Inquiry/ModeSense/ReadCapacity/Verify/...`（第 230-276 行），命令字节从 CBW 里取（`ua_UsbCommandFunc: Invalid CBW.`）。
- 数据最终走 `libDFSLib.so`（`DFSLib_DeviceSectorRead/Write`）访问 SD/exFAT。

即：**相机当 U 盘/设备时，PC 发来的 CBW+CDB 由 `ua` 在用户态解析**，数据缓冲是 `scullp` 里固定 512 KiB 的缓冲（物理地址在 init 时由 `UA_IOC_SCULLP_GETPHYADDR` 一次性取出），跟 `uhadev` 无关。

### 3.3 `ua` 里"主机可控参数"的边界（重要：这里也控不到地址）

`ua` 唯一从 USB 主机拿到的"类似地址"的东西是 CDB 里的 **LBA + 传输长度**。反汇编（`work/dis146/ua.dis.txt`）：

**`ua_SCSICmdRead`（起始 ≈0x4046e0）**

```
0x40471c-0x404728  opcode([x19+0x20])==0x28(READ10)/0xa8(READ12) → 0x404818: ldur w23,[x19,#0x22]; rev（CDB+2 起 4 字节 BE）
0x404738-0x40474c  opcode==0x08 → 取 CDB+1..+3 拼成 3 字节 BE
0x404750-0x404768  x4 = block_size([ctx+0x50]); x1 = 0x80000 / block_size
0x404760-0x40476c  x22 = min(x5/block_size, 0x80000/block_size)   ← 长度被夹到 512 KiB
0x404788-0x404794  capacity=…; ccmp → 越界就报错
0x404828-0x404830  start+count > capacity → 走 0x4048c0 的“截断”分支
0x404838            bl ua_BuffGetBuffer()      ← 缓冲来自固定池
0x404920            "ua_SCSICmdRead: ua_DrvModule_CmdDMAReadWrite: DMA_ERROR"
0x404974            "SCSICmdRead: Transferred = 0x%08lx"（与预期长度比对）
```

**`ua_SCSICmdWrite`（≈0x4049a0）** 同一套夹取逻辑：`0x404a8c-0x404aa8` `min(cap/bs, 0x80000/bs)`；`0x404ac0-0x404ad4` 越界即 `ua_SCSICmdWrite: Invalid Parameter`。

**`ua_BuffInitUsbBuffer`（0x402d30）** 强制缓冲区大小必须**恰好** 0x80000：

```
0x402d5c  cmp x1, #0x80, lsl #12     ; 0x80000
0x402d68  "ua_BuffInitUsbBuffer: Invalid Buffer[0] Size - 0x%08x"
```

> **判读**：设备模式这条链上，USB 主机可控的是 opcode / LBA / 长度，**全部被夹到"固定 512 KiB scullp 缓冲区 + 卡容量"之内**，而且目的地址永远是同一个固定物理缓冲。**主机拿不到任何"地址"语义的字段**。

### 3.4 `ua_p2`（`UA_USE_OLD_P2_VERSION=1` 走这条）

`ua_p2` 是 P2 平台变体（`finit` 里 `setenv("UA_USE_OLD_P2_VERSION","1",1)` → `g_pvc_mass_storage_p2.ko` + `ua_p2`）。`ua_p2.strings` 同样**没有 `/dev/uhadev`**，仍是 `g_ms`/`scullp`/DFSLib 那一套。

---

## ④ `usbd` / `usbhostinit` / `uha` 的角色

### 4.1 `usbhostinit`（shell，2 个动作）

```sh
modprobe usbcore
modprobe uhadev          # ← 只有这里加载 uhadev
cd /usr/pvc/bin; ./uha&  # ← 只有这里启动 uha
```

配套：

- `usbhoststart`：`echo 054c:0cfe:u > /sys/module/usb_storage/parameters/quirks`（对该设备禁用 UAS，强制 BOT）→ `modprobe xhci-plat-hcd` → `modprobe dwc3-milbeaut hostmode=1`。
- `usbhoststop`：反序 rmmod + 清 quirks。
- `usbhostterm`：`modprobe -r uhadev` + `modprobe -r usbcore`。
- **谁调用**：`nwa`（网络代理）。`nwa` 反汇编 `0x402f50: CPU_Icc_Open(0xFFFFC001)`；`0x402028 NETUTIL_SetModelConfig()` 成功后依次 `0x402038 system("/etc/init.d/netstart")` → `0x402048 system("/etc/init.d/usbdevstart")` → `0x402064 system("/etc/init.d/usbhostinit")`，字符串 `"start usbhostinit"/"end usbhostinit"`。`nwa.strings` 同时含 `NETUTIL_SetUsbTetheringType`、`NETUTIL_GetWifiDongle`、`/etc/init.d/wifidonglestart`、`/etc/init.d/usbtethering_iphone`、`ipheth/usbnet/rndis_host/cdc_ether`。

> **所以"USB host 模式"是给 USB 网络共享（iPhone / RNDIS / CDC / USB-LAN dongle）用的**，由 `nwa` 在网络模式切换时拉起。**不是**给"读 U 盘"用的。
> 而且 `CONFIG_USB_STORAGE=y`、`CONFIG_USB_UAS=y`：真的插了 mass-storage 设备，处理它的是**内核 usb-storage**，缓冲区是内核 kmalloc 的，**根本不经过 uhadev**。

### 4.2 `uha`（唯一的 uhadev 客户端，10,328 B，两个线程）

`uha` 只链接 `libiefwcpu.so`（ICC）+ `libpvc.so`（`uha.strings:3,15-21`）。反汇编（`work/dis146/uha.dis.txt`）：

```
main 0x400cc0
 ├─ uha_init 0x401220
 │   ├─ 0x4013ec  mov w0,#-0x3ffd  →  bl CPU_Icc_Open   (u16 参数 = 0xC003 → 高位 2bit=3, 低位 0x3fff=3)
 │   │            lib 侧证据：`__libiefwcpu.so` rodata 0x1f38 "/dev/icc" + 0x1f48 "%s%d"
 │   │            → snprintf(buf,0x20,"%s%d","/dev/icc",3) = "/dev/icc3"（`0x1130-0x1194`, open(O_RDWR)）
 │   ├─ 0x401468  uha_dev_open: open("/dev/uhadev", O_RDWR)      ; 0x40146c 字符串
 │   └─ 0x40126c  pthread_create(..., 0x401038)   ← 线程 A
 └─ 0x401300                                    ← 线程 B（主线程自己跑）
```

**线程 A（0x401038）：ICC → uhadev**

```
0x40107c  ldr w0,[x19,#0x30]        ; iccfd
0x401084  w2 = 0x80                 ; 128 字节栈缓冲
0x401088  bl 0x401418               ; CPU_Icc_Read(fd, buf, 128, -1)
0x4010a4  ldrb w1,[x29,#0x61]       ; ← command 字节
0x4010a8  cmp w1,#1  → START
0x4010ac  cmp w1,#2  → STOP
0x4010b8  (状态机去重：w20 记住上次 1/2 → "Already started !"/"Already stoped !")
0x4010c0  run_script("/etc/init.d/usbhoststart")   ; 0x400fc0 = fork(); child system(); parent waitpid()
0x401188  run_script("/etc/init.d/usbhoststop")
0x4010d4  ldrb w2,[x29,#0x60]       ; ← length 字节
0x4010e4  bl 0x4016c0               ; write(devfd, buf, length)   ← 【原样转发】
0x4010f0  debug("com_read -> dev_write")
0x4010fc  if (ret < 0) → 0x4011a8: buf[2]=0x62(98=USBHD_STS_OTHER); CPU_Icc_Write(...)
0x40110c  if (command == 2 STOP) → 0x40113c strb 0x90(STOP_CMP) 到 buf[1]
                                    0x401140 CPU_Icc_Write(iccfd, buf, 0x18, 10000)
```

**线程 B（0x401300）：uhadev → ICC**

```
0x401328  ldr w0,[x19,#0x34]        ; devfd
0x401334  bl 0x4015e0               ; read(devfd, buf, 128)          ← 响应/notify
0x401354  ldrb w2,[x29,#0x30]       ; ← length 字节
0x401360  bl 0x401438               ; CPU_Icc_Write(fd, 2, buf, length, 1500)
0x4013a0..  "com_read -> dev_read"
```

**判读（这一节是全局结论的核心）**：

1. `uha` **只打开两个东西**：`/dev/uhadev` 和 `/dev/icc3`。**没有任何 USB 设备节点、没有描述符解析、没有 SCSI 解析**；它的动态符号表里连 `ioctl` / `mmap` / `msgrcv` 都没有（`uha.strings:7-44` 只有 `open/read/write/close/fork/waitpid/system/printf/puts/pthread_*/CPU_Icc_*`）。
2. `uha` 是**逐字节中继**：ICC 消息 → `write()`；`read()` → ICC 消息。除 `command` 字节用于 START/STOP 特判外，**它不解释 `buff_addr`/`buff_size`，不改写、不计算、不校验**。
3. 因此 **`buff_addr` 的最终来源 = 写进 ICC 消息的那一方**（固件侧 CPU），与 USB 总线无关。

### 4.3 `usbd`（USB 总管，44,096 B）

- `0x402634: CPU_Icc_Open(0xFFFFC002)` → 走 `/dev/icc2`，收固件 120 字节（0x78）消息。
- 消息按索引分发到 **7 个"模块"**（表基 `0x408ba0`，项大小 0x88，每项最多 4 个函数指针 `+0x20/+0x28/+0x38/+0x48`；见 `0x4042a4-0x4042d8` 的初始化遍历、`0x40431c-0x404378` 的分发）。
- 其中两块直接对应 USB 模式切换：
  - `0x40453c: system("/etc/init.d/usbhoststart")` ← 固件命令 → **把相机切成 USB host**
  - `0x4044e8: system("/etc/init.d/usbhoststop")`
- 其余：configfs gadget 建立（`/sys/kernel/config/usb_gadget/g1/...`）、`usb_f_fs` / `usb_f_acm`、FunctionFS（`ioctl(FUNCTIONFS_FIFO_STATUS)`, `/tmp/ptp`, `ep%d`）、`/dev/ttyGS`（CDC ACM）、`/dev/usb_mem`（`0x408308`/`0x408380` open）、`usbdevicestart`/`usbdevicestop`。

> **`usbd` 与 `uhadev` 无任何关系**：不 open、不 write（全镜像扫描已证）。它能**间接**把系统切到 host 模式（进而让 `uhadev` 被加载），但触发源是 **ICC 固件命令**，不是 USB 线上来的东西。

---

## ⑤ 三条路径逐条验证

| 路径 | 会用到 uhadev 吗 | `buff_addr` / `buff_size` 谁填 | 外部（USB/我们）能影响吗 |
|---|---|---|---|
| **A. 相机当 USB host，插我们的 ESP32/U 盘** | **不会** | — | **不能** |
| **B. 相机当 USB device，电脑发请求** | **不会**（`uhadev` 根本没加载） | — | **不能** |
| **C. ICC 消息：固件 → uha → uhadev** | **会** | 固件侧 CPU 填的**内部缓冲区地址** | **不能** |

### 5.1 路径 A：相机当 host（我们插设备）

1. **谁在处理我们的设备**：`CONFIG_USB_STORAGE=y` / `CONFIG_USB_UAS=y` / `CONFIG_USB_XHCI_HCD=y`（`kernel.config.embedded`）。插 U 盘 → 内核 `usb-storage` 绑定；插网卡/iPhone → `usbnet/rndis_host/cdc_ether/ipheth`（`usbtethering_*.sh` 里 insmod 的正是这些）。这些驱动的数据缓冲是**内核 kmalloc/skb**，与 `uhadev` 无关。
2. **uhadev 在 host 模式下确实被加载**（`usbhostinit`），但它的唯一客户端 `uha` 只跟 ICC 说话（4.2）。**内核协议栈的数据不会流回 `uha`**——`uha` 连 USB 设备节点都不打开。
   - 补一句反向假设：即使 `usbd` 被诱导去 `system("/etc/init.d/usbhoststart")`（`0x40453c`），触发源也仍是 **ICC 固件命令**（`usbd` 的 `0x78` 字节消息分发，基址 `0x408ba0`），USB 线上没有这条命令；而且一旦切成 host，原来的 USB 主机（电脑）就变成对端设备，**又回到本路径 A —— 同样死在第 3 点**。
3. **即便假设固件真的会用 uhadev 发 bulk**：USB 设备能给的东西只有描述符、控制传输数据、BOT/UAS 的 CBW/数据/CSW、RNDIS/CDC 报文。**USB 协议里不存在"目标内存地址"这一字段**（BOT 的 CBW 只有 `dCBWDataTransferLength`、LUN、CDB；CDB 里是 LBA，不是内存地址）。所以我们的设备最多能影响"传多少字节/什么内容"，**影响不到 `buff_addr`**。
4. 而且 `buff_size` 也不是我们能决定的：它来自固件消息。

**⇒ 路径 A 断在第一步：数据根本不经过 uhadev。**

### 5.2 路径 B：相机当 device（电脑发 PTP/CBW）

1. **`uhadev` 在设备模式下不存在**：`/etc/modules` 只有 `iefwcpuiccdrv`、`iefwcpuicsmdrv`；`usbhostinit` 是唯一 `modprobe uhadev` 的地方，而它只由 `nwa` 在网络/USB-host 模式切换时调用。设备模式走 `usbdevicestart`（scullp + dwc3 hostmode=0 + libcomposite + `g_pvc_mass_storage` + `ua`），**全程不碰 uhadev**。
2. 电脑发的 SCSI CDB 由 `ua` 在用户态解析，LBA/长度都被夹在固定 512 KiB 缓冲与卡容量内（3.3）。
3. `ua` **不链接 ICC、不打开 uhadev**（3.1/3.2），所以没有任何"主机数据 → USBHD 字段"的通道。

**⇒ 路径 B 断在第一步：驱动都没加载。**

### 5.3 路径 C：ICC 消息链

1. 链路：`固件CPU → /dev/icc3 → uha → write() → /dev/uhadev → usb_bulk_msg`。这条链**确实**把 `buff_addr` 原样送进 `ioremap_nocache`，能力是真的（报告 145 的判读正确）。
2. 但 `buff_addr` 的**源头在固件侧**，是固件自己分配的 DMA/包缓冲地址（同一套 ICC 里，`usbd`/`nwa` 传的都是固定结构体，不是外部数据）。
3. **固件侧有没有"USB 主栈"？证据是否定的**：`rtos.bin`（T-Kernel 全镜像 1,726,976 B）原文按字节统计关键字命中数：

   | 关键字 | 命中数 |
   |---|---|
   | `usb` | **0** |
   | `scsi` | **0** |
   | `cbw` | **0** |
   | `ether` | **0** |
   | `tcp` | **0** |
   | `asix` / `r8152` / `ax88` | **0 / 0 / 0** |
   | `usbhd` | **0** |

   一个带 USB 主栈的固件不可能一个 `usb/scsi/cbw` 字面量都没有。
4. 就算有，第 5.1 节第 3 点的结构性论证仍然成立：**USB 线路上没有"物理地址"这种字段**。

**⇒ 路径 C 断在 ICC 生产者一侧：那个字段不接受外部输入。**

### 5.4 其他可能性（逐个排除）

| 猜想 | 结论 | 依据 |
|---|---|---|
| 内核里另有代码构造 USBHD 请求 | 否 | `uhadev.ko` 无 `__ksymtab_*`，`coredev_submit*` 未导出；其它 .ko 的 strings 不引用 `uhadev` |
| `usb_mem.ko` 与 uhadev 联动 | 否 | `usb_mem` 只有 open/ioctl/release（报告 145 §③），服务于 FunctionFS 缓冲；`usbd` 用它，`uha` 不用 |
| `ua` 通过 `g_ms` ioctl 间接把数据送进 uhadev | 否 | `ua` 无 `/dev/uhadev` 字符串；`g_ms` 是 gadget 驱动，不是 uhadev |
| udev/mdev 运行时创建别的节点触发 | 否 | `/dev` 是镜像内 121 个静态节点（报告 139 §2.5），无热插规则 |
| `uha` 被除 `usbhostinit` 之外的脚本启动 | 否 | 全镜像扫描 `uha` 只出现在 `usbhostinit`（`./uha&`）与自身 strings |

---

## ⑥ "最简单可控"的路径（如果有）

**从 USB 侧：没有。**

**从本地（需要代码执行）——这才是 `/dev/uhadev` 的真实价值：**

前提：① 系统已进入 USB host 模式（`uhadev` 已加载，`uha` 已跑）；② 总线上至少枚举到一个 USB 设备（`address` 必须命中 `uhadev_usbdev_list` 里的 devnum，否则 `-ENODEV`）；③ 该设备愿意收/发那笔 bulk。

```
手势（伪代码）：
fd = open("/dev/uhadev", O_RDWR);            # 0666，无需 root
ev = bytearray(128)
ev[0]  = 24                                  # length
ev[1]  = 0x04                                # USBHD_CMD_BULK
ev[2]  = 0x00                                # HOST2DEV → 读物理内存
ev[4]  = devnum                              # 目标 USB 设备
ev[5]  = ep_out                              # 该设备的 OUT 端点
ev[6:8]= 5000                                # timeout(ms)
ev[8:16]  = target_phys.to_bytes(8,'little') # ← 任意物理地址
ev[16:24] = size.to_bytes(8,'little')        # ← 任意长度（内核按 128 KiB 切片）
write(fd, ev, 128)                           # 内核: ioremap → memcpy → usb_bulk_msg
# 我们的设备在 OUT 端点收到 target_phys 起始 size 字节
```

- 读：`command=BULK, subcommand=0(HOST2DEV)` → 内核 `memcpy(kbuff, ioremap(phys))` → `usb_bulk_msg` OUT → **设备收到物理内存内容**。
- 写：`subcommand=1(DEV2HOST)`，设备在 IN 端点发数据 → 内核 `memcpy(ioremap(phys), kbuff)` → **写任意物理地址**。
- 预期结果：完全的无限制物理读写（可改内核 `.text`/`.data`/页表/`cred`；无 KASLR，`PAGE_OFFSET=0xffffffc000000000`，见报告 145 附录 A）。
- 风险：地址非法会 `ioremap` 失败→`-EINVAL`（安全）；但**映射到设备寄存器并 memcpy 可能直接挂死总线**；`size` 巨大时长时间持锁 + 反复 ioremap/kmalloc，可能 OOM/soft-lockup。静态分析无法评估具体点位。

**但是这条路并不"更简单"**：

| 原语 | 前置 | 是否需要 host 模式 | 是否需要 USB 设备 | 备注 |
|---|---|---|---|---|
| `/dev/scullp0`（报告 139 已确认） | 本地代码执行 | 否（`usbdevicestart` 即加载） | **否** | **最省事**，任意物理 R/W |
| `/dev/uhadev` bulk | 本地代码执行 | **是** | **是** | 备胎；`ioremap` 语义更"干净"、无 4 MiB 窗口限制 |
| `/dev/usb_mem0` double-free | 本地代码执行 | 否（UseFFS 时加载） | 否 | 通往内核代码执行 |

⇒ 报告 145 的排序依然成立：**uhadev 是 scullp 的备胎，不是入口。**

---

## ⑦ 如果不可控，断在哪一环

三处独立的断点，任意一处成立都足以否掉"USB 主机控制 buff_addr"：

1. **`ua`/`usbd` 侧断**：全镜像中 `/dev/uhadev` 的唯一引用者是 `uha`（附录 A）。设备模式的 `ua` 只碰 `g_ms`/`scullp`/DFSLib，host 模式的 `usbd` 只碰 configfs/ffs/usb_mem。**没有任何程序把 USB 数据交给 uhadev。**
2. **`uha` 侧断**：`uha` 是纯中继（4.2）。它的输入只有 `/dev/icc3` 的 128 字节消息，输出只有 `read()/write()`。它**不解析 USB**、**不改写 `buff_addr`**。所以 `buff_addr` 只能来自 ICC 生产者。
3. **协议/固件侧断**：ICC 生产者是固件侧 CPU；`rtos.bin` 里 `usb/scsi/cbw/ether/tcp` 命中数全为 **0**（5.3），不存在固件 USB 主栈。而且 **USB 协议本身没有"主机侧物理地址"字段**——BOT/UAS/CDC/RNDIS 都不携带它，内核只把设备数据拷进"预先给定的缓冲"。

换句话说：`buff_addr` 是一个 **"谁写这个字符设备谁说了算"** 的字段。出货固件里写它的只有 `uha`，而 `uha` 的手是 ICC 固件；USB 主机连 `uha` 的边都摸不到。

---

## ⑧ 风险与前置条件（以及顺手发现的其它问题）

### 8.1 对"原始假设"的修正

| 既有说法 | 本次结论 |
|---|---|
| 报告 145："uhadev bulk 是任意物理 R/W 的正门" | **能力成立**，但"正门"措辞会误导：它需要一个**本地**写者。 |
| 报告 139："uhadev 提交 URB，不是物理内存通道" | **不准确**（`buff_addr` 直接进 `ioremap`），报告 145 已修正。 |
| 任务书假设："ua/usbd 会把 USB 请求参数传给 uhadev" | **不成立**。`ua`/`usbd` 完全不碰 uhadev。 |
| 任务书假设："uha 把 ICC 消息转发到 /dev/uhadev" | **成立且已逐指令确认**（4.2）。 |
| 隐含假设："host 模式 = 读 U 盘" | **不成立**：host 模式是 `nwa` 为 **USB 网络共享（iPhone/RNDIS/CDC/USB-LAN）** 拉起的；mass-storage 由内核 `usb-storage` 处理。 |

### 8.2 额外发现（都与"免代码执行"无关，但值得记账）

1. **`write()` 的 `length` 不校验**（`uhadev.c:959`）：`write(fd, buf, 1)` 只覆盖 byte0，`command/speed/address/endpoint/submit_timeout/buff_addr/buff_size` 全部沿用**上一次**请求。可做"1 字节重放上一次物理读写"。仅本地。
2. **`buff_size` 无上限**（只有 128 KiB 切片，`uhadev.c:465-502`）：单次 write 可读/写数 GB；每片 `ioremap`+`kmalloc(128K)`。本地 DoS 面。
3. **OUT 方向 `actual==0` 时内核可能死循环**：`_uhadev_coredev_submit_bulk` 只在 `ret<0` 或 `actual>0` 时才结束（`uhadev.c:406-448`；.ko `0x5a0-0x5b4`）；若 `usb_bulk_msg` 返回 0 且 `actual==0`，`buff_size` 不减 → 内核态忙等（soft lockup）。本地。
4. **`read()` 用消息头 `length` 覆盖用户 `count`**（`uhadev.c:887`）：≤128，不越界，但语义错。本地。
5. **ATTACH notify 泄露 USB 设备描述符**（`uhadev.c:1011-1071`）：任何进程可读 0666 节点拿到插进来的设备描述符。
6. **`/dev/icc3` 也是 0666**：任意本地进程可伪造 ICC 消息喂 `uha`（进而打到 uhadev）。但目标一致，无额外收益。
7. **`/dev/icc*` 的接收路径有 128 B 静态缓冲溢出**（报告 145 §2.6，`len` 只校验 `>0`）：与本次结论无关，仍是"需对端 CPU 发中断"的未验证项。

### 8.3 若要最终钉死"ICC 生产者"（本次未做）

- 反汇编 `iefwcpuiccdrv.ko` 的 `read()`，确认 minor ↔ 对端 CPU 映射（报告 145 已给 ring 表：`0x18 + k*0x200`，`k=0..15`），把 `/dev/icc3` 钉到具体 CPU。
- `libiefwcpu.so` 的 `CPU_Icc_Open(u16 ch)`：`ch>>14 & 3` 作 CPU 索引（`0x0ffc` 处 `lsr/and` + mmap `0x400100000` 读 `[base+idx+4]==3` 判活），`ch & 0x3fff` 作 minor，合法范围 1..6（`0x1130-0x115c` + `snprintf("/dev/icc%d")`）。`uha` 传 `0xC003`（cpu=3, minor=3），`usbd` 传 `0xC002`，`nwa` 传 `0xC001` —— 三家共用同一对端、不同通道。
- 需要固件侧调用图才能证明"没人发 USBHD bulk 命令"；但 5.3/5.4 已经证明**即使有人发，也不是外部可控的**，故不影响结论。

---

## 附录 A：`/dev/uhadev` 引用者全量扫描

扫描范围 `work/unpacked/**`（rootfs0 + rootfs1 + kernel + rtos + others，单文件 <30 MB，ASCII 原文匹配 `/dev/uhadev`）：

```
rootfs1/strings/usr/pvc/bin/uha.strings
rootfs1/tree/usr/pvc/bin/uha
```

补充扫描 `uhadev`（不带路径）在文本/脚本中的命中：只有 `usbhostinit`（`modprobe uhadev` / `modprobe -r uhadev`）与 `uhadev.ko` 自身。

## 附录 B：地址速查

| 对象 | 地址/偏移 |
|---|---|
| `uhadev.c` bulk 入口 | L324；`buff_size` L358；`buff_addr` L366；`ioremap` L373；OUT `memcpy` L398；`usb_bulk_msg` L403；IN `memcpy` L421；续传 L444-448 |
| `uhadev.c` 切片 | L465（0x20000）；L466-508 |
| `uhadev.c` write/read/fops | L927-985 / L804-915 / L992-999 |
| `uhadev.ko` | bulk `0x390`；`ldp` 取 addr/size `0x3e4`；`__ioremap` `0x4c0`；`__kmalloc` `0x4dc`；memcpy `0x51c`/`0x57c`；`usb_bulk_msg` `0x53c` |
| `uha` main / init | `0x400cc0` / `0x401220` |
| `uha` `CPU_Icc_Open(0xC003)` | `0x4013ec`（`mov w0,#-0x3ffd` → `bl`） |
| `uha` `open("/dev/uhadev")` | `0x401468`，字符串 `0x40146c`，`0x4014a4 bl open` |
| `uha` ICC→dev 线程 | `0x401038`；`CPU_Icc_Read` `0x401088`；`write()` `0x4010e4`；START/STOP `0x4010a8-0x4010b4`；STOP_CMP `0x40113c` |
| `uha` dev→ICC 线程 | `0x401300`；`read()` `0x401334`；`CPU_Icc_Write` `0x401360` |
| `uha` script runner | `0x400fc0`（fork `0x400fd4` / system `0x401024` / `_exit` `0x401030`） |
| `usbd` `CPU_Icc_Open(0xC002)` | `0x402634` |
| `usbd` host 模式切换 | `0x40453c`（start）/ `0x4044e8`（stop），`system()` |
| `usbd` 分发表 | 基址 `0x408ba0`，7 项 × 0x88，`0x4042a4-0x4042d8` / `0x40431c-0x404378` |
| `usbd` `/dev/usb_mem` / ffs | `0x408308`,`0x408380` / `usb_f_fs`、`ioctl(FUNCTIONFS_FIFO_STATUS)`、`/tmp/ptp` |
| `nwa` `CPU_Icc_Open(0xC001)` | `0x402f50` |
| `nwa` 拉起 host | `0x402028`(SetModelConfig) → `0x402038`(netstart) → `0x402048`(usbdevstart) → `0x402064`(usbhostinit) |
| `ua` SCSI read 夹取 | `0x404750-0x40476c`（`0x80000/bs`），越界 `0x40482c`，截断 `0x4048c0` |
| `ua` SCSI write 夹取 | `0x404a8c-0x404ad4` |
| `ua` 缓冲尺寸断言 | `0x402d5c`（`cmp x1,#0x80,lsl#12` = 0x80000） |
| `ua` 设备节点 | `/dev/g_ms`、`/dev/scullp0`、`ioctl(UA_IOC_SCULLP_GETPHYADDR)`（`ua.strings:168-178`） |
| `libiefwcpu.so` `CPU_Icc_Open` | `0x10f0`；chan 解析 `0x10fc-0x115c`；判活 `0x0ffc`（mmap `0x400100000`） |
| 内核配置 | `CONFIG_UHADEV=m`、`CONFIG_USB_STORAGE=y`、`CONFIG_USB_UAS=y`、`CONFIG_USB_XHCI_HCD=y`、`CONFIG_USB_DWC3_MILBEAUT=m`、`CONFIG_USB_CONFIGFS_F_FS=y` |

## 附录 C：反汇编方法与产物

`arm-none-eabi-objdump`（随仓库工具链，binutils 未编入 aarch64 BFD target）无法识别 AArch64 ELF，因此用 `capstone 5.0.7` 自写反汇编器：

- 工具：`tools/dis_a64.py`（解析 ELF64 节表/程序头、`.rela.plt`+`.dynsym` → GOT 槽 → **PLT stub 反查符号名**、`adrp+add` 字符串交叉引用）
- 产物（`work/dis146/`）：
  - `uha.dis.txt`（747 行，全 `.text` + 全部外部调用符号化）
  - `ua.dis.txt`（5,009 行）、`ua_p2.dis.txt`、`usbd.dis.txt`（7,061 行）
  - `nwa.dis.txt`、`libiefwcpu_iccopen.txt`

## 附录 D：本次未做/未验证

- 未上机，未在相机上执行任何操作；所有"不可控"结论均为静态推导 + 全量字符串/字节扫描。
- 未拿到固件侧（T-Kernel 之外）的完整调用图；`rtos.bin` 无符号，只能做字符串与结构性判读。
- 未验证 `/dev/icc3` 对端 CPU 的具体编号语义（`0xC003` 的高 2 位），只确认 `uha/usbd/nwa` 三家使用同一库、同一对端、不同通道。
- `ua` 的 `UA_IOC_SCULLP_*` ioctl 具体数值未逐个还原（`scullp.ko` 未反汇编）；不影响"缓冲固定 512 KiB、地址不由主机决定"的结论。
