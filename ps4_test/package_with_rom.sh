#!/usr/bin/env bash
# package_with_rom.sh — empacota o PKG com eboot + módulos + BASEROM.z64.
# O package.sh original empacota apenas eboot+modulos (tela preta sem a ROM).
set -euo pipefail

TC="~/.local/opt/openorbis-ps4-toolchain-v0.5.4"
STAGE="/tmp/pkgbuild-fpsfix/PS4_PKG"
OUT="/tmp/pkgbuild-fpsfix/pkg-output"
REPO="~/stadiumPS4/PokemonStadiumRecomp"

cp "$REPO/baserom.z64" "$STAGE/baserom.z64"
cd "$STAGE"
rm -f PS4_TOOLCHAIN_TEST.gp4

export DOTNET_SYSTEM_GLOBALIZATION_INVARIANT=1
export LD_LIBRARY_PATH="~/.cache/orbis-ports/openssl11/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
"$TC/bin/linux/create-gp4" \
    -out PS4_TOOLCHAIN_TEST.gp4 \
    --content-id=IV0000-BREW00083_00-HELLOWORLD000000 \
    --files "eboot.bin sce_sys/param.sfo sce_sys/icon0.png sce_module/libc.prx sce_module/libSceFios2.prx baserom.z64"

"$TC/bin/linux/PkgTool.Core" pkg_build "$STAGE/PS4_TOOLCHAIN_TEST.gp4" "$OUT" 2>&1 | tail -5

ls -la "$OUT/"
cp "$OUT/IV0000-BREW00083_00-HELLOWORLD000000.pkg" "$REPO/output/PokeStadium_FPSFix.pkg"
echo "=== PKG com ROM copiado para output/PokeStadium_FPSFix.pkg ==="
ls -la "$REPO/output/PokeStadium_FPSFix.pkg"