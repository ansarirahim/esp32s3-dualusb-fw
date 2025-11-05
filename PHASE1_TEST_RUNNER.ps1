# Phase 1 Test Runner - RGB Auto-Probe on COM14 (GPIO38)
# This script runs the complete Phase 1 validation

param(
    [string]$Port = "COM14",
    [string]$LogDir = "esp32s3-dualusb-fw\tests\logs"
)

Write-Host "========================================" -ForegroundColor Green
Write-Host "Phase 1: RGB Auto-Probe Validation" -ForegroundColor Green
Write-Host "Target: GPIO38 on $Port" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Green
Write-Host ""

# Step 1: Source ESP-IDF environment
Write-Host "[1/6] Sourcing ESP-IDF environment..." -ForegroundColor Cyan
$idfPath = "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5"
$exportScript = Join-Path $idfPath "export.ps1"

if (-not (Test-Path $exportScript)) {
    Write-Host "ERROR: ESP-IDF export script not found at $exportScript" -ForegroundColor Red
    exit 1
}

& $exportScript
Write-Host "✓ ESP-IDF environment sourced" -ForegroundColor Green
Write-Host ""

# Step 2: Navigate to project
Write-Host "[2/6] Navigating to project..." -ForegroundColor Cyan
cd "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp32s3-dualusb-fw"
Write-Host "✓ Current directory: $(Get-Location)" -ForegroundColor Green
Write-Host ""

# Step 3: Verify branch
Write-Host "[3/6] Verifying branch..." -ForegroundColor Cyan
$branch = git rev-parse --abbrev-ref HEAD
Write-Host "✓ Current branch: $branch" -ForegroundColor Green
if ($branch -ne "pr/rgb-autoprobe") {
    Write-Host "WARNING: Expected pr/rgb-autoprobe but got $branch" -ForegroundColor Yellow
}
Write-Host ""

# Step 4: Erase flash
Write-Host "[4/6] Erasing flash on $Port..." -ForegroundColor Cyan
idf.py -p $Port erase_flash 2>&1 | Tee-Object -FilePath "$LogDir\com14_erase.txt"
Write-Host "✓ Flash erased" -ForegroundColor Green
Write-Host ""

# Step 5: Build and flash with monitoring
Write-Host "[5/6] Building and flashing firmware..." -ForegroundColor Cyan
idf.py build 2>&1 | Tee-Object -FilePath "$LogDir\com14_build.txt"
Write-Host "✓ Build complete" -ForegroundColor Green
Write-Host ""

Write-Host "[6/6] Flashing and monitoring..." -ForegroundColor Cyan
Write-Host "Capturing output to: $LogDir\com14_rgb_autoprobe.txt" -ForegroundColor Yellow
Write-Host "Press Ctrl+C to stop monitoring after seeing 'Using RGB GPIO: 38'" -ForegroundColor Yellow
Write-Host ""

idf.py -p $Port flash monitor 2>&1 | Tee-Object -FilePath "$LogDir\com14_rgb_autoprobe.txt"

Write-Host ""
Write-Host "========================================" -ForegroundColor Green
Write-Host "Phase 1 Test Complete" -ForegroundColor Green
Write-Host "========================================" -ForegroundColor Green
Write-Host ""

# Parse results
Write-Host "Checking for success indicators..." -ForegroundColor Cyan
$logFile = "$LogDir\com14_rgb_autoprobe.txt"
if (Test-Path $logFile) {
    $content = Get-Content $logFile -Raw
    
    if ($content -match "Detected GPIO: 38|Using RGB GPIO: 38") {
        Write-Host "✓ SUCCESS: GPIO38 detected!" -ForegroundColor Green
    } else {
        Write-Host "⚠ WARNING: GPIO38 detection not found in logs" -ForegroundColor Yellow
    }
    
    if ($content -match "Saving detected GPIO|NVS") {
        Write-Host "✓ SUCCESS: NVS persistence detected!" -ForegroundColor Green
    } else {
        Write-Host "⚠ WARNING: NVS persistence not found in logs" -ForegroundColor Yellow
    }
} else {
    Write-Host "ERROR: Log file not found at $logFile" -ForegroundColor Red
}

Write-Host ""
Write-Host "Log files created:" -ForegroundColor Cyan
Get-ChildItem "$LogDir\com14_*" -ErrorAction SilentlyContinue | ForEach-Object {
    Write-Host "  - $($_.Name) ($($_.Length) bytes)" -ForegroundColor Yellow
}

Write-Host ""
Write-Host "Next steps:" -ForegroundColor Cyan
Write-Host "1. Review logs in $LogDir" -ForegroundColor Yellow
Write-Host "2. Power-cycle the board to verify NVS fast-path" -ForegroundColor Yellow
Write-Host "3. Proceed to Phase 2 (GPIO48 on COM11) after soldering RGB pad" -ForegroundColor Yellow

