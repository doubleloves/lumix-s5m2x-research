# `pico` — RP2040 mass-storage emulator with a write log

A USB device that pretends to be a disk, so you can observe what the camera writes when it mounts,
formats and records to a USB SSD. This is the tool behind the reachability work in
[`docs/05-direct-io-backdoor.md`](../../docs/05-direct-io-backdoor.md): the Direct I/O backdoor reads the
first 44 bytes of the first scatter-gather page, and for OUT transfers that page holds what the camera is
about to write — so knowing *which sectors it writes* is the prerequisite for any trigger experiment.

Tested on a plain Raspberry Pi Pico (RP2040, 2 MB flash, 264 KB RAM).

## What it does

* Enumerates as a USB mass-storage device (BOT, 512-byte sectors) with a **configurable reported capacity**
  (default 16,777,216 sectors = 8 GiB) while only a small image is actually backed by flash.
* Reads beyond the backing image return zeros.
* Records every write:
  * uniform `0x00` / `0xFF` writes are coalesced into ranges (a format creates a handful of entries);
  * everything else is cached sector by sector (96 slots).
* The log is readable through the **last 2048 sectors** of the emulated disk, so after the experiment you
  plug the Pico into a PC and `dd` the tail. Writes into that window are ignored, so a format cannot
  destroy the log.

Log layout (window-relative sectors):

```
0        log_header_t: "LUMIXLOG", version, disk sectors, image sectors,
         read count, write count, range count, cache count
1..16    fill ranges, 12 bytes each: {u32 start, u32 count, u8 value, u8 pad[3]}
64..     cache entries, 2 sectors each: sector A = {u32 lba, u32 valid}, sector B = 512-byte data
```

## Build

```bash
# 1. generate the backing image (or use your own; it must fit the flash budget)
python img2header.py --blank 8192 disk_image.h --sectors 16777216
#    or: python img2header.py my_disk.img disk_image.h --sectors 16777216

# 2. build  (tested with pico-sdk 1.5.1, arm-none-eabi-gcc 13.3.1, CMake 3.29.6, Ninja 1.13.2)
export PICO_SDK_PATH=/path/to/pico-sdk
mkdir build && cd build
cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Release
ninja
# -> msc_logger.uf2
```

The included `disk_image.h` is an 8 KiB all-zero placeholder: enough to compile and enumerate, not enough
for a camera to mount. Generate a real one from an image the camera accepts (a card it formatted itself is
the best source).

`bin2uf2.py` is a dependency-free alternative to `elf2uf2` if you only have a `.bin`:

```bash
python bin2uf2.py firmware.bin firmware.uf2 --base 0x10000000
```

## Flash and run

1. Hold BOOTSEL, plug the Pico in, drop the `.uf2` onto the `RPI-RP2` drive.
2. Camera: `SSD recording` mode (the mode that makes the camera a USB host), then connect the Pico.
3. The camera should enumerate it. Format if it offers to; record a few seconds; stop.
4. Unplug, connect the Pico to a PC, and read the log:

```bash
dd if=/dev/sdX of=log.bin bs=512 skip=$((16777216-2048)) count=2048
python - <<'EOF'
import struct
d = open("log.bin","rb").read()
print(d[:8], struct.unpack_from("<7I", d, 8))
n = struct.unpack_from("<I", d, 8+20)[0]
for i in range(min(n, 64)):
    s, c, v = struct.unpack_from("<IIB", d, 512 + i*12)
    print("range start=%d count=%d value=0x%02x" % (s, c, v))
EOF
```

(The `skip` value is `DISK_SECTORS - 2048`; adjust if you change the reported capacity.)

## Interpreting the output

* **A range of zeros over a large region** during format = the camera zeroing metadata; the interesting
  sectors are the first ones written *after* the format.
* **Non-uniform writes** appear in the cache with their LBA and content. Look for FAT / exFAT bitmap
  sectors (`0xF8FFFF…` patterns, or `0x81`/`0x82` directory entries at offset 0) and for directory
  sectors containing `0x85`/`0xC0`/`0xC1` entries.
* If the camera never writes anything, it mounted read-only (or did not mount at all). Try recording to it,
  or set the date/time, which forces metadata updates.

## What the camera does with a prepared image

A camera-formatted image is structurally valid — Windows mounts it as a 232 GB exFAT volume and the tree
matches — but the camera itself refuses it and asks to **format the device**. The admission policy is
**format first**; the format writes then land in the emulator's RAM write cache (192 sectors in the final
variant) and are lost on power-off. A later revision of the *emulator* firmware carried the camera through
format → mount → record with a 213 KB sparse image (`img_a` 33 sectors, `img_b` 1 sector, `heap_ff` bitmap,
`heap_off` offsets, `heap_data` 138 KB). That build is described in
[docs/14 §5](../../docs/14-what-worked.md) and is not included here; the negative result is in
[docs/13 §2](../../docs/13-negative-results.md).

## Turning this into a Direct I/O trigger (research outline, not automated)

1. Identify a metadata sector the camera rewrites **after** mount.
2. Get the 44-byte descriptor into that sector. Note that authoring it into the disk image is not enough:
   the camera formats a pre-authored filesystem first, so the page is camera-generated at mount
   ([docs/13 §2](../../docs/13-negative-results.md)). It must be introduced after mount, or the format-first
   policy must be bypassed.
3. Let the camera write that metadata back and watch for the signature of a redirected DMA: your device
   receives data from an unexpected offset, or the camera resets.
4. Start with a target address in DRAM. **Never point it at an MMIO address** — that is how a recoverable
   crash becomes a dead board.

We have not completed step 3. The tooling here stops at observation.

## Safety

* The camera's own flash is never touched by this device; the worst case is a camera reset.
* The emulated disk is not persistent: a power cycle loses the log. Read it out before unplugging power.
* Do not present this device to a camera you do not own.
