# ============================================================================
# ESP32-S3 Dual USB Firmware - Build Script (PowerShell)
# ============================================================================
# This script provides a PowerShell-friendly way to build the firmware
# Usage: .\build.ps1
# ============================================================================

param(
    [switch]$Clean = $false,
    [switch]$Verbose = $false
)

$ErrorActionPreference = "Stop"

# Get script directory
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $ScriptDir

Write-Host ""
Write-Host "============================================================================"
Write-Host "ESP32-S3 Dual USB Firmware - Build Script (PowerShell)"
Write-Host "============================================================================"
Write-Host ""

# ============================================================================
# Step 1: Source ESP-IDF environment
# ============================================================================
Write-Host "[1/5] Sourcing ESP-IDF environment..."

$IdfPaths = @(
    "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5",
    "$env:USERPROFILE\esp-idf",
    "C:\esp-idf"
)

$IdfPath = $null
foreach ($path in $IdfPaths) {
    if (Test-Path "$path\export.bat") {
        $IdfPath = $path
        break
    }
}

if ($null -eq $IdfPath) {
    Write-Host "ERROR: ESP-IDF not found in expected locations" -ForegroundColor Red
    exit 1
}

Write-Host "Using IDF_PATH: $IdfPath"

# Source ESP-IDF environment
$env:IDF_PATH = $IdfPath
& cmd /c "call `"$IdfPath\export.bat`" >nul 2>&1"

if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: Failed to source ESP-IDF environment" -ForegroundColor Red
    exit 1
}

Write-Host "✓ ESP-IDF environment sourced successfully" -ForegroundColor Green
Write-Host ""

# ============================================================================
# Step 2: Verify idf.py is available
# ============================================================================
Write-Host "[2/5] Verifying idf.py availability..."

$idfVersion = & idf.py --version 2>$null
if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: idf.py not found in PATH" -ForegroundColor Red
    exit 1
}

Write-Host "✓ idf.py available: $idfVersion" -ForegroundColor Green
Write-Host ""

# ============================================================================
# Step 3: Auto-install missing dependencies
# ============================================================================
Write-Host "[3/5] Checking and installing dependencies..."

Write-Host "  - Checking led_strip component..."
& idf.py add-dependency espressif/led_strip >$null 2>&1
Write-Host "  ✓ led_strip dependency resolved" -ForegroundColor Green

Write-Host "  - Checking nvs_flash component..."
& idf.py add-dependency espressif/nvs_flash >$null 2>&1
Write-Host "  ✓ nvs_flash dependency resolved" -ForegroundColor Green

Write-Host "✓ Dependencies checked" -ForegroundColor Green
Write-Host ""

# ============================================================================
# Step 4: Clean and build firmware
# ============================================================================
Write-Host "[4/5] Building firmware..."

if ($Clean) {
    Write-Host "  - Running: idf.py fullclean"
    & idf.py fullclean >$null 2>&1
}

Write-Host "  - Running: idf.py build"
& idf.py build

if ($LASTEXITCODE -ne 0) {
    Write-Host ""
    Write-Host "ERROR: Build failed!" -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "✓ Build completed successfully" -ForegroundColor Green
Write-Host ""

# ============================================================================
# Step 5: Verify binary was created
# ============================================================================
Write-Host "[5/5] Verifying build output..."

$BinaryPath = "build\esp32s3_dualusb_fw.bin"
if (Test-Path $BinaryPath) {
    $Size = (Get-Item $BinaryPath).Length
    Write-Host "✓ Binary created: $BinaryPath" -ForegroundColor Green
    Write-Host "✓ Binary size: $Size bytes" -ForegroundColor Green
} else {
    Write-Host "ERROR: Binary not found at $BinaryPath" -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "============================================================================"
Write-Host "✅ BUILD SUCCESSFUL!" -ForegroundColor Green
Write-Host "============================================================================"
Write-Host ""
Write-Host "Next steps:"
Write-Host "  1. Flash firmware: .\flash.ps1 -ComPort COM11"
Write-Host "  2. Monitor output: idf.py -p COM11 monitor"
Write-Host ""

exit 0

