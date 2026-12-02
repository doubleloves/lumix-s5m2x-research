# LUMIX DC-S5M2X Research

Reverse engineering notes, format documentation and tooling for the **Panasonic LUMIX DC-S5M2X**
(platform code **MC8223X**, Milbeaut **SC2006A** / pvc04v, 4× Cortex-A53, Linux 4.19.124 + ThreadX RTOS),
firmware **V2.7**.

[中文版说明](README.zh-CN.md)

> **Chinese research series — two batches, 44 reports.** Full index: [docs/README.md](docs/README.md)
> and [docs/INDEX.md](docs/INDEX.md).
> *Batch 1 (2026-12-01, 30 reports)* — firmware walkthrough, key recovery (key withheld), PDAF gating,
> IMX410 readout modes, colour-pipeline diff, hidden features.
> *Batch 2 (2026-12-02, 14 reports)* — QEMU emulator running the real S5M2X firmware, the VeriSilicon
> NBG model format and the Acuity toolchain that produces it, DFD-off / PDAF-only patches, ARRI LogC3
> and Leica portability studies, a user manual and a one-page summary.
> Two interactive explainers live in [visual/](visual/), an emulator screenshot in [images/](images/).

---

## 1. What this project is

This repository documents an **independent, owner-performed** teardown of the S5M2X firmware and its
attack surface: how the update container is built, how the flash is laid out, what the vendor's GPL
kernel source actually contains, and which interfaces are reachable from a PC, a memory card or a USB
device. It ends at **two independent write primitives** — arbitrary plaintext to arbitrary flash addresses
through the update container, and a settings-partition write through the camera's own config import, both
verified on hardware — and stops short of code execution. The second one turned out to be a **write-policy
bypass**: it changes settings that the camera's own `0x9403` write command refuses.

Nothing here is a "jailbreak" for someone else's camera. Every procedure was performed on the authors'
own body, most of it is read-only or fully reversible, and the destructive steps are explicitly marked.

**Current state: L1 + L4 of L5.** See [docs/12-status-and-roadmap.md](docs/12-status-and-roadmap.md) for
the level scale and the remaining gap. The scale is not strictly linear: decryption was reached offline,
while code execution and an on-device read primitive are still missing.

```
L0  download + unpack firmware                      ✅
L1  write arbitrary flash (any address, plaintext)  ✅  ← we are here
L2  execute custom code                             ❌
L3  read arbitrary memory (read primitive)          ❌
L4  fully decrypt the firmware                      ✅  offline; key withheld (see docs/127)
```

> **The core conclusion:** *"We now have two independent persistent flash write primitives. What we still
> lack is a read primitive — that is the single missing piece."* In the MC8xxx generation the bottleneck is
> not *"can we write"* but *"what do we write"*: we can place plaintext at any flash address, and we can
> rewrite the settings partition, but we cannot read the existing contents, so read-modify-write is still
> impossible. Every remaining path (Direct I/O, `ptpip`, IPC, exFAT, LDB) is chasing the same goal.

---

## 2. TL;DR

```
✅  Firmware container fully parsed          (header, 92-byte TOC, CRC32, signature fields)
✅  Arbitrary plaintext flash write          (verified on hardware, forward + rollback)
✅  Full PTP opcode map                      (111 enum members → 109 opcodes; 31 exercised)
✅  Second persistent write primitive        (0x9421/0x9422 config import — no policy, no service mode)
✅  Config import bypasses PTP write restrictions  (5 settings proven — 4 confirmed on the camera screen;
                                            blob covers only part of the settings — see docs/21)
✅  Full-tree kernel diff vs. vanilla 4.19   (273 added / 236 modified / 11 deleted files)
✅  USB host-side Direct I/O backdoor found  (vendor code, compiled in by default)
✅  SD-card exFAT kernel stack overflow      (7.6 KB controlled; SD path unreachable — see docs/13)
✅  PTP capability surface fully mapped      (151 objects, 0 hidden)
✅  Wi-Fi cam.cgi session established        (1140 menu items, 1053 writable settings)
❌  Thirteen candidate paths ruled out       (six code-execution, seven settings/network directions)
❌  No read primitive, no code execution
```

| Result | Evidence | Detail |
|---|---|---|
| UPD container format | `[code-proven]` | [docs/01](docs/01-firmware-container.md) |
| Flash layout, `logical` = flash offset | `[code-proven]` | [docs/02](docs/02-flash-layout.md) |
| Arbitrary flash write (policy gate + TOC redirect) | `[observed]` | [docs/03](docs/03-arbitrary-flash-write.md) |
| Vendor kernel modifications | `[code-proven]` | [docs/04](docs/04-kernel-diff.md) |
| `CONFIG_USB_MILBEAUT_DIRECT_IO` host-side DMA | `[code-proven]` + `[inferred]` reachability | [docs/05](docs/05-direct-io-backdoor.md) |
| exFAT stack overflow (CVE-2023-4273 equivalent) | `[code-proven]` | [docs/06](docs/06-exfat-vulnerability.md) |
| PTP capability tree (`0x9108`) | `[observed]` | [docs/07](docs/07-ptp-capabilities.md) |
| Wi-Fi `cam.cgi` control channel | `[observed]` | [docs/08](docs/08-wifi-camcgi.md) |
| LDB media-database format | `[observed]` + `[inferred]` | [docs/09](docs/09-mediadb-format.md) |
| Linux↔RTOS IPC surface | `[code-proven]` | [docs/10](docs/10-ipc-surface.md) |
| Service mode / `pvc_mass_storage` | `[code-proven]` | [docs/11](docs/11-service-mode.md) |
| Full PTP opcode map (111 enum → 109 opcodes) | `[code-proven]` + `[observed]` | [docs/15](docs/15-ptp-opcode-map.md) |
| USB PTP read surface, incl. `0x9408` movie group | `[observed]` | [docs/16](docs/16-ptp-api-surface.md) |
| Config export/import (`0x9421`/`0x9422`), second write primitive | `[observed]` | [docs/17](docs/17-config-export-import.md) |
| Config import writes fields `0x9403` refuses (the write policy is bypassed) | `[observed]` — 4 of the 5 confirmed on the camera screen | [docs/21](docs/21-config-write-bypass.md) |
| Config blob coverage: AF mode and drive mode are **not** in it | `[observed]` | [docs/21 §7](docs/21-config-write-bypass.md) |
| `facteth` factory service + port scan (negative) | `[code-proven]` + `[observed]` | [docs/18](docs/18-facteth-and-port-scan.md) |
| S5 user-space: what transfers, what does not | `[code-proven]` | [docs/19](docs/19-s5-userspace-reverse.md) |

**Ruled out on 2026-11-30 — details in [docs/13](docs/13-negative-results.md)**

| ❌ Direction | Result | Detail |
|---|---|---|
| SD-card exFAT overflow | bug real, card parsed by ThreadX → the Linux driver never runs | [13 §1](docs/13-negative-results.md) |
| USB-stick exFAT | camera refuses pre-authored filesystems, formats first | [13 §2](docs/13-negative-results.md) |
| Wi-Fi `cam.cgi` fuzzing | 1,560 requests, zero 5xx / `err_*` / timeouts | [13 §3](docs/13-negative-results.md) |
| LDB journal `index` | replay is real, but the index is bounded | [13 §4](docs/13-negative-results.md) |
| Linux↔RTOS IPC | real bugs, all behind disabled nodes or local-only paths | [13 §5](docs/13-negative-results.md) |
| Service mode / `pvc_mass_storage` | 3-endpoint SuperSpeed composite, not the 2-endpoint gadget | [13 §6](docs/13-negative-results.md) |

**Closed in the second half — details in the linked documents**

| ❌ Direction | Result | Detail |
|---|---|---|
| S5 user-space → the `0x2370` daemon | no USB service daemon in S5 at all: 2370/2382/2834, configfs/FFS and `usbd` are all absent. It is a generational move to Linux configfs+FFS | [19 §2](docs/19-s5-userspace-reverse.md) |
| `facteth` factory service (retail) | `err_param`, ports 5325/5326/5327 never open, 0 outbound connections in 300 s | [18 §3](docs/18-facteth-and-port-scan.md) |
| `X-LIGHTTPD-send-file` traversal | the send-file chain is real (455 KB menu XML) but the path is a model constant; `type` is exact-match | [18 §4–5](docs/18-facteth-and-port-scan.md) |
| Six app-side opcodes over USB | `0x9105/06/09/0A/9114/9115` return `0x2005` — BLE/Wi-Fi only | [16 §5](docs/16-ptp-api-surface.md) |
| `0x9921` LUT read over USB | `0x2005` for every parameter shape | [15 §6](docs/15-ptp-opcode-map.md) |
| `0x9415` as a settings write | `0x201D`; read-back unchanged — `0x9403` remains the only PTP setting write | [16 §2](docs/16-ptp-api-surface.md) |
| "`0x9421` is a hung interface" | wrong diagnosis — works in 5.32 s once the `0x9102` session is open | [17 §3.1](docs/17-config-export-import.md) |
| **AF mode / drive mode through config import** | assumed reachable once their offset was found; a menu change produces a **0-byte blob diff** — they are not in the settings partition at all, so no offset exists | [21 §7](docs/21-config-write-bypass.md) |

**Evidence levels used everywhere in this repo**

| Tag | Meaning |
|---|---|
| `[code-proven]` | Directly read from source that is public or shipped by Panasonic (GPL drop), or byte-verified against it |
| `[observed]` | Measured on real hardware and reproducible; the procedure is in the doc |
| `[inferred]` | Reasoned from code/structure but **not** confirmed on the device |
| `[public]` | Upstream commit, CVE record, mailing list or other external source (linked) |

---

## 3. Key findings

### 3.1 The update container is not encrypted end-to-end — the flash is plaintext

The `.bin` update package (`UPD\0`) wraps a 0x200-byte header, a 58-entry directory and a payload of
components. 43 of them are wrapped in a **5-round AES-128-CBC** variant; the rest are plaintext. What
matters is that the updater **decrypts before writing**: the flash itself holds plaintext. That is why an
unencrypted component (`flags = 2`) can be written to any address without ever knowing the AES key.
→ [docs/01](docs/01-firmware-container.md), [docs/02](docs/02-flash-layout.md)

### 3.2 A one-byte policy flag gates the signature check — and a service menu writes it

`eep_fix + 0x1801A` is a little-endian `u16` policy value. With `1`, the updater skips the outer ECDSA
signature over the package (the per-component SHA-256 is still enforced). The value is reachable through
the factory **ROM BACKUP** menu (`SDALL→DSC(FORCE)`), which copies EEPROM text files from the SD card
back into the camera with no cryptographic check. The flag persists across power cycles but is reset by
any firmware update, so it is a per-install preparation, not a permanent backdoor.
→ [docs/03](docs/03-arbitrary-flash-write.md)

### 3.3 "Where does it go" is a directory field — hence arbitrary flash write

Each 92-byte directory entry has a `logical` field at `+0x14`, which the updater treats as the **target
flash address**. Change it, keep `flags = 2`, recompute the entry's SHA-256 over the new payload, fix the
version words and the container CRC32, and the camera will write your bytes to that address. Verified both
ways: a 64 KiB region turned 100 % `0xFF`, and restoring the original dump produced a **0-byte diff**.
→ [docs/03](docs/03-arbitrary-flash-write.md)

### 3.4 The vendor left a host-side physical-DMA backdoor in the USB core

`CONFIG_USB_MILBEAUT_DIRECT_IO` is `default y` and is not disabled in the product defconfig. In
`usb_hcd_map_urb_for_dma()` the kernel inspects the **first 44 bytes** of the first scatter-gather page;
if they are `@@@@` + hex physical address + `####` + hex length + `$$$$`, it throws away the SG list and
points the DMA at the physical address you supplied. Both directions become arbitrary physical read/write.
The camera does enter USB host mode (an RP2040 mass-storage emulator enumerates and the camera formats and
records to it), so the trigger surface is real.
→ [docs/05](docs/05-direct-io-backdoor.md)

### 3.5 The SD-card filesystem is a 2012-era exFAT driver with a 7.6 KB stack overflow

The kernel ships Samsung **staging exFAT 1.3.0** (`CONFIG_EXFAT_FS=y`). Its
`exfat_get_uni_name_from_ext_entry()` advances the output pointer by 15 `u16` per name entry with **no
length check against `MAX_NAME_LENGTH`**, while the caller puts a 516-byte `struct uni_name_t` on the
kernel stack. A crafted `num_ext = 254` directory entry produces a linear, fully controlled 7,592-byte
stack write (7,076 bytes past the buffer) on the first `readdir()`. This is the staging twin of
**CVE-2023-4273**; upstream fixed it in 6.6 (`d42334578eba`), but the staging copy was deleted from
mainline in 5.7 and will never receive that fix.
→ [docs/06](docs/06-exfat-vulnerability.md)

**Reachability: none on the retail body.** A crafted `num_ext = 254` card produced no crash, and an
upcase-`size = 0` probe produced no 4 GiB read: the card is parsed in ThreadX, not by this driver. The USB
fallback is blocked by a format-first admission policy. → [docs/13 §1–2](docs/13-negative-results.md)

### 3.6 The capability surface is finite and fully mapped

`0x9108` returns a TLV record stream. 151 requested object IDs were parsed to **0 leftover bytes, 0
failures**: 31 composite trees, 109 single-value wrappers, 11 empty placeholders, 315 unique group
records, 119 unique value records. Objects follow a `class | page | slot` layout where children are always
`parent+1 … parent+n`. Every "hidden ID" proposed by app-string mining returns `0x2006` — the surface is
151 objects, no more.
→ [docs/07](docs/07-ptp-capabilities.md)

### 3.7 Wi-Fi control is a documented-looking but undocumented CGI protocol

`cam.cgi` on port 60606, discovered over SSDP, with an encrypted pairing handshake
(`req_acc_g` / `req_acc_e`) and a session header. It exposes 1140 menu items, 1053 writable settings and
53 `cmd_type`s — including recording formats the official specification does not list (`mp4ed`, `avchd`).
→ [docs/08](docs/08-wifi-camcgi.md)

### 3.8 The rest of the surface is local or dead

`ipcufs` is the only live Linux↔RTOS channel; all 24 `/dev/snrtos*` nodes are `status = "disabled"` in
the product DTS, and the `pvc_mass_storage` gadget (PID `0x2834`) never matches the service-mode
personality (`0x2370`), which is a plain configfs/composite gadget. Without the closed-source user-space
daemon, `g_ms` cannot even complete `SET_CONFIGURATION`.
→ [docs/10](docs/10-ipc-surface.md), [docs/11](docs/11-service-mode.md)

---

## 4. Two write primitives

After 2026-11-30 there are two independent, persistent ways to change what the camera stores — with very
different gates and very different scopes.

| | **Primitive A — update container** | **Primitive B — config import** |
|---|---|---|
| Mechanism | a UPD package with a `flags = 2` record whose `logical` address is redirected | `0x9422 [0x080000A2]` + the 8,969,677-byte CAMSET blob |
| Preconditions | service mode → `ROM BACKUP → SDALL→DSC(FORCE)` sets policy `1` | a normal USB tether session (`0x1002` + `0x9102`) |
| Writes to | **any flash address you name** | **the settings partition only**, at offsets the camera chooses |
| Integrity gate | per-component SHA-256, container CRC32, ECDSA (skipped by policy `1`) | **one additive checksum byte** |
| Granularity in the verified test | a 128 KiB component region | one byte |
| Reversible | only where the camera exports a text backup | **yes** — re-import a saved export |
| Verified | 64 KiB → 100 % `0xFF`; restore = 0-byte diff | photostyle, ISO and five `0x9403`-refused settings applied and confirmed (one over PTP, four on the camera screen); battery-pull persistence tested on photostyle; restore = 0-byte diff |
| API restrictions | n/a — it does not go through the API | **bypassed** — `0x9403` returns `0x201D`, the import returns `0x2001` |
| Coverage | n/a | **the blob's fields only** — AF mode and drive mode diff 0 bytes and are unreachable this way |
| Risk | **brick** if the target is on the boot path | settings corruption only |
| Detail | [03](docs/03-arbitrary-flash-write.md), [14 §1](docs/14-what-worked.md) | [17](docs/17-config-export-import.md), [21](docs/21-config-write-bypass.md) |

A is a general-purpose writer behind a high barrier. B is a low-barrier writer confined to one partition —
it cannot name an address, cannot touch `eep_fix`/`program`, and cannot read flash. Neither primitive reads
back the existing contents of flash or RAM.

But B has one property that A cannot match and that no other surface in this project showed: **its reach is
not the API's reach.** The settings write command `0x9403` refuses a group of fields with `0x201D` —
`videoformat`, AF mode, drive mode, shutter, aperture, exposure range, WB colour temperature — and the config
importer has no such check. `videoformat` was the first test: the write was refused, the blob at `0x000A06` was
edited anyway (one byte, plus one recomputed checksum byte), the import returned `0x2001`, the read-back was
the new value, and the re-export was byte-identical to the edited blob. The policy lives in the command
handler, not in the settings store. → [docs/21](docs/21-config-write-bypass.md)

Five refused settings now have byte-level offsets **and** proof that the camera uses them — one read back over
PTP, four read off the camera's own screen:

| Field | Offset | Encoding | Application evidence |
|---|---|---|---|
| `videoformat` | `0x000A06` | format family + 3 | PTP read-back: `0x9408` → `3` |
| WB colour temperature | `0x00D98E` | `u16` LE, Kelvin | **screen** → 5,000 K |
| aperture | `0x00DA83` | `2·log2(N)` — f/8 → 6, f/11 → 7 | **screen** → f/8 |
| shutter speed | `0x00DAA6` | `256 × Tv` — 1/125 → `0x0700`, 1/100 → `0x06AB` | **screen** → 1/100 |
| shutter mode (speed / angle) | `0x002CBA` | `u8`: 0 = speed, 1 = angle | **screen** → unit switched to speed |

All five went through the same sequence: export, edit, recompute the one checksum byte, `0x9422` → `0x2001`,
re-export byte-identical to what we sent, then restore to a 0-byte diff. The last four were written in a single
import and verified in one look at the camera, which is the strongest form of application evidence available
for settings PTP cannot read.

And two are **not in the blob at all**: AF mode (`0x02000071`) and drive mode (`0x02000081`) produce a 0-byte
diff when changed in the menu. The config partition is a *subset* of the camera's settings, so this bypass can
never reach them — a useful negative, and the correction to the earlier assumption that every refused field
would be reachable "once its offset was found". → [docs/21 §7](docs/21-config-write-bypass.md)

### 4.1 Remaining directions

One piece is missing, and every live path ends at it — **a read primitive**. Ranked by value (can it produce
a read or code execution directly) and then cost:

| # | Direction | Why it is still open | Detail |
|---|---|---|---|
| 1 | **Direct I/O trigger** | the only known route to arbitrary physical read; blocked by the camera's format-first USB admission | [05](docs/05-direct-io-backdoor.md), [12 §4](docs/12-status-and-roadmap.md) |
| 2 | **`ptpip` 15740 pre-auth overflow** | single packet, `packet_length − 0x1C` into a 220-byte BSS buffer; needs Tether/LAN mode and a liveness check first | [19 §4](docs/19-s5-userspace-reverse.md) |
| 3 | **Finish the settings map** | the bypass works (§4) and five fields are proven; exposure range is unmapped, and AF mode / drive mode are not in the blob at all | [21 §8](docs/21-config-write-bypass.md) |
| 4 | **Blind `program` tail write + package recovery** | needs a verified dump before it can be safe; brick risk | [12 §4](docs/12-status-and-roadmap.md) |
| 5 | **The 78 untested opcodes** | `0x9423`, `0x9607`, `0x9902`–`0x9904`, `0x9922`–`0x9924` are whole sub-surfaces | [15 §7](docs/15-ptp-opcode-map.md) |
| 6 | **S5M2X `psm` / `cam.fcgi` / `ptpip` binaries** | every network question inherited from S5 is one binary away from an answer | [19](docs/19-s5-userspace-reverse.md) |

Closed on 2026-12-01: **"config import as a general settings writer"** — it was direction 3 of this table, and
it is now a verified capability rather than a hypothesis ([21](docs/21-config-write-bypass.md)).

Full ranking and guardrails: [20 — Remaining directions](docs/20-remaining-directions.md). The live ledger is
[docs/12](docs/12-status-and-roadmap.md).

---

## 5. What we tried and ruled out

Six directions looked like plausible **code-execution** paths. All six were checked on 2026-11-30 — on
hardware where a probe was possible, in the shipping tree otherwise — and all six are dead. The full records —
hypothesis, steps, data, why it failed, and the lesson — are in [docs/13](docs/13-negative-results.md).
Seven more directions were closed later the same day; they were settings, network or architecture questions
rather than code-execution paths, and they are recorded in [15](docs/15-ptp-opcode-map.md),
[16](docs/16-ptp-api-surface.md), [18](docs/18-facteth-and-port-scan.md) and
[19](docs/19-s5-userspace-reverse.md).

| Direction | What we expected | What happened |
|---|---|---|
| SD-card exFAT | a 7.6 KB kernel stack write on card insert | the camera parses the card in ThreadX; the Linux driver never runs |
| USB-stick exFAT | the same parser via the USB host path | the camera refuses a pre-authored filesystem and formats first |
| Wi-Fi `cam.cgi` | a crash in a hand-written HTTP server | 1,560 malformed requests: zero 5xx, zero `err_*`, zero timeouts |
| LDB journal `index` | a 23-bit index used as a write offset | replay works, but the index is bounded or safely refused |
| Linux↔RTOS IPC | a kernel primitive from PTP / USB / Wi-Fi / SD | real bugs, all behind disabled nodes or local-only paths |
| Service mode / `pvc_mass_storage` | host SCSI → arbitrary DMA | 3-endpoint SuperSpeed composite, not the 2-endpoint gadget |

Every direction had a genuine bug or a genuine code path; every one failed on **reachability**. The distance
between "a vulnerability exists" and "a vulnerability is reachable" was measured in operating systems,
admission policies, transports and device-tree `status` strings — not in exploit mitigations. That is the
single most useful finding of the day, and it is why the remaining roadmap has only one real objective: a
read primitive.

---

## 6. How this compares to public work

| Camera | Platform | Public state | Relation to this work |
|---|---|---|---|
| **DC-S5M2X** | MC8223X | **Nothing.** No decryption, no custom firmware, no tooling, no write-up. | This repo is, to our knowledge, the first public material. |
| **DC-S5** | MC801 | **Luminol** custom-firmware framework: SD-card plugin layer, 3D LUT, recording-limit removal, DevLink. AES key public (`1943…5c2c`), `program` fully decrypted. | Far ahead of us — but a different SoC (Venus pvc03v / Cortex-A7 / Linux 3.18) and a different codebase. Techniques transfer; binaries do not. |
| **DC-S5M2** | MC8223 | Only the **LumX** project (partial analysis). No key, no custom firmware. | Same generation, same wall: the AES key is not in the firmware. |
| **DC-S1M2** | MC8243 | Two research repositories (williamwu1234, Siegfried82). No AES key, no PTP RAM read. Useful output: the `0x9421` config-dump flow and a catalogue of dead ends. | We reproduced the `0x9421` flow, then went past it: the same channel imports (`0x9422`), and a 1-byte edit plus a 1-byte checksum is a **verified persistent write**. We also have arbitrary flash write, the kernel diff and the full PTP opcode map. Their FunctionFS findings do **not** all apply to S5M2X — see [docs/04 §F1/F2](docs/04-kernel-diff.md). |
| **DC-GH2** | — | `ptool`: pure software patch (bitrate/features). | Ancient, weak-protection generation. Not comparable. |

**Why MC8xxx is harder than the S5:** on the S5 the five-round AES key sits in plaintext inside
`program`; on MC8xxx the key is *not* in the firmware (469 EEPROM candidates tested, all negative), so all
MC8xxx projects stall at "cannot decrypt `program`". The S5M2X-specific advantage is that we do not need
the key at all — the write path bypasses it.

**What is unique to the S5M2X here:** the config channel is documented publicly only as a *read* — the S1M2
work calls `0x9421` and stops. We imported through `0x9422`, aimed it at fields the PTP write path rejects, and
then verified the result **on the camera's own screen** for the four settings that have no PTP reader. To our
knowledge the five offsets (`0x000A06`, `0x00D98E`, `0x00DA83`, `0x00DAA6`, `0x002CBA`), the four encodings,
the "write policy lives in the command handler, not the store" conclusion and the coverage limit (AF mode and
drive mode are not in the blob) are not published anywhere for this generation
([21](docs/21-config-write-bypass.md)). It raises the project's level not at all — it is still a
settings-partition write — but it moves a group of settings from "the API says no" to "the API says no, the
camera does it anyway", and it maps which settings the camera persists at all.

**On negative results:** the DC-S1M2 repositories publish a catalogue of dead ends, the closest prior art to
[docs/13](docs/13-negative-results.md). Our **thirteen** are independent and hardware-tested; they confirm the
IPC/service-mode class of dead end and add directions that public MC8xxx work has not covered (SD/USB exFAT
ownership, `cam.cgi` fuzzing, LDB journal replay, `facteth`, the send-file chain, the USB opcode surface, the
S5 service-mode architecture). A well-tested "no" is a reusable result — and the part of this project that
most directly saves other people time.

---

## 7. Repository layout

```
.
├── README.md                 this file
├── README.zh-CN.md           Chinese translation
├── LICENSE                   MIT for code, CC BY-NC 4.0 for documentation
├── docs/
│   ├── 01-firmware-container.md    UPD container: every field
│   ├── 02-flash-layout.md          flash map, boot chain, encryption status
│   ├── 03-arbitrary-flash-write.md the first write primitive, step by step
│   ├── 04-kernel-diff.md           vendor kernel changes, ranked primitives
│   ├── 05-direct-io-backdoor.md    USB host-side physical DMA
│   ├── 06-exfat-vulnerability.md   staging exFAT stack overflow
│   ├── 07-ptp-capabilities.md      PTP object model and 151-object map
│   ├── 08-wifi-camcgi.md           Wi-Fi control protocol
│   ├── 09-mediadb-format.md        LDB (.B00/.D00) format
│   ├── 10-ipc-surface.md           Linux↔RTOS mailbox / ipcufs
│   ├── 11-service-mode.md          service mode, 0x2370 vs 0x2834
│   ├── 12-status-and-roadmap.md    ledger, gaps, priorities
│   ├── 13-negative-results.md      six code-execution paths ruled out
│   ├── 14-what-worked.md           the six assets the project stands on
│   ├── 15-ptp-opcode-map.md        full opcode map: 111 enum → 109 opcodes
│   ├── 16-ptp-api-surface.md       USB PTP read surface, 0x9408 movie group
│   ├── 17-config-export-import.md  0x9421/0x9422: second write primitive ★
│   ├── 18-facteth-and-port-scan.md factory service + send-file chain (negative)
│   ├── 19-s5-userspace-reverse.md  S5 cam.fcgi/psm/ptpip: what transfers
│   ├── 20-remaining-directions.md    what is left, ranked
│   ├── 21-config-write-bypass.md   0x9422 writes what 0x9403 refuses ★
│   ├── README.md                   two-batch Chinese series index (44 reports)
│   ├── INDEX.md                    classified index: one-liners, key findings, status
│   └── 127..173-*.md               44 Chinese reports (see docs/README.md)
├── images/
│   └── 166-s5m2-emulator-lcd.png   emulator first-boot screenshot (960x640)
├── visual/
│   ├── pdaf-explained.html         11-act PDAF animation (Chinese)
│   └── ai-af-dataflow.html         AI-AF data-flow diagram (Chinese)
├── tools/
│   ├── updfmt/    parse / verify / repack UPD containers
│   ├── ptp/       minimal PTP client + capability decoder
│   ├── exfat/     malicious-exFAT generator and offline verifier
│   └── pico/      RP2040 mass-storage emulator, UF2 converter
└── data/          small synthetic samples (headers, record layouts)
```

---

## 8. Reproducing this

Risk is cumulative. **Do not skip a tier.** The camera has no known recovery channel: writing a corrupt
bootloader or the entry point of `program` bricks it.

| Tier | What | Risk | Reversible |
|---|---|---|---|
| **0** | Parse an official update package you downloaded yourself. `tools/updfmt/upd.py info/list/verify`. | none (offline) | n/a |
| **1** | Read-only USB: enumerate PTP, dump capabilities (`tools/ptp`), read Wi-Fi menus. | none | n/a |
| **2** | Reversible settings: `ROM BACKUP → DSC→SD` (export only). Compare the five `.TXT` files. | low | yes |
| **3** | Config export → edit one byte → fix the checksum → `0x9422` import. **Always export the 8,969,677-byte baseline first** and keep a second copy; re-import it to roll back. This works for settings the PTP API refuses as well as for ones it accepts ([21](docs/21-config-write-bypass.md)). | low | yes, with a baseline |
| **4** | Write the policy byte: edit `S5M2XF.TXT` (`Hc00`, 14th value → `0001`), then `SDALL→DSC(FORCE)`. Verify by re-exporting. Restore by writing the original files back. | medium | yes, if you kept the originals |
| **5** | Custom package installation with a redirected `logical` field. Only in a region you can restore, and only after you have a verified dump of the target. | **high** | yes *if* the region is not on the boot path |
| **6** | Anything touching `program` / loaders / bootloader. | **brick** | **no** |

Exact commands, field offsets and expected outputs are in
[docs/03](docs/03-arbitrary-flash-write.md) for the package path and
[docs/17](docs/17-config-export-import.md) for the config path. The tools never write to hardware; they only
build and inspect files.

**Before any Tier ≥ 4 step:** export all five EEPROM regions, store them twice, and make a full-card image.
**Before any Tier 3 step:** export the config baseline twice and verify the two copies are identical.

---

## 9. What is deliberately not here

* **No firmware binaries.** No `.bin` update packages, no decrypted components, no `program`, no kernel
  `zImage`. Copyright, and the repository is more useful with a hash than with 90 MB.
* **No data extracted from a camera.** No LDB database contents, no serial numbers, no EEPROM dumps, no
  Wi-Fi credentials, **no config-blob contents**. The config documentation gives offsets, record formats and
  the checksum algorithm; it does not publish the captured 8.97 MB blob or the camera's identity strings.
  The samples in `data/` are synthetic and labelled as such.
* **No AES key material.** The S5M2X update-container key is not published. The Chinese series identifies it
  only by fingerprint `1948cf9f9517602f`, its parameters and the recovery method; the 16-byte key stays local.
* **No third-party unpublished material.** Three reports in the 2026-12-01 series (126, 129, 157) are
  withheld because they analyse or paraphrase another researcher's unpublished repository, including
  banding measurements and DCTL files. Only conclusions are cited; the reports themselves are not copied.
* **No turnkey exploitation.** The exFAT generator produces a *verification image* for a camera you own;
  it is a DoS probe, not a weapon. The write-path documentation gives the mechanism and the field layout,
  not a one-command "patch any S5M2X" script.
* **No instructions for attacking a device you do not own.** Everything is framed as "your own body, on
  your bench".

The GPL kernel source referenced throughout is published by Panasonic; we only cite paths, line numbers
and diffs.

---

## 10. Disclosure and ethics

* This project is for research on **personally owned devices only**.
* Some procedures can **damage the camera**; there is no recovery mode. You proceed at your own risk.
* Every discovered issue is documented **with a remediation** (upstream commit references in
  [docs/06](docs/06-exfat-vulnerability.md), Kconfig/mitigation notes in
  [docs/04](docs/04-kernel-diff.md) and [docs/05](docs/05-direct-io-backdoor.md)).

This is **owner-performed research** on personally owned hardware. No device was accessed remotely, no
third-party data was involved.
* Where a finding corresponds to a known upstream issue, we say so and link the upstream fix:
  * **CVE-2023-4273** (exFAT filename length): fixed upstream in 6.6 by
    [`d42334578eba`](https://github.com/torvalds/linux/commit/d42334578eba1390859012ebb91e1e556d51db49).
    The S5M2X is affected because it vendors **staging 1.3.0**, which was deleted from mainline in 5.7 and
    can never receive the fix. Our recommendation is the same as upstream: bound the name length in
    `exfat_get_uni_name_from_ext_entry()` and validate `num_ext` against `EXFAT_MAX_NAME_LENGTH`, or
    migrate to `fs/exfat`.
  * **CVE-2022-49560**, **CVE-2024-53147**, **CVE-2026-64296**, **CVE-2026-93828**: the same
    "no backports because the driver is gone" argument; each is mapped to a concrete function in
    [docs/06 §4](docs/06-exfat-vulnerability.md).
  * The `CONFIG_USB_MILBEAUT_DIRECT_IO` code is **vendor code** shipped in Panasonic's GPL drop. It is not
    something we wrote. We describe it because it is in the product kernel and is compiled in by default.
    It looks like a manufacturing/test facility that was never removed; the mitigation is to turn the
    Kconfig symbol off.
* If you are a vendor reading this and want a coordinated note, open an issue. We will not publish
  anything that turns a DoS into remote code execution against third parties.
* The **config import path** (`0x9422`) is a vendor feature, not a classic vulnerability, but it is an
  undocumented **persistent write path with a 1-byte additive checksum and no signature**. It also carries a
  **write-policy bypass**: settings the camera's own `0x9403` command refuses (`0x201D`) are accepted through
  the blob ([21](docs/21-config-write-bypass.md)). The remediation we would suggest has two parts — sign or
  MAC the config blob and bind the import to the privilege level the export is exposed at, *and* apply the
  same per-field write policy on import that `0x9403` applies on the command path. We document it because it
  is in the shipping firmware and because the same channel is the safest write primitive an owner can use on
  their own body.

---

## 11. Contributing

Corrections with a source reference are very welcome — especially:

* the exact `ffsReadDir()` stack frame layout for the exFAT overflow (compiler + defconfig + `objdump`),
* the shipping `zImage` or the exact defconfig/compiler used for the product build,
* the S5M2X `psm` / `cam.fcgi` / `ptpip` binaries — every network question inherited from the S5 is one
  binary away from an answer ([docs/19](docs/19-s5-userspace-reverse.md)),
* whether the production DTS enables any `snrtos*` node,
* a **config-blob field map** for the fields `0x9403` refuses (menu change → export diff → offset) — five are
  mapped and proven in [docs/21](docs/21-config-write-bypass.md), two are proven absent from the blob, one is
  still open — or a corrected offset for any row of [docs/17 §7](docs/17-config-export-import.md),
* a read primitive (that is the whole game: see [docs/12](docs/12-status-and-roadmap.md)),
* **negative results** — a direction you tested and closed, with the exact steps and data
  ([docs/13](docs/13-negative-results.md) is the format).

Please keep the evidence tags. An untagged claim will be treated as `[inferred]`.

---

## 12. License

Code: **MIT**. Documentation: **CC BY-NC 4.0** (non-commercial, attribution).
See [LICENSE](LICENSE). Research use only; no warranty; you can brick your camera.
