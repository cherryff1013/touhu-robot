#include "my_queue.h"
#include <ctype.h>

void MyQueue_Init(MyQueue *queue)
{
    queue->head = 0;
    queue->tail = 0;
    queue->count = 0;
}

bool MyQueue_Enqueue(MyQueue *queue, uint8_t item)
{
    if (queue->count < QUEUE_SIZE)
    {
        queue->data[queue->tail] = item;
        queue->tail = (queue->tail + 1) % QUEUE_SIZE;
        queue->count++;
        return true;
    }
    return false; // Queue is full
}

bool MyQueue_Dequeue(MyQueue *queue, uint8_t *item)
{
    if (queue->count > 0)
    {
        *item = queue->data[queue->head];
        queue->head = (queue->head + 1) % QUEUE_SIZE;
        queue->count--;
        return true;
    }
    return false; // Queue is empty
}

bool MyQueue_IsEmpty(MyQueue *queue)
{
    return queue->count == 0;
}

bool MyQueue_IsFull(MyQueue *queue)
{
    return queue->count == QUEUE_SIZE;
}


