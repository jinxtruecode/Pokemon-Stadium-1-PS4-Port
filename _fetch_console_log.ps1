<#
.SYNOPSIS
    _fetch_console_log.ps1 — Baixa o arquivo de log de probe do PS4 via FTP.

.DESCRIPTION
    O servidor klog do GoldHEN (TCP 3232) não tem replay e derruba o stream
    quando o Wi-Fi do console blipa, então um listener ao vivo pode perder a
    janela interessante. Cada probe também escreve sua saída em um arquivo
    remoto no console (best effort). Este script busca esse arquivo após a
    execução, então o log chega mesmo que toda captura ao vivo tenha sido
    perdida.

    Destino do download: logs\console\gate_log_yyyyMMdd_HHmmss.txt
    Imprime a contagem de linhas, as últimas N linhas e o SHA-256 do arquivo.

    Uso:
        powershell -ExecutionPolicy Bypass -File _fetch_console_log.ps1 -Ps4Ip <PS4_IP>
        powershell -ExecutionPolicy Bypass -File _fetch_console_log.ps1 -Ps4Ip <PS4_IP> -RemotePath /data/gate_log.txt -OutDir logs\console

    Códigos de saída:
        0  arquivo baixado
        1  falha de transporte/credencial (console desligado, sem FTP, IP errado, firewall)
        3  o arquivo remoto não existe ainda

    PS4: precisa do GoldHEN rodando com seu servidor FTP (porta padrão 2121,
    anônimo, sem senha).
#>
param(
    # IP do PS4 na rede local (exemplo: 192.168.x.x)
    [string]$Ps4Ip = "<PS4_IP>",

    # Porta do FTP do GoldHEN
    [int]$FtpPort = 2121,

    # Arquivo a ser buscado do console
    [string]$RemotePath = "/data/gate_log.txt",

    # Pasta local para as cópias baixadas
    [string]$OutDir = (Join-Path $PSScriptRoot "logs\console"),

    # Quantas linhas finais imprimir
    [int]$TailLines = 30
)

$ErrorActionPreference = "Stop"

if (-not (Test-Path -LiteralPath $OutDir)) {
    New-Item -ItemType Directory -Path $OutDir -Force | Out-Null
}

$sessionId = Get-Date -Format "yyyyMMdd_HHmmss"
$remoteName = [IO.Path]::GetFileName($RemotePath)
$remoteBase = [IO.Path]::GetFileNameWithoutExtension($remoteName)
$remoteExt = [IO.Path]::GetExtension($remoteName)
$localFile = Join-Path $OutDir "${remoteBase}_$sessionId$remoteExt"
$uri = "ftp://$Ps4Ip`:$FtpPort$RemotePath"

Write-Host "=== _fetch_console_log.ps1: PS4 $Ps4Ip ===" -ForegroundColor Cyan
Write-Host "Arquivo remoto: $RemotePath" -ForegroundColor Gray
Write-Host "Destino local: $localFile" -ForegroundColor Gray

try {
    $req = [Net.FtpWebRequest]::Create($uri)
    $req.Method = [Net.WebRequestMethods+Ftp]::DownloadFile
    $req.UseBinary = $true
    $req.UsePassive = $true
    $req.Timeout = 30000

    $resp = $req.GetResponse()
    $stream = $resp.GetResponseStream()
    $fs = [IO.File]::Create($localFile)
    $buf = New-Object byte[] (1MB)
    while (($n = $stream.Read($buf, 0, $buf.Length)) -gt 0) {
        $fs.Write($buf, 0, $n)
    }
    $fs.Close()
    $stream.Close()
    $resp.Close()

    $size = (Get-Item -LiteralPath $localFile).Length
    $sizeMb = [math]::Round($size / 1MB, 1)
    $hash = (Get-FileHash -LiteralPath $localFile -Algorithm SHA256).Hash.ToLower()

    Write-Host "OK: $remoteName ($sizeMb MB) baixado." -ForegroundColor Green
    Write-Host "  SHA-256: $hash" -ForegroundColor Green

    # Imprime as últimas linhas
    $lines = Get-Content -LiteralPath $localFile -Tail $TailLines
    Write-Host "--- Últimas $TailLines linhas ---" -ForegroundColor Gray
    $lines | ForEach-Object { Write-Host $_ }

    exit 0
}
catch {
    $ex = $_.Exception
    $msgs = @($ex.Message)
    while ($ex.InnerException) { $ex = $ex.InnerException; $msgs += $ex.Message }
    $all = ($msgs -join " | ")

    if ($all -match '(?i)550|not found|no such file') {
        Write-Host "Arquivo remoto não existe ainda: $RemotePath" -ForegroundColor Yellow
        exit 3
    }

    Write-Host "FALHOU: $all" -ForegroundColor Red
    Write-Host "Verifique: PS4 ligado, GoldHEN com FTP ativo, IP $Ps4Ip correto, firewall da porta $FtpPort." -ForegroundColor Yellow
    exit 1
}