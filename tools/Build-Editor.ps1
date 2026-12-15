param(
    [Parameter(Mandatory=$true)][string]$EngineRoot
)
$ErrorActionPreference = 'Stop'
$Project = (Resolve-Path (Join-Path $PSScriptRoot '..\RagingRacer.uproject')).Path
$Build = Join-Path $EngineRoot 'Engine\Build\BatchFiles\Build.bat'
if (-not (Test-Path -LiteralPath $Build -PathType Leaf)) { throw "Unreal Build.bat not found: $Build" }
$VersionFile = Join-Path $EngineRoot 'Engine\Build\Build.version'
$Version = Get-Content -LiteralPath $VersionFile -Raw | ConvertFrom-Json
if ($Version.MajorVersion -ne 5 -or $Version.MinorVersion -ne 7) { throw "Expected UE 5.7; found $($Version.MajorVersion).$($Version.MinorVersion)" }
& $Build RagingRacerEditor Win64 Development "-Project=$Project" -WaitMutex
if ($LASTEXITCODE -ne 0) { throw "Editor build failed: $LASTEXITCODE" }
