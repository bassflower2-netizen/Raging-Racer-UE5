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
. (Join-Path $PSScriptRoot 'NativeBuildLog.ps1')
$Run = Join-Path (Split-Path -Parent $Project) ('Saved\EditorBuilds\' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $Run -Force | Out-Null
$Log = Join-Path $Run 'BuildConsole.log'
Invoke-RRLoggedNative -Executable $Build -Arguments @(
    'RagingRacerEditor','Win64','Development',"-Project=$Project",'-WaitMutex'
) -LogPath $Log
