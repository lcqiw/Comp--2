#ifndef queue_h
#define queue_h
#include "status.h"


typedef void* QUEUE;

QUEUE queue_init_default(void);
Status queue_insert(QUEUE hQueue, int value);///add new
Status queue_service(QUEUE hQueue);//remove
Boolean queue_is_empty(QUEUE hQueue);//checks if empty

int queue_front(QUEUE hQueue, Status* pStatus);//length of car in front
void queue_destroy(QUEUE* phQueue);//free mem

#endif