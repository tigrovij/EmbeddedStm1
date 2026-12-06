param([string]$Compiler = 'gcc')

$ErrorActionPreference = 'Stop'
$repoPath = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$testBuildPath = Join-Path $repoPath 'build/host-tests'
New-Item -ItemType Directory -Path $testBuildPath -Force | Out-Null
$testExecutable = Join-Path $testBuildPath 'encoder_input_test.exe'

& $Compiler -std=c11 -O2 -Wall -Wextra -Werror `
    -I (Join-Path $repoPath 'Bsp/Inc') `
    (Join-Path $repoPath 'Bsp/Src/encoder_input.c') `
    (Join-Path $PSScriptRoot 'test_encoder_input.c') `
    -o $testExecutable
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $testExecutable
exit $LASTEXITCODE
