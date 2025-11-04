#!/usr/bin/env pwsh
<#
.SYNOPSIS
    Build, flash, and monitor ESP32-S3 Dual USB Firmware

.DESCRIPTION
    Automated build/flash/monitor helper for USB Host Automator development.
    Finds ESP-IDF installation, sets up environment, and runs idf.py commands.

.PARAMETER Branch
    Git branch to checkout (default: pr/usb-host-automator)

.PARAMETER Port
    Serial port for flashing (default: COM7)

.PARAMETER Action
    Action to perform: build, flash, monitor, or all (default: all)

.EXAMPLE
    .\Build-Flash-Monitor.ps1 -Branch pr/usb-host-automator -Port COM7 -Action all

.EXAMPLE
    .\Build-Flash-Monitor.ps1 -Port COM11  # Uses default branch and all actions
#>

param(
    [string]$Branch = "pr/usb-host-automator",
    [string]$Port = "COM7",
    [ValidateSet("build", "flash", "monitor", "all")]
    [string]$Action = "all"
)

$ErrorActionPreference = "Stop"

function Find-ESP-IDF {
    <#
    .SYNOPSIS
        Find ESP-IDF installation and return export script path
    #>
    $candidates = @(
        "$HOME\esp\esp-idf\export.ps1",
        "C:\Espressif\frameworks\esp-idf-v5.2\export.ps1",
        "C:\Espressif\frameworks\esp-idf-v5.5\export.ps1",
        "C:\Users\Abdul\.espressif\idf\esp-idf\export.ps1",
        "C:\esp-idf\export.ps1"
    )

    foreach ($path in $candidates) {
        if (Test-Path $path) {
            Write-Host "✓ Found ESP-IDF at: $path" -ForegroundColor Green
            return $path
        }
    }

    throw "ESP-IDF export.ps1 not found in any expected location. Checked: $($candidates -join ', ')"
}

function Use-ESP-IDF {
    <#
    .SYNOPSIS
        Source ESP-IDF environment
    #>
    $exportPath = Find-ESP-IDF
    Write-Host "Sourcing ESP-IDF environment..." -ForegroundColor Cyan
    & $exportPath
}

function Invoke-Build {
    <#
    .SYNOPSIS
        Build the firmware
    #>
    Write-Host "`n=== Building Firmware ===" -ForegroundColor Cyan
    idf.py build
    if ($LASTEXITCODE -ne 0) {
        throw "Build failed with exit code $LASTEXITCODE"
    }
    Write-Host "✓ Build successful" -ForegroundColor Green
}

function Invoke-Flash {
    <#
    .SYNOPSIS
        Flash the firmware to device
    #>
    Write-Host "`n=== Flashing Firmware ===" -ForegroundColor Cyan
    idf.py -p $Port flash
    if ($LASTEXITCODE -ne 0) {
        throw "Flash failed with exit code $LASTEXITCODE"
    }
    Write-Host "✓ Flash successful" -ForegroundColor Green
}

function Invoke-Monitor {
    <#
    .SYNOPSIS
        Monitor serial output
    #>
    Write-Host "`n=== Serial Monitor ===" -ForegroundColor Cyan
    Write-Host "Press Ctrl+] to exit monitor" -ForegroundColor Yellow
    idf.py -p $Port monitor
}

# Main execution
try {
    Write-Host "ESP32-S3 Dual USB Firmware - Build/Flash/Monitor Helper" -ForegroundColor Magenta
    Write-Host "Branch: $Branch | Port: $Port | Action: $Action`n" -ForegroundColor Cyan

    # Checkout branch
    Write-Host "Checking out branch: $Branch" -ForegroundColor Cyan
    git checkout $Branch
    if ($LASTEXITCODE -ne 0) {
        throw "Git checkout failed"
    }

    # Setup ESP-IDF environment
    Use-ESP-IDF

    # Execute requested actions
    switch ($Action) {
        "build" {
            Invoke-Build
        }
        "flash" {
            Invoke-Build
            Invoke-Flash
        }
        "monitor" {
            Invoke-Monitor
        }
        "all" {
            Invoke-Build
            Invoke-Flash
            Invoke-Monitor
        }
    }

    Write-Host "`n✓ All operations completed successfully" -ForegroundColor Green
}
catch {
    Write-Host "`n✗ Error: $_" -ForegroundColor Red
    exit 1
}

