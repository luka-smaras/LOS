@echo off
setlocal EnableExtensions
set "SCRIPT_DIR=%~dp0"
cd /d "%SCRIPT_DIR%"

where clang >nul 2>nul
if errorlevel 1 (
    echo LLVM/Clang was not found on PATH.
    echo Install LLVM for Windows and make sure clang.exe is available.
    echo Example: winget install LLVM.LLVM
    exit /b 1
)

where ld.lld >nul 2>nul
if errorlevel 1 (
    echo lld was not found on PATH.
    echo Make sure the LLVM bin directory is on PATH and contains ld.lld.exe.
    exit /b 1
)

if not exist build mkdir build
cd build

clang --target=i386-unknown-none-elf -m32 -c ..\boot.S -o boot.o
clang --target=i386-unknown-none-elf -m32 -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -I.. -I..\kernel -I..\kernel\drivers -I..\kernel\syscalls -I..\header -c ..\kernel\kernel.cpp -o kernel.o

if exist ..\kernel\syscalls\sys_mem.cpp (
    clang --target=i386-unknown-none-elf -m32 -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -I.. -I..\kernel -I..\kernel\drivers -I..\kernel\syscalls -I..\header -c ..\kernel\syscalls\sys_mem.cpp -o sys_mem.o
    ld.lld -m elf_i386 -nostdlib -T linker.ld -e _start -o kernel.elf boot.o kernel.o sys_mem.o
) else (
    ld.lld -m elf_i386 -nostdlib -T linker.ld -e _start -o kernel.elf boot.o kernel.o
)

echo Build finished: build\kernel.elf
endlocal
