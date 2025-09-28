/**********************************************************************
Program: Program 2
Author: Lina Chishti
Date: dec 6th
Time spent: 5 hours 
Purpose:The purpose of this program is to create a queue, a data structure where items are
added at the back and removed from the front . It uses a linked list to store the items.
***********************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

int main(int argc, char* argv[])
{
    int c;
    scanf("%d",&c);

    while(c--)
    {
        int l, m;
        scanf("%d %d", &l, &m);
        
        int *car_lengths = (int*)malloc(m* sizeof(int));
        int *car_sides = (int*)malloc(m* sizeof(int));

          if (car_lengths == NULL || car_sides == NULL) 
        {
            printf("Failed to allocate memory");
            exit(1);
        }
        for( int j = 0; j < m; j++)
        {
            char side[6];
            scanf("%d %s", &car_lengths[j], side);
            car_sides[j] = (side[0] == 'l') ? 0 : 1;// 0 = left, 1 = right
        }
        int trips = 0;
        int ferry_side = 0;

        int i = 0;
        while ( i < m)
        {
            int current_load = 0;

            while (i < m && car_sides[i] == ferry_side && current_load + car_lengths[i] <= l * 100) 
            {
                current_load += car_lengths[i];
                i++;  
            }

            trips++;
            ferry_side = 1 - ferry_side; 
        }

        printf("%d\n", trips);

        free(car_lengths);
        free(car_sides);
    }
    return 0;
}