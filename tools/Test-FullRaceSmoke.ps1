# Optional complete three-lap engine regression. No rendering, no manual input.
param(
    [Parameter(Mandatory=$true)][string]$EngineRoot,
    [ValidateRange(1,60)][int]$TimeoutMinutes=30,
    [ValidateSet('P01','P02','P03','P04','P05','P06','P07','P08','P09','P10','P11','P12')][string]$World='P01'
)
$ErrorActionPreference = 'Stop'
$Root = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
$Project = Join-Path $Root 'RagingRacer.uproject'
$Editor = Join-Path $EngineRoot 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$Map = Join-Path $Root 'Content\Maps\FirstPlayableGenerated.umap'
foreach ($Path in @($Project,$Editor,$Map)) {
    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { throw "Required file missing: $Path" }
}
$Run = Join-Path $Root ('Saved\FullRaceSmoke\' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $Run -Force | Out-Null
$Log = Join-Path $Run 'FullRaceSmoke.log'
$Arguments = @(
    ('"' + $Project + '"'),
    ("/Game/Maps/FirstPlayableGenerated?DefinedWorld=$World`?game=/Script/RagingRacer.GreyboxRaceMode"),
    '-game','-NullRHI','-unattended','-nosound','-nop4','-nosplash','-RRFullRaceSmoke',
    ('"-abslog=' + $Log + '"')
)
Write-Host "Running full Unreal race smoke ($World): $Log"
$Process = Start-Process -FilePath $Editor -ArgumentList $Arguments -WorkingDirectory $Root -PassThru
try {
    if (-not $Process.WaitForExit($TimeoutMinutes*60000)) {
        Stop-Process -InputObject $Process -Force -ErrorAction SilentlyContinue
        throw "Full race smoke timed out. Log: $Log"
    }
    if ($Process.ExitCode -ne 0) { throw "Full race smoke exited $($Process.ExitCode). Log: $Log" }
    if (-not (Test-Path -LiteralPath $Log -PathType Leaf)) { throw "Missing full race log: $Log" }
    if (-not (Select-String -LiteralPath $Log -Pattern ("RAGING_RACER_FULL_RACE_PASS Laps=3 RivalsAdvanced=3 Rank=[1-4] RivalsFinished=[0-3] Time=.* World=$World\b") -Quiet) -or
        (Select-String -LiteralPath $Log -Pattern 'RAGING_RACER_FULL_RACE_FAILED|RAGING_RACER_FIXTURE_FAILED|RAGING_RACER_RUNTIME_FAILED' -Quiet)) {
        throw "Full race did not pass cleanly. Log: $Log"
    }
    Write-Host "PASS: actual Unreal player race finish, three timed laps, rival progress and reward accounting. Log: $Log"
} finally { $Process.Dispose() }
