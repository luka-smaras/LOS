#ifndef STRING_H
#define STRING_H

#include <stddef.h>
#include <stdbool.h>

size_t strlen(const char* str);
bool strcomp(const char* str1, const char* str2);
void toupper(char* str);
void tolower(char* str);
char toint(size_t num);

#endif //STRING_H
