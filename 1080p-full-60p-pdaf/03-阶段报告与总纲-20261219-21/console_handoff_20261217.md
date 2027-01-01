# USB-C 调试控制台（04da:2380）交接文档 · 2026-12-17

> 本文交给"另开一个处理"的会话：**控制台 = 已打通、root shell 可用；但 `/dev/mem` 读不到我们的探针 DRAM（0x41E…）——这是要解决的点。**
> 探针主流程仍走服务模式（04da:2370 / 0x48），不依赖本文。

---

## 0. 一句话

- 正常开机 → USB-C 枚举 **`04da:2380`**（`LUMIX S5M2X ACM debug`）→ 宿主 **`/dev/cu.usbmodem1102`** 就是 **root shell（uid=0）**。
- 已验证：能开 shell、能跑 busybox。**但 `/dev/mem` 读 0x41E… 区 → `Bad address`**（arm64 的 `valid_phys_addr_range` 挡；System RAM 只到 0x40d6fffff）。
- 要拿控制台直接读写**探针 DRAM**（cave 0x4_1CA38900、洞 0x4_1A017800、T0/S 区等）→ 需要 **内核模块 ioremap** 或别的通道。

---

## 1. 现状 / 体检记录（2026-12-17 ~13:2x 实测）

| 项 | 结果 |
|---|---|
| 固件（持久） | loader1=s3 / UPD **0x0371 v9.3b**、policy=1、rootfs0 带 v9.3b S99（见 `HANDOVER/机身状态-20261209.md`）|
| 进入方式 | **拔电池冷启动 → 正常开机（不要按 PLAY+AF-ON）→ 插 USB-C** |
| 枚举 | `usb.core.find`: **0x4da:0x2380**；`ioreg`: `LUMIX S5M2X ACM debug@01100000` |
| 设备节点 | `/dev/cu.usbmodem1102` 与 `/dev/tty.usbmodem1102`（枚举后几秒出现）|
| shell | 发 `id` → `uid=0 gid=0` ✓ |
| 启动 banner | `DBGACMCONSOLE READY 2026-12-17 05:16:05 tty=/tmp/dev/ttyGS0`；另有周期 `DBGALIVE HH:MM:SS` |
| 副作用 | console 模式下产品 PTP `usbd` 被 SIGSTOP、`ua/ua_p2` 冻结 → **产品 USB 不可用**（预期）；相机界面/拍摄照常 |

---

## 2. 宿主端怎么连（Python 最小可用）

```python
import os, termios, time, select

port = '/dev/cu.usbmodem1102'
fd = os.open(port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
attrs = termios.tcgetattr(fd)          # 注意：attrs 是 list，cc 是 list（不是 dict）
attrs[0] = 0                            # iflag
attrs[1] = 0                            # oflag
attrs[2] = termios.CS8 | termios.CREAD | termios.CLOCAL
attrs[3] = 0                            # lflag
attrs[6][termios.VMIN] = 0
attrs[6][termios.VTIME] = 0
termios.tcsetattr(fd, termios.TCSANOW, attrs)
time.sleep(0.2)

os.write(fd, b'\nid\n')
time.sleep(1.0)
out = b''
for _ in range(20):
    r, _, _ = select.select([fd], [], [], 0.3)
    if r:
        out += os.read(fd, 65536)
print(out)
os.close(fd)
```

坑：
- 每次 `os.open` 后要先发一个 `\n` 再发命令（行编辑残留）。
- 输出里会混 `DBGALIVE HH:MM:SS` 周期行。
- `termios.tcgetattr` 的 cc 是 **list**：`attrs[6][termios.VMIN] = 0`（不要当 dict 用）。

---

## 3. 控制台里有什么 / 没有什么

- shell：busybox ash（`/` 提示符），`uid=0`。
- **busybox**：`/mnt/rfs2/bin/busybox.nosuid`（BusyBox v1.27.2）—— `--list` 里**有**：`dd`、`hexdump`、`od`、`grep`、`lsmod`、`insmod`、`mknod`、`head`…
  - **没有** `devmem`、`which`、`uname`；
  - `head -40` 不支持 → 要 `head -n 40`。
- `/dev/mem` 存在：`crw-r----- 1 0 0 1, 1`（root 可读写）。
- `/proc/iomem`：**只有 19 行**；`System RAM` = **`403700000-40d6fffff`**（含 Kernel code/data/reserved），此外是设备树外设区间（dwc3、clk、pinctrl…）。
- `/proc/kcore`、`dmesg`：**未测**（可作辅助）。

### 3.1 `/dev/mem` 实测（关键限制）

```
dd if=/dev/mem bs=1 skip=17694542024 count=16     → dd: /dev/mem: Bad address
# 换 block-based 绕 32-bit skip：
dd if=/dev/mem bs=4096 skip=4319956 count=1        → dd: /dev/mem: Bad address   (base 0x41EAD4000)
```
- 目标 `0x4_1EAD48C8`（T0[46]）及其所在页 `0x41EAD4000`：**Bad address**。
- 判断：arm64 的 `valid_phys_addr_range(addr,size)` 要求 `addr+size ≤ __pa(high_memory)`（约 0x40d700000）→ 我们的 **0x41E… 探针 DRAM 区在 Linux 线性映射/System RAM 之外，`/dev/mem` 够不到**。
  - 顺带：busybox `dd` 的 `skip` 可能是 32-bit off_t（64 位大数会溢出）；但换了 bs=4096 分块后仍然 Bad address ⇒ 主因是地址范围，不是 skip 位数。
- 我们探针 DRAM 地址例子：cave `0x4_1CA38900`（0x2900 长）、洞 `0x4_1A017800`（0x200）、`0x4_1EAD48C8`（T0[46]）、S 区等 —— 全是 `0x4_…` = PA > 4 GiB 位。

---

## 4. 要拿它读写探针 DRAM：两条路（交接）

### 4.1 推荐：内核模块（`insmod` 可用）
- 写一个 **arm64 / 4.19.124** 小模块：
  - `ioremap(0x4_1CA38000, 0x3000)`（cave 区）或按页 `ioremap` 各目标页；
  - 暴露 `/dev/pdmem`（或 sysfs），支持 `lseek+read/write`，或直接提供 `read(off,len)`/`write`；
  - `insmod` 后 console 里 `dd if=/dev/pdmem ...` 读写。
- 需要准备：kernel 4.19.124 的 headers/config（本仓库/固件里能拿到 kernel 镜像；需要确认有配好的 build tree / 用服务器编译）；交叉工具链。
- 验收判据（先只读）：读 T0[46] `0x4_1EAD48C8` = `0x0007`（stock）或已装补丁后的 `0x000a`。
- ⚠ 写 DRAM 前先只读验证地址/值；只写探针区（cave / 洞 / 已知 site）。

### 4.2 其他可试
- `/proc/kcore`（未测；读的是内核 VA 空间，大概率不含 0x41E… 物理区）。
- **"0x5C 魔数 64 位读"**（H2 调试通道线）—— 未调研。
- 控制台当**辅助观测**：`dmesg`、`/proc/*`、进程/日志（如 `/tmp/dbgacm.log`）。

---

## 5. 红线 / 风险

- 本轮**没有写 NAND**；只读/E2E 检查；`/dev/mem` 只读 System RAM 也可能 crash → 别乱写。
- 红线不变：不写 NAND / loader1 / program#0 / compress_pr / EEPROM / F 区；只 DRAM。
- 控制台依赖 v9.3b S99；回滚包 `0x0363` 可恢复原厂 USB（**需走 UPD 刷入流程**）。
- console 模式：产品 PTP USB 不可用；相机正常拍摄 OK。
- 若用内核模块：一切经 console root；确认后再动探针区（先读后写）。

---

## 6. 参考

- `analysis/511-真机USB-C调试控制台打通-20261209.md`（打通记录、S99/banner、限制）
- `work/dbgacm/README.md`（v9.3a/b 包、S99 方法、回滚 0x0363）
- `HANDOVER/机身状态-20261209.md`
- 本轮 round11 相关：`work/round11/cg_read_h1.json`、`work/round11/sb_probe_plan.md`（待上机的 v95sb）…（探针状态见 `work/round11/` 最新）

---

## 7. 2026-12-17 下午附录：分析已完成，§4 的两条路修正（离线，未连相机）

详见 **`work/dbgacm/console功能分析与完善-20261217.md`**。三点修正：

1. **内核模块（§4.1）降为备胎，不需要**：相机内核 `CONFIG_PVC_DEVEXMEM=y`，`/dev/exmem`（1:12）
   的 **mmap 路径只查 PA48 空间**（`valid_mmap_phys_addr_range`），不受 read 路径
   `valid_phys_addr_range`（high_memory 墙）限制 ⇒ 探针 DRAM `0x4_…` 全可 mmap。
   相机 rfs2 现成带工具：`/mnt/rfs2/usr/pvc/bin/devmem3`（开 /dev/exmem）+
   `devmem3_ioctl`（sync_dc/sync_all 缓存同步）。首选 = **devmem3，零代码**。
2. **§4.2 的 /proc/kcore 已证伪**：`CONFIG_PROC_KCORE` 未设（128），设备上没有。
3. 工具已离线落地：
   - `work/dbgacm/console/console.py`（status/probe/run/watch/devmem/script/push；默认只读+写门禁）；
   - `work/dbgacm/pdwatch/`（aarch64 静态采样器，本机 clang+ld.lld 已编译出 `pdwatch` 4.7 KB，可 push）；
   - `work/dbgacm/pdmem/`（备胎内核模块源码+Makefile，仅在 devmem3 失效时用）。
   - 上机验收硬判据：`devmem3 0x41EAD48C8 w` = `0x0007`（stock）/`0x000a`（361 装后）。
   - 写语义边界：读=安全（四核共享 L2，cached mmap）；数据表写=经验有效机制未钉死
     （361/T0 实证过）；**代码洞/hook 仍走服务模式 EL3 桩**；System RAM 绝对不写。
