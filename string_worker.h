#ifndef STRINGWORKER
#define STRINGWORKER

#include "strings_array.h"

char* load_string(const char* msg);

STATUS make_sentences(char*** point_out_string_array, size_t* point_out_size, char* string);

#endif