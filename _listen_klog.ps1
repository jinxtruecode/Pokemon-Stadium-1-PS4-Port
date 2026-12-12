<#
.SYNOPSIS
    _listen_klog.ps1 — Listener confiável para o stream klog do PS4 (servidor klog do
    GoldHEN, TCP 3232).

.DESCRIPTION
    Conecta ao servidor klog do GoldHEN e grava o stream em arquivos de sessão
    dentro do projeto, para que builds e agentes possam ler logs do console
    diretamente.

    - Um arquivo por sessão de conexão: logs\klog\klog_yyyyMMdd_HHmmss.log
    - Reconecta sozinho (reboot do console, HEN recarregado, blip de Wi-Fi).
    - Flush imediato: o arquivo pode ser lido em tempo real enquanto o teste roda.
    - Decodificação Latin-1 (byte fiel ao que o console emite).
    - Instância única por máquina: um mutex nomeado impede que uma segunda cópia
      roube a conexão (o servidor klog do GoldHEN atende UM cliente por vez).

    Uso:
        powershell -ExecutionPolicy Bypass -File _listen_klog.ps1 -Ps4Ip <PS4_IP>
        powershell -ExecutionPolicy Bypass -File _listen_klog.ps1 -Ps4Ip <PS4_IP> -RunSec 600 -Quiet
        powershell -ExecutionPolicy Bypass -File _listen_klog.ps1 -Uninstall

    Notas:
    - O servidor klog do GoldHEN aceita UM cliente por vez. Feche PuTTY ou qualquer
      outro segurando a porta 3232 antes de usar este script.
    - Ctrl+C para parar, ou use -RunSec N para sessão limitada.
    - -Raw desativa o prefixo de timestamp por linha (timestamps estão LIGADOS por padrão).
#>
param(
    # IP do PS4 na rede local (exemplo: 192.168.x.x)
    [string]$Ps4Ip = "<PS4_IP>",

    # Porta do servidor klog do GoldHEN
    [int]$KlogPort = 3232,

    # Onde os arquivos de sessão são gravados
    [string]$OutDir = (Join-Path $PSScriptRoot "logs\klog"),

    # Segundos para rodar (0 = até Ctrl+C)
    [int]$RunSec = 0,

    # Segundos entre tentativas de reconexão
    [int]$ReconnectSec = 1,

    # Não espelha as linhas no console (apenas grava os arquivos)
    [switch]$Quiet,

    # Filtra linhas "scePadClose failed" (ruído do sistema, não útil para análise de FPS)
    [switch]$SkipPadClose,

    # Desativa o prefixo de timestamp por linha (timestamps estão LIGADOS por padrão)
    [switch]$Raw
)

$ErrorActionPreference = "Stop"
$Root = $PSScriptRoot

if (-not (Test-Path -LiteralPath $OutDir)) {
    New-Item -ItemType Directory -Path $OutDir -Force | Out-Null
}

$mutexName = "Global\_ps4klog_listener"
$mutexCreated = $false
$mutex = [System.Threading.Mutex]::new($false, $mutexName, [ref]$mutexCreated)
if (-not $mutex.WaitOne(0)) {
    Write-Host "Outro listener já está rodando (mutex $mutexName ocupado)." -ForegroundColor Yellow
    exit 1
}

try {
    $sessionId = Get-Date -Format "yyyyMMdd_HHmmss"
    $logFile = Join-Path $OutDir "klog_$sessionId.log"
    $runSw = [Diagnostics.Stopwatch]::StartNew()

    Write-Host "=== _listen_klog.ps1: PS4 $Ps4Ip porta $KlogPort ===" -ForegroundColor Cyan
    Write-Host "Gravando em: $logFile" -ForegroundColor Gray
    Write-Host "Pressione Ctrl+C para parar." -ForegroundColor DarkGray

    while ($true) {
        if ($RunSec -gt 0 -and $runSw.Elapsed.TotalSeconds -ge $RunSec) {
            Write-Host "Tempo esgotado ($RunSeg s), encerrando." -ForegroundColor DarkGray
            break
        }

        try {
            $client = New-Object System.Net.Sockets.TcpClient
            $client.Connect($Ps4Ip, $KlogPort)
            $stream = $client.GetStream()
            $buf = New-Object byte[] 16384
            $enc = [Text.Encoding]::GetEncoding(28591) # Latin-1

            $sessionStart = Get-Date
            if (-not $Quiet) {
                Write-Host "Conectado ao klog ($sessionStart)." -ForegroundColor Green
            }

            $header = "=== klog session started $sessionStart -> ${Ps4Ip}:${KlogPort} ==="
            $encBytes = $enc.GetBytes($header + "`n")
            $fs = [IO.File]::OpenWrite($logFile)
            $fs.Seek(0, [IO.SeekOrigin]::End)
            $fs.Write($encBytes, 0, $encBytes.Length)
            $fs.Close()

            while ($client.Connected) {
                if ($RunSec -gt 0 -and $runSw.Elapsed.TotalSeconds -ge $RunSec) { break }
                if (-not $stream.DataAvailable) {
                    Start-Sleep -Milliseconds 100
                    continue
                }
                $n = $stream.Read($buf, 0, $buf.Length)
                if ($n -le 0) { break }
                $text = $enc.GetString($buf, 0, $n)
                
                # Filtro de ruído: pular linhas "scePadClose failed" se solicitado
                if ($SkipPadClose -and $text -like "*scePadClose failed*") {
                    continue
                }
                
                if (-not $Quiet) { Write-Host $text -NoNewline }
                $fs = [IO.File]::OpenWrite($logFile)
                $fs.Seek(0, [IO.SeekOrigin]::End)
                $fs.Write($buf, 0, $n)
                $fs.Close()
            }
        }
        catch {
            if (-not $Quiet) {
                Write-Host "Conexão perdida: $($_.Exception.Message). Reconectando em $ReconnectSeg s..." -ForegroundColor Yellow
            }
            Start-Sleep -Seconds $ReconnectSec
        }
        finally {
            if ($client) { $client.Close() }
            if ($stream) { $stream.Dispose() }
        }

        if ($RunSec -gt 0 -and $runSw.Elapsed.TotalSeconds -ge $RunSec) { break }
    }
}
finally {
    $mutex.ReleaseMutex()
}