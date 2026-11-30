# 04 — Full-tree kernel diff: what Panasonic changed in Linux 4.19.124

*Object: the GPL kernel source published by Panasonic for the S5M2X, compared against vanilla Linux
4.19.124. Method: static diff only — no device, no binary comparison, no code executed.*

---

## 1. Inputs and method

| Input | Size | SHA-256 |
|---|---:|---|
| `linux-4.19.124.tar.gz` (Panasonic GPL drop) | 165,783,865 | `2468af4c…b791d67` |
| `linux-4.19.124.tar.xz` (vanilla, kernel.org mirror) | 103,449,632 | `d5d90018…8fdad00` |

The two trees are compared **at the tar-entry level** (path, type, size, SHA-1, symlink target) without
extracting to disk. This avoids three Windows problems — no `symlink()` without privileges, case-insensitive
names, `MAX_PATH` — and keeps symlinks in the comparison. Every differing file then gets a unified diff.

```
archive_index.py   -> panasonic.idx / vanilla.idx
compare_index.py   -> files_added.txt / files_changed.tsv / files_removed.txt
make_diffs.py      -> all.diff (112,182 lines) + diffs/ (534 files)
scan_patterns.py   -> pattern_hits.json   (phys_to_virt / ioremap / copy_*_user / capable …)
```

## 2. Numbers

| Metric | Value |
|---|---:|
| Panasonic tar entries (files + dirs + symlinks) | 66,157 |
| Vanilla 4.19.124 entries | 65,870 |
| **Added files** | **273** (+96,793 lines) |
| **Modified files** | **236** (+6,084 / −1,155 lines) |
| **Deleted files** | **11** (all `arch/arm64/boot/dts/socionext/uniphier-*`, displaced by the pvc04v board files) |
| New directories | 25 |
| Unified diff corpus | 112,182 lines over 534 files |
| Files byte-identical | 61,486 |

The headline numbers overstate the "private code" volume: ~35 added files are `tools/bootconfig`,
31 are DT binding documents, 43 are headers. Of the 273, roughly **90 are new driver `.c` files**; of the
236 modified files, about 120 are Kconfig/Makefile/DTS plumbing.

## 3. Three kinds of difference — do not conflate them

| Class | Scale | Examples | Security meaning |
|---|---|---|---|
| **A. Vendor (Panasonic/Socionext) private code** | 200+ new files, ~40 modified | `drivers/pvc`, `drivers/char/uha`, `drivers/dm`, `drivers/sniipcu`, `drivers/snidsp`, `drivers/net/…/ogma`, `pvc_mass_storage`, `pvc04v-MC8223X.dts`, patches to `hcd.c` and `f_fs.c`, `mem.c` exmem | the actual audit target; most lack validation |
| **B. Backports from later kernels** | ~80 new, ~60 modified | bootconfig (5.5), staging exFAT (5.4), I3C, dw-edma, UHS2, WPA3 external auth, USB SSP/UVC, Android configfs | widens the attack surface, but the code is upstream/vendor-public |
| **C. Backported upstream *security fixes*** | ~15 files | `af_packet`, `cls_u32`, `nf_tables`, `l2cap_sock`, `cgroup`, `seq_file`, `vt/keyboard`, 4× CIFS | these make the tree *safer*; proof that 4.19.124 was heavily patched, not "pure 4.19.124" |

The rest of this document is about class A only.

---

## 4. The platform, in one paragraph

SoC **Milbeaut SC2006A** (Socionext, pvc04v board), 4× Cortex-A53, one Linux core
(`nr_cpu=1` in `bootargs`) plus three ThreadX RTOS cores, `nokaslr`, `console=null`,
rootfs on `slram` (a RAM squashfs). Device tree: `arch/arm64/boot/dts/socionext/pvc04v-MC8223X.dts` /
`.dtsi`, defconfig `arch/arm64/configs/pvc04v_MC8223X_defconfig`. The tree is a **full BSP**, not a
minimal gadget patch. `[code-proven]`

---

## 5. Added character devices and debug interfaces

| Node | Driver | Major:minor | Created by | Default mode | Level |
|---|---|---|---|---|---|
| `/dev/exmem` | `drivers/char/mem.c` | 1:12 | `class_create` + `device_create` | 0600 + `CAP_SYS_RAWIO` | high (root physical backdoor) |
| `/dev/scullp` | `drivers/pvc/buffer/main.c` | 231:0 | bare `cdev_add` — **no node** | needs `mknod`; no `capable()` | **severe (local)** |
| `/dev/g_ms` | `pvc_mass_storage.c` | 232:0 (p2: 233:0) | bare `cdev_add` — no node | needs `mknod`; no `capable()` | high (needs gadget) |
| `/dev/snrtos{unit}_{mb}` ×24 | `drivers/sniipcu` | misc, dynamic | `misc_register` | 0600, **all nodes `disabled` in DTS** | high *if* enabled |
| `/dev/xm6_peri`, `/dev/cnn_peri` | `drivers/snidsp` | misc, dynamic | `misc_register`, DTS `xm6`/`cnn` enabled | 0600 | **severe (local)** |
| `/dev/netsec0` | `ogma/netsec_drv.c` | 301:0 | `class_create` + `device_create` | 0600 | medium |
| `/dev/uhadev` | `drivers/char/uha/uhadev.c` | 121:0 | bare `cdev_add` — no node | needs `mknod`; no `capable()` | **severe (local)** |
| `/dev/dm` | `drivers/dm/dmdrv.c` | 243:0 | bare `cdev_add` — no node | needs `mknod`; no `capable()` | low/medium (leak, DoS) |
| `/dev/ipcublk` | `drivers/block/ipcu.c` | dynamic block | `register_blkdev` | needs `mknod`; **driver not built** (`CONFIG_IPCU_VBLK` absent) | dead |
| `/proc/driver/dm`, `/proc/driver/dmparam` | `dmdrv.c` | — | `proc_create_data(..., 0, …)` | **0444 — world readable** | medium (leaks kernel VA + PA) |
| `/tmp/usb_configured`, `/tmp/usb_maxpacket` | `composite.c` | — | kernel `filp_open("tmp/…", O_CREAT, 0666)` | 0666 | low |

Two configuration bugs are worth calling out because they turn dead code into live code:

* **`drivers/dm/Kconfig` defines `config DM`**, colliding with Device Mapper's `config DM`. The product
  defconfig has `CONFIG_DM=y`, so the *private* `dm.o` is pulled in by accident despite `default false`.
  `[code-proven]`
* **`shared_commem` is misspelled `status = "disable"`** (one `d`), so the usual "disabled means absent"
  rule does not apply; `shared_mem.c` uses `of_find_compatible_node()`, which ignores `status`.
  `[code-proven]`

---

## 6. Ranked primitives

Ordered by "user-controllable input + missing validation + reachability". `X` numbers are used in the
other documents.

| # | Location | Primitive | Who can trigger | Missing check | Level |
|---|---|---|---|---|---|
| **X1** | `drivers/usb/core/hcd.c:1499-1618` | magic `@@@@/####/$$$$` in the first SG page → `urb->transfer_dma` = user physical address | **USB host** side (usb-storage etc.) | address/length validation, IOMMU (off), locking | **critical** |
| **X2** | `drivers/snidsp/sni_dsp_drv_m20v.c:855/882/899` | `ioremap(user phys)`, `copy_from_user(user dstAddr)`, `copy_to_user(user srcAddr)` | local `/dev/xm6_peri` (DTS enabled) | range, `access_ok`, `capable()` | critical (local) |
| **X3** | `drivers/pvc/buffer/main.c:244-284` | ioctl 101/102/103 = arbitrary physical read/write via `virt_to_phys` + `ioremap` + `memcpy` | local `/dev/scullp` | `capable()`, bounds, `iounmap` | critical (local) |
| **X4** | `drivers/char/uha/uhadev.c:358-381/398/421` | user `header.buff_addr` → `ioremap_nocache` + USB bulk transfer | local `/dev/uhadev` | `capable()`, bounds | critical (local) |
| **X5** | `pvc_mass_storage.c:634-667, 2319, 2390, 2545` | `req->buf = TransferAddress`, `req->length = TransferLength` | local `/dev/g_ms` + USB host | `virt_addr_valid`, length cap, `capable()` | high (local-only; needs gadget + daemon) |
| **X6** | `f_fs.c:963-977` + `functionfs.h:42-43` | `phys_to_virt(user ptr)` / `ioremap_wc(user phys, user len)` | local FunctionFS daemon | address/length validation | high (local) |
| **X7** | `drivers/char/mem.c:480-527, 931-979` | `/dev/exmem` mmap of arbitrary physical memory, including non-managed and cacheable | local root / `CAP_SYS_RAWIO` | `STRICT_DEVMEM` (not set), cacheable-MMIO ban | high (root) |
| **X8** | `ogma/netsec_drv.c:1933-1964` | `ctx_offset + ctx_size` 32-bit overflow → `copy_from_user` out of bounds | local `/dev/netsec0` | overflow check | medium (oops / bounded write) |
| **X9** | `sni_ipcu_parts.c:87/189/342/355` | `len ≤ 2048` copied into a 36-byte `data[9]` (global + stack) | local `/dev/snrtosX_Y` (**DTS disabled**) | real bound is `IPCU_MAX_DATA*4` | medium/high |
| **X10** | `pvc_mass_storage.c:2034-2043, 2113, 2450; 2654-2674` | UAF on rebind (`StoreDev` not cleared), negative length in `SET_STR_DATA` | local `/dev/g_ms` | UAF fix, sign check | medium |
| **X11** | `drivers/dm/dmdrv.c` + `drivers/dm/Kconfig:15` | `CONFIG_DM` name collision pulls the driver in; `/proc/driver/dm` leaks VA/PA | local | naming, proc perms | low/medium |
| **X12** | `composite.c:771-810, 843-849, 870-900` | kernel writes `/tmp/usb_configured` 0666; `sprintf` into a 128-byte stack buffer with a configfs label | local root | bounds | low (local DoS) |
| **X13** | `configfs.c` `android_setup` (+349 lines) | iterates `available_func`, calling `setup` on functions not bound to the configuration | local root writing configfs | recipient check | low/medium |
| **X14** | `drivers/staging/exfat` 1.3.0 | SD-card exFAT parsing | **physical card** | seven years of upstream hardening | **high, latent** — SD/USB paths unreachable ([06](06-exfat-vulnerability.md), [13 §1–2](13-negative-results.md)) |

### 6.1 X1 — the host-side physical-DMA backdoor

`CONFIG_USB_MILBEAUT_DIRECT_IO` is defined in `drivers/usb/core/Kconfig:94-99` with **`default y`**, and
the product defconfig never overrides it. In `usb_hcd_map_urb_for_dma()`:

```c
ST_PHYS_DATA *phys_data = page_to_virt(sg_page(urb->sg)) + urb->sg->offset;
if (memcmp(phys_data->mark_1, "@@@@", 4) == 0 &&
    memcmp(phys_data->mark_2, "####", 4) == 0 &&
    memcmp(phys_data->mark_3, "$$$$", 4) == 0) {
        sscanf(phys_data->addr, "%llx", &transfer_dma);
        sscanf(phys_data->size, "%x",  &transfer_buffer_length);
        remain_buffer_length = transfer_buffer_length;
}
if (transfer_dma && transfer_buffer_length && remain_buffer_length > 0) {
        urb->sg = NULL; urb->num_sgs = 0; urb->num_mapped_sgs = 0;
        urb->transfer_flags   |= URB_NO_TRANSFER_DMA_MAP;
        urb->transfer_buffer   = NULL;
        urb->transfer_dma      = transfer_dma;
        urb->transfer_buffer_length = request_length;
        remain_buffer_length -= request_length;
        return ret;
}
```

Both the type and the three globals are `static` and **unlocked**; a second URB can race the first.
This is vendor code, not ours. Full discussion: [05](05-direct-io-backdoor.md).

### 6.2 X2/X3/X4/X7 — "give me a physical address" drivers

All four are the same mistake with different names: a user-supplied 64-bit value is treated as a
physical or kernel address, and the only validation is `access_ok()` on the **ioctl argument**, not on the
address inside it.

```c
/* drivers/pvc/buffer/main.c, ioctl 101/102/103 — note: no capable() anywhere */
case 101: bl.buf_list[0].buf_phyaddr = virt_to_phys(bl.buf_list[0].buf_kaddr);
case 102: addr = ioremap(bl.buf_list[0].buf_phyaddr, off);
          memcpy(bl.buf_list[0].buf_kaddr, addr, off);
case 103: vaddr = ioremap(bl.buf_list[0].buf_phyaddr, off);
          memcpy(vaddr, bl.buf_list[0].buf_kaddr, off);
```

They require a local process that can `mknod` and `open` — i.e. root or `CAP_MKNOD`. They are **not**
remote. But camera daemons run as root, so any user-space RCE escalates to ring 0 through them. This is
worth stating plainly: the S5M2X's kernel is a soft target *once you are already in user space*.

### 6.3 X9 — the IPCU overflow is real but fenced

`IPCU_MAX_LEN = 2048` versus a 36-byte mailbox payload (`IPCU_MAX_DATA = 9` u32). `SENDMSG` checks
`len ≤ data_size(2048)` and then `copy_from_user` into `data[9]` and `memcpy` into a stack `u32 data[9]`:
a 2 KB stack overflow. `CONFIG_STACKPROTECTOR_STRONG=y` turns it into a guaranteed panic rather than
control flow; with `nokaslr` and a leak it could become ROP, but all 24 nodes are `status = "disabled"` in
the product DTS. Verdict: DoS if the nodes are ever enabled; not a path to code execution today.

---

## 7. Corrections to the S1M2 findings

The S1M2 research reports describe five FunctionFS issues (F1–F5). Applied to the S5M2X tree:

| ID | S1M2 claim | S5M2X reality | Evidence |
|---|---|---|---|
| **F1** | `SET_INTERFACE` 16-bit `wIndex` unchecked → `current_alt_setting[interface]` OOB write | **not present**: `f_fs.c` has no such array; `ffs_func_revmap_intf()` takes `u8` and only compares; the `w_index & 0xFF` line in `composite.c` is vanilla 4.19.124 | `[code-proven]` |
| **F2** | `GET_INTERFACE` OOB read | **not present**: `f_fs.c` implements no `get_alt`, so composite returns 0 | `[code-proven]` |
| **F3** | `FUNCTIONFS_PHYSICAL_ADDR` → `phys_to_virt(buf)` with no checks | **present** (`f_fs.c:963-966`, flag `0x100`) | `[code-proven]` |
| **F4** | `FUNCTIONFS_PHYADDR_REMAP` → `ioremap_wc(buf,len)` | **present** (`f_fs.c:967-969`, flag `0x200`) | `[code-proven]` |
| **F5** | AIO path `kfree(phys_to_virt(...))` | path exists (`:1064` → `:790`), only with AIO + `PHYSICAL_ADDR` | `[code-proven]` + `[inferred]` |
| **F6** | — | **new**: `FUNCTIONFS_IO_READ/WRITE` ioctl (`f_fs.c:1344-1366`) passes a raw `{addr,len}` past the `read/write` `access_ok` | `[code-proven]` |
| **F7** | — | **new**: the `hcd.c` magic-DMA backdoor (X1) | `[code-proven]` |

The important nuance: `user_flags` is set by the **local** daemon writing `ep0` descriptors, and
`io_data->buf` comes from that daemon's own `read`/`write`/`ioctl` arguments. A USB host cannot set
either. So F3/F4/F6 are "the kernel does not validate what a privileged local daemon asks for" — a
design backdoor, not a host-triggerable bug. X1 is the opposite: the *host's* data drives it.

---

## 8. Which surfaces take external input?

| Path | Private code reachable from outside? | Mechanism | Evidence |
|---|---|---|---|
| **USB host** (camera as host) | **yes** | X1 magic DMA; `usb-storage`, `usbnet`, `ipheth`/`rndis_host` quirks; SG-based bulk transfers | `[code-proven]` + `[observed]` (host mode confirmed with an RP2040 device) |
| **USB device** (camera as device) | conditionally | `pvc_mass_storage` if loaded and bound at `0x2834`; configfs `android_setup`; FunctionFS F3/F4 need local flags | `[code-proven]` |
| **SD card** | **yes** | staging exFAT 1.3.0; UHS2/SDHCI parsing of card responses | `[code-proven]` |
| **Network** | no private parser | `net/wireless` is a WPA3 backport; `net/packet`/`netfilter`/`sched` are upstream fixes | `[code-proven]` |
| **PCIe** | needs a device plugged in | `pcie-milbeaut`, `dw-edma` | `[code-proven]` |
| **IPC** | **no** | all `/dev/snrtos*` disabled; `ipcufs` is the only live channel and it is driven by RTOS messages | `[code-proven]` → [10](10-ipc-surface.md) |

The single most valuable line in this table is the first one: **the camera can be a USB host, and the
host-side DMA path is a content-triggered physical address redirection.** It does not need a key, a
signature, or a modified package. It needs the 44-byte prefix to survive into a scatter-gather page.

---

## 9. Mitigations (what the vendor should do)

| Finding | Fix |
|---|---|
| X1 | Remove `CONFIG_USB_MILBEAUT_DIRECT_IO` from the product build, or `git revert` the `hcd.c` hunk. It has no upstream counterpart. |
| X2/X3/X4 | Add `capable(CAP_SYS_RAWIO)`, `access_ok()` on the embedded addresses, and bounds checks; better, delete the drivers if the product does not use them. |
| X5/X10 | Validate `virt_addr_valid()` + length caps; clear `StoreDev` on unbind; reject negative lengths. |
| X6 | Reject `PHYSICAL_ADDR`/`PHYADDR_REMAP` unless a build-time debug flag is set. |
| X7 | Enable `CONFIG_STRICT_DEVMEM`; refuse `!pfn_valid` mappings and cacheable device mappings. |
| X9 | Bound `SENDMSG` by `sizeof(data)`, not by a fictional 2048. |
| X11 | Rename the private `CONFIG_DM` symbol; restrict `/proc/driver/dm` to 0400. |
| X14 | Bound the filename length and `num_ext` (see [06 §9](06-exfat-vulnerability.md)); migrate to `fs/exfat`. |

---

## 10. Reproducing the diff

```bash
curl -L -o vanilla.tar.xz https://mirrors.tuna.tsinghua.edu.cn/kernel/v4.x/linux-4.19.124.tar.xz
python tools/updfmt  # not used here; the diff scripts live outside this repo
# entry-level index of both tars, then compare, then unified diff per file
```

The scripts are small and boring on purpose (`tarfile` only). What matters for reproducibility is the
input hashes in §1: any third party can re-download both trees and confirm §2.

---

## 11. Open questions

1. Is the OSS drop the tree that actually ships? The defconfig is the EVB one; the product may use a
   different DTS (e.g. `snrtos*` nodes enabled), which changes X9 from "dead" to "live".
2. Are `scullp`, `uhadev`, `g_ms` loaded by the retail rootfs? They are `=m`, and no init script is in the
   GPL drop.
3. Does the product kernel include the `hcd.c` hunk at all, or was it removed for production? The OSS
   drop says default-on; only a firmware dump can settle it.
4. `drivers/mmc/core/uhs2.c` and `sdhci-uhs2.c` were backported from Intel 2014 code and were not
   audited line by line here. A card controls its responses — that is a second media-side parser.
