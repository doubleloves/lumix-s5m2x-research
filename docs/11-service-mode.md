# 11 — Service mode and `pvc_mass_storage`

*What the factory service mode actually is, why the USB personality it exposes (`04DA:2370`) is not the
`pvc_mass_storage` gadget (`04DA:2834`), and what the mode is good for.*

---

## 1. Entering service mode

```
Power off.  Mode dial: P.  Drive mode: single shot.
Hold PLAY + AF-ON, then power on.
```

The camera boots into a service menu with an extra page at the end of the setup menu containing
**ROM BACKUP**. The USB descriptor changes from the retail PTP personality (`04DA:2382`) to
**`04DA:2370`**. `[observed]`

What the page offers:

| Item | Effect |
|---|---|
| `DSC→SD` | export the five EEPROM regions as text files on the card |
| `SDALL→DSC(ID CHECK)` | import all five with a consistency check |
| `SDALL→DSC(FORCE)` | import all five without it |
| `SDUSER→DSC(FORCE)` | import the user area only |

This menu is the entry point for the policy write in [03](03-arbitrary-flash-write.md). It is also the only
documented-by-behaviour path that writes EEPROM without a cryptographic check.

---

## 2. `0x2370` is not `pvc_mass_storage`

An early hypothesis was that service mode exposes the vendor's mass-storage gadget, which would give a
host direct SCSI control over a DMA path. The descriptors say no.

### 2.1 Descriptor arithmetic

The configuration descriptor captured in service mode is **57 bytes**:

```
9  config
9  interface
3 × (7 endpoint + 6 SuperSpeed companion) = 39
----
57
```

Three endpoints, each with an SS companion (`bcdUSB = 0x0320`, bulk `wMaxPacketSize = 1024`): a
composite/configfs gadget running at SuperSpeed. `pvc_mass_storage` is a **two-endpoint** bulk-only
mass-storage function, so its configuration descriptor would be 44 bytes at SuperSpeed (or 32 at high
speed). The two cannot be confused. `[observed]` + `[code-proven]` for the pvc descriptor

### 2.2 `0x2834` is only an `idProduct`

```c
/* pvc_mass_storage.c:88-97 */
#define DEVICE_VENDOR_NUM   0x04DA
#define DEVICE_PRODUCT_NUM  0x2834   /* K519(仮) */
```

`0x2834` appears nowhere else in the kernel tree, and neither `0x2370` nor the retail PID `0x2382` appears
as a USB ID anywhere in it — the service-mode PID is set by user space (configfs `idProduct` attribute or a
module parameter), which is consistent with the composite-gadget conclusion. `[code-proven]`

A local daemon can change `pvc_mass_storage`'s VID/PID/revision at runtime (`SET_DEV_DATA`,
`SET_PRODUCT_ID` in the p2 variant), but **not** the interface class or endpoint count — so even a
PID rewrite cannot make it look like `0x2370`.

---

## 3. What `pvc_mass_storage` actually is

| Property | Value |
|---|---|
| Module | `g_pvc_mass_storage.ko` (and `_p2` variant) |
| Type | **legacy gadget driver**, not a composite function — it calls `usb_gadget_probe_driver()` directly |
| Character device | `g_ms`, major **232** (p2: 233), created by bare `cdev_add` — **no `/dev` node**, needs `mknod` |
| File ops | `open`, `release`, `unlocked_ioctl`, `poll` — **no read/write** |
| Endpoints | 2, bulk only, FS 64 / HS 512 / SS 1024 |
| Descriptor | `bInterfaceClass = 0x08` (mass storage), subclass `0x06` (SCSI), protocol `0x50` (BOT) |
| State machine | `POW_ON` at load → `INIT` only via `SET_STATE(1)` → `CBW_READY` on `SET_CONFIGURATION` |

### 3.1 The state machine makes it dead without a daemon

```c
/* pvc_mass_storage.c:949-952, handling SET_CONFIGURATION */
if (CurrentState == POW_ON) return -EFAULT;      /* host configuration refused */
...
/* :2612-2617 — the only POW_ON -> INIT transition */
} else if (arg == PVCUSB_ENABLE_USB_MODE) { CurrentState = INIT; }
```

So:

1. `insmod` grabs the UDC and the camera enumerates as `04DA:2834`;
2. the host's `SET_CONFIGURATION(1)` returns `-EFAULT` because the gadget is still `POW_ON`;
3. endpoints never enable, no data path exists;
4. only a local daemon that `open()`s `/dev/g_ms` and calls `SET_STATE(1)` moves it to `INIT`;
5. `SET_STATE(0)` unregisters the driver and the re-probe is `#if 0`-ed out — disable is one-way.

**Without the closed-source daemon, a host cannot get a single SCSI byte through.** `[code-proven]`

### 3.2 Where the DMA addresses come from

```c
/* :2319-2320 (IN) and :2537-2545 (OUT) */
req = alloc_ep_req(StoreDev->in_ep,  StoreSetData.TransferLength,
                   (void *)StoreSetData.TransferAddress);
...
/* :634-667 */
req->length = length;
if (buf_adr) req->buf = buf_adr;        /* no virt_addr_valid, no length cap, no access_ok */
```

`TransferAddress` and `TransferLength` arrive through `/dev/g_ms` ioctls — i.e. from **local user space**,
not from the USB host. The host controls the CBW (31 bytes), the data payload, and the
`dCBWDataTransferLength` field, but the kernel never turns those into a DMA address or length. The
plausible "host → arbitrary DMA" bridge requires the daemon to forward host-supplied values into
`TransferAddress`, and there is no evidence it does: the same tree's `scullp` (major **231**, bare
`cdev_add`, no `capable()`) exists precisely to hand kernel addresses to that daemon, and it already
provides arbitrary physical read/write — so `pvc_mass_storage` adds no privilege boundary that `scullp`
does not.

Conclusion: `pvc_mass_storage` is a **local root primitive** (arbitrary kernel VA DMA) and gives a USB host
nothing. `[code-proven]` for the data flow, `[inferred]` for the daemon's behaviour (binary not available).

### 3.3 Related bugs in the same driver

| Bug | Location | Effect |
|---|---|---|
| UAF on rebind: `ms_unbind()` frees `struct ms_dev` but never clears the global `StoreDev` | `:2034-2048`, `:2113` | subsequent ioctl does `spin_lock_irqsave(&StoreDev->lock)` on freed memory |
| Negative length: `int32_t len` only clamped at the top | `:2648-2674` | `copy_from_user(..., (size_t)len)` with `len = -1` → 16 EB copy into a 16-byte static array |
| Sleep in atomic: `copy_from_user`/`kzalloc(GFP_KERNEL)` under `spin_lock_irqsave` | `:2450`, `:2475`, `:2524` | `BUG: scheduling while atomic`, host-triggerable via Bulk-Only Reset |
| Null endpoint race: `ms_disconnect` zeroes `in_ep`/`out_ep` outside the lock | `:915-934` vs `:2545` | oops on unplug during a transfer |

None of these change the verdict: they need the module loaded and the daemon present.

---

## 4. What service mode is actually good for

| Use | Value | Risk |
|---|---|---|
| **ROM BACKUP** (export/import EEPROM) | the policy byte; backing up calibration before experiments | medium: writing a malformed export can corrupt settings |
| **Read-only enumeration** of the `0x2370` gadget | confirms the composite/configfs stack, endpoints, strings | none |
| Diagnosing the body (error counters, sensor data) | the menu exposes service counters | none |
| IDE/SD/board tests | not explored | — |

It is **not** a path to code execution, and it is not a recovery mode: there is no "restore firmware" item,
and if you corrupt the boot path the service menu will not load either.

---

## 5. Field notes

* The mode is time-limited: after a few minutes of inactivity the camera reboots into retail mode. Do the
  EEPROM operation promptly.
* The card must be FAT/exFAT-formatted by the camera; a PC-formatted card may not be seen by ROM BACKUP.
* The five `.TXT` files are recreated on every `DSC→SD`. If you forget to back them up before editing, do
  another export — the camera's copy is not destroyed by an import until you write to it.
* `ID CHECK` rejects edits that `FORCE` accepts. If an import silently does nothing, that is the reason.
* The camera clock runs a couple of minutes ahead of a PC; use file *content*, not timestamps, to decide
  whether an export is fresh.

`[observed]`

---

## 6. Evidence and gaps

| Claim | Level |
|---|---|
| service mode entry combination and ROM BACKUP items | `[observed]` |
| service USB PID is `0x2370`, config descriptor 57 bytes, `bcdUSB 0x0320`, bulk 1024 | `[observed]` |
| `0x2370` / `0x2382` are not USB IDs in the kernel tree | `[code-proven]` |
| `pvc_mass_storage` PID is `0x2834`, 2 endpoints, legacy gadget | `[code-proven]` |
| `pvc_mass_storage` needs a local daemon to reach `INIT` | `[code-proven]` |
| DMA address comes from ioctl, not from the host | `[code-proven]` |
| `scullp` (major 231, no `capable()`) already covers the local physical R/W primitive | `[code-proven]` |
| the daemon exists in the retail rootfs | **unknown** |

Open questions:

1. Which binary opens `/dev/g_ms`? (Not in the GPL drop; needs the rootfs.)
2. Are `scullp`, `uhadev`, `g_ms` loaded at all on a retail body? All are `=m`.
3. What is the `0x2370` gadget's function composition — MTP? Vendor bulk? It enumerates three endpoints;
   a host-side capture of the interface strings would answer it.
4. Does service mode disable the ECDSA check globally, or only through the policy byte? (Evidence so far:
   only the policy byte matters.)
