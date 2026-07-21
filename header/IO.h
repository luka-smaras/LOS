#ifndef IO_H
#define IO_H

#include <stdint.h>
#include <stddef.h>
#include "../kernel/drivers/vga.h"
#include "../kernel/drivers/keyboard.h"
#include "string.h"

static inline uint8_t inb(uint16_t port) {
    uint8_t value;
    __asm__ volatile("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}


void putchar(char c){
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        return;
    }
    vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = (VGA_COLOR_OUTPUT << 8) | c;
}

//overloadovana funkcija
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
        putchar(*p);
        cursor_x++;
    }
}

//overloadovana funkcija
void print(const char* c, uint8_t color){
    if (c == nullptr) {
        return;
    }
    for (const char* p = c; *p != '\0'; ++p) {
        putchar(*p, color);
        cursor_x++;
    }
}

void print_banner(){
    print("================================================================================\n\n");
    print("     =========\n");
    print("    ==       ==\n");
    print("   ==         ==\n");
    print("  ==           ==\n");
    print("  ==           ==\n");
    print("   ==         ==\n");
    print("    ==       ==\n");
    print("     =========\n");
    print("     =========\n");
    print("     =========                                       LOS v0.1\n");
    print("     =========\n");
    print("     =========\n");
    print("     =========              ==========\n");
    print("     =========             ==        ==\n");
    print("     =======================          ==\n");
    print("     ======================            ==\n");
    print("     ======================            ==\n");
    print("     =======================          ==\n");
    print("                           ==        ==\n");
    print("                            ==========\n");
    print("\n================================================================================\n");
}
char getchar(){
    static bool shift_pressed = false;
    static bool caps_lock = false;
    static uint8_t last_make = 0;
    while (true) {
        // Wait until output buffer has data (status port 0x64, bit 0)
        while (!(inb(0x64) & 1)) {
            ;
        }
        uint8_t scancode = inb(0x60);

        if (scancode == SHIFT_LEFT_PRESSED || scancode == SHIFT_RIGHT_PRESSED) {
            shift_pressed = true;
            continue;
        }
        if (scancode == SHIFT_LEFT_RELEASED || scancode == SHIFT_RIGHT_RELEASED) {
            shift_pressed = false;
            continue;
        }

        if (scancode == CAPS_LOCK) {
            caps_lock = !caps_lock;
            continue;
        }

        // Handle break codes (key release)
        if (scancode & 0x80) {
            uint8_t released = scancode & 0x7F;
            if (released == last_make) last_make = 0;
            continue;
        }

        // If this make code is the same as the last one we've seen and not released yet, skip it
        if (scancode == last_make) {
            continue;
        }

        last_make = scancode;

        char ch = scancode_to_ascii(scancode, shift_pressed ^ caps_lock);
        if (ch != 0) {
            return ch;
        }
    }
}
void clr(){
    for(cursor_y = 0; cursor_y < VGA_HEIGHT; ++cursor_y)
        for(cursor_x = 0; cursor_x < VGA_WIDTH; ++cursor_x)
            putchar('\0', BLACK);
    cursor_x=0;
    cursor_y=0;
}

void input(char* buffer)
{
    putchar('_', VGA_COLOR_INPUT);
    size_t i = 0;
    while (i + 1 < KEYBOARD_BUFFER_SIZE) {
        char c = getchar();
        if (c == '\n') {
            putchar(' ');
            break;
        }
        if (c == BACKSPACE) {
            if (i > 0) {
                putchar(' ');
                --i;
                if (cursor_x > 0) {
                    --cursor_x;
                } else if (cursor_y > 0) {
                    --cursor_y;
                    cursor_x = VGA_WIDTH - 1;
                }
                putchar('_', VGA_COLOR_INPUT);
            }
            continue;
        }
        buffer[i] = c;
        putchar(c, VGA_COLOR_INPUT);
        cursor_x++;
        putchar('_', VGA_COLOR_INPUT);
        i++;
    }
    buffer[i] = '\0';
    putchar('\n', VGA_COLOR_INPUT);
}



#endif // IO_H