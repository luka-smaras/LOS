#include "keyboard.h"
#include "io_ports.h"

char scancode_to_ascii(uint8_t scancode, bool shift_pressed) {
    if (scancode > 127) {
        return 0;
    }
    return shift_pressed ? keymap_shift[scancode] : keymap[scancode];
}

char kb_getch(){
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
