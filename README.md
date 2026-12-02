# LUMIX DC-S5M2X Research

Reverse engineering notes, format documentation and tooling for the **Panasonic LUMIX DC-S5M2X**
(platform code **MC8223X**, also sold as **S5IIX**; Milbeaut **SC2006A/B** / pvc04v, 4× Cortex-A53,
Linux 4.19.124 + ThreadX RTOS), firmware **V2.7**.

[中文版说明](README.zh-CN.md)

> **Chinese research series — four batches, 93 reports.** Full index: [docs/README.md](docs/README.md)
> and [docs/INDEX.md](docs/INDEX.md).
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
> Four interactive explainers live in [visual/](visual/), eleven figures in [images/](images/).

---

## 1. What this project is

This repository documents an **independent, owner-performed** teardown of the S5M2X firmware and its
attack surface: how the update container is built, how the flash is laid out, what the vendor's GPL
kernel source actually contains, and which interfaces are reachable from a PC, a memory card or a USB
device.

It ends at **two independent write primitives** — arbitrary plaintext to arbitrary flash addresses
through the update container, and a settings-partition write through the camera's own config import,
both verified on hardware — and stops short of code execution on the device. The second one turned out
to be a **write-policy bypass**: it changes settings that the camera's own `0x9403` write command refuses.

There is also a purely **offline + emulator** branch: the real S5M2X firmware boots to the camera's
first screen in QEMU, and inside the running guest we get a `uid=0` shell — which gives us, for the first
time, a zero-risk way to *validate a patch* (see [§3.10](#310-the-emulator-a-zero-risk-way-to-validate-patches)).

Nothing here is a "jailbreak" for someone else's camera. Every procedure was performed on the authors'
own body, most of it is read-only or fully reversible, and the destructive steps are explicitly marked.

**Current state: L1 + L4 of L5.**

```
L0  download + unpack firmware                      ✅
L1  write arbitrary flash (any address, plaintext)  ✅  ← we are here
L2  execute custom code (on the device)             ❌
L3  read arbitrary memory (read primitive)          ❌
L4  fully decrypt the firmware                      ✅  offline; keys withheld (docs/127, docs/199)
```

> **The core conclusion:** *"We now have two independent persistent flash write primitives. What we still
> lack is a read primitive — that is the single missing piece."* In the MC8xxx generation the bottleneck is
> not *"can we write"* but *"what do we write"*: we can place plaintext at any flash address, and we can
> rewrite the settings partition, but we cannot read the existing contents, so read-modify-write is still
> impossible.

---

## 2. Where the project stands

| Dimension | State | Numbers |
|---|---|---|
| Unpack + decrypt | ✅ all 58 components | V2.7: 58 components; **13** S5M2X versions + **14** S5M2 versions = **27 official packages** |
| White-box coverage | ✅ every image | RTOS / U-Boot / Linux kernel / two rootfs / application / NPU models |
| Version comparison | ✅ byte-exact | S5M2X 13 × S5M2 14; core NR and LUT pipelines show **0 differences** |
| Write primitives | ✅ two | arbitrary flash address (policy-gated) + settings partition (no gate) |
| Read primitive | ❌ | every remaining path ends here |
| Code execution on device | ❌ | runtime patching works in the emulator, not on hardware |
| Emulator | ✅ past first screen | real S5M2X firmware 7/7 boots; 3/3 past the time-zone screen into live view; `uid=0` shell over UART `0xE700070` |
| Recovery channel | ❌ **none** | no UPD combo, no bootloader USB download; a corrected U-Boot SD-boot patch exists but is not a recovery channel |
| Service mode / EL3 | ✅ verified | `0x9B`/`0x9C`/`0x5C` RAM access; EL3 stub entry `0x0820CC2C`; 55 MiB RTOS-state window mapped |
| Reports | ✅ 93 public | numbered 126–229 (1–125 are earlier internal records, not published) |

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

### 3.5 There is no recovery channel

| Channel you might assume | Reality |
|---|---|
| UPD key combo / boot-time button | **None.** U-Boot runs `bootdelay = -2`, `bootcmd` is a fixed string with no branches; `fastboot` / `dfu` / `button` / `gpio` / `recovery` match zero strings |
| Bootloader-level USB download | **None.** No DFU, no fastboot, no UMS |
| Service mode | Only an event gate inside psm — **not** an independent recovery entry |
| Physical UART | **The only live channel** — and `usio_uart@e700070` is `disabled` in the factory DTB |

The consequence is blunt: **the updater itself lives inside `compress_pr`**. If that 16 MiB component's LZ4
container is damaged — while packing, while writing, or on power loss — the RTOS side only checks "LZ4 is
valid and the output length matches the header". Any failure is a silent `b .` spin: no UI, no update menu,
no serial error. **From the user's point of view, that is a brick.**

That is exactly what the emulator shows when `compress_pr` is deliberately corrupted: RTOS spins on one
instruction, the Linux kernel still comes up, and user space stalls waiting for RTOS — no camera process
ever starts. → [docs/177](docs/177-模拟器剩余验证.md), [docs/175](docs/175-真机改动变砖风险评估.md)

**Batch 4 built the missing piece — and then found the bug in it.** The 409 B SD-first U-Boot script was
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

### 3.7 Autofocus: not a fused decision, a same-frame either/or

The common belief is that DFD and PDAF run together and are weighted. The disassembly says otherwise:

- `0x374450` first decides whether **DFD is usable** (lens position, distance window, mode flags, DFD state);
- if usable → `0x388100` returns early and **not a single byte of the PD area is written**; the frame goes to DFD;
- if not → the PD area is built and the frame goes to PDAF;
- **a failure does not switch channels** — it sets an error bit or parks in "not ready", and the next frame decides again.

"Cooperative" only exists **across frames**: PDAF pushes the lens close, and once AF sequence state 3 is
reached, DFD computes a residual and issues one correction request.
→ [docs/194](docs/194-协同对焦判定逻辑.md), [docs/133](docs/133-追焦失败根因分析.md)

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
│   ├── README.md             Chinese series index (four batches, 93 reports)
│   ├── INDEX.md              classified index: one-liners, key findings, sizes, evidence, status
│   ├── UPDATE-CHECKLIST.md   the five steps every new report must go through
│   ├── 01..21-*.md           21 English technical documents (container, layout, kernel, PTP, IPC, …)
│   ├── 127..173-*.md         batches 1–2 (44 Chinese reports)
│   ├── 174..201-*.md         batch 3 (27 Chinese reports)
│   └── 202..229-*.md         batch 4 (23 Chinese reports)
├── images/
│   ├── 166-s5m2-emulator-lcd.png     emulator first boot (960×640)
│   ├── 181-SD卡为什么会卡.svg/.png    the SD-card "faster is slower" one-pager
│   ├── 198-fig1-timeline.svg/.png    S5M2 14 versions vs S5M2X 13 versions timeline
│   ├── 202-fig1-cnr-v11-v20.png      V-Log CNR V1.1 vs V2.0
│   ├── 218-SD卡UHS-II.svg/.png       UHS-II hardware, paths and speed table
│   ├── 219-gpu-with/without.png      emulator UI with and without the GPU model
│   └── sd-card-explained-preview.png explainer preview
├── visual/
│   ├── pdaf-explained.html           11-act PDAF explainer (Chinese)
│   ├── ai-af-dataflow.html           AI-AF data-flow diagram (Chinese)
│   ├── vlog-cnr-explained.html       9-act V-Log chroma-NR explainer (Chinese)
│   └── sd-card-explained.html        11-act SD-card / UHS-II explainer (Chinese)
├── tools/
│   ├── updfmt/    parse / verify / repack UPD containers
│   ├── ptp/       minimal PTP client + capability decoder
│   ├── exfat/     malicious-exFAT generator and offline verifier
│   └── pico/      RP2040 mass-storage emulator, UF2 converter
└── data/          small synthetic samples (headers, record layouts)
```

---

## 8. Reproducing this

Risk is cumulative. **Do not skip a tier.** The camera has no known recovery channel: a corrupt bootloader,
`program` entry point or `compress_pr` bricks it (see [§3.5](#35-there-is-no-recovery-channel)).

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
| 2026-12-02 | 202–229 (23) | emulator past first screen, lens handshake, **U-Boot SD-boot patch verified and fixed**, **EL3/SMC entry**, 32-bit DRAM alias, EEPROM backup (`policy=1`), 8-byte SD-driver fix, public-work survey | `XXXXXXX` |

---

## 10. What is deliberately not here

* **No firmware binaries.** No `.bin` update packages, no decrypted components, no `program`, no kernel `zImage`.
* **No key material.** Both model keys appear only as the first 8 hex digits of `SHA-256(key)`
  (`1948cf9f…` / `6a813558`).
* **No data extracted from a camera.** No LDB contents, no serial numbers, no EEPROM dumps, no Wi-Fi
  credentials, **no config-blob contents**. The samples in `data/` are synthetic and labelled as such.
* **No third-party unpublished material.** Three reports (126 / 129 / 157) are withheld because they analyse
  another researcher's private repository; passages in batch 3 that touch the same work are **paraphrased**,
  with no repository name, internal path, filename or quoted line.
* **No material on non-target bodies.** Sibling-model research stays out of the public tree; reports
  213 / 216 / 208 are trimmed accordingly, and batch-3 report 186 has been withdrawn.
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

* **a read primitive** — that is the whole game;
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
