@echo off
rem make-all.bat - build both WordClock variants and copy the firmware to the ota directory
rem Upload the files in ota\ to the update server (together with ESP32-WordClock.txt)

setlocal
cd /d "%~dp0"

set PIO=pio
where pio >nul 2>nul
if errorlevel 1 set PIO="%USERPROFILE%\.platformio\penv\Scripts\pio.exe"

if not exist ota mkdir ota

rem read the version from src\wc-version.h (#define VERSION "x.y.z")
set VER=
for /f tokens^=2^ delims^=^" %%V in ('findstr /b /c:"#define VERSION" src\wc-version.h') do set VER=%%V
if "%VER%"=="" (
    echo *** Version not found in src\wc-version.h ***
    exit /b 1
)
echo Version: %VER%

for %%E in (wc12h wc24h) do (
    echo.
    echo ===== Building %%E =====
    %PIO% run -e %%E
    if errorlevel 1 (
        echo.
        echo *** Build of %%E FAILED ***
        exit /b 1
    )
    copy /y ".pio\build\%%E\firmware.bin" "ota\ESP32-%%E.bin" >nul
    >"ota\ESP32-%%E.txt" echo %VER%
    if errorlevel 1 (
        echo *** Copy of %%E FAILED ***
        exit /b 1
    )
)

rem files which are only needed to flash a new board (identical for both variants)
copy /y ".pio\build\wc12h\bootloader.bin" "ota\ESP32-bootloader.bin" >nul
if errorlevel 1 goto copyfailed
copy /y ".pio\build\wc12h\partitions.bin" "ota\ESP32-partitions.bin" >nul
if errorlevel 1 goto copyfailed
copy /y "%USERPROFILE%\.platformio\packages\framework-arduinoespressif32\tools\partitions\boot_app0.bin" "ota\ESP32-boot_app0.bin" >nul
if errorlevel 1 goto copyfailed

echo.
echo ===== Done. Files in %~dp0ota: =====
dir /b ota\*.bin ota\*.txt
echo.
echo Version in the .txt files: %VER%
endlocal
exit /b 0

:copyfailed
echo *** Copy of the files for new boards FAILED ***
exit /b 1
