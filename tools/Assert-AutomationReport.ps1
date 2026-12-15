# Verify exported Unreal automation results, including the minimum demo regression set.
function Assert-RRAutomationReport {
    param(
        [Parameter(Mandatory=$true)]$Result,
        [Parameter(Mandatory=$true)][string]$ReportPath,
        [string[]]$RequiredPaths = @(
            'RagingRacer.Track.WorldCatalog',
            'RagingRacer.UI.MinimapProjection',
            'RagingRacer.UI.CombatHUDReadout',
            'RagingRacer.UI.CombatCueState',
            'RagingRacer.UI.RaceResults',
            'RagingRacer.UI.DemoMenuState',
            'RagingRacer.Audio.OriginalPCM'
        )
    )
    $Tests = @($Result.tests | Where-Object { $_.fullTestPath -clike 'RagingRacer.*' })
    if ($Tests.Count -eq 0) { throw "No RagingRacer tests executed. Report: $ReportPath" }
    $Bad = @($Tests | Where-Object { $_.state -cne 'Success' })
    if ($Bad.Count -gt 0) {
        $Bad | Select-Object fullTestPath,state | Format-Table | Out-Host
        throw "$($Bad.Count) tests did not succeed. Report: $ReportPath"
    }
    $Names = @($Tests | ForEach-Object { $_.fullTestPath })
    $Missing = @($RequiredPaths | Where-Object { $_ -cnotin $Names })
    if ($Missing.Count -gt 0) {
        throw "Required demo tests missing: $($Missing -join ', '). Report: $ReportPath"
    }
    return $Tests.Count
}
