#!/bin/sh
# Zip the test images and programs from testing/r2r as <platform>/<file>.
# Usage: pack-test-images.sh <output.zip>
set -e

out=$(realpath -m "$1")
cd testing/r2r

# Image and program extensions per platform, plus the Adam .ddp boot loaders
# and the 5200 carts.
EXTS="atr po dsk img imd ddp prg d64 lnx cas ptp mrm abs COM tap cmd nes"
set -- -name '*_BOOTSTRAP.bin' -o -path './atari5200/*.bin'
for ext in $EXTS; do
  set -- "$@" -o -name "*.$ext"
done

find . -type f \( "$@" \) | sed 's|^\./||' | sort | zip -q "$out" -@

unzip -l "$out"
