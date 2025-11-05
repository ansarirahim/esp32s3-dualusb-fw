@echo off
REM Flash firmware to COM14
setlocal enabledelayedexpansion

cd /d "%~dp0"

REM Kill Python processes
taskkill /F /IM python.exe >nul 2>&1
timeout /t 2 >nul

REM Export IDF environment
call "C:\Users\Abdul\Documents\GitHub\Michael USB OTG\esp-idf-v5.5\export.bat" >nul 2>&1

REM Flash
echo Flashing firmware to COM14...
idf.py -p COM14 flash

echo Done!
pause

