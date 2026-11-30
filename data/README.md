# `data/` — samples and layout notes

Everything here is **metadata or synthetic data**. There is no firmware, no camera
dump, no media-database content, no serial number and no user data.

| File | What it is | Why it is safe to publish |
|---|---|---|
| `upd-header-s5m2x-v27.txt` | annotated hex dump of the first 0x100 bytes and the pre-directory block of an official package | container metadata; signature bytes elided |
| `upd-directory-excerpt.tsv` | 9 of 58 directory records, field layout | structural (names/addresses/sizes), no code |
| `capability-record-0x06000014.hex` | one 102-byte PTP capability descriptor, decoded | protocol enum table (format families) |
| `ldb-block-headers.txt` | synthetic block-header examples and the field model | synthesised from observed patterns; no card content |

What is deliberately absent:

* any `.bin` update package or extracted component (copyright, and 90–180 MB);
* any `program`, `zImage`, rootfs or squashfs;
* any EEPROM export, LDB file, photo, serial number or Wi-Fi credential;
* any image produced by `tools/exfat/mkpoc.py` (generate it locally if you have a
  reason to).
