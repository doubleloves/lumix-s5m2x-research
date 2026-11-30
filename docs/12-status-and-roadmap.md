# 12 — Status, gaps and roadmap

*Ledger as of 2026-12-01, firmware V2.7. This revision adds one result to the 2026-11-30 evening version: the
config import writes settings that `0x9403` refuses, and **five of them are now fully proven** — `videoformat`
read back over PTP, plus WB colour temperature, aperture, shutter speed and the speed/angle selector confirmed
on the **camera's own screen**. So the PTP write policy is enforced in the command path, not in the settings
store. The same work showed the blob is a **subset** of the camera's settings (AF mode and drive mode are not
in it). P3 is closed ([21](21-config-write-bypass.md)).
That version had completed the PTP opcode map (**111 enum members, 109 opcodes, 31 exercised**), measured the
read-only USB surface, found and verified the **second persistent write primitive** (`0x9421`/`0x9422`), and
closed the network/S5 directions.*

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

Our L1 is no longer one primitive but **two independent persistent flash write primitives**:

* **A — the update container** ([03](03-arbitrary-flash-write.md)): policy byte `1` + a plaintext record with
  its `logical` address redirected. Writes any address, needs service mode, is blind.
* **B — config import** ([17](17-config-export-import.md)): `0x9421` exports 8,969,677 bytes of settings,
  `0x9422` takes them back. No service mode, no policy, no signature — one checksum byte. Confined to the
  settings partition, but **verified to apply and to persist across a battery-pull power cycle**. It also
  **writes settings that `0x9403` refuses** — the PTP write policy lives in the command handler, not in the
  store ([21](21-config-write-bypass.md)).

Neither reads existing flash. The gap from L1 to L2 is therefore still **"what do we write"**, and that
question needs a read primitive.

## 2. Verified

### A. Container, static analysis, kernel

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
| Arbitrary address + arbitrary plaintext (UPD) | ✅ forward and rollback tested | [03 §4](03-arbitrary-flash-write.md) |
| Custom UPD build and installation | ✅ `pack --rehash`, round-trip byte-identical | [01 §7](01-firmware-container.md) |
| One-shot lifetime of the policy | ✅ reset by any firmware update | [03 §3.4](03-arbitrary-flash-write.md) |
| **Config export** `0x9421 [0x080000A2]` | ✅ **8,969,677 B**, 5.32 s, single data container | [17 §3](17-config-export-import.md) |
| **Config import** `0x9422` round trip | ✅ `0x2001`, re-export 0-byte diff | [17 §6.1](17-config-export-import.md) |
| **Real config write** (photostyle `0x0A6A`, ISO `0xC5AC`) | ✅ both applied and read back | [17 §6.2–6.3](17-config-export-import.md) |
| **Config write past the PTP policy** (`videoformat` `0x0A06`, a field `0x9403` refuses) | ✅ applied, read back `3`, re-export byte-identical | [21 §5.1](21-config-write-bypass.md) |
| **Four refused fields in one import** — WB `0xD98E`, aperture `0xDA83`, shutter `0xDAA6`, mode `0x2CBA` | ✅ import `rc` 8193, re-export byte-identical, and the **camera screen** showed 5,000 K · f/8 · 1/100 · speed; restore reverted all four | [21 §5.3](21-config-write-bypass.md) |
| **Config blob coverage** (menu change → 0-byte diff) | ✅ AF mode and drive mode are **not in the blob**; metering `b2` neither; `iso_max` is runtime | [21 §7](21-config-write-bypass.md) |
| **Config persists across power cycle** | ✅ value survives battery pull → flash | [17 §6.4](17-config-export-import.md) |
| Recovery if the boot path is damaged | ❌ **none** | [02 §6](02-flash-layout.md) |

### C. Observation surfaces

| Item | State | Evidence |
|---|---|---|
| PTP capability map | ✅ 151 / 151 objects, 0 leftover bytes | [07](07-ptp-capabilities.md) |
| **PTP opcode map** | ✅ **111 enum members → 109 opcodes** (34 standard + 75 vendor); **31 exercised** | [15](15-ptp-opcode-map.md) |
| **USB read-only opcode probe** | ✅ 14 opcodes, 108 commands, 0 timeouts; `0x9408` reads the movie group | [16](16-ptp-api-surface.md) |
| Wi-Fi `cam.cgi` | ✅ session, 1,140 menu items, 1,053 writable | [08](08-wifi-camcgi.md) |
| `X-LIGHTTPD-send-file` return chain | ✅ confirmed — 455 KB `allmenu` XML returns through it | [18 §4](18-facteth-and-port-scan.md) |
| Service mode / ROM BACKUP | ✅ export, `ID CHECK`, `FORCE`, policy write | [11](11-service-mode.md) |
| S5 (MC801) user-space read | ✅ 859 files, 413 ELFs, full tree | [19](19-s5-userspace-reverse.md) |
| RP2040 storage emulation | ✅ Windows mount, camera format + record | [14 §5](14-what-worked.md) |
| Toolchain and reproducibility | ✅ pinned versions, UF2 from raw `.bin` | [14 §6](14-what-worked.md) |

### D. What "verified" does *not* include

There is **no read primitive**, **no code execution**, **no decryption of `program`**, and **no recovery
path**. Two writes do not imply any of the four. The config primitive reads **the settings partition only**;
it is not a memory read.

## 3. Excluded

| When | Direction | Why it is dead | Detail |
|---|---|---|---|
| late | S5 rootfs → the `0x2370` daemon | S5 has **no USB service daemon** (2370/2382/2834, configfs/FFS, `usbd`: all zero); it is a generational architecture change | [19 §2](19-s5-userspace-reverse.md) |
| late | `facteth` factory service in retail mode | `err_param`, ports 5325/5326/5327 never open, 0 outbound in 300 s | [18 §3](18-facteth-and-port-scan.md) |
| late | `X-LIGHTTPD-send-file` path traversal | the chain is real but the path is a **model constant**; `type` is exact-match; traversal 404 | [18 §4–5](18-facteth-and-port-scan.md) |
| late | Six app-side opcodes over USB | `0x9105/06/09/0A/9114/9115` → **`0x2005`** — BLE/Wi-Fi only | [16 §5](16-ptp-api-surface.md) |
| late | `0x9921` LUT read over USB | `0x2005` for four parameter shapes | [15 §6](15-ptp-opcode-map.md) |
| late | `0x9415` as a settings write | `0x201D` on status and `0x06` families; read-back unchanged | [16 §2](16-ptp-api-surface.md) |
| late | "`0x9421` is a hung interface" | **wrong diagnosis** — works in 5.32 s once `0x9102` opens the session | [17 §3.1](17-config-export-import.md) |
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

P1, P2, P4 and P5 are open. **P3 is closed** and kept in place for the record: it was verified on 2026-12-01
and moved out of the ranked list.

### P1 — Trigger the Direct I/O backdoor (still the highest-value path)

**Why:** the only known path to a **read** primitive without touching flash. Failure mode is a reboot; success
would dump DRAM, including the loaded `program` and the AES key schedule.

**What is proven:** the hook is `[code-proven]` and compiled in by default; the camera is a USB host; we can
make it format, mount and record to an emulated disk ([14 §5](14-what-worked.md)).

**What is missing:** the camera reformats a pre-authored filesystem ([13 §2](13-negative-results.md)), so the
44-byte `@@@@…####…$$$$` descriptor cannot simply sit in a disk image. It must be introduced into a page the
camera writes back **after** mount — a filename, a metadata field we can influence, or a way past the
format-first policy.

**Concrete next steps:**

1. Log every LBA the camera writes after mount; identify metadata sectors whose content we can still influence.
2. Put the descriptor at offset 0 of such a sector and watch for a redirected DMA (data from an unexpected
   LBA) or a reset.
3. Start with a target address in known DRAM, never MMIO. Once stable, read a known window and look for the
   `program` header / key schedule.

**Effort:** days to weeks. **Risk:** low (RAM only), provided the address is never an MMIO register.

### P2 — The `ptpip` 15740 pre-auth overflow

**Why:** a **single packet, before authentication**, with `packet_length − 0x1C` bytes copied into a 220-byte
BSS buffer ([19 §4](19-s5-userspace-reverse.md)). A standard Init packet is at most 80 bytes; anything over
224 overflows. This is the hardest memory-corruption candidate the project has found, and it is on the network
side rather than USB.

**Why it is second:** the code is S5's (ARM32/3.18). S5M2X is aarch64/4.19 with a different `ptpip`, and
15740 **does not listen in Wi-Fi AP mode** — the S5 code starts it from a Tether/LAN event. So the first step
is liveness, not exploitation.

**Next step:** in Tether/LAN mode, send **one well-formed** Init Command Request (`packet_length ≈ 0x50`) and
watch for a type-2 Init Command Ack. Do not send a malformed length until the port answers and the S5M2X
buffer layout is understood.

**Risk:** **high** — the overflow itself is a guaranteed crash, possibly RCE. The liveness probe is low risk.

### P3 — Use the config import as a general settings writer — **done, verified 2026-12-01**

**Why:** the import path does **not** consult the PTP write policy. A field that `0x9403` rejects with
`0x201D` — `videoformat` (`0x06000014`) is the obvious one — can be changed by editing the blob, once its
offset is known. That would give settings the camera's own PTP path refuses to change, without service mode.

**Result:** five refused settings are now **fully proven** — offset, encoding, import, and a visible effect:

| Setting | Offset | Proof of application |
|---|---|---|
| `videoformat` | `0x000A06` | PTP read-back (`0x9408` → `3`) |
| WB colour temperature | `0x00D98E` | **camera screen** → 5,000 K |
| aperture | `0x00DA83` | **camera screen** → f/8 |
| shutter speed | `0x00DAA6` | **camera screen** → 1/100 |
| shutter mode (speed/angle) | `0x002CBA` | **camera screen** → unit switched to speed |

Each import returned `0x2001`, the re-export was byte-identical to the edited blob, and importing the baseline
restored the original at a 0-byte diff. **The write policy lives in the PTP command handler, not in the
settings store.** Full record and encodings: [21 — The config import is a write-policy
bypass](21-config-write-bypass.md).

**What is left of this package:** exposure range has no offset (and may not be in the blob). **AF mode and
drive mode are not a gap but a closure** — a menu change produces a 0-byte blob diff, so they are not in the
settings partition and this path can never reach them. Two of the seven refused settings are thereby
unreachable, which is a boundary of the primitive, not a pending task.

**Why it never became the top priority:** it cannot read flash and cannot leave the settings partition, so it
improves control, not the level. But it is cheap, safe and fully reversible.

**Risk:** low. Keep the baseline; never edit record headers. The one unbounded risk is a blob the camera
cannot parse at boot — no rollback exists in that case ([21 §9.1](21-config-write-bypass.md)).

### P4 — Install our own plaintext component through UPD

**Why:** `flags = 2` plus policy `1` lets us place arbitrary bytes — including ARM32 code — at an arbitrary
flash address, with only a SHA-256 we compute and a CRC32 we fix. In principle the camera can execute code we
supplied without ever knowing the AES key.

**Why it is fourth:** the write is blind. Replacing a live component needs its original contents (read
primitive) or a target whose behaviour we can replace wholesale. The only clearly safe targets are regions the
camera exports and restores (`xtk`, `kizu_data`), and they are data, not code. Overwriting a `postboot*` module
or `program`'s entry is a **brick risk with no recovery**.

**Next step:** identify a component that is executed but whose full replacement is self-contained; verify the
entry point and calling convention from the plaintext `postboot*` modules before writing anything.

**Risk:** **brick**. Do not attempt before P1 succeeds or a verified dump of the target exists.

### P5 — The RTOS side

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
| The 78 untested PTP opcodes | `0x9423`, `0x9607`, `0x9902`–`0x9904`, `0x9922`–`0x9924` are whole sub-surfaces never touched ([15 §7](15-ptp-opcode-map.md)) | medium |
| `0x9401`/`0x9417`/`0x9605` group IDs | three observation channels one real ID away from opening | low |
| `cam.fcgi` Host-header overflow | S5's copy is dead code; S5M2X may have reconnected it — one packet tests it ([19 §6](19-s5-userspace-reverse.md)) | low to test |
| LDB block `+4` `u16` and `FILEINFO.TBL` | the record-length field is the remaining parser candidate | card corruption |
| `ipcufs` I6 with a deep directory tree | a path >519 bytes may oops the media scanner (DoS only) | card corruption |
| PTP binary-container fuzzing | self-describing, cheap, never fuzzed | session loss |
| Lens firmware update path | plaintext, no signature, CRC32 only; needs a lens and a logic analyser | hardware |

## 5. The bottleneck, in one sentence

> We now have two independent persistent flash write primitives. What we still lack is a read primitive —
> that is the single missing piece.

The first write primitive (UPD) is general but gated and blind. The second (config import) is ungated,
reversible and self-verifying — and it reaches settings the PTP API refuses — but it is confined to the
settings partition. Neither can read the existing contents of flash, so **read-modify-write on compiled code
is still impossible**, and every remaining path ends in the same place:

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
| **2026-11-30 (late night)** | **PTP opcode map (111 → 109), USB read surface measured, config import verified as a second persistent write primitive, S5 user-space closed out** |
| **2026-12-01** | **config import proven to write settings `0x9403` refuses — five fields fully proven, four of them by looking at the camera screen; shutter-mode offset `0x2CBA` found; AF mode and drive mode proven absent from the blob. P3 closed** |
| next | a read primitive (P1), then read-modify-write or code execution |

## 7. Comparison with public work

| | S5 | S5M2 | S5M2X | S1M2 |
|---|---|---|---|---|
| AES key public | ✅ | ❌ | ❌ | ❌ |
| `program` decrypted | ✅ | ❌ | ❌ | ❌ |
| Arbitrary flash write | ✅ (via key) | ❌ | **✅ (no key needed)** | ❌ |
| Second persistent write (config import) | — | ❌ | **✅ (verified)** | reported `0x9421` export only |
| Config import writes fields the API refuses | — | ❌ | **✅ (verified, [21](21-config-write-bypass.md))** | not reported |
| Kernel diff published | — | ❌ | **✅** | ❌ |
| Direct I/O backdoor documented | ❌ | ❌ | **✅** | ❌ |
| exFAT stack overflow documented | — | ❌ | **✅** | ❌ |
| PTP map | partial | partial | **✅ 151/151 + 109 opcodes** | partial |
| Hardware-tested negative results | — | — | **✅ 13 directions closed** | catalogue of dead ends |

The S5 is far ahead because its key is in the firmware. Among MC8xxx bodies we are not aware of any public
work with two write primitives, a full kernel audit, a compiled capability map, a complete opcode map, or a
published set of hardware-tested negative results.

## 8. How to help

The most valuable contributions, in order:

1. **A read primitive** (P1) — that is the whole game.
2. **The shipping `zImage`** or the exact compiler/defconfig used for the product build — needed for any
   frame-layout work on the exFAT overflow, and for understanding what is actually loaded.
3. **The production DTS**: does it enable any `snrtos*` node? Does it mount `ipcufs` on the SD path?
4. **A way to decrypt `program`** or a proven `program` dump — the MC8xxx key gap.
5. **The S5M2X `psm`/`cam.fcgi`/`ptpip` binaries** — every network question in [19](19-s5-userspace-reverse.md)
   is one binary away from an answer.
6. **Corrections and negative results.** "I tried X and it did not work, here is the log" is as useful as a
   success; the format is [13](13-negative-results.md).

Keep the evidence tags (`[code-proven]`, `[observed]`, `[inferred]`, `[public]`); an untagged claim is treated
as `[inferred]`.
