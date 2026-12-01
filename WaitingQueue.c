#include "WaitingQueue.h"
#include <stdio.h>
#include <stdlib.h>

void initQueue(WaitingQueue* q) {
    q->front = NULL;
    q->rear = NULL;
    q->count = 0;
}



void destroyQueue(WaitingQueue* q) {
    PassengerNode* current = q->front;
    while (current != NULL) {
        PassengerNode* nextNode = current->next;
        free(current);
        current = nextNode;
    }
    q->front = NULL;
    q->rear = NULL;
    q->count = 0;
}

bool isEmpty(const WaitingQueue* q) {
    return q->front == NULL;
}

int queueSize(const WaitingQueue* q) {
    return q->count;
}


void enqueue(WaitingQueue* q, PassengerNode* node) {
    if (node == NULL) {
        return;
    }
    node->next = NULL;          

    if (q->rear == NULL) {      
        q->front = node;
        q->rear = node;         
    } else {
        q->rear->next = node;   
        q->rear = node;         
    }
    q->count++;
}


PassengerNode* dequeue(WaitingQueue* q) {
    if (q->front == NULL) {
        return NULL;            
    }
    PassengerNode* removed = q->front;
    q->front = q->front->next;  

    if (q->front == NULL) {     
        q->rear = NULL;         
    }

    removed->next = NULL;       
    q->count--;
    return removed;             
}

PassengerNode* findByPnr(const WaitingQueue* q, int pnr) {
    PassengerNode* current = q->front;
    while (current != NULL) {
        if (current->pnr == pnr) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

int getPosition(const WaitingQueue* q, int pnr) {
    int position = 1;
    PassengerNode* current = q->front;
    while (current != NULL) {
        if (current->pnr == pnr) {
            return position;
        }
        current = current->next;
        position++;
    }
    return 0;                   
}



bool removeByPnr(WaitingQueue* q, int pnr) {
    PassengerNode* previous = NULL;
    PassengerNode* current = q->front;

    while (current != NULL && current->pnr != pnr) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        return false;           
    }

    
    if (current == q->front) {
        q->front = current->next;           
    } else {
        previous->next = current->next;     
    }

    
    if (current == q->rear) {
        q->rear = previous;                 
    }

    
    free(current);
    q->count--;
    return true;
}

void displayQueue(const WaitingQueue* q) {
    if (q->front == NULL) {
        printf("  Waiting list is empty.\n");
        return;
    }

    printf("  %-10s%-10s%-22s%-6s%s\n", "Position", "PNR", "Name", "Age", "Gender");
    printf("  ------------------------------------------------------\n");

    int position = 1;
    for (PassengerNode* p = q->front; p != NULL; p = p->next) {
        char label[16];
        snprintf(label, sizeof(label), "WL%d", position);
        printf("  %-10s%-10d%-22s%-6d%c\n", label, p->pnr, p->name, p->age, p->gender);
        position++;
    }
}

const PassengerNode* peekFront(const WaitingQueue* q) {
    return q->front;
}

const PassengerNode* peekRear(const WaitingQueue* q) {
    return q->rear;
}