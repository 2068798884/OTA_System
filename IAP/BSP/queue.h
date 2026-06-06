#ifndef __QUEUE_H
#define __QUEUE_H

#define     QUEUE_MAX_LEN       10

#include <stdint.h>
#include <stdlib.h>

typedef struct{
    void *pData[QUEUE_MAX_LEN];
    void (*callback)(void *pUser, void *pData);
    int front;
    int rear;
}Queue_t;


void Queue_Init(Queue_t *q,void *p[], void (*callback)(void *pUser, void *pData));
int Queue_IsEmpty(Queue_t *q);
int Queue_IsFull(Queue_t *q);
int Queue_EnQueue(Queue_t *q,void *p);
void *Queue_DeQueue(Queue_t *q);
void *Queue_Peek(Queue_t *q);


#endif