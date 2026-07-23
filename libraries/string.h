#ifndef STRING_H
#define STRING_H

#include <stddef.h>
#include <stdbool.h>

size_t strlen(const char* str){
    size_t len = 0;
    while(str[len] != '\0') len++;
    return len;
}

bool strcomp(const char* str1, const char* str2){
    size_t i = 0;
    while(str1[i]!='\0' && str2[i]!='\0'){
        if(str1[i] != str2[i]) return false;
        i++;
    }
    return (str1[i]=='\0'&&str2[i]=='\0');
}



#endif // STRING_H
