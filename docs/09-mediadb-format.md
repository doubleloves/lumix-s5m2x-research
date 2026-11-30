# 09 — Media database format (`.B00` / `.D00` / `FILEINFO.TBL`)

*The `PRIVATE/PANA_GRP/PAVC/LUMIX/` directory on every LUMIX card contains a small database that the camera
maintains. There is no public specification. This is what five real files from an S5M2X-formatted card
show, cross-checked against the code that handles them.*

> **Update 2026-11-30 (evening).** Journal replay was confirmed on hardware, and the out-of-range `index`
> test was run: `index = 8192` produced no out-of-range `.D00` write and no file-size change. The index is
> bounded or the write is safely refused — see [13 §4](13-negative-results.md). The format description below
> is unchanged.

---

## 1. The files

| File | Size | Blocks of 8 KiB | Fill byte | Role |
|---|---:|---:|---|---|
| `CONTENTS.B00` | 1,646,592 | **201** | `0xFF` | journal / write-back log |
| `CONTENTS.D00` | 475,136 | 58 (15 on an empty card) | `0x00` | data file, grows by block |
| `GROUPINF.B00` | 1,646,592 | 201 | `0xFF` | journal for group info |
| `GROUPINF.D00` | 16,384 | 2 | `0x00` | group info data |
| `FILEINFO.TBL` | 18,008 | 2 + 1,624 B | `0x00` | file-information table |

`1,646,592 = 201 × 8192` exactly. The 201-block capacity is **hard-coded** — the same two "1608 KB"
`.B00` files have been reported on LUMIX bodies since at least 2019, so the format and its journal depth
are a decade-old compatibility artefact. `[public]` (user reports) + `[observed]` (file sizes)

Names in the firmware confirm the design: `ldb_journal_wbtask.c`, `ldb_journal_internal.c`
("LDB" = Lumix DataBase, "wbtask" = write-back task), plus the literal paths
`\PRIVATE\PANA_GRP\PAVC\LUMIX\CONTENTS.D00`, `GROUPINF.D00`, `FILEINFO.TBL`, `CONTENTS.CPY`,
`GROUPINF.CPY` and a `TEMP\*.CPC/CPG` scratch area. `[code-proven]` (strings in the RTOS module)

---

## 2. Every block starts with a 4-byte header

Reading the first `u32` (little-endian) of each 8 KiB block gives a very regular pattern:

```
CONTENTS.D00, blocks 1..57:   u32 = (block_index << 4) | state
GROUPINF.D00:                 bit 27 set (0x08000000)
journal free slot in .B00:    u32 = 0x00000050
```

| Bits | Field | Meaning | Confidence |
|---|---|---|---|
| 0–3 | `state` | `0x8` superblock, `0xD` data, `0xA` newest/uncommitted, `0x1` allocated-empty, `0x0` journal header, `0x50` whole-word free marker | high |
| 4–26 | `index` | logical block number, **23 bits** (8 M blocks = 64 GiB max) | high |
| 27 | `group` | 1 = GROUPINF schema, 0 = CONTENTS schema | high |

Example from a card with two photos:

```
blk  1  u32=0x0000001D  index= 1  state=0xD
...
blk 14  u32=0x000000ED  index=14  state=0xD
blk 15  u32=0x000000FA  index=15  state=0xA   <- newest, the two photo records live here
blk 16  u32=0x00000101  index=16  state=0x1
```

`index` is **directly attacker-controlled** by editing a card. If the parser uses it to index a block
table or the 4 × 8 KiB buffer pool (§5), that is an out-of-bounds candidate. This is the single most
interesting field in the format.

---

## 3. Block 0: a 28-byte format stamp

Bytes `4..31` of block 0 are identical for the same file type across `CONTENTS` and `GROUPINF`:

```
CONTENTS.B00 : 12 18 | 1D 03 1B 16 0C 14 04 02 13 17 07 0E 01 10 15 09 06 1C 1A 0F 1E 19 0A 05 0B 00
GROUPINF.B00 : ... identical to CONTENTS.B00 ...
CONTENTS.D00 : 20 08 | 10 04 02 13 17 1A 12 0E 01 14 15 03 09 08 06 1C 07 0F 1E 19 0A 05 0B 00 01 06
GROUPINF.D00 : E0 04 | ... identical to CONTENTS.D00 except the first two bytes ...
```

It is **not** a Huffman table, an S-box, or a permutation. Three independent proofs:

1. A permutation must be a bijection. The B00 stamp is missing four values and the D00 stamp repeats
   three — neither is injective.
2. Huffman code lengths must satisfy Kraft's inequality; these values (including `0x00` and `0x20`) do not.
3. The firmware contains the same 28 bytes as a `.rodata` constant next to the `".D00"`/`".B00"` strings,
   and the code copies it as **one 28-byte block** (`movs r2,#0x1c` twice in the function at `0x1AD166`).
   A code table would be interpreted entry by entry, not memcpy'd.

The first two bytes differ per file and look like a length/cursor (`0x1812`, `0x0820`, `0x04E0`); the
remaining 26 are constant. Practical consequence: the parser almost certainly compares this stamp as a
whole. Corrupting it should only invalidate the database (rebuild), not overflow anything.
`[inferred]` — the rebuild path itself is worth fuzzing.

---

## 4. Inside a data block

Only the first **512 bytes** of a data block are used; the rest is `0x00` (D00) or `0xFF` (B00 tail).
Blocks are TLV-ish with a variable record length, and the only field that is 100 % certain is the name.

```
0x1E030: "107_PANA" "P1074775"          <- 8-byte directory + 8-byte basename, plain ASCII
0x1E079: "107_PANA" "P1074776"          <- next record starts 0x49 = 73 bytes later
```

Around the name:

```
prefix (31 B): a7 d2 1a ff 05 00 0a 01 00 00 06 80 18 ff 00 80 ff 05 00 a7 d2 1a ff 0d 00 ff 08 ff ff 0e 00
name   (16 B): "107_PANA" "P1074775"
suffix (26 B): 1b 27 94 b7 4c 04 ff 04 00 c8 bf 3e 58 48 30 3f 58 48 30 3f 58 1b 27 ff 1a ff
```

What changes between consecutive photos:

| Field | Photo 1 | Photo 2 | Reading |
|---|---|---|---|
| 24-bit id (twice per record) | `0x1AD2A7` | `0x1AD2A8` | monotonically increasing record id |
| u32 | `0x044CB794` | `0x044CF5E2` | difference 15,950; if ms, ~16 s between shots |
| 3 bytes | `c8 bf 3e` | `d8 bf 3e` | differs by 0x10 |
| two u32s | `58 48 30 3f` ×2 | `58 58 30 3f` ×2 | likely one timestamp stored twice (create/modify) |
| tail | `1b 27 …` | same | unknown |

There is **no length prefix** and **no per-block checksum**. The record length must be derived from the
schema, which is why the format is fragile and why a wrong length field is a plausible memory-safety bug
rather than a "database invalid" error.

`FILEINFO.TBL` is 18,008 bytes of zeros on a card with two photos. `18,008 = 8 + 250 × 72` suggests a
fixed 250-entry table with 72-byte entries — suspiciously close to the 73-byte record stride above.
`[inferred]`; it probably fills only for video or on clean unmount.

---

## 5. Journal semantics

Aligning `.B00` blocks with `.D00` blocks by `index`:

| B00 block | state | matches D00 block | Observation |
|---:|---|---:|---|
| 1 | `0x8` | 0 | first 512 bytes **byte-identical** (superblock snapshot) |
| 4..16 | `0xD` | 2..14 | header differs by 2 bytes; body is an **older version** of the same block |
| 2, 3, 17..200 | `0x50` | — | free slots: `50 00 00 00` + `0xFF` fill |

D00 block 15 (state `0xA`, newest) has **no** journal copy, and neither does block 1. That matches a
write-back design: committed *old* versions go to the journal; the current block stays in `.D00`.

The four 8 KiB buffers seen in the RTOS module's init (a `bic #0x3f` followed by writes at `+0x2000`,
`+0x4000`, `+0x6000`) look exactly like a 4-slot block pool. `[inferred]`

Who parses it: the ARM32 Thumb-2 module `postboot3` (strings `ldb_*`, 130 `StcContents*` C++ symbols,
FSAL async calls), i.e. **ThreadX RTOS**, at card mount and when browsing. Linux is not in this loop unless
`ipcufs` proxies it. **Replay was observed on hardware:** after a boot, `.B00` block 1 had been consumed and
freed, and `.D00` block 0's counter had incremented ([13 §4](13-negative-results.md)). `[observed]` for the
replay, `[code-proven]` for the code.

---

## 6. Attack surface, ranked

| # | Field | Why it is dangerous | Value |
|---|---|---|---|
| 1 | **journal block `index`** (bits 4–26) | used to decide where to write back; **tested 2026-11-30: `index = 8192` wrote nothing out of range** | tested — bounded |
| 2 | `state` (bits 0–3) | decides whether a block is replayed; unknown values may fall into a default branch | high |
| 3 | `u16` at block+4 | looks like "end of data" for the parser loop; a large value walks past 512/8192 | high |
| 4 | group bit 27 | selects the schema; flipping it may make the parser read one struct as another | medium/high |
| 5 | `FILEINFO.TBL` entry count/content | currently all zeros; non-zero values may enter the parse path | medium/high |
| 6 | 16-byte name | fixed-width, not NUL-terminated; if concatenated into `P1074775.JPG` for downstream code, interesting | medium |
| 7 | 24-bit record id | if used as an array index / dedup key | medium |
| 8 | 28-byte stamp | whole-block compare → "database invalid" (DoS) | low |

**Absent, and that matters:** no checksums, no length prefix, no version/migration logic found.

The most likely bug shape **was** journal replay with an out-of-range block index, not a stack overflow:
attacker edits a `.B00` header, camera replays on boot, and 8 KiB of data lands at the wrong place in
`.D00`. It was tested on 2026-11-30 and is **not** there: the edited block was consumed, but `.D00` did not
grow and no other file changed ([13 §4](13-negative-results.md)). The remaining candidates are the `u16` at
block `+4` and `FILEINFO.TBL`.

---

## 7. Safe test plan (sacrificial card required)

Preconditions: a second card of the same capacity (or a full card image you can restore), a charged
battery or USB power, and the five files copied to `orig/` with SHA-256 recorded.

**Step 6 was executed on 2026-11-30** with `index = 8192` rather than `0x7FFFFF`; the result is in the row.
The other steps remain unexecuted.

| Step | Edit | Expected | Risk |
|---|---|---|---|
| 0 | none | playback shows both photos; note whether the camera rewrites the files on power-off | none |
| 1 | stamp byte `CONTENTS.D00 + 6`: `0x10 → 0x11` | database invalid → rebuild or ignore | low |
| 2 | `CONTENTS.D00` block 0 `u16@4`: `0x0820 → 0xFFFF` | if used as a length, read past the block; possible crash | low/medium |
| 3 | block 15 header `0xFA → 0xF1` (state `0xA → 0x1`) | the newest block looks empty; photos "disappear" from the camera but files remain | low, reversible |
| 4 | first 64 bytes of `FILEINFO.TBL` ← `0x01` | enters the "non-empty table" parse path | medium |
| 5 | name field `P1074775` → `P107477X` | one bad entry vs. whole database invalid | medium |
| 6 | `.B00` block 3 header `0x2D → 0x0002000D` (index 8192) | **executed**: replay consumed the block, `.D00` stayed 58 blocks, no out-of-range write | **done** — [13 §4](13-negative-results.md) |

Read the outcome through behaviour only: the S5M2X runs with `console=null`, so there is no dmesg. Watch
for boot-to-menu latency, freezes, spontaneous reboots, and whether the camera rewrites the files (a
rewrite proves the repair/rebuild path ran).

---

## 8. Why this is worth a look at all

* It is one of the few formats that is **plaintext, attacker-authored, parsed by the camera at boot**, and
  maintained by code that has clearly not been fuzzed in public.
* The parser is in **RTOS**, a separate address space from Linux — a bug here is not mitigated by anything
  described in [04](04-kernel-diff.md).
* The format is small enough to model completely (five files, one block header, one record stride).

Against that: it is reachable only by physical card manipulation, the failure mode may be "card
unreadable", and we do not have the RTOS binary in a form we can disassemble around the parser
(`postboot3` is a LOAD module, and the reachable function has not been traced).

---

## 9. Evidence and gaps

| Claim | Level |
|---|---|
| 8 KiB blocks, 201-block journals | `[observed]` (file sizes, header pattern) |
| block header layout `index<<4 / state` | `[observed]` (57 consecutive blocks) |
| 28-byte stamp is a constant, not a code table | `[code-proven]` (firmware `.rodata` + 28-byte memcpy) |
| names are plaintext 8+8 ASCII | `[observed]` |
| journal holds older copies of D00 blocks | `[observed]` (byte compare) |
| parser runs in ThreadX RTOS | `[observed]` (replay) + `[code-proven]` (`postboot3`) |
| `index` reaches a memory access without a bound check | **disproven for replay** — `index = 8192` produced no OOB write `[observed]` ([13 §4](13-negative-results.md)) |
| record layout beyond the name | partially — many fields still `?` |

Open questions:

1. **Answered: yes** (or the write is safely refused) — `index = 8192` produced no out-of-range write; see
   [13 §4](13-negative-results.md). The exact mechanism (bound check vs failed file write) is still unknown.
2. What are the 5-byte `66 00 01 XX FF` entries in block 0? (A slot/free-list encoding, semantics unknown.)
3. Does `FILEINFO.TBL` only fill for video, or on clean unmount?
4. Which of the two card slots' databases does RTOS own? (see [06 §5.2](06-exfat-vulnerability.md))
5. Can the camera be made to replay a journal without a full boot (e.g. reinsert the card)? That would
   make iteration much faster.
