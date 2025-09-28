#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include "my_string.h"



int main(int argc, char* argv[]) 
{
    MY_STRING hMy_string = NULL;
    FILE* fp = NULL;
    int word_length = 29;


    hMy_string = my_string_init_default();
    if (hMy_string == NULL) 
    {
        fprintf(stderr, "Failed to initialize MY_STRING.\n");
        return 1;
    }

    
    fp = fopen("dictionary.txt", "r");
    if (fp == NULL)
     {
        printf("Failed to open file.\n");
        my_string_destroy(&hMy_string);
        return 1;
    }

    while (my_string_extraction(hMy_string, fp))
     {
        if (my_string_get_size(hMy_string) == word_length)
         {
            my_string_insertion(hMy_string, stdout);
            printf("\n");
        }
    }

    fclose(fp);
    my_string_destroy(&hMy_string);

    return 0;
}


