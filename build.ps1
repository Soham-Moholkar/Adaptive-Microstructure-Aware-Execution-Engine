# Adaptive Execution Engine - Build Script for Windows PowerShell

Write-Host ""
Write-Host "=============================================" -ForegroundColor Cyan
Write-Host " ADAPTIVE EXECUTION ENGINE - BUILD SCRIPT" -ForegroundColor Cyan
Write-Host "=============================================" -ForegroundColor Cyan
Write-Host ""

# Check if build directory exists
if (Test-Path "build") {
    Write-Host "Removing existing build directory..." -ForegroundColor Yellow
    Remove-Item -Path "build" -Recurse -Force
}

# Create build directory
Write-Host "Creating build directory..." -ForegroundColor Green
New-Item -ItemType Directory -Path "build" | Out-Null
Set-Location "build"

# Configure with CMake
Write-Host "Configuring with CMake..." -ForegroundColor Green
cmake ..

if ($LASTEXITCODE -ne 0) {
    Write-Host ""
    Write-Host "ERROR: CMake configuration failed!" -ForegroundColor Red
    Write-Host ""
    Set-Location ..
    exit 1
}

# Build
Write-Host ""
Write-Host "Building project..." -ForegroundColor Green
cmake --build . --config Release

if ($LASTEXITCODE -ne 0) {
    Write-Host ""
    Write-Host "ERROR: Build failed!" -ForegroundColor Red
    Write-Host ""
    Set-Location ..
    exit 1
}

# Success
Write-Host ""
Write-Host "=============================================" -ForegroundColor Green
Write-Host " BUILD SUCCESSFUL!" -ForegroundColor Green
Write-Host "=============================================" -ForegroundColor Green
Write-Host ""
Write-Host "To run the simulation:" -ForegroundColor Cyan
Write-Host "  cd build" -ForegroundColor White
Write-Host "  .\adaptive_exec_engine.exe" -ForegroundColor White
Write-Host ""
Write-Host "Or on Windows with Release config:" -ForegroundColor Cyan
Write-Host "  cd build\Release" -ForegroundColor White
Write-Host "  .\adaptive_exec_engine.exe" -ForegroundColor White
Write-Host ""

Set-Location ..
