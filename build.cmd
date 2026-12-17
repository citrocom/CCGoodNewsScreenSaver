@echo off
rem SPDX-License-Identifier: GPL-3.0-or-later
rem CCGoodNewsScreenSaver - Copyright (c) 2026 Markus Debus, CITRO Computer
rem
rem build.cmd - Builds the x64 and x86 release versions with Visual Studio
rem (CMake is found automatically) and collects the release files in dist\.

setlocal
cd /d "%~dp0"

echo === x64 ===
cmake -S . -B build\x64 -A x64 || goto :error
cmake --build build\x64 --config Release || goto :error

echo === x86 ===
cmake -S . -B build\x86 -A Win32 || goto :error
cmake --build build\x86 --config Release || goto :error

if not exist dist\x64 mkdir dist\x64
if not exist dist\x86 mkdir dist\x86
copy /y build\x64\Release\CCGoodNewsScreenSaver.scr dist\x64\ >nul || goto :error
copy /y build\x86\Release\CCGoodNewsScreenSaver.scr dist\x86\ >nul || goto :error
for %%F in (install.cmd uninstall.cmd README.md LICENSE NOTICE CHANGELOG.md) do copy /y %%F dist\ >nul

echo.
echo Done. Release files are in "%~dp0dist".
exit /b 0

:error
echo.
echo Build FAILED.
exit /b 1
