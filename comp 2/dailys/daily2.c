/*
Author: Lina Chishti
Date: sept 9,2024
Effort: 10 mins
Purpose: This assignment is practice using the left shift operator
and a demonstration on how it effects bits!
*/
#include <stdio.h>
int main(int argc, char* argv[]) 

{
    int x = 1;
    int i;

    for(i = 0; x != 0; i++)
    {
        printf("%u: %u\n", i, x);
         x = x << 1;
    }

    return 0;
}
