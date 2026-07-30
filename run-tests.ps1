$ErrorActionPreference = "Stop"

cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure

Write-Host ""
Write-Host "Build and tests completed successfully." -ForegroundColor Green
