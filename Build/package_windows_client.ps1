param(
    [string]$EngineRoot = "C:\Program Files\Epic Games\UE_5.5",
    [string]$ProjectPath = (Join-Path $PSScriptRoot "..\FourthCalamity.uproject"),
    [string]$OutputDir = (Join-Path $PSScriptRoot "..\Builds\Windows")
)

$ErrorActionPreference = "Stop"

$RunUAT = Join-Path $EngineRoot "Engine\Build\BatchFiles\RunUAT.bat"
if (-not (Test-Path $RunUAT)) {
    throw "RunUAT.bat not found at '$RunUAT'. Pass -EngineRoot pointing to your Unreal Engine 5.5 install."
}

$ResolvedProject = (Resolve-Path $ProjectPath).Path
New-Item -ItemType Directory -Force -Path $OutputDir | Out-Null

Write-Host "Packaging Fourth Calamity (Win64 Development Client)..." -ForegroundColor Cyan
& $RunUAT BuildCookRun `
    -project="$ResolvedProject" `
    -noP4 `
    -platform=Win64 `
    -clientconfig=Development `
    -target=FourthCalamity `
    -cook -allmaps -build -stage -pak -archive `
    -archivedirectory="$OutputDir" `
    -utf8output

if ($LASTEXITCODE -ne 0) {
    throw "BuildCookRun failed with exit code $LASTEXITCODE"
}

Write-Host "Windows client packaged successfully to: $OutputDir" -ForegroundColor Green
