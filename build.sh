#!/bin/sh

set -e

export PATH="/usr/local/opt/llvm/bin:/usr/local/opt/lld/bin:$PATH"

cd "$(dirname "$0")/build"

CLANG_FLAGS="--target=i386-unknown-none-elf -m32 -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -I.. -I../kernel -I../kernel/drivers -I../kernel/syscalls -I../header"

clang --target=i386-unknown-none-elf -m32 -c ../boot.S -o boot.o
clang $CLANG_FLAGS -c ../kernel/kernel.cpp -o kernel.o
clang $CLANG_FLAGS -c ../kernel/drivers/vga.cpp -o vga.o
clang $CLANG_FLAGS -c ../kernel/drivers/keyboard.cpp -o keyboard.o
clang $CLANG_FLAGS -c ../kernel/io.cpp -o io.o
clang $CLANG_FLAGS -c ../libraries/string.cpp -o string.o
clang $CLANG_FLAGS -c ../libraries/time.cpp -o time.o

OBJS="boot.o kernel.o vga.o keyboard.o io.o string.o time.o"

if [ -f ../kernel/syscalls/sys_mem.cpp ]; then
    clang $CLANG_FLAGS -c ../kernel/syscalls/sys_mem.cpp -o sys_mem.o
    OBJS="$OBJS sys_mem.o"
fi

ld.lld -m elf_i386 -nostdlib -T linker.ld -e _start -o kernel.elf $OBJS

qemu-system-i386 -kernel kernel.elf -m 64M