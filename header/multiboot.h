#ifndef LOS_MULTIBOOT_H
#define LOS_MULTIBOOT_H

// This header contains the constants required by a Multiboot-compliant kernel.
// GRUB and other Multiboot loaders look for this signature in the first bytes
// of the kernel image before handing control to the entry point.

// The magic number that identifies a Multiboot header.
#define MULTIBOOT_HEADER_MAGIC 0x1BADB002

// These flags request useful bootloader features:
// - bit 0: align modules on page boundaries
// - bit 1: provide memory information
#define MULTIBOOT_HEADER_FLAGS 0x00000003

// The checksum must make the 32-bit sum of the header fields equal zero.
#define MULTIBOOT_HEADER_CHECKSUM (-(MULTIBOOT_HEADER_MAGIC + MULTIBOOT_HEADER_FLAGS))

// Multiboot info flag values.
#define MULTIBOOT_INFO_MEMORY 0x00000001
#define MULTIBOOT_INFO_MMAP  0x00000040

// Memory map entry types in the Multiboot information structure.
#define MULTIBOOT_MEMORY_AVAILABLE 1
#define MULTIBOOT_MEMORY_RESERVED  2

// A single entry in the Multiboot memory map.
struct multiboot_mmap_entry {
    uint32_t size;
    uint32_t addr_low;
    uint32_t addr_high;
    uint32_t len_low;
    uint32_t len_high;
    uint32_t type;
} __attribute__((packed));

// The Multiboot information structure is passed to the kernel entry point by the
// bootloader. This is the basic layout used by the loader to describe the boot
// environment, including memory maps and module locations.
struct multiboot_info {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    uint32_t syms[4];
    uint32_t mmap_length;
    uint32_t mmap_addr;
    uint32_t drives_length;
    uint32_t drives_addr;
    uint32_t config_table;
    uint32_t boot_loader_name;
    uint32_t apm_table;
    uint32_t vbe_control_info;
    uint32_t vbe_mode_info;
    uint16_t vbe_mode;
    uint16_t vbe_interface_seg;
    uint16_t vbe_interface_off;
    uint16_t vbe_interface_len;
};

#endif
