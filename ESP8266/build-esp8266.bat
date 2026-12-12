@echo off
REM ---------------------------------------------------------------------------------------------------------------------------------------
REM build-esp8266.bat - compile ESP-uclock with fixed board settings (no manual selection of board, flash size, clock ... in the IDE)
REM
REM   build-esp8266.bat            compile and copy the binary to ESP-uclock\ESP-uclock-4M.bin (the file UploadESP-uclock.bat uploads)
REM   build-esp8266.bat nocopy     compile only
REM
REM The compiled files are written to the folder "build" next to this file. It is kept between the runs, so that the next compile is faster.
REM Needs the Arduino IDE 1.8 (arduino_debug.exe) with the ESP8266 core installed.
REM ---------------------------------------------------------------------------------------------------------------------------------------
setlocal

set IDE="C:\Program Files (x86)\Arduino\arduino_debug.exe"
set SKETCH=%~dp0ESP-uclock\ESP-uclock.ino
set BUILD=%~dp0build
set BOARD=esp8266:esp8266:generic:xtal=80,vt=flash,exception=disabled,stacksmash=disabled,ssl=all,mmu=3232,non32xfer=fast,ResetMethod=nodemcu,CrystalFreq=26,FlashFreq=40,FlashMode=dout,eesz=4M1M,led=2,sdk=nonosdk_190703,ip=lm2f,dbg=Disabled,lvl=None____,wipe=none,baud=115200

if not exist "%BUILD%" mkdir "%BUILD%"

echo Compiling %SKETCH% ...
%IDE% --verify --board %BOARD% --pref build.path="%BUILD%" "%SKETCH%"

if errorlevel 1 (
    echo.
    echo *** Build failed ***
    exit /b 1
)

if not exist "%BUILD%\ESP-uclock.ino.bin" (
    echo.
    echo *** %BUILD%\ESP-uclock.ino.bin not found ***
    exit /b 1
)

if /i "%1"=="nocopy" goto done

copy /y "%BUILD%\ESP-uclock.ino.bin" "%~dp0ESP-uclock\ESP-uclock-4M.bin"

:done
echo.
echo Done: %BUILD%\ESP-uclock.ino.bin
endlocal
