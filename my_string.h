#ifndef STRING
#define STRING

#include <stddef.h>

size_t my_strlen(const char* string);

char* my_strtok(char* string,const char* delim);

char* my_readline(const char*info);

char* my_strncat(char* dest, const char* src, size_t count);

char* my_strcat(char* dest, const char* src);

char* my_strcpy(char* dest, const char* src);

#endif