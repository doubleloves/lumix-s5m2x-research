# 20 — Remaining directions

*What the second half of 2026-11-30 closed, what it opened, and the one sentence that orders everything
else. The short version: seven directions died, two write primitives now exist, and every path still alive
ends at the same missing component — a **read primitive**.*

> This is a **synthesis** document: each row links to the document that carries the evidence tag, and nothing
> here is new evidence. Read the linked section before acting on a row.

---

## 1. Seven directions closed today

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

---

## 2. What is still alive, ranked

Score = value (1–5, contribution to breaking the deadlock) × feasibility (1–5, with today's knowledge). It is
a cost-effectiveness number, **not** the ranking key: the order is "can it produce a read or code execution
directly", then cost.

| Rank | Direction | Value | Feasibility | Score | Risk | First step |
|---|---|---:|---:|---:|---|---|
| 1 | **Direct I/O backdoor trigger** (P1) | 5 | 2 | 10 | low (RAM only) | get the 44-byte descriptor into a sector the camera writes after mount |
| 2 | **`ptpip` 15740 pre-auth overflow** | 5 | 3 | 15 | **high** (guaranteed crash, possible RCE) | one *standard* Init packet in Tether mode, to prove the port is live |
| 3 | **Config import as a general settings writer** | 4 | 5 | 20 | low | change `videoformat` in the menu, diff, import a modified value |
| 4 | **`program` tail write + official-package recovery** | 4 | 3 | 12 | **brick** | write a 64 KiB marker to a non-entry tail, boot, reinstall the official package |
| 5 | **The 78 untested opcodes** | 3 | 5 | 15 | low–medium | `0x9423`, `0x9607`, `0x9902`–`0x9904`, `0x9922`–`0x9924` |
| 6 | **`0x9401`/`0x9417`/`0x9605` group IDs** | 2 | 4 | 8 | low | take real group IDs from the APK tables, not guesses |
| 7 | **S5M2X rootfs** (still unobtainable) | 4 | 2 | 8 | low | dump it; every `cam.fcgi`/`psm` question left in [19](19-s5-userspace-reverse.md) reopens |
| 8 | **`cam.fcgi` Host-header overflow** | 4 | 4 | 16 | low to test | one 300-byte `Host:` header against `mode=getstate` (S5 build's copy is dead code) |
| 9 | Hardware faces (HDMI EDID, hot shoe, lens) | 2 | 1 | 2 | hardware | needs capture hardware; no Linux driver to audit |

The ordering is deliberately not just the score. Ranks 1 and 2 can produce a **read** or **code execution**;
ranks 3–6 can only improve settings control or the opcode map, so they are cheap but not program-defining.
Rank 8 is the cheapest "maybe RCE" left; rank 9 is a hardware project, not a software one.

### 2.1 Why the config import is rank 3 and not rank 1

It is the cheapest, safest, most reliable primitive in the project — but it is confined to the settings
partition. It cannot read `program`, cannot choose an address, and cannot reach `eep_fix`. It matters because:

* it proves that a **`0x9403`-rejected field can be written** (the write policy lives in the PTP command path,
  not in the import path);
* it gives a **settings oracle** — anything the menu can change, the blob can be diffed and re-imported;
* it is a **recovery path** for any settings experiment, not a path into the firmware.

It is the first thing to use for a quick win, not the thing that ends the project.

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
| Verified | 64 KiB → 100 % `0xFF`, restore 0-byte diff | 1-byte setting applied and persisted |
| Reads back? | no | **yes** (0x9421) |

And it still cannot read the one thing that matters: the existing contents of flash or DRAM. That is why

> **We now have two independent persistent flash write primitives. What we still lack is a read primitive —
> that is the single missing piece.**

With a read primitive the roadmap collapses: flash read → read-modify-write on compiled code → L2; DRAM read
→ `program` plaintext → key schedule → L4; RTOS memory read → the SD/LDB parsers reopen. Without one, every
remaining write is blind and every hypothesis about what executes stays a hypothesis.

---

## 4. The next three experiments

Ordered by information per unit of risk, not by ambition:

1. **`videoformat` through the config import.** Switch the recording family in the camera menu, export,
   diff, import a changed value, read back with `0x9408`. Answers "can the blob write what PTP refuses?"
   and maps the field that `0x9403` rejects with `0x201D`. Zero new tooling; a baseline export is the
   recovery path. ([17 §12](17-config-export-import.md))
2. **15740, standard Init packet only.** Put the camera in Tether/LAN, send one well-formed Init Command
   Request (`packet_length ≈ 0x50`), and see whether a type-2 Init Command Ack returns. This is a liveness
   test, **not** the overflow. If the port answers, the pre-auth surface is real and can be scoped properly.
   ([19 §4](19-s5-userspace-reverse.md))
3. **`0x9401`/`0x9417`/`0x9605` with real group IDs.** Pull the AF/network/event group bases from the app's
   ID tables, send one read each with a health check on both sides. Cheap, read-only, and it either opens
   three observation channels or closes them. ([16 §4](16-ptp-api-surface.md))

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
* **Every write path is one-shot or gated**: the UPD policy is reset by any firmware update; the config
  partition is restored only by a saved export.

---

## 6. Links

* The live ledger and priorities: [12 — Status and roadmap](12-status-and-roadmap.md)
* The two write primitives: [03 — Arbitrary flash write](03-arbitrary-flash-write.md),
  [17 — Config export and import](17-config-export-import.md)
* What was ruled out, in detail: [13 — Negative results](13-negative-results.md)
* The interface map the remaining probes draw from: [15](15-ptp-opcode-map.md), [16](16-ptp-api-surface.md)
* The generation that answered the architecture question: [19 — S5 userspace](19-s5-userspace-reverse.md)
