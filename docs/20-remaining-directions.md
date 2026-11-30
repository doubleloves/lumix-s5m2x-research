# 20 — Remaining directions

*What the second half of 2026-11-30 closed, what it opened, what the next day settled, and the one sentence
that orders everything else. The short version: seven directions died, an eighth was closed by **succeeding**,
two write primitives exist, and every path still alive ends at the same missing component — a **read
primitive**.*

> This is a **synthesis** document: each row links to the document that carries the evidence tag, and nothing
> here is new evidence. Read the linked section before acting on a row.

---

## 1. Seven directions closed on 2026-11-30

| # | Direction | What it looked like | What happened | Evidence |
|---|---|---|---|---|
| 1 | S5 rootfs → the `0x2370` daemon | the previous generation's complete Linux user-space was finally read; surely it contains the service-mode USB code | **no USB service daemon at all** — 2370/2382/2834 zero hits, configfs/FFS zero hits in business binaries, `usbd`/`dfs` absent. It is an RTOS-side feature on S5 and a generational move to Linux configfs+FFS on S5M2X | [19 §2](19-s5-userspace-reverse.md) |
| 2 | `facteth` factory service in retail mode | a session-reachable mode that starts an unauthenticated TCP 5325 service | `err_param` only; ports closed before and after; **300 s of listening caught 0 outbound connections**. No thread started | [18 §3](18-facteth-and-port-scan.md) |
| 3 | `X-LIGHTTPD-send-file` path traversal | psm returns a path, lighttpd (as root) sends the file — so inject `../../etc/passwd` | chain **is real** (455 KB menu XML returns through it) but the path is a **model constant** and `type` is an exact-match enum; direct and encoded traversal attempts returned 404 | [18 §4–5](18-facteth-and-port-scan.md) |
| 4 | Six app-side opcodes over USB | `0x9105/06/09/0A/9114/9115` should be reachable somewhere | **`0x2005` on every parameter shape** — not in this USB stack. `0x9106 GetTagListInfo` is BLE/Wi-Fi only | [16 §5](16-ptp-api-surface.md) |
| 5 | `0x9921` LUT read over USB | read a LUT file back to verify an upload | `0x2005` for all four shapes, including the app's real 5-byte call — the read half of the LUT flow is absent | [15 §6](15-ptp-opcode-map.md) |
| 6 | `0x9415` as a settings write | the app lists `SetParamInfo`, so it should write parameters | `0x201D` on the status family and on `0x06` objects; read-back unchanged. `0x9403` remains the only working PTP setting write | [16 §2](16-ptp-api-surface.md) |
| 7 | "`0x9421` is a hung interface" | an earlier attempt wedged the channel, so the export was written off | **wrong diagnosis**: it works in 5.32 s once `0x9102` opens the Lumix session. Closing this hypothesis is what produced the second write primitive | [17 §3.1](17-config-export-import.md) |

One is **architecture** (1), one is a **runtime gate** (2), two are **transport** (4, 5), and three are
**wrong assumptions about where a thing lives** (3, 6, 7). None was a dead end because a vulnerability was
absent — each was a dead end because of **ownership, gate, transport or a misread error code**.

### 1.1 One more closed on 2026-12-01 — by succeeding

The next day closed an eighth direction, and it did not fail. "Use the config import as a general settings
writer" was ranked third in §2 below, with a stated first step: change `videoformat` in the menu, diff, import
a modified value. That step was executed, and the answer was **yes**:

| Claim | Result | Evidence |
|---|---|---|
| `0x9403` writes `videoformat` (`0x06000014`) | **`0x201D`** — refused | `[observed]` |
| the field's blob offset | **`0x000A06`**, `u8`, format family + 3 | `[observed]` |
| one-byte edit + recomputed checksum, `0x9422` import | **`0x2001`** — accepted | `[observed]` |
| read-back, then re-export | new value, and the export equals the edited blob byte for byte | `[observed]` |
| four more refused fields in one import — WB temperature `0x00D98E`, aperture `0x00DA83`, shutter `0x00DAA6`, speed/angle selector `0x002CBA` | import `rc` 8193, re-export byte-identical, and the **camera's screen** showed 5,000 K, f/8, 1/100 and the speed unit; restore reverted all four | `[observed]` storage + **screen** |
| AF mode / drive mode changed in the menu | **0-byte blob diff** — they are **not in the blob** | `[observed]` |

The significance is not the field, it is the **ordering** of the two layers: the write policy that produced
`0x201D` lives in the PTP command handler, and the import path has no equivalent — **five settings now prove
it, and four of them were confirmed by looking at the camera rather than by reading it.** The result also
bounded itself: the blob is a **subset** of the camera's settings, so the bypass reaches exactly the blob's
fields — AF mode and drive mode cannot be reached this way at all, and no offset work would change that.
Method, data points, the encodings, the coverage table and the limits are in
**[21 — The config import is a write-policy bypass](21-config-write-bypass.md)**.

That makes the tally **eight directions closed, one of them positive** — the only one in this document that
ended with a capability instead of a negative result.

---

## 2. What is still alive, ranked

Score = value (1–5, contribution to breaking the deadlock) × feasibility (1–5, with today's knowledge). It is
a cost-effectiveness number, **not** the ranking key: the order is "can it produce a read or code execution
directly", then cost.

| Rank | Direction | Value | Feasibility | Score | Risk | First step |
|---|---|---:|---:|---:|---|---|
| 1 | **Direct I/O backdoor trigger** (P1) | 5 | 2 | 10 | low (RAM only) | get the 44-byte descriptor into a sector the camera writes after mount |
| 2 | **`ptpip` 15740 pre-auth overflow** | 5 | 3 | 15 | **high** (guaranteed crash, possible RCE) | one *standard* Init packet in Tether mode, to prove the port is live |
| 3 | **Finish the settings map**: find the exposure-range offset, and find where AF mode and drive mode actually live | 2 | 5 | 10 | low | one negative differential per missing field; the "is it even in the blob?" test comes first |
| 4 | **`program` tail write + official-package recovery** | 4 | 3 | 12 | **brick** | write a 64 KiB marker to a non-entry tail, boot, reinstall the official package |
| 5 | **The 78 untested opcodes** | 3 | 5 | 15 | low–medium | `0x9423`, `0x9607`, `0x9902`–`0x9904`, `0x9922`–`0x9924` |
| 6 | **`0x9401`/`0x9417`/`0x9605` group IDs** | 2 | 4 | 8 | low | take real group IDs from the APK tables, not guesses |
| 7 | **S5M2X rootfs** (still unobtainable) | 4 | 2 | 8 | low | dump it; every `cam.fcgi`/`psm` question left in [19](19-s5-userspace-reverse.md) reopens |
| 8 | **`cam.fcgi` Host-header overflow** | 4 | 4 | 16 | low to test | one 300-byte `Host:` header against `mode=getstate` (S5 build's copy is dead code) |
| 9 | Hardware faces (HDMI EDID, hot shoe, lens) | 2 | 1 | 2 | hardware | needs capture hardware; no Linux driver to audit |

The ordering is deliberately not just the score. Ranks 1 and 2 can produce a **read** or **code execution**;
ranks 3–6 can only improve settings control or the opcode map, so they are cheap but not program-defining.
Rank 8 is the cheapest "maybe RCE" left; rank 9 is a hardware project, not a software one.

The old rank 3 — "config import as a general settings writer" — is gone from this table because it succeeded
(§1.1). What replaced it is the residue, and the residue is now small: **five refused fields are fully proven**
(format, WB temperature, aperture, shutter speed, speed/angle selector), two are **not in the blob** and are
therefore closed rather than open (AF mode, drive mode), and one — exposure range — is simply unmapped. What is
left at rank 3 is bookkeeping plus one unknown location, not a research programme.

### 2.1 Why the config import never was — and still is not — rank 1

It is the cheapest, safest, most reliable primitive in the project, and it is now also the only surface that
changes settings the API refuses. It is still confined to the settings partition: it cannot read `program`,
cannot choose an address, cannot reach `eep_fix`, and cannot write a setting the blob does not carry. What it
gives is:

* a proven **write past the PTP policy** — the `0x201D` refusal is enforced in the command handler, and the
  import path has no counterpart ([21](21-config-write-bypass.md));
* a **settings oracle** — anything the menu can change, the blob can be diffed and re-imported;
* a **map of what the camera persists** — the negative differential (menu change → 0-byte diff) tells us which
  settings live somewhere else entirely ([21 §7](21-config-write-bypass.md));
* a **recovery path** for any settings experiment, not a path into the firmware.

It is the cheapest win available, not the thing that ends the project. Verified, not elevating.

---

## 3. The common denominator: a read primitive

Every surviving path terminates in the same missing component:

```
Direct I/O trigger        → read physical memory  → dump DRAM → loaded program → AES key schedule
ptpip overflow            → control-flow hijack    → code execution → read anything
config import             → write settings only    → cannot read program
program tail write        → blind write            → needs a dump to know what to preserve
opcode probing            → reads settings         → not memory
```

The project can now write, twice, in two independent ways:

| | Write A — UPD package | Write B — config import |
|---|---|---|
| Scope | any flash address | settings partition only |
| Barrier | service mode + policy byte | none |
| API-level restrictions | n/a — it does not go through the API | **bypassed** ([21](21-config-write-bypass.md)) |
| Verified | 64 KiB → 100 % `0xFF`, restore 0-byte diff | 1-byte settings applied and persisted, including one the API refuses |
| Reads back? | no | **yes** (0x9421) |

And it still cannot read the one thing that matters: the existing contents of flash or DRAM. That is why

> **We now have two independent persistent flash write primitives. What we still lack is a read primitive —
> that is the single missing piece.**

With a read primitive the roadmap collapses: flash read → read-modify-write on compiled code → L2; DRAM read
→ `program` plaintext → key schedule → L4; RTOS memory read → the SD/LDB parsers reopen. Without one, every
remaining write is blind and every hypothesis about what executes stays a hypothesis.

---

## 4. The next three experiments

Ordered by information per unit of risk, not by ambition. The experiments that used to hold slots 1 and 2 —
`videoformat`, then WB temperature + aperture + shutter + the speed/angle selector in one import — were run and
succeeded (§1.1), so the next steps on that track are bookkeeping rather than discovery.

1. **Exposure range (`0x02000062`) — is it even in the blob?** Run the negative differential first: change it
   in the menu, export, diff. Zero bytes means another AF-mode/drive-mode case and the field is closed for this
   path; a small diff gives the offset, and the import path is already proven for neighbours. Half an hour
   either way.
2. **15740, standard Init packet only.** Put the camera in Tether/LAN, send one well-formed Init Command
   Request (`packet_length ≈ 0x50`), and see whether a type-2 Init Command Ack returns. This is a liveness
   test, **not** the overflow. If the port answers, the pre-auth surface is real and can be scoped properly.
   ([19 §4](19-s5-userspace-reverse.md))
3. **`0x9401`/`0x9417`/`0x9605` with real group IDs.** Pull the AF/network/event group bases from the app's
   ID tables, send one read each with a health check on both sides. Cheap, read-only, and it either opens
   three observation channels or closes them. ([16 §4](16-ptp-api-surface.md))

One loose end is deliberately **not** in this list because it is not an experiment on the camera's settings but
a hunt for another store: **where are AF mode and drive mode kept?** They survive a power cycle and are not in
the config partition ([21 §7](21-config-write-bypass.md)), so naming that location is a prerequisite for any
future write primitive that wants them.

The Direct I/O trigger stays the P1 of the roadmap ([12 §4](12-status-and-roadmap.md)); it is not in this
list because it is not a "next experiment" but a work package — it needs the descriptor to survive the
camera's format-first admission policy, which is the open engineering problem.

---

## 5. Guardrails

* **No power, format or delete opcodes:** `0x940D`, `0x100F`, `0x100B`, `0x1013`.
* **No malformed 15740 packet** before the standard Init probe succeeds.
* **No record-header edits** (`idx`/`len`/`type`) in the config blob without a verified baseline export.
* **No `program` entry writes**, no bootloader, no `usbcharge`. A brick has no recovery.
* **Every config experiment starts with an export and ends with a diff.** The camera accepts the baseline
  import; that is the only reason the config route is considered safe.
* **No settings write is a write until the re-export matches.** The import returns `0x2001`, and `0x2001` is
  not proof — export, diff, and compare against the blob you sent ([21 §5](21-config-write-bypass.md)).
* **"Byte changed" is not "setting applied".** `iso_max` moves blob bytes and still reads back `0`; WB
  temperature is stored but has no PTP reader. Check the value where a user would
  ([21 §7](21-config-write-bypass.md)).
* **The config partition has no boot-time rollback.** If a blob makes the camera unbootable, the baseline on
  your PC is a file you cannot deliver. That is the only high-risk step in the whole settings track
  ([21 §9.1](21-config-write-bypass.md)).
* **Every write path is one-shot or gated**: the UPD policy is reset by any firmware update; the config
  partition is restored only by a saved export.

---

## 6. Links

* The live ledger and priorities: [12 — Status and roadmap](12-status-and-roadmap.md)
* The two write primitives: [03 — Arbitrary flash write](03-arbitrary-flash-write.md),
  [17 — Config export and import](17-config-export-import.md)
* The one direction that closed by succeeding: [21 — Config write bypass](21-config-write-bypass.md)
* What was ruled out, in detail: [13 — Negative results](13-negative-results.md)
* The interface map the remaining probes draw from: [15](15-ptp-opcode-map.md), [16](16-ptp-api-surface.md)
* The generation that answered the architecture question: [19 — S5 userspace](19-s5-userspace-reverse.md)
