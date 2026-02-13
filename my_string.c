#include "my_string.h"
#include <stdlib.h>
#include <stdio.h>




size_t my_strlen(const char* string){
    size_t size = 0;
    while(string && *string != '\0'){
        string++;
        size++;
    }
    return size;
}


char* my_strncpy(char* str, const char* info, size_t count) {
    char* copy = str;
    for (size_t i = 0; i < count; i++) {
        *str = *info;
        str += 1;
        info += 1;
    }
    return copy;
}


int check_elem_in_delim(char elem,const char* delim){
    while(*delim != '\0'){
        if(elem == *delim)
            return 1;
        delim++;
    }
    return 0;
}


char* my_strtok(char* string,const char* delim){
    static char* point_start = NULL;
    if(string)
        point_start = string;
    if(!point_start || !delim)
        return NULL;
    size_t size_delim = my_strlen(delim);
    int was_delim = 0;
    char* old_start = point_start;
    if(*point_start == '\0')
        return NULL;
    while(*point_start != '\0'){
        int elem_is_delim = check_elem_in_delim(*point_start, delim);
        if(elem_is_delim){
            was_delim = 1;
            *point_start = '\0';
        }
        else if(was_delim && *old_start != '\0')
            return old_start;
        else if(was_delim && !elem_is_delim){
            old_start = point_start;
            was_delim = 0;
        }
        point_start++;
    }
    return old_start;
}

char* my_readline(const char*info){
    printf("%s",info);
    char* str = NULL;
    size_t len = 1;
    char buf[101] = {};
    int sc = 0;
    while((sc = scanf("%100[^\n]",buf)) != EOF && sc != 0){
        len += 100;
        char* new_str = realloc(str,len*sizeof(char));
        if(new_str == NULL){
            free(str);
            return NULL;
        }
        str = new_str;
        my_strncpy(str+len-101, buf, 100);
    }
    if(sc == 0 && str == NULL) 
        str = calloc(1,sizeof(char));
    getchar();
    return str;
}


char* my_strncat(char *dest, const char *src, size_t count){
    if(!dest)
        return dest;
    char* end_dest = dest + my_strlen(dest);
    for(size_t i = 0; i < count; i++){
        if(src[i] == '\0')
            break;
        *end_dest = src[i];
        end_dest++;
    }    
    return dest;
}


char* my_strcat(char *dest, const char *src){
    if(!dest)
        return dest;
    char* end_dest = dest + my_strlen(dest);
    size_t count = my_strlen(src);
    for(size_t i = 0; i < count; i++){
        if(src[i] == '\0')
            break;
        *end_dest = src[i];
        end_dest++;
    }    
    return dest;
}


char* my_strcpy(char* dest, const char* src){
    if(!dest || !src)
        return dest;
    size_t count_elem = my_strlen(src);
    for(size_t i = 0; i < count_elem; i++)
        dest[i] = src[i];
    return dest;
}