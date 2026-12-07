# LUMIX DC-S5M2X Research

> **中文导航（默认中文版见 [README.zh-CN.md](README.zh-CN.md)）**
>
> 本项目逆向分析 **Panasonic LUMIX DC-S5M2X**（MC8223X / S5IIX，Milbeaut SC2006A/B，
> 4× Cortex-A53，Linux 4.19.124 + T-Kernel），固件 V2.7。中文研究系列共 **十一批 163 份**
> （主系列 157 + 对焦专题 6），全部为静态分析 + 模拟器 + 只读实测，不碰真机固件。
>
> - **完整中文索引**：[docs/README.md](docs/README.md) · [docs/INDEX.md](docs/INDEX.md)
> - **想快速了解**：[163 一页纸总结](docs/163-一页纸总结.md) → [162 使用手册](docs/162-使用手册.md)
> - **画质"变差"的答案**：[200 V-Log CNR](docs/200-S5M2各版本V-Log-CNR.md) · [202 完整差异](docs/202-V1.1与V2.0的全部差异及降噪影响.md)
> - **对焦为什么 1080p60 没 PDAF**：[138 模式门控](docs/138-PDAF模式门控分析.md) → [286 独立复核](docs/286-对焦模式重大更正的独立复核.md)
> - **模拟器与工具**：[169 模拟器](docs/169-用S5M2X固件跑模拟器.md) · [tools/](tools/README.md)
> - 下方为英文正文；中文全文请点开 [README.zh-CN.md](README.zh-CN.md)。
>
> **欢迎交流学习！B站：醒目不醒目**

Reverse engineering notes, format documentation and tooling for the **Panasonic LUMIX DC-S5M2X**
(platform code **MC8223X**, also sold as **S5IIX**; Milbeaut **SC2006A/B** / pvc04v, 4× Cortex-A53,
Linux 4.19.124 + T-Kernel 1.00.01 RTOS), firmware **V2.7**.

[中文版说明](README.zh-CN.md)

> **Chinese research series — eleven batches, 163 reports** (157 main series + 6 af-research focus reports).
> Full index: [docs/README.md](docs/README.md) and [docs/INDEX.md](docs/INDEX.md).
> *Batch 1 (2026-12-01, 30 reports)* — firmware walkthrough, key recovery (key withheld), PDAF gating,
> IMX410 readout modes, colour-pipeline diff, hidden features.
> *Batch 2 (2026-12-02, 14 reports)* — QEMU emulator running the real S5M2X firmware, the VeriSilicon
> NBG model format and the Acuity toolchain, DFD-off / PDAF-only patches, ARRI LogC3 and Leica
> portability studies, a user manual and a one-page summary.
> *Batch 3 (2026-12-02, 27 reports)* — **the complete answer to "why did image quality get worse"**,
> **the absence of any recovery channel**, **confirmation of the S5M2 model key**, the bandwidth
> ceiling, runtime memory patching in the emulator, how DFD/PDAF are actually arbitrated, the SD-card
> speed-negotiation bug, and full version-by-version firmware comparison.
> *Batch 4 (2026-12-02, late, 23 reports)* — the emulator gets **past the first screen**; a lens model
> and the lens command/response handshake; independent QEMU verification of the **U-Boot SD-boot patch**
> (and the address bug that made the first version silently useless); the **EL3/SMC** entry point;
> 32-bit DRAM aliasing; EEPROM backup forensics (`policy=1` confirmed); an **8-byte SD-driver fix**;
> and a survey of public work on this generation.
> *Batch 5 (2026-12-03, 30 reports)* — the **0x48 64-bit physical-address read** (4 bytes per
> transaction, verified on hardware), a **16 KiB blind key-window sweep** that closes the loop,
> the **factory `.upd` early-boot full-partition reflash channel** (correcting “no recovery channel”),
> 27-version feature archaeology (zero removals), 510 TCBs measured, a de-Linux-ification study,
> the 12-part system framework, and a from-zero-to-cracked workflow trilogy.
> *Batch 6 (2026-12-03, 6 reports)* — the **DDR training record is `0x65F8` (26,104 B), not 9,340 B**
> (8 GiB physical / 6 GiB address space); a **redrawn 0x48 accessibility map** (the non-secure world
> sees only a 2 GiB window); the three EL3 stub defects pinned down; a flash-fault triage report;
> and the batch-5 archive note (public edition).
> *Batch 8 (2026-12-03, late; 9 reports + 244 update)* — **4 KiB / 4 sessions / ≈8 s to the key**
> (the key sits at `window+0xB90`), the **TrustZone `0x4_80000000` boundary**, a 1000-slot SMU ledger,
> an 8 GiB usage audit, the emulator synced to `eeb9469`, a QEMU check of the factory `.upd` recovery
> channel (still returns `0xC201`), the first `blindkey.py fetch` hardware run, the S1R2 audit, and
> **SD-card boot** (U-Boot layer workable; Boot ROM still not).
> *Batch 9 (2026-12-03, late; 1 main report + 6 af-research reports + 2 explainers)* — **the 450 MiB of
> "unattributed" low memory is an address-space complement**: 308 hardware point reads show only
> ≈67.7 MiB is real data and ≈374 MiB is zeros / `0xFF` / pseudo-values; the SMU pool starts at
> `0x4_2D0E0000` and never enters the low region, and `0x4_2` is readable (so it is not the secure
> world). The new **af-research sub-series** answers the four PDAF "why"s (mode 18's horizontal merge
> vs mode 23, four different gate types, `0x388100` as a qualification check, 13×5 as a geometric
> selector), compares Sony / Nikon / Panasonic same-frame strategy, and pins the Nikon Z6 3.80 base
> address `0x10000000` and its module layout.
> *Batch 10 (2026-12-03, late; 11 reports + 190 / 194 updates)* — **major AF correction** (`0x374450` is an
> aperture/F-number gate; PDAF first, DFD only when the gate fails; 194 gets an errata header and keeps its
> original text); all five h=1 patches verified in QEMU; three SD-boot paths and the rescue matrix;
> **no software recovery for a broken `compress_pr`**; CineD quote traced (never tested the S5M2); S1M2/G9M2
> colour pipeline; the 180-shot burst limit.
> *Batch 11 (2026-12-04, 7 reports)* — **HJ Shell has 185 commands, not 35**, and a **file-based debug console**
> (boot-time SD `AUTO.TXT` + `wr` memory-to-card dumps) **works on the real body** (212 B DRAM patch, one-shot,
> battery pull reverts). The **left-half viewfinder** narrows to the display path (changing `VdOut[18]` does
> nothing; the 13-segment VOU register table is located, but MMIO reads need an EL3 read stub); the console-tee
> patch is finalised; the **RTOS is a library-style T-Kernel** with three software-injection paths; and the
> bottom layer of colour, AF/metering and AI is written down (41×19 PD grid, F8/F18 aperture gate, CC2's nine
> matrices, 320×256 → 7×VPMN → 13×5 for AI). 374 (all non-target-model content) and 287–371 stay local.
> Seven interactive explainers live in [visual/](visual/), twelve figures in [images/](images/).

---

## 1. What this project is

This repository documents an **independent, owner-performed** teardown of the S5M2X firmware and its
attack surface: how the update container is built, how the flash is laid out, what the vendor's GPL
kernel source actually contains, and which interfaces are reachable from a PC, a memory card or a USB
device.

It has **two independent write primitives** — arbitrary plaintext to arbitrary flash addresses
through the update container, and a settings-partition write through the camera's own config import,
both verified on hardware — plus a **4-byte read primitive** (`0x48`, ~512 B/s with a 260-word
session), and **DRAM-only code execution on the real body** (one-shot, battery pull reverts it, see
[docs/373](docs/373-真机文件式调试台首跑成功.md)); persistent / signed execution is still missing.
The second write primitive turned out
to be a **write-policy bypass**: it changes settings that the camera's own `0x9403` write command refuses.

There is also a purely **offline + emulator** branch: the real S5M2X firmware boots to the camera's
first screen in QEMU, and inside the running guest we get a `uid=0` shell — which gives us, for the first
time, a zero-risk way to *validate a patch* (see [§3.10](#310-the-emulator-a-zero-risk-way-to-validate-patches)).

Nothing here is a "jailbreak" for someone else's camera. Every procedure was performed on the authors'
own body, most of it is read-only or fully reversible, and the destructive steps are explicitly marked.

**Current state: L1 + L2 (DRAM-only) + L4 of L5.**

```
L0  download + unpack firmware                      ✅
L1  write arbitrary flash (any address, plaintext)  ✅  ← we are here
L2  execute custom code (on the device)             ◐  DRAM patch only; battery pull reverts (docs/373)
L3  read arbitrary memory (read primitive)          ◐  0x48: 4 B/read, ~512 B/s
L4  fully decrypt the firmware                      ✅  offline; keys withheld (docs/127, docs/199)
```

> **The core conclusion (updated 2026-12-03, late):** *"We now have two independent persistent flash write
> primitives, and a working read primitive."* `0x48` reads 4 bytes at an arbitrary 64-bit physical
> address (~512 B/s measured). The key sits at `window+0xB90`, so **4 KiB / 4 sessions / ≈8 s** is
> enough for a complete key recovery; 16 KiB takes 19 sessions (~26 s) and adds the 414 B
> runtime-vs-static difference. The bottleneck has moved from *"cannot read"* to *"how much to read"*.

---

## 2. Where the project stands

| Dimension | State | Numbers |
|---|---|---|
| Unpack + decrypt | ✅ all 58 components | V2.7: 58 components; **13** S5M2X versions + **14** S5M2 versions = **27 official packages** |
| White-box coverage | ✅ every image | RTOS / U-Boot / Linux kernel / two rootfs / application / NPU models |
| Version comparison | ✅ byte-exact | S5M2X 13 × S5M2 14; core NR and LUT pipelines show **0 differences** |
| Write primitives | ✅ two | arbitrary flash address (policy-gated) + settings partition (no gate) |
| Read primitive | ◐ 4 bytes/read | `0x48`: arbitrary 64-bit physical address, ~512 B/s; 4 KiB / 4 sessions / ≈8 s gets the key |
| Code execution on device | ◐ **DRAM only** | 373 runs a real shell auto-script + `wr` dump on hardware (212 B patch, one-shot, battery pull reverts); persistent execution still missing |
| Emulator | ✅ past first screen | real S5M2X firmware 7/7 boots; 3/3 past the time-zone screen into live view; `uid=0` shell over UART `0xE700070` |
| Recovery channel | ⚠️ **split** | still none for `compress_pr` / `loader1`; a factory `.upd` early-boot full-partition reflash channel can rescue Linux / rootfs / `program` bricks (`0x11D3BE710`, zero version threshold) |
| Service mode / EL3 | ✅ verified | `0x9B`/`0x9C`/`0x5C` RAM access; **`0x48` 64-bit address read (4 B/read)**; EL3 stub entry `0x0820CC2C`; 55 MiB RTOS-state window mapped |
| Reports | ✅ 163 public | 157 main series (126–286, 372–379) + 6 af-research (000–004b); 1–125 are earlier internal records, not published |

---

## 3. Key findings

### 3.1 The update container is not encrypted end-to-end — the flash is plaintext

The `.bin` update package (`UPD\0`) wraps a 0x200-byte header, a 58-entry directory and a payload of
components. 43 of them are wrapped in a **5-round AES-128-CBC** variant; the rest are plaintext. What
matters is that the updater **decrypts before writing**: the flash itself holds plaintext. That is why an
unencrypted component (`flags = 2`) can be written to any address without ever knowing the AES key.
→ [docs/01](docs/01-firmware-container.md), [docs/02](docs/02-flash-layout.md), [docs/127](docs/127-AES密钥收编与组件重建.md)

### 3.2 A one-byte policy flag gates the signature check — and a service menu writes it

`eep_fix + 0x1801A` is a little-endian `u16` policy value. With `1`, the updater skips the outer ECDSA
signature (the per-component SHA-256 is still enforced). The value is reachable through the factory
**ROM BACKUP** menu (`SDALL→DSC(FORCE)`), which copies EEPROM text files from the SD card back into the
camera with no cryptographic check.

> **One correction worth remembering:** the policy flag is **not** in the UPD package header. There is no
> offset for it there. It lives only in the camera's `eep_fix`. → [docs/183](docs/183-我们的跳过验签方法.md)

### 3.3 "Where does it go" is a directory field — hence arbitrary flash write

Each 92-byte directory entry has a `logical` field at `+0x14`, which the updater treats as the **target
flash address**. Change it, keep `flags = 2`, recompute the entry's SHA-256 over the new payload, fix the
version words and the container CRC32, and the camera will write your bytes to that address. Verified both
ways: a 64 KiB region turned 100 % `0xFF`, and restoring the original dump produced a **0-byte diff**.
→ [docs/03](docs/03-arbitrary-flash-write.md)

### 3.4 The complete answer to "why did image quality get worse"

This is the most important result of the third batch.

**One change, then nothing for almost three years.** On the S5M2, **V1.1 (released 2023-03-28)** shipped
V-Log chroma noise reduction at `148/111/74/37` (mild); from **V2.0 (released 2023-06-13)** onward it is
`1023/768/512/256` — pinned to the top of the 10-bit range. Across 27 public packages (14 S5M2 + 13 S5M2X),
the mild version's 4 KB block hash appears **exactly once**; the other **26 versions are identical**,
including the latest S5M2 V3.7 and S5M2X V2.7.

**The boundary is known to the minute.** V1.1 was built 03-15 13:43 (mild); V2.0 was built 06-05 11:42 and
S5M2X V1.1 at 06-05 11:45 — **three minutes apart, both already at 1023**. So there was never a gradual
"each generation gets worse"; there was **one shared source change**.

**The vendor calls it an improvement.** The release note says "improved image quality when shooting with
V-Log". What actually happened is that chroma NR was pushed to its ceiling and the edge-preservation
threshold was disabled, leaving a plain low-pass filter.

**The cost is quantifiable.** At ISO 640, V-Log retains about **40 %** of fine chroma structure (−8.0 dB)
and suppresses chroma noise by about **55 %** (45 % remaining, −6.9 dB), with the **luma channel at 0 dB**.
All seven gain nodes are byte-identical — **the strength is independent of ISO, so lowering ISO does not help**.

**It is irreversible.** Boosting fine chroma by +8 dB brings the texture back and brings the old chroma noise
back with it; SNR does not improve. The real loss sits in three places: 4:2:0 chroma Nyquist, the filter's
frequency-domain zero, and 10-bit quantisation.

→ [docs/190](docs/190-V-Log色度降噪深挖.md), [docs/197](docs/197-寻找S5M2X-1.0固件.md),
[docs/200](docs/200-S5M2各版本V-Log-CNR.md), [docs/187](docs/187-G9M2画质劣化调查.md)

### 3.5 Recovery: what does not exist, and what does (corrected 2026-12-03)

**The conclusion has two halves: there is still no channel that can rescue `loader1` / `compress_pr`; but
the early RTOS boot path contains a factory `.upd` full-partition reflash channel that can rescue Linux /
rootfs / `program` bricks.**

| Channel you might assume | Reality |
|---|---|
| UPD key combo / boot-time button | **Not a general recovery entry.** U-Boot runs `bootdelay = -2`, `bootcmd` is a fixed string with no branches; `fastboot` / `dfu` / `button` / `gpio` / `recovery` match zero strings |
| Bootloader-level USB download | **None.** No DFU, no fastboot, no UMS |
| Service mode | Only an event gate inside psm — **not** an independent recovery entry |
| Physical UART | **The only live debug channel** — and `usio_uart@e700070` is `disabled` in the factory DTB |
| **Factory `.upd` scan during early RTOS boot (new)** | **Exists.** VA `0x11D3BE710` (S5M2X V2.7) scans `a:\%s.upd` / `a:\%se.upd`, calls the full-partition executor and zeroes its version threshold; 154/154 instructions are identical to S5M2 V3.7. Trigger: SD card inserted + drive dial in position 6 + AF-ON + Playback + GPIO `0x89==1` |

**⚠️ The boundary:** the channel itself lives inside `compress_pr`. Corrupt `compress_pr` and the channel
disappears with it; power loss while writing `loader1` is equally fatal. **It is a recovery channel for
"Linux / rootfs / program bricks", not for "compress_pr / loader1 bricks".**
→ [docs/249](docs/249-原厂upd紧急刷写通道验证.md)

The original consequence still holds: **the updater itself lives inside `compress_pr`**. If that 16 MiB
component's LZ4 container is damaged — while packing, while writing, or on power loss — the RTOS side only
checks "LZ4 is valid and the output length matches the header". Any failure is a silent `b .` spin: no UI,
no update menu, no serial error. **From the user's point of view, that is a brick.** That is exactly what
the emulator shows when `compress_pr` is deliberately corrupted → [docs/177](docs/177-模拟器剩余验证.md),
[docs/175](docs/175-真机改动变砖风险评估.md)

**Batch 4 built the SD-boot piece — and then found the bug in it.** The 409 B SD-first U-Boot script was
verified end-to-end in a minimal QEMU machine; its first version loaded `KERNEL.BIN` / `DTB.BI` outside
U-Boot's known DRAM, so `fatload` was rejected and the boot silently fell back to NAND. The corrected
addresses (`0x404000000` / `0x40C000000`) boot. It is still **not** a recovery channel: U-Boot sits on the
same critical path as `compress_pr`, and no one has shown that the update UI survives a dead Linux/PSM.
→ [docs/207](docs/207-SD卡启动与恢复通道方案.md), [docs/225](docs/225-U-Boot补丁的独立验证.md), [docs/223](docs/223-刷自制固件完整方案.md)

### 3.6 Features that exist but are not offered: the gate is in the product, not the silicon

- **5.7K ProRes RAW**: the firmware really contains four modes (`5728×3024`, 2769 / 2310 / 2217 / 2215 Mbps)
  plus the RCM path, but **neither the menu nor PTP exposes them** — `0x06000014` has no RAW family,
  `0x0600001A` has no RAW profile.
- **Bandwidth is not the reason**: the image backend is ≈ **10.6 Gbps**, and 5.7K RAW needs 6.23 Gbps (58 %);
  GH7 runs the same mode at 2.8 Gbps.
- The counter-intuitive one: **1939 Mbps is not a ceiling**. In the same ProRes quality table, C4K60 is
  **1944 Mbps**, five higher — 1939 is just "529 Mpix/s × 3.666 bit/px" converted into bits.
- **The 1080p frame-rate wall is not bandwidth either**: 10.6 Gbps would allow 426 fps on paper, while the
  actual 180 fps already consumes **99 %** of the sensor's row throughput; true 1080-line ceiling is 163–177 fps.

→ [docs/184](docs/184-带宽极限调研.md), [docs/188](docs/188-1080p帧率极限.md),
[docs/182](docs/182-真机只读普查.md), [docs/153](docs/153-隐藏功能与未实现功能.md)

### 3.7 Autofocus: PDAF first, DFD only when the aperture gate fails (major correction, 2026-12-03)

Report 194 used to say "DFD is primary, same-frame either/or, DFD first". That is wrong. Reports
**285 / 286** overturn it with instruction-level evidence:

- `0x374450` is **not a DFD test**; it maps **lens position → aperture F-number**. The table is 28 entries
  (`100…2200`) = **F1.0–F22 in 1/3 stops**, indexed by `0xC0C0C0C1` + `umull` + `lsr #0x26` (÷85);
- thresholds are `eep+0x5C26 = 800` (**F8.0**) by default and `eep+0x5C7E = 1800` (**F18.0**) on the special path;
- `0x388100` returns early on **"F-number > threshold" (aperture stopped down)**, not on "DFD available";
  there is **no h/SDM predicate anywhere** in the gate;
- the order is therefore **PDAF first; if the PD area cannot be built, the frame falls back to DFD/contrast**;
  a failure does not switch channels, the next frame re-decides;
- 1080p60 has no PDAF because `h=2` merges the phase pixels in-sensor, not because of the AF layer (`h=1` keeps them).
→ [docs/285](docs/285-S1R2的PDAF优先能否移植.md), [docs/286](docs/286-对焦模式重大更正的独立复核.md),
[docs/194](docs/194-协同对焦判定逻辑.md) (errata header added; original text kept for the record)

"Cooperative" only exists **across frames**: PDAF pushes the lens close, and once AF sequence state 3 is
reached, DFD computes a residual and issues one correction request.

A practical corollary: **PIXEL/PIXEL is not "another resolution" but a 1:1 centre crop**, and it uses the
APS-C family's `h=1` readout — so on the full-frame 1080p60 mode that has no PDAF, switching to
PIXEL/PIXEL **gives you PDAF back**. → [docs/189](docs/189-三种图像区域对比.md)

### 3.8 The SD-card "faster card is slower" behaviour is the camera's own bug

It is not slow reading — it is **full card re-initialisation on the first error**:

- a read/write error does not drop one clock step; it powers the card down, brings it up, and replays
  `CMD0/8/41/2/3/7/9/ACMD51/CMD6/CMD19`;
- initialisation always starts at the highest mode (SDR104) and walks down — **the better the card, the more
  modes it declares, the more failures it collects**;
- a tuning failure does not lower the clock; it pins the sampling phase to 0 and keeps running at high clock;
- the retry ladder **does not reset the current mode**, so the next attempt's first pass still uses the
  previous (too high) clock and the ladder can spin through several full power cycles;
- `pvc_dfs_lock` serialises both slots' re-initialisation — that is the "slow card + two cards = hang".

Practical answer: **a UHS-II card bypasses it** (UHS-II is probed on a separate path).
→ [docs/179](docs/179-SD卡速度协商BUG分析.md), [docs/180](docs/180-SD卡BUG深入分析.md),
[docs/181](docs/181-SD卡为什么会卡.md)

**Batch 4 explains the escape hatch — and its own trap.** Both slots support UHS-II; `sdd.ko` contains the
complete stack (196 `MD_SD*U2_*` functions), and mode 6 bypasses the UHS-I 5→0 ladder. Measured 137 MB/s
is above the 104 MB/s UHS-I ceiling. But one UHS2 transfer error clears bit 6 and silently drops back to
UHS-I. The root cause of the UHS-I bug is only **8 bytes** in `sdd.ko` (`0x31A8`, `0x2DD20`, optional
`0xD3E4`). → [docs/218](docs/218-SD卡UHS-II补齐分析.md), [docs/229](docs/229-SD卡检测逻辑可改性调研.md)

### 3.9 Version archaeology and keys

- **No versions are missing.** S5M2X has 13 public versions (V1.1.2–V2.7.4) and S5M2 has 14 (1.1.5–3.7.4);
  we hold all of them. Panasonic's numbering is not monotonic (1.x → 2.0 → 3.0, two jumps), so the assumed
  "missing V1.2–V1.9" never existed.
- **The two bodies were born together.** S5M2 2.0–3.7 maps one-to-one onto S5M2X 1.1–2.7: same-day builds
  (mostly within 5 minutes), 13/13 identical release dates, and 12/12 identical component-change lists
  between adjacent releases.
- **The key is per model, not per body.** One 128-bit key opens all 14 S5M2 packages and all 556/556
  encrypted components (SHA-256 matching the TOC entry by entry, plus 209 all-zero single-block proofs);
  the same key gets **0 hits** on S5M2X and on nine other models. The correct statement is **"one key per
  model"**; whether a separate per-body key exists inside the camera was not tested.

> Neither key is published. Only the first 8 hex digits of `SHA-256(key)` are kept
> (S5M2X `1948cf9f…`, S5M2 `6a813558`).

→ [docs/191](docs/191-S5M2X固件全版本搜集.md), [docs/192](docs/192-S5M2X全版本固件对比.md),
[docs/198](docs/198-S5M2全版本确认与历代对比.md), [docs/199](docs/199-新密钥测试.md)

### 3.10 The emulator: a zero-risk way to validate patches

The real S5M2X V2.7 firmware boots to the camera's first screen in QEMU in **7/7** combinations. More
useful: enabling the DTB's `disabled` UART makes `finit` hand you a `uid=0` shell on `ttyUSI1`, and that
shell stays alive even when the camera UI is completely dead.

With it, `/dev/exmem` + `devmem3` can write any physical address — so the DFD, SDM and ARRI patches were
written into the **running camera**, read back byte-exact, with the UI pixel-identical to baseline, and
written back to the original bytes afterwards.

It also proves the patched bytes are actually **executed**: after replacing the DFD per-frame service entry
with `mov w0,#0; ret`, the instruction behind it dropped from **84 executions to 0** within four seconds,
and the caller stopped calling it entirely.

**The limits matter too:** the emulator has no lens and no sensor, so AF and imaging behaviour **cannot** be
validated; "it boots" is not "it works".
→ [docs/166](docs/166-s5m2-emulator部署.md), [docs/172](docs/172-S5M2X模拟器握手修复.md),
[docs/173](docs/173-S5M2X模拟器改动验证.md), [docs/185](docs/185-模拟器能力极限.md)

**Batch 4 pushed it past the first screen.** Six `ret` presses plus one `wheel-up` after cold boot take it
from "Please set the time zone" into live view (3/3), and the DFD per-frame service then runs at ~5 Hz.
But AF still does not start: there is no lens model, the camera stays in MF/BODY, and `IAFPTSK` sits
blocked on an IAF mailbox that nobody posts to. The lens itself was then brought up: toggling
`0x0DFFB000` bit 2 and answering `0x2AB → 0x002A` gets `attached=1` and a live viewfinder, but AF remains
gated on lens type/capability.
→ [docs/221](docs/221-模拟器过首屏与AF观测.md), [docs/222](docs/222-镜头模型与AF跑通.md),
[docs/226](docs/226-镜头协议逆向与AF跑通.md), [docs/227](docs/227-AF任务创建条件与喂帧.md)

### 3.11 The rest of the surface is local or dead

`ipcufs` is the only live Linux↔RTOS channel; all 24 `/dev/snrtos*` nodes are `status = "disabled"` in the
product DTS; the `pvc_mass_storage` gadget (PID `0x2834`) never matches the service-mode personality
(`0x2370`). The `0x9108` capability surface is exactly 151 objects, no more.
→ [docs/07](docs/07-ptp-capabilities.md), [docs/10](docs/10-ipc-surface.md), [docs/11](docs/11-service-mode.md)

### 3.12 Batch 4: EL3, SMC, and where the memory actually is

- `0x0820CC2C` is not a function: it is entry `+0x400` (lower-EL AArch64 synchronous exception) of
  `VBAR_EL3 = 0x0820C800`, and its 12th instruction is the only `bl` to the PSCI/SiP dispatcher. Any SMC passes it.
- "Taking a photo produces an SMC" is false. The RTOS has only three `smc` instructions (PSCI
  `CPU_OFF`/`SYSTEM_OFF`/`CPU_ON`); the SMC stream on hardware comes from Linux `sdd.ko` writing the NoC window
  around SD DMA. The 23:40 test proved "that photo did not write the card", not "the entry is wrong".
- Service mode's 32-bit address field cannot reach DRAM at `0x4_0000_0000`; the practical read path is an EL3
  stub plus `0x5C` block reads at 250–333 KB/s. The RTOS's live state is concentrated in a **54.92 MiB** window
  (`PA 0x4_1464EE20–0x4_17D3A5F0`), so 55 MiB is enough for all TCBs, queues and stacks.
- A 32-bit CPU alias to DRAM is ~85% unlikely; `0x0` reads back as loader SRAM. If the probe hits, a full dump is
  20–25 min; if not, a burst stub gives 22–55 min depending on batch size.
- The GPU is a **Vivante GC355-class 2D/OpenVG** core, not Takumi GV380; there is no 3D and Linux has no
  DRM/`/dev/dri`.

→ [docs/210](docs/210-服务模式与易失RAM补丁操作手册.md), [docs/212](docs/212-RTOS观测方案.md),
[docs/224](docs/224-DRAM别名探针与dump准备.md), [docs/228](docs/228-EL3入口与SMC触发方式.md),
[docs/219](docs/219-GPU型号确认.md)

### 3.13 Batch 5: 0x48 reads DRAM, the blind key sweep, and a corrected recovery story

- **`0x48` takes a 64-bit physical address**: bytes `[6:14]` are one little-endian u64 PA, not a page
  number; one transaction returns 4 bytes in ~3.1 ms. On hardware it read `0x08200000` back as
  `0xAA1F03E0` (`mov x0, xzr`). → [docs/240](docs/240-0x48协议语义解析.md),
  [docs/241](docs/241-S1R2如何读1.7MB不挂.md), [docs/242](docs/242-服务模式大块读命令调研.md)
- **16 KiB is enough to find the key**: scanning the `0x4_0F9E6000` window produced 4,093 candidates,
  exactly one hit at `+0xB90` (fingerprint `1948cf9f9517602f`), 58/58 checks passed.
  → [docs/244](docs/244-盲扫找钥匙方法与通用脚本.md), [docs/246](docs/246-从零到破解的完整流程.md)
- **The recovery story has two halves**: no channel can rescue `loader1` / `compress_pr`; a factory
  `.upd` full-partition channel during early RTOS boot (VA `0x11D3BE710`, S5M2X V2.7) can rescue
  Linux / rootfs / `program`; 154/154 instructions match S5M2 and the version threshold is zero.
  The channel itself lives inside `compress_pr`. → [docs/249](docs/249-原厂upd紧急刷写通道验证.md)
- **27 versions did not remove features**: 1,077 components match SHA-256 with 0 FAIL; the only net
  removal is one `420/8-L` quality filter (16 recording modes remain; the format count stays 103→103).
  → [docs/247](docs/247-版本更新中砍掉的功能.md)
- **510 TCBs**: the hardware dump contains 508 application TCBs plus 2 kernel tasks missed by the
  window; the stack area is 18.809 MiB, with 2.02% used at snapshot time (not a peak).
  → [docs/248](docs/248-508个TCB的真机实测数据.md)
- **De-Linux-ification is unrealistic**: 30–60 person-months, more than the maintenance it saves;
  keep Linux and fix U-Boot / drivers instead. → [docs/250](docs/250-去Linux化与重构路线.md)

### 3.14 Batch 6: the DDR training record, the accessibility map, and the EL3 stub post-mortem

- **The DDR training record is `0x65F8` = 26,104 B, not `0x247C` = 9,340 B**: a 0x4BF-entry
  self-describing table at `+0x4000` (8 B each: register index + low/high) maps the anonymous
  0x902 image back to real PHY registers; the save routine ends with `cursor += 0x25F8` and writes
  NAND partition 1 sector 0. → [docs/251](docs/251-DDR训练结果解析与8GiB定论.md)
- **8 GiB physical, 6 GiB addressable**: the teardown confirms 2×4 GB LPDDR4X-4266; the measured
  boundary is `0x5_80000000`, and one 32-bit read past it aborts on the bus; loader1 only trains
  PHY and does not program DRAM-controller rank / capacity / decode.
  → [docs/251](docs/251-DDR训练结果解析与8GiB定论.md)
- **Why 0x48 cannot read above `0x4_80000000`: a TrustZone world boundary**. The 0x48 physical read
  is a Linux user-space mmap (`/dev/exmem`), i.e. the non-secure world, which sees only a 2 GiB
  window; video remains at `0x4_C27E0000`, and RTOS/ISP live in secure EL1. What 236-d needs is a
  readability caveat, not an address fix. → [docs/253](docs/253-DRAM可访问地图重绘.md)
- **The three EL3 stub defects**: the 116 B stub swallows every SMC (the SD DMA window is never
  updated); the 156 B stub uses the SiP arguments as a cache-flush range (2.69e9 iterations,
  matching the observed 4 s / 11 s hangs); the 224 B stub did execute — it wrote the arm magic
  back at the end, so it looked as if it had not. → [docs/230](docs/230-EL3读flash失败根因分析.md),
  [docs/234](docs/234-224B-stub不执行原因分析.md)
- **The flash sits on the RTOS side**: no hot-shoe/flash node in the device tree, no `stb_*` in the
  kernel or rootfs; the report triages external flash faults by recognition / settings / protocol /
  exposure. → [docs/231](docs/231-闪光灯故障分析.md)

### 3.15 Batch 8: 4 KiB to the key, the TrustZone boundary, and the SMU ledger

- **4 KiB / 4 sessions / ≈8 s is enough to recover the key**: the key is at `window+0xB90`
  (2,960 B), so there is no need to read 16 KiB; 16 KiB only adds the 414 B / 115-run
  runtime-vs-static difference. Measured: `blindkey.py fetch` reached 7,004 B in 7 sessions
  (519.1 B/s) before wedging; `d48dump.py` read the full 16 KiB in 19 sessions (512.7 B/s).
  → [docs/244](docs/244-盲扫找钥匙方法与通用脚本.md) (top addendum), [tools/blindkey](tools/blindkey/README.md)
- **`0x4_80000000` is a TrustZone boundary, not the DRAM size**: EL3 wrote three `MILBEAUT`
  records plus 384 KiB of `0xFF` above it, so >2 GiB is writable; the non-secure world (and
  therefore 0x48) sees only a 2 GiB window. → [docs/254](docs/254-安全世界读取方案.md),
  [docs/260](docs/260-8GiB实际占用审计.md)
- **The SMU ledger has 1000 slots, only 119 used**: 1.73 GiB is registered; "4 GiB non-secure /
  2100.52 MiB free" was a ledger view, not readability. → [docs/255](docs/255-SMU内存分配完整解析.md)
- **The emulator was synced to `eeb9469`**: 53 commits / 49 files, 15/15 QTests pass; still no
  8 GiB support. → [docs/256](docs/256-s5m2-emulator更新.md)
- **The factory `.upd` recovery channel returns `0xC201` in QEMU**: the handler can be forced to
  run, but the normal boot path never reaches it and it writes no NAND, so "self-made package
  can be flashed" still has no evidence. → [docs/258](docs/258-恢复通道QEMU验证.md)
- **S1R2 audit**: removed copied 114-word / 36-session / 928-frame parameters; the recipe is now
  190/260 words, one process per session, no USB reset; `blindkey.py selftest` 15/15.
  → [docs/261](docs/261-S1R2影响审计与清理.md)
- **SD-card boot has two layers**: at the U-Boot layer it is practical — patch only the U-Boot
  inside `program`, use an MBR+FAT32 rescue card with the official `kernel.gz`/DTB, and QEMU
  reaches `Starting kernel ...`; no card falls back to NAND. At the Boot ROM layer it is still
  unusable: loader1 only reads NAND and has no SD header fields, and the retail MDR is NAND.
  → [docs/262](docs/262-SD卡启动系统深挖.md)

### 3.16 Batch 9: the 450 MiB low-memory ledger, and the af-research focus series

- **The 450 MiB "unattributed" memory is not hidden memory — it is an address-space complement**:
  the low region `0x4_00000000–0x4_2D0E0000` is 720.875 MiB; seven known owners account for
  325.0237 MiB and six holes for 395.8513 MiB. After 308 hardware `0x48` point reads, real data is
  **≈67.693 MiB (15.0%)**, `0xFA` fill is 9 MiB (2.0%), and ≈374 MiB (83%) is zeros / `0xFF` /
  single-offset pseudo-values / alignment / reserved. → [docs/265](docs/265-低区450MiB未归因内存真相.md)
- **The SMU pool starts at `0x4_2D0E0000` and never enters the low region**: the lowest non-secure
  allocation is exactly at the pool start; zero allocations below it. → [docs/265](docs/265-低区450MiB未归因内存真相.md)
- **`0x4_2` is readable**: `0x4_20000000` returned `0x40F1FBE7` (float 7.562), so report 253's
  "secure world" label was wrong; the real wall is `0x4_80000000`. → [docs/265](docs/265-低区450MiB未归因内存真相.md)
- **1080p60 full-frame has no PDAF because of horizontal merging, not silicon**: mode 18
  (3042×1718, h=2, v=2) adds the left/right half-pixels away; the same sensor already has mode 23
  (6084×1352, h=1, v=3, 60p) with field-identical timing (HD=616 / VD=2600).
  → [docs/af-research/003](docs/af-research/003-四个为什么.md)
- **13×5 is not a 12:1 downsample of the 779 PD points**: `0x3915B0` is a pure geometric leaf
  function (box → rectangle), and S1R2 has an instruction-for-instruction identical copy.
  → [docs/af-research/003](docs/af-research/003-四个为什么.md)
- **The two 4-byte patches are not "PDAF-first"**: they make the PD area get built even when DFD is
  available; `0x374450` itself is not bypassed. → [docs/af-research/003](docs/af-research/003-四个为什么.md)
- **Nikon Z6 3.80**: the eg module is loaded at `0x10000000 + offset`; the dec container is
  `0x20 sig + 0x20 spaces + 0x40 dir + 4×32 B entries + 0xD0 payload`; the task manifest has 277
  entries of 28 B; ex1620 is not the task creator and the PDAF/CONTAF/AFLENS entries remain unfound.
  → [docs/af-research/004](docs/af-research/004-尼康对焦运作逻辑.md),
  [004b](docs/af-research/004b-尼康AF任务入口.md)

### 3.17 Batch 10: the aperture gate, the SD-boot master report, and no software recovery for `compress_pr`

- **Major AF correction (194 overturned)**: `0x374450` is an aperture/F-number gate, not a DFD gate; the
  order is **PDAF first, fall back to DFD when the gate fails**. No h/SDM predicate in the gate;
  1080p60 lost PDAF because of `h=2`.
  → [docs/285](docs/285-S1R2的PDAF优先能否移植.md), [docs/286](docs/286-对焦模式重大更正的独立复核.md)
- **All five h=1 patches verified in QEMU**: SDM14 struct, TG record, eSM42→SDM14 (through the real
  selector `0x83CCF0`), and two per-mode constants. That verification report itself carries non-target-model
  values and stays local.
- **Ten AF parameters matched 10/10 on hardware**: the camera takes the default F8 branch
  (`cam+0x14F8=0x101` / `cam+0xBA4=0x400C`).
- **eep write is prepared but not performed**: patch and rollback list ready; preconditions in
  [docs/282](docs/282-compress_pr变砖的恢复方案.md).
- **Three SD-boot paths**: A patch U-Boot (actionable, 264 B diff for min2), B stub loader1 (external study,
  no ROM dump), C stubby (compiles, but ARMv7 cannot reach the high DRAM window — needs an AArch64
  trampoline + DDR init + signature). → [docs/268](docs/268-SD启动与救砖总报告.md),
  [docs/269](docs/269-stubby移植SC2006B.md)
- **A broken `compress_pr` cannot be recovered in software**: RTOS spins at the LZ4 check (`b .`), so the
  service mode / updater / USB never come up. Only the loader1-stage factory `.upd` full-partition channel
  can rescue Linux / rootfs / `program` bricks. → [docs/282](docs/282-compress_pr变砖的恢复方案.md)
- **CineD quote corrected**: CineD never tested the S5M2/S5M2X; the wording was personal taste, not a proof.
  → [docs/275](docs/275-CineD的V-Log降噪证据溯源.md), [docs/274](docs/274-S1M2与G9M2的色彩管线对比.md)

### 3.18 Batch 11: the file-based debug console, the left-half viewfinder, RTOS injection, and four bottom-layer maps

- **HJ Shell has 185 commands, not 35**: 15 built-ins (table at file `0x1D61940`) + 170 externally registered
  commands (table VA `0x11FD25D18`, count `0xAA`), including arbitrary memory/register read-write, VOU/plane/
  AVIO debugging, EEPROM writes and file `wr/rd` — a complete debugger that only lacks a console backend.
  → [docs/372](docs/372-HJShell能力全图与文件式调试台方案.md)
- **The file-based console works on hardware**: a 212 B / 4-descriptor DRAM patch makes the shell execute
  `AUTO.TXT` from the SD card at boot; both `wr` lines wrote `TEST.BIN` / `DESCB.BIN` and their bytes match
  live memory. The hook sits in shell init, so the UI hangs at "Please wait" and a battery pull is the
  rollback; the next version moves the trigger after live view starts. This is the first usable **DRAM-only
  code-execution** mode. → [docs/373](docs/373-真机文件式调试台首跑成功.md)
- **The left half is the display end showing a 3042-wide source rectangle 1:1**: `VdOut[18]` is 3042×1718,
  and rewriting it to 6084×1138 changes nothing — the display does not read the VdOut/plan/desc chain. The
  vout register table has 13 physical segments, but `wr` / `0x5C` MMIO reads all fail, so an **EL3 read stub**
  is required. → [docs/375](docs/375-取景左半机制收敛与VOU寄存器地址.md),
  [docs/376](docs/376-ConsoleTee补丁定案与读桩状态.md)
- **Console tee is finalised**: `vout` printing is dropped by two printf gates (enable byte 0, global pointer
  0), so the ring stays zero; three patches (write-entry branch, forced printf object, `JTUO` buffer in the
  ring) plus an EL3 write stub recover the text without touching flash.
- **The RTOS is a library-style T-Kernel and the boot chain does not verify signatures**: 510 TCBs, 54.92 MiB
  BSS/heap, all business tasks in `compress_pr` (416 entries) + postboot (92 entries). Three injection paths:
  one-shot SD loader, shell auto-script, persistent postboot; app / `program #0` bricks are unrecoverable.
  → [docs/377](docs/377-RTOS底层机制与软件注入.md)
- **Colour science at the bottom**: the whole R2Y `0x16300000` register chain; eep offsets of every 13-version
  frozen block; CC2's nine matrices (V-Log `540 −39 11 / −20 591 −59 / 32 −306 786`), gamma's 49 nodes, the
  TDL 17³ LUT; five lowest-level knobs; **ims 181 registers and SDM are not colour surfaces**.
  → [docs/378](docs/378-色彩科学最低层参数.md)
- **AF / metering / AI at the bottom**: a hard-wired 41×19 PD grid, the `0x374450` aperture gate (default F8,
  special F18), the `0x388100` qualification chain and 16-slot frame ring; metering via CE_STAT_AEAWB +
  RTOS decision; AI only selects the region (320×256 → 7×VPMN → 13×5). **PD sets focus, AE sets exposure,
  AI only sets where to look.** → [docs/379](docs/379-对焦测光AI最底层逻辑.md)
- **Two corrections along the way**: the README's earlier "ThreadX RTOS" is **T-Kernel 1.00.01** (377 gives
  510 TCBs, TCB stride `0x150`, `tk_cre_tsk`), and 140's "35 shell commands" is **185**.

---

## 4. Two write primitives

| | **Primitive A — update container** | **Primitive B — config import** |
|---|---|---|
| Mechanism | a UPD package with a `flags = 2` record whose `logical` address is redirected | `0x9422 [0x080000A2]` + the 8,969,677-byte CAMSET blob |
| Preconditions | service mode → `ROM BACKUP → SDALL→DSC(FORCE)` sets policy `1` | a normal USB tether session (`0x1002` + `0x9102`) |
| Writes to | **any flash address you name** | **the settings partition only**, at offsets the camera chooses |
| Integrity gate | per-component SHA-256, container CRC32, ECDSA (skipped by policy `1`) | **one additive checksum byte** |
| Granularity in the verified test | a 128 KiB component region | one byte |
| Reversible | only where the camera exports a text backup | **yes** — re-import a saved export |
| Verified | 64 KiB → 100 % `0xFF`; restore = 0-byte diff | photostyle, ISO and five `0x9403`-refused settings applied and confirmed; restore = 0-byte diff |
| API restrictions | n/a — it does not go through the API | **bypassed** — `0x9403` returns `0x201D`, the import returns `0x2001` |
| Coverage | n/a | **the blob's fields only** — AF mode and drive mode diff 0 bytes |
| Risk | **brick** if the target is on the boot path | settings corruption only |
| Detail | [03](docs/03-arbitrary-flash-write.md), [183](docs/183-我们的跳过验签方法.md) | [17](docs/17-config-export-import.md), [21](docs/21-config-write-bypass.md) |

A is a general-purpose writer behind a high barrier. B is a low-barrier writer confined to one partition —
it cannot name an address, cannot touch `eep_fix`/`program`, and cannot read flash. Neither primitive reads
back the existing contents of flash or RAM.

But B has one property A cannot match: **its reach is not the API's reach.** The settings write command
`0x9403` refuses a group of fields with `0x201D` — `videoformat`, AF mode, drive mode, shutter, aperture,
exposure range, WB colour temperature — and the config importer has no such check. **The policy lives in the
command handler, not in the settings store.**

| Field | Offset | Encoding | Application evidence |
|---|---|---|---|
| `videoformat` | `0x000A06` | format family + 3 | PTP read-back: `0x9408` → `3` |
| WB colour temperature | `0x00D98E` | `u16` LE, Kelvin | **screen** → 5,000 K |
| aperture | `0x00DA83` | `2·log2(N)` — f/8 → 6, f/11 → 7 | **screen** → f/8 |
| shutter speed | `0x00DAA6` | `256 × Tv` — 1/125 → `0x0700`, 1/100 → `0x06AB` | **screen** → 1/100 |
| shutter mode (speed / angle) | `0x002CBA` | `u8`: 0 = speed, 1 = angle | **screen** → unit switched to speed |

Two more are **not in the blob at all**: AF mode (`0x02000071`) and drive mode (`0x02000081`) produce a
0-byte diff when changed in the menu. The config partition is a *subset* of the camera's settings.
→ [docs/21](docs/21-config-write-bypass.md)

### 4.1 Remaining directions

One piece is missing, and every live path ends at it — **a read primitive**.

| # | Direction | Why it is still open | Detail |
|---|---|---|---|
| 1 | **Direct I/O trigger** | the only known route to arbitrary physical read; blocked by the camera's format-first USB admission | [05](docs/05-direct-io-backdoor.md) |
| 2 | **`ptpip` 15740 pre-auth overflow** | single packet, `packet_length − 0x1C` into a 220-byte BSS buffer | [19 §4](docs/19-s5-userspace-reverse.md) |
| 3 | **Finish the settings map** | the bypass works and five fields are proven; exposure range is unmapped | [21 §8](docs/21-config-write-bypass.md) |
| 4 | **Blind `program` tail write** | needs a verified dump first — and there is **no recovery channel** (§3.5) | [175](docs/175-真机改动变砖风险评估.md) |
| 5 | **The 78 untested opcodes** | `0x9423`, `0x9607`, `0x9902`–`0x9904`, `0x9922`–`0x9924` | [15 §7](docs/15-ptp-opcode-map.md) |

---

## 5. What we tried and ruled out

| Direction | What we expected | What happened |
|---|---|---|
| SD-card exFAT | a 7.6 KB kernel stack write on card insert | the camera parses the card in ThreadX; the Linux driver never runs |
| USB-stick exFAT | the same parser via the USB host path | the camera refuses a pre-authored filesystem and formats first |
| Wi-Fi `cam.cgi` | a crash in a hand-written HTTP server | 1,560 malformed requests: zero 5xx, zero `err_*`, zero timeouts |
| LDB journal `index` | a 23-bit index used as a write offset | replay works, but the index is bounded |
| Linux↔RTOS IPC | a kernel primitive from PTP / USB / Wi-Fi / SD | real bugs, all behind disabled nodes or local-only paths |
| Service mode / `pvc_mass_storage` | host SCSI → arbitrary DMA | 3-endpoint SuperSpeed composite, not the 2-endpoint gadget |
| `facteth` factory service | open on retail | `err_param`; ports 5325/5326/5327 never open |
| `X-LIGHTTPD-send-file` traversal | arbitrary file read | the chain is real but the path is a model constant; `type` is exact-match |
| Six app-side opcodes over USB | a hidden write surface | `0x9105/06/09/0A/9114/9115` all return `0x2005` — BLE/Wi-Fi only |
| `0x9415` as a settings write | a second write entry | `0x201D`; `0x9403` remains the only working PTP settings write |
| AF mode / drive mode via config import | reachable once the offset was found | a **0-byte** blob diff — they are not in the settings partition |

Every direction had a genuine bug or a genuine code path; every one failed on **reachability**. The distance
between "a vulnerability exists" and "a vulnerability is reachable" was measured in operating systems,
admission policies, transports and device-tree `status` strings — not in exploit mitigations.
→ [docs/13](docs/13-negative-results.md)

---

## 6. How this compares to public work

| Camera | Platform | Public state | Relation to this work |
|---|---|---|---|
| **DC-S5M2X** | MC8223X | **Nothing.** No decryption, no custom firmware, no tooling. | This repo is, to our knowledge, the first public material. |
| **DC-S5** | MC801 | **Luminol** custom-firmware framework; AES key public, `program` fully decrypted. | Far ahead of us — but a different SoC and codebase. Techniques transfer; binaries do not. |
| **DC-S5M2** | MC8223 | Only the **LumX** project (partial analysis). No key. | **We confirmed its model key and opened all 14 packages** ([199](docs/199-新密钥测试.md)). |
| **DC-S1M2** | MC8243 | Two public research repositories. No AES key. | We reproduced the `0x9421` flow and went past it with the `0x9422` import. Their FunctionFS findings do not all apply to S5M2X. |
| **DC-GH2** | — | `ptool`: pure software patch. | Ancient, weak-protection generation. Not comparable. |

**Why MC8xxx is harder than the S5:** on the S5 the five-round AES key sits in plaintext inside `program`;
on MC8xxx the key is *not* in the firmware, so all MC8xxx projects stall at "cannot decrypt `program`".
The S5M2X-specific advantage is that we do not need the key at all — the write path bypasses it.

**On the private work in this generation:** there is one in-depth, unpublished study of the same body. It is
not part of this repository. We cite conclusions only, never text. Reports 187 / 196 / 201 exist precisely to
check its conclusions against our own bytes — and 201 retracts two of *our own* earlier misreadings
("one key per body" and "40/32 identical components" were our wording, not its findings).

---

## 7. Repository layout

```
.
├── README.md                 this file
├── README.zh-CN.md           Chinese translation
├── LICENSE                   MIT for code, CC BY-NC 4.0 for documentation
├── docs/
│   ├── README.md             Chinese series index (eleven batches, 163 reports)
│   ├── INDEX.md              classified index: one-liners, key findings, sizes, evidence, status
│   ├── UPDATE-CHECKLIST.md   the five steps every new report must go through
│   ├── 01..21-*.md           21 English technical documents (container, layout, kernel, PTP, IPC, …)
│   ├── 127..173-*.md         batches 1–2 (44 Chinese reports)
│   ├── 174..201-*.md         batch 3 (27 Chinese reports)
│   ├── 202..229-*.md         batch 4 (23 Chinese reports)
│   ├── 235..250-*.md         batch 5 (30 Chinese reports)
│   ├── 230/231/234/251..253  batch 6 (6 Chinese reports)
│   ├── 254..262-*.md         batch 8 (9 Chinese reports; 244 updated)
│   ├── 265-*.md              batch 9 (low-memory ledger; real data ≈68 MiB of 450 MiB)
│   ├── 268..286-*.md         batch 10 (11 Chinese reports)
│   ├── 372..379-*.md         batch 11 (7 Chinese reports; 374 stays local)
│   └── af-research/          batch 9 focus sub-series (000–004b) + text evidence + read-only tools
├── images/
│   ├── 166-s5m2-emulator-lcd.png     emulator first boot (960×640)
│   ├── 181-SD卡为什么会卡.svg/.png    the SD-card "faster is slower" one-pager
│   ├── 198-fig1-timeline.svg/.png    S5M2 14 versions vs S5M2X 13 versions timeline
│   ├── 202-fig1-cnr-v11-v20.png      V-Log CNR V1.1 vs V2.0
│   ├── 218-SD卡UHS-II.svg/.png       UHS-II hardware, paths and speed table
│   ├── 219-gpu-with/without.png      emulator UI with and without the GPU model
│   ├── 256-stock-loader1-menu.png    factory Loader1 cold boot into the camera menu
│   └── sd-card-explained-preview.png explainer preview
├── visual/
│   ├── pdaf-explained.html           corrected single-page PDAF / AF explainer (Chinese)
│   ├── memory-8g-explained.html      15-act 8 GiB / low-memory ledger explainer (Chinese)
│   ├── ai-af-dataflow.html           AI-AF data-flow diagram (Chinese)
│   ├── vlog-cnr-explained.html       9-act V-Log chroma-NR explainer (Chinese)
│   ├── sd-card-explained.html        11-act SD-card / UHS-II explainer (Chinese)
│   ├── system-explained.html         12-act system walkthrough (Chinese)
│   └── s1r2-vs-s5m2x.html            11-act S1R2 vs S5M2X comparison (Chinese)
├── tools/
│   ├── updfmt/    parse / verify / repack UPD containers
│   ├── ptp/       minimal PTP client + capability decoder
│   ├── exfat/     malicious-exFAT generator and offline verifier
│   ├── pico/      RP2040 mass-storage emulator, UF2 converter
│   ├── blindkey/  4 KiB fast sweep / 16 KiB full window (offline replay + on-device fetch)
│   ├── rtosdump/  0x48 64-bit-address dumper
│   └── ddrtrain/  DDR training / PHY-register dump

└── data/          small synthetic samples (headers, record layouts)
```

---

## 8. Reproducing this

Risk is cumulative. **Do not skip a tier.** There is still no recovery channel for `loader1` /
`compress_pr` — corrupting them bricks the camera. Linux / rootfs / `program` bricks can be rescued by
the factory `.upd` early-boot channel described in §3.5.

| Tier | What | Risk | Reversible |
|---|---|---|---|
| **0** | Parse an official update package you downloaded yourself. `tools/updfmt/upd.py info/list/verify`. | none (offline) | n/a |
| **1** | Read-only USB: enumerate PTP, dump capabilities (`tools/ptp`), read Wi-Fi menus. | none | n/a |
| **2** | Reversible settings: `ROM BACKUP → DSC→SD` (export only). | low | yes |
| **3** | Config export → edit one byte → fix the checksum → `0x9422` import. **Export the 8,969,677-byte baseline first**, twice. | low | yes, with a baseline |
| **4** | Write the policy byte: edit `S5M2XF.TXT` (`Hc00`, 14th value → `0001`), then `SDALL→DSC(FORCE)`. | medium | yes, if you kept the originals |
| **5** | Custom package installation with a redirected `logical` field. **Back up the target region first and confirm it is not on the boot path.** | **high** | yes *if* the region is not on the boot path |
| **6** | Anything touching `program` / loaders / bootloader / `compress_pr`. | **brick** | **no** |

**Want to validate a patch without the risk?** Use the emulator path
([docs/185](docs/185-模拟器能力极限.md)): patch the running guest through `/dev/exmem`, read it back, write
the original bytes back. Flash is never touched.

**Before any Tier ≥ 4 step:** export all five EEPROM regions, store them twice, and make a full-card image.

---

## 9. Changelog

The rule in this repository is: **reports, index and README are updated in the same commit.** The procedure
lives in [docs/UPDATE-CHECKLIST.md](docs/UPDATE-CHECKLIST.md).

| Date | Added | Notes | Commit |
|---|---|---|---|
| 2026-11-30 | Initial release | 21 English documents, tooling, both write primitives | `4ffaf38` |
| 2026-12-01 | 127–158 (30) | firmware white-box, AF root cause, colour-pipeline diff, hidden features | `896b4cc` |
| 2026-12-02 | 160–173 (14) | emulator on real firmware, NBG/Acuity toolchain, DFD-off patch, user manual | `d835c41` |
| 2026-12-02 | 174–201 (27) | **image-quality case closed** (V-Log CNR 148→1023), **no recovery channel**, **S5M2 key confirmed**, ≈10.6 Gbps backend, runtime memory patching, DFD/PDAF arbitration, SD-card bug | `a2d67b1` |
| 2026-12-02 | 202–229 (23) | emulator past first screen, lens handshake, **U-Boot SD-boot patch verified and fixed**, **EL3/SMC entry**, 32-bit DRAM alias, EEPROM backup (`policy=1`), 8-byte SD-driver fix, public-work survey | `1fe1b5c` |
| 2026-12-03 | 235–250 (30) | **0x48 64-bit read**, **blind key sweep closed**, **recovery story corrected** (factory `.upd` rescues Linux/rootfs/program), 27-version feature archaeology (0 removals), 510 TCBs, de-Linux-ification study, 12-part system framework | `0caf738` |
| 2026-12-03 | 230 / 231 / 234 / 251–253 (6) | **DDR training record `0x65F8`** (8 GiB physical / 6 GiB address space), **0x48 non-secure 2 GiB window** and redrawn map, three EL3 stub defects, flash-fault triage, batch-5 archive note (public edition) | `1f612e5` |
| 2026-12-03 | 244 update + 254–261 (8) | **4 KiB / 4 sessions / ≈8 s key recovery**, **TrustZone boundary**, 1000-slot SMU ledger, 8 GiB usage audit, emulator `eeb9469`, recovery-channel QEMU (`0xC201`), blindkey hardware run, S1R2 audit; `tools/blindkey` 1.1.0 | `eceea4f` |
| 2026-12-03 | 262 (follow-up) | **SD-card boot deep dive**: loader1 reads NAND only and has no SD header fields; the U-Boot layer can boot from an MBR+FAT32 card with the stock `kernel.gz`/DTB; the Boot ROM SD path is still unproven | `a7ef722` |
| 2026-12-03 | 265 + af-research 000–004b (7) + 2 explainers | **450 MiB "unattributed" memory = address-space complement** (≈68 MiB real data, 308 hardware reads); **mode 18 vs 23** (horizontal merge kills PDAF); **13×5 is a geometric selector, not a downsample**; two patches = "build PD area when DFD is available"; **Nikon Z6 base `0x10000000` and module layout**; `pdaf-explained.html` 18 acts, new `memory-8g-explained.html` 15 acts | `15b11e5` |
| 2026-12-03 | 268–286 (11) + 190 / 194 updates | **major AF correction** (`0x374450` is an aperture/F-number gate; PDAF first, DFD on gate failure); **all five h=1 patches verified in QEMU**; ten AF parameters matched 10/10 on hardware (default F8 branch); **no software recovery for a broken `compress_pr`**; three SD-boot paths and rescue matrix; CineD quote traced (never tested S5M2); S1M2/G9M2 colour pipeline; the 180-shot burst limit | `90b331a` |
| 2026-12-04 | 372–379 (7; 374 stays local) | **HJ Shell 185 commands + file-based debug console on hardware** (212 B DRAM patch, `wr` dumps land, battery pull reverts); **left-half viewfinder** narrows to the display path (changing `VdOut[18]` does nothing; an EL3 read stub is needed) and the 13-segment VOU table; console-tee patch finalised; **library-style T-Kernel + three injection paths**; **bottom layer of colour / AF / metering / AI** (41×19 PD, F8/F18 gate, CC2's nine matrices, AI 13×5) | `3f85c74f65c1d11085d5d2af710acfa71db04ad5` |
| 2026-12-06 | PDAF correction (no new reports) | **Archived the 11/18-act PDAF animation** and replaced `pdaf-explained.html` with a corrected single-page edition; added errata headers to 134/158 (the `DFD-first` claim was overturned by 284/285/286 — real structure is **PDAF first, DFD on aperture-gate/coverage failure**; `0x374450` is an aperture gate, not a DFD test). README/INDEX/zh-CN synced. | `b225ce6` |

---

## 10. What is deliberately not here

* **No firmware binaries.** No `.bin` update packages, no decrypted components, no `program`, no kernel `zImage`.
* **No Sony / Nikon firmware content.** The af-research reports cite public download links, file offsets,
  function names and in-firmware strings only; no firmware bytes, no XOR/AES keys, no decrypted images.
  The derived files under the local `work/sonynikon/` directory are not published.
* **No key material.** Both model keys appear only as the first 8 hex digits of `SHA-256(key)`
  (`1948cf9f…` / `6a813558`).
* **No data extracted from a camera.** No LDB contents, no serial numbers, no EEPROM dumps, no Wi-Fi
  credentials, **no config-blob contents**. The samples in `data/` are synthetic and labelled as such.
* **No third-party unpublished material.** Three reports (126 / 129 / 157) are withheld because they analyse
  another researcher's private repository; passages in batch 3 that touch the same work are **paraphrased**,
  with no repository name, internal path, filename or quoted line.
* **No material on non-target bodies.** Sibling-model research stays out of the public tree; reports
  213 / 216 / 208 are trimmed accordingly, and batch-3 report 186 has been withdrawn. Batch-6 reports
  232 and 233 also stay local.
* **No server credentials.** Public IPs, SSH accounts and passwords are replaced with
  `<emulator-host>` / `<user>` / `[REDACTED]`; only RFC1918 lab addresses remain where needed.
* **No turnkey exploitation.** The exFAT generator produces a *verification image* for a camera you own.
* **No instructions for attacking a device you do not own.**

---

## 11. Disclosure and ethics

* This project is **owner-performed research** on personally owned hardware. No device was accessed remotely,
  no third-party data was involved.
* Where a finding corresponds to a known upstream issue, we say so and link the upstream fix:
  * **CVE-2023-4273** (exFAT filename length): fixed upstream in 6.6 by
    [`d42334578eba`](https://github.com/torvalds/linux/commit/d42334578eba1390859012ebb91e1e556d51db49).
    The S5M2X is affected because it vendors **staging 1.3.0**, which was deleted from mainline in 5.7.
  * **CVE-2022-49560**, **CVE-2024-53147**, **CVE-2026-64296**, **CVE-2026-93828**: the same
    "no backports because the driver is gone" argument; mapped in [docs/06 §4](docs/06-exfat-vulnerability.md).
  * The `CONFIG_USB_MILBEAUT_DIRECT_IO` code is **vendor code** shipped in Panasonic's GPL drop.
    The mitigation is to turn the Kconfig symbol off.
* The **config import path** (`0x9422`) is an undocumented **persistent write path with a 1-byte additive
  checksum and no signature**, carrying a write-policy bypass. Remediation: sign or MAC the config blob and
  apply the same per-field write policy on import that `0x9403` applies on the command path.
* If you are a vendor reading this and want a coordinated note, open an issue.

---

## 12. Contributing

Corrections with a source reference are very welcome — especially:

* **a fast read primitive / bulk-dump path** — `0x48` gives 4 bytes per transaction; anything faster is worth more than a new finding;
* **a recovery channel** — if you know any way to revive a corrupt `compress_pr`, that is worth more than any new finding;
* the exact `ffsReadDir()` stack frame layout for the exFAT overflow,
* whether the production DTS enables any `snrtos*` node,
* the S5M2X `psm` / `cam.fcgi` / `ptpip` binaries,
* the remaining offset map for fields `0x9403` refuses,
* **negative results** — a direction you tested and closed, with the exact steps and data
  ([docs/13](docs/13-negative-results.md) is the format).

Please keep the evidence tags. An untagged claim will be treated as `[inferred]`.

---

## 13. License

Code: **MIT**. Documentation: **CC BY-NC 4.0** (non-commercial, attribution).
See [LICENSE](LICENSE). Research use only; no warranty; you can brick your camera.
