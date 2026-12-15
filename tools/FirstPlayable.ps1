<#
.SYNOPSIS
Local first-playable build assistant. No downloads or system changes.
#>
param(
    [ValidateSet('Menu','Check','Race','Tests','Package','PackageAndPlay','Build','ValidateAndPlay','FullRace')]
    [string]$Mode = 'Menu',
    [string]$EngineRoot
)
$ErrorActionPreference = 'Stop'
if ($env:OS -ne 'Windows_NT' -or
    ($env:PROCESSOR_ARCHITECTURE -ne 'AMD64' -and $env:PROCESSOR_ARCHITEW6432 -ne 'AMD64')) {
    throw 'Windows x64 development host required.'
}
$Root = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
$Run = Join-Path $Root ('Saved\FirstPlayableAssistant\' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $Run -Force | Out-Null
$Log = Join-Path $Run 'Assistant.log'

function Test-EngineRoot([string]$Path) {
    if ([string]::IsNullOrWhiteSpace($Path)) { return $false }
    try {
        foreach ($Relative in @('Engine\Build\Build.version',
            'Engine\Build\BatchFiles\Build.bat','Engine\Build\BatchFiles\RunUAT.bat',
            'Engine\Binaries\Win64\UnrealEditor.exe','Engine\Binaries\Win64\UnrealEditor-Cmd.exe')) {
            if (-not (Test-Path -LiteralPath (Join-Path $Path $Relative) -PathType Leaf)) { return $false }
        }
        $V = Get-Content -LiteralPath (Join-Path $Path 'Engine\Build\Build.version') -Raw | ConvertFrom-Json
        return ($V.MajorVersion -eq 5 -and $V.MinorVersion -eq 9)
    } catch { return $false }
}

function Find-EngineRoot {
    $Candidates = @($env:UE_ENGINE_ROOT, $env:UE_59_ROOT)
    if ($env:ProgramFiles) { $Candidates += (Join-Path $env:ProgramFiles 'Epic Games\UE_5.9') }
    if ($env:ProgramData) {
        $Manifest = Join-Path $env:ProgramData 'Epic\UnrealEngineLauncher\LauncherInstalled.dat'
        if (Test-Path -LiteralPath $Manifest -PathType Leaf) {
            try {
                $Data = Get-Content -LiteralPath $Manifest -Raw | ConvertFrom-Json
                $Candidates += @($Data.InstallationList | ForEach-Object { $_.InstallLocation })
            } catch { Write-Warning 'Epic installation manifest could not be read.' }
        }
    }
    foreach ($Key in @('HKLM:\SOFTWARE\EpicGames\Unreal Engine\5.9',
        'HKLM:\SOFTWARE\WOW6432Node\EpicGames\Unreal Engine\5.9')) {
        $Entry = Get-ItemProperty -LiteralPath $Key -ErrorAction SilentlyContinue
        if ($Entry) { $Candidates += $Entry.InstalledDirectory }
    }
    $Custom = Get-ItemProperty -LiteralPath 'HKCU:\Software\Epic Games\Unreal Engine\Builds' -ErrorAction SilentlyContinue
    if ($Custom) {
        $Candidates += @($Custom.PSObject.Properties | Where-Object { $_.Name -notlike 'PS*' } | ForEach-Object { $_.Value })
    }
    $Valid = @($Candidates | Where-Object { $_ -is [string] -and (Test-EngineRoot $_) } |
        ForEach-Object { (Resolve-Path -LiteralPath $_).Path.TrimEnd('\') } | Sort-Object -Unique)
    if ($Valid.Count -eq 1) { return $Valid[0] }
    if ($Valid.Count -gt 1) {
        Write-Host 'Multiple compatible UE installations found. Specify -EngineRoot explicitly:'
        $Valid | ForEach-Object { Write-Host "  $_" }
        throw 'Multiple matching Unreal Engine installations.'
    }
    throw 'UE 5.9 not found. Install via Epic or provide -EngineRoot with the full installation path.'
}

Start-Transcript -LiteralPath $Log | Out-Null
try {
    Write-Host 'RAGING RACER - FIRST PLAYABLE ASSISTANT'
    Write-Host "Checkout: $Root"
    Write-Host "Diagnostic log: $Log"
    if ($Mode -eq 'Menu') {
        Write-Host '1 - Voraussetzungen pruefen'
        Write-Host '2 - Erstes Testrennen starten (Editor-Standalone)'
        Write-Host '3 - Kompilieren und automatisierte Tests'
        Write-Host '4 - Windows-EXE erstellen'
        Write-Host '5 - Windows-EXE erstellen und starten'
        Write-Host '6 - Nur C++ kompilieren (ohne Map und Tests)'
        Write-Host '7 - Kompilieren, alle Tests ausfuehren und erstes Rennen starten'
        Write-Host '8 - Vollstaendiger automatisierter Drei-Runden-Test (ohne Grafik)'
        Write-Host '0 - Beenden'
        $Choice = Read-Host 'Auswahl'
        switch ($Choice) {
            '1' { $Mode = 'Check' }
            '2' { $Mode = 'Race' }
            '3' { $Mode = 'Tests' }
            '4' { $Mode = 'Package' }
            '5' { $Mode = 'PackageAndPlay' }
            '6' { $Mode = 'Build' }
            '7' { $Mode = 'ValidateAndPlay' }
            '8' { $Mode = 'FullRace' }
            '0' { return }
            default { throw 'Invalid menu selection.' }
        }
    }
    if ($EngineRoot) {
        if (-not (Test-EngineRoot $EngineRoot)) { throw "Invalid or incomplete UE 5.9 installation: $EngineRoot" }
        $EngineRoot = (Resolve-Path -LiteralPath $EngineRoot).Path
    } else { $EngineRoot = Find-EngineRoot }
    $V = Get-Content -LiteralPath (Join-Path $EngineRoot 'Engine\Build\Build.version') -Raw | ConvertFrom-Json
    Write-Host "Engine: $EngineRoot ($($V.MajorVersion).$($V.MinorVersion).$($V.PatchVersion))"
    $ProgramFilesX86 = [Environment]::GetEnvironmentVariable('ProgramFiles(x86)')
    if ($ProgramFilesX86) {
        $VsWhere = Join-Path $ProgramFilesX86 'Microsoft Visual Studio\Installer\vswhere.exe'
        if (Test-Path -LiteralPath $VsWhere -PathType Leaf) {
            $Vs = @(& $VsWhere -all -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath)
            if ($LASTEXITCODE -ne 0 -or $Vs.Count -eq 0) {
                Write-Warning 'vswhere found no Visual Studio installation with x64 C++ tools. UBT must verify the compiler.'
            } else { $Vs | ForEach-Object { Write-Host "Visual Studio C++: $_" } }
        } else { Write-Warning 'vswhere not found. Install compatible Visual Studio C++ tools if the build fails.' }
    }
    $Sdk = Get-ItemProperty -LiteralPath 'HKLM:\SOFTWARE\Microsoft\Windows Kits\Installed Roots' -ErrorAction SilentlyContinue
    if (-not $Sdk -or -not $Sdk.KitsRoot10) { Write-Warning 'Windows SDK registry entry not found. UBT must verify SDK availability.' }
    else { Write-Host "Windows SDK root: $($Sdk.KitsRoot10)" }
    $Drive = (Get-Item -LiteralPath $Root).PSDrive
    if ($null -ne $Drive.Free) {
        Write-Host ('Free project drive space: {0:N1} GiB' -f ($Drive.Free / 1GB))
        if ($Drive.Free -lt 30GB) { Write-Warning 'Less than 30 GiB free; build and packaging may require more.' }
    }
    if ((Test-Path -LiteralPath (Join-Path $Root '.git')) -and (Get-Command git -ErrorAction SilentlyContinue)) {
        & git -C $Root rev-parse HEAD
        if ($LASTEXITCODE -ne 0) { Write-Warning 'Could not identify git revision.' }
    }
    if ($Mode -eq 'Check') {
        Write-Host 'Discovery completed. Compiler and runtime have not been verified.'
        return
    }
    if (Get-Process -Name UnrealEditor,UnrealEditor-Cmd -ErrorAction SilentlyContinue) {
        throw 'Close running Unreal Editor processes before building. No process has been terminated automatically.'
    }
    switch ($Mode) {
        'Build' { & (Join-Path $PSScriptRoot 'Build-Editor.ps1') -EngineRoot $EngineRoot }
        'Race' { & (Join-Path $PSScriptRoot 'Start-FirstPlayable.ps1') -EngineRoot $EngineRoot }
        'Tests' { & (Join-Path $PSScriptRoot 'Start-FirstPlayable.ps1') -EngineRoot $EngineRoot -PrepareOnly -RunTests }
        'ValidateAndPlay' { & (Join-Path $PSScriptRoot 'Start-FirstPlayable.ps1') -EngineRoot $EngineRoot -RunTests }
        'FullRace' { & (Join-Path $PSScriptRoot 'Start-FirstPlayable.ps1') -EngineRoot $EngineRoot -PrepareOnly -RunTests -RunFullRace }
        'Package' { & (Join-Path $PSScriptRoot 'Package-FirstPlayable.ps1') -EngineRoot $EngineRoot -RunTests }
        'PackageAndPlay' { & (Join-Path $PSScriptRoot 'Package-FirstPlayable.ps1') -EngineRoot $EngineRoot -RunTests -LaunchAfterPackage }
    }
    Write-Host 'Selected operation completed. See acceptance checklist for remaining manual verification.'
} catch {
    Write-Host "ERROR: $($_.Exception.Message)" -ForegroundColor Red
    Write-Host "Assistant log: $Log"
    throw
} finally {
    Stop-Transcript | Out-Null
}
