# `ptp` — minimal LUMIX PTP client

A read-only PTP client that opens the vendor session and decodes the capability tree described in
[`docs/07-ptp-capabilities.md`](../../docs/07-ptp-capabilities.md).

## Setup

```bash
pip install pyusb
```

* **Windows**: bind the camera's PTP interface to WinUSB/libusb with Zadig (options → list all devices →
  `DC-S5M2X` → WinUSB). Windows' default driver does not expose bulk endpoints for this class.
* **Linux**: add a udev rule for `04da:2382`, or run as root.
* **Camera**: `Menu → Setup → USB → USB mode → PC(Tether)`. In `PC(Storage)` mode the camera exposes two
  card readers and no PTP interface.

## Commands

```bash
python ptp_client.py list                      # Panasonic USB devices
python ptp_client.py info                      # device info + session
python ptp_client.py props                     # scan 0x02000000..0x02000200
python ptp_client.py get 0x020000A3            # 0x9402 read + u32 dump
python ptp_client.py cap 0x02000010            # 0x9107/0x9108 + TLV tree
python ptp_client.py cap-dump caps/            # every readable 0x01xxxxxx object
python ptp_client.py status                    # 0x9414 status family
python ptp_client.py raw 0x9104 --lumix        # arbitrary opcode, read only
```

`--pid 0x2382` selects the PTP personality when several Panasonic devices are present.

## The session, in one paragraph

`OpenSession(0x1002, [1])` gives a standard session but every vendor operation fails until
`LumixOpenSession(0x9102, [0x00010001])` is called. Only after that do `0x9402`, `0x9107`/`0x9108` and
`0x9414` answer. `0x201D` means "wrong parameter" and is the usual result of calling 0x9102 with `[1]` or
`[]`.

## TLV decoder

`0x9108` returns `[u32 code][u32 payloadLen][payload]` records. Groups (`payloadLen == 20`,
`payload[0] == 0x14`) carry `nchild` and `childBytes`; values carry `[current][count][choices]` for enums
or `[reserved][min][max][step]` for ranges. The element width is `payload[16] - 2`, i.e. 2 or 4 bytes.
`cap 0x06000014` should print `cur=3 choices=4 [7, 2, 3, 6]` (MP4 Lite / MP4 / MOV / ProRes).

All 151 captured descriptors decode with **zero leftover bytes**; if a firmware revision changes the
format, the "decoded bytes: n/n" line will show it immediately.

## What it does not do

* **No writes.** There is no CLI flag that calls `0x9403`/`0x9415`. Adding one is a three-line change, which
  is intentional: a write to the wrong object can leave the body in a state that needs a power cycle.
* No PTP/IP over Wi-Fi, no MTP, no event subscription (the client reads the interrupt endpoint address but
  does not poll it).
* No image transfer. Use `gphoto2` for that; it already supports the standard objects.

## Troubleshooting

| Symptom | Cause |
|---|---|
| "no PTP bulk endpoints" | camera in PC(Storage) mode, or Windows bound to the wrong driver |
| `0x2002 GeneralError` on every private op | forgot `0x9102`, or called it with a non-`0x00010001` parameter |
| timeouts after a malformed `raw` | the session is wedged; unplug/replug, or `Device.reset()` |
| `props` finds nothing | the scan range is 0x02000000–0x02000200; other families need their own range |
