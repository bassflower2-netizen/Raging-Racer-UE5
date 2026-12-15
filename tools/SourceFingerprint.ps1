# Fingerprint local native build inputs, including ZIP checkouts without Git.
function Get-RRSourceFingerprint {
    [CmdletBinding()]
    param([Parameter(Mandatory=$true)][string]$ProjectRoot)
    $Root = (Resolve-Path -LiteralPath $ProjectRoot).Path.TrimEnd('\','/')
    $Project = Join-Path $Root 'RagingRacer.uproject'
    if (-not (Test-Path -LiteralPath $Project -PathType Leaf)) { throw 'Project descriptor missing' }
    $Files = @(Get-Item -LiteralPath $Project)
    foreach ($Directory in @('Source','Config')) {
        $Folder = Join-Path $Root $Directory
        if (-not (Test-Path -LiteralPath $Folder -PathType Container)) { throw "Build input directory missing: $Directory" }
        $Files += @(Get-ChildItem -LiteralPath $Folder -File -Recurse)
    }
    $Relative = [string[]]@($Files | ForEach-Object { $_.FullName.Substring($Root.Length + 1).Replace('\','/') })
    [Array]::Sort($Relative,[StringComparer]::Ordinal)
    $Records = @(foreach ($Name in $Relative) {
        $Hash = (Get-FileHash -LiteralPath (Join-Path $Root $Name) -Algorithm SHA256).Hash
        "$Hash $Name"
    })
    $Hasher = [System.Security.Cryptography.SHA256]::Create()
    try {
        $Bytes = [System.Text.Encoding]::UTF8.GetBytes(($Records -join [char]10))
        $Digest = [BitConverter]::ToString($Hasher.ComputeHash($Bytes)).Replace('-','')
    } finally { $Hasher.Dispose() }
    return [ordered]@{
        algorithm = 'sha256-relative-path-and-file-hash-v1'
        scope = 'RagingRacer.uproject, Source, Config'
        files = $Relative.Count
        sha256 = $Digest
    }
}
