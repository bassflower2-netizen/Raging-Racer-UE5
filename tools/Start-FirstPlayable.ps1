<#
.SYNOPSIS
Build and launch the local Desert first-playable candidate (not a packaged release).
.DESCRIPTION
Requires Windows x64, UE 5.7, C++ toolchain and a locally saved empty
Content/Maps/Development.umap. See docs/BUILD.md for the one-time map setup.
Build is mandatory; -RunTests also executes the existing headless regression suite.
No career save is opened. Every launch gets a separate log under Saved/DemoRuns.
.EXAMPLE
powershell -NoProfile -File tools/Start-FirstPlayable.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.7" -RunTests
#>
param(
    [Parameter(Mandatory=$true)][string]$EngineRoot,
    [switch]$RunTests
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
$Map = Join-Path $Root 'Content\Maps\Development.umap'
foreach ($Required in @($Project,$Editor,$VersionFile)) {
    if (-not (Test-Path -LiteralPath $Required -PathType Leaf)) {
        throw "Required file not found: $Required"
    }
}
$Version = Get-Content -LiteralPath $VersionFile -Raw | ConvertFrom-Json
if ($Version.MajorVersion -ne 5 -or $Version.MinorVersion -ne 7) {
    throw "Expected UE 5.7; found $($Version.MajorVersion).$($Version.MinorVersion)"
}
if (-not (Test-Path -LiteralPath $Map -PathType Leaf)) {
    throw 'Missing local Development.umap. Open RagingRacer.uproject after building with Build-Editor.ps1, create an Empty Level, save as /Game/Maps/Development, inherit GreyboxRaceMode (or set it explicitly), then close the editor and rerun. See docs/BUILD.md.'
}
if ($RunTests) {
    & (Join-Path $PSScriptRoot 'Test-Editor.ps1') -EngineRoot $EngineRoot
} else {
    & (Join-Path $PSScriptRoot 'Build-Editor.ps1') -EngineRoot $EngineRoot
}
$Run = Join-Path $Root ('Saved\DemoRuns\' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $Run -Force | Out-Null
$Log = Join-Path $Run 'FirstPlayable.log'
$MapUrl = '/Game/Maps/Development?DefinedWorld=P01?game=/Script/RagingRacer.GreyboxRaceMode'
Write-Host "Launching Desert development race. No career progression. Log: $Log"
Write-Host 'Controls: WASD / triggers + left stick; Space brake; 1/2/3/4 or X/B/Y/A; R/Menu restart after finish.'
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
Write-Host "Process exited normally. This does not certify race playability. Inspect the log and complete the manual smoke test."
