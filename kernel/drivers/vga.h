#ifndef VGA_H
#define VGA_H

#include <stddef.h>
#include <stdint.h>

enum vga_color {
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    BROWN = 6,
    LIGHT_GREY = 7,
    DARK_GREY = 8,
    LIGHT_BLUE = 9,
    LIGHT_GREEN = 10,
    LIGHT_CYAN = 11,
    LIGHT_RED = 12,
    LIGHT_MAGENTA = 13,
    LIGHT_BROWN = 14,
    WHITE = 15
};

const uint16_t VGA_WIDTH = 80;
const uint16_t VGA_HEIGHT = 25;
const uint16_t VGA_MEMORY_SIZE = VGA_WIDTH * VGA_HEIGHT * 2;

extern const uint16_t VGA_COLOR_INPUT;
extern const uint16_t VGA_COLOR_OUTPUT;

#define VGA_MEMORY_ADDRESS 0xB8000

extern int vga_mode;
extern volatile uint16_t* vga_buffer;
extern size_t cursor_x;
extern size_t cursor_y;

void vga_putchar(char c);
void vga_putchar(char c, uint8_t color);
void vga_clear_screen();
void vga_scroll();

#endif