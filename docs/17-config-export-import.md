# 17 — Config export and import: a second persistent write primitive

*`0x9421` exports the camera's complete settings partition as **8,969,677 bytes** of binary CAMSET.
`0x9422` takes the same bytes back. Change one field, recompute one checksum byte, import — and the camera
applies it, keeps it across a battery-pull power cycle, and hands it back unchanged on the next export.
**No policy write, no signature, no encryption.** This is the project's second independent persistent flash
write primitive, and the first one that needs no service mode at all.*

---

## 1. Bottom line

| Step | Command | Result | Time | Evidence |
|---|---|---|---|---|
| Export | `0x9421 [0x080000A2]` | `0x2001`, **8,969,677 B** in one data container | 5.32 s | `[observed]` |
| Re-export | same | two exports 10 s apart differ by **0 bytes** | 5.3 s | `[observed]` |
| Import | `0x9422 [0x080000A2]` + the blob | `0x2001` | 6.59 s | `[observed]` |
| Re-export | `0x9421` | **byte-identical** to the imported blob | 5.3 s | `[observed]` |
| Real write | edit 1 byte at `0x0A6A` + fix the tail checksum → import | `0x9402` reads the new value; re-export equals the edited blob | 6.62 s | `[observed]` |
| Write past the PTP policy | `videoformat` at `0x0A06` — a field `0x9403` rejects with `0x201D` | applied, read back as the new value, re-export byte-identical | 6.6 s | `[observed]` |
| Second refused field | WB colour temperature at `0xD98E` (5,600 K → 5,000 K) | import `0x2001`, re-export byte-identical; **screen** showed 5,000 K | 6.6 s | `[observed]` |
| Four fields in one import | aperture `0xDA83`, shutter `0xDAA6`, WB `0xD98E`, shutter mode `0x2CBA` | all four applied and **confirmed on the camera's screen**; restore 0-byte diff | — | `[observed]` |
| Persistence | power off, remove battery, boot | value still there → the import reaches **flash** | — | `[observed]` |
| Rollback | import the baseline blob | settings back to the original, re-export byte-identical | 6.6 s | `[observed]` |

Three things make this a *primitive* rather than a feature:

1. **The only integrity check is a 1-byte additive checksum** over bytes `[0x0C : -1]`.
2. **The camera applies fields directly** — there is no per-record CRC, no signature, no encryption, and no
   policy gate.
3. **The camera stores what you sent**, not a normalised version: re-export returns your bytes at your
   offsets.

---

## 2. Why this matters

Until now the project had one write primitive: a custom UPD package with the policy byte set to `1` and a
record's `logical` address redirected ([03](03-arbitrary-flash-write.md), [14 §1](14-what-worked.md)). It can
write **any address**, but it costs a service-mode visit, a ROM BACKUP write and a firmware installation, and
it is blind.

`0x9422` is the opposite trade:

| | UPD package (primitive A) | `0x9422` config import (primitive B) |
|---|---|---|
| Preconditions | service mode, `ROM BACKUP → SDALL→DSC(FORCE)`, policy `1`, a signed-off package build | **none** — normal USB tether session |
| Target | any flash address you name | **only the settings partition**, at the offsets the camera chooses |
| Payload | arbitrary plaintext | one 8.97 MB CAMSET blob, record structure intact |
| Integrity gate | component SHA-256 + container CRC32 + ECDSA (skipped by policy) | **one additive checksum byte** |
| Reversible | only where a vendor export exists | **yes** — re-import a saved export |
| Risk | brick if the address is on the boot path | settings corruption only |
| Evidence | `[observed]` | `[observed]` |

The two primitives are complementary. A is a general-purpose flash writer with a high barrier; B is a
low-barrier writer that is confined to the settings partition. **Neither reads flash back.** B does read the
settings partition, which is why it can be verified — but it cannot dump `program`.

---

## 3. Export: `0x9421`

### 3.1 The prerequisite that was missing

The first attempt, weeks earlier, **wedged the channel**. The 2026-11-30 test worked on the first try, and
the only material difference in the command sequence was the **`0x9102 LumixOpenSession`**:

```
failing sequence:  0x1001 → cleanup → 0x1002 → 0x1004 → 0x9104 → 0x9421        (hung)
working sequence:  0x1001 → cleanup 0x1003/0x9103 → 0x1002 → 0x9102 [0x00010001]
                   → 0x940A health check → 0x9421                              (5.32 s)
```

Both `0x9421` requests were exactly 16 bytes on the wire, so the earlier "length mismatch" theory was wrong.
**Strong inference: `0x9421` needs the Lumix private session; without it the firmware neither answers nor
errors.** Treat `0x1002 + 0x9102` as a hard precondition for the whole `0x942x` family. `[inferred]` for the
mechanism, `[observed]` for the working sequence.

### 3.2 Parameter matrix

| Parameter | Return | Data | Time | Reading |
|---|---|---|---:|---|
| `[]` | `0x2002` | 0 | 0.01 s | parameter is mandatory; a wrong parameter is a safe error, not a hang |
| `[0x08000010]` | `0x2002` | 0 | 0.00 s | the "all settings" capability group is not an export tag |
| `[0x080000A2]` | **`0x2001`** | **8,969,677 B** | **5.32 s** | the export tag |
| `0x940A [0x080000A2]` | `0x2002` | 0 | 0.00 s | confirms `0x080000A2` is **not** a normal SetupInfo ID |

### 3.3 Wire shape

```
command : 10 00 00 00 | 01 00 | 21 94 | <tid> | a2 00 00 08
response: container 0  len=8,969,689  type=2 DATA  code=0x9421  tid=<tid>   ← 8,969,677 payload + 12-byte header
          container 1  len=12         type=3 RESP  code=0x2001  tid=<tid>
```

One request, one parameter, **one data container, no offset, no chunking**. 8,969,677 bytes at 5.32 s is
about **1.69 MB/s**; repeated exports took the same 5.3 s, and the channel stayed healthy afterwards
(`0x940A` health check OK).

### 3.4 The blob is not XML

Zero hits for `<`, `xml`, `XML`; zero hits for `policy`, `eep`, `eep_fix`, `0x1801A`, `signature`,
`checksum`, `md5`, `sha`, `LUT`. The two strings present are `Panasonic` (header) and the model name
(header). It is a **binary CAMSET snapshot**, structurally the same family as the S5/S1M2 config dumps.

---

## 4. What the blob is made of

### 4.1 Header — `0x00`–`0x3F`

| Offset | Value | Meaning |
|---:|---|---|
| `+0x00` | `0x080000A2` | the tag, same value as the command parameter |
| `+0x04` | `0x0088DDC5` = 8,969,669 | total length − 8 |
| `+0x08` | `0x0088DDC1` = 8,969,665 | total length − 12 |
| `+0x0C` | `"Panasonic\0"` | fixed 18-byte field, zero-padded to `0x1E` |
| `+0x1E` | model name + `\0` | fixed 26-byte field, zero-padded to `0x38` |
| `+0x38` | `0x0088DD90` | unknown; ≈ total length − 61, likely a tail-region pointer |
| `+0x3C` | `0x00000800` = **2048** | unknown; plausibly a record-table capacity |
| `+0x40` | — | record stream starts |

### 4.2 Records

```
u16 idx; u16 len (includes the 6-byte header); u16 type; u8 data[len-6];
records are 4-byte aligned
```

| Statistic | Value |
|---|---|
| Strictly parsable records | **749** (0x40–0x1AAC0 plus the tail), with **30 holes** the parser must skip |
| `len` range | 9 … 2,136 |
| Most common `len` | **20 bytes — 588 records**; then 34 (145), 24 (6) |
| `type` distribution | type 1: **589**; type 0: **153**; type 3: **7** |
| `idx` | 0 … 2,313; **741 distinct**, 1,573 missing → sparse ID space |
| Record-header bytes total | 21,611 B — **0.24 %** of the blob |

The record stream only covers the start and the tail of the file; the middle is data blocks and a large
zero region (§5). The record header format is the same family as the S5 config dump: `u16 idx; u16 len;
u16 type`.

### 4.3 Tail and checksum — the only integrity gate

```
... last records ... | FF FF 00 00 | checksum (1 byte at 0x88DDCC)
```

```
checksum = (256 − Σ bytes[0x0C : −1]) mod 256
```

That is: **sum every byte from offset 0x0C to the byte before the checksum, negate modulo 256**. For the
captured baseline the sum yields `0xB4`, which is exactly the last byte. Summing the whole file gives
`0xBA` — off by the 12-byte header — so the coverage boundary is `0x0C`, not `0x00`.

This is the same `(256 − Σ) mod 256` scheme as the S5 config dump. It detects accidental corruption and
nothing else: **an intentional edit plus one recomputed byte is accepted** (proved in §6).

### 4.4 Layout

```
0x000000 – 0x060000   header + records + data blocks
0x060000 – 0x080000   zero
0x080000 – 0x0C0000   records / data
0x0C0000 – 0x22A000   high-entropy data (~1.93 MB; 4 KiB-window entropy > 7 from
                      0x53000 to 0x229000)
0x22A000 – 0x870000   large zero region (~5.6 MB)
0x870000 – 0x88DDC8   tail records (idx 0x58A–0x58C …)
0x88DDC8 – 0x88DDCB   FF FF 00 00
0x88DDCC              checksum
```

Global density: **1,708,700 non-zero bytes (19.05 %)**, 7,260,977 zero (80.95 %); the longest zero run is
**215,629 bytes**. This is a fixed-size partition image of which only ~1.7 MB is used.

---

## 5. Static structure worth knowing

### 5.1 The index block `0x2E4`–`0x7CB`

* **1,256 bytes**, entropy 1.19, 596 non-zero bytes;
* **44-byte stride**, with fields at `+0x00 / +0x04 / +0x08 / +0x0C`; `+0x0C` is mostly `0x28` (40);
* first entry is `u32 67, u32 628, u32 1, u32 40`; a second segment starts at `0x274`
  (`44 00 00 00 / 74 02 00 00` = 68, 628);
* at `0x2E4` the record parser sees `idx=67, len=0, type=0x0274` — an illegal record header, which is why a
  parser must treat this region as a hole.

Interpretation: a **block descriptor / size table** pointing at later data blocks. The semantics are not
recovered; no byte of it was modified.

### 5.2 Two 124-byte type-0 parameter blocks

At `0xC59E` and `0x1995A` (both in holes, not in the record chain):

* header `u16 idx=0; u16 len=124; u16 type=0` + 118 data bytes;
* the two blocks differ **only in their last 2 bytes**;
* each is a run of `03 00 00 00` groups; the byte at **record `+0x0E`** (i.e. `+0x08` after the 6-byte
  header) is the variable parameter — that is the ISO authoritative copy at `0xC5AC`, and the unexplained
  byte at `0x19968`.

They are two instances of the same "mode parameter block" template (photo / video, or two configuration
slots). This explains why ISO appears three times.

### 5.3 The high-entropy block `0x53000`–`0x22A000`

* ~1.93 MB, 4 KiB-window entropy up to **7.93**;
* **22 % of 16-byte blocks repeat** (26,740 of 120,576), and a 6-byte period `50 0C 6F F1 1A A1` is visible at
  the start;
* no JPEG/PNG/zlib/gzip header; every zlib attempt fails.

Not encrypted (there are repeats and periods), but not plain text either. Most likely compressed/encoded
resource or numeric tables (menu resources, LUT-like data). It did not change when settings changed; treat it
as static content until a diff proves otherwise.

---

## 6. Import: `0x9422`, and the proof that it really writes

### 6.1 Idempotent round trip

1. Export A (8,969,677 B).
2. Export B immediately after — **A vs B: 0 bytes different** (natural drift over ~10 s is zero).
3. `0x9422 [0x080000A2]` + A's raw bytes as the data phase → **`0x2001`** in 6.59 s.
4. Health check `0x940A [0x08000011]` → OK.
5. Export C — **A vs C: 0 bytes different**.

That proves the format is accepted and the round trip is lossless, but **not** that anything was written:
the camera could simply have compared and accepted. The next section is the one that settles it.

### 6.2 Real write #1 — photostyle, one byte

Field mapping is from the differential method: change a setting through `0x9403`, export, `diff`, restore,
export again and confirm a 0-byte diff against the baseline. Every round below ended with a baseline SHA
match, so the diffs are trustworthy.

| Step | Result |
|---|---|
| Current style | `0` (read via `0x9402 [0x02000010]`, property `0x02000011`) |
| Export D1 | 8,969,677 B, tail checksum `B6`, `D1[0x0A6A] = 00` |
| Edit | `0x0A6A: 00 → 01`, recompute the tail checksum → `B5` |
| Import | `0x9422` → **`0x2001`**, 6.62 s |
| Read back | `0x9402` → **style = 1** ✅ the camera applied it |
| Export D2 | **D1_modified vs D2: 0 bytes different** ✅ the camera stored our bytes |
| Restore | `0x9403` style = 0, read back 0; export D3 → **D3 == D1 (0 bytes)** |

**One content byte plus one checksum byte was the entire payload of a real settings write.** No signature,
no per-record CRC, no policy.

### 6.3 Real write #2 — ISO, and which copy is authoritative

ISO has three copies in the blob: `0x0956`, `0xC5AC`, `0x18D7A`. Editing each one alone gives:

| Experiment | Offset changed | Import | ISO read back | Verdict |
|---|---|---|---|---|
| A | only `0x0956` | `0x2001` | `0xFFFFFFFF` (AUTO) | ❌ cache — no effect |
| B | only **`0xC5AC`** | `0x2001` | **`0x64` = ISO 100** | ✅ **authoritative** |
| C | only `0x18D7A` | `0x2001` | `0xFFFFFFFF` (AUTO) | ❌ cache — no effect |
| D | all three | `0x2001` | `0x64` = ISO 100 | ✅ effect, same as B |

After B and C the re-export contained only the one byte we changed (plus the camera's recomputed checksum):
the import does **not** normalise the other copies and does **not** enforce multi-copy consistency. `0xC5AC`
sits at record `+0x0E` (data `+0x08`) of the 124-byte parameter block at `0xC59E`; the other two are ordinary
20-byte records (idx 85 and idx 1140) and behave as **per-mode caches**. (The second 124-byte parameter
block, at `0x1995A`, holds a different, unexplained byte at `0x19968` — §8.3.)

### 6.4 Persistence across a battery pull

The photostyle write was repeated, then the body was powered off, its battery removed and the camera
restarted. After boot, `0x9402` still reported **style = 1**.

The setting was then restored to `0` and the export matched the baseline again. **The import is applied to
flash, not to a RAM shadow** — this is the difference between a settings command and a write primitive.

### 6.5 Data format on the wire (for reproduction)

```
command: params = [0x080000A2]
         data    = the full 8,969,677-byte blob, one data container, same transaction id
response: 0x2001, no data
```

The import is a **whole-partition replace**, not a field write. That is why it can change fields that
`0x9403` refuses: the blob route does not consult the PTP write policy at all. That claim was untested when
this section was first written; §6.6 is the test.

### 6.6 Real write #3 — a field `0x9403` refuses, and the policy bypass

`0x9403` writes settings and enforces a policy. `0x9422` replaces the store and enforces none. The two
statements only matter together if the same field can be changed through one and not the other, so
`videoformat` was driven through both:

| Route | Action | Result |
|---|---|---|
| `0x9403` | write `videoformat` (`0x06000014`) = `3` | **`0x201D`** — refused |
| `0x9422` | blob `0x000A06: 0x09 → 0x06` + recomputed checksum | **`0x2001`** — accepted |
| `0x9408` | read `0x06000014` back | **3** — applied |
| `0x9421` | re-export | **byte-identical to the edited blob** |
| `0x9422` | import the baseline | back to `6`, re-export 0-byte diff |

The check that refused the write therefore lives in the **PTP command path**, not in the settings store: the
same camera accepts the same value when it arrives inside the snapshot.

The same experiment was then repeated on four fields that have **no** PTP reader — WB colour temperature
(`0x00D98E`), aperture (`0x00DA83`), shutter speed (`0x00DAA6`) and the speed/angle selector (`0x002CBA`) —
first one at a time (WB only: 5,600 K → 5,000 K, checksum `0x7D → 0xD7`), then all four in a single import:

```
             before                     written                     camera screen
aperture     0x07  f/11                 0x06  f/8                   ✅ f/8
shutter      0x0700 1/125               0x06AB 1/100                ✅ 1/100
WB temp      0x15E0 5,600 K             0x1388 5,000 K              ✅ 5,000 K
shutter mode 0x01 angle                0x00 speed                  ✅ unit switched to speed
                             checksum 0x7C → 0x2E, import rc 8193, D2 byte-identical
```

All four read-outs changed to the values written, and all four reverted when the baseline was re-imported
(0-byte diff). That is the application proof: **the camera's own display**, not a PTP read-back. The full
record — the differential method, the five offsets, the encodings and the grading of every claim — is
**[21 — The config import is a write-policy bypass](21-config-write-bypass.md)**.

Note the two instruments: `videoformat` can be verified over the wire (`0x9408`), the other four only by
looking at the camera. A direct single-code read (`0x9414 [0x02000052]` and every neighbour) returns `0x2002`,
so the group readers are the only PTP view and they return values, not necessarily the one you want.

**This does not make the import a second API.** It is still a whole-partition replace with a 1-byte checksum;
§10 and §11 below apply unchanged. What it changes is the *scope* of primitive B: not "the settings `0x9403`
can write", but "the settings that exist in the blob" — and, as §8.4 shows, that set has holes.

---

## 7. The field map: 17 settings, 19 offsets — plus five fields `0x9403` refuses

All offsets are relative to the blob start. Except where noted, a differential write changed exactly one
content byte plus the tail checksum. §7.1–7.2 are the settings `0x9403` can write; §7.3 is the refused group,
where the menu had to be the writer.

### 7.1 Direct mappings

| # | Setting | PTP propcode | Blob offset | Encoding | Observed change |
|---|---|---|---|---|---|
| 1 | photostyle (main) | `0x02000011` | **`0x00000A6A`** | `u8` direct | `00→01` |
| 2 | contrast | `0x02000012` | **`0x0000E19C`** | `u8`, ≈ `0x0A + 2×step` | `0A→0C` |
| 3 | sharpness | `0x02000013` | **`0x0000E19D`** | same | `0A→0C` |
| 4 | saturation | `0x02000015` | **`0x0000E19E`** | `u8` (0x200 flag domain) | `0B→0A` |
| 5 | noise reduction | `0x02000014` | **`0x0000E19F`** | `u8`, ≈ `0x0A + 2×step` | `0A→0C` |
| 6 | hue | `0x02000017` | **`0x0000E1A1`** | `u8`, ≈ `0x0A + 2×step` | `0A→0C` |
| 7 | highlight | `0x0200001B` | **`0x00002650`** | `u8`, ≈ `0x0A + 2×step` | `0C→0A` |
| 8 | shadow | `0x0200001C` | **`0x00002651`** | `u8`, ≈ `0x0A + 2×step` | `0A→0C` |
| 9 | ISO (current) | `0x02000021` | **`0x0000C5AC`** (authoritative) | `u8` encoded value | AUTO=`00`, ISO100=`08` (non-linear) |
| 10 | WB mode | `0x02000051` | **`0x000007D2`** | `u8` encoded | Auto(2)=`00`, ColorTemp1(`0x8014`)=`1A` |
| 11 | metering mode | `0x020000B1` | **`0x000009BA`** | `u8` direct | `01→02` |
| 12 | AF area | `0x02000072` | **`0x00003926`** | `u8` table-encoded | `0x15→2`: `1A→09` |
| 13 | quality | `0x020000A2` | **`0x0000091A`** | `u8` direct | `04→00` |
| 14 | exposure comp | `0x02000061` | **`0x00003912`** | `u8`, value + `0x0F` | `2→3`: `11→12` |

### 7.2 Multi-copy and compound fields

| # | Setting | PTP propcode | Blob offsets | Observation |
|---|---|---|---|---|
| 15 | ISO cache 1 | `0x02000021` | `0x00000956` | AUTO→100: `00→08`; **no effect alone** |
| 16 | ISO cache 2 | `0x02000021` | `0x00018D7A` | AUTO→100: `00→08`; **no effect alone** |
| 17 | ISO max | `0x02000022` | `0x0000092E`, `0x0000C720` | 0→200: both `51→0E`; **write-restricted**, see §8 |
| 18 | image size | `0x020000A1` | `0x00000876`, `0x0000089A`, `0x000008BE`, `0x000008E2` | 4 slots: `2D→22`, `2C→34`, `2A→12`, `24→1A` (four aspect/slot variants) |
| 19 | aspect ratio | `0x020000A3` | `0x000009E3` (1 B) + `0x0000C346`–`0x0000C347` (2 B) | `02→03`; `3F02→3003` (the second is probably a derived crop/pixel value) |

**The mapping method** is the reusable part: change one setting through the documented write path, export
twice, diff, restore, export again, assert a 0-byte diff against the baseline. With 15-second natural drift
measured at **0 bytes**, a 1-byte signal is unambiguous. Seventeen settings were mapped this way; the table
above is the whole set, not a sample.

### 7.3 Fields `0x9403` refuses — five located and proven, two unreachable, one open

| Setting | PTP propcode | `0x9403` result | Read-back |
|---|---|---|---|
| AF mode | `0x02000071` | `0x201D` | 5 |
| drive mode | `0x02000081` | `0x201D` | 0 |
| shutter speed | `0x02000031` | `0x201D` | 5,000,000 |
| shutter angle | `0x02000034` | `0x201D` | 18,000 |
| aperture | `0x02000041` | `0x201D` | 71 |
| exposure range | `0x02000062` | `0x201D` | `0x800F` |
| WB colour temperature | `0x02000052` | `0x201D` | 5,500 ※ |
| flash mode | `0x02000091` | `0x2002` (group absent) | — |
| "other quality" | `0x020000A4` | group has only A1/A2/A3 | — |

※ a **group** read. A direct single-code read — `0x9414 [0x02000052]`, or `0x02000051`, `0x02000031`,
`0x02000041`, `0x02000034`, `0x02000062`, `0x02000071`, `0x02000081` — returns `0x2002` for every one of them,
so these values only ever come out of `0x9402`/`0x9408` with a real group ID.
The shutter speed/angle **selector** is refused with the same `0x201D`; its property code is not pinned.

The blob route bypasses the PTP write policy, so the rejected fields can be edited directly once their offsets
are found (menu-change + export diff). Five are now located and all five have been driven through the import:

| Setting | Blob offset | Encoding | Import | Applied? | Status |
|---|---|---|---|---|---|
| `videoformat` | **`0x000A06`** | `u8`, format family + 3 | ✅ | ✅ PTP read-back `3` | ✅ **fully proven** |
| WB colour temperature | **`0x00D98E`** | `u16` LE, Kelvin | ✅ | ✅ **screen** 5,000 K | ✅ **fully proven** |
| aperture | **`0x00DA83`** | `u8`, `2·log2(N)` (f/8 → 6, f/11 → 7) | ✅ | ✅ **screen** f/8 | ✅ **fully proven** |
| shutter speed | **`0x00DAA6`** | `u16` LE, `256 × Tv` (1/125 → `0x0700`, 1/100 → `0x06AB`) | ✅ | ✅ **screen** 1/100 | ✅ **fully proven** |
| shutter mode (speed/angle) | **`0x002CBA`** | `u8`, 0 = speed, 1 = angle | ✅ | ✅ **screen** unit switched | ✅ **fully proven** |
| **AF mode** | — | — | — | — | ❌ **not in the blob** — menu change diffs 0 bytes |
| **drive mode** | — | — | — | — | ❌ **not in the blob** — menu change diffs 0 bytes |
| exposure range | — | — | — | — | unmapped |

**Two floors that are not obvious.** First, the blob is a subset ([21 §7](21-config-write-bypass.md)), so a
field can be **missing** rather than merely unfound: AF mode and drive mode are in that category and no amount
of offset work will change it. Second, only `videoformat` can be verified over the wire — the other four were
verified by **reading the camera's screen** after the import, because no PTP read of their current value
exists. The method, the data points and the encodings are in [21](21-config-write-bypass.md).

---

## 8. Write-restricted and runtime-only fields

### 8.1 `iso_max` — writable, but not restorable through PTP

```
propcode 0x02000022, vsize 4
original 0; 0x9403 write 200 → 0x2001, read back 200, blob bytes 0x92E / 0xC720 change (51→0E)
0x9403 write back 0  → 0x201D   (0 is not in the camera's allowed list [200,400,…,51200])
after closing the session the camera itself reads iso_max back as 0
restore: 0x9422 import of the baseline blob → 0, 0-byte diff
```

This is the clearest example of a **write-restricted** field: the session parameter is writable, the blob
reflects it, but the only way back to the original value is a config import. It is also evidence that the
blob is a **mixed snapshot** — persistent settings plus current-session runtime values.

### 8.2 `metering_b2` — accepted, but never reaches the blob

```
propcode 0x020000B2, vsize 2
0 → 2: 0x9403 returns 0x2001, read-back 2; export is 0 bytes different from the baseline
```

A pure runtime/session field: the PTP layer honours it, the config store does not. This is the counterpart
to §8.1 and the reason a "write succeeded" is not proof of persistence — always export and diff.

### 8.3 The unexplained byte at `0x19968`

One byte inside the second 124-byte parameter block changed `02 → 00` between two baselines, not caused by
any command in the mapping rounds. It is at record `+0x0E` (data `+0x08`) of a block with the same layout as
the ISO block, so the working hypothesis is a mode/scene/runtime state bit. Recorded, not touched.

### 8.4 Coverage — the snapshot is a subset, not the store

§8.1 and §8.2 are two halves of a rule that matters more than either field: **the blob carries a subset of
the camera's settings.** The test is a negative differential — change the setting in the menu, export, diff:

| Setting | Menu change → blob diff | Conclusion |
|---|---|---|
| AF mode (`0x02000071`) | **0 bytes** | **not in the blob** |
| drive mode (`0x02000081`) | **0 bytes** | **not in the blob** |
| metering `b2` (`0x020000B2`) | 0 bytes after a successful `0x9403` write | accepted by PTP, absent from the store |
| `iso_max` (`0x02000022`) | 2 bytes move (`0x092E`, `0x0C720`) | present, but a **runtime** value — the camera re-reads it as `0` |
| everything in §7 back | 1 content field + 1 checksum byte | present and persistent |

So the partition holds **persistent settings + a partial runtime snapshot + holes**. Two neighbours make the
point: AF **area** (`0x02000072`) has an offset at `0x3926`, AF **mode** (`0x02000071`) has none; metering
**mode** (`0x020000B1`) is at `0x09BA`, metering **`b2`** never arrives.

Consequences: a field can be **absent** rather than merely unfound, so a 0-byte diff is a result, not a failed
round; and "byte changed" is not "setting applied" (§8.1). The full table, including which fields are in and
which are out, is [21 §7](21-config-write-bypass.md).

---

## 9. Identity content: what is not in the blob

| Target | Search | Result |
|---|---|---|
| serial number | ASCII | **0 hits** |
| firmware version (`2.7`, `V2.7`, `02 00 07 00`, `u16 0x0270`) | ASCII + binary | **0 hits** |
| date/time (`2026-11-30`, u16 sequence; Unix epoch ±15 min) | binary | **0 hits** |
| language strings | ASCII | **0 hits** |
| `policy` / `eep` / `eep_fix` / `0x1801A` / `sign` / `LUT` | ASCII + `u32` | **0 hits** |
| `Panasonic` | ASCII | 1 hit, header `+0x0C` |
| model name | ASCII | 1 hit, header `+0x1E` |

**The config partition does not carry identity, policy, calibration or firmware state.** It is a settings
snapshot: mostly user settings, a current-session runtime layer, and static resource blocks. That is exactly
why `0x9422` is a safe-ish primitive and why it cannot become an arbitrary flash writer: the address is the
partition, not a field in the payload.

> A separate identity string is exposed by the `0x940A` setup tree (model + a board/batch code). It is
> deliberately **not reproduced** in this repository.

---

## 10. Why the checksum is not a security control

From the outside, the import path accepted a blob when all of these held:

1. the 0x40 header is consistent (tag, lengths, strings);
2. the record stream parses (holes allowed);
3. `(256 − Σ bytes[0x0C:-1]) mod 256` equals the last byte.

There is no secret in any of those steps. The checksum is an **accident detector**: it catches bit rot and
truncated transfers, and it is trivially recomputed after an edit. It is not a MAC, and there is no signature
anywhere in the 8.97 MB.

Two consequences:

* **Any tool that can export can also import.** No vendor certificate, no policy flag, no service mode.
* **A deliberately malformed blob is an untested parser input.** We changed content bytes and the checksum,
  never a record header (`idx`/`len`/`type`), a hole boundary, or the header lengths. The parser's behaviour
  on a corrupt record stream is **unknown** and is a legitimate future fuzz target — with a saved baseline
  export as the recovery path.

---

## 11. Limits, stated plainly

* **Settings partition only.** `0x9422` cannot choose an address. It writes the CAMSET partition through the
  camera's own import routine. It cannot touch `eep_fix`, `eep_adj`, `program`, loaders or `lut_data`.
* **Whole-blob replace.** Every import rewrites the whole snapshot. A stale blob reverts settings you changed
  in between; a corrupt blob may leave the settings store inconsistent.
* **Multiple copies exist.** ISO proved that only one copy is authoritative in the current mode; a naive edit
  of a cache does nothing. The same is likely true for other multi-slot fields (image size, aspect ratio).
* **Seven fields were proven end-to-end** — photostyle, ISO, `videoformat` (all read back over PTP) and
  WB colour temperature, aperture, shutter speed, shutter mode (all confirmed **on the camera's screen**,
  §6.6). The 15 settings mapped only by differential writing have **offsets, not proof**. "Mapped" means the
  offset is known; it does not mean every value is legal for the camera.
* **The PTP write policy is not what bounds this primitive.** The bounds are the partition, the record
  structure, and **coverage**: the blob is a subset of the camera's settings, and at least two refused fields
  (AF mode, drive mode) are not in it at all (§8.4). Settings the API refuses *are* writable here — when the
  blob carries them ([21](21-config-write-bypass.md)).
* **The high-entropy block is opaque.** No attempt was made to decode or edit it.
* **No read primitive.** This primitive reads only the settings partition. It does not help read `program`.

### Recovery recipe

1. Before anything: `0x9421` → save the 8,969,677-byte baseline (two copies, verified by SHA-256).
2. Change one field, recompute the checksum, `0x9422`, read back with `0x9402`/`0x9414`, export and diff.
3. If anything looks wrong: `0x9422` the baseline. This was exercised repeatedly and always returned the
   camera to a 0-byte diff.
4. Do not power off during an import (6.6 s); let the response arrive before touching the camera.

---

## 12. Open questions

1. **Does the camera verify the checksum?** Untested: import a blob whose content is unchanged but whose
   checksum is wrong, and watch for a rejection. (Would answer "is the 1-byte check enforced at all".)
2. **Can the blob change fields that PTP refuses?** → **answered, yes**, five times over:
   `videoformat` (`0x000A06`, read back over PTP) and WB colour temperature (`0x00D98E`), aperture
   (`0x00DA83`), shutter speed (`0x00DAA6`) and the speed/angle selector (`0x002CBA`), all confirmed on the
   camera's screen ([§6.6](#66-real-write-3--a-field-0x9403-refuses-and-the-policy-bypass),
   [21](21-config-write-bypass.md)). Two refused settings (AF mode, drive mode) are **not in the blob** at all
   (§8.4); exposure range is unmapped and the shutter angle value is probably the same `u16` read under
   mode `1`.
3. **What are the other two ISO copies for?** Switch to movie mode and repeat the single-copy experiment.
4. **What is the high-entropy block?** Compare exports across language/menu modes; if it never changes, it is
   static content.
5. **What happens on a corrupt record header?** A controlled fuzz of `len`/`idx` inside the settings
   partition, with a baseline to restore.
6. **Where are AF mode and drive mode stored?** They are menu settings, they survive a power cycle, and they are
   not in this partition. Finding their store would name the partition that a *different* write primitive would
   have to reach ([21 §7](21-config-write-bypass.md)).

---

## 13. Links

* The opcode family around this: [15 — PTP opcode map](15-ptp-opcode-map.md)
* The read-only side of the same interface: [16 — USB PTP API surface](16-ptp-api-surface.md)
* The write-policy bypass this primitive enables: [21](21-config-write-bypass.md)
* The first write primitive (UPD + policy): [03 — Arbitrary flash write](03-arbitrary-flash-write.md)
* What was verified, in both directions: [14 §1](14-what-worked.md)
* The settings surfaces these fields belong to: [07 — PTP capability surface](07-ptp-capabilities.md)
