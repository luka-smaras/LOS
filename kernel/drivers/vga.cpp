#include "vga.h"

const uint16_t VGA_COLOR_INPUT = GREEN;
const uint16_t VGA_COLOR_OUTPUT = LIGHT_GREY;

int vga_mode = 0;
volatile uint16_t* vga_buffer = (volatile uint16_t*)VGA_MEMORY_ADDRESS;
size_t cursor_x = 0;
size_t cursor_y = 0;


void vga_putchar(char c){
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        return;
    }
    vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = (VGA_COLOR_OUTPUT << 8) | c;
}

//overloadovana funkcija
void vga_putchar(char c, uint8_t color){
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        return;
    }
    vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = (color << 8) | c;
}
void vga_clear_screen(){
    for(cursor_y = 0; cursor_y < VGA_HEIGHT; ++cursor_y)
        for(cursor_x = 0; cursor_x < VGA_WIDTH; ++cursor_x)
            vga_putchar('\0');
    cursor_x=0;
    cursor_y=0;
}
void vga_scroll(){
    for(size_t y = 0; y < VGA_HEIGHT-1; y++){
        for(size_t x = 0; x < VGA_WIDTH; x++){
            size_t newchar = (y+1) * VGA_WIDTH + x;
            size_t oldchar = y * VGA_WIDTH + x;
            vga_buffer[oldchar] = vga_buffer[newchar];
        }
    }
    for(size_t x = 0; x < VGA_WIDTH; x++){
        size_t ch = (VGA_HEIGHT-1) * VGA_WIDTH + x;
        vga_buffer[ch] = ' ';
    }
}