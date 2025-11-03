# Preflight Port Check for vPT-A4.2
# Validates that COM11 and COM13 are free before executing Advanced Test Protocol

Write-Host "==============================================================="
Write-Host "PREFLIGHT PORT CHECK - vPT-A4.2"
Write-Host "==============================================================="
Write-Host ""

# Check for common serial port applications
$serial_apps = @('putty', 'arduino', 'serialmonitor', 'teraterm', 'hyperterminal')
$busy_apps = @()

foreach ($app in $serial_apps) {
    $proc = Get-Process -Name $app -ErrorAction SilentlyContinue
    if ($proc) {
        Write-Host "Found running: $app" -ForegroundColor Yellow
        $busy_apps += $app
    }
}

Write-Host ""
Write-Host "Checking COM ports..."
Write-Host ""

# Try to open COM11
$com11_free = $true
try {
    $port11 = New-Object System.IO.Ports.SerialPort('COM11', 115200, 'None', 8, 'One')
    $port11.Open()
    $port11.Close()
    $port11.Dispose()
    Write-Host "✅ COM11 (flash_log): FREE" -ForegroundColor Green
} catch {
    $com11_free = $false
    Write-Host "❌ COM11 (flash_log): BUSY" -ForegroundColor Red
}

# Try to open COM13
$com13_free = $true
try {
    $port13 = New-Object System.IO.Ports.SerialPort('COM13', 115200, 'None', 8, 'One')
    $port13.Open()
    $port13.Close()
    $port13.Dispose()
    Write-Host "✅ COM13 (otg): FREE" -ForegroundColor Green
} catch {
    $com13_free = $false
    Write-Host "❌ COM13 (otg): BUSY" -ForegroundColor Red
}

Write-Host ""
Write-Host "==============================================================="

if ($com11_free -and $com13_free) {
    Write-Host "PREFLIGHT STATUS: ✅ PASS - ALL PORTS FREE" -ForegroundColor Green
    Write-Host "Ready to execute Advanced Test Protocol v2.0"
    exit 0
} else {
    Write-Host "PREFLIGHT STATUS: ❌ FAIL - PORTS BUSY" -ForegroundColor Red
    Write-Host ""
    Write-Host "REQUIRED ACTION:"
    Write-Host "  1. Close Serial Monitor / PuTTY / Arduino IDE"
    Write-Host "  2. Close any applications using COM11 or COM13"
    Write-Host "  3. Reply exactly: closed"
    exit 1
}

Write-Host "==============================================================="

