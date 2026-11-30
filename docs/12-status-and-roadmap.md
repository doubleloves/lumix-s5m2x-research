# 12 — Status, gaps and roadmap

*Ledger as of 2026-11-30 (evening), firmware V2.7. This revision replaces the morning version: six candidate
paths moved from "open" to **excluded** today ([13](13-negative-results.md)), and the write primitive was
verified in both directions ([14 §1](14-what-worked.md)).*

## 1. Where we are

| Level | Definition | DC-S5 (MC801) | DC-S1M2 (MC8243) | DC-S5M2 (MC8223) | **DC-S5M2X (MC8223X)** |
|---|---|---|---|---|---|
| L0 | unpack the container | ✅ | ✅ | ✅ | **✅** |
| L1 | arbitrary flash write | ✅ | ❌ | ❌ | **✅ ← we are here** |
| L2 | execute custom code | ✅ (Luminol) | ❌ | ❌ | ❌ |
| L3 | read arbitrary memory | ✅ | ❌ | ❌ | ❌ |
| L4 | fully decrypt the firmware | ✅ | ❌ | ❌ | ❌ |

The S5 reaches L4 because its five-round AES key sits in **plaintext inside its own `program`**. The
MC8xxx generation does not: **469 EEPROM candidates** were tested against the encrypted components with zero
hits, and the S5 key fails on **157 MC8xxx components**. That is why every MC8xxx project, including this
one, stalls at "cannot decrypt `program`".

Our L1 is not a substitute for L4. We can **write** arbitrary plaintext to an arbitrary flash address, but we
cannot read it back and we do not know what executes. The gap from L1 to L2 is therefore not "can we write" —
it is **"what do we write"**, and that question needs a read primitive.

## 2. Verified

### A. Container and static analysis

| Item | State | Evidence |
|---|---|---|
| UPD header, 92-byte directory, CRC32, signature fields | ✅ complete | [01](01-firmware-container.md) |
| Component inventory: 58 records, 43 encrypted / 15 plaintext (11 with data) | ✅ complete | [01 §5](01-firmware-container.md) |
| ECDSA P-256 public key recovery (S5M2X / S5M2) | ✅ done, not published | [01 §3](01-firmware-container.md) |
| Flash map (`logical` = flash offset), 0x0–0x0ABE0000 | ✅ complete for the package-defined region | [02](02-flash-layout.md) |
| Full-tree kernel diff vs. vanilla 4.19 | ✅ 273 added / 236 modified / 11 deleted | [04](04-kernel-diff.md) |
| LDB media-database format: 8 KiB blocks, 23-bit index, 201-block journals | ✅ format mapped | [09](09-mediadb-format.md) |
| Plaintext `postboot3` (ThreadX module) analysed | ◐ partial — LDB parser located | [09 §5](09-mediadb-format.md) |

### B. Write capability

| Item | State | Evidence |
|---|---|---|
| Policy byte → `1` (`eep_fix + 0x1801A`) | ✅ via `SDALL→DSC(FORCE)` | [03 §3](03-arbitrary-flash-write.md) |
| Arbitrary address + arbitrary plaintext | ✅ forward and rollback tested | [03 §4](03-arbitrary-flash-write.md) |
| Custom UPD build and installation | ✅ `pack --rehash`, round-trip byte-identical | [01 §7](01-firmware-container.md) |
| One-shot lifetime of the policy | ✅ reset by any firmware update | [03 §3.4](03-arbitrary-flash-write.md) |
| Recovery if the boot path is damaged | ❌ **none** | [02 §6](02-flash-layout.md) |

### C. Observation surfaces

| Item | State | Evidence |
|---|---|---|
| PTP capability map | ✅ 151 / 151 objects, 0 leftover bytes | [07](07-ptp-capabilities.md) |
| Wi-Fi `cam.cgi` | ✅ session, 1,140 menu items, 1,053 writable | [08](08-wifi-camcgi.md) |
| Service mode / ROM BACKUP | ✅ export, `ID CHECK`, `FORCE`, policy write | [11](11-service-mode.md) |
| RP2040 storage emulation | ✅ Windows mount, camera format + record | [14 §5](14-what-worked.md) |
| Toolchain and reproducibility | ✅ pinned versions, UF2 from raw `.bin` | [14 §6](14-what-worked.md) |

### D. What "verified" does *not* include

There is **no read primitive**, **no code execution**, **no decryption of `program`**, and **no recovery
path**. A successful write does not imply any of the four.

## 3. Excluded

| When | Direction | Why it is dead | Detail |
|---|---|---|---|
| today | SD-card exFAT overflow | the card is parsed in ThreadX; the Linux driver never runs | [13 §1](13-negative-results.md) |
| today | USB-stick exFAT | the camera refuses pre-authored filesystems and formats first | [13 §2](13-negative-results.md) |
| today | Wi-Fi `cam.cgi` fuzzing | 1,560 requests, zero 5xx / `err_*` / timeouts | [13 §3](13-negative-results.md) |
| today | LDB journal `index` | replay is real but the index is bounded (or the write is refused) | [13 §4](13-negative-results.md) |
| today | Linux↔RTOS IPC | real bugs, but all 24 `snrtos*` nodes are disabled and `ipcufs` is local-only | [13 §5](13-negative-results.md) |
| today | service mode / `pvc_mass_storage` | 3-endpoint SuperSpeed composite, not the 2-endpoint gadget; needs a local daemon | [13 §6](13-negative-results.md) |
| earlier | AES key recoverable from public firmware | not present in any MC8xxx image; 469 EEPROM candidates tested | [02 §5](02-flash-layout.md) |
| earlier | using the S5 key on MC8xxx | 157 components tested, 0 hits | [01 §5.2](01-firmware-container.md) |
| earlier | FunctionFS F1/F2 (16-bit `wIndex`) | that code does not exist in this tree; `revmap_intf` takes a `u8` | [04](04-kernel-diff.md) |
| earlier | Bluetooth / BLE | BLE PTP control exists; no memory-corruption surface identified | — |
| earlier | hot shoe / HDMI | no parser reachable from those pins in the GPL tree | — |
| earlier | service mode as recovery / distributor mode | only BOT + ROM BACKUP; three button combos tried | [11 §4](11-service-mode.md) |

## 4. To verify — ranked by value × feasibility

### P1 — Trigger the Direct I/O backdoor (highest value)

**Why:** the only known path to a **read** primitive without touching flash. Failure mode is a reboot; success
would dump DRAM, including the loaded `program` and the AES key schedule.

**What is proven:** the hook is `[code-proven]` and compiled in by default; the camera is a USB host; we can
make it format, mount and record to an emulated disk ([14 §5](14-what-worked.md)).

**What is missing:** the camera reformats a pre-authored filesystem ([13 §2](13-negative-results.md)), so the
44-byte `@@@@…####…$$$$` descriptor cannot simply sit in a disk image. It must be introduced into a page the
camera writes back **after** mount — a filename, a metadata field we can influence, or a way to bypass the
format-first policy.

**Concrete next steps:**

1. Log every LBA the camera writes after mount; identify metadata sectors whose content we can still influence.
2. Put the descriptor at offset 0 of such a sector and watch for a redirected DMA (data from an unexpected
   LBA) or a reset.
3. Start with a target address in known DRAM, never MMIO. Once stable, read a known window and look for the
   `program` header / key schedule.

**Effort:** days to weeks. **Risk:** low (RAM only), provided the address is never an MMIO register.

### P2 — Install our own plaintext component through UPD

**Why:** `flags = 2` plus policy `1` lets us place arbitrary bytes — including ARM32 code — at an arbitrary
flash address, with only a SHA-256 we compute and a CRC32 we fix. In principle the camera can execute code we
supplied without ever knowing the AES key.

**Why it is second:** the write is blind. Replacing a live component needs its original contents (read
primitive) or a target whose behaviour we can replace wholesale. The only clearly safe targets are regions
the camera exports and restores (`xtk`, `kizu_data`), and they are data, not code. Overwriting a `postboot*`
module or `program`'s entry is a **brick risk with no recovery**.

**Next step:** identify a component that is executed but whose full replacement is self-contained; verify the
entry point and calling convention from the plaintext `postboot*` modules before writing anything. Until then
this stays a capability, not an experiment.

**Risk:** **brick**. Do not attempt before P1 succeeds or a verified dump of the target exists.

### P3 — The RTOS side

**Why:** every surviving parser path ends in ThreadX — SD card, LDB, and the media scanner. The RTOS runs on
the same A53 cluster but in a separate address space, so Linux mitigations do not apply. A bug there could be
more valuable than a Linux bug.

**Why it is last:** the RTOS image (`program`, `postboot*`) is encrypted or only partially plaintext; we can
read the plaintext modules' strings and locate functions, but not disassemble the whole system. Without a read
primitive or the AES key, function-level analysis of the LDB parser is not possible.

**Next step:** extract every plaintext LOAD module from the package, map the `ldb_*` and FSAL call graph, and
look for the `.B00` replay routine. If a model of the parser can be built statically, the `u16` at block `+4`
is the next field to test ([09 §6](09-mediadb-format.md)).

### Second tier (small, useful, not program-defining)

| Item | Why | Risk |
|---|---|---|
| LDB block `+4` `u16` and `FILEINFO.TBL` | the record-length field is the remaining parser candidate | card corruption |
| `ipcufs` I6 with a deep directory tree | a path >519 bytes may oops the media scanner (DoS only) | card corruption |
| PTP binary-container fuzzing | self-describing, cheap, never fuzzed | session loss |
| Lens firmware update path | plaintext, no signature, CRC32 only; needs a lens and a logic analyser | hardware |

## 5. The bottleneck, in one sentence

> In the MC8xxx generation the real bottleneck is not **whether we can write** but **what to write**: we can
> already place plaintext at any flash address, but we cannot read the existing contents, so read-modify-write
> is impossible. Every remaining path — Direct I/O, IPC, exFAT, LDB — is chasing the same thing: **a read
> primitive.**

A read primitive would collapse the remaining work:

* read flash → read-modify-write on compiled code → L2;
* read DRAM → dump `program` → recover the AES key schedule → L4;
* read RTOS memory → analyse the SD/LDB parsers → the paths excluded in [13](13-negative-results.md) reopen.

That is why P1 outranks everything else, and why the negative results matter: they tell us which doors are
locked, so the remaining effort goes into the one that is not.

## 6. Timeline (as recorded)

| Date | Milestone |
|---|---|
| 2026-11-23 | container structure, first cross-model comparison |
| 2026-11-29 | PTP channel, Wi-Fi `cam.cgi`, capability tables |
| 2026-11-30 (am) | public-key recovery, service-mode protocol, five-round AES confirmed |
| 2026-11-30 (pm) | GPL kernel diff, exFAT audit, IPC audit, media-database format |
| 2026-11-30 (evening) | **policy write + arbitrary flash write, verified both directions** |
| 2026-11-30 (late) | six paths excluded: SD/USB exFAT, `cam.cgi` fuzzing, LDB index, IPC, service mode |
| next | a read primitive (P1), then read-modify-write or code execution |

## 7. Comparison with public work

| | S5 | S5M2 | S5M2X | S1M2 |
|---|---|---|---|---|
| AES key public | ✅ | ❌ | ❌ | ❌ |
| `program` decrypted | ✅ | ❌ | ❌ | ❌ |
| Arbitrary flash write | ✅ (via key) | ❌ | **✅ (no key needed)** | ❌ |
| Kernel diff published | — | ❌ | **✅** | ❌ |
| Direct I/O backdoor documented | ❌ | ❌ | **✅** | ❌ |
| exFAT stack overflow documented | — | ❌ | **✅** | ❌ |
| PTP map | partial | partial | **✅ 151/151** | partial |
| Hardware-tested negative results | — | — | **✅ 6 directions** | catalogue of dead ends |

The S5 is far ahead because its key is in the firmware. Among MC8xxx bodies we are not aware of any public
work with a write primitive, a full kernel audit, a compiled capability map, or a published set of
hardware-tested negative results.

## 8. How to help

The most valuable contributions, in order:

1. **A read primitive** (P1) — that is the whole game.
2. **The shipping `zImage`** or the exact compiler/defconfig used for the product build — needed for any
   frame-layout work on the exFAT overflow, and for understanding what is actually loaded.
3. **The production DTS**: does it enable any `snrtos*` node? Does it mount `ipcufs` on the SD path?
4. **A way to decrypt `program`** or a proven `program` dump — the MC8xxx key gap.
5. **Corrections and negative results.** "I tried X and it did not work, here is the log" is as useful as a
   success; the format is [13](13-negative-results.md).

Keep the evidence tags (`[code-proven]`, `[observed]`, `[inferred]`, `[public]`); an untagged claim is treated
as `[inferred]`.
