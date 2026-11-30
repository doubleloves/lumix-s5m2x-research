# `updfmt` — UPD container tool

Parse, verify, unpack and repack a LUMIX firmware package. Pure Python 3, no dependencies.

The container format is documented in [`docs/01-firmware-container.md`](../../docs/01-firmware-container.md).

## Usage

```bash
python upd.py info    S5m2XV27.bin
python upd.py list    S5m2XV27.bin
python upd.py layout  S5m2XV27.bin
python upd.py verify  S5m2XV27.bin
python upd.py extract S5m2XV27.bin -o comps/
python upd.py pack    S5m2XV27.bin -s comps/ -o rebuilt.bin --rehash
```

| Command | Output |
|---|---|
| `info` | header fields, five sanity checks, component status counts |
| `list` | one line per directory record: name, `file_offset`, `logical`, size, flags, status, IV |
| `layout` | the same records sorted by `logical`, i.e. the flash map |
| `verify` | the sanity checks plus every component whose SHA-256 does not match |
| `extract` | each stored component as `NN_name.bin`, plus `manifest.tsv` |
| `pack` | rebuild a package, optionally re-hashing and changing the version |

## What `verify` checks

1. `UPD\0` magic.
2. Payload length field (`0x3C`) equals file size − 0x200.
3. Sum of component sizes equals the field at `0x2E4`.
4. Sum + first `file_offset` equals the payload length (no gaps).
5. CRC32 at `0x40` equals `zlib.crc32(fw[0x200:])`.
6. All four version words are equal.
7. For every plaintext component: `sha256(stored) == directory SHA`.

A reference official package passes all seven and reports
`empty=4 encrypted=43 plain-ok=11` (58 records). If your package fails (3) or (4), the directory is
truncated or the file is not a complete package.

## `pack` notes

* It does **not** resize records. Replace a component with a file of exactly the same size.
* `--rehash` recomputes the record's SHA-256 and the container CRC32. Without it the camera will reject
  the result even with the policy byte set.
* `--version 0x0276` rewrites all four version words and the CRC32.
* Round-tripping an untouched extraction reproduces the input byte for byte — a useful parser regression
  test.
* **The ECDSA signature is not recreated** (we have no private key). Any modified package is only accepted
  when the camera's `eep_fix` policy word is `1`; see
  [`docs/03`](../../docs/03-arbitrary-flash-write.md).

## What it cannot do

* Decrypt `flags = 3` components. The MC8xxx five-round AES key is not public and is not in the firmware.
* Tell you whether a `flags = 3` blob is really encrypted. `verify` proves *plaintext* (by SHA-256); a
  non-matching `flags = 3` blob is reported as `encrypted` on the strength of the flag, nothing more.
* Modify a package in a way that makes the camera accept it *without* the policy byte. That is a signature,
  not a field.

## Safety

The tool only reads and writes files. It never opens a USB device. Flashing a modified package can brick
the camera; there is no recovery mode (see [`docs/02 §6`](../../docs/02-flash-layout.md)).
