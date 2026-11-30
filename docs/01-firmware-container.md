# 01 — Firmware container (`.bin` / "UPD" package)

*Target: Panasonic DC-S5M2X, firmware V2.7, package `S5m2XV27.bin` (179,207,168 bytes).*
*Evidence in this document is `[code-proven]` (verified byte-for-byte against the file) unless marked.*

---

## 1. Why bother with the container

The container is the only vendor-sanctioned way to put bytes on the camera. Everything else in this
repository — the write primitive, the version gates, the signature policy — is a consequence of how this
format is parsed by the updater. It is also the one part of the system we can study without touching the
device.

A LUMIX update package is a flat archive:

```
+----------------------------+ 0x000
|  outer header (0x200)      |   magic, model, version, CRC32, lengths
+----------------------------+ 0x200
|  marker + signature        |   "panasonic" (12 B) + 64-byte ECDSA P-256 signature
|  + inner header copy       |
+----------------------------+ 0x2A0
|  pre-TOC (12 B)            |   first file offset, payload size, entry count
+----------------------------+ 0x2EC
|  directory: N × 92 B       |   one record per component
+----------------------------+ 0x1800 (first data offset in this package)
|  component data            |   packed back-to-back, no gaps
+----------------------------+ EOF
```

Measured invariants for this image `[code-proven]`:

| Invariant | Value |
|---|---|
| `header_len` at `+0x04` | `0x200` |
| payload size at `+0x3C` | `0x0AAE7A00` = file size − 0x200 |
| directory entries at `+0x2E8` | `58` |
| first component `file_offset` | `0x1600` → data begins at `0x200 + 0x1600 = 0x1800` |
| Σ component `size` | `0x0AAE6400` = payload size − 0x1600 |
| CRC32 at `+0x40` | `0x752E308D` = `zlib.crc32(fw[0x200:])` ✅ |

Because the data region is exactly packed, `SUM(size) + 0x1600 == payload_size`, and
`payload_size + 0x200 == file_size`. That is a useful sanity check when you build a package yourself: if
either equation fails, the updater will reject the file before it ever looks at a component.

---

## 2. Outer header, field by field

Offsets are relative to the start of the file. All integers are little-endian.

| Off | Size | Type | S5M2X V2.7 | Meaning | Evidence |
|---:|---:|---|---|---|---|
| 0x00 | 4 | char[4] | `UPD\0` | magic | `[code-proven]` |
| 0x04 | 4 | u32 | `0x00000200` | outer header length; also the start of the signed region | `[code-proven]` |
| 0x08 | 4 | u32 | `0x00000200` | repeated header length (unused by the parser we tested) | `[code-proven]` |
| 0x0C | 8 | char[8] | `MC8223X\0` | **platform code**, not the marketing model name. S5 = `MC801`, S5M2 = `MC8223`, S9 = `MC8259`, S1M2 = `MC8243` | `[code-proven]` |
| 0x14 | 8 | u8[8] | 0 | reserved | `[code-proven]` |
| 0x1C | 2 | u16 | `0x0274` | version word #1 (`0x0274` = V2.7.4; the low nibble is the "iteration" digit) | `[code-proven]` |
| 0x1E | 2 | u16 | `0x0274` | version word #2 — **must equal #1** | `[code-proven]` |
| 0x20 | 4 | u32 | `0x00010004` | format revision (same on all MC8xxx packages we checked) | `[code-proven]` |
| 0x24 | 4 | u32 | `0x02102019` | build stamp; not interpreted (looks like packed BCD date) | `[inferred]` |
| 0x28 | 4 | u32 | 0 | reserved | `[code-proven]` |
| 0x2C | 4 | u32 | `3` | **CRC mode**: `3` = enforce CRC32 over `fw[0x200:]` | `[code-proven]` |
| 0x30 | 4 | u32 | 0 | reserved | `[code-proven]` |
| 0x34 | 4 | u32 | `3` | **payload mode**: `3` = AES-wrapped components are decrypted by the updater. Setting this to `0` is a documented way to brick the body — do not experiment with it | `[code-proven]` + `[observed]` |
| 0x38 | 4 | u32 | `0x00000200` | data-region offset (duplicate of `+0x04`) | `[code-proven]` |
| 0x3C | 4 | u32 | `0x0AAE7A00` | data-region length = file size − 0x200 | `[code-proven]` |
| 0x40 | 4 | u32 | `0x752E308D` | **CRC32-LE of `fw[0x200:]`** | `[code-proven]` |
| 0x44 | 0x1BC | — | 0 | reserved / padding; the rest of the 0x200 header is zero in every package examined | `[code-proven]` |

### 2.1 Version encoding

The version is a **16-bit** value, not `major.minor`. The top 12 bits are the marketing version and the
low 4 bits are an iteration index:

```
0x0274  ->  V2.7 revision 4      (official V2.7 release seen in the field)
0x0275  ->  V2.7 revision 5      (enough to trigger the update prompt)
0x0276  ->  V2.7 revision 6      (accepted by the updater in our tests)
0x0280  ->  V2.8 revision 0
```

All four version fields (`+0x1C`, `+0x1E`, `+0x2BC`, `+0x2BE`) must carry the **same** value; the updater
compares them against each other and against the body version. Changing only one of them produces a
"package is corrupt" error rather than an update prompt. `[observed]`

> The version shown in the camera menu is **not** read from this header. It is a constant inside
> `program` (on the S5, at flash `0x063B0000`). Editing the package version therefore changes whether the
> updater *offers* the update, not what the menu displays. `[inferred]` (strongly supported by the
> S5 plaintext image)

### 2.2 CRC32

```
crc_field = u32le(fw[0x40:0x44])
crc_calc  = zlib.crc32(fw[0x200:]) & 0xFFFFFFFF
```

The CRC covers the **entire payload starting at the marker**, not the outer header. This is why changing
anything inside a component requires recomputing `+0x40` *and* the component's own SHA-256 in the
directory. Verified on five packages from three platforms, zero mismatches. `[code-proven]`

---

## 3. Marker, signature, inner header

```
0x200  "panasonic\0\0\0"          12 bytes, ASCII
0x20C  ...                         0 to 0x220
0x220  signature[64]               ECDSA P-256, r||s, over the outer header
0x260  ...                         0 to 0x2A0
0x2A0  inner UPD header copy       starts with "UPD\0" again, same fields as 0x000..0x03F
```

* The `panasonic` marker is part of the **CRC-covered** region and must not move. `[code-proven]`
* The 64-byte block at `0x220` is an ECDSA P-256 signature over the 0x200-byte outer header. On the
  S5M2X/S5M2 the public key can be recovered from the firmware image itself (it is embedded in
  `program`); on the S5 it is public. Signature verification is what the `eep_fix` policy byte
  (`+0x1801A`) switches off — see [03-arbitrary-flash-write.md](03-arbitrary-flash-write.md). `[code-proven]`
  for the offsets, `[observed]` for the policy behaviour.
* The inner header copy at `0x2A0` is a convenience: the updater can re-check model/version without
  rewinding. Its fields are identical to `0x000..0x03F` in every package we examined. `[code-proven]`

---

## 4. Pre-directory block and directory

```
0x2E0  u32  first_file_offset      0x00001600
0x2E4  u32  payload_size          0x0AAE6400   ( = +0x3C value - 0x1600 )
0x2E8  u32  entry_count           58
0x2EC  entry[0]                   first 92-byte record
```

The directory ends at `0x2EC + 58*92 = 0x17C4`; the first component starts at `0x1800`, so there are 60
bytes of zero padding. The count at `0x2E8` is authoritative — do not walk the table until a name looks
invalid.

### 4.1 Directory record (92 bytes)

| Off | Size | Type | Meaning |
|---:|---:|---|---|
| +0x00 | 12 | char[12] | component name, NUL-padded (`boot`, `loader1`, `program`, `eep_fix`, …) |
| +0x0C | 4 | u32 | **`file_offset`** — data position is `file_offset + 0x200` |
| +0x10 | 4 | u32 | `size` in bytes |
| +0x14 | 4 | u32 | **`logical`** — target *flash* address, not a file position |
| +0x18 | 4 | u32 | `flags`: `2` = plaintext, `3` = AES-wrapped (see caveat in §5.2) |
| +0x1C | 32 | u8[32] | SHA-256 of the **plaintext** component |
| +0x3C | 16 | u8[16] | CBC IV (all-zero means a zero IV; some components legitimately use that) |
| +0x4C | 16 | u8[16] | reserved, zero |

There is **no separate table of contents terminator**. A record with an empty/invalid name ends parsing;
the count at `0x2E8` is the reliable bound.

### 4.2 The offset bug that cost this project a week

The obvious-but-wrong mapping, used by several early tools (including a public GOT97-derived tool), is
`data = 0x7C00 + logical`. It "works" for all-zero components because every hash of a zero buffer is the
same, and those happen to dominate small samples.

The correct mapping is:

```
component_data = fw[ 0x200 + record.file_offset : + record.size ]
```

Proof: for `loader1` (S5, `file_offset = 0x1400`), SHA-256 of `fw[0x1600:0x1600+0x1000]` equals the
directory SHA `e009d688…`; the `0x7C00 + logical` slice does not. Repeat for every plaintext component of
five packages: only `file_offset + 0x200` matches. `[code-proven]`

---

## 5. Components and the cipher

### 5.1 Inventory (S5M2X V2.7)

58 records, 43 with `flags = 3`, 15 with `flags = 2` — and four of those 15 are zero-length
placeholders (`boot`, `loader2`, `loader3`, `storage`), leaving 11 plaintext components with data. Note
that several names repeat with a `_r` suffix (`postboot1_r`, `postboot3_r`, …) — the updater tolerates both
repeats and zero-length records. Total payload 179,206,656 bytes; the two biggest components are
`program` (`0x2CC0000` = 44.75 MiB, encrypted) and `osddata` (`0x11C0000` = 17.75 MiB, encrypted).

A representative slice of the directory (real values, note `logical` is a flash address):

```
 0 boot           off=0x001600   size=0x00000000  logical=0x00000000  flags=2
 1 loader1        off=0x001600   size=0x00020000  logical=0x00000000  flags=3
 5 program        off=0x021600   size=0x02CC0000  logical=0x00080000  flags=3
 6 compress_pr    off=0x2CE1600  size=0x01000000  logical=0x02D40000  flags=3
18 eep_fix        off=0x6221600  size=0x00020000  logical=0x06280000  flags=3
24 lens_hist      off=0x6287A00  size=0x00060000  logical=0x06360000  flags=2
40 xtk            off=0x93E7A00  size=0x00020000  logical=0x094E0000  flags=2
57 mbr_dummy_d    off=0xAAC7A00  size=0x00020000  logical=0x0ABC0000  flags=2
```

### 5.2 The cipher: five-round AES-128-CBC

`flags = 3` components are encrypted with a **truncated AES-128 in CBC mode**: the standard key schedule
and S-box, but only **5 rounds**, and the final round omits `MixColumns` (standard AES-128 is 10 rounds,
also with no final `MixColumns`). The IV is the record's `+0x3C` field.

```text
state = C ^ rk[5]
for r in 4..0:
    InvShiftRows(state)
    InvSubBytes(state)
    state ^= rk[r]
    if r != 0: InvMixColumns(state)
P[i] = state ^ C[i-1]        (C[-1] = IV)
```

The key is **per-platform, not per-component**. The DC-S5 key (`194364775255595d04e48de2b15e5c2c`) is
public and decrypts all 41 encrypted S5 components (SHA-256 match 41/41). The same key does **not** work
on MC8223/MC8259/MC8243 — 157 encrypted components tested, 0 hits — and no MC8xxx key has been found in
any public source. `[code-proven]` for S5; `[observed]` for the negative MC8xxx result.

> `flags` is not a reliable oracle for "is this encrypted?" on every platform (an early tooling note said
> so). The robust test is `sha256(stored bytes) == directory SHA`, which works for plaintext. For
> ciphertext, neither the SHA nor the entropy is conclusive — but the **updater** only skips decryption
> when `flags = 2`, which is exactly the behaviour the write primitive abuses.

---

## 6. Minimal parser (excerpt)

The full tool lives in [`tools/updfmt/upd.py`](../tools/updfmt/upd.py). The core is 30 lines:

```python
HDR, TOC, REC = 0x200, 0x2EC, 92

def u32(b, o): return struct.unpack_from("<I", b, o)[0]
def crc_ok(d):
    return d[0x40:0x44] == struct.pack("<I", zlib.crc32(d[HDR:]) & 0xFFFFFFFF)

def entries(d):
    n = u32(d, 0x2E8)                      # authoritative count
    for i in range(n):
        r = TOC + i * REC
        name = d[r:r+12].split(b"\0")[0].decode("latin1")
        yield dict(name=name,
                   file_offset=u32(d, r+0x0C),
                   size=u32(d, r+0x10),
                   logical=u32(d, r+0x14),
                   flags=u32(d, r+0x18),
                   sha=d[r+0x1C:r+0x3C],
                   iv=d[r+0x3C:r+0x4C])
```

Sanity checks before trusting a parse: magic; `u32(d,0x3C) == len(d) - 0x200`;
`sum(size) + first_offset == u32(d,0x2E4)`; `crc_ok(d)`; and for every `flags = 2` component
`sha256(slice) == e["sha"]`. All five pass on the reference package.

---

## 7. Repacking — and what it does *not* fix

`tools/updfmt/upd.py pack` rebuilds a package from extracted components, optionally recomputing each
record's SHA-256 and the container CRC32. Round-tripping an untouched extraction reproduces the input
byte-for-byte (this is a good regression test for the parser).

What repacking **cannot** do on its own:

* **It does not re-sign the header.** The ECDSA signature at `0x220` covers `fw[0x000:0x200]`; any change
  to model, version or CRC fields invalidates it. The camera refuses such a package **unless** the
  `eep_fix` policy byte is `1`.
* **It does not make the components decryptable.** A `flags = 3` component you modified will still be
  fed to the 5-round AES engine with the platform key, which you do not have.
* **It does not bypass per-component SHA-256.** The updater recomputes SHA-256 over the plaintext and
  compares it with the directory record. You can trivially satisfy this for a `flags = 2` component
  because you know the plaintext.

Those three facts are the reason the write primitive exists at all: use a **plaintext** component, put
your own SHA-256 in the directory, and let the policy byte carry you past the signature.

---

## 8. Cross-platform notes

| Platform | Magic | `0x0C` | Version example | Entry count | Notes |
|---|---|---|---|---:|---|
| MC801 (S5) | `UPD\0` | `MC801` | `0x02C0` (V2.9?) | 59 | TOC start and record size identical; `program.logical = 0x80000` |
| MC8223 (S5M2) | `UPD\0` | `MC8223` | `0x0250` | 58 | same layout as S5M2X, different `program` size |
| MC8223X (S5M2X) | `UPD\0` | `MC8223X` | `0x0274` | 58 | subject of this document |
| MC8259 (S9) | `UPD\0` | `MC8259` | `0x0210` | 58 | same layout |
| MC8243 (S1M2) | `UPD\0` | `MC8243` | `0x0150` | 62 | same layout |

The `logical` addresses of `loader1` (`0x0`) and `program` (`0x80000`) are **identical across the S5,
S5M2 and S5M2X**, which is why the flash map in [02](02-flash-layout.md) is usable as a starting point for
all three. `[code-proven]`

---

Open questions: is `0x220` always `r||s` (never DER)? What is `+0x24`? Does a valid CRC let a package
with an inconsistent `0x2E4` through? Is the inner header at `0x2A0` compared with the outer one?
