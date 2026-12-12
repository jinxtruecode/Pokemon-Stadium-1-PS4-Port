#!/usr/bin/env bash
set -euo pipefail

if [ "$#" -ne 3 ]; then
    echo "Usage: package.sh <toolchain-root> <build-dir> <eboot.bin>" >&2
    exit 2
fi

toolchain=$(realpath "$1")
build_dir=$(realpath -m "$2")
eboot=$(realpath "$3")
stage="$build_dir/PS4_PKG"
pkg_output="$build_dir/pkg-output"
bin_dir="$toolchain/bin/linux"
content_id="IV0000-BREW00083_00-HELLOWORLD000000"
module_source="$toolchain/samples/hello_world/sce_module"
module_names=(libc.prx libSceFios2.prx)

if [ -n "${OO_PKGTOOL_DLL:-}" ]; then
    test -f "$OO_PKGTOOL_DLL"
    pkgtool=(dotnet "$OO_PKGTOOL_DLL")
else
    test -x "$bin_dir/PkgTool.Core"
    pkgtool=("$bin_dir/PkgTool.Core")
fi
test -x "$bin_dir/create-gp4"
test -f "$toolchain/lib/libc++.a"
test -f "$eboot"
for module in "${module_names[@]}"; do
    if [ ! -f "$module_source/$module" ]; then
        echo "Required OpenOrbis HelloWorld module not found: $module_source/$module" >&2
        exit 1
    fi
done

mkdir -p "$stage/sce_sys" "$stage/sce_module" "$pkg_output"
cp "$eboot" "$stage/eboot.bin"
for module in "${module_names[@]}"; do
    cp "$module_source/$module" "$stage/sce_module/$module"
done
python3 "$(dirname "$0")/make_icon.py" "$stage/sce_sys/icon0.png"
rm -f "$stage/sce_sys/param.sfo" "$stage/PS4_TOOLCHAIN_TEST.gp4"

export DOTNET_SYSTEM_GLOBALIZATION_INVARIANT=1
"${pkgtool[@]}" sfo_new "$stage/sce_sys/param.sfo"
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" APP_TYPE --type Integer --maxsize 4 --value 1
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" APP_VER --type Utf8 --maxsize 8 --value 1.00
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" ATTRIBUTE --type Integer --maxsize 4 --value 0
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" CATEGORY --type Utf8 --maxsize 4 --value gd
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" CONTENT_ID --type Utf8 --maxsize 48 --value "$content_id"
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" SYSTEM_VER --type Integer --maxsize 4 --value 0
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" TITLE --type Utf8 --maxsize 128 --value "OpenOrbis Toolchain Test"
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" TITLE_ID --type Utf8 --maxsize 12 --value BREW00083
"${pkgtool[@]}" sfo_setentry "$stage/sce_sys/param.sfo" VERSION --type Utf8 --maxsize 8 --value 1.00

(
    cd "$stage"
    gp4_files=(eboot.bin sce_sys/param.sfo sce_sys/icon0.png)
    for module in "${module_names[@]}"; do
        gp4_files+=("sce_module/$module")
    done
    "$bin_dir/create-gp4" \
        -out PS4_TOOLCHAIN_TEST.gp4 \
        --content-id="$content_id" \
        --files "${gp4_files[*]}"
)

"${pkgtool[@]}" pkg_build \
    "$stage/PS4_TOOLCHAIN_TEST.gp4" \
    "$pkg_output"

pkg_file="$pkg_output/${content_id}.pkg"
if [ ! -f "$pkg_file" ]; then
    echo "PkgTool did not create the expected PKG: $pkg_file" >&2
    find "$pkg_output" -maxdepth 1 -type f -print >&2
    exit 1
fi

"${pkgtool[@]}" pkg_validate --verbose "$pkg_file"
"${pkgtool[@]}" pkg_listentries "$pkg_file" | tee "$build_dir/pkg_entries.txt"
"${pkgtool[@]}" sfo_listentries "$stage/sce_sys/param.sfo"

extracted="$build_dir/pkg-extracted"
mkdir -p "$extracted"
"${pkgtool[@]}" pkg_extract --verbose "$pkg_file" "$extracted"
cmp "$stage/eboot.bin" "$extracted/uroot/eboot.bin"
for module in "${module_names[@]}"; do
    cmp "$stage/sce_module/$module" "$extracted/uroot/sce_module/$module"
done

entry_index() {
    awk -v entry="$1" '$NF == entry { print $4; exit }' "$build_dir/pkg_entries.txt"
}

param_sfo_index=$(entry_index PARAM_SFO)
icon0_index=$(entry_index ICON0_PNG)
if [ -z "$param_sfo_index" ] || [ -z "$icon0_index" ]; then
    echo "PKG is missing PARAM_SFO or ICON0_PNG entries." >&2
    exit 1
fi
"${pkgtool[@]}" pkg_extractentry "$pkg_file" "$param_sfo_index" "$build_dir/extracted_param.sfo"
"${pkgtool[@]}" pkg_extractentry "$pkg_file" "$icon0_index" "$build_dir/extracted_icon0.png"
for sfo in "$stage/sce_sys/param.sfo" "$build_dir/extracted_param.sfo"; do
    "${pkgtool[@]}" sfo_listentries "$sfo" |
        awk 'NR > 1 && $1 != "PUBTOOLINFO" && $1 != "PUBTOOLVER" { print }' \
        > "$build_dir/$(basename "$sfo").fields"
done
diff -u \
    "$build_dir/param.sfo.fields" \
    "$build_dir/extracted_param.sfo.fields"
cmp "$stage/sce_sys/icon0.png" "$build_dir/extracted_icon0.png"
module_paths=()
for module in "${module_names[@]}"; do
    module_paths+=("$stage/sce_module/$module")
done
sha256sum "$pkg_file" "$stage/eboot.bin" "$stage/sce_sys/param.sfo" \
    "$stage/sce_sys/icon0.png" "${module_paths[@]}"
