# Shared native-tool logging for local Windows builds.
function Invoke-RRLoggedNative {
    [CmdletBinding()]
    param(
        [Parameter(Mandatory=$true)][string]$Executable,
        [Parameter(Mandatory=$true)][string[]]$Arguments,
        [Parameter(Mandatory=$true)][string]$LogPath
    )
    if (-not (Test-Path -LiteralPath $Executable -PathType Leaf)) {
        throw "Native tool missing: $Executable"
    }
    # Windows PowerShell may turn native stderr into nonterminating errors.
    # Preserve stderr in the transcript, but decide failure by exit code.
    $ErrorActionPreference = 'Continue'
    $PreviousExit = $global:LASTEXITCODE
    try {
        $global:LASTEXITCODE = $null
        Write-Host "Native tool log: $LogPath"
    & $Executable @Arguments 2>&1 |
        ForEach-Object { $_.ToString() } |
        Tee-Object -FilePath $LogPath -ErrorAction Stop |
        Out-Host
        $NativeExit = $global:LASTEXITCODE
    } finally { $global:LASTEXITCODE = $PreviousExit }
    if ($null -eq $NativeExit) { throw "Native tool did not report an exit code. Log: $LogPath" }
    Add-Content -LiteralPath $LogPath -Value "RAGING_RACER_NATIVE_EXIT=$NativeExit" -ErrorAction Stop
    if ($NativeExit -ne 0) { throw "Native tool failed ($NativeExit). Log: $LogPath" }
}
