# Monitor boot sequence on COM11 for 20 seconds
# Capture output and verify banner

param(
    [string]$Port = "COM11",
    [int]$Baud = 115200,
    [int]$TimeoutSeconds = 20
)

Write-Host "==============================================================="
Write-Host "PHASE 3: MONITORING BOOT SEQUENCE"
Write-Host "==============================================================="
Write-Host ""
Write-Host "Port: $Port"
Write-Host "Baud: $Baud"
Write-Host "Timeout: $TimeoutSeconds seconds"
Write-Host ""

# Open serial port
try {
    $port = New-Object System.IO.Ports.SerialPort($Port, $Baud, 'None', 8, 'One')
    $port.Open()
    Write-Host "✅ Serial port opened: $Port" -ForegroundColor Green
} catch {
    Write-Host "❌ Failed to open serial port: $_" -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "Monitoring boot sequence..."
Write-Host "───────────────────────────────────────────────────────────────"
Write-Host ""

$output = ""
$startTime = Get-Date
$timeout = New-TimeSpan -Seconds $TimeoutSeconds

# Read boot output
while ((Get-Date) - $startTime -lt $timeout) {
    try {
        $char = $port.ReadChar()
        $output += [char]$char
        Write-Host -NoNewline ([char]$char)
    } catch {
        # Timeout on read, continue
        Start-Sleep -Milliseconds 10
    }
}

Write-Host ""
Write-Host ""
Write-Host "───────────────────────────────────────────────────────────────"
Write-Host ""

# Close port
$port.Close()
$port.Dispose()

# Verify banner
Write-Host "Verifying banner..."
Write-Host ""

$checks = @(
    @{ name = "vPT-A4.2"; pattern = "vPT-A4.2"; found = $false },
    @{ name = "ESP32-S3"; pattern = "ESP32-S3"; found = $false },
    @{ name = "APP:"; pattern = "APP:"; found = $false },
    @{ name = "TinyUSB"; pattern = "TinyUSB"; found = $false }
)

foreach ($check in $checks) {
    if ($output -match $check.pattern) {
        $check.found = $true
        Write-Host "✅ Found: $($check.name)" -ForegroundColor Green
    } else {
        Write-Host "❌ Missing: $($check.name)" -ForegroundColor Red
    }
}

Write-Host ""

# Save output
$output | Out-File -FilePath phase3_boot_output.txt
Write-Host "Boot output saved to: phase3_boot_output.txt"
Write-Host ""

# Check if all required strings found
$allFound = $checks | Where-Object { $_.found -eq $false }
if ($allFound.Count -eq 0) {
    Write-Host "✅ All banner checks passed!" -ForegroundColor Green
    Write-Host ""
    Write-Host "==============================================================="
    Write-Host "READY FOR NONCE CHALLENGE"
    Write-Host "==============================================================="
    Write-Host ""
    Write-Host "Next step: Send TOKEN:662788045FFA via UART console"
    Write-Host ""
} else {
    Write-Host "⚠️  Some banner checks failed" -ForegroundColor Yellow
}

