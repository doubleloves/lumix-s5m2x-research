# 145 · `/dev/icc0..15`、`/dev/usb_mem0`、`/dev/uhadev`、`/dev/sdd0/1` ioctl 审计

> 目标：Panasonic DC-S5M2X（MC8223X）V2.7，Linux 4.19.124 aarch64
> 方法：`.ko` ELF 反汇编（objdump/capstone + 自写 ELF/reloc 解析）、GPL 源码逐行对照、rootfs 脚本/库交叉验证。**纯静态，未上机、未触发任何 ioctl。**
> 材料：`work/unpacked/kernel/modules/*.dis`、`work/kernel137/ko/*.ko`、`research/oss/S5M2X/linux-4.19.124/`（uhadev 有源码）、`rootfs0/tree/usr/pvc/lib/libiefwcpu.so`
> 内核配置（`work/kernel137/kernel.config.embedded`）：`CONFIG_SLAB=y`（**不是 SLUB**）、`# CONFIG_KASAN`、`# CONFIG_HARDENED_USERCOPY`、`# CONFIG_RANDOMIZE_BASE`（**无 KASLR**）、`CONFIG_ARM64_VA_BITS_39`、`CONFIG_ARM64_PAN=y`、`CONFIG_STACKPROTECTOR_STRONG=y`。

---

## ① 一句话结论

**没有找到“无前置条件、一步到位”的内核代码执行入口，但找到了两条“离代码执行只差最后一跳”的强原语：**

1. **`/dev/usb_mem0` 的 ioctl `0x10000001` 是未校验的任意 `kfree`**，配合 `0x10000000` 可以对自己的 kmalloc 块做**重复释放**；本内核是 SLAB、无 KASAN、无 freelist 硬化、**无 KASLR** —— 这是一个标准且完整的 double-free → UAF → 函数指针劫持链。唯一前提是 `usb_mem.ko` 被加载（只在 `usbgadget` 的 FFS 分支）。
2. **`/dev/uhadev` 的 bulk 请求把用户给的 `buff_addr`（物理地址）直接 `ioremap_nocache()` 后交给 `usb_bulk_msg()`**：OUT 方向 = 读任意物理内存并送给 USB 设备，IN 方向 = 把 USB 设备发来的数据写进任意物理地址。这是**真正的任意物理内存 R/W**，但前提是 host 模式 + 插着一个可控/可回读的 USB 设备。

`/dev/icc0..15` **没有**任意物理地址访问，16 个节点里只有 **7 个** 真正注册了 cdev、只有 **3 个** ioctl；它有一个**有条件**的 128 字节静态缓冲区溢出（.bss，可打链表 unlink），触发依赖“另一个 CPU 发来 ICC 中断”，**未验证可稳定触发**，因此排在最后。

`/dev/sdd0/1` 的 57 个命令是 raw SD 卡面，不是物理内存通道；`debug_log_addr` 是 root 在 modprobe 时给的物理地址，只写“计数器”，用户不可控。

**重要背景**：报告 139 已确认 `/dev/scullp0`（0666）对任意本地进程提供**任意物理内存 R/W**，所以从“拿到本地代码执行之后要控内核”这个角度看，以上四个设备都是**冗余路径**；它们真正的价值是：① scullp 未加载/被卸载时的备胎；② uhadev/usb_mem 不依赖 4 MiB 窗口和 ioremap 语义，更“干净”。

---

## ② `/dev/icc0..15` 完整分析

### 2.1 驱动是谁、设备节点是什么

| 项 | 结论 | 证据 |
|---|---|---|
| 驱动 | `iefwcpuiccdrv.ko`（30,872 B，Proprietary，"Inter CPU Communication driver"） | `.modinfo`：`description=Inter CPU Communication driver`、`author=Panasonic`、`license=Proprietary`、`srcversion=6D2B3FDB...` |
| 源码 | **GPL 未发布**。`.rodata.str` 内嵌路径 `/home/v10.tange.yuki/linux_branch/Linux_MC8223/pvcpf/root/usr/src/pf/cpu/driver/iefw_cpu_iccdrv_linux.h` | 与 sdd/nvmd 同一套私有 "pf" 代码 |
| 主设备号 | **123**（`icc_major` 默认 0x7b，模块参数可改） | `.data+0x48 = 0x7b`；`init_module+0x48`：`ldr w0,[.data+0x48]; lsl #20` → `register_chrdev_region(MKDEV(123,0), 7, "iccdrv")` |
| 注册的子设备 | **7 个**（minor 0..6），不是 16 | `init_module+0x16c..0x200`：循环 `w22=0..6`，每次 `cdev_init(dev+0x10, &iccdrv_fops)` + `cdev_add(MKDEV(123, i), 1)`；`register_chrdev_region` 的 count 也是 7 |
| 节点 | rootfs0 squashfs 里静态 `icc0..15`（c 123:0..15，0666） | 报告 139 附录 A |
| 加载 | **开机自动加载**：`/etc/modules` 含 `iefwcpuiccdrv` → `S03-modules` 逐行 `modprobe` | `rootfs0/tree/etc/modules`、`S03-modules: load_from_file` |
| 用户态库 | `libiefwcpu.so`（rootfs0 `/usr/pvc/lib/`），会 `open("/dev/icc%d")` | strings：`/dev/icc0`、`/dev/icc%d`、`/dev/mem`、`/dev/icsm` |

**结论（修正任务前提）**：
- `/dev/icc0..6` 是活的；**`/dev/icc7..15` 没有对应 cdev，`open()` 直接 `-ENXIO`**（`cdev_add` 只注册了 7 个）。报告 139 写的“icc0..15 16 个设备”只是镜像里 16 个静态节点，不等于 16 个可打开设备。
- 这 7 个通道是 **Linux ↔ 其它 3 个 CPU/DSP 核的邮箱通道**，每核 4 条子通道（`4 CPU × 4 sub-ring = 16 ring`，见 2.4），不是“15 个 DSP”。

### 2.2 fops 与真实 ioctl 数量（**不是 16 个**）

`iccdrv_fops` 位于 `.rodata+0x18`（256 B），逐项解析：

| fops 偏移 | 函数 | 语义 |
|---|---|---|
| +0x10 | `.text 0x1d24` | `read` |
| +0x18 | `.text 0x1bcc` | `write` |
| +0x40 | `.text 0x1b6c` | `poll`（`poll_wait` + `Cpu_Icc_Get_Local_Data`） |
| +0x48 | `.text 0x1944` | **`unlocked_ioctl`** |
| +0x68 | `.text 0x16c8` | `open` |
| +0x78 | `.text 0x1810` | `release` |
| 其余 | 0 | 无 mmap / 无 compat_ioctl / owner=0 |

`0x1944` 的完整分派只有 **3 条命令**（其余 `-ENOTTY`）：

```asm
196c: mov w0,#0x5c05 ; cmp w1,w0 ; b.hi 19a4
1978: mov w0,#0x5c04 ; cmp w1,w0 ; b.cs 1a4c   ; 0x5C04/0x5C05 → return 0（空操作）
1984: 0x5C01 → 1a00
1990: 0x5C02 → 1a68
19a4: cmp w1,#0xC0085C03 ; b.ne -ENOTTY
```

| 命令字 | 参数 | 驱动动作 | 检查 | 危险度 |
|---|---|---|---|---|
| `0x00005C01` | `u32 *` | `dev->read_timeout = get_user_u32(arg)`（写进 `file->private_data+4`） | `access_ok(arg,4)` + `get_user` | 低：只当 `read()` 的超时（ms，`__msecs_to_jiffies`） |
| `0x00005C02` | `u32 *` | `dev->msg_len = get_user_u32(arg)`（写进 `+8`） | 同上，**完全无范围校验** | **中：该值随后被 `write()` 当作消息长度**（见 2.5） |
| `0xC0085C03` | 8 字节 in/out | 入参 `u16 target`；出参 `u32 eq = (target_cpu == current_cpu)` | `access_ok(8)` + `copy_from_user(8)` + `copy_to_user(8)` | 无 |
| 其它 | — | `-ENOTTY` | | |

> `0x5C04`、`0x5C05` 走 `1a4c`：直接 `return 0`，无任何副作用（空实现）。

**所以“16 个私有 ioctl”是误判**：16 来自 16 个静态节点；实际 ioctl 面 = 3 条命令 + read/write/poll。

### 2.3 `open()` / `release()`：minor 语义与一个互斥缺陷

`0x16c8` 的 `open`：
```
x3 = inode->i_cdev ; x8 = cdev - 0x10（= 数组元素 device 基址）
w2 = cdev->dev ; minor = w2 & 0xfffff
if (minor == 0) → 直接成功（不查 busy、不置位）
if (device->flag & 1) → -EBUSY
device->flag |= 1
在 ioremap(0x400100000,0x2000) 的共享页里置位：bitmap[cpu][minor] |= 1<<minor
file->private_data = device
```
- **minor 0 没有互斥检查**：`/dev/icc0` 可以被任意多个进程同时 open；minor 1..6 独占（但 `release` 会清位）。
- 每个 minor 对应一个 176 B（0xB0）的 `device` 结构（.bss `iccdrv_device`），cdev 在 +0x10，waitqueue 在 +0x78，mutex 在 +0x90。
- 打开后 `read()` 走 `wait_event_interruptible`，`poll()` 正常，`write()` 走 2.5。

### 2.4 协议：4 CPU × 4 子环 的共享内存邮箱

- 驱动 `init` 时 `ioremap(0x400100000, 0x2000)`（`iccdrv_iomap[0]`，phys 0x400100000 / size 0x2000）+ `ioremap(0x0d000000, 0x140000)`（`iccdrv_iomap[1]`），另 `ioremap_cache(0x400040000, 0xac0)` 做锁/控制区。
- 8 KB 窗口切成 **16 个 0x200 的 ring**，ring 头固定在 `0x18 + k*0x200`（k=0..15），即 `0x18,0x218,...,0x1E18`。
- ring 结构：`[+0]=u32 capacity`、`[+4]=u16 rd_off`、`[+6]=u16 wr_off`、`[+8...]` 消息。
- 消息格式（用户态 `libiefwcpu.so` 亦如此）：`{u16 chan/target, u16 pad, u32 len, payload[len]}`，payload ≤ 128 B（库侧限制）。
- **ring 的 `capacity` 字段由固件/对端 CPU 初始化，内核只读不写**；内核侧 `capacity` 必须 > len+16 才允许写。

`libiefwcpu.so` 的 `CPU_Icc_Write`（`.text 0x126c`）交叉验证：
```
if (!buf) return -1;
if (len < 0 || len > 0x80) return -1;
if (len + 8 > 0x88) return -1;
sprintf(path,"/dev/icc%d", minor) ; open(O_RDWR)
ioctl(fd, 0x5C02, &len)          ← 先设长度
write(fd, &hdr, len+8)           ← 再发 {u16 ch;u16 pad;u32 len;data}
```
即：**0x5C02 是“设置下一条消息长度”，写 0x5C02 与 write() 必须配对使用**。

### 2.5 `write()` 的完整路径与长度校验（关键）

`0x1bcc`：
```
copy_from_user(&hdr8, user, 8)              ; 只读 8 字节头
t = hdr16 & 0xC000 ; cpu = t>>14
if (cpu == mpidr&3) return -EINVAL          ; 禁止发给本 CPU
Cpu_Icc_core_Write(userptr, dev->msg_len, count)
```
`Cpu_Icc_core_Write`（`0x9c`）：
1. 按 `hdr16 & 0xC000` 选择 ring（type1→0x18、type2→0x218、type3→0x418、type0→0x618）；
2. 在 `iccdrv_iomap` 里做**包含性检查**（`base <= addr < base+size`，不满足就 `printk("Unmapped address")+brk #0x800` → 内核 BUG）；
3. `len = (msg_len + 7) & ~7`（**再写回 userbuf+4**，见下）；
4. 读 ring 头 `capacity = *(u32*)ring`，若 `len > capacity-16` → 返回 -1（错误路径）；
5. 等待空间后 `__arch_copy_from_user(ring+wr+8, userbuf, len+8)`，再更新 `wr_off`，最后 `msr icc_sgi1r_el1` 给目标 CPU 发 SGI(INTID 15)。

**校验结论**：
- ✅ 有 ring 容量上界检查（`len <= capacity-16`），且 ring 选择受 iomap 包含性检查保护，**不能靠 len 越界写内核堆**；
- ⚠️ `len` 完全来自 ioctl `0x5C02`（任意 u32），仅在写 ring 时被 `capacity` 限制；
- ⚠️ `(msg_len+7)&~7` 可回绕：`0xFFFFFFF9..0xFFFFFFFF` → 0，只造成“空消息”，无越界；
- ⚠️ **`access_ok(userbuf, count)` 校验的是 `count`，但 `copy_from_user` 用的是 `len+8`**（`count` 只用于 access_ok）。若 `len+8 > count`，`copy_from_user` 会把用户地址空间里**相邻映射页**的内容读进 ring（跨页读）；未映射则部分拷贝 + `memset` 补零。**方向是 user→ring，不构成内核信息泄露**，但属于典型的“长度校验对象错位”缺陷。
- ⚠️ `str w1,[x20,#4]` 是**内核直接写用户指针 userbuf+4**（不是 `put_user`）。`CONFIG_ARM64_PAN=y`，若 SoC 是 ARMv8.1+ 带 PAN，这一条会直接触发内核 fault；该驱动能在本机跑，反证 **MC8223X 是 ARMv8.0（无 PAN 硬件）或 PAN 被 alternative 关掉**。这也意味着内核对用户指针的“可解引用”没有硬件保护（对后续利用很有利）。

### 2.6 `read()` 与 IRQ 接收路径：**128 字节静态缓冲区的有条件溢出** ★

接收线程：`request_threaded_irq(irq, handler=.text+0x1dfc, thread_fn=NULL, flags=0)`，`handler` 只做 `Cpu_Iccdrv_Receive_Data()` 然后返回 `IRQ_HANDLED`（**在硬中断上下文里做 memcpy/kmalloc**）。

`Cpu_Iccdrv_Receive_Data`（`0xe10`）逻辑：
```
w1 = counter; counter = (counter+1)&3; if (w1 == mpidr&3) skip
for (i=0;i<4;i++) {                     ; 遍历 4 个 CPU 的 ring
    ring = iomap_vaddr + (0x18 + 4*w1*0x200 ...)   ; 跳表 .rodata+0 四入口
    if (rd+8 == wr+8) 空 → next
    从 ring 读 8 字节消息头 → 栈上 hdr8
    ch = hdr8.u16 ; len = hdr8.u32@4
    p = Cpu_Icc_Localbuf_Alloc()         ; 8 个固定 152B 缓冲之一
    p->chan = ch ; p->len = len
    if (len <= 0) → 入队
    else  从 ring 拷 len 字节 → p->payload   ; ← 只判 len>0，没有上限！
    把 p 挂到 iccdrv_info 链表，wake_up
    更新 ring->rd
}
```
**关键缺陷**：`Cpu_Icc_Localbuf_Alloc` 只分配固定 152 B 的缓冲（`iccdrv_info + 0x10 + i*0x98`，`payload` 在 `+0x18`，**只有 128 B**），而 payload 拷贝长度 `len` 是消息头里的 u32，**唯一检查是 `len > 0`**。只要 ring 里出现一条 `len > 128` 的消息，就会溢出到下一个 local buffer 的 `next/prev` 指针。

- 溢出目标：`.bss` 的 `iccdrv_info`（1256 B，8 个 buffer 共 0x4C0，后面紧接 spinlock 等）。溢出的 `next/prev` 会被 `Cpu_Icc_Localbuf_Add_List`/`Remove_List` 使用：
  ```
  Remove_List:  next=[node]; prev=[node+8]; [prev]=next; [next+8]=prev
  ```
  即**双向链表 unlink 任意地址写**；无 KASLR，目标地址可直接用 `vmlinux.elf` 的固定地址。
- **触发条件**：这条消息必须由**另一个 CPU 写入 ring**并被本 CPU 的 IRQ handler 消费。本地 `write()` 的 `cpu == mpidr` 检查阻止了直接写给 CPU0（type 0），但 **type 1/2/3（ring 0x18/0x218/0x418）本地可写**，且 handler 在 CPU0 上会轮询所有非本核 ring。只要固件在任意时刻给 Linux 发一次 ICC SGI，handler 就会把本地写进 ring 0x18 的那条长消息一并消费 → 溢出。
- 未验证项：① ring 的 `capacity` 实际值（决定单条消息能否 >144 B）；② 固件 ICC 中断频率/触发方式；③ 溢出后能否在不 panic 的情况下走到 unlink。**因此这是“理论可利用、需要实机验证触发条件”的漏洞，不是“已确认可利用”。**

其它：
- `read()`（`0x15ac`）从 local buffer 拷 `min(msg->len, user_count)` 到用户，**长度是安全的**。
- iomap 查找失败会 `brk #0x800`（`printk "Unmapped address(%llux)"`）——正常常量都在范围内，只有寄存器/共享内存被破坏才会走到，属 DoS 兜底。

### 2.7 ICC 小结

| 问题 | 答案 |
|---|---|
| 能否任意物理地址访问 | **不能**（只访问固定 ioremap 的两个窗口） |
| 能否越界写内核内存 | **有条件能**（2.6 的 128B 静态缓冲溢出，需对端 CPU 消息/中断） |
| 能否泄露内核地址 | 不能（read 只回消息 payload；无地址回传） |
| 崩溃点 | iomap 不匹配 → `brk`；溢出 → .bss 破坏 |
| 对普通进程 | 0666 可 open，但 minor 7..15 无效；minor 0 无互斥 |

---

## ③ `/dev/usb_mem0` 完整分析（**本次最强的可利用原语**）

### 3.1 基本事实（修正报告 137）

| 项 | 结论 | 证据 |
|---|---|---|
| 驱动 | `usb_mem.ko`（7,328 B，Proprietary） | `.modinfo` |
| 主设备号 | **240**（0xf0） | `.data+0 = 0xf0`；`init_module`：`register_chrdev_region(MKDEV(240,0),1)` + `cdev_add` |
| 节点 | `/dev/usb_mem0` c 240:0，**0666** | 报告 139 附录 A |
| fops | `.rodata+0`：`+0x00 owner=&__this_module`、`+0x48 ioctl=.text+8`、`+0x68 open=.text+0`、`+0x78 release=.text+0x168` | `.rela.rodata` 4 条重定位 |
| **修正** | **没有 mmap、没有 read/write**（报告 137 说“只有 mmap”是错的）；只有 `open/ioctl/release`，open/release 都是 `return 0` | 反汇编 `0x0`、`0x168`；`.rodata` 无 mmap 指针 |

### 3.2 ioctl 全表（只有 2 条）

`0x8` 的 handler：

| 命令字 | 参数 | 动作 | 检查 |
|---|---|---|---|
| `0x10000000` | `struct { u64 size; u64 phys; } *`（16 B in/out） | `p = __kmalloc(size, 0x006000c0)`；`phys = __pa(p)`；`copy_to_user(arg, &{size,phys}, 16)` | `access_ok` + `copy_from_user`；**size 无上限、无下限** |
| `0x10000001` | `unsigned long phys` | `kfree( (phys - memstart_addr) | 0xffffffc000000000 )` | **零校验**：不检查该地址是否由本驱动分配、是否在 RAM、是否对齐 |
| 其它 | — | `-524` | |

反汇编直证（`.text+0x68`）：
```asm
68: adrp x0, memstart_addr ; ldr x0,[x0]
70: sub  x0, x2, x0                 ; x2 = ioctl 第 3 参数 = 物理地址
74: orr  x0, x0, #0xffffffc000000000
78: bl   kfree
```
`0x10000000` 的 `__pa`（`.text+0xe0`）：
```asm
d8: bl __kmalloc
e0: tbz x0,#38, 148
e4: and x0, x0, #0x3fffffffff
f0: add x0, x0, [memstart_addr]     ; 线性映射：phys = (va & 0x3fffffffff) + memstart_addr
...
148: sub x0, x0, [kimage_voffset]   ; 内核映像地址
```

### 3.3 为什么它是可利用的（环境因素）

1. **任意 `kfree`**：`arg` 可以是任意物理地址 → `kfree(线性映射VA)`。
   - 若 `virt_to_head_page()` 的页是 `PageSlab` → 直接进 slab freelist（**释放一个不属于自己的对象**）；
   - 若不是 slab 且不是 compound → `BUG_ON(!PageCompound(page))` → panic（DoS）；
   - 若是 compound page → `__free_pages`。
2. **重复释放**：先 `0x10000000` 分配一个块，拿到 `phys`；再连续两次 `0x10000001(phys)`。内核是 **SLAB**（`CONFIG_SLAB=y`，非 SLUB），没有 `CONFIG_SLAB_FREELIST_RANDOM`（SLUB 选项，本机不适用）、没有 KASAN、没有 `CONFIG_DEBUG_SLAB`。SLAB 的 `__cache_free` 不检测重复释放 → 同一个对象在 freelist 里出现两次 → **接下来两次同尺寸 kmalloc 返回同一地址**。
3. **无 KASLR**（`# CONFIG_RANDOMIZE_BASE`）→ 内核符号地址固定，`vmlinux.elf` 链接基址 `0xffffff8008080000` 可直接用；函数指针劫持不需要 leak。
4. 分配内容：`__kmalloc(size, 0x006000c0)`，`0x6000c0 = GFP_KERNEL`（`__GFP_DIRECT_RECLAIM|__GFP_KSWAPD_RECLAIM|__GFP_IO|__GFP_FS`，**没有 __GFP_ZERO**）→ 新块是**未初始化**的内核堆内存；但 fops **没有 read/write/mmap**，用户拿不到内容，也无法直接写该块；它只是“分配 + 泄露物理地址 + 释放”原语。
5. 加载条件：`usbgadget` 只有 `UseFFS=1` 才 `insmod extra/usb_mem.ko`（`rootfs0/tree/etc/init.d/usbgadget:241-243`）；默认 `UseFFS=` 为空，标准 P2 大容量存储路径**不加载**。所以它是否活着取决于 USB gadget 配置（FFS/MTP 分支）。

### 3.4 利用链（PoC 思路，不执行）

```
fd = open("/dev/usb_mem0", O_RDWR);           // 0666，若已加载
struct req { u64 size; u64 phys; } r = { .size = 0x100 };
ioctl(fd, 0x10000000, &r);                     // r.phys = P
ioctl(fd, 0x10000001, P);                      // free #1
ioctl(fd, 0x10000001, P);                      // free #2  → freelist 里 C 出现两次
// 之后两次 kmalloc-0x100 分配都返回 C：
//   第一次：用可控内容的内核对象（msg_msg / setxattr / sendmsg 控制数据）
//   第二次：目标对象（如 tty_struct 相关 kbuf、或者再一个 msg_msg）
// 得到「同一块内存被两个对象同时引用」→ 改一个、用另一个 → 泄露/劫持函数指针
```
- 更简单的“免二次分配”用法：只做一次 `0x10000001`，释放一个**别的**对象的物理地址（需要知道其 phys，通常要先 leak；本设备不提供 leak，所以双击自身分配块是最现实的起点）。
- 目标缓存建议：`kmalloc-32/64/128/256` 中带函数指针的对象（`seq_operations`、`msg_msg`、`pipe_buffer`、`tty_struct` 的 `ops`）。无 KASLR 时可直接把函数指针改成内核 `.text` 里的 gadget 或 `commit_creds(prepare_kernel_cred(0))` 调用序列。
- **预期结果**：稳定的 kernel UAF/double-free；成功利用 → ring0 任意代码执行。失败模式：panic（`BUG_ON(!PageCompound)` 或 freelist 损坏）。**未在真机验证。**

---

## ④ `/dev/uhadev` 分析（**任意物理内存 R/W 的正门**）

### 4.1 基本事实

| 项 | 结论 | 证据 |
|---|---|---|
| 驱动 | `uhadev.ko`（GPL，`drivers/char/uha/uhadev.c`，**有源码**） | `license=GPL` |
| 主设备号 | **121**（0x79） | `.data+0 = 0x79`；`register_chrdev_region(MKDEV(121,0),1)` + `cdev_add` |
| 节点 | `/dev/uhadev` c 121:0，**0666** | 报告 139 |
| fops | `open/release/read/write`，**`.unlocked_ioctl = NULL`** | 源码 `uhadev_chrdev_fops`（L992-999） |
| 加载 | `usbhostinit`（host 模式）`modprobe uhadev` + 启动 `uha` | 报告 139 §4.4 |
| 用户接口 | 不是 ioctl，而是 `write(fd, &USBHD_EVENT, sizeof)` 提交请求、`read()` 收回响应 | 源码 |

### 4.2 请求/响应模型

- `uhadev_write`：`len = count`；`if (len > sizeof(USBHD_EVENT)) len = sizeof(...)`（**上界正确**）；`access_ok`；`copy_from_user(device->request, buf, len)`；`mutex_lock(write_mutex)`；`uhadev_coredev_submit()`。
- `uhadev_coredev_submit` 按 `event->common.header.command` 分派：`START/STOP`（通知）、`CTRL`、`BULK`、`CLEARHALT`、`ENTER/EXIT_TEST_MODE`。
- 每个请求头含：`address`（USB 设备地址）、`endpoint_number`、`subcommand`（`USBHD_DIR_HOST2DEV`/`DEV2HOST`）、`submit_timeout`、**`buff_addr`（物理地址）**、**`buff_size`**。

### 4.3 bulk 路径：物理地址零校验 ★

源码 `uhadev.c:324-454`（`_uhadev_coredev_submit_bulk`）：

```c
buff_size = request->header.buff_size;
if (!buff_size) return -EINVAL;              // 唯一“检查”：非 0
buff_addr = request->header.buff_addr;       // ★ 用户完全可控的物理地址
offset = buff_addr & ~PAGE_MASK;
pbuff_base = ioremap_nocache(buff_addr - offset, buff_size + offset);  // ★ 映射任意物理页
pbuff = pbuff_base + offset;
kbuff = kmalloc(buff_size, GFP_KERNEL);
if (usb_pipeout(pipe)) {                     // OUT：HOST→DEVICE
    memcpy(kbuff, pbuff, kbuff_size);        // ★ 读任意物理内存
}
ret = usb_bulk_msg(usbdev, pipe, kbuff, kbuff_size, &actual, timeout);
if (usb_pipein(pipe) && actual > 0) {
    memcpy(pbuff, kbuff, actual_buff_size);  // ★ 写任意物理内存
}
```
- **没有任何 `buff_addr` 合法性检查**（不校验它是否来自 `usb_mem` 的分配、不校验属于本进程、不校验在 RAM 内）。
- `buff_size` 只受 `usb_bulk_msg`/`kmalloc` 实际能力限制；`uhadev_coredev_submit_bulk` 按 0x20000 分片循环，总长可很大。
- `ioremap_nocache` 对任意物理地址都尝试映射（包括 non-RAM、寄存器区），失败返回 `-EINVAL`；成功就能读写。
- 需要 `usbdev`：`uhadev_coredev_list_search(usbdev_list, header.address)` 必须命中一个**已枚举的 USB 设备**（host 模式）。

### 4.4 能做什么

| 方向 | 数据流 | 能力 |
|---|---|---|
| `USBHD_DIR_HOST2DEV`（OUT） | `ioremap(phys)` → `memcpy` → `usb_bulk_msg` 发出 | **任意物理内存读**；数据被送到 USB 设备，设备端可回读 → 外带 |
| `USBHD_DIR_DEV2HOST`（IN） | USB 设备发数据 → `usb_bulk_msg` 收 → `memcpy` 到 `ioremap(phys)` | **任意物理内存写**（内容由 USB 设备决定） |

- 前置：① `uhadev` 已加载（host 模式）；② 有一个能被 `uha` 枚举并给出地址的 USB 设备；③ 攻击者能控制/回读该设备（例如自制的 USB bulk 设备、树莓派 Pico、或一个可回环的 U 盘读卡器）。
- 满足以上条件时，本地**任意 uid** 得到**无限制的任意物理内存 R/W**，比 scullp 更强（无 4 MiB 窗口、无 ioremap normal/device 的 cache 语义问题，直接 DMA 到目标物理页）。
- 若没有可控 USB 设备：OUT 方向仍可“读物理内存并让设备收下”，但拿不回数据；IN 方向拿不到可控内容。**因此“任意 R/W”依赖外部 USB 设备，这是它排在 usb_mem 之后的原因。**

### 4.5 其他检查

- `ctrl` 路径：`length = ctrlmsg.wLength; if (length > sizeof(response->payload)) -EINVAL;` → **有上界**；`__get_free_page` + `memcpy` 均受限。
- `read()`：`len = uhadev_buf->common.header.length`（u8，最大 255），然后 `copy_to_user(buf, buffer, len)`；**没有重新与用户 `count` 取 min**。但 `length` 由驱动自己写（`sizeof(USBHD_RESPONSE_HEADER)+ret` 或 notify 的 `len`），≤255 且 payload 在 `USBHD_EVENT` 内，**不构成越界泄露**；只是“用户缓冲小于 255 时会被写超”的用户态问题。
- `uhadev_write` 的 `copy_from_user` 长度被夹到 `sizeof(USBHD_EVENT)`，**正确**。
- 竞态：`read_mutex` 用 `mutex_trylock` 失败后 `wait_event_interruptible`，解锁路径正常。

---

## ⑤ `/dev/sdd0/1` 分析

| 项 | 结论 |
|---|---|
| 驱动 | `sdd.ko`（459,896 B，883 符号，Proprietary，松下自有 SD 底层驱动） |
| 节点 | `/dev/sdd0`、`/dev/sdd1`，c **80:0/1**，**0666** |
| 注册 | `register_chrdev_region(MKDEV(80,0),2,"sdd")` + `cdev_add`（`sdd.ko 0x2758/0x57110`） |
| 加载 | 由 `dfs` 在 `mediastart` 时 `modprobe sdd debug_log_addr=%lld debug_log_size=%d` |
| ioctl | `SDD_Ioctl` → `Sdd_Ioctl_sub`：`cmd & 0xffff <= 0x39`（**57 条**，0..0x39），`.rodata+0x58` 跳表（空项返回 22），其余返回 10 |
| 能力 | `SDD_Read/Write/Read_Ex/Write_Ex/Send_CMD17/18/25/Init_Card/...`：**raw SD 扇区读写 + 卡初始化/电源/时钟**，绕开 Linux MMC 块层，直接 `ioremap` SD 控制器寄存器 |

### 5.1 `debug_log_addr` 是不是用户可控

`sdd_debug_log_init`（`0x17f80`）：
```
if (!addr || !size) return;
vaddr = __ioremap(addr, size, prot);      // addr/size 来自模块参数
g_log.vaddr = vaddr; g_log.size = size; g_log.count = size>>2;
```
`sdd_debug_log_entry`（`0x18058`）：
```
if (idx < g_log.count) g_log.vaddr[idx*4]++;   // 只做 u32 计数，索引有上界
```
- `debug_log_addr` 是 **`ullong` 模块参数**，只能由 `modprobe` 命令行给（root），`dfs` 自己分配物理缓冲后传入。
- 写入内容是**事件计数器**，不是用户数据；索引由事件号决定且有 `size/4` 上界。
- **结论：不是普通进程可利用的物理内存写通道。** 只有 root 改 `debug_log_addr` 指向内核物理地址、并让模块写计数器，才能做“物理地址 + 有限次 ++”；价值很低，且属于 root 自伤。
- 57 条 ioctl 里最危险的是 raw 扇区读写（`SDD_Read/Write*`）——它等价于“绕过 VFS 直接改 SD 卡”，能改固件升级文件/隐藏分区，但**不是物理内存**。剩余命令是 proprietary 的卡初始化/寄存器操作，逐条审计需要 460 KB 的完整逆向，本次只做了分派器与长度/指针来源的抽样确认（`Sdd_Ioctl_sub` 对命令号有上界，参数经 `copy_from_user`），**没有发现可直接给出内核任意写的命令**，但不能排除个别命令的固有 bug（建议后续以 fuzz 为主）。

---

## ⑥ 危险 ioctl 汇总（按危险程度排序）

| # | 设备 / 命令 | 原语 | 前置 | 危险度 |
|---|---|---|---|---|
| 1 | `/dev/usb_mem0` `0x10000001` + `0x10000000` | **任意 kfree + 自分配块 double-free → UAF** | 0666；模块加载（FFS 分支） | ★★★★★ |
| 2 | `/dev/uhadev` `write(USBHD_CMD_BULK)` `buff_addr/buff_size` | **任意物理内存 R/W**（经 USB DMA） | 0666；host 模式；可控 USB 设备 | ★★★★★（条件） |
| 3 | `/dev/icc*` `write()` + `0x5C02` | **128 B 静态缓冲溢出 → .bss 链表 unlink** | 0666；对端 CPU 的 ICC 消息/中断 | ★★★★（条件，未验证） |
| 4 | `/dev/sdd0/1` `SDD_Write*` | raw SD 扇区写（改固件/隐藏区） | 0666；sdd 已加载 | ★★★ |
| 5 | `/dev/icc*` `0x5C02` | 任意长度（仅受 ring capacity 限制） | 0666 | ★★ |
| 6 | `/dev/icc*` `0xC0085C03` / `0x5C01` | CPU 匹配查询 / 超时设置 | 0666 | ★ |
| 7 | `/dev/sdd` `debug_log_addr` | 物理地址 ++（root 参数） | root + modprobe | ★ |

**非 ioctl 但必须记录**：
- `/dev/icc*` 的 `read()` 长度安全；`write()` 的 `access_ok(count)` 与 `copy_from_user(len+8)` **对象不一致**（user→ring 跨页读）。
- `/dev/icc*` 的 `open(minor 0)` **无互斥**。
- `/dev/icc*` 的 `str w1,[userbuf+4]` 是**内核直接写用户地址**（依赖无 PAN 硬件）。
- `/dev/uhadev` 的 `read()` 用消息头 `len` 覆盖用户 `count`（u8，≤255，未越界但语义错误）。

---

## ⑦ 通向“代码执行”的路径评估

### 7.1 逐条评估

| 路径 | 前置条件 | 能做什么 | 离代码执行 | 难度 |
|---|---|---|---|---|
| **A. usb_mem0 double-free** | 任意本地进程；`usb_mem.ko` 已加载（`usbgadget UseFFS=1`） | 同一 slab 块被两次分配；任意 kfree | **一步**：UAF/重叠对象 → 函数指针；**无 KASLR**，符号地址固定 | 中（需堆 groom，SLAB 非 SLUB，行为稳定） |
| **B. uhadev 任意物理 R/W** | host 模式 + 可控 USB 设备 | 读/写任意物理地址 | **一步**：直接改内核 `.text`/`.data`（无 KASLR，物理基址可定位）；或改页表/cred | 中（需要外部硬件配合，但原语极强） |
| **C. icc 静态缓冲溢出** | 本地进程 + 固件发来 ICC 中断 | .bss 线性溢出 → 链表 unlink 任意写 | 两步：溢出 → unlink 任意写 → 函数指针 | 高（触发条件未验证；硬中断上下文易 panic） |
| **D. sdd raw SD** | 本地进程；sdd 已加载 | 改 SD 卡任意扇区 | 不直接到内核代码执行；可改固件文件（需签名/启动链配合） | 低（能力弱） |
| **E. scullp0（已知）** | 任意本地进程；启动即加载 | **任意物理 R/W** | 一步：任意物理 R/W → 内核代码/数据 | 低（报告 139 已确认） |

### 7.2 排序

1. **最容易**：**A（usb_mem0 double-free）** —— 不需要任何外部硬件、不需要 root、不需要额外信息（无 KASLR），SLAB 无检测；唯一变数是模块是否加载。
2. **最有价值**：**B（uhadev 任意物理 R/W）** —— 一旦有可控 USB 设备，它比 scullp 更干净、无 4 MiB/ioremap cache 限制；也是唯一“ioctl 面直接给出物理地址原语”的设备。
3. **最不可行**：**C（icc）** —— 3 条 ioctl 本身无害，唯一缺陷在中断接收路径，触发依赖对端 CPU，纯静态无法证明可利用；**D（sdd）** 只是 raw SD，不构成内核代码执行。
4. **背景**：**E（scullp0）** 已经是“任意本地进程 → 任意物理 R/W”，所以 A/B/C 的实际意义是“scullp 不在时的备胎”和“更干净的利用原语”。

### 7.3 与报告 137/139 的差异（修正）

| 既有说法 | 本次结论 |
|---|---|
| 139：“icc0..15，16 个私有 ioctl” | **实际 7 个 cdev（0..6）、3 条 ioctl**；icc7..15 无 cdev |
| 139：“usb_mem0 任意 kfree（按物理地址）” | 正确，并补充：**有配套 alloc ioctl 0x10000000（返回物理地址）**，可 double-free；**fops 无 mmap** |
| 137：“usb_mem 只有 mmap” | **错**：fops 只有 open/ioctl/release；ioctl 是 0x10000000/0x10000001，无 mmap |
| 139：“uhadev 提交 URB，不是物理内存通道” | **不准确**：bulk 路径的 `buff_addr` 是用户给的物理地址，`ioremap_nocache` 后 `usb_bulk_msg`，**是任意物理 R/W**（需 USB 设备） |
| 137：“sdd debug_log_addr 是物理地址，等于把一段物理内存写权交给用户态” | 部分正确：是物理地址，但写入内容是**事件计数器**，索引有上界；参数只能 root 在 modprobe 时给；**普通进程不可控** |

---

## ⑧ 建议

1. **优先级最高**：确认 `usb_mem.ko` 在目标配置下是否加载（`UseFFS` 实际值、`lsmod`、`/sys/module/usb_mem`）。若加载，按 A 路径写 PoC（先只做 double-free + 观察 slab 行为，不上真机，用 QEMU/同内核复现）。
2. **次高**：确认 `uhadev` 在 host 模式下是否可用、`uha` 是否把 USB 设备地址暴露给普通进程（0666 节点 + 用户态 URB 代理本身就是设计缺陷）。若攻击者能插一个自制 USB 设备，B 路径即“无 root 任意物理 R/W”。
3. **ICC**：先做**只读**验证：`open("/dev/icc1")` + `ioctl(0x5C02)` + 小 `write()`（≤128 B），确认 ring capacity 与固件是否回消息；**不要**下发 `len > 128` 的消息（会触发 .bss 溢出/panic）。若确认 capacity > 144 且固件会周期性发 SGI，则 C 路径可升级为“可复现漏洞”。
4. **sdd**：57 条命令建议做**离线 fuzz**（QEMU + 同版本内核 + 伪 SD 控制器），重点看 `Read_Ex/Write_Ex` 的扇区数/长度字段；`debug_log_addr` 不是攻击面。
5. **通用**：本内核 `CONFIG_SLAB` + 无 KASLR + 无 KASAN/HARDENED_USERCOPY，任何 double-free/UAF 都几乎是“一步到 root”；建议后续报告统一以“无 KASLR”为前提评估利用难度。
6. **不要**在真机上执行本文任何 PoC；icc 的溢出和 usb_mem 的任意 kfree 都可能直接 panic。

---

## 附录 A：关键地址/偏移速查

| 对象 | 地址/偏移 |
|---|---|
| `iefwcpuiccdrv.ko` `init_module` cdev 循环 | `0x16c`–`0x200`（7 次） |
| `iccdrv_fops` | `.rodata+0x18`；ioctl=`.text 0x1944`、read=`0x1d24`、write=`0x1bcc`、poll=`0x1b6c`、open=`0x16c8`、release=`0x1810` |
| `Cpu_Icc_core_Write` | `.text 0x9c`（2716 B） |
| `Cpu_Iccdrv_Receive_Data` | `.text 0xe10`（1888 B） |
| `Cpu_Icc_Localbuf_Alloc` | `.text 0xb38`；缓冲 `iccdrv_info+0x10+i*0x98`，payload `+0x18`，128 B |
| ICC iomap | `0x400100000`+0x2000；`0x0d000000`+0x140000；控制区 `0x400040000`+0xac0 |
| ICC ring 基址 | `0x18 + k*0x200`（k=0..15） |
| `usb_mem.ko` ioctl | `.text+0x8`；`0x10000000` → `.text+0x88`；`0x10000001` → `.text+0x68` |
| `usb_mem` 物理地址换算 | `phys = (va & 0x3fffffffff) + memstart_addr`；`kfree_va = (phys - memstart_addr) | 0xffffffc000000000` |
| `uhadev.ko` bulk | `_uhadev_coredev_submit_bulk` 源码 L324-454；`ioremap_nocache(buff_addr&~0xfff, buff_size+off)` L373；`memcpy` L398/L421 |
| `sdd.ko` ioctl 分派 | `Sdd_Ioctl_sub` `.text 0x15c8`：`cmd&0xffff <= 0x39`，跳表 `.rodata+0x58` |
| `sdd_debug_log_init` | `.text 0x17f80`：`__ioremap(addr,size)` |
| vmlinux 链接基址 | `0xffffff8008080000` |
| 线性映射 | `PAGE_OFFSET = 0xffffffc000000000`（VA_BITS=39），无 KASLR |

## 附录 B：本次未做/未验证

- 未上机，未调用任何 ioctl/write；所有“可利用”结论均为静态推断。
- ICC 的 ring `capacity` 实际值、固件 ICC 中断行为未验证 → C 路径的触发条件未证实。
- `uhadev` 需要 host 模式与 USB 设备；未验证 `uha` 是否把设备地址/接口结构暴露给非 root。
- `sdd` 57 条命令未逐条审计（体量 460 KB），只确认分派器和参数来源；建议后续 fuzz。
- QEMU 复现未做（本轮只做静态）。
