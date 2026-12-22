#!/bin/bash
# run-k66-emu-nas.sh — One-command launcher for DC-S5M2X Clean Linux 6.6.166 LTS
# with SLIRP LAN/Internet networking, SD1 FAT32/exFAT mount, Dropbear SSH (:2222),
# and OpenHarmony DSoftBus-Lite (UDP :5684, TCP :37025).
#
# Usage:
#   ./run-k66-emu-nas.sh [path/to/sd_card.img]
#
# Once booted (~1s), from another macOS terminal:
#   ssh -i /tmp/s5m2x_qemu_ed25519 -p 2222 root@127.0.0.1
#   python3 OpenHarmony/tools/lumix-oh-ctl.py --host 127.0.0.1 discover
#   python3 OpenHarmony/tools/lumix-oh-ctl.py --host 127.0.0.1 params
#   python3 OpenHarmony/tools/lumix-oh-ctl.py --host 127.0.0.1 sd-list
#   python3 OpenHarmony/tools/lumix-oh-ctl.py --host 127.0.0.1 nas-sync \
#       http://<你的飞牛NAS-IP>:5005/Photos/LUMIX --user <账号>:<密码>

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
REPO_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
BASE="$REPO_DIR/drivers-and-kernel/phase2-prebuilt-k66-arm64"
EMU_DIR="${EMU_DIR:-$HOME/emu-s5m2x}"
SD_IMG="${1:-/tmp/s5m2x_test_sd.img}"

if [ ! -f "$SD_IMG" ]; then
  echo "SD card image not found: $SD_IMG"
  echo "Creating a 64 MiB FAT32 test SD card image..."
  dd if=/dev/zero of="$SD_IMG" bs=1m count=64 status=none
  DEV=$(hdiutil attach -nomount "$SD_IMG" | awk 'NR==1{print $1}')
  newfs_msdos -F 32 -v LUMIX_SD1 "$DEV" >/dev/null
  MNT=$(mktemp -d)
  mount -t msdos "$DEV" "$MNT"
  mkdir -p "$MNT/DCIM/100_PANA"
  printf '\xff\xd8\xff\xe0LUMIX_S5M2X_DEMO_JPG\xff\xd9' > "$MNT/DCIM/100_PANA/P1000001.JPG"
  printf 'IIU\x00LUMIX_S5M2X_DEMO_RAW_PAYLOAD' > "$MNT/DCIM/100_PANA/P1000001.RW2"
  umount "$MNT"
  hdiutil detach "$DEV" >/dev/null
  rmdir "$MNT"
fi

echo "================================================================"
echo " Launching DC-S5M2X Clean Linux 6.6.166 LTS (SLIRP LAN Enabled)"
echo "   SD1 Image    : $SD_IMG"
echo "   SSH          : ssh -i /tmp/s5m2x_qemu_ed25519 -p 2222 root@127.0.0.1"
echo "   OH Discovery : UDP 127.0.0.1:5684"
echo "   OH Control   : TCP 127.0.0.1:37025"
echo "   HTTP & DAV   : http://127.0.0.1:8080/  (WebDAV mount: http://127.0.0.1:8080/dav/)"
echo "   OH hdcd      : TCP 127.0.0.1:8710"
echo "   Outbound LAN : Guest can directly reach your real FnOS NAS!"
echo "================================================================"

exec env \
  QEMU="$EMU_DIR/build/qemu-system-aarch64" \
  S5M2_VIRTIO_MMIO=1 \
  S5M2_BT_HCI_QCA=1 \
  S5M2_HW_FIDELITY=1 \
  "$EMU_DIR/runtime/emulator/run.sh" \
  --kernel "$BASE/Image-6.6.166-s5m2x" \
  --dtb "$BASE/dtb_s5m2x_k66_clean.dtb" \
  --ram 3072M --smp 4 \
  --sd-image "$SD_IMG" \
  --args "nr_cpus=1 nokaslr loglevel=7 console=ttyUSI0,115200n8 mem=160M rdinit=/init" \
  --qemu-args \
    -initrd "$BASE/initramfs-s5m2x-k66-clean.cpio.gz" \
    -monitor none \
    -netdev "user,id=net0,hostfwd=tcp:127.0.0.1:2222-:22,hostfwd=tcp:127.0.0.1:37025-:37025,hostfwd=tcp:127.0.0.1:8080-:8080,hostfwd=tcp:127.0.0.1:8710-:8710,hostfwd=udp:127.0.0.1:5684-:5684" \
    -device virtio-net-device,netdev=net0
