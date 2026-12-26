param([string]$Compiler = 'gcc')

$ErrorActionPreference = 'Stop'
$repoPath = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$testBuildPath = Join-Path $repoPath 'build/host-tests'
New-Item -ItemType Directory -Path $testBuildPath -Force | Out-Null
$testExecutable = Join-Path $testBuildPath 'display_test.exe'

& $Compiler -std=c11 -O2 -Wall -Wextra -Werror `
    -I (Join-Path $PSScriptRoot 'stubs') `
    -I (Join-Path $repoPath 'Bsp/Inc') `
    -I (Join-Path $repoPath 'Core/Inc') `
    (Join-Path $repoPath 'Bsp/Src/display.c') `
    (Join-Path $PSScriptRoot 'test_display.c') `
    -o $testExecutable
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $testExecutable
exit $LASTEXITCODE
