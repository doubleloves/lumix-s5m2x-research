# 03 — Arbitrary plaintext flash write

*This is the central result of the project. It was verified on hardware, in both directions, on
2026-11-30. Read §7 before attempting anything.*

---

## 1. Summary

We can write **arbitrary plaintext bytes to an arbitrary flash address** without knowing the AES key,
without a private signing key, and without opening the body.

Two independent primitives combine:

| # | Primitive | Mechanism | Verified |
|---|---|---|---|
| **A** | Set the update policy byte to `1` | Service menu `ROM BACKUP → SDALL→DSC(FORCE)` writes EEPROM text back with no crypto check; the policy lives at `eep_fix + 0x1801A` | re-export shows `0x1801A = 0x0001` `[observed]` |
| **B** | Write N bytes to address X | UPD record `flags = 2` (plaintext) + `logical` = X + directory SHA-256 recomputed | X-region 64 KiB became 100 % `0xFF`; restore gave 0-byte diff `[observed]` |

The mental model that had to be discarded: *"changing firmware requires the AES key"*. It does not.
The update path decrypts components **only when `flags = 3`**. A plaintext component is copied verbatim
to the address named in its directory entry, after the updater checks a SHA-256 that the package author
computed — i.e. that we compute.

```
                 ┌──────────── policy = 1 ────────────┐
                 │  ECDSA over the 0x200-byte header  │  skipped
                 └────────────────────────────────────┘
package ──▶ parse 92-byte record ──▶ flags==2? ──yes──▶ SHA-256(plaintext) ok?
                                          │ no                    │
                                          ▼                       ▼
                                  5-round AES-128-CBC      write payload to
                                  (key unknown → fail)     flash[ logical ]
```

---

## 2. Why the write path works

Four facts, each individually verifiable from the container format ([01](01-firmware-container.md)):

1. **`logical` is the flash destination** (`+0x14`, 32-bit). It is never cross-checked against the
   component's *name* — a record called `mbr_dummy_d` may point at `xtk`'s address.
2. **`flags = 2` means "already plaintext"**: the updater does not run the AES stage. (`flags = 3`
   components are decrypted first; `flags` other than 2/3 are treated as unknown and rejected.)
3. **The integrity check is SHA-256 over the plaintext**, stored in the directory record at `+0x1C`.
   It defends against transmission corruption, not against an author — if you write the data, you can
   write its hash.
4. **The signature gate is a policy byte on the EEPROM**, not a check on each component. With policy `1`
   the outer ECDSA signature over the header is ignored; the per-component SHA-256 is **still** enforced.

Everything else (version words, CRC32) is bookkeeping that must be *consistent*, not *authentic*.

---

## 3. Primitive A — writing the policy byte

### 3.1 What the byte is

```
flash address = eep_fix.logical + 0x1801A
S5M2X V2.7    = 0x06280000 + 0x1801A = 0x0629801A
width         = u16 little-endian
values seen   = 0x0000 (enforce signature), 0x0001 (accept unsigned package)
```

The byte is **not** in the UPD package (it would be overwritten by the update anyway). It lives in the
EEPROM region that the service menu can export and import as text.

### 3.2 The menu

Enter service mode: **P mode, single-shot, hold `PLAY` + `AF-ON` while powering on**, then
`MENU → Setup (wrench) → last page → ROM BACKUP`.

| Item | Effect | Result in our tests |
|---|---|---|
| `DSC→SD` | export EEPROM to five `.TXT` files on the card | works |
| `SDALL→DSC(ID CHECK)` | import with consistency check | **rejected our edit**, policy stayed 0 |
| `SDALL→DSC(FORCE)` | import without the check | **accepted**, policy became 1 |
| `SDUSER→DSC(FORCE)` | import user area only | not used |

This is the most important operational detail of the whole procedure: **use `FORCE`**. An earlier note
claimed `ID CHECK` worked once; repeated attempts on V2.7 fail. `[observed]`

### 3.3 Exact edit

1. Export with `DSC→SD`. Five files appear in the card root: `S5M2XU/A/F/K/X.TXT`.
2. Back them up **twice** (the camera will happily write whatever you give it).
3. Open `S5M2XF.TXT` (the `F` region = `eep_fix`).
4. Find the line whose index is `Hc00`. The format is a hex dump: `Hc00` covers `0xC00 × 32 = 0x18000`
   onwards, two bytes per value. The word at `0x1801A` is value **13** (zero-based) / the **14th** value
   on that line. Change `0000` → `0001`.
5. Card back into the camera, service mode, `ROM BACKUP → SDALL→DSC(FORCE)`.
6. Power-cycle. Re-export and confirm the same position now reads `0001`.
7. Restore later by copying the original five files back with the same `FORCE` import.

### 3.4 Lifetime of the policy flag

```
ROM BACKUP write                 -> policy = 1
install a custom package         -> accepted (signature skipped, component SHA enforced)
the update writes eep_fix        -> policy reset to the official value (0)
```

So it is **persistent across power cycles but reset by any firmware update**: a one-shot preparation per
install, not a permanent backdoor. Plan for one `ROM BACKUP` per package installation. `[observed]`

---

## 4. Primitive B — writing to an address

### 4.1 Choosing a target

Pick a region that is

* **plaintext already** (`flags = 2`) so no AES stage is involved, and
* **harmless if corrupted**, because you cannot read it back afterwards.

In the verified experiment the target was `xtk` (`logical = 0x094E0000`, 128 KiB, plaintext, exported by
the camera as `S5M2XX.TXT` — so a backup exists), reached by redirecting the `mbr_dummy_d` record
(`logical = 0x0ABC0000`, 128 KiB, plaintext, disposable).

### 4.2 Building the package

Given the 92-byte record layout from [01 §4.1](01-firmware-container.md):

| Field | New value |
|---|---|
| `name` | unchanged (`mbr_dummy_d`) — the name is not checked against the destination |
| `file_offset` | unchanged |
| `size` | unchanged (or shrink, but keep the record's size consistent with the payload) |
| `logical` | **target flash address**, e.g. `0x094E0000` |
| `flags` | **`2`** |
| `sha256` (`+0x1C`) | `SHA256(new plaintext payload)` |
| `iv` (`+0x3C`) | irrelevant for `flags = 2`, leave as-is |

Then fix the package-level fields:

* version words at `+0x1C`, `+0x1E`, `+0x2BC`, `+0x2BE` — all four equal, and greater than the body
  version (`0x0276` worked; `0x0275` was enough to trigger the update prompt);
* CRC32 at `+0x40` = `zlib.crc32(fw[0x200:])`;
* keep the `panasonic` marker at `0x200` untouched;
* keep the ECDSA signature bytes as they are — they will be invalid, which is precisely what policy `1`
  tells the updater to ignore.

### 4.3 What we actually did (both directions)

**Forward test.** A package at version `0x0276` carried a single modified record:
`mbr_dummy_d`, `logical` `0x0ABC0000 → 0x094E0000`, payload 128 KiB of `0xFF`, SHA-256 recomputed,
CRC32 recomputed. After a normal menu-driven update and a power cycle, the X region read:

| Metric | Before | After |
|---|---:|---:|
| non-zero bytes in the 64 KiB window | 4,783 | 65,536 |
| bytes equal to `0xFF` | 91 | 65,536 (100 %) |
| byte-level difference vs. the original | — | 99.9 % |

**Rollback test.** The original `S5M2XX.TXT` was written back through `ROM BACKUP`; the same window then
matched the pre-experiment dump **byte for byte (0 differences)**.

Also in the same package: the `kizu_data` payload was modified with a recognisable pattern, and it **did
not appear** on the device. That is not a failure of the primitive but a property of the updater — see
§4.4. `[observed]`

### 4.4 Regions the updater keeps alive

Some components are deliberately preserved across updates (settings, calibration, history). Writing to
them through a package has no effect:

```
eep_ow_a / eep_ow_b / eep_adj / eep_fix / eep_act_a / eep_act_b   (documented by the vendor's own tools)
kizu_data                                                          (confirmed by our test)
history / lens_hist / fileinfo / ninsho_db / wifi_info / menu_save (suspected)
```

The policy byte is the exception: it is *supposed* to survive updates, which is why the updater resets it
from the package's `eep_fix` image — restore the original `S5M2XF.TXT` afterwards to return to `0`.

### 4.5 Mechanised version

[`tools/updfmt/upd.py`](../tools/updfmt/upd.py) implements `info`, `list`, `extract`, `verify` and `pack`.
`pack --rehash` recomputes each changed record's SHA-256 and the container CRC32. It deliberately does
**not** expose a "set logical and bump version" switch: that is a five-line change you should make
consciously, with your own backup in hand, not a button.

---

## 5. What this buys, and what it does not

**Buys**

* The ability to place a chosen instruction sequence at a chosen flash address.
* The ability to replace a non-boot component (postboot module, LUT, model data) with a modified copy.
* A reproducible, revertible experimental method for the regions the camera backs up itself.

**Does not buy**

* **A read primitive.** The updater writes; nothing in the package format reads flash back. Without
  reading the current content you cannot do read-modify-write on compiled code.
* **Knowledge of what executes.** Flash is (probably) plaintext, but "which address is fetched as code,
  and when" is a property of `program`, which is AES-wrapped and unreadable.
* **Safety.** There is no recovery mode (see [02 §6](02-flash-layout.md)).

---

## 6. Where the remaining gap is

The open question is one sentence long:

> **Which address, written with what bytes, will be executed?**

Three candidate next steps, in increasing risk:

| # | Experiment | What it proves | Risk |
|---|---|---|---|
| A | Write harmless data into the tail of `program`'s declared region (no live code, no vectors) and boot | that the region is writable without breaking the boot path | **low** — but only if the chosen offset is genuinely unused |
| B | Replace one `postboot*_r` module with a modified copy | code execution in the RTOS context is plausible | medium: a bad module can hang the boot |
| C | Overwrite `program`'s entry at `0x80000` | direct control | **brick** — there is no way back without a flash dump you cannot make |

Only A is defensible without a read primitive. Even A requires a verified dump of the region *and* a way
to restore it; since neither exists today, "the primitive works" does not yet imply "the next experiment is
safe".

---

## 7. Before you try this on your own body

* [ ] You have exported all five EEPROM text files **and** a full card image, twice, on different media.
* [ ] You know the exact `logical` of your target on **your** firmware version (regenerate the table; the
      addresses move when `program` changes size).
* [ ] Your target is `flags = 2` in the official package. Never redirect a `flags = 3` record — the
      updater will try to decrypt your payload with a key you do not have and the result is undefined.
* [ ] Your target is not `loader1`, not `program`, not `compress_pr`, and not the first 128 KiB of any
      region.
* [ ] You accept that a mistake is **permanent**.

---

## 8. Evidence table

| Claim | Level | How it was established |
|---|---|---|
| `logical` is the flash destination | `[code-proven]` | directory semantics + cross-model `0x80000`, contiguity of loaders |
| `flags = 2` skips AES | `[code-proven]` | updater behaviour; S5 plaintext round-trip |
| Component SHA-256 is enforced | `[code-proven]` | decrypted S5 components match 41/41; tampered ones are rejected |
| policy `1` skips the outer signature | `[observed]` | unsigned package with consistent CRCs installed only when policy = 1 |
| policy byte address | `[observed]` | export/edit/import/re-export cycle |
| arbitrary write works | `[observed]` | 64 KiB region 100 % overwritten, then restored with 0-byte diff |
| keep-alive list | `[inferred]` / `[observed]` for `kizu_data` | modified payload did not appear |
| no recovery mode | `[inferred]` (strong) | button/USB/file probes all negative; no vendor procedure published |
