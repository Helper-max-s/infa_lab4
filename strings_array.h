#ifndef STRINGSARRAY
#define STRINGSARRAY

#include <stddef.h>

typedef enum {
    OK,
    MEMORRY,
    OUTOFRANGE,
    NULLPOINT,
    END
}STATUS;



STATUS push_back(char*** point_strins_array, size_t* point_size, char* string);

void free_strings(char** strings_array, size_t size);

void print_strings(char** strings_array, size_t size);

#endif