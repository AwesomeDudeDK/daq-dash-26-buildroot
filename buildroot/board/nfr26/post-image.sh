#!/bin/sh
# Compiles board overlays into the boot partition's overlays/ before the stock
# raspberrypicm4io-64 post-image.sh builds the SD card image.
set -e

OVERLAY_SRC="$(dirname "$0")/overlays"
OVERLAY_DST="${BINARIES_DIR}/rpi-firmware/overlays"

mkdir -p "${OVERLAY_DST}"
for dts in "${OVERLAY_SRC}"/*-overlay.dts; do
	name="$(basename "${dts}" -overlay.dts)"
	"${HOST_DIR}/bin/dtc" -@ -q -I dts -O dtb -o "${OVERLAY_DST}/${name}.dtbo" "${dts}"
	echo "nfr26 post-image: built overlays/${name}.dtbo"
done
