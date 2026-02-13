#include <stdlib.h>
#include <stdio.h>

#include "string_worker.h"
#include <time.h>

/*
gcc -o lab4_b strings_array.c my_string_worker.c main.c my_string.c
gcc -o lab4_a strings_array.c string_worker.c main.c -lreadline

kal? FWAF. faw ! fwafw gawg awg w ga wg awgh aw!
*/



//valgrind ./lab4_a < test.txt
//valgrind ./lab4_b < test.txt

int main(int argc, char argv[]){
    STATUS status = OK;
    clock_t start, end;
    double time;
    
    while(status == OK){
        start = clock();

        char* string = load_string("Введите строку - ");
        if(string == NULL)
            break;

        end = clock();
        time = ((double) (end - start)) / CLOCKS_PER_SEC;
        printf("\n-----Время выполнения чтения: %f секунд-----\n\n", time);

        printf("Ваша строка = \'%s\'\n", string);
        char** strings_array = NULL;
        size_t size_array = 0;

        start = clock();
        status = make_sentences(&strings_array, &size_array, string);
        end = clock();
        time = ((double) (end - start)) / CLOCKS_PER_SEC;
        printf("\n-----Время выполнения спец функции: %f секунд-----\n\n", time);

        if(status == OK){
            printf("Предложения:\n");
            print_strings(strings_array, size_array);
            printf("\n");
        }
        free_strings(strings_array, size_array);
        free(string);
        string = NULL;
        
    }
    return 0;
}