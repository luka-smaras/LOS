# Windows setup for LOS

This project was originally written with macOS-style shell commands and paths. To run it on Windows, you need:

1. Install LLVM with Clang and lld
   - Recommended: winget install LLVM.LLVM
   - Make sure clang.exe and ld.lld.exe are on your PATH.

2. Install QEMU
   - Recommended: winget install QEMU.QEMU
   - Make sure qemu-system-i386.exe is on your PATH.

3. Build the kernel
   - Open Command Prompt in the project folder
   - Run: build.bat

4. Run the kernel in QEMU
   - Run: run-qemu.bat

## Notes

- The project uses 32-bit ELF output, so the i386 target is required.
- The build script uses Windows-compatible batch files instead of the macOS shell script.
- If you prefer PowerShell, the same commands can be run manually.
