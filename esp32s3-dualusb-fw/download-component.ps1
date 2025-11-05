# Download esp_tinyusb component from Espressif registry

$componentDir = "components\esp_tinyusb"
$zipFile = "$componentDir\component.zip"
$url = "https://components-file.espressif.com/components/espressif/esp_tinyusb/2.0.1/espressif__esp_tinyusb-v2.0.1.zip"

Write-Host "Downloading esp_tinyusb component..." -ForegroundColor Cyan

try {
    # Download the component
    Write-Host "URL: $url" -ForegroundColor Yellow
    Invoke-WebRequest -Uri $url -OutFile $zipFile -ErrorAction Stop
    Write-Host "Downloaded successfully" -ForegroundColor Green
    
    # Extract the component
    Write-Host "Extracting component..." -ForegroundColor Yellow
    Expand-Archive -Path $zipFile -DestinationPath $componentDir -Force
    Write-Host "Extracted successfully" -ForegroundColor Green
    
    # Remove the zip file
    Remove-Item $zipFile -Force
    Write-Host "Cleaned up zip file" -ForegroundColor Green
    
    # Verify the component structure
    Write-Host "Verifying component structure..." -ForegroundColor Yellow
    $idfComponentYml = "$componentDir\idf_component.yml"
    $cmakelists = "$componentDir\CMakeLists.txt"
    
    if (Test-Path $idfComponentYml) {
        Write-Host "✓ idf_component.yml found" -ForegroundColor Green
    } else {
        Write-Host "✗ idf_component.yml NOT found" -ForegroundColor Red
        exit 1
    }
    
    if (Test-Path $cmakelists) {
        Write-Host "✓ CMakeLists.txt found" -ForegroundColor Green
    } else {
        Write-Host "✗ CMakeLists.txt NOT found" -ForegroundColor Red
        exit 1
    }
    
    Write-Host "Component installation successful!" -ForegroundColor Green
    
} catch {
    Write-Host "Error: $_" -ForegroundColor Red
    exit 1
}

