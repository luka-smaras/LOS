/* The Multiboot header must appear in the first bytes of the kernel image.
   GRUB uses this signature to confirm that the binary is a Multiboot kernel. */

.set ALIGN,    1<<0
.set MEMINFO,  1<<1
.set FLAGS,    ALIGN | MEMINFO
.set MAGIC,    0x1BADB002
.set CHECKSUM, -(MAGIC + FLAGS)

.section .multiboot,"a"
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

/* The actual kernel entry point. The bootloader will jump here after its own setup. */
.text
.globl _start

_start:
    /* The bootloader passes the Multiboot information pointer in EBX and the
       magic number in EAX. We preserve them for the kernel entry function. */
    pushl %ebx
    pushl %eax
    call kernel_main

    /* If the kernel returns, stop the CPU. */
    cli
1:	hlt
    jmp 1b
