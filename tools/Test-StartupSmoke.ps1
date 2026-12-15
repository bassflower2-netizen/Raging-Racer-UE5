# Execute an actual UE game world without rendering or manual input.
param([Parameter(Mandatory=$true)][string]$EngineRoot)
$ErrorActionPreference = 'Stop'
$Root = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
$Project = Join-Path $Root 'RagingRacer.uproject'
$Editor = Join-Path $EngineRoot 'Engine\Binaries\Win64\UnrealEditor-Cmd.exe'
$Map = Join-Path $Root 'Content\Maps\FirstPlayableGenerated.umap'
foreach ($Path in @($Project,$Editor,$Map)) {
    if (-not (Test-Path -LiteralPath $Path -PathType Leaf)) { throw "Required file missing: $Path" }
}
$Run = Join-Path $Root ('Saved\StartupSmoke\' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $Run -Force | Out-Null
$Log = Join-Path $Run 'StartupSmoke.log'
$Arguments = @(
    ('"' + $Project + '"'),
    '/Game/Maps/FirstPlayableGenerated?DefinedWorld=P01?game=/Script/RagingRacer.GreyboxRaceMode',
    '-game','-NullRHI','-unattended','-nosound','-nop4','-nosplash','-RRStartupSmoke',
    ('"-abslog=' + $Log + '"')
)
Write-Host "Running Unreal startup smoke check: $Log"
$Process = Start-Process -FilePath $Editor -ArgumentList $Arguments -WorkingDirectory $Root -PassThru
try {
    if (-not $Process.WaitForExit(180000)) {
        Stop-Process -InputObject $Process -Force -ErrorAction SilentlyContinue
        throw "Startup smoke timed out after 180 seconds. Log: $Log"
    }
    if ($Process.ExitCode -ne 0) { throw "Startup smoke exited $($Process.ExitCode). Log: $Log" }
    if (-not (Test-Path -LiteralPath $Log -PathType Leaf)) { throw "Missing smoke log: $Log" }
    if (-not (Select-String -LiteralPath $Log -Pattern 'RAGING_RACER_SMOKE_PASS Racers=4 Gates=5 PlayerCrossed=1 PlayerBraked=1' -SimpleMatch -Quiet) -or
        -not (Select-String -LiteralPath $Log -Pattern 'RAGING_RACER_SMOKE_PASS .*Actions=4 Cooldown=1 Boost=1 Recharge=1 Cycles=2 Restart=1 Retire=1 Respawn=1 Pickups=3 WeaponContacts=2' -Quiet) -or
        -not (Select-String -LiteralPath $Log -Pattern 'RAGING_RACER_SMOKE_RESPAWN_READY Steps=120 Seconds=1.000 Credits=20' -SimpleMatch -Quiet) -or
        -not (Select-String -LiteralPath $Log -Pattern 'RAGING_RACER_SMOKE_WEAPON_CONTACTS_READY Rocket=1 Caltrop=1 OwnerSafe=1' -SimpleMatch -Quiet) -or
        -not (Select-String -LiteralPath $Log -Pattern 'RAGING_RACER_SMOKE_PICKUPS_READY Types=3 Credits=15 FullAmmoRejected=1' -SimpleMatch -Quiet) -or
        -not (Select-String -LiteralPath $Log -Pattern 'RAGING_RACER_SMOKE_RESTART_READY' -SimpleMatch -Quiet) -or
        (Select-String -LiteralPath $Log -Pattern 'RAGING_RACER_SMOKE_FAILED|RAGING_RACER_FIXTURE_FAILED|RAGING_RACER_RUNTIME_FAILED' -Quiet)) {
        throw "Startup smoke did not pass cleanly. Log: $Log"
    }
    Write-Host "PASS: actual Unreal fixture startup, player acceleration/braking, rival checkpoint progress all four action/resource checks controlled weapon and pickup contacts, a controlled destruction/respawn, and a second clean race startup. Log: $Log"
} finally { $Process.Dispose() }
