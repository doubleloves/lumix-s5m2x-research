# 14 — What worked: the six assets the project stands on

*Companion to [13 — Negative results](13-negative-results.md). The negative results say where not to go; this
document records what actually worked, with the numbers and the steps, so it can be reproduced and reused.*

## Bottom line

| # | Asset | Evidence | What it unlocks |
|---|---|---|---|
| 1 | Arbitrary plaintext flash write | `[observed]` | placing chosen bytes at a chosen flash address without the AES key |
| 2 | UPD container fully parsed | `[code-proven]` | offline analysis, package building, the write path |
| 3 | PTP capability surface, 151/151 objects | `[observed]` | a machine-readable settings oracle |
| 4 | Wi-Fi `cam.cgi` session and full menu | `[observed]` | remote settings control and the fuzzing surface |
| 5 | RP2040 storage-device emulation | `[observed]` | the camera is a USB host talking to a disk we control |
| 6 | Toolchain built from zero | `[observed]` | reproducible firmware builds without a vendor IDE |

## 1. Arbitrary plaintext flash write

This is the central result of the project: **arbitrary plaintext bytes to an arbitrary flash address**, with
no AES key, no private signing key and no hardware modification. It was verified on hardware in both
directions on 2026-11-30 ([03](03-arbitrary-flash-write.md)).

> **Naming note.** This section calls the policy write and the redirected record "the two primitives" — they
> are the two halves of *one* write mechanism (the update container). Since late 2026-11-30 the project has a
> second, independent write primitive: the config import of [17](17-config-export-import.md). When the
> README says "two write primitives" it means **A = update container, B = config import**, not the two halves
> below.

### The two halves

| # | Primitive | Mechanism | Evidence |
|---|---|---|---|
| **A** | Set the update policy to `1` | service menu `ROM BACKUP → SDALL→DSC(FORCE)` writes EEPROM text back with no cryptographic check; the policy is a little-endian `u16` at `eep_fix + 0x1801A` | re-export shows `0x1801A = 0x0001` `[observed]` |
| **B** | Write N bytes to address X | a UPD record with `flags = 2` (plaintext), `logical` = X, and its SHA-256 recomputed | 64 KiB region became 100 % `0xFF`; restore gave a 0-byte diff `[observed]` |

The mental model that had to be discarded: *"changing firmware requires the AES key"*. The updater decrypts a
component **only when `flags = 3`**; a plaintext component is copied verbatim to the address in its directory
entry, after a SHA-256 that the package author — i.e. we — computes. The outer ECDSA signature is skipped
when the EEPROM policy is `1`. Nothing else needs to be authentic, only consistent: the four version words
and the container CRC32.

### The verified experiment

A package at version `0x0276` carried one modified record: `mbr_dummy_d` (`logical = 0x0ABC0000`, plaintext,
disposable) redirected to `xtk` (`0x094E0000`, 128 KiB, exposed by the camera as `S5M2XX.TXT`, so a backup
exists). The payload was 128 KiB of `0xFF`, its SHA-256 recomputed, the container CRC32 recomputed. After a
normal menu-driven update and a power cycle:

| Metric (64 KiB window) | Before | After |
|---|---:|---:|
| non-zero bytes | 4,783 | 65,536 |
| bytes equal to `0xFF` | 91 | 65,536 (100 %) |
| byte-level difference vs. the original | — | 99.9 % |

**Rollback:** writing the original `S5M2XX.TXT` back through `ROM BACKUP` restored the window **byte for byte
(0 differences)**. The primitive is fully reversible when the target has a vendor-provided text export.

### Limits, stated plainly

* **One-shot policy.** The policy byte survives power cycles but is reset by any firmware update (the update
  writes `eep_fix`). Plan one `ROM BACKUP` per package installation.
* **Write-only.** Nothing in the package format reads flash back. Without a dump of the target you cannot do
  read-modify-write on compiled code; see [12 §5](12-status-and-roadmap.md).
* **Keep-alive regions.** The updater deliberately preserves `eep_ow_a/b`, `eep_adj`, `eep_fix`, `eep_act_a/b`,
  `kizu_data` (confirmed) and probably `history`, `lens_hist`, `fileinfo`, `ninsho_db`, `wifi_info`,
  `menu_save`. Writing to them through a package has no effect.
* **No recovery.** A bad write to the boot path is permanent ([02 §6](02-flash-layout.md)).

## 2. The UPD container is fully parsed

The package format is no longer a black box. For the reference V2.7 package (179,207,168 bytes):

| Field | Value |
|---|---|
| outer header | `0x200` bytes: `UPD\0` magic, `MC8223X`, version `0x0274`, CRC mode 3, payload mode 3 |
| directory | 58 records × 92 bytes at `0x2EC`; the count at `0x2E8` is authoritative |
| components | 43 with `flags = 3` (AES), 15 with `flags = 2` (plaintext), 11 of those with data |
| integrity | CRC32-LE at `+0x40` over `fw[0x200:]`; a SHA-256 per component at `+0x1C` |
| signature | ECDSA P-256 over the outer header, 64 bytes at `0x220`; public key recoverable from `program` |
| address | `logical` at `+0x14` is the **flash destination**, `file_offset` is the position in the package |

Every field is documented in [01](01-firmware-container.md), including the offset bug that cost a week
(`data = 0x200 + file_offset`, not `0x7C00 + logical`). The parser in [`tools/updfmt`](../tools/updfmt/)
implements `info`, `list`, `extract`, `verify` and `pack`; an untouched extract → pack round-trip is
**byte-identical**, and all five container invariants pass on the reference package. `pack --rehash`
recomputes changed records' SHA-256 and the container CRC32.

**What remains:** the plaintext of `program` (44.75 MiB, `flags = 3`). The container declares it, the updater
can decrypt it, but we cannot — that is the AES-key gap of the whole MC8xxx generation, not a container gap.

## 3. PTP capability surface: 151 of 151 objects

The USB PTP channel was mapped completely ([07](07-ptp-capabilities.md)):

* **151 requested object IDs**, 28,230 bytes of `0x9108` responses, parsed to **0 leftover bytes, 0 failures**.
* 31 composite trees, 109 single-value wrappers, 11 empty placeholders; **315 unique group records** and
  **119 unique value records**.
* Objects follow `class | page | slot`; children are always `parent+1 … parent+n`. Every "hidden ID" mined
  from app strings returned `0x2006`: the surface is 151 objects, no more.
* Session: `LumixOpenSession (0x9102) [0x00010001]`; settings read with `0x9402`, written with `0x9403`
  (image settings) or `0x9415`; status family read with `0x9414`; four vendor events on the interrupt pipe.

The map is useful as a **state oracle** (battery, card, free space, focal length) and as machine-readable
enum tables — including the recording-format family that the Wi-Fi menu exposes. It is not a code-execution
path: no length-driven copy into a fixed buffer was observed in the response path.

**What remains:** PTP-level fuzzing (the container is self-describing and cheap to mutate); the `0x06`
recording family still refuses `0x9403`/`0x9415` in every layout tried — the config import is the route that
works ([21](21-config-write-bypass.md)).

## 4. Wi-Fi `cam.cgi`: a real session and the full menu

The LUMIX Sync control channel was reverse-engineered and driven end to end ([08](08-wifi-camcgi.md)):

```
SSDP -> /Lumix/Server0/ddd -> req_acc_g (nonce) -> req_acc_e (hex UDN + hex name)
     -> camera shows "allow" once -> ok,...,<SESSION_ID> -> X-SESSION_ID on every request
```

The menu dictionary is the prize: **1,140 menu items, 1,053 writable, 53 `cmd_type`s**, including formats
the official specification does not list (`mp4ed` with 23 qualities, `avchd`). The channel writes settings
that PTP refuses — recording format and quality are writable here and read-only over USB PTP (the config
import, [21](21-config-write-bypass.md), is the other exception, and unlike this one it needs no pairing).

It also produced a negative result: the same authenticated session was used for **1,560 malformed requests**
(5 modes × 12 types × 26 payloads) with **zero 5xx, zero `err_*`, zero timeouts** and a session that survived
throughout ([13 §3](13-negative-results.md)).

**What remains:** whether `mp4ed`/`avchd` actually record; whether the session ID is a pure bearer token; the
unauthenticated `ddd` document as a target.

## 5. RP2040: impersonating the camera's storage device

This is the tooling result behind the Direct I/O work. The goal was to be the USB disk the camera formats and
records to — the precondition for every host-side trigger in [05](05-direct-io-backdoor.md).

### Target geometry

| Property | Value |
|---|---|
| volume | 232 GB exFAT (as Windows reports it) |
| sector | 512 bytes |
| FAT | `0x8000` |
| cluster heap | `0x10000` |
| root directory | cluster 4 |
| cluster size | 256 KiB |

### The sparse image

A 48 MB capture of a camera-formatted card contains only **22 non-zero sectors**; stored sparsely it fits in
**26 KB**. The LDB region — 4,096 sectors (2 MiB) — is **92.5 % `0xFF`**, with **6.3 % real data (129 KB)**;
the all-`0xFF` runs compress to a bitmap.

### The firmware

| Array | Size | Role |
|---|---|---|
| `img_a` | 33 sectors | literal image of the head of the volume |
| `img_b` | 1 sector | a second one-sector literal |
| `heap_ff` | bitmap | sectors that are entirely `0xFF` |
| `heap_off` | offset table | where each non-uniform sector lives in `heap_data` |
| `heap_data` | 138 KB | packed non-uniform sectors |
| **total** | **213 KB** | fits the RP2040's 2 MB flash with room to spare |

### Verification

* **Windows 11** mounts the emulated disk as **`E: LUMIX`**, a 232 GB exFAT volume whose directory tree is
  identical to the source card — bytes included, for the sectors the sparse image stores.
* **The camera** formats it, mounts it and records to it. That is the proof that device emulation is complete:
  the production host stack accepts our device as a disk, on the exact USB path where the Direct I/O hook
  lives.

### The 192-sector ceiling

The emulator's write cache holds **192 sectors**. A full camera format plus a recording exceeds it, so the
session's writes cannot be replayed after a power cycle; replay failure is expected and is a RAM budget, not
a protocol error. That ceiling is also why this result is a **launchpad, not a trigger**: the format-first
policy ([13 §2](13-negative-results.md)) means a pre-authored image is rejected, and a descriptor must be
introduced into a page the camera writes back *after* mount.

## 6. Toolchain from scratch

No vendor IDE, no prebuilt SDK on the bench machine; everything was assembled and pinned:

| Component | Version / role |
|---|---|
| CMake | 3.29.6 |
| Ninja | 1.13.2 |
| `arm-none-eabi-gcc` | 13.3.1 |
| pico-sdk | 1.5.1 |
| TinyUSB | bundled with pico-sdk |
| Python | 3.12 (image build and UF2 conversion) |

[`bin2uf2.py`](../tools/pico/bin2uf2.py) (about 2 KB, pure Python) converts a raw `.bin` plus a base address
into a UF2, bypassing `elf2uf2`'s host C++ compiler dependency. The result is reproducible with
`cmake -G Ninja` plus one `ninja` invocation, and the 213 KB firmware is small enough to iterate quickly.

## 7. Why these six and not the others

Every success is one of two things: a **read-only observation** (PTP map, Wi-Fi menu, LDB format), or an
**offline format plus a vendor-sanctioned write path** (UPD parse, flash write, storage emulation). None
required breaking the AES key, the ECDSA signature, KASLR or PAN. That is not a coincidence: the project
advanced by using the camera's own mechanisms correctly, not by defeating its cryptography.

| Asset | Next step |
|---|---|
| flash write | read-modify-write, once a read primitive exists ([03 §6](03-arbitrary-flash-write.md)) |
| UPD parser | build a package for a full-component replacement ([01 §7](01-firmware-container.md)) |
| PTP map | state oracle for experiments; fuzz the binary container |
| `cam.cgi` | settings control; the value surface is fuzzed out ([13 §3](13-negative-results.md)) |
| RP2040 | Direct I/O trigger — the highest-value remaining path ([05](05-direct-io-backdoor.md)) |
| toolchain | rebuild the emulator; no vendor software needed |

## 8. Evidence summary

| Claim | Level |
|---|---|
| arbitrary plaintext flash write, forward and rollback | `[observed]` ([03](03-arbitrary-flash-write.md)) |
| policy byte at `eep_fix + 0x1801A`, one-shot | `[observed]` |
| UPD header / directory / CRC / signature field map | `[code-proven]` ([01](01-firmware-container.md)) |
| extract → pack round-trip is byte-identical | `[observed]` |
| PTP 151/151 objects, 0 leftover bytes | `[observed]` ([07](07-ptp-capabilities.md)) |
| `cam.cgi` session, 1,140 menu items, 1,053 writable | `[observed]` ([08](08-wifi-camcgi.md)) |
| 232 GB exFAT image mounts under Windows with the same tree | `[observed]` |
| the camera formats, mounts and records to the emulated disk | `[observed]` |
| 213 KB sparse firmware from a 48 MB capture | `[observed]` |
| toolchain versions and reproducible build | `[observed]` |

This is the positive half of the ledger. The other half — six directions that looked just as good and died
on reachability — is in [13](13-negative-results.md).
