#ifndef QUEUE_H
#define QUEUE_H
#include <stdbool.h>
#define MAX_QUEUE_SIZE 50

typedef struct{
    int items[MAX_QUEUE_SIZE];
    int front,rear;
} Queue;

void initialize_queue(Queue* q);
bool is_empty(const Queue* q);
bool is_full(const Queue* q);
void enqueue(Queue* q,int val);
int dequeue(Queue* q);
#endif
