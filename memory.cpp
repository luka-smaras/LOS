#include "header/memory.h"
#include "header/multiboot.h"

// A small bitmap is enough for a simple PMM in a toy kernel.
// Each bit represents one physical frame. Bit 0 means free, bit 1 means used.
static uint8_t g_frame_bitmap[4096];
static size_t g_frame_count = 0;
static size_t g_used_frame_count = 0;
static uintptr_t g_frame_base_address = 0;

// The VMM in this implementation is intentionally simple.
// It stores a small table of virtual-page-to-physical-frame mappings.
static PageMapping g_page_mappings[256];
static size_t g_mapping_count = 0;

// Round a value up to the next multiple of the given alignment.
static uintptr_t align_up(uintptr_t value, uintptr_t alignment) {
    if (alignment == 0) return value;

    const uintptr_t mask = alignment - 1;
    return (value + mask) & ~mask;
}

// Round a value down to the nearest multiple of the given alignment.
static uintptr_t align_down(uintptr_t value, uintptr_t alignment) {
    if (alignment == 0) return value;

    const uintptr_t mask = alignment - 1;
    return value & ~mask;
}

// Set a bit in the frame bitmap. This marks a frame as used.
static void bitmap_set(size_t index) {
    if (index >= g_frame_count * 8) {
        return;
    }

    g_frame_bitmap[index / 8] |= static_cast<uint8_t>(1u << (index % 8));
}

// Clear a bit in the frame bitmap. This marks a frame as free.
static void bitmap_clear(size_t index) {
    if (index >= g_frame_count * 8) {
        return;
    }

    g_frame_bitmap[index / 8] &= static_cast<uint8_t>(~(1u << (index % 8)));
}

// Test whether a frame bit is currently set.
static bool bitmap_test(size_t index) {
    if (index >= g_frame_count * 8) {
        return true;
    }

    return (g_frame_bitmap[index / 8] & static_cast<uint8_t>(1u << (index % 8))) != 0;
}

// Initialize the PMM by setting up a bitmap over the provided physical memory
// pool. The base address and size are aligned to page boundaries first.
void memory_pmm_init(uintptr_t memory_start, size_t memory_size) {
    g_frame_base_address = align_up(memory_start, MEMORY_PAGE_SIZE);
    const size_t aligned_size = align_down(memory_size, MEMORY_PAGE_SIZE);

    g_frame_count = aligned_size / MEMORY_PAGE_SIZE;
    g_used_frame_count = g_frame_count;
    g_mapping_count = 0;

    for (size_t i = 0; i < sizeof(g_frame_bitmap); ++i) {
        g_frame_bitmap[i] = 0xFF;
    }
}

// Mark a physical memory range as usable by the PMM.
void memory_pmm_mark_usable_region(uintptr_t base, size_t size) {
    if (g_frame_count == 0 || size == 0) {
        return;
    }

    const uintptr_t aligned_base = align_up(base, MEMORY_PAGE_SIZE);
    const uintptr_t aligned_end = align_down(base + size, MEMORY_PAGE_SIZE);
    if (aligned_end <= aligned_base) {
        return;
    }

    const uintptr_t pool_start = g_frame_base_address;
    const uintptr_t pool_end = g_frame_base_address + (g_frame_count * MEMORY_PAGE_SIZE);
    const uintptr_t region_start = aligned_base < pool_start ? pool_start : aligned_base;
    const uintptr_t region_end = aligned_end > pool_end ? pool_end : aligned_end;
    if (region_end <= region_start) {
        return;
    }

    const size_t start_frame = static_cast<size_t>((region_start - pool_start) / MEMORY_PAGE_SIZE);
    const size_t end_frame = static_cast<size_t>((region_end - pool_start) / MEMORY_PAGE_SIZE);

    for (size_t frame = start_frame; frame < end_frame && frame < g_frame_count; ++frame) {
        if (bitmap_test(frame)) {
            bitmap_clear(frame);
            if (g_used_frame_count > 0) {
                --g_used_frame_count;
            }
        }
    }
}

// Initialize the PMM from a Multiboot memory map. Usable regions are marked
// as free, while all other memory remains reserved.
void memory_pmm_init_from_multiboot(struct multiboot_info* info) {
    if (info == nullptr || !(info->flags & MULTIBOOT_INFO_MMAP)) {
        return;
    }

    uintptr_t base = 0;
    size_t length = 0;
    uint32_t offset = 0;

    while (offset < info->mmap_length) {
        multiboot_mmap_entry* entry = reinterpret_cast<multiboot_mmap_entry*>(reinterpret_cast<uint8_t*>(info->mmap_addr) + offset);
        uint64_t addr_high = static_cast<uint64_t>(entry->addr_high);
        uint64_t len_high = static_cast<uint64_t>(entry->len_high);
        base = static_cast<uintptr_t>((addr_high << 32) | entry->addr_low);
        length = static_cast<size_t>((len_high << 32) | entry->len_low);

        if (entry->type == MULTIBOOT_MEMORY_AVAILABLE) {
            memory_pmm_mark_usable_region(base, length);
        }

        offset += entry->size + sizeof(entry->size);
    }
}

// Reserve a range of physical memory so it is not allocated by the PMM.
void memory_pmm_reserve_region(uintptr_t base, size_t size) {
    if (g_frame_count == 0 || size == 0) {
        return;
    }

    const uintptr_t aligned_base = align_up(base, MEMORY_PAGE_SIZE);
    const uintptr_t aligned_end = align_down(base + size, MEMORY_PAGE_SIZE);
    if (aligned_end <= aligned_base) {
        return;
    }

    const uintptr_t pool_start = g_frame_base_address;
    const uintptr_t pool_end = g_frame_base_address + (g_frame_count * MEMORY_PAGE_SIZE);
    const uintptr_t region_start = aligned_base < pool_start ? pool_start : aligned_base;
    const uintptr_t region_end = aligned_end > pool_end ? pool_end : aligned_end;
    if (region_end <= region_start) {
        return;
    }

    const size_t start_frame = static_cast<size_t>((region_start - pool_start) / MEMORY_PAGE_SIZE);
    const size_t end_frame = static_cast<size_t>((region_end - pool_start) / MEMORY_PAGE_SIZE);

    for (size_t frame = start_frame; frame < end_frame && frame < g_frame_count; ++frame) {
        if (!bitmap_test(frame)) {
            bitmap_set(frame);
            ++g_used_frame_count;
        }
    }
}

// Allocate one free physical frame.
void* memory_pmm_alloc_frame(void) {
    for (size_t frame = 0; frame < g_frame_count; ++frame) {
        if (!bitmap_test(frame)) {
            bitmap_set(frame);
            ++g_used_frame_count;

            const uintptr_t physical_address = g_frame_base_address + (frame * MEMORY_PAGE_SIZE);
            return reinterpret_cast<void*>(physical_address);
        }
    }

    return nullptr;
}

// Free a previously allocated physical frame.
void memory_pmm_free_frame(void* frame) {
    const uintptr_t physical_address = reinterpret_cast<uintptr_t>(frame);

    if (physical_address < g_frame_base_address) {
        return;
    }

    const size_t frame_index = static_cast<size_t>((physical_address - g_frame_base_address) / MEMORY_PAGE_SIZE);

    if (frame_index < g_frame_count && bitmap_test(frame_index)) {
        bitmap_clear(frame_index);
        if (g_used_frame_count > 0) {
            --g_used_frame_count;
        }
    }
}

// Return the number of free frames.
size_t memory_pmm_get_free_frame_count(void) {
    return g_frame_count > g_used_frame_count ? g_frame_count - g_used_frame_count : 0;
}

// Return the number of frames currently in use.
size_t memory_pmm_get_used_frame_count(void) {
    return g_used_frame_count;
}

// Reset the VMM mapping table.
void memory_vmm_init(void) {
    g_mapping_count = 0;
    for (size_t i = 0; i < 256; ++i) {
        g_page_mappings[i].present = false;
        g_page_mappings[i].virtual_page = 0;
        g_page_mappings[i].physical_frame = 0;
        g_page_mappings[i].writable = false;
    }
}

// Add a mapping from a virtual page to a physical frame.
bool memory_vmm_map_page(uintptr_t virtual_page, uintptr_t physical_frame, bool writable) {
    if (g_mapping_count >= 256) {
        return false;
    }

    const uintptr_t aligned_virtual = align_down(virtual_page, MEMORY_PAGE_SIZE);
    const uintptr_t aligned_physical = align_down(physical_frame, MEMORY_PAGE_SIZE);

    for (size_t i = 0; i < g_mapping_count; ++i) {
        if (g_page_mappings[i].virtual_page == aligned_virtual) {
            g_page_mappings[i].physical_frame = aligned_physical;
            g_page_mappings[i].present = true;
            g_page_mappings[i].writable = writable;
            return true;
        }
    }

    g_page_mappings[g_mapping_count].virtual_page = aligned_virtual;
    g_page_mappings[g_mapping_count].physical_frame = aligned_physical;
    g_page_mappings[g_mapping_count].present = true;
    g_page_mappings[g_mapping_count].writable = writable;
    ++g_mapping_count;
    return true;
}

// Remove a mapping for a virtual page.
bool memory_vmm_unmap_page(uintptr_t virtual_page) {
    const uintptr_t aligned_virtual = align_down(virtual_page, MEMORY_PAGE_SIZE);

    for (size_t i = 0; i < g_mapping_count; ++i) {
        if (g_page_mappings[i].virtual_page == aligned_virtual) {
            g_page_mappings[i].present = false;
            g_page_mappings[i].virtual_page = 0;
            g_page_mappings[i].physical_frame = 0;
            g_page_mappings[i].writable = false;
            return true;
        }
    }

    return false;
}

// Translate a virtual address into a physical address using the software table.
uintptr_t memory_vmm_translate(uintptr_t virtual_address) {
    const uintptr_t aligned_virtual = align_down(virtual_address, MEMORY_PAGE_SIZE);

    for (size_t i = 0; i < g_mapping_count; ++i) {
        if (g_page_mappings[i].present && g_page_mappings[i].virtual_page == aligned_virtual) {
            const uintptr_t offset = virtual_address - aligned_virtual;
            return g_page_mappings[i].physical_frame + offset;
        }
    }

    return 0;
}
