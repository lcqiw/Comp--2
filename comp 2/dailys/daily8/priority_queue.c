#include <stdio.h>
#include <stdlib.h>
#include "priority_queue.h"

typedef struct pri_que{
    int priority;
    int value;
}Pri_que;

struct queue
{
    int size;
    int capacity;
    Pri_que* data;
};
typedef struct queue Queue;

void fix_up(Pri_que heap[], int index);
void fix_down(Pri_que heap[], int index, int size);
void heapify(Pri_que numbers[], int size);
void heap_sort(Pri_que numbers[], int size);
PRIORITY_QUEUE priority_queue_init_default(void);
Status priority_queue_insert(PRIORITY_QUEUE hQueue, int priority_level, int data_item);
Status priority_queue_service(PRIORITY_QUEUE hQueue);
int priority_queue_front(PRIORITY_QUEUE hQueue, Status* pStatus);
Boolean priority_queue_is_empty(PRIORITY_QUEUE hQueue);
void priority_queue_destroy(PRIORITY_QUEUE* phQueue);
void my_swap(Pri_que* pNum1, Pri_que* pNum2);


void fix_up(Pri_que heap[], int index)
{
    int index_of_parent = (index - 1)/2;
    Pri_que temp;
    if( index >= 1 && heap[index].priority > heap[index_of_parent].priority )
    {
       temp = heap[index];
       heap[index] = heap[index_of_parent];
       heap[index_of_parent] = temp;
       fix_up(heap, index_of_parent);
    }
}

void fix_down(Pri_que heap[], int size, int index)
{
    int index_of_left_child = 2 * index + 1;
    int index_of_right_child = 2 * index + 2;
    int index_of_largest_child;

    if (index_of_left_child < size)
     {
        if (index_of_right_child < size) {
            index_of_largest_child = (heap[index_of_left_child].priority 
            > heap[index_of_right_child].priority)
           ? index_of_left_child : index_of_right_child;
        } else
         {
            index_of_largest_child = index_of_left_child;
        }

        if (heap[index].priority < heap[index_of_largest_child].priority) {
            Pri_que temp = heap[index];
            heap[index] = heap[index_of_largest_child];
            heap[index_of_largest_child] = temp;
            
            fix_down(heap, size, index_of_largest_child);
        }
    }
}



void heapify(Pri_que heap[], int size)
{
    // call fix down on every element of the array starting from
    //the back of array ignoring leaf nodes
    int i;

    int starting_index = ( size / 2)- 1;
    for(i = starting_index; i >= 0; i--)
    {
        fix_down(heap, size, i);
    }
}

void heap_sort(Pri_que numbers[], int size)
{
   // int number_of_iterations = size - 1;
   // heapify the array
    heapify(numbers, size);
    // remove max n-1 times
    for(int i = 0; i < size - 1; i++)
    {
        my_swap(&numbers[0], &numbers[size - 1]);
        size--;
        fix_down(numbers,size, 0);//always call fix down on root
    }
}

PRIORITY_QUEUE priority_queue_init_default(void)
{
    Queue* pQueue;
    pQueue = (Queue*)malloc(sizeof(Queue));
    if(pQueue != NULL)
    {
        pQueue->size = 0;
        pQueue->capacity=1;
        pQueue->data = (Pri_que*)malloc(sizeof(Pri_que) * pQueue->capacity);
        if(pQueue->data == NULL)
        {
        free(pQueue);
        pQueue = NULL;
        }
    }
    return (PRIORITY_QUEUE)pQueue;
}

Status priority_queue_insert(PRIORITY_QUEUE hQueue, int priority_level, int data_item)
{
    Queue* pQueue = (Queue*)hQueue;
    Pri_que* temp;
    int i;
    int index_of_parent;
    
    if (pQueue->size >= pQueue->capacity)
     {
        temp = (Pri_que*)malloc(sizeof(Pri_que) * 2 * pQueue->capacity);
        if (temp == NULL) {
            return FAILURE;
        }
        for (i = 0; i < pQueue->size; i++) {
            temp[i] = pQueue->data[i];
        }
        pQueue->capacity *= 2;
        free(pQueue->data);
        pQueue->data = temp;
    }

    i = pQueue->size;
    pQueue->data[i].priority = priority_level;
    pQueue->data[i].value = data_item;
    index_of_parent = (i - 1) / 2;
    
    while (i > 0 && pQueue->data[i].priority > pQueue->data[index_of_parent].priority) 
    {
        Pri_que temp2 = pQueue->data[i];
        pQueue->data[i] = pQueue->data[index_of_parent];
        pQueue->data[index_of_parent] = temp2;
        i = index_of_parent;
        index_of_parent = (i - 1) / 2;
    }

    pQueue->size++;
    return SUCCESS;
}


Status priority_queue_service(PRIORITY_QUEUE hQueue)
{
    Queue* pQueue = (Queue*)hQueue;
    if (pQueue->size == 0)
     {
        return FAILURE;
    }

    Pri_que temp = pQueue->data[0];
    pQueue->data[0] = pQueue->data[pQueue->size - 1];
    pQueue->data[pQueue->size - 1] = temp;

    pQueue->size--;

    fix_down(pQueue->data, pQueue->size, 0);
    return SUCCESS;
}

int priority_queue_front(PRIORITY_QUEUE hQueue, Status* pStatus)
{   
    Queue* pQueue= (Queue*)hQueue;
    if(priority_queue_is_empty(hQueue))
    {
        if(pStatus != NULL)
        {
            *pStatus = FAILURE;
        }
        return -1;
    }
    if(pStatus != NULL)
    {
        *pStatus = SUCCESS;
    }
    return pQueue->data[0].value;
}
Boolean priority_queue_is_empty(PRIORITY_QUEUE hQueue)
{
    Queue* pQueue= (Queue*)hQueue;
    return (Boolean) (pQueue->size == 0);
}

void priority_queue_destroy(PRIORITY_QUEUE* phQueue)
{  Queue* pQueue= (Queue*)*phQueue;
    free(pQueue->data);
    free(pQueue);
    *phQueue = NULL;
}

void my_swap(Pri_que* pNum1, Pri_que* pNum2)
{
    Pri_que temp;
    temp = *pNum1;
    *pNum1 = *pNum2;
    *pNum2= temp;
}
