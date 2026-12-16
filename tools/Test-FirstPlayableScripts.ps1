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
    Set-Content -LiteralPath $Version -Value '{"MajorVersion":5,"MinorVersion":9,"PatchVersion":0}'
    Assert-Result 'complete UE 5.9 layout with spaces accepted' (Test-EngineRoot $Temp) $true
    Set-Content -LiteralPath $Version -Value '{"MajorVersion":5,"MinorVersion":7}'
    Assert-Result 'wrong minor version rejected' (Test-EngineRoot $Temp) $false
    Set-Content -LiteralPath $Version -Value '{"MajorVersion":5,"MinorVersion":8}'
    Assert-Result 'UE 5.8 rejected' (Test-EngineRoot $Temp) $false
    Set-Content -LiteralPath $Version -Value 'not json'
    Assert-Result 'invalid version JSON rejected' (Test-EngineRoot $Temp) $false
    Set-Content -LiteralPath $Version -Value '{"MajorVersion":5,"MinorVersion":9}'
    Remove-Item -LiteralPath (Join-Path $Temp 'Engine\Build\BatchFiles\RunUAT.bat')
    Assert-Result 'missing packaging tool rejected' (Test-EngineRoot $Temp) $false
} finally {
    if (Test-Path -LiteralPath $Temp) { Remove-Item -LiteralPath $Temp -Recurse -Force }
}
Write-Host 'PASS: assistant preflight checks (mock files, not Unreal build)'

. (Join-Path $Tools 'NativeBuildLog.ps1')
$NativeTemp = Join-Path ([System.IO.Path]::GetTempPath()) ('RR native log ' + [Guid]::NewGuid().ToString('N'))
try {
    New-Item -ItemType Directory -Path $NativeTemp | Out-Null
    $Ok = Join-Path $NativeTemp 'ok.log'
    Invoke-RRLoggedNative -Executable $env:ComSpec -Arguments @('/d','/c','echo RR_OUT & echo RR_ERR 1>&2 & exit /b 0') -LogPath $Ok
    $Body = Get-Content -LiteralPath $Ok -Raw
    foreach ($Expected in @('RR_OUT','RR_ERR','RAGING_RACER_NATIVE_EXIT=0')) {
        if (-not $Body.Contains($Expected)) { throw "Missing $Expected in successful native log" }
    }
    $Bad = Join-Path $NativeTemp 'bad.log'
    $Rejected = $false
    try {
        Invoke-RRLoggedNative -Executable $env:ComSpec -Arguments @('/d','/c','echo RR_FAIL & exit /b 23') -LogPath $Bad
    } catch {
        if ($_.Exception.Message -notlike '*failed (23)*') { throw }
        $Rejected = $true
    }
    if (-not $Rejected) { throw 'Nonzero native exit was not rejected' }
    $Body = Get-Content -LiteralPath $Bad -Raw
    if (-not $Body.Contains('RR_FAIL') -or -not $Body.Contains('RAGING_RACER_NATIVE_EXIT=23')) {
        throw 'Failed native command log missing evidence'
    }
    Write-Host 'PASS: native stdout, stderr, exit status and failure propagation'
} finally {
    if (Test-Path -LiteralPath $NativeTemp) { Remove-Item -LiteralPath $NativeTemp -Recurse -Force }
}


. (Join-Path $Tools 'BuildFailureSummary.ps1')
$SummaryTemp = Join-Path ([System.IO.Path]::GetTempPath()) ('RR compiler summary ' + [Guid]::NewGuid().ToString('N'))
try {
    New-Item -ItemType Directory -Path $SummaryTemp | Out-Null
    $Original = Join-Path $SummaryTemp 'BuildConsole.log'
    $Summary = Join-Path $SummaryTemp 'BuildFailureSummary.txt'
    @('Compiling RacerPawn.cpp','RacerPawn.cpp(42): error C2039: missing member',
        'warning C4996: deprecated','RagingRacer.exe : fatal error LNK1120: unresolved externals',
        'ERROR: UnrealBuildTool failed','RAGING_RACER_NATIVE_EXIT=6') | Set-Content -LiteralPath $Original
    $HashBefore = (Get-FileHash -LiteralPath $Original).Hash
    Write-RRBuildFailureSummary -LogPath $Original -SummaryPath $Summary
    $Body = Get-Content -LiteralPath $Summary -Raw
    foreach ($Expected in @('2: RacerPawn.cpp','C2039','LNK1120','UnrealBuildTool failed','RAGING_RACER_NATIVE_EXIT=6')) {
        if (-not $Body.Contains($Expected)) { throw "Missing $Expected in summary" }
    }
    if ($Body.Contains('warning C4996') -or $Body.Contains('Compiling RacerPawn.cpp')) {
        throw 'Compiler summary included unrelated lines'
    }
    if ((Get-FileHash -LiteralPath $Original).Hash -ne $HashBefore) { throw 'Original log changed' }
    Set-Content -LiteralPath $Original -Value 'Unknown failure'
    Write-RRBuildFailureSummary -LogPath $Original -SummaryPath $Summary
    if (-not ((Get-Content -LiteralPath $Summary -Raw).Contains('No recognized compiler diagnostic'))) {
        throw 'Missing fallback for unknown failure'
    }
    # A nonzero process exit alone is not a classified compiler error.
    @('Toolchain exited before reporting a compiler diagnostic','RAGING_RACER_NATIVE_EXIT=6') | Set-Content -LiteralPath $Original
    Write-RRBuildFailureSummary -LogPath $Original -SummaryPath $Summary
    $Body = Get-Content -LiteralPath $Summary -Raw
    foreach ($Expected in @('No recognized compiler diagnostic','Toolchain exited before reporting','Native exit status:','RAGING_RACER_NATIVE_EXIT=6')) {
        if (-not $Body.Contains($Expected)) { throw "Missing $Expected in exit-only fallback" }
    }
    # Diagnostic storms must not hide the actual process exit code.
    $ManyErrors = @(1..110 | ForEach-Object { "RacerPawn.cpp($_): error C2039: missing member" })
    ($ManyErrors + 'RAGING_RACER_NATIVE_EXIT=6') | Set-Content -LiteralPath $Original
    Write-RRBuildFailureSummary -LogPath $Original -SummaryPath $Summary
    $Body = Get-Content -LiteralPath $Summary -Raw
    if (-not $Body.Contains('Additional diagnostics omitted') -or -not $Body.Contains('RAGING_RACER_NATIVE_EXIT=6') -or $Body.Contains('RacerPawn.cpp(101)')) {
        throw 'Diagnostic cap or native exit preservation failed'
    }
    Write-Host 'PASS: filtered compiler diagnostics, original log preserved, unknown failure fallback and bounded exit reporting'
} finally {
    if (Test-Path -LiteralPath $SummaryTemp) { Remove-Item -LiteralPath $SummaryTemp -Recurse -Force }
}


. (Join-Path $Tools 'Assert-AutomationReport.ps1')
$Required = @('RagingRacer.UI.DemoMenuState','RagingRacer.UI.RaceResults')
$Good = @{ tests = @(
    @{ fullTestPath = $Required[0]; state = 'Success' },
    @{ fullTestPath = $Required[1]; state = 'Success' },
    @{ fullTestPath = 'Other.Test'; state = 'Fail' }
) }
if ((Assert-RRAutomationReport -Result $Good -ReportPath 'mock.json' -RequiredPaths $Required) -ne 2) {
    throw 'Expected two successful RagingRacer tests'
}
$Cases = @(
    @{ Report = @{ tests = @() }; Expected = '*No RagingRacer tests*' },
    @{ Report = @{ tests = @(@{fullTestPath=$Required[0];state='Success'}) }; Expected = '*Required demo tests missing*' },
    @{ Report = @{ tests = @(@{fullTestPath=$Required[0];state='InProcess'}) }; Expected = '*did not succeed*' },
    @{ Report = @{ tests = @(@{fullTestPath=$Required[0];state='Fail'}) }; Expected = '*did not succeed*' }
)
foreach ($Case in $Cases) {
    $Rejected = $false
    try {
        Assert-RRAutomationReport -Result $Case.Report -ReportPath 'mock.json' -RequiredPaths $Required | Out-Null
    } catch {
        if ($_.Exception.Message -notlike $Case.Expected) { throw }
        $Rejected = $true
    }
    if (-not $Rejected) { throw 'Invalid or incomplete automation report accepted' }
}
Write-Host 'PASS: automation report success, missing tests, failure and unfinished-test rejection'


# Exercise the real default report gate against names declared in C++.
# Catch a stale required path before a costly local Unreal build.
$TestSource = Join-Path (Split-Path -Parent $Tools) 'Source\RagingRacer\Private\Tests'
$Declared = @(Get-RRDeclaredAutomationPaths -SourceRoot $TestSource)
$DeclaredReport = @{ tests = @(
    foreach ($Name in $Declared) { @{fullTestPath=$Name;state='Success'} }
) }
if ((Assert-RRAutomationReport -Result $DeclaredReport -ReportPath 'source-declarations-only.json') -ne $Declared.Count) {
    throw 'Default automation gate disagrees with source declarations'
}
Write-Host "PASS: default demo report gate matches $($Declared.Count) declared simple automation tests (synthetic report only)"

if ((Assert-RRAutomationReport -Result $DeclaredReport -ReportPath 'source-declarations-only.json' -RequiredPaths $Declared) -ne $Declared.Count) {
    throw 'Full automation gate disagrees with source declarations'
}
# Remove a non-minimum test; the old seven-test gate would not catch this.
$Omitted = @($Declared | Where-Object { $_ -eq 'RagingRacer.Drive.RivalBrain' })
if ($Omitted.Count -ne 1) { throw 'Expected rival brain declaration missing' }
$Incomplete = @{ tests = @($DeclaredReport.tests | Where-Object { $_.fullTestPath -ne $Omitted[0] }) }
$Rejected = $false
try {
    Assert-RRAutomationReport -Result $Incomplete -ReportPath 'incomplete-source.json' -RequiredPaths $Declared | Out-Null
} catch {
    if ($_.Exception.Message -notlike '*Required demo tests missing*') { throw }
    $Rejected = $true
}
if (-not $Rejected) { throw 'Full gate accepted an omitted test' }
$Duplicate = @{ tests = @($DeclaredReport.tests) + @($DeclaredReport.tests[0]) }
$Rejected = $false
try {
    Assert-RRAutomationReport -Result $Duplicate -ReportPath 'duplicate-source.json' -RequiredPaths $Declared | Out-Null
} catch {
    if ($_.Exception.Message -notlike '*Duplicate RagingRacer results*') { throw }
    $Rejected = $true
}
if (-not $Rejected) { throw 'Full gate accepted duplicate results' }
Write-Host "PASS: full $($Declared.Count)-test report gate rejects omitted and duplicate entries (synthetic reports only)"


# Verify the combined mode maps to the launcher with tests enabled,
# without launching Unreal or executing the assistant.
$AssistantSource = Get-Content -LiteralPath (Join-Path $Tools 'FirstPlayable.ps1') -Raw
if ($AssistantSource -notmatch '''7''\s*\{\s*\$Mode\s*=\s*''ValidateAndPlay''\s*\}') {
    throw 'Combined launch menu mapping missing'
}
if ($AssistantSource -notmatch '''ValidateAndPlay''\s*\{[^\r\n]*Start-FirstPlayable\.ps1[^\r\n]*-RunTests\s*\}') {
    throw 'Combined launch must run native tests before opening the race'
}
Write-Host 'PASS: combined build/test/play mode is wired to native validation (source check only)'


. (Join-Path $Tools 'Assert-EditorBinary.ps1')
$BinaryTemp = Join-Path ([System.IO.Path]::GetTempPath()) ('RR mock binary ' + [Guid]::NewGuid().ToString('N'))
try {
    New-Item -ItemType Directory -Path (Join-Path $BinaryTemp 'Binaries\Win64') -Force | Out-Null
    $Dll = Join-Path $BinaryTemp 'Binaries\Win64\UnrealEditor-RagingRacer.dll'
    $Rejected = $false
    try { Get-RREditorBinaryEvidence -ProjectRoot $BinaryTemp | Out-Null }
    catch {
        if ($_.Exception.Message -notlike '*missing*') { throw }
        $Rejected = $true
    }
    if (-not $Rejected) { throw 'Missing editor binary accepted' }
    New-Item -ItemType File -Path $Dll | Out-Null
    $Rejected = $false
    try { Get-RREditorBinaryEvidence -ProjectRoot $BinaryTemp | Out-Null }
    catch {
        if ($_.Exception.Message -notlike '*empty*') { throw }
        $Rejected = $true
    }
    if (-not $Rejected) { throw 'Empty editor binary accepted' }
    [System.IO.File]::WriteAllBytes($Dll,[byte[]]@(1,2,3,4))
    $Evidence = Get-RREditorBinaryEvidence -ProjectRoot $BinaryTemp
    if ($Evidence.bytes -ne 4 -or $Evidence.sha256 -ne (Get-FileHash -LiteralPath $Dll).Hash) {
        throw 'Editor module evidence incorrect'
    }
    Write-Host 'PASS: editor binary existence, nonempty size and SHA256 evidence (mock file only)'
} finally {
    if (Test-Path -LiteralPath $BinaryTemp) { Remove-Item -LiteralPath $BinaryTemp -Recurse -Force }
}


if ($AssistantSource -notmatch '''8''\s*\{\s*\$Mode\s*=\s*''FullRace''\s*\}') {
    throw 'Full race menu mapping missing'
}
if ($AssistantSource -notmatch '''FullRace''\s*\{[^\r\n]*Start-FirstPlayable\.ps1[^\r\n]*-PrepareOnly -RunTests -RunFullRace\s*\}') {
    throw 'Full race mode must build, validate and run the complete race'
}
$LauncherSource = Get-Content -LiteralPath (Join-Path $Tools 'Start-FirstPlayable.ps1') -Raw
if ($LauncherSource -notmatch 'if\s*\(\$RunFullRace\)\s*\{\s*&\s*\(Join-Path \$PSScriptRoot ''Test-FullRaceSmoke\.ps1''\)\s+-EngineRoot \$EngineRoot\s*\}') {
    throw 'Full race runner not wired to launcher'
}
Write-Host 'PASS: full race assistant mode invokes the optional native three-lap runner (source check only)'


# All launch paths must reject internal runtime aborts, even when the
# Unreal process exits normally after initially reporting fixture readiness.
foreach ($Name in @('Start-FirstPlayable.ps1','Package-FirstPlayable.ps1')) {
    $Source = Get-Content -LiteralPath (Join-Path $Tools $Name) -Raw
    if ($Source -notmatch 'Get-RRInteractiveLaunchEvidence') { throw "Interactive gate missing from $Name" }
}
foreach ($Name in @('Assert-InteractiveLaunch.ps1','Test-StartupSmoke.ps1','Test-FullRaceSmoke.ps1')) {
    $Source = Get-Content -LiteralPath (Join-Path $Tools $Name) -Raw
    if ($Source -notmatch 'RAGING_RACER_FIXTURE_FAILED\|RAGING_RACER_RUNTIME_FAILED') {
        throw "Runtime failure gate missing from $Name"
    }
}
Write-Host 'PASS: all four native launch paths reject runtime abort markers (source check only)'


. (Join-Path $Tools 'SourceFingerprint.ps1')
$FingerprintTemp = Join-Path ([System.IO.Path]::GetTempPath()) ('RR fingerprint ' + [Guid]::NewGuid().ToString('N'))
try {
    foreach ($Copy in @('A','B')) {
        $Fixture = Join-Path $FingerprintTemp $Copy
        New-Item -ItemType Directory -Path (Join-Path $Fixture 'Source'),(Join-Path $Fixture 'Config'),(Join-Path $Fixture 'Saved') -Force | Out-Null
        Set-Content -LiteralPath (Join-Path $Fixture 'RagingRacer.uproject') -Value '{}'
        Set-Content -LiteralPath (Join-Path $Fixture 'Source\Game.cpp') -Value 'source'
        Set-Content -LiteralPath (Join-Path $Fixture 'Config\DefaultEngine.ini') -Value 'config'
    }
    $A = Join-Path $FingerprintTemp 'A'
    $B = Join-Path $FingerprintTemp 'B'
    $First = Get-RRSourceFingerprint -ProjectRoot $A
    $Second = Get-RRSourceFingerprint -ProjectRoot $B
    if ($First.files -ne 3 -or $First.sha256 -notmatch '^[A-F0-9]{64}$' -or $First.sha256 -ne $Second.sha256) {
        throw 'Fingerprint must be stable across identical checkouts'
    }
    Set-Content -LiteralPath (Join-Path $B 'Saved\Game.log') -Value 'ignored output'
    if ((Get-RRSourceFingerprint -ProjectRoot $B).sha256 -ne $First.sha256) { throw 'Saved output changed fingerprint' }
    Set-Content -LiteralPath (Join-Path $B 'Source\Game.cpp') -Value 'changed source'
    if ((Get-RRSourceFingerprint -ProjectRoot $B).sha256 -eq $First.sha256) { throw 'Source edit not detected' }
    Set-Content -LiteralPath (Join-Path $B 'Source\Game.cpp') -Value 'source'
    Rename-Item -LiteralPath (Join-Path $B 'Source\Game.cpp') -NewName 'Renamed.cpp'
    if ((Get-RRSourceFingerprint -ProjectRoot $B).sha256 -eq $First.sha256) { throw 'Source rename not detected' }
    Write-Host 'PASS: source fingerprint is location-independent and detects file changes and renames'
} finally {
    if (Test-Path -LiteralPath $FingerprintTemp) { Remove-Item -LiteralPath $FingerprintTemp -Recurse -Force }
}


. (Join-Path $Tools 'Assert-InteractiveLaunch.ps1')
$InteractiveLog = Join-Path ([System.IO.Path]::GetTempPath()) ('RR interactive ' + [Guid]::NewGuid().ToString('N') + '.log')
try {
    Set-Content -LiteralPath $InteractiveLog -Value 'LogTemp: Display: RAGING_RACER_MENU_READY'
    $E = Get-RRInteractiveLaunchEvidence -LogPath $InteractiveLog
    if (-not $E.menuReadyObserved -or $E.fixtureReadyObserved -or $E.runtimeVerified) { throw 'Menu-only evidence incorrect' }
    Add-Content -LiteralPath $InteractiveLog -Value @(
        'LogTemp: Display: RAGING_RACER_FIXTURE_READY World=P07 Defined=1 Racers=4 Gates=12',
        'LogTemp: Display: RAGING_RACER_FIXTURE_READY World=P12 Defined=1 Racers=4 Gates=18'
    )
    $E = Get-RRInteractiveLaunchEvidence -LogPath $InteractiveLog
    if (-not $E.menuReadyObserved -or -not $E.fixtureReadyObserved -or $E.worldsObserved.Count -ne 2 -or
        $E.worldsObserved[0] -ne 'P07' -or $E.worldsObserved[1] -ne 'P12' -or $E.runtimeVerified) { throw 'Multi-world evidence incorrect' }
    Add-Content -LiteralPath $InteractiveLog -Value 'LogTemp: Error: RAGING_RACER_RUNTIME_FAILED'
    $Rejected = $false
    try { Get-RRInteractiveLaunchEvidence -LogPath $InteractiveLog | Out-Null } catch { $Rejected = $true }
    if (-not $Rejected) { throw 'Runtime error accepted after valid race marker' }
    foreach ($Bad in @('Unrelated log line','RAGING_RACER_FIXTURE_READY World=P13 Defined=1 Racers=4 Gates=12','RAGING_RACER_FIXTURE_READY World=P01 Defined=1 Racers=3 Gates=12','RAGING_RACER_FIXTURE_READY World=P01 Defined=0 Racers=4 Gates=12')) {
        Set-Content -LiteralPath $InteractiveLog -Value $Bad
        $Rejected = $false
        try { Get-RRInteractiveLaunchEvidence -LogPath $InteractiveLog | Out-Null } catch { $Rejected = $true }
        if (-not $Rejected) { throw "Invalid fixture accepted: $Bad" }
    }
    Write-Host 'PASS: menu-only, multiple-world, invalid fixture and runtime failure evidence (mock logs)'
} finally {
    if (Test-Path -LiteralPath $InteractiveLog) { Remove-Item -LiteralPath $InteractiveLog -Force }
}


# Diagnostic archive selection and privacy regression with synthetic files.
$DiagTemp = Join-Path ([System.IO.Path]::GetTempPath()) ('RR diagnostics ' + [Guid]::NewGuid().ToString('N'))
try {
    New-Item -ItemType Directory -Path (Join-Path $DiagTemp 'Saved/EditorBuilds/old'),(Join-Path $DiagTemp 'Saved/EditorBuilds/new'),(Join-Path $DiagTemp 'Saved/CareerPrototype'),(Join-Path $DiagTemp 'Saved/Music') -Force | Out-Null
    Set-Content -LiteralPath (Join-Path $DiagTemp 'RagingRacer.uproject') -Value '{}'
    Set-Content -LiteralPath (Join-Path $DiagTemp 'Saved/EditorBuilds/old/BuildConsole.log') -Value 'old log'
    Set-Content -LiteralPath (Join-Path $DiagTemp 'Saved/EditorBuilds/new/BuildConsole.log') -Value 'current log'
    Set-Content -LiteralPath (Join-Path $DiagTemp 'Saved/EditorBuilds/new/BuildFailureSummary.txt') -Value 'error'
    Set-Content -LiteralPath (Join-Path $DiagTemp 'Saved/EditorBuilds/new/private.txt') -Value 'not whitelisted'
    Set-Content -LiteralPath (Join-Path $DiagTemp 'Saved/CareerPrototype/profile.bin') -Value 'private save'
    Set-Content -LiteralPath (Join-Path $DiagTemp 'Saved/Music/song.wav') -Value 'private song'
    (Get-Item -LiteralPath (Join-Path $DiagTemp 'Saved/EditorBuilds/old')).LastWriteTimeUtc = [DateTime]::UtcNow.AddDays(-1)
    (Get-Item -LiteralPath (Join-Path $DiagTemp 'Saved/EditorBuilds/new')).LastWriteTimeUtc = [DateTime]::UtcNow
    & (Join-Path $Tools 'Collect-PlaytestDiagnostics.ps1') -ProjectRoot $DiagTemp
    $Archives = @(Get-ChildItem -LiteralPath (Join-Path $DiagTemp 'Saved/Diagnostics') -File -Filter '*.zip')
    if ($Archives.Count -ne 1) { throw 'Expected one diagnostic ZIP' }
    $Extract = Join-Path $DiagTemp 'Extract'
    Expand-Archive -LiteralPath $Archives[0].FullName -DestinationPath $Extract
    if ((Get-Content -LiteralPath (Join-Path $Extract 'EditorBuilds/BuildConsole.log') -Raw).Trim() -ne 'current log') { throw 'Wrong diagnostic run selected' }
    $Files = @(Get-ChildItem -LiteralPath $Extract -File -Recurse)
    if ($Files.Count -ne 3 -or ($Files | Where-Object Name -in @('profile.bin','song.wav','private.txt'))) { throw 'Unexpected file in diagnostics' }
    $M = Get-Content -LiteralPath (Join-Path $Extract 'DiagnosticsManifest.json') -Raw | ConvertFrom-Json
    if ($M.files.Count -ne 2 -or ($M.files | Where-Object run -ne 'new')) { throw 'Diagnostic manifest incorrect' }
    Write-Host 'PASS: diagnostics selects latest whitelisted logs and excludes saves, songs and unrelated files (mock tree)'
} finally {
    if (Test-Path -LiteralPath $DiagTemp) { Remove-Item -LiteralPath $DiagTemp -Recurse -Force }
}
