# 13 — Negative results: six paths that are dead

*Companion to [14 — What worked](14-what-worked.md). Everything below was checked on 2026-11-30 (second
half) against firmware V2.7 — on the body where a probe was possible, in the shipping tree otherwise. Each
direction looked plausible on paper and failed; a well-tested "no" saves the next researcher the weeks we
spent learning it.*

## Bottom line

| # | Direction | What we expected | What happened | Verdict |
|---|---|---|---|---|
| 1 | SD-card exFAT overflow | 7.6 KB kernel stack write on card insert | the camera parses the card in ThreadX; the Linux driver never runs | **unreachable** |
| 2 | USB-stick exFAT | same parser, different mount owner | the camera refuses a pre-authored filesystem and formats the device | **delivery blocked** |
| 3 | Wi-Fi `cam.cgi` fuzzing | crash or error oracle in a hand-written HTTP server | 1,560 requests, zero 5xx, zero `err_*`, zero timeouts | **no fault found** |
| 4 | LDB journal `index` | 23-bit index used as a write offset | `index = 8192` wrote nothing out of range; replay works but is bounded | **bounded** |
| 5 | Linux↔RTOS IPC | real bugs reachable from PTP / USB / Wi-Fi / SD | real bugs, all behind disabled nodes or local-only paths | **no external door** |
| 6 | Service mode / `pvc_mass_storage` | host SCSI → arbitrary DMA | the descriptor is a 3-endpoint SuperSpeed composite, not the 2-endpoint gadget | **dead device** |

## 1. SD card: the exFAT bug is real, the parser is not Linux

### Hypothesis

[06](06-exfat-vulnerability.md) proves that staging exFAT 1.3.0 has a fully controlled **7,592-byte stack
write** (7,076 bytes past a 516-byte buffer) on the first `readdir()` of a crafted directory. If the retail
kernel mounts the card with this driver, a physical card is a code-execution candidate.

### How we tested

Both images used the **camera's own exFAT geometry** ([14 §5](14-what-worked.md): FAT at `0x8000`, heap at
`0x10000`, root cluster 4, 256 KiB clusters), so a rejection could not be blamed on a bad volume.

**Experiment A — the bomb.** The root directory of a card the camera had formatted itself was replaced with
one crafted entry set: **1 FILE + 1 STREAM + 253 NAME**, `num_ext = 254`, exactly as
[`tools/exfat/mkpoc.py`](../tools/exfat/mkpoc.py) builds it. The offline verifier reports 253 iterations and
the last byte at offset 7,591, **7,076 bytes past `uni_name`**.

**Experiment B — the latency probe.** The root directory's upcase entry `size` was set to **0**. The staging
driver computes `((0 - 1) >> 9) + 1 = 8,388,608` sectors and reads ~4 GiB at mount (CVE-2026-93828,
[06 §4](06-exfat-vulnerability.md)). If Linux mounts the card, the camera stalls for one to two minutes.

### Result

* **A:** the camera booted normally, read the card, and never reset or froze. `[observed]`
* **B:** boot latency was indistinguishable from the baseline — but the camera displayed **`1 full`**, so it
  had consumed the modified field. `[observed]`

### Why the SD path is dead

Experiment B is the proof: the field was read (the display changed), but the 4 GiB read did not happen — so
the parser was not Linux. The corroborating code is unambiguous:

* `arch/arm64/boot/dts/socionext/pvc04v-MC8223X.dtsi` (the board DTS/DTSI pair) instantiates
  `socionext,ipcufs-rtos`; `fs/ipcufs.c` is a remote-filesystem proxy in which RTOS is the filesystem server
  and Linux holds fake inodes.
* The LDB media database is parsed by the ThreadX module `postboot3` — the plaintext component extracted as
  `07_postboot3.bin` contains the `ldb_*` strings and the `StcContents*` symbols ([09](09-mediadb-format.md)).

So the SD slot is a **RTOS-owned filesystem**: the Linux driver is compiled in but not on the card path, so
the 7,592-byte overflow has no caller we can reach. It would reopen with a Linux-mounted `mmcblk0`, a second
slot wired to Linux (SD1/SD2 are commented out, [06 §5.1](06-exfat-vulnerability.md)), or RTOS code execution.

**Lesson: "which OS parses my bytes?" is the first question, not the last.** We proved the bug offline before
the mount owner; the one-card, one-boot latency probe should have come first.

## 2. USB exFAT: the camera formats first

### Hypothesis

If the SD slot is RTOS-owned, the fallback is the USB host path: the camera mounts a USB stick as a block
device with the same exFAT driver ([06 §5.3](06-exfat-vulnerability.md)). A crafted filesystem on the stick
would then reach the parser.

### How we tested

1. Captured a **48 MB** image of a camera-formatted card (232 GB exFAT, FAT at `0x8000`, cluster heap at
   `0x10000`, root directory cluster 4, 256 KiB clusters) and compressed it to **26 KB**: only **22 sectors**
   are non-zero.
2. Served it from an RP2040 USB mass-storage device (BOT, 512-byte sectors), the emulator of
   [14 §5](14-what-worked.md); on Windows 11 it mounts as **`E: LUMIX`**, a **232 GB exFAT** volume, with a
   directory tree identical to the source card — ruling out "our image is malformed".
3. Connected it to the camera in USB-SSD mode, first with the camera's own image, then with a variant prepared
   for the exFAT bug.

### Result

In both cases the camera displayed a **`USB-SSD error`** and asked to **format this card**; it never mounted
the prepared filesystem. The format writes landed in the emulator's **192-sector RAM cache**, lost on a power
cycle. A later *emulator* revision could carry the camera through format → mount → record
([14 §5](14-what-worked.md)), but the mounted filesystem was the one the camera had just created, not ours.

### Why it is dead, and the lesson

The admission policy is **format first**: the camera does not accept a pre-existing filesystem, not even a
byte-for-byte copy of its own card. The rejection is at the policy layer, not the parser — Windows mounting
the same image proves the filesystem is valid. Since the exFAT bug lives in *directory entries of a mounted
volume*, and the camera destroys or recreates those entries before mounting, the attacker-controlled bytes
never reach the parser. The RAM-cache limit compounds it: a format cannot persist across a power cycle, so
even an accepted state cannot be replayed.

It would reopen if the camera's own format writes could be persisted (or the acceptance marker discovered)
and replayed, so the device presents "camera-formatted" media without a new format `[inferred]`; or through a
camera operation that writes back a sector whose first 44 bytes we can influence **after** mount — the Direct
I/O question in [05 §4.1](05-direct-io-backdoor.md), not an exFAT question.

**Lesson: reachability has two gates — "will the OS parse my container?" and "will it accept my container at
all?"** A format-first policy destroys precisely the bytes the bug needs.

## 3. Wi-Fi `cam.cgi`: 1,560 malformed requests, zero faults

### Hypothesis

`cam.cgi` is a hand-written C HTTP server with a string grammar (`mode=`, `type=`, `value=`, `value2=`) and a
large settings surface. A malformed parameter could reach a parser, overflow a fixed buffer, or at least
produce a distinguishable error revealing internal state ([08 §8](08-wifi-camcgi.md)).

### How we tested

A real session over the camera's hotspot (`192.168.54.1`): `SSDP` → `/Lumix/Server0/ddd` → `req_acc_g`
(nonce) → `req_acc_e` (hex UDN + name) → `X-SESSION_ID` → `getstate` keepalive. Then **5 modes** (`getinfo`,
`getsetting`, `getstate`, `camcmd`, `accctrl`) × **12 types** × **26 payloads** = **1,560 requests**. Payloads:
over-long (1K/4K/16K), format strings (`%s %n %x %p`), NUL/control bytes, invalid UTF-8, CRLF, duplicate
params, `../`, repeated `%`/`/`/`.`, numeric edges (`-1`, `0xFFFFFFFF`, 2^63). Every 100 requests:
`getstate`; a lost session would be re-handshaked and logged.

### Result

| Outcome | Count | Meaning |
|---|---:|---|
| `ok` | **1,200** | request accepted or value silently ignored |
| HTTP **431** | **120** | Request Header Fields Too Large — over-long request line |
| HTTP **400** | **240** | Bad Request — NUL / control bytes in the request line |
| `err_*` response | **0** | no protocol-level error |
| HTTP **5xx** | **0** | no server fault |
| timeout / hang / reset | **0** | no availability impact |
| session lost | **0** | every keepalive succeeded |

The split is exact: `20 × 60 = 1,200`, `2 × 60 = 120`, `4 × 60 = 240`. The outcome depends on the **payload
class**, not the mode/type pair — what a front-end validator, not a per-handler parser, produces. `[inferred]` from the counts; `[observed]` for the totals.

### Why it is dead, and the lesson

The HTTP layer rejects illegal octets and over-long request lines **before** `cam.cgi` dispatch; everything
that passes is either a recognized `mode`/`type` combination or a value the handler silently ignores. No
handler produced a 5xx, an error string, a truncated response or a session reset: there is no crash oracle.
A clean fuzz result is a result — the handshake was real, the matrix covered length, encoding, structure and
numeric edges, and every outcome was recorded. **The next target should be the binary protocols (PTP
containers) and the unauthenticated `ddd` document**, not more `cam.cgi` values; and `ok` is not an oracle —
the camera returns it for values it discards ([08 §6](08-wifi-camcgi.md)).

## 4. LDB journal `index`: the replay is real, the bound is checked

### Hypothesis

The LDB block header encodes a 23-bit `index` in bits 4–26 ([09 §2](09-mediadb-format.md)). If journal replay
uses that index as a write destination without a range check, an edited `.B00` block can write 8 KiB to an
arbitrary offset in `.D00` — or past it.

### How we tested

**Step 1 — prove replay exists.** After a normal boot, `.B00` block 1 (state `0x8`, the superblock snapshot)
had been consumed and marked as a free slot (`u32 = 0x50`), and `.D00` block 0's counter at `+4` had
incremented by 1 — a journal replay that commits and frees its slot. `[observed]`

**Step 2 — the out-of-range index.** We edited `CONTENTS.B00` block 3's header from `u32 = 0x0000002D`
(index 2, state `0xD`) to `u32 = 0x0002000D` (**index 8192**, state `0xD`). If replay wrote back by index, it
would target `.D00` offset `8192 × 8192 = 67,108,864` (**64 MiB**), while the file is **58 blocks = 475,136
bytes**. We booted, then compared file sizes, headers and the other LDB files.

### Result

* The camera booted normally; `CONTENTS.D00` was still **58 blocks / 475,136 bytes** — it had not grown.
* Our block 3 was marked as a free slot (`0x50`), i.e. replay consumed it; every other file size was
  unchanged and no database corruption was visible. `[observed]`

### Why it is dead, and the lesson

The index never becomes a raw offset. Either replay validates `index < block_count`, or the write goes
through a file API that refuses an offset past EOF and the error is safely ignored. Both produce the same
result: **no out-of-range write, no memory corruption**. Because block 3 was consumed, this is a bound, not a
"journal disabled" result. **Caveat:** we did not diff `.D00` block 3 after the boot, so "index ignored,
physical slot used" cannot be excluded from size data alone; what *is* excluded is the out-of-range write.

**Lesson: the consumer matters.** An index passed to a **file API** is bounded by the filesystem; one used
as a **pointer or block-device offset** is not — [09](09-mediadb-format.md) predicted the right bug shape but
the wrong consumer. Next LDB fields: the `u16` at block `+4` and `FILEINFO.TBL`.

## 5. Linux↔RTOS IPC: real bugs, no external door

### Hypothesis

The IPCU layer has memory-safety bugs (a 2 KB mailbox overflow, `ipcufs` path/DMA bugs). If any external
interface can deliver data into it, one could be the kernel primitive.

### What we audited, and what is real

`drivers/sniipcu/`, `drivers/dm/`, `drivers/snidsp/`, `fs/ipcufs.c`, `drivers/block/ipcu.c` — the full IPC
surface ([10](10-ipc-surface.md)). The bugs are real `[code-proven]`:

* `pSNI_IPCU[3][8]` mailbox structs: `data_size = 2048` against a 36-byte hardware payload — a ~2,012-byte
  global `.bss` overflow (no canary) plus a stack overflow, repeatable, a write-what-where *if* you can call
  the ioctl.
* `ipcufs`: unchecked `dentry_path_raw()` (`ERR_PTR` deref on paths >519 bytes), a 4 MiB `dio_buf` against a
  user size, an unbounded `response_nums` index.

### Why none of it is reachable

| Gate | Fact |
|---|---|
| Device nodes | all **24** `/dev/snrtos{unit}_{mb}` nodes and `dsp_ipcu_*` are `status = "disabled"` in the board DTS |
| Block path | `CONFIG_IPCU_VBLK` is **absent**; there is no `/dev/ipcublk` |
| Live path | only `ipcufs`, a pseudo-filesystem with no public device node; it needs a local process with the fs mounted |
| PTP / MTP | the kernel side is FunctionFS + `f_mtp` into user space; it does not enter IPCU |
| Wi-Fi | the network stack has no kernel intersection with IPCU |
| SD card | RTOS owns the filesystem; if `ipcufs` is mounted, only a path string reaches it (I6, a DoS at most) |

The bug that bypasses the stack protector needs an ioctl on `/dev/snrtos*`; with the node disabled, only a
local root process can create it — and a local root process does not need the bug. **Lesson: count reachable
bugs, not bugs.** A `.bss` overflow behind a disabled device node is worth less than a missing bounds check
on a path an external parser walks.

## 6. Service mode / `pvc_mass_storage`: dead at the descriptor level

### Hypothesis

The service-mode USB personality (`04DA:2370`) might be Panasonic's `pvc_mass_storage` gadget. That gadget
takes a raw `TransferAddress` / `TransferLength` for DMA, so a host with SCSI control might reach arbitrary
DMA.

### How we tested

Captured the `04DA:2370` descriptor; compared it with `pvc_mass_storage.c`; scanned the tree for
`0x2370`/`0x2382`; traced `TransferAddress`.

### Result — three independent kills

**Descriptor arithmetic.** The service-mode config descriptor is **57 bytes**: 9 config + 9 interface + 3 ×
(7 endpoint + 6 SuperSpeed companion), with `bcdUSB = 0x0320` and bulk `wMaxPacketSize = 1024` — a
three-endpoint **SuperSpeed configfs/composite** gadget. `pvc_mass_storage` is a fixed **two-endpoint**
bulk-only function (`0x08/0x06/0x50`); at SuperSpeed its descriptor would be **44 bytes**. The two cannot be
the same function. `[observed]` + `[code-proven]`

**The PID is a constant, not a clue.** `0x2834` appears only as the hard-coded `idProduct` at
`pvc_mass_storage.c:94` (comment `K519(仮)`); a full-tree scan for `0x2370` and `0x2382` as USB IDs returns
**zero hits** — they are set from user space (configfs). `[code-proven]`

**The daemon gate.** Even if loaded, `CurrentState` stays `POW_ON` until a local daemon opens `/dev/g_ms` and
issues `SET_STATE(1)`; while `POW_ON`, `ms_set_config()` returns `-EFAULT`, so the host cannot complete
`SET_CONFIGURATION`, let alone a SCSI command ([11 §3.1](11-service-mode.md)). `[code-proven]`

**The address provenance.** `TransferAddress`/`TransferLength` arrive through `/dev/g_ms` ioctls (`SET_DATA`,
`COMMAND_STATUS`) from **local user space**; the host controls the 31-byte CBW, data and
`dCBWDataTransferLength`, but the kernel never turns those into a DMA address. The "any-kernel DMA" is a local
root primitive, fully covered by `/dev/scullp` (major **231**, bare `cdev_add`, no `capable()`), which does
arbitrary physical read/write via its own ioctls ([04 §5](04-kernel-diff.md)). `[code-proven]`

### Lesson

A USB PID is not an identity. Parse the descriptors, count the endpoints, check `bcdUSB` before building a
theory, and ask where the dangerous field is written from: here, the address comes from the other side of the
trust boundary. The negative value is that `0x2370` is a composite gadget, so service mode gives a host no
vendor mass-storage path — the last "factory mode is the attack mode" theory in [11](11-service-mode.md) is
closed.

## 7. What the six have in common

| Gate | Directions it killed |
|---|---|
| **OS ownership** — RTOS parses the card, not Linux | 1 (SD exFAT), 5 (IPC on the card path) |
| **Admission policy** — format first, table lookup, session auth | 2 (USB exFAT), 3 (`cam.cgi` front end) |
| **Configuration** — disabled nodes, absent module, missing daemon | 5 (IPC), 6 (`pvc_mass_storage`) |
| **Bounds in the consumer** — file API, not pointer | 4 (LDB index) |

Every direction had a genuine bug or code path; every one failed on **reachability**, not on the quality of
the bug. That is the day's most useful finding:

> On this product, the distance between "a vulnerability exists" and "a vulnerability is reachable" is
> measured in operating systems, admission policies and device-tree `status` strings — not in exploit
> mitigations.

**Write the reachability sentence first:** "an external actor controls bytes X at point Y, which enter
function Z" — if it needs two "if"s, the path is not a path yet. **Prefer the cheapest decisive probe:**
experiment B settled the SD question the PoC could not; the fuzz matrix settled the HTTP question.

## 8. Evidence summary

| Claim | Level |
|---|---|
| staging exFAT overflow is 7,076 bytes past a 516-byte buffer; experiments A and B produced no crash and no latency, but the camera read the field | `[code-proven]` + `[observed]` ([06](06-exfat-vulnerability.md)) |
| the SD card is parsed by ThreadX, not by the Linux exFAT driver | `[observed]` + `[code-proven]` (DTS, `ipcufs`, `postboot3`) |
| the emulated 232 GB exFAT image mounts under Windows with the same tree; the camera refuses it, asks to format, and the format dies with the RAM cache | `[observed]` |
| 1,560 `cam.cgi` requests: 1,200 ok / 120 × 431 / 240 × 400, zero 5xx / `err_*` / timeouts | `[observed]` |
| journal replay consumes `.B00` block 1 and frees it; `index = 8192` writes nothing out of range | `[observed]` |
| the IPC overflow and `ipcufs` bugs are real, but all 24 `snrtos*` nodes are disabled and `CONFIG_IPCU_VBLK` is absent | `[code-proven]` ([10](10-ipc-surface.md)) |
| the `04DA:2370` descriptor is 57 bytes / 3 endpoints / SuperSpeed; `pvc_mass_storage` is 2 endpoints, PID `0x2834`, and `0x2370`/`0x2382` are absent from the tree | `[observed]` + `[code-proven]` ([11](11-service-mode.md)) |

**What could overturn any of this:** a production DTS that differs from the GPL drop; a firmware update that
changes the mount owner or USB policy; a hidden configuration command; RTOS code execution. None was observed
on V2.7.

*Next: [14 — What worked](14-what-worked.md) and [12 — Status and roadmap](12-status-and-roadmap.md).*
