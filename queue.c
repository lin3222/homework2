#include "queue.h"
#include <math.h>
#include <stddef.h>

/* 队列。在此实现接口，可添加 static 辅助函数。-2 表示尚未完成。 */

/* 05 如影随形 */
int enqueue(TrailQueue *q, Position pos) {
    if(q==NULL){
        return 0;
    }
    if(q->size==CAPACITY){
        return 0;
    }
    q->data[q->rear]=pos;
    q->rear=(q->rear+1)%CAPACITY;
    q->size++;
    return 1;  /* TODO */
}

int dequeue(TrailQueue *q, Position *pos) {
    if(q==NULL||pos==NULL){
        return 0;
    }
    if(q->size==0){
        return 0;
    }
    *pos=q->data[q->front];
    q->front=(q->front+1)%CAPACITY;
    q->size--;
    return 1;  /* TODO */
}