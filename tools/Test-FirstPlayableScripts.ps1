# Tests syntax and engine discovery without Unreal or real registry changes.
$ErrorActionPreference = 'Stop'
$Tools = $PSScriptRoot
$Failures = @()
foreach ($File in Get-ChildItem -LiteralPath $Tools -Filter '*.ps1' -File) {
    $Tokens = $null
    $Errors = $null
    $Ast = [System.Management.Automation.Language.Parser]::ParseFile($File.FullName,[ref]$Tokens,[ref]$Errors)
    foreach ($Err in $Errors) { $Failures += "$($File.Name): $($Err.Message)" }
}
if ($Failures.Count) { throw ($Failures -join [Environment]::NewLine) }
Write-Host 'PASS: all PowerShell scripts parse'
$Tokens = $null
$Errors = $null
$Ast = [System.Management.Automation.Language.Parser]::ParseFile((Join-Path $Tools 'FirstPlayable.ps1'),[ref]$Tokens,[ref]$Errors)
$FunctionAst = $Ast.Find({param($Node) $Node -is [System.Management.Automation.Language.FunctionDefinitionAst] -and $Node.Name -eq 'Test-EngineRoot'},$false)
if (-not $FunctionAst) { throw 'Test-EngineRoot definition missing' }
# Load only the production function, never run the interactive assistant.
. ([scriptblock]::Create($FunctionAst.Extent.Text))
$Temp = Join-Path ([System.IO.Path]::GetTempPath()) ('RR fake engine ' + [Guid]::NewGuid().ToString('N'))
function Assert-Result($Name,[bool]$Actual,[bool]$Expected) {
    if ($Actual -ne $Expected) { throw "$Name failed: expected $Expected got $Actual" }
    Write-Host "PASS: $Name"
}
try {
    New-Item -ItemType Directory -Path $Temp | Out-Null
    Assert-Result 'empty path rejected' (Test-EngineRoot '') $false
    Assert-Result 'missing engine rejected' (Test-EngineRoot $Temp) $false
    $Files = @('Engine\Build\Build.version','Engine\Build\BatchFiles\Build.bat',
        'Engine\Build\BatchFiles\RunUAT.bat','Engine\Binaries\Win64\UnrealEditor.exe',
        'Engine\Binaries\Win64\UnrealEditor-Cmd.exe')
    foreach ($Relative in $Files) {
        $Path = Join-Path $Temp $Relative
        New-Item -ItemType Directory -Path (Split-Path -Parent $Path) -Force | Out-Null
        New-Item -ItemType File -Path $Path -Force | Out-Null
    }
    $Version = Join-Path $Temp 'Engine\Build\Build.version'
    Set-Content -LiteralPath $Version -Value '{"MajorVersion":5,"MinorVersion":7,"PatchVersion":0}'
    Assert-Result 'complete UE 5.7 layout with spaces accepted' (Test-EngineRoot $Temp) $true
    Set-Content -LiteralPath $Version -Value '{"MajorVersion":5,"MinorVersion":6}'
    Assert-Result 'wrong minor version rejected' (Test-EngineRoot $Temp) $false
    Set-Content -LiteralPath $Version -Value 'not json'
    Assert-Result 'invalid version JSON rejected' (Test-EngineRoot $Temp) $false
    Set-Content -LiteralPath $Version -Value '{"MajorVersion":5,"MinorVersion":7}'
    Remove-Item -LiteralPath (Join-Path $Temp 'Engine\Build\BatchFiles\RunUAT.bat')
    Assert-Result 'missing packaging tool rejected' (Test-EngineRoot $Temp) $false
} finally {
    if (Test-Path -LiteralPath $Temp) { Remove-Item -LiteralPath $Temp -Recurse -Force }
}
Write-Host 'PASS: assistant preflight checks (mock files, not Unreal build)'
