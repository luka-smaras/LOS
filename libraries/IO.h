#ifndef IO_H
#define IO_H

#include <stdint.h>
#include <stddef.h>

void print(const char* c);
void print(const char* c, uint8_t color);
void print_banner();
void input(char* buffer);
void putchar(char c);
#endif // IO_H