@echo off
rem SPDX-License-Identifier: GPL-3.0-or-later
rem CCGoodNewsScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
rem
rem uninstall.cmd - Removes CCGoodNewsScreenSaver: deactivates it if it is the active
rem screen saver, deletes the file, the settings and the news cache of the current user.

setlocal

net session >nul 2>&1
if errorlevel 1 (
    echo Requesting administrator rights...
    powershell -NoProfile -Command "Start-Process -FilePath '%~f0' -Verb RunAs"
    exit /b
)

set "SYSDIR=%SystemRoot%\System32"
if exist "%SystemRoot%\Sysnative\cmd.exe" set "SYSDIR=%SystemRoot%\Sysnative"

rem --- Deactivate if CCGoodNewsScreenSaver is the active screen saver ------
reg query "HKCU\Control Panel\Desktop" /v SCRNSAVE.EXE 2>nul | find /i "CCGoodNewsScreenSaver" >nul
if not errorlevel 1 (
    reg delete "HKCU\Control Panel\Desktop" /v SCRNSAVE.EXE /f >nul
    echo Screen saver deactivated.
)

rem --- Delete the program file (System32 and, if present, SysWOW64) -------
if exist "%SYSDIR%\CCGoodNewsScreenSaver.scr" del /f /q "%SYSDIR%\CCGoodNewsScreenSaver.scr"
if exist "%SystemRoot%\SysWOW64\CCGoodNewsScreenSaver.scr" del /f /q "%SystemRoot%\SysWOW64\CCGoodNewsScreenSaver.scr"

rem --- Delete settings and news cache --------------------------------------
reg delete "HKCU\Software\CITRO Computer\CCGoodNewsScreenSaver" /f >nul 2>&1
if exist "%LOCALAPPDATA%\CCGoodNewsScreenSaver" rmdir /s /q "%LOCALAPPDATA%\CCGoodNewsScreenSaver"

echo CCGoodNewsScreenSaver has been removed.
pause
exit /b 0
