# 21 — The config import is a write-policy bypass

*`0x9403` refuses to change `videoformat` (`0x201D`). The same value written into the config blob at
`0x000A06`, with the tail checksum recomputed and pushed back through `0x9422`, is accepted — the camera
applies it, re-exports it byte for byte and keeps it across a power cycle. Four more refused settings —
WB colour temperature, aperture, shutter speed and the speed/angle selector — went through the same channel
and were confirmed **on the camera's own screen**. **The settings importer does not consult the PTP write
policy.** Primitive B is therefore a route to settings the documented API refuses to write, with no policy
byte, no signature and no service mode.*

---

## 1. Bottom line

| # | Claim | Evidence |
|---|---|---|
| 1 | `0x9403 [0x06000014] = 3` returns **`0x201D`** (`rc` 8221) | `[observed]` |
| 2 | The field is in the blob at **`0x000A06`**, encoded as *format family + 3* | `[observed]` |
| 3 | Edit, recompute the checksum, `0x9422` → **`0x2001`**; read-back is the new value and the re-export equals the edited blob | `[observed]` |
| 4 | Four more refused fields — WB colour temperature, aperture, shutter speed, shutter mode — import the same way, and the camera **shows the new values on its own screen** | `[observed]` — storage by re-export, application by **screen** |
| 5 | The rejection lives in the **PTP command path**, not in the settings store | `[inferred]` |

Inference 5 is the only inference about the mechanism: the same field, value and camera give two answers
depending on the write path, and a store-level refusal would have refused both.

**How "application" was observed — two instruments, both `[observed]`.** `videoformat` has a PTP reader
(`0x9408 [0x06000014]`), so its application is read back over the wire. The other four do not: a direct
propcode read (`0x9414 [0x02000052]` and every neighbour) returns `0x2002`, and the group reads that do answer
(§2's read-back column) return a mode or a lumped value, not a dependable current read of the field — for WB
temperature the group hands back the **mode**, not the Kelvin number. Their application was therefore
confirmed **by looking at the camera's screen** after the import — a human observation of the same display a
photographer would use, not a PTP read-back. It is weaker instrumentation than a register read and it is
stronger evidence than "the import returned `0x2001`": the camera is *displaying* what we wrote.

**The grading, field by field.** This is the table to read before quoting anything from this document:

| Field | Blob offset | Encoding | Import | Application | Verdict |
|---|---|---|---|---|---|
| `videoformat` | `0x000A06` | `[observed]` | `[observed]` | `[observed]` — PTP read-back (`0x9408` → `3`) | ✅ **fully proven** |
| WB colour temperature | `0x00D98E` | `[observed]` | `[observed]` | `[observed]` — **screen** showed 5,000 K | ✅ **fully proven** |
| aperture | `0x00DA83` | `[observed]` | `[observed]` | `[observed]` — **screen** showed f/8 | ✅ **fully proven** |
| shutter speed | `0x00DAA6` | `[observed]` | `[observed]` | `[observed]` — **screen** showed 1/100 | ✅ **fully proven** |
| shutter mode (speed / angle) | `0x002CBA` | `[observed]` | `[observed]` | `[observed]` — **screen** switched unit to speed | ✅ **fully proven** |
| AF mode | **not in the blob** | — | — | — | ❌ **unreachable by this path** |
| drive mode | **not in the blob** | — | — | — | ❌ **unreachable by this path** |
| exposure range | unmapped | — | — | — | not tested |

Two consequences that the rest of the document follows from: **every field of the blob we have tried is
writable**, and the method reaches **nothing else** — AF mode and drive mode are not merely unmapped, they
are confidently out of scope (§7).

---

## 2. Why the bypass is needed

`0x9403` is the only PTP setting write that works on this body — `0x9415` is a `0x201D` too
([16 §2](16-ptp-api-surface.md)). It takes the image-settings families and rejects this group outright:

| Setting | propcode | `0x9403` | read-back |
|---|---|---|---|
| `videoformat` | `0x06000014` | **`0x201D`** | 3 (family) |
| AF mode | `0x02000071` | `0x201D` | 5 |
| drive mode | `0x02000081` | `0x201D` | 0 |
| shutter speed / angle | `0x02000031` / `0x02000034` | `0x201D` | 5,000,000 / 18,000 |
| shutter mode (speed / angle) | shutter group — code not pinned | `0x201D` | — |
| aperture | `0x02000041` | `0x201D` | 71 |
| exposure range | `0x02000062` | `0x201D` | `0x800F` |
| WB colour temperature | `0x02000052` | `0x201D` | 5,500 |

Source: the property codes are from [17 §7.3](17-config-export-import.md); the `videoformat` row is from
[16 §3.4](16-ptp-api-surface.md), which is also where the field's read-back is documented. The read-back
column is a **group** read: a direct single-code read (`0x9414 [0x02000052]` and every neighbour) returns
`0x2002`, so these values are only ever visible through `0x9402`/`0x9408` with a real group ID.
Before this work every row of that table was read-only from the host: you could watch a recording-format
change, not cause one. The camera's menu could, so the only question left was where the setting lives.

Two rows of that table are **not** blob fields (§7). Everything else is, which is why the method works.

---

## 3. Method: change the menu, diff the exports

`0x9403` cannot be used to locate these fields — the write is rejected, so there is no "before" state to leave.
The menu becomes the writer and the differential moves one layer up:

```
① export baseline B0      ② change ONE setting in the menu      ③ export B1
④ diff B0 vs B1 → the bytes carrying that setting
⑤ restore through the menu, export, assert a 0-byte diff against B0
```

The signal is clean because the blob does not drift: two exports of an unchanged camera 10 s apart differ by
**0 bytes** (`[observed]`, [17 §1](17-config-export-import.md)). A two-byte signal — one content field, one
checksum byte — is therefore unambiguous.

| Round | Change made in the menu | Bytes different | Reading |
|---|---|---:|---|
| B0 → B1 | video format **and** WB colour temperature | 17 | ❌ ambiguous |
| B1 → B2 | **video format only** (MOV → ProRes) | **2** (content + checksum) | ✅ clean |
| B2 → B3 | MP4 + shutter + aperture + colour temperature + ISO + style + metering | 10 | ⚠ partly attributable |
| later | **shutter only** (1/100 → 1/125) | small | ✅ `0x00DAA6` |
| later | **aperture only** (f/8 → f/11) | small | ✅ `0x00DA83` |
| later | **shutter mode only** (speed ↔ angle) | 1 content byte | ✅ `0x002CBA` |
| later | **four fields in one edit** (aperture + shutter + WB temp + shutter mode) | 6 content bytes (+ checksum) | ✅ deliberate, all four confirmed on the screen (§5.3) |
| later | **AF mode only** | **0** | ❌ **not in the blob** (§7) |
| later | **drive mode only** | **0** | ❌ **not in the blob** (§7) |

Every round ended with an export matching the starting baseline byte for byte, so no diff carries leftover
state. **The lesson was learned twice: one variable per round.** B1 → B2 changed one setting and produced one
content field; the multi-variable rounds created §8's ambiguity and cost more time than they saved.

The last two rows are not failures of the method — they are a **result**. A menu change that produces a
0-byte diff is proof that the setting is not in this snapshot, and it is the reason §7 exists.

---

## 4. The five located offsets

Offsets are relative to the blob start. `videoformat` and the WB temperature sit in the low region
(`0x000000`–`0x060000`: header, records, data blocks — [17 §4.4](17-config-export-import.md)); aperture and
shutter speed sit at `0x00DA83`–`0x00DAA7`, a few bytes apart, which is itself a hint that they share a
record; the speed/angle selector is elsewhere again at `0x002CBA`, which is worth knowing before assuming that
related settings are stored together.

All five are now **fully proven**: offset, encoding, import and a visible effect (§5). The encodings below are
the reusable finding — four different encodings for four different kinds of quantity, each derived from two or
three data points rather than asserted.

### 4.1 `videoformat` — `0x000A06`, `u8`, format family + 3

| Menu state | `0x06000014` (PTP) | blob `0x000A06` | Difference |
|---|---:|---:|---:|
| MOV | 3 | `0x06` | +3 |
| ProRes | 6 | `0x09` | +3 |
| MP4 | 2 | `0x05` | +3 |

**Derivation.** Three observations, three different values, the same +3 every time: the blob byte is the
format *family* code reported for `0x06000014`, plus 3. The family code is not itself a guess — the `0x9408`
reader and the `0x9108` capability descriptor agree on it ([16 §3.4](16-ptp-api-surface.md)). `[observed]`

**Why +3 is unknown** (`[inferred]`, untested): either the blob enum carries three members ahead of MOV that
the PTP side never exposes — a table index, not a family code — or MOV is the fourth row of a table whose first
three rows belong to another menu. It does not affect writing (the offset is the same either way); it decides
whether a value with no menu row can be forced. **Prediction:** `7` (MP4 Lite) is in the allowed set, so the
model predicts `0x0A` there.

### 4.2 WB colour temperature — `0x00D98E`, `u16` LE, Kelvin

| Menu state | blob `0x00D98E` | little-endian u16 | Kelvin |
|---|---:|---:|---:|
| 5000 K | `88 13` | `0x1388` = 5,000 | 5,000 |
| 5600 K | `E0 15` | `0x15E0` = 5,600 | 5,600 |

**Derivation.** Two observations, both *exactly* the Kelvin value: `scale = 1`, `offset = 0`, little-endian
`u16`. One point cannot separate "Kelvin" from "a linear code that happens to coincide at 5,000"; two points
four hundred apart can, and they do. `[observed]` WB **mode** is a separate byte at `0x000007D2`
([17 §7.2](17-config-export-import.md)), which is why selecting the mode and dialling the number are two
independent diffs. **Prediction:** 5,500 K gives `0x157C`.

### 4.3 aperture — `0x00DA83`, `u8`, stop index

| Menu state | blob `0x00DA83` |
|---|---:|
| f/8 | `0x06` = 6 |
| f/11 | `0x07` = 7 |

**Derivation.** One step per stop. The model that fits both points with no free parameter is
`n = 2 · log2(N)` — the **Av** value, with f/1.0 = 0: `2 · log2(8) = 6` exactly, and `2 · log2(11.31) = 7`
exactly (f/11 is 11.31 in exact stops, `8 × √2`). `[observed]` for the two points, `[inferred]` for the model.

**Predictions:** f/5.6 → `0x05`, f/16 → `0x08`, f/4 → `0x04`. **Untested:** whether the camera offers
third-stop apertures at all. If it does, the observed step of exactly 1 per stop says this byte is a
**whole-stop** index (a third-stop index would have moved by 3), so two menu positions inside one stop would
collapse to the same byte — a testable prediction rather than an assumption.

**Confirmed on the screen:** importing `0x06` on a body showing f/11 produced **f/8** on the display (§5.3).

### 4.4 shutter speed — `0x00DAA6`–`0x00DAA7`, `u16` LE, fixed-point APEX time

| Menu state | blob `0x00DAA6`–`07` | u16 LE | Model |
|---|---|---:|---|
| 1/100 | `AB 06` | `0x06AB` = 1,707 | `256 × 6⅔` = 1,706.7 |
| 1/125 | `00 07` | `0x0700` = 1,792 | `256 × 7` = 1,792 |

**Derivation.** The pair is not a denominator (100/125), not a millisecond count (10/8) and not a table
index. It is a **fixed-point APEX exposure time with 256 units per stop**: `0x0700` is exactly `7 × 256`, and
7 stops is 2⁻⁷ s = 1/128 s — the value the menu labels "1/125". `1/100` sits one third-stop below it, and
`256 × 20/3 = 1,706.7 → 1,707`. Both points fit to the integer, which is what makes this more than a guess.
`[observed]` for the two points; the 256-per-stop model is `[inferred]`.

**Predictions:** 1/60 → `0x0600` (Tv 6), 1/80 → `0x0655` (Tv 6⅓), 1/250 → `0x0800` (Tv 8). A third point
settles it; the byte order is confirmed by the carry from `0x06AB` to `0x0700` when the low byte would need to
exceed 255.

**Confirmed on the screen:** importing `0x06AB` on a body showing 1/125 produced **1/100** on the display
(§5.3).

### 4.5 shutter mode (speed / angle) — `0x002CBA`, `u8`, boolean selector

| Menu state | blob `0x002CBA` |
|---|---:|
| speed (time) | `0x00` = 0 |
| angle | `0x01` = 1 |

**Derivation.** A boolean, observed at both values, and the effect is not a number but a **unit change**: after
importing `0x00` on a body configured for angle, the shutter read-out switched from an angle to a time
(§5.3). One observation of each value is enough for a bool. `[observed]`

**Two things this does not tell us.** The property code for the selector has not been pinned (the group reads
back shutter speed and angle as `0x02000031`/`0x02000034`, and writes to those are refused), and the
four-in-one test changed the selector **and** the shutter value together, so we have not characterised how the
same `u16` at `0x00DAA6` is rendered while the selector is in angle mode. Working hypothesis: it is a
`u16` angle in 1/100 degree (`18,000` = 180.00°, which is the read-back [17 §7.3](17-config-export-import.md)
records), but that is `[inferred]` and untested.

---

## 5. The import experiments

### 5.1 `videoformat` — applied, and read back over PTP

Control: `0x9403 SetRecInfo(videoformat = 3)` → **`rc` 8221 = `0x201D`**, nothing written.
Starting state **ProRes** (`videoformat = 6`), so `0x000A06` holds `0x09`:

| Step | Action | Result |
|---|---|---|
| ① | export **D1** | 8,969,677 B, `sha256` `d17010da…`, `D1[0x0A06] = 09` |
| ② | edit `0x000A06: 09 → 06` (ProRes → MOV) | one content byte |
| ③ | recompute the tail checksum | `0x3B → 0x3E` |
| ④ | `0x9422 [0x080000A2]` + the edited blob | **`0x2001`**, 6.6 s |
| ⑤ | read back `videoformat` (`0x9408`, `0x06000014`) | **3** ✅ |
| ⑥ | export **D2** | `sha256` `1b89110e…`, **identical to the edited blob** |
| ⑦ | compare D2 with **B1**, the camera's own earlier MOV export | **identical** |
| ⑧ | restore: import D1, export D3 | **D3 == D1, 0 bytes**, read back `6` |

⑥ separates a settings command from a write: the camera did not normalise the byte, it stored it and echoed it
back. ⑦ closes the loop the strongest way available — the hand-edited blob is byte-identical to one the
**camera itself authored** in that state, so the edit did not merely survive, it reproduced a legitimate state
exactly. ⑤ is what makes this row fully proven: the value is readable over PTP, so application is measured
with the same instrument the rest of this project uses.

### 5.2 WB colour temperature — stored, then confirmed on the screen

A second field, same procedure, same region of the blob — and deliberately chosen because it has no PTP
reader, so the experiment separates *stored* from *observable*:

| Step | Action | Result |
|---|---|---|
| ① | export **D1** | `sha256` `59f5cda8…`, `D1[0x00D98E] = 0x15E0` = **5,600 K** |
| ② | edit `0x00D98E: 0x15E0 → 0x1388` (5,600 K → 5,000 K) | one `u16` |
| ③ | recompute the tail checksum | `0x7D → 0xD7` |
| ④ | `0x9422 [0x080000A2]` + the edited blob | **`0x2001`** (`rc` 8193), 6.6 s |
| ⑤ | health check `0x940A [0x08000011]` | OK |
| ⑥ | export **D2** | `sha256` `2181e931…`, `D2[0x00D98E] = 0x1388` = **5,000 K** ✅ |
| ⑦ | compare D2 with the edited blob | **identical, byte for byte** |
| ⑧ | restore: import D1, export D3 | **D3 == D1, 0 bytes**, back to 5,600 K |

That proved **storage** and nothing more: the camera accepted `0x1388`, kept it and handed it back, but
"stored" is not "used". The application half came from the next experiment (§5.3), where the same field was
written again and the camera's screen was read.

**Why PTP could not answer it.** `videoformat` has a reader; colour temperature does not. A direct single-code
read (`0x9414 [0x02000052]`) returns **`0x2002`**, and so do `0x02000051`, `0x02000031`, `0x02000041`,
`0x02000034`, `0x02000062`, `0x02000071`, `0x02000081` — the whole group is only reachable through
`0x9402`/`0x9408` with a real group ID, and those return the *mode*, not the Kelvin value. `[observed]`

A loose end, recorded and dropped: [17 §7.2](17-config-export-import.md) recorded the colour-temperature mode
as `0x8014`; the group read returned `0x8010`. One bit apart, never reconciled, and — now that the screen
carries the application evidence — not needed for the write.

### 5.3 The four-in-one test — application confirmed on the camera's screen

Four fields in one import, so that one screen check settles all of them. Starting state and target:

```
                     D1 (before)                    edited → imported          screen after import
07  aperture  0x00DA83       0x07  (f/11)          0x06  (f/8)                 ✅ f/8
    shutter   0x00DAA6       0x0700 (1/125)        0x06AB (1/100)             ✅ 1/100
    WB temp   0x00D98E       0x15E0 (5,600 K)      0x1388 (5,000 K)           ✅ 5,000 K
    mode      0x002CBA       0x01  (angle)         0x00  (speed)              ✅ unit switched to speed
```

| Step | Action | Result |
|---|---|---|
| ① | export **D1** | aperture `0x07`, shutter `0x0700`, WB `0x15E0`, mode `0x01` |
| ② | edit all four fields | 6 content bytes |
| ③ | recompute the tail checksum | `0x7C → 0x2E` |
| ④ | `0x9422 [0x080000A2]` + the edited blob | **`rc` 8193**, accepted |
| ⑤ | export **D2** | **byte-identical to the edited blob** ✅ |
| ⑥ | **read the camera's own screen** | **f/8 · 1/100 · 5,000 K · speed** ✅✅✅✅ |
| ⑦ | restore: import D1, export D3 | **D3 == D1, 0 bytes**; screen back to f/11 · 1/125 · 5,600 K · angle |

**What makes this the decisive application check.** The screen is the camera's user-facing state, and it is
the same display a photographer reads. Four independent read-outs changed to the four values written into
four different offsets, and all four reverted when the baseline was re-imported. The bytes are not merely
*stored*; the camera is *using* them. `[observed]` — via **screen**, not PTP.

**What it deliberately does not separate.** The mode byte and the shutter value changed together, so we have
not characterised how `0x00DAA6` is rendered while the selector is in angle mode (§4.5). Both were changed
because the target state required both; a later two-step test (mode first, value second, with an export in
between) would separate them.

### 5.4 The checksum confirms itself, three times

The tail byte is `checksum = (256 − Σ blob[0x0C : −1]) mod 256` ([17 §4.3](17-config-export-import.md)).
Each edit is a small, fully known set of byte changes, so the arithmetic is checkable by hand:

```
#1  videoformat   09 → 06                  sum −3          checksum +3    0x3B → 0x3E  ✅
#2  WB temp       0x15E0 → 0x1388          sum −90         checksum +90   0x7D → 0xD7  ✅
                   bytes 0xE0→0x88 (−88), 0x15→0x13 (−2)
#3  four-in-one   0x07→0x06        (−1)
                  0x0700→0x06AB    (0x00→0xAB = +171, 0x07→0x06 = −1  ⇒ +170)
                  0x15E0→0x1388    (−90)
                  0x01→0x00        (−1)
                  total +78                     checksum −78   0x7C → 0x2E  ✅
```

Three independent edits, magnitudes of 3, 90 and 78, and all three tail bytes moved by exactly the predicted
amount. The third is the strongest: it closes over **six** bytes in **four** fields, so an error in any one
value would miss the checksum by that amount. It also pins the *magnitude* of every change — including the
`0x01 → 0x00` at `0x002CBA`, which would otherwise be a one-byte assumption. What it does not prove is the
*position* of each byte; the diffs did that.

The formula, its coverage boundary (`0x0C`) and its direction are therefore confirmed on real data — and this
is also why an edit that forgets the checksum is a blob the camera has no reason to trust beyond that one
byte.

---

## 6. Properties of the bypass

| Property | Value |
|---|---|
| Policy byte | **not needed** — no service mode, no `ROM BACKUP` |
| Signature / encryption | **none** — no signature field, no ciphertext in the 8.97 MB |
| Root / shell | **not needed** — two PTP sessions over USB |
| Reboot | **not needed** — live on the next read |
| Persistence | **yes** — survives a battery pull ([17 §6.4](17-config-export-import.md)) |
| Integrity gate | one additive checksum byte over `[0x0C : −1]` |
| Addressable range | the **fields of the settings partition**, at fixed offsets — and only those (§7) |
| Arbitrary address | **no** — the import names the partition, never an address |
| Read primitive | **no** — the settings partition only, never `program` |
| Application check | the camera's own **screen**, or a PTP reader where one exists (`0x9408` for `videoformat`) |
| Recovery | re-import a saved baseline (repeatedly verified, 0-byte diff) |
| Time | export 5.3 s, import 6.6 s |
| Barrier to entry | `0x1002` + `0x9102` and the blob; nothing else |

Primitive A needs a service-mode visit and a policy write before it can put a byte anywhere; this needs a USB
cable and a file the camera hands you for the asking. **The API's refusals are not enforced anywhere else — but
neither is the rest of the store: the reach is the blob, and the blob is not the camera (§7).**

---

## 7. Coverage: what the config blob does and does not carry

This section exists because two settings turned out **not** to be in the blob at all. The test is the same
differential as §3, run in the negative direction:

```
change the setting in the camera menu → export → diff against the baseline
0 bytes  ⇒  the setting is not in this snapshot
```

| Setting | propcode | In the blob? | Where |
|---|---|---|---|
| `videoformat` | `0x06000014` | ✅ | `0x000A06` (§4.1) |
| WB colour temperature | `0x02000052` | ✅ | `0x00D98E` (§4.2) |
| aperture | `0x02000041` | ✅ | `0x00DA83` (§4.3) |
| shutter speed | `0x02000031` | ✅ | `0x00DAA6` (§4.4) |
| shutter mode (speed / angle) | code not pinned | ✅ | `0x002CBA` (§4.5) |
| ISO (current) | `0x02000021` | ✅ | `0x00C5AC` + two caches ([17 §7.2](17-config-export-import.md)) |
| quality | `0x020000A2` | ✅ | `0x00091A` |
| image size | `0x020000A1` | ✅ | `0x000876`, `0x00089A`, `0x0008BE`, `0x0008E2` |
| aspect ratio / image area | `0x020000A3` | ✅ | `0x0009E3` + `0x00C346` |
| exposure compensation | `0x02000061` | ✅ | `0x003912` |
| photostyle and its sub-adjustments | `0x02000011`–`0x0200001C` | ✅ | `0x000A6A`, `0x00E19C`–`0x00E1A1`, `0x002650`–`0x002651` |
| metering **mode** | `0x020000B1` | ✅ | `0x0009BA` |
| AF **area** | `0x02000072` | ✅ | `0x003926` |
| **AF mode** | `0x02000071` | ❌ **0 bytes** | — |
| **drive mode** | `0x02000081` | ❌ **0 bytes** | — |
| metering **value** `b2` | `0x020000B2` | ❌ **0 bytes** | PTP accepts the write; the blob never changes ([17 §8.2](17-config-export-import.md)) |
| `iso_max` | `0x02000022` | ⚠ **runtime** | two bytes move (`0x00092E`, `0x00C720`) but the camera reads it back as `0` after the session ends ([17 §8.1](17-config-export-import.md)) |

**So the blob is neither "everything" nor "only persistent settings".** It is a
**persistent-settings subset plus a partial runtime snapshot**:

* a large block of user settings that survive a battery pull (the `✅` rows above);
* a runtime layer that the camera snapshots into the same file and does not honour as a setting (`iso_max`,
  the ISO caches);
* and **holes** — settings that exist in the camera and in PTP but not in this partition (`AF mode`,
  `drive mode`, `metering b2`).

Two details are worth noticing because they look arbitrary until you accept the "subset" model:

* **AF area is in, AF mode is not.** `0x02000072` (area) has an offset at `0x3926`; `0x02000071` (mode) has
  none. Two adjacent property codes, one persisted, one not.
* **Metering mode is in, metering `b2` is not.** Same pattern one group over.

**The consequence for this document is a hard boundary, not a hint.** The bypass can only write what the blob
carries, so:

* **AF mode and drive mode are permanently out of reach** by the config route — no offset work will change
  that. They are not "unmapped"; they are absent. Anyone who wants them needs a different write path.
* **`iso_max` is a trap.** Its bytes *do* move on import, and the camera still comes back with `0` — the
  measurement says "written", the behaviour says "not a setting". "Byte changed" is not "setting applied",
  which is exactly why §1's application column exists.
* **The claim in [17 §7.3](17-config-export-import.md) that the whole refusal list is reachable "once its
  offsets are found" was half wrong**, and this section is the correction: two of the seven are not in the
  blob at all.

---

## 8. Not yet mapped — and what stays inferred

B2 → B3 changed six settings at once and six bytes moved, so they cannot be attributed one-to-one:

| Offset | Change | Offset | Change |
|---|---|---|---|
| `0x00DA1E` | `00 → 1A` | `0x013A36` | `00 → 03` |
| `0x00DA32` | `01 → 00` | `0x018D8E` | `18 → 1A` |
| `0x00DA46` | `27 → 00` | `0x018F28` | `00 → 1A` |

Three of the six (`0x00DA1E`, `0x018D8E`, `0x018F28`) ended at `0x1A` = 26 — three copies of one new value is
the signature of **one setting stored three times**, the pattern ISO already showed where only one of three
copies was authoritative ([17 §6.3](17-config-export-import.md)). The hypothesis is the WB mode /
colour-preset triple, not three separate settings. `[inferred]`

Still open, and each one cheap:

| Item | Status | How to close it |
|---|---|---|
| **exposure range** `0x02000062` | no offset | single-variable menu diff; check first that it is in the blob (§7) |
| **shutter angle** `0x02000034` | no offset; probably the same `u16` at `0x00DAA6` read under mode `1` (§4.5) | two-step test: switch the selector, export, then change the angle |
| **how the shutter `u16` renders in angle mode** | `[inferred]` (angle in 1/100°, 18,000 = 180.00°) | the same two-step test |
| **the six ambiguous bytes** | unattributed | one setting per round |
| **the selector's property code** | not pinned | walk the shutter group in `0x9108` and match on the allowed set `{0,1}` |

**Predictions worth one round each**, in the same style as §4: f/5.6 → `0x05`, f/16 → `0x08`;
1/60 → `0x0600`, 1/250 → `0x0800`; 5,500 K → `0x157C`; MP4 Lite → `0x0A`; a third-stop aperture collapsing
onto the same byte as its whole stop.

**What is not claimed:** that *every* blob field is writable. Five have been through the full sequence —
import, stored, visibly applied — and none failed, which is a strong pattern and not a proof. The 15 mapped
settings in [17 §7](17-config-export-import.md) that were established by differential writing have offsets
only; nobody has driven them back through the import.

---

## 9. Security meaning and boundaries

**What it unlocks.** Settings the camera's own API refuses, because the refusal is a *policy* enforced in one
command handler and the import path has no counterpart. Persistence with no gate at all — no policy byte to be
reset by a firmware update, no service mode, no teardown. A state oracle and a state writer in one channel:
everything the menu can change can be diffed, and everything diffed can be written back. *Possibly* menu- or
region-gated features, if the capability is a blob field — `[inferred]`; §8's method is how you would find out.

**What it cannot do.** It cannot name an address, so `eep_fix`, `program`, the loaders and `lut_data` are out of
reach — the step from "edit a setting" to "edit the firmware" is not effort, it is the missing address channel
([17 §11](17-config-export-import.md)). It cannot write settings that are not in the blob (§7). It is not a
read primitive: it exports the settings partition because the camera offers to. It is a whole-partition
replace, so a stale blob reverts anything changed in between and a blob built from two states can produce a
hybrid the camera never generated. And nothing validates semantics — an out-of-range value is *accepted*, and
the camera may then misbehave. "Accepted" is not "sane".

### 9.1 The one high-risk point

> **A config blob the camera cannot parse at boot has no rollback path.** The import overwrites the whole
> settings partition, and the recovery recipe — re-import the baseline — needs the camera to boot far enough
> to open a PTP session. If it does not, the baseline on your PC is a file you cannot deliver.

That is the only high-risk step here, which is why §10 starts with two verified copies of the baseline. Editing
a *content* byte of an otherwise camera-authored blob has been safe every time it was tried (photostyle, ISO,
`videoformat`, WB temperature); editing record headers, hole boundaries or header lengths has **never** been
tried and must not be ([17 §10](17-config-export-import.md)).

### 9.2 Compared with primitive A

| | **A — UPD package** | **B — config import** |
|---|---|---|
| Reach | **any flash address** | blob fields only (§7) |
| Policy byte | required | **not required** |
| Signature | ECDSA, skipped by policy `1` | **none** |
| API restrictions | n/a — it is not the API | **bypassed** (§5) |
| Failure mode | brick if the target is on the boot path | unbootable settings store |
| Rollback | vendor text backup only | baseline import — **if the camera still boots** |

A trades a hard gate for reach; B trades reach for no gate at all. Neither reads, which is still the project's
missing piece ([20](20-remaining-directions.md)).

### 9.3 If you are the vendor

The remediation already recorded for the primitive stands — sign or MAC the blob and bind the import to the
export's privilege level ([README §10](../README.md)) — plus one addition: **the import must apply the same
per-field write policy as `0x9403`.** A snapshot channel that takes every field implicitly promotes every
read-only setting to writable, and the checksum is an accident detector, not an authorisation check. The
coverage gap in §7 is not a mitigation: it protects AF mode and drive mode by accident, and only those.

---

## 10. Reproducing it

```
Preconditions: camera on USB in PC(Tether) mode (PID 0x2382); a client that can send a vendor
opcode with a data phase; two SHA-verified copies of the baseline saved before anything else.

① sessions   0x1001 → cleanup 0x1003/0x9103 → 0x1002 [1] → 0x9102 [0x00010001]
             (the 0x942x family does not work without the Lumix session)
② health     0x940A [0x08000011] → 0x2001, 18-byte clock TLV
③ baseline   0x9421 [0x080000A2] → 0x2001, 8,969,677 B, ~5.3 s; export twice,
             the two files must be byte-identical (drift is 0)
④ find       read 0x9408 [0x06000010] for the current videoformat family, or change
             ONE menu setting and diff two exports; 0-byte diff ⇒ not in the blob (§7)
⑤ edit       videoformat   0x000A06 = family + 3      MOV 3→0x06, MP4 2→0x05, ProRes 6→0x09
             WB temp       0x00D98E = u16 LE Kelvin   5000 K→0x1388, 5600 K→0x15E0
             aperture      0x00DA83 = 2·log2(N)       f/8→0x06, f/11→0x07
             shutter       0x00DAA6 = 256 × Tv        1/125→0x0700, 1/100→0x06AB
             shutter mode  0x002CBA = 0 speed, 1 angle
⑥ checksum   s = sum(blob[0x0C : -1]) & 0xFF ; blob[-1] = (256 - s) & 0xFF
             (a 3-unit drop in the covered sum raises the tail by 3: 0x09→0x06 ⇒ 0x3B→0x3E)
⑦ import     0x9422 [0x080000A2] + the whole edited blob → 0x2001, ~6.6 s
             do not touch, unplug or power off the camera while this runs
⑧ verify     export D2 → D2 == the edited blob, byte for byte
             read back what PTP can read (0x9408 [0x06000010] for videoformat)
             and, for everything else, LOOK AT THE CAMERA SCREEN — that is the
             instrument this document uses for application (§5.3)
⑨ restore    0x9422 + the baseline → 0x2001 ; export D3 → D3 == baseline, 0 bytes
             read back / look again → the original values
```

**Guardrails.** Never edit `idx`/`len`/`type`, a hole boundary or the header lengths. Never import a blob built
from two different states without knowing which fields each carried. Keep the baseline until a second export
confirms the restore. If the camera fails to boot after an import, §9.1 is the whole story — there is no
recovery channel.

---

## 11. Links

* The primitive itself — export, import, blob layout, checksum: [17 — Config export and import](17-config-export-import.md)
* The refused write, and the reader that proved the change: [16 §3.4](16-ptp-api-surface.md)
* The opcode family and `0x9403`'s place in it: [15 — PTP opcode map](15-ptp-opcode-map.md)
* The same direction as a ranked item, now closed: [20 — Remaining directions](20-remaining-directions.md)
* The other write path, for contrast: [03 — Arbitrary flash write](03-arbitrary-flash-write.md)
* Why a write is easy and a read is not: [12 — Status and roadmap](12-status-and-roadmap.md)
