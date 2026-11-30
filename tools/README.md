# `tools/` — research tooling

Four independent tools. All of them are **read-only with respect to the camera** except
the Pico firmware (which is a USB device you build yourself) and the exFAT image
generator (which produces a file you may choose to write to a sacrificial card).

| Directory | Language | What it does | Needs hardware |
|---|---|---|---|
| [`updfmt/`](updfmt/) | Python 3 | parse / verify / unpack / repack a UPD package | no |
| [`ptp/`](ptp/) | Python 3 + pyusb | PTP session, property reads, 0x9108 TLV decoder | camera in PC(Tether) mode |
| [`exfat/`](exfat/) | Python 3 | build a malicious-exFAT test image; verify it offline | sacrificial card (optional) |
| [`pico/`](pico/) | C (RP2040) + Python | USB mass-storage emulator that logs what the camera writes; UF2 converter | RP2040 board, camera in USB-host mode |

## Common conventions

* **No tool writes flash.** The write primitive is described in
  [`docs/03`](../docs/03-arbitrary-flash-write.md) at the format level; the packaging tool
  deliberately stops at repacking.
* **No firmware is bundled.** Bring your own official package (for `updfmt`) or your own
  card image (for `exfat`/`pico`).
* Every script has a `--help` and a short README with the exact commands that were tested.

## Tested environment

* Python 3.12 on Windows 11; no third-party packages for `updfmt`, `exfat`, `pico` scripts.
  `ptp` needs `pyusb` (and on Windows a WinUSB binding via Zadig).
* RP2040 firmware: `pico-sdk` 1.5.1, `arm-none-eabi-gcc` 13.3.1, CMake 3.29.6, Ninja 1.13.2.
* `updfmt` was round-trip tested on an official 179 MB package: extract → pack is
  byte-identical, and all five container invariants pass.
* The exFAT generator/verifier reproduce the documented 7,076-byte overflow on the
  reference image.

## If you only run one thing

```bash
python tools/updfmt/upd.py verify <your-official-package>.bin
```

It needs no camera and tells you whether your package is complete and which components
are plaintext — the basis for everything else.
