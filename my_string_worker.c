#include "string_worker.h"
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "my_string.h"

#define LOADDELIM " \t"
#define DELIM ".!?"

char* load_string(const char* msg){
    char* string = my_readline(msg);
    if(!string)
        return NULL;
    char* new_string = calloc(my_strlen(string) + 1, sizeof(char));
    if(!new_string)
        return NULL;
    size_t index_insert = 0;
    char* start = my_strtok(string, LOADDELIM);
    while(start){
        size_t start_len = my_strlen(start); 
        my_strcat(new_string, start);
        index_insert += start_len;
        new_string[index_insert] = ' ';
        index_insert++;
        start = my_strtok(NULL, LOADDELIM);
    }
    if(index_insert > 0)
        new_string[index_insert - 1] = '\0';
    free(string);
    return new_string;
}

size_t find_first_not_elem(char* string, char elem){
    size_t size = my_strlen(string);
    for(size_t i = 0; i < size; i++)
        if(string[i] != elem)
            return i;
    return size;
}

size_t find_last_not_elem(char* string, char elem){
    size_t size = my_strlen(string);
    if(size == 0)
        return 0;
    size_t index = size - 1;
    while(1){
        if(string[index] != elem || index == 0)
            return index;
        index--;
    }
}


void delete_last_space(char** string){
    size_t index_end_words = find_last_not_elem(*string, ' ');
    size_t size_string = my_strlen(*string);
    if(index_end_words == size_string - 1 || size_string == 0)
        return ;
    (*string)[index_end_words + 1] = '\0';
}


void delete_fist_space(char** string){
    size_t index_start_words = find_first_not_elem(*string, ' ');
    size_t size_string = my_strlen(*string);
    if(index_start_words == size_string){
        (*string)[0] = '\0';
        return ;
    }
    for(size_t i = 0; i < size_string; i++){
        (*string)[i] = (*string)[index_start_words + i];
    }    
    size_t end_string = size_string - index_start_words;
    (*string)[end_string] = '\0';
}


STATUS make_sentence(char** result,char* string){
    char* new_string = my_strtok(string, DELIM);
    if(!new_string)
        return END;
    *result = calloc(my_strlen(new_string) + 1, 1);
    if(!result)
        return MEMORRY;
    my_strcpy(*result, new_string);
    delete_fist_space(result);
    delete_last_space(result);
    (*result)[0] = toupper((*result)[0]);
    return OK;
}

//kal? FWAF. faw ! fwafw gawg awg w ga wg awgh aw!

STATUS make_sentences(char*** point_out_string_array, size_t* point_out_size, char* string){
    if(!point_out_size || !string)
        return NULLPOINT;
    size_t len_string = my_strlen(string);
    char* sentence = NULL;
    char* copy_string = string;
    while(1){
        STATUS make_status;
        if(sentence)
            copy_string = NULL;
        make_status = make_sentence(&sentence, copy_string);
        if(make_status == MEMORRY)
            return MEMORRY;
        if(make_status == END)
            return OK;
        if(my_strlen(sentence) == 0){
            free(sentence);
            continue;
        }
        push_back(point_out_string_array, point_out_size, sentence);
    }
    
}