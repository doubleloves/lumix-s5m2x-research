# 07 — PTP capability surface

*Everything the camera will tell you about itself over USB PTP, and the object model behind it. Based on
151 captured `0x9108` responses (28,230 bytes total) plus `0x9402`/`0x9414` value reads.*

---

## 1. Getting a session at all

The camera exposes two USB personalities that matter:

| Mode | VID:PID | Interface | What works |
|---|---|---|---|
| PC (Storage) | `04DA:…` | class `0x08` mass storage | two card readers appear; no PTP |
| PC (Tether) | `04DA:2382` | class `0x06/1/1` | PTP, endpoints `0x01` OUT / `0x81` IN / `0x82` interrupt-IN |

`Standard OpenSession(0x1002, [1])` succeeds, but **every private operation returns an error** until you
open the vendor session. The magic call is:

```
LumixOpenSession (0x9102)  parameter: [0x00010001]   → response 0x2001 (OK)
```

`0x201D InvalidParameter` is what you get for `[]` or `[1]`; the value `0x00010001` looks like a storage
ID. After 0x9102, the private operations become available. `[observed]`

| Code | Name | Params | Returns |
|---|---|---|---|
| `0x9102` | LumixOpenSession | `[0x00010001]` | `0x2001` |
| `0x9103` | LumixCloseSession | — | — |
| `0x9104` | LumixGetDeviceID | — | device id blob |
| `0x9107` | LumixGetCapabilityInfoSize | `[id]` | size of the descriptor |
| `0x9108` | LumixGetCapabilityInfo | `[id]` | TLV descriptor stream (§3) |
| `0x9402` | GetProperty | `[propcode]` | current value + sub-properties |
| `0x9403` | SetProperty | `[propcode]` + data | `0x2001` / error |
| `0x940A` / `0x940B` | Get/SetSetupInfo | `[object]` | setup tree (same record format) |
| `0x9414` | GetParamInfo | `[object]` | value-only objects (status family) |
| `0x9415` | SetParamInfo | `[object]` + data | write path for parameter objects |

Blocked on this firmware: `0x9105/0x9106 GetTagListInfo` (`0x2005`), `0x9109 GetParamNum` (`0x2005`),
`0x9415 SetParamInfo` for the status family (`0x201D`). Those belong to the app/BLE side and are not exposed
over USB tether mode. `[observed]`

> **Update (late 2026-11-30):** the list above was a partial view. `Ls6/z` in the LUMIX Lab APK holds the
> complete enum — **111 members, 109 opcodes** — and `0x9421 ExportConfigFile` is **not** blocked: it works
> under the `0x9102` session and returns an 8,969,677-byte config blob, which `0x9422` can write back. See
> [15 — PTP opcode map](15-ptp-opcode-map.md), [16 — USB PTP API surface](16-ptp-api-surface.md) and
> [17 — Config export and import](17-config-export-import.md).

---

## 2. The value encoding (`0x9402`, `0x9414`)

A property read returns a record chain:

```
[u32 propcode][u32 value_size][value bytes]
   followed by zero or more: [u32 sub_code][u32 size][bytes]
```

A descriptor (`0x9107`/`0x9108`) uses a different, richer wrapper — see §3.

---

## 3. The capability descriptor format (`0x9108`)

The response is a **TLV record stream**:

```
record := [u32 code][u32 payloadLen][payload]
```

There are exactly two record kinds.

### 3.1 Group record (`payloadLen == 20`, first u32 == 0x14)

| Off | Size | Value | Meaning |
|---:|---:|---|---|
| +0 | 4 | `0x14` | record kind (group) |
| +4 | 2 | 1 | version |
| +6 | 2 | 1 | flags |
| +8 | 4 | 0 | reserved |
| +12 | 4 | `nchild` | number of child records |
| +16 | 4 | `childBytes` | total bytes of the child region |

The child records follow **immediately after** the 20-byte payload and are packed without length prefixes;
each one carries its own length. Total group length = `8 + 20 + childBytes`.

### 3.2 Value record (`payloadLen >= 24`, first u32 == 0)

| Off | Size | Value | Meaning |
|---:|---:|---|---|
| +0 | 4 | 0 | record kind (value) |
| +4 | 2 | 1 | version |
| +6 | 2 | 1 | flags |
| +8 | 4 | 0 | reserved |
| +12 | 4 | 1 | item count (rarely 0) |
| +16 | 4 | `vsize + 2` | value-header length; `4` or `6` → **authoritative element width** |
| +20 | 4 | `valueType` | `1` = range, `2` = enum, `0` = empty |
| +24 | … | value body | |

**type 2 — enumerated list**

```
[u32 2][current: vsize][u32 count][count × vsize]
```

`count` may be 0 (current value only, no choices). The body length must equal
`4 + vsize + 4 + count × vsize`, which lets you derive `vsize` and cross-check against `childBytes`.

**type 1 — range/scalar**

```
[u32 1][reserved: vsize][min: vsize][max: vsize][step: vsize]
```

The first field is always 0 (it is *not* the current value — comparing against `0x940A` proves it). The
`min/max/step` interpretation is nailed by `0x08000011` (TimeSetting): `2000–2099`, `1–12`, `1–31`,
`0–23`, `0–59`, matching the app's own validation ranges. `[observed]`

### 3.3 Three shapes that look like structure but are not

1. **Same-ID wrapper.** Querying a single-value property returns
   `group(P) → group(P) → value`; the inner wrapper is a response artefact, not a third level.
2. **Bare value.** `nchild = 0, childBytes = 0` with a value payload — one object does this.
3. **Empty capability.** `0x9108` succeeds with an empty body. Eleven objects are like this
   (`0x01000013..1D`, `0x08000050`, `0x08000070`): placeholders.

`[code-proven]` data — the parser consumes 151/151 files with 0 leftover bytes and 0 failures.

---

## 4. The object model: `class | page | slot`

```
31..28  class     0x0 notification, 0x1 GPS/position, 0x2 settings/display,
                  0x6 recording, 0x8 system setup, 0x12 status/parameters
27..4   page      one group occupies a 16-slot page; page base = id & 0xFFFFFFF0
3..0    slot      1..F = child of the page base
```

Rules confirmed across all 151 objects:

* children are always `parent+1 … parent+n` and never leave the page;
* page numbers increase within a class, and a missing page means "no object", not "hidden object";
* the two exceptions (`0x01000001`, `0x111AC000`) are event bitmasks, not object IDs.

Examples of the model in the wild: `0x02000010` has all 15 children populated (`…11`–`…1F`);
`0x020000A0` has 3; `0x06000010` has 5.

---

## 5. What is actually there (151 objects)

| Family | Contents | Notable objects |
|---|---|---|
| `0x01` | GPS/position, notifications | `0x01000010` (two 8-byte values, ranges 0–315 / 0–779) |
| `0x02` | the big one: image settings | photo style `0x02000010` (+14 sub-params), ISO `0x02000020` (29 values), WB `0x02000050` (16 + colour temperature), exposure comp `0x02000060` (31), quality `0x020000A2` (5), aspect `0x020000A3` (6), rec mode `0x02000086` (19), metering `0x020000B1` (4), `0x020001D0` (largest: 6 children, 1,664 bytes) |
| `0x06` | recording | video format family `0x06000014` = {MP4 Lite 7, MP4 2, MOV 3, ProRes 6}; video code table `0x06000013`; image area `0x06000015` |
| `0x08` | system setup | date/time `0x08000011` (5 ranges), capture target `0x08000090` (SD/RAM/dual) |
| `0x12` | status/parameters | free space, card status, battery, focal length — **no descriptors**, must be read with `0x9414` |

Totals: **315 unique group records, 119 unique value records**; 31 composite trees, 109 single-value
wrappers, 11 empty. The full ID tree is reproducible with `tools/ptp/ptp_client.py cap-dump`.

### 5.1 Status family (`0x9414`), the one that reads real numbers

| Object | Meaning | Example value |
|---|---|---|
| `0x12000011` / `0x12000012` | remaining shots / capacity counters | 78 |
| `0x12000015` | card status | enum |
| `0x16000010` | battery | 100/100 |
| `0x120100A0` | lens focal length | 20/60 mm (matches the kit lens) |
| `0x12010040` | MF scale bar | no value |

The `0x12` family also shows that `0x9108` returning `0x2006` has two meanings: "object does not exist"
and "object has no descriptor but does have values". Disambiguate with a `0x9414` read.

---

## 6. Writing

`SetProperty` data format (confirmed by writing aspect ratio `0x020000A3`: 2 → 3 → read back 3 → restore 2):

```
data   = [propcode u32][vsize u16][0 u16][value]
params = [propcode]
```

What is writable / read-only:

| Group | Write via PTP? | Note |
|---|---|---|
| Image settings (`0x02`) | **yes** | aspect ratio, ISO, WB, exposure comp, photo style… |
| Recording config (`0x06`) | **no** | `0x9403` returns `0x201D` for every layout tried; `0x9415` also rejected. Use the Wi-Fi channel ([08](08-wifi-camcgi.md)) to change format/quality. |
| System setup (`0x08`) | partially | date/time works; some fields validate against the body state |
| Status (`0x12`) | read-only | no `0x9415` call exists in the app either |

### 6.1 Events

Four vendor events were observed on the interrupt endpoint: `0xC101`, `0xC104`, `0xC107`, `0xC108`. Their
parameters are 32-bit property IDs (e.g. `0x08000010`), i.e. the event tells you *which object changed*,
using the same object model as `0x9108`. `[observed]`

### 6.2 A note on incident handling

One badly formed write (missing the data phase) wedged the PTP session; a libusb `Device.reset()` recovered
it and no setting changed. If you fuzz this interface, budget for session resets and always read back.

---

## 7. Tools

```bash
python tools/ptp/ptp_client.py info            # device, serial, session
python tools/ptp/ptp_client.py props           # enumerate property groups
python tools/ptp/ptp_client.py cap 0x02000010  # 0x9107/0x9108 + TLV decode
python tools/ptp/ptp_client.py get 0x020000A3  # 0x9402
python tools/ptp/ptp_client.py status          # 0x9414 family
```

The client implements container framing, the Lumix session, the TLV decoder and the two value types. It is
read-only except for `set`, which is deliberately not wired to a CLI flag in this release.

---

## 8. What the surface is good for

* **Feature discovery without firmware**: hidden recording formats (`mp4ed`, `avchd`) were found through
  the Wi-Fi menu, but the PTP object map shows the same capabilities in a machine-readable form, including
  the exact enum tables the camera uses to validate them.
* **State oracle**: the status family gives battery, card, focal length and free-space values, which is
  useful to confirm that a write actually took effect.
* **Protocol fuzzing**: the container is simple and self-describing. A malformed `0x9108` ID or a
  truncated value record is a cheap probe; the failure mode observed so far is an error code or a wedged
  session, not memory corruption (see [12](12-status-and-roadmap.md) for the fuzzing plan).
* **It is not a code-execution path.** 151 objects, all descriptors parsed cleanly, no length-driven copy
  into a fixed buffer observed in the response path.

---

## 9. Open questions

1. What are the 11 empty objects? (No descriptor, no value read attempted yet.)
2. Does `0x9415` work for any `0x06` object with a different data layout? Seven layouts were tried, all
   `0x201D`.
3. Is there a hidden `0x9108` page beyond the scanned ranges (`0x0200` page 0x200 was scanned; `0x06`/`0x08`
   to 512)?
4. Can the event channel be used to observe writes made by another channel (e.g. the physical dials), and
   does that leak anything not readable via `0x9402`?
5. Why does `0x9108` refuse the `0x12` family while `0x9414` answers it? (Documented as "no descriptor",
   but the mechanism inside the camera is unknown.)
