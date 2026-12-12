<#
.SYNOPSIS
    _build_pkg.ps1 — Build de PKGs de teste PS4 + envio automático (best-effort) ao console.
#>
param(
    [ValidateSet('gate-b', 'gate-a2', 'triangle', 'custom')]
    [string]$Target = 'gate-b',

    [string]$EbootPath,

    [string]$PkgName,

    [string]$Ps4Ip = '<PS4_IP>',

    [switch]$NoSend,

    [switch]$Strict,

    [switch]$Listen,

    [int]$ListenSec = 600,

    [string]$BuildDir = '/tmp/pkgbuild-' + 'gate-b',

    [string]$Toolchain = '~/.local/opt/openorbis-ps4-toolchain-v0.5.4'
)

$ErrorActionPreference = 'Stop'
$Root = $PSScriptRoot
$OutputDir = $Root + '\output'
$StrictEnv = ($Strict -or $env:PKG_STRICT -eq '1')

if (-not (Test-Path -LiteralPath $OutputDir)) {
    New-Item -ItemType Directory -Path $OutputDir -Force | Out-Null
}

function Invoke-Wsl([string]$Cmd) {
    wsl.exe -d Ubuntu bash -lc $Cmd
    if ($LASTEXITCODE -ne 0) {
        throw 'comando WSL falhou (exit ' + $LASTEXITCODE + '): ' + $Cmd
    }
}

Write-Host ('=== _build_pkg.ps1: alvo ' + $Target + ' ===') -ForegroundColor Cyan

# ------------------------------------------------------------ resolução do eboot
$ebootWsl = $null

if ($Target -eq 'custom') {
    if ([string]::IsNullOrWhiteSpace($EbootPath)) {
        throw "Target=custom requer -EbootPath <caminho_para_eboot.bin>"
    }
    $ebootWsl = $EbootPath
    if (-not (Test-Path -LiteralPath $ebootWsl)) {
        $ebootWsl = $EbootPath -replace '^([a-zA-Z]):', { '/mnt/$($matches[1].ToLower())' }
        if (-not (Test-Path -LiteralPath $ebootWsl)) {
            throw 'Eboot não encontrado: ' + $EbootPath
        }
    }
}
else {
    $candidate1 = $Root + '\output\' + $Target + '_eboot.bin'
    $candidate2 = $Root + '\output\' + $Target + '\eboot.bin'
    $candidate3 = $Root + '\ps4_test\build\' + $Target + '\eboot.bin'

    if (Test-Path -LiteralPath $candidate1) {
        $ebootWsl = $candidate1
    }
    elseif (Test-Path -LiteralPath $candidate2) {
        $ebootWsl = $candidate2
    }
    elseif (Test-Path -LiteralPath $candidate3) {
        $ebootWsl = $candidate3
    }

    if (-not $ebootWsl) {
        Write-Host 'Nenhum eboot pré-construído encontrado para ' + $Target + '.' -ForegroundColor Yellow
        Write-Host 'Coloque o eboot.bin em output/ ou use -Target custom -EbootPath <caminho>' -ForegroundColor Yellow
        throw 'Eboot não resolvido para o alvo ' + $Target
    }
}

# Converte caminho Windows para WSL se necessário
if ($ebootWsl -match '^[a-zA-Z]:\\') {
    $ebootWsl = $ebootWsl -replace '^([a-zA-Z]):', { '/mnt/$($matches[1].ToLower())' } -replace '\\', '/'
}

# ------------------------------------------------------------ empacotamento com package.sh
$packageScript = $Root + '\ps4_test\package.sh'
if (-not (Test-Path -LiteralPath $packageScript)) {
    throw 'package.sh não encontrado em ' + $packageScript + ' (requer ps4_test/ configurado)'
}

$opensslLib = '~/.cache/orbis-ports/openssl11/lib'
if (-not (Test-Path -LiteralPath $opensslLib)) {
    $opensslLib = ''
}

$envCmd = ''
if ($opensslLib) {
    $envCmd = 'export LD_LIBRARY_PATH=' + $opensslLib + ' '
}
$envCmd += 'DOTNET_SYSTEM_GLOBALIZATION_INVARIANT=1 DOTNET_ROLL_FORWARD=Major; '

$wslCmd = $envCmd + 'cd ~/stadiumPS4/PokemonStadiumRecomp/ps4_test && bash package.sh ' + $Toolchain + ' ' + $BuildDir + ' ' + $ebootWsl

Write-Host ('Executando: ' + $wslCmd) -ForegroundColor Gray
Invoke-Wsl $wslCmd

# ------------------------------------------------------------ localiza o PKG gerado
$pkgPattern = $BuildDir + '/pkg-output/*.pkg'
$pkgFiles = Invoke-Wsl ('ls ' + $pkgPattern + ' 2>/dev/null | head -1')
if ([string]::IsNullOrWhiteSpace($pkgFiles)) {
    throw 'Nenhum PKG gerado em ' + $BuildDir + '/pkg-output/'
}

$pkgBuilt = $pkgFiles.Trim()

# ------------------------------------------------------------ persiste em output/
if ([string]::IsNullOrWhiteSpace($PkgName)) {
    $parts = $pkgBuilt.Split('/')
    $PkgName = $parts[$parts.Length - 1]
}

$dest = $OutputDir + '\' + $PkgName
Invoke-Wsl ('cp ' + $pkgBuilt + ' ' + $dest)

$pkgBuilt = $dest

Write-Host ('PKG pronto: ' + $pkgBuilt) -ForegroundColor Green
$hash = (Get-FileHash -LiteralPath $pkgBuilt -Algorithm SHA256).Hash.ToLower()
Write-Host ('  SHA-256: ' + $hash) -ForegroundColor Green

# ------------------------------------------------------------ envio best-effort
if ($NoSend) {
    Write-Host '-NoSend: envio pulado.' -ForegroundColor DarkGray
    exit 0
}

Write-Host ('Enviando ao PS4 (' + $Ps4Ip + ')...') -ForegroundColor Cyan
& powershell -ExecutionPolicy Bypass -File ($Root + '\_send_pkg_to_ps4.ps1') -PkgPath $pkgBuilt -Ps4Ip $Ps4Ip
$sendExit = $LASTEXITCODE

if ($sendExit -eq 0) {
    Write-Host 'Envio OK — instale pelo GoldHEN > Package Installer (fonte /data/pkg/).' -ForegroundColor Green
    if ($Listen) {
        $listener = $Root + '\_listen_klog.ps1'
        Start-Process powershell -ArgumentList '-ExecutionPolicy', 'Bypass', '-File', $listener, '-Ps4Ip', $Ps4Ip, '-RunSec', $ListenSec -WindowStyle Minimized
        Write-Host ('klog listener ativo por ' + $ListenSec + ' segundos — logs em logs\klog\') -ForegroundColor Green
    }
    exit 0
}

$warn = 'envio ao PS4 falhou (exit ' + $sendExit + ') — build OK, PKG disponível em output/.'
if ($StrictEnv) {
    Write-Host 'STRICT: ' + $warn + ' abortando.' -ForegroundColor Red
    exit 1
}
Write-Host 'AVISO: ' + $warn + ' (use -Strict para tratar como erro)' -ForegroundColor Yellow
exit 0