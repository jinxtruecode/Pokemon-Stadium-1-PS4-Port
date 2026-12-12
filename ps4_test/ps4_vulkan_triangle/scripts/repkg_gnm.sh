#!/usr/bin/env bash
# Etapa 2 — Fase 5.3E: reempacotar o eboot do Vulkan Triangle com os módulos
# de sistema extraídos do PRÓPRIO console (via FTP GoldHEN, porta 2121).
# Uso: repkg_gnm.sh <dir-com-os-sprx>   (ex.: mount do USB)
# Saída: /tmp/tri_repkg2/pkg-output/*.pkg
set -euo pipefail

SPRX_DIR="$(realpath "$1")"
TOOLCHAIN="~/.local/opt/openorbis-ps4-toolchain-v0.5.4"
EBOOT="/tmp/tri_extract/uroot/eboot.bin"
OUT_ROOT="/tmp/tri_repkg2"
STAGE="$OUT_ROOT/PS4_PKG"
PKG_OUT="$OUT_ROOT/pkg-output"

for f in "$SPRX_DIR/libSceGnmDriver.sprx" "$SPRX_DIR/libSceVideoOut.sprx"; do
    [[ -f "$f" ]] || { echo "Faltando: $f (puxe via FTP do console /system/common/lib/)" >&2; exit 1; }
done
[[ -f "$EBOOT" ]] || { echo "eboot não encontrado: $EBOOT" >&2; exit 1; }

export LD_LIBRARY_PATH="${HOME}/.cache/orbis-ports/openssl11/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export DOTNET_SYSTEM_GLOBALIZATION_INVARIANT=1 DOTNET_ROLL_FORWARD=Major

BIN="$TOOLCHAIN/bin/linux"
CONTENT_ID="IV0000-BREW00083_00-VULKANREPACK002"

rm -rf "$STAGE" "$PKG_OUT"
mkdir -p "$STAGE/sce_sys" "$STAGE/sce_module" "$PKG_OUT"
cp "$EBOOT" "$STAGE/eboot.bin"
# Módulos OpenOrbis padrão + os dois de sistema, com o nome .prx que o
# loader procura em /app0/sce_module (a extensão é explicitamente testada aqui).
cp "$TOOLCHAIN/samples/hello_world/sce_module/libc.prx"        "$STAGE/sce_module/libc.prx"
cp "$TOOLCHAIN/samples/hello_world/sce_module/libSceFios2.prx" "$STAGE/sce_module/libSceFios2.prx"
cp "$SPRX_DIR/libSceGnmDriver.sprx" "$STAGE/sce_module/libSceGnmDriver.prx"
cp "$SPRX_DIR/libSceVideoOut.sprx"  "$STAGE/sce_module/libSceVideoOut.prx"
python3 "$(dirname "$0")/make_icon.py" "$STAGE/sce_sys/icon0.png" 2>/dev/null || \
    python3 ~/stadiumPS4/PokemonStadiumRecomp/ps4_test/make_icon.py "$STAGE/sce_sys/icon0.png"

"$BIN/PkgTool.Core" sfo_new "$STAGE/sce_sys/param.sfo" > /dev/null
sfo_set() { "$BIN/PkgTool.Core" sfo_setentry "$STAGE/sce_sys/param.sfo" "$1" --type "$2" --maxsize "$3" --value "$4" > /dev/null; }
sfo_set APP_TYPE Integer 4 1
sfo_set APP_VER Utf8 8 1.00
sfo_set ATTRIBUTE Integer 4 0
sfo_set CATEGORY Utf8 4 gd
sfo_set CONTENT_ID Utf8 48 "$CONTENT_ID"
sfo_set DOWNLOAD_DATA_SIZE Integer 4 0
sfo_set SYSTEM_VER Integer 4 0
sfo_set TITLE Utf8 128 "PS4 Vulkan Triangle Repack 2"
sfo_set TITLE_ID Utf8 12 BREW00083
sfo_set VERSION Utf8 8 1.00

(
    cd "$STAGE"
    "$BIN/create-gp4" -out pkg.gp4 --content-id="$CONTENT_ID" \
        --files "eboot.bin sce_sys/param.sfo sce_sys/icon0.png sce_module/libc.prx sce_module/libSceFios2.prx sce_module/libSceGnmDriver.prx sce_module/libSceVideoOut.prx"
    "$BIN/PkgTool.Core" pkg_build pkg.gp4 .
)

PKG="$PKG_OUT/$CONTENT_ID.pkg"
[[ -f "$PKG" ]] || { echo "PKG não gerado" >&2; exit 1; }
"$BIN/PkgTool.Core" pkg_validate --verbose "$PKG" | tail -5
echo "=== hashes ==="
sha256sum "$PKG" "$STAGE/eboot.bin" "$STAGE/sce_module/"*
echo "PKG pronto: $PKG"
