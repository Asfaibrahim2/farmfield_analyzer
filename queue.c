#include "queue.h"
#include <stdio.h>

void initialize_queue(Queue* q){ q->front=q->rear=-1; }
bool is_empty(const Queue* q){ return q->front==-1; }
bool is_full(const Queue* q){ return q->rear==MAX_QUEUE_SIZE-1; }

void enqueue(Queue* q,int val){
    if(is_full(q)){ printf("Queue full\n"); return; }
    if(is_empty(q)) q->front=0;
    q->rear++; q->items[q->rear]=val;
}
int dequeue(Queue* q){
    if(is_empty(q)){ printf("Queue empty\n"); return -1; }
    int val=q->items[q->front];
    q->front++;
    if(q->front>q->rear) initialize_queue(q);
    return val;
}
