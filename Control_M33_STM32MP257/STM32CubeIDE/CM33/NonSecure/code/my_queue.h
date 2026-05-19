#ifndef __MY_QUEUE_H__
#define __MY_QUEUE_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include "main.h"

#define QUEUE_SIZE 10

    typedef struct
    {
        uint8_t data[QUEUE_SIZE];
        uint8_t head;
        uint8_t tail;
        uint8_t count;
    } MyQueue;

    void MyQueue_Init(MyQueue *queue);
    bool MyQueue_Enqueue(MyQueue *queue, uint8_t item);
    bool MyQueue_Dequeue(MyQueue *queue, uint8_t *item);
    bool MyQueue_IsEmpty(MyQueue *queue);
    bool MyQueue_IsFull(MyQueue *queue);

#ifdef __cplusplus
}
#endif
#endif // __MY_QUEUE_H__
