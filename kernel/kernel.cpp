#include <stdint.h>
#include "header/IO.h"
#include "drivers/vga.h"
#include "drivers/keyboard.h"
#include "syscalls/sys_mem.h"
#include "header/multiboot.h"
#include "syscalls/syscalls.h"
#include "header/shell.h"

extern "C" void kernel_main(uint32_t magic, multiboot_info* info) {
    // The bootloader passes a magic number and a Multiboot information block.
    // The PMM is seeded from the bootloader's memory map when it is available.
    if (magic == MULTIBOOT_HEADER_MAGIC && info != nullptr) {
        // Initialize the PMM on a broad placeholder region. This gives us a
        // base memory range to manage while the Multiboot map marks usable RAM.
        memory_pmm_init(0x100000, 0x4000000); // 64 MiB placeholder
        memory_pmm_init_from_multiboot(info);
    } else {
        // Fallback for cases where Multiboot info is not available.
        memory_pmm_init(0x100000, 0x200000);
    }

    // Reserve the first page so the kernel does not accidentally hand it out.
    memory_pmm_reserve_region(0x100000, MEMORY_PAGE_SIZE);

    // Allocate a couple of physical frames.
    void* frame_a = memory_pmm_alloc_frame();
    void* frame_b = memory_pmm_alloc_frame();

    // Set up a small software page table so the kernel can translate virtual
    // addresses into physical frames.
    memory_vmm_init();
    memory_vmm_map_page(0xC0000000, reinterpret_cast<uintptr_t>(frame_a), true);
    memory_vmm_map_page(0xC0001000, reinterpret_cast<uintptr_t>(frame_b), true);

    // Translate a virtual address to a physical page.
    uintptr_t translated = memory_vmm_translate(0xC0000000 + 0x100);
    (void)translated;

    //print_banner();
    print("sad radi i shell");
    shell_main();
}