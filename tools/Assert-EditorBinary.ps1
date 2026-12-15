# Verify the expected Development Win64 editor module after UBT succeeds.
function Get-RREditorBinaryEvidence {
    [CmdletBinding()]
    param([Parameter(Mandatory=$true)][string]$ProjectRoot)
    $Module = Join-Path $ProjectRoot 'Binaries\Win64\UnrealEditor-RagingRacer.dll'
    if (-not (Test-Path -LiteralPath $Module -PathType Leaf)) {
        throw 'UBT returned success but the expected UnrealEditor-RagingRacer.dll is missing.'
    }
    $File = Get-Item -LiteralPath $Module
    if ($File.Length -le 0) { throw 'Expected Unreal editor module is empty.' }
    return [ordered]@{
        relativePath = 'Binaries/Win64/UnrealEditor-RagingRacer.dll'
        bytes = $File.Length
        sha256 = (Get-FileHash -LiteralPath $Module -Algorithm SHA256).Hash
    }
}
