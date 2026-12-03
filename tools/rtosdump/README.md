# rtosdump — 0x48 64-bit-address dumper

`d48dump.py` reads arbitrary **64-bit physical addresses** through the camera's service-mode `0x48`
command (4 bytes per transaction). It was used on a DC-S5M2X (V2.7) to dump the RTOS runtime window
and the TCB pool — see reports 244 / 245 / 248.

## Design

- **One process = one USB session.** `--cap` words and `--session-seconds` bound each session; the
  supervisor respawns the worker until the range is complete.
- **Checkpoint every 64 B** into `<out>` and `<out>.json`, so a killed run resumes.
- **Stop before the timeout.** An actual timeout wedges the 0x48 handler; even `0x9B` stops answering
  afterwards. The budget is deliberately conservative.
- **Recovery ladder** (cheapest first): close/reopen + anchor check → USB reset (`dev.reset()`) →
  re-enter service mode → power cycle. Power cycling is the last resort.

## Usage

```bash
# probe only: anchor check + first 8 words
python d48dump.py --base 0x4_0F926000 --length 0x1A5A00 --out rtos_runtime.bin --probe

# full dump, adaptive cap 400 -> 800 words/session
python d48dump.py --base 0x4_0F926000 --length 0x1A5A00 --out rtos_runtime.bin

# conservative reference recipe: 190 words/session, 10 ms pace
python d48dump.py --base 0x4_0F926000 --length 0x1A5A00 --out rtos_runtime.bin \
                  --fixed-cap --cap-start 190 --pace 0.010
```

Exit codes: `0` complete, `2` session cap (healthy, continue), `4` link error (retry with reset and a
smaller cap), `5` anchor dead (re-enter service mode), `3` fatal.

## Requirements

- Python 3 + `pyusb` / libusb
- Camera in service mode: `04DA:2370`
- Anchor: `0x9B` at `0x08200000` == `0x03E0`; `0x48` at `0x08200000` == `0xAA1F03E0`

## Safety

Read-only: only `0x9B` (anchor) and `0x48` (read). No `0x9C` writes, no flash / EEPROM access.
