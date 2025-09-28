#include <stdio.h>
#include <stdlib.h>
#include "priority_queue.h"

int main(int argc, char* argv[])
{
    
    PRIORITY_QUEUE hQueue = NULL;
    hQueue = priority_queue_init_default();
   
    if (hQueue == NULL){
        printf("failed to create new queue\n");
        exit(1);
    }
    priority_queue_insert(hQueue, 10, 5);
    priority_queue_insert(hQueue, 20, 8);
    priority_queue_insert(hQueue, 15, 7);

 
    while (priority_queue_is_empty(hQueue) != TRUE)
    {
        printf("%d\n", priority_queue_front(hQueue, NULL));
        priority_queue_service(hQueue);
    }
    priority_queue_destroy(&hQueue);
}