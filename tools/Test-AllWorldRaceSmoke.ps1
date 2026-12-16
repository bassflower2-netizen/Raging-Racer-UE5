# Optional sequential native regression; never starts concurrent UE processes.
param(
    [Parameter(Mandatory=$true)][string]$EngineRoot,
    [ValidateRange(1,60)][int]$TimeoutMinutesPerWorld=30,
    [ValidateSet('P01','P02','P03','P04','P05','P06','P07','P08','P09','P10','P11','P12')][string[]]$Worlds=@('P01','P02','P03','P04','P05','P06','P07','P08','P09','P10','P11','P12')
)
$ErrorActionPreference='Stop'
$Root=(Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..')).Path
$Run=Join-Path $Root ('Saved\FullRaceSmoke\Matrix-' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $Run -Force | Out-Null
$Results=@()
foreach ($World in ($Worlds | Select-Object -Unique)) {
    $Status='PASS'
    $Detail=''
    try {
        & (Join-Path $PSScriptRoot 'Test-FullRaceSmoke.ps1') -EngineRoot $EngineRoot -World $World -TimeoutMinutes $TimeoutMinutesPerWorld
    } catch {
        $Status='FAIL'
        $Detail=$_.Exception.Message
        Write-Warning "$World failed: $Detail"
    }
    $Results += [pscustomobject]@{World=$World;Status=$Status;Detail=$Detail}
    $Results | Export-Csv -LiteralPath (Join-Path $Run 'Results.csv') -NoTypeInformation -Encoding UTF8
}
$Results | Format-Table -AutoSize
if ($Results.Count -eq 0 -or ($Results | Where-Object Status -eq 'FAIL')) {
    throw "Native world matrix failed; see $Run"
}
Write-Host "PASS: requested native world smoke tests. Results: $Run"
