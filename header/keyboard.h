#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdbool.h>
#include <stdint.h>

#define SHIFT_LEFT_PRESSED 0x2A
#define SHIFT_RIGHT_PRESSED 0x36
#define SHIFT_LEFT_RELEASED 0xAA
#define SHIFT_RIGHT_RELEASED 0xB6
#define CAPS_LOCK 0x3A
#define LEFT_ARROW 0x4B
#define RIGHT_ARROW 0x4D
#define UP_ARROW 0x48
#define DOWN_ARROW 0x50
#define KEYBOARD_BUFFER_SIZE 0xF00
#define BACKSPACE 0x08

static const char keymap[] = {
    0, 27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\','z','x','c','v','b','n','m', ',','.','/',
    0, '*',
    0, ' ', 0, 0, 0, 0,
};

static const char keymap_shift[] = {
    0, 27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"','~',
    0, '|','Z','X','C','V','B','N','M','<','>','?',
    0, '*',
    0, ' ', 0, 0, 0, 0,
};

char scancode_to_ascii(uint8_t scancode, bool shift_pressed) {
    if (scancode > 127) {
        return 0;
    }
    return shift_pressed ? keymap_shift[scancode] : keymap[scancode];
}

#endif
