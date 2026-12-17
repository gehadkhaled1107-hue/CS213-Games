$compiler = "C:\C++\msys64\mingw64\bin\g++.exe"

$sourceFiles = @(
    Get-ChildItem -Path $PSScriptRoot -Filter "*.cpp" -File |
    ForEach-Object { $_.FullName }
)

if ($sourceFiles.Count -eq 0) {
    Write-Error "No C++ source files found"
    exit 1
}

$output = Join-Path $PSScriptRoot "main.exe"

& $compiler -std=c++17 -g $sourceFiles -lgdi32 -o $output

if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

Write-Host "Build successful"