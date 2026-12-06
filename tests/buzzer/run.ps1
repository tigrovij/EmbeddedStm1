param([string]$Compiler = 'gcc')

$ErrorActionPreference = 'Stop'
$repoPath = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$testBuildPath = Join-Path $repoPath 'build/host-tests'
New-Item -ItemType Directory -Path $testBuildPath -Force | Out-Null
$testExecutable = Join-Path $testBuildPath 'buzzer_test.exe'

& $Compiler -std=c11 -O2 -Wall -Wextra -Werror `
    -I (Join-Path $PSScriptRoot 'stubs') `
    -I (Join-Path $repoPath 'Bsp/Inc') `
    (Join-Path $repoPath 'Bsp/Src/buzzer.c') `
    (Join-Path $PSScriptRoot 'test_buzzer.c') `
    -o $testExecutable
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $testExecutable
exit $LASTEXITCODE
