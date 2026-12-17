# Builds the Qt Quick home screen with the Qt 6.12 MinGW kit.
# The console build.ps1 is unchanged and still uses its own compiler.

$ErrorActionPreference = "Stop"

$cmake = "C:\C++\Tools\CMake_64\bin\cmake.exe"
$ninja = "C:\C++\Tools\Ninja\ninja.exe"
$qt = "C:\C++\6.12.0\mingw_64"
$mingw = "C:\C++\Tools\mingw1310_64"

$env:PATH = "$mingw\bin;$qt\bin;" + $env:PATH

# 8-bit font: downloaded once if it is not in resources/fonts yet.
$fontDir = Join-Path $PSScriptRoot "resources\fonts"
$fontFile = Join-Path $fontDir "PressStart2P-Regular.ttf"
if (-not (Test-Path $fontFile)) {
    New-Item -ItemType Directory -Force -Path $fontDir | Out-Null
    Invoke-WebRequest -UseBasicParsing -OutFile $fontFile `
        -Uri "https://raw.githubusercontent.com/google/fonts/main/ofl/pressstart2p/PressStart2P-Regular.ttf"
}

& $cmake -S $PSScriptRoot -B (Join-Path $PSScriptRoot "build-gui") -G Ninja `
    -DCMAKE_BUILD_TYPE=Release `
    -DCMAKE_PREFIX_PATH="$qt" `
    -DCMAKE_C_COMPILER="$mingw\bin\gcc.exe" `
    -DCMAKE_CXX_COMPILER="$mingw\bin\g++.exe" `
    -DCMAKE_MAKE_PROGRAM="$ninja"

if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $cmake --build (Join-Path $PSScriptRoot "build-gui")
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& (Join-Path $qt "bin\windeployqt.exe") --release --no-translations `
    --qmldir (Join-Path $PSScriptRoot "qml") `
    (Join-Path $PSScriptRoot "build-gui\BoardGames.exe")

if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "GUI build successful"
