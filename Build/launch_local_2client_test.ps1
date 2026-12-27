param(
    [string]$ServerExe = (Join-Path $PSScriptRoot "..\Builds\WindowsServer\WindowsServer\FourthCalamityServer.exe"),
    [string]$ClientExe = (Join-Path $PSScriptRoot "..\Builds\Windows\Windows\FourthCalamity.exe"),
    [int]$Port = 7777,
    [string]$MapName = "/Game/Maps/LV_Ashlands_Prototype"
)

$ErrorActionPreference = "Stop"

if (-not (Test-Path $ServerExe)) { throw "Server executable not found: $ServerExe" }
if (-not (Test-Path $ClientExe)) { throw "Client executable not found: $ClientExe" }

Write-Host "Launching headless dedicated server on UDP port $Port..." -ForegroundColor Cyan
Start-Process -FilePath $ServerExe -ArgumentList "$MapName", "-log", "-port=$Port"

Start-Sleep -Seconds 4

Write-Host "Launching Client 1 (127.0.0.1:$Port)..." -ForegroundColor Green
Start-Process -FilePath $ClientExe -ArgumentList "127.0.0.1:$Port", "-windowed", "-ResX=1280", "-ResY=720", "-WinX=40", "-WinY=40", "-log"

Start-Sleep -Seconds 2

Write-Host "Launching Client 2 (127.0.0.1:$Port)..." -ForegroundColor Green
Start-Process -FilePath $ClientExe -ArgumentList "127.0.0.1:$Port", "-windowed", "-ResX=1280", "-ResY=720", "-WinX=420", "-WinY=140", "-log"

Write-Host "2-client test started. Close the server and client windows when finished." -ForegroundColor Yellow
