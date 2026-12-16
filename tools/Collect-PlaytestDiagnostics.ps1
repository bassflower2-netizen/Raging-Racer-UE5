# Collect a local support archive; never upload or copy career/music/config files.
param(
    [string]$ProjectRoot = (Join-Path $PSScriptRoot '..')
)
$ErrorActionPreference = 'Stop'
$Root = (Resolve-Path -LiteralPath $ProjectRoot).Path
if (-not (Test-Path -LiteralPath (Join-Path $Root 'RagingRacer.uproject') -PathType Leaf)) {
    throw 'Select the Raging Racer project root.'
}
$Saved = Join-Path $Root 'Saved'
if (-not (Test-Path -LiteralPath $Saved -PathType Container)) { throw 'No Saved folder yet; run the local build first.' }
if ((Get-Item -LiteralPath $Saved).Attributes -band [IO.FileAttributes]::ReparsePoint) {
    throw 'Saved is a reparse point; collect logs manually.'
}
$Groups = [ordered]@{
    EditorBuilds = @('BuildConsole.log','BuildFailureSummary.txt','SourceFingerprint.json','EditorBuildResult.json')
    FirstPlayableAssistant = @('Assistant.log')
    AutomationRuns = @('Editor.log','Report/index.json')
    DemoRuns = @('PrepareMap.log','FirstPlayable.log','LaunchEvidence.json')
    StartupSmoke = @('StartupSmoke.log')
    FullRaceSmoke = @('FullRaceSmoke.log','Results.csv')
    FirstPlayablePackages = @('PackageConsole.log','SourceFingerprint.json','PackageManifest.json','PackagedGame.log')
}
$Destination = Join-Path $Saved 'Diagnostics'
if ((Test-Path -LiteralPath $Destination) -and ((Get-Item -LiteralPath $Destination).Attributes -band [IO.FileAttributes]::ReparsePoint)) {
    throw 'Diagnostics is a reparse point; collect logs manually.'
}
New-Item -ItemType Directory -Path $Destination -Force | Out-Null
$Id = [Guid]::NewGuid().ToString('N')
$Stage = Join-Path $Destination $Id
$Zip = Join-Path $Destination ("RagingRacer-Diagnostics-$Id.zip")
New-Item -ItemType Directory -Path $Stage | Out-Null
$Records = @()
try {
    foreach ($Group in $Groups.Keys) {
        $Folder = Join-Path $Saved $Group
        if (-not (Test-Path -LiteralPath $Folder -PathType Container)) { continue }
        if ((Get-Item -LiteralPath $Folder).Attributes -band [IO.FileAttributes]::ReparsePoint) { continue }
        # Latest directory per stage, not necessarily the same session.
        $Latest = Get-ChildItem -LiteralPath $Folder -Directory | Where-Object {
            -not ($_.Attributes -band [IO.FileAttributes]::ReparsePoint)
        } | Sort-Object LastWriteTimeUtc -Descending | Select-Object -First 1
        if (-not $Latest) { continue }
        foreach ($Name in $Groups[$Group]) {
            $File = Join-Path $Latest.FullName $Name
            if (-not (Test-Path -LiteralPath $File -PathType Leaf)) { continue }
            $Item = Get-Item -LiteralPath $File
            if ($Item.Attributes -band [IO.FileAttributes]::ReparsePoint) { continue }
            if ($Name -like '*/*' -and ($Item.Directory.Attributes -band [IO.FileAttributes]::ReparsePoint)) { continue }
            # Bound collection; leave exceptionally large logs in place.
            if ($Item.Length -gt 64MB) {
                $Records += [pscustomobject]@{stage=$Group;run=$Latest.Name;file=$Name;bytes=$Item.Length;modifiedUtc=$Item.LastWriteTimeUtc.ToString('o');included=$false}
                continue
            }
            $Target = Join-Path (Join-Path $Stage $Group) $Name
            New-Item -ItemType Directory -Path (Split-Path -Parent $Target) -Force | Out-Null
            Copy-Item -LiteralPath $File -Destination $Target
            $Records += [pscustomobject]@{stage=$Group;run=$Latest.Name;file=$Name;bytes=$Item.Length;modifiedUtc=$Item.LastWriteTimeUtc.ToString('o');included=$true}
        }
    }
    if (-not ($Records | Where-Object included)) { throw 'No supported diagnostic logs found. Run the build first.' }
    $Manifest = [ordered]@{
        collectedUtc = [DateTime]::UtcNow.ToString('o')
        note = 'Latest run per stage; files may belong to different sessions. No build or runtime success inferred.'
        files = @($Records)
    }
    $Manifest | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath (Join-Path $Stage 'DiagnosticsManifest.json') -Encoding UTF8
    Compress-Archive -Path (Join-Path $Stage '*') -DestinationPath $Zip
    Write-Host "Diagnostics archive: $Zip"
    Write-Host 'Review before sharing: logs may contain local paths and machine details. No upload performed.'
} finally {
    if (Test-Path -LiteralPath $Stage) { Remove-Item -LiteralPath $Stage -Recurse -Force }
}
