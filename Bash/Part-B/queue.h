#ifndef QUEUE_H
#define QUEUE_H
#include"display.h"

typedef struct node{
    char* val;
    struct node* next;
}node;

typedef struct queue{
    int size;
    node* front;
    node* rear;
}queue;

node* createnode(char* value);

queue* enqueue(queue* Q, char* value);

queue* dequeue(queue* Q);
#endif