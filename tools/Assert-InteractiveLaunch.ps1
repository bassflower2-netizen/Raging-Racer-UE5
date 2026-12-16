# Interactive launch evidence only; never substitutes for native smoke tests.
function Get-RRInteractiveLaunchEvidence {
    [CmdletBinding()]
    param([Parameter(Mandatory=$true)][string]$LogPath)
    if (-not (Test-Path -LiteralPath $LogPath -PathType Leaf)) {
        throw "Missing runtime log: $LogPath"
    }
    if (Select-String -LiteralPath $LogPath -Pattern 'RAGING_RACER_FIXTURE_FAILED|RAGING_RACER_RUNTIME_FAILED' -Quiet) {
        throw "Race initialization or execution reported a failure: $LogPath"
    }
    $Menu = [bool](Select-String -LiteralPath $LogPath -Pattern 'RAGING_RACER_MENU_READY' -SimpleMatch -Quiet)
    $RacePattern = 'RAGING_RACER_FIXTURE_READY World=(P0[1-9]|P1[0-2]) Defined=1 Racers=4 Gates=[1-9][0-9]*'
    $MatchesFound = @(Select-String -LiteralPath $LogPath -Pattern $RacePattern -AllMatches)
    $Worlds = @($MatchesFound | ForEach-Object { $_.Matches } | ForEach-Object { $_.Groups[1].Value } | Sort-Object -Unique)
    if (-not $Menu -and $Worlds.Count -eq 0) {
        throw "Neither menu initialization nor a valid four-racer defined fixture was observed: $LogPath"
    }
    return [pscustomobject]@{
        menuReadyObserved = $Menu
        fixtureReadyObserved = ($Worlds.Count -gt 0)
        worldsObserved = $Worlds
        runtimeVerified = $false
    }
}
