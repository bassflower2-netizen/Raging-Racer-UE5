# Summarize actual native build errors; never upload or modify the source log.
function Write-RRBuildFailureSummary {
    param(
        [Parameter(Mandatory=$true)][string]$LogPath,
        [Parameter(Mandatory=$true)][string]$SummaryPath
    )
    if (-not (Test-Path -LiteralPath $LogPath -PathType Leaf)) {
        throw "Build log missing: $LogPath"
    }
    $Patterns = '(?i)\b(?:fatal error|error)\s+(?:C|LNK|MSB|CS|UHT)\d+\s*:|(?:^|\s)error\s*:|UnrealBuildTool.*(?:failed|error)|(?:^|\s)ERROR:|RAGING_RACER_NATIVE_EXIT='
    $MatchesFound = @(Select-String -LiteralPath $LogPath -Pattern $Patterns |
        Select-Object -First 100)
    $Lines = @(
        'RAGING RACER - BUILD FAILURE SUMMARY'
        ('Created UTC: ' + [DateTime]::UtcNow.ToString('o'))
        'This is a filtered excerpt, not a complete compiler log.'
        'Review local paths and other private information before sharing.'
        ''
    )
    if ($MatchesFound.Count -eq 0) {
        $Lines += 'No recognized compiler diagnostic. Inspect the complete BuildConsole.log.'
    } else {
        $Lines += @($MatchesFound | ForEach-Object { '{0}: {1}' -f $_.LineNumber,$_.Line })
    }
    $Lines | Set-Content -LiteralPath $SummaryPath -Encoding UTF8
}
