# 02 — Flash layout and boot chain

*Target: Panasonic DC-S5M2X (MC8223X), firmware V2.7. The S5 (MC801) map is included as a reference
because it is the only part of the chain we can read end-to-end.*

---

## 1. The key idea: `logical` is a flash byte offset

The UPD directory has two address-like fields per component
([01 §4.1](01-firmware-container.md)):

* `file_offset` — where the bytes sit **inside the package**;
* `logical` — where the bytes go **on the camera's flash**.

Three independent observations lock this down `[code-proven]`:

1. On the S5, `loader1.logical = 0`, `loader2.logical = 0x1000`, `loader3.logical = 0xA800` — and their
   sizes are 0x1000, 0x9800, 0xC000, i.e. the regions are **back-to-back with zero gaps**.
2. The same components are **not** contiguous in the file (0x1400 → 0x2400 → 0xBC00), so `logical`
   cannot be a file offset.
3. `program.logical = 0x80000` is identical on the S5, the S5M2 and the S5M2X across four firmware
   versions. A flash address that stable is a memory map, not a coincidence.

Therefore: `flash[logical : logical+size] = decrypt(component)` and the whole flash image is simply the
concatenation of all components at their `logical` addresses. Padding between regions is `0xFF` (erased
NAND) or zero, depending on the partition.

---

## 2. S5M2X V2.7 map (from the package itself)

Derived from the 58 directory records of `S5m2XV27.bin`; every address below is the record's `logical`
field. Sizes are decimal-free hex for readability. `[code-proven]`

```
0x00000000  loader1          0x020000   first-stage boot, ARM vector table
0x00080000  program          0x2CC0000  ThreadX RTOS + updater + crypto (44.75 MiB)
0x02D40000  compress_pr      0x1000000  compressed Linux payload? (16 MiB, see §4)
0x03D40000  postboot1_r      0x640000
0x04380000  postboot2_r      0x020000
0x043A0000  postboot3_r      0x7E0000   LDB (media database) code lives here
0x04B80000  postboot4_r      0x020000
0x04BA0000  postboot5_r      0x1C0000
0x04D60000  postboot1_r      0x5E0000   second bank ("_r" = redundant copy?)
0x05340000  postboot3_r      0xD40000
0x06080000  postboot5_r      0x1A0000
0x06220000  eep_ow_a         0x020000   EEPROM image A (settings/calibration)
0x06240000  eep_ow_b         0x020000
0x06260000  eep_adj          0x020000
0x06280000  eep_fix         0x020000   ← policy gate at +0x1801A  (flash 0x0629801A)
0x062A0000  eep_act_a        0x000200
0x062C0000  eep_act_b        0x000200
0x062E0000  eep_exp_a        0x003000
0x06300000  eep_exp_b        0x003000
0x06320000  history          0x040000
0x06360000  lens_hist        0x060000   plaintext in the package
0x063C0000  music            0x360000
0x06720000  osdover          0xF80000
0x076A0000  osddata          0x11C0000  OSD assets (17.75 MiB)
0x08860000  wifi_info        0x020000   plaintext
0x08880000  wifi2_info       0x040000   plaintext
0x088C0000  menu_save        0x040000   plaintext
0x08900000  kizu_data        0x080000   plaintext ("kizu" = calibration/scratch data)
0x08980000  vkizu_data       0x600000   plaintext
0x08F80000  usbcharge        0x020000
0x08FA0000  hm_c_ddr         0x300000
0x092A0000  hm_d_ddr         0x100000
0x093A0000  hr_c_prog        0x010000
0x093C0000  hr_d_prog        0x080000
0x09440000  hr_c_ddr         0x080000
0x094C0000  pzm_data         0x010000
0x094E0000  xtk              0x020000   X-region, exposed as S5M2XX.TXT
0x09500000  lut_data         0x220000   plaintext (3D LUT)
0x09720000  lut2_data        0x860000   plaintext
0x09F80000  dsp_kizu_c       0x010000
0x09F90000  dsp_kizu_d       0x010000
0x09FA0000  dsp_eisldc_c     0x010000
0x09FB0000  dsp_eisldc_d     0x010000
0x09FC0000  raw_kizu_c       0x010000
0x09FD0000  raw_kizu_d       0x010000
0x09FE0000  grid_data        0x240000   plaintext
0x0A220000  hm_d_nw_1st      0x160000   neural-network weights, bank 1
0x0A380000  hm_d_nw_2nd      0x160000
0x0A4E0000  hm_d_nw_3rd      0x160000
0x0A640000  hm_d_nw_4th      0x160000
0x0A7A0000  hm_d_nw_5th      0x160000
0x0A900000  hm_d_nw_6th      0x160000
0x0AA60000  hm_d_nw_7th      0x160000
0x0ABC0000  mbr_dummy_d      0x020000   dummy partition table / spare (plaintext)
-------------------- end of package-defined map: 0x0ABE0000 (180 MiB) --------------------
```

Observations:

* Almost every region starts on a **0x20000 (128 KiB)** boundary. This is the erase-block granularity of
  the NAND, and it is why the regions "drift" when `program` changes size: on S5M2X V2.1 `eep_fix` sat at
  `0x080C0000`, on V2.6 at `0x06280000`, and the difference was exactly the shrink of `program`.
  `[code-proven]`
* `_r` entries duplicate earlier names. Two hypotheses: redundant bank copies for interrupted writes, or
  a second firmware slot. `[inferred]` — not confirmed.
* The last 0x20000 is `mbr_dummy_d`, a plaintext dummy region. It is the component we redirected in the
  write experiment precisely because overwriting it is harmless — see
  [03](03-arbitrary-flash-write.md).

### 2.1 EEPROM regions and the ROM BACKUP text files

The five regions `eep_ow_a/b`, `eep_adj`, `eep_fix`, `eep_act_a/b`, `eep_exp_a/b`, `kizu_data` and `xtk`
are what the service menu calls "ROM". The factory **ROM BACKUP** page exports them as five text files:

| File on card | Region | Confirmed? |
|---|---|---|
| `S5M2XU.TXT` | `eep_ow_a/b` (user settings) | `[inferred]` |
| `S5M2XA.TXT` | `eep_adj` + `eep_act` (adjustment) | `[inferred]` |
| `S5M2XF.TXT` | `eep_fix` | `[observed]` (policy byte) |
| `S5M2XK.TXT` | `kizu_data` | `[inferred]` |
| `S5M2XX.TXT` | `xtk` | `[observed]` (64 KiB region changed in the write test) |

The text format is a hex dump addressed by an `H` index: an `Hc00` line holds offsets
`0xC00 × 32 + i × 2`. The policy word at `eep_fix + 0x1801A` is therefore the **14th value**
(`0x1801A − 0xC00×32 = 0x1801A − 0x18000 = 0x1A`, `0x1A / 2 = 13`, zero-based) on line `Hc00`. This is
the edit described in [03 §3](03-arbitrary-flash-write.md). `[observed]`

---

## 3. Boot chain

### 3.1 S5 (verified end-to-end from a plaintext image)

```
SoC boot ROM (invisible)
 └── loader1  @ flash 0x00000000   4 KiB   ARM vectors, SRAM init, no crypto at all
     └── loader2 @ flash 0x00001000  38 KiB  same template, no crypto
         └── loader3 @ flash 0x0000A800 48 KiB same template, no crypto
             └── program @ flash 0x00080000 15.9 MiB  ThreadX RTOS
                 ├── LOAD loader → postboot1..5  (DRAM around 0x0B1xxxxx)
                 ├── updater: 5-round AES, SHA-256, ECDSA-P256
                 └── zboot @ 0x03B00000 → Linux @ 0x80200000 + DTB + squashfs roots
```

Evidence `[code-proven]`:

* `loader1` uses only 0x844 of its 0x1000 bytes; the rest is `0xFF`. A whole-image scan for AES S-box,
  inverse S-box, T-tables or any 16-byte key finds **nothing**. Same for `loader2` and `loader3`.
* `program` contains the AES tables and the key `1943…5c2c` — i.e. the key sits **inside** the object it
  decrypts. Circular dependency, so flash cannot be ciphertext-under-that-key.
* The updater's `program` component is byte-identical (SHA-256) to the bytes on a dumped flash, and its
  first instruction is a valid ARM branch vector table.

Confidence that **the S5 flash is plaintext: 85–90 %**. The only surviving alternative is that the SoC
boot ROM does in-line decryption with an eFuse key, and that the plaintext-looking image is a coincidence
of a second, differently-keyed copy. No positive evidence for that.

### 3.2 S5M2X (structurally inferred)

The MC8223X package has **no `zboot`/`dtb`/`zimage`/`rootfs` records**. Instead there is
`compress_pr` — 16 MiB at `0x02D40000`, right after `program` — and the GPL kernel's `bootargs` point at a
RAM rootfs (`rdinit=/sbin/finit root=/dev/mtdblock0 slram=...`). The most economical explanation is that
`compress_pr` **is** the compressed Linux image plus its initramfs, unpacked by `program` into DRAM at
boot. `[inferred]`

The loader stages are structurally the same as the S5: `loader1` at 0, then `program` at 0x80000. We
cannot verify the S5M2X bytes because the components are AES-wrapped and the key is unknown (see
[§5](#5-the-encryption-question)). Nothing about the write primitive depends on this inference.

---

## 4. What each region is for

| Region | Role | Why we care |
|---|---|---|
| `loader1` | first-stage boot | Writing here is the fastest way to brick. **Do not touch.** |
| `program` | RTOS main image: updater, crypto, service-mode state machine, LOAD loader | The single most interesting target; also the most dangerous ("write only, cannot read"). |
| `compress_pr` | compressed Linux | If it is a compressed filesystem image, a write primitive plus a *read* primitive would open user space. |
| `postboot3_r` | LDB ("Lumix DataBase") code | Identified from embedded source names `ldb_journal_wbtask.c`, `ldb_journal_internal.c`; see [09](09-mediadb-format.md). |
| `eep_*` | settings, calibration, policy | Byte-addressable through ROM BACKUP; source of the policy byte. |
| `kizu_data` | calibration/scratch | Kept alive by the updater — see the "keep-alive" list in [03 §4.3](03-arbitrary-flash-write.md). |
| `xtk` | X-region, exported as a text file | Our verification target: small, plaintext, and backed up by the camera itself. |
| `hm_d_nw_*` | neural-network weights (7 banks) | Large, plaintext, aligned; plausible future target for feature work. |
| `mbr_dummy_d` | dummy/spare | Safe redirect target; already used once. |

---

## 5. The encryption question

* Package components with `flags = 3` are 5-round AES-128-CBC, IV from the directory.
* On the S5 the key is public and all 41 encrypted components verify (SHA-256 41/41 after decryption).
* On MC8223/MC8259/MC8243 the same key decrypts **nothing** (157 components, 0 hits), and no key has
  been located: not in `program` (because it cannot be decrypted), not in the EEPROM images (469
  candidates tested), not in the RTOS `postboot` images as a raw 16-byte sequence. `[observed]`
* Consequence: the MC8xxx `program` is opaque. This is the single biggest analytical gap in the whole
  project — but it does **not** block writing, only understanding what is already there.

---

## 6. Recovery: there isn't one

We tested the obvious candidates for entering a recovery/bootloader path (button combinations at power-on,
USB descriptors for a ROM download mode, an SD-card rescue file). The S5M2X exposes:

* normal PTP (`04DA:2382`) and mass storage (`04DA:…`) in the retail firmware;
* a service-mode personality `04DA:2370` reachable with `PLAY + AF-ON` at power-on (see
  [11](11-service-mode.md));
* no documented or discovered ROM/USB recovery mode.

So: **a write to the boot path is permanent.** Every experiment described in this repository either
touches a region the camera itself backs up (EEPROM), a region the package declares disposable
(`mbr_dummy_d`), or is read-only.

---

## 7. Reproducing the map

```bash
python tools/updfmt/upd.py list S5m2XV27.bin            # 58 records, logical + flags
python tools/updfmt/upd.py info S5m2XV27.bin            # CRC, counts, payload span
```

`list` prints the `logical` column in the same order as §2, so the table above can be regenerated from any
package. The tool never loads or writes a device.

---

## 8. Open questions

1. Do `_r` components form a second boot slot, or are they "redundant copy for interrupted update"?
2. Is `compress_pr` a gzip/xz stream, a squashfs image, or an encrypted container? (Magic bytes are not
   visible without decryption.)
3. Which physical NAND chip, and does it have bad-block management that could remap a region we write?
4. What is at `0x0ABE0000`..end of the physical device — factory data, a second bank, or nothing?
5. Does the updater verify the written-back flash after a component write? (The observable behaviour
   suggests it verifies before writing, not after.)
