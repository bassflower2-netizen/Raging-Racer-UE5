param(
    [Parameter(Mandatory=$true)][string]$EngineRoot
)
$ErrorActionPreference = 'Stop'
$Project = (Resolve-Path (Join-Path $PSScriptRoot '..\RagingRacer.uproject')).Path
$Build = Join-Path $EngineRoot 'Engine\Build\BatchFiles\Build.bat'
if (-not (Test-Path -LiteralPath $Build -PathType Leaf)) { throw "Unreal Build.bat not found: $Build" }
$VersionFile = Join-Path $EngineRoot 'Engine\Build\Build.version'
$Version = Get-Content -LiteralPath $VersionFile -Raw | ConvertFrom-Json
if ($Version.MajorVersion -ne 5 -or $Version.MinorVersion -ne 9) { throw "Expected UE 5.9; found $($Version.MajorVersion).$($Version.MinorVersion)" }
. (Join-Path $PSScriptRoot 'NativeBuildLog.ps1')
. (Join-Path $PSScriptRoot 'BuildFailureSummary.ps1')
. (Join-Path $PSScriptRoot 'Assert-EditorBinary.ps1')
$Run = Join-Path (Split-Path -Parent $Project) ('Saved\EditorBuilds\' + [Guid]::NewGuid().ToString('N'))
New-Item -ItemType Directory -Path $Run -Force | Out-Null
$Log = Join-Path $Run 'BuildConsole.log'
try {
    . (Join-Path $PSScriptRoot 'SourceFingerprint.ps1')
    $SourceBefore = Get-RRSourceFingerprint -ProjectRoot (Split-Path -Parent $Project)
    $SourceBefore | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $Run 'SourceFingerprint.json') -Encoding UTF8
    Invoke-RRLoggedNative -Executable $Build -Arguments @(
        'RagingRacerEditor','Win64','Development',"-Project=$Project",'-WaitMutex'
    ) -LogPath $Log
    $Binary = Get-RREditorBinaryEvidence -ProjectRoot (Split-Path -Parent $Project)
    $SourceAfter = Get-RRSourceFingerprint -ProjectRoot (Split-Path -Parent $Project)
    if ($SourceBefore.sha256 -ne $SourceAfter.sha256) { throw 'Native build inputs changed during compilation; repeat the build.' }
    $Evidence = [ordered]@{
        sourceFingerprint = $SourceAfter
        engineVersion = "$($Version.MajorVersion).$($Version.MinorVersion).$($Version.PatchVersion)"
        target = 'RagingRacerEditor'
        platform = 'Win64'
        configuration = 'Development'
        nativeBuildSucceeded = $true
        editorModule = $Binary
        completedUtc = [DateTime]::UtcNow.ToString('o')
        automationVerified = $false
        runtimeVerified = $false
    }
    $EvidencePath = Join-Path $Run 'EditorBuildResult.json'
    $Evidence | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath $EvidencePath -Encoding UTF8
    Write-Host "Native editor build and module check passed. Evidence: $EvidencePath"
} catch {
    $OriginalError = $_
    $Summary = Join-Path $Run 'BuildFailureSummary.txt'
    if (Test-Path -LiteralPath $Log -PathType Leaf) {
        try {
            Write-RRBuildFailureSummary -LogPath $Log -SummaryPath $Summary
            Write-Host "Compiler failure summary: $Summary" -ForegroundColor Yellow
        } catch { Write-Warning "Could not write compiler summary: $($_.Exception.Message)" }
    }
    throw $OriginalError
}
