/* Simple linker script for a 32-bit Multiboot kernel
   - places the Multiboot header near the start of the ELF file (required)
   - loads the kernel at physical 0x0010_0000 (1 MiB)
   - collects .text/.rodata/.data/.bss into predictable sections
   - defines stack bounds symbols for the kernel to use
*/

OUTPUT_FORMAT("elf32-i386")
OUTPUT_ARCH(i386)
ENTRY(_start)

SECTIONS
{
    /* Put the Multiboot header into its own section near the start of the
       binary. GRUB and other Multiboot-compliant loaders search the first
       8 KiB of the kernel image for this signature. Keeping it at the start
       makes it visible to loaders regardless of the link origin below. */
    .multiboot : { KEEP(*(.multiboot)) }

    /* Load the kernel at physical address 1 MiB, which is a convention used
       by many tutorials and avoids low-memory conflicts with the BIOS */
    . = 0x00100000;
    __kernel_start = .;

    .text :
    {
        *(.text*)
    }

    .rodata :
    {
        *(.rodata*)
    }

    .data :
    {
        *(.data*)
    }

    /* The .bss section is not stored in the file (NOLOAD), but the linker will
       reserve space for it in the final image and define symbols for start/end. */
    .bss (NOLOAD) :
    {
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        __bss_end = .;
    }

    /* Define a simple stack area after the BSS and export symbols the kernel
       can use to initialize its stack pointer. Adjust size as needed. */
    .stack (NOLOAD) :
    {
        __stack_start = ALIGN(16);
        . = . + 0x4000; /* 16 KiB stack */
        __stack_end = .;
    }

    /* Discard linker-generated sections we don't need for a small kernel */
    /DISCARD/ : { *(.eh_frame) }
}
