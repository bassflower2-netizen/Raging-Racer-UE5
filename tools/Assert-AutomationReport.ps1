# Discover the exact simple test names in the checked-out project.
function Get-RRDeclaredAutomationPaths {
    param([Parameter(Mandatory=$true)][string]$SourceRoot)
    if (-not (Test-Path -LiteralPath $SourceRoot -PathType Container)) {
        throw "Unreal test source directory missing: $SourceRoot"
    }
    $Declared = @(
        foreach ($File in Get-ChildItem -LiteralPath $SourceRoot -Filter '*.cpp' -File -Recurse) {
            $Source = Get-Content -LiteralPath $File.FullName -Raw
            foreach ($Match in [regex]::Matches($Source,'IMPLEMENT_SIMPLE_AUTOMATION_TEST\s*\(\s*\w+\s*,\s*"(?<Path>RagingRacer\.[^"]+)"')) {
                $Match.Groups['Path'].Value
            }
        }
    )
    if ($Declared.Count -lt 7) { throw 'Expected Unreal test declarations not found' }
    if (@($Declared | Sort-Object -Unique).Count -ne $Declared.Count) {
        throw 'Duplicate Unreal test declarations'
    }
    return $Declared
}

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
    if (@($Names | Sort-Object -Unique).Count -ne $Names.Count) {
        throw "Duplicate RagingRacer results. Report: $ReportPath"
    }
    $Missing = @($RequiredPaths | Where-Object { $_ -cnotin $Names })
    if ($Missing.Count -gt 0) {
        throw "Required demo tests missing: $($Missing -join ', '). Report: $ReportPath"
    }
    return $Tests.Count
}
