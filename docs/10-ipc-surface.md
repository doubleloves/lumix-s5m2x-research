# 10 — Linux ↔ RTOS IPC surface

*The S5M2X runs one Linux core and three ThreadX RTOS cores on the same A53 cluster. This document maps
every channel between them, then audits the only one that is actually live.*

---

## 1. Architecture

```
 4 × Cortex-A53
 ┌──────────────┬──────────────┬──────────────┬──────────────┐
 │  Linux       │  RTOS 1      │  RTOS 2      │  RTOS 3      │
 │  (nr_cpu=1)  │  (ThreadX)   │  (ThreadX)   │  (ThreadX)   │
 └──────┬───────┴──────┬───────┴──────┬───────┴──────┬───────┘
        │              │              │              │
        └──────────────┴──── IPCU ────┴──────────────┘
                        mailbox + shared memory
```

Hardware facts `[code-proven]`:

| Property | Value | Source |
|---|---|---|
| IPCU unit bases | `0x0C851000`, `0x0C852000`, `0x0C853000` | DTS |
| Mailboxes per unit | 8 | `IPCU_MAX_MB` |
| **Payload per message** | **36 bytes** (9 × u32) | `struct io_sni_ipcu_mbox` |
| Shared-memory top | `0x4AC00000` (`+0x08` buffer address, `+0x18` sync address) | `pvc04v-MC8223X-rtos.h` |
| Shared domain per channel | 0x8000 bytes | `fs/ipcufs.h:13` |
| "peer ready" magic | `0xBEEFCAFE` written to `sync[mb*4]` | `sni_ipcu_parts.c:141-150` |
| Direction | one mailbox = one direction (`direction = "send"` or `"recv"`) | `sni_ipcu_drv.c:433-449` |

The 36-byte payload is the single most important constraint: any protocol that needs to move more than 36
bytes has to put a **descriptor** in the mailbox and the data in shared memory. That is exactly what
`ipcufs` does, and it is why the 2048-byte `data_size` in the character driver is fiction.

---

## 2. Six candidate channels, one survivor

| # | Interface | Driver | Kconfig (defconfig) | DTS | Verdict |
|---|---|---|---|---|---|
| **C1** | `/dev/snrtos{unit}_{mb}` ×24 | `drivers/sniipcu` | `CONFIG_SNI_IPCU=y` ✅ | **all 24 `status="disabled"`** ❌ | dead in product |
| C2 | `/dev/dsp_ipcu0..3` | `drivers/snidsp` | `CONFIG_SNI_DSP=y` ✅ | all disabled ❌ | dead |
| **C3** | `ipcufs` (mount -t ipcufs) | `fs/ipcufs.c` | `CONFIG_IPCU_FS=y` ✅ | **`snipcufs_rtos@0`, no status → enabled** ✅ | **live** |
| C4 | `/dev/ipcublk` | `drivers/block/ipcu.c` | `CONFIG_IPCU_VBLK` absent ❌ | no `vblk` node ❌ | doubly dead |
| C5 | `/dev/dm` (243) | `drivers/dm` | `CONFIG_DM=y` ✅ | none | not IPC (local pool) |
| C6 | `/dev/xm6_peri`, `/dev/cnn_peri` | `drivers/snidsp` | `CONFIG_SNI_DSP=y` | `status="disabled"` ❌ | not RTOS IPC (DSP regs) |

Two DTS details worth remembering:

```dts
/* pvc04v-MC8223X.dts:154-159 */
sn_ipcufs_rtos: snipcufs_rtos@0 {
        compatible = "socionext,ipcufs-rtos";
        ipcu_unit = <0>;
        ipcu_mb   = <7 6>;          /* send 7, recv 6 */
};
```

and a decoding trap:

```dts
shared_commem {
        status = "disable";        /* note: not "disabled" */
};
```

`shared_mem.c` uses `of_find_compatible_node()`, which **ignores `status` entirely**. So the misspelled
"disabled" node is still found and its buffer address still exported. `[code-proven]`

---

## 3. C1 — `/dev/snrtos{unit}_{mb}`: a 2 KB overflow into 36 bytes

Interface (`include/uapi/linux/ipcu_userland.h`):

```c
struct ipcu_send_recv_msg_argv { void *buf; UINT32 len; UINT32 flags; };   /* 16 bytes on arm64 */
#define IPCU_IOCTL_SENDMSG  _IOW(0x66, 3, struct ipcu_send_recv_msg_argv)
```

The ioctl envelope is fine: `_IOC_SIZE = 16`, `copy_from_user(&argv, arg, 16)`, `access_ok(..., 16)` all
agree. The bug is one level deeper:

```c
/* drivers/sniipcu/sni_ipcu_parts.c */
#define IPCU_MAX_LEN   2048      /* "max message length" */
#define IPCU_MAX_DATA  9         /* hardware payload: 9 u32 = 36 bytes */

if (pSNI_IPCU[unit][mb].data_size < param) return -EINVAL;   /* data_size == 2048 */
...
copy_from_user(&pSNI_IPCU[unit][mb].data[0], buf, len);      /* global overflow, up to ~2012 B */
...
u32 data[IPCU_MAX_DATA];                                     /* 36 bytes on the stack */
memcpy(data, pSNI_IPCU[unit][mb].data, len);                 /* stack overflow, up to ~2012 B */
```

So `len = 2048` gives you:

* a **global `.bss` write of ~2,012 bytes** past the mailbox struct — no stack protector, no canary,
  and repeatable to extend the write arbitrarily;
* a **kernel stack write of ~2,012 bytes** — `CONFIG_STACKPROTECTOR_STRONG=y`, so this one is a panic
  unless the canary is leaked first.

That is a refinement of the earlier "IPCU stack overflow" note: the `.bss` half is the more interesting
one because it is *not* mitigated by the stack protector. `[code-proven]`

Reachability: all 24 nodes are `status = "disabled"` in the **EVB** DTS shipped in the GPL drop. If the
production DTS enables any of them, the node is `misc_register`ed with mode 0600 and the primitive becomes
"root or any root daemon". This is the biggest unknown in this document.

---

## 4. C3 — `ipcufs`, the only live channel

`ipcufs` is a pseudo filesystem: RTOS is the filesystem server, Linux gets fake inodes
(`fake_inode`/`fake_file[]`), and every `open`/`readdir`/`read`/`write`/`rename` becomes an IPC message
(`IFSA_IGET`, `IFSA_READDIR`, …). Paths are limited to 520 bytes (`ipcufs.h:10-19`); bulk data goes through
shared memory with a descriptor in the mailbox.

Who uses it: the kernel mounts it and the camera's own media daemons browse the card through it. That is
why this channel matters even though it has no user-facing device node — **the inputs come from the card**.

### 4.1 Issues found

| # | Location | Problem | Trigger | Impact |
|---|---|---|---|---|
| **I6** | `ipcufs.c:723, 800, 954, 1115, 1287, 1376, 1552, 1696, 1789, 1901` | `dentry_path_raw()` returns an `ERR_PTR` on failure; the code passes it to `strncpy` without checking | a path deeper than ~519 bytes, i.e. a crafted directory tree on the card | kernel oops → DoS |
| **I7** | `ipcufs.c:1449-1472, 1498-1502` | 4 MiB `dio_buf` versus a user `size` of up to 2 GiB → DMA beyond the buffer | local process with the fs mounted, O_DIRECT-ish read/write | heap corruption / infoleak |
| **I8** | `ipcufs.c:1026-1037` | `response_nums` from RTOS used as an index without validation | RTOS returns a large count | OOB read → oops/leak |
| **I9** | `ipcufs.c:884` | `strncpy(cache->name, name, name_len)` with a length from an RTOS string | long filename on the card, if RTOS passes it through | global `.bss` overflow |
| **I10** | `ipcufs.c:1476-1478, 1522-1524` | read-after-`kfree` | local | UAF read |
| **I11** | `ipcufs.c:1240-1245` | `pa[64]`/`len[64]` index can exceed 64 with fully fragmented pages | local | in-struct OOB |
| **I12** | `ipcufs.c:934, 982` | `u16 open` truncation | directory with >32,768 entries | functional bug |

**I6 is the only issue with a plausible no-local-process path.** A card whose directory tree is deeper
than 519 bytes makes the camera's own scanner walk into `ERR_PTR(-ENAMETOOLONG)` and dereference
`0xffffffffffffffdc`. That is a kernel oops, i.e. a DoS, not code execution. `[code-proven]` for the
missing check, `[inferred]` for the exact path the media scanner takes.

**I7 is the most dangerous locally**: a 4 MiB heap buffer against a user-controlled size, no canary
involved.

---

## 5. Is any IPC bug reachable from outside?

| External surface | How it could reach IPC | Status |
|---|---|---|
| PTP / USB | a daemon would have to forward data into `/dev/snrtos*`; no such daemon observed, nodes disabled | **no** |
| Wi-Fi `cam.cgi` | HTTP handler does not talk to IPCU | **no** |
| SD card | the card is RTOS-owned; filenames/paths may become IPC arguments via `ipcufs` → **I6 (DoS)** at most. The Linux exFAT parser is not on this path ([13 §1](13-negative-results.md)) | **DoS only** |
| USB mass storage | mounted by the camera's own stack → exFAT/VFAT parsers, not IPC (and a pre-authored volume is rejected, [13 §2](13-negative-results.md)) | **no** |

Summary: **there is no IPC path from an external interface to kernel code execution.** The IPC layer is a
trusted kernel-to-kernel channel; both ends are vendor code and neither was written to parse hostile
input. The one externally influenced input is the *path string* (I6), and it only buys a crash.

---

## 6. What this means for the project

* The IPC layer is a dead end **for the current goal** (a read primitive). Nothing here reads flash or
  gives arbitrary physical access.
* It is not a dead end for *understanding* the platform: `ipcufs`'s message layout, the 36-byte mailbox and
  the 0x8000 shared domains are the vocabulary you need if you ever get code execution in RTOS or Linux
  and want to talk to the other side.
* If a future firmware enables the `snrtos*` nodes, the `.bss` write in §3 becomes the most exploitable
  bug in this entire repository, because it bypasses the stack protector. That is worth re-checking on any
  new firmware release.

---

## 7. Mitigations

| Issue | Fix |
|---|---|
| I1 (`SENDMSG`) | Bound `len` by `sizeof(data)` (36), not by `data_size`; drop `IPCU_MAX_LEN` or make it `IPCU_MAX_DATA * 4`. |
| I6 | Check `IS_ERR()` on every `dentry_path_raw()` result; cap path length before `strncpy`. |
| I7 | Bound the DMA length by the size of `dio_buf`; return `-EINVAL` for larger requests. |
| I8 | Validate `response_nums` against the array size in the descriptor. |
| I9 | Pass `min(name_len, sizeof(cache->name)-1)` and force NUL termination. |
| I10 | Reorder `kfree` and the last read. |
| I11 | Check the page count against 64 before filling `pa[]`/`len[]`. |
| I12 | Use `u32` for the open count. |

---

## 8. Evidence and gaps

| Claim | Level |
|---|---|
| mailbox payload is 36 bytes, shared domain 0x8000 | `[code-proven]` |
| 24 `snrtos*` nodes exist and are disabled | `[code-proven]` |
| `SENDMSG` allows 2048 into 36 | `[code-proven]` |
| `.bss` half is not canary-protected | `[code-proven]` |
| `ipcufs` is enabled and is the only live channel | `[code-proven]` |
| I6 can be triggered by a deep directory on a card | `[inferred]` |
| `ipcufs` is actually mounted on the SD path in production | **unknown** |

Open questions:

1. Does the production DTS enable any `snrtos*` node?
2. Is `ipcufs` mounted, and on what? (`/mnt/sd`? a second card slot?)
3. Does RTOS convert filenames to UTF-8 such that >516 bytes can reach `filenames[44][516]` (I9)?
4. What does `IFSA_*` message dispatch do on the RTOS side with malformed lengths? (RTOS binary not
   analysed at function level.)
5. The `shared_commem` typo means the node is live despite `status = "disable"` — are there other
   misspelled status values in the product DTS?
