param(
    [Parameter(Mandatory=$true)][string]$EngineRoot,
    [switch]$SkipBuild,
    [ValidateRange(1,120)][int]$TimeoutMinutes = 30
)
$ErrorActionPreference = 'Stop'
$Root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$Project = Join-Path $Root 'RagingRacer.uproject'
$Editor = Join-Path $EngineRoot 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$VersionFile = Join-Path $EngineRoot 'Engine\Build\Build.version'
if (-not (Test-Path -LiteralPath $Editor -PathType Leaf)) { throw "Editor command executable missing: $Editor" }
$Version = Get-Content -LiteralPath $VersionFile -Raw | ConvertFrom-Json
if ($Version.MajorVersion -ne 5 -or $Version.MinorVersion -ne 9) { throw "Expected UE 5.9; found $($Version.MajorVersion).$($Version.MinorVersion)" }
if (-not $SkipBuild) { & (Join-Path $PSScriptRoot 'Build-Editor.ps1') -EngineRoot $EngineRoot }
$Run = Join-Path $Root ('Saved\AutomationRuns\' + [Guid]::NewGuid().ToString('N'))
$Report = Join-Path $Run 'Report'
$Log = Join-Path $Run 'Editor.log'
New-Item -ItemType Directory -Path $Report -Force | Out-Null
$Arguments = @(
    ('"' + $Project + '"'),
    '-unattended','-nop4','-nosplash','-NullRHI','-nosound',
    '-stdout','-FullStdOutLogOutput',
    '"-ExecCmds=Automation RunTests RagingRacer."',
    '"-TestExit=Automation Test Queue Empty"',
    ('"-ReportExportPath=' + $Report + '"'),
    ('"-abslog=' + $Log + '"')
)
Write-Host "Running Unreal automation (timeout $TimeoutMinutes minutes). Log: $Log"
$Process = Start-Process -FilePath $Editor -ArgumentList $Arguments -WorkingDirectory $Root -PassThru
try {
    if (-not $Process.WaitForExit($TimeoutMinutes * 60000)) {
        Stop-Process -InputObject $Process -Force -ErrorAction SilentlyContinue
        throw "Unreal automation timed out. Inspect: $Log"
    }
    if ($Process.ExitCode -ne 0) {
        throw "Unreal automation exited $($Process.ExitCode). Log: $Log"
    }
} finally { $Process.Dispose() }
$Index = Join-Path $Report 'index.json'
if (-not (Test-Path -LiteralPath $Index -PathType Leaf)) { throw "No automation report: $Index" }
$Result = Get-Content -LiteralPath $Index -Raw | ConvertFrom-Json
. (Join-Path $PSScriptRoot 'Assert-AutomationReport.ps1')
$Declared = @(Get-RRDeclaredAutomationPaths -SourceRoot (Join-Path $Root 'Source\RagingRacer\Private\Tests'))
# Preserve the original minimum gate as well as requiring every current simple test.
$Count = Assert-RRAutomationReport -Result $Result -ReportPath $Index
$Count = Assert-RRAutomationReport -Result $Result -ReportPath $Index -RequiredPaths $Declared
Write-Host "PASS: $Count Unreal tests, including required demo regressions. Report: $Index"
