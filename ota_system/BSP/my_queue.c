#include "my_queue.h"

void Queue_Init(my_Queue_t *q,void *p[], void (*callback)(void *pUser, void *pData))
{
    q->front = 0;
    q->rear = 0;
    q->callback = callback;
    for(int i = 0;i < QUEUE_MAX_LEN;i++){
        q->pData[i] = p[i];
    }
}

int Queue_IsEmpty(my_Queue_t *q)
{
    if(q->front == q->rear){
        return 0;
    }
    return -1;
}

int Queue_IsFull(my_Queue_t *q)
{
    if((q->rear + 1) % QUEUE_MAX_LEN == q->front){
        return 0;
    }
    return -1;
}

int Queue_EnQueue(my_Queue_t *q,void *p)
{
    if(Queue_IsFull(q) == 0){
        return -1;
    }
//    q->pData[q->rear] = p;
    q->callback(q,p);
    q->rear = (q->rear + 1) % QUEUE_MAX_LEN;
    return 0;
}

void *Queue_DeQueue(my_Queue_t *q)
{
    if(Queue_IsEmpty(q) == 0){
        return NULL;
    }
    void *p = NULL;
    p = q->pData[q->front];
    q->front = (q->front + 1) % QUEUE_MAX_LEN;
    return p;
}

void *Queue_Peek(my_Queue_t *q)
{
    if(Queue_IsEmpty(q) == 0){
        return NULL;
    }
    return q->pData[q->front];
}