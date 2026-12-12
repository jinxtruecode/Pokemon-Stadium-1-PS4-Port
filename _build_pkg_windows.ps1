<#
.SYNOPSIS
    _build_pkg_windows.ps1 — Windows-native PKG builder (no WSL).

.DESCRIPTION
    PowerShell port of _build_pkg_profiling.sh: packages an already-built
    ps4_game eboot.bin (plus baserom.z64) into output\PokeStadium_FPSFix.pkg
    using the Windows host tools from the OpenOrbis toolchain
    (PkgTool.Core.exe / create-gp4.exe / create-fself.exe in bin\windows).

    PkgTool.Core targets .NET Core 3.0; on modern .NET runtimes it is run
    with DOTNET_ROLL_FORWARD=LatestMajor (set below). No libssl/OpenSSL
    workaround is needed on Windows (uses Schannel).

    If <sdk>\bin\windows\create-fself.exe is missing (the orbis-sdk-v1
    bundle only ships linux/macos host tools), the windows binaries are
    copied there from the OpenOrbis toolchain automatically.

.PARAMETER EbootPath
    Path to the signed eboot.bin. Default: <repo>\..\ps4-game-build\eboot.bin

.PARAMETER Toolchain
    OpenOrbis toolchain root (v0.5.4). Default: $env:ORBIS_TOOLCHAIN, else
    %USERPROFILE%\.local\opt\openorbis-ps4-toolchain-v0.5.4

.PARAMETER SdkRoot
    orbis-sdk-v1 sdk dir (contains bin\, include\, lib\, link.x).
    Default: $env:OO_PS4_TOOLCHAIN, else %USERPROFILE%\orbis-sdk-v1\sdk

.PARAMETER OutDir
    Where the final PokeStadium_FPSFix.pkg goes. Default: <repo>\output

.EXAMPLE
    # Build the game first (native Windows, from repo root):
    #   $env:OO_PS4_TOOLCHAIN = "$env:USERPROFILE\orbis-sdk-v1\sdk"
    #   $env:ORBIS_COMPAT_DIR  = "$env:USERPROFILE\orbis-sdk-v1\orbis-compat"
    #   cmake -S ps4_game -B ..\ps4-game-build -G Ninja -DCMAKE_BUILD_TYPE=Release `
    #     -DCMAKE_TOOLCHAIN_FILE="$PWD\ps4_test\ps4-rt64-toolchain.cmake" `
    #     -DOO_PS4_TOOLCHAIN=$env:OO_PS4_TOOLCHAIN -DORBIS_COMPAT_DIR=$env:ORBIS_COMPAT_DIR
    #   ninja -C ..\ps4-game-build ps4_game -j4
    #
    # Then package:
    .\_build_pkg_windows.ps1
#>
param(
    [string]$EbootPath,
    [string]$Toolchain,
    [string]$SdkRoot,
    [string]$OutDir
)

$ErrorActionPreference = 'Stop'

$RepoRoot = $PSScriptRoot
if (-not $EbootPath) { $EbootPath = Join-Path $RepoRoot "..\ps4-game-build\eboot.bin" }
if (-not $Toolchain) {
    $Toolchain = if ($env:ORBIS_TOOLCHAIN) { $env:ORBIS_TOOLCHAIN }
                 else { Join-Path $env:USERPROFILE ".local\opt\openorbis-ps4-toolchain-v0.5.4" }
}
if (-not $SdkRoot) {
    $SdkRoot = if ($env:OO_PS4_TOOLCHAIN) { $env:OO_PS4_TOOLCHAIN }
               else { Join-Path $env:USERPROFILE "orbis-sdk-v1\sdk" }
}
if (-not $OutDir) { $OutDir = Join-Path $RepoRoot "output" }

$ContentId = "IV0000-PKMN00001_00-POKESTADIUM00000"
$PkgTool   = Join-Path $Toolchain "bin\windows\PkgTool.Core.exe"
$CreateGp4 = Join-Path $Toolchain "bin\windows\create-gp4.exe"
$Baserom   = Join-Path $RepoRoot "baserom.z64"

# PkgTool.Core targets .NET Core 3.0 -> roll forward to the installed runtime.
$env:DOTNET_ROLL_FORWARD = "LatestMajor"
$env:DOTNET_SYSTEM_GLOBALIZATION_INVARIANT = "1"

function Invoke-Tool {
    param([Parameter(Mandatory)][string]$Exe, [Parameter(Mandatory)][string[]]$ArgList)
    Write-Host "  $Exe $($ArgList -join ' ')"
    & $Exe @ArgList
    if ($LASTEXITCODE -ne 0) { throw "tool failed (exit $LASTEXITCODE): $Exe $($ArgList -join ' ')" }
}

Write-Host "=== PBJ/PKG (Windows native): ==="
Write-Host "  repo:     $RepoRoot"
Write-Host "  eboot:    $EbootPath"
Write-Host "  toolchain:$Toolchain"
Write-Host "  sdk:      $SdkRoot"

if (-not (Test-Path -LiteralPath $Baserom)) {
    throw "baserom.z64 ausente em $RepoRoot (a ROM nao e distribuida com o codigo)."
}
if (-not (Test-Path -LiteralPath $EbootPath)) {
    throw "eboot.bin nao encontrado em $EbootPath — compile primeiro (ver cabecalho do script)."
}
if (-not (Test-Path -LiteralPath $PkgTool)) {
    throw "PkgTool.Core.exe nao encontrado em $PkgTool (toolchain v0.5.4 esperado)."
}
if (-not (Test-Path -LiteralPath $CreateGp4)) {
    throw "create-gp4.exe nao encontrado em $CreateGp4."
}

# --- Ensure windows host tools exist under <sdk>\bin\windows (bundle ships linux/macos only)
$sdkWinBin = Join-Path $SdkRoot "bin\windows"
if (-not (Test-Path -LiteralPath (Join-Path $sdkWinBin "create-fself.exe"))) {
    $srcWin = Join-Path $Toolchain "bin\windows"
    New-Item -ItemType Directory -Force -Path $sdkWinBin | Out-Null
    foreach ($t in @("create-fself.exe","create-gp4.exe","PkgTool.Core.exe","PkgTool.Core.dll",
                     "PkgTool.Core.runtimeconfig.json","LibOrbisPkg.Core.dll","LibOrbisPkg.dll")) {
        $src = Join-Path $srcWin $t
        if (Test-Path -LiteralPath $src) { Copy-Item -LiteralPath $src -Destination $sdkWinBin -Force }
    }
    Write-Host "  windows host tools copied -> $sdkWinBin"
}

# --- Stage package contents (mirrors _build_pkg_profiling.sh)
$StageRoot = Join-Path $env:TEMP "pkgbuild-prof"
$Stage = Join-Path $StageRoot "PS4_PKG"
$PkgOutTmp = Join-Path $StageRoot "pkg-output"
if (Test-Path -LiteralPath $StageRoot) { Remove-Item -Recurse -Force -LiteralPath $StageRoot }
New-Item -ItemType Directory -Force -Path (Join-Path $Stage "sce_sys"), (Join-Path $Stage "sce_module"), $PkgOutTmp | Out-Null

Copy-Item -LiteralPath $EbootPath -Destination (Join-Path $Stage "eboot.bin") -Force
Copy-Item -LiteralPath $Baserom -Destination (Join-Path $Stage "baserom.z64") -Force
foreach ($prx in @("libc.prx","libSceFios2.prx")) {
    $srcPrx = Join-Path $Toolchain "samples\hello_world\sce_module\$prx"
    if (-not (Test-Path -LiteralPath $srcPrx)) { throw "sample module nao encontrado: $srcPrx" }
    Copy-Item -LiteralPath $srcPrx -Destination (Join-Path $Stage "sce_module\$prx") -Force
}

$pkgFiles = @("eboot.bin", "sce_sys/param.sfo")
$iconSrc = Join-Path $RepoRoot "ps4_game\assets\icon0.png"
if (Test-Path -LiteralPath $iconSrc) {
    Copy-Item -LiteralPath $iconSrc -Destination (Join-Path $Stage "sce_sys\icon0.png") -Force
    $pkgFiles += "sce_sys/icon0.png"
} else {
    Write-Warning "icon0.png ausente ($iconSrc); pacote gerado sem icone."
}
$pkgFiles += @("sce_module/libc.prx", "sce_module/libSceFios2.prx", "baserom.z64")

# --- param.sfo (same entries as _build_pkg_profiling.sh)
Write-Host "--- param.sfo ---"
$sfo = Join-Path $Stage "sce_sys\param.sfo"
Invoke-Tool $PkgTool @("sfo_new", $sfo)
Invoke-Tool $PkgTool @("sfo_setentry", $sfo, "APP_TYPE",           "--type", "Integer", "--maxsize", "4",  "--value", "1")
Invoke-Tool $PkgTool @("sfo_setentry", $sfo, "APP_VER",            "--type", "Utf8",    "--maxsize", "8",  "--value", "1.00")
Invoke-Tool $PkgTool @("sfo_setentry", $sfo, "ATTRIBUTE",          "--type", "Integer", "--maxsize", "4",  "--value", "0")
Invoke-Tool $PkgTool @("sfo_setentry", $sfo, "CATEGORY",           "--type", "Utf8",    "--maxsize", "4",  "--value", "gd")
Invoke-Tool $PkgTool @("sfo_setentry", $sfo, "CONTENT_ID",         "--type", "Utf8",    "--maxsize", "48", "--value", $ContentId)
Invoke-Tool $PkgTool @("sfo_setentry", $sfo, "DOWNLOAD_DATA_SIZE", "--type", "Integer", "--maxsize", "4",  "--value", "0")
Invoke-Tool $PkgTool @("sfo_setentry", $sfo, "SYSTEM_VER",         "--type", "Integer", "--maxsize", "4",  "--value", "0")
Invoke-Tool $PkgTool @("sfo_setentry", $sfo, "TITLE",              "--type", "Utf8",    "--maxsize", "128","--value", "Pokemon Stadium")
Invoke-Tool $PkgTool @("sfo_setentry", $sfo, "TITLE_ID",           "--type", "Utf8",    "--maxsize", "12", "--value", "PKMN00001")
Invoke-Tool $PkgTool @("sfo_setentry", $sfo, "VERSION",            "--type", "Utf8",    "--maxsize", "8",  "--value", "1.00")

# --- gp4 + pkg_build + validate
Write-Host "--- GP4 + PKG build ---"
Push-Location $Stage
try {
    Invoke-Tool $CreateGp4 @("-out", "PS4_TOOLCHAIN_TEST.gp4", "--content-id=$ContentId", "--files", ($pkgFiles -join ' '))
    Invoke-Tool $PkgTool @("pkg_build", (Join-Path $Stage "PS4_TOOLCHAIN_TEST.gp4"), $PkgOutTmp)
} finally {
    Pop-Location
}

$builtPkg = Join-Path $PkgOutTmp "$ContentId.pkg"
if (-not (Test-Path -LiteralPath $builtPkg)) { throw "PKGBUILD nao produziu $builtPkg" }

Write-Host "--- Validate ---"
$valOut = & $PkgTool pkg_validate --verbose $builtPkg 2>&1
$valEc = $LASTEXITCODE
$valOut | Select-Object -Last 5
if ($valEc -ne 0) { throw "pkg_validate failed (exit $valEc)" }

New-Item -ItemType Directory -Force -Path $OutDir | Out-Null
$finalPkg = Join-Path $OutDir "PokeStadium_FPSFix.pkg"
Copy-Item -LiteralPath $builtPkg -Destination $finalPkg -Force

$hash = (Get-FileHash -LiteralPath $finalPkg -Algorithm SHA256).Hash.ToLower()
$item = Get-Item -LiteralPath $finalPkg
Write-Host "=== PKG Windows nativo copiado para $finalPkg ==="
Write-Host $item
Write-Host "$hash  $finalPkg"
