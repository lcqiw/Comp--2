/*
Author: Lina Chishti
Date: sept 14
Effort: 20 mins

*/
#include <stdio.h>

void set_flag(unsigned int* pflag_holder, int flag_position)
{
   (*pflag_holder |= (1 << flag_position));
}
int check_flag(unsigned int flag_holder, int flag_position)
{
    return(flag_holder >> flag_position & 1);
}

void unset_flag(unsigned int* flag_holder, int flag_position)
 {
    *flag_holder &= ~(1 <<  flag_position);
 }
 

void display_32_flags(unsigned int flag_holder)
{
    for (int i = 31; i>= 0; i--) 
    {
        printf("%d", (flag_holder >> i) & 1);
        if ( i % 4 == 0) 
        {
            printf (" "); // how do i make it continue
        }
    }
    printf ("\n");
}

int main(int argc, char* argv[])
{
    unsigned int flag_holder = 0;

    set_flag(&flag_holder, 3);
    set_flag(&flag_holder, 16);
    set_flag(&flag_holder, 31);

    display_32_flags(flag_holder);

    unset_flag(&flag_holder, 31);
    unset_flag(&flag_holder, 3);
    set_flag(&flag_holder, 9);

    display_32_flags(flag_holder);

    return 0;
    
}