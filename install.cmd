@echo off
rem SPDX-License-Identifier: GPL-3.0-or-later
rem CCGoodNewsScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
rem
rem install.cmd - Installs CCGoodNewsScreenSaver into the Windows system folder
rem and opens the Screen Saver Settings dialog with it selected.
rem Expects CCGoodNewsScreenSaver-x64.scr / -x86.scr (or x64\ and x86\ subfolders) next to this script.

setlocal
cd /d "%~dp0"

rem --- Administrator rights are needed to write into the system folder -----
net session >nul 2>&1
if errorlevel 1 (
    echo Requesting administrator rights...
    powershell -NoProfile -Command "Start-Process -FilePath '%~f0' -Verb RunAs"
    exit /b
)

rem --- Pick the build that matches Windows (ARM64 runs the x64 build) -------
set "ARCH=x64"
if /i "%PROCESSOR_ARCHITECTURE%"=="x86" if not defined PROCESSOR_ARCHITEW6432 set "ARCH=x86"
set "SRC=CCGoodNewsScreenSaver-%ARCH%.scr"
if not exist "%SRC%" set "SRC=%ARCH%\CCGoodNewsScreenSaver.scr"
if not exist "%SRC%" (
    echo ERROR: CCGoodNewsScreenSaver-%ARCH%.scr not found next to this script.
    pause
    exit /b 1
)

rem --- A 32-bit command prompt on 64-bit Windows must use Sysnative ---------
set "SYSDIR=%SystemRoot%\System32"
if exist "%SystemRoot%\Sysnative\cmd.exe" set "SYSDIR=%SystemRoot%\Sysnative"

copy /y "%SRC%" "%SYSDIR%\CCGoodNewsScreenSaver.scr" >nul
if errorlevel 1 (
    echo ERROR: Copying to %SYSDIR% failed.
    pause
    exit /b 1
)
echo CCGoodNewsScreenSaver (%ARCH%) installed to %SystemRoot%\System32.

rem --- Select it and open the Screen Saver Settings dialog -----------------
rundll32.exe desk.cpl,InstallScreenSaver %SystemRoot%\System32\CCGoodNewsScreenSaver.scr
exit /b 0
