param([string]$Compiler = 'gcc')

$ErrorActionPreference = 'Stop'
$repoPath = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$testBuildPath = Join-Path $repoPath 'build/host-tests'
New-Item -ItemType Directory -Path $testBuildPath -Force | Out-Null
$testExecutable = Join-Path $testBuildPath 'melody_test.exe'

& $Compiler -std=c11 -O2 -Wall -Wextra -Werror `
    -I (Join-Path $repoPath 'App/Inc') `
    (Join-Path $repoPath 'App/Src/melody.c') `
    (Join-Path $PSScriptRoot 'test_melody.c') `
    -o $testExecutable
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $testExecutable
exit $LASTEXITCODE
