#include "../kernel/drivers/vga.h"
#include "../kernel/drivers/keyboard.h"
#include "../libraries/IO.h"
#include "../libraries/string.h"


void print(const char* c){
    if (c == nullptr) {
        return;
    }
    for (const char* p = c; *p != '\0'; ++p) {
        vga_putchar(*p);
        cursor_x++;
        if(*p == '\n') cursor_y++;
    }
}

//overloadovana funkcija
void print(const char* c, uint8_t color){
    if (c == nullptr) {
        return;
    }
    for (const char* p = c; *p != '\0'; ++p) {
        vga_putchar(*p, color);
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


void input(char* buffer)
{
    vga_putchar('_', VGA_COLOR_INPUT);
    size_t i = 0;
    while (i + 1 < KEYBOARD_BUFFER_SIZE) {
        char c = kb_getch();
        if (c == '\n') {
            vga_putchar(' ');
            break;
        }
        if (c == BACKSPACE) {
            if (i > 0) {
                vga_putchar(' ');
                --i;
                if (cursor_x > 0) {
                    --cursor_x;
                } else if (cursor_y > 0) {
                    --cursor_y;
                    cursor_x = VGA_WIDTH - 1;
                }
                vga_putchar(' ', 0x33);
            }
            continue;
        }
        buffer[i] = c;
        vga_putchar(c, VGA_COLOR_INPUT);
        cursor_x++;
        vga_putchar('_', VGA_COLOR_INPUT);
        i++;
    }
    buffer[i] = '\0';
    vga_putchar('\n', VGA_COLOR_INPUT);
    if(cursor_y == 25){
        vga_scroll();
        cursor_y--;
    }
        
}
void putchar(char c){
    vga_putchar(c);
}
