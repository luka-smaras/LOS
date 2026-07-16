#include <stdint.h>
#include "vga.h"

void putchar(char c, uint8_t color){
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        return;
    }
    vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = (color << 8) | c;
}

void print(const char* c){
    if (c == nullptr) {
        return;
    }
    for (const char* p = c; *p != '\0'; ++p) {
        putchar(*p, VGA_COLOR);
        cursor_x++;
    }
}


