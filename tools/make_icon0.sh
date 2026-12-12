#!/bin/bash
# tools/make_icon0.sh — regenerate the PS4 icon (sce_sys/icon0.png, 512x512
# PNG32) from the N64 box art, using WSL ImageMagick: Lanczos downscale
# (cover-crop to the 1:1 square), then a light unsharp to recover edge
# crispness after the resample.
#
# The box art is portrait (500x646): the cover-crop is anchored at South so
# the "Pokemon STADIUM" logo stays whole and only the NINTENDO 64 header bar
# (platform branding, not game art) is cropped away.
#
#   convert icon.png -filter Lanczos -resize 512x512^ \
#           -gravity South -extent 512x512 \
#           -unsharp 0x0.5+0.5+0.008 PNG32:icon_512.png
#
# Usage: tools/make_icon0.sh [src.png]
#   (default: the box art in the Windows Downloads folder)
set -euo pipefail
REPO="$(cd "$(dirname "$0")/.." && pwd)"
SRC="${1:-/mnt/c/Users/SEU_USUARIO/Downloads/74ea8659-f51e-4181-8f3d-f2969dfd6971.png}"
DST="$REPO/ps4_game/assets/icon0.png"

mkdir -p "$(dirname "$DST")"
convert "$SRC" \
    -filter Lanczos \
    -resize 512x512^ \
    -gravity South \
    -extent 512x512 \
    -unsharp 0x0.5+0.5+0.008 \
    PNG32:"$DST"
identify "$DST"
echo "OK: $DST"
