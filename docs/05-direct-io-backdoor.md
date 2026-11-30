# 05 — The USB host-side "Direct I/O" physical-DMA backdoor

*Found by the full-tree kernel diff ([04](04-kernel-diff.md), item X1). **This is Panasonic's code**, shipped
in their GPL drop; it is not something we wrote. It is compiled into the product kernel by default.*

---

## 1. What it is

`drivers/usb/core/Kconfig:94-99`:

```
config USB_MILBEAUT_DIRECT_IO
	bool "Milbeaut Direct I/O use Physical Address Space"
	default y
```

The product defconfig (`pvc04v_MC8223X_defconfig`) does not set it to `n`, so it is built in. The feature
adds a hook to `usb_hcd_map_urb_for_dma()`: before an URB is handed to the host controller, the kernel
looks at the **first 44 bytes of the first scatter-gather page**. If they look like

```
"@@@@" <hex physical address, up to 16 chars> "####" <hex length, up to 16 chars> "$$$$"
```

it throws away the SG list and points the DMA at the supplied physical address. Both directions become
arbitrary physical memory access:

| Direction | What the kernel does | Attacker gets |
|---|---|---|
| **IN** (device → camera) | device data is DMA'd **to** `transfer_dma` | arbitrary physical **write** |
| **OUT** (camera → device) | data is DMA'd **from** `transfer_dma` | arbitrary physical **read** |

`[code-proven]`

---

## 2. The code

### 2.1 Structure (44 bytes, `hcd.c:1504-1510`)

```c
typedef struct {
	char mark_1[4];     /* "@@@@" */
	char addr[16];      /* physical address, ASCII hex, NUL/space terminated */
	char mark_2[4];     /* "####" */
	char size[16];      /* transfer length, ASCII hex */
	char mark_3[4];     /* "$$$$" */
} ST_PHYS_DATA;

static u64  transfer_dma;             /* file-scope, unlocked */
static u32  transfer_buffer_length;
static s32  remain_buffer_length;
```

A valid descriptor, for target `0x40000000`, length `0x1000`:

```
40 40 40 40  34 30 30 30 30 30 30 30 00 00 00 00   # @@@@ 40000000
00 00 00 00  23 23 23 23  31 30 30 30 00 00 00 00   # .... #### 1000
00 00 00 00  24 24 24 24                             # .... $$$$
```

The `sscanf("%llx")`/`sscanf("%x")` parse stops at the first non-hex byte, so NUL padding after the digits
is fine — the three markers must be exactly where the struct says.

### 2.2 The hook (`hcd.c:1572-1618`, only when `urb->num_sgs != 0`)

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
        /* sum the original SG lengths into request_length, then: */
        urb->sg               = NULL;
        urb->num_sgs          = 0;
        urb->num_mapped_sgs   = 0;
        urb->transfer_flags  |= URB_NO_TRANSFER_DMA_MAP;
        urb->transfer_buffer  = NULL;
        urb->transfer_dma     = transfer_dma;
        urb->transfer_buffer_length = request_length;
        remain_buffer_length -= request_length;
        return ret;
}
```

Five properties matter:

1. It runs **before** `map_urb_for_dma()` returns, i.e. before any DMA.
2. It reads the **page contents**, not a structure the caller passes — so the trigger is *data*, and data
   is usually something the other side controls.
3. `transfer_dma` / `transfer_buffer_length` / `remain_buffer_length` are **file-scope globals** with no
   lock. Once set they persist and are consumed across subsequent URBs until the length is exhausted;
   two concurrent URBs corrupt each other's state.
4. No `virt_addr_valid`, no `access_ok`, no range check, and **no IOMMU** — the product defconfig leaves
   `CONFIG_IOMMU_SUPPORT` unset, so a physical address is simply what the DMA engine gets.
5. The three globals are not reset when `remain_buffer_length` reaches 0, which makes chained/partial
   transfers "work" — and is itself a bug (stale address for a later URB).

### 2.3 The same magic in the block layer (`fs/block_dev.c:201-234`)

A second hook exists for `O_DIRECT` on block devices. It does **not** parse the address; it only detects
the 44-byte descriptor and flips the iterator to WRITE so the pages are pinned, and suppresses dirtying:

```c
if (milbeaut_direct_io_flag)
        iter->type = ((iter->type & ~(READ | WRITE)) | WRITE);
...
if (milbeaut_direct_io_flag) dio->should_dirty = false;
```

This is a **local** path: some process must do `O_DIRECT` I/O with a buffer starting with the magic. We do
not control camera processes, so this is informational — it tells us the vendor intends buffers to be
used as physical descriptors somewhere, and the USB path is the one that takes external input.

---

## 3. Is the redirection actually effective?

Yes, on xHCI. The question is whether the host controller driver uses `urb->transfer_dma` after the hook
nukes the SG list.

* `drivers/usb/host/xhci.c:5042-5046`: `hcd->self.sg_tablesize = ~0;` and
  `hcd->self.no_sg_constraint = 1;` — so `usb_sg_init()` builds **one URB with a SG list**, not one URB
  per entry. `urb->num_sgs > 0` for usb-storage data phases. This is what makes the hook reachable at all.
* `drivers/usb/host/xhci-ring.c:3231-3243`, `2987-2990`: with `sg == NULL` the bulk queue path takes the
  `else` branch and uses `addr = (u64)urb->transfer_dma`, advancing `addr += trb_buff_len` per TRB.
  `transfer_buffer` is never dereferenced on this path, so `NULL` is fine.
* `xhci_check_args()` does not require `transfer_buffer`.

So after the hook, the controller DMAs exactly where the descriptor says. `[code-proven]`

---

## 4. Where the 44 bytes can come from

The hook reads the **target page before the transfer**. That asymmetry decides the strategy:

```
IN  (device -> camera):  page content before DMA = whatever was in that page before
OUT (camera -> device):  page content before DMA = the data the camera is about to send
```

### 4.1 OUT — "the camera writes it back" (most promising)

An OUT URB's source page is a page-cache page holding data the camera is writing. If the camera mounts a
USB disk read-write and updates **metadata** (FAT, exFAT allocation bitmap, directory), that metadata page
came straight from the disk image — which we authored. Put the 44-byte descriptor at the start of a
metadata sector, let the camera modify and write it back, and the check fires.

Practical consequence: the interesting experiment is not "camera reads my file", it is **"camera writes my
FAT / bitmap"**. `[inferred]`

> **Caveat added 2026-11-30:** the camera reformats a pre-authored filesystem, even one copied from its own
> card ([13 §2](13-negative-results.md)). At first mount the metadata page is therefore camera-generated,
> not ours. The descriptor must be introduced *after* mount — a filename, a metadata field we can still
> influence, or a bypass of the format-first policy — or the descriptor must survive the format. The hook
> analysis above is unchanged; the trigger is still unsolved.

### 4.2 IN — page recycling (harder)

For IN, the destination page is freshly allocated by the page allocator (page cache, `alloc_pages`), and the
allocator does not zero pages. So the recipe would be:

1. make the camera read a block containing the descriptor (fills a page cache page),
2. force those pages to be dropped (unmount / replug / memory pressure),
3. make the camera read again, hoping the allocator hands back the same physical pages,
4. the pre-DMA content now contains the descriptor → the device's next data is written to the target
   physical address.

This is a page-spray problem with a large search space. It is plausible but clearly second choice.
`[inferred]`

### 4.3 Not promising

* **USB Ethernet / network packets**: the Ethernet/IP headers occupy the start of the first SG page, so
  the magic cannot be at offset 0.
* **UAS vs usb-storage**: both bottom out in `usb_sg_init()` on xHCI, so both are equally reachable; the
  distinction does not matter.
* **Block layer hook**: needs local control of the I/O buffer.

---

## 5. What we confirmed on hardware

| Step | Result |
|---|---|
| Camera enters USB host mode in SSD-recording mode | **yes** — an RP2040 mass-storage emulator enumerates |
| Camera can *format* the emulated disk | yes |
| Camera can *record* to it | yes |
| Camera accepts a pre-authored filesystem | **no** — it asks to format the device ([13 §2](13-negative-results.md)) |
| Camera rejects a 3 MB FAT12 image | yes (too small / wrong geometry) |
| Trigger achieved | **no** — not yet |

The host-mode confirmation is the important part: the precondition "camera is a USB host talking to a
device we control" is satisfied in production firmware, without service mode or special hardware.
`[observed]`

---

## 6. Why this is the highest-value path

```
No AES key.  No private key.  No policy byte.  No flash write.
Failure mode: kernel oops / camera reboot — RAM only, nothing persistent.
Success mode: arbitrary physical read -> dump `program` from DRAM
              -> recover the five-round AES key
              -> decrypt everything, including the components we cannot read today.
```

It is the only path we know of that yields a **read** primitive, and a read primitive is the whole game:
with it, the write primitive from [03](03-arbitrary-flash-write.md) becomes read-modify-write on compiled
code, and every other research direction becomes a solved problem.

---

## 7. Risk

| Risk | Assessment | Recovery |
|---|---|---|
| DMA lands on the wrong physical page | kernel oops, camera resets | power-cycle |
| Bad data written into RAM | volatile; gone on reset | power-cycle |
| Flash damaged | **no** — this path touches DRAM only, never the flash driver | — |
| Brick | **very low** | — |

Because the whole mechanism lives in RAM, it is *unusually* safe to experiment with, as long as the
descriptor's target is a DRAM address and not an MMIO register. Writing to an MMIO physical address is how
you turn a recoverable crash into a dead board — always sanity-check the target range.

---

## 8. Countermeasures

* Delete the `hcd.c` hunk and the Kconfig symbol. There is no upstream equivalent; `git log` on
  `drivers/usb/core/hcd.c` ends at 4.19.124.
* If the feature must stay (factory use), gate it on a build-time debug flag that is *off* in production,
  and add `virt_addr_valid`-style checks plus a locking scheme for the three globals.
* The block-layer hook should be removed too; it is an informational leak and a latent local hazard.

---

## 9. Open questions

1. Does the product `zImage` actually contain the `hcd.c` hunk? The OSS drop says yes by default; a
   firmware dump would settle it. (Every other X1 property is confirmed in source.)
2. Which host driver is used for mass storage on the S5M2X — `usb-storage` or `uas`? Both are reachable, but
   the SG layout (and therefore how many pages the descriptor can sit on) differs.
3. Does the camera do metadata write-back on a mounted USB disk within a test session, or only at unmount?
4. Are there other data-driven URB sources with attacker-controlled offset 0 — e.g. MTP object headers,
   firmware-update blobs over USB?
5. The three globals are unlocked. Could a deliberate two-URB race be used to make the second URB use a
   stale address — i.e. is the race itself a second primitive?
