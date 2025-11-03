# Build Fresh Firmware Script
# This script sets up ESP-IDF environment and builds the firmware

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "Building Fresh Firmware" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan

# Set paths
$idfPath = "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5"
$projectPath = "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"

# Step 1: Export ESP-IDF environment
Write-Host "`n[1/4] Setting up ESP-IDF environment..." -ForegroundColor Yellow
cd $idfPath
& .\export.bat | Out-Null

# Step 2: Navigate to project
Write-Host "[2/4] Navigating to project directory..." -ForegroundColor Yellow
cd $projectPath

# Step 3: Clean build directory
Write-Host "[3/4] Cleaning build directory (fullclean)..." -ForegroundColor Yellow
python -m idf_py.py fullclean 2>&1 | Tee-Object -FilePath "..\fullclean_output.txt"

# Step 4: Build firmware
Write-Host "[4/4] Building firmware..." -ForegroundColor Yellow
python -m idf_py.py build 2>&1 | Tee-Object -FilePath "..\build_output.txt"

Write-Host "`n========================================" -ForegroundColor Cyan
Write-Host "Build Complete!" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Cyan

# Verify binaries
Write-Host "`nVerifying build artifacts..." -ForegroundColor Yellow
$binaries = @(
    "build\bootloader\bootloader.bin",
    "build\partition_table\partition-table.bin",
    "build\esp32s3_dualusb_fw.bin"
)

foreach ($bin in $binaries) {
    if (Test-Path $bin) {
        $size = (Get-Item $bin).Length
        $time = (Get-Item $bin).LastWriteTime
        Write-Host "✅ $bin ($size bytes) - $time" -ForegroundColor Green
    } else {
        Write-Host "❌ $bin NOT FOUND" -ForegroundColor Red
    }
}

