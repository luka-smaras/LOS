#include "string.h"

size_t strlen(const char* str){
    size_t len = 0;
    while(str[len] != '\0') len++;

    return len;
}

bool strcomp(const char* str1, const char* str2){
    size_t i = 0;
    while(str1[i] != '\0' && str2[i] != '\0'){
        if(str1[i] != str2[i]) return false;
        i++;
    }
    return (str1[i] == '\0' && str2[i] == '\0');
}

void toupper(char* str){
    size_t i = 0;
    while(str[i] != '\0' && str[i] >= 'a' && str[i] <= 'z'){
        str[i] = str[i] - 32;
        i++;
    }
}

void tolower(char* str){
    size_t i = 0;
    while(str[i] != '\0' && str[i] >= 'A' && str[i] <= 'Z'){
        str[i] = str[i] + 32;
        i++;
    }
}

char tochar(size_t num){
    return num + 48;
}