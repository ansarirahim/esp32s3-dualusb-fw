# ============================================================================
# ESP32-S3 Dual USB Firmware - Flash Script (PowerShell)
# ============================================================================
# Usage: .\flash.ps1 -ComPort COM11
# ============================================================================

param(
    [Parameter(Mandatory=$true)]
    [string]$ComPort,
    
    [switch]$Monitor = $false
)

$ErrorActionPreference = "Stop"

# Get script directory
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
Set-Location $ScriptDir

Write-Host ""
Write-Host "============================================================================"
Write-Host "ESP32-S3 Dual USB Firmware - Flash Script (PowerShell)"
Write-Host "============================================================================"
Write-Host ""
Write-Host "Target COM Port: $ComPort"
Write-Host ""

# ============================================================================
# Step 1: Verify binary exists
# ============================================================================
Write-Host "[1/4] Verifying firmware binary..."

$BinaryPath = "build\esp32s3_dualusb_fw.bin"
if (-not (Test-Path $BinaryPath)) {
    Write-Host "ERROR: Firmware binary not found at $BinaryPath" -ForegroundColor Red
    Write-Host "Please run .\build.ps1 first" -ForegroundColor Red
    exit 1
}

$Size = (Get-Item $BinaryPath).Length
Write-Host "✓ Binary found: $BinaryPath ($Size bytes)" -ForegroundColor Green
Write-Host ""

# ============================================================================
# Step 2: Source ESP-IDF environment
# ============================================================================
Write-Host "[2/4] Sourcing ESP-IDF environment..."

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

$env:IDF_PATH = $IdfPath
& cmd /c "call `"$IdfPath\export.bat`" >nul 2>&1"

if ($LASTEXITCODE -ne 0) {
    Write-Host "ERROR: Failed to source ESP-IDF environment" -ForegroundColor Red
    exit 1
}

Write-Host "✓ ESP-IDF environment sourced" -ForegroundColor Green
Write-Host ""

# ============================================================================
# Step 3: Prepare device
# ============================================================================
Write-Host "[3/4] Preparing device..."

# Kill any existing Python processes (serial monitor)
Get-Process python -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Start-Sleep -Milliseconds 500

Write-Host "✓ Device ready" -ForegroundColor Green
Write-Host ""

# ============================================================================
# Step 4: Flash firmware
# ============================================================================
Write-Host "[4/4] Flashing firmware to $ComPort..."
Write-Host ""

& idf.py -p $ComPort flash

if ($LASTEXITCODE -ne 0) {
    Write-Host ""
    Write-Host "ERROR: Flash failed!" -ForegroundColor Red
    Write-Host "Please check:" -ForegroundColor Red
    Write-Host "  1. COM port is correct ($ComPort)" -ForegroundColor Red
    Write-Host "  2. Device is connected and powered" -ForegroundColor Red
    Write-Host "  3. Device is in bootloader mode" -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "============================================================================"
Write-Host "✅ FLASH SUCCESSFUL!" -ForegroundColor Green
Write-Host "============================================================================"
Write-Host ""
Write-Host "Next steps:"
Write-Host "  1. Monitor output: idf.py -p $ComPort monitor"
Write-Host "  2. Or press RESET button on device to start"
Write-Host ""

if ($Monitor) {
    Write-Host "Starting monitor..."
    & idf.py -p $ComPort monitor
}

exit 0

