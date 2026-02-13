#include "strings_array.h"
#include <stdlib.h>
#include <stdio.h>




STATUS push_back(char*** point_strins_array, size_t* point_size, char* string){
    size_t new_size = *point_size + 1;
    char** new_array = realloc(*point_strins_array,  sizeof(char*)*new_size);
    if(!new_array)
        return MEMORRY;
    new_array[(*point_size)] = string;
    *point_strins_array = new_array;
    *point_size = new_size;
    return OK;
}

void free_strings(char** strings_array, size_t size){
    if(!strings_array)
        return ;
    for(size_t i = 0; i < size; i++)
        free(strings_array[i]);
    free(strings_array);
}

void print_strings(char** strings_array, size_t size){
    if(size == 0 || !strings_array){
        printf("Пусто\n");
        return ;
    }
    for(size_t i = 0; i < size; i++)
        printf("\'%s\'\n", strings_array[i]);
}