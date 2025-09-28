#include <stdio.h>

char* reverse (char* str)
{
    char *start = str;
    char *end = str;
    while (*end != '\0')
{
    end++;
}
    end --;

    while (start < end)
    {
        char temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
    return str;
}