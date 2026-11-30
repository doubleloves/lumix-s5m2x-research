# 16 — The USB PTP API surface: what the camera actually answers

*The opcode map of [15](15-ptp-opcode-map.md) says what the protocol *can* contain. This document records
what one firmware (V2.7) actually answers over USB tether: **14 purpose-chosen read-only opcodes, 5 sessions,
108 commands, 0 timeouts, 0 wedged channels**. Four work, one exists with unknown parameters, six are absent
from the USB stack, three need state we could not create. The single most useful result is `0x9408`, which
reads the movie-configuration group that no other opcode could read.*

---

## 1. Test conditions

| Item | Value |
|---|---|
| Camera | DC-S5M2X (MC8223X), firmware **V2.7** |
| Personality | USB **PID `0x2382` (PC Tether)**, class `0x06/1/1` |
| Endpoints | OUT `0x01`, IN `0x81`, interrupt IN `0x82` |
| Host | Windows 11, Python 3.12.10, `pyusb` + WinUSB (no driver rebind needed) |
| Nature | **read-only** — no write, control, power or shutter opcode sent |
| Volume | 5 sessions, **108 commands**, 17 health checks, **0 timeouts, 0 hangs** |
| Session sequence | `0x1001` → cleanup `0x1003`/`0x9103` → `0x1002 [1]` → `0x9102 [0x00010001]` |
| Health check | `0x940A [0x08000011]` → `0x2001`, 18-byte clock TLV |

Every result below is `[observed]` on that body. The commands were paced at 0.3 s and the probe was built to
stop on the first no-response, so the absence of a hang is a property of the opcodes tested, not luck.

---

## 2. Results at a glance

| # | Opcode | Name | No params | Parameters tried | Best return | Data | Verdict |
|---|---|---|---|---|---|---|---|
| 1 | `0x9104` | LumixGetDeviceID | **`0x2001`** | — | `0x2001` | **40 B** | ✅ works |
| 2 | `0x9105` | LumixGetTagListInfoSize | `0x2005` | `0`, `1` | `0x2005` | 0 | ❌ not on USB |
| 3 | `0x9106` | LumixGetTagListInfo | `0x2005` | `0`, `1`, `2` | `0x2005` | 0 | ❌ not on USB |
| 4 | `0x9107` | LumixGetCapabilityInfoSize | `0x2006` | `0`, `1` | **`0x2001`** | **448 B / 56 B** | ✅ works (parameter = real ID) |
| 5 | `0x9109` | LumixGetParamNum | `0x2005` | `0`, `1` | `0x2005` | 0 | ❌ not on USB |
| 6 | `0x910A` | LumixGetParamInfoEx | `0x2005` | `0`, `1`, `2` | `0x2005` | 0 | ❌ not on USB |
| 7 | `0x9110` | LumixGetObjectInfo | `0x201D` | `0`, `1`, `2` | `0x201D` | 0 | ⚠ exists, parameter unknown |
| 8 | `0x9114` | LumixGetStorageIDs | `0x2005` | — | `0x2005` | 0 | ❌ not on USB |
| 9 | `0x9115` | LumixGetStorageInfo | `0x2005` | `0`, `1`, `2` | `0x2005` | 0 | ❌ not on USB |
| 10 | `0x9401` | LumixGetAFInfo | `0x2002` | `0`, `1`, `0x120100A0` | `0x2002` | 0 | ⚠ exists, needs group/state |
| 11 | `0x9402` | LumixGetRecInfo | `0x2002` | `0`, `1` | **`0x2001`** | **152 B** | ✅ works (parameter = group ID) |
| 12 | `0x9408` | LumixGetMovieInfo | `0x2002` | `0`, `1` | **`0x2001`** | **140 B / 10 B** | ✅ works (parameter = group ID) ★ |
| 13 | `0x9417` | LumixGetNetworkInfo | `0x2002` | `0`, `1` | `0x2002` | 0 | ⚠ exists, needs group/state |
| 14 | `0x9605` | LumixGetFromEventInfo | `0x2002` | `0`, `1` | `0x2002` | 0 | ⚠ exists, needs event ID |

**Count: 4 working, 1 present-but-unknown, 6 absent, 3 present-but-gated.** The six absent ones are
reported by the app-side code as BLE/Wi-Fi calls; on USB they are not implemented at all. **All rows are
`[observed]`.**

### 2.1 Return codes seen in this run

| Code | Name | Where it appeared |
|---|---|---|
| `0x2001` | OK | success |
| `0x2002` | GeneralError | unknown **group ID**, or camera state wrong (`0x9401/02/08/9417/9605`) |
| `0x2005` | OperationNotSupported | opcode absent from the USB firmware (6 in this run) |
| `0x2006` | ParameterNotSupported | opcode present, parameter value/count wrong (`0x9107` with `0`/`1`) |
| `0x2008` | StoreNotAvailable | storage not mounted (`0x1005`) |
| `0x201D` | InvalidParameter | parameter malformed (`0x9110` with `0`/`1`/`2`) |

The important discrimination: **`0x2005` is the only proof of absence**. `0x2002` and `0x201D` mean the
opcode ran and rejected the input, so a better parameter may still succeed — which is exactly what happened
with `0x9107`, `0x9402` and `0x9408`.

---

## 3. The four that work

### 3.1 `0x9104` LumixGetDeviceID — a 40-byte fixed structure

No parameters, no Lumix session needed beyond `0x9102`; response is a 40-byte, all-`u32` structure:

| Offset | `u32` | Interpretation |
|---:|---|---|
| `+0x00` | `0x00010001` | format/version 1.1 — the same value `LumixOpenSession` takes |
| `+0x04` | `0x07E70001` | high half `0x07E7` = 2023; looks like a production-year / model-family code |
| `+0x08` | `0x0000001C` | 28 |
| `+0x0C` | 0 | — |
| `+0x10` | 0 | — |
| `+0x14` | 0 | — |
| `+0x18` | `0x00000008` | — |
| `+0x1C` | `0x12111111` | bit flags (alternating `0x11`/`0x12` bytes) |
| `+0x20` | `0x00000001` | — |
| `+0x24` | `0xFFFFFFF1` | signed −15; looks like an offset/calibration value |

**It is invariant** across sessions, across reboots, and byte-identical to the `sync_list.bin` captured on
the same body earlier that day. It contains **no ASCII, no serial number, no firmware string** — the actual
identity data lives in standard `0x1001`, which we do not reproduce here. So this opcode is not a
data-leak; it is a protocol handshake artefact. `[observed]`

### 3.2 `0x9107` LumixGetCapabilityInfoSize — a metadata-size table, not a count

The name suggests a single number. It is not: it returns one record per requested ID, and the two-argument
form returns two records.

```
record := { u32 id; u32 recordLen; u8 body[recordLen] }   // recordLen = 20 in every observed record
body   := { u32 20; u32 0x00010001; u32 0; u32 n; u32 bytes }
```

`n` is the number of child records, `bytes` the total size of their descriptors. With `[0x02000010]` the
response is **448 bytes / 16 records**: the group record (`n = 15`, `bytes = 0x0686 = 1,670`) followed by
15 child records `0x02000011`–`0x0200001F`, one per sub-property, each with `n = 1` and a per-property
descriptor size. With `[0x08000010, 0x08000014]` it is **56 bytes / 2 records** (`bytes = 186` and `158`).

The parameter must be a **real ID**: with `0` or `1` the camera answers `0x2006`, not `0x2001`. Both the
one- and two-parameter forms are accepted, which matches the app's
`GetCapabilityInfoSize(category, item)` call shape after `raw & 0xFFFFFFFF`. `[observed]`

### 3.3 `0x9402` LumixGetRecInfo — group ID → current values

```
response := sequence of { u32 id; u32 len; u8 value[len] }   // no outer header
```

With `[0x02000010]` (the photo-style group) it returns **152 bytes / 15 records**, the current value of each
sub-property `0x02000011`–`0x0200001F`:

| id | len | value | id | len | value |
|---|---:|---|---|---:|---|
| `0x02000011` | 2 | `0000` | `0x02000019` | 2 | `0100` |
| `0x02000012` | 2 | `0000` | `0x0200001A` | 2 | `0102` |
| `0x02000013` | 2 | `0000` | `0x0200001B` | 2 | `0100` |
| `0x02000014` | 2 | `0000` | `0x0200001C` | 2 | `0000` |
| `0x02000015` | 2 | `0102` | `0x0200001D` | 4 | `FFFFFFFF` |
| `0x02000016` | 2 | `0000` | `0x0200001E` | 2 | `0200` |
| `0x02000017` | 2 | `0000` | `0x0200001F` | 2 | `0000` |
| `0x02000018` | 2 | `0000` | | | |

The parameter is a **group base ID**, not a property code and not `0`/`1`. A wrong group returns `0x2002`
instantly, with no data. This is the "batch read current values" entry point the app uses with
`0x02000080` / `0x02000010`; `0x9414` remains the single-value reader. `[observed]`

### 3.4 `0x9408` LumixGetMovieInfo — the movie group, finally readable ★

Same TLV shape as `0x9402`. With `[0x06000010]` it returns **140 bytes / 10 records** — the current values of
the movie-configuration group (`MovConfig`, `0x06xxxxxx`), which `0x9402` and `0x9414` had always refused
with `0x2002`:

| id | len | value | Reading |
|---|---:|---|---|
| `0x06000011` | 2 | 2 | — |
| `0x06000012` | 2 | 2 | — |
| `0x06000013` | 2 | `0x0347` = 839 | video format/quality code |
| `0x06000014` | 2 | **7** | recording-format family (7 = MP4 Lite) |
| `0x06000015` | 2 | 0 | image area — note the index encoding, below |
| `0x06000019` | 14 | `[1,1,1,1,0,1,1]` | 7 × `u16` flags |
| `0x0600001A` | 30 | `[1,24,839,839,2997,32768,29,272,50,0,1,0,1,1,2]` | 15 × `u16`; `2997` ≈ 29.97 × 100 ⇒ frame-rate/bitrate/resolution bundle |
| `0x0600001B` | 2 | 1 | — |
| `0x0600001E` | 2 | 0 | — |
| `0x0600001F` | 2 | 0 | — |

A single-ID read `[0x06000014]` returns **10 bytes**: `[id][2][7]`.

**Cross-check (this is why the encoding is trustworthy):** `0x9108 [0x06000014]` returns a 102-byte
descriptor whose current value is **7** and whose allowed set is **{7, 2, 3, 6}** — exactly the value
`0x9408` reported. So for `0x06000014` the two opcodes agree, and the camera's current family really is 7.
`[observed]`

**Write side — `0x9403` refuses this ID, but the config import does not.** `0x9403 [0x06000014]` returns
`0x201D`, so the movie group is read-only over PTP. It is *not* read-only via `0x9422`: the same value is
carried by the config blob at **`0x000A06`** (format family + 3), and a one-byte edit plus a recomputed
checksum changes it — applied, read back as `3`, and re-exported byte-identically. The write policy therefore
lives in the PTP command path, not in the settings store. See
[21 — The config import is a write-policy bypass](21-config-write-bypass.md). `[observed]`

**Caveat — some fields are index-encoded.** `0x9108 [0x06000015]` reports current `0x1000` (FULL) with
allowed `{0x1000, 0x1002, 0x1001}`, while `0x9408` returns `0` for the same ID. The movie-info reader
compresses some fields to a small index instead of the property-code value. **Calibrate every field against
`0x9108` before interpreting it**; do not assume `0x9408` returns raw property values everywhere.

**Why it matters:** this closes the gap recorded in [07 §6](07-ptp-capabilities.md) — the `0x06` family was
readable only as a list of allowed values, never as the current value. `0x9408` gives the current value of the
whole group in one 140-byte response, which makes "change a menu setting → read the movie group" a viable
state-oracle loop without the Wi-Fi channel.

---

## 4. The ones that exist but need a key

| Opcode | Error for `0`/`1` | Why "exists" |
|---|---|---|
| `0x9110` LumixGetObjectInfo | `0x201D` | parameter is not a simple handle; real handles need a mounted card (`0x1007` failed with `0x2008`) |
| `0x9401` LumixGetAFInfo | `0x2002` | identical error pattern to `0x9402`/`0x9408` with a wrong group ID |
| `0x9417` LumixGetNetworkInfo | `0x2002` | same pattern; also probably needs Wi-Fi state |
| `0x9605` LumixGetFromEventInfo | `0x2002` | same pattern; needs an event ID or a subscription |

The deduction is by analogy: `0x9402` and `0x9408` return the **same `0x2002`** for a wrong parameter, then
`0x2001` the moment a real group ID is supplied. On that evidence these four are gated on a missing
parameter (or missing state), **not** missing from the firmware. `[observed]` for the error codes,
`[inferred]` for the gating. They deserve one focused retry each, with the real ID taken from the app's ID
tables rather than guessed.

---

## 5. The six that are not on USB — and the one that matters

`0x9105`, `0x9106`, `0x9109`, `0x910A`, `0x9114`, `0x9115` return **`0x2005` for every parameter shape
tried**, including zero parameters. That is an opcode-level "no", not a parameter error.

The important one is **`0x9106` LumixGetTagListInfo**: it is the app-side tag table, and it is **not
reachable over USB**. If the tag list is needed, it has to come from the BLE or Wi-Fi PTP transport — the
LUMIX Lab app uses BLE, and this project has no BLE capture yet. The same class of absence was confirmed for
`0x9921` LUT read over USB in [17](17-config-export-import.md)'s companion test.

This is a **transport-scoped** result, not a model-scoped one: the opcode exists in the enum, and a BLE
session may well answer `0x2005`-free. The only way to know is to test the same batch over BLE. `[observed]`

---

## 6. DeviceInfo is not the capability list

`0x1001 GetDeviceInfo` (235 bytes) reports:

| Field | Value |
|---|---|
| StandardVersion | `0x0064` (PTP 1.0) |
| VendorExtensionID | `0x0000001C` |
| VendorExtensionVersion | `0x0064` |
| FunctionalMode | 0 |
| `OperationsSupported` | **19** |
| `EventsSupported` | **20** (including vendor `0xC1xx` / `0xC2xx` events) |
| DevicePropertiesSupported | 5001 |
| CaptureFormats | empty |
| ImageFormats | 3001, 3006, 300D, 3800, 3801 |
| Manufacturer / Model | Panasonic / DC-S5M2X |
| DeviceVersion | 2.7 |

The 19 operations are: `0x1001`–`0x100B`, `0x100F`, `0x1014`, `0x1015`, `0x1016`, `0x101B`, plus **only three
private ones: `0x9102`, `0x9103`, `0x9104`**.

But this run successfully used `0x9107`, `0x9108`, `0x9402`, `0x9408`, `0x9414`, `0x940A` — **six private
opcodes that DeviceInfo does not list**. The conclusion is important enough to state separately:

> `OperationsSupported` is a **hint**, not a capability list. The only reliable negative signal is `0x2005`
> for a specific opcode on a specific transport. `[observed]`

This also means a "only 19 operations are supported, so the surface is small" argument — used in early
planning — was wrong. The real surface is 109 opcodes strong, with 31 exercised so far
([15 §7](15-ptp-opcode-map.md)).

---

## 7. Parameter shapes learned

| Shape | Opcodes | Parameters | Response |
|---|---|---|---|
| **Group → TLV batch** | `0x9402`, `0x9408` | `[u32 groupID]` | `{u32 id; u32 len; value}` repeated |
| **Metadata size** | `0x9107` | `[u32 propID]` or `[u32 class, u32 item]` | `{u32 id; u32 20; [20][0x00010001][0][n][bytes]}` |
| **Descriptor stream** | `0x9108` | `[u32 id]` (list) or `[u32 class, u32 item, u32 1]` (capability block) | record chain with `code = 1/2` descriptors |
| **Fixed structure** | `0x9104` | none | 40 bytes |
| **Unknown** | `0x9110` | not `0`/`1`/`2` | — |
| **Likely group ID** | `0x9401`, `0x9417`, `0x9605` | probably `[u32 groupID]` | — |

**Group-ID convention** (consistent with [07 §4](07-ptp-capabilities.md)): the high 16 bits are the class —
`0x0200` image settings, `0x0600` movie, `0x0800` system setup, `0x1200` status — and the low 16 bits are the
page/slot. `0x9402`/`0x9408` want the **group base** (`0x02000010`, `0x06000010`); `0x9414` wants the
**specific property code** (`0x020000A2`). Mixing those up is the usual reason for `0x2002`.

---

## 8. Which read gives the most

| Opcode | One call returns | Information |
|---|---|---|
| `0x9108` ListProperty | metadata + current value + **all allowed values** | ★★★★★ most complete, longest |
| `0x9408` GetMovieInfo | every child of a `0x06` group, current values only | ★★★★ new capability |
| `0x9402` GetRecInfo | every child of a `0x02` group, current values only | ★★★★ faster than 15 × `0x9414` |
| `0x9414` GetParamInfo | one property (status family `0x12`) | ★★★ point read |
| `0x9107` GetCapabilityInfoSize | descriptor sizes only, no values | ★★ helper |
| `0x9104` GetDeviceID | 40-byte fixed ID, no secrets | ★ identity only |

A practical loop: use `0x9108` once per group to learn the schema and allowed values, then `0x9402`/`0x9408`
to poll current values cheaply, and `0x9414` for the status family that has no descriptor.

---

## 9. What this run does and does not prove

**Proves:**

* The private read surface is **at least six opcodes larger** than DeviceInfo claims. `[observed]`
* `0x9408` reads the movie group that was previously write-only/invisible; its `0x06000014` value is
  corroborated by `0x9108`, and that field turned out to be **writable through `0x9422`** even though `0x9403`
  refuses it ([21](21-config-write-bypass.md)). `[observed]`
* Six app-side opcodes (`0x9105/06/09/0A/9114/9115`) are genuinely absent from the USB firmware. `[observed]`
* 108 read-only commands with one real group ID caused **no crash, no timeout, no session loss**. `[observed]`

**Does not prove:**

* That the absent six are absent on BLE/Wi-Fi — that is untested.
* That `0x9401/0x9417/0x9605` will work with the right group ID — only that they are not rejected as
  unsupported. `[inferred]`
* That `0x9108`/`0x9408`/`0x9402` are safe against malformed lengths. This run sent **well-formed**
  commands by design; the container is self-describing and is an obvious future fuzz target
  ([12](12-status-and-roadmap.md)).

---

## 10. Reproducing

```bash
# the client is the same one used for the capability map
python tools/ptp/ptp_client.py info                      # 0x1001 + 0x9102 session
python tools/ptp/ptp_client.py cap 0x02000010            # 0x9107 + 0x9108
python tools/ptp/ptp_client.py get 0x02000010            # 0x9402 group read
python tools/ptp/ptp_client.py status                    # 0x9414 family
```

For a raw probe, send the four containers of [15 §1.2](15-ptp-opcode-map.md) and check the response code
before interpreting the data. Keep the 0.3 s pacing and the health check; a wedged session costs a reset and
a reboot, not a setting.

---

## 11. Links

* Full opcode map and status legend: [15 — PTP opcode map](15-ptp-opcode-map.md)
* What the config channel adds: [17 — Config export and import](17-config-export-import.md)
* The write-policy bypass, using `0x06000014` as the worked example: [21](21-config-write-bypass.md)
* Object model behind the group IDs: [07 — PTP capability surface](07-ptp-capabilities.md)
* What remains on this interface: [20 — Remaining directions](20-remaining-directions.md)
