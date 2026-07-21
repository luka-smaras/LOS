#!/bin/sh

set -e

export PATH="/usr/local/opt/llvm/bin:/usr/local/opt/lld/bin:$PATH"

cd "$(dirname "$0")/build"

clang --target=i386-unknown-none-elf -m32 -c ../boot.S -o boot.o
clang --target=i386-unknown-none-elf -m32 -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -I.. -I../kernel -I../kernel/drivers -I../kernel/syscalls -I../header -c ../kernel/kernel.cpp -o kernel.o

if [ -f ../kernel/syscalls/sys_mem.cpp ]; then
    clang --target=i386-unknown-none-elf -m32 -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -I.. -I../kernel -I../kernel/drivers -I../kernel/syscalls -I../header -c ../kernel/syscalls/sys_mem.cpp -o sys_mem.o
    ld.lld -m elf_i386 -nostdlib -T linker.ld -e _start -o kernel.elf boot.o kernel.o sys_mem.o
else
    ld.lld -m elf_i386 -nostdlib -T linker.ld -e _start -o kernel.elf boot.o kernel.o
fi
