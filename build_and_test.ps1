$ErrorActionPreference = "Stop"

Write-Host "[1/4] Building interactive CLI..."
g++ -std=c++17 -O2 src/main.cpp -o netsentinel.exe
if ($LASTEXITCODE -ne 0) { throw "CLI compilation failed." }

Write-Host "[2/4] Building mixed-operation stress test..."
g++ -std=c++17 -O2 tests/mixed_operations_stress.cpp -o mixed_stress.exe
if ($LASTEXITCODE -ne 0) { throw "Stress-test compilation failed." }

Write-Host "[3/4] Building correctness tests..."
g++ -std=c++17 -O2 tests/data_structure_tests.cpp -o data_structure_tests.exe
if ($LASTEXITCODE -ne 0) { throw "Correctness-test compilation failed." }

Write-Host "[4/4] Build completed. Run these separately:"
Write-Host ".\data_structure_tests.exe"
Write-Host ".\mixed_stress.exe"
Write-Host ".\netsentinel.exe"
