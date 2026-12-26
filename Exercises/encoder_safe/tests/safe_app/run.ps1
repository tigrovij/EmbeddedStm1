param([string]$Compiler = 'gcc')

$ErrorActionPreference = 'Stop'
$repoPath = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$testBuildPath = Join-Path $repoPath 'build/host-tests'
New-Item -ItemType Directory -Path $testBuildPath -Force | Out-Null
$testExecutable = Join-Path $testBuildPath 'safe_app_test.exe'

& $Compiler -std=c11 -O2 -Wall -Wextra -Werror `
    -I (Join-Path $PSScriptRoot 'stubs') `
    -I (Join-Path $repoPath 'App/Inc') `
    -I (Join-Path $repoPath 'Bsp/Inc') `
    -I (Join-Path $repoPath 'Core/Inc') `
    (Join-Path $repoPath 'App/Src/safe_app.c') `
    (Join-Path $repoPath 'App/Src/safe.c') `
    (Join-Path $repoPath 'App/Src/melody.c') `
    (Join-Path $repoPath 'Bsp/Src/encoder_input.c') `
    (Join-Path $PSScriptRoot 'test_safe_app.c') `
    -o $testExecutable
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $testExecutable
exit $LASTEXITCODE
