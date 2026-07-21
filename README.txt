
================================================================================

     =========     
    ==       ==
   ==         ==
  ==           ==
  ==           ==
   ==         ==
    ==       ==
     ========= 
     =========
     =========                                       LOS v0.1
     =========
     =========
     =========
     =========
     =========
     =========
     =========
     =========                 ==========
     =========		          ==        ==
     ==========================          ==
     =========================            ==
     =========================            ==    
     ==========================          ==
                              ==        ==
                               ==========

================================================================================


treba da imas qemu emulator da pokrenes os.
ovo su komande koje ja koristim (najverovatnije ce da se razlikuju zbog razlicitih shellova i kernela):

    export PATH="/usr/local/opt/llvm/bin:/usr/local/opt/lld/bin:$PATH"
    clang --target=i386-unknown-none-elf -m32 -c boot.S -o boot.o
    clang --target=i386-unknown-none-elf -m32 -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -I. -c kernel.cpp -o kernel.o
    clang --target=i386-unknown-none-elf -m32 -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -I. -c memory.cpp -o memory.o
    ld.lld -m elf_i386 -nostdlib -T linker.ld -e _start -o kernel.elf boot.o kernel.o memory.o

za pokretanje emulatora koristim ovo:
    qemu-system-i386 -kernel kernel.elf -m 64M -serial stdio

imas memory.txt fajl za sve stvari oko memorije.
/apps direktorijum ce verovatno da bude promenjen jer se ne uklapa, nisam jos krenuo
sa pisanjem sistemskih poziva niti sa shellom. verovatno ces ti da radis na razvijanju
samih sistemskih poziva dok cu ja da gradim infrastrukturu, naravno bicu tu kao pomoc



ps.
mala cikitita




Za windows :
& "C:\Program Files\qemu\qemu-system-i386.exe" -kernel .\build\kernel.elf -m 64M -serial stdio