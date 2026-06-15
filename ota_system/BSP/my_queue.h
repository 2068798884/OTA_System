#ifndef __MY_QUEUE_H
#define __MY_QUEUE_H

#define    QUEUE_MAX_LEN       10

#include <stdint.h>
#include <stdlib.h>

typedef struct{
    void *pData[QUEUE_MAX_LEN];
    void (*callback)(void *pUser, void *pData);
    int front;
    int rear;
}my_Queue_t;


void Queue_Init(my_Queue_t *q,void *p[], void (*callback)(void *pUser, void *pData));
int Queue_IsEmpty(my_Queue_t *q);
int Queue_IsFull(my_Queue_t *q);
int Queue_EnQueue(my_Queue_t *q,void *p);
void *Queue_DeQueue(my_Queue_t *q);
void *Queue_Peek(my_Queue_t *q);


#endif