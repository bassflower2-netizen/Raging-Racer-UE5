<#
.SYNOPSIS
Build a local Win64 Development package of the first-playable candidate.
.DESCRIPTION
Requires UE 5.9 and the Windows x64 C++ toolchain. The editor build and
generated startup map are prepared first. Each package uses a fresh archive
directory under Saved/FirstPlayablePackages. No upload or release is performed.
.EXAMPLE
powershell -NoProfile -File tools/Package-FirstPlayable.ps1 -EngineRoot "C:\Program Files\Epic Games\UE_5.9" -RunTests
#>
param(
    [Parameter(Mandatory=$true)][string]$EngineRoot,
    [switch]$RunTests,
    [switch]$LaunchAfterPackage
)
$ErrorActionPreference = 'Stop'
if ($env:OS -ne 'Windows_NT' -or
    ($env:PROCESSOR_ARCHITECTURE -ne 'AMD64' -and $env:PROCESSOR_ARCHITEW6432 -ne 'AMD64')) {
    throw 'Use the Windows x64 development host.'
}
$Root = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
$EngineRoot = (Resolve-Path -LiteralPath $EngineRoot).Path
$Project = Join-Path $Root 'RagingRacer.uproject'
$UAT = Join-Path $EngineRoot 'Engine\Build\BatchFiles\RunUAT.bat'
if (-not (Test-Path -LiteralPath $UAT -PathType Leaf)) {
    throw "RunUAT.bat missing: $UAT"
}
& (Join-Path $PSScriptRoot 'Start-FirstPlayable.ps1') -EngineRoot $EngineRoot -PrepareOnly -RunTests:$RunTests
$Run = Join-Path $Root ('Saved\FirstPlayablePackages\' + [Guid]::NewGuid().ToString('N'))
$Archive = Join-Path $Run 'Archive'
New-Item -ItemType Directory -Path $Archive | Out-Null
$ArgsUAT = @(
    'BuildCookRun', "-project=$Project", '-noP4','-unattended','-utf8output',
    '-platform=Win64','-clientconfig=Development',
    '-build','-cook','-stage','-pak','-package','-prereqs','-archive',
    '-map=/Game/Maps/FirstPlayableGenerated', "-archivedirectory=$Archive"
)
Write-Host "Packaging Win64 Development into $Archive"
. (Join-Path $PSScriptRoot 'NativeBuildLog.ps1')
. (Join-Path $PSScriptRoot 'SourceFingerprint.ps1')
$SourceBefore = Get-RRSourceFingerprint -ProjectRoot $Root
$SourceBefore | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $Run 'SourceFingerprint.json') -Encoding UTF8
Invoke-RRLoggedNative -Executable $UAT -Arguments $ArgsUAT -LogPath (Join-Path $Run 'PackageConsole.log')
$SourceAfter = Get-RRSourceFingerprint -ProjectRoot $Root
if ($SourceBefore.sha256 -ne $SourceAfter.sha256) { throw 'Native build inputs changed during packaging; repeat the package.' }
$Launchers = @(Get-ChildItem -LiteralPath $Archive -Filter 'RagingRacer.exe' -File -Recurse |
    Where-Object { $_.Directory.Name -in @('Windows','WindowsNoEditor') -or $_.Directory.FullName -eq $Archive })
if ($Launchers.Count -ne 1 -or $Launchers[0].Length -le 0) {
    throw "Expected exactly one nonempty root game launcher in $Archive"
}
$Launcher = $Launchers[0]
$GameRoot = $Launcher.Directory.FullName
$Binaries = Join-Path $GameRoot 'RagingRacer\Binaries\Win64'
$Content = Join-Path $GameRoot 'RagingRacer\Content\Paks'
if (-not (Test-Path -LiteralPath $Binaries -PathType Container) -or
    -not (Test-Path -LiteralPath $Content -PathType Container)) {
    throw "Missing packaged binary or cooked content directory: $GameRoot"
}
$GameBinaries = @(Get-ChildItem -LiteralPath $Binaries -File -Filter 'RagingRacer*.exe' | Where-Object Length -gt 0)
$Paks = @(Get-ChildItem -LiteralPath $Content -File -Filter '*.pak' | Where-Object Length -gt 0)
if ($GameBinaries.Count -lt 1 -or $Paks.Count -lt 1) {
    throw 'Missing nonempty game executable or cooked pak file.'
}
$Manifest = [ordered]@{
    sourceFingerprint = $SourceAfter
    configuration = 'Development'
    platform = 'Win64'
    map = '/Game/Maps/FirstPlayableGenerated'
    launcher = $Launcher.FullName
    packagedUtc = [DateTime]::UtcNow.ToString('o')
    launcherSha256 = (Get-FileHash -LiteralPath $Launcher.FullName -Algorithm SHA256).Hash
    runtimeVerified = $false
}
$Manifest | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $Run 'PackageManifest.json') -Encoding UTF8
Write-Host "Package structure checks passed: $($Launcher.FullName)"
Write-Host 'Keep the complete packaged directory together. Run the EXE outside the editor and complete docs/FIRST_PLAYABLE.md before marking the demo playable.'

if ($LaunchAfterPackage) {
    $RuntimeLog = Join-Path $Run 'PackagedGame.log'
    Write-Host "Launching the newly built EXE. Runtime log: $RuntimeLog"
    $Game = Start-Process -FilePath $Launcher.FullName -WorkingDirectory $GameRoot -ArgumentList @(
        '-windowed','-ResX=1280','-ResY=720',('"-abslog=' + $RuntimeLog + '"')
    ) -Wait -PassThru
    if ($Game.ExitCode -ne 0) { throw "Packaged game exited $($Game.ExitCode). Inspect: $RuntimeLog" }
    if (-not (Test-Path -LiteralPath $RuntimeLog -PathType Leaf)) { throw "Missing runtime log: $RuntimeLog" }
    . (Join-Path $PSScriptRoot 'Assert-InteractiveLaunch.ps1')
    $Evidence = Get-RRInteractiveLaunchEvidence -LogPath $RuntimeLog
    $Manifest['menuReadyObserved'] = $Evidence.menuReadyObserved
    $Manifest['fixtureReadyObserved'] = $Evidence.fixtureReadyObserved
    $Manifest['worldsObserved'] = $Evidence.worldsObserved
    $Manifest['runtimeLog'] = $RuntimeLog
    $Manifest | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $Run 'PackageManifest.json') -Encoding UTF8
    if ($Evidence.fixtureReadyObserved) {
        Write-Host "Packaged race initialized on: $($Evidence.worldsObserved -join ', '). Manual acceptance required."
    } else {
        Write-Host 'Packaged menu initialized; no race was started or verified.'
    }
}
