@echo off
setlocal EnableExtensions
set "SCRIPT_DIR=%~dp0"
cd /d "%SCRIPT_DIR%"

where qemu-system-i386 >nul 2>nul
if errorlevel 1 (
    echo QEMU was not found on PATH.
    echo Install QEMU for Windows and make sure qemu-system-i386.exe is available.
    echo Example: winget install QEMU.QEMU
    exit /b 1
)

if not exist build\kernel.elf (
    echo kernel.elf was not found. Build it first with build.bat
    exit /b 1
)

qemu-system-i386 -kernel build\kernel.elf -m 64M -serial stdio
endlocal
