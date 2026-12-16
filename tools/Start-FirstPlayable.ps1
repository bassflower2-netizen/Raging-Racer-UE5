<#
.SYNOPSIS
Build and launch the local Desert first-playable candidate (not a packaged release).
.DESCRIPTION
Requires Windows x64, UE 5.9 and the C++ toolchain. Creates or validates
its own local start map using the Unreal Editor; no manual level setup.
Build is mandatory; -RunTests also executes the existing headless regression suite.
Starts in the local menu. A career save is opened only if the user chooses career. Every launch gets a separate log under Saved/DemoRuns.
-PrepareOnly builds and generates the map without opening a game window.
.EXAMPLE
powershell -NoProfile -File tools/Start-FirstPlayable.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9" -RunTests
#>
param(
    [Parameter(Mandatory=$true)][string]$EngineRoot,
    [switch]$RunTests,
    [switch]$PrepareOnly,
    [switch]$RunFullRace
)
$ErrorActionPreference = 'Stop'
if ($env:OS -ne 'Windows_NT' -or
    ($env:PROCESSOR_ARCHITECTURE -ne 'AMD64' -and $env:PROCESSOR_ARCHITEW6432 -ne 'AMD64')) {
    throw 'Use the Windows x64 development host.'
}
$Root = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
$EngineRoot = (Resolve-Path -LiteralPath $EngineRoot).Path
$Project = Join-Path $Root 'RagingRacer.uproject'
$Editor = Join-Path $EngineRoot 'Engine\Binaries\Win64\UnrealEditor.exe'
$VersionFile = Join-Path $EngineRoot 'Engine\Build\Build.version'
$Map = Join-Path $Root 'Content\Maps\FirstPlayableGenerated.umap'
$EditorCmd = Join-Path $EngineRoot 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$MapScript = Join-Path $PSScriptRoot 'Prepare-FirstPlayableMap.py'
foreach ($Required in @($Project,$Editor,$EditorCmd,$VersionFile,$MapScript)) {
    if (-not (Test-Path -LiteralPath $Required -PathType Leaf)) {
        throw "Required file not found: $Required"
    }
}
$Version = Get-Content -LiteralPath $VersionFile -Raw | ConvertFrom-Json
if ($Version.MajorVersion -ne 5 -or $Version.MinorVersion -ne 9) {
    throw "Expected UE 5.9; found $($Version.MajorVersion).$($Version.MinorVersion)"
}
& (Join-Path $PSScriptRoot 'Build-Editor.ps1') -EngineRoot $EngineRoot
$Run = Join-Path $Root ('Saved\DemoRuns\' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $Run -Force | Out-Null
$MapLog = Join-Path $Run 'PrepareMap.log'
Write-Host "Preparing generated start map. Log: $MapLog"
$PrepareArgs = @(
    ('"' + $Project + '"'),
    '-unattended','-nop4','-nosplash','-nosound',
    ('"-ExecutePythonScript=' + $MapScript + '"'),
    ('"-abslog=' + $MapLog + '"')
)
$Prepare = Start-Process -FilePath $EditorCmd -ArgumentList $PrepareArgs -WorkingDirectory $Root -PassThru
try {
    if (-not $Prepare.WaitForExit(900000)) {
        Stop-Process -InputObject $Prepare -Force -ErrorAction SilentlyContinue
        throw "Map preparation timed out after 15 minutes. Inspect: $MapLog. If a partial map exists, inspect it before retrying."
    }
    if ($Prepare.ExitCode -ne 0 -or
        -not (Test-Path -LiteralPath $MapLog -PathType Leaf) -or
        -not (Test-Path -LiteralPath $Map -PathType Leaf)) {
        throw "Map preparation failed (exit $($Prepare.ExitCode)). Inspect: $MapLog"
    }
} finally { $Prepare.Dispose() }
if (-not (Select-String -LiteralPath $MapLog -Pattern 'LogPython: RAGING_RACER_FIRST_PLAYABLE_MAP_READY' -SimpleMatch -Quiet)) {
    throw "Map bootstrap did not report success. Inspect: $MapLog"
}
if ($RunTests) {
    & (Join-Path $PSScriptRoot 'Test-Editor.ps1') -EngineRoot $EngineRoot -SkipBuild
    & (Join-Path $PSScriptRoot 'Test-StartupSmoke.ps1') -EngineRoot $EngineRoot
}
if ($RunFullRace) {
    & (Join-Path $PSScriptRoot 'Test-FullRaceSmoke.ps1') -EngineRoot $EngineRoot
}
if ($PrepareOnly) {
    Write-Host "Editor build and map preparation completed. Log: $MapLog"
    return
}
$Log = Join-Path $Run 'FirstPlayable.log'
$MapUrl = '/Game/Maps/FirstPlayableGenerated?DefinedWorld=P01?game=/Script/RagingRacer.GreyboxRaceMode'
Write-Host "Launching local menu. Free racing does not change career progress. Log: $Log"
Write-Host 'Controls: WASD / triggers + left stick; Space/RB brake; 1/2/3/4 or X/B/Y/A; Esc/View pause; R/Menu restart after finish.'
$Arguments = @(
    ('"' + $Project + '"'),
    $MapUrl,
    '-game','-windowed','-ResX=1280','-ResY=720','-nop4',
    ('"-abslog=' + $Log + '"')
)
$Process = Start-Process -FilePath $Editor -ArgumentList $Arguments -WorkingDirectory $Root -Wait -PassThru
if ($Process.ExitCode -ne 0) {
    throw "Standalone session exited $($Process.ExitCode). Inspect: $Log"
}
if (-not (Test-Path -LiteralPath $Log -PathType Leaf)) {
    throw "Standalone session produced no expected log: $Log"
}
. (Join-Path $PSScriptRoot 'Assert-InteractiveLaunch.ps1')
$Evidence = Get-RRInteractiveLaunchEvidence -LogPath $Log
$Evidence | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $Run 'LaunchEvidence.json') -Encoding UTF8
if ($Evidence.fixtureReadyObserved) {
    Write-Host "Race fixture initialized on: $($Evidence.worldsObserved -join ', '). Complete the manual smoke test."
} else {
    Write-Host 'Menu initialized and session exited normally; no race was started or verified.'
}
Write-Host 'This evidence does not certify rendered gameplay or race completion.'
