# 15 — The complete PTP opcode map

*The LUMIX Lab APK carries the camera's whole PTP opcode enum: **111 members, 109 real opcodes** — 34 from
the PTP standard block and **75 Panasonic/Lumix vendor opcodes** in four segments. Before 2026-11-30 this
project had sent **eight** opcodes to a camera. This document is the map to test from, not a list of what
works; measured availability is in [16](16-ptp-api-surface.md) (read-only half) and
[17](17-config-export-import.md) (config half).*

---

## 1. Where the list comes from

The enum is `Ls6/z` in the **LUMIX Lab** APK — a different app from LUMIX Sync, using BLE PTP rather than
Wi-Fi. It was dumped from the compiled class as 111 `{name, value}` pairs. `[code-proven]`

The transport difference does not matter for the list: PTP opcodes are a **firmware-level** namespace. What
matters is the other direction — *being in the enum does not mean being implemented on every transport*. The
USB firmware is the only transport we have measured, and it answers `0x2005 OperationNotSupported` for
opcodes it does not have. So the enum is a **superset**: every opcode the camera can speak on any transport,
plus opcodes that exist only in an app's imagination or in a newer model's firmware.

### 1.1 How many opcodes is that?

| Group | Members | Notes |
|---|---:|---|
| Enum members in `Ls6/z` | **111** | name + value, dumped 2026-11-30 |
| `0x0000 CustomUndefined` | 1 | placeholder, not an operation |
| `0x1000 Undefined` | 1 | placeholder for the standard block |
| Standard PTP, `0x1001`–`0x1025` | **34** | standard operations + optional / vendor-extension calls |
| Lumix vendor, `0x91xx` (session / objects) | **20** | §3 |
| Lumix vendor, `0x94xx` (camera control) | **28** | §4 |
| Lumix vendor, `0x96xx` / `0x97xx` (data flow) | **7** | §5 |
| Lumix vendor, `0x99xx` (Flow / Gallery / LUT) | **20** | §6 |
| **Real opcodes** | **109** | 34 standard + 75 vendor |

The working note that called this "the 77 opcodes" counted the **non-standard** subset:
`111 − 34 = 77` = 75 vendor opcodes + the two placeholder members. This document lists all 111 so the
standard block is not silently lost, and uses 109 as the real denominator. All counts above are
`[code-proven]` — they come from the enum dump, not from guessing.

### 1.2 Framing (for every table below)

All commands travel in the same 12-byte container; a command with one parameter is 16 bytes on the wire:

```
offset  size  field
+0x00   4     length      (total container length, little-endian)
+0x04   2     type        (1 = command, 2 = data, 3 = response, 4 = event)
+0x06   2     opcode
+0x08   4     transaction id
+0x0C   ...   parameters (u32 each; the data phase follows in a separate container)
```

Example — the config export of [17](17-config-export-import.md):

```
10 00 00 00 | 01 00 | 21 94 | 0d 00 00 00 | a2 00 00 08
length=0x10  command 0x9421  tid=13         param=0x080000A2
```

### 1.3 Status legend

| Mark | Meaning |
|---|---|
| ✅ | **returned `0x2001` on hardware**, with the parameters shown |
| ⚠ | opcode **exists** (error is `0x2002`/`0x2006`/`0x201D`, not `0x2005`) but no working parameter set yet |
| ⛔ | opcode exists but **rejected the operation tested**; a usable path is not known |
| ❌ | **`0x2005 OperationNotSupported` over USB** — not in this firmware's USB stack |
| · | **not tested** — no evidence either way |

"Reported" means the opcode appears in the `OperationsSupported` array of `0x1001 GetDeviceInfo`; it is not
proof of behaviour (see §7).

---

## 2. Standard PTP block — 34 opcodes

| Opcode | Name | Status | Reported | Note |
|---|---|---|---|---|
| `0x1001` | GetDeviceInfo | ✅ | ✓ | 235-byte DeviceInfo, parsed in [16 §6](16-ptp-api-surface.md) |
| `0x1002` | OpenSession | ✅ | ✓ | `[1]` |
| `0x1003` | CloseSession | ✅ | ✓ | — |
| `0x1004` | GetStorageIDs | ✅ | ✓ | 12 bytes, two IDs: `0x00010000`, `0x00020000` |
| `0x1005` | GetStorageInfo | ⛔ | ✓ | `0x2008 StoreNotAvailable` — card not mounted at test time |
| `0x1006` | GetNumObjects | · | ✓ | untested; same storage dependency as `0x1007` |
| `0x1007` | GetObjectHandles | ⛔ | ✓ | `0x2006 ParameterNotSupported` because storage was unavailable |
| `0x1008` | GetObjectInfo | · | ✓ | untested |
| `0x1009` | GetObject | · | ✓ | untested |
| `0x100A` | GetThumb | · | ✓ | untested |
| `0x100B` | DeleteObject | · | ✓ | untested; **destructive** |
| `0x100C` | SendObjectInfo | · | — | not reported; the object-write path is not exposed over tether |
| `0x100D` | SendObject | · | — | not reported |
| `0x100E` | InitiateCapture | · | — | untested; the vendor shutter path is `0x9404` |
| `0x100F` | FormatStore | · | ✓ | untested; **destructive** |
| `0x1010` | ResetDevice | · | — | untested |
| `0x1011` | SelfTest | · | — | untested |
| `0x1012` | SetObjectProtection | · | — | untested |
| `0x1013` | PowerDown | · | — | untested; **avoid** |
| `0x1014` | GetDevicePropDesc | · | ✓ | untested; the vendor equivalent is `0x9108` |
| `0x1015` | GetDevicePropValue | · | ✓ | untested; the vendor equivalent is `0x9402`/`0x9414` |
| `0x1016` | SetDevicePropValue | · | ✓ | untested; the vendor equivalent is `0x9403` |
| `0x1017` | ResetDevicePropValue | · | — | untested |
| `0x1018` | TerminateOpenCapture | · | — | untested |
| `0x1019` | MoveObject | · | — | untested |
| `0x101A` | CopyObject | · | — | untested |
| `0x101B` | GetPartialObject | · | ✓ | untested |
| `0x101C` | InitiateOpenCapture | · | — | untested |
| `0x1020` | GetVendorExtensionMaps | · | — | untested |
| `0x1021` | GetVendorDeviceInfo | · | — | untested |
| `0x1022` | GetResizeImageObject | · | — | untested |
| `0x1023` | GetFileSystemManifest | · | — | untested |
| `0x1024` | GetStreamInfo | · | — | untested |
| `0x1025` | GetStream | · | — | untested |

**Reading of the standard block:** the camera's USB tether personality is a *settings and control* channel,
not a file-transfer channel. The object-transfer calls are absent from `OperationsSupported` or fail behind
the storage gate, and only one standard call (`0x1004`) produces real data without a mounted card. `[observed]`

---

## 3. Vendor block `0x91xx` — session and objects (20)

| Opcode | Name | Status | Note |
|---|---|---|---|
| `0x9102` | LumixOpenSession | ✅ | the mandatory private session; parameter `[0x00010001]` |
| `0x9103` | LumixCloseSession | ✅ | closes when open; returns `SessionNotOpen` if none |
| `0x9104` | LumixGetDeviceID | ✅ | 40-byte fixed structure, no parameters, no sensitive strings ([16 §3.1](16-ptp-api-surface.md)) |
| `0x9105` | LumixGetTagListInfoSize | ❌ | `0x2005` for every parameter tried — BLE/Wi-Fi only |
| `0x9106` | LumixGetTagListInfo | ❌ | `0x2005` — the one opcode the app-side tag table depends on |
| `0x9107` | LumixGetCapabilityInfoSize | ✅ | `[propID]` → 448 B; `[class, item]` → 56 B |
| `0x9108` | LumixGetCapabilityInfo | ✅ | the capability descriptor stream of [07](07-ptp-capabilities.md) |
| `0x9109` | LumixGetParamNum | ❌ | `0x2005` |
| `0x910A` | LumixGetParamInfoEx | ❌ | `0x2005` |
| `0x910B` | LumixSetParamInfoEx | · | untested |
| `0x910C` | LumixExeParamInfoEx | · | untested — "Exe" implies an action, not a value write |
| `0x9110` | LumixGetObjectInfo | ⚠ | `0x201D` for `[]`, `[0]`, `[1]`, `[2]`; needs a real object handle, which needs a mounted card |
| `0x9111` | LumixGetObject | · | untested |
| `0x9112` | LumixGetPartialObject | · | untested |
| `0x9113` | LumixSkipObjectTransfer | · | untested |
| `0x9114` | LumixGetStorageIDs | ❌ | `0x2005` |
| `0x9115` | LumixGetStorageInfo | ❌ | `0x2005` |
| `0x9116` | LumixSetEventTypeFromCamera | · | untested |
| `0x9117` | LumixStartObjectRW | · | untested — an object read/write session would be interesting |
| `0x9118` | LumixEndObjectRW | · | untested |

The pattern is worth stating: **the vendor object API (`0x9110`–`0x9118`) is not reachable through the
standard storage machinery**, because the standard side cannot get a handle while the card is unmounted. It
is an alternative file-transfer implementation that would need its own handle source.

---

## 4. Vendor block `0x94xx` — camera control (28)

| Opcode | Name | Status | Note |
|---|---|---|---|
| `0x9401` | LumixGetAFInfo | ⚠ | `0x2002` for `[]`, `[0]`, `[1]`, `[0x120100A0]`; most likely a group ID like `0x9402` |
| `0x9402` | LumixGetRecInfo | ✅ | `[groupID]` → TLV current values; `0x02000010` → 152 B / 15 records |
| `0x9403` | LumixSetRecInfo | ✅ | `[propcode]` + `[propcode][vsize][value]`; writes image settings ([07 §6](07-ptp-capabilities.md)). Its write policy rejects `videoformat`, AF mode, drive mode, shutter, aperture, exposure range and WB colour temperature with `0x201D` — **that refusal is bypassed by `0x9422` config import, see [21](21-config-write-bypass.md)** |
| `0x9404` | LumixCtrlRecRelease | · | untested; shutter release |
| `0x9405` | LumixCtrlRecAFAE | · | untested |
| `0x9406` | LumixCtrlSetup | · | untested |
| `0x9407` | LumixCtrl4KRec | · | untested |
| `0x9408` | LumixGetMovieInfo | ✅ | `[groupID]` → TLV; `0x06000010` → 140 B / 10 records — **new in [16 §3.4](16-ptp-api-surface.md)** |
| `0x9409` | LumixSetMovieInfo | · | untested; the movie-side counterpart of `0x9403` |
| `0x940A` | LumixGetSetupInfo | ✅ | TLV `[id][len][value]`; `0x08000011` = clock, the health check |
| `0x940B` | LumixSetSetupInfo | ✅ | the write side of `0x940A` |
| `0x940C` | LumixCtrlMovieRec | · | untested |
| `0x940D` | LumixCtrlPower | · | **deliberately untested** — power control |
| `0x940E` | LumixCtrlPlaySingle | · | untested |
| `0x940F` | LumixCtrlPlayOther | · | untested |
| `0x9410` | LumixCtrlRecOther | · | untested |
| `0x9411` | LumixSendGPSData | · | untested; data-phase parser |
| `0x9412` | LumixCtrlLiveView | · | untested |
| `0x9413` | LumixCtrlGet4KPhotoPict | · | untested |
| `0x9414` | LumixGetParamInfo | ✅ | `[propcode]` → single value; the status family (`0x12xxxxxx`) |
| `0x9415` | LumixSetParamInfo | ⛔ | `0x201D` on the status family; also refuses `0x06` objects — not a usable write |
| `0x9416` | LumixExeParamInfo | · | untested — "Exe" again |
| `0x9417` | LumixGetNetworkInfo | ⚠ | `0x2002`; likely a group ID |
| `0x9418` | LumixSetNetworkInfo | · | untested; network configuration write |
| `0x9419` | LumixCtrlMyPhotoStyle | · | untested |
| `0x9421` | LumixExportConfigFile | ✅ | `[0x080000A2]` → **8,969,677 bytes**; requires `0x9102` ([17](17-config-export-import.md)) |
| `0x9422` | LumixImportConfigFile | ✅ | same tag + the full blob → `0x2001`; **the second write primitive**, and the one that ignores `0x9403`'s write policy ([21](21-config-write-bypass.md)) |
| `0x9423` | LumixSaveConfigFile | · | untested |

---

## 5. Vendor block `0x96xx` / `0x97xx` — data flow (7)

| Opcode | Name | Status | Note |
|---|---|---|---|
| `0x9605` | LumixGetFromEventInfo | ⚠ | `0x2002` for `[]`, `[0]`, `[1]`; needs an event ID |
| `0x9606` | LumixSendDataInfo | · | untested — the metadata half of a generic send |
| `0x9607` | LumixSendData | · | untested — **the generic data-send primitive**, worth a look |
| `0x9706` | LumixGetLiveViewData | · | untested |
| `0x9707` | LumixGetStreamFrameData | · | untested |
| `0x9708` | LumixCtrlHSRAWLiveView | · | untested |
| `0x9709` | LumixGetHSRAWLiveViewData | · | untested |

---

## 6. Vendor block `0x99xx` — Flow, Gallery, LUT (20)

| Opcode | Name | Status | Note |
|---|---|---|---|
| `0x9901` | LumixFlowGetRecInfo | · | untested |
| `0x9902` | LumixFlowStartXMLData | · | untested — starts an XML upload |
| `0x9903` | LumixFlowControlXMLData | · | untested |
| `0x9904` | LumixFlowSendXMLData | · | untested — an XML parser behind it, on the RTOS side |
| `0x9905` | LumixFlowCtrlMoviePlay | · | untested |
| `0x9906` | LumixFlowGetMoviePlayData | · | untested |
| `0x9911` | LumixGallerySetCurrentSD | · | untested — sets the active slot |
| `0x9912` | LumixGalleryGetListCount | · | untested |
| `0x9913` | LumixGalleryGetInfoList | · | untested |
| `0x9914` | LumixGalleryGetBurstInfoList | · | untested |
| `0x9915` | LumixGalleryGetThumbnail | · | untested |
| `0x9916` | LumixGalleryGetObjectStart | · | untested |
| `0x9917` | LumixGalleryGetObjectData | · | untested |
| `0x9918` | LumixControlCameraMode | · | untested |
| `0x9921` | LumixLutGetFileData | ❌ | `0x2005` for every shape, including the app's 5-byte form — USB has no LUT read |
| `0x9922` | LumixLutStartFileData | · | untested — a LUT write would land in the `lut_data` flash region |
| `0x9923` | LumixLutCancelFileData | · | untested |
| `0x9924` | LumixLutSendFileData | · | untested |
| `0x9931` | LumixSelectTransferGetInfoList | · | untested |
| `0x9932` | LumixSelectTransferGetData | · | untested |

The LUT path is the one gap in this block that matters: `0x9921` being absent on USB means the **read**
half of the LUT flow is unavailable, so a write through `0x9922`/`0x9924` cannot be verified by reading it
back over the same channel.

---

## 7. What has actually been exercised

| Family | Sent to a camera | Working | Exists, params missing | Not implemented (`0x2005`) | Rejected | Untested |
|---|---:|---:|---:|---:|---:|---:|
| Standard `0x10xx` | 6 | 4 | — | — | 2 | 28 |
| `0x91xx` | 12 | 5 | 1 | 6 | — | 8 |
| `0x94xx` | 11 | 8 | 2 | — | 1 | 17 |
| `0x96xx`/`0x97xx` | 1 | — | 1 | — | — | 6 |
| `0x99xx` | 1 | — | — | 1 | — | 19 |
| **Total** | **31** | **17** | **4** | **7** | **3** | **78** |

So **31 of the 109 opcodes have ever been sent**, and 17 of those returned `0x2001`. The map's value is the
other 78: it turns "we don't know what else the camera speaks" into a finite, prioritised test list.
`[observed]` for the status column, `[code-proven]` for the denominator.

### 7.1 What the highest-value untested opcodes are

| Rank | Opcode | Why it is interesting | Risk |
|---|---|---|---|
| 1 | `0x9423` SaveConfigFile | the third member of the config family; may persist a working copy | medium |
| 2 | `0x9607` SendData | a **generic** data send; if it reaches the same shared-memory path as `cam.cgi` `senddata`, it is an alternative upload channel | medium |
| 3 | `0x9902`–`0x9904` Flow XML | an XML parser on the receiving side, never fed a packet | medium |
| 4 | `0x9922`–`0x9924` LUT write | official app path; writes the `lut_data` region ([02](02-flash-layout.md)) | medium |
| 5 | `0x9416` ExeParamInfo | "execute", not "set" — semantics unknown | medium |
| 6 | `0x9117`/`0x9118` object RW | a file-transfer session with its own handle model | medium |
| 7 | `0x9401`/`0x9417`/`0x9605` | one group ID each would unlock AF, network and event info | low |
| 8 | `0x910B`/`0x910C` | the "Ex" parameter family; possibly the missing write for `0x06` settings | medium |
| 9 | `0x940D` CtrlPower | power state control | **high — do not** |
| 10 | `0x100F` FormatStore | formats the card | **high — destructive** |

---

## 8. What the map does and does not say

**Does say:**

* The camera's protocol surface is **more than ten times** larger than the eight opcodes the project had
  probed before this dump. The vendor segments are not random: `0x91xx` is session/object management, `0x94xx`
  is camera control, `0x96xx`/`0x97xx` is streaming, `0x99xx` is app-level Flow/Gallery/LUT. `[code-proven]`
* There is exactly **one config import** (`0x9422`) and one export (`0x9421`) — no `policy`, EEPROM or
  firmware opcode exists in the enum. That is consistent with the config blob containing no policy fields
  ([17 §7](17-config-export-import.md)). `[code-proven]` + `[observed]`
* The opcode space contains **no debug or service opcode**. Everything factory-related lives on another
  channel (the service-mode USB personality of [11](11-service-mode.md), or the `facteth` CGI path of
  [18](18-facteth-and-port-scan.md)). `[code-proven]`

**Does not say:**

* Whether an opcode is implemented on **USB**, BLE or Wi-Fi. Only `0x2005` answers that per transport.
* What the parameters mean. `0x9107` and `0x9402` both looked like "get a number" until the parameters were
  found; `0x9415` looked writable until the right family was tried.
* Anything about response sizes or parser behaviour. Those are in [16](16-ptp-api-surface.md).

---

## 9. Probing safely

The convention used for every test in [16](16-ptp-api-surface.md) and [17](17-config-export-import.md):

1. `0x1001` → `0x1003`/`0x9103` cleanup → `0x1002 [1]` → **`0x9102 [0x00010001]`**.
2. Health check `0x940A [0x08000011]` (18 bytes) before and after anything unfamiliar.
3. One command at a time, 0.3 s apart; 5 s read timeout; **stop on the first timeout** — do not retry into a
   wedged channel.
4. Never send `0x940D`, `0x100F`, `0x100B`, `0x1013`, `0x9404` without a specific reason and a plan.
5. Close with `0x9103` → `0x1003`; if the channel is wedged, a libusb reset recovers it
   ([07 §6.2](07-ptp-capabilities.md)).

---

## 10. Links

* Measured read-only results: [16 — USB PTP API surface](16-ptp-api-surface.md)
* Config export/import: [17 — Config export and import](17-config-export-import.md)
* Object model behind `0x9108`: [07 — PTP capability surface](07-ptp-capabilities.md)
* Where the 151 objects came from: [14 §3](14-what-worked.md)
* What is still worth testing: [20 — Remaining directions](20-remaining-directions.md)
