#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

struct node;
typedef struct node Node;

struct node
{
    int input;
    Node* next;
    Node* previous;
};

struct queue
{
    Node* front;
    Node* back;
};

typedef struct queue Queue;

QUEUE queue_init_default(void)
{
    Queue* pQ = (Queue*)malloc(sizeof(Queue));
    if(pQ != NULL)
    {
        pQ->front = NULL;
        pQ->back = NULL;
    }
    return pQ;
}
Status queue_insert(QUEUE hQueue, int value)
{
    Queue* pQ = (Queue*)hQueue;
    Node* temp= (Node*)malloc(sizeof(Node));
    if(temp == NULL)
    {
        return FAILURE;
    }
    temp->input = value;
    temp->next = NULL;
    temp->previous = NULL;

    if(pQ->back == NULL)
    {
        pQ->front = temp;
        pQ->back = temp;
        return SUCCESS;
    }
    pQ->back->next = temp;
    temp->previous = pQ->back;
    pQ->back = temp;

    return SUCCESS;
}

Status queue_service(QUEUE hQueue)
{
    Queue* pQ= (Queue*)hQueue;
    Node* temp = pQ->front;
    if(pQ->front == NULL)
    {
        return FAILURE;
    }
    if(pQ->front->next == NULL)
    {
        pQ->front = NULL;
        pQ->back = NULL;
        return SUCCESS;
    }
    pQ->front = pQ->front->next;
    pQ->front->previous = NULL;
    free(temp);

    return SUCCESS;
}

Boolean queue_is_empty(QUEUE hQueue)
{
    Queue* pQ= (Queue*)hQueue;
    return pQ->front == NULL;
}

int queue_front(QUEUE hQueue, Status* pStatus)
{ 
    Queue* pQ= (Queue*)hQueue;
    if(queue_is_empty(pQ))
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
    return pQ->front->input;
}
void queue_destroy(QUEUE* phQueue)
{
    Queue* pQ = (Queue*) phQueue;
    Node* temp;
    while(pQ->front != NULL)
    {
        temp = pQ->front;
        pQ->front = pQ->front->next;
        free(temp);
    }
    free(phQueue);

    phQueue = NULL;
}
