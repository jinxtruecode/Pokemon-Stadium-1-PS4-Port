#!/usr/bin/env bash
set -euo pipefail

if [ "$#" -ne 3 ]; then
    echo "Usage: package.sh <toolchain-root> <build-dir> <eboot.bin>" >&2
    exit 2
fi

toolchain=$(realpath "$1")
build_dir=$(realpath -m "$2")
eboot=$(realpath "$3")
stage="$build_dir/PS4_GPU_SMOKE"
pkg_output="$build_dir/pkg-output"
bin_dir="$toolchain/bin/linux"
title_id="BREW00095"
content_id="IV0000-BREW00095_00-GPUSMOKE00000000"

test -x "$bin_dir/create-gp4"
test -f "$toolchain/lib/libc++.a"
test -f "$eboot"

if [ -n "${OO_PKGTOOL_DLL:-}" ]; then
    test -f "$OO_PKGTOOL_DLL"
    pkgtool=(dotnet "$OO_PKGTOOL_DLL")
    export DOTNET_ROLL_FORWARD=Major
else
    test -x "$bin_dir/PkgTool.Core"
    pkgtool=("$bin_dir/PkgTool.Core")
fi

mkdir -p "$stage/sce_sys" "$pkg_output"
cp "$eboot" "$stage/eboot.bin"
python3 "$(dirname "$0")/../make_icon.py" "$stage/sce_sys/icon0.png"
rm -f "$stage/sce_sys/param.sfo" "$stage/PS4_GPU_SMOKE.gp4"

export DOTNET_SYSTEM_GLOBALIZATION_INVARIANT=1
"${pkgtool[@]}" sfo_new "$stage/sce_sys/param.sfo"
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" APP_TYPE --type Integer --maxsize 4 --value 1
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" APP_VER --type Utf8 --maxsize 8 --value 1.00
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" ATTRIBUTE --type Integer --maxsize 4 --value 0
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" CATEGORY --type Utf8 --maxsize 4 --value gd
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" CONTENT_ID --type Utf8 --maxsize 48 --value "$content_id"
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" SYSTEM_VER --type Integer --maxsize 4 --value 0
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" TITLE --type Utf8 --maxsize 128 --value "PS4 GPU Smoke Test"
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" TITLE_ID --type Utf8 --maxsize 12 --value "$title_id"
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" VERSION --type Utf8 --maxsize 8 --value 1.00

(
    cd "$stage"
    "$bin_dir/create-gp4" \
        -out PS4_GPU_SMOKE.gp4 \
        --content-id="$content_id" \
        --files "eboot.bin sce_sys/param.sfo sce_sys/icon0.png"
)

"${pkgtool[@]}" pkg_build "$stage/PS4_GPU_SMOKE.gp4" "$pkg_output"
pkg_file="$pkg_output/${content_id}.pkg"
test -f "$pkg_file"
"${pkgtool[@]}" pkg_validate --verbose "$pkg_file"

extracted="$build_dir/pkg-extracted"
mkdir -p "$extracted"
"${pkgtool[@]}" pkg_extract --verbose "$pkg_file" "$extracted"
cmp "$stage/eboot.bin" "$extracted/uroot/eboot.bin"
sha256sum "$pkg_file" "$stage/eboot.bin" "$stage/sce_sys/param.sfo" "$stage/sce_sys/icon0.png"
