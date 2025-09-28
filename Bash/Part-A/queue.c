#include"queue.h"

node* createnode(char* value){
    node* D = (node*) malloc(sizeof(node));
    D->next = NULL;
    int n = strlen(value);
    D->val = (char*)malloc((n+1)*sizeof(char));
    D->val[0] = '\0';
    strcpy(D->val, value);
    return D;
}

queue* enqueue(queue* Q, char* value){
    node* D = createnode(value);
    if(Q->size==15) Q = dequeue(Q);
    if(Q->rear == NULL){
        Q->front = D;Q->rear = D;
        Q->size++;
        return Q;
    }
    Q->rear->next = D;
    Q->rear = D;
    Q->size++;
    return Q;
}

queue* dequeue(queue* Q){
    if(Q->front == NULL) return NULL;
    node* temp = Q->front;
    if(Q->front == Q->rear) Q->rear = NULL;
    Q->front = Q->front->next;
    free(temp);
    Q->size--;
    return Q;
}