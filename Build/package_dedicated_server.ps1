param(
    [Parameter(Mandatory = $true)]
    [string]$SourceEngineRoot,
    [string]$ProjectPath = (Join-Path $PSScriptRoot "..\FourthCalamity.uproject"),
    [string]$OutputDir = (Join-Path $PSScriptRoot "..\Builds\WindowsServer")
)

$ErrorActionPreference = "Stop"

# Note: Dedicated Server targets require a source-built Unreal Engine 5.5 (EpicGames/UnrealEngine, tag 5.5.x).
$RunUAT = Join-Path $SourceEngineRoot "Engine\Build\BatchFiles\RunUAT.bat"
if (-not (Test-Path $RunUAT)) {
    throw "RunUAT.bat not found at '$RunUAT'. Building FourthCalamityServer requires a UE 5.5 source build."
}

$ResolvedProject = (Resolve-Path $ProjectPath).Path
New-Item -ItemType Directory -Force -Path $OutputDir | Out-Null

Write-Host "Packaging Fourth Calamity Dedicated Server (Win64 Development Server)..." -ForegroundColor Cyan
& $RunUAT BuildCookRun `
    -project="$ResolvedProject" `
    -noP4 `
    -platform=Win64 `
    -server -noclient `
    -serverconfig=Development `
    -target=FourthCalamityServer `
    -cook -allmaps -build -stage -pak -archive `
    -archivedirectory="$OutputDir" `
    -utf8output

if ($LASTEXITCODE -ne 0) {
    throw "Dedicated server BuildCookRun failed with exit code $LASTEXITCODE"
}

Write-Host "Dedicated server packaged successfully to: $OutputDir" -ForegroundColor Green
