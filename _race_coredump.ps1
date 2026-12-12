<#
.SYNOPSIS
    _race_coredump.ps1 — Corrida contra o Crash Reporter do PS4 para salvar o coredump.

.DESCRIPTION
    Quando o app crasha, o sistema cria um diretório de coredump em
    /user/data/sce_coredumps/<TITLE_ID>_<timestamp>/ e o Crash Reporter do PS4
    apaga o conteúdo após a tentativa de upload falhar (janela ~15-40s).
    Este script faz polling do diretório via FTP e baixa TUDO do coredump assim
    que aparece.

    Uso: powershell -ExecutionPolicy Bypass -File _race_coredump.ps1 -Ps4Ip <PS4_IP> [-WatchSec 180]

    PS4: precisa do GoldHEN rodando com seu servidor FTP (porta padrão 2121,
    anônimo, sem senha).
#>
param(
    # IP do PS4 na rede local (exemplo: 192.168.x.x)
    [string]$Ps4Ip = "<PS4_IP>",

    # Porta do FTP do GoldHEN
    [int]$FtpPort = 2121,

    # Segundos de observação (0 = até Ctrl+C)
    [int]$WatchSec = 180,

    # Raiz local para salvar coredumps baixados
    [string]$OutRoot = (Join-Path $PSScriptRoot "logs\coredumps")
)

$ErrorActionPreference = "Continue"

if (-not (Test-Path -LiteralPath $OutRoot)) {
    New-Item -ItemType Directory -Path $OutRoot -Force | Out-Null
}

function New-FtpReq([string]$uri, [string]$method) {
    $req = [Net.FtpWebRequest]::Create($uri)
    $req.Method = $method
    $req.UseBinary = $true
    $req.UsePassive = $true
    $req.Timeout = 8000
    return $req
}

function Get-FtpListing([string]$dir) {
    try {
        $req = New-FtpReq "ftp://${Ps4Ip}:${FtpPort}${dir}" ([Net.WebRequestMethods+Ftp]::ListDirectory)
        $resp = $req.GetResponse()
        $sr = New-Object IO.StreamReader($resp.GetResponseStream())
        $items = @()
        while (-not $sr.EndOfStream) { $items += $sr.ReadLine() }
        $resp.Close()
        return $items
    } catch {
        return @()
    }
}

function Download-FtpFile([string]$remoteUri, [string]$localPath) {
    try {
        $req = New-FtpReq $remoteUri ([Net.WebRequestMethods+Ftp]::DownloadFile)
        $resp = $req.GetResponse()
        $stream = $resp.GetResponseStream()
        $fs = [IO.File]::Create($localPath)
        $buf = New-Object byte[] (1MB)
        while (($n = $stream.Read($buf, 0, $buf.Length)) -gt 0) {
            $fs.Write($buf, 0, $n)
        }
        $fs.Close()
        $stream.Close()
        $resp.Close()
        return $true
    } catch {
        return $false
    }
}

$sessionId = Get-Date -Format "yyyyMMdd_HHmmss"
$runSw = [Diagnostics.Stopwatch]::StartNew()
$seen = @{}

Write-Host "=== _race_coredump.ps1: PS4 $Ps4Ip ===" -ForegroundColor Cyan
Write-Host "Observando /user/data/sce_coredumps/ por ${WatchSeg}s..." -ForegroundColor Gray

$coredumpDir = "/user/data/sce_coredumps/"

while ($true) {
    if ($WatchSec -gt 0 -and $runSw.Elapsed.TotalSeconds -ge $WatchSec) {
        Write-Host "Tempo esgotado ($WatchSeg s), encerrando." -ForegroundColor DarkGray
        break
    }

    $dirs = Get-FtpListing $coredumpDir
    foreach ($d in $dirs) {
        if ($d -match 'BREW|NP|CUSA|PCSB') {
            $dirPath = "$coredumpDir$d"
            if (-not $seen.ContainsKey($dirPath)) {
                $seen[$dirPath] = $true
                Write-Host "Coredump detectado: $d" -ForegroundColor Green

                $sessionDir = Join-Path $OutRoot "$d\_$sessionId"
                New-Item -ItemType Directory -Path $sessionDir -Force | Out-Null

                $files = Get-FtpListing $dirPath
                foreach ($f in $files) {
                    $remoteFile = "$dirPath/$f"
                    $localFile = Join-Path $SessionDir $f
                    if (Download-FtpFile $remoteFile $localFile) {
                        Write-Host "  Baixado: $f" -ForegroundColor Gray
                    }
                }
            }
        }
    }

    Start-Sleep -Seconds 2
}