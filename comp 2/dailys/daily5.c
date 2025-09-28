/*
Author: Lina Chishti
Date: sept 16
Effort: 20 mins
Purpose: this assignment plays around with arrays within the display and 
how to call them within a function and display as bits.
***********************************************************/
#include <stdio.h>

void set_flag(unsigned int flag_holder[], int flag_position);
void unset_flag(unsigned int flag_holder[], int flag_position);
int check_flag(unsigned int flag_holder[], int flag_position);
void display_flags_as_array(unsigned int flag_holder);
void display_flags(unsigned int flag_holder[], int size);

void set_flag(unsigned int flag_holder[], int flag_position)
 {
    int bit_index = flag_position % 32;
    int array_index = flag_position / 32;
    flag_holder[array_index] |= (1 << bit_index);
 } 

int check_flag(unsigned int flag_holder[], int flag_position) 
{
    int bit_index = flag_position % 32;
    int array_index = flag_position / 32;
    return (flag_holder[array_index] >> bit_index) & 1;  
}

void unset_flag(unsigned int flag_holder[], int flag_position)
 {
    int bit_index = flag_position % 32;
    int array_index = flag_position / 32;
    flag_holder[array_index] &= ~(1 << bit_index);  
    
}

void display_flags_as_array(unsigned int flag_holder)
 {
    for (int n = 0; n < 32; n++) {
        printf("%d", (flag_holder >> n) & 1);  
        if ((n + 1) % 4 == 0) printf(" ");     
    }
    printf("\n");
}

void display_flags(unsigned int flag_holder[], int size)
 {
    for (int i = 0; i < size; i++) {
        display_flags_as_array(flag_holder[i]);  
    }
}

int main(int argc, char* argv[])
 {
    unsigned int flag_holder[5] = { 0 };  
    
    set_flag(flag_holder, 3);
    set_flag(flag_holder, 16);
    set_flag(flag_holder, 31);
    set_flag(flag_holder, 87);
    display_flags(flag_holder, 5); 
    
    printf("\n\n");
    

    unset_flag(flag_holder, 31);
    unset_flag(flag_holder, 3);
    set_flag(flag_holder, 99);
    set_flag(flag_holder, 100);
    display_flags(flag_holder, 5);  
    
    return 0;
}
