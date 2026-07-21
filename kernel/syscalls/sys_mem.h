#ifndef LOS_MEMORY_H
#define LOS_MEMORY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// The page size used by the simple PMM and VMM in this kernel.
// A page is the smallest unit that the manager tracks.
#define MEMORY_PAGE_SIZE 0x1000

// A small software mapping entry used by the VMM.
// It represents a virtual page being mapped to a physical frame.
struct PageMapping {
    uintptr_t virtual_page;
    uintptr_t physical_frame;
    bool present;
    bool writable;
};

// Initialize the physical frame allocator.
// The caller provides the base address and size of the physical memory pool
// that should be managed by the PMM.
void memory_pmm_init(uintptr_t memory_start, size_t memory_size);

// Initialize the PMM from a Multiboot memory map.
// This marks all available ranges from the bootloader as free frames.
void memory_pmm_init_from_multiboot(struct multiboot_info* info);

// Mark a physical memory range as reserved so it will not be handed out by the
// PMM. This is useful for the kernel image, VGA memory, boot structures, and
// other regions that must remain unavailable.
void memory_pmm_reserve_region(uintptr_t base, size_t size);

// Mark a physical range from the bootloader as usable.
void memory_pmm_mark_usable_region(uintptr_t base, size_t size);

// Allocate one free physical frame and return its address.
// Returns nullptr if no frame is available.
void* memory_pmm_alloc_frame(void);

// Return a previously allocated physical frame to the free pool.
void memory_pmm_free_frame(void* frame);

// Report how many frames are currently free.
size_t memory_pmm_get_free_frame_count(void);

// Report how many frames are currently in use.
size_t memory_pmm_get_used_frame_count(void);

// Reset the VMM mapping table so it starts empty.
void memory_vmm_init(void);

// Create a simple software mapping from a virtual page to a physical frame.
// The mapping is recorded in a small table and can later be translated.
bool memory_vmm_map_page(uintptr_t virtual_page, uintptr_t physical_frame, bool writable);

// Remove a mapping for a virtual page.
bool memory_vmm_unmap_page(uintptr_t virtual_page);

// Translate a virtual address into a physical address using the recorded page
// mappings. If no mapping exists, the function returns 0.
uintptr_t memory_vmm_translate(uintptr_t virtual_address);

#endif

