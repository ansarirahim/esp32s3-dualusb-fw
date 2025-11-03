# Generate random 6-byte hex nonce for vPT-A4.2

$nonce_bytes = New-Object byte[] 6
$rng = New-Object System.Security.Cryptography.RNGCryptoServiceProvider
$rng.GetBytes($nonce_bytes)
$nonce = [BitConverter]::ToString($nonce_bytes) -replace '-', ''

Write-Host "==============================================================="
Write-Host "PHASE 2: NONCE CHALLENGE SETUP - vPT-A4.2"
Write-Host "==============================================================="
Write-Host ""
Write-Host "Generated Nonce (6-byte hex):"
Write-Host ""
Write-Host "  NONCE: $nonce" -ForegroundColor Cyan
Write-Host ""
Write-Host "Instruction:"
Write-Host "  Firmware will echo: TOKEN: $nonce"
Write-Host ""
Write-Host "When prompted during Phase 3 (Build and Flash):"
Write-Host "  Send via UART console: TOKEN:$nonce"
Write-Host ""
Write-Host "Expected response:"
Write-Host "  Firmware will echo: TOKEN: $nonce"
Write-Host ""
Write-Host "==============================================================="
Write-Host ""

# Save nonce to file for later use
$nonce | Out-File -FilePath nonce.txt -NoNewline
Write-Host "Nonce saved to: nonce.txt" -ForegroundColor Green
Write-Host ""
Write-Host "Ready to proceed to Phase 3: Build and Flash"
Write-Host "==============================================================="

