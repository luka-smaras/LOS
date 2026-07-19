#ifndef VGA_H
#define VGA_H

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
const uintptr_t VGA_MEMORY_ADDRESS = 0xB8000;
const uint16_t VGA_MEMORY_SIZE = VGA_WIDTH * VGA_HEIGHT * 2;
const uint16_t VGA_COLOR_INPUT = GREEN;
const uint16_t VGA_COLOR_OUTPUT = WHITE;
int vga_mode = 0;

volatile uint16_t* vga_buffer = (volatile uint16_t*)VGA_MEMORY_ADDRESS;
uint16_t cursor_x =0;
uint16_t cursor_y =0;

#endif

