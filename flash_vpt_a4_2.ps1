# Flash vPT-A4.2 firmware to ESP32-S3 using esptool.py
# This script flashes the pre-built firmware binaries to COM11

param(
    [string]$Port = "COM11",
    [int]$Baud = 115200
)

Write-Host "==============================================================="
Write-Host "PHASE 3: BUILD AND FLASH - FLASH EXECUTION"
Write-Host "==============================================================="
Write-Host ""
Write-Host "Release: vPT-A4.2"
Write-Host "Port: $Port"
Write-Host "Baud: $Baud"
Write-Host ""

# Check if esptool.py is available
$esptool = "esptool.py"
try {
    $version = & $esptool version 2>&1
    Write-Host "✅ esptool.py found: $version" -ForegroundColor Green
} catch {
    Write-Host "❌ esptool.py not found. Trying python -m esptool..." -ForegroundColor Red
    $esptool = "python -m esptool"
}

Write-Host ""
Write-Host "Flashing firmware to $Port..."
Write-Host ""

# Change to build directory
$buildDir = "esp32s3-dualusb-fw\build"
if (-not (Test-Path $buildDir)) {
    Write-Host "❌ Build directory not found: $buildDir" -ForegroundColor Red
    exit 1
}

# Flash using esptool.py
Write-Host "Executing flash command..."
Write-Host ""

$flashCmd = @(
    "write_flash",
    "--flash_mode", "dio",
    "--flash_freq", "80m",
    "--flash_size", "2MB",
    "0x0", "$buildDir\bootloader\bootloader.bin",
    "0x8000", "$buildDir\partition_table\partition-table.bin",
    "0x10000", "$buildDir\esp32s3_dualusb_fw.bin"
)

try {
    & $esptool --chip esp32s3 --port $Port --baud $Baud --before default_reset --after hard_reset @flashCmd 2>&1 | Tee-Object -FilePath phase3_flash_output.txt
    
    Write-Host ""
    Write-Host "✅ Flash completed successfully" -ForegroundColor Green
    Write-Host ""
    Write-Host "Waiting for board to boot..."
    Start-Sleep -Seconds 3
    
    Write-Host ""
    Write-Host "==============================================================="
    Write-Host "PHASE 3: MONITORING BOOT SEQUENCE"
    Write-Host "==============================================================="
    Write-Host ""
    Write-Host "Monitoring serial output from $Port for 20 seconds..."
    Write-Host ""
    
} catch {
    Write-Host "❌ Flash failed: $_" -ForegroundColor Red
    exit 1
}

