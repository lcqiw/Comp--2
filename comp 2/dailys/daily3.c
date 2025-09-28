/***********************************************************
Author: Lina Chishti
Date: September 9th
Effort: 20 minutes
Purpose: This assignments helps me practice with bitwise operators and get
the hang of how they affect the output. And more practice with pointers.
***********************************************************/
#include <stdio.h>

void set_flag(int* pFlag_holder, int flag_position)
{
   (*pFlag_holder |= (1 << flag_position));
}
int check_flag(int Flag_holder, int flag_position)
{
    return(Flag_holder >> flag_position) & 1;
}

int main(int argc, char* argv[])
{
    int flag_holder = 0;
    int i;
    set_flag(&flag_holder, 3);
    set_flag(&flag_holder, 16);
    set_flag(&flag_holder, 31);  

    for( i=31; i>=0; i--)
    {
        printf("%d", check_flag(flag_holder, i));
        if (i%4 == 0)
        {
            printf(" ");
        }
    }
    printf("\n");
    return 0;
}
