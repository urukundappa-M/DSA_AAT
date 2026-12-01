#ifndef WAITING_QUEUE_H
#define WAITING_QUEUE_H

#include <stdbool.h>
#include "Passenger.h"




typedef struct {
    PassengerNode* front;   
    PassengerNode* rear;    
    int count;              
} WaitingQueue;


void initQueue(WaitingQueue* q);


void destroyQueue(WaitingQueue* q);

bool isEmpty(const WaitingQueue* q);
int  queueSize(const WaitingQueue* q);


void enqueue(WaitingQueue* q, PassengerNode* node);



PassengerNode* dequeue(WaitingQueue* q);


PassengerNode* findByPnr(const WaitingQueue* q, int pnr);


int getPosition(const WaitingQueue* q, int pnr);



bool removeByPnr(WaitingQueue* q, int pnr);


void displayQueue(const WaitingQueue* q);


const PassengerNode* peekFront(const WaitingQueue* q);
const PassengerNode* peekRear(const WaitingQueue* q);

#endif