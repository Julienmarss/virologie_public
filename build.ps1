$ErrorActionPreference = "Stop"

$Root = $PSScriptRoot
$BuildDir = Join-Path $Root "build"

Write-Host "Building virologie for Windows..." -ForegroundColor Green

if (Test-Path $BuildDir) {
    Remove-Item -LiteralPath $BuildDir -Recurse -Force
}
New-Item -ItemType Directory -Force -Path $BuildDir | Out-Null

cmake -S $Root -B $BuildDir -G "MinGW Makefiles"
if ($LASTEXITCODE -ne 0) {
    throw "CMake generation failed"
}

cmake --build $BuildDir --config Release
if ($LASTEXITCODE -ne 0) {
    throw "Build failed"
}

$Executable = Join-Path $BuildDir "virologie.exe"
if (-not (Test-Path $Executable)) {
    throw "Executable not found: $Executable"
}

Write-Host "Build successful: $Executable" -ForegroundColor Green
